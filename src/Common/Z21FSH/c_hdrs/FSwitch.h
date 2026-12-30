#ifndef FSWITCH_Z21FSH_H
#define FSWITCH_Z21FSH_H

#include "unk00401a20.h"

struct sUnk0080e98a;

// The behaviour that lets the player walk or fish.
struct sUnk0080ad16 {
	struct sUnk0041abfe unk0x00;
	struct {
	} unk0x14;
	struct {
	} unk0x15;
};

// A text that blinks.
struct sUnk05d50ff0 {
	int unk0x00; // whether it is used
	char unk0x04[12];
	int unk0x10; // how long it is shown
	int unk0x14; // how long it is hidden
	int unk0x18; // it is shown
	int unk0x1c; // how often it still blinks
	int unk0x20;
	int unk0x24;
	float unk0x28; // the time left
};

// GLOBAL: ISLAND2 0x00949ad8
extern struct sUnk0041af55 g_unk0x00949ad8;
// GLOBAL: ISLAND2 0x05d50ff0
extern struct sUnk05d50ff0 g_unk0x05d50ff0[32];
// GLOBAL: ISLAND2 0x05d51570
extern struct sUnk0080e98a* g_unk0x05d51570;
// Whether g_unk0x05d51570 was looked up.
// GLOBAL: ISLAND2 0x05d51574
extern int g_unk0x05d51574;

void FUN_0080a3c0();
void FUN_0080a3f9(const char* a, int b, int c, int d, int e, int f);
void FUN_0080a4e3(struct sUnk0080ad16* a);
void FUN_0080a690(struct sUnk0080ad16* a);
int FUN_0080a695();
int FUN_0080a6e8();
int FUN_0080a72a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_0080ac62(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_0080ac7c(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_0080acda(struct sUnk0041abfe* a, void** b);
int FUN_0080acfc(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_0080ad16(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_0080ad9f(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
