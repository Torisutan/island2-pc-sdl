#include <string.h>

#include "Common/z22bip/c_hdrs/prop.h"
#include "FileLayout.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\prop.c"

struct sUnk0041af55 g_unk0x0090d280 = {FUN_00721ad0, FUN_00721be7, FUN_00721d97, FUN_00721c01, FUN_00721ca9, FUN_00721c84};
struct sUnk0041af55 g_unk0x0090d298 = {FUN_00721dc7, FUN_00721dff, FUN_00721f40, FUN_00721e19, FUN_00721e7a, FUN_00721e55};
struct sUnk0041af55 g_unk0x0090d2b0 = {FUN_00721f70, FUN_00721fa8, FUN_007220e9, FUN_00721fc2, FUN_00722023, FUN_00721ffe};
struct sUnk0041af55 g_unk0x0090d2c8 = {FUN_00722119, FUN_00722151, FUN_007222bd, FUN_0072216b, FUN_007221cc, FUN_007221a7};

// FUNCTION: ISLAND2 0x00721ad0
int FUN_00721ad0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00721ad0* pThis = (struct sUnk00721ad0*) b;
	int i;
	struct Matrix4 mat;

	for (i = 0; i < pThis->unk0x18; i++) {
		FUN_004221e4(&mat, pThis->unk0x1c[i].x, pThis->unk0x1c[i].y, pThis->unk0x1c[i].z, pThis->unk0x20[i].x, pThis->unk0x20[i].y, pThis->unk0x20[i].z);
		FUN_004225e5(&pThis->unk0x24[i], &pThis->unk0x28[i]->unk0x0c, &mat);
		pThis->unk0x1c[i].z += 0.8f;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00721be7
int FUN_00721be7(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00721ad0* pThis = (struct sUnk00721ad0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00721c01
int FUN_00721c01(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00721ad0* pThis = (struct sUnk00721ad0*) b;
	int i;

	for (i = 0; i < pThis->unk0x18; i++) {
		a->unk0x0c = pThis->unk0x24[i];
		FUN_0042b080(a, b, c, d);
	}
	return 1;
}

static const struct FilePart saved00721ad0[] = {
	FILE_PART(0x18, struct sUnk00721ad0, unk0x18),
	FILE_POINTER(0x1c, struct sUnk00721ad0, unk0x1c),
	FILE_POINTER(0x20, struct sUnk00721ad0, unk0x20),
	FILE_POINTER(0x24, struct sUnk00721ad0, unk0x24),
	FILE_POINTER(0x28, struct sUnk00721ad0, unk0x28)
};

// FUNCTION: ISLAND2 0x00721c84
int FUN_00721c84(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00721ad0* pThis = (struct sUnk00721ad0*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x2c, saved00721ad0, PART_COUNT(saved00721ad0));
}

// FUNCTION: ISLAND2 0x00721ca9
int FUN_00721ca9(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00721ad0* pThis = (struct sUnk00721ad0*) a;

	LoadLayout(pThis, b, 0x2c, saved00721ad0, PART_COUNT(saved00721ad0));
	return 1;
}

// FUNCTION: ISLAND2 0x00721ce2
struct sUnk0041abfe* FUN_00721ce2(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00721ce2* pData = (struct sUnk00721ce2*) b;
	struct sUnk00721ad0* pThis;

	if (!c) {
		pThis = (struct sUnk00721ad0*) FUN_0041c028(sizeof(struct sUnk00721ad0), 1, FILE_NAME, 225);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d280;
	}
	else
		pThis = (struct sUnk00721ad0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x1c = pData->unk0x04;
	pThis->unk0x20 = pData->unk0x08;
	pThis->unk0x28 = pData->unk0x0c;
	pThis->unk0x18 = pData->unk0x00;
	pThis->unk0x24 = pData->unk0x10;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00721d97
int FUN_00721d97(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00721ad0* pThis = (struct sUnk00721ad0*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00721dc7
int FUN_00721dc7(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00721dc7* pThis = (struct sUnk00721dc7*) b;

	FUN_0042336a(a->unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x00721dff
int FUN_00721dff(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00721dc7* pThis = (struct sUnk00721dc7*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00721e19
int FUN_00721e19(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00721dc7* pThis = (struct sUnk00721dc7*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00721e55
int FUN_00721e55(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00721dc7* pThis = (struct sUnk00721dc7*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x00721e7a
int FUN_00721e7a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00721dc7* pThis = (struct sUnk00721dc7*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x00721eb3
struct sUnk0041abfe* FUN_00721eb3(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00721dc7* pThis;

	if (!c) {
		pThis = (struct sUnk00721dc7*) FUN_0041c028(sizeof(struct sUnk00721dc7), 1, FILE_NAME, 483);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d298;
	}
	else
		pThis = (struct sUnk00721dc7*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004232a3(a->unk0x08, 1, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00721f40
int FUN_00721f40(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00721dc7* pThis = (struct sUnk00721dc7*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00721f70
int FUN_00721f70(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00721f70* pThis = (struct sUnk00721f70*) b;

	FUN_0042336a(a->unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x00721fa8
int FUN_00721fa8(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00721f70* pThis = (struct sUnk00721f70*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00721fc2
int FUN_00721fc2(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00721f70* pThis = (struct sUnk00721f70*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00721ffe
int FUN_00721ffe(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00721f70* pThis = (struct sUnk00721f70*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x00722023
int FUN_00722023(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00721f70* pThis = (struct sUnk00721f70*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x0072205c
struct sUnk0041abfe* FUN_0072205c(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00721f70* pThis;

	if (!c) {
		pThis = (struct sUnk00721f70*) FUN_0041c028(sizeof(struct sUnk00721f70), 1, FILE_NAME, 740);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d2b0;
	}
	else
		pThis = (struct sUnk00721f70*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004232a3(a->unk0x08, 3, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007220e9
int FUN_007220e9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00721f70* pThis = (struct sUnk00721f70*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00722119
int FUN_00722119(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00722119* pThis = (struct sUnk00722119*) b;

	FUN_0042336a(a->unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x00722151
int FUN_00722151(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00722119* pThis = (struct sUnk00722119*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0072216b
int FUN_0072216b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00722119* pThis = (struct sUnk00722119*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007221a7
int FUN_007221a7(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00722119* pThis = (struct sUnk00722119*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk00722119, unk0x18);
}

// FUNCTION: ISLAND2 0x007221cc
int FUN_007221cc(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00722119* pThis = (struct sUnk00722119*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk00722119, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00722205
struct sUnk0041abfe* FUN_00722205(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00722205* pData = (struct sUnk00722205*) b;
	struct sUnk00722119* pThis;

	if (!c) {
		pThis = (struct sUnk00722119*) FUN_0041c028(sizeof(struct sUnk00722119), 1, FILE_NAME, 998);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d2c8;
	}
	else
		pThis = (struct sUnk00722119*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = pData->unk0x00;
	FUN_004232a3(a->unk0x08, pThis->unk0x18, 0.0f);
	a->unk0x00[0] = 'X';
	a->unk0x00[1] = 'X';
	a->unk0x00[2] = 'X';
	a->unk0x00[3] = 'X';
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007222bd
int FUN_007222bd(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00722119* pThis = (struct sUnk00722119*) b;

	FUN_0041c050(b);
	return 1;
}
