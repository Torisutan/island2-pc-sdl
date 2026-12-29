#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z28HAT/c_hdrs/Fireball.h"
#include "Common/Z28HAT/c_hdrs/unk0055a600.h"
#include "Common/Z28HAT/c_hdrs/unk0055b6b0.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00881810.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z28HAT\\c_src\\Fireball.c"

float g_unk0x008ce480 = 2.4f;
float g_unk0x008ce4c0 = 40000.0f;
unsigned char g_unk0x05d4d236;
struct sUnk0041af55 g_unk0x008ce748 = {FUN_0055c0d0, FUN_0055c513, FUN_0055c693, FUN_0055c52d, FUN_0055c58e, FUN_0055c569};

// FUNCTION: ISLAND2 0x0055c0d0
int FUN_0055c0d0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0055c0d0* pThis = (struct sUnk0055c0d0*) b;
	struct Vector3 dir;
	struct Vector3 balloon;
	struct Matrix4* pBone;
	struct sUnk00401b8e* pHit;
	int animFrame = UNSET_INT;
	unsigned char mouth;
	struct Vector3 position;
	struct Vector3 contact;
	struct Vector3 vNormal;

	mouth = 17;
	if (!FUN_00411495(251))
		animFrame = (int) FUN_0042333f(g_unk0x00975e44[8].unk0x08);
	COPY_POSITION(position, a);
	if (!pThis->unk0x18) {
		if (animFrame == 20) {
			COPY_VECTOR(balloon, g_unk0x00975e44[153].unk0x0c);
			dir.x = balloon.x - position.x;
			dir.y = balloon.y - position.y;
			dir.z = balloon.z - position.z;
			a->unk0x50 = atan2(dir.x, dir.z);
			a->unk0x4c = atan2(0, dir.y);
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
			COPY_POSITION(pThis->unk0x2c, a);
			pThis->unk0x1c = 0.0f;
			pThis->unk0x20.x = balloon.x - pThis->unk0x2c.x;
			pThis->unk0x20.y = balloon.y - pThis->unk0x2c.y;
			pThis->unk0x20.z = balloon.z - pThis->unk0x2c.z;
			FUN_00881810(&pThis->unk0x20);
			pThis->unk0x20.x *= PER_FRAME(g_unk0x008ce480);
			pThis->unk0x20.y *= PER_FRAME(g_unk0x008ce480);
			pThis->unk0x20.z *= PER_FRAME(g_unk0x008ce480);
			pThis->unk0x19 = 1;
			pThis->unk0x18 = 1;
			FUN_004299a0(pThis->unk0x44, &a->unk0x0c);
		}
		else {
			pBone = FUN_00423858(g_unk0x00975e44[8].unk0x08, mouth);
			FUN_004225e5(&a->unk0x0c, &g_unk0x00975e44[8].unk0x0c, pBone);
			COPY_POSITION(position, a);
		}
	}
	else {
		FUN_00429ff0(g_unk0x05d4d2b4, &position.x);
		FUN_004299c0(pThis->unk0x44, 2, 1, 1);
		pThis->unk0x1c += PER_FRAME(g_unk0x008ce480);
		position.x += pThis->unk0x20.x;
		position.y += pThis->unk0x20.y;
		position.z += pThis->unk0x20.z;
		pHit = FUN_00428210(a, &position, &pThis->unk0x20, &vNormal, &contact, 3, 0.08f, 0.0f);
		if (pHit) {
			if (!strncmp((char*) pHit, "HOTB", 4) || !strncmp((char*) pHit, "WNCH", 4)) {
				FUN_00420610(0, 100, 100);
				FUN_0042a0b0(g_unk0x05d4d2b4);
				FUN_0042a1a0(g_unk0x05d4d2c0);
				if (g_unk0x05d4d224)
					g_unk0x05d4d236 = 1;
				FUN_004114b7(252, 0);
				g_unk0x05d4d240.x = pThis->unk0x20.x;
				g_unk0x05d4d240.z = pThis->unk0x20.z;
				g_unk0x05d4d240.y = 0.0f;
			}
			pThis->unk0x18 = 0;
			a->unk0x60 &= ~2;
			FUN_004299c0(pThis->unk0x44, 1, 1, 1);
		}
		else if (position.x * position.x + position.y * position.y + position.z * position.z > g_unk0x008ce4c0) {
			pThis->unk0x18 = 0;
			a->unk0x60 &= ~2;
			FUN_004299c0(pThis->unk0x44, 1, 1, 1);
		}
	}
	COPY_VECTOR(a->unk0x0c, position);
	return 1;
}

// FUNCTION: ISLAND2 0x0055c513
int FUN_0055c513(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055c0d0* pThis = (struct sUnk0055c0d0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0055c52d
int FUN_0055c52d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0055c0d0* pThis = (struct sUnk0055c0d0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0055c569
int FUN_0055c569(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0055c0d0* pThis = (struct sUnk0055c0d0*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk0055c0d0, unk0x18);
}

// FUNCTION: ISLAND2 0x0055c58e
int FUN_0055c58e(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0055c0d0* pThis = (struct sUnk0055c0d0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk0055c0d0, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0055c5c7
struct sUnk0041abfe* FUN_0055c5c7(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0055c0d0* pThis;

	if (!c) {
		pThis = (struct sUnk0055c0d0*) FUN_0041c028(sizeof(struct sUnk0055c0d0), 1, FILE_NAME, 378);
		pThis->unk0x00.unk0x04 = &g_unk0x008ce748;
		pThis->unk0x44 = FUN_00429900("burp.par", &a->unk0x0c, 0.0f, 0.0f, 0.0f, PI, 0.0f, 0.0f, 1, 1, 1);
	}
	else
		pThis = (struct sUnk0055c0d0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	pThis->unk0x19 = 1;
	g_unk0x05d4d236 = 0;
	FUN_00420610(0, 0, 0);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0055c693
int FUN_0055c693(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055c0d0* pThis = (struct sUnk0055c0d0*) b;

	FUN_0041c050(b);
	return 1;
}
