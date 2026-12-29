#include <math.h>
#include <string.h>

#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGBoat.h"
#include "SGVehic.h"
#include "seabed.h"
#include "sgswim.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "Collision.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk0087ea40.h"
#include "Common/CSM/c_hdrs/Manager.h"
#include "Common/CSM/c_hdrs/unk00440fe0.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"
#include "Common/Z02LGI/c_hdrs/unk00452a50.h"
#include "vectormaths.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\SGBoat.c"

// Turns an actor as another one.
#define COPY_ANGLES(to, from) (*(struct Vector3*) &(to)->unk0x4c = *(struct Vector3*) &(from)->unk0x4c)

struct sUnk0041af55 g_unk0x00974df0 = {FUN_00879e62, FUN_0087ac09, FUN_0087b6c7, FUN_0087b119, FUN_0087b2ce, FUN_0087b241};
// The highest and the lowest frequency of the sound of each boat, and how fast it changes.
// GLOBAL: ISLAND2 0x00974e08
float g_unk0x00974e08 = 11443.0f;
// GLOBAL: ISLAND2 0x00974e0c
float g_unk0x00974e0c = 9966.0f;
// GLOBAL: ISLAND2 0x00974e10
float g_unk0x00974e10 = 36.0f;
// GLOBAL: ISLAND2 0x00974e14
float g_unk0x00974e14 = 11500.0f;
// GLOBAL: ISLAND2 0x00974e18
float g_unk0x00974e18 = 10738.0f;
// GLOBAL: ISLAND2 0x00974e1c
float g_unk0x00974e1c = 25.0f;
// GLOBAL: ISLAND2 0x00974e20
float g_unk0x00974e20 = 12237.0f;
// GLOBAL: ISLAND2 0x00974e24
float g_unk0x00974e24 = 10253.0f;
// GLOBAL: ISLAND2 0x00974e28
float g_unk0x00974e28 = 66.0f;
// GLOBAL: ISLAND2 0x00974e2c
float g_unk0x00974e2c = 0.25f;

int g_unk0x05de1e9c;
int g_unk0x05de1ea0;
short g_unk0x05de1ea4[5];
int g_unk0x05de1eb0;
unsigned char g_unk0x05de1eb4[5];
unsigned char g_unk0x05de1eb9;
int g_unk0x05de1ebc;
short g_unk0x05de1ec0[5];
short g_unk0x05de1eca;
int g_unk0x05de1ecc[5];
int g_unk0x05de1ee0;

// Lets a frequency swing.
// FUNCTION: ISLAND2 0x00879ab0
float FUN_00879ab0(float a, struct sUnk0041abfe* b)
{
	struct sUnk00879e62* pThis = (struct sUnk00879e62*) b;
	float res;
	float amount;

	amount = a * 0.05;
	res = (float) (sin(pThis->unk0x38.unk0x08) * amount) + a;
	pThis->unk0x38.unk0x08 += (float) PER_FRAME(0.05);
	if (pThis->unk0x38.unk0x08 >= 360.0f)
		pThis->unk0x38.unk0x08 = 0.0f;
	return res;
}

// The sound of the speedboat.
// FUNCTION: ISLAND2 0x00879b26
void FUN_00879b26(struct sUnk0041abfe* a)
{
	struct sUnk00879e62* pThis = (struct sUnk00879e62*) a;
	float freq;

	if (g_unk0x00975e7c & 0xa3) {
		if (pThis->unk0x38.unk0x0c < g_unk0x00974e08) {
			pThis->unk0x38.unk0x0c += PER_FRAME(g_unk0x00974e10);
			FUN_0042a200(g_unk0x05de1eb0, (int) pThis->unk0x38.unk0x0c);
		}
		else {
			freq = FUN_00879ab0(g_unk0x00974e08, a);
			FUN_0042a200(g_unk0x05de1eb0, (int) freq);
		}
	}
	else {
		if (pThis->unk0x38.unk0x0c > g_unk0x00974e0c) {
			pThis->unk0x38.unk0x0c -= PER_FRAME(g_unk0x00974e10);
			FUN_0042a200(g_unk0x05de1eb0, (int) pThis->unk0x38.unk0x0c);
		}
		else {
			freq = FUN_00879ab0(g_unk0x00974e0c, a);
			FUN_0042a200(g_unk0x05de1eb0, (int) freq);
		}
	}
	FUN_0042a1a0(g_unk0x05de1eb0);
}

// The sound of the jet ski.
// FUNCTION: ISLAND2 0x00879c3a
void FUN_00879c3a(struct sUnk0041abfe* a)
{
	struct sUnk00879e62* pThis = (struct sUnk00879e62*) a;
	float freq;

	if (g_unk0x00975e7c & 0xa3) {
		if (pThis->unk0x38.unk0x0c < g_unk0x00974e20) {
			pThis->unk0x38.unk0x0c += PER_FRAME(g_unk0x00974e28);
			FUN_0042a200(g_unk0x05de1ebc, (int) pThis->unk0x38.unk0x0c);
		}
		else {
			freq = FUN_00879ab0(g_unk0x00974e20, a);
			FUN_0042a200(g_unk0x05de1ebc, (int) freq);
		}
	}
	else {
		if (pThis->unk0x38.unk0x0c > g_unk0x00974e24) {
			pThis->unk0x38.unk0x0c -= PER_FRAME(g_unk0x00974e28);
			FUN_0042a200(g_unk0x05de1ebc, (int) pThis->unk0x38.unk0x0c);
		}
		else {
			freq = FUN_00879ab0(g_unk0x00974e24, a);
			FUN_0042a200(g_unk0x05de1ebc, (int) freq);
		}
	}
	FUN_0042a1a0(g_unk0x05de1ebc);
}

// The sound of the dinghy.
// FUNCTION: ISLAND2 0x00879d4e
void FUN_00879d4e(struct sUnk0041abfe* a)
{
	struct sUnk00879e62* pThis = (struct sUnk00879e62*) a;
	float freq;

	if (g_unk0x00975e7c & 0xa3) {
		if (pThis->unk0x38.unk0x0c < g_unk0x00974e14) {
			pThis->unk0x38.unk0x0c += PER_FRAME(g_unk0x00974e1c);
			FUN_0042a200(g_unk0x05de1e9c, (int) pThis->unk0x38.unk0x0c);
		}
		else {
			freq = FUN_00879ab0(g_unk0x00974e14, a);
			FUN_0042a200(g_unk0x05de1ebc, (int) freq);
		}
	}
	else {
		if (pThis->unk0x38.unk0x0c > g_unk0x00974e18) {
			pThis->unk0x38.unk0x0c -= PER_FRAME(g_unk0x00974e1c);
			FUN_0042a200(g_unk0x05de1e9c, (int) pThis->unk0x38.unk0x0c);
		}
		else {
			freq = FUN_00879ab0(g_unk0x00974e18, a);
			FUN_0042a200(g_unk0x05de1e9c, (int) freq);
		}
	}
	FUN_0042a1a0(g_unk0x05de1e9c);
}

// Unused space: 40 bytes, here drift, accel1, lean and friction1.
// FUNCTION: ISLAND2 0x00879e62
int FUN_00879e62(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0044406e* theHero;
	struct sUnk00879e62* pThis;
	struct Vector3 drift;
	float theLift;
	float ang;
	struct Vector3 posVec;
	struct Vector3 accel1;
	struct Vector3 right;
	float curTurn;
	float thrust;
	float lean;
	struct Vector3 forward;

	pThis = (struct sUnk00879e62*) b;
	curTurn = 0.0f;
	thrust = 0.0f;
	theLift = 0.0f;
	theHero = g_unk0x009ccb00->unk0x5c;
	if (!(theHero->unk0x0c & 2))
		return 0;
	if (!d) {
		if (FUN_00441102())
			return 0;
		if (g_unk0x05de1e80 == a || (!d && g_unk0x00975e80 & 16 && a->unk0x60 & 2 && ((FUN_00411495(94) & 511) | 2) & 3 && c->unk0x18 < g_unk0x00974cf8 && c->unk0x18 > 0.0f)) {
			g_unk0x05de1ee0 = 1;
			g_unk0x05de1e80 = a;
			g_unk0x00974cf8 = c->unk0x18;
			return 1;
		}
		FUN_00433730(pThis->unk0x28, 1, 1, 1);
		if (pThis->unk0x18) {
			if (a->unk0x60 & 2)
				pThis->unk0x18->unk0x60 |= 2;
			else
				pThis->unk0x18->unk0x60 &= ~2;
			FUN_004221e4(&pThis->unk0x18->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
			COPY_ANGLES(pThis->unk0x18, a);
		}
		if (c->unk0x18 < g_unk0x00974cf8 && a->unk0x60 & 2)
			FUN_0041153b(12, 8);
		return 0;
	}
	COPY_POSITION(posVec, a);
	COPY_ROW(forward, a->unk0x0c, 2);
	COPY_ROW(right, a->unk0x0c, 0);
	posVec.y -= (float) (sin(-a->unk0x4c) * pThis->unk0x38.unk0x14);
	forward.y = 0.0f;
	ang = a->unk0x50;
	if (pThis->unk0x38.unk0x00 == 1) {
		int k;
		float curDist;
		struct Vector3 diffVec;
		struct Vector3 locVec;

		for (k = 0; k < g_unk0x05de1eb9; k++) {
			if (g_unk0x05de1ecc[k])
				continue;
			FUN_004478a9(g_unk0x05de1eb4[k], g_unk0x05de1ea4[k], &locVec);
			diffVec.x = locVec.x - posVec.x;
			diffVec.y = locVec.y - posVec.y;
			diffVec.z = locVec.z - posVec.z;
			if (FUN_00452a50(diffVec.x) > 24.0f || FUN_00452a50(diffVec.z) > 24.0f)
				continue;
			curDist = diffVec.x * diffVec.x + diffVec.z * diffVec.z;
			if (curDist < 576.0f) {
				FUN_0041153b(12, 128);
				break;
			}
		}
		if (a->unk0x00[0] == 'S')
			FUN_00879b26(b);
		else if (a->unk0x00[0] == 'J')
			FUN_00879c3a(b);
		else if (a->unk0x00[0] == 'D')
			FUN_00879d4e(b);
		if (g_unk0x00975e80 & 16)
			pThis->unk0x38.unk0x00 = 2;
		else {
			if (g_unk0x00975e7c & 128 && !(g_unk0x00975e7c & 32))
				g_unk0x00975e88.unk0x08 = -127;
			else if (g_unk0x00975e7c & 32 && !(g_unk0x00975e7c & 128))
				g_unk0x00975e88.unk0x08 = 127;
			if (g_unk0x00975e7c & 1 && !(g_unk0x00975e7c & 2))
				g_unk0x00975e88.unk0x04 = -127;
			else if (g_unk0x00975e7c & 2 && !(g_unk0x00975e7c & 1))
				g_unk0x00975e88.unk0x04 = 127;
			curTurn = g_unk0x00975e88.unk0x04 / 127.0f;
			thrust = -g_unk0x00975e88.unk0x08 / 127.0f;
			if (FUN_00452a50(curTurn) < 0.2f)
				curTurn = 0.0f;
			if (FUN_00452a50(thrust) < 0.2f)
				thrust = 0.0f;
		}
	}
	else if (pThis->unk0x38.unk0x00 == 0) {
		if (pThis->unk0x38.unk0x02 >= 0)
			g_unk0x05de1ecc[pThis->unk0x38.unk0x02] = 0;
		pThis->unk0x38.unk0x00 = 1;
	}
	else if (pThis->unk0x38.unk0x00 == 2) {
		int found;
		int k;
		float curNearest;
		float curDist;
		struct Vector3 diffVec;
		struct Vector3 locVec;

		found = -1;
		curNearest = 576.0f;
		for (k = 0; k < g_unk0x05de1eb9; k++) {
			if (g_unk0x05de1ecc[k])
				continue;
			FUN_004478a9(g_unk0x05de1eb4[k], g_unk0x05de1ea4[k], &locVec);
			diffVec.x = locVec.x - posVec.x;
			diffVec.y = locVec.y - posVec.y;
			diffVec.z = locVec.z - posVec.z;
			if (FUN_00452a50(diffVec.x) > 24.0f || FUN_00452a50(diffVec.z) > 24.0f)
				continue;
			curDist = diffVec.x * diffVec.x + diffVec.z * diffVec.z;
			if (curDist < curNearest) {
				curNearest = curDist;
				found = k;
			}
		}
		if (found >= 0) {
			FUN_004478a9(g_unk0x05de1eb4[found], g_unk0x05de1ea4[found], &locVec);
			diffVec.x = locVec.x - posVec.x;
			diffVec.y = locVec.y - posVec.y;
			diffVec.z = locVec.z - posVec.z;
			curDist = diffVec.x * diffVec.x + diffVec.z * diffVec.z;
			if (curDist > 0.64f) {
				posVec.x += PER_FRAME(diffVec.x * 0.125f);
				posVec.z += PER_FRAME(diffVec.z * 0.125f);
				pThis->unk0x38.unk0x04 = 0.0f;
			}
			else {
				struct Vector3 place;

				pThis->unk0x38.unk0x04 = 0.0f;
				pThis->unk0x38.unk0x00 = 0;
				FUN_004478a9(g_unk0x05de1eb4[found], g_unk0x05de1ec0[found], &place);
				g_unk0x009ccb00->unk0x0c.y = place.y;
				g_unk0x009ccb00->unk0x0c.x = place.x;
				g_unk0x009ccb00->unk0x0c.z = place.z;
				FUN_0041158c(94, 511);
				FUN_004114b7(94, 1);
				FUN_004114b7(pThis->unk0x00.unk0x00, 0);
				FUN_004232a3(g_unk0x009ccb00->unk0x08, 27, 0.0f);
				g_unk0x009749b8 = 27;
				g_unk0x05de1e80 = NULL;
				FUN_004114b7(197, 4);
				pThis->unk0x38.unk0x02 = found;
				g_unk0x05de1ecc[found] = 1;
				FUN_0042a1b0(g_unk0x05de1ebc);
				FUN_0042a1b0(g_unk0x05de1e9c);
				FUN_0042a1b0(g_unk0x05de1eb0);
			}
		}
		else
			pThis->unk0x38.unk0x00 = 1;
	}
	pThis->unk0x38.unk0x10 += PER_FRAME((curTurn - pThis->unk0x38.unk0x10) * 0.125f);
	curTurn = pThis->unk0x38.unk0x10;
	ang += PER_FRAME(((float) (pThis->unk0x38.unk0x04 * (1.0 / 2.56)) + (pThis->unk0x38.unk0x04 >= 0.0f ? 0.5f : 0.0f)) * (float) (curTurn * (PI * 0.02)));
	if (pThis->unk0x38.unk0x04 > 0.0f)
		a->unk0x4c = -(pThis->unk0x38.unk0x04 * (PI * 0.056 / 2.56));
	else
		a->unk0x4c = 0.0f;
	a->unk0x54 = -((float) (pThis->unk0x38.unk0x04 * (1.0 / 2.56)) * (float) (curTurn * (PI * 0.14)));
	if (thrust >= 0.0f)
		pThis->unk0x38.unk0x04 += PER_FRAME(thrust * 0.12f);
	else
		pThis->unk0x38.unk0x04 += PER_FRAME(thrust * 0.064f);
	pThis->unk0x38.unk0x04 -= PER_FRAME(pThis->unk0x38.unk0x04 * 0.03f);
	{
		struct Vector3 along;
		struct Vector3 up;
		struct Vector3 normVec;
		struct Vector3 hitPos;
		struct Vector3 tmpBottom;
		struct Vector3 start1;
		struct sUnk00401b8e* hitFront;
		struct sUnk00401b8e* hitDown;
		struct Vector3 velocityVec;
		struct Vector3 friction1;
		struct Vector3 oldPos1;

		oldPos1 = posVec;
		MULTIPLY_VECTOR(velocityVec, forward, pThis->unk0x38.unk0x04);
		posVec.x += PER_FRAME(velocityVec.x);
		posVec.z += PER_FRAME(velocityVec.z);
		up.x = 0.0f;
		up.y = 8.0f;
		up.z = 0.0f;
		along.y = 0.0f;
		along.x = PER_FRAME(velocityVec.x);
		along.z = PER_FRAME(velocityVec.z);
		start1 = oldPos1;
		start1.y = g_unk0x05de1ca0 + 2.8f;
		hitFront = FUN_00428210(a, &start1, &along, &normVec, &hitPos, 3, 0.8f, 2.0f);
		tmpBottom = posVec;
		tmpBottom.y = g_unk0x05de1ca0;
		hitDown = FUN_00428210(a, &tmpBottom, &up, &normVec, &hitPos, 3, 0.8f, 2.0f);
		if (hitFront || hitDown) {
			posVec = oldPos1;
			velocityVec.x = 0.0f;
			velocityVec.y = 0.0f;
			velocityVec.z = 0.0f;
			if (pThis->unk0x38.unk0x04 != 0.0f)
				FUN_0042a1a0(g_unk0x05de1ea0);
			pThis->unk0x38.unk0x04 = 0.0f;
		}
	}
	a->unk0x50 = ang;
	{
		struct Matrix4 mat;
		struct Matrix4 roll;

		FUN_00421f40(&roll, 0.0f, 0.0f, a->unk0x54);
		FUN_004221e4(&mat, a->unk0x4c, a->unk0x50, 0.0f, posVec.x, posVec.y + (float) (sin(-a->unk0x4c) * pThis->unk0x38.unk0x14), posVec.z);
		FUN_004225e5(&a->unk0x0c, &mat, &roll);
	}
	{
		int frame;

		frame = (int) ((FUN_00423353(g_unk0x009ccb00->unk0x08) - 1.0f) * 0.5f);
		frame = (int) (frame + frame * curTurn);
		FUN_0042324d(g_unk0x009ccb00->unk0x08, frame);
	}
	{
		struct Vector3 camera;
		struct Vector3 diff;

		diff.x = forward.x * -40.0f;
		diff.y = forward.y * -40.0f;
		diff.z = forward.z * -40.0f;
		diff.y = 16.0f;
		camera.x = posVec.x + diff.x;
		camera.y = posVec.y + diff.y;
		camera.z = posVec.z + diff.z;
		diff.x = camera.x - g_unk0x009ccb18.unk0x00.x;
		diff.y = camera.y - g_unk0x009ccb18.unk0x00.y;
		diff.z = camera.z - g_unk0x009ccb18.unk0x00.z;
		diff.x *= 0.35f;
		diff.y *= 0.35f;
		diff.z *= 0.35f;
		g_unk0x009ccb18.unk0x00.x += PER_FRAME(diff.x);
		g_unk0x009ccb18.unk0x00.y += PER_FRAME(diff.y);
		g_unk0x009ccb18.unk0x00.z += PER_FRAME(diff.z);
	}
	g_unk0x009ccb18.unk0x0c = posVec;
	g_unk0x009ccb18.unk0x0c.y += 8.0f;
	FUN_0087ec2c(a);
	return 1;
}

// Unused space: 12 bytes, here mySpare.
// FUNCTION: ISLAND2 0x0087ac09
int FUN_0087ac09(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	float stretch;
	struct Vector3 mySpare;
	float theWidth;
	struct Vector3 delta;
	struct sUnk00879e62* info = (struct sUnk00879e62*) b;

	if (info->unk0x18) {
		if (info->unk0x38.unk0x04 > 0.0f) {
			theWidth = info->unk0x38.unk0x04 * 2.0f;
			if (info->unk0x38.unk0x04 > 2.0f) {
				stretch = theWidth;
				info->unk0x38.unk0x20 = 1;
			}
			else {
				stretch = 0.0f;
				info->unk0x38.unk0x20 = 0;
			}
			FUN_00433730(info->unk0x28, 2, 1, 1);
			info->unk0x2c.x = info->unk0x38.unk0x04 / 4.0f * g_unk0x00974e2c;
		}
		else {
			theWidth = 0.0f;
			stretch = 0.0f;
			info->unk0x38.unk0x20 = 0;
			info->unk0x2c.x = 0.0f;
		}
		FUN_004338a0(info->unk0x28, 2, &info->unk0x2c);
		FUN_004338a0(info->unk0x28, 3, &info->unk0x2c);
		info->unk0x18->unk0x60 &= ~2;
		FUN_00422342(&info->unk0x1c->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, g_unk0x05de1ca0, a->unk0x0c.z, 2.0f * theWidth, 1.0f, 2.0f * theWidth);
		FUN_00422342(&info->unk0x20->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, g_unk0x05de1ca0, a->unk0x0c.z, stretch, theWidth * 1.25f, stretch);
		COPY_ROW(delta, a->unk0x0c, 2);
		delta.y = 0.0f;
		SCALE_VECTOR(delta, info->unk0x38.unk0x14);
		info->unk0x20->unk0x0c.x -= delta.x;
		info->unk0x20->unk0x0c.y -= delta.y;
		info->unk0x20->unk0x0c.z -= delta.z;
		info->unk0x20->unk0x0c.y = g_unk0x05de1ca0 - 1.5f;
		if (info->unk0x24) {
			FUN_00422342(&info->unk0x24->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, g_unk0x05de1ca0, a->unk0x0c.z, 2.0f * theWidth, theWidth * 2.0f, 2.0f * theWidth);
			info->unk0x24->unk0x0c.x += delta.x;
			info->unk0x24->unk0x0c.y += delta.y;
			info->unk0x24->unk0x0c.z += delta.z;
			info->unk0x24->unk0x0c.y = g_unk0x05de1ca0 - 0.05f * info->unk0x38.unk0x04;
			COPY_ANGLES(info->unk0x24, a);
		}
		delta.x *= 1.0f - info->unk0x38.unk0x04 * 0.25f;
		delta.y *= 1.0f - info->unk0x38.unk0x04 * 0.25f;
		delta.z *= 1.0f - info->unk0x38.unk0x04 * 0.25f;
		info->unk0x1c->unk0x0c.x += delta.x;
		info->unk0x1c->unk0x0c.y += delta.y;
		info->unk0x1c->unk0x0c.z += delta.z;
		COPY_ANGLES(info->unk0x20, a);
		COPY_ANGLES(info->unk0x1c, a);
	}
	a->unk0x0c.y = g_unk0x05de1ca0;
	if ((g_unk0x00975e80 & 16 || g_unk0x05de1ee0) && g_unk0x05de1e80 == a) {
		if (FUN_00441102())
			return 1;
		g_unk0x05de1ee0 = 0;
		FUN_004114b7(info->unk0x00.unk0x00, 1);
		FUN_004114b7(94, 8);
		if (SAME_NAME(a->unk0x00, "SPBT")) {
			if (FUN_0042332b(g_unk0x009ccb00->unk0x08) != 76)
				FUN_004232a3(g_unk0x009ccb00->unk0x08, 76, 0.0f);
		}
		else if (SAME_NAME(a->unk0x00, "JSKI")) {
			if (FUN_0042332b(g_unk0x009ccb00->unk0x08) != 111)
				FUN_004232a3(g_unk0x009ccb00->unk0x08, 111, 0.0f);
		}
		else if (SAME_NAME(a->unk0x00, "DNGY")) {
			if (FUN_0042332b(g_unk0x009ccb00->unk0x08) != 110)
				FUN_004232a3(g_unk0x009ccb00->unk0x08, 110, 0.0f);
		}
		g_unk0x05de1eca = -2;
		g_unk0x00974de0 = -2;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0087b119
int FUN_0087b119(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00879e62* pThis = (struct sUnk00879e62*) b;

	if (pThis->unk0x1c) {
		pThis->unk0x1c->unk0x60 |= 3;
		FUN_0042b080(pThis->unk0x1c, b, c, d);
		pThis->unk0x1c->unk0x60 &= ~3;
	}
	if (pThis->unk0x24) {
		pThis->unk0x24->unk0x60 |= 3;
		FUN_0042b080(pThis->unk0x24, b, c, d);
		pThis->unk0x24->unk0x60 &= ~3;
	}
	FUN_0042b080(a, b, c, d);
	if (pThis->unk0x20) {
		if (pThis->unk0x38.unk0x20) {
			pThis->unk0x20->unk0x60 |= 3;
			FUN_0042b080(pThis->unk0x20, b, c, d);
		}
		pThis->unk0x20->unk0x60 &= ~3;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0087b241
int FUN_0087b241(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00879e62* pThis = (struct sUnk00879e62*) a;
	char* ptr = (char*) *b;
	int total = 0;
	int len;

	if (!*b)
		return -1;
	len = sizeof(pThis->unk0x38);
	memcpy(ptr, &pThis->unk0x38, len);
	total += len;
	ptr += len;
	len = sizeof(g_unk0x05de1ecc);
	memcpy(ptr, g_unk0x05de1ecc, len);
	total += len;
	ptr += len;
	return total;
}

// FUNCTION: ISLAND2 0x0087b2ce
int FUN_0087b2ce(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00879e62* pThis = (struct sUnk00879e62*) a;
	char* ptr = (char*) b;
	int len;

	len = sizeof(pThis->unk0x38);
	memcpy(&pThis->unk0x38, ptr, len);
	ptr += len;
	len = sizeof(g_unk0x05de1ecc);
	memcpy(g_unk0x05de1ecc, ptr, len);
	return 1;
}

// FUNCTION: ISLAND2 0x0087b32c
struct sUnk0041abfe* FUN_0087b32c(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct Vector3 bottom;
	struct Vector3 theSize;
	int found;
	int k;
	float curNearest;
	struct Vector3 myPos;
	float range;
	struct Vector3 diff2;
	struct Vector3 loc;
	struct sUnk00879e62* info;
	struct sUnk0087b32c* pData = (struct sUnk0087b32c*) b;

	if (!c) {
		info = (struct sUnk00879e62*) FUN_0041c028(sizeof(struct sUnk00879e62), 1, FILE_NAME, 1050);
		info->unk0x00.unk0x04 = &g_unk0x00974df0;
	}
	else
		info = (struct sUnk00879e62*) c;
	info->unk0x00.unk0x00 = d;
	info->unk0x00.unk0x0c = e;
	info->unk0x00.unk0x0e = f;
	info->unk0x38.unk0x00 = 0;
	info->unk0x38.unk0x04 = 0.0f;
	info->unk0x38.unk0x10 = 0.0f;
	info->unk0x18 = pData->unk0x04;
	if (info->unk0x18) {
		info->unk0x18->unk0x60 |= 16;
		FUN_0042b150(info->unk0x18, 255, 2);
	}
	info->unk0x1c = pData->unk0x08;
	if (info->unk0x1c) {
		info->unk0x1c->unk0x60 |= 16;
		info->unk0x1c->unk0x60 &= ~2;
	}
	info->unk0x20 = pData->unk0x0c;
	if (info->unk0x20) {
		info->unk0x20->unk0x60 |= 16;
		info->unk0x20->unk0x60 &= ~2;
		FUN_0042b150(info->unk0x20, 255, 2);
		info->unk0x38.unk0x20 = 0;
	}
	info->unk0x24 = pData->unk0x10;
	if (info->unk0x24) {
		info->unk0x24->unk0x60 |= 16;
		info->unk0x24->unk0x60 &= ~2;
		FUN_0042b150(info->unk0x24, 255, 2);
	}
	g_unk0x05de1ebc = FUN_0042a180(141);
	g_unk0x05de1e9c = FUN_0042a180(299);
	g_unk0x05de1eb0 = FUN_0042a180(297);
	g_unk0x05de1ea0 = FUN_0042a180(818);
	found = -1;
	curNearest = 6400.0f;
	COPY_POSITION(myPos, a);
	for (k = 0; k < g_unk0x05de1eb9; k++) {
		if (g_unk0x05de1ecc[k])
			continue;
		FUN_004478a9(g_unk0x05de1eb4[k], g_unk0x05de1ea4[k], &loc);
		diff2.x = loc.x - myPos.x;
		diff2.y = loc.y - myPos.y;
		diff2.z = loc.z - myPos.z;
		if (FUN_00452a50(diff2.x) > 80.0f || FUN_00452a50(diff2.z) > 80.0f)
			continue;
		range = diff2.x * diff2.x + diff2.z * diff2.z;
		if (range < curNearest) {
			curNearest = range;
			found = k;
		}
	}
	if (found >= 0) {
		g_unk0x05de1ecc[found] = 1;
		info->unk0x38.unk0x02 = found;
	}
	else
		info->unk0x38.unk0x02 = -1;
	FUN_00429510(a, &bottom, &theSize);
	info->unk0x38.unk0x14 = theSize.z;
	info->unk0x28 = FUN_00429900("BOATPLUME", &a->unk0x0c, 0.0f, 1.0f, -info->unk0x38.unk0x14, -(PI / 2), 0.0f, 0.0f, 1, 1, 1);
	info->unk0x38.unk0x0c = g_unk0x00974e0c;
	info->unk0x38.unk0x08 = 0.0f;
	return &info->unk0x00;
}

// FUNCTION: ISLAND2 0x0087b6c7
int FUN_0087b6c7(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00879e62* pThis = (struct sUnk00879e62*) b;

	FUN_0042a1b0(g_unk0x05de1ebc);
	FUN_0042a1b0(g_unk0x05de1e9c);
	FUN_0042a1b0(g_unk0x05de1eb0);
	FUN_0041c050(b);
	return 1;
}
