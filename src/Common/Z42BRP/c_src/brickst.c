#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z42BRP/c_hdrs/brickst.h"
#include "Common/Z42BRP/c_hdrs/peptop.h"
#include "Common/Z42BRP/c_hdrs/unk007ce6a0.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z42BRP\\c_src\\brickst.c"

struct sUnk0041af55 g_unk0x0093e0e0 = {FUN_007d4670, FUN_007d4bc6, FUN_007d51e6, FUN_007d4be0, FUN_007d4c41, FUN_007d4c1c};
int g_unk0x05d50d78;
struct Matrix4 g_unk0x05d50d80;
int g_unk0x05d50dc0;
int g_unk0x05d50dc4;
int g_unk0x05d50dc8;

// FUNCTION: ISLAND2 0x007d4670
int FUN_007d4670(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007d4670* pThis = (struct sUnk007d4670*) b;
	struct Vector3 vStep;
	struct sUnk00401b8e* object;
	struct Vector3 vDir;
	int nFrame;
	struct Vector3 normal;
	struct Vector3 next;
	float yaw;
	struct Vector3 hitPos;
	float percent;
	float scale;

	if (g_unk0x05d50d48 > 0)
		return 1;
	if (g_unk0x05d50d78) {
		g_unk0x05d50d78 = 0;
		COPY_VECTOR(a->unk0x0c, pThis->unk0x34);
		pThis->unk0x40 = 0;
		pThis->unk0x48 = 1;
		pThis->unk0x44 = 0.0f;
		pThis->unk0x4c = 60.0f;
		return 1;
	}
	pThis->unk0x58 = FUN_0042336a(a->unk0x08, 1.0f);
	if (pThis->unk0x58)
		FUN_004232a3(a->unk0x08, 100, 0.0f);
	nFrame = (int) FUN_0042333f(a->unk0x08);
	switch (pThis->unk0x5c) {
	case 0:
		if (nFrame >= 5) {
			FUN_00429ff0(g_unk0x05d50ce8, &a->unk0x0c.x);
			pThis->unk0x5c = 1;
		}
		break;
	case 1:
		if (nFrame >= 15) {
			FUN_00429ff0(g_unk0x05d50cec, &a->unk0x0c.x);
			pThis->unk0x5c = 2;
		}
		break;
	case 2:
		if (pThis->unk0x58)
			pThis->unk0x5c = 0;
		break;
	}
	a->unk0x60 |= 0x40;
	switch (g_unk0x05d50d30) {
	case 1:
		pThis->unk0x4c = 45.0f;
		break;
	case 2:
		pThis->unk0x4c = 30.0f;
		break;
	}
	if (g_unk0x05d50d30 != pThis->unk0x50) {
		pThis->unk0x54 = 1;
		pThis->unk0x50 = g_unk0x05d50d30;
		FUN_004232a3(a->unk0x08, 106, 0.0f);
		switch (pThis->unk0x50) {
		case 0:
			FUN_004299c0(g_unk0x05d50dc0, 1, 1, 1);
			FUN_004299c0(g_unk0x05d50dc4, 1, 1, 1);
			FUN_004299c0(g_unk0x05d50dc8, 1, 1, 1);
			break;
		case 1:
			FUN_004299c0(g_unk0x05d50dc0, 2, 1, 1);
			FUN_004299c0(g_unk0x05d50dc4, 1, 1, 1);
			FUN_004299c0(g_unk0x05d50dc8, 1, 1, 1);
			break;
		case 2:
			FUN_004299c0(g_unk0x05d50dc0, 1, 1, 1);
			FUN_004299c0(g_unk0x05d50dc4, 2, 1, 1);
			FUN_004299c0(g_unk0x05d50dc8, 1, 1, 1);
			break;
		}
	}
	if (pThis->unk0x50)
		FUN_004225e5(&g_unk0x05d50d80, &g_unk0x00975e44[91].unk0x0c, FUN_00423858(g_unk0x00975e44[91].unk0x08, 10));
	if (pThis->unk0x54) {
		if (pThis->unk0x58) {
			pThis->unk0x54 = 0;
			FUN_004232a3(a->unk0x08, 100, 0.0f);
			pThis->unk0x58 = 0;
		}
		else
			return 1;
	}
	pThis->unk0x58 = 0;
	pThis->unk0x44 += PER_FRAME(1.0f);
	if (pThis->unk0x44 > pThis->unk0x4c) {
		if (pThis->unk0x48 == 1)
			pThis->unk0x48 = 0;
		else {
			if (pThis->unk0x40 == 1)
				pThis->unk0x40 = 0;
			else
				pThis->unk0x40 = 1;
			pThis->unk0x48 = 1;
		}
		pThis->unk0x44 = 0.0f;
	}
	scale = DIVIDED(100.0f, pThis->unk0x4c);
	if (pThis->unk0x48 == 1)
		percent = SCALED(pThis->unk0x44, scale);
	else
		percent = (pThis->unk0x4c - pThis->unk0x44) * scale;
	vStep.x = pThis->unk0x14[pThis->unk0x40].x * 0.01f;
	vStep.y = pThis->unk0x14[pThis->unk0x40].y * 0.01f;
	vStep.z = pThis->unk0x14[pThis->unk0x40].z * 0.01f;
	vStep.x *= percent;
	vStep.y *= percent;
	vStep.z *= percent;
	next.x = vStep.x + pThis->unk0x34.x;
	next.y = vStep.y + pThis->unk0x34.y;
	next.z = vStep.z + pThis->unk0x34.z;
	vDir.x = 0.0f;
	vDir.z = 0.0f;
	vDir.y = -5.0f;
	object = FUN_00428210(a, &next, &vDir, &normal, &hitPos, 3, 0.16f, 0.4f);
	if (object) {
		next.x = hitPos.x;
		next.y = hitPos.y;
		next.z = hitPos.z;
	}
	COPY_VECTOR(a->unk0x0c, next);
	if (pThis->unk0x48)
		yaw = pThis->unk0x2c[pThis->unk0x40];
	else
		yaw = pThis->unk0x2c[pThis->unk0x40] - PI;
	FUN_004221e4(&a->unk0x0c, 0.0f, yaw, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	return 1;
}

// FUNCTION: ISLAND2 0x007d4bc6
int FUN_007d4bc6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007d4670* pThis = (struct sUnk007d4670*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007d4be0
int FUN_007d4be0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007d4670* pThis = (struct sUnk007d4670*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007d4c1c
int FUN_007d4c1c(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007d4670* pThis = (struct sUnk007d4670*) a;

	*b = &pThis->unk0x40;
	return SAVED_TO(0x60, 0x40);
}

// FUNCTION: ISLAND2 0x007d4c41
int FUN_007d4c41(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007d4670* pThis = (struct sUnk007d4670*) a;

	memcpy(&pThis->unk0x40, b, SAVED_TO(0x60, 0x40));
	return 1;
}

// FUNCTION: ISLAND2 0x007d4c7a
struct sUnk0041abfe* FUN_007d4c7a(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007d4670* pThis;
	struct sUnk00401b8e* object;
	struct Vector3 normal;
	struct Vector3 start;
	struct Vector3 dir;
	struct Vector3 hitPos;

	if (!c) {
		struct sUnk0044406e* actor;

		actor = a->unk0x5c;
		actor->unk0x10 = FUN_00447a0f(1, a, -2);
		FUN_00446ec6(actor->unk0x10, 0.016666666f);
		FUN_00446796(actor->unk0x10, 0.0f);
		FUN_00446fe4(actor->unk0x10, DEGREES(30));
		FUN_0044706a(actor->unk0x10, 0.2f);
		FUN_0044708d(actor->unk0x10, 0.75f);
		FUN_004470f6(actor->unk0x10, 0.25f);
	}
	else {
		FUN_004299c0(g_unk0x05d50dc0, 1, 1, 1);
		FUN_004299c0(g_unk0x05d50dc4, 1, 1, 1);
		FUN_004299c0(g_unk0x05d50dc8, 1, 1, 1);
	}
	if (!c) {
		pThis = (struct sUnk007d4670*) FUN_0041c028(sizeof(struct sUnk007d4670), 1, FILE_NAME, 515);
		pThis->unk0x00.unk0x04 = &g_unk0x0093e0e0;
		COPY_POSITION(start, a);
		dir.x = 0.0f;
		dir.y = -5.0f;
		dir.z = 0.0f;
		object = FUN_00428210(a, &start, &dir, &normal, &hitPos, 3, 0.16f, 0.4f);
		if (object) {
			COPY_VECTOR(a->unk0x0c, hitPos);
		}
		COPY_VECTOR(start, g_unk0x00975e44[92].unk0x0c);
		object = FUN_00428210(&g_unk0x00975e44[92], &start, &dir, &normal, &hitPos, 3, 0.16f, 0.4f);
		if (object) {
			COPY_VECTOR(g_unk0x00975e44[92].unk0x0c, hitPos);
		}
		COPY_VECTOR(start, g_unk0x00975e44[93].unk0x0c);
		object = FUN_00428210(&g_unk0x00975e44[93], &start, &dir, &normal, &hitPos, 3, 0.16f, 0.4f);
		if (object) {
			COPY_VECTOR(g_unk0x00975e44[93].unk0x0c, hitPos);
		}
		COPY_POSITION(start, a);
		COPY_VECTOR(dir, g_unk0x00975e44[92].unk0x0c);
		pThis->unk0x14[0].x = dir.x - start.x;
		pThis->unk0x14[0].y = dir.y - start.y;
		pThis->unk0x14[0].z = dir.z - start.z;
		COPY_VECTOR(dir, g_unk0x00975e44[93].unk0x0c);
		pThis->unk0x14[1].x = dir.x - start.x;
		pThis->unk0x14[1].y = dir.y - start.y;
		pThis->unk0x14[1].z = dir.z - start.z;
		pThis->unk0x2c[0] = atan2(pThis->unk0x14[0].x, pThis->unk0x14[0].z);
		pThis->unk0x2c[1] = atan2(pThis->unk0x14[1].x, pThis->unk0x14[1].z);
		pThis->unk0x34 = start;
		FUN_00422878(&g_unk0x05d50d80);
		g_unk0x05d50dc0 = FUN_00429900("smoke2.par", &g_unk0x05d50d80, 0.0f, 0.3f, 0.2f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
		g_unk0x05d50dc4 = FUN_00429900("flame1.par", &g_unk0x05d50d80, 0.0f, 0.3f, 0.2f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
		g_unk0x05d50dc8 = FUN_00429900("flame1.par", &g_unk0x05d50d80, 0.0f, 0.3f, 0.2f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	}
	else {
		pThis = (struct sUnk007d4670*) c;
		COPY_VECTOR(a->unk0x0c, pThis->unk0x34);
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x40 = 0;
	pThis->unk0x44 = 0.0f;
	pThis->unk0x48 = 1;
	pThis->unk0x4c = 60.0f;
	g_unk0x05d50d78 = 0;
	a->unk0x60 |= 0x40;
	pThis->unk0x50 = 0;
	pThis->unk0x54 = 0;
	pThis->unk0x5c = 0;
	FUN_00447297(a->unk0x5c->unk0x10, a, 0);
	FUN_004232a3(a->unk0x08, 100, 0.0f);
	pThis->unk0x58 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007d51e6
int FUN_007d51e6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007d4670* pThis = (struct sUnk007d4670*) b;

	FUN_0041c050(b);
	return 1;
}
