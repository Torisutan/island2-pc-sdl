// Lies next to ms\Graphics\c_src\ModelMess.cpp or ms\Graphics\c_src\Lights.cpp. Can hold parts of that, or files without a name.
#include <stdlib.h>
#include <windows.h>
#include <d3d.h>

#include "Faces.h"
#include "Material2.h"
#include "ModelIni.h"
#include "SDMode.h"
#include "TextureManager.h"
#include "assembly.h"
#include "unk0040f790.h"
#include "unk00865370.h"
#include "unset.h"

// Changes the vertices of the mesh in the way that a says.
// FUNCTION: ISLAND2 0x00865370
void cUnk8620c0::FUN_00865370(int a, float* b, float* c)
{
	int x = UNSET_INT, y = UNSET_INT, z = UNSET_INT, color = UNSET_INT, u = UNSET_INT, v = UNSET_INT, size = UNSET_INT;
	char* vertices;
	char* vertex;
	float value;
	float low, high, range;
	int number;
	int axis;
	int alpha;
	int i, j, count;

	if (!unk0x04)
		return;
	if (unk0x0c->unk0x08 == (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2)) {
		x = 0;
		y = 4;
		z = 8;
		color = 12;
		u = 16;
		v = 20;
		size = 32;
	}
	else if (unk0x0c->unk0x08 == (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2)) {
		x = 0;
		y = 4;
		z = 8;
		color = 12;
		u = 20;
		v = 24;
		size = 36;
	}
	vertices = (char*) unk0x0c->FUN_0040f8a0(DDLOCK_WRITEONLY);
	vertex = vertices;
	switch (a) {
	case 1:
		for (i = 0; i < unk0x0c->unk0x00; i++) {
			READ_NUMBER(value, vertex, v)
			value += c[0];
			WRITE_NUMBER(vertex, v, value)
			vertex += size;
		}
		break;
	case 0:
		if (!unk0x70) {
			for (i = 0; i < unk0x0c->unk0x00; i++) {
				READ_NUMBER(value, vertex, u)
				value += b[0];
				WRITE_NUMBER(vertex, u, value)
				READ_NUMBER(value, vertex, v)
				value += c[0];
				WRITE_NUMBER(vertex, v, value)
				vertex += size;
			}
		}
		else {
			for (i = 0; i < unk0x70; i++)
				unk0x74[i]->FUN_00865370(0, b, c);
		}
		break;
	case -999:
		unk0x64 = 1;
		break;
	case 2:
		count = unk0x0c->unk0x00;
		for (i = 0; i < count; i++) {
			value = *b++;
			WRITE_NUMBER(vertex, x, value)
			value = *b++;
			WRITE_NUMBER(vertex, y, value)
			value = *b++;
			WRITE_NUMBER(vertex, z, value)
			vertex += size;
		}
		break;
	case 4:
		count = unk0x0c->unk0x00;
		for (i = 0; i < count; i++) {
			READ_NUMBER(number, vertex, color)
			number = (rand() % 255 << 24) + (number & 0xffffff);
			WRITE_NUMBER(vertex, color, number)
			vertex += size;
		}
		break;
	case 3:
		count = unk0x0c->unk0x00;
		alpha = (int) b[0] << 24;
		for (i = 0; i < count; i++) {
			READ_NUMBER(number, vertex, color)
			number = (number & 0xffffff) + alpha;
			WRITE_NUMBER(vertex, color, number)
			vertex += size;
		}
		break;
	case 5:
		count = unk0x0c->unk0x00;
		for (i = 0; i < count; i++) {
			int red, green, blue;

			READ_NUMBER(number, vertex, color)
			number &= 0xff000000;
			red = (int) b[0];
			green = red;
			blue = red;
			if ((int) c[0])
				red += rand() % (int) c[0];
			if ((int) c[1])
				green += rand() % (int) c[1];
			if ((int) c[2])
				blue += rand() % (int) c[2];
			number += (((red << 8) + green) << 8) + blue;
			WRITE_NUMBER(vertex, color, number)
			vertex += size;
		}
		break;
	case 30:
		axis = (int) b[0];
		low = 1e30f;
		high = -1e30f;
		count = unk0x0c->unk0x00;
		for (i = 0; i < count; i++) {
			switch (axis) {
			default:
				READ_NUMBER(value, vertex, z)
				break;
			case 1:
				READ_NUMBER(value, vertex, y)
				break;
			case 0:
				READ_NUMBER(value, vertex, x)
				break;
			}
			if (value > high)
				high = value;
			if (value < low)
				low = value;
			vertex += size;
		}
		range = high - low;
		vertex = vertices;
		for (i = 0; i < count; i++) {
			switch (axis) {
			default:
				READ_NUMBER(value, vertex, z)
				break;
			case 1:
				READ_NUMBER(value, vertex, y)
				break;
			case 0:
				READ_NUMBER(value, vertex, x)
				break;
			}
			alpha = (int) ((unsigned int) (int) ((1.0f - (value - low) / range) * c[0] * 255.0f) << 24);
			READ_NUMBER(number, vertex, color)
			number = (number & 0xffffff) | alpha;
			WRITE_NUMBER(vertex, color, number)
			vertex += size;
		}
		break;
	case 21:
		count = unk0x0c->unk0x00;
		for (i = 0; i < count; i++) {
			READ_NUMBER(value, vertex, v)
			number = 0xffffff;
			if (value >= 0.2f)
				number = 0xffffffff;
			WRITE_NUMBER(vertex, color, number)
			vertex += size;
		}
		break;
	case 20:
		for (i = 0; i < unk0x0c->unk0x00; i++) {
			READ_NUMBER(number, vertex, color)
			number = *(int*) b;
			WRITE_NUMBER(vertex, color, number)
			vertex += size;
		}
		break;
	case 99:
		for (i = 0; i < unk0x0c->unk0x00; i++) {
			READ_NUMBER(value, vertex, u)
			value += b[0];
			if (value > 2.0f)
				value -= 2.0f;
			if (value < 0.0f)
				value += 2.0f;
			WRITE_NUMBER(vertex, u, value)
			vertex += size;
		}
		break;
	case 5698: {
		struct sUnk008620c0* part = &unk0x28[(int) b[0]];
		char* to;
		float moved;

		for (j = 0; j < unk0x24; j++) {
			for (i = part->unk0x08; i < part->unk0x08 + part->unk0x0c; i++) {
				to = vertices + i * size;
				READ_NUMBER(moved, to, v)
				moved += c[0];
				WRITE_NUMBER(to, v, moved)
			}
		}
		break;
	}
	case 101: {
		float across, down;

		count = unk0x0c->unk0x00;
		for (i = 0; i < count; i++) {
			across = ((struct sUnk00970060*) unk0x20)[i].unk0x00;
			down = ((struct sUnk00970060*) unk0x20)[i].unk0x04;
			WRITE_NUMBER(vertex, u, across)
			WRITE_NUMBER(vertex, v, down)
			vertex += size;
		}
		break;
	}
	}
	unk0x0c->FUN_0040f8d0();
}

// FUNCTION: ISLAND2 0x00865bb0
void cUnk8620c0::FUN_00865bb0(int a)
{
	switch (a) {
	default:
		FUN_00407ba0(3);
		break;
	case 'b':
		FUN_00407ba0(6);
		break;
	case 'c':
		FUN_00407ba0(6);
		break;
	case 'a':
		FUN_00407ba0(16);
		break;
	}
}

// FUNCTION: ISLAND2 0x00865bf0
void cUnk8620c0::FUN_00865bf0()
{
	struct Matrix4 m;

	if (unk0x0c->unk0x08 != (D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX2))
		unk0x0c->FUN_0040f8e0(D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX2, (void**) &unk0x1c);
	m.m[0][0] = 0.5f;
	m.m[0][1] = 0.0f;
	m.m[0][2] = 0.0f;
	m.m[0][3] = 0.0f;
	m.m[1][0] = 0.0f;
	m.m[1][1] = 0.5f;
	m.m[1][2] = 0.0f;
	m.m[1][3] = 0.0f;
	m.m[2][0] = 0.0f;
	m.m[2][1] = 0.0f;
	m.m[2][2] = 1.0f;
	m.m[2][3] = 0.0f;
	m.x = 0.5f;
	m.y = 0.5f;
	m.z = 0.0f;
	m.w = 1.0f;
	FUN_0040a8f0(g_unk0x00976078->SetTransform(D3DTRANSFORMSTATE_TEXTURE0, (LPD3DMATRIX) &m));
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2));
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACENORMAL));
}

// FUNCTION: ISLAND2 0x00865cf0
void cUnk8620c0::FUN_00865cf0()
{
	struct Matrix4 m;

	m.m[0][0] = 1.0f;
	m.m[0][1] = 0.0f;
	m.m[0][2] = 0.0f;
	m.m[0][3] = 0.0f;
	m.m[1][0] = 0.0f;
	m.m[1][1] = -1.0f;
	m.m[1][2] = 0.0f;
	m.m[1][3] = 0.0f;
	m.m[2][0] = 0.0f;
	m.m[2][1] = 0.0f;
	m.m[2][2] = 1.0f;
	m.m[2][3] = 0.0f;
	m.x = 0.0f;
	m.y = 0.0f;
	m.z = 0.0f;
	m.w = 1.0f;
	FUN_0040a8f0(g_unk0x00976078->SetTransform(D3DTRANSFORMSTATE_TEXTURE0, (LPD3DMATRIX) &m));
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE));
	FUN_0040a8f0(g_unk0x00976078->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0));
}

// FUNCTION: ISLAND2 0x00865dd0
void FUN_00865dd0()
{
}
