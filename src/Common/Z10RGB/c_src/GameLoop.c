#include <windows.h>

#include "compiler.h"
#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z10RGB/c_hdrs/GameLoop.h"
#include "Common/Z10RGB/c_hdrs/Init.h"
#include "Common/Z10RGB/c_hdrs/PepSwitc.h"
#include "Common/Z10RGB/c_hdrs/rgbgame.h"
#include "Common/Z10RGB/c_hdrs/unk005354d0.h"
#include "Common/Z10RGB/c_hdrs/unk00535600.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "PCDBG_File.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDError.h"
#include "SDMode.h"
#include "SDPad.h"
#include "SDText.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "unk00404a40.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk004335a0.h"
#include "unk00444330.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z10RGB\\c_src\\GameLoop.c"

int g_unk0x05d4c85c;
int g_unk0x05d4c860;
int g_unk0x05d4c868;
int g_unk0x05d4c86c;

// FUNCTION: ISLAND2 0x00533250
int FUN_00533250(int* a)
{
	return FUN_0086c9bc(a, 64, 1);
}

// FUNCTION: ISLAND2 0x0053326c
void FUN_0053326c(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x00533284
void FUN_00533284()
{
	FUN_00533f62();
}

// FUNCTION: ISLAND2 0x00533295
void FUN_00533295(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
}

// FUNCTION: ISLAND2 0x005332e4
void FUN_005332e4(int* a)
{
	if (g_unk0x05d4c908 == 4) {
		FUN_004114b7(83, 1);
		FUN_00404b52();
	}
	else
		FUN_00404a96();
	*a = FUN_00404b87();
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x0053331b
int FUN_0053331b(int* a)
{
	int menuRes;
	float fadeTime;
	int nextZone;
	char won;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int zoneState;

	exitCode = 1;
	zoneState = 0;
	fadeTime = 0.0f;
	won = 0;
	handle = FUN_0041c50d("_data\\z10RGB.bob");
	FUN_0041de22("cas");
	FUN_0041dcf7("cedric", "rgb", "rgb1");
	FUN_00535600();
	FUN_00445342();
	FUN_0086c0ce();
	FUN_0042c090();
	FUN_0042c710(4);
	FUN_0042c710(38);
	FUN_00535a9b();
	FUN_004335a0();
	FUN_005354d0();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[146]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_0041abfe(&g_unk0x00975e44[146], 1);
restart:
	g_unk0x05d4c868 = 0;
	zoneState = 7;
	exitCode = 1;
	FUN_0041dccf(1);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 147, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_0053326c(&zoneState);
		switch (zoneState) {
		case 2:
		case 4:
			FUN_00538121();
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			FALLTHROUGH;
		default:
			FUN_00533295(&g_unk0x05d4c890);
			switch (zoneState) {
			case 2:
			case 4:
				FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
				FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
				break;
			}
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x05d4c890, &g_unk0x009ccb18);
		FUN_00533284();
		FUN_00538287();
		FUN_004298d0(&g_unk0x05d4c890);
		FUN_00881aff();
		switch (zoneState) {
		case 0:
			g_unk0x05d4c86c = 0;
			zoneState = 1;
			break;
		case 1:
			FUN_00536a02();
			if (!g_unk0x05d4c868) {
				FUN_00421c4d(g_unk0x05d4c9f0, "HOLOA", &g_unk0x05d4c860);
				FUN_0041dd01(g_unk0x05d4c860, -1);
				g_unk0x05d4c868 = 1;
			}
			if (g_unk0x00975e80) {
				g_unk0x05d4c908 = 1;
				FUN_0041ddd0(0);
				zoneState = 9;
			}
			break;
		case 2:
			FUN_00536a46();
			FUN_00445ecf();
			if (g_unk0x05d4c86c)
				zoneState = 4;
			break;
		case 4:
			FUN_00536a46();
			if (g_unk0x00975e80) {
				zoneState = 5;
				FUN_0086ccff();
				FUN_0041ddd0(0);
			}
			break;
		case 3:
			menuRes = FUN_0086c9bc(&zoneState, 64, 1);
			switch (menuRes) {
			case -1:
				exitCode = 0;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				exitCode = 4;
				break;
			}
			if (menuRes)
				zoneState = FUN_008765c2();
			switch (exitCode) {
			case 0:
			case 4:
				prevStatus = exitCode;
				exitCode = 1;
				zoneState = 8;
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d4c908 == 4 ? 1 : 2);
			switch (menuRes) {
			case -1:
				prevStatus = 0;
				zoneState = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				prevStatus = 4;
				zoneState = 8;
				break;
			case 1:
				exitCode = 2;
				won = 1;
				prevStatus = exitCode;
				exitCode = 1;
				zoneState = 8;
				break;
			}
			break;
		case 7:
			FUN_00425c20(fadeTime);
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				fadeTime = 1.0f;
				FUN_00429d30(4.0f, 100.0f, 600.0f, 300.0f, 0xff9966, 1);
				g_unk0x008929ac = 4.0f;
				zoneState = 0;
			}
			break;
		case 8:
			FUN_00425c20(fadeTime);
			if (fadeTime > 0.0f)
				fadeTime -= PER_FRAME(0.0625f);
			else {
				fadeTime = 0.0f;
				exitCode = prevStatus;
			}
			break;
		case 9:
			if (g_unk0x00975e80) {
				zoneState = 2;
				FUN_00429ee0(g_unk0x05d4c9e4);
			}
			FUN_00444e42(g_unk0x05d4c9f0, 11);
			break;
		}
		if (FUN_00411495(5) != FUN_00411495(89)) {
			nextZone = FUN_00411495(5);
			exitCode = 8;
		}
		else if (exitCode == 6)
			nextZone = FUN_00404b87();
		FUN_0042aa40(g_unk0x009ccafc);
		if (FUN_0086dbcb()) {
			exitCode = 6;
			nextZone = FUN_00404b87();
		}
		if (exitCode != 1)
			FUN_00445316();
		FUN_0042bab0();
		FUN_004248a1();
		FUN_0042430f();
		FUN_0041dfdd();
		if (FUN_00404560())
			SDERROR_ASSERT(4, FILE_NAME, 411, ("Windows Shutdown"));
	}
	FUN_0041de76();
	if (exitCode == 3) {
		FUN_00429d30(4.0f, 100.0f, 100.0f, 90.0f, 0, 1);
		g_unk0x008929ac = 4.0f;
		FUN_00535bb7();
		FUN_005354d0();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_00535bfb();
	FUN_0086c163();
	FUN_00445320();
	FUN_005358ea();
	FUN_005358cf();
	FUN_0041de71();
	FUN_0041de27();
	FUN_0041aa0d(0);
	FUN_00429f20();
	if (exitCode == 0)
		nextZone = -1;
	else
		FUN_00404cb4(&nextZone, exitCode == 2, g_unk0x05d4c908 == 4);
	FUN_0041c84a(handle);
	return nextZone;
}
