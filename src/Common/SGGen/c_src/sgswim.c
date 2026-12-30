#include <string.h>

#include "Collision.h"
#include "Material2.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SGVehic.h"
#include "seabed.h"
#include "sgswim.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0087ea40.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "maths.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\sgswim.c"

struct sUnk0041af55 g_unk0x00974d38 = {FUN_00878f70, FUN_008796bf, FUN_008797b6, FUN_008796d2, FUN_0087971b, FUN_008796fd};
float g_unk0x00974d50 = 13.0f;
// GLOBAL: ISLAND2 0x00974d54
float g_unk0x00974d54 = 3.0f;
struct sUnk0041af55 g_unk0x00974d58 = {FUN_008797d5, FUN_008797e8, FUN_00879a88, FUN_008797fb, FUN_008799fe, FUN_008799e0};
// GLOBAL: ISLAND2 0x00974d70
float g_unk0x00974d70 = 1.0f;
// GLOBAL: ISLAND2 0x00974d74
float g_unk0x00974d74 = 1.0f;

// The edges of the water.
// GLOBAL: ISLAND2 0x00974de4
float g_unk0x00974de4 = -1840.0f;
// GLOBAL: ISLAND2 0x00974de8
float g_unk0x00974de8 = 1840.0f;

// GLOBAL: ISLAND2 0x05de1e88
int g_unk0x05de1e88;
// GLOBAL: ISLAND2 0x05de1e8c
float g_unk0x05de1e8c;
// GLOBAL: ISLAND2 0x05de1e90
struct Vector3 g_unk0x05de1e90;

short g_unk0x00974de0 = 1;

// Unused space: 12 bytes, here spare.
// FUNCTION: ISLAND2 0x00878f70
int FUN_00878f70(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0041f9c9 joyPad;
	struct sUnk00878f70* me = (struct sUnk00878f70*) b;
	unsigned char smooth;
	struct Vector3 start;
	struct Vector3 ray;
	struct Vector3 from;
	struct Vector3 hitPos;
	struct Vector3 spare;
	struct sUnk00401b8e* collided = 0;
	float depth;
	struct Vector3 norm;
	struct Vector3 vel;
	struct Vector3 forward;

	smooth = 1;
	if (me->unk0x00.unk0x08 != g_unk0x009ccafc) {
		me->unk0x18.unk0x00 = 0;
		me->unk0x18.unk0x04 = 0.0f;
	}
	if (me->unk0x18.unk0x00) {
		if (g_unk0x00975e7c & 1)
			a->unk0x50 -= DEGREES(5.0f);
		if (g_unk0x00975e7c & 2)
			a->unk0x50 += DEGREES(5.0f);
		if (g_unk0x00975e7c & 4) {
			if (me->unk0x18.unk0x04 < 0.8f)
				me->unk0x18.unk0x04 += 0.08f;
			else
				me->unk0x18.unk0x04 = 0.8f;
		}
		else if (me->unk0x18.unk0x04 > 0.0f) {
			me->unk0x18.unk0x04 -= 0.04f;
			if (me->unk0x18.unk0x04 <= 0.0f)
				FUN_004232a3(a->unk0x08, 65, 0.0f);
		}
		else
			me->unk0x18.unk0x04 = 0.0f;
		FUN_0041f9c9(0, &joyPad);
		if (joyPad.unk0x04 > 20 || joyPad.unk0x04 < -20)
			a->unk0x50 += DEGREES(joyPad.unk0x04 >> 5);
		if (joyPad.unk0x08 < -20 && joyPad.unk0x08 <= 0)
			me->unk0x18.unk0x04 = -(joyPad.unk0x08 >> 1);
		if (FUN_0042332b(a->unk0x08) != 9 && me->unk0x18.unk0x04 > 0.0f)
			FUN_004232a3(a->unk0x08, 9, 0.0f);
		FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
		COPY_ROW(forward, a->unk0x0c, 2);
		vel.x = SCALED(me->unk0x18.unk0x04, forward.x);
		vel.z = SCALED(me->unk0x18.unk0x04, forward.z);
		COPY_POSITION(from, a);
		g_unk0x009d0cf4 = 1;
		start = from;
		start.y += 3.6f;
		ray.x = vel.x * g_unk0x008a0850;
		ray.y = 0.0f;
		ray.z = vel.z * g_unk0x008a0850;
		collided = FUN_00428210(a, &start, &ray, &norm, &hitPos, 3, 0.4f, 0.4f);
		if (collided) {
			struct Vector3 wall;
			float dot;

			wall.x = ray.x;
			wall.y = 0.0f;
			wall.z = ray.z;
			dot = norm.x * wall.x + norm.y * wall.y + norm.z * wall.z;
			vel.x -= norm.x * dot;
			vel.z -= norm.z * dot;
			start = from;
			start.y += 3.6f;
			ray.x = vel.x;
			ray.y = 0.0f;
			ray.z = vel.z;
			collided = FUN_00428210(a, &start, &ray, &norm, &hitPos, 3, 0.4f, 0.4f);
			if (collided) {
				vel.x = 0.0f;
				vel.y = 0.0f;
				vel.z = 0.0f;
			}
		}
		a->unk0x0c.x += vel.x * g_unk0x008a0850;
		a->unk0x0c.z += vel.z * g_unk0x008a0850;
		a->unk0x0c.y = g_unk0x05de1ca0;
		if (g_unk0x009ccb00->unk0x0c.x < g_unk0x00974de4) {
			g_unk0x009ccb18.unk0x00.x += g_unk0x00974de8 - g_unk0x00974de4;
			g_unk0x009ccb18.unk0x0c.x += g_unk0x00974de8 - g_unk0x00974de4;
			g_unk0x009ccb00->unk0x0c.x += g_unk0x00974de8 - g_unk0x00974de4;
		}
		else if (g_unk0x009ccb00->unk0x0c.x > g_unk0x00974de8) {
			g_unk0x009ccb18.unk0x00.x -= g_unk0x00974de8 - g_unk0x00974de4;
			g_unk0x009ccb18.unk0x0c.x -= g_unk0x00974de8 - g_unk0x00974de4;
			g_unk0x009ccb00->unk0x0c.x -= g_unk0x00974de8 - g_unk0x00974de4;
		}
		if (g_unk0x009ccb00->unk0x0c.z < g_unk0x00974de4) {
			g_unk0x009ccb18.unk0x00.z += g_unk0x00974de8 - g_unk0x00974de4;
			g_unk0x009ccb18.unk0x0c.z += g_unk0x00974de8 - g_unk0x00974de4;
			g_unk0x009ccb00->unk0x0c.z += g_unk0x00974de8 - g_unk0x00974de4;
		}
		else if (g_unk0x009ccb00->unk0x0c.z > g_unk0x00974de8) {
			g_unk0x009ccb18.unk0x00.z -= g_unk0x00974de8 - g_unk0x00974de4;
			g_unk0x009ccb18.unk0x0c.z -= g_unk0x00974de8 - g_unk0x00974de4;
			g_unk0x009ccb00->unk0x0c.z -= g_unk0x00974de8 - g_unk0x00974de4;
		}
		if (FUN_0042332b(a->unk0x08) != 65) {
			FUN_0042336a(a->unk0x08, me->unk0x18.unk0x04 * 0.125f * 8.0f);
			g_unk0x05de1e88 = FUN_0042333f(a->unk0x08);
			if (g_unk0x05de1e88 >= 18 && g_unk0x05de1e88 <= 20)
				FUN_0042a1a0(g_unk0x05de1cfc);
		}
		else {
			FUN_0042336a(a->unk0x08, 0.5f);
			g_unk0x05de1e88 = FUN_0042333f(a->unk0x08);
			if (g_unk0x05de1e88 >= 18 && g_unk0x05de1e88 <= 20)
				FUN_0042a1a0(g_unk0x05de1cfc);
		}
	}
	else {
		a->unk0x0c.y = g_unk0x05de1ca0;
		me->unk0x18.unk0x00 = FUN_0042336a(a->unk0x08, 1.0f);
		g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.y -= 0.8f;
		FUN_0042a1a0(g_unk0x05de1d90);
		if (me->unk0x18.unk0x00 == 2) {
			FUN_004232a3(a->unk0x08, 65, 0.0f);
			g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 &= ~2;
		}
		FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	}
	FUN_0041b60e(&g_unk0x009ccb18, g_unk0x009ccb08, 0, smooth);
	if (g_unk0x00979ca0)
		g_unk0x009ccb18.unk0x00.y += g_unk0x00974d54;
	depth = ACTOR_HEIGHT(a);
	FUN_0041b76c(&g_unk0x009ccb18, depth, g_unk0x009ccb10);
	FUN_0087ec2c(a);
	return 1;
}

// FUNCTION: ISLAND2 0x008796bf
int FUN_008796bf(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00878f70* info = (struct sUnk00878f70*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x008796d2
int FUN_008796d2(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00878f70* info = (struct sUnk00878f70*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x008796fd
int FUN_008796fd(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00878f70* info = (struct sUnk00878f70*) a;

	*b = &info->unk0x18;
	return sizeof(info->unk0x18);
}

// FUNCTION: ISLAND2 0x0087971b
int FUN_0087971b(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00878f70* info = (struct sUnk00878f70*) a;

	memcpy(&info->unk0x18, b, sizeof(info->unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x00879743
struct sUnk0041abfe* FUN_00879743(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* params = b;
	struct sUnk00878f70* info;

	if (!c) {
		info = (struct sUnk00878f70*) FUN_0041c028(sizeof(struct sUnk00878f70), 1, FILE_NAME, 815);
		info->unk0x00.unk0x04 = &g_unk0x00974d38;
	}
	else
		info = (struct sUnk00878f70*) c;
	info->unk0x18.unk0x04 = 0.0f;
	info->unk0x00.unk0x00 = d;
	info->unk0x00.unk0x0c = e;
	info->unk0x00.unk0x0e = f;
	info->unk0x18.unk0x01 = 0;
	return &info->unk0x00;
}

// FUNCTION: ISLAND2 0x008797b6
int FUN_008797b6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00878f70* info = (struct sUnk00878f70*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x008797d5
int FUN_008797d5(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk008797d5* info = (struct sUnk008797d5*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x008797e8
int FUN_008797e8(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk008797d5* info = (struct sUnk008797d5*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x008797fb
int FUN_008797fb(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk008797d5* info = (struct sUnk008797d5*) b;
	int state = FUN_00411495(info->unk0x00.unk0x00);
	float dist;
	struct Vector3 diff;
	struct Vector3 forward;

	if (state & 2) {
		FUN_004114b7(197, -1);
		a->unk0x50 = g_unk0x009ccb00->unk0x50;
		FUN_00422342(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, g_unk0x009ccb00->unk0x0c.x, g_unk0x05de1ca0, g_unk0x009ccb00->unk0x0c.z, g_unk0x00974d70, g_unk0x00974d70, g_unk0x00974d70);
		diff.x = g_unk0x05de1e90.x - g_unk0x009ccb00->unk0x0c.x;
		diff.y = g_unk0x05de1e90.y - g_unk0x009ccb00->unk0x0c.y;
		diff.z = g_unk0x05de1e90.z - g_unk0x009ccb00->unk0x0c.z;
		diff.y = 0.0f;
		dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
		COPY_ROW(forward, g_unk0x009ccb00->unk0x0c, 2);
		forward.x *= g_unk0x05de1e8c - dist * g_unk0x00974d74;
		forward.y *= g_unk0x05de1e8c - dist * g_unk0x00974d74;
		forward.z *= g_unk0x05de1e8c - dist * g_unk0x00974d74;
		a->unk0x0c.x += forward.x;
		a->unk0x0c.y += forward.y;
		a->unk0x0c.z += forward.z;
		FUN_0042b080(a, b, c, d);
	}
	else if (FUN_00411495(197) == -1)
		FUN_004114b7(197, 4);
	COPY_POSITION(g_unk0x05de1e90, g_unk0x009ccb00);
	return 1;
}

// FUNCTION: ISLAND2 0x008799e0
int FUN_008799e0(struct sUnk0041abfe* a, void** b)
{
	struct sUnk008797d5* info = (struct sUnk008797d5*) a;

	*b = &info->unk0x15;
	return sizeof(info->unk0x15);
}

// FUNCTION: ISLAND2 0x008799fe
int FUN_008799fe(struct sUnk0041abfe* a, void* b)
{
	struct sUnk008797d5* info = (struct sUnk008797d5*) a;

	memcpy(&info->unk0x15, b, sizeof(info->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x00879a26
struct sUnk0041abfe* FUN_00879a26(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* params = b;
	struct sUnk008797d5* info;

	if (!c) {
		info = (struct sUnk008797d5*) FUN_0041c028(sizeof(struct sUnk008797d5), 1, FILE_NAME, 1170);
		info->unk0x00.unk0x04 = &g_unk0x00974d58;
	}
	else
		info = (struct sUnk008797d5*) c;
	info->unk0x00.unk0x00 = d;
	info->unk0x00.unk0x0c = e;
	info->unk0x00.unk0x0e = f;
	return &info->unk0x00;
}

// FUNCTION: ISLAND2 0x00879a88
int FUN_00879a88(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk008797d5* info = (struct sUnk008797d5*) b;

	FUN_0041c050(b);
	return 1;
}
