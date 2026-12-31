#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z14OSD/c_hdrs/GameLoop.h"
#include "Common/Z14OSD/c_hdrs/unk00600fc0.h"
#include "Common/Z14OSD/c_hdrs/unk006011e0.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Load.h"
#include "maths.h"
#include "PCDBG_File.h"
#include "unk00421f40.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDError.h"
#include "SDMode.h"
#include "SDPad.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "SwapText.h"
#include "unk00404a40.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk00418c80.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z14OSD\\c_src\\GameLoop.c"

int g_unk0x05d4da58;
int g_unk0x05d4da5c;

// FUNCTION: ISLAND2 0x00600490
void FUN_00600490(int* a)
{
}

// FUNCTION: ISLAND2 0x00600495
int FUN_00600495(int* a)
{
	return FUN_0086c9bc(a, 0x80, 0);
}

// FUNCTION: ISLAND2 0x006004b4
void FUN_006004b4(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x006004cc
void FUN_006004cc()
{
}

// FUNCTION: ISLAND2 0x006004d1
void FUN_006004d1(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// The dolphin that the original hides. It swims round the place where it lies.
static void SwimDolphin()
{
	static float angle;
	struct sUnk00401b8e* dolphin = &g_unk0x00975e44[62];

	angle += PER_FRAME(0.012f);
	if (angle > 2 * PI)
		angle -= 2 * PI;
	FUN_004221e4(&dolphin->unk0x0c, 0.0f, angle + PI / 2, 0.0f, -687.222f + (float) (sin(angle) * 20.0), (float) (sin(angle * 5.0f) * 1.6) - 1.4f, -33.846f + (float) (cos(angle) * 20.0));
	FUN_0042336a(dolphin->unk0x08, 1.0f);
}

// Runs the zone and returns the next one.
// FUNCTION: ISLAND2 0x00600520
int FUN_00600520()
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	unsigned char won;
	int exitCode;
	int prevStatus = UNSET_INT;
	int zoneState;

	exitCode = 1;
	zoneState = 7;
	fadeTime = 0.0f;
	won = 0;
	FUN_0042c090();
	FUN_0042c710(3);
	FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 236, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_006004b4(&zoneState);
		if (zoneState == 2) {
			FUN_0042a1a0(g_unk0x05d4da98);
			FUN_0042a1a0(g_unk0x05d4daac);
		}
		switch (zoneState) {
		case 2:
			FUN_004410d2();
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_006004d1(&camMatrix);
		switch (zoneState) {
		case 0:
			zoneState = 2;
			break;
		case 2:
		case 6:
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			if (PlatformRestores())
				SwimDolphin();
			break;
		}
		FUN_008849ac();
		FUN_00601010();
		FUN_0041dd4e();
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_004410fd();
		FUN_00445ecf();
		FUN_00881aff();
		if (zoneState != 8) {
			exitCode = FUN_0086d7fd();
			if (exitCode != 1) {
				zoneState = 8;
				prevStatus = exitCode;
				exitCode = 1;
				won = 1;
			}
		}
		switch (zoneState) {
		case 0:
			g_unk0x05d4da58 = 0;
			zoneState = 2;
			break;
		case 1:
			if (g_unk0x00975e80)
				zoneState = 2;
			break;
		case 2:
			if (g_unk0x05d4da58)
				zoneState = 4;
			break;
		case 4:
			if (g_unk0x00975e80) {
				zoneState = 5;
				FUN_0086ccff();
			}
			break;
		case 3:
			menuRes = FUN_00600495(&zoneState);
			switch (menuRes) {
			case -1:
				zoneState = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				zoneState = 8;
				break;
			}
			if (menuRes && zoneState != 8)
				zoneState = FUN_008765c2();
			break;
		case 5:
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d4da58 == 1 ? 1 : 2);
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
			case 1:
				exitCode = g_unk0x05d4da58 == 1 ? 2 : 4;
				break;
			}
			break;
		case 7:
			FUN_00425c20(fadeTime);
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				fadeTime = 1.0f;
				zoneState = 0;
			}
			break;
		case 8:
			FUN_00425c20(fadeTime);
			if (fadeTime > 0.0f)
				fadeTime -= PER_FRAME(0.0625f);
			else {
				fadeTime = 0.0f;
				if (won == 1)
					exitCode = prevStatus;
				else
					exitCode = 0;
				won = 2;
			}
			break;
		}
		if (FUN_00411495(5) != FUN_00411495(89)) {
			g_unk0x05d4da5c = FUN_00411495(5);
			exitCode = 8;
		}
		else if (exitCode == 6)
			g_unk0x05d4da5c = FUN_00404b87();
		FUN_0042aa40(g_unk0x009ccafc);
		if (FUN_0086dbcb()) {
			exitCode = 6;
			g_unk0x05d4da5c = FUN_00404b87();
		}
		if (exitCode != 1)
			FUN_00445316();
		FUN_0042bab0();
		FUN_004248a1();
		FUN_0042430f();
		FUN_0041dfdd();
		if (exitCode != 1 && won != 2) {
			if (zoneState != 8)
				prevStatus = exitCode;
			exitCode = 1;
			won = 1;
			zoneState = 8;
		}
		if (FUN_00404560())
			SDERROR_ASSERT(4, FILE_NAME, 448, ("Windows Shutdown"));
	}
	return exitCode;
}

// Unused space: 4 bytes, here count. The copies of this function in the other zones reserve the same four bytes: 0x62f1d2, 0x57827c.
// FUNCTION: ISLAND2 0x00600ae2
int FUN_00600ae2(int* a)
{
	intptr_t handle;
	int res;
	int count; // not used

	handle = FUN_0041c50d("_data\\z14OSD.bob");
	FUN_0042a3d0("_data\\swaptext\\");
	FUN_0041de22("adv");
	FUN_0041dcf7("oasis", "adv", 0);
	FUN_006011e0();
	FUN_00445342();
	FUN_0086c0ce();
	FUN_00600fc0();
	FUN_00602388();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[4]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_00414ccb();
	FUN_0041a64e(2);
	FUN_0086d840();
	FUN_0041dccf(1);
	res = FUN_00600520();
	FUN_0041dccf(0);
	FUN_0041de76();
	if (!res)
		g_unk0x05d4da5c = -1;
	FUN_0041a83b();
	FUN_0060240d();
	FUN_006011d5();
	FUN_0086c163();
	FUN_00445320();
	FUN_0041de71();
	FUN_0041de27();
	FUN_00429f20();
	FUN_0041aa0d(0);
	if (res == 2 && FUN_00411495(89) == FUN_00404b87())
		FUN_00600490(&g_unk0x05d4da5c);
	FUN_0042a790();
	FUN_0041c84a(handle);
	return g_unk0x05d4da5c;
}
