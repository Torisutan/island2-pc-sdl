// Lies between ms\Graphics\c_src\NewFont.c and ms\Graphics\c_src\TextureBlock.cpp. Can hold parts of the second, or files without a name.
// The overloads give D3DVECTOR its constructors and operators. Evidence: 0x00410d90 is a constructor from three floats, which
// 0x004109e0 calls for each difference and product of vectors; 0x00410db0 and 0x00410de0 are SquareMagnitude and DotProduct of d3dvec.inl.
#define D3D_OVERLOADS

#include "Platform.h"
#include "unk0040f790.h"

#include "Material2.h"
#include "NewFont.h"
#include "Lights.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "TextureManager.h"
#include "unk00404fb0.h"
#include "unk0040e1c0.h"
#include "unk00421f40.h"
#include "unk00862050.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// The last column of the rotation is always 0. The same copy stands in three functions.
#define COPY_MATRIX(to, from) \
	(to).m[0][0] = (from)->m[0][0]; \
	(to).m[0][1] = (from)->m[0][1]; \
	(to).m[0][2] = (from)->m[0][2]; \
	(to).m[0][3] = 0.0f; \
	(to).m[1][0] = (from)->m[1][0]; \
	(to).m[1][1] = (from)->m[1][1]; \
	(to).m[1][2] = (from)->m[1][2]; \
	(to).m[1][3] = 0.0f; \
	(to).m[2][0] = (from)->m[2][0]; \
	(to).m[2][1] = (from)->m[2][1]; \
	(to).m[2][2] = (from)->m[2][2]; \
	(to).m[2][3] = 0.0f; \
	(to).x = (from)->x; \
	(to).y = (from)->y; \
	(to).z = (from)->z; \
	(to).w = (from)->w

// The same copy stands in three functions.
#define READ_MATRIX(to, from) \
	(to)->m[0][0] = (from)._11; \
	(to)->m[0][1] = (from)._12; \
	(to)->m[0][2] = (from)._13; \
	(to)->m[0][3] = (from)._14; \
	(to)->m[1][0] = (from)._21; \
	(to)->m[1][1] = (from)._22; \
	(to)->m[1][2] = (from)._23; \
	(to)->m[1][3] = (from)._24; \
	(to)->m[2][0] = (from)._31; \
	(to)->m[2][1] = (from)._32; \
	(to)->m[2][2] = (from)._33; \
	(to)->m[2][3] = (from)._34; \
	(to)->x = (from)._41; \
	(to)->y = (from)._42; \
	(to)->z = (from)._43; \
	(to)->w = (from)._44

#define ADD(to, a, b) \
	(to).x = (a).x + (b).x; \
	(to).y = (a).y + (b).y; \
	(to).z = (a).z + (b).z

#define SUBTRACT(to, a, b) \
	(to).x = (a).x - (b).x; \
	(to).y = (a).y - (b).y; \
	(to).z = (a).z - (b).z

#define CROSS(to, a, b) \
	(to).x = ((a).y * (b).z) - ((a).z * (b).y); \
	(to).y = ((a).z * (b).x) - ((a).x * (b).z); \
	(to).z = ((a).x * (b).y) - ((a).y * (b).x)

#define DOT(a, b) (((a).x * (b).x) + ((a).y * (b).y) + ((a).z * (b).z))

// The plane through three corners, a from b and c. Carve.c has the same.
#define SET_PLANE(plane, a, b, c, d) \
	{ \
		struct Vector3 side1; \
		struct Vector3 side2; \
\
		SUBTRACT(side1, a, b); \
		SUBTRACT(side2, a, c); \
		CROSS((plane).unk0x00, side1, side2); \
		FUN_0040fd40((struct Vector3*) &(plane).unk0x00); \
		(plane).unk0x0c = DOT((plane).unk0x00, d); \
	}

int g_unk0x00895574 = 1;


class cUnk40f790* g_unk0x0097a24c;
struct Matrix4 g_unk0x0097a280;
struct Matrix4 g_unk0x0097a2c0;
void* g_unk0x0097a364;

// FUNCTION: ISLAND2 0x0040f790
cUnk40f790::cUnk40f790(int a, void* b, int c)
{
	D3DVERTEXBUFFERDESC desc;

	memset(&desc, 0, sizeof(desc));
	desc.dwSize = sizeof(desc);
	desc.dwCaps = D3DVBCAPS_SYSTEMMEMORY;
	desc.dwNumVertices = a;
	desc.dwFVF = c;
	unk0x08 = c;
	FUN_0040a8f0(g_unk0x00976074->CreateVertexBuffer(&desc, &unk0x04, 0));
	unk0x00 = a;
	unk0x10 = 0;
	if (b) {
		LPDIRECT3DVERTEXBUFFER7 buffer = unk0x04;
		void* data;
		DWORD size;

		buffer->Lock(DDLOCK_WRITEONLY, &data, &size);
		switch (unk0x08) {
		case D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2:
			memcpy(data, b, a * 36);
			break;
		case D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2:
			memcpy(data, b, a * 32);
			break;
		}
		buffer->Unlock();
	}
	if (g_unk0x00895574) {
		g_unk0x00895574 = 0;
		g_unk0x0097a24c = this;
	}
}

// FUNCTION: ISLAND2 0x0040f890
cUnk40f790::~cUnk40f790()
{
	unk0x04->Release();
}

// FUNCTION: ISLAND2 0x0040f8a0
void* cUnk40f790::FUN_0040f8a0(int a)
{
	void* data;
	DWORD size;

	unk0x04->Lock(a, &data, &size);
	unk0x0c = data;
	return data;
}

// FUNCTION: ISLAND2 0x0040f8d0
void cUnk40f790::FUN_0040f8d0()
{
	unk0x04->Unlock();
}

// FUNCTION: ISLAND2 0x0040f8e0
void cUnk40f790::FUN_0040f8e0(int a, void** b)
{
	D3DVERTEXBUFFERDESC desc;
	struct sUnk0040f8e0 made;
	LPDIRECT3DVERTEXBUFFER7 from;
	LPDIRECT3DVERTEXBUFFER7 to;
	struct Vector3* normal;
	void* data;
	DWORD size;
	int i;

	if (unk0x08 == a)
		return;
	switch (a) {
	case D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2: {
		struct sUnk008669f0* out;
		struct sUnk00863440* in;

		memset(&desc, 0, sizeof(desc));
		desc.dwSize = sizeof(desc);
		desc.dwCaps = D3DVBCAPS_SYSTEMMEMORY;
		desc.dwNumVertices = unk0x00;
		desc.dwFVF = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2;
		unk0x08 = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2;
		FUN_0040a8f0(g_unk0x00976074->CreateVertexBuffer(&desc, &made.unk0x04, 0));
		made.unk0x00 = unk0x00;
		unk0x10 = 0;
		to = made.unk0x04;
		to->Lock(DDLOCK_WRITEONLY, &data, &size);
		out = (struct sUnk008669f0*) data;
		from = unk0x04;
		from->Lock(DDLOCK_READONLY, &data, &size);
		in = (struct sUnk00863440*) data;
		for (i = 0; i < unk0x00; i++) {
			out->unk0x00.x = in->unk0x00;
			out->unk0x00.y = in->unk0x04;
			out->unk0x00.z = in->unk0x08;
			out->unk0x0c = in->unk0x0c;
			out->unk0x14[0] = in->unk0x10;
			out->unk0x14[1] = in->unk0x14;
			out->unk0x14[2] = in->unk0x18;
			out->unk0x14[3] = in->unk0x1c;
			out++;
			in++;
		}
		from->Unlock();
		to->Unlock();
		from->Release();
		unk0x08 = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2;
		unk0x04 = made.unk0x04;
		break;
	}
	case D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2: {
		struct sUnk00863440* out;
		struct sUnk008669f0* in;

		memset(&desc, 0, sizeof(desc));
		desc.dwSize = sizeof(desc);
		desc.dwCaps = D3DVBCAPS_SYSTEMMEMORY;
		desc.dwNumVertices = unk0x00;
		desc.dwFVF = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2;
		unk0x08 = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2;
		FUN_0040a8f0(g_unk0x00976074->CreateVertexBuffer(&desc, &made.unk0x04, 0));
		made.unk0x00 = unk0x00;
		unk0x10 = 0;
		to = made.unk0x04;
		to->Lock(DDLOCK_WRITEONLY, &data, &size);
		out = (struct sUnk00863440*) data;
		from = unk0x04;
		from->Lock(DDLOCK_READONLY, &data, &size);
		in = (struct sUnk008669f0*) data;
		for (i = 0; i < unk0x00; i++) {
			out->unk0x00 = in->unk0x00.x;
			out->unk0x04 = in->unk0x00.y;
			out->unk0x08 = in->unk0x00.z;
			out->unk0x0c = in->unk0x0c;
			out->unk0x10 = in->unk0x14[0];
			out->unk0x14 = in->unk0x14[1];
			out->unk0x18 = in->unk0x14[2];
			out->unk0x1c = in->unk0x14[3];
			out++;
			in++;
		}
		from->Unlock();
		to->Unlock();
		from->Release();
		unk0x08 = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2;
		unk0x04 = made.unk0x04;
		break;
	}
	case D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX2:
		normal = (struct Vector3*) *b;
		memset(&desc, 0, sizeof(desc));
		desc.dwSize = sizeof(desc);
		desc.dwCaps = D3DVBCAPS_SYSTEMMEMORY;
		desc.dwNumVertices = unk0x00;
		desc.dwFVF = D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX2;
		FUN_0040a8f0(g_unk0x00976074->CreateVertexBuffer(&desc, &made.unk0x04, 0));
		made.unk0x00 = unk0x00;
		if (unk0x08 == (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2)) {
			struct sUnk00863530* out;
			struct sUnk00863440* in;

			unk0x08 = D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX2;
			to = made.unk0x04;
			to->Lock(DDLOCK_WRITEONLY, &data, &size);
			out = (struct sUnk00863530*) data;
			from = unk0x04;
			from->Lock(DDLOCK_READONLY, &data, &size);
			in = (struct sUnk00863440*) data;
			for (i = 0; i < unk0x00; i++) {
				out->unk0x00.x = in->unk0x00;
				out->unk0x00.y = in->unk0x04;
				out->unk0x00.z = in->unk0x08;
				out->unk0x0c = normal[i];
				out->unk0x18 = in->unk0x10;
				out->unk0x1c = in->unk0x14;
				out->unk0x20 = in->unk0x18;
				out->unk0x24 = in->unk0x1c;
				out++;
				in++;
			}
			from->Unlock();
			to->Unlock();
			from->Release();
			unk0x08 = D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX2;
			unk0x04 = made.unk0x04;
		} else if (unk0x08 == (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2)) {
			struct sUnk00863530* out;
			struct sUnk008669f0* in;

			to = made.unk0x04;
			to->Lock(DDLOCK_WRITEONLY, &data, &size);
			out = (struct sUnk00863530*) data;
			from = unk0x04;
			from->Lock(DDLOCK_READONLY, &data, &size);
			in = (struct sUnk008669f0*) data;
			for (i = 0; i < unk0x00; i++) {
				out->unk0x00.x = in->unk0x00.x;
				out->unk0x00.y = in->unk0x00.y;
				out->unk0x00.z = in->unk0x00.z;
				out->unk0x0c = normal[i];
				out->unk0x18 = in->unk0x14[0];
				out->unk0x1c = in->unk0x14[1];
				out->unk0x20 = in->unk0x14[2];
				out->unk0x24 = in->unk0x14[3];
				out++;
				in++;
			}
			from->Unlock();
			to->Unlock();
			from->Release();
			unk0x08 = D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX2;
			unk0x04 = made.unk0x04;
		}
		break;
	}
}

// FUNCTION: ISLAND2 0x0040fd40
float FUN_0040fd40(struct Vector3* a)
{
	float length = SquareMagnitude(*(D3DVECTOR*) a);
	float scale;

	if (length != 0.0f) {
		length = (float) sqrt(length);
		scale = 1.0 / length;
		a->x *= scale;
		a->y *= scale;
		a->z *= scale;
		return length;
	}
	return 0.0f;
}

// FUNCTION: ISLAND2 0x0040fda0
void FUN_0040fda0(struct Vector3* a, struct Vector3* b, struct Matrix4* c)
{
	a->x = b->x * c->m[0][0] + b->y * c->m[0][1] + b->z * c->m[0][2];
	a->y = b->x * c->m[1][0] + b->y * c->m[1][1] + b->z * c->m[1][2];
	a->z = b->x * c->m[2][0] + b->y * c->m[2][1] + b->z * c->m[2][2];
}

// FUNCTION: ISLAND2 0x0040fe00
void FUN_0040fe00(struct Vector3* a, struct Vector3* b, struct Matrix4* c)
{
	a->x = b->x * c->m[0][0] + b->y * c->m[1][0] + b->z * c->m[2][0];
	a->y = b->x * c->m[0][1] + b->y * c->m[1][1] + b->z * c->m[2][1];
	a->z = b->x * c->m[0][2] + b->y * c->m[1][2] + b->z * c->m[2][2];
}

// FUNCTION: ISLAND2 0x0040fe60
HRESULT FUN_0040fe60(struct Matrix4* a, float b, float c, float d, float e)
{
	float width;
	float height;
	float depth;

	if (fabs(e - d) < 0.01f)
		return E_INVALIDARG;
	if (fabs(sin(b / 2)) < 0.01f)
		return E_INVALIDARG;
	width = c * (cosf(b / 2) / sinf(b / 2));
	height = 1.0f * (cosf(b / 2) / sinf(b / 2));
	depth = e / (e - d);
	memset(a, 0, sizeof(*a));
	a->m[0][0] = width;
	a->m[1][1] = height;
	a->m[2][2] = depth;
	a->m[2][3] = 1.0f;
	a->z = -depth * d;
	return S_OK;
}

// SYNTHETIC: ISLAND2 0x00410860 SYMBOL
// ??_H@YGXPAXIHP6EX0@Z@Z
// SYNTHETIC: ISLAND2 0x00410d90 SYMBOL
// ??0_D3DVECTOR@@QAE@MMM@Z
// SYNTHETIC: ISLAND2 0x00410db0 SYMBOL
// ?SquareMagnitude@@YAMABU_D3DVECTOR@@@Z
// SYNTHETIC: ISLAND2 0x00410de0 SYMBOL
// ?DotProduct@@YAMABU_D3DVECTOR@@0@Z

D3DVECTOR g_unk0x0097a250[4];

// SYNTHETIC: ISLAND2 0x0040ff00
// $E2
// SYNTHETIC: ISLAND2 0x0040ff10
// $E1

struct sUnk0097a300 g_unk0x0097a300[NUM_PLANES];

// SYNTHETIC: ISLAND2 0x0040ff20
// $E5
// SYNTHETIC: ISLAND2 0x0040ff30
// $E4

// FUNCTION: ISLAND2 0x0040ff40
void FUN_0040ff40(struct Vector3* a, struct Vector3* b, struct Vector3* c)
{
	FILE* fp = PlatformOpen("c:\\Debug.obj", "wt");
	int i;

	fprintf(fp, "v %f %f %f\n", a->x, a->y, a->z);
	fprintf(fp, "\n");
	for (i = 1; i < 5; i++)
		fprintf(fp, "v %f %f %f\n", c[i].x, c[i].y, c[i].z);
	fprintf(fp, "v %f %f %f\n", b->x, b->y, b->z);
	fprintf(fp, "v %f %f %f\n", b->x, b->y, b->z + 1.0f);
	fprintf(fp, "\n");
	fprintf(fp, "\n");
	fprintf(fp, "\n");
	fprintf(fp, "f 1 2 3\n");
	fprintf(fp, "f 1 3 4\n");
	fprintf(fp, "f 1 4 5\n");
	fprintf(fp, "f 1 5 2\n");
	fprintf(fp, "f 2 3 4 5\n");
	fprintf(fp, "f 6 7 6\n");
	fprintf(fp, "\n");
	fprintf(fp, "\n");
	fclose(fp);
}

// FUNCTION: ISLAND2 0x004100b0
D3DVECTOR* FUN_004100b0()
{
	return g_unk0x0097a250;
}

// The first corner is the eye, as in the object file that FUN_0040ff40 writes.
// FUNCTION: ISLAND2 0x004100c0
void FUN_004100c0(struct Vector3* a, struct Vector3* b, struct Matrix4* c)
{
	struct Vector3 view;
	struct Vector3 right;
	struct Vector3 up;
	struct Vector3 center;
	struct Vector3 corners[5];
	struct Vector3 move;
	struct Vector3 corner1;
	struct Vector3 corner2;
	struct Vector3 corner3;
	float scale;
	// Not in the original: more at the sides in a wide picture.
	float wide = 0.7f * PlatformStretch(g_unk0x00976738);

	g_unk0x0097a2c0 = *c;
	corners[0] = *a;
	view.x = c->m[0][2];
	view.y = c->m[1][2];
	view.z = c->m[2][2];
	right.x = c->m[0][0];
	right.y = c->m[1][0];
	right.z = c->m[2][0];
	up.x = -c->m[0][1];
	up.y = -c->m[1][1];
	up.z = -c->m[2][1];
	center.x = view.x + a->x;
	center.y = view.y + a->y;
	center.z = view.z + a->z;
	right.x *= wide;
	right.y *= wide;
	right.z *= wide;
	up.x *= 0.7f;
	up.y *= 0.7f;
	up.z *= 0.7f;
	ADD(corners[1], center, up);
	SUBTRACT(corners[1], corners[1], right);
	ADD(corners[2], center, up);
	ADD(corners[2], corners[2], right);
	SUBTRACT(corners[3], center, up);
	ADD(corners[3], corners[3], right);
	SUBTRACT(corners[4], center, up);
	SUBTRACT(corners[4], corners[4], right);
	memcpy((void*) g_unk0x0097a250, &corners[1], sizeof(g_unk0x0097a250));
	SET_PLANE(g_unk0x0097a300[0], corners[1], corners[0], corners[2], corners[0]);
	SET_PLANE(g_unk0x0097a300[1], corners[2], corners[0], corners[3], corners[0]);
	SET_PLANE(g_unk0x0097a300[2], corners[3], corners[0], corners[4], corners[0]);
	SET_PLANE(g_unk0x0097a300[3], corners[4], corners[0], corners[1], corners[0]);

	scale = g_unk0x008929b0 - 1.0f;
	move.x = view.x * scale;
	move.y = view.y * scale;
	move.z = view.z * scale;
	ADD(corner1, move, corners[1]);
	ADD(corner2, move, corners[2]);
	ADD(corner3, move, corners[3]);
	SET_PLANE(g_unk0x0097a300[4], corner1, corner2, corner3, corner2);

	scale = g_unk0x008929ac - 1.0f;
	move.x = view.x * scale;
	move.y = view.y * scale;
	move.z = view.z * scale;
	ADD(corner1, move, corners[1]);
	ADD(corner2, move, corners[2]);
	ADD(corner3, move, corners[3]);
	SET_PLANE(g_unk0x0097a300[5], corner3, corner2, corner1, corner2);
}

// FUNCTION: ISLAND2 0x00410890
int FUN_00410890(struct Vector3* a, float b)
{
	int i;

	for (i = 0; i < NUM_PLANES; i++) {
		if (a->x * g_unk0x0097a300[i].unk0x00.x + a->y * g_unk0x0097a300[i].unk0x00.y + a->z * g_unk0x0097a300[i].unk0x00.z
			- g_unk0x0097a300[i].unk0x0c > b)
			return 0;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004108d0
int FUN_004108d0(struct Vector3* a, float b)
{
	int i;

	for (i = 0; i < NUM_PLANES; i++) {
		if (a->x * g_unk0x0097a300[i].unk0x00.x + a->y * g_unk0x0097a300[i].unk0x00.y + a->z * g_unk0x0097a300[i].unk0x00.z
			- g_unk0x0097a300[i].unk0x0c > b)
			return 0;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00410910
int FUN_00410910(struct Vector3* a, float b)
{
	int outside = 0;
	int i;

	for (i = 0; i < NUM_PLANES; i++) {
		if (a->x * g_unk0x0097a300[i].unk0x00.x + a->y * g_unk0x0097a300[i].unk0x00.y + a->z * g_unk0x0097a300[i].unk0x00.z
			- g_unk0x0097a300[i].unk0x0c > b)
			outside |= 1 << i;
	}
	return outside;
}

// FUNCTION: ISLAND2 0x00410960
int FUN_00410960(struct Vector3* a, float b)
{
	D3DVERTEX v;
	int i;

	FUN_00422772((struct Vector3*) &v, &g_unk0x0097a280, a);
	for (i = 0; i < NUM_PLANES; i++) {
		if (v.x * g_unk0x0097a300[i].unk0x00.x + v.y * g_unk0x0097a300[i].unk0x00.y + v.z * g_unk0x0097a300[i].unk0x00.z
			- g_unk0x0097a300[i].unk0x0c > b)
			return 0;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x004109c0
int FUN_004109c0(struct Vector3* a, float b)
{
	return FUN_004108d0(a, b);
}

inline VOID D3DUtil_SetIdentityMatrix(D3DMATRIX& m)
{
	m._12 = m._13 = m._14 = m._21 = m._23 = m._24 = 0.0f;
	m._31 = m._32 = m._34 = m._41 = m._42 = m._43 = 0.0f;
	m._11 = m._22 = m._33 = m._44 = 1.0f;
}

// FUNCTION: ISLAND2 0x004109e0
HRESULT FUN_004109e0(struct Matrix4* a, struct Vector3* b, struct Vector3* c, struct Vector3* d)
{
	D3DVECTOR view = *(D3DVECTOR*) c - *(D3DVECTOR*) b;
	float length = Magnitude(view);
	float dot;

	if (length < 1e-6f)
		return E_INVALIDARG;
	view /= length;
	dot = DotProduct(*(D3DVECTOR*) d, view);
	D3DVECTOR up = *(D3DVECTOR*) d - dot * view;
	if ((length = Magnitude(up)) < 1e-6f) {
		up = D3DVECTOR(0.0f, 1.0f, 0.0f) - view.y * view;
		if ((length = Magnitude(up)) < 1e-6f) {
			up = D3DVECTOR(0.0f, 0.0f, 1.0f) - view.z * view;
			if ((length = Magnitude(up)) < 1e-6f)
				return E_INVALIDARG;
		}
	}
	up /= length;
	D3DVECTOR right;
	right = CrossProduct(up, view);
	D3DUtil_SetIdentityMatrix(*(D3DMATRIX*) a);
	a->m[0][0] = right.x;
	a->m[0][1] = up.x;
	a->m[0][2] = view.x;
	a->m[1][0] = right.y;
	a->m[1][1] = up.y;
	a->m[1][2] = view.y;
	a->m[2][0] = right.z;
	a->m[2][1] = up.z;
	a->m[2][2] = view.z;
	a->x = -DotProduct(*(D3DVECTOR*) b, right);
	a->y = -DotProduct(*(D3DVECTOR*) b, up);
	a->z = -DotProduct(*(D3DVECTOR*) b, view);
	FUN_004100c0(b, c, a);
	return S_OK;
}

// FUNCTION: ISLAND2 0x00410e00
void FUN_00410e00(struct Matrix4* a)
{
	COPY_MATRIX(g_unk0x0097a280, a);
	FUN_0040a8f0(g_unk0x00976078->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*) &g_unk0x0097a280));
}

// FUNCTION: ISLAND2 0x00410eb0
void FUN_00410eb0(struct Matrix4* a)
{
	struct Matrix4 m;

	COPY_MATRIX(m, a);
	FUN_0040a8f0(g_unk0x00976078->SetTransform(D3DTRANSFORMSTATE_VIEW, (D3DMATRIX*) &m));
}

// FUNCTION: ISLAND2 0x00410f50
void FUN_00410f50(struct Matrix4* a)
{
	struct Matrix4 m;

	COPY_MATRIX(m, a);
	FUN_0040a8f0(g_unk0x00976078->SetTransform(D3DTRANSFORMSTATE_PROJECTION, (D3DMATRIX*) &m));
}

// FUNCTION: ISLAND2 0x00410ff0
void FUN_00410ff0(struct Matrix4* a)
{
	D3DMATRIX m;

	FUN_0040a8f0(g_unk0x00976078->GetTransform(D3DTRANSFORMSTATE_WORLD, &m));
	READ_MATRIX(a, m);
}

// FUNCTION: ISLAND2 0x00411090
void FUN_00411090(struct Matrix4* a)
{
	D3DMATRIX m;

	FUN_0040a8f0(g_unk0x00976078->GetTransform(D3DTRANSFORMSTATE_VIEW, &m));
	READ_MATRIX(a, m);
}

// FUNCTION: ISLAND2 0x00411130
void FUN_00411130(struct Matrix4* a)
{
	D3DMATRIX m;

	FUN_0040a8f0(g_unk0x00976078->GetTransform(D3DTRANSFORMSTATE_PROJECTION, &m));
	READ_MATRIX(a, m);
}

// FUNCTION: ISLAND2 0x004111d0
int FUN_004111d0(struct Vector3* a, struct Vector3* b, float* c)
{
	LPDIRECT3DVERTEXBUFFER7 from = g_unk0x0097670c->unk0x04;
	LPDIRECT3DVERTEXBUFFER7 to = g_unk0x00976708->unk0x04;
	D3DVECTOR center;
	float radius;
	DWORD clip;
	DWORD size;
	void* data;
	struct sUnk00976708* p;
	int visible;

	radius = 1.0f;
	center.x = b->x;
	center.y = b->y;
	center.z = b->z;
	FUN_0040a8f0(g_unk0x00976078->ComputeSphereVisibility(&center, &radius, 1, 0, &clip));
	visible = clip == 0;
	if (visible) {
		from->Lock(DDLOCK_WRITEONLY, &data, &size);
		p = (struct sUnk00976708*) data;
		p->unk0x00.x = b->x;
		p->unk0x00.y = b->y;
		p->unk0x00.z = b->z;
		from->Unlock();
		FUN_0040a8f0(to->ProcessVertices(D3DVOP_TRANSFORM, 0, 1, from, 0, g_unk0x00976078, 0));
		to->Lock(DDLOCK_READONLY, &data, &size);
		p = (struct sUnk00976708*) data;
		a->x = p->unk0x00.x;
		a->y = p->unk0x00.y;
		a->z = p->unk0x00.z;
		*c = p->unk0x0c;
		to->Unlock();
	}
	return visible;
}

// FUNCTION: ISLAND2 0x004112e0
int FUN_004112e0(struct Vector3* a, struct Vector3* b, float* c)
{
	LPDIRECT3DVERTEXBUFFER7 from = g_unk0x0097670c->unk0x04;
	LPDIRECT3DVERTEXBUFFER7 to = g_unk0x00976708->unk0x04;
	void* data;
	struct sUnk00976708* p;
	DWORD size;

	from->Lock(DDLOCK_WRITEONLY, &data, &size);
	p = (struct sUnk00976708*) data;
	p->unk0x00.x = b->x;
	p->unk0x00.y = b->y;
	p->unk0x00.z = b->z;
	from->Unlock();
	FUN_0040a8f0(to->ProcessVertices(D3DVOP_TRANSFORM, 0, 1, from, 0, g_unk0x00976078, 0));
	to->Lock(DDLOCK_WRITEONLY, &data, &size);
	p = (struct sUnk00976708*) data;
	a->x = p->unk0x00.x;
	a->y = p->unk0x00.y;
	a->z = p->unk0x00.z;
	*c = p->unk0x0c;
	to->Unlock();
	return 1;
}
