#include <string.h>

#include "SDMem2.h"
#include "SplineBase.h"
#include "unk00401a20.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\GSMS\\c_src\\SplineBase.cpp"

// Makes a plane for each point, across the curve.
// FUNCTION: ISLAND2 0x00883f70
void cUnk88da78::FUN_00883f70()
{
	struct Matrix4 matrix;
	struct Vector3 normal;
	int i;

	unk0x04 = (struct sUnk00883f70*) FUN_0041c028(unk0x08 * sizeof(struct sUnk00883f70), 1, FILE_NAME, 24);
	for (i = 0; i < unk0x08; i++) {
		FUN_008833e0(&matrix, (float) i / unk0x08);
		COPY_ROW(normal, matrix, 2);
		unk0x04[i].unk0x00.x = normal.x;
		unk0x04[i].unk0x00.y = normal.y;
		unk0x04[i].unk0x00.z = normal.z;
		// In the order of the machine code, on which the last digit depends.
		unk0x04[i].unk0x0c = (normal.z * unk0x18[i].z + normal.y * unk0x18[i].y) + normal.x * unk0x18[i].x;
	}
}

// FUNCTION: ISLAND2 0x00884030
cUnk88da78::cUnk88da78(int a, struct Vector3* b, int c, int d)
{
	unk0x20 = d;
	unk0x0c = 0;
	unk0x10 = 0;
	unk0x24 = 0;
	unk0x14 = a;
	unk0x08 = a;
	unk0x04 = NULL;
	if (a) {
		if (c) {
			unk0x10 = 1;
			unk0x18 = (struct Vector3*) FUN_0041c028(a * sizeof(struct Vector3), 1, FILE_NAME, 44);
			memcpy(unk0x18, b, a * sizeof(struct Vector3));
		} else {
			unk0x18 = b;
		}
	}
}

// FUNCTION: ISLAND2 0x008840c0
cUnk88da78::~cUnk88da78()
{
	if (unk0x10)
		FUN_0041c050(unk0x18);
	if (unk0x04)
		FUN_0041c050(unk0x04);
}

// Copies the points.
// FUNCTION: ISLAND2 0x008840f0
int cUnk88da78::FUN_008840f0(struct Vector3** a)
{
	if (!unk0x14) {
		*a = NULL;
		return 0;
	}
	*a = (struct Vector3*) FUN_0041c028(unk0x14 * sizeof(struct Vector3), 1, FILE_NAME, 66);
	memcpy(*a, unk0x18, unk0x14 * sizeof(struct Vector3));
	return unk0x14;
}

// Adds points.
// FUNCTION: ISLAND2 0x00884150
void cUnk88da78::FUN_00884150(int a, struct Vector3* b, int c)
{
	if (!unk0x18) {
		unk0x18 = b;
		return;
	}
	unk0x18 = (struct Vector3*) FUN_0041c0b0(unk0x18, (a + unk0x14) * sizeof(struct Vector3), 1, FILE_NAME, 75);
	memcpy(&unk0x18[unk0x14], b, a * sizeof(struct Vector3));
	unk0x14 += a;
	if (c)
		FUN_00883ed0();
}

// Removes a point.
// FUNCTION: ISLAND2 0x008841d0
void cUnk88da78::FUN_008841d0(int a)
{
	int i;

	for (i = a; i < unk0x14 - 1; i++)
		unk0x18[i] = unk0x18[i + 1];
	unk0x18 = (struct Vector3*) FUN_0041c0b0(unk0x18, unk0x14 * sizeof(struct Vector3) - 1, 1, FILE_NAME, 89);
	unk0x14--;
}

#define PLANE_DISTANCE(plane, v) ((((plane).unk0x00.y * (v)->y + (plane).unk0x00.z * (v)->z) + (plane).unk0x00.x * (v)->x) - (plane).unk0x0c)

// Returns where on the curve, from 0 to 1, a position is.
// FUNCTION: ISLAND2 0x00884240
float cUnk88da78::FUN_00884240(struct Vector3* a)
{
	float nearest = 100000000.0f;
	float second = 100000000.0f;
	float distance;
	float from;
	float to;
	float x;
	float y;
	float z;
	int i;
	int n = unk0x08;

	for (i = 0; i < n; i++) {
		x = unk0x18[i].x - a->x;
		y = unk0x18[i].y - a->y;
		z = unk0x18[i].z - a->z;
		distance = (z * z + y * y) + x * x;
		if (distance < nearest) {
			second = nearest;
			nearest = distance;
			unk0x2c = unk0x28;
			unk0x28 = i;
		} else if (distance < second) {
			second = distance;
			unk0x2c = i;
		}
	}
	if (unk0x28 > unk0x2c) {
		i = unk0x28;
		unk0x28 = unk0x2c;
		unk0x2c = i;
	}
	if (unk0x2c != unk0x28 + 1)
		unk0x2c = unk0x28 + 1;
	from = PLANE_DISTANCE(unk0x04[unk0x28], a);
	to = PLANE_DISTANCE(unk0x04[unk0x2c], a);
	to *= -1.0f;
	unk0x24 = unk0x2c > n - 4;
	unk0x1c = (from / (from + to) + unk0x28) / n;
	return unk0x1c;
}
