#include <string.h>

#include "Common/z08BKD/c_hdrs/AnchBeh.h"
#include "Common/z08BKD/c_hdrs/BKDCmon.h"
#include "Common/z08BKD/c_hdrs/BrkBeh.h"
#include "Manager.h"
#include "maths.h"
#include "SDMem2.h"
#include "unk00421f40.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z08BKD\\c_src\\BrkBeh.c"

struct sUnk00401b8e* g_unk0x05d4c6ec[30];
struct sUnk0041af55 g_unk0x008c5ee0 = {FUN_00525c91, FUN_005260f3, 0, 0, FUN_0052614c, FUN_00526127};

// FUNCTION: ISLAND2 0x00525af0
int FUN_00525af0(struct sUnk00401b8e* a, struct Vector3** b)
{
	struct sUnk00525c91* pThis;

	pThis = (struct sUnk00525c91*) a->unk0x5c->unk0x00;
	*b = pThis->unk0x4c;
	return pThis->unk0x18;
}

// FUNCTION: ISLAND2 0x00525b1b
int FUN_00525b1b(struct sUnk00401b8e* a)
{
	struct sUnk00525c91* pThis;

	pThis = (struct sUnk00525c91*) a->unk0x5c->unk0x00;
	if (pThis->unk0xa4 >= 4.0f) {
		pThis->unk0xa0 = 0;
		a->unk0x60 &= ~2;
		a->unk0x60 |= 0x10;
		return 1;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00525b81
void FUN_00525b81(struct sUnk00401b8e* a, struct Vector3* b)
{
	struct sUnk00525c91* pThis;

	pThis = (struct sUnk00525c91*) a->unk0x5c->unk0x00;
	pThis->unk0xa0 = 1;
	pThis->unk0xa4 = 0.0f;
	a->unk0x60 |= 2;
	a->unk0x60 &= ~0x10;
	a->unk0x0c.x = b->x;
	a->unk0x0c.y = b->y;
	a->unk0x0c.z = 10.0f;
	a->unk0x4c = 0.0f;
	a->unk0x50 = 0.0f;
	a->unk0x54 = 0.0f;
	pThis->unk0x7c.x = a->unk0x0c.x;
	pThis->unk0x7c.y = a->unk0x0c.y;
	pThis->unk0x7c.z = a->unk0x0c.z;
	pThis->unk0x88.x = 0.0f;
	pThis->unk0x88.y = 0.0f;
	pThis->unk0x88.z = 0.0f;
	pThis->unk0x94.x = 0.0f;
	pThis->unk0x94.y = 0.0f;
	pThis->unk0x94.z = 0.0f;
}

// FUNCTION: ISLAND2 0x00525c8c
void FUN_00525c8c(struct sUnk00401b8e* a)
{
}

// FUNCTION: ISLAND2 0x00525c91
int FUN_00525c91(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00525c91* pThis = (struct sUnk00525c91*) b;
	int blocked;
	float dt;
	int i;
	int count;
	struct Vector3 hitNormal;
	int anchor;
	struct Vector3 contact;
	struct Vector3* pPos;
	struct sUnk00401b8e* hits[32];

	dt = FUN_00520fc2();
	pThis->unk0xa4 += dt;
	if (pThis->unk0xa0) {
		pPos = &a->unk0x0c.position;
		FUN_00520880(pThis->unk0x4c, pThis->unk0x1c, pThis->unk0x18, a->unk0x54 + PI / 2);
		for (i = 0; i < pThis->unk0x18; i++) {
			pThis->unk0x4c[i].x += pPos->x;
			pThis->unk0x4c[i].y += pPos->y;
		}
		count = FUN_00520977(pThis->unk0x4c, 4, a, &hitNormal, &contact, hits, g_unk0x05d4c6ec);
		blocked = 0;
		anchor = 0;
		for (i = 0; i < count; i++) {
			if (hits[i] == &g_unk0x00975e44[1] || hits[i] == &g_unk0x00975e44[51] || hits[i] == &g_unk0x00975e44[89] || hits[i] == &g_unk0x00975e44[90] || hits[i] == &g_unk0x00975e44[91] || hits[i] == &g_unk0x00975e44[92] || hits[i] == &g_unk0x00975e44[69] || hits[i] == &g_unk0x00975e44[72])
				blocked = 1;
			if (hits[i] == &g_unk0x00975e44[54])
				anchor = 1;
		}
		pThis->unk0x88.y += -2.0f * dt;
		if (anchor) {
			struct Vector3 newVel;

			FUN_00524630(&g_unk0x00975e44[54], pPos, &newVel);
			pThis->unk0x88 = newVel;
		}
		if (blocked) {
			*pPos = pThis->unk0x7c;
			if (FUN_00522164(&pThis->unk0x88, &pThis->unk0x94.z, pPos, hitNormal, &contact))
				pThis->unk0xa0 = 0;
		}
		pThis->unk0x7c = *pPos;
		a->unk0x0c.x += SCALED(pThis->unk0x88.x, dt);
		a->unk0x0c.y += SCALED(pThis->unk0x88.y, dt);
		a->unk0x54 += SCALED(pThis->unk0x94.z, dt);
	}
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	return 1;
}

// FUNCTION: ISLAND2 0x005260f3
int FUN_005260f3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00525c91* pThis = (struct sUnk00525c91*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0052610d
int FUN_0052610d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00525c91* pThis = (struct sUnk00525c91*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00526127
int FUN_00526127(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00525c91* pThis = (struct sUnk00525c91*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0xa8, 0x18);
}

// FUNCTION: ISLAND2 0x0052614c
int FUN_0052614c(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00525c91* pThis = (struct sUnk00525c91*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0xa8, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00526188
struct sUnk0041abfe* FUN_00526188(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00525c91* pThis;

	if (!c) {
		pThis = (struct sUnk00525c91*) FUN_0041c028(sizeof(struct sUnk00525c91), 1, FILE_NAME, 465);
		pThis->unk0x00.unk0x04 = &g_unk0x008c5ee0;
	}
	else
		pThis = (struct sUnk00525c91*) c;
	a->unk0x60 |= 2;
	a->unk0x60 &= ~0x10;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_005262f1(a, pThis);
	pThis->unk0xa4 = 10.0f;
	pThis->unk0xa0 = 0;
	g_unk0x05d4c6ec[0] = &g_unk0x00975e44[1];
	g_unk0x05d4c6ec[1] = &g_unk0x00975e44[54];
	g_unk0x05d4c6ec[2] = &g_unk0x00975e44[51];
	g_unk0x05d4c6ec[3] = &g_unk0x00975e44[89];
	g_unk0x05d4c6ec[4] = &g_unk0x00975e44[90];
	g_unk0x05d4c6ec[5] = &g_unk0x00975e44[91];
	g_unk0x05d4c6ec[6] = &g_unk0x00975e44[92];
	g_unk0x05d4c6ec[7] = &g_unk0x00975e44[69];
	g_unk0x05d4c6ec[8] = &g_unk0x00975e44[72];
	g_unk0x05d4c6ec[9] = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005262f1
void FUN_005262f1(struct sUnk00401b8e* a, struct sUnk00525c91* b)
{
	struct Vector3* pPos;

	b->unk0x18 = 4;
	b->unk0x1c[0].x = 1.6f;
	b->unk0x1c[0].y = 0.9f;
	b->unk0x1c[0].z = 10.0f;
	b->unk0x1c[1].x = -1.6f;
	b->unk0x1c[1].y = 0.9f;
	b->unk0x1c[1].z = 10.0f;
	b->unk0x1c[2].x = -1.6f;
	b->unk0x1c[2].y = 0.1f;
	b->unk0x1c[2].z = 10.0f;
	b->unk0x1c[3].x = 1.6f;
	b->unk0x1c[3].y = 0.1f;
	b->unk0x1c[3].z = 10.0f;
	pPos = &a->unk0x0c.position;
}
