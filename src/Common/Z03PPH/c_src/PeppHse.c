#include <math.h>
#include <string.h>

#include "DrawHUD.h"
#include "maths.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk00424c90.h"
#include "unk0042a870.h"
#include "unk00881810.h"
#include "unk008809f0.h"
#include "vectormaths.h"

#include "Common/Z03PPH/c_hdrs/PeppComp.h"
#include "Common/Z03PPH/c_hdrs/PeppHse.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z03PPH\\c_src\\PeppHse.c"

struct sUnk0041af55 g_unk0x008dad30 = {FUN_005b964d, FUN_005b9953, FUN_005b9d86, FUN_005b9a0b, FUN_005b9aa8, FUN_005b9a80};
struct sUnk0041af55 g_unk0x008dad60 = {FUN_005b9db6, FUN_005b9f0c, FUN_005ba05f, FUN_005b9f26, FUN_005b9f98, FUN_005b9f73};
struct sUnk0041af55 g_unk0x008dad78 = {FUN_005ba08f, FUN_005ba0a9, FUN_005ba1e8, FUN_005ba0c3, FUN_005ba135, FUN_005ba110};
int g_unk0x05d4d434;
int g_unk0x05d4d438;

// Unused space: 36 bytes, here scale, speed, offset, here and index.
// FUNCTION: ISLAND2 0x005b9400
void FUN_005b9400(struct sUnk00401b8e* a, struct Vector3* b, struct sUnk005b964d* c)
{
	float scale;
	float speed;
	float heightDiff;
	struct Vector3 offset;
	struct Vector3 here;
	struct Vector3 delta;
	int index;

	COPY_POSITION(*b, a);
	delta.x = b->x - c->unk0x14[c->unk0xa4].x;
	delta.y = b->y - c->unk0x14[c->unk0xa4].y;
	delta.z = b->z - c->unk0x14[c->unk0xa4].z;
	heightDiff = a->unk0x0c.y - c->unk0x14[0].y;
	if (heightDiff > 0.0f)
		c->unk0xa4 = 1;
	else
		c->unk0xa4 = 0;
}

// Returns the place where the actor stands, or -1.
// Unused space: 4 bytes, here k.
// FUNCTION: ISLAND2 0x005b94cc
int FUN_005b94cc(struct sUnk00401b8e* a, struct sUnk005b964d* b)
{
	struct Vector3 dest;
	struct Vector3 tmp;
	float angle;
	struct Vector3 offset;
	int i;
	int k;

	for (i = 0; i < 5; i++) {
		if (b->unk0x70[i] == 2)
			angle = FABS(g_unk0x00975e44[33].unk0x50 - PI);
		else
			angle = FABS(g_unk0x00975e44[33].unk0x50);
		if (b->unk0x70[i] && angle > 0.78f)
			continue;
		FUN_00422772(&tmp, &a->unk0x0c, &b->unk0x34[i]);
		COPY_POSITION(dest, &g_unk0x00975e44[33]);
		offset.x = tmp.x - dest.x;
		offset.y = tmp.y - dest.y;
		offset.z = tmp.z - dest.z;
		if (FABS(offset.x) > b->unk0x84[i])
			continue;
		if (FABS(offset.z) > b->unk0x84[i])
			continue;
		return i;
	}
	return -1;
}

// Moves the camera, and shows what the button does at this place.
// Unused space: 8 bytes, here flag and k.
// FUNCTION: ISLAND2 0x005b964d
int FUN_005b964d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	int flag;
	int choice;
	struct Vector3 delta;
	float len;
	int k;
	struct sUnk005b964d* pThis = (struct sUnk005b964d*) b;

	FUN_005b9400(&g_unk0x00975e44[33], &g_unk0x009ccb18.unk0x0c, pThis);
	delta.x = pThis->unk0x14[pThis->unk0xa4].x - pThis->unk0x98.x;
	delta.y = pThis->unk0x14[pThis->unk0xa4].y - pThis->unk0x98.y;
	delta.z = pThis->unk0x14[pThis->unk0xa4].z - pThis->unk0x98.z;
	len = (float) sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
	FUN_00881810(&delta);
	if (len < 0.1f)
		pThis->unk0x98 = pThis->unk0x14[pThis->unk0xa4];
	else {
		len *= 0.1f;
		delta.x *= len;
		delta.y *= len;
		delta.z *= len;
		ADD_TO_VECTOR(pThis->unk0x98, delta);
	}
	if (FUN_00411495(94) == 1) {
		if (g_unk0x00975e44[33].unk0x0c.z > 15.0f)
			g_unk0x05d4d438 = 1;
		choice = FUN_005b94cc(a, pThis);
		switch (choice) {
		case 0:
			g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = 2;
			g_unk0x05d4d434 = 0;
			if (g_unk0x00975e80 & 0x40)
				FUN_005b7cf3(0);
			break;
		case 4:
			g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = 0;
			g_unk0x05d4d434 = 1;
			if (g_unk0x00975e80 & 0x40)
				g_unk0x05d4d438 = 1;
			break;
		case 2:
			g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = 0;
			g_unk0x05d4d434 = 1;
			if (g_unk0x00975e80 & 0x40)
				g_unk0x05d4d438 = 1;
			break;
		case 1:
			g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = -1;
			g_unk0x05d4d434 = 0;
			if (g_unk0x00975e80 & 0x40)
				FUN_004114b7(94, 32);
			break;
		case 3:
			g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = 1;
			g_unk0x05d4d434 = 0;
			if (g_unk0x00975e80 & 0x40)
				FUN_004114b7(94, 2);
			break;
		default:
			g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = -1;
			g_unk0x05d4d434 = 0;
			break;
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x005b9953
int FUN_005b9953(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct Matrix4 camMatrix;
	struct sUnk005b964d* pThis = (struct sUnk005b964d*) b;

	COPY_POSITION(g_unk0x009ccb18.unk0x0c, &g_unk0x00975e44[33]);
	g_unk0x009ccb18.unk0x00 = pThis->unk0x98;
	g_unk0x009ccb18.unk0x18.x = g_unk0x009ccb18.unk0x18.z = 0.0f;
	g_unk0x009ccb18.unk0x18.y = 1.0f;
	FUN_00424c9c(&camMatrix, &g_unk0x009ccb18);
	return 1;
}

// Unused space: 256 bytes, here mat, view, matrix and trans.
// FUNCTION: ISLAND2 0x005b9a0b
int FUN_005b9a0b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct Matrix4 mat;
	struct Matrix4 view;
	struct Matrix4 matrix;
	struct Matrix4 trans;
	struct sUnk005b964d* pThis = (struct sUnk005b964d*) b;

	FUN_00424c9c(c, d);
	a->unk0x60 |= 3;
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x005b9a80
int FUN_005b9a80(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005b964d* pThis = (struct sUnk005b964d*) a;

	*b = &pThis->unk0x98;
	return SAVED_TO(0xa8, 0x98);
}

// FUNCTION: ISLAND2 0x005b9aa8
int FUN_005b9aa8(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005b964d* pThis = (struct sUnk005b964d*) a;

	memcpy(&pThis->unk0x98, b, SAVED_TO(0xa8, 0x98));
	return 1;
}

// FUNCTION: ISLAND2 0x005b9ae4
struct sUnk0041abfe* FUN_005b9ae4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct Vector3 target;
	struct Vector3 pos1;
	struct sUnk005b964d* pThis;

	if (!c) {
		pThis = (struct sUnk005b964d*) FUN_0041c028(sizeof(struct sUnk005b964d), 1, FILE_NAME, 518);
		pThis->unk0x00.unk0x04 = &g_unk0x008dad30;
	}
	else
		pThis = (struct sUnk005b964d*) c;
	pThis->unk0x00.unk0x00 = 2;
	pThis->unk0x00.unk0x0c = 1;
	pThis->unk0x00.unk0x0e = 1;
	pThis->unk0x14[0].x = 10.4f;
	pThis->unk0x14[0].y = 8.8f;
	pThis->unk0x14[0].z = -8.0f;
	pThis->unk0x2c = 0;
	pThis->unk0x14[1].x = 0.0f;
	pThis->unk0x14[1].y = 18.4f;
	pThis->unk0x14[1].z = 8.48f;
	pThis->unk0x30 = 2;
	pThis->unk0x34[4].x = -6.0f;
	pThis->unk0x34[4].y = 0.96f;
	pThis->unk0x34[4].z = 10.0f;
	pThis->unk0x70[4] = 0;
	pThis->unk0x84[4] = 1.6f;
	pThis->unk0x34[1].x = -15.0f;
	pThis->unk0x34[1].y = 0.96f;
	pThis->unk0x34[1].z = 6.0f;
	pThis->unk0x70[1] = 0;
	pThis->unk0x84[1] = 8.0f;
	pThis->unk0x34[3].x = 10.772f;
	pThis->unk0x34[3].y = 0.96f;
	pThis->unk0x34[3].z = 3.8f;
	pThis->unk0x70[3] = 0;
	pThis->unk0x84[3] = 80.0f;
	pThis->unk0x34[0].x = -6.52f;
	pThis->unk0x34[0].y = 0.96f;
	pThis->unk0x34[0].z = -6.568f;
	pThis->unk0x70[0] = 0;
	pThis->unk0x84[0] = 8.0f;
	pThis->unk0x34[2].x = -6.0f;
	pThis->unk0x34[2].y = 0.96f;
	pThis->unk0x34[2].z = 10.0f;
	pThis->unk0x70[2] = 1;
	pThis->unk0x84[2] = 8.0f;
	COPY_POSITION(g_unk0x009ccb18.unk0x0c, &g_unk0x00975e44[33]);
	pThis->unk0xa4 = 1;
	pThis->unk0x98 = pThis->unk0x14[1];
	g_unk0x009ccb18.unk0x00 = pThis->unk0x98;
	target.x = 0.0f;
	target.y = 0.0f;
	target.z = 0.0f;
	pos1.x = 0.0f;
	pos1.y = 24.0f;
	pos1.z = -160.0f;
	FUN_00880a3f(&pos1, &target);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005b9d86
int FUN_005b9d86(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005b964d* pThis = (struct sUnk005b964d*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x005b9db6
int FUN_005b9db6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk005b9db6* pThis = (struct sUnk005b9db6*) b;

	switch (pThis->unk0x18) {
	case 0:
		pThis->unk0x1c = 0.0f;
		if (g_unk0x05d4d434 == 1)
			pThis->unk0x18 = 1;
		break;
	case 1:
		pThis->unk0x1c += 5.0f;
		if (pThis->unk0x1c >= 90.0f)
			pThis->unk0x18 = 2;
		if (!g_unk0x05d4d434)
			pThis->unk0x18 = 3;
		break;
	case 2:
		pThis->unk0x1c = 90.0f;
		if (!g_unk0x05d4d434)
			pThis->unk0x18 = 3;
		break;
	case 3:
		pThis->unk0x1c -= 5.0f;
		if (pThis->unk0x1c <= 0.0f)
			pThis->unk0x18 = 0;
		if (g_unk0x05d4d434 == 1)
			pThis->unk0x18 = 1;
		break;
	}
	FUN_004221e4(&g_unk0x00975e44[2].unk0x0c, 0.0f, DEGREES(pThis->unk0x1c), 0.0f, -3.763f, 0.0f, 14.598f);
	return 1;
}

// FUNCTION: ISLAND2 0x005b9f0c
int FUN_005b9f0c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005b9db6* pThis = (struct sUnk005b9db6*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005b9f26
int FUN_005b9f26(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk005b9db6* pThis = (struct sUnk005b9db6*) b;

	a->unk0x60 |= 1;
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x005b9f73
int FUN_005b9f73(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005b9db6* pThis = (struct sUnk005b9db6*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x20, 0x18);
}

// FUNCTION: ISLAND2 0x005b9f98
int FUN_005b9f98(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005b9db6* pThis = (struct sUnk005b9db6*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x20, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x005b9fd1
struct sUnk0041abfe* FUN_005b9fd1(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk005b9db6* pThis;

	if (!c) {
		pThis = (struct sUnk005b9db6*) FUN_0041c028(sizeof(struct sUnk005b9db6), 1, FILE_NAME, 881);
		pThis->unk0x00.unk0x04 = &g_unk0x008dad60;
	}
	else
		pThis = (struct sUnk005b9db6*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	pThis->unk0x1c = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005ba05f
int FUN_005ba05f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005b9db6* pThis = (struct sUnk005b9db6*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x005ba08f
int FUN_005ba08f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk005ba08f* pThis = (struct sUnk005ba08f*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005ba0a9
int FUN_005ba0a9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005ba08f* pThis = (struct sUnk005ba08f*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x005ba0c3
int FUN_005ba0c3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk005ba08f* pThis = (struct sUnk005ba08f*) b;

	a->unk0x60 |= 3;
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x005ba110
int FUN_005ba110(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005ba08f* pThis = (struct sUnk005ba08f*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x005ba135
int FUN_005ba135(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005ba08f* pThis = (struct sUnk005ba08f*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x005ba16e
struct sUnk0041abfe* FUN_005ba16e(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk005ba08f* pThis;

	if (!c) {
		pThis = (struct sUnk005ba08f*) FUN_0041c028(sizeof(struct sUnk005ba08f), 1, FILE_NAME, 1141);
		pThis->unk0x00.unk0x04 = &g_unk0x008dad78;
	}
	else
		pThis = (struct sUnk005ba08f*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005ba1e8
int FUN_005ba1e8(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005ba08f* pThis = (struct sUnk005ba08f*) b;

	FUN_0041c050(b);
	return 1;
}
