#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/CSM/c_hdrs/Manager.h"
#include "Common/CSM/c_hdrs/unk00440fe0.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"
#include "Common/Z02LGI/c_hdrs/Ptera.h"
#include "Common/Z02LGI/c_hdrs/unk00452a50.h"
#include "GSMS_MI.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGBoat.h"
#include "SGHeli.h"
#include "SGVehic.h"
#include "seabed.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0087ea40.h"
#include "unk00881810.h"
#include "unk008819f0.h"
#include "vectormaths.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\Ptera.c"

// Evidence: the fld and fstp of plain copies in FUN_004507d0 show macros with their values in parentheses.
#define ANIMATE(actor, speed) FUN_0042336a((actor)->unk0x08, (speed))

float g_unk0x05d4a2fc;
int g_unk0x05d4a300;
int g_unk0x05d4a304;
float g_unk0x008a8d14 = 184.0f;
struct sUnk0041af55 g_unk0x008a8d18 = {FUN_004507d0, FUN_0045233b, FUN_00452815, FUN_00452520, FUN_0045258d, FUN_00452568};
struct Vector3 g_unk0x008a8d30 = {0.0f, -5.5f, -0.5f};
struct sUnk0041af55 g_unk0x008a8d40 = {FUN_00452845, FUN_0045285f, FUN_00452a1c, FUN_00452879, FUN_0045292f, FUN_004528b5};

// Unused space: 196 bytes, here temp3, unused2, tempVec2, spare2, rightVec, spare5, vec3, orient, mat5, spare6 and unused.
// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x004507d0
int FUN_004507d0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	float scale;
	struct Vector3 hitVec;
	struct Vector3 goal;
	struct Vector3 contact;
	struct Vector3 diff;
	struct Vector3 temp3;
	float speedUp;
	float friction;
	float braking;
	float dist;
	int unused2;
	float angleMax;
	struct Vector3 tempVec2;
	struct Vector3 targetPos;
	int spare2;
	struct sUnk00424c9c* pView;
	struct Matrix4 mat1;
	float rate;
	struct sUnk00401b8e* hitWall;
	struct Vector3 rightVec;
	struct Vector3 direction;
	struct Vector3 vec2;
	float maxRot;
	float maxVel;
	float nearestDist;
	int spare5;
	float yawRate;
	float forwardSpeed;
	struct Vector3 vec3;
	struct sUnk0044406e* pAi;
	struct sUnk004507d0* info;
	struct Matrix4 orient;
	struct Vector3 moveBack;
	float hoverSpeed;
	struct Matrix4 local;
	float pitchSpeed;
	struct Vector3 origPos;
	struct Matrix4 mat5;
	float pitchRate;
	int choice;
	struct Vector3 loc;
	char flapping;
	int flapLooped;
	int spare6;
	int frameNo;
	float angleLimit;
	int i;

	info = (struct sUnk004507d0*) b;
	pView = &g_unk0x009ccb18;
	friction = 0.004f;
	pitchSpeed = 0.003f;
	yawRate = 0.0016f;
	pitchRate = 0.0011f;
	angleLimit = 0.02f;
	maxRot = 0.05f;
	scale = 8.0f;
	speedUp = 0.18f;
	braking = 0.06f;
	maxVel = 2.0f;
	hoverSpeed = 0.5f;
	angleMax = 0.35f;
	rate = 0.1f;
	forwardSpeed = 0.8f;
	choice = -1;
	nearestDist = 6400.0f;
	if (!(a->unk0x60 & 2))
		return 0;
	if (g_unk0x009ccafc != info->unk0x00.unk0x08) {
		if (a == g_unk0x05de1e80)
			FUN_004232a3(a->unk0x08, 1, 0.0f);
		else
			info->unk0x23 = 3;
	}
	pAi = g_unk0x009ccb00->unk0x5c;
	if (!(pAi->unk0x0c & 2))
		return 1;
	COPY_POSITION(loc, a);
	COPY_POSITION(origPos, a);
	switch (info->unk0x23) {
	case -1:
		info->unk0x40 = FUN_00881a12(&loc, 8.0f);
		loc.y += PER_FRAME(0.25f);
		if (a->unk0x08)
			ANIMATE(a, info->unk0x38);
		if (loc.y - info->unk0x40 > 18.0f)
			info->unk0x23 = 0;
		break;
	case 0:
		if (!info->unk0x22) {
			for (i = 0; i < g_unk0x05de1e14; i++) {
				if (g_unk0x05de1e50[i])
					continue;
				FUN_004478a9(g_unk0x05de1e2c[i], g_unk0x05de1e18[i], &targetPos);
				diff.x = targetPos.x - loc.x;
				diff.y = targetPos.y - loc.y;
				diff.z = targetPos.z - loc.z;
				if (FUN_00452a50(diff.x) > 32.0f || FUN_00452a50(diff.z) > 32.0f)
					continue;
				dist = diff.x * diff.x + (diff.z * diff.z);
				if (dist < nearestDist) {
					nearestDist = dist;
					choice = i;
				}
			}
			if (choice >= 0) {
				FUN_0041153b(12, 64);
				if (g_unk0x00975e80 & 0x10 && info->unk0x14 >= 0) {
					FUN_004478a9(g_unk0x05de1e2c[choice], g_unk0x05de1e18[choice], &targetPos);
					diff.x = targetPos.x - loc.x;
					diff.y = targetPos.y - loc.y;
					diff.z = targetPos.z - loc.z;
					dist = diff.x * diff.x + (diff.z * diff.z);
					info->unk0x23 = 1;
				}
			}
			if (g_unk0x00975e7c & 0x80) {
				info->unk0x38 += PER_FRAME(speedUp);
				if (info->unk0x38 > maxVel)
					info->unk0x38 = maxVel;
			}
			else if (g_unk0x00975e7c & 0x20) {
				info->unk0x38 -= PER_FRAME(braking);
				if (info->unk0x38 < hoverSpeed)
					info->unk0x38 = hoverSpeed;
			}
			COPY_ROW(direction, a->unk0x0c, 2);
			SCALE_VECTOR(direction, info->unk0x38);
			loc.x += direction.x;
			loc.y += direction.y;
			loc.z += direction.z;
			COPY_VECTOR(a->unk0x0c, loc);
			if (g_unk0x00975e7c & 1) {
				info->unk0x20 = 1;
				if (info->unk0x1c > 0.0f)
					info->unk0x1c -= PER_FRAME(yawRate);
				if (-maxRot < info->unk0x1c)
					info->unk0x1c -= PER_FRAME(yawRate);
			}
			else if (info->unk0x20 == 1 && info->unk0x1c < 0.0f)
				info->unk0x1c += PER_FRAME(yawRate);
			if (g_unk0x00975e7c & 2) {
				info->unk0x20 = 2;
				if (info->unk0x1c < 0.0f)
					info->unk0x1c += PER_FRAME(yawRate);
				if (info->unk0x1c < maxRot)
					info->unk0x1c += PER_FRAME(yawRate);
			}
			else if (info->unk0x20 == 2 && info->unk0x1c > 0.0f)
				info->unk0x1c -= PER_FRAME(yawRate);
			if (info->unk0x20 == 1 && info->unk0x1c > 0.0)
				info->unk0x1c -= PER_FRAME(yawRate);
			if (info->unk0x20 == 2 && info->unk0x1c < 0.0)
				info->unk0x1c += PER_FRAME(yawRate);
			if (g_unk0x00975e7c & 8) {
				info->unk0x21 = 1;
				if (info->unk0x24 > 0.0f)
					info->unk0x24 -= PER_FRAME(pitchRate);
				if (-angleLimit < info->unk0x24)
					info->unk0x24 -= PER_FRAME(pitchRate);
			}
			else if (info->unk0x21 == 1 && info->unk0x24 < 0.0f)
				info->unk0x24 += PER_FRAME(pitchRate);
			if (g_unk0x00975e7c & 4) {
				info->unk0x21 = 2;
				if (info->unk0x24 < 0.0f)
					info->unk0x24 += PER_FRAME(pitchRate);
				if (info->unk0x24 < angleLimit)
					info->unk0x24 += PER_FRAME(pitchRate);
			}
			else if (info->unk0x21 == 2 && info->unk0x24 > 0.0f)
				info->unk0x24 -= PER_FRAME(pitchRate);
			if (info->unk0x21 == 1 && info->unk0x24 > 0.0)
				info->unk0x24 -= PER_FRAME(pitchRate);
			if (info->unk0x21 == 2 && info->unk0x24 < 0.0)
				info->unk0x24 += PER_FRAME(pitchRate);
			a->unk0x50 += (info->unk0x1c);
			if (a->unk0x50 < -PI)
				a->unk0x50 += 2 * PI;
			else if (a->unk0x50 > PI)
				a->unk0x50 -= 2 * PI;
			a->unk0x54 = -info->unk0x1c * scale;
			if (a->unk0x08) {
				flapping = ANIMATE(a, info->unk0x38);
				if (flapping) {
					if ((int) FUN_004209ae(16.0f) < 1)
						FUN_004232a3(a->unk0x08, 4, 0.0f);
					else
						FUN_004232a3(a->unk0x08, 1, 0.0f);
				}
			}
			struct Vector3 up;

			up.x = 0.0f;
			up.y = 1.0f;
			up.z = 0.0f;
			COPY_POSITION(loc, a);
			moveBack.x = origPos.x - loc.x;
			moveBack.y = origPos.y - loc.y;
			moveBack.z = origPos.z - loc.z;
			hitWall = FUN_00428210(a, &loc, &moveBack, &hitVec, &contact, 3, 2.0f, 2.0f);
			if (hitWall) {
				FUN_0088193e(&info->unk0x2c, &moveBack, &hitVec);
				FUN_00881810(&info->unk0x2c);
			}
			if (loc.y <= g_unk0x05de1ca0) {
				FUN_0088193e(&info->unk0x2c, &moveBack, &up);
				FUN_00881810(&info->unk0x2c);
			}
			if (hitWall || loc.y <= g_unk0x05de1ca0) {
				info->unk0x22 = 1;
				info->unk0x28 = 10.0f;
				info->unk0x38 = hoverSpeed;
				if (info->unk0x2c.y > 0.0f)
					info->unk0x2c.y = -info->unk0x2c.y;
				if (info->unk0x2c.y > -0.5f)
					info->unk0x2c.y = -0.5f;
			}
			loc.y -= 40.0f;
			moveBack.x = origPos.x - loc.x;
			moveBack.y = origPos.y - loc.y;
			moveBack.z = origPos.z - loc.z;
			loc.y += 40.0f;
			hitWall = FUN_00428210(a, &loc, &moveBack, &hitVec, &contact, 3, 2.0f, 2.0f);
			if (hitWall && contact.y > loc.y) {
				FUN_0088193e(&info->unk0x2c, &moveBack, &hitVec);
				FUN_00881810(&info->unk0x2c);
				info->unk0x22 = 1;
				info->unk0x28 = 10.0f;
				info->unk0x38 = hoverSpeed;
				if (info->unk0x2c.y > 0.0f)
					info->unk0x2c.y = -info->unk0x2c.y;
			}
		}
		else {
			COPY_POSITION(loc, a);
			vec2.x = info->unk0x28 * 1.0f * info->unk0x2c.x;
			vec2.y = info->unk0x28 * 1.0f * info->unk0x2c.y;
			vec2.z = info->unk0x28 * 1.0f * info->unk0x2c.z;
			loc.x -= vec2.x;
			loc.y -= vec2.y;
			loc.z -= vec2.z;
			COPY_VECTOR(a->unk0x0c, loc);
			info->unk0x28 -= PER_FRAME(1.0f);
			if (info->unk0x28 < 0.0)
				info->unk0x22 = 0;
			if (-angleLimit * 1.0f < info->unk0x24)
				info->unk0x24 -= PER_FRAME(pitchRate);
		}
		a->unk0x4c += (info->unk0x24);
		if (a->unk0x4c > angleMax)
			a->unk0x4c = angleMax;
		if (-angleMax > a->unk0x4c)
			a->unk0x4c = -angleMax;
		if (a->unk0x4c < -PI)
			a->unk0x4c += 2 * PI;
		else if (a->unk0x4c > PI)
			a->unk0x4c -= 2 * PI;
		break;
	case 1:
		for (i = 0; i < g_unk0x05de1e14; i++) {
			if (g_unk0x05de1e50[i])
				continue;
			FUN_004478a9(g_unk0x05de1e2c[i], g_unk0x05de1e18[i], &targetPos);
			diff.x = targetPos.x - loc.x;
			diff.y = targetPos.y - loc.y;
			diff.z = targetPos.z - loc.z;
			if (FUN_00452a50(diff.x) > 80.0f || FUN_00452a50(diff.z) > 80.0f)
				continue;
			dist = diff.x * diff.x + (diff.z * diff.z);
			if (dist < nearestDist) {
				nearestDist = dist;
				choice = i;
			}
		}
		FUN_004478a9(g_unk0x05de1e2c[choice], g_unk0x05de1e18[choice], &targetPos);
		diff.x = targetPos.x - loc.x;
		diff.y = targetPos.y - loc.y;
		diff.z = targetPos.z - loc.z;
		SCALE_VECTOR(diff, 0.125f);
		loc.x += PER_FRAME(diff.x);
		loc.z += PER_FRAME(diff.z);
		a->unk0x54 = 0.0f;
		a->unk0x4c = 0.0f;
		if (a->unk0x08)
			info->unk0x40 = FUN_00881a12(&loc, 8.0f) + 1.0f;
		else
			info->unk0x40 = FUN_00881a12(&loc, 8.0f) + 4.0f;
		if (loc.y > info->unk0x40)
			loc.y -= (rate + 0.6f) * g_unk0x008a0850;
		else
			loc.y = info->unk0x40;
		COPY_VECTOR(a->unk0x0c, loc);
		if (a->unk0x08)
			flapping = ANIMATE(a, 1.0f);
		if (loc.y <= info->unk0x40) {
			info->unk0x23 = 3;
			FUN_004478a9(g_unk0x05de1e2c[choice], g_unk0x05de1e38[choice], &goal);
			COPY_VECTOR(g_unk0x009ccb00->unk0x0c, goal);
			g_unk0x05de1e80 = NULL;
			FUN_004114b7(94, 1);
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 27, 0.0f);
			g_unk0x009749b8 = 27;
			info->unk0x78 = choice;
			g_unk0x05de1e50[choice] = 1;
			FUN_004114b7(197, 4);
			FUN_004114b7(169, 0);
			if (a->unk0x08)
				FUN_004232a3(a->unk0x08, 3, 0.0f);
		}
		break;
	case 2:
		a->unk0x4c -= (float) (g_unk0x008a0850 * 0.05);
		if (a->unk0x4c <= -0.5f) {
			a->unk0x4c = -0.5f;
			COPY_POSITION(loc, a);
			COPY_ROW(direction, a->unk0x0c, 2);
			SCALE_VECTOR(direction, forwardSpeed);
			loc.x += direction.x;
			loc.y += direction.y;
			loc.z += direction.z;
			COPY_VECTOR(a->unk0x0c, loc);
		}
		if (a->unk0x08)
			ANIMATE(a, 1.0f);
		if (!(a->unk0x60 & 1)) {
			a->unk0x50 = 0.0f;
			a->unk0x4c = 0.0f;
			FUN_00421f40(&mat1, 0.0f, 0.0f, a->unk0x54);
			FUN_004221e4(&local, a->unk0x4c, a->unk0x50, 0.0f, loc.x, loc.y, loc.z);
			FUN_004225e5(&a->unk0x0c, &local, &mat1);
			FUN_004478a9(1, info->unk0x14, &a->unk0x0c.position);
			info->unk0x23 = 3;
			if (a->unk0x08)
				FUN_004232a3(a->unk0x08, 3, 0.0f);
		}
		break;
	case 3:
		if (a->unk0x08)
			ANIMATE(a, 1.0f);
		if (g_unk0x00975e80 & 0x10) {
			if (FUN_00411495(94) & 1) {
				if (c->unk0x18 < g_unk0x00974cf8 && c->unk0x18 > 0.0f) {
					g_unk0x05de1e80 = a;
					g_unk0x00974cf8 = c->unk0x18;
				}
			}
			else
				return 0;
			return 1;
		}
		if (c->unk0x18 < g_unk0x00974cf8)
			FUN_0041153b(12, 2);
		return 0;
	}
	if (info->unk0x23 < 3) {
		if (a == &g_unk0x00975e44[172])
			FUN_004114b7(197, 6);
		else
			FUN_004114b7(197, 5);
		FUN_004114b7(169, 1);
		FUN_00421f40(&mat1, 0.0f, 0.0f, a->unk0x54);
		FUN_004221e4(&local, a->unk0x4c, a->unk0x50, 0.0f, loc.x, loc.y, loc.z);
		FUN_004225e5(&a->unk0x0c, &local, &mat1);
	}
	if (info->unk0x23 < 2) {
		struct sUnk00424c9c* cam;
		int unused;
		struct Matrix4* mat;
		struct Matrix4 matrix;
		struct Vector3 behind;
		struct Vector3 pos;

		cam = &g_unk0x009ccb18;
		behind.x = 0.0f;
		behind.y = 16.0f;
		behind.z = -24.0f;
		FUN_004221e4(&matrix, a->unk0x4c, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
		mat = &matrix;
		cam->unk0x0c.x = mat->x;
		cam->unk0x0c.y = mat->y;
		cam->unk0x0c.z = mat->z;
		FUN_00422772(&pos, mat, &behind);
		cam->unk0x00.x += (pos.x - cam->unk0x00.x) * 0.35f;
		cam->unk0x00.y += (pos.y - cam->unk0x00.y) * 0.35f;
		cam->unk0x00.z += (pos.z - cam->unk0x00.z) * 0.35f;
	}
	g_unk0x05d4a2fc = info->unk0x38;
	FUN_0087ec2c(a);
	COPY_POSITION(loc, a);
	if (loc.y > g_unk0x008a8d14)
		loc.y = g_unk0x008a8d14;
	COPY_VECTOR(a->unk0x0c, loc);
	if (info->unk0x23 != 3) {
		if (a->unk0x08) {
			int anim;
			int frame;
			int wanted;

			anim = FUN_0042332b(a->unk0x08);
			if (FUN_0042332b(g_unk0x009ccb00->unk0x08) != 237)
				FUN_004232a3(g_unk0x009ccb00->unk0x08, 237, 0.0f);
			if (anim == 2)
				wanted = 308;
			else
				wanted = 237;
			frame = (int) FUN_0042333f(a->unk0x08);
			FUN_004232a3(g_unk0x009ccb00->unk0x08, wanted, (float) frame);
		}
		else {
			struct Matrix4* pBone;

			if (FUN_0042332b(g_unk0x009ccb00->unk0x08) != 276)
				FUN_004232a3(g_unk0x009ccb00->unk0x08, 276, 0.0f);
			else
				ANIMATE(g_unk0x009ccb00, 1.0f);
			pBone = FUN_00425a00(a->unk0x04, 2);
			FUN_004221e4(pBone, 0.0f, 0.0f, info->unk0x7c, pBone->x, pBone->y, pBone->z);
			info->unk0x7c += PER_FRAME(0.25f);
			if (info->unk0x7c < -PI)
				info->unk0x7c += 2 * PI;
			else if (info->unk0x7c > PI)
				info->unk0x7c -= 2 * PI;
		}
	}
	if (a->unk0x08) {
		frameNo = (int) FUN_0042333f(a->unk0x08);
		flapLooped = FUN_0042352a(a->unk0x08, 1.0f);
		switch (info->unk0x84) {
		case 0:
			if (frameNo >= 1) {
				FUN_0042a1a0(g_unk0x05d4a300);
				info->unk0x84 = 1;
			}
			break;
		case 1:
			if (frameNo >= 15) {
				FUN_0042a1a0(g_unk0x05d4a304);
				info->unk0x84 = 2;
			}
			break;
		case 2:
			if (frameNo >= 30) {
				FUN_0042a1a0(g_unk0x05d4a300);
				info->unk0x84 = 3;
			}
		case 3:
			if (frameNo >= 45) {
				FUN_0042a1a0(g_unk0x05d4a304);
				info->unk0x84 = 4;
			}
		case 4:
			if (flapLooped)
				info->unk0x84 = 0;
			break;
		}
	}
	return 1;
}

// Unused space: 64 bytes, here matrix.
// FUNCTION: ISLAND2 0x0045233b
int FUN_0045233b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct Vector3 loc;
	struct sUnk004507d0* info;
	struct Matrix4 matrix;

	info = (struct sUnk004507d0*) b;
	if (FUN_00441102())
		return 1;
	if (info->unk0x23 == 3 && g_unk0x00975e80 & 0x10 && g_unk0x05de1e80 == a) {
		if (a->unk0x08) {
			FUN_004232a3(a->unk0x08, 1, 0.0f);
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 237, 0.0f);
		}
		else
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 276, 0.0f);
		g_unk0x05de1eca = -5;
		info->unk0x23 = -1;
		FUN_004114b7(94, 64);
		if (info->unk0x78 >= 0) {
			g_unk0x05de1e50[info->unk0x78] = 0;
			info->unk0x38 = 1.0f;
			info->unk0x21 = 1;
			info->unk0x24 = -0.02f;
		}
	}
	if (info->unk0x23 != 3 && a) {
		if (a->unk0x08) {
			FUN_00422c0b(&g_unk0x009ccb00->unk0x0c, &a->unk0x0c);
			COPY_POSITION(loc, a);
			COPY_VECTOR(g_unk0x009ccb00->unk0x0c, loc);
		}
		else {
			FUN_00422c0b(&g_unk0x009ccb00->unk0x0c, &a->unk0x0c);
			FUN_00422772(&loc, &a->unk0x0c, &g_unk0x008a8d30);
			COPY_VECTOR(g_unk0x009ccb00->unk0x0c, loc);
		}
	}
	return 1;
}

// Unused space: 64 bytes, here matrix.
// FUNCTION: ISLAND2 0x00452520
int FUN_00452520(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct Matrix4 matrix;
	struct sUnk004507d0* pThis;
	pThis = (struct sUnk004507d0*) b;
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00452568
int FUN_00452568(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004507d0* pThis = (struct sUnk004507d0*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk004507d0, unk0x18);
}

// FUNCTION: ISLAND2 0x0045258d
int FUN_0045258d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004507d0* pThis = (struct sUnk004507d0*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk004507d0, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x004525c6
struct sUnk0041abfe* FUN_004525c6(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004507d0* node;
	struct sUnk004525c6* input;
	struct Vector3 diff;
	float dist;
	struct Vector3 posVec;
	struct Vector3 loc1;
	int k;
	float curNearest;
	int found;

	input = (struct sUnk004525c6*) b;
	if (!c) {
		node = (struct sUnk004507d0*) FUN_0041c028(sizeof(struct sUnk004507d0), 1, FILE_NAME, 932);
		node->unk0x00.unk0x04 = &g_unk0x008a8d18;
	}
	else
		node = (struct sUnk004507d0*) c;
	node->unk0x00.unk0x00 = d;
	node->unk0x00.unk0x0c = e;
	node->unk0x00.unk0x0e = f;
	node->unk0x23 = -1;
	node->unk0x38 = 1.0f;
	node->unk0x22 = 0;
	node->unk0x20 = 0;
	node->unk0x1c = 0.0f;
	node->unk0x21 = 0;
	node->unk0x24 = 0.0f;
	node->unk0x18 = 0;
	if (a->unk0x08)
		FUN_004232a3(a->unk0x08, 3, 0.0f);
	node->unk0x14 = input->unk0x00;
	found = -1;
	curNearest = 6400.0f;
	COPY_POSITION(posVec, a);
	for (k = 0; k < g_unk0x05de1e14; k++) {
		if (g_unk0x05de1e50[k])
			continue;
		FUN_004478a9(g_unk0x05de1e2c[k], g_unk0x05de1e18[k], &loc1);
		diff.x = loc1.x - posVec.x;
		diff.y = loc1.y - posVec.y;
		diff.z = loc1.z - posVec.z;
		if (FUN_00452a50(diff.x) > 80.0f || FUN_00452a50(diff.z) > 80.0f)
			continue;
		dist = diff.x * diff.x + (diff.z * diff.z);
		if (dist < curNearest) {
			curNearest = dist;
			found = k;
		}
	}
	if (found >= 0) {
		g_unk0x05de1e50[found] = 1;
		node->unk0x78 = found;
	}
	else
		node->unk0x78 = -1;
	node->unk0x7c = 0.0f;
	g_unk0x05d4a300 = FUN_0042a180(771);
	g_unk0x05d4a304 = FUN_0042a180(770);
	node->unk0x84 = 0;
	return &node->unk0x00;
}

// FUNCTION: ISLAND2 0x00452815
int FUN_00452815(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004507d0* pThis = (struct sUnk004507d0*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x00452845
int FUN_00452845(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00452845* pThis = (struct sUnk00452845*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0045285f
int FUN_0045285f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00452845* pThis = (struct sUnk00452845*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00452879
int FUN_00452879(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00452845* pThis = (struct sUnk00452845*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004528b5
int FUN_004528b5(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00452845* pThis = (struct sUnk00452845*) a;
	int len;
	int total;
	char* ptr;

	total = 0;
	if (!*b)
		return -1;
	ptr = (char*) *b;
	len = SAVED_SIZE(struct sUnk00452845, unk0x18);
	memcpy(ptr, &pThis->unk0x18, len);
	total += len;
	ptr += len;
	return total;
}

// Unused space: 8 bytes, here n and num.
// FUNCTION: ISLAND2 0x0045292f
int FUN_0045292f(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00452845* pThis = (struct sUnk00452845*) a;
	int n;
	int num;
	int len;
	int total;
	char* ptr;

	total = 0;
	ptr = (char*) b;
	len = SAVED_SIZE(struct sUnk00452845, unk0x18);
	memcpy(&pThis->unk0x18, ptr, len);
	total += len;
	ptr += len;
	return 1;
}

// FUNCTION: ISLAND2 0x004529a2
struct sUnk0041abfe* FUN_004529a2(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00452845* pThis;

	if (!c) {
		pThis = (struct sUnk00452845*) FUN_0041c028(sizeof(struct sUnk00452845), 1, FILE_NAME, 1287);
		pThis->unk0x00.unk0x04 = &g_unk0x008a8d40;
	}
	else
		pThis = (struct sUnk00452845*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00452a1c
int FUN_00452a1c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00452845* pThis = (struct sUnk00452845*) b;

	FUN_0041c050(b);
	return 1;
}
