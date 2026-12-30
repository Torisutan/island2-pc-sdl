#include <string.h>

#include "F_CurveMgr.h"
#include "GSMS_MI.h"
#include "notset.h"
#include "SDMem2.h"
#include "Track.h"
#include "unk00401a20.h"
#include "unattributed/opt/c_hdrs/unk0042a870.h"
#include "unattributed/opt/c_hdrs/unk008825b0.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\GSMS\\c_src\\F_CurveMgr.cpp"

struct Vector3 g_unk0x00975160[4][2] = {
	{ { -1.0f, -1.0f, -1.0f }, { 1.0f, 1.0f, 1.0f } },
	{ { 1.0f, -1.0f, -1.0f }, { -1.0f, 1.0f, 1.0f } },
	{ { 1.0f, 1.0f, -1.0f }, { -1.0f, -1.0f, 1.0f } },
	{ { -1.0f, 1.0f, -1.0f }, { 1.0f, -1.0f, 1.0f } }
};
class cUnk881c20** g_unk0x05de212c;
int g_unk0x05de2130;

// FUNCTION: ISLAND2 0x00881c20
cUnk881c20::cUnk881c20(struct sUnk00881c20* a)
{
	switch (a->unk0x0c) {
	case 0:
		unk0x24 = new (FILE_NAME, 21) cUnk88da4c(a->unk0x04, a->unk0x08, a->unk0x00);
		break;
	case 1:
		unk0x24 = new (FILE_NAME, 24) cUnk88da58(a->unk0x04, a->unk0x08, a->unk0x00);
		break;
	}
}

// FUNCTION: ISLAND2 0x00881cf0
int cUnk881c20::FUN_00881cf0()
{
	return unk0x24->unk0x20;
}

// Changes the kind of curve.
// FUNCTION: ISLAND2 0x00881d00
void cUnk881c20::FUN_00881d00(int a)
{
	struct Vector3* points;
	int n;

	n = unk0x24->FUN_008840f0(&points);
	if (unk0x24->unk0x20 != a) {
		delete unk0x24;
		switch (a) {
		case 0:
			unk0x24 = new (FILE_NAME, 44) cUnk88da4c(n, points, 0);
			break;
		case 1:
			unk0x24 = new (FILE_NAME, 47) cUnk88da58(n, points, 0);
			break;
		}
		unk0x24->unk0x20 = a;
	}
}

// FUNCTION: ISLAND2 0x00881e00
cUnk881c20::~cUnk881c20()
{
	delete unk0x24;
}

// Makes a curve and returns its number.
// FUNCTION: ISLAND2 0x00881e20
int FUN_00881e20(struct Vector3* a, int b, int c, int d)
{
	struct sUnk00881c20 info;
	class cUnk881c20** curves;
	int i;

	info.unk0x04 = b;
	info.unk0x08 = a;
	info.unk0x0c = c;
	info.unk0x00 = d;
	if (!g_unk0x05de212c) {
		g_unk0x05de212c = (class cUnk881c20**) FUN_0041c028(sizeof(class cUnk881c20*), 1, FILE_NAME, 67);
		g_unk0x05de2130 = 0;
		g_unk0x05de212c[g_unk0x05de2130] = new (FILE_NAME, 69) cUnk881c20(&info);
		return g_unk0x05de2130++;
	}
	for (i = 0; i < g_unk0x05de2130; i++) {
		if (!g_unk0x05de212c[i]) {
			g_unk0x05de212c[i] = new (FILE_NAME, 75) cUnk881c20(&info);
			return i;
		}
	}
	curves = (class cUnk881c20**) FUN_0041c028((g_unk0x05de2130 + 1) * sizeof(class cUnk881c20*), 1, FILE_NAME, 80);
	memcpy(curves, g_unk0x05de212c, g_unk0x05de2130 * sizeof(class cUnk881c20*));
	FUN_0041c050(g_unk0x05de212c);
	g_unk0x05de212c = curves;
	g_unk0x05de212c[g_unk0x05de2130] = new (FILE_NAME, 86) cUnk881c20(&info);
	return g_unk0x05de2130++;
}

// Makes a curve from the positions of an animation.
// FUNCTION: ISLAND2 0x00881fc0
int FUN_00881fc0(const char* name)
{
	struct sUnk00425c70* animation;
	struct Vector3* points;
	int curve;
	int n;
	int i;

	animation = FUN_00425c70(name);
	if (!animation)
		return NOT_SET;
	n = animation->unk0x04;
	points = (struct Vector3*) FUN_0041c028(n * sizeof(struct Vector3), 1, FILE_NAME, 105);
	for (i = 0; i < n; i++) {
		points[i].x = animation->unk0x00[i].x;
		points[i].y = animation->unk0x00[i].y;
		points[i].z = animation->unk0x00[i].z;
	}
	curve = FUN_00881e20(points, n, 0, 1);
	FUN_00425c50(animation);
	FUN_0041c050(points);
	return curve;
}

// FUNCTION: ISLAND2 0x00882050
void FUN_00882050()
{
	int i;

	if (g_unk0x05de2130) {
		for (i = 0; i < g_unk0x05de2130; i++) {
			if (g_unk0x05de212c[i]) {
				delete g_unk0x05de212c[i];
				g_unk0x05de212c[i] = NULL;
			}
		}
		FUN_0041c050(g_unk0x05de212c);
		g_unk0x05de212c = NULL;
		g_unk0x05de2130 = 0;
	}
}

// FUNCTION: ISLAND2 0x008820c0
void FUN_008820c0(int a)
{
	int i;
	int empty = 1;

	delete g_unk0x05de212c[a];
	g_unk0x05de212c[a] = NULL;
	for (i = 0; i < g_unk0x05de2130; i++) {
		if (g_unk0x05de212c[i])
			empty = 0;
	}
	if (empty == 1) {
		FUN_0041c050(g_unk0x05de212c);
		g_unk0x05de212c = NULL;
		g_unk0x05de2130 = 0;
	}
}

// FUNCTION: ISLAND2 0x00882140
void FUN_00882140(int a, float b, struct Matrix4* c)
{
	class cUnk881c20* curve = g_unk0x05de212c[a];

	curve->unk0x24->FUN_008833e0(c, b);
}

// FUNCTION: ISLAND2 0x00882160
void FUN_00882160(int a, float b, struct Vector3* c, struct Matrix4* d, int e)
{
	class cUnk881c20* curve = g_unk0x05de212c[a];

	switch (e) {
	case 0:
		curve->unk0x24->FUN_00883cc0(c, b);
		break;
	case 1:
		curve->unk0x24->FUN_008833e0(d, b);
		break;
	case 2:
		curve->unk0x24->FUN_008837e0(d, c, b);
		break;
	}
}

// FUNCTION: ISLAND2 0x008821c0
int FUN_008821c0(int a)
{
	return g_unk0x05de212c[a]->unk0x24->unk0x14;
}

// Draws a curve and its points.
// FUNCTION: ISLAND2 0x008821e0
void FUN_008821e0(int a, int b)
{
	class cUnk881c20* curve = g_unk0x05de212c[a];
	struct Matrix4 matrix;
	struct Vector3 from;
	struct Vector3 to;
	struct Vector3 point;
	float time;
	int i;
	int j;

	FUN_00882140(a, 0.0f, &matrix);
	COPY_VECTOR(from, matrix);
	for (time = 0.02f; time < 1.0f; time += 0.002f) {
		FUN_00882140(a, time, &matrix);
		COPY_VECTOR(to, matrix);
		FUN_0042b1e0(&from, &to, b, b);
		from = to;
	}
	for (i = 0; i < curve->unk0x24->unk0x14; i++) {
		point = curve->unk0x24->unk0x18[i];
		for (j = 0; j < 4; j++) {
			from = point;
			to = point;
			from.x += g_unk0x00975160[j][0].x;
			from.y += g_unk0x00975160[j][0].y;
			from.z += g_unk0x00975160[j][0].z;
			to.x += g_unk0x00975160[j][1].x;
			to.y += g_unk0x00975160[j][1].y;
			to.z += g_unk0x00975160[j][1].z;
			FUN_0042b1e0(&from, &to, b, b);
		}
	}
}

// FUNCTION: ISLAND2 0x00882390
void FUN_00882390(int a)
{
	g_unk0x05de212c[a]->unk0x24->FUN_00883f70();
}

// FUNCTION: ISLAND2 0x008823b0
float FUN_008823b0(struct Vector3* a, int b)
{
	class cUnk881c20* curve = g_unk0x05de212c[b];

	return curve->unk0x24->FUN_00884240(a);
}

// FUNCTION: ISLAND2 0x008823d0
unsigned char FUN_008823d0(int a, struct Vector3* b)
{
	class cUnk881c20* curve = g_unk0x05de212c[a];

	curve->unk0x24->FUN_00884240(b);
	return curve->unk0x24->unk0x24;
}

// Whether a position lies before the start of a curve.
// FUNCTION: ISLAND2 0x00882400
int FUN_00882400(int a, struct Vector3* b)
{
	class cUnk881c20* curve = g_unk0x05de212c[a];

	if (curve->unk0x24->unk0x04[0].unk0x00.x * b->x + curve->unk0x24->unk0x04[0].unk0x00.y * b->y + curve->unk0x24->unk0x04[0].unk0x00.z * b->z - curve->unk0x24->unk0x04[0].unk0x0c > 0.0f)
		return 1;
	return 0;
}

// FUNCTION: ISLAND2 0x00882450
int FUN_00882450()
{
	return g_unk0x05de212c[g_unk0x05de2138]->unk0x24->unk0x28;
}
