#include <string.h>

#include "Common/z08BKD/c_hdrs/AnchBeh.h"
#include "Common/z08BKD/c_hdrs/BKDCmon.h"
#include "Common/z08BKD/c_hdrs/CannBeh.h"
#include "Common/z08BKD/c_hdrs/CBallBeh.h"
#include "Manager.h"
#include "maths.h"
#include "SDMem2.h"
#include "unk00421f40.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z08BKD\\c_src\\CBallBeh.c"

struct sUnk00401b8e* g_unk0x05d4c668[30];
int g_unk0x05d4c6e0;
struct sUnk0041af55 g_unk0x008c5c50 = {FUN_00522870, FUN_00522c52, 0, 0, FUN_00522cab, FUN_00522c86};

// FUNCTION: ISLAND2 0x005226a0
int FUN_005226a0(struct sUnk00401b8e* a, struct Vector3** b)
{
	struct sUnk00522870* pThis;

	pThis = (struct sUnk00522870*) a->unk0x5c->unk0x00;
	*b = pThis->unk0x4c;
	return pThis->unk0x18;
}

// FUNCTION: ISLAND2 0x005226cb
void FUN_005226cb(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c)
{
	struct sUnk00522870* pThis;

	pThis = (struct sUnk00522870*) a->unk0x5c->unk0x00;
	pThis->unk0xa0 = 1;
	pThis->unk0xa4 = 0.0f;
	a->unk0x60 |= 2;
	a->unk0x0c.x = b->x;
	a->unk0x0c.y = b->y;
	a->unk0x0c.z = 10.0f;
	a->unk0x4c = 0.0f;
	a->unk0x50 = 0.0f;
	a->unk0x54 = 0.0f;
	pThis->unk0x7c.x = a->unk0x0c.x;
	pThis->unk0x7c.y = a->unk0x0c.y;
	pThis->unk0x7c.z = a->unk0x0c.z;
	pThis->unk0x88.x = c->x;
	pThis->unk0x88.y = c->y;
	pThis->unk0x88.z = 40.0f;
	pThis->unk0x94.x = 0.0f;
	pThis->unk0x94.y = 0.0f;
	pThis->unk0x94.z = 0.0f;
	g_unk0x05d4c6e0++;
}

// FUNCTION: ISLAND2 0x005227d8
void FUN_005227d8(struct sUnk00401b8e* a, struct Vector3* b)
{
	struct sUnk00522870* pThis;

	pThis = (struct sUnk00522870*) a->unk0x5c->unk0x00;
	*b = pThis->unk0x88;
}

// FUNCTION: ISLAND2 0x0052280d
void FUN_0052280d(struct sUnk00401b8e* a)
{
	struct sUnk00522870* pThis;
	int unused;

	pThis = (struct sUnk00522870*) a->unk0x5c->unk0x00;
	a->unk0x60 &= ~2;
	if (!pThis->unk0xa0)
		unused = 1;
	pThis->unk0xa0 = 0;
	g_unk0x05d4c6e0--;
}

// FUNCTION: ISLAND2 0x00522870
int FUN_00522870(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct Vector3 impulse;
	struct sUnk00522870* pThis;
	int blocked;
	float dt;
	int i;
	int count;
	struct Vector3 hitNormal;
	int anchor;
	struct Vector3 contact;
	struct Vector3* pPos;
	struct sUnk00401b8e* hits[32];

	pThis = (struct sUnk00522870*) a->unk0x5c->unk0x00;
	dt = FUN_00520fc2();
	if (pThis->unk0xa0) {
		pThis->unk0xa4 += dt;
		if (pThis->unk0xa4 > 20.0f) {
			FUN_0052280d(a);
			FUN_00522e40(&g_unk0x00975e44[57], a);
			return 1;
		}
		pPos = &a->unk0x0c.position;
		FUN_00520880(pThis->unk0x4c, pThis->unk0x1c, pThis->unk0x18, a->unk0x54 + PI / 2);
		for (i = 0; i < pThis->unk0x18; i++) {
			pThis->unk0x4c[i].x += pPos->x;
			pThis->unk0x4c[i].y += pPos->y;
		}
		count = FUN_00520977(pThis->unk0x4c, 4, a, &hitNormal, &contact, hits, g_unk0x05d4c668);
		blocked = 0;
		anchor = 0;
		for (i = 0; i < count; i++) {
			if (hits[i] == &g_unk0x00975e44[1])
				blocked = 1;
			if (hits[i] == &g_unk0x00975e44[54])
				anchor = 1;
		}
		pThis->unk0x88.y -= 4.0f * dt;
		if (anchor) {
			FUN_00524630(&g_unk0x00975e44[54], pPos, &impulse);
			pThis->unk0x88 = impulse;
		}
		if (blocked) {
			*pPos = pThis->unk0x7c;
			FUN_00522164(&pThis->unk0x88, &pThis->unk0x94.z, pPos, hitNormal, &contact);
		}
		pThis->unk0x7c = *pPos;
		a->unk0x0c.x += SCALED(pThis->unk0x88.x, dt);
		a->unk0x0c.y += SCALED(pThis->unk0x88.y, dt);
		a->unk0x54 += SCALED(pThis->unk0x94.z, dt);
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00522c52
int FUN_00522c52(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00522870* pThis = (struct sUnk00522870*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00522c6c
int FUN_00522c6c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00522870* pThis = (struct sUnk00522870*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00522c86
int FUN_00522c86(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00522870* pThis = (struct sUnk00522870*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0xa8, 0x18);
}

// FUNCTION: ISLAND2 0x00522cab
int FUN_00522cab(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00522870* pThis = (struct sUnk00522870*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0xa8, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00522ce7
struct sUnk0041abfe* FUN_00522ce7(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00522870* pThis;

	if (!c) {
		pThis = (struct sUnk00522870*) FUN_0041c028(sizeof(struct sUnk00522870), 1, FILE_NAME, 387);
		pThis->unk0x00.unk0x04 = &g_unk0x008c5c50;
	}
	else
		pThis = (struct sUnk00522870*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_00522daa(a, pThis);
	pThis->unk0xa0 = 0;
	g_unk0x05d4c668[0] = &g_unk0x00975e44[1];
	g_unk0x05d4c668[1] = &g_unk0x00975e44[54];
	g_unk0x05d4c668[2] = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00522daa
void FUN_00522daa(struct sUnk00401b8e* a, struct sUnk00522870* b)
{
	b->unk0x18 = 4;
	b->unk0x1c[0].x = 0.8f;
	b->unk0x1c[0].y = 0.8f;
	b->unk0x1c[0].z = 10.0f;
	b->unk0x1c[1].x = -0.8f;
	b->unk0x1c[1].y = 0.8f;
	b->unk0x1c[1].z = 10.0f;
	b->unk0x1c[2].x = -0.8f;
	b->unk0x1c[2].y = -0.8f;
	b->unk0x1c[2].z = 10.0f;
	b->unk0x1c[3].x = 0.8f;
	b->unk0x1c[3].y = -0.8f;
	b->unk0x1c[3].z = 10.0f;
}
