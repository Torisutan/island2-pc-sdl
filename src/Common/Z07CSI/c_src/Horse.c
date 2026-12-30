#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z07CSI/c_hdrs/Horse.h"
#include "Common/Z07CSI/c_hdrs/unk004d8da0.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "seabed.h"
#include "SGBoat.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"
#include "unk00881810.h"
#include "unk008819f0.h"
#include "maths.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z07CSI\\c_src\\Horse.c"

int g_unk0x05d4a4bc;
struct sUnk0041af55 g_unk0x008babd8 = {FUN_004dc858, FUN_004deddd, FUN_004df1d8, FUN_004dee7f, FUN_004def79, FUN_004deebb};
struct Vector3 g_unk0x008babf0 = {0.0f, 12.8f, -24.0f};
struct sUnk0041af55 g_unk0x008bac00 = {FUN_004df229, FUN_004df271, FUN_004df64f, FUN_004df53b, FUN_004df59c, FUN_004df577};
struct sUnk0041af55 g_unk0x008bac18 = {FUN_004df67f, FUN_004df72e, FUN_004df889, FUN_004df748, FUN_004df7bf, FUN_004df79a};

// Tests the ground under a point; returns 0 for none, 1 for the ground and 2 for an actor.
// FUNCTION: ISLAND2 0x004dc6f0
int FUN_004dc6f0(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, struct Vector3* e, int f, float g, float h)
{
	struct sUnk00401b8e* hit;
	int result;
	float level;

	result = 0;
	level = FUN_00881a12(b, 4.0f);
	if (level < -160.0f) {
		level = b->y;
		result = 0;
	}
	else {
		c->y = level - b->y;
		result = 1;
	}
	hit = FUN_00428a60(a, b, c, d, e, f);
	if (!hit) {
		*e = *b;
		e->y = level;
		return result;
	}
	if (hit == &g_unk0x00975e44[4])
		g_unk0x05de1d9c = 1;
	return 2;
}

// FUNCTION: ISLAND2 0x004dc7d6
void FUN_004dc7d6(struct Matrix4* a, float b, float c, float d, float e, float f, float g)
{
	struct Matrix4 mPitch;
	struct Matrix4 mYaw;

	FUN_00421f40(&mYaw, 0.0f, c, 0.0f);
	FUN_00421f40(&mPitch, b, 0.0f, 0.0f);
	FUN_004225e5(a, &mPitch, &mYaw);
	a->x = e;
	a->y = f;
	a->z = g;
}

// Moves the horse the player rides.
// Unproven: the cast in the first test of unk0x18.
// Evidence: the extra jmp of each of the two empty branches.
// FUNCTION: ISLAND2 0x004dc858
int FUN_004dc858(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004dc858* pThis = (struct sUnk004dc858*) b;
	unsigned char kindF;
	float turnBy;
	float newHeading;
	float newY;
	short typeB;
	struct Vector3 step = UNSET_VECTOR;
	struct Vector3 tailPos;
	float pitch = UNSET_FLOAT;
	float jump = UNSET_FLOAT;
	struct Vector3 vRay;
	struct Vector3 start = UNSET_VECTOR;
	struct Vector3 vNewPos;
	struct sUnk00401b8e* hitActor;
	char bEnded;
	unsigned char noGround = UNSET_CHAR;
	short curAnim;
	short frontSurf;
	short moveType;
	float fy;
	int pad;
	short newAnim;
	float rate;
	short signDir;
	int animId;
	int count;
	float fFrame;
	float savedY;
	int trigger;
	struct Vector3 contact;
	unsigned char bBack;
	float yRear;
	struct Vector3 frontFeet;
	struct Vector3 vNormal;
	float fall = UNSET_FLOAT;

	moveType = 0;
	signDir = 1;
	bEnded = 0;
	if (!(a->unk0x60 & 2))
		return 0;
	if (FUN_00441102())
		return 1;
	pad = g_unk0x00975e7c;
	trigger = g_unk0x00975e80;
	if (!(d & 1)) {
		float chance;

		if (g_unk0x05de1e80 == a) {
			g_unk0x00974cf8 = c->unk0x18;
			g_unk0x05d4a4bc = 1;
			return 1;
		}
		if (trigger & 0x10 && g_unk0x009749b8 != 98 && c->unk0x18 < g_unk0x00974cf8 && a->unk0x60 & 2 && (FUN_00411495(94) & 0x7fff) == 1) {
			g_unk0x05de1e80 = a;
			g_unk0x00974cf8 = c->unk0x18;
			return 1;
		}
		if (c->unk0x18 < g_unk0x00974cf8)
			FUN_0041153b(12, 2);
		if (FUN_0042332b(a->unk0x08) != 5)
			FUN_004232a3(a->unk0x08, 5, 0.0f);
		else
			FUN_0042336a(a->unk0x08, 1.0f);
		if (a->unk0x4c != pThis->unk0x34) {
			a->unk0x4c = pThis->unk0x34;
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, 0.0f);
		}
		chance = FUN_004209ae(120.0f);
		if (chance >= 119.0f)
			FUN_00429ff0(g_unk0x05d4a498, &g_unk0x00975e44[48].unk0x0c.x);
		if (pThis->unk0x54) {
			if (a->unk0x60 & 1)
				pThis->unk0x50 = 300.0f;
			else {
				pThis->unk0x50 -= PER_FRAME(1.0f);
				if (pThis->unk0x50 <= 0.0f) {
					pThis->unk0x54 = 0;
					FUN_004478a9(1, 90, &a->unk0x0c.position);
				}
			}
		}
		return 0;
	}
	pThis->unk0x50 = 300.0f;
	pThis->unk0x54 = 1;
	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc) {
		FUN_004232a3(a->unk0x08, 2, 0.0f);
		pad |= 4;
		g_unk0x05de1e80 = a;
	}
	if (g_unk0x00975e88.unk0x08 < -50) {
		if (g_unk0x00975e88.unk0x08 < -90) {
			if ((unsigned char) !pThis->unk0x18 & 1)
				pThis->unk0x18 |= 1;
		}
		else
			pThis->unk0x18 &= ~1;
		pad |= 4;
	}
	else if (g_unk0x00975e88.unk0x08 > 50) {
		pad |= 8;
		if (g_unk0x00975e88.unk0x08 > 90)
			pThis->unk0x18 |= 1;
		else
			pThis->unk0x18 &= ~1;
	}
	if (g_unk0x00975e88.unk0x04 > 50) {
		pThis->unk0x2c = (g_unk0x00975e88.unk0x04 - 40) * PI / 170.0f;
		pad |= 2;
	}
	else if (g_unk0x00975e88.unk0x04 < -50) {
		pThis->unk0x2c = (-g_unk0x00975e88.unk0x04 - 50) * PI / 170.0f;
		pad |= 1;
	}
	if (trigger & 0x80) {
		if (pThis->unk0x18 & 0x1100) {
		}
		else if (pThis->unk0x18 & 1)
			pThis->unk0x18 &= ~1;
		else
			pThis->unk0x18 |= 1;
	}
	if (pThis->unk0x18 & 1) {
		newAnim = 3;
		rate = 1.0f;
	}
	else {
		newAnim = 2;
		rate = 0.33333334f;
	}
	if (!(pThis->unk0x18 & 0x1010)) {
		if (d & 0x10)
			FUN_0041158c(pThis->unk0x00.unk0x00, 16);
		curAnim = FUN_0042332b(a->unk0x08);
		if (curAnim != newAnim)
			FUN_004232a3(a->unk0x08, newAnim, 0.0f);
	}
	else if (!(d & 0x10))
		FUN_0041153b(pThis->unk0x00.unk0x00, 16);
	if (pad & 0x20) {
		if (!(pThis->unk0x18 & 0x1010)) {
			pThis->unk0x18 |= 0x20;
			pThis->unk0x24 += 0.8f;
			if (pThis->unk0x24 > 6.4f)
				pThis->unk0x24 = 6.4f;
		}
	}
	else if (pThis->unk0x18 & 0x20) {
		float random;

		pThis->unk0x18 &= ~0x20;
		FUN_0042a1a0(g_unk0x05d4a400);
		random = FUN_004209ae(2.0f);
		if (random >= 1.0f)
			FUN_0042a1a0(g_unk0x05d4a434);
		else
			FUN_0042a1a0(g_unk0x05d4a438);
		random = FUN_004209ae(2.0f);
		if (random >= 1.0f)
			FUN_0042a1a0(g_unk0x05d4a440);
		else
			FUN_0042a1a0(g_unk0x05d4a43c);
		FUN_004232a3(a->unk0x08, 6, 0.0f);
		pThis->unk0x1c = PI / FUN_00423353(a->unk0x08);
		pThis->unk0x18 |= 0x10;
		pThis->unk0x20 = a->unk0x0c.y;
	}
	if (pThis->unk0x18 & 0x10) {
		COPY_ROW(step, a->unk0x0c, 2);
		step.x *= PER_FRAME(rate);
		step.y *= PER_FRAME(rate);
		step.z *= PER_FRAME(rate);
		moveType = 4;
		signDir = 1;
	}
	else if (pad & 4) {
		COPY_ROW(step, a->unk0x0c, 2);
		step.x *= PER_FRAME(rate);
		step.y *= PER_FRAME(rate);
		step.z *= PER_FRAME(rate);
		moveType = 1;
		signDir = 1;
	}
	if (pad & 8 && moveType != 4) {
		COPY_ROW(step, a->unk0x0c, 2);
		step.x *= PER_FRAME(-rate);
		step.y *= PER_FRAME(-rate);
		step.z *= PER_FRAME(-rate);
		moveType |= 2;
		signDir = 2;
	}
	if ((moveType & 3) == 3)
		moveType = 0;
	if (moveType & 2)
		pThis->unk0x38 += PER_FRAME(1.0f);
	else {
		if (pThis->unk0x38 > 0.0f && pThis->unk0x38 <= 4.0f) {
			moveType = 32;
			pThis->unk0x18 |= 0x1000;
			FUN_004232a3(a->unk0x08, 4, 0.0f);
		}
		pThis->unk0x38 = 0.0f;
	}
	turnBy = 0.0f;
	if (pad & 1) {
		turnBy = -PER_FRAME((float) (sin(pThis->unk0x2c) * DEGREES(3)));
		moveType |= 0x10;
	}
	if (pad & 2) {
		if (moveType & 0x10) {
		}
		else {
			turnBy = PER_FRAME((float) (sin(pThis->unk0x2c) * DEGREES(3)));
			moveType |= 0x10;
		}
	}
	if (pThis->unk0x18 & 0x1000) {
		fFrame = FUN_0042333f(a->unk0x08);
		moveType = 32;
		if (fFrame > 15.0f && fFrame < 45.0f)
			a->unk0x50 += PER_FRAME(DEGREES(6));
	}
	newHeading = a->unk0x50;
	if (moveType & 7) {
		COPY_POSITION(start, a);
		vNewPos.x = start.x + step.x;
		vNewPos.y = start.y + step.y;
		vNewPos.z = start.z + step.z;
		if ((moveType & 7) == 2) {
			pThis->unk0x18 |= 0x100;
			turnBy = -turnBy;
		}
		else
			pThis->unk0x18 &= ~0x100;
		newHeading += turnBy;
		if (pThis->unk0x18 & 0x10) {
			fFrame = FUN_0042333f(a->unk0x08);
			jump = sin(SCALED(pThis->unk0x1c, fFrame));
		}
		pThis->unk0x58 = 0.0f;
	}
	else {
		if (pThis->unk0x58 >= 0.0f) {
			pThis->unk0x58 += PER_FRAME(1.0f);
			if (pThis->unk0x58 > 10.0f) {
				pThis->unk0x58 = -1.0f;
				FUN_0042324d(a->unk0x08, 0.0f);
			}
		}
		COPY_POSITION(vNewPos, a);
	}
	if (moveType) {
		COPY_ROW(step, a->unk0x0c, 2);
		step.x *= 1.6f;
		step.y *= 1.6f;
		step.z *= 1.6f;
		frontFeet.x = vNewPos.x + step.x;
		frontFeet.y = vNewPos.y + step.y;
		frontFeet.z = vNewPos.z + step.z;
		tailPos.x = vNewPos.x - step.x;
		tailPos.y = vNewPos.y - step.y;
		tailPos.z = vNewPos.z - step.z;
		if (frontFeet.y > tailPos.y) {
			frontFeet.y += 6.0f;
			tailPos.y = frontFeet.y;
		}
		else {
			tailPos.y += 6.0f;
			frontFeet.y = tailPos.y;
		}
		vRay.x = vRay.z = 0.0f;
		vRay.y = -120.0f;
		g_unk0x05de1d9c = 0;
		g_unk0x009d0cf4 = 1;
		kindF = FUN_004dc6f0(a, &frontFeet, &vRay, &vNormal, &contact, 3, 1.0f, 1.0f);
		fy = contact.y;
		frontSurf = FUN_00429560();
		bBack = FUN_004dc6f0(a, &tailPos, &vRay, &vNormal, &contact, 3, 1.0f, 1.0f);
		yRear = contact.y;
		typeB = FUN_00429560();
		noGround = 0;
		if (g_unk0x05de1ca0 + 0.1f >= fy || !kindF) {
			fy = g_unk0x05de1ca0 + 0.1f;
			noGround |= 1;
		}
		if (g_unk0x05de1ca0 + 0.1f >= yRear || !bBack) {
			yRear = g_unk0x05de1ca0 + 0.1f;
			noGround |= 2;
		}
		if (frontSurf == 7 || typeB == 7)
			g_unk0x05de1d9c = 1;
		fall = fy - yRear;
		if (kindF == 2 || bBack == 2) {
			pitch = 0.0f;
			vNewPos.y = fy;
			if (vNewPos.y < yRear)
				vNewPos.y = yRear;
			fall = 0.0f;
		}
		else if (g_unk0x05de1d9c) {
			pitch = 0.0f;
			vNewPos.y = fy;
			fall = 0.0f;
		}
		else if (kindF && bBack) {
			pitch = -(float) atan2(fall, 1.6);
			if (pitch < -PI)
				pitch += 2 * PI;
			else if (pitch > PI)
				pitch -= 2 * PI;
			vNewPos.y = (fy + yRear) * 0.5f;
		}
		else if (kindF) {
			pitch = -(float) atan2(fall, 1.6);
			vNewPos.y = fy;
		}
		else if (bBack) {
			pitch = -(float) atan2(fall, 1.6);
			vNewPos.y = yRear;
		}
		else
			pitch = -(float) atan2(fall, 1.6);
		pThis->unk0x34 = pitch;
	}
	if (moveType & 7) {
		if (pitch < a->unk0x4c) {
			if (a->unk0x4c - pitch <= DEGREES(3))
				pitch = a->unk0x4c;
			else
				pitch = a->unk0x4c - DEGREES(3);
		}
		else if (pitch - a->unk0x4c <= DEGREES(3))
			pitch = a->unk0x4c;
		else
			pitch = a->unk0x4c + DEGREES(3);
		if (!noGround) {
			COPY_POSITION(pThis->unk0x3c, a);
			pThis->unk0x48 = a->unk0x50;
		}
		if (pThis->unk0x18 & 0x10) {
			savedY = vNewPos.y;
			if (vNewPos.y < pThis->unk0x20)
				newY = SCALED(pThis->unk0x24, jump) + vNewPos.y;
			else
				newY = SCALED(pThis->unk0x24, jump) + pThis->unk0x20;
			if (vNewPos.y < newY)
				vNewPos.y = newY;
		}
		else {
			step.x = vNewPos.x - start.x;
			step.y = vNewPos.y - start.y;
			step.z = vNewPos.z - start.z;
			FUN_00881810(&step);
			step.x *= PER_FRAME(rate);
			step.y *= PER_FRAME(rate);
			step.z *= PER_FRAME(rate);
			vNewPos.x = start.x + step.x;
			vNewPos.y = start.y + step.y;
			vNewPos.z = start.z + step.z;
		}
		if (moveType & 5) {
			if (!(noGround & 1) && fall > -8.0f) {
				if (!(moveType & 0x10)) {
					COPY_ROW(step, a->unk0x0c, 2);
					vRay.x = step.x * 1.6f;
					vRay.y = step.y * 1.6f;
					vRay.z = step.z * 1.6f;
					frontFeet = start;
					frontFeet.y += 4.0f;
					vRay.x = step.x * 8.0f;
					vRay.y = step.y * 8.0f;
					vRay.z = step.z * 8.0f;
					hitActor = FUN_00428210(a, &frontFeet, &vRay, &vNormal, &contact, 3, 1.04f, 1.04f);
					if (hitActor && hitActor != &g_unk0x00975e44[3]) {
						float yaw;
						float angle = (float) atan2(vNormal.x, vNormal.z);

						if (angle < -PI)
							angle += 2 * PI;
						else if (angle > PI)
							angle -= 2 * PI;
						yaw = angle - a->unk0x50;
						if (yaw < -PI)
							yaw += 2 * PI;
						else if (yaw > PI)
							yaw -= 2 * PI;
						if ((float) fabs(yaw) < DEGREES(150)) {
							if (yaw < 0.0f) {
								turnBy = -PER_FRAME((float) (sin(pThis->unk0x2c) * DEGREES(3)));
								moveType |= 0x10;
							}
							else {
								turnBy = PER_FRAME((float) (sin(pThis->unk0x2c) * DEGREES(3)));
								moveType |= 0x10;
							}
						}
					}
				}
				newHeading += turnBy;
				a->unk0x50 = newHeading;
				FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
				COPY_ROW(step, a->unk0x0c, 1);
				step.x *= 4.0f;
				step.y *= 4.0f;
				step.z *= 4.0f;
				frontFeet.x = start.x + step.x;
				frontFeet.y = start.y + step.y;
				frontFeet.z = start.z + step.z;
				COPY_ROW(vRay, a->unk0x0c, 2);
				vRay.x *= 4.0f;
				vRay.y *= 4.0f;
				vRay.z *= 4.0f;
				hitActor = FUN_00428210(a, &frontFeet, &vRay, &vNormal, &contact, 3, 0.8f, 0.8f);
				if (!hitActor) {
					COPY_ROW(step, a->unk0x0c, 1);
					step.x *= 6.0f;
					step.y *= 6.0f;
					step.z *= 6.0f;
					frontFeet.x = start.x + step.x;
					frontFeet.y = start.y + step.y;
					frontFeet.z = start.z + step.z;
					hitActor = FUN_00428210(a, &frontFeet, &vRay, &vNormal, &contact, 3, 0.8f, 0.8f);
				}
				if (!hitActor) {
					a->unk0x4c = pitch;
					FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, vNewPos.x, vNewPos.y, vNewPos.z);
				}
				else {
					FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
					a->unk0x0c.y = vNewPos.y;
				}
			}
			else {
				FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
				a->unk0x0c.y = vNewPos.y;
			}
		}
		else if ((moveType & 7) == 2) {
			COPY_ROW(vRay, a->unk0x0c, 2);
			vRay.x *= -4.0f;
			vRay.y *= -4.0f;
			vRay.z *= -4.0f;
			COPY_ROW(step, a->unk0x0c, 1);
			step.x *= 6.0f;
			step.y *= 6.0f;
			step.z *= 6.0f;
			tailPos.x = start.x + step.x;
			tailPos.y = start.y + step.y;
			tailPos.z = start.z + step.z;
			if (!(noGround & 2) && fall > -8.0f) {
				COPY_ROW(step, a->unk0x0c, 1);
				step.x *= 6.0f;
				step.y *= 6.0f;
				step.z *= 6.0f;
				tailPos.x = start.x + step.x;
				tailPos.y = start.y + step.y;
				tailPos.z = start.z + step.z;
				hitActor = FUN_00428210(a, &tailPos, &vRay, &vNormal, &contact, 3, 0.8f, 0.8f);
				if (!hitActor) {
					tailPos.y += 2.0f;
					hitActor = FUN_00428210(a, &tailPos, &vRay, &vNormal, &contact, 3, 0.8f, 0.8f);
				}
				if (!hitActor) {
					a->unk0x4c = pitch;
					a->unk0x50 = newHeading;
					FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, vNewPos.x, vNewPos.y, vNewPos.z);
				}
				else {
					a->unk0x50 = newHeading;
					FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
					a->unk0x0c.y = vNewPos.y;
				}
			}
			else {
				a->unk0x50 = newHeading;
				FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
				a->unk0x0c.y = vNewPos.y;
			}
		}
		else {
			a->unk0x4c = pitch;
			a->unk0x50 = newHeading;
			FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, vNewPos.x, vNewPos.y, vNewPos.z);
		}
		if (!(moveType & 0x100)) {
			if (pThis->unk0x18 & 0x100) {
				float distSq = FUN_0042333f(a->unk0x08);

				distSq -= PER_FRAME(1.0f);
				if (distSq < 0.0f)
					distSq = FUN_00423353(a->unk0x08) - 1.0f;
				FUN_0042324d(a->unk0x08, distSq);
			}
			else
				bEnded = FUN_0042336a(a->unk0x08, 1.0f);
			if (bEnded && pThis->unk0x18 & 0x10) {
				pThis->unk0x18 &= ~0x10;
				FUN_004232a3(a->unk0x08, newAnim, 0.0f);
				pThis->unk0x24 = 0.0f;
			}
		}
		else {
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
			a->unk0x0c.y = vNewPos.y;
		}
	}
	else if (!noGround) {
		COPY_POSITION(pThis->unk0x3c, a);
		pThis->unk0x48 = a->unk0x50;
	}
	if (!(moveType & 7)) {
		if (pThis->unk0x18 & 0x1000) {
			bEnded = FUN_0042336a(a->unk0x08, 1.0f);
			if (bEnded) {
				pThis->unk0x18 &= ~0x1000;
				FUN_004232a3(a->unk0x08, newAnim, 0.0f);
			}
		}
		if (moveType & 0x10) {
			pThis->unk0x18 &= ~0x20;
			if (!(pThis->unk0x18 & 0x1000)) {
				bEnded = FUN_0042336a(a->unk0x08, 1.0f);
				newHeading += turnBy;
				a->unk0x50 = newHeading;
				if (a->unk0x50 < -PI)
					a->unk0x50 += 2 * PI;
				else if (a->unk0x50 > PI)
					a->unk0x50 -= 2 * PI;
				a->unk0x4c = pitch;
				FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
			}
		}
		else if (moveType & 0x20) {
			a->unk0x50 = newHeading;
			if (a->unk0x50 < -PI)
				a->unk0x50 += 2 * PI;
			else if (a->unk0x50 > PI)
				a->unk0x50 -= 2 * PI;
			a->unk0x4c = pitch;
			FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		}
	}
	frontFeet = vNewPos;
	COPY_ROW(step, a->unk0x0c, 1);
	step.x *= 4.0f;
	step.y *= 4.0f;
	step.z *= 4.0f;
	frontFeet.x = vNewPos.x + step.x;
	frontFeet.y = vNewPos.y + step.y;
	frontFeet.z = vNewPos.z + step.z;
	COPY_ROW(step, a->unk0x0c, 2);
	vRay.x = step.x * 1.92f;
	vRay.y = step.y * 1.92f;
	vRay.z = step.z * 1.92f;
	hitActor = FUN_00428210(a, &frontFeet, &vRay, &vNormal, &contact, 3, 0.8f, 0.8f);
	if (hitActor) {
		vRay.x = contact.x - frontFeet.x;
		vRay.y = contact.y - frontFeet.y;
		vRay.z = contact.z - frontFeet.z;
		vRay.x *= 1.1f;
		vRay.y *= 1.1f;
		vRay.z *= 1.1f;
		a->unk0x0c.x -= vRay.x;
		a->unk0x0c.y -= vRay.y;
		a->unk0x0c.z -= vRay.z;
	}
	COPY_ROW(step, a->unk0x0c, 2);
	vRay.x = step.x * -1.92f;
	vRay.y = step.y * -1.92f;
	vRay.z = step.z * -1.92f;
	hitActor = FUN_00428210(a, &frontFeet, &vRay, &vNormal, &contact, 3, 0.8f, 0.8f);
	if (hitActor) {
		vRay.x = contact.x - frontFeet.x;
		vRay.y = contact.y - frontFeet.y;
		vRay.z = contact.z - frontFeet.z;
		vRay.x *= 1.1f;
		vRay.y *= 1.1f;
		vRay.z *= 1.1f;
		a->unk0x0c.x -= vRay.x;
		a->unk0x0c.y -= vRay.y;
		a->unk0x0c.z -= vRay.z;
	}
	if (!moveType)
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	if (moveType & 0x10) {
		pThis->unk0x2c += PER_FRAME(pThis->unk0x30);
		if (pThis->unk0x2c > DEGREES(90))
			pThis->unk0x2c = DEGREES(90);
	}
	else
		pThis->unk0x2c = DEGREES(10);
	if (noGround == 3) {
		COPY_VECTOR(a->unk0x0c, pThis->unk0x3c);
	}
	COPY_POSITION(g_unk0x009ccb18.unk0x0c, a);
	g_unk0x009ccb18.unk0x0c.y += 4.8f;
	FUN_00422772(&start, &a->unk0x0c, &g_unk0x008babf0);
	vRay.x = start.x - g_unk0x009ccb18.unk0x00.x;
	vRay.y = start.y - g_unk0x009ccb18.unk0x00.y;
	vRay.z = start.z - g_unk0x009ccb18.unk0x00.z;
	fall = vRay.x * vRay.x + vRay.y * vRay.y + vRay.z * vRay.z;
	if (fall > 0.64f) {
		vRay.x *= PER_FRAME(0.0675f);
		vRay.y *= PER_FRAME(0.0675f);
		vRay.z *= PER_FRAME(0.0675f);
		g_unk0x009ccb18.unk0x00.x += vRay.x;
		g_unk0x009ccb18.unk0x00.y += vRay.y;
		g_unk0x009ccb18.unk0x00.z += vRay.z;
		FUN_0041b76c(&g_unk0x009ccb18, a->unk0x0c.y + 1.0f, 0);
	}
	animId = FUN_0042332b(a->unk0x08);
	count = (int) FUN_0042333f(a->unk0x08);
	switch (animId) {
	case 1:
		FUN_00429ff0(g_unk0x05d4a3f0, &g_unk0x00975e44[48].unk0x0c.x);
		break;
	case 4:
		FUN_00429ff0(g_unk0x05d4a3f0, &g_unk0x00975e44[48].unk0x0c.x);
		break;
	case 2: {
		float rand = FUN_004209ae(25.0f);

		switch (pThis->unk0x4c) {
		case 0:
			if (count >= 13) {
				FUN_00429ff0(g_unk0x05d4a418, &g_unk0x00975e44[48].unk0x0c.x);
				if (rand >= 24.0f)
					FUN_00429ff0(g_unk0x05d4a408, &g_unk0x00975e44[48].unk0x0c.x);
				pThis->unk0x4c = 1;
			}
			break;
		case 1:
			if (count >= 23) {
				FUN_00429ff0(g_unk0x05d4a41c, &g_unk0x00975e44[48].unk0x0c.x);
				pThis->unk0x4c = 2;
			}
			if (bEnded)
				pThis->unk0x4c = 0;
			break;
		case 2:
			if (bEnded) {
				FUN_00429ff0(g_unk0x05d4a420, &g_unk0x00975e44[48].unk0x0c.x);
				FUN_00429ff0(g_unk0x05d4a424, &g_unk0x00975e44[48].unk0x0c.x);
				pThis->unk0x4c = 0;
			}
			break;
		}
		break;
	}
	case 3:
		switch (pThis->unk0x4c) {
		case 0:
			if (count >= 5) {
				FUN_00429ff0(g_unk0x05d4a418, &g_unk0x00975e44[48].unk0x0c.x);
				pThis->unk0x4c = 1;
			}
			break;
		case 1:
			if (count >= 10) {
				FUN_00429ff0(g_unk0x05d4a41c, &g_unk0x00975e44[48].unk0x0c.x);
				pThis->unk0x4c = 2;
			}
			if (bEnded) {
				FUN_00429ff0(g_unk0x05d4a420, &g_unk0x00975e44[48].unk0x0c.x);
				pThis->unk0x4c = 0;
			}
			break;
		case 2:
			if (bEnded) {
				FUN_00429ff0(g_unk0x05d4a420, &g_unk0x00975e44[48].unk0x0c.x);
				FUN_00429ff0(g_unk0x05d4a424, &g_unk0x00975e44[48].unk0x0c.x);
				pThis->unk0x4c = 0;
			}
			break;
		}
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004deddd
int FUN_004deddd(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004dc858* pThis = (struct sUnk004dc858*) b;

	if (g_unk0x05d4a4bc || (g_unk0x00975e80 & 0x10 && g_unk0x009749b8 != 98)) {
		if (g_unk0x05de1e80 == a) {
			FUN_0041153b(pThis->unk0x00.unk0x00, 1);
			FUN_004114b7(94, 16);
			g_unk0x05de1eca = -4;
		}
		else if (!g_unk0x05de1e80)
			FUN_0041158c(pThis->unk0x00.unk0x00, 1);
		return 1;
	}
	g_unk0x05d4a4bc = 0;
	return 1;
}

// FUNCTION: ISLAND2 0x004dee7f
int FUN_004dee7f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004dc858* pThis = (struct sUnk004dc858*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004deebb
int FUN_004deebb(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004dc858* pThis = (struct sUnk004dc858*) a;
	int value;
	int size;
	int sum;
	char* ptr;

	if (!*b)
		return -1;
	sum = 0;
	ptr = (char*) *b;
	size = SAVED_SIZE(struct sUnk004dc858, unk0x18);
	memcpy(ptr, &pThis->unk0x18, size);
	sum += size;
	ptr += size;
	size = sizeof(value);
	value = FUN_00411495(pThis->unk0x00.unk0x00);
	memcpy(ptr, &value, size);
	sum += size;
	ptr += size;
	return sum;
}

// FUNCTION: ISLAND2 0x004def79
int FUN_004def79(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004dc858* pThis = (struct sUnk004dc858*) a;
	int value;
	int size;
	int sum;
	char* ptr;

	sum = 0;
	ptr = (char*) b;
	size = SAVED_SIZE(struct sUnk004dc858, unk0x18);
	memcpy(&pThis->unk0x18, ptr, size);
	sum += size;
	ptr += size;
	size = sizeof(value);
	memcpy(&value, ptr, size);
	FUN_004114b7(pThis->unk0x00.unk0x00, value);
	sum += size;
	ptr += size;
	return 1;
}

// FUNCTION: ISLAND2 0x004df028
struct sUnk0041abfe* FUN_004df028(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk004dc858* pThis;
	struct sUnk0044406e* actor;

	actor = a->unk0x5c;
	if (!c) {
		pThis = (struct sUnk004dc858*) FUN_0041c028(sizeof(struct sUnk004dc858), 1, FILE_NAME, 1297);
		pThis->unk0x00.unk0x04 = &g_unk0x008babd8;
	}
	else
		pThis = (struct sUnk004dc858*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	g_unk0x05d4a4bc = 0;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x18 = 0;
	pThis->unk0x24 = 0.0f;
	actor->unk0x10 = FUN_00447a0f(1, a, -2);
	FUN_00446ec6(actor->unk0x10, 0.0333f);
	FUN_00446796(actor->unk0x10, 0.0f);
	FUN_00446fe4(actor->unk0x10, DEGREES(30));
	FUN_0044706a(actor->unk0x10, 0.2f);
	FUN_0044708d(actor->unk0x10, 0.75f);
	FUN_004470f6(actor->unk0x10, 0.25f);
	FUN_00446ca4(actor->unk0x10, a);
	pThis->unk0x2c = DEGREES(10);
	pThis->unk0x30 = DEGREES(3);
	pThis->unk0x38 = 0.0f;
	pThis->unk0x50 = 0.0f;
	pThis->unk0x54 = 0;
	COPY_POSITION(pThis->unk0x3c, a);
	pThis->unk0x4c = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004df1d8
int FUN_004df1d8(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004dc858* pThis = (struct sUnk004dc858*) b;
	struct sUnk0044406e* actor;

	actor = a->unk0x5c;
	FUN_004466fb(actor->unk0x10);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004df229
int FUN_004df229(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004df229* pThis = (struct sUnk004df229*) b;

	if (!(d & 0x10)) {
		a->unk0x60 &= ~2;
		return 0;
	}
	a->unk0x60 |= 2;
	return 1;
}

// FUNCTION: ISLAND2 0x004df271
int FUN_004df271(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004df229* pThis = (struct sUnk004df229*) b;
	int zoneState;
	int anim;
	int mounted;

	zoneState = FUN_00411495(88);
	if (zoneState >= 22 && zoneState <= 24)
		mounted = 0;
	else
		mounted = 1;
	if (a == &g_unk0x00975e44[7] && mounted)
		a->unk0x60 |= 2;
	else if (a != &g_unk0x00975e44[7] && !mounted)
		a->unk0x60 |= 2;
	else
		a->unk0x60 &= ~2;
	anim = FUN_0042332b(g_unk0x00975e44[48].unk0x08);
	if (mounted) {
		if (anim == 3)
			FUN_004232a3(a->unk0x08, 183, FUN_0042333f(g_unk0x00975e44[48].unk0x08));
		else if (anim == 4)
			FUN_004232a3(a->unk0x08, 177, FUN_0042333f(g_unk0x00975e44[48].unk0x08));
		else if (anim == 6)
			FUN_004232a3(a->unk0x08, 185, FUN_0042333f(g_unk0x00975e44[48].unk0x08));
		else
			FUN_004232a3(a->unk0x08, 184, FUN_0042333f(g_unk0x00975e44[48].unk0x08));
	}
	else if (anim == 3)
		FUN_004232a3(a->unk0x08, 198, FUN_0042333f(g_unk0x00975e44[48].unk0x08));
	else if (anim == 4)
		FUN_004232a3(a->unk0x08, 177, FUN_0042333f(g_unk0x00975e44[48].unk0x08));
	else if (anim == 6)
		FUN_004232a3(a->unk0x08, 139, FUN_0042333f(g_unk0x00975e44[48].unk0x08));
	else
		FUN_004232a3(a->unk0x08, 188, FUN_0042333f(g_unk0x00975e44[48].unk0x08));
	*(struct Vector3*) &a->unk0x4c = *(struct Vector3*) &g_unk0x00975e44[48].unk0x4c;
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, g_unk0x00975e44[48].unk0x0c.x, g_unk0x00975e44[48].unk0x0c.y, g_unk0x00975e44[48].unk0x0c.z);
	return 1;
}

// FUNCTION: ISLAND2 0x004df53b
int FUN_004df53b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004df229* pThis = (struct sUnk004df229*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004df577
int FUN_004df577(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004df229* pThis = (struct sUnk004df229*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x004df59c
int FUN_004df59c(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004df229* pThis = (struct sUnk004df229*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x004df5d5
struct sUnk0041abfe* FUN_004df5d5(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk004df229* pThis;

	if (!c) {
		pThis = (struct sUnk004df229*) FUN_0041c028(sizeof(struct sUnk004df229), 1, FILE_NAME, 1640);
		pThis->unk0x00.unk0x04 = &g_unk0x008bac00;
	}
	else
		pThis = (struct sUnk004df229*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004df64f
int FUN_004df64f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004df229* pThis = (struct sUnk004df229*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004df67f
int FUN_004df67f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004df67f* pThis = (struct sUnk004df67f*) b;

	a->unk0x0c = g_unk0x00975e44[48].unk0x0c;
	*(struct Vector3*) &a->unk0x4c = *(struct Vector3*) &g_unk0x00975e44[48].unk0x4c;
	FUN_004232a3(a->unk0x08, FUN_0042332b(g_unk0x00975e44[48].unk0x08), FUN_0042333f(g_unk0x00975e44[48].unk0x08));
	if (!(a->unk0x60 & 2))
		return 0;
	return 1;
}

// FUNCTION: ISLAND2 0x004df72e
int FUN_004df72e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004df67f* pThis = (struct sUnk004df67f*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004df748
int FUN_004df748(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004df67f* pThis = (struct sUnk004df67f*) b;
	int state;

	state = FUN_00411495(88);
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004df79a
int FUN_004df79a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004df67f* pThis = (struct sUnk004df67f*) a;

	*b = &pThis->unk0x1c;
	return sizeof(pThis->unk0x1c);
}

// FUNCTION: ISLAND2 0x004df7bf
int FUN_004df7bf(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004df67f* pThis = (struct sUnk004df67f*) a;

	memcpy(&pThis->unk0x1c, b, sizeof(pThis->unk0x1c));
	return 1;
}

// FUNCTION: ISLAND2 0x004df7f8
struct sUnk0041abfe* FUN_004df7f8(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004df7f8* pData = (struct sUnk004df7f8*) b;
	struct sUnk004df67f* pThis;

	if (!c) {
		pThis = (struct sUnk004df67f*) FUN_0041c028(sizeof(struct sUnk004df67f), 1, FILE_NAME, 1921);
		pThis->unk0x00.unk0x04 = &g_unk0x008bac18;
	}
	else
		pThis = (struct sUnk004df67f*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x18 = pData->unk0x04;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004df889
int FUN_004df889(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004df67f* pThis = (struct sUnk004df67f*) b;

	FUN_0041c050(b);
	return 1;
}
