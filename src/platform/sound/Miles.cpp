// The functions of the Miles Sound System that the game calls, for systems that lack it. The mixer is in Voice.cpp.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Miles.h"
#include "Platform.h"
#include "sound/Sequence.h"
#include "sound/Synth.h"
#include "sound/Voice.h"

struct _SAMPLE {
	struct Voice voice;
};

// A sample with a place in the world, or the listener.
struct h3DPOBJECT {
	struct Voice voice;
	struct Listener listener;
	int isListener;
};

struct _STREAM {
	struct Voice voice;
	void* file;
	// In milliseconds.
	int length;
	int started;
};

struct _SEQUENCE {
	struct Sequence sequence;
};

// In front of the memory of AIL_file_read and AIL_MIDI_to_XMI.
struct FileHead {
	unsigned int size;
	unsigned int unused[3];
};

static int driver;

template <class T> static T* New()
{
	return (T*) calloc(1, sizeof(T));
}

static void InitVoice(struct Voice* voice)
{
	voice->state = VOICE_DONE;
	voice->data = NULL;
	voice->loops = 1;
	voice->rate = 11025;
	voice->volume = 127;
	voice->pan = 64;
}

static int Limit(int value)
{
	return value < 0 ? 0 : value > 127 ? 127 : value;
}

static DWORD State(struct Voice* voice)
{
	VoiceLock lock;

	return (DWORD) voice->state;
}

static void Start(struct Voice* voice)
{
	VoiceLock lock;

	VoiceStart(voice);
}

static void Stop(struct Voice* voice)
{
	VoiceLock lock;

	if (voice->state == VOICE_PLAYING)
		voice->state = VOICE_STOPPED;
}

static void Resume(struct Voice* voice)
{
	VoiceLock lock;

	if (voice->state == VOICE_STOPPED)
		voice->state = VOICE_PLAYING;
}

static void End(struct Voice* voice)
{
	VoiceLock lock;

	voice->state = VOICE_DONE;
}

static int Loops(struct Voice* voice)
{
	VoiceLock lock;

	return voice->loops;
}

static void SetLoops(struct Voice* voice, int count)
{
	VoiceLock lock;

	voice->loops = count;
}

static void SetVolume(struct Voice* voice, int volume)
{
	VoiceLock lock;

	voice->volume = Limit(volume);
}

static void SetPan(struct Voice* voice, int pan)
{
	VoiceLock lock;

	voice->pan = Limit(pan);
}

static void SetRate(struct Voice* voice, int rate)
{
	VoiceLock lock;

	voice->rate = rate < 0 ? 0 : rate > 100000 ? 100000 : rate;
}

static int SetFile(struct Voice* voice, void* file)
{
	VoiceLock lock;

	// All of them come from AIL_file_read.
	return VoiceSetFile(voice, file, file ? ((struct FileHead*) file)[-1].size : 0);
}

int AIL_startup() { return 1; }
void AIL_shutdown() {}
const char* AIL_set_redist_directory(const char* dir) { return dir; }
// They keep the threads of Miles away from the memory of the game, which the one of the mixer does not use.
void AIL_lock() {}
void AIL_unlock() {}

void AIL_mem_free_lock(void* p)
{
	struct FileHead* head = (struct FileHead*) p - 1;

	if (!p)
		return;
	// FUN_00857f76 frees the sounds without stopping them.
	VoiceForget(p, head->size);
	free(head);
}

int AIL_file_size(const char* name)
{
	FILE* file = PlatformOpen(name, "rb");
	int size;

	if (!file)
		return 0;
	fseek(file, 0, SEEK_END);
	size = (int) ftell(file);
	fclose(file);
	return size;
}

// The game never gives a place to read to.
void* AIL_file_read(const char* name, void*)
{
	FILE* file = PlatformOpen(name, "rb");
	struct FileHead* head;
	int size;

	if (!file)
		return NULL;
	fseek(file, 0, SEEK_END);
	size = (int) ftell(file);
	rewind(file);
	head = size < 0 ? NULL : (struct FileHead*) malloc(sizeof(struct FileHead) + (size_t) size);
	if (head && (int) fread(head + 1, 1, (size_t) size, file) != size) {
		free(head);
		head = NULL;
	}
	fclose(file);
	if (!head)
		return NULL;
	head->size = (unsigned int) size;
	return head + 1;
}

int AIL_waveOutOpen(HDIGDRIVER* out, LPHWAVEOUT*, int, LPWAVEFORMAT)
{
	VoicesStart();
	*out = (HDIGDRIVER) &driver;
	return 0;
}

void AIL_waveOutClose(HDIGDRIVER) { VoicesStop(); }

void AIL_get_DirectSound_info(HSAMPLE, void** directSound, void** buffer)
{
	if (directSound)
		*directSound = NULL;
	if (buffer)
		*buffer = NULL;
}

HSAMPLE AIL_allocate_sample_handle(HDIGDRIVER)
{
	HSAMPLE sample = New<_SAMPLE>();

	if (sample) {
		InitVoice(&sample->voice);
		VoiceAdd(&sample->voice);
	}
	return sample;
}

void AIL_release_sample_handle(HSAMPLE sample)
{
	if (!sample)
		return;
	VoiceRemove(&sample->voice);
	free(sample);
}

void AIL_init_sample(HSAMPLE sample)
{
	VoiceLock lock;

	InitVoice(&sample->voice);
}

int AIL_set_sample_file(HSAMPLE sample, void* file, int) { return SetFile(&sample->voice, file); }
void AIL_start_sample(HSAMPLE sample) { Start(&sample->voice); }
void AIL_stop_sample(HSAMPLE sample) { Stop(&sample->voice); }
void AIL_resume_sample(HSAMPLE sample) { Resume(&sample->voice); }
void AIL_end_sample(HSAMPLE sample) { End(&sample->voice); }
DWORD AIL_sample_status(HSAMPLE sample) { return sample ? State(&sample->voice) : SMP_DONE; }
int AIL_sample_loop_count(HSAMPLE sample) { return Loops(&sample->voice); }
void AIL_set_sample_loop_count(HSAMPLE sample, int count) { SetLoops(&sample->voice, count); }
void AIL_set_sample_volume(HSAMPLE sample, int volume) { SetVolume(&sample->voice, volume); }
void AIL_set_sample_pan(HSAMPLE sample, int pan) { SetPan(&sample->voice, pan); }
void AIL_set_sample_playback_rate(HSAMPLE sample, int rate) { SetRate(&sample->voice, rate); }

int AIL_enumerate_3D_providers(HPROENUM* next, HPROVIDER* provider, char** name)
{
	// One of the names that cUnk857f76::FUN_008588a1 looks for.
	static char only[] = "DirectSound3D 7+ Software - Pan and Volume";

	if (*next != HPROENUM_FIRST)
		return 0;
	*next = 1;
	*provider = 1;
	*name = only;
	return 1;
}

int AIL_open_3D_provider(HPROVIDER) { return 0; }
void AIL_close_3D_provider(HPROVIDER) {}
void AIL_3D_provider_attribute(HPROVIDER, const char*, void* value) { *(int*) value = 16; }

H3DPOBJECT AIL_open_3D_listener(HPROVIDER)
{
	// There is only one, however often the game asks.
	static struct h3DPOBJECT listener = {Voice(), {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}}, 1};

	VoiceListener(&listener.listener);
	return &listener;
}

H3DSAMPLE AIL_allocate_3D_sample_handle(HPROVIDER)
{
	H3DSAMPLE sample = New<h3DPOBJECT>();

	if (sample) {
		InitVoice(&sample->voice);
		sample->voice.hasPlace = 1;
		sample->voice.minDistance = 1.0f;
		sample->voice.maxDistance = 200.0f;
		VoiceAdd(&sample->voice);
	}
	return sample;
}

void AIL_release_3D_sample_handle(H3DSAMPLE sample)
{
	if (!sample)
		return;
	VoiceRemove(&sample->voice);
	free(sample);
}

int AIL_set_3D_sample_file(H3DSAMPLE sample, void* file)
{
	VoiceLock lock;

	if (!SetFile(&sample->voice, file))
		return 0;
	// Miles refuses stereo here ("Not monaural data").
	if (sample->voice.channels != 1) {
		sample->voice.data = NULL;
		return 0;
	}
	return 1;
}

void AIL_start_3D_sample(H3DSAMPLE sample) { Start(&sample->voice); }
void AIL_stop_3D_sample(H3DSAMPLE sample) { Stop(&sample->voice); }
void AIL_resume_3D_sample(H3DSAMPLE sample) { Resume(&sample->voice); }
void AIL_end_3D_sample(H3DSAMPLE sample) { End(&sample->voice); }
DWORD AIL_3D_sample_status(H3DSAMPLE sample) { return sample ? State(&sample->voice) : SMP_DONE; }
DWORD AIL_3D_sample_loop_count(H3DSAMPLE sample) { return (DWORD) Loops(&sample->voice); }
void AIL_set_3D_sample_loop_count(H3DSAMPLE sample, DWORD count) { SetLoops(&sample->voice, (int) count); }
void AIL_set_3D_sample_volume(H3DSAMPLE sample, int volume) { SetVolume(&sample->voice, volume); }
void AIL_set_3D_sample_playback_rate(H3DSAMPLE sample, int rate) { SetRate(&sample->voice, rate); }

void AIL_set_3D_sample_distances(H3DSAMPLE sample, float maxDistance, float minDistance)
{
	VoiceLock lock;

	sample->voice.maxDistance = maxDistance;
	sample->voice.minDistance = minDistance;
}

void AIL_3D_sample_distances(H3DSAMPLE sample, float* maxDistance, float* minDistance)
{
	if (maxDistance)
		*maxDistance = sample->voice.maxDistance;
	if (minDistance)
		*minDistance = sample->voice.minDistance;
}

static float* Place(H3DPOBJECT object)
{
	return object->isListener ? object->listener.place : object->voice.place;
}

void AIL_set_3D_position(H3DPOBJECT object, float x, float y, float z)
{
	VoiceLock lock;

	if (!object)
		return;
	Place(object)[0] = x;
	Place(object)[1] = y;
	Place(object)[2] = z;
}

void AIL_3D_position(H3DPOBJECT object, float* x, float* y, float* z)
{
	*x = object ? Place(object)[0] : 0.0f;
	*y = object ? Place(object)[1] : 0.0f;
	*z = object ? Place(object)[2] : 0.0f;
}

void AIL_set_3D_orientation(H3DPOBJECT object, float faceX, float faceY, float faceZ, float upX, float upY, float upZ)
{
	VoiceLock lock;

	if (!object)
		return;
	object->listener.front[0] = faceX;
	object->listener.front[1] = faceY;
	object->listener.front[2] = faceZ;
	object->listener.up[0] = upX;
	object->listener.up[1] = upY;
	object->listener.up[2] = upZ;
}

// In milliseconds, or 0. The speech is MP3 in WAV files. For MP3, Miles divides the size of the whole file by the bit rate, which gives 36 ms more than
// the data has; in test mode the story waits as long.
static int Length(const void* file, unsigned int size)
{
	struct WaveFile wave;

	if (!ReadWaveFile(&wave, file, size) || !wave.bytesPerSecond)
		return 0;
	if (wave.format == 0x55)
		return (int) ((size * 1000LL + wave.bytesPerSecond / 2) / wave.bytesPerSecond);
	return (int) (wave.size * 1000LL / wave.bytesPerSecond);
}

// Reads the whole file, so that the mixer never waits for the disk. A piece of speech has at most 78 KB.
HSTREAM AIL_open_stream(HDIGDRIVER, char* name, int)
{
	void* file = AIL_file_read(name, NULL);
	HSTREAM stream;

	if (!file)
		return NULL;
	stream = New<_STREAM>();
	if (!stream) {
		AIL_mem_free_lock(file);
		return NULL;
	}
	InitVoice(&stream->voice);
	stream->file = file;
	stream->length = Length(file, ((struct FileHead*) file)[-1].size);
	SetFile(&stream->voice, file);
	VoiceAdd(&stream->voice);
	return stream;
}

void AIL_close_stream(HSTREAM stream)
{
	if (!stream)
		return;
	VoiceRemove(&stream->voice);
	AIL_mem_free_lock(stream->file);
	free(stream);
}

void AIL_start_stream(HSTREAM stream)
{
	if (!stream)
		return;
	stream->started = 1;
	Start(&stream->voice);
}

void AIL_pause_stream(HSTREAM stream, int pause)
{
	if (!stream)
		return;
	if (pause)
		Stop(&stream->voice);
	else if (!stream->started)
		// Miles does so too.
		AIL_start_stream(stream);
	else
		Resume(&stream->voice);
}

void AIL_auto_service_stream(HSTREAM, int) {}
DWORD AIL_stream_status(HSTREAM stream) { return stream ? State(&stream->voice) : SMP_DONE; }

// The game only asks for the length.
void AIL_stream_ms_position(HSTREAM stream, long* length, long* position)
{
	if (length)
		*length = stream ? stream->length : 0;
	if (position)
		*position = 0;
}

void AIL_set_stream_volume(HSTREAM stream, int volume)
{
	if (stream)
		SetVolume(&stream->voice, volume);
}

void AIL_set_stream_pan(HSTREAM stream, int pan)
{
	if (stream)
		SetPan(&stream->voice, pan);
}

void AIL_set_stream_loop_count(HSTREAM stream, int count)
{
	if (stream)
		SetLoops(&stream->voice, count);
}

// The game only pauses the stream there, which does nothing at its end.
void* AIL_register_stream_callback(HSTREAM, void(__stdcall*)(HSTREAM)) { return NULL; }

// MIDI. The original has a synthesizer for DLS files in Miles.
int AIL_midiOutOpen(HMDIDRIVER* out, LPHMIDIOUT*, int)
{
	*out = (HMDIDRIVER) &driver;
	return 0;
}

void AIL_midiOutClose(HMDIDRIVER) {}
HDLSDEVICE AIL_DLS_open(HMDIDRIVER, HDIGDRIVER, char*, DWORD, DWORD, int, int) { return (HDLSDEVICE) &driver; }

// The game never frees a file. Miles keeps them all; the one that came last has the instruments that count.
static struct Instruments* instruments;
static char instrumentsName[256];

static void ForgetInstruments()
{
	SequencesForget(instruments);
	if (instruments)
		InstrumentsFree(instruments);
	instruments = NULL;
	instrumentsName[0] = 0;
}

void AIL_DLS_close(HDLSDEVICE, DWORD) { ForgetInstruments(); }

HDLSFILEID AIL_DLS_load_file(HDLSDEVICE, const char* name, DWORD)
{
	if (!instruments || strcasecmp(name, instrumentsName)) {
		ForgetInstruments();
		instruments = InstrumentsOpen(name);
		snprintf(instrumentsName, sizeof(instrumentsName), "%s", name);
	}
	return (HDLSFILEID) instruments;
}

// Gives the events of Sequence.h, for AIL_init_sequence. The size that the game tells is wrong, but Miles does not need it either.
int AIL_MIDI_to_XMI(void* midi, DWORD, void** xmi, DWORD*, int)
{
	const unsigned char* file = (const unsigned char*) midi;
	unsigned int size = file ? ((struct FileHead*) midi - 1)->size : 0;
	int count = SequenceRead(file, size, NULL);
	struct FileHead* head = NULL;

	*xmi = NULL;
	if (count)
		head = (struct FileHead*) malloc(sizeof(struct FileHead) + (size_t) count * sizeof(struct SequenceEvent));
	if (!head)
		return 0;
	head->size = (unsigned int) ((size_t) count * sizeof(struct SequenceEvent));
	SequenceRead(file, size, (struct SequenceEvent*) (head + 1));
	*xmi = head + 1;
	return 1;
}

HSEQUENCE AIL_allocate_sequence_handle(HMDIDRIVER)
{
	HSEQUENCE handle = New<_SEQUENCE>();

	if (handle) {
		SynthInit(&handle->sequence.synth);
		handle->sequence.state = VOICE_DONE;
		handle->sequence.volume = 127;
		SequenceAdd(&handle->sequence);
	}
	return handle;
}

void AIL_release_sequence_handle(HSEQUENCE handle)
{
	if (!handle)
		return;
	SequenceRemove(&handle->sequence);
	free(handle);
}

int AIL_init_sequence(HSEQUENCE handle, void* xmi, int)
{
	VoiceLock lock;

	if (!handle || !xmi)
		return 0;
	handle->sequence.events = (const struct SequenceEvent*) xmi;
	handle->sequence.count = (int) (((struct FileHead*) xmi - 1)->size / sizeof(struct SequenceEvent));
	SynthInstruments(&handle->sequence.synth, instruments);
	return 1;
}

void AIL_start_sequence(HSEQUENCE handle)
{
	VoiceLock lock;

	SequenceStart(&handle->sequence);
}

void AIL_stop_sequence(HSEQUENCE handle)
{
	VoiceLock lock;

	if (handle->sequence.state != VOICE_PLAYING)
		return;
	SequenceSilence(&handle->sequence);
	handle->sequence.state = VOICE_STOPPED;
}

void AIL_resume_sequence(HSEQUENCE handle)
{
	VoiceLock lock;

	if (handle->sequence.state == VOICE_STOPPED)
		handle->sequence.state = VOICE_PLAYING;
}

void AIL_end_sequence(HSEQUENCE handle)
{
	VoiceLock lock;

	SequenceSilence(&handle->sequence);
	handle->sequence.state = VOICE_DONE;
}

DWORD AIL_sequence_status(HSEQUENCE handle)
{
	VoiceLock lock;

	return (DWORD) handle->sequence.state;
}

int AIL_sequence_volume(HSEQUENCE handle)
{
	VoiceLock lock;

	return handle->sequence.volume;
}

// The game always gives 0 milliseconds.
void AIL_set_sequence_volume(HSEQUENCE handle, int volume, int)
{
	VoiceLock lock;

	SequenceVolume(&handle->sequence, volume);
}
