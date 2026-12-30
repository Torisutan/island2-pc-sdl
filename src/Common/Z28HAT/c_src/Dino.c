#include <math.h>
#include <string.h>

#include "FileLayout.h"
#include "notset.h"
#include "Collision.h"
#include "Common/Z28HAT/c_hdrs/Dino.h"
#include "Common/Z28HAT/c_hdrs/DinoBaby.h"
#include "Common/Z28HAT/c_hdrs/Fireball.h"
#include "Common/Z28HAT/c_hdrs/GameLoop.h"
#include "Common/Z28HAT/c_hdrs/unk0055a600.h"
#include "Common/Z28HAT/c_hdrs/unk0055b6b0.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008819f0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z28HAT\\c_src\\Dino.c"

struct Vector3 g_unk0x05d4d218;
struct sUnk0041af55 g_unk0x008ce828 = {FUN_0055d986, FUN_0055e080, FUN_0055e31d, FUN_0055e09a, FUN_0055e0fb, FUN_0055e0d6};

// Blinks and then disappears.
// FUNCTION: ISLAND2 0x0055d5c0
void FUN_0055d5c0(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055d5c0* pThis = (struct sUnk0055d5c0*) b;
	float time;
	int ticks;

	time = PER_FRAME(1.0f);
	pThis->unk0x6c -= time;
	if (pThis->unk0x6c < 0.0f) {
		a->unk0x60 = 0;
		pThis->unk0x46 = 4;
	}
	else if (pThis->unk0x6c < 0.2f)
		a->unk0x60 |= 2;
	else {
		ticks = (int) pThis->unk0x6c;
		if (ticks & 2)
			a->unk0x60 |= 2;
		else
			a->unk0x60 &= ~2;
	}
}

// Counts a dinosaur that is on the ground. It gives points near its goal.
// FUNCTION: ISLAND2 0x0055d68a
void FUN_0055d68a(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055d5c0* pThis = (struct sUnk0055d5c0*) b;
	struct Vector3 there;
	struct Vector3 here;

	COPY_VECTOR(there, g_unk0x00975e44[6].unk0x0c);
	COPY_POSITION(here, a);
	if (FABS(here.x - there.x) <= g_unk0x008ce4c8 && FABS(here.z - there.z) <= g_unk0x008ce4c8) {
		if (!pThis->unk0x48) {
			g_unk0x05d4d22c++;
			g_unk0x05d4d230 += 1000;
			pThis->unk0x48 = 1;
		}
	}
	else if (!pThis->unk0x48) {
		g_unk0x05d4d22c++;
		pThis->unk0x48 = 1;
	}
	FUN_0055d5c0(a, b);
}

// Says something about the dinosaur that was picked up.
// FUNCTION: ISLAND2 0x0055d7bc
void FUN_0055d7bc(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055d5c0* pThis = (struct sUnk0055d5c0*) b;

	if (!strncmp((char*) a, "STE", 3)) {
		g_unk0x05d4d214++;
		if (g_unk0x05d4d214 == 1) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC10", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
		}
		else if (g_unk0x05d4d214 == 2) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC11", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
		}
		else if (g_unk0x05d4d214 == 3) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC14", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
		}
	}
	else if (!strncmp((char*) a, "TRI", 3)) {
		g_unk0x05d4d24c++;
		if (g_unk0x05d4d24c == 1) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC12", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
		}
		else if (g_unk0x05d4d24c == 2) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC13", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
		}
	}
	else if (!strncmp((char*) a, "TREX", 4)) {
		FUN_00421c4d(g_unk0x05d4d250, "ADSGMC17", &g_unk0x05d4d1ec);
		FUN_0041dd01(g_unk0x05d4d1ec, -1);
	}
}

// FUNCTION: ISLAND2 0x0055d986
int FUN_0055d986(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0055d5c0* pThis = (struct sUnk0055d5c0*) b;
	struct Vector3 pos;
	float distZ;
	float distY;
	float distX;
	float ground;
	struct Vector3 balloon;
	struct Vector3 winch;
	struct Vector3 position;
	float r;
	struct Vector3 dinoPos;

	pos.x = 0.0f;
	pos.y = 0.0f;
	pos.z = 0.0f;
	COPY_POSITION(position, a);
	COPY_VECTOR(balloon, g_unk0x00975e44[153].unk0x0c);
	pThis->unk0x4c = balloon.x * balloon.x + balloon.y * balloon.y + balloon.z * balloon.z;
	COPY_VECTOR(winch, g_unk0x00975e44[65].unk0x0c);
	distX = FABS(position.x - winch.x);
	distZ = FABS(position.z - winch.z);
	switch (pThis->unk0x46) {
	case 0:
		g_unk0x00975e44[65].unk0x58 = pThis->unk0x50;
		if (pThis->unk0x58) {
			pThis->unk0x5c = FUN_0042333f(a->unk0x08);
			if ((int) pThis->unk0x5c >= 25)
				FUN_00429ff0(pThis->unk0x60, &position.x);
			if ((int) pThis->unk0x5c >= 44)
				FUN_00429ff0(g_unk0x05d4d2cc, &position.x);
		}
		if (distX <= pThis->unk0x24 && distZ <= pThis->unk0x24) {
			distY = FABS(position.y - winch.y);
			g_unk0x05d4d23c = 1;
			g_unk0x05d4d218 = pThis->unk0x14;
			if (distY <= pThis->unk0x20) {
				if (pThis->unk0x46 != 1) {
					FUN_004232a3(a->unk0x08, pThis->unk0x3e, 0.0f);
					pThis->unk0x46 = 1;
					FUN_0055d7bc(a, b);
				}
				if (FUN_00411495(250) == 1)
					FUN_004114b7(250, 3);
			}
		}
		else if (pThis->unk0x47) {
			r = FUN_004209ae(3.0f);
			if (r >= 2.0f) {
				FUN_004232a3(a->unk0x08, pThis->unk0x3d, 0.0f);
				if (strncmp((char*) a, "TREX", 4))
					pThis->unk0x58 = 1;
			}
			else {
				FUN_004232a3(a->unk0x08, pThis->unk0x3c, 0.0f);
				pThis->unk0x58 = 0;
			}
		}
		break;
	case 1:
		position.x = winch.x;
		position.z = winch.z;
		position.y = FABS(winch.y - pThis->unk0x28);
		COPY_VECTOR(a->unk0x0c, position);
		g_unk0x05d4d224 = 1;
		COPY_VECTOR(dinoPos, g_unk0x00975e44[8].unk0x0c);
		distX = FABS(position.x - dinoPos.x);
		distZ = FABS(position.z - dinoPos.z);
		if (distX <= g_unk0x008ce49c && distZ <= g_unk0x008ce49c)
			FUN_004114b7(251, 6);
		distX = FABS(position.x - pThis->unk0x2c.x);
		distZ = FABS(position.z - pThis->unk0x2c.z);
		if (g_unk0x00975e80 & 0x40 && pThis->unk0x4c > g_unk0x008ce4c4) {
			pThis->unk0x46 = 2;
			FUN_004232a3(a->unk0x08, pThis->unk0x3f, 0.0f);
		}
		pThis->unk0x50 = g_unk0x00975e44[65].unk0x58;
		g_unk0x00975e44[65].unk0x58 = NOT_SET;
		ground = FUN_00881a12(&position, 4.0f);
		if (a->unk0x0c.y <= ground)
			a->unk0x0c.y = ground;
		if (g_unk0x05d4d236) {
			pThis->unk0x46 = 2;
			g_unk0x05d4d236 = 0;
			FUN_00420610(0, 0, 0);
		}
		break;
	case 2: {
		struct sUnk00428ab0 info;
		struct Vector3 hitPos;
		struct Vector3 wallNormal;
		struct Vector3 down;

		g_unk0x05d4d224 = 0;
		FUN_00420610(0, 0, 0);
		g_unk0x00975e44[65].unk0x58 = pThis->unk0x50;
		position.y -= PER_FRAME(g_unk0x008ce4a0);
		COPY_VECTOR(a->unk0x0c, position);
		distX = FABS(position.x - pThis->unk0x14.x);
		distZ = FABS(position.z - pThis->unk0x14.z);
		info.unk0x10 = 3;
		info.unk0x18 = 0.08f;
		info.unk0x14 = 0.8f;
		info.unk0x0c = &hitPos;
		info.unk0x08 = &wallNormal;
		down.x = down.z = 0.0f;
		down.y = -1000.0f;
		info.unk0x04 = &down;
		position.y += 4.0f;
		info.unk0x00 = &position;
		if (FUN_00428ab0(&g_unk0x00975e44[1], &info, 0))
			ground = hitPos.y;
		else
			ground = 1e+38f;
		if (a->unk0x0c.y <= ground) {
			a->unk0x0c.y = ground;
			FUN_004232a3(a->unk0x08, pThis->unk0x40, 0.0f);
			FUN_0042a1a0(g_unk0x05d4d2d4);
			pThis->unk0x46 = 3;
		}
		break;
	}
	case 3:
		if (pThis->unk0x47)
			FUN_004232a3(a->unk0x08, pThis->unk0x41, 0.0f);
		FUN_0055d68a(a, b);
		g_unk0x05d4d224 = 0;
		FUN_00420610(0, 0, 0);
		break;
	}
	if (g_unk0x05d4d224)
		FUN_004114b7(250, 2);
	pThis->unk0x47 = FUN_0042336a(a->unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x0055e080
int FUN_0055e080(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055d5c0* pThis = (struct sUnk0055d5c0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0055e09a
int FUN_0055e09a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0055d5c0* pThis = (struct sUnk0055d5c0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved0055d5c0[] = {
	FILE_PART(0x44, struct sUnk0055d5c0, unk0x44),
	FILE_POINTER(0x50, struct sUnk0055d5c0, unk0x50)
};

// FUNCTION: ISLAND2 0x0055e0d6
int FUN_0055e0d6(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0055d5c0* pThis = (struct sUnk0055d5c0*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x70, saved0055d5c0, PART_COUNT(saved0055d5c0));
}

// FUNCTION: ISLAND2 0x0055e0fb
int FUN_0055e0fb(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0055d5c0* pThis = (struct sUnk0055d5c0*) a;

	LoadLayout(pThis, b, 0x70, saved0055d5c0, PART_COUNT(saved0055d5c0));
	return 1;
}

// FUNCTION: ISLAND2 0x0055e134
struct sUnk0041abfe* FUN_0055e134(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0055e134* pData = (struct sUnk0055e134*) b;
	struct sUnk0055d5c0* pThis;

	if (!c) {
		pThis = (struct sUnk0055d5c0*) FUN_0041c028(sizeof(struct sUnk0055d5c0), 1, FILE_NAME, 584);
		pThis->unk0x00.unk0x04 = &g_unk0x008ce828;
	}
	else
		pThis = (struct sUnk0055d5c0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x24 = pData->unk0x00;
	pThis->unk0x20 = pData->unk0x04;
	pThis->unk0x28 = pData->unk0x08;
	pThis->unk0x3c = pData->unk0x0c;
	pThis->unk0x3d = pData->unk0x0d;
	pThis->unk0x3e = pData->unk0x0e;
	pThis->unk0x3f = pData->unk0x0f;
	pThis->unk0x40 = pData->unk0x10;
	pThis->unk0x41 = pData->unk0x11;
	pThis->unk0x60 = pData->unk0x14;
	COPY_POSITION(pThis->unk0x14, a);
	pThis->unk0x44 = 0;
	pThis->unk0x45 = 0;
	pThis->unk0x46 = 0;
	pThis->unk0x48 = 0;
	pThis->unk0x49 = 0;
	COPY_VECTOR(pThis->unk0x2c, g_unk0x00975e44[6].unk0x0c);
	pThis->unk0x38 = 16.0f;
	pThis->unk0x50 = g_unk0x00975e44[65].unk0x58;
	pThis->unk0x58 = 0;
	pThis->unk0x68 = 0;
	a->unk0x50 += FUN_004209ae(2 * PI);
	FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	pThis->unk0x6c = 75.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0055e31d
int FUN_0055e31d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055d5c0* pThis = (struct sUnk0055d5c0*) b;

	FUN_0041c050(b);
	return 1;
}
