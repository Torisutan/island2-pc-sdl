#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
#include "Common/z09JST/c_hdrs/GameLoop.h"
#include "Common/z09JST/c_hdrs/JSTGame.h"
#include "Common/z09JST/c_hdrs/unk005ccae0.h"
#include "Common/z09JST/c_hdrs/unk005d1430.h"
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
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z09JST\\c_src\\GameLoop.c"

int g_unk0x05d4d49c;

// FUNCTION: ISLAND2 0x005cc230
void FUN_005cc230()
{
}

// FUNCTION: ISLAND2 0x005cc235
int FUN_005cc235(int* a)
{
	return FUN_0086c9bc(a, 64, 1);
}

// FUNCTION: ISLAND2 0x005cc251
void FUN_005cc251(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x005cc269
void FUN_005cc269()
{
}

// FUNCTION: ISLAND2 0x005cc26e
void FUN_005cc26e(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(&g_unk0x00975e44[0], g_unk0x00975e40, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
}

// Runs the zone and returns the next one.
// Unproven: the unused locals and the goto. A loop without a condition that ends in continue and break gives the same code as the goto.
// FUNCTION: ISLAND2 0x005cc2bd
int FUN_005cc2bd(int* a)
{
	int menuRes;
	float fadeTime;
	int winner;
	struct Matrix4 camMatrix;
	int index;
	int nextLevel;
	char won;
	int soundId;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int zoneState;

	exitCode = 1;
	fadeTime = 0.0f;
	won = 0;
	handle = FUN_0041c50d("_data\\z09JST.bob");
	FUN_0041de22("cas");
	FUN_0041dcf7("silence", "jst", "jst1");
	FUN_005d1430();
	FUN_00445342();
	FUN_0086c0ce();
	FUN_005cd1ff();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[15]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_0041abfe(&g_unk0x00975e44[15], 1);
restart:
	FUN_0041dccf(1);
	g_unk0x05d4d49c = 7;
	exitCode = 1;
	FUN_00421c4d(g_unk0x05d4d62c, "CASGJO13", &soundId);
	FUN_0041dd01(soundId, -1);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 124, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(65535);
		FUN_005cc251(&g_unk0x05d4d49c);
		switch (g_unk0x05d4d49c) {
		case 0:
		case 1:
			FUN_0044472d(22, 20, 0);
			FUN_00421cc4(g_unk0x05d4d62c, g_unk0x05d4d630, "CASGJO13", 1, 0, 320, 160, 30);
			break;
		case 2:
		case 4:
			FUN_0041abfe(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_005cc26e(&camMatrix);
		switch (g_unk0x05d4d49c) {
		case 1:
		case 2:
		case 4:
			FUN_00876813(&g_unk0x00975e44[0], g_unk0x00975e40);
			FUN_0041af55(&g_unk0x00975e44[0], g_unk0x00975e40);
			break;
		}
		FUN_0041dd4e();
		FUN_0041b0ab(&g_unk0x00975e44[0], g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004410fd();
		FUN_004298d0(&camMatrix);
		FUN_00881aff();
		exitCode = FUN_0086d7fd();
		switch (g_unk0x05d4d49c) {
		case 0:
			g_unk0x05d4d634 = 0;
			g_unk0x05d4d49c = 1;
			break;
		case 1:
			if (g_unk0x00975e80) {
				FUN_0041ddd0(0);
				g_unk0x05d4d49c = 9;
			}
			else {
				struct sUnk0044406e* pActor;

				pActor = g_unk0x00975e44[1].unk0x5c;
				if (!pActor->unk0x08)
					pActor->unk0x00->unk0x04->unk0x0c(&g_unk0x00975e44[1], pActor->unk0x00, &camMatrix, &g_unk0x009ccb18);
			}
			break;
		case 2:
			FUN_00445ecf();
			if (g_unk0x05d4d634)
				g_unk0x05d4d49c = 4;
			break;
		case 4:
			if (g_unk0x00975e80) {
				g_unk0x05d4d49c = 5;
				FUN_0086ccff();
				FUN_0041ddd0(0);
			}
			break;
		case 3:
			menuRes = FUN_0086c9bc(&g_unk0x05d4d49c, 64, 1);
			switch (menuRes) {
			case -1:
				prevStatus = 0;
				g_unk0x05d4d49c = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				prevStatus = 4;
				g_unk0x05d4d49c = 8;
				break;
			case 1:
				g_unk0x05d4d49c = FUN_008765c2();
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&g_unk0x05d4d49c, 0, g_unk0x05d4d634 == 1 ? 1 : 2);
			switch (menuRes) {
			case -1:
				prevStatus = 0;
				g_unk0x05d4d49c = 8;
				break;
			case -2:
				exitCode = 3;
				break;
			case -3:
				prevStatus = 4;
				g_unk0x05d4d49c = 8;
				break;
			case 1:
				prevStatus = g_unk0x05d4d634 == 1 ? 2 : 4;
				won = 1;
				exitCode = 1;
				g_unk0x05d4d49c = 8;
				break;
			}
			break;
		case 7:
			FUN_00425c20(fadeTime);
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				FUN_00429d30(4.0f, 200.0f, 500.0f, 400.0f, 0xff9966, 1);
				if (g_unk0x00979ca0)
					g_unk0x008929ac = 2.0f;
				fadeTime = 1.0f;
				g_unk0x05d4d49c = 0;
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
				g_unk0x05d4d49c = 2;
			FUN_00444e42(g_unk0x05d4d62c, 7);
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
			SDERROR_ASSERT(4, FILE_NAME, 354, ("Windows Shutdown"));
	}
	if (exitCode == 3) {
		FUN_00429d30(4.0f, 200.0f, 500.0f, 400.0f, 0, 1);
		FUN_005cd2b2();
		g_unk0x05d4d840->unk0x58 = 0;
		g_unk0x05d4d840->unk0x5c = 0;
		g_unk0x05d4d840->unk0x108 = 0;
		goto restart;
	}
	FUN_0041dccf(0);
	FUN_005cd2cd();
	FUN_0086c163();
	FUN_00445320();
	if (g_unk0x00979ca0)
		g_unk0x008929ac = g_unk0x008929c8;
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d4d634 == 1);
	FUN_0041c84a(handle);
	return nextLevel;
}
