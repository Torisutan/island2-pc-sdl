#include <string.h>

#include "Common/Z21FSH/c_hdrs/Shoal.h"
#include "Common/Z21FSH/c_hdrs/unk0081b930.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00401a20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "vectormaths.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z21FSH\\c_src\\Shoal.c"

struct sUnk0041af55 g_unk0x00949bc8 = {FUN_0080b8dc, FUN_0080b9a3, FUN_0080bf9d, FUN_0080b9bd, FUN_0080bb2b, FUN_0080bb06};

// Moves along the points: it waits at one, and then goes to the next.
// FUNCTION: ISLAND2 0x0080b680
void FUN_0080b680(struct sUnk0080b680* a)
{
	struct Vector3 step;

	if (a->unk0x08 == 0) {
		a->unk0x10 -= PER_FRAME(1.0f);
		if (a->unk0x10 <= 0.0f) {
			a->unk0x08 = 1;
			a->unk0x00 = a->unk0x04;
			a->unk0x04++;
			if (a->unk0x04 >= a->unk0x0c)
				a->unk0x04 = 0;
			a->unk0x20.x = a->unk0x1c[a->unk0x04].x - a->unk0x1c[a->unk0x00].x;
			a->unk0x20.y = a->unk0x1c[a->unk0x04].y - a->unk0x1c[a->unk0x00].y;
			a->unk0x20.z = a->unk0x1c[a->unk0x04].z - a->unk0x1c[a->unk0x00].z;
			SCALE_VECTOR(a->unk0x20, a->unk0x18);
			a->unk0x10 = a->unk0x14;
		}
	}
	else {
		a->unk0x10 -= PER_FRAME(1.0f);
		if (a->unk0x10 <= 0.0f) {
			a->unk0x08 = 0;
			a->unk0x10 = a->unk0x14;
		}
		else {
			step.x = PER_FRAME(1.0f) * a->unk0x20.x;
			step.y = PER_FRAME(1.0f) * a->unk0x20.y;
			step.z = PER_FRAME(1.0f) * a->unk0x20.z;
			a->unk0x2c.x += step.x;
			a->unk0x2c.y += step.y;
			a->unk0x2c.z += step.z;
		}
	}
}

// FUNCTION: ISLAND2 0x0080b88e
void FUN_0080b88e(struct sUnk0081bd1e* a)
{
	a->unk0x58 = FUN_004209ae(8.0f) / 50.0f;
	a->unk0x60 = FUN_004209ae(8.0f) / 50.0f + 0.1f;
	a->unk0x68 = 0.2f;
}

// FUNCTION: ISLAND2 0x0080b8dc
int FUN_0080b8dc(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0080bb64* pThis = (struct sUnk0080bb64*) b;
	int i;
	struct Vector3 vec = {0.0f, 1.0f, 0.0f};
	float dist = 99999.0f;
	int best = 0;
	struct sUnk0081bd1e* pSwim;

	FUN_0080b680(&pThis->unk0x18);
	for (i = 0; i < pThis->unk0x54; i++) {
		pSwim = &pThis->unk0x60[i];
		FUN_0081bd1e(pSwim, &pThis->unk0x18, a, &pThis->unk0x5c[i]);
	}
	return 2;
}

// FUNCTION: ISLAND2 0x0080b9a3
int FUN_0080b9a3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080bb64* pThis = (struct sUnk0080bb64*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0080b9bd
int FUN_0080b9bd(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0080bb64* pThis = (struct sUnk0080bb64*) b;
	struct Matrix4 matrix = {
		{{{0.5f, 0.0f, 0.0f, 0.0f},
		{0.0f, 0.5f, 0.0f, 0.0f},
		{0.0f, 0.0f, 0.5f, 0.0f},
		{0.0f, 0.0f, 0.0f, 1.0f}}}
	};
	int i;
	struct sUnk0081bd1e* item;
	struct Matrix4 mtx;

	FUN_0081b930();
	for (i = 0; i < pThis->unk0x54; i++) {
		item = &pThis->unk0x60[i];
		FUN_004225e5(&mtx, &pThis->unk0x5c[i], &matrix);
		FUN_00426140(item->unk0x74, &mtx, item->unk0x78, 0);
	}
	FUN_0042b080(a, b, c, d);
	return 2;
}

static const struct FilePart saved0080bb64[] = {
	FILE_PART(0x18, struct sUnk0080bb64, unk0x18),
	FILE_POINTER(0x34, struct sUnk0080bb64, unk0x18.unk0x1c),
	FILE_POINTER(0x5c, struct sUnk0080bb64, unk0x5c),
	FILE_POINTER(0x60, struct sUnk0080bb64, unk0x60)
};

// FUNCTION: ISLAND2 0x0080bb06
int FUN_0080bb06(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0080bb64* pThis = (struct sUnk0080bb64*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x68, saved0080bb64, PART_COUNT(saved0080bb64));
}

// FUNCTION: ISLAND2 0x0080bb2b
int FUN_0080bb2b(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0080bb64* pThis = (struct sUnk0080bb64*) a;

	LoadLayout(pThis, b, 0x68, saved0080bb64, PART_COUNT(saved0080bb64));
	return 1;
}

// FUNCTION: ISLAND2 0x0080bb64
struct sUnk0041abfe* FUN_0080bb64(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0080bb64B* pData = (struct sUnk0080bb64B*) b;
	int i;
	int type;
	struct sUnk0081bd1e* pSwim;
	struct sUnk0080bb64* pThis;

	if (!c) {
		pThis = (struct sUnk0080bb64*) FUN_0041c028(sizeof(struct sUnk0080bb64), 1, FILE_NAME, 424);
		pThis->unk0x00.unk0x04 = &g_unk0x00949bc8;
		pThis->unk0x60 = (struct sUnk0081bd1e*) FUN_0041c028(pData->unk0x00 * sizeof(struct sUnk0081bd1e), 1, FILE_NAME, 426);
		pThis->unk0x5c = (struct Matrix4*) FUN_0041c028(pData->unk0x00 * sizeof(struct Matrix4), 1, FILE_NAME, 427);
		for (i = 0; i < pData->unk0x00; i++)
			FUN_00422878(&pThis->unk0x5c[i]);
	}
	else
		pThis = (struct sUnk0080bb64*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x54 = pData->unk0x00;
	pThis->unk0x58 = pData->unk0x04;
	for (i = 0; i < pThis->unk0x58; i++)
		pData->unk0x08[i]->unk0x60 &= ~2;
	pThis->unk0x64 = 0;
	pThis->unk0x18.unk0x00 = 0;
	pThis->unk0x18.unk0x04 = 0;
	pThis->unk0x18.unk0x14 = 150.0f;
	pThis->unk0x18.unk0x18 = INVERSE(pThis->unk0x18.unk0x14);
	pThis->unk0x18.unk0x10 = pThis->unk0x18.unk0x14;
	pThis->unk0x18.unk0x08 = 0;
	pThis->unk0x18.unk0x1c = pData->unk0x10;
	pThis->unk0x18.unk0x0c = pData->unk0x0c;
	pThis->unk0x18.unk0x2c = *pThis->unk0x18.unk0x1c;
	for (i = 0; i < pThis->unk0x54; i++) {
		pSwim = &pThis->unk0x60[i];
		pSwim->unk0x84 = 0;
		pSwim->unk0xbc = 0;
		pSwim->unk0x7c = &pThis->unk0x5c[i];
		pSwim->unk0x00.x = pThis->unk0x18.unk0x2c.x + FUN_004209ae(16.0f);
		pSwim->unk0x00.y = pThis->unk0x18.unk0x2c.y;
		pSwim->unk0x00.z = pThis->unk0x18.unk0x2c.z + FUN_004209ae(16.0f);
		pSwim->unk0x0c.x = pSwim->unk0x0c.y = pSwim->unk0x0c.z = 0.0f;
		pSwim->unk0x18.x = pSwim->unk0x18.y = pSwim->unk0x18.z = 0.0f;
		pSwim->unk0x54 = FUN_004209ae(PI);
		pSwim->unk0x98 = i;
		if (pSwim->unk0x98 < 2.0f)
			pSwim->unk0x98 = 2.0f;
		if (pSwim->unk0x98 > 17.0f)
			pSwim->unk0x98 = 17.0f;
		pSwim->unk0x9c = pSwim->unk0x98;
		if (pSwim->unk0x98 < 6.0f)
			type = 0;
		else if (pSwim->unk0x98 < 13.0f)
			type = 1;
		else
			type = 2;
		pSwim->unk0x74 = FUN_00426100(pData->unk0x08[type]->unk0x04, 0);
		pSwim->unk0x78 = FUN_00426120(pData->unk0x08[type]->unk0x04, 0);
		pSwim->unk0xb4 = 0;
		FUN_0080b88e(pSwim);
		if (pSwim->unk0x00.y > 0.0f)
			pSwim->unk0x00.y = 0.0f;
		pSwim->unk0x5c = FUN_004209ae(20.0f);
		pSwim->unk0xb8 = 0;
		pSwim->unk0xa0 = 0.0f;
		pSwim->unk0xa8 = 8.0f;
		pSwim->unk0xac = 8.0f;
	}
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0080bf9d
int FUN_0080bf9d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080bb64* pThis = (struct sUnk0080bb64*) b;

	FUN_0041c050(pThis->unk0x60);
	FUN_0041c050(pThis->unk0x5c);
	FUN_0041c050(b);
	return 1;
}
