#include <string.h>

#include "Common/Z18MMP/c_hdrs/page.h"
#include "Common/Z18MMP/c_hdrs/unk00654a00.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z18MMP\\c_src\\page.c"

struct sUnk0041af55 g_unk0x008f64e0 = {FUN_00659c60, FUN_00659e5d, FUN_00659fde, FUN_00659e77, FUN_00659eee, FUN_00659ec9};

// FUNCTION: ISLAND2 0x00659c60
int FUN_00659c60(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00659c60* pThis = (struct sUnk00659c60*) b;
	struct Vector3 pos;

	COPY_POSITION(pos, a);
	if (!(FUN_00411495(255) & 0x2000)) {
		if (FUN_0086d38e(a) <= 2.4f)
			FUN_0041153b(255, 0x2000);
	}
	else {
		struct Vector3 slab;

		FUN_00433730(pThis->unk0x1c, 1, 1, 1);
		COPY_POSITION(slab, &g_unk0x00975e44[112]);
		if (slab.y < 42.0f)
			slab.y += PER_FRAME(0.32f);
		else if (!pThis->unk0x18) {
			pThis->unk0x18 = 1;
			FUN_0041153b(254, 0x4000);
		}
		COPY_VECTOR(g_unk0x00975e44[112].unk0x0c, slab);
	}
	if (a->unk0x60 & 2) {
		FUN_00429ff0(g_unk0x05d4dbbc, &a->unk0x0c.x);
		a->unk0x50 += PER_FRAME(DEGREES(5.0f));
		a->unk0x4c -= PER_FRAME(DEGREES(5.0f));
		FUN_004299a0(pThis->unk0x1c, &a->unk0x0c);
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, pos.x, pos.y, pos.z);
	}
	else
		FUN_0042a0b0(g_unk0x05d4dbbc);
	return 1;
}

// FUNCTION: ISLAND2 0x00659e5d
int FUN_00659e5d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00659c60* pThis = (struct sUnk00659c60*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00659e77
int FUN_00659e77(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00659c60* pThis = (struct sUnk00659c60*) b;

	if (!(FUN_00411495(253) & 0x2000))
		FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00659ec9
int FUN_00659ec9(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00659c60* pThis = (struct sUnk00659c60*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x24, 0x18);
}

// FUNCTION: ISLAND2 0x00659eee
int FUN_00659eee(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00659c60* pThis = (struct sUnk00659c60*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x24, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00659f27
struct sUnk0041abfe* FUN_00659f27(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00659c60* pThis;

	if (!c) {
		pThis = (struct sUnk00659c60*) FUN_0041c028(sizeof(struct sUnk00659c60), 1, FILE_NAME, 278);
		pThis->unk0x00.unk0x04 = &g_unk0x008f64e0;
		pThis->unk0x1c = FUN_00429900("twinkle01.par", &a->unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 1, 1);
	}
	else
		pThis = (struct sUnk00659c60*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	pThis->unk0x20 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00659fde
int FUN_00659fde(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00659c60* pThis = (struct sUnk00659c60*) b;

	FUN_0041c050(b);
	return 1;
}
