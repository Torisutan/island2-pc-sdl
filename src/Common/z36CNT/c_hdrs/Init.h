#ifndef INIT_Z36CNT_H
#define INIT_Z36CNT_H

#include "SDText.h"
#include "vector.h"

// GLOBAL: ISLAND2 0x05d4e218
extern int g_unk0x05d4e218;
// The score that is shown.
// GLOBAL: ISLAND2 0x05d4e21c
extern int g_unk0x05d4e21c;
// GLOBAL: ISLAND2 0x05d4e220
extern struct Matrix4 g_unk0x05d4e220;
// The time that is left, in frames.
// GLOBAL: ISLAND2 0x05d4e260
extern float g_unk0x05d4e260;
// GLOBAL: ISLAND2 0x05d4e264
extern int g_unk0x05d4e264;
// GLOBAL: ISLAND2 0x05d4e268
extern int g_unk0x05d4e268;
// GLOBAL: ISLAND2 0x05d4e26c
extern int g_unk0x05d4e26c;
// The font.
// GLOBAL: ISLAND2 0x05d4e270
extern int g_unk0x05d4e270;
// GLOBAL: ISLAND2 0x05d4e274
extern float g_unk0x05d4e274;
// The messages of the zone.
// GLOBAL: ISLAND2 0x05d4e27c
extern struct sUnk00421226* g_unk0x05d4e27c;
// GLOBAL: ISLAND2 0x05d4e280
extern int g_unk0x05d4e280;
// The speed, from 0 to 1.
// GLOBAL: ISLAND2 0x05d4e284
extern float g_unk0x05d4e284;

void FUN_006cf760(const char* path);
void FUN_006cf953(char* name);
void FUN_006cf970(int a);
void FUN_006cfacc();
void FUN_006cfadd();
void FUN_006cfb80();
void FUN_006cfbb9();

#endif
