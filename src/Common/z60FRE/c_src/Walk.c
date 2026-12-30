#include <string.h>

#include "maths.h"
#include "notset.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00401a20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk004335a0.h"

#include "Common/z60FRE/c_hdrs/Walk.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z60FRE\\c_src\\Walk.c"

int g_unk0x009338f8[18] = {21, 3, 4, 5, 6, 7, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
struct sUnk00933940 g_unk0x00933940[10] = {
	{41, 3, 0},
	{86, 5, 50},
	{85, 6, 70},
	{87, 7, 44},
	{74, 4, 30},
	{35, 3, 0},
	{126, 3, 0},
	{84, 3, 0},
	{83, 3, 0},
	{131, 8, 40},
};
struct sUnk0041af55 g_unk0x009339b8 = {FUN_007a9f20, FUN_007aa3ef, FUN_007aa5f3, FUN_007aa402, FUN_007aa44b, FUN_007aa42d};
struct sUnk0041af55 g_unk0x009339d0 = {FUN_007aa612, FUN_007aa6a2, FUN_007aa7ec, FUN_007aa6b5, FUN_007aa6fe, FUN_007aa6e0};
struct sUnk0041af55 g_unk0x009339e8 = {FUN_007aa80b, FUN_007aa8f1, FUN_007aaa8e, FUN_007aa904, FUN_007aa94d, FUN_007aa92f};
struct sUnk0041af55 g_unk0x00933a00 = {FUN_007aaaad, FUN_007aac84, FUN_007aaee0, FUN_007aac97, FUN_007aace0, FUN_007aacc2};
struct sUnk05d50ab8 g_unk0x05d50ab8[3];

// The original reads one entry in front of this table and, as the largest random number gives the whole of what is asked for, one behind it. In front
// lies the end of g_unk0x009338f8, behind it are the addresses of functions: no numbers of animations, and a length that never ends.
static struct sUnk00933940* Animation(int a)
{
	static struct sUnk00933940 before = {18, 19, 20};
	static struct sUnk00933940 behind = {0x007a9f20, 0x007aa3ef, 0x007aa5f3};

	return a < 0 ? &before : a > 9 ? &behind : &g_unk0x00933940[a];
}

// The same: behind g_unk0x009338f8 lies g_unk0x00933940.
static int Actor(int a)
{
	return a > 17 ? g_unk0x00933940[0].unk0x00 : g_unk0x009338f8[a];
}

// Evidence: the 0.0 before bob is in the code.
// FUNCTION: ISLAND2 0x007a9f20
int FUN_007a9f20(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007a9f20* pThis = (struct sUnk007a9f20*) b;
	int done;
	float bob;
	float speed;

	done = FUN_0042336a(a->unk0x08, 1.0f);
	FUN_0042336a(g_unk0x00975e44[1].unk0x08, 1.0f);
	if (done) {
		if (pThis->unk0x34 == -1) {
			if (FUN_004209ae(1.0f) < 0.3f) {
				pThis->unk0x34 = FUN_004209ae(10.0f);
				if (pThis->unk0x34 == 8)
					pThis->unk0x34 = FUN_004209ae(10.0f);
				if (a->unk0x04 == g_unk0x00975e44[19].unk0x04 && FUN_004209ae(1.0f) < 0.9f)
					pThis->unk0x34 = 8;
				if (a->unk0x04 == g_unk0x00975e44[21].unk0x04 && FUN_004209ae(1.0f) < 0.6f)
					pThis->unk0x34 = 5;
			}
		}
		else
			pThis->unk0x34 = 0;
		if (pThis->unk0x34 >= 0) {
			FUN_004232a3(g_unk0x00975e44[0].unk0x08, Animation(pThis->unk0x34)->unk0x00, 0.0f);
			FUN_004232a3(g_unk0x00975e44[1].unk0x08, Animation(pThis->unk0x34)->unk0x04, 0.0f);
			pThis->unk0x38 = Animation(pThis->unk0x34)->unk0x08;
		}
		else
			pThis->unk0x38 = 0;
	}
	if (pThis->unk0x2c == 0) {
		pThis->unk0x30 = 0.0f;
		pThis->unk0x24 = 0;
		if (pThis->unk0x24 == 0) {
			speed = FUN_004209ae(0.045f) + 0.045f;
			pThis->unk0x34 = -1;
			FUN_004232a3(g_unk0x00975e44[0].unk0x08, g_unk0x00933940[0].unk0x00, 0.0f);
			FUN_004232a3(g_unk0x00975e44[1].unk0x08, g_unk0x00933940[0].unk0x04, 0.0f);
			pThis->unk0x1c = 10.0f / speed;
			pThis->unk0x14 = speed * 8.0f;
		}
		else {
			FUN_004232a3(g_unk0x00975e44[0].unk0x08, 13, 0.0f);
			pThis->unk0x14 = 0.064f;
		}
		if (FUN_004209ae(1.0f) < 0.9f)
			a->unk0x04 = g_unk0x00975e44[Actor((int) FUN_004209ae(18.0f))].unk0x04;
		else
			a->unk0x04 = pThis->unk0x20;
	}
	if (pThis->unk0x34 != 5) {
		pThis->unk0x30 += PER_FRAME(1.0f);
		pThis->unk0x2c = pThis->unk0x30;
	}
	if (pThis->unk0x38 > 0) {
		pThis->unk0x38 = Animation(pThis->unk0x34)->unk0x08 - FUN_0042333f(a->unk0x08);
		if (pThis->unk0x38 > Animation(pThis->unk0x34)->unk0x08 / 2)
			bob = (Animation(pThis->unk0x34)->unk0x08 - pThis->unk0x38) * 8.0f / Animation(pThis->unk0x34)->unk0x08;
		else
			bob = pThis->unk0x38 * 8.0f / Animation(pThis->unk0x34)->unk0x08;
	}
	else
		bob = 0.0f;
	if (pThis->unk0x28 == 0) {
		a->unk0x0c.x = -pThis->unk0x18 + pThis->unk0x2c * pThis->unk0x14;
		a->unk0x0c.y = 3.2f + bob;
		a->unk0x0c.z = 4.8f;
		if (pThis->unk0x2c > pThis->unk0x1c) {
			pThis->unk0x2c = 0;
			pThis->unk0x28 = 1;
			FUN_00422929(&a->unk0x0c, PI);
		}
	}
	else {
		a->unk0x0c.x = pThis->unk0x18 - pThis->unk0x2c * pThis->unk0x14;
		a->unk0x0c.y = 0.0f + bob;
		a->unk0x0c.z = 8.0f;
		if (pThis->unk0x2c > pThis->unk0x1c) {
			pThis->unk0x2c = 0;
			pThis->unk0x28 = 0;
			FUN_00422929(&a->unk0x0c, PI);
		}
	}
	if (pThis->unk0x24 == 0)
		FUN_00422c0b(&g_unk0x00975e44[1].unk0x0c, &a->unk0x0c);
	g_unk0x00975e44[45].unk0x0c.x = a->unk0x0c.x;
	g_unk0x00975e44[45].unk0x0c.y = a->unk0x0c.y - bob;
	g_unk0x00975e44[45].unk0x0c.z = a->unk0x0c.z;
	return 1;
}

// FUNCTION: ISLAND2 0x007aa3ef
int FUN_007aa3ef(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007a9f20* pThis = (struct sUnk007a9f20*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007aa402
int FUN_007aa402(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007a9f20* pThis = (struct sUnk007a9f20*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007aa42d
int FUN_007aa42d(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007a9f20* pThis = (struct sUnk007a9f20*) a;

	*b = &pThis->unk0x24;
	return SAVED_SIZE(struct sUnk007a9f20, unk0x24);
}

// FUNCTION: ISLAND2 0x007aa44b
int FUN_007aa44b(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007a9f20* pThis = (struct sUnk007a9f20*) a;

	memcpy(&pThis->unk0x24, b, SAVED_SIZE(struct sUnk007a9f20, unk0x24));
	return 1;
}

// FUNCTION: ISLAND2 0x007aa473
struct sUnk0041abfe* FUN_007aa473(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007a9f20* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk007a9f20*) FUN_0041c028(sizeof(struct sUnk007a9f20), 1, FILE_NAME, 370);
		pThis->unk0x00.unk0x04 = &g_unk0x009339b8;
	}
	else
		pThis = (struct sUnk007a9f20*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004232a3(g_unk0x00975e44[0].unk0x08, 41, 0.0f);
	FUN_004232a3(g_unk0x00975e44[1].unk0x08, 2, 0.0f);
	FUN_00422929(&a->unk0x0c, PI / 2);
	pThis->unk0x18 = 40.0f;
	pThis->unk0x1c = 399;
	pThis->unk0x14 = 0.2f;
	pThis->unk0x24 = 0;
	pThis->unk0x28 = 0;
	pThis->unk0x2c = 0;
	pThis->unk0x30 = 0.0f;
	pThis->unk0x34 = -1;
	pThis->unk0x38 = 0;
	pThis->unk0x20 = a->unk0x04;
	for (i = 0; i < 18; i++) {
		g_unk0x00975e44[g_unk0x009338f8[i]].unk0x60 = 0;
		FUN_0042b150(&g_unk0x00975e44[g_unk0x009338f8[i]], 255, 1);
		FUN_0042b2c0(&g_unk0x00975e44[g_unk0x009338f8[i]], 1);
	}
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007aa5f3
int FUN_007aa5f3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007a9f20* pThis = (struct sUnk007a9f20*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x007aa612
int FUN_007aa612(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007aa612* pThis = (struct sUnk007aa612*) b;

	if (pThis->unk0x1c > 0) {
		pThis->unk0x1c -= PER_FRAME(1.0f);
		pThis->unk0x1c = pThis->unk0x18;
	}
	else if (FUN_0042336a(a->unk0x08, 1.0f)) {
		pThis->unk0x1c = FUN_004209ae(300.0f) + 300.0f;
		pThis->unk0x18 = pThis->unk0x1c;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007aa6a2
int FUN_007aa6a2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007aa612* pThis = (struct sUnk007aa612*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007aa6b5
int FUN_007aa6b5(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007aa612* pThis = (struct sUnk007aa612*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007aa6e0
int FUN_007aa6e0(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007aa612* pThis = (struct sUnk007aa612*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x20, 0x18);
}

// FUNCTION: ISLAND2 0x007aa6fe
int FUN_007aa6fe(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007aa612* pThis = (struct sUnk007aa612*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x20, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x007aa726
struct sUnk0041abfe* FUN_007aa726(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007aa612* pThis;

	if (!c) {
		pThis = (struct sUnk007aa612*) FUN_0041c028(sizeof(struct sUnk007aa612), 1, FILE_NAME, 659);
		pThis->unk0x00.unk0x04 = &g_unk0x009339d0;
	}
	else
		pThis = (struct sUnk007aa612*) c;
	FUN_004232a3(a->unk0x08, 116, 0.0f);
	FUN_004221e4(&a->unk0x0c, 0.0f, DEGREES(15), 0.0f, -5.4f, 8.0f, 51.2f);
	pThis->unk0x1c = FUN_004209ae(300.0f) + 300.0f;
	pThis->unk0x18 = pThis->unk0x1c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007aa7ec
int FUN_007aa7ec(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007aa612* pThis = (struct sUnk007aa612*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x007aa80b
int FUN_007aa80b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007aa80b* pThis = (struct sUnk007aa80b*) b;

	if (pThis->unk0x20 == 0) {
		pThis->unk0x18 -= PER_FRAME(1.0f);
		pThis->unk0x1c = pThis->unk0x18;
		if (pThis->unk0x1c == 0) {
			pThis->unk0x1c = 180;
			pThis->unk0x18 = pThis->unk0x1c;
			pThis->unk0x20 = 1;
		}
	}
	else {
		a->unk0x0c.x = (8.0f - pThis->unk0x1c * 16.0f / 180.0f) * 8.0f;
		pThis->unk0x18 -= PER_FRAME(1.0f);
		pThis->unk0x1c = pThis->unk0x18;
		if (pThis->unk0x1c == 0) {
			pThis->unk0x1c = 750;
			pThis->unk0x18 = pThis->unk0x1c;
			pThis->unk0x20 = 0;
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007aa8f1
int FUN_007aa8f1(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007aa80b* pThis = (struct sUnk007aa80b*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007aa904
int FUN_007aa904(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007aa80b* pThis = (struct sUnk007aa80b*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007aa92f
int FUN_007aa92f(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007aa80b* pThis = (struct sUnk007aa80b*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk007aa80b, unk0x18);
}

// FUNCTION: ISLAND2 0x007aa94d
int FUN_007aa94d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007aa80b* pThis = (struct sUnk007aa80b*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk007aa80b, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x007aa975
struct sUnk0041abfe* FUN_007aa975(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007aa80b* pThis;

	if (!c) {
		pThis = (struct sUnk007aa80b*) FUN_0041c028(sizeof(struct sUnk007aa80b), 1, FILE_NAME, 957);
		pThis->unk0x00.unk0x04 = &g_unk0x009339e8;
	}
	else
		pThis = (struct sUnk007aa80b*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_00422342(&a->unk0x0c, DEGREES(30), 0.0f, 0.0f, 64.0f, 34.4f, -4.0f, 0.4f, 0.4f, 0.4f);
	pThis->unk0x20 = 0;
	pThis->unk0x1c = 300;
	pThis->unk0x18 = pThis->unk0x1c;
	pThis->unk0x14 = FUN_004335f0("trainsmoke01.par", &a->unk0x0c, 10.0f, 12.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
	FUN_004336d0(pThis->unk0x14, &a->unk0x0c);
	FUN_004336d0(pThis->unk0x14, &a->unk0x0c);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007aaa8e
int FUN_007aaa8e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007aa80b* pThis = (struct sUnk007aa80b*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x007aaaad
int FUN_007aaaad(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007aaaad* pThis = (struct sUnk007aaaad*) b;

	if (pThis->unk0x1c > 0) {
		pThis->unk0x18 -= PER_FRAME(1.0f);
		pThis->unk0x1c = pThis->unk0x18;
		if (pThis->unk0x1c == 0) {
			pThis->unk0x18 = pThis->unk0x1c;
			a->unk0x60 = 2;
			a->unk0x0c = g_unk0x05d50ab8[pThis->unk0x20].unk0x00;
			FUN_004232a3(a->unk0x08, g_unk0x05d50ab8[pThis->unk0x20].unk0x40, 0.0f);
			if (pThis->unk0x20 == 1)
				a->unk0x0c.x += FUN_004209ae(6.0f);
			if (pThis->unk0x20 == 2)
				a->unk0x0c.y += FUN_004209ae(4.0f);
		}
	}
	else if (FUN_0042336a(a->unk0x08, g_unk0x05d50ab8[pThis->unk0x20].unk0x44)) {
		a->unk0x60 = 0;
		if (FUN_004209ae(1.0f) > 0.95f)
			pThis->unk0x20 = 0;
		else
			pThis->unk0x20 = FUN_004209ae(2.0f) + 1.0f;
		pThis->unk0x1c = FUN_004209ae(300.0f) + 300.0f;
		pThis->unk0x18 = pThis->unk0x1c;
	}
	else if (pThis->unk0x14 != NOT_SET) {
		struct Matrix4 matrix;

		FUN_004225e5(&matrix, &a->unk0x0c, FUN_00423858(a->unk0x08, 10));
		FUN_004336d0(pThis->unk0x14, &matrix);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007aac84
int FUN_007aac84(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007aaaad* pThis = (struct sUnk007aaaad*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007aac97
int FUN_007aac97(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007aaaad* pThis = (struct sUnk007aaaad*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x007aacc2
int FUN_007aacc2(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007aaaad* pThis = (struct sUnk007aaaad*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk007aaaad, unk0x18);
}

// FUNCTION: ISLAND2 0x007aace0
int FUN_007aace0(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007aaaad* pThis = (struct sUnk007aaaad*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk007aaaad, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x007aad08
struct sUnk0041abfe* FUN_007aad08(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007aaaad* pThis;
	struct Matrix4 matrix;

	if (!c) {
		pThis = (struct sUnk007aaaad*) FUN_0041c028(sizeof(struct sUnk007aaaad), 1, FILE_NAME, 1270);
		pThis->unk0x00.unk0x04 = &g_unk0x00933a00;
	}
	else
		pThis = (struct sUnk007aaaad*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	a->unk0x60 = 0;
	g_unk0x05d50ab8[0].unk0x40 = 116;
	FUN_004221e4(&g_unk0x05d50ab8[0].unk0x00, 0.0f, DEGREES(15), 0.0f, -5.4f, 8.0f, 51.2f);
	g_unk0x05d50ab8[0].unk0x44 = 1.0f;
	g_unk0x05d50ab8[1].unk0x40 = 127;
	FUN_004221e4(&g_unk0x05d50ab8[1].unk0x00, 0.0f, 0.0f, 0.0f, -3.0f, 11.5f, 50.0f);
	g_unk0x05d50ab8[1].unk0x44 = 1.0f;
	g_unk0x05d50ab8[2].unk0x40 = 125;
	FUN_004221e4(&g_unk0x05d50ab8[2].unk0x00, 0.0f, 0.0f, -DEGREES(15), 4.6f, 6.8f, 50.0f);
	g_unk0x05d50ab8[2].unk0x44 = 1.0f;
	pThis->unk0x1c = FUN_004209ae(300.0f) + 300.0f;
	pThis->unk0x18 = pThis->unk0x1c;
	pThis->unk0x20 = FUN_004209ae(2.0f) + 1.0f;
	pThis->unk0x14 = FUN_004335f0("trainsmoke01.par", &a->unk0x0c, 0.0f, -5.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
	FUN_004225e5(&matrix, &a->unk0x0c, FUN_00423858(a->unk0x08, 10));
	FUN_004336d0(pThis->unk0x14, &matrix);
	FUN_004336d0(pThis->unk0x14, &matrix);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007aaee0
int FUN_007aaee0(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007aaaad* pThis = (struct sUnk007aaaad*) b;

	FUN_0041c050(b);
	return 1;
}
