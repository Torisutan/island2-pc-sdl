#include <string.h>

#include "notset.h"
#include "SDMem2.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"

#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z14OSD/c_hdrs/Gems.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z14OSD\\c_src\\Gems.c"

struct sUnk0041af55 g_unk0x008e7998 = {FUN_00600c50, FUN_00600d7c, FUN_00600f77, FUN_00600d96, FUN_00600df7, FUN_00600dd2};
float g_unk0x008e79b0 = 4.0f;
int g_unk0x008e79b4 = NOT_SET;

// FUNCTION: ISLAND2 0x00600c50
int FUN_00600c50(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00600c50* pThis = (struct sUnk00600c50*) b;

	if (pThis->unk0x1c) {
		pThis->unk0x1c--;
		if (!pThis->unk0x1c) {
			FUN_00433730(g_unk0x008e79b4, 1, 1, 1);
			FUN_0041153b(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
		}
		return 0;
	}
	if (c->unk0x18 < g_unk0x008e79b0) {
		FUN_004114ea(202, 1000);
		FUN_004114ea(23, 1000);
		FUN_004336d0(g_unk0x008e79b4, &a->unk0x0c);
		FUN_004336d0(g_unk0x008e79b4, &a->unk0x0c);
		FUN_00433730(g_unk0x008e79b4, 2, 1, 1);
		FUN_00433730(pThis->unk0x18, 1, 1, 1);
		a->unk0x60 &= ~2;
		pThis->unk0x1c = 3;
		FUN_0042a1a0(g_unk0x05de1ce0);
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00600d7c
int FUN_00600d7c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00600c50* pThis = (struct sUnk00600c50*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00600d96
int FUN_00600d96(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00600c50* pThis = (struct sUnk00600c50*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00600dd2
int FUN_00600dd2(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00600c50* pThis = (struct sUnk00600c50*) a;

	*b = &pThis->unk0x1c;
	return SAVED_TO(0x20, 0x1c);
}

// FUNCTION: ISLAND2 0x00600df7
int FUN_00600df7(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00600c50* pThis = (struct sUnk00600c50*) a;

	memcpy(&pThis->unk0x1c, b, SAVED_TO(0x20, 0x1c));
	return 1;
}

// FUNCTION: ISLAND2 0x00600e30
struct sUnk0041abfe* FUN_00600e30(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00600c50* pThis;

	if (!c) {
		pThis = (struct sUnk00600c50*) FUN_0041c028(sizeof(struct sUnk00600c50), 1, FILE_NAME, 260);
		pThis->unk0x00.unk0x04 = &g_unk0x008e7998;
	}
	else
		pThis = (struct sUnk00600c50*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_0042b150(a, 255, 2);
	if ((FUN_00411495(pThis->unk0x00.unk0x00) & e) == f) {
		pThis->unk0x1c = 0;
		a->unk0x60 |= 0x10;
		pThis->unk0x18 = FUN_004335f0("GEM01.par", &a->unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 1, 1);
	}
	else {
		pThis->unk0x1c = 1;
		a->unk0x60 &= ~2;
	}
	if (g_unk0x008e79b4 == NOT_SET)
		g_unk0x008e79b4 = FUN_004335f0("TWINKLE01.par", &a->unk0x0c, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00600f77
int FUN_00600f77(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00600c50* pThis = (struct sUnk00600c50*) b;

	g_unk0x008e79b4 = NOT_SET;
	FUN_0041c050(b);
	return 1;
}
