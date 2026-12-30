#ifndef COLLISION_H
#define COLLISION_H

#include "unk00401a20.h"
#include "vector.h"

// The parameters of FUN_00428210 as one structure.
struct sUnk00428ab0 {
	struct Vector3* unk0x00;
	struct Vector3* unk0x04;
	struct Vector3* unk0x08;
	struct Vector3* unk0x0c;
	int unk0x10;
	float unk0x14;
	float unk0x18;
};

struct sUnk004277b0;
struct sUnk00426c20;

// The contents of a collision file.
struct sUnk00426310 {
	int unk0x00;
	struct sUnk004277b0* unk0x04;
	int unk0x08;
	struct Vector3 unk0x0c;
	struct Vector3 unk0x18;
	float unk0x24;
	int unk0x28;
	int* unk0x2c;
	struct Vector3 unk0x30;
	int unk0x3c;
	int unk0x40;
	int unk0x44;
	struct sUnk00426c20* unk0x48;
	int unk0x4c;
	float unk0x50;
	float unk0x54;
	struct Vector3 unk0x58;
};

// How an actor collides: sUnk00401b8e.unk0x58. The same as sUnk00426310, so its pointers are at the same places.
struct sUnk00429720 {
	int unk0x00;
	void* unk0x04;
	int unk0x08;
	struct Vector3 unk0x0c;
	struct Vector3 unk0x18;
	float unk0x24;
	int unk0x28;
	void* unk0x2c;
	int unk0x30;
	int unk0x34;
	int unk0x38;
	int unk0x3c;
	int unk0x40;
	int unk0x44;
	void* unk0x48;
	int unk0x4c;
	float unk0x50;
	int unk0x54;
	struct Vector3 unk0x58;
};

// GLOBAL: ISLAND2 0x009d0cf4
extern int g_unk0x009d0cf4;

intptr_t FUN_00426310(const char* name);
intptr_t FUN_004266a0(const char* name);
void FUN_00429580(struct sUnk00401b8e* a);
struct sUnk00401b8e* FUN_00428210(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, struct Vector3* e, int f, float g, float h);
struct sUnk00401b8e* FUN_00428a30(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, struct Vector3* e, int f);
struct sUnk00401b8e* FUN_00428a60(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c, struct Vector3* d, struct Vector3* e, int f);
int FUN_00428ab0(struct sUnk00401b8e* a, struct sUnk00428ab0* b, int c);
float FUN_00429590(struct Vector3* a, struct Vector3* b);
struct Vector3 FUN_00429620();
void FUN_00429650();
int FUN_00429510(struct sUnk00401b8e* a, struct Vector3* b, struct Vector3* c);
int FUN_00429560();
struct sUnk00401b8e* FUN_00429570();

#endif
