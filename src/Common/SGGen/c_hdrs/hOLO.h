#ifndef HOLO_H
#define HOLO_H

#include "unk00401a20.h"
#include "vector.h"

struct sUnk0087de2f {
	struct sUnk0041abfe unk0x00;
	struct {
	} unk0x14;
	struct {
		float unk0x00;
		unsigned char unk0x04; // what it does
		unsigned char unk0x05; // how it appears and disappears
		unsigned char unk0x06;
		char unk0x07; // the letter of the next text
		struct Vector3 unk0x08;
		struct Vector3 unk0x14;
		struct Vector3 unk0x20;
		float unk0x2c; // the size
		float unk0x30;
		float unk0x34;
		char unk0x38[7]; // the name of a text
		char unk0x3f;
		int unk0x40; // the speech that waits for its turn, or -1
	} unk0x18;
};

// GLOBAL: ISLAND2 0x00974f78
extern struct sUnk0041af55 g_unk0x00974f78;

void FUN_0087dc90(const char* a);
void FUN_0087dca6();
void FUN_0087dccc();
void FUN_0087dcdb(struct sUnk00401b8e* a, struct sUnk0087de2f* b, struct sUnk0044406e* c, int d);
int FUN_0087de2f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_0087e076(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_0087e8f0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_0087e91b(struct sUnk0041abfe* a, void** b);
int FUN_0087e939(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_0087e961(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_0087ea13(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
