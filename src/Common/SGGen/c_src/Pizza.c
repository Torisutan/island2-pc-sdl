#include <math.h>
#include <stddef.h>
#include <string.h>

#include "Restored.h"
#include "Collision.h"
#include "FileLayout.h"
#include "maths.h"
#include "notset.h"
#include "Pizza.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041aa00.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk008765e0.h"
#include "unk00880ad0.h"
#include "unk00881810.h"
#include "Common/CSM/c_hdrs/unk00440fe0.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\Pizza.c"

struct sUnk0041af55 g_unk0x00974b10 = {FUN_008744c2, FUN_00874be0, FUN_00875089, FUN_00874c70, FUN_00874e60, FUN_00874d54};
// GLOBAL: ISLAND2 0x00974b28
float g_unk0x00974b28 = 1600.0f;
// GLOBAL: ISLAND2 0x00974b2c
float g_unk0x00974b2c = 6400.0f;
// GLOBAL: ISLAND2 0x00974b30
float g_unk0x00974b30 = 0.5f;
// GLOBAL: ISLAND2 0x00974b34
float g_unk0x00974b34 = 0.5f;
struct sUnk0041af55 g_unk0x00974b38 = {FUN_0087511f, FUN_008753d6, FUN_008757ef, FUN_008753e9, FUN_008755e8, FUN_008754d5};
// GLOBAL: ISLAND2 0x00974b50
short g_unk0x00974b50 = 30;
// GLOBAL: ISLAND2 0x00974b52
short g_unk0x00974b52 = 5;
// GLOBAL: ISLAND2 0x00974b54
float g_unk0x00974b54 = 23.04f;
struct sUnk0041af55 g_unk0x00974b58 = {FUN_00875e54, NULL, FUN_00876496, FUN_00875fea, FUN_00876333, FUN_0087626a};

// What the three behaviours save: from unk0x20 to the end.
#define PIZZA_END 0x50
#define HELD_END 0x34
#define ATTACHED_END 0x44

static const struct FilePart flyingPizza[] = {
	FILE_PART(0x20, struct sUnk008744c2, unk0x20),
	FILE_POINTER(0x2c, struct sUnk008744c2, unk0x2c),
	FILE_POINTER(0x30, struct sUnk008744c2, unk0x30)
};
static const struct FilePart heldPizza[] = {
	FILE_POINTER(0x20, struct sUnk0087511f, unk0x20),
	FILE_POINTER(0x24, struct sUnk0087511f, unk0x24)
};
static const struct FilePart attached[] = {
	FILE_PART(0x20, struct sUnk00875e54, unk0x20),
	FILE_POINTER(0x24, struct sUnk00875e54, unk0x24)
};

// Who can be hit.
// GLOBAL: ISLAND2 0x05de1db8
struct sUnk00401b8e* g_unk0x05de1db8;
// The pizzas that fly, and their behaviours.
// GLOBAL: ISLAND2 0x05de1dbc
struct sUnk00401b8e* g_unk0x05de1dbc[3];
// GLOBAL: ISLAND2 0x05de1dc8
struct sUnk008744c2* g_unk0x05de1dc8[3];
// The pizzas in the hands, and their behaviours.
// GLOBAL: ISLAND2 0x05de1dd4
struct sUnk00401b8e* g_unk0x05de1dd4;
// GLOBAL: ISLAND2 0x05de1dd8
struct sUnk00401b8e* g_unk0x05de1dd8;
// GLOBAL: ISLAND2 0x05de1ddc
struct sUnk0087511f* g_unk0x05de1ddc;
// GLOBAL: ISLAND2 0x05de1de0
struct sUnk0087511f* g_unk0x05de1de0;

// FUNCTION: ISLAND2 0x00873e90
void FUN_00873e90(float a, float b)
{
	float maxDist;
	int mask;
	int i;
	int oldest;
	int oldBit = UNSET_INT;
	int flag;

	mask = FUN_00411495(99);
	flag = 1;
	maxDist = -1.0f;
	oldest = -1;
	flag = 1;
	for (i = 0; i < 3; i++) {
		if (!(flag & mask)) {
			FUN_0041153b(99, flag);
			g_unk0x05de1dc8[i]->unk0x38 = a;
			g_unk0x05de1dc8[i]->unk0x3c = b;
			g_unk0x05de1dc8[i]->unk0x34 = 16.0f;
			return;
		}
		if (g_unk0x05de1dc8[i]->unk0x44 > maxDist) {
			maxDist = g_unk0x05de1dc8[i]->unk0x44;
			oldest = i;
			oldBit = flag;
		}
		flag <<= 1;
	}
	if (oldest != -1) {
		g_unk0x05de1dbc[oldest]->unk0x60 &= ~2;
		g_unk0x05de1dc8[oldest]->unk0x00.unk0x08 = -1;
		g_unk0x05de1dc8[oldest]->unk0x2c = NULL;
		FUN_0041158c(99, oldBit);
		g_unk0x05de1dc8[oldest]->unk0x42 = 0;
		g_unk0x05de1dc8[oldest]->unk0x30 = NULL;
		g_unk0x05de1dc8[oldest]->unk0x4a = -1;
		FUN_00433730(g_unk0x05de1dc8[oldest]->unk0x18, 1, 1, 1);
		FUN_00433730(g_unk0x05de1dc8[oldest]->unk0x14, 1, 1, 1);
	}
}

// Finds the nearest actor in front of another: the square of the distance, or -1.
// FUNCTION: ISLAND2 0x0087402e
float FUN_0087402e(struct sUnk00401b8e* a, struct Vector3* b, struct sUnk00401b8e** c, float d)
{
	struct sUnk00401b8e* found;
	struct Vector3 loc;
	unsigned int i;
	struct sUnk0044406e* info;
	struct Vector3 vec;
	float da;
	float bestDist;
	float ang;
	float sqr;
	struct Vector3 ownPos;
	struct Vector3 bestDir;
	struct sUnk00401b8e* pOther;

	found = NULL;
	bestDist = 40000.0f;
	COPY_POSITION(ownPos, a);
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (!(g_unk0x00975e44[i].unk0x60 & 2))
			continue;
		info = g_unk0x00975e44[i].unk0x5c;
		if (!info)
			continue;
		if (!(info->unk0x0c & 64))
			continue;
		if (!(info->unk0x0c & 2))
			continue;
		pOther = &g_unk0x00975e44[i];
		COPY_POSITION(loc, pOther);
		vec.x = loc.x - ownPos.x;
		vec.y = loc.y - ownPos.y;
		vec.z = loc.z - ownPos.z;
		sqr = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
		if (sqr > bestDist)
			continue;
		ang = (float) atan2(vec.x, vec.z);
		WRAP_ANGLE(ang);
		WRAP_ANGLE(a->unk0x50);
		da = FABS(a->unk0x50 - ang);
		if (da > PI)
			da = PI * 2.0f - da;
		if (sqr < g_unk0x00974b28)
			da *= g_unk0x00974b30;
		else if (sqr < g_unk0x00974b2c)
			da *= g_unk0x00974b34;
		if (da > d)
			continue;
		bestDist = sqr;
		found = pOther;
		bestDir = vec;
		bestDir.y += 2.66664f;
	}
	if (found) {
		FUN_00881810(&bestDir);
		*b = bestDir;
		*c = found;
		return bestDist;
	}
	return -1.0f;
}

// What the player can do with a pizza: 0 for nothing, 1 to throw it, 2 to hit somebody with it.
// FUNCTION: ISLAND2 0x008742d5
int FUN_008742d5(struct sUnk00401b8e* a)
{
	struct Vector3 dir;
	struct sUnk00401b8e* info;
	float dist;
	int level;

	if (!g_unk0x05de1dbc[0])
		return 0;
	level = FUN_00411495(88);
	if (level >= 56 && level < 61)
		return 0;
	if (level >= 53 && level < 61)
		return 1;
	dist = FUN_0087402e(a, &dir, &info, DEGREES(45.0f));
	if (dist < 0.0f)
		return 1;
	if (dist < 23.04f && g_unk0x05de1dc8[0]) {
		g_unk0x05de1db8 = info;
		return 2;
	}
	return 1;
}

// Finds the nearest actor on a line.
// FUNCTION: ISLAND2 0x0087437f
struct sUnk00401b8e* FUN_0087437f(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d)
{
	struct sUnk00428ab0 ray;
	unsigned int i;
	struct sUnk0044406e* info;
	struct Vector3 vec;
	struct sUnk00401b8e* victim;
	float least;
	float distance;
	struct Vector3 hit;
	struct Vector3 nrm;

	victim = NULL;
	ray.unk0x10 = 3;
	ray.unk0x18 = 1.0f;
	ray.unk0x14 = 1.0f;
	ray.unk0x0c = &hit;
	ray.unk0x08 = &nrm;
	ray.unk0x04 = c;
	ray.unk0x00 = b;
	least = 1e38f;
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		info = g_unk0x00975e44[i].unk0x5c;
		if (info && info->unk0x0c & 64 && FUN_00428ab0(&g_unk0x00975e44[i], &ray, 0)) {
			vec.x = hit.x - b->x;
			vec.y = hit.y - b->y;
			vec.z = hit.z - b->z;
			distance = (float) sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
			if (distance < least) {
				least = distance;
				victim = &g_unk0x00975e44[i];
				*d = hit;
			}
		}
	}
	return victim;
}

// Pizzas thrown at the bots of the island. The file has more lines, which are about a certain bot or a part of the story.
static void CommentThrow(struct sUnk00401b8e* bot, int hit)
{
	static const char* const hits[] = {"LEBBPH02", "LEBBPH04", "LEBBPH05", "LEBBPH06", "LEBBPH07", "LEBBPH08", "LEBBPH09", "LEBBPH10", "LEBBPH11", "LEBBPH12"};
	static const char* const misses[] = {"LEBBPM01", "LEBBPM02", "LEBBPM03", "LEBBPM04", "LEBBPM05", "LEBBPM06", "LEBBPM07"};

	if (!bot || FUN_00411495(89) != 2 || (strncmp(bot->unk0x00, "BB", 2) && strncmp(bot->unk0x00, "RBT", 3)))
		return;
	RestoredSayFrom("_data/messages/LI/English/LGIPIZZA.str", hit ? hits : misses, hit ? 10 : 7);
}

// Unproven: the empty if. The registers show a test there; what it tested is lost.
// FUNCTION: ISLAND2 0x008744c2
int FUN_008744c2(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk008744c2* pThis = (struct sUnk008744c2*) b;
	struct Vector3 start;
	struct Vector3 delta;
	struct Vector3 zero;
	struct Vector3 move;
	struct Vector3 here;
	struct Vector3 vec;
	float t;
	struct Vector3 dest;
	struct Vector3 hit;

	zero.x = 0.0f;
	zero.y = 0.0f;
	zero.z = 0.0f;
	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc) {
		pThis->unk0x48 = 1;
		t = FUN_0042333f(g_unk0x009ccb00->unk0x08);
		if (t < pThis->unk0x38)
			return 0;
		pThis->unk0x4a = FUN_0042332b(g_unk0x009ccb00->unk0x08);
		pThis->unk0x40 = pThis->unk0x00.unk0x0c << 8;
		pThis->unk0x30 = NULL;
		pThis->unk0x42 = 0;
		pThis->unk0x49 = 0;
		a->unk0x60 |= 2;
		a->unk0x0c = g_unk0x009ccb00->unk0x0c;
		pThis->unk0x44 = 0.0f;
		pThis->unk0x30 = NULL;
		pThis->unk0x4c = 0.0f;
	}
	if (pThis->unk0x42) {
	}
	if (!pThis->unk0x42)
		a->unk0x60 |= 2;
	COPY_POSITION(here, a);
	if (pThis->unk0x42)
		pThis->unk0x42--;
	else if (pThis->unk0x48) {
		int anim = FUN_0042332b(g_unk0x009ccb00->unk0x08);

		if ((pThis->unk0x4a > 0 && anim != pThis->unk0x4a) || FUN_00441102()) {
			a->unk0x60 &= ~2;
			pThis->unk0x00.unk0x08 = -1;
			pThis->unk0x2c = NULL;
			FUN_0041158c(99, pThis->unk0x00.unk0x0c);
			pThis->unk0x42 = 0;
			pThis->unk0x30 = NULL;
			pThis->unk0x4a = -1;
		}
		else {
			t = FUN_0042333f(g_unk0x009ccb00->unk0x08);
			if (t >= pThis->unk0x3c) {
				pThis->unk0x48 = 0;
				COPY_ROW(pThis->unk0x20, g_unk0x009ccb00->unk0x0c, 2);
				a->unk0x50 = g_unk0x009ccb00->unk0x50;
				pThis->unk0x2c = NULL;
				FUN_0087402e(a, &pThis->unk0x20, &pThis->unk0x2c, DEGREES(10.0f));
				FUN_004336d0(pThis->unk0x14, &a->unk0x0c);
				FUN_0041153b(pThis->unk0x00.unk0x00, (unsigned short) pThis->unk0x40);
				FUN_00433730(pThis->unk0x14, 2, 1, 1);
				move.x = PER_FRAME(4.0f) * pThis->unk0x20.x;
				move.y = PER_FRAME(4.0f) * pThis->unk0x20.y;
				move.z = PER_FRAME(4.0f) * pThis->unk0x20.z;
				dest.x = here.x + move.x;
				dest.y = here.y + move.y;
				dest.z = here.z + move.z;
				a->unk0x4c = pThis->unk0x4c;
				pThis->unk0x4c -= 0.2f;
				FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, dest.x, dest.y, dest.z);
				FUN_004336d0(pThis->unk0x14, &a->unk0x0c);
				pThis->unk0x44 += PER_FRAME(4.0f);
			}
		}
	}
	else if (!pThis->unk0x30) {
		pThis->unk0x44 += PER_FRAME(4.0f);
		if (pThis->unk0x44 > 144.0f) {
			pThis->unk0x42 = 4;
			CommentThrow(pThis->unk0x2c, 0);
			goto end;
		}
		delta.x = PER_FRAME(4.0f) * pThis->unk0x20.x;
		delta.y = PER_FRAME(4.0f) * pThis->unk0x20.y;
		delta.z = PER_FRAME(4.0f) * pThis->unk0x20.z;
		dest.x = here.x + delta.x;
		dest.y = here.y + delta.y;
		dest.z = here.z + delta.z;
		a->unk0x4c = pThis->unk0x4c;
		pThis->unk0x4c -= 0.2f;
		FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, dest.x, dest.y, dest.z);
		FUN_004336d0(pThis->unk0x14, &a->unk0x0c);
		vec.x = PER_FRAME(1.2f) * delta.x;
		vec.y = PER_FRAME(1.2f) * delta.y;
		vec.z = PER_FRAME(1.2f) * delta.z;
		start.x = here.x - delta.x;
		start.y = here.y - delta.y;
		start.z = here.z - delta.z;
		vec.x = PER_FRAME(2.0f) * delta.x;
		vec.y = PER_FRAME(2.0f) * delta.y;
		vec.z = PER_FRAME(2.0f) * delta.z;
		pThis->unk0x30 = FUN_0087437f(a, &start, &vec, &hit);
		if (pThis->unk0x30) {
			COPY_VECTOR(a->unk0x0c, hit);
			pThis->unk0x42 = 6;
			CommentThrow(pThis->unk0x30, 1);
		}
		else {
			FUN_00876719(c, &start, &vec, &zero, 3, 1.0f, 0.1f, 0x108);
			pThis->unk0x49 = 1;
		}
	}
	else
		pThis->unk0x42 = 5;
end:
	if (pThis->unk0x42 == 1) {
		if (pThis->unk0x00.unk0x00 > 2)
			FUN_0041158c(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0c);
		pThis->unk0x42 = 0;
		pThis->unk0x30 = NULL;
		FUN_00433730(pThis->unk0x18, 1, 1, 1);
		FUN_00433730(pThis->unk0x14, 1, 1, 1);
	}
	else if (pThis->unk0x42 == 4) {
		if (pThis->unk0x00.unk0x00 > 2)
			FUN_0041158c(pThis->unk0x00.unk0x00, (unsigned short) pThis->unk0x40);
		FUN_00433730(pThis->unk0x18, 1, 1, 1);
		a->unk0x60 &= ~2;
	}
	else if (pThis->unk0x42 == 5) {
		if (pThis->unk0x00.unk0x00 > 2)
			FUN_0041158c(pThis->unk0x00.unk0x00, (unsigned short) pThis->unk0x40);
		FUN_004336d0(pThis->unk0x18, &a->unk0x0c);
		FUN_00433730(pThis->unk0x18, 2, 1, 1);
		FUN_00433730(pThis->unk0x14, 1, 1, 1);
		FUN_00429ff0(g_unk0x05de1cdc, &a->unk0x0c.x);
		a->unk0x60 &= ~2;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00874be0
int FUN_00874be0(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk008744c2* pThis = (struct sUnk008744c2*) b;
	struct sUnk0044406e* info;
	intptr_t ret;
	struct Vector3 hitPos;
	struct Vector3 norm;

	if (!(a->unk0x60 & 2))
		return 1;
	if (pThis->unk0x49) {
		info = a->unk0x5c;
		ret = FUN_008767cb(info, &norm, &hitPos);
		if (ret) {
			pThis->unk0x30 = (struct sUnk00401b8e*) ret;
			COPY_VECTOR(a->unk0x0c, hitPos);
			pThis->unk0x42 = 6;
		}
		pThis->unk0x49 = 0;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00874c70
int FUN_00874c70(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk008744c2* pThis;
	struct Matrix4 worldMat;
	struct Matrix4 temp;
	struct Vector3 offset;
	struct Matrix4* pBone;
	struct Matrix4 mat;

	offset.x = 0.0f;
	offset.y = -1.0f;
	offset.z = 0.0f;
	pThis = (struct sUnk008744c2*) b;
	pBone = &temp;
	if (pThis->unk0x48) {
		a->unk0x60 |= 1;
		FUN_004221e4(&mat, 0.0f, PI / 2.0f, 0.0f, offset.x, offset.y, offset.z);
		pBone = FUN_00423858(g_unk0x009ccb00->unk0x08, 14);
		FUN_004225e5(&worldMat, pBone, &mat);
		FUN_004225e5(&a->unk0x0c, &g_unk0x009ccb00->unk0x0c, &worldMat);
	}
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x00874d54
int FUN_00874d54(struct sUnk0041abfe* a, void** b)
{
	struct sUnk008744c2* pThis = (struct sUnk008744c2*) a;
	char* ptr = (char*) *b;
	int total = 0;
	char text[6] = "\0\0\0\0\0";
	int len;

	if (!*b)
		return -1;
	len = WriteLayout(ptr, pThis, PIZZA_END, flyingPizza, PART_COUNT(flyingPizza));
	total += len;
	ptr += len;
	len = 4;
	if (!pThis->unk0x2c)
		memcpy(ptr, text, len);
	else
		memcpy(ptr, pThis->unk0x2c->unk0x00, len);
	total += len;
	ptr += len;
	if (!pThis->unk0x30)
		memcpy(ptr, text, len);
	else
		memcpy(ptr, pThis->unk0x30->unk0x00, len);
	total += len;
	ptr += len;
	return total;
}

// FUNCTION: ISLAND2 0x00874e60
int FUN_00874e60(struct sUnk0041abfe* a, void* b)
{
	struct sUnk008744c2* pThis = (struct sUnk008744c2*) a;
	char* ptr = (char*) b;
	int total = 0;
	char text[6] = "\0\0\0\0\0";
	int len;

	len = ReadLayout(pThis, ptr, PIZZA_END, flyingPizza, PART_COUNT(flyingPizza));
	total += len;
	ptr += len;
	len = 4;
	memcpy(text, ptr, len);
	pThis->unk0x2c = FUN_00413999(text);
	total += len;
	ptr += len;
	memcpy(text, ptr, len);
	pThis->unk0x30 = FUN_00413999(text);
	total += len;
	ptr += len;
	return 1;
}

// FUNCTION: ISLAND2 0x00874f3c
struct sUnk0041abfe* FUN_00874f3c(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk008744c2* pThis;
	int i;
	void* info;
	int flag;

	info = b;
	flag = 1;
	if (!c) {
		pThis = (struct sUnk008744c2*) FUN_0041c028(sizeof(struct sUnk008744c2), 1, FILE_NAME, 774);
		pThis->unk0x00.unk0x04 = &g_unk0x00974b10;
	}
	else
		pThis = (struct sUnk008744c2*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = FUN_004335f0("throwpizza.par", &a->unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	pThis->unk0x18 = FUN_004335f0("pizzasplat.par", &a->unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	pThis->unk0x2c = NULL;
	pThis->unk0x30 = NULL;
	pThis->unk0x42 = 0;
	pThis->unk0x49 = 0;
	a->unk0x60 &= ~2;
	for (i = 0; i < 3; i++) {
		if (pThis->unk0x00.unk0x0c & flag) {
			g_unk0x05de1dbc[i] = a;
			g_unk0x05de1dc8[i] = pThis;
			pThis->unk0x1c = i;
			break;
		}
		flag <<= 1;
	}
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00875089
int FUN_00875089(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk008744c2* pThis = (struct sUnk008744c2*) b;

	g_unk0x05de1dbc[pThis->unk0x1c] = NULL;
	g_unk0x05de1dc8[pThis->unk0x1c] = NULL;
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x008750ca
void FUN_008750ca(short a, short b)
{
	g_unk0x00974b50 = b;
	g_unk0x00974b52 = a;
	FUN_0041153b(g_unk0x05de1ddc->unk0x00.unk0x00, g_unk0x05de1ddc->unk0x00.unk0x0e);
	FUN_0041153b(g_unk0x05de1de0->unk0x00.unk0x00, g_unk0x05de1de0->unk0x00.unk0x0e);
}

// FUNCTION: ISLAND2 0x0087511f
int FUN_0087511f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0087511f* pThis = (struct sUnk0087511f*) b;
	struct Matrix4 rot;
	struct Vector3 pos;
	struct Matrix4 mat;

	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc) {
		pThis->unk0x20 = NULL;
		pThis->unk0x28 = 1e38f;
	}
	else if (FUN_0042332b(g_unk0x009ccb00->unk0x08) != 12)
		pThis->unk0x2c = 1;
	if (pThis->unk0x2c) {
		pThis->unk0x2c = 0;
		a->unk0x60 &= ~2;
		g_unk0x05de1db8 = NULL;
		FUN_0041158c(pThis->unk0x00.unk0x00, pThis->unk0x00.unk0x0e);
		if (pThis->unk0x14 != NOT_SET)
			FUN_00433730(pThis->unk0x14, 1, 0, 1);
		pThis->unk0x30 = -1;
	}
	else {
		pThis->unk0x30 = (int) FUN_0042333f(g_unk0x009ccb00->unk0x08);
		if (pThis->unk0x30 < g_unk0x00974b52)
			return 0;
		a->unk0x60 |= 2;
		FUN_00433730(pThis->unk0x18, 2, 1, 1);
		FUN_004336d0(pThis->unk0x18, &a->unk0x0c);
		if (pThis->unk0x30 > g_unk0x00974b50) {
			a->unk0x60 &= ~2;
			pThis->unk0x2c = 1;
			if (pThis->unk0x14 != NOT_SET) {
				FUN_00429ff0(g_unk0x05de1cdc, &a->unk0x0c.x);
				FUN_00421f40(&rot, 0.0f, PI / 2.0f, 0.0f);
				FUN_004225e5(&mat, &a->unk0x0c, &rot);
				pos.x = g_unk0x05de1dd4->unk0x0c.x + g_unk0x05de1dd8->unk0x0c.x;
				pos.y = g_unk0x05de1dd4->unk0x0c.y + g_unk0x05de1dd8->unk0x0c.y;
				pos.z = g_unk0x05de1dd4->unk0x0c.z + g_unk0x05de1dd8->unk0x0c.z;
				pos.x *= 0.5f;
				pos.y *= 0.5f;
				pos.z *= 0.5f;
				COPY_VECTOR(mat, pos);
				FUN_004336d0(pThis->unk0x14, &mat);
				FUN_00433730(pThis->unk0x14, 2, 1, 1);
			}
			FUN_00433730(pThis->unk0x18, 1, 0, 1);
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x008753d6
int FUN_008753d6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0087511f* pThis = (struct sUnk0087511f*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x008753e9
int FUN_008753e9(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0087511f* pThis;
	struct Matrix4 worldMat;
	struct Matrix4 temp;
	struct Vector3 offset;
	struct Matrix4* pBone;
	struct Matrix4 mat;

	pThis = (struct sUnk0087511f*) b;
	pBone = &temp;
	offset.x = 0.0f;
	offset.y = -1.0f;
	offset.z = 0.0f;
	if (a->unk0x60 & 2) {
		a->unk0x60 |= 1;
		FUN_004221e4(&mat, 0.0f, PI / 2.0f, 0.0f, offset.x, offset.y, offset.z);
		pBone = FUN_00423858(g_unk0x009ccb00->unk0x08, pThis->unk0x1c);
		FUN_004225e5(&worldMat, pBone, &mat);
		FUN_004225e5(&a->unk0x0c, &g_unk0x009ccb00->unk0x0c, &worldMat);
		FUN_0042b080(a, b, c, d);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x008754d5
int FUN_008754d5(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0087511f* pThis = (struct sUnk0087511f*) a;
	char* ptr = (char*) *b;
	int total = 0;
	char text[6] = "\0\0\0\0\0";
	int len;

	if (!*b)
		return -1;
	len = WriteLayout(ptr, pThis, HELD_END, heldPizza, PART_COUNT(heldPizza));
	total += len;
	ptr += len;
	len = 4;
	if (!pThis->unk0x24)
		memcpy(ptr, text, len);
	else
		memcpy(ptr, pThis->unk0x24->unk0x00, len);
	total += len;
	ptr += len;
	len = 4;
	if (!pThis->unk0x20)
		memcpy(ptr, text, len);
	else
		memcpy(ptr, pThis->unk0x20->unk0x00, len);
	total += len;
	ptr += len;
	return total;
}

// FUNCTION: ISLAND2 0x008755e8
int FUN_008755e8(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0087511f* pThis = (struct sUnk0087511f*) a;
	char* ptr = (char*) b;
	int total = 0;
	char text[6] = "\0\0\0\0\0";
	int len;

	len = ReadLayout(pThis, ptr, HELD_END, heldPizza, PART_COUNT(heldPizza));
	total += len;
	ptr += len;
	len = 4;
	memcpy(text, ptr, len);
	pThis->unk0x24 = FUN_00413999(text);
	total += len;
	ptr += len;
	len = 4;
	memcpy(text, ptr, len);
	pThis->unk0x20 = FUN_00413999(text);
	total += len;
	ptr += len;
	return 1;
}

// FUNCTION: ISLAND2 0x008756cb
struct sUnk0041abfe* FUN_008756cb(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0087511f* pThis;

	if (!c) {
		pThis = (struct sUnk0087511f*) FUN_0041c028(sizeof(struct sUnk0087511f), 1, FILE_NAME, 1251);
		pThis->unk0x00.unk0x04 = &g_unk0x00974b38;
	}
	else
		pThis = (struct sUnk0087511f*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	a->unk0x60 &= ~2;
	pThis->unk0x20 = NULL;
	pThis->unk0x24 = NULL;
	if (!g_unk0x05de1dd4) {
		g_unk0x05de1dd4 = a;
		g_unk0x05de1ddc = pThis;
		pThis->unk0x1c = 16;
		pThis->unk0x14 = FUN_00433880("pizzasplat.par", 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	}
	else {
		g_unk0x05de1dd8 = a;
		g_unk0x05de1de0 = pThis;
		pThis->unk0x1c = 14;
		pThis->unk0x14 = NOT_SET;
	}
	pThis->unk0x2c = 0;
	pThis->unk0x18 = FUN_00433880("throwpizza.par", 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x008757ef
int FUN_008757ef(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0087511f* pThis = (struct sUnk0087511f*) b;

	if (g_unk0x05de1dd4 == a) {
		g_unk0x05de1dd4 = NULL;
		g_unk0x05de1ddc = NULL;
	}
	else {
		g_unk0x05de1dd8 = NULL;
		g_unk0x05de1de0 = NULL;
	}
	FUN_0041c050(b);
	return 1;
}

// Whether a pizza will hit an actor: 1 for one that flies, 2 for one in the hands.
// FUNCTION: ISLAND2 0x00875843
int FUN_00875843(struct sUnk00401b8e* a, float* b)
{
	float diffAngle;
	float yaw;
	int mask;
	struct Vector3 from;
	int i;
	struct sUnk0044406e* info;
	struct Vector3 vec;
	struct Vector3 to;
	struct Vector3 flight;
	struct Vector3 ownPos = UNSET_VECTOR;
	float t;
	struct Vector3 hit;

	mask = FUN_00411495(99);
	info = a->unk0x5c;
	if (!mask)
		return 0;
	COPY_POSITION(from, a);
	for (i = 0; i < 3; i++) {
		if (!(g_unk0x05de1dbc[i]->unk0x60 & 2))
			continue;
		if (g_unk0x05de1dc8[i]->unk0x48)
			continue;
		COPY_POSITION(ownPos, g_unk0x05de1dbc[i]);
		vec.x = from.x - ownPos.x;
		vec.y = from.y - ownPos.y;
		vec.z = from.z - ownPos.z;
		if (FABS(vec.x) > 8.0f)
			continue;
		if (FABS(vec.z) > 8.0f)
			continue;
		if (FABS(vec.y) > 8.0f)
			continue;
		flight.x = g_unk0x05de1dc8[i]->unk0x20.x * 10.0f;
		flight.y = g_unk0x05de1dc8[i]->unk0x20.y * 10.0f;
		flight.z = g_unk0x05de1dc8[i]->unk0x20.z * 10.0f;
		flight.x *= 4.0f;
		flight.y *= 4.0f;
		flight.z *= 4.0f;
		to.x = flight.x + ownPos.x;
		to.y = flight.y + ownPos.y;
		to.z = flight.z + ownPos.z;
		t = FUN_00880cdf(&ownPos, &to, &from, 4.0f, 5.2f);
		if (t >= 0.0f) {
			hit.y = to.y - ownPos.y;
			hit.y = hit.y * t;
			*b = hit.y + ownPos.y;
			return 1;
		}
	}
	if (g_unk0x05de1dd4 && g_unk0x05de1dd4->unk0x60 & 2) {
		if (info->unk0x18 > g_unk0x00974b54)
			return 0;
		if (g_unk0x05de1ddc->unk0x30 > g_unk0x00974b50 - 5 && mask & g_unk0x05de1ddc->unk0x00.unk0x0c) {
			if (g_unk0x05de1db8 != a) {
				COPY_POSITION(ownPos, g_unk0x009ccb00);
				vec.x = ownPos.x - from.x;
				vec.y = ownPos.y - from.y;
				vec.z = ownPos.z - from.z;
				yaw = (float) atan2(vec.x, vec.z);
				WRAP_ANGLE(yaw);
				diffAngle = FABS(a->unk0x50 - yaw);
				if (diffAngle > PI)
					diffAngle = PI * 2.0f - diffAngle;
				if (diffAngle > DEGREES(45.0f))
					return 0;
			}
			if (info->unk0x0c & 64 && info->unk0x18 < g_unk0x05de1ddc->unk0x28) {
				g_unk0x05de1ddc->unk0x20 = a;
				g_unk0x05de1ddc->unk0x28 = info->unk0x18;
			}
			*b = ownPos.y + 4.0f;
			return 2;
		}
	}
	return 0;
}

// Whether a pizza has hit an actor: 1 for one that flies, 2 for one in the hands.
// FUNCTION: ISLAND2 0x00875c16
int FUN_00875c16(struct sUnk00401b8e* a)
{
	int i;

	if (FUN_00411495(88) >= 52)
		return 0;
	for (i = 0; i < 3; i++) {
		if (g_unk0x05de1dc8[i]->unk0x30 == a)
			return 1;
	}
	if (g_unk0x05de1dd4->unk0x60 & 2 && g_unk0x05de1ddc->unk0x20 == a)
		return 2;
	return 0;
}

// FUNCTION: ISLAND2 0x00875c8b
void FUN_00875c8b(struct sUnk0044406e* a, float b)
{
	struct sUnk00875e54* info;
	struct sUnk0044406e* ai;
	struct sUnk0041abfe* node;

	ai = a;
	node = ai->unk0x00;
	while (node) {
		if (node->unk0x04 == &g_unk0x00974b58) {
			info = (struct sUnk00875e54*) node;
			info->unk0x30 = b;
			if (info->unk0x30 == 1.0f)
				info->unk0x2c = 0;
			else
				info->unk0x2c = 1;
			break;
		}
		node = node->unk0x10;
	}
}

// Attaches it to a bone of an actor.
// FUNCTION: ISLAND2 0x00875cf8
void FUN_00875cf8(struct sUnk0044406e* a, struct sUnk00401b8e* b, int c)
{
	struct sUnk00875e54* pThis;
	struct sUnk0041abfe* next;
	struct sUnk0044406e* ai;

	ai = a;
	if (!ai)
		return;
	next = ai->unk0x00;
	while (next) {
		if (next->unk0x04 == &g_unk0x00974b58) {
			pThis = (struct sUnk00875e54*) next;
			pThis->unk0x24 = b;
			pThis->unk0x20 = c;
			pThis->unk0x34 = 0.0f;
			pThis->unk0x2e = 0;
			break;
		}
		next = next->unk0x10;
	}
}

// Lets an actor drop it.
// FUNCTION: ISLAND2 0x00875d62
void FUN_00875d62(struct sUnk0044406e* a, struct sUnk00401b8e* b, float c)
{
	struct sUnk00875e54* pThis;
	struct sUnk0041abfe* next;
	struct sUnk0044406e* ai;

	ai = a;
	if (!ai)
		return;
	next = ai->unk0x00;
	while (next) {
		if (next->unk0x04 == &g_unk0x00974b58) {
			pThis = (struct sUnk00875e54*) next;
			if (pThis->unk0x24 == b) {
				pThis->unk0x24 = NULL;
				pThis->unk0x20 = 0;
				pThis->unk0x34 = c;
				if (c > 0.0f)
					pThis->unk0x2e = 1;
				COPY_ROW(pThis->unk0x38, b->unk0x0c, 2);
				pThis->unk0x38.x *= 1.4f;
				pThis->unk0x38.y *= 1.4f;
				pThis->unk0x38.z *= 1.4f;
			}
			break;
		}
		next = next->unk0x10;
	}
}

// FUNCTION: ISLAND2 0x00875e54
int FUN_00875e54(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00875e54* pThis = (struct sUnk00875e54*) b;
	struct Vector3 ray;
	struct Vector3 from;
	struct Vector3 hitPos;
	struct Vector3 norm;

	if (!pThis->unk0x24) {
		if (pThis->unk0x34 > 0.0f) {
			if (pThis->unk0x2e) {
				pThis->unk0x2e = 0;
				a->unk0x0c.x += pThis->unk0x38.x;
				a->unk0x0c.y += pThis->unk0x38.y;
				a->unk0x0c.z += pThis->unk0x38.z;
				COPY_POSITION(from, a);
				ray.x = ray.z = 0.0f;
				ray.y = -40.0f;
				from.y += 8.0f;
				if (FUN_00428210(a, &from, &ray, &norm, &hitPos, 67, 1.0f, 0.01f)) {
					COPY_VECTOR(a->unk0x0c, hitPos);
				}
				FUN_004220a1(&a->unk0x0c, PI / 2.0f, 0.0f, 0.0f);
			}
			pThis->unk0x34 -= PER_FRAME(1.0f);
			if (pThis->unk0x34 <= 0.0f) {
				pThis->unk0x34 = 0.0f;
				a->unk0x60 &= ~2;
			}
		}
		return 0;
	}
	pThis->unk0x28 = d;
	if (pThis->unk0x28 == 1)
		return 1;
	return 2;
}

// FUNCTION: ISLAND2 0x00875fd7
int FUN_00875fd7(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00875e54* pThis = (struct sUnk00875e54*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x00875fea
int FUN_00875fea(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00875e54* pThis;
	struct Matrix4 owner;
	struct Matrix4 boneMat;
	struct Matrix4 spare;
	struct Matrix4* pBone;
	struct Matrix4 mat;

	pThis = (struct sUnk00875e54*) b;
	pBone = &spare;
	if (pThis->unk0x24) {
		a->unk0x60 |= 3;
		if (pThis->unk0x20 > 0) {
			FUN_004221e4(&mat, 0.0f, PI / 2.0f, 0.0f, pThis->unk0x14.x, pThis->unk0x14.y, pThis->unk0x14.z);
			pBone = FUN_00423858(pThis->unk0x24->unk0x08, pThis->unk0x20);
			FUN_004225e5(&boneMat, pBone, &mat);
			if (pThis->unk0x2c)
				FUN_00422342(&owner, pThis->unk0x24->unk0x4c, pThis->unk0x24->unk0x50, pThis->unk0x24->unk0x54, pThis->unk0x24->unk0x0c.x, pThis->unk0x24->unk0x0c.y, pThis->unk0x24->unk0x0c.z, pThis->unk0x30, pThis->unk0x30, pThis->unk0x30);
			else
				owner = pThis->unk0x24->unk0x0c;
			FUN_004225e5(&a->unk0x0c, &owner, &boneMat);
		}
		else {
			if (pThis->unk0x2c)
				FUN_00422342(&a->unk0x0c, pThis->unk0x24->unk0x4c, pThis->unk0x24->unk0x50, pThis->unk0x24->unk0x54, pThis->unk0x24->unk0x0c.x, pThis->unk0x24->unk0x0c.y, pThis->unk0x24->unk0x0c.z, pThis->unk0x30, pThis->unk0x30, pThis->unk0x30);
			else
				a->unk0x0c = pThis->unk0x24->unk0x0c;
			FUN_00422772(&a->unk0x0c.position, &pThis->unk0x24->unk0x0c, &pThis->unk0x14);
		}
	}
	FUN_0042b080(a, b, c, d);
	if (pThis->unk0x28 == 1)
		return 1;
	return 2;
}

// FUNCTION: ISLAND2 0x0087626a
int FUN_0087626a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00875e54* pThis = (struct sUnk00875e54*) a;
	char* ptr = (char*) *b;
	int total = 0;
	char text[6] = "\0\0\0\0\0";
	intptr_t i;
	int len;

	if (!*b)
		return -1;
	len = WriteLayout(ptr, pThis, ATTACHED_END, attached, PART_COUNT(attached));
	total += len;
	ptr += len;
	// The original writes the same number of bytes again, and so the number or name and what lies behind it.
	i = (intptr_t) pThis->unk0x24;
	if (i == 1 || i == 0) {
		memset(ptr, 0, len);
		memcpy(ptr, &i, sizeof(int));
	}
	else
		memcpy(ptr, pThis->unk0x24->unk0x00, len);
	total += len;
	ptr += len;
	return total;
}

// FUNCTION: ISLAND2 0x00876333
int FUN_00876333(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00875e54* pThis;
	int len;
	int value;
	int size;
	char* ptr;

	pThis = (struct sUnk00875e54*) a;
	size = 0;
	ptr = (char*) b;
	len = ReadLayout(pThis, ptr, ATTACHED_END, attached, PART_COUNT(attached));
	size += len;
	ptr += len;
	len = 4;
	memcpy(&value, ptr, len);
	if (value == 0 || value == 1)
		pThis->unk0x24 = (struct sUnk00401b8e*) (intptr_t) value;
	else
		pThis->unk0x24 = FUN_00413999((char*) &value);
	size += len;
	ptr += len;
	return 1;
}

// FUNCTION: ISLAND2 0x008763db
struct sUnk0041abfe* FUN_008763db(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk008763db* pData = (struct sUnk008763db*) b;
	struct sUnk00875e54* pThis;

	if (!c) {
		pThis = (struct sUnk00875e54*) FUN_0041c028(sizeof(struct sUnk00875e54), 1, FILE_NAME, 1936);
		pThis->unk0x00.unk0x04 = &g_unk0x00974b58;
	}
	else
		pThis = (struct sUnk00875e54*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x20 = pData->unk0x00;
	pThis->unk0x14 = pData->unk0x04;
	pThis->unk0x24 = pData->unk0x10;
	pThis->unk0x30 = 1.0f;
	pThis->unk0x2c = 0;
	pThis->unk0x2e = 0;
	g_unk0x05de1db8 = NULL;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00876496
int FUN_00876496(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00875e54* pThis = (struct sUnk00875e54*) b;

	g_unk0x05de1db8 = NULL;
	FUN_0041c050(b);
	return 1;
}
