#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z02LGI/c_hdrs/Bunny.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "compiler.h"
#include "F_CurveMgr.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008765e0.h"
#include "unk0087ea40.h"
#include "unk008819f0.h"
#include "vectormaths.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\Bunny.c"

struct sUnk0041af55 g_unk0x008a8fa0 = {FUN_0045469b, FUN_00454d9b, FUN_0045514c, FUN_00454e4f, FUN_00454eb0, FUN_00454e8b};

struct Vector3 g_unk0x008a8fb8[3] = {{27.4f, -1.0f, -340.0f}, {20.2f, -1.0f, -336.4f}, {25.6f, -1.0f, -334.5f}};

struct sUnk0041af55 g_unk0x008a8fe0 = {FUN_00455298, FUN_004552d9, FUN_00455cc5, FUN_00455915, FUN_00455a3b, FUN_00455965};

float g_unk0x008a8ff8 = 1e38f;
int g_unk0x008a8ffc = 10;

struct sUnk0041af55 g_unk0x008a9000 = {FUN_00455d04, FUN_00455ee9, FUN_004560c5, FUN_00455f03, FUN_00455f42, FUN_00455f1d};
struct sUnk0041af55 g_unk0x008a9018 = {FUN_00456399, FUN_0045677e, FUN_00456927, FUN_00456798, FUN_004567f9, FUN_004567d4};
struct sUnk0041af55 g_unk0x008a9030 = {FUN_00456957, FUN_00456cec, FUN_00456f81, FUN_00456d06, FUN_00456d67, FUN_00456d42};

int g_unk0x05d4a310;
struct sUnk00401b8e* g_unk0x05d4a314;

// FUNCTION: ISLAND2 0x004540d0
float FUN_004540d0(struct sUnk00401b8e* a, struct sUnk0045469b* b, struct Vector3* c, struct Vector3* d)
{
	float distSq;

	COPY_POSITION(*d, a);
	c->x = b->unk0x14.x - d->x;
	c->y = b->unk0x14.y - d->y;
	c->z = b->unk0x14.z - d->z;
	if (c->x > b->unk0x20)
		return 1e38f;
	if (c->z > b->unk0x20)
		return 1e38f;
	distSq = c->x * c->x + c->y * c->y + c->z * c->z;
	return distSq;
}

// FUNCTION: ISLAND2 0x00454194
void FUN_00454194(struct sUnk00401b8e* a, struct sUnk0045469b* b)
{
	struct Vector3 pos;
	struct Vector3 vec;
	float turn;
	float delta;
	float dist;
	float rate;

	dist = FUN_004540d0(a, b, &vec, &pos);
	if (dist > b->unk0x28) {
		turn = atan2(vec.x, vec.z);
		delta = turn - a->unk0x50;
		if (delta > PI)
			delta -= 2 * PI;
		else if (delta < -PI)
			delta += 2 * PI;
		rate = 0.25f;
		if ((float) fabs(delta) < rate)
			a->unk0x50 = turn;
		else if (delta < 0.0f)
			a->unk0x50 -= rate;
		else
			a->unk0x50 += rate;
		if (a->unk0x50 > PI)
			a->unk0x50 -= 2 * PI;
		else if (a->unk0x50 < -PI)
			a->unk0x50 += 2 * PI;
	}
	else {
		rate = FUN_004209ae(0.2f);
		a->unk0x50 += 0.1f - rate;
	}
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
}

// FUNCTION: ISLAND2 0x00454357
void FUN_00454357(struct sUnk00401b8e* a, struct sUnk0045469b* b)
{
	float turn;
	struct Vector3 vec;

	turn = FUN_0087ea40(a, &g_unk0x008a8fb8[b->unk0x44], &vec);
	a->unk0x50 -= turn;
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
}

// FUNCTION: ISLAND2 0x004543e7
void FUN_004543e7(struct sUnk00401b8e* a, struct sUnk0045469b* b, int c)
{
	switch (c) {
	case 0:
		FUN_004232a3(a->unk0x08, 1, 0.0f);
		break;
	case 1:
		FUN_004232a3(a->unk0x08, 3, 0.0f);
		break;
	case 2:
		FUN_004232a3(a->unk0x08, 2, 0.0f);
		break;
	case 3:
		FUN_004232a3(a->unk0x08, 2, 0.0f);
		break;
	case 4:
	case 5:
		FUN_004232a3(a->unk0x08, 2, 0.0f);
		break;
	case 6:
		FUN_004232a3(a->unk0x08, 4, 0.0f);
		break;
	}
}

// FUNCTION: ISLAND2 0x004544b2
void FUN_004544b2(struct sUnk00401b8e* a, struct sUnk0045469b* b, int c)
{
	switch (c) {
	case 0:
		b->unk0x3c = FUN_004209ae(2.0f);
		break;
	case 1:
		b->unk0x3c = 0;
		break;
	case 2:
		b->unk0x3c = FUN_004209ae(5.0f);
		FUN_00454194(a, b);
		break;
	case 3:
		b->unk0x3c = 100;
		FUN_00454357(a, b);
		break;
	case 6:
		b->unk0x3c = 0;
	}
	FUN_004543e7(a, b, c);
}

// FUNCTION: ISLAND2 0x0045458b
int FUN_0045458b(struct sUnk00401b8e* a, struct sUnk0045469b* b)
{
	float random;
	int next;

	if (b->unk0x34 == 6) {
		b->unk0x34 = b->unk0x38;
		return b->unk0x34;
	}
	if (b->unk0x48 < 10)
		b->unk0x48++;
	else {
		random = FUN_004209ae(1.0f);
		if (random > 0.93f) {
			b->unk0x48 = 0;
			b->unk0x34 = 3;
			b->unk0x44 = FUN_004209ae(3.0f);
			if (b->unk0x44 >= 3)
				b->unk0x44 = 2;
			return b->unk0x34;
		}
	}
	do {
		next = FUN_004209ae(4.0f);
	} while (next == b->unk0x34);
	if (next > 2)
		next = 2;
	if (b->unk0x34 == next)
		next = -1;
	else
		b->unk0x34 = next;
	return next;
}

// FUNCTION: ISLAND2 0x0045469b
int FUN_0045469b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0045469b* pThis = (struct sUnk0045469b*) b;
	int action = -1;
	int current = pThis->unk0x34;
	struct Vector3 to;
	float rate = -1.0f;
	float turn;
	float dist;
	int hole;
	float h;
	struct Vector3 ahead;
	struct Vector3 from = UNSET_VECTOR;
	int bEnded = UNSET_INT;

	if (c->unk0x18 < 256.0f)
		pThis->unk0x40 = 0;
	if (pThis->unk0x40 <= 100) {
		if (pThis->unk0x34 <= 3 && g_unk0x00975e80 & 0x40 && c->unk0x18 < 64.0f) {
			pThis->unk0x38 = pThis->unk0x34;
			g_unk0x05d4a310++;
			action = 6;
			pThis->unk0x34 = action;
			FUN_00429ff0(g_unk0x05d49e04, &g_unk0x00975e44[16].unk0x0c.x);
			FUN_004544b2(a, pThis, action);
		}
		switch (pThis->unk0x34) {
		case 0:
		case 1:
		case 6:
			bEnded = FUN_0042336a(a->unk0x08, 1.0f);
			break;
		case 2:
		case 3:
		case 4:
		case 5:
			bEnded = FUN_0042336a(a->unk0x08, 2.0f);
			break;
		}
		if (bEnded) {
			pThis->unk0x3c--;
			if (pThis->unk0x3c < 0) {
				action = FUN_0045458b(a, pThis);
				FUN_004544b2(a, pThis, action);
			}
			else if (pThis->unk0x34 == 2)
				FUN_00454194(a, pThis);
		}
		switch (pThis->unk0x34) {
		case 2:
			dist = FUN_004540d0(a, pThis, &to, &from);
			if (dist > pThis->unk0x24) {
				turn = atan2(to.x, to.z);
				if ((float) fabs(a->unk0x50 - turn) > 0.1f) {
					a->unk0x50 = turn;
					FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
				}
			}
			rate = pThis->unk0x30;
			break;
		case 3:
			COPY_POSITION(from, a);
			to.x = g_unk0x008a8fb8[pThis->unk0x44].x - from.x;
			to.y = g_unk0x008a8fb8[pThis->unk0x44].y - from.y;
			to.z = g_unk0x008a8fb8[pThis->unk0x44].z - from.z;
			if ((float) fabs(to.x) < pThis->unk0x2c && (float) fabs(to.z) < pThis->unk0x2c) {
				pThis->unk0x34 = 4;
				a->unk0x4c = 0.75f;
				FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
			}
			rate = pThis->unk0x30 * 1.5f;
			break;
		case 4:
			COPY_POSITION(from, a);
			h = g_unk0x008a8fb8[pThis->unk0x44].y - from.y;
			if (h > 2.0f) {
				pThis->unk0x34 = 5;
				a->unk0x50 += PI;
				if (a->unk0x50 < -PI)
					a->unk0x50 += 2 * PI;
				else if (a->unk0x50 > PI)
					a->unk0x50 -= 2 * PI;
				a->unk0x4c = -0.75f;
				do {
					hole = FUN_004209ae(3.0f);
					if (hole >= 3)
						hole = 2;
				} while (hole == pThis->unk0x44);
				to.x = a->unk0x0c.x - g_unk0x008a8fb8[pThis->unk0x44].x;
				to.y = a->unk0x0c.y - g_unk0x008a8fb8[pThis->unk0x44].y;
				to.z = a->unk0x0c.z - g_unk0x008a8fb8[pThis->unk0x44].z;
				pThis->unk0x44 = hole;
				from.x = to.x + g_unk0x008a8fb8[pThis->unk0x44].x;
				from.y = to.y + g_unk0x008a8fb8[pThis->unk0x44].y;
				from.z = to.z + g_unk0x008a8fb8[pThis->unk0x44].z;
				FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, from.x, from.y, from.z);
			}
			rate = pThis->unk0x30 * 1.5f;
			break;
		case 5:
			COPY_POSITION(from, a);
			h = g_unk0x008a8fb8[pThis->unk0x44].y - from.y;
			if (h < 0.0f) {
				pThis->unk0x34 = 2;
				pThis->unk0x3c = (int) FUN_004209ae(2.0f) + 2;
				a->unk0x4c = 0.0f;
				FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
			}
			rate = pThis->unk0x30;
			break;
		}
		if (rate > 0.0f) {
			COPY_ROW(ahead, a->unk0x0c, 2);
			ahead.x = PER_FRAME(pThis->unk0x30) * ahead.x;
			ahead.y = PER_FRAME(pThis->unk0x30) * ahead.y;
			ahead.z = PER_FRAME(pThis->unk0x30) * ahead.z;
			from.x += ahead.x;
			from.y += ahead.y;
			from.z += ahead.z;
			COPY_VECTOR(a->unk0x0c, from);
		}
	}
	if (pThis->unk0x34 == 2 || pThis->unk0x34 == 3) {
		struct Vector3 offset;
		struct Vector3 dir;

		offset.x = offset.z = dir.x = dir.z = 0.0f;
		dir.y = -16.0f;
		offset.y = 8.0f;
		FUN_008765f4(c, &offset, &dir, 3, 0x50);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00454d9b
int FUN_00454d9b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0045469b* pThis = (struct sUnk0045469b*) b;

	if (g_unk0x05d4a310 == 5) {
		if (!(FUN_00411495(189) & 1)) {
			FUN_0041153b(189, 1);
			FUN_004114ea(166, 1000);
			FUN_004114ea(18, 1000);
		}
	}
	g_unk0x05d4a310 = 0;
	if (a->unk0x60 & 1)
		pThis->unk0x40 = 0;
	else {
		if (pThis->unk0x40 > 100)
			return 1;
		pThis->unk0x40++;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00454e4f
int FUN_00454e4f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0045469b* pThis = (struct sUnk0045469b*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00454e8b
int FUN_00454e8b(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0045469b* pThis = (struct sUnk0045469b*) a;

	*b = &pThis->unk0x34;
	return SAVED_TO(0x50, 0x34);
}

// FUNCTION: ISLAND2 0x00454eb0
int FUN_00454eb0(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0045469b* pThis = (struct sUnk0045469b*) a;

	memcpy(&pThis->unk0x34, b, SAVED_TO(0x50, 0x34));
	return 1;
}

// FUNCTION: ISLAND2 0x00454ee9
struct sUnk0041abfe* FUN_00454ee9(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00454ee9* pData = (struct sUnk00454ee9*) b;
	struct sUnk0045469b* pThis;
	struct Vector3 vNormal;
	struct Vector3 vHit;
	struct Vector3 vPos;
	struct Vector3 dir;
	int i;

	if (!c) {
		pThis = (struct sUnk0045469b*) FUN_0041c028(sizeof(struct sUnk0045469b), 1, FILE_NAME, 590);
		pThis->unk0x00.unk0x04 = &g_unk0x008a8fa0;
	}
	else
		pThis = (struct sUnk0045469b*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x3c = 0;
	pThis->unk0x34 = 2;
	COPY_POSITION(pThis->unk0x14, a);
	pThis->unk0x30 = pData->unk0x04 * 8.0f;
	pThis->unk0x20 = pData->unk0x00 * 8.0f;
	pThis->unk0x24 = SQUARE(pThis->unk0x20);
	pThis->unk0x28 = pData->unk0x00 * 8.0f;
	pThis->unk0x28 *= 0.5f;
	pThis->unk0x28 = SQUARE(pThis->unk0x28);
	pThis->unk0x2c = 1.0f;
	pThis->unk0x40 = 0;
	pThis->unk0x48 = 0;
	FUN_004232a3(a->unk0x08, 2, 0.0f);
	a->unk0x50 = PI - FUN_004209ae(2 * PI);
	if (g_unk0x008a8fb8[0].y < 0.0f) {
		dir.z = dir.x = 0.0f;
		dir.y = -160.0f;
		for (i = 0; i < 3; i++) {
			g_unk0x008a8fb8[i].y = 0.0f;
			g_unk0x008a8fb8[i].y = FUN_00881a12(&g_unk0x008a8fb8[i], 40.0f);
		}
	}
	dir.x = dir.z = 0.0f;
	dir.y = -24.0f;
	COPY_POSITION(vPos, a);
	vPos.y += 8.0f;
	g_unk0x009d0cf4 = 1;
	if (FUN_00428a60(a, &vPos, &dir, &vNormal, &vHit, 3))
		a->unk0x0c.y = vHit.y;
	FUN_0042b150(a, 255, 1);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0045514c
int FUN_0045514c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0045469b* pThis = (struct sUnk0045469b*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0045517c
float FUN_0045517c(struct sUnk00401b8e* a, struct sUnk004552d9* b, struct Vector3* c, struct Vector3* d)
{
	struct Vector3 vec;
	float distSq;

	COPY_POSITION(*d, a);
	if (b->unk0x4c) {
		COPY_POSITION(vec, b->unk0x4c);
		c->x = vec.x - d->x;
		c->y = vec.y - d->y;
		c->z = vec.z - d->z;
	}
	else {
		c->x = b->unk0x14.x - d->x;
		c->y = b->unk0x14.y - d->y;
		c->z = b->unk0x14.z - d->z;
	}
	if (c->x > b->unk0x2c)
		return 1e38f;
	if (c->z > b->unk0x2c)
		return 1e38f;
	distSq = SQUARE(c->x) + SQUARE(c->z);
	return distSq;
}

// FUNCTION: ISLAND2 0x00455298
int FUN_00455298(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004552d9* pThis = (struct sUnk004552d9*) b;

	if (c->unk0x18 < g_unk0x008a8ff8) {
		g_unk0x008a8ff8 = c->unk0x18;
		g_unk0x05d4a314 = a;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004552d9
int FUN_004552d9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004552d9* pThis = (struct sUnk004552d9*) b;
	float turn;
	float random;
	float dist;
	float floor;
	struct Vector3 delta;
	struct Vector3 vMove;
	struct Vector3 pos;

	if (a->unk0x60 & 1)
		pThis->unk0x48 = 0;
	else {
		if (pThis->unk0x48 > 200)
			return 1;
		if (pThis->unk0x48 == 200) {
			pThis->unk0x38 = 0;
			pThis->unk0x3c = 0;
			pThis->unk0x40 = 0;
			pThis->unk0x44 = 0.02f;
			pThis->unk0x34 = 1.0f;
			pThis->unk0x50 = 0.08f;
			COPY_VECTOR(a->unk0x0c, pThis->unk0x20);
			return 1;
		}
		pThis->unk0x48++;
	}
	if (g_unk0x00975e80 & 0x40) {
		if (pThis->unk0x54 <= 4.0f) {
			pThis->unk0x4c = 0;
			pThis->unk0x50 = FUN_004209ae(1.0f) * 0.1f + 0.005f;
		}
		else if (!pThis->unk0x4c) {
			struct sUnk0044406e* pInfo = a->unk0x5c;

			if (pInfo->unk0x18 < 64.0f) {
				pThis->unk0x4c = g_unk0x009ccb00;
				pThis->unk0x50 = 0.2f;
			}
		}
		pThis->unk0x54 = 0.0f;
	}
	else
		pThis->unk0x54 += PER_FRAME(1.0f);
	switch (pThis->unk0x38) {
	case 0:
		pThis->unk0x34 -= PER_FRAME(0.6667f);
		if (pThis->unk0x34 <= -1.0f) {
			pThis->unk0x34 = -1.0f;
			pThis->unk0x38 = 2;
		}
		break;
	case 2:
		pThis->unk0x34 += PER_FRAME(0.6667f);
		if (pThis->unk0x34 >= 1.0f) {
			pThis->unk0x34 = 1.0f;
			pThis->unk0x38 = 0;
		}
		break;
	}
	dist = FUN_0045517c(a, pThis, &delta, &pos);
	if (pThis->unk0x4c)
		pThis->unk0x48 = 0;
	if (dist > pThis->unk0x30) {
		turn = atan2(delta.x, delta.z);
		a->unk0x50 = turn;
		random = FUN_004209ae(g_unk0x008a8ffc);
		pThis->unk0x3c = random;
		pThis->unk0x50 = FUN_004209ae(1.0f) * 0.1f + 0.2f;
	}
	else if (pThis->unk0x4c && dist < 2.56f) {
		turn = atan2(delta.x, delta.z);
		a->unk0x50 = -turn;
		random = FUN_004209ae(g_unk0x008a8ffc);
		pThis->unk0x3c = random;
	}
	else {
		if (pThis->unk0x3c++ > g_unk0x008a8ffc) {
			random = FUN_004209ae(g_unk0x008a8ffc);
			pThis->unk0x3c = random;
			a->unk0x50 = PI - FUN_004209ae(2 * PI);
			if (!pThis->unk0x4c)
				pThis->unk0x50 = FUN_004209ae(1.0f) * 0.1f + 0.005f;
		}
	}
	pos.y += pThis->unk0x44;
	if (!pThis->unk0x4c)
		floor = pThis->unk0x14.y;
	else {
		floor = ACTOR_HEIGHT(pThis->unk0x4c);
		floor += 0.8f;
	}
	if (pos.y < floor) {
		pThis->unk0x44 = FUN_004209ae(0.1f) + 0.1f;
		random = FUN_004209ae(g_unk0x008a8ffc);
		pThis->unk0x40 = random;
	}
	else if (pos.y > floor + 6.0f) {
		pThis->unk0x44 = -(FUN_004209ae(0.1f) + 0.1f);
		random = FUN_004209ae(g_unk0x008a8ffc);
		pThis->unk0x40 = random;
	}
	else {
		if (pThis->unk0x40++ > g_unk0x008a8ffc) {
			random = FUN_004209ae(g_unk0x008a8ffc);
			pThis->unk0x40 = random;
			pThis->unk0x44 = 0.1f - FUN_004209ae(0.2f);
			if (pThis->unk0x44 < 0.0f)
				pThis->unk0x44 -= 0.1f;
			else
				pThis->unk0x44 += 0.1f;
		}
	}
	if (!pThis->unk0x4c)
		FUN_00422342(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, pos.x, pos.y, pos.z, 1.5f, 1.5f * pThis->unk0x34, 1.5f);
	else
		FUN_00422342(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, pos.x, pos.y, pos.z, 2.0f, 2.0f * pThis->unk0x34, 2.0f);
	COPY_ROW(vMove, a->unk0x0c, 2);
	SCALE_VECTOR(vMove, PER_FRAME(pThis->unk0x50));
	a->unk0x0c.x += vMove.x;
	a->unk0x0c.y += vMove.y;
	a->unk0x0c.z += vMove.z;
	return 1;
}

// FUNCTION: ISLAND2 0x00455915
int FUN_00455915(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004552d9* pThis = (struct sUnk004552d9*) b;

	FUN_0042b080(a, b, c, d);
	g_unk0x008a8ff8 = 1e38f;
	g_unk0x05d4a314 = 0;
	return 1;
}

static const struct FilePart saved004552d9[] = {
	FILE_PART(0x34, struct sUnk004552d9, unk0x34),
	FILE_POINTER(0x4c, struct sUnk004552d9, unk0x4c)
};

// FUNCTION: ISLAND2 0x00455965
int FUN_00455965(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004552d9* node = (struct sUnk004552d9*) a;
	char* pBuffer;
	int total;
	char name[4];
	int bytes;

	if (!*b)
		return -1;
	pBuffer = (char*) *b;
	name[0] = 0;
	name[1] = 0;
	name[2] = 0;
	name[3] = 0;
	total = 0;
	bytes = 0x28;
	WriteLayout(pBuffer, node, 0x5c, saved004552d9, PART_COUNT(saved004552d9));
	total += bytes;
	pBuffer += bytes;
	bytes = 4;
	if (!node->unk0x4c)
		memcpy(pBuffer, name, bytes);
	else
		memcpy(pBuffer, node->unk0x4c->unk0x00, bytes);
	total += bytes;
	return total;
}

// Unproven: the size of the array. The frame has room for 5 to 8 characters.
// FUNCTION: ISLAND2 0x00455a3b
int FUN_00455a3b(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004552d9* pThis = (struct sUnk004552d9*) a;
	char* pBuffer = (char*) b;
	int total = 0;
	int len;
	char name[5];

	len = 0x28;
	LoadLayout(pThis, pBuffer, 0x5c, saved004552d9, PART_COUNT(saved004552d9));
	total += len;
	pBuffer += len;
	len = 4;
	memcpy(name, pBuffer, len);
	total += len;
	pThis->unk0x4c = FUN_00413999(name);
	return 1;
}

// FUNCTION: ISLAND2 0x00455ae4
struct sUnk0041abfe* FUN_00455ae4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	float* pData = (float*) b;
	int matCol;
	struct sUnk004552d9* pThis;

	if (!c) {
		pThis = (struct sUnk004552d9*) FUN_0041c028(sizeof(struct sUnk004552d9), 1, FILE_NAME, 1174);
		pThis->unk0x00.unk0x04 = &g_unk0x008a8fe0;
	}
	else
		pThis = (struct sUnk004552d9*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	COPY_POSITION(pThis->unk0x20, a);
	if (!memcmp(a, "BFG", 3)) {
		COPY_POSITION(pThis->unk0x14, (&g_unk0x00975e44[143]));
	}
	else {
		COPY_POSITION(pThis->unk0x14, a);
	}
	pThis->unk0x2c = *pData * 8.0f;
	pThis->unk0x30 = SQUARE(pThis->unk0x2c);
	pThis->unk0x50 = 0.08f;
	pThis->unk0x38 = 0;
	pThis->unk0x3c = 0;
	pThis->unk0x40 = 0;
	pThis->unk0x44 = 0.04f;
	pThis->unk0x34 = 1.0f;
	pThis->unk0x48 = 0;
	pThis->unk0x4c = 0;
	pThis->unk0x54 = 0.0f;
	a->unk0x60 |= 0x10;
	g_unk0x008a8ff8 = 1e38f;
	g_unk0x05d4a314 = 0;
	pThis->unk0x58 = 0;
	matCol = 0xff999999;
	FUN_00425b80(a->unk0x04, 20, &matCol, 0);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00455cc5
int FUN_00455cc5(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004552d9* pThis = (struct sUnk004552d9*) b;

	FUN_0042a0b0(g_unk0x05d49dd0);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00455d04
int FUN_00455d04(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00455d04* pThis = (struct sUnk00455d04*) b;

	FUN_00429ff0(g_unk0x05d49eb4, &a->unk0x0c.x);
	if (pThis->unk0x20) {
		if (pThis->unk0x34 < 500.0f) {
			pThis->unk0x34 += PER_FRAME(1.0f);
			if (!pThis->unk0x3c)
				pThis->unk0x38 = 1;
			else
				pThis->unk0x3c = 0;
			return 2;
		}
		if (pThis->unk0x38 == 1) {
			pThis->unk0x38 = 3;
			pThis->unk0x30 = 0.0f;
		}
		else
			pThis->unk0x38 = 4;
		if (pThis->unk0x30 < 0.5f)
			pThis->unk0x30 += PER_FRAME(pThis->unk0x18);
		else if (pThis->unk0x30 > 0.6f)
			pThis->unk0x30 += PER_FRAME(pThis->unk0x18);
		else
			pThis->unk0x30 += PER_FRAME(pThis->unk0x1c);
	}
	else {
		if (pThis->unk0x38 != 4 && g_unk0x009ccafc == pThis->unk0x00.unk0x08)
			pThis->unk0x38 = 4;
		pThis->unk0x30 += PER_FRAME(pThis->unk0x1c);
	}
	if (pThis->unk0x30 >= 1.0f) {
		if (pThis->unk0x20) {
			pThis->unk0x34 = 0.0f;
			pThis->unk0x38 = 2;
			pThis->unk0x3c = 0;
		}
		else
			pThis->unk0x30 = 0.0f;
	}
	FUN_00882140(pThis->unk0x14, pThis->unk0x30, &pThis->unk0x40);
	pThis->unk0x40.x -= 16.0f;
	return 2;
}

// FUNCTION: ISLAND2 0x00455ee9
int FUN_00455ee9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00455d04* pThis = (struct sUnk00455d04*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00455f03
int FUN_00455f03(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00455d04* pThis = (struct sUnk00455d04*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00455f1d
int FUN_00455f1d(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00455d04* pThis = (struct sUnk00455d04*) a;

	*b = &pThis->unk0x30;
	return SAVED_TO(0x80, 0x30);
}

// FUNCTION: ISLAND2 0x00455f42
int FUN_00455f42(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00455d04* pThis = (struct sUnk00455d04*) a;

	memcpy(&pThis->unk0x30, b, SAVED_TO(0x80, 0x30));
	return 1;
}

// FUNCTION: ISLAND2 0x00455f7b
struct sUnk0041abfe* FUN_00455f7b(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00455f7b* pData = (struct sUnk00455f7b*) b;
	struct sUnk00455d04* pThis;

	if (!c) {
		pThis = (struct sUnk00455d04*) FUN_0041c028(sizeof(struct sUnk00455d04), 1, FILE_NAME, 1525);
		pThis->unk0x00.unk0x04 = &g_unk0x008a9000;
	}
	else
		pThis = (struct sUnk00455d04*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	switch (pData->unk0x00) {
	case 0:
		pThis->unk0x14 = FUN_00881fc0("_DATA\\z02lgi\\matanim\\bat.man");
		break;
	case 1:
		pThis->unk0x14 = FUN_00881fc0("_DATA\\z02lgi\\matanim\\swift.man");
		break;
	}
	pThis->unk0x30 = 3.0f;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x3c = 10;
	FUN_00882140(pThis->unk0x14, 0.0f, &pThis->unk0x40);
	pThis->unk0x18 = pData->unk0x04;
	pThis->unk0x1c = pData->unk0x08;
	pThis->unk0x24 = pData->unk0x10;
	pThis->unk0x28 = pData->unk0x14;
	pThis->unk0x2c = pData->unk0x18;
	pThis->unk0x20 = pData->unk0x0c;
	pThis->unk0x38 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004560c5
int FUN_004560c5(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00455d04* pThis = (struct sUnk00455d04*) b;

	if (pThis->unk0x14)
		FUN_008820c0(pThis->unk0x14);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0045610d
int FUN_0045610d(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, float d, float e)
{
	float heading;
	float level;
	float dPitch;
	float dist;
	float dYaw;
	float limit;
	float pitch;

	b->x = c->x - a->unk0x0c.x;
	b->y = c->y - a->unk0x0c.y;
	b->z = c->z - a->unk0x0c.z;
	dist = (float) sqrt(b->x * b->x + b->y * b->y + b->z * b->z) * 0.125f;
	if (d < dist) {
		heading = atan2(b->x, b->z);
		level = FUN_004209e7(SQUARE(b->x) + SQUARE(b->z));
		pitch = atan2(-b->y, level);
		limit = PER_FRAME(dist * e);
		dYaw = heading - a->unk0x50;
		dPitch = pitch - a->unk0x4c;
		if (dYaw < -PI)
			dYaw += 2 * PI;
		else if (dYaw > PI)
			dYaw -= 2 * PI;
		if (dPitch < -PI)
			dPitch += 2 * PI;
		else if (dPitch > PI)
			dPitch -= 2 * PI;
		if ((float) fabs(dYaw) < limit)
			a->unk0x50 = heading;
		else if (dYaw < 0.0f)
			a->unk0x50 -= limit;
		else
			a->unk0x50 += limit;
		if ((float) fabs(dPitch) < limit)
			a->unk0x4c = pitch;
		else if (dPitch < 0.0f)
			a->unk0x4c -= limit;
		else
			a->unk0x4c += limit;
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		return 1;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00456399
int FUN_00456399(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00456399* pThis = (struct sUnk00456399*) b;
	int moving = 0;
	struct sUnk00455d04* pPath;
	struct Vector3 diff;
	struct Vector3 here;
	struct Vector3 ahead;
	int bEnded;

	pPath = (struct sUnk00455d04*) FUN_0086d629(pThis->unk0x28->unk0x5c);
	switch (pPath->unk0x38) {
	case 0:
		if (pPath->unk0x20)
			FUN_004232a3(a->unk0x08, pPath->unk0x28, 0.0f);
		else
			FUN_004232a3(a->unk0x08, pPath->unk0x24, 0.0f);
		break;
	case 2:
		if (!pThis->unk0x2e) {
			if (FUN_0045610d(a, &diff, &pThis->unk0x1c, 0.25f, pPath->unk0x2c)) {
				moving = 1;
				pPath->unk0x3c++;
			}
			else {
				a->unk0x4c = 0.0f;
				FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, pThis->unk0x1c.x, pThis->unk0x1c.y, pThis->unk0x1c.z);
				pThis->unk0x2e = 1;
				FUN_004232a3(a->unk0x08, pPath->unk0x28, 0.0f);
				pThis->unk0x38 = 0.0f;
			}
			break;
		}
		FALLTHROUGH;
	case 1:
		if (pThis->unk0x38 < 0.0f) {
			bEnded = FUN_00423474(a->unk0x08, 1.0f, 0);
			if (bEnded) {
				FUN_0042324d(a->unk0x08, 0.0f);
				pThis->unk0x38 = FUN_004209ae(200.0f);
			}
		}
		else
			pThis->unk0x38 -= PER_FRAME(1.0f);
		break;
	case 4:
		if (FUN_0045610d(a, &diff, &pPath->unk0x40.position, pThis->unk0x18, pPath->unk0x2c))
			pThis->unk0x2c = 0;
		else if (!pThis->unk0x2c) {
			pThis->unk0x2c = 1;
			pThis->unk0x34 = PI / 8 - FUN_004209ae(PI / 4);
			pThis->unk0x30 = PI / 8 - FUN_004209ae(PI / 4);
		}
		else {
			if (pThis->unk0x2c++ < 20) {
				a->unk0x4c += pThis->unk0x34;
				a->unk0x50 += pThis->unk0x30;
				FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
			}
		}
		moving = 1;
		break;
	case 3:
		FUN_004232a3(a->unk0x08, pPath->unk0x24, 0.0f);
		a->unk0x4c = PI / 2;
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		moving = 1;
		pThis->unk0x2e = 0;
		break;
	}
	if (moving) {
		FUN_0042336a(a->unk0x08, 2.0f);
		COPY_ROW(ahead, a->unk0x0c, 2);
		ahead.x = PER_FRAME(pThis->unk0x14) * ahead.x;
		ahead.y = PER_FRAME(pThis->unk0x14) * ahead.y;
		ahead.z = PER_FRAME(pThis->unk0x14) * ahead.z;
		here.x = ahead.x + a->unk0x0c.x;
		here.y = ahead.y + a->unk0x0c.y;
		here.z = ahead.z + a->unk0x0c.z;
		COPY_VECTOR(a->unk0x0c, here);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0045677e
int FUN_0045677e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00456399* pThis = (struct sUnk00456399*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00456798
int FUN_00456798(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00456399* pThis = (struct sUnk00456399*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004567d4
int FUN_004567d4(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00456399* pThis = (struct sUnk00456399*) a;

	*b = &pThis->unk0x2c;
	return SAVED_SIZE(struct sUnk00456399, unk0x2c);
}

// FUNCTION: ISLAND2 0x004567f9
int FUN_004567f9(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00456399* pThis = (struct sUnk00456399*) a;

	memcpy(&pThis->unk0x2c, b, SAVED_SIZE(struct sUnk00456399, unk0x2c));
	return 1;
}

// FUNCTION: ISLAND2 0x00456832
struct sUnk0041abfe* FUN_00456832(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00401b8e** pData = (struct sUnk00401b8e**) b;
	int matCol;
	struct sUnk00456399* pThis;

	if (!c) {
		pThis = (struct sUnk00456399*) FUN_0041c028(sizeof(struct sUnk00456399), 1, FILE_NAME, 1953);
		pThis->unk0x00.unk0x04 = &g_unk0x008a9018;
	}
	else
		pThis = (struct sUnk00456399*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = 2.0f;
	pThis->unk0x38 = FUN_004209ae(200.0f);
	pThis->unk0x18 = 1.0f;
	COPY_POSITION(pThis->unk0x1c, a);
	pThis->unk0x28 = *pData;
	matCol = 0xff555555;
	FUN_00425b80(a->unk0x04, 20, &matCol, 0);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00456927
int FUN_00456927(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00456399* pThis = (struct sUnk00456399*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00456957
int FUN_00456957(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00456957* pThis = (struct sUnk00456957*) b;
	float angle;
	float frame;
	float delta;
	struct Vector3 dir;
	struct Vector3 step;

	dir.x = pThis->unk0x14.x - a->unk0x0c.x;
	dir.y = pThis->unk0x14.y - a->unk0x0c.y;
	dir.z = pThis->unk0x14.z - a->unk0x0c.z;
	angle = atan2(dir.x, dir.z);
	delta = angle - a->unk0x50;
	if (delta < -PI)
		delta += 2 * PI;
	else if (delta > PI)
		delta -= 2 * PI;
	switch (pThis->unk0x20 & 0xf) {
	case 1:
		if ((float) fabs(delta) > DEGREES(90)) {
			pThis->unk0x20 &= 0xf0;
			pThis->unk0x20 |= 2;
		}
		break;
	case 2:
		if ((float) fabs(delta) < DEGREES(30)) {
			pThis->unk0x20 &= 0xf0;
			pThis->unk0x20 |= 1;
		}
		else {
			a->unk0x50 += pThis->unk0x24;
			if (a->unk0x50 < -PI)
				a->unk0x50 += 2 * PI;
			else if (a->unk0x50 > PI)
				a->unk0x50 -= 2 * PI;
		}
		break;
	}
	switch (pThis->unk0x20 & 0xf0) {
	case 0x10:
		if (dir.y > 16.0f) {
			pThis->unk0x20 &= 0xf;
			pThis->unk0x20 |= 0x20;
			a->unk0x4c = -DEGREES(8);
			if (FUN_004209ae(10.0f) > 6.0f)
				pThis->unk0x24 = -pThis->unk0x24;
		}
		else {
			frame = FUN_0042333f(a->unk0x08);
			if (frame < 8.0f || frame > 10.0f)
				FUN_0042336a(a->unk0x08, 1.0f);
		}
		break;
	case 0x20:
		if (dir.y < -16.0f) {
			pThis->unk0x20 &= 0xf;
			pThis->unk0x20 |= 0x10;
			a->unk0x4c = DEGREES(4);
			if (FUN_004209ae(10.0f) > 6.0f)
				pThis->unk0x24 = -pThis->unk0x24;
		}
		FUN_0042336a(a->unk0x08, 1.0f);
		break;
	}
	FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	COPY_ROW(step, a->unk0x0c, 2);
	step.x *= 0.4f;
	step.y *= 0.4f;
	step.z *= 0.4f;
	a->unk0x0c.x += step.x;
	a->unk0x0c.y += step.y;
	a->unk0x0c.z += step.z;
	return 1;
}

// FUNCTION: ISLAND2 0x00456cec
int FUN_00456cec(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00456957* pThis = (struct sUnk00456957*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00456d06
int FUN_00456d06(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00456957* pThis = (struct sUnk00456957*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00456d42
int FUN_00456d42(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00456957* pThis = (struct sUnk00456957*) a;

	*b = &pThis->unk0x20;
	return SAVED_TO(0x28, 0x20);
}

// FUNCTION: ISLAND2 0x00456d67
int FUN_00456d67(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00456957* pThis = (struct sUnk00456957*) a;

	memcpy(&pThis->unk0x20, b, SAVED_TO(0x28, 0x20));
	return 1;
}

// FUNCTION: ISLAND2 0x00456da0
struct sUnk0041abfe* FUN_00456da0(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00456da0* pData = (struct sUnk00456da0*) b;
	struct sUnk00456957* pThis;

	if (!c) {
		pThis = (struct sUnk00456957*) FUN_0041c028(sizeof(struct sUnk00456957), 1, FILE_NAME, 2330);
		pThis->unk0x00.unk0x04 = &g_unk0x008a9030;
	}
	else
		pThis = (struct sUnk00456957*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	a->unk0x50 = FUN_004209ae(DEGREES(360)) - DEGREES(180);
	pThis->unk0x20 = 2;
	if (FUN_004209ae(10.0f) > 5.0f) {
		pThis->unk0x20 |= 0x20;
		a->unk0x4c = -DEGREES(8);
	}
	else {
		pThis->unk0x20 |= 0x10;
		a->unk0x4c = DEGREES(4);
	}
	FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	COPY_POSITION(pThis->unk0x14, a);
	if (!pData->unk0x04) {
		pThis->unk0x14.y = FUN_00881a12(&pThis->unk0x14, 0.0f);
		if (pThis->unk0x14.y < 24.0f)
			pThis->unk0x14.y = 24.0f;
		a->unk0x0c.y = FUN_004209ae(40.0f) + pThis->unk0x14.y;
		pThis->unk0x14.y += 24.0f;
	}
	if (FUN_004209ae(10.0f) > 5.0f)
		pThis->unk0x24 = -DEGREES(1);
	else
		pThis->unk0x24 = DEGREES(1);
	FUN_004232a3(a->unk0x08, pData->unk0x00, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00456f81
int FUN_00456f81(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00456957* pThis = (struct sUnk00456957*) b;

	FUN_0041c050(b);
	return 1;
}
