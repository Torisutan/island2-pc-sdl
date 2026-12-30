#include <math.h>
#include <string.h>

#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGwalk.h"
#include "SGBoat.h"
#include "SGVehic.h"
#include "seabed.h"
#include "sgswim.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "Collision.h"
#include "Material2.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00881810.h"
#include "unk008819f0.h"
#include "unk0042b6c0.h"
#include "Pizza.h"
#include "Common/CSM/c_hdrs/Manager.h"
#include "Common/Z01BPK/c_hdrs/skate.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "unset.h"
#include "vectormaths.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\SGwalk.c"

struct sUnk0041af55 g_unk0x00974978 = {FUN_00871db4, FUN_008737c4, FUN_00873e6f, FUN_008737d7, FUN_00873aad, FUN_00873802};
// The smallest and the largest distance of the camera.
// GLOBAL: ISLAND2 0x00974990
float g_unk0x00974990 = 12.0f;
// GLOBAL: ISLAND2 0x00974994
float g_unk0x00974994 = 28.0f;
// The size of the figure for the collisions.
// GLOBAL: ISLAND2 0x00974998
float g_unk0x00974998 = 0.6f;
// GLOBAL: ISLAND2 0x0097499c
float g_unk0x0097499c = 0.2f;
// The speeds of a jump from the ground and of one in the air.
// GLOBAL: ISLAND2 0x009749a0
float g_unk0x009749a0 = 15.0f;
// GLOBAL: ISLAND2 0x009749a4
float g_unk0x009749a4 = 17.5f;
// How far down, from where above the figure, the ground is searched.
// GLOBAL: ISLAND2 0x009749a8
float g_unk0x009749a8 = -160.0f;
// GLOBAL: ISLAND2 0x009749ac
float g_unk0x009749ac = 80.0f;
// The largest step down without a fall.
// GLOBAL: ISLAND2 0x009749b0
float g_unk0x009749b0 = 2.0f;
// The positions of the stick.
// GLOBAL: ISLAND2 0x009749c8
float g_unk0x009749c8[33] = {
	0.0f, 8.0f, 16.0f, 24.0f, 32.0f, 40.0f, 48.0f, 56.0f, 64.0f, 72.0f, 80.0f, 88.0f, 96.0f, 104.0f, 112.0f, 120.0f, 128.0f, 136.0f, 144.0f, 152.0f, 160.0f, 168.0f, 176.0f, 184.0f, 192.0f, 200.0f, 208.0f, 216.0f, 224.0f, 232.0f, 240.0f, 248.0f, 255.0f,
};
// The order of the sounds of the steps on each kind of ground.
// GLOBAL: ISLAND2 0x00974a4c
char g_unk0x00974a4c[16] = {1, 2, 3, 4, 1, 4, 3, 2, 1, 2, 4, 1, 3, 2, 1, 4};
// GLOBAL: ISLAND2 0x00974a5c
char g_unk0x00974a5c[16] = {1, 2, 3, 4, 1, 4, 3, 2, 1, 2, 4, 1, 3, 2, 1, 4};
// GLOBAL: ISLAND2 0x00974a6c
char g_unk0x00974a6c[16] = {1, 2, 3, 4, 1, 4, 3, 2, 1, 2, 3, 4, 3, 2, 1, 4};
// GLOBAL: ISLAND2 0x00974a7c
char g_unk0x00974a7c[16] = {1, 2, 3, 4, 1, 4, 3, 2, 1, 2, 4, 1, 3, 2, 1, 4};
// GLOBAL: ISLAND2 0x00974a8c
char g_unk0x00974a8c[16] = {1, 2, 3, 4, 1, 4, 3, 2, 1, 2, 4, 1, 3, 2, 1, 4};
// GLOBAL: ISLAND2 0x00974aac
char g_unk0x00974aac[16] = {1, 2, 4, 2, 4, 2, 1, 2, 1, 2, 4, 3, 4, 1, 4, 2};
// What the camera looks at, from the figure.
// GLOBAL: ISLAND2 0x00974ad0
struct Vector3 g_unk0x00974ad0 = {0.0f, 4.0f, 0.0f};

unsigned char g_unk0x05de1cd8;
unsigned char g_unk0x05de1d44;
struct sUnk00401b8e* g_unk0x05de1d94;
int g_unk0x05de1d98;
unsigned char g_unk0x05de1d9c;
float g_unk0x05de1da0;
float g_unk0x05de1da4;
int g_unk0x05de1da8;
int g_unk0x05de1dac;
float g_unk0x05de1db0;

// Zone 21 has no actor g_unk0x05de1e7c (-1). The original writes in front of the actors there.
static void HideBoard()
{
	if (g_unk0x05de1e7c >= 0)
		g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 &= ~2;
}

// Sets a figure upright on the ground below it.
// FUNCTION: ISLAND2 0x0086e6a0
void FUN_0086e6a0(struct sUnk00401b8e* a)
{
	float limit1;
	struct Vector3 ray;
	float radius;
	struct sUnk00401b8e* hitLeft2;
	float height2;
	float dot1;
	struct Vector3 tmpNormal;
	struct Vector3 dirVec;
	struct sUnk00401b8e* onFront;
	struct sUnk00401b8e* onBack;
	struct sUnk00401b8e* hitRight1;
	struct Vector3 theCross;
	struct Vector3 contact1;
	struct Vector3 curLeft;
	struct Vector3 theAlong;
	struct Vector3 back;
	struct Vector3 tmpFront;

	limit1 = 6.0f;
	radius = 0.12f;
	hitLeft2 = 0;
	hitRight1 = 0;
	onBack = 0;
	onFront = 0;
	ray.x = 0.0f;
	ray.y = -8.0f;
	ray.z = 0.0f;
	COPY_ROW(dirVec, a->unk0x0c, 0);
	dirVec.x *= radius;
	dirVec.y *= radius;
	dirVec.z *= radius;
	curLeft.x = a->unk0x0c.x - dirVec.x;
	curLeft.z = a->unk0x0c.z - dirVec.z;
	curLeft.y = a->unk0x0c.y + 1.2f;
	height2 = FUN_00881a12(&curLeft, 4.0f);
	if (height2 > g_unk0x05de1ca0)
		ray.y = height2 - curLeft.y;
	else
		ray.y = -8.0f;
	hitLeft2 = FUN_00428a60(a, &curLeft, &ray, &tmpNormal, &contact1, 3);
	if (hitLeft2)
		curLeft.y = contact1.y;
	else if (height2 > -1000.0f) {
		if (FABS(curLeft.y - a->unk0x0c.y) > limit1)
			curLeft.y = a->unk0x0c.y;
		else
			curLeft.y = height2;
	}
	else
		curLeft.y = a->unk0x0c.y;
	ray.x = 0.0f;
	ray.y = -8.0f;
	ray.z = 0.0f;
	theAlong.x = dirVec.x + a->unk0x0c.x;
	theAlong.z = dirVec.z + a->unk0x0c.z;
	theAlong.y = a->unk0x0c.y + 1.2f;
	height2 = FUN_00881a12(&theAlong, 4.0f);
	if (height2 > g_unk0x05de1ca0)
		ray.y = height2 - theAlong.y;
	else
		ray.y = -8.0f;
	hitRight1 = FUN_00428a60(a, &theAlong, &ray, &tmpNormal, &contact1, 3);
	if (hitRight1)
		theAlong.y = contact1.y;
	else if (height2 > g_unk0x05de1ca0) {
		if (FABS(theAlong.y - a->unk0x0c.y) > limit1)
			theAlong.y = a->unk0x0c.y;
		else
			theAlong.y = height2;
	}
	else
		theAlong.y = a->unk0x0c.y;
	FUN_0042b930(&curLeft, &theAlong, 0xffffffff, 0xff000000);
	theAlong.x -= curLeft.x;
	theAlong.y -= curLeft.y;
	theAlong.z -= curLeft.z;
	ray.x = 0.0f;
	ray.y = -8.0f;
	ray.z = 0.0f;
	COPY_ROW(dirVec, a->unk0x0c, 2);
	dirVec.x *= radius;
	dirVec.y *= radius;
	dirVec.z *= radius;
	back.x = a->unk0x0c.x - dirVec.x;
	back.z = a->unk0x0c.z - dirVec.z;
	back.y = a->unk0x0c.y + 2.0f;
	height2 = FUN_00881a12(&back, 4.0f);
	if (height2 > g_unk0x05de1ca0)
		ray.y = height2 - back.y;
	else
		ray.y = -8.0f;
	onBack = FUN_00428a60(a, &back, &ray, &tmpNormal, &contact1, 3);
	if (onBack)
		back.y = contact1.y;
	else if (height2 > g_unk0x05de1ca0) {
		if (FABS(back.y - a->unk0x0c.y) > limit1)
			back.y = a->unk0x0c.y;
		else
			back.y = height2;
	}
	else
		back.y = a->unk0x0c.y;
	ray.x = 0.0f;
	ray.y = -8.0f;
	ray.z = 0.0f;
	tmpFront.x = dirVec.x + a->unk0x0c.x;
	tmpFront.z = dirVec.z + a->unk0x0c.z;
	tmpFront.y = a->unk0x0c.y + 2.0f;
	height2 = FUN_00881a12(&tmpFront, 4.0f);
	if (height2 > g_unk0x05de1ca0)
		ray.y = height2 - tmpFront.y;
	else
		ray.y = -8.0f;
	onFront = FUN_00428a60(a, &tmpFront, &ray, &tmpNormal, &contact1, 3);
	if (onFront)
		tmpFront.y = contact1.y;
	else if (height2 > g_unk0x05de1ca0) {
		if (FABS(tmpFront.y - a->unk0x0c.y) > limit1)
			tmpFront.y = a->unk0x0c.y;
		else
			tmpFront.y = height2;
	}
	else
		tmpFront.y = a->unk0x0c.y;
	FUN_0042b930(&back, &tmpFront, 0xffff0000, 0xff00ff00);
	tmpFront.x -= back.x;
	tmpFront.y -= back.y;
	tmpFront.z -= back.z;
	FUN_00881810(&tmpFront);
	FUN_00881810(&theAlong);
	theCross.x = tmpFront.y * theAlong.z - tmpFront.z * theAlong.y;
	theCross.y = tmpFront.z * theAlong.x - tmpFront.x * theAlong.z;
	theCross.z = tmpFront.x * theAlong.y - tmpFront.y * theAlong.x;
	tmpFront.x = sin(a->unk0x50);
	tmpFront.y = 0.0f;
	tmpFront.z = cos(a->unk0x50);
	FUN_00881810(&theCross);
	dot1 = theCross.x * tmpFront.x + theCross.y * tmpFront.y + theCross.z * tmpFront.z;
	tmpFront.x -= dot1 * theCross.x;
	tmpFront.y -= dot1 * theCross.y;
	tmpFront.z -= dot1 * theCross.z;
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

// The keys move the stick of the figure.
// FUNCTION: ISLAND2 0x0086ed27
void FUN_0086ed27(struct sUnk0086ed27* a)
{
	int pressedY;
	int pressedX;
	int x;
	int pedal;

	x = a->unk0x08;
	pedal = a->unk0x10;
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
	a->unk0x10 = pedal;
	a->unk0x14 = g_unk0x009749c8[a->unk0x10] - 128.0f;
	a->unk0x08 = x;
	a->unk0x0c = g_unk0x009749c8[a->unk0x08] - 128.0f;
}

// Turns the stick into a direction as the camera sees it.
// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x0086eef4
unsigned char FUN_0086eef4(struct sUnk0086ed27* a)
{
	struct sUnk0041f9c9 joyPad;
	unsigned char moving;

	moving = 0;
	if (a->unk0x00 != 1 && a->unk0x00 != 31 && a->unk0x00 != 87) {
		FUN_0041f9c9(0, &joyPad);
		a->unk0x50.x = 0.0f;
		a->unk0x50.y = 0.0f;
		a->unk0x50.z = 0.0f;
		a->unk0x4c = 0.0f;
		FUN_0086ed27(a);
		if (joyPad.unk0x04 > 32 || joyPad.unk0x04 < -32 || joyPad.unk0x08 > 32 || joyPad.unk0x08 < -32) {
			a->unk0x0c = joyPad.unk0x04;
			a->unk0x14 = joyPad.unk0x08;
		}
		if (a->unk0x0c > 32.0f || a->unk0x0c < -32.0f || a->unk0x14 > 32.0f || a->unk0x14 < -32.0f) {
			a->unk0x50.x += a->unk0x0c * 1.0f / 128.0f * g_unk0x009ccb18.unk0x24.x;
			a->unk0x50.z += -(a->unk0x14 * 1.0f / 128.0f) * g_unk0x009ccb18.unk0x3c.z;
			a->unk0x50.x += -(a->unk0x14 * 1.0f / 128.0f) * g_unk0x009ccb18.unk0x3c.x;
			a->unk0x50.z += a->unk0x0c * 1.0f / 128.0f * g_unk0x009ccb18.unk0x24.z;
			a->unk0x50.y = 0.0f;
			a->unk0x4c = sqrt(a->unk0x50.x * a->unk0x50.x + a->unk0x50.y * a->unk0x50.y + a->unk0x50.z * a->unk0x50.z);
			FUN_00881810(&a->unk0x50);
			if (a->unk0x4c > 1.0f)
				a->unk0x4c = 1.0f;
			moving = 1;
		}
	}
	if (a->unk0x00 == 26 || a->unk0x00 == 28 || a->unk0x00 == 55 || a->unk0x00 == 56)
		moving = 0;
	return moving;
}

// Goes on with the animation of the figure. Returns the number of the next one, or 0.
// Unused space: unused, which is set and never read.
// FUNCTION: ISLAND2 0x0086f12f
unsigned char FUN_0086f12f(struct sUnk0086ed27* a, struct sUnk00401b8e* b)
{
	unsigned char next;
	float rate;

	next = 0;
	rate = 1.0f;
	switch (a->unk0x00) {
	case 27:
		if (a->unk0x4c >= 0.01f)
			next = 8;
		if (FUN_0042332b(b->unk0x08) != 58)
			FUN_004232a3(b->unk0x08, 58, 0.0f);
		a->unk0x28 += 1.0f;
		if (a->unk0x28 > 1000.0f) {
			struct Vector3 right;
			struct Vector3 look;

			next = 3;
			a->unk0x28 = 0.0f;
			look.x = -g_unk0x009ccb18.unk0x3c.x;
			look.y = -g_unk0x009ccb18.unk0x3c.y;
			look.z = -g_unk0x009ccb18.unk0x3c.z;
			COPY_ROW(right, b->unk0x0c, 0);
			if (right.x * look.x + right.y * look.y + right.z * look.z < 0.0f)
				a->unk0x06 = 1;
			else
				a->unk0x06 = 0;
		}
		if (g_unk0x00975e80 & 32 && FUN_00411495(89) != 17 && FUN_00411495(89) != 3)
			next = 2;
		a->unk0x01 = 0;
		if (FUN_0042332b(b->unk0x08) == 58)
			rate = 0.666f;
		else
			rate = 0.0f;
		HideBoard();
		break;
	case 3:
		if (a->unk0x06) {
			struct Vector3 right;
			struct Vector3 look;

			look.x = -g_unk0x009ccb18.unk0x3c.x;
			look.y = -g_unk0x009ccb18.unk0x3c.y;
			look.z = -g_unk0x009ccb18.unk0x3c.z;
			COPY_ROW(right, b->unk0x0c, 0);
			if (right.x * look.x + right.y * look.y + right.z * look.z < 0.0f)
				b->unk0x50 += PER_FRAME(0.174532f);
			else
				a->unk0x06 = 0;
		}
		else {
			struct Vector3 right;
			struct Vector3 look;

			look.x = -g_unk0x009ccb18.unk0x3c.x;
			look.y = -g_unk0x009ccb18.unk0x3c.y;
			look.z = -g_unk0x009ccb18.unk0x3c.z;
			COPY_ROW(right, b->unk0x0c, 0);
			if (right.x * look.x + right.y * look.y + right.z * look.z > 0.0f)
				b->unk0x50 -= PER_FRAME(0.174532f);
			else
				a->unk0x06 = 0;
		}
		FUN_004221e4(&b->unk0x0c, 0.0f, b->unk0x50, 0.0f, b->unk0x0c.x, b->unk0x0c.y, b->unk0x0c.z);
		FUN_0042a1a0(g_unk0x05de1ce4);
		break;
	case 11:
		a->unk0x4c = 0.0f;
		a->unk0x38 = 0.0f;
		a->unk0x44 = g_unk0x009749a0;
		break;
	case 12:
		a->unk0x4c = 0.0f;
		break;
	case 37:
		a->unk0x4c = 0.0f;
		rate = 1.0f;
		break;
	case 28:
		a->unk0x50.x = 0.0f;
		a->unk0x50.y = 0.0f;
		a->unk0x50.z = 0.0f;
		a->unk0x4c = 0.0f;
		rate = 1.0f;
		a->unk0x03 = FUN_0042336a(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 1.0f);
		break;
	case 8:
		if (g_unk0x00975e80 & 32 && FUN_00411495(89) != 17 && FUN_00411495(89) != 3) {
			next = 1;
			a->unk0x02 = 0;
			a->unk0x38 = 0.0f;
			a->unk0x44 = g_unk0x009749a0;
			a->unk0x3c = ACTOR_HEIGHT(b);
		}
		if (a->unk0x4c < 0.01f)
			next = 27;
		else if (a->unk0x4c > 0.05f)
			next = 13;
		a->unk0x01 = 0;
		rate = 1.0f;
		FUN_00870396(b, a->unk0x00);
		break;
	case 13:
		if (g_unk0x00975e80 & 32 && FUN_00411495(89) != 17 && FUN_00411495(89) != 3) {
			next = 1;
			a->unk0x02 = 0;
			a->unk0x38 = 0.0f;
			a->unk0x44 = g_unk0x009749a0;
			a->unk0x3c = ACTOR_HEIGHT(b);
		}
		if (a->unk0x4c < 0.05f)
			next = 8;
		else if (a->unk0x4c >= 0.4f)
			next = 36;
		a->unk0x01 = 0;
		rate = 1.0f;
		FUN_00870396(b, a->unk0x00);
		break;
	case 36:
	case 63:
	case 64:
		if (g_unk0x00975e80 & 32 && FUN_00411495(89) != 17 && FUN_00411495(89) != 3) {
			next = 1;
			a->unk0x02 = 0;
			a->unk0x38 = 0.0f;
			a->unk0x44 = g_unk0x009749a0;
			a->unk0x3c = ACTOR_HEIGHT(b);
		}
		a->unk0x2c += 1.0f;
		if (a->unk0x4c < 0.4f && a->unk0x2c > 200.0f) {
			next = 48;
			a->unk0x2c = 0.0f;
		}
		else if (a->unk0x4c < 0.4f && a->unk0x2c < 200.0f) {
			next = 13;
			a->unk0x2c = 0.0f;
		}
		if (a->unk0x1c > 96.0f && a->unk0x00 != 64 && a->unk0x00 != 63)
			next = 64;
		else if (a->unk0x1c < -96.0f && a->unk0x00 != 63 && a->unk0x00 != 64)
			next = 63;
		else if (a->unk0x1c > -32.0f && a->unk0x1c < 32.0f && a->unk0x00 != 36)
			next = 36;
		a->unk0x01 = 0;
		rate = 1.25f;
		FUN_00870396(b, a->unk0x00);
		break;
	case 66:
		a->unk0x01 = 0;
		rate = 1.25f;
		FUN_00870396(b, a->unk0x00);
		break;
	case 48:
		COPY_ROW(a->unk0x50, b->unk0x0c, 2);
		rate = 1.2f;
		a->unk0x4c = 0.1f;
		a->unk0x01 = 0;
		if (FUN_0042333f(b->unk0x08) <= 10.0f)
			FUN_0042a1a0(g_unk0x05de1cc0);
		break;
	case 26:
		COPY_ROW(a->unk0x50, b->unk0x0c, 2);
		a->unk0x50.x *= 2.0f;
		a->unk0x50.y *= 2.0f;
		a->unk0x50.z *= 2.0f;
		a->unk0x4c = 0.05f;
		a->unk0x50.x = -a->unk0x50.x;
		a->unk0x50.y = -a->unk0x50.y;
		a->unk0x50.z = -a->unk0x50.z;
		if (a->unk0x38 != 0.0f) {
			float half1;
			float t2;
			float v;
			float dist;

			a->unk0x38 += PER_FRAME(0.01f);
			v = SCALED(a->unk0x38, g_unk0x05de1da4);
			a->unk0x48 = v + a->unk0x44;
			t2 = SQUARE(a->unk0x38);
			half1 = g_unk0x05de1da4 * t2 * 0.5f;
			dist = SCALED(a->unk0x48, a->unk0x38);
			a->unk0x40 = dist + a->unk0x3c + half1;
		}
		a->unk0x01 = 0;
		rate = 1.0f;
		break;
	case 55:
		if (!a->unk0x07 && a->unk0x4c >= 0.01f)
			next = 8;
		HideBoard();
		{
			struct Vector3 up;

			COPY_ROW(up, b->unk0x0c, 1);
			if (up.y < 0.9f) {
				a->unk0x50.x = up.x;
				a->unk0x50.y = 0.0f;
				a->unk0x50.z = up.z;
				FUN_00881810(&a->unk0x50);
			}
		}
		a->unk0x01 = 0;
		a->unk0x4c = 0.5f;
		rate = 1.0f;
		break;
	case 1:
		{
			struct sUnk00401b8e* blocked;
			struct Vector3 ray;
			int mask;
			struct Vector3 myPos;
			struct Vector3 curHitPos;
			struct Vector3 ahead;
			float theHalf;
			float t2;
			struct Vector3 right;
			float v;
			float newY1;
			float dist;
			struct Vector3 tmpNorm;
			float unused;

			a->unk0x04 = 0;
			mask = 1;
			unused = 0.0f;
			a->unk0x38 += PER_FRAME(0.1f);
			v = SCALED(a->unk0x38, g_unk0x05de1da4);
			a->unk0x48 = v + a->unk0x44;
			t2 = SQUARE(a->unk0x38);
			theHalf = g_unk0x05de1da4 * t2 * 0.5f;
			dist = SCALED(a->unk0x48, a->unk0x38);
			COPY_POSITION(myPos, b);
			newY1 = dist + a->unk0x3c + theHalf;
			if (FABS(newY1 - myPos.y) > 4.0f && newY1 - myPos.y <= 0.0f)
				newY1 = myPos.y - 4.0f;
			if (newY1 >= myPos.y) {
				blocked = 0;
				ray.x = 0.0f;
				ray.y = newY1 - myPos.y;
				ray.z = 0.0f;
				myPos.y += 4.0f;
				g_unk0x009d0cf4 = 1;
				blocked = FUN_00428210(b, &myPos, &ray, &tmpNorm, &curHitPos, mask, g_unk0x00974998, g_unk0x0097499c);
				if (!blocked)
					a->unk0x40 = newY1;
				else
					a->unk0x40 = curHitPos.y - ray.y - 4.0f;
			}
			else
				a->unk0x40 = newY1;
			right.x = g_unk0x009ccb18.unk0x24.x;
			right.z = g_unk0x009ccb18.unk0x24.z;
			ahead.x = g_unk0x009ccb18.unk0x3c.x;
			ahead.z = g_unk0x009ccb18.unk0x3c.z;
			if (a->unk0x02 == 1.0f)
				rate = 0.0f;
			else
				rate = 1.0f;
			a->unk0x01 = 0;
			if (g_unk0x00975e80 & 32 && FUN_00411495(89) != 17 && FUN_00411495(89) != 3) {
				next = 31;
				a->unk0x02 = 0;
				a->unk0x38 = PER_FRAME(0.1f);
				a->unk0x44 = g_unk0x009749a4;
				a->unk0x02 = 0;
				a->unk0x3c = a->unk0x40;
				FUN_0042a1a0(g_unk0x05de1d54);
			}
			if (!g_unk0x05de1d44) {
				FUN_0042a1a0(g_unk0x05de1d88);
				g_unk0x05de1d44 = 1;
			}
		}
		break;
	case 31:
		{
			struct sUnk00401b8e* blocked;
			struct Vector3 ray;
			int mask;
			struct Vector3 myPos;
			struct Vector3 hitPos;
			float part;
			float theSquare;
			float v;
			float newY1;
			float dist;
			struct Vector3 norm;

			mask = 1;
			a->unk0x38 += PER_FRAME(0.1f);
			v = SCALED(a->unk0x38, g_unk0x05de1da4);
			a->unk0x48 = v + a->unk0x44;
			theSquare = SQUARE(a->unk0x38);
			part = g_unk0x05de1da4 * theSquare * 0.5f;
			dist = SCALED(a->unk0x48, a->unk0x38);
			COPY_POSITION(myPos, b);
			newY1 = dist + a->unk0x3c + part;
			if (FABS(newY1 - myPos.y) > 4.0f && newY1 - myPos.y <= 0.0f)
				newY1 = myPos.y - 4.0f;
			if (newY1 >= myPos.y) {
				blocked = 0;
				ray.x = 0.0f;
				ray.y = newY1 - myPos.y;
				ray.z = 0.0f;
				myPos.y += 4.0f;
				g_unk0x009d0cf4 = 1;
				blocked = FUN_00428210(b, &myPos, &ray, &norm, &hitPos, mask, g_unk0x00974998, g_unk0x0097499c);
				if (!blocked)
					a->unk0x40 = newY1;
				else
					a->unk0x40 = hitPos.y - ray.y - 4.0f;
			}
			else
				a->unk0x40 = newY1;
			if (a->unk0x02)
				rate = 0.0f;
			else
				rate = 1.0f;
			a->unk0x01 = 0;
		}
		break;
	case 87:
		if (a->unk0x4c >= 0.4f)
			next = 36;
		if (g_unk0x05de1d44 == 1) {
			g_unk0x05de1d98 = FUN_00429560();
			switch (g_unk0x05de1d98) {
			case 0:
				FUN_0042a1a0(g_unk0x05de1d8c);
				break;
			case 1:
			case 8:
				FUN_0042a1a0(g_unk0x05de1d14);
				break;
			case 4:
				FUN_0042a1a0(g_unk0x05de1ce8);
				break;
			case 3:
				FUN_0042a1a0(g_unk0x05de1d24);
				break;
			case 6:
				FUN_0042a1a0(g_unk0x05de1d50);
				break;
			case 7:
				FUN_0042a1a0(g_unk0x05de1cb0);
				break;
			}
			g_unk0x05de1d44 = 2;
		}
		break;
	case 56:
		if (a->unk0x4c >= 0.01f)
			next = 8;
		break;
	}
	if (g_unk0x05de1d44 == 2 && a->unk0x00 != 87)
		g_unk0x05de1d44 = 0;
	if (FUN_0042332b(b->unk0x08) == 99) {
		a->unk0x50.x = 0.0f;
		a->unk0x50.y = 0.0f;
		a->unk0x50.z = 0.0f;
		rate = 1.5f;
	}
	if (rate != 0.0f)
		a->unk0x02 = FUN_0042336a(b->unk0x08, rate);
	return next;
}

// The keys move the stick of the camera.
// FUNCTION: ISLAND2 0x00870188
void FUN_00870188(struct sUnk0086ed27* a)
{
	int pressedY;
	int pressedX;
	int x;
	int pedal;

	x = a->unk0x18;
	pedal = a->unk0x20;
	pressedX = 0;
	pressedY = 0;
	if (g_unk0x00975e7c & 0x1000 && g_unk0x00975e7c & ~0x2000) {
		pressedX = 1;
		if (x <= 16)
			x -= 3;
		else
			x = 16;
		if (x <= 0)
			x = 0;
	}
	if (g_unk0x00975e7c & 0x2000 && g_unk0x00975e7c & ~0x1000) {
		pressedX = 1;
		if (x >= 16)
			x += 3;
		else
			x = 16;
		if (x >= 32)
			x = 32;
	}
	if (g_unk0x00975e7c & 0x4000 && g_unk0x00975e7c & ~0x8000) {
		pressedY = 1;
		if (pedal <= 16)
			pedal -= 3;
		else
			pedal = 16;
		if (pedal <= 0)
			pedal = 0;
	}
	if (g_unk0x00975e7c & 0x8000 && g_unk0x00975e7c & ~0x4000) {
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
	a->unk0x20 = pedal;
	a->unk0x24 = g_unk0x009749c8[a->unk0x20] - 128.0f;
	a->unk0x18 = x;
	a->unk0x1c = g_unk0x009749c8[a->unk0x18] - 128.0f;
}

// Plays the sound of a step.
// FUNCTION: ISLAND2 0x00870396
void FUN_00870396(struct sUnk00401b8e* a, int b)
{
	int add4 = UNSET_INT;
	int add3 = UNSET_INT;
	int add2 = UNSET_INT;
	int add1 = UNSET_INT;
	int snd4 = UNSET_INT;
	int snd3 = UNSET_INT;
	int snd2 = UNSET_INT;
	char choice;
	int snd1 = UNSET_INT;
	int frame;
	unsigned char thePlay;
	unsigned char second;

	thePlay = 0;
	second = 0;
	choice = 1;
	g_unk0x05de1d98 = FUN_00429560();
	frame = (int) FUN_0042333f(a->unk0x08);
	switch (b) {
	case 36:
	case 63:
	case 64:
	case 66:
		switch (g_unk0x05de1dac) {
		case 0:
			g_unk0x05de1cd8 = 0;
			if (frame >= 5) {
				g_unk0x05de1dac = 1;
				thePlay = 1;
			}
			break;
		case 1:
			if (frame >= 15) {
				g_unk0x05de1dac = 2;
				thePlay = 1;
			}
			break;
		case 2:
			if (g_unk0x05de1cd8)
				g_unk0x05de1dac = 0;
			break;
		}
		break;
	case 8:
	case 13:
		switch (g_unk0x05de1dac) {
		case 0:
			g_unk0x05de1cd8 = 0;
			if (frame >= 7) {
				g_unk0x05de1dac = 1;
				thePlay = 1;
			}
			break;
		case 1:
			if (frame >= 17) {
				g_unk0x05de1dac = 2;
				thePlay = 1;
			}
			break;
		case 2:
			if (g_unk0x05de1cd8)
				g_unk0x05de1dac = 0;
			break;
		}
		break;
	}
	if (thePlay) {
		switch (g_unk0x05de1d98) {
		case 0:
			switch (g_unk0x00974a6c[g_unk0x05de1da8]) {
			case 1:
				snd1 = g_unk0x05de1d7c;
				choice = 1;
				break;
			case 2:
				snd2 = g_unk0x05de1d80;
				choice = 2;
				break;
			case 3:
				snd3 = g_unk0x05de1d74;
				choice = 3;
				break;
			case 4:
				snd4 = g_unk0x05de1d78;
				choice = 4;
				break;
			}
			break;
		case 1:
			switch (g_unk0x00974a4c[g_unk0x05de1da8]) {
			case 1:
				snd1 = g_unk0x05de1d34;
				choice = 1;
				break;
			case 2:
				snd2 = g_unk0x05de1d40;
				choice = 2;
				break;
			case 3:
				snd3 = g_unk0x05de1d3c;
				choice = 3;
				break;
			case 4:
				snd4 = g_unk0x05de1d30;
				choice = 4;
				break;
			}
			break;
		case 8:
			second = 1;
			switch (g_unk0x00974a4c[g_unk0x05de1da8]) {
			case 1:
				snd1 = g_unk0x05de1d34;
				add1 = g_unk0x05de1d04;
				choice = 1;
				break;
			case 2:
				snd2 = g_unk0x05de1d40;
				add2 = g_unk0x05de1d00;
				choice = 2;
				break;
			case 3:
				snd3 = g_unk0x05de1d3c;
				add3 = g_unk0x05de1d0c;
				choice = 3;
				break;
			case 4:
				snd4 = g_unk0x05de1d30;
				add4 = g_unk0x05de1d08;
				choice = 4;
				break;
			}
			break;
		case 4:
			switch (g_unk0x00974a8c[g_unk0x05de1da8]) {
			case 1:
				snd1 = g_unk0x05de1d6c;
				choice = 1;
				break;
			case 2:
				snd2 = g_unk0x05de1d68;
				choice = 2;
				break;
			case 3:
				snd3 = g_unk0x05de1d60;
				choice = 3;
				break;
			case 4:
				snd4 = g_unk0x05de1d5c;
				choice = 4;
				break;
			}
			break;
		case 3:
			switch (g_unk0x00974a7c[g_unk0x05de1da8]) {
			case 1:
				snd1 = g_unk0x05de1cf8;
				choice = 1;
				break;
			case 2:
				snd2 = g_unk0x05de1cf4;
				choice = 2;
				break;
			case 3:
				snd3 = g_unk0x05de1cf0;
				choice = 3;
				break;
			case 4:
				snd4 = g_unk0x05de1cec;
				choice = 4;
				break;
			}
			break;
		case 5:
			snd1 = g_unk0x05de1d38;
			choice = 1;
			break;
		case 6:
			switch (g_unk0x00974a5c[g_unk0x05de1da8]) {
			case 1:
				snd1 = g_unk0x05de1cd4;
				choice = 1;
				break;
			case 2:
				snd2 = g_unk0x05de1cd0;
				choice = 2;
				break;
			case 3:
				snd3 = g_unk0x05de1ccc;
				choice = 3;
				break;
			case 4:
				snd4 = g_unk0x05de1cc8;
				choice = 4;
				break;
			}
			break;
		case 7:
			switch (g_unk0x00974aac[g_unk0x05de1da8]) {
			case 1:
				snd1 = g_unk0x05de1cb8;
				choice = 1;
				break;
			case 2:
				snd2 = g_unk0x05de1cb4;
				choice = 2;
				break;
			case 3:
				snd3 = g_unk0x05de1cc4;
				choice = 3;
				break;
			case 4:
				snd4 = g_unk0x05de1cbc;
				choice = 4;
				break;
			}
			break;
		case 9:
			switch (g_unk0x00974a5c[g_unk0x05de1da8]) {
			case 1:
				snd1 = g_unk0x05de1cb8;
				choice = 1;
				break;
			case 2:
				snd2 = g_unk0x05de1cb4;
				choice = 2;
				break;
			case 3:
				snd3 = g_unk0x05de1cc4;
				choice = 3;
				break;
			case 4:
				snd4 = g_unk0x05de1cbc;
				choice = 4;
				break;
			}
			break;
		case 10:
			switch (g_unk0x00974a5c[g_unk0x05de1da8]) {
			case 1:
				snd1 = g_unk0x05de1cb8;
				choice = 1;
				break;
			case 2:
				snd2 = g_unk0x05de1cb4;
				choice = 2;
				break;
			case 3:
				snd3 = g_unk0x05de1cc4;
				choice = 3;
				break;
			case 4:
				snd4 = g_unk0x05de1cbc;
				choice = 4;
				break;
			}
			break;
		default:
			snd1 = g_unk0x05de1d38;
			break;
		}
		g_unk0x05de1da8++;
		thePlay = 0;
		if (g_unk0x05de1da8 > 15)
			g_unk0x05de1da8 = 0;
		switch (choice) {
		case 1:
			FUN_0042a1a0(snd1);
			if (second)
				FUN_0042a1a0(add1);
			break;
		case 2:
			FUN_0042a1a0(snd2);
			if (second)
				FUN_0042a1a0(add2);
			break;
		case 3:
			FUN_0042a1a0(snd3);
			if (second)
				FUN_0042a1a0(add3);
			break;
		case 4:
			FUN_0042a1a0(snd4);
			if (second)
				FUN_0042a1a0(add4);
			break;
		default:
			FUN_0042a1a0(snd1);
			break;
		}
	}
}

// Moves the camera behind the figure.
// Unused space: curNone, always and unused, which are set and never read.
// FUNCTION: ISLAND2 0x00870ac7
void FUN_00870ac7(struct sUnk00424c9c* a, struct Matrix4* b, int c, unsigned char d, float e, struct sUnk0086ed27* f)
{
	struct Vector3 oldPosVec;
	int curNone;
	struct Vector3 step;
	struct Vector3 myFlat;
	struct Vector3 theDiff;
	int always;
	float theDist;
	struct Vector3 theTarget;
	int theMoved;
	float top;
	float min;
	int curButtons;
	float up;
	float lengthSq;
	struct sUnk0041f9c9 stick;
	float low1;
	int unused;
	struct Vector3 norm;

	always = 1;
	theMoved = 0;
	curNone = 0;
	unused = 0;
	FUN_00870188(f);
	oldPosVec = a->unk0x0c;
	curButtons = FUN_0041ff75(&stick);
	theDiff.x = a->unk0x00.x - a->unk0x0c.x;
	theDiff.y = a->unk0x00.y - a->unk0x0c.y;
	theDiff.z = a->unk0x00.z - a->unk0x0c.z;
	myFlat = theDiff;
	myFlat.y = 0.0f;
	theDist = sqrt(myFlat.x * myFlat.x + myFlat.y * myFlat.y + myFlat.z * myFlat.z);
	up = theDiff.y;
	f->unk0x1c *= 0.25f;
	f->unk0x24 *= 0.25f;
	if (stick.unk0x04 || stick.unk0x08) {
		f->unk0x1c = stick.unk0x04;
		f->unk0x24 = stick.unk0x08;
	}
	f->unk0x1c *= 0.1f;
	f->unk0x24 *= 0.1f;
	SCALE_VECTOR(a->unk0x24, f->unk0x1c);
	theDiff.x -= a->unk0x24.x;
	theDiff.z -= a->unk0x24.z;
	SCALE_VECTOR(a->unk0x30, f->unk0x24);
	theDiff.y -= a->unk0x30.y;
	up = theDiff.y;
	if (curButtons & 32 || (g_unk0x00975e7c & 0x4000 && g_unk0x00975e7c & 0x8000)) {
		theDiff.x += a->unk0x3c.x;
		theDiff.z += a->unk0x3c.z;
		myFlat = theDiff;
		myFlat.y = 0.0f;
		theDist = sqrt(myFlat.x * myFlat.x + myFlat.y * myFlat.y + myFlat.z * myFlat.z);
		if (theDist < g_unk0x00974990)
			theDist = g_unk0x00974990;
	}
	else if (curButtons & 16 || (g_unk0x00975e7c & 0x1000 && g_unk0x00975e7c & 0x2000)) {
		theDiff.x -= a->unk0x3c.x;
		theDiff.z -= a->unk0x3c.z;
		myFlat = theDiff;
		myFlat.y = 0.0f;
		theDist = sqrt(myFlat.x * myFlat.x + myFlat.y * myFlat.y + myFlat.z * myFlat.z);
		if (theDist > g_unk0x00974994)
			theDist = g_unk0x00974994;
	}
	else if (theDist < g_unk0x00974990)
		theDist = g_unk0x00974990;
	else if (theDist > g_unk0x00974994)
		theDist = g_unk0x00974994;
	myFlat = theDiff;
	myFlat.y = 0.0f;
	FUN_00881810(&myFlat);
	myFlat.x *= theDist;
	myFlat.y *= theDist;
	myFlat.z *= theDist;
	theDiff.x = myFlat.x;
	theDiff.z = myFlat.z;
	theDiff.y = up;
	if (d == 2) {
		if (f->unk0x4c > 0.0f) {
			a->unk0x00.x += PER_FRAME(f->unk0x50.x);
			a->unk0x00.z += PER_FRAME(f->unk0x50.z);
		}
		else {
			a->unk0x00.x -= PER_FRAME(a->unk0x3c.x);
			a->unk0x00.z -= PER_FRAME(a->unk0x3c.z);
		}
		theDiff.x = a->unk0x00.x - a->unk0x0c.x;
		theDiff.y = a->unk0x00.y - a->unk0x0c.y;
		theDiff.z = a->unk0x00.z - a->unk0x0c.z;
		theDiff.y = up;
		myFlat = theDiff;
		myFlat.y = 0.0f;
		theDist = sqrt(myFlat.x * myFlat.x + myFlat.y * myFlat.y + myFlat.z * myFlat.z);
	}
	else if (d == 1) {
		float length;

		length = sqrt(f->unk0x50.x * f->unk0x50.x + f->unk0x50.y * f->unk0x50.y + f->unk0x50.z * f->unk0x50.z);
		if (length > 1.0f) {
			a->unk0x00.x += PER_FRAME(SCALED(a->unk0x3c.x, f->unk0x4c));
			a->unk0x00.z += PER_FRAME(SCALED(a->unk0x3c.z, f->unk0x4c));
		}
		else {
			a->unk0x00.x += PER_FRAME(a->unk0x3c.x);
			a->unk0x00.z += PER_FRAME(a->unk0x3c.z);
		}
		theDiff.x = a->unk0x00.x - a->unk0x0c.x;
		theDiff.y = a->unk0x00.y - a->unk0x0c.y;
		theDiff.z = a->unk0x00.z - a->unk0x0c.z;
		theDiff.y = up;
		myFlat = theDiff;
		myFlat.y = 0.0f;
		theDist = sqrt(myFlat.x * myFlat.x + myFlat.y * myFlat.y + myFlat.z * myFlat.z);
	}
	a->unk0x00.x = theDiff.x + a->unk0x0c.x;
	a->unk0x00.y = theDiff.y + a->unk0x0c.y;
	a->unk0x00.z = theDiff.z + a->unk0x0c.z;
	step.x = a->unk0x0c.x - b->x;
	step.y = a->unk0x0c.y - b->y;
	step.z = a->unk0x0c.z - b->z;
	step.y = 0.0f;
	lengthSq = step.x * step.x + step.y * step.y + step.z * step.z;
	if (lengthSq > 0.0064f)
		theMoved = 1;
	a->unk0x0c.x = g_unk0x00974ad0.x + b->x;
	a->unk0x0c.y = g_unk0x00974ad0.y + b->y;
	a->unk0x0c.z = g_unk0x00974ad0.z + b->z;
	{
		struct sUnk00401b8e* me;
		struct Vector3 theHighPos;
		float ground;
		struct sUnk00401b8e* across;
		struct sUnk00401b8e* hitLow;
		struct Vector3 contact3;
		int state;
		int follows;
		float oldY;
		struct Vector3 contact2;
		struct sUnk00401b8e* blocked1;
		float rise;
		float factor;
		struct Vector3 copy;
		int isPlayer1;
		struct sUnk00401b8e* hitHigh;
		int theOver;
		float change;
		int rises;
		int theBelow;
		struct Vector3 myAbove;

		change = 0.1f;
		theBelow = 0;
		theOver = 0;
		state = 0;
		follows = 0;
		rises = 0;
		theTarget.x = a->unk0x0c.x;
		theTarget.y = a->unk0x0c.y;
		theTarget.z = a->unk0x0c.z;
		isPlayer1 = 0;
		rise = a->unk0x0c.y - oldPosVec.y;
		if (rise > 0.1) {
			if (g_unk0x00979ca0)
				rise = PER_FRAME(0.08f) * rise;
			else
				rise = PER_FRAME(0.1f) * rise;
			follows = 1;
		}
		else
			rise = 0.0f;
		a->unk0x0c.y += rise;
		a->unk0x00.y = up + a->unk0x0c.y;
		theTarget.y = a->unk0x0c.y + 1.0f;
		if (g_unk0x00979ca0)
			min = 10.0f;
		else
			min = 5.6f;
		myAbove = a->unk0x00;
		myAbove.y = min + a->unk0x0c.y;
		ground = FUN_00881a12(&myAbove, 0.0f);
		if (ground == -1.0e38f)
			ground = 0.0f;
		ground -= a->unk0x0c.y;
		if (ground < 0.0f)
			ground = 0.0f;
		min += ground;
		if (g_unk0x00979ca0) {
			low1 = 11.6f;
			top = 28.0f;
		}
		else {
			low1 = 9.6f;
			top = 28.0f;
		}
		if (min >= top)
			min = top - 4.0f;
		FUN_0042ba00(&theTarget, 1, 3.0f, 0xff00ff00);
		step.x = a->unk0x00.x - theTarget.x;
		step.y = a->unk0x00.y - theTarget.y;
		step.z = a->unk0x00.z - theTarget.z;
		oldY = step.y;
		blocked1 = FUN_00428210(g_unk0x009ccb00, &theTarget, &step, &norm, &contact2, 0xc3, 1.0f, 1.0f);
		me = FUN_00429570();
		if (blocked1) {
			isPlayer1 = blocked1 == me;
			if (isPlayer1)
				change = 0.25f;
			else
				change = 0.05f;
			step.y = oldY + 4.0f;
			if (step.y > top) {
				step.y = top;
				hitHigh = me;
			}
			else
				hitHigh = FUN_00428210(g_unk0x009ccb00, &theTarget, &step, &norm, &theHighPos, 0xc3, 1.0f, 1.0f);
			step.y = oldY - 4.0f;
			if (step.y < 9.6f) {
				step.y = 9.6f;
				hitLow = me;
			}
			else
				hitLow = FUN_00428210(g_unk0x009ccb00, &theTarget, &step, &norm, &myAbove, 0xc3, 1.0f, 1.0f);
			if (hitHigh && !hitLow) {
				state = 8;
				if (g_unk0x05de1db0 > 0.0f)
					g_unk0x05de1db0 = 0.0f;
				g_unk0x05de1db0 -= change;
			}
			else if (hitLow && !hitHigh) {
				state = 9;
				if (g_unk0x05de1db0 < 0.0f)
					g_unk0x05de1db0 = 0.0f;
				g_unk0x05de1db0 += change;
			}
			else if (hitHigh && hitLow) {
				step.y = top;
				if (step.y > oldY) {
					hitHigh = FUN_00428210(g_unk0x009ccb00, &theTarget, &step, &norm, &theHighPos, 0xc3, 1.0f, 1.0f);
					theOver = 0;
				}
				else {
					hitHigh = me;
					theOver = 1;
				}
				step.y = min;
				if (step.y < oldY) {
					hitLow = FUN_00428210(g_unk0x009ccb00, &theTarget, &step, &norm, &myAbove, 0xc3, 1.0f, 1.0f);
					theBelow = 0;
				}
				else {
					hitHigh = me;
					theBelow = 1;
				}
				if (hitHigh && hitLow) {
					copy = step;
					step.y = 0.0f;
					FUN_00881810(&step);
					step.x *= 1.0f;
					step.y *= 1.0f;
					step.z *= 1.0f;
					step.y = top;
					hitHigh = FUN_00428210(g_unk0x009ccb00, &theTarget, &step, &norm, &theHighPos, 0xc3, 1.0f, 1.0f);
					if (!hitHigh) {
						state = 4;
						if (g_unk0x05de1db0 < 0.0f)
							g_unk0x05de1db0 = 0.0f;
						g_unk0x05de1db0 += change;
						rises = 1;
					}
					else if (1) {
						step = copy;
						step.y = min;
						across = FUN_00428210(g_unk0x009ccb00, (struct Vector3*) a, &step, &norm, &contact3, 0xc3, 1.0f, 1.0f);
						copy.z = 0.0f;
						copy.x = copy.z;
						copy.y = top;
						hitHigh = FUN_00428210(g_unk0x009ccb00, &theTarget, &copy, &norm, &theHighPos, 0xc3, 0.4f, 0.4f);
						if (hitHigh == me && !across) {
							state = 14;
							a->unk0x00.y = min + a->unk0x0c.y;
							g_unk0x05de1db0 = 0.0f;
						}
						else {
							state = 5;
							g_unk0x05de1db0 = 0.0f;
						}
					}
					else {
						state = 99;
						g_unk0x05de1db0 = 0.0f;
					}
				}
				else if (hitHigh) {
					state = 6;
					if (g_unk0x05de1db0 > 0.0f)
						g_unk0x05de1db0 = 0.0f;
					g_unk0x05de1db0 -= change;
				}
				else {
					state = 7;
					if (g_unk0x05de1db0 < 0.0f)
						g_unk0x05de1db0 = 0.0f;
					g_unk0x05de1db0 += change;
				}
			}
		}
		else {
			step.y = oldY + 4.0f;
			if (step.y > top) {
				step.y = top;
				hitHigh = 0;
			}
			else
				hitHigh = FUN_00428210(g_unk0x009ccb00, &theTarget, &step, &norm, &theHighPos, 0xc3, 1.0f, 1.0f);
			step.y = oldY - 4.0f;
			if (step.y < min) {
				step.y = min;
				hitLow = 0;
			}
			else
				hitLow = FUN_00428210(g_unk0x009ccb00, &theTarget, &step, &norm, &myAbove, 0xc3, 1.0f, 1.0f);
			if (hitHigh && hitLow) {
				state = 15;
				g_unk0x05de1db0 = 0.0f;
			}
			else if (hitHigh) {
				state = 8;
				if (g_unk0x05de1db0 > 0.0f)
					g_unk0x05de1db0 = 0.0f;
				g_unk0x05de1db0 -= 0.025f;
			}
			else if (hitLow) {
				state = 9;
				if (g_unk0x05de1db0 < 0.0f)
					g_unk0x05de1db0 = 0.0f;
				g_unk0x05de1db0 += 0.025f;
			}
			else if (low1 + a->unk0x0c.y < a->unk0x00.y && theMoved) {
				state = 10;
				if (g_unk0x05de1db0 > 0.0f)
					g_unk0x05de1db0 = 0.0f;
				g_unk0x05de1db0 -= 0.05f;
			}
			else if (min + a->unk0x0c.y > a->unk0x00.y && theMoved) {
				state = 11;
				if (g_unk0x05de1db0 < 0.0f)
					g_unk0x05de1db0 = 0.0f;
				g_unk0x05de1db0 += 0.05f;
			}
			else if (FABS(g_unk0x05de1db0) > 0.1f) {
				state = 12;
				g_unk0x05de1db0 *= 0.8f;
			}
			else {
				state = 13;
				g_unk0x05de1db0 = 0.0f;
			}
		}
		if (g_unk0x05de1db0 > 1.0)
			g_unk0x05de1db0 = 1.0f;
		else if (g_unk0x05de1db0 < -1.0f)
			g_unk0x05de1db0 = -1.0f;
		if (isPlayer1)
			factor = 2.0f;
		else
			factor = 1.0f;
		if (g_unk0x05de1db0 > 0.0f)
			a->unk0x00.y += 0.8f * g_unk0x05de1db0 * factor;
		else if (g_unk0x05de1db0 < 0.0f)
			a->unk0x00.y += 0.8f * g_unk0x05de1db0 * factor;
		copy.x = a->unk0x00.x - a->unk0x0c.x;
		copy.y = a->unk0x00.y - a->unk0x0c.y;
		copy.z = a->unk0x00.z - a->unk0x0c.z;
		if (copy.y > top)
			a->unk0x00.y = top + a->unk0x0c.y;
		else if (copy.y < min)
			a->unk0x00.y = min + a->unk0x0c.y;
		step.x = a->unk0x00.x - a->unk0x0c.x;
		step.y = a->unk0x00.y - a->unk0x0c.y;
		step.z = a->unk0x00.z - a->unk0x0c.z;
		step.y = 0.0f;
		FUN_00881810(&step);
		step.x *= theDist;
		step.y *= theDist;
		step.z *= theDist;
		a->unk0x00.x = step.x + a->unk0x0c.x;
		a->unk0x00.z = step.z + a->unk0x0c.z;
	}
}

// FUNCTION: ISLAND2 0x00871d51
void FUN_00871d51(struct sUnk00424c9c* a, struct Matrix4* b, struct sUnk0086ed27* c)
{
	a->unk0x0c.x += PER_FRAME(c->unk0x50.x);
	a->unk0x0c.z += PER_FRAME(c->unk0x50.z);
	a->unk0x00.x += PER_FRAME(c->unk0x50.x);
	a->unk0x00.z += PER_FRAME(c->unk0x50.z);
}

// Unproven: the parentheses in the products and the empty ifs. The code shows a jump there; what they held is lost.
// FUNCTION: ISLAND2 0x00871db4
int FUN_00871db4(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00871db4* pThis;
	struct sUnk00401b8e* obstacle;
	struct Vector3 dir;
	float height2;
	struct Vector3 probe;
	unsigned char newAnim;
	int one1;
	float startY2;
	struct Vector3 tmpPos;
	unsigned char active = UNSET_CHAR;
	struct Vector3 tmpNorm;
	float myHeight;
	unsigned char theCamera;
	struct Vector3 down;
	struct sUnk00401b8e* hitDown;
	float ground2;
	float dist;
	struct Vector3 contact;
	struct Vector3 theMove;
	struct sUnk00401b8e* myHit;
	struct Vector3 look;

	newAnim = 0;
	theCamera = 0;
	one1 = 1;
	ground2 = -1.0e38f;
	pThis = (struct sUnk00871db4*) b;
	myHit = 0;
	obstacle = NULL;
	hitDown = 0;
	g_unk0x00974cf8 = 576.0f;
	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc || pThis->unk0x18.unk0x00 != g_unk0x009749b8) {
		pThis->unk0x18.unk0x28 = 0.0f;
		pThis->unk0x18.unk0x4c = 0.0f;
		pThis->unk0x18.unk0x07 = 0;
		if (g_unk0x009749b8 == 37) {
			pThis->unk0x18.unk0x38 = 0.0f;
			pThis->unk0x18.unk0x3c = 0.0f;
			pThis->unk0x18.unk0x40 = 0.0f;
			pThis->unk0x18.unk0x44 = 0.0f;
			pThis->unk0x18.unk0x48 = 0.0f;
		}
		if (g_unk0x009749b8 == 1) {
			pThis->unk0x18.unk0x00 = g_unk0x009749b8;
			pThis->unk0x18.unk0x38 = 0.0f;
			pThis->unk0x18.unk0x44 = g_unk0x009749a0;
			pThis->unk0x18.unk0x3c = ACTOR_HEIGHT(a);
			pThis->unk0x18.unk0x40 = pThis->unk0x18.unk0x3c + 2.0f;
			if (g_unk0x05de1d94) {
				COPY_ROW(pThis->unk0x18.unk0x50, g_unk0x05de1d94->unk0x0c, 2);
				g_unk0x05de1d94 = NULL;
			}
		}
		else if (g_unk0x009749b8) {
			if (g_unk0x009749b8 == 27) {
				pThis->unk0x18.unk0x38 = 0.0f;
				pThis->unk0x18.unk0x3c = 0.0f;
				pThis->unk0x18.unk0x40 = 0.0f;
				pThis->unk0x18.unk0x44 = 0.0f;
				pThis->unk0x18.unk0x48 = 0.0f;
			}
			pThis->unk0x18.unk0x00 = g_unk0x009749b8;
			g_unk0x009749b8 = 0;
		}
	}
	if (FUN_0042332b(a->unk0x08) != pThis->unk0x18.unk0x00 && FUN_0042332b(a->unk0x08) != 58)
		FUN_004232a3(a->unk0x08, pThis->unk0x18.unk0x00, 0.0f);
	if (pThis->unk0x18.unk0x00 != 37 && pThis->unk0x18.unk0x00 != 28 && pThis->unk0x18.unk0x00 != 26 && pThis->unk0x18.unk0x00 != 2 && !pThis->unk0x18.unk0x07)
		active = FUN_0086eef4(&pThis->unk0x18);
	COPY_POSITION(tmpPos, a);
	g_unk0x009d0cf4 = 1;
	height2 = FUN_00881a12(&tmpPos, 4.0f);
	newAnim = FUN_0086f12f(&pThis->unk0x18, a);
	if (pThis->unk0x18.unk0x02 == 2) {
		g_unk0x05de1cd8 = 1;
		switch (pThis->unk0x18.unk0x00) {
		case 66:
			newAnim = 36;
			break;
		case 2:
			newAnim = 1;
			pThis->unk0x18.unk0x02 = 0;
			pThis->unk0x18.unk0x38 = 0.0f;
			pThis->unk0x18.unk0x44 = g_unk0x009749a0;
			pThis->unk0x18.unk0x3c = ACTOR_HEIGHT(a);
			pThis->unk0x18.unk0x40 = pThis->unk0x18.unk0x3c + 2.0f;
			break;
		case 26:
			newAnim = 27;
			pThis->unk0x18.unk0x38 = 0.0f;
			pThis->unk0x18.unk0x3c = 0.0f;
			pThis->unk0x18.unk0x40 = 0.0f;
			pThis->unk0x18.unk0x44 = 0.0f;
			pThis->unk0x18.unk0x48 = 0.0f;
			break;
		case 55:
			pThis->unk0x18.unk0x07 = 0;
			newAnim = 27;
			break;
		case 56:
			if (!pThis->unk0x18.unk0x04) {
				newAnim = 27;
				pThis->unk0x18.unk0x04 = 1;
			}
			else {
				newAnim = 1;
				pThis->unk0x18.unk0x02 = 0;
				pThis->unk0x18.unk0x04 = 0;
				pThis->unk0x18.unk0x4c += 0.1f;
				pThis->unk0x18.unk0x38 = 0.0f;
				pThis->unk0x18.unk0x44 = g_unk0x009749a0;
				pThis->unk0x18.unk0x3c = ACTOR_HEIGHT(a);
				pThis->unk0x18.unk0x40 = pThis->unk0x18.unk0x3c + 2.0f;
				COPY_ROW(pThis->unk0x18.unk0x50, a->unk0x0c, 2);
			}
			break;
		case 1:
			if (FUN_0042332b(a->unk0x08) == 99)
				FUN_004232a3(a->unk0x08, 98, 0.0f);
			break;
		case 37:
			FUN_0042a1a0(g_unk0x05de1d28);
			newAnim = 27;
			break;
		case 3:
		case 11:
		case 12:
		case 28:
		case 35:
		case 48:
		case 87:
			FUN_007ea057(a);
			newAnim = 27;
			break;
		}
	}
	if (pThis->unk0x18.unk0x03)
		HideBoard();
	if (g_unk0x00975e80 & 128 && pThis->unk0x18.unk0x00 != 1 && pThis->unk0x18.unk0x00 != 31 && pThis->unk0x18.unk0x00 != 87) {
		int action = FUN_008742d5(a);

		if (!action) {
		}
		else if (action == 1) {
			switch (pThis->unk0x18.unk0x00) {
			case 27:
				newAnim = 11;
				FUN_0042a1a0(g_unk0x05de1d4c);
				FUN_00873e90(14.0f, 42.0f);
				break;
			case 8:
				newAnim = 11;
				FUN_0042a1a0(g_unk0x05de1d4c);
				FUN_00873e90(14.0f, 42.0f);
				break;
			case 13:
				newAnim = 11;
				FUN_0042a1a0(g_unk0x05de1d4c);
				FUN_00873e90(14.0f, 42.0f);
				break;
			case 36:
			case 63:
			case 64:
				newAnim = 66;
				FUN_0042a1a0(g_unk0x05de1d70);
				FUN_00873e90(4.0f, 10.0f);
				break;
			}
		}
		else if (action == 2) {
			newAnim = 12;
			FUN_008750ca(10, 40);
		}
	}
	if (active && pThis->unk0x18.unk0x00 != 3 && pThis->unk0x18.unk0x00 != 26 && pThis->unk0x18.unk0x00 != 37) {
		struct Vector3 step;

		step.x = PER_FRAME(pThis->unk0x18.unk0x50.x);
		step.y = 0.0f;
		step.z = PER_FRAME(pThis->unk0x18.unk0x50.z);
		if (FSQRT(pThis->unk0x18.unk0x50.x * pThis->unk0x18.unk0x50.x + pThis->unk0x18.unk0x50.y * pThis->unk0x18.unk0x50.y + pThis->unk0x18.unk0x50.z * pThis->unk0x18.unk0x50.z) > 0.0f) {
			struct Vector3 right;
			struct Vector3 front;

			COPY_ROW(front, a->unk0x0c, 2);
			front.y = 0.0f;
			COPY_ROW(right, a->unk0x0c, 0);
			right.y = 0.0f;
			if (front.x * step.x + front.y * step.y + front.z * step.z > 0.9f)
				a->unk0x50 = atan2(step.x, step.z);
			else {
				float wanted;
				float part = UNSET_FLOAT;
				float current;

				current = a->unk0x50;
				wanted = atan2(step.x, step.z);
				wanted -= current;
				if (PER_FRAME(0.349064f) > wanted)
					part = FABS(wanted);
				else if (PER_FRAME(0.349064f) <= wanted)
					part = PER_FRAME(0.349064f);
				if (right.x * step.x + right.y * step.y + right.z * step.z > 0.0f)
					a->unk0x50 += part;
				else
					a->unk0x50 -= part;
			}
			FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
		}
	}
	else if (pThis->unk0x18.unk0x00 == 1 || pThis->unk0x18.unk0x00 == 31 || pThis->unk0x18.unk0x00 == 87)
		FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	{
		struct Vector3 start;
		struct Vector3 fallRay;
		struct Vector3 groundPos;
		struct Vector3 n2;

		fallRay.x = 0.0f;
		fallRay.y = -8.0f;
		fallRay.z = 0.0f;
		COPY_POSITION(tmpPos, a);
		if (pThis->unk0x18.unk0x00 == 1 || pThis->unk0x18.unk0x00 == 31) {
			float fall;

			fall = pThis->unk0x18.unk0x40 - a->unk0x0c.y;
			if (fall > -0.6f)
				fall = -0.6f;
			fallRay.x = 0.0f;
			fallRay.y = fall;
			fallRay.z = 0.0f;
			fallRay.x += PER_FRAME(pThis->unk0x18.unk0x50.x);
			fallRay.z += PER_FRAME(pThis->unk0x18.unk0x50.z);
		}
		else
			tmpPos.y += 4.0f;
		g_unk0x009d0cf4 = 1;
		start = tmpPos;
		myHit = FUN_00428210(a, &start, &fallRay, &n2, &groundPos, 3, g_unk0x00974998, g_unk0x0097499c);
		g_unk0x05de1d98 = FUN_00429560();
		if (myHit && fallRay.y < 0.0f && n2.y > 0.01f) {
			ground2 = groundPos.y;
			if (myHit) {
				if (pThis->unk0x18.unk0x38 != 0.0f && groundPos.y >= pThis->unk0x18.unk0x40) {
					tmpPos.y = groundPos.y;
					a->unk0x0c.y = tmpPos.y;
				}
				else if (pThis->unk0x18.unk0x38 == 0.0f) {
					tmpPos.y = groundPos.y;
					a->unk0x0c.y = tmpPos.y;
				}
			}
			if (myHit == FUN_00429570())
				g_unk0x05de1d9c = 0;
			else
				g_unk0x05de1d9c = 1;
		}
		else
			ground2 = height2;
	}
	if (pThis->unk0x18.unk0x38 != 0.0f) {
		if (pThis->unk0x18.unk0x40 > ground2)
			a->unk0x0c.y = (pThis->unk0x18.unk0x40);
		else if (pThis->unk0x18.unk0x40 - a->unk0x0c.y < 0.0f && pThis->unk0x18.unk0x40 < ground2) {
			a->unk0x0c.y = ground2;
			newAnim = 87;
			pThis->unk0x18.unk0x38 = 0.0f;
			pThis->unk0x18.unk0x3c = 0.0f;
			pThis->unk0x18.unk0x40 = 0.0f;
			pThis->unk0x18.unk0x44 = 0.0f;
			pThis->unk0x18.unk0x48 = 0.0f;
		}
	}
	else if (!myHit) {
		if (ground2 > g_unk0x05de1ca0)
			a->unk0x0c.y = ground2;
		else
			a->unk0x0c.y = g_unk0x05de1ca0;
	}
	myHeight = FUN_00881a12(&tmpPos, 4.0f);
	if (pThis->unk0x18.unk0x00 != 1 && pThis->unk0x18.unk0x00 != 31 && pThis->unk0x18.unk0x4c > 0.01f && g_unk0x05de1da0 == 0.0f && !g_unk0x05de1d9c)
		FUN_0086e6a0(a);
	if (pThis->unk0x18.unk0x00 != 55 && pThis->unk0x18.unk0x00 != 1 && pThis->unk0x18.unk0x00 != 31 && pThis->unk0x18.unk0x00 != 56 && pThis->unk0x18.unk0x00 != 48 && g_unk0x05de1da0 == 0.0f && !g_unk0x05de1d9c) {
		float limit;
		struct Vector3 ahead;
		struct Vector3 slope;
		float weight;

		weight = 1.0f;
		limit = 0.85f;
		COPY_ROW(ahead, a->unk0x0c, 2);
		COPY_ROW(slope, a->unk0x0c, 1);
		if (pThis->unk0x18.unk0x4c > 0.0f && slope.y < limit && ahead.y >= 0.0f) {
			pThis->unk0x18.unk0x4c -= weight / (slope.y + 1.1f);
			if (pThis->unk0x18.unk0x4c < -0.25f)
				pThis->unk0x18.unk0x4c = -0.25f;
		}
		else if (pThis->unk0x18.unk0x4c == 0.0f && slope.y < limit) {
			newAnim = 55;
			slope.x = -slope.x;
			slope.y = 0.0f;
			slope.z = -slope.z;
			a->unk0x50 = atan2(slope.x, slope.z);
		}
	}
	if (pThis->unk0x18.unk0x00 != 1 && pThis->unk0x18.unk0x00 != 31) {
		pThis->unk0x18.unk0x50.x = (pThis->unk0x18.unk0x50.x) * (1.0f / (1 << pThis->unk0x18.unk0x01)) * pThis->unk0x18.unk0x4c;
		pThis->unk0x18.unk0x50.z = (pThis->unk0x18.unk0x50.z) * (1.0f / (1 << pThis->unk0x18.unk0x01)) * pThis->unk0x18.unk0x4c;
		pThis->unk0x18.unk0x50.y = 0.0f;
	}
	COPY_ROW(look, a->unk0x0c, 3);
	look.x -= g_unk0x009ccb18.unk0x00.x;
	look.y -= g_unk0x009ccb18.unk0x00.y;
	look.z -= g_unk0x009ccb18.unk0x00.z;
	look.y = 0.0f;
	dist = sqrt(look.x * look.x + look.y * look.y + look.z * look.z);
	if (dist < g_unk0x00974990 && pThis->unk0x18.unk0x14 > 32.0f)
		theCamera = 2;
	else if (dist > g_unk0x00974994)
		theCamera = 1;
	startY2 = ACTOR_HEIGHT(a);
	probe.x = PER_FRAME(pThis->unk0x18.unk0x50.x) + tmpPos.x;
	probe.z = PER_FRAME(pThis->unk0x18.unk0x50.z) + tmpPos.z;
	probe.y = a->unk0x0c.y;
	g_unk0x009d0cf4 = 1;
	myHeight = FUN_00881a12(&probe, 4.0f);
	down.x = 0.0f;
	down.y = g_unk0x009749a8;
	down.z = 0.0f;
	probe.y += g_unk0x009749ac;
	g_unk0x009d0cf4 = 1;
	hitDown = FUN_00428a60(a, &probe, &down, &tmpNorm, &contact, one1);
	if (hitDown && contact.y > myHeight)
		myHeight = contact.y;
	if (startY2 - myHeight > g_unk0x009749b0 && myHeight < a->unk0x0c.y && a->unk0x0c.y > g_unk0x05de1ca0 && pThis->unk0x18.unk0x00 != 56 && pThis->unk0x18.unk0x00 != 1 && pThis->unk0x18.unk0x00 != 2 && pThis->unk0x18.unk0x00 != 87 && pThis->unk0x18.unk0x00 != 31 && pThis->unk0x18.unk0x00 != 26 && pThis->unk0x18.unk0x00 != 28 && pThis->unk0x18.unk0x00 != 55 && FUN_00411495(89) != 3) {
		if (pThis->unk0x18.unk0x4c < 0.4f && !pThis->unk0x18.unk0x04) {
			pThis->unk0x18.unk0x50.x = 0.0f;
			pThis->unk0x18.unk0x50.y = 0.0f;
			pThis->unk0x18.unk0x50.z = 0.0f;
			newAnim = 56;
			FUN_0042a1a0(g_unk0x05de1d48);
		}
		else if (pThis->unk0x18.unk0x4c > 0.4f || (pThis->unk0x18.unk0x4c > 0.01f && pThis->unk0x18.unk0x04)) {
			newAnim = 1;
			pThis->unk0x18.unk0x02 = 0;
			pThis->unk0x18.unk0x38 = 0.0f;
			pThis->unk0x18.unk0x44 = g_unk0x009749a0;
			pThis->unk0x18.unk0x3c = ACTOR_HEIGHT(a);
			pThis->unk0x18.unk0x40 = pThis->unk0x18.unk0x3c + 2.0f;
		}
	}
	if (pThis->unk0x18.unk0x00 != 1 && pThis->unk0x18.unk0x00 != 31) {
		struct Vector3 front;

		COPY_POSITION(tmpPos, a);
		COPY_ROW(front, a->unk0x0c, 2);
		tmpPos.y += 1.48f;
		COPY_ROW(dir, a->unk0x0c, 2);
		theMove.y = 0.0f;
	}
	else {
		tmpPos.y += 0.6f;
		theMove.y = pThis->unk0x18.unk0x40 - a->unk0x0c.y;
		if (theMove.y > -0.76f)
			theMove.y = -0.76f;
	}
	g_unk0x009d0cf4 = 1;
	theMove.x = PER_FRAME(pThis->unk0x18.unk0x50.x);
	theMove.z = PER_FRAME(pThis->unk0x18.unk0x50.z);
	obstacle = FUN_00428210(a, &tmpPos, &theMove, &tmpNorm, &contact, one1, g_unk0x00974998, g_unk0x0097499c);
	if (obstacle && tmpNorm.y < 1.0f) {
		if (obstacle->unk0x00[0] == 'P' && obstacle->unk0x00[1] == 'A' && obstacle->unk0x00[2] == 'G') {
		}
		else {
			float dot;

			dot = tmpNorm.x * pThis->unk0x18.unk0x50.x + tmpNorm.y * pThis->unk0x18.unk0x50.y + tmpNorm.z * pThis->unk0x18.unk0x50.z;
			pThis->unk0x18.unk0x50.x -= tmpNorm.x * dot;
			pThis->unk0x18.unk0x50.z -= tmpNorm.z * dot;
			theMove.x = pThis->unk0x18.unk0x50.x;
			theMove.y = pThis->unk0x18.unk0x50.y;
			theMove.z = pThis->unk0x18.unk0x50.z;
			if (FUN_00428210(a, &tmpPos, &theMove, &tmpNorm, &contact, 3, g_unk0x00974998, g_unk0x0097499c)) {
				pThis->unk0x18.unk0x50.x = 0.0f;
				pThis->unk0x18.unk0x50.y = 0.0f;
				pThis->unk0x18.unk0x50.z = 0.0f;
			}
		}
	}
	obstacle = NULL;
	COPY_POSITION(tmpPos, a);
	tmpPos.y += 4.0f;
	g_unk0x009d0cf4 = 1;
	theMove.x = 0.0f;
	theMove.y = 1.2f;
	theMove.z = 0.0f;
	theMove.x += PER_FRAME(pThis->unk0x18.unk0x50.x);
	theMove.z += PER_FRAME(pThis->unk0x18.unk0x50.z);
	obstacle = FUN_00428210(a, &tmpPos, &theMove, &tmpNorm, &contact, one1, g_unk0x00974998, g_unk0x0097499c);
	if (obstacle && tmpNorm.y < 0.0f) {
		struct Vector3 velocity;
		float dot;

		velocity.x = pThis->unk0x18.unk0x50.x;
		velocity.y = 0.0f;
		velocity.z = pThis->unk0x18.unk0x50.z;
		dot = tmpNorm.x * velocity.x + tmpNorm.y * velocity.y + tmpNorm.z * velocity.z;
		if (dot < 0.0f) {
			pThis->unk0x18.unk0x50.x -= tmpNorm.x * dot;
			pThis->unk0x18.unk0x50.z -= tmpNorm.z * dot;
			theMove.x = pThis->unk0x18.unk0x50.x;
			theMove.z = pThis->unk0x18.unk0x50.z;
			if (FUN_00428210(a, &tmpPos, &theMove, &tmpNorm, &contact, one1, g_unk0x00974998, g_unk0x0097499c) && pThis->unk0x18.unk0x00 != 55) {
				struct Vector3 up;

				COPY_ROW(up, a->unk0x0c, 1);
				if (tmpNorm.y > -1.0f) {
					pThis->unk0x18.unk0x50.x = 0.0f;
					pThis->unk0x18.unk0x50.y = 0.0f;
					pThis->unk0x18.unk0x50.z = 0.0f;
				}
				if (up.y < 0.9f) {
					newAnim = 55;
					pThis->unk0x18.unk0x07 = 1;
				}
			}
		}
	}
	if (pThis->unk0x18.unk0x00 != 56) {
		a->unk0x0c.x += PER_FRAME(pThis->unk0x18.unk0x50.x);
		a->unk0x0c.z += PER_FRAME(pThis->unk0x18.unk0x50.z);
	}
	if (newAnim) {
		pThis->unk0x18.unk0x28 = 0.0f;
		pThis->unk0x18.unk0x00 = newAnim;
		g_unk0x009749b8 = newAnim;
		FUN_004232a3(a->unk0x08, newAnim, 0.0f);
	}
	if (FUN_00411495(89) != 9)
		FUN_00870ac7(&g_unk0x009ccb18, g_unk0x009ccb08, g_unk0x009ccb10, theCamera, pThis->unk0x18.unk0x4c, &pThis->unk0x18);
	else {
		FUN_00871d51(&g_unk0x009ccb18, g_unk0x009ccb08, &pThis->unk0x18);
		g_unk0x009ccb18.unk0x00.y = a->unk0x0c.y + 8.0f;
		g_unk0x009ccb18.unk0x0c.y = a->unk0x0c.y;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x008737c4
int FUN_008737c4(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00871db4* pThis = (struct sUnk00871db4*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x008737d7
int FUN_008737d7(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00871db4* pThis = (struct sUnk00871db4*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00873802
int FUN_00873802(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00871db4* pThis;
	char none[4];
	int total;
	int size;
	char* ptr;

	pThis = (struct sUnk00871db4*) a;
	none[0] = 0;
	none[1] = 0;
	none[2] = 0;
	none[3] = 0;
	ptr = (char*) *b;
	if (!*b)
		return -1;
	size = sizeof(pThis->unk0x18);
	memcpy(ptr, &pThis->unk0x18, sizeof(pThis->unk0x18));
	ptr += size;
	total = size;
	size = sizeof(g_unk0x009749b8);
	memcpy(ptr, &g_unk0x009749b8, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x00974cf8);
	memcpy(ptr, &g_unk0x00974cf8, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x009749b8);
	memcpy(ptr, &g_unk0x009749b8, size);
	ptr += size;
	total += size;
	size = sizeof(unsigned char);
	memcpy(ptr, &g_unk0x05de1da0, size);
	ptr += size;
	total += size;
	if (!g_unk0x05de1e80) {
		size = sizeof(none);
		memcpy(ptr, none, size);
		ptr += size;
		total += size;
	}
	else {
		size = sizeof(g_unk0x05de1e80->unk0x00);
		memcpy(ptr, g_unk0x05de1e80->unk0x00, size);
		ptr += size;
		total += size;
	}
	size = sizeof(g_unk0x05de1eca);
	memcpy(ptr, &g_unk0x05de1eca, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x00974de0);
	memcpy(ptr, &g_unk0x00974de0, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x05de1d9c);
	memcpy(ptr, &g_unk0x05de1d9c, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x05de1d98);
	memcpy(ptr, &g_unk0x05de1d98, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x009ccb00->unk0x0c);
	memcpy(ptr, &g_unk0x009ccb00->unk0x0c, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x00975e44[g_unk0x05de1e7c].unk0x60);
	if (g_unk0x05de1e7c >= 0)
		memcpy(ptr, &g_unk0x00975e44[g_unk0x05de1e7c].unk0x60, size);
	else
		memset(ptr, 0, size);
	ptr += size;
	total += size;
	return total;
}

// FUNCTION: ISLAND2 0x00873aad
int FUN_00873aad(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00871db4* pThis;
	char name[8];
	int total;
	int size;
	char* ptr;

	pThis = (struct sUnk00871db4*) a;
	ptr = (char*) b;
	size = sizeof(pThis->unk0x18);
	memcpy(&pThis->unk0x18, ptr, sizeof(pThis->unk0x18));
	ptr += size;
	total = size;
	size = sizeof(g_unk0x009749b8);
	memcpy(&g_unk0x009749b8, ptr, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x00974cf8);
	memcpy(&g_unk0x00974cf8, ptr, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x009749b8);
	memcpy(&g_unk0x009749b8, ptr, size);
	ptr += size;
	total += size;
	size = sizeof(unsigned char);
	memcpy(&g_unk0x05de1da0, ptr, size);
	ptr += size;
	total += size;
	size = 4;
	memcpy(name, ptr, size);
	ptr += size;
	total += size;
	g_unk0x05de1e80 = FUN_00413999(name);
	size = sizeof(g_unk0x05de1eca);
	memcpy(&g_unk0x05de1eca, ptr, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x00974de0);
	memcpy(&g_unk0x00974de0, ptr, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x05de1d9c);
	memcpy(&g_unk0x05de1d9c, ptr, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x05de1d98);
	memcpy(&g_unk0x05de1d98, ptr, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x009ccb00->unk0x0c);
	memcpy(&g_unk0x009ccb00->unk0x0c, ptr, size);
	ptr += size;
	total += size;
	size = sizeof(g_unk0x00975e44[g_unk0x05de1e7c].unk0x60);
	if (g_unk0x05de1e7c >= 0)
		memcpy(&g_unk0x00975e44[g_unk0x05de1e7c].unk0x60, ptr, size);
	ptr += size;
	total += size;
	return 1;
}

// Unused space: 4 bytes, here unused.
// FUNCTION: ISLAND2 0x00873d10
struct sUnk0041abfe* FUN_00873d10(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00871db4* pThis;
	int unused;
	void* pData = b;

	if (!c) {
		pThis = (struct sUnk00871db4*) FUN_0041c028(sizeof(struct sUnk00871db4), 1, FILE_NAME, 3669);
		pThis->unk0x00.unk0x04 = &g_unk0x00974978;
		FUN_0044b287();
		FUN_0044b666();
	}
	else
		pThis = (struct sUnk00871db4*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18.unk0x4c = 0.0f;
	pThis->unk0x18.unk0x28 = 0.0f;
	pThis->unk0x18.unk0x30 = 0.0f;
	pThis->unk0x18.unk0x2c = 0.0f;
	pThis->unk0x18.unk0x38 = 0.0f;
	pThis->unk0x18.unk0x3c = 0.0f;
	pThis->unk0x18.unk0x40 = 0.0f;
	pThis->unk0x18.unk0x44 = 0.0f;
	pThis->unk0x18.unk0x48 = 0.0f;
	pThis->unk0x18.unk0x08 = 16;
	pThis->unk0x18.unk0x10 = 16;
	pThis->unk0x18.unk0x0c = 0.0f;
	pThis->unk0x18.unk0x14 = 0.0f;
	pThis->unk0x18.unk0x18 = 16;
	pThis->unk0x18.unk0x20 = 16;
	pThis->unk0x18.unk0x1c = 0.0f;
	pThis->unk0x18.unk0x24 = 0.0f;
	pThis->unk0x18.unk0x03 = 0;
	pThis->unk0x18.unk0x04 = 0;
	pThis->unk0x18.unk0x05 = 0;
	pThis->unk0x18.unk0x34 = 0.0f;
	pThis->unk0x18.unk0x06 = 0;
	FUN_0042b2c0(a, 1);
	pThis->unk0x18.unk0x00 = 27;
	g_unk0x05de1d9c = 0;
	pThis->unk0x18.unk0x07 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00873e6f
int FUN_00873e6f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00871db4* pThis = (struct sUnk00871db4*) b;

	FUN_0041c050(b);
	return 1;
}
