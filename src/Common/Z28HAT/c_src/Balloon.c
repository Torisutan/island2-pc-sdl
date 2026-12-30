#include <string.h>

#include "Collision.h"
#include "Common/Z28HAT/c_hdrs/Balloon.h"
#include "Common/Z28HAT/c_hdrs/GameLoop.h"
#include "Common/Z28HAT/c_hdrs/unk0055a600.h"
#include "Common/Z28HAT/c_hdrs/unk0055b6b0.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "SoundClass.h"
#include "unk0040a640.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00881810.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z28HAT\\c_src\\Balloon.c"

float g_unk0x008ce47c = 15.0f;
float g_unk0x008ce4a8 = 40.0f;
float g_unk0x008ce4ac = 0.0004f;
float g_unk0x008ce4b0 = 0.004f;
float g_unk0x008ce4b4 = 0.05235988f;
float g_unk0x008ce4b8 = 0.02f;
float g_unk0x008ce4bc = 0.02f;
struct sUnk0041af55 g_unk0x008cea00 = {FUN_0055fb74, FUN_0056063b, FUN_005608b1, FUN_00560655, FUN_005606b6, FUN_00560691};

// Puts the camera behind the balloon.
// FUNCTION: ISLAND2 0x0055f8c0
void FUN_0055f8c0(struct sUnk00401b8e* a)
{
	struct Vector3 wanted;
	struct sUnk00424c9c* pCam;
	struct Vector3 vOffset;
	struct Matrix4* pMatrix;

	vOffset.x = 0.0f;
	vOffset.y = 15.2f;
	vOffset.z = -16.0f;
	pMatrix = &a->unk0x0c;
	pCam = &g_unk0x009ccb18;
	pCam->unk0x0c.x = pMatrix->x;
	pCam->unk0x0c.z = pMatrix->z;
	pCam->unk0x0c.y = pMatrix->y + -16.0f;
	FUN_00422772(&wanted, pMatrix, &vOffset);
	pCam->unk0x00.x = wanted.x;
	pCam->unk0x00.y = wanted.y;
	pCam->unk0x00.z = wanted.z;
}

// Moves the camera behind the balloon.
// FUNCTION: ISLAND2 0x0055f96e
void FUN_0055f96e(struct sUnk00401b8e* a)
{
	struct Vector3 wanted;
	struct sUnk00424c9c* pCam;
	struct Vector3 vOffset;
	struct Matrix4* pMatrix;
	float factor;

	vOffset.x = 0.0f;
	vOffset.y = 15.2f;
	vOffset.z = -16.0f;
	pMatrix = &a->unk0x0c;
	pCam = &g_unk0x009ccb18;
	factor = 0.06f;
	pCam->unk0x0c.x = pMatrix->x;
	pCam->unk0x0c.z = pMatrix->z;
	pCam->unk0x0c.y = pMatrix->y + -16.0f;
	FUN_00422772(&wanted, pMatrix, &vOffset);
	pCam->unk0x00.x += (wanted.x - pCam->unk0x00.x) * factor;
	pCam->unk0x00.z += (wanted.z - pCam->unk0x00.z) * factor;
	pCam->unk0x00.y += (wanted.y - pCam->unk0x00.y) * factor * 0.125f;
}

// Counts seconds and minutes.
// FUNCTION: ISLAND2 0x0055fa57
void FUN_0055fa57(struct sUnk0055fa57* a)
{
	struct sUnk0055fa57* pThis = a;

	pThis->unk0x3c += PER_FRAME(1.0f);
	if (pThis->unk0x3c >= 30.0f) {
		pThis->unk0x3c = 0.0f;
		g_unk0x05d4d237++;
	}
	if (g_unk0x05d4d237 == 60) {
		g_unk0x05d4d237 = 0;
		g_unk0x05d4d225++;
	}
}

// FUNCTION: ISLAND2 0x0055fad2
void FUN_0055fad2(int a, struct Matrix4* b)
{
	int digit;
	int oldMode;

	digit = a;
	oldMode = FUN_0040a6a0();
	FUN_0040a640(0);
	g_unk0x00975e44[80].unk0x60 |= 2;
	FUN_00425b80(g_unk0x00975e44[80].unk0x04, 2, (void*) (intptr_t) (digit + 64), 0);
	FUN_0042b080(&g_unk0x00975e44[80], 0, b, &g_unk0x009ccb18);
	FUN_0040a640(oldMode);
}

// FUNCTION: ISLAND2 0x0055fb74
int FUN_0055fb74(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0055fa57* pThis = (struct sUnk0055fa57*) b;
	char ok;
	unsigned char noise;
	struct Vector3 dir;
	float xNew;
	float nextY;
	float z;
	char bForward;
	float lengthSq;
	struct sUnk00401b8e* bHit;
	struct Vector3 under;
	char side;
	int joyButtons;
	int joystickX;
	int joyUp;
	struct Vector3 winch;
	struct Vector3 position;
	float turnAngle = UNSET_FLOAT;
	unsigned char turn;
	struct Vector3 contact;
	char ready;
	struct Vector3 vNormal;

	ready = 0;
	dir.x = 0.0f;
	dir.y = 0.0f;
	dir.z = 0.0f;
	ok = 1;
	turn = 0;
	side = 0;
	bForward = 0;
	noise = 0;
	joyButtons = g_unk0x00975e88.unk0x00;
	joystickX = g_unk0x00975e88.unk0x04;
	joyUp = g_unk0x00975e88.unk0x08;
	FUN_0042a1a0(g_unk0x05d4d2c4);
	FUN_0042a1a0(g_unk0x05d4d2c8);
	COPY_POSITION(position, a);
	COPY_VECTOR(winch, g_unk0x00975e44[65].unk0x0c);
	if (g_unk0x05d4d24d) {
		if (pThis->unk0x80 <= 1.0f)
			pThis->unk0x80 += (float) (g_unk0x008a0850 * 0.01);
	}
	else if (g_unk0x05d4d230 > 0 && pThis->unk0x80 >= 0.0f)
		pThis->unk0x80 -= (float) (g_unk0x008a0850 * 0.01);
	FUN_00857f63(pThis->unk0x80);
	if (FUN_00411495(252)) {
		if (g_unk0x00975e7c & 1) {
			FUN_0042a1a0(g_unk0x05d4d290);
			noise = 1;
			turn = 1;
			side = -1;
			turnAngle = g_unk0x008ce4b4;
		}
		else if (g_unk0x00975e7c & 2) {
			FUN_0042a1a0(g_unk0x05d4d290);
			noise = 1;
			turn = 1;
			side = 1;
			turnAngle = g_unk0x008ce4b4;
		}
		else if (joystickX < -20) {
			FUN_0042a1a0(g_unk0x05d4d290);
			noise = 1;
			turn = 1;
			side = -1;
			turnAngle = -((joystickX * 32) * g_unk0x008ce4b4);
		}
		else if (joystickX > 20) {
			FUN_0042a1a0(g_unk0x05d4d290);
			noise = 1;
			turn = 1;
			side = 1;
			turnAngle = (joystickX * 32) * g_unk0x008ce4b4;
		}
		if (g_unk0x00975e7c & 4) {
			COPY_ROW(pThis->unk0x1c, a->unk0x0c, 2);
			FUN_0042a1a0(g_unk0x05d4d290);
			noise = 1;
			pThis->unk0x34 += PER_FRAME(g_unk0x008ce4ac);
			if (pThis->unk0x34 > g_unk0x008ce4b0)
				pThis->unk0x34 = g_unk0x008ce4b0;
			bForward = 1;
		}
		else if (g_unk0x00975e7c & 8) {
			FUN_0042a1a0(g_unk0x05d4d290);
			noise = 1;
			COPY_ROW(pThis->unk0x1c, a->unk0x0c, 2);
			pThis->unk0x34 -= PER_FRAME(g_unk0x008ce4ac);
			if (-g_unk0x008ce4b0 > pThis->unk0x34)
				pThis->unk0x34 = -g_unk0x008ce4b0;
			bForward = 1;
		}
		else if (joyUp < -20) {
			COPY_ROW(pThis->unk0x1c, a->unk0x0c, 2);
			pThis->unk0x34 += (-joyUp * 32) * g_unk0x008ce4ac;
			bForward = 1;
			noise = 1;
			if (pThis->unk0x34 > g_unk0x008ce4b0)
				pThis->unk0x34 = g_unk0x008ce4b0;
		}
		else if (joyUp > 20) {
			COPY_ROW(pThis->unk0x1c, a->unk0x0c, 2);
			pThis->unk0x34 += (-joyUp * 32) * g_unk0x008ce4ac;
			bForward = 1;
			noise = 1;
			if (-g_unk0x008ce4b0 > pThis->unk0x34)
				pThis->unk0x34 = -g_unk0x008ce4b0;
		}
		if (!noise)
			FUN_0042a1b0(g_unk0x05d4d290);
		if (bForward != 1)
			pThis->unk0x34 = SCALED(pThis->unk0x34, 1.0f - PER_FRAME(g_unk0x008ce4b8));
		if (turn) {
			struct Vector3 saved;

			saved.x = a->unk0x0c.x;
			saved.y = a->unk0x0c.y;
			saved.z = a->unk0x0c.z;
			a->unk0x0c.x = 0.0f;
			a->unk0x0c.y = 0.0f;
			a->unk0x0c.z = 0.0f;
			FUN_00422929(&a->unk0x0c, PER_FRAME(SCALED(side, turnAngle)));
			a->unk0x0c.x = saved.x;
			a->unk0x0c.y = saved.y;
			a->unk0x0c.z = saved.z;
		}
		g_unk0x05d4d208.x *= 1.0f - PER_FRAME(g_unk0x008ce4bc);
		g_unk0x05d4d208.y *= 1.0f - PER_FRAME(g_unk0x008ce4bc);
		g_unk0x05d4d208.z *= 1.0f - PER_FRAME(g_unk0x008ce4bc);
		pThis->unk0x1c.x *= 8.0f;
		pThis->unk0x1c.y *= 8.0f;
		pThis->unk0x1c.z *= 8.0f;
		pThis->unk0x1c.x *= PER_FRAME(pThis->unk0x34);
		pThis->unk0x1c.y *= PER_FRAME(pThis->unk0x34);
		pThis->unk0x1c.z *= PER_FRAME(pThis->unk0x34);
		FUN_00420610(0, 0, 0);
	}
	else {
		FUN_004114b7(250, 2);
		if (!pThis->unk0x7c) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC06", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
		}
		else if (pThis->unk0x7c == 2) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC09", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
		}
		else if (pThis->unk0x7c % 2 == 1) {
			FUN_00421c4d(g_unk0x05d4d250, "ADSGMC18", &g_unk0x05d4d1ec);
			FUN_0041dd01(g_unk0x05d4d1ec, -1);
		}
		if (pThis->unk0x38 > 0.0f) {
			pThis->unk0x38 -= PER_FRAME(1.0f);
			g_unk0x05d4d208.x += g_unk0x05d4d240.x;
			g_unk0x05d4d208.y += g_unk0x05d4d240.y;
			g_unk0x05d4d208.z += g_unk0x05d4d240.z;
		}
		else {
			pThis->unk0x38 = g_unk0x008ce47c;
			FUN_004114b7(252, 1);
			pThis->unk0x7c++;
			FUN_00420610(0, 0, 0);
		}
	}
	lengthSq = g_unk0x05d4d208.x * g_unk0x05d4d208.x + g_unk0x05d4d208.y * g_unk0x05d4d208.y + g_unk0x05d4d208.z * g_unk0x05d4d208.z;
	if (lengthSq > 2.56f) {
		FUN_00881810(&g_unk0x05d4d208);
		g_unk0x05d4d208.x *= 1.6f;
		g_unk0x05d4d208.y *= 1.6f;
		g_unk0x05d4d208.z *= 1.6f;
	}
	under.x = position.x;
	under.y = position.y - 12.8f;
	under.z = position.z;
	bHit = FUN_00428210(a, &under, &g_unk0x05d4d208, &vNormal, &contact, 1, 3.2f, 4.0f);
	if (!bHit)
		bHit = FUN_00428210(a, &position, &g_unk0x05d4d208, &vNormal, &contact, 1, 5.6f, 5.6f);
	if (bHit && strncmp((char*) bHit, "WNCH", 4)) {
		FUN_0042a1a0(g_unk0x05d4d28c);
		if (vNormal.x == 0.0f && vNormal.z == 0.0f) {
			vNormal.x = g_unk0x05d4d208.x * -0.5f;
			vNormal.y = g_unk0x05d4d208.y * -0.5f;
			vNormal.z = g_unk0x05d4d208.z * -0.5f;
		}
		vNormal.y = 0.0f;
		FUN_00881810(&vNormal);
		FUN_0088193e(&g_unk0x05d4d208, &g_unk0x05d4d208, &vNormal);
		xNew = position.x;
		z = position.z;
		FUN_004114b7(252, 1);
		pThis->unk0x38 = g_unk0x008ce47c;
	}
	g_unk0x05d4d208.x += pThis->unk0x1c.x;
	g_unk0x05d4d208.y += pThis->unk0x1c.y;
	g_unk0x05d4d208.z += pThis->unk0x1c.z;
	xNew = PER_FRAME(g_unk0x05d4d208.x) + position.x;
	z = PER_FRAME(g_unk0x05d4d208.z) + position.z;
	nextY = position.y;
	a->unk0x0c.y = nextY;
	a->unk0x0c.x = xNew;
	a->unk0x0c.z = z;
	FUN_0055f96e(a);
	return 1;
}

// FUNCTION: ISLAND2 0x0056063b
int FUN_0056063b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055fa57* pThis = (struct sUnk0055fa57*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00560655
int FUN_00560655(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0055fa57* pThis = (struct sUnk0055fa57*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00560691
int FUN_00560691(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0055fa57* pThis = (struct sUnk0055fa57*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk0055fa57, unk0x18);
}

// FUNCTION: ISLAND2 0x005606b6
int FUN_005606b6(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0055fa57* pThis = (struct sUnk0055fa57*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk0055fa57, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x005606ef
struct sUnk0041abfe* FUN_005606ef(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0055fa57* pThis;
	struct Vector3 pos;

	if (!c) {
		pThis = (struct sUnk0055fa57*) FUN_0041c028(sizeof(struct sUnk0055fa57), 1, FILE_NAME, 757);
		pThis->unk0x00.unk0x04 = &g_unk0x008cea00;
	}
	else
		pThis = (struct sUnk0055fa57*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	COPY_VECTOR(pos, g_unk0x00975e44[6].unk0x0c);
	pos.y += g_unk0x008ce4a8;
	COPY_VECTOR(a->unk0x0c, pos);
	FUN_0042b150(&g_unk0x00975e44[150], 255, 2);
	a->unk0x50 += PI;
	FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	g_unk0x05d4d208.x = 0.0f;
	g_unk0x05d4d208.y = 0.0f;
	g_unk0x05d4d208.z = 0.0f;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x38 = g_unk0x008ce47c;
	COPY_ROW(pThis->unk0x1c, a->unk0x0c, 2);
	FUN_004114b7(252, 1);
	pThis->unk0x7c = 0;
	pThis->unk0x3c = 0.0f;
	pThis->unk0x80 = 1.0f;
	FUN_0055f8c0(a);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005608b1
int FUN_005608b1(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0055fa57* pThis = (struct sUnk0055fa57*) b;

	FUN_0042a1b0(g_unk0x05d4d2c4);
	FUN_0042a1b0(g_unk0x05d4d2c8);
	FUN_0041c050(b);
	return 1;
}
