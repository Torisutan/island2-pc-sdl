#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z28HAT/c_hdrs/GameLoop.h"
#include "Common/Z28HAT/c_hdrs/Sandbag.h"
#include "Common/Z28HAT/c_hdrs/unk0055a600.h"
#include "Common/Z28HAT/c_hdrs/unk0055b600.h"
#include "Common/Z28HAT/c_hdrs/unk0055b6b0.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z28HAT\\c_src\\Sandbag.c"

float g_unk0x008ce490 = 1.6f;
float g_unk0x008ce498 = 8.0f;
struct sUnk0041af55 g_unk0x008ce6e0 = {FUN_0055bbc0, FUN_0055bf62, FUN_0055c097, FUN_0055bf7c, FUN_0055bfdd, FUN_0055bfb8};

// FUNCTION: ISLAND2 0x0055bbc0
int FUN_0055bbc0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct Matrix4 rot;  // inner
	struct sUnk0055bbc0* pThis = (struct sUnk0055bbc0*) b;
	float distZ;
	struct Vector3 dir;
	float distX;
	struct sUnk00401b8e* bHit;
	struct Matrix4* pMatrix;
	int joint;
	struct Vector3 down;
	struct Vector3 position;
	struct Vector3 vHit;
	struct Vector3 dinoPos;
	struct Vector3 vNormal;

	down.x = 0.0f;
	down.y = 0.0f;
	down.z = 0.0f;
	joint = 14;
	COPY_POSITION(position, a);
	pMatrix = FUN_00423858(g_unk0x00975e44[8].unk0x08, joint);
	FUN_004225e5(&rot, &g_unk0x00975e44[8].unk0x0c, pMatrix);
	COPY_VECTOR(dinoPos, rot);
	distX = FABS(position.x - dinoPos.x);
	distZ = FABS(position.z - dinoPos.z);
	down.y = PER_FRAME(g_unk0x008ce490);
	if (g_unk0x05d4d24d && g_unk0x00975e80 & 0x40 && FUN_00411495(251) != 1) {
		pThis->unk0x18 = 1;
		FUN_004232a3(g_unk0x00975e44[151].unk0x08, 117, 0.0f);
		FUN_004114b7(250, 2);
	}
	if (!pThis->unk0x18) {
		a->unk0x60 &= ~2;
		COPY_VECTOR(position, g_unk0x00975e44[151].unk0x0c);
		FUN_0042a1b0(g_unk0x05d4d288);
		FUN_004232a3(g_unk0x00975e44[151].unk0x08, 116, 0.0f);
	}
	else {
		a->unk0x60 |= 2;
		FUN_0042a1a0(g_unk0x05d4d288);
		bHit = FUN_00428210(a, &position, &down, &vNormal, &vHit, 1, 16.0f, 0.0f);
		if (bHit && strncmp((char*) bHit, "HOTB", 4) && strncmp((char*) bHit, "WNCH", 4) && strncmp((char*) bHit, "SDB", 3)) {
			int distSq;

			dir.x = dinoPos.x - position.x;
			dir.y = dinoPos.y - position.y;
			dir.z = dinoPos.z - position.z;
			dir.y = 0.0f;
			distSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
			if (distSq <= g_unk0x008ce498 * g_unk0x008ce498) {
				FUN_0042a1b0(g_unk0x05d4d288);
				FUN_004114b7(251, 3);
				if (g_unk0x05d4d22c >= g_unk0x008ce4a4) {
					g_unk0x05d4d230 += 500;
					if (g_unk0x05d4d230 > 10000)
						g_unk0x05d4d230 = 10000;
				}
			}
			else {
				FUN_0042a1b0(g_unk0x05d4d288);
				FUN_0042a1a0(g_unk0x05d4d2dc);
				if (g_unk0x05d4d22c >= g_unk0x008ce4a4)
					g_unk0x05d4d230 -= 100;
			}
			pThis->unk0x18 = 0;
		}
		else
			position.y -= PER_FRAME(g_unk0x008ce490);
	}
	COPY_VECTOR(a->unk0x0c, position);
	return 1;
}

// FUNCTION: ISLAND2 0x0055bf62
int FUN_0055bf62(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055bbc0* pThis = (struct sUnk0055bbc0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0055bf7c
int FUN_0055bf7c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0055bbc0* pThis = (struct sUnk0055bbc0*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0055bfb8
int FUN_0055bfb8(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0055bbc0* pThis = (struct sUnk0055bbc0*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x28, 0x18);
}

// FUNCTION: ISLAND2 0x0055bfdd
int FUN_0055bfdd(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0055bbc0* pThis = (struct sUnk0055bbc0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x28, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0055c016
struct sUnk0041abfe* FUN_0055c016(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0055bbc0* pThis;

	if (!c) {
		pThis = (struct sUnk0055bbc0*) FUN_0041c028(sizeof(struct sUnk0055bbc0), 1, FILE_NAME, 352);
		pThis->unk0x00.unk0x04 = &g_unk0x008ce6e0;
	}
	else
		pThis = (struct sUnk0055bbc0*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0055c097
int FUN_0055c097(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055bbc0* pThis = (struct sUnk0055bbc0*) b;

	FUN_0041c050(b);
	return 1;
}
