#ifndef SGMFIG_H
#define SGMFIG_H

#include "SDText.h"
#include "unk00401a20.h"
#include "vector.h"

// The first behaviour of a figure; FUN_0087d84e makes it.
struct sUnk0087d84e {
	struct sUnk0041abfe unk0x00;
	float unk0x14;
	float unk0x18;
	unsigned short unk0x1c;
	int unk0x20;
	char unk0x24;
	char unk0x25;
	char unk0x26;
	char unk0x27;
	short unk0x28; // index in g_unk0x00974ea0
	short unk0x2a;
	short unk0x2c;
	short unk0x2e;
	short unk0x30;
	short unk0x32; // an animation
	short unk0x34;
	char unk0x36;
	char unk0x37;
	char unk0x38;
	struct Vector3 unk0x3c;
	float unk0x48;
	int unk0x4c;
	short unk0x50;
	short unk0x52;
	float unk0x54;
	char unk0x58;
	char unk0x59;
	int unk0x5c;
	int unk0x60;
	int unk0x64;
	int unk0x68;
};

// What FUN_0087d84e makes it from.
struct sUnk0087d84eB {
	int unk0x00;
	float unk0x04;
	float unk0x08;
	unsigned short unk0x0c;
	int unk0x10;
	int unk0x14;
	int unk0x18;
	char unk0x1c;
	char unk0x1d;
	char unk0x1e;
	char unk0x1f;
	int unk0x20;
	float unk0x24;
	short unk0x28;
	short unk0x2a;
	short unk0x2c;
};

struct sUnk0087b769 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
	int unk0x0c;
	float unk0x10;
};

// GLOBAL: ISLAND2 0x00974ea0
extern struct sUnk0087b769 g_unk0x00974ea0[6];

int FUN_0087ba30(struct sUnk00401b8e* a, float* b, float c, float d);
// GLOBAL: ISLAND2 0x00974e88
extern struct sUnk0041af55 g_unk0x00974e88;
// What the figure says.
// GLOBAL: ISLAND2 0x05de1f7c
extern char g_unk0x05de1f7c[252];
// GLOBAL: ISLAND2 0x05de207c
extern struct sUnk00401b8e* g_unk0x05de207c;
// GLOBAL: ISLAND2 0x05de20ec
extern int g_unk0x05de20ec;
void FUN_0087b720(const char* a);
void FUN_0087b736();
void FUN_0087b75c(int a);
void FUN_0087b769(int a, int b, int c, int d, int e, float f);
void FUN_0087b7bf(struct sUnk00401b8e* a, struct sUnk00401b8e* b, struct sUnk00401b8e* c);
void FUN_0087b811(struct sUnk00401b8e* a, int b, int c);
void FUN_0087b8df(struct sUnk00401b8e* a, struct sUnk00401b8e* b, struct sUnk00401b8e* c, struct sUnk00401b8e* d);
void FUN_0087b91f();
void FUN_0087b970(struct sUnk00401b8e* a, struct sUnk00401b8e* b, float c);
void FUN_0087b9b0(struct sUnk00401b8e* a, float b);
void FUN_0087b9f9(int a, float b);
void FUN_0087bc66(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c);
int FUN_0087be7c(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c);
int FUN_0087c0a3(struct sUnk00401b8e* a, struct sUnk0087d84e* b, struct sUnk0044406e* c, int d);
int FUN_0087c534(struct Matrix4** a, struct sUnk00401b8e* b);
void FUN_0087c9c0(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c);
void FUN_0087cba2(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c);
void FUN_0087cfff(struct sUnk00401b8e* a, struct sUnk0087d84e* b, int c);
int FUN_0087d310(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_0087d711(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_0087d7d3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_0087d808(struct sUnk0041abfe* a, void** b);
int FUN_0087d826(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_0087d84e(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_0087dc1b(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
