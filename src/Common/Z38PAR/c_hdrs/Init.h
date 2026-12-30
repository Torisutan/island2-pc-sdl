#ifndef INIT_Z38PAR_H
#define INIT_Z38PAR_H

#include "SDText.h"

// The font.
// GLOBAL: ISLAND2 0x05d4e2f4
extern int g_unk0x05d4e2f4;
// The messages of the zone.
// GLOBAL: ISLAND2 0x05d4e2f8
extern struct sUnk00421226* g_unk0x05d4e2f8;
// The music, from FUN_00429eb0.
// GLOBAL: ISLAND2 0x05d4e300
extern class cUnk860c80* g_unk0x05d4e300;

void FUN_006d6ce0(const char* path);
void FUN_006d6d9d(int a);
void FUN_006d6dd6(int a);
void FUN_006d7026();
void FUN_006d7030();
void FUN_006d70a1();
void FUN_006d70b5();

#endif
