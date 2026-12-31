#include <math.h>
#include <windows.h>

#include "Platform.h"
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
#include "unk00404210.h"
#include "unk00404a40.h"
#include "unk0040a640.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk008765e0.h"
#include "unk00881af0.h"

#include "Common/z60FRE/c_hdrs/GameLoop.h"
#include "Common/z60FRE/c_hdrs/Menu.h"
#include "Common/z60FRE/c_hdrs/unk007a8da0.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z60FRE\\c_src\\GameLoop.c"

int g_unk0x05d50a74;

// FUNCTION: ISLAND2 0x007a8750
void FUN_007a8750(int* a)
{
}

// FUNCTION: ISLAND2 0x007a8755
int FUN_007a8755(int* a)
{
	return FUN_0086cacd(a, 0);
}

// Reads the buttons.
// FUNCTION: ISLAND2 0x007a8768
void FUN_007a8768(int* a)
{
	g_unk0x00975e84 = g_unk0x00975e7c;
	g_unk0x00975e7c = FUN_0041f9c9(0, &g_unk0x00975e88);
	g_unk0x00975e80 = (g_unk0x00975e7c ^ g_unk0x00975e84) & g_unk0x00975e7c;
}

// FUNCTION: ISLAND2 0x007a87a3
void FUN_007a87a3(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
}

// FUNCTION: ISLAND2 0x007a87eb
int FUN_007a87eb()
{
	return -1;
}

// Not in the original. The island behind the menu is only as wide as a picture of 4:3 needs, with nothing beside it. In a wide one it is shown larger, so that
// it fills the width and loses its top and bottom.
static float MenuAngle()
{
	float stretch = PlatformStretch(g_unk0x00976738);

	return stretch > 1.0f ? (float) (2.0 * atan(tan(0.5) / stretch)) : 1.0f;
}

// Runs the menu and returns the next zone.
// Unused space: 4 bytes, here count.
// FUNCTION: ISLAND2 0x007a87f3
int FUN_007a87f3(int* a)
{
	intptr_t handle;
	int exitCode = 1;
	int zoneState = 7;
	float fadeTime = 0.0f;
	float creditPos = -240.0f;
	int rolling = 0;
	int count; // not used
	int choice;
	int prevStatus = UNSET_INT;
	struct Matrix4 matrix;
	int nextLevel = UNSET_INT;

	handle = FUN_0041c50d("_data\\z60FRE.bob");
	if (!g_unk0x05d50a74) {
		g_unk0x00975d28 = 1;
		FUN_007a87eb();
		g_unk0x00975d28 = 0;
	}
	g_unk0x05d50a74 = 1;
	FUN_00445342();
	FUN_0042c090();
	FUN_007a945c();
	FUN_0086c0ce();
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(g_unk0x00975e44);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_0041dccf(1);
	FUN_007a992a();
	FUN_00414c87();
	if (PlatformStretch(g_unk0x00976738) > 1.0f)
		FUN_0040a700(MenuAngle());
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
		
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 146, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_007a8768(&zoneState);
		if (zoneState == 3)
			zoneState = 2;
		switch (zoneState) {
		case 0:
			FUN_0040a700(MenuAngle());
			FUN_00429ee0(g_unk0x05d50a78);
			break;
		case 2:
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_007a87a3(&matrix);
		switch (zoneState) {
		case 0:
			zoneState = 2;
			break;
		case 2:
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &matrix, &g_unk0x009ccb18);
		FUN_00881aff();
		switch (zoneState) {
		case 7:
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				fadeTime = 1.0f;
				zoneState = 0;
			}
			FUN_00425c20(fadeTime);
			break;
		case 8:
			if (fadeTime > 0.0f)
				fadeTime -= PER_FRAME(0.0625f);
			else {
				fadeTime = 0.0f;
				exitCode = prevStatus;
			}
			FUN_00425c20(fadeTime);
			break;
		case 2:
			if (!rolling) {
				choice = FUN_007a8755(&zoneState);
				if (choice == -1) {
					nextLevel = -2;
					prevStatus = 0;
					zoneState = 8;
				}
				if (choice == 1)
					zoneState = 8;
				if (choice == -4) {
					rolling = 1;
					creditPos = -480.0f;
				}
				if (choice == -3) {
					nextLevel = -1;
					prevStatus = 2;
					zoneState = 8;
					FUN_004114b7(5, nextLevel);
				}
			}
			else {
				if (FUN_007a997c(creditPos))
					rolling = 0;
			}
			creditPos += PER_FRAME(1.0f);
			break;
		}
		FUN_004298d0(&matrix);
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
		
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 285, ("Windows Shutdown"));
		}
	}
	fadeTime = 1.0f;
	while (fadeTime >= 0.0f) {
		FUN_00425c10(0xffff);
		FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
		FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
		FUN_007a87a3(&matrix);
		FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &matrix, &g_unk0x009ccb18);
		FUN_00425c20(fadeTime);
		fadeTime -= PER_FRAME(0.0625f);
		FUN_0041dfdd();
	}
	FUN_007a9ed7();
	FUN_0041dccf(0);
	FUN_00429f20();
	FUN_007a94bf();
	FUN_0086c163();
	FUN_0041aa0d(0);
	if (exitCode == 2 && FUN_00411495(89) == FUN_00404b87())
		FUN_007a8750(&nextLevel);
	FUN_00445320();
	FUN_0041c84a(handle);
	return nextLevel;
}
