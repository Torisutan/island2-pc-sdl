#include <stdio.h>
#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z28HAT/c_hdrs/GameLoop.h"
#include "Common/Z28HAT/c_hdrs/unk0055a600.h"
#include "Common/Z28HAT/c_hdrs/unk0055a6a0.h"
#include "Common/Z28HAT/c_hdrs/unk0055b600.h"
#include "Common/Z28HAT/c_hdrs/unk0055b6b0.h"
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
#include "unk00440fe0.h"
#include "unk00444330.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z28HAT\\c_src\\GameLoop.c"

int g_unk0x05d4d1e4;
int g_unk0x05d4d1e8;
int g_unk0x05d4d1ec;
int g_unk0x05d4d1f0;
int g_unk0x05d4d1f4;
int g_unk0x05d4d230;
unsigned char g_unk0x05d4d234;
char g_unk0x05d4d24d;
struct sUnk00421226* g_unk0x05d4d250;
class cUnk860c80* g_unk0x05d4d254;
int g_unk0x05d4d258;

// FUNCTION: ISLAND2 0x00559940
void FUN_00559940()
{
}

// FUNCTION: ISLAND2 0x00559945
void FUN_00559945(int* a)
{
	FUN_0086c9bc(a, 64, 1);
}

// FUNCTION: ISLAND2 0x00559961
void FUN_00559961(int* a)
{
	FUN_008764c0(a);
}

// Shows the score and what it is worth: gold, silver, bronze or nothing.
// FUNCTION: ISLAND2 0x00559979
void FUN_00559979()
{
	char text[12];

	if (FUN_00411495(74) < g_unk0x05d4d230)
		FUN_004114b7(74, g_unk0x05d4d230);
	FUN_0044472d(22, 20, 0);
	sprintf(text, "%5d", g_unk0x05d4d230);
	FUN_00421cc4(0, g_unk0x05d4d258, text, 1, 0, 320, 100, 30);
	if (!g_unk0x05d4d1f4)
		FUN_0041ddd0(0);
	if (g_unk0x05d4d230 >= 7500) {
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d4d258, "SGGOLD", 1, 0, 320, 150, 30);
		FUN_00421cc4(g_unk0x05d4d250, g_unk0x05d4d258, "ADSGMC01", 3, 0, 320, 200, 32);
		FUN_00421cc4(g_unk0x05d4d250, g_unk0x05d4d258, "ADSGMC02", 3, 0, 320, 320, 32);
		if (!g_unk0x05d4d1f4) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC01", &g_unk0x05d4d1ec);
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC02", &g_unk0x05d4d1e8);
			FUN_0041dd01(g_unk0x05d4d1ec, g_unk0x05d4d1e8);
			g_unk0x05d4d1f4 = 1;
		}
		g_unk0x05d4d234 = 1;
	}
	else if (g_unk0x05d4d230 >= 5000) {
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d4d258, "SGSILVER", 1, 0, 320, 150, 30);
		FUN_00421cc4(g_unk0x05d4d250, g_unk0x05d4d258, "ADSGMC03", 3, 0, 320, 200, 32);
		if (!g_unk0x05d4d1f4) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC03", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
			g_unk0x05d4d1f4 = 1;
		}
		g_unk0x05d4d234 = 1;
	}
	else if (g_unk0x05d4d230 >= 2500) {
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d4d258, "SGBRONZE", 1, 0, 320, 150, 30);
		FUN_00421cc4(g_unk0x05d4d250, g_unk0x05d4d258, "ADSGMC04", 3, 0, 320, 200, 32);
		if (!g_unk0x05d4d1f4) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC04", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
			g_unk0x05d4d1f4 = 1;
		}
		g_unk0x05d4d234 = 1;
	}
	else {
		FUN_00421cc4(g_unk0x05d4d250, g_unk0x05d4d258, "ADSGMC05", 3, 0, 320, 200, 32);
		if (!g_unk0x05d4d1f4) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC05", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
			g_unk0x05d4d1f4 = 1;
		}
	}
}

// FUNCTION: ISLAND2 0x00559cd1
void FUN_00559cd1(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x00559d20
int FUN_00559d20(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	int savedMode;
	int nextZone;
	int start;
	unsigned char won;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int bSaid;
	int zoneState;

	exitCode = 1;
	bSaid = 0;
	start = 1;
	zoneState = 0;
	fadeTime = 0.0f;
	won = 0;
	handle = FUN_0041c50d("_data\\z28HAT.bob");
	FUN_0042c090();
	FUN_0042c710(1);
	FUN_0042c710(5);
	FUN_0042c710(4);
	FUN_0055a600();
	FUN_0055b6b0();
	savedMode = g_unk0x0097633c[7];
	g_unk0x0097633c[7] = 1;
	FUN_0041de22("adv");
	FUN_0041dcf7("mrhates", "hat", 0);
	FUN_00445342();
	FUN_0055b515();
	FUN_0086c0ce();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[151]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	g_unk0x05d4d1f4 = 0;
	FUN_0041dccf(1);
	g_unk0x05d4d24d = 0;
	zoneState = 7;
	exitCode = 1;
	if (start) {
		g_unk0x05d4d1e4 = 0;
		FUN_004114b7(197, 4);
		FUN_004410dc(0);
	}
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 228, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_00559961(&zoneState);
		switch (zoneState) {
		case 1:
			if (start) {
				FUN_004410d2();
				FUN_0041abfe(&g_unk0x00975e44[152], 1);
				FUN_0041af55(&g_unk0x00975e44[152], 1);
				FUN_0041b0ab(&g_unk0x00975e44[152], 1, &camMatrix, &g_unk0x009ccb18);
			}
			if (!FUN_00441102()) {
				start = 0;
				FUN_0044472d(22, 20, 0);
				FUN_00421cc4(g_unk0x05d4d250, g_unk0x05d4d258, "ADSGMC19", 1, 0, 320, 120, 30);
				FUN_00421c4d(g_unk0x05d4d250, "ADSGMC19", &g_unk0x05d4d1ec);
				if (!bSaid) {
					FUN_0041dd01(g_unk0x05d4d1ec, -1);
					bSaid = 1;
				}
			}
			break;
		case 2:
			FUN_004410d2();
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		case 5:
			FUN_004410d2();
			break;
		}
		FUN_00559cd1(&camMatrix);
		switch (zoneState) {
		case 2:
			FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		case 5:
			if (g_unk0x05d4d234) {
				FUN_00445ecf();
				if (!FUN_00441102() && !g_unk0x05d4d1e4) {
					FUN_004114b7(197, 4);
					FUN_004410dc(1);
					g_unk0x05d4d1e4 = 1;
				}
			}
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_00881aff();
		switch (zoneState) {
		case 0:
			g_unk0x05d4d1f0 = 0;
			zoneState = 1;
			break;
		case 1:
			FUN_00445ecf();
			if (g_unk0x00975e80 && !FUN_00441102()) {
				zoneState = 9;
				FUN_0041ddd0(0);
				FUN_004114b7(197, 8);
			}
			break;
		case 2:
			FUN_00445ecf();
			FUN_0055b600();
			if (g_unk0x05d4d1f0)
				zoneState = 4;
			break;
		case 4:
			FUN_00559979();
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
			if (!FUN_00441102()) {
				menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d4d1f0 == 1 ? 1 : 2);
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
					exitCode = g_unk0x05d4d1f0 == 1 ? 2 : 4;
					won = 1;
					prevStatus = exitCode;
					exitCode = 1;
					zoneState = 8;
					break;
				}
			}
			break;
		case 7:
			FUN_00425c20(fadeTime);
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				FUN_00429d30(4.0f, 80.0f, 300.0f, 150.0f, 0xffe8a6, 1);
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
				FUN_00429ee0(g_unk0x05d4d254);
			}
			FUN_00444e42(g_unk0x05d4d250, 5);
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
			SDERROR_ASSERT(4, FILE_NAME, 490, ("Windows Shutdown"));
	}
	if (exitCode == 3) {
		FUN_00429d30(4.0f, 80.0f, 300.0f, 150.0f, 0, 1);
		FUN_0055b5c8();
		FUN_0055a600();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_0055b5e8();
	FUN_0086c163();
	FUN_00445320();
	FUN_00429f20();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextZone = -1;
	else
		FUN_00404cb4(&nextZone, exitCode == 2, g_unk0x05d4d230 >= 2500);
	FUN_0041c84a(handle);
	g_unk0x0097633c[7] = savedMode;
	return nextZone;
}
