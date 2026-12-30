#include <direct.h>

#include "Common/Z41MAP/c_hdrs/AGobs.h"
#include "Common/Z41MAP/c_hdrs/citizen.h"
#include "Common/Z41MAP/c_hdrs/mama.h"
#include "Common/Z41MAP/c_hdrs/Papa.h"
#include "Common/Z41MAP/c_hdrs/Pepper.h"
#include "Common/Z41MAP/c_hdrs/Planet.h"
#include "Common/Z41MAP/c_hdrs/Slug.h"
#include "Common/Z41MAP/c_hdrs/Topping.h"
#include "Common/Z41MAP/c_hdrs/unk0070ed00.h"
#include "DrawHUD.h"
#include "Material2.h"
#include "SD2d.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00414d00.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"
#include "unk00440fe0.h"

struct sUnk00909e98 g_unk0x00909e98 = {4, 4, 2, 7, 10};
int g_unk0x05d50284;
int g_unk0x05d50288;
int g_unk0x05d5028c;
int g_unk0x05d50290;
int g_unk0x05d50294;
int g_unk0x05d50298;
int g_unk0x05d5029c;
struct sUnk00421226* g_unk0x05d502a0;
int g_unk0x05d502a4;
int g_unk0x05d502a8;
int g_unk0x05d502ac;
int g_unk0x05d502b0;
int g_unk0x05d502b4;
int g_unk0x05d502b8;
int g_unk0x05d502bc;
int g_unk0x05d502c0;
int g_unk0x05d502c4;
int g_unk0x05d502c8;
struct sUnk00401b8e* g_unk0x05d502cc[5];
int g_unk0x05d502e0;
class cUnk860c80* g_unk0x05d502e4;
int g_unk0x05d502e8;
int g_unk0x05d502ec;
int g_unk0x05d502f0;
int g_unk0x05d502f4;
int g_unk0x05d502f8;
int g_unk0x05d502fc;
int g_unk0x05d50300;
int g_unk0x05d50304;
int g_unk0x05d50308;
int g_unk0x05d5030c;
int g_unk0x05d50310;
int g_unk0x05d50314;

// FUNCTION: ISLAND2 0x0070ed00
void FUN_0070ed00()
{
	FUN_0041dcc5();
	FUN_00417c0c(29);
	g_unk0x05d50304 = FUN_0042a180(133);
	g_unk0x05d50288 = FUN_0042a180(128);
	g_unk0x05d502c0 = FUN_0042a180(135);
	g_unk0x05d502c8 = FUN_0042a180(465);
	g_unk0x05d5028c = FUN_0042a180(476);
	g_unk0x05d502c4 = FUN_0042a180(131);
	g_unk0x05d5029c = FUN_0042a180(473);
	g_unk0x05d502e8 = FUN_0042a180(132);
	g_unk0x05d502ac = FUN_0042a180(475);
	g_unk0x05d50298 = FUN_0042a180(474);
	g_unk0x05d50284 = FUN_0042a180(134);
	g_unk0x05d50300 = FUN_0042a180(127);
	g_unk0x05d502f4 = FUN_0042a180(129);
	g_unk0x05d502bc = FUN_0042a180(130);
	g_unk0x05d502b8 = FUN_0042a180(468);
	g_unk0x05d502fc = FUN_0042a180(466);
	g_unk0x05d50294 = FUN_0042a180(469);
	g_unk0x05d502f0 = FUN_0042a180(467);
	g_unk0x05d50308 = FUN_0042a180(482);
	g_unk0x05d50310 = FUN_0042a180(483);
	g_unk0x05d50314 = FUN_0042a180(484);
	g_unk0x05d5030c = FUN_0042a180(485);
	g_unk0x05d502b0 = FUN_0042a180(496);
	g_unk0x05d502b4 = FUN_0042a180(497);
	g_unk0x05d50290 = FUN_0042a180(471);
	g_unk0x05d502a4 = FUN_0042a180(472);
	g_unk0x05d502ec = FUN_00429fb0(470);
	g_unk0x05d502f8 = FUN_0042a180(609);
	g_unk0x05d502a8 = FUN_0042a180(601);
}

// FUNCTION: ISLAND2 0x0070ef22
void FUN_0070ef22()
{
	FUN_0041dcc0();
}

// FUNCTION: ISLAND2 0x0070ef33
void FUN_0070ef33()
{
	struct sUnk0071003d data;

	FUN_0070f5b0();
	FUN_0086d47c(&g_unk0x00975e44[4]);
	data.unk0x00 = 1.0f;
	data.unk0x04 = &g_unk0x00909e98;
	FUN_0086d182(&g_unk0x00975e44[4], FUN_0071003d, &data, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[5]);
	data.unk0x00 = 1.1f;
	data.unk0x04 = &g_unk0x00909e98;
	FUN_0086d182(&g_unk0x00975e44[5], FUN_0071003d, &data, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[6]);
	data.unk0x00 = 0.9f;
	data.unk0x04 = &g_unk0x00909e98;
	FUN_0086d182(&g_unk0x00975e44[6], FUN_0071003d, &data, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[7]);
	data.unk0x00 = 1.3f;
	data.unk0x04 = &g_unk0x00909e98;
	FUN_0086d182(&g_unk0x00975e44[7], FUN_0071003d, &data, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[9]);
	data.unk0x00 = 1.3f;
	data.unk0x04 = &g_unk0x00909e98;
	FUN_0086d182(&g_unk0x00975e44[9], FUN_0071003d, &data, 0, 2, 1, 1);
}

// Unused space: 8 bytes, here y and x.
// FUNCTION: ISLAND2 0x0070f0bd
void FUN_0070f0bd(int a)
{
	int y;
	int x;
	struct sUnk0070eae0 params;
	unsigned int count;

	FUN_0086d406(a);
	FUN_00440fe0(0);
	g_unk0x05d502cc[0] = &g_unk0x00975e44[19];
	g_unk0x05d502cc[1] = &g_unk0x00975e44[18];
	g_unk0x05d502cc[2] = &g_unk0x00975e44[17];
	g_unk0x05d502cc[3] = &g_unk0x00975e44[16];
	g_unk0x05d502cc[4] = &g_unk0x00975e44[15];
	params.unk0x00 = g_unk0x05d502cc;
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_007123a0, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[3]);
	FUN_0086d507(g_unk0x00975e44[3].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_0070eae0, &params, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[3].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_0071191f, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[24]);
	FUN_0086d182(&g_unk0x00975e44[24], FUN_0071161a, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[8]);
	FUN_0086d182(&g_unk0x00975e44[8], FUN_00710a9f, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[12]);
	FUN_0086d182(&g_unk0x00975e44[12], FUN_0071030f, 0, 0, 2, 1, 1);
	FUN_0070ef33();
	g_unk0x05d502e4 = FUN_00429eb0("Z41MAP");
	g_unk0x05d3fde0.unk0x42c.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x42c.unk0x04 = FUN_00445fab("_Data\\Overlays\\Z41MAP\\");
	g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x08[1].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x08[2].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x08[3].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x08[1].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x08[2].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x08[3].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 12.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
	for (count = 0; count < 12; count++)
		g_unk0x05d3fde0.unk0x3a8.unk0x10[count].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[0].unk0x00 = 7;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[1].unk0x00 = 7;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[2].unk0x00 = 7;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[3].unk0x00 = 7;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[4].unk0x00 = 6;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[5].unk0x00 = 6;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[6].unk0x00 = 6;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[7].unk0x00 = 6;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[8].unk0x00 = 5;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[9].unk0x00 = 5;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[10].unk0x00 = 5;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[11].unk0x00 = 5;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x00 = 4;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = g_unk0x05d3fde0.unk0x42c.unk0x04;
	g_unk0x05d3fde0.unk0x04.unk0x00 = 8;
	g_unk0x05d3fde0.unk0x04.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x00 = g_unk0x05d3fde0.unk0x42c.unk0x04;
	if (g_unk0x00979ca0)
		g_unk0x008929ac = 3.0f;
}

// FUNCTION: ISLAND2 0x0070f4bd
void FUN_0070f4bd()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x0070f4ce
void FUN_0070f4ce()
{
	FUN_00407f00(1);
	FUN_00429d30(4.0f, 300.0f, 300.0f, 600.0f, -1, 0);
	FUN_00407f00(0);
	g_unk0x05d502e0 = FUN_00424886("data/fonts/main/main");
	g_unk0x05d502a0 = FUN_00421226("_data/messages/OG/English/map.str");
	FUN_0070ed00();
	FUN_007174f7();
	FUN_004298a0("z41map");
	FUN_0070f0bd(1);
}

// FUNCTION: ISLAND2 0x0070f553
void FUN_0070f553()
{
	FUN_007124a0();
	FUN_0070f0bd(0);
}

// FUNCTION: ISLAND2 0x0070f56e
void FUN_0070f56e()
{
	FUN_0070f4bd();
	FUN_0086cef0();
	FUN_0070ef22();
	FUN_004216f7(g_unk0x05d502a0);
	FUN_00424897(g_unk0x05d502e0);
}
