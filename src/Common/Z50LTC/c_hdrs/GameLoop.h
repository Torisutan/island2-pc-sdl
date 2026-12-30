#ifndef GAMELOOP_Z50LTC_H
#define GAMELOOP_Z50LTC_H

#include "vector.h"

// One of the people in the room.
struct sUnk0094c378 {
	int unk0x00;
	int unk0x04; // the number of the actor, or -1 at the end
	const char* unk0x08;
	const char* unk0x0c;
	short unk0x10;
	short unk0x12;
	short unk0x14;
	int unk0x18;
	int unk0x1c; // the index of the sound
	short unk0x20;
};

// GLOBAL: ISLAND2 0x0094c378
extern struct sUnk0094c378 g_unk0x0094c378[27];
// The next level.
// GLOBAL: ISLAND2 0x05d51720
extern int g_unk0x05d51720;
// GLOBAL: ISLAND2 0x05d51724
extern int g_unk0x05d51724;
// GLOBAL: ISLAND2 0x05d51728
extern int g_unk0x05d51728[27];
// GLOBAL: ISLAND2 0x05d51794
extern class cUnk860c80* g_unk0x05d51794;

void FUN_0081d250();
void FUN_0081d255(int* a);
void FUN_0081d26d();
void FUN_0081d272(struct Matrix4* a);
int FUN_0081d2c1();
int FUN_0081d8af(int* a);
void FUN_0081d9e0();
void FUN_0081dbc8();
void FUN_0081de5a(int a);
void FUN_0081e06b();
void FUN_0081e089();
void FUN_0081e0bb();
void FUN_0081e0d6();

#endif
