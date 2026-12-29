#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/Footy.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "DrawHUD.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008765e0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\Footy.c"

struct sUnk0041af55 g_unk0x008ba2f0 = {FUN_004d349b, FUN_004d3b13, FUN_004d3d0f, FUN_004d3b2d, FUN_004d3bb2, FUN_004d3b8d};
struct sUnk0041af55 g_unk0x008ba308 = {FUN_004d3d3f, FUN_004d3fb4, FUN_004d4144, FUN_004d3fce, FUN_004d402f, FUN_004d400a};
struct sUnk0041af55 g_unk0x008ba320 = {FUN_004d4174, FUN_004d4320, FUN_004d4489, FUN_004d433a, FUN_004d439b, FUN_004d4376};

// FUNCTION: ISLAND2 0x004d2f10
void FUN_004d2f10(struct sUnk004d349b* a)
{
	float random;
	int number;

	a->unk0x24 = a->unk0x28;
	a->unk0x28++;
	if (a->unk0x28 > 2)
		a->unk0x28 = 0;
	a->unk0xa6 = 0;
	if (a->unk0x28 == 1) {
		random = FUN_004209ae(10.0f);
		number = random;
		if (number > 10 - a->unk0xa5) {
			a->unk0xa6 = 1;
			a->unk0xa5 = 0;
		}
		else
			a->unk0xa5++;
	}
}

// FUNCTION: ISLAND2 0x004d2fcd
int FUN_004d2fcd(struct sUnk004d349b* a)
{
	int next = a->unk0x28 + 1;

	if (next > 2)
		next = 0;
	return next;
}

// FUNCTION: ISLAND2 0x004d2ff8
void FUN_004d2ff8(struct sUnk004d349b* a, struct Vector3* b)
{
	if (a->unk0xa6)
		FUN_004478a9(1, 188, b);
	else {
		COPY_POSITION(*b, a->unk0x14[a->unk0x28]);
	}
}

// Evidence: the two values in parentheses are loaded before the other operand (docs/matching.md).
// FUNCTION: ISLAND2 0x004d3069
void FUN_004d3069(struct sUnk00401b8e* a, struct sUnk004d349b* b, struct Vector3* c)
{
	struct Vector3 ahead;
	struct Vector3 vec;
	float len;
	float heading;
	float time;
	int status;

	FUN_004d2ff8(b, &b->unk0x40);
	COPY_ROW(ahead, b->unk0x14[b->unk0x28]->unk0x0c, 2);
	ahead.x *= 0.8f;
	ahead.y *= 0.8f;
	ahead.z *= 0.8f;
	b->unk0x40.x += ahead.x;
	b->unk0x40.y += ahead.y;
	b->unk0x40.z += ahead.z;
	vec.x = c->x - b->unk0x40.x;
	vec.y = c->y - b->unk0x40.y;
	vec.z = c->z - b->unk0x40.z;
	len = sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
	heading = atan2(vec.x, vec.z);
	a->unk0x50 = heading;
	FUN_00421f40(&b->unk0x60, 0.0f, a->unk0x50, a->unk0x54);
	FUN_00421f40(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	b->unk0x30 = 14.0f;
	b->unk0x2c = 0.0f;
	b->unk0x5c = 0.8f;
	time = len / (b->unk0x5c);
	if (b->unk0xa6)
		b->unk0x58 = 2 * PI;
	else
		b->unk0x58 = 1.25f * PI;
	b->unk0x58 /= time;
	status = FUN_00411495(b->unk0x20);
	time = status;
	b->unk0xa0 = (b->unk0x5c) * time;
	FUN_0086d549(b->unk0x14[b->unk0x28]->unk0x5c, 6, 2);
	if (!(FUN_0086d603(b->unk0x14[b->unk0x24]->unk0x5c) & 8))
		FUN_0086d549(b->unk0x14[b->unk0x24]->unk0x5c, 2, 0);
	b->unk0x34.z = 1e38f;
	b->unk0x34.x = 1e38f;
}

// FUNCTION: ISLAND2 0x004d32dd
void FUN_004d32dd(struct sUnk00401b8e* a, struct sUnk004d349b* b)
{
	struct Vector3 dir;
	struct Vector3 from;
	struct Vector3 vec;
	int to;
	float left;

	if (b->unk0xa6) {
		b->unk0x4c.z = 0.0f;
		b->unk0x4c.y = 0.0f;
		b->unk0x4c.x = 0.0f;
	}
	else {
		FUN_004d2ff8(b, &from);
		to = FUN_004d2fcd(b);
		COPY_ROW(dir, b->unk0x14[to]->unk0x0c, 2);
		dir.x *= 0.72f;
		dir.y *= 0.72f;
		dir.z *= 0.72f;
		from.x -= dir.x;
		from.y -= dir.y;
		from.z -= dir.z;
		COPY_ROW(dir, b->unk0x14[to]->unk0x0c, 0);
		dir.x *= 0.72f;
		dir.y *= 0.72f;
		dir.z *= 0.72f;
		from.x -= dir.x;
		from.y -= dir.y;
		from.z -= dir.z;
		vec.x = from.x - b->unk0x40.x;
		vec.y = from.y - b->unk0x40.y;
		vec.z = from.z - b->unk0x40.z;
		vec.y = 0.0f;
		left = PI - b->unk0x2c;
		left = b->unk0x58 / left;
		b->unk0x4c.x = vec.x * left;
		b->unk0x4c.y = vec.y * left;
		b->unk0x4c.z = vec.z * left;
	}
}

// FUNCTION: ISLAND2 0x004d349b
int FUN_004d349b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d349b* pThis = (struct sUnk004d349b*) b;
	struct Vector3 here;
	struct Vector3 delta;
	struct Vector3 start;
	struct Vector3 vMove;
	struct Vector3 light;
	int hit = 0;
	int value;
	int index;
	float time;

	COPY_POSITION(here, a);
	if (pThis->unk0xa4 & 1) {
		struct sUnk0087d84e* pInfo = (struct sUnk0087d84e*) FUN_0086d629(pThis->unk0x14[pThis->unk0x28]->unk0x5c);

		if (!pInfo->unk0x36) {
			value = FUN_0086d603(pThis->unk0x14[pThis->unk0x28]->unk0x5c);
			if (!(value & 0x100)) {
				FUN_004d3069(a, pThis, &here);
				COPY_VECTOR(a->unk0x0c, here);
				pThis->unk0xa4 = 2;
			}
		}
	}
	else if (pThis->unk0xa4 & 2) {
		index = FUN_0042332b(pThis->unk0x14[pThis->unk0x24]->unk0x08);
		if (index == 29) {
			time = FUN_0042333f(pThis->unk0x14[pThis->unk0x24]->unk0x08);
			if (time > 5.0f) {
				pThis->unk0xa4 = 8;
				FUN_00429ff0(g_unk0x05d49e3c, &a->unk0x0c.x);
			}
		}
	}
	else {
		if (pThis->unk0xa4 & 4) {
			pThis->unk0x2c += PER_FRAME(pThis->unk0x58);
			if (pThis->unk0x2c > PI) {
				FUN_004d2f10(pThis);
				pThis->unk0xa4 = 1;
				FUN_00429ff0(g_unk0x05d49e34, &a->unk0x0c.x);
			}
			here.x += pThis->unk0x4c.x;
			here.y += pThis->unk0x4c.y;
			here.z += pThis->unk0x4c.z;
		}
		else {
			delta.x = here.x - pThis->unk0x40.x;
			delta.y = here.y - pThis->unk0x40.y;
			delta.z = here.z - pThis->unk0x40.z;
			if ((float) fabs(delta.x) > (float) fabs(pThis->unk0x34.x) || (float) fabs(delta.z) > (float) fabs(pThis->unk0x34.z))
				hit = 1;
			else if ((float) fabs(delta.x) <= pThis->unk0x5c && (float) fabs(delta.z) <= pThis->unk0x5c)
				hit = 1;
			else if ((float) fabs(delta.x) <= pThis->unk0xa0 && (float) fabs(delta.z) <= pThis->unk0xa0 && !pThis->unk0xa6)
				FUN_0086d549(pThis->unk0x14[pThis->unk0x28]->unk0x5c, 4, 0);
			pThis->unk0x34 = delta;
			if (hit) {
				here.x = pThis->unk0x40.x;
				here.z = pThis->unk0x40.z;
				pThis->unk0xa4 = 4;
				if (pThis->unk0xa6)
					FUN_0086d549(pThis->unk0x14[pThis->unk0x28]->unk0x5c, 8, 0);
				FUN_004d32dd(a, pThis);
			}
			else {
				pThis->unk0x2c += PER_FRAME(pThis->unk0x58);
				if (pThis->unk0x2c > PI) {
					if (!pThis->unk0xa6) {
						pThis->unk0x30 = 4.0f;
						pThis->unk0x58 *= 2.0f;
						FUN_00429ff0(g_unk0x05d49e34, &a->unk0x0c.x);
					}
					else if (pThis->unk0xa6 < 6) {
						pThis->unk0xa6++;
						pThis->unk0x30 *= 0.286f;
						pThis->unk0x58 *= 2.0f;
						pThis->unk0x5c *= 0.75f;
						FUN_00429ff0(g_unk0x05d49e34, &a->unk0x0c.x);
					}
					else {
						pThis->unk0x30 = 0.0f;
						if (pThis->unk0x5c > 0.8f)
							pThis->unk0x5c *= 0.9f;
					}
					pThis->unk0x2c -= PI;
				}
				COPY_ROW(vMove, pThis->unk0x60, 2);
				vMove.x = PER_FRAME(pThis->unk0x5c) * vMove.x;
				vMove.y = PER_FRAME(pThis->unk0x5c) * vMove.y;
				vMove.z = PER_FRAME(pThis->unk0x5c) * vMove.z;
				here.x -= vMove.x;
				here.y -= vMove.y;
				here.z -= vMove.z;
			}
		}
		a->unk0x4c -= 0.2f;
		if (a->unk0x4c < -2 * PI)
			a->unk0x4c += 2 * PI;
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		start = here;
		start.y += 8.0f;
		light.x = light.z = 0.0f;
		light.y = -40.0f;
		delta.x = delta.z = 0.0f;
		delta.y = (float) (fabs(sin(pThis->unk0x2c)) * pThis->unk0x30);
		FUN_00876719(c, &start, &light, &delta, 0x2043, 0.08f, 0.4f, 22);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004d3b13
int FUN_004d3b13(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d349b* pThis = (struct sUnk004d349b*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004d3b2d
int FUN_004d3b2d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d349b* pThis = (struct sUnk004d349b*) b;

	a->unk0x0c.y += 0.4f;
	FUN_0042b080(a, b, c, d);
	a->unk0x0c.y -= 0.4f;
	return 1;
}

// FUNCTION: ISLAND2 0x004d3b8d
int FUN_004d3b8d(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d349b* pThis = (struct sUnk004d349b*) a;

	*b = &pThis->unk0x24;
	return SAVED_SIZE(struct sUnk004d349b, unk0x24);
}

// FUNCTION: ISLAND2 0x004d3bb2
int FUN_004d3bb2(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d349b* pThis = (struct sUnk004d349b*) a;

	memcpy(&pThis->unk0x24, b, SAVED_SIZE(struct sUnk004d349b, unk0x24));
	return 1;
}

// FUNCTION: ISLAND2 0x004d3bee
struct sUnk0041abfe* FUN_004d3bee(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004d3bee* pData = (struct sUnk004d3bee*) b;
	struct sUnk004d349b* pThis;

	if (!c) {
		pThis = (struct sUnk004d349b*) FUN_0041c028(sizeof(struct sUnk004d349b), 1, FILE_NAME, 466);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba2f0;
	}
	else
		pThis = (struct sUnk004d349b*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14[0] = pData->unk0x00;
	pThis->unk0x14[1] = pData->unk0x04;
	pThis->unk0x14[2] = pData->unk0x08;
	pThis->unk0x20 = pData->unk0x0c;
	pThis->unk0xa4 = 1;
	pThis->unk0x28 = 0;
	pThis->unk0x24 = 0;
	a->unk0x0c = pThis->unk0x14[0]->unk0x0c;
	FUN_004d2f10(pThis);
	pThis->unk0xa6 = 0;
	pThis->unk0xa5 = 0;
	a->unk0x60 |= 0x10;
	FUN_004114b7(115, 2);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d3d0f
int FUN_004d3d0f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d349b* pThis = (struct sUnk004d349b*) b;

	FUN_0041c050(b);
	return 1;
}

// Evidence: the extra jmp of an empty branch, for the time between 90 and 180.
// FUNCTION: ISLAND2 0x004d3d3f
int FUN_004d3d3f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d3d3f* pThis = (struct sUnk004d3d3f*) b;

	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc) {
		pThis->unk0x1c = 0.5f;
		pThis->unk0x18 = 0.0f;
	}
	pThis->unk0x18 += PER_FRAME(1.0f);
	if (pThis->unk0x18 < 90.0f) {
		pThis->unk0x1c += PER_FRAME(0.0111111f);
		FUN_00422342(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z, pThis->unk0x1c, pThis->unk0x1c, pThis->unk0x1c);
		FUN_00429ff0(g_unk0x05d49e54, &a->unk0x0c.x);
	}
	else if (pThis->unk0x18 < 180.0f) {
	}
	else if (pThis->unk0x18 >= 360.0f) {
		pThis->unk0x1c = 0.5f;
		pThis->unk0x18 = 0.0f;
		FUN_00422342(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z, pThis->unk0x1c, pThis->unk0x1c, pThis->unk0x1c);
		if (pThis->unk0x00.unk0x0c == pThis->unk0x00.unk0x0e)
			FUN_0041158c(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
		else
			FUN_0041153b(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
	}
	else {
		pThis->unk0x1c -= PER_FRAME(0.011111f);
		if (pThis->unk0x1c < 0.5f) {
			pThis->unk0x1c = 0.5f;
			pThis->unk0x18 = 360.0f;
		}
		FUN_00429ff0(g_unk0x05d49e14, &a->unk0x0c.x);
		FUN_00422342(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z, pThis->unk0x1c, pThis->unk0x1c, pThis->unk0x1c);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004d3fb4
int FUN_004d3fb4(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d3d3f* pThis = (struct sUnk004d3d3f*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004d3fce
int FUN_004d3fce(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d3d3f* pThis = (struct sUnk004d3d3f*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d400a
int FUN_004d400a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d3d3f* pThis = (struct sUnk004d3d3f*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk004d3d3f, unk0x18);
}

// FUNCTION: ISLAND2 0x004d402f
int FUN_004d402f(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d3d3f* pThis = (struct sUnk004d3d3f*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk004d3d3f, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x004d4068
struct sUnk0041abfe* FUN_004d4068(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk004d3d3f* pThis;

	if (!c) {
		pThis = (struct sUnk004d3d3f*) FUN_0041c028(sizeof(struct sUnk004d3d3f), 1, FILE_NAME, 789);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba308;
	}
	else
		pThis = (struct sUnk004d3d3f*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0.0f;
	pThis->unk0x1c = 0.5f;
	FUN_00422342(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z, pThis->unk0x1c, pThis->unk0x1c, pThis->unk0x1c);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d4144
int FUN_004d4144(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d3d3f* pThis = (struct sUnk004d3d3f*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004d4174
int FUN_004d4174(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d4174* pThis = (struct sUnk004d4174*) b;

	switch (pThis->unk0x1c) {
	case 0:
		pThis->unk0x20 += PER_FRAME(0.08f);
		if (pThis->unk0x20 > pThis->unk0x18) {
			pThis->unk0x1c = 1;
			pThis->unk0x24 = 0.0f;
		}
		break;
	case 1:
		pThis->unk0x24 += PER_FRAME(1.0f);
		if (pThis->unk0x24 >= 90.0f)
			pThis->unk0x1c = 2;
		break;
	case 2:
		pThis->unk0x20 -= PER_FRAME(0.08f);
		if (pThis->unk0x20 < 0.0f) {
			pThis->unk0x20 = 0.0f;
			pThis->unk0x1c = 3;
			pThis->unk0x24 = 0.0f;
		}
		break;
	case 3:
		pThis->unk0x24 += PER_FRAME(1.0f);
		if (pThis->unk0x24 >= 90.0f)
			pThis->unk0x1c = 0;
	}
	if (pThis->unk0x1c == 0 || pThis->unk0x1c == 2)
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, pThis->unk0x14 + pThis->unk0x20, a->unk0x0c.z);
	return 1;
}

// FUNCTION: ISLAND2 0x004d4320
int FUN_004d4320(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d4174* pThis = (struct sUnk004d4174*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004d433a
int FUN_004d433a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d4174* pThis = (struct sUnk004d4174*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d4376
int FUN_004d4376(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d4174* pThis = (struct sUnk004d4174*) a;

	*b = &pThis->unk0x1c;
	return SAVED_SIZE(struct sUnk004d4174, unk0x1c);
}

// FUNCTION: ISLAND2 0x004d439b
int FUN_004d439b(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d4174* pThis = (struct sUnk004d4174*) a;

	memcpy(&pThis->unk0x1c, b, SAVED_SIZE(struct sUnk004d4174, unk0x1c));
	return 1;
}

// FUNCTION: ISLAND2 0x004d43d4
struct sUnk0041abfe* FUN_004d43d4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	float* pData = (float*) b;
	struct sUnk004d4174* pThis;

	if (!c) {
		pThis = (struct sUnk004d4174*) FUN_0041c028(sizeof(struct sUnk004d4174), 1, FILE_NAME, 1076);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba320;
	}
	else
		pThis = (struct sUnk004d4174*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = ACTOR_HEIGHT(a);
	pThis->unk0x20 = 0.0f;
	pThis->unk0x1c = 0;
	pThis->unk0x18 = *pData * 8.0f;
	pThis->unk0x24 = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d4489
int FUN_004d4489(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d4174* pThis = (struct sUnk004d4174*) b;

	FUN_0041c050(b);
	return 1;
}
