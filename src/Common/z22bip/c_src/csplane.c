#include <stdio.h>
#include <string.h>

#include "Common/z22bip/c_hdrs/csplane.h"
#include "Common/z22bip/c_hdrs/Init.h"
#include "Common/z22bip/c_hdrs/unk0071cfe0.h"
#include "F_CurveMgr.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\csplane.c"

struct sUnk0041af55 g_unk0x0090d400 = {FUN_007224f0, FUN_007227d9, FUN_0072295d, FUN_007227f3, FUN_00722854, FUN_0072282f};

// FUNCTION: ISLAND2 0x007224f0
int FUN_007224f0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007224f0* pThis = (struct sUnk007224f0*) b;
	struct Matrix4 matrix;
	struct Vector3 delta;
	struct Vector3 from;
	char text[64];
	struct Matrix4 transform;
	struct Vector3 to;

	matrix.m[0][0] = 1.0f;
	matrix.m[0][1] = 0.0f;
	matrix.m[0][2] = 0.0f;
	matrix.m[0][3] = 0.0f;
	matrix.m[1][0] = 0.0f;
	matrix.m[1][1] = 1.0f;
	matrix.m[1][2] = 0.0f;
	matrix.m[1][3] = 0.0f;
	matrix.m[2][0] = 0.0f;
	matrix.m[2][1] = 0.0f;
	matrix.m[2][2] = 1.0f;
	matrix.m[2][3] = 0.0f;
	matrix.x = 0.0f;
	matrix.y = 0.0f;
	matrix.z = 0.0f;
	matrix.w = 1.0f;
	if (pThis->unk0x1c != 0.0f) {
		if (pThis->unk0x18 > 0.0f)
			pThis->unk0x18 -= PER_FRAME(1.0f);
		else
			pThis->unk0x1c = 0.0f;
	}
	if (pThis->unk0x1c == 0.0f)
		pThis->unk0x28 += PER_FRAME(pThis->unk0x2c);
	if (pThis->unk0x28 > 1.0f)
		pThis->unk0x28 = 0.999f;
	FUN_00882160(g_unk0x05d5037c, pThis->unk0x28, &to, &transform, 2);
	from.x = transform.m[0][0];
	from.y = transform.m[0][1];
	from.z = transform.m[0][2];
	pThis->unk0x20 = to.x * from.x + to.y * from.y + to.z * from.z;
	if (pThis->unk0x1c == 0.0f)
		pThis->unk0x24 += PER_FRAME((pThis->unk0x20 - pThis->unk0x24) / 40.0f);
	FUN_00422b16(&matrix, pThis->unk0x24);
	FUN_004225e5(&a->unk0x0c, &transform, &matrix);
	COPY_POSITION(delta, a);
	FUN_00429ff0(g_unk0x05d50540, &delta.x);
	sprintf(text, "%6.3f", from.x);
	a->unk0x0c.y += 5.0f;
	return 1;
}

// FUNCTION: ISLAND2 0x007227d9
int FUN_007227d9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007224f0* pThis = (struct sUnk007224f0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007227f3
int FUN_007227f3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007224f0* pThis = (struct sUnk007224f0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0072282f
int FUN_0072282f(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007224f0* pThis = (struct sUnk007224f0*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk007224f0, unk0x18);
}

// FUNCTION: ISLAND2 0x00722854
int FUN_00722854(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007224f0* pThis = (struct sUnk007224f0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk007224f0, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00722890
struct sUnk0041abfe* FUN_00722890(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007224f0* pThis;
	int count;

	if (!c) {
		pThis = (struct sUnk007224f0*) FUN_0041c028(sizeof(struct sUnk007224f0), 1, FILE_NAME, 230);
		pThis->unk0x00.unk0x04 = &g_unk0x0090d400;
	}
	else
		pThis = (struct sUnk007224f0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x2c = 0.00027f;
	count = FUN_008821c0(g_unk0x05d5037c);
	pThis->unk0x28 = 1.0f / count;
	pThis->unk0x24 = 0.0f;
	pThis->unk0x1c = 1.0f;
	pThis->unk0x18 = 50.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0072295d
int FUN_0072295d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007224f0* pThis = (struct sUnk007224f0*) b;

	FUN_0042a0b0(g_unk0x05d50540);
	FUN_0041c050(b);
	return 1;
}
