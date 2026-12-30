#ifndef INIT_Z39ASB_H
#define INIT_Z39ASB_H

#include "unk00401a20.h"

// An asteroid: its actor, and how much it turns and moves in a frame.
struct sUnk05d4e4c0 {
	struct sUnk00401b8e* unk0x00;
	float unk0x04;
	float unk0x08;
	float unk0x0c;
	float unk0x10;
	float unk0x14;
};

// GLOBAL: ISLAND2 0x05d4e478
extern int g_unk0x05d4e478[2];
// GLOBAL: ISLAND2 0x05d4e480
extern int g_unk0x05d4e480;
// GLOBAL: ISLAND2 0x05d4e484
extern int g_unk0x05d4e484;
// GLOBAL: ISLAND2 0x05d4e488
extern int g_unk0x05d4e488;
// GLOBAL: ISLAND2 0x05d4e48c
extern int g_unk0x05d4e48c;
// GLOBAL: ISLAND2 0x05d4e490
extern int g_unk0x05d4e490;
// GLOBAL: ISLAND2 0x05d4e494
extern struct sUnk00421226* g_unk0x05d4e494;
// GLOBAL: ISLAND2 0x05d4e498
extern class cUnk860c80* g_unk0x05d4e498;
// GLOBAL: ISLAND2 0x05d4e49c
extern int g_unk0x05d4e49c;
// GLOBAL: ISLAND2 0x05d4e4a4
extern int g_unk0x05d4e4a4;
// GLOBAL: ISLAND2 0x05d4e4a8
extern int g_unk0x05d4e4a8;
// GLOBAL: ISLAND2 0x05d4e4b4
extern int g_unk0x05d4e4b4;
// GLOBAL: ISLAND2 0x05d4e4b8
extern int g_unk0x05d4e4b8;
// GLOBAL: ISLAND2 0x05d4e4c0
extern struct sUnk05d4e4c0 g_unk0x05d4e4c0[256];
// GLOBAL: ISLAND2 0x05d4fcc0
extern int g_unk0x05d4fcc0[2];
// GLOBAL: ISLAND2 0x05d4fcc8
extern int g_unk0x05d4fcc8;
// GLOBAL: ISLAND2 0x05d4fccc
extern int g_unk0x05d4fccc[3];
// GLOBAL: ISLAND2 0x05d4fcd8
extern int g_unk0x05d4fcd8;
// GLOBAL: ISLAND2 0x05d4fce0
extern int g_unk0x05d4fce0;
// GLOBAL: ISLAND2 0x05d4fce4
extern int g_unk0x05d4fce4;
// GLOBAL: ISLAND2 0x05d4fce8
extern int g_unk0x05d4fce8;
// GLOBAL: ISLAND2 0x05d4fcec
extern char g_unk0x05d4fcec[4];

void FUN_006e1780();
void FUN_006e18c0();
void FUN_006e1932();
void FUN_006e1943(unsigned char a);
void FUN_006e1a7f(unsigned char a);
void FUN_006e1b2f();
void FUN_006e1b52();
void FUN_006e1c01(int a);
void FUN_006e1dd0();
void FUN_006e1de1();
void FUN_006e1ea1();
void FUN_006e1ecb();
void FUN_006e1f08(const char* a);

#endif
