#include <math.h>
#include <string.h>

#include "Platform.h"
#include "Collision.h"
#include "Material2.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00401a20.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00414d00.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00880ad0.h"
#include "unk00881810.h"

#include "Common/Z38PAR/c_hdrs/GameLoop.h"
#include "Common/Z38PAR/c_hdrs/Init.h"
#include "Common/Z38PAR/c_hdrs/Para.h"
#include "Common/Z38PAR/c_hdrs/test.h"
#include "Common/Z38PAR/c_hdrs/unk006d70f0.h"
#include "Common/Z38PAR/c_hdrs/unk006d7510.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z38PAR\\c_src\\test.c"

// The parentheses show in the order of the instructions.
#define TURN_PER_FRAME(value) ((float) (g_unk0x008a0850 * (value)))

struct sUnk0041af55 g_unk0x00901bf0 = {FUN_006d8843, FUN_006daa3f, FUN_006daf16, FUN_006daa52, FUN_006daa9b, FUN_006daa7d};
struct Matrix4 g_unk0x05d4e3f0;
struct Matrix4 g_unk0x05d4e430;

// Checks a move against the box of an actor, and returns where it hits.
// FUNCTION: ISLAND2 0x006d8730
int FUN_006d8730(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, struct Vector3* e)
{
	struct Vector3 localTo;
	struct Vector3 normal;
	struct Vector3 begin;
	struct Vector3 hitPos;
	float dist;
	struct Vector3 mid;
	struct Vector3 half;

	FUN_00429510(a, &mid, &half);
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

// Moves the jumper, counts the score and follows with the camera.
// Evidence: the double comparison of hitText. The code tests twice, here and in two other functions; the game loops write out TRUE as well.
// Evidence: the 0.0 that is added to x is in the code.
// FUNCTION: ISLAND2 0x006d8843
int FUN_006d8843(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006d8843* pThis = (struct sUnk006d8843*) b;
	struct Vector3 markPos;
	struct Matrix4 rot;
	struct Matrix4 turnMatrix;
	struct Vector3 moveDir;
	struct Vector3 wantedVec;
	struct Vector3 savedPos;
	struct Matrix4 windMat;
	struct Vector3 velocity;
	struct Vector3 fallDir;
	struct Vector3 jumpVec;
	struct sUnk00424c9c* pCam;
	int animPos;
	struct Vector3 windPos;
	float distLarge;
	float airSpeed;
	float midRingDist;
	float range;
	float lastDist;
	char* hitText;
	struct Vector3 facing;
	struct Vector3 push;
	struct Vector3 water;
	struct Vector3 offset;
	int done;
	int key;
	float drop;
	struct Vector3 toRing;
	struct Matrix4 view;
	struct Matrix4* follow;
	float gust;
	struct Vector3 contact;
	struct Vector3 norm;
	int result;
	float scale;

	pCam = &g_unk0x009ccb18;
	COPY_POSITION(windPos, &g_unk0x00975e44[3]);
	FUN_00429ff0(g_unk0x05d4e350, &windPos.x);
	COPY_POSITION(jumpVec, a);
	COPY_POSITION(savedPos, a);
	fallDir.x = 0.0f;
	fallDir.y = -8000.0f;
	fallDir.z = 0.0f;
	if (FUN_00428a60(a, &jumpVec, &fallDir, &norm, &contact, 3)) {
		drop = jumpVec.y * jumpVec.y;
		water.x = jumpVec.x;
		water.y = 0.0f;
		water.z = jumpVec.z;
		FUN_00429ff0(g_unk0x05d4e3a0, &water.x);
	}
	if (!g_unk0x05d4e320) {
		COPY_POSITION(markPos, &g_unk0x00975e44[37]);
		TO_RING(range);
		if (range < 26.0f && markPos.y + 4.0f > jumpVec.y && markPos.y - 5.0f < jumpVec.y) {
			if (a->unk0x4c > 4.0f && a->unk0x4c < 5.5f) {
				g_unk0x05d4e32c += 1000.0f;
				FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT14", &g_unk0x05d4e2e4);
				FUN_0041dd01(g_unk0x05d4e2e4, -1);
			}
			g_unk0x05d4e320 = 1;
			g_unk0x00975e44[6].unk0x60 = 2;
			g_unk0x05d4e32c += 250.0f;
			FUN_0042a1a0(g_unk0x05d4e384);
		}
		if (jumpVec.y - markPos.y < -8.0 && !g_unk0x05d4e320) {
			g_unk0x05d4e320 = 2;
		}
	}
	if (!g_unk0x05d4e31c) {
		COPY_POSITION(markPos, &g_unk0x00975e44[39]);
		TO_RING(range);
		if (range < 19.0f && markPos.y + 4.0f > jumpVec.y && markPos.y - 5.0f < jumpVec.y) {
			if (a->unk0x4c > 4.0f && a->unk0x4c < 5.5f) {
				g_unk0x05d4e32c += 1000.0f;
			}
			g_unk0x05d4e31c = 1;
			g_unk0x00975e44[7].unk0x60 = 2;
			g_unk0x05d4e32c += 500.0f;
			FUN_0042a1a0(g_unk0x05d4e384);
		}
		if (jumpVec.y - markPos.y < -8.0 && !g_unk0x05d4e31c) {
			g_unk0x05d4e31c = 2;
			if (g_unk0x05d4e320 == 2) {
				FUN_00421c4d(g_unk0x05d4e2f8, "LESGPT13", &g_unk0x05d4e2e4);
				FUN_0041dd01(g_unk0x05d4e2e4, -1);
			}
		}
	}
	if (!g_unk0x05d4e318) {
		COPY_POSITION(markPos, &g_unk0x00975e44[38]);
		TO_RING(range);
		if (range < 11.0f && markPos.y + 4.0f > jumpVec.y && markPos.y - 5.0f < jumpVec.y) {
			if (a->unk0x4c > 4.0f && a->unk0x4c < 5.5f) {
				g_unk0x05d4e32c += 1000.0f;
			}
			g_unk0x05d4e318 = 1;
			g_unk0x00975e44[5].unk0x60 = 2;
			g_unk0x05d4e32c += 750.0f;
			FUN_0042a1a0(g_unk0x05d4e384);
		}
		if (jumpVec.y - markPos.y < -8.0 && !g_unk0x05d4e318) {
			g_unk0x05d4e318 = 2;
		}
	}
	COPY_POSITION(jumpVec, a);
	COPY_POSITION(markPos, &g_unk0x00975e44[6]);
	TO_RING(distLarge);
	COPY_POSITION(markPos, &g_unk0x00975e44[7]);
	TO_RING(midRingDist);
	COPY_POSITION(markPos, &g_unk0x00975e44[5]);
	TO_RING(lastDist);
	gust = (FUN_004209ae(2.0f) - 1.0f) / 32.0f;
	g_unk0x05d4e308 += gust;
	FUN_004221e4(&windMat, 0.0f, g_unk0x05d4e308, 0.0f, 0.0f, 0.0f, 0.0f);
	COPY_ROW(facing, windMat, 2);
	pThis->unk0x54 = SCALED(pThis->unk0x4c, facing.x);
	pThis->unk0x58 = SCALED(pThis->unk0x4c, facing.z);
	pThis->unk0x54 = SCALED(pThis->unk0x54, pThis->unk0x20);
	pThis->unk0x58 = SCALED(pThis->unk0x58, pThis->unk0x20);
	switch (pThis->unk0x30) {
	case 0:
		pThis->unk0x30 = 1;
		break;
	case 1:
		FUN_0042a1a0(g_unk0x05d4e388);
		pThis->unk0x74 = TURN_PER_FRAME(0.07);
		if (g_unk0x00975e7c & 4) {
			a->unk0x4c += pThis->unk0x74;
			if (a->unk0x4c > 2 * PI)
				a->unk0x4c -= 2 * PI;
		}
		if (g_unk0x00975e7c & 8) {
			a->unk0x4c -= pThis->unk0x74;
			if (a->unk0x4c < 0.0f)
				a->unk0x4c += 2 * PI;
		}
		animPos = (int) FUN_0042333f(a->unk0x08);
		if (a->unk0x4c > PI / 5.0 && a->unk0x4c < PI * 0.75) {
			if (FUN_0042332b(a->unk0x08) == 3) {
				if (animPos > 4 && animPos < 56)
					FUN_0042336a(a->unk0x08, 1.0f);
				else
					FUN_004232a3(g_unk0x00975e44[8].unk0x08, 2, 0.0f);
			}
			if (FUN_0042332b(a->unk0x08) == 2) {
				animPos = (int) FUN_0042333f(a->unk0x08);
				if (animPos < 15)
					FUN_0042336a(a->unk0x08, 1.0f);
			}
		}
		else {
			if (FUN_0042332b(a->unk0x08) == 3)
				FUN_0042336a(a->unk0x08, 1.0f);
			if (FUN_0042332b(a->unk0x08) == 2) {
				if (animPos > 1) {
					FUN_0042336a(a->unk0x08, -1.0f);
					if (FUN_0042333f(a->unk0x08) < 0.0f)
						FUN_004232a3(g_unk0x00975e44[8].unk0x08, 3, 0.0f);
				}
				else
					FUN_004232a3(g_unk0x00975e44[8].unk0x08, 3, 0.0f);
			}
		}
		pThis->unk0x44 = (float) fabs(sin(a->unk0x4c) * 0.4f);
		pThis->unk0x44 += 0.4f;
		airSpeed = (float) sin(2.0f * a->unk0x4c);
		{
			float volume = pThis->unk0x44 - 0.4f;
			float note = volume * 17215.0f + 9114.0f;

			FUN_0042a200(g_unk0x05d4e37c, (int) note);
		}
		FUN_0042a1a0(g_unk0x05d4e37c);
		FUN_00422878(&turnMatrix);
		FUN_00422929(&turnMatrix, a->unk0x50);
		COPY_ROW(facing, turnMatrix, 2);
		facing.x = PER_FRAME(airSpeed) * facing.x;
		facing.y = PER_FRAME(airSpeed) * facing.y;
		facing.z = PER_FRAME(airSpeed) * facing.z;
		jumpVec.x += facing.x;
		jumpVec.y += facing.y;
		jumpVec.z += facing.z;
		pThis->unk0x4c = pThis->unk0x44;
		if (g_unk0x05d4e328 > 0.0f)
			jumpVec.y -= PER_FRAME(pThis->unk0x4c);
		else {
			pThis->unk0x30 = 4;
			COPY_POSITION(jumpVec, a);
			moveDir.x = savedPos.x - jumpVec.x;
			moveDir.y = savedPos.y - jumpVec.y;
			moveDir.z = savedPos.z - jumpVec.z;
			hitText = (char*) FUN_00428210(a, &jumpVec, &moveDir, &norm, &contact, 3, 12.0f, 12.0f);
			if (hitText) {
				if (!strnicmp(hitText, "TAR", 3))
					FUN_0042a1a0(g_unk0x05d4e39c);
				else
					FUN_0042a1a0(g_unk0x05d4e38c);
			}
			else
				FUN_0042a1a0(g_unk0x05d4e368);
			FUN_0042a1b0(g_unk0x05d4e388);
			FUN_0042a1b0(g_unk0x05d4e36c);
		}
		if (g_unk0x05d4e314 && g_unk0x00975e7c & 0x40) {
			pThis->unk0x30 = 2;
			FUN_004232a3(a->unk0x08, 4, 0.0f);
			FUN_0042a1a0(g_unk0x05d4e380);
			FUN_0042a1b0(g_unk0x05d4e388);
			FUN_0042a1a0(g_unk0x05d4e36c);
			pThis->unk0x4c = pThis->unk0x48;
		}
		break;
	case 2:
		if (a->unk0x4c > 0.0f && a->unk0x4c < 2 * PI) {
			if (a->unk0x4c < PI && a->unk0x4c > 0.0f)
				a->unk0x4c -= PER_FRAME(0.1f);
			else
				a->unk0x4c += PER_FRAME(0.1f);
		}
		else {
			a->unk0x4c = 0.0f;
			g_unk0x05d4e334 = 1;
			done = FUN_0042336a(a->unk0x08, 1.0f);
			animPos = (int) FUN_0042333f(a->unk0x08);
			if (done) {
				pThis->unk0x30 = 3;
				FUN_004232a3(a->unk0x08, 1, 0.0f);
				pThis->unk0x5c = 0.35f;
				pThis->unk0x60.y = 0.0f;
				pThis->unk0x60.z = -2.8f;
			}
		}
		jumpVec.y -= PER_FRAME(pThis->unk0x4c);
		break;
	case 3:
		FUN_0042a1a0(g_unk0x05d4e360);
		if (FUN_0042332b(a->unk0x08) == 1)
			FUN_0042336a(a->unk0x08, 1.0f);
		pThis->unk0x50 = SCALED(pThis->unk0x4c, jumpVec.y) / (pThis->unk0x14 + pThis->unk0x18);
		if (g_unk0x00975e7c & 4) {
			jumpVec.y += PER_FRAME(pThis->unk0x4c / 2.0f);
			pThis->unk0x50 *= 4.0f;
			if (FUN_0042332b(a->unk0x08) == 1)
				FUN_004232a3(g_unk0x00975e44[8].unk0x08, 10, 0.0f);
			else {
				animPos = (int) FUN_0042333f(a->unk0x08);
				if (animPos < 15)
					FUN_0042336a(a->unk0x08, 1.0f);
			}
		}
		else if (FUN_0042332b(a->unk0x08) == 10) {
			FUN_0042336a(a->unk0x08, -1.0f);
			animPos = (int) FUN_0042333f(a->unk0x08);
			if (animPos <= 0.0f)
				FUN_004232a3(g_unk0x00975e44[8].unk0x08, 1, 0.0f);
		}
		jumpVec.y -= PER_FRAME(pThis->unk0x4c);
		COPY_ROW(facing, a->unk0x0c, 2);
		facing.x *= 8.0f;
		facing.y *= 8.0f;
		facing.z *= 8.0f;
		facing.x = PER_FRAME(pThis->unk0x50) * facing.x;
		facing.y = PER_FRAME(pThis->unk0x50) * facing.y;
		facing.z = PER_FRAME(pThis->unk0x50) * facing.z;
		jumpVec.x += facing.x;
		jumpVec.y += facing.y;
		jumpVec.z += facing.z;
		if (g_unk0x05d4e320 == 1 && distLarge < pThis->unk0x24 && g_unk0x05d4e328 < 0.0) {
			pThis->unk0x38 = 1;
			g_unk0x05d4e338 = (int) RING_SCORE(pThis->unk0x24, distLarge, 1000.0f);
		}
		if (g_unk0x05d4e31c == 1 && midRingDist < pThis->unk0x28 && g_unk0x05d4e328 < 0.0) {
			pThis->unk0x38 = 1;
			g_unk0x05d4e338 = (int) RING_SCORE(pThis->unk0x28, midRingDist, 2500.0f);
		}
		if (g_unk0x05d4e318 == 1 && lastDist < pThis->unk0x2c && g_unk0x05d4e328 < 0.0) {
			pThis->unk0x38 = 1;
			g_unk0x05d4e338 = (int) RING_SCORE(pThis->unk0x2c, lastDist, 5000.0f);
			if (g_unk0x05d4e338 > 10000)
				g_unk0x05d4e338 = 10000;
		}
		if (pThis->unk0x38) {
			g_unk0x05d4e324 = 800;
			if (FUN_0042332b(a->unk0x08) == 10)
				g_unk0x05d4e324 -= (int) ((int) FUN_0042333f(a->unk0x08) * 50.0f);
			g_unk0x05d4e32c += g_unk0x05d4e338;
			g_unk0x05d4e32c += g_unk0x05d4e324;
			pThis->unk0x30 = 4;
			FUN_004232a3(g_unk0x00975e44[8].unk0x08, 5, 0.0f);
			FUN_0042a1a0(g_unk0x05d4e370);
		}
		else if (g_unk0x05d4e328 < 0.0) {
			COPY_POSITION(jumpVec, a);
			moveDir.x = savedPos.x - jumpVec.x;
			moveDir.y = savedPos.y - jumpVec.y;
			moveDir.z = savedPos.z - jumpVec.z;
			hitText = (char*) FUN_00428210(a, &jumpVec, &moveDir, &norm, &contact, 3, 12.0f, 12.0f);
			if (hitText)
				FUN_0042a1a0(g_unk0x05d4e374);
			else
				FUN_0042a1a0(g_unk0x05d4e378);
			pThis->unk0x3c = 1;
			pThis->unk0x30 = 4;
			FUN_004232a3(g_unk0x00975e44[8].unk0x08, 5, 0.0f);
			g_unk0x05d4e32c = 0.0f;
		}
		break;
	case 4:
		FUN_0042a1b0(g_unk0x05d4e360);
		pThis->unk0x5c = 0.03f;
		pThis->unk0x60.z = 12.0f;
		pThis->unk0x60.x = -12.0f;
		if (FUN_0042332b(a->unk0x08) == 5) {
			result = FUN_0042336a(a->unk0x08, 1.0f);
			if (result == 1 || result == 2) {
				pThis->unk0x30 = 5;
				if (g_unk0x05d4e32c >= 2000.0f)
					FUN_004232a3(g_unk0x00975e44[8].unk0x08, 9, 0.0f);
				else
					FUN_004232a3(g_unk0x00975e44[8].unk0x08, 8, 0.0f);
				g_unk0x05d4e334 = 2;
			}
		}
		else {
			pThis->unk0x30 = 5;
			g_unk0x05d4e32c = 0.0f;
		}
		break;
	case 5:
		g_unk0x05d4e330 = 1;
		if (!g_unk0x00979ca0)
			FUN_004299c0(pThis->unk0x8c, 1, 1, 1);
		break;
	case 7:
		animPos = (int) FUN_0042333f(a->unk0x08);
		COPY_POSITION(jumpVec, a);
		push.x = PER_FRAME((60 - animPos) >> 3) * pThis->unk0x78.x;
		push.y = PER_FRAME((60 - animPos) >> 3) * pThis->unk0x78.y;
		push.z = PER_FRAME((60 - animPos) >> 3) * pThis->unk0x78.z;
		jumpVec.x += push.x;
		jumpVec.y += push.y;
		jumpVec.z += push.z;
		COPY_VECTOR(a->unk0x0c, jumpVec);
		result = FUN_0042336a(a->unk0x08, 1.0f);
		if (result == 1 || result == 2) {
			pThis->unk0x30 = 1;
			FUN_004232a3(g_unk0x00975e44[8].unk0x08, 3, 0.0f);
		}
		jumpVec.y -= PER_FRAME(pThis->unk0x4c);
		COPY_VECTOR(a->unk0x0c, jumpVec);
		moveDir.x = savedPos.x - jumpVec.x;
		moveDir.y = savedPos.y - jumpVec.y;
		moveDir.z = savedPos.z - jumpVec.z;
		hitText = (char*) FUN_00428210(a, &jumpVec, &moveDir, &norm, &contact, 3, 1.2f, 1.2f);
		if ((hitText == NULL) == FALSE) {
			if (!strnicmp(hitText, "LAND", 4))
				pThis->unk0x30 = 4;
			if (!strnicmp(hitText, "TAR", 3)) {
				FUN_0042a1a0(g_unk0x05d4e39c);
				pThis->unk0x30 = 4;
			}
		}
		break;
	}
	if (g_unk0x00975e7c & 1) {
		pThis->unk0x34 = 1;
		if (pThis->unk0x40 > 0.0f)
			pThis->unk0x40 -= 0.01f;
		if (pThis->unk0x40 > -0.14f)
			pThis->unk0x40 -= 0.01f;
	}
	else if (pThis->unk0x34 == 1 && pThis->unk0x40 < 0.0f)
		pThis->unk0x40 += 0.01f;
	if (g_unk0x00975e7c & 2) {
		pThis->unk0x34 = 2;
		if (pThis->unk0x40 < 0.0f)
			pThis->unk0x40 += 0.01f;
		if (pThis->unk0x40 < 0.14f)
			pThis->unk0x40 += 0.01f;
	}
	else if (pThis->unk0x34 == 2 && pThis->unk0x40 > 0.0f)
		pThis->unk0x40 -= 0.01f;
	if (pThis->unk0x34 == 1 && pThis->unk0x40 > 0.0)
		pThis->unk0x40 -= 0.01f;
	if (pThis->unk0x34 == 2 && pThis->unk0x40 < 0.0)
		pThis->unk0x40 += 0.01f;
	if (FABS(pThis->unk0x40) < 0.00999f && FABS(pThis->unk0x40) > -0.00001f) {
		pThis->unk0x40 = 0.0f;
		pThis->unk0x34 = 0;
	}
	if (pThis->unk0x30 == 1 || pThis->unk0x30 == 3) {
		a->unk0x50 += PER_FRAME(pThis->unk0x40);
		if (a->unk0x50 < 0.0f)
			a->unk0x50 += 2 * PI;
		if (a->unk0x50 > 2 * PI)
			a->unk0x50 -= 2 * PI;
	}
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, jumpVec.x, jumpVec.y, jumpVec.z);
	COPY_POSITION(jumpVec, a);
	if (pThis->unk0x30 != 4 && pThis->unk0x30 != 6 && pThis->unk0x30 != 5) {
		jumpVec.x += PER_FRAME(pThis->unk0x54);
		jumpVec.z += PER_FRAME(pThis->unk0x58);
		COPY_VECTOR(a->unk0x0c, jumpVec);
	}
	FUN_004221e4(&rot, 0.0f, a->unk0x50, a->unk0x54, jumpVec.x, jumpVec.y, jumpVec.z);
	FUN_00429a10(&g_unk0x00975e44[34], &g_unk0x00975e44[3], 2.0f, 0.4f, g_unk0x05d4e3b0, 0);
	g_unk0x05d4e328 = jumpVec.y - g_unk0x05d4e3b0[1].y;
	g_unk0x05d4e3ec = 0;
	if (pThis->unk0x30 == 3) {
		g_unk0x05d4e3ec = 1;
		if (g_unk0x05d4e3b0[1].y < 4.5f)
			g_unk0x05d4e3ec = 0;
	}
	if (pThis->unk0x30 == 1 || pThis->unk0x30 == 2) {
		COPY_POSITION(jumpVec, a);
		moveDir.x = savedPos.x - jumpVec.x;
		moveDir.y = savedPos.y - jumpVec.y;
		moveDir.z = savedPos.z - jumpVec.z;
		hitText = (char*) FUN_00428210(a, &jumpVec, &moveDir, &norm, &contact, 3, 1.2f, 1.2f);
		if ((hitText == NULL) == FALSE || FUN_006d8730(&g_unk0x00975e44[9], &savedPos, &jumpVec, &contact, &norm) || FUN_006d8730(&g_unk0x00975e44[10], &savedPos, &jumpVec, &contact, &norm) || FUN_006d8730(&g_unk0x00975e44[11], &savedPos, &jumpVec, &contact, &norm)) {
			if (norm.x == 0.0f && norm.z == 0.0f) {
				norm.x = FUN_004209ae(2.0f) - 1.0f;
				norm.z = FUN_004209ae(2.0f) - 1.0f;
			}
			FUN_0088193e(&pThis->unk0x78, &moveDir, &norm);
			pThis->unk0x78.y = -0.2f;
			FUN_004232a3(g_unk0x00975e44[8].unk0x08, 7, 0.0f);
			pThis->unk0x30 = 7;
			if (hitText) {
				if (!strnicmp(hitText, "RNG1", 4) || !strnicmp(hitText, "RNG2", 4) || !strnicmp(hitText, "RNG3", 4))
					FUN_0042a1a0(g_unk0x05d4e33c);
				else if (!strnicmp(hitText, "PLNE", 4))
					FUN_0042a1a0(g_unk0x05d4e34c);
				else if (!strnicmp(hitText, "BALL", 4))
					FUN_0042a1a0(g_unk0x05d4e3a4);
			}
			else
				FUN_0042a1a0(g_unk0x05d4e344);
		}
	}
	if (pThis->unk0x30 != 4 && pThis->unk0x30 != 5) {
		FUN_004225e5(&g_unk0x05d4e3f0, &a->unk0x0c, FUN_00423858(a->unk0x08, 7));
		FUN_004225e5(&g_unk0x05d4e430, &a->unk0x0c, FUN_00423858(a->unk0x08, 5));
	}
	else {
		FUN_004299c0(pThis->unk0x88, 1, 1, 1);
		FUN_004299c0(pThis->unk0x84, 1, 1, 1);
	}
	offset.x = pThis->unk0x60.x + 0.0f;
	offset.y = pThis->unk0x60.y + 13.6f;
	offset.z = pThis->unk0x60.z + -4.0f;
	follow = &rot;
	scale = pThis->unk0x5c;
	pCam->unk0x0c.x = follow->x;
	pCam->unk0x0c.y = pThis->unk0x70 * 8.0f + follow->y;
	pCam->unk0x0c.z = follow->z;
	FUN_00422772(&wantedVec, follow, &offset);
	pCam->unk0x00.x += (wantedVec.x - pCam->unk0x00.x) * scale;
	pCam->unk0x00.z += (wantedVec.z - pCam->unk0x00.z) * scale;
	pCam->unk0x00.y += (wantedVec.y - pCam->unk0x00.y) * scale;
	g_unk0x05d4e30c = jumpVec.y;
	return 1;
}

// FUNCTION: ISLAND2 0x006daa3f
int FUN_006daa3f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d8843* pThis = (struct sUnk006d8843*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006daa52
int FUN_006daa52(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006d8843* pThis = (struct sUnk006d8843*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x006daa7d
int FUN_006daa7d(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006d8843* pThis = (struct sUnk006d8843*) a;

	*b = &pThis->unk0x30;
	return SAVED_TO(0xe0, 0x30);
}

// FUNCTION: ISLAND2 0x006daa9b
int FUN_006daa9b(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006d8843* pThis = (struct sUnk006d8843*) a;

	memcpy(&pThis->unk0x30, b, SAVED_TO(0xe0, 0x30));
	return 1;
}

// Evidence: the loop to 20 is in the code, and nothing is in it.
// FUNCTION: ISLAND2 0x006daac6
struct sUnk0041abfe* FUN_006daac6(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006d8843* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk006d8843*) FUN_0041c028(sizeof(struct sUnk006d8843), 1, FILE_NAME, 865);
		pThis->unk0x00.unk0x04 = &g_unk0x00901bf0;
		for (i = 0; i < 20; i++)
			;
		pThis->unk0x84 = FUN_00429900("footsmoke.par", &g_unk0x05d4e3f0, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		pThis->unk0x88 = FUN_00429900("footsmoke.par", &g_unk0x05d4e430, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		if (!g_unk0x00979ca0)
			pThis->unk0x8c = FUN_00429900("spray01", &g_unk0x00975e44[3].unk0x0c, 92.803f, 71.484f, -126.834f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
	}
	else {
		FUN_0042a0b0(g_unk0x05d4e350);
		FUN_0042a1b0(g_unk0x05d4e388);
		FUN_0042a1b0(g_unk0x05d4e36c);
		pThis = (struct sUnk006d8843*) c;
		FUN_004299c0(pThis->unk0x88, 2, 1, 1);
		FUN_004299c0(pThis->unk0x84, 2, 1, 1);
		if (!g_unk0x00979ca0)
			FUN_004299c0(pThis->unk0x8c, 2, 1, 1);
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x24 = 22.8f;
	pThis->unk0x28 = 11.5f;
	pThis->unk0x2c = 7.6f;
	pThis->unk0x14 = 1360.0f;
	pThis->unk0x18 = 400.0f;
	a->unk0x0c.x = 0.0f;
	a->unk0x0c.y = pThis->unk0x14;
	a->unk0x0c.z = 0.0f;
	g_unk0x05d4e310 = pThis->unk0x14;
	FUN_004225e5(&g_unk0x05d4e3f0, &a->unk0x0c, FUN_00423858(a->unk0x08, 7));
	FUN_004225e5(&g_unk0x05d4e430, &a->unk0x0c, FUN_00423858(a->unk0x08, 5));
	g_unk0x00975e44[36].unk0x0c.x = 0.0f;
	g_unk0x00975e44[36].unk0x0c.y = 0.0f;
	g_unk0x00975e44[36].unk0x0c.z = 0.0f;
	FUN_004232a3(g_unk0x00975e44[8].unk0x08, 3, 0.0f);
	pThis->unk0x1c = 0.17f;
	pThis->unk0x20 = 0.36f;
	pThis->unk0x40 = 0.0f;
	pThis->unk0x34 = 0;
	pThis->unk0x30 = 0;
	pThis->unk0x48 = 0.3f;
	pThis->unk0x44 = 0.0f;
	pThis->unk0x4c = 0.5f;
	pThis->unk0x50 = SCALED(pThis->unk0x4c, pThis->unk0x1c);
	pThis->unk0x60.z = 0.0f;
	pThis->unk0x60.y = 0.0f;
	pThis->unk0x60.x = 0.0f;
	pThis->unk0x5c = 0.85f;
	pThis->unk0x70 = 0.15f;
	pThis->unk0x6c = 0.0f;
	pThis->unk0x38 = 0;
	pThis->unk0x3c = 0;
	g_unk0x05d4e320 = g_unk0x05d4e31c = g_unk0x05d4e318 = 0;
	g_unk0x05d4e314 = 0;
	g_unk0x05d4e308 = FUN_004209ae(360.0f) / 57.3f;
	g_unk0x05d4e32c = 0.0f;
	g_unk0x05d4e328 = 0.0f;
	g_unk0x05d4e324 = 0;
	g_unk0x05d4e30c = pThis->unk0x14;
	g_unk0x05d4e330 = 0;
	g_unk0x00975e44[36].unk0x60 &= ~2;
	g_unk0x00975e44[5].unk0x60 &= ~2;
	g_unk0x00975e44[7].unk0x60 &= ~2;
	g_unk0x00975e44[6].unk0x60 &= ~2;
	if (!PlatformIsHarder())
		g_unk0x00975e44[12].unk0x60 &= ~2;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006daf16
int FUN_006daf16(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006d8843* pThis = (struct sUnk006d8843*) b;

	FUN_0042a0b0(g_unk0x05d4e350);
	FUN_0042a1b0(g_unk0x05d4e388);
	FUN_0042a1b0(g_unk0x05d4e36c);
	FUN_0041c050(b);
	return 1;
}
