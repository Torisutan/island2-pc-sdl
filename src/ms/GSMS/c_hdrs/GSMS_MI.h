#ifndef GSMS_MI_H
#define GSMS_MI_H

#include "vector.h"

class cUnk88d95c;
struct sUnk00401b8e;
struct sUnk00425a90;

// An actor that was attached to another one: its parts and the bone that holds it.
struct sUnk004258d0 {
	int unk0x00;
	int unk0x04;
	struct sUnk00425a90* unk0x08;
	struct Matrix4* unk0x0c;
};

// A mesh, the distance from which it is used, its list of textures and its materials.
struct sUnk00425bb0 {
	int unk0x00;
	float unk0x04;
	void* unk0x08;
	int unk0x0c;
	int unk0x10;
};

// What unk0x04 of an actor points at. FUN_00425a40 allocates an array of them.
struct sUnk00425a90 {
	int unk0x00;
	unsigned int unk0x04;
	void* unk0x08;
	struct sUnk004258d0* unk0x0c;
	struct sUnk00425bb0* unk0x10;
	class cUnk88d95c* unk0x14;
};

struct sUnk00425c70 {
	struct Matrix4* unk0x00;
	int unk0x04;
	int unk0x08;
};

struct sUnk00425f40 {
	struct Vector3 unk0x00;
	struct Vector3 unk0x0c;
	struct Vector3 unk0x18;
};

struct sUnk00425de0 {
	int unk0x00;
	struct sUnk00425f40* unk0x04;
};

void FUN_00425810(void* a, int b);
void FUN_004258b0(struct sUnk00425a90* a, int b, struct Matrix4* c);
void FUN_004258d0(void* a, void* b, int c, int d);
struct Matrix4* FUN_00425a00(struct sUnk00425a90* a, int b);
struct sUnk00425a90* FUN_00425a40(int a);
struct sUnk00425a90* FUN_00425a90(struct sUnk00425a90* a, int b);
void FUN_00425b80(struct sUnk00425a90* a, int b, void* c, void* d);
void FUN_00425bb0(void* a, int b, void* c, int d, int e, float f, int g);
void FUN_00425c10(int a);
void FUN_00425c20(float a);
struct sUnk00425de0* FUN_00425de0(char* name);
void FUN_00425f10(struct sUnk00425de0** a);
void FUN_00425f40(struct sUnk00425de0* a, struct Matrix4* b, float c);
void* FUN_00426100(struct sUnk00425a90* a, int b);
void* FUN_00426120(struct sUnk00425a90* a, int b);
void FUN_00426140(void* a, struct Matrix4* b, void* c, int d);
void FUN_00426170(struct sUnk00425a90* a, int b, int c, int* d, int e);
void FUN_00425aa0(unsigned int a, struct sUnk00425a90* b);
void FUN_00425910(struct sUnk00425a90* a, int b);
void FUN_00425930(struct sUnk00401b8e* a, struct sUnk00401b8e* b, int c, int d);
void FUN_00425960(struct sUnk00401b8e* a, struct sUnk00401b8e* b, int c);
void FUN_004259c0(struct sUnk00425a90* a);
int FUN_004259e0(struct sUnk00425a90* a);
void FUN_00425af0(struct sUnk00425a90* a, int b, void* c);
void FUN_00425b10(struct sUnk00425a90* a, int b, int c);
int FUN_00425b30(struct sUnk00425a90* a, int b);
void FUN_00425b50(struct sUnk00425a90* a, int b, int c);
void FUN_00425b70(struct sUnk00425a90* a, int b);
void FUN_00425c50(struct sUnk00425c70* a);
struct sUnk00425c70* FUN_00425c70(const char* name);

#endif
