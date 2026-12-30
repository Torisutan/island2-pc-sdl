#include <math.h>
#include <string.h>

#include "Common/z08BKD/c_hdrs/AnchBeh.h"
#include "Common/z08BKD/c_hdrs/BKDCmon.h"
#include "Common/z08BKD/c_hdrs/BrkBeh.h"
#include "Common/z08BKD/c_hdrs/CannBeh.h"
#include "Common/z08BKD/c_hdrs/CBallBeh.h"
#include "Common/z08BKD/c_hdrs/ClamBeh.h"
#include "Common/z08BKD/c_hdrs/FishBeh.h"
#include "Common/z08BKD/c_hdrs/GameLoop.h"
#include "Common/z08BKD/c_hdrs/OctoBeh.h"
#include "Common/z08BKD/c_hdrs/PageBeh.h"
#include "Common/z08BKD/c_hdrs/PiroBeh.h"
#include "Common/z08BKD/c_hdrs/SwimBeh.h"
#include "Common/z08BKD/c_hdrs/unk0051ea90.h"
#include "Common/z08BKD/c_hdrs/unk00533070.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00411490.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk00881810.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z08BKD\\c_src\\SwimBeh.c"

struct sUnk00401b8e* g_unk0x05d4c768[30];
struct sUnk00526828* g_unk0x05d4c7e0;
struct sUnk0041af55 g_unk0x008c5fc8 = {FUN_00526828, FUN_00528304, 0, 0, FUN_0052835d, FUN_00528338};

// FUNCTION: ISLAND2 0x005267d0
int FUN_005267d0(struct sUnk00401b8e* a, struct Vector3** b)
{
	struct sUnk00526828* pThis;

	pThis = (struct sUnk00526828*) a->unk0x5c->unk0x00;
	*b = pThis->unk0x88;
	return pThis->unk0x24;
}

// FUNCTION: ISLAND2 0x005267fd
int FUN_005267fd(struct sUnk00401b8e* a)
{
	struct sUnk00526828* pThis;

	pThis = (struct sUnk00526828*) a->unk0x5c->unk0x00;
	return !!pThis->unk0x104;
}

// FUNCTION: ISLAND2 0x00526828
int FUN_00526828(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	int way;
	float ratio;
	float yawDiff;
	float yaw;
	int actorId;
	struct Vector3 facing;
	struct Vector3 push;
	int inShell;
	struct Vector3 hitSide;
	float accel;
	int hitWall;
	float length;
	struct Vector3 newPos;
	float timeDiff;
	float steering;
	struct Vector3 resist;
	struct Vector3 nextBox[4];
	int count;
	struct sUnk00521cd4* motion;
	int thisIdx;
	struct Vector3 drag;
	struct Vector3 newHull[4];
	struct sUnk00401b8e* theActor;
	struct Vector3 position;
	struct Vector3 bodyRot;
	int hitKind;
	int randValue;
	int clamSolid;
	float speed;
	struct Vector3 contact;
	struct Vector3 vel;
	struct sUnk00401b8e* hits[32];

	g_unk0x05d4c7e0 = (struct sUnk00526828*) b;
	motion = &g_unk0x05d4c7e0->unk0xbc;
	timeDiff = FUN_00520fc2();
	steering = 0.0f;
	accel = 0.0f;
	if (g_unk0x00975e7c && g_unk0x05d4c7e0->unk0x108 == 0.0f) {
		if (g_unk0x00975e7c & 1)
			steering -= motion->unk0x24;
		if (g_unk0x00975e7c & 2)
			steering += motion->unk0x24;
		if (g_unk0x00975e7c & 4)
			accel += motion->unk0x2c;
		if (g_unk0x00975e7c & 8)
			accel -= motion->unk0x2c;
	}
	position.x = a->unk0x0c.x;
	position.y = a->unk0x0c.y;
	position.z = a->unk0x0c.z;
	resist.z = SCALED(motion->unk0x00.z, motion->unk0x28);
	motion->unk0x00.z += (steering + resist.z) * timeDiff;
	bodyRot.z = SCALED(motion->unk0x00.z, timeDiff) + motion->unk0x0c.z;
	bodyRot.z = FUN_00521134(bodyRot.z);
	facing.x = cos(bodyRot.z + PI / 2);
	facing.y = sin(bodyRot.z + PI / 2);
	facing.z = 0.0f;
	push.x = facing.x * accel;
	push.y = facing.y * accel;
	drag.x = SCALED(motion->unk0x18.x, motion->unk0x30);
	drag.y = SCALED(motion->unk0x18.y, motion->unk0x30);
	motion->unk0x18.x += (push.x + drag.x) * timeDiff;
	motion->unk0x18.y += (push.y + drag.y) * timeDiff;
	length = sqrt(motion->unk0x18.x * motion->unk0x18.x + motion->unk0x18.y * motion->unk0x18.y + motion->unk0x18.z * motion->unk0x18.z);
	newPos.x = SCALED(motion->unk0x18.x, timeDiff) + position.x;
	newPos.y = SCALED(motion->unk0x18.y, timeDiff) + position.y;
	newPos.z = 10.0f;
	if (newPos.y > 86.5f) {
		FUN_00527c56(a);
		newPos.y = 86.5f;
		FUN_0042a1a0(g_unk0x05d4c824);
		FUN_0042a1b0(g_unk0x05d4c808);
		thisIdx = (int) FUN_004209ae(PER_FRAME(60.0f));
		if (thisIdx > PER_FRAME(50.0f))
			FUN_0042a1a0(g_unk0x05d4c840);
		else if (thisIdx < PER_FRAME(10.0f))
			FUN_0042a1a0(g_unk0x05d4c83c);
		g_unk0x05d4c7e0->unk0x121 = 1;
	}
	else {
		if (!g_unk0x05d4c7e0->unk0x124)
			FUN_0042a1a0(g_unk0x05d4c804);
		else {
			g_unk0x05d4c7e0->unk0x124++;
			if (g_unk0x05d4c7e0->unk0x124 > PER_FRAME(180.0f))
				g_unk0x05d4c7e0->unk0x124 = 0;
		}
		FUN_0042a1b0(g_unk0x05d4c824);
		if (g_unk0x05d4c7e0->unk0x121) {
			FUN_0042a1a0(g_unk0x05d4c80c);
			g_unk0x05d4c7e0->unk0x121 = 0;
		}
		if (newPos.y < 86.5f && newPos.y > 0.0f) {
			FUN_0042a1a0(g_unk0x05d4c808);
			FUN_0042a1b0(g_unk0x05d4c854);
		}
		else if (newPos.y < 0.0f && newPos.y > -100.0f) {
			FUN_0042a1a0(g_unk0x05d4c854);
			FUN_0042a1b0(g_unk0x05d4c808);
			FUN_0042a1b0(g_unk0x05d4c810);
		}
		else if (newPos.y < -100.0f) {
			FUN_0042a1a0(g_unk0x05d4c810);
			FUN_0042a1b0(g_unk0x05d4c854);
		}
	}
	FUN_00520880(newHull, g_unk0x05d4c7e0->unk0x28[g_unk0x05d4c7e0->unk0x1c], g_unk0x05d4c7e0->unk0x24, bodyRot.z + PI / 2);
	for (thisIdx = 0; thisIdx < g_unk0x05d4c7e0->unk0x24; thisIdx++) {
		newHull[thisIdx].x += newPos.x;
		newHull[thisIdx].y += newPos.y;
	}
	hitKind = FUN_00520715(newHull, 4, &theActor);
	switch (hitKind) {
	case 2:
		FUN_00527ac1(a);
		FUN_00522370(a, &motion->unk0x18);
		g_unk0x05d4c7e0->unk0x10c = 2.0f;
		g_unk0x05d4c7e0->unk0x108 = 2.0f;
		randValue = (int) FUN_004209ae(2.0f);
		if (randValue >= 1)
			FUN_0042a1a0(g_unk0x05d4c818);
		else
			FUN_0042a1a0(g_unk0x05d4c81c);
		FUN_00421c4d(g_unk0x05d4a4c4, "CASGBD05", &g_unk0x05d4a4c8);
		FUN_0041dd01(g_unk0x05d4a4c8, -1);
		break;
	case 1:
		FUN_00527ac1(a);
		FUN_00522370(a, &motion->unk0x18);
		break;
	case 3:
		FUN_00527ac1(a);
		FUN_00522370(a, &motion->unk0x18);
		break;
	case 4:
		if (FUN_005233c4(theActor)) {
			FUN_005233ec(theActor);
			FUN_00527ac1(a);
		}
		break;
	}
	hitWall = inShell = clamSolid = 0;
	count = FUN_00520977(newHull, 4, a, &hitSide, &contact, hits, g_unk0x05d4c768);
	for (thisIdx = 0; thisIdx < count; thisIdx++) {
		actorId = FUN_005278e4(hits[thisIdx]);
		switch (actorId) {
		case 0:
			hitWall = 1;
			break;
		case 1:
			FUN_00527b97(a, hits[thisIdx]);
			break;
		case 2:
			FUN_00527cd9(a, hits[thisIdx]);
			break;
		case 7:
			FUN_005240d0(&g_unk0x00975e44[69], &position, &motion->unk0x18);
			FUN_0042a1a0(g_unk0x05d4c7ec);
			FUN_00527ac1(a);
			break;
		case 3:
			FUN_00524630(&g_unk0x00975e44[54], &position, &motion->unk0x18);
			FUN_0052782e(&position, &contact, &vel, &motion->unk0x00.z);
			FUN_0042a1a0(g_unk0x05d4c820);
			FUN_00527ac1(a);
			break;
		case 4:
			FUN_0042a1a0(g_unk0x05d4c82c);
			inShell = 1;
			break;
		case 5:
			FUN_0042a1a0(g_unk0x05d4c828);
			clamSolid = 1;
			break;
		case 6:
			FUN_0042a1a0(g_unk0x05d4c814);
			FUN_005227d8(hits[thisIdx], &motion->unk0x18);
			FUN_0052782e(&position, &contact, &vel, &motion->unk0x00.z);
			FUN_0052280d(hits[thisIdx]);
			FUN_00522e40(&g_unk0x00975e44[57], hits[thisIdx]);
			FUN_00527ac1(a);
			break;
		}
	}
	if (FUN_00523920(&g_unk0x00975e44[52])) {
		inShell = 1;
		clamSolid = 0;
		if (!g_unk0x05d4c7e0->unk0xb8) {
			FUN_0042a1a0(g_unk0x05d4c800);
			g_unk0x05d4c7e0->unk0xb8 = 1;
		}
	}
	else {
		FUN_0042a1b0(g_unk0x05d4c800);
		g_unk0x05d4c7e0->unk0xb8 = 0;
	}
	if (inShell)
		FUN_00523960(&g_unk0x00975e44[52], &position, &motion->unk0x18, bodyRot.z, &motion->unk0x00.z);
	if (clamSolid)
		hitWall = 1;
	if (hitWall)
		g_unk0x05d4c7e0->unk0x100++;
	if (g_unk0x05d4c7e0->unk0x100 == 2) {
		g_unk0x05d4c7e0->unk0x100 = 0;
		a->unk0x0c.x = g_unk0x05d4c7e0->unk0xf0.x;
		a->unk0x0c.y = g_unk0x05d4c7e0->unk0xf0.y;
		a->unk0x0c.z = 10.0f;
		motion->unk0x0c.z = g_unk0x05d4c7e0->unk0xfc;
		motion->unk0x18.x = 0.0f;
		motion->unk0x18.y = 0.0f;
		motion->unk0x00.z = 0.0f;
	}
	else if (hitWall) {
		yaw = (float) atan2(hitSide.x, hitSide.z);
		FUN_0042a1a0(g_unk0x05d4c7fc);
		way = FUN_0052102d(yaw, bodyRot.z, &ratio, &yawDiff);
		if (way == 1)
			motion->unk0x00.z -= (1.0f - ratio) * 2.0f;
		if (way == -1)
			motion->unk0x00.z += (1.0f - ratio) * 2.0f;
		motion->unk0x18.x = (1.0f - ratio) * 2.8f * hitSide.x;
		motion->unk0x18.y = (1.0f - ratio) * 2.8f * hitSide.y;
	}
	else {
		if (g_unk0x05d4c7e0->unk0x1c != g_unk0x05d4c7e0->unk0x20) {
			if (!g_unk0x05d4c7e0->unk0x20)
				g_unk0x05d4c7e0->unk0x1c = 0;
			else {
				FUN_00520880(nextBox, g_unk0x05d4c7e0->unk0x28[1], g_unk0x05d4c7e0->unk0x24, bodyRot.z + PI / 2);
				for (thisIdx = 0; thisIdx < g_unk0x05d4c7e0->unk0x24; thisIdx++) {
					nextBox[thisIdx].x += newPos.x;
					nextBox[thisIdx].y += newPos.y;
				}
				count = FUN_00520977(nextBox, 4, a, &hitSide, &contact, hits, g_unk0x05d4c768);
				if (!count)
					g_unk0x05d4c7e0->unk0x1c = 1;
			}
		}
		g_unk0x05d4c7e0->unk0x100 = 0;
		g_unk0x05d4c7e0->unk0xf0 = newPos;
		g_unk0x05d4c7e0->unk0xfc = bodyRot.z;
		a->unk0x0c.x = newPos.x;
		a->unk0x0c.y = newPos.y;
		a->unk0x0c.z = 10.0f;
		motion->unk0x0c.z = bodyRot.z;
		a->unk0x54 = bodyRot.z;
		a->unk0x50 = -bodyRot.z;
		memcpy(g_unk0x05d4c7e0->unk0x88, newHull, 48);
		if (!g_unk0x05d4c7e0->unk0x118)
			FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
		else
			FUN_004221e4(&g_unk0x00975e44[6].unk0x0c, a->unk0x4c, 0.0f, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	}
	FUN_00527fce(a);
	FUN_005280c6(a);
	FUN_0052818a(a);
	if (g_unk0x05d4c7e0->unk0x108 == 0.0f)
		FUN_0042336a(a->unk0x08, 1.0f);
	FUN_0042336a(g_unk0x00975e44[6].unk0x08, 1.0f);
	if (g_unk0x05d4c7e0->unk0x122) {
		speed = FUN_0042333f(a->unk0x08);
		if (speed >= 16.0f) {
			FUN_0042a1b0(g_unk0x05d4c830);
			FUN_0042a1a0(g_unk0x05d4c7f4);
		}
		else {
			FUN_0042a1b0(g_unk0x05d4c7f4);
			FUN_0042a1a0(g_unk0x05d4c830);
		}
	}
	return 2;
}

// FUNCTION: ISLAND2 0x0052782e
void FUN_0052782e(struct Vector3* a, struct Vector3* b, struct Vector3* c, float* d)
{
	struct Vector3 delta;
	float dot;
	struct Vector3 vel;

	vel = *c;
	FUN_00881810(&vel);
	delta.x = a->x - b->x;
	delta.y = a->y - b->y;
	delta.z = a->z - b->z;
	dot = vel.x * delta.x + vel.y * delta.y + vel.z * delta.z;
	if (dot > 0.0f)
		*d = DEGREES(90);
	else
		*d = -1.5707879f;
}

// FUNCTION: ISLAND2 0x005278e4
int FUN_005278e4(struct sUnk00401b8e* a)
{
	if (a == &g_unk0x00975e44[1])
		return 0;
	if (a == &g_unk0x00975e44[57])
		return 0;
	if (a == &g_unk0x00975e44[72])
		return 0;
	if (a == &g_unk0x00975e44[69])
		return 7;
	if (a == &g_unk0x00975e44[51] || a == &g_unk0x00975e44[89] || a == &g_unk0x00975e44[90] || a == &g_unk0x00975e44[91] || a == &g_unk0x00975e44[92])
		return 1;
	if (a == &g_unk0x00975e44[82])
		return 2;
	if (a == &g_unk0x00975e44[54])
		return 3;
	if (a == &g_unk0x00975e44[52])
		return 4;
	if (a == &g_unk0x00975e44[53])
		return 5;
	if (a == &g_unk0x00975e44[67] || a == &g_unk0x00975e44[56] || a == &g_unk0x00975e44[59] || a == &g_unk0x00975e44[60] || a == &g_unk0x00975e44[61] || a == &g_unk0x00975e44[62] || a == &g_unk0x00975e44[63] || a == &g_unk0x00975e44[64] || a == &g_unk0x00975e44[65] || a == &g_unk0x00975e44[66])
		return 6;
	return -1;
}

// FUNCTION: ISLAND2 0x00527ac1
void FUN_00527ac1(struct sUnk00401b8e* a)
{
	struct Vector3 pos;
	struct sUnk00526828* pData;

	pData = (struct sUnk00526828*) a->unk0x5c->unk0x00;
	if (pData->unk0x104) {
		FUN_0042a1a0(g_unk0x05d4c850);
		pos.x = -1.0f;
		pos.y = 4.0f;
		pos.z = 0.0f;
		FUN_004227e6(&pos, &a->unk0x0c, &pos);
		pos.x += a->unk0x0c.x;
		pos.y += a->unk0x0c.y;
		pos.z += a->unk0x0c.z;
		FUN_00525b81(pData->unk0x104, &pos);
		pData->unk0x104 = 0;
		FUN_00527d99(0);
		pData->unk0x20 = 0;
	}
}

// FUNCTION: ISLAND2 0x00527b97
void FUN_00527b97(struct sUnk00401b8e* a, struct sUnk00401b8e* b)
{
	struct sUnk00526828* pThis;

	pThis = (struct sUnk00526828*) a->unk0x5c->unk0x00;
	if (!pThis->unk0x104 && FUN_00525b1b(b)) {
		pThis->unk0x104 = b;
		FUN_00527d99(2);
		FUN_0042a1a0(g_unk0x05d4c848);
		pThis->unk0x20 = 1;
		if (b == &g_unk0x00975e44[92]) {
			FUN_005233a0(&g_unk0x00975e44[21]);
			FUN_005233a0(&g_unk0x00975e44[22]);
			FUN_005233a0(&g_unk0x00975e44[24]);
		}
	}
}

// FUNCTION: ISLAND2 0x00527c56
void FUN_00527c56(struct sUnk00401b8e* a)
{
	struct sUnk00526828* pThis;

	pThis = (struct sUnk00526828*) a->unk0x5c->unk0x00;
	if (pThis->unk0x104) {
		FUN_00525c8c(pThis->unk0x104);
		FUN_0042a1a0(g_unk0x05d4c858);
		FUN_0051f00b(pThis->unk0x104);
		pThis->unk0x104 = 0;
		FUN_00527d99(0);
		pThis->unk0x20 = 0;
	}
}

// FUNCTION: ISLAND2 0x00527cd9
void FUN_00527cd9(struct sUnk00401b8e* a, struct sUnk00401b8e* b)
{
	FUN_00525950(b);
	FUN_0042a1a0(g_unk0x05d4c838);
	FUN_004114b7(194, 1);
	FUN_0051f259();
}

// FUNCTION: ISLAND2 0x00527d14
void FUN_00527d14(int a)
{
	float frame;

	frame = FUN_0042333f(g_unk0x00975e44[5].unk0x08);
	switch (a) {
	case 0:
		FUN_004232a3(g_unk0x00975e44[5].unk0x08, 1, frame);
		break;
	case 1:
		FUN_004232a3(g_unk0x00975e44[5].unk0x08, 2, frame);
		break;
	}
}

// FUNCTION: ISLAND2 0x00527d99
void FUN_00527d99(int a)
{
	struct sUnk00425a90* texture;

	switch (a) {
	case 0:
		texture = FUN_00425a90(g_unk0x00975e78[3].unk0x08, 8);
		FUN_004258d0(g_unk0x00975e44[5].unk0x04, texture, 20, 8);
		FUN_004232a3(g_unk0x00975e44[5].unk0x08, 1, 0.0f);
		break;
	case 2:
		texture = FUN_00425a90(g_unk0x00975e78[3].unk0x08, 3);
		FUN_004258d0(g_unk0x00975e44[5].unk0x04, texture, 20, 8);
		FUN_004232a3(g_unk0x00975e44[5].unk0x08, 2, 0.0f);
		break;
	case 1:
		texture = FUN_00425a90(g_unk0x00975e78[3].unk0x08, 8);
		FUN_004258d0(g_unk0x00975e44[5].unk0x04, texture, 20, 8);
		FUN_004232a3(g_unk0x00975e44[5].unk0x08, 2, 0.0f);
		break;
	case 3:
		texture = FUN_00425a90(g_unk0x00975e78[3].unk0x08, 4);
		FUN_004258d0(g_unk0x00975e44[6].unk0x04, texture, 0, 0);
		g_unk0x05d4c7e0->unk0x122 = 0;
		break;
	case 4:
		FUN_00425910(g_unk0x00975e44[6].unk0x04, 0);
		break;
	}
}

// FUNCTION: ISLAND2 0x00527f33
void FUN_00527f33(struct sUnk00526828* a, int b)
{
	a->unk0x118 = b;
	switch (b) {
	case 1:
		g_unk0x00975e44[6].unk0x60 |= 2;
		g_unk0x00975e44[5].unk0x60 &= ~2;
		return;
	}
	g_unk0x00975e44[6].unk0x60 &= ~2;
	g_unk0x00975e44[5].unk0x60 |= 2;
}

// FUNCTION: ISLAND2 0x00527fce
void FUN_00527fce(struct sUnk00401b8e* a)
{
	struct sUnk00526828* pThis;

	pThis = (struct sUnk00526828*) a->unk0x5c->unk0x00;
	if (pThis->unk0x10c != 0.0f) {
		if (pThis->unk0x118 != 1) {
			FUN_00527f33(pThis, 1);
			pThis->unk0x114 = 0;
			FUN_00527d99(4);
		}
		if (pThis->unk0x114)
			FUN_00527d99(3);
		else
			FUN_00527d99(4);
		pThis->unk0x114 ^= 1;
		pThis->unk0x10c -= FUN_00520fc2();
		if (pThis->unk0x10c < 0.0f) {
			pThis->unk0x10c = 0.0f;
			FUN_00527f33(pThis, 0);
			pThis->unk0x122 = 1;
		}
	}
}

// FUNCTION: ISLAND2 0x005280c6
void FUN_005280c6(struct sUnk00401b8e* a)
{
	struct sUnk00526828* pThis;

	pThis = (struct sUnk00526828*) a->unk0x5c->unk0x00;
	if (pThis->unk0x110 != 0.0f) {
		pThis->unk0x110 -= FUN_00520fc2();
		if (pThis->unk0x110 < 0.0f)
			pThis->unk0x110 = 0.0f;
	}
	if (pThis->unk0x108 != 0.0f) {
		pThis->unk0x108 -= FUN_00520fc2();
		if (pThis->unk0x108 < 0.0f)
			pThis->unk0x108 = 0.0f;
	}
}

// FUNCTION: ISLAND2 0x0052818a
void FUN_0052818a(struct sUnk00401b8e* a)
{
	struct sUnk00526828* pThis;
	struct sUnk00401b8e* bricks[5];
	struct Vector3 delta;
	int i;
	struct Vector3* pTarget;
	struct Vector3* position;
	float distance;

	pThis = (struct sUnk00526828*) a->unk0x5c->unk0x00;
	if (!pThis->unk0x104) {
		bricks[0] = &g_unk0x00975e44[51];
		bricks[1] = &g_unk0x00975e44[89];
		bricks[2] = &g_unk0x00975e44[90];
		bricks[3] = &g_unk0x00975e44[91];
		bricks[4] = &g_unk0x00975e44[92];
		position = &a->unk0x0c.position;
		for (i = 0; i < 5; i++) {
			pTarget = &bricks[i]->unk0x0c.position;
			delta.x = pTarget->x - position->x;
			delta.y = pTarget->y - position->y;
			delta.z = pTarget->z - position->z;
			distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
			if (distance < 100.0f) {
				if (pThis->unk0x11c != 1 || pThis->unk0x118 == 1) {
					FUN_00527d14(1);
					pThis->unk0x11c = 1;
				}
				break;
			}
		}
		if (i == 5 && (pThis->unk0x11c || pThis->unk0x118 == 1)) {
			FUN_00527d14(0);
			pThis->unk0x11c = 0;
		}
	}
}

// FUNCTION: ISLAND2 0x00528304
int FUN_00528304(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00526828* pThis = (struct sUnk00526828*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0052831e
int FUN_0052831e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00526828* pThis = (struct sUnk00526828*) b;

	return 1;
}

static const struct FilePart saved00526828[] = {
	FILE_PART(0x18, struct sUnk00526828, unk0x18),
	FILE_POINTER(0x104, struct sUnk00526828, unk0x104)
};

// FUNCTION: ISLAND2 0x00528338
int FUN_00528338(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00526828* pThis = (struct sUnk00526828*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x128, saved00526828, PART_COUNT(saved00526828));
}

// FUNCTION: ISLAND2 0x0052835d
int FUN_0052835d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00526828* pThis = (struct sUnk00526828*) a;

	LoadLayout(pThis, b, 0x128, saved00526828, PART_COUNT(saved00526828));
	return 1;
}

// FUNCTION: ISLAND2 0x00528399
struct sUnk0041abfe* FUN_00528399(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00521cd4* pData = (struct sUnk00521cd4*) b;
	struct sUnk00526828* pThis;

	if (!c) {
		pThis = (struct sUnk00526828*) FUN_0041c028(sizeof(struct sUnk00526828), 1, FILE_NAME, 1725);
		pThis->unk0x00.unk0x04 = &g_unk0x008c5fc8;
		pThis->unk0x18 = FUN_00429900("bubble01.par", &a->unk0x0c, 0.0f, 4.0f, 0.0f, 0.0f, -PI, 0.0f, 2, 1, 1);
		FUN_004299f0(pThis->unk0x18, &g_unk0x00975e44[1]);
		g_unk0x00975e44[93].unk0x60 |= 0x20;
		FUN_004299f0(pThis->unk0x18, &g_unk0x00975e44[93]);
		FUN_004299f0(pThis->unk0x18, &g_unk0x00975e44[52]);
	}
	else {
		FUN_0042a1b0(g_unk0x05d4c810);
		FUN_0042a1b0(g_unk0x05d4c854);
		FUN_0042a1b0(g_unk0x05d4c808);
		FUN_0042a1b0(g_unk0x05d4c824);
		pThis = (struct sUnk00526828*) c;
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0xb8 = 0;
	a->unk0x0c.x = 0.0f;
	a->unk0x0c.y = 82.5f;
	a->unk0x0c.z = 10.0f;
	pThis->unk0x121 = 1;
	COPY_POSITION(pThis->unk0xf0, a);
	pThis->unk0xfc = 0.0f;
	pThis->unk0x1c = 0;
	pThis->unk0x20 = 0;
	FUN_005287cc(pThis);
	pThis->unk0x124 = 0;
	pThis->unk0x104 = 0;
	pThis->unk0x120 = 1;
	pThis->unk0x122 = 1;
	pThis->unk0x100 = 0;
	pThis->unk0x108 = 0.0f;
	pThis->unk0x10c = 0.0f;
	pThis->unk0x110 = 0.0f;
	FUN_00527f33(pThis, 0);
	FUN_00527d99(0);
	pThis->unk0xbc = *pData;
	FUN_00521cd4(&pThis->unk0xbc);
	FUN_004232a3(g_unk0x00975e44[6].unk0x08, 3, 0.0f);
	g_unk0x05d4c768[0] = &g_unk0x00975e44[1];
	g_unk0x05d4c768[1] = &g_unk0x00975e44[54];
	g_unk0x05d4c768[2] = &g_unk0x00975e44[72];
	g_unk0x05d4c768[3] = &g_unk0x00975e44[69];
	g_unk0x05d4c768[4] = &g_unk0x00975e44[52];
	g_unk0x05d4c768[5] = &g_unk0x00975e44[53];
	g_unk0x05d4c768[6] = &g_unk0x00975e44[51];
	g_unk0x05d4c768[7] = &g_unk0x00975e44[89];
	g_unk0x05d4c768[8] = &g_unk0x00975e44[90];
	g_unk0x05d4c768[9] = &g_unk0x00975e44[91];
	g_unk0x05d4c768[10] = &g_unk0x00975e44[92];
	g_unk0x05d4c768[11] = &g_unk0x00975e44[67];
	g_unk0x05d4c768[12] = &g_unk0x00975e44[56];
	g_unk0x05d4c768[13] = &g_unk0x00975e44[59];
	g_unk0x05d4c768[14] = &g_unk0x00975e44[60];
	g_unk0x05d4c768[15] = &g_unk0x00975e44[61];
	g_unk0x05d4c768[16] = &g_unk0x00975e44[62];
	g_unk0x05d4c768[17] = &g_unk0x00975e44[63];
	g_unk0x05d4c768[18] = &g_unk0x00975e44[64];
	g_unk0x05d4c768[19] = &g_unk0x00975e44[65];
	g_unk0x05d4c768[20] = &g_unk0x00975e44[66];
	g_unk0x05d4c768[21] = &g_unk0x00975e44[82];
	g_unk0x05d4c768[22] = &g_unk0x00975e44[57];
	g_unk0x05d4c768[23] = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005287cc
void FUN_005287cc(struct sUnk00526828* a)
{
	a->unk0x24 = 4;
	a->unk0x28[0][0].x = 1.0f;
	a->unk0x28[0][0].y = 4.0f;
	a->unk0x28[0][0].z = 10.0f;
	a->unk0x28[0][1].x = -1.0f;
	a->unk0x28[0][1].y = 4.0f;
	a->unk0x28[0][1].z = 10.0f;
	a->unk0x28[0][2].x = -1.0f;
	a->unk0x28[0][2].y = 0.0f;
	a->unk0x28[0][2].z = 10.0f;
	a->unk0x28[0][3].x = 1.0f;
	a->unk0x28[0][3].y = 0.0f;
	a->unk0x28[0][3].z = 10.0f;
	a->unk0x28[1][0].x = 1.0f;
	a->unk0x28[1][0].y = 7.0f;
	a->unk0x28[1][0].z = 10.0f;
	a->unk0x28[1][1].x = -1.0f;
	a->unk0x28[1][1].y = 7.0f;
	a->unk0x28[1][1].z = 10.0f;
	a->unk0x28[1][2].x = -1.0f;
	a->unk0x28[1][2].y = 0.0f;
	a->unk0x28[1][2].z = 10.0f;
	a->unk0x28[1][3].x = 1.0f;
	a->unk0x28[1][3].y = 0.0f;
	a->unk0x28[1][3].z = 10.0f;
}
