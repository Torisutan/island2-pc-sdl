#ifndef PEPPSW_Z14OSD_H
#define PEPPSW_Z14OSD_H

#include "unk00401a20.h"

struct sUnk00603c40 {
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

// GLOBAL: ISLAND2 0x008e7cc8
extern struct sUnk0041af55 g_unk0x008e7cc8;
// GLOBAL: ISLAND2 0x05d4dad0
extern class cUnk860c80* g_unk0x05d4dad0;

int FUN_00603c40(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_00603d13(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_0060422c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_00604268(struct sUnk0041abfe* a, void** b);
int FUN_0060428d(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_006042cb(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_006043c2(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
