#include <string.h>

#include "SDMem2.h"
#include "unk00401a20.h"
#include "unk0042a870.h"

#include "Common/Z15SSH/c_hdrs/Snake.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z15SSH\\c_src\\Snake.c"

struct sUnk0041af55 g_unk0x009193c8 = {FUN_0075deb0, FUN_0075deca, FUN_0075e00d, FUN_0075dee4, FUN_0075df5a, FUN_0075df35};
struct Matrix4 g_unk0x009193e0 = {
	{{{0.75f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.75f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.75f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}}
};

// FUNCTION: ISLAND2 0x0075deb0
int FUN_0075deb0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0075deb0* pThis = (struct sUnk0075deb0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0075deca
int FUN_0075deca(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0075deb0* pThis = (struct sUnk0075deb0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0075dee4
int FUN_0075dee4(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0075deb0* pThis = (struct sUnk0075deb0*) b;

	FUN_0042acd0(&g_unk0x009193e0);
	FUN_0042b080(a, 0, c, d);
	FUN_0042acd0(0);
	return 1;
}

// FUNCTION: ISLAND2 0x0075df35
int FUN_0075df35(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0075deb0* pThis = (struct sUnk0075deb0*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x0075df5a
int FUN_0075df5a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0075deb0* pThis = (struct sUnk0075deb0*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x0075df93
struct sUnk0041abfe* FUN_0075df93(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0075deb0* pThis;

	if (!c) {
		pThis = (struct sUnk0075deb0*) FUN_0041c028(sizeof(struct sUnk0075deb0), 1, FILE_NAME, 230);
		pThis->unk0x00.unk0x04 = &g_unk0x009193c8;
	}
	else
		pThis = (struct sUnk0075deb0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0075e00d
int FUN_0075e00d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0075deb0* pThis = (struct sUnk0075deb0*) b;

	FUN_0041c050(b);
	return 1;
}
