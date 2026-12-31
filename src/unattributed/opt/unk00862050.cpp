// Lies next to ms\Graphics\c_src\Faces.c or ms\Graphics\c_src\Carve.c. Can hold parts of that, or files without a name.
#include <math.h>
#include <stdio.h>
#include <windows.h>
#include <d3d.h>

#include "Platform.h"
#include "assembly.h"
#include "Lights.h"
#include "Material2.h"
#include "ModelIni.h"
#include "GSMS_MI.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "TextureManager.h"
#include "debugbreak.h"
#include "unk0040a640.h"
#include "unk0040e1c0.h"
#include "unk0040f790.h"
#include "unk0042b6c0.h"
#include "unk00862050.h"
#include "unset.h"

struct Matrix4 g_unk0x00970118 = {{{{1.0f, 0, 0, 0}, {0, 1.0f, 0, 0}, {0, 0, 1.0f, 0}, {0, 0, 0, 1.0f}}}};
int g_unk0x00970158 = 1;
float g_unk0x0097015c = 0.6f;
float g_unk0x00970160 = 0.6f;
unsigned short g_unk0x00970164[9] = {0, 2, 1, 0, 3, 2, 0, 4, 3};
struct sUnk00970178 g_unk0x00970178 = {{0, 1.0f, 0}, 0};
struct sUnk00970178 g_unk0x00970188 = {{0, -1.0f, 0}, 0};

int g_unk0x05d51b78;
int g_unk0x05d51b7c;
int g_unk0x05d51b80[4];
int g_unk0x05d51b90[4];
int g_unk0x05d51ba0;
float g_unk0x05d51ba4;
float g_unk0x05d51ba8;
float g_unk0x05d51bac;
float g_unk0x05d51bb0;
int g_unk0x05d51bb4;

// FUNCTION: ISLAND2 0x00862050
void cUnk88d95c::FUN_00862050(int a)
{
	unsigned int i;

	unk0x04 = a;
	for (i = 0; i < unk0x0c; i++)
		((class cUnk8620c0*) unk0x08[i].unk0x00)->FUN_008620c0(unk0x08[i].unk0x04, g_unk0x00970060[a].unk0x00, g_unk0x00970060[a].unk0x04);
}

// FUNCTION: ISLAND2 0x008620a0
cUnk88d95c::~cUnk88d95c()
{
	delete[] unk0x08;
}

// Moves the first texture coordinates of a part away from the second.
// FUNCTION: ISLAND2 0x008620c0
void cUnk8620c0::FUN_008620c0(int a, float b, float c)
{
	int u = UNSET_INT, v = UNSET_INT, u2 = UNSET_INT, v2 = UNSET_INT, size = UNSET_INT;
	int i;
	char* vertices;
	char* vertex;
	float value;

	if (unk0x0c->unk0x08 == (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2)) {
		u = 16;
		v = 20;
		u2 = 24;
		v2 = 28;
		size = 32;
	}
	else if (unk0x0c->unk0x08 == (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2)) {
		u = 20;
		v = 24;
		u2 = 28;
		v2 = 32;
		size = 36;
	}
	vertices = (char*) unk0x0c->FUN_0040f8a0(DDLOCK_WRITEONLY);
	for (i = unk0x28[a].unk0x08; i < unk0x28[a].unk0x08 + unk0x28[a].unk0x0c; i++) {
		vertex = vertices + i * size;
		READ_NUMBER(value, vertex, u2)
		value += b;
		WRITE_NUMBER(vertex, u, value)
		READ_NUMBER(value, vertex, v2)
		value += c;
		WRITE_NUMBER(vertex, v, value)
	}
	unk0x0c->FUN_0040f8d0();
}

// Makes the first texture coordinates of a part from the second by a scale.
// FUNCTION: ISLAND2 0x008621d0
void cUnk8620c0::FUN_008621d0(int a, float b, float c)
{
	int u = UNSET_INT, v = UNSET_INT, u2 = UNSET_INT, v2 = UNSET_INT, size = UNSET_INT;
	int i;
	char* vertices;
	char* vertex;
	float value;

	if (unk0x0c->unk0x08 == (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2)) {
		u = 16;
		v = 20;
		u2 = 24;
		v2 = 28;
		size = 32;
	}
	else if (unk0x0c->unk0x08 == (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2)) {
		u = 20;
		v = 24;
		u2 = 28;
		v2 = 32;
		size = 36;
	}
	vertices = (char*) unk0x0c->FUN_0040f8a0(DDLOCK_WRITEONLY);
	for (i = unk0x28[a].unk0x08; i < unk0x28[a].unk0x08 + unk0x28[a].unk0x0c; i++) {
		vertex = vertices + i * size;
		READ_NUMBER(value, vertex, u2)
		value *= b;
		WRITE_NUMBER(vertex, u, value)
		READ_NUMBER(value, vertex, v2)
		value = (value - 1.0f) * c + 1.0f;
		WRITE_NUMBER(vertex, v, value)
	}
	unk0x0c->FUN_0040f8d0();
}

// FUNCTION: ISLAND2 0x008622f0
cUnk88d968::cUnk88d968(struct sUnk00425a90* a, int* b) : cUnk88d95c(a, b)
{
	unsigned int i;

	for (i = 0; i < unk0x0c; i++) {
		((class cUnk8620c0*) unk0x08[i].unk0x00)->FUN_008621d0(unk0x08[i].unk0x04, 4.0f, 4.0f);
		FUN_0042b770(unk0x10, i, unk0x08[i].unk0x04, 2, 0);
	}
}

// SYNTHETIC: ISLAND2 0x00862390
// cUnk88d968::`scalar deleting destructor'

// FUNCTION: ISLAND2 0x008623b0
void cUnk88d968::FUN_00861fb0(struct sUnk00425a90* a, int* b)
{
	unsigned int i;

	cUnk88d95c::FUN_00861fb0(a, b);
	for (i = 0; i < unk0x0c; i++) {
		if (b)
			((class cUnk8620c0*) unk0x08[i].unk0x00)->FUN_008621d0(unk0x08[i].unk0x04, 4.0f, 4.0f);
		FUN_0042b770(unk0x10, i, unk0x08[i].unk0x04, 2, 0);
	}
}

// FUNCTION: ISLAND2 0x00862420
cUnk88d968::~cUnk88d968()
{
}

// FUNCTION: ISLAND2 0x00862430
void cUnk88d968::FUN_00862050(int a)
{
	unsigned int i;

	unk0x04 = a;
	for (i = 0; i < unk0x0c; i++)
		FUN_0042b770(unk0x10, i, unk0x08[i].unk0x04, 2, a);
}

// FUNCTION: ISLAND2 0x00862470
float FUN_00862470()
{
	struct Matrix4 m;
	struct Vector3 out;
	struct Vector3 pos;
	struct Vector3 end;
	struct Vector3 dir;
	float w;

	FUN_00411090(&m);
	FUN_00410e00(&g_unk0x00970118);
	pos.x = g_unk0x00979458.x;
	pos.y = g_unk0x00979458.y;
	pos.z = g_unk0x00979458.z;
	dir.x = m.m[0][2];
	dir.y = 0;
	dir.z = m.m[2][2];
	FUN_0040fd40(&dir);
	dir.x *= 900.0f;
	dir.y *= 900.0f;
	dir.z *= 900.0f;
	end.x = pos.x + dir.x;
	end.y = pos.y + dir.y;
	end.z = pos.z + dir.z;
	end.y -= 10.0f;
	if (FUN_004112e0(&out, &end, &w))
		return out.y;
	return -1.0f;
}

#define CROSS(a, b, c) \
	(a).x = ((b).y * (c).z) - ((b).z * (c).y); \
	(a).y = ((b).z * (c).x) - ((b).x * (c).z); \
	(a).z = ((b).x * (c).y) - ((b).y * (c).x)
#define SCALE(a, b) \
	(a).x *= (b); \
	(a).y *= (b); \
	(a).z *= (b)
#define ADD(a, b, c) \
	(a).x = (b).x + (c).x; \
	(a).y = (b).y + (c).y; \
	(a).z = (b).z + (c).z
#define SUBTRACT(a, b, c) \
	(a).x = (b).x - (c).x; \
	(a).y = (b).y - (c).y; \
	(a).z = (b).z - (c).z

// Unproven: the upper corners as copies to which the middle is added.
// FUNCTION: ISLAND2 0x00862550
int FUN_00862550(struct Vector3* a)
{
	struct Matrix4 m;
	struct Vector3 middle;
	struct Vector3 up;
	struct Vector3 dir;
	struct Vector3 right;
	float x, y, z;
	float x2, y2, z2;

	FUN_00411090(&m);
	dir.x = m.m[0][2] * 0.8f;
	dir.y = m.m[1][2] * 0.8f;
	dir.z = m.m[2][2] * 0.8f;
	CROSS(right, g_unk0x009793c8, dir);
	FUN_0040fd40(&right);
	CROSS(up, right, dir);
	FUN_0040fd40(&up);
	SCALE(dir, 10.0f);
	SCALE(right, 10.0f);
	SCALE(up, 10.0f);
	ADD(middle, g_unk0x00979458, dir);
	// Not in the original: the sea and the sky go on at the sides of a wide picture.
	SCALE(right, g_unk0x0097015c * PlatformStretch(g_unk0x00976738));
	SCALE(up, g_unk0x00970160);
	x = up.x;
	y = up.y;
	z = up.z;
	x += middle.x;
	y += middle.y;
	z += middle.z;
	a[0].x = x - right.x;
	a[0].y = y - right.y;
	a[0].z = z - right.z;
	a[1].x = x + right.x;
	a[1].y = y + right.y;
	a[1].z = z + right.z;
	x2 = middle.x - up.x;
	y2 = middle.y - up.y;
	z2 = middle.z - up.z;
	a[2].x = x2 + right.x;
	a[2].y = y2 + right.y;
	a[2].z = z2 + right.z;
	a[3].x = x2 - right.x;
	a[3].y = y2 - right.y;
	a[3].z = z2 - right.z;
	return 4;
}

#define DOT(a, b) (((a).x * (b).x) + ((a).y * (b).y) + ((a).z * (b).z))

// FUNCTION: ISLAND2 0x008627f0
void FUN_008627f0(struct Vector3* a, struct Vector3* b, struct Vector3* c, struct sUnk00970178* d)
{
	float from = DOT(*b, d->unk0x00) - d->unk0x0c;
	float to = DOT(*c, d->unk0x00) - d->unk0x0c;
	float part;

	if (from == to)
		DEBUG_BREAK();
	part = from / (from - to);
	a->x = (c->x - b->x) * part + b->x;
	a->y = (c->y - b->y) * part + b->y;
	a->z = (c->z - b->z) * part + b->z;
}

// FUNCTION: ISLAND2 0x00862880
void FUN_00862880(struct Vector3* a, struct Vector3* b, struct Vector3* c, struct Vector3* d)
{
	FILE* fp = PlatformOpen("c:\\Debug.obj", "wt");
	int i;

	fprintf(fp, "v %f %f %f\n", a->x, a->y, a->z);
	fprintf(fp, "\n");
	for (i = 0; i < 4; i++)
		fprintf(fp, "v %f %f %f\n", b[i].x, b[i].y, b[i].z);
	fprintf(fp, "\n");
	for (i = 0; i < 4; i++)
		fprintf(fp, "v %f %f %f\n", c[i].x, c[i].y, c[i].z);
	fprintf(fp, "\n");
	for (i = 0; i < 2; i++)
		fprintf(fp, "v %f %f %f\n", d[i].x, d[i].y, d[i].z);
	fprintf(fp, "\n");
	fprintf(fp, "\n");
	fprintf(fp, "f 1 2 3\n");
	fprintf(fp, "f 6 7 8 9\n");
	fclose(fp);
}

// FUNCTION: ISLAND2 0x008629d0
void FUN_008629d0(struct Vector3* a, struct Vector3* b, struct Vector3* c, float d)
{
	float part = (b->y - d) / (b->y - c->y);

	a->x = b->x - (b->x - c->x) * part;
	a->z = b->z - (b->z - c->z) * part;
	a->y = d;
}

// FUNCTION: ISLAND2 0x00862a10
int FUN_00862a10(struct Vector3* a, struct Vector3* b, struct Vector3* c, int d)
{
	struct Vector3* next = b;
	struct Vector3* p;
	int count = 0;
	int i;

	for (i = 0; i < d; i++) {
		p = next;
		if (i == 3)
			next = b;
		else
			next = &b[i + 1];
		if (p->y < a->y) {
			c[count] = *p;
			count++;
			if (next->y > a->y) {
				FUN_008629d0(&c[count], p, next, a->y);
				count++;
			}
		}
		else if (next->y < a->y) {
			FUN_008629d0(&c[count], p, next, a->y);
			count++;
		}
	}
	if (count < 3)
		return 0;
	return count;
}

// FUNCTION: ISLAND2 0x00862b00
int FUN_00862b00(struct Vector3* a, struct Vector3* b, struct Vector3* c, int* d)
{
	struct Vector3* next = b;
	struct Vector3* p;
	int count = 0;
	int i;

	for (i = 0; i < 4; i++) {
		p = next;
		if (i == 3)
			next = b;
		else
			next = &b[i + 1];
		if (p->y > a->y) {
			c[count] = *p;
			count++;
			if (next->y < a->y) {
				FUN_008629d0(&c[count], p, next, a->y);
				d[count] = 1;
				count++;
			}
		}
		else if (next->y > a->y) {
			FUN_008629d0(&c[count], p, next, a->y);
			d[count] = 1;
			count++;
		}
	}
	return count < 3 ? 0 : count;
}

// FUNCTION: ISLAND2 0x00862c10
void FUN_00862c10()
{
	struct Matrix4 m;

	FUN_0040fe60(&m, g_unk0x008929a8, 0.75f, g_unk0x008929ac, g_unk0x008929b0);
	FUN_0040a8f0(g_unk0x00976078->SetTransform(D3DTRANSFORMSTATE_PROJECTION, (LPD3DMATRIX) &m));
}

#define NUM_CORNERS 5
#define NUM_LIGHTS 32
#define SEA_COLOR 0xcfffffff

// A vertex with a colour.
struct sUnk00862c60 {
	float unk0x00;			// position
	float unk0x04;
	float unk0x08;
	int unk0x0c;			// colour
};

// FUNCTION: ISLAND2 0x00862c60
void FUN_00862c60(float a)
{
	struct Vector3 pos;
	struct Vector3 light;
	struct Vector3 way;
	int old = UNSET_INT;
	float range;
	int cut[NUM_CORNERS];
	struct sUnk00970178 floor;
	struct sUnk00970178 ceiling;
	float depth;
	int colors[NUM_CORNERS];
	struct Vector3 screen;
	struct Vector3 clipped[NUM_CORNERS];
	struct Vector3 hit[NUM_CORNERS];
	struct Vector3 corners[4];
	struct sUnk00862c60 sky[NUM_CORNERS];
	int lights[NUM_LIGHTS];
	struct sUnk00863440 sea[NUM_CORNERS];
	int count;
	int i;

	if (g_unk0x00979c98)
		return;
	floor.unk0x00.x = 0;
	floor.unk0x00.y = 1.0f;
	floor.unk0x00.z = 0;
	ceiling.unk0x00.x = 0;
	ceiling.unk0x00.y = -1.0f;
	ceiling.unk0x00.z = 0;
	pos = g_unk0x00979458;
	range = g_unk0x008929b0;
	floor.unk0x0c = a;
	ceiling.unk0x0c = 200.0f;
	g_unk0x008929b0 = 2000.0f;
	FUN_00862c10();
	FUN_00410e00(&g_unk0x00970118);
	if (g_unk0x00970158) {
		old = FUN_0040a6a0();
		FUN_0040a640(0);
	}
	FUN_0040e260(g_unk0x05d51ba0);
	for (i = 0; i < g_unk0x05d51bc4; i++) {
		lights[i] = FUN_008676a0(i);
		FUN_00867680(i, 0);
	}
	FUN_00862550(corners);
	if (g_unk0x05d51b7c) {
		pos.y = g_unk0x00979458.y - 0.0001f;
		count = FUN_00862a10(&pos, corners, clipped, 4);
		if (count) {
			for (i = 0; i < count; i++)
				FUN_008627f0(&hit[i], &clipped[i], &g_unk0x00979458, &floor);
			for (i = 0; i < count; i++) {
				sea[i].unk0x00 = hit[i].x;
				sea[i].unk0x04 = hit[i].y;
				sea[i].unk0x08 = hit[i].z;
				sea[i].unk0x0c = SEA_COLOR;
				sea[i].unk0x10 = hit[i].x * 0.01f;
				sea[i].unk0x14 = hit[i].z * 0.01f;
				sea[i].unk0x18 = hit[i].x * 0.01f;
				sea[i].unk0x1c = hit[i].z * 0.01f;
				sea[i].unk0x10 += (float) (sin(g_unk0x05d51ba4) * 0.2f);
				sea[i].unk0x14 += (float) (cos(g_unk0x05d51ba8) * 0.15f);
				FUN_004111d0(&screen, &hit[i], &depth);
			}
			g_unk0x0097a0f8.FUN_0040def0(0, g_unk0x05d51b90[0]);
			g_unk0x0097a0f8.FUN_0040def0(1, g_unk0x05d51b90[0]);
			FUN_00407ba0(16);
			FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2, sea, count, g_unk0x00970164, count * 3 - 6, D3DDP_WAIT));
			g_unk0x0097a0f8.FUN_0040ddb0(0);
			g_unk0x0097a0f8.FUN_0040ddb0(1);
			g_unk0x05d51ba4 += 0.01f;
			g_unk0x05d51ba8 += 0.01f;
		}
	}
	pos.y = g_unk0x00979458.y + 0.01f;
	cut[0] = 0;
	cut[1] = 0;
	cut[2] = 0;
	cut[3] = 0;
	cut[4] = 0;
	count = FUN_00862b00(&pos, corners, clipped, cut);
	if (count) {
		light.x = g_unk0x009793b8.x - g_unk0x00979458.x;
		light.y = 0;
		light.z = g_unk0x009793b8.z - g_unk0x00979458.z;
		FUN_0040fd40(&light);
		for (i = 0; i < count; i++)
			FUN_008627f0(&hit[i], &clipped[i], &g_unk0x00979458, &ceiling);
		for (i = 0; i < count; i++) {
			if (cut[i]) {
				colors[i] = 0xff00ffff;
			}
			else {
				float dot;

				way.x = clipped[i].x - g_unk0x00979458.x;
				way.y = clipped[i].y - g_unk0x00979458.y;
				way.z = clipped[i].z - g_unk0x00979458.z;
				FUN_0040fd40(&way);
				dot = DOT(way, light);
				colors[i] = (int) (dot * dot * 255.0f) << 8 | 0xff0000ff;
			}
		}
		for (i = 0; i < count; i++) {
			sky[i].unk0x00 = hit[i].x;
			sky[i].unk0x04 = hit[i].y;
			sky[i].unk0x08 = hit[i].z;
			sky[i].unk0x0c = colors[i];
		}
		g_unk0x0097a0f8.FUN_0040ddb0(0);
		g_unk0x0097a0f8.FUN_0040ddb0(1);
		FUN_00407ba0(29);
		FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, D3DFVF_XYZ | D3DFVF_DIFFUSE, sky, count, g_unk0x00970164, count * 3 - 6, D3DDP_WAIT));
	}
	for (i = 0; i < g_unk0x05d51bc4; i++)
		FUN_00867680(i, lights[i]);
	if (g_unk0x00970158)
		FUN_0040a640(old);
	g_unk0x008929b0 = range;
	FUN_00862c10();
}

// FUNCTION: ISLAND2 0x00863150
void FUN_00863150(int a, int b, int c)
{
	int i;

	g_unk0x05d51ba0 = c;
	for (i = 0; i < a; i++)
		g_unk0x05d51b80[i] = i;
	for (i = 0; i < b; i++)
		g_unk0x05d51b90[i] = a + i;
	g_unk0x05d51b78 = b;
	g_unk0x05d51b7c = a;
}

#define MAX_CORNERS 25

// FUNCTION: ISLAND2 0x008631b0
void FUN_008631b0(float a, float b)
{
	int old = UNSET_INT;
	struct Vector3 pos;
	float depth;
	struct Vector3 screen;
	struct Vector3 corners[20];
	int lights[NUM_LIGHTS];
	struct Vector3 clipped[MAX_CORNERS];
	struct Vector3 hit[MAX_CORNERS];
	struct sUnk00863440 sea[MAX_CORNERS];
	int count;
	int i;

	if (g_unk0x00979c98)
		return;
	pos = g_unk0x00979458;
	if (g_unk0x00970158) {
		old = FUN_0040a6a0();
		FUN_0040a640(0);
	}
	g_unk0x00970178.unk0x0c = a;
	g_unk0x00970188.unk0x0c = b;
	FUN_00410e00(&g_unk0x00970118);
	FUN_0040e260(g_unk0x05d51ba0);
	for (i = 0; i < g_unk0x05d51bc4; i++) {
		lights[i] = FUN_008676a0(i);
		FUN_00867680(i, 0);
	}
	count = FUN_00862550(corners);
	if (g_unk0x05d51b7c) {
		pos.y = g_unk0x00979458.y - 0.0001f;
		count = FUN_00862a10(&pos, corners, clipped, count);
		if (count) {
			for (i = 0; i < count; i++)
				FUN_008627f0(&hit[i], &clipped[i], &g_unk0x00979458, &g_unk0x00970178);
			for (i = 0; i < count; i++) {
				sea[i].unk0x00 = hit[i].x;
				sea[i].unk0x04 = hit[i].y;
				sea[i].unk0x08 = hit[i].z;
				sea[i].unk0x0c = SEA_COLOR;
				sea[i].unk0x10 = hit[i].x * 0.01f;
				sea[i].unk0x14 = hit[i].z * 0.01f;
				sea[i].unk0x18 = hit[i].x * 0.01f;
				sea[i].unk0x1c = hit[i].z * 0.01f;
				sea[i].unk0x10 += (float) (sin(g_unk0x05d51bac) * 0.2f);
				sea[i].unk0x14 += (float) (cos(g_unk0x05d51bb0) * 0.15f);
				FUN_004111d0(&screen, &hit[i], &depth);
			}
			g_unk0x0097a0f8.FUN_0040def0(0, g_unk0x05d51b90[0]);
			g_unk0x0097a0f8.FUN_0040def0(1, g_unk0x05d51b90[0]);
			FUN_00407ba0(16);
			FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2, sea, count, g_unk0x00970164, count * 3 - 6, D3DDP_WAIT));
			g_unk0x0097a0f8.FUN_0040ddb0(0);
			g_unk0x0097a0f8.FUN_0040ddb0(1);
			g_unk0x05d51bac += 0.01f;
			g_unk0x05d51bb0 += 0.01f;
		}
	}
	if (g_unk0x00970158)
		FUN_0040a640(old);
}

// FUNCTION: ISLAND2 0x00863440
void FUN_00863440(struct Vector3* a, struct Vector3* b, int c, int d)
{
	struct sUnk00863440 vertices[4] = {};
	int old = FUN_0040a6a0();
	int i;

	FUN_0040e260(d);
	g_unk0x0097a0f8.FUN_0040def0(0, c);
	FUN_0040a640(0);
	for (i = 0; i < 4; i++) {
		// The original copies as much for every corner, and so reads behind the fourth.
		memcpy(&vertices[i], &b[i], i < 2 ? sizeof(vertices[i]) : (4 - i) * sizeof(b[i]));
		vertices[i].unk0x10 = a[i].x * 0.005f;
		vertices[i].unk0x14 = a[i].y * 0.005f;
		vertices[i].unk0x0c = -1;
	}
	FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2, vertices, 4, g_unk0x00970164, 6, D3DDP_WAIT));
	FUN_0040a640(old);
}

// FUNCTION: ISLAND2 0x00863510
void FUN_00863510(int a)
{
	g_unk0x00970158 = a;
}

// FUNCTION: ISLAND2 0x00863520
int FUN_00863520()
{
	return g_unk0x00970158;
}

#define BETWEEN(a, b, part) (((b) - (a)) * (part) + (a))

// FUNCTION: ISLAND2 0x00863530
void FUN_00863530(struct sUnk00863530* a, struct sUnk00863530* b, float c, struct sUnk00863530* d)
{
	d->unk0x00.x = BETWEEN(a->unk0x00.x, b->unk0x00.x, c);
	d->unk0x00.y = BETWEEN(a->unk0x00.y, b->unk0x00.y, c);
	d->unk0x00.z = BETWEEN(a->unk0x00.z, b->unk0x00.z, c);
	d->unk0x18 = BETWEEN(a->unk0x18, b->unk0x18, c);
	d->unk0x1c = BETWEEN(a->unk0x1c, b->unk0x1c, c);
	d->unk0x20 = BETWEEN(a->unk0x20, b->unk0x20, c);
	d->unk0x24 = BETWEEN(a->unk0x24, b->unk0x24, c);
	d->unk0x0c.x = BETWEEN(a->unk0x0c.x, b->unk0x0c.x, c);
	d->unk0x0c.y = BETWEEN(a->unk0x0c.y, b->unk0x0c.y, c);
	d->unk0x0c.z = BETWEEN(a->unk0x0c.z, b->unk0x0c.z, c);
}

// Unproven: the two distances written out, with parentheses around the last product of the second one only.
// FUNCTION: ISLAND2 0x008635e0
int FUN_008635e0(int a, struct sUnk00970178* b, int* c, struct sUnk00863530* d, struct sUnk00863530* e, int* f)
{
	struct sUnk00863530** from = &d;
	struct sUnk00863530** to = &e;
	int count = UNSET_INT;
	int i;
	int j;
	int last;
	float before;
	float now;
	struct sUnk00863530** swap;
	struct sUnk00863530* p;

	for (i = 0; i < 6; i++) {
		if (a & 1 << i) {
			count = 0;
			*f ^= 1;
			last = *c - 1;
			now = ((*from)[last].unk0x00.x * b[i].unk0x00.x + (*from)[last].unk0x00.y * b[i].unk0x00.y + (*from)[last].unk0x00.z * b[i].unk0x00.z) - b[i].unk0x0c;
			for (j = 0; j < *c; j++) {
				before = now;
				p = &(*from)[last];
				now = ((*from)[j].unk0x00.x * b[i].unk0x00.x + (*from)[j].unk0x00.y * b[i].unk0x00.y + ((*from)[j].unk0x00.z * b[i].unk0x00.z)) - b[i].unk0x0c;
				if (before < 0.0) {
					(*to)[count] = (*from)[last];
					count++;
					if (now >= 0.0) {
						FUN_00863530(p, &(*from)[j], before / (before - now), &(*to)[count]);
						count++;
					}
				}
				else if (now < 0.0) {
					FUN_00863530(&(*from)[j], p, now / (now - before), &(*to)[count]);
					count++;
				}
				last = j;
			}
			*c = count;
			if (count < 3)
				return 0;
			swap = from;
			from = to;
			to = swap;
		}
	}
	g_unk0x05d51bb4++;
	return count;
}

// FUNCTION: ISLAND2 0x008637d0
int FUN_008637d0(struct sUnk00970178* a, D3DVERTEX* b, int* c)
{
	int outside[3];
	struct Vector3 pos[3];
	int all;
	int any;
	int i;
	int j;

	any = 0;
	outside[0] = 0;
	outside[1] = 0;
	outside[2] = 0;
	all = 0x3f;
	pos[0].x = b[0].x;
	pos[0].y = b[0].y;
	pos[0].z = b[0].z;
	pos[1].x = b[1].x;
	pos[1].y = b[1].y;
	pos[1].z = b[1].z;
	pos[2].x = b[2].x;
	pos[2].y = b[2].y;
	pos[2].z = b[2].z;
	for (i = 0; i < 3; i++) {
		for (j = 0; j < 6; j++) {
			if (DOT(pos[i], a[j].unk0x00) - a[j].unk0x0c > 0.0f)
				outside[i] |= 1 << j;
		}
		all &= outside[i];
		any |= outside[i];
	}
	*c = any;
	if (all)
		return 2;
	return any != 0;
}
