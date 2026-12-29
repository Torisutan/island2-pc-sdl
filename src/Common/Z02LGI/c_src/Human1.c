#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z02LGI/c_hdrs/Human1.h"
#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "DrawHUD.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk008765e0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\Human1.c"

int g_unk0x008a95e8[2][6] = {{26, 31, 96, 99, 307, 345}, {44, 46, 47, 113, 119, 282}};

struct sUnk0041af55 g_unk0x008a9618 = {FUN_0045889f, FUN_0045917c, FUN_00459503, FUN_004591ab, FUN_00459231, FUN_004591c5};

int g_unk0x008a9630 = -1;
int g_unk0x008a9634 = -1;
int g_unk0x008a9638 = -1;

struct sUnk0041af55 g_unk0x008a9640 = {FUN_00459555, FUN_004596ce, FUN_00459c28, FUN_0045991f, FUN_00459980, FUN_0045995b};

struct sUnk00401b8e* g_unk0x05d4a318[6];

// FUNCTION: ISLAND2 0x00458320
int FUN_00458320(struct sUnk00401b8e* a)
{
	struct Vector3 here;
	struct Vector3 ahead;
	struct Vector3 vNormal;
	struct Vector3 vHit;
	struct sUnk00428ab0 ray;
	int flag;
	int loop;

	COPY_POSITION(here, a);
	COPY_ROW(ahead, a->unk0x0c, 2);
	ahead.x *= 4.0f;
	ahead.y *= 4.0f;
	ahead.z *= 4.0f;
	here.y += 2.0f;
	ray.unk0x10 = 3;
	ray.unk0x18 = 1.0f;
	ray.unk0x14 = 1.0f;
	ray.unk0x0c = &vHit;
	ray.unk0x08 = &vNormal;
	ray.unk0x04 = &ahead;
	ray.unk0x00 = &here;
	flag = 0;
	for (loop = 0; g_unk0x05d4a318[loop] && !flag; loop++) {
		if (g_unk0x05d4a318[loop] != a && g_unk0x05d4a318[loop]->unk0x5c) {
			if (FUN_0086d603(g_unk0x05d4a318[loop]->unk0x5c) & 0x20000000)
				flag = FUN_00428ab0(g_unk0x05d4a318[loop], &ray, 0);
			if (flag)
				return 1;
		}
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00458472
void FUN_00458472(struct sUnk00401b8e* a, struct sUnk0045889f* b, struct sUnk0044406e* c, int d)
{
	int time;

	if (b->unk0x18 <= 0)
		return;
	if (b->unk0x14[b->unk0x2b].unk0x04 == 8) {
		if (a->unk0x08)
			FUN_004232a3(a->unk0x08, b->unk0x14[b->unk0x2b].unk0x06, 0.0f);
		time = b->unk0x14[b->unk0x2b].unk0x02;
		b->unk0x34 = time;
	}
	else
		FUN_004b82e0(a, b->unk0x14[b->unk0x2b].unk0x04, b->unk0x00.unk0x00, b->unk0x14[b->unk0x2b].unk0x02);
}

// FUNCTION: ISLAND2 0x00458539
int FUN_00458539(int a, int b, int c)
{
	int goal;
	int value;
	int dest;
	int list;
	int x;
	int i;
	int kind;

	if (a == -5 || c) {
		if (a == -3)
			kind = 1;
		else
			kind = 0;
		goal = FUN_00446ae7(b);
		dest = FUN_00446b08(b);
		list = FUN_004466af(b);
		for (i = 0; i < 2; i++) {
			for (x = 0; x < 6; x++) {
				value = FUN_00447890(list, dest, g_unk0x008a95e8[kind][x]);
				if (value == goal && value != dest) {
					g_unk0x008a9630 = 1;
					g_unk0x008a9634 = kind;
					g_unk0x008a9638 = x;
					return g_unk0x008a95e8[kind][x];
				}
			}
			kind = !kind;
		}
	}
	if (a == -1) {
		g_unk0x008a9630 = 2;
		return FUN_004209ae(FUN_004466cf(b));
	}
	x = FUN_004209ae(6.0f);
	if (a == -2) {
		g_unk0x008a9630 = 3;
		return g_unk0x008a95e8[0][x];
	}
	if (a == -3) {
		g_unk0x008a9630 = 4;
		return g_unk0x008a95e8[1][x];
	}
	if (a == -4 || a == -5) {
		if (FUN_004209ae(10.0f) >= 5.0f) {
			g_unk0x008a9630 = 5;
			return g_unk0x008a95e8[1][x];
		}
		g_unk0x008a9630 = 6;
		return g_unk0x008a95e8[0][x];
	}
	g_unk0x008a9630 = 7;
	return FUN_004209ae(FUN_004466cf(b));
}

// FUNCTION: ISLAND2 0x00458772
int FUN_00458772(struct sUnk00401b8e* a, struct sUnk0044406e* b, struct sUnk0045889f* c)
{
	int moved = 0;

	if (c->unk0x2a >= c->unk0x18)
		c->unk0x2a = 0;
	if (c->unk0x14[c->unk0x2a].unk0x05 == 4)
		a->unk0x60 &= ~2;
	else if (c->unk0x14[c->unk0x2a].unk0x05 != 0) {
		if (c->unk0x14[c->unk0x2a].unk0x05 == 1 || c->unk0x14[c->unk0x2a].unk0x05 == 2 && !(a->unk0x60 & 1)) {
			a->unk0x54 = 0.0f;
			a->unk0x4c = 0.0f;
			FUN_004460cf(b->unk0x10, c->unk0x14[c->unk0x2a].unk0x00, a);
			c->unk0x2b = c->unk0x2a;
			c->unk0x28 = c->unk0x14[c->unk0x2a].unk0x00;
			moved = 1;
		}
	}
	return moved;
}

// Unproven: the two empty ifs. The jumps show branches for a missing waypoint and for a single one; what they did was compiled out.
// FUNCTION: ISLAND2 0x0045889f
int FUN_0045889f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0045889f* pThis = (struct sUnk0045889f*) b;
	int finished;
	int result;
	int meetAnim = 0;
	float speed = UNSET_FLOAT;
	float time;
	int dest;
	float angle;
	int current;
	int state;
	int other;
	float range;
	struct Vector3 vPos;
	int start;
	struct Vector3 dir;

	if (pThis->unk0x34 > 0.0f) {
		pThis->unk0x34 -= PER_FRAME(1.0f);
		if (a->unk0x08) {
			FUN_0042336a(a->unk0x08, 1.0f);
			if (pThis->unk0x34 <= 0.0f)
				pThis->unk0x31 = 2;
		}
		return 1;
	}
	{
		int outside = 0;

		if ((float) fabs(a->unk0x0c.x) > 600.0f)
			outside = 1;
		if ((float) fabs(a->unk0x0c.y) > 300.0f)
			outside = 1;
		if ((float) fabs(a->unk0x0c.z) > 600.0f)
			outside = 1;
		if (outside)
			FUN_004460cf(c->unk0x10, 164, a);
	}
	state = FUN_00446852(c->unk0x10);
	if (state != 2)
		start = 1;
	else
		start = 0;
	dest = FUN_00446ac6(c->unk0x10);
	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc && pThis->unk0x19)
		pThis->unk0x2a = 0;
	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc || pThis->unk0x18 > 0 && dest != pThis->unk0x14[pThis->unk0x2a].unk0x00 || start) {
		if (pThis->unk0x18 > 0) {
			FUN_00458772(a, c, pThis);
			dest = pThis->unk0x14[pThis->unk0x2a].unk0x00;
		}
		else if (pThis->unk0x18 == -5)
			dest = FUN_00458539(pThis->unk0x18, c->unk0x10, 0);
		FUN_004468e4(c->unk0x10, dest, 0);
		FUN_00446ec6(c->unk0x10, pThis->unk0x20);
		FUN_00446c02(c->unk0x10);
	}
	angle = a->unk0x50;
	COPY_POSITION(vPos, a);
	if (!a->unk0x08)
		result = 0;
	else
		result = FUN_0087ba30(a, &range, 2.4f, DEGREES(80));
	if (result != 2 && FUN_00458320(a))
		result = 2;
	if (result != 2) {
		if (pThis->unk0x33) {
			FUN_00446c02(c->unk0x10);
			pThis->unk0x33 = 0;
		}
		current = FUN_00447390(c->unk0x10, &vPos, &angle, &speed);
		if (FUN_00446ba4(c->unk0x10))
			pThis->unk0x30 = 1;
		else if (FUN_00446b7f(c->unk0x10)) {
			if (pThis->unk0x18 < 0) {
				dest = FUN_00458539(pThis->unk0x18, c->unk0x10, 1);
				FUN_004468e4(c->unk0x10, dest, 0);
			}
			if (a->unk0x08 && pThis->unk0x1c > 0) {
				meetAnim = pThis->unk0x1c;
				pThis->unk0x34 = 30.0f;
			}
		}
	}
	else {
		current = FUN_00446b08(c->unk0x10);
		FUN_00446b29(c->unk0x10);
		pThis->unk0x33 = 1;
		if (a->unk0x08 && pThis->unk0x1c > 0)
			meetAnim = pThis->unk0x1c;
		pThis->unk0x34 = 30.0f;
	}
	if (pThis->unk0x30) {
		struct Vector3 offset;

		offset.x = 0.0f;
		offset.y = 0.0f;
		offset.z = 0.0f;
		dir.x = dir.z = 0.0f;
		dir.y = -16.0f;
		if (pThis->unk0x2c < DEGREES(90)) {
			if (FUN_0042332b(a->unk0x08) != 278)
				FUN_004232a3(a->unk0x08, 278, 0.0f);
			pThis->unk0x2c += PER_FRAME(DEGREES(10));
			if (pThis->unk0x2c >= DEGREES(90)) {
				pThis->unk0x2c = DEGREES(90);
				pThis->unk0x30 = 0;
			}
		}
		else
			pThis->unk0x30 = 0;
		offset.y = (float) (sin(pThis->unk0x2c) * 6.0f);
		FUN_008765f4(c, &offset, &dir, 0x41, 0x110);
	}
	else if (pThis->unk0x2c > 0.0f) {
		struct Vector3 offset;

		offset.x = 0.0f;
		offset.y = 0.0f;
		offset.z = 0.0f;
		pThis->unk0x2c -= PER_FRAME(DEGREES(10));
		if (pThis->unk0x2c < 0.0f) {
			pThis->unk0x2c = 0.0f;
			FUN_004232a3(a->unk0x08, pThis->unk0x1a, 0.0f);
		}
		offset.y = (float) (sin(pThis->unk0x2c) * 6.0f);
		FUN_008765f4(c, &offset, &dir, 0x41, 0x110);
	}
	if (current == -1 && pThis->unk0x18 == 1) {
		pThis->unk0x2b = pThis->unk0x2a;
		FUN_00458472(a, pThis, c, d);
		return 0;
	}
	FUN_008765e0(c);
	if (meetAnim)
		FUN_004232a3(a->unk0x08, pThis->unk0x1c, 0.0f);
	if (pThis->unk0x28 != current && pThis->unk0x28 >= 0) {
		if (pThis->unk0x2b < 0) {
		}
		else
			FUN_00458472(a, pThis, c, d);
		pThis->unk0x28 = -1;
		pThis->unk0x2b = -1;
	}
	if (current == dest || current == -1) {
		if (pThis->unk0x18 <= 0) {
			other = FUN_00458539(pThis->unk0x18, c->unk0x10, 0);
			FUN_004468e4(c->unk0x10, other, 1);
		}
		else if (pThis->unk0x18 == 1) {
		}
		else {
			pThis->unk0x2b = pThis->unk0x2a;
			pThis->unk0x28 = dest;
			pThis->unk0x2a++;
			if (FUN_00458772(a, c, pThis)) {
				COPY_POSITION(vPos, a);
			}
			FUN_004468e4(c->unk0x10, pThis->unk0x14[pThis->unk0x2a].unk0x00, 1);
		}
	}
	a->unk0x50 = angle;
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, vPos.x, vPos.y, vPos.z);
	if (b->unk0x08 != g_unk0x009ccafc) {
		if (pThis->unk0x1a >= 0 && a->unk0x08 && FUN_0042332b(a->unk0x08) != pThis->unk0x1a)
			pThis->unk0x31 = 2;
	}
	else {
		if (pThis->unk0x31 == 1) {
			FUN_004232a3(a->unk0x08, pThis->unk0x1a, 0.0f);
			pThis->unk0x31 = 0;
		}
		else if (pThis->unk0x1a >= 0 && a->unk0x08 && speed > 0.0001f && pThis->unk0x34 <= 0.0f) {
			finished = FUN_0042336a(a->unk0x08, 1.0f);
			if (finished) {
				if (pThis->unk0x2c > 0.0f)
					FUN_004232a3(a->unk0x08, 278, 0.0f);
				else {
					time = FUN_0042333f(a->unk0x08);
					FUN_004232a3(a->unk0x08, pThis->unk0x1a, time);
				}
			}
		}
		if (pThis->unk0x31)
			pThis->unk0x31--;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0045917c
int FUN_0045917c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0045889f* pThis = (struct sUnk0045889f*) b;

	if (!(a->unk0x60 & 1))
		return 1;
	return 1;
}

// FUNCTION: ISLAND2 0x004591ab
int FUN_004591ab(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0045889f* pThis = (struct sUnk0045889f*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004591c5
int FUN_004591c5(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0045889f* pThis = (struct sUnk0045889f*) a;
	void* pBuffer = *b;
	int total;

	if (!*b)
		return -1;
	total = 0;
	memcpy(pBuffer, &pThis->unk0x28, SAVED_SIZE(struct sUnk0045889f, unk0x28));
	total += SAVED_SIZE(struct sUnk0045889f, unk0x28);
	return total;
}

// FUNCTION: ISLAND2 0x00459231
int FUN_00459231(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0045889f* pThis = (struct sUnk0045889f*) a;
	void* pBuffer = b;
	int total = 0;

	memcpy(&pThis->unk0x28, pBuffer, SAVED_SIZE(struct sUnk0045889f, unk0x28));
	total += SAVED_SIZE(struct sUnk0045889f, unk0x28);
	return 1;
}

// Unproven: the empty if. The registers show a test in its place, but not of what.
// FUNCTION: ISLAND2 0x00459290
struct sUnk0041abfe* FUN_00459290(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00459290* pData = (struct sUnk00459290*) b;
	struct sUnk0045889f* pThis;
	struct sUnk0044406e* pInfo = a->unk0x5c;
	int index;

	if (!c) {
		pThis = (struct sUnk0045889f*) FUN_0041c028(sizeof(struct sUnk0045889f), 1, FILE_NAME, 633);
		pThis->unk0x00.unk0x04 = &g_unk0x008a9618;
	}
	else
		pThis = (struct sUnk0045889f*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x2c = 0.0f;
	pThis->unk0x30 = 0;
	pThis->unk0x31 = 0;
	pThis->unk0x33 = 0;
	if (!c) {
		if (pData->unk0x50 > 0)
			pThis->unk0x14 = (struct sUnk00459290Point*) FUN_0041c028(pData->unk0x50 * sizeof(struct sUnk00459290Point), 1, FILE_NAME, 656);
		else
			pThis->unk0x14 = 0;
	}
	if (pData->unk0x54)
		pThis->unk0x1c = pData->unk0x54;
	else
		pThis->unk0x1c = 120;
	pThis->unk0x18 = pData->unk0x50;
	if (pThis->unk0x18 > 0)
		pThis->unk0x19 = pData->unk0x51;
	else
		pThis->unk0x19 = 0;
	for (index = 0; index < pData->unk0x50; index++) {
		pThis->unk0x14[index].unk0x00 = pData->unk0x00[index];
		pThis->unk0x14[index].unk0x02 = pData->unk0x14[index];
		pThis->unk0x14[index].unk0x04 = pData->unk0x3c[index];
		pThis->unk0x14[index].unk0x05 = pData->unk0x46[index];
		if (pData->unk0x28[index])
			pThis->unk0x14[index].unk0x06 = pData->unk0x28[index];
		else
			pThis->unk0x14[index].unk0x06 = 120;
	}
	pThis->unk0x2a = 0;
	pThis->unk0x28 = -1;
	pThis->unk0x2b = -1;
	if (a->unk0x08)
		pThis->unk0x1a = pData->unk0x52;
	else
		pThis->unk0x1a = -1;
	if (!pInfo->unk0x10) {
	}
	pThis->unk0x20 = FUN_00446fc4(pInfo->unk0x10);
	if (pData->unk0x58 > 0.0f)
		pThis->unk0x20 = SCALED(pThis->unk0x20, pData->unk0x58);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00459503
int FUN_00459503(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0045889f* pThis = (struct sUnk0045889f*) b;

	if (pThis->unk0x14)
		FUN_0041c050(pThis->unk0x14);
	g_unk0x05d4a318[0] = 0;
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00459555
int FUN_00459555(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00459555* pThis = (struct sUnk00459555*) b;
	int path = FUN_0086d63c(a->unk0x5c);
	float time;
	float length;
	float remain;
	int status;
	int next;

	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc)
		pThis->unk0x2c = 0;
	if (pThis->unk0x2c == 0) {
		if (pThis->unk0x20 >= 0) {
			status = FUN_00446852(c->unk0x10);
			if (!status)
				return 0;
			if (status != 3 && status != 2)
				return 0;
			next = FUN_00446b08(path);
			if (next != pThis->unk0x20) {
				pThis->unk0x2e = 0;
				return 0;
			}
			if (pThis->unk0x2e)
				return 0;
			remain = FUN_004476b1(path);
			length = FUN_00446fc4(path);
			length = SCALED(pThis->unk0x1c, length);
			length += 1.0f;
			length *= length;
			if (remain > length)
				return 0;
		}
		else if (pThis->unk0x20 < -1) {
			time = FUN_0042333f(a->unk0x08);
			if (-(float) pThis->unk0x20 > time)
				return 0;
		}
	}
	if (pThis->unk0x28)
		return 1;
	return 2;
}

// FUNCTION: ISLAND2 0x004596ce
int FUN_004596ce(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00459555* pThis = (struct sUnk00459555*) b;
	int flag = 0;
	float fFrame;
	int done;
	struct sUnk0087d84e* pInfo;

	if (pThis->unk0x24 > 0) {
		switch (pThis->unk0x2c) {
		case 0:
			pThis->unk0x2c = 1;
			FUN_004232a3(a->unk0x08, pThis->unk0x24, 0.0f);
			break;
		case 1:
			fFrame = FUN_0042333f(a->unk0x08);
			if (fFrame >= 10.0f) {
				pThis->unk0x2c = 2;
				flag = 1;
			}
			break;
		case 2:
			pInfo = (struct sUnk0087d84e*) FUN_0086d629(a->unk0x5c);
			if (pInfo->unk0x36) {
				fFrame = FUN_0042333f(a->unk0x08);
				if (fFrame > 26.0f)
					FUN_0042324d(a->unk0x08, 25.0f);
			}
			else {
				pThis->unk0x2c = 3;
				FUN_0042324d(a->unk0x08, 26.0f);
			}
			break;
		case 3:
			if (!pThis->unk0x28) {
				fFrame = FUN_0042333f(a->unk0x08);
				if (fFrame < 27.0f) {
					pThis->unk0x2e = 1;
					pThis->unk0x2c = 0;
				}
			}
		}
		if (pThis->unk0x28) {
			done = FUN_00423474(a->unk0x08, 1.0f, 0);
			if (done) {
				pThis->unk0x2e = 1;
				pThis->unk0x2c = 0;
				if (pThis->unk0x00.unk0x0c == pThis->unk0x00.unk0x0e)
					FUN_0041158c(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
				else
					FUN_0041153b(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
			}
		}
	}
	else if (pThis->unk0x2c != 4) {
		pThis->unk0x2c = 4;
		flag = 1;
	}
	if (flag) {
		pInfo = (struct sUnk0087d84e*) FUN_0086d629(a->unk0x5c);
		pInfo->unk0x48 = pThis->unk0x18;
		pInfo->unk0x36 = 1;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0045991f
int FUN_0045991f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00459555* pThis = (struct sUnk00459555*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0045995b
int FUN_0045995b(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00459555* pThis = (struct sUnk00459555*) a;

	*b = &pThis->unk0x2c;
	return SAVED_SIZE(struct sUnk00459555, unk0x2c);
}

// FUNCTION: ISLAND2 0x00459980
int FUN_00459980(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00459555* pThis = (struct sUnk00459555*) a;

	memcpy(&pThis->unk0x2c, b, SAVED_SIZE(struct sUnk00459555, unk0x2c));
	return 1;
}

// FUNCTION: ISLAND2 0x004599b9
struct sUnk0041abfe* FUN_004599b9(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004599b9* pData = (struct sUnk004599b9*) b;
	struct sUnk00459555* pThis;
	struct sUnk0041abfe* figureNode;
	struct sUnk0087d84e* pObject;
	float jumpSpeed;
	float ground;
	float above;
	float total;
	float frame;
	float climb;
	float sum;
	float downTime = UNSET_FLOAT;
	float apex = UNSET_FLOAT;

	if (!c) {
		pThis = (struct sUnk00459555*) FUN_0041c028(sizeof(struct sUnk00459555), 1, FILE_NAME, 1321);
		pThis->unk0x00.unk0x04 = &g_unk0x008a9640;
	}
	else
		pThis = (struct sUnk00459555*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x20 = pData->unk0x08;
	pThis->unk0x24 = pData->unk0x10;
	pThis->unk0x28 = pData->unk0x14;
	pThis->unk0x14 = pData->unk0x00 * 8.0f;
	figureNode = FUN_0086d629(a->unk0x5c);
	pObject = (struct sUnk0087d84e*) figureNode;
	jumpSpeed = 0.0f;
	ground = 0.0f;
	if (pData->unk0x04 <= 0.0f)
		above = pThis->unk0x14 * 0.1f;
	else
		above = pData->unk0x04;
	total = above + pThis->unk0x14;
	sum = 0.0f;
	downTime = 0.0f;
	for (frame = 1.0f; frame < 600.0f; frame += 1.0f) {
		sum += frame - 1.0f;
		jumpSpeed = frame * g_unk0x00974ea0[pObject->unk0x28].unk0x10;
		climb = frame * jumpSpeed - sum * g_unk0x00974ea0[pObject->unk0x28].unk0x10;
		if (climb > total) {
			pThis->unk0x18 = -jumpSpeed;
			apex = frame;
			break;
		}
	}
	sum = 0.0f;
	for (frame = 0.0f; frame < apex; frame += 1.0f) {
		sum += frame - 1.0f;
		climb = -pThis->unk0x18 * frame - sum * g_unk0x00974ea0[pObject->unk0x28].unk0x10;
		if (climb > above) {
			downTime = frame;
			break;
		}
	}
	pThis->unk0x1c = apex + downTime;
	if (pThis->unk0x24 > 0)
		pThis->unk0x1c += 10.0f;
	if (pData->unk0x0c > 1)
		FUN_004114b7(pData->unk0x0c, pThis->unk0x1c + 0.5f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00459c28
int FUN_00459c28(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00459555* pThis = (struct sUnk00459555*) b;

	FUN_0041c050(b);
	return 1;
}
