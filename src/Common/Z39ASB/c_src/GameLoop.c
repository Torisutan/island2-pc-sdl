#include <stdio.h>
#include <windows.h>

#include "Restored.h"
#include "compiler.h"
#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z39ASB/c_hdrs/GameLoop.h"
#include "Common/Z39ASB/c_hdrs/Init.h"
#include "Common/Z39ASB/c_hdrs/Shuttle.h"
#include "Common/Z39ASB/c_hdrs/unk006e2140.h"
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
#include "unk00404d20.h"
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
#include "unk00444330.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z39ASB\\c_src\\GameLoop.c"

// FUNCTION: ISLAND2 0x006e0bc0
void FUN_006e0bc0()
{
}

// FUNCTION: ISLAND2 0x006e0bc5
int FUN_006e0bc5(int* a)
{
	return FUN_0086c9bc(a, 64, 1);
}

// FUNCTION: ISLAND2 0x006e0be1
void FUN_006e0be1(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x006e0bf9
void FUN_006e0bf9(struct Matrix4* a)
{
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
}

// FUNCTION: ISLAND2 0x006e0c48
void FUN_006e0c48()
{
	FUN_0044472d(22, 20, 0);
	FUN_004299c0(g_unk0x05d4fcf0, 2, 1, 1);
	FUN_004299c0(g_unk0x05d4fcf4, 2, 1, 1);
	FUN_004299c0(g_unk0x05d4fcf8, 2, 1, 1);
	g_unk0x009ccb18.unk0x00.x = g_unk0x00975e44[1].unk0x0c.x;
	g_unk0x009ccb18.unk0x00.y = g_unk0x00975e44[1].unk0x0c.y;
	g_unk0x009ccb18.unk0x00.z = g_unk0x00975e44[1].unk0x0c.z - 400.0f;
	FUN_00421cc4(g_unk0x05d4e494, g_unk0x05d4fce8, "OGSGAB13", 1, 0, 320, 200, 30);
}

// FUNCTION: ISLAND2 0x006e0d04
void FUN_006e0d04()
{
	int medal;
	char text[12];
	int result;

	FUN_0044472d(22, 20, 0);
	sprintf(text, "%5d", g_unk0x05d4e4b0);
	FUN_0042a1b0(g_unk0x05d4fcd8);
	FUN_00421cc4(0, g_unk0x05d4fce8, text, 1, 0, 320, 100, 30);
	result = FUN_00411495(252);
	if (result != 2) {
		medal = FUN_00411495(258);
		switch (medal) {
		case 0:
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d4fce8, "SGBRONZE", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4e494, g_unk0x05d4fce8, "OGSGAB03", 1, 0, 320, 200, 30);
			if (FUN_00411495(68) < 1)
				FUN_004114b7(68, 1);
			break;
		case 1:
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d4fce8, "SGSILVER", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4e494, g_unk0x05d4fce8, "OGSGAB02", 1, 0, 320, 200, 30);
			if (FUN_00411495(68) < 2)
				FUN_004114b7(68, 2);
			break;
		case 2:
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d4fce8, "SGGOLD", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4e494, g_unk0x05d4fce8, "OGSGAB01", 1, 0, 320, 200, 30);
			if (FUN_00411495(68) < 3)
				FUN_004114b7(68, 3);
			break;
		}
	}
	else
		FUN_00421cc4(g_unk0x05d4e494, g_unk0x05d4fce8, "OGSGAB04", 1, 0, 320, 200, 30);
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x006e0f56
int FUN_006e0f56(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	int award;
	int k;
	int nextLevel;
	char won;
	int soundId;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int ending;
	int loop;
	int zoneState;

	exitCode = 1;
	zoneState = 0;
	fadeTime = 0.0f;
	won = 0;
	FUN_0041de22("ogl");
	FUN_0041dcf7("asteroid", "asb", 0);
	FUN_004114b7(252, 0);
	handle = FUN_0041c50d("_data\\z39ASB.bob");
	FUN_00445342();
	FUN_006e1de1();
	FUN_0086c0ce();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[1]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_0041abfe(&g_unk0x00975e44[1], 1);
restart:
	FUN_0041dccf(1);
	FUN_006e1b2f();
	zoneState = 7;
	exitCode = 1;
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 217, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_006e0be1(&zoneState);
		FUN_0042a1a0(g_unk0x05d4e4a4);
		FUN_0042a1a0(g_unk0x05d4e4b8);
		FUN_0042a1a0(g_unk0x05d4fce0);
		switch (zoneState) {
		case 2:
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			FALLTHROUGH;
		default:
			FUN_006e0bf9(&camMatrix);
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
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_00881aff();
		switch (zoneState) {
		case 0:
			g_unk0x05d4e4ac = 0;
			zoneState = 1;
			FUN_00421c4d(g_unk0x05d4e494, "OGSGAB13", &soundId);
			FUN_0041dd01(soundId, -1);
			break;
		case 1:
			FUN_006e0c48();
			if (g_unk0x00975e80) {
				zoneState = 9;
				FUN_0041ddd0(0);
			}
			break;
		case 2:
			FUN_00445ecf();
			if (g_unk0x05d4e4ac) {
				zoneState = 4;
				ending = FUN_00411495(252);
				FUN_0041ddd0(0);
				if (ending != 2) {
					award = FUN_00411495(258);
					if (award == 0) {
						FUN_00421c4d(g_unk0x05d4e494, "OGSGAB03", &soundId);
						FUN_0041dd01(soundId, -1);
					}
					else if (award == 1) {
						FUN_00421c4d(g_unk0x05d4e494, "OGSGAB02", &soundId);
						FUN_0041dd01(soundId, -1);
					}
					else if (award == 2) {
						FUN_00421c4d(g_unk0x05d4e494, "OGSGAB01", &soundId);
						FUN_0041dd01(soundId, -1);
					}
				}
				else {
					static const char* const salvos[] = {"OGSGAB05"};

					FUN_00421c4d(g_unk0x05d4e494, "OGSGAB04", &soundId);
					FUN_0041dd01(soundId, -1);
					RestoredTalk(g_unk0x05d4e494, salvos, 1);
				}
			}
			break;
		case 4:
			FUN_006e0d04();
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
				zoneState = FUN_008765c2();
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d4e4ac == 1 ? 1 : 2);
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
				exitCode = g_unk0x05d4e4ac == 1 ? 2 : 4;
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
				static const char* const radio[] = {"OGSGAB08", "OGSGAB09", "OGSGAB10", "OGSGAB11"};

				zoneState = 2;
				FUN_00429ee0(g_unk0x05d4e498);
				RestoredTalk(g_unk0x05d4e494, radio, 4);
			}
			FUN_00444e42(g_unk0x05d4e494, 4);
			break;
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
		if (FUN_00404560())
			SDERROR_ASSERT(4, FILE_NAME, 462, ("Windows Shutdown"));
	}
	FUN_0042a1b0(g_unk0x05d4e4b8);
	FUN_0042a1a0(g_unk0x05d4fce0);
	FUN_0042a1b0(g_unk0x05d4e4a4);
	FUN_0042a1b0(g_unk0x05d4fcd8);
	if (exitCode == 3) {
		FUN_006e1ea1();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_00429f20();
	FUN_006e1ecb();
	FUN_0086c163();
	FUN_0041aa0d(0);
	g_unk0x008929a8 = 1.0f;
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d4e4ac == 1);
	FUN_0041c84a(handle);
	return nextLevel;
}
