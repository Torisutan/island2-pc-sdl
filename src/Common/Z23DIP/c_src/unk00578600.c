// No assert names this file.

#include <string.h>

#include "Common/Z14OSD/c_hdrs/Gems.h"
#include "Common/Z23DIP/c_hdrs/AGobs.h"
#include "Common/Z23DIP/c_hdrs/PeppSw.h"
#include "Common/Z23DIP/c_hdrs/unk00578600.h"
#include "Common/Z23DIP/c_hdrs/unk0057a200.h"
#include "Common/Z23DIP/c_hdrs/unk0057c0d0.h"
#include "Collision.h"
#include "hOLO.h"
#include "Load.h"
#include "Manager.h"
#include "SDAnim.h"
#include "seabed.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "sgswim.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"
#include "unk00878340.h"

int g_unk0x05d4d318;
int g_unk0x05d4d31c;
int g_unk0x05d4d320;
int g_unk0x05d4d324;
int g_unk0x05d4d328;
int g_unk0x05d4d32c;
int g_unk0x05d4d330;
int g_unk0x05d4d334;
int g_unk0x05d4d338;
int g_unk0x05d4d33c;
int g_unk0x05d4d340;
int g_unk0x05d4d344;
int g_unk0x05d4d348;
int g_unk0x05d4d34c;
int g_unk0x05d4d350;
int g_unk0x05d4d354;
int g_unk0x05d4d358;
int g_unk0x05d4d35c;
int g_unk0x05d4d360;
int g_unk0x05d4d364;
int g_unk0x05d4d368;
int g_unk0x05d4d36c;
int g_unk0x05d4d370;

// Loads the sounds of the zone.
// FUNCTION: ISLAND2 0x00578600
void FUN_00578600()
{
	FUN_0041dcc5();
	g_unk0x05d4d318 = FUN_00429fb0(789);
	g_unk0x05d4d33c = FUN_00429fb0(790);
	g_unk0x05d4d344 = FUN_00429fb0(791);
	g_unk0x05d4d328 = FUN_00429fb0(792);
	g_unk0x05d4d32c = FUN_00429fb0(793);
	g_unk0x05d4d320 = FUN_00429fb0(794);
	g_unk0x05d4d324 = FUN_00429fb0(795);
	g_unk0x05d4d330 = FUN_00429fb0(796);
	g_unk0x05d4d350 = FUN_00429fb0(801);
	g_unk0x05d4d354 = FUN_00429fb0(802);
	g_unk0x05d4d338 = FUN_00429fb0(798);
	g_unk0x05d4d340 = FUN_00429fb0(799);
	g_unk0x05d4d334 = FUN_00429fb0(800);
	g_unk0x05d4d348 = FUN_00429fb0(781);
	g_unk0x05d4d31c = FUN_00429fb0(797);
	g_unk0x05d4d34c = FUN_0042a180(780);
	g_unk0x05d4d368 = FUN_0042a180(790);
	g_unk0x05d4d370 = FUN_0042a180(791);
	g_unk0x05d4d36c = FUN_0042a180(792);
	g_unk0x05d4d35c = FUN_0042a180(793);
	g_unk0x05d4d358 = FUN_0042a180(794);
	g_unk0x05d4d364 = FUN_0042a180(795);
	g_unk0x05d4d360 = FUN_0042a180(796);
}

// Gives the actors their properties, by the first letters of their names.
// FUNCTION: ISLAND2 0x005787af
void FUN_005787af(void* a)
{
	struct Vector3 pos;
	unsigned int i;
	int flag;

	flag = 1;
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x00[0] == 'G' && g_unk0x00975e44[i].unk0x00[1] == 'E' && g_unk0x00975e44[i].unk0x00[2] == 'M') {
			FUN_0086d47c(&g_unk0x00975e44[i]);
			FUN_0086d182(&g_unk0x00975e44[i], FUN_00600e30, 0, 0, 60, flag, 0);
			flag <<= 1;
		}
		else if (g_unk0x00975e44[i].unk0x00[0] == 'P' && g_unk0x00975e44[i].unk0x00[1] == 'M')
			FUN_00429850(&g_unk0x00975e44[i], 1.6f, 16.0f);
		else if (g_unk0x00975e44[i].unk0x00[0] == 'T' && g_unk0x00975e44[i].unk0x00[1] == 'K')
			FUN_00429850(&g_unk0x00975e44[i], 1.6f, 16.0f);
		else if (g_unk0x00975e44[i].unk0x00[0] == 'R' && g_unk0x00975e44[i].unk0x00[1] == 'R')
			FUN_00429850(&g_unk0x00975e44[i], 1.6f, 16.0f);
		else if (g_unk0x00975e44[i].unk0x00[0] == 'R' && g_unk0x00975e44[i].unk0x00[1] == 'K')
			FUN_00429780(&g_unk0x00975e44[i]);
		else if (g_unk0x00975e44[i].unk0x00[0] == 'B' && g_unk0x00975e44[i].unk0x00[1] == 'R')
			g_unk0x00975e44[i].unk0x60 |= 0x10;
		else if (g_unk0x00975e44[i].unk0x00[0] == 'B' && g_unk0x00975e44[i].unk0x00[1] == 'S')
			g_unk0x00975e44[i].unk0x60 |= 0x10;
	}
	FUN_00429780(&g_unk0x00975e44[50]);
	FUN_004297b0(&g_unk0x00975e44[1], &pos);
	pos.y += 2.0f;
	FUN_00429720(&g_unk0x00975e44[1], pos.x, pos.y, pos.z);
	g_unk0x00975e44[154].unk0x60 |= 0x10;
	g_unk0x00975e44[173].unk0x60 |= 0x10;
	g_unk0x00975e44[174].unk0x60 |= 0x10;
	g_unk0x00975e44[175].unk0x60 |= 0x10;
	g_unk0x00975e44[17].unk0x60 |= 0x10;
	g_unk0x00975e44[195].unk0x60 |= 0x10;
	g_unk0x00975e44[196].unk0x60 |= 0x10;
	g_unk0x00975e44[44].unk0x60 |= 0x10;
	g_unk0x00975e44[87].unk0x60 |= 0x10;
	FUN_00429780(&g_unk0x00975e44[197]);
	FUN_00429780(&g_unk0x00975e44[198]);
}

// FUNCTION: ISLAND2 0x00578bdb
void FUN_00578bdb()
{
	int state;

	state = FUN_00411495(88);
	FUN_00440fe0(2);
	FUN_00441036("z23DIP", "ai");
	FUN_00441067(0, "ADV07", "ADV07");
	FUN_00441067(1, "ADV10", "ADV10");
}

// Gives the actors their behaviours, the first time (1) or again (0).
// FUNCTION: ISLAND2 0x00578c45
void FUN_00578c45(int a)
{
	char buffer[92];
	int level;

	level = FUN_00411495(88);
	memcpy(g_unk0x00975e44[10].unk0x00, "TRC1", 4);
	memcpy(g_unk0x00975e44[19].unk0x00, "TRC2", 4);
	FUN_00429d30(4.0f, 300.0f, 500.0f, 400.0f, 65535, 1);
	FUN_00429580(&g_unk0x00975e44[2]);
	memcpy(g_unk0x00975e44[13].unk0x00, "JTHN", 4);
	memcpy(g_unk0x00975e44[14].unk0x00, "MPRD", 4);
	memcpy(g_unk0x00975e44[15].unk0x00, "DRKL", 4);
	FUN_0087b769(0, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(1, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(2, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(3, 113, 121, 130, 129, 0.032f);
	FUN_004232a3(g_unk0x00975e44[16].unk0x08, 27, 0.0f);
	g_unk0x009749b8 = 27;
	FUN_00884370(1, "_Data\\z23DIP\\Waypoints\\W_PATH");
	FUN_00429580(&g_unk0x00975e44[2]);
	FUN_0086d406(a);
	if (level <= 47) {
		FUN_0057c0d0();
		g_unk0x00975e44[266].unk0x60 &= ~2;
		g_unk0x00975e44[266].unk0x60 |= 0x10;
	}
	else if (level <= 50) {
		FUN_0057a200();
		g_unk0x00975e44[266].unk0x60 &= ~2;
		g_unk0x00975e44[266].unk0x60 |= 0x20;
	}
	else {
		FUN_0057a200();
		g_unk0x00975e44[266].unk0x60 &= ~2;
		g_unk0x00975e44[266].unk0x60 |= 0x20;
		g_unk0x00975e44[13].unk0x60 &= ~2;
		g_unk0x00975e44[15].unk0x60 &= ~2;
		g_unk0x00975e44[14].unk0x60 &= ~2;
	}
	g_unk0x00975e44[194].unk0x60 &= ~2;
	g_unk0x00975e44[194].unk0x60 |= 0x20;
	FUN_005787af(buffer);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d507(g_unk0x00975e44[0].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_0086dfb5, buffer, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[27], 255, 2);
	g_unk0x05de1e7c = 28;
	FUN_004114b7(94, 1);
	g_unk0x05de1e80 = 0;
	FUN_0086d47c(&g_unk0x00975e44[16]);
	FUN_0086d507(g_unk0x00975e44[16].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00579ca4, 0, 0, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00873d10, 0, 1, 94, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00879743, 0, 2, 94, 2, 2);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00878c2c, 0, 3, 94, 4, 4);
	FUN_004232a3(g_unk0x00975e44[16].unk0x08, 27, 0.0f);
	g_unk0x05de1da4 = -10.0f;
	g_unk0x05de1ca0 = -80.0f;
	g_unk0x05d4d374 = FUN_00429eb0("ad2");
	g_unk0x009ccb08 = &g_unk0x00975e44[16].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
}

// FUNCTION: ISLAND2 0x005790fd
void FUN_005790fd()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x0057910e
void FUN_0057910e()
{
	FUN_004298a0("GENERICBITS");
	FUN_005a18e5();
	FUN_00578c45(1);
	FUN_00578bdb();
}

// FUNCTION: ISLAND2 0x0057913b
void FUN_0057913b()
{
	FUN_0057d5d0();
	FUN_00578c45(0);
}

// FUNCTION: ISLAND2 0x00579156
void FUN_00579156()
{
	FUN_005790fd();
	FUN_0086cef0();
	FUN_0087b736();
	FUN_0087dca6();
}
