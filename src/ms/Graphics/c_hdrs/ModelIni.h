#ifndef MODELINI_H
#define MODELINI_H

#include <stdio.h>
#include <windows.h>
#include <d3d.h>

#include "vector.h"

class cUnk40f790;

// A part of a mesh: the triangles that share one material.
struct sUnk008620c0 {
	char unk0x00;
	char unk0x01;
	char unk0x02;			// the texture
	char unk0x03;
	int unk0x04;			// the number of indices
	int unk0x08;			// the first vertex
	int unk0x0c;			// the number of vertices
	unsigned short* unk0x10;	// the indices
};

// The same in a file, with the number of the first index at the end.
#define MESH_PART_SIZE 20
extern const struct FilePart g_meshParts[2];

// The bone that moves a part.
struct sUnk0086a6b0 {
	int unk0x00;
	void* unk0x04;
	int unk0x08;
	int unk0x0c;
};

// A pair of texture coordinates.
struct sUnk008694c0 {
	float unk0x00;
	float unk0x04;
};

// A vertex as the files have it.
struct sUnk00869bd0 {
	struct Vector3 unk0x00;		// position
	struct Vector3 unk0x0c;		// normal
	unsigned int unk0x18;		// colour
	struct sUnk008694c0 unk0x1c[2];
};

// The bone that moves a vertex.
struct sUnk0086b0e0 {
	int unk0x00;			// -1: none
	float unk0x04;			// how much of it
};

// A further bone that moves a vertex.
struct sUnk0086b870 {
	struct Vector3 unk0x00;		// position
	int unk0x0c;			// the vertex
	int unk0x10;			// the bone
	float unk0x14;			// how much of it
};

// GLOBAL: ISLAND2 0x008929d0
extern struct Matrix4 g_unk0x008929d0;

// A mesh.
class cUnk8620c0 {
public:
	cUnk8620c0(struct sUnk008620c0* a, D3DVERTEX* b, unsigned short* c, int d, int e, int f, struct Vector3* g, int* h, int* i, char* j);
	cUnk8620c0(int a, char** b);
	cUnk8620c0(FILE* a, const char* b);
	cUnk8620c0();
	~cUnk8620c0();

	char* FUN_00861d50();
	void FUN_008620c0(int a, float b, float c);
	void FUN_008621d0(int a, float b, float c);
	void FUN_008638c0(D3DVERTEX* a, int b, int c, int d);
	void FUN_00864e00(int a, int b, int c);
	void FUN_00864e60();
	void FUN_00865000(int a);
	void FUN_00865050(char* a, int b);
	void FUN_008651f0(char* a);
	void FUN_00865370(int a, float* b, float* c);
	void FUN_00865bb0(int a);
	void FUN_00865bf0();
	void FUN_00865cf0();
	void FUN_00867de0(struct Matrix4* a, int b);
	void FUN_00869a80();
	void FUN_0086a810(struct sUnk008620c0* a, struct sUnk0086a6b0* b, int c);
	void FUN_0086a860();
	void FUN_0086a900(void* a, int b);
	void FUN_0086ac40(void* a, int b);
	void FUN_0086ae40(int a, int b);
	void FUN_0086b0a0(struct Matrix4* a);
	void FUN_0086b0e0(struct Matrix4* a);
	void FUN_0086b400(struct Matrix4* a);
	void FUN_0086b870(struct Matrix4* a);

	int unk0x00;
	int unk0x04;			// the number of vertices
	D3DVERTEX* unk0x08;
	class cUnk40f790* unk0x0c;
	int unk0x10;			// the number of indices
	unsigned short* unk0x14;
	void* unk0x18;
	struct Vector3* unk0x1c;
	void* unk0x20;
	int unk0x24;			// the number of parts
	struct sUnk008620c0* unk0x28;
	struct sUnk0086a6b0* unk0x2c;
	struct sUnk0086b0e0* unk0x30;
	int unk0x34;
	int unk0x38;
	struct sUnk0086b870* unk0x3c;
	char* unk0x40;			// its name
	int unk0x44[3];
	int unk0x50[3];
	int unk0x5c;
	int unk0x60;
	int unk0x64;
	int* unk0x68;
	struct Vector3* unk0x6c;	// the corners of its box
	int unk0x70;			// the number of meshes it consists of
	class cUnk8620c0** unk0x74;
	int unk0x78;			// the matrices belong to another mesh
	int unk0x7c;			// the number of bones
	struct Matrix4* unk0x80;
	int unk0x84;
	int unk0x88;
	int (*unk0x8c)();
};

int FUN_00869af0(struct Vector3* a);
void FUN_00869b40(struct Vector3* a, unsigned int b);

#endif
