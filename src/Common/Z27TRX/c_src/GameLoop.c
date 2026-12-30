#include <stdio.h>
#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z27TRX/c_hdrs/GameLoop.h"
#include "Common/Z27TRX/c_hdrs/unk006a4140.h"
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
#include "unk008825b0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z27TRX\\c_src\\GameLoop.c"

int g_unk0x05d4e070;
int g_unk0x05d4e074;
int g_unk0x05d4e078;
float g_unk0x05d4e07c;
float g_unk0x05d4e094;
int g_unk0x05d4e098;

// FUNCTION: ISLAND2 0x006a3440
void FUN_006a3440()
{
}

// FUNCTION: ISLAND2 0x006a3445
void FUN_006a3445(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x006a345d
void FUN_006a345d()
{
	FUN_0044472d(22, 20, 0);
	FUN_00421cc4(g_unk0x05d4e0d4, g_unk0x05d3fdd8, "ADSGTR12", 1, 0, 320, 120, 30);
}

// FUNCTION: ISLAND2 0x006a349e
void FUN_006a349e()
{
	char buffer[12];
	int state;

	state = FUN_00411495(255);
	FUN_0044472d(22, 20, 0);
	sprintf(buffer, "%5d", g_unk0x05d4e074);
	FUN_00421cc4(0, g_unk0x05d3fdd8, buffer, 1, 0, 320, 50, 30);
	if (state) {
		switch (state) {
		case 3:
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d3fdd8, "SGGOLD", 1, 0, 320, 100, 30);
			FUN_00421cc4(g_unk0x05d4e0d4, g_unk0x05d3fdd8, "ADSGTR01", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4e0d4, g_unk0x05d3fdd8, "ADSGTR02", 1, 0, 320, 320, 30);
			break;
		case 2:
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d3fdd8, "SGSILVER", 1, 0, 320, 100, 30);
			FUN_00421cc4(g_unk0x05d4e0d4, g_unk0x05d3fdd8, "ADSGTR03", 1, 0, 320, 150, 30);
			FUN_00421cc4(g_unk0x05d4e0d4, g_unk0x05d3fdd8, "ADSGTR04", 1, 0, 320, 320, 30);
			break;
		case 1:
			FUN_00421cc4(g_unk0x00976054, g_unk0x05d3fdd8, "SGBRONZE", 1, 0, 320, 100, 30);
			FUN_00421cc4(g_unk0x05d4e0d4, g_unk0x05d3fdd8, "ADSGTR05", 1, 0, 320, 150, 30);
			break;
		}
	}
	else {
		FUN_00421cc4(g_unk0x05d4e0d4, g_unk0x05d3fdd8, "ADSGTR06", 1, 0, 320, 100, 30);
		FUN_00421cc4(g_unk0x05d4e0d4, g_unk0x05d3fdd8, "ADSGTR07", 1, 0, 320, 270, 30);
	}
}

// FUNCTION: ISLAND2 0x006a36ef
void FUN_006a36ef()
{
	int minutes;
	int seconds;
	int time;

	time = (int) (g_unk0x05d4e094 / 30.0f);
	seconds = time % 60;
	minutes = time / 60;
	sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%d:%02d", minutes, seconds);
}

// FUNCTION: ISLAND2 0x006a3762
void FUN_006a3762(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_00882610(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18, g_unk0x009ccb0c);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x0c, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x006a37d2
int FUN_006a37d2(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	int msgSecond;
	int nextLevel;
	char won;
	int msgFirst;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int place;
	int prize;
	int count;
	int zoneState;

	prize = 2;
	fadeTime = 0.0f;
	won = 0;
	handle = FUN_0041c50d("_data\\z27TRX.bob");
	FUN_0041de22("adv");
	FUN_0041dcf7("flying", "trx", "trx1");
	FUN_00445342();
	FUN_006a4c65();
	FUN_0086c0ce();
	FUN_0042c090();
	FUN_0042c710(0);
	FUN_0042c710(1);
	FUN_004114b7(197, 3);
	FUN_006a4ef9();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[335]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	g_unk0x05d4e098 = 0;
	FUN_0041dccf(1);
	exitCode = 1;
	zoneState = 7;
	FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR12", &msgFirst);
	FUN_0041dd01(msgFirst, -1);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 202, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_006a3445(&zoneState);
		FUN_0042a1a0(g_unk0x05d4e100);
		switch (zoneState) {
		case 1:
			FUN_006a345d();
			break;
		case 2:
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_006a3762(&camMatrix);
		switch (zoneState) {
		case 2:
			FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_006a36ef();
		FUN_00881aff();
		switch (zoneState) {
		case 0:
			zoneState = 1;
			break;
		case 1:
			if (g_unk0x00975e80) {
				zoneState = 9;
				FUN_0041ddd0(0);
			}
			break;
		case 2:
			FUN_00445ecf();
			if (FUN_00411495(250) == 7) {
				zoneState = 4;
				FUN_0041ddd0(0);
				place = FUN_00411495(255);
				if (place) {
					switch (place) {
					case 3:
						if (!g_unk0x05d4e098) {
							FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR01", &msgFirst);
							FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR02", &msgSecond);
							FUN_0041dd01(msgFirst, msgSecond);
							g_unk0x05d4e098 = 1;
						}
						break;
					case 2:
						if (!g_unk0x05d4e098) {
							FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR03", &msgFirst);
							FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR04", &msgSecond);
							FUN_0041dd01(msgFirst, msgSecond);
							g_unk0x05d4e098 = 1;
						}
						break;
					case 1:
						if (!g_unk0x05d4e098) {
							FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR05", &msgFirst);
							FUN_0041dd01(msgFirst, -1);
							g_unk0x05d4e098 = 1;
						}
						break;
					}
				}
				else if (!g_unk0x05d4e098) {
					FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR06", &msgFirst);
					FUN_00421c4d(g_unk0x05d4e0d4, "ADSGTR07", &msgSecond);
					FUN_0041dd01(msgFirst, msgSecond);
					g_unk0x05d4e098 = 1;
				}
			}
			break;
		case 4:
			FUN_006a349e();
			if (g_unk0x00975e80) {
				prize = FUN_00411495(255) ? 1 : 2;
				FUN_0086ccff();
				zoneState = 5;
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
			menuRes = FUN_0086cd11(&zoneState, 0, prize == 1 ? 1 : 2);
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
				exitCode = prize == 1 ? 2 : 4;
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
				if (g_unk0x00979ca0)
					FUN_00429d30(4.0f, 250.0f, 250.0f, 100.0f, 0xcacce1, 1);
				else
					FUN_00429d30(4.0f, 450.0f, 450.0f, 100.0f, 0xcacce1, 1);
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
				FUN_00429ee0(g_unk0x05d4e0c8);
			}
			FUN_00444e42(g_unk0x05d4e0d4, 6);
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
			SDERROR_ASSERT(4, FILE_NAME, 459, ("Windows Shutdown"));
	}
	FUN_00420610(0, 0, 0);
	FUN_0041de76();
	if (exitCode == 3) {
		FUN_00429d30(4.0f, 250.0f, 250.0f, 100.0f, 0, 1);
		FUN_006a4ef9();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_0042a0b0(g_unk0x05d4e0a4);
	FUN_0042a0b0(g_unk0x05d4e168);
	FUN_00429f20();
	FUN_006a4f8d();
	FUN_0086c163();
	FUN_00445320();
	FUN_0041de71();
	FUN_0041de27();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, prize);
	FUN_0041c84a(handle);
	return nextLevel;
}
