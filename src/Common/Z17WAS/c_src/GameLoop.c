#include <stdio.h>
#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z17WAS/c_hdrs/GameLoop.h"
#include "Common/Z17WAS/c_hdrs/unk007c4fb0.h"
#include "Common/Z17WAS/c_hdrs/zonewas.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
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
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z17WAS\\c_src\\GameLoop.c"

// FUNCTION: ISLAND2 0x007c44e0
void FUN_007c44e0(int* a)
{
	FUN_0086c9bc(a, 64, 1);
}

// FUNCTION: ISLAND2 0x007c44fc
void FUN_007c44fc(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x007c4514
void FUN_007c4514()
{
}

// Unused space: 4 bytes, here loop.
// FUNCTION: ISLAND2 0x007c4519
void FUN_007c4519(struct Matrix4* a)
{
	int loop;

	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x007c455e
int FUN_007c455e(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	char buffer[16];
	int nextLevel;
	unsigned char won;
	int soundId;
	intptr_t handle;
	int exitCode;
	int bHit;
	int frame;
	int i;
	int lastExit = UNSET_INT;
	int loop;
	int count;
	int zoneState;

	fadeTime = 0.0f;
	won = 0;
	handle = FUN_0041c50d("_data\\z17WAS.bob");
	FUN_0041de22("adv");
	FUN_0041dcf7("wakasnak", "was", 0);
	FUN_00445342();
	FUN_0086c0ce();
	FUN_007c5427();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[0]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	FUN_0041dccf(1);
	exitCode = 1;
	zoneState = 7;
	FUN_00421c4d(g_unk0x05d50b98, "ADSGWS06", &soundId);
	FUN_0041dd01(soundId, -1);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 115, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_007c44fc(&zoneState);
		switch (zoneState) {
		case 0:
			FUN_00421cc4(g_unk0x05d50b98, g_unk0x05d50b94, "ADSGWS06", 1, 0, 320, 200, 28);
			break;
		case 2:
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_007c4519(&camMatrix);
		switch (zoneState) {
		case 2:
			FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		case 4:
			FUN_00420610(0, 0, 0);
			FUN_0042336a(g_unk0x00975e44[0].unk0x08, 1.0f);
			sprintf(buffer, "%5d", g_unk0x05d50c24);
			FUN_00421cc4(0, g_unk0x05d50b94, buffer, 1, 0, 320, 100, 30);
			if (g_unk0x05d50c24 > FUN_00411495(200))
				FUN_004114b7(200, g_unk0x05d50c24);
			if (g_unk0x05d50c24 > 8500) {
				if (FUN_00411495(213) < 3)
					FUN_004114b7(213, 3);
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d50b94, "SGGOLD", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d50b98, g_unk0x05d50b94, "ADSGWS01", 1, 0, 320, 200, 28);
			}
			else if (g_unk0x05d50c24 > 5000) {
				if (FUN_00411495(213) < 2)
					FUN_004114b7(213, 2);
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d50b94, "SGSILVER", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d50b98, g_unk0x05d50b94, "ADSGWS02", 1, 0, 320, 200, 28);
			}
			else if (g_unk0x05d50c24 > 100) {
				if (FUN_00411495(213) < 1)
					FUN_004114b7(213, 1);
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d50b94, "SGBRONZE", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d50b98, g_unk0x05d50b94, "ADSGWS03", 1, 0, 320, 200, 28);
			}
			else {
				if (FUN_00411495(213) < 1)
					FUN_004114b7(213, 0);
				FUN_00421cc4(g_unk0x05d50b98, g_unk0x05d50b94, "ADSGWS04", 1, 0, 320, 200, 28);
			}
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_00881aff();
		FUN_004298d0(&camMatrix);
		switch (zoneState) {
		case 2:
			FUN_00445ecf();
			if (g_unk0x05d50c1c) {
				zoneState = 4;
				FUN_0041ddd0(0);
				if (g_unk0x05d50c24 > 8500) {
					FUN_00421c4d(g_unk0x05d50b98, "ADSGWS01", &soundId);
					FUN_0041dd01(soundId, -1);
				}
				else if (g_unk0x05d50c24 > 5000) {
					FUN_00421c4d(g_unk0x05d50b98, "ADSGWS02", &soundId);
					FUN_0041dd01(soundId, -1);
				}
				else if (g_unk0x05d50c24 > 100) {
					FUN_00421c4d(g_unk0x05d50b98, "ADSGWS03", &soundId);
					FUN_0041dd01(soundId, -1);
				}
				else {
					FUN_00421c4d(g_unk0x05d50b98, "ADSGWS04", &soundId);
					FUN_0041dd01(soundId, -1);
				}
			}
			break;
		case 0:
			FUN_0044472d(22, 20, 0);
			if (g_unk0x00975e80) {
				zoneState = 9;
				FUN_0041ddd0(0);
			}
			break;
		case 4:
			FUN_0044472d(22, 20, 0);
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
				lastExit = 0;
				zoneState = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				lastExit = 4;
				zoneState = 8;
				break;
			case 1:
				zoneState = FUN_008765c2();
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d50c24 > 100 ? 1 : 2);
			switch (menuRes) {
			case -1:
				lastExit = 0;
				zoneState = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				lastExit = 4;
				zoneState = 8;
				break;
			case 1:
				exitCode = 2;
				won = 1;
				lastExit = exitCode;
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
				FUN_00429d30(1.0f, 400.0f, 400.0f, 100.0f, 65535, 0);
			}
			break;
		case 8:
			FUN_00425c20(fadeTime);
			if (fadeTime > 0.0f)
				fadeTime -= PER_FRAME(0.0625f);
			else {
				fadeTime = 0.0f;
				exitCode = lastExit;
			}
			break;
		case 9:
			if (g_unk0x00975e80) {
				zoneState = 2;
				FUN_00429ee0(g_unk0x05d50bd4);
			}
			FUN_00444e42(g_unk0x05d50b98, 5);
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
			SDERROR_ASSERT(4, FILE_NAME, 415, ("Windows Shutdown"));
	}
	if (exitCode == 3) {
		FUN_00429d30(1.0f, 400.0f, 400.0f, 100.0f, 0, 0);
		FUN_007c5484();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_0086c163();
	FUN_007c549f();
	FUN_00445320();
	FUN_0041de71();
	FUN_0041de27();
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d50c24 > 100);
	FUN_0041c84a(handle);
	return nextLevel;
}
