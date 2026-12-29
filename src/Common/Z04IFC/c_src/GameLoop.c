#include <stdio.h>
#include <windows.h>

#include "Platform.h"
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
#include "unk00411490.h"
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

#include "Common/Z04IFC/c_hdrs/GameLoop.h"
#include "Common/Z04IFC/c_hdrs/Map.h"
#include "Common/Z04IFC/c_hdrs/unk0073dc60.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z04IFC\\c_src\\GameLoop.c"

// FUNCTION: ISLAND2 0x0073a7e0
void FUN_0073a7e0()
{
}

// FUNCTION: ISLAND2 0x0073a7e5
int FUN_0073a7e5(int* a)
{
	return FUN_0086c9bc(a, 0x40, 5);
}

// FUNCTION: ISLAND2 0x0073a801
void FUN_0073a801(int* a)
{
	if (!g_unk0x05d50854)
		FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x0073a822
void FUN_0073a822(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unused space: 64 bytes, here delta, interval, now, text, prevFrame and fps1. The loop of Z03PPH has the same ones and uses them for the frame rate.
// FUNCTION: ISLAND2 0x0073a85a
int FUN_0073a85a(int* a)
{
	int nextLevel;
	int prevStatus;
	int handle;
	int delta;
	int menuResult;
	__int64 limit;
	int exitCode = 1;
	int zoneState;
	float fadeValue;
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
	int prevFrame;
	double fps1;

	FUN_00429d30(5.0f, 100.0f, 100.0f, 25.0f, 0, 0);
	zoneState = 7;
	fadeValue = 1.0f;
	handle = FUN_0041c50d("_data\\z04IFC.bob");
	FUN_0042c090();
	frames = 0;
	tickRate = 0;
	freq = PlatformCounterFrequency();
	limit = freq / 30.0;
	last = PlatformCounter();
	prevCount = last;
	lastMs = PlatformTicks();
	FUN_0041dcf7("silence", "ifc", 0);
	FUN_00440fe0(0);
	FUN_00445342();
	FUN_0086c0ce();
	FUN_0073f5d4();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[7]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_0041dccf(1);
	g_unk0x05d50858 = 0;
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			MSG msg;

			while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) == TRUE) {
				if (msg.message == WM_QUIT)
					SDERROR_ASSERT(4, FILE_NAME, 243, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_0073a801(&zoneState);
		switch (zoneState) {
		case 7:
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			break;
		case 2:
		case 6:
			FUN_004410d2();
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_0073a822(&camMatrix);
		switch (zoneState) {
		case 0:
			g_unk0x008929ac = 1.0f;
			FUN_00429ee0(g_unk0x05d50880);
			zoneState = 2;
			break;
		case 2:
		case 5:
		case 6:
			FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_00881aff();
		switch (zoneState) {
		case 7:
			FUN_00425c20(fadeValue);
			if (fadeValue < 1.0f)
				fadeValue += PER_FRAME(0.0625f);
			else {
				fadeValue = 1.0f;
				zoneState = 0;
			}
			break;
		case 3:
			switch (FUN_0073a7e5(&zoneState)) {
			case -1:
				nextLevel = -1;
				prevStatus = 0;
				zoneState = 8;
			case -3:
				nextLevel = FUN_00404b87();
				prevStatus = 4;
				zoneState = 8;
				break;
			case 1:
				zoneState = FUN_008765c2();
				break;
			}
			break;
		case 2:
			if (g_unk0x05d50854) {
				g_unk0x00975e44[0].unk0x60 &= ~2;
				break;
			}
			g_unk0x00975e44[0].unk0x60 |= 2;
			if (g_unk0x05d50858) {
				FUN_0086ccff();
				zoneState = 5;
			}
			FUN_00445ecf();
			break;
		case 5:
			menuResult = FUN_0086cd11(&zoneState, 0, 0);
			if (menuResult == -2) {
				zoneState = 2;
				g_unk0x05d50858 = 0;
			}
			if (menuResult == 1) {
				prevStatus = 2;
				zoneState = 8;
			}
			break;
		case 8:
			FUN_00425c20(fadeValue);
			if (fadeValue > 0.0f)
				fadeValue -= PER_FRAME(0.0625f);
			else {
				nextLevel = FUN_00404b87();
				exitCode = prevStatus;
				fadeValue = 0.0f;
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
					SDERROR_ASSERT(4, FILE_NAME, 417, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
	}
	FUN_00429f20();
	FUN_0041dccf(0);
	FUN_0086c163();
	FUN_0073f62e();
	FUN_00446081();
	FUN_0041de71();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, 1);
	FUN_0041c84a(handle);
	g_unk0x008929ac = g_unk0x008929c8;
	return nextLevel;
}
