#include "Common/Z20DSP/c_hdrs/AGobs.h"
#include "Common/Z20DSP/c_hdrs/Bertha.h"
#include "Common/Z20DSP/c_hdrs/GameLoop.h"
#include "Common/Z20DSP/c_hdrs/Init.h"
#include "Common/Z20DSP/c_hdrs/turbo.h"
#include "Common/Z20DSP/c_hdrs/unk0066e6a0.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGGen.h"
#include "seabed.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"
#include "unk00882470.h"
#include "unk008825b0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z20DSP\\c_src\\Init.c"

struct sUnk008f9a58 g_unk0x008f9a58[6] = {{4, 42}, {5, 43}, {6, 45}, {7, 44}, {8, 46}, {-1, -1}};
struct sUnk0066feae g_unk0x05d4ddd8;
struct sUnk00670774 g_unk0x05d4dde0;
int g_unk0x05d4ddf4;
int g_unk0x05d4ddf8;
int g_unk0x05d4ddfc;
int g_unk0x05d4de00;
int g_unk0x05d4de04;
int g_unk0x05d4de08;
int g_unk0x05d4de0c;
struct sUnk006714c4 g_unk0x05d4de14;
struct sUnk00676435 g_unk0x05d4de18;
struct sUnk006717f6 g_unk0x05d4de20;
struct sUnk00671d19 g_unk0x05d4de38;
struct sUnk00670f21 g_unk0x05d4de40;
class cUnk860c80* g_unk0x05d4de48;
int g_unk0x05d4de4c;
struct sUnk006a3210* g_unk0x05d4de50;

// Gives the actors their behaviours, the first time (1) or again (0).
// Unused space: one word that is not used, behind j.
// FUNCTION: ISLAND2 0x0066e8d0
void FUN_0066e8d0(int a)
{
	int count;
	int flag = 0;
	struct sUnk00401b8e* pActor;
	int i;
	int j = 0;
	int len;

	FUN_0067075b();
	g_unk0x05d4dd18.x = 0.0f;
	g_unk0x05d4dd18.y = 0.0f;
	g_unk0x05d4dd18.z = 0.0f;
	FUN_004114b7(255, 0);
	FUN_004114b7(259, 0);
	FUN_004114b7(260, 0);
	FUN_004114b7(261, 0);
	FUN_004114b7(257, 0);
	FUN_004114b7(258, 0);
	if (a)
		FUN_004114b7(262, 0);
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[38]);
	FUN_0086d507(g_unk0x00975e44[38].unk0x5c, 11);
	g_unk0x05d4de18.unk0x00 = g_unk0x05d4de50;
	g_unk0x05d4de18.unk0x04 = g_unk0x00975e5c[9];
	FUN_0086d182(&g_unk0x00975e44[38], FUN_00676435, &g_unk0x05d4de18, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d507(g_unk0x00975e44[0].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_0086dfb5, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[58]);
	FUN_0086d507(g_unk0x00975e44[58].unk0x5c, 11);
	g_unk0x05d4de38.unk0x00 = 24.0f;
	g_unk0x05d4de38.unk0x04 = DEGREES(1);
	FUN_0086d182(&g_unk0x00975e44[58], FUN_00671d19, &g_unk0x05d4de38, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[29]);
	FUN_0086d507(g_unk0x00975e44[29].unk0x5c, 11);
	g_unk0x05d4de20.unk0x04.x = -20.0f;
	g_unk0x05d4de20.unk0x04.y = 0.0f;
	g_unk0x05d4de20.unk0x04.z = 12.0f;
	g_unk0x05d4de20.unk0x10 = DEGREES(6);
	g_unk0x05d4de20.unk0x00 = 0;
	FUN_0086d182(&g_unk0x00975e44[29], FUN_006717f6, &g_unk0x05d4de20, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[27]);
	FUN_0086d507(g_unk0x00975e44[27].unk0x5c, 11);
	g_unk0x05d4de20.unk0x04.x = 8.0f;
	g_unk0x05d4de20.unk0x04.y = 0.0f;
	g_unk0x05d4de20.unk0x04.z = 28.0f;
	g_unk0x05d4de20.unk0x10 = DEGREES(6);
	g_unk0x05d4de20.unk0x00 = 1;
	FUN_0086d182(&g_unk0x00975e44[27], FUN_006717f6, &g_unk0x05d4de20, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[28]);
	FUN_0086d507(g_unk0x00975e44[28].unk0x5c, 11);
	g_unk0x05d4de20.unk0x04.x = 20.0f;
	g_unk0x05d4de20.unk0x04.y = 0.0f;
	g_unk0x05d4de20.unk0x04.z = -12.0f;
	g_unk0x05d4de20.unk0x10 = DEGREES(6);
	g_unk0x05d4de20.unk0x00 = 0;
	FUN_0086d182(&g_unk0x00975e44[28], FUN_006717f6, &g_unk0x05d4de20, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[31]);
	FUN_0086d507(g_unk0x00975e44[31].unk0x5c, 11);
	g_unk0x05d4de14.unk0x00 = &g_unk0x00975e44[29];
	FUN_0086d182(&g_unk0x00975e44[31], FUN_006714c4, &g_unk0x05d4de14, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[30]);
	FUN_0086d507(g_unk0x00975e44[30].unk0x5c, 11);
	g_unk0x05d4de14.unk0x00 = &g_unk0x00975e44[27];
	FUN_0086d182(&g_unk0x00975e44[30], FUN_006714c4, &g_unk0x05d4de14, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[32]);
	FUN_0086d507(g_unk0x00975e44[32].unk0x5c, 11);
	g_unk0x05d4de14.unk0x00 = &g_unk0x00975e44[28];
	FUN_0086d182(&g_unk0x00975e44[32], FUN_006714c4, &g_unk0x05d4de14, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[57]);
	FUN_0086d507(g_unk0x00975e44[57].unk0x5c, 11);
	g_unk0x05d4de40.unk0x00 = &g_unk0x00975e44[58];
	g_unk0x05d4de40.unk0x04 = 0.0f;
	FUN_0086d182(&g_unk0x00975e44[57], FUN_00670f21, &g_unk0x05d4de40, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[56]);
	FUN_0086d507(g_unk0x00975e44[56].unk0x5c, 11);
	g_unk0x05d4de40.unk0x00 = &g_unk0x00975e44[58];
	g_unk0x05d4de40.unk0x04 = PI;
	FUN_0086d182(&g_unk0x00975e44[56], FUN_00670f21, &g_unk0x05d4de40, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[12]);
	FUN_0086d507(g_unk0x00975e44[12].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[12], FUN_00670c1e, 0, 0, 2, 0, 0);
	count = g_unk0x00975e40;
	pActor = g_unk0x00975e44;
	i = 0;
	while (g_unk0x008f9a58[i].unk0x00 != -1) {
		g_unk0x05d4dde0.unk0x00 = &g_unk0x00975e44[g_unk0x008f9a58[i].unk0x00];
		g_unk0x05d4dde0.unk0x0c = 80.0f;
		g_unk0x05d4dde0.unk0x08 = 4.8f;
		g_unk0x05d4dde0.unk0x04 = 9;
		g_unk0x05d4dde0.unk0x10 = 192.0f;
		FUN_0086d47c(&g_unk0x00975e44[g_unk0x008f9a58[i].unk0x04]);
		FUN_0086d182(&g_unk0x00975e44[g_unk0x008f9a58[i].unk0x04], FUN_00670774, &g_unk0x05d4dde0, 0, 2, 0, 0);
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x04].unk0x00[0] = 'B';
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x04].unk0x00[1] = 'B';
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x04].unk0x00[2] = 'B';
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x04].unk0x00[3] = 'A';
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x00].unk0x00[0] = 'B';
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x00].unk0x00[1] = 'B';
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x00].unk0x00[2] = 'B';
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x00].unk0x00[3] = 'B';
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x00].unk0x64 = g_unk0x008f9a58[i].unk0x00 + 1;
		g_unk0x00975e44[g_unk0x008f9a58[i].unk0x04].unk0x64 = g_unk0x008f9a58[i].unk0x04 + 1;
		FUN_0042b150(&g_unk0x00975e44[g_unk0x008f9a58[i].unk0x00], 255, 1);
		i++;
	}
	FUN_0042b150(&g_unk0x00975e44[137], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[137]);
	FUN_0086d182(&g_unk0x00975e44[137], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[138], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[138]);
	FUN_0086d182(&g_unk0x00975e44[138], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[139], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[139]);
	FUN_0086d182(&g_unk0x00975e44[139], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[140], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[140]);
	FUN_0086d182(&g_unk0x00975e44[140], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[141], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[141]);
	FUN_0086d182(&g_unk0x00975e44[141], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[142], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[142]);
	FUN_0086d182(&g_unk0x00975e44[142], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[143], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[143]);
	FUN_0086d182(&g_unk0x00975e44[143], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[144], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[144]);
	FUN_0086d182(&g_unk0x00975e44[144], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[145], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[145]);
	FUN_0086d182(&g_unk0x00975e44[145], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[146], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[146]);
	FUN_0086d182(&g_unk0x00975e44[146], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[147], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[147]);
	FUN_0086d182(&g_unk0x00975e44[147], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[148], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[148]);
	FUN_0086d182(&g_unk0x00975e44[148], FUN_0067015a, 0, 0, 2, 0, 0);
	FUN_0042b150(&g_unk0x00975e44[31], 255, 2);
	FUN_0042b150(&g_unk0x00975e44[30], 255, 2);
	FUN_0042b150(&g_unk0x00975e44[32], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[9]);
	FUN_0086d182(&g_unk0x00975e44[9], FUN_0066feae, &g_unk0x05d4ddd8, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[10]);
	FUN_0086d182(&g_unk0x00975e44[10], FUN_0066feae, &g_unk0x05d4ddd8, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[11]);
	FUN_0086d182(&g_unk0x00975e44[11], FUN_0066feae, &g_unk0x05d4ddd8, 0, 2, 0, 0);
	g_unk0x00975e44[9].unk0x0c.y = 100.0f;
	g_unk0x00975e44[10].unk0x0c.y = 100.0f;
	g_unk0x00975e44[11].unk0x0c.y = 100.0f;
	g_unk0x00975e44[18].unk0x60 &= ~2;
	g_unk0x00975e44[19].unk0x60 &= ~2;
}

// Loads the particles.
// FUNCTION: ISLAND2 0x0066f5d3
void FUN_0066f5d3()
{
	FUN_004298a0("Z20DSP");
	g_unk0x05d4ddf4 = FUN_00429900("cactus", &g_unk0x00975e44[2].unk0x0c, 0.145f, 0.1f, -0.85f, 0.0f, 0.0f, 0.0f, 250, 1, 1);
	g_unk0x05d4ddf8 = FUN_00429900("cactus", &g_unk0x00975e44[2].unk0x0c, -0.145f, 0.1f, -0.85f, 0.0f, 0.0f, 0.0f, 250, 1, 1);
	g_unk0x05d4ddfc = FUN_00429900("problow.par", &g_unk0x05d4df60, -0.25f, 0.0f, 0.35f, 0.0f, 0.0f, 0.0f, 252, 1, 1);
	g_unk0x05d4de00 = FUN_00429900("problow.par", &g_unk0x05d4dfa0, 0.25f, 0.0f, 0.35f, 0.0f, 0.0f, 0.0f, 252, 1, 1);
	g_unk0x05d4de04 = FUN_00429900("problow.par", &g_unk0x05d4dfe0, -0.25f, 1.0f, -0.5f, 0.0f, 0.0f, 0.0f, 253, 1, 1);
	g_unk0x05d4de08 = FUN_00429900("problow.par", &g_unk0x05d4e020, 0.25f, 1.0f, -0.5f, 0.0f, 0.0f, 0.0f, 253, 1, 1);
	g_unk0x05d4de0c = FUN_00429900("cactuspop02", &g_unk0x00975e44[2].unk0x0c, 0.0f, 0.25f, 0.0f, -PI / 2, 0.0f, 0.0f, 251, 1, 1);
}

// Loads the path of the track.
// Unused space: five words that are not used, three behind count and two at the end.
// FUNCTION: ISLAND2 0x0066f76c
void FUN_0066f76c()
{
	int count;
	struct Vector3 vec;
	struct sUnk00425c70* matAnim;
	struct Vector3* pList;
	int i;
	int index;
	int start;

	matAnim = FUN_00425c70("_Data\\Z20DSP\\matanim\\car1.man");
	count = matAnim->unk0x04;
	pList = (struct Vector3*) FUN_0041c028(count * sizeof(struct Vector3), 1, FILE_NAME, 430);
	for (i = 0; i < count; i++) {
		pList[i].x = matAnim->unk0x00[i].x;
		pList[i].y = matAnim->unk0x00[i].y;
		pList[i].z = matAnim->unk0x00[i].z;
	}
	g_unk0x05d4de4c = FUN_008824c0(count - 1, &pList[1]);
	FUN_00425c50(matAnim);
	FUN_0041c050(pList);
}

// FUNCTION: ISLAND2 0x0066f87b
void FUN_0066f87b()
{
	FUN_0066e8d0(0);
}

// FUNCTION: ISLAND2 0x0066f891
void FUN_0066f891()
{
	int count = g_unk0x00975e40;
	struct sUnk00401b8e* pActor = g_unk0x00975e44;

	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x0066f8c9
void FUN_0066f8c9()
{
	g_unk0x05d4de50 = FUN_006a3210(9000 * sizeof(struct sUnk006a333d));
	g_unk0x05d4dd28 = FUN_00421226("_data/messages/AI/English/dsp.str");
	FUN_0066f76c();
	FUN_00429d30(4.0f, 400.0f, 700.0f, 300.0f, 0xffff, 1);
	FUN_00440fe0(0);
	FUN_0066e6a0();
	FUN_00699453();
	FUN_0066e8d0(1);
	FUN_0066f5d3();
	g_unk0x05d4de48 = FUN_00429eb0("z15ssh");
	FUN_00882620(&g_unk0x00975e44[3]);
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, g_unk0x009ccb10);
	g_unk0x009ccb18.unk0x0c.y = 0.0f;
	g_unk0x009ccb18.unk0x00.y = 0.0f;
	FUN_0042a890(500.0f);
	FUN_0042b150(&g_unk0x00975e44[38], 255, 1);
	g_unk0x05d4dd48 = g_unk0x05d3fdd8;
	FUN_0066fa3c();
}

// FUNCTION: ISLAND2 0x0066f9d0
void FUN_0066f9d0()
{
	FUN_00676ee0();
	FUN_0066f87b();
}

// FUNCTION: ISLAND2 0x0066f9e6
void FUN_0066f9e6()
{
	g_unk0x05d4dd48 = 0;
	FUN_0066fb9f();
	FUN_0066f891();
	FUN_0086cef0();
	FUN_004216f7(g_unk0x05d4dd28);
	FUN_006a328a(g_unk0x05d4de50);
	FUN_0041dcc0();
	FUN_00417c0c(-1);
	FUN_00429f20();
}

// FUNCTION: ISLAND2 0x0066fa3c
void FUN_0066fa3c()
{
	int i;

	g_unk0x05d3fde0.unk0x00 = FUN_00445fab("_Data\\Overlays\\z20dsp\\");
	g_unk0x05d3fde0.unk0x04.unk0x00 = 5;
	g_unk0x05d3fde0.unk0x04.unk0x04 = 0x7f7f7f;
	g_unk0x05d3fde0.unk0x28.unk0x00 = 4;
	g_unk0x05d3fde0.unk0x28.unk0x04 = 0x7f7f7f;
	g_unk0x05d3fde0.unk0x4c.unk0x18 = 0;
	g_unk0x05d3fde0.unk0x4c.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 1.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
	for (i = 0; i < 12; i++)
		g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[0].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[1].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[2].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[3].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[4].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[5].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[6].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[7].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[8].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[9].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[10].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[11].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 6;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = g_unk0x05d3fde0.unk0x00;
}

// FUNCTION: ISLAND2 0x0066fb9f
void FUN_0066fb9f()
{
}
