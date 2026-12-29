// A separate file; its folder is unknown.
#include <crtdbg.h>

#include "Collision.h"
#include "Convert.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "Platform.h"
#include "SDError.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "SDPad.h"
#include "SDText.h"
#include "SoundClass.h"
#include "unk004010d0.h"
#include "unk00404210.h"
#include "unk00404a40.h"
#include "unk00404d20.h"
#include "unk00411490.h"
#include "unk004118b0.h"
#include "unk00412d60.h"
#include "unk0041dcc0.h"

// GLOBAL: ISLAND2 0x00975fb8
_CrtMemState g_unk0x00975fb8;
// GLOBAL: ISLAND2 0x00975fec
_CrtMemState g_unk0x00975fec;
// GLOBAL: ISLAND2 0x00976020
_CrtMemState g_unk0x00976020;
struct sUnk00421226* g_unk0x00976054;

// FUNCTION: ISLAND2 0x00404d20
void FUN_00404d20()
{
	FUN_0041f3cd();
	FUN_0041c3bd(0);
	FUN_0041c1ee(5);
	FUN_0041c443();
}

// FUNCTION: ISLAND2 0x00404d43
void FUN_00404d43()
{
	FUN_00421136(FUN_00404d20);
	FUN_0041c35c(0);
	FUN_0042002b(1);
}

// Evidence: the goto shows as a jump that stands on its own behind the return.
// FUNCTION: ISLAND2 0x00404d69
void FUN_00404d69()
{
	int zone;
	int newZone;
	int x;
	int loaded;

	_CrtMemCheckpoint(&g_unk0x00975fb8);
	FUN_00411740();
	FUN_0041178a();
	zone = FUN_00404b87();
	if (PlatformStartZone() >= 0)
		zone = PlatformStartZone();
	FUN_004114b7(0x59, zone);
	FUN_00429650();
	g_unk0x00976054 = FUN_00421226("_DATA/messages/FE/English/STD.str");
	do {
		if (!g_unk0x0088f8b0[zone].unk0x00) {
			FUN_00404b52();
			newZone = FUN_00404b87();
			FUN_004114b7(0xa3, zone);
			FUN_004114b7(0x59, newZone);
			zone = newZone;
			goto next;
		}
		FUN_0041170d();
		FUN_0041c35c(1);
		FUN_0043e55b();
		FUN_004118b0();
		FUN_004114b7(5, zone);
		g_unk0x008929a8 = g_unk0x008929a4;
		FUN_004114b7(0x63, 0);
		FUN_004114b7(0x53, 0);
		while (!FUN_00408540())
			;
		FUN_0041c1ee(3);
		FUN_008580c4();
		newZone = g_unk0x0088f8b0[zone].unk0x00(&x);
		FUN_00425c20(0.0f);
		FUN_008582d6();
		FUN_0041c1ee(3);
		if (newZone == -1) {
			newZone = 0;
			FUN_004114b7(0x58, 0);
		}
		loaded = FUN_00414c59();
		if (loaded != -1)
			newZone = loaded;
		FUN_004114b7(0xa3, zone);
		FUN_004114b7(0x59, newZone);
		zone = newZone;
		FUN_0043e4f0();
		FUN_00429650();
		FUN_00411876();
		FUN_0041c3bd(1);
	next:;
	} while (newZone >= 0);
	FUN_0041dce3();
	FUN_004216f7(g_unk0x00976054);
	_CrtMemCheckpoint(&g_unk0x00975fec);
	if (_CrtMemDifference(&g_unk0x00976020, &g_unk0x00975fb8, &g_unk0x00975fec))
		_CrtDumpMemoryLeaks();
}

// FUNCTION: ISLAND2 0x00404f49
void FUN_00404f49(int a)
{
	if (a) {
		FUN_0042002b(0);
		FUN_004081d0();
	}
	else {
		g_unk0x00975d28 = 1;
		FUN_00408310();
		FUN_0042002b(1);
		g_unk0x00975d28 = 0;
	}
}

// FUNCTION: ISLAND2 0x00404f88
void FUN_00404f88()
{
	g_unk0x00975d28 = 1;
	FUN_004081d0();
	FUN_00401982();
}
