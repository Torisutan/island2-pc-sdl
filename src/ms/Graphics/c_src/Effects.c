#include <windows.h>
#include <d3d.h>

#include "Effects.h"
#include "Lights.h"
#include "Material2.h"
#include "ModelIni.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "TextureManager.h"
#include "unk00404fb0.h"
#include "unk004080a0.h"
#include "unk0040f790.h"
#include "unk00421f40.h"
#include "unk00868f30.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Graphics\\c_src\\Effects.c"

#define NOT_SET -1
#define MAX_BRICK_VERTICES 4096
#define MAX_BRICK_INDICES 4096

#define SWAP(temp, a, b) \
	temp = a; \
	a = b; \
	b = temp;

#define SWAP_POINTS(a, b) \
	SWAP(point, g_unk0x05d51c10[a], g_unk0x05d51c10[b]) \
	SWAP(number, g_unk0x05d51c24[a], g_unk0x05d51c24[b])

struct sUnk009702e0 g_unk0x009702e0[NUM_BRICK_COLOURS] = {
	{ 0.0625f, 0.9375f }, { 0.1875f, 0.9375f }, { 0.3125f, 0.9375f }, { 0.4375f, 0.9375f },
	{ 0.5625f, 0.9375f }, { 0.6875f, 0.9375f }, { 0.8125f, 0.9375f }, { 0.9375f, 0.9375f },
	{ 0.0625f, 0.8125f }, { 0.1875f, 0.8125f }, { 0.3125f, 0.8125f }, { 0.4375f, 0.8125f },
	{ 0.5625f, 0.8125f }, { 0.6875f, 0.8125f }, { 0.8125f, 0.8125f }, { 0.9375f, 0.8125f },
	{ 0.0625f, 0.6875f }, { 0.1875f, 0.6875f }, { 0.3125f, 0.6875f }, { 0.4375f, 0.6875f },
	{ 0.5625f, 0.6875f }, { 0.6875f, 0.6875f }, { 0.8125f, 0.6875f }, { 0.9375f, 0.6875f },
	{ 0.0625f, 0.5625f }, { 0.1875f, 0.5625f }, { 0.3125f, 0.5625f }, { 0.4375f, 0.5625f },
	{ 0.5625f, 0.5625f }, { 0.6875f, 0.5625f }, { 0.8125f, 0.5625f }, { 0.9375f, 0.5625f },
	{ 0.0625f, 0.4375f }, { 0.1875f, 0.4375f }, { 0.3125f, 0.4375f }, { 0.4375f, 0.4375f },
	{ 0.5625f, 0.4375f }, { 0.6875f, 0.4375f }, { 0.8125f, 0.4375f }, { 0.9375f, 0.4375f },
	{ 0.0625f, 0.3125f }, { 0.1875f, 0.3125f }, { 0.3125f, 0.3125f }, { 0.4375f, 0.3125f },
	{ 0.5625f, 0.3125f }, { 0.6875f, 0.3125f }, { 0.8125f, 0.3125f }, { 0.9375f, 0.3125f },
	{ 0.0625f, 0.1875f }, { 0.1875f, 0.1875f }, { 0.3125f, 0.1875f }, { 0.4375f, 0.1875f },
	{ 0.5625f, 0.1875f }, { 0.6875f, 0.1875f }, { 0.8125f, 0.1875f }, { 0.9375f, 0.1875f },
	{ 0.0625f, 0.0625f }, { 0.1875f, 0.0625f }, { 0.3125f, 0.0625f }, { 0.4375f, 0.0625f },
	{ 0.5625f, 0.0625f }, { 0.6875f, 0.0625f }, { 0.8125f, 0.0625f }, { 0.9375f, 0.0625f }
};
unsigned short g_unk0x009704e0[24] = {
	0, 1, 2, 0, 2, 3, 0, 3, 4, 0, 4, 5, 0, 5, 6, 0, 6, 7, 0, 7, 8, 0, 8, 9
};

struct Matrix4 g_unk0x05d51bd0;
struct sUnk00868de0* g_unk0x05d51c10;
int g_unk0x05d51c14;
int g_unk0x05d51c18;
struct sUnk05de1c4c* g_unk0x05d51c1c;
class cUnk40f790* g_unk0x05d51c20;
int* g_unk0x05d51c24;
int g_unk0x05d51c28;
struct sUnk008669f0* g_unk0x05d51c2c;
struct sUnk00868f30 g_unk0x05d51c30[MAX_SPRITE_VERTICES];
int g_unk0x05de1c30;
class cUnk40f790* g_unk0x05de1c34[2];
unsigned short* g_unk0x05de1c3c;
struct Vector3* g_unk0x05de1c40;
struct sUnk05de1c4c* g_unk0x05de1c4c;

// FUNCTION: ISLAND2 0x00867990
void FUN_00867990()
{
	g_unk0x05de1c34[0] = new (FILE_NAME, 20) cUnk40f790(MAX_BRICK_VERTICES, 0, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2);
	g_unk0x05de1c34[1] = new (FILE_NAME, 21) cUnk40f790(MAX_BRICK_VERTICES, 0, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2);
	g_unk0x05de1c3c = (unsigned short*) FUN_0041c028(MAX_BRICK_INDICES * sizeof(unsigned short), 1, FILE_NAME, 22);
	g_unk0x05de1c40 = (struct Vector3*) FUN_0041c028(MAX_BRICK_VERTICES * sizeof(struct Vector3), 1, FILE_NAME, 23);
	FUN_00422878(&g_unk0x05d51bd0);
}

// FUNCTION: ISLAND2 0x00867a80
void FUN_00867a80()
{
	if (g_unk0x05de1c34[0]) {
		delete g_unk0x05de1c34[0];
		g_unk0x05de1c34[0] = 0;
	}
	if (g_unk0x05de1c34[1]) {
		delete g_unk0x05de1c34[1];
		g_unk0x05de1c34[1] = 0;
	}
	if (g_unk0x05de1c3c) {
		FUN_0041c050(g_unk0x05de1c3c);
		g_unk0x05de1c3c = 0;
	}
	if (g_unk0x05de1c40) {
		FUN_0041c050(g_unk0x05de1c40);
		g_unk0x05de1c40 = 0;
	}
}

// Begins the bricks of a frame.
// FUNCTION: ISLAND2 0x00867b00
void FUN_00867b00()
{
	if (g_unk0x05de1c34[0]) {
		g_unk0x05de1c30 = 0;
		g_unk0x05d51c14 = 0;
		g_unk0x05d51c18 = 0;
		g_unk0x05d51c20 = g_unk0x05de1c34[0];
		g_unk0x05d51c2c = (struct sUnk008669f0*) g_unk0x05d51c20->FUN_0040f8a0(DDLOCK_WRITEONLY);
	}
}

// Draws the bricks that were gathered.
// FUNCTION: ISLAND2 0x00867b30
void FUN_00867b30(int a)
{
	if (g_unk0x05de1c30 > 0) {
		g_unk0x0097a0f8.FUN_0040dd70(a);
		g_unk0x0097a0f8.FUN_0040def0(0, 0);
		FUN_00407ba0(5);
		g_unk0x05d51c20->FUN_0040f8d0();
		LPDIRECT3DVERTEXBUFFER7 buffer = g_unk0x05d51c20->unk0x04;
		FUN_00410e00(&g_unk0x05d51bd0);
		FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitiveVB(D3DPT_TRIANGLELIST, buffer, 0, g_unk0x05de1c30, g_unk0x05de1c3c, g_unk0x05d51c14, 0));
	} else
		g_unk0x05d51c20->FUN_0040f8d0();
}

// Some bricks have the colour -1. The original reads in front of the table for it.
static struct sUnk009702e0 BrickColour(int number)
{
	struct sUnk009702e0 none = { 0.0f, 0.0f };

	return number < 0 ? none : g_unk0x009702e0[number];
}

// Adds a brick; draws those before it when there is no room.
// FUNCTION: ISLAND2 0x00867bd0
void FUN_00867bd0(struct Vector3* a, struct Vector3* b, unsigned short* c, int d, int e, struct Matrix4* f, int* g, unsigned short h, int i)
{
	struct sUnk008669f0* vertex;
	int j;

	if (g_unk0x05de1c30 >= MAX_BRICK_VERTICES - d || g_unk0x05d51c14 >= MAX_BRICK_INDICES - e) {
		g_unk0x0097a0f8.FUN_0040dd70(i);
		g_unk0x0097a0f8.FUN_0040def0(0, 0);
		FUN_00407ba0(5);
		g_unk0x05d51c20->FUN_0040f8d0();
		LPDIRECT3DVERTEXBUFFER7 buffer = g_unk0x05d51c20->unk0x04;
		FUN_00410e00(&g_unk0x05d51bd0);
		FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitiveVB(D3DPT_TRIANGLELIST, buffer, 0, g_unk0x05de1c30, g_unk0x05de1c3c, g_unk0x05d51c14, 0));
		g_unk0x05de1c30 = 0;
		g_unk0x05d51c14 = 0;
		g_unk0x05d51c18 ^= 1;
		g_unk0x05d51c20 = g_unk0x05de1c34[g_unk0x05d51c18];
		g_unk0x05d51c2c = (struct sUnk008669f0*) g_unk0x05d51c20->FUN_0040f8a0(DDLOCK_WRITEONLY);
	}
	vertex = &g_unk0x05d51c2c[g_unk0x05de1c30];
	for (j = 0; j < h; j++) {
		vertex->unk0x00.x = a[j].x;
		vertex->unk0x00.y = a[j].y;
		vertex->unk0x00.z = a[j].z;
		vertex->unk0x14[0] = BrickColour(g[0]).unk0x00;
		vertex->unk0x14[1] = BrickColour(g[0]).unk0x04;
		vertex++;
	}
	for (; j < d; j++) {
		vertex->unk0x00.x = a[j].x;
		vertex->unk0x00.y = a[j].y;
		vertex->unk0x00.z = a[j].z;
		vertex->unk0x14[0] = BrickColour(g[1]).unk0x00;
		vertex->unk0x14[1] = BrickColour(g[1]).unk0x04;
		vertex++;
	}
	g_unk0x05d51bc8[0]->FUN_00866c00(&g_unk0x05d51bd0);
	g_unk0x05d51bc8[0]->FUN_00867440(d, &g_unk0x05d51c2c[g_unk0x05de1c30], b);
	for (j = 0; j < e; j++)
		g_unk0x05de1c3c[g_unk0x05d51c14 + j] = c[j] + g_unk0x05de1c30;
	g_unk0x05d51c14 += e;
	g_unk0x05de1c30 += d;
}

// Draws a mesh with its bones.
// FUNCTION: ISLAND2 0x00867de0
void cUnk8620c0::FUN_00867de0(struct Matrix4* a, int b)
{
	struct sUnk0086a6b0* bone;
	LPDIRECT3DVERTEXBUFFER7 buffer;
	struct sUnk008620c0* part;
	int i;

	if (!g_unk0x00979c98) {
		bone = unk0x2c;
		buffer = unk0x0c->unk0x04;
		part = unk0x28;
		FUN_00410e00(a);
		for (i = 0; i < unk0x24; i++) {
			if (part->unk0x00 & 2)
				FUN_0086a810(part, bone, i);
			else {
				g_unk0x0097a0f8.FUN_0040def0(0, i);
				if (part->unk0x0c)
					FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitiveVB(D3DPT_TRIANGLELIST, buffer, part->unk0x08, part->unk0x0c, part->unk0x10, part->unk0x04, 0));
			}
			part++;
			bone++;
		}
	}
}

// FUNCTION: ISLAND2 0x00867ea0
void FUN_00867ea0(int a)
{
	FUN_0040a8f0(g_unk0x00976078->SetRenderState(D3DRENDERSTATE_ZWRITEENABLE, a));
}

// FUNCTION: ISLAND2 0x00867ec0
void FUN_00867ec0()
{
	if (g_unk0x05de1c4c) {
		FUN_0041c050(g_unk0x05de1c4c->unk0x08);
		delete g_unk0x05de1c4c->unk0x0c;
		delete g_unk0x05de1c4c->unk0x10;
		delete g_unk0x05de1c4c->unk0x14;
		FUN_0041c050(g_unk0x05de1c4c->unk0x18);
		FUN_0041c050(g_unk0x05de1c4c->unk0x1c);
		FUN_0041c050(g_unk0x05de1c4c->unk0x20);
		FUN_0041c050(g_unk0x05de1c4c->unk0x24);
		FUN_0041c050(g_unk0x05de1c4c->unk0x28);
		FUN_0041c050(g_unk0x05de1c4c->unk0x2c);
		FUN_0041c050(g_unk0x05de1c4c);
		g_unk0x05de1c4c = 0;
	}
}

// Makes room for sprites.
// FUNCTION: ISLAND2 0x00867fb0
int FUN_00867fb0(int a)
{
	struct sUnk05de1c4c* p;
	int i;

	p = g_unk0x05de1c4c = (struct sUnk05de1c4c*) FUN_0041c028(sizeof(struct sUnk05de1c4c), 1, FILE_NAME, 329);
	p->unk0x08 = (struct Vector3*) FUN_0041c028(a * sizeof(struct Vector3), 1, FILE_NAME, 331);
	p->unk0x2c = (float*) FUN_0041c028(a * sizeof(float), 1, FILE_NAME, 332);
	p->unk0x28 = (DWORD*) FUN_0041c028(a * sizeof(DWORD), 1, FILE_NAME, 333);
	p->unk0x0c = new (FILE_NAME, 335) cUnk40f790(a, 0, D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
	p->unk0x10 = new (FILE_NAME, 336) cUnk40f790(a * 4, 0, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2);
	p->unk0x14 = new (FILE_NAME, 337) cUnk40f790(a, 0, D3DFVF_XYZB1 | D3DFVF_DIFFUSE);
	p->unk0x18 = FUN_0041c028(a * 16, 1, FILE_NAME, 339);
	p->unk0x1c = (unsigned short*) FUN_0041c028(a * 6 * sizeof(unsigned short), 1, FILE_NAME, 340);
	p->unk0x20 = FUN_0041c028(a * 12, 1, FILE_NAME, 341);
	p->unk0x24 = FUN_0041c028(a * 4, 1, FILE_NAME, 342);
	for (i = 0; i < a; i++) {
		p->unk0x1c[i * 6] = i * 4;
		p->unk0x1c[i * 6 + 1] = i * 4 + 1;
		p->unk0x1c[i * 6 + 2] = i * 4 + 2;
		p->unk0x1c[i * 6 + 3] = i * 4;
		p->unk0x1c[i * 6 + 4] = i * 4 + 2;
		p->unk0x1c[i * 6 + 5] = i * 4 + 3;
		p->unk0x2c[i] = 1.0f;
	}
	p->unk0x04 = a;
	p->unk0x00 = a * 6;
	return 0;
}

// FUNCTION: ISLAND2 0x008681d0
struct Vector3* FUN_008681d0(int a)
{
	return g_unk0x05de1c4c->unk0x08;
}

// Compares two vertices for qsort: the farther one comes first.
// FUNCTION: ISLAND2 0x008681e0
int FUN_008681e0(unsigned short* a, unsigned short* b)
{
	float z1;
	float z2;
	struct sUnk008669f0* vertices;

	g_unk0x05d51c28++;
	vertices = (struct sUnk008669f0*) g_unk0x05d51c1c->unk0x10->unk0x0c;
	z2 = vertices[*b].unk0x00.z;
	z1 = vertices[*a].unk0x00.z;
	if (z2 < z1)
		return -1;
	if (z1 < z2)
		return 1;
	return 0;
}

// Draws the sprites.
// FUNCTION: ISLAND2 0x00868240
void FUN_00868240(int a, int b)
{
	int fog;
	int last;
	int n;
	DWORD factor;
	int count;
	int kind;
	int visible = UNSET_INT;
	int i;

	if (!g_unk0x00979c98) {
		fog = FUN_00407df0();
		if (FUN_00407df0())
			FUN_00407db0(0);
		last = NOT_SET;
		g_unk0x05d51c1c = g_unk0x05de1c4c;
		g_unk0x0097a0f8.FUN_0040def0(0, 0);
		g_unk0x05d51c1c->unk0x0c->FUN_0040f8d0();
		g_unk0x05d51c1c->unk0x10->FUN_0040f8d0();
		n = 0;
		factor = FUN_004080a0(0);
		for (i = 0; i < b; i++) {
			count = (int) g_unk0x05d51c30[n].unk0x20;
			if (count) {
				kind = (int) g_unk0x05d51c30[n].unk0x1c;
				if (kind != last) {
					last = kind;
					switch (kind) {
					case 0:
						if (g_unk0x0097633c[6]) {
							FUN_00407ba0(6);
							FUN_004080a0(factor);
							visible = 1;
						} else
							visible = 0;
						break;
					case 1:
						if (g_unk0x0097633c[6]) {
							FUN_00407ba0(7);
							FUN_004080a0(0xff000000);
							visible = 1;
						} else
							visible = 0;
						break;
					case 2:
						if (g_unk0x0097633c[6]) {
							FUN_00407ba0(3);
							visible = 1;
						} else
							visible = 0;
						break;
					}
				}
				if (visible)
					FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX2, &g_unk0x05d51c30[n], count, g_unk0x009704e0, (count - 2) * 3, 0));
				n += count;
			} else
				n++;
		}
		FUN_004080a0(factor);
		FUN_00407db0(fog);
		FUN_00407ba0(3);
	}
}

// Sorts positions, the nearest first.
// FUNCTION: ISLAND2 0x00868400
void FUN_00868400(struct Vector3* a, int b)
{
	struct Vector3 temp;
	int swapped = 0;
	int i = 0;
	int j = b - 2;

	if (b > 1) {
		while (i < j) {
			while (i < j && a[i].z < a[b - 1].z)
				i++;
			while (i < j && a[j].z > a[b - 1].z)
				j--;
			if (i < j) {
				swapped = 1;
				SWAP(temp, a[i], a[j])
			}
		}
		if (swapped) {
			SWAP(temp, a[i], a[b - 1])
		}
		FUN_00868400(a, i + 1);
		FUN_00868400(&a[j + 1], b - i - 1);
	}
}

// Puts the first, the middle and the last point in order, and the middle one before the last.
// FUNCTION: ISLAND2 0x00868560
void FUN_00868560(struct sUnk00868de0* a, int b, int c, struct sUnk00868de0* d)
{
	struct sUnk00868de0 temp;
	int middle = (b + c) / 2;

	if (a[b].unk0x08 > a[middle].unk0x08) {
		SWAP(temp, a[b], a[middle])
	}
	if (a[b].unk0x08 > a[c].unk0x08) {
		SWAP(temp, a[b], a[c])
	}
	if (a[middle].unk0x08 > a[c].unk0x08) {
		SWAP(temp, a[middle], a[c])
	}
	*d = a[middle];
	SWAP(temp, a[middle], a[c - 1])
}

// Sorts the points on the screen and their numbers.
// FUNCTION: ISLAND2 0x008686f0
void FUN_008686f0(int a, int b)
{
	struct sUnk00868de0 point;
	int number;
	float pivot;
	int middle;
	int i;
	int j;

	if (b - a <= 0)
		return;
	if (b - a == 1) {
		if (g_unk0x05d51c10[a].unk0x0c > g_unk0x05d51c10[b].unk0x0c) {
			SWAP_POINTS(a, b)
		}
		return;
	}
	if (b - a >= 10) {
		middle = (a + b) / 2;
		if (g_unk0x05d51c10[a].unk0x0c > g_unk0x05d51c10[middle].unk0x0c) {
			SWAP_POINTS(a, middle)
		}
		if (g_unk0x05d51c10[a].unk0x0c > g_unk0x05d51c10[b].unk0x0c) {
			SWAP_POINTS(a, b)
		}
		if (g_unk0x05d51c10[middle].unk0x0c > g_unk0x05d51c10[b].unk0x0c) {
			SWAP_POINTS(middle, b)
		}
		pivot = g_unk0x05d51c10[middle].unk0x0c;
		SWAP_POINTS(middle, b - 1)
		i = a;
		j = b - 1;
		do {
			do
				i++;
			while (g_unk0x05d51c10[i].unk0x0c < pivot);
			do
				j--;
			while (g_unk0x05d51c10[j].unk0x0c > pivot);
			SWAP_POINTS(i, j)
		} while (j > i);
		SWAP_POINTS(i, j)
		SWAP_POINTS(i, b - 1)
		FUN_008686f0(a, i - 1);
		FUN_008686f0(i + 1, b);
	} else {
		for (i = a + 1; i <= b; i++) {
			if (g_unk0x05d51c10[a].unk0x0c > g_unk0x05d51c10[i].unk0x0c) {
				SWAP_POINTS(i, a)
			}
		}
		for (i = a + 1; i <= b; i++) {
			j = i;
			point = g_unk0x05d51c10[i];
			number = g_unk0x05d51c24[i];
			while (point.unk0x0c < g_unk0x05d51c10[j - 1].unk0x0c) {
				g_unk0x05d51c10[j] = g_unk0x05d51c10[j - 1];
				g_unk0x05d51c24[j] = g_unk0x05d51c24[j - 1];
				j--;
			}
			g_unk0x05d51c10[j] = point;
			g_unk0x05d51c24[j] = number;
		}
	}
}

// FUNCTION: ISLAND2 0x00868dc0
void FUN_00868dc0(int a, int b)
{
	FUN_008686f0(a, b);
}

// Takes the particles that are in view and gives their places on the screen, sorted.
// FUNCTION: ISLAND2 0x00868de0
struct sUnk00868de0* FUN_00868de0(struct sUnk05d2d140* a)
{
	struct sUnk05de1c4c* p = g_unk0x05de1c4c;
	struct Vector3* position = p->unk0x08;
	struct Vector3 screen;
	struct Vector3* visible;
	struct sUnk00868de0* points;
	float w;
	int n;
	int i;

	FUN_0040a8f0(g_unk0x00976078->ComputeSphereVisibility((LPD3DVECTOR) position, a->unk0x14, *a->unk0x0c, 0, p->unk0x28));
	n = 0;
	visible = (struct Vector3*) p->unk0x14->FUN_0040f8a0(DDLOCK_READONLY);
	points = (struct sUnk00868de0*) p->unk0x0c->FUN_0040f8a0(DDLOCK_READONLY);
	for (i = 0; i < *a->unk0x0c; i++) {
		if ((p->unk0x28[i] & 0xf) == p->unk0x28[i]) {
			visible[n] = position[i];
			a->unk0x10[n] = i;
			FUN_004112e0(&screen, &visible[n], &w);
			points[n].unk0x00 = screen.x;
			points[n].unk0x04 = screen.y;
			points[n].unk0x08 = screen.z;
			points[n].unk0x0c = w;
			n++;
		}
	}
	p->unk0x14->FUN_0040f8d0();
	g_unk0x05d51c10 = points;
	*a->unk0x0c = n;
	*a->unk0x04 = g_unk0x05d51c30;
	g_unk0x05d51c24 = a->unk0x10;
	FUN_00868dc0(0, n - 1);
	return g_unk0x05d51c10;
}
