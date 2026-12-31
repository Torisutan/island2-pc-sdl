#include <string.h>
#include <windows.h>

#include "Platform.h"
#include "unk00404210.h"
#include "Collision.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Load.h"
#include "PCDBG_File.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDError.h"
#include "SDMode.h"
#include "SDPad.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "hOLO.h"
#include "seabed.h"
#include "unk00401a20.h"
#include "unk00404a40.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk00418c80.h"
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
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk00878340.h"
#include "unk00881af0.h"

#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "Common/Z50LTC/c_hdrs/AGobs.h"
#include "Common/Z50LTC/c_hdrs/GameLoop.h"
#include "Common/Z50LTC/c_hdrs/People.h"
#include "Common/Z50LTC/c_hdrs/pepswitc.h"
#include "Common/Z50LTC/c_hdrs/unk0081e100.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z50LTC\\c_src\\GameLoop.c"

struct sUnk0094c378 g_unk0x0094c378[27] = {
	{0, 12, "Paul Baker", "Programmer", 120, 119, 0, -1, 0, 120},
	{0, 13, "Paul Scully", "Programmer", 120, 302, 1, -1, 1, 120},
	{0, 14, "Phil Hodgson", "Programmer", 120, 343, 4, -1, 2, 120},
	{-2, 15, "Andy Bray", "Programmer", 120, 12, 2, -1, 3, 437},
	{0, 16, "John Moss", "Artist", 120, 128, 0, -1, 4, 120},
	{0, 18, "Roy Stewart", "Artist", 120, 130, 0, -1, 5, 120},
	{0, 19, "Toby Harrison-Banfield", "Artist", 120, 116, 0, -1, 6, 120},
	{0, 20, "Matt Pearson", "Artist", 120, 133, 0, -1, 7, 120},
	{-1, 21, "Lara Sweeney", "Associate Producer", 120, 123, 0, -1, 8, 120},
	{0, 22, "Rich Carter", "Artist", 120, 126, 0, -1, 9, 120},
	{-2, 24, "Sean Parkinson", "Programmer", 120, 261, 0, -1, 11, 120},
	{-2, 25, "Jim Southworth", "Lead Animator", 120, 121, 0, -1, 12, 120},
	{0, 27, "Jalea Clements", "Programmer", 120, 210, 0, -1, 13, 120},
	{-1, 28, "Rich Hancock", "Associate Producer", 120, 225, 0, -1, 14, 120},
	{0, 29, "Steve Hughes", "Lead Programmer", 137, 137, 0, -1, 15, 137},
	{-1, 30, "Darren Drabwell", "Producer", 72, 95, 0, -1, 16, 117},
	{0, 31, "Robert Carter", "Lead Artist", 120, 125, 0, -1, 17, 120},
	{1, 26, "Andronikos Antonakakis", "Artist", 120, 131, 0, -1, 18, 120},
	{1, 33, "Ade Smith", "Programmer", 130, 122, 0, -1, 19, 120},
	{1, 34, "Alex Comer", "Programmer", 120, 297, 0, -1, 20, 120},
	{1, 35, "Ed Bradley", "Programmer", 120, 217, 0, -1, 21, 121},
	{1, 36, "Gary Leonardi", "Artist", 120, 131, 0, -1, 22, 120},
	{1, 37, "Ian Peaker", "Artist", 120, 148, 0, -1, 23, 120},
	{1, 38, "Jeb", "Programmer", 120, 225, 0, -1, 24, 120},
	{1, 39, "David Spencer", "Programmer", 120, 3, 0, -1, 25, 120},
	{1, 40, "Simon Philips", "Lead Artist", 120, 147, 0, -1, 26, 120},
	{-1, -1, "", "", -1, -1, -1, -1, -1, 0},
};
int g_unk0x05d51720;
int g_unk0x05d51724;
int g_unk0x05d51728[27];
class cUnk860c80* g_unk0x05d51794;

// FUNCTION: ISLAND2 0x0081d250
void FUN_0081d250()
{
}

// FUNCTION: ISLAND2 0x0081d255
void FUN_0081d255(int* a)
{
	FUN_008764c0(a);
}

// FUNCTION: ISLAND2 0x0081d26d
void FUN_0081d26d()
{
}

// FUNCTION: ISLAND2 0x0081d272
void FUN_0081d272(struct Matrix4* a)
{
	FUN_00424c9c(a, &g_unk0x009ccb18);
	FUN_0042af70(g_unk0x00975e44, g_unk0x00975e40, &g_unk0x009ccb18);
	FUN_0042a0d0(&g_unk0x009ccb18.unk0x00, &g_unk0x009ccb18.unk0x3c, &g_unk0x009ccb18.unk0x30);
}

// Runs the zone and returns how it ended.
// FUNCTION: ISLAND2 0x0081d2c1
int FUN_0081d2c1()
{
	int exitCode = 1;
	int prevStatus = UNSET_INT;
	int zoneState = 7;
	int menuRes;
	float fadeTime = 0.0f;
	unsigned char won = 0;
	struct Matrix4 camMatrix;

	// In the original this zone gives the number of Ogel Island, so a game saved here would go on there.
	FUN_004114b7(89, PlatformRestores() ? 34 : 27);
	FUN_004114b7(5, PlatformRestores() ? 34 : 27);
	while (exitCode == 1) {
		if (!g_unk0x009765d4) {
			PlatformWaitEvent();
			if (FUN_00404560())
				SDERROR_ASSERT(4, FILE_NAME, 80, ("Windows Shutdown"));
			continue;
		}
		FUN_0041f6e1();
		FUN_00425c10(0xffff);
		FUN_0081d255(&zoneState);
		switch (zoneState) {
		case 2:
			FUN_004410d2();
			FUN_0041abfe(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_0081d272(&camMatrix);
		switch (zoneState) {
		case 0:
			zoneState = 2;
			break;
		case 2:
			FUN_00876813(g_unk0x00975e44, g_unk0x00975e40);
			FUN_0041af55(g_unk0x00975e44, g_unk0x00975e40);
			break;
		}
		FUN_008849ac();
		FUN_0081e13c();
		FUN_0041dd4e();
		FUN_0041b0ab(g_unk0x00975e44, g_unk0x00975e40, &camMatrix, &g_unk0x009ccb18);
		FUN_004298d0(&camMatrix);
		FUN_004410fd();
		FUN_00445ecf();
		FUN_00881aff();
		if (zoneState != 8 && exitCode != 1) {
			zoneState = 8;
			prevStatus = exitCode;
			exitCode = 1;
			won = 1;
		}
		switch (zoneState) {
		case 7:
			FUN_00425c20(fadeTime);
			if (fadeTime < 1.0f)
				fadeTime += PER_FRAME(0.0625f);
			else {
				fadeTime = 1.0f;
				zoneState = 0;
			}
			break;
		case 0:
			g_unk0x05d51724 = 0;
			zoneState = 1;
			break;
		case 1:
			if (g_unk0x00975e80) {
				zoneState = 2;
				FUN_00429ee0(g_unk0x05d51794);
			}
			break;
		case 2:
			if (g_unk0x05d51724)
				zoneState = 4;
			break;
		case 4:
			if (g_unk0x00975e80) {
				zoneState = 5;
				FUN_0086ccff();
			}
			break;
		case 3:
			menuRes = FUN_0086c9bc(&zoneState, 0x80, 0);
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
				exitCode = 1;
				zoneState = 8;
				break;
			}
			break;
		case 5:
			menuRes = FUN_0086cd11(&zoneState, 0, g_unk0x05d51724 == 1 ? 1 : 2);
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
				exitCode = g_unk0x05d51724 == 1 ? 2 : 4;
				break;
			}
			switch (exitCode) {
			case 0:
			case 4:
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
		case 8:
			FUN_00425c20(fadeTime);
			if (fadeTime > 0.0f)
				fadeTime -= PER_FRAME(0.0625f);
			else {
				fadeTime = 0.0f;
				if (won == 1)
					exitCode = prevStatus;
				else
					exitCode = 0;
				won = 2;
			}
			break;
		}
		if (FUN_00411495(5) != FUN_00411495(89)) {
			g_unk0x05d51720 = FUN_00411495(5);
			exitCode = 8;
		}
		else if (exitCode == 6)
			g_unk0x05d51720 = FUN_00404b87();
		FUN_0042aa40(g_unk0x009ccafc);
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
			SDERROR_ASSERT(4, FILE_NAME, 363, ("Windows Shutdown"));
	}
	return exitCode;
}

// Runs the zone and returns the next one.
// Unused space: 4 bytes, here count.
// FUNCTION: ISLAND2 0x0081d8af
int FUN_0081d8af(int* a)
{
	intptr_t handle;
	int count; // not used
	int res;

	handle = FUN_0041c50d("_data\\z50LTC.bob");
	FUN_0041de22("adv");
	FUN_0041dcf7("adventur", "adv", 0);
	FUN_00445342();
	FUN_0086c0ce();
	FUN_0081e089();
	FUN_0081e100();
	FUN_0042c090();
	FUN_0042c710(1);
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[11]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_00414ccb();
	FUN_0041a64e(2);
	FUN_0086d840();
	FUN_0041dccf(1);
	res = FUN_0081d2c1();
	FUN_0041dccf(0);
	FUN_0041de76();
	FUN_0041a83b();
	FUN_0081e290();
	FUN_0081e0d6();
	FUN_0086c163();
	FUN_00445320();
	FUN_0041de71();
	FUN_0041de27();
	FUN_00429f20();
	FUN_0041aa0d(0);
	if (!res)
		g_unk0x05d51720 = -1;
	FUN_0041c84a(handle);
	return g_unk0x05d51720;
}

// The sounds of the people.
// FUNCTION: ISLAND2 0x0081d9e0
void FUN_0081d9e0()
{
	FUN_0041dcc5();
	g_unk0x05d51728[0] = FUN_00429fb0(314);
	g_unk0x05d51728[1] = FUN_00429fb0(868);
	g_unk0x05d51728[2] = FUN_00429fb0(704);
	g_unk0x05d51728[3] = FUN_00429fb0(180);
	g_unk0x05d51728[4] = FUN_00429fb0(300);
	g_unk0x05d51728[5] = FUN_00429fb0(300);
	g_unk0x05d51728[6] = FUN_00429fb0(300);
	g_unk0x05d51728[7] = FUN_00429fb0(300);
	g_unk0x05d51728[8] = FUN_00429fb0(96);
	g_unk0x05d51728[9] = FUN_00429fb0(120);
	g_unk0x05d51728[10] = FUN_00429fb0(815);
	g_unk0x05d51728[11] = FUN_00429fb0(245);
	g_unk0x05d51728[12] = FUN_00429fb0(382);
	g_unk0x05d51728[13] = FUN_00429fb0(182);
	g_unk0x05d51728[14] = FUN_00429fb0(381);
	g_unk0x05d51728[15] = FUN_00429fb0(18);
	g_unk0x05d51728[16] = FUN_00429fb0(875);
	g_unk0x05d51728[17] = FUN_00429fb0(119);
	g_unk0x05d51728[18] = FUN_00429fb0(300);
	g_unk0x05d51728[19] = FUN_00429fb0(331);
	g_unk0x05d51728[20] = FUN_00429fb0(333);
	g_unk0x05d51728[21] = FUN_00429fb0(380);
	g_unk0x05d51728[22] = FUN_00429fb0(98);
	g_unk0x05d51728[23] = FUN_00429fb0(300);
	g_unk0x05d51728[24] = FUN_00429fb0(379);
	g_unk0x05d51728[25] = FUN_00429fb0(378);
	g_unk0x05d51728[26] = FUN_00429fb0(377);
}

// Gives the people their behaviours.
// Unproven: the type of buffer. The code shows one buffer of this size for two kinds of data.
// FUNCTION: ISLAND2 0x0081dbc8
void FUN_0081dbc8()
{
	unsigned int person;
	int count;
	struct sUnk004b90cc buffer;
	struct sUnk004b90cc* info = &buffer;

	g_unk0x00975e44[28].unk0x0c.x += 8.0f;
	FUN_0081d9e0();
	for (person = 0; g_unk0x0094c378[person].unk0x04 != -1; person++) {
		FUN_0086d47c(&g_unk0x00975e44[g_unk0x0094c378[person].unk0x04]);
		count = 0;
		FUN_0086d507(g_unk0x00975e44[g_unk0x0094c378[person].unk0x04].unk0x5c, 19);
		memset(info, 0, sizeof(struct sUnk004b90cc));
		((struct sUnk0081ec52*) info)->unk0x00 = person;
		FUN_0086d182(&g_unk0x00975e44[g_unk0x0094c378[person].unk0x04], FUN_0081ec52, info, count++, 2, 0, 0);
		g_unk0x00975e44[g_unk0x0094c378[person].unk0x04].unk0x60 |= 0x40;
	}
	for (person = 1; person < (unsigned int) g_unk0x00975e40; person++) {
		if (!g_unk0x00975e44[person].unk0x5c && g_unk0x00975e44[person].unk0x00[0] == 'G')
			FUN_00429780(&g_unk0x00975e44[person]);
	}
	g_unk0x00975e44[23].unk0x60 = 0;
	g_unk0x00975e44[60].unk0x60 = 0;
	g_unk0x00975e44[61].unk0x60 = 0;
	g_unk0x05de1ca0 = -800.0f;
	FUN_0086d47c(&g_unk0x00975e44[53]);
	FUN_0086d507(g_unk0x00975e44[53].unk0x5c, 38);
	memset(info, 0, sizeof(struct sUnk004b90cc));
	info->unk0x00.x = 16.0f;
	info->unk0x00.y = 24.0f;
	info->unk0x00.z = 16.0f;
	info->unk0x1a = 1;
	info->unk0x1b = 1;
	info->unk0x18 = 2;
	FUN_0086d182(&g_unk0x00975e44[53], FUN_004b90cc, info, 0, 2, 1, 1);
	memcpy(g_unk0x00975e44[1].unk0x00, "LAND", 4);
}

// FUNCTION: ISLAND2 0x0081de5a
void FUN_0081de5a(int a)
{
	FUN_0086d406(a);
	g_unk0x05d51794 = FUN_00429eb0("ad2");
	FUN_00429d30(4.0f, 100.0f, 800.0f, 500.0f, 0xffff, 1);
	g_unk0x05de1da4 = -10.0f;
	FUN_0042b740("_Data\\GENERICBITS\\Backdrop\\");
	FUN_00429580(&g_unk0x00975e44[1]);
	FUN_0042a890(500.0f);
	FUN_0042a8a0(8.0f);
	FUN_004114b7(94, 1);
	g_unk0x05de1e80 = 0;
	FUN_0086d47c(&g_unk0x00975e44[11]);
	FUN_0086d507(g_unk0x00975e44[11].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[11], FUN_0081effb, 0, 0, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[11], FUN_00873d10, 0, 1, 94, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[11], FUN_00878c2c, 0, 2, 94, 4, 4);
	FUN_004232a3(g_unk0x00975e44[11].unk0x08, 27, 0.0f);
	FUN_0081dbc8();
	g_unk0x05de1e7c = 32;
	g_unk0x009ccb08 = &g_unk0x00975e44[11].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	FUN_00429ee0(g_unk0x05d51794);
	FUN_004221e4(&g_unk0x00975e44[11].unk0x0c, 0.0f, 3.1415f, 0.0f, -4.684f, 5.196f, 114.424f);
	g_unk0x00975e44[11].unk0x4c = 0.0f;
	g_unk0x00975e44[11].unk0x50 = 3.1415f;
	g_unk0x00975e44[11].unk0x54 = 0.0f;
	g_unk0x00975e44[17].unk0x60 &= ~2;
}

// FUNCTION: ISLAND2 0x0081e06b
void FUN_0081e06b()
{
	FUN_0086d724();
	FUN_0042a8a0(2.0f);
}

// FUNCTION: ISLAND2 0x0081e089
void FUN_0081e089()
{
	FUN_004298a0("GENERICBITS");
	FUN_0082e032();
	FUN_0081de5a(1);
	FUN_00440fe0(0);
}

// FUNCTION: ISLAND2 0x0081e0bb
void FUN_0081e0bb()
{
	FUN_0081f0d0();
	FUN_0081de5a(0);
}

// FUNCTION: ISLAND2 0x0081e0d6
void FUN_0081e0d6()
{
	FUN_0042a8a0(2.0f);
	FUN_0081e06b();
	FUN_0086cef0();
	FUN_0087dca6();
}
