#include "Common/Z17WAS/c_hdrs/AGobs.h"
#include "Common/Z17WAS/c_hdrs/pepwas.h"
#include "Common/Z17WAS/c_hdrs/unk007c4fb0.h"
#include "Common/Z17WAS/c_hdrs/zonewas.h"
#include "DrawHUD.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk0040a640.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"

int g_unk0x05d50b94;
struct sUnk00421226* g_unk0x05d50b98;
int g_unk0x05d50b9c;
int g_unk0x05d50ba0;
int g_unk0x05d50ba4;
int g_unk0x05d50ba8;
int g_unk0x05d50bac;
int g_unk0x05d50bb0;
int g_unk0x05d50bb4;
int g_unk0x05d50bb8;
int g_unk0x05d50bbc;
int g_unk0x05d50bc0;
int g_unk0x05d50bc4;
int g_unk0x05d50bc8;
int g_unk0x05d50bcc;
int g_unk0x05d50bd0;
class cUnk860c80* g_unk0x05d50bd4;
int g_unk0x05d50bd8;
int g_unk0x05d50bdc;
int g_unk0x05d50be0;
int g_unk0x05d50be4;
int g_unk0x05d50be8[3];
int g_unk0x05d50bf4[5];
int g_unk0x05d50c08;
int g_unk0x05d50c0c;
int g_unk0x05d50c10;
int g_unk0x05d50c14;
int g_unk0x05d50c18;

// FUNCTION: ISLAND2 0x007c4fb0
void FUN_007c4fb0()
{
	FUN_0041dcc5();
	FUN_00417c0c(30);
	g_unk0x05d50c08 = FUN_0042a180(356);
	g_unk0x05d50c10 = FUN_0042a180(357);
	g_unk0x05d50c0c = FUN_0042a180(358);
	g_unk0x05d50c14 = FUN_0042a180(359);
	g_unk0x05d50bf4[0] = FUN_00429fb0(360);
	g_unk0x05d50bf4[1] = FUN_00429fb0(361);
	g_unk0x05d50bf4[2] = FUN_00429fb0(362);
	g_unk0x05d50bf4[3] = FUN_00429fb0(363);
	g_unk0x05d50bf4[4] = FUN_00429fb0(364);
	g_unk0x05d50be8[0] = FUN_00429fb0(365);
	g_unk0x05d50be8[1] = FUN_00429fb0(366);
	g_unk0x05d50be8[2] = FUN_00429fb0(367);
	g_unk0x05d50bc8 = FUN_0042a180(368);
	g_unk0x05d50bc0 = FUN_0042a180(369);
	g_unk0x05d50bb8 = FUN_0042a180(370);
	g_unk0x05d50bcc = FUN_0042a180(371);
	g_unk0x05d50be0 = FUN_0042a180(372);
	g_unk0x05d50bdc = FUN_0042a180(373);
	g_unk0x05d50bb4 = FUN_0042a180(374);
	g_unk0x05d50bd0 = FUN_0042a180(375);
	g_unk0x05d50bd8 = FUN_0042a180(376);
	g_unk0x05d50ba8 = FUN_0042a180(451);
	g_unk0x05d50ba4 = FUN_0042a180(452);
	g_unk0x05d50ba0 = FUN_0042a180(453);
	g_unk0x05d50b9c = FUN_0042a180(454);
	g_unk0x05d50bac = FUN_0042a180(455);
	g_unk0x05d50c18 = FUN_00429fb0(456);
	g_unk0x05d50bc4 = FUN_00429fb0(457);
	g_unk0x05d50bbc = FUN_0042a180(463);
	g_unk0x05d50be4 = FUN_0042a180(464);
	g_unk0x05d50bb0 = FUN_0042a180(883);
}

// FUNCTION: ISLAND2 0x007c51f9
void FUN_007c51f9()
{
	FUN_0041dcc0();
	FUN_00417c0c(-1);
}

// FUNCTION: ISLAND2 0x007c5214
void FUN_007c5214()
{
	g_unk0x05d3fde0.unk0x00 = FUN_00445fab("_data\\Overlays\\z17WAS\\");
	g_unk0x05d3fde0.unk0x04.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x04.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x28.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x28.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x4c.unk0x18 = 0;
	g_unk0x05d3fde0.unk0x4c.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x68.unk0xcc = 0;
	g_unk0x05d3fde0.unk0x68.unk0x00 = 0;
	g_unk0x05d50b98 = FUN_00421226("_data/messages/AI/English/was.str");
}

// FUNCTION: ISLAND2 0x007c5294
void FUN_007c5294()
{
	FUN_004216f7(g_unk0x05d50b98);
}

// Unused space: 4 bytes, here loop.
// FUNCTION: ISLAND2 0x007c52ae
void FUN_007c52ae(int a)
{
	int loop;

	FUN_004298a0("z17was");
	g_unk0x00975e44[51].unk0x60 &= ~2;
	g_unk0x00975e44[5].unk0x0c.y = 2.1f;
	g_unk0x00975e44[6].unk0x0c.y = 0.05f;
	FUN_00429d30(1.0f, 400.0f, 400.0f, 100.0f, 65535, 0);
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d47c(&g_unk0x00975e44[22]);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_007c7584, 0, 0, 2, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[22], FUN_007c6997, 0, 0, 2, 1, 1);
	g_unk0x009ccb08 = &g_unk0x00975e44[0].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 5);
	FUN_0042b2c0(&g_unk0x00975e44[0], 1);
	g_unk0x009ccb08 = &g_unk0x00975e44[0].unk0x0c;
	g_unk0x009ccb18.unk0x00.z += 7.0f;
	g_unk0x009ccb18.unk0x00.y += 0.0f;
	FUN_0040a700(0.4f);
}

// FUNCTION: ISLAND2 0x007c5416
void FUN_007c5416()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x007c5427
void FUN_007c5427()
{
	FUN_0040a700(0.3f);
	FUN_00440fe0(0);
	g_unk0x05d50bd4 = FUN_00429eb0("z17was2");
	FUN_007c4fb0();
	FUN_007cb721();
	FUN_007c52ae(1);
	g_unk0x05d50b94 = g_unk0x05d3fdd8;
	FUN_00420a5b();
	FUN_007c5214();
}

// FUNCTION: ISLAND2 0x007c5484
void FUN_007c5484()
{
	FUN_007c76a0();
	FUN_007c52ae(0);
}

// FUNCTION: ISLAND2 0x007c549f
void FUN_007c549f()
{
	FUN_007c5416();
	FUN_0086cef0();
	FUN_007c5294();
	FUN_007c51f9();
	FUN_00429f20();
	g_unk0x009ccb10 = 0;
	g_unk0x05d50b94 = 0;
}
