#ifndef INIT_Z40APO_H
#define INIT_Z40APO_H

#include "SDText.h"

// The music, from FUN_00429eb0.
// GLOBAL: ISLAND2 0x05d4fd58
extern class cUnk860c80* g_unk0x05d4fd58;
// The messages of the zone.
// GLOBAL: ISLAND2 0x05d4fd5c
extern struct sUnk00421226* g_unk0x05d4fd5c;
// The font.
// GLOBAL: ISLAND2 0x05d4fd60
extern int g_unk0x05d4fd60;

void FUN_006fb2a0(int a);
void FUN_006fb2dc(const char* path);
void FUN_006fb399(int a);
void FUN_006fb6a6();
void FUN_006fb6b0();
void FUN_006fb732();
void FUN_006fb7e2();

#endif
