#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
#include "Common/Z21FSH/c_hdrs/Bertha.h"
#include "Common/Z21FSH/c_hdrs/FSwitch.h"
#include "Common/Z21FSH/c_hdrs/GameLoop.h"
#include "Common/Z21FSH/c_hdrs/Init.h"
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
#include "unk00440fe0.h"
#include "unk00444330.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"
#include "unk008825b0.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z21FSH\\c_src\\GameLoop.c"

int g_unk0x05d50ee0;
int g_unk0x05d50ee4;
class cUnk860c80* g_unk0x05d50ee8;
int g_unk0x05d50ef0;
struct sUnk00421226* g_unk0x05d50fd8;

// FUNCTION: ISLAND2 0x00808fd0
void FUN_00808fd0()
{
}

// FUNCTION: ISLAND2 0x00808fd5
int FUN_00808fd5(int* a)
{
	return FUN_0086c9bc(a, 64, 1);
}

// FUNCTION: ISLAND2 0x00808ff1
void FUN_00808ff1(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x00809009
void FUN_00809009(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// Runs the zone and returns the next one.
// Unproven: the three locals that are not used, and the goto. A loop without a condition that ends in continue and break gives the same code as the goto.
// FUNCTION: ISLAND2 0x00809041
int FUN_00809041(int* a)
{
	int menuRes;
	float fadeTime;
	struct Matrix4 camMatrix;
	int nextLevel;
	unsigned char won;
	unsigned char played;
	int soundId;
	intptr_t handle;
	int exitCode;
	int prevStatus = UNSET_INT;
	int i;
	int loop;
	int count;
	int zoneState;

	exitCode = 1;
	zoneState = 0;
	fadeTime = 0.0f;
	won = 0;
	handle = FUN_0041c50d("_data\\z21FSH.bob");
	FUN_0042c090();
	FUN_0042c710(4);
	FUN_00445342();
	FUN_0080add0();
	FUN_0080a1bd();
	FUN_0086c0ce();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[6]);
	FUN_0042a9e0(g_unk0x009ccafc);
restart:
	played = 0;
	FUN_0041dccf(1);
	zoneState = 7;
	exitCode = 1;
	FUN_0080a3c0();
	g_unk0x008929ac = 4.0f;
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 106, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_00808ff1(&zoneState);
		switch (zoneState) {
		case 1:
			FUN_004410d2();
			FUN_0041abfe(&g_unk0x00975e44[5], 1);
			FUN_0041af55(&g_unk0x00975e44[5], 1);
			FUN_0041b0ab(&g_unk0x00975e44[5], 1, &camMatrix, &g_unk0x009ccb18);
			if (!FUN_00441102()) {
				FUN_0044472d(22, 20, 0);
				FUN_00421cc4(g_unk0x05d50fd8, g_unk0x05d50ef0, "ADSGFI14", 1, 0, 320, 80, 30);
				FUN_00421c4d(g_unk0x05d50fd8, "ADSGFI14", &soundId);
				if (!played) {
					FUN_0041dd01(soundId, -1);
					played = 1;
				}
			}
			break;
		case 2:
			FUN_004410d2();
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
			if (g_unk0x05d50ee4)
				FUN_00882ad0(&camMatrix, &g_unk0x009ccb18);
			break;
		case 5:
			FUN_004410d2();
			break;
		}
		FUN_00809009(&camMatrix);
		switch (zoneState) {
		case 2:
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_00881aff();
		FUN_004298d0(&camMatrix);
		exitCode = FUN_0086d7fd();
		switch (zoneState) {
		case 0:
			g_unk0x05d50ee0 = 0;
			zoneState = 1;
			break;
		case 1:
			if (!FUN_00441102()) {
				if (g_unk0x00975e80)
					zoneState = 9;
				FUN_0041ddd0(0);
			}
			else
				FUN_00445ecf();
			break;
		case 2:
			FUN_00445ecf();
			if (g_unk0x05d50ee0) {
				zoneState = 5;
				FUN_0086ccff();
				FUN_0041ddd0(0);
			}
			break;
		case 4:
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
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d50ee0 == 1 ? 1 : 2);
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
				exitCode = g_unk0x05d50ee0 == 1 ? 2 : 4;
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
				FUN_00429d30(4.0f, 100.0f, 800.0f, 500.0f, 0xffff, 0);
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
				won = 2;
			}
			break;
		case 9:
			if (g_unk0x00975e80) {
				zoneState = 2;
				FUN_00429ee0(g_unk0x05d50ee8);
			}
			FUN_00444e42(g_unk0x05d50fd8, 4);
			break;
		}
		FUN_0041dd4e();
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
		if (exitCode != 1 && won != 2) {
			if (zoneState != 8)
				prevStatus = exitCode;
			exitCode = 1;
			won = 1;
			zoneState = 8;
		}
		if (FUN_00404560())
			SDERROR_ASSERT(4, FILE_NAME, 327, ("Windows Shutdown"));
	}
	FUN_0041dccf(0);
	if (exitCode == 3) {
		FUN_00429d30(4.0f, 100.0f, 800.0f, 500.0f, 0, 0);
		FUN_0080a34a();
		goto restart;
	}
	FUN_0086c163();
	FUN_0080a38b();
	FUN_00429f20();
	FUN_0041aa0d(0);
	if (exitCode == 0)
		nextLevel = -1;
	else
		FUN_00404cb4(&nextLevel, exitCode == 2, g_unk0x05d50ee0 == 1);
	FUN_0041c84a(handle);
	return nextLevel;
}
