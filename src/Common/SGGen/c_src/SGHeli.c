#include <math.h>
#include <string.h>

#include "GSMS_MI.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGHeli.h"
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
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0087ea40.h"
#include "unk00881810.h"
#include "unk008819f0.h"
#include "Common/CSM/c_hdrs/Manager.h"
#include "Common/CSM/c_hdrs/unk00440fe0.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z02LGI/c_hdrs/unk00452a50.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\SGHeli.c"

struct sUnk0041af55 g_unk0x00974c50 = {FUN_00876f45, FUN_00877f41, FUN_008782e3, FUN_00877ff2, FUN_008780aa, FUN_0087801d};
// The lowest height, the height where it stops to rise by itself, and the highest.
// GLOBAL: ISLAND2 0x00974c68
float g_unk0x00974c68 = 16.0f;
// GLOBAL: ISLAND2 0x00974c6c
float g_unk0x00974c6c = 40.0f;
// GLOBAL: ISLAND2 0x00974c70
float g_unk0x00974c70 = 160.0f;
// The highest and the lowest frequency of the sound, and how fast it changes.
// GLOBAL: ISLAND2 0x00974c74
float g_unk0x00974c74 = 22050.0f;
// GLOBAL: ISLAND2 0x00974c78
float g_unk0x00974c78 = 19756.0f;
// GLOBAL: ISLAND2 0x00974c7c
float g_unk0x00974c7c = 76.0f;

unsigned char g_unk0x05de1e14;
short g_unk0x05de1e18[10];
unsigned char g_unk0x05de1e2c[10];
short g_unk0x05de1e38[10];
int g_unk0x05de1e50[10];
int g_unk0x05de1e78;

// Lets a frequency swing.
// FUNCTION: ISLAND2 0x00876db0
float FUN_00876db0(float a, struct sUnk0041abfe* b)
{
	struct sUnk00876f45* pThis = (struct sUnk00876f45*) b;
	float res;
	float amount;

	amount = a * 0.05;
	res = (float) (sin(pThis->unk0x18.unk0x1c) * amount) + a;
	pThis->unk0x18.unk0x1c += 0.02;
	if (pThis->unk0x18.unk0x1c >= 360.0f)
		pThis->unk0x18.unk0x1c = 0.0f;
	return res;
}

// FUNCTION: ISLAND2 0x00876e1e
void FUN_00876e1e(struct sUnk0041abfe* a)
{
	struct sUnk00876f45* pThis = (struct sUnk00876f45*) a;
	float freq;

	if (g_unk0x00975e7c & 0xaf) {
		if (pThis->unk0x18.unk0x20 < g_unk0x00974c74) {
			pThis->unk0x18.unk0x20 += g_unk0x00974c7c;
			FUN_0042a200(g_unk0x05de1e4c, (int) pThis->unk0x18.unk0x20);
		}
		else {
			freq = FUN_00876db0(g_unk0x00974c74, a);
			FUN_0042a200(g_unk0x05de1e4c, (int) freq);
		}
	}
	else {
		if (pThis->unk0x18.unk0x20 > g_unk0x00974c78) {
			pThis->unk0x18.unk0x20 -= g_unk0x00974c7c;
			FUN_0042a200(g_unk0x05de1e4c, (int) pThis->unk0x18.unk0x20);
		}
		else {
			freq = FUN_00876db0(g_unk0x00974c78, a);
			FUN_0042a200(g_unk0x05de1e4c, (int) freq);
		}
	}
	FUN_0042a1a0(g_unk0x05de1e4c);
}

// FUNCTION: ISLAND2 0x00876f26
void FUN_00876f26(float a, float b, float c)
{
	g_unk0x00974c68 = a;
	g_unk0x00974c6c = b;
	g_unk0x00974c70 = c;
}

// Unused space: 4 bytes, here unused.
// FUNCTION: ISLAND2 0x00876f45
int FUN_00876f45(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct Matrix4* top;
	struct Matrix4* part2;
	struct sUnk0044406e* pAi;
	struct sUnk00876f45* info;
	struct Vector3 velocity1;
	float theLift;
	struct Vector3 posVec;
	struct Vector3 accel1;
	struct Vector3 right;
	float curTurn;
	float thrust;
	float lean;
	int unused;
	struct Vector3 forward;

	info = (struct sUnk00876f45*) b;
	curTurn = 0.0f;
	thrust = 0.0f;
	theLift = 0.0f;
	pAi = g_unk0x009ccb00->unk0x5c;
	if (!(pAi->unk0x0c & 2))
		return 0;
	if (!d) {
		if (FUN_00441102())
			return 0;
		if (c->unk0x18 < g_unk0x00974cf8 && a->unk0x60 & 2)
			FUN_0041153b(12, 4);
		if (g_unk0x05de1e80 == a || (!d && g_unk0x00975e80 & 16 && g_unk0x009749b8 != 98 && a->unk0x60 & 2 && (FUN_00411495(94) & 511) == 1 && c->unk0x18 < g_unk0x00974cf8 && c->unk0x18 > 0.0f)) {
			g_unk0x05de1e78 = 1;
			g_unk0x05de1e80 = a;
			g_unk0x00974cf8 = c->unk0x18;
			return 1;
		}
		return 0;
	}
	if (SAME_NAME(a->unk0x00, "RHEL"))
		top = FUN_00425a00(g_unk0x05de1e80->unk0x04, 2);
	else
		top = FUN_00425a00(g_unk0x05de1e80->unk0x04, 3);
	if (top) {
		info->unk0x18.unk0x14 += 0.8f;
		FUN_004221e4(top, 0.0f, info->unk0x18.unk0x14, 0.0f, top->x, top->y, top->z);
	}
	if (SAME_NAME(a->unk0x00, "RHEL")) {
		part2 = FUN_00425a00(g_unk0x05de1e80->unk0x04, 3);
		if (part2) {
			info->unk0x18.unk0x18 += 0.75f;
			FUN_004221e4(part2, info->unk0x18.unk0x18, 0.0f, 0.0f, part2->x, part2->y, part2->z);
		}
	}
	COPY_POSITION(posVec, a);
	COPY_ROW(forward, a->unk0x0c, 2);
	COPY_ROW(right, a->unk0x0c, 0);
	forward.y = 0.0f;
	velocity1 = info->unk0x18.unk0x04;
	if (info->unk0x18.unk0x00 == 1) {
		int i;
		struct Vector3 loc;
		float dist;
		struct Vector3 diff;
		float level;

		if (g_unk0x00975e80 & 16)
			info->unk0x18.unk0x00 = 2;
		else {
			if (g_unk0x00975e7c & 128 && !(g_unk0x00975e7c & 32))
				thrust = 1.0f;
			else if (g_unk0x00975e7c & 32 && !(g_unk0x00975e7c & 128))
				thrust = -1.0f;
			if (g_unk0x00975e7c & 4 && !(g_unk0x00975e7c & 8))
				g_unk0x00975e88.unk0x08 = -127;
			else if (g_unk0x00975e7c & 8 && !(g_unk0x00975e7c & 4))
				g_unk0x00975e88.unk0x08 = 127;
			if (g_unk0x00975e7c & 1 && !(g_unk0x00975e7c & 2))
				g_unk0x00975e88.unk0x04 = -127;
			else if (g_unk0x00975e7c & 2 && !(g_unk0x00975e7c & 1))
				g_unk0x00975e88.unk0x04 = 127;
			curTurn = g_unk0x00975e88.unk0x04 / 127.0f;
			theLift = g_unk0x00975e88.unk0x08 / 127.0f;
			FUN_00876e1e(b);
			if (FUN_00452a50(curTurn) < 0.2f)
				curTurn = 0.0f;
			if (FUN_00452a50(thrust) < 0.2f)
				thrust = 0.0f;
		}
		level = FUN_00881a12(&posVec, 160.0f);
		if (level < g_unk0x05de1ca0)
			level = g_unk0x05de1ca0;
		posVec.y -= level;
		if (posVec.y < g_unk0x00974c68) {
			posVec.y = g_unk0x00974c68;
			theLift = 1.0f;
		}
		else if (posVec.y < g_unk0x00974c6c)
			theLift = 1.0f;
		else if (posVec.y < g_unk0x00974c6c + 8.0f && theLift < 0.0f)
			theLift = 0.0f;
		posVec.y += level;
		if (posVec.y > g_unk0x00974c70)
			theLift = -1.0f;
		else if (posVec.y > g_unk0x00974c70 - 8.0f && theLift > 0.0f)
			theLift = 0.0f;
		for (i = 0; i < g_unk0x05de1e14; i++) {
			if (g_unk0x05de1e50[i])
				continue;
			FUN_004478a9(g_unk0x05de1e2c[i], g_unk0x05de1e18[i], &loc);
			diff.x = loc.x - posVec.x;
			diff.y = loc.y - posVec.y;
			diff.z = loc.z - posVec.z;
			if (FUN_00452a50(diff.x) > 80.0f || FUN_00452a50(diff.z) > 80.0f)
				continue;
			dist = diff.x * diff.x + diff.z * diff.z;
			if (dist < 6400.0f) {
				FUN_0041153b(12, 64);
				break;
			}
		}
	}
	else if (info->unk0x18.unk0x00 == 0) {
		float ground = FUN_00881a12(&posVec, 4.0f);

		if (ground < g_unk0x05de1ca0)
			ground = g_unk0x05de1ca0;
		if (ground + g_unk0x00974c6c < posVec.y)
			info->unk0x18.unk0x00 = 1;
		theLift = 0.5f;
		if (info->unk0x18.unk0x10 >= 0)
			g_unk0x05de1e50[info->unk0x18.unk0x10] = 0;
		FUN_00876e1e(b);
	}
	else if (info->unk0x18.unk0x00 == 2) {
		int found;
		int k;
		float curNearest;
		struct Vector3 loc;
		float dist;
		struct Vector3 diff;

		found = -1;
		curNearest = 6400.0f;
		for (k = 0; k < g_unk0x05de1e14; k++) {
			if (g_unk0x05de1e50[k])
				continue;
			FUN_004478a9(g_unk0x05de1e2c[k], g_unk0x05de1e18[k], &loc);
			diff.x = loc.x - posVec.x;
			diff.y = loc.y - posVec.y;
			diff.z = loc.z - posVec.z;
			if (FUN_00452a50(diff.x) > 80.0f || FUN_00452a50(diff.z) > 80.0f)
				continue;
			dist = diff.x * diff.x + diff.z * diff.z;
			if (dist < curNearest) {
				curNearest = dist;
				found = k;
			}
		}
		if (found >= 0) {
			FUN_004478a9(g_unk0x05de1e2c[found], g_unk0x05de1e18[found], &loc);
			diff.x = loc.x - posVec.x;
			diff.y = loc.y - posVec.y;
			diff.z = loc.z - posVec.z;
			dist = diff.x * diff.x + diff.z * diff.z;
			if (dist > 256.0f) {
				if (-diff.y < g_unk0x00974c6c) {
					theLift = 0.5f;
					diff.y = 0.0f;
					diff.x *= 0.125f;
					diff.y *= 0.125f;
					diff.z *= 0.125f;
				}
				else {
					diff.y = 0.0f;
					diff.x *= 0.125f;
					diff.y *= 0.125f;
					diff.z *= 0.125f;
					thrust = forward.x * diff.x + forward.y * diff.y + forward.z * diff.z;
					thrust *= 0.25f;
					if (thrust > 1.0f)
						thrust = 1.0f;
					else if (thrust < -1.0f)
						thrust = -1.0f;
				}
				FUN_00881810(&diff);
				curTurn = right.x * diff.x + right.y * diff.y + right.z * diff.z;
				if (curTurn > 1.0f)
					curTurn = 1.0f;
				else if (curTurn < -1.0f)
					curTurn = -1.0f;
				if (thrust < 0.0f)
					curTurn = -curTurn;
				if (FUN_00452a50(curTurn) > 0.2f)
					thrust = 0.0f;
			}
			else if (posVec.y > loc.y) {
				if (forward.z > 0.0f)
					curTurn = -forward.x;
				else if (forward.x > 0.0f)
					curTurn = -1.0f;
				else
					curTurn = 1.0f;
				theLift = -0.5f;
				posVec.x += diff.x * 0.125f;
				posVec.z += diff.z * 0.125f;
			}
			else {
				struct Matrix4 m;
				struct Matrix4 m1;
				struct Vector3 place;

				posVec.y = FUN_00881a12(&posVec, 8.0f);
				info->unk0x18.unk0x04.x = 0.0f;
				info->unk0x18.unk0x04.y = 0.0f;
				info->unk0x18.unk0x04.z = 0.0f;
				info->unk0x18.unk0x00 = 0;
				FUN_004478a9(g_unk0x05de1e2c[found], g_unk0x05de1e38[found], &place);
				COPY_VECTOR(g_unk0x009ccb00->unk0x0c, place);
				FUN_004114b7(94, 1);
				FUN_004114b7(info->unk0x00.unk0x00, 0);
				FUN_004232a3(g_unk0x009ccb00->unk0x08, 27, 0.0f);
				g_unk0x009749b8 = 27;
				g_unk0x05de1e80 = NULL;
				info->unk0x18.unk0x10 = found;
				g_unk0x05de1e50[found] = 1;
				FUN_0042a1b0(g_unk0x05de1e4c);
				FUN_004114b7(197, 4);
				FUN_00421f40(&m1, 0.0f, 0.0f, a->unk0x54);
				FUN_004221e4(&m, a->unk0x4c, a->unk0x50, 0.0f, posVec.x, posVec.y, posVec.z);
				FUN_004225e5(&a->unk0x0c, &m, &m1);
				return 1;
			}
		}
		else
			info->unk0x18.unk0x00 = 1;
	}
	a->unk0x50 += (float) (curTurn * (PI * 0.02));
	lean = thrust * (PI * 0.166);
	if (lean > (float) (a->unk0x4c + PI * 0.01))
		a->unk0x4c += PI * 0.01;
	else if (lean < (float) (a->unk0x4c - PI * 0.01))
		a->unk0x4c -= PI * 0.01;
	else
		a->unk0x4c = lean;
	lean = -curTurn * (PI * 0.084);
	if (lean > (float) (a->unk0x54 + PI * 0.01))
		a->unk0x54 += PI * 0.01;
	else if (lean < (float) (a->unk0x54 - PI * 0.01))
		a->unk0x54 -= PI * 0.01;
	else
		a->unk0x54 = lean;
	accel1.x = forward.x * (float) (a->unk0x4c * (0.4 * 6.0 / PI));
	accel1.y = forward.y * (float) (a->unk0x4c * (0.4 * 6.0 / PI));
	accel1.z = forward.z * (float) (a->unk0x4c * (0.4 * 6.0 / PI));
	accel1.y += theLift * 0.16f;
	{
		struct Vector3 drag;

		drag.x = velocity1.x * 0.1f;
		drag.y = velocity1.y * 0.1f;
		drag.z = velocity1.z * 0.1f;
		accel1.x -= drag.x;
		accel1.y -= drag.y;
		accel1.z -= drag.z;
	}
	velocity1.x += accel1.x;
	velocity1.y += accel1.y;
	velocity1.z += accel1.z;
	if (velocity1.x * velocity1.x + velocity1.z * velocity1.z > 0.16f) {
		posVec.x += velocity1.x;
		posVec.z += velocity1.z;
	}
	if (FUN_00452a50(velocity1.y) > 0.4f)
		posVec.y += velocity1.y;
	{
		struct Matrix4 mat;
		struct Matrix4 roll;

		FUN_00421f40(&roll, 0.0f, 0.0f, a->unk0x54);
		FUN_004221e4(&mat, a->unk0x4c, a->unk0x50, 0.0f, posVec.x, posVec.y, posVec.z);
		FUN_004225e5(&a->unk0x0c, &mat, &roll);
	}
	info->unk0x18.unk0x04 = velocity1;
	{
		int frame;

		frame = (int) ((FUN_00423353(g_unk0x009ccb00->unk0x08) - 1.0f) * 0.5f);
		frame = (int) (frame + frame * curTurn);
		FUN_0042324d(g_unk0x009ccb00->unk0x08, frame);
	}
	{
		struct Vector3 camera;
		struct Vector3 diff;

		diff.x = forward.x * -56.0f;
		diff.y = forward.y * -56.0f;
		diff.z = forward.z * -56.0f;
		diff.y = 24.0f;
		camera.x = posVec.x + diff.x;
		camera.y = posVec.y + diff.y;
		camera.z = posVec.z + diff.z;
		diff.x = camera.x - g_unk0x009ccb18.unk0x00.x;
		diff.y = camera.y - g_unk0x009ccb18.unk0x00.y;
		diff.z = camera.z - g_unk0x009ccb18.unk0x00.z;
		diff.x *= 0.35f;
		diff.y *= 0.35f;
		diff.z *= 0.35f;
		g_unk0x009ccb18.unk0x00.x += diff.x;
		g_unk0x009ccb18.unk0x00.y += diff.y;
		g_unk0x009ccb18.unk0x00.z += diff.z;
	}
	g_unk0x009ccb18.unk0x0c = posVec;
	FUN_0087ec2c(a);
	return 1;
}

// FUNCTION: ISLAND2 0x00877f41
int FUN_00877f41(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00876f45* pThis = (struct sUnk00876f45*) b;

	if ((g_unk0x00975e80 & 16 || g_unk0x05de1e78) && g_unk0x05de1e80 == a) {
		if (FUN_00441102())
			return 1;
		if (FUN_0042332b(g_unk0x009ccb00->unk0x08) != 76)
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 76, 0.0f);
		FUN_004114b7(pThis->unk0x00.unk0x00, 1);
		FUN_004114b7(94, 8);
		FUN_004114b7(197, 1);
		g_unk0x05de1eca = -3;
		g_unk0x00974de0 = -3;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00877ff2
int FUN_00877ff2(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00876f45* pThis = (struct sUnk00876f45*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0087801d
int FUN_0087801d(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00876f45* pThis = (struct sUnk00876f45*) a;
	char* ptr = (char*) *b;
	int total = 0;
	int len;

	if (!*b)
		return -1;
	len = sizeof(pThis->unk0x18);
	memcpy(ptr, &pThis->unk0x18, len);
	total += len;
	ptr += len;
	len = sizeof(g_unk0x05de1e50);
	memcpy(ptr, g_unk0x05de1e50, len);
	total += len;
	ptr += len;
	return total;
}

// FUNCTION: ISLAND2 0x008780aa
int FUN_008780aa(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00876f45* pThis = (struct sUnk00876f45*) a;
	char* ptr = (char*) b;
	int len;

	len = sizeof(pThis->unk0x18);
	memcpy(&pThis->unk0x18, ptr, len);
	ptr += len;
	len = sizeof(g_unk0x05de1e50);
	memcpy(g_unk0x05de1e50, ptr, len);
	return 1;
}

// FUNCTION: ISLAND2 0x00878108
struct sUnk0041abfe* FUN_00878108(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	int found;
	int k;
	float curNearest;
	struct Vector3 posVec;
	struct Vector3 loc1;
	float dist;
	struct Vector3 diff;
	struct sUnk00876f45* node;
	void* input = b;

	if (!c) {
		node = (struct sUnk00876f45*) FUN_0041c028(sizeof(struct sUnk00876f45), 1, FILE_NAME, 944);
		node->unk0x00.unk0x04 = &g_unk0x00974c50;
	}
	else
		node = (struct sUnk00876f45*) c;
	node->unk0x00.unk0x00 = d;
	node->unk0x00.unk0x0c = e;
	node->unk0x00.unk0x0e = f;
	node->unk0x18.unk0x14 = 0.0f;
	node->unk0x18.unk0x18 = 0.0f;
	node->unk0x18.unk0x00 = 0;
	node->unk0x18.unk0x04.x = 0.0f;
	node->unk0x18.unk0x04.y = 0.0f;
	node->unk0x18.unk0x04.z = 0.0f;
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
		dist = diff.x * diff.x + diff.z * diff.z;
		if (dist < curNearest) {
			curNearest = dist;
			found = k;
		}
	}
	if (found >= 0) {
		g_unk0x05de1e50[found] = 1;
		node->unk0x18.unk0x10 = found;
	}
	else
		node->unk0x18.unk0x10 = -1;
	node->unk0x18.unk0x20 = g_unk0x00974c78;
	node->unk0x18.unk0x1c = 0.0f;
	return &node->unk0x00;
}

// FUNCTION: ISLAND2 0x008782e3
int FUN_008782e3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00876f45* pThis = (struct sUnk00876f45*) b;

	g_unk0x05de1e50[0] = g_unk0x05de1e50[1] = g_unk0x05de1e50[2] = g_unk0x05de1e50[3] = 0;
	FUN_0042a1b0(g_unk0x05de1e4c);
	FUN_0041c050(b);
	return 1;
}
