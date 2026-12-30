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
#include "SGGen.h"
#include "SGPauseM.h"
#include "unk00401a20.h"
#include "unk00404a40.h"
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

#include "Common/z36CNT/c_hdrs/GameLoop.h"
#include "Common/z36CNT/c_hdrs/Init.h"
#include "Common/z36CNT/c_hdrs/Walk.h"
#include "Common/z36CNT/c_hdrs/unk006cf530.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z36CNT\\c_src\\GameLoop.c"

int g_unk0x05d4e1c8;

// FUNCTION: ISLAND2 0x006cecc0
void FUN_006cecc0()
{
}

// FUNCTION: ISLAND2 0x006cecc5
void FUN_006cecc5(int* a)
{
	FUN_0086c9bc(a, 0x40, 1);
}

// FUNCTION: ISLAND2 0x006cece1
void FUN_006cece1(int* a)
{
	FUN_008764c0(a);
}

// Shows the time, the score and the speed.
// FUNCTION: ISLAND2 0x006cecf9
void FUN_006cecf9()
{
	sprintf(g_unk0x05d3fde0.unk0x30.unk0x04, "%d", (int) g_unk0x05d4e260 / 30);
	sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%d", g_unk0x05d4e21c);
	FUN_0042b770(g_unk0x00975e44[3].unk0x04, 0, 6, 2, g_unk0x05d4e218);
	g_unk0x05d4e280++;
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = g_unk0x05d4e284;
	if (g_unk0x05d3fde0.unk0x3a8.unk0x80 == g_unk0x05d3fde0.unk0x3a8.unk0x78)
		FUN_0042a1a0(g_unk0x05d4e210);
	else
		FUN_0042a1b0(g_unk0x05d4e210);
	FUN_00445ecf();
}

// FUNCTION: ISLAND2 0x006cedb5
void FUN_006cedb5(struct Matrix4* a)
{
	g_unk0x05d4e220 = *a;
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: count, which is not used, and the goto. A loop without a condition that ends in continue and break gives the same code as the goto.
// FUNCTION: ISLAND2 0x006cee17
int FUN_006cee17(int* a)
{
	int menuRes;
	int count;
	int zoneState = 0;
	float fadeTime = 0.0f;
	int nextLevel;
	unsigned char won = 0;
	intptr_t handle = FUN_0041c50d("_data\\z36CNT.bob");
	int prevStatus = UNSET_INT;
	int exitCode;
	struct Matrix4 camMatrix;

	FUN_0042c090();
	FUN_0041de22("lgi");
	FUN_0041dcf7("silence", "cnt", 0);
	FUN_004298a0("z36cnt");
	FUN_00445342();
	FUN_006cfadd();
	FUN_0086c0ce();
	FUN_006cfb80();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[19]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	g_unk0x05d4e1c8 = 0;
	FUN_0041dccf(1);
	zoneState = 7;
	exitCode = 1;
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 135, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_006cece1(&zoneState);
		switch (zoneState) {
		case 1:
		case 2:
		case 4:
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_006cedb5(&camMatrix);
		switch (zoneState) {
		case 1:
		case 2:
		case 4:
			FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_00881aff();
		switch (zoneState) {
		case 0:
			g_unk0x05d4e268 = 0;
			zoneState = 1;
			FUN_0042b770(g_unk0x00975e44[3].unk0x04, 0, 6, 2, 98);
			break;
		case 1:
			FUN_006cfda6();
			if (g_unk0x00975e80) {
				zoneState = 9;
				FUN_0041ddd0(0);
			}
			FUN_0042b770(g_unk0x00975e44[3].unk0x04, 0, 6, 2, 98);
			break;
		case 2:
			FUN_006cecf9();
			if (g_unk0x05d4e268)
				zoneState = 4;
			break;
		case 4:
			FUN_006cfe35();
			if (g_unk0x00975e80) {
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
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d4e268 == 1 ? 1 : 2);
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
				exitCode = g_unk0x05d4e268 == 1 ? 2 : 4;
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
			FUN_00444e42(g_unk0x05d4e27c, 4);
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
			SDERROR_ASSERT(4, FILE_NAME, 365, ("Windows Shutdown"));
	}
	if (exitCode == 3) {
		FUN_006cfb80();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_006cfbb9();
	FUN_0086c163();
	FUN_00445320();
	FUN_0041de71();
	FUN_0041de27();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d4e268 == 1);
	FUN_0041c84a(handle);
	return nextLevel;
}
