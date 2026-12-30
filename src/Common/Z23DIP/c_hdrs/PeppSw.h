#ifndef PEPPSW_Z23DIP_H
#define PEPPSW_Z23DIP_H

#include "unk00401a20.h"

struct sUnk00579180 {
	struct sUnk0041abfe unk0x00;
	int unk0x14;
	int unk0x18;
	int unk0x1c;
	unsigned char unk0x20;
	struct Vector3 unk0x24;
};

struct sUnk00579e03 {
	struct sUnk0041abfe unk0x00;
	float unk0x14; // the height it starts at
	float unk0x18;
	float unk0x1c;
};

struct sUnk0057a0a6 {
	struct sUnk0041abfe unk0x00;
	int unk0x14;
};

struct sUnk008d2710 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
};

// GLOBAL: ISLAND2 0x008d26c8
extern struct sUnk0041af55 g_unk0x008d26c8;
// GLOBAL: ISLAND2 0x008d26e0
extern struct sUnk0041af55 g_unk0x008d26e0;
// GLOBAL: ISLAND2 0x008d26f8
extern struct sUnk0041af55 g_unk0x008d26f8;
// GLOBAL: ISLAND2 0x008d2710
extern struct sUnk008d2710 g_unk0x008d2710[1];
// GLOBAL: ISLAND2 0x05d4d374
extern class cUnk860c80* g_unk0x05d4d374;

int FUN_00579180(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_00579611(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_00579c05(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_00579c41(struct sUnk0041abfe* a, void** b);
int FUN_00579c66(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_00579ca4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_00579d8c(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_00579e03(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_00579f16(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_00579f30(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_00579f6c(struct sUnk0041abfe* a, void** b);
int FUN_00579f91(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_00579fca(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_0057a076(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_0057a0a6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
struct sUnk0041abfe* FUN_0057a153(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_0057a1ca(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
