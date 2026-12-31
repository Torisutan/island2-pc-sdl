#include <stdio.h>
#include <windows.h>

#include "Restored.h"
#include "Platform.h"
#include "unk00404210.h"
#include "Common/z22bip/c_hdrs/GameLoop.h"
#include "Common/z22bip/c_hdrs/Init.h"
#include "Common/z22bip/c_hdrs/Takeoff.h"
#include "Common/z22bip/c_hdrs/unk0071cfe0.h"
#include "Common/z22bip/c_hdrs/Walk.h"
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
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\GameLoop.c"

int g_unk0x05d50344;

// FUNCTION: ISLAND2 0x0071b4e0
void FUN_0071b4e0()
{
}

// FUNCTION: ISLAND2 0x0071b4e5
int FUN_0071b4e5(int* a)
{
	return FUN_0086c9bc(a, 64, 1);
}

// FUNCTION: ISLAND2 0x0071b501
void FUN_0071b501(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x0071b519
void FUN_0071b519()
{
}

// FUNCTION: ISLAND2 0x0071b51e
void FUN_0071b51e(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_00882610(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18, g_unk0x009ccb0c);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: the goto. A loop without a condition that ends in continue and break gives the same code.
// FUNCTION: ISLAND2 0x0071b58e
int FUN_0071b58e(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	char buffer[12];
	int nState;
	int nextLevel;
	char won;
	int k;
	int soundId;
	intptr_t handle;
	int exitCode;
	int exitState = UNSET_INT;
	int stage;
	int highScore;
	static const char* const followHim[] = {"ADSGBI14"};

	fadeTime = 0.0f;
	won = 0;
	handle = FUN_0041c50d("_data\\z22BIP.bob");
	FUN_0071cfe0();
	FUN_00445342();
	FUN_0086c0ce();
	FUN_004298a0("z22bip");
	FUN_0071cdf7();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[74]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	FUN_0041dccf(1);
	stage = 7;
	exitCode = 1;
	FUN_00421c4d(g_unk0x05d50378, "ADSGBI15", &soundId);
	FUN_0041dd01(soundId, -1);
	RestoredTalk(g_unk0x05d50378, followHim, 1);
	g_unk0x05d507ac = 0;
	for (k = 0; k < 50; k++)
		FUN_0072086e();
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 137, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_0071b501(&stage);
		switch (stage) {
		case 0:
			FUN_0071dae7();
			FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI15", 1, 0, 320, 80, 30);
			break;
		case 2:
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			if (g_unk0x05d50344)
				FUN_00882d60();
			break;
		case 4:
			highScore = FUN_00411495(39);
			if (highScore < g_unk0x05d507a8->unk0x74) {
				FUN_004114b7(39, g_unk0x05d507a8->unk0x74);
				switch (g_unk0x05d507ac) {
				case 0:
				case 1:
				case 2:
					FUN_004114b7(214, 0);
					break;
				case 3:
					FUN_004114b7(214, 1);
					break;
				case 4:
					FUN_004114b7(214, 2);
					break;
				default:
					FUN_004114b7(214, 3);
					break;
				}
			}
			sprintf(buffer, "%5d", g_unk0x05d507a8->unk0x74);
			FUN_00421cc4(0, g_unk0x05d50470, buffer, 1, 0, 320, 50, 30);
			if (g_unk0x05d507ac == 1) {
				if (PlatformRestores())
					FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "BIP10", 1, 0, 320, 100, 30);
				FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI06", 1, 0, 320, 140, 30);
				FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI07", 1, 0, 320, 300, 30);
			}
			if (g_unk0x05d507ac == 2) {
				FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI06", 1, 0, 320, 140, 30);
				FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI07", 1, 0, 320, 300, 30);
			}
			if (g_unk0x05d507ac > 2) {
				if (g_unk0x05d507ac == 3) {
					FUN_00421cc4(g_unk0x00976054, g_unk0x05d50470, "SGBRONZE", 1, 0, 320, 100, 30);
					FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI04", 1, 0, 320, 140, 30);
					FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI05", 1, 0, 320, 300, 30);
				}
				if (g_unk0x05d507ac == 4) {
					FUN_00421cc4(g_unk0x00976054, g_unk0x05d50470, "SGSILVER", 1, 0, 320, 100, 30);
					FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI02", 1, 0, 320, 140, 30);
					FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI03", 1, 0, 320, 300, 30);
				}
				if (g_unk0x05d507ac > 4) {
					FUN_00421cc4(g_unk0x00976054, g_unk0x05d50470, "SGGOLD", 1, 0, 320, 100, 30);
					FUN_00421cc4(g_unk0x05d50378, g_unk0x05d50470, "ADSGBI01", 1, 0, 320, 140, 30);
				}
			}
			break;
		}
		FUN_0071b51e(&camMatrix);
		switch (stage) {
		case 0:
			if (g_unk0x00975e80) {
				stage = 9;
				FUN_0041ddd0(0);
			}
			break;
		case 2:
			FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_0071dae7();
			break;
		case 9:
			if (g_unk0x00975e80) {
				stage = 2;
				FUN_00429ee0(g_unk0x05d504c0);
				FUN_0042a1a0(g_unk0x05d5053c);
			}
			FUN_00444e42(g_unk0x05d50378, 5);
			break;
		}
		FUN_0041dd4e();
		FUN_00882630(&g_unk0x05d5037c, &camMatrix, &g_unk0x009ccb18, g_unk0x009ccb0c);
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_00881aff();
		switch (stage) {
		case 0:
			FUN_0044472d(22, 20, 0);
			break;
		case 4:
			FUN_0044472d(22, 20, 0);
			if (g_unk0x00975e80) {
				stage = 5;
				FUN_0041ddd0(0);
			}
			break;
		case 2:
			FUN_00445ecf();
			if (g_unk0x05d507ac && stage != 5) {
				FUN_0086ccff();
				stage = 4;
				FUN_0041ddd0(0);
				if (g_unk0x05d507ac == 1 || g_unk0x05d507ac == 2) {
					FUN_00421c4d(g_unk0x05d50378, "ADSGBI06", &soundId);
					FUN_00421c4d(g_unk0x05d50378, "ADSGBI07", &nState);
					FUN_0041dd01(soundId, nState);
				}
				if (g_unk0x05d507ac > 2) {
					if (g_unk0x05d507ac == 3) {
						FUN_00421c4d(g_unk0x05d50378, "ADSGBI04", &soundId);
						FUN_00421c4d(g_unk0x05d50378, "ADSGBI05", &nState);
						FUN_0041dd01(soundId, nState);
					}
					if (g_unk0x05d507ac == 4) {
						FUN_00421c4d(g_unk0x05d50378, "ADSGBI02", &soundId);
						FUN_00421c4d(g_unk0x05d50378, "ADSGBI03", &nState);
						FUN_0041dd01(soundId, nState);
					}
					if (g_unk0x05d507ac > 4) {
						FUN_00421c4d(g_unk0x05d50378, "ADSGBI01", &soundId);
						FUN_0041dd01(soundId, -1);
					}
				}
			}
			break;
		case 3:
			menuRes = FUN_0086c9bc(&stage, 64, 1);
			switch (menuRes) {
			case -1:
				exitState = 0;
				stage = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				exitState = 4;
				stage = 8;
				break;
			case 1:
				stage = FUN_008765c2();
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&stage, 0, g_unk0x05d507ac > 2 ? 1 : 2);
			switch (menuRes) {
			case -1:
				exitState = 0;
				stage = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				exitState = 4;
				stage = 8;
				break;
			case 1:
				exitCode = g_unk0x05d507ac > 2 ? 2 : 4;
				won = 1;
				exitState = exitCode;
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
				FUN_00429d30(4.0f, 400.0f, 500.0f, 300.0f, 65535, 1);
				fadeTime = 1.0f;
				stage = 0;
			}
			break;
		case 8:
			FUN_00425c20(fadeTime);
			if (fadeTime > 0.0f)
				fadeTime -= PER_FRAME(0.0625f);
			else {
				fadeTime = 0.0f;
				exitCode = exitState;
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
		if (FUN_00404560())
			SDERROR_ASSERT(4, FILE_NAME, 483, ("Windows Shutdown"));
	}
	if (exitCode == 3) {
		FUN_00429d30(4.0f, 400.0f, 500.0f, 300.0f, 0, 1);
		FUN_0071cf67();
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_0071cfab();
	FUN_0086c163();
	FUN_00445320();
	FUN_00429f20();
	FUN_0086d724();
	FUN_0086cef0();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d507ac > 2);
	FUN_0041c84a(handle);
	return nextLevel;
}
