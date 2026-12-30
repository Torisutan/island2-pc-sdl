#include <stdio.h>
#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
#include "Common/z08BKD/c_hdrs/BKDCmon.h"
#include "Common/z08BKD/c_hdrs/GameLoop.h"
#include "Common/z08BKD/c_hdrs/unk0051ea90.h"
#include "Common/z08BKD/c_hdrs/unk0051f400.h"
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
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z08BKD\\c_src\\GameLoop.c"

struct sUnk00421226* g_unk0x05d4a4c4;
int g_unk0x05d4a4c8;
int g_unk0x05d4a4cc;
class cUnk860c80* g_unk0x05d4a4f0;

// FUNCTION: ISLAND2 0x0051dda0
void FUN_0051dda0()
{
}

// FUNCTION: ISLAND2 0x0051dda5
void FUN_0051dda5()
{
	FUN_0044472d(22, 20, 0);
	FUN_00421cc4(g_unk0x05d4a4c4, g_unk0x05d3fdd8, "CASGBD13", 1, 0, 320, 50, 30);
	FUN_00421cc4(g_unk0x05d4a4c4, g_unk0x05d3fdd8, "CASGBD14", 1, 0, 320, 200, 30);
}

// FUNCTION: ISLAND2 0x0051de10
int FUN_0051de10(int a)
{
	char text[12];
	int score;

	score = (int) FUN_0051efe4() * 179;
	if (FUN_0051f001())
		score += 1000;
	if (score < 0)
		score = 0;
	if (score > 10000)
		score = 10000;
	FUN_0044472d(22, 20, 0);
	sprintf(text, "%5d", score);
	FUN_00421cc4(0, g_unk0x05d3fdd8, text, 1, 0, 320, 50, 30);
	if (!a)
		FUN_0041ddd0(0);
	if (FUN_0051efca()) {
		if (score >= 9000) {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d3fdd8, "SGGOLD", 1, 0, 320, 100, 30);
			FUN_00421cc4(g_unk0x05d4a4c4, g_unk0x05d3fdd8, "CASGBD01", 1, 0, 320, 150, 30);
			FUN_00421c4d(g_unk0x05d4a4c4, "CASGBD01", &g_unk0x05d4a4c8);
			if (!a) {
				FUN_0041dd01(g_unk0x05d4a4c8, -1);
				a = 1;
			}
			if (score > FUN_00411495(47)) {
				FUN_004114b7(61, 3);
				FUN_004114b7(47, score);
			}
		}
		else if (score >= 6000) {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d3fdd8, "SGSILVER", 1, 0, 320, 100, 30);
			FUN_00421cc4(g_unk0x05d4a4c4, g_unk0x05d3fdd8, "CASGBD02", 1, 0, 320, 150, 30);
			FUN_00421c4d(g_unk0x05d4a4c4, "CASGBD02", &g_unk0x05d4a4c8);
			if (!a) {
				FUN_0041dd01(g_unk0x05d4a4c8, -1);
				a = 1;
			}
			if (score > FUN_00411495(47)) {
				FUN_004114b7(61, 2);
				FUN_004114b7(47, score);
			}
		}
		else {
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d3fdd8, "SGBRONZE", 1, 0, 320, 100, 30);
			FUN_00421cc4(g_unk0x05d4a4c4, g_unk0x05d3fdd8, "CASGBD03", 1, 0, 320, 150, 30);
			FUN_00421c4d(g_unk0x05d4a4c4, "CASGBD03", &g_unk0x05d4a4c8);
			if (!a) {
				FUN_0041dd01(g_unk0x05d4a4c8, -1);
				a = 1;
			}
			if (score > FUN_00411495(47)) {
				FUN_004114b7(61, 1);
				FUN_004114b7(47, score);
			}
		}
	}
	else {
		FUN_00421cc4(g_unk0x05d4a4c4, g_unk0x05d3fdd8, "CASGBD04", 1, 0, 320, 150, 30);
		FUN_00421c4d(g_unk0x05d4a4c4, "CASGBD04", &g_unk0x05d4a4c8);
		if (!a) {
			FUN_0041dd01(g_unk0x05d4a4c8, -1);
			a = 1;
		}
		if (score > FUN_00411495(47))
			FUN_004114b7(47, score);
	}
	return a;
}

// FUNCTION: ISLAND2 0x0051e195
void FUN_0051e195(int* a)
{
	FUN_0086c9bc(a, 64, 1);
}

// FUNCTION: ISLAND2 0x0051e1b1
void FUN_0051e1b1(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x0051e1c9
void FUN_0051e1c9(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x0c, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x0051e218
int FUN_0051e218(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	int nextZone;
	char isDone;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int hasBricks;
	int gameLost;
	char szText[128];
	int zoneState;
	int first;
	int hasSaid;
	int resultSaid;

	first = 0;
	fadeTime = 0.0f;
	isDone = 0;
	handle = FUN_0041c50d("_data\\z08BKD.bob");
	FUN_0041de22("cas");
	FUN_0041dcf7("brikdive", "bkd", 0);
	FUN_0052018d();
restart:
	hasSaid = 0;
	resultSaid = 0;
	FUN_0041dccf(1);
	gameLost = 0;
	hasBricks = 0;
	zoneState = 7;
	exitCode = 1;
	while (exitCode == 1) {
		char string[128];

		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 284, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_0051e1b1(&zoneState);
		sprintf(string, "Near clip = %f \n", g_unk0x008929ac);
		OutputDebugStringA(string);
		switch (zoneState) {
		case 2:
			FUN_00520f5f();
			FUN_005205a7();
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_0051e1c9(&camMatrix);
		switch (zoneState) {
		case 2:
			FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_0051ed67();
			FUN_0051f2a3();
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_00881aff();
		gameLost = FUN_0051ef74();
		hasBricks = FUN_0051efca();
		switch (zoneState) {
		case 0:
			zoneState = 1;
			break;
		case 1:
			FUN_0051dda5();
			FUN_00421c4d(g_unk0x05d4a4c4, "CASGBD13", &g_unk0x05d4a4c8);
			FUN_00421c4d(g_unk0x05d4a4c4, "CASGBD14", &g_unk0x05d4a4cc);
			if (!hasSaid) {
				FUN_0041dd01(g_unk0x05d4a4c8, g_unk0x05d4a4cc);
				hasSaid = 1;
			}
			if (g_unk0x00975e80) {
				zoneState = 9;
				FUN_0041ddd0(0);
			}
			break;
		case 2:
			FUN_00445ecf();
			if (gameLost)
				zoneState = 4;
			break;
		case 4:
			resultSaid = FUN_0051de10(resultSaid);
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
				first = 0;
				zoneState = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				prevStatus = 4;
				first = 0;
				zoneState = 8;
				break;
			case 1:
				zoneState = FUN_008765c2();
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&zoneState, 0, hasBricks ? 1 : 2);
			switch (menuRes) {
			case -1:
				prevStatus = 0;
				first = 0;
				zoneState = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				prevStatus = 4;
				first = 0;
				zoneState = 8;
				break;
			case 1:
				exitCode = hasBricks ? 2 : 4;
				first = 0;
				isDone = 1;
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
				FUN_00429d30(4.0f, 200.0f, 200.0f, 120.0f, 65535, 1);
				if (g_unk0x00979ca0)
					g_unk0x008929ac = 2.0f;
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
				FUN_00429ee0(g_unk0x05d4a4f0);
			}
			FUN_00444e42(g_unk0x05d4a4c4, 5);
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
			SDERROR_ASSERT(4, FILE_NAME, 594, ("Windows Shutdown"));
	}
	if (exitCode == 3) {
		FUN_00429d30(4.0f, 200.0f, 200.0f, 120.0f, 0, 0);
		if (g_unk0x00979ca0)
			g_unk0x008929ac = 5.0f;
		FUN_005202a2();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_00520216();
	FUN_0041de71();
	FUN_0041de27();
	if (g_unk0x00979ca0)
		g_unk0x008929ac = g_unk0x008929c8;
	sprintf(szText, "Near clip = %f \n", g_unk0x008929ac);
	OutputDebugStringA(szText);
	if (exitCode == 0)
		nextZone = -1;
	else
		FUN_00404cb4(&nextZone, exitCode == 2, hasBricks);
	FUN_0041c84a(handle);
	return nextZone;
}
