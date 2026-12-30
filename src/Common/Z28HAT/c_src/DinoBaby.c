#include <math.h>
#include <string.h>

#include "FileLayout.h"
#include "notset.h"
#include "Collision.h"
#include "Common/Z28HAT/c_hdrs/DinoBaby.h"
#include "Common/Z28HAT/c_hdrs/Fireball.h"
#include "Common/Z28HAT/c_hdrs/GameLoop.h"
#include "Common/Z28HAT/c_hdrs/unk0055a600.h"
#include "Common/Z28HAT/c_hdrs/unk0055a6a0.h"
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
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00881810.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z28HAT\\c_src\\DinoBaby.c"

float g_unk0x008ce49c = 24.0f;
float g_unk0x008ce4a0 = 2.4f;
float g_unk0x008ce4c4 = 5000.0f;
int g_unk0x008ce4c8 = 40;
struct sUnk0041af55 g_unk0x008ce7b8 = {FUN_0055c9a4, FUN_0055d325, FUN_0055d581, FUN_0055d33f, FUN_0055d3a0, FUN_0055d37b};

// Would wait and then turn the camera to the winch and back to the balloon, but the loop never ends. Nothing calls it.
// FUNCTION: ISLAND2 0x0055c6d0
void FUN_0055c6d0(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055c7a8* pThis = (struct sUnk0055c7a8*) b;
	unsigned char found;
	char bMoved;
	char bHit;
	char side;
	char started;
	struct Vector3 winch;

	found = 0;
	bMoved = 0;
	bHit = 0;
	side = 0;
	started = 0;
	while (!found) {
	}
	COPY_VECTOR(winch, g_unk0x00975e44[65].unk0x0c);
	g_unk0x009ccb08 = &g_unk0x00975e44[65].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	g_unk0x009ccb08 = &g_unk0x00975e44[153].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
}

// Blinks and then disappears.
// FUNCTION: ISLAND2 0x0055c7a8
void FUN_0055c7a8(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055c7a8* pThis = (struct sUnk0055c7a8*) b;
	float time;
	int ticks;

	time = PER_FRAME(1.0f);
	pThis->unk0x54 -= time;
	if (pThis->unk0x54 < 0.0f) {
		a->unk0x60 = 0;
		pThis->unk0x3e = 4;
	}
	else if (pThis->unk0x54 < 0.2f)
		a->unk0x60 |= 2;
	else {
		ticks = (int) pThis->unk0x54;
		if (ticks & 2)
			a->unk0x60 |= 2;
		else
			a->unk0x60 &= ~2;
	}
}

// Counts a baby that is on the ground. It gives points near its goal.
// FUNCTION: ISLAND2 0x0055c872
void FUN_0055c872(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055c7a8* pThis = (struct sUnk0055c7a8*) b;
	struct Vector3 there;
	struct Vector3 here;

	COPY_VECTOR(there, g_unk0x00975e44[6].unk0x0c);
	COPY_POSITION(here, a);
	if (FABS(here.x - there.x) <= g_unk0x008ce4c8 && FABS(here.z - there.z) <= g_unk0x008ce4c8) {
		if (!pThis->unk0x40) {
			g_unk0x05d4d22c++;
			g_unk0x05d4d230 += 300;
			pThis->unk0x40 = 1;
		}
	}
	else if (!pThis->unk0x40) {
		g_unk0x05d4d22c++;
		pThis->unk0x40 = 1;
	}
	FUN_0055c7a8(a, b);
}

// FUNCTION: ISLAND2 0x0055c9a4
int FUN_0055c9a4(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0055c7a8* pThis = (struct sUnk0055c7a8*) b;
	unsigned int kind;
	struct Vector3 pos;
	float distZ;
	float distY;
	float distX;
	float ground;
	unsigned char isOutside;
	struct Vector3 balloon;
	float above = UNSET_FLOAT;
	unsigned char length;
	float edge;
	struct Vector3 winch;
	struct Vector3 front;
	struct Vector3 curPos;
	struct Vector3 mother;

	pos.x = 0.0f;
	pos.y = 0.0f;
	pos.z = 0.0f;
	isOutside = 0;
	pThis->unk0x4c = g_unk0x008a0850 * 0.4;
	COPY_POSITION(curPos, a);
	COPY_VECTOR(balloon, g_unk0x00975e44[153].unk0x0c);
	pThis->unk0x44 = balloon.x * balloon.x + balloon.y * balloon.y + balloon.z * balloon.z;
	COPY_VECTOR(winch, g_unk0x00975e44[65].unk0x0c);
	distX = FABS(g_unk0x05d4d1f8.x - winch.x);
	distZ = FABS(g_unk0x05d4d1f8.z - winch.z);
	edge = 6.4f;
	distY = FABS(g_unk0x05d4d1f8.y - winch.y);
	kind = *(int*) a->unk0x00;
	switch (kind) {
	case '1XER':
		above = pThis->unk0x28;
		FUN_00429ff0(g_unk0x05d4d2b8, &curPos.x);
		break;
	case '2XER':
		above = pThis->unk0x28 + pThis->unk0x20;
		break;
	case '3XER':
		length = (int) pThis->unk0x20;
		length = length + length;
		above = length + pThis->unk0x28;
		break;
	case '4XER':
		length = (int) pThis->unk0x20;
		length = length + length + length;
		above = length + pThis->unk0x28;
		break;
	case '5XER':
		length = (int) (pThis->unk0x20 * 4.0f);
		above = length + pThis->unk0x28;
		break;
	}
	switch (pThis->unk0x3e) {
	case 0:
		g_unk0x00975e44[65].unk0x58 = pThis->unk0x48;
		pThis->unk0x50 = 0;
		if (distX <= edge && distZ <= edge && distY <= pThis->unk0x20) {
			if (pThis->unk0x3e != 1) {
				pThis->unk0x42 = 0;
				pThis->unk0x3e = 1;
				if (!strncmp((char*) a, "REX1", 4)) {
					FUN_00421c4d(g_unk0x05d4d250, "ADSGMC15", &g_unk0x05d4d1ec);
					FUN_00421c4d(g_unk0x05d4d250, "ADSGMC16", &g_unk0x05d4d1e8);
					FUN_0041dd01(g_unk0x05d4d1ec, g_unk0x05d4d1e8);
				}
			}
			if (FUN_00411495(250) == 1)
				FUN_004114b7(250, 3);
		}
		else {
			COPY_POSITION(curPos, a);
			COPY_ROW(front, a->unk0x0c, 2);
			FUN_00881810(&front);
			front.x = SCALED(pThis->unk0x4c, front.x);
			front.y = SCALED(pThis->unk0x4c, front.y);
			front.z = SCALED(pThis->unk0x4c, front.z);
			curPos.x += front.x;
			curPos.y += front.y;
			curPos.z += front.z;
			if (g_unk0x05d4d1f8.x - edge > curPos.x) {
				curPos.x = g_unk0x05d4d1f8.x - edge;
				isOutside = 1;
			}
			if (g_unk0x05d4d1f8.x + edge < curPos.x) {
				curPos.x = g_unk0x05d4d1f8.x + edge;
				isOutside = 1;
			}
			if (g_unk0x05d4d1f8.z - edge > curPos.z) {
				curPos.z = g_unk0x05d4d1f8.z - edge;
				isOutside = 1;
			}
			if (g_unk0x05d4d1f8.z + edge < curPos.z) {
				curPos.z = g_unk0x05d4d1f8.z + edge;
				isOutside = 1;
			}
			if (isOutside) {
				a->unk0x50 += FUN_004209ae(PI);
				FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
			}
		}
		COPY_VECTOR(a->unk0x0c, curPos);
		break;
	case 1:
		FUN_00429ff0(g_unk0x05d4d2b8, &curPos.x);
		pThis->unk0x42 = 0;
		curPos.x = winch.x;
		curPos.z = winch.z;
		curPos.y = FABS(winch.y - above);
		COPY_VECTOR(a->unk0x0c, curPos);
		g_unk0x05d4d224 = 1;
		COPY_VECTOR(mother, g_unk0x00975e44[8].unk0x0c);
		distX = FABS(curPos.x - mother.x);
		distZ = FABS(curPos.z - mother.z);
		if (distX <= g_unk0x008ce49c && distZ <= g_unk0x008ce49c)
			FUN_004114b7(251, 6);
		distX = FABS(curPos.x - pThis->unk0x2c.x);
		distZ = FABS(curPos.z - pThis->unk0x2c.z);
		if (g_unk0x00975e80 & 0x40 && pThis->unk0x44 > g_unk0x008ce4c4)
			pThis->unk0x3e = 2;
		pThis->unk0x48 = g_unk0x00975e44[65].unk0x58;
		g_unk0x00975e44[65].unk0x58 = NOT_SET;
		if (g_unk0x05d4d236) {
			pThis->unk0x3e = 2;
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
		g_unk0x00975e44[65].unk0x58 = pThis->unk0x48;
		curPos.y -= PER_FRAME(g_unk0x008ce4a0);
		COPY_VECTOR(a->unk0x0c, curPos);
		distX = FABS(curPos.x - pThis->unk0x14.x);
		distZ = FABS(curPos.z - pThis->unk0x14.z);
		info.unk0x10 = 3;
		info.unk0x18 = 0.08f;
		info.unk0x14 = 0.8f;
		info.unk0x0c = &hitPos;
		info.unk0x08 = &wallNormal;
		down.x = down.z = 0.0f;
		down.y = -1000.0f;
		info.unk0x04 = &down;
		curPos.y += 4.0f;
		info.unk0x00 = &curPos;
		if (FUN_00428ab0(&g_unk0x00975e44[1], &info, 0))
			ground = hitPos.y;
		else
			ground = 1e+38f;
		if (a->unk0x0c.y <= ground) {
			a->unk0x0c.y = ground;
			FUN_0042a1a0(g_unk0x05d4d2d4);
			pThis->unk0x3e = 3;
		}
		break;
	}
	case 3:
		FUN_0042a0b0(g_unk0x05d4d2b8);
		pThis->unk0x42 = 1;
		COPY_POSITION(curPos, a);
		COPY_ROW(front, a->unk0x0c, 2);
		FUN_00881810(&front);
		front.x = SCALED(pThis->unk0x4c, front.x);
		front.y = SCALED(pThis->unk0x4c, front.y);
		front.z = SCALED(pThis->unk0x4c, front.z);
		curPos.x += front.x;
		curPos.y += front.y;
		curPos.z += front.z;
		COPY_VECTOR(a->unk0x0c, curPos);
		FUN_0055c872(a, b);
		g_unk0x05d4d224 = 0;
		FUN_00420610(0, 0, 0);
		break;
	}
	if (pThis->unk0x42)
		pThis->unk0x3f = FUN_0042336a(a->unk0x08, 1.0f);
	else
		FUN_004232a3(a->unk0x08, 1, 0.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x0055d325
int FUN_0055d325(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055c7a8* pThis = (struct sUnk0055c7a8*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0055d33f
int FUN_0055d33f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0055c7a8* pThis = (struct sUnk0055c7a8*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved0055c7a8[] = {
	FILE_PART(0x3c, struct sUnk0055c7a8, unk0x3c),
	FILE_POINTER(0x48, struct sUnk0055c7a8, unk0x48)
};

// FUNCTION: ISLAND2 0x0055d37b
int FUN_0055d37b(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0055c7a8* pThis = (struct sUnk0055c7a8*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x58, saved0055c7a8, PART_COUNT(saved0055c7a8));
}

// FUNCTION: ISLAND2 0x0055d3a0
int FUN_0055d3a0(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0055c7a8* pThis = (struct sUnk0055c7a8*) a;

	LoadLayout(pThis, b, 0x58, saved0055c7a8, PART_COUNT(saved0055c7a8));
	return 1;
}

// FUNCTION: ISLAND2 0x0055d3d9
struct sUnk0041abfe* FUN_0055d3d9(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0055d3d9* pData = (struct sUnk0055d3d9*) b;
	struct sUnk0055c7a8* pThis;

	if (!c) {
		pThis = (struct sUnk0055c7a8*) FUN_0041c028(sizeof(struct sUnk0055c7a8), 1, FILE_NAME, 649);
		pThis->unk0x00.unk0x04 = &g_unk0x008ce7b8;
	}
	else
		pThis = (struct sUnk0055c7a8*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x24 = pData->unk0x00;
	pThis->unk0x20 = pData->unk0x04;
	pThis->unk0x28 = pData->unk0x08;
	pThis->unk0x40 = 0;
	COPY_POSITION(pThis->unk0x14, a);
	pThis->unk0x3c = 0;
	pThis->unk0x3d = 0;
	pThis->unk0x3e = 0;
	pThis->unk0x40 = 0;
	pThis->unk0x41 = 0;
	COPY_VECTOR(pThis->unk0x2c, g_unk0x00975e44[6].unk0x0c);
	pThis->unk0x38 = 16.0f;
	pThis->unk0x48 = g_unk0x00975e44[65].unk0x58;
	pThis->unk0x42 = 1;
	a->unk0x50 += FUN_004209ae(PI);
	FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	FUN_004232a3(a->unk0x08, 1, 0.0f);
	pThis->unk0x54 = 75.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0055d581
int FUN_0055d581(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055c7a8* pThis = (struct sUnk0055c7a8*) b;

	FUN_0041c050(b);
	return 1;
}
