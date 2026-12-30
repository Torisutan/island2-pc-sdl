#include <string.h>

#include "Common/Z20DSP/c_hdrs/turbo.h"
#include "SDMem2.h"
#include "unk00421f40.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z20DSP\\c_src\\turbo.c"

struct sUnk0041af55 g_unk0x008f9bc8 = {FUN_00670090, 0, 0, 0, FUN_00670121, FUN_006700fc};

// FUNCTION: ISLAND2 0x00670090
int FUN_00670090(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	a->unk0x50 += DEGREES(4);
	FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	return 1;
}

// FUNCTION: ISLAND2 0x006700e2
int FUN_006700e2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00670090* pThis = (struct sUnk00670090*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006700fc
int FUN_006700fc(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00670090* pThis = (struct sUnk00670090*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x30, 0x18);
}

// FUNCTION: ISLAND2 0x00670121
int FUN_00670121(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00670090* pThis = (struct sUnk00670090*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x30, 0x18));
	return 1;
}

// Unused space: three words that are not used, one before pData and two behind it.
// FUNCTION: ISLAND2 0x0067015a
struct sUnk0041abfe* FUN_0067015a(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	float dist;
	float range;
	float radius;
	struct sUnk00670090* pThis;

	if (!c) {
		pThis = (struct sUnk00670090*) FUN_0041c028(sizeof(struct sUnk00670090), 1, FILE_NAME, 154);
		pThis->unk0x00.unk0x04 = &g_unk0x008f9bc8;
	}
	else
		pThis = (struct sUnk00670090*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	a->unk0x50 = 0.0f;
	return &pThis->unk0x00;
}
