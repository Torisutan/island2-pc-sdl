// Mixes the sounds. The rules for volume, pan and distance are measured: what Miles does with a sound of a constant value, and what it tells DirectSound
// for those with a place in the world.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "Performer.h"
#include "Platform.h"
#include "Sequence.h"
#include "Voice.h"

#define MINIMP3_IMPLEMENTATION
#include "minimp3/minimp3.h"

#define MIXER_RATE 44100
// The mixer calculates the volumes anew for each part of so many frames, and goes there in a straight line, or there would be clicks.
#define PART_FRAMES 256

struct Mp3 {
	mp3dec_t decoder;
	mp3d_sample_t frames[MINIMP3_MAX_SAMPLES_PER_FRAME];
	int numFrames;
	int frame;
};

static SDL_AudioStream* output;
static struct Voice* voices;
static const struct Listener* listener;
// Without a sound card: the time up to which the sounds have been mixed.
static unsigned long mixedUntil;
static long long mixedFrames;
static FILE* record;

static unsigned int Number(const unsigned char* bytes, int size)
{
	unsigned int number = 0;

	while (size--)
		number = number << 8 | bytes[size];
	return number;
}

int ReadWaveFile(struct WaveFile* wave, const void* file, unsigned int size)
{
	const unsigned char* bytes = (const unsigned char*) file;
	unsigned int at = 12;
	unsigned int length;

	memset(wave, 0, sizeof(*wave));
	if (!file || size < 12 || memcmp(bytes, "RIFF", 4) || memcmp(bytes + 8, "WAVE", 4))
		return 0;
	while (at + 8 <= size) {
		length = Number(bytes + at + 4, 4);
		if (length > size - at - 8)
			length = size - at - 8;
		if (!memcmp(bytes + at, "fmt ", 4) && length >= 16) {
			wave->format = Number(bytes + at + 8, 2);
			wave->channels = (int) Number(bytes + at + 10, 2);
			wave->rate = (int) Number(bytes + at + 12, 4);
			wave->bytesPerSecond = Number(bytes + at + 16, 4);
			wave->bits = (int) Number(bytes + at + 22, 2);
		} else if (!memcmp(bytes + at, "data", 4)) {
			wave->data = bytes + at + 8;
			wave->size = length;
			return wave->format != 0;
		}
		at += 8 + length;
		// The parts begin at even places.
		at += length & 1;
	}
	return 0;
}

static int NeedDecoder(struct Voice* voice)
{
	if (!voice->mp3)
		voice->mp3 = (struct Mp3*) malloc(sizeof(struct Mp3));
	return voice->mp3 != NULL;
}

int VoiceSetMpeg(struct Voice* voice, const void* sound, unsigned int size, int rate)
{
	voice->state = VOICE_DONE;
	voice->data = NULL;
	if (!NeedDecoder(voice))
		return 0;
	voice->data = (const unsigned char*) sound;
	voice->size = size;
	voice->rate = rate;
	voice->loops = 1;
	voice->volume = 127;
	voice->pan = 64;
	return 1;
}

int VoiceSetFile(struct Voice* voice, const void* file, unsigned int size)
{
	struct WaveFile wave;

	voice->state = VOICE_DONE;
	voice->data = NULL;
	if (!ReadWaveFile(&wave, file, size) || wave.channels < 1 || wave.channels > 2)
		return 0;
	if (wave.format == 0x55) {
		if (!NeedDecoder(voice))
			return 0;
	} else {
		if (wave.format != 1 || (wave.bits != 8 && wave.bits != 16))
			return 0;
		free(voice->mp3);
		voice->mp3 = NULL;
	}
	voice->data = wave.data;
	voice->size = wave.size;
	voice->channels = wave.channels;
	voice->bits = wave.bits;
	voice->rate = wave.rate;
	return 1;
}

static void Rewind(struct Voice* voice)
{
	voice->at = 0;
	if (voice->mp3) {
		mp3dec_init(&voice->mp3->decoder);
		voice->mp3->numFrames = 0;
		voice->mp3->frame = 0;
	}
}

static int DecodeMp3(struct Voice* voice, float* frame)
{
	struct Mp3* mp3 = voice->mp3;
	mp3dec_frame_info_t info;

	while (mp3->frame >= mp3->numFrames) {
		mp3->numFrames = mp3dec_decode_frame(&mp3->decoder, voice->data + voice->at, (int) (voice->size - voice->at), mp3->frames, &info);
		mp3->frame = 0;
		if (!info.frame_bytes)
			return 0;
		voice->at += (unsigned int) info.frame_bytes;
		voice->channels = info.channels;
	}
	frame[0] = mp3->frames[mp3->frame * voice->channels];
	frame[1] = mp3->frames[mp3->frame * voice->channels + voice->channels - 1];
	mp3->frame++;
	return 1;
}

static int DecodeFrame(struct Voice* voice, float* frame)
{
	const unsigned char* bytes = voice->data + voice->at;
	unsigned int frameSize = (unsigned int) (voice->channels * voice->bits / 8);
	int i;
	int channel;

	if (voice->mp3)
		return DecodeMp3(voice, frame);
	if (voice->size - voice->at < frameSize)
		return 0;
	for (i = 0; i < 2; i++) {
		channel = i < voice->channels ? i : 0;
		if (voice->bits == 8)
			frame[i] = (bytes[channel] - 128) * 256.0f;
		else
			frame[i] = (short) Number(bytes + channel * 2, 2);
	}
	voice->at += frameSize;
	return 1;
}

// The next frame, which is the first one again if the sound repeats.
static int NextFrame(struct Voice* voice, float* frame)
{
	if (DecodeFrame(voice, frame))
		return 1;
	if (voice->loops == 1)
		return 0;
	if (voice->loops > 1)
		voice->loops--;
	Rewind(voice);
	return DecodeFrame(voice, frame);
}

void VoiceStart(struct Voice* voice)
{
	voice->state = VOICE_DONE;
	if (!voice->data)
		return;
	Rewind(voice);
	voice->part = 0.0;
	voice->newGain = 1;
	if (!NextFrame(voice, voice->from))
		return;
	voice->hasTo = NextFrame(voice, voice->to);
	voice->state = VOICE_PLAYING;
}

static double Dot(const double* a, const float* b)
{
	return a[0] * (double) b[0] + a[1] * (double) b[1] + a[2] * (double) b[2];
}

// Full volume up to the minimum distance, then half of it for twice the distance, nothing beyond the maximum distance.
static void GainAtPlace(const struct Voice* voice, float* gain)
{
	static const struct Listener nobody = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}};
	const struct Listener* ear = listener ? listener : &nobody;
	double way[3];
	float right[3];
	double distance;
	double side;
	double ahead;
	double level;
	double turn;
	double volume = voice->volume / 127.0;
	double nearEar;
	double farEar;
	int i;

	for (i = 0; i < 3; i++) {
		way[i] = (double) voice->place[i] - (double) ear->place[i];
		right[i] = ear->up[(i + 1) % 3] * ear->front[(i + 2) % 3] - ear->up[(i + 2) % 3] * ear->front[(i + 1) % 3];
	}
	distance = sqrt(way[0] * way[0] + way[1] * way[1] + way[2] * way[2]);
	if (distance > (double) voice->maxDistance)
		volume = 0.0;
	else if (distance > (double) voice->minDistance && voice->minDistance > 0.0f)
		volume *= (double) voice->minDistance / distance;

	// The direction as DirectSound does it without a filter for headphones, from racers2-pc-sdl (Sound3D.cpp): both ears together always get a third of
	// the energy, and its split follows the tangent of half the angle from straight ahead. Height does not matter, nor front or back. Nearer than
	// 2.5 units to the listener the sound moves to the middle.
	side = Dot(way, right);
	ahead = Dot(way, ear->front);
	level = sqrt(side * side + ahead * ahead);
	turn = level > 0.0 ? fabs(side) / (level + fabs(ahead)) : 0.0;
	if (level < 2.5)
		turn *= level / 2.5;
	if (turn > 1.0)
		turn = 1.0;
	nearEar = volume * sqrt((1.0 + turn) / 6.0);
	farEar = volume * sqrt((1.0 - turn) / 6.0);
	gain[0] = (float) (side < 0.0 ? nearEar : farEar);
	gain[1] = (float) (side < 0.0 ? farEar : nearEar);
}

static void Gain(const struct Voice* voice, float* gain)
{
	if (voice->hasPlace) {
		GainAtPlace(voice, gain);
		return;
	}
	// The volume is the factor, not a number of decibels. The pan only makes the other side quieter; 63 and 64 are both the middle.
	gain[0] = (float) voice->volume / 127.0f * (voice->pan <= 64 ? 1.0f : (float) (127 - voice->pan) / 64.5f);
	gain[1] = (float) voice->volume / 127.0f * (voice->pan >= 63 ? 1.0f : (float) voice->pan / 64.5f);
}

// Adds a part of the sound. Between two frames of the file lies a straight line.
static void MixVoice(struct Voice* voice, float* sum, int count)
{
	double step = (double) voice->rate / MIXER_RATE;
	float target[2];
	float change[2];
	float part;
	int i;
	int side;

	Gain(voice, target);
	for (side = 0; side < 2; side++) {
		if (voice->newGain)
			voice->gain[side] = target[side];
		change[side] = (target[side] - voice->gain[side]) / PART_FRAMES;
	}
	voice->newGain = 0;
	for (i = 0; i < count; i++) {
		part = (float) voice->part;
		for (side = 0; side < 2; side++) {
			sum[i * 2 + side] += (voice->hasTo ? voice->from[side] + (voice->to[side] - voice->from[side]) * part : voice->from[side]) * voice->gain[side];
			voice->gain[side] += change[side];
		}
		voice->part += step;
		while (voice->part >= 1.0) {
			if (!voice->hasTo) {
				voice->state = VOICE_DONE;
				return;
			}
			voice->part -= 1.0;
			voice->from[0] = voice->to[0];
			voice->from[1] = voice->to[1];
			voice->hasTo = NextFrame(voice, voice->to);
		}
	}
}

// The music and the MIDI files have half the rate of the mixer; every other frame is between two of it.
static void MixMusic(float* sum, int count)
{
	static float last[2];
	static float next[2];
	static int isBetween;
	float music[PART_FRAMES + 2];
	int frames = (count + !isBetween) / 2;
	int at = 0;
	int i;

	memset(music, 0, sizeof(music));
	PerformerMix(music, frames);
	SequencesMix(music, frames);
	for (i = 0; i < count; i++) {
		if (!isBetween) {
			last[0] = next[0];
			last[1] = next[1];
			next[0] = music[at++];
			next[1] = music[at++];
		}
		sum[i * 2] += isBetween ? (last[0] + next[0]) / 2 : last[0];
		sum[i * 2 + 1] += isBetween ? (last[1] + next[1]) / 2 : last[1];
		isBetween = !isBetween;
	}
}

// The next frames, at most PART_FRAMES. Too loud is cut off, as Miles does.
static void Mix(short* out, int count)
{
	float sum[PART_FRAMES * 2];
	struct Voice* voice;
	int i;

	memset(sum, 0, sizeof(sum));
	for (voice = voices; voice; voice = voice->next) {
		if (voice->state == VOICE_PLAYING)
			MixVoice(voice, sum, count);
	}
	MixMusic(sum, count);
	for (i = 0; i < count * 2; i++)
		out[i] = (short) (sum[i] > 32767.0f ? 32767.0f : sum[i] < -32768.0f ? -32768.0f : sum[i]);
}

// SDL calls this in its own thread, with the lock of the stream.
static void SDLCALL FillOutput(void*, SDL_AudioStream* stream, int needed, int)
{
	short out[PART_FRAMES * 2];

	while (needed > 0) {
		Mix(out, PART_FRAMES);
		if (!SDL_PutAudioStreamData(stream, out, sizeof(out)))
			return;
		needed -= (int) sizeof(out);
	}
}

static unsigned long Now()
{
	return IsTestMode() ? TestModeTicks() : PlatformTicks();
}

// Without a sound card, mixes what would have been heard since the last call.
static void CatchUp()
{
	short out[PART_FRAMES * 2];
	unsigned long now = Now();
	long long frames;
	int count;

	// The clock of a test begins anew.
	if (now < mixedUntil) {
		mixedUntil = now;
		mixedFrames = 0;
	}
	frames = (long long) (now - mixedUntil) * MIXER_RATE / 1000 - mixedFrames;
	// Nobody has asked for a long time, or a test has gone to the next zone.
	if (frames > 60 * MIXER_RATE) {
		frames = 60 * MIXER_RATE;
		mixedUntil = now;
		mixedFrames = -frames;
	}
	while (frames > 0) {
		count = frames < PART_FRAMES ? (int) frames : PART_FRAMES;
		Mix(out, count);
		if (record)
			fwrite(out, 4, (size_t) count, record);
		frames -= count;
		mixedFrames += count;
	}
}

VoiceLock::VoiceLock()
{
	if (output)
		SDL_LockAudioStream(output);
	else
		CatchUp();
}

VoiceLock::~VoiceLock()
{
	if (output)
		SDL_UnlockAudioStream(output);
}

static void WriteHeader(unsigned int size)
{
	unsigned int riff[11] = {0x46464952, size + 36, 0x45564157, 0x20746d66, 16, 0x20001, MIXER_RATE, MIXER_RATE * 4, 0x100004, 0x61746164, size};

	fwrite(riff, 1, sizeof(riff), record);
}

int VoicesStart()
{
	const SDL_AudioSpec format = {SDL_AUDIO_S16, 2, MIXER_RATE};

	if (output)
		return 0;
	mixedUntil = Now();
	mixedFrames = 0;
	if (IsTestMode()) {
		if (TestModeRecordsSound())
			record = fopen("test.wav", "wb");
		if (record)
			WriteHeader(0);
		return 0;
	}
	if (SDL_InitSubSystem(SDL_INIT_AUDIO)) {
		output = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &format, FillOutput, NULL);
		if (output && SDL_ResumeAudioStreamDevice(output))
			return 1;
		SDL_DestroyAudioStream(output);
		output = NULL;
	}
	fprintf(stderr, "no sound: %s\n", SDL_GetError());
	return 0;
}

void VoicesStop()
{
	SDL_AudioStream* stream = output;

	// Waits for the thread.
	SDL_DestroyAudioStream(stream);
	output = NULL;
	mixedUntil = Now();
	mixedFrames = 0;
	if (record) {
		long size = ftell(record) - 44;

		rewind(record);
		WriteHeader((unsigned int) size);
		fclose(record);
		record = NULL;
	}
}

void VoiceAdd(struct Voice* voice)
{
	VoiceLock lock;

	voice->next = voices;
	voices = voice;
}

void VoiceRemove(struct Voice* voice)
{
	{
		VoiceLock lock;
		struct Voice** link = &voices;

		while (*link && *link != voice)
			link = &(*link)->next;
		if (*link)
			*link = voice->next;
	}
	free(voice->mp3);
	voice->mp3 = NULL;
}

void VoiceListener(const struct Listener* a)
{
	VoiceLock lock;

	listener = a;
}

void VoiceForget(const void* memory, unsigned int size)
{
	VoiceLock lock;
	const unsigned char* start = (const unsigned char*) memory;
	struct Voice* voice;

	for (voice = voices; voice; voice = voice->next) {
		if (voice->data >= start && voice->data <= start + size) {
			voice->state = VOICE_DONE;
			voice->data = NULL;
		}
	}
}
