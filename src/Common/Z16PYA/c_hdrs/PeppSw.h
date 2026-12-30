#ifndef PEPPSW_Z16PYA_H
#define PEPPSW_Z16PYA_H

#include "unk00401a20.h"

struct sUnk008ef348 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
};

struct sUnk0062ffa0 {
	struct sUnk0041abfe unk0x00;
	int unk0x14;
	int unk0x18;
	int unk0x1c;
	int unk0x20;
	unsigned char unk0x24;
	char unk0x25;
	short unk0x26;
	int unk0x28;
	int unk0x2c;
	unsigned char unk0x30;
	char unk0x31;
	short unk0x32;
	int unk0x34;
};

struct sUnk00630744 {
	struct sUnk0041abfe unk0x00;
	int unk0x14;
};

// GLOBAL: ISLAND2 0x008ef348
extern struct sUnk008ef348 g_unk0x008ef348[1];
// GLOBAL: ISLAND2 0x05d4dafc
extern class cUnk860c80* g_unk0x05d4dafc;
// GLOBAL: ISLAND2 0x008ef318
extern struct sUnk0041af55 g_unk0x008ef318;
// GLOBAL: ISLAND2 0x008ef330
extern struct sUnk0041af55 g_unk0x008ef330;

int FUN_0062ffa0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_00630065(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_00630581(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_006305bd(struct sUnk0041abfe* a, void** b);
int FUN_006305e2(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_00630620(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_00630708(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_00630744(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
struct sUnk0041abfe* FUN_006307f1(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_00630868(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
