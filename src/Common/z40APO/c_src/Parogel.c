#include <math.h>
#include <string.h>

#include "Platform.h"
#include "Restored.h"
#include "Collision.h"
#include "GSMS_MI.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00401a20.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00880ad0.h"
#include "unk00881810.h"

#include "Common/Z38PAR/c_hdrs/test.h"
#include "Common/z40APO/c_hdrs/Init.h"
#include "Common/z40APO/c_hdrs/Para.h"
#include "Common/z40APO/c_hdrs/Parogel.h"
#include "Common/z40APO/c_hdrs/Rockmon.h"
#include "Common/z40APO/c_hdrs/unk006fb810.h"
#include "Common/z40APO/c_hdrs/unk006fba60.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z40APO\\c_src\\Parogel.c"

// Evidence: the angles are passed with fld and fstp, which shows their parentheses (docs/matching.md).
#define TURN_PART(part, x, y, z) FUN_004220a1(part, (x), (y), (z))

struct sUnk0041af55 g_unk0x00907a40 = {FUN_006fdce7, FUN_006ffe88, FUN_007005b0, FUN_006ffe9b, FUN_006ffee4, FUN_006ffec6};
struct Matrix4 g_unk0x05d50198;
struct Matrix4 g_unk0x05d501d8;

// Checks a move against the box of an actor, and returns where it hits.
// FUNCTION: ISLAND2 0x006fdbb0
int FUN_006fdbb0(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, struct Vector3* e)
{
	struct Vector3 localTo;
	struct Vector3 normal;
	struct Vector3 begin;
	struct Vector3 hitPos;
	float dist;
	struct Vector3 mid;
	struct Vector3 half;

	FUN_00429510(a, &mid, &half);
	half.x *= 1.2f;
	half.y *= 1.2f;
	half.z *= 1.2f;
	FUN_00422c22(&begin, b, &a->unk0x0c);
	FUN_00422c22(&localTo, c, &a->unk0x0c);
	begin.x += mid.x;
	begin.y += mid.y;
	begin.z += mid.z;
	localTo.x += mid.x;
	localTo.y += mid.y;
	localTo.z += mid.z;
	dist = FUN_0088101c(&begin, &localTo, &half, &hitPos, &normal);
	if (dist >= 0.0f && dist <= 1.0f) {
		hitPos.x -= mid.x;
		hitPos.y -= mid.y;
		hitPos.z -= mid.z;
		FUN_00422772(d, &a->unk0x0c, &hitPos);
		FUN_004227e6(e, &a->unk0x0c, &normal);
		return 1;
	}
	return 0;
}


static int ouch;

// Moves the jumper, counts the score and follows with the camera.
// Evidence: the double comparison of hitText. The code tests twice, here and in two other functions; the game loops write out TRUE as well.
// Evidence: the 0.0 that is added to x is in the code.
// FUNCTION: ISLAND2 0x006fdce7
int FUN_006fdce7(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006fdce7* pThis = (struct sUnk006fdce7*) b;
	struct Vector3 markPos;
	struct Vector3 soundVec;
	struct Matrix4 rot;
	struct Matrix4 turnMatrix;
	struct Vector3 moveDir;
	struct Vector3 wantedVec;
	struct Vector3 savedPos;
	struct Vector3 velocity; // not used
	struct Vector3 jumpVec;
	struct sUnk00424c9c* pCam;
	int animPos;
	float distLarge = UNSET_FLOAT;
	float airSpeed;
	struct Vector3 rocketPos;
	float midRingDist = UNSET_FLOAT;
	int i;
	char touched;
	char curAnim;
	float lastDist = UNSET_FLOAT;
	char wasTarget;
	char* hitText;
	struct Vector3 facing;
	struct Vector3 push;
	struct Vector3 offset;
	int done;
	struct Matrix4* partTwo;
	struct Matrix4* partOne;
	struct Matrix4* partThree;
	int phrase;
	struct Vector3 toRing;
	struct Matrix4 view; // not used
	struct Matrix4* follow;
	struct Vector3 contact;
	char sum;
	struct Vector3 norm;
	int result;
	float scale;

	pCam = &g_unk0x009ccb18;
	if (pThis->unk0xb4 == 0.0)
		FUN_0042a1a0(g_unk0x05d4fd88);
	else {
		pThis->unk0xb4 += PER_FRAME(1.0f);
		if (pThis->unk0xb4 > 240.0f)
			pThis->unk0xb4 = 0.0f;
	}
	COPY_POSITION(soundVec, &g_unk0x00975e44[44]);
	FUN_00429ff0(g_unk0x05d4fdbc, &soundVec.x);
	COPY_POSITION(savedPos, a);
	COPY_POSITION(jumpVec, a);
	if (g_unk0x05d50038) {
		COPY_POSITION(markPos, &g_unk0x00975e44[4]);
		FUN_00429ff0(g_unk0x05d4fdc0, &markPos.x);
		TO_RING(distLarge);
	}
	if (g_unk0x05d50034) {
		COPY_POSITION(markPos, &g_unk0x00975e44[5]);
		FUN_00429ff0(g_unk0x05d4fdc4, &markPos.x);
		TO_RING(midRingDist);
	}
	if (g_unk0x05d5003c) {
		COPY_POSITION(markPos, &g_unk0x00975e44[3]);
		FUN_00429ff0(g_unk0x05d4fdc0, &markPos.x);
		TO_RING(lastDist);
	}
	switch (pThis->unk0x38) {
	case 0:
		FUN_0042336a(a->unk0x08, 1.0f);
		g_unk0x00975e44[10].unk0x4c = PI * 1.5f;
		g_unk0x00975e44[10].unk0x50 = PI;
		COPY_POSITION(rocketPos, &g_unk0x00975e44[10]);
		FUN_004221e4(&g_unk0x00975e44[10].unk0x0c, g_unk0x00975e44[10].unk0x4c, g_unk0x00975e44[10].unk0x50, g_unk0x00975e44[10].unk0x54, rocketPos.x, rocketPos.y, rocketPos.z);
		partOne = FUN_00425a00(g_unk0x00975e44[10].unk0x04, 1);
		TURN_PART(partOne, 0.0f, pThis->unk0x80, 0.0f);
		partTwo = FUN_00425a00(g_unk0x00975e44[10].unk0x04, 2);
		TURN_PART(partTwo, 0.0f, pThis->unk0x84, 0.0f);
		partThree = FUN_00425a00(g_unk0x00975e44[10].unk0x04, 3);
		TURN_PART(partThree, pThis->unk0x88, 0.0f, 0.0f);
		pThis->unk0x80 -= PER_FRAME(0.02f);
		pThis->unk0x84 += PER_FRAME(0.02f);
		pThis->unk0x88 += PER_FRAME(0.02f);
		if (pThis->unk0x88 > DEGREES(120)) {
			pThis->unk0x64.z = 0.0f;
			pThis->unk0x64.y = 0.0f;
			pThis->unk0x64.x = 0.0f;
			pThis->unk0x38 = 1;
			FUN_0042a1a0(g_unk0x05d4fdd0);
		}
		break;
	case 1:
		FUN_0042336a(a->unk0x08, 1.0f);
		COPY_POSITION(rocketPos, &g_unk0x00975e44[10]);
		FUN_0042a1b0(g_unk0x05d4fdd4);
		if (pThis->unk0x88 > 0.0f) {
			rocketPos.y -= PER_FRAME(1.0f);
			rocketPos.x -= PER_FRAME(2.5f);
			g_unk0x00975e44[10].unk0x4c += PER_FRAME(0.007f);
			FUN_004221e4(&g_unk0x00975e44[10].unk0x0c, g_unk0x00975e44[10].unk0x4c, g_unk0x00975e44[10].unk0x50, g_unk0x00975e44[10].unk0x54, rocketPos.x, rocketPos.y, rocketPos.z);
			partOne = FUN_00425a00(g_unk0x00975e44[10].unk0x04, 1);
			TURN_PART(partOne, 0.0f, pThis->unk0x80, 0.0f);
			partTwo = FUN_00425a00(g_unk0x00975e44[10].unk0x04, 2);
			TURN_PART(partTwo, 0.0f, pThis->unk0x84, 0.0f);
			partThree = FUN_00425a00(g_unk0x00975e44[10].unk0x04, 3);
			TURN_PART(partThree, pThis->unk0x88, 0.0f, 0.0f);
			pThis->unk0x80 += PER_FRAME(0.09f);
			pThis->unk0x84 -= PER_FRAME(0.09f);
			pThis->unk0x88 -= PER_FRAME(0.09f);
		}
		else {
			g_unk0x00975e44[10].unk0x60 &= ~2;
			pThis->unk0x38 = 2;
		}
		COPY_VECTOR(g_unk0x00975e44[10].unk0x0c, rocketPos);
		break;
	case 2:
		if (pThis->unk0x60 < 0.85f)
			pThis->unk0x60 += PER_FRAME(0.1f);
		sum = 0;
		if (jumpVec.y < pThis->unk0x98 && g_unk0x05d50048[4].unk0x10 != 2) {
			for (i = 0; i < 5; i++)
				sum += g_unk0x05d50048[i].unk0x10;
			if (!sum)
				g_unk0x05d50048[4].unk0x10 = 2;
		}
		sum = 0;
		if (jumpVec.y < pThis->unk0x9c && g_unk0x05d50048[9].unk0x10 != 2) {
			for (i = 5; i < 10; i++)
				sum += g_unk0x05d50048[i].unk0x10;
			if (!sum)
				g_unk0x05d50048[9].unk0x10 = 2;
		}
		sum = 0;
		if (jumpVec.y < pThis->unk0xa0 && g_unk0x05d50048[14].unk0x10 != 2) {
			for (i = 10; i < 15; i++)
				sum += g_unk0x05d50048[i].unk0x10;
			if (!sum)
				g_unk0x05d50048[14].unk0x10 = 2;
			else
				FUN_004299c0(pThis->unk0xb0, 2, 1, 1);
		}
		if (FUN_0042332b(a->unk0x08) == 3)
			FUN_0042336a(a->unk0x08, 1.0f);
		pThis->unk0x7c = PER_FRAME(0.07f);
		if (g_unk0x00975e7c & 4) {
			a->unk0x4c += pThis->unk0x7c;
			if (a->unk0x4c > 2 * PI)
				a->unk0x4c -= 2 * PI;
		}
		if (g_unk0x00975e7c & 8) {
			a->unk0x4c -= pThis->unk0x7c;
			if (a->unk0x4c < 0.0f)
				a->unk0x4c += 2 * PI;
		}
		pThis->unk0x50 = (float) fabs(sin(a->unk0x4c) * 0.4f);
		pThis->unk0x50 += 0.4f;
		airSpeed = (float) sin(2.0f * a->unk0x4c);
		{
			float volume = pThis->unk0x50 - 0.4f;
			float note = volume * 25840.0f + 32000.0f;

			FUN_0042a200(g_unk0x05d4fd8c, (int) note);
		}
		FUN_0042a1a0(g_unk0x05d4fd8c);
		FUN_00422878(&turnMatrix);
		FUN_00422929(&turnMatrix, a->unk0x50);
		COPY_ROW(facing, turnMatrix, 2);
		facing.x = PER_FRAME(airSpeed) * facing.x;
		facing.y = PER_FRAME(airSpeed) * facing.y;
		facing.z = PER_FRAME(airSpeed) * facing.z;
		jumpVec.x += facing.x;
		jumpVec.y += facing.y;
		jumpVec.z += facing.z;
		pThis->unk0x58 = pThis->unk0x50;
		if (g_unk0x05d50030 > 0.0f)
			jumpVec.y -= PER_FRAME(pThis->unk0x58);
		else {
			pThis->unk0x38 = 5;
			COPY_POSITION(jumpVec, a);
			moveDir.x = savedPos.x - jumpVec.x;
			moveDir.y = savedPos.y - jumpVec.y;
			moveDir.z = savedPos.z - jumpVec.z;
			hitText = (char*) FUN_00428210(a, &jumpVec, &moveDir, &norm, &contact, 3, 12.0f, 12.0f);
			if (hitText) {
				if (!strnicmp(hitText, "TAR", 3))
					FUN_0042a1a0(g_unk0x05d4fdb8);
				else
					FUN_0042a1a0(g_unk0x05d4fdd8);
			}
		}
		if (g_unk0x05d50020 && g_unk0x00975e7c & 0x40) {
			FUN_00421c4d(g_unk0x05d4fd5c, "OGSGPO09", &phrase);
			FUN_0041dd01(phrase, -1);
			pThis->unk0x38 = 3;
			FUN_0042a1a0(g_unk0x05d4fd9c);
			FUN_0042a1a0(g_unk0x05d4fdac);
			FUN_004232a3(a->unk0x08, 4, 0.0f);
			pThis->unk0x58 = pThis->unk0x54;
		}
		break;
	case 3:
		if (a->unk0x4c > 0.0f && a->unk0x4c < 2 * PI) {
			if (a->unk0x4c < PI && a->unk0x4c > 0.0f)
				a->unk0x4c -= PER_FRAME(0.1f);
			else
				a->unk0x4c += PER_FRAME(0.1f);
		}
		else {
			a->unk0x4c = 0.0f;
			g_unk0x05d4fdec = 1;
			done = FUN_0042336a(a->unk0x08, 1.0f);
			animPos = (int) FUN_0042333f(a->unk0x08);
			if (done) {
				pThis->unk0x38 = 4;
				FUN_004232a3(a->unk0x08, 1, 0.0f);
				pThis->unk0x60 = 0.35f;
				pThis->unk0x64.y = 0.0f;
				pThis->unk0x64.z = -2.8f;
			}
		}
		jumpVec.y -= PER_FRAME(pThis->unk0x58);
		break;
	case 4:
		if (FUN_0042332b(a->unk0x08) == 1)
			FUN_0042336a(a->unk0x08, 1.0f);
		pThis->unk0x5c = (jumpVec.y + 50.0f) * pThis->unk0x58 / (pThis->unk0x14 + pThis->unk0x18);
		if (g_unk0x00975e7c & 4) {
			jumpVec.y += PER_FRAME(pThis->unk0x58 / 2.0f);
			pThis->unk0x5c *= 4.0f;
			if (FUN_0042332b(a->unk0x08) == 1)
				FUN_004232a3(g_unk0x00975e44[6].unk0x08, 10, 0.0f);
			else {
				animPos = (int) FUN_0042333f(a->unk0x08);
				if (animPos < 15)
					FUN_0042336a(a->unk0x08, 1.0f);
			}
		}
		else if (FUN_0042332b(a->unk0x08) == 10) {
			FUN_0042336a(a->unk0x08, -1.0f);
			if (FUN_0042333f(a->unk0x08) < 0.0f)
				FUN_004232a3(g_unk0x00975e44[6].unk0x08, 1, 0.0f);
			animPos = (int) FUN_0042333f(a->unk0x08);
			if (animPos <= 0.0f)
				FUN_004232a3(g_unk0x00975e44[6].unk0x08, 1, 0.0f);
		}
		jumpVec.y -= PER_FRAME(pThis->unk0x58);
		COPY_ROW(facing, a->unk0x0c, 2);
		facing.x *= 8.0f;
		facing.y *= 8.0f;
		facing.z *= 8.0f;
		facing.x = PER_FRAME(pThis->unk0x5c) * facing.x;
		facing.y = PER_FRAME(pThis->unk0x5c) * facing.y;
		facing.z = PER_FRAME(pThis->unk0x5c) * facing.z;
		jumpVec.x += facing.x;
		jumpVec.y += facing.y;
		jumpVec.z += facing.z;
		if (g_unk0x05d50038 && distLarge < pThis->unk0x20 && jumpVec.y < pThis->unk0x2c) {
			pThis->unk0x48 = 1;
			g_unk0x05d50024 = (int) RING_SCORE(pThis->unk0x20, distLarge, 1000.0f);
		}
		if (g_unk0x05d50034 && midRingDist < pThis->unk0x24 && jumpVec.y < pThis->unk0x30) {
			pThis->unk0x48 = 1;
			g_unk0x05d50024 = (int) RING_SCORE(pThis->unk0x24, midRingDist, 1500.0f);
		}
		if (g_unk0x05d5003c && lastDist < pThis->unk0x28 && jumpVec.y < pThis->unk0x34) {
			pThis->unk0x48 = 1;
			g_unk0x05d50024 = (int) RING_SCORE(pThis->unk0x28, lastDist, 2000.0f);
			if (g_unk0x05d50024 > 10000)
				g_unk0x05d50024 = 10000;
		}
		if (pThis->unk0x48) {
			g_unk0x05d50040 = 800;
			if (FUN_0042332b(a->unk0x08) == 10)
				g_unk0x05d50040 -= (int) ((int) FUN_0042333f(a->unk0x08) * 50.0f);
			g_unk0x05d50018 += g_unk0x05d50024;
			g_unk0x05d50018 += g_unk0x05d50040;
			pThis->unk0x38 = 5;
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 5, 0.0f);
			FUN_0042a1a0(g_unk0x05d4fde0);
		}
		else if (g_unk0x05d50030 < 0.0) {
			pThis->unk0x38 = 5;
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, 5, 0.0f);
			FUN_0042a1a0(g_unk0x05d4fdb4);
			g_unk0x05d50018 = 0.0f;
		}
		break;
	case 5:
		FUN_0042a1b0(g_unk0x05d4fdac);
		pThis->unk0x60 = 0.03f;
		pThis->unk0x64.z = 12.0f;
		pThis->unk0x64.x = 12.0f;
		if (FUN_0042332b(a->unk0x08) == 5) {
			result = FUN_0042336a(a->unk0x08, 1.0f);
			if (result == 1 || result == 2) {
				pThis->unk0x38 = 6;
				if (g_unk0x05d50018 >= 2000.0f)
					FUN_004232a3(g_unk0x00975e44[6].unk0x08, 9, 0.0f);
				else
					FUN_004232a3(g_unk0x00975e44[6].unk0x08, 8, 0.0f);
				g_unk0x05d4fdec = 2;
			}
		}
		else {
			pThis->unk0x38 = 6;
			g_unk0x05d50018 = 0.0f;
		}
		break;
	case 6:
		g_unk0x05d4fdf0 = 1;
		break;
	case 8:
		animPos = (int) FUN_0042333f(a->unk0x08);
		COPY_POSITION(jumpVec, a);
		push.x = PER_FRAME((60 - animPos) >> 4) * pThis->unk0x8c.x;
		push.y = PER_FRAME((60 - animPos) >> 4) * pThis->unk0x8c.y;
		push.z = PER_FRAME((60 - animPos) >> 4) * pThis->unk0x8c.z;
		jumpVec.x += push.x;
		jumpVec.y += push.y;
		jumpVec.z += push.z;
		COPY_VECTOR(a->unk0x0c, jumpVec);
		result = FUN_0042336a(a->unk0x08, 1.0f);
		if (result == 1 || result == 2) {
			pThis->unk0x38 = pThis->unk0x3c;
			FUN_004232a3(g_unk0x00975e44[6].unk0x08, pThis->unk0x40, 0.0f);
		}
		jumpVec.y -= PER_FRAME(pThis->unk0x58);
		COPY_VECTOR(a->unk0x0c, jumpVec);
		moveDir.x = savedPos.x - jumpVec.x;
		moveDir.y = savedPos.y - jumpVec.y;
		moveDir.z = savedPos.z - jumpVec.z;
		hitText = (char*) FUN_00428210(a, &jumpVec, &moveDir, &norm, &contact, 3, 1.2f, 1.2f);
		if ((hitText == NULL) == FALSE) {
			if (!strnicmp(hitText, "OGEL", 4))
				pThis->unk0x38 = 5;
		}
		break;
	}
	if (pThis->unk0x38 != 0 && pThis->unk0x38 != 1) {
		if (g_unk0x00975e7c & 1) {
			pThis->unk0x44 = 1;
			if (pThis->unk0x4c > 0.0f)
				pThis->unk0x4c -= 0.01f;
			if (pThis->unk0x4c > -0.14f)
				pThis->unk0x4c -= 0.01f;
		}
		else if (pThis->unk0x44 == 1 && pThis->unk0x4c < 0.0f)
			pThis->unk0x4c += 0.01f;
		if (g_unk0x00975e7c & 2) {
			pThis->unk0x44 = 2;
			if (pThis->unk0x4c < 0.0f)
				pThis->unk0x4c += 0.01f;
			if (pThis->unk0x4c < 0.14f)
				pThis->unk0x4c += 0.01f;
		}
		else if (pThis->unk0x44 == 2 && pThis->unk0x4c > 0.0f)
			pThis->unk0x4c -= 0.01f;
		if (pThis->unk0x44 == 1 && pThis->unk0x4c > 0.0)
			pThis->unk0x4c -= 0.01f;
		if (pThis->unk0x44 == 2 && pThis->unk0x4c < 0.0)
			pThis->unk0x4c += 0.01f;
		if (FABS(pThis->unk0x4c) < 0.00999f && FABS(pThis->unk0x4c) > -0.00001f) {
			pThis->unk0x4c = 0.0f;
			pThis->unk0x44 = 0;
		}
		if (pThis->unk0x38 == 2 || pThis->unk0x38 == 4)
			a->unk0x50 += PER_FRAME(pThis->unk0x4c);
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, jumpVec.x, jumpVec.y, jumpVec.z);
		COPY_POSITION(jumpVec, a);
		FUN_00429a10(&g_unk0x00975e44[79], &g_unk0x00975e44[2], 2.0f, 0.4f, g_unk0x05d50218, 0);
		g_unk0x05d50030 = jumpVec.y - g_unk0x05d50218[1].y;
		g_unk0x05d50190 = pThis->unk0x38 == 4;
		if (pThis->unk0x38 != 5 && pThis->unk0x38 != 6) {
			FUN_004225e5(&g_unk0x05d50198, &a->unk0x0c, FUN_00423858(a->unk0x08, 2));
			FUN_004225e5(&g_unk0x05d501d8, &a->unk0x0c, FUN_00423858(a->unk0x08, 4));
		}
		else {
			FUN_004299c0(pThis->unk0xa8, 1, 1, 1);
			FUN_004299c0(pThis->unk0xa4, 1, 1, 1);
		}
	}
	FUN_004221e4(&rot, 0.0f, a->unk0x50, a->unk0x54, jumpVec.x, jumpVec.y, jumpVec.z);
	offset.x = pThis->unk0x64.x + 0.0f;
	offset.y = pThis->unk0x64.y + 13.6f;
	offset.z = pThis->unk0x64.z + -1.6f;
	follow = &rot;
	scale = pThis->unk0x60;
	pCam->unk0x0c.x = follow->x;
	pCam->unk0x0c.y = pThis->unk0x74 * 8.0f + follow->y;
	pCam->unk0x0c.z = follow->z;
	FUN_00422772(&wantedVec, follow, &offset);
	pCam->unk0x00.x += (wantedVec.x - pCam->unk0x00.x) * scale;
	pCam->unk0x00.z += (wantedVec.z - pCam->unk0x00.z) * scale;
	pCam->unk0x00.y += (wantedVec.y - pCam->unk0x00.y) * scale;
	g_unk0x05d4fde8 = jumpVec.y;
	if (pThis->unk0x38 == 2 || pThis->unk0x38 == 4 || pThis->unk0x38 == 3) {
		COPY_POSITION(jumpVec, a);
		moveDir.x = jumpVec.x - savedPos.x;
		moveDir.y = jumpVec.y - savedPos.y;
		moveDir.z = jumpVec.z - savedPos.z;
		hitText = (char*) FUN_00428210(a, &jumpVec, &moveDir, &norm, &contact, 3, 1.2f, 1.2f);
		touched = 0;
		for (i = 0; i < 3; i++) {
			touched = FUN_006fdbb0(g_unk0x05d50178[i].unk0x00, &savedPos, &jumpVec, &contact, &norm);
			if (touched) {
				FUN_0042a1a0(g_unk0x05d4fdc8);
				i = 3;
			}
		}
		if ((hitText == NULL) == FALSE || touched) {
			wasTarget = 0;
			if (!touched) {
				for (i = 0; i < 15; i++) {
					if (!strnicmp(hitText, g_unk0x05d50048[i].unk0x04->unk0x00, 4)) {
						wasTarget = 1;
						if (!g_unk0x05d50048[i].unk0x10) {
							g_unk0x05d50048[i].unk0x10 = 1;
							g_unk0x05d50048[i].unk0x08->unk0x60 = 2;
							g_unk0x05d50018 += g_unk0x05d50048[i].unk0x0c;
							FUN_0042a1a0(g_unk0x05d4fd98);
							if (i < 5)
								g_unk0x05d50038 = 1;
							else if (i < 10)
								g_unk0x05d50034 = 1;
							else
								g_unk0x05d5003c = 1;
						}
					}
				}
			}
			if (!wasTarget) {
				if (!touched && !strnicmp(hitText, "OGEL", 4)) {
					pThis->unk0x38 = 5;
					FUN_004232a3(g_unk0x00975e44[6].unk0x08, 5, 0.0f);
					g_unk0x05d50018 = 0.0f;
				}
				else if (!touched && !strnicmp(hitText, "SKY1", 4)) {
					pThis->unk0x38 = 6;
					g_unk0x05d50018 = 0.0f;
					g_unk0x05d5001c = 1;
				}
				else {
					if (!touched) {
						if (!strnicmp(hitText, "RK", 2))
							FUN_0042a1a0(g_unk0x05d4fd90);
						if (!strnicmp(hitText, "RN", 2))
							FUN_0042a1a0(g_unk0x05d4fddc);
						if (!strnicmp(hitText, "BBT", 3))
							FUN_0042a1a0(g_unk0x05d4fdb0);
					}
					if (norm.x == 0.0f && norm.z == 0.0f) {
						norm.x = FUN_004209ae(2.0f) - 1.0f;
						norm.z = FUN_004209ae(2.0f) - 1.0f;
					}
					FUN_0088193e(&pThis->unk0x8c, &moveDir, &norm);
					pThis->unk0x8c.y = -0.2f;
					pThis->unk0x3c = pThis->unk0x38;
					curAnim = FUN_0042332b(a->unk0x08);
					if (curAnim != 7)
						pThis->unk0x40 = curAnim;
					pThis->unk0x38 = 8;
					// Only every other time the first one, which the original never says.
					ouch = PlatformRestores() && !ouch;
					FUN_00421c4d(g_unk0x05d4fd5c, ouch ? "OGSGPO10" : "OGSGPO11", &phrase);
					FUN_0041dd01(phrase, -1);
					FUN_004232a3(g_unk0x00975e44[6].unk0x08, 7, 0.0f);
				}
			}
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006ffe88
int FUN_006ffe88(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006fdce7* pThis = (struct sUnk006fdce7*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006ffe9b
int FUN_006ffe9b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006fdce7* pThis = (struct sUnk006fdce7*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x006ffec6
int FUN_006ffec6(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006fdce7* pThis = (struct sUnk006fdce7*) a;

	*b = &pThis->unk0x38;
	return SAVED_TO(0xb8, 0x38);
}

// FUNCTION: ISLAND2 0x006ffee4
int FUN_006ffee4(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006fdce7* pThis = (struct sUnk006fdce7*) a;

	memcpy(&pThis->unk0x38, b, SAVED_TO(0xb8, 0x38));
	return 1;
}

// FUNCTION: ISLAND2 0x006fff0f
struct sUnk0041abfe* FUN_006fff0f(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006fdce7* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk006fdce7*) FUN_0041c028(sizeof(struct sUnk006fdce7), 1, FILE_NAME, 895);
		pThis->unk0x00.unk0x04 = &g_unk0x00907a40;
		pThis->unk0xa4 = FUN_00429900("footsmoke.par", &g_unk0x05d50198, 0.79f, 0.07f, -0.53f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		pThis->unk0xa8 = FUN_00429900("footsmoke.par", &g_unk0x05d501d8, -0.79f, 0.07f, -0.53f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		pThis->unk0xb0 = FUN_00429900("T_gold.par", &g_unk0x00975e44[3].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
	}
	else
		pThis = (struct sUnk006fdce7*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x20 = 22.8f;
	pThis->unk0x24 = 11.5f;
	pThis->unk0x28 = 7.6f;
	pThis->unk0x2c = g_unk0x00975e44[4].unk0x0c.y + 3.0f;
	pThis->unk0x30 = (g_unk0x00975e44[5].unk0x0c.y += 0.0f);
	pThis->unk0x34 = g_unk0x00975e44[3].unk0x0c.y + 2.0f;
	FUN_004299c0(pThis->unk0xb0, 1, 1, 1);
	FUN_004299c0(pThis->unk0xa4, 2, 1, 1);
	FUN_004299c0(pThis->unk0xa8, 2, 1, 1);
	pThis->unk0x14 = 2000.0f;
	pThis->unk0x18 = 400.0f;
	a->unk0x0c.x = 0.0f;
	a->unk0x0c.y = pThis->unk0x14;
	a->unk0x0c.z = 0.0f;
	g_unk0x05d50028 = pThis->unk0x14;
	FUN_004232a3(g_unk0x00975e44[6].unk0x08, 3, 0.0f);
	pThis->unk0x1c = 0.17f;
	pThis->unk0x4c = 0.0f;
	pThis->unk0x44 = 0;
	pThis->unk0x38 = 0;
	pThis->unk0x54 = 0.3f;
	pThis->unk0x50 = 0.0f;
	pThis->unk0x58 = 0.5f;
	pThis->unk0x5c = SCALED(pThis->unk0x58, pThis->unk0x1c);
	pThis->unk0x64.x = 16.0f;
	pThis->unk0x64.y = 0.0f;
	pThis->unk0x64.z = 4.0f;
	pThis->unk0x60 = 0.15f;
	pThis->unk0x74 = 0.25f;
	pThis->unk0x70 = 0.0f;
	pThis->unk0x48 = 0;
	pThis->unk0x88 = 0.0f;
	pThis->unk0x84 = 0.0f;
	pThis->unk0x80 = 0.0f;
	g_unk0x00975e44[11].unk0x0c.x = 0.0f;
	g_unk0x00975e44[11].unk0x0c.y = 0.0f;
	g_unk0x00975e44[11].unk0x0c.z = 0.0f;
	g_unk0x05d50038 = g_unk0x05d50034 = g_unk0x05d5003c = 0;
	g_unk0x05d50020 = 0;
	g_unk0x05d50040 = 0;
	g_unk0x05d50018 = 0.0f;
	g_unk0x05d50030 = 0.0f;
	g_unk0x05d5001c = 0;
	g_unk0x05d4fde8 = pThis->unk0x14;
	g_unk0x05d4fdf0 = 0;
	g_unk0x05d5002c = 0;
	g_unk0x05d50048[0].unk0x00 = &g_unk0x00975e44[12];
	g_unk0x05d50048[1].unk0x00 = &g_unk0x00975e44[14];
	g_unk0x05d50048[2].unk0x00 = &g_unk0x00975e44[16];
	g_unk0x05d50048[3].unk0x00 = &g_unk0x00975e44[18];
	g_unk0x05d50048[4].unk0x00 = &g_unk0x00975e44[20];
	g_unk0x05d50048[5].unk0x00 = &g_unk0x00975e44[22];
	g_unk0x05d50048[6].unk0x00 = &g_unk0x00975e44[24];
	g_unk0x05d50048[7].unk0x00 = &g_unk0x00975e44[26];
	g_unk0x05d50048[8].unk0x00 = &g_unk0x00975e44[28];
	g_unk0x05d50048[9].unk0x00 = &g_unk0x00975e44[30];
	g_unk0x05d50048[10].unk0x00 = &g_unk0x00975e44[33];
	g_unk0x05d50048[11].unk0x00 = &g_unk0x00975e44[35];
	g_unk0x05d50048[12].unk0x00 = &g_unk0x00975e44[37];
	g_unk0x05d50048[13].unk0x00 = &g_unk0x00975e44[39];
	g_unk0x05d50048[14].unk0x00 = &g_unk0x00975e44[41];
	g_unk0x05d50048[0].unk0x04 = &g_unk0x00975e44[13];
	g_unk0x05d50048[1].unk0x04 = &g_unk0x00975e44[15];
	g_unk0x05d50048[2].unk0x04 = &g_unk0x00975e44[17];
	g_unk0x05d50048[3].unk0x04 = &g_unk0x00975e44[19];
	g_unk0x05d50048[4].unk0x04 = &g_unk0x00975e44[21];
	g_unk0x05d50048[5].unk0x04 = &g_unk0x00975e44[23];
	g_unk0x05d50048[6].unk0x04 = &g_unk0x00975e44[25];
	g_unk0x05d50048[7].unk0x04 = &g_unk0x00975e44[27];
	g_unk0x05d50048[8].unk0x04 = &g_unk0x00975e44[29];
	g_unk0x05d50048[9].unk0x04 = &g_unk0x00975e44[31];
	g_unk0x05d50048[10].unk0x04 = &g_unk0x00975e44[32];
	g_unk0x05d50048[11].unk0x04 = &g_unk0x00975e44[34];
	g_unk0x05d50048[12].unk0x04 = &g_unk0x00975e44[36];
	g_unk0x05d50048[13].unk0x04 = &g_unk0x00975e44[38];
	g_unk0x05d50048[14].unk0x04 = &g_unk0x00975e44[40];
	for (i = 0; i < 5; i++) {
		g_unk0x05d50048[i].unk0x08 = &g_unk0x00975e44[4];
		g_unk0x05d50048[i].unk0x0c = 250;
		g_unk0x05d50048[i + 5].unk0x08 = &g_unk0x00975e44[5];
		g_unk0x05d50048[i + 5].unk0x0c = 500;
		g_unk0x05d50048[i + 10].unk0x08 = &g_unk0x00975e44[3];
		g_unk0x05d50048[i + 10].unk0x0c = 750;
	}
	for (i = 0; i < 15; i++)
		g_unk0x05d50048[i].unk0x10 = 0;
	pThis->unk0x98 = 1400.0f;
	pThis->unk0x9c = 800.0f;
	pThis->unk0xa0 = 310.0f;
	g_unk0x00975e44[11].unk0x60 = 0;
	pThis->unk0xb4 = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x007005b0
int FUN_007005b0(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006fdce7* pThis = (struct sUnk006fdce7*) b;

	FUN_0041c050(b);
	return 1;
}
