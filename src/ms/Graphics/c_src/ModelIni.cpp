#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <d3d.h>

#include "FileLayout.h"
#include "ModelIni.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "unk0040f790.h"
#include "unk00421f40.h"
#include "unk00862050.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Graphics\\c_src\\ModelIni.cpp"

#define COORDINATE_SCALE 512.0f
#define COORDINATE_MASK 0x3ff
#define COORDINATE_SIGN 0x200

// The vertices as they are in the vertex buffers of each kind.
#define VERTEX(i) ((struct sUnk00863530*) unk0x08)[i]
#define COLOURED(i) ((struct sUnk00863440*) unk0x08)[i]

const struct FilePart g_meshParts[2] = {FILE_PART(0, struct sUnk008620c0, unk0x00), FILE_POINTER(0x10, struct sUnk008620c0, unk0x10)};

struct Matrix4 g_unk0x008929d0 = {
	{{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}}
};

// A mesh from arrays that exist.
// FUNCTION: ISLAND2 0x008693d0
cUnk8620c0::cUnk8620c0(struct sUnk008620c0* a, D3DVERTEX* b, unsigned short* c, int d, int e, int f, struct Vector3* g, int* h, int* i, char* j)
{
	FUN_00869a80();
	unk0x28 = a;
	unk0x08 = b;
	unk0x14 = c;
	unk0x10 = f;
	unk0x24 = d;
	unk0x04 = e;
	unk0x40 = (char*) FUN_0041c028(strlen(j) + 1, 1, FILE_NAME, 124);
	strcpy(unk0x40, j);
	if (g) {
		unk0x6c = (struct Vector3*) FUN_0041c028(8 * sizeof(struct Vector3), 1, FILE_NAME, 128);
		memcpy(unk0x6c, g, 8 * sizeof(struct Vector3));
	}
	if (h)
		memcpy(unk0x44, h, sizeof(unk0x44));
	if (i)
		memcpy(unk0x50, i, sizeof(unk0x50));
}

// A mesh from several files, each of which becomes one bone. The totals start with what is on the stack.
// Unproven: the loop that keeps the result of the read and tests it twice
// FUNCTION: ISLAND2 0x008694c0
cUnk8620c0::cUnk8620c0(int a, char** b)
{
	FILE* fp;
	int read;
	int tag;
	int n;
	int vertices = 0;
	int first = UNSET_INT;
	int indices = 0;
	int weights = 0;
	struct sUnk00869bd0* from;
	struct sUnk00863530* vertex;
	unsigned short* list;
	struct sUnk0086b0e0* bones;
	int i;
	int j;

	FUN_00869a80();
	for (i = 0; i < a; i++) {
		fp = FUN_0041db33(b[i], "rb", FILE_NAME, 156);
		read = 1;
		while (read) {
			read = FUN_0041d640(&tag, 1, 4, fp);
			if (read) {
				switch (tag) {
				case 'LWVS':
					unk0x00 = 1;
					FUN_0041d640(&n, 1, 4, fp);
					unk0x34 = n;
					unk0x30 = (struct sUnk0086b0e0*) FUN_0041c028(n * sizeof(struct sUnk0086b0e0), 1, FILE_NAME, 166);
					FUN_0041d640(unk0x30, n, sizeof(struct sUnk0086b0e0), fp);
					break;
				case 'LWVA':
					FUN_0041d640(&n, 1, 4, fp);
					unk0x38 = n;
					unk0x3c = (struct sUnk0086b870*) FUN_0041c028(n * sizeof(struct sUnk0086b870), 1, FILE_NAME, 172);
					FUN_0041d640(unk0x3c, n, sizeof(struct sUnk0086b870), fp);
					break;
				case '2WVA':
					FUN_0041d640(&n, 1, 4, fp);
					unk0x38 = n;
					unk0x3c = (struct sUnk0086b870*) FUN_0041c028(n * sizeof(struct sUnk0086b870), 1, FILE_NAME, 178);
					FUN_0041d640(unk0x3c, n, sizeof(struct sUnk0086b870), fp);
					break;
				case 'LTRV':
					FUN_0041d640(&n, 1, 4, fp);
					from = (struct sUnk00869bd0*) FUN_0041c028(n * sizeof(struct sUnk00869bd0), 1, FILE_NAME, 183);
					FUN_0041d640(from, sizeof(struct sUnk00869bd0), n, fp);
					if (!unk0x08)
						unk0x08 = (D3DVERTEX*) FUN_0041c028(n * sizeof(struct sUnk00863530), 1, FILE_NAME, 187);
					else {
						vertex = (struct sUnk00863530*) FUN_0041c028((vertices + n) * sizeof(struct sUnk00863530), 1, FILE_NAME, 189);
						memcpy(vertex, unk0x08, vertices * sizeof(struct sUnk00863530));
						FUN_0041c050(unk0x08);
						unk0x08 = (D3DVERTEX*) vertex;
					}
					for (j = 0; j < n; j++) {
						VERTEX(vertices + j).unk0x00.x = from[j].unk0x00.x;
						VERTEX(vertices + j).unk0x00.y = from[j].unk0x00.y;
						VERTEX(vertices + j).unk0x00.z = from[j].unk0x00.z;
						VERTEX(vertices + j).unk0x0c.x = from[j].unk0x0c.x;
						VERTEX(vertices + j).unk0x0c.y = from[j].unk0x0c.y;
						VERTEX(vertices + j).unk0x0c.z = from[j].unk0x0c.z;
						*(struct sUnk008694c0*) &VERTEX(vertices + j).unk0x18 = from[j].unk0x1c[0];
						*(struct sUnk008694c0*) &VERTEX(vertices + j).unk0x20 = from[j].unk0x1c[1];
					}
					FUN_0041c050(from);
					vertices += n;
					if (!unk0x30)
						unk0x30 = (struct sUnk0086b0e0*) FUN_0041c028(n * sizeof(struct sUnk0086b0e0), 1, FILE_NAME, 210);
					else {
						bones = (struct sUnk0086b0e0*) FUN_0041c028((n + weights) * sizeof(struct sUnk0086b0e0), 1, FILE_NAME, 213);
						memcpy(bones, unk0x30, weights * sizeof(struct sUnk0086b0e0));
						FUN_0041c050(unk0x30);
						unk0x30 = bones;
					}
					for (j = weights; j < weights + n; j++) {
						unk0x30[j].unk0x00 = i;
						unk0x30[j].unk0x04 = 1.0f;
					}
					weights += n;
					break;
				case 'LDNI':
					FUN_0041d640(&n, 1, 4, fp);
					if (!unk0x14)
						unk0x14 = (unsigned short*) FUN_0041c028(n * sizeof(unsigned short), 1, FILE_NAME, 228);
					else {
						list = (unsigned short*) FUN_0041c028((indices + n) * sizeof(unsigned short), 1, FILE_NAME, 231);
						memcpy(list, unk0x14, indices * sizeof(unsigned short));
						FUN_0041c050(unk0x14);
						unk0x14 = list;
					}
					FUN_0041d640(&unk0x14[indices], sizeof(unsigned short), n, fp);
					if (indices) {
						for (j = 0; j < n; j++)
							unk0x14[indices + j] += first;
					}
					indices += n;
					break;
				}
			}
		}
		FUN_0041dbd9(fp, FILE_NAME, 248);
		first = vertices;
	}
	unk0x0c = new (FILE_NAME, 267) cUnk40f790(vertices, unk0x08, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2);
	unk0x28 = (struct sUnk008620c0*) FUN_0041c028(sizeof(struct sUnk008620c0), 1, FILE_NAME, 268);
	unk0x28->unk0x08 = 0;
	unk0x28->unk0x0c = first;
	unk0x28->unk0x10 = unk0x14;
	unk0x28->unk0x04 = indices;
	unk0x34 = weights;
	unk0x38 = 0;
	unk0x24 = 1;
	unk0x80 = (struct Matrix4*) FUN_0041c028(a * sizeof(struct Matrix4), 1, FILE_NAME, 276);
	for (i = 0; i < a; i++)
		unk0x80[i] = g_unk0x008929d0;
	unk0x7c = a;
	unk0x00 = 1;
}

// FUNCTION: ISLAND2 0x00869a80
void cUnk8620c0::FUN_00869a80()
{
	unk0x44[0] = unk0x44[1] = unk0x44[2] = 0;
	unk0x50[0] = unk0x50[1] = unk0x50[2] = 0;
	unk0x78 = 0;
	unk0x00 = 0;
	unk0x0c = 0;
	unk0x10 = 0;
	unk0x14 = 0;
	unk0x24 = 0;
	unk0x28 = 0;
	unk0x2c = 0;
	unk0x34 = 0;
	unk0x38 = 0;
	unk0x30 = 0;
	unk0x3c = 0;
	unk0x08 = 0;
	unk0x7c = 0;
	unk0x80 = 0;
	unk0x74 = 0;
	unk0x04 = 0;
	unk0x6c = 0;
	unk0x70 = 0;
	unk0x40 = 0;
	unk0x5c = 0;
	unk0x8c = 0;
	unk0x60 = 0;
	unk0x68 = 0;
	unk0x64 = 0;
	unk0x20 = 0;
}

// Packs a vector into 10 bits for each coordinate.
// Unproven: the second local, which holds each coordinate before it is shifted, and n starting at 0. Without them the compiler joins the shifts.
// FUNCTION: ISLAND2 0x00869af0
int FUN_00869af0(struct Vector3* a)
{
	int n = 0;
	int coordinate;

	coordinate = (int) (a->x * COORDINATE_SCALE) & COORDINATE_MASK;
	n |= coordinate << 20;
	coordinate = (int) (a->y * COORDINATE_SCALE) & COORDINATE_MASK;
	n |= coordinate << 10;
	coordinate = (int) (a->z * COORDINATE_SCALE) & COORDINATE_MASK;
	n |= coordinate;
	return n;
}

// The opposite.
// FUNCTION: ISLAND2 0x00869b40
void FUN_00869b40(struct Vector3* a, unsigned int b)
{
	int n;

	n = b & COORDINATE_MASK;
	if (n & COORDINATE_SIGN)
		n |= ~COORDINATE_MASK;
	a->z = n * (1.0f / COORDINATE_SCALE);
	n = (b >> 10) & COORDINATE_MASK;
	if (n & COORDINATE_SIGN)
		n |= ~COORDINATE_MASK;
	a->y = n * (1.0f / COORDINATE_SCALE);
	n = (b >> 20) & COORDINATE_MASK;
	if (n & COORDINATE_SIGN)
		n |= ~COORDINATE_MASK;
	a->x = n * (1.0f / COORDINATE_SCALE);
}

// The four bytes of a colour as Direct3D wants them.
inline int Pack(unsigned char r, unsigned char g, unsigned char b, int a)
{
	return (((((a << 8) + r) << 8) + g) << 8) + b;
}

// A mesh from its file.
// Unproven: the opaque alpha as a local with a first value. With the constant in the call, nine addresses have their operands the other way round.
// FUNCTION: ISLAND2 0x00869bd0
cUnk8620c0::cUnk8620c0(FILE* a, const char* b)
{
	char text[256];
	int read;
	int tag;
	int n;
	struct sUnk00869bd0* from = 0;
	float light;
	unsigned char red;
	unsigned char green;
	unsigned char blue;
	unsigned char alpha = 0xff;
	struct Vector3 place[3];
	int i;

	FUN_00869a80();
	unk0x40 = (char*) FUN_0041c028(strlen(b) + 1, 1, FILE_NAME, 366);
	strcpy(unk0x40, b);
	read = 1;
	while (read) {
		read = FUN_0041d640(&tag, 1, 4, a);
		if (read) {
			switch (tag) {
			case 'BIMC':
				unk0x6c = (struct Vector3*) FUN_0041c028(8 * sizeof(struct Vector3), 1, FILE_NAME, 373);
				FUN_0041d640(unk0x50, 1, 12, a);
				FUN_0041d640(unk0x6c, 8, sizeof(struct Vector3), a);
				break;
			case '2WVS':
				FUN_0041d640(&n, 1, 4, a);
				FUN_0041d994(a, n * 8, SEEK_CUR);
				break;
			case 'LWVS':
				unk0x00 = 1;
				FUN_0041d640(&n, 1, 4, a);
				unk0x34 = n;
				unk0x30 = (struct sUnk0086b0e0*) FUN_0041c028(n * sizeof(struct sUnk0086b0e0), 1, FILE_NAME, 390);
				FUN_0041d640(unk0x30, n, sizeof(struct sUnk0086b0e0), a);
				break;
			case 'LWVA':
				FUN_0041d640(&n, 1, 4, a);
				unk0x38 = n;
				unk0x3c = (struct sUnk0086b870*) FUN_0041c028(n * sizeof(struct sUnk0086b870), 1, FILE_NAME, 396);
				FUN_0041d640(unk0x3c, n, sizeof(struct sUnk0086b870), a);
				break;
			case '2WVA':
				FUN_0041d640(&n, 1, 4, a);
				unk0x38 = n;
				unk0x3c = (struct sUnk0086b870*) FUN_0041c028(n * sizeof(struct sUnk0086b870), 1, FILE_NAME, 402);
				FUN_0041d640(unk0x3c, n, sizeof(struct sUnk0086b870), a);
				break;
			case 'STRV':
				FUN_0041d640(&n, 1, 4, a);
				unk0x08 = (D3DVERTEX*) FUN_0041c028(n * sizeof(D3DVERTEX), 1, FILE_NAME, 407);
				FUN_0041d640(unk0x08, sizeof(D3DVERTEX), n, a);
				unk0x04 = n;
				if (!g_unk0x00979c8c)
					unk0x0c = new (FILE_NAME, 411) cUnk40f790(n, unk0x08, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2);
				break;
			case 'LTRE':
				FUN_0041d640(&n, 1, 4, a);
				unk0x08 = (D3DVERTEX*) FUN_0041c028(n * sizeof(D3DVERTEX), 1, FILE_NAME, 416);
				from = (struct sUnk00869bd0*) FUN_0041c028(n * sizeof(struct sUnk00869bd0), 1, FILE_NAME, 417);
				FUN_0041d640(from, sizeof(struct sUnk00869bd0), n, a);
				for (i = 0; i < n; i++) {
					COLOURED(i).unk0x00 = from[i].unk0x00.x;
					COLOURED(i).unk0x04 = from[i].unk0x00.y;
					COLOURED(i).unk0x08 = from[i].unk0x00.z;
					COLOURED(i).unk0x0c = Pack(from[i].unk0x18 & 0xff, (from[i].unk0x18 >> 8) & 0xff, (from[i].unk0x18 >> 16) & 0xff, from[i].unk0x18 >> 24);
					light = -(from[i].unk0x0c.x * 0.5774f) + -(from[i].unk0x0c.y * -0.5774f) + -(from[i].unk0x0c.z * 0.5774f);
					if (light < 0.05f)
						light = 0.05f;
					blue = (unsigned char) (light * 240.0f);
					green = (unsigned char) (light * 240.0f);
					red = (unsigned char) (light * 255.0f);
					COLOURED(i).unk0x0c = Pack(red, green, blue, alpha);
					*(struct sUnk008694c0*) &COLOURED(i).unk0x10 = from[i].unk0x1c[0];
					*(struct sUnk008694c0*) &COLOURED(i).unk0x18 = from[i].unk0x1c[1];
				}
				unk0x04 = n;
				if (!g_unk0x00979c8c)
					unk0x0c = new (FILE_NAME, 447) cUnk40f790(n, unk0x08, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2);
				break;
			case 'TREV':
				FUN_0041d640(&n, 1, 4, a);
				unk0x08 = (D3DVERTEX*) FUN_0041c028(n * sizeof(D3DVERTEX), 1, FILE_NAME, 453);
				unk0x1c = (struct Vector3*) FUN_0041c028(n * sizeof(struct Vector3), 1, FILE_NAME, 454);
				unk0x18 = FUN_0041c028(n * sizeof(struct Vector3), 1, FILE_NAME, 455);
				FUN_0041d640(unk0x08, sizeof(D3DVERTEX), n, a);
				FUN_0041d640(unk0x1c, sizeof(struct Vector3), n, a);
				unk0x04 = n;
				if (!g_unk0x00979c8c && n)
					unk0x0c = new (FILE_NAME, 460) cUnk40f790(n, unk0x08, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2);
				break;
			case 'LTRV':
				FUN_0041d640(&n, 1, 4, a);
				unk0x08 = (D3DVERTEX*) FUN_0041c028(n * sizeof(D3DVERTEX), 1, FILE_NAME, 465);
				from = (struct sUnk00869bd0*) FUN_0041c028(n * sizeof(struct sUnk00869bd0), 1, FILE_NAME, 466);
				FUN_0041d640(from, sizeof(struct sUnk00869bd0), n, a);
				unk0x1c = (struct Vector3*) FUN_0041c028(n * sizeof(struct Vector3), 1, FILE_NAME, 468);
				unk0x18 = FUN_0041c028(n * sizeof(struct Vector3), 1, FILE_NAME, 469);
				for (i = 0; i < n; i++) {
					COLOURED(i).unk0x00 = from[i].unk0x00.x;
					COLOURED(i).unk0x04 = from[i].unk0x00.y;
					COLOURED(i).unk0x08 = from[i].unk0x00.z;
					unk0x1c[i] = from[i].unk0x0c;
					COLOURED(i).unk0x0c = 0xffffffff;
					*(struct sUnk008694c0*) &COLOURED(i).unk0x10 = from[i].unk0x1c[0];
					*(struct sUnk008694c0*) &COLOURED(i).unk0x18 = from[i].unk0x1c[1];
				}
				unk0x04 = n;
				if (!g_unk0x00979c8c && n)
					unk0x0c = new (FILE_NAME, 487) cUnk40f790(n, unk0x08, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2);
				break;
			case 'LDNI':
				FUN_0041d640(&n, 1, 4, a);
				unk0x14 = (unsigned short*) FUN_0041c028(n * sizeof(unsigned short), 1, FILE_NAME, 491);
				FUN_0041d640(unk0x14, sizeof(unsigned short), n, a);
				for (i = 0; i < n; i++) {
					if (unk0x14[i] >= unk0x04)
						sprintf(text, "%s has invalid index value", b);
				}
				unk0x10 = n;
				break;
			case 'LPRG':
				FUN_0041d640(&n, 1, 4, a);
				unk0x24 = n;
				unk0x28 = (struct sUnk008620c0*) FUN_0041c028(n * sizeof(struct sUnk008620c0), 1, FILE_NAME, 504);
				unk0x2c = (struct sUnk0086a6b0*) FUN_0041c028(n * sizeof(struct sUnk0086a6b0), 1, FILE_NAME, 505);
				memset(unk0x2c, 0, n * sizeof(struct sUnk0086a6b0));
				for (i = 0; i < n; i++) {
					char data[MESH_PART_SIZE];

					FUN_0041d640(data, MESH_PART_SIZE, 1, a);
					ReadLayout(&unk0x28[i], data, MESH_PART_SIZE, g_meshParts, PART_COUNT(g_meshParts));
				}
				unk0x68 = (int*) FUN_0041c028(n * sizeof(int), 1, FILE_NAME, 508);
				memset(unk0x68, 0, n * sizeof(int));
				for (i = 0; i < n; i++) {
					if (!(unk0x28[i].unk0x00 & 0x80)) {
						unk0x28[i].unk0x02 = i;
						unk0x28[i].unk0x01 = 0;
						unk0x28[i].unk0x03 = (char) 0xff;
						unk0x28[i].unk0x00 |= 0x80;
					}
					unk0x2c[i].unk0x04 = FUN_0041c028(unk0x28[i].unk0x04 / 3, 1, FILE_NAME, 517);
					unk0x28[i].unk0x10 = &unk0x14[(intptr_t) unk0x28[i].unk0x10];
				}
				break;
			case 'MOTG':
				FUN_0041d640(&n, 1, 4, a);
				for (i = 0; i < n; i++) {
					FUN_0041d640(&unk0x2c[i].unk0x0c, 4, 1, a);
					unk0x2c[i].unk0x0c++;
				}
				break;
			case 'LTAM':
				FUN_0041d640(&unk0x7c, 1, 4, a);
				unk0x80 = (struct Matrix4*) FUN_0041c028(unk0x7c * sizeof(struct Matrix4), 1, FILE_NAME, 531);
				for (i = 0; i < unk0x7c; i++) {
					FUN_0041d640(place, 4, 9, a);
					FUN_00422342(&unk0x80[i], place[1].x, place[1].y, place[1].z, place[0].x, place[0].y, place[0].z, place[2].x, place[2].y, place[2].z);
				}
				break;
			case 'TESV':
				FUN_0041d994(a, 32, SEEK_CUR);
				FUN_0041d640(&n, 1, 4, a);
				FUN_0041d994(a, n * 4, SEEK_CUR);
				break;
			}
		}
	}
	if (from)
		FUN_0041c050(from);
	if (!unk0x00 && !g_unk0x00979c8c) {
		FUN_0041c050(unk0x08);
		unk0x08 = 0;
	}
}
