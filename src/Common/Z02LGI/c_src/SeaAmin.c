#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/SeaAmin.h"
#include "GSMS_MI.h"
#include "SDMem2.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\SeaAmin.c"

struct sUnk0041af55 g_unk0x008a9190 = {FUN_00456fc0, FUN_00456fda, FUN_00457258, FUN_00456ffe, FUN_00457139, FUN_00457114};

// FUNCTION: ISLAND2 0x00456fc0
int FUN_00456fc0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00456ffe* pThis = (struct sUnk00456ffe*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00456fda
int FUN_00456fda(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00456ffe* pThis = (struct sUnk00456ffe*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00456ff4
int FUN_00456ff4()
{
	return 0x61;
}

// FUNCTION: ISLAND2 0x00456ffe
int FUN_00456ffe(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00456ffe* pNode = (struct sUnk00456ffe*) b;
	float addU = 0.0f;
	float addV;
	void* materials;
	void* geom;
	void* pDevice;

	addV = (float) (sin(pNode->unk0x18) * 0.003f);
	if (addV < 0.0f)
		pNode->unk0x18 += DEGREES(1);
	else
		pNode->unk0x18 += DEGREES(3);
	pNode->unk0x20 = pNode->unk0x1c;
	pNode->unk0x1c += 0.01f;
	FUN_00425b80(a->unk0x04, 0, &addU, &addV);
	materials = FUN_00426100(a->unk0x04, 0);
	geom = FUN_00426120(a->unk0x04, 0);
	pDevice = FUN_0042b1b0();
	FUN_00426140(materials, &a->unk0x0c, geom, 3);
	return 1;
}

// FUNCTION: ISLAND2 0x00457114
int FUN_00457114(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00456ffe* pThis = (struct sUnk00456ffe*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk00456ffe, unk0x18);
}

// FUNCTION: ISLAND2 0x00457139
int FUN_00457139(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00456ffe* pThis = (struct sUnk00456ffe*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk00456ffe, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00457172
struct sUnk0041abfe* FUN_00457172(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00456ffe* pThis;

	if (!c) {
		pThis = (struct sUnk00456ffe*) FUN_0041c028(sizeof(struct sUnk00456ffe), 1, FILE_NAME, 253);
		pThis->unk0x00.unk0x04 = &g_unk0x008a9190;
		FUN_00425b80(a->unk0x04, 21, 0, 0);
		FUN_0042b390(a, FUN_00456ff4);
		FUN_0042b150(a, 255, 2);
		a->unk0x60 |= 0x10;
		pThis->unk0x18 = 0.0f;
		pThis->unk0x1c = 0.0f;
		pThis->unk0x20 = 0.0f;
	}
	else
		pThis = (struct sUnk00456ffe*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00457258
int FUN_00457258(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00456ffe* pThis = (struct sUnk00456ffe*) b;

	FUN_0041c050(b);
	return 1;
}
