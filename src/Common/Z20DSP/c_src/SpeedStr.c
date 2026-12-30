#include <math.h>
#include <stdio.h>
#include <string.h>

#include "Common/Z20DSP/c_hdrs/SpeedStr.h"
#include "Common/Z20DSP/c_hdrs/Bertha.h"
#include "Common/Z20DSP/c_hdrs/GameLoop.h"
#include "Common/Z20DSP/c_hdrs/Init.h"
#include "Common/Z20DSP/c_hdrs/Replay.h"
#include "Common/Z20DSP/c_hdrs/unk0066e6a0.h"
#include "Common/Z20DSP/c_hdrs/unk006a3420.h"
#include "Common/Z20DSP/c_hdrs/unk006a3430.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"
#include "Collision.h"
#include "F_CurveMgr.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00881810.h"
#include "unk00881b60.h"
#include "unk008825b0.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z20DSP\\c_src\\SpeedStr.c"

// Scales the three rows of a matrix. The values are loaded before the scale, which shows their parentheses.
#define SCALE_MATRIX(matrix, scale) \
	(matrix).m[0][0] = ((matrix).m[0][0]) * (scale); \
	(matrix).m[1][0] = ((matrix).m[1][0]) * (scale); \
	(matrix).m[2][0] = ((matrix).m[2][0]) * (scale); \
	(matrix).m[0][1] = ((matrix).m[0][1]) * (scale); \
	(matrix).m[1][1] = ((matrix).m[1][1]) * (scale); \
	(matrix).m[2][1] = ((matrix).m[2][1]) * (scale); \
	(matrix).m[0][2] = ((matrix).m[0][2]) * (scale); \
	(matrix).m[1][2] = ((matrix).m[1][2]) * (scale); \
	(matrix).m[2][2] = ((matrix).m[2][2]) * (scale)

struct sUnk0041af55 g_unk0x008f9e10 = {FUN_006725c7, FUN_00676331, 0, FUN_0067634b, FUN_006763f9, FUN_006763d4};
int g_unk0x008f9e08 = -1;
struct Matrix4 g_unk0x05d4de60;
struct Matrix4 g_unk0x05d4dea0;
struct Matrix4 g_unk0x05d4dee0;
struct Matrix4 g_unk0x05d4df20;
struct Matrix4 g_unk0x05d4df60;
struct Matrix4 g_unk0x05d4dfa0;
struct Matrix4 g_unk0x05d4dfe0;
struct Matrix4 g_unk0x05d4e020;
float g_unk0x008f9e28[3] = {2700.0f, 3600.0f, 4500.0f};
float g_unk0x05d4e060;
int g_unk0x05d4e064;
char g_unk0x05d4e068[4];

// Evidence: the first value is loaded before the divisor, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x00671e10
int FUN_00671e10(struct sUnk006725c7* a, float b, float c)
{
	int result = 0;
	float ratio;

	switch (a->unk0x5c) {
		case 0:
			a->unk0x60 += PER_FRAME(1.0f);
			if (a->unk0x60 >= a->unk0x64)
				a->unk0x5c = 1;
			ratio = (a->unk0x60) / a->unk0x64;
			ratio *= PI / 4;
			a->unk0x284 = ratio * 16.0f;
			break;
		case 1:
			a->unk0x284 -= PER_FRAME(a->unk0x284 * 0.125f);
			if (a->unk0x284 < DEGREES(160)) {
				a->unk0x284 = 0.0f;
				a->unk0x5c = 2;
				a->unk0x9c = 1;
				a->unk0xa0 = 0.0f;
				a->unk0xa4 = 10.0f;
				a->unk0xac = c;
				a->unk0xa8 = b;
				a->unk0xb0 = a->unk0xac - a->unk0xa8;
				while (a->unk0xb0 > PI)
					a->unk0xb0 -= PI * 2;
				while (a->unk0xb0 < PI)
					a->unk0xb0 += PI * 2;
			}
			break;
		case 2:
			if (a->unk0x9c == 0)
				a->unk0x5c = 3;
			break;
		case 3:
			if (a->unk0x3a4 != 0.0f) {
				result = 1;
				FUN_004114b7(0x101, 0);
				a->unk0x58 = 0;
				a->unk0x18 = 3;
			}
			break;
	}
	return result;
}

// Bounces the car off what it hit.
// Unproven: the order of the factors, which differs between x and z in the last two sums
// Evidence: the factor 1.0 is in the code, here and in FUN_006757de, and so is the 0.0 that FUN_006725c7 adds.
// FUNCTION: ISLAND2 0x0067203d
int FUN_0067203d(struct sUnk00401b8e* a, struct sUnk00401b8e* b, struct sUnk006725c7* c, struct Vector3* d)
{
	// Unused space: one more word.
	float ratio;
	float dot;
	struct Vector3 side;
	int result = 0;

	d->y = 0.0f;
	FUN_00881810(d);
	dot = -((d->x * c->unk0x278.x + d->z * c->unk0x278.z) * 1.0f);
	c->unk0x278.x += d->x * 2.0f * dot;
	c->unk0x278.z += d->z * 2.0f * dot;
	side.x = (float) cos(a->unk0x50);
	side.y = 0.0f;
	side.z = (float) sin(a->unk0x50);
	dot = side.x * c->unk0x278.x + side.y * c->unk0x278.y + side.z * c->unk0x278.z;
	dot = c->unk0x278.x * c->unk0x278.x + c->unk0x278.z * c->unk0x278.z;
	c->unk0x278.x *= 0.5f;
	c->unk0x278.z *= 0.5f;
	c->unk0x278.x += 0.05f * d->x;
	c->unk0x278.z += d->z * 0.05f;
	c->unk0x284 = 0.0f;
	result = 1;
	return result;
}

// Turns the car along the track.
// Evidence: the divisor is loaded before the value, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x006721f3
void FUN_006721f3(struct sUnk00401b8e* a, struct sUnk006725c7* b)
{
	struct Matrix4 mat;
	// Unused space: 80 bytes here, and for one more word below.
	struct Matrix4 trackMat;
	struct Vector3 front;
	float dist;
	struct Vector3 dir;
	float rotY;
	float height;
	struct Vector3 point;
	struct Vector3* target;

	FUN_00882160(g_unk0x05d4de4c, 0.958f, &dir, &mat, 2);
	point.y = mat.y;
	point.x = mat.x;
	point.z = mat.z;
	rotY = (float) atan2(dir.x, dir.z);
	rotY += PI * 0.75f;
	target = &point;
	b->unk0xac = rotY;
	b->unk0xa8 = a->unk0x50;
	if (b->unk0xac > PI)
		b->unk0xac -= PI * 2;
	b->unk0xb0 = b->unk0xac - b->unk0xa8;
	while (b->unk0xb0 > PI)
		b->unk0xb0 -= PI * 2;
	while (b->unk0xb0 < -PI)
		b->unk0xb0 += PI * 2;
	b->unk0xa0 = 0.0f;
	b->unk0xa4 = 60.0f;
	b->unk0x9c = 1;
	b->unk0xc4.x = target->x;
	b->unk0xc4.z = target->z;
	b->unk0xb8 = 0.0f;
	b->unk0xbc = 60.0f;
	b->unk0xc0 = 1.333f / (b->unk0xbc);
	b->unk0xb4 = 1;
	b->unk0xd0 = 0;
}

// Where the three points of the car are in the world.
// Evidence: the first factor is loaded before the second, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x006723f8
void FUN_006723f8(struct Vector3* a, struct sUnk006725c7* b, float c, struct Vector3* d)
{
	struct Matrix4 bodyMat;
	int loop;

	FUN_004221e4(&bodyMat, 0.0f, c, 0.0f, d->x, d->y, d->z);
	for (loop = 0; loop < 3; loop++) {
		struct Vector3* pFrom = &b->unk0x3b0[loop];
		struct Vector3 temp;

		if (b->unk0x6c) {
			float ratio = b->unk0x74;

			temp.x = (pFrom->x) * ratio;
			temp.y = (pFrom->y) * ratio;
			temp.z = (pFrom->z) * ratio;
			FUN_00422772(&a[loop], &bodyMat, &temp);
		}
		else
			FUN_00422772(&a[loop], &bodyMat, pFrom);
	}
}

// Shows a text for a while, or goes on showing it.
// FUNCTION: ISLAND2 0x006724e8
void FUN_006724e8(int a)
{
	const char* names[5] = {"ADSGDS10", "ADSGDS07", "ADSGDS11", "ADSGDS09", "ADSGDS06"};

	if (g_unk0x05d4e064 == 0) {
		if (a == -1)
			return;
		g_unk0x008f9e08 = a;
		g_unk0x05d4e064 = 1;
		g_unk0x05d4e060 = 50.0f;
	}
	else {
		FUN_00421cc4(g_unk0x05d4dd28, g_unk0x05d4dd48, names[g_unk0x008f9e08], 1, 0, 320, 80, 30);
		g_unk0x05d4e060 -= PER_FRAME(1.0f);
		if (g_unk0x05d4e060 < 0.0f)
			g_unk0x05d4e064 = 0;
	}
}

// The car.
// Unused space: words that are not used: one before newPosition, one before wallNorm, and three vectors in the part about the edge of the track.
// Evidence: the first factor is loaded before the second, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x006725c7
int FUN_006725c7(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006725c7* pThis = (struct sUnk006725c7*) b;
	float newHeading;
	int nextAnim;
	struct Vector3 point[3];
	float hitHeight;
	float newSpeed;
	struct Vector3 trackAxis = UNSET_VECTOR;
	float curveTime;
	float realTime;
	struct Vector3 below;
	int index;
	float gravityForce;
	float driftSpeed;
	float steerRot;
	struct Vector3 across;
	float oldRot;
	struct Vector3 wallNorm;
	int frame;
	struct Vector3 ahead;
	struct sUnk006757de* wheel;
	int shake;
	float endDir;
	int message;
	struct Vector3 newPosition;
	int i;
	struct sUnk006a33a2 playback = {UNSET_INT, UNSET_INT, UNSET_INT};
	int slip;
	float floorY;
	int state;
	float throttle;
	int padKeys;
	int pad;
	float acc;
	struct Vector3 forceVec;
	int newButtons;
	int nextArea;
	struct Vector3* pVector;
	struct Vector3 oldSpeed;
	struct Vector3 landing;
	float time;
	float back;
	int onTrack;
	struct sUnk00401b8e* pOther;
	struct Vector3 norm;

	time = PER_FRAME(1.0f);
	realTime = 0.033f * time;
	slip = 0;
	onTrack = 1;
	nextAnim = 10;
	state = FUN_00411495(255);
	index = -1;
	COPY_POSITION(newPosition, a);
	curveTime = FUN_00882730(&newPosition);
	wheel = pThis->unk0x288;
	FUN_004221e4(&g_unk0x05d4de60, 0.0f, 0.0f, 0.0f, wheel[2].unk0x1c.x, wheel[2].unk0x1c.y - 2.0f, wheel[2].unk0x1c.z);
	FUN_004221e4(&g_unk0x05d4dea0, 0.0f, 0.0f, 0.0f, wheel[3].unk0x1c.x, wheel[3].unk0x1c.y - 2.0f, wheel[3].unk0x1c.z);
	FUN_004221e4(&g_unk0x05d4dee0, 0.0f, 0.0f, 0.0f, wheel[0].unk0x1c.x, wheel[0].unk0x1c.y - 2.0f, wheel[2].unk0x1c.z);
	FUN_004221e4(&g_unk0x05d4df20, 0.0f, 0.0f, 0.0f, wheel[1].unk0x1c.x, wheel[1].unk0x1c.y - 2.0f, wheel[3].unk0x1c.z);
	FUN_004225e5(&g_unk0x05d4df60, &a->unk0x0c, &g_unk0x05d4de60);
	FUN_004225e5(&g_unk0x05d4dfa0, &a->unk0x0c, &g_unk0x05d4dea0);
	FUN_004225e5(&g_unk0x05d4dfe0, &a->unk0x0c, &g_unk0x05d4dee0);
	FUN_004225e5(&g_unk0x05d4e020, &a->unk0x0c, &g_unk0x05d4df20);
	switch (state) {
		case 0:
		case 1:
			FUN_006757de(a, pThis);
			FUN_00675a9b(a, pThis, nextAnim);
			return 1;
		case 2:
			pThis->unk0xec += time;
			if (pThis->unk0xec > pThis->unk0xf0) {
				pThis->unk0xec = 0.0f;
				FUN_004114b7(255, 3);
			}
			FUN_006757de(a, pThis);
			FUN_00675a9b(a, pThis, nextAnim);
			return 1;
		case 3:
			pThis->unk0xec += time;
			if (pThis->unk0xec > pThis->unk0xf0) {
				pThis->unk0xec = 0.0f;
				FUN_004114b7(255, 4);
			}
			FUN_006757de(a, pThis);
			FUN_00675a9b(a, pThis, nextAnim);
			return 1;
		case 4:
			pThis->unk0xec += time;
			if (pThis->unk0xec > pThis->unk0xf0) {
				pThis->unk0xec = 0.0f;
				FUN_004114b7(255, 5);
			}
			FUN_006757de(a, pThis);
			break;
		case 7:
			return 1;
		case 5:
		case 6:
			break;
	}
	if (FUN_00411495(0x106) == 0) {
		char* entry;

		padKeys = g_unk0x00975e7c;
		padKeys &= 0xff;
		pad = g_unk0x00975e88.unk0x04;
		entry = FUN_006a32be(pThis->unk0x408, 12);
	}
	else {
		// Evidence: more and playback are never set, so the call that read the recording is gone.
		int more = UNSET_INT;

		if (more == 0)
			FUN_004114b7(255, 7);
		padKeys = playback.unk0x00;
		pad = playback.unk0x04;
	}
	newButtons = (padKeys ^ pThis->unk0x20) & padKeys;
	pThis->unk0x20 = padKeys;
	if (newButtons & 0x40) {
		int which = (int) FUN_004209ae((float) FUN_0041df61()) % 3;

		switch (which) {
			case 0:
				FUN_0042a1a0(g_unk0x05d4dd80);
				break;
			case 1:
				FUN_0042a1a0(g_unk0x05d4dd84);
				break;
			case 2:
				FUN_0042a1a0(g_unk0x05d4dd88);
				break;
		}
		nextAnim = 6;
	}
	if (pThis->unk0xd4) {
		pThis->unk0xf4.unk0x00 = 1;
		if (pThis->unk0xd8 <= 0.0f) {
			pThis->unk0x1c -= pThis->unk0xd8;
			pThis->unk0xd4 = 0;
			g_unk0x05d3fde0.unk0x04.unk0x04 = 0x7f7f7f;
			FUN_004114b7(254, 0);
		}
		pThis->unk0xd8 -= time;
	}
	else if (state != 6)
		pThis->unk0x1c += time;
	if (pThis->unk0xf4.unk0x00)
		pThis->unk0xf4.unk0x04 += time;
	g_unk0x05d4dd2c = pThis->unk0x1c;
	{
		int rest = (int) (g_unk0x05d4dd2c / 30.0f);
		int seconds;
		int mins;

		rest = 150 - rest;
		if (rest < 0)
			rest = 0;
		seconds = rest % 60;
		mins = rest / 60;
		sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%d:%02d", mins, seconds);
	}
	if (FUN_00411495(0x101) == 1) {
		pThis->unk0x58 = 1;
		FUN_004114b7(0x101, 2);
		pThis->unk0x278.x = 0.0f;
		pThis->unk0x278.y = pThis->unk0x68;
		pThis->unk0x278.z = 0.0f;
		pThis->unk0x60 = 0.0f;
		pThis->unk0x5c = 0;
		nextAnim = 8;
	}
	if (FUN_00411495(0x102) == 1) {
		pThis->unk0x6c = 1;
		FUN_004114b7(0x102, 2);
		FUN_0042a1a0(g_unk0x05d4dda4);
		pThis->unk0x70 = 0;
		pThis->unk0x74 = time;
		pThis->unk0x7c = 0.0f;
		FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS11", &message);
		FUN_0041dd01(message, -1);
	}
	endDir = FUN_00881bce(a->unk0x64);
	oldRot = a->unk0x50;
	if (pThis->unk0x48.unk0x00) {
		if (pThis->unk0x48.unk0x08 < pThis->unk0x48.unk0x0c) {
			shake = pThis->unk0x48.unk0x04;
			FUN_00420610(0, shake, shake);
			pThis->unk0x48.unk0x08 += time;
		}
		else {
			FUN_00420610(0, 0, 0);
			pThis->unk0x48.unk0x00 = 0;
		}
	}
	if (pThis->unk0x6c) {
		if (FUN_00675279(pThis))
			nextAnim = 7;
	}
	if (pThis->unk0x58) {
		if (FUN_00671e10(pThis, oldRot, endDir))
			nextAnim = 7;
	}
	if (pThis->unk0x8c) {
		pThis->unk0x90 += time;
		if (pThis->unk0x90 >= pThis->unk0x98) {
			pThis->unk0x240 = pThis->unk0x260;
			pThis->unk0x244 = pThis->unk0x250;
			pThis->unk0x8c = 0;
			g_unk0x05d3fde0.unk0x28.unk0x04 = 0x7f7f7f;
			FUN_004114b7(250, 0);
		}
	}
	if (pThis->unk0x9c) {
		if (pThis->unk0xa0 < pThis->unk0xa4) {
			float ratio;

			pThis->unk0xa0 += time;
			ratio = (pThis->unk0xa0) / pThis->unk0xa4;
			pThis->unk0x284 = pThis->unk0xb0 * 16.0f / pThis->unk0xa4;
			padKeys = 0;
		}
		else {
			pThis->unk0x9c = 0;
			pThis->unk0x284 = 0.0f;
		}
	}
	if (pThis->unk0xb4) {
		pThis->unk0xb8 += time;
		if (pThis->unk0xb8 < pThis->unk0xbc) {
			float scale = pThis->unk0xc0;

			pThis->unk0x278.x = (pThis->unk0xc4.x - a->unk0x0c.x) * 0.125f * scale;
			pThis->unk0x278.z = (pThis->unk0xc4.z - a->unk0x0c.z) * 0.125f * scale;
		}
		else {
			pThis->unk0x278.x = 0.0f;
			pThis->unk0x278.z = 0.0f;
			pThis->unk0xb4 = 0;
			FUN_004114b7(255, 7);
			pThis->unk0xd0 = 0;
		}
	}
	FUN_006754af(padKeys, (char) pad, pThis);
	throttle = (pThis->unk0x244) * pThis->unk0x24;
	newSpeed = pThis->unk0x258;
	if (pThis->unk0x258 > pThis->unk0x240)
		throttle = pThis->unk0x244;
	throttle = (pThis->unk0x240 - pThis->unk0x258) * throttle;
	if (pThis->unk0x258 < 0.0f) {
		if (pThis->unk0x258 < pThis->unk0x26c)
			back = pThis->unk0x254;
		else if (pThis->unk0xb4 == 0 && (padKeys & 0x24) == 0)
			back = (pThis->unk0x30) * pThis->unk0x254;
		else
			back = 0.0f;
		back = (pThis->unk0x26c - pThis->unk0x258) * (back * 2.0f);
	}
	else
		back = -((pThis->unk0x30) * pThis->unk0x254);
	back += -((pThis->unk0x248) * newSpeed);
	acc = (pThis->unk0x24c) * (throttle + back);
	acc = realTime * acc;
	newSpeed += acc;
	pThis->unk0x25c = acc;
	pThis->unk0x258 = newSpeed;
	steerRot = pThis->unk0x3c;
	steerRot *= PI / 4;
	pThis->unk0x288[1].unk0x00 = steerRot;
	pThis->unk0x288[0].unk0x00 = steerRot;
	forceVec.x = 0.0f;
	forceVec.y = -0.0153125f;
	forceVec.z = 0.0f;
	pThis->unk0x278.x += forceVec.x;
	pThis->unk0x278.y += forceVec.y;
	pThis->unk0x278.z += forceVec.z;
	across.x = (float) cos(oldRot);
	across.y = 0.0f;
	across.z = -(float) sin(oldRot);
	ahead.x = across.y * pThis->unk0x398.z - across.z * pThis->unk0x398.y;
	ahead.y = across.z * pThis->unk0x398.x - across.x * pThis->unk0x398.z;
	ahead.z = across.x * pThis->unk0x398.y - across.y * pThis->unk0x398.x;
	forceVec.x = ahead.x * acc;
	forceVec.y = ahead.y * acc;
	forceVec.z = ahead.z * acc;
	if (pThis->unk0x3a4 != 0.0f) {
		gravityForce = -0.0153125f;
		forceVec.x += -((pThis->unk0x398.x) * gravityForce);
		forceVec.y += -((pThis->unk0x398.y) * gravityForce);
		forceVec.z += -((pThis->unk0x398.z) * gravityForce);
	}
	pThis->unk0x278.x += forceVec.x;
	pThis->unk0x278.y += forceVec.y;
	pThis->unk0x278.z += forceVec.z;
	driftSpeed = -(across.x * pThis->unk0x278.x + across.y * pThis->unk0x278.y + across.z * pThis->unk0x278.z);
	if (driftSpeed != 0.0f) {
		float limit = pThis->unk0x264;

		if (driftSpeed > limit) {
			driftSpeed = limit;
			slip = 1;
		}
		if (-limit > driftSpeed) {
			driftSpeed = -limit;
			slip = 1;
		}
		forceVec.x = across.x * driftSpeed;
		forceVec.z = across.z * driftSpeed;
		pThis->unk0x278.x += forceVec.x;
		pThis->unk0x278.z += forceVec.z;
		forceVec.y = across.y * driftSpeed;
		pThis->unk0x278.y += forceVec.y;
	}
	forceVec.x = g_unk0x05d4dd18.x;
	forceVec.y = g_unk0x05d4dd18.y;
	forceVec.z = g_unk0x05d4dd18.z;
	g_unk0x05d4dd18.x = 0.0f;
	g_unk0x05d4dd18.y = 0.0f;
	g_unk0x05d4dd18.z = 0.0f;
	pThis->unk0x278.x += forceVec.x;
	pThis->unk0x278.y += forceVec.y;
	pThis->unk0x278.z += forceVec.z;
	newPosition.x = ((pThis->unk0x278.x) * time + 0.0f) * 8.0f + a->unk0x0c.x;
	newPosition.y = ((pThis->unk0x278.y) * time + 0.0f) * 8.0f + a->unk0x0c.y;
	newPosition.z = ((pThis->unk0x278.z) * time + 0.0f) * 8.0f + a->unk0x0c.z;
	steerRot *= 0.25f;
	if (newSpeed < 0.0f)
		steerRot = -steerRot;
	pThis->unk0x284 += time * steerRot;
	newHeading = (pThis->unk0x284) * time * 0.0625f + a->unk0x50;
	while (newHeading > PI)
		newHeading -= PI * 2;
	while (newHeading < -PI)
		newHeading += PI * 2;
	pThis->unk0x284 -= (pThis->unk0x284) * time * pThis->unk0x268;
	{
		struct sUnk00428ab0 ray;

		nextArea = 0xc0001;
		below.x = below.z = 0.0f;
		below.y = -800.0f;
		pVector = &norm;
		hitHeight = -1e38f;
		newPosition.y += 16.0f;
		ray.unk0x10 = 3;
		ray.unk0x18 = 0.01f;
		ray.unk0x14 = 0.01f;
		ray.unk0x0c = &landing;
		ray.unk0x08 = &norm;
		ray.unk0x00 = &newPosition;
		ray.unk0x04 = &below;
		if (FUN_00428ab0(&g_unk0x00975e44[3], &ray, 1)) {
			int found;

			pVector = &norm;
			hitHeight = landing.y;
			found = FUN_00429560();
		}
		else {
			pVector->x = 0.0f;
			pVector->y = 1.0f;
			pVector->z = 0.0f;
			COPY_POSITION(landing, a);
			landing.y += 0.1f;
		}
	}
	newPosition.y -= 16.0f;
	if (hitHeight != -1e38f) {
		floorY = hitHeight;
		FUN_00881810(pVector);
		pThis->unk0x398 = *pVector;
	}
	else
		floorY = a->unk0x0c.y;
	if (pThis->unk0x3a4 == 0.0f) {
		if (newPosition.y <= floorY) {
			pThis->unk0x278.y += (floorY - newPosition.y) * 0.125f;
			newPosition.y = floorY;
			pThis->unk0x3a4 = 1.0f;
		}
	}
	else {
		if (newPosition.y > floorY)
			pThis->unk0x3a4 = 0.0f;
		else {
			newPosition.y = floorY;
			pThis->unk0x278.y += (floorY - newPosition.y) * 0.125f;
			pThis->unk0x3a4 = 1.0f;
		}
	}
	FUN_0066d280(&a->unk0x0c.position);
	if (onTrack) {
		struct Vector3 nearest;
		struct Vector3 sideLeft;
		struct Vector3 outer;
		float wallAngle;
		struct Vector3 moveRight;
		struct Vector3 home;
		struct Vector3 endA;
		struct Matrix4 originMat;
		struct Vector3 carPos;
		int side = 0;
		struct Vector3 hitPos;
		struct Vector3 dirOut;
		struct Vector3 other;
		struct sUnk00401b8e* pWall;
		struct Vector3 stop;
		struct Matrix4 trackMat;
		struct Vector3 unusedVec;

		FUN_00882160(g_unk0x05d4de4c, curveTime, &dirOut, &trackMat, 2);
		nearest.y = trackMat.y;
		nearest.x = trackMat.x;
		nearest.z = trackMat.z;
		moveRight.x = trackMat.m[0][0];
		moveRight.y = trackMat.m[0][1];
		moveRight.z = trackMat.m[0][2];
		trackAxis.x = trackMat.m[2][0];
		trackAxis.y = trackMat.m[2][1];
		trackAxis.z = trackMat.m[2][2];
		sideLeft.x = moveRight.x * -1.0f;
		sideLeft.y = moveRight.y * -1.0f;
		sideLeft.z = moveRight.z * -1.0f;
		moveRight.x *= 2.0f;
		moveRight.y *= 2.0f;
		moveRight.z *= 2.0f;
		sideLeft.x *= 2.0f;
		sideLeft.y *= 2.0f;
		sideLeft.z *= 2.0f;
		carPos = newPosition;
		carPos.y += 10.0f;
		endA.x = sideLeft.x + carPos.x;
		endA.y = sideLeft.y + carPos.y;
		endA.z = sideLeft.z + carPos.z;
		FUN_0042b930(&endA, &carPos, 0xffffffff, 0xffffffff);
		stop.x = moveRight.x + carPos.x;
		stop.y = moveRight.y + carPos.y;
		stop.z = moveRight.z + carPos.z;
		FUN_0042b930(&stop, &carPos, 0xff0000ff, 0xff0000ff);
		FUN_00882160(g_unk0x05d4de4c, 0.0f, 0, &originMat, 1);
		home.y = originMat.y;
		home.x = originMat.x;
		home.z = originMat.z;
		home.y += 2.0f;
		pWall = FUN_00428210(a, &carPos, &sideLeft, &wallNorm, &hitPos, 3, 2.0f, 1.6f);
		if (pWall && strncmp(pWall->unk0x00, "LAND", 4) == 0) {
			side = 1;
			pThis->unk0x278.y = 0.0f;
		}
		pWall = FUN_00428210(a, &carPos, &moveRight, &wallNorm, &hitPos, 3, 2.0f, 1.6f);
		if (pWall && strncmp(pWall->unk0x00, "LAND", 4) == 0) {
			side = 2;
			pThis->unk0x278.y = 0.0f;
		}
		{
			float swap = wallNorm.x;

			wallNorm.x = -wallNorm.z;
			wallNorm.z = swap;
		}
		wallNorm.y = 0.0f;
		FUN_00881810(&wallNorm);
		if (side == 2) {
			wallNorm.x = -wallNorm.x;
			wallNorm.z = -wallNorm.z;
		}
		wallAngle = (float) atan2(wallNorm.x, wallNorm.z);
		if (side) {
			int which;
			float straight;
			float newAngle;
			float temp;
			float spread;

			onTrack = 0;
			which = (int) FUN_004209ae((float) FUN_0041df61());
			if (which & 1)
				FUN_0042a1a0(g_unk0x05d4dd78);
			else
				FUN_0042a1a0(g_unk0x05d4dd7c);
			ahead.z = (float) cos(newHeading);
			ahead.y = 0.0f;
			ahead.x = (float) sin(newHeading);
			straight = wallNorm.x * ahead.x + wallNorm.y * ahead.y + wallNorm.z * ahead.z;
			driftSpeed = wallNorm.x * pThis->unk0x278.x + wallNorm.y * pThis->unk0x278.y + wallNorm.z * pThis->unk0x278.z;
			spread = PI / 16;
			if (side == 1) {
				if (driftSpeed < 0.0f)
					newAngle = wallAngle + PI - spread;
				else
					newAngle = wallAngle + spread;
				temp = wallNorm.x;
				wallNorm.x = wallNorm.z;
				wallNorm.z = -temp;
			}
			else {
				if (driftSpeed < 0.0f)
					newAngle = wallAngle + PI + spread;
				else
					newAngle = wallAngle - spread;
				temp = wallNorm.x;
				wallNorm.x = -wallNorm.z;
				wallNorm.z = temp;
			}
			pThis->unk0xa0 = 0.0f;
			pThis->unk0xa4 = 10.0f;
			pThis->unk0xa8 = a->unk0x50;
			pThis->unk0xac = newAngle;
			newAngle -= a->unk0x50;
			while (newAngle > PI)
				newAngle -= PI * 2;
			while (newAngle < -PI)
				newAngle += PI * 2;
			pThis->unk0xb0 = newAngle;
			pThis->unk0x9c = 1;
			onTrack = 0;
			driftSpeed = -(wallNorm.x * pThis->unk0x278.x + wallNorm.y * pThis->unk0x278.y + wallNorm.z * pThis->unk0x278.z);
			pThis->unk0x278.x += wallNorm.x * 2.0f * driftSpeed;
			pThis->unk0x278.z += wallNorm.z * 2.0f * driftSpeed;
			if (straight < 0.0f)
				straight = -straight;
			if (straight < 0.33f)
				straight = 0.33f;
			pThis->unk0x278.x = (pThis->unk0x278.x) * straight;
			pThis->unk0x278.z = (pThis->unk0x278.z) * straight;
			pThis->unk0x278.x += 0.05f * wallNorm.x;
			pThis->unk0x278.z += 0.05f * wallNorm.z;
			if (pThis->unk0x3a4 != 0.0f)
				pThis->unk0x3a8 = -0.153125f;
			FUN_006756c3(pThis, 0.5f);
		}
	}
	{
		struct Vector3* pStart;
		struct Vector3 from;
		struct Vector3* pEnd;
		struct Vector3 path;
		struct Vector3 contact;

		from.x = a->unk0x0c.x;
		from.y = a->unk0x0c.y;
		from.z = a->unk0x0c.z;
		pStart = &from;
		from.y += 1.6f;
		path.x = newPosition.x - a->unk0x0c.x;
		path.y = newPosition.y - a->unk0x0c.y;
		path.z = newPosition.z - a->unk0x0c.z;
		pOther = FUN_00428210(a, pStart, &path, &wallNorm, &contact, 3, 1.6f, 0.8f);
		if (pOther && strncmp(pOther->unk0x00, "LAND", 4) == 0)
			pOther = 0;
		if (!pOther) {
			FUN_006723f8(point, pThis, newHeading, &newPosition);
			pStart = &point[2];
			pEnd = &point[0];
			path.x = pEnd->x - pStart->x;
			path.y = pEnd->y - pStart->y;
			path.z = pEnd->z - pStart->z;
			pOther = FUN_00428210(a, pStart, &path, &wallNorm, &contact, 3, 1.6f, 0.8f);
			if (!pOther) {
				pStart = &point[2];
				pEnd = &point[1];
				path.x = pEnd->x - pStart->x;
				path.y = pEnd->y - pStart->y;
				path.z = pEnd->z - pStart->z;
				pOther = FUN_00428210(a, pStart, &path, &wallNorm, &contact, 3, 1.6f, 0.8f);
			}
			if (pOther)
				printf("%s", g_unk0x05d4e068);
		}
	}
	if (pOther && strncmp(pOther->unk0x00, "LAND", 4) != 0) {
		// The first four letters of the name.
		unsigned int name = *(unsigned int*) pOther->unk0x00;

		switch (name) {
			case 'LRHW':
				index = 0;
				pThis->unk0x278.x *= 0.8f;
				pThis->unk0x278.z *= 0.8f;
				FUN_006756c3(pThis, 0.5f);
				break;
			case 'TCAC':
			case 'ITAC':
				if (pOther->unk0x04 != FUN_00425a90(g_unk0x00975e4c, 123)) {
					index = 1;
					FUN_0042a1a0(g_unk0x05d4dda0);
					pOther->unk0x04 = FUN_00425a90(g_unk0x00975e4c, 123);
					FUN_004114b7(251, 1);
					FUN_004299e0(g_unk0x05d4de0c);
					FUN_004299a0(g_unk0x05d4de0c, &pOther->unk0x0c);
					nextAnim = 4;
					pThis->unk0x278.x *= 0.8f;
					pThis->unk0x278.z *= 0.8f;
					FUN_006756c3(pThis, 0.5f);
				}
				break;
			case 'ABBB':
			case 'BBBB':
				index = 3;
				FUN_00670a91(pOther);
				onTrack = 0;
				nextAnim = 5;
				if (FUN_0067203d(a, pOther, pThis, &wallNorm)) {
					FUN_0042a1a0(g_unk0x05d4dd68);
					FUN_006756c3(pThis, 1.0f);
				}
				FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS08", &message);
				FUN_0041dd01(message, -1);
				break;
			default:
				onTrack = 0;
				nextAnim = 5;
				if (FUN_0067203d(a, pOther, pThis, &wallNorm)) {
					FUN_0042a1a0(g_unk0x05d4dd68);
					FUN_006756c3(pThis, 1.0f);
				}
				FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS07", &message);
				FUN_0041dd01(message, -1);
				break;
			case 'WOC':
				index = 1;
				FUN_0066ffd9(pOther);
				onTrack = 0;
				nextAnim = 4;
				if (FUN_0067203d(a, pOther, pThis, &wallNorm))
					FUN_006756c3(pThis, 0.66f);
				break;
			case 'BRUT':
				if (pOther->unk0x60 & 2) {
					index = 4;
					pOther->unk0x60 &= ~2;
					FUN_0042a1a0(g_unk0x05d4dd70);
					if (pThis->unk0x8c == 0) {
						pThis->unk0x240 = (pThis->unk0x260) * pThis->unk0x94;
						pThis->unk0x244 = (pThis->unk0x250) * pThis->unk0x94;
						g_unk0x05d3fde0.unk0x28.unk0x04 = 0xffffff;
						FUN_004114b7(250, 1);
						pThis->unk0x8c = 1;
						nextAnim = 3;
						if (pThis->unk0x410 == 0) {
							pThis->unk0x410 = 1;
							FUN_00421c4d(g_unk0x05d4dd28, "ADSGDS06", &message);
							FUN_0041dd01(message, -1);
						}
					}
					throttle = pThis->unk0x240 - pThis->unk0x258;
					acc = (pThis->unk0x24c) * throttle;
					forceVec.x = ahead.x * acc;
					forceVec.y = ahead.y * acc;
					forceVec.z = ahead.z * acc;
					pThis->unk0x278.x += forceVec.x;
					pThis->unk0x278.y += forceVec.y;
					pThis->unk0x278.z += forceVec.z;
					pThis->unk0x90 = 0.0f;
				}
				break;
			case 'EMIT':
				if (pOther->unk0x60 & 2) {
					index = 4;
					pOther->unk0x60 &= ~2;
					FUN_0042a1a0(g_unk0x05d4ddc4);
					pThis->unk0xd4 = 1;
					pThis->unk0xd8 += pThis->unk0xdc;
					g_unk0x05d3fde0.unk0x04.unk0x04 = 0xffffff;
					FUN_004114b7(254, 1);
				}
				break;
		}
	}
	if (onTrack) {
		curveTime = FUN_00882730(&newPosition);
		if (curveTime < 0.0275) {
			float angle;
			struct Matrix4 trackMat;

			FUN_00882160(g_unk0x05d4de4c, curveTime, &trackAxis, &trackMat, 2);
			trackAxis.x = trackMat.m[2][0];
			trackAxis.y = trackMat.m[2][1];
			trackAxis.z = trackMat.m[2][2];
			angle = (float) atan2(trackAxis.x, trackAxis.z);
			pThis->unk0xa0 = 0.0f;
			pThis->unk0xa4 = 10.0f;
			pThis->unk0xa8 = a->unk0x50;
			pThis->unk0xac = angle;
			angle -= a->unk0x50;
			while (angle > PI)
				angle -= PI * 2;
			while (angle < -PI)
				angle += PI * 2;
			pThis->unk0xb0 = angle;
			pThis->unk0x9c = 1;
			pThis->unk0x278.x = 0.05f * trackAxis.x;
			pThis->unk0x278.y = 0.153125f;
			pThis->unk0x278.z = 0.05f * trackAxis.z;
		}
		else {
			a->unk0x50 = newHeading;
			a->unk0x0c.x = newPosition.x;
			a->unk0x0c.y = newPosition.y;
			a->unk0x0c.z = newPosition.z;
			a->unk0x64 = nextArea;
		}
		pThis->unk0x3ac = 0;
		state = FUN_00411495(255);
		if (state != 7 && state != 6) {
			if (curveTime > 0.938) {
				FUN_006721f3(a, pThis);
				nextAnim = 2;
				FUN_004114b7(255, 6);
				FUN_00676cf7(pThis->unk0x1c);
			}
		}
	}
	else {
		newHeading = a->unk0x50;
		pThis->unk0x3ac++;
		if (pThis->unk0x3ac > 10) {
			pThis->unk0x3ac = 0;
			pThis->unk0x278.x = 0.0f;
			pThis->unk0x278.z = 0.0f;
		}
	}
	ahead.z = (float) cos(newHeading);
	ahead.y = 0.0f;
	ahead.x = (float) sin(newHeading);
	driftSpeed = (pThis->unk0x278.x) * ahead.x + (pThis->unk0x278.z) * ahead.z;
	pThis->unk0x258 = driftSpeed;
	if (state != 7) {
		float pitch;
		float lowest = 32000.0f;
		float top = 52000.0f;

		pitch = (float) (lowest + pThis->unk0x258 * 44444.44);
		FUN_0042a200(g_unk0x05d4dd98, (int) pitch);
		FUN_0042a1a0(g_unk0x05d4dd98);
	}
	else
		FUN_0042a1b0(g_unk0x05d4dd98);
	if (ahead.x * trackAxis.x + ahead.y * trackAxis.y + ahead.z * trackAxis.z < -0.33f) {
		if (pThis->unk0xe4 < pThis->unk0xe8)
			pThis->unk0xe4 += time;
		else
			FUN_004114b7(0x105, 1);
	}
	else {
		pThis->unk0xe4 = 0.0f;
		FUN_004114b7(0x105, 0);
	}
	if (pThis->unk0x3a4 != 0.0f) {
		if (slip) {
			if (FUN_00411495(253) == 0) {
				FUN_004225e5(&g_unk0x05d4df60, &a->unk0x0c, &g_unk0x05d4de60);
				FUN_004225e5(&g_unk0x05d4dfa0, &a->unk0x0c, &g_unk0x05d4dea0);
				FUN_004225e5(&g_unk0x05d4dfe0, &a->unk0x0c, &g_unk0x05d4dee0);
				FUN_004225e5(&g_unk0x05d4e020, &a->unk0x0c, &g_unk0x05d4df20);
				FUN_004299a0(g_unk0x05d4ddfc, &g_unk0x05d4df60);
				FUN_004299a0(g_unk0x05d4de00, &g_unk0x05d4dfa0);
				FUN_004299a0(g_unk0x05d4de04, &g_unk0x05d4dfe0);
				FUN_004299a0(g_unk0x05d4de08, &g_unk0x05d4e020);
			}
			FUN_004114b7(253, 1);
			FUN_004114b7(252, 1);
			FUN_004299e0(g_unk0x05d4ddfc);
			FUN_004299e0(g_unk0x05d4de00);
			FUN_004299e0(g_unk0x05d4de04);
			FUN_004299e0(g_unk0x05d4de08);
		}
		else if (driftSpeed > 0.125f) {
			if (FUN_00411495(253) == 0) {
				FUN_004225e5(&g_unk0x05d4df60, &a->unk0x0c, &g_unk0x05d4de60);
				FUN_004225e5(&g_unk0x05d4dfa0, &a->unk0x0c, &g_unk0x05d4dea0);
				FUN_004299a0(g_unk0x05d4de04, &g_unk0x05d4df60);
				FUN_004299a0(g_unk0x05d4de08, &g_unk0x05d4dfa0);
			}
			FUN_004114b7(253, 1);
			FUN_004114b7(252, 0);
		}
		else {
			FUN_004114b7(253, 0);
			FUN_004114b7(252, 0);
		}
	}
	else {
		FUN_004114b7(253, 0);
		FUN_004114b7(252, 0);
	}
	g_unk0x05d4dd24 = pThis->unk0x258;
	{
		float needle = pThis->unk0x258;

		if (needle < 0.0f)
			needle = 0.0f;
		else {
			needle = (pThis->unk0x258) / pThis->unk0x260;
			needle *= 0.6666f;
		}
		g_unk0x05d3fde0.unk0x3a8.unk0x80 = needle;
	}
	oldSpeed = pThis->unk0x278;
	g_unk0x05d4dd38.x = newPosition.x - a->unk0x0c.x;
	g_unk0x05d4dd38.y = newPosition.y - a->unk0x0c.y;
	g_unk0x05d4dd38.z = newPosition.z - a->unk0x0c.z;
	FUN_00675a9b(a, pThis, nextAnim);
	FUN_006757de(a, pThis);
	FUN_006a3420(pThis->unk0x1c);
	return 1;
}

// The size of the car while it shrinks and grows.
// Evidence: the order of the loads shows the parentheses around the first factor and around the divisor (docs/matching.md).
// FUNCTION: ISLAND2 0x00675279
int FUN_00675279(struct sUnk006725c7* a)
{
	int done = 0;
	float time = a->unk0x7c;
	float scale = UNSET_FLOAT;
	float ratio;
	float base;

	time += PER_FRAME(1.0f);
	a->unk0x7c = time;
	base = a->unk0x78;
	switch (a->unk0x70) {
		case 0:
			if (time > a->unk0x80) {
				a->unk0x7c = 0.0f;
				a->unk0x70 = 1;
				scale = base;
			}
			else {
				ratio = (a->unk0x80 - time) / a->unk0x80;
				scale = (1.0f - base) * ratio;
				scale += (float) (sin(ratio * 2.0f * (PI * 2)) * (scale * 0.5f));
				scale += base;
			}
			break;
		case 1:
			if (time > a->unk0x84) {
				FUN_0042a1a0(g_unk0x05d4ddac);
				a->unk0x70 = 2;
				a->unk0x7c = 0.0f;
			}
			scale = base;
			break;
		case 2:
			if (time > a->unk0x88) {
				a->unk0x7c = 0.0f;
				a->unk0x70 = 3;
				scale = 1.0f;
				a->unk0x18 = 2;
				FUN_004114b7(0x102, 0);
			}
			else {
				ratio = time / (a->unk0x80);
				scale = (1.0f - base) * ratio;
				scale += (float) (sin(ratio * 2.0f * (PI * 2)) * (scale * 0.5f));
				scale += base;
			}
			break;
		case 3:
			done = 1;
			a->unk0x6c = 0;
			scale = 1.0f;
			break;
	}
	a->unk0x74 = scale;
	a->unk0x240 = (a->unk0x260) * scale;
	return done;
}

// The steering and the pedals.
// FUNCTION: ISLAND2 0x006754af
void FUN_006754af(int a, char b, struct sUnk006725c7* c)
{
	float value;
	float rate;
	float limit;
	float release;

	if (a & 1) {
		limit = c->unk0x44;
		value = c->unk0x3c;
		rate = PER_FRAME(c->unk0x40);
		value -= rate;
		if (-limit > value)
			value = -limit;
		c->unk0x3c = value;
	}
	else if (a & 2) {
		limit = c->unk0x44;
		value = c->unk0x3c;
		rate = PER_FRAME(c->unk0x40);
		value += rate;
		if (value > limit)
			value = limit;
		c->unk0x3c = value;
	}
	else {
		limit = c->unk0x44;
		value = c->unk0x3c;
		rate = PER_FRAME(c->unk0x40);
		release = rate * 2.0f;
		if (value > release)
			c->unk0x3c = value - release;
		else if (-release > value)
			c->unk0x3c = value + release;
		else
			c->unk0x3c = 0.0f;
	}
	if (b < -32 || b > 32)
		c->unk0x3c = (b << 5) * c->unk0x44;
	if (a & 0x24) {
		limit = c->unk0x2c;
		value = c->unk0x24;
		rate = PER_FRAME(c->unk0x28);
		value += rate;
		if (value > limit)
			value = limit;
		c->unk0x24 = value;
	}
	else
		c->unk0x24 = 0.0f;
	if (a & 0x18) {
		limit = c->unk0x38;
		value = c->unk0x30;
		rate = PER_FRAME(c->unk0x34);
		value += rate;
		if (value > limit)
			value = limit;
		c->unk0x30 = value;
	}
	else
		c->unk0x30 = 0.0f;
}

// Shakes the controller, more the faster the car is.
// Evidence: the first value is loaded before the divisor, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x006756c3
void FUN_006756c3(struct sUnk006725c7* a, float b)
{
	struct sUnk006756c3* pForce = &a->unk0x48;
	float ratio;
	float amount;
	float time;

	ratio = (a->unk0x258) / a->unk0x260;
	time = 5.0f * ratio + 5.0f;
	amount = 63.0f * ratio + 64.0f;
	time = b * time;
	amount = b * amount;
	if (amount < 0.0f)
		amount = 0.0f;
	if (amount > 127.0f)
		amount = 127.0f;
	if (pForce->unk0x00) {
		if (pForce->unk0x04 < amount)
			pForce->unk0x04 = (int) amount;
		time += pForce->unk0x08;
		if (time > 20.0f)
			time = 20.0f;
		pForce->unk0x08 = time;
	}
	else {
		pForce->unk0x08 = 0.0f;
		pForce->unk0x0c = time;
		pForce->unk0x04 = (int) amount;
		pForce->unk0x00 = 1;
	}
}

// Turns the wheels.
// Evidence: the first factor is loaded before the second, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x006757de
void FUN_006757de(struct sUnk00401b8e* a, struct sUnk006725c7* b)
{
	struct sUnk006757de* pWheel;
	int i;
	float spin;
	float yaw;
	struct Vector3 point;
	struct Vector3 dir;
	float power;
	struct Matrix4 rot;
	struct Vector3 along;

	if (b->unk0x3a4 != 0.0f) {
		yaw = a->unk0x50;
		for (pWheel = b->unk0x288, i = 0; i < 4; i++, pWheel++) {
			spin = b->unk0x284 * 0.0625f;
			point.x = (float) ((pWheel->unk0x2c.x) * cos(yaw)) + (float) ((pWheel->unk0x2c.z) * sin(yaw));
			point.y = 0.0f;
			point.z = (float) ((pWheel->unk0x2c.x) * -sin(yaw)) + (float) ((pWheel->unk0x2c.z) * cos(yaw));
			along.x = -(point.z * 0.125f * spin);
			along.z = point.x * 0.125f * spin;
			along.x += b->unk0x278.x;
			along.z += b->unk0x278.z;
			pWheel->unk0x38.x = point.x + a->unk0x0c.x;
			pWheel->unk0x38.y = point.y + a->unk0x0c.y;
			pWheel->unk0x38.z = point.z + a->unk0x0c.z;
			dir.x = (float) sin(yaw + pWheel->unk0x00);
			dir.y = 0.0f;
			dir.z = (float) cos(yaw + pWheel->unk0x00);
			power = (dir.x * along.x + dir.z * along.z) * 1.0f;
			pWheel->unk0x08 = (pWheel->unk0x14) * (power * 8.0f);
		}
	}
	pWheel = b->unk0x288;
	for (i = 0; i < 4; i++) {
		pWheel->unk0x04 += PER_FRAME(pWheel->unk0x08);
		FUN_004221e4(&rot, pWheel->unk0x04, pWheel->unk0x00, 0.0f, pWheel->unk0x1c.x, pWheel->unk0x1c.y, pWheel->unk0x1c.z);
		FUN_004225e5(&pWheel->unk0x28->unk0x0c, &a->unk0x0c, &rot);
		pWheel++;
	}
}

// Places the car, its shadow and its driver.
// FUNCTION: ISLAND2 0x00675a9b
void FUN_00675a9b(struct sUnk00401b8e* a, struct sUnk006725c7* b, int c)
{
	FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	FUN_00675d24(&a->unk0x0c, a->unk0x50, a, b);
	if (b->unk0x6c) {
		float scale = b->unk0x74;

		SCALE_MATRIX(a->unk0x0c, scale);
	}
	FUN_00675c15(a, b);
	FUN_0067616f(a, -b->unk0x3a8, b->unk0x3c, c);
	b->unk0x3a8 -= PER_FRAME(-0.0153125f);
	if (b->unk0x3a8 > 0.0f)
		b->unk0x3a8 = 0.0f;
}

// The ground below each wheel.
// FUNCTION: ISLAND2 0x00675c15
void FUN_00675c15(struct sUnk00401b8e* a, struct sUnk006725c7* b)
{
	int area = a->unk0x64;
	float posY = a->unk0x0c.y;
	int i;

	for (i = 0; i < 4; i++) {
		int newArea;
		struct Vector3 vec;
		struct Vector3* pOff = &b->unk0x288[i].unk0x2c;

		FUN_00422772(&vec, &a->unk0x0c, pOff);
		newArea = area;
		b->unk0x3d4[i].x = vec.x;
		b->unk0x3d4[i].y = FUN_00881b65(&vec, 4.0f, &newArea);
		b->unk0x3d4[i].z = vec.z;
		if (b->unk0x3d4[i].y == -1e38f)
			b->unk0x3d4[i].y = posY;
	}
}

// Lays the car on the ground below its wheels.
// Evidence: the first factor is loaded before the second, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x00675d24
void FUN_00675d24(struct Matrix4* a, float b, struct sUnk00401b8e* c, struct sUnk006725c7* d)
{
	struct Vector3* pOff;
	struct Vector3 pos;
	int newArea;
	struct Vector3 up;
	int areaId = c->unk0x64;
	struct Vector3 p3;
	struct Vector3 fwd;
	struct Vector3 p2;
	struct Vector3 facing;
	struct Vector3 p1;
	struct Vector3 side;
	float dot;
	struct Vector3 p0;
	// Unused space: one more vector.
	struct Vector3 right;
	float s1;
	float c1;

	pos.x = c->unk0x0c.x;
	pos.y = c->unk0x0c.y;
	pos.z = c->unk0x0c.z;
	s1 = (float) sin(b);
	c1 = (float) cos(b);
	facing.x = s1;
	facing.y = 0.0f;
	facing.z = c1;
	FUN_00429580(&g_unk0x00975e44[3]);
	newArea = areaId;
	pOff = &d->unk0x288[0].unk0x2c;
	p0.x = (pOff->x) * c1 + (pOff->z) * s1 + pos.x;
	p0.z = -s1 * pOff->x + (pOff->z) * c1 + pos.z;
	p0.y = c->unk0x0c.y;
	p0.y = FUN_00881b65(&p0, 4.0f, &newArea);
	if (p0.y == -1e38f)
		p0.y = c->unk0x0c.y;
	newArea = areaId;
	pOff = &d->unk0x288[1].unk0x2c;
	p1.x = (pOff->x) * c1 + (pOff->z) * s1 + pos.x;
	p1.z = -s1 * pOff->x + (pOff->z) * c1 + pos.z;
	p1.y = c->unk0x0c.y;
	p1.y = FUN_00881b65(&p1, 4.0f, &newArea);
	if (p1.y == -1e38f)
		p1.y = c->unk0x0c.y;
	newArea = areaId;
	pOff = &d->unk0x288[2].unk0x2c;
	p2.x = (pOff->x) * c1 + (pOff->z) * s1 + pos.x;
	p2.z = -s1 * pOff->x + (pOff->z) * c1 + pos.z;
	p2.y = c->unk0x0c.y;
	p2.y = FUN_00881b65(&p2, 4.0f, &newArea);
	if (p2.y == -1e38f)
		p2.y = c->unk0x0c.y;
	newArea = areaId;
	pOff = &d->unk0x288[3].unk0x2c;
	p3.x = (pOff->x) * c1 + (pOff->z) * s1 + pos.x;
	p3.z = -s1 * pOff->x + (pOff->z) * c1 + pos.z;
	p3.y = c->unk0x0c.y;
	p3.y = FUN_00881b65(&p3, 4.0f, &newArea);
	if (p3.y == -1e38f)
		p3.y = c->unk0x0c.y;
	p3.x -= p0.x;
	p3.y -= p0.y;
	p3.z -= p0.z;
	p2.x -= p1.x;
	p2.y -= p1.y;
	p2.z -= p1.z;
	up.x = p3.y * p2.z - p3.z * p2.y;
	up.y = p3.z * p2.x - p3.x * p2.z;
	up.z = p3.x * p2.y - p3.y * p2.x;
	FUN_00881810(&up);
	dot = up.x * facing.x + up.y * facing.y + up.z * facing.z;
	fwd.x = facing.x - dot * up.x;
	fwd.y = facing.y - dot * up.y;
	fwd.z = facing.z - dot * up.z;
	FUN_00881810(&fwd);
	side.x = up.y * fwd.z - up.z * fwd.y;
	side.y = up.z * fwd.x - up.x * fwd.z;
	side.z = up.x * fwd.y - up.y * fwd.x;
	a->m[0][0] = side.x;
	a->m[0][1] = side.y;
	a->m[0][2] = side.z;
	a->m[1][0] = up.x;
	a->m[1][1] = up.y;
	a->m[1][2] = up.z;
	a->m[2][0] = fwd.x;
	a->m[2][1] = fwd.y;
	a->m[2][2] = fwd.z;
	a->x = pos.x;
	a->y = pos.y;
	a->z = pos.z;
	FUN_00429580(0);
}

// The driver.
// FUNCTION: ISLAND2 0x0067616f
void FUN_0067616f(struct sUnk00401b8e* a, float b, float c, int d)
{
	int anim;
	struct sUnk00401b8e* pMan = &g_unk0x00975e44[13];
	float phase;
	struct Vector3 up;

	anim = FUN_0042332b(pMan->unk0x08);
	if (d != 10 && d != anim)
		FUN_004232a3(pMan->unk0x08, d, 0.0f);
	else if (anim == 10) {
		phase = (FUN_00423353(pMan->unk0x08) - 1.0f) * 0.5f;
		phase += phase * c;
		FUN_0042324d(pMan->unk0x08, phase);
	}
	else if (FUN_0042336a(pMan->unk0x08, 1.0f)) {
		switch (anim) {
			case 8:
				break;
			default:
				FUN_004232a3(pMan->unk0x08, 10, 0.0f);
				phase = (FUN_00423353(pMan->unk0x08) - 1.0f) * 0.5f;
				phase += phase * c;
				FUN_0042324d(pMan->unk0x08, phase);
				break;
		}
	}
	pMan->unk0x0c = a->unk0x0c;
	if (b > 0.0f) {
		b *= 8.0f;
		COPY_ROW(up, a->unk0x0c, 1);
		pMan->unk0x0c.x += up.x * b;
		pMan->unk0x0c.y += up.y * b;
		pMan->unk0x0c.z += up.z * b;
	}
	g_unk0x00975e44[13].unk0x64 = a->unk0x64;
}

// FUNCTION: ISLAND2 0x00676331
int FUN_00676331(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006725c7* pThis = (struct sUnk006725c7*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0067634b
int FUN_0067634b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006725c7* pThis = (struct sUnk006725c7*) b;

	FUN_0042b080(a, b, c, d);
	FUN_006a343a(pThis->unk0x3d4, c, d, pThis->unk0x404);
	if (pThis->unk0xf4.unk0x00)
		FUN_006a3435(a, &pThis->unk0xf4, c, d);
	return 1;
}

static const struct FilePart saved006725c7[] = {
	FILE_PART(0x18, struct sUnk006725c7, unk0x18),
	FILE_PART(0x288, struct sUnk006725c7, unk0x288[0].unk0x00),
	FILE_POINTER(0x2a0, struct sUnk006725c7, unk0x288[0].unk0x18),
	FILE_POINTER(0x2b0, struct sUnk006725c7, unk0x288[0].unk0x28),
	FILE_POINTER(0x2e4, struct sUnk006725c7, unk0x288[1].unk0x18),
	FILE_POINTER(0x2f4, struct sUnk006725c7, unk0x288[1].unk0x28),
	FILE_POINTER(0x328, struct sUnk006725c7, unk0x288[2].unk0x18),
	FILE_POINTER(0x338, struct sUnk006725c7, unk0x288[2].unk0x28),
	FILE_POINTER(0x36c, struct sUnk006725c7, unk0x288[3].unk0x18),
	FILE_POINTER(0x37c, struct sUnk006725c7, unk0x288[3].unk0x28),
	FILE_POINTER(0x408, struct sUnk006725c7, unk0x408)
};

// FUNCTION: ISLAND2 0x006763d4
int FUN_006763d4(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006725c7* pThis = (struct sUnk006725c7*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x414, saved006725c7, PART_COUNT(saved006725c7));
}

// FUNCTION: ISLAND2 0x006763f9
int FUN_006763f9(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006725c7* pThis = (struct sUnk006725c7*) a;

	LoadLayout(pThis, b, 0x414, saved006725c7, PART_COUNT(saved006725c7));
	return 1;
}

// FUNCTION: ISLAND2 0x00676435
struct sUnk0041abfe* FUN_00676435(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00676435* pData = (struct sUnk00676435*) b;
	struct Vector3* pGround;
	struct sUnk006725c7* pThis;
	struct sUnk006757de* pWheel;
	struct Vector3 start;
	struct Vector3 dir;
	struct Vector3 norm;
	struct Vector3 dest;
	int i;

	if (!c) {
		pThis = (struct sUnk006725c7*) FUN_0041c028(sizeof(struct sUnk006725c7), 1, FILE_NAME, 2893);
		pThis->unk0x00.unk0x04 = &g_unk0x008f9e10;
		pThis->unk0x408 = pData->unk0x00;
	}
	else
		pThis = (struct sUnk006725c7*) c;
	FUN_006a32a2(pThis->unk0x408);
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	g_unk0x009ccb08 = &a->unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	pWheel = pThis->unk0x288;
	pWheel[1].unk0x28 = &g_unk0x00975e44[36];
	pWheel[0].unk0x28 = &g_unk0x00975e44[37];
	pWheel[3].unk0x28 = &g_unk0x00975e44[34];
	pWheel[2].unk0x28 = &g_unk0x00975e44[35];
	pWheel[1].unk0x18 = &pWheel[1].unk0x28->unk0x0c;
	pWheel[0].unk0x18 = &pWheel[0].unk0x28->unk0x0c;
	pWheel[3].unk0x18 = &pWheel[3].unk0x28->unk0x0c;
	pWheel[2].unk0x18 = &pWheel[2].unk0x28->unk0x0c;
	g_unk0x00975e44[34].unk0x58 = 0;
	g_unk0x00975e44[35].unk0x58 = 0;
	g_unk0x00975e44[36].unk0x58 = 0;
	g_unk0x00975e44[37].unk0x58 = 0;
	pWheel[1].unk0x1c.x = 1.832f;
	pWheel[1].unk0x1c.y = 1.088f;
	pWheel[1].unk0x1c.z = 3.191f;
	pWheel[0].unk0x1c.x = -1.832f;
	pWheel[0].unk0x1c.y = 1.088f;
	pWheel[0].unk0x1c.z = 3.191f;
	pWheel[2].unk0x1c.x = -1.619f;
	pWheel[2].unk0x1c.y = 1.088f;
	pWheel[2].unk0x1c.z = -3.292f;
	pWheel[3].unk0x1c.x = 1.619f;
	pWheel[3].unk0x1c.y = 1.088f;
	pWheel[3].unk0x1c.z = -3.292f;
	for (i = 0; i < 4; i++) {
		pWheel->unk0x14 = 0.5f;
		pWheel->unk0x00 = 0.0f;
		pWheel->unk0x04 = 0.0f;
		pWheel->unk0x08 = 0.0f;
		pWheel->unk0x0c = 0.0f;
		pWheel->unk0x10 = 0.0f;
		COPY_ROW(pWheel->unk0x2c, *pWheel->unk0x18, 3);
		FUN_004224bb(pWheel->unk0x18, pWheel->unk0x18->x, pWheel->unk0x18->y, pWheel->unk0x18->z);
		FUN_00422772(&pWheel->unk0x38, &a->unk0x0c, &pWheel->unk0x2c);
		pWheel++;
	}
	pWheel = pThis->unk0x288;
	pWheel[1].unk0x2c.x = 3.6f;
	pWheel[1].unk0x2c.y = 0.0f;
	pWheel[1].unk0x2c.z = 6.4f;
	pWheel[0].unk0x2c.x = -3.6f;
	pWheel[0].unk0x2c.y = 0.0f;
	pWheel[0].unk0x2c.z = 6.4f;
	pWheel[2].unk0x2c.x = -3.6f;
	pWheel[2].unk0x2c.y = 0.0f;
	pWheel[2].unk0x2c.z = -6.4f;
	pWheel[3].unk0x2c.x = 3.6f;
	pWheel[3].unk0x2c.y = 0.0f;
	pWheel[3].unk0x2c.z = -6.4f;
	pThis->unk0x3ac = 0;
	pThis->unk0x3b0[0].x = 0.0f;
	pThis->unk0x3b0[0].y = 1.6f;
	pThis->unk0x3b0[0].z = 3.6f;
	pThis->unk0x3b0[1].x = 0.0f;
	pThis->unk0x3b0[1].y = 1.6f;
	pThis->unk0x3b0[1].z = -3.6f;
	pThis->unk0x3b0[2].x = 0.0f;
	pThis->unk0x3b0[2].y = 1.6f;
	pThis->unk0x3b0[2].z = 0.0f;
	pThis->unk0x24 = 0.0f;
	pThis->unk0x28 = 0.0625f;
	pThis->unk0x2c = 1.0f;
	pThis->unk0x30 = 0.0f;
	pThis->unk0x34 = 0.125f;
	pThis->unk0x38 = 1.0f;
	pThis->unk0x3c = 0.0f;
	pThis->unk0x40 = 0.0625f;
	pThis->unk0x44 = 1.0f;
	pThis->unk0x248 = 0.075f;
	pThis->unk0x24c = 1.0f;
	pThis->unk0x250 = 0.5f;
	pThis->unk0x254 = 0.5f;
	pThis->unk0x25c = 0.0f;
	pThis->unk0x260 = 0.45f;
	pThis->unk0x264 = 0.0166666675f;
	pThis->unk0x268 = 0.2f;
	pThis->unk0x26c = -0.125f;
	pThis->unk0x240 = pThis->unk0x260;
	pThis->unk0x244 = pThis->unk0x250;
	pThis->unk0x8c = 0;
	pThis->unk0x94 = 1.15f;
	pThis->unk0x98 = 60.0f;
	pThis->unk0x90 = 0.0f;
	pThis->unk0x6c = 0;
	pThis->unk0x80 = 30.0f;
	pThis->unk0x84 = 150.0f;
	pThis->unk0x88 = 30.0f;
	pThis->unk0x78 = 0.5f;
	pThis->unk0x64 = 15.0f;
	pThis->unk0x68 = 0.30625f;
	pThis->unk0x9c = 0;
	pThis->unk0xb4 = 0;
	pThis->unk0xd0 = 0;
	pThis->unk0x404 = pData->unk0x04;
	pThis->unk0x18 = 0;
	pThis->unk0x284 = 0.0f;
	pThis->unk0x270 = 1.0f;
	pThis->unk0x274 = 1.0f;
	pThis->unk0x278.x = 0.0f;
	pThis->unk0x278.y = 0.0f;
	pThis->unk0x278.z = 0.0f;
	pThis->unk0x258 = 0.0f;
	pThis->unk0xe0 = 0;
	pThis->unk0xe4 = 0.0f;
	pThis->unk0xe8 = 90.0f;
	pThis->unk0xec = 0.0f;
	pThis->unk0xf0 = 30.0f;
	pThis->unk0x58 = 0;
	start.x = -17.3352f;
	start.y = 0.85f;
	start.z = 37.5432f;
	a->unk0x0c.y = start.y;
	a->unk0x0c.x = start.x;
	a->unk0x0c.z = start.z;
	FUN_0042b150(a, 255, 1);
	FUN_0042b150(pWheel[1].unk0x28, 255, 1);
	FUN_0042b150(pWheel[0].unk0x28, 255, 1);
	FUN_0042b150(pWheel[3].unk0x28, 255, 1);
	FUN_0042b150(pWheel[2].unk0x28, 255, 1);
	FUN_0042b150(&g_unk0x00975e44[13], 255, 1);
	FUN_00881b65(&a->unk0x0c.position, 4.0f, &a->unk0x64);
	pThis->unk0x3a4 = 1.0f;
	dir.x = dir.z = 0.0f;
	dir.y = 100.0f;
	pGround = &norm;
	if (FUN_00428a60(a, &a->unk0x0c.position, &dir, &norm, &dest, 3))
		pGround = &norm;
	else {
		pGround->x = 0.0f;
		pGround->y = 1.0f;
		pGround->z = 0.0f;
	}
	pThis->unk0x3a8 = 0.0f;
	FUN_00881810(pGround);
	pThis->unk0x398 = *pGround;
	pThis->unk0x410 = 0;
	pThis->unk0xd4 = 0;
	pThis->unk0xd8 = 0.0f;
	pThis->unk0xdc = 45.0f;
	pThis->unk0x1c = 0.0f;
	pThis->unk0x20 = 0;
	pThis->unk0x48.unk0x00 = 0;
	pThis->unk0x48.unk0x04 = 0;
	pThis->unk0x48.unk0x08 = 0.0f;
	pThis->unk0x48.unk0x0c = 0.0f;
	FUN_004232a3(g_unk0x00975e44[13].unk0x08, 10, 0.0f);
	FUN_006757de(a, pThis);
	FUN_00675a9b(a, pThis, 10);
	FUN_006a3430(&pThis->unk0xf4);
	pThis->unk0x23c = pData->unk0x04;
	return &pThis->unk0x00;
}

// The medal, the best time and the bonus for a time.
// FUNCTION: ISLAND2 0x00676cf7
void FUN_00676cf7(float a)
{
	float limit = 2100.0f;
	int bestTime;
	int medal;
	int oldPlace;
	int bonus;
	int topScore;
	float time;

	if (a < g_unk0x008f9e28[0]) {
		FUN_004114b7(0x103, 3);
		FUN_00670ca9(&g_unk0x00975e44[12], 2);
		medal = 3;
	}
	else if (a < g_unk0x008f9e28[1]) {
		FUN_004114b7(0x103, 2);
		FUN_00670ca9(&g_unk0x00975e44[12], 4);
		medal = 2;
	}
	else if (a < g_unk0x008f9e28[2]) {
		FUN_004114b7(0x103, 1);
		FUN_00670ca9(&g_unk0x00975e44[12], 3);
		medal = 1;
	}
	else {
		FUN_004114b7(0x103, 0);
		medal = 0;
	}
	bestTime = FUN_00411495(119);
	if (bestTime > a) {
		FUN_004114b7(0x104, 1);
		FUN_004114b7(119, (int) a);
	}
	oldPlace = FUN_00411495(220);
	if (medal > oldPlace)
		FUN_004114b7(220, medal);
	time = a - limit;
	if (time < 0.0f)
		time = 0.0f;
	bonus = (int) time * 3;
	bonus = 10000 - bonus;
	if (bonus < 0)
		bonus = 0;
	g_unk0x05d4dd44 = bonus;
	topScore = FUN_00411495(30);
	if (bonus > topScore)
		FUN_004114b7(30, bonus);
}
