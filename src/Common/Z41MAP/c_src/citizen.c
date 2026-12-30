#include <math.h>
#include <string.h>

#include "Common/Z41MAP/c_hdrs/citizen.h"
#include "Common/Z41MAP/c_hdrs/unk0070ed00.h"
#include "FileLayout.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z41MAP\\c_src\\citizen.c"

struct sUnk0041af55 g_unk0x00909f20 = {FUN_0070f8cc, FUN_0070fed0, FUN_007100f5, FUN_0070feea, FUN_00710004, FUN_0070ffdf};
struct sUnk00909f38 g_unk0x00909f38[6] = {
	{0, 0, {-8.0f, 0.0f, 6.5f}},
	{0, 0, {-1.9f, 0.0f, 6.5f}},
	{0, 0, {0.5f, 0.0f, 6.5f}},
	{0, 0, {4.1f, 0.0f, 6.5f}},
	{0, 0, {16.5f, 0.0f, 6.5f}},
	{0, 0, {16.5f, 0.0f, 6.5f}},
};
struct Vector3 g_unk0x00909fb0 = {0.0f, 0.0f, 2.0f};
int g_unk0x05d50324;

// FUNCTION: ISLAND2 0x0070f5b0
void FUN_0070f5b0()
{
	int i;

	g_unk0x05d50324 = 0;
	for (i = 0; i < 5; i++) {
		g_unk0x00909f38[i].unk0x00 = 0;
		g_unk0x00909f38[i].unk0x04 = NULL;
	}
}

// FUNCTION: ISLAND2 0x0070f603
int FUN_0070f603()
{
	struct sUnk0070f8cc* pNode;
	int hit;

	hit = 0;
	if (g_unk0x00909f38[2].unk0x00) {
		pNode = (struct sUnk0070f8cc*) FUN_0086d629(g_unk0x00909f38[2].unk0x04->unk0x5c);
		if (pNode && pNode->unk0x18 == 2) {
			pNode->unk0x18 = 3;
			hit = 1;
		}
	}
	return hit;
}

// FUNCTION: ISLAND2 0x0070f66c
void FUN_0070f66c()
{
	struct sUnk0070f8cc* pNode;
	struct sUnk00401b8e* pCitizen;

	if (g_unk0x00909f38[1].unk0x00) {
		pCitizen = g_unk0x00909f38[1].unk0x04;
		pNode = (struct sUnk0070f8cc*) FUN_0086d629(pCitizen->unk0x5c);
		if (pNode) {
			g_unk0x00909f38[pNode->unk0x1c].unk0x00 = 0;
			g_unk0x00909f38[pNode->unk0x1c].unk0x04 = NULL;
			FUN_0070f71e(pCitizen, pNode, 0);
			g_unk0x00909f38[pNode->unk0x1c].unk0x00 = 1;
			g_unk0x00909f38[pNode->unk0x1c].unk0x04 = pCitizen;
		}
	}
}

// FUNCTION: ISLAND2 0x0070f714
int FUN_0070f714()
{
	return g_unk0x00909f38[1].unk0x00;
}

// FUNCTION: ISLAND2 0x0070f71e
void FUN_0070f71e(struct sUnk00401b8e* a, struct sUnk0070f8cc* b, int c)
{
	int anim;

	if (b->unk0x1c != c) {
		b->unk0x2c = 0.0f;
		b->unk0x3c.x = a->unk0x0c.x;
		b->unk0x3c.y = a->unk0x0c.y;
		b->unk0x3c.z = a->unk0x0c.z;
		b->unk0x48 = g_unk0x00909f38[c].unk0x08;
		b->unk0x30.x = b->unk0x48.x - b->unk0x3c.x;
		b->unk0x30.y = b->unk0x48.y - b->unk0x3c.y;
		b->unk0x30.z = b->unk0x48.z - b->unk0x3c.z;
		b->unk0x28 = (float) sqrt(b->unk0x30.x * b->unk0x30.x + b->unk0x30.y * b->unk0x30.y + b->unk0x30.z * b->unk0x30.z) / 0.12f;
		b->unk0x28 = (int) (b->unk0x28 + 0.85f);
		b->unk0x2c = 0.0f;
		b->unk0x1c = c;
		b->unk0x18 = 1;
		anim = b->unk0x24->unk0x10;
		if (anim != FUN_0042332b(a->unk0x08))
			FUN_004232a3(a->unk0x08, anim, 0.0f);
	}
}

// FUNCTION: ISLAND2 0x0070f88f
int FUN_0070f88f(int a)
{
	int slot;

	slot = -1;
	if (a != 1) {
		a--;
		if (!g_unk0x00909f38[a].unk0x00)
			slot = a;
	}
	return slot;
}

// FUNCTION: ISLAND2 0x0070f8cc
int FUN_0070f8cc(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0070f8cc* pThis = (struct sUnk0070f8cc*) b;
	int ended;
	int slot;

	switch (pThis->unk0x18) {
	case 0:
		a->unk0x60 &= ~2;
		slot = FUN_0070f88f(pThis->unk0x1c);
		if (slot != -1 && !g_unk0x00909f38[slot].unk0x00) {
			g_unk0x00909f38[slot].unk0x00 = 1;
			g_unk0x00909f38[slot].unk0x04 = a;
			pThis->unk0x1c = 4;
			a->unk0x0c.x = g_unk0x00909f38[4].unk0x08.x;
			a->unk0x0c.y = g_unk0x00909f38[4].unk0x08.y;
			a->unk0x0c.z = g_unk0x00909f38[4].unk0x08.z;
			a->unk0x60 |= 2;
			FUN_0070f71e(a, pThis, slot);
		}
		break;
	case 2:
		ended = FUN_0042336a(a->unk0x08, pThis->unk0x20);
		if (g_unk0x05d50324) {
			pThis->unk0x18 = 5;
			FUN_004232a3(a->unk0x08, pThis->unk0x24->unk0x08, 0.0f);
		}
		else if (pThis->unk0x1c != 1) {
			slot = FUN_0070f88f(pThis->unk0x1c);
			if (slot != -1) {
				g_unk0x00909f38[pThis->unk0x1c].unk0x00 = 0;
				g_unk0x00909f38[pThis->unk0x1c].unk0x04 = NULL;
				FUN_0070f71e(a, pThis, slot);
				g_unk0x00909f38[pThis->unk0x1c].unk0x00 = 1;
				g_unk0x00909f38[pThis->unk0x1c].unk0x04 = a;
			}
		}
		break;
	case 1:
		ended = FUN_0042336a(a->unk0x08, pThis->unk0x20);
		pThis->unk0x2c += PER_FRAME(1.0f);
		if (pThis->unk0x2c > pThis->unk0x28) {
			if (!pThis->unk0x1c) {
				pThis->unk0x18 = 6;
				a->unk0x60 &= ~2;
			}
			else {
				slot = FUN_0070f88f(pThis->unk0x1c);
				if (slot != -1) {
					g_unk0x00909f38[pThis->unk0x1c].unk0x00 = 0;
					g_unk0x00909f38[pThis->unk0x1c].unk0x04 = NULL;
					FUN_0070f71e(a, pThis, slot);
					g_unk0x00909f38[pThis->unk0x1c].unk0x00 = 1;
					g_unk0x00909f38[pThis->unk0x1c].unk0x04 = a;
				}
				else {
					pThis->unk0x18 = 2;
					a->unk0x0c.x = pThis->unk0x48.x;
					a->unk0x0c.y = pThis->unk0x48.y;
					a->unk0x0c.z = pThis->unk0x48.z;
					a->unk0x50 = PI;
					FUN_004232a3(a->unk0x08, pThis->unk0x24->unk0x04, 0.0f);
					FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
				}
			}
		}
		else {
			float along = DIVIDED(pThis->unk0x2c, pThis->unk0x28);

			a->unk0x0c.x = SCALED(pThis->unk0x30.x, along) + pThis->unk0x3c.x;
			a->unk0x0c.y = SCALED(pThis->unk0x30.y, along) + pThis->unk0x3c.y;
			a->unk0x0c.z = SCALED(pThis->unk0x30.z, along) + pThis->unk0x3c.z;
			a->unk0x50 = atan2(-pThis->unk0x30.x, -pThis->unk0x30.z);
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		}
		break;
	case 3:
		FUN_004232a3(a->unk0x08, pThis->unk0x24->unk0x0c, 0.0f);
		a->unk0x0c.y += 2.0f;
		pThis->unk0x18 = 4;
		g_unk0x05d50324++;
		break;
	case 5:
		if (!g_unk0x05d50324) {
			pThis->unk0x18 = 2;
			a->unk0x50 = PI;
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
			FUN_004232a3(a->unk0x08, pThis->unk0x24->unk0x04, 0.0f);
		}
		else {
			struct Vector3 pos;

			pos.x = g_unk0x00909f38[2].unk0x04->unk0x0c.x - a->unk0x0c.x;
			pos.y = g_unk0x00909f38[2].unk0x04->unk0x0c.y - a->unk0x0c.y;
			pos.z = g_unk0x00909f38[2].unk0x04->unk0x0c.z - a->unk0x0c.z;
			a->unk0x50 = atan2(pos.x, pos.z);
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		}
		break;
	case 4:
		ended = FUN_0042336a(a->unk0x08, pThis->unk0x20);
		a->unk0x0c.y += 0.024f;
		a->unk0x0c.z += 0.24f;
		a->unk0x4c += 0.1f;
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		if (a->unk0x4c > 6 * PI) {
			a->unk0x60 &= ~2;
			pThis->unk0x18 = 0;
			g_unk0x00909f38[pThis->unk0x1c].unk0x00 = 0;
			g_unk0x00909f38[pThis->unk0x1c].unk0x04 = NULL;
			pThis->unk0x1c = 4;
			a->unk0x4c = 0.0f;
			g_unk0x05d50324--;
		}
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0070fed0
int FUN_0070fed0(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0070f8cc* pThis = (struct sUnk0070f8cc*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0070feea
int FUN_0070feea(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0070f8cc* pThis = (struct sUnk0070f8cc*) b;
	struct Vector3 pos;
	struct Vector3 dir;

	if (a == &g_unk0x00975e44[7]) {
		COPY_POSITION(dir, a);
		pos.x = dir.x + g_unk0x00909fb0.x;
		pos.y = dir.y + g_unk0x00909fb0.y;
		pos.z = dir.z + g_unk0x00909fb0.z;
		COPY_VECTOR(a->unk0x0c, pos);
		FUN_0042b080(a, b, c, d);
		COPY_VECTOR(a->unk0x0c, dir);
	}
	else
		FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved0070f8cc[] = {
	FILE_PART(0x18, struct sUnk0070f8cc, unk0x18),
	FILE_POINTER(0x24, struct sUnk0070f8cc, unk0x24)
};

// FUNCTION: ISLAND2 0x0070ffdf
int FUN_0070ffdf(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0070f8cc* pThis = (struct sUnk0070f8cc*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x54, saved0070f8cc, PART_COUNT(saved0070f8cc));
}

// FUNCTION: ISLAND2 0x00710004
int FUN_00710004(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0070f8cc* pThis = (struct sUnk0070f8cc*) a;

	LoadLayout(pThis, b, 0x54, saved0070f8cc, PART_COUNT(saved0070f8cc));
	return 1;
}

// FUNCTION: ISLAND2 0x0071003d
struct sUnk0041abfe* FUN_0071003d(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0071003d* pData = (struct sUnk0071003d*) b;
	struct sUnk0070f8cc* pThis;

	if (!c) {
		pThis = (struct sUnk0070f8cc*) FUN_0041c028(sizeof(struct sUnk0070f8cc), 1, FILE_NAME, 516);
		pThis->unk0x00.unk0x04 = &g_unk0x00909f20;
	}
	else
		pThis = (struct sUnk0070f8cc*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	pThis->unk0x1c = 4;
	FUN_004232a3(a->unk0x08, 0, 0.0f);
	pThis->unk0x20 = pData->unk0x00;
	pThis->unk0x24 = pData->unk0x04;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007100f5
int FUN_007100f5(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0070f8cc* pThis = (struct sUnk0070f8cc*) b;

	FUN_0041c050(b);
	return 1;
}
