#include <math.h>
#include <stddef.h>
#include <string.h>

#include "Collision.h"
#include "Material2.h"
#include "maths.h"
#include "Pizza.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "seabed.h"
#include "SGBoat.h"
#include "SGGen.h"
#include "SGHeli.h"
#include "SGMFIG.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk00426290.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004431f0.h"
#include "unk008764c0.h"
#include "unk008765e0.h"
#include "unk008819f0.h"
#include "Common/CSM/c_hdrs/Manager.h"
#include "Common/CSM/c_hdrs/unk00440fe0.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\SGMFIG.c"

struct sUnk0041af55 g_unk0x00974e88 = {FUN_0087d310, FUN_0087d711, FUN_0087dc1b, FUN_0087d7d3, FUN_0087d826, FUN_0087d808};
struct sUnk0087b769 g_unk0x00974ea0[6] = {
	{113, 121, 130, 129, 0.032f},
	{113, 121, 130, 129, 0.032f},
	{113, 121, 130, 129, 0.032f},
	{113, 121, 130, 129, 0.032f},
	{-1, -1, 130, 129, 0.032f},
	{-1, -1, 130, 129, 0.032f},
};
// GLOBAL: ISLAND2 0x00974f18
int g_unk0x00974f18 = -1;
// GLOBAL: ISLAND2 0x00974f20
struct Vector3 g_unk0x00974f20 = {4.0f, 2.0f, -10.0f};
// GLOBAL: ISLAND2 0x00974f30
struct Vector3 g_unk0x00974f30 = {0.0f, 4.0f, -20.0f};

// GLOBAL: ISLAND2 0x05de1ee8
float g_unk0x05de1ee8;
// GLOBAL: ISLAND2 0x05de1ef0
struct Matrix4 g_unk0x05de1ef0;
// GLOBAL: ISLAND2 0x05de1f38
struct Matrix4 g_unk0x05de1f38;
// GLOBAL: ISLAND2 0x05de1f78
struct sUnk00401b8e* g_unk0x05de1f78;
char g_unk0x05de1f7c[252];
// GLOBAL: ISLAND2 0x05de2078
int g_unk0x05de2078;
struct sUnk00401b8e* g_unk0x05de207c;
// GLOBAL: ISLAND2 0x05de2080
struct sUnk00421226* g_unk0x05de2080;
// Groups of figures: what one of a group is told, the others are told as well.
// GLOBAL: ISLAND2 0x05de2088
struct sUnk00401b8e* g_unk0x05de2088[6][3];
// GLOBAL: ISLAND2 0x05de20d0
int g_unk0x05de20d0;
// What the figures point at: 0 for the nearest, 1 for an actor, 2 for another actor, 3 for a waypoint, 4 for the nearest of four.
// GLOBAL: ISLAND2 0x05de20d4
int g_unk0x05de20d4;
// GLOBAL: ISLAND2 0x05de20d8
struct sUnk00401b8e* g_unk0x05de20d8[4];
// GLOBAL: ISLAND2 0x05de20e8
float g_unk0x05de20e8;
int g_unk0x05de20ec;
// GLOBAL: ISLAND2 0x05de20f0
float g_unk0x05de20f0;

// FUNCTION: ISLAND2 0x0087b720
void FUN_0087b720(const char* a)
{
	g_unk0x05de2080 = FUN_00421226(a);
}

// FUNCTION: ISLAND2 0x0087b736
void FUN_0087b736()
{
	if (g_unk0x05de2080) {
		FUN_004216f7(g_unk0x05de2080);
		g_unk0x05de2080 = NULL;
	}
}

// FUNCTION: ISLAND2 0x0087b75c
void FUN_0087b75c(int a)
{
	g_unk0x05de2078 = a;
}

// FUNCTION: ISLAND2 0x0087b769
void FUN_0087b769(int a, int b, int c, int d, int e, float f)
{
	g_unk0x00974ea0[a].unk0x00 = b;
	g_unk0x00974ea0[a].unk0x04 = c;
	g_unk0x00974ea0[a].unk0x08 = d;
	g_unk0x00974ea0[a].unk0x0c = e;
	g_unk0x00974ea0[a].unk0x10 = f * 8.0f;
}

// FUNCTION: ISLAND2 0x0087b7bf
void FUN_0087b7bf(struct sUnk00401b8e* a, struct sUnk00401b8e* b, struct sUnk00401b8e* c)
{
	if (g_unk0x05de20d0 >= 6)
		return;
	g_unk0x05de2088[g_unk0x05de20d0][0] = a;
	g_unk0x05de2088[g_unk0x05de20d0][1] = b;
	g_unk0x05de2088[g_unk0x05de20d0][2] = c;
	g_unk0x05de20d0 = g_unk0x05de20d0 + 1;
}

// FUNCTION: ISLAND2 0x0087b811
void FUN_0087b811(struct sUnk00401b8e* a, int b, int c)
{
	int k;
	int j;
	int i;

	for (i = 0; i < g_unk0x05de20d0; i++) {
		for (k = 0; k < 3; k++) {
			if (g_unk0x05de2088[i][k] == a) {
				for (j = 0; j < 3; j++) {
					if (g_unk0x05de2088[i][j] && g_unk0x05de2088[i][j] != a)
						FUN_0086d549(g_unk0x05de2088[i][j]->unk0x5c, b, c);
				}
				return;
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0087b8df
void FUN_0087b8df(struct sUnk00401b8e* a, struct sUnk00401b8e* b, struct sUnk00401b8e* c, struct sUnk00401b8e* d)
{
	FUN_0087b91f();
	g_unk0x05de20e8 = 256.0f;
	g_unk0x05de20d4 = 4;
	g_unk0x05de20d8[0] = a;
	g_unk0x05de20d8[1] = b;
	g_unk0x05de20d8[2] = c;
	g_unk0x05de20d8[3] = d;
}

// FUNCTION: ISLAND2 0x0087b91f
void FUN_0087b91f()
{
	int i;

	for (i = 0; i < 4; i++)
		g_unk0x05de20d8[i] = NULL;
	g_unk0x00974f18 = -1;
	FUN_00422878(&g_unk0x05de1f38);
	g_unk0x05de20d4 = 0;
}

// FUNCTION: ISLAND2 0x0087b970
void FUN_0087b970(struct sUnk00401b8e* a, struct sUnk00401b8e* b, float c)
{
	FUN_0087b91f();
	g_unk0x05de20d4 = 2;
	g_unk0x05de20d8[0] = a;
	g_unk0x05de20e8 = c * 8.0f;
	g_unk0x05de20e8 = g_unk0x05de20e8 * g_unk0x05de20e8;
	g_unk0x05de20d8[1] = b;
}

// FUNCTION: ISLAND2 0x0087b9b0
void FUN_0087b9b0(struct sUnk00401b8e* a, float b)
{
	FUN_0087b91f();
	if (!a)
		g_unk0x05de20d4 = 0;
	else
		g_unk0x05de20d4 = 1;
	g_unk0x05de20d8[0] = a;
	g_unk0x05de20e8 = b * 8.0f;
	g_unk0x05de20e8 = g_unk0x05de20e8 * g_unk0x05de20e8;
}

// FUNCTION: ISLAND2 0x0087b9f9
void FUN_0087b9f9(int a, float b)
{
	FUN_0087b91f();
	g_unk0x05de20d4 = 3;
	g_unk0x00974f18 = a;
	g_unk0x05de20e8 = b * 8.0f;
	g_unk0x05de20e8 = g_unk0x05de20e8 * g_unk0x05de20e8;
}

// FUNCTION: ISLAND2 0x0087ba30
int FUN_0087ba30(struct sUnk00401b8e* a, float* b, float c, float d)
{
	struct Vector3 pos;
	struct sUnk0044406e* info;
	struct Vector3 vec;
	float da;
	float angle;
	struct Vector3 player;

	info = a->unk0x5c;
	*b = info->unk0x18;
	info->unk0x14 &= ~14;
	if (info->unk0x18 >= c)
		return 0;
	pos.y = a->unk0x0c.y * 0.125f;
	pos.x = a->unk0x0c.x * 0.125f;
	pos.z = a->unk0x0c.z * 0.125f;
	player.y = g_unk0x009ccb00->unk0x0c.y * 0.125f;
	player.x = g_unk0x009ccb00->unk0x0c.x * 0.125f;
	player.z = g_unk0x009ccb00->unk0x0c.z * 0.125f;
	vec.x = player.x - pos.x;
	vec.y = player.y - pos.y;
	vec.z = player.z - pos.z;
	angle = (float) atan2(vec.x, vec.z);
	WRAP_ANGLE(angle);
	WRAP_ANGLE(a->unk0x50);
	da = angle - a->unk0x50;
	WRAP_ANGLE(da);
	da = FABS(da);
	if (da > PI)
		da = PI * 2.0f - da;
	if (da < d) {
		info->unk0x14 |= 2;
		return 2;
	}
	if (da - d < d) {
		info->unk0x14 |= 8;
		return 8;
	}
	info->unk0x14 |= 4;
	return 4;
}

// FUNCTION: ISLAND2 0x0087bc66
void FUN_0087bc66(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c)
{
	float y;
	struct sUnk0044406e* info;
	unsigned int i;
	struct Vector3 offset;
	struct sUnk0044406e* other;

	info = a->unk0x5c;
	if (info->unk0x0c & 64) {
		for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
			if (!(g_unk0x00975e44[i].unk0x60 & 64)) {
				other = g_unk0x00975e44[i].unk0x5c;
				if (other && other->unk0x0c & 64 && other != info) {
					offset.x = a->unk0x0c.x - g_unk0x00975e44[i].unk0x0c.x;
					offset.y = a->unk0x0c.y - g_unk0x00975e44[i].unk0x0c.y;
					offset.z = a->unk0x0c.z - g_unk0x00975e44[i].unk0x0c.z;
					if (FABS(offset.x) < 0.1 && FABS(offset.z) < 0.1 && offset.y < 0.0f) {
						b->unk0x36 = 0;
						b->unk0x48 = 0.0f;
						a->unk0x0c.y = g_unk0x00975e44[i].unk0x0c.y + 2.0f;
					}
				}
			}
		}
	}
	if (FUN_00876808(info)) {
		b->unk0x48 = 0.0f;
		b->unk0x36 = 0;
	}
	else {
		y = ACTOR_HEIGHT(a);
		b->unk0x36 = 1;
		y -= b->unk0x48;
		if (y < g_unk0x05de1ca0) {
			y = g_unk0x05de1ca0;
			b->unk0x48 = 0.0f;
		}
		a->unk0x0c.y = y;
		b->unk0x48 += PER_FRAME(g_unk0x00974ea0[b->unk0x28].unk0x10);
		if (b->unk0x48 > 4.0f)
			b->unk0x48 = 4.0f;
	}
}

// FUNCTION: ISLAND2 0x0087be7c
int FUN_0087be7c(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c)
{
	float dy;
	int ok;
	float height;
	struct sUnk0044406e* info;
	int hit;

	info = a->unk0x5c;
	if (c & 0x40000000)
		return 0;
	if (!(info->unk0x0c & 64) && info->unk0x18 < 1.6384f && a->unk0x0c.y + 2.4f < g_unk0x009ccb00->unk0x0c.y)
		return 0;
	if (!FUN_00875843(a, &height)) {
		if (!(c & 0x2000))
			return 0;
		hit = 0;
	}
	else {
		hit = 1;
		if (!(c & 0x2000)) {
			c = FUN_0041153b(b->unk0x00.unk0x00, 0x3000);
			if (g_unk0x00974ea0[b->unk0x28].unk0x00 >= 0) {
				dy = height - a->unk0x0c.y;
				b->unk0x32 = FUN_0042332b(a->unk0x08);
				a->unk0x60 &= ~64;
				if (dy > 2.0f)
					FUN_004232a3(a->unk0x08, g_unk0x00974ea0[b->unk0x28].unk0x00, 0.0f);
				else
					FUN_004232a3(a->unk0x08, g_unk0x00974ea0[b->unk0x28].unk0x04, 0.0f);
			}
		}
	}
	if (g_unk0x00974ea0[b->unk0x28].unk0x00 == -1) {
		if (!hit && c & 0x2000)
			c = FUN_0041158c(b->unk0x00.unk0x00, 0x2000);
		return 0;
	}
	if (hit)
		FUN_0042336a(a->unk0x08, 1.0f);
	else {
		ok = FUN_0042336a(a->unk0x08, 1.0f);
		if (ok) {
			a->unk0x60 |= 64;
			c = FUN_0041158c(b->unk0x00.unk0x00, 0x2000);
			FUN_004232a3(a->unk0x08, b->unk0x32, 0.0f);
		}
	}
	return hit;
}

// FUNCTION: ISLAND2 0x0087c0a3
int FUN_0087c0a3(struct sUnk00401b8e* a, struct sUnk0087d84e* b, struct sUnk0044406e* c, int d)
{
	int n;
	float rnd;
	struct Vector3 vec;
	float angle;
	int end;
	struct sUnk0044406e* ai;
	float time;
	float speed;

	if (g_unk0x00975e80 & 64) {
		b->unk0x54 = -1.0f;
		FUN_0041153b(94, 256);
		if (FUN_00411495(9))
			FUN_0041ddd0(0);
		end = 1;
	}
	else if (b->unk0x5c >= 0) {
		end = 0;
		if (FUN_0041dd9c() == 1) {
			FUN_0041dd01(b->unk0x5c, b->unk0x60);
			b->unk0x5c = -1;
			b->unk0x60 = -1;
		}
	}
	else {
		b->unk0x54 -= PER_FRAME(1.0f);
		if (b->unk0x54 < 30.0f) {
			if (FUN_00411495(9))
				end = FUN_0041dd9c();
			else if (b->unk0x54 < 0.0f)
				end = 1;
			else
				end = 0;
			if (end == 1) {
				if (b->unk0x4c & 2) {
					if (b->unk0x54 > 15.0f)
						b->unk0x54 = 15.0f;
				}
				else
					b->unk0x54 = -1.0f;
			}
		}
		else
			end = 0;
	}
	if (b->unk0x38) {
		b->unk0x38 = 0;
		FUN_0041b8b1(a, g_unk0x009ccb00->unk0x50 + PI, 1, 3.2f, &g_unk0x00974f20);
	}
	if (b->unk0x4c & 2) {
		angle = a->unk0x50;
		COPY_POSITION(vec, a);
		FUN_00447390(c->unk0x10, &vec, &angle, &speed);
		a->unk0x50 = angle;
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, vec.x, vec.y, vec.z);
		if (b->unk0x54 < 15.0f)
			FUN_0042324d(a->unk0x08, 29.0f - b->unk0x54);
		else {
			time = FUN_0042333f(a->unk0x08);
			if (time < 15.0f)
				FUN_0042336a(a->unk0x08, 1.0f);
		}
	}
	else
		FUN_0042336a(a->unk0x08, 1.0f);
	if (b->unk0x54 <= 2.0f) {
		b->unk0x4c &= ~2;
		FUN_004474a2(c->unk0x10, NULL);
	}
	if (end != 1) {
		g_unk0x05de20f0 -= PER_FRAME(1.0f);
		if (g_unk0x05de20f0 <= 0.0f) {
			rnd = FUN_004209ae(100.0f);
			if (rnd > 95.0f) {
				g_unk0x05de20f0 = 2.0f;
				n = (int) FUN_004209ae(4.0f);
				FUN_00426290(a->unk0x04, n + 6);
			}
			else {
				g_unk0x05de20f0 = 6.0f;
				n = (int) FUN_004209ae(6.0f);
				FUN_00426290(a->unk0x04, n);
			}
		}
		return 1;
	}
	if (!(FUN_00411495(94) & 16)) {
		FUN_004232a3(g_unk0x009ccb00->unk0x08, 27, 0.0f);
		g_unk0x009749b8 = 27;
		FUN_004114b7(94, 1);
	}
	g_unk0x05d3fde0.unk0x68.unk0x04[0] = 0;
	g_unk0x05d3fde0.unk0x138.unk0x04[0] = 0;
	g_unk0x05d3fde0.unk0x208.unk0x04[0] = 0;
	g_unk0x05d3fde0.unk0x2d8.unk0x04[0] = 0;
	ai = g_unk0x009ccb00->unk0x5c;
	FUN_004232a3(a->unk0x08, b->unk0x32, 0.0f);
	ai->unk0x0c |= 2;
	FUN_00441126(0);
	b->unk0x58++;
	if (b->unk0x58 > 1)
		b->unk0x58 = 0;
	FUN_004450c0(0);
	FUN_00426290(a->unk0x04, g_unk0x05de2078);
	FUN_0041b8b1(g_unk0x009ccb00, g_unk0x009ccb00->unk0x50, 2, 3.2f, &g_unk0x00974f30);
	g_unk0x008929ac = g_unk0x008929c8;
	return 0;
}

// FUNCTION: ISLAND2 0x0087c534
int FUN_0087c534(struct Matrix4** a, struct sUnk00401b8e* b)
{
	int gameFlags;
	struct sUnk0044406e* target;
	int found = UNSET_INT;
	struct sUnk0044406e* pAi;
	struct Vector3 loc;
	unsigned int i;
	float nearestDist;
	struct sUnk0087d84e* figure;
	unsigned int bestWay;
	int bestActor;
	float dist;
	float bestRange;
	struct Vector3 diff;

	bestActor = -1;
	bestWay = -1;
	bestRange = 1e38f;
	nearestDist = 1e38f;
	gameFlags = FUN_00411495(94);
	if (gameFlags & 8 && g_unk0x05de1eca != -1) {
		if (g_unk0x05de20d4 != 2) {
			if (g_unk0x05de1eca == -3) {
				for (i = 0; i < g_unk0x05de1e14; i++) {
					if (g_unk0x05de1e50[i])
						continue;
					FUN_004478a9(g_unk0x05de1e2c[i], g_unk0x05de1e18[i], &loc);
					diff.x = loc.x - b->unk0x0c.x;
					diff.y = loc.y - b->unk0x0c.y;
					diff.z = loc.z - b->unk0x0c.z;
					dist = diff.x * diff.x + diff.z * diff.z;
					if (dist < nearestDist) {
						nearestDist = dist;
						bestWay = i;
					}
				}
			}
			if (g_unk0x05de1eca == -2) {
				for (i = 0; i < g_unk0x05de1eb9; i++) {
					if (g_unk0x05de1ecc[i])
						continue;
					FUN_004478a9(g_unk0x05de1eb4[i], g_unk0x05de1ea4[i], &loc);
					diff.x = loc.x - b->unk0x0c.x;
					diff.y = loc.y - b->unk0x0c.y;
					diff.z = loc.z - b->unk0x0c.z;
					dist = diff.x * diff.x + diff.z * diff.z;
					if (dist < nearestDist) {
						nearestDist = dist;
						bestWay = i;
					}
				}
			}
			if (bestWay >= 0) {
				FUN_004478a9(1, bestWay, &g_unk0x05de1f38.position);
				*a = &g_unk0x05de1f38;
				return 1;
			}
		}
		else {
			*a = &g_unk0x05de20d8[0]->unk0x0c;
			return 1;
		}
	}
	if (g_unk0x05de20d4 == 2) {
		*a = &g_unk0x05de20d8[1]->unk0x0c;
		return 1;
	}
	if (g_unk0x05de20d4 == 1) {
		pAi = g_unk0x05de20d8[0]->unk0x5c;
		if (!pAi)
			found = 1;
		else if (pAi->unk0x18 > g_unk0x05de20e8)
			found = 1;
		else
			found = 0;
		*a = &g_unk0x05de20d8[0]->unk0x0c;
		found = 1;
	}
	else if (g_unk0x05de20d4 == 3) {
		FUN_004478a9(1, g_unk0x00974f18, &g_unk0x05de1f38.position);
		*a = &g_unk0x05de1f38;
	}
	else if (g_unk0x05de20d4 == 4) {
		bestRange = 1e38f;
		bestActor = -1;
		for (i = 0; i < 4; i++) {
			if (g_unk0x05de20d8[i]->unk0x60 & 2) {
				pAi = g_unk0x05de20d8[i]->unk0x5c;
				if (pAi && pAi->unk0x18 < bestRange) {
					bestRange = pAi->unk0x18;
					bestActor = i;
				}
			}
		}
		if (bestActor >= 0) {
			*a = &g_unk0x05de20d8[bestActor]->unk0x0c;
			found = 1;
		}
		else
			found = 0;
	}
	else {
		for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
			if (!(g_unk0x00975e44[i].unk0x60 & 2))
				continue;
			if (!g_unk0x00975e44[i].unk0x5c)
				continue;
			if (&g_unk0x00975e44[i] == b)
				continue;
			pAi = g_unk0x00975e44[i].unk0x5c;
			if (!(pAi->unk0x0c & 80))
				continue;
			if (pAi->unk0x18 < bestRange && pAi->unk0x18 > 8.0f && pAi->unk0x00 && pAi->unk0x00->unk0x04 == &g_unk0x00974e88) {
				figure = (struct sUnk0087d84e*) pAi->unk0x00;
				if (!figure->unk0x50)
					continue;
				bestRange = pAi->unk0x18;
				bestActor = i;
				target = pAi;
			}
		}
		if (bestActor >= 0) {
			*a = &g_unk0x00975e44[bestActor].unk0x0c;
			found = 1;
		}
		else
			found = 0;
	}
	return found;
}

// FUNCTION: ISLAND2 0x0087c9c0
void FUN_0087c9c0(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c)
{
	float len;
	struct Vector3 vec;
	float angle;

	vec.x = a->unk0x0c.x - g_unk0x009ccb00->unk0x0c.x;
	vec.y = a->unk0x0c.y - g_unk0x009ccb00->unk0x0c.y;
	vec.z = a->unk0x0c.z - g_unk0x009ccb00->unk0x0c.z;
	angle = (float) atan2(vec.x, vec.z);
	if (!(FUN_00411495(94) & 16)) {
		WRAP_ANGLE(angle);
		g_unk0x009ccb00->unk0x50 = angle;
		FUN_004220a1(&g_unk0x009ccb00->unk0x0c, 0.0f, g_unk0x009ccb00->unk0x50, 0.0f);
		FUN_0086e6a0(g_unk0x009ccb00);
	}
	vec.y = 0.0f;
	len = (float) sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
	if (len < 1.28f) {
		len = 1.28f - len;
		if (!b->unk0x37) {
			COPY_POSITION(b->unk0x3c, a);
		}
		b->unk0x37 = 1;
		COPY_ROW(vec, a->unk0x0c, 2);
		vec.x *= len;
		vec.y *= len;
		vec.z *= len;
		a->unk0x0c.x -= vec.x;
		a->unk0x0c.y -= vec.y;
		a->unk0x0c.z -= vec.z;
	}
	if (!(FUN_00411495(94) & 16))
		FUN_004114b7(94, 1);
}

// FUNCTION: ISLAND2 0x0087cba2
void FUN_0087cba2(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c)
{
	struct Vector3 bottom;
	int id;
	int next;
	struct Vector3 start;
	unsigned int i;
	struct sUnk0044406e* info;
	struct Matrix4* pMat;
	float floor;
	char key[8];
	struct Vector3 surface;
	int bestOne;
	struct sUnk0044406e* hero;
	int look;
	char letter;
	float best;
	char* ptr;
	struct Vector3 fall;

	bestOne = -1;
	info = a->unk0x5c;
	best = 1e38f;
	hero = g_unk0x009ccb00->unk0x5c;
	look = 1;
	if (FUN_00441102() || g_unk0x05de20ec)
		return;
	g_unk0x05de20f0 = 0.0f;
	g_unk0x008929ac = 4.0f;
	b->unk0x4c &= ~2;
	b->unk0x4c |= 64;
	b->unk0x32 = FUN_0042332b(a->unk0x08);
	b->unk0x54 = 90.0f;
	FUN_00441126(1);
	hero->unk0x0c &= ~2;
	if (!(FUN_00411495(94) & 16)) {
		start.x = g_unk0x009ccb00->unk0x0c.x;
		start.y = g_unk0x009ccb00->unk0x0c.y + 4.0f;
		start.z = g_unk0x009ccb00->unk0x0c.z;
		floor = FUN_00881a12(&g_unk0x009ccb00->unk0x0c.position, 4.0f);
		if (floor < -80.0f) {
			floor = g_unk0x009ccb00->unk0x0c.y;
			fall.x = 0.0f;
			fall.y = -160.0f;
			fall.z = 0.0f;
		}
		else {
			fall.x = fall.z = 0.0f;
			fall.y = floor - start.y;
		}
		g_unk0x009d0cf4 = 1;
		if (FUN_00428a60(g_unk0x009ccb00, &start, &fall, &surface, &bottom, 67))
			g_unk0x009ccb00->unk0x0c.y = bottom.y;
		else
			g_unk0x009ccb00->unk0x0c.y = floor;
	}
	b->unk0x38 = 1;
	b->unk0x59++;
	if (b->unk0x59 < 0)
		b->unk0x59 = 0;
	if (!(FUN_00411495(94) & 16)) {
		FUN_004232a3(g_unk0x009ccb00->unk0x08, 120, 0.0f);
		g_unk0x009749b8 = 120;
	}
	if (b->unk0x58 < 1) {
		FUN_004232a3(a->unk0x08, g_unk0x00974ea0[b->unk0x28].unk0x08, 0.0f);
		look = 0;
	}
	if (g_unk0x00974ea0[b->unk0x28].unk0x0c == -1) {
		b->unk0x58 = 0;
		FUN_004232a3(a->unk0x08, g_unk0x00974ea0[b->unk0x28].unk0x08, 0.0f);
		look = 0;
	}
	for (i = 0; i < 4; i++)
		key[i] = a->unk0x00[i];
	key[5] = '\0';
	letter = b->unk0x58 * 2 + 'A';
	key[4] = letter;
	ptr = FUN_00421c4d(g_unk0x05de2080, key, &id);
	if (strcmp(key, ptr))
		strcpy(g_unk0x05de1f7c, ptr);
	else
		g_unk0x05de1f7c[0] = '\0';
	letter++;
	key[4] = letter;
	ptr = FUN_00421c4d(g_unk0x05de2080, key, &next);
	if (strcmp(key, ptr))
		strcat(g_unk0x05de1f7c, ptr);
	else
		next = -1;
	if (FUN_00411495(9)) {
		if (FUN_0041dd9c() == 1) {
			FUN_0041dd01(id, next);
			b->unk0x5c = -1;
			b->unk0x60 = -1;
		}
		else {
			b->unk0x5c = id;
			b->unk0x60 = next;
		}
		FUN_0041dd4e();
	}
	else {
		b->unk0x5c = -1;
		b->unk0x60 = -1;
	}
	if (FUN_00411495(0))
		FUN_004441ec(g_unk0x05de1f7c);
	FUN_004450c0(1);
	g_unk0x05de1ef0 = a->unk0x0c;
	if (!look)
		return;
	if (FUN_0087c534(&pMat, a)) {
		FUN_004474a2(info->unk0x10, (struct Vector3*) &pMat->x);
		FUN_004232a3(a->unk0x08, g_unk0x00974ea0[b->unk0x28].unk0x0c, 0.0f);
		b->unk0x4c |= 2;
	}
	else
		b->unk0x58 = 0;
}

// FUNCTION: ISLAND2 0x0087cfff
void FUN_0087cfff(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c)
{
	float range;
	struct sUnk0044406e* info;
	int side;
	int set;
	int rem;

	range = -1.0f;
	set = 0;
	rem = 0;
	info = a->unk0x5c;
	if (b->unk0x4c & 64)
		return;
	side = FUN_0087ba30(a, &range, b->unk0x18, DEGREES(60));
	if (range > b->unk0x14) {
		if (b->unk0x58 > 0)
			b->unk0x58 = 0;
	}
	else {
		if (!(c & 0x20000) && info->unk0x0c & 16 && a->unk0x60 & 2)
			FUN_0041153b(12, 1);
		if (b->unk0x4c & 16)
			side = 2;
	}
	if (side) {
		if (side == 2) {
			if (range < b->unk0x14) {
				b->unk0x4c |= 16;
				if (g_unk0x00975e80 & 64 && g_unk0x05de1f78 == a && !(c & 0x20000)) {
					if (g_unk0x05de1e7c >= 0)
						g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 &= ~2;
					FUN_0087c9c0(a, b, c);
					if (b->unk0x52 >= 0 && !(c & 0x40000)) {
						FUN_004410dc(b->unk0x52);
						b->unk0x52 = -10;
					}
					else
						FUN_0087cba2(a, b, c);
				}
				set = 0x500;
				rem = 0x200;
			}
			else if (range < b->unk0x18)
				set = 0x700;
			else {
				b->unk0x4c &= ~48;
				rem = 0x600;
			}
		}
		else {
			if (range < b->unk0x14) {
				if ((c & b->unk0x1c) == b->unk0x1c) {
					if (g_unk0x00975e80 & 64 && g_unk0x05de1f78 == a) {
						if (FUN_0042a190(b->unk0x20) == 2)
							FUN_0042a1a0(b->unk0x20);
						set = 0xd00;
					}
					else
						rem = 0x400;
				}
				else {
					if (g_unk0x00975e80 & 64 && g_unk0x05de1f78 == a) {
						set = 0x500;
						rem = 0x200;
					}
					else
						set = 0x700;
				}
			}
			else {
				rem = 0x600;
				b->unk0x4c &= ~48;
			}
		}
	}
	else {
		rem = 0x600;
		b->unk0x4c &= ~48;
	}
	if ((c & set) != set)
		c = FUN_0041153b(b->unk0x00.unk0x00, set);
	if (c & rem)
		c = FUN_0041158c(b->unk0x00.unk0x00, rem);
}

// FUNCTION: ISLAND2 0x0087d310
int FUN_0087d310(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0087d84e* info;
	struct Vector3 move;
	struct Vector3 offset;
	int flags;

	info = (struct sUnk0087d84e*) b;
	if (d & 0x4000) {
		a->unk0x60 &= ~2;
		return 1;
	}
	if (!(a->unk0x60 & 2))
		return 1;
	if (info->unk0x52 == -10)
		info->unk0x52 = -20;
	else if (info->unk0x52 == -20) {
		info->unk0x52 = -30;
		if (info->unk0x50) {
			FUN_004114ea(166, 1000);
			FUN_004114ea(18, 1000);
			if (info->unk0x50 == 2) {
				FUN_004410dc(FUN_00411495(173) + 26);
				FUN_004114ea(173, 1);
				FUN_004114ea(79, -1);
			}
			info->unk0x50 = 0;
		}
		if (info->unk0x2a == 176) {
			d = FUN_0041153b(info->unk0x00.unk0x00, 0x40003);
			FUN_0087b811(a, 3, 0);
		}
		else {
			d = FUN_0041153b(info->unk0x00.unk0x00, 0x40001);
			FUN_0087b811(a, 1, 0);
		}
		switch (info->unk0x2c) {
		case 1:
			FUN_004114b7(info->unk0x2a, 1);
			break;
		case 2:
			FUN_004114ea(info->unk0x2a, 1);
			break;
		case 3:
			FUN_004114ea(info->unk0x2a, -1);
			if (info->unk0x2a == 176)
				FUN_0041153b(info->unk0x00.unk0x00, 0x8000);
			break;
		}
	}
	if (info->unk0x37 && c->unk0x18 > 4.3264f) {
		COPY_VECTOR(a->unk0x0c, info->unk0x3c);
		info->unk0x37 = 0;
	}
	offset.x = offset.z = move.x = move.z = 0.0f;
	if (info->unk0x36)
		move.y = -(PER_FRAME(info->unk0x48) + 4.0f);
	else
		move.y = -4.4f;
	offset.y = 4.0f;
	if (c->unk0x0c & 64)
		flags = 3;
	else
		flags = 67;
	if (info->unk0x36) {
		FUN_008765e0(c);
		FUN_008765f4(c, &offset, &move, flags, 0x2110);
	}
	else
		FUN_008765f4(c, &offset, &move, flags, 0xa110);
	if (d & 0x2000) {
		if (g_unk0x00974ea0[info->unk0x28].unk0x00 >= 0)
			return 1;
		return 2;
	}
	if (g_unk0x00975e80 & 64) {
		if (FUN_00441102() || g_unk0x05de20ec || !(FUN_00411495(94) & 17)) {
			g_unk0x05de1ee8 = -1.0f;
			g_unk0x05de1f78 = NULL;
		}
		else if (!(c->unk0x0c & 64)) {
			if (info->unk0x4c & 64) {
				g_unk0x05de1ee8 = 0.0f;
				g_unk0x05de1f78 = a;
			}
			else if (c->unk0x18 < g_unk0x05de1ee8) {
				g_unk0x05de1ee8 = c->unk0x18;
				g_unk0x05de1f78 = a;
			}
		}
	}
	if (info->unk0x4c & 64) {
		if (!FUN_0087c0a3(a, info, c, d)) {
			info->unk0x4c &= ~64;
			g_unk0x05de20ec = 0;
			FUN_0041158c(94, 256);
		}
		return 1;
	}
	return 2;
}

// FUNCTION: ISLAND2 0x0087d711
int FUN_0087d711(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0087d84e* info;
	int flags;

	info = (struct sUnk0087d84e*) b;
	flags = FUN_00411495(info->unk0x00.unk0x00);
	FUN_0087bc66(a, info, flags);
	if (!(a->unk0x60 & 1)) {
		if (flags & 0xe00)
			FUN_0041158c(info->unk0x00.unk0x00, 0xe00);
		return 1;
	}
	if (FUN_0087be7c(a, info, flags))
		return 1;
	FUN_0087cfff(a, info, flags);
	if (flags & 0x20000)
		FUN_0041158c(info->unk0x00.unk0x00, 0x20000);
	return 1;
}

// FUNCTION: ISLAND2 0x0087d7d3
int FUN_0087d7d3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0087d84e* info;

	info = (struct sUnk0087d84e*) b;
	FUN_0042b080(a, b, c, d);
	g_unk0x05de1ee8 = 256.0f;
	return 1;
}

// FUNCTION: ISLAND2 0x0087d808
int FUN_0087d808(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0087d84e* info;

	info = (struct sUnk0087d84e*) a;
	*b = &info->unk0x30;
	return SAVED_SIZE(struct sUnk0087d84e, unk0x30);
}

// FUNCTION: ISLAND2 0x0087d826
int FUN_0087d826(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0087d84e* info;

	info = (struct sUnk0087d84e*) a;
	memcpy(&info->unk0x30, b, SAVED_SIZE(struct sUnk0087d84e, unk0x30));
	return 1;
}

// FUNCTION: ISLAND2 0x0087d84e
struct sUnk0041abfe* FUN_0087d84e(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0087d84e* me;
	struct Vector3 ray;
	struct Vector3 from;
	struct sUnk0044406e* info;
	int varFlags;
	float h;
	struct sUnk0087d84eB* params;
	struct Vector3 end;
	struct Vector3 norm;

	params = (struct sUnk0087d84eB*) b;
	info = a->unk0x5c;
	varFlags = FUN_00411495(d);
	if (!c) {
		me = (struct sUnk0087d84e*) FUN_0041c028(sizeof(struct sUnk0087d84e), 1, FILE_NAME, 1476);
		me->unk0x00.unk0x04 = &g_unk0x00974e88;
	}
	else
		me = (struct sUnk0087d84e*) c;
	me->unk0x00.unk0x00 = d;
	me->unk0x00.unk0x0c = e;
	me->unk0x00.unk0x0e = f;
	FUN_0042b2c0(a, 1);
	a->unk0x60 |= 64;
	g_unk0x05de1f30 = 0.0f;
	g_unk0x05de1ee8 = 1e38f;
	g_unk0x05de1f78 = NULL;
	me->unk0x24 = params->unk0x1c;
	me->unk0x25 = params->unk0x1d;
	me->unk0x26 = params->unk0x1e;
	me->unk0x27 = params->unk0x1f;
	if (params->unk0x04 < 0.0f)
		me->unk0x14 = params->unk0x04;
	else {
		me->unk0x14 = params->unk0x04 * 8.0f;
		me->unk0x14 = SQUARE(me->unk0x14);
	}
	me->unk0x18 = params->unk0x08 * 8.0f;
	me->unk0x18 = SQUARE(me->unk0x18);
	me->unk0x48 = 5.0f;
	me->unk0x4c = 0;
	me->unk0x1c = params->unk0x0c;
	me->unk0x28 = params->unk0x28;
	me->unk0x36 = 0;
	me->unk0x59 = 0;
	me->unk0x37 = 0;
	me->unk0x38 = 0;
	if (varFlags & 0x40000) {
		me->unk0x50 = 0;
		me->unk0x52 = -1;
	}
	else {
		me->unk0x50 = params->unk0x00;
		me->unk0x52 = params->unk0x20;
	}
	me->unk0x2a = params->unk0x2a;
	me->unk0x2c = params->unk0x2c;
	me->unk0x58 = 0;
	COPY_POSITION(from, a);
	if (params->unk0x10 >= 0)
		FUN_004232a3(a->unk0x08, params->unk0x10, 0.0f);
	info->unk0x10 = FUN_00447a0f(1, a, params->unk0x14);
	FUN_00446ec6(info->unk0x10, 0.016666666f);
	FUN_00446796(info->unk0x10, params->unk0x24);
	FUN_00446fe4(info->unk0x10, DEGREES(30));
	FUN_0044706a(info->unk0x10, 0.2f);
	FUN_0044708d(info->unk0x10, 0.75f);
	FUN_004470f6(info->unk0x10, 0.25f);
	FUN_00446ca4(info->unk0x10, a);
	me->unk0x20 = FUN_0042a180(params->unk0x18);
	COPY_POSITION(from, a);
	ray.x = ray.z = 0.0f;
	ray.y = -128.0f;
	from.y += 4.0f;
	h = FUN_00881a12(&from, 0.0f);
	if (h > -1e38f)
		ray.y = h - from.y;
	g_unk0x009d0cf4 = 1;
	if (FUN_00428a60(a, &from, &ray, &norm, &end, 1)) {
		a->unk0x0c.y = end.y;
		a->unk0x0c.x = end.x;
		a->unk0x0c.z = end.z;
	}
	else if (h > -1e38f)
		a->unk0x0c.y = h;
	FUN_0042b150(a, 255, 1);
	return (struct sUnk0041abfe*) me;
}

// FUNCTION: ISLAND2 0x0087dc1b
int FUN_0087dc1b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0087d84e* info;
	struct sUnk0044406e* ai;

	info = (struct sUnk0087d84e*) b;
	ai = a->unk0x5c;
	FUN_004466fb(ai->unk0x10);
	g_unk0x05de20d0 = 0;
	g_unk0x05de207c = NULL;
	FUN_0087b91f();
	g_unk0x05de20ec = 0;
	FUN_00441126(0);
	g_unk0x05de2078 = 0;
	FUN_0041c050(b);
	return 1;
}
