// No assert names this file.
#include <math.h>
#include <string.h>

#include "assembly.h"
#include "unk00421f40.h"

// GLOBAL: ISLAND2 0x009ce1a8
struct Matrix4 g_unk0x009ce1a8;
// GLOBAL: ISLAND2 0x009ce218
struct Matrix4 g_unk0x009ce218;

// FUNCTION: ISLAND2 0x00421f40
struct Matrix4* FUN_00421f40(struct Matrix4* a, float b, float c, float d)
{
	float cosx = cos(b);
	float sinx = sin(b);
	float cosy = cos(c);
	float siny = sin(c);
	float cosz = cos(d);
	float sinz = sin(d);

	a->m[0][0] = cosz * cosy;
	a->m[0][1] = sinz * cosy;
	a->m[0][2] = -siny;
	a->m[1][0] = cosz * siny * sinx - sinz * cosx;
	a->m[1][1] = sinz * siny * sinx + cosz * cosx;
	a->m[1][2] = cosy * sinx;
	a->m[2][0] = cosz * siny * cosx + sinz * sinx;
	a->m[2][1] = sinz * siny * cosx - cosz * sinx;
	a->m[2][2] = cosy * cosx;
	a->x = 0.0f;
	a->y = 0.0f;
	a->z = 0.0f;
	a->m[2][3] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[0][3] = 0.0f;
	a->w = 1.0f;
	return a;
}

// FUNCTION: ISLAND2 0x004220a1
struct Matrix4* FUN_004220a1(struct Matrix4* a, float b, float c, float d)
{
	float cosx = cos(b);
	float sinx = sin(b);
	float cosy = cos(c);
	float siny = sin(c);
	float cosz = cos(d);
	float sinz = sin(d);

	a->m[0][0] = cosz * cosy;
	a->m[0][1] = sinz * cosy;
	a->m[0][2] = -siny;
	a->m[1][0] = cosz * siny * sinx - sinz * cosx;
	a->m[1][1] = sinz * siny * sinx + cosz * cosx;
	a->m[1][2] = cosy * sinx;
	a->m[2][0] = cosz * siny * cosx + sinz * sinx;
	a->m[2][1] = sinz * siny * cosx - cosz * sinx;
	a->m[2][2] = cosy * cosx;
	a->m[2][3] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[0][3] = 0.0f;
	a->w = 1.0f;
	return a;
}

// FUNCTION: ISLAND2 0x004221e4
struct Matrix4* FUN_004221e4(struct Matrix4* a, float b, float c, float d, float e, float f, float g)
{
	float cosx = cos(b);
	float sinx = sin(b);
	float cosy = cos(c);
	float siny = sin(c);
	float cosz = cos(d);
	float sinz = sin(d);

	a->m[0][0] = cosz * cosy;
	a->m[0][1] = sinz * cosy;
	a->m[0][2] = -siny;
	a->m[1][0] = cosz * siny * sinx - sinz * cosx;
	a->m[1][1] = sinz * siny * sinx + cosz * cosx;
	a->m[1][2] = cosy * sinx;
	a->m[2][0] = cosz * siny * cosx + sinz * sinx;
	a->m[2][1] = sinz * siny * cosx - cosz * sinx;
	a->m[2][2] = cosy * cosx;
	a->x = e;
	a->y = f;
	a->z = g;
	a->m[2][3] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[0][3] = 0.0f;
	a->w = 1.0f;
	return a;
}

// FUNCTION: ISLAND2 0x00422342
struct Matrix4* FUN_00422342(struct Matrix4* a, float b, float c, float d, float e, float f, float g, float h, float i, float j)
{
	float cosx = cos(b);
	float sinx = sin(b);
	float cosy = cos(c);
	float siny = sin(c);
	float cosz = cos(d);
	float sinz = sin(d);

	a->m[0][0] = cosz * cosy * h;
	a->m[0][1] = sinz * cosy * i;
	a->m[0][2] = -siny * j;
	a->m[1][0] = (cosz * siny * sinx - sinz * cosx) * h;
	a->m[1][1] = (sinz * siny * sinx + cosz * cosx) * i;
	a->m[1][2] = cosy * sinx * j;
	a->m[2][0] = (cosz * siny * cosx + sinz * sinx) * h;
	a->m[2][1] = (sinz * siny * cosx - cosz * sinx) * i;
	a->m[2][2] = cosy * cosx * j;
	a->x = e;
	a->y = f;
	a->z = g;
	a->m[2][3] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[0][3] = 0.0f;
	a->w = 1.0f;
	return a;
}

// FUNCTION: ISLAND2 0x004224bb
struct Matrix4* FUN_004224bb(struct Matrix4* a, float b, float c, float d)
{
	a->m[0][0] = 1.0f;
	a->m[1][0] = 0.0f;
	a->m[2][0] = 0.0f;
	a->m[0][1] = 0.0f;
	a->m[1][1] = 1.0f;
	a->m[2][1] = 0.0f;
	a->m[0][2] = 0.0f;
	a->m[1][2] = 0.0f;
	a->m[2][2] = 1.0f;
	a->x = b;
	a->y = c;
	a->z = d;
	a->w = 1.0f;
	return a;
}

// FUNCTION: ISLAND2 0x00422541
struct Matrix4* FUN_00422541(struct Matrix4* a, float b, float c, float d)
{
	a->m[0][0] = b;
	a->m[0][1] = 0.0f;
	a->m[0][2] = 0.0f;
	a->m[0][3] = 0.0f;
	a->m[1][0] = 0.0f;
	a->m[1][1] = c;
	a->m[1][2] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[2][0] = 0.0f;
	a->m[2][1] = 0.0f;
	a->m[2][2] = d;
	a->m[2][3] = 0.0f;
	a->x = 0.0f;
	a->y = 0.0f;
	a->z = 0.0f;
	a->w = 1.0f;
	return a;
}

// The product of two matrices, of which the last column is 0, 0, 0, 1.
// FUNCTION: ISLAND2 0x004225e5
struct Matrix4* FUN_004225e5(struct Matrix4* a, struct Matrix4* b, struct Matrix4* c)
{
	TRANSFORM_DIRECTION(a->m[0], b, c->m[0])
	a->m[0][3] = 0.0f;
	TRANSFORM_DIRECTION(a->m[1], b, c->m[1])
	a->m[1][3] = 0.0f;
	TRANSFORM_DIRECTION(a->m[2], b, c->m[2])
	a->m[2][3] = 0.0f;
	TRANSFORM_POINT(&a->position, b, &c->position)
	a->w = 1.0f;
	return a;
}

// FUNCTION: ISLAND2 0x00422772
struct Vector3* FUN_00422772(struct Vector3* a, struct Matrix4* b, struct Vector3* c)
{
	TRANSFORM_POINT(a, b, c)
	return a;
}

// FUNCTION: ISLAND2 0x004227e6
struct Vector3* FUN_004227e6(struct Vector3* a, struct Matrix4* b, struct Vector3* c)
{
	MultiplyAndAdd(&a->x, b->m[0], &c->x, 0.0f, 0.0f, 0.0f);
	return a;
}

// FUNCTION: ISLAND2 0x00422864
struct Matrix4* FUN_00422864()
{
	return &g_unk0x009ce1a8;
}

// FUNCTION: ISLAND2 0x0042286e
struct Matrix4* FUN_0042286e()
{
	return &g_unk0x009ce218;
}

// FUNCTION: ISLAND2 0x00422878
struct Matrix4* FUN_00422878(struct Matrix4* a)
{
	a->m[0][0] = 1.0f;
	a->m[0][1] = 0.0f;
	a->m[0][2] = 0.0f;
	a->m[0][3] = 0.0f;
	a->m[1][0] = 0.0f;
	a->m[1][1] = 1.0f;
	a->m[1][2] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[2][0] = 0.0f;
	a->m[2][1] = 0.0f;
	a->m[2][2] = 1.0f;
	a->m[2][3] = 0.0f;
	a->x = 0.0f;
	a->y = 0.0f;
	a->z = 0.0f;
	a->w = 1.0f;
	return a;
}

// FUNCTION: ISLAND2 0x0042291f
struct Matrix4* FUN_0042291f()
{
	return &g_unk0x009ce218;
}

// FUNCTION: ISLAND2 0x00422929
void FUN_00422929(struct Matrix4* a, float b)
{
	float cosy = cos(b);
	float siny = sin(b);
	float _11_ = cosy * a->m[0][0] + siny * a->m[0][2];
	float _13_ = -siny * a->m[0][0] + cosy * a->m[0][2];
	float _21_ = cosy * a->m[1][0] + siny * a->m[1][2];
	float _23_ = -siny * a->m[1][0] + cosy * a->m[1][2];
	float _31_ = cosy * a->m[2][0] + siny * a->m[2][2];
	float _33_ = -siny * a->m[2][0] + cosy * a->m[2][2];

	a->m[0][0] = _11_;
	a->m[1][0] = _21_;
	a->m[2][0] = _31_;
	a->m[0][2] = _13_;
	a->m[1][2] = _23_;
	a->m[2][2] = _33_;
}

// FUNCTION: ISLAND2 0x00422a1e
void FUN_00422a1e(struct Matrix4* a, float b)
{
	float cosx = cos(b);
	float sinx = sin(b);
	float _12_ = cosx * a->m[0][1] + sinx * a->m[0][2];
	float _13_ = -sinx * a->m[0][1] + cosx * a->m[0][2];
	float _22_ = cosx * a->m[1][1] + sinx * a->m[1][2];
	float _23_ = -sinx * a->m[1][1] + cosx * a->m[1][2];
	float _32_ = cosx * a->m[2][1] + sinx * a->m[2][2];
	float _33_ = -sinx * a->m[2][1] + cosx * a->m[2][2];

	a->m[0][1] = _12_;
	a->m[1][1] = _22_;
	a->m[2][1] = _32_;
	a->m[0][2] = _13_;
	a->m[1][2] = _23_;
	a->m[2][2] = _33_;
}

// FUNCTION: ISLAND2 0x00422b16
void FUN_00422b16(struct Matrix4* a, float b)
{
	float cosz = cos(b);
	float sinz = sin(b);
	float _11_ = cosz * a->m[0][0] + sinz * a->m[0][1];
	float _12_ = -sinz * a->m[0][0] + cosz * a->m[0][1];
	float _21_ = cosz * a->m[1][0] + sinz * a->m[1][1];
	float _22_ = -sinz * a->m[1][0] + cosz * a->m[1][1];
	float _31_ = cosz * a->m[2][0] + sinz * a->m[2][1];
	float _32_ = -sinz * a->m[2][0] + cosz * a->m[2][1];

	a->m[0][0] = _11_;
	a->m[1][0] = _21_;
	a->m[2][0] = _31_;
	a->m[0][1] = _12_;
	a->m[1][1] = _22_;
	a->m[2][1] = _32_;
}

// FUNCTION: ISLAND2 0x00422c0b
void FUN_00422c0b(struct Matrix4* a, struct Matrix4* b)
{
	memcpy(a, b, sizeof(struct Matrix4));
}

// FUNCTION: ISLAND2 0x00422c22
void FUN_00422c22(struct Vector3* a, struct Vector3* b, struct Matrix4* c)
{
	struct Vector3 vec;

	vec.x = b->x - c->x;
	vec.y = b->y - c->y;
	vec.z = b->z - c->z;
	a->x = vec.x * c->m[0][0] + vec.y * c->m[0][1] + vec.z * c->m[0][2];
	a->y = vec.x * c->m[1][0] + vec.y * c->m[1][1] + vec.z * c->m[1][2];
	a->z = vec.x * c->m[2][0] + vec.y * c->m[2][1] + vec.z * c->m[2][2];
}

// FUNCTION: ISLAND2 0x00422cc5
void FUN_00422cc5(struct Vector3* a, struct Vector3* b, struct Matrix4* c)
{
	a->x = b->x * c->m[0][0] + b->y * c->m[0][1] + b->z * c->m[0][2];
	a->y = b->x * c->m[1][0] + b->y * c->m[1][1] + b->z * c->m[1][2];
	a->z = b->x * c->m[2][0] + b->y * c->m[2][1] + b->z * c->m[2][2];
}
