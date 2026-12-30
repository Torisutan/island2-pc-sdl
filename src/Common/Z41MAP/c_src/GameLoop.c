#include <stdio.h>
#include <windows.h>

#include "compiler.h"
#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z41MAP/c_hdrs/GameLoop.h"
#include "Common/Z41MAP/c_hdrs/Papa.h"
#include "Common/Z41MAP/c_hdrs/unk0070ed00.h"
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
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z41MAP\\c_src\\GameLoop.c"

int g_unk0x05d50258;
int g_unk0x05d5025c;
int g_unk0x05d50260;
int g_unk0x05d50264;
int g_unk0x05d50268;
int g_unk0x05d5026c;

// FUNCTION: ISLAND2 0x0070ce10
void FUN_0070ce10()
{
}

// FUNCTION: ISLAND2 0x0070ce15
void FUN_0070ce15(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x0070ce2d
void FUN_0070ce2d(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
}

// FUNCTION: ISLAND2 0x0070ce7c
void FUN_0070ce7c()
{
	int i;
	int flag;

	flag = 0;
	for (i = 0; i < 4; i++) {
		if (!g_unk0x05d50270->unk0x98[i].unk0x08)
			g_unk0x05d3fde0.unk0x42c.unk0x08[i].unk0x04 = 0x7f7f7f7f;
		else if (!flag) {
			g_unk0x05d3fde0.unk0x42c.unk0x08[i].unk0x04 = g_unk0x05d50268 << 16 | g_unk0x05d50268 * 256 | g_unk0x05d50268 | 0xff000000;
			flag = 1;
		}
		else
			g_unk0x05d3fde0.unk0x42c.unk0x08[i].unk0x04 = -1;
	}
	sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%d", g_unk0x05d50270->unk0xcc);
	sprintf(g_unk0x05d3fde0.unk0x0c.unk0x04, "%d", 5 - g_unk0x05d50270->unk0x1c);
	FUN_00445ecf();
	g_unk0x05d50268 += 16;
	g_unk0x05d50268 &= 0xff;
}

// FUNCTION: ISLAND2 0x0070cf90
void FUN_0070cf90()
{
	char buffer[12];
	int place;

	FUN_0044472d(22, 20, 0);
	sprintf(buffer, "%5d", g_unk0x05d50270->unk0xcc);
	FUN_00421cc4(0, g_unk0x05d502e0, buffer, 1, 0, 320, 100, 30);
	place = g_unk0x05d50270->unk0xd0;
	if (!g_unk0x05d50264)
		FUN_0041ddd0(0);
	switch (place) {
	case 3:
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d502e0, "SGGOLD", 1, 0, 320, 150, 30);
		FUN_00421cc4(g_unk0x05d502a0, g_unk0x05d502e0, "OGSGMP01", 3, 0, 320, 200, 32);
		if (!g_unk0x05d50264) {
			FUN_00421c4d(g_unk0x05d502a0, "OGSGMP01", &g_unk0x05d5025c);
			FUN_0041dd01(g_unk0x05d5025c, -1);
			g_unk0x05d50264 = 1;
		}
		return;
	case 2:
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d502e0, "SGSILVER", 1, 0, 320, 150, 30);
		FUN_00421cc4(g_unk0x05d502a0, g_unk0x05d502e0, "OGSGMP02", 3, 0, 320, 200, 32);
		if (!g_unk0x05d50264) {
			FUN_00421c4d(g_unk0x05d502a0, "OGSGMP02", &g_unk0x05d5025c);
			FUN_0041dd01(g_unk0x05d5025c, -1);
			g_unk0x05d50264 = 1;
		}
		return;
	case 1:
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d502e0, "SGBRONZE", 1, 0, 320, 150, 30);
		FUN_00421cc4(g_unk0x05d502a0, g_unk0x05d502e0, "OGSGMP03", 3, 0, 320, 200, 32);
		if (!g_unk0x05d50264) {
			FUN_00421c4d(g_unk0x05d502a0, "OGSGMP03", &g_unk0x05d5025c);
			FUN_0041dd01(g_unk0x05d5025c, -1);
			g_unk0x05d50264 = 1;
		}
		return;
	}
	FUN_00421cc4(g_unk0x05d502a0, g_unk0x05d502e0, "OGSGMP04", 3, 0, 320, 200, 32);
	FUN_00421cc4(g_unk0x05d502a0, g_unk0x05d502e0, "OGSGMP05", 3, 0, 320, 320, 32);
	if (!g_unk0x05d50264) {
		FUN_00421c4d(g_unk0x05d502a0, "OGSGMP04", &g_unk0x05d5025c);
		FUN_00421c4d(g_unk0x05d502a0, "OGSGMP05", &g_unk0x05d50260);
		FUN_0041dd01(g_unk0x05d5025c, g_unk0x05d50260);
		g_unk0x05d50264 = 1;
	}
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x0070d2bc
int FUN_0070d2bc(int* a)
{
	int menuRes;
	float fadeTime;
	struct Vector3 pos;
	struct Matrix4 camMatrix;
	int nextLevel;
	char won;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int count;
	int zoneState;

	exitCode = 1;
	zoneState = 0;
	fadeTime = 0.0f;
	won = 0;
	handle = FUN_0041c50d("_data\\z41MAP.bob");
	FUN_0041de22("ogl");
	FUN_0041dcf7("bdanube", "map", 0);
	FUN_00445342();
	FUN_0070f4ce();
	FUN_0086c0ce();
	FUN_0042c090();
	FUN_0042c710(0);
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[1]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	g_unk0x05d50258 = 0;
	g_unk0x05d50264 = 0;
	FUN_0041dccf(1);
	pos.x = 25.0f;
	pos.y = 10.0f;
	pos.z = 30.0f;
	COPY_VECTOR(g_unk0x00975e44[12].unk0x0c, pos);
	zoneState = 7;
	exitCode = 1;
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 231, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_0070ce15(&zoneState);
		switch (zoneState) {
		case 1:
			FUN_0044472d(22, 20, 0);
			FUN_00421cc4(g_unk0x05d502a0, g_unk0x05d502e0, "OGSGMP14", 1, 0, 320, 120, 30);
			if (!g_unk0x05d50258) {
				FUN_00421c4d(g_unk0x05d502a0, "OGSGMP14", &g_unk0x05d5025c);
				FUN_0041dd01(g_unk0x05d5025c, -1);
				g_unk0x05d50258 = 1;
			}
			break;
		case 4:
			FUN_0070cf90();
			FALLTHROUGH;
		case 2:
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_0070ce2d(&camMatrix);
		switch (zoneState) {
		case 0:
			if (g_unk0x00975e80 & 0x10)
				zoneState = 2;
			break;
		case 2:
		case 4:
			FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_00881aff();
		switch (zoneState) {
		case 0:
			g_unk0x05d5026c = 0;
			zoneState = 1;
			break;
		case 1:
			if (g_unk0x00975e80) {
				zoneState = 9;
				FUN_0041ddd0(0);
				FUN_00429ee0(g_unk0x05d502e4);
			}
			break;
		case 2:
			FUN_0070ce7c();
			if (g_unk0x05d5026c)
				zoneState = 4;
			break;
		case 4:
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
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d5026c == 1 ? 1 : 2);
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
				exitCode = g_unk0x05d5026c == 1 ? 2 : 4;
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
			if (g_unk0x00975e80)
				zoneState = 2;
			FUN_00444e42(g_unk0x05d502a0, 7);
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
			SDERROR_ASSERT(4, FILE_NAME, 417, ("Windows Shutdown"));
	}
	if (exitCode == 3) {
		FUN_0070f553();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_00429f20();
	FUN_0070f56e();
	FUN_0086c163();
	FUN_00445320();
	FUN_0041aa0d(0);
	if (g_unk0x00979ca0)
		g_unk0x008929ac = g_unk0x008929c8;
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d5026c == 1);
	FUN_0041c84a(handle);
	return nextLevel;
}
