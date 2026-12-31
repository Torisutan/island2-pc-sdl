#include <math.h>
#include <string.h>

#include "Restored.h"
#include "Collision.h"
#include "Common/Z42BRP/c_hdrs/bottop.h"
#include "Common/Z42BRP/c_hdrs/brickst.h"
#include "Common/Z42BRP/c_hdrs/peptop.h"
#include "Common/Z42BRP/c_hdrs/unk007ce6a0.h"
#include "Common/Z42BRP/c_hdrs/zonetop.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"
#include "unk00881810.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z42BRP\\c_src\\peptop.c"

struct sUnk0041af55 g_unk0x0093df00 = {FUN_007cf234, FUN_007cff30, FUN_007d04a1, FUN_007cff4a, FUN_007cffae, FUN_007cff86};
int g_unk0x0093df18 = 1;
int g_unk0x05d50d2c;
int g_unk0x05d50d30;
int g_unk0x05d50d34;
int g_unk0x05d50d38;
int g_unk0x05d50d3c;
int g_unk0x05d50d40;
int g_unk0x05d50d44;
int g_unk0x05d50d48;
int g_unk0x05d50d4c;
int g_unk0x05d50d50;
float g_unk0x05d50d54;

// FUNCTION: ISLAND2 0x007cefa0
void FUN_007cefa0(struct sUnk007cf234* a, struct sUnk00401b8e* b)
{
	a->unk0xbc = a->unk0xb8;
	a->unk0xb8 = -1;
	if (a->unk0xf4 > 0)
		return;
	if (g_unk0x00975e7c) {
		if (g_unk0x00975e7c & 2)
			a->unk0xb8 = 2;
		if (g_unk0x00975e7c & 1)
			a->unk0xb8 = 3;
		if (g_unk0x00975e7c & 4)
			a->unk0xb8 = 0;
		if (g_unk0x00975e7c & 8)
			a->unk0xb8 = 1;
	}
	else if (g_unk0x00975e88.unk0x04 || g_unk0x00975e88.unk0x08) {
		if (abs(g_unk0x00975e88.unk0x04) > abs(g_unk0x00975e88.unk0x08)) {
			if (g_unk0x00975e88.unk0x04 < 0)
				a->unk0xb8 = 3;
			if (g_unk0x00975e88.unk0x04 > 0)
				a->unk0xb8 = 2;
		}
		else {
			if (g_unk0x00975e88.unk0x08 < 0)
				a->unk0xb8 = 0;
			if (g_unk0x00975e88.unk0x08 > 0)
				a->unk0xb8 = 1;
		}
	}
	if (g_unk0x00975e80 & 0x80 && !a->unk0xd8) {
		memcpy(&a->unk0x9c->unk0x0c, &b->unk0x0c, sizeof(struct Matrix4));
		a->unk0x9c->unk0x0c.y += 1.6f;
		a->unk0x9c->unk0x0c.z += 1.6f;
		a->unk0x9c->unk0x60 |= 1;
		a->unk0x9c->unk0x60 |= 2;
		a->unk0xd8 = 1;
		FUN_0042a1a0(g_unk0x05d50ce4);
		a->unk0xec = 0.0f;
		a->unk0xf0 = 0.0f;
	}
}

// FUNCTION: ISLAND2 0x007cf1d0
void FUN_007cf1d0(struct sUnk00424c9c* a, struct sUnk00401b8e* b)
{
	a->unk0x00.x = b->unk0x0c.x - 0.01f;
	a->unk0x00.y = b->unk0x0c.y + 6.0f;
	a->unk0x00.z = b->unk0x0c.z - 10.0f;
	a->unk0x0c.x = b->unk0x0c.x;
	a->unk0x0c.y = b->unk0x0c.y + 3.0f;
	a->unk0x0c.z = b->unk0x0c.z;
}

// FUNCTION: ISLAND2 0x007cf234
int FUN_007cf234(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007cf234* pThis = (struct sUnk007cf234*) b;
	char busy;
	struct sUnk00401b8e* bumped;
	struct Vector3 vFloor;
	struct Vector3 normal;
	struct Vector3 next;
	struct Vector3 step;
	struct Vector3 start;
	float yaw = UNSET_FLOAT;
	struct sUnk00424c9c* cam;
	struct Vector3 facing;
	struct Vector3 hitPos;

	cam = &g_unk0x009ccb18;
	busy = 1;
	bumped = 0;
	if (FUN_00441102())
		return 1;
	if (g_unk0x05d50d48 == 1)
		g_unk0x05d50d48 = 2;
	else if (g_unk0x05d50d48 == 2 && !g_unk0x05d50d4c) {
		g_unk0x05d50d48 = 3;
		FUN_004410dc(0);
		g_unk0x05d50d4c = 2;
		FUN_00420610(0, 0, 0);
	}
	if (g_unk0x0093df18 == 1) {
		memcpy(&a->unk0x0c, &pThis->unk0x28, sizeof(struct Matrix4));
		static const char* const father[] = {"OGSGBP21", "OGSGBP22", "OGSGBP23", "OGSGBP24", "OGSGBP25"};

		RestoredTalk(g_unk0x05d50d00, father, 5);
		g_unk0x0093df18 = 0;
	}
	if (g_unk0x05d50d50) {
		static const char* const falls[] = {"OGSGBP14", "OGSGBP19"};

		RestoredSay(g_unk0x05d50d00, falls, 2);
		g_unk0x05d50d50 = 0;
		memcpy(&a->unk0x0c, &pThis->unk0x28, sizeof(struct Matrix4));
		pThis->unk0xb8 = -1;
		pThis->unk0xe8 = 0;
		g_unk0x05d50d30 = 0;
		pThis->unk0xd8 = 0;
		return 1;
	}
	COPY_POSITION(next, a);
	COPY_ROW(facing, a->unk0x0c, 2);
	COPY_ROW(step, a->unk0x0c, 1);
	FUN_0042a0d0(&next, &facing, &step);
	COPY_POSITION(next, a);
	pThis->unk0xac = next;
	if (!g_unk0x05d50d2c)
		FUN_007cefa0(pThis, a);
	else {
		float angle;

		if (g_unk0x05d50d54 == 20.0f) {
			FUN_004232a3(a->unk0x08, 74, 0.0f);
			pThis->unk0x100 = 1;
			pThis->unk0x101 = 8;
			FUN_0042a1a0(g_unk0x05d50c98);
		}
		pThis->unk0xb8 = -1;
		angle = PER_FRAME(0.3125f);
		step.x = g_unk0x05d50d68.x * angle;
		step.y = g_unk0x05d50d68.y * angle;
		step.z = g_unk0x05d50d68.z * angle;
		next.x = step.x + pThis->unk0xac.x;
		next.y = step.y + pThis->unk0xac.y;
		next.z = step.z + pThis->unk0xac.z;
		g_unk0x05d50d54 -= PER_FRAME(1.0f);
		if (g_unk0x05d50d54 <= 0.0f) {
			g_unk0x05d50d2c = 0;
			g_unk0x05d50d54 = 0.0f;
			FUN_004232a3(a->unk0x08, 58, 0.0f);
		}
	}
	if (g_unk0x05d50d54 == 0.0f && pThis->unk0xb8 != pThis->unk0xbc) {
		if (pThis->unk0xb8 == -1)
			FUN_004232a3(a->unk0x08, 58, 0.0f);
		else
			FUN_004232a3(a->unk0x08, 36, 0.0f);
	}
	if (pThis->unk0xb8 > -1) {
		switch (pThis->unk0xb8) {
		case 0:
			facing = pThis->unk0x68;
			yaw = pThis->unk0x18;
			break;
		case 1:
			facing = pThis->unk0x74;
			yaw = pThis->unk0x20;
			break;
		case 3:
			facing = pThis->unk0x80;
			yaw = pThis->unk0x1c;
			break;
		case 2:
			facing = pThis->unk0x8c;
			yaw = pThis->unk0x24;
			break;
		}
		step.x = facing.x * 0.625f;
		step.y = facing.y * 0.625f;
		step.z = facing.z * 0.625f;
		next.x += step.x;
		next.y += step.y;
		next.z += step.z;
		pThis->unk0xc0.x = next.x - pThis->unk0xac.x;
		pThis->unk0xc0.y = next.y - pThis->unk0xac.y;
		pThis->unk0xc0.z = next.z - pThis->unk0xac.z;
	}
	else {
		pThis->unk0xc0.x = 0.0f;
		pThis->unk0xc0.y = 0.0f;
		pThis->unk0xc0.z = 0.0f;
		yaw = pThis->unk0x18;
	}
	if (!g_unk0x05d50d2c) {
		struct Vector3 here;

		here.x = pThis->unk0xac.x;
		here.y = pThis->unk0xac.y + 0.8f;
		here.z = pThis->unk0xac.z;
		bumped = FUN_00428210(a, &here, &pThis->unk0xc0, &normal, &hitPos, 3, 0.16f, 0.4f);
		if (bumped == &g_unk0x00975e44[21]) {
			COPY_VECTOR(a->unk0x0c, pThis->unk0xac);
			next.x = pThis->unk0xac.x;
			next.y = pThis->unk0xac.y;
			next.z = pThis->unk0xac.z;
		}
	}
	bumped = 0;
	start.x = next.x;
	start.y = next.y;
	start.z = next.z;
	start.y += 2.4f;
	vFloor.x = 0.0f;
	vFloor.y = -40.0f;
	vFloor.z = 0.0f;
	bumped = FUN_00428210(a, &start, &vFloor, &normal, &hitPos, 3, 0.16f, 0.4f);
	if (!bumped || hitPos.y < pThis->unk0x98) {
		pThis->unk0xf4++;
		next.y -= 4.0f;
		if (pThis->unk0xf4 == 20) {
			pThis->unk0xf4 = 0;
			g_unk0x05d50d50 = 1;
			pThis->unk0xfc = 15.0f;
			g_unk0x05d50d74 = 1;
			g_unk0x05d50d78 = 1;
		}
	}
	if (bumped && bumped != &g_unk0x00975e44[87]) {
		next.x = hitPos.x;
		next.y = hitPos.y;
		next.z = hitPos.z;
	}
	FUN_004221e4(&a->unk0x0c, 0.0f, yaw, 0.0f, next.x, next.y, next.z);
	if (pThis->unk0xd8) {
		COPY_POSITION(pThis->unk0xdc, pThis->unk0x9c);
		pThis->unk0xcc.x = PER_FRAME(1.875f) * pThis->unk0xa0.x;
		pThis->unk0xcc.y = PER_FRAME(1.875f) * pThis->unk0xa0.y;
		pThis->unk0xcc.z = PER_FRAME(1.875f) * pThis->unk0xa0.z;
		next.x = pThis->unk0xdc.x + pThis->unk0xcc.x;
		next.y = pThis->unk0xdc.y + pThis->unk0xcc.y;
		next.z = pThis->unk0xdc.z + pThis->unk0xcc.z;
		COPY_VECTOR(pThis->unk0x9c->unk0x0c, next);
		pThis->unk0xec += 1.0f;
		pThis->unk0xf0 += 0.31415927f;
		FUN_004221e4(&pThis->unk0x9c->unk0x0c, PI / 2, pThis->unk0xf0, 0.0f, pThis->unk0x9c->unk0x0c.x, pThis->unk0x9c->unk0x0c.y, pThis->unk0x9c->unk0x0c.z);
		bumped = FUN_00428210(pThis->unk0x9c, &pThis->unk0xdc, &pThis->unk0xcc, &normal, &hitPos, 3, 0.08f, 0.4f);
		if (bumped == &g_unk0x00975e44[92] || bumped == &g_unk0x00975e44[93] || bumped == &g_unk0x00975e44[94] || bumped == &g_unk0x00975e44[95]) {
			struct Vector3 from;

			pThis->unk0xd8 = 0;
			pThis->unk0x9c->unk0x60 = 0;
			if (bumped == &g_unk0x00975e44[92]) {
				COPY_VECTOR(from, g_unk0x00975e44[92].unk0x0c);
			}
			else if (bumped == &g_unk0x00975e44[93]) {
				COPY_VECTOR(from, g_unk0x00975e44[93].unk0x0c);
			}
			else if (bumped == &g_unk0x00975e44[94]) {
				COPY_VECTOR(from, g_unk0x00975e44[94].unk0x0c);
			}
			else if (bumped == &g_unk0x00975e44[95]) {
				COPY_VECTOR(from, g_unk0x00975e44[95].unk0x0c);
			}
			FUN_00429ff0(g_unk0x05d50c94, &from.x);
		}
		if (bumped == &g_unk0x00975e44[91] && FUN_0042332b(g_unk0x00975e44[91].unk0x08) != 106) {
			switch (pThis->unk0xe8) {
			case 0:
				FUN_00421c4d(g_unk0x05d50d00, "OGSGBP26", &g_unk0x05d50d3c);
				FUN_0041dd01(g_unk0x05d50d3c, -1);
				break;
			case 1:
				FUN_0041ddd0(0);
				FUN_00421c4d(g_unk0x05d50d00, "OGSGBP27", &g_unk0x05d50d3c);
				FUN_00421c4d(g_unk0x05d50d00, "OGSGBP28", &g_unk0x05d50d44);
				FUN_0041dd01(g_unk0x05d50d3c, g_unk0x05d50d44);
				break;
			case 2:
				g_unk0x05d50d48 = 1;
				FUN_004450c0(1);
				break;
			}
			pThis->unk0xe8++;
			FUN_00429ff0(g_unk0x05d50c9c[pThis->unk0xe8 - 1], &g_unk0x00975e44[91].unk0x0c.x);
			FUN_00429ff0(g_unk0x05d50cdc, &g_unk0x00975e44[91].unk0x0c.x);
			g_unk0x05d50d30 = pThis->unk0xe8;
			pThis->unk0xd8 = 0;
			pThis->unk0x9c->unk0x60 = 0;
		}
		if (pThis->unk0xec >= 60.0f) {
			pThis->unk0xd8 = 0;
			pThis->unk0x9c->unk0x60 = 0;
		}
	}
	pThis->unk0xf8 = FUN_0042336a(a->unk0x08, 1.0f);
	if (FUN_0042333f(a->unk0x08) >= 15.0f && FUN_0042333f(a->unk0x08) <= 16.0f)
		FUN_0042a1a0(g_unk0x05d50cf0);
	if (FUN_0042333f(a->unk0x08) >= 5.0f && FUN_0042333f(a->unk0x08) <= 6.0f)
		FUN_0042a1a0(g_unk0x05d50cf4);
	if (pThis->unk0x101 > 0) {
		int k = pThis->unk0x100 * 24;

		k -= k / (pThis->unk0x100 * 8) * ((pThis->unk0x100 * 8) - pThis->unk0x101);
		pThis->unk0x101--;
	}
	FUN_007cf1d0(cam, a);
	return 1;
}

// FUNCTION: ISLAND2 0x007cff30
int FUN_007cff30(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007cf234* pThis = (struct sUnk007cf234*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007cff4a
int FUN_007cff4a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007cf234* pThis = (struct sUnk007cf234*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007cff86
int FUN_007cff86(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007cf234* pThis = (struct sUnk007cf234*) a;

	*b = &pThis->unk0xac;
	return SAVED_TO(0x104, 0xac);
}

// FUNCTION: ISLAND2 0x007cffae
int FUN_007cffae(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007cf234* pThis = (struct sUnk007cf234*) a;

	memcpy(&pThis->unk0xac, b, SAVED_TO(0x104, 0xac));
	return 1;
}

// FUNCTION: ISLAND2 0x007cffea
struct sUnk0041abfe* FUN_007cffea(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007cf234* pThis;
	struct Vector3 dir;
	struct Vector3 from;
	struct Vector3 to;

	if (!c) {
		pThis = (struct sUnk007cf234*) FUN_0041c028(sizeof(struct sUnk007cf234), 1, FILE_NAME, 857);
		pThis->unk0x00.unk0x04 = &g_unk0x0093df00;
		COPY_VECTOR(to, g_unk0x00975e44[57].unk0x0c);
		COPY_VECTOR(from, g_unk0x00975e44[61].unk0x0c);
		dir.x = to.x - from.x;
		dir.y = to.y - from.y;
		dir.z = to.z - from.z;
		pThis->unk0x14 = atan2(dir.x, dir.z);
		pThis->unk0x18 = pThis->unk0x14;
		pThis->unk0x1c = pThis->unk0x18 - PI / 2;
		pThis->unk0x20 = pThis->unk0x18 + PI;
		pThis->unk0x24 = pThis->unk0x18 + PI / 2;
		FUN_004221e4(&pThis->unk0x28, 0.0f, pThis->unk0x14, 0.0f, g_unk0x00975e44[61].unk0x0c.x, g_unk0x00975e44[61].unk0x0c.y, g_unk0x00975e44[61].unk0x0c.z);
		pThis->unk0x68 = dir;
		FUN_00881810(&pThis->unk0x68);
		pThis->unk0xa0.x = pThis->unk0x68.x;
		pThis->unk0xa0.y = pThis->unk0x68.y;
		pThis->unk0xa0.z = pThis->unk0x68.z;
		pThis->unk0x74.x = pThis->unk0x68.x * -1.0f;
		pThis->unk0x74.y = pThis->unk0x68.y * -1.0f;
		pThis->unk0x74.z = pThis->unk0x68.z * -1.0f;
		COPY_VECTOR(to, g_unk0x00975e44[62].unk0x0c);
		dir.x = to.x - from.x;
		dir.y = to.y - from.y;
		dir.z = to.z - from.z;
		pThis->unk0x8c = dir;
		FUN_00881810(&pThis->unk0x8c);
		pThis->unk0x80.x = pThis->unk0x8c.x * -1.0f;
		pThis->unk0x80.y = pThis->unk0x8c.y * -1.0f;
		pThis->unk0x80.z = pThis->unk0x8c.z * -1.0f;
		pThis->unk0x98 = g_unk0x00975e44[61].unk0x0c.y;
		pThis->unk0x80.x *= -1.0f;
		pThis->unk0x80.y *= -1.0f;
		pThis->unk0x80.z *= -1.0f;
		pThis->unk0x8c.x *= -1.0f;
		pThis->unk0x8c.y *= -1.0f;
		pThis->unk0x8c.z *= -1.0f;
		pThis->unk0xfc = 15.0f;
	}
	else {
		pThis = (struct sUnk007cf234*) c;
		g_unk0x05d50d50 = 1;
		pThis->unk0xfc = 15.0f;
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0xb8 = -1;
	pThis->unk0xbc = -1;
	pThis->unk0x9c = &g_unk0x00975e44[87];
	pThis->unk0xd8 = 0;
	pThis->unk0xf0 = 0.0f;
	pThis->unk0xe8 = 0;
	g_unk0x05d50d30 = 0;
	g_unk0x05d50d2c = 0;
	g_unk0x05d50d54 = 0.0f;
	pThis->unk0xf4 = 0;
	g_unk0x05d50d4c = 0;
	g_unk0x05d50d48 = 0;
	g_unk0x05d50d3c = -1;
	g_unk0x05d50d44 = -1;
	g_unk0x05d50d40 = -1;
	g_unk0x05d50d38 = -1;
	g_unk0x05d50d34 = -1;
	a->unk0x60 |= 0x40;
	FUN_004232a3(a->unk0x08, 58, 0.0f);
	pThis->unk0xf8 = 0;
	pThis->unk0x100 = 0;
	pThis->unk0x101 = 0;
	FUN_004450c0(0);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007d04a1
int FUN_007d04a1(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007cf234* pThis = (struct sUnk007cf234*) b;

	FUN_0041c050(b);
	return 1;
}
