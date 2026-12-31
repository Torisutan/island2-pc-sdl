#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z01BPK/c_hdrs/GameLoop.h"
#include "Common/Z01BPK/c_hdrs/Init.h"
#include "Common/Z01BPK/c_hdrs/skate.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "FileLayout.h"
#include "Manager.h"
#include "Material2.h"
#include "maths.h"
#include "Platform.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "seabed.h"
#include "sgswim.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00881810.h"
#include "unk008819f0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z01BPK\\c_src\\skate.c"

unsigned char g_unk0x05d50ec4;
float g_unk0x00942a30 = 1.4f;
float g_unk0x00942a34 = 0.2f;
float g_unk0x00942a38 = 15.0f;
int g_unk0x00942a58[33] = {
	0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 128,
	136, 144, 152, 160, 168, 176, 184, 192, 200, 208, 216, 224, 232, 240, 248, 255
};
int g_unk0x05d50eb4;
unsigned char g_unk0x05d50ec5;
struct sUnk0041af55 g_unk0x00942a40 = {FUN_007eb09d, FUN_007ecb5d, FUN_007ed11b, FUN_007eceb0, FUN_007ecf11, FUN_007eceec};

// Sets a figure upright on the ground below it.
// FUNCTION: ISLAND2 0x007e83f0
void FUN_007e83f0(struct sUnk00401b8e* a)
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

	limit1 = 4.0f;
	radius = 0.8f;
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
		if ((float) fabs(curLeft.y - a->unk0x0c.y) > limit1)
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
		if ((float) fabs(theAlong.y - a->unk0x0c.y) > limit1)
			theAlong.y = a->unk0x0c.y;
		else
			theAlong.y = height2;
	}
	else
		theAlong.y = a->unk0x0c.y;
	FUN_0042b930(&curLeft, &theAlong, -1, -0x1000000);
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
		if ((float) fabs(back.y - a->unk0x0c.y) > limit1)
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
		if ((float) fabs(tmpFront.y - a->unk0x0c.y) > limit1)
			tmpFront.y = a->unk0x0c.y;
		else
			tmpFront.y = height2;
	}
	else
		tmpFront.y = a->unk0x0c.y;
	FUN_0042b930(&back, &tmpFront, -65536, -0xff0100);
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
	dot1 = theCross.x * tmpFront.x + theCross.y * tmpFront.y + theCross.z * tmpFront.z;
	tmpFront.x -= dot1 * theCross.x;
	tmpFront.y -= dot1 * theCross.y;
	tmpFront.z -= dot1 * theCross.z;
	FUN_00881810(&tmpFront);
	theAlong.x = theCross.y * tmpFront.z - theCross.z * tmpFront.y;
	theAlong.y = theCross.z * tmpFront.x - theCross.x * tmpFront.z;
	theAlong.z = theCross.x * tmpFront.y - theCross.y * tmpFront.x;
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

// The tricks: a key and the stick choose one while the figure is in the air.
// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x007e8a80
void FUN_007e8a80(struct sUnk007e8a80* a, struct sUnk00401b8e* b, int c)
{
	int figureAnim;
	int move;
	// On the island all tricks sound the same in the original.
	int ownSounds = g_unk0x05d50e6c || PlatformRestores();
	struct Vector3 position;

	move = 0;
	figureAnim = 0;
	COPY_POSITION(position, b);
	if (a->unk0x00 == 32 && c != 32) {
		if ((g_unk0x00975e7c & 0x10 && ((a->unk0x10 < -30 && a->unk0x18 < -30 && c == 105) || (a->unk0x10 < -30 && (a->unk0x18 < 30 || a->unk0x18 > -30) && c == 103) || (a->unk0x10 < -30 && a->unk0x18 > 30 && c == 104) || ((a->unk0x10 < 30 || a->unk0x10 > -30) && a->unk0x18 > 30 && c == 109) || (a->unk0x10 > 30 && a->unk0x18 > 30 && c == 94) || (a->unk0x10 > 30 && a->unk0x18 < 30 && a->unk0x18 > -30 && c == 92) || (a->unk0x10 > 30 && a->unk0x18 < -30 && c == 96) || (a->unk0x10 < 30 && a->unk0x10 > -30 && a->unk0x18 < -30 && c == 82))) || (g_unk0x00975e7c & 0x80 && ((a->unk0x10 < -30 && a->unk0x18 < -30 && c == 102) || (a->unk0x10 < -30 && a->unk0x18 < 30 && a->unk0x18 > -30 && c == 10) || (a->unk0x10 < 30 && a->unk0x10 > -30 && a->unk0x18 > 30 && c == 17) || (a->unk0x10 > 30 && a->unk0x18 < 30 && a->unk0x18 > -30 && c == 15) || (a->unk0x10 > 30 && a->unk0x18 < -30 && c == 84))) || (g_unk0x00975e7c & 0x40 && ((a->unk0x10 < -30 && a->unk0x18 < -30 && c == 16) || (a->unk0x10 < -30 && a->unk0x18 < 30 && a->unk0x18 > -30 && c == 106) || (a->unk0x10 < -30 && a->unk0x18 > 30 && c == 100) || (a->unk0x10 < 30 && a->unk0x10 > -30 && a->unk0x18 > 30 && c == 108) || (a->unk0x10 > 30 && a->unk0x18 > 30 && c == 95) || (a->unk0x10 > 30 && a->unk0x18 < 30 && a->unk0x18 > -30 && c == 101) || (a->unk0x10 > 30 && a->unk0x18 < -30 && c == 25) || (a->unk0x10 < 30 && a->unk0x10 > -30 && a->unk0x18 < -30 && c == 107)))) {
			if (a->unk0x60 < 127.0f) {
				a->unk0x60 += PER_FRAME(a->unk0x28);
				if (a->unk0x60 > 127.0f)
					a->unk0x60 = 127.0f;
				g_unk0x05d50ec0 += PER_FRAME(15.0f);
			}
			else {
				a->unk0x60 = 127.0f;
				g_unk0x05d50ec0 += PER_FRAME(30.0f);
			}
		}
		else if (a->unk0x60 > 0.0f) {
			if (c == 104 || c == 10 || c == 17 || c == 15 || c == 82 || c == 84 || c == 92 || c == 96 || c == 108) {
				a->unk0x60 -= PER_FRAME(a->unk0x28 * 2.0f);
				if (a->unk0x60 < 0.0f)
					a->unk0x60 = 0.0f;
				if (!g_unk0x05d50ec4 && a->unk0x60 <= 100.0f && g_unk0x05d50ec0 != 0.0f) {
					a->unk0x04 = 0;
					if (a->unk0x48 < 1.0f && a->unk0x44 == a->unk0x48)
						a->unk0x48 += 0.1f;
				}
			}
			else if (!g_unk0x05d50ec4 && a->unk0x60 >= 100.0f && g_unk0x05d50ec0 != 0.0f) {
				a->unk0x04 = 1;
				if (a->unk0x48 < 1.0f && a->unk0x44 == a->unk0x48)
					a->unk0x48 += 0.1f;
			}
			if (c != 104 && c != 10 && c != 17 && c != 15 && c != 82 && c != 84 && c != 92 && c != 96 && c != 108) {
				if (a->unk0x60 < 127.0f) {
					a->unk0x60 += PER_FRAME(a->unk0x28);
					if (a->unk0x60 > 127.0f)
						a->unk0x60 = 127.0f;
					g_unk0x05d50ec0 += PER_FRAME(15.0f);
				}
				else {
					a->unk0x60 = 127.0f;
					g_unk0x05d50ec0 += PER_FRAME(30.0f);
				}
			}
		}
		a->unk0x34 = a->unk0x60 * 1.0f / 128.0f;
		a->unk0x2c = FUN_00423353(b->unk0x08);
		a->unk0x2c = SCALED(a->unk0x2c, a->unk0x34);
		a->unk0x30 = FUN_00423353(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08);
		a->unk0x30 = SCALED(a->unk0x30, a->unk0x34);
		FUN_0042324d(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, a->unk0x30);
		FUN_0042324d(b->unk0x08, a->unk0x2c);
	}
	else
		a->unk0x04 = 0;
	if (g_unk0x00975e7c & 0x10 && c == 32) {
		if (a->unk0x10 < -30 && a->unk0x18 < -30) {
			move = 105;
			figureAnim = 9;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50de0);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < -30 && a->unk0x18 < 30 && a->unk0x18 > -30) {
			move = 103;
			figureAnim = 10;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_00429ff0(g_unk0x05d50e24, &position.x);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < -30 && a->unk0x18 > 30) {
			move = 104;
			a->unk0x28 = 8.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50e34);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < 30 && a->unk0x10 > -30 && a->unk0x18 > 30) {
			move = 109;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50df8);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 > 30 && a->unk0x18 > 30) {
			move = 94;
			figureAnim = 6;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_00429ff0(g_unk0x05d50e78, &position.x);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 > 30 && a->unk0x18 < 30 && a->unk0x18 > -30) {
			move = 92;
			figureAnim = 7;
			a->unk0x28 = 8.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50e08);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 > 30 && a->unk0x18 < -30) {
			move = 96;
			figureAnim = 8;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50df0);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < 30 && a->unk0x10 > -30 && a->unk0x18 < -30) {
			move = 82;
			figureAnim = 5;
			if (ownSounds)
				FUN_00429ff0(g_unk0x05d50dd8, &position.x);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
			a->unk0x28 = 4.0f;
		}
	}
	if (g_unk0x00975e7c & 0x80 && c == 32) {
		if (a->unk0x10 < -30 && a->unk0x18 < -30) {
			move = 102;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50e18);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < -30 && a->unk0x18 < 30 && a->unk0x18 > -30) {
			move = 10;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_00429ff0(g_unk0x05d50dd8, &position.x);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < 30 && a->unk0x10 > -30 && a->unk0x18 > 30) {
			move = 17;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_00429ff0(g_unk0x05d50dd8, &position.x);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 > 30 && a->unk0x18 < 30 && a->unk0x18 > -30) {
			move = 15;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_00429ff0(g_unk0x05d50dd8, &position.x);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 > 30 && a->unk0x18 < -30) {
			move = 84;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_00429ff0(g_unk0x05d50e00, &position.x);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
	}
	if (g_unk0x00975e7c & 0x40 && c == 32) {
		if (a->unk0x10 < -30 && a->unk0x18 < -30) {
			move = 16;
			figureAnim = 11;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_00429ff0(g_unk0x05d50e60, &position.x);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < -30 && a->unk0x18 < 30 && a->unk0x18 > -30) {
			move = 106;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50e10);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < -30 && a->unk0x18 > 30) {
			move = 100;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50dd4);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < 30 && a->unk0x10 > -30 && a->unk0x18 > 30) {
			move = 108;
			figureAnim = 14;
			a->unk0x28 = 8.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50ddc);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 > 30 && a->unk0x18 < 30 && a->unk0x18 > -30) {
			move = 101;
			a->unk0x28 = 2.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50de8);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 > 30 && a->unk0x18 < -30) {
			move = 25;
			figureAnim = 12;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_00429ff0(g_unk0x05d50e60, &position.x);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
		if (a->unk0x10 < 30 && a->unk0x10 > -30 && a->unk0x18 < -30) {
			move = 107;
			figureAnim = 13;
			a->unk0x28 = 4.0f;
			if (ownSounds)
				FUN_0042a1a0(g_unk0x05d50e80);
			else
				FUN_0042a1a0(g_unk0x05d49ebc);
		}
	}
	if (move)
		FUN_004232a3(b->unk0x08, move, 0.0f);
	if (figureAnim)
		FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, figureAnim, 0.0f);
}

// FUNCTION: ISLAND2 0x007e98d2
unsigned char FUN_007e98d2(struct sUnk007e8a80* a, struct sUnk00401b8e* b, unsigned char c)
{
	struct Vector3 north;
	struct Vector3 facing;
	int floor;
	struct Vector3 right;
	float d;
	struct Vector3 vUp;
	struct Vector3 vForward;
	struct Vector3 forward;
	struct Vector3 vNormal;

	COPY_POSITION(vNormal, b);
	switch (a->unk0x00) {
	case 42:
		if (a->unk0x4c < 2.0f)
			a->unk0x4c += PER_FRAME(0.06f);
		if (a->unk0x08) {
			if (g_unk0x00975e7c & 0x20)
				c = 43;
			else {
				a->unk0x20 = 0.0f;
				if (FUN_00411495(89) == 1)
					a->unk0x58 = a->unk0x4c * 20.0f;
				else
					a->unk0x58 = SCALED(a->unk0x4c, g_unk0x00942a38);
				a->unk0x4c = 0.0f;
				a->unk0x54 = a->unk0x50 + 4.0f;
				a->unk0x50 = ACTOR_HEIGHT(b);
				c = 32;
			}
		}
		break;
	case 32:
		if (a->unk0x80.y < 0.6f && a->unk0x80.y > 0.0f && !a->unk0x06) {
			a->unk0x80.x = 0.0f;
			a->unk0x80.y = 0.0f;
			if (a->unk0x80.z < 0.0f)
				a->unk0x80.z = -1.0f;
			else
				a->unk0x80.z = 1.0f;
			COPY_ROW(vForward, b->unk0x0c, 2);
			vUp.x = a->unk0x80.x;
			vUp.y = a->unk0x80.y;
			vUp.z = a->unk0x80.z;
			FUN_00881810(&vUp);
			d = vUp.x * vForward.x + vUp.y * vForward.y + vUp.z * vForward.z;
			vForward.x -= d * vUp.x;
			vForward.y -= d * vUp.y;
			vForward.z -= d * vUp.z;
			FUN_00881810(&vForward);
			right.x = vUp.y * vForward.z - vUp.z * vForward.y;
			right.y = vUp.z * vForward.x - vUp.x * vForward.z;
			right.z = vUp.x * vForward.y - vUp.y * vForward.x;
			b->unk0x0c.m[0][0] = right.x;
			b->unk0x0c.m[0][1] = right.y;
			b->unk0x0c.m[0][2] = right.z;
			b->unk0x0c.m[1][0] = vUp.x;
			b->unk0x0c.m[1][1] = vUp.y;
			b->unk0x0c.m[1][2] = vUp.z;
			b->unk0x0c.m[2][0] = vForward.x;
			b->unk0x0c.m[2][1] = vForward.y;
			b->unk0x0c.m[2][2] = vForward.z;
		}
		COPY_ROW(forward, b->unk0x0c, 2);
		if (a->unk0x02 && a->unk0x03)
			c = 33;
		break;
	case 33:
		a->unk0x24 = 0.0f;
		FUN_0042a1b0(g_unk0x05d50de8);
		FUN_0042a1b0(g_unk0x05d50e34);
		if (a->unk0x08 == 2) {
			c = 41;
			a->unk0x01 = 0;
		}
		FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 3, 0.0f);
		a->unk0x24 = 0.0f;
		if (!a->unk0x01) {
			if (a->unk0x04) {
				if (a->unk0x60 < 100.0f && !g_unk0x05d50ec4) {
					c = 35;
					FUN_00429ff0(g_unk0x05d50e2c, &vNormal.x);
					a->unk0x60 = 0.0f;
					a->unk0x44 = 0.0f;
					g_unk0x05d50ec0 = 0.0f;
					g_unk0x05d50ec4 = 0;
				}
				else if (a->unk0x60 > 100.0f && !g_unk0x05d50ec4) {
					a->unk0x60 = 0.0f;
					g_unk0x05d50ec4 = 1;
				}
			}
			else if (a->unk0x60 > 100.0f && !g_unk0x05d50ec4) {
				c = 35;
				FUN_00429ff0(g_unk0x05d50e2c, &vNormal.x);
				a->unk0x60 = 0.0f;
				a->unk0x44 = 0.0f;
				g_unk0x05d50ec0 = 0.0f;
				g_unk0x05d50ec4 = 0;
			}
			else {
				a->unk0x60 = 0.0f;
				g_unk0x05d50ec4 = 1;
			}
			a->unk0x01 = 1;
		}
		if (c != 35 && !g_unk0x05d50e6c) {
			floor = FUN_00429560();
			switch (floor) {
			case 0:
				FUN_0042a1a0(g_unk0x05d50ea0);
				break;
			case 1:
				FUN_0042a1a0(g_unk0x05d50eb8);
				break;
			case 8:
				FUN_0042a1a0(g_unk0x05d50eb8);
				break;
			case 4:
				FUN_0042a1a0(g_unk0x05d50ebc);
				break;
			case 3:
				FUN_0042a1a0(g_unk0x05d50eac);
				break;
			case 6:
				FUN_0042a1a0(g_unk0x05d50eb0);
				break;
			case 7:
				FUN_0042a1a0(g_unk0x05d50ea8);
				break;
			}
		}
		a->unk0x06 = 0;
		break;
	case 39:
		if (a->unk0x10 < 20)
			c = 41;
		break;
	case 14:
		if (a->unk0x08 == 2)
			c = 39;
		if (a->unk0x10 < 20)
			c = 41;
		break;
	case 25:
		if (a->unk0x08 == 2)
			c = 40;
		if (a->unk0x10 > -20)
			c = 41;
		break;
	case 40:
		if (a->unk0x10 > -20)
			c = 41;
		break;
	case 50:
		if (a->unk0x08 == 2) {
			c = 41;
			g_unk0x009749b8 = 0;
		}
		break;
	case 35:
		a->unk0x48 = 0.75f;
		a->unk0x44 = 0.0f;
		if (a->unk0x08 == 2)
			c = 41;
		break;
	case 45:
		if (a->unk0x08 == 2) {
			if (!a->unk0x05) {
				a->unk0x05 = 1;
				a->unk0x08 = 0;
			}
			else {
				c = 41;
				a->unk0x05 = 0;
			}
		}
		break;
	case 22:
		if (FUN_00411495(89) == 1) {
			north.x = 0.0f;
			north.y = 0.0f;
			north.z = 1.0f;
			COPY_ROW(facing, b->unk0x0c, 2);
			if (facing.x * north.x + facing.y * north.y + facing.z * north.z < 0.95f) {
				b->unk0x50 -= PER_FRAME(0.19634955f);
				FUN_004221e4(&b->unk0x0c, 0.0f, b->unk0x50, 0.0f, b->unk0x0c.x, b->unk0x0c.y, b->unk0x0c.z);
			}
			a->unk0x06 = 1;
		}
		if (a->unk0x08 == 2) {
			c = 45;
			FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 3, 0.0f);
		}
		break;
	}
	return c;
}

// FUNCTION: ISLAND2 0x007ea052
void FUN_007ea052(struct sUnk00401b8e* a, struct sUnk007e8a80* b)
{
}

// Stops the sound of the ground.
// FUNCTION: ISLAND2 0x007ea057
void FUN_007ea057(struct sUnk00401b8e* a)
{
	switch (g_unk0x05d50eb4) {
	case 0:
		FUN_0042a1b0(g_unk0x05d50e9c);
		return;
	case 1:
	case 8:
		FUN_0042a1b0(g_unk0x05d50e8c);
		return;
	case 4:
		FUN_0042a1b0(g_unk0x05d50e90);
		return;
	case 3:
		FUN_0042a1b0(g_unk0x05d50e84);
		return;
	case 6:
		FUN_0042a1b0(g_unk0x05d50ea4);
		return;
	case 7:
		FUN_0042a1b0(g_unk0x05d50e88);
		return;
	case 9:
		FUN_0042a1b0(g_unk0x05d50e98);
		return;
	case 10:
		FUN_0042a1b0(g_unk0x05d50e94);
		break;
	}
}

// FUNCTION: ISLAND2 0x007ea13b
void FUN_007ea13b(struct sUnk007e8a80* a, struct sUnk00401b8e* b, struct Vector3* c)
{
	int surface;

	surface = FUN_00429560();
	switch (a->unk0x00) {
	case 14:
	case 25:
	case 39:
	case 40:
	case 41:
	case 42:
	case 43:
	case 45:
		if (surface != g_unk0x05d50eb4 && !g_unk0x05d50e6c)
			FUN_007ea057(b);
		if (!g_unk0x05d50e6c) {
			switch (surface) {
			case 0:
				FUN_0042a1a0(g_unk0x05d50e9c);
				break;
			case 1:
				FUN_0042a1a0(g_unk0x05d50e8c);
				break;
			case 8:
				FUN_0042a1a0(g_unk0x05d50e8c);
				break;
			case 4:
				FUN_0042a1a0(g_unk0x05d50e90);
				break;
			case 3:
				FUN_0042a1a0(g_unk0x05d50e84);
				break;
			case 5:
				FUN_007ea057(b);
				break;
			case 6:
				FUN_0042a1a0(g_unk0x05d50ea4);
				break;
			case 7:
				FUN_0042a1a0(g_unk0x05d50e88);
				break;
			case 9:
				FUN_0042a1a0(g_unk0x05d50e98);
				break;
			case 10:
				FUN_0042a1a0(g_unk0x05d50e94);
				break;
			default:
				FUN_007ea057(b);
				break;
			}
			g_unk0x05d50eb4 = surface;
		}
		else
			FUN_00429ff0(g_unk0x05d50e14, &g_unk0x00975e44[36].unk0x0c.x);
		return;
	}
	if (!g_unk0x05d50e6c)
		FUN_007ea057(b);
	else
		FUN_0042a0b0(g_unk0x05d50e14);
}

// FUNCTION: ISLAND2 0x007ea341
unsigned char FUN_007ea341(struct sUnk007e8a80* a, struct sUnk00401b8e* b)
{
	float boardRate;
	char newAnim;
	int anim;
	float speed;
	struct Vector3 curPos;

	newAnim = 0;
	anim = 0;
	speed = 1.0f;
	boardRate = 1.0f;
	COPY_POSITION(curPos, b);
	FUN_007ea13b(a, b, &curPos);
	switch (a->unk0x00) {
	case 22:
		a->unk0x44 = 0.0f;
		boardRate = 0.5f;
		break;
	case 41:
		if (a->unk0x44 <= 0.1f)
			newAnim = 45;
		else if (a->unk0x44 == 0.0f)
			speed = 0.0f;
		g_unk0x05d50ec0 = 0.0f;
		if (a->unk0x10 > 20 || a->unk0x10 < -20) {
			float stick;
			float rate;
			float boardSpeed;

			FUN_004232a3(b->unk0x08, 81, 0.0f);
			FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 4, 0.0f);
			stick = a->unk0x10 / 127.0f;
			rate = (FUN_00423353(b->unk0x08) - 1.0f) * 0.5f;
			rate += rate * stick;
			boardSpeed = (FUN_00423353(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08) - 1.0f) * 0.5f;
			boardSpeed += boardSpeed * stick;
			FUN_0042324d(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, boardSpeed);
			FUN_0042324d(b->unk0x08, rate);
			speed = 0.0f;
			boardRate = 0.0f;
		}
		else if (FUN_0042332b(b->unk0x08) != 41) {
			newAnim = 41;
			FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 3, 0.0f);
		}
		if (g_unk0x00975e7c & 0x20) {
			newAnim = 42;
			a->unk0x4c = 0.1f;
		}
		if (FUN_00411495(89) != 1) {
			a->unk0x64 += PER_FRAME(1.0f);
			if (a->unk0x64 > 50.0f) {
				newAnim = 45;
				a->unk0x64 = 0.0f;
			}
		}
		break;
	case 14:
		speed = 1.0f;
		break;
	case 25:
		speed = 1.0f;
		break;
	case 39:
		speed = 0.0f;
		break;
	case 40:
		speed = 0.0f;
		break;
	case 42:
		speed = 1.0f;
		break;
	case 43:
		if (g_unk0x00975e7c & 0x20) {
			if (a->unk0x10 > 20 || a->unk0x10 < -20) {
				float stick;
				float rate;
				float boardSpeed;

				FUN_004232a3(b->unk0x08, 83, 0.0f);
				FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 4, 0.0f);
				stick = a->unk0x10 / 127.0f;
				rate = (FUN_00423353(b->unk0x08) - 1.0f) * 0.5f;
				rate += rate * stick;
				boardSpeed = (FUN_00423353(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08) - 1.0f) * 0.5f;
				boardSpeed += boardSpeed * stick;
				FUN_0042324d(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, boardSpeed);
				FUN_0042324d(b->unk0x08, rate);
				speed = 0.0f;
				boardRate = 0.0f;
			}
			else if (FUN_0042332b(b->unk0x08) != 43) {
				newAnim = 43;
				FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 3, 0.0f);
			}
			if (a->unk0x4c < 2.0f)
				a->unk0x4c += PER_FRAME(0.06f);
		}
		else {
			a->unk0x20 = 0.0f;
			if (FUN_00411495(89) == 1)
				a->unk0x58 = a->unk0x4c * 20.0f;
			else
				a->unk0x58 = SCALED(a->unk0x4c, g_unk0x00942a38);
			a->unk0x4c = 0.0f;
			a->unk0x54 = a->unk0x50 + 4.0f;
			a->unk0x50 = ACTOR_HEIGHT(b);
			newAnim = 32;
		}
		speed = 0.0f;
		break;
	case 32: {
		int mask;
		struct Vector3 from;
		struct Vector3 hitPos;
		float drop;
		float square;
		float fall;
		float curHeight;
		float lift;
		struct Vector3 vNormal;
		int flags;

		mask = 1;
		flags = 0;
		a->unk0x20 += PER_FRAME(0.1f);
		fall = SCALED(a->unk0x20, g_unk0x05de1da4);
		a->unk0x5c = fall + a->unk0x58;
		square = SQUARE(a->unk0x20);
		drop = g_unk0x05de1da4 * square * 0.5f;
		lift = SCALED(a->unk0x5c, a->unk0x20);
		COPY_POSITION(from, b);
		curHeight = lift + a->unk0x50 + drop;
		if ((float) fabs(curHeight - from.y) > 4.0f && curHeight - from.y < 0.0f)
			curHeight = from.y - 4.0f;
		if (curHeight >= from.y) {
			struct sUnk00401b8e* blocked;
			struct Vector3 ray;

			blocked = 0;
			ray.x = 0.0f;
			ray.y = curHeight - from.y;
			ray.z = 0.0f;
			from.y += 4.0f;
			blocked = FUN_00428210(b, &from, &ray, &vNormal, &hitPos, mask, g_unk0x00942a30, g_unk0x00942a30);
			if (!blocked)
				a->unk0x54 = curHeight;
			else
				a->unk0x54 = hitPos.y - ray.y - 4.0f;
		}
		else
			a->unk0x54 = curHeight;
		a->unk0x02 = 0;
		a->unk0x74.x = 0.0f;
		a->unk0x74.y = 0.0f;
		a->unk0x74.z = 0.0f;
		if (FUN_00411495(89) == 1 && !a->unk0x06) {
			struct Vector3 right;
			struct Vector3 vUp;
			struct Vector3 forward;

			COPY_ROW(vUp, b->unk0x0c, 1);
			COPY_ROW(forward, b->unk0x0c, 2);
			COPY_ROW(right, b->unk0x0c, 0);
			if (a->unk0x24 == 0.0f) {
				if (a->unk0x03 && vUp.y < 6.0f) {
					if (right.y < 0.0f) {
						if (-right.y < 1.0f && forward.y > -0.9f)
							a->unk0x24 = 10.0f;
					}
					else if (forward.y > -1.0f)
						a->unk0x24 = -10.0f;
				}
				if (forward.y != 0.0f)
					a->unk0x38 = 0.25f / forward.y;
			}
			else {
				if (a->unk0x24 < 0.0f && forward.y > -0.65f)
					b->unk0x50 += PER_FRAME(a->unk0x24 * 0.0174532f);
				else if (a->unk0x24 > 0.0f && forward.y > -0.65f)
					b->unk0x50 += PER_FRAME(a->unk0x24 * 0.0174532f);
				anim = FUN_0042332b(b->unk0x08);
				if (anim != 95)
					FUN_004221e4(&b->unk0x0c, 0.0f, b->unk0x50, 0.0f, b->unk0x0c.x, b->unk0x0c.y, b->unk0x0c.z);
			}
		}
		if (FUN_0042332b(b->unk0x08) != 32) {
			speed = 0.0f;
			boardRate = 0.0f;
		}
		else
			speed = 1.0f;
		break;
	}
	case 50: {
		float grav;
		float t2;
		float v;
		float rise;

		a->unk0x20 += PER_FRAME(0.1f);
		v = SCALED(a->unk0x20, g_unk0x05de1da4);
		a->unk0x5c = v + a->unk0x58;
		t2 = SQUARE(a->unk0x20);
		grav = g_unk0x05de1da4 * t2 * 0.5f;
		rise = SCALED(a->unk0x5c, a->unk0x20);
		a->unk0x54 = rise + a->unk0x50 + grav;
		a->unk0x44 = -1.0f;
		speed = 1.0f;
		FUN_00429ff0(g_unk0x05d50e68, &curPos.x);
		break;
	}
	}
	FUN_007ea052(b, a);
	if (speed != 0.0f)
		a->unk0x08 = FUN_0042336a(b->unk0x08, speed);
	if (boardRate != 0.0f)
		FUN_0042336a(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, boardRate);
	return newAnim;
}

// The keys move the stick of the figure.
// FUNCTION: ISLAND2 0x007ead63
void FUN_007ead63(struct sUnk007e8a80* a)
{
	int pressedY;
	int pressedX;
	int x;
	int stickY;

	x = a->unk0x0c;
	stickY = a->unk0x14;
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
		if (stickY <= 16)
			stickY -= 3;
		else
			stickY = 16;
		if (stickY <= 0)
			stickY = 0;
	}
	if (g_unk0x00975e7c & 8) {
		pressedY = 1;
		if (stickY >= 16)
			stickY += 3;
		else
			stickY = 16;
		if (stickY >= 32)
			stickY = 32;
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
		if (stickY > 16) {
			stickY -= 4;
			if (stickY < 16)
				stickY = 16;
		}
		if (stickY < 16) {
			stickY += 4;
			if (stickY > 16)
				stickY = 16;
		}
	}
	a->unk0x14 = stickY;
	a->unk0x18 = g_unk0x00942a58[a->unk0x14] - 128;
	a->unk0x0c = x;
	a->unk0x10 = g_unk0x00942a58[a->unk0x0c] - 128;
}

// FUNCTION: ISLAND2 0x007eaf41
void FUN_007eaf41(struct sUnk007e8a80* a, struct sUnk00401b8e* b)
{
	FUN_0041f9c9(0, &a->unk0x68);
	FUN_007ead63(a);
	if (a->unk0x68.unk0x04 > 30 || a->unk0x68.unk0x04 < -30)
		a->unk0x10 = a->unk0x68.unk0x04;
	if (a->unk0x68.unk0x08 > 30 || a->unk0x68.unk0x08 < -30)
		a->unk0x18 = a->unk0x68.unk0x08;
	if (g_unk0x00975e7c & 8 && a->unk0x00 != 32 && FUN_00411495(89) != 1) {
		if (a->unk0x44 > 0.0f)
			a->unk0x44 -= 0.2f;
		else
			a->unk0x44 = 0.0f;
	}
	if (FUN_00411495(89) != 1) {
		if (a->unk0x44 < 0.75f)
			a->unk0x44 += 0.1f;
		else
			a->unk0x44 = 0.75f;
	}
	else if (a->unk0x44 < a->unk0x48)
		a->unk0x44 += 0.1f;
	else
		a->unk0x44 = a->unk0x48;
	if (a->unk0x00 != 32)
		b->unk0x50 += PER_FRAME(a->unk0x10 * 0.00075f);
}

// Evidence: the extra jmp of an empty branch, before the fall begins.
// FUNCTION: ISLAND2 0x007eb09d
int FUN_007eb09d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk007eb09d* pThis;
	int kind = UNSET_INT;
	struct Vector3 rayDown;
	struct Vector3 start;
	struct Vector3 dir;
	unsigned char setAnim;
	int now;
	int mask;
	struct Vector3 movePos;
	struct Vector3 myPos;
	struct Vector3 impact;
	float myY;
	struct sUnk00401b8e* hitWall;
	float floor;
	struct sUnk00401b8e* hitGround;
	unsigned char enabled;
	struct Vector3 nextPos;
	struct sUnk00401b8e* hitFront;
	float hFloor = UNSET_FLOAT;
	struct Vector3 norm;
	struct Vector3 forward;
	struct Vector3 curPos;

	setAnim = 0;
	enabled = 1;
	now = 0;
	mask = 1;
	hitGround = 0;
	hitFront = 0;
	hitWall = 0;
	pThis = (struct sUnk007eb09d*) b;
	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc || pThis->unk0x18.unk0x00 != g_unk0x009749b8) {
		pThis->unk0x18.unk0x08 = 0;
		a->unk0x60 |= 2;
		pThis->unk0x18.unk0x48 = 0.75f;
		pThis->unk0x18.unk0x44 = 0.0f;
		if (g_unk0x009749b8 == 1) {
			pThis->unk0x18.unk0x00 = g_unk0x009749b8 = 32;
			pThis->unk0x18.unk0x20 = 0.0f;
			pThis->unk0x18.unk0x58 = 20.0f;
			pThis->unk0x18.unk0x50 = ACTOR_HEIGHT(a);
			pThis->unk0x18.unk0x54 = pThis->unk0x18.unk0x50 + 2.0f;
		}
		else if (g_unk0x009749b8) {
			pThis->unk0x18.unk0x00 = g_unk0x009749b8;
			g_unk0x009749b8 = 0;
		}
		if (g_unk0x05d50ec5 == 1) {
			pThis->unk0x18.unk0x20 = 0.0f;
			pThis->unk0x18.unk0x50 = 0.0f;
			pThis->unk0x18.unk0x54 = 0.0f;
			pThis->unk0x18.unk0x58 = 0.0f;
			pThis->unk0x18.unk0x5c = 0.0f;
			g_unk0x05d50ec5 = 0;
		}
	}
	if (pThis->unk0x18.unk0x00 != 35 && pThis->unk0x18.unk0x00 != 22) {
		FUN_007eaf41(&pThis->unk0x18, a);
		pThis->unk0x18.unk0x3c = a->unk0x50;
	}
	setAnim = FUN_007ea341(&pThis->unk0x18, a);
	if (pThis->unk0x18.unk0x00 != 22) {
		struct Vector3 rayStart;
		struct Vector3 down;
		struct Vector3 hitNormal;
		struct Vector3 contact;
		struct Vector3 feet;

		COPY_POSITION(feet, a);
		rayStart.x = feet.x;
		rayStart.y = feet.y;
		rayStart.z = feet.z;
		rayStart.y += 1.2f;
		if (FUN_00411495(89) == 1) {
			down.x = 0.0f;
			down.y = PER_FRAME(pThis->unk0x18.unk0x74.y) - 40.0f;
			down.z = 0.0f;
		}
		else {
			down.x = 0.0f;
			down.y = -8.0f;
			down.z = 0.0f;
		}
		if (FUN_00411495(89) == 1)
			hitGround = FUN_00428210(a, &rayStart, &down, &contact, &hitNormal, 3, 0.8f, 0.6f);
		else
			hitGround = FUN_00428210(a, &rayStart, &down, &contact, &hitNormal, 3, g_unk0x00942a30, g_unk0x00942a34);
		if (hitGround) {
			kind = *(int*) hitGround->unk0x00;
			g_unk0x05de1d98 = FUN_00429560();
			switch (kind) {
			case 'PIPQ':
				pThis->unk0x18.unk0x03 = 1;
				pThis->unk0x18.unk0x98 = hitGround;
				pThis->unk0x18.unk0x80 = contact;
				break;
			default:
				if (pThis->unk0x18.unk0x02) {
					pThis->unk0x18.unk0x03 = 0;
					pThis->unk0x18.unk0x98 = 0;
				}
				break;
			}
			if (FUN_00411495(89) == 1) {
				hFloor = hitNormal.y;
				if (hitGround && pThis->unk0x18.unk0x20 == 0.0f) {
					feet.y = hitNormal.y;
					a->unk0x0c.y = feet.y;
				}
			}
			else if (hitGround && hitNormal.y >= pThis->unk0x18.unk0x54) {
				hFloor = hitNormal.y;
				feet.y = hitNormal.y;
				a->unk0x0c.y = feet.y;
				if (pThis->unk0x18.unk0x20 != 0.0f) {
					setAnim = 33;
					pThis->unk0x18.unk0x20 = 0.0f;
					pThis->unk0x18.unk0x50 = 0.0f;
					pThis->unk0x18.unk0x54 = 0.0f;
					pThis->unk0x18.unk0x58 = 0.0f;
					pThis->unk0x18.unk0x5c = 0.0f;
					pThis->unk0x18.unk0x02 = 1;
				}
			}
		}
		else if (FUN_00411495(89) == 1) {
			pThis->unk0x18.unk0x02 = 1;
			pThis->unk0x18.unk0x03 = 0;
			pThis->unk0x18.unk0x98 = 0;
			g_unk0x05de1d98 = FUN_00429560();
		}
		else {
			hFloor = FUN_00881a12(&rayStart, 4.0f);
			if (hFloor > pThis->unk0x18.unk0x54)
				a->unk0x0c.y = hFloor;
		}
	}
	if (FUN_0042332b(a->unk0x08) != 32 && FUN_00411495(89) == 1)
		FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	else if (FUN_00411495(89) != 1)
		FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	if (pThis->unk0x18.unk0x00 != 32 && !pThis->unk0x18.unk0x03 && pThis->unk0x18.unk0x00 != 22) {
		if (kind == 'DNAL' && FUN_00411495(89) != 1)
			FUN_007e83f0(a);
	}
	else if (pThis->unk0x18.unk0x03 && pThis->unk0x18.unk0x00 != 35 && !pThis->unk0x18.unk0x06 && FUN_00411495(89) == 1) {
		struct Vector3 across;
		float dot;
		struct Vector3 upward;
		struct Vector3 front;

		COPY_ROW(front, a->unk0x0c, 2);
		upward.x = pThis->unk0x18.unk0x80.x;
		upward.y = pThis->unk0x18.unk0x80.y;
		upward.z = pThis->unk0x18.unk0x80.z;
		FUN_00881810(&upward);
		dot = upward.x * front.x + upward.y * front.y + upward.z * front.z;
		front.x -= dot * upward.x;
		front.y -= dot * upward.y;
		front.z -= dot * upward.z;
		FUN_00881810(&front);
		across.x = upward.y * front.z - upward.z * front.y;
		across.y = upward.z * front.x - upward.x * front.z;
		across.z = upward.x * front.y - upward.y * front.x;
		a->unk0x0c.m[0][0] = across.x;
		a->unk0x0c.m[0][1] = across.y;
		a->unk0x0c.m[0][2] = across.z;
		a->unk0x0c.m[1][0] = upward.x;
		a->unk0x0c.m[1][1] = upward.y;
		a->unk0x0c.m[1][2] = upward.z;
		a->unk0x0c.m[2][0] = front.x;
		a->unk0x0c.m[2][1] = front.y;
		a->unk0x0c.m[2][2] = front.z;
		g_unk0x05de1d98 = -1;
	}
	COPY_ROW(forward, a->unk0x0c, 2);
	pThis->unk0x18.unk0x74.x = PER_FRAME(SCALED(pThis->unk0x18.unk0x44, forward.x));
	pThis->unk0x18.unk0x74.y = PER_FRAME(SCALED(pThis->unk0x18.unk0x44, forward.y));
	pThis->unk0x18.unk0x74.z = PER_FRAME(SCALED(pThis->unk0x18.unk0x44, forward.z));
	if (pThis->unk0x18.unk0x03 && !pThis->unk0x18.unk0x02) {
		struct Vector3 along;

		COPY_ROW(along, pThis->unk0x18.unk0x98->unk0x0c, 0);
		along.x = SCALED(pThis->unk0x18.unk0x38, along.x);
		along.y = SCALED(pThis->unk0x18.unk0x38, along.y);
		along.z = SCALED(pThis->unk0x18.unk0x38, along.z);
		if (pThis->unk0x18.unk0x24 > 0.0f) {
			pThis->unk0x18.unk0x74.x = along.x;
			pThis->unk0x18.unk0x74.y = along.y;
			pThis->unk0x18.unk0x74.z = along.z;
		}
		else if (pThis->unk0x18.unk0x24 < 0.0f) {
			pThis->unk0x18.unk0x74.x = -along.x;
			pThis->unk0x18.unk0x74.y = -along.y;
			pThis->unk0x18.unk0x74.z = -along.z;
		}
	}
	COPY_POSITION(curPos, a);
	start.x = curPos.x;
	start.y = curPos.y;
	start.z = curPos.z;
	start.y += 1.2f;
	dir.x = pThis->unk0x18.unk0x74.x;
	dir.y = pThis->unk0x18.unk0x74.y;
	dir.z = pThis->unk0x18.unk0x74.z;
	if (FUN_00411495(89) == 1)
		hitWall = FUN_00428210(a, &start, &dir, &norm, &impact, 3, 0.8f, 0.6f);
	else
		hitWall = FUN_00428210(a, &start, &dir, &norm, &impact, 3, g_unk0x00942a30, g_unk0x00942a34);
	if (hitWall) {
		struct Vector3 across;
		struct Vector3 move;
		float dot;
		int type = *(int*) hitWall->unk0x00;

		switch (type) {
		case 'PIPQ':
			break;
		default:
			move.x = pThis->unk0x18.unk0x74.x;
			move.y = 0.0f;
			move.z = pThis->unk0x18.unk0x74.z;
			dot = norm.x * move.x + norm.y * move.y + norm.z * move.z;
			pThis->unk0x18.unk0x74.x -= norm.x * dot;
			pThis->unk0x18.unk0x74.y -= norm.y * dot;
			pThis->unk0x18.unk0x74.z -= norm.z * dot;
			COPY_ROW(across, a->unk0x0c, 0);
			if (FUN_00411495(89) == 1 && pThis->unk0x18.unk0x24 == 0.0f) {
				dot = norm.x * across.x + norm.y * across.y + norm.z * across.z;
				if (dot > 0.0f)
					a->unk0x50 += PER_FRAME(0.19634955f);
				else
					a->unk0x50 -= PER_FRAME(0.19634955f);
			}
			start.x = curPos.x;
			start.y = curPos.y;
			start.z = curPos.z;
			start.y += 1.2f;
			dir.x = pThis->unk0x18.unk0x74.x;
			dir.y = pThis->unk0x18.unk0x74.y;
			dir.z = pThis->unk0x18.unk0x74.z;
			if (FUN_00411495(89) == 1) {
				if (FUN_00428210(a, &start, &dir, &norm, &impact, 3, 0.6f, 0.6f)) {
					pThis->unk0x18.unk0x74.x = 0.0f;
					pThis->unk0x18.unk0x74.y = 0.0f;
					pThis->unk0x18.unk0x74.z = 0.0f;
				}
			}
			else if (FUN_00428210(a, &start, &dir, &norm, &impact, 3, g_unk0x00942a30, g_unk0x00942a34)) {
				pThis->unk0x18.unk0x74.x = 0.0f;
				pThis->unk0x18.unk0x74.y = 0.0f;
				pThis->unk0x18.unk0x74.z = 0.0f;
			}
			break;
		}
	}
	movePos.x = a->unk0x0c.x + pThis->unk0x18.unk0x74.x;
	movePos.y = a->unk0x0c.y + pThis->unk0x18.unk0x74.y;
	movePos.z = a->unk0x0c.z + pThis->unk0x18.unk0x74.z;
	COPY_POSITION(myPos, a);
	if (hFloor > -8000.0f) {
		dir.x = 0.0f;
		dir.y = hFloor - myPos.y;
		dir.z = 0.0f;
	}
	else {
		dir.x = 0.0f;
		dir.y = -4.0f;
		dir.z = 0.0f;
	}
	if (pThis->unk0x18.unk0x20 != 0.0f) {
		if (pThis->unk0x18.unk0x54 > hFloor)
			movePos.y = pThis->unk0x18.unk0x54;
		else {
			movePos.y = hFloor;
			setAnim = 33;
			pThis->unk0x18.unk0x20 = 0.0f;
			pThis->unk0x18.unk0x50 = 0.0f;
			pThis->unk0x18.unk0x54 = 0.0f;
			pThis->unk0x18.unk0x58 = 0.0f;
			pThis->unk0x18.unk0x5c = 0.0f;
			pThis->unk0x18.unk0x02 = 1;
			pThis->unk0x18.unk0x98 = 0;
		}
	}
	if (FUN_00411495(89) == 1 && pThis->unk0x18.unk0x00 != 45 && pThis->unk0x18.unk0x00 != 22) {
		struct Vector3 right;
		struct Vector3 away;
		float amount;

		if (movePos.x < -39.9f) {
			movePos.x = -39.9f;
			away.x = 8.0f;
			away.y = 0.0f;
			away.z = 0.0f;
			COPY_ROW(right, a->unk0x0c, 0);
			amount = away.x * right.x + away.y * right.y + away.z * right.z;
			if (pThis->unk0x18.unk0x24 == 0.0f) {
				if (amount > 0.0f)
					a->unk0x50 += PER_FRAME(0.19634955f);
				else
					a->unk0x50 -= PER_FRAME(0.19634955f);
			}
		}
		else if (movePos.x > 39.9f) {
			movePos.x = 39.9f;
			away.x = -8.0f;
			away.y = 0.0f;
			away.z = 0.0f;
			COPY_ROW(right, a->unk0x0c, 0);
			amount = away.x * right.x + away.y * right.y + away.z * right.z;
			if (pThis->unk0x18.unk0x24 == 0.0f) {
				if (amount > 0.0f)
					a->unk0x50 += PER_FRAME(0.19634955f);
				else
					a->unk0x50 -= PER_FRAME(0.19634955f);
			}
		}
		if (movePos.z < -24.0f)
			movePos.z = -24.0f;
		else if (movePos.z > 24.0f)
			movePos.z = 24.0f;
	}
	COPY_VECTOR(a->unk0x0c, movePos);
	if (FUN_00411495(89) == 1 && a->unk0x0c.y < 0.6479f)
		a->unk0x0c.y = 0.6479f;
	setAnim = FUN_007e98d2(&pThis->unk0x18, a, setAnim);
	myY = ACTOR_HEIGHT(a);
	COPY_ROW(nextPos, a->unk0x0c, 2);
	nextPos.x *= 2.5f;
	nextPos.y *= 2.5f;
	nextPos.z *= 2.5f;
	nextPos.x += myPos.x;
	nextPos.y += myPos.y;
	nextPos.z += myPos.z;
	g_unk0x009d0cf4 = 1;
	floor = FUN_00881a12(&nextPos, 4.0f);
	if (floor < -1000.0f)
		floor = g_unk0x05de1ca0;
	{
		float depth;
		float lift;

		depth = -160.0f;
		lift = 80.0f;
		rayDown.x = 0.0f;
		rayDown.y = depth;
		rayDown.z = 0.0f;
		nextPos.y += lift;
	}
	g_unk0x009d0cf4 = 1;
	hitFront = FUN_00428a30(a, &nextPos, &rayDown, &norm, &impact, mask);
	if (hitFront && impact.y > floor)
		floor = impact.y;
	if (myY - floor > 2.0f && FUN_00881a12(&myPos, 4.0f) < a->unk0x0c.y && pThis->unk0x18.unk0x00 != 32 && pThis->unk0x18.unk0x00 != 22 && setAnim != 32) {
		if (FUN_00411495(89) == 1 && a->unk0x0c.z > -25.0f) {
		}
		else {
			struct Vector3 sndPos;

			pThis->unk0x18.unk0x20 = 0.0f;
			if (FUN_00411495(89) == 1)
				pThis->unk0x18.unk0x58 = 30.0f;
			else
				pThis->unk0x18.unk0x58 = g_unk0x00942a38;
			pThis->unk0x18.unk0x4c = 0.0f;
			pThis->unk0x18.unk0x54 = pThis->unk0x18.unk0x50 + 4.0f;
			pThis->unk0x18.unk0x50 = ACTOR_HEIGHT(a);
			setAnim = 32;
			COPY_POSITION(sndPos, a);
			FUN_00429ff0(g_unk0x05d50df4, &sndPos.x);
		}
	}
	if (FUN_00411495(89) == 1) {
		struct Vector3 facing;
		struct Vector3 here;

		COPY_ROW(facing, a->unk0x0c, 2);
		COPY_POSITION(here, a);
		if (a->unk0x0c.y > 9.25f && facing.y > 0.0f && pThis->unk0x18.unk0x00 != 32 && pThis->unk0x18.unk0x00 != 33) {
			struct Vector3 sndPos;

			pThis->unk0x18.unk0x20 = 0.0f;
			pThis->unk0x18.unk0x58 = 30.0f;
			pThis->unk0x18.unk0x4c = 0.0f;
			pThis->unk0x18.unk0x54 = pThis->unk0x18.unk0x50 + 4.0f;
			pThis->unk0x18.unk0x50 = ACTOR_HEIGHT(a);
			setAnim = 32;
			COPY_POSITION(sndPos, a);
			FUN_00429ff0(g_unk0x05d50df4, &sndPos.x);
		}
	}
	if (setAnim) {
		FUN_004232a3(a->unk0x08, setAnim, 0.0f);
		pThis->unk0x18.unk0x00 = setAnim;
		g_unk0x009749b8 = pThis->unk0x18.unk0x00;
	}
	now = FUN_0042332b(a->unk0x08);
	if (pThis->unk0x18.unk0x00 == 32)
		FUN_007e8a80(&pThis->unk0x18, a, now);
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.x = a->unk0x0c.x;
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.y = a->unk0x0c.y;
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.z = a->unk0x0c.z;
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.m[0][0] = a->unk0x0c.m[0][0];
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.m[1][0] = a->unk0x0c.m[1][0];
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.m[2][0] = a->unk0x0c.m[2][0];
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.m[0][1] = a->unk0x0c.m[0][1];
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.m[1][1] = a->unk0x0c.m[1][1];
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.m[2][1] = a->unk0x0c.m[2][1];
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.m[0][2] = a->unk0x0c.m[0][2];
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.m[1][2] = a->unk0x0c.m[1][2];
	g_unk0x00975e44[g_unk0x05de1e7c].unk0x0c.m[2][2] = a->unk0x0c.m[2][2];
	{
		struct Vector3 wanted;
		struct sUnk00424c9c* cam;
		struct Vector3 offset;
		struct Matrix4* pTarget;
		float factor;

		cam = &g_unk0x009ccb18;
		offset.x = 0.0f;
		offset.y = 12.0f;
		offset.z = -14.0f;
		pTarget = &a->unk0x0c;
		if (FUN_00411495(89) != 1)
			factor = 0.1f;
		else if (pThis->unk0x18.unk0x00 != 32)
			factor = 0.1f;
		else
			factor = 0.8f;
		cam->unk0x0c.x = pTarget->x;
		cam->unk0x0c.y = pTarget->y + 4.0f;
		cam->unk0x0c.z = pTarget->z;
		FUN_00422772(&wanted, pTarget, &offset);
		if (g_unk0x00979ca0 && FUN_00411495(89) != 1) {
			float dist;
			struct Vector3 diff;

			diff.x = cam->unk0x00.x - cam->unk0x0c.x;
			diff.y = cam->unk0x00.y - cam->unk0x0c.y;
			diff.z = cam->unk0x00.z - cam->unk0x0c.z;
			dist = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
			if (dist < g_unk0x00974d50) {
				if (pThis->unk0x18.unk0x44 > 0.0f) {
					cam->unk0x00.x += PER_FRAME(pThis->unk0x18.unk0x74.x);
					cam->unk0x00.z += PER_FRAME(pThis->unk0x18.unk0x74.z);
				}
				else {
					cam->unk0x00.x -= PER_FRAME(cam->unk0x3c.x);
					cam->unk0x00.z -= PER_FRAME(cam->unk0x3c.z);
				}
			}
		}
		if (FUN_00411495(89) == 1) {
			cam->unk0x00.x += (wanted.x - cam->unk0x00.x) * factor;
			if (cam->unk0x00.x < -37.9f)
				cam->unk0x00.x = -37.9f;
			else if (cam->unk0x00.x > 37.9f)
				cam->unk0x00.x = 37.9f;
			cam->unk0x00.y += (wanted.y - cam->unk0x00.y) * factor;
			cam->unk0x00.z += (wanted.z - cam->unk0x00.z) * factor;
			if (cam->unk0x00.z < -21.9f)
				cam->unk0x00.z = -21.9f;
			else if (cam->unk0x00.z > 21.9f)
				cam->unk0x00.z = 21.9f;
		}
		else {
			cam->unk0x00.x += (wanted.x - cam->unk0x00.x) * factor;
			cam->unk0x00.y += (wanted.y - cam->unk0x00.y) * factor;
			cam->unk0x00.z += (wanted.z - cam->unk0x00.z) * factor;
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007ecb5d
int FUN_007ecb5d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00401b8e* hitSomething;
	struct sUnk007eb09d* pThis;
	int mask;
	struct Vector3 from;
	struct Vector3 normalVec;
	struct Vector3 hitPos;
	struct Vector3 theRay;

	mask = 1;
	hitSomething = 0;
	pThis = (struct sUnk007eb09d*) b;
	if (FUN_00411495(89) != 1) {
		COPY_POSITION(from, a);
		from.y += 4.0f;
		g_unk0x009d0cf4 = 1;
		theRay.x = 0.0f;
		theRay.y = 1.2f;
		theRay.z = 0.0f;
		theRay.x += PER_FRAME(pThis->unk0x18.unk0x74.x);
		theRay.z += PER_FRAME(pThis->unk0x18.unk0x74.z);
		hitSomething = FUN_00428210(a, &from, &theRay, &normalVec, &hitPos, mask, g_unk0x00942a30, g_unk0x00942a34);
		if (hitSomething && normalVec.y < 0.0f) {
			struct Vector3 velocity;
			float dot;

			velocity.x = pThis->unk0x18.unk0x74.x;
			velocity.y = 0.0f;
			velocity.z = pThis->unk0x18.unk0x74.z;
			dot = normalVec.x * velocity.x + normalVec.y * velocity.y + normalVec.z * velocity.z;
			if (dot <= 0.0f) {
				struct Vector3 up;

				pThis->unk0x18.unk0x74.x -= normalVec.x * dot;
				pThis->unk0x18.unk0x74.z -= normalVec.z * dot;
				theRay.x = 0.0f;
				theRay.y = 1.2f - normalVec.y * dot;
				theRay.z = 0.0f;
				theRay.x += pThis->unk0x18.unk0x74.x;
				theRay.z += pThis->unk0x18.unk0x74.z;
				if (FUN_00428210(a, &from, &theRay, &normalVec, &hitPos, mask, g_unk0x00942a30, g_unk0x00942a34)) {
					COPY_ROW(up, a->unk0x0c, 1);
					if (normalVec.y > -1.0f) {
						pThis->unk0x18.unk0x74.x = 0.0f;
						pThis->unk0x18.unk0x74.y = 0.0f;
						pThis->unk0x18.unk0x74.z = 0.0f;
					}
					if (up.y < 0.9f) {
						g_unk0x009749b8 = 55;
						FUN_004232a3(a->unk0x08, 55, 0.0f);
						g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 &= ~2;
						FUN_004114b7(pThis->unk0x00.unk0x00, 1);
					}
				}
			}
		}
	}
	if (pThis->unk0x18.unk0x44 <= 0.0f && pThis->unk0x18.unk0x00 != 22 && pThis->unk0x18.unk0x00 != 45 && FUN_00411495(89) != 1 && pThis->unk0x18.unk0x00 != 32) {
		g_unk0x009749b8 = 28;
		FUN_004232a3(a->unk0x08, 28, 0.0f);
		FUN_004232a3(g_unk0x00975e44[g_unk0x05de1e7c].unk0x08, 2, 0.0f);
		FUN_004114b7(pThis->unk0x00.unk0x00, 1);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007eceb0
int FUN_007eceb0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk007eb09d* pThis = (struct sUnk007eb09d*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved007eb09d[] = {
	FILE_PART(0x18, struct sUnk007eb09d, unk0x18),
	FILE_POINTER(0xb0, struct sUnk007eb09d, unk0x18.unk0x98)
};

// FUNCTION: ISLAND2 0x007eceec
int FUN_007eceec(struct sUnk0041abfe* a, void** b)
{
	struct sUnk007eb09d* pThis = (struct sUnk007eb09d*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0xb4, saved007eb09d, PART_COUNT(saved007eb09d));
}

// FUNCTION: ISLAND2 0x007ecf11
int FUN_007ecf11(struct sUnk0041abfe* a, void* b)
{
	struct sUnk007eb09d* pThis = (struct sUnk007eb09d*) a;

	LoadLayout(pThis, b, 0xb4, saved007eb09d, PART_COUNT(saved007eb09d));
	return 1;
}

// FUNCTION: ISLAND2 0x007ecf4d
struct sUnk0041abfe* FUN_007ecf4d(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk007eb09d* pThis;

	if (!c) {
		pThis = (struct sUnk007eb09d*) FUN_0041c028(sizeof(struct sUnk007eb09d), 1, FILE_NAME, 3390);
		pThis->unk0x00.unk0x04 = &g_unk0x00942a40;
	}
	else
		pThis = (struct sUnk007eb09d*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18.unk0x44 = 0.0f;
	pThis->unk0x18.unk0x00 = 22;
	pThis->unk0x18.unk0x02 = 1;
	pThis->unk0x18.unk0x03 = 0;
	pThis->unk0x18.unk0x24 = 0.0f;
	pThis->unk0x18.unk0x3c = 0.0f;
	pThis->unk0x18.unk0x1c = 0;
	pThis->unk0x18.unk0x20 = 0.0f;
	pThis->unk0x18.unk0x50 = 0.0f;
	pThis->unk0x18.unk0x54 = 0.0f;
	pThis->unk0x18.unk0x58 = 0.0f;
	pThis->unk0x18.unk0x5c = 0.0f;
	pThis->unk0x18.unk0x4c = 0.0f;
	pThis->unk0x18.unk0x40 = 0;
	pThis->unk0x18.unk0x60 = 0.0f;
	pThis->unk0x18.unk0x80.x = 0.0f;
	pThis->unk0x18.unk0x80.y = 8.0f;
	pThis->unk0x18.unk0x80.z = 0.0f;
	pThis->unk0x18.unk0x8c.x = 0.0f;
	pThis->unk0x18.unk0x8c.y = 10.0f;
	pThis->unk0x18.unk0x8c.z = -14.0f;
	g_unk0x05d50ec0 = 0.0f;
	pThis->unk0x18.unk0x28 = 0.0f;
	pThis->unk0x18.unk0x48 = 0.75f;
	pThis->unk0x18.unk0x0c = 16;
	pThis->unk0x18.unk0x14 = 16;
	pThis->unk0x18.unk0x10 = 0;
	pThis->unk0x18.unk0x18 = 0;
	pThis->unk0x18.unk0x04 = 0;
	pThis->unk0x18.unk0x01 = 0;
	g_unk0x05d50eb4 = 5;
	pThis->unk0x18.unk0x06 = 0;
	pThis->unk0x18.unk0x64 = 0.0f;
	g_unk0x05d50ec5 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007ed11b
int FUN_007ed11b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk007eb09d* pThis = (struct sUnk007eb09d*) b;

	FUN_0041c050(b);
	return 1;
}
