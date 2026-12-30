#ifndef DINOBABY_Z28HAT_H
#define DINOBABY_Z28HAT_H

#include "unk00401a20.h"

struct sUnk0055c7a8 {
	struct sUnk0041abfe unk0x00;
	struct Vector3 unk0x14;
	float unk0x20;
	float unk0x24;
	float unk0x28;
	struct Vector3 unk0x2c;
	float unk0x38;
	unsigned char unk0x3c;
	unsigned char unk0x3d;
	unsigned char unk0x3e;
	unsigned char unk0x3f;
	unsigned char unk0x40;
	unsigned char unk0x41;
	unsigned char unk0x42;
	char unk0x43;
	float unk0x44;
	intptr_t unk0x48; // the collision model of the winch, or NOT_SET
	float unk0x4c;
	unsigned char unk0x50;
	char unk0x51;
	short unk0x52;
	float unk0x54;
};

struct sUnk0055d3d9 {
	float unk0x00;
	float unk0x04;
	float unk0x08;
};

// GLOBAL: ISLAND2 0x008ce49c
extern float g_unk0x008ce49c;
// GLOBAL: ISLAND2 0x008ce4a0
extern float g_unk0x008ce4a0;
// GLOBAL: ISLAND2 0x008ce4c4
extern float g_unk0x008ce4c4;
// GLOBAL: ISLAND2 0x008ce4c8
extern int g_unk0x008ce4c8;
// GLOBAL: ISLAND2 0x008ce7b8
extern struct sUnk0041af55 g_unk0x008ce7b8;

void FUN_0055c6d0(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
void FUN_0055c7a8(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
void FUN_0055c872(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_0055c9a4(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_0055d325(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_0055d33f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_0055d37b(struct sUnk0041abfe* a, void** b);
int FUN_0055d3a0(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_0055d3d9(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_0055d581(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
