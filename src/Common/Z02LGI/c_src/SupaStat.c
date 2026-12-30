#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/CSM/c_hdrs/Manager.h"
#include "Common/CSM/c_hdrs/unk00440fe0.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"
#include "Common/Z01BPK/c_hdrs/skate.h"
#include "Common/Z02LGI/c_hdrs/SupaStat.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "compiler.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "maths.h"
#include "PCDBG_File.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGBoat.h"
#include "SGHeli.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "seabed.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk0087ea40.h"
#include "unk00881810.h"
#include "unk008819f0.h"
#include "vectormaths.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\SupaStat.c"

#define RANGE(value) ((value) * g_unk0x008ba3f0)

float g_unk0x05d4a3b4;
int g_unk0x05d4a3b8;
int g_unk0x05d4a3bc;
int g_unk0x05d4a3c0;
struct sUnk0041af55 g_unk0x008ba3d8 = {FUN_004d5453, FUN_004d689f, FUN_004d6b6b, FUN_004d68e2, FUN_004d6943, FUN_004d691e};
float g_unk0x008ba3f0 = 15.0f;
float g_unk0x008ba3f4 = 1.6f;
float g_unk0x008ba3f8 = 10.24f;
int g_unk0x008ba3fc[10] = {105, 97, 99, 101, 96, 98, 100, 102, 103, 104};
int g_unk0x008ba424[5] = {14, 15, 21, 41, 46};
struct Vector3 g_unk0x008ba438 = {0.0f, 10.0f, -14.0f};
struct Vector3 g_unk0x008ba448 = {0.0f, 0.0f, -14.0f};
struct sUnk0041af55 g_unk0x008ba458 = {FUN_004d6d30, FUN_004d78f2, FUN_004d7f7a, FUN_004d7ad3, FUN_004d7be8, FUN_004d7b0f};
int g_unk0x008ba470[5] = {95, 97, 99, 101, 105};
struct Vector3 g_unk0x008ba488 = {1.0f, 4.5f, -6.5f};
float g_unk0x008ba494 = -0.78539395f;
struct Vector3 g_unk0x008ba498 = {0.0f, 3.6f, -16.0f};
float g_unk0x008ba4a4 = 0.075f;

// FUNCTION: ISLAND2 0x004d44c0
void FUN_004d44c0()
{
	FUN_0042a1b0(g_unk0x05d50e9c);
	FUN_0042a1b0(g_unk0x05d50e8c);
	FUN_0042a1b0(g_unk0x05d50ea4);
	FUN_0042a1b0(g_unk0x05d50e88);
	FUN_0042a1b0(g_unk0x05d50e98);
	FUN_0042a1b0(g_unk0x05d50e94);
	FUN_0042a1b0(g_unk0x05d50e84);
	FUN_0042a1b0(g_unk0x05d50e90);
}

// FUNCTION: ISLAND2 0x004d4541
DIVIDES_BY_ZERO void FUN_004d4541(struct sUnk00401b8e* a, struct sUnk004d5453* b)
{
	float distance;
	float s;
	float diffPitch;
	float yRot;
	float dist;
	float dYaw;
	struct Vector3 offset;
	float cosine;
	struct Vector3 place;
	float pitch;
	struct Vector3 pos;

	FUN_004478a9(3, b->unk0x2c, &place);
	offset.x = place.x - a->unk0x0c.x;
	offset.y = place.y - a->unk0x0c.y;
	offset.z = place.z - a->unk0x0c.z;
	dist = offset.x * offset.x + (offset.y * offset.y) + (offset.z * offset.z);
	if (dist < g_unk0x008ba3f8) {
		b->unk0x2c = FUN_00447890(3, b->unk0x2c, b->unk0x28);
		b->unk0x30 = FUN_00447890(3, b->unk0x2c, b->unk0x28);
		b->unk0x3a = 4;
		if (b->unk0x2c == b->unk0x30) {
			b->unk0x38 = 4;
			return;
		}
		FUN_004478a9(3, b->unk0x2c, &place);
		offset.x = place.x - a->unk0x0c.x;
		offset.y = place.y - a->unk0x0c.y;
		offset.z = place.z - a->unk0x0c.z;
	}
	else if (RANGE(b->unk0x34) * RANGE(b->unk0x34) > dist) {
		b->unk0x2c = FUN_00447890(3, b->unk0x2c, b->unk0x28);
		b->unk0x30 = FUN_00447890(3, b->unk0x2c, b->unk0x28);
		b->unk0x3a = 7;
		b->unk0x44 = 0.0f;
	}
	distance = FUN_004209e7(offset.x * offset.x + (offset.z * offset.z));
	yRot = atan2(offset.x, offset.z);
	pitch = atan2(-offset.y, distance);
	dYaw = yRot - a->unk0x50;
	diffPitch = pitch - a->unk0x4c;
	a->unk0x54 = diffPitch;
	if (b->unk0x3a & 3) {
		if (FABS(dYaw) < b->unk0x40) {
			a->unk0x50 = yRot;
			b->unk0x3a &= ~1;
		}
		else if (-b->unk0x40 * g_unk0x008a0850 > dYaw)
			a->unk0x50 += PER_FRAME(b->unk0x40);
		else
			a->unk0x50 -= PER_FRAME(b->unk0x40);
		if (FABS(diffPitch) < b->unk0x3c) {
			a->unk0x4c = pitch;
			b->unk0x3a &= ~2;
		}
		else if (-b->unk0x3c * g_unk0x008a0850 > diffPitch)
			a->unk0x4c += PER_FRAME(b->unk0x3c);
		else
			a->unk0x4c -= PER_FRAME(b->unk0x3c);
		b->unk0x44 += PER_FRAME(1.0f);
		if (b->unk0x44 > g_unk0x008ba3f0)
			b->unk0x3a = 0;
		return;
	}
	a->unk0x4c = pitch;
	a->unk0x50 = yRot;
	if (b->unk0x3a & 4) {
		b->unk0x3a = 0;
		FUN_004478a9(3, b->unk0x30, &pos);
		offset.x = pos.x - place.x;
		offset.y = pos.y - place.y;
		offset.z = pos.z - place.z;
		distance = FUN_004209e7(offset.x * offset.x + (offset.z * offset.z));
		pitch = atan2(offset.y, distance);
		dYaw = FABS(yRot - a->unk0x50) * 0.5f;
		diffPitch = FABS(pitch - a->unk0x4c) * 0.5f;
		s = sin(dYaw);
		cosine = cos(dYaw);
		b->unk0x40 = cosine / (s * g_unk0x008ba3f0);
		s = sin(diffPitch);
		cosine = cos(diffPitch);
		b->unk0x3c = cosine / (s * g_unk0x008ba3f0);
	}
}

// FUNCTION: ISLAND2 0x004d49ed
int FUN_004d49ed(struct sUnk00401b8e* a, struct sUnk004d5453* b)
{
	float height;

	height = g_unk0x00975e44[16].unk0x0c.z;
	if (height > b->unk0x14) {
		if (!b->unk0x3a)
			b->unk0x34 = g_unk0x008ba3f4 * 2.0f;
		return 47;
	}
	if (height < b->unk0x18) {
		if (!b->unk0x3a)
			b->unk0x34 = g_unk0x008ba3f4 * 2.0f;
		return 6;
	}
	return -1;
}

// FUNCTION: ISLAND2 0x004d4a6d
int FUN_004d4a6d(struct sUnk00401b8e* a, struct sUnk004d5453* b)
{
	int i;

	do {
		i = (int) FUN_004209ae(5.0f);
	} while (i > 4);
	return g_unk0x008ba424[i];
}

// FUNCTION: ISLAND2 0x004d4aab
int FUN_004d4aab(struct sUnk00401b8e* a)
{
	float dist;
	float curNearest;
	struct Vector3* point;
	int m;
	struct Vector3 dir;
	int found;

	curNearest = 1e38f;
	found = -1;
	for (m = 0; m < 10; m++) {
		point = FUN_004478d8(0, g_unk0x008ba3fc[m]);
		dir.x = point->x - a->unk0x0c.x;
		dir.y = point->y - a->unk0x0c.y;
		dir.z = point->z - a->unk0x0c.z;
		dist = dir.x * dir.x + (dir.y * dir.y) + (dir.z * dir.z);
		if (dist < curNearest) {
			found = m;
			curNearest = dist;
		}
	}
	return g_unk0x008ba3fc[found];
}

// FUNCTION: ISLAND2 0x004d4b87
int FUN_004d4b87(struct sUnk00401b8e* a)
{
	float dist;
	float curNearest;
	struct Vector3* point;
	int m;
	struct Vector3 dir;
	int found;

	curNearest = 1e38f;
	found = -1;
	for (m = 0; m < g_unk0x05de1e14; m++) {
		point = FUN_004478d8(g_unk0x05de1e2c[m], g_unk0x05de1e38[m]);
		dir.x = point->x - a->unk0x0c.x;
		dir.y = point->y - a->unk0x0c.y;
		dir.z = point->z - a->unk0x0c.z;
		dist = dir.x * dir.x + (dir.y * dir.y) + (dir.z * dir.z);
		if (dist < curNearest) {
			found = m;
			curNearest = dist;
		}
	}
	return g_unk0x05de1e38[found];
}

// FUNCTION: ISLAND2 0x004d4c7a
float FUN_004d4c7a(struct sUnk00401b8e* a, struct Vector3* b, float* c, float* d)
{
	float dist;
	struct Vector3 delta;

	delta.x = b->x - a->unk0x0c.x;
	delta.y = b->y - a->unk0x0c.y;
	delta.z = b->z - a->unk0x0c.z;
	dist = FUN_004209e7(delta.x * delta.x + (delta.z * delta.z));
	*c = atan2(delta.x, delta.z);
	*d = atan2(-delta.y, dist);
	return sqrt(delta.x * delta.x + (delta.y * delta.y) + (delta.z * delta.z));
}

// FUNCTION: ISLAND2 0x004d4d52
void FUN_004d4d52(struct sUnk00401b8e* a)
{
	struct Vector3 delta;

	a->unk0x0c.y = g_unk0x009ccb18.unk0x00.y;
	a->unk0x0c.x = g_unk0x009ccb18.unk0x00.x;
	a->unk0x0c.z = g_unk0x009ccb18.unk0x00.z;
	delta.x = g_unk0x009ccb00->unk0x0c.x - a->unk0x0c.x;
	delta.y = g_unk0x009ccb00->unk0x0c.y - a->unk0x0c.y;
	delta.z = g_unk0x009ccb00->unk0x0c.z - a->unk0x0c.z;
	FUN_00881810(&delta);
	SCALE_VECTOR(delta, 24.0f);
	a->unk0x0c.x -= delta.x;
	a->unk0x0c.y -= delta.y;
	a->unk0x0c.z -= delta.z;
	a->unk0x0c.y += 8.0f;
	FUN_004d4c7a(a, &g_unk0x009ccb00->unk0x0c.position, &a->unk0x50, &a->unk0x4c);
}

// FUNCTION: ISLAND2 0x004d4e68
int FUN_004d4e68(struct sUnk00401b8e* a, float b, float c, float d)
{
	float dPitch;
	float dYaw;
	int done;

	dYaw = b - a->unk0x50;
	dPitch = c - a->unk0x4c;
	a->unk0x54 = dPitch;
	if (dYaw < -PI)
		dYaw += 2 * PI;
	else if (dYaw > PI)
		dYaw -= 2 * PI;
	if (dPitch < -PI)
		dPitch += 2 * PI;
	else if (dPitch > PI)
		dPitch -= 2 * PI;
	done = 0;
	if (FABS(dYaw) < d * 2.0f) {
		a->unk0x50 = b;
		done = 1;
	}
	else if (-d * g_unk0x008a0850 > dYaw)
		a->unk0x50 -= PER_FRAME(d);
	else
		a->unk0x50 += PER_FRAME(d);
	if (FABS(dPitch) < 2.0f * d)
		a->unk0x4c = c;
	else if (-d * g_unk0x008a0850 > dPitch)
		a->unk0x4c -= PER_FRAME(d);
	else
		a->unk0x4c += PER_FRAME(d);
	if (a->unk0x50 < -PI)
		a->unk0x50 += 2 * PI;
	else if (a->unk0x50 > PI)
		a->unk0x50 -= 2 * PI;
	if (a->unk0x54 < -PI)
		a->unk0x54 += 2 * PI;
	else if (a->unk0x54 > PI)
		a->unk0x54 -= 2 * PI;
	if (a->unk0x4c < -PI)
		a->unk0x4c += 2 * PI;
	else if (a->unk0x4c > PI)
		a->unk0x4c -= 2 * PI;
	FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	return done;
}

// FUNCTION: ISLAND2 0x004d511e
int FUN_004d511e(struct sUnk00401b8e* a, struct sUnk004d5453* b, struct Vector3* c, float d, float e)
{
	float heading;
	float dist;
	struct Vector3 move;
	float pitch;

	dist = FUN_004d4c7a(a, c, &heading, &pitch);
	FUN_004d4e68(a, heading, pitch, e);
	COPY_ROW(move, a->unk0x0c, 2);
	SCALE_VECTOR(move, PER_FRAME(2.4f));
	ADD_TO_VECTOR(a->unk0x0c, move);
	return PER_FRAME(d) > dist;
}

// FUNCTION: ISLAND2 0x004d5223
void FUN_004d5223(struct sUnk00424c9c* a, struct sUnk00401b8e* b, struct Vector3* c, float d)
{
	struct Matrix4 mat;
	struct Vector3 pos;

	FUN_004221e4(&mat, 0.0f, b->unk0x50, 0.0f, b->unk0x0c.x, b->unk0x0c.y, b->unk0x0c.z);
	a->unk0x0c.x = b->unk0x0c.x;
	a->unk0x0c.y = b->unk0x0c.y + 4.0f;
	a->unk0x0c.z = b->unk0x0c.z;
	FUN_00422772(&pos, &mat, c);
	a->unk0x00.x += ((pos.x - a->unk0x00.x) * d) * g_unk0x008a0850;
	a->unk0x00.y += ((pos.y - a->unk0x00.y) * d) * g_unk0x008a0850;
	a->unk0x00.z += ((pos.z - a->unk0x00.z) * d) * g_unk0x008a0850;
}

// FUNCTION: ISLAND2 0x004d5309
void FUN_004d5309(struct sUnk00401b8e* a)
{
	struct Vector3 delta;

	FUN_004114b7(94, 128);
	g_unk0x009ccb00->unk0x0c = a->unk0x0c;
	COPY_ROW(delta, a->unk0x0c, 1);
	SCALE_VECTOR(delta, 1.0f);
	g_unk0x009ccb00->unk0x0c.x -= delta.x;
	g_unk0x009ccb00->unk0x0c.y -= delta.y;
	g_unk0x009ccb00->unk0x0c.z -= delta.z;
	COPY_ROW(delta, a->unk0x0c, 0);
	SCALE_VECTOR(delta, 1.0f);
	g_unk0x009ccb00->unk0x0c.x -= delta.x;
	g_unk0x009ccb00->unk0x0c.y -= delta.y;
	g_unk0x009ccb00->unk0x0c.z -= delta.z;
}

// Evidence: the goto shows as a jump that stands on its own behind the return.
// FUNCTION: ISLAND2 0x004d5453
int FUN_004d5453(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	float heading;
	float time;
	int wp;
	float length;
	int nextPoint;
	struct sUnk0044406e* pAi;
	float range;
	int i;
	struct Vector3 loc;
	float pitch;
	struct Vector3 dir;
	int found;
	struct sUnk004d5453* pThis;

	pThis = (struct sUnk004d5453*) b;
	pAi = g_unk0x00975e44[158].unk0x5c;
	if (!pAi)
		range = 1e38f;
	else
		range = pAi->unk0x18;
	if (g_unk0x05de1d98 == 10) {
		found = range < 1024.0f;
	}
	else
		found = 0;
	if (g_unk0x05de1d98 == 9 || found) {
		pThis->unk0x50 += PER_FRAME(1.0f);
		if (range < 576.0f)
			pThis->unk0x50 = 4.0f;
		if (pThis->unk0x50 >= 3.0f && pThis->unk0x38 < 5 && g_unk0x009ccb00->unk0x0c.y > 41.0f && g_unk0x009ccb00->unk0x0c.y < 48.0f) {
			pThis->unk0x48 = FUN_004d4aab(g_unk0x009ccb00);
			pThis->unk0x4a = FUN_004d4b87(g_unk0x009ccb00);
			if (!g_unk0x00979ca0 && FABS(g_unk0x009ccb00->unk0x0c.x - pThis->unk0x24) < 24.0f) {
				pThis->unk0x4c = 1;
				if (pThis->unk0x48 == 103)
					pThis->unk0x48 = 96;
				else
					pThis->unk0x48 = 103;
			}
			else
				pThis->unk0x4c = 0;
			g_unk0x05de1e80 = NULL;
			if (a->unk0x60 & 1 && range > 576.0f) {
				dir.x = a->unk0x0c.x - g_unk0x009ccb18.unk0x00.x;
				dir.y = a->unk0x0c.y - g_unk0x009ccb18.unk0x00.y;
				dir.z = a->unk0x0c.z - g_unk0x009ccb18.unk0x00.z;
				length = sqrt(dir.x * dir.x + (dir.y * dir.y) + (dir.z * dir.z));
				if (length > 1600.0f) {
					pThis->unk0x38 = 6;
					FUN_004232a3(a->unk0x08, 210, 0.0f);
					FUN_004d4d52(a);
				}
				else if (!pThis->unk0x38) {
					pThis->unk0x38 = 7;
					FUN_004d44c0();
					a->unk0x54 = 0;
					a->unk0x4c = 0;
					FUN_004232a3(a->unk0x08, 140, 0.0f);
					FUN_0042324d(a->unk0x08, FUN_00423353(a->unk0x08) - 1.0f);
				}
				else {
					pThis->unk0x38 = 6;
					FUN_004232a3(a->unk0x08, 210, 0.0f);
				}
			}
			else {
				pThis->unk0x38 = 6;
				FUN_004232a3(a->unk0x08, 210, 0.0f);
				FUN_004d4d52(a);
			}
		}
	}
	else
		pThis->unk0x50 = 0.0f;
	if (pThis->unk0x38 < 5 && !pThis->unk0x3b) {
		nextPoint = FUN_004d49ed(a, pThis);
		if (nextPoint >= 0) {
			if (FUN_00447890(3, pThis->unk0x2c, nextPoint) >= 0) {
				pThis->unk0x28 = nextPoint;
				pThis->unk0x3b = 2;
			}
			else
				pThis->unk0x3b = 1;
		}
	}
	switch (pThis->unk0x38) {
	case 5:
	case 7:
		a->unk0x0c.y += PER_FRAME(0.8f);
		FUN_0042336a(a->unk0x08, -1.0f);
		i = FUN_0042332b(a->unk0x08);
		time = FUN_0042333f(a->unk0x08);
		if (time <= 0.0f) {
			if (FUN_00441102()) {
				FUN_004232a3(a->unk0x08, 210, 0.0f);
				a->unk0x60 |= 0x10;
				pThis->unk0x38 = 3;
				pThis->unk0x3b = 0;
				pThis->unk0x2c = 10;
			}
			else {
				FUN_004232a3(a->unk0x08, 210, 0.0f);
				pThis->unk0x38 = 6;
			}
		}
		return 1;
	case 6:
		COPY_POSITION(loc, g_unk0x009ccb00);
		if (FUN_004d511e(a, pThis, &loc, 6.0f, 0.261798f)) {
			if (FUN_00441102()) {
				FUN_004232a3(a->unk0x08, 210, 0.0f);
				a->unk0x60 |= 0x10;
				pThis->unk0x38 = 3;
				pThis->unk0x3b = 0;
				pThis->unk0x2c = 10;
			}
			else {
				pThis->unk0x38 = 8;
				FUN_004d44c0();
				FUN_0042a1a0(g_unk0x05d49df0);
				FUN_0042a1a0(g_unk0x05d49fc0);
				FUN_004232a3(a->unk0x08, 140, 0.0f);
				FUN_0042324d(a->unk0x08, FUN_00423353(a->unk0x08) - 1.0f);
				FUN_004232a3(g_unk0x009ccb00->unk0x08, 140, 0.0f);
				FUN_0042324d(g_unk0x009ccb00->unk0x08, FUN_00423353(g_unk0x009ccb00->unk0x08) - 1.0f);
				g_unk0x05d4a3b8 = 0;
				g_unk0x05d4a3bc = 0;
				return 1;
			}
		}
		break;
	case 8:
		FUN_004d44c0();
		FUN_004478a9(0, pThis->unk0x48, &loc);
		loc.y += 12.0f;
		if (a->unk0x0c.y < loc.y)
			a->unk0x0c.y += PER_FRAME(0.8f);
		// Only in the German program.
		if (!IsEnglishEdition() && a->unk0x0c.y > loc.y)
			a->unk0x0c.y = loc.y;
		time = FUN_0042333f(a->unk0x08);
		time -= PER_FRAME(1.0f);
		g_unk0x05d4a3b8++;
		if (time <= 0.0f) {
			g_unk0x05de1e80 = NULL;
			FUN_004232a3(a->unk0x08, 210, 0.0f);
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 210, 0.0f);
			if (FUN_00411495(94) & 4)
				g_unk0x05d50ec5 = 1;
			if (pThis->unk0x4c)
				pThis->unk0x38 = 9;
			else
				pThis->unk0x38 = 12;
		}
		else {
			FUN_0042324d(a->unk0x08, time);
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 140, time);
		}
		if (pThis->unk0x48 == 103 || pThis->unk0x48 == 96) {
			FUN_004478a9(0, pThis->unk0x48, &loc);
			loc.y += 16.0f;
			FUN_004d4c7a(a, &loc, &heading, &pitch);
			FUN_004d4e68(a, heading, pitch, 0.087266f);
		}
		FUN_004d5309(a);
		FUN_004d5223(&g_unk0x009ccb18, a, &g_unk0x008ba438, 0.01f);
		return 1;
	case 9:
		FUN_004478a9(0, pThis->unk0x48, &loc);
		loc.y += 12.0f;
		FUN_004d4c7a(a, &loc, &heading, &pitch);
		if (FUN_004d4e68(a, heading, pitch, 0.087266f))
			pThis->unk0x38 = 10;
		if (FABS(a->unk0x0c.x - pThis->unk0x24) < 0.4f)
			a->unk0x0c.x = pThis->unk0x24;
		else if (a->unk0x0c.x < pThis->unk0x24)
			a->unk0x0c.x += 0.4f;
		else
			a->unk0x0c.x -= 0.4f;
		FUN_004d5309(a);
		FUN_004d5223(&g_unk0x009ccb18, a, &g_unk0x008ba438, 0.01f);
		break;
	case 10:
		FUN_004478a9(0, pThis->unk0x48, &loc);
		loc.y += 12.0f;
		FUN_004d4c7a(a, &loc, &heading, &pitch);
		FUN_004d4e68(a, heading, pitch, 0.087266f);
		a->unk0x60 |= 0x10;
		if (FABS(a->unk0x0c.x - pThis->unk0x24) < 0.4f)
			pThis->unk0x38 = 11;
		else {
			if (a->unk0x0c.x < pThis->unk0x24)
				a->unk0x0c.x += 0.4f;
			else
				a->unk0x0c.x -= 0.4f;
			FUN_004d5309(a);
			FUN_004d5223(&g_unk0x009ccb18, a, &g_unk0x008ba438, 0.01f);
			break;
		}
		FALLTHROUGH;
	case 11:
		FUN_004114b7(94, 128);
		FUN_004478a9(0, pThis->unk0x48, &loc);
		loc.y += 16.0f;
		if (FUN_004d511e(a, pThis, &loc, 48.0f, 0.087266f))
			pThis->unk0x38 = 12;
		a->unk0x60 |= 0x10;
		FUN_0042336a(g_unk0x009ccb00->unk0x08, 1.0f);
		if (a->unk0x0c.y < loc.y)
			a->unk0x0c.y += PER_FRAME(0.8f);
		// Only in the German program.
		if (!IsEnglishEdition() && a->unk0x0c.y > loc.y)
			a->unk0x0c.y = loc.y;
		FUN_004d5309(a);
		FUN_004d5223(&g_unk0x009ccb18, a, &g_unk0x008ba448, 0.02f);
		break;
	case 12:
		FUN_004114b7(94, 128);
		FUN_004478a9(1, pThis->unk0x4a, &loc);
		loc.y += 80.0f;
		a->unk0x60 |= 0x10;
		if (FUN_004d511e(a, pThis, &loc, 80.0f, 0.087266f))
			pThis->unk0x38 = 13;
		FUN_0042336a(g_unk0x009ccb00->unk0x08, 1.0f);
		if (a->unk0x0c.y < loc.y)
			a->unk0x0c.y += PER_FRAME(0.8f);
		// Only in the German program.
		if (!IsEnglishEdition() && a->unk0x0c.y > loc.y)
			a->unk0x0c.y = loc.y;
		FUN_004d5309(a);
		FUN_004d5223(&g_unk0x009ccb18, a, &g_unk0x008ba438, 0.04f);
		break;
	case 13:
		FUN_004478a9(1, pThis->unk0x4a, &loc);
		loc.y += 16.0f;
		found = FUN_004d511e(a, pThis, &loc, 24.0f, 0.087266f);
		a->unk0x60 |= 0x10;
		if (found)
			pThis->unk0x38 = 14;
		if (FUN_0042332b(g_unk0x009ccb00->unk0x08) != 210)
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 210, 0.0f);
		else
			FUN_0042336a(g_unk0x009ccb00->unk0x08, 1.0f);
		FUN_004d5309(a);
		FUN_004d5223(&g_unk0x009ccb18, a, &g_unk0x008ba438, 0.08f);
		break;
	case 14:
		FUN_004478a9(1, pThis->unk0x4a, &loc);
		loc.y = FUN_00881a12(&loc, 8.0f);
		loc.y += 16.0f;
		found = FUN_004d511e(a, pThis, &loc, 4.0f, 0.349064f);
		a->unk0x60 |= 0x10;
		if (found) {
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 140, 0.0f);
			FUN_004232a3(a->unk0x08, 140, 0.0f);
			pThis->unk0x38 = 15;
		}
		else if (FUN_0042332b(g_unk0x009ccb00->unk0x08) != 210)
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 210, 0.0f);
		else
			FUN_0042336a(g_unk0x009ccb00->unk0x08, 1.0f);
		FUN_004d5309(a);
		FUN_004d5223(&g_unk0x009ccb18, a, &g_unk0x008ba438, 0.08f);
		break;
	case 15:
		a->unk0x0c.y -= PER_FRAME(1.6f);
		if (FUN_0042336a(a->unk0x08, 1.0f)) {
			g_unk0x05de1e80 = NULL;
			FUN_004114b7(94, 1);
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 27, 0.0f);
			g_unk0x009749b8 = 27;
			g_unk0x009ccb00->unk0x0c.y = FUN_00881a12(&g_unk0x009ccb00->unk0x0c.position, 4.0f);
			g_unk0x009ccb00->unk0x50 = a->unk0x50;
			FUN_004220a1(&g_unk0x009ccb00->unk0x0c, 0.0f, a->unk0x50, 0.0f);
			pThis->unk0x38 = 16;
			FUN_0042a1a0(g_unk0x05d49dc8);
			FUN_0042a1b0(g_unk0x05d49fc0);
			pThis->unk0x3b = 0;
			g_unk0x00975e44[9].unk0x60 &= ~2;
			a->unk0x60 |= 0x10;
			FUN_004232a3(a->unk0x08, 140, FUN_00423353(a->unk0x08) - 1.0f);
		}
		else {
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 140, FUN_0042333f(a->unk0x08));
			FUN_004d5309(a);
		}
		length = FUN_00881a12(&g_unk0x009ccb00->unk0x0c.position, 40.0f);
		if (g_unk0x009ccb00->unk0x0c.y < length)
			g_unk0x009ccb00->unk0x0c.y = length;
		if (a->unk0x0c.y < length)
			a->unk0x0c.y = length;
		FUN_004d5223(&g_unk0x009ccb18, a, &g_unk0x008ba438, 0.2f);
		return 1;
	case 16:
		a->unk0x0c.y += PER_FRAME(1.6f);
		FUN_0042336a(a->unk0x08, -1.0f);
		if (FUN_0042333f(a->unk0x08) <= 0.0f) {
			FUN_004232a3(a->unk0x08, 210, 0.0f);
			a->unk0x60 &= ~0x10;
			pThis->unk0x38 = 3;
			pThis->unk0x3b = 0;
			pThis->unk0x2c = 10;
		}
		return 1;
	case 1: {
		struct Vector3 vec;
		struct Vector3 delta;
		struct Vector3 from;
		float ground;
		struct Vector3 ray;

		ground = FUN_00881a12(&a->unk0x0c.position, 8.0f);
		COPY_POSITION(from, a);
		from.y += 4.0f;
		ray.z = 0;
		ray.x = ray.z;
		ray.y = ground - from.y;
		if (FUN_00428a60(a, &from, &ray, &delta, &vec, 3))
			ground = vec.y;
		if (a->unk0x0c.y - ground < 0.8f) {
			pThis->unk0x38 = 0;
			a->unk0x54 = 0;
			a->unk0x4c = 0;
		}
		else
			a->unk0x0c.y -= 0.8f;
		found = FUN_0042336a(a->unk0x08, 1.0f);
		if (found)
			FUN_004232a3(a->unk0x08, 120, 0.0f);
		break;
	}
	case 0:
		i = FUN_0042332b(a->unk0x08);
		if (i == 140) {
			found = FUN_0042336a(a->unk0x08, 1.0f);
			if (found)
				FUN_004232a3(a->unk0x08, 120, 0.0f);
			break;
		}
		nextPoint = FUN_004d49ed(a, pThis);
		pThis->unk0x39 = 0;
		if (nextPoint < 0) {
			pThis->unk0x28 = 10;
			pThis->unk0x38 = 2;
			pThis->unk0x3a = 4;
			pThis->unk0x3b = 0;
			FUN_004232a3(a->unk0x08, 210, 0.0f);
		}
		else
			return 0;
		FALLTHROUGH;
	case 2:
	case 3:
		if (pThis->unk0x3b) {
			nextPoint = FUN_004d49ed(a, pThis);
			if (nextPoint >= 0 && pThis->unk0x39) {
				pThis->unk0x39 = 0;
				pThis->unk0x2c = nextPoint;
				a->unk0x54 = 0;
				a->unk0x4c = 0;
				goto land;
			}
		}
		FUN_004d4541(a, pThis);
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x4c);
		COPY_ROW(dir, a->unk0x0c, 2);
		SCALE_VECTOR(dir, pThis->unk0x34);
		ADD_TO_VECTOR(a->unk0x0c, dir);
		break;
	case 4:
		if (!pThis->unk0x3b) {
			wp = FUN_004d4a6d(a, pThis);
			pThis->unk0x38 = 2;
			pThis->unk0x2c = wp;
			pThis->unk0x30 = FUN_00447890(3, pThis->unk0x2c, pThis->unk0x28);
			break;
		}
		if (pThis->unk0x3b == 1) {
			nextPoint = FUN_004d49ed(a, pThis);
			if (nextPoint >= 0) {
				pThis->unk0x2c = 55;
				pThis->unk0x38 = 2;
				pThis->unk0x28 = nextPoint;
				pThis->unk0x30 = FUN_00447890(3, pThis->unk0x2c, pThis->unk0x28);
			}
			else {
				wp = FUN_004d4a6d(a, pThis);
				pThis->unk0x38 = 2;
				pThis->unk0x2c = wp;
				pThis->unk0x30 = FUN_00447890(3, pThis->unk0x2c, pThis->unk0x28);
				pThis->unk0x3b = 0;
			}
			break;
		}
	land:
		pThis->unk0x38 = 1;
		FUN_004232a3(a->unk0x08, 140, 0.0f);
		a->unk0x54 = 0;
		if (pThis->unk0x2c == 6) {
			pThis->unk0x2c = 57;
			break;
		}
		pThis->unk0x2c = 0;
		break;
	}
	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc)
		FUN_004232a3(a->unk0x08, 210, 0.0f);
	else
		FUN_0042336a(a->unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x004d689f
int FUN_004d689f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d5453* pThis = (struct sUnk004d5453*) b;

	if (pThis->unk0x38 >= 5)
		FUN_0041153b(pThis->unk0x00.unk0x00, 131072);
	return 1;
}

// FUNCTION: ISLAND2 0x004d68e2
int FUN_004d68e2(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d5453* pThis = (struct sUnk004d5453*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d691e
int FUN_004d691e(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d5453* pThis = (struct sUnk004d5453*) a;

	*b = &pThis->unk0x28;
	return SAVED_SIZE(struct sUnk004d5453, unk0x28);
}

// FUNCTION: ISLAND2 0x004d6943
int FUN_004d6943(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d5453* pThis = (struct sUnk004d5453*) a;

	memcpy(&pThis->unk0x28, b, SAVED_SIZE(struct sUnk004d5453, unk0x28));
	return 1;
}

// FUNCTION: ISLAND2 0x004d697c
struct sUnk0041abfe* FUN_004d697c(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct Vector3 waypoint;
	float diff;
	struct Vector3 last;
	void* pData;
	int next;
	struct sUnk004d5453* pThis;

	pData = b;
	if (!c) {
		pThis = (struct sUnk004d5453*) FUN_0041c028(sizeof(struct sUnk004d5453), 1, FILE_NAME, 1124);
		pThis->unk0x00.unk0x04 = &g_unk0x008ba3d8;
	}
	else
		pThis = (struct sUnk004d5453*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004478a9(3, 0, &waypoint);
	FUN_004478a9(3, 57, &last);
	diff = waypoint.z - last.z;
	diff *= 0.25f;
	pThis->unk0x14 = waypoint.z - diff;
	pThis->unk0x18 = last.z + diff;
	diff = waypoint.z - last.z;
	diff *= 0.1f;
	pThis->unk0x1c = waypoint.z - diff;
	pThis->unk0x20 = last.z + diff;
	next = FUN_004d49ed(a, pThis);
	pThis->unk0x34 = g_unk0x008ba3f4;
	if (next >= 0) {
		pThis->unk0x3b = 1;
		pThis->unk0x28 = next;
		pThis->unk0x2c = pThis->unk0x28;
		if (pThis->unk0x2c == 6)
			pThis->unk0x2c = 57;
		else
			pThis->unk0x2c = 0;
		pThis->unk0x30 = pThis->unk0x2c;
		pThis->unk0x38 = 0;
	}
	else {
		pThis->unk0x3b = 0;
		pThis->unk0x28 = FUN_004d4a6d(a, pThis);
		pThis->unk0x2c = 10;
		pThis->unk0x30 = pThis->unk0x2c;
		pThis->unk0x38 = 2;
	}
	pThis->unk0x39 = 0;
	FUN_004478a9(3, pThis->unk0x2c, &waypoint);
	a->unk0x0c.y = waypoint.y;
	a->unk0x0c.x = waypoint.x;
	a->unk0x0c.z = waypoint.z;
	FUN_004478a9(0, 103, &waypoint);
	pThis->unk0x24 = waypoint.x;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d6b6b
int FUN_004d6b6b(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d5453* pThis = (struct sUnk004d5453*) b;

	FUN_0042a1b0(g_unk0x05d49fc0);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004d6baa
int FUN_004d6baa(struct sUnk00401b8e* a, struct Vector3* b, float c)
{
	struct Vector3 hitPos;
	struct Vector3 vec;
	struct Vector3 place;
	struct sUnk00401b8e* hitActor;
	struct Vector3 ray;
	struct Vector3 step;

	COPY_ROW(step, a->unk0x0c, 0);
	COPY_POSITION(place, a);
	ray.z = 0;
	ray.x = ray.z;
	ray.y = -16.0f;
	place.y += 8.0f;
	SCALE_VECTOR(step, -c);
	b->x = place.x + step.x;
	b->y = place.y + step.y;
	b->z = place.z + step.z;
	hitActor = FUN_00428a60(a, b, &ray, &vec, &hitPos, 3);
	if (hitActor == &g_unk0x00975e44[5] || hitActor == &g_unk0x00975e44[6]) {
		b->y = hitPos.y;
		return 1;
	}
	b->x = place.x - step.x;
	b->y = place.y - step.y;
	b->z = place.z - step.z;
	hitActor = FUN_00428a60(a, b, &ray, &vec, &hitPos, 3);
	if (hitActor == &g_unk0x00975e44[5] || hitActor == &g_unk0x00975e44[6]) {
		b->y = hitPos.y;
		return 1;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x004d6d30
int FUN_004d6d30(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct Matrix4 mat;
	float speed;
	float lean;
	int nextPoint = UNSET_INT;
	struct Vector3 ground;
	float angleY;
	struct Matrix4 m;
	float prevYaw;
	struct Vector3 point;
	struct sUnk004d6d30* pThis;

	pThis = (struct sUnk004d6d30*) b;
	if (pThis->unk0x20 <= 0.0f) {
		angleY = a->unk0x50;
		prevYaw = angleY;
		COPY_POSITION(point, a);
		if (!pThis->unk0x28 || pThis->unk0x29) {
			if (!pThis->unk0x14 && !pThis->unk0x28) {
				if (pThis->unk0x3d == 2) {
					g_unk0x05d4a3b4 -= 0.05f;
					if (g_unk0x05d4a3b4 < 0.1f) {
						pThis->unk0x20 = 150.0f;
						FUN_00446b29(c->unk0x10);
					}
				}
				else if (pThis->unk0x3d == 1) {
					g_unk0x05d4a3b4 += 0.05f;
					if (g_unk0x05d4a3b4 > 1.0f) {
						g_unk0x05d4a3b4 = 1.0f;
						pThis->unk0x3d = 0;
					}
				}
			}
			FUN_00446e87(c->unk0x10, g_unk0x05d4a3b4);
			nextPoint = FUN_00447390(c->unk0x10, &point, &angleY, &speed);
			if (nextPoint == g_unk0x008ba470[pThis->unk0x1c]) {
				pThis->unk0x1c++;
				if (pThis->unk0x1c > 4)
					pThis->unk0x1c = 0;
				FUN_004468e4(c->unk0x10, g_unk0x008ba470[pThis->unk0x1c], 1);
			}
			else if (nextPoint != pThis->unk0x24 && !pThis->unk0x14 && (pThis->unk0x24 == 97 || pThis->unk0x24 == 105) && !pThis->unk0x28) {
				pThis->unk0x3d = 2;
				if (!pThis->unk0x14) {
					FUN_00429ff0(g_unk0x05d49e70, &a->unk0x0c.x);
					pThis->unk0x3c = 1;
				}
			}
		}
		a->unk0x50 = angleY;
		if (g_unk0x05d4a3b4 > 1.5f)
			lean = (angleY - prevYaw) * g_unk0x05d4a3b4;
		else
			lean = 0.0f;
		if (FABS(pThis->unk0x38 - lean) < 0.0174532f)
			pThis->unk0x38 = lean;
		else if (pThis->unk0x38 < lean)
			pThis->unk0x38 += 0.0174532f;
		else
			pThis->unk0x38 -= 0.0174532f;
		FUN_00421f40(&mat, 0.0f, 0.0f, pThis->unk0x38 * 3.0f);
		FUN_004221e4(&m, a->unk0x4c, a->unk0x50, a->unk0x54, point.x, point.y, point.z);
		FUN_004225e5(&a->unk0x0c, &m, &mat);
		pThis->unk0x24 = nextPoint;
		if (pThis->unk0x28) {
			struct Vector3 diff;
			float turn;
			struct Vector3 waypoint;
			struct Vector3 camPos;
			float dist;

			waypoint.x = g_unk0x008ba488.x;
			waypoint.y = g_unk0x008ba488.y;
			waypoint.z = g_unk0x008ba488.z;
			turn = g_unk0x008ba494;
			if (g_unk0x05d4a3c0)
				waypoint.x = -waypoint.x;
			if (FABS(waypoint.x - pThis->unk0x2c.x) < 0.1f)
				pThis->unk0x2c.x = waypoint.x;
			else if (waypoint.x < pThis->unk0x2c.x)
				pThis->unk0x2c.x -= 0.1f;
			else
				pThis->unk0x2c.x += 0.1f;
			if (pThis->unk0x2c.x < 0.0f)
				turn = -g_unk0x008ba494;
			else
				turn = g_unk0x008ba494;
			FUN_00421f40(&mat, 0.0f, 0.0f, turn);
			FUN_004225e5(&g_unk0x009ccb00->unk0x0c, &a->unk0x0c, &mat);
			FUN_00422772(&g_unk0x009ccb00->unk0x0c.position, &a->unk0x0c, &pThis->unk0x2c);
			g_unk0x009ccb00->unk0x4c = 0;
			g_unk0x009ccb00->unk0x50 = a->unk0x50;
			g_unk0x009ccb00->unk0x54 = 0;
			g_unk0x05de1d98 = -1;
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 67, 0.0f);
			COPY_POSITION(g_unk0x009ccb18.unk0x0c, a);
			if (g_unk0x00979ca0)
				g_unk0x009ccb18.unk0x0c.y += 4.0f;
			else
				g_unk0x009ccb18.unk0x0c.y += 2.8f;
			FUN_00422772(&camPos, &a->unk0x0c, &g_unk0x008ba498);
			diff.x = camPos.x - g_unk0x009ccb18.unk0x00.x;
			diff.y = camPos.y - g_unk0x009ccb18.unk0x00.y;
			diff.z = camPos.z - g_unk0x009ccb18.unk0x00.z;
			dist = diff.x * diff.x + (diff.y * diff.y) + (diff.z * diff.z);
			if (dist > 0.64f) {
				if (g_unk0x008ba4a4 > 1.0f)
					g_unk0x008ba4a4 = 1.0f;
				SCALE_VECTOR(diff, PER_FRAME(g_unk0x008ba4a4));
				g_unk0x009ccb18.unk0x00.x += diff.x;
				g_unk0x009ccb18.unk0x00.y += diff.y;
				g_unk0x009ccb18.unk0x00.z += diff.z;
				FUN_0041b76c(&g_unk0x009ccb18, (g_unk0x009ccb00->unk0x0c.y + 6.0f), 0);
			}
			if (g_unk0x00975e7c & 1)
				g_unk0x05d4a3c0 = 1;
			if (g_unk0x00975e7c & 2)
				g_unk0x05d4a3c0 = 0;
			if (g_unk0x00975e7c & 0x84) {
				if (!pThis->unk0x29) {
					if (!pThis->unk0x14) {
						FUN_00429ff0(g_unk0x05d49e70, &a->unk0x0c.x);
						pThis->unk0x3c = 0;
					}
					FUN_00446c02(c->unk0x10);
					pThis->unk0x29 = 1;
				}
				g_unk0x05d4a3b4 += PER_FRAME(0.05f);
				if (g_unk0x05d4a3b4 > 2.0f)
					g_unk0x05d4a3b4 = 2.0f;
			}
			else if (g_unk0x00975e7c & 0x28 && pThis->unk0x29) {
				g_unk0x05d4a3b4 -= PER_FRAME(0.05f);
				if (g_unk0x05d4a3b4 < 0.1f) {
					g_unk0x05d4a3b4 = 0.1f;
					FUN_00446b29(c->unk0x10);
					if (!pThis->unk0x14) {
						FUN_00429ff0(g_unk0x05d49e70, &a->unk0x0c.x);
						pThis->unk0x3c = 1;
					}
					pThis->unk0x29 = 0;
				}
			}
		}
	}
	else {
		pThis->unk0x20 -= PER_FRAME(1.0f);
		if (pThis->unk0x20 <= 0.0f) {
			if (!pThis->unk0x14) {
				FUN_00429ff0(g_unk0x05d49e70, &a->unk0x0c.x);
				pThis->unk0x3c = 0;
			}
			FUN_00446c02(c->unk0x10);
			pThis->unk0x3d = 1;
		}
	}
	if (c->unk0x18 < g_unk0x00974cf8 && !pThis->unk0x28) {
		if (FUN_004d6baa(a, &ground, 8.0f)) {
			struct Vector3 drop;
			struct Vector3 posVec;
			struct Vector3 v;
			struct sUnk00401b8e* act;
			struct Vector3 hitPos;

			drop.x = 0;
			drop.y = -8.0f;
			drop.z = 0;
			COPY_POSITION(posVec, g_unk0x009ccb00);
			posVec.y += 4.0f;
			act = FUN_00428a60(g_unk0x009ccb00, &posVec, &drop, &hitPos, &v, 3);
			if (act == &g_unk0x00975e44[5] || act == &g_unk0x00975e44[6])
				FUN_0041153b(12, 16);
		}
	}
	else if (pThis->unk0x28 && FUN_004d6baa(a, &ground, 8.0f))
		FUN_0041153b(12, 64);
	if (g_unk0x00975e80 & 0x10 && !pThis->unk0x14 && FUN_00411495(94) & 1 && c->unk0x18 < g_unk0x00974cf8) {
		struct sUnk00401b8e* pUnder;
		struct Vector3 vec;
		struct Vector3 from;
		struct Vector3 ray;
		struct Vector3 struck;

		ray.x = 0;
		ray.y = -8.0f;
		ray.z = 0;
		COPY_POSITION(from, g_unk0x009ccb00);
		from.y += 4.0f;
		pUnder = FUN_00428a60(g_unk0x009ccb00, &from, &ray, &struck, &vec, 3);
		if (pUnder == &g_unk0x00975e44[5] || pUnder == &g_unk0x00975e44[6]) {
			g_unk0x05de1e80 = a;
			g_unk0x00974cf8 = c->unk0x18;
			FUN_004232a3(g_unk0x009ccb00->unk0x08, 67, 0.0f);
		}
	}
	if (pThis->unk0x3c && !pThis->unk0x14) {
		FUN_0042a0b0(g_unk0x05d49ed0);
		FUN_00429ff0(g_unk0x05d49e10, &a->unk0x0c.x);
	}
	else if (!pThis->unk0x3c && !pThis->unk0x14) {
		FUN_0042a0b0(g_unk0x05d49e10);
		FUN_00429ff0(g_unk0x05d49ed0, &a->unk0x0c.x);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004d78f2
int FUN_004d78f2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	int done;
	struct sUnk004d6d30* info;
	struct sUnk0044406e* pAi;
	struct Vector3 pos;

	info = (struct sUnk004d6d30*) b;
	pAi = a->unk0x5c;
	if (info->unk0x28) {
		if (g_unk0x00975e80 & 0x40)
			FUN_0042a1a0(g_unk0x05d49de8);
		if ((g_unk0x00975e80 & 0x10) || !g_unk0x05d4a3bc) {
			done = FUN_004d6baa(a, &pos, 8.0f);
			if (done || !g_unk0x05d4a3bc) {
				FUN_004221e4(&g_unk0x009ccb00->unk0x0c, 0.0f, g_unk0x009ccb00->unk0x50, 0.0f, pos.x, pos.y, pos.z);
				FUN_00446b29(pAi->unk0x10);
				if (!info->unk0x14) {
					FUN_00429ff0(g_unk0x05d49e70, &a->unk0x0c.x);
					info->unk0x3c = 1;
				}
				info->unk0x20 = 150.0f;
				info->unk0x28 = 0;
				info->unk0x29 = 1;
				g_unk0x009749b8 = 27;
				FUN_004232a3(g_unk0x009ccb00->unk0x08, g_unk0x009749b8, 0.0f);
				FUN_004114b7(94, 1);
				g_unk0x05de1e80 = NULL;
				g_unk0x05d4a3bc = 0;
				info->unk0x3d = 2;
			}
		}
	}
	else if (g_unk0x00975e80 & 0x10 && !info->unk0x14 && g_unk0x05de1e80 == a) {
		FUN_004114b7(94, 128);
		info->unk0x28 = 1;
		info->unk0x20 = 0.0f;
		g_unk0x05de1d98 = -1;
		info->unk0x29 = 0;
		g_unk0x05d4a3b4 = 0.1f;
		g_unk0x05d4a3bc = 1;
		info->unk0x3d = 0;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004d7ad3
int FUN_004d7ad3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d6d30* pThis = (struct sUnk004d6d30*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d7b0f
int FUN_004d7b0f(struct sUnk0041abfe* a, void** b)
{
	char* ptr;
	int total;
	int len;
	struct sUnk004d6d30* pThis;

	pThis = (struct sUnk004d6d30*) a;
	total = 0;
	if (!*b)
		return -1;
	ptr = (char*) *b;
	len = SAVED_TO(0x40, 0x1c);
	memcpy(ptr, &pThis->unk0x1c, len);
	ptr += len;
	total += len;
	len = 4;
	memcpy(ptr, &g_unk0x05d4a3b4, len);
	ptr += len;
	total += len;
	len = 4;
	memcpy(ptr, &g_unk0x05d4a3c0, len);
	ptr += len;
	total += len;
	return total;
}

// FUNCTION: ISLAND2 0x004d7be8
int FUN_004d7be8(struct sUnk0041abfe* a, void* b)
{
	char* ptr;
	int total;
	int len;
	struct sUnk004d6d30* pThis;

	pThis = (struct sUnk004d6d30*) a;
	total = 0;
	ptr = (char*) b;
	len = SAVED_TO(0x40, 0x1c);
	memcpy(&pThis->unk0x1c, ptr, len);
	ptr += len;
	total += len;
	len = 4;
	memcpy(&g_unk0x05d4a3b4, ptr, len);
	ptr += len;
	total += len;
	len = 4;
	memcpy(&g_unk0x05d4a3c0, ptr, len);
	ptr += len;
	total += len;
	return 1;
}

// FUNCTION: ISLAND2 0x004d7cb1
struct sUnk0041abfe* FUN_004d7cb1(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	float heading;
	struct sUnk004d7cb1* input;
	struct Vector3 diff;
	struct sUnk0044406e* ai;
	struct Vector3 posVec;
	struct sUnk004d6d30* pNew;
	float distSq;

	input = (struct sUnk004d7cb1*) b;
	ai = a->unk0x5c;
	if (!c) {
		pNew = (struct sUnk004d6d30*) FUN_0041c028(sizeof(struct sUnk004d6d30), 1, FILE_NAME, 1922);
		pNew->unk0x00.unk0x04 = &g_unk0x008ba458;
	}
	else
		pNew = (struct sUnk004d6d30*) c;
	pNew->unk0x00.unk0x00 = d;
	pNew->unk0x00.unk0x0c = e;
	pNew->unk0x00.unk0x0e = f;
	g_unk0x05d4a3b4 = 1.0f;
	pNew->unk0x38 = 0;
	pNew->unk0x3d = 0;
	COPY_POSITION(posVec, a);
	heading = a->unk0x50;
	ai->unk0x10 = FUN_00447a0f(0, a, 99);
	FUN_00446ec6(ai->unk0x10, 0.1f);
	FUN_00446796(ai->unk0x10, 0.0f);
	FUN_00446fe4(ai->unk0x10, 0.1f);
	FUN_0044706a(ai->unk0x10, 2.0f);
	FUN_0044708d(ai->unk0x10, 2.0f);
	FUN_004468e4(ai->unk0x10, 101, 0);
	FUN_004470f6(ai->unk0x10, 30.0f);
	if (!pNew->unk0x14) {
		FUN_00429ff0(g_unk0x05d49e70, &a->unk0x0c.x);
		pNew->unk0x3c = 0;
	}
	FUN_00446c02(ai->unk0x10);
	pNew->unk0x28 = 0;
	pNew->unk0x29 = 0;
	pNew->unk0x2c = g_unk0x008ba488;
	a->unk0x0c.y = posVec.y;
	a->unk0x0c.x = posVec.x;
	a->unk0x0c.z = posVec.z;
	a->unk0x50 = heading;
	pNew->unk0x1c = 3;
	pNew->unk0x20 = 0;
	pNew->unk0x24 = -1;
	pNew->unk0x14 = input->unk0x00;
	if (pNew->unk0x14) {
		diff.x = posVec.x - pNew->unk0x14->unk0x0c.x;
		diff.y = posVec.y - pNew->unk0x14->unk0x0c.y;
		diff.z = posVec.z - pNew->unk0x14->unk0x0c.z;
		distSq = sqrt(diff.x * diff.x + (diff.y * diff.y) + (diff.z * diff.z));
		FUN_004470b0(ai->unk0x10, distSq * 0.125f);
		pNew->unk0x18 = 0xbabababa;
	}
	else
		pNew->unk0x18 = FUN_004335f0("trainsmoke01.par", &a->unk0x0c, 0.0f, 10.0f, 7.25f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
	return &pNew->unk0x00;
}

// FUNCTION: ISLAND2 0x004d7f7a
int FUN_004d7f7a(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d6d30* pThis = (struct sUnk004d6d30*) b;

	FUN_0042a0b0(g_unk0x05d49ed0);
	FUN_0042a0b0(g_unk0x05d49e10);
	FUN_0041c050(b);
	return 1;
}
