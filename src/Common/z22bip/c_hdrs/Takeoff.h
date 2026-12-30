#ifndef TAKEOFF_Z22BIP_H
#define TAKEOFF_Z22BIP_H

#include "unk00401a20.h"

struct sUnk007209a4 {
	struct sUnk0041abfe unk0x00;
	int unk0x14;
	int unk0x18;
	float unk0x1c;
	float unk0x20;
	int unk0x24;
	int unk0x28;
	float unk0x2c;
	float unk0x30;
	struct Vector3 unk0x34;
	struct Vector3 unk0x40;
	struct Vector3 unk0x4c;
	struct Vector3 unk0x58;
	int unk0x64;
	int unk0x68;
	struct Matrix4 unk0x6c;
	float unk0xac;
	float unk0xb0;
	int unk0xb4;
	int unk0xb8;
	int unk0xbc;
	int unk0xc0;
	int unk0xc4;
	float unk0xc8;
	float unk0xcc;
	int unk0xd0;
	int unk0xd4;
	int unk0xd8;
	int unk0xdc;
};

struct sUnk00720cfb {
	const char* unk0x00;
};

// GLOBAL: ISLAND2 0x05d507c0
extern struct sUnk007209a4* g_unk0x05d507c0;
// GLOBAL: ISLAND2 0x0090d118
extern struct sUnk0041af55 g_unk0x0090d118;

void FUN_00720630(struct sUnk007209a4* a);
void FUN_0072086e();
int FUN_007209a4(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_00720c44(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_00720c5e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_00720c9a(struct sUnk0041abfe* a, void** b);
int FUN_00720cbf(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_00720cfb(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_00720f4e(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
