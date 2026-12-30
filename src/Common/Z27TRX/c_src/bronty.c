#include <string.h>

#include "Common/Z27TRX/c_hdrs/bronty.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z27TRX\\c_src\\bronty.c"

struct sUnk0041af55 g_unk0x008fe070 = {FUN_006a5f50, FUN_006a6063, 0, 0, FUN_006a60bc, FUN_006a6097};

// FUNCTION: ISLAND2 0x006a5f50
int FUN_006a5f50(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006a5f50* pThis = (struct sUnk006a5f50*) b;
	int ended;
	float angle;

	ended = FUN_0042336a(a->unk0x08, 1.0f);
	switch (pThis->unk0x18) {
	case 0:
		if (ended) {
			angle = a->unk0x0c.z - pThis->unk0x14->unk0x0c.z;
			if (angle > 0.0f && angle < 48.0f) {
				FUN_004232a3(a->unk0x08, 2, 0.0f);
				pThis->unk0x18 = 1;
			}
		}
		break;
	case 1:
		if (ended) {
			FUN_004232a3(a->unk0x08, 1, 0.0f);
			pThis->unk0x18 = 2;
		}
		break;
	case 2:
		angle = a->unk0x0c.z - pThis->unk0x14->unk0x0c.z;
		if (angle < 0.0f)
			pThis->unk0x18 = 0;
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006a6063
int FUN_006a6063(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006a5f50* pThis = (struct sUnk006a5f50*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006a607d
int FUN_006a607d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006a5f50* pThis = (struct sUnk006a5f50*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006a6097
int FUN_006a6097(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006a5f50* pThis = (struct sUnk006a5f50*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x1c, 0x18);
}

// FUNCTION: ISLAND2 0x006a60bc
int FUN_006a60bc(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006a5f50* pThis = (struct sUnk006a5f50*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x1c, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x006a60f5
struct sUnk0041abfe* FUN_006a60f5(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk006a60f5* pData = (struct sUnk006a60f5*) b;
	struct sUnk006a5f50* pThis;

	if (!c) {
		pThis = (struct sUnk006a5f50*) FUN_0041c028(sizeof(struct sUnk006a5f50), 1, FILE_NAME, 229);
		pThis->unk0x00.unk0x04 = &g_unk0x008fe070;
		pThis->unk0x14 = pData->unk0x00;
	}
	else
		pThis = (struct sUnk006a5f50*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	FUN_004232a3(a->unk0x08, 1, 0.0f);
	return &pThis->unk0x00;
}
