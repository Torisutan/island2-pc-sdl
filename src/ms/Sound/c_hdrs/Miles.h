#ifndef MILES_H
#define MILES_H

// The functions the game uses of mss32.dll, the Miles Sound System. Written from the names the game imports,
// which hold the size of the parameters, and from how the game calls them.

#include <windows.h>
#include <mmsystem.h>

// Only the 32-bit Windows program takes them from the mss32.dll of the game.
#ifdef ISLAND2_DIRECTX
#define MILES(type) extern "C" __declspec(dllimport) type __stdcall
#else
#define MILES(type) extern "C" type __stdcall
#endif

typedef struct _DIG_DRIVER* HDIGDRIVER;
typedef struct _MDI_DRIVER* HMDIDRIVER;
typedef struct _DLSDEVICE* HDLSDEVICE;
typedef struct _DLSFILEID* HDLSFILEID;
typedef struct _SAMPLE* HSAMPLE;
typedef struct _SEQUENCE* HSEQUENCE;
typedef struct _STREAM* HSTREAM;
typedef struct h3DPOBJECT* H3DPOBJECT;
typedef H3DPOBJECT H3DSAMPLE;
typedef DWORD HPROVIDER;
typedef DWORD HPROENUM;

#define HPROENUM_FIRST 0
// The states of a sample or a sequence.
#define SMP_DONE 2
#define SMP_STOPPED 8
#define SEQ_DONE 2

// The library.
MILES(int) AIL_startup();
MILES(void) AIL_shutdown();
MILES(const char*) AIL_set_redist_directory(const char* dir);
MILES(void) AIL_lock();
MILES(void) AIL_unlock();
MILES(void) AIL_mem_free_lock(void* p);
MILES(int) AIL_file_size(const char* name);
MILES(void*) AIL_file_read(const char* name, void* dest);

// Digital sound.
MILES(int) AIL_waveOutOpen(HDIGDRIVER* driver, LPHWAVEOUT* waveOut, int device, LPWAVEFORMAT format);
MILES(void) AIL_waveOutClose(HDIGDRIVER driver);
MILES(void) AIL_get_DirectSound_info(HSAMPLE sample, void** directSound, void** buffer);
MILES(HSAMPLE) AIL_allocate_sample_handle(HDIGDRIVER driver);
MILES(void) AIL_release_sample_handle(HSAMPLE sample);
MILES(void) AIL_init_sample(HSAMPLE sample);
MILES(int) AIL_set_sample_file(HSAMPLE sample, void* file, int block);
MILES(void) AIL_start_sample(HSAMPLE sample);
MILES(void) AIL_stop_sample(HSAMPLE sample);
MILES(void) AIL_resume_sample(HSAMPLE sample);
MILES(void) AIL_end_sample(HSAMPLE sample);
MILES(DWORD) AIL_sample_status(HSAMPLE sample);
MILES(int) AIL_sample_loop_count(HSAMPLE sample);
MILES(void) AIL_set_sample_loop_count(HSAMPLE sample, int count);
MILES(void) AIL_set_sample_volume(HSAMPLE sample, int volume);
MILES(void) AIL_set_sample_pan(HSAMPLE sample, int pan);
MILES(void) AIL_set_sample_playback_rate(HSAMPLE sample, int rate);

// Sound with a place in the world.
MILES(int) AIL_enumerate_3D_providers(HPROENUM* next, HPROVIDER* provider, char** name);
MILES(int) AIL_open_3D_provider(HPROVIDER provider);
MILES(void) AIL_close_3D_provider(HPROVIDER provider);
MILES(void) AIL_3D_provider_attribute(HPROVIDER provider, const char* name, void* value);
MILES(H3DPOBJECT) AIL_open_3D_listener(HPROVIDER provider);
MILES(H3DSAMPLE) AIL_allocate_3D_sample_handle(HPROVIDER provider);
MILES(void) AIL_release_3D_sample_handle(H3DSAMPLE sample);
MILES(int) AIL_set_3D_sample_file(H3DSAMPLE sample, void* file);
MILES(void) AIL_start_3D_sample(H3DSAMPLE sample);
MILES(void) AIL_stop_3D_sample(H3DSAMPLE sample);
MILES(void) AIL_resume_3D_sample(H3DSAMPLE sample);
MILES(void) AIL_end_3D_sample(H3DSAMPLE sample);
MILES(DWORD) AIL_3D_sample_status(H3DSAMPLE sample);
MILES(DWORD) AIL_3D_sample_loop_count(H3DSAMPLE sample);
MILES(void) AIL_set_3D_sample_loop_count(H3DSAMPLE sample, DWORD count);
MILES(void) AIL_set_3D_sample_volume(H3DSAMPLE sample, int volume);
MILES(void) AIL_set_3D_sample_playback_rate(H3DSAMPLE sample, int rate);
MILES(void) AIL_set_3D_sample_distances(H3DSAMPLE sample, float maxDistance, float minDistance);
MILES(void) AIL_3D_sample_distances(H3DSAMPLE sample, float* maxDistance, float* minDistance);
MILES(void) AIL_set_3D_position(H3DPOBJECT object, float x, float y, float z);
MILES(void) AIL_3D_position(H3DPOBJECT object, float* x, float* y, float* z);
MILES(void) AIL_set_3D_orientation(H3DPOBJECT object, float faceX, float faceY, float faceZ, float upX, float upY, float upZ);

// Sound that is read while it plays.
MILES(HSTREAM) AIL_open_stream(HDIGDRIVER driver, char* name, int memory);
MILES(void) AIL_close_stream(HSTREAM stream);
MILES(void) AIL_start_stream(HSTREAM stream);
MILES(void) AIL_pause_stream(HSTREAM stream, int pause);
MILES(void) AIL_auto_service_stream(HSTREAM stream, int on);
MILES(DWORD) AIL_stream_status(HSTREAM stream);
MILES(void) AIL_stream_ms_position(HSTREAM stream, long* length, long* position);
MILES(void) AIL_set_stream_volume(HSTREAM stream, int volume);
MILES(void) AIL_set_stream_pan(HSTREAM stream, int pan);
MILES(void) AIL_set_stream_loop_count(HSTREAM stream, int count);
MILES(void*) AIL_register_stream_callback(HSTREAM stream, void(__stdcall* callback)(HSTREAM stream));

// MIDI.
MILES(int) AIL_midiOutOpen(HMDIDRIVER* driver, LPHMIDIOUT* midiOut, int device);
MILES(void) AIL_midiOutClose(HMDIDRIVER driver);
MILES(HDLSDEVICE) AIL_DLS_open(HMDIDRIVER midi, HDIGDRIVER digital, char* library, DWORD flags, DWORD rate, int bits, int channels);
MILES(void) AIL_DLS_close(HDLSDEVICE device, DWORD flags);
MILES(HDLSFILEID) AIL_DLS_load_file(HDLSDEVICE device, const char* name, DWORD flags);
MILES(int) AIL_MIDI_to_XMI(void* midi, DWORD size, void** xmi, DWORD* xmiSize, int flags);
MILES(HSEQUENCE) AIL_allocate_sequence_handle(HMDIDRIVER driver);
MILES(void) AIL_release_sequence_handle(HSEQUENCE sequence);
MILES(int) AIL_init_sequence(HSEQUENCE sequence, void* xmi, int number);
MILES(void) AIL_start_sequence(HSEQUENCE sequence);
MILES(void) AIL_stop_sequence(HSEQUENCE sequence);
MILES(void) AIL_resume_sequence(HSEQUENCE sequence);
MILES(void) AIL_end_sequence(HSEQUENCE sequence);
MILES(DWORD) AIL_sequence_status(HSEQUENCE sequence);
MILES(int) AIL_sequence_volume(HSEQUENCE sequence);
MILES(void) AIL_set_sequence_volume(HSEQUENCE sequence, int volume, int milliseconds);

#endif
