#include <math.h>
#include <string.h>

#include "Common/z08BKD/c_hdrs/AnchBeh.h"
#include "Common/z08BKD/c_hdrs/BKDCmon.h"
#include "Manager.h"
#include "maths.h"
#include "SDMem2.h"
#include "unk00421f40.h"
#include "unk00881810.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z08BKD\\c_src\\AnchBeh.c"

struct sUnk0041af55 g_unk0x008c5df0 = {FUN_005247b7, FUN_005248fe, 0, 0, FUN_00524957, FUN_00524932};

// FUNCTION: ISLAND2 0x00524630
void FUN_00524630(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c)
{
	struct sUnk005247b7* pThis;
	struct Vector3 normal;
	struct Vector3 delta;
	float dot;
	float push;
	struct Vector3* pPosition;
	struct Vector3 reverse;
	float dist;

	pThis = (struct sUnk005247b7*) a->unk0x5c->unk0x00;
	pPosition = &a->unk0x0c.position;
	normal.x = cos(a->unk0x54);
	normal.y = sin(a->unk0x54);
	normal.z = 0.0f;
	reverse.x = -normal.x;
	reverse.y = -normal.y;
	reverse.z = 0.0f;
	delta.x = pPosition->x - b->x;
	delta.y = pPosition->y - b->y;
	delta.z = pPosition->z - b->z;
	dist = sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
	FUN_00881810(&delta);
	dot = delta.x * normal.x + delta.y * normal.y + delta.z * normal.z;
	push = pThis->unk0x18;
	if (push < 0.0f)
		push = -push;
	push *= dist;
	push *= 1.1f;
	if (dot < 0.0f) {
		c->x = normal.x * push;
		c->y = normal.y * push;
		c->z = normal.z * push;
	}
	else {
		c->x = reverse.x * push;
		c->y = reverse.y * push;
		c->z = reverse.z * push;
	}
}

// FUNCTION: ISLAND2 0x005247b7
int FUN_005247b7(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk005247b7* pThis = (struct sUnk005247b7*) b;
	float fAngle;
	float dt;
	float rate;
	float angle;

	dt = FUN_00520fc2();
	angle = a->unk0x54;
	fAngle = angle;
	if (fAngle < 0.0f)
		fAngle = -angle;
	rate = 1.0f - fAngle / DEGREES(25);
	rate += 0.5f;
	if (rate > 1.0f)
		rate = 1.0f;
	rate *= rate * rate;
	pThis->unk0x18 = SCALED(pThis->unk0x1c, rate);
	angle += SCALED(pThis->unk0x18, dt);
	if (pThis->unk0x1c <= 0.0f) {
		if (angle < -0.43633f)
			pThis->unk0x1c = -pThis->unk0x1c;
	}
	else if (angle > DEGREES(25))
		pThis->unk0x1c = -pThis->unk0x1c;
	a->unk0x54 = angle;
	FUN_004221e4(&a->unk0x0c, 0.0f, 0.0f, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	return 1;
}

// FUNCTION: ISLAND2 0x005248fe
int FUN_005248fe(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005247b7* pThis = (struct sUnk005247b7*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00524918
int FUN_00524918(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005247b7* pThis = (struct sUnk005247b7*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00524932
int FUN_00524932(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005247b7* pThis = (struct sUnk005247b7*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x20, 0x18);
}

// FUNCTION: ISLAND2 0x00524957
int FUN_00524957(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005247b7* pThis = (struct sUnk005247b7*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x20, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00524990
struct sUnk0041abfe* FUN_00524990(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk005247b7* pThis;

	if (!c) {
		pThis = (struct sUnk005247b7*) FUN_0041c028(sizeof(struct sUnk005247b7), 1, FILE_NAME, 265);
		pThis->unk0x00.unk0x04 = &g_unk0x008c5df0;
	}
	else
		pThis = (struct sUnk005247b7*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x1c = -0.43633f;
	return &pThis->unk0x00;
}
