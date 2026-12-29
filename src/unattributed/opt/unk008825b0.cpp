// Lies next to ms\GSMS\c_src\Track.c or ms\GSMS\c_src\SplineBase.cpp. Can hold parts of that, or files without a name.
#include <math.h>
#include <string.h>

#include "Collision.h"
#include "F_CurveMgr.h"
#include "SDAnim.h"
#include "SDPad.h"
#include "Track.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk00424c90.h"
#include "unk00881810.h"
#include "unk008825b0.h"

#define CROSS_PRODUCT(out, a, b) \
	(out).x = ((a).y * (b).z) - ((a).z * (b).y); \
	(out).y = ((a).z * (b).x) - ((a).x * (b).z); \
	(out).z = ((a).x * (b).y) - ((a).y * (b).x)

struct sUnk00401b8e* g_unk0x05de213c;
struct Vector3 g_unk0x00975228 = { 9.0f, 9.0f, 1.0f };
struct Vector3 g_unk0x00975238 = { 0.14f, 0.83f, 0.0f };
struct Matrix4 g_unk0x00975248 = {
	1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 50.0f, 0.0f, 1.0f
};
float g_unk0x00975288 = 2.5f;
float g_unk0x0097528c = 0.8f;
float g_unk0x05de2190;
float g_unk0x05de2194;
int g_unk0x05de219c;

// FUNCTION: ISLAND2 0x008825b0
void FUN_008825b0(int a)
{
	FUN_008820c0(g_unk0x05de2138);
}

// FUNCTION: ISLAND2 0x008825c0
void FUN_008825c0(int a, struct Vector3* b, int c)
{
	struct Matrix4 matrix;

	FUN_00882140(g_unk0x05de2138, 0.0f, &matrix);
	COPY_VECTOR(*b, matrix);
}

// FUNCTION: ISLAND2 0x00882600
void FUN_00882600()
{
}

// FUNCTION: ISLAND2 0x00882610
void FUN_00882610(struct sUnk00401b8e* a, int b, struct sUnk00424c9c* c, int d)
{
}

// FUNCTION: ISLAND2 0x00882620
void FUN_00882620(struct sUnk00401b8e* a)
{
	g_unk0x05de213c = a;
}

// FUNCTION: ISLAND2 0x00882630
void FUN_00882630(int* a, struct Matrix4* b, struct sUnk00424c9c* c, int d)
{
}

// FUNCTION: ISLAND2 0x00882640
unsigned char FUN_00882640(struct sUnk00401b8e* a, int b)
{
	return FUN_008823d0(g_unk0x05de2138, &a->unk0x0c.position);
}

// FUNCTION: ISLAND2 0x00882660
int FUN_00882660(struct sUnk00401b8e* a)
{
	struct Vector3 position;

	COPY_POSITION(position, a);
	return FUN_00882400(g_unk0x05de2138, &position);
}

// FUNCTION: ISLAND2 0x008826a0
void FUN_008826a0(int a, struct Vector3* b, struct Matrix4* c)
{
	struct Matrix4 matrix;
	struct Vector3 front;
	float time;

	COPY_ROW(front, *c, 2);
	time = FUN_008823b0(&front, g_unk0x05de2138);
	FUN_00882140(g_unk0x05de2138, time, &matrix);
	b->x = matrix.m[2][0];
	b->y = matrix.m[2][1];
	b->z = matrix.m[2][2];
	FUN_00881810(b);
}

// FUNCTION: ISLAND2 0x00882710
float FUN_00882710(struct sUnk00401b8e* a)
{
	return FUN_008823b0(&a->unk0x0c.position, g_unk0x05de2138);
}

// FUNCTION: ISLAND2 0x00882730
float FUN_00882730(struct Vector3* a)
{
	return FUN_008823b0(a, g_unk0x05de2138);
}

// FUNCTION: ISLAND2 0x00882750
int FUN_00882750(struct sUnk00401b8e* a, struct Vector3* b, int c, int d, int e, int f, struct Vector3* g, struct Vector3* h)
{
	struct Vector3 target;
	struct Vector3 center;
	struct Vector3 speed;
	struct Vector3 delta;
	struct Vector3 zero;
	struct Vector3 front;
	struct Vector3 right;
	struct Vector3 left;
	struct Vector3 below;
	struct Vector3 worldFront;
	struct Vector3 worldRight;
	struct Vector3 worldLeft;
	struct Vector3 worldBelow;
	struct Matrix4 matrix;
	float time;
	char* hit;

	zero.x = 0.0f;
	zero.y = 0.0f;
	zero.z = 0.0f;
	front.x = 0.0f;
	front.y = 0.0f;
	front.z = 8.0f;
	right.x = 6.0f;
	right.y = 0.0f;
	right.z = 0.0f;
	left.x = -6.0f;
	left.y = 0.0f;
	left.z = 0.0f;
	below.x = 0.0f;
	below.y = -4.0f;
	below.z = 0.0f;
	speed = *b;
	time = FUN_008823b0(&a->unk0x0c.position, g_unk0x05de2138) ;
	time += 0.01;
	if (f == 19)
		return 0;
	FUN_00422772(&center, &a->unk0x0c, &zero);
	FUN_004227e6(&worldFront, &a->unk0x0c, &front);
	FUN_004227e6(&worldRight, &a->unk0x0c, &right);
	FUN_004227e6(&worldLeft, &a->unk0x0c, &left);
	FUN_004227e6(&worldBelow, &a->unk0x0c, &below);
	FUN_00882140(g_unk0x05de2138, time, &matrix);
	target.x = matrix.x;
	target.y = matrix.y;
	target.z = matrix.z;
	delta.x = target.x - center.x;
	delta.y = target.y - center.y;
	delta.z = target.z - center.z;
	FUN_00881810(&delta);
	hit = (char*) FUN_00428210(a, &center, &worldRight, g, &speed, 3, 0.1f, 1.6f);
	time = time + 0.01f > 1.0f ? 1.0f : time + 0.01f;
	FUN_00882140(g_unk0x05de2138, time, &matrix);
	h->x = matrix.x;
	h->y = matrix.y;
	h->z = matrix.z;
	*g = target;
	h->x -= g->x;
	h->y -= g->y;
	h->z -= g->z;
	FUN_00881810(h);
	h->x = matrix.m[2][0];
	h->y = matrix.m[2][1];
	h->z = matrix.m[2][2];
	if (hit && !strnicmp(hit, "LAND", 4))
		return 2;
	return 0;
}

// FUNCTION: ISLAND2 0x00882a10
void FUN_00882a10(struct Vector3* a, float b)
{
	FUN_008823b0(a, g_unk0x05de2138);
}

// FUNCTION: ISLAND2 0x00882a30
void FUN_00882a30(struct sUnk00401b8e* a, int b)
{
	struct Vector3 position;
	struct Vector3 front;
	float time;
	float length;

	COPY_POSITION(position, a);
	time = FUN_008823b0(&position, b);
	FUN_00882160(b, time, NULL, &a->unk0x0c, 1);
	COPY_ROW(front, a->unk0x0c, 2);
	COPY_VECTOR(a->unk0x0c, position);
	a->unk0x50 = (float) atan2(front.x, front.z);
	length = (float) sqrt(front.x * front.x + front.z * front.z);
	a->unk0x4c = (float) atan2(-front.y, length);
}

// FUNCTION: ISLAND2 0x00882ad0
void FUN_00882ad0(struct Matrix4* a, struct sUnk00424c9c* b)
{
	struct Matrix4 yaw;
	struct Matrix4 pitch;
	struct Vector3 move;
	float speed;
	int buttons = g_unk0x00975e7c;

	move.x = 0.0f;
	move.y = 0.0f;
	move.z = 0.0f;
	if (buttons & 1) {
		if (buttons & 16) {
			move.x -= g_unk0x00975248.m[0][0];
			move.y -= g_unk0x00975248.m[0][1];
			move.z -= g_unk0x00975248.m[0][2];
		} else {
			g_unk0x00975238.y -= PER_FRAME(0.01f);
		}
	}
	if (buttons & 2) {
		if (buttons & 16) {
			move.x += g_unk0x00975248.m[0][0];
			move.y += g_unk0x00975248.m[0][1];
			move.z += g_unk0x00975248.m[0][2];
		} else {
			g_unk0x00975238.y += PER_FRAME(0.01f);
		}
	}
	if (buttons & 4) {
		if (buttons & 16) {
			g_unk0x00975238.x -= PER_FRAME(0.01f);
		} else {
			move.x += g_unk0x00975248.m[2][0];
			move.y += g_unk0x00975248.m[2][1];
			move.z += g_unk0x00975248.m[2][2];
		}
	}
	if (buttons & 8) {
		if (buttons & 16) {
			g_unk0x00975238.x += PER_FRAME(0.01f);
		} else {
			move.x -= g_unk0x00975248.m[2][0];
			move.y -= g_unk0x00975248.m[2][1];
			move.z -= g_unk0x00975248.m[2][2];
		}
	}
	speed = 5.0f * g_unk0x008a0850;
	move.x *= speed;
	move.y *= speed;
	move.z *= speed;
	g_unk0x00975228.x += PER_FRAME(move.x);
	g_unk0x00975228.y += PER_FRAME(move.y);
	g_unk0x00975228.z += PER_FRAME(move.z);
	FUN_00421f40(&yaw, 0.0f, g_unk0x00975238.y * 5.0f, 0.0f);
	FUN_00421f40(&pitch, g_unk0x00975238.x * 5.0f, 0.0f, 0.0f);
	FUN_004225e5(&g_unk0x00975248, &yaw, &pitch);
	b->unk0x00.x = g_unk0x00975228.x;
	b->unk0x00.y = g_unk0x00975228.y;
	b->unk0x00.z = g_unk0x00975228.z;
	b->unk0x0c = b->unk0x00;
	b->unk0x0c.x += g_unk0x00975248.m[2][0];
	b->unk0x0c.y += g_unk0x00975248.m[2][1];
	b->unk0x0c.z += g_unk0x00975248.m[2][2];
	b->unk0x18.x = g_unk0x00975248.m[1][0];
	b->unk0x18.y = g_unk0x00975248.m[1][1];
	b->unk0x18.z = g_unk0x00975248.m[1][2];
	FUN_00424c9c(a, b);
}

// FUNCTION: ISLAND2 0x00882d60
void FUN_00882d60()
{
	struct Matrix4 matrix;

	FUN_00882ad0(&matrix, &g_unk0x009ccb18);
}

// FUNCTION: ISLAND2 0x00882d80
void FUN_00882d80()
{
	struct sUnk00424c9c camera;
	struct Matrix4 matrix;
	struct Matrix4 heading;
	struct Matrix4 tilt;
	struct sUnk0041f9c9 pad;
	float turn;
	int buttons;

	buttons = FUN_0041f9c9(0, &pad);
	if (!(buttons & 1) && !(buttons & 2)) {
		if (g_unk0x05de2194 > 0.0f)
			g_unk0x05de2194 -= 0.01f;
		if (g_unk0x05de2194 < 0.0f)
			g_unk0x05de2194 += 0.01f;
	} else {
		if (buttons & 1) {
			if (g_unk0x05de2194 < 0.7f)
				g_unk0x05de2194 += 0.01f;
		}
		if (buttons & 2) {
			if (g_unk0x05de2194 > -0.7f)
				g_unk0x05de2194 -= 0.01f;
		}
	}
	if (buttons & 4)
		g_unk0x05de2190 += 0.01f;
	if (buttons & 8)
		g_unk0x05de2190 -= 0.01f;
	g_unk0x00975228.x += g_unk0x00975248.m[2][0] * g_unk0x0097528c;
	g_unk0x00975228.y += g_unk0x00975248.m[2][1] * g_unk0x0097528c;
	g_unk0x00975228.z += g_unk0x00975248.m[2][2] * g_unk0x0097528c;
	turn = g_unk0x05de2194 * 0.01f;
	if (fabs(turn) > 0.0001f)
		g_unk0x00975288 -= turn;
	FUN_00421f40(&heading, 0.0f, g_unk0x00975288, 0.0f);
	FUN_00421f40(&tilt, g_unk0x05de2190, 0.0f, g_unk0x05de2194);
	FUN_004225e5(&g_unk0x00975248, &heading, &tilt);
	g_unk0x00975238.x = g_unk0x05de2190;
	g_unk0x00975238.y = g_unk0x00975288;
	camera.unk0x00.x = g_unk0x00975228.x;
	camera.unk0x00.y = g_unk0x00975228.y;
	camera.unk0x00.z = g_unk0x00975228.z;
	camera.unk0x0c = camera.unk0x00;
	camera.unk0x0c.x += g_unk0x00975248.m[2][0];
	camera.unk0x0c.y += g_unk0x00975248.m[2][1];
	camera.unk0x0c.z += g_unk0x00975248.m[2][2];
	camera.unk0x18.x = g_unk0x00975248.m[1][0];
	camera.unk0x18.y = g_unk0x00975248.m[1][1];
	camera.unk0x18.z = g_unk0x00975248.m[1][2];
	FUN_00424c9c(&matrix, &camera);
}

// FUNCTION: ISLAND2 0x00882fd0
void FUN_00882fd0()
{
	if (g_unk0x05de219c)
		FUN_00882d80();
	else
		FUN_00882d60();
}

// FUNCTION: ISLAND2 0x00882ff0
void cUnk88da58::FUN_008837e0(struct Matrix4* a, struct Vector3* b, float c)
{
}

// FUNCTION: ISLAND2 0x00883000
void cUnk88da58::FUN_00883cc0(struct Vector3* a, float b)
{
}

// The sum of four points, each with its weight.
inline float Sum(float w0, float w1, float w2, float w3, float a, float b, float c, float d)
{
	return w0 * a + w1 * b + w2 * c + w3 * d;
}

// Not matched yet: the order of the sums (docs/open.md)
// STUB: ISLAND2 0x00883010
void cUnk88da58::FUN_008833e0(struct Matrix4* a, float b)
{
	float basis[4][4] = {
		{ -1.0f, 3.0f, -3.0f, 1.0f },
		{ 2.0f, -5.0f, 4.0f, -1.0f },
		{ -1.0f, 0.0f, 1.0f, 0.0f },
		{ 0.0f, 2.0f, 0.0f, 0.0f }
	};
	struct Vector3 side;
	struct Vector3 front;
	struct Vector3 up;
	struct Vector3 position;
	struct Vector3 down;
	float t, u, t2, t3, d2, d3;
	struct Vector3* p0;
	struct Vector3* p1;
	struct Vector3* p2;
	struct Vector3* p3;
	int i, j, n;
	int index[4];

	for (i = 0; i < 4; i++) {
		for (j = 0; j < 4; j++)
			basis[i][j] *= 0.5f;
	}
	n = unk0x14;
	t = n * b;
	index[1] = (int) t;
	index[0] = index[1] - 1;
	index[2] = index[1] + 1;
	index[3] = index[1] + 2;
	if (index[0] < 0)
		index[0] = 0;
	if (index[2] >= n)
		index[2] = n - 1;
	if (index[3] >= n)
		index[3] = n - 1;
	u = t - index[1];
	t2 = u * u;
	t3 = u * u * u;
	p0 = &unk0x18[index[0]];
	p1 = &unk0x18[index[1]];
	p2 = &unk0x18[index[2]];
	p3 = &unk0x18[index[3]];
	position.x = Sum(
		t3 * basis[0][0] + t2 * basis[1][0] + u * basis[2][0] + basis[3][0],
		t3 * basis[0][1] + t2 * basis[1][1] + u * basis[2][1] + basis[3][1],
		t3 * basis[0][2] + t2 * basis[1][2] + u * basis[2][2] + basis[3][2],
		t3 * basis[0][3] + t2 * basis[1][3] + u * basis[2][3] + basis[3][3],
		p0->x, p1->x, p2->x, p3->x);
	position.y = Sum(
		t3 * basis[0][0] + t2 * basis[1][0] + u * basis[2][0] + basis[3][0],
		t3 * basis[0][1] + t2 * basis[1][1] + u * basis[2][1] + basis[3][1],
		t3 * basis[0][2] + t2 * basis[1][2] + u * basis[2][2] + basis[3][2],
		t3 * basis[0][3] + t2 * basis[1][3] + u * basis[2][3] + basis[3][3],
		p0->y, p1->y, p2->y, p3->y);
	position.z = Sum(
		t3 * basis[0][0] + t2 * basis[1][0] + u * basis[2][0] + basis[3][0],
		t3 * basis[0][1] + t2 * basis[1][1] + u * basis[2][1] + basis[3][1],
		t3 * basis[0][2] + t2 * basis[1][2] + u * basis[2][2] + basis[3][2],
		t3 * basis[0][3] + t2 * basis[1][3] + u * basis[2][3] + basis[3][3],
		p0->z, p1->z, p2->z, p3->z);
	d2 = 2.0f * u;
	d3 = 3.0f * u * u;
	front.x = Sum(
		d3 * basis[0][0] + d2 * basis[1][0] + basis[2][0] + basis[3][0],
		d3 * basis[0][1] + d2 * basis[1][1] + basis[2][1] + basis[3][1],
		d3 * basis[0][2] + d2 * basis[1][2] + basis[2][2] + basis[3][2],
		d3 * basis[0][3] + d2 * basis[1][3] + basis[2][3] + basis[3][3],
		p0->x, p1->x, p2->x, p3->x);
	front.y = Sum(
		d3 * basis[0][0] + d2 * basis[1][0] + basis[2][0] + basis[3][0],
		d3 * basis[0][1] + d2 * basis[1][1] + basis[2][1] + basis[3][1],
		d3 * basis[0][2] + d2 * basis[1][2] + basis[2][2] + basis[3][2],
		d3 * basis[0][3] + d2 * basis[1][3] + basis[2][3] + basis[3][3],
		p0->y, p1->y, p2->y, p3->y);
	front.z = Sum(
		d3 * basis[0][0] + d2 * basis[1][0] + basis[2][0] + basis[3][0],
		d3 * basis[0][1] + d2 * basis[1][1] + basis[2][1] + basis[3][1],
		d3 * basis[0][2] + d2 * basis[1][2] + basis[2][2] + basis[3][2],
		d3 * basis[0][3] + d2 * basis[1][3] + basis[2][3] + basis[3][3],
		p0->z, p1->z, p2->z, p3->z);
	down.x = 0.0f;
	down.y = -1.0f;
	down.z = 0.0f;
	CROSS_PRODUCT(side, down, front);
	FUN_00881810(&side);
	CROSS_PRODUCT(up, down, front);
	FUN_00881810(&up);
	a->m[2][0] = front.x;
	a->m[2][1] = front.y;
	a->m[2][2] = front.z;
	a->m[1][0] = up.x;
	a->m[1][1] = up.y;
	a->m[1][2] = up.z;
	a->m[0][0] = side.x;
	a->m[0][1] = side.y;
	a->m[0][2] = side.z;
	COPY_VECTOR(*a, position);
	a->m[2][3] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[0][3] = 0.0f;
}

// The same with its products in parentheses.
inline float SumOfProducts(float w0, float w1, float w2, float w3, float a, float b, float c, float d)
{
	return (w0 * a) + (w1 * b) + (w2 * c) + (w3 * d);
}

inline void CrossProduct(struct Vector3* out, struct Vector3* a, struct Vector3* b)
{
	out->x = (a->y * b->z) - (a->z * b->y);
	out->y = (a->z * b->x) - (a->x * b->z);
	out->z = (a->x * b->y) - (a->y * b->x);
}

// Copies three axes into the rows of a matrix.
inline void SetAxes(struct Matrix4* matrix, struct Vector3* side, struct Vector3* up, struct Vector3* front)
{
	matrix->m[2][0] = front->x;
	matrix->m[2][1] = front->y;
	matrix->m[2][2] = front->z;
	matrix->m[1][0] = up->x;
	matrix->m[1][1] = up->y;
	matrix->m[1][2] = up->z;
	matrix->m[0][0] = side->x;
	matrix->m[0][1] = side->y;
	matrix->m[0][2] = side->z;
}

// One value of a point on the curve, or of its first or second derivative: the four powers of the place on the curve times the matrix of the curve
// times the four points. The powers are (t3, t2, t, 1), then (3 t2, 2 t, 1, 0), then (6 t, 2, 0, 0).
#define WEIGHT(a, b, c, d, n) (a * basis[0][n] + b * basis[1][n] + c * basis[2][n] + d * basis[3][n])
#define CURVE(axis, a, b, c, d) \
	SumOfProducts( \
		WEIGHT(a, b, c, d, 0), WEIGHT(a, b, c, d, 1), WEIGHT(a, b, c, d, 2), WEIGHT(a, b, c, d, 3), p0->axis, p1->axis, p2->axis, p3->axis)

// The position on a curve and its axes.
// Unproven: the inline functions, the macros and d1
// FUNCTION: ISLAND2 0x008833e0
void cUnk88da4c::FUN_008833e0(struct Matrix4* a, float b)
{
	float basis[4][4] = {
		{ -1.0f, 3.0f, -3.0f, 1.0f },
		{ 3.0f, -6.0f, 3.0f, 0.0f },
		{ -3.0f, 0.0f, 3.0f, 0.0f },
		{ 1.0f, 4.0f, 1.0f, 0.0f }
	};
	struct Vector3 side;
	struct Vector3 front;
	struct Vector3 up;
	struct Vector3 position;
	struct Vector3 down;
	float t, u, t2, t3, d2, d3, d1;
	struct Vector3* p0;
	struct Vector3* p1;
	struct Vector3* p2;
	struct Vector3* p3;
	int i, j, n;
	int index[4];

	for (i = 0; i < 4; i++) {
		for (j = 0; j < 4; j++)
			basis[i][j] *= 1.0f / 6.0f;
	}
	n = unk0x14;
	t = n * b;
	index[1] = (int) t;
	index[0] = index[1] - 1;
	index[2] = index[1] + 1;
	index[3] = index[1] + 2;
	if (index[0] < 0)
		index[0] = 0;
	if (index[1] >= n)
		index[1] = n - 1;
	if (index[2] >= n)
		index[2] = n - 1;
	if (index[3] >= n)
		index[3] = n - 1;
	u = t - index[1];
	t2 = u * u;
	t3 = u * u * u;
	p0 = &unk0x18[index[0]];
	p1 = &unk0x18[index[1]];
	p2 = &unk0x18[index[2]];
	p3 = &unk0x18[index[3]];
	position.x = CURVE(x, t3, t2, u, 1.0f);
	position.y = CURVE(y, t3, t2, u, 1.0f);
	position.z = CURVE(z, t3, t2, u, 1.0f);
	d2 = 2.0f * u;
	d3 = 3.0f * u * u;
	d1 = 1.0f;
	front.x = CURVE(x, d3, d2, d1, 0.0f);
	front.y = CURVE(y, d3, d2, d1, 0.0f);
	front.z = CURVE(z, d3, d2, d1, 0.0f);
	FUN_00881810(&front);
	down.x = 0.0f;
	down.y = -1.0f;
	down.z = 0.0f;
	CrossProduct(&side, &front, &down);
	FUN_00881810(&side);
	CrossProduct(&up, &front, &side);
	FUN_00881810(&up);
	SetAxes(a, &side, &up, &front);
	COPY_VECTOR(*a, position);
	a->m[2][3] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[0][3] = 0.0f;
}

// The same with the direction in which the curve bends.
// Not matched yet: the order of the sums, as in 0x883010
// STUB: ISLAND2 0x008837e0
void cUnk88da4c::FUN_008837e0(struct Matrix4* a, struct Vector3* b, float c)
{
	float basis[4][4] = {
		{ -1.0f, 3.0f, -3.0f, 1.0f },
		{ 3.0f, -6.0f, 3.0f, 0.0f },
		{ -3.0f, 0.0f, 3.0f, 0.0f },
		{ 1.0f, 4.0f, 1.0f, 0.0f }
	};
	struct Vector3 side;
	struct Vector3 front;
	struct Vector3 up;
	struct Vector3 position;
	struct Vector3 down;
	float t, u, t2, t3, d2, d3, d1;
	struct Vector3* p0;
	struct Vector3* p1;
	struct Vector3* p2;
	struct Vector3* p3;
	int i, j, n;
	int index[4];

	for (i = 0; i < 4; i++) {
		for (j = 0; j < 4; j++)
			basis[i][j] *= 1.0f / 6.0f;
	}
	n = unk0x14;
	t = n * c;
	index[1] = (int) t;
	index[0] = index[1] - 1;
	index[2] = index[1] + 1;
	index[3] = index[1] + 2;
	if (index[0] < 0)
		index[0] = 0;
	if (index[1] >= n)
		index[1] = n - 1;
	if (index[2] >= n)
		index[2] = n - 1;
	if (index[3] >= n)
		index[3] = n - 1;
	u = t - index[1];
	t2 = u * u;
	t3 = u * u * u;
	p0 = &unk0x18[index[0]];
	p1 = &unk0x18[index[1]];
	p2 = &unk0x18[index[2]];
	p3 = &unk0x18[index[3]];
	position.x = CURVE(x, t3, t2, u, 1.0f);
	position.y = CURVE(y, t3, t2, u, 1.0f);
	position.z = CURVE(z, t3, t2, u, 1.0f);
	d2 = 2.0f * u;
	d3 = 3.0f * u * u;
	d1 = 1.0f;
	front.x = CURVE(x, d3, d2, d1, 0.0f);
	front.y = CURVE(y, d3, d2, d1, 0.0f);
	front.z = CURVE(z, d3, d2, d1, 0.0f);
	FUN_00881810(&front);
	down.x = 0.0f;
	down.y = -1.0f;
	down.z = 0.0f;
	CrossProduct(&side, &front, &down);
	FUN_00881810(&side);
	CrossProduct(&up, &front, &side);
	FUN_00881810(&up);
	SetAxes(a, &side, &up, &front);
	COPY_VECTOR(*a, position);
	a->m[2][3] = 0.0f;
	a->m[1][3] = 0.0f;
	a->m[0][3] = 0.0f;
	a->w = 1.0f;
	d3 = 6.0f * u;
	d2 = 2.0f;
	b->x = CURVE(x, d3, d2, 0.0f, 0.0f);
	b->y = CURVE(y, d3, d2, 0.0f, 0.0f);
	b->z = CURVE(z, d3, d2, 0.0f, 0.0f);
	FUN_00881810(b);
}

// The position on a curve.
// Unproven: the inline function Sum, and the products written out as its arguments
// FUNCTION: ISLAND2 0x00883cc0
void cUnk88da4c::FUN_00883cc0(struct Vector3* a, float b)
{
	float basis[4][4] = {
		{ -1.0f, 3.0f, -3.0f, 1.0f },
		{ 3.0f, -6.0f, 3.0f, 0.0f },
		{ -3.0f, 0.0f, 3.0f, 0.0f },
		{ 1.0f, 4.0f, 1.0f, 0.0f }
	};
	float t, u, t2, t3;
	struct Vector3* p0;
	struct Vector3* p1;
	struct Vector3* p2;
	struct Vector3* p3;
	int i, j, n;
	int index[4];

	for (i = 0; i < 4; i++) {
		for (j = 0; j < 4; j++)
			basis[i][j] *= 1.0f / 6.0f;
	}
	n = unk0x14;
	t = n * b;
	index[1] = (int) t;
	index[0] = index[1] - 1;
	index[2] = index[1] + 1;
	index[3] = index[1] + 2;
	if (index[0] < 0)
		index[0] = 0;
	if (index[1] >= n)
		index[1] = n - 1;
	if (index[2] >= n)
		index[2] = n - 1;
	if (index[3] >= n)
		index[3] = n - 1;
	u = t - index[1];
	t2 = u * u;
	t3 = u * u * u;
	p0 = &unk0x18[index[0]];
	p1 = &unk0x18[index[1]];
	p2 = &unk0x18[index[2]];
	p3 = &unk0x18[index[3]];
	a->x = Sum(
		t3 * basis[0][0] + t2 * basis[1][0] + u * basis[2][0] + basis[3][0],
		t3 * basis[0][1] + t2 * basis[1][1] + u * basis[2][1] + basis[3][1],
		t3 * basis[0][2] + t2 * basis[1][2] + u * basis[2][2] + basis[3][2],
		t3 * basis[0][3] + t2 * basis[1][3] + u * basis[2][3] + basis[3][3],
		p0->x, p1->x, p2->x, p3->x);
	a->y = Sum(
		t3 * basis[0][0] + t2 * basis[1][0] + u * basis[2][0] + basis[3][0],
		t3 * basis[0][1] + t2 * basis[1][1] + u * basis[2][1] + basis[3][1],
		t3 * basis[0][2] + t2 * basis[1][2] + u * basis[2][2] + basis[3][2],
		t3 * basis[0][3] + t2 * basis[1][3] + u * basis[2][3] + basis[3][3],
		p0->y, p1->y, p2->y, p3->y);
	a->z = Sum(
		t3 * basis[0][0] + t2 * basis[1][0] + u * basis[2][0] + basis[3][0],
		t3 * basis[0][1] + t2 * basis[1][1] + u * basis[2][1] + basis[3][1],
		t3 * basis[0][2] + t2 * basis[1][2] + u * basis[2][2] + basis[3][2],
		t3 * basis[0][3] + t2 * basis[1][3] + u * basis[2][3] + basis[3][3],
		p0->z, p1->z, p2->z, p3->z);
}

// Sorts the points by their first coordinate.
// FUNCTION: ISLAND2 0x00883ed0
void cUnk88da78::FUN_00883ed0()
{
	struct Vector3 point;
	int swapped;
	int i;

	do {
		swapped = 0;
		for (i = 0; i < unk0x14 - 1; i++) {
			if (unk0x18[i].x > unk0x18[i + 1].x) {
				point = unk0x18[i];
				unk0x18[i] = unk0x18[i + 1];
				unk0x18[i + 1] = point;
				swapped = 1;
			}
		}
	} while (swapped);
}
