#include <stdio.h>

#include "Common/z22bip/c_hdrs/AGobs.h"
#include "Common/z22bip/c_hdrs/csplane.h"
#include "Common/z22bip/c_hdrs/Init.h"
#include "Common/z22bip/c_hdrs/JerryCan.h"
#include "Common/z22bip/c_hdrs/Landing.h"
#include "Common/z22bip/c_hdrs/monkey.h"
#include "Common/z22bip/c_hdrs/prop.h"
#include "Common/z22bip/c_hdrs/PSwitch.h"
#include "Common/z22bip/c_hdrs/Recover.h"
#include "Common/z22bip/c_hdrs/River.h"
#include "Common/z22bip/c_hdrs/Rocky.h"
#include "Common/z22bip/c_hdrs/RopeSld.h"
#include "Common/z22bip/c_hdrs/SeaBed.h"
#include "Common/z22bip/c_hdrs/Takeoff.h"
#include "Common/z22bip/c_hdrs/Walk.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "PCDBG_File.h"
#include "SD2d.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk00440fe0.h"
#include "unk00882470.h"
#include "unk008825b0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\Init.c"

struct sUnk0090c970 g_unk0x0090c970[14] = {
	{125, 126, 127, "DTH1.SRC"},
	{134, 135, 136, "DTH2.SRC"},
	{131, 132, 133, "DTH3.SRC"},
	{128, 129, 130, "DTH4.SRC"},
	{122, 123, 124, "DTH5.SRC"},
	{119, 120, 121, "DTH6.SRC"},
	{137, 138, 139, "DTH7.SRC"},
	{142, 141, 140, "DTH8.SRC"},
	{143, 144, 145, "DTH9.SRC"},
	{148, 146, 147, "DTH10.SRC"},
	{149, 151, 150, "DTH11.SRC"},
	{152, 154, 153, "DTH12.SRC"},
	{155, 157, 156, "DTH13.SRC"},
	{-1, 0, 0, "DTH6.SRC"},
};
int g_unk0x0090ca50[] = {189, 190, 191, 192, 193, 194, 195, 196, 197, 198, -1};
struct sUnk0090ca80 g_unk0x0090ca80[] = {
	{206, "Spray01"},
	{207, "Spray01"},
	{208, "Spray01"},
	{209, "Spray01"},
	{210, "Spray01"},
	{211, "Spray01"},
	{212, "Spray01"},
	{213, "Spray01"},
	{215, "Spray01"},
	{216, "Spray01"},
	{-1, "Spray01"},
};
struct sUnk0090cad8 g_unk0x0090cad8[] = {{4, 0.0f}, {5, 0.0f}, {6, 0.0f}, {7, 0.0f}, {8, 0.0f}, {-1, -1.0f}};
struct Vector3 g_unk0x0090cb08[3] = {{0.085f, -0.026f, 6.795f}, {-7.375f, 2.179f, 3.06f}, {7.392f, 2.179f, 3.06f}};
int g_unk0x0090cb2c[] = {19, 20, 21, 23, 24, 25, -1};
int g_unk0x0090cb48[] = {9, 10, 12, 13, 14, 15, 16, 17, 18, -1};
struct sUnk0090cb70 g_unk0x0090cb70[] = {
	{26, 4, 3, 4},
	{27, 4, 3, 4},
	{28, 4, 3, 4},
	{29, 4, 3, 4},
	{30, 4, 3, 4},
	{31, 4, 3, 4},
	{32, 4, 3, 4},
	{33, 4, 3, 4},
	{34, 4, 3, 4},
	{35, 4, 3, 4},
	{36, 4, 3, 4},
	{37, 1, 3, 1},
	{38, 4, 3, 4},
	{39, 4, 3, 4},
	{40, 4, 3, 4},
	{41, 1, 3, 1},
	{-1, 0, 0, 0},
};
void* g_unk0x05d50348;
void* g_unk0x05d5034c;
struct sUnk00401b8e* g_unk0x05d50354[3];
struct sUnk00721ce2 g_unk0x05d50360;
int g_unk0x05d50374;
struct sUnk00421226* g_unk0x05d50378;
int g_unk0x05d5037c;
struct sUnk0072448b g_unk0x05d50380;
int g_unk0x05d50398;
struct Matrix4 g_unk0x05d503a0[3];
struct sUnk00723240 g_unk0x05d50460;
struct sUnk00721968 g_unk0x05d50468;
int g_unk0x05d50470;
struct sUnk007236f8 g_unk0x05d50478;
void* g_unk0x05d504a4;
int g_unk0x05d504a8;
void* g_unk0x05d504ac;
int g_unk0x05d504b0;
int g_unk0x05d504b8;
class cUnk860c80* g_unk0x05d504c0;
struct sUnk00720141 g_unk0x05d504c8;
int g_unk0x05d504d4;
struct sUnk00720cfb g_unk0x05d504d8;
struct Vector3 g_unk0x05d504e0[3];

// FUNCTION: ISLAND2 0x0071c1a0
void FUN_0071c1a0(int a)
{
	int k;
	int j;
	int i;
	int loop;
	char data[256];

	loop = 0;
	while (g_unk0x0090cb2c[loop] != -1) {
		FUN_0086d47c(&g_unk0x00975e44[g_unk0x0090cb2c[loop]]);
		FUN_0086d182(&g_unk0x00975e44[g_unk0x0090cb2c[loop]], FUN_00721eb3, &i, 0, 2, 1, 1);
		loop++;
	}
	loop = 0;
	while (g_unk0x0090cb48[loop] != -1) {
		FUN_0086d47c(&g_unk0x00975e44[g_unk0x0090cb48[loop]]);
		FUN_0086d182(&g_unk0x00975e44[g_unk0x0090cb48[loop]], FUN_0072205c, &j, 0, 2, 1, 1);
		loop++;
	}
	loop = 0;
	while (g_unk0x0090c970[loop].unk0x00 != -1) {
		FUN_0086d47c(&g_unk0x00975e44[g_unk0x0090c970[loop].unk0x00]);
		sprintf(data, "_Data\\Z22Bip\\Source\\%s", g_unk0x0090c970[loop].unk0x0c);
		g_unk0x05d50478.unk0x00 = data;
		g_unk0x05d50478.unk0x1c = 100;
		g_unk0x05d50478.unk0x20 = 10;
		g_unk0x05d50478.unk0x24 = &g_unk0x00975e44[g_unk0x0090c970[loop].unk0x04];
		g_unk0x05d50478.unk0x28 = &g_unk0x00975e44[g_unk0x0090c970[loop].unk0x08];
		FUN_0086d182(&g_unk0x00975e44[g_unk0x0090c970[loop].unk0x00], FUN_007236f8, &g_unk0x05d50478, 0, 2, 1, 1);
		loop++;
	}
	g_unk0x05d504d8.unk0x00 = "_Data\\Z22Bip\\Source\\Runwaystart.SRC";
	g_unk0x05d50460.unk0x00 = "_Data\\Z22Bip\\Source\\Runwayend.SRC";
	FUN_0086d182(&g_unk0x00975e44[74], FUN_00720cfb, &g_unk0x05d504d8, 3, 250, 8, 8);
	FUN_0086d182(&g_unk0x00975e44[74], FUN_00723240, &g_unk0x05d50460, 4, 250, 16, 16);
	FUN_0086d47c(&g_unk0x00975e44[48]);
	FUN_0086d182(&g_unk0x00975e44[48], FUN_00722b3d, &g_unk0x05d504b8, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[75]);
	FUN_0086d182(&g_unk0x00975e44[75], FUN_00722890, &g_unk0x05d50374, 0, 2, 1, 1);
	loop = 0;
	while (g_unk0x0090ca50[loop] != -1) {
		FUN_0086d47c(&g_unk0x00975e44[g_unk0x0090ca50[loop]]);
		FUN_0086d182(&g_unk0x00975e44[g_unk0x0090ca50[loop]], FUN_00722436, &g_unk0x05d504a8, 0, 2, 1, 1);
		loop++;
	}
	g_unk0x05d50354[0] = &g_unk0x00975e44[74];
	g_unk0x05d50354[1] = &g_unk0x00975e44[75];
	g_unk0x05d50354[2] = &g_unk0x00975e44[75];
	FUN_0086d47c(&g_unk0x00975e44[76]);
	g_unk0x05d50360.unk0x04 = g_unk0x05d504e0;
	g_unk0x05d50360.unk0x08 = g_unk0x0090cb08;
	g_unk0x05d50360.unk0x0c = g_unk0x05d50354;
	g_unk0x05d50360.unk0x00 = 3;
	g_unk0x05d50360.unk0x10 = g_unk0x05d503a0;
	FUN_0086d182(&g_unk0x00975e44[76], FUN_00721ce2, &g_unk0x05d50360, 0, 2, 1, 1);
	loop = 0;
	while (g_unk0x0090cad8[loop].unk0x00 != -1) {
		FUN_0086d47c(&g_unk0x00975e44[g_unk0x0090cad8[loop].unk0x00]);
		g_unk0x05d50468.unk0x04 = g_unk0x0090cad8[loop].unk0x04;
		FUN_0086d182(&g_unk0x00975e44[g_unk0x0090cad8[loop].unk0x00], FUN_00721968, &g_unk0x05d50468, 0, 2, 1, 1);
		loop++;
	}
	g_unk0x00975e44[78].unk0x60 = 0;
	if (a) {
		FUN_004298a0("Z22BIP");
		g_unk0x05d504d4 = FUN_00429900("Leaffall.par", &g_unk0x00975e44[74].unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, PI, 0.0f, 1, 1, 1);
		loop = 0;
		while (g_unk0x0090ca80[loop].unk0x00 != -1) {
			k = FUN_00429900(g_unk0x0090ca80[loop].unk0x04, &g_unk0x00975e44[g_unk0x0090ca80[loop].unk0x00].unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 2, 1, 1);
			loop++;
		}
	}
	g_unk0x00975e44[74].unk0x50 = -2.29f;
}

// FUNCTION: ISLAND2 0x0071c746
void FUN_0071c746()
{
	FILE* fp;
	int buffer;
	struct Vector3* from;
	int i;
	struct sUnk00425c70* matAnim;
	struct Vector3 vec;
	int number;

	matAnim = FUN_00425c70("_Data\\Z22Bip\\matanim\\BipPath.man");
	number = matAnim->unk0x04;
	from = (struct Vector3*) FUN_0041c028((number + 4) * sizeof(struct Vector3), 1, FILE_NAME, 308);
	fp = FUN_0041db33("_Data\\Z22Bip\\Source\\Runwaystart.SRC", "rb", FILE_NAME, 310);
	FUN_0041d640(&buffer, sizeof(int), 1, fp);
	FUN_0041d640(&buffer, sizeof(int), 1, fp);
	FUN_0041d640(from, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&vec, sizeof(struct Vector3), 1, fp);
	FUN_0041dbd9(fp, FILE_NAME, 317);
	fp = FUN_0041db33("_Data\\Z22Bip\\Source\\Runwayend.SRC", "rb", FILE_NAME, 320);
	FUN_0041d640(&buffer, sizeof(int), 1, fp);
	FUN_0041d640(&buffer, sizeof(int), 1, fp);
	FUN_0041d640(&vec, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&vec, sizeof(struct Vector3), 1, fp);
	FUN_0041d640(&from[number + 3], sizeof(struct Vector3), 1, fp);
	FUN_0041dbd9(fp, FILE_NAME, 328);
	for (i = 0; i < number; i++) {
		from[i + 2].x = matAnim->unk0x00[i].x;
		from[i + 2].y = matAnim->unk0x00[i].y;
		from[i + 2].z = matAnim->unk0x00[i].z;
	}
	from[1].x = from->x + from[2].x;
	from[1].y = from->y + from[2].y;
	from[1].z = from->z + from[2].z;
	from[1].x *= 0.5f;
	from[1].y *= 0.5f;
	from[1].z *= 0.5f;
	from[number + 2].x = from[number + 1].x + from[number + 3].x;
	from[number + 2].y = from[number + 1].y + from[number + 3].y;
	from[number + 2].z = from[number + 1].z + from[number + 3].z;
	from[number + 2].x *= 0.5f;
	from[number + 2].y *= 0.5f;
	from[number + 2].z *= 0.5f;
	g_unk0x05d5037c = FUN_008824c0(number + 4, from);
	FUN_00425c50(matAnim);
	FUN_0041c050(from);
}

// Unused space: 44 bytes, here info.
// FUNCTION: ISLAND2 0x0071caef
void FUN_0071caef(int a)
{
	struct sUnk007236f8 info;
	int loop;

	FUN_00440fe0(0);
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[74]);
	FUN_0086d507(g_unk0x00975e44[74].unk0x5c, 11);
	g_unk0x05d504c8.unk0x04 = g_unk0x05d50348;
	g_unk0x05d504c8.unk0x00 = g_unk0x05d504a4;
	FUN_0086d182(&g_unk0x00975e44[74], FUN_00724c89, &g_unk0x05d504b0, 0, 2, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[74], FUN_00720141, &g_unk0x05d504c8, 1, 250, 2, 2);
	FUN_0086d182(&g_unk0x00975e44[74], FUN_00724af7, &g_unk0x05d50398, 2, 250, 4, 4);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_0072469b, 0, 0, 2, 1, 1);
	g_unk0x05d50380.unk0x10 = g_unk0x05d5034c;
	g_unk0x05d50380.unk0x0c = g_unk0x05d504ac;
	loop = 0;
	while (g_unk0x0090cb70[loop].unk0x00 != -1) {
		FUN_0086d47c(&g_unk0x00975e44[g_unk0x0090cb70[loop].unk0x00]);
		g_unk0x05d50380.unk0x00 = g_unk0x0090cb70[loop].unk0x04;
		g_unk0x05d50380.unk0x04 = g_unk0x0090cb70[loop].unk0x08;
		g_unk0x05d50380.unk0x08 = g_unk0x0090cb70[loop].unk0x0c;
		FUN_0086d182(&g_unk0x00975e44[g_unk0x0090cb70[loop].unk0x00], FUN_0072448b, &g_unk0x05d50380, 0, 2, 1, 1);
		loop++;
	}
	FUN_0071c1a0(a);
}

// FUNCTION: ISLAND2 0x0071cce4
void FUN_0071cce4()
{
}

// FUNCTION: ISLAND2 0x0071cce9
void FUN_0071cce9()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x0071ccfa
void FUN_0071ccfa()
{
	unsigned int i;

	g_unk0x05d3fde0.unk0x00 = FUN_00445fab("_data\\overlays\\Z22BIP\\");
	g_unk0x05d3fde0.unk0x04.unk0x00 = 4;
	g_unk0x05d3fde0.unk0x04.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x28.unk0x00 = 5;
	g_unk0x05d3fde0.unk0x28.unk0x04 = -1;
	for (i = 0; i < 12; i++) {
		g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x04 = -1;
		if (i < 4)
			g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x00 = 3;
		else if (i < 8)
			g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x00 = 2;
		else
			g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x00 = 1;
	}
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = g_unk0x05d3fde0.unk0x00;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 100.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
}

// Unused space: 256 bytes, here buffer.
// FUNCTION: ISLAND2 0x0071cdf7
void FUN_0071cdf7()
{
	char buffer[256];
	struct Vector3 from;

	g_unk0x05d50470 = FUN_00424886("data/fonts/main/main");
	g_unk0x05d50378 = FUN_00421226("_data/messages/AI/English/bip.str");
	FUN_0071ccfa();
	FUN_00734f0f();
	g_unk0x05d5034c = FUN_00426100(g_unk0x00975e44[118].unk0x04, 0);
	g_unk0x05d504ac = FUN_00426120(g_unk0x00975e44[118].unk0x04, 0);
	g_unk0x05d50348 = FUN_00426100(g_unk0x00975e44[117].unk0x04, 0);
	g_unk0x05d504a4 = FUN_00426120(g_unk0x00975e44[117].unk0x04, 0);
	FUN_0071c746();
	FUN_00429d30(4.0f, 400.0f, 500.0f, 300.0f, 65535, 1);
	g_unk0x05d504c0 = FUN_00429eb0("carn");
	FUN_0071caef(1);
	FUN_008825c0(g_unk0x05d5037c, &from, g_unk0x00975e44[74].unk0x64);
	FUN_00882620(&g_unk0x00975e44[3]);
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, g_unk0x009ccb10);
	g_unk0x009ccb18.unk0x0c.y = 500.0f;
	g_unk0x009ccb18.unk0x00.y = 500.0f;
}

// FUNCTION: ISLAND2 0x0071cf67
void FUN_0071cf67()
{
	FUN_00724d50();
	FUN_0071caef(0);
	FUN_004114b7(250, 8);
}

// FUNCTION: ISLAND2 0x0071cf91
void FUN_0071cf91()
{
	FUN_008825b0(g_unk0x05d5037c);
}

// FUNCTION: ISLAND2 0x0071cfab
void FUN_0071cfab()
{
	FUN_0071cce9();
	FUN_0071cf91();
	FUN_004216f7(g_unk0x05d50378);
	FUN_00424897(g_unk0x05d50470);
}
