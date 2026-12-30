#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/unk00452a50.h"
#include "Common/z08BKD/c_hdrs/BKDCmon.h"
#include "Common/z08BKD/c_hdrs/DolpBeh.h"
#include "Common/z08BKD/c_hdrs/unk0051ea90.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00421f40.h"
#include "unk00881810.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z08BKD\\c_src\\DolpBeh.c"

int g_unk0x05d4c6e8;
struct sUnk0041af55 g_unk0x008c5e40 = {FUN_00524a20, FUN_005256d9, 0, 0, FUN_00525732, FUN_0052570d};

// FUNCTION: ISLAND2 0x00524a20
int FUN_00524a20(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00524a20* pThis = (struct sUnk00524a20*) b;
	struct Vector3 dir;
	struct Vector3 wanted = UNSET_VECTOR;
	int bSteer;
	int turnDir;
	float frame;
	struct Vector3 move;
	float part;
	struct Vector3 offset;
	float pitchTurn2;
	struct sUnk00521cd4* pMotion;
	int falling;
	float angle;
	struct Vector3 oldPos = UNSET_VECTOR;
	struct Vector3 turned;
	float ease;
	float pitchDist;
	int request;
	float yawForce;
	struct Vector3 goal;
	struct Matrix4 world;

	frame = FUN_00520fc2();
	pMotion = &pThis->unk0xb4;
	bSteer = 1;
	falling = 0;
	request = FUN_0051f27f();
	if (request && !pThis->unk0xe8) {
		pThis->unk0xe8 = 1;
		pThis->unk0xec = request;
		pThis->unk0xf8 = 12.0f;
		pThis->unk0xfc = 12.0f;
		pThis->unk0x118 = FUN_00520fcd(3);
		pThis->unk0x18.unk0x0c = -1;
		pThis->unk0x18.unk0x10 = *FUN_00521a4a(pThis->unk0x100[pThis->unk0x118][1]);
	}
	oldPos = *&a->unk0x0c.position;
	pThis->unk0x18.unk0x00 = oldPos;
	switch (pThis->unk0xe8) {
	case 0:
		FUN_0052547b(&wanted, &pThis->unk0x18, pThis);
		break;
	case 1:
		if (FUN_005255a8(&wanted, &pThis->unk0x18)) {
			if (pThis->unk0xec == 1)
				pThis->unk0xe8 = 2;
			else if (pThis->unk0xec == 2)
				pThis->unk0xe8 = 3;
		}
		break;
	case 2:
		wanted = *FUN_00521a4a(pThis->unk0x100[pThis->unk0x118][0]);
		if (oldPos.y > 78.5f) {
			pThis->unk0xe8 = 4;
			g_unk0x05d4c6e8 = 1;
			FUN_004232a3(a->unk0x08, 2, 0.0f);
			pThis->unk0xf8 = 24.0f;
			pThis->unk0xfc = 40.0f;
			bSteer = 0;
		}
		break;
	case 3:
		wanted = *FUN_00521a4a(pThis->unk0x100[pThis->unk0x118][0]);
		if (oldPos.y > 78.5f) {
			pThis->unk0xe8 = 4;
			g_unk0x05d4c6e8 = 1;
			FUN_004232a3(a->unk0x08, 5, 0.0f);
			pThis->unk0xf8 = 40.0f;
			pThis->unk0xfc = 32.0f;
			bSteer = 0;
		}
		break;
	case 4:
		bSteer = 0;
		if (oldPos.y > 86.5f)
			falling = 1;
		else if (pThis->unk0xf4 < 0.0f) {
			pThis->unk0xf4 = -pThis->unk0xf4;
			pThis->unk0xf8 = 4.0f;
			pThis->unk0xfc = 16.0f;
			pThis->unk0xe8 = 5;
		}
		break;
	case 5:
		wanted = *FUN_00521a4a(pThis->unk0x100[pThis->unk0x118][1]);
		if (FUN_00521a5d(&oldPos, &wanted, 9.0f)) {
			pThis->unk0x18.unk0x1c = pThis->unk0x100[pThis->unk0x118][1];
			pThis->unk0x18.unk0x0c = -1;
			pThis->unk0xe8 = 0;
		}
		break;
	}
	if (g_unk0x05d4c6e8) {
		float length;
		float current;

		length = FUN_00423353(a->unk0x08);
		current = FUN_0042333f(a->unk0x08);
		if (length - 1.0f < current) {
			g_unk0x05d4c6e8 = 0;
			FUN_004232a3(a->unk0x08, 3, 0.0f);
			pMotion->unk0x0c.y += PI;
		}
	}
	if (bSteer) {
		float pitchTurn;
		float yawStep;

		offset.x = wanted.x - oldPos.x;
		offset.y = wanted.y - oldPos.y;
		offset.z = wanted.z - oldPos.z;
		FUN_00881810(&offset);
		goal.x = (float) atan2(offset.x, offset.z);
		goal.x = FUN_00521134(goal.x);
		goal.y = -(float) asin(offset.y);
		goal.y = FUN_00521134(goal.y);
		ease = pThis->unk0xf4 / 12.0f;
		turnDir = FUN_0052102d(goal.x, pMotion->unk0x0c.x, &part, &angle);
		part *= ease;
		yawForce = 0.0f;
		if (turnDir == 1)
			yawForce += SCALED(pMotion->unk0x24, part);
		if (turnDir == -1)
			yawForce -= SCALED(pMotion->unk0x24, part);
		turnDir = FUN_0052102d(goal.y, pMotion->unk0x0c.y, &part, &pitchDist);
		part *= ease;
		pitchTurn2 = 0.0f;
		if (turnDir == 1)
			pitchTurn2 += SCALED(pMotion->unk0x24, part);
		if (turnDir == -1)
			pitchTurn2 -= SCALED(pMotion->unk0x24, part);
		pMotion->unk0x00.x = yawForce * frame;
		pMotion->unk0x00.y = pitchTurn2 * frame;
		yawStep = frame * pMotion->unk0x00.x;
		pitchTurn = SCALED(pMotion->unk0x00.y, frame);
		if (angle < DEGREES(5) || FUN_00452a50(yawStep) > angle) {
			pMotion->unk0x00.x = 0.0f;
			turned.x = goal.x;
		}
		else
			turned.x = yawStep + pMotion->unk0x0c.x;
		if (pitchDist < DEGREES(5) || FUN_00452a50(pitchTurn) > pitchDist) {
			pMotion->unk0x00.y = 0.0f;
			turned.y = goal.y;
		}
		else
			turned.y = pitchTurn + pMotion->unk0x0c.y;
		turned.z = 0.0f;
		turned.x = FUN_00521134(turned.x);
		turned.y = FUN_00521134(turned.y);
	}
	else {
		turned.x = pMotion->unk0x0c.x;
		turned.y = pMotion->unk0x0c.y;
	}
	{
		struct Vector3 up;

		up.x = 0.0f;
		up.y = 1.0f;
		up.z = 0.0f;
		FUN_00421f40(&world, turned.y + PI / 2, turned.x, 0.0f);
		FUN_004227e6(&dir, &world, &up);
	}
	if (falling) {
		pThis->unk0xf4 += -24.0f * frame;
		pMotion->unk0x18.x = 0.0f;
		pMotion->unk0x18.y = pThis->unk0xf4;
		pMotion->unk0x18.z = 0.0f;
	}
	else {
		if (pThis->unk0xf4 != pThis->unk0xf8) {
			if (pThis->unk0xf8 > pThis->unk0xf4) {
				pThis->unk0xf4 += SCALED(pThis->unk0xfc, frame);
				if (pThis->unk0xf4 > pThis->unk0xf8)
					pThis->unk0xf4 = pThis->unk0xf8;
			}
			else {
				pThis->unk0xf4 -= SCALED(pThis->unk0xfc, frame);
				if (pThis->unk0xf4 < pThis->unk0xf8)
					pThis->unk0xf4 = pThis->unk0xf8;
			}
		}
		pMotion->unk0x18.x = SCALED(pThis->unk0xf4, dir.x);
		pMotion->unk0x18.y = SCALED(pThis->unk0xf4, dir.y);
		pMotion->unk0x18.z = SCALED(pThis->unk0xf4, dir.z);
	}
	move.x = SCALED(pMotion->unk0x18.x, frame) + oldPos.x;
	move.y = SCALED(pMotion->unk0x18.y, frame) + oldPos.y;
	move.z = SCALED(pMotion->unk0x18.z, frame) + oldPos.z;
	FUN_0042336a(a->unk0x08, 1.0f);
	FUN_004221e4(&a->unk0x0c, turned.y, turned.x, 0.0f, move.x, move.y, move.z);
	pMotion->unk0x0c.x = turned.x;
	pMotion->unk0x0c.y = turned.y;
	return 2;
}

// FUNCTION: ISLAND2 0x0052547b
void FUN_0052547b(struct Vector3* a, struct sUnk00521c20* b, struct sUnk00524a20* c)
{
	int n;
	int found;
	int num;
	int choice;
	int links[5];
	int valid[5];

	if (FUN_00521a5d(&b->unk0x00, FUN_00521a4a(b->unk0x1c), 9.0f)) {
		num = FUN_00521881(b->unk0x1c, links);
		found = 0;
		for (n = 0; n < num; n++) {
			if (links[n] != b->unk0x0c && links[n] != c->unk0x100[0][0] && links[n] != c->unk0x100[1][0] && links[n] != c->unk0x100[2][0]) {
				valid[found] = links[n];
				found++;
			}
		}
		b->unk0x0c = b->unk0x1c;
		choice = FUN_00520fcd(found);
		b->unk0x1c = valid[choice];
	}
	*a = *FUN_00521a4a(b->unk0x1c);
}

// FUNCTION: ISLAND2 0x005255a8
int FUN_005255a8(struct Vector3* a, struct sUnk00521c20* b)
{
	int kind;
	int start;
	int index;
	int goal;

	kind = 1;
	goal = FUN_005218e9(kind, &b->unk0x10);
	if (goal != b->unk0x1c || b->unk0x0c == -1) {
		start = FUN_005218e9(kind, &b->unk0x00);
		b->unk0x1c = goal;
		b->unk0x98 = FUN_00521558(kind, start, b->unk0x1c, b->unk0x20);
		b->unk0x0c = 0;
	}
	index = b->unk0x20[b->unk0x0c];
	if (FUN_00521a5d(&b->unk0x00, FUN_00521a4a(index), 25.0f)) {
		if (index == b->unk0x20[b->unk0x98 - 1])
			return 1;
		b->unk0x0c++;
	}
	index = b->unk0x20[b->unk0x0c];
	*a = *FUN_00521a4a(index);
	return 0;
}

// FUNCTION: ISLAND2 0x005256d9
int FUN_005256d9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00524a20* pThis = (struct sUnk00524a20*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005256f3
int FUN_005256f3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00524a20* pThis = (struct sUnk00524a20*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0052570d
int FUN_0052570d(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00524a20* pThis = (struct sUnk00524a20*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk00524a20, unk0x18);
}

// FUNCTION: ISLAND2 0x00525732
int FUN_00525732(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00524a20* pThis = (struct sUnk00524a20*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk00524a20, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0052576e
struct sUnk0041abfe* FUN_0052576e(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00521cd4* pData = (struct sUnk00521cd4*) b;
	int navLinks[50];
	int linkCount;
	struct sUnk00524a20* pThis;

	if (!c) {
		pThis = (struct sUnk00524a20*) FUN_0041c028(sizeof(struct sUnk00524a20), 1, FILE_NAME, 810);
		pThis->unk0x00.unk0x04 = &g_unk0x008c5e40;
	}
	else
		pThis = (struct sUnk00524a20*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	linkCount = FUN_005219bb(1, navLinks);
	if (linkCount == 6) {
		pThis->unk0x100[0][0] = navLinks[0];
		pThis->unk0x100[0][1] = navLinks[1];
		pThis->unk0x100[1][0] = navLinks[2];
		pThis->unk0x100[1][1] = navLinks[3];
		pThis->unk0x100[2][0] = navLinks[4];
		pThis->unk0x100[2][1] = navLinks[5];
	}
	pThis->unk0x18.unk0x1c = pThis->unk0x100[0][1];
	pThis->unk0x18.unk0x0c = -1;
	pThis->unk0x18.unk0x00 = *FUN_00521a4a(pThis->unk0x18.unk0x1c);
	*&a->unk0x0c.position = pThis->unk0x18.unk0x00;
	pThis->unk0xe8 = 0;
	pThis->unk0xe8 = 0;
	pThis->unk0xf4 = 4.0f;
	pThis->unk0xf8 = 4.0f;
	pThis->unk0xfc = 0.0f;
	pThis->unk0x118 = 0;
	pThis->unk0xb4 = *pData;
	FUN_00521cd4(&pThis->unk0xb4);
	FUN_004232a3(a->unk0x08, 3, 0.0f);
	return &pThis->unk0x00;
}
