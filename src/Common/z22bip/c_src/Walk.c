#include <math.h>
#include <stdio.h>
#include <string.h>

#include "Restored.h"
#include "Collision.h"
#include "Common/z22bip/c_hdrs/csplane.h"
#include "Common/z22bip/c_hdrs/Init.h"
#include "Common/z22bip/c_hdrs/monkey.h"
#include "Common/z22bip/c_hdrs/Recover.h"
#include "Common/z22bip/c_hdrs/RopeSld.h"
#include "Common/z22bip/c_hdrs/unk0071cfe0.h"
#include "Common/z22bip/c_hdrs/Walk.h"
#include "DrawHUD.h"
#include "F_CurveMgr.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008825b0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z22bip\\c_src\\Walk.c"

float g_unk0x0090cfd0 = 6825.0f;
int g_unk0x0090cfd4 = 5;
float g_unk0x05d5057c[40];
int g_unk0x05d5061c;
unsigned char g_unk0x05d50620;
struct Vector3 g_unk0x05d50628[10];
struct Vector3 g_unk0x05d506a0[10];
struct Vector3 g_unk0x05d50718[10];
float g_unk0x05d50790;
int g_unk0x05d50794;
int g_unk0x05d507a0;
int g_unk0x05d507a4;
struct sUnk0071e94c* g_unk0x05d507a8;
unsigned char g_unk0x05d507ac;
int g_unk0x05d507b0;
unsigned int g_unk0x05d507b4;
int g_unk0x05d507b8;
unsigned char g_unk0x05d507bc;
struct sUnk0041af55 g_unk0x0090cfd8 = {FUN_0071e94c, FUN_0071ff01, FUN_0072057a, FUN_0071ff1b, FUN_00720105, FUN_007200e0};

// FUNCTION: ISLAND2 0x0071d250
void FUN_0071d250(struct sUnk0071e94c* a)
{
	float reach;
	int k;
	float angleY;
	int i;
	struct sUnk00401b8e* pActor;
	struct Vector3 vec;
	unsigned char loop;
	unsigned char count;
	struct Matrix4 mat;

	k = g_unk0x00975e40;
	pActor = g_unk0x00975e44;
	loop = 0;
	count = 0;
	for (i = 0; i < k; i++) {
		if (!strncmp(pActor[i].unk0x00, "DETH", 4)) {
			angleY = pActor[i].unk0x50;
			if (!g_unk0x05d507bc) {
				g_unk0x05d50628[count].x = pActor[i].unk0x0c.x;
				g_unk0x05d50628[count].y = pActor[i].unk0x0c.y;
				g_unk0x05d50628[count].z = pActor[i].unk0x0c.z;
			}
			else {
				pActor[i].unk0x0c.x = g_unk0x05d50628[count].x;
				pActor[i].unk0x0c.y = g_unk0x05d50628[count].y;
				pActor[i].unk0x0c.z = g_unk0x05d50628[count].z;
			}
			FUN_004221e4(&mat, 0.0f, angleY, 0.0f, 0.0f, 0.0f, 0.0f);
			vec.x = 20.032f;
			vec.y = 0.0f;
			vec.z = 0.0f;
			FUN_004227e6(&a->unk0xdc0[count].unk0x00, &mat, &vec);
			a->unk0xdc0[count].unk0x00.x /= 0.168f;
			a->unk0xdc0[count].unk0x00.y = -0.128f;
			a->unk0xdc0[count].unk0x00.z /= 0.168f;
			a->unk0xdc0[count].unk0x0c = 0;
			a->unk0xdc0[count].unk0x0d = 70;
			loop++;
			if (loop == 3) {
				count++;
				loop = 0;
				if (count == 10) {
					a->unk0xed8 = 10;
					return;
				}
			}
		}
		else if (!strncmp(pActor[i].unk0x00, "SLDE", 4)) {
			if (!g_unk0x05d507bc) {
				g_unk0x05d506a0[count].x = pActor[i].unk0x0c.x;
				g_unk0x05d506a0[count].y = pActor[i].unk0x0c.y;
				g_unk0x05d506a0[count].z = pActor[i].unk0x0c.z;
			}
			else {
				pActor[i].unk0x0c.x = g_unk0x05d506a0[count].x;
				pActor[i].unk0x0c.y = g_unk0x05d506a0[count].y;
				pActor[i].unk0x0c.z = g_unk0x05d506a0[count].z;
			}
			a->unk0xdc0[count].unk0x14 = &pActor[i];
			a->unk0xdc0[count].unk0x10 = reach = 400.0f;
			loop++;
			if (loop == 3) {
				count++;
				loop = 0;
				if (count == 10) {
					a->unk0xed8 = 10;
					return;
				}
			}
		}
		else if (!strncmp(pActor[i].unk0x00, "DTAR", 4)) {
			if (!g_unk0x05d507bc) {
				g_unk0x05d50718[count].x = pActor[i].unk0x0c.x;
				g_unk0x05d50718[count].y = pActor[i].unk0x0c.y;
				g_unk0x05d50718[count].z = pActor[i].unk0x0c.z;
			}
			else {
				pActor[i].unk0x0c.x = g_unk0x05d50718[count].x;
				pActor[i].unk0x0c.y = g_unk0x05d50718[count].y;
				pActor[i].unk0x0c.z = g_unk0x05d50718[count].z;
			}
			a->unk0xdc0[count].unk0x18 = &pActor[i];
			loop++;
			if (loop == 3) {
				count++;
				loop = 0;
				if (count == 10) {
					a->unk0xed8 = 10;
					return;
				}
			}
		}
	}
	g_unk0x05d507bc = 1;
	a->unk0xed8 = count;
}

// FUNCTION: ISLAND2 0x0071d7b7
void FUN_0071d7b7(struct sUnk0071e94c* a, struct sUnk00401b8e* b)
{
	struct sUnk007224f0* actor;
	float angle;

	actor = (struct sUnk007224f0*) FUN_0086d629(g_unk0x00975e44[75].unk0x5c);
	angle = FUN_00882710(b);
	if (angle <= 0.77 && angle >= 0.1)
		g_unk0x05d50620 = 1;
	else
		g_unk0x05d50620 = 0;
	if (actor->unk0x28 < angle) {
		a->unk0x74 = (int) (a->unk0x74 + PER_FRAME(1.0f));
		actor->unk0x38 = 1;
	}
	else
		actor->unk0x38 = 0;
}

// FUNCTION: ISLAND2 0x0071d874
void FUN_0071d874(struct sUnk0071e94c* a, struct sUnk00401b8e* b)
{
	float distSq;
	struct sUnk0071d874* pActor;
	int loop;
	float dist2;

	for (loop = 0; loop < a->unk0xed8; loop++) {
		pActor = &a->unk0xdc0[loop];
		if (pActor->unk0x0c < pActor->unk0x0d) {
			if (pActor->unk0x0c) {
				pActor->unk0x14->unk0x0c.x += pActor->unk0x00.x;
				pActor->unk0x14->unk0x0c.y += pActor->unk0x00.y;
				pActor->unk0x14->unk0x0c.z += pActor->unk0x00.z;
				pActor->unk0x18->unk0x0c.x += pActor->unk0x00.x;
				pActor->unk0x18->unk0x0c.y += pActor->unk0x00.y;
				pActor->unk0x18->unk0x0c.z += pActor->unk0x00.z;
				pActor->unk0x0c++;
			}
			else {
				dist2 = FABS(b->unk0x0c.x - pActor->unk0x14->unk0x0c.x);
				distSq = FABS(b->unk0x0c.z - pActor->unk0x14->unk0x0c.z);
				if (distSq < pActor->unk0x10 && dist2 < pActor->unk0x10) {
					dist2 *= dist2;
					distSq *= distSq;
					dist2 += distSq;
					if (pActor->unk0x10 * pActor->unk0x10 > dist2) {
						pActor->unk0x14->unk0x0c.x += pActor->unk0x00.x;
						pActor->unk0x14->unk0x0c.y += pActor->unk0x00.y;
						pActor->unk0x14->unk0x0c.z += pActor->unk0x00.z;
						pActor->unk0x18->unk0x0c.x += pActor->unk0x00.x;
						pActor->unk0x18->unk0x0c.y += pActor->unk0x00.y;
						pActor->unk0x18->unk0x0c.z += pActor->unk0x00.z;
						pActor->unk0x0c++;
					}
				}
			}
		}
	}
}

// Unused space: 20 bytes, here buffer.
// FUNCTION: ISLAND2 0x0071dae7
void FUN_0071dae7()
{
	char buffer[20];

	sprintf(g_unk0x05d3fde0.unk0x4c.unk0x04, "%d\n", g_unk0x05d507a4);
	sprintf(g_unk0x05d3fde0.unk0x0c.unk0x04, "%d\n", g_unk0x05d507b0);
	sprintf(g_unk0x05d3fde0.unk0x30.unk0x04, "%03d\n", (int) g_unk0x05d50790);
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = g_unk0x05d50790;
	g_unk0x05d3fde0.unk0x28.unk0x00 = g_unk0x0090cfd4;
	g_unk0x0090cfd4++;
	if (g_unk0x0090cfd4 > 34)
		g_unk0x0090cfd4 = 6;
}

// Unused space: 4 bytes, here loop.
// FUNCTION: ISLAND2 0x0071db96
void FUN_0071db96(struct sUnk0071e94c* a)
{
	int loop;

	g_unk0x05d507b0 = a->unk0x6c;
	g_unk0x05d50790 = a->unk0x70 / g_unk0x0090cfd0;
	if (g_unk0x05d50790 < 0.3125f)
		g_unk0x05d507a0 = 1;
	else
		g_unk0x05d507a0 = 0;
	g_unk0x05d507a4 = a->unk0x74;
}

// Unused space: 88 bytes, here old, which, next, found, status, index, k, delta, from, i, vEnd and to.
// FUNCTION: ISLAND2 0x0071dbf8
void FUN_0071dbf8(struct sUnk0071e94c* a)
{
	struct Vector3 old;
	struct Vector3 pos;
	struct Vector3 there;
	int which;
	int next;
	int step;
	struct sUnk00401b8e* actor;
	unsigned int n;
	int found;
	struct sUnk0071dbf8* pObject;
	int sound;
	int status;
	int index;
	struct sUnk00723dc3* ape;
	int k;
	struct Vector3 vOffset;
	struct Vector3 delta;
	struct Vector3 from;
	unsigned int range;
	int i;
	struct sUnk00401b8e* pItem;
	int pick;
	struct Vector3 vEnd;
	struct Vector3 to;
	unsigned int state;
	unsigned int dist;
	unsigned char what;

	pObject = a->unk0x118;
	dist = 0;
	range = 0;
	state = g_unk0x00975e68;
	actor = g_unk0x00975e44;
	for (n = 0; n < (unsigned int) g_unk0x00975e40; n++) {
		if (!strncmp(actor[n].unk0x00, "MNK", 3)) {
			ape = (struct sUnk00723dc3*) FUN_0086d629(actor[n].unk0x5c);
			if (ape->unk0x39c == 1) {
				pObject = a->unk0x118;
				for (step = 0; step < 30; step++) {
					if (pObject->unk0x50 == 1) {
						pos.x = actor[n].unk0x0c.x;
						pos.y = actor[n].unk0x0c.y;
						pos.z = actor[n].unk0x0c.z;
						there.x = pObject->unk0x00.x;
						there.y = pObject->unk0x00.y;
						there.z = pObject->unk0x00.z;
						vOffset.x = pos.x - there.x;
						vOffset.y = pos.y - there.y;
						vOffset.z = pos.z - there.z;
						dist = (int) (vOffset.x * vOffset.x + vOffset.y * vOffset.y + vOffset.z * vOffset.z);
						range = 92;
						if (dist < range) {
							a->unk0x74 += 700;
							ape->unk0x39c = 2;
							pick = (int) FUN_004209ae(FUN_0041df61()) % 3;
							switch (pick) {
							case 0:
								FUN_00429ff0(g_unk0x05d50568, &actor[n].unk0x0c.x);
								break;
							case 1:
								FUN_00429ff0(g_unk0x05d50570, &actor[n].unk0x0c.x);
								break;
							default:
								FUN_00429ff0(g_unk0x05d5056c, &actor[n].unk0x0c.x);
								break;
							}
							FUN_00421c4d(g_unk0x05d50378, "ADSGBI12", &sound);
							FUN_0041dd01(sound, -1);
						}
					}
					pObject++;
				}
			}
		}
	}
	for (n = 0; n < (unsigned int) g_unk0x00975e40; n++) {
		pItem = &g_unk0x00975e44[n];
		what = 0;
		if (!strncmp(pItem->unk0x00, "BANT", 4))
			what = 1;
		if (!strncmp(pItem->unk0x00, "DTR", 3))
			what = 2;
		if (what) {
			pObject = a->unk0x118;
			for (step = 0; step < 30; step++) {
				if (pObject->unk0x50 == 1) {
					pos.x = pItem->unk0x0c.x;
					pos.y = pItem->unk0x0c.y;
					pos.z = pItem->unk0x0c.z;
					there.x = pObject->unk0x00.x;
					there.y = pObject->unk0x00.y;
					there.z = pObject->unk0x00.z;
					vOffset.x = pos.x - there.x;
					vOffset.y = pos.y - there.y;
					vOffset.z = pos.z - there.z;
					dist = (int) (vOffset.x * vOffset.x + vOffset.y * vOffset.y + vOffset.z * vOffset.z);
					if (what == 1)
						range = 32;
					if (what == 2)
						range = 48;
					if (dist < range) {
						if (what == 1) {
							a->unk0x74 += 20;
							FUN_00429ff0(g_unk0x05d5054c, &pItem->unk0x0c.x);
						}
						else {
							char name[] = "DTH ";
							struct sUnk007233f0* rope;
							unsigned int other;

							name[3] = pItem->unk0x00[3];
							for (other = 1; other < (unsigned int) g_unk0x00975e40; other++) {
								pItem = &g_unk0x00975e44[other];
								if (!strnicmp(name, pItem->unk0x00, 4)) {
									rope = (struct sUnk007233f0*) FUN_0086d629(pItem->unk0x5c);
									if (!rope->unk0x4c) {
										a->unk0x74 += 100;
										rope->unk0x4c = 1;
										FUN_00429ff0(g_unk0x05d5054c, &pItem->unk0x0c.x);
									}
									other = g_unk0x00975e40;
								}
							}
						}
						pObject->unk0x40.y = FABS(g_unk0x05d5057c[g_unk0x05d50794]);
						if (g_unk0x05d50794 == 39)
							g_unk0x05d50794 = 0;
						else
							g_unk0x05d50794++;
						pObject->unk0x40.x = g_unk0x05d5057c[g_unk0x05d50794];
						if (g_unk0x05d50794 == 39)
							g_unk0x05d50794 = 0;
						else
							g_unk0x05d50794++;
						pObject->unk0x40.z = FABS(g_unk0x05d5057c[g_unk0x05d50794]);
						if (g_unk0x05d50794 == 39)
							g_unk0x05d50794 = 0;
						else
							g_unk0x05d50794++;
					}
				}
				pObject++;
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0071e22a
void FUN_0071e22a(struct sUnk0071e94c* a)
{
	int i;
	struct sUnk0071dbf8* pShot;
	int number;

	pShot = a->unk0x118;
	number = 0;
	for (i = 0; i < 30; i++) {
		if (pShot->unk0x50 == 1) {
			if (g_unk0x05d507b4 > pShot->unk0x4c + 20)
				pShot->unk0x50 = 0;
			else {
				pShot->unk0x00.x += pShot->unk0x40.x * 10.0f;
				pShot->unk0x00.y += pShot->unk0x40.y * 10.0f;
				pShot->unk0x00.z += pShot->unk0x40.z * 10.0f;
			}
			number++;
		}
		pShot++;
	}
	g_unk0x05d507b4++;
}

// FUNCTION: ISLAND2 0x0071e30a
void FUN_0071e30a(struct sUnk0071e94c* a, struct sUnk00401b8e* b)
{
	struct Vector3 there;
	struct Vector3 pos;
	struct Vector3 dir;
	struct Matrix4* matrix;
	int i;
	struct Vector3 here;
	struct sUnk0071dbf8* weapon;
	int phrase;
	struct Vector3 diff;

	weapon = a->unk0x118;
	matrix = &b->unk0x0c;
	if (a->unk0x6c) {
		for (i = 0; i < 30; i++) {
			if (!weapon->unk0x50) {
				weapon->unk0x50 = 1;
				FUN_0042a1a0(g_unk0x05d50514);
				weapon->unk0x4c = g_unk0x05d507b4;
				here.x = b->unk0x0c.x;
				here.y = b->unk0x0c.y;
				here.z = b->unk0x0c.z;
				there.x = a->unk0xedc[a->unk0xf0c].x;
				there.y = a->unk0xedc[a->unk0xf0c].y;
				there.z = 0.0f;
				FUN_004227e6(&pos, matrix, &there);
				here.x += pos.x;
				here.y += pos.y;
				here.z += pos.z;
				FUN_004221e4(&weapon->unk0x00, 0.0f, a->unk0x7c, 0.0f, here.x, here.y, here.z);
				a->unk0xf0c++;
				if (a->unk0xf0c == 4)
					a->unk0xf0c = 0;
				dir.x = 0.0f;
				dir.y = 0.0f;
				dir.z = 1.568f;
				FUN_004227e6(&diff, matrix, &dir);
				weapon->unk0x40.x = diff.x;
				weapon->unk0x40.y = diff.y;
				weapon->unk0x40.z = diff.z;
				weapon->unk0x54.x = FUN_004209ae(0.4f);
				weapon->unk0x54.y = FUN_004209ae(0.4f);
				weapon->unk0x54.z = FUN_004209ae(0.4f);
				weapon->unk0x60.z = 0.0f;
				weapon->unk0x60.y = 0.0f;
				weapon->unk0x60.x = 0.0f;
				a->unk0x6c--;
				i = 31;
			}
			weapon++;
		}
	}
	else if (!g_unk0x05d507b8) {
		FUN_00421c4d(g_unk0x05d50378, "ADSGBI10", &phrase);
		FUN_0041dd01(phrase, -1);
		g_unk0x05d507b8 = 1;
	}
}

// FUNCTION: ISLAND2 0x0071e570
void FUN_0071e570()
{
	g_unk0x05d507b4 = 0;
}

// FUNCTION: ISLAND2 0x0071e57f
void FUN_0071e57f(struct sUnk0071e94c* a, struct sUnk00401b8e* b)
{
	int i;
	struct Vector3 to;

	i = FUN_00882450();
	if (i > 45 && i < 54) {
		COPY_POSITION(to, b);
		FUN_00882a10(&to, 30.0f);
		COPY_VECTOR(b->unk0x0c, to);
	}
}

// The thing that the plane, taken as a box, would touch on its way, or 0.
// FUNCTION: ISLAND2 0x0071e5ff
struct sUnk00401b8e* FUN_0071e5ff(struct sUnk00401b8e* a, struct Vector3* b)
{
	int pairs[12][2] = {
		{0, 1}, {1, 2}, {2, 3}, {3, 0},
		{0, 4}, {1, 5}, {2, 6}, {3, 7},
		{4, 5}, {5, 6}, {6, 7}, {7, 0},
	};
	struct Vector3 shape[8];
	struct Vector3 ray;
	struct Vector3 box[8] = {
		{-2.0f, -2.0f, -2.0f}, {2.0f, -2.0f, -2.0f}, {2.0f, 2.0f, -2.0f}, {-2.0f, 2.0f, -2.0f},
		{-2.0f, -2.0f, 2.0f}, {2.0f, -2.0f, 2.0f}, {2.0f, 2.0f, 2.0f}, {-2.0f, 2.0f, 2.0f},
	};
	int i;
	struct Vector3 vNorm;
	struct Vector3 vHit;
	struct sUnk00401b8e* hit;

	hit = 0;
	for (i = 0; i < 8; i++) {
		box[i].z += 4.0f;
		FUN_00422772(&shape[i], &a->unk0x0c, &box[i]);
	}
	for (i = 0; i < 12; i++) {
		ray.x = shape[pairs[i][0]].x - shape[pairs[i][1]].x;
		ray.y = shape[pairs[i][0]].y - shape[pairs[i][1]].y;
		ray.z = shape[pairs[i][0]].z - shape[pairs[i][1]].z;
		hit = FUN_00428210(a, &shape[pairs[i][0]], &ray, &vNorm, &vHit, 3, 1.0f, 1.0f);
		if (hit)
			return hit;
	}
	return 0;
}

// Unused space: 76 bytes, here matrix and to.
// FUNCTION: ISLAND2 0x0071e91f
void FUN_0071e91f(struct sUnk0071e94c* a)
{
	struct Matrix4 matrix;
	int i;
	struct Vector3 to;

	i = FUN_00882450();
}

// The warning of little fuel was given.
static int warned;

// Unproven: the unused locals, and the parentheses around unk0x34, which the loads show, probably from a macro.
// FUNCTION: ISLAND2 0x0071e94c
int FUN_0071e94c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0071e94c* pThis = (struct sUnk0071e94c*) b;
	float fAngle;
	int medal;
	struct Vector3 old;
	float step;
	int nIndex;
	struct Vector3 way;
	struct Vector3 dir;
	int room;
	struct sUnk00424c9c* observer;
	struct sUnk00401b8e* pObject;
	struct Vector3 vRay;
	float tilt;
	float pitch;
	int found;
	float height;
	int ok;
	struct Vector3 vMove;
	int sound;
	float yaw;
	struct Vector3 from;
	struct sUnk0041f9c9 stick;
	struct Matrix4 mRoll;
	float accel;
	int pad;
	struct Matrix4 mat2;
	struct Vector3 vEnd;
	float rate;
	int state;
	unsigned int gridRef;
	struct Vector3 tmpVec;
	struct Matrix4 mat1;
	struct Matrix4 tm;
	struct Matrix4 turned;
	struct Matrix4 mOut;
	struct Vector3 pathPos;
	struct Vector3 diff;
	struct Matrix4 mat;
	float brake;

	rate = 0.0f;
	observer = &g_unk0x009ccb18;
	nIndex = 0;
	if (!pThis->unk0x80)
		pad = FUN_0041f9c9(0, &stick);
	else {
		pad = 0;
		stick.unk0x04 = 0;
		stick.unk0x08 = 0;
		pThis->unk0x84 += DEGREES(20);
		if (pThis->unk0x84 > DEGREES(360)) {
			pThis->unk0x84 = 0.0f;
			pThis->unk0x80 = 0;
		}
	}
	if (pad & 1) {
		if (-pThis->unk0x3c < pThis->unk0x34)
			pThis->unk0x34 -= PER_FRAME(pThis->unk0x38);
	}
	else if (pad & 2) {
		if (pThis->unk0x34 < pThis->unk0x3c)
			pThis->unk0x34 += PER_FRAME(pThis->unk0x38);
	}
	else if (stick.unk0x04 < -20)
		pThis->unk0x34 = stick.unk0x04 / 128.0f * (float) (pThis->unk0x3c * 1.5);
	else if (stick.unk0x04 > 20)
		pThis->unk0x34 = stick.unk0x04 / 128.0f * (float) (pThis->unk0x3c * 1.5);
	else if (pThis->unk0x34 < 0.0f) {
		pThis->unk0x34 += pThis->unk0x38;
		if (pThis->unk0x34 > 0.0f)
			pThis->unk0x34 = 0.0f;
	}
	else if (pThis->unk0x34 > 0.0f) {
		pThis->unk0x34 -= pThis->unk0x38;
		if (pThis->unk0x34 < 0.0f)
			pThis->unk0x34 = 0.0f;
	}
	if (pad & 4) {
		pThis->unk0x40 += PER_FRAME(pThis->unk0x44);
		if (pThis->unk0x40 > pThis->unk0x48)
			pThis->unk0x40 = pThis->unk0x48;
	}
	else if (pad & 8) {
		pThis->unk0x40 -= PER_FRAME(pThis->unk0x44);
		if (-pThis->unk0x48 > pThis->unk0x40)
			pThis->unk0x40 = -pThis->unk0x48;
	}
	else if (stick.unk0x08 < -20)
		pThis->unk0x40 = (-stick.unk0x08) / 128.0f * (float) (pThis->unk0x48 * 1.5);
	else if (stick.unk0x08 > 20)
		pThis->unk0x40 = (-stick.unk0x08) / 128.0f * (float) (pThis->unk0x48 * 1.5);
	else if (pThis->unk0x40 < 0.0f) {
		pThis->unk0x40 += pThis->unk0x44;
		if (pThis->unk0x40 > 0.0f)
			pThis->unk0x40 = 0.0f;
	}
	else if (pThis->unk0x40 > 0.0f) {
		pThis->unk0x40 -= pThis->unk0x44;
		if (pThis->unk0x40 < 0.0f)
			pThis->unk0x40 = 0.0f;
	}
	if (pad & 0x20) {
		if (pThis->unk0x1c < pThis->unk0x24)
			pThis->unk0x1c += PER_FRAME(pThis->unk0x20);
		else
			pThis->unk0x1c = pThis->unk0x24;
	}
	if (pad & 0x40) {
		if (pThis->unk0x28 < pThis->unk0x30)
			pThis->unk0x28 += PER_FRAME(pThis->unk0x2c);
		else
			pThis->unk0x28 = pThis->unk0x30;
		pThis->unk0x1c -= pThis->unk0x28;
	}
	else
		pThis->unk0x28 = 0.0f;
	if (pad & 0x80 && pThis->unk0x60 > 320.0f)
		FUN_0071e30a(pThis, a);
	if (FUN_00882640(a, 978)) {
		pThis->unk0x28 = pThis->unk0x30;
		pThis->unk0x1c = 0.0f;
		pThis->unk0x20 = 0.0f;
		FUN_004114b7(250, 16);
		RestoredMessage(g_unk0x05d50378, g_unk0x05d50470, "BIP1", 200, 60);
	}
	FUN_0071d7b7(pThis, a);
	FUN_0071e22a(pThis);
	gridRef = (a->unk0x64 & 0xffff) | (((a->unk0x64 >> 16) + 40) << 16);
	FUN_0071dbf8(pThis);
	FUN_0071db96(pThis);
	if (pThis->unk0x70 <= 0.0f) {
		pThis->unk0x70 = 0.0f;
		pThis->unk0x1c = 0.0f;
		pThis->unk0x60 -= 10.0f;
		pThis->unk0x4c -= 1.0f;
		FUN_0042a1b0(g_unk0x05d50550);
		FUN_0042a1b0(g_unk0x05d50564);
		FUN_0042a1a0(g_unk0x05d5050c);
	}
	else if (g_unk0x05d50790 < 10.0f) {
		FUN_0042a1b0(g_unk0x05d50564);
		FUN_0042a1a0(g_unk0x05d50550);
		pThis->unk0x98 = 0;
	}
	else {
		float freq;

		FUN_0042a1b0(g_unk0x05d5050c);
		FUN_0042a1b0(g_unk0x05d50550);
		freq = (float) (pThis->unk0x40 * -65.5) + 56750.0;
		FUN_0042a200(g_unk0x05d50564, (int) freq);
		FUN_0042a1a0(g_unk0x05d50564);
	}
	accel = SCALED(pThis->unk0x58, pThis->unk0x1c);
	if (pThis->unk0x60 > 1.0f)
		accel = DIVIDED(accel, pThis->unk0x60);
	brake = -SCALED(pThis->unk0x28, pThis->unk0x5c);
	pThis->unk0x68 = SCALED(pThis->unk0x54, accel + brake);
	pThis->unk0x60 += pThis->unk0x68;
	if (pThis->unk0x60 < 0.0f)
		pThis->unk0x60 = 0.0f;
	if (pThis->unk0x60 > 400.0f)
		pThis->unk0x60 = 400.0f;
	pThis->unk0x70 -= pThis->unk0x60;
	if (g_unk0x05d50790 < 30.0f && g_unk0x05d50790 >= 15.0f && !warned) {
		static const char* const lines[] = {"ADSGBI08"};

		RestoredMessage(g_unk0x05d50378, g_unk0x05d50470, "BIP15", 200, 90);
		RestoredSay(g_unk0x05d50378, lines, 1);
		warned = 1;
	}
	if (g_unk0x05d50790 >= 30.0f)
		warned = 0;
	if (g_unk0x05d50790 < 15.0f && !g_unk0x05d5061c) {
		FUN_00421c4d(g_unk0x05d50378, "ADSGBI09", &sound);
		FUN_0041dd01(sound, -1);
		g_unk0x05d5061c = 1;
	}
	if (pThis->unk0x70 < 0.0f)
		pThis->unk0x70 = 0.0f;
	if (100.0f * g_unk0x0090cfd0 < pThis->unk0x70)
		pThis->unk0x70 = 100.0f * g_unk0x0090cfd0;
	pThis->unk0x60 += pThis->unk0x64;
	if (pThis->unk0x64 < 0.0f)
		pThis->unk0x64 += 80.0f;
	if (pThis->unk0x64 > 0.0f)
		pThis->unk0x64 = 0.0f;
	pThis->unk0x7c += pThis->unk0x60 * 0.00390625f * pThis->unk0x34 / 128.0f;
	vMove.x = PER_FRAME((float) (sin(pThis->unk0x7c) * (pThis->unk0x60 * 0.00390625f)));
	vMove.y = 0.0f;
	vMove.z = PER_FRAME((float) (cos(pThis->unk0x7c) * (pThis->unk0x60 * 0.00390625f)));
	a->unk0x50 = pThis->unk0x7c;
	from.x = vMove.x + a->unk0x0c.x;
	from.z = vMove.z + a->unk0x0c.z;
	gridRef = a->unk0x64;
	if (pThis->unk0x60 > 12.0f)
		pThis->unk0x4c -= pThis->unk0x40 * 0.015625f;
	else
		pThis->unk0x4c -= 0.4f;
	FUN_0071e91f(pThis);
	if (pThis->unk0x4c < 0.0f)
		pThis->unk0x4c = 0.0f;
	if (pThis->unk0x4c > 96.0f)
		pThis->unk0x4c = 96.0f;
	from.y = pThis->unk0x4c;
	ok = 0;
	step = 0.01f;
	tilt = FUN_008823b0(&a->unk0x0c.position, g_unk0x05d5037c);
	tilt += step;
	FUN_00882140(g_unk0x05d5037c, tilt, &mat);
	way.x = mat.m[2][0];
	way.y = mat.m[2][1];
	way.z = mat.m[2][2];
	COPY_VECTOR(pathPos, mat);
	old = *&a->unk0x0c.position;
	old.x -= vMove.x;
	old.y -= vMove.y;
	old.z -= vMove.z;
	vRay.x = vMove.x + vMove.x;
	vRay.y = vMove.y + vMove.y;
	vRay.z = vMove.z + vMove.z;
	pObject = FUN_0071e5ff(a, &vMove);
	if (pObject) {
		if (!strncmp(pObject->unk0x00, "FUEL", 4)) {
			FUN_0042a1a0(g_unk0x05d50544);
			pThis->unk0x98 = 1;
			pThis->unk0x70 += 50.0f * g_unk0x0090cfd0;
			pObject->unk0x64 = 0;
			pObject->unk0x0c.x = 0.0f;
			pObject->unk0x0c.y = 0.0f;
			pObject->unk0x0c.z = 0.0f;
			g_unk0x05d5061c = 0;
		}
		else if (!strncmp(pObject->unk0x00, "PALM", 4)) {
			FUN_004299c0(g_unk0x05d504d4, 2, 1, 1);
			FUN_004299e0(g_unk0x05d504d4);
		}
		else if (!strncmp(pObject->unk0x00, "BANP", 4)) {
			pThis->unk0x6c += 500;
			pObject->unk0x64 = 0;
			pObject->unk0x0c.x = 0.0f;
			pObject->unk0x0c.y = 0.0f;
			pObject->unk0x0c.z = 0.0f;
			FUN_0042a1a0(g_unk0x05d5055c);
			g_unk0x05d507b8 = 0;
		}
		else if (!strncmp(pObject->unk0x00, "LAND", 4)) {
			struct Vector3 ahead;
			float where;
			struct Vector3 to;

			FUN_0042a1a0(g_unk0x05d50560);
			RestoredMessage(g_unk0x05d50378, g_unk0x05d50470, "BIP8", 200, 60);
			FUN_00421c4d(g_unk0x05d50378, "ADSGBI13", &sound);
			FUN_0041dd01(sound, -1);
			pThis->unk0x88 = 0;
			pThis->unk0x8c = 0;
			pThis->unk0x90 = 0;
			pThis->unk0x94 = 0;
			COPY_POSITION(g_unk0x05d50818, a);
			g_unk0x05d50828 = pathPos;
			g_unk0x05d50838 = pThis->unk0x7c;
			where = tilt + step;
			FUN_00882140(g_unk0x05d5037c, where, &mat);
			COPY_VECTOR(ahead, mat);
			to.x = ahead.x - pathPos.x;
			to.y = ahead.y - pathPos.y;
			to.z = ahead.z - pathPos.z;
			g_unk0x05d50834 = (float) atan2(to.x, to.z);
			pThis->unk0x1c = 0.0f;
			pThis->unk0x74 -= 100;
			FUN_004114b7(250, 4);
		}
		ok = 1;
	}
	else
		ok = 1;
	if (ok) {
		a->unk0x0c.x = from.x;
		a->unk0x0c.y = from.y;
		a->unk0x0c.z = from.z;
		a->unk0x64 = gridRef;
		if (!pThis->unk0x80) {
			yaw = (float) (atan2(way.x, way.z) + pThis->unk0xa4);
			if (fabs(yaw - pThis->unk0xa0) > PI) {
				if (yaw < pThis->unk0xa0) {
					pThis->unk0xa4 += 2 * PI;
					yaw += 2 * PI;
				}
				else {
					pThis->unk0xa4 -= 2 * PI;
					yaw -= 2 * PI;
				}
			}
			pThis->unk0xa0 = yaw;
			if (yaw - pThis->unk0x7c < -0.9)
				pThis->unk0x7c = yaw + 0.9;
			if (yaw - pThis->unk0x7c > 0.9)
				pThis->unk0x7c = yaw - 0.9;
		}
	}
	if (pThis->unk0x74 < 0)
		pThis->unk0x74 = 0;
	if (pThis->unk0x60 > 32.0f)
		fAngle = pThis->unk0x60 * 0.00048828125f;
	height = -DEGREES(pThis->unk0x34) * 12.0f;
	pitch = DEGREES(pThis->unk0x40) / 4.0f;
	FUN_004221e4(&mat2, pitch, a->unk0x50 + pThis->unk0x84, 0.0f, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	FUN_00421f40(&mRoll, 0.0f, 0.0f, height);
	FUN_004225e5(&a->unk0x0c, &mat2, &mRoll);
	pThis->unk0xa8[1].unk0x00 = (pThis->unk0x34);
	pThis->unk0xa8[0].unk0x00 = (pThis->unk0x34);
	{
		int i;
		struct sUnk0071e94c_0xa8* wheel;

		wheel = pThis->unk0xa8;
		for (i = 0; i < 4; i++) {
			wheel->unk0x08 = (float) (pThis->unk0x60 * 0.00390625f * cos(wheel->unk0x00));
			wheel->unk0x04 += SCALED(wheel->unk0x10, wheel->unk0x08);
			FUN_004221e4(wheel->unk0x18, wheel->unk0x04, wheel->unk0x00, 0.0f, wheel->unk0x18->x, wheel->unk0x18->y, wheel->unk0x18->z);
			wheel++;
		}
	}
	{
		struct Vector3 pos;
		struct Vector3 behind;
		struct Matrix4* matrix;
		float delta;

		behind.x = 0.0f;
		behind.y = 6.0f;
		behind.z = -20.0f;
		matrix = &a->unk0x0c;
		delta = 0.06f;
		observer->unk0x0c.x = matrix->x;
		observer->unk0x0c.y = matrix->y + 4.0f;
		observer->unk0x0c.z = matrix->z;
		FUN_00422772(&pos, matrix, &behind);
		observer->unk0x00.x += (pos.x - observer->unk0x00.x) * delta;
		observer->unk0x00.z += (pos.z - observer->unk0x00.z) * delta;
		observer->unk0x00.y += (pos.y - observer->unk0x00.y) * 8.0f * delta;
	}
	if (!pThis->unk0x9c) {
		if (pThis->unk0x4c + 10.96f < rate)
			observer->unk0x00.y = rate;
		else
			observer->unk0x00.y = pThis->unk0x4c + 10.96f;
		if (observer->unk0x00.y > 112.0f)
			observer->unk0x00.y = 112.0f;
	}
	if (pThis->unk0x60 <= 1.0f && pThis->unk0x70 == 0.0f && !FUN_00882640(a, 978))
		g_unk0x05d507ac = 1;
	else if (pThis->unk0x9c == 1) {
		g_unk0x05d507ac = 2;
		medal = pThis->unk0x74;
		medal -= 3000;
		if (medal < 0)
			medal = 0;
		medal /= 2000;
		g_unk0x05d507ac += medal & 0xff;
		if (g_unk0x05d507ac < 3)
			g_unk0x05d507ac = 3;
	}
	else
		g_unk0x05d507ac = 0;
	return 1;
}

// FUNCTION: ISLAND2 0x0071ff01
int FUN_0071ff01(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0071e94c* pThis = (struct sUnk0071e94c*) b;

	return 1;
}

// Unused space: 64 bytes, here mat.
// FUNCTION: ISLAND2 0x0071ff1b
int FUN_0071ff1b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0071e94c* pThis = (struct sUnk0071e94c*) b;
	int i;
	struct sUnk0071dbf8* pShot;
	struct Matrix4 mat;

	pShot = pThis->unk0x118;
	FUN_0042b080(a, 0, c, d);
	for (i = 0; i < 30; i++) {
		if (pShot->unk0x50 == 1) {
			struct Matrix4 matrix;
			struct Matrix4 transform;
			struct Matrix4 turned;
			struct Matrix4 world;

			world.m[0][0] = 4.0f;
			world.m[0][1] = 0.0f;
			world.m[0][2] = 0.0f;
			world.m[0][3] = 0.0f;
			world.m[1][0] = 0.0f;
			world.m[1][1] = 4.0f;
			world.m[1][2] = 0.0f;
			world.m[1][3] = 0.0f;
			world.m[2][0] = 0.0f;
			world.m[2][1] = 0.0f;
			world.m[2][2] = 4.0f;
			world.m[2][3] = 0.0f;
			world.x = 0.0f;
			world.y = 0.0f;
			world.z = 0.0f;
			world.w = 1.0f;
			FUN_004221e4(&turned, pShot->unk0x60.x, pShot->unk0x60.y, pShot->unk0x60.z, 0.0f, 0.0f, 0.0f);
			FUN_004225e5(&matrix, &world, &turned);
			FUN_004225e5(&transform, &pShot->unk0x00, &matrix);
			FUN_00426140(pThis->unk0x18, &transform, pThis->unk0x14, 1);
			pShot->unk0x60.x += pShot->unk0x54.x;
			pShot->unk0x60.y += pShot->unk0x54.y;
			pShot->unk0x60.z += pShot->unk0x54.z;
		}
		pShot++;
	}
	return 1;
}

static const struct FilePart saved0071e94c[] = {
	FILE_PART(0x1c, struct sUnk0071e94c, unk0x1c),
	FILE_PART(0xa8, struct sUnk0071e94c, unk0xa8[0].unk0x00),
	FILE_POINTER(0xc0, struct sUnk0071e94c, unk0xa8[0].unk0x18),
	FILE_POINTER(0xdc, struct sUnk0071e94c, unk0xa8[1].unk0x18),
	FILE_POINTER(0xf8, struct sUnk0071e94c, unk0xa8[2].unk0x18),
	FILE_POINTER(0x114, struct sUnk0071e94c, unk0xa8[3].unk0x18),
	FILE_POINTER(0xdd4, struct sUnk0071e94c, unk0xdc0[0].unk0x14),
	FILE_POINTER(0xdd8, struct sUnk0071e94c, unk0xdc0[0].unk0x18),
	FILE_POINTER(0xdf0, struct sUnk0071e94c, unk0xdc0[1].unk0x14),
	FILE_POINTER(0xdf4, struct sUnk0071e94c, unk0xdc0[1].unk0x18),
	FILE_POINTER(0xe0c, struct sUnk0071e94c, unk0xdc0[2].unk0x14),
	FILE_POINTER(0xe10, struct sUnk0071e94c, unk0xdc0[2].unk0x18),
	FILE_POINTER(0xe28, struct sUnk0071e94c, unk0xdc0[3].unk0x14),
	FILE_POINTER(0xe2c, struct sUnk0071e94c, unk0xdc0[3].unk0x18),
	FILE_POINTER(0xe44, struct sUnk0071e94c, unk0xdc0[4].unk0x14),
	FILE_POINTER(0xe48, struct sUnk0071e94c, unk0xdc0[4].unk0x18),
	FILE_POINTER(0xe60, struct sUnk0071e94c, unk0xdc0[5].unk0x14),
	FILE_POINTER(0xe64, struct sUnk0071e94c, unk0xdc0[5].unk0x18),
	FILE_POINTER(0xe7c, struct sUnk0071e94c, unk0xdc0[6].unk0x14),
	FILE_POINTER(0xe80, struct sUnk0071e94c, unk0xdc0[6].unk0x18),
	FILE_POINTER(0xe98, struct sUnk0071e94c, unk0xdc0[7].unk0x14),
	FILE_POINTER(0xe9c, struct sUnk0071e94c, unk0xdc0[7].unk0x18),
	FILE_POINTER(0xeb4, struct sUnk0071e94c, unk0xdc0[8].unk0x14),
	FILE_POINTER(0xeb8, struct sUnk0071e94c, unk0xdc0[8].unk0x18),
	FILE_POINTER(0xed0, struct sUnk0071e94c, unk0xdc0[9].unk0x14),
	FILE_POINTER(0xed4, struct sUnk0071e94c, unk0xdc0[9].unk0x18)
};

// FUNCTION: ISLAND2 0x007200e0
int FUN_007200e0(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0071e94c* pThis = (struct sUnk0071e94c*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0xf10, saved0071e94c, PART_COUNT(saved0071e94c));
}

// FUNCTION: ISLAND2 0x00720105
int FUN_00720105(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0071e94c* pThis = (struct sUnk0071e94c*) a;

	LoadLayout(pThis, b, 0xf10, saved0071e94c, PART_COUNT(saved0071e94c));
	return 1;
}

// FUNCTION: ISLAND2 0x00720141
struct sUnk0041abfe* FUN_00720141(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00720141* pData = (struct sUnk00720141*) b;
	struct sUnk0071e94c* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk0071e94c*) FUN_0041c028(sizeof(struct sUnk0071e94c), 1, FILE_NAME, 1895);
		pThis->unk0x00.unk0x04 = &g_unk0x0090cfd8;
		g_unk0x05d507a8 = pThis;
	}
	else
		pThis = (struct sUnk0071e94c*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	g_unk0x009ccb08 = &a->unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	{
		struct sUnk0071e94c_0xa8* tyre;
		int number;

		tyre = pThis->unk0xa8;
		for (number = 0; number < 4; number++)
			tyre[number].unk0x18 = (struct Matrix4*) FUN_0041c028(sizeof(struct Matrix4), 1, FILE_NAME, 1925);
		for (number = 0; number < 4; number++) {
			tyre->unk0x10 = 16.2f;
			tyre->unk0x00 = 0.0f;
			tyre->unk0x04 = 0.0f;
			tyre->unk0x08 = 0.0f;
			tyre->unk0x0c = 0.0f;
			tyre->unk0x14 = 0.0f;
			tyre++;
		}
	}
	pThis->unk0x1c = 0.0f;
	pThis->unk0x20 = 160.0f;
	pThis->unk0x24 = 323.2f;
	pThis->unk0x28 = 0.0f;
	pThis->unk0x2c = 0.25f;
	pThis->unk0x30 = 0.4f;
	pThis->unk0x34 = 0.0f;
	pThis->unk0x38 = 0.5f;
	pThis->unk0x3c = 2.2f;
	pThis->unk0x40 = 0.0f;
	pThis->unk0x44 = 8.0f;
	pThis->unk0x48 = 128.0f;
	pThis->unk0x50 = 0.05f;
	pThis->unk0x54 = 1.0f;
	pThis->unk0x58 = 2.0f;
	pThis->unk0x5c = 1.0f;
	pThis->unk0x60 = 0.0f;
	pThis->unk0x68 = 0.0f;
	pThis->unk0x4c = 40.0f;
	pThis->unk0x7c = -2.33f;
	pThis->unk0x64 = 0.0f;
	pThis->unk0xa0 = -2.33f;
	pThis->unk0xa4 = 0.0f;
	pThis->unk0x98 = 1;
	pThis->unk0x6c = 1000;
	pThis->unk0x70 = 100.0f * g_unk0x0090cfd0;
	pThis->unk0x74 = 0;
	for (i = 0; i < 30; i++)
		pThis->unk0x118[i].unk0x50 = 0;
	FUN_00420990(1);
	for (g_unk0x05d50794 = 0; g_unk0x05d50794 < 40; g_unk0x05d50794++)
		g_unk0x05d5057c[g_unk0x05d50794] = FUN_004209ae(2.504f) - 1.248f;
	g_unk0x05d507b8 = 0;
	g_unk0x05d5061c = 0;
	g_unk0x05d50794 = 0;
	g_unk0x05d507ac = 0;
	FUN_0071e570();
	g_unk0x05d507a0 = 0;
	pThis->unk0x80 = 0;
	pThis->unk0x84 = 0.0f;
	g_unk0x05d507b0 = pThis->unk0x6c;
	g_unk0x05d50790 = pThis->unk0x70 / g_unk0x0090cfd0;
	g_unk0x05d507a4 = pThis->unk0x74;
	pThis->unk0x88 = 0;
	pThis->unk0x8c = 0;
	pThis->unk0x90 = 0;
	pThis->unk0x94 = 0;
	pThis->unk0xf0c = 0;
	pThis->unk0x18 = pData->unk0x04;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x78 = 0;
	pThis->unk0xedc[0].x = -0.784f;
	pThis->unk0xedc[0].y = 2.344f;
	pThis->unk0xedc[1].x = 0.784f;
	pThis->unk0xedc[1].y = 2.344f;
	pThis->unk0xedc[2].x = -4.688f;
	pThis->unk0xedc[2].y = -0.784f;
	pThis->unk0xedc[3].x = 4.688f;
	pThis->unk0xedc[3].y = -0.784f;
	pThis->unk0x9c = 0;
	g_unk0x05d50620 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0072057a
int FUN_0072057a(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0071e94c* pThis = (struct sUnk0071e94c*) b;
	struct sUnk0071e94c_0xa8* tyre;
	int i;

	tyre = pThis->unk0xa8;
	for (i = 0; i < 4; i++)
		FUN_0041c050(tyre[i].unk0x18);
	FUN_0042a1b0(g_unk0x05d50550);
	FUN_0042a1b0(g_unk0x05d50564);
	FUN_0042a1b0(g_unk0x05d5050c);
	FUN_0041c050(b);
	return 1;
}
