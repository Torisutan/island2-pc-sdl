#include <math.h>
#include <stdio.h>
#include <string.h>

#include "DrawHUD.h"
#include "F_CurveMgr.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "maths.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "Track.h"
#include "unk00401a20.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00881b60.h"
#include "unk008825b0.h"

#include "Common/Z15SSH/c_hdrs/Walk.h"
#include "Common/Z15SSH/c_hdrs/unk0075b030.h"
#include "Common/Z15SSH/c_hdrs/unk0075e040.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z15SSH\\c_src\\Walk.c"
// What FUN_00881b65 returns where there is no ground.
#define NO_GROUND -1.0e38f

float g_unk0x00919230 = 16.0f;
float g_unk0x00919234 = 32.0f;
float g_unk0x00919238 = 5.0f;
int g_unk0x00919240 = 3;
int g_unk0x00919248 = 1;
struct sUnk0041af55 g_unk0x00919250 = {FUN_0075c7e6, FUN_0075d72d, FUN_0075de3e, FUN_0075d747, FUN_0075d928, FUN_0075d903};
float g_unk0x05d508b8;
float g_unk0x05d508bc;
int g_unk0x05d508c0;
int g_unk0x05d50904;
int g_unk0x05d50908;
int g_unk0x05d5090c;
int g_unk0x05d50910[3];
int g_unk0x05d5091c;
int g_unk0x05d50920;

// Moves the three carts behind.
// Unused space: 4 bytes, here temp.
// FUNCTION: ISLAND2 0x0075b430
void FUN_0075b430(struct sUnk0075c7e6* a, struct sUnk00401b8e* b)
{
	struct Vector3 pos;
	int n;
	struct Vector3 outVec;
	struct sUnk00401b8e* pAct = &g_unk0x00975e44[23];
	int oldHeight;
	float temp;
	struct Vector3 vec;
	struct Matrix4 mat;

	if (b->unk0x0c.z >= 3750.0f && b->unk0x0c.z < 5020.0f) {
		COPY_POSITION(pos, pAct);
		FUN_00429ff0(g_unk0x05d50930, &pos.x);
		if (b->unk0x0c.z < 5020.0f) {
			for (n = 0; n < 3; n++) {
				oldHeight = (int) pAct->unk0x0c.y;
				FUN_00882a30(pAct, g_unk0x05d50908);
				FUN_00421f40(&mat, 0.0f, pAct->unk0x50, 0.0f);
				outVec.x = 0.0f;
				outVec.y = 0.0f;
				outVec.z = 8.0f;
				FUN_004227e6(&vec, &mat, &outVec);
				vec.x *= a->unk0x34;
				vec.z *= a->unk0x34;
				pAct->unk0x0c.x += PER_FRAME(vec.x * 8.0f * 0.2f);
				pAct->unk0x0c.z += PER_FRAME(vec.z * 8.0f * 0.2f);
				vec.y = FUN_00881b65(&pAct->unk0x0c.position, 4.0f, &b->unk0x64);
				if (vec.y == NO_GROUND)
					vec.y = (float) oldHeight;
				pAct->unk0x0c.y = vec.y;
				pAct++;
			}
		}
	}
	else
		FUN_0042a0b0(g_unk0x05d50930);
}

// Moves the three snakes.
// Unproven: the unused locals, and the empty branch.
// FUNCTION: ISLAND2 0x0075b600
void FUN_0075b600(struct sUnk0075c7e6* a, struct sUnk00401b8e* b)
{
	float xOffset;
	int left;
	int animDone;
	struct Vector3 pos;
	int timer;
	int n;
	int num;
	int sound;
	struct Vector3 outVec;
	int rnd;
	struct sUnk00401b8e* pAct;
	unsigned int oldHeight;
	float temp;
	float direction;
	struct Vector3 vec;
	int delay;
	int tmp;
	struct Matrix4 mat;

	num = b->unk0x64 >> 16;
	num /= 100;
	num = 10 - num;
	if (num < 0)
		num = 1;
	delay = num * 3;
	pAct = &g_unk0x00975e44[4];
	for (n = 0; n < 3; n++) {
		COPY_POSITION(pos, pAct);
		oldHeight = (int) pAct->unk0x0c.y;
		if (a->unk0x4c[n] == 0.0f) {
			if (a->unk0x58[n] == 1) {
				FUN_00882a30(pAct, g_unk0x05d50910[n]);
				FUN_00421f40(&mat, 0.0f, pAct->unk0x50, 0.0f);
				outVec.x = 0.0f;
				outVec.y = 0.0f;
				outVec.z = 8.0f;
				FUN_004227e6(&vec, &pAct->unk0x0c, &outVec);
				vec.x *= a->unk0x34 + 0.1f;
				vec.z *= a->unk0x34 + 0.1f;
				pAct->unk0x0c.x += PER_FRAME(vec.x * 8.0f * 0.2f);
				pAct->unk0x0c.z += PER_FRAME(vec.z * 8.0f * 0.2f);
			}
			if (a->unk0x58[n] == 3) {
				if (n == 0)
					xOffset = 0.0f;
				else if (n == 1)
					xOffset = -2.4f;
				else
					xOffset = 2.4f;
				vec.x = b->unk0x0c.x - pAct->unk0x0c.x + xOffset;
				vec.z = b->unk0x0c.z - pAct->unk0x0c.z;
				direction = atan2(vec.x, vec.z);
				if (direction > PI)
					direction -= 2 * PI;
				pAct->unk0x50 = direction;
				FUN_004221e4(&pAct->unk0x0c, 0.0f, direction, 0.0f, pAct->unk0x0c.x, pAct->unk0x0c.y, pAct->unk0x0c.z);
				left = (int) (42.0f - FUN_0042333f(pAct->unk0x08));
				if (left == 0)
					left = 1;
				vec.x /= left;
				vec.z /= left;
				pAct->unk0x0c.x += vec.x;
				pAct->unk0x0c.z += vec.z;
			}
		}
		vec.y = FUN_00881b65(&pAct->unk0x0c.position, 8.0f, &pAct->unk0x64);
		if (vec.y == NO_GROUND)
			vec.y = (float) oldHeight;
		pAct->unk0x0c.y = vec.y;
		switch (a->unk0x58[n]) {
		default:
			pAct->unk0x60 &= ~2;
			if (!FUN_00882640(b, 1000) && g_unk0x00975e44[22].unk0x0c.z < 7000.0f) {
				a->unk0x4c[n] += PER_FRAME(1.0f);
				if (delay < a->unk0x4c[n]) {
					a->unk0x4c[n] = 0.0f;
					a->unk0x58[n] = 1;
					FUN_004232a3(pAct->unk0x08, 3, (float) (int) FUN_004209ae(10.0f));
				}
			}
			break;
		case 1:
			pAct->unk0x60 |= 2;
			FUN_0042336a(pAct->unk0x08, 1.0f);
			FUN_00429ff0(g_unk0x05d5094c, &pos.x);
			if (b->unk0x0c.z - pAct->unk0x0c.z < 24.0f) {
				FUN_004232a3(pAct->unk0x08, 2, 0.0f);
				a->unk0x558[n].x = pAct->unk0x0c.x;
				a->unk0x558[n].y = pAct->unk0x0c.y;
				a->unk0x558[n].z = pAct->unk0x0c.z;
				FUN_0042a0b0(g_unk0x05d5094c);
				FUN_00429ff0(g_unk0x05d50958, &pos.x);
				a->unk0x58[n] = 3;
				a->unk0x4c[n] = 0.0f;
			}
			break;
		case 2:
			animDone = FUN_0042336a(pAct->unk0x08, 1.0f);
			if (animDone == 0) {
			}
			else {
				a->unk0x4c[n] = 0.0f;
				a->unk0x58[n] = 0;
				pAct->unk0x60 &= ~2;
			}
			break;
		case 3:
			animDone = FUN_0042336a(pAct->unk0x08, 1.0f);
			if (animDone == 0)
				break;
			if (a->unk0x4c[n] == 0.0f && a->unk0x48 > 0) {
				FUN_00429ff0(g_unk0x05d50934, &pos.x);
				a->unk0x48--;
				rnd = (int) FUN_004209ae((float) FUN_0041df61()) % 13;
				switch (rnd) {
				case 0:
					FUN_00421c4d(g_unk0x05d508a4, "JOHNA", &sound);
					FUN_0041dd01(sound, -1);
					break;
				case 1:
					FUN_00421c4d(g_unk0x05d508a4, "JOHNC", &sound);
					FUN_0041dd01(sound, -1);
					break;
				case 2:
					FUN_00421c4d(g_unk0x05d508a4, "ADSGSS10", &sound);
					FUN_0041dd01(sound, -1);
					break;
				}
			}
			pAct->unk0x0c.x = a->unk0x558[n].x;
			pAct->unk0x0c.y = a->unk0x558[n].y;
			pAct->unk0x0c.z = a->unk0x558[n].z;
			a->unk0x4c[n] = 0.0f;
			a->unk0x58[n] = 0;
			pAct->unk0x60 &= ~2;
			break;
		}
		pAct++;
	}
}

// Draws the sight.
// FUNCTION: ISLAND2 0x0075bd4c
void FUN_0075bd4c(struct sUnk0075c7e6* a, struct sUnk00401b8e* b)
{
	struct sUnk00424245 box;
	struct sUnk0040e260 colour;
	int x;
	int bpp;
	float angle;
	int tmp;
	int scrH;
	int width;
	int yPos;

	FUN_0041df20(&width, &scrH, &tmp, &bpp);
	g_unk0x05d508b8 = (float) (width / 2);
	g_unk0x05d508bc = (float) (scrH / 4);
	x = (int) g_unk0x05d508b8;
	angle = b->unk0x4c;
	if (angle < -PI)
		angle += 2 * PI;
	yPos = (int) (g_unk0x05d508bc - scrH * angle / g_unk0x00919240);
	x = (int) (x + width * a->unk0x28 / 3.0f);
	yPos = (int) (yPos - scrH * a->unk0x2c / g_unk0x00919240);
	if (yPos < 0)
		yPos = 0;
	if (x < 32)
		x = 32;
	if (x > width - 32)
		x = width - 32;
	colour.unk0x00 = g_unk0x05d3fde0.unk0x00;
	colour.unk0x04 = 0;
	box.unk0x00 = x - 32;
	box.unk0x04 = yPos - 32;
	box.unk0x08 = x + 32;
	box.unk0x0c = yPos + 32;
	FUN_00423e67(&box, -1, &colour);
}

// Moves the shots and finds what they hit.
// Unused space: 12 bytes, here timer, temp and tmp.
// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x0075beae
void FUN_0075beae(struct sUnk0075c7e6* a)
{
	struct Vector3 snakePos;
	struct Vector3 gunPos;
	struct Vector3 pos;
	int timer;
	int i;
	struct sUnk0075beae* pShot;
	int temp;
	int x;
	int speech;
	int pick;
	struct sUnk00401b8e* act;
	struct Vector3 tmpVec;
	int hitDist;
	int tmp;
	int dist;

	pShot = a->unk0x64;
	for (i = 0; i < 15; i++) {
		if (pShot->unk0x50 == 1) {
			if (pShot->unk0x4c + 500 < a->unk0x57c)
				pShot->unk0x50 = 0;
			else {
				pShot->unk0x00.x += PER_FRAME(pShot->unk0x40.x * 1.0f);
				pShot->unk0x00.y += PER_FRAME(pShot->unk0x40.y * 1.0f);
				pShot->unk0x00.z += PER_FRAME(pShot->unk0x40.z * 1.0f);
			}
			act = &g_unk0x00975e44[4];
			for (x = 0; x < 3; x++) {
				COPY_POSITION(pos, act);
				if (a->unk0x58[x] == 1 || a->unk0x58[x] == 3) {
					snakePos.x = act->unk0x0c.x;
					snakePos.y = act->unk0x0c.y;
					snakePos.z = act->unk0x0c.z;
					gunPos.x = pShot->unk0x00.x;
					gunPos.y = pShot->unk0x00.y;
					gunPos.z = pShot->unk0x00.z;
					tmpVec.x = snakePos.x - gunPos.x;
					tmpVec.y = snakePos.y - gunPos.y;
					tmpVec.z = snakePos.z - gunPos.z;
					dist = (int) (tmpVec.x * tmpVec.x + tmpVec.y * tmpVec.y + tmpVec.z * tmpVec.z);
					hitDist = 40;
					if (dist < hitDist) {
						pick = (int) FUN_004209ae((float) FUN_0041df61()) % 15;
						switch (pick) {
						case 0:
							FUN_00421c4d(g_unk0x05d508a4, "PEPPA", &speech);
							FUN_0041dd01(speech, -1);
							break;
						case 1:
							FUN_00421c4d(g_unk0x05d508a4, "PIPPC", &speech);
							FUN_0041dd01(speech, -1);
							break;
						case 2:
							FUN_00421c4d(g_unk0x05d508a4, "ADSGSS13", &speech);
							FUN_0041dd01(speech, -1);
							break;
						}
						a->unk0x40 += 50;
						FUN_0042a0b0(g_unk0x05d50924);
						FUN_00429ff0(g_unk0x05d50924, &pos.x);
						pShot->unk0x50 = 0;
						if (a->unk0x58[x] == 1) {
							a->unk0x58[x] = 2;
							FUN_004232a3(act->unk0x08, 1, 0.0f);
						}
						else
							a->unk0x4c[x] = 1.0f;
					}
				}
				act++;
			}
		}
		pShot++;
	}
	a->unk0x57c += PER_FRAME(8.0f);
	if (a->unk0x580 != 0.0f) {
		a->unk0x580 += PER_FRAME(1.0f);
		if (a->unk0x580 > 6.0f)
			a->unk0x580 = 0.0f;
	}
}

// Fires a shot.
// FUNCTION: ISLAND2 0x0075c23f
void FUN_0075c23f(struct sUnk00401b8e* a, struct sUnk0075c7e6* b)
{
	struct Vector3 inVec;
	struct sUnk0075beae* shots;
	int n;
	struct Matrix4* newMat;
	struct Vector3 pos;
	struct Matrix4 matrix;
	struct Vector3 vec;
	struct Matrix4* cartMat;

	shots = b->unk0x64;
	cartMat = &a->unk0x0c;
	newMat = FUN_00425a00(a->unk0x04, 4);
	if (b->unk0x580 != 0.0f)
		return;
	for (n = 0; n < 15; n++) {
		if (!shots->unk0x50) {
			shots->unk0x50 = 1;
			FUN_0042a1b0(g_unk0x05d50960);
			FUN_0042a1a0(g_unk0x05d50960);
			b->unk0x580 += 1.0f;
			FUN_004225e5(&matrix, cartMat, newMat);
			pos.x = a->unk0x0c.x + newMat->x;
			pos.y = a->unk0x0c.y + newMat->y;
			pos.z = a->unk0x0c.z + newMat->z;
			FUN_00422c0b(&shots->unk0x00, &matrix);
			shots->unk0x00.x = pos.x;
			shots->unk0x00.y = pos.y;
			shots->unk0x00.z = pos.z;
			inVec.x = 0.0f;
			inVec.y = 0.0f;
			inVec.z = -1.568f;
			FUN_004227e6(&vec, &matrix, &inVec);
			shots->unk0x40.x = vec.x;
			shots->unk0x40.y = vec.y;
			shots->unk0x40.z = vec.z;
			shots->unk0x4c = (unsigned int) b->unk0x57c;
			n = 15;
		}
		else
			shots++;
	}
}

// FUNCTION: ISLAND2 0x0075c3e8
void FUN_0075c3e8(struct sUnk0075c7e6* a)
{
	g_unk0x05d508c0 = a->unk0x40;
	g_unk0x05d5091c = a->unk0x48;
}

// Shows the points and what is left.
// FUNCTION: ISLAND2 0x0075c404
void FUN_0075c404()
{
	g_unk0x05d3fde0.unk0x28.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x28.unk0x04 = -1;
	sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%d", g_unk0x05d508c0);
	sprintf(g_unk0x05d3fde0.unk0x30.unk0x04, "x%d", g_unk0x05d5091c);
	FUN_00445ecf();
}

// Plays the sounds of the ride.
// Unused space: 12 bytes, here shotPos.
// FUNCTION: ISLAND2 0x0075c45a
void FUN_0075c45a(struct sUnk0075c7e6* a, float b, float c)
{
	int maxPitch;
	int pitch;
	int minRate;
	struct Vector3 shotPos;
	int trackRange;
	int rateRange;
	float ratio;
	float delta;
	struct Vector3 soundPos;
	int max2;
	int baseFreq;
	int freq;
	int volume;

	baseFreq = 31360;
	maxPitch = 63700;
	rateRange = 32340;
	minRate = 24500;
	max2 = 38416;
	trackRange = 13916;
	COPY_POSITION(soundPos, &g_unk0x00975e44[37]);
	FUN_00429ff0(g_unk0x05d50950, &soundPos.x);
	FUN_0042a1a0(g_unk0x05d50938);
	ratio = (b + DEGREES(10)) / DEGREES(20);
	pitch = (int) (baseFreq + rateRange * ratio);
	if (pitch < baseFreq)
		pitch = baseFreq;
	else if (pitch > maxPitch)
		pitch = maxPitch;
	FUN_0042a200(g_unk0x05d5093c, pitch);
	FUN_0042a1a0(g_unk0x05d5093c);
	freq = (int) (max2 - trackRange * ratio);
	volume = (int) (80.0f - ratio * 80.0f);
	FUN_0042a1c0(g_unk0x05d50940, volume);
	FUN_0042a200(g_unk0x05d50940, pitch);
	FUN_0042a1a0(g_unk0x05d50940);
	delta = FABS(a->unk0x30 - FABS(c));
	if (FABS(delta) > 0.1)
		FUN_0042a1a0(g_unk0x05d50964);
	else if (FABS(delta) > 0.06)
		FUN_0042a1a0(g_unk0x05d50944);
	a->unk0x30 = FABS(c);
	if (g_unk0x00975e44[22].unk0x0c.z > 4402.0f && a->unk0x598 == 0) {
		FUN_0042a1a0(g_unk0x05d50954);
		a->unk0x598 = 1;
	}
	if (g_unk0x00975e44[22].unk0x0c.z > 4813.0f && a->unk0x598 == 1) {
		FUN_0042a1a0(g_unk0x05d50954);
		a->unk0x598 = 2;
	}
	if (g_unk0x00975e44[22].unk0x0c.z > 6166.0f && a->unk0x598 == 2) {
		FUN_0042a1a0(g_unk0x05d50948);
		a->unk0x598 = 3;
	}
	if (g_unk0x00975e44[22].unk0x0c.z > 6276.0f && a->unk0x598 == 3) {
		FUN_0042a1b0(g_unk0x05d50948);
		a->unk0x598 = 4;
	}
	if (g_unk0x00975e44[22].unk0x0c.z > 6320.0f && a->unk0x598 == 4) {
		FUN_0042a1a0(g_unk0x05d50948);
		a->unk0x598 = 5;
	}
	if (g_unk0x00975e44[22].unk0x0c.z > 6407.0f && a->unk0x598 == 5) {
		FUN_0042a1b0(g_unk0x05d50948);
		a->unk0x598 = 6;
	}
}

// The ride: the cart follows its track, the player aims and fires.
// Unused space: 36 bytes, here newY, curY, temp, percent, posY and tmp.
// FUNCTION: ISLAND2 0x0075c7e6
int FUN_0075c7e6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0075c7e6* pThis = (struct sUnk0075c7e6*) b;
	int newY;
	struct Vector3 inVec;
	unsigned char moving;
	struct Matrix4* seatMat;
	struct Vector3 outVec;
	struct Matrix4 matrix;
	int allDone;
	int curY;
	struct Vector3 lookPos;
	float yaw;
	int i;
	struct Matrix4* wheel;
	float frame;
	int temp;
	struct Vector3 tempVec;
	int percent;
	float steer;
	int posY[4];
	struct Vector3 vec;
	int floorY;
	struct sUnk00424c9c* camera = &g_unk0x009ccb18;
	struct Matrix4* gunMat;
	struct Vector3 newPos;
	struct Vector3 tmpVec;
	float count;
	int tmp;
	struct Matrix4 mat;

	moving = 0;
	FUN_004299c0(pThis->unk0x588, 2, 1, 1);
	FUN_004299c0(pThis->unk0x58c, 2, 1, 1);
	for (i = 0; i < 4; i++) {
		wheel = FUN_00425a00(a->unk0x04, i);
		pThis->unk0x24 += DEGREES(3) * pThis->unk0x34;
		FUN_004221e4(wheel, pThis->unk0x24, 0.0f, 0.0f, wheel->x, wheel->y, wheel->z);
	}
	tmpVec.x = 0.0f;
	tmpVec.y = 0.0f;
	tmpVec.z = 0.0f;
	if (FUN_00882640(a, 1000) || a->unk0x0c.z > 7000.0f) {
		FUN_0042a200(g_unk0x05d50940, 31360);
		pThis->unk0x34 -= PER_FRAME(0.005f);
		if (pThis->unk0x34 < 0.0f)
			pThis->unk0x34 = 0.0f;
		if (pThis->unk0x34 <= 0.0f) {
			FUN_0042a1b0(g_unk0x05d50940);
			allDone = 1;
			for (i = 0; i < 3; i++) {
				if (pThis->unk0x58[i])
					allDone = 0;
			}
			if (allDone == 1) {
				if (pThis->unk0x48 == 0) {
					g_unk0x05d508ac = pThis->unk0x40;
					g_unk0x05d508b0 = pThis->unk0x48;
					g_unk0x05d50920 = g_unk0x05d508b0 * 150 + g_unk0x05d508ac;
					g_unk0x05d508b4 = 1;
				}
				else {
					g_unk0x05d508ac = pThis->unk0x40;
					g_unk0x05d508b0 = pThis->unk0x48;
					g_unk0x05d50920 = g_unk0x05d508b0 * 250 + g_unk0x05d508ac;
					if (g_unk0x05d50920 > 10000)
						g_unk0x05d50920 = 10000;
					if (g_unk0x05d508b0 > 17)
						g_unk0x05d508b4 = 5;
					else if (g_unk0x05d508b0 > 11)
						g_unk0x05d508b4 = 4;
					else
						g_unk0x05d508b4 = 3;
				}
			}
			else
				g_unk0x05d508b4 = 0;
		}
		else
			g_unk0x05d508b4 = 0;
	}
	else {
		FUN_0075c45a(pThis, a->unk0x4c, a->unk0x50);
		if (pThis->unk0x34 < pThis->unk0x3c)
			pThis->unk0x34 += PER_FRAME(0.005f);
		else
			pThis->unk0x34 = pThis->unk0x3c;
	}
	if (g_unk0x00975e7c & 1) {
		pThis->unk0x28 -= PER_FRAME(DEGREES(2));
		FUN_0042a1a0(g_unk0x05d5092c);
		moving = 1;
	}
	if (g_unk0x00975e7c & 2) {
		pThis->unk0x28 += PER_FRAME(DEGREES(2));
		FUN_0042a1a0(g_unk0x05d5092c);
		moving = 1;
	}
	if (g_unk0x00975e7c & 8) {
		pThis->unk0x2c -= PER_FRAME(DEGREES(2));
		FUN_0042a1b0(g_unk0x05d5092c);
		FUN_0042a1a0(g_unk0x05d50928);
		moving = 1;
	}
	if (g_unk0x00975e7c & 4) {
		pThis->unk0x2c += PER_FRAME(DEGREES(2));
		FUN_0042a1b0(g_unk0x05d5092c);
		FUN_0042a1a0(g_unk0x05d50928);
		moving = 1;
	}
	if (!moving) {
		FUN_0042a1b0(g_unk0x05d5092c);
		FUN_0042a1b0(g_unk0x05d50928);
	}
	if (pThis->unk0x2c < DEGREES(-30))
		pThis->unk0x2c = DEGREES(-30);
	if (pThis->unk0x2c > DEGREES(25))
		pThis->unk0x2c = DEGREES(25);
	if (pThis->unk0x28 < DEGREES(-60))
		pThis->unk0x28 = DEGREES(-60);
	if (pThis->unk0x28 > DEGREES(60))
		pThis->unk0x28 = DEGREES(60);
	FUN_0075b600(pThis, a);
	FUN_0075c3e8(pThis);
	gunMat = FUN_00425a00(a->unk0x04, 4);
	FUN_004221e4(gunMat, pThis->unk0x2c, pThis->unk0x28, 0.0f, gunMat->x, gunMat->y, gunMat->z);
	if (g_unk0x00975e80 & 0x80)
		FUN_0075c23f(a, pThis);
	FUN_0075beae(pThis);
	FUN_00882a30(a, g_unk0x05d50904);
	FUN_0075b430(pThis, a);
	pThis->unk0x18 = a->unk0x50;
	FUN_00421f40(&mat, 0.0f, pThis->unk0x18, 0.0f);
	tempVec.x = tempVec.y = 0.0f;
	tempVec.z = 8.0f;
	FUN_004227e6(&tmpVec, &mat, &tempVec);
	tmpVec.x *= pThis->unk0x34;
	tmpVec.z *= pThis->unk0x34;
	a->unk0x0c.x += PER_FRAME(tmpVec.x * 8.0f * 0.2f);
	a->unk0x0c.z += PER_FRAME(tmpVec.z * 8.0f * 0.2f);
	outVec.x = outVec.z = 0.0f;
	outVec.y = -150.0f;
	newPos.x = a->unk0x0c.x;
	newPos.z = a->unk0x0c.z;
	newPos.y = a->unk0x0c.y + 15.0f;
	floorY = (int) newPos.y;
	newPos.y = FUN_00881b65(&newPos, 2.0f, &a->unk0x64);
	if (newPos.y == NO_GROUND) {
		newPos.y = a->unk0x0c.y;
		newPos.y = FUN_00881b65(&newPos, 80.0f, &a->unk0x64);
		if (newPos.y == NO_GROUND)
			newPos.y = a->unk0x0c.y;
	}
	if (newPos.y - a->unk0x0c.y > 0.8f) {
		newPos.x = a->unk0x0c.x;
		newPos.z = a->unk0x0c.z;
		newPos.y = a->unk0x0c.y;
		newPos.y = FUN_00881b65(&newPos, 2.0f, &a->unk0x64);
		if (newPos.y == NO_GROUND) {
			newPos.y = a->unk0x0c.y;
			newPos.y = FUN_00881b65(&newPos, 80.0f, &a->unk0x64);
			if (newPos.y == NO_GROUND)
				newPos.y = a->unk0x0c.y;
		}
	}
	a->unk0x0c.y = newPos.y;
	yaw = pThis->unk0x18;
	if (pThis->unk0x1c != yaw) {
		pThis->unk0x20 = yaw - pThis->unk0x1c;
		pThis->unk0x20 /= 8.0f;
	}
	pThis->unk0x1c += pThis->unk0x20;
	FUN_00421f40(&mat, 0.0f, pThis->unk0x1c, 0.0f);
	camera->unk0x0c.x = g_unk0x009ccb08->x;
	camera->unk0x0c.y = g_unk0x009ccb08->y;
	camera->unk0x0c.z = g_unk0x009ccb08->z;
	tempVec.x = 0.0f;
	tempVec.y = 0.0f;
	tempVec.z = g_unk0x00919230;
	FUN_004227e6(&vec, &mat, &tempVec);
	camera->unk0x0c.x -= vec.x;
	camera->unk0x0c.z -= vec.z;
	tempVec.x = 0.0f;
	tempVec.y = 0.0f;
	tempVec.z = g_unk0x00919234;
	FUN_004227e6(&vec, &mat, &tempVec);
	camera->unk0x00.x = vec.x + camera->unk0x0c.x;
	camera->unk0x00.y = g_unk0x00919238 + camera->unk0x0c.y;
	camera->unk0x00.z = vec.z + camera->unk0x0c.z;
	FUN_0041b76c(camera, newPos.y, 0);
	count = FUN_00881b65(&camera->unk0x00, 2.0f, &g_unk0x009ccb0c) + 4.0f;
	if (count > camera->unk0x00.y)
		camera->unk0x00.y = count;
	camera->unk0x00.y += 6.0f;
	FUN_00424c9c(&matrix, camera);
	FUN_00422c0b(&g_unk0x00975e44[3].unk0x0c, &a->unk0x0c);
	seatMat = FUN_00425a00(a->unk0x04, 6);
	COPY_VECTOR(inVec, *seatMat);
	FUN_00422772(&lookPos, &a->unk0x0c, &inVec);
	COPY_VECTOR(g_unk0x00975e44[3].unk0x0c, lookPos);
	FUN_00422c0b(&g_unk0x00975e44[2].unk0x0c, &a->unk0x0c);
	seatMat = FUN_00425a00(a->unk0x04, 5);
	COPY_VECTOR(inVec, *seatMat);
	FUN_00422772(&lookPos, &a->unk0x0c, &inVec);
	COPY_VECTOR(g_unk0x00975e44[2].unk0x0c, lookPos);
	if (pThis->unk0x584) {
		if (FUN_0042333f(g_unk0x00975e44[2].unk0x08) < 18.0f)
			FUN_0042336a(g_unk0x00975e44[2].unk0x08, 1.0f);
		else {
			pThis->unk0x584 = 0;
			FUN_004232a3(g_unk0x00975e44[2].unk0x08, 3, 0.0f);
		}
	}
	steer = (a->unk0x50 - pThis->unk0x1c) * 4.0f;
	if (steer < -1.0f)
		steer = -1.0f;
	if (steer > 1.0f)
		steer = 1.0f;
	if (steer < -0.6 || steer > 0.6)
		pThis->unk0x584 = 1;
	frame = (FUN_00423353(g_unk0x00975e44[3].unk0x08) - 1.0f) * 0.5f;
	frame = frame * steer + frame;
	FUN_0042324d(g_unk0x00975e44[3].unk0x08, frame);
	FUN_00422c0b(&g_unk0x00975e44[9].unk0x0c, &g_unk0x00975e44[23].unk0x0c);
	seatMat = FUN_00425a00(g_unk0x00975e44[23].unk0x04, 5);
	COPY_VECTOR(inVec, *seatMat);
	FUN_00422772(&lookPos, &g_unk0x00975e44[23].unk0x0c, &inVec);
	COPY_VECTOR(g_unk0x00975e44[9].unk0x0c, lookPos);
	FUN_0042336a(g_unk0x00975e44[9].unk0x08, 1.0f);
	FUN_00422c0b(&g_unk0x00975e44[8].unk0x0c, &g_unk0x00975e44[24].unk0x0c);
	seatMat = FUN_00425a00(g_unk0x00975e44[24].unk0x04, 5);
	COPY_VECTOR(inVec, *seatMat);
	FUN_00422772(&lookPos, &g_unk0x00975e44[24].unk0x0c, &inVec);
	COPY_VECTOR(g_unk0x00975e44[8].unk0x0c, lookPos);
	FUN_0042336a(g_unk0x00975e44[8].unk0x08, 1.0f);
	FUN_00422c0b(&g_unk0x00975e44[7].unk0x0c, &g_unk0x00975e44[25].unk0x0c);
	seatMat = FUN_00425a00(g_unk0x00975e44[25].unk0x04, 5);
	COPY_VECTOR(inVec, *seatMat);
	FUN_00422772(&lookPos, &g_unk0x00975e44[25].unk0x0c, &inVec);
	COPY_VECTOR(g_unk0x00975e44[7].unk0x0c, lookPos);
	FUN_0042336a(g_unk0x00975e44[7].unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x0075d72d
int FUN_0075d72d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0075c7e6* pThis = (struct sUnk0075c7e6*) b;

	return 1;
}

// Evidence: the loop over all actors is in the code, and nothing is in it.
// FUNCTION: ISLAND2 0x0075d747
int FUN_0075d747(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct Matrix4 oldMat;
	struct sUnk0075c7e6* pThis = (struct sUnk0075c7e6*) b;
	unsigned int j;
	int i;
	struct sUnk0075beae* pShot;
	struct Matrix4 mat;

	pShot = pThis->unk0x64;
	for (j = 0; j < (unsigned int) g_unk0x00975e40; j++) {
	}
	FUN_0042b080(a, 0, c, d);
	for (i = 0; i < 15; i++) {
		if (pShot->unk0x50 == 1) {
			FUN_00424d5c(&mat, c, &pShot->unk0x00, (struct Matrix4*) &d->unk0x0c);
			struct Matrix4 scale = {
				{{{1.5f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.5f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.5f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}}
			};
			FUN_004225e5(&oldMat, &pShot->unk0x00, &scale);
			FUN_00426140(pThis->unk0x550, &oldMat, pThis->unk0x554, 0);
		}
		pShot++;
	}
	FUN_0075bd4c(pThis, a);
	return 1;
}

static const struct FilePart saved0075c7e6[] = {
	FILE_PART(0x18, struct sUnk0075c7e6, unk0x18),
	FILE_POINTER(0x550, struct sUnk0075c7e6, unk0x550),
	FILE_POINTER(0x554, struct sUnk0075c7e6, unk0x554)
};

// FUNCTION: ISLAND2 0x0075d903
int FUN_0075d903(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0075c7e6* pThis = (struct sUnk0075c7e6*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x59c, saved0075c7e6, PART_COUNT(saved0075c7e6));
}

// FUNCTION: ISLAND2 0x0075d928
int FUN_0075d928(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0075c7e6* pThis = (struct sUnk0075c7e6*) a;

	LoadLayout(pThis, b, 0x59c, saved0075c7e6, PART_COUNT(saved0075c7e6));
	return 1;
}

// FUNCTION: ISLAND2 0x0075d964
struct sUnk0041abfe* FUN_0075d964(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0075c7e6* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk0075c7e6*) FUN_0041c028(sizeof(struct sUnk0075c7e6), 1, FILE_NAME, 1398);
		pThis->unk0x00.unk0x04 = &g_unk0x00919250;
	}
	else {
		pThis = (struct sUnk0075c7e6*) c;
		FUN_0042a1b0(g_unk0x05d50938);
		FUN_0042a1b0(g_unk0x05d5093c);
		FUN_0042a1b0(g_unk0x05d50940);
		FUN_0042a0b0(g_unk0x05d50930);
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	if (!c) {
		g_unk0x05d50908 = FUN_008824f0("_DATA\\z15ssh\\matanim\\cartpos1.man");
		g_unk0x05d5090c = FUN_008824f0("_DATA\\z15ssh\\matanim\\cartpos1.man");
		g_unk0x05d50910[0] = FUN_008824f0("_DATA\\z15ssh\\matanim\\CARBUT.man");
		g_unk0x05d50910[1] = FUN_008824f0("_DATA\\z15ssh\\matanim\\SNAKEPOSL.man");
		g_unk0x05d50910[2] = FUN_008824f0("_DATA\\z15ssh\\matanim\\SNAKEPOSR.man");
		g_unk0x05d50904 = FUN_008824f0("_DATA\\z15ssh\\matanim\\CARBUT.man");
		pThis->unk0x588 = FUN_00429900("trexfeet", &a->unk0x0c, 1.705f, 1.237f, 0.041f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x58c = FUN_00429900("trexfeet", &a->unk0x0c, -1.757f, 1.251f, 0.016f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	}
	FUN_004299c0(pThis->unk0x588, 1, 1, 1);
	FUN_004299c0(pThis->unk0x58c, 1, 1, 1);
	pThis->unk0x30 = 0.0f;
	pThis->unk0x3c = 0.12f;
	pThis->unk0x584 = 0;
	pThis->unk0x550 = FUN_00426100(g_unk0x00975e44[41].unk0x04, 0);
	pThis->unk0x554 = FUN_00426120(g_unk0x00975e44[41].unk0x04, 0);
	FUN_00882160(g_unk0x05d50904, 0.02f, 0, &g_unk0x00975e44[22].unk0x0c, 1);
	FUN_00882160(g_unk0x05d50908, 0.0f, 0, &g_unk0x00975e44[23].unk0x0c, 1);
	FUN_00882160(g_unk0x05d50908, 0.004f, 0, &g_unk0x00975e44[24].unk0x0c, 1);
	FUN_00882160(g_unk0x05d50908, 0.007f, 0, &g_unk0x00975e44[25].unk0x0c, 1);
	FUN_00882160(g_unk0x05d50910[0], 0.001f, 0, &g_unk0x00975e44[4].unk0x0c, 1);
	FUN_00882160(g_unk0x05d50910[1], 0.003f, 0, &g_unk0x00975e44[5].unk0x0c, 1);
	FUN_00882160(g_unk0x05d50910[2], 0.0f, 0, &g_unk0x00975e44[6].unk0x0c, 1);
	pThis->unk0x18 = 0.0f;
	pThis->unk0x1c = 0.0f;
	pThis->unk0x20 = 0.0f;
	pThis->unk0x38 = 0.0f;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x24 = 0.0f;
	pThis->unk0x2c = 0.0f;
	pThis->unk0x28 = 0.0f;
	pThis->unk0x590 = 224;
	pThis->unk0x594 = 88;
	pThis->unk0x40 = 0;
	pThis->unk0x48 = 20;
	pThis->unk0x598 = 0;
	g_unk0x00919248 = 1;
	for (i = 0; i < 15; i++)
		pThis->unk0x64[i].unk0x50 = 0;
	pThis->unk0x57c = 0.0f;
	pThis->unk0x580 = 0.0f;
	for (i = 0; i < 3; i++) {
		pThis->unk0x4c[i] = 0.0f;
		pThis->unk0x58[i] = 0;
	}
	FUN_004232a3(g_unk0x00975e44[3].unk0x08, 1, 0.0f);
	FUN_004232a3(g_unk0x00975e44[2].unk0x08, 3, 0.0f);
	FUN_004232a3(g_unk0x00975e44[9].unk0x08, 2, 5.0f);
	FUN_004232a3(g_unk0x00975e44[8].unk0x08, 2, 0.0f);
	FUN_004232a3(g_unk0x00975e44[7].unk0x08, 2, 7.0f);
	g_unk0x009ccb08 = &a->unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0075de3e
int FUN_0075de3e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0075c7e6* pThis = (struct sUnk0075c7e6*) b;

	FUN_0042a1b0(g_unk0x05d50938);
	FUN_0042a1b0(g_unk0x05d5093c);
	FUN_0042a1b0(g_unk0x05d50940);
	FUN_0042a0b0(g_unk0x05d50930);
	FUN_00882050();
	FUN_0041c050(b);
	return 1;
}
