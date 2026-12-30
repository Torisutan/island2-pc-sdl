#include <string.h>

#include "Common/Z28HAT/c_hdrs/Balloon.h"
#include "Common/Z28HAT/c_hdrs/pepp.h"
#include "Common/Z28HAT/c_hdrs/unk0055b6b0.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z28HAT\\c_src\\pepp.c"

struct sUnk0041af55 g_unk0x008cea80 = {FUN_00560900, FUN_00560962, FUN_00560bb1, FUN_00560a2d, FUN_00560a8e, FUN_00560a69};

// FUNCTION: ISLAND2 0x00560900
int FUN_00560900(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00560900* pThis = (struct sUnk00560900*) b;

	FUN_00429ff0(g_unk0x05d4d2a8, &pThis->unk0x20.x);
	if (!pThis->unk0x2c) {
		FUN_0055f8c0(&g_unk0x00975e44[153]);
		pThis->unk0x2c = 1;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00560962
int FUN_00560962(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00560900* pThis = (struct sUnk00560900*) b;
	struct Vector3 pos;

	FUN_00422c0b(&a->unk0x0c, &g_unk0x00975e44[153].unk0x0c);
	COPY_VECTOR(pos, g_unk0x00975e44[153].unk0x0c);
	pos.x += pThis->unk0x14.x;
	pos.y += pThis->unk0x14.y;
	pos.z += pThis->unk0x14.z;
	COPY_VECTOR(a->unk0x0c, pos);
	FUN_0042336a(a->unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x00560a2d
int FUN_00560a2d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00560900* pThis = (struct sUnk00560900*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00560a69
int FUN_00560a69(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00560900* pThis = (struct sUnk00560900*) a;

	*b = &pThis->unk0x2c;
	return SAVED_TO(0x30, 0x2c);
}

// FUNCTION: ISLAND2 0x00560a8e
int FUN_00560a8e(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00560900* pThis = (struct sUnk00560900*) a;

	memcpy(&pThis->unk0x2c, b, SAVED_TO(0x30, 0x2c));
	return 1;
}

// FUNCTION: ISLAND2 0x00560ac7
struct sUnk0041abfe* FUN_00560ac7(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00560900* pThis;

	if (!c) {
		pThis = (struct sUnk00560900*) FUN_0041c028(sizeof(struct sUnk00560900), 1, FILE_NAME, 300);
		pThis->unk0x00.unk0x04 = &g_unk0x008cea80;
	}
	else
		pThis = (struct sUnk00560900*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14.x = 0.0f;
	pThis->unk0x14.y = -12.8f;
	pThis->unk0x14.z = 0.0f;
	pThis->unk0x2c = 0;
	FUN_004232a3(a->unk0x08, 116, 0.0f);
	COPY_VECTOR(pThis->unk0x20, g_unk0x00975e44[13].unk0x0c);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00560bb1
int FUN_00560bb1(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00560900* pThis = (struct sUnk00560900*) b;

	FUN_0041c050(b);
	return 1;
}
