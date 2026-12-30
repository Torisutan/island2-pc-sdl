// The synthesizer for the music. How loud, how long and how high the notes are was measured with that of DirectMusic (docs/TESTING.md).
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "Riff.h"
#include "Synth.h"

// So many frames have the same change of the gain.
#define PART_FRAMES 64
#define FADE_FRAMES 22
// The envelope ends at this many decibels.
#define SILENCE 96.0f

struct Region {
	int lowKey;
	int highKey;
	// The key that plays the sample as it is.
	int unityKey;
	// Hundredths of a semitone.
	int fine;
	// Decibels.
	float loudness;
	const unsigned char* samples;
	unsigned int count;
	// What the rate of the sample does to the pitch, in hundredths of a semitone.
	int cents;
	// 0 if the sample does not loop.
	unsigned int loopLength;
	unsigned int loopStart;
	// The same key again ends the note before.
	int exclusive;
	// Time in 1200ths of an octave of seconds; NO_TIME for none.
	int attack;
	// How much of that the hardest note adds.
	int attackVelocity;
	int release;
	// Decibels below the full volume.
	float sustain;
	// Added to the pan of the channel.
	float pan;
};

struct Instrument {
	unsigned int bank;
	unsigned int program;
	struct Region* regions;
	int regionCount;
};

struct Instruments {
	unsigned char* file;
	struct Instrument* list;
	int count;
	struct Region* regions;
};

#define NO_TIME (-32768)

static void ReadArticulation(struct Region* region, struct Chunk list)
{
	struct Chunk art = Find(list, "art1");
	unsigned int count;
	unsigned int i;

	region->attack = NO_TIME;
	region->attackVelocity = 0;
	region->release = NO_TIME;
	region->sustain = 0.0f;
	region->pan = 0.0f;
	if (art.size < 8)
		return;
	count = U32(art.data + 4);
	if (count > (art.size - 8) / 12)
		count = (art.size - 8) / 12;
	for (i = 0; i < count; i++) {
		const unsigned char* link = art.data + 8 + i * 12;
		int source = (int) U16(link);
		int target = (int) U16(link + 4);
		int value = (int) U32(link + 8);

		if (source == 0 && target == 0x206)
			region->attack = value >> 16;
		else if (source == 2 && target == 0x206)
			region->attackVelocity = value >> 16;
		else if (source == 0 && target == 0x209)
			region->release = value >> 16;
		else if (source == 0 && target == 0x20a)
			region->sustain = SILENCE * (1.0f - (float) value / 65536.0f / 1000.0f);
		else if (source == 0 && target == 4)
			region->pan = (float) value / 65536.0f / 1000.0f * 127.0f;
	}
}

// wsmp: how to play a sample. That of the region counts more than that of the wave.
static void ReadTuning(struct Region* region, struct Chunk tuning)
{
	unsigned int size;

	if (tuning.size < 20)
		return;
	region->unityKey = (int) U16(tuning.data + 4);
	region->fine = (short) U16(tuning.data + 6);
	region->loudness = (float) ((int) U32(tuning.data + 8)) / 655360.0f;
	region->loopLength = 0;
	size = U32(tuning.data);
	if (U32(tuning.data + 16) && size <= tuning.size && tuning.size - size >= 16) {
		region->loopStart = U32(tuning.data + size + 8);
		region->loopLength = U32(tuning.data + size + 12);
	}
}

static int ReadWave(struct Region* region, struct Chunk wave)
{
	struct Chunk format = Find(wave, "fmt ");
	struct Chunk data = Find(wave, "data");
	unsigned int rate;

	if (format.size < 16 || U16(format.data) != 1 || U16(format.data + 2) != 1 || U16(format.data + 14) != 16 || data.size < 2)
		return 0;
	region->samples = data.data;
	region->count = data.size / 2;
	rate = U32(format.data + 4);
	if (rate < 1000 || rate > 192000)
		return 0;
	region->cents = (int) floor(1200.0 * log((double) rate / (double) SYNTH_RATE) / log(2.0) + 0.5);
	ReadTuning(region, Find(wave, "wsmp"));
	return 1;
}

static int ReadRegion(struct Region* region, struct Chunk chunk, struct Chunk articulation, struct Chunk pool, struct Chunk waves)
{
	struct Chunk header = Find(chunk, "rgnh");
	struct Chunk link = Find(chunk, "wlnk");
	struct Chunk own = Find(chunk, "lart");
	struct Chunk wave;
	char name[4];
	unsigned int index;
	unsigned int at;

	if (header.size < 12 || link.size < 12 || pool.size < 8)
		return 0;
	memset(region, 0, sizeof(*region));
	region->lowKey = (int) U16(header.data);
	region->highKey = (int) U16(header.data + 2);
	region->exclusive = !(U16(header.data + 8) & 1);
	region->unityKey = 60;
	index = U32(link.data + 8);
	if (index >= U32(pool.data + 4) || index >= (pool.size - 8) / 4)
		return 0;
	at = U32(pool.data + 8 + index * 4);
	if (at > waves.size)
		return 0;
	waves.data += at;
	waves.size -= at;
	if (!Next(&waves, name, &wave) || !Is(name, "wave") || !ReadWave(region, wave))
		return 0;
	ReadTuning(region, Find(chunk, "wsmp"));
	if (region->loopStart >= region->count || region->loopLength > region->count - region->loopStart)
		region->loopLength = 0;
	ReadArticulation(region, own.data ? own : articulation);
	return 1;
}

struct Instruments* InstrumentsLoad(unsigned char* file, unsigned int size)
{
	struct Instruments* result = (struct Instruments*) calloc(1, sizeof(struct Instruments));
	struct Chunk rest = {file, size};
	struct Chunk dls;
	struct Chunk list;
	struct Chunk chunk;
	struct Chunk pool;
	struct Chunk waves;
	char name[4];
	int regions = 0;

	result->file = file;
	if (!Next(&rest, name, &dls) || !Is(name, "DLS ")) {
		InstrumentsFree(result);
		return NULL;
	}
	pool = Find(dls, "ptbl");
	waves = Find(dls, "wvpl");
	list = Find(dls, "lins");
	result->list = (struct Instrument*) calloc((size_t) (Count(list, "ins ") + 1), sizeof(struct Instrument));
	for (rest = list; Next(&rest, name, &chunk);) {
		if (Is(name, "ins "))
			regions += Count(Find(chunk, "lrgn"), "rgn ");
	}
	result->regions = (struct Region*) calloc((size_t) (regions + 1), sizeof(struct Region));
	regions = 0;
	for (rest = list; Next(&rest, name, &chunk);) {
		struct Instrument* instrument = &result->list[result->count];
		struct Chunk header = Find(chunk, "insh");
		struct Chunk part;
		struct Chunk region;

		if (!Is(name, "ins ") || header.size < 12)
			continue;
		instrument->bank = U32(header.data + 4);
		instrument->program = U32(header.data + 8);
		instrument->regions = result->regions + regions;
		part = Find(chunk, "lrgn");
		while (Next(&part, name, &region)) {
			// lar2 is of a later DLS, but has the same inside.
			if (Is(name, "rgn ") && ReadRegion(&instrument->regions[instrument->regionCount], region, Find(chunk, "lart"), pool, waves))
				instrument->regionCount++;
		}
		regions += instrument->regionCount;
		result->count++;
	}
	return result;
}

struct Instruments* InstrumentsOpen(const char* path)
{
	unsigned int size;
	unsigned char* file = ReadFile(path, &size);

	return file ? InstrumentsLoad(file, size) : NULL;
}

void InstrumentsFree(struct Instruments* instruments)
{
	free(instruments->file);
	free(instruments->list);
	free(instruments->regions);
	free(instruments);
}

void SynthInit(struct Synth* synth)
{
	int i;

	memset(synth, 0, sizeof(*synth));
	for (i = 0; i < SYNTH_CHANNELS; i++) {
		synth->channels[i].volume = 100;
		synth->channels[i].expression = 127;
		synth->channels[i].pan = 64;
		synth->channels[i].bendRange = 2;
		synth->channels[i].parameter = 0x3fff;
	}
}

void SynthInstruments(struct Synth* synth, const struct Instruments* instruments)
{
	int i;

	for (i = 0; i < SYNTH_CHANNELS; i++)
		synth->channels[i].instruments = instruments;
}

void SynthForget(struct Synth* synth, const struct Instruments* instruments)
{
	int i;

	for (i = 0; i < SYNTH_CHANNELS; i++) {
		if (synth->channels[i].instruments == instruments)
			synth->channels[i].instruments = NULL;
	}
	for (i = 0; i < SYNTH_VOICES; i++) {
		if (synth->voices[i].instruments == instruments)
			synth->voices[i].region = NULL;
	}
}

// The time of the DLS files in frames.
static float Frames(int time)
{
	return time == NO_TIME ? 0.0f : (float) (pow(2.0, time / 1200.0) * (double) SYNTH_RATE);
}

static const struct Region* FindRegion(const struct SynthChannel* channel, int isDrum, int key)
{
	const struct Instruments* instruments = channel->instruments;
	unsigned int bank = channel->bank | (isDrum ? 0x80000000u : 0);
	int i;
	int j;

	for (i = 0; instruments && i < instruments->count; i++) {
		const struct Instrument* instrument = &instruments->list[i];

		if (instrument->bank != bank || instrument->program != channel->program)
			continue;
		for (j = 0; j < instrument->regionCount; j++) {
			if (key >= instrument->regions[j].lowKey && key <= instrument->regions[j].highKey)
				return &instrument->regions[j];
		}
		return NULL;
	}
	return NULL;
}

// A voice for a new note: a free one, else the oldest, first among those whose key is up.
static struct SynthVoice* TakeVoice(struct Synth* synth)
{
	struct SynthVoice* best = NULL;
	int i;

	for (i = 0; i < SYNTH_VOICES; i++) {
		struct SynthVoice* voice = &synth->voices[i];

		if (!voice->region)
			return voice;
		if (!best || voice->released > best->released || (voice->released == best->released && (int) (voice->number - best->number) < 0))
			best = voice;
	}
	return best;
}


// 40 log10, the squares of the volumes that General MIDI has. The tables of the original hold tenths.
static float Decibels(int value)
{
	return value ? (float) (floor(400.0 * log10(value / 127.0) + 0.5) / 10.0) : -SILENCE;
}

static void NoteOn(struct Synth* synth, int channel, int key, int velocity)
{
	const struct Region* region = FindRegion(&synth->channels[channel], channel % 16 == 9, key);
	struct SynthVoice* voice;
	float attack;
	int i;

	if (!region)
		return;
	if (region->exclusive) {
		for (i = 0; i < SYNTH_VOICES; i++) {
			voice = &synth->voices[i];
			if (voice->region && voice->channel == channel && voice->key == key)
				voice->released = 1;
		}
	}
	voice = TakeVoice(synth);
	memset(voice, 0, sizeof(*voice));
	voice->region = region;
	voice->instruments = synth->channels[channel].instruments;
	voice->channel = channel;
	voice->key = key;
	voice->number = synth->notes++;
	voice->cents = (key - region->unityKey) * 100 + region->fine;
	voice->loudness = region->loudness + Decibels(velocity);
	voice->isNew = 1;
	attack = region->attack == NO_TIME ? 0.0f : Frames(region->attack + region->attackVelocity * velocity / 127);
	voice->attack = attack < 1.0f ? 1.0f : 0.0f;
	voice->attackStep = attack < 1.0f ? 0.0f : 1.0f / attack;
	voice->fall = attack < 1.0f ? region->sustain : 0.0f;
}

static void NoteOff(struct Synth* synth, int channel, int key)
{
	struct SynthVoice* first = NULL;
	int i;

	// The oldest one with this key.
	for (i = 0; i < SYNTH_VOICES; i++) {
		struct SynthVoice* voice = &synth->voices[i];

		if (voice->region && voice->channel == channel && voice->key == key && !voice->released && !voice->held &&
			(!first || (int) (voice->number - first->number) < 0))
			first = voice;
	}
	if (!first)
		return;
	if (synth->channels[channel].pedal)
		first->held = 1;
	else
		first->released = 1;
}

static void Pedal(struct Synth* synth, int channel, int down)
{
	int i;

	synth->channels[channel].pedal = down;
	for (i = 0; !down && i < SYNTH_VOICES; i++) {
		if (synth->voices[i].channel == channel && synth->voices[i].held)
			synth->voices[i].released = 1;
	}
}

static void Control(struct Synth* synth, int channel, int number, int value)
{
	struct SynthChannel* c = &synth->channels[channel];
	int i;

	switch (number) {
	case 0:
		c->bank = (c->bank & 0x7f) | (unsigned int) (value << 8);
		break;
	case 32:
		c->bank = (c->bank & 0x7f00) | (unsigned int) value;
		break;
	case 6:
		if (c->parameter == 0)
			c->bendRange = value;
		break;
	case 7:
		c->volume = value;
		break;
	case 10:
		c->pan = value;
		break;
	case 11:
		c->expression = value;
		break;
	case 64:
		Pedal(synth, channel, value >= 64);
		break;
	case 100:
		c->parameter = (c->parameter & 0x3f80) | value;
		break;
	case 101:
		c->parameter = (c->parameter & 0x7f) | value << 7;
		break;
	case 120:
		for (i = 0; i < SYNTH_VOICES; i++) {
			if (synth->voices[i].channel == channel)
				synth->voices[i].region = NULL;
		}
		break;
	case 121:
		c->volume = 100;
		c->expression = 127;
		c->pan = 64;
		c->bend = 0;
		Pedal(synth, channel, 0);
		break;
	case 123:
		for (i = 0; i < SYNTH_VOICES; i++) {
			if (synth->voices[i].channel == channel)
				synth->voices[i].released = 1;
		}
		break;
	}
}

void SynthEvent(struct Synth* synth, int channel, int status, int a, int b)
{
	if (channel < 0 || channel >= SYNTH_CHANNELS)
		return;
	a &= 127;
	b &= 127;
	switch (status & 0xf0) {
	case 0x80:
		NoteOff(synth, channel, a);
		break;
	case 0x90:
		if (b)
			NoteOn(synth, channel, a, b);
		else
			NoteOff(synth, channel, a);
		break;
	case 0xb0:
		Control(synth, channel, a, b);
		break;
	case 0xc0:
		synth->channels[channel].program = (unsigned int) a;
		break;
	case 0xe0:
		synth->channels[channel].bend = (a | b << 7) - 8192;
		break;
	}
}

static float Factor(float decibels)
{
	return decibels <= -SILENCE ? 0.0f : (float) pow(10.0, (double) decibels / 20.0);
}

static void Gain(const struct Synth* synth, const struct SynthVoice* voice, float* gain)
{
	const struct SynthChannel* channel = &synth->channels[voice->channel];
	float loudness = voice->loudness + Decibels(channel->volume) + Decibels(channel->expression) + synth->volume - voice->fall;
	float pan = (float) channel->pan + voice->region->pan;
	int side;

	pan = pan < 0.0f ? 0.0f : pan > 127.0f ? 127.0f : pan;
	for (side = 0; side < 2; side++) {
		float part = (side ? pan : 127.0f - pan) / 127.0f;

		// Even the far side gets a little. This table lacks the rest beyond the tenths.
		gain[side] = Factor((float) ((double) loudness + (part < 0.0032f ? (double) (-25.0f) : (ceil(100.0 * log10((double) part)) / 10.0)))) * voice->attack;
	}
}

// The envelope after count more frames. Returns 0 if the note is over.
static int Advance(struct SynthVoice* voice, int count)
{
	const struct Region* region = voice->region;
	float release;

	if (voice->released) {
		// From the volume that the attack had reached.
		if (voice->attack < 1.0f) {
			voice->fall = voice->attack > 0.0f ? (float) (-20.0 * log10((double) voice->attack)) : SILENCE;
			voice->attack = 1.0f;
		}
		release = Frames(region->release);
		voice->fall += release < 1.0f ? SILENCE : SILENCE * (float) count / release;
		return voice->fall < SILENCE;
	}
	if (voice->attack < 1.0f) {
		voice->attack += voice->attackStep * (float) count;
		if (voice->attack >= 1.0f) {
			voice->attack = 1.0f;
			voice->fall = region->sustain;
		}
	}
	return 1;
}

static float Sample(const struct Region* region, unsigned int at)
{
	if (region->loopLength && at >= region->loopStart + region->loopLength)
		at -= region->loopLength;
	return at < region->count ? (float) (short) U16(region->samples + at * 2) : 0.0f;
}

// How many frames of the sample a frame is. The original multiplies two numbers of its tables, each in 4096ths, and then doubles or halves.
static double Step(int cents)
{
	int octave = (cents + 1200 * 100) / 1200 - 100;
	int rest = cents - octave * 1200;
	int step = (int) (pow(2.0, rest / 100 / 12.0) * 4096.0 + 0.001) * (int) (pow(2.0, rest % 100 / 1200.0) * 4096.0 + 0.001) >> 12;

	return floor(step * pow(2.0, octave)) / 4096.0;
}

static void MixVoice(struct Synth* synth, struct SynthVoice* voice, float* sum, int count)
{
	const struct Region* region = voice->region;
	const struct SynthChannel* channel = &synth->channels[voice->channel];
	double step = Step(region->cents + voice->cents + channel->bend * channel->bendRange * 100 / 8192);
	float target[2];
	float change[2];
	int goesOn;
	int side;
	int i;

	// A new note fades in.
	if (voice->isNew && count > FADE_FRAMES) {
		MixVoice(synth, voice, sum, FADE_FRAMES);
		if (voice->region)
			MixVoice(synth, voice, sum + FADE_FRAMES * 2, count - FADE_FRAMES);
		return;
	}
	voice->isNew = 0;
	goesOn = Advance(voice, count);
	Gain(synth, voice, target);
	for (side = 0; side < 2; side++)
		change[side] = ((goesOn ? target[side] : 0.0f) - voice->gain[side]) / (float) count;
	for (i = 0; i < count; i++) {
		unsigned int at = (unsigned int) voice->at;
		float a = Sample(region, at);
		float value = a + (Sample(region, at + 1) - a) * (float) (voice->at - at);

		sum[i * 2] += value * voice->gain[0];
		sum[i * 2 + 1] += value * voice->gain[1];
		voice->gain[0] += change[0];
		voice->gain[1] += change[1];
		voice->at += step;
		if (region->loopLength) {
			while (voice->at >= region->loopStart + region->loopLength)
				voice->at -= region->loopLength;
		} else if (voice->at >= region->count) {
			goesOn = 0;
			break;
		}
	}
	if (!goesOn)
		voice->region = NULL;
}

void SynthMix(struct Synth* synth, float* sum, int count)
{
	int part;
	int i;

	for (; count > 0; count -= part, sum += part * 2) {
		part = count < PART_FRAMES ? count : PART_FRAMES;
		for (i = 0; i < SYNTH_VOICES; i++) {
			if (synth->voices[i].region)
				MixVoice(synth, &synth->voices[i], sum, part);
		}
	}
}
