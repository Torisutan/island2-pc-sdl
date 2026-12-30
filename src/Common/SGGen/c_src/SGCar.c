#include <math.h>
#include <string.h>

#include "FileLayout.h"
#include "GSMS_MI.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGCar.h"
#include "sgswim.h"
#include "SGwalk.h"
#include "SGBoat.h"
#include "SGVehic.h"
#include "seabed.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "Collision.h"
#include "Material2.h"
#include "unk0042a870.h"
#include "unk00881810.h"
#include "unk008819f0.h"
#include "Common/CSM/c_hdrs/Manager.h"
#include "Common/CSM/c_hdrs/unk00440fe0.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"
#include "vectormaths.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\SGCar.c"

struct sUnk0041af55 g_unk0x00975060 = {FUN_0087fb26, FUN_008805e6, FUN_008809cb, FUN_008806af, FUN_008808dd, FUN_008808bf};
// The positions of the wheel.
// GLOBAL: ISLAND2 0x00975078
int g_unk0x00975078[34] = {
	0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 128, 136, 144, 152, 160, 168, 176, 184, 192, 200, 208, 216, 224, 232, 240, 248, 255,
};
// Where the camera is behind the car.
// GLOBAL: ISLAND2 0x00975100
struct Vector3 g_unk0x00975100 = {0.0f, 12.0f, -16.0f};

int g_unk0x05de2100;

// Finds a place for the player next to a car.
// FUNCTION: ISLAND2 0x0087ee00
int FUN_0087ee00(struct sUnk00401b8e* a, struct Vector3* b, float c, int d)
{
	float theDist;
	struct Vector3 side;
	struct Vector3 vec;
	int theGround;
	float floor;
	int count;
	struct sUnk00401b8e* collided;
	struct Vector3 theDir;
	struct Vector3 thePos;
	struct Vector3 contact;
	struct Vector3 norm;

	count = 0;
	theDist = c;
	COPY_ROW(theDir, a->unk0x0c, 2);
	COPY_ROW(side, a->unk0x0c, 0);
	COPY_POSITION(thePos, a);
	vec.x = vec.z = 0.0f;
	vec.y = -56.0f;
	thePos.y += 48.0f;
	do {
		side.x = -theDist * side.x;
		side.y = -theDist * side.y;
		side.z = -theDist * side.z;
		theDir.x *= theDist;
		theDir.y *= theDist;
		theDir.z *= theDist;

		b->x = thePos.x + side.x;
		b->y = thePos.y + side.y;
		b->z = thePos.z + side.z;
		floor = FUN_00881a12(b, 0.0f);
		if (floor >= g_unk0x05de1ca0) {
			theGround = FUN_00429560();
			if (theGround == 9) {
				b->y -= 36.0f;
				floor = FUN_00881a12(b, 0.0f);
			}
		}
		if (floor > g_unk0x05de1ca0) {
			g_unk0x009d0cf4 = 1;
			collided = FUN_00428a60(a, b, &vec, &norm, &contact, 3);
			if (!collided) {
				b->y = floor;
				return 1;
			}
		}
		b->x = thePos.x - side.x;
		b->y = thePos.y - side.y;
		b->z = thePos.z - side.z;
		floor = FUN_00881a12(b, 0.0f);
		if (floor >= g_unk0x05de1ca0) {
			theGround = FUN_00429560();
			if (theGround == 9) {
				b->y -= 36.0f;
				floor = FUN_00881a12(b, 0.0f);
			}
		}
		if (floor > g_unk0x05de1ca0) {
			g_unk0x009d0cf4 = 1;
			collided = FUN_00428a60(a, b, &vec, &norm, &contact, 3);
			if (!collided) {
				b->y = floor;
				return 1;
			}
		}
		b->x = thePos.x + theDir.x;
		b->y = thePos.y + theDir.y;
		b->z = thePos.z + theDir.z;
		floor = FUN_00881a12(b, 0.0f);
		if (floor >= g_unk0x05de1ca0) {
			theGround = FUN_00429560();
			if (theGround == 9) {
				b->y -= 36.0f;
				floor = FUN_00881a12(b, 0.0f);
			}
		}
		if (floor > g_unk0x05de1ca0) {
			g_unk0x009d0cf4 = 1;
			collided = FUN_00428a60(a, b, &vec, &norm, &contact, 3);
			if (!collided) {
				b->y = floor;
				return 1;
			}
		}
		b->x = thePos.x - theDir.x;
		b->y = thePos.y - theDir.y;
		b->z = thePos.z - theDir.z;
		floor = FUN_00881a12(b, 0.0f);
		if (floor >= g_unk0x05de1ca0) {
			theGround = FUN_00429560();
			if (theGround == 9) {
				b->y -= 36.0f;
				floor = FUN_00881a12(b, 0.0f);
			}
		}
		if (floor > g_unk0x05de1ca0) {
			g_unk0x009d0cf4 = 1;
			collided = FUN_00428a60(a, b, &vec, &norm, &contact, 3);
			if (!collided) {
				b->y = floor;
				return 1;
			}
		}
		theDist += c;
	} while (count < 3);
	FUN_004478a9(1, 420, b);
	return 1;
}

// Sets a car on the ground below its wheels.
// FUNCTION: ISLAND2 0x0087f210
void FUN_0087f210(struct sUnk00401b8e* a)
{
	struct Vector3 side1;
	struct Vector3 dir;
	struct Vector3 ray;
	struct sUnk00401b8e* hitLeft2;
	float height2;
	float dot;
	struct Vector3 norm1;
	struct sUnk00401b8e* onFront;
	struct sUnk00401b8e* myHitBack;
	struct sUnk00401b8e* hitRight1;
	struct Vector3 theCross;
	struct Vector3 contact1;
	struct Vector3 curLeft;
	struct Vector3 theAlong;
	struct Vector3 back;
	struct Vector3 tmpFront;

	hitLeft2 = 0;
	hitRight1 = 0;
	myHitBack = 0;
	onFront = 0;
	ray.x = 0.0f;
	ray.y = -16.0f;
	ray.z = 0.0f;
	COPY_ROW(side1, a->unk0x0c, 0);
	curLeft.x = a->unk0x0c.x - side1.x * 1.5f;
	curLeft.z = a->unk0x0c.z - side1.z * 1.5f;
	curLeft.y = a->unk0x0c.y + 0.6f;
	height2 = FUN_00881a12(&curLeft, 4.0f);
	hitLeft2 = FUN_00428a60(a, &curLeft, &ray, &norm1, &contact1, 3);
	if (hitLeft2 && norm1.y > 0.0f)
		curLeft.y = contact1.y;
	else if (height2 > -1000.0f) {
		if (FABS(curLeft.y - a->unk0x0c.y) > 4.0f)
			curLeft.y = a->unk0x0c.y;
		else
			curLeft.y = height2;
	}
	else
		curLeft.y = a->unk0x0c.y;
	ray.x = 0.0f;
	ray.y = -16.0f;
	ray.z = 0.0f;
	theAlong.x = side1.x * 1.5f + a->unk0x0c.x;
	theAlong.z = side1.z * 1.5f + a->unk0x0c.z;
	theAlong.y = a->unk0x0c.y + 0.6f;
	height2 = FUN_00881a12(&theAlong, 4.0f);
	COPY_ROW(dir, a->unk0x0c, 2);
	hitRight1 = FUN_00428a60(a, &theAlong, &ray, &norm1, &contact1, 3);
	if (hitRight1 && norm1.y > 0.0f)
		theAlong.y = contact1.y;
	else if (height2 > -1000.0f) {
		if (FABS(theAlong.y - a->unk0x0c.y) > 4.0f)
			theAlong.y = a->unk0x0c.y;
		else
			theAlong.y = height2;
	}
	else
		theAlong.y = a->unk0x0c.y;
	theAlong.x -= curLeft.x;
	theAlong.y -= curLeft.y;
	theAlong.z -= curLeft.z;
	ray.x = 0.0f;
	ray.y = -16.0f;
	ray.z = 0.0f;
	back.x = a->unk0x0c.x - dir.x * 1.5f;
	back.z = a->unk0x0c.z - dir.z * 1.5f;
	back.y = a->unk0x0c.y + 0.6f;
	height2 = FUN_00881a12(&back, 4.0f);
	myHitBack = FUN_00428a60(a, &back, &ray, &norm1, &contact1, 3);
	if (myHitBack && norm1.y > 0.0f)
		back.y = contact1.y;
	else if (height2 > -1000.0f) {
		if (FABS(back.y - a->unk0x0c.y) > 4.0f)
			back.y = a->unk0x0c.y;
		else
			back.y = height2;
	}
	else
		back.y = a->unk0x0c.y;
	ray.x = 0.0f;
	ray.y = -16.0f;
	ray.z = 0.0f;
	tmpFront.x = dir.x * 1.5f + a->unk0x0c.x;
	tmpFront.z = dir.z * 1.5f + a->unk0x0c.z;
	tmpFront.y = a->unk0x0c.y + 0.6f;
	height2 = FUN_00881a12(&tmpFront, 4.0f);
	onFront = FUN_00428a60(a, &tmpFront, &ray, &norm1, &contact1, 3);
	if (onFront && norm1.y > 0.0f)
		tmpFront.y = contact1.y;
	else if (height2 > -1000.0f) {
		if (FABS(tmpFront.y - a->unk0x0c.y) > 4.0f)
			tmpFront.y = a->unk0x0c.y;
		else
			tmpFront.y = height2;
	}
	else
		tmpFront.y = a->unk0x0c.y;
	tmpFront.x -= back.x;
	tmpFront.y -= back.y;
	tmpFront.z -= back.z;
	FUN_00881810(&tmpFront);
	FUN_00881810(&theAlong);
	theCross.x = tmpFront.y * theAlong.z - tmpFront.z * theAlong.y;
	theCross.y = tmpFront.z * theAlong.x - tmpFront.x * theAlong.z;
	theCross.z = tmpFront.x * theAlong.y - tmpFront.y * theAlong.x;
	FUN_00881810(&theCross);
	tmpFront.x = sin(a->unk0x50);
	tmpFront.y = 0.0f;
	tmpFront.z = cos(a->unk0x50);
	dot = theCross.x * tmpFront.x + theCross.y * tmpFront.y + theCross.z * tmpFront.z;
	tmpFront.x -= dot * theCross.x;
	tmpFront.y -= dot * theCross.y;
	tmpFront.z -= dot * theCross.z;
	FUN_00881810(&tmpFront);
	theAlong.x = theCross.y * tmpFront.z - theCross.z * tmpFront.y;
	theAlong.y = theCross.z * tmpFront.x - theCross.x * tmpFront.z;
	theAlong.z = theCross.x * tmpFront.y - theCross.y * tmpFront.x;
	FUN_00881810(&theAlong);
	a->unk0x0c.m[0][0] = theAlong.x;
	a->unk0x0c.m[0][1] = theAlong.y;
	a->unk0x0c.m[0][2] = theAlong.z;
	a->unk0x0c.m[1][0] = theCross.x;
	a->unk0x0c.m[1][1] = theCross.y;
	a->unk0x0c.m[1][2] = theCross.z;
	a->unk0x0c.m[2][0] = tmpFront.x;
	a->unk0x0c.m[2][1] = tmpFront.y;
	a->unk0x0c.m[2][2] = tmpFront.z;
}

// Moves the wheel of a car.
// FUNCTION: ISLAND2 0x0087f7e9
void FUN_0087f7e9(struct sUnk0087f7e9* a)
{
	int pressedY;
	int pressedX;
	int x;
	int pedal;

	x = a->unk0x04;
	pedal = a->unk0x08;
	pressedX = 0;
	pressedY = 0;
	if (g_unk0x00975e7c & 1) {
		pressedX = 1;
		if (x <= 16)
			x -= 3;
		else
			x = 16;
		if (x <= 0)
			x = 0;
	}
	if (g_unk0x00975e7c & 2) {
		pressedX = 1;
		if (x >= 16)
			x += 3;
		else
			x = 16;
		if (x >= 32)
			x = 32;
	}
	if (g_unk0x00975e7c & 4) {
		pressedY = 1;
		if (pedal <= 16)
			pedal -= 3;
		else
			pedal = 16;
		if (pedal <= 0)
			pedal = 0;
	}
	if (g_unk0x00975e7c & 8) {
		pressedY = 1;
		if (pedal >= 16)
			pedal += 3;
		else
			pedal = 16;
		if (pedal >= 32)
			pedal = 32;
	}
	if (!pressedX) {
		if (x > 16) {
			x -= 4;
			if (x < 16)
				x = 16;
		}
		if (x < 16) {
			x += 4;
			if (x > 16)
				x = 16;
		}
	}
	if (!pressedY) {
		if (pedal > 16) {
			pedal -= 4;
			if (pedal < 16)
				pedal = 16;
		}
		if (pedal < 16) {
			pedal += 4;
			if (pedal > 16)
				pedal = 16;
		}
	}
	a->unk0x08 = pedal;
	a->unk0x10 = g_unk0x00975078[a->unk0x08] - 128;
	a->unk0x04 = x;
	a->unk0x0c = g_unk0x00975078[a->unk0x04] - 128;
}

// FUNCTION: ISLAND2 0x0087f9b6
void FUN_0087f9b6(struct sUnk0087f7e9* a, struct sUnk00401b8e* b)
{
	FUN_0087f7e9(a);
	FUN_0041f9c9(0, &a->unk0x24);
	if (a->unk0x24.unk0x04 > 20 || a->unk0x24.unk0x04 < -20)
		a->unk0x0c = a->unk0x24.unk0x04;
	if (g_unk0x00975e7c & 128) {
		if (a->unk0x1c < 1.0f)
			a->unk0x1c += 0.05f;
		else
			a->unk0x1c = 1.0f;
	}
	else if (a->unk0x1c > 0.0f)
		a->unk0x1c -= 0.025f;
	if (g_unk0x00975e7c & 32) {
		if (a->unk0x1c > -0.75f)
			a->unk0x1c -= 0.01f;
		else
			a->unk0x1c = -0.75f;
	}
	else if (a->unk0x1c < 0.0f)
		a->unk0x1c += 0.025f;
	if (a->unk0x1c > 0.05f)
		b->unk0x50 += PER_FRAME(a->unk0x0c * 0.00075f);
	else if (a->unk0x1c < -0.05f)
		b->unk0x50 -= PER_FRAME(a->unk0x0c * 0.00075f);
}

// FUNCTION: ISLAND2 0x0087fb26
int FUN_0087fb26(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0087fb26* pThis;
	float theTurn;
	struct Vector3 middle;
	struct Vector3 curTarget;
	struct Vector3 step;
	struct Vector3 pos;
	struct Vector3 point;
	struct sUnk00424c9c* scene;
	float frame1;
	float height;
	struct Vector3 normVec;
	struct Matrix4* cam;
	struct Vector3 leftPosVec;
	struct Vector3 rightPos;
	struct Vector3 vec;
	struct Matrix4* rotMat;
	float dp;
	struct Vector3 front;
	struct Matrix4* theRightWheel;
	struct sUnk00401b8e* hero;

	cam = g_unk0x009ccb08;
	scene = &g_unk0x009ccb18;
	hero = g_unk0x009ccb00;
	pThis = (struct sUnk0087fb26*) b;
	if (!(d & 0x10000000)) {
		if (FUN_00441102())
			return 0;
		if (g_unk0x00975e80 & 16 && g_unk0x009749b8 != 98 && FUN_00411495(94) & 1 && a->unk0x60 & 2) {
			if (!(a->unk0x60 & 2))
				return 0;
			if (c->unk0x18 < g_unk0x00974cf8 && c->unk0x18 > 0.0f) {
				g_unk0x05de1e80 = a;
				g_unk0x00974cf8 = c->unk0x18;
			}
			return 1;
		}
		if (g_unk0x05de1e80 == a) {
			g_unk0x05de2100 = 1;
			return 1;
		}
		if (c->unk0x18 < g_unk0x00974cf8 && a->unk0x60 & 2)
			FUN_0041153b(12, 2);
		if (!(d & 0x20000000))
			FUN_0041153b(pThis->unk0x00.unk0x00, 0x20000000);
		return 0;
	}
	if (a != g_unk0x05de1e80)
		return 1;
	if (pThis->unk0x18.unk0x02) {
		pThis->unk0x18.unk0x02 = 0;
		pThis->unk0x18.unk0x14 = 0.0f;
		pThis->unk0x18.unk0x18 = 0.0f;
		pThis->unk0x18.unk0x1c = 0.0f;
		pThis->unk0x18.unk0x30.x = 0.0f;
		pThis->unk0x18.unk0x30.y = 0.0f;
		pThis->unk0x18.unk0x30.z = 0.0f;
		pThis->unk0x18.unk0x04 = 16;
		pThis->unk0x18.unk0x0c = 0;
		pThis->unk0x18.unk0x08 = 16;
		pThis->unk0x18.unk0x10 = 0;
	}
	FUN_0087f9b6(&pThis->unk0x18, a);
	frame1 = (FUN_00423353(hero->unk0x08) - 1.0f) * 0.5f;
	theTurn = pThis->unk0x18.unk0x0c / 127.0f;
	frame1 += frame1 * theTurn;
	FUN_0042324d(hero->unk0x08, frame1);
	if (FSQRT(pThis->unk0x18.unk0x30.x * pThis->unk0x18.unk0x30.x + pThis->unk0x18.unk0x30.y * pThis->unk0x18.unk0x30.y + pThis->unk0x18.unk0x30.z * pThis->unk0x18.unk0x30.z) > 0.0f) {
		FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
		FUN_0087f210(a);
	}
	COPY_ROW(front, a->unk0x0c, 2);
	COPY_POSITION(pos, a);
	g_unk0x009d0cf4 = 1;
	height = FUN_00881a12(&pos, 4.0f);
	if (height > -1000.0f)
		a->unk0x0c.y = height;
	g_unk0x05de1d98 = FUN_00429560();
	if (pThis->unk0x18.unk0x14 != 0.0f) {
		if (pThis->unk0x18.unk0x14 < 20.0f) {
			pThis->unk0x18.unk0x14 += PER_FRAME(1.0f);
			a->unk0x50 += PER_FRAME(0.5f);
		}
		else {
			pThis->unk0x18.unk0x14 = 0.0f;
			FUN_004232a3(hero->unk0x08, 76, 0.0f);
		}
	}
	else {
		MULTIPLY_VECTOR(pThis->unk0x18.unk0x30, front, pThis->unk0x18.unk0x1c);
	}
	COPY_POSITION(pos, a);
	step.x = PER_FRAME(pThis->unk0x18.unk0x30.x);
	step.y = PER_FRAME(pThis->unk0x18.unk0x30.y);
	step.z = PER_FRAME(pThis->unk0x18.unk0x30.z);
	FUN_00881810(&step);
	step.x *= 8.0f;
	step.y *= 8.0f;
	step.z *= 8.0f;
	pos.x += step.x;
	pos.y += step.y;
	pos.z += step.z;
	height = FUN_00881a12(&pos, 4.0f);
	if (height <= g_unk0x05de1ca0) {
		pThis->unk0x18.unk0x30.x = 0.0f;
		pThis->unk0x18.unk0x30.y = 0.0f;
		pThis->unk0x18.unk0x30.z = 0.0f;
	}
	else if (pThis->unk0x18.unk0x1c > -0.5f)
		pThis->unk0x18.unk0x1c -= 0.1f * front.y;
	else
		pThis->unk0x18.unk0x1c = -0.5f;
	if (pThis->unk0x18.unk0x1c >= 0.0f) {
		rotMat = FUN_00425a00(g_unk0x05de1e80->unk0x04, 2);
		theRightWheel = FUN_00425a00(g_unk0x05de1e80->unk0x04, 3);
	}
	else {
		rotMat = FUN_00425a00(g_unk0x05de1e80->unk0x04, 5);
		theRightWheel = FUN_00425a00(g_unk0x05de1e80->unk0x04, 4);
	}
	COPY_VECTOR(vec, *rotMat);
	FUN_00422772(&leftPosVec, &a->unk0x0c, &vec);
	COPY_VECTOR(vec, *theRightWheel);
	FUN_00422772(&rightPos, &a->unk0x0c, &vec);
	middle.x = leftPosVec.x + rightPos.x;
	middle.y = leftPosVec.y + rightPos.y;
	middle.z = leftPosVec.z + rightPos.z;
	middle.x *= 0.5f;
	middle.y *= 0.5f;
	middle.z *= 0.5f;
	middle.y += 1.6f;
	step.x = PER_FRAME(pThis->unk0x18.unk0x30.x);
	step.y = PER_FRAME(pThis->unk0x18.unk0x30.y);
	step.z = PER_FRAME(pThis->unk0x18.unk0x30.z);
	if (FUN_00428210(a, &middle, &step, &normVec, &point, 3, 0.6f, 0.6f)) {
		vec.x = pThis->unk0x18.unk0x30.x;
		vec.y = pThis->unk0x18.unk0x30.y;
		vec.z = pThis->unk0x18.unk0x30.z;
		dp = normVec.x * vec.x + normVec.y * vec.y + normVec.z * vec.z;
		pThis->unk0x18.unk0x30.x -= normVec.x * dp;
		pThis->unk0x18.unk0x30.y -= normVec.y * dp;
		pThis->unk0x18.unk0x30.z -= normVec.z * dp;
		step.x = pThis->unk0x18.unk0x30.x;
		step.y = pThis->unk0x18.unk0x30.y;
		step.z = pThis->unk0x18.unk0x30.z;
		if (FUN_00428210(a, &middle, &step, &normVec, &point, 3, 0.6f, 0.6f)) {
			pThis->unk0x18.unk0x30.x = -pThis->unk0x18.unk0x30.x;
			pThis->unk0x18.unk0x30.z = -pThis->unk0x18.unk0x30.z;
			pThis->unk0x18.unk0x14 = 1.0f;
			FUN_004232a3(hero->unk0x08, 74, 0.0f);
		}
	}
	a->unk0x0c.x += PER_FRAME(pThis->unk0x18.unk0x30.x);
	a->unk0x0c.z += PER_FRAME(pThis->unk0x18.unk0x30.z);
	scene->unk0x0c.x = cam->x;
	scene->unk0x0c.y = cam->y;
	scene->unk0x0c.z = cam->z;
	FUN_00422772(&curTarget, cam, &g_unk0x00975100);
	if (g_unk0x00979ca0) {
		float dist;
		struct Vector3 diff;

		diff.x = scene->unk0x00.x - scene->unk0x0c.x;
		diff.y = scene->unk0x00.y - scene->unk0x0c.y;
		diff.z = scene->unk0x00.z - scene->unk0x0c.z;
		dist = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
		if (dist < g_unk0x00974d50) {
			if (pThis->unk0x18.unk0x1c > 0.0f) {
				scene->unk0x00.x += PER_FRAME(pThis->unk0x18.unk0x30.x);
				scene->unk0x00.z += PER_FRAME(pThis->unk0x18.unk0x30.z);
			}
			else {
				scene->unk0x00.x -= PER_FRAME(scene->unk0x3c.x);
				scene->unk0x00.z -= PER_FRAME(scene->unk0x3c.z);
			}
		}
		else if (pThis->unk0x18.unk0x14 == 0.0f) {
			scene->unk0x00.x += (curTarget.x - scene->unk0x00.x) * 0.1f;
			scene->unk0x00.y += (curTarget.y - scene->unk0x00.y) * 0.1f;
			scene->unk0x00.z += (curTarget.z - scene->unk0x00.z) * 0.1f;
		}
	}
	else if (pThis->unk0x18.unk0x14 == 0.0f) {
		scene->unk0x00.x += (curTarget.x - scene->unk0x00.x) * 0.1f;
		scene->unk0x00.y += (curTarget.y - scene->unk0x00.y) * 0.1f;
		scene->unk0x00.z += (curTarget.z - scene->unk0x00.z) * 0.1f;
	}
	height = ACTOR_HEIGHT(a);
	FUN_0041b76c(&g_unk0x009ccb18, height, g_unk0x009ccb10);
	return 1;
}

// FUNCTION: ISLAND2 0x008805e6
int FUN_008805e6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0087fb26* pThis = (struct sUnk0087fb26*) b;

	if (g_unk0x05de2100 || (g_unk0x00975e80 & 16 && g_unk0x009749b8 != 98)) {
		g_unk0x05de2100 = 0;
		if (g_unk0x05de1e80 == a) {
			if (FUN_00441102()) {
				g_unk0x05de1e80 = NULL;
				return 1;
			}
			FUN_0041153b(pThis->unk0x00.unk0x00, 0x10000000);
			FUN_004114b7(94, 8);
			pThis->unk0x18.unk0x02 = 1;
			g_unk0x05de1eca = -1;
		}
		return 1;
	}
	if (!g_unk0x05de1e80) {
		FUN_0041153b(pThis->unk0x00.unk0x00, 0x20000000);
		FUN_0041158c(pThis->unk0x00.unk0x00, 0x10000000);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x008806af
int FUN_008806af(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct Matrix4* wheel;
	struct sUnk0087fb26* info = (struct sUnk0087fb26*) b;

	info->unk0x18.unk0x18 += info->unk0x18.unk0x1c * 0.174532f;
	wheel = FUN_00425a00(a->unk0x04, 2);
	if (wheel != info->unk0x18.unk0x3c) {
		info->unk0x18.unk0x3c = FUN_00425a00(a->unk0x04, 2);
		info->unk0x18.unk0x40 = FUN_00425a00(a->unk0x04, 3);
		info->unk0x18.unk0x44 = FUN_00425a00(a->unk0x04, 5);
		info->unk0x18.unk0x48 = FUN_00425a00(a->unk0x04, 4);
	}
	FUN_004221e4(info->unk0x18.unk0x3c, info->unk0x18.unk0x18, info->unk0x18.unk0x0c * 0.005f, 0.0f, info->unk0x18.unk0x3c->x, info->unk0x18.unk0x3c->y, info->unk0x18.unk0x3c->z);
	FUN_004221e4(info->unk0x18.unk0x40, info->unk0x18.unk0x18, info->unk0x18.unk0x0c * 0.005f, 0.0f, info->unk0x18.unk0x40->x, info->unk0x18.unk0x40->y, info->unk0x18.unk0x40->z);
	FUN_004221e4(info->unk0x18.unk0x44, info->unk0x18.unk0x18, 0.0f, 0.0f, info->unk0x18.unk0x44->x, info->unk0x18.unk0x44->y, info->unk0x18.unk0x44->z);
	FUN_004221e4(info->unk0x18.unk0x48, info->unk0x18.unk0x18, 0.0f, 0.0f, info->unk0x18.unk0x48->x, info->unk0x18.unk0x48->y, info->unk0x18.unk0x48->z);
	FUN_0042b080(a, b, c, d);
	FUN_004220a1(info->unk0x18.unk0x3c, 0.0f, 0.0f, 0.0f);
	FUN_004220a1(info->unk0x18.unk0x40, 0.0f, 0.0f, 0.0f);
	FUN_004220a1(info->unk0x18.unk0x44, 0.0f, 0.0f, 0.0f);
	FUN_004220a1(info->unk0x18.unk0x48, 0.0f, 0.0f, 0.0f);
	return 1;
}

static const struct FilePart saved0087fb26[] = {
	FILE_PART(0x18, struct sUnk0087fb26, unk0x18),
	FILE_POINTER(0x54, struct sUnk0087fb26, unk0x18.unk0x3c),
	FILE_POINTER(0x58, struct sUnk0087fb26, unk0x18.unk0x40),
	FILE_POINTER(0x5c, struct sUnk0087fb26, unk0x18.unk0x44),
	FILE_POINTER(0x60, struct sUnk0087fb26, unk0x18.unk0x48)
};

// FUNCTION: ISLAND2 0x008808bf
int FUN_008808bf(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0087fb26* pThis = (struct sUnk0087fb26*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x64, saved0087fb26, PART_COUNT(saved0087fb26));
}

// FUNCTION: ISLAND2 0x008808dd
int FUN_008808dd(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0087fb26* pThis = (struct sUnk0087fb26*) a;

	LoadLayout(pThis, b, 0x64, saved0087fb26, PART_COUNT(saved0087fb26));
	return 1;
}

// FUNCTION: ISLAND2 0x00880905
struct sUnk0041abfe* FUN_00880905(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0087fb26* pThis;
	void* pData = b;

	if (!c) {
		pThis = (struct sUnk0087fb26*) FUN_0041c028(sizeof(struct sUnk0087fb26), 1, FILE_NAME, 1154);
		pThis->unk0x00.unk0x04 = &g_unk0x00975060;
	}
	else
		pThis = (struct sUnk0087fb26*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = 0;
	pThis->unk0x00.unk0x0e = 0;
	FUN_0041158c(d, 0x10000000);
	pThis->unk0x18.unk0x04 = 16;
	pThis->unk0x18.unk0x08 = 16;
	pThis->unk0x18.unk0x0c = 0;
	pThis->unk0x18.unk0x10 = 0;
	pThis->unk0x18.unk0x1c = 0.0f;
	pThis->unk0x18.unk0x18 = 0.0f;
	pThis->unk0x18.unk0x14 = 0.0f;
	pThis->unk0x18.unk0x20 = 0.0f;
	pThis->unk0x18.unk0x02 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x008809cb
int FUN_008809cb(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0087fb26* pThis = (struct sUnk0087fb26*) b;

	FUN_0041c050(b);
	return 1;
}
