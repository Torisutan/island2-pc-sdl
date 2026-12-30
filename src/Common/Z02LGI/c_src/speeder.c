#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z02LGI/c_hdrs/Human1.h"
#include "Common/Z02LGI/c_hdrs/speeder.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Manager.h"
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
#include "unk0042b6c0.h"
#include "unk008819f0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\speeder.c"

int g_unk0x05d4a3a8;
int g_unk0x05d4a3ac;
struct sUnk00401b8e* g_unk0x05d4a3b0;
float g_unk0x008ba190 = 22050.0f;
float g_unk0x008ba194 = 18500.0f;
float g_unk0x008ba198 = 118.3f;
struct sUnk0041af55 g_unk0x008ba178 = {FUN_004d1d19, FUN_004d23e4, FUN_004d298b, FUN_004d2539, FUN_004d277d, FUN_004d2758};
struct sUnk0041af55 g_unk0x008ba1a0 = {FUN_004d29d6, FUN_004d2a5a, FUN_004d2d23, FUN_004d2bc9, FUN_004d2c2a, FUN_004d2c05};

// FUNCTION: ISLAND2 0x004d1590
void FUN_004d1590(struct sUnk00401b8e* a)
{
	float* pos;

	pos = &a->unk0x0c.x;
	if (!strncmp((char*) a, "SPD0", 4))
		FUN_0042a0b0(g_unk0x05d49fa0);
	else if (!strncmp((char*) a, "SPD1", 4))
		FUN_0042a0b0(g_unk0x05d49df4);
	else if (!strncmp((char*) a, "SPD2", 4))
		FUN_0042a0b0(g_unk0x05d49e6c);
	else if (!strncmp((char*) a, "AMBU", 4))
		FUN_0042a0b0(g_unk0x05d49de0);
	else if (!strncmp((char*) a, "PCAR", 4))
		FUN_0042a0b0(g_unk0x05d49de4);
}

// FUNCTION: ISLAND2 0x004d167a
void FUN_004d167a(struct sUnk00401b8e* a)
{
	float* pos;

	pos = &a->unk0x0c.x;
	if (!strncmp((char*) a, "SPD0", 4))
		FUN_00429ff0(g_unk0x05d49fa0, pos);
	else if (!strncmp((char*) a, "SPD1", 4))
		FUN_00429ff0(g_unk0x05d49df4, pos);
	else if (!strncmp((char*) a, "SPD2", 4))
		FUN_00429ff0(g_unk0x05d49e6c, pos);
	else if (!strncmp((char*) a, "AMBU", 4))
		FUN_00429ff0(g_unk0x05d49de0, pos);
	else if (!strncmp((char*) a, "PCAR", 4))
		FUN_00429ff0(g_unk0x05d49de4, pos);
}

// FUNCTION: ISLAND2 0x004d1774
void FUN_004d1774(struct sUnk00401b8e* a)
{
	float* pos;

	if (!g_unk0x05d4a3ac) {
		pos = &a->unk0x0c.x;
		if (!strncmp((char*) a, "SPD0", 4))
			FUN_00429ff0(g_unk0x05d49da8, pos);
		else if (!strncmp((char*) a, "SPD1", 4))
			FUN_00429ff0(g_unk0x05d49e08, pos);
		else if (!strncmp((char*) a, "SPD2", 4))
			FUN_00429ff0(g_unk0x05d49e94, pos);
		else if (!strncmp((char*) a, "AMBU", 4))
			FUN_00429ff0(g_unk0x05d49e20, pos);
		else if (!strncmp((char*) a, "PCAR", 4))
			FUN_00429ff0(g_unk0x05d49e0c, pos);
	}
}

// FUNCTION: ISLAND2 0x004d187b
float FUN_004d187b(float a, struct sUnk004d1d19* b)
{
	struct sUnk004d1d19* pThis;
	float ret;
	float size;

	pThis = b;
	size = a * 0.05f;
	ret = (float) (sin(pThis->unk0x18) * size) + a;
	pThis->unk0x18 += PER_FRAME(0.02f);
	if (pThis->unk0x18 >= 360.0f)
		pThis->unk0x18 = 0.0f;
	return ret;
}

// FUNCTION: ISLAND2 0x004d190a
void FUN_004d190a(struct sUnk004d1d19* a)
{
	struct sUnk004d1d19* pThis;
	float value;

	pThis = a;
	if (g_unk0x00975e7c & 0xa3) {
		if (pThis->unk0x1c < g_unk0x008ba190) {
			pThis->unk0x1c += PER_FRAME(g_unk0x008ba198);
			FUN_0042a200(g_unk0x05d49e68, (int) pThis->unk0x1c);
		}
		else {
			value = FUN_004d187b(g_unk0x008ba190, a);
			FUN_0042a200(g_unk0x05d49e68, (int) value);
		}
	}
	else if (pThis->unk0x1c > g_unk0x008ba194) {
		pThis->unk0x1c -= PER_FRAME(g_unk0x008ba198);
		FUN_0042a200(g_unk0x05d49e68, (int) pThis->unk0x1c);
	}
	else {
		value = FUN_004d187b(g_unk0x008ba194, a);
		FUN_0042a200(g_unk0x05d49e68, (int) value);
	}
	FUN_0042a1a0(g_unk0x05d49e68);
}

// FUNCTION: ISLAND2 0x004d1a36
float FUN_004d1a36(struct sUnk00401b8e* a, struct sUnk004d1d19* b, struct Vector3* c, struct Vector3* d)
{
	int kind;
	struct Vector3 pos;
	struct Vector3 dir;
	float yaw;
	struct Vector3 from;
	struct Vector3 here;
	float floor;
	int onBack;
	struct sUnk00401b8e* loop;
	struct Vector3 front;
	struct Vector3 hitNormal;

	kind = 0;
	onBack = 0;
	COPY_POSITION(here, a);
	COPY_ROW(pos, a->unk0x0c, 2);
	pos.x *= 4.0f;
	pos.y *= 4.0f;
	pos.z *= 4.0f;
	front.x = here.x + pos.x;
	front.y = here.y + pos.y;
	front.z = here.z + pos.z;
	dir.x = here.x - pos.x;
	dir.y = here.y - pos.y;
	dir.z = here.z - pos.z;
	front.y += 6.0f;
	dir.y += 6.0f;
	from.x = from.z = 0.0f;
	from.y = -4.0f;
	g_unk0x009d0cf4 = 1;
	*c = front;
	floor = FUN_00881a12(&front, 0.0f);
	if (floor > -10000.0f) {
		from.y = floor - front.y;
		c->y = floor;
		kind = 1;
	}
	else {
		from.y = -8.0f;
		kind = 0;
	}
	loop = FUN_00428a60(a, &front, &from, &hitNormal, c, 67);
	kind |= !!loop;
	*d = dir;
	floor = FUN_00881a12(&dir, 0.0f);
	if (floor > -10000.0f) {
		from.y = floor - dir.y;
		d->y = floor;
		onBack = 1;
	}
	else {
		from.y = -8.0f;
		onBack = 0;
	}
	loop = FUN_00428a60(a, &dir, &from, &hitNormal, d, 67);
	onBack |= !!loop;
	if (kind && onBack) {
		yaw = -(float) atan2(c->y - d->y, 8.0f);
		if (yaw < -PI)
			yaw += 2 * PI;
		else if (yaw > PI)
			yaw -= 2 * PI;
		here.y = (c->y + d->y) * 0.5f;
	}
	else if (kind) {
		yaw = a->unk0x4c;
		here.y = c->y;
	}
	else if (onBack) {
		yaw = a->unk0x4c;
		here.y = d->y;
	}
	else
		yaw = a->unk0x4c;
	return yaw;
}

// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x004d1d19
int FUN_004d1d19(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d1d19* pThis = (struct sUnk004d1d19*) b;
	struct Vector3 old;
	struct sUnk00428ab0 info;
	struct Vector3 ahead;
	int i;
	struct Vector3 side;
	struct Vector3 where;
	struct Vector3 newPos;
	int state;
	int loop;
	struct Vector3 origin;
	struct Vector3 front;
	struct Vector3 hitNormal;

	if (d & 0x20000000) {
		if (a->unk0x60 & 0x2000 && !(d & 0x10000000))
			FUN_0042a1b0(g_unk0x05d49e68);
		else {
			a->unk0x60 &= ~0x2000;
			a->unk0x60 &= ~0x10;
			if (d & 0x10000000) {
				if (g_unk0x00975e80 & 0x40) {
					int chance;

					chance = (int) FUN_004209ae(6.0f);
					if (chance >= 5)
						FUN_0042a1a0(g_unk0x05d49e40);
					else if (chance >= 4)
						FUN_0042a1a0(g_unk0x05d49e48);
					else if (chance >= 3)
						FUN_0042a1a0(g_unk0x05d49e44);
					else if (chance >= 2)
						FUN_0042a1a0(g_unk0x05d49e2c);
					else if (chance >= 1)
						FUN_0042a1a0(g_unk0x05d49e28);
				}
				if (!g_unk0x05d4a3b0) {
					FUN_004d1590(a);
					g_unk0x05d4a3b0 = a;
				}
				FUN_004d190a((struct sUnk004d1d19*) b);
				pThis->unk0x21 = 1;
				pThis->unk0x24 = 0.0f;
			}
			else {
				if (g_unk0x05d4a3b0 == a) {
					g_unk0x05d4a3b0 = 0;
					FUN_0042a1b0(g_unk0x05d49e68);
				}
				if (pThis->unk0x21) {
					if (a->unk0x60 & 1)
						pThis->unk0x24 = 0.0f;
					else {
						pThis->unk0x24 += PER_FRAME(1.0f);
						if (pThis->unk0x24 > 300.0f) {
							COPY_VECTOR(a->unk0x0c, pThis->unk0x28);
							*(struct Vector3*) &a->unk0x4c = pThis->unk0x38;
							FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
							pThis->unk0x21 = 0;
							FUN_004d1590(a);
						}
					}
				}
			}
			return 0;
		}
	}
	FUN_004d167a(a);
	if (!g_unk0x009ccafc) {
		a->unk0x4c = FUN_004d1a36(a, pThis, &origin, &old);
		newPos.x = origin.x + old.x;
		newPos.y = origin.y + old.y;
		newPos.z = origin.z + old.z;
		newPos.x *= 0.5f;
		newPos.y *= 0.5f;
		newPos.z *= 0.5f;
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, newPos.x, newPos.y, newPos.z);
		COPY_POSITION(pThis->unk0x28, a);
		pThis->unk0x38 = *(struct Vector3*) &a->unk0x4c;
		return 0;
	}
	COPY_POSITION(pThis->unk0x28, a);
	pThis->unk0x38 = *(struct Vector3*) &a->unk0x4c;
	COPY_ROW(ahead, a->unk0x0c, 2);
	side.x = ahead.x * 5.28f;
	side.y = ahead.y * 5.28f;
	side.z = ahead.z * 5.28f;
	ahead.x *= 25.28f;
	ahead.y *= 25.28f;
	ahead.z *= 25.28f;
	where.x = pThis->unk0x28.x - side.x;
	where.y = pThis->unk0x28.y - side.y;
	where.z = pThis->unk0x28.z - side.z;
	where.y += 2.0f;
	front.x = where.x + ahead.x;
	front.y = where.y + ahead.y;
	front.z = where.z + ahead.z;
	FUN_0042b930(&where, &front, 0xff0000ff, 0xffff0000);
	info.unk0x10 = 3;
	info.unk0x18 = 4.0f;
	info.unk0x14 = 4.0f;
	info.unk0x0c = &front;
	info.unk0x08 = &hitNormal;
	info.unk0x04 = &ahead;
	info.unk0x00 = &where;
	state = 0;
	for (loop = 0; g_unk0x05d4a318[loop] && !state; loop++) {
		if (g_unk0x05d4a318[loop] != a && g_unk0x05d4a318[loop]->unk0x5c && FUN_0086d603(g_unk0x05d4a318[loop]->unk0x5c) & 0x20000000)
			state = FUN_00428ab0(g_unk0x05d4a318[loop], &info, 0);
	}
	if (!state) {
		g_unk0x00975e44[16].unk0x60 |= 0x40;
		state = FUN_00428ab0(&g_unk0x00975e44[16], &info, 0);
		g_unk0x00975e44[16].unk0x60 &= ~0x40;
	}
	FUN_0042ba00(&where, 0, 2.0f, -1);
	FUN_0042ba00(&front, 0, 2.0f, -1);
	if (state) {
		FUN_004d1774(a);
		FUN_00429ff0(g_unk0x05d49f94, &a->unk0x0c.x);
		g_unk0x05d4a3ac = 1;
		FUN_004d1590(a);
		if (!(a->unk0x60 & 0x8000)) {
			a->unk0x60 |= 0xa010;
			FUN_0042cb70(a, 13);
		}
	}
	else {
		g_unk0x05d4a3ac = 0;
		a->unk0x60 &= ~0x2000;
		if (!(a->unk0x60 & 0x8000))
			a->unk0x60 &= ~0x10;
	}
	pThis->unk0x20 = 0;
	return 2;
}

// FUNCTION: ISLAND2 0x004d23e4
int FUN_004d23e4(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d1d19* pThis = (struct sUnk004d1d19*) b;
	struct Vector3 pos;
	int yaw;
	float place;
	struct Vector3 to;
	int flag;
	struct Vector3 front;

	yaw = 0;
	flag = 0;
	if (pThis->unk0x20)
		return 1;
	place = FUN_004d1a36(a, pThis, &front, &pos);
	if (place < a->unk0x4c) {
		if (a->unk0x4c - place <= DEGREES(2))
			a->unk0x4c = place;
		else
			a->unk0x4c -= DEGREES(2);
	}
	else if (place - a->unk0x4c <= DEGREES(2))
		a->unk0x4c = place;
	else
		a->unk0x4c += DEGREES(2);
	to.x = front.x + pos.x;
	to.y = front.y + pos.y;
	to.z = front.z + pos.z;
	to.x *= 0.5f;
	to.y *= 0.5f;
	to.z *= 0.5f;
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, to.x, to.y, to.z);
	return 1;
}

// FUNCTION: ISLAND2 0x004d2539
int FUN_004d2539(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d1d19* pThis = (struct sUnk004d1d19*) b;
	int busy;
	struct Matrix4* actor;
	float distSq;
	struct Vector3 from;
	int i;
	struct Vector3 move;
	float steer;
	float angle;
	int moved;
	int bone;

	busy = 0;
	moved = 0;
	COPY_POSITION(from, a);
	move.x = from.x - pThis->unk0x28.x;
	move.y = from.y - pThis->unk0x28.y;
	move.z = from.z - pThis->unk0x28.z;
	distSq = sqrt(move.x * move.x + move.y * move.y + move.z * move.z);
	angle = (float) (atan2(distSq * 0.25f, 1.0f) * 2.0f);
	pThis->unk0x34 += angle;
	if (pThis->unk0x34 < -PI)
		pThis->unk0x34 += 2 * PI;
	else if (pThis->unk0x34 > PI)
		pThis->unk0x34 -= 2 * PI;
	steer = a->unk0x50 - pThis->unk0x38.y;
	steer *= 3.0f;
	bone = 2;
	for (i = 0; i < 4; i++) {
		actor = FUN_00425a00(a->unk0x04, bone);
		if (i < 2)
			FUN_004220a1(actor, pThis->unk0x34, steer, 0.0f);
		else
			FUN_004220a1(actor, pThis->unk0x34, 0.0f, 0.0f);
		bone++;
	}
	FUN_0042b080(a, b, c, d);
	bone = 2;
	for (i = 0; i < 4; i++) {
		actor = FUN_00425a00(a->unk0x04, bone);
		FUN_004220a1(actor, 0.0f, 0.0f, 0.0f);
		bone++;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004d2758
int FUN_004d2758(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d1d19* pThis = (struct sUnk004d1d19*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk004d1d19, unk0x18);
}

// FUNCTION: ISLAND2 0x004d277d
int FUN_004d277d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d1d19* pThis = (struct sUnk004d1d19*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk004d1d19, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x004d27b6
struct sUnk0041abfe* FUN_004d27b6(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004d27b6* pData = (struct sUnk004d27b6*) b;
	struct sUnk004d1d19* pThis;
	struct sUnk0044406e* actor;

	actor = a->unk0x5c;
	if (!c) {
		pThis = (struct sUnk004d1d19*) FUN_0041c028(sizeof(struct sUnk004d1d19), 1, FILE_NAME, 852);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba178;
	}
	else
		pThis = (struct sUnk004d1d19*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	actor->unk0x10 = FUN_00447a0f(0, a, pData->unk0x00);
	FUN_00446ec6(actor->unk0x10, 0.1333333f);
	FUN_00446796(actor->unk0x10, 0.5f);
	FUN_00446fe4(actor->unk0x10, 0.1f);
	FUN_0044706a(actor->unk0x10, 1.0f);
	FUN_0044708d(actor->unk0x10, 2.0f);
	FUN_00446ca4(actor->unk0x10, a);
	FUN_004470f6(actor->unk0x10, 3.0f);
	COPY_POSITION(pThis->unk0x28, a);
	pThis->unk0x21 = 0;
	pThis->unk0x20 = 0;
	pThis->unk0x34 = 0.0f;
	FUN_0042b150(a, 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[9], 1);
	FUN_00429780(a);
	g_unk0x05d4a3a8 = 0;
	g_unk0x05d4a3ac = 0;
	pThis->unk0x18 = 0.0f;
	pThis->unk0x1c = g_unk0x008ba194;
	a->unk0x54 = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d298b
int FUN_004d298b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d1d19* pThis = (struct sUnk004d1d19*) b;

	FUN_004d1590(a);
	FUN_0042a1b0(g_unk0x05d49e68);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004d29d6
int FUN_004d29d6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d29d6* pThis = (struct sUnk004d29d6*) b;

	if ((d & pThis->unk0x1c) != pThis->unk0x1e) {
		if (!pThis->unk0x24) {
			FUN_004478a9(1, pThis->unk0x18, &a->unk0x0c.position);
			pThis->unk0x24 = 1;
		}
		return 0;
	}
	pThis->unk0x24 = 0;
	FUN_0041153b(pThis->unk0x00.unk0x00, 0x40020000);
	return 1;
}

// FUNCTION: ISLAND2 0x004d2a5a
int FUN_004d2a5a(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d29d6* pThis = (struct sUnk004d29d6*) b;
	struct Vector3 pos;
	struct sUnk0044406e* info;
	struct Matrix4* part;
	struct Vector3 to;
	struct sUnk0041abfe* anim;

	info = pThis->unk0x14->unk0x5c;
	anim = info->unk0x00;
	part = FUN_00425a00(pThis->unk0x14->unk0x04, 1);
	COPY_VECTOR(pos, *part);
	FUN_00422772(&to, &pThis->unk0x14->unk0x0c, &pos);
	to.y += pThis->unk0x20;
	*(struct Vector3*) &a->unk0x4c = *(struct Vector3*) &pThis->unk0x14->unk0x4c;
	a->unk0x0c = pThis->unk0x14->unk0x0c;
	COPY_VECTOR(a->unk0x0c, to);
	FUN_0041158c(pThis->unk0x00.unk0x00, 0x40020000);
	if ((pThis->unk0x14->unk0x60 & 0xc000) == 32768) {
		if (pThis->unk0x20 < 8.0f)
			pThis->unk0x20 += 1.6f;
	}
	else if (pThis->unk0x20 > 0.0f)
		pThis->unk0x20 -= 2.666664f;
	else
		pThis->unk0x20 = 0.0f;
	return 1;
}

// FUNCTION: ISLAND2 0x004d2bc9
int FUN_004d2bc9(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d29d6* pThis = (struct sUnk004d29d6*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d2c05
int FUN_004d2c05(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d29d6* pThis = (struct sUnk004d29d6*) a;

	*b = &pThis->unk0x20;
	return 8;
}

// FUNCTION: ISLAND2 0x004d2c2a
int FUN_004d2c2a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d29d6* pThis = (struct sUnk004d29d6*) a;

	memcpy(&pThis->unk0x20, b, 8);
	return 1;
}

// FUNCTION: ISLAND2 0x004d2c63
struct sUnk0041abfe* FUN_004d2c63(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004d2c63* pData = (struct sUnk004d2c63*) b;
	struct sUnk004d29d6* pThis;

	if (!c) {
		pThis = (struct sUnk004d29d6*) FUN_0041c028(sizeof(struct sUnk004d29d6), 1, FILE_NAME, 1213);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba1a0;
	}
	else
		pThis = (struct sUnk004d29d6*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = 0;
	pThis->unk0x00.unk0x0e = 0;
	pThis->unk0x1c = e;
	pThis->unk0x1e = f;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x20 = 0.0f;
	pThis->unk0x18 = pData->unk0x04;
	FUN_004232a3(a->unk0x08, 67, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d2d23
int FUN_004d2d23(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d29d6* pThis = (struct sUnk004d29d6*) b;

	FUN_0041c050(b);
	return 1;
}
