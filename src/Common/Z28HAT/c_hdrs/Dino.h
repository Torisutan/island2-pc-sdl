#ifndef DINO_Z28HAT_H
#define DINO_Z28HAT_H

#include "unk00401a20.h"

struct sUnk0055d5c0 {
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
	short unk0x42;
	unsigned char unk0x44;
	unsigned char unk0x45;
	unsigned char unk0x46;
	unsigned char unk0x47;
	unsigned char unk0x48;
	unsigned char unk0x49;
	short unk0x4a;
	float unk0x4c;
	intptr_t unk0x50; // the collision model of the winch, or NOT_SET
	int unk0x54;
	unsigned char unk0x58;
	char unk0x59;
	short unk0x5a;
	float unk0x5c;
	int unk0x60;
	int unk0x64;
	unsigned char unk0x68;
	char unk0x69;
	short unk0x6a;
	float unk0x6c; // how long it still blinks before it disappears
};

struct sUnk0055e134 {
	float unk0x00;
	float unk0x04;
	float unk0x08;
	unsigned char unk0x0c;
	unsigned char unk0x0d;
	unsigned char unk0x0e;
	unsigned char unk0x0f;
	unsigned char unk0x10;
	unsigned char unk0x11;
	short unk0x12;
	int unk0x14;
};

// GLOBAL: ISLAND2 0x05d4d218
extern struct Vector3 g_unk0x05d4d218;
// GLOBAL: ISLAND2 0x008ce828
extern struct sUnk0041af55 g_unk0x008ce828;

void FUN_0055d5c0(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
void FUN_0055d68a(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
void FUN_0055d7bc(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_0055d986(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_0055e080(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_0055e09a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_0055e0d6(struct sUnk0041abfe* a, void** b);
int FUN_0055e0fb(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_0055e134(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_0055e31d(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
