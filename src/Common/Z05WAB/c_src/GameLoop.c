#include <stdio.h>
#include <windows.h>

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
#include "unk00401a20.h"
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

#include "Common/Z05WAB/c_hdrs/GameLoop.h"
#include "Common/Z05WAB/c_hdrs/botwab.h"
#include "Common/Z05WAB/c_hdrs/unk005c36c0.h"
#include "Common/Z05WAB/c_hdrs/unk005c3910.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z05WAB\\c_src\\GameLoop.c"

// FUNCTION: ISLAND2 0x005c2b00
void FUN_005c2b00()
{
}

// FUNCTION: ISLAND2 0x005c2b05
void FUN_005c2b05(int* a)
{
	FUN_0086c9bc(a, 0x40, 1);
}

// FUNCTION: ISLAND2 0x005c2b21
void FUN_005c2b21(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x005c2b39
void FUN_005c2b39()
{
}

// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x005c2b3e
void FUN_005c2b3e(struct Matrix4* a)
{
	int i;

	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: count, timer, the unused locals and the goto. A loop without a condition that ends in continue and break gives the same code as the goto.
// FUNCTION: ISLAND2 0x005c2b9a
int FUN_005c2b9a(int* a)
{
	int menuRes;
	int timer = 48;
	int count = 0;
	int zoneState;
	float fadeTime = 0.0f;
	int nextLevel;
	unsigned char won = 0;
	int points = UNSET_INT;
	int soundId;
	char strScore[12];
	int sound;
	int i;
	int info;
	int handle;
	int prevStatus;
	int exitCode;
	int j;
	int loop;
	int posX;
	int posY;
	int x;
	int y;
	struct Matrix4 camMatrix;

	g_unk0x008929a8 = 0.57f;
	handle = FUN_0041c50d("_data\\z05WAB.bob");
	FUN_00445342();
	FUN_005c37e6();
	FUN_0086c0ce();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[0]);
	FUN_0042a9e0(g_unk0x009ccafc);
	posX = 320;
	x = posX;
	posY = 240;
	y = posY;
restart:
	FUN_0041dccf(1);
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[0]);
	FUN_0042a9e0(g_unk0x009ccafc);
	zoneState = 7;
	exitCode = 1;
	FUN_00421c4d(g_unk0x05d4d444, "LESGWB11", &soundId);
	FUN_0041dd01(soundId, -1);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			MSG msg;

			while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) == TRUE) {
				if (msg.message == WM_QUIT)
					SDERROR_ASSERT(4, FILE_NAME, 143, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_005c2b21(&zoneState);
		switch (zoneState) {
		case 0:
			FUN_00421cc4(g_unk0x05d4d444, g_unk0x05d4d440, "LESGWB11", 1, 0, 320, 100, 30);
			break;
		case 2:
		case 6:
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_005c2b3e(&camMatrix);
		switch (zoneState) {
		case 2:
		case 6:
			FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			break;
		case 4:
			FUN_00420610(0, 0, 0);
			posX = x;
			posY = y;
			points = g_unk0x05d4d48c;
			if (points > 100)
				points = 100;
			points *= 100;
			if (points > FUN_00411495(32))
				FUN_004114b7(32, points);
			sprintf(strScore, "%d", points);
			FUN_00421cc4(0, g_unk0x05d4d440, strScore, 1, 0, 320, 100, 30);
			if (points >= 9000) {
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d4d440, "SGGOLD", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d4d444, g_unk0x05d4d440, "LESGWB01", 1, 0, 320, 200, 30);
				if (FUN_00411495(64) < 3)
					FUN_004114b7(64, 3);
			}
			else if (points >= 8000) {
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d4d440, "SGSILVER", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d4d444, g_unk0x05d4d440, "LESGWB02", 1, 0, 320, 200, 30);
				if (FUN_00411495(64) < 2)
					FUN_004114b7(64, 2);
			}
			else if (points >= 5000) {
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d4d440, "SGBRONZE", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d4d444, g_unk0x05d4d440, "LESGWB03", 1, 0, 320, 200, 30);
				if (FUN_00411495(64) < 1)
					FUN_004114b7(64, 1);
			}
			else {
				FUN_00421cc4(g_unk0x05d4d444, g_unk0x05d4d440, "LESGWB04", 1, 0, 320, 200, 30);
				FUN_00421cc4(g_unk0x05d4d444, g_unk0x05d4d440, "LESGWB05", 1, 0, 320, 300, 30);
				if (FUN_00411495(64) < 1)
					FUN_004114b7(64, 0);
			}
			FUN_0042336a(g_unk0x00975e44[0].unk0x08, 1.0f);
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_00881aff();
		FUN_004298d0(&camMatrix);
		switch (zoneState) {
		case 4:
			FUN_0044472d(22, 20, 0);
			if (g_unk0x00975e7c) {
				zoneState = 5;
				FUN_0086ccff();
				FUN_0041ddd0(0);
			}
			break;
		case 0:
			FUN_0044472d(22, 20, 0);
			if (g_unk0x00975e80) {
				zoneState = 9;
				FUN_0041ddd0(0);
			}
			break;
		case 2:
			FUN_00445ecf();
			if (g_unk0x05d4d490) {
				zoneState = 4;
				points = g_unk0x05d4d48c;
				if (points > 100)
					points = 100;
				points *= 100;
				FUN_0041ddd0(0);
				FUN_00429ee0(g_unk0x05d4d448);
				if (points >= 9000) {
					FUN_00421c4d(g_unk0x05d4d444, "LESGWB01", &soundId);
					FUN_0041dd01(soundId, -1);
				}
				else if (points >= 8000) {
					FUN_00421c4d(g_unk0x05d4d444, "LESGWB02", &soundId);
					FUN_0041dd01(soundId, -1);
				}
				else if (points >= 5000) {
					FUN_00421c4d(g_unk0x05d4d444, "LESGWB03", &soundId);
					FUN_0041dd01(soundId, -1);
				}
				else {
					FUN_00421c4d(g_unk0x05d4d444, "LESGWB04", &soundId);
					FUN_00421c4d(g_unk0x05d4d444, "LESGWB05", &sound);
					FUN_0041dd01(soundId, sound);
				}
			}
			break;
		case 3:
			menuRes = FUN_0086c9bc(&zoneState, 0x40, 1);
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
			points = g_unk0x05d4d48c;
			if (points > 100)
				points = 100;
			points *= 100;
			menuRes = FUN_0086cd11(&zoneState, 0, points >= 5000 ? 1 : 2);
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
				exitCode = points >= 5000 ? 2 : 4;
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
				zoneState = 2;
				FUN_00429ee0(g_unk0x05d4d448);
			}
			FUN_00444e42(g_unk0x05d4d444, 4);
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
		{
			MSG msg;

			while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) == TRUE) {
				if (msg.message == WM_QUIT)
					SDERROR_ASSERT(4, FILE_NAME, 481, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
	}
	FUN_005c3a39();
	if (exitCode == 3) {
		FUN_005c38a6();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_005c38c1();
	FUN_0086c163();
	FUN_00445320();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, points >= 5000);
	FUN_0041c84a(handle);
	return nextLevel;
}
