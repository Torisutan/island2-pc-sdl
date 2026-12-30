#ifndef SDANIM_H
#define SDANIM_H

#include "vector.h"

#include "vector.h"

// 1.0 at first; FUN_0042aa40 sets it. Times 0.03333 it is the time of one frame.
// GLOBAL: ISLAND2 0x008a0850
extern float g_unk0x008a0850;
// GLOBAL: ISLAND2 0x008a0854
extern float g_unk0x008a0854;

// Scales an amount per frame. The value is loaded before the factor in 150 places, which shows its parentheses (docs/matching.md).
#define PER_FRAME(value) ((value) * g_unk0x008a0850)

// 1 or -1: the sign of the x of the bones, FUN_00422d50 sets it.
// GLOBAL: ISLAND2 0x008a0858
extern int g_unk0x008a0858;

struct sUnk009ce258;
struct sUnk00423587;

void FUN_00422d50(int a);
int FUN_00422d71(int a);
void FUN_00422dcf();
void* FUN_00422dff(const char* name);
void FUN_0042308f(void* a);
void* FUN_004230e2(void* a, int b);
void FUN_00423211(void* a);
int FUN_0042324d(void* a, float b);
int FUN_004232a3(void* a, int b, float c);
int FUN_0042332b(void* a);
float FUN_0042333f(void* a);
float FUN_00423353(void* a);
int FUN_0042336a(void* a, float b);
int FUN_00423474(void* a, float b, int c);
int FUN_0042352a(void* a, float b);
void FUN_00423587(struct Matrix4* a, struct sUnk009ce258* b, struct sUnk00423587* c, int d, struct Matrix4* e);
struct sUnk00423587* FUN_00423666(void* a);
int FUN_0042367a(void* a, struct Matrix4* b);
int FUN_0042380e(void* a);
struct Matrix4* FUN_00423822(void* a);
struct Matrix4* FUN_00423858(void* a, int b);
struct Matrix4* FUN_004238af(struct Matrix4* a, struct sUnk009ce258* b, struct sUnk00423587* c, int d);
int FUN_004239bd(struct Matrix4* a, void* b, int c);

#endif
