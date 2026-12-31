#include <stdio.h>
#include <string.h>

#include "Restored.h"
#include "Common/Z39ASB/c_hdrs/Init.h"
#include "Common/Z39ASB/c_hdrs/Shuttle.h"
#include "Common/Z39ASB/c_hdrs/unk006e2140.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "notset.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z39ASB\\c_src\\Shuttle.c"

int g_unk0x05d4e4ac;
int g_unk0x05d4e4b0;
struct sUnk0041af55 g_unk0x00902ea8 = {FUN_006e2e3d, FUN_006e3f7a, FUN_006e466c, FUN_006e3f94, FUN_006e41c4, FUN_006e419f};

// FUNCTION: ISLAND2 0x006e2960
void FUN_006e2960()
{
	FUN_004114b7(253, 0);
	FUN_004114b7(255, 0);
	FUN_004114b7(251, 0);
	FUN_004114b7(256, 1);
	FUN_004114b7(257, 1);
	FUN_004114b7(259, 1);
	FUN_004114b7(250, 1);
	FUN_004114b7(254, 1);
}

// FUNCTION: ISLAND2 0x006e29e4
void FUN_006e29e4()
{
	int loop;

	loop = NOT_SET;
}

// FUNCTION: ISLAND2 0x006e29fa
void FUN_006e29fa(int a)
{
	int state;
	int value;

	state = FUN_00411495(68);
	value = FUN_00411495(41);
	if (a > value)
		FUN_004114b7(41, a);
	if (a > 7000) {
		FUN_004114b7(258, 2);
		FUN_004114b7(68, 2);
	}
	else if (a > 5000) {
		FUN_004114b7(258, 1);
		if (state < 2)
			FUN_004114b7(68, 1);
	}
	else {
		FUN_004114b7(258, 0);
		if (state < 1)
			FUN_004114b7(68, 0);
	}
	g_unk0x05d4e4b0 = a;
}

static const char* const bob[] = {"OGSGAB12"};

// Unused space: 4 bytes, here k.
// FUNCTION: ISLAND2 0x006e2ac8
unsigned char FUN_006e2ac8(struct sUnk00401b8e* a, struct sUnk006e2e3d* b)
{
	int kind;
	int n;
	int crashes;
	float deltaY;
	float deltaX;
	int k;
	struct sUnk00424c9c* pCamera;
	int i;
	int choice;
	struct sUnk00401b8e* pActor;
	float dist;
	int sample;
	unsigned char inside;
	unsigned char hit;

	pCamera = &g_unk0x009ccb18;
	inside = 0;
	hit = b->unk0x18 == 2;
	for (choice = 0; choice < g_unk0x05d4fcc8; choice++) {
		pActor = g_unk0x05d4e4c0[choice].unk0x00;
		dist = pActor->unk0x0c.z - pCamera->unk0x00.z;
		if (dist < 80.0f && dist > -4.0f) {
			deltaX = pCamera->unk0x00.x - pActor->unk0x0c.x;
			if (deltaX > -4.8f && deltaX < 4.8f) {
				deltaY = pCamera->unk0x00.y - pActor->unk0x0c.y;
				if (deltaY > -4.4f && deltaY < 4.4f) {
					if (dist < 4.0f) {
						if (!hit) {
							i = (int) FUN_004209ae(FUN_0041df61()) % 2;
							switch (i) {
							case 0:
								FUN_00421c4d(g_unk0x05d4e494, "OGSGAB06", &sample);
								FUN_0041dd01(sample, -1);
								break;
							case 1:
								FUN_00421c4d(g_unk0x05d4e494, "OGSGAB07", &sample);
								FUN_0041dd01(sample, -1);
								break;
							}
							if (!b->unk0x290)
								RestoredTalk(g_unk0x05d4e494, bob, 1);
							hit = 1;
							crashes = b->unk0x290;
							n = (int) FUN_004209ae(FUN_0041df61()) & 1;
							FUN_0042a1a0(g_unk0x05d4fcc0[n]);
							n = (int) FUN_004209ae(FUN_0041df61()) % 3;
							FUN_0042a1a0(g_unk0x05d4fccc[n]);
							b->unk0x29c = 2.0f;
							b->unk0x2a0 = 0.0f;
							b->unk0x2a4 = 1.0f;
							b->unk0x294 = 30.0f;
							crashes++;
							g_unk0x05d3fde0.unk0x42c.unk0x08[5 - crashes].unk0x04 = 0xff7f7f7f;
							b->unk0x290 = crashes;
							b->unk0x1c -= 2000;
							if (b->unk0x1c < 0)
								b->unk0x1c = 0;
							b->unk0x18 = 2;
						}
					}
					else if (!inside) {
						inside = 1;
						kind = (int) FUN_004209ae(FUN_0041df61()) & 1;
						FUN_00429ff0(g_unk0x05d4e478[kind], &pActor->unk0x0c.x);
						if (b->unk0x290 == 4)
							FUN_0042a1a0(g_unk0x05d4e48c);
						else
							FUN_0042a1a0(g_unk0x05d4e488);
					}
				}
			}
		}
	}
	b->unk0x28c = inside;
	return hit;
}

// Unused space: n, which is set and never read.
// FUNCTION: ISLAND2 0x006e2e3d
int FUN_006e2e3d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006e2e3d* pThis = (struct sUnk006e2e3d*) b;
	float dy;
	int n;
	float dx;
	float range;
	struct sUnk0041f9c9* pStick;
	int pad;
	struct sUnk00424c9c* view;
	struct Vector3 speed;
	float fuel;
	float level;

	view = &g_unk0x009ccb18;
	dx = 0.0f;
	dy = 0.0f;
	level = 0.0f;
	FUN_00429e70();
	pThis->unk0x2c8 += PER_FRAME(1.0f);
	pad = g_unk0x00975e7c;
	pStick = &g_unk0x00975e88;
	a->unk0x60 |= 3;
	a->unk0x0c.z += PER_FRAME(pThis->unk0x27c);
	if (a->unk0x0c.z > 6144.0f) {
		pThis->unk0x280 = 6.0f;
		pThis->unk0x2d8 = 12.0f;
	}
	else if (a->unk0x0c.z > 3072.0f) {
		pThis->unk0x280 = 4.8f;
		pThis->unk0x2d8 = 14.0f;
	}
	else if (a->unk0x0c.z > 1024.0f) {
		pThis->unk0x280 = 3.6f;
		pThis->unk0x2d8 = 16.0f;
	}
	else {
		pThis->unk0x280 = 2.4f;
		pThis->unk0x2d8 = 20.0f;
	}
	if (pThis->unk0x27c < pThis->unk0x280)
		pThis->unk0x27c += PER_FRAME(0.01f);
	if (pThis->unk0x18 == 1 || pThis->unk0x18 == 2)
		FUN_006e2ac8(a, pThis);
	else
		pThis->unk0x28c = 0;
	if (!pThis->unk0x28c) {
		FUN_0042a1b0(g_unk0x05d4e48c);
		FUN_0042a1b0(g_unk0x05d4e488);
		FUN_0042a0b0(g_unk0x05d4e478[0]);
		FUN_0042a0b0(g_unk0x05d4e478[1]);
	}
	range = pThis->unk0x2cc;
	switch (pThis->unk0x18) {
	case 0:
		view->unk0x00.x = a->unk0x0c.x;
		view->unk0x00.y = a->unk0x0c.y;
		view->unk0x00.z = range + a->unk0x0c.z;
		range += PER_FRAME(4.0f);
		FUN_006e1a7f(1);
		FUN_0042a1a0(g_unk0x05d4e490);
		if (range > -8.0f) {
			g_unk0x00975e44[1].unk0x60 &= ~2;
			FUN_004299c0(g_unk0x05d4fcf0, 1, 1, 1);
			FUN_004299c0(g_unk0x05d4fcf4, 1, 1, 1);
			FUN_004299c0(g_unk0x05d4fcf8, 1, 1, 1);
			pThis->unk0x18 = 1;
			range = -8.0f;
		}
		break;
	case 1:
		FUN_0042a1a0(g_unk0x05d4e490);
		FUN_0042a1a0(g_unk0x05d4fcd8);
		fuel = pThis->unk0x284;
		speed.x = 0.0f;
		speed.y = 0.0f;
		speed.z = 0.0f;
		if (pad & 1) {
			speed.x -= pThis->unk0x2b8;
			pThis->unk0x2b4 -= pThis->unk0x2bc;
			dx = pThis->unk0x2c0;
			level = 1.0f;
		}
		else if (pad & 2) {
			speed.x += pThis->unk0x2b8;
			pThis->unk0x2b4 += pThis->unk0x2bc;
			dx = -pThis->unk0x2c0;
			level = 1.0f;
		}
		else if (pStick->unk0x04 < -20) {
			speed.x += pStick->unk0x04 / 128.0f * pThis->unk0x2b8;
			pThis->unk0x2b4 += pStick->unk0x04 / 128.0f * (float) pThis->unk0x2bc;
			dx = -(pStick->unk0x04 / 128.0f * (float) pThis->unk0x2c0);
			level = 1.0f;
		}
		else if (pStick->unk0x04 > 20) {
			speed.x += pStick->unk0x04 / 128.0f * pThis->unk0x2b8;
			pThis->unk0x2b4 += pStick->unk0x04 / 128.0f * (float) pThis->unk0x2bc;
			dx = -(pStick->unk0x04 / 128.0f * (float) pThis->unk0x2c0);
			level = 1.0f;
		}
		if (pad & 4) {
			speed.y -= pThis->unk0x2b8;
			dy = pThis->unk0x2c4;
			level = 1.0f;
		}
		else if (pad & 8) {
			speed.y += pThis->unk0x2b8;
			dy = -pThis->unk0x2c4;
			level = 1.0f;
		}
		else if (pStick->unk0x08 < -20) {
			speed.y += pStick->unk0x08 / 128.0f * pThis->unk0x2b8;
			dy = -(pStick->unk0x08 / 128.0f * (float) pThis->unk0x2c4);
			level = 1.0f;
		}
		else if (pStick->unk0x08 > 20) {
			speed.y += pStick->unk0x08 / 128.0f * pThis->unk0x2b8;
			dy = -(pStick->unk0x08 / 128.0f * (float) pThis->unk0x2c4);
			level = 1.0f;
		}
		if (pad & 8 || pad & 4 || pad & 1 || pad & 2)
			FUN_006e1943(1);
		else
			FUN_006e1943(0);
		if ((speed.x > 0.0f && a->unk0x0c.x <= 16.0f) || (speed.x < 0.0f && a->unk0x0c.x >= -16.0f)) {
			a->unk0x0c.x += PER_FRAME(speed.x);
			fuel -= PER_FRAME(1.0f);
			if ((int) fuel < pThis->unk0x288) {
				pThis->unk0x288--;
				pThis->unk0x1c--;
				if (pThis->unk0x1c < 0)
					pThis->unk0x1c = 0;
			}
			pThis->unk0x2a8.x += dx;
		}
		if ((speed.y > 0.0f && a->unk0x0c.y <= 12.0f) || (speed.y < 0.0f && a->unk0x0c.y >= -12.0f)) {
			a->unk0x0c.y += PER_FRAME(speed.y);
			fuel -= PER_FRAME(1.0f);
			if ((int) fuel < pThis->unk0x288) {
				pThis->unk0x288--;
				pThis->unk0x1c--;
				if (pThis->unk0x1c < 0)
					pThis->unk0x1c = 0;
			}
			pThis->unk0x2a8.y += dy;
		}
		if (a->unk0x54 > 0.0f)
			a->unk0x54 -= PER_FRAME(DEGREES(2));
		else if (a->unk0x54 < 0.0f)
			a->unk0x54 += PER_FRAME(DEGREES(2));
		if (a->unk0x4c > 0.0f)
			a->unk0x4c -= PER_FRAME(DEGREES(2));
		else if (a->unk0x4c < 0.0f)
			a->unk0x4c += PER_FRAME(DEGREES(2));
		if (pThis->unk0x2b4 < 0.0f)
			pThis->unk0x2b4 += PER_FRAME(DEGREES(0.3f));
		else if (pThis->unk0x2b4 < 0.0f)
			pThis->unk0x2b4 -= PER_FRAME(DEGREES(0.3f));
		if (fuel < 0.0f) {
			fuel = 0.0f;
			pThis->unk0x18 = 4;
			FUN_0042a1b0(g_unk0x05d4e490);
			FUN_0042a1a0(g_unk0x05d4fce4);
			FUN_0042a1b0(g_unk0x05d4fcd8);
		}
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
		pThis->unk0x284 = fuel;
		view->unk0x00.x = a->unk0x0c.x;
		view->unk0x00.y = a->unk0x0c.y;
		view->unk0x00.z = range + a->unk0x0c.z;
		if (view->unk0x00.z > 8192.0f) {
			pThis->unk0x18 = 5;
			FUN_0042a1b0(g_unk0x05d4e490);
			FUN_0042a1a0(g_unk0x05d4fce4);
			FUN_0042a1b0(g_unk0x05d4fcd8);
			g_unk0x00975e44[2].unk0x60 &= ~1;
			FUN_006e29fa(pThis->unk0x1c);
		}
		break;
	case 2:
		view->unk0x00.x = a->unk0x0c.x;
		view->unk0x00.y = a->unk0x0c.y;
		view->unk0x00.z = range + a->unk0x0c.z;
		pThis->unk0x294 -= PER_FRAME(1.0f);
		if (pThis->unk0x294 < 0.0f) {
			if (pThis->unk0x290 >= 5) {
				pThis->unk0x18 = 3;
				FUN_0042a1b0(g_unk0x05d4e490);
				FUN_0042a1b0(g_unk0x05d4fcd8);
				FUN_0042a1a0(g_unk0x05d4fce4);
			}
			else {
				pThis->unk0x18 = 1;
				FUN_00420610(0, 0, 0);
			}
		}
		else {
			pThis->unk0x2a0 += PER_FRAME(pThis->unk0x2a4);
			if (pThis->unk0x2a0 > pThis->unk0x298) {
				pThis->unk0x2a0 = pThis->unk0x298;
				pThis->unk0x2a4 = -pThis->unk0x2a4;
			}
			else if (-pThis->unk0x298 > pThis->unk0x2a0) {
				pThis->unk0x2a0 = -pThis->unk0x298;
				pThis->unk0x2a4 = -pThis->unk0x2a4;
			}
			FUN_00420610(0, 100, 100);
			view->unk0x00.x += pThis->unk0x2a0;
		}
		break;
	case 3:
	case 4:
		FUN_00420610(0, 0, 0);
		FUN_006e1a7f(0);
		FUN_004299c0(g_unk0x05d4fcf0, 2, 1, 1);
		FUN_004299c0(g_unk0x05d4fcf4, 2, 1, 1);
		FUN_004299c0(g_unk0x05d4fcf8, 2, 1, 1);
		view->unk0x00.x = a->unk0x0c.x;
		view->unk0x00.y = a->unk0x0c.y;
		view->unk0x00.z = range + a->unk0x0c.z;
		range -= PER_FRAME(4.0f);
		if (range <= -400.0f) {
			FUN_004114b7(252, 2);
			pThis->unk0x18 = 6;
			g_unk0x05d4e4ac = 2;
		}
		break;
	case 5:
		view->unk0x00.x = a->unk0x0c.x;
		view->unk0x00.y = a->unk0x0c.y;
		view->unk0x00.z = range + a->unk0x0c.z;
		range -= PER_FRAME(4.0f);
		FUN_006e1a7f(0);
		FUN_004299c0(g_unk0x05d4fcf0, 2, 1, 1);
		FUN_004299c0(g_unk0x05d4fcf4, 2, 1, 1);
		FUN_004299c0(g_unk0x05d4fcf8, 2, 1, 1);
		if (range <= -400.0f) {
			pThis->unk0x18 = 6;
			FUN_004114b7(252, 1);
			g_unk0x05d4e4ac = 1;
		}
		break;
	case 6:
		view->unk0x00.x = a->unk0x0c.x;
		view->unk0x00.y = a->unk0x0c.y;
		view->unk0x00.z = range + a->unk0x0c.z;
		FUN_0042a1b0(g_unk0x05d4e4b8);
		FUN_0042a1a0(g_unk0x05d4fce0);
		break;
	}
	if (pThis->unk0x2d0 < level) {
		pThis->unk0x2d0 += PER_FRAME(0.05f);
		if (pThis->unk0x2d0 > 1.0f)
			pThis->unk0x2d0 = 1.0f;
	}
	if (pThis->unk0x2d0 > level) {
		pThis->unk0x2d0 -= PER_FRAME(0.05f);
		if (pThis->unk0x2d0 < 0.0f)
			pThis->unk0x2d0 = 0.0f;
	}
	if (pThis->unk0x18 == 6)
		FUN_006e1a7f(0);
	else
		FUN_006e1a7f(1);
	view->unk0x0c.x = view->unk0x00.x;
	view->unk0x0c.y = view->unk0x00.y;
	view->unk0x0c.z = view->unk0x00.z + 1.0f;
	pThis->unk0x2cc = range;
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = pThis->unk0x284 / 1000.0f;
	if (pThis->unk0x284 < 150.0f) {
		if (pThis->unk0x284 > 0.0f) {
			if ((int) pThis->unk0x2c8 & 0x10)
				g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = 0xffffff;
			else
				g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = 0x7f7f7f;
		}
		else
			g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = 0x7f7f7f;
	}
	sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%d\n", pThis->unk0x1c);
	FUN_006e3d19(pThis);
	FUN_006e2140();
	FUN_006e2548();
	return 1;
}

// Evidence: the extra jmp of an empty branch, for an asteroid that is far away.
// FUNCTION: ISLAND2 0x006e3d19
void FUN_006e3d19(struct sUnk006e2e3d* a)
{
	struct sUnk00424c9c* pCamera;
	int i;
	struct sUnk00401b8e* pActor;
	float dist;

	pCamera = &g_unk0x009ccb18;
	for (i = 0; i < g_unk0x05d4fcc8; i++) {
		pActor = g_unk0x05d4e4c0[i].unk0x00;
		dist = pActor->unk0x0c.z - pCamera->unk0x00.z;
		if (dist < -64.0f) {
			if (a->unk0x2d4 < 8192.0f) {
				pActor->unk0x0c.x = FUN_004209ae(60.0f) - 26.0f;
				pActor->unk0x0c.y = FUN_004209ae(44.0f) - 18.0f;
				pActor->unk0x0c.z = a->unk0x2d4;
				a->unk0x2d4 += a->unk0x2d8;
				if (!(i % 3)) {
					g_unk0x05d4e4c0[i].unk0x10 = FUN_004209ae(0.48f) - 0.24f;
					g_unk0x05d4e4c0[i].unk0x14 = FUN_004209ae(0.4f) - 0.2f;
				}
				else {
					g_unk0x05d4e4c0[i].unk0x10 = 0.0f;
					g_unk0x05d4e4c0[i].unk0x14 = 0.0f;
				}
			}
		}
		else if (dist > 800.0f) {
		}
		else {
			pActor = g_unk0x05d4e4c0[i].unk0x00;
			pActor->unk0x4c += PER_FRAME(g_unk0x05d4e4c0[i].unk0x04);
			pActor->unk0x50 += PER_FRAME(g_unk0x05d4e4c0[i].unk0x08);
			pActor->unk0x54 += PER_FRAME(g_unk0x05d4e4c0[i].unk0x0c);
			pActor->unk0x0c.x += PER_FRAME(g_unk0x05d4e4c0[i].unk0x10);
			pActor->unk0x0c.y += PER_FRAME(g_unk0x05d4e4c0[i].unk0x14);
			FUN_004221e4(&pActor->unk0x0c, pActor->unk0x4c, pActor->unk0x50, pActor->unk0x54, pActor->unk0x0c.x, pActor->unk0x0c.y, pActor->unk0x0c.z);
		}
	}
}

// FUNCTION: ISLAND2 0x006e3f7a
int FUN_006e3f7a(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006e2e3d* pThis = (struct sUnk006e2e3d*) b;

	return 1;
}

// Evidence: the 0.0 that is added to x is in the code.
// FUNCTION: ISLAND2 0x006e3f94
int FUN_006e3f94(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006e2e3d* pThis = (struct sUnk006e2e3d*) b;

	FUN_006e2784(c, d, &pThis->unk0x2a8, pThis->unk0x2b4);
	if (pThis->unk0x18 != 2 && pThis->unk0x18 != 1) {
		FUN_0042b080(a, b, c, d);
		g_unk0x00975e44[2].unk0x60 &= ~2;
	}
	else {
		struct sUnk00401b8e* pShip;
		struct sUnk00401b8e* pShuttle;

		pShip = &g_unk0x00975e44[2];
		pShuttle = &g_unk0x00975e44[1];
		g_unk0x00975e44[2].unk0x60 |= 3;
		FUN_00422342(&pShip->unk0x0c, pShip->unk0x4c, pShip->unk0x50, pShip->unk0x54, pShuttle->unk0x0c.x + 0.0f, pShuttle->unk0x0c.y - 5.5f, pShuttle->unk0x0c.z - 22.0f, 1.3f, 1.5f, 1.2f);
		FUN_0042b080(pShip, b, c, d);
	}
	FUN_006e254d(pThis->unk0x20, 50);
	FUN_006e40fc();
	return 1;
}

// FUNCTION: ISLAND2 0x006e40fc
void FUN_006e40fc()
{
	struct sUnk00424c9c* pCamera;
	int i;
	struct sUnk00401b8e* pActor;
	float dist;

	pCamera = &g_unk0x009ccb18;
	for (i = 0; i < g_unk0x05d4fcc8; i++) {
		pActor = g_unk0x05d4e4c0[i].unk0x00;
		dist = pActor->unk0x0c.z - pCamera->unk0x00.z;
		if (dist < -64.0f || dist > 800.0f)
			pActor->unk0x60 &= ~1;
		else
			pActor->unk0x60 |= 1;
	}
}

// FUNCTION: ISLAND2 0x006e419f
int FUN_006e419f(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006e2e3d* pThis = (struct sUnk006e2e3d*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk006e2e3d, unk0x18);
}

// FUNCTION: ISLAND2 0x006e41c4
int FUN_006e41c4(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006e2e3d* pThis = (struct sUnk006e2e3d*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk006e2e3d, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x006e4200
struct sUnk0041abfe* FUN_006e4200(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk006e2e3d* pThis;
	struct sUnk00424c9c* pCamera;
	void* pData;

	pData = b;
	pCamera = &g_unk0x009ccb18;
	FUN_004221e4(&a->unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -768.0f);
	if (!c) {
		pThis = (struct sUnk006e2e3d*) FUN_0041c028(sizeof(struct sUnk006e2e3d), 1, FILE_NAME, 1340);
		pThis->unk0x00.unk0x04 = &g_unk0x00902ea8;
		FUN_006e29e4();
	}
	else {
		FUN_006e18c0();
		pThis = (struct sUnk006e2e3d*) c;
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_006e236c(pThis->unk0x20, 50);
	FUN_006e276b();
	pThis->unk0x2d4 = 0.0f;
	pThis->unk0x2d8 = 40.0f;
	FUN_006e2960();
	FUN_006e4477(pThis);
	g_unk0x009ccb08 = &a->unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	pThis->unk0x278 = 0.0f;
	pThis->unk0x18 = 0;
	pThis->unk0x27c = 2.4f;
	pThis->unk0x280 = pThis->unk0x27c;
	pThis->unk0x1c = 10000;
	pThis->unk0x2b8 = 0.8f;
	pThis->unk0x2bc = 16;
	pThis->unk0x2c0 = 15;
	pThis->unk0x2c4 = 15;
	pThis->unk0x284 = 1000.0f;
	pThis->unk0x288 = 1000;
	pThis->unk0x28c = 0;
	pThis->unk0x290 = 0;
	pThis->unk0x2b4 = 0.0f;
	pThis->unk0x2a8.x = 0.0f;
	pThis->unk0x2a8.y = 0.0f;
	pThis->unk0x2a8.z = 0.0f;
	pThis->unk0x298 = 0.16f;
	pThis->unk0x2c8 = 0.0f;
	pThis->unk0x2cc = -400.0f;
	pCamera->unk0x00.x = a->unk0x0c.x;
	pCamera->unk0x00.y = a->unk0x0c.y;
	pCamera->unk0x00.z = a->unk0x0c.z + pThis->unk0x2cc;
	pCamera->unk0x0c.x = pCamera->unk0x00.x;
	pCamera->unk0x0c.y = pCamera->unk0x00.y;
	pCamera->unk0x0c.z = pCamera->unk0x00.z + 1.0f;
	pThis->unk0x2d0 = 0.0f;
	return &pThis->unk0x00;
}

// Unused space: 8 bytes, here other and count.
// FUNCTION: ISLAND2 0x006e4477
void FUN_006e4477(struct sUnk006e2e3d* a)
{
	int i;
	struct sUnk00401b8e* pActor;
	struct sUnk00401b8e* other;
	int count;

	for (i = 0; i < g_unk0x05d4fcc8; i++) {
		pActor = g_unk0x05d4e4c0[i].unk0x00;
		g_unk0x05d4e4c0[i].unk0x04 = FUN_004209ae(DEGREES(2)) - DEGREES(1);
		g_unk0x05d4e4c0[i].unk0x08 = FUN_004209ae(DEGREES(3)) - DEGREES(1.5f);
		g_unk0x05d4e4c0[i].unk0x0c = FUN_004209ae(DEGREES(4)) - DEGREES(2);
		if (!(i % 3)) {
			g_unk0x05d4e4c0[i].unk0x10 = FUN_004209ae(0.48f) - 0.24f;
			g_unk0x05d4e4c0[i].unk0x14 = FUN_004209ae(0.4f) - 0.2f;
		}
		else {
			g_unk0x05d4e4c0[i].unk0x10 = 0.0f;
			g_unk0x05d4e4c0[i].unk0x14 = 0.0f;
		}
		pActor->unk0x0c.x = FUN_004209ae(60.0f) - 26.0f;
		pActor->unk0x0c.y = FUN_004209ae(44.0f) - 18.0f;
		pActor->unk0x0c.z = a->unk0x2d4;
		a->unk0x2d4 += a->unk0x2d8;
		if (pActor->unk0x0c.z > 6144.0f)
			a->unk0x2d8 = 12.0f;
		else if (pActor->unk0x0c.z > 3072.0f)
			a->unk0x2d8 = 14.0f;
		else if (pActor->unk0x0c.z > 1024.0f)
			a->unk0x2d8 = 16.0f;
		else
			a->unk0x2d8 = 20.0f;
	}
}

// FUNCTION: ISLAND2 0x006e466c
int FUN_006e466c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006e2e3d* pThis = (struct sUnk006e2e3d*) b;

	FUN_006e18c0();
	FUN_0041c050(b);
	return 1;
}
