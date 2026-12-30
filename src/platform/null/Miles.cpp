// The functions of the Miles Sound System without sound, for systems that lack it. Samples have ended as soon as they start. Streams last as long as
// their files, because the story waits for the end of speech.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Miles.h"
#include "Platform.h"

struct _SAMPLE {
	int loops;
};

struct h3DPOBJECT {
	int loops;
	float maxDistance;
	float minDistance;
	float x;
	float y;
	float z;
};

struct _STREAM {
	// In milliseconds, and when it started.
	int length;
	unsigned long start;
	int started;
	int paused;
	// How far it was when it was paused.
	unsigned long played;
	// 0: for ever.
	int loops;
};

static int driver;

template <class T> static T* New()
{
	return (T*) calloc(1, sizeof(T));
}

int AIL_startup() { return 1; }
void AIL_shutdown() {}
char* AIL_set_redist_directory(char* dir) { return dir; }
void AIL_lock() {}
void AIL_unlock() {}
void AIL_mem_free_lock(void* p) { free(p); }

int AIL_file_size(char* name)
{
	FILE* file = PlatformOpen(name, "rb");
	int size;

	if (!file)
		return 0;
	fseek(file, 0, SEEK_END);
	size = ftell(file);
	fclose(file);
	return size;
}

void* AIL_file_read(char* name, void* dest)
{
	FILE* file = PlatformOpen(name, "rb");
	int size;

	if (!file)
		return NULL;
	fseek(file, 0, SEEK_END);
	size = ftell(file);
	rewind(file);
	if (!dest)
		dest = malloc(size + 1);
	if (dest && (int) fread(dest, 1, size, file) != size)
		dest = NULL;
	fclose(file);
	return dest;
}

int AIL_waveOutOpen(HDIGDRIVER* out, LPHWAVEOUT* waveOut, int device, LPWAVEFORMAT format)
{
	*out = (HDIGDRIVER) &driver;
	return 0;
}

void AIL_waveOutClose(HDIGDRIVER) {}

void AIL_get_DirectSound_info(HSAMPLE, void** directSound, void** buffer)
{
	*directSound = NULL;
	*buffer = NULL;
}

HSAMPLE AIL_allocate_sample_handle(HDIGDRIVER) { return New<_SAMPLE>(); }
void AIL_release_sample_handle(HSAMPLE sample) { free(sample); }
void AIL_init_sample(HSAMPLE sample) { sample->loops = 1; }
int AIL_set_sample_file(HSAMPLE, void* file, int) { return file != NULL; }
void AIL_start_sample(HSAMPLE) {}
void AIL_stop_sample(HSAMPLE) {}
void AIL_resume_sample(HSAMPLE) {}
void AIL_end_sample(HSAMPLE) {}
DWORD AIL_sample_status(HSAMPLE) { return SMP_DONE; }
int AIL_sample_loop_count(HSAMPLE sample) { return sample->loops; }
void AIL_set_sample_loop_count(HSAMPLE sample, int count) { sample->loops = count; }
void AIL_set_sample_volume(HSAMPLE, int) {}
void AIL_set_sample_pan(HSAMPLE, int) {}
void AIL_set_sample_playback_rate(HSAMPLE, int) {}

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
void AIL_3D_provider_attribute(HPROVIDER, char*, void* value) { *(int*) value = 16; }
H3DPOBJECT AIL_open_3D_listener(HPROVIDER) { return New<h3DPOBJECT>(); }

H3DSAMPLE AIL_allocate_3D_sample_handle(HPROVIDER)
{
	H3DSAMPLE sample = New<h3DPOBJECT>();

	if (sample)
		sample->loops = 1;
	return sample;
}

void AIL_release_3D_sample_handle(H3DSAMPLE sample) { free(sample); }
int AIL_set_3D_sample_file(H3DSAMPLE, void* file) { return file != NULL; }
void AIL_start_3D_sample(H3DSAMPLE) {}
void AIL_stop_3D_sample(H3DSAMPLE) {}
void AIL_resume_3D_sample(H3DSAMPLE) {}
void AIL_end_3D_sample(H3DSAMPLE) {}
DWORD AIL_3D_sample_status(H3DSAMPLE) { return SMP_DONE; }
DWORD AIL_3D_sample_loop_count(H3DSAMPLE sample) { return sample->loops; }
void AIL_set_3D_sample_loop_count(H3DSAMPLE sample, DWORD count) { sample->loops = count; }
void AIL_set_3D_sample_volume(H3DSAMPLE, int) {}
void AIL_set_3D_sample_playback_rate(H3DSAMPLE, int) {}

void AIL_set_3D_sample_distances(H3DSAMPLE sample, float maxDistance, float minDistance)
{
	sample->maxDistance = maxDistance;
	sample->minDistance = minDistance;
}

void AIL_3D_sample_distances(H3DSAMPLE sample, float* maxDistance, float* minDistance)
{
	if (maxDistance)
		*maxDistance = sample->maxDistance;
	if (minDistance)
		*minDistance = sample->minDistance;
}

void AIL_set_3D_position(H3DPOBJECT object, float x, float y, float z)
{
	if (!object)
		return;
	object->x = x;
	object->y = y;
	object->z = z;
}

void AIL_3D_position(H3DPOBJECT object, float* x, float* y, float* z)
{
	*x = object ? object->x : 0.0f;
	*y = object ? object->y : 0.0f;
	*z = object ? object->z : 0.0f;
}

void AIL_set_3D_orientation(H3DPOBJECT, float, float, float, float, float, float) {}

static unsigned int Number(const unsigned char* bytes, int size)
{
	unsigned int number = 0;

	while (size--)
		number = number << 8 | bytes[size];
	return number;
}

// The length of a WAV file in milliseconds, or 0. The speech is MP3 in such files. For MP3, Miles divides the size of the whole file by the bit rate,
// which gives 36 ms more than the data has; the story waits as long.
static int Length(FILE* file)
{
	unsigned char head[16];
	unsigned int bytesPerSecond = 0;
	unsigned int format = 0;
	unsigned int size;

	if (fread(head, 1, 12, file) != 12 || memcmp(head, "RIFF", 4) || memcmp(head + 8, "WAVE", 4))
		return 0;
	while (fread(head, 1, 8, file) == 8) {
		size = Number(head + 4, 4);
		if (!memcmp(head, "data", 4) && format == 0x55 && bytesPerSecond) {
			fseek(file, 0, SEEK_END);
			return (int) ((ftell(file) * 1000LL + bytesPerSecond / 2) / bytesPerSecond);
		}
		if (!memcmp(head, "data", 4))
			return bytesPerSecond ? (int) ((long long) size * 1000 / bytesPerSecond) : 0;
		if (!memcmp(head, "fmt ", 4) && size >= 16) {
			if (fread(head, 1, 16, file) != 16)
				return 0;
			format = Number(head, 2);
			bytesPerSecond = Number(head + 8, 4);
			size -= 16;
		}
		if (fseek(file, size + (size & 1), SEEK_CUR))
			return 0;
	}
	return 0;
}

HSTREAM AIL_open_stream(HDIGDRIVER, char* name, int)
{
	FILE* file = PlatformOpen(name, "rb");
	HSTREAM stream;

	if (!file)
		return NULL;
	stream = New<_STREAM>();
	if (stream) {
		stream->length = Length(file);
		stream->loops = 1;
	}
	fclose(file);
	return stream;
}

void AIL_close_stream(HSTREAM stream) { free(stream); }

void AIL_start_stream(HSTREAM stream)
{
	if (!stream)
		return;
	stream->started = 1;
	stream->paused = 0;
	stream->start = PlatformTicks();
}

void AIL_pause_stream(HSTREAM stream, int pause)
{
	if (!stream || !stream->started || stream->paused == pause)
		return;
	if (pause)
		stream->played = PlatformTicks() - stream->start;
	else
		stream->start = PlatformTicks() - stream->played;
	stream->paused = pause;
}

void AIL_auto_service_stream(HSTREAM, int) {}

DWORD AIL_stream_status(HSTREAM stream)
{
	if (!stream || !stream->started)
		return SMP_DONE;
	if (stream->paused)
		return SMP_STOPPED;
	if (stream->length && (!stream->loops || PlatformTicks() - stream->start < (unsigned long) stream->length * stream->loops))
		return 4;
	return SMP_DONE;
}

void AIL_stream_ms_position(HSTREAM stream, long* length, long* position)
{
	if (length)
		*length = stream ? stream->length : 0;
	if (position)
		*position = 0;
}

void AIL_set_stream_volume(HSTREAM, int) {}
void AIL_set_stream_pan(HSTREAM, int) {}

void AIL_set_stream_loop_count(HSTREAM stream, int count)
{
	if (stream)
		stream->loops = count;
}

void* AIL_register_stream_callback(HSTREAM, void(__stdcall*)(HSTREAM)) { return NULL; }

// There is no MIDI device, so the game does not call the rest.
int AIL_midiOutOpen(HMDIDRIVER*, LPHMIDIOUT*, int) { return 1; }
void AIL_midiOutClose(HMDIDRIVER) {}
HDLSDEVICE AIL_DLS_open(HMDIDRIVER, HDIGDRIVER, char*, DWORD, DWORD, int, int) { return NULL; }
void AIL_DLS_close(HDLSDEVICE, DWORD) {}
HDLSFILEID AIL_DLS_load_file(HDLSDEVICE, char*, DWORD) { return NULL; }
int AIL_MIDI_to_XMI(void*, DWORD, void**, DWORD*, int) { return 0; }
HSEQUENCE AIL_allocate_sequence_handle(HMDIDRIVER) { return NULL; }
void AIL_release_sequence_handle(HSEQUENCE) {}
int AIL_init_sequence(HSEQUENCE, void*, int) { return 0; }
void AIL_start_sequence(HSEQUENCE) {}
void AIL_stop_sequence(HSEQUENCE) {}
void AIL_resume_sequence(HSEQUENCE) {}
void AIL_end_sequence(HSEQUENCE) {}
DWORD AIL_sequence_status(HSEQUENCE) { return SEQ_DONE; }
int AIL_sequence_volume(HSEQUENCE) { return 0; }
void AIL_set_sequence_volume(HSEQUENCE, int, int) {}
