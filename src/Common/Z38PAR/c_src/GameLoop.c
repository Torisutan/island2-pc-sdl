#include <stdio.h>
#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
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
#include "unk00401a20.h"
#include "unk00404a40.h"
#include "unk00404d20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00421f40.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00444330.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"

#include "Common/Z38PAR/c_hdrs/GameLoop.h"
#include "Common/Z38PAR/c_hdrs/Init.h"
#include "Common/Z38PAR/c_hdrs/unk006d70f0.h"
#include "Common/Z38PAR/c_hdrs/unk006d7510.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z38PAR\\c_src\\GameLoop.c"

int g_unk0x05d4e2e4;
int g_unk0x05d4e2e8;
int g_unk0x05d4e2ec;
int g_unk0x05d4e2f0;

// FUNCTION: ISLAND2 0x006d5e10
void FUN_006d5e10()
{
}

// FUNCTION: ISLAND2 0x006d5e15
void FUN_006d5e15(int* a)
{
	FUN_0086c9bc(a, 0x40, 1);
}

// FUNCTION: ISLAND2 0x006d5e2a
void FUN_006d5e2a(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x006d5e3b
void FUN_006d5e3b(struct Matrix4* a)
{
	struct Vector3 pos;
	struct Vector3 dir;
	struct Vector3 up;

	COPY_VECTOR(pos, *a);
	COPY_ROW(dir, *a, 2);
	COPY_ROW(up, *a, 1);
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x0c, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x006d5ed9
int FUN_006d5ed9(int* a)
{
	int menuRes;
	struct Matrix4 rot;
	struct Vector3 target;
	struct sUnk0041f9c9 button;
	struct Matrix4 camMatrix;
	char buffer[12];
	struct sUnk00424c9c* pCam;
	struct Vector3 lookPos;
	int nextLevel;
	unsigned char won;
	intptr_t handle;
	int exitCode;
	int zoneState;
	float fadeTime;
	int prevStatus = UNSET_INT;
	struct Vector3 offset;
	int pressed;
	struct Matrix4* follow;
	float factor;

	exitCode = 1;
	zoneState = 0;
	fadeTime = 0.0f;
	won = 0;
	handle = FUN_0041c50d("_data\\z38PAR.bob");
	FUN_006d7510();
	FUN_006d7030();
	FUN_0086c0ce();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[8]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	FUN_0041dccf(1);
	pCam = &g_unk0x009ccb18;
	COPY_POSITION(lookPos, &g_unk0x00975e44[8]);
	FUN_004221e4(&rot, 0.0f, g_unk0x00975e44[8].unk0x50, g_unk0x00975e44[8].unk0x54, lookPos.x, lookPos.y, lookPos.z);
	offset.x = 0.0f;
	offset.y = 13.6f;
	offset.z = -4.0f;
	follow = &rot;
	factor = 0.85f;
	pCam->unk0x0c.x = follow->x;
	pCam->unk0x0c.y = follow->y + 1.2f;
	pCam->unk0x0c.z = follow->z;
	FUN_00422772(&target, follow, &offset);
	pCam->unk0x00.x += (target.x - pCam->unk0x00.x) * factor;
	pCam->unk0x00.z += (target.z - pCam->unk0x00.z) * factor;
	pCam->unk0x00.y += (target.y - pCam->unk0x00.y) * factor;
	zoneState = 7;
	exitCode = 1;
	FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT01", &g_unk0x05d4e2e4);
	FUN_0041dd01(g_unk0x05d4e2e4, -1);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 140, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_006d5e2a(&zoneState);
		switch (zoneState) {
		case 1:
			FUN_0044472d(22, 20, 0);
			FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT01", 1, 0, 320, 120, 30);
			break;
		case 2:
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_006d5e3b(&camMatrix);
		switch (zoneState) {
		case 0:
			if (FUN_0041f9c9(0, &button)) {
				zoneState = 2;
				FUN_0042a1a0(g_unk0x05d4e340);
			}
			break;
		case 2:
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_00881aff();
		FUN_004298d0(&camMatrix);
		exitCode = FUN_0086d7fd();
		switch (zoneState) {
		case 0:
			g_unk0x05d4e2ec = 0;
			zoneState = 1;
			break;
		case 1:
			if (g_unk0x00975e80) {
				zoneState = 9;
				FUN_0041ddd0(0);
			}
			break;
		case 2:
			FUN_006d70f0();
			if (g_unk0x05d4e330) {
				if (g_unk0x05d4e2ec)
					zoneState = 4;
				if (FUN_00411495(170) < g_unk0x05d4e32c) {
					FUN_004114b7(170, (int) g_unk0x05d4e32c);
					if (g_unk0x05d4e32c >= 5000.0f)
						FUN_004114b7(209, 3);
					else if (g_unk0x05d4e32c >= 3000.0f)
						FUN_004114b7(209, 2);
					else if (g_unk0x05d4e32c >= 2000.0f)
						FUN_004114b7(209, 1);
					else
						FUN_004114b7(209, 0);
				}
				if (FUN_00411495(170) >= 2000)
					g_unk0x05d4e2ec = 1;
				else
					g_unk0x05d4e2ec = 2;
				FUN_0041ddd0(0);
				if (g_unk0x05d4e32c >= 5000.0f) {
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT02", &g_unk0x05d4e2e4);
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT03", &g_unk0x05d4e2e8);
					g_unk0x05d4e2f0 = -1;
					FUN_0041dd01(g_unk0x05d4e2e4, g_unk0x05d4e2e8);
				}
				else if (g_unk0x05d4e32c >= 3000.0f) {
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT04", &g_unk0x05d4e2e4);
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT05", &g_unk0x05d4e2e8);
					g_unk0x05d4e2f0 = -1;
					FUN_0041dd01(g_unk0x05d4e2e4, g_unk0x05d4e2e8);
				}
				else if (g_unk0x05d4e32c >= 2000.0f) {
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT06", &g_unk0x05d4e2e4);
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT07", &g_unk0x05d4e2e8);
					FUN_0041dd01(g_unk0x05d4e2e4, g_unk0x05d4e2e8);
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT08", &g_unk0x05d4e2f0);
				}
				else {
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT09", &g_unk0x05d4e2e4);
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT10", &g_unk0x05d4e2e8);
					FUN_0041dd01(g_unk0x05d4e2e4, g_unk0x05d4e2e8);
					FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT11", &g_unk0x05d4e2f0);
				}
			}
			break;
		case 4:
			if (g_unk0x05d4e2f0 >= 0 && FUN_0041dd9c() == 1) {
				FUN_0041dd01(g_unk0x05d4e2f0, -1);
				g_unk0x05d4e2f0 = -1;
			}
			FUN_0044472d(22, 20, 0);
			sprintf(buffer, "%d", (int) g_unk0x05d4e32c);
			FUN_00421cc4(0, g_unk0x05d4e2f4, buffer, 1, 0, 320, 100, 30);
			if (FUN_0042332b(g_unk0x00975e44[8].unk0x08) == 9 || FUN_0042332b(g_unk0x00975e44[8].unk0x08) == 8)
				FUN_0042336a(g_unk0x00975e44[8].unk0x08, 1.0f);
			if (g_unk0x05d4e32c >= 5000.0f) {
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d4e2f4, "SGGOLD", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT02", 1, 0, 320, 200, 36);
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT03", 1, 0, 320, 320, 36);
			}
			else if (g_unk0x05d4e32c >= 3000.0f) {
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d4e2f4, "SGSILVER", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT04", 1, 0, 320, 200, 36);
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT05", 1, 0, 320, 320, 36);
			}
			else if (g_unk0x05d4e32c >= 2000.0f) {
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d4e2f4, "SGBRONZE", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT06", 1, 0, 320, 200, 36);
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT07", 1, 0, 320, 320, 36);
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT08", 1, 0, 320, 400, 36);
			}
			else {
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT09", 1, 0, 320, 200, 36);
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT10", 1, 0, 320, 280, 36);
				FUN_00421cc4(g_unk0x05d4e2f8, g_unk0x05d4e2f4, "LESGPT11", 1, 0, 320, 380, 36);
			}
			if (g_unk0x00975e7c) {
				zoneState = 5;
				FUN_0086ccff();
				FUN_0041ddd0(0);
			}
			break;
		case 3:
			menuRes = FUN_0086c9bc(&zoneState, 0x40, 1);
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
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d4e2ec == 1 ? 1 : 2);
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
				exitCode = g_unk0x05d4e2ec == 1 ? 2 : 4;
				break;
			}
			switch (exitCode) {
			case 0:
			case 4:
				prevStatus = exitCode;
				exitCode = 1;
				zoneState = 8;
				break;
			default:
				break;
			case 2:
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
				FUN_00429ee0(g_unk0x05d4e300);
			}
			FUN_00444e42(g_unk0x05d4e2f8, 6);
			break;
		}
		FUN_0041dd4e();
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
			SDERROR_ASSERT(4, FILE_NAME, 418, ("Windows Shutdown"));
	}
	FUN_0041dccf(0);
	if (exitCode == 3) {
		FUN_006d70a1();
		goto restart;
	}
	FUN_0086c163();
	FUN_00429f20();
	FUN_006d70b5();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d4e2ec == 1);
	FUN_0041c84a(handle);
	return nextLevel;
}
