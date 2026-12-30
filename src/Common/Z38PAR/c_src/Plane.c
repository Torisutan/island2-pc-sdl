#include <string.h>

#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

#include "Common/Z38PAR/c_hdrs/Plane.h"
#include "Common/Z38PAR/c_hdrs/unk006d7510.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z38PAR\\c_src\\Plane.c"

struct sUnk0041af55 g_unk0x00901b50 = {FUN_006d81e0, FUN_006d82dc, FUN_006d83c2, FUN_006d82ef, FUN_006d8338, FUN_006d831a};

// Unused space: 16 bytes, here speed and pos.
// FUNCTION: ISLAND2 0x006d81e0
int FUN_006d81e0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006d81e0* pThis = (struct sUnk006d81e0*) b;
	struct Matrix4 mat;
	float speed;
	struct Matrix4 offset = {{{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 70.0f, 1.0f}}}};
	struct Vector3 pos;

	FUN_004221e4(&mat, a->unk0x4c, 0.0f, 0.0f, -49.7f, 705.5f, -110.0f);
	FUN_004225e5(&a->unk0x0c, &mat, &offset);
	a->unk0x4c += PER_FRAME(0.027f);
	FUN_00429ff0(g_unk0x05d4e3a8, &a->unk0x0c.x);
	return 1;
}

// FUNCTION: ISLAND2 0x006d82dc
int FUN_006d82dc(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d81e0* pThis = (struct sUnk006d81e0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006d82ef
int FUN_006d82ef(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006d81e0* pThis = (struct sUnk006d81e0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x006d831a
int FUN_006d831a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006d81e0* pThis = (struct sUnk006d81e0*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x006d8338
int FUN_006d8338(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006d81e0* pThis = (struct sUnk006d81e0*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x006d8360
struct sUnk0041abfe* FUN_006d8360(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006d81e0* pThis;

	if (!c) {
		pThis = (struct sUnk006d81e0*) FUN_0041c028(sizeof(struct sUnk006d81e0), 1, FILE_NAME, 226);
		pThis->unk0x00.unk0x04 = &g_unk0x00901b50;
	}
	else
		pThis = (struct sUnk006d81e0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006d83c2
int FUN_006d83c2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d81e0* pThis = (struct sUnk006d81e0*) b;

	FUN_0041c050(b);
	return 1;
}
