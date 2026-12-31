#include <stdio.h>
#include <string.h>

#include "GSMS_TXT.h"
#include "Material2.h"
#include "SD2d.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "TextureManager.h"
#include "unk0040a640.h"
#include "unk0040e1c0.h"
#include "unk0040f790.h"
#include "NewFont.h"
#include "Platform.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00444330.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sdlib\\c_src\\SD2d.c"

// A corner on the screen, as Direct3D reads it.
#define VERTEX_FORMAT (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1)

// The rectangles and texts to draw at the end of the frame.
struct sUnk009ce7f0 {
	struct sUnk00424245 unk0x00;
	int unk0x10; // colour
	struct sUnk0040e260 unk0x14;
};

struct sUnk009cf2e8 {
	int unk0x00; // font
	int unk0x04; // colour
	float unk0x08;
	int unk0x0c; // where the text begins in g_unk0x009cfc48
	int unk0x10;
	int unk0x14;
};

// GLOBAL: ISLAND2 0x009ce7f0
struct sUnk009ce7f0 g_unk0x009ce7f0[100];
// GLOBAL: ISLAND2 0x009cf2e0
int g_unk0x009cf2e0;
// GLOBAL: ISLAND2 0x009cf2e8
struct sUnk009cf2e8 g_unk0x009cf2e8[100];
// GLOBAL: ISLAND2 0x009cfc48
char g_unk0x009cfc48[4096];
// GLOBAL: ISLAND2 0x009d0c48
int g_unk0x009d0c48;
// GLOBAL: ISLAND2 0x009d0c4c
int g_unk0x009d0c4c;

// FUNCTION: ISLAND2 0x00423e60
int FUN_00423e60()
{
	return 0;
}

// FUNCTION: ISLAND2 0x00423e67
void FUN_00423e67(struct sUnk00424245* a, int b, struct sUnk0040e260* c)
{
	float sx0, sx1, sy0, sy1;
	struct sUnk0040aa70* pQuad;
	int on;
	struct sUnk0040aa70 quad[4];
	float u0, u1, v0, v1;
	// Not in the original: a wide picture goes on at both sides.
	int side = PlatformSide(g_unk0x00976738);
	float left = (float) -side;
	float right = (float) (g_unk0x00976738 + side);

	on = FUN_00407df0();
	if (!c || c->unk0x04 == -1) {
		g_unk0x00976078->SetTexture(0, NULL);
		g_unk0x00976078->SetTexture(1, NULL);
	} else {
		FUN_0040e260(c->unk0x00);
		FUN_0040e270(c->unk0x04);
	}
	FUN_00407db0(0);
	if (!c || c->unk0x04 == -1)
		FUN_00407ba0(29);
	else
		FUN_00407ba0(3);
	u0 = 0.0f;
	v0 = 0.0f;
	u1 = 1.0f;
	v1 = 1.0f;
	sx0 = a->unk0x00;
	sx1 = a->unk0x08;
	sy0 = a->unk0x04;
	sy1 = a->unk0x0c;
	// What covers the whole width, such as the bars of the cutscenes, also covers the sides.
	if (sx0 <= 0.0f && sx1 >= g_unk0x00976738) {
		sx0 += left;
		sx1 += side;
	}
	if (sx1 < left)
		return;
	if (sy1 < 0.0f)
		return;
	if (sx0 >= right)
		return;
	if (sy0 >= g_unk0x0097673c)
		return;
	if (sx0 < left) {
		u0 -= (u1 - u0) * (sx0 - left) / (sx1 - sx0);
		sx0 = left;
	}
	if (sy0 < 0.0f) {
		v1 -= (v0 - v1) * sy0 / (sy1 - sy0);
		sy0 = 0.0f;
	}
	if (sx1 >= right) {
		u1 += (u1 - u0) * (right - sx1) / (sx1 - sx0);
		sx1 = right;
	}
	if (sy1 >= g_unk0x0097673c) {
		v0 += (v0 - v1) * (g_unk0x0097673c - sy1) / (sy1 - sy0);
		sy1 = g_unk0x0097673c;
	}
	pQuad = &quad[0];
	pQuad->unk0x00 = sx0;
	pQuad->unk0x04 = sy0;
	pQuad->unk0x08 = 0.000001f;
	pQuad->unk0x0c = 1.0f;
	pQuad->unk0x10 = b;
	pQuad->unk0x14 = u0;
	pQuad->unk0x18 = v1;
	pQuad = &quad[1];
	pQuad->unk0x00 = sx1;
	pQuad->unk0x04 = sy0;
	pQuad->unk0x08 = 0.000001f;
	pQuad->unk0x0c = 1.0f;
	pQuad->unk0x10 = b;
	pQuad->unk0x14 = u1;
	pQuad->unk0x18 = v1;
	pQuad = &quad[2];
	pQuad->unk0x00 = sx1;
	pQuad->unk0x04 = sy1;
	pQuad->unk0x08 = 0.000001f;
	pQuad->unk0x0c = 1.0f;
	pQuad->unk0x10 = b;
	pQuad->unk0x14 = u1;
	pQuad->unk0x18 = v0;
	pQuad = &quad[3];
	pQuad->unk0x00 = sx0;
	pQuad->unk0x04 = sy1;
	pQuad->unk0x08 = 0.000001f;
	pQuad->unk0x0c = 1.0f;
	pQuad->unk0x10 = b;
	pQuad->unk0x14 = u0;
	pQuad->unk0x18 = v0;
	FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_TRIANGLEFAN, VERTEX_FORMAT, quad, 4, 0));
	FUN_00407db0(on);
}

// FUNCTION: ISLAND2 0x00424245
void FUN_00424245(struct sUnk00424245* a, int b, struct sUnk0040e260* c)
{
	g_unk0x009ce7f0[g_unk0x009cf2e0].unk0x00.unk0x00 = a->unk0x00;
	g_unk0x009ce7f0[g_unk0x009cf2e0].unk0x00.unk0x04 = a->unk0x04;
	g_unk0x009ce7f0[g_unk0x009cf2e0].unk0x00.unk0x08 = a->unk0x08;
	g_unk0x009ce7f0[g_unk0x009cf2e0].unk0x00.unk0x0c = a->unk0x0c;
	g_unk0x009ce7f0[g_unk0x009cf2e0].unk0x10 = b;
	if (c) {
		g_unk0x009ce7f0[g_unk0x009cf2e0].unk0x14.unk0x04 = c->unk0x04;
		g_unk0x009ce7f0[g_unk0x009cf2e0].unk0x14.unk0x00 = c->unk0x00;
	} else {
		g_unk0x009ce7f0[g_unk0x009cf2e0].unk0x14.unk0x04 = -1;
		g_unk0x009ce7f0[g_unk0x009cf2e0].unk0x14.unk0x00 = -1;
	}
	g_unk0x009cf2e0++;
}

// FUNCTION: ISLAND2 0x0042430f
void FUN_0042430f()
{
	int state = FUN_00407df0();
	int i;

	FUN_00407db0(0);
	for (i = 0; i < g_unk0x009cf2e0; i++)
		FUN_00423e67(&g_unk0x009ce7f0[i].unk0x00, g_unk0x009ce7f0[i].unk0x10, &g_unk0x009ce7f0[i].unk0x14);
	g_unk0x009cf2e0 = 0;
	FUN_00407db0(state);
}

// FUNCTION: ISLAND2 0x0042438f
int FUN_0042438f(char* a)
{
	char path[128];
	int before;
	int i;
	int* ids;
	int n;
	int swap;

	before = FUN_0042b6c0();
	sprintf(path, "%sZ00FRE\\Textures\\", a);
	FUN_0042b4d0(path, "Text.opt");
	n = FUN_0042b6c0();
	ids = (int*) FUN_0041c028((n - before) * sizeof(int) + sizeof(int), 1, FILE_NAME, 230);
	for (i = 0; i < n - before; i++)
		ids[i] = i - n;
	swap = FUN_0042b490(n - before + 1, ids);
	FUN_0041c050(ids);
	return swap;
}

// FUNCTION: ISLAND2 0x00424486
void FUN_00424486()
{
}

// FUNCTION: ISLAND2 0x0042448b
void FUN_0042448b(int a)
{
	int old;
	int tiles[3][2] = {{0, 3}, {1, 4}, {2, 5}};
	struct sUnk0040aa70 quad[4];
	struct sUnk0040aa70* lpVert;
	int i, j;
	float vWidth, z, vHeight;
	float width, h;

	FUN_0040e260(a);
	old = FUN_0040a6a0();
	FUN_0040a640(0);
	FUN_00407ba0(3);
	FUN_0040a6b0(&vWidth, &vHeight, &z);
	vWidth -= 1.0f;
	vHeight -= 1.0f;
	width = vWidth / 3.0f;
	h = vHeight / 2.0f;
	for (i = 0; i < 3; i++) {
		for (j = 0; j < 2; j++) {
			FUN_0040e270(tiles[i][j]);
			lpVert = &quad[0];
			lpVert->unk0x00 = i * width;
			lpVert->unk0x04 = j * h;
			lpVert->unk0x08 = lpVert->unk0x0c = 0.0001f;
			lpVert->unk0x10 = -1;
			lpVert->unk0x14 = 0.0f;
			lpVert->unk0x18 = 1.0f;
			lpVert = &quad[1];
			lpVert->unk0x00 = i * width + width;
			lpVert->unk0x04 = j * h;
			lpVert->unk0x08 = lpVert->unk0x0c = 0.0001f;
			lpVert->unk0x10 = -1;
			lpVert->unk0x14 = 1.0f;
			lpVert->unk0x18 = 1.0f;
			lpVert = &quad[2];
			lpVert->unk0x00 = i * width + width;
			lpVert->unk0x04 = j * h + h;
			lpVert->unk0x08 = lpVert->unk0x0c = 0.0001f;
			lpVert->unk0x10 = -1;
			lpVert->unk0x14 = 1.0f;
			lpVert->unk0x18 = 0.0f;
			lpVert = &quad[3];
			lpVert->unk0x00 = i * width;
			lpVert->unk0x04 = j * h + h;
			lpVert->unk0x08 = lpVert->unk0x0c = 0.0001f;
			lpVert->unk0x10 = -1;
			lpVert->unk0x14 = 0.0f;
			lpVert->unk0x18 = 0.0f;
			FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_TRIANGLEFAN, VERTEX_FORMAT, quad, 4, 0));
		}
	}
	FUN_0040a640(old);
}

// FUNCTION: ISLAND2 0x00424763
void FUN_00424763()
{
}

// FUNCTION: ISLAND2 0x00424768
void FUN_00424768()
{
}

// FUNCTION: ISLAND2 0x0042476d
void FUN_0042476d()
{
}

// FUNCTION: ISLAND2 0x00424772
void FUN_00424772()
{
}

// FUNCTION: ISLAND2 0x00424777
int FUN_00424777()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0042477e
int FUN_0042477e()
{
	return 0;
}

// FUNCTION: ISLAND2 0x00424785
int FUN_00424785()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0042478c
int FUN_0042478c()
{
	return -1;
}

// FUNCTION: ISLAND2 0x00424794
void FUN_00424794(void* a, struct sUnk0040e260* b)
{
	D3DTLVERTEX* p = (D3DTLVERTEX*) a;

	FUN_00407ba0(3);
	FUN_0040e260(b->unk0x00);
	FUN_0040e270(b->unk0x04);
	FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX2, p, 4, 0));
}

// FUNCTION: ISLAND2 0x004247f2
void FUN_004247f2()
{
}

// FUNCTION: ISLAND2 0x004247f7
void FUN_004247f7()
{
}

// FUNCTION: ISLAND2 0x004247fc
void FUN_004247fc()
{
}

// FUNCTION: ISLAND2 0x00424801
void FUN_00424801()
{
}

// FUNCTION: ISLAND2 0x00424806
void FUN_00424806()
{
}

// FUNCTION: ISLAND2 0x0042480b
void FUN_0042480b()
{
}

// FUNCTION: ISLAND2 0x00424810
void FUN_00424810()
{
}

// FUNCTION: ISLAND2 0x00424815
void FUN_00424815()
{
}

// FUNCTION: ISLAND2 0x0042481a
void FUN_0042481a()
{
}

// FUNCTION: ISLAND2 0x0042481f
void FUN_0042481f()
{
}

// FUNCTION: ISLAND2 0x00424824
void FUN_00424824()
{
}

// FUNCTION: ISLAND2 0x00424829
int FUN_00424829()
{
	return 0;
}

// FUNCTION: ISLAND2 0x00424830
int FUN_00424830()
{
	return 0;
}

// FUNCTION: ISLAND2 0x00424837
void FUN_00424837()
{
}

// FUNCTION: ISLAND2 0x0042483c
void FUN_0042483c()
{
}

// FUNCTION: ISLAND2 0x00424841
void FUN_00424841()
{
}

// FUNCTION: ISLAND2 0x00424846
void FUN_00424846()
{
}

// FUNCTION: ISLAND2 0x0042484b
void FUN_0042484b()
{
}

// FUNCTION: ISLAND2 0x00424850
void FUN_00424850()
{
}

// FUNCTION: ISLAND2 0x00424855
int FUN_00424855(char* a)
{
	return FUN_0040ebc0(a);
}

// FUNCTION: ISLAND2 0x00424866
void FUN_00424866()
{
	FUN_0040f720();
}

// FUNCTION: ISLAND2 0x00424870
void FUN_00424870()
{
}

// FUNCTION: ISLAND2 0x00424875
int FUN_00424875()
{
	return 0;
}

// FUNCTION: ISLAND2 0x0042487c
void FUN_0042487c()
{
}

// FUNCTION: ISLAND2 0x00424881
void FUN_00424881()
{
}

// FUNCTION: ISLAND2 0x00424886
int FUN_00424886(const char* a)
{
	return FUN_0040ebc0(a);
}

// FUNCTION: ISLAND2 0x00424897
void FUN_00424897(int a)
{
	FUN_0040f720();
}

// FUNCTION: ISLAND2 0x004248a1
void FUN_004248a1()
{
	int i;

	FUN_00445034();
	for (i = 0; i < g_unk0x009d0c4c; i++) {
		FUN_0040ed70(8, g_unk0x009cf2e8[i].unk0x08, g_unk0x009cf2e8[i].unk0x00);
		FUN_0040ee10(g_unk0x009cf2e8[i].unk0x10 + 2, g_unk0x009cf2e8[i].unk0x14 + 2, "%s", &g_unk0x009cfc48[g_unk0x009cf2e8[i].unk0x0c]);
		FUN_0040ed70(g_unk0x009cf2e8[i].unk0x04, g_unk0x009cf2e8[i].unk0x08, g_unk0x009cf2e8[i].unk0x00);
		FUN_0040ee10(g_unk0x009cf2e8[i].unk0x10, g_unk0x009cf2e8[i].unk0x14, "%s", &g_unk0x009cfc48[g_unk0x009cf2e8[i].unk0x0c]);
	}
	g_unk0x009d0c48 = 0;
	g_unk0x009d0c4c = 0;
}

// FUNCTION: ISLAND2 0x004249ab
int FUN_004249ab(const char* a, int b)
{
	int width;
	int height;

	FUN_0040f5e0(&width, &height, b, "%s", a);
	return width;
}

// FUNCTION: ISLAND2 0x004249d0
int FUN_004249d0(int a)
{
	return FUN_0040f6d0(a);
}

// FUNCTION: ISLAND2 0x004249e1
int FUN_004249e1(int a, int b, int c, const char* d, int e, int f)
{
	e -= FUN_004249ab(d, a) / 2;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x10 = e;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x14 = f;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x0c = g_unk0x009d0c48;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x00 = a;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x04 = c;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x08 = -1.0f;
	g_unk0x009d0c4c++;
	strcpy(&g_unk0x009cfc48[g_unk0x009d0c48], d);
	g_unk0x009d0c48 += strlen(d) + 1;
	return 0;
}

// FUNCTION: ISLAND2 0x00424ab7
int FUN_00424ab7(int a, int b, int c, const char* d, int e, int f)
{
	e -= FUN_004249ab(d, a);
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x10 = e;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x14 = f;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x0c = g_unk0x009d0c48;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x00 = a;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x04 = c;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x08 = -1.0f;
	g_unk0x009d0c4c++;
	strcpy(&g_unk0x009cfc48[g_unk0x009d0c48], d);
	g_unk0x009d0c48 += strlen(d) + 1;
	return 0;
}

// FUNCTION: ISLAND2 0x00424b88
void FUN_00424b88()
{
}

// FUNCTION: ISLAND2 0x00424b8d
void FUN_00424b8d()
{
}

// FUNCTION: ISLAND2 0x00424b92
int FUN_00424b92()
{
	return 0;
}

// FUNCTION: ISLAND2 0x00424b99
int FUN_00424b99()
{
	return 0;
}

// FUNCTION: ISLAND2 0x00424ba0
void FUN_00424ba0()
{
}

// FUNCTION: ISLAND2 0x00424ba5
int FUN_00424ba5(char* a, int* b)
{
	return 0;
}

// FUNCTION: ISLAND2 0x00424bac
int FUN_00424bac(int a, int b, int c, const char* d, int e, int f)
{
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x10 = e;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x14 = f;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x0c = g_unk0x009d0c48;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x00 = a;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x04 = c;
	g_unk0x009cf2e8[g_unk0x009d0c4c].unk0x08 = -1.0f;
	g_unk0x009d0c4c++;
	strcpy(&g_unk0x009cfc48[g_unk0x009d0c48], d);
	g_unk0x009d0c48 += strlen(d) + 1;
	return 0;
}

// FUNCTION: ISLAND2 0x00424c65
void FUN_00424c65(char* a, int b, int* c, int* d)
{
	FUN_0040f5e0(c, d, b, "%s", a);
}
