#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z07CSI/c_hdrs/Rattus.h"
#include "compiler.h"
#include "Manager.h"
#include "notset.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk008765e0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z07CSI\\c_src\\Rattus.c"

float g_unk0x008bab28 = 256.0f;
float g_unk0x008bab2c = 0.16f;
float g_unk0x008bab30 = 0.08f;
float g_unk0x008bab34 = DEGREES(5.0f);
float g_unk0x008bab50 = 4.0f;
int g_unk0x008bab54 = NOT_SET;
struct sUnk0041af55 g_unk0x008bab10 = {FUN_004dbd20, FUN_004dc1c6, FUN_004dc3af, FUN_004dc1e0, FUN_004dc241, FUN_004dc21c};
struct sUnk0041af55 g_unk0x008bab38 = {FUN_004dc3df, FUN_004dc4f7, FUN_004dc6b3, FUN_004dc511, FUN_004dc572, FUN_004dc54d};

// FUNCTION: ISLAND2 0x004dbd20
int FUN_004dbd20(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004dbd20* pThis = (struct sUnk004dbd20*) b;
	struct Vector3 pos;
	int bEnded;
	struct Vector3 from;
	float bearing;
	float facing;
	int done;
	struct Vector3 to;
	float dist;

	bEnded = FUN_0042336a(a->unk0x08, 1.0f);
	if (bEnded) {
		pThis->unk0x2c++;
		done = 0;
		switch (pThis->unk0x24) {
		case 0:
			if (pThis->unk0x2c > 20)
				done = 1;
			FALLTHROUGH;
		case 2:
			if (pThis->unk0x2c > 40)
				done = 1;
			FALLTHROUGH;
		case 1:
			done = 1;
		}
		if (done) {
			do {
				pThis->unk0x24 = (int) FUN_004209ae(3.0f);
			} while (pThis->unk0x24 >= 3);
			switch (pThis->unk0x24) {
			case 0:
				pThis->unk0x2c = (int) FUN_004209ae(10.0f);
				FUN_004232a3(a->unk0x08, 4, 0.0f);
				break;
			case 2:
				pThis->unk0x2c = (int) FUN_004209ae(20.0f);
				FUN_004232a3(a->unk0x08, 4, 0.0f);
				break;
			case 1:
				pThis->unk0x2c = 0;
				FUN_004232a3(a->unk0x08, 1, 0.0f);
				break;
			}
		}
	}
	switch (pThis->unk0x24) {
	case 0:
	case 2:
		COPY_POSITION(pos, a);
		from.x = pThis->unk0x14.x - pos.x;
		from.y = pThis->unk0x14.y - pos.y;
		from.z = pThis->unk0x14.z - pos.z;
		dist = from.x * from.x + from.y * from.y + from.z * from.z;
		if (dist > g_unk0x008bab28) {
			pThis->unk0x20 = -1.0f;
			pThis->unk0x28 = 0.0f;
			facing = (float) atan2(from.x, from.z);
			bearing = a->unk0x50 - facing;
			if (bearing < -PI)
				bearing += 2 * PI;
			else if (bearing > PI)
				bearing -= 2 * PI;
			if (bearing > g_unk0x008bab34)
				a->unk0x50 -= PER_FRAME(g_unk0x008bab34);
			else if (bearing < g_unk0x008bab34)
				a->unk0x50 += PER_FRAME(g_unk0x008bab34);
			else
				a->unk0x50 = facing;
		}
		else {
			if (pThis->unk0x20 < pThis->unk0x28) {
				pThis->unk0x30 = FUN_004209ae(g_unk0x008bab34) - g_unk0x008bab34 * 0.5f;
				pThis->unk0x20 = FUN_004209ae(50.0f) + 20.0f;
				pThis->unk0x28 = FUN_004209ae(20.0f);
			}
			else if (pThis->unk0x28 < 20.0f)
				a->unk0x50 += pThis->unk0x30;
			pThis->unk0x28 += PER_FRAME(1.0f);
		}
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		COPY_ROW(to, a->unk0x0c, 2);
		if (pThis->unk0x24 == 0) {
			to.x *= PER_FRAME(g_unk0x008bab30);
			to.y *= PER_FRAME(g_unk0x008bab30);
			to.z *= PER_FRAME(g_unk0x008bab30);
		}
		else {
			to.x *= PER_FRAME(g_unk0x008bab2c);
			to.y *= PER_FRAME(g_unk0x008bab2c);
			to.z *= PER_FRAME(g_unk0x008bab2c);
		}
		pos.x += to.x;
		pos.y += to.y;
		pos.z += to.z;
		COPY_VECTOR(a->unk0x0c, pos);
		break;
	}
	if (pThis->unk0x24 == 0 || pThis->unk0x24 == 2) {
		struct Vector3 ray;
		struct Vector3 above;

		above.x = above.z = ray.x = ray.z = 0.0f;
		ray.y = -16.0f;
		above.y = 8.0f;
		FUN_008765f4(c, &above, &ray, 3, 80);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004dc1c6
int FUN_004dc1c6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004dbd20* pThis = (struct sUnk004dbd20*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004dc1e0
int FUN_004dc1e0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004dbd20* pThis = (struct sUnk004dbd20*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004dc21c
int FUN_004dc21c(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004dbd20* pThis = (struct sUnk004dbd20*) a;

	*b = &pThis->unk0x20;
	return SAVED_SIZE(struct sUnk004dbd20, unk0x20);
}

// FUNCTION: ISLAND2 0x004dc241
int FUN_004dc241(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004dbd20* pThis = (struct sUnk004dbd20*) a;

	memcpy(&pThis->unk0x20, b, SAVED_SIZE(struct sUnk004dbd20, unk0x20));
	return 1;
}

// FUNCTION: ISLAND2 0x004dc27a
struct sUnk0041abfe* FUN_004dc27a(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk004dbd20* pThis;
	float length;

	if (!c) {
		pThis = (struct sUnk004dbd20*) FUN_0041c028(sizeof(struct sUnk004dbd20), 1, FILE_NAME, 359);
		pThis->unk0x00.unk0x04 = &g_unk0x008bab10;
	}
	else
		pThis = (struct sUnk004dbd20*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	COPY_POSITION(pThis->unk0x14, a);
	pThis->unk0x20 = 0.0f;
	pThis->unk0x28 = 0.0f;
	pThis->unk0x2c = 0;
	pThis->unk0x24 = 0;
	pThis->unk0x30 = 0.0f;
	FUN_004232a3(a->unk0x08, 4, 0.0f);
	length = FUN_00423353(a->unk0x08);
	FUN_0042324d(a->unk0x08, FUN_004209ae(length - 2.0f));
	pThis->unk0x2c = (int) FUN_004209ae(10.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004dc3af
int FUN_004dc3af(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004dbd20* pThis = (struct sUnk004dbd20*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004dc3df
int FUN_004dc3df(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004dc3df* pThis = (struct sUnk004dc3df*) b;

	if (pThis->unk0x18) {
		pThis->unk0x18--;
		if (!pThis->unk0x18) {
			FUN_00433730(g_unk0x008bab54, 1, 1, 1);
			FUN_0041153b(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
		}
		return 0;
	}
	if (c->unk0x18 < g_unk0x008bab50) {
		FUN_004114ea(175, 1000);
		FUN_004114ea(206, 1000);
		FUN_004336d0(g_unk0x008bab54, &a->unk0x0c);
		FUN_004336d0(g_unk0x008bab54, &a->unk0x0c);
		FUN_00433730(g_unk0x008bab54, 2, 1, 1);
		a->unk0x60 &= ~2;
		pThis->unk0x18 = 3;
		FUN_0042a1a0(g_unk0x05de1ce0);
	}
	return 0;
}

// FUNCTION: ISLAND2 0x004dc4f7
int FUN_004dc4f7(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004dc3df* pThis = (struct sUnk004dc3df*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004dc511
int FUN_004dc511(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004dc3df* pThis = (struct sUnk004dc3df*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004dc54d
int FUN_004dc54d(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004dc3df* pThis = (struct sUnk004dc3df*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk004dc3df, unk0x18);
}

// FUNCTION: ISLAND2 0x004dc572
int FUN_004dc572(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004dc3df* pThis = (struct sUnk004dc3df*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk004dc3df, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x004dc5ab
struct sUnk0041abfe* FUN_004dc5ab(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk004dc3df* pThis;

	if (!c) {
		pThis = (struct sUnk004dc3df*) FUN_0041c028(sizeof(struct sUnk004dc3df), 1, FILE_NAME, 673);
		pThis->unk0x00.unk0x04 = &g_unk0x008bab38;
	}
	else
		pThis = (struct sUnk004dc3df*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	if ((FUN_00411495(pThis->unk0x00.unk0x00) & e) == f) {
		pThis->unk0x18 = 0;
		a->unk0x60 |= 0x10;
	}
	else {
		pThis->unk0x18 = 1;
		a->unk0x60 &= ~2;
	}
	if (g_unk0x008bab54 == NOT_SET)
		g_unk0x008bab54 = FUN_004335f0("TWINKLE01.par", &a->unk0x0c, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004dc6b3
int FUN_004dc6b3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004dc3df* pThis = (struct sUnk004dc3df*) b;

	g_unk0x008bab54 = NOT_SET;
	FUN_0041c050(b);
	return 1;
}
