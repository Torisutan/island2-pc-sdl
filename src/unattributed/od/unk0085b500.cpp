// A separate file in ms\Sound\c_src or ms\AIT2BIN\c_src.

#include "unattributed/od/c_hdrs/unk0085b500.h"
#include "Miles.h"
#include "Platform.h"
#include "unk00403e10.h"

int g_unk0x05d51b70;

static int StreamLength(HSTREAM stream)
{
	long length = 0;

	if (stream)
		AIL_stream_ms_position(stream, &length, NULL);
	return length;
}

// Miles calls this at the end of a stream.
// FUNCTION: ISLAND2 0x0085b510
void __stdcall FUN_0085b510(HSTREAM a)
{
	AIL_pause_stream(a, 1);
}

// FUNCTION: ISLAND2 0x0085b523
cUnk85b523::cUnk85b523(HSTREAM a)
{
	if (a) {
		unk0x00 = 0;
		unk0x04 = 0;
	} else
		unk0x04 = 1;
	unk0x0c = a;
	AIL_register_stream_callback(unk0x0c, FUN_0085b510);
	AIL_auto_service_stream(unk0x0c, 1);
}

// FUNCTION: ISLAND2 0x0085b582
cUnk85b523::~cUnk85b523()
{
	if (unk0x0c) {
		AIL_close_stream(unk0x0c);
		unk0x0c = NULL;
	}
}

// Plays the stream once, with the volume of the settings.
// FUNCTION: ISLAND2 0x0085b5ad
void cUnk85b523::FUN_0085b5ad()
{
	int* volumeSetting;

	unk0x00 = 1;
	volumeSetting = FUN_004040cc(22);
	g_unk0x05d51b70 = *volumeSetting;
	FUN_0085b679(g_unk0x05d51b70 * 127 / 100);
	AIL_set_stream_loop_count(unk0x0c, 1);
	AIL_start_stream(unk0x0c);
	if (IsTestMode())
		TestModeStartStream(unk0x0c, StreamLength(unk0x0c));
}

// FUNCTION: ISLAND2 0x0085b610
void cUnk85b523::FUN_0085b610()
{
	AIL_pause_stream(unk0x0c, 1);
}

// FUNCTION: ISLAND2 0x0085b62a
void cUnk85b523::FUN_0085b62a()
{
	AIL_pause_stream(unk0x0c, 0);
}

// FUNCTION: ISLAND2 0x0085b644
void cUnk85b523::FUN_0085b644()
{
	if (unk0x0c) {
		AIL_close_stream(unk0x0c);
		unk0x0c = NULL;
	}
	unk0x04 = 1;
}

// FUNCTION: ISLAND2 0x0085b679
void cUnk85b523::FUN_0085b679(int a)
{
	AIL_set_stream_volume(unk0x0c, a);
}

// FUNCTION: ISLAND2 0x0085b697
void cUnk85b523::FUN_0085b697(int a)
{
	AIL_set_stream_pan(unk0x0c, a);
}

// Whether the stream still plays.
// FUNCTION: ISLAND2 0x0085b6b5
int cUnk85b523::FUN_0085b6b5()
{
	DWORD status;

	status = IsTestMode() ? TestModeStreamStatus(unk0x0c) : AIL_stream_status(unk0x0c);
	if (status == SMP_DONE) {
		unk0x04 = 1;
		return 0;
	}
	unk0x04 = 0;
	unk0x00 = 1;
	return 1;
}
