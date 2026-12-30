#include "DrawHUD.h"
#include "GSMS_TXT.h"
#include "SD2d.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00401a20.h"
#include "unk0040a640.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"

#include "Common/z36CNT/c_hdrs/AGobs.h"
#include "Common/z36CNT/c_hdrs/Init.h"
#include "Common/z36CNT/c_hdrs/TBob.h"
#include "Common/z36CNT/c_hdrs/Walk.h"
#include "Common/z36CNT/c_hdrs/unk006cf530.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z36CNT\\c_src\\Init.c"

int g_unk0x05d4e218;
int g_unk0x05d4e21c;
struct Matrix4 g_unk0x05d4e220;
float g_unk0x05d4e260;
int g_unk0x05d4e264;
int g_unk0x05d4e268;
int g_unk0x05d4e26c;
int g_unk0x05d4e270;
float g_unk0x05d4e274;
struct sUnk00421226* g_unk0x05d4e27c;
int g_unk0x05d4e280;
float g_unk0x05d4e284;

// Loads the pictures of the display and sets which of them it uses.
// FUNCTION: ISLAND2 0x006cf760
void FUN_006cf760(const char* path)
{
	int startTex = FUN_0042b6c0();
	int endTex = 0;
	int* texList = 0;
	int i;

	FUN_0042b4d0(path, "Text.opt");
	endTex = FUN_0042b6c0();
	texList = (int*) FUN_0041c028((endTex - startTex + 1) * sizeof(int), 1, FILE_NAME, 68);
	for (i = 0; i < endTex - startTex; i++)
		texList[i] = i - (endTex - startTex);
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = FUN_0042b490(endTex - startTex, texList);
	g_unk0x05d3fde0.unk0x00 = g_unk0x05d3fde0.unk0x3a8.unk0x04;
	g_unk0x05d3fde0.unk0x42c.unk0x04 = g_unk0x05d3fde0.unk0x00;
	FUN_0041c050(texList);
	g_unk0x05d3fde0.unk0x04.unk0x00 = -1;
	g_unk0x05d3fde0.unk0x04.unk0x04 = -1;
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
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 4;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = g_unk0x05d3fde0.unk0x42c.unk0x04;
}

// FUNCTION: ISLAND2 0x006cf953
void FUN_006cf953(char* name)
{
	g_unk0x05d4e27c = FUN_00421226(name);
}

// Gives the actors their behaviours, the startTex time (1) or again (0), and places the camera.
// FUNCTION: ISLAND2 0x006cf970
void FUN_006cf970(int a)
{
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[18]);
	FUN_0086d182(&g_unk0x00975e44[18], FUN_006d1e58, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_006d25e6, 0, 0, 2, 1, 1);
	g_unk0x00975e44[2].unk0x60 = 0;
	g_unk0x009ccb18.unk0x18.x = 0.0f;
	g_unk0x009ccb18.unk0x18.y = 1.0f;
	g_unk0x009ccb18.unk0x18.z = 0.0f;
	g_unk0x009ccb18.unk0x0c.x = g_unk0x00975e44[18].unk0x0c.x;
	g_unk0x009ccb18.unk0x0c.y = g_unk0x00975e44[18].unk0x0c.y + 3.9f;
	g_unk0x009ccb18.unk0x0c.z = g_unk0x00975e44[18].unk0x0c.z;
	g_unk0x009ccb18.unk0x00.x = g_unk0x009ccb18.unk0x0c.x;
	g_unk0x009ccb18.unk0x00.y = g_unk0x009ccb18.unk0x0c.y + 15.0f;
	g_unk0x009ccb18.unk0x00.z = g_unk0x009ccb18.unk0x0c.z + 30.0f;
	FUN_0040a700(0.6f);
	g_unk0x009ccb08 = &g_unk0x00975e44[19].unk0x0c;
	g_unk0x00975e44[18].unk0x60 = 0;
	g_unk0x00975e44[1].unk0x60 = 0;
	g_unk0x00975e44[2].unk0x60 = 0;
}

// FUNCTION: ISLAND2 0x006cfacc
void FUN_006cfacc()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x006cfadd
void FUN_006cfadd()
{
	g_unk0x05d4e218 = 0;
	g_unk0x05d4e280 = 0;
	g_unk0x05d4e284 = 0.0f;
	FUN_006cf530();
	FUN_006d466c();
	FUN_006cf970(1);
	FUN_00440fe0(0);
	FUN_00429d30(26.0f, 52.5f, 52.5f, 10.0f, 0, 0);
	g_unk0x05d4e27c = FUN_00421226("_data/messages/LI/English/cnt.str");
	FUN_006cf760("_data/Overlays/z36cnt/");
	g_unk0x05d4e270 = FUN_00424886("Data/fonts/main/main");
	g_unk0x05d4e264 = 0;
}

// FUNCTION: ISLAND2 0x006cfb80
void FUN_006cfb80()
{
	g_unk0x05d4e218 = 0;
	g_unk0x05d4e280 = 0;
	g_unk0x05d4e284 = 0.0f;
	FUN_006d26c0();
	FUN_006cf970(0);
}

// FUNCTION: ISLAND2 0x006cfbb9
void FUN_006cfbb9()
{
	FUN_00424897(g_unk0x05d4e270);
	FUN_004216f7(g_unk0x05d4e27c);
	FUN_006cf6a1();
	FUN_006cfacc();
	FUN_0086cef0();
}
