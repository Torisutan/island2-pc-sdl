#ifndef GAMELOOP_Z21FSH_H
#define GAMELOOP_Z21FSH_H

struct Matrix4;
struct sUnk00421226;

// 1 or 2 when the game is over.
// GLOBAL: ISLAND2 0x05d50ee0
extern int g_unk0x05d50ee0;
// Moves the camera by hand if set.
// GLOBAL: ISLAND2 0x05d50ee4
extern int g_unk0x05d50ee4;
// The music.
// GLOBAL: ISLAND2 0x05d50ee8
extern class cUnk860c80* g_unk0x05d50ee8;
// The font.
// GLOBAL: ISLAND2 0x05d50ef0
extern int g_unk0x05d50ef0;
// The texts.
// GLOBAL: ISLAND2 0x05d50fd8
extern struct sUnk00421226* g_unk0x05d50fd8;

void FUN_00808fd0();
int FUN_00808fd5(int* a);
void FUN_00808ff1(int* a);
void FUN_00809009(struct Matrix4* a);
int FUN_00809041(int* a);

#endif
