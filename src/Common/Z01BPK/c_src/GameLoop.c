#include <math.h>
#include <stdio.h>
#include <windows.h>

#include "Common/Z01BPK/c_hdrs/GameLoop.h"
#include "Common/Z01BPK/c_hdrs/Init.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Manager.h"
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
#include "unk00421f40.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"
#include "unk00444330.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z01BPK\\c_src\\GameLoop.c"

int g_unk0x05d50dd0;
int g_unk0x05d50ec8;
int g_unk0x05d50ecc;
unsigned char g_unk0x05d50ed0;
float g_unk0x05d50ec0;
struct sUnk00421226* g_unk0x05d50dfc;
int g_unk0x05d50e0c;
int g_unk0x05d50e20;

// FUNCTION: ISLAND2 0x007e6900
void FUN_007e6900()
{
	FUN_0044472d(22, 20, 0);
	FUN_00421cc4(g_unk0x05d50dfc, g_unk0x05d50e20, "BPK2", 1, 0, 320, 60, 30);
}

// FUNCTION: ISLAND2 0x007e6941
void FUN_007e6941()
{
	char text[12];
	int score;

	// Only in the German program: the sound of the board stops.
	if (!IsEnglishEdition())
		FUN_0042a0b0(g_unk0x05d50e14);
	score = g_unk0x05d50ec8;
	FUN_0044472d(22, 20, 0);
	if (g_unk0x05d50ec8 > 0) {
		sprintf(text, "%d", score);
		FUN_00421cc4(0, g_unk0x05d50e20, text, 1, 0, 320, 50, 10);
	}
	switch (g_unk0x05d50ecc) {
	case 1:
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d50e20, "SGBRONZE", 1, 0, 320, 100, 8);
		break;
	case 2:
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d50e20, "SGSILVER", 1, 0, 320, 100, 8);
		break;
	case 3:
		FUN_00421cc4(g_unk0x00976054, g_unk0x05d50e20, "SGGOLD", 1, 0, 320, 100, 6);
		break;
	}
	if (g_unk0x05d50ed0 == 1)
		FUN_00421cc4(g_unk0x05d50dfc, g_unk0x05d50e20, "BPK1", 1, 0, 320, 150, 20);
}

// The name of the trick.
// FUNCTION: ISLAND2 0x007e6a8d
void FUN_007e6a8d()
{
	int anim;
	char string[12];

	anim = FUN_0042332b(g_unk0x00975e44[35].unk0x08);
	switch (anim) {
	case 82:
		sprintf(string, "BPK3");
		break;
	case 15:
		sprintf(string, "BPK4");
		break;
	case 17:
		sprintf(string, "BPK5");
		break;
	case 10:
		sprintf(string, "BPK6");
		break;
	case 16:
		sprintf(string, "BPK7");
		break;
	case 25:
		sprintf(string, "BPK8");
		break;
	case 94:
		sprintf(string, "BPK9");
		break;
	case 84:
		sprintf(string, "BPK10");
		break;
	case 103:
		sprintf(string, "BPK11");
		break;
	case 92:
		sprintf(string, "BPK12");
		break;
	case 96:
		sprintf(string, "BPK13");
		break;
	case 95:
		sprintf(string, "BPK14");
		break;
	case 105:
		sprintf(string, "BPK15");
		break;
	case 104:
		sprintf(string, "BPK16");
		break;
	case 101:
		sprintf(string, "BPK17");
		break;
	case 107:
		sprintf(string, "BPK18");
		break;
	case 102:
		sprintf(string, "BPK19");
		break;
	case 100:
		sprintf(string, "BPK20");
		break;
	case 106:
		sprintf(string, "BPK21");
		break;
	case 109:
		sprintf(string, "BPK22");
		break;
	case 108:
		sprintf(string, "BPK23");
		break;
	default:
		sprintf(string, "           ");
		break;
	}
	FUN_00421cc4(g_unk0x05d50dfc, g_unk0x05d50e20, string, 1, 0, 325, 450, 30);
}

// FUNCTION: ISLAND2 0x007e6da9
void FUN_007e6da9()
{
}

// FUNCTION: ISLAND2 0x007e6dae
void FUN_007e6dae(int* a)
{
	FUN_0086c9bc(a, 64, 1);
}

// FUNCTION: ISLAND2 0x007e6dca
void FUN_007e6dca(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x007e6de2
void FUN_007e6de2()
{
}

// FUNCTION: ISLAND2 0x007e6de7
void FUN_007e6de7(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x007e6e1f
int FUN_007e6e1f(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	int index;
	int nextLevel;
	unsigned char won;
	int handle;
	int exitCode;
	int prevStatus;
	float dist;
	struct Vector3 diff;
	int stage;
	struct Vector3 forward;

	exitCode = 1;
	stage = 0;
	fadeTime = 0.0f;
	won = 0;
	dist = 0.0f;
	handle = FUN_0041c50d("_data\\z01BPK.bob");
	FUN_007e7d56();
	FUN_0042c090();
	FUN_0042c710(22);
	FUN_0042c710(32);
	FUN_0042c710(34);
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[35]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	stage = 7;
	exitCode = 1;
	FUN_0041dccf(1);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			MSG msg;

			while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE) == TRUE) {
				if (msg.message == WM_QUIT)
					SDERROR_ASSERT(4, FILE_NAME, 258, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_007e6dca(&stage);
		switch (stage) {
		case 2:
			FUN_004410d2();
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
		default:
			FUN_007e6de7(&camMatrix);
			switch (stage) {
			case 0:
				stage = 1;
				break;
			case 2:
				FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
				FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
				break;
			}
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_00881aff();
		switch (stage) {
		case 0:
			stage = 1;
			g_unk0x05d50ec0 = 0.0f;
			break;
		case 1:
			FUN_007e6900();
			if (g_unk0x00975e80) {
				stage = 2;
				FUN_00429ee0(g_unk0x05d50e0c);
			}
			g_unk0x05d50ec0 = 0.0f;
			break;
		case 2:
			index = 37;
			while (index <= 55) {
				FUN_0042336a(g_unk0x00975e44[index].unk0x08, 1.0f);
				COPY_ROW(forward, g_unk0x00975e44[index].unk0x0c, 2);
				diff.x = g_unk0x00975e44[35].unk0x0c.x - g_unk0x00975e44[index].unk0x0c.x;
				diff.y = g_unk0x00975e44[35].unk0x0c.y - g_unk0x00975e44[index].unk0x0c.y;
				diff.z = g_unk0x00975e44[35].unk0x0c.z - g_unk0x00975e44[index].unk0x0c.z;
				if (forward.x * diff.x + forward.y * diff.y + forward.z * diff.z > 0.9f)
					g_unk0x00975e44[index].unk0x50 = (float) atan2(diff.x, diff.z);
				else if (forward.x * diff.x + forward.y * diff.y + forward.z * diff.z > 0.0f)
					g_unk0x00975e44[index].unk0x50 += PER_FRAME(0.3926991f);
				else
					g_unk0x00975e44[index].unk0x50 -= PER_FRAME(0.3926991f);
				FUN_004221e4(&g_unk0x00975e44[index].unk0x0c, 0.0f, g_unk0x00975e44[index].unk0x50, 0.0f, g_unk0x00975e44[index].unk0x0c.x, g_unk0x00975e44[index].unk0x0c.y, g_unk0x00975e44[index].unk0x0c.z);
				index++;
			}
			FUN_007e6a8d();
			dist += PER_FRAME(0.1f);
			if (g_unk0x05d50dd0)
				stage = 4;
			break;
		case 4:
			FUN_007e6941();
			if (g_unk0x05d50ec8 > 0) {
				if (g_unk0x00975e80) {
					stage = 5;
					FUN_0086ccff();
				}
			}
			else {
				stage = 5;
				FUN_0086ccff();
			}
			break;
		case 3:
			menuRes = FUN_0086c9bc(&stage, 64, 1);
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
				stage = FUN_008765c2();
			switch (exitCode) {
			case 0:
			case 4:
				prevStatus = exitCode;
				exitCode = 1;
				stage = 8;
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&stage, 0, g_unk0x05d50dd0 == 1 ? 1 : 2);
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
				exitCode = g_unk0x05d50dd0 == 1 ? 2 : 4;
				break;
			}
			g_unk0x05d50dd0 = 0;
			switch (exitCode) {
			case 0:
			case 4:
				prevStatus = exitCode;
				exitCode = 1;
				stage = 8;
				break;
			default:
				break;
			case 2:
				won = 1;
				prevStatus = exitCode;
				exitCode = 1;
				stage = 8;
				break;
			}
			break;
		case 7:
			FUN_00425c20(fadeTime);
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				fadeTime = 1.0f;
				stage = 0;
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
					SDERROR_ASSERT(4, FILE_NAME, 464, ("Windows Shutdown"));
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
	}
	if (exitCode == 3) {
		FUN_007e8138();
		goto restart;
	}
	if (g_unk0x00979ca0)
		g_unk0x008929ac = g_unk0x008929c8;
	FUN_0041dccf(0);
	FUN_007e80e7();
	FUN_0041aa0d(0);
	g_unk0x009749b8 = 27;
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d50dd0 == 1);
	FUN_0041c84a(handle);
	return nextLevel;
}
