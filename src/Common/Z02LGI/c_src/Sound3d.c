#include <string.h>

#include "Common/Z02LGI/c_hdrs/Sound3d.h"
#include "SDMem2.h"
#include "unk004296d0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\Sound3d.c"

struct sUnk0041af55 g_unk0x008ba2a0 = {FUN_004d2d60, FUN_004d2d7a, FUN_004d2eda, FUN_004d2d94, FUN_004d2dd0, FUN_004d2dab};

// FUNCTION: ISLAND2 0x004d2d60
int FUN_004d2d60(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d2e09* pThis = (struct sUnk004d2e09*) b;

	return 2;
}

// FUNCTION: ISLAND2 0x004d2d7a
int FUN_004d2d7a(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d2e09* pThis = (struct sUnk004d2e09*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004d2d94
int FUN_004d2d94(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d2e09* pThis = (struct sUnk004d2e09*) b;

	return 0;
}

// FUNCTION: ISLAND2 0x004d2dab
int FUN_004d2dab(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d2e09* pThis = (struct sUnk004d2e09*) a;

	*b = &pThis->unk0x20;
	return SAVED_TO(0x38, 0x20);
}

// FUNCTION: ISLAND2 0x004d2dd0
int FUN_004d2dd0(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d2e09* pThis = (struct sUnk004d2e09*) a;

	memcpy(&pThis->unk0x20, b, SAVED_TO(0x38, 0x20));
	return 1;
}

// FUNCTION: ISLAND2 0x004d2e09
struct sUnk0041abfe* FUN_004d2e09(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	int* pData = (int*) b;
	struct sUnk004d2e09* pThis;

	if (!c) {
		pThis = (struct sUnk004d2e09*) FUN_0041c028(sizeof(struct sUnk004d2e09), 1, FILE_NAME, 211);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba2a0;
	}
	else
		pThis = (struct sUnk004d2e09*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = FUN_00429fb0(*pData);
	pThis->unk0x2c = 0;
	pThis->unk0x18 = FUN_00429fd0(pThis->unk0x14);
	COPY_POSITION(pThis->unk0x20, a);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d2eda
int FUN_004d2eda(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d2e09* pThis = (struct sUnk004d2e09*) b;

	FUN_0041c050(b);
	return 1;
}
