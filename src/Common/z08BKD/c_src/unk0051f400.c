#include "Platform.h"
#include "Common/Z02LGI/c_hdrs/SeaAmin.h"
#include "Common/z08BKD/c_hdrs/AGobs.h"
#include "Common/z08BKD/c_hdrs/AnchBeh.h"
#include "Common/z08BKD/c_hdrs/BKDCmon.h"
#include "Common/z08BKD/c_hdrs/BrkBeh.h"
#include "Common/z08BKD/c_hdrs/CamBeh.h"
#include "Common/z08BKD/c_hdrs/CannBeh.h"
#include "Common/z08BKD/c_hdrs/CBallBeh.h"
#include "Common/z08BKD/c_hdrs/ClamBeh.h"
#include "Common/z08BKD/c_hdrs/DolpBeh.h"
#include "Common/z08BKD/c_hdrs/FishBeh.h"
#include "Common/z08BKD/c_hdrs/GameLoop.h"
#include "Common/z08BKD/c_hdrs/OctoBeh.h"
#include "Common/z08BKD/c_hdrs/PageBeh.h"
#include "Common/z08BKD/c_hdrs/PiroBeh.h"
#include "Common/z08BKD/c_hdrs/SwimBeh.h"
#include "Common/z08BKD/c_hdrs/unk0051ea90.h"
#include "Common/z08BKD/c_hdrs/unk0051f400.h"
#include "Common/z08BKD/c_hdrs/unk00533070.h"
#include "DrawHUD.h"
#include "Load.h"
#include "SDText.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "unk0041aa00.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"

struct sUnk00520540 g_unk0x05d4a4f8;
struct sUnk00520540 g_unk0x05d4a5a8;
int g_unk0x05d4a654;
struct sUnk00520540 g_unk0x05d4a658;
struct sUnk00520540 g_unk0x05d4a708;

// FUNCTION: ISLAND2 0x0051f400
void FUN_0051f400(int a)
{
	struct sUnk00521cd4 swimData;
	struct sUnk00521cd4 dolphinData;
	struct sUnk00522562 path;

	FUN_00429d30(4.0f, 200.0f, 200.0f, 120.0f, 0, 1);
	if (a) {
		FUN_00884370(1, "_Data/z08BKD/Waypoints/W_OTH");
		FUN_005212aa();
		FUN_005202fc();
		FUN_004298a0("z08BKD");
	}
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[5]);
	swimData.unk0x24 = DEGREES(270);
	swimData.unk0x28 = -2.0f;
	swimData.unk0x2c = 24.0f;
	swimData.unk0x30 = -2.0f;
	FUN_0086d182(&g_unk0x00975e44[5], FUN_00528399, &swimData, 0, 2, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[5], FUN_00526677, 0, 1, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[51]);
	FUN_0086d182(&g_unk0x00975e44[51], FUN_00526188, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[89]);
	FUN_0086d182(&g_unk0x00975e44[89], FUN_00526188, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[90]);
	FUN_0086d182(&g_unk0x00975e44[90], FUN_00526188, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[91]);
	FUN_0086d182(&g_unk0x00975e44[91], FUN_00526188, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[92]);
	FUN_0086d182(&g_unk0x00975e44[92], FUN_00526188, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[82]);
	FUN_0086d182(&g_unk0x00975e44[82], FUN_00525a75, 0, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[82], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[3]);
	dolphinData.unk0x24 = 872.66f;
	dolphinData.unk0x28 = 0.0f;
	dolphinData.unk0x2c = 10.0f;
	dolphinData.unk0x30 = -2.0f;
	FUN_0086d182(&g_unk0x00975e44[3], FUN_0052576e, &dolphinData, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[54]);
	FUN_0086d182(&g_unk0x00975e44[54], FUN_00524990, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[25]);
	FUN_0086d182(&g_unk0x00975e44[25], FUN_00524580, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[52]);
	FUN_0086d182(&g_unk0x00975e44[52], FUN_0052402a, 0, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[21], 4, &g_unk0x05d4a4f8);
	FUN_0086d47c(&g_unk0x00975e44[21]);
	FUN_0086d182(&g_unk0x00975e44[21], FUN_00523854, 0, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[22], 4, &g_unk0x05d4a4f8);
	FUN_0086d47c(&g_unk0x00975e44[22]);
	FUN_0086d182(&g_unk0x00975e44[22], FUN_00523854, 0, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[24], 4, &g_unk0x05d4a4f8);
	FUN_0086d47c(&g_unk0x00975e44[24]);
	FUN_0086d182(&g_unk0x00975e44[24], FUN_00523854, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[43]);
	FUN_0086d507(g_unk0x00975e44[43].unk0x5c, 134);
	FUN_0086d182(&g_unk0x00975e44[43], FUN_00457172, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[57]);
	FUN_0086d182(&g_unk0x00975e44[57], FUN_00523253, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[67]);
	FUN_0086d182(&g_unk0x00975e44[67], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[56]);
	FUN_0086d182(&g_unk0x00975e44[56], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[59]);
	FUN_0086d182(&g_unk0x00975e44[59], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[60]);
	FUN_0086d182(&g_unk0x00975e44[60], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[61]);
	FUN_0086d182(&g_unk0x00975e44[61], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[62]);
	FUN_0086d182(&g_unk0x00975e44[62], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[63]);
	FUN_0086d182(&g_unk0x00975e44[63], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[64]);
	FUN_0086d182(&g_unk0x00975e44[64], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[65]);
	FUN_0086d182(&g_unk0x00975e44[65], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[66]);
	FUN_0086d182(&g_unk0x00975e44[66], FUN_00522ce7, 0, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[2], 1, &g_unk0x05d4a708);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	path.unk0x00 = 4;
	path.unk0x04 = 1;
	path.unk0x08 = 0.0f;
	path.unk0x0c.unk0x24 = 289.7231f;
	path.unk0x0c.unk0x28 = 0.0f;
	path.unk0x0c.unk0x2c = 10.0f;
	path.unk0x0c.unk0x30 = -2.0f;
	FUN_0086d182(&g_unk0x00975e44[2], FUN_00522562, &path, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[16], 3, &g_unk0x05d4a708);
	FUN_0086d47c(&g_unk0x00975e44[16]);
	path.unk0x00 = 0;
	path.unk0x04 = 0;
	path.unk0x08 = 0.0f;
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00522562, &path, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[42], 3, &g_unk0x05d4a708);
	FUN_0086d47c(&g_unk0x00975e44[42]);
	path.unk0x00 = 0;
	path.unk0x04 = 0;
	path.unk0x08 = 0.5f;
	FUN_0086d182(&g_unk0x00975e44[42], FUN_00522562, &path, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[4], 2, &g_unk0x05d4a658);
	FUN_0086d47c(&g_unk0x00975e44[4]);
	path.unk0x00 = 2;
	path.unk0x04 = 0;
	path.unk0x08 = 0.0f;
	path.unk0x0c.unk0x24 = 289.7231f;
	path.unk0x0c.unk0x28 = 0.0f;
	path.unk0x0c.unk0x2c = 10.0f;
	path.unk0x0c.unk0x30 = -2.0f;
	FUN_0086d182(&g_unk0x00975e44[4], FUN_00522562, &path, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[7], 2, &g_unk0x05d4a658);
	FUN_0086d47c(&g_unk0x00975e44[7]);
	path.unk0x00 = 2;
	path.unk0x04 = 0;
	path.unk0x08 = 0.33f;
	FUN_0086d182(&g_unk0x00975e44[7], FUN_00522562, &path, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[8], 2, &g_unk0x05d4a658);
	FUN_0086d47c(&g_unk0x00975e44[8]);
	path.unk0x00 = 2;
	path.unk0x04 = 0;
	path.unk0x08 = 0.9f;
	FUN_0086d182(&g_unk0x00975e44[8], FUN_00522562, &path, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[9], 2, &g_unk0x05d4a658);
	FUN_0086d47c(&g_unk0x00975e44[9]);
	path.unk0x00 = 3;
	path.unk0x04 = 0;
	path.unk0x08 = 0.0f;
	FUN_0086d182(&g_unk0x00975e44[9], FUN_00522562, &path, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[10], 2, &g_unk0x05d4a658);
	FUN_0086d47c(&g_unk0x00975e44[10]);
	path.unk0x00 = 3;
	path.unk0x04 = 0;
	path.unk0x08 = 0.33f;
	FUN_0086d182(&g_unk0x00975e44[10], FUN_00522562, &path, 0, 2, 1, 1);
	FUN_00520540(&g_unk0x00975e44[11], 2, &g_unk0x05d4a658);
	FUN_0086d47c(&g_unk0x00975e44[11]);
	path.unk0x00 = 3;
	path.unk0x04 = 0;
	path.unk0x08 = 0.66f;
	FUN_0086d182(&g_unk0x00975e44[11], FUN_00522562, &path, 0, 2, 1, 1);
	g_unk0x00975e44[12].unk0x60 &= ~2;
	g_unk0x00975e44[13].unk0x60 &= ~2;
	g_unk0x00975e44[14].unk0x60 &= ~2;
	g_unk0x00975e44[15].unk0x60 &= ~2;
	if (PlatformIsHarder()) {
		// Four more stingrays, in the gaps between the others.
		static const float places[] = {0.16f, 0.6f, 0.16f, 0.5f};
		int i;

		for (i = 0; i < 4; i++) {
			g_unk0x00975e44[12 + i].unk0x60 |= 2;
			FUN_00520540(&g_unk0x00975e44[12 + i], 2, &g_unk0x05d4a658);
			FUN_0086d47c(&g_unk0x00975e44[12 + i]);
			path.unk0x00 = i < 2 ? 2 : 3;
			path.unk0x04 = 0;
			path.unk0x08 = places[i];
			FUN_0086d182(&g_unk0x00975e44[12 + i], FUN_00522562, &path, 0, 2, 1, 1);
		}
	}
	FUN_0051ea90();
}

// FUNCTION: ISLAND2 0x0051ff7f
void FUN_0051ff7f()
{
	FUN_0086d724();
	FUN_008849b1();
	FUN_00521366();
}

// FUNCTION: ISLAND2 0x0051ff9a
void FUN_0051ff9a()
{
	g_unk0x05d4a654 = FUN_00445fab("_data\\overlays\\Z08BKD\\");
	g_unk0x05d3fde0.unk0x42c.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x42c.unk0x04 = g_unk0x05d4a654;
	g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = 4;
	g_unk0x05d3fde0.unk0x42c.unk0x08[1].unk0x00 = 4;
	g_unk0x05d3fde0.unk0x42c.unk0x08[2].unk0x00 = 4;
	g_unk0x05d3fde0.unk0x42c.unk0x08[3].unk0x00 = 4;
	g_unk0x05d3fde0.unk0x42c.unk0x08[4].unk0x00 = 4;
	g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x04 = 0x77333333;
	g_unk0x05d3fde0.unk0x42c.unk0x08[1].unk0x04 = 0x77333333;
	g_unk0x05d3fde0.unk0x42c.unk0x08[2].unk0x04 = 0x77333333;
	g_unk0x05d3fde0.unk0x42c.unk0x08[3].unk0x04 = 0x77333333;
	g_unk0x05d3fde0.unk0x42c.unk0x08[4].unk0x04 = 0x77333333;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = g_unk0x05d4a654;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 100.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = 100.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[0].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[1].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[2].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[3].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[4].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[5].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[6].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[7].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[8].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[9].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[10].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[11].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[0].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[1].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[2].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[3].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[4].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[5].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[6].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[7].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[8].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[9].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[10].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[11].unk0x04 = 0xff77ffff;
	g_unk0x05d3fde0.unk0x00 = g_unk0x05d4a654;
	g_unk0x05d3fde0.unk0x04.unk0x00 = 5;
	g_unk0x05d3fde0.unk0x04.unk0x04 = 0x77333333;
}

// FUNCTION: ISLAND2 0x00520188
void FUN_00520188()
{
}

// FUNCTION: ISLAND2 0x0052018d
void FUN_0052018d()
{
	FUN_00445342();
	FUN_0051ff9a();
	FUN_00533070();
	FUN_0086c0ce();
	g_unk0x05d4a4c4 = FUN_00421226("_data/messages/CI/English/bkd.str");
	FUN_00440fe0(0);
	g_unk0x05d4a4f0 = FUN_00429eb0("Z08BKD1");
	FUN_00530045();
	FUN_0051f400(1);
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[5]);
	FUN_0042a9e0(g_unk0x009ccafc);
}

// FUNCTION: ISLAND2 0x00520216
void FUN_00520216()
{
	FUN_0041aa0d(0);
	FUN_0051ff7f();
	FUN_0086cef0();
	FUN_00429f20();
	FUN_0042a1b0(g_unk0x05d4c810);
	FUN_0042a1b0(g_unk0x05d4c854);
	FUN_0042a1b0(g_unk0x05d4c808);
	FUN_0042a1b0(g_unk0x05d4c824);
	FUN_0041dccf(0);
	FUN_004216f7(g_unk0x05d4a4c4);
	FUN_0086c163();
	FUN_00520188();
	FUN_00446081();
	FUN_00533232();
}

// FUNCTION: ISLAND2 0x005202a2
void FUN_005202a2()
{
	int i;

	g_unk0x05d3fde0.unk0x04.unk0x04 = 0x77333333;
	for (i = 0; i < 5; i++)
		g_unk0x05d3fde0.unk0x42c.unk0x08[i].unk0x04 = 0x77333333;
	FUN_005288e0();
	FUN_0051f400(0);
}

// FUNCTION: ISLAND2 0x005202fc
void FUN_005202fc()
{
	g_unk0x05d4a5a8.unk0xa8 = 0;
	g_unk0x05d4a5a8.unk0x00.unk0x18 = 1.0f;
	g_unk0x05d4a5a8.unk0x00.unk0x00.x = 0.0f;
	g_unk0x05d4a5a8.unk0x00.unk0x00.y = 0.0f;
	g_unk0x05d4a5a8.unk0x00.unk0x00.z = 0.0f;
	g_unk0x05d4a708.unk0xa8 = 3;
	g_unk0x05d4a708.unk0x00.unk0x18 = 2.8f;
	g_unk0x05d4a708.unk0x00.unk0x00.x = 0.0f;
	g_unk0x05d4a708.unk0x00.unk0x00.y = 0.0f;
	g_unk0x05d4a708.unk0x00.unk0x00.z = 0.0f;
	g_unk0x05d4a708.unk0x1c[0].unk0x18 = 1.0f;
	g_unk0x05d4a708.unk0x1c[0].unk0x00.x = 0.0f;
	g_unk0x05d4a708.unk0x1c[0].unk0x00.y = 0.2f;
	g_unk0x05d4a708.unk0x1c[0].unk0x00.z = 2.0f;
	g_unk0x05d4a708.unk0x1c[1].unk0x18 = 1.0f;
	g_unk0x05d4a708.unk0x1c[1].unk0x00.x = 0.0f;
	g_unk0x05d4a708.unk0x1c[1].unk0x00.y = 0.2f;
	g_unk0x05d4a708.unk0x1c[1].unk0x00.z = 0.0f;
	g_unk0x05d4a708.unk0x1c[2].unk0x18 = 1.0f;
	g_unk0x05d4a708.unk0x1c[2].unk0x00.x = 0.0f;
	g_unk0x05d4a708.unk0x1c[2].unk0x00.y = 0.2f;
	g_unk0x05d4a708.unk0x1c[2].unk0x00.z = -2.0f;
	g_unk0x05d4a658.unk0x00.unk0x18 = 2.7f;
	g_unk0x05d4a658.unk0x00.unk0x00.x = 0.0f;
	g_unk0x05d4a658.unk0x00.unk0x00.y = 0.0f;
	g_unk0x05d4a658.unk0x00.unk0x00.z = 0.0f;
	g_unk0x05d4a658.unk0xa8 = 5;
	g_unk0x05d4a658.unk0x1c[0].unk0x18 = 1.0f;
	g_unk0x05d4a658.unk0x1c[0].unk0x00.x = 0.0f;
	g_unk0x05d4a658.unk0x1c[0].unk0x00.y = 0.0f;
	g_unk0x05d4a658.unk0x1c[0].unk0x00.z = 2.0f;
	g_unk0x05d4a658.unk0x1c[1].unk0x18 = 1.0f;
	g_unk0x05d4a658.unk0x1c[1].unk0x00.x = 0.0f;
	g_unk0x05d4a658.unk0x1c[1].unk0x00.y = 0.0f;
	g_unk0x05d4a658.unk0x1c[1].unk0x00.z = 0.0f;
	g_unk0x05d4a658.unk0x1c[2].unk0x18 = 1.0f;
	g_unk0x05d4a658.unk0x1c[2].unk0x00.x = 0.0f;
	g_unk0x05d4a658.unk0x1c[2].unk0x00.y = 0.0f;
	g_unk0x05d4a658.unk0x1c[2].unk0x00.z = -2.0f;
	g_unk0x05d4a658.unk0x1c[3].unk0x18 = 1.0f;
	g_unk0x05d4a658.unk0x1c[3].unk0x00.x = -2.0f;
	g_unk0x05d4a658.unk0x1c[3].unk0x00.y = 0.0f;
	g_unk0x05d4a658.unk0x1c[3].unk0x00.z = 0.3f;
	g_unk0x05d4a658.unk0x1c[4].unk0x18 = 1.0f;
	g_unk0x05d4a658.unk0x1c[4].unk0x00.x = 2.0f;
	g_unk0x05d4a658.unk0x1c[4].unk0x00.y = 0.0f;
	g_unk0x05d4a658.unk0x1c[4].unk0x00.z = 0.3f;
	g_unk0x05d4a4f8.unk0x00.unk0x18 = 2.5f;
	g_unk0x05d4a4f8.unk0x00.unk0x00.x = 0.0f;
	g_unk0x05d4a4f8.unk0x00.unk0x00.y = 3.0f;
	g_unk0x05d4a4f8.unk0x00.unk0x00.z = 0.5f;
	g_unk0x05d4a4f8.unk0xa8 = 1;
	g_unk0x05d4a4f8.unk0x1c[0].unk0x18 = 2.5f;
	g_unk0x05d4a4f8.unk0x1c[0].unk0x00.x = 0.0f;
	g_unk0x05d4a4f8.unk0x1c[0].unk0x00.y = 3.0f;
	g_unk0x05d4a4f8.unk0x1c[0].unk0x00.z = 0.5f;
}
