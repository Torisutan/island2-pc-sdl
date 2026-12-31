#include <stdio.h>
#include <string.h>
#include "Platform.h"
#include "SoundClass.h"
#include "AIT2BFile.h"
#include "Common/CSM/c_hdrs/TDict.h"
#include "DirectMusic.h"
#include "Miles.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "SimpleLList.h"
#include "unk00403e10.h"
#include "unk0085b500.h"
#include "unk00959030.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sound\\c_src\\SoundClass.cpp"

int g_unk0x05d51b08;
int g_unk0x05d51b0c;
unsigned char g_unk0x05d51b10;

// Makes the music silent, or loud again.
// FUNCTION: ISLAND2 0x00857f50
void FUN_00857f50(int a)
{
	g_unk0x009d0d20.FUN_0085a1d7(a);
}

// FUNCTION: ISLAND2 0x00857f63
void FUN_00857f63(float a)
{
	g_unk0x009d0d20.FUN_0085a1f5(a);
}

// Frees the sound effects.
// FUNCTION: ISLAND2 0x00857f76
void cUnk857f76::FUN_00857f76()
{
	int vol;
	int i;
	int* volumeSetting;

	for (i = 0; i < 200; i++) {
		if (unk0x08[i].unk0x08)
			AIL_mem_free_lock(unk0x08[i].unk0x08);
		unk0x08[i].unk0x08 = NULL;
		unk0x08[i].unk0x05 = -1;
		unk0x08[i].unk0x04 = 0;
		unk0x08[i].unk0x00 = -1;
	}
	for (i = 0; i < 200; i++) {
		if (unk0xc88[i].unk0x08)
			AIL_mem_free_lock(unk0xc88[i].unk0x08);
		unk0xc88[i].unk0x08 = NULL;
		unk0xc88[i].unk0x05 = -1;
		unk0xc88[i].unk0x04 = 0;
		unk0xc88[i].unk0x00 = -1;
	}
	FUN_00857f63(1.0f);
	volumeSetting = FUN_004040cc(1);
	vol = *volumeSetting;
	FUN_00858b2c(vol);
}

// FUNCTION: ISLAND2 0x008580c4
void FUN_008580c4()
{
	g_unk0x009d0d50.FUN_00857f76();
}

// Stops the sound effects and frees them.
// FUNCTION: ISLAND2 0x008580d3
void cUnk857f76::FUN_008580d3()
{
	int i;

	for (i = 0; i < 16; i++) {
		if (unk0x1988[i].unk0x00) {
			if (AIL_sample_status(unk0x1988[i].unk0x00) != SMP_DONE)
				AIL_end_sample(unk0x1988[i].unk0x00);
			unk0x1988[i].unk0x04 = -1;
		}
	}
	for (i = 0; i < 16; i++) {
		if (unk0x1908[i].unk0x00) {
			if (AIL_3D_sample_status(unk0x1908[i].unk0x00) != SMP_DONE)
				AIL_end_3D_sample(unk0x1908[i].unk0x00);
			unk0x1908[i].unk0x04 = -1;
		}
	}
	for (i = 0; i < 200; i++) {
		if (unk0x08[i].unk0x08)
			AIL_mem_free_lock(unk0x08[i].unk0x08);
		unk0x08[i].unk0x08 = NULL;
		unk0x08[i].unk0x05 = -1;
		unk0x08[i].unk0x04 = 0;
		unk0x08[i].unk0x00 = -1;
	}
	for (i = 0; i < 200; i++) {
		if (unk0xc88[i].unk0x08)
			AIL_mem_free_lock(unk0xc88[i].unk0x08);
		unk0xc88[i].unk0x08 = NULL;
		unk0xc88[i].unk0x05 = -1;
		unk0xc88[i].unk0x04 = 0;
		unk0xc88[i].unk0x00 = -1;
	}
	unk0x00 = 0;
	unk0x04 = 0;
}

// FUNCTION: ISLAND2 0x008582d6
void FUN_008582d6()
{
	g_unk0x009d0d50.FUN_008580d3();
}

// FUNCTION: ISLAND2 0x008582e5
cUnk857f76::cUnk857f76()
{
	AIL_set_redist_directory("redist\\WIN32");
	AIL_startup();
	unk0x1a3c = 0;
	unk0x1a34 = 0;
	unk0x1a20 = 22050;
	unk0x1a24 = 2;
	unk0x1a28 = 16;
	unk0x1a10.wf.wFormatTag = WAVE_FORMAT_PCM;
	unk0x1a10.wf.nChannels = unk0x1a24;
	unk0x1a10.wf.nSamplesPerSec = unk0x1a20;
	unk0x1a10.wf.nAvgBytesPerSec = unk0x1a20 * (unk0x1a28 / 8) * unk0x1a24;
	unk0x1a10.wf.nBlockAlign = unk0x1a28 / 8 * unk0x1a24;
	unk0x1a10.wBitsPerSample = unk0x1a28;
	unk0x00 = 0;
	unk0x04 = 0;
	unk0x1a68 = NULL;
	g_unk0x05d51b10 = 0;
}

// FUNCTION: ISLAND2 0x00858417
cUnk857f76::~cUnk857f76()
{
	FUN_00440c95(g_unk0x05d51b74);
	AIL_shutdown();
}

// Pauses the sound effects.
// FUNCTION: ISLAND2 0x00858471
void cUnk857f76::FUN_00858471()
{
	int i;

	for (i = 0; i < 16; i++) {
		if (unk0x1988[i].unk0x04 >= 0 && AIL_sample_status(unk0x1988[i].unk0x00) != SMP_DONE)
			AIL_stop_sample(unk0x1988[i].unk0x00);
	}
	for (i = 0; i < 16; i++) {
		if (unk0x1908[i].unk0x04 >= 0 && AIL_3D_sample_status(unk0x1908[i].unk0x00) != SMP_DONE)
			AIL_stop_3D_sample(unk0x1908[i].unk0x00);
	}
}

// Goes on with the sound effects after a pause.
// FUNCTION: ISLAND2 0x0085852c
void cUnk857f76::FUN_0085852c()
{
	int i;

	for (i = 0; i < 16; i++) {
		if (AIL_sample_status(unk0x1988[i].unk0x00) == SMP_STOPPED)
			AIL_resume_sample(unk0x1988[i].unk0x00);
	}
	for (i = 0; i < 16; i++) {
		if (AIL_3D_sample_status(unk0x1908[i].unk0x00) == SMP_STOPPED)
			AIL_resume_3D_sample(unk0x1908[i].unk0x00);
	}
}

// Makes the voices.
// FUNCTION: ISLAND2 0x008585c7
void cUnk857f76::FUN_008585c7()
{
	int i;

	for (i = 0; i < 16; i++) {
		unk0x1988[i].unk0x00 = AIL_allocate_sample_handle(unk0x1a30);
		unk0x1988[i].unk0x04 = -1;
		AIL_init_sample(unk0x1988[i].unk0x00);
	}
	for (i = 0; i < 200; i++) {
		unk0x08[i].unk0x08 = NULL;
		unk0x08[i].unk0x05 = -1;
		unk0x08[i].unk0x04 = 0;
		unk0x08[i].unk0x00 = -1;
	}
	for (i = 0; i < 16; i++) {
		unk0x1908[i].unk0x00 = AIL_allocate_3D_sample_handle(unk0x1a48);
		unk0x1908[i].unk0x04 = -1;
	}
	for (i = 0; i < 200; i++) {
		unk0xc88[i].unk0x08 = NULL;
		unk0xc88[i].unk0x05 = -1;
		unk0xc88[i].unk0x04 = 0;
		unk0xc88[i].unk0x00 = -1;
		unk0xc88[i].unk0x0c = 0;
	}
	unk0x00 = 0;
	unk0x04 = 0;
}

// Frees the voices.
// FUNCTION: ISLAND2 0x00858761
void cUnk857f76::FUN_00858761()
{
	int i;

	for (i = 0; i < 16; i++) {
		if (unk0x1988[i].unk0x00) {
			if (AIL_sample_status(unk0x1988[i].unk0x00) != SMP_DONE)
				AIL_end_sample(unk0x1988[i].unk0x00);
			AIL_release_sample_handle(unk0x1988[i].unk0x00);
			unk0x1988[i].unk0x00 = NULL;
			unk0x1988[i].unk0x04 = -1;
		}
	}
	for (i = 0; i < 16; i++) {
		if (unk0x1908[i].unk0x00) {
			if (AIL_3D_sample_status(unk0x1908[i].unk0x00) != SMP_DONE)
				AIL_end_3D_sample(unk0x1908[i].unk0x00);
			AIL_release_3D_sample_handle(unk0x1908[i].unk0x00);
			unk0x1908[i].unk0x00 = NULL;
			unk0x1908[i].unk0x04 = -1;
		}
	}
	unk0x00 = 0;
	unk0x04 = 0;
}

// Opens the sound hardware.
// FUNCTION: ISLAND2 0x008588a1
void cUnk857f76::FUN_008588a1()
{
	unsigned char available;
	struct sUnk008588a1 data;
	int more;
	int i;
	int maximum;
	HPROENUM next;
	int error;
	cUnk85a0c0<struct sUnk008588a1>* cur;

	next = HPROENUM_FIRST;
	more = 1;
	available = 0;
	AIL_waveOutOpen(&unk0x1a30, NULL, -1, &unk0x1a10.wf);
	while (more) {
		more = AIL_enumerate_3D_providers(&next, &data.unk0x04, &data.unk0x00);
		unk0x1a4c.FUN_00859e20(data);
	}
	// The drivers it can use, the best first.
	const char* providers[7] = {
		"Creative Labs EAX 2 (TM)",
		"Creative Labs EAX (TM)",
		"DirectSound3D Hardware Support",
		"DirectSound3D 7+ Software - Full HRTF",
		"DirectSound3D 7+ Software - Light HRTF",
		"DirectSound3D 7+ Software - Pan and Volume",
		"DirectSound3D Software Emulation",
	};
	for (i = 0; i < 7; i++) {
		cur = unk0x1a4c.FUN_00859e40();
		while (cur) {
			if (strcmp(cur->FUN_00859e60().unk0x00, providers[i]) == 0) {
				error = AIL_open_3D_provider(cur->FUN_00859e60().unk0x04);
				if (error == 0) {
					unk0x1a48 = cur->FUN_00859e60().unk0x04;
					unk0x1a44 = cur->FUN_00859e60().unk0x00;
					i = 8;
					available = 1;
					g_unk0x05d51b10 = 1;
					break;
				}
			}
			cur = cur->FUN_00859e70();
		}
	}
	if (!available)
		return;
	FUN_008597de();
	AIL_3D_provider_attribute(unk0x1a48, "Maximum supported samples", &maximum);
	g_unk0x009d0d20.FUN_0085a223();
	FUN_008585c7();
	// The original does not expect a failure here, and crashes later without a MIDI device.
	if (AIL_midiOutOpen(&unk0x1a5c, NULL, -1))
		unk0x1a5c = NULL;
	unk0x1a58 = NULL;
	if (unk0x1a5c)
		unk0x1a58 = AIL_DLS_open(unk0x1a5c, unk0x1a30, NULL, 0, 22050, 16, 2);
}

// Closes the sound hardware.
// FUNCTION: ISLAND2 0x00858a83
void cUnk857f76::FUN_00858a83()
{
	if (unk0x1a48) {
		AIL_close_3D_provider(unk0x1a48);
		unk0x1a48 = 0;
	}
	g_unk0x009d0d20.FUN_0085abb6();
	FUN_00858761();
	if (unk0x1a58)
		AIL_DLS_close(unk0x1a58, 0);
	if (unk0x1a5c)
		AIL_midiOutClose(unk0x1a5c);
	AIL_waveOutClose(unk0x1a30);
	while (unk0x1a4c.FUN_00859e40())
		unk0x1a4c.FUN_00859fb0(unk0x1a4c.FUN_00859e40());
}

// Gives everything that plays the volume of the settings.
// FUNCTION: ISLAND2 0x00858b2c
void cUnk857f76::FUN_00858b2c(int a)
{
	int* setting;
	int i;
	int gain;

	a = 0;
	setting = FUN_004040cc(1);
	unk0x1a08 = *setting;
	for (i = 0; i < 16; i++) {
		if (unk0x1908[i].unk0x04 > -1) {
			gain = g_unk0x00959030[unk0xc88[i].unk0x00].unk0x04 * unk0x1a08 / 100;
			AIL_set_3D_sample_volume(unk0x1908[i].unk0x00, gain);
		}
	}
	for (i = 0; i < 16; i++) {
		if (unk0x1988[i].unk0x04 > -1) {
			gain = g_unk0x00959030[unk0x08[i].unk0x00].unk0x04 * unk0x1a08 / 100;
			AIL_set_sample_volume(unk0x1988[i].unk0x00, gain);
		}
	}
	FUN_00859d8c();
}

// Follows the volume settings.
// FUNCTION: ISLAND2 0x00858c48
void cUnk857f76::FUN_00858c48()
{
	int vol = 0;
	int* volumeSetting;

	volumeSetting = FUN_004040cc(1);
	if ((unsigned int) (*volumeSetting) != unk0x1a08)
		FUN_00858b2c(vol);
	volumeSetting = FUN_004040cc(0);
	vol = *volumeSetting;
	if (vol != g_unk0x05d51b08) {
		g_unk0x009d0d20.FUN_0085ac5d();
		g_unk0x05d51b08 = vol;
	}
}

// Loads a sound effect. Returns its place in unk0x08.
// FUNCTION: ISLAND2 0x00858cb8
int cUnk857f76::FUN_00858cb8(int a)
{
	int index;

	if (unk0x00 >= 200)
		return 0;
	unk0x08[unk0x00].unk0x00 = a;
	unk0x08[unk0x00].unk0x04 = 0;
	unk0x08[unk0x00].unk0x08 = AIL_file_read(g_unk0x00959030[a].unk0x00, NULL);
	index = unk0x00;
	unk0x00++;
	return index;
}

// Loads a sound effect with a place in the world. Returns its place in unk0xc88.
// FUNCTION: ISLAND2 0x00858d34
int cUnk857f76::FUN_00858d34(int a)
{
	int index;

	if (unk0x04 >= 200)
		return 0;
	unk0xc88[unk0x04].unk0x00 = a;
	unk0xc88[unk0x04].unk0x04 = 0;
	unk0xc88[unk0x04].unk0x08 = AIL_file_read(g_unk0x00959030[a].unk0x00, NULL);
	unk0xc88[unk0x04].unk0x0c = g_unk0x00959030[a].unk0x10;
	index = unk0x04;
	unk0x04++;
	return index;
}

// FUNCTION: ISLAND2 0x00858de7
int cUnk857f76::FUN_00858de7(int a)
{
	return unk0xc88[a].unk0x0c;
}

// Plays a sound effect.
// FUNCTION: ISLAND2 0x00858e04
void cUnk857f76::FUN_00858e04(int a)
{
	int result;
	int volume;
	void* data;
	int i;

	if (!unk0x08[a].unk0x04) {
		for (i = 0; i < 16; i++) {
			if (unk0x1988[i].unk0x04 == -1)
				break;
		}
		if (i < 16) {
			unk0x1988[i].unk0x04 = a;
			AIL_init_sample(unk0x1988[i].unk0x00);
			data = unk0x08[a].unk0x08;
			result = AIL_set_sample_file(unk0x1988[i].unk0x00, data, 0);
			if (!result)
				return;
			AIL_set_sample_playback_rate(unk0x1988[i].unk0x00, g_unk0x00959030[unk0x08[a].unk0x00].unk0x18);
			volume = g_unk0x00959030[unk0x08[a].unk0x00].unk0x04 * unk0x1a08 / 100;
			AIL_set_sample_volume(unk0x1988[i].unk0x00, volume);
			AIL_set_sample_pan(unk0x1988[i].unk0x00, g_unk0x00959030[unk0x08[a].unk0x00].unk0x14);
			AIL_set_sample_loop_count(unk0x1988[i].unk0x00, g_unk0x00959030[unk0x08[a].unk0x00].unk0x08);
			unk0x08[a].unk0x04 = 1;
			unk0x08[a].unk0x05 = i;
			AIL_start_sample(unk0x1988[i].unk0x00);
		}
	} else {
		int channel = unk0x08[a].unk0x05;
		int vol2 = g_unk0x00959030[unk0x08[a].unk0x00].unk0x04 * unk0x1a08 / 100;
		AIL_set_sample_volume(unk0x1988[channel].unk0x00, vol2);
		if (AIL_sample_status(unk0x1988[channel].unk0x00) == SMP_DONE && !AIL_sample_loop_count(unk0x1988[channel].unk0x00))
			AIL_start_sample(unk0x1988[channel].unk0x00);
	}
}

// Plays a sound effect at the place b.
// FUNCTION: ISLAND2 0x00859051
void cUnk857f76::FUN_00859051(int a, float* b)
{
	int result;
	int volume;
	void* data;
	int i;

	if (!unk0xc88[a].unk0x04) {
		for (i = 0; i < 16; i++) {
			if (unk0x1908[i].unk0x04 == -1)
				break;
		}
		if (i < 16) {
			unk0x1908[i].unk0x04 = a;
			data = unk0xc88[a].unk0x08;
			result = AIL_set_3D_sample_file(unk0x1908[i].unk0x00, data);
			if (!result) {
				const char* name = g_unk0x00959030[unk0xc88[a].unk0x00].unk0x00;
				return;
			}
			AIL_set_3D_sample_playback_rate(unk0x1908[i].unk0x00, g_unk0x00959030[unk0xc88[a].unk0x00].unk0x18);
			volume = g_unk0x00959030[unk0xc88[a].unk0x00].unk0x04 * unk0x1a08 / 100;
			AIL_set_3D_sample_volume(unk0x1908[i].unk0x00, volume);
			AIL_set_3D_sample_loop_count(unk0x1908[i].unk0x00, g_unk0x00959030[unk0xc88[a].unk0x00].unk0x08);
			AIL_set_3D_sample_distances(unk0x1908[i].unk0x00, g_unk0x00959030[unk0xc88[a].unk0x00].unk0x10,
				g_unk0x00959030[unk0xc88[a].unk0x00].unk0x0c);
			AIL_set_3D_position(unk0x1908[i].unk0x00, b[0], b[1], b[2]);
			unk0xc88[a].unk0x04 = 1;
			unk0xc88[a].unk0x05 = i;
			AIL_start_3D_sample(unk0x1908[i].unk0x00);
		}
	} else {
		int channel = unk0xc88[a].unk0x05;
		int vol2 = g_unk0x00959030[unk0xc88[a].unk0x00].unk0x04 * unk0x1a08 / 100;
		AIL_set_3D_sample_volume(unk0x1908[channel].unk0x00, vol2);
		if (AIL_3D_sample_status(unk0x1908[channel].unk0x00) == SMP_DONE &&
			!AIL_3D_sample_loop_count(unk0x1908[channel].unk0x00))
			AIL_start_3D_sample(unk0x1908[channel].unk0x00);
	}
}

// Frees the voices whose sound effect has ended.
// FUNCTION: ISLAND2 0x00859306
void cUnk857f76::FUN_00859306()
{
	int i;
	int status;

	for (i = 0; i < 16; i++) {
		if (unk0x1988[i].unk0x04 >= 0 && AIL_sample_status(unk0x1988[i].unk0x00) == SMP_DONE &&
			AIL_sample_loop_count(unk0x1988[i].unk0x00)) {
			unk0x08[unk0x1988[i].unk0x04].unk0x04 = 0;
			unk0x08[unk0x1988[i].unk0x04].unk0x05 = -1;
			unk0x1988[i].unk0x04 = -1;
		}
	}
	for (i = 0; i < 16; i++) {
		if (unk0x1908[i].unk0x04 >= 0) {
			status = AIL_3D_sample_status(unk0x1908[i].unk0x00);
			if (AIL_3D_sample_status(unk0x1908[i].unk0x00) == SMP_DONE && AIL_3D_sample_loop_count(unk0x1908[i].unk0x00)) {
				unk0xc88[unk0x1908[i].unk0x04].unk0x04 = 0;
				unk0xc88[unk0x1908[i].unk0x04].unk0x05 = -1;
				unk0x1908[i].unk0x04 = -1;
			}
		}
	}
	FUN_00858c48();
}

// Stops a sound effect.
// FUNCTION: ISLAND2 0x00859482
void cUnk857f76::FUN_00859482(int a)
{
	int channel = unk0x08[a].unk0x05;

	unk0x08[a].unk0x04 = 0;
	// The original also sets the entry -1.
	if (channel >= 0) {
		AIL_end_sample(unk0x1988[channel].unk0x00);
		unk0x1988[channel].unk0x04 = -1;
	}
	unk0x08[a].unk0x05 = -1;
}

// FUNCTION: ISLAND2 0x008594e9
void cUnk857f76::FUN_008594e9(int a)
{
	int channel = unk0xc88[a].unk0x05;

	unk0xc88[a].unk0x04 = 0;
	// The original also sets the entry -1.
	if (channel >= 0) {
		AIL_end_3D_sample(unk0x1908[channel].unk0x00);
		unk0x1908[channel].unk0x04 = -1;
	}
	unk0xc88[a].unk0x05 = -1;
}

// Meant to return whether a sound effect plays, but the test of the voice is the wrong way round.
// FUNCTION: ISLAND2 0x00859559
int cUnk857f76::FUN_00859559(int a)
{
	int status;
	int channel = unk0x08[a].unk0x05;

	if (channel != -1)
		return 0;
	// The original asks for the entry -1, which is the last one of the array in front.
	status = AIL_sample_status((HSAMPLE) unk0x1908[15].unk0x00);
	if (status == SMP_DONE)
		return 0;
	return 1;
}

// FUNCTION: ISLAND2 0x008595a9
int cUnk857f76::FUN_008595a9(int a)
{
	int status;
	int channel = unk0xc88[a].unk0x05;

	if (channel != -1)
		return 0;
	// The original asks for the entry -1, which is the end of the array in front.
	status = AIL_3D_sample_status((H3DSAMPLE) unk0xc88[199].unk0x08);
	if (status == SMP_DONE)
		return 0;
	return 1;
}

// FUNCTION: ISLAND2 0x008595fc
void cUnk857f76::FUN_008595fc(int a, int b)
{
	int channel = unk0x08[a].unk0x05;

	if (channel >= 0)
		AIL_set_sample_volume(unk0x1988[channel].unk0x00, b);
}

// FUNCTION: ISLAND2 0x0085963a
void cUnk857f76::FUN_0085963a(int a, int b)
{
	int channel = unk0x08[a].unk0x05;

	if (channel >= 0)
		AIL_set_sample_playback_rate(unk0x1988[channel].unk0x00, b);
}

// FUNCTION: ISLAND2 0x00859678
void cUnk857f76::FUN_00859678(int a, int b)
{
	int channel = unk0xc88[a].unk0x05;

	if (channel >= 0)
		AIL_set_3D_sample_volume(unk0x1908[channel].unk0x00, b);
}

// FUNCTION: ISLAND2 0x008596b9
void cUnk857f76::FUN_008596b9(int a, int b)
{
	int channel = unk0x08[a].unk0x05;

	if (channel >= 0)
		AIL_set_sample_pan(unk0x1988[channel].unk0x00, b);
}

// FUNCTION: ISLAND2 0x008596f7
void cUnk857f76::FUN_008596f7(int a, int b, int c)
{
	int channel = unk0xc88[a].unk0x05;

	if (channel >= 0)
		AIL_set_3D_sample_distances(unk0x1908[channel].unk0x00, c, b);
}

// FUNCTION: ISLAND2 0x00859742
int cUnk857f76::FUN_00859742(int a)
{
	float distance = UNSET_FLOAT;
	int channel = unk0xc88[a].unk0x05;

	if (channel >= 0)
		AIL_3D_sample_distances(unk0x1908[channel].unk0x00, &distance, NULL);
	return distance;
}

// FUNCTION: ISLAND2 0x0085978d
void cUnk857f76::FUN_0085978d(int a, float* b)
{
	int channel = unk0xc88[a].unk0x05;

	if (channel >= 0)
		AIL_set_3D_position(unk0x1908[channel].unk0x00, b[0], b[1], b[2]);
}

// FUNCTION: ISLAND2 0x008597de
H3DPOBJECT cUnk857f76::FUN_008597de()
{
	unk0x1a40 = AIL_open_3D_listener(unk0x1a48);
	return unk0x1a40;
}

// Puts the listener somewhere.
// FUNCTION: ISLAND2 0x0085980b
void cUnk857f76::FUN_0085980b(float a, float b, float c)
{
	AIL_set_3D_position(unk0x1a40, a, b, c);
}

// Returns where the listener is.
// FUNCTION: ISLAND2 0x00859834
struct Vector3 cUnk857f76::FUN_00859834()
{
	struct Vector3 p;

	AIL_3D_position(unk0x1a40, &p.x, &p.y, &p.z);
	return p;
}

// Turns the listener.
// FUNCTION: ISLAND2 0x00859876
void cUnk857f76::FUN_00859876(float a, float b, float c, float d, float e, float f)
{
	AIL_set_3D_orientation(unk0x1a40, a, b, c, d, e, f);
}

// FUNCTION: ISLAND2 0x008598ab
void cUnk857f76::FUN_008598ab(H3DPOBJECT a)
{
	float z;
	float y;
	float x;

	AIL_3D_position(a, &x, &y, &z);
}

// Opens a file to play while it is read.
// FUNCTION: ISLAND2 0x008598d0
class cUnk85b523*cUnk857f76::FUN_008598d0(char* a)
{
	class cUnk85b523* stream;

	unk0x1a38 = AIL_open_stream(unk0x1a30, a, 0);
	stream = new (FILE_NAME, 815) cUnk85b523(unk0x1a38);
	return stream;
}

// Makes the file name of a piece of speech.
// FUNCTION: ISLAND2 0x00859975
void cUnk857f76::FUN_00859975(int a, char* b)
{
	const char* name = g_unk0x00968148[a];

	// The original asks for three files that are not there; those of the same speakers with a "b" are, and nothing else plays them.
	if (PlatformRestores() && !strcmp(name, "MAN_1c"))
		name = "MAN_1b";
	else if (PlatformRestores() && !strcmp(name, "MAN_2c"))
		name = "MAN_2b";
	else if (PlatformRestores() && !strcmp(name, "MAN_3c"))
		name = "MAN_3b";
	sprintf(b, "_Data/sounds/speech/English/%s.mp3", name);
}

// Opens a piece of speech.
// FUNCTION: ISLAND2 0x0085999e
class cUnk85b523*cUnk857f76::FUN_0085999e(int a)
{
	class cUnk85b523* stream;
	char name[48];

	if (a >= 0) {
		FUN_00859975(a, name);
		UseLanguageFolder(name);
		unk0x1a38 = AIL_open_stream(unk0x1a30, name, 0);
	} else
		unk0x1a38 = NULL;
	stream = new (FILE_NAME, 863) cUnk85b523(unk0x1a38);
	return stream;
}

// Loads the MIDI file with this name, and its instruments.
// FUNCTION: ISLAND2 0x00859a68
void cUnk857f76::FUN_00859a68(const char* a)
{
	int size;
	int i;

	if (!unk0x1a5c)
		return;
	for (i = 0; i < 6; i++) {
		if (stricmp(a, g_unk0x0096eff8[i].unk0x00) == 0) {
			unk0x1a60 = AIL_file_read(g_unk0x0096eff8[i].unk0x04, NULL);
			AIL_DLS_load_file(unk0x1a58, g_unk0x0096eff8[i].unk0x08, 0);
			size = AIL_file_size("midiList[i].midiName");
			AIL_MIDI_to_XMI(unk0x1a60, size, &unk0x1a64, NULL, 0);
			unk0x1a68 = AIL_allocate_sequence_handle(unk0x1a5c);
			AIL_init_sequence(unk0x1a68, unk0x1a64, 0);
			g_unk0x05d51b0c = g_unk0x0096eff8[i].unk0x0c;
			FUN_00859d8c();
			break;
		}
	}
}

// The same without instruments.
// FUNCTION: ISLAND2 0x00859b76
void cUnk857f76::FUN_00859b76(const char* a)
{
	int size;
	int i;

	if (!unk0x1a5c)
		return;
	for (i = 0; i < 6; i++) {
		if (stricmp(a, g_unk0x0096eff8[i].unk0x00) == 0) {
			unk0x1a60 = AIL_file_read(g_unk0x0096eff8[i].unk0x04, NULL);
			size = AIL_file_size("midiList[i].midiName");
			AIL_MIDI_to_XMI(unk0x1a60, size, &unk0x1a64, NULL, 0);
			unk0x1a68 = AIL_allocate_sequence_handle(unk0x1a5c);
			AIL_init_sequence(unk0x1a68, unk0x1a64, 0);
			g_unk0x05d51b0c = g_unk0x0096eff8[i].unk0x0c;
			FUN_00859d8c();
			break;
		}
	}
}

// Plays the MIDI file, again and again.
// FUNCTION: ISLAND2 0x00859c66
void cUnk857f76::FUN_00859c66()
{
	int* setting;
	int vol;

	if (unk0x1a68) {
		vol = AIL_sequence_volume(unk0x1a68);
		setting = FUN_004040cc(1);
		unk0x1a08 = *setting;
		FUN_00859d8c();
		if (AIL_sequence_status(unk0x1a68) == SEQ_DONE)
			AIL_start_sequence(unk0x1a68);
	}
}

// Stops the MIDI file and frees it.
// FUNCTION: ISLAND2 0x00859cda
void cUnk857f76::FUN_00859cda()
{
	if (unk0x1a68) {
		AIL_end_sequence(unk0x1a68);
		AIL_release_sequence_handle(unk0x1a68);
		unk0x1a68 = NULL;
	}
	AIL_mem_free_lock(unk0x1a60);
	AIL_mem_free_lock(unk0x1a64);
	// Not in the original, which would free them again if there is no next file.
	unk0x1a60 = NULL;
	unk0x1a64 = NULL;
}

// FUNCTION: ISLAND2 0x00859d3e
void cUnk857f76::FUN_00859d3e()
{
	if (unk0x1a68)
		AIL_stop_sequence(unk0x1a68);
}

// FUNCTION: ISLAND2 0x00859d65
void cUnk857f76::FUN_00859d65()
{
	if (unk0x1a68)
		AIL_resume_sequence(unk0x1a68);
}

// FUNCTION: ISLAND2 0x00859d8c
void cUnk857f76::FUN_00859d8c()
{
	int vol;

	if (unk0x1a68) {
		vol = g_unk0x05d51b0c * *FUN_004040cc(1) / 100;
		AIL_set_sequence_volume(unk0x1a68, vol, 0);
	}
}

// FUNCTION: ISLAND2 0x00859ddb
void FUN_00859ddb()
{
}

// FUNCTION: ISLAND2 0x00859de0
void FUN_00859de0()
{
}

// FUNCTION: ISLAND2 0x00859de5
void FUN_00859de5()
{
}

// FUNCTION: ISLAND2 0x00859dea
void FUN_00859dea()
{
}

// SYNTHETIC: ISLAND2 0x00859df0 SYMBOL
// ??0?$cUnk88d954@UsUnk008588a1@@@@QAE@XZ
// SYNTHETIC: ISLAND2 0x00859e20 SYMBOL
// ?FUN_00859e20@?$cUnk88d954@UsUnk008588a1@@@@QAEXAAUsUnk008588a1@@@Z
// SYNTHETIC: ISLAND2 0x00859e40 SYMBOL
// ?FUN_00859e40@?$cUnk88d954@UsUnk008588a1@@@@QAEPAV?$cUnk85a0c0@UsUnk008588a1@@@@XZ
// SYNTHETIC: ISLAND2 0x00859e60 SYMBOL
// ?FUN_00859e60@?$cUnk85a0c0@UsUnk008588a1@@@@QAEAAUsUnk008588a1@@XZ
// SYNTHETIC: ISLAND2 0x00859e70 SYMBOL
// ?FUN_00859e70@?$cUnk85a0c0@UsUnk008588a1@@@@QAEPAV1@XZ
// SYNTHETIC: ISLAND2 0x00859e90 SYMBOL
// ??_G?$cUnk88d954@UsUnk008588a1@@@@UAEPAXI@Z
// SYNTHETIC: ISLAND2 0x00859ec0 SYMBOL
// ??1?$cUnk88d954@UsUnk008588a1@@@@UAE@XZ
// SYNTHETIC: ISLAND2 0x00859f00 SYMBOL
// ?FUN_00859f00@?$cUnk88d954@UsUnk008588a1@@@@QAEPAV?$cUnk85a0c0@UsUnk008588a1@@@@AAUsUnk008588a1@@@Z
// SYNTHETIC: ISLAND2 0x00859fb0 SYMBOL
// ?FUN_00859fb0@?$cUnk88d954@UsUnk008588a1@@@@QAEXPAV?$cUnk85a0c0@UsUnk008588a1@@@@@Z
// SYNTHETIC: ISLAND2 0x0085a070 SYMBOL
// ??_G?$cUnk85a0c0@UsUnk008588a1@@@@QAEPAXI@Z
// SYNTHETIC: ISLAND2 0x0085a0a0 SYMBOL
// ?FUN_0085a0a0@?$cUnk85a0c0@UsUnk008588a1@@@@QAEPAV1@XZ
// SYNTHETIC: ISLAND2 0x0085a0c0 SYMBOL
// ??0?$cUnk85a0c0@UsUnk008588a1@@@@QAE@AAUsUnk008588a1@@PAV0@1@Z
// SYNTHETIC: ISLAND2 0x0085a120 SYMBOL
// ??1?$cUnk85a0c0@UsUnk008588a1@@@@QAE@XZ
