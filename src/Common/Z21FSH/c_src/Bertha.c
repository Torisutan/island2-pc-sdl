#include <string.h>

#include "Common/Z21FSH/c_hdrs/Bertha.h"
#include "Common/Z21FSH/c_hdrs/unk0081b930.h"
#include "FileLayout.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00401a20.h"
#include "unk00420990.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z21FSH\\c_src\\Bertha.c"

struct sUnk0041af55 g_unk0x00949b28 = {FUN_0080aff0, FUN_0080b069, FUN_0080b4a6, FUN_0080b083, FUN_0080b1af, FUN_0080b14f};
int g_unk0x05d51578;
int g_unk0x05d5157c;
int g_unk0x05d51580;
int g_unk0x05d51584;
int g_unk0x05d51588;
int g_unk0x05d5158c;
int g_unk0x05d51590;
int g_unk0x05d51594;
int g_unk0x05d51598;
int g_unk0x05d5159c;
int g_unk0x05d515a0;
int g_unk0x05d515a4;
int g_unk0x05d515a8;
int g_unk0x05d515ac;
int g_unk0x05d515b0;
int g_unk0x05d515b4;
int g_unk0x05d515b8;
int g_unk0x05d515bc;
int g_unk0x05d515c0;
int g_unk0x05d515c4;
int g_unk0x05d515c8;
int g_unk0x05d515cc;
int g_unk0x05d515d0;
int g_unk0x05d515d4;
int g_unk0x05d515d8;
int g_unk0x05d515dc;
int g_unk0x05d515e0;

// Loads the sounds of the zone.
// FUNCTION: ISLAND2 0x0080add0
void FUN_0080add0()
{
	FUN_0041dcc5();
	g_unk0x05d51590 = FUN_0042a180(338);
	g_unk0x05d5157c = FUN_0042a180(340);
	g_unk0x05d515cc = FUN_0042a180(341);
	g_unk0x05d515ac = FUN_0042a180(344);
	g_unk0x05d515a4 = FUN_0042a180(345);
	g_unk0x05d515a8 = FUN_0042a180(346);
	g_unk0x05d515bc = FUN_0042a180(351);
	g_unk0x05d515b4 = FUN_0042a180(352);
	g_unk0x05d515b8 = FUN_0042a180(353);
	g_unk0x05d515b0 = FUN_0042a180(354);
	g_unk0x05d515c0 = FUN_0042a180(303);
	g_unk0x05d51580 = FUN_0042a180(304);
	g_unk0x05d51584 = FUN_0042a180(305);
	g_unk0x05d515e0 = FUN_0042a180(593);
	g_unk0x05d5158c = FUN_0042a180(594);
	g_unk0x05d51588 = FUN_0042a180(821);
	g_unk0x05d515dc = FUN_0042a180(347);
	g_unk0x05d515a0 = FUN_0042a180(348);
	g_unk0x05d515d0 = FUN_00429fb0(337);
	g_unk0x05d51598 = FUN_00429fb0(339);
	g_unk0x05d515c8 = FUN_00429fb0(342);
	g_unk0x05d515c4 = FUN_00429fb0(343);
	g_unk0x05d515d4 = FUN_00429fb0(308);
	g_unk0x05d515d8 = FUN_00429fb0(309);
	g_unk0x05d5159c = FUN_00429fb0(819);
	g_unk0x05d51578 = FUN_00429fb0(310);
	g_unk0x05d51594 = FUN_0042a180(881);
}

// FUNCTION: ISLAND2 0x0080afc7
void FUN_0080afc7()
{
	FUN_0042a0b0(g_unk0x05d515d0);
	FUN_0042a1b0(g_unk0x05d51588);
}

// FUNCTION: ISLAND2 0x0080aff0
int FUN_0080aff0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0080b200* pThis = (struct sUnk0080b200*) b;
	int result;

	result = FUN_0042336a(a->unk0x08, 1.0f);
	FUN_0080b680(&pThis->unk0x18);
	FUN_0081bd1e(&pThis->unk0x50, &pThis->unk0x18, a, &a->unk0x0c);
	FUN_00429e70();
	return 1;
}

// FUNCTION: ISLAND2 0x0080b069
int FUN_0080b069(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080b200* pThis = (struct sUnk0080b200*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0080b083
int FUN_0080b083(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0080b200* pThis = (struct sUnk0080b200*) b;
	struct Matrix4 mat = {
		{{{0.5f, 0.0f, 0.0f, 0.0f},
		{0.0f, 0.5f, 0.0f, 0.0f},
		{0.0f, 0.0f, 0.5f, 0.0f},
		{0.0f, 0.0f, -1.0f, 1.0f}}}
	};

	FUN_0042acd0(&mat);
	FUN_0042b080(a, b, 0, d);
	FUN_0042acd0(0);
	return 1;
}

static const struct FilePart saved0080b200[] = {
	FILE_PART(0x18, struct sUnk0080b200, unk0x18),
	FILE_POINTER(0x34, struct sUnk0080b200, unk0x18.unk0x1c),
	FILE_POINTER(0xc4, struct sUnk0080b200, unk0x50.unk0x74),
	FILE_POINTER(0xc8, struct sUnk0080b200, unk0x50.unk0x78),
	FILE_POINTER(0xcc, struct sUnk0080b200, unk0x50.unk0x7c)
};

// FUNCTION: ISLAND2 0x0080b14f
int FUN_0080b14f(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0080b200* pThis = (struct sUnk0080b200*) a;
	int size = 0;

	if (!*b)
		return -1;
	size = WriteLayout(*b, pThis, 0x110, saved0080b200, PART_COUNT(saved0080b200));
	return size;
}

// Unused space: three words that are not used, between data and pThis.
// FUNCTION: ISLAND2 0x0080b1af
int FUN_0080b1af(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0080b200* pThis = (struct sUnk0080b200*) a;
	struct Vector3 unused;
	void* data = b;

	LoadLayout(pThis, data, 0x110, saved0080b200, PART_COUNT(saved0080b200));
	return 1;
}

// FUNCTION: ISLAND2 0x0080b200
struct sUnk0041abfe* FUN_0080b200(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0080b200B* pData = (struct sUnk0080b200B*) b;
	struct sUnk0081bd1e* pSwim;
	struct sUnk0080b200* pThis;

	if (!c) {
		pThis = (struct sUnk0080b200*) FUN_0041c028(sizeof(struct sUnk0080b200), 1, FILE_NAME, 251);
		pThis->unk0x00.unk0x04 = &g_unk0x00949b28;
	}
	else
		pThis = (struct sUnk0080b200*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004232a3(g_unk0x00975e44[1].unk0x08, 1, 0.0f);
	pThis->unk0x18.unk0x00 = 5;
	pThis->unk0x18.unk0x04 = 5;
	pThis->unk0x18.unk0x14 = 80.0f;
	pThis->unk0x18.unk0x18 = INVERSE(pThis->unk0x18.unk0x14);
	pThis->unk0x18.unk0x10 = pThis->unk0x18.unk0x14;
	pThis->unk0x18.unk0x08 = 0;
	pThis->unk0x18.unk0x1c = pData->unk0x08;
	pThis->unk0x18.unk0x0c = pData->unk0x04;
	pThis->unk0x18.unk0x2c = pThis->unk0x18.unk0x1c[pThis->unk0x18.unk0x00];
	pSwim = &pThis->unk0x50;
	pSwim->unk0xbc = 1;
	pSwim->unk0x84 = 0;
	pSwim->unk0x00.x = pThis->unk0x18.unk0x2c.x + FUN_004209ae(16.0f);
	pSwim->unk0x00.y = pThis->unk0x18.unk0x2c.y;
	pSwim->unk0x00.z = pThis->unk0x18.unk0x2c.z + FUN_004209ae(16.0f);
	pSwim->unk0x0c.x = pSwim->unk0x0c.y = pSwim->unk0x0c.z = 0.0f;
	pSwim->unk0x18.x = pSwim->unk0x18.y = pSwim->unk0x18.z = 0.0f;
	pSwim->unk0x54 = FUN_004209ae(PI);
	pSwim->unk0x98 = 19.0f;
	pSwim->unk0x9c = 19.0f;
	pSwim->unk0xb4 = 0;
	pSwim->unk0x58 = FUN_004209ae(8.0f) / 50.0f;
	pSwim->unk0x60 = FUN_004209ae(8.0f) / 50.0f + 0.1f;
	pSwim->unk0x68 = 0.1f;
	pSwim->unk0x7c = &a->unk0x0c;
	if (pSwim->unk0x00.y > 0.0f)
		pSwim->unk0x00.y = 0.0f;
	pSwim->unk0x5c = FUN_004209ae(20.0f);
	pSwim->unk0xb8 = 0;
	pSwim->unk0xa0 = 0.0f;
	pSwim->unk0xa8 = 8.0f;
	pSwim->unk0xac = 8.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0080b4a6
int FUN_0080b4a6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080b200* pThis = (struct sUnk0080b200*) b;

	FUN_0041c050(b);
	return 1;
}
