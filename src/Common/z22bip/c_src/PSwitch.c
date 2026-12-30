#include <string.h>

#include "Common/z22bip/c_hdrs/PSwitch.h"
#include "Manager.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00412d60.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\PSwitch.c"

struct sUnk0041af55 g_unk0x0090d728 = {FUN_00724bb0, FUN_00724bfa, FUN_00724d12, FUN_00724c14, FUN_00724c50, FUN_00724c2b};

// FUNCTION: ISLAND2 0x00724bb0
int FUN_00724bb0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00724bb0* pThis = (struct sUnk00724bb0*) b;
	// The original has a switch here without a case.
	FUN_00411495(250);
	return 2;
}

// FUNCTION: ISLAND2 0x00724bfa
int FUN_00724bfa(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00724bb0* pThis = (struct sUnk00724bb0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00724c14
int FUN_00724c14(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00724bb0* pThis = (struct sUnk00724bb0*) b;

	return 0;
}

// FUNCTION: ISLAND2 0x00724c2b
int FUN_00724c2b(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00724bb0* pThis = (struct sUnk00724bb0*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x00724c50
int FUN_00724c50(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00724bb0* pThis = (struct sUnk00724bb0*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x00724c89
struct sUnk0041abfe* FUN_00724c89(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00724bb0* pThis;

	if (!c) {
		pThis = (struct sUnk00724bb0*) FUN_0041c028(sizeof(struct sUnk00724bb0), 1, FILE_NAME, 225);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d728;
	}
	else
		pThis = (struct sUnk00724bb0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004114b7(250, 8);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00724d12
int FUN_00724d12(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00724bb0* pThis = (struct sUnk00724bb0*) b;

	FUN_0041c050(b);
	return 1;
}
