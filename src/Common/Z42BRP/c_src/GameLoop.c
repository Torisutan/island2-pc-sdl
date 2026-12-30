#include <stdio.h>
#include <windows.h>

#include "compiler.h"
#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z42BRP/c_hdrs/GameLoop.h"
#include "Common/Z42BRP/c_hdrs/pepbrp.h"
#include "Common/Z42BRP/c_hdrs/peptop.h"
#include "Common/Z42BRP/c_hdrs/unk007ce6a0.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "MSFMV.h"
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
#include "unk00404fb0.h"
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
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z42BRP\\c_src\\GameLoop.c"

int g_unk0x05d50c34;
int g_unk0x05d50c38;
int g_unk0x05d50c3c;
int g_unk0x05d50c40;
int g_unk0x05d50c44;
int g_unk0x05d50c48;
int g_unk0x05d50c4c;
int g_unk0x05d50c50;

// FUNCTION: ISLAND2 0x007cd810
void FUN_007cd810()
{
}

// FUNCTION: ISLAND2 0x007cd815
void FUN_007cd815(int* a)
{
	FUN_008765cc(a);
}

// FUNCTION: ISLAND2 0x007cd82d
void FUN_007cd82d(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x007cd845
void FUN_007cd845(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: the unused local and the goto. A loop without a condition that ends in continue and break gives the same code as the goto.
// FUNCTION: ISLAND2 0x007cd894
int FUN_007cd894(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 matWorld;
	int hasWon;
	int msgShown;
	unsigned int index;
	int nextLevel;
	char won;
	int points;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int timeTaken;
	char text[32];
	int mins;
	int unused;
	int zoneState;
	int secs;

	fadeTime = 0.0f;
	won = 0;
	hasWon = FUN_00411495(11);
	msgShown = 0;
	handle = FUN_0041c50d("_data\\z42BRP.bob");
	FUN_0041de22("ogl");
	FUN_0041dcf7("brikster", "brp", "brp1");
	FUN_00445342();
	FUN_007cedd3();
	FUN_0086c0ce();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[90]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_0042c090();
	for (index = 0; index < (unsigned int) g_unk0x00975e40; index++) {
		switch (index) {
		case 14:
		case 19:
		case 20:
		case 21:
		case 22:
		case 23:
		case 24:
		case 25:
		case 26:
		case 27:
		case 28:
		case 29:
		case 30:
		case 31:
		case 32:
		case 33:
		case 34:
		case 35:
		case 36:
		case 37:
		case 38:
		case 39:
		case 40:
		case 41:
		case 42:
		case 43:
		case 44:
		case 45:
		case 46:
		case 47:
		case 48:
		case 49:
		case 50:
		case 51:
		case 52:
		case 53:
		case 54:
		case 55:
		case 56:
		case 57:
		case 58:
		case 59:
		case 60:
		case 61:
		case 62:
		case 63:
		case 64:
		case 65:
		case 66:
		case 67:
		case 68:
		case 69:
		case 70:
		case 77:
		case 78:
		case 79:
			FUN_0042c710(index);
			break;
		}
	}
restart:
	g_unk0x05d50c50 = 0;
	g_unk0x05d50c34 = 0;
	FUN_0041dccf(1);
	exitCode = 1;
	zoneState = 7;
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 194, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_007cd82d(&zoneState);
		g_unk0x05d50c3c = g_unk0x05d50c48;
		g_unk0x05d50c48 = FUN_0041df8b();
		switch (zoneState) {
		case 2:
			FUN_004410d2();
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
			if (!FUN_00441102()) {
				if (!g_unk0x05d50d48)
					g_unk0x05d50c38 += g_unk0x05d50c48 - g_unk0x05d50c3c;
				secs = g_unk0x05d50c38 / 60;
				mins = secs / 60;
				secs = secs % 60;
				sprintf(text, "%02d:%02d", mins, secs);
				FUN_00421cc4(0, g_unk0x05d50c4c, text, 3, 0, 500, 50, 32);
			}
			if (FUN_00411495(250) == 2 && !msgShown)
				zoneState = 10;
			FALLTHROUGH;
		default:
			FUN_007cd845(&matWorld);
			switch (zoneState) {
			case 0:
				if (g_unk0x00975e80) {
					zoneState = 2;
					g_unk0x05d50c38 = 0;
					g_unk0x05d50c3c = 0;
					g_unk0x05d50c48 = FUN_0041df8b();
				}
				break;
			case 2:
				FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
				break;
			}
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &matWorld, &g_unk0x009ccb18);
		FUN_004298d0(&matWorld);
		FUN_00881aff();
		switch (zoneState) {
		case 0:
			zoneState = 1;
			break;
		case 1:
			FUN_0044472d(22, 20, 0);
			FUN_00421cc4(g_unk0x05d50d00, g_unk0x05d50c4c, "OGSGBP34", 3, 0, 320, 100, 32);
			if (!g_unk0x05d50c50) {
				FUN_00421c4d(g_unk0x05d50d00, "OGSGBP34", &g_unk0x05d50c40);
				FUN_0041dd01(g_unk0x05d50c40, -1);
				g_unk0x05d50c50 = 1;
			}
			FUN_007d04e0(&g_unk0x00975e44[90]);
			if (g_unk0x00975e80) {
				zoneState = 9;
				g_unk0x05d50c38 = 0;
				g_unk0x05d50c3c = 0;
				g_unk0x05d50c48 = FUN_0041df8b();
				FUN_0041ddd0(0);
			}
			break;
		case 2:
			FUN_00445ecf();
			if (g_unk0x05d50d4c && !FUN_00441102()) {
				if (g_unk0x05d50d4c == 1) {
					zoneState = 4;
					FUN_00420610(0, 0, 0);
				}
				else
					g_unk0x05d50d4c--;
			}
			break;
		case 4:
			if (!g_unk0x05d50c34)
				FUN_0041ddd0(0);
			timeTaken = g_unk0x05d50c38 / 60;
			secs = timeTaken;
			mins = secs / 60;
			secs = secs % 60;
			if (timeTaken < 60)
				timeTaken = 60;
			points = 10000 - (timeTaken - 60) * 55;
			if (points < 0)
				points = 0;
			FUN_0044472d(22, 20, 0);
			sprintf(text, "Score %d", points);
			FUN_00421cc4(0, g_unk0x05d50c4c, text, 1, 0, 320, 100, 30);
			if (points > FUN_00411495(150))
				FUN_004114b7(150, points);
			if (points >= 8350) {
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d50c4c, "SGGOLD", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d50d00, g_unk0x05d50c4c, "OGSGBP01", 3, 0, 320, 200, 32);
				FUN_00421cc4(g_unk0x05d50d00, g_unk0x05d50c4c, "OGSGBP02", 3, 0, 320, 320, 32);
				if (!g_unk0x05d50c34) {
					FUN_00421c4d(g_unk0x05d50d00, "OGSGBP01", &g_unk0x05d50c40);
					FUN_00421c4d(g_unk0x05d50d00, "OGSGBP02", &g_unk0x05d50c44);
					FUN_0041dd01(g_unk0x05d50c40, g_unk0x05d50c44);
					g_unk0x05d50c34 = 1;
				}
				if (FUN_00411495(207) < 3)
					FUN_004114b7(207, 3);
			}
			else if (points >= 5050) {
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d50c4c, "SGSILVER", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d50d00, g_unk0x05d50c4c, "OGSGBP03", 3, 0, 320, 200, 32);
				FUN_00421cc4(g_unk0x05d50d00, g_unk0x05d50c4c, "OGSGBP04", 3, 0, 320, 320, 32);
				if (!g_unk0x05d50c34) {
					FUN_00421c4d(g_unk0x05d50d00, "OGSGBP03", &g_unk0x05d50c40);
					FUN_00421c4d(g_unk0x05d50d00, "OGSGBP04", &g_unk0x05d50c44);
					FUN_0041dd01(g_unk0x05d50c40, g_unk0x05d50c44);
					g_unk0x05d50c34 = 1;
				}
				if (FUN_00411495(207) < 2)
					FUN_004114b7(207, 2);
			}
			else {
				FUN_00421cc4(g_unk0x00976054, g_unk0x05d50c4c, "SGBRONZE", 1, 0, 320, 150, 30);
				FUN_00421cc4(g_unk0x05d50d00, g_unk0x05d50c4c, "OGSGBP05", 3, 0, 320, 200, 32);
				FUN_00421cc4(g_unk0x05d50d00, g_unk0x05d50c4c, "OGSGBP06", 3, 0, 320, 320, 32);
				if (!g_unk0x05d50c34) {
					FUN_00421c4d(g_unk0x05d50d00, "OGSGBP05", &g_unk0x05d50c40);
					FUN_00421c4d(g_unk0x05d50d00, "OGSGBP06", &g_unk0x05d50c44);
					FUN_0041dd01(g_unk0x05d50c40, g_unk0x05d50c44);
					g_unk0x05d50c34 = 1;
				}
				if (FUN_00411495(207) < 1)
					FUN_004114b7(207, 1);
			}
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
			menuRes = FUN_0086cd11(&zoneState, 0, 1);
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
				exitCode = 2;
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
			FUN_007d04e0(&g_unk0x00975e44[90]);
			FUN_00425c20(fadeTime);
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				fadeTime = 1.0f;
				FUN_00425c20(fadeTime);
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
				FUN_00429f30(-1);
				FUN_00429ee0(g_unk0x05d50c58);
			}
			FUN_00444e42(g_unk0x05d50d00, 3);
			break;
		case 10:
			if (g_unk0x00975e80) {
				zoneState = 2;
				FUN_00429f30(0);
				msgShown = 1;
			}
			FUN_00444e42(g_unk0x05d50ce0, 5);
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
			SDERROR_ASSERT(4, FILE_NAME, 595, ("Windows Shutdown"));
	}
	if (exitCode == 3) {
		FUN_007cef58();
		msgShown = 0;
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_007cef73();
	FUN_0086c163();
	FUN_00445320();
	FUN_0041de71();
	FUN_0041de27();
	FUN_0041aa0d(0);
	FUN_00429f20();
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, 1);
	if (g_unk0x00979ca0)
		g_unk0x008929ac = g_unk0x008929c8;
	if (exitCode == 2 && !hasWon) {
		FUN_0041dce3();
		FUN_00405c20();
		FUN_0081c670("OutroFMV.mpg");
		FUN_00405c40();
		FUN_00408000();
		FUN_0041dcd4();
	}
	FUN_0041c84a(handle);
	return nextLevel;
}
