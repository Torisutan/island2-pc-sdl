#include <windows.h>

#include "compiler.h"
#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z02LGI/c_hdrs/GameLoop.h"
#include "Common/Z02LGI/c_hdrs/LGI_FSM.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z02LGI/c_hdrs/unk0044b7b0.h"
#include "Common/Z02LGI/c_hdrs/unk00450310.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Load.h"
#include "PCDBG_File.h"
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

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\GameLoop.c"

int g_unk0x05d49da0;

// FUNCTION: ISLAND2 0x0044a170
void FUN_0044a170(int* a)
{
}

// FUNCTION: ISLAND2 0x0044a175
void FUN_0044a175(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x0044a18d
int FUN_0044a18d(int* a)
{
	return FUN_0086c9bc(a, 128, 0);
}

// FUNCTION: ISLAND2 0x0044a1ac
void FUN_0044a1ac(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// FUNCTION: ISLAND2 0x0044a1fb
void FUN_0044a1fb()
{
	int state;

	state = FUN_00411495(88);
	if (state == 6 && FUN_00411495(278))
		FUN_004114b7(288, 2);
}

// Unused space: timer, which is set and never read.
// FUNCTION: ISLAND2 0x0044a247
int FUN_0044a247(int* a)
{
	int menuRes;
	int stage;
	int zoneState;
	float fadeTime;
	int nextLevel;
	unsigned char won;
	intptr_t handle;
	int task;
	int prevStatus = UNSET_INT;
	int exitCode;
	int timer;
	struct Matrix4 camMatrix;

	exitCode = 1;
	nextLevel = -10;
	zoneState = 7;
	fadeTime = 0.0f;
	timer = 0;
	won = 0;
	handle = FUN_0041c50d("_data\\z02LGI.bob");
	FUN_0042a3d0("_data\\swaptext\\");
	FUN_0042c090();
	FUN_0042c710(4);
	FUN_0042c710(5);
	FUN_0042c710(6);
	FUN_0042c710(390);
	FUN_0042c710(391);
	FUN_0044aace();
	FUN_00445342();
	FUN_0086c0ce();
	FUN_0044da05();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[16]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_00414ccb();
	FUN_0041a64e(0);
	FUN_0086d840();
	FUN_0041abfe(&g_unk0x00975e44[16], 1);
	FUN_004114b7(288, exitCode);
	stage = FUN_00411495(88);
	exitCode = 1;
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 133, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_0044a175(&zoneState);
		switch (zoneState) {
		case 2:
			FUN_004410d2();
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			FALLTHROUGH;
		default:
			FUN_0041dd4e();
			FUN_0044a1ac(&camMatrix);
			switch (zoneState) {
			case 0:
				zoneState = 2;
				break;
			case 2:
			case 6:
				FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
				FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
				break;
			}
			break;
		}
		FUN_008849ac();
		FUN_004504ad();
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_00881aff();
		FUN_004298d0(&camMatrix);
		FUN_004410fd();
		FUN_00445ecf();
		switch (zoneState) {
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
				exitCode = prevStatus;
				won = 2;
			}
			break;
		case 0:
			g_unk0x05d49da0 = 0;
			zoneState = 1;
			break;
		case 1:
			if (g_unk0x00975e80)
				zoneState = 2;
			break;
		case 2:
			FUN_00445ecf();
			if (g_unk0x05d49da0)
				zoneState = 4;
			break;
		case 4:
			if (g_unk0x00975e80) {
				zoneState = 5;
				FUN_0086ccff();
			}
			break;
		case 3:
			menuRes = FUN_0044a18d(&zoneState);
			switch (menuRes) {
			case -1:
				prevStatus = 0;
				zoneState = 8;
				break;
			case -2:
				prevStatus = 3;
				zoneState = 8;
				break;
			case -3:
				prevStatus = 4;
				zoneState = 8;
				break;
			}
			if (menuRes && zoneState != 8)
				zoneState = FUN_008765c2();
			break;
		case 5:
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d49da0 == 1 ? 1 : 2);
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
				exitCode = g_unk0x05d49da0 == 1 ? 2 : 4;
				break;
			}
			break;
		}
		if (zoneState != 8) {
			if (exitCode)
				exitCode = FUN_0086d7fd();
			task = FUN_00411495(88);
			if (task != stage && exitCode == 1)
				exitCode = FUN_0044e5a0(&nextLevel, &stage, task);
			if (exitCode != 1) {
				zoneState = 8;
				prevStatus = exitCode;
				exitCode = 1;
				won = 1;
			}
		}
		if (FUN_00411495(5) != FUN_00411495(89)) {
			nextLevel = FUN_00411495(5);
			exitCode = 8;
		}
		else if (exitCode == 6)
			nextLevel = FUN_00404b87();
		FUN_0042aa40(g_unk0x009ccafc);
		if (FUN_0086dbcb()) {
			exitCode = 6;
			nextLevel = FUN_00404b87();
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
			SDERROR_ASSERT(4, FILE_NAME, 359, ("Windows Shutdown"));
	}
	if (!exitCode)
		nextLevel = -1;
	else if (nextLevel == -10)
		nextLevel = FUN_00411495(5);
	FUN_0041a83b();
	FUN_0086c163();
	FUN_0042a790();
	FUN_0044e57d();
	FUN_0086d724();
	FUN_0086cef0();
	FUN_0041aa0d(0);
	if (exitCode == 2 && FUN_00411495(89) == FUN_00404b87())
		FUN_0044a170(&nextLevel);
	FUN_00445320();
	FUN_0041c84a(handle);
	return nextLevel;
}
