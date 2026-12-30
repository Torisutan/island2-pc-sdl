#ifndef INIT_Z22BIP_H
#define INIT_Z22BIP_H

#include "unk00401a20.h"

struct sUnk00721ce2;
struct sUnk00421226;
struct sUnk0072448b;
struct sUnk00723240;
struct sUnk00721968;
struct sUnk007236f8;
struct sUnk00720141;
struct sUnk00720cfb;

struct sUnk0090c970 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
	const char* unk0x0c;
};

struct sUnk0090ca80 {
	int unk0x00;
	const char* unk0x04;
};

struct sUnk0090cad8 {
	int unk0x00;
	float unk0x04;
};

struct sUnk0090cb70 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
	int unk0x0c;
};

// GLOBAL: ISLAND2 0x0090c970
extern struct sUnk0090c970 g_unk0x0090c970[14];
// GLOBAL: ISLAND2 0x0090ca50
extern int g_unk0x0090ca50[];
// GLOBAL: ISLAND2 0x0090ca80
extern struct sUnk0090ca80 g_unk0x0090ca80[];
// GLOBAL: ISLAND2 0x0090cad8
extern struct sUnk0090cad8 g_unk0x0090cad8[];
// GLOBAL: ISLAND2 0x0090cb08
extern struct Vector3 g_unk0x0090cb08[3];
// GLOBAL: ISLAND2 0x0090cb2c
extern int g_unk0x0090cb2c[];
// GLOBAL: ISLAND2 0x0090cb48
extern int g_unk0x0090cb48[];
// GLOBAL: ISLAND2 0x0090cb70
extern struct sUnk0090cb70 g_unk0x0090cb70[];
// GLOBAL: ISLAND2 0x05d50348
extern void* g_unk0x05d50348;
// GLOBAL: ISLAND2 0x05d5034c
extern void* g_unk0x05d5034c;
// GLOBAL: ISLAND2 0x05d50354
extern struct sUnk00401b8e* g_unk0x05d50354[3];
// GLOBAL: ISLAND2 0x05d50360
extern struct sUnk00721ce2 g_unk0x05d50360;
// GLOBAL: ISLAND2 0x05d50374
extern int g_unk0x05d50374;
// GLOBAL: ISLAND2 0x05d50378
extern struct sUnk00421226* g_unk0x05d50378;
// GLOBAL: ISLAND2 0x05d5037c
extern int g_unk0x05d5037c;
// GLOBAL: ISLAND2 0x05d50380
extern struct sUnk0072448b g_unk0x05d50380;
// GLOBAL: ISLAND2 0x05d50398
extern int g_unk0x05d50398;
// GLOBAL: ISLAND2 0x05d503a0
extern struct Matrix4 g_unk0x05d503a0[3];
// GLOBAL: ISLAND2 0x05d50460
extern struct sUnk00723240 g_unk0x05d50460;
// GLOBAL: ISLAND2 0x05d50468
extern struct sUnk00721968 g_unk0x05d50468;
// GLOBAL: ISLAND2 0x05d50470
extern int g_unk0x05d50470;
// GLOBAL: ISLAND2 0x05d50478
extern struct sUnk007236f8 g_unk0x05d50478;
// GLOBAL: ISLAND2 0x05d504a4
extern void* g_unk0x05d504a4;
// GLOBAL: ISLAND2 0x05d504a8
extern int g_unk0x05d504a8;
// GLOBAL: ISLAND2 0x05d504ac
extern void* g_unk0x05d504ac;
// GLOBAL: ISLAND2 0x05d504b0
extern int g_unk0x05d504b0;
// GLOBAL: ISLAND2 0x05d504b8
extern int g_unk0x05d504b8;
// GLOBAL: ISLAND2 0x05d504c0
extern class cUnk860c80* g_unk0x05d504c0;
// GLOBAL: ISLAND2 0x05d504c8
extern struct sUnk00720141 g_unk0x05d504c8;
// GLOBAL: ISLAND2 0x05d504d4
extern int g_unk0x05d504d4;
// GLOBAL: ISLAND2 0x05d504d8
extern struct sUnk00720cfb g_unk0x05d504d8;
// GLOBAL: ISLAND2 0x05d504e0
extern struct Vector3 g_unk0x05d504e0[3];

void FUN_0071c1a0(int a);
void FUN_0071c746();
void FUN_0071caef(int a);
void FUN_0071cce4();
void FUN_0071cce9();
void FUN_0071ccfa();
void FUN_0071cdf7();
void FUN_0071cf67();
void FUN_0071cf91();
void FUN_0071cfab();

#endif
