#include <math.h>
#include <string.h>

#include "Common/Z20DSP/c_hdrs/GameLoop.h"
#include "Common/Z20DSP/c_hdrs/unk0066e6a0.h"
#include "Common/Z20DSP/c_hdrs/whirlwnd.h"
#include "Collision.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00411490.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00881b60.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z20DSP\\c_src\\whirlwnd.c"

struct sUnk0041af55 g_unk0x008f9da8 = {FUN_00671930, FUN_00671c65, 0, FUN_00671c7f, FUN_00671ce0, FUN_00671cbb};

// Evidence: the first factor is loaded before the second, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x00671930
int FUN_00671930(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00671930* pThis = (struct sUnk00671930*) b;
	struct sUnk00401b8e* pPlayer = &g_unk0x00975e44[38];
	float angle = pThis->unk0x38;
	int caught;
	float turn;
	float dx;
	struct Vector3 pos;
	struct Vector3 vector;
	float ang;
	float dz;
	float dist;
	float zz;
	int textLen;

	turn = angle + angle;
	turn += turn;
	pos.x = (float) ((pThis->unk0x20) * cos(turn)) + pThis->unk0x28.x;
	pos.z = (float) ((pThis->unk0x20) * sin(angle)) + pThis->unk0x28.z;
	FUN_00429580(&g_unk0x00975e44[3]);
	COPY_POSITION(vector, a);
	pos.y = vector.y;
	pos.y = FUN_00881b65(&pos, 4.0f, &a->unk0x64);
	FUN_00429580(0);
	ang = angle * 64.0f;
	FUN_004221e4(&a->unk0x0c, 0.0f, ang, 0.0f, pos.x, pos.y, pos.z);
	angle += pThis->unk0x24;
	pThis->unk0x38 = angle;
	dx = pPlayer->unk0x0c.x - pos.x;
	dz = pPlayer->unk0x0c.z - pos.z;
	dist = dx * dx;
	zz = dz * dz;
	dist = dist + zz;
	FUN_00429ff0(g_unk0x05d4dda8, &a->unk0x0c.x);
	caught = FUN_00411495(257);
	if (!caught) {
		float range = pThis->unk0x18;

		dx *= 0.125f;
		dz *= 0.125f;
		if (-range < dx && dx < range && -range < dz && dz < range) {
			float inner = pThis->unk0x14;

			dist = dx * dx + dz * dz;
			FUN_0042a1a0(g_unk0x05d4ddc8);
			if (inner * inner > dist) {
				FUN_004114b7(257, 1);
				pThis->unk0x34 = 1;
				FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS10", &textLen);
				FUN_0041dd01(textLen, -1);
			}
			else if (!pThis->unk0x34 && range * range > dist) {
				struct Vector3* pPos = &pPlayer->unk0x0c.position;
				float force;

				dist = FUN_004209e7(dist);
				force = (range - dist) / range;
				force = (pThis->unk0x1c) * force;
				dx /= dist;
				dz /= dist;
				dx *= force;
				dz *= force;
				g_unk0x05d4dd18.x += -dx;
				g_unk0x05d4dd18.z += -dz;
			}
		}
		else
			FUN_0042a1b0(g_unk0x05d4ddc8);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00671c65
int FUN_00671c65(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00671930* pThis = (struct sUnk00671930*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00671c7f
int FUN_00671c7f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00671930* pThis = (struct sUnk00671930*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00671cbb
int FUN_00671cbb(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00671930* pThis = (struct sUnk00671930*) a;

	*b = &pThis->unk0x34;
	return SAVED_SIZE(struct sUnk00671930, unk0x34);
}

// FUNCTION: ISLAND2 0x00671ce0
int FUN_00671ce0(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00671930* pThis = (struct sUnk00671930*) a;

	memcpy(&pThis->unk0x34, b, SAVED_SIZE(struct sUnk00671930, unk0x34));
	return 1;
}

// Unused space: one word that is not used, between pData and pThis.
// FUNCTION: ISLAND2 0x00671d19
struct sUnk0041abfe* FUN_00671d19(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00671d19* pData = (struct sUnk00671d19*) b;
	float angle;
	struct sUnk00671930* pThis;

	if (!c) {
		pThis = (struct sUnk00671930*) FUN_0041c028(sizeof(struct sUnk00671930), 1, FILE_NAME, 290);
		pThis->unk0x00.unk0x04 = &g_unk0x008f9da8;
		pThis->unk0x00.unk0x00 = d;
		pThis->unk0x00.unk0x0c = e;
		pThis->unk0x00.unk0x0e = f;
		COPY_POSITION(pThis->unk0x28, a);
		pThis->unk0x20 = pData->unk0x00;
		pThis->unk0x24 = pData->unk0x04;
		pThis->unk0x14 = 0.75f;
		pThis->unk0x18 = 3.5f;
		pThis->unk0x1c = 0.08f;
	}
	else
		pThis = (struct sUnk00671930*) c;
	pThis->unk0x38 = 0.0f;
	pThis->unk0x34 = 0;
	return &pThis->unk0x00;
}
