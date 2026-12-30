#ifndef LANDING_Z22BIP_H
#define LANDING_Z22BIP_H

#include "unk00401a20.h"

struct sUnk00722dbc {
	struct sUnk0041abfe unk0x00;
	int unk0x14;
	int unk0x18;
	int unk0x1c;
	int unk0x20;
	int unk0x24;
	struct Vector3 unk0x28;
	struct Vector3 unk0x34;
	struct Vector3 unk0x40;
	struct Vector3 unk0x4c;
	struct Vector3 unk0x58;
	struct Vector3 unk0x64;
	struct Vector3 unk0x70;
	int unk0x7c;
	float unk0x80;
	float unk0x84;
};

struct sUnk00723240 {
	const char* unk0x00;
};

// GLOBAL: ISLAND2 0x0090d4a8
extern struct sUnk0041af55 g_unk0x0090d4a8;

void FUN_00722c50(struct sUnk00722dbc* a);
void FUN_00722c55(struct sUnk00401b8e* a, struct sUnk00722dbc* b);
int FUN_00722dbc(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_0072318c(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_007231a6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_007231e2(struct sUnk0041abfe* a, void** b);
int FUN_00723207(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_00723240(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_007233b2(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
