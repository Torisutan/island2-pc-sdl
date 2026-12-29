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
#include "SGGen.h"
#include "SGPauseM.h"
#include "unk00401a20.h"
#include "unk00404a40.h"
#include "unk0040a640.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"

#include "Common/Z03PPH/c_hdrs/GameLoop.h"
#include "Common/Z03PPH/c_hdrs/PeppComp.h"
#include "Common/Z03PPH/c_hdrs/PeppHse.h"
#include "Common/Z03PPH/c_hdrs/unk005b8000.h"
#include "unset.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z03PPH\\c_src\\GameLoop.c"

// FUNCTION: ISLAND2 0x005b7180
void FUN_005b7180()
{
}

// FUNCTION: ISLAND2 0x005b7185
int FUN_005b7185(int* a)
{
	return FUN_0086c9bc(a, 0x40, 5);
}

// FUNCTION: ISLAND2 0x005b71a1
void FUN_005b71a1(int* a)
{
	if (!g_unk0x05d4d380)
		FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x005b71c2
void FUN_005b71c2(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// FUNCTION: ISLAND2 0x005b71fa
int FUN_005b71fa(int* a)
{
	int nextLevel;
	int menuRes;
	int prevStatus;
	int handle;
	int delta;
	__int64 limit;
	int exitCode = 1;
	int zoneState = 7;
	float fadeTime = 0.0f;
	__int64 interval;
	__int64 now;
	struct Matrix4 camMatrix;
	int lastMs;
	int frames;
	__int64 last;
	int tickRate;
	__int64 freq;
	char text[32];
	__int64 prevCount;
	int prevFrame = UNSET_INT;
	double fps1;

	FUN_00429d30(4.0f, 100.0f, 800.0f, 500.0f, 0xffff, 1);
	FUN_0040a700(1.0f);
	handle = FUN_0041c50d("_data\\z03PPH.bob");
	frames = 0;
	tickRate = 0;
	if (!QueryPerformanceFrequency((LARGE_INTEGER*) &freq))
		DEBUG_BREAK();
	limit = freq / 30.0;
	QueryPerformanceCounter((LARGE_INTEGER*) &last);
	prevCount = last;
	lastMs = GetTickCount();
	FUN_0042c090();
	FUN_0042c710(6);
	FUN_00445342();
	FUN_005b8000();
	FUN_005b935f();
	FUN_0086c0ce();
	FUN_0086d840();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[33]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_0041dccf(1);
	FUN_00407f00(1);
	FUN_00429d30(1.0f, 100.0f, 500.0f, 10.0f, 0xffff, 1);
	FUN_00407f00(0);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			MSG msg;

			while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) == TRUE) {
				if (msg.message == WM_QUIT)
					SDERROR_ASSERT(4, FILE_NAME, 140, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_005b71a1(&zoneState);
		FUN_0041dd4e();
		switch (zoneState) {
		case 2:
		case 6:
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_005b71c2(&camMatrix);
		switch (zoneState) {
		case 0:
			FUN_00429cf0(0, 0, 0, 0);
			g_unk0x008929ac = 1.0f;
			if (FUN_005b7cf3(1)) {
				zoneState = 2;
				break;
			}
			zoneState = 2;
			FUN_00429ee0(g_unk0x05d4d38c);
			break;
		case 2:
		case 3:
		case 6:
			FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_00881aff();
		do {
			QueryPerformanceCounter((LARGE_INTEGER*) &now);
			interval = now - prevCount;
		} while (interval < limit);
		prevCount = now;
		if (g_unk0x009ccafc - prevFrame >= 30) {
			fps1 = (double) freq / (double) (now - last);
			frames = fps1 * 30.0;
			last = now;
			delta = GetTickCount();
			fps1 = 30000.0 / (delta - lastMs);
			tickRate = fps1;
			lastMs = delta;
			prevFrame = g_unk0x009ccafc;
			sprintf(text, "%d (%d)", frames, tickRate);
		}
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
				g_unk0x05d4d438 = 0;
				fadeTime = 0.0f;
				exitCode = prevStatus;
			}
			break;
		case 3:
			menuRes = FUN_005b7185(&zoneState);
			if (menuRes == -1) {
				nextLevel = -1;
				prevStatus = 0;
				zoneState = 8;
			}
			else if (menuRes == -3) {
				prevStatus = 2;
				zoneState = 8;
			}
			break;
		case 2:
			if (g_unk0x05d4d380)
				break;
			FUN_00445ecf();
			if (g_unk0x05d4d438) {
				nextLevel = -1;
				zoneState = 8;
				prevStatus = 2;
			}
			break;
		case 5:
			g_unk0x05d4d438 = 0;
			menuRes = FUN_0086cd11(&zoneState, 0, 0);
			if (menuRes == -2)
				zoneState = 2;
			if (menuRes == 1) {
				nextLevel = -1;
				zoneState = 8;
				prevStatus = 2;
			}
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
					SDERROR_ASSERT(4, FILE_NAME, 330, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
	}
	FUN_00425c20(0.0f);
	FUN_0086c163();
	FUN_0041dccf(0);
	FUN_00429f20();
	FUN_005b93e1();
	FUN_00445320();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else if (!FUN_00411495(11))
		FUN_00404cb4(&nextLevel, exitCode == 2, 1);
	FUN_0041c84a(handle);
	g_unk0x008929ac = g_unk0x008929c8;
	g_unk0x05d4d438 = 0;
	return nextLevel;
}
