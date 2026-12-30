#include <math.h>
#include <string.h>

#include "Common/Z41MAP/c_hdrs/Slug.h"
#include "FileLayout.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00412d60.h"
#include "unk00421f40.h"
#include "unk0042a870.h"
#include "unk00881810.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z41MAP\\c_src\\Slug.c"

struct sUnk0041af55 g_unk0x0090a048 = {FUN_0071076e, FUN_007109ae, FUN_00710b8d, FUN_007109c8, FUN_00710a66, FUN_00710a41};
struct Vector3 g_unk0x0090a060 = {1.1f, 0.0f, 1.0f};
float g_unk0x0090a07c = 4.0f;
float g_unk0x0090a080 = 0.1f;
struct sUnk0071076e* g_unk0x05d5032c;

// FUNCTION: ISLAND2 0x007103d0
void FUN_007103d0(struct Matrix4* a, float b, float c, struct Vector3* d)
{
	struct Vector3 pos;
	struct Vector3 point;
	struct Vector3 vSide;
	struct Vector3 up;
	struct Matrix4 local;
	struct Matrix4 transform;
	struct Vector3 direction;
	struct Vector3 end;

	up.x = 0.0f;
	up.y = 1.0f;
	up.z = 0.0f;
	point.x = 0.0f;
	point.y = 0.0f;
	point.z = -0.8f;
	pos.x = (float) (sin(b) * g_unk0x0090a07c);
	pos.z = (float) (sin(c) * g_unk0x0090a080);
	pos.y = 0.0f;
	end.x = (float) (sin(b + DEGREES(0.5f)) * g_unk0x0090a07c);
	end.z = (float) (sin(c + DEGREES(1)) * g_unk0x0090a080);
	end.y = 0.0f;
	direction.x = end.x - pos.x;
	direction.y = end.y - pos.y;
	direction.z = end.z - pos.z;
	FUN_00422878(&transform);
	FUN_00422878(a);
	COPY_VECTOR(transform, point);
	FUN_00881810(&direction);
	vSide.x = up.y * direction.z - up.z * direction.y;
	vSide.y = up.z * direction.x - up.x * direction.z;
	vSide.z = up.x * direction.y - up.y * direction.x;
	FUN_00881810(&vSide);
	a->m[2][0] = direction.x;
	a->m[2][1] = direction.y;
	a->m[2][2] = direction.z;
	a->m[1][0] = up.x;
	a->m[1][1] = up.y;
	a->m[1][2] = up.z;
	a->m[0][0] = vSide.x;
	a->m[0][1] = vSide.y;
	a->m[0][2] = vSide.z;
	FUN_004225e5(&local, a, &transform);
	pos.x *= 2.0f;
	pos.y *= 2.0f;
	pos.z *= 2.0f;
	pos.x += d->x;
	pos.y += d->y;
	pos.z += d->z;
	COPY_VECTOR(transform, pos);
	FUN_004225e5(a, &transform, &local);
}

// FUNCTION: ISLAND2 0x007106a7
int FUN_007106a7(struct Vector3* a)
{
	struct Vector3 delta;
	struct Vector3 from;
	float dist;

	COPY_POSITION(from, g_unk0x05d5032c->unk0x34);
	delta.x = from.x - a->x;
	delta.y = from.y - a->y;
	delta.z = from.z - a->z;
	dist = (float) sqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
	return dist < 1.0f;
}

// FUNCTION: ISLAND2 0x0071076e
int FUN_0071076e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0071076e* pThis = (struct sUnk0071076e*) b;

	switch (pThis->unk0x18) {
	case 0:
		if (FUN_00423474(a->unk0x08, 1.0f, 0) == 2)
			FUN_004232a3(a->unk0x08, 2, 0.0f);
		pThis->unk0x28 += DEGREES(0.5f);
		pThis->unk0x2c += DEGREES(1);
		if (pThis->unk0x2c > 2 * PI) {
			pThis->unk0x2c -= 2 * PI;
			pThis->unk0x18 = 2;
			pThis->unk0x38 = 1;
		}
		if (pThis->unk0x2c > 2 * PI) {
			pThis->unk0x2c -= 2 * PI;
			pThis->unk0x18 = 2;
			pThis->unk0x38 = 0;
		}
		if (pThis->unk0x28 > 2 * PI)
			pThis->unk0x28 -= 2 * PI;
		if (pThis->unk0x2c > 2 * PI)
			pThis->unk0x2c -= 2 * PI;
		FUN_007103d0(&a->unk0x0c, pThis->unk0x28, pThis->unk0x2c, &g_unk0x0090a060);
		break;
	case 4:
		FUN_004232a3(a->unk0x08, 2, 0.0f);
		break;
	case 5:
		if (FUN_00423474(a->unk0x08, 1.0f, 0) == 2) {
			FUN_004232a3(a->unk0x08, 2, 0.0f);
			pThis->unk0x18 = 0;
		}
		break;
	case 2:
		FUN_004232a3(a->unk0x08, 3, 0.0f);
		pThis->unk0x18 = 3;
		break;
	case 3:
		if (FUN_00423474(a->unk0x08, 1.0f, 0) == 2) {
			FUN_004232a3(a->unk0x08, 2, 0.0f);
			pThis->unk0x18 = 0;
		}
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x007109ae
int FUN_007109ae(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0071076e* pThis = (struct sUnk0071076e*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x007109c8
int FUN_007109c8(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0071076e* pThis = (struct sUnk0071076e*) b;
	struct Matrix4 matrix;

	FUN_00422541(&matrix, 0.4f, 0.4f, 0.4f);
	FUN_0042acd0(&matrix);
	FUN_0042b080(a, b, c, d);
	FUN_0042acd0(0);
	return 1;
}

static const struct FilePart saved0071076e[] = {
	FILE_PART(0x18, struct sUnk0071076e, unk0x18),
	FILE_POINTER(0x34, struct sUnk0071076e, unk0x34)
};

// FUNCTION: ISLAND2 0x00710a41
int FUN_00710a41(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0071076e* pThis = (struct sUnk0071076e*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x3c, saved0071076e, PART_COUNT(saved0071076e));
}

// FUNCTION: ISLAND2 0x00710a66
int FUN_00710a66(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0071076e* pThis = (struct sUnk0071076e*) a;

	LoadLayout(pThis, b, 0x3c, saved0071076e, PART_COUNT(saved0071076e));
	return 1;
}

// FUNCTION: ISLAND2 0x00710a9f
struct sUnk0041abfe* FUN_00710a9f(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0071076e* pThis;

	if (!c) {
		pThis = (struct sUnk0071076e*) FUN_0041c028(sizeof(struct sUnk0071076e), 1, FILE_NAME, 352);
		pThis->unk0x00.unk0x04 = &g_unk0x0090a048;
	}
	else
		pThis = (struct sUnk0071076e*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004232a3(a->unk0x08, 2, 0.0f);
	pThis->unk0x1c.x = 8.0f;
	pThis->unk0x1c.y = 0.0f;
	pThis->unk0x1c.z = -1.6f;
	pThis->unk0x18 = 0;
	pThis->unk0x28 = 0.0f;
	pThis->unk0x2c = 0.0f;
	pThis->unk0x30 = 200;
	pThis->unk0x34 = a;
	pThis->unk0x38 = 0;
	g_unk0x05d5032c = pThis;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00710b8d
int FUN_00710b8d(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0071076e* pThis = (struct sUnk0071076e*) b;

	FUN_0041c050(b);
	return 1;
}
