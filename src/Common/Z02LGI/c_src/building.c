#include <math.h>
#include <string.h>

#include "Common/Z02LGI/c_hdrs/building.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "compiler.h"
#include "FileLayout.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk00440fe0.h"
#include "unk00881810.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z02LGI\\c_src\\building.c"

struct sUnk00401b8e* g_unk0x05d4a384[4];
int g_unk0x05d4a394[4];
float g_unk0x05d4a37c;
float g_unk0x05d4a380;
float g_unk0x008b9f20 = 4.0f;
struct sUnk0041af55 g_unk0x008b9ef0 = {FUN_004ce884, FUN_004cea99, FUN_004cf3aa, FUN_004cefa8, FUN_004cf170, FUN_004cf09a};
struct sUnk0041af55 g_unk0x008b9f08 = {FUN_004cf428, FUN_004cf810, FUN_004cfae5, 0, FUN_004cf8a4, FUN_004cf82a};
struct sUnk0041af55 g_unk0x008b9f28 = {FUN_004cfb15, FUN_004cfbb1, FUN_004cff4d, FUN_004cfbe0, FUN_004cfe22, FUN_004cfdfd};
struct sUnk0041af55 g_unk0x008b9f40 = {FUN_004cffde, FUN_004d045c, FUN_004d08b6, FUN_004d0476, FUN_004d04d7, FUN_004d04b2};
struct sUnk0041af55 g_unk0x008b9f58 = {FUN_004d08e6, FUN_004d0a81, FUN_004d0d00, FUN_004d0a9b, FUN_004d0afc, FUN_004d0ad7};

// FUNCTION: ISLAND2 0x004ce3c0
void FUN_004ce3c0(struct sUnk00401b8e* a)
{
	if (a == &g_unk0x00975e44[116]) {
		if (a->unk0x60 & 2)
			g_unk0x00975e44[163].unk0x60 |= 2;
		else
			g_unk0x00975e44[163].unk0x60 &= ~2;
	}
	else if (a == &g_unk0x00975e44[121]) {
		if (a->unk0x60 & 2)
			g_unk0x00975e44[173].unk0x60 |= 2;
		else
			g_unk0x00975e44[173].unk0x60 &= ~2;
		if (a->unk0x60 & 2)
			g_unk0x00975e44[165].unk0x60 |= 2;
		else
			g_unk0x00975e44[165].unk0x60 &= ~2;
		if (a->unk0x60 & 2)
			g_unk0x00975e44[122].unk0x60 |= 2;
		else
			g_unk0x00975e44[122].unk0x60 &= ~2;
		if (a->unk0x60 & 2)
			g_unk0x00975e44[374].unk0x60 |= 2;
		else
			g_unk0x00975e44[374].unk0x60 &= ~2;
		if (a->unk0x60 & 2)
			g_unk0x00975e44[378].unk0x60 |= 2;
		else
			g_unk0x00975e44[378].unk0x60 &= ~2;
		if (a->unk0x60 & 2)
			g_unk0x00975e44[379].unk0x60 |= 2;
		else
			g_unk0x00975e44[379].unk0x60 &= ~2;
	}
	else if (a == &g_unk0x00975e44[115]) {
		if (a->unk0x60 & 2)
			g_unk0x00975e44[113].unk0x60 |= 2;
		else
			g_unk0x00975e44[113].unk0x60 &= ~2;
		if (a->unk0x60 & 2)
			g_unk0x00975e44[114].unk0x60 |= 2;
		else
			g_unk0x00975e44[114].unk0x60 &= ~2;
		if (a->unk0x60 & 2)
			g_unk0x00975e44[155].unk0x60 |= 2;
		else
			g_unk0x00975e44[155].unk0x60 &= ~2;
	}
	else if (a == &g_unk0x00975e44[129]) {
		if (a->unk0x60 & 2)
			g_unk0x00975e44[166].unk0x60 |= 2;
		else
			g_unk0x00975e44[166].unk0x60 &= ~2;
	}
	else if (a == &g_unk0x00975e44[123]) {
		if (a->unk0x60 & 2)
			g_unk0x00975e44[112].unk0x60 |= 2;
		else
			g_unk0x00975e44[112].unk0x60 &= ~2;
	}
	else if (a == &g_unk0x00975e44[131]) {
		if (a->unk0x60 & 2)
			g_unk0x00975e44[377].unk0x60 |= 2;
		else
			g_unk0x00975e44[377].unk0x60 &= ~2;
		if (a->unk0x60 & 2)
			g_unk0x00975e44[376].unk0x60 |= 2;
		else
			g_unk0x00975e44[376].unk0x60 &= ~2;
		if (a->unk0x60 & 2)
			g_unk0x00975e44[376].unk0x60 |= 2;
		else
			g_unk0x00975e44[376].unk0x60 &= ~2;
	}
}

// FUNCTION: ISLAND2 0x004ce884
int FUN_004ce884(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004ce884* pThis = (struct sUnk004ce884*) b;

	if ((d & pThis->unk0x1c) != pThis->unk0x1e) {
		pThis->unk0x60 = 0;
		if (pThis->unk0x18 > 1)
			return 2;
		return 0;
	}
	if (!pThis->unk0x60) {
		pThis->unk0x60 = 1;
		if (pThis->unk0x18 > 1)
			pThis->unk0x44 = (FUN_00411495(pThis->unk0x18)) * 0.01f;
		else {
			pThis->unk0x48 = 0.0f;
			pThis->unk0x44 = 1.0f;
		}
		pThis->unk0x24 = -PI / 2;
		pThis->unk0x4c = 0.5234988f;
		pThis->unk0x28 = -12.566371f;
		pThis->unk0x2c = -12.566371f;
		pThis->unk0x30 = -12.566371f;
		COPY_POSITION(pThis->unk0x34, pThis->unk0x40);
		pThis->unk0x40->unk0x60 |= 2;
		pThis->unk0x20 = 0.0f;
		if (pThis->unk0x14 & 0x100)
			pThis->unk0x24 = PI / 2;
		else
			pThis->unk0x24 = -PI / 2;
	}
	pThis->unk0x40->unk0x60 |= 2;
	return 2;
}

// FUNCTION: ISLAND2 0x004ce9fc
void FUN_004ce9fc(struct sUnk00401b8e* a, struct sUnk004ce884* b)
{
	struct sUnk004ce884* actor;

	actor = b;
	FUN_00422342(&actor->unk0x40->unk0x0c, actor->unk0x28 + actor->unk0x40->unk0x4c, actor->unk0x2c + actor->unk0x40->unk0x50, actor->unk0x30 + actor->unk0x40->unk0x54, actor->unk0x34.x, actor->unk0x5c + actor->unk0x34.y, actor->unk0x34.z, actor->unk0x50, actor->unk0x54, actor->unk0x58);
}

// Unproven: the double conversion of the absolute value.
// FUNCTION: ISLAND2 0x004cea99
int FUN_004cea99(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004ce884* pThis = (struct sUnk004ce884*) b;
	float distSq;
	int done;
	float diff;
	float rest;
	struct sUnk0044406e* pOther;
	int needed;
	float scale;

	done = 0;
	needed = 0;
	pOther = a->unk0x5c;
	if (!pThis->unk0x60)
		return 1;
	pThis->unk0x5c = 0.0f;
	diff = pThis->unk0x44 - pThis->unk0x48;
	pThis->unk0x58 = 1.0f;
	pThis->unk0x54 = 1.0f;
	pThis->unk0x50 = 1.0f;
	if (pThis->unk0x14 & 0xf) {
		needed = 1;
		if (pThis->unk0x14 & 0x100) {
			scale = (float) (1.0f - sin(pThis->unk0x4c));
			rest = scale;
		}
		else {
			scale = sin(pThis->unk0x4c);
			rest = 1.0f - scale;
		}
		distSq = (float) (sin(pThis->unk0x24) * rest) + scale;
		pThis->unk0x24 += PER_FRAME(0.333f);
		pThis->unk0x20 += PER_FRAME(1.0f);
		if (pThis->unk0x20 >= 10.0f) {
			pThis->unk0x4c += PER_FRAME(0.01f);
			if (pThis->unk0x4c >= PI / 2) {
				if (pThis->unk0x14 & 0x100)
					distSq = 0.0f;
				else
					distSq = 1.0f;
				done = 1;
			}
		}
		if (pThis->unk0x14 & 1)
			pThis->unk0x50 = distSq;
		if (pThis->unk0x14 & 2)
			pThis->unk0x54 = distSq;
		if (pThis->unk0x14 & 4)
			pThis->unk0x58 = distSq;
		if (pThis->unk0x14 & 8) {
			float wave;
			float rise;

			wave = (float) (sin(pThis->unk0x24) * rest);
			rise = wave * 10.0f;
			pThis->unk0x5c = (float) (double) (float) fabs(rise);
		}
	}
	pThis->unk0x50 *= diff;
	pThis->unk0x54 *= diff;
	pThis->unk0x58 *= diff;
	pThis->unk0x50 += pThis->unk0x48;
	pThis->unk0x54 += pThis->unk0x48;
	pThis->unk0x58 += pThis->unk0x48;
	if (pThis->unk0x14 & 0x70) {
		if (pThis->unk0x14 & 0x10) {
			pThis->unk0x28 += 0.1570796f;
			needed |= 2;
			if (pThis->unk0x28 > 0.0f) {
				pThis->unk0x28 = 0.0f;
				done |= 2;
			}
		}
		if (pThis->unk0x14 & 0x20) {
			pThis->unk0x2c += 0.1570796f;
			needed |= 4;
			if (pThis->unk0x2c > 0.0f) {
				pThis->unk0x2c = 0.0f;
				done |= 4;
			}
		}
		if (pThis->unk0x14 & 0x40) {
			pThis->unk0x30 += 0.1570796f;
			needed |= 8;
			if (pThis->unk0x30 > 0.0f) {
				pThis->unk0x30 = 0.0f;
				done |= 8;
			}
		}
	}
	if (done == needed || !FUN_00441102()) {
		if (pThis->unk0x14 & 0x100)
			pThis->unk0x40->unk0x60 &= ~2;
		pThis->unk0x58 = 1.0f;
		pThis->unk0x54 = 1.0f;
		pThis->unk0x50 = 1.0f;
		pThis->unk0x50 *= diff;
		pThis->unk0x54 *= diff;
		pThis->unk0x58 *= diff;
		pThis->unk0x50 += pThis->unk0x48;
		pThis->unk0x54 += pThis->unk0x48;
		pThis->unk0x58 += pThis->unk0x48;
		pThis->unk0x48 = pThis->unk0x44;
		FUN_004ce3c0(pThis->unk0x40);
		pThis->unk0x30 = 0.0f;
		pThis->unk0x2c = 0.0f;
		pThis->unk0x28 = 0.0f;
		pThis->unk0x5c = 0.0f;
		pThis->unk0x60 = 0;
		if (pThis->unk0x00.unk0x00 > 2) {
			if (pThis->unk0x1c == pThis->unk0x1e)
				FUN_0041158c(pThis->unk0x00.unk0x00, pThis->unk0x1c);
			else
				FUN_0041153b(pThis->unk0x00.unk0x00, pThis->unk0x1c);
		}
	}
	if (pThis->unk0x18 <= 1)
		FUN_004ce9fc(pThis->unk0x40, (struct sUnk004ce884*) b);
	return 1;
}

// FUNCTION: ISLAND2 0x004cefa8
int FUN_004cefa8(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004ce884* pThis = (struct sUnk004ce884*) b;
	int status;
	struct sUnk0044406e* pActor;

	pActor = a->unk0x5c;
	if (pThis->unk0x18 > 1) {
		status = FUN_00411495(pThis->unk0x18);
		if (status > 1)
			a->unk0x60 |= 2;
		else
			a->unk0x60 &= ~2;
		FUN_004ce9fc(pThis->unk0x40, (struct sUnk004ce884*) b);
	}
	else
		status = 100;
	FUN_0042b080(pThis->unk0x40, b, c, d);
	if (pThis->unk0x18 > 1)
		FUN_004220a1(&pThis->unk0x40->unk0x0c, pThis->unk0x40->unk0x4c, pThis->unk0x40->unk0x50, pThis->unk0x40->unk0x54);
	return 1;
}

static const struct FilePart saved004ce884[] = {
	FILE_PART(0x20, struct sUnk004ce884, unk0x20),
	FILE_POINTER(0x40, struct sUnk004ce884, unk0x40)
};

// FUNCTION: ISLAND2 0x004cf09a
int FUN_004cf09a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004ce884* pThis = (struct sUnk004ce884*) a;

	if (!*b)
		return -1;
	else {
		int n;
		char name[4];
		int total;
		char* out;

		out = (char*) *b;
		name[0] = 0;
		name[1] = 0;
		name[2] = 0;
		name[3] = 0;
		total = 0;
		n = 68;
		WriteLayout(out, pThis, 0x64, saved004ce884, PART_COUNT(saved004ce884));
		total += n;
		out += n;
		n = 4;
		if (!pThis->unk0x40)
			memcpy(out, name, n);
		else
			memcpy(out, pThis->unk0x40, n);
		total += n;
		return total;
	}
}

// FUNCTION: ISLAND2 0x004cf170
int FUN_004cf170(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004ce884* pThis = (struct sUnk004ce884*) a;
	char name[8];
	int part;
	int length;
	char* source;

	source = (char*) b;
	length = 0;
	part = 68;
	LoadLayout(pThis, source, 0x64, saved004ce884, PART_COUNT(saved004ce884));
	length += part;
	source += part;
	part = 4;
	memcpy(name, source, part);
	length += part;
	pThis->unk0x40 = FUN_00413999(name);
	return 1;
}

// FUNCTION: ISLAND2 0x004cf219
struct sUnk0041abfe* FUN_004cf219(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004cf219* pData = (struct sUnk004cf219*) b;
	struct sUnk004ce884* pThis;

	if (!c) {
		pThis = (struct sUnk004ce884*) FUN_0041c028(sizeof(struct sUnk004ce884), 1, FILE_NAME, 726);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9ef0;
	}
	else
		pThis = (struct sUnk004ce884*) c;
	pThis->unk0x00.unk0x00 = 1;
	pThis->unk0x00.unk0x0c = 0;
	pThis->unk0x00.unk0x0e = 1;
	pThis->unk0x5c = 0.0f;
	pThis->unk0x60 = 0;
	pThis->unk0x58 = 1.0f;
	pThis->unk0x54 = 1.0f;
	pThis->unk0x50 = 1.0f;
	pThis->unk0x30 = 0.0f;
	pThis->unk0x2c = 0.0f;
	pThis->unk0x28 = 0.0f;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x48 = 0.0f;
	pThis->unk0x44 = 1.0f;
	pThis->unk0x18 = pData->unk0x0c;
	if (pThis->unk0x18 > 1) {
		pThis->unk0x44 = (FUN_00411495(pThis->unk0x18)) * 0.01f;
		pThis->unk0x58 = pThis->unk0x44;
		pThis->unk0x54 = pThis->unk0x58;
		pThis->unk0x50 = pThis->unk0x54;
	}
	if (!pData->unk0x08)
		pThis->unk0x40 = a;
	else
		pThis->unk0x40 = pData->unk0x08;
	COPY_POSITION(pThis->unk0x34, pThis->unk0x40);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004cf3aa
int FUN_004cf3aa(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004ce884* pThis = (struct sUnk004ce884*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004cf3da
void FUN_004cf3da(struct sUnk00401b8e* a, struct sUnk00401b8e* b, struct sUnk00401b8e* c, struct sUnk00401b8e* d)
{
	g_unk0x05d4a384[0] = a;
	g_unk0x05d4a384[1] = b;
	g_unk0x05d4a384[2] = c;
	g_unk0x05d4a384[3] = d;
}

// FUNCTION: ISLAND2 0x004cf401
void FUN_004cf401(int a, int b, int c, int d)
{
	g_unk0x05d4a394[0] = a;
	g_unk0x05d4a394[1] = b;
	g_unk0x05d4a394[2] = c;
	g_unk0x05d4a394[3] = d;
}

// FUNCTION: ISLAND2 0x004cf428
int FUN_004cf428(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004cf428* pThis = (struct sUnk004cf428*) b;
	int ok;
	int count;
	int player;

	player = g_unk0x009ccafc;
	if ((d & pThis->unk0x1c) != pThis->unk0x1e) {
		a->unk0x60 &= ~2;
		return 0;
	}
	if (pThis->unk0x24 > 0.0f) {
		pThis->unk0x24 -= PER_FRAME(1.0f);
		if (pThis->unk0x24 <= 0.0f) {
			pThis->unk0x24 = -1.0f;
			count = FUN_00411495(196);
			FUN_00433730(pThis->unk0x14, 1, 1, 1);
			FUN_00433730(pThis->unk0x18, 1, 1, 1);
			FUN_004410dc(g_unk0x05d4a394[count]);
			player = -1;
			pThis->unk0x20 = 1;
			FUN_004114ea(196, 1);
		}
		else
			return 1;
	}
	if (pThis->unk0x20) {
		if (pThis->unk0x00.unk0x00 > 2) {
			if (pThis->unk0x1c == pThis->unk0x1e)
				FUN_0041158c(pThis->unk0x00.unk0x00, pThis->unk0x1c);
			else
				FUN_0041153b(pThis->unk0x00.unk0x00, pThis->unk0x1c);
		}
		return 1;
	}
	if (pThis->unk0x24 < 0.0f || !(a->unk0x60 & 2)) {
		if (pThis->unk0x00.unk0x00 > 2) {
			if (pThis->unk0x00.unk0x0c == pThis->unk0x00.unk0x0e)
				FUN_0041158c(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
			else
				FUN_0041153b(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
		}
		return 0;
	}
	ok = 0;
	if (FUN_00411495(94) & 5)
		ok = 1;
	else
		FUN_00411495(94);
	if (c->unk0x18 <= g_unk0x008b9f20 && ok) {
		float dist;
		struct Vector3 diff;

		diff.x = g_unk0x009ccb00->unk0x0c.x - a->unk0x0c.x;
		diff.y = g_unk0x009ccb00->unk0x0c.y - a->unk0x0c.y;
		diff.z = g_unk0x009ccb00->unk0x0c.z - a->unk0x0c.z;
		if (diff.y < -2.5f)
			diff.y += 2.5f;
		else if (diff.y > 2.5f)
			diff.y -= 2.5f;
		else
			diff.y = 0.0f;
		dist = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
		if (dist <= g_unk0x008b9f20 && a->unk0x60 & 2) {
			FUN_004114ea(165, 1);
			a->unk0x60 &= ~2;
			pThis->unk0x24 = 15.0f;
			FUN_004336d0(pThis->unk0x18, &a->unk0x0c);
			FUN_00433730(pThis->unk0x18, 2, 1, 1);
			FUN_0042a1a0(g_unk0x05de1d58);
			return 1;
		}
	}
	a->unk0x50 += 0.1f;
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, a->unk0x0c.x, a->unk0x0c.y, a->unk0x0c.z);
	FUN_004336d0(pThis->unk0x14, &a->unk0x0c);
	FUN_00433730(pThis->unk0x14, 2, 1, 1);
	return 1;
}

// FUNCTION: ISLAND2 0x004cf810
int FUN_004cf810(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cf428* pThis = (struct sUnk004cf428*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004cf82a
int FUN_004cf82a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004cf428* pThis = (struct sUnk004cf428*) a;

	if (!*b)
		return -1;
	else {
		int part;
		int length;
		char* out;

		out = (char*) *b;
		length = 0;
		part = 8;
		memcpy(out, &pThis->unk0x20, part);
		length += part;
		out += part;
		return length;
	}
}

// FUNCTION: ISLAND2 0x004cf8a4
int FUN_004cf8a4(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004cf428* pThis = (struct sUnk004cf428*) a;
	int part;
	int length;
	char* source;

	source = (char*) b;
	length = 0;
	part = 8;
	memcpy(&pThis->unk0x20, source, part);
	length += part;
	source += part;
	return 1;
}

// FUNCTION: ISLAND2 0x004cf911
struct sUnk0041abfe* FUN_004cf911(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004cf911* pData = (struct sUnk004cf911*) b;
	struct sUnk004cf428* pThis;
	int i;

	if (!c) {
		pThis = (struct sUnk004cf428*) FUN_0041c028(sizeof(struct sUnk004cf428), 1, FILE_NAME, 1282);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9f08;
		pThis->unk0x18 = FUN_004335f0("TWINKLE01.par", &g_unk0x00975e44[4].unk0x0c, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
		pThis->unk0x14 = FUN_004335f0("TWINKLE02.par", &g_unk0x00975e44[4].unk0x0c, 0.0f, 1.6f, 0.0f, -PI / 2, 0.0f, 0.0f, 1, 1, 1);
	}
	else
		pThis = (struct sUnk004cf428*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = 0;
	pThis->unk0x00.unk0x0e = 0;
	pThis->unk0x1c = e;
	pThis->unk0x1e = f;
	pThis->unk0x20 = 0;
	pThis->unk0x24 = 0.0f;
	if ((FUN_00411495(pThis->unk0x00.unk0x00) & pThis->unk0x00.unk0x0c) != pThis->unk0x00.unk0x0e) {
		a->unk0x60 &= ~2;
		for (i = 0; i < 4; i++) {
			if (g_unk0x05d4a384[i] && !(g_unk0x05d4a384[i]->unk0x60 & 2)) {
				g_unk0x05d4a384[i]->unk0x60 |= 2;
				FUN_004ce3c0(g_unk0x05d4a384[i]);
				break;
			}
		}
	}
	a->unk0x60 |= 0x10;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004cfae5
int FUN_004cfae5(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cf428* pThis = (struct sUnk004cf428*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004cfb15
int FUN_004cfb15(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004cfb15* pThis = (struct sUnk004cfb15*) b;

	if (!(a->unk0x60 & 2)) {
		FUN_00433730(pThis->unk0x5c, 1, 1, 1);
		return 0;
	}
	FUN_00433730(pThis->unk0x5c, 2, 1, 1);
	if (a->unk0x60 & 2)
		FUN_00429ff0(g_unk0x05d49dd8, &a->unk0x0c.x);
	pThis->unk0x60 += PER_FRAME(0.4f);
	return 2;
}

// FUNCTION: ISLAND2 0x004cfbb1
int FUN_004cfbb1(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cfb15* pThis = (struct sUnk004cfb15*) b;

	if (!(a->unk0x60 & 1))
		return 2;
	return 2;
}

// Unproven: the block of its own around the scaling.
// FUNCTION: ISLAND2 0x004cfbe0
int FUN_004cfbe0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004cfb15* pThis = (struct sUnk004cfb15*) b;
	float stretch;
	float wave;
	float rise;
	float turn;
	float scale;

	if (!(a->unk0x60 & 1))
		return 1;
	wave = sin(pThis->unk0x60);
	turn = (float) (sin(pThis->unk0x60) * 0.025f);
	a->unk0x54 = turn + pThis->unk0x54;
	FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, pThis->unk0x14.x, pThis->unk0x14.y, pThis->unk0x14.z);
	stretch = (float) fabs(wave) * 0.125f;
	rise = stretch * 0.25f + pThis->unk0x58;
	scale = stretch * 0.5f + 0.9375f;
	{
		struct Vector3 row;

		COPY_ROW(row, a->unk0x0c, 2);
		row.x *= scale;
		row.y *= scale;
		row.z *= scale;
		a->unk0x0c.m[2][0] = row.x;
		a->unk0x0c.m[2][1] = row.y;
		a->unk0x0c.m[2][2] = row.z;
		COPY_ROW(row, a->unk0x0c, 0);
		row.x *= scale;
		row.y *= scale;
		row.z *= scale;
		a->unk0x0c.m[0][0] = row.x;
		a->unk0x0c.m[0][1] = row.y;
		a->unk0x0c.m[0][2] = row.z;
		COPY_ROW(row, a->unk0x0c, 1);
		row.x *= scale;
		row.y *= scale;
		row.z *= scale;
		a->unk0x0c.m[1][0] = row.x;
		a->unk0x0c.m[1][1] = row.y;
		a->unk0x0c.m[1][2] = row.z;
	}
	a->unk0x0c.y = rise * 8.0f;
	FUN_0042b080(a, b, c, d);
	a->unk0x0c = pThis->unk0x14;
	return 1;
}

// FUNCTION: ISLAND2 0x004cfdfd
int FUN_004cfdfd(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004cfb15* pThis = (struct sUnk004cfb15*) a;

	*b = &pThis->unk0x60;
	return SAVED_SIZE(struct sUnk004cfb15, unk0x60);
}

// FUNCTION: ISLAND2 0x004cfe22
int FUN_004cfe22(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004cfb15* pThis = (struct sUnk004cfb15*) a;

	memcpy(&pThis->unk0x60, b, SAVED_SIZE(struct sUnk004cfb15, unk0x60));
	return 1;
}

// FUNCTION: ISLAND2 0x004cfe5b
struct sUnk0041abfe* FUN_004cfe5b(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004cfe5b* pData = (struct sUnk004cfe5b*) b;
	struct sUnk004cfb15* pThis;

	if (!c) {
		pThis = (struct sUnk004cfb15*) FUN_0041c028(sizeof(struct sUnk004cfb15), 1, FILE_NAME, 1754);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9f28;
	}
	else
		pThis = (struct sUnk004cfb15*) c;
	if (!c)
		pThis->unk0x5c = FUN_00429900("notes01.par", &g_unk0x00975e44[127].unk0x0c, 0.0f, 0.0f, 0.0f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x60 = 0.0f;
	pThis->unk0x14 = a->unk0x0c;
	pThis->unk0x54 = a->unk0x54;
	pThis->unk0x58 = a->unk0x0c.y * 0.125f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004cff4d
int FUN_004cff4d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cfb15* pThis = (struct sUnk004cfb15*) b;

	FUN_0042a0b0(g_unk0x05d49dd8);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x004cff8c
int FUN_004cff8c(float* a, float b, float c, int d)
{
	if (b < 0.0f) {
		if (*a < c) {
			*a = c;
			return d;
		}
	}
	else if (*a > c) {
		*a = c;
		return d;
	}
	return -1;
}

// FUNCTION: ISLAND2 0x004cffde
int FUN_004cffde(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004cffde* pThis = (struct sUnk004cffde*) b;
	struct Vector3 pos;
	int next;
	struct Vector3 delta;
	int pressed;
	float dist;

	dist = -1.0f;
	next = -1;
	pressed = 0;
	if (FUN_00441102())
		return 0;
	if (!(a->unk0x60 & 2))
		return 0;
	if (!pThis->unk0x3c && pThis->unk0x38 < 0) {
		if (!(g_unk0x00975e80 & 0x40))
			return 0;
		if (!(FUN_00411495(94) & 5))
			return 0;
	}
	FUN_00422772(&pos, &a->unk0x0c, &pThis->unk0x1c);
	delta.x = g_unk0x009ccb00->unk0x0c.x - pos.x;
	delta.y = g_unk0x009ccb00->unk0x0c.y - pos.y;
	delta.z = g_unk0x009ccb00->unk0x0c.z - pos.z;
	if ((float) fabs(delta.y) > 4.0f)
		return 0;
	delta.y = 0.0f;
	dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
	if (dist < pThis->unk0x14 && pThis->unk0x38 >= 0)
		FUN_0041153b(12, 32);
	switch (pThis->unk0x3c) {
	case 2:
		if (g_unk0x00975e80 & 0x40 && pThis->unk0x38 < 0)
			pressed = 1;
		break;
	case 1:
		if (dist <= g_unk0x05d4a380 && pThis->unk0x38 < 0) {
			FUN_00881810(&delta);
			delta.x *= PER_FRAME(0.1f);
			delta.y *= PER_FRAME(0.1f);
			delta.z *= PER_FRAME(0.1f);
			g_unk0x009ccb00->unk0x0c.x += delta.x;
			g_unk0x009ccb00->unk0x0c.y += delta.y;
			g_unk0x009ccb00->unk0x0c.z += delta.z;
		}
		pThis->unk0x40 += PER_FRAME(pThis->unk0x2c);
		next = FUN_004cff8c(&pThis->unk0x40, pThis->unk0x2c, pThis->unk0x30, 2);
		break;
	case 3:
		if (dist <= g_unk0x05d4a380 && pThis->unk0x38 < 0) {
			FUN_00881810(&delta);
			delta.x *= PER_FRAME(0.1f);
			delta.y *= PER_FRAME(0.1f);
			delta.z *= PER_FRAME(0.1f);
			g_unk0x009ccb00->unk0x0c.x += delta.x;
			g_unk0x009ccb00->unk0x0c.y += delta.y;
			g_unk0x009ccb00->unk0x0c.z += delta.z;
		}
		pThis->unk0x40 -= PER_FRAME(pThis->unk0x2c);
		next = FUN_004cff8c(&pThis->unk0x40, -pThis->unk0x2c, pThis->unk0x28, 0);
		break;
	}
	switch (pThis->unk0x3c) {
	case 0:
		if (dist < pThis->unk0x14)
			pThis->unk0x3c = 1;
		break;
	case 2:
		if (pressed)
			pThis->unk0x3c = 3;
		else if (!(pThis->unk0x36 & 1) && ((dist > pThis->unk0x18 && pThis->unk0x38 < 0) || (dist > pThis->unk0x14 && pThis->unk0x38 >= 0)))
			pThis->unk0x3c = 3;
		else if (dist <= g_unk0x05d4a37c && pThis->unk0x38 >= 0 && FUN_00411495(94) & 5)
			FUN_004114b7(5, pThis->unk0x38);
		break;
	case 1:
	case 3:
		{
			struct Matrix4* bone;

			bone = FUN_00425a00(a->unk0x04, pThis->unk0x34);
			FUN_004220a1(bone, 0.0f, pThis->unk0x40, 0.0f);
			if (next != -1)
				pThis->unk0x3c = next;
		}
		break;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x004d045c
int FUN_004d045c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cffde* pThis = (struct sUnk004cffde*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004d0476
int FUN_004d0476(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004cffde* pThis = (struct sUnk004cffde*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d04b2
int FUN_004d04b2(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004cffde* pThis = (struct sUnk004cffde*) a;

	*b = &pThis->unk0x3c;
	return SAVED_SIZE(struct sUnk004cffde, unk0x3c);
}

// FUNCTION: ISLAND2 0x004d04d7
int FUN_004d04d7(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004cffde* pThis = (struct sUnk004cffde*) a;

	memcpy(&pThis->unk0x3c, b, SAVED_SIZE(struct sUnk004cffde, unk0x3c));
	return 1;
}

// FUNCTION: ISLAND2 0x004d0510
struct sUnk0041abfe* FUN_004d0510(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004d0510* pData = (struct sUnk004d0510*) b;
	struct Matrix4* object;
	struct Vector3 vDir;
	int kind;
	float fAngle;
	struct sUnk004cffde* pThis;
	struct Vector3 pos;

	if (!c) {
		pThis = (struct sUnk004cffde*) FUN_0041c028(sizeof(struct sUnk004cffde), 1, FILE_NAME, 2270);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9f40;
	}
	else
		pThis = (struct sUnk004cffde*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x38 = pData->unk0x10;
	if (pThis->unk0x38 >= 0)
		pThis->unk0x14 = 12.0f;
	else
		pThis->unk0x14 = 6.0f;
	kind = FUN_004259e0(a->unk0x04);
	pThis->unk0x34 = pData->unk0x04;
	if (kind > pData->unk0x04) {
		object = FUN_00425a00(a->unk0x04, pThis->unk0x34);
		pThis->unk0x1c.x = object->x;
		pThis->unk0x1c.y = object->y;
		pThis->unk0x1c.z = object->z;
		if (pData->unk0x0c & 0x300) {
			COPY_ROW(pos, *object, 0);
			pos.x *= 1.22f;
			pos.y *= 1.22f;
			pos.z *= 1.22f;
			if (pData->unk0x0c & 0x100) {
				pThis->unk0x1c.x -= pos.x;
				pThis->unk0x1c.y -= pos.y;
				pThis->unk0x1c.z -= pos.z;
			}
			else {
				pThis->unk0x1c.x += pos.x;
				pThis->unk0x1c.y += pos.y;
				pThis->unk0x1c.z += pos.z;
			}
		}
		else if (pData->unk0x0c & 0xc00) {
			COPY_ROW(pos, *object, 2);
			pos.x *= 1.22f;
			pos.y *= 1.22f;
			pos.z *= 1.22f;
			if (pData->unk0x0c & 0x400) {
				pThis->unk0x1c.x -= pos.x;
				pThis->unk0x1c.y -= pos.y;
				pThis->unk0x1c.z -= pos.z;
			}
			else {
				pThis->unk0x1c.x += pos.x;
				pThis->unk0x1c.y += pos.y;
				pThis->unk0x1c.z += pos.z;
			}
		}
		fAngle = sqrt(pThis->unk0x1c.x * pThis->unk0x1c.x + pThis->unk0x1c.y * pThis->unk0x1c.y + pThis->unk0x1c.z * pThis->unk0x1c.z);
		fAngle += pThis->unk0x14;
		pThis->unk0x18 = fAngle * fAngle;
		pThis->unk0x14 = SQUARE(pThis->unk0x14);
		g_unk0x05d4a380 = 16.0f;
		g_unk0x05d4a37c = 4.3264f;
		COPY_ROW(vDir, *object, 2);
		pThis->unk0x28 = atan2(vDir.x, vDir.z);
		pThis->unk0x30 = pThis->unk0x28 - pData->unk0x08;
		pThis->unk0x2c = -pData->unk0x00;
		pThis->unk0x36 = pData->unk0x0c;
		pThis->unk0x40 = pThis->unk0x28;
		FUN_004220a1(object, 0.0f, pThis->unk0x40, 0.0f);
	}
	else
		pThis->unk0x00.unk0x00 = 1;
	pThis->unk0x3c = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d08b6
int FUN_004d08b6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004cffde* pThis = (struct sUnk004cffde*) b;

	FUN_0041c050(b);
	return 1;
}

// Unproven: the test that does nothing, and the block around bone.
// FUNCTION: ISLAND2 0x004d08e6
int FUN_004d08e6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk004d08e6* pThis = (struct sUnk004d08e6*) b;
	struct Vector3 pos;
	int state = UNSET_INT;

	COPY_POSITION(pos, a);
	if (a->unk0x60 & 2) {
	}
	switch (pThis->unk0x24) {
	case 0:
		pThis->unk0x24 = 1;
		FALLTHROUGH;
	case 1:
		pThis->unk0x28 += PER_FRAME(pThis->unk0x18);
		state = FUN_004cff8c(&pThis->unk0x28, pThis->unk0x18, pThis->unk0x1c, 2);
		break;
	case 2:
		pThis->unk0x24 = 3;
		FALLTHROUGH;
	case 3:
		pThis->unk0x28 -= PER_FRAME(pThis->unk0x18);
		state = FUN_004cff8c(&pThis->unk0x28, -pThis->unk0x18, pThis->unk0x14, 0);
		break;
	}
	if (state != -1)
		pThis->unk0x24 = state;
	{
		struct Matrix4* bone;

		bone = FUN_00425a00(a->unk0x04, pThis->unk0x20);
		if (pThis->unk0x22 & 0x20)
			FUN_004220a1(bone, 0.0f, pThis->unk0x28, 0.0f);
		else if (pThis->unk0x22 & 0x40)
			FUN_004220a1(bone, 0.0f, 0.0f, pThis->unk0x28);
		else
			FUN_004220a1(bone, pThis->unk0x28, 0.0f, 0.0f);
	}
	return 0;
}

// FUNCTION: ISLAND2 0x004d0a81
int FUN_004d0a81(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d08e6* pThis = (struct sUnk004d08e6*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x004d0a9b
int FUN_004d0a9b(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk004d08e6* pThis = (struct sUnk004d08e6*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x004d0ad7
int FUN_004d0ad7(struct sUnk0041abfe* a, void** b)
{
	struct sUnk004d08e6* pThis = (struct sUnk004d08e6*) a;

	*b = &pThis->unk0x24;
	return SAVED_SIZE(struct sUnk004d08e6, unk0x24);
}

// FUNCTION: ISLAND2 0x004d0afc
int FUN_004d0afc(struct sUnk0041abfe* a, void* b)
{
	struct sUnk004d08e6* pThis = (struct sUnk004d08e6*) a;

	memcpy(&pThis->unk0x24, b, SAVED_SIZE(struct sUnk004d08e6, unk0x24));
	return 1;
}

// FUNCTION: ISLAND2 0x004d0b35
struct sUnk0041abfe* FUN_004d0b35(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk004d0b35* pData = (struct sUnk004d0b35*) b;
	struct Matrix4* object;
	struct Vector3 vDir;
	int kind;
	struct sUnk004d08e6* pThis;

	if (!c) {
		pThis = (struct sUnk004d08e6*) FUN_0041c028(sizeof(struct sUnk004d08e6), 1, FILE_NAME, 2675);
		pThis->unk0x00.unk0x04 = &g_unk0x008b9f58;
	}
	else
		pThis = (struct sUnk004d08e6*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	kind = FUN_004259e0(a->unk0x04);
	pThis->unk0x20 = pData->unk0x04;
	if (kind > pData->unk0x04) {
		object = FUN_00425a00(a->unk0x04, pThis->unk0x20);
		COPY_ROW(vDir, *object, 2);
		pThis->unk0x14 = -pData->unk0x0c;
		pThis->unk0x1c = -pData->unk0x08;
		pThis->unk0x18 = -pData->unk0x00;
		if (pThis->unk0x18 < 0.0f && pThis->unk0x14 < pThis->unk0x1c)
			pThis->unk0x1c -= 2 * PI;
		else if (pThis->unk0x18 > 0.0f && pThis->unk0x14 > pThis->unk0x1c)
			pThis->unk0x1c += 2 * PI;
		pThis->unk0x28 = pThis->unk0x14;
		FUN_004220a1(object, 0.0f, pThis->unk0x28, 0.0f);
		pThis->unk0x22 = pData->unk0x10;
	}
	else
		pThis->unk0x00.unk0x00 = 1;
	pThis->unk0x24 = 0;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x004d0d00
int FUN_004d0d00(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk004d08e6* pThis = (struct sUnk004d08e6*) b;

	FUN_0042a0b0(g_unk0x05d49f98);
	FUN_0041c050(b);
	return 1;
}
