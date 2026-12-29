#include <math.h>
#include <string.h>

#include "GSMS_MI.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "seabed.h"
#include "unk00401a20.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\seabed.c"

struct sUnk0041af55 g_unk0x00974848 = {FUN_0086dcd3, FUN_0086dce6, FUN_0086ddf9, FUN_0086dcf9, FUN_0086dd42, FUN_0086dd24};
struct sUnk0041af55 g_unk0x00974860 = {FUN_0086de4c, FUN_0086de5f, FUN_0086e08a, FUN_0086de72, FUN_0086df8d, FUN_0086df6f};
struct sUnk0041af55 g_unk0x00974878 = {FUN_0086e0b3, FUN_0086e0c6, FUN_0086e4f5, FUN_0086e0e3, FUN_0086e41c, FUN_0086e3fe};
struct sUnk0041af55 g_unk0x00974890 = {FUN_0086e514, FUN_0086e527, FUN_0086e67e, FUN_0086e53a, FUN_0086e5cd, FUN_0086e5af};

// GLOBAL: ISLAND2 0x05de1c94
struct sUnk00401b8e* g_unk0x05de1c94[3];
float g_unk0x05de1ca0;
// GLOBAL: ISLAND2 0x05de1ca4
struct sUnk00401b8e* g_unk0x05de1ca4;
// GLOBAL: ISLAND2 0x05de1ca8
float g_unk0x05de1ca8;
// GLOBAL: ISLAND2 0x05de1cac
float g_unk0x05de1cac;

// FUNCTION: ISLAND2 0x0086dc30
void FUN_0086dc30(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0044406e* info = a->unk0x5c;
	struct sUnk0041abfe* node;
	int count;

	if (!info)
		return;
	node = info->unk0x00;
	for (count = 0; node; count++) {
		if (node == b) {
			info->unk0x04 = node;
			info->unk0x08 = 1 << count;
		}
		node = node->unk0x10;
	}
}

// FUNCTION: ISLAND2 0x0086dc97
void FUN_0086dc97(struct sUnk00401b8e* a)
{
	int i;

	for (i = 0; i < 3; i++) {
		if (!g_unk0x05de1c94[i])
			g_unk0x05de1c94[i] = a;
	}
}

// FUNCTION: ISLAND2 0x0086dcd3
int FUN_0086dcd3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0086dcd3* info = (struct sUnk0086dcd3*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0086dce6
int FUN_0086dce6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0086dcd3* info = (struct sUnk0086dcd3*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0086dcf9
int FUN_0086dcf9(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0086dcd3* info = (struct sUnk0086dcd3*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0086dd24
int FUN_0086dd24(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0086dcd3* info = (struct sUnk0086dcd3*) a;

	*b = &info->unk0x18;
	return sizeof(info->unk0x18);
}

// FUNCTION: ISLAND2 0x0086dd42
int FUN_0086dd42(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0086dcd3* info = (struct sUnk0086dcd3*) a;

	memcpy(&info->unk0x18, b, sizeof(info->unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0086dd6a
struct sUnk0041abfe* FUN_0086dd6a(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* params = b;
	struct sUnk0086dcd3* info;

	if (!c) {
		info = (struct sUnk0086dcd3*) FUN_0041c028(sizeof(struct sUnk0086dcd3), 1, FILE_NAME, 300);
		info->unk0x00.unk0x04 = &g_unk0x00974848;
	}
	else
		info = (struct sUnk0086dcd3*) c;
	info->unk0x00.unk0x00 = d;
	info->unk0x00.unk0x0c = e;
	info->unk0x00.unk0x0e = f;
	FUN_0086dc30(a, &info->unk0x00);
	FUN_0042b150(a, 255, 3);
	info->unk0x18.unk0x00 = 0;
	return &info->unk0x00;
}

// FUNCTION: ISLAND2 0x0086ddf9
int FUN_0086ddf9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0086dcd3* info = (struct sUnk0086dcd3*) b;
	int i;

	for (i = 0; i < 3; i++)
		g_unk0x05de1c94[i] = 0;
	g_unk0x05de1ca0 = 0.0f;
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0086de4c
int FUN_0086de4c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0086de4c* info = (struct sUnk0086de4c*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0086de5f
int FUN_0086de5f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0086de4c* info = (struct sUnk0086de4c*) b;

	return 1;
}

// Unused space: 20 bytes, here limit and rgb.
// FUNCTION: ISLAND2 0x0086de72
int FUN_0086de72(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0086de4c* info = (struct sUnk0086de4c*) b;
	float limit;
	float farClip;
	int rgb[4];

	a->unk0x60 |= 1;
	FUN_00429d60(&farClip);
	FUN_00422342(&a->unk0x0c, 0.0f, info->unk0x18.unk0x00, 0.0f, d->unk0x00.x, a->unk0x0c.y, d->unk0x00.z, farClip, d->unk0x00.y + 100.0f, farClip);
	if (info->unk0x14.unk0x00) {
		info->unk0x18.unk0x00 += DEGREES(0.025f) * g_unk0x008a0850;
		if (info->unk0x18.unk0x00 < -PI)
			info->unk0x18.unk0x00 += 2.0f * PI;
		else if (info->unk0x18.unk0x00 > PI)
			info->unk0x18.unk0x00 -= 2.0f * PI;
	}
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0086df6f
int FUN_0086df6f(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0086de4c* info = (struct sUnk0086de4c*) a;

	*b = &info->unk0x18;
	return sizeof(info->unk0x18);
}

// FUNCTION: ISLAND2 0x0086df8d
int FUN_0086df8d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0086de4c* info = (struct sUnk0086de4c*) a;

	memcpy(&info->unk0x18, b, sizeof(info->unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0086dfb5
struct sUnk0041abfe* FUN_0086dfb5(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* params = b;
	struct sUnk0086de4c* info;
	int rgb;

	if (!c) {
		info = (struct sUnk0086de4c*) FUN_0041c028(sizeof(struct sUnk0086de4c), 1, FILE_NAME, 620);
		info->unk0x00.unk0x04 = &g_unk0x00974860;
	}
	else
		info = (struct sUnk0086de4c*) c;
	info->unk0x00.unk0x00 = d;
	info->unk0x00.unk0x0c = e;
	info->unk0x00.unk0x0e = f;
	FUN_0042b150(a, 255, 2);
	a->unk0x60 |= 0x10;
	info->unk0x18.unk0x00 = 0.0f;
	info->unk0x14.unk0x00 = b != 0;
	FUN_0086dc30(a, &info->unk0x00);
	g_unk0x05de1ca4 = a;
	rgb = -1;
	FUN_00425b80(a->unk0x04, 20, &rgb, 0);
	return &info->unk0x00;
}

// FUNCTION: ISLAND2 0x0086e08a
int FUN_0086e08a(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0086de4c* info = (struct sUnk0086de4c*) b;

	g_unk0x05de1ca4 = 0;
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0086e0b3
int FUN_0086e0b3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0086e0b3* info = (struct sUnk0086e0b3*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0086e0c6
int FUN_0086e0c6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0086e0b3* info = (struct sUnk0086e0b3*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0086e0d9
int FUN_0086e0d9()
{
	return 97;
}

// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x0086e0e3
int FUN_0086e0e3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0086e0b3* me = (struct sUnk0086e0b3*) b;
	int count = 0;
	int moved = 0;
	int start;
	int isFog;
	unsigned int farFog;
	int rgb;
	float dist;
	float offsetZ;
	struct Vector3 delta;
	float farthest;
	float offsetX;
	float step;

	if (!me->unk0x18.unk0x0c) {
		me->unk0x18.unk0x00 = g_unk0x009ccb18.unk0x00;
		me->unk0x18.unk0x0c = 1;
	}
	a->unk0x60 |= 1;
	FUN_00429d00(&isFog, &start, &farFog, &rgb);
	dist = FUN_0042a8b0();
	if (farFog > dist || !isFog)
		farthest = dist * 1.0f;
	else
		farthest = farFog;
	g_unk0x05de1ca8 += DEGREES(1.0f) * g_unk0x008a0850;
	g_unk0x05de1cac += DEGREES(0.67f) * g_unk0x008a0850;
	offsetX = (float) (FSIN(g_unk0x05de1ca8) + cos(g_unk0x05de1cac)) * 4.0f;
	offsetZ = (float) (FCOS(g_unk0x05de1ca8) + sin(g_unk0x05de1cac)) * 4.0f;
	do {
		moved = 0;
		count++;
		delta.x = g_unk0x009ccb18.unk0x00.x - me->unk0x18.unk0x00.x;
		delta.y = g_unk0x009ccb18.unk0x00.y - me->unk0x18.unk0x00.y;
		delta.z = g_unk0x009ccb18.unk0x00.z - me->unk0x18.unk0x00.z;
		step = farthest * 2.5f;
		if (FABS(delta.x) > step * 0.1f) {
			if (delta.x > 0.0f) {
				me->unk0x18.unk0x00.x += step * 0.1f;
				moved = 1;
			}
			else {
				me->unk0x18.unk0x00.x -= step * 0.1f;
				moved = 1;
			}
		}
		if (FABS(delta.z) > step * 0.1f) {
			if (delta.z > 0.0f) {
				me->unk0x18.unk0x00.z += step * 0.1f;
				moved = 1;
			}
			else {
				me->unk0x18.unk0x00.z -= step * 0.1f;
				moved = 1;
			}
		}
	} while (moved && count < 200);
	FUN_00422342(&a->unk0x0c, 0.0f, 0.0f, 0.0f, me->unk0x18.unk0x00.x + offsetX, g_unk0x05de1ca0 - 2.0f, me->unk0x18.unk0x00.z + offsetZ, step, 1.0f, step);
	a->unk0x0c.y = g_unk0x05de1ca0;
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0086e3fe
int FUN_0086e3fe(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0086e0b3* info = (struct sUnk0086e0b3*) a;

	*b = &info->unk0x18;
	return sizeof(info->unk0x18);
}

// FUNCTION: ISLAND2 0x0086e41c
int FUN_0086e41c(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0086e0b3* info = (struct sUnk0086e0b3*) a;

	memcpy(&info->unk0x18, b, sizeof(info->unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0086e444
struct sUnk0041abfe* FUN_0086e444(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* params = b;
	struct sUnk0086e0b3* info;

	if (!c) {
		info = (struct sUnk0086e0b3*) FUN_0041c028(sizeof(struct sUnk0086e0b3), 1, FILE_NAME, 999);
		info->unk0x00.unk0x04 = &g_unk0x00974878;
	}
	else
		info = (struct sUnk0086e0b3*) c;
	info->unk0x00.unk0x00 = d;
	info->unk0x00.unk0x0c = e;
	info->unk0x00.unk0x0e = f;
	a->unk0x60 |= 0x10;
	FUN_0042b390(a, FUN_0086e0d9);
	FUN_0042b150(a, 255, 3);
	FUN_0086dc30(a, &info->unk0x00);
	info->unk0x18.unk0x0c = 0;
	return &info->unk0x00;
}

// FUNCTION: ISLAND2 0x0086e4f5
int FUN_0086e4f5(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0086e0b3* info = (struct sUnk0086e0b3*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0086e514
int FUN_0086e514(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0086e514* info = (struct sUnk0086e514*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0086e527
int FUN_0086e527(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0086e514* info = (struct sUnk0086e514*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0086e53a
int FUN_0086e53a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0086e514* info = (struct sUnk0086e514*) b;
	void* p;
	void* q;

	FUN_00425b80(a->unk0x04, 0, &info->unk0x14.unk0x04, &info->unk0x14.unk0x00);
	p = FUN_00426100(a->unk0x04, 0);
	q = FUN_00426120(a->unk0x04, 0);
	FUN_00426140(p, &a->unk0x0c, q, 0);
	return 1;
}

// FUNCTION: ISLAND2 0x0086e5af
int FUN_0086e5af(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0086e514* info = (struct sUnk0086e514*) a;

	*b = &info->unk0x1c;
	return sizeof(info->unk0x1c);
}

// FUNCTION: ISLAND2 0x0086e5cd
int FUN_0086e5cd(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0086e514* info = (struct sUnk0086e514*) a;

	memcpy(&info->unk0x1c, b, sizeof(info->unk0x1c));
	return 1;
}

// FUNCTION: ISLAND2 0x0086e5f5
struct sUnk0041abfe* FUN_0086e5f5(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0086e5f5* params = (struct sUnk0086e5f5*) b;
	struct sUnk0086e514* info;

	if (!c) {
		info = (struct sUnk0086e514*) FUN_0041c028(sizeof(struct sUnk0086e514), 1, FILE_NAME, 1298);
		info->unk0x00.unk0x04 = &g_unk0x00974890;
	}
	else
		info = (struct sUnk0086e514*) c;
	info->unk0x00.unk0x00 = d;
	info->unk0x00.unk0x0c = e;
	info->unk0x00.unk0x0e = f;
	info->unk0x14.unk0x04 = params->unk0x04;
	info->unk0x14.unk0x00 = params->unk0x00;
	FUN_0086dc30(a, &info->unk0x00);
	return &info->unk0x00;
}

// FUNCTION: ISLAND2 0x0086e67e
int FUN_0086e67e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0086e514* info = (struct sUnk0086e514*) b;

	FUN_0041c050(b);
	return 1;
}
