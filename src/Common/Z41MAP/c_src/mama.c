#include <string.h>

#include "Common/Z41MAP/c_hdrs/mama.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z41MAP\\c_src\\mama.c"

struct sUnk0041af55 g_unk0x0090a180 = {FUN_00711730, FUN_00711824, FUN_007119e2, FUN_0071183e, FUN_007118e6, FUN_007118c1};
struct sUnk00711730* g_unk0x05d50338;

// FUNCTION: ISLAND2 0x00711730
int FUN_00711730(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00711730* pThis = (struct sUnk00711730*) b;
	int bEnded;
	int frame;

	bEnded = FUN_0042336a(a->unk0x08, 1.0f);
	frame = (int) FUN_0042333f(a->unk0x08);
	switch (pThis->unk0x18) {
	case 0:
		FUN_004232a3(a->unk0x08, 11, 0.0f);
		pThis->unk0x18 = 1;
		break;
	case 1:
		if (bEnded == 2)
			pThis->unk0x18 = 0;
		break;
	case 2:
		FUN_004232a3(a->unk0x08, 1, 0.0f);
		pThis->unk0x18 = 1;
		break;
	case 3:
		FUN_004232a3(a->unk0x08, 2, 0.0f);
		pThis->unk0x18 = 1;
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00711824
int FUN_00711824(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00711730* pThis = (struct sUnk00711730*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0071183e
int FUN_0071183e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00711730* pThis = (struct sUnk00711730*) b;

	FUN_00422878(&a->unk0x0c);
	FUN_00422929(&a->unk0x0c, PI * 0.75f);
	COPY_VECTOR(a->unk0x0c, pThis->unk0x1c);
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007118c1
int FUN_007118c1(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00711730* pThis = (struct sUnk00711730*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x28, 0x18);
}

// FUNCTION: ISLAND2 0x007118e6
int FUN_007118e6(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00711730* pThis = (struct sUnk00711730*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x28, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0071191f
struct sUnk0041abfe* FUN_0071191f(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00711730* pThis;

	if (!c) {
		pThis = (struct sUnk00711730*) FUN_0041c028(sizeof(struct sUnk00711730), 1, FILE_NAME, 206);
		pThis->unk0x00.unk0x04 = &g_unk0x0090a180;
	}
	else
		pThis = (struct sUnk00711730*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004232a3(a->unk0x08, 11, 0.0f);
	pThis->unk0x18 = 1;
	g_unk0x05d50338 = pThis;
	COPY_POSITION(pThis->unk0x1c, a);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007119e2
int FUN_007119e2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00711730* pThis = (struct sUnk00711730*) b;

	FUN_0041c050(b);
	return 1;
}
