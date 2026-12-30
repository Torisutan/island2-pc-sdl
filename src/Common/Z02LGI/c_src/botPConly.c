#include <string.h>

#include "Common/Z02LGI/c_hdrs/botPConly.h"
#include "DrawHUD.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk008765e0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\botPConly.c"

struct sUnk0041af55 g_unk0x008ba530 = {FUN_004d7fd0, FUN_004d82a5, FUN_004d8567, FUN_004d8409, FUN_004d846a, FUN_004d8445};

// FUNCTION: ISLAND2 0x004d7fd0
int FUN_004d7fd0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d7fd0* pThis = (struct sUnk004d7fd0*) b;
	float value;
	struct Vector3 diff;
	float turn;
	int state;
	struct Vector3 vec;
	float distSq;
	struct Vector3* point;

	if (!(d & 2)) {
		if (a->unk0x0c.y < 96.0f) {
			diff.x = pThis->unk0x1c->unk0x0c.x - a->unk0x0c.x;
			diff.y = pThis->unk0x1c->unk0x0c.y - a->unk0x0c.y;
			diff.z = pThis->unk0x1c->unk0x0c.z - a->unk0x0c.z;
			distSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
			if (distSq < 576.0f)
				FUN_0086d549(pThis->unk0x1c->unk0x5c, 0x20, 0);
		}
		return 0;
	}
	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc) {
		point = FUN_004478d8(1, pThis->unk0x14[pThis->unk0x28]);
		FUN_004476d1(c->unk0x10, point);
		FUN_004232a3(a->unk0x08, 280, 0.0f);
		pThis->unk0x24 = 0.0f;
		pThis->unk0x2b = 0;
	}
	COPY_POSITION(vec, a);
	turn = a->unk0x50;
	state = FUN_00447390(c->unk0x10, &vec, &turn, &value);
	if (state == -1 || pThis->unk0x2a) {
		if (pThis->unk0x28 == 1) {
			FUN_0041158c(pThis->unk0x00.unk0x00, 2);
			FUN_00447297(c->unk0x10, a, pThis->unk0x14[pThis->unk0x28]);
			pThis->unk0x28 = 0;
			pThis->unk0x2b = 0;
			pThis->unk0x2a = 0;
		}
		else {
			pThis->unk0x28 = 1;
			point = FUN_004478d8(1, pThis->unk0x14[pThis->unk0x28]);
			FUN_004476d1(c->unk0x10, point);
			pThis->unk0x2b = 0;
			pThis->unk0x2a = 0;
		}
	}
	else {
		a->unk0x50 = turn;
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, vec.x, vec.y, vec.z);
		FUN_008765e0(c);
	}
	COPY_ROW(vec, a->unk0x0c, 2);
	vec.x *= -1.0f;
	vec.y *= -1.0f;
	vec.z *= -1.0f;
	vec.y = 4.0f;
	c->unk0x20.unk0x00 = vec;
	pThis->unk0x20 = a->unk0x0c.y;
	return 1;
}

// FUNCTION: ISLAND2 0x004d82a5
int FUN_004d82a5(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d7fd0* pThis = (struct sUnk004d7fd0*) b;
	int current = FUN_0042332b(a->unk0x08);
	struct sUnk0044406e* ai = a->unk0x5c;
	struct sUnk0087d84e* state = (struct sUnk0087d84e*) ai->unk0x00;
	float diff = pThis->unk0x20 - a->unk0x0c.y;

	if (state->unk0x36 || (pThis->unk0x2b && diff > 0.04f)) {
		pThis->unk0x24 = 0.0f;
		pThis->unk0x2b = 1;
		if (current != 149)
			FUN_004232a3(a->unk0x08, 149, 0.0f);
		else
			FUN_0042336a(a->unk0x08, 1.0f);
	}
	else {
		pThis->unk0x24 += PER_FRAME(1.0f);
		if (current != 280 && pThis->unk0x24 > 20.0f) {
			if (pThis->unk0x2b) {
				pThis->unk0x2b = 0;
				pThis->unk0x2a = 1;
				FUN_0041153b(pThis->unk0x00.unk0x00, 0x11000);
			}
			else
				FUN_004232a3(a->unk0x08, 280, 0.0f);
		}
		else
			FUN_0042336a(a->unk0x08, 1.0f);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004d8409
int FUN_004d8409(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d7fd0* pThis = (struct sUnk004d7fd0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d8445
int FUN_004d8445(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d7fd0* pThis = (struct sUnk004d7fd0*) a;

	*b = &pThis->unk0x20;
	return SAVED_TO(0x2c, 0x20);
}

// FUNCTION: ISLAND2 0x004d846a
int FUN_004d846a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d7fd0* pThis = (struct sUnk004d7fd0*) a;

	memcpy(&pThis->unk0x20, b, SAVED_TO(0x2c, 0x20));
	return 1;
}

// FUNCTION: ISLAND2 0x004d84a3
struct sUnk0041abfe* FUN_004d84a3(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004d84a3* pData = (struct sUnk004d84a3*) b;
	struct sUnk004d7fd0* pThis;
	struct sUnk0044406e* pInfo = a->unk0x5c;

	if (!c) {
		pThis = (struct sUnk004d7fd0*) FUN_0041c028(sizeof(struct sUnk004d7fd0), 1, FILE_NAME, 339);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba530;
	}
	else
		pThis = (struct sUnk004d7fd0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14[1] = pData->unk0x04;
	pThis->unk0x14[0] = pData->unk0x00;
	pThis->unk0x28 = 0;
	pThis->unk0x2a = 0;
	pThis->unk0x2b = 0;
	pThis->unk0x1c = pData->unk0x08;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d8567
int FUN_004d8567(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d7fd0* pThis = (struct sUnk004d7fd0*) b;

	FUN_0041c050(b);
	return 1;
}
