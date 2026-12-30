#ifndef INIT_Z21FSH_H
#define INIT_Z21FSH_H

#include "vector.h"

// A place to fish.
struct sUnk05d50ef8 {
	int unk0x00; // the actor that marks it
	struct Vector3 unk0x04; // where the player stands
	struct Vector3 unk0x10; // the direction from there to the middle of the water
};

// The actors of the places.
// GLOBAL: ISLAND2 0x009498d8
extern int g_unk0x009498d8[8];
// The actors with the meshes of the fish.
// GLOBAL: ISLAND2 0x009498f8
extern int g_unk0x009498f8[3];
// The way of the fish.
// GLOBAL: ISLAND2 0x00949908
extern struct Vector3 g_unk0x00949908[10];
// The music while a fish is on the line.
// GLOBAL: ISLAND2 0x05d50eec
extern class cUnk860c80* g_unk0x05d50eec;
// GLOBAL: ISLAND2 0x05d50ef8
extern struct sUnk05d50ef8 g_unk0x05d50ef8[8];
// The middle of the water.
// GLOBAL: ISLAND2 0x05d50fe0
extern struct Vector3 g_unk0x05d50fe0;
// GLOBAL: ISLAND2 0x05d50fec
extern char g_unk0x05d50fec[4];

void FUN_008098a0(int a);
void FUN_00809a1c(int a);
void FUN_0080a142();
void FUN_0080a153();
void FUN_0080a1bd();
void FUN_0080a34a();
void FUN_0080a38b();

#endif
