#ifndef UNK00414D00_H
#define UNK00414D00_H

#include "SDPad.h"

struct sUnk00421226;

// GLOBAL: ISLAND2 0x00975e80
extern int g_unk0x00975e80;
// GLOBAL: ISLAND2 0x00975e84
extern int g_unk0x00975e84;
// GLOBAL: ISLAND2 0x00975e88
extern struct sUnk0041f9c9 g_unk0x00975e88;

// The size of the screen: 640 at first.
// GLOBAL: ISLAND2 0x0089974c
extern int g_unk0x0089974c;
// 480 at first.
// GLOBAL: ISLAND2 0x00899750
extern int g_unk0x00899750;
// Menus and windows are made of tiles of 24 pixels each way, on a screen of 640 by 480.
#define TILE 24
#define SCREEN_X(x) ((x) * g_unk0x0089974c / 640)
#define SCREEN_Y(y) ((y) * g_unk0x00899750 / 480)
// GLOBAL: ISLAND2 0x00899744
extern int g_unk0x00899744;
// GLOBAL: ISLAND2 0x00899748
extern int g_unk0x00899748;

struct sUnk0086ce26;

const char* FUN_00414d00(const char* a, struct sUnk00421226* b);
void FUN_00414e86(struct sUnk0086ce26* a, int b, int c, int d);
void FUN_00414f08(struct sUnk0086ce26* a, int b, int c, int d, int e, int f);
void FUN_00414faf(struct sUnk0086ce26* a, int b, int c, int d, int e, int f);
void FUN_00415056(struct sUnk0086ce26* a, int b, int c, int d, int e, int f);
void FUN_00415100(struct sUnk0086ce26* a, int b, int c, int d, int e, int f);
void FUN_004151ab(struct sUnk0086ce26* a, int b, int c, int d, int e, int f);
void FUN_0041525d(struct sUnk0086ce26* a, int b, int c, const char* d, int e, int f, int g);
void FUN_004153f4(struct sUnk0086ce26* a, int b, char* c, int d, int e, int f);
int FUN_0041563c(struct sUnk0086ce26* a, int b);
int FUN_004161f5(struct sUnk0086ce26* a, int b);
void FUN_00417c0c(int a);
int FUN_00417c11(struct sUnk0086ce26* a, int b, int c);
void FUN_00418125(struct sUnk0086ce26* a, int b, int c);
int FUN_004183f6(struct sUnk0086ce26* a, int b, int c);
int FUN_00418514(struct sUnk0086ce26* a, int b, int c);
int FUN_004187d5(struct sUnk0086ce26* a, intptr_t* b, int* c, int d);
void FUN_00418c3a(struct sUnk0086ce26* a);
// GLOBAL: ISLAND2 0x009cc4e8
extern struct sUnk00421226* g_unk0x009cc4e8;
// GLOBAL: ISLAND2 0x009cc4ec
extern struct sUnk00421226* g_unk0x009cc4ec;

#endif
