#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/Spin.h"
#include "SDMem2.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\Spin.c"

struct sUnk0041af55 g_unk0x008a9598 = {FUN_00457f90, FUN_0045818e, FUN_004582e3, FUN_004581a8, FUN_00458209, FUN_004581e4};

// FUNCTION: ISLAND2 0x00457f90
int FUN_00457f90(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00457f90* pThis = (struct sUnk00457f90*) b;
	struct Vector3 diff;

	switch (pThis->unk0x14) {
	case 0:
		a->unk0x4c += pThis->unk0x1c;
		if (a->unk0x4c < -PI)
			a->unk0x4c += 2 * PI;
		else if (a->unk0x4c > PI)
			a->unk0x4c -= 2 * PI;
		break;
	case 1:
		a->unk0x50 += pThis->unk0x1c;
		if (a->unk0x50 < -PI)
			a->unk0x50 += 2 * PI;
		else if (a->unk0x50 > PI)
			a->unk0x50 -= 2 * PI;
		break;
	case 2:
		a->unk0x54 += pThis->unk0x1c;
		if (a->unk0x54 < -PI)
			a->unk0x54 += 2 * PI;
		else if (a->unk0x54 > PI)
			a->unk0x54 -= 2 * PI;
		break;
	}
	if (pThis->unk0x16) {
		diff.x = a->unk0x0c.x - g_unk0x009ccb18.unk0x00.x;
		diff.y = a->unk0x0c.y - g_unk0x009ccb18.unk0x00.y;
		diff.z = a->unk0x0c.z - g_unk0x009ccb18.unk0x00.z;
		a->unk0x50 = (float) (atan2(diff.x, diff.z) + PI / 2);
	}
	FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	return 1;
}

// FUNCTION: ISLAND2 0x0045818e
int FUN_0045818e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00457f90* pThis = (struct sUnk00457f90*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004581a8
int FUN_004581a8(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00457f90* pThis = (struct sUnk00457f90*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004581e4
int FUN_004581e4(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00457f90* pThis = (struct sUnk00457f90*) a;

	*b = &pThis->unk0x1c;
	return SAVED_SIZE(struct sUnk00457f90, unk0x1c);
}

// FUNCTION: ISLAND2 0x00458209
int FUN_00458209(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00457f90* pThis = (struct sUnk00457f90*) a;

	memcpy(&pThis->unk0x1c, b, SAVED_SIZE(struct sUnk00457f90, unk0x1c));
	return 1;
}

// FUNCTION: ISLAND2 0x00458242
struct sUnk0041abfe* FUN_00458242(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00458242* pData = (struct sUnk00458242*) b;
	struct sUnk00457f90* pThis;

	if (!c) {
		pThis = (struct sUnk00457f90*) FUN_0041c028(sizeof(struct sUnk00457f90), 1, FILE_NAME, 245);
		pThis->unk0x00.unk0x04 = &g_unk0x008a9598;
	}
	else
		pThis = (struct sUnk00457f90*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x1c = pData->unk0x04;
	pData->unk0x02 = pThis->unk0x16;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004582e3
int FUN_004582e3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00457f90* pThis = (struct sUnk00457f90*) b;

	FUN_0041c050(b);
	return 1;
}
