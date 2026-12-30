#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/SGGen/c_hdrs/unk00880ad0.h"
#include "Common/SGGen/c_hdrs/unk00881810.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "debugbreak.h"
#include "unattributed/opt/c_hdrs/unk0042a870.h"
#include "unattributed/opt/c_hdrs/unk0042b6c0.h"
#include "unk00401a20.h"
#include "unk0041aa00.h"
#include "unk00421f40.h"
#include "unset.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\GSMS\\c_src\\Collision.c"

#define NOT_SET ((int) 0xbabababa)

#define SUBTRACT_VECTOR(to, a, b) \
	(to).x = (a).x - (b).x; \
	(to).y = (a).y - (b).y; \
	(to).z = (a).z - (b).z

#define ADD_VECTOR(to, a, b) \
	(to).x = (a).x + (b).x; \
	(to).y = (a).y + (b).y; \
	(to).z = (a).z + (b).z

#define SCALE_VECTOR(to, a, scale) \
	(to).x = (a).x * (scale); \
	(to).y = (a).y * (scale); \
	(to).z = (a).z * (scale)

#define DOT_PRODUCT(a, b) (((a).x * (b).x) + ((a).y * (b).y) + ((a).z * (b).z))

#define MINOR(a, b, i, j) ((a)[i] * (b)[j] - (a)[j] * (b)[i])

struct sUnk00426ac0 {
	struct Vector3 unk0x00;
	float unk0x0c;
};

// A polygon: its plane and the planes through its edges, three or four.
struct sUnk004277b0 {
	int unk0x00;
	int unk0x04;
	struct sUnk00426ac0 unk0x08;
	struct sUnk00426ac0 unk0x18[4];
};

// A cell of the grid over the polygons.
struct sUnk00426c20 {
	int unk0x00;
	int unk0x04;
};

// The nearest hit so far.
struct sUnk00427ca0 {
	float unk0x00;
	float unk0x04;
	struct Vector3 unk0x08;
	struct Vector3 unk0x14;
	float unk0x20;
	struct sUnk00401b8e* unk0x24;
	struct sUnk004277b0* unk0x28;
	int unk0x2c;
};

// GLOBAL: ISLAND2 0x008a0ba0
int g_unk0x008a0ba0 = 1;
// GLOBAL: ISLAND2 0x008a0ba4
float g_unk0x008a0ba4 = 4.0f;
// GLOBAL: ISLAND2 0x008a0bac
int g_unk0x008a0bac = 1;
// GLOBAL: ISLAND2 0x008a0bb0
int g_unk0x008a0bb0 = -1;
// GLOBAL: ISLAND2 0x009d0c58
struct sUnk004277b0* g_unk0x009d0c58;
// GLOBAL: ISLAND2 0x009d0c60
struct Vector3 g_unk0x009d0c60[4];
// GLOBAL: ISLAND2 0x009d0c90
struct Vector3 g_unk0x009d0c90;
// GLOBAL: ISLAND2 0x009d0c9c
int g_unk0x009d0c9c;
// GLOBAL: ISLAND2 0x009d0ca0
struct Vector3 g_unk0x009d0ca0;
// GLOBAL: ISLAND2 0x009d0cb0
struct Vector3 g_unk0x009d0cb0;
// GLOBAL: ISLAND2 0x009d0cf0
int g_unk0x009d0cf0;
int g_unk0x009d0cf4;
// GLOBAL: ISLAND2 0x009d0cf8
struct sUnk00401b8e* g_unk0x009d0cf8;
// GLOBAL: ISLAND2 0x009d0cfc
int g_unk0x009d0cfc;
// GLOBAL: ISLAND2 0x009d0d00
int* g_unk0x009d0d00;
// GLOBAL: ISLAND2 0x009d0d04
struct sUnk00401b8e* g_unk0x009d0d04;
// GLOBAL: ISLAND2 0x009d0d08
int g_unk0x009d0d08;

// FUNCTION: ISLAND2 0x00426310
intptr_t FUN_00426310(const char* name)
{
	FILE* fp;
	struct sUnk00426310* p;
	char id[4];
	int n;

	FUN_0042a870(1);
	fp = FUN_0041db33(name, "rb", FILE_NAME, 78);
	if (!fp)
		return NOT_SET;
	FUN_0041d640(id, 1, 4, fp);
	if (_strnicmp(id, "CBBX", 4)) {
		FUN_0041dbd9(fp, FILE_NAME, 89);
		return NOT_SET;
	}
	p = (struct sUnk00426310*) FUN_0041c028(sizeof(struct sUnk00426310), 1, FILE_NAME, 94);
	p->unk0x00 = 0;
	p->unk0x4c = 0;
	FUN_0041d640(&p->unk0x0c, 12, 1, fp);
	FUN_0041d640(&p->unk0x18, 12, 1, fp);
	FUN_0041d640(&p->unk0x24, 4, 1, fp);
	FUN_0041d640(id, 1, 4, fp);
	p->unk0x58 = p->unk0x18;
	if (!_strnicmp(id, "NCOL", 4)) {
		p->unk0x00 = 0;
		FUN_0041dbd9(fp, FILE_NAME, 110);
		return (intptr_t) p;
	}
	if (_strnicmp(id, "COLP", 4)) {
		FUN_0041dbd9(fp, FILE_NAME, 115);
		return NOT_SET;
	}
	FUN_0041d640(&p->unk0x00, 4, 1, fp);
	p->unk0x04 = (struct sUnk004277b0*) FUN_0041c028(p->unk0x00 * sizeof(struct sUnk004277b0), 1, FILE_NAME, 120);
	FUN_0041d640(p->unk0x04, sizeof(struct sUnk004277b0), p->unk0x00, fp);
	if (g_unk0x009d0c9c < p->unk0x00) {
		g_unk0x009d0c9c = p->unk0x00;
		if (g_unk0x009d0d00)
			FUN_0041c050(g_unk0x009d0d00);
		g_unk0x009d0d00 = (int*) FUN_0041c028(g_unk0x009d0c9c * sizeof(int), 1, FILE_NAME, 129);
		memset(g_unk0x009d0d00, 0, g_unk0x009d0c9c * sizeof(int));
	}
	g_unk0x008a0ba0 = 1;
	FUN_0041d640(id, 1, 4, fp);
	if (_strnicmp(id, "GRDP", 4)) {
		FUN_0041dbd9(fp, FILE_NAME, 141);
		return NOT_SET;
	}
	FUN_0041d640(&p->unk0x28, 4, 1, fp);
	p->unk0x2c = (int*) FUN_0041c028(p->unk0x28 * sizeof(int), 1, FILE_NAME, 146);
	FUN_0041d640(p->unk0x2c, 4, p->unk0x28, fp);
	FUN_0041d640(id, 1, 4, fp);
	if (!_strnicmp(id, "GRDA", 4)) {
		FUN_0041d640(&p->unk0x3c, 12, 1, fp);
		n = p->unk0x3c * p->unk0x40 * p->unk0x44;
		p->unk0x48 = (struct sUnk00426c20*) FUN_0041c028(n * sizeof(struct sUnk00426c20), 1, FILE_NAME, 156);
		FUN_0041d640(p->unk0x48, sizeof(struct sUnk00426c20), n, fp);
		FUN_0041dbd9(fp, FILE_NAME, 159);
		p->unk0x30.x = (p->unk0x18.x + 1.0f) * 2.0f / ((float) p->unk0x3c);
		p->unk0x30.y = (p->unk0x18.y + 1.0f) * 2.0f / ((float) p->unk0x40);
		p->unk0x30.z = (p->unk0x18.z + 1.0f) * 2.0f / ((float) p->unk0x44);
		return (intptr_t) p;
	}
	if (!_strnicmp(id, "GRDC", 4)) {
		FUN_0041d640(&p->unk0x3c, 12, 1, fp);
		n = p->unk0x3c * p->unk0x40 * p->unk0x44;
		FUN_0041d640(&p->unk0x30, 12, 1, fp);
		p->unk0x48 = (struct sUnk00426c20*) FUN_0041c028(n * sizeof(struct sUnk00426c20), 1, FILE_NAME, 175);
		FUN_0041d640(p->unk0x48, sizeof(struct sUnk00426c20), n, fp);
		FUN_0041dbd9(fp, FILE_NAME, 178);
	}
	else if (_strnicmp(id, "GRDB", 4)) {
		FUN_0041dbd9(fp, FILE_NAME, 199);
		return NOT_SET;
	}
	return (intptr_t) p;
}

// FUNCTION: ISLAND2 0x004266a0
intptr_t FUN_004266a0(const char* name)
{
	FILE* fp;
	struct sUnk00426310* p;
	char id[4];

	FUN_0042a870(1);
	fp = FUN_0041db33(name, "rb", FILE_NAME, 217);
	if (!fp)
		return NOT_SET;
	FUN_0041d640(id, 1, 4, fp);
	if (_strnicmp(id, "CBBX", 4)) {
		FUN_0041dbd9(fp, FILE_NAME, 228);
		return NOT_SET;
	}
	p = (struct sUnk00426310*) FUN_0041c028(sizeof(struct sUnk00426310), 1, FILE_NAME, 233);
	p->unk0x00 = 0;
	FUN_0041d640(&p->unk0x0c, 12, 1, fp);
	FUN_0041d640(&p->unk0x18, 12, 1, fp);
	FUN_0041d640(&p->unk0x24, 4, 1, fp);
	p->unk0x00 = 0;
	p->unk0x50 = 2.0f;
	p->unk0x54 = 4.0f;
	p->unk0x58 = p->unk0x18;
	FUN_0041dbd9(fp, FILE_NAME, 247);
	return (intptr_t) p;
}

// FUNCTION: ISLAND2 0x004267a0
void FUN_004267a0()
{
}

// FUNCTION: ISLAND2 0x004267b0
int FUN_004267b0(struct Vector3* a, struct Vector3* b, struct Vector3* c, struct Vector3* d)
{
	struct Vector3 p, q;

	SUBTRACT_VECTOR(p, *a, *c);
	SUBTRACT_VECTOR(q, *b, *c);
	if ((float) fabs(p.x) <= d->x && (float) fabs(p.y) <= d->y && (float) fabs(p.z) <= d->z)
		return 1;
	if ((float) fabs(q.x) <= d->x && (float) fabs(q.y) <= d->y && (float) fabs(q.z) <= d->z)
		return 1;
	if (q.x > d->x && p.x > d->x)
		return 0;
	if (q.y > d->y && p.y > d->y)
		return 0;
	if (q.z > d->z && p.z > d->z)
		return 0;
	if (q.x < -d->x && p.x < -d->x)
		return 0;
	if (q.y < -d->y && p.y < -d->y)
		return 0;
	if (q.z < -d->z && p.z < -d->z)
		return 0;
	return 1;
}

// FUNCTION: ISLAND2 0x00426950
int FUN_00426950(struct Vector3* a, struct Vector3* b, struct Vector3* c, struct Vector3* d)
{
	struct Vector3 p, q, hit, normal;
	float t;

	SUBTRACT_VECTOR(p, *a, *c);
	SUBTRACT_VECTOR(q, *b, *c);
	if ((float) fabs(p.x) > d->x || (float) fabs(p.y) > d->y || (float) fabs(p.z) > d->z) {
		t = FUN_0088101c(&p, &q, d, &hit, &normal);
		if (t < 0.0f || t > 1.0f)
			return 0;
		p = hit;
	}
	if ((float) fabs(q.x) > d->x || (float) fabs(q.y) > d->y || (float) fabs(q.z) > d->z) {
		t = FUN_0088101c(&q, &p, d, &hit, &normal);
		if (t < 0.0f || t > 1.0f)
			return 0;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00426aa0
int FUN_00426aa0(float a)
{
	return fabs(a) < 0.0001;
}

// FUNCTION: ISLAND2 0x00426ac0
int FUN_00426ac0(float* a, float* b, float* c, float* d, int i, int j, int k)
{
	if (FUN_00426aa0(b[i]))
		return 1;
	if ((FUN_00426aa0(c[i]) || FUN_00426aa0(d[j])) && (FUN_00426aa0(c[j]) || FUN_00426aa0(d[i])))
		return 1;
	a[k] = (MINOR(d, c, i, 3) * MINOR(b, c, j, i) - MINOR(b, c, 3, i) * (-MINOR(d, c, j, i))) / (MINOR(d, c, i, k) * MINOR(b, c, j, i) - (-MINOR(b, c, i, k)) * (-MINOR(d, c, j, i)));
	a[j] = (MINOR(d, c, i, 3) - MINOR(d, c, i, k) * a[k]) / (-MINOR(d, c, j, i));
	a[i] = (b[3] - a[j] * b[j] - a[k] * b[k]) / b[i];
	return 0;
}

// How far a point is from a plane.
#define PLANE_DISTANCE(plane, point) \
	((((plane).unk0x00.x * (point).x) + (((plane).unk0x00.y * (point).y) + ((plane).unk0x00.z * (point).z))) - (plane).unk0x0c)

// Unproven: the parentheses of PLANE_DISTANCE, which are not those of DOT_PRODUCT.
// FUNCTION: ISLAND2 0x00426c20
void FUN_00426c20(struct sUnk004277b0* a, struct sUnk00401b8e* b, int c, int d, int e)
{
	struct Vector3 hit, v;
	float distance[4][3];
	int n = a->unk0x00 & 4 ? 4 : 3;
	int i, j;

	j = n - 1;
	for (i = 0; i < n; i++) {
		if (FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], (float*) &a->unk0x08, 0, 1, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], (float*) &a->unk0x08, 0, 2, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], (float*) &a->unk0x08, 1, 0, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], (float*) &a->unk0x08, 1, 2, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], (float*) &a->unk0x08, 2, 0, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], (float*) &a->unk0x08, 2, 1, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x08, (float*) &a->unk0x18[j], 0, 1, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x08, (float*) &a->unk0x18[j], 0, 2, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x08, (float*) &a->unk0x18[j], 1, 0, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x08, (float*) &a->unk0x18[j], 1, 2, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x08, (float*) &a->unk0x18[j], 2, 0, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[i], (float*) &a->unk0x08, (float*) &a->unk0x18[j], 2, 1, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], (float*) &a->unk0x08, 0, 1, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], (float*) &a->unk0x08, 0, 2, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], (float*) &a->unk0x08, 1, 0, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], (float*) &a->unk0x08, 1, 2, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], (float*) &a->unk0x08, 2, 0, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], (float*) &a->unk0x08, 2, 1, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x08, (float*) &a->unk0x18[i], 0, 1, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x08, (float*) &a->unk0x18[i], 0, 2, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x08, (float*) &a->unk0x18[i], 1, 0, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x08, (float*) &a->unk0x18[i], 1, 2, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x08, (float*) &a->unk0x18[i], 2, 0, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x18[j], (float*) &a->unk0x08, (float*) &a->unk0x18[i], 2, 1, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], 0, 1, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], 0, 2, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], 1, 0, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], 1, 2, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], 2, 0, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[j], (float*) &a->unk0x18[i], 2, 1, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], 0, 1, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], 0, 2, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], 1, 0, 2) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], 1, 2, 0) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], 2, 0, 1) &&
			FUN_00426ac0((float*) &hit, (float*) &a->unk0x08, (float*) &a->unk0x18[i], (float*) &a->unk0x18[j], 2, 1, 0))
			return;
		distance[i][0] = PLANE_DISTANCE(a->unk0x18[i], g_unk0x009d0c60[i]);
		distance[i][1] = PLANE_DISTANCE(a->unk0x18[j], g_unk0x009d0c60[i]);
		distance[i][2] = PLANE_DISTANCE(a->unk0x08, g_unk0x009d0c60[i]);
		v = hit;
		FUN_00422772(&g_unk0x009d0c60[i], &b->unk0x0c, &v);
		j = i;
	}
	j = n - 1;
	for (i = 0; i < n; i++) {
		FUN_0042b930(&g_unk0x009d0c60[j], &g_unk0x009d0c60[i], e, e);
		j = i;
	}
	for (i = 0; i < n; i++) {
		v = g_unk0x009d0c60[i];
		v.y += 5.0f;
		FUN_0042b8d0(&v, &b->unk0x0c, 0, "%5.1f %5.1f %5.1f", g_unk0x009d0c60[i].x, g_unk0x009d0c60[i].y, g_unk0x009d0c60[i].z);
	}
	g_unk0x008a0ba4 += 1.0f;
}

// FUNCTION: ISLAND2 0x00427230
void FUN_00427230(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c)
{
	struct Vector3 center, size, low, high, from, to;

	FUN_00422772(&center, &a->unk0x0c, c);
	FUN_004227e6(&size, &a->unk0x0c, b);
	SUBTRACT_VECTOR(low, center, *b);
	ADD_VECTOR(high, center, *b);

	from = low;
	to = low;
	to.x = high.x;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);
	from.x = to.x;
	to.y = high.y;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);
	from.y = to.y;
	to.x = low.x;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);
	from.x = low.x;
	to.y = low.y;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);

	from = low;
	to = low;
	from.z = high.z;
	to.z = high.z;
	to.x = high.x;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);
	from.x = to.x;
	to.y = high.y;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);
	from.y = to.y;
	to.x = low.x;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);
	from.x = low.x;
	to.y = low.y;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);

	from = low;
	to = low;
	from.z = high.z;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);
	to.y = high.y;
	from.y = high.y;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);
	to.x = high.x;
	from.x = high.x;
	FUN_0042b930(&from, &to, 0xff00ff00, 0xff00ff00);
	to.y = low.y;
	from.y = low.y;
	FUN_0042b930(&low, &to, 0xff00ff00, 0xff00ff00);
}

// FUNCTION: ISLAND2 0x00427500
void FUN_00427500(struct Vector3* a, struct Vector3* b, struct Vector3* c, struct Vector3* d)
{
	if (a->x < b->x) {
		c->x = a->x;
		d->x = b->x;
	}
	else {
		d->x = a->x;
		c->x = b->x;
	}
	if (a->y < b->y) {
		c->y = a->y;
		d->y = b->y;
	}
	else {
		d->y = a->y;
		c->y = b->y;
	}
	if (a->z < b->z) {
		c->z = a->z;
		d->z = b->z;
	}
	else {
		d->z = a->z;
		c->z = b->z;
	}
}

// FUNCTION: ISLAND2 0x00427590
void FUN_00427590(struct Vector3* a, struct Vector3* b, struct Vector3* c, int* d, int* e, struct sUnk00426310* f)
{
	d[0] = (int) ((a->x - c->x) / f->unk0x30.x - 0.1f);
	d[1] = (int) ((a->y - c->y) / f->unk0x30.y - 0.1f);
	d[2] = (int) ((a->z - c->z) / f->unk0x30.z - 0.1f);
	e[0] = (int) ((b->x - c->x) / f->unk0x30.x + 0.5f);
	e[1] = (int) ((b->y - c->y) / f->unk0x30.y + 0.5f);
	e[2] = (int) ((b->z - c->z) / f->unk0x30.z + 0.5f);
	if (d[0] < 0)
		d[0] = 0;
	if (d[1] < 0)
		d[1] = 0;
	if (d[2] < 0)
		d[2] = 0;
	if (d[0] > f->unk0x3c - 1)
		d[0] = f->unk0x3c - 1;
	if (d[1] > f->unk0x40 - 1)
		d[1] = f->unk0x40 - 1;
	if (d[2] > f->unk0x44 - 1)
		d[2] = f->unk0x44 - 1;
	if (e[0] < 0)
		e[0] = 0;
	if (e[1] < 0)
		e[1] = 0;
	if (e[2] < 0)
		e[2] = 0;
	if (e[0] > f->unk0x3c - 1)
		e[0] = f->unk0x3c - 1;
	if (e[1] > f->unk0x40 - 1)
		e[1] = f->unk0x40 - 1;
	if (e[2] > f->unk0x44 - 1)
		e[2] = f->unk0x44 - 1;
}

// FUNCTION: ISLAND2 0x004276d0
void FUN_004276d0(struct sUnk00426310* a, struct sUnk00401b8e* b, int c)
{
	struct Vector3 low, high, origin;
	int from[3], to[3];
	int i, j, k;

	FUN_00426c20(&a->unk0x04[4026], b, c, 4026, 0xffff0000);
	FUN_00427500(&g_unk0x009d0c60[0], &g_unk0x009d0c60[1], &low, &high);
	SUBTRACT_VECTOR(origin, a->unk0x0c, a->unk0x18);
	origin.x -= 1.0f;
	origin.y -= 1.0f;
	origin.z -= 1.0f;
	FUN_00427590(&low, &high, &origin, from, to, a);
	for (i = from[0]; i <= to[0]; i++) {
		for (j = from[1]; j <= to[1]; j++) {
			for (k = from[2]; k <= to[2]; k++) {
			}
		}
	}
}

// FUNCTION: ISLAND2 0x004277b0
int FUN_004277b0(struct Vector3* a, struct Vector3* b, struct sUnk004277b0* c, struct sUnk00427ca0* d)
{
	struct Vector3 hit;
	float from, to, t, length;
	int n;
	int i;

	// The order of these sums is that of the original's machine code: its compiler changed it, and the last digit depends on it.
	from = a->z * c->unk0x08.unk0x00.z + a->y * c->unk0x08.unk0x00.y + a->x * c->unk0x08.unk0x00.x - c->unk0x08.unk0x0c;
	to = DOT_PRODUCT(*b, c->unk0x08.unk0x00) - c->unk0x08.unk0x0c;
	if (from < 0.0f) {
		t = -from - d->unk0x04;
		if (to < 0.0f) {
			if (-from < -to)
				return 0;
			if (t > 0.0f && -to > d->unk0x04)
				return 0;
		}
		length = to - from;
	}
	else {
		t = from - d->unk0x04;
		if (!(to < 0.0f)) {
			if (from < to)
				return 0;
			if (t > 0.0f && to > d->unk0x04)
				return 0;
		}
		length = from - to;
	}
	if (t > d->unk0x04) {
		t = t / length;
		if (t < 0.0f || t > 1.0f)
			DEBUG_BREAK();
		if (t > d->unk0x20)
			return 0;
		hit.x = (b->x - a->x) * t + a->x;
		hit.y = (b->y - a->y) * t + a->y;
		hit.z = (b->z - a->z) * t + a->z;
	}
	else {
		t = 0.0f;
		if (from >= 0.0f)
			length = d->unk0x04 - from;
		else
			length = -(from + d->unk0x04);
		hit.x = length * c->unk0x08.unk0x00.x + a->x;
		hit.y = length * c->unk0x08.unk0x00.y + a->y;
		hit.z = length * c->unk0x08.unk0x00.z + a->z;
	}
	n = c->unk0x00 & 4 ? 4 : 3;
	for (i = 0; i < n; i++) {
		if (hit.z * c->unk0x18[i].unk0x00.z + hit.x * c->unk0x18[i].unk0x00.x + hit.y * c->unk0x18[i].unk0x00.y - c->unk0x18[i].unk0x0c > d->unk0x00)
			return 0;
	}
	d->unk0x20 = t;
	d->unk0x08 = hit;
	d->unk0x14 = c->unk0x08.unk0x00;
	d->unk0x28 = c;
	return 1;
}

// FUNCTION: ISLAND2 0x00427a10
int FUN_00427a10(struct Vector3* a, float b, struct Vector3* c, float d)
{
	struct Vector3 v;
	float r;

	SUBTRACT_VECTOR(v, *a, *c);
	r = b + d;
	if (v.x * v.x + v.y * v.y + v.z * v.z > r * r)
		return 0;
	return 1;
}

// FUNCTION: ISLAND2 0x00427a60
void FUN_00427a60(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, int d)
{
	struct Vector3 local[8], world[8];
	int i;

	SUBTRACT_VECTOR(local[0], *b, *c);
	local[1] = local[0];
	local[1].x = b->x + c->x;
	local[2] = local[1];
	local[2].y = b->y + c->y;
	local[3] = local[0];
	local[3].y = b->y + c->y;
	local[4] = local[0];
	local[4].z = b->z + c->z;
	local[5] = local[1];
	local[5].z = b->z + c->z;
	local[6] = local[2];
	local[6].z = b->z + c->z;
	local[7] = local[3];
	local[7].z = b->z + c->z;
	if (a) {
		for (i = 0; i < 8; i++)
			FUN_00422772(&world[i], &a->unk0x0c, &local[i]);
	}
	else {
		memcpy(world, local, sizeof(world));
	}
	FUN_0042b930(&world[0], &world[1], d, d);
	FUN_0042b930(&world[1], &world[2], d, d);
	FUN_0042b930(&world[2], &world[3], d, d);
	FUN_0042b930(&world[3], &world[0], d, d);
	FUN_0042b930(&world[4], &world[5], d, d);
	FUN_0042b930(&world[5], &world[6], d, d);
	FUN_0042b930(&world[6], &world[7], d, d);
	FUN_0042b930(&world[7], &world[4], d, d);
	FUN_0042b930(&world[0], &world[4], d, d);
	FUN_0042b930(&world[1], &world[5], d, d);
	FUN_0042b930(&world[2], &world[6], d, d);
	FUN_0042b930(&world[3], &world[7], d, d);
}

// Unproven: the parentheses around x and z, and not around y.
// FUNCTION: ISLAND2 0x00427ca0
int FUN_00427ca0(struct sUnk00401b8e* a, struct sUnk00427ca0* b, struct Vector3* c, float d, struct Vector3* e, struct Vector3* f)
{
	struct sUnk00426310* col = (struct sUnk00426310*) a->unk0x58;
	struct Vector3 pos;
	float t;

	pos.x = (a->unk0x0c.x);
	pos.z = (a->unk0x0c.z);
	pos.y = a->unk0x0c.y;
	if (FUN_00880b89(f, e, &pos, col->unk0x50) < 0.0f)
		return 0;
	t = FUN_00880b89(f, e, &pos, col->unk0x50);
	if (1.0f - t < b->unk0x20) {
		b->unk0x20 = 1.0f - t;
		b->unk0x24 = a;
		b->unk0x2c = 1;
		b->unk0x28 = 0;
		SUBTRACT_VECTOR(b->unk0x08, *e, *f);
		SCALE_VECTOR(b->unk0x08, b->unk0x08, t);
		ADD_VECTOR(b->unk0x08, b->unk0x08, *f);
		return 1;
	}
	return 0;
}

// Unproven: the parentheses around x and z, and not around y.
// FUNCTION: ISLAND2 0x00427da0
int FUN_00427da0(struct sUnk00401b8e* a, struct sUnk00427ca0* b, struct Vector3* c, float d, struct Vector3* e, struct Vector3* f)
{
	struct sUnk00426310* col = (struct sUnk00426310*) a->unk0x58;
	struct Vector3 pos;
	float t;

	pos.x = (a->unk0x0c.x);
	pos.z = (a->unk0x0c.z);
	pos.y = a->unk0x0c.y - b->unk0x04 - 1.0f;
	t = FUN_00880cdf(f, e, &pos, col->unk0x50 + b->unk0x04, b->unk0x04 * 2.0f + col->unk0x54 + 1.0f);
	if (t < 0.0f || t > 1.0f)
		return 0;
	if (1.0f - t < b->unk0x20) {
		b->unk0x20 = 1.0f - t;
		b->unk0x24 = a;
		b->unk0x2c = 2;
		b->unk0x28 = 0;
		SUBTRACT_VECTOR(b->unk0x08, *e, *f);
		SCALE_VECTOR(b->unk0x08, b->unk0x08, t);
		ADD_VECTOR(b->unk0x08, b->unk0x08, *f);
		return 1;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00427ed0
int FUN_00427ed0(struct sUnk00401b8e* a, struct sUnk00427ca0* b, struct Vector3* c, float d, struct Vector3* e, struct Vector3* f)
{
	struct sUnk00426310* col = (struct sUnk00426310*) a->unk0x58;
	struct Vector3 size, from, to, hit, normal;
	float t;

	size.x = col->unk0x58.x + b->unk0x04;
	size.y = col->unk0x58.y + b->unk0x04 + 0.5f;
	size.z = col->unk0x58.z + b->unk0x04;
	SUBTRACT_VECTOR(from, *e, col->unk0x0c);
	SUBTRACT_VECTOR(to, *f, col->unk0x0c);
	from.y -= 0.5f;
	to.y -= 0.5f;
	t = FUN_0088101c(&from, &to, &size, &hit, &normal);
	if (t < 0.0f || t > 1.0f)
		return 0;
	if (t < b->unk0x20) {
		FUN_00427a60(a, &col->unk0x0c, &col->unk0x58, -1);
		b->unk0x20 = t;
		b->unk0x24 = a;
		b->unk0x2c = 3;
		b->unk0x28 = 0;
		SUBTRACT_VECTOR(b->unk0x08, *f, *e);
		SCALE_VECTOR(b->unk0x08, b->unk0x08, t);
		ADD_VECTOR(b->unk0x08, b->unk0x08, *e);
		b->unk0x14 = normal;
		return 1;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00428080
int FUN_00428080(struct sUnk00401b8e* a, struct sUnk00427ca0* b, struct Vector3* c, float d, struct Vector3* e, struct Vector3* f)
{
	struct sUnk00426310* col = (struct sUnk00426310*) a->unk0x58;
	struct Vector3 size, from, to, hit, normal;
	float t;
	int found = 0;

	size.x = col->unk0x58.x + b->unk0x04;
	size.y = col->unk0x58.y + b->unk0x04 + 0.5f;
	size.z = col->unk0x58.z + b->unk0x04;
	SUBTRACT_VECTOR(from, *e, col->unk0x0c);
	SUBTRACT_VECTOR(to, *f, col->unk0x0c);
	from.y -= 0.5f;
	to.y -= 0.5f;
	t = FUN_0088101c(&from, &to, &size, &hit, &normal);
	if (t >= 0.0f && t <= 1.0f && t < b->unk0x20) {
		found = 1;
		b->unk0x20 = t;
		b->unk0x24 = a;
		b->unk0x2c = 3;
		b->unk0x28 = 0;
		SUBTRACT_VECTOR(b->unk0x08, *f, *e);
		SCALE_VECTOR(b->unk0x08, b->unk0x08, t);
		ADD_VECTOR(b->unk0x08, b->unk0x08, *e);
		b->unk0x14 = normal;
	}
	return found;
}

// FUNCTION: ISLAND2 0x00428210
struct sUnk00401b8e* FUN_00428210(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, struct Vector3* e, int f, float g, float h)
{
	struct sUnk00401b8e* actor;
	struct sUnk00426310* col;
	struct sUnk00427ca0 hit = {};
	struct Vector3 middle, to, start, end, position, box, corner, half, center, first, last;
	int low[3], high[3];
	int x, y, z;
	float radius, length;
	unsigned int i;
	int index, n, k;

	g_unk0x009d0cf4 = 0;
	if (g > h)
		radius = g;
	else
		radius = h;
	UNSET_STRUCT(hit);
	hit.unk0x20 = 1e30f;
	hit.unk0x2c = 0;
	hit.unk0x04 = h;
	length = (float) sqrt(c->x * c->x + c->y * c->y + c->z * c->z) + radius;
	SCALE_VECTOR(middle, *c, 0.5f);
	ADD_VECTOR(middle, middle, *b);
	ADD_VECTOR(to, *b, *c);
	g_unk0x008a0ba4 = 4.0f;
	hit.unk0x24 = 0;
	hit.unk0x00 = g;
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x009d0cfc && &g_unk0x00975e44[i] == g_unk0x009d0cf8)
			continue;
		actor = &g_unk0x00975e44[i];
		if (!(actor->unk0x60 & 32) || f & 128) {
			if (!(actor->unk0x60 & 2))
				continue;
		}
		if (actor->unk0x60 & 16)
			continue;
		if (actor == a)
			continue;
		if (actor->unk0x58 == NOT_SET || !actor->unk0x58)
			continue;
		col = (struct sUnk00426310*) actor->unk0x58;
		if (col->unk0x24 <= 0.0f)
			continue;
		FUN_00422772(&position, &actor->unk0x0c, &col->unk0x0c);
		if (!FUN_00427a10(&position, col->unk0x24, &middle, length))
			continue;
		FUN_00422c22(&start, b, &actor->unk0x0c);
		FUN_00422c22(&end, &to, &actor->unk0x0c);
		box.x = col->unk0x18.x + radius;
		box.y = col->unk0x18.y + radius;
		box.z = col->unk0x18.z + radius;
		if (actor->unk0x60 & 64 && !(f & 64)) {
			FUN_00428080(actor, &hit, &middle, length, &start, &end);
			continue;
		}
		switch (col->unk0x4c) {
		case 1:
			FUN_00427ca0(actor, &hit, &middle, length, b, &to);
			break;
		case 2:
			FUN_00427da0(actor, &hit, &middle, length, b, &to);
			break;
		case 3:
			FUN_00427ed0(actor, &hit, &middle, length, &start, &end);
			break;
		case 0:
			if (!col->unk0x00)
				break;
			if (!FUN_004267b0(&start, &end, &col->unk0x0c, &box))
				break;
			if (!FUN_00426950(&start, &end, &col->unk0x0c, &box))
				break;
			if (col->unk0x3c == 1 && col->unk0x40 == 1 && col->unk0x44 == 1) {
				for (n = 0; n < col->unk0x00; n++) {
					if (f & col->unk0x04[n].unk0x00) {
						if (FUN_004277b0(&start, &end, &col->unk0x04[n], &hit)) {
							hit.unk0x24 = actor;
							hit.unk0x2c = 0;
							hit.unk0x28 = &col->unk0x04[n];
						}
					}
				}
				break;
			}
			if (++g_unk0x008a0ba0 == 0) {
				g_unk0x008a0ba0 = 1;
				memset(g_unk0x009d0d00, 0, g_unk0x009d0c9c * sizeof(int));
			}
			SUBTRACT_VECTOR(corner, col->unk0x0c, col->unk0x18);
			corner.x -= 1.0f;
			corner.y -= 1.0f;
			corner.z -= 1.0f;
			half.x = col->unk0x30.x * 0.5f;
			half.y = col->unk0x30.y * 0.5f;
			half.z = col->unk0x30.z * 0.5f;
			box.x = half.x + radius;
			box.y = half.y + radius;
			box.z = half.z + radius;
			FUN_00427500(&start, &end, &first, &last);
			FUN_00427590(&first, &last, &corner, low, high, col);
			for (x = low[0]; x <= high[0]; x++) {
				for (y = low[1]; y <= high[1]; y++) {
					for (z = low[2]; z <= high[2]; z++) {
						index = (x * col->unk0x40 + y) * col->unk0x44 + z;
						center.x = (float) x * col->unk0x30.x + half.x + corner.x;
						center.y = (float) y * col->unk0x30.y + half.y + corner.y;
						center.z = (float) z * col->unk0x30.z + half.z + corner.z;
						if (FUN_004267b0(&start, &end, &center, &box)) {
							for (n = 0; n < col->unk0x48[index].unk0x04; n++) {
								k = col->unk0x2c[col->unk0x48[index].unk0x00 + n];
								if (g_unk0x009d0d00[k] != g_unk0x008a0ba0) {
									g_unk0x009d0d00[k] = g_unk0x008a0ba0;
									if (f & col->unk0x04[k].unk0x00) {
										if (FUN_004277b0(&start, &end, &col->unk0x04[k], &hit)) {
											hit.unk0x24 = actor;
											hit.unk0x2c = 0;
											hit.unk0x28 = &col->unk0x04[k];
										}
									}
								}
							}
						}
					}
				}
			}
			break;
		}
	}
	if (hit.unk0x24) {
		g_unk0x009d0c58 = hit.unk0x28;
		switch (hit.unk0x2c) {
		case 1:
			*e = hit.unk0x08;
			SUBTRACT_VECTOR(*d, hit.unk0x08, hit.unk0x24->unk0x0c);
			FUN_00881810(d);
			break;
		case 2:
			*e = hit.unk0x08;
			SUBTRACT_VECTOR(*d, hit.unk0x08, hit.unk0x24->unk0x0c);
			d->y = 0.0f;
			FUN_00881810(d);
			break;
		default:
			FUN_00422772(e, &hit.unk0x24->unk0x0c, &hit.unk0x08);
			FUN_004227e6(d, &hit.unk0x24->unk0x0c, &hit.unk0x14);
			break;
		}
	}
	return hit.unk0x24;
}

// FUNCTION: ISLAND2 0x00428a30
struct sUnk00401b8e* FUN_00428a30(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, struct Vector3* e, int f)
{
	return FUN_00428210(a, b, c, d, e, f, 0.01f, 0.0f);
}

// FUNCTION: ISLAND2 0x00428a60
struct sUnk00401b8e* FUN_00428a60(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, struct Vector3* e, int f)
{
	struct sUnk00401b8e* result;

	g_unk0x009d0cfc = 1;
	result = FUN_00428210(a, b, c, d, e, f, 0.01f, 0.0f);
	g_unk0x009d0cfc = 0;
	return result;
}

// Unproven: the parentheses in the three lines of half, and result++ where result is still 0. Without them registers and one addition differ.
// FUNCTION: ISLAND2 0x00428ab0
int FUN_00428ab0(struct sUnk00401b8e* a, struct sUnk00428ab0* b, int c)
{
	struct sUnk00426310* col;
	struct Matrix4* matrix;
	struct sUnk00427ca0 hit = {};
	struct Vector3 middle, to, start, end, position, box, corner, half, center, first, last;
	struct Vector3 point, normal;
	int low[3], high[3];
	int x, y, z;
	float fx, radius, length, scale;
	int result, same;
	int index, n, k;

	result = 0;
	point.x = 0;
	point.y = 0;
	point.z = 0;
	normal.x = 0;
	normal.y = 0;
	normal.z = 0;
	ADD_VECTOR(to, *b->unk0x00, *b->unk0x04);
	g_unk0x008a0ba4 = 4.0f;
	UNSET_STRUCT(hit);
	hit.unk0x04 = b->unk0x18;
	hit.unk0x20 = 1e30f;
	hit.unk0x24 = 0;
	hit.unk0x00 = b->unk0x14;
	// The original sets neither: what is left on the stack decides whether the point is given in the coordinates of the world, and how long the ray is
	// for shapes. These are the values of the function above, which does the same for a sphere.
	hit.unk0x2c = 0;
	radius = b->unk0x14 > b->unk0x18 ? b->unk0x14 : b->unk0x18;
	if (!(a->unk0x60 & 32) || b->unk0x10 & 128) {
		if (!(a->unk0x60 & 2))
			return 0;
	}
	col = (struct sUnk00426310*) a->unk0x58;
	length = (float) sqrt(b->unk0x04->x * b->unk0x04->x + b->unk0x04->y * b->unk0x04->y + b->unk0x04->z * b->unk0x04->z) + radius;
	SCALE_VECTOR(middle, *b->unk0x04, 0.5f);
	ADD_VECTOR(middle, middle, *b->unk0x00);
	if (a->unk0x58 == NOT_SET)
		return 0;
	matrix = &a->unk0x0c;
	FUN_00422c22(&start, b->unk0x00, matrix);
	FUN_00422c22(&end, &to, matrix);
	g_unk0x009d0cf0 = 0;
	if (a->unk0x60 & 64 && !(b->unk0x10 & 64)) {
		if (FUN_00428080(a, &hit, &middle, length, &start, &end))
			result++;
		g_unk0x009d0cf0 = 1;
	}
	else {
		switch (col->unk0x4c) {
		case 1:
			if (FUN_00427ca0(a, &hit, &middle, length, b->unk0x00, &to))
				result++;
			g_unk0x009d0cf0 = 1;
			break;
		case 2:
			if (FUN_00427da0(a, &hit, &middle, length, b->unk0x00, &to))
				result++;
			g_unk0x009d0cf0 = 1;
			break;
		case 3:
			if (FUN_00427ed0(a, &hit, &middle, length, &start, &end))
				result++;
			g_unk0x009d0cf0 = 1;
			break;
		}
	}
	if (!g_unk0x009d0cf0) {
		if (!col->unk0x00)
			return 0;
		if (!c && a == g_unk0x009d0d04 && g_unk0x009d0c58) {
			SUBTRACT_VECTOR(first, g_unk0x009d0c90, to);
			SUBTRACT_VECTOR(last, g_unk0x009d0cb0, *b->unk0x00);
			if (first.x * first.x + first.y * first.y + first.z * first.z < 4.0f && last.x * last.x + last.y * last.y + last.z * last.z < 4.0f)
				same = 1;
			else
				same = 0;
		}
		else
			same = 0;
		FUN_00422772(&position, matrix, &col->unk0x0c);
		if (!(FUN_00880b89(b->unk0x00, &to, &position, col->unk0x24) > 0.0f))
			return 0;
		if (g_unk0x008a0bac && same && FUN_004277b0(&start, &end, g_unk0x009d0c58, &hit)) {
			if (g_unk0x008a0bb0 != g_unk0x009ccafc) {
				g_unk0x008a0bb0 = g_unk0x009ccafc;
				g_unk0x009d0d08 = 1;
			}
			else
				g_unk0x009d0d08++;
			result++;
			hit.unk0x28 = g_unk0x009d0c58;
		}
		else if (col->unk0x3c == 1 && col->unk0x40 == 1 && col->unk0x44 == 1) {
			for (n = 0; n < col->unk0x00; n++) {
				if (col->unk0x04[n].unk0x00 & b->unk0x10) {
					if (FUN_004277b0(&start, &end, &col->unk0x04[n], &hit)) {
						hit.unk0x28 = &col->unk0x04[n];
						if (c) {
							ADD_VECTOR(point, point, hit.unk0x08);
							ADD_VECTOR(normal, normal, hit.unk0x14);
							result++;
						}
						else
							result = 1;
					}
				}
			}
		}
		else {
			SUBTRACT_VECTOR(corner, col->unk0x0c, col->unk0x18);
			corner.x -= 1.0f;
			corner.y -= 1.0f;
			corner.z -= 1.0f;
			half.x = (col->unk0x30.x * 0.5f);
			half.y = (col->unk0x30.y * 0.5f);
			half.z = (col->unk0x30.z * 0.5f);
			FUN_00427500(&start, &end, &first, &last);
			FUN_00427590(&first, &last, &corner, low, high, col);
			if (++g_unk0x008a0ba0 == 0) {
				g_unk0x008a0ba0 = 1;
				memset(g_unk0x009d0d00, 0, g_unk0x009d0c9c * sizeof(int));
			}
			for (x = low[0]; x <= high[0]; x++) {
				for (y = low[1]; y <= high[1]; y++) {
					for (z = low[2]; z <= high[2]; z++) {
						index = (x * col->unk0x40 + y) * col->unk0x44 + z;
						fx = (float) x;
						center.x = fx * col->unk0x30.x + half.x + corner.x;
						center.y = (float) y * col->unk0x30.y + half.y + corner.y;
						center.z = (float) z * col->unk0x30.z + half.z + corner.z;
						if (FUN_004267b0(&start, &end, &center, &half)) {
							for (n = 0; n < col->unk0x48[index].unk0x04; n++) {
								k = col->unk0x2c[col->unk0x48[index].unk0x00 + n];
								if (g_unk0x009d0d00[k] != g_unk0x008a0ba0) {
									g_unk0x009d0d00[k] = g_unk0x008a0ba0;
									if (col->unk0x04[k].unk0x00 & b->unk0x10) {
										if (FUN_004277b0(&start, &end, &col->unk0x04[k], &hit)) {
											hit.unk0x28 = &col->unk0x04[k];
											if (c) {
												ADD_VECTOR(point, point, hit.unk0x08);
												ADD_VECTOR(normal, normal, hit.unk0x14);
												result++;
											}
											else
												result = 1;
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	if (result == 1) {
		g_unk0x009d0d04 = a;
		g_unk0x009d0c58 = hit.unk0x28;
		g_unk0x009d0cb0 = *b->unk0x00;
		g_unk0x009d0c90 = to;
		switch (hit.unk0x2c) {
		case 1:
			*b->unk0x0c = hit.unk0x08;
			SUBTRACT_VECTOR(*b->unk0x08, hit.unk0x08, a->unk0x0c);
			FUN_00881810(b->unk0x08);
			g_unk0x009d0c58 = 0;
			break;
		case 2:
			*b->unk0x0c = hit.unk0x08;
			SUBTRACT_VECTOR(*b->unk0x08, hit.unk0x08, a->unk0x0c);
			b->unk0x08->y = 0;
			FUN_00881810(b->unk0x08);
			g_unk0x009d0c58 = 0;
			break;
		default:
			FUN_00422772(b->unk0x0c, matrix, &hit.unk0x08);
			FUN_004227e6(b->unk0x08, matrix, &hit.unk0x14);
			g_unk0x009d0c58 = hit.unk0x28;
			break;
		}
	}
	else
		g_unk0x009d0d04 = 0;
	if (!c || result <= 1)
		return result;
	scale = 1.0f / result;
	SCALE_VECTOR(point, point, scale);
	SCALE_VECTOR(normal, normal, scale);
	FUN_00422772(b->unk0x0c, matrix, &point);
	FUN_004227e6(b->unk0x08, matrix, &normal);
	g_unk0x009d0c58 = hit.unk0x28;
	return result;
}

// FUNCTION: ISLAND2 0x00429510
int FUN_00429510(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c)
{
	struct sUnk00426310* col = (struct sUnk00426310*) a->unk0x58;

	if (col == (struct sUnk00426310*) NOT_SET)
		return 0;
	*b = col->unk0x0c;
	*c = col->unk0x18;
	return 1;
}

// FUNCTION: ISLAND2 0x00429560
int FUN_00429560()
{
	if (g_unk0x009d0c58)
		return g_unk0x009d0c58->unk0x04;
	return 0;
}

// FUNCTION: ISLAND2 0x00429570
struct sUnk00401b8e* FUN_00429570()
{
	return g_unk0x009d0cf8;
}

// FUNCTION: ISLAND2 0x00429580
void FUN_00429580(struct sUnk00401b8e* a)
{
	g_unk0x009d0cf8 = a;
}

// FUNCTION: ISLAND2 0x00429590
float FUN_00429590(struct Vector3* a, struct Vector3* b)
{
	struct sUnk00428ab0 ray;
	struct Vector3 pos, hit;

	if (g_unk0x009d0cf8) {
		pos = *a;
		ray.unk0x10 = 3;
		ray.unk0x18 = 0.1f;
		ray.unk0x14 = 1.0f;
		ray.unk0x08 = &g_unk0x009d0ca0;
		ray.unk0x0c = &hit;
		ray.unk0x04 = b;
		ray.unk0x00 = &pos;
		if (FUN_00428ab0(g_unk0x009d0cf8, &ray, 0))
			return hit.y - 0.1f;
	}
	return -1e38f;
}

// FUNCTION: ISLAND2 0x00429620
struct Vector3 FUN_00429620()
{
	return g_unk0x009d0ca0;
}

// FUNCTION: ISLAND2 0x00429650
void FUN_00429650()
{
	g_unk0x009d0cf8 = 0;
	g_unk0x009d0c58 = 0;
	if (g_unk0x009d0d00) {
		FUN_0041c050(g_unk0x009d0d00);
		g_unk0x009d0d00 = 0;
		g_unk0x009d0c9c = 0;
		g_unk0x008a0ba0 = 1;
	}
	g_unk0x009d0d04 = 0;
	g_unk0x009d0cb0.z = 0.0f;
	g_unk0x009d0cb0.y = 0.0f;
	g_unk0x009d0cb0.x = 0.0f;
	g_unk0x009d0c90 = g_unk0x009d0cb0;
}
