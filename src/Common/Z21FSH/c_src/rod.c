#include <stdio.h>
#include <string.h>

#include "Common/Z21FSH/c_hdrs/FSwitch.h"
#include "Common/Z21FSH/c_hdrs/Fishing.h"
#include "Common/Z21FSH/c_hdrs/Shoal.h"
#include "Common/Z21FSH/c_hdrs/rod.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00401a20.h"
#include "unk0040f790.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"
#include "unk00881810.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z21FSH\\c_src\\rod.c"

struct sUnk0041af55 g_unk0x00949ec0 = {FUN_0080efd0, FUN_0080efea, FUN_0080f8c1, FUN_0080f004, FUN_0080f7d3, FUN_0080f7ae};
struct Vector3 g_unk0x00949ed8 = {0.15f, -1.0f, 0.5f};
int g_unk0x00949ee4 = 14;
struct Vector3 g_unk0x00949ee8 = {0.0f, -0.5f, 0.0f};
struct Vector3 g_unk0x00949ef8 = {0.0f, 1.7f, 0.0f};
struct Vector3 g_unk0x05d516c8;

// FUNCTION: ISLAND2 0x0080efd0
int FUN_0080efd0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0080f80c* pThis = (struct sUnk0080f80c*) b;

	return 2;
}

// FUNCTION: ISLAND2 0x0080efea
int FUN_0080efea(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080f80c* pThis = (struct sUnk0080f80c*) b;

	return 1;
}

// Bends the rod, holds it in the hand of the player and draws it with its line.
// FUNCTION: ISLAND2 0x0080f004
int FUN_0080f004(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0080f80c* pThis = (struct sUnk0080f80c*) b;
	struct Vector3 upDir;
	struct Vector3 normal;
	struct Vector3 pos;
	struct Vector3 handPos;
	struct Vector3 point;
	struct Vector3 src;
	struct Matrix4 matrix;
	struct Vector3 delta;
	struct Vector3 upVec;
	struct Vector3 vec;
	struct Matrix4* pHand;
	struct Matrix4* pBone;
	struct Matrix4 rodMtx;
	struct Matrix4 identity = {
		{{{1.0f, 0.0f, 0.0f, 0.0f},
		{0.0f, 1.0f, 0.0f, 0.0f},
		{0.0f, 0.0f, 1.0f, 0.0f},
		{0.0f, 0.0f, 0.0f, 1.0f}}}
	};

	upDir.x = 0.0f;
	upDir.y = 1.0f;
	upDir.z = 0.0f;
	src.x = 0.0f;
	src.y = 0.0f;
	src.z = 0.0f;
	pos.x = 0.0f;
	pos.y = 0.0f;
	pos.z = 6.0f;
	if (FUN_00441102()) {
		FUN_0042b080(a, b, c, d);
		return 1;
	}
	if (g_unk0x05d51570->unk0x84 == 9)
		pThis->unk0x24 = 18.0f;
	else if (g_unk0x05d51570->unk0x84 == 11)
		pThis->unk0x24 = 29.0f;
	else
		pThis->unk0x24 = 9.0f;
	pThis->unk0x20 = pThis->unk0x24 - pThis->unk0x18;
	pThis->unk0x20 *= 0.02f;
	pThis->unk0x18 += pThis->unk0x1c;
	pThis->unk0x1c += pThis->unk0x20;
	pThis->unk0x1c *= 0.9f;
	FUN_0042324d(a->unk0x08, pThis->unk0x18);
	pHand = FUN_00423858(g_unk0x00975e44[6].unk0x08, g_unk0x00949ee4);
	COPY_VECTOR(src, *pHand);
	src.x += g_unk0x00949ed8.x;
	src.y += g_unk0x00949ed8.y;
	src.z += g_unk0x00949ed8.z;
	FUN_00422772(&handPos, &g_unk0x00975e44[6].unk0x0c, &src);
	if (g_unk0x05d51570->unk0x84 == 11)
		printf("");
	if (g_unk0x05d51570->unk0x84 > 7) {
		if (g_unk0x05d51570->unk0x84 >= 11) {
			if (g_unk0x05d51570->unk0xe8->unk0xb4)
				point = g_unk0x05d51570->unk0xe8->unk0x48;
			else
				point = g_unk0x05d51570->unk0xe8->unk0x00;
		}
		else
			point = g_unk0x05d51570->unk0x60;
		delta.x = handPos.x - point.x;
		delta.y = handPos.y - point.y;
		delta.z = handPos.z - point.z;
		FUN_00881810(&delta);
		normal.x = delta.y * upDir.z - delta.z * upDir.y;
		normal.y = delta.z * upDir.x - delta.x * upDir.z;
		normal.z = delta.x * upDir.y - delta.y * upDir.x;
		FUN_00881810(&normal);
		upVec.x = delta.y * normal.z - delta.z * normal.y;
		upVec.y = delta.z * normal.x - delta.x * normal.z;
		upVec.z = delta.x * normal.y - delta.y * normal.x;
		FUN_00881810(&upVec);
		a->unk0x0c.m[2][0] = normal.x;
		a->unk0x0c.m[2][1] = normal.y;
		a->unk0x0c.m[2][2] = normal.z;
		a->unk0x0c.m[1][0] = delta.x;
		a->unk0x0c.m[1][1] = delta.y;
		a->unk0x0c.m[1][2] = delta.z;
		a->unk0x0c.m[0][0] = upVec.x;
		a->unk0x0c.m[0][1] = upVec.y;
		a->unk0x0c.m[0][2] = upVec.z;
		COPY_VECTOR(a->unk0x0c, handPos);
		FUN_0042b080(a, b, c, d);
		pBone = FUN_00423858(a->unk0x08, 9);
		COPY_VECTOR(pos, *pBone);
		FUN_00422772(&vec, &a->unk0x0c, &pos);
		g_unk0x05d516c8 = vec;
		FUN_00410e00(&identity);
		FUN_0042b1e0(&vec, &point, -1, -1);
	}
	else if (g_unk0x05d51570->unk0x84 == 7) {
		FUN_004221e4(&matrix, g_unk0x00949ef8.x, g_unk0x00949ef8.y, g_unk0x00949ef8.z, g_unk0x00949ee8.x, g_unk0x00949ee8.y, g_unk0x00949ee8.z);
		pBone = FUN_00423858(g_unk0x00975e44[6].unk0x08, g_unk0x00949ee4);
		FUN_004225e5(&rodMtx, pBone, &matrix);
		FUN_004225e5(&a->unk0x0c, &g_unk0x00975e44[6].unk0x0c, &rodMtx);
		FUN_0042b080(a, b, c, d);
		pBone = FUN_00423858(a->unk0x08, 9);
		COPY_VECTOR(pos, *pBone);
		FUN_00422772(&vec, &a->unk0x0c, &pos);
		if (g_unk0x05d51570->unk0x94 < 3) {
			g_unk0x05d51570->unk0x60 = vec;
			FUN_0080c18b(g_unk0x05d51570, a);
		}
		else {
			FUN_00410e00(&identity);
			FUN_0042b1e0(&vec, &g_unk0x05d51570->unk0x60, -1, -1);
		}
		g_unk0x05d516c8 = vec;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0080f7ae
int FUN_0080f7ae(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0080f80c* pThis = (struct sUnk0080f80c*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x28, 0x18);
}

// FUNCTION: ISLAND2 0x0080f7d3
int FUN_0080f7d3(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0080f80c* pThis = (struct sUnk0080f80c*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x28, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0080f80c
struct sUnk0041abfe* FUN_0080f80c(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0080f80c* pThis;

	if (!c) {
		pThis = (struct sUnk0080f80c*) FUN_0041c028(sizeof(struct sUnk0080f80c), 1, FILE_NAME, 340);
		pThis->unk0x00.unk0x04 = &g_unk0x00949ec0;
	}
	else
		pThis = (struct sUnk0080f80c*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x24 = 9.0f;
	pThis->unk0x18 = 0.0f;
	pThis->unk0x1c = 0.0f;
	pThis->unk0x20 = 0.02f;
	FUN_004232a3(a->unk0x08, 1, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0080f8c1
int FUN_0080f8c1(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0080f80c* pThis = (struct sUnk0080f80c*) b;

	FUN_0041c050(b);
	return 1;
}
