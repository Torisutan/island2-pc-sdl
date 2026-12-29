// Lies next to ms\Graphics\c_src\ModelIni.cpp. Can hold parts of that, or files without a name.
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <d3d.h>

#include "Lights.h"
#include "Material2.h"
#include "ModelIni.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "TextureManager.h"
#include "assembly.h"
#include "debugbreak.h"
#include "unk0040f790.h"
#include "unk00421f40.h"
#include "unk00862050.h"
#include "unk00865370.h"
#include "unk0086a6b0.h"

#define NOT_SET -1
#define MAX_MESHES 256

#define SCALE_VECTOR(v, f) \
	(v).x *= f; \
	(v).y *= f; \
	(v).z *= f;

#define ADD_VECTOR(to, v) \
	(to).x += (v).x; \
	(to).y += (v).y; \
	(to).z += (v).z;

// FUNCTION: ISLAND2 0x0086a6b0
cUnk8620c0::~cUnk8620c0()
{
	int i;

	if (!unk0x78 && unk0x80)
		FUN_0041c050(unk0x80);
	if (unk0x6c)
		FUN_0041c050(unk0x6c);
	if (unk0x30)
		FUN_0041c050(unk0x30);
	if (unk0x3c)
		FUN_0041c050(unk0x3c);
	delete unk0x0c;
	if (unk0x2c) {
		for (i = 0; i < unk0x24; i++)
			FUN_0041c050(unk0x2c[i].unk0x04);
		FUN_0041c050(unk0x2c);
	}
	if (unk0x28)
		FUN_0041c050(unk0x28);
	if (unk0x08)
		FUN_0041c050(unk0x08);
	if (unk0x14)
		FUN_0041c050(unk0x14);
	if (unk0x70) {
		for (i = 0; i < unk0x70; i++)
			delete unk0x74[i];
		FUN_0041c050(unk0x74);
	}
	if (unk0x40)
		FUN_0041c050(unk0x40);
	if (unk0x18)
		FUN_0041c050(unk0x18);
	if (unk0x1c)
		FUN_0041c050(unk0x1c);
	if (unk0x68)
		FUN_0041c050(unk0x68);
	if (unk0x20)
		FUN_0041c050(unk0x20);
}

// FUNCTION: ISLAND2 0x0086a810
void cUnk8620c0::FUN_0086a810(struct sUnk008620c0* a, struct sUnk0086a6b0* b, int c)
{
}

// FUNCTION: ISLAND2 0x0086a820
void FUN_0086a820(int a)
{
	if (a)
		FUN_0040a8f0(g_unk0x00976078->SetRenderState(D3DRENDERSTATE_WRAP0, D3DWRAPCOORD_0 | D3DWRAPCOORD_1 | D3DWRAPCOORD_2));
	else
		FUN_0040a8f0(g_unk0x00976078->SetRenderState(D3DRENDERSTATE_WRAP0, 0));
}

// Lights the vertices.
// FUNCTION: ISLAND2 0x0086a860
void cUnk8620c0::FUN_0086a860()
{
	struct Matrix4 matrix;
	void* vertices;

	if (unk0x0c) {
		FUN_00410ff0(&matrix);
		g_unk0x05d51bc8[0]->FUN_00866c00(&matrix);
		switch (unk0x0c->unk0x08) {
		case D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2:
			vertices = unk0x0c->FUN_0040f8a0(0);
			g_unk0x05d51bc8[0]->FUN_00867440(unk0x04, (struct sUnk008669f0*) vertices, unk0x1c);
			FUN_00407ba0(5);
			break;
		case D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2:
			vertices = unk0x0c->FUN_0040f8a0(0);
			g_unk0x05d51bc8[0]->FUN_00866f60(unk0x04, (struct sUnk00863440*) vertices, unk0x1c);
			FUN_00407ba0(3);
			break;
		}
		unk0x0c->FUN_0040f8d0();
	}
}

// Draws the mesh.
// FUNCTION: ISLAND2 0x0086a900
void cUnk8620c0::FUN_0086a900(void* a, int b)
{
	struct Matrix4 matrix;
	struct Matrix4 world;
	int kinds[2];
	struct sUnk0086a6b0* bone = unk0x2c;
	struct sUnk008620c0* part;
	void* vertices;
	LPDIRECT3DVERTEXBUFFER7 buffer;
	int current;
	int hidden;
	int pass;
	int i;

	if (g_unk0x00979c98)
		return;
	current = 0;
	if (!unk0x0c)
		return;
	if (unk0x6c) {
		hidden = FUN_00410910(&unk0x6c[0], 0.0f);
		for (i = 1; i < 8; i++)
			hidden &= FUN_00410910(&unk0x6c[i], 0.0f);
		if (hidden)
			return;
	}
	if (bone && bone->unk0x0c > 0)
		FUN_00410ff0(&world);
	if (unk0x74) {
		FUN_0086ac40(a, b);
		return;
	}
	buffer = unk0x0c->unk0x04;
	if (!unk0x8c) {
		switch (b) {
		case 0:
			if (!unk0x60) {
				unk0x60 = 1;
				FUN_0086a860();
			}
			FUN_00407ba0(3);
			break;
		case 1:
			FUN_0086a860();
			FUN_00407ba0(3);
			break;
		case 2:
			FUN_00407ba0(1);
			break;
		case 3:
			FUN_00407ba0(16);
			break;
		case 4:
			if (!unk0x60) {
				unk0x60 = 1;
				FUN_0086a860();
			}
			FUN_00407ba0(18);
			break;
		case 5:
			FUN_00407ba0(13);
			break;
		case 6:
			FUN_00407ba0(0);
			break;
		case 7:
			FUN_00407ba0(26);
			break;
		}
	} else {
		vertices = unk0x0c->FUN_0040f8a0(0);
		FUN_00865bb0(((int (*)(void*, int, int)) unk0x8c)(vertices, unk0x04, 0));
		unk0x0c->FUN_0040f8d0();
	}
	memset(unk0x68, 0, unk0x24 * sizeof(int));
	kinds[0] = 0;
	kinds[1] = 1;
	if (unk0x64) {
		FUN_00865bf0();
		FUN_0086a820(1);
		buffer = unk0x0c->unk0x04;
	}
	g_unk0x0097a0f8.FUN_0040dd70((int) a);
	for (pass = 0; pass < 3; pass++) {
		part = unk0x28;
		bone = unk0x2c;
		for (i = 0; i < unk0x24; i++) {
			if (part->unk0x0c > 0) {
				if (part->unk0x0c == 1)
					DEBUG_BREAK();
				// The original also compares with kinds[2] in the last pass. A pointer lies there, so that is never true.
				if (pass == 2 ? !unk0x68[i] : (part->unk0x00 & 0x7f) == kinds[pass]) {
					unk0x68[i] = 1;
					if ((part->unk0x00 & 0x7f) == 0)
						current = 0;
					if ((part->unk0x00 & 0x7f) == 1)
						current = 0;
					g_unk0x0097a0f8.FUN_0040def0(0, part->unk0x02);
					if (bone) {
						if (bone->unk0x0c != current) {
							if (!bone->unk0x0c)
								FUN_00410e00(&world);
							else {
								FUN_004225e5(&matrix, &world, &unk0x80[bone->unk0x0c - 1]);
								FUN_00410e00(&matrix);
							}
						}
						current = bone->unk0x0c;
					}
					FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitiveVB(D3DPT_TRIANGLELIST, buffer, part->unk0x08, part->unk0x0c, part->unk0x10, part->unk0x04, 0));
				}
			}
			part++;
			if (bone)
				bone++;
		}
	}
	if (unk0x64) {
		FUN_00865cf0();
		FUN_0086a820(0);
	}
}

// Draws the meshes that it consists of.
// FUNCTION: ISLAND2 0x0086ac40
void cUnk8620c0::FUN_0086ac40(void* a, int b)
{
	int hidden[MAX_MESHES];
	class cUnk8620c0* mesh;
	struct sUnk008620c0* part;
	void* vertices;
	LPDIRECT3DVERTEXBUFFER7 buffer;
	int i;
	int j;

	for (i = 0; i < unk0x70; i++) {
		mesh = unk0x74[i];
		if (mesh->unk0x6c) {
			hidden[i] = FUN_00410910(&mesh->unk0x6c[0], 0.0f);
			for (j = 1; j < 8; j++)
				hidden[i] &= FUN_00410910(&mesh->unk0x6c[j], 0.0f);
		}
		if (!unk0x8c) {
			switch (b) {
			case 0:
				if (!mesh->unk0x60) {
					mesh->unk0x60 = 1;
					mesh->FUN_0086a860();
				} else
					FUN_00407ba0(3);
				break;
			case 1:
				mesh->FUN_0086a860();
				FUN_00407ba0(3);
				break;
			case 2:
				FUN_00407ba0(1);
				break;
			case 3:
				FUN_00407ba0(16);
				break;
			case 4:
				FUN_00407ba0(18);
				break;
			case 5:
				FUN_00407ba0(13);
				break;
			}
		} else {
			vertices = mesh->unk0x0c->FUN_0040f8a0(0);
			FUN_00865bb0(((int (*)(void*, int, int)) unk0x8c)(vertices, unk0x04, 0));
			mesh->unk0x0c->FUN_0040f8d0();
		}
	}
	g_unk0x0097a0f8.FUN_0040dd70((int) a);
	for (i = 0; i < unk0x24; i++) {
		for (j = 0; j < unk0x70; j++) {
			mesh = unk0x74[j];
			if (mesh->unk0x0c && !hidden[j]) {
				buffer = mesh->unk0x0c->unk0x04;
				part = &mesh->unk0x28[i];
				if (part->unk0x0c) {
					g_unk0x0097a0f8.FUN_0040def0(0, part->unk0x02);
					FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitiveVB(D3DPT_TRIANGLELIST, buffer, part->unk0x08, part->unk0x0c, part->unk0x10, part->unk0x04, 0));
				}
			}
		}
	}
}

// Draws the mesh in one pass.
// FUNCTION: ISLAND2 0x0086ae40
void cUnk8620c0::FUN_0086ae40(int a, int b)
{
	struct Matrix4 matrix;
	struct Matrix4 world;
	struct sUnk008620c0* part = unk0x28;
	struct sUnk0086a6b0* bone = unk0x2c;
	LPDIRECT3DVERTEXBUFFER7 buffer;
	void* vertices;
	int current;
	int hidden;
	int i;

	if (g_unk0x00979c98)
		return;
	current = 0;
	if (unk0x6c) {
		hidden = FUN_00410910(&unk0x6c[0], 0.0f);
		for (i = 1; i < 8; i++)
			hidden &= FUN_00410910(&unk0x6c[i], 0.0f);
		if (hidden)
			return;
	}
	if (bone && bone->unk0x0c > 0)
		FUN_00410ff0(&world);
	buffer = unk0x0c->unk0x04;
	if (b != 2) {
		if (b == 1)
			FUN_0086a860();
		else {
			vertices = unk0x0c->FUN_0040f8a0(0);
			if (unk0x8c)
				FUN_00865bb0(((int (*)(void*, int, int)) unk0x8c)(vertices, unk0x04, 0));
			else
				FUN_00407ba0(3);
			unk0x0c->FUN_0040f8d0();
		}
	}
	g_unk0x0097a0f8.FUN_0040dd70(a);
	for (i = 0; i < unk0x24; i++) {
		if (part->unk0x0c > 0) {
			g_unk0x0097a0f8.FUN_0040def0(0, part->unk0x02);
			if (bone) {
				if (bone->unk0x0c != current) {
					if (!bone->unk0x0c)
						FUN_00410e00(&world);
					else {
						FUN_004225e5(&matrix, &world, &unk0x80[bone->unk0x0c - 1]);
						FUN_00410e00(&matrix);
					}
				}
				current = bone->unk0x0c;
			}
			FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitiveVB(D3DPT_TRIANGLELIST, buffer, part->unk0x08, part->unk0x0c, part->unk0x10, part->unk0x04, 0));
		}
		part++;
		if (bone)
			bone++;
	}
}

// Moves the plane of the water.
// FUNCTION: ISLAND2 0x0086b020
void FUN_0086b020(struct Matrix4* a, struct sUnk00970178* b)
{
	struct Vector3 point;
	struct Vector3 moved;

	point.x = g_unk0x00970178.unk0x00.x * g_unk0x00970178.unk0x0c;
	point.y = g_unk0x00970178.unk0x00.y * g_unk0x00970178.unk0x0c;
	point.z = g_unk0x00970178.unk0x00.z * g_unk0x00970178.unk0x0c;
	FUN_00422cc5(&moved, &point, a);
	FUN_00422cc5(&b->unk0x00, &g_unk0x00970178.unk0x00, a);
	b->unk0x0c = moved.x * b->unk0x00.x + moved.y * b->unk0x00.y + moved.z * b->unk0x00.z;
}

// Draws the mesh with its vertices moved by the bones.
// FUNCTION: ISLAND2 0x0086b0a0
void cUnk8620c0::FUN_0086b0a0(struct Matrix4* a)
{
	switch (unk0x0c->unk0x08) {
	case D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2:
		FUN_0086b0e0(a);
		break;
	case D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2:
		FUN_0086b400(a);
		break;
	default:
		FUN_0086b870(a);
		break;
	}
}

// FUNCTION: ISLAND2 0x0086b0e0
void cUnk8620c0::FUN_0086b0e0(struct Matrix4* a)
{
	struct Matrix4 world;
	struct Vector3 position;
	struct Vector3 normal;
	LPDIRECT3DVERTEXBUFFER7 buffer;
	struct sUnk008620c0* part;
	D3DVERTEX* vertices;
	D3DVERTEX* vertex;
	D3DVERTEX* from;
	struct Vector3* toNormal;
	struct Vector3* fromNormal;
	struct sUnk0086b0e0* bone;
	struct sUnk0086b870* further;
	struct Matrix4* matrix;
	int i;

	if (!g_unk0x00979c98) {
		part = unk0x28;
		buffer = unk0x0c->unk0x04;
		FUN_00410ff0(&world);
		g_unk0x05d51bc8[0]->FUN_00866c00(&world);
		if (unk0x00) {
			vertices = (D3DVERTEX*) unk0x0c->FUN_0040f8a0(0);
			vertex = vertices;
			from = unk0x08;
			toNormal = (struct Vector3*) unk0x18;
			bone = unk0x30;
			fromNormal = unk0x1c;
			for (i = 0; i < unk0x34; i++) {
				if (bone->unk0x00 != NOT_SET) {
					FUN_00422772((struct Vector3*) vertex, &a[bone->unk0x00], (struct Vector3*) from);
					FUN_004227e6(toNormal, &a[bone->unk0x00], fromNormal);
					if (bone->unk0x04 != 1.0f) {
						SCALE_VECTOR(*vertex, bone->unk0x04)
						SCALE_VECTOR(*toNormal, bone->unk0x04)
					}
				} else {
					*vertex = *from;
					*toNormal = *fromNormal;
				}
				bone++;
				from++;
				vertex++;
				fromNormal++;
				toNormal++;
			}
			further = unk0x3c;
			for (i = 0; i < unk0x38; i++) {
				if (further->unk0x10 != NOT_SET) {
					vertex = &vertices[further->unk0x0c];
					matrix = &a[further->unk0x10];
					toNormal = &((struct Vector3*) unk0x18)[further->unk0x0c];
					FUN_00422772(&position, matrix, &further->unk0x00);
					FUN_004227e6(&normal, matrix, &unk0x1c[further->unk0x0c]);
					if (further->unk0x14 != 1.0f) {
						SCALE_VECTOR(position, further->unk0x14)
						SCALE_VECTOR(normal, further->unk0x14)
					}
					ADD_VECTOR(*vertex, position)
					ADD_VECTOR(*toNormal, normal)
				} else
					// STRING: ISLAND2 0x008880a0
					printf("");
				further++;
			}
			g_unk0x05d51bc8[0]->FUN_00866df0(unk0x04, (struct sUnk00863440*) vertices, (struct Vector3*) unk0x18);
			unk0x0c->FUN_0040f8d0();
		}
		for (i = 0; i < unk0x24; i++) {
			if (part->unk0x0c)
				g_unk0x0097a0f8.FUN_0040def0(0, i);
			FUN_00407ba0(3);
			FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitiveVB(D3DPT_TRIANGLELIST, buffer, part->unk0x08, part->unk0x0c, part->unk0x10, part->unk0x04, 0));

			part++;
		}
	}
}

// Not matched yet: the stack slots of matrix and source are swapped in the second loop. Neither the order nor sharing a variable with the first
// loop changes it.
// STUB: ISLAND2 0x0086b400
void cUnk8620c0::FUN_0086b400(struct Matrix4* a)
{
	struct Matrix4 world;
	struct Vector3 normal;
	struct Vector3 position;
	LPDIRECT3DVERTEXBUFFER7 buffer;
	struct sUnk008620c0* part;
	struct sUnk008669f0* vertices;
	struct sUnk008669f0* vertex;
	struct Vector3* normals;
	struct Vector3* fromNormal;
	D3DVERTEX* from;
	struct sUnk0086b0e0* bone;
	struct sUnk0086b870* further;
	struct Matrix4* matrix;
	void* to;
	void* source;
	struct Vector3* fromNormal2;
	int i;

	if (!g_unk0x00979c98) {
		part = unk0x28;
		buffer = unk0x0c->unk0x04;
		FUN_00410ff0(&world);
		g_unk0x05d51bc8[0]->FUN_00866c00(&world);
		if (unk0x00) {
			vertices = (struct sUnk008669f0*) unk0x0c->FUN_0040f8a0(0);
			vertex = vertices;
			from = unk0x08;
			bone = unk0x30;
			normals = (struct Vector3*) unk0x18;
			fromNormal = unk0x1c;
			for (i = 0; i < unk0x34; i++) {
				if (bone->unk0x00 != NOT_SET) {
					matrix = &a[bone->unk0x00];
					TRANSFORM_POINT(vertex, matrix, from)
					TRANSFORM_DIRECTION(normals, matrix, fromNormal)
					if (bone->unk0x04 != 1.0f) {
						SCALE_VECTOR(vertex->unk0x00, bone->unk0x04)
						SCALE_VECTOR(*normals, bone->unk0x04)
					}
				}
				else {
					vertex->unk0x00.x = from->x;
					vertex->unk0x00.y = from->y;
					vertex->unk0x00.z = from->z;
					vertex->unk0x14[0] = ((float*) from)[4];
					vertex->unk0x14[1] = ((float*) from)[5];
					vertex->unk0x14[2] = ((float*) from)[6];
					vertex->unk0x14[3] = ((float*) from)[7];
					*normals = *fromNormal;
				}
				bone++;
				from++;
				vertex++;
				fromNormal++;
				normals++;
			}
			further = unk0x3c;
			for (i = 0; i < unk0x38; i++) {
				if (further->unk0x10 != NOT_SET) {
					vertex = &vertices[further->unk0x0c];
					matrix = &a[further->unk0x10];
					normals = &((struct Vector3*) unk0x18)[further->unk0x0c];
					source = &further->unk0x00;
					to = &position;
					fromNormal2 = &unk0x1c[further->unk0x0c];
					TRANSFORM_POINT(to, matrix, source)
					to = &normal;
					TRANSFORM_DIRECTION(to, matrix, fromNormal2)
					if (further->unk0x14 != 1.0f) {
						SCALE_VECTOR(position, further->unk0x14)
						SCALE_VECTOR(normal, further->unk0x14)
					}
					ADD_VECTOR(vertex->unk0x00, position)
					ADD_VECTOR(*normals, normal)
				}
				else
					// STRING: ISLAND2 0x008880a0
					printf("");
				further++;
			}
			g_unk0x05d51bc8[0]->FUN_00867200(unk0x04, vertices, (struct Vector3*) unk0x18);
			unk0x0c->FUN_0040f8d0();
		}
		for (i = 0; i < unk0x24; i++) {
			if (part->unk0x0c)
				g_unk0x0097a0f8.FUN_0040def0(0, i);
			FUN_00407ba0(5);
			FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitiveVB(D3DPT_TRIANGLELIST, buffer, part->unk0x08, part->unk0x0c, part->unk0x10, part->unk0x04, 0));
			part++;
		}
	}
}

// FUNCTION: ISLAND2 0x0086b870
void cUnk8620c0::FUN_0086b870(struct Matrix4* a)
{
	struct Matrix4 world;
	struct Vector3 position;
	LPDIRECT3DVERTEXBUFFER7 buffer;
	struct sUnk008620c0* part;
	D3DVERTEX* vertices;
	D3DVERTEX* vertex;
	D3DVERTEX* from;
	struct sUnk0086b0e0* bone;
	struct sUnk0086b870* further;
	int i;

	if (!g_unk0x00979c98) {
		part = unk0x28;
		buffer = unk0x0c->unk0x04;
		FUN_00410ff0(&world);
		g_unk0x05d51bc8[0]->FUN_00866c00(&world);
		if (unk0x00) {
			vertices = (D3DVERTEX*) unk0x0c->FUN_0040f8a0(0);
			bone = unk0x30;
			from = unk0x08;
			vertex = vertices;
			for (i = 0; i < unk0x34; i++) {
				if (bone->unk0x00 != NOT_SET) {
					FUN_00422772((struct Vector3*) vertex, &a[bone->unk0x00], (struct Vector3*) from);
					if (bone->unk0x04 != 1.0f) {
						SCALE_VECTOR(*vertex, bone->unk0x04)
					}
				} else
					*vertex = *from;
				bone++;
				from++;
				vertex++;
			}
			further = unk0x3c;
			for (i = 0; i < unk0x38; i++) {
				if (further->unk0x10 != NOT_SET) {
					vertex = &vertices[further->unk0x0c];
					FUN_00422772(&position, &a[further->unk0x10], &further->unk0x00);
					if (further->unk0x14 != 1.0f) {
						SCALE_VECTOR(position, further->unk0x14)
					}
					ADD_VECTOR(*vertex, position)
				} else
					// STRING: ISLAND2 0x008880a0
					printf("");
				further++;
			}
			if (unk0x8c)
				FUN_00865bb0(((int (*)(void*, int, int)) unk0x8c)(vertices, unk0x04, 0));
			else
				FUN_00407ba0(1);
			unk0x0c->FUN_0040f8d0();
		}
		for (i = 0; i < unk0x24; i++) {
			if (part->unk0x0c)
				g_unk0x0097a0f8.FUN_0040def0(0, i);
			FUN_0040a8f0(g_unk0x00976078->DrawIndexedPrimitiveVB(D3DPT_TRIANGLELIST, buffer, part->unk0x08, part->unk0x0c, part->unk0x10, part->unk0x04, 0));

			part++;
		}
	}
}
