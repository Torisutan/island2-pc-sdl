#include "Collision.h"
#include "Common/Z02LGI/c_hdrs/SeaAmin.h"
#include "Common/Z10RGB/c_hdrs/AGobs.h"
#include "Common/Z10RGB/c_hdrs/cannon.h"
#include "Common/Z10RGB/c_hdrs/cedric.h"
#include "Common/Z10RGB/c_hdrs/Init.h"
#include "Common/Z10RGB/c_hdrs/PeppHit.h"
#include "Common/Z10RGB/c_hdrs/PepSwitc.h"
#include "Common/Z10RGB/c_hdrs/rgbgame.h"
#include "Common/Z10RGB/c_hdrs/unk005354d0.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "GSMS_TXT.h"
#include "Manager.h"
#include "Material2.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "seabed.h"
#include "SGGen.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "unk0040a640.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00420990.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z10RGB\\c_src\\Init.c"

class cUnk860c80* g_unk0x05d4c9e4;
struct sUnk00421226* g_unk0x05d4c9f0;

// FUNCTION: ISLAND2 0x00535940
void FUN_00535940()
{
	FUN_004298a0("z10rgb");
}

// FUNCTION: ISLAND2 0x00535959
void FUN_00535959()
{
}

// FUNCTION: ISLAND2 0x0053595e
void FUN_0053595e()
{
	FUN_00440fe0(0);
}

// FUNCTION: ISLAND2 0x00535974
void FUN_00535974(int a)
{
	struct sUnk0055970f info;

	FUN_0086d406(a);
	g_unk0x05de1e7c = 23;
	g_unk0x05de1ca0 = 0.0f;
	FUN_00535c29(&info);
	FUN_00535d7f(&info);
	FUN_00535e34(&info);
	FUN_00535eb0(&info);
	if (a)
		FUN_005371e0();
	g_unk0x05de1da4 = -10.0f;
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[4].unk0x04, 0), 20, 1, 1);
	FUN_00429580(&g_unk0x00975e44[4]);
	FUN_004232a3(g_unk0x00975e44[146].unk0x08, 27, 0.0f);
	g_unk0x009749b8 = 27;
	FUN_0041b4e0(&g_unk0x009ccb18, &g_unk0x00975e44[146].unk0x0c, 0);
	g_unk0x009ccb18.unk0x00.y += 8.0f;
}

// FUNCTION: ISLAND2 0x00535a8a
void FUN_00535a8a()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x00535a9b
void FUN_00535a9b()
{
	FUN_00535940();
	FUN_0054a03c();
	FUN_005362be("_data\\Overlays\\Z10RGB\\");
	FUN_00535974(1);
	FUN_0053595e();
	FUN_00535959();
	FUN_0042b740("_data\\z10rgb\\backdrop\\");
	FUN_00429d30(4.0f, 100.0f, 600.0f, 300.0f, 0xff9966, 1);
	g_unk0x008929ac = 4.0f;
	g_unk0x05d4c8fc = g_unk0x05d3fdd8;
	g_unk0x05d4c9f0 = FUN_00421226("_data/messages/CI/English/rgb.str");
	g_unk0x05d4c9e4 = FUN_00429eb0("z10rgb");
	FUN_00429780(&g_unk0x00975e44[135]);
	FUN_00429780(&g_unk0x00975e44[136]);
	FUN_00429780(&g_unk0x00975e44[137]);
	FUN_00429780(&g_unk0x00975e44[138]);
	g_unk0x00975e44[92].unk0x60 &= ~2;
	g_unk0x00975e44[145].unk0x60 = 32;
}

// FUNCTION: ISLAND2 0x00535bb7
void FUN_00535bb7()
{
	FUN_00538390();
	FUN_00535974(0);
	g_unk0x00975e44[92].unk0x60 &= ~2;
	FUN_0040a700(1.0f);
}

// FUNCTION: ISLAND2 0x00535bfb
void FUN_00535bfb()
{
	FUN_00535a8a();
	FUN_0086cef0();
	FUN_004216f7(g_unk0x05d4c9f0);
	g_unk0x05d4c9f0 = 0;
}

// FUNCTION: ISLAND2 0x00535c29
void FUN_00535c29(struct sUnk0055970f* a)
{
	FUN_0086d47c(&g_unk0x00975e44[4]);
	FUN_0086d507(g_unk0x00975e44[4].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[4], FUN_0053693d, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 134);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_00457172, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 14);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_0086e444, 0, 0, 94, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[126]);
	FUN_0086d507(g_unk0x00975e44[126].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[126], FUN_0086dfb5, a, 0, 2, 1, 1);
	FUN_004114b7(251, 1);
}

// FUNCTION: ISLAND2 0x00535d7f
void FUN_00535d7f(struct sUnk0055970f* a)
{
	FUN_0086d47c(&g_unk0x00975e44[146]);
	FUN_0086d507(g_unk0x00975e44[146].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[146], FUN_005340a4, 0, 0, 2, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[146], FUN_00873d10, 0, 1, 251, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[146], FUN_005579dd, 0, 2, 251, 2, 2);
	g_unk0x009ccb08 = &g_unk0x00975e44[146].unk0x0c;
}

// FUNCTION: ISLAND2 0x00535e34
void FUN_00535e34(struct sUnk0055970f* a)
{
	FUN_0086d47c(&g_unk0x00975e44[22]);
	FUN_0086d507(g_unk0x00975e44[22].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[22], FUN_005589f3, 0, 0, 252, 1, 1);
	FUN_004114b7(252, 1);
	g_unk0x009ccb08 = &g_unk0x00975e44[146].unk0x0c;
}

// FUNCTION: ISLAND2 0x00535eb0
void FUN_00535eb0(struct sUnk0055970f* a)
{
	struct sUnk0041abfe* behaviour;
	int flag;
	struct sUnk0055970f data;

	FUN_0086d47c(&g_unk0x00975e44[104]);
	FUN_0086d507(g_unk0x00975e44[104].unk0x5c, 38);
	FUN_0086d47c(&g_unk0x00975e44[105]);
	FUN_0086d507(g_unk0x00975e44[105].unk0x5c, 38);
	FUN_0086d47c(&g_unk0x00975e44[106]);
	FUN_0086d507(g_unk0x00975e44[106].unk0x5c, 38);
	FUN_0086d47c(&g_unk0x00975e44[107]);
	FUN_0086d507(g_unk0x00975e44[107].unk0x5c, 38);
	FUN_0086d47c(&g_unk0x00975e44[108]);
	FUN_0086d507(g_unk0x00975e44[108].unk0x5c, 38);
	FUN_0086d47c(&g_unk0x00975e44[109]);
	FUN_0086d507(g_unk0x00975e44[109].unk0x5c, 38);
	FUN_0086d47c(&g_unk0x00975e44[110]);
	FUN_0086d507(g_unk0x00975e44[110].unk0x5c, 38);
	FUN_0086d47c(&g_unk0x00975e44[111]);
	FUN_0086d507(g_unk0x00975e44[111].unk0x5c, 38);
	FUN_0086d47c(&g_unk0x00975e44[112]);
	FUN_0086d507(g_unk0x00975e44[112].unk0x5c, 38);
	flag = 0;
	data.unk0x08.x = 0.0f;
	data.unk0x08.y = 2.0f;
	data.unk0x08.z = 0.0f;
	data.unk0x04 = 0;
	data.unk0x00 = (int) FUN_004209ae(90.0f);
	behaviour = FUN_0086d182(&g_unk0x00975e44[104], FUN_0055970f, &data, 0, 250, 1, 1);
	data.unk0x00 = (int) FUN_004209ae(90.0f);
	behaviour = FUN_0086d182(&g_unk0x00975e44[105], FUN_0055970f, &data, 0, 250, 1, 1);
	data.unk0x00 = (int) FUN_004209ae(90.0f);
	behaviour = FUN_0086d182(&g_unk0x00975e44[106], FUN_0055970f, &data, 0, 250, 1, 1);
	data.unk0x00 = (int) FUN_004209ae(90.0f);
	behaviour = FUN_0086d182(&g_unk0x00975e44[107], FUN_0055970f, &data, 0, 250, 1, 1);
	data.unk0x00 = (int) FUN_004209ae(90.0f);
	behaviour = FUN_0086d182(&g_unk0x00975e44[108], FUN_0055970f, &data, 0, 250, 1, 1);
	data.unk0x00 = (int) FUN_004209ae(90.0f);
	behaviour = FUN_0086d182(&g_unk0x00975e44[109], FUN_0055970f, &data, 0, 250, 1, 1);
	data.unk0x00 = (int) FUN_004209ae(90.0f);
	behaviour = FUN_0086d182(&g_unk0x00975e44[110], FUN_0055970f, &data, 0, 250, 1, 1);
	data.unk0x00 = (int) FUN_004209ae(90.0f);
	behaviour = FUN_0086d182(&g_unk0x00975e44[111], FUN_0055970f, &data, 0, 250, 1, 1);
	data.unk0x00 = (int) FUN_004209ae(90.0f);
	behaviour = FUN_0086d182(&g_unk0x00975e44[112], FUN_0055970f, &data, 0, 250, 1, 1);
}

// FUNCTION: ISLAND2 0x005362be
void FUN_005362be(const char* a)
{
	int endTex;
	int* texList;
	int i;
	int first;

	first = FUN_0042b6c0();
	endTex = 0;
	texList = 0;
	FUN_0042b4d0(a, "Text.opt");
	endTex = FUN_0042b6c0();
	texList = (int*) FUN_0041c028((endTex - first) * 4 + 4, 1, FILE_NAME, 358);
	for (i = 0; i < endTex - first; i++)
		texList[i] = i - (endTex - first);
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = FUN_0042b490(endTex - first, texList);
	g_unk0x05d3fde0.unk0x30.unk0x00 = 0;
	for (i = 0; i < 12; i++)
		g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[0].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[1].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[2].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[3].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[4].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[5].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[6].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[7].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[8].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[9].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[10].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[11].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 0;
	FUN_0041c050(texList);
}
