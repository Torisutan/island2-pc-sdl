#ifndef BKDCMON_Z08BKD_H
#define BKDCMON_Z08BKD_H

#include "compiler.h"
#include "unk00401a20.h"

struct sUnk00428ab0;

struct sUnk005205a7 {
	struct Vector3 unk0x00;
	struct Vector3 unk0x0c;
	float unk0x18;
};

struct sUnk00520540 {
	struct sUnk005205a7 unk0x00;
	struct sUnk005205a7 unk0x1c[5];
	int unk0xa8;
};

struct sUnk00521c20 {
	struct Vector3 unk0x00;
	int unk0x0c;
	struct Vector3 unk0x10;
	int unk0x1c;
	int unk0x20[30];
	int unk0x98;
};

struct sUnk00521cd4 {
	struct Vector3 unk0x00;
	struct Vector3 unk0x0c;
	struct Vector3 unk0x18;
	float unk0x24;
	float unk0x28;
	float unk0x2c;
	float unk0x30;
};

struct sUnk05d4a7bc {
	struct Vector3 unk0x00;
	int unk0x0c;
	int unk0x10[15];
	int unk0x4c;
	int unk0x50;
};

struct sUnk05d4a7d0 {
	struct sUnk00401b8e* unk0x00;
	struct sUnk00520540 unk0x04;
	int unk0xb0;
};

// GLOBAL: ISLAND2 0x008c5ba8
extern struct sUnk00428ab0 g_unk0x008c5ba8;
// GLOBAL: ISLAND2 0x05d4a7b8
extern int g_unk0x05d4a7b8;
// GLOBAL: ISLAND2 0x05d4a7bc
extern struct sUnk05d4a7bc* g_unk0x05d4a7bc;
// GLOBAL: ISLAND2 0x05d4a7c0
extern float g_unk0x05d4a7c0;
// GLOBAL: ISLAND2 0x05d4a7c4
extern struct sUnk05d4a7bc* g_unk0x05d4a7c4;
// GLOBAL: ISLAND2 0x05d4a7c8
extern struct sUnk05d4a7bc* g_unk0x05d4a7c8;
// GLOBAL: ISLAND2 0x05d4a7d0
extern struct sUnk05d4a7d0 g_unk0x05d4a7d0[40];
// GLOBAL: ISLAND2 0x05d4c3f0
extern int* g_unk0x05d4c3f0;
// GLOBAL: ISLAND2 0x05d4c3f4
extern int g_unk0x05d4c3f4;
// GLOBAL: ISLAND2 0x05d4c3f8
extern int g_unk0x05d4c3f8;
// GLOBAL: ISLAND2 0x05d4c3fc
extern int g_unk0x05d4c3fc[150];
// GLOBAL: ISLAND2 0x05d4c654
extern float g_unk0x05d4c654;
// GLOBAL: ISLAND2 0x05d4c658
extern int g_unk0x05d4c658;
// GLOBAL: ISLAND2 0x05d4c65c
extern float g_unk0x05d4c65c;
// GLOBAL: ISLAND2 0x05d4c660
extern float g_unk0x05d4c660;
// GLOBAL: ISLAND2 0x05d4c664
extern int g_unk0x05d4c664;

void FUN_00520540(struct sUnk00401b8e* a, int b, struct sUnk00520540* c);
void FUN_005205a7();
int FUN_00520715(struct Vector3* a, int b, struct sUnk00401b8e** c);
void FUN_00520880(struct Vector3* a, struct Vector3* b, int c, float d);
void FUN_00520b0b(int a, struct Vector3* b);
void FUN_00520b99();
void FUN_00520f5f();
float FUN_00520fc2();
int FUN_00520fcd(int a);
int FUN_0052102d(float a, float b, float* c, float* d);
float FUN_00521134(float a);
void FUN_00521178(char* a, ...) LIKE_PRINTF(1, 2);
void FUN_005211eb(int a, struct Vector3* b, int c, int* d);
void FUN_005212aa();
void FUN_00521366();
int FUN_00521380(struct sUnk05d4a7bc* a, float b);
int FUN_00521558(int a, int b, int c, int* d);
int FUN_00521837(int a);
int FUN_00521881(int a, int* b);
int FUN_005218e9(int a, struct Vector3* b);
int FUN_005219bb(int a, int* b);
struct Vector3* FUN_00521a4a(int a);
int FUN_00520977(struct Vector3* a, int b, struct sUnk00401b8e* c, struct Vector3* d, struct Vector3* e, struct sUnk00401b8e** f, struct sUnk00401b8e** g);
int FUN_005215d0(int a, int b, int c, int* d, int* e, int* f, float g);
int FUN_00521a5d(struct Vector3* a, struct Vector3* b, float c);
float FUN_00521ad2(struct Vector3* a, struct Vector3* b);
void FUN_00521b32();
void FUN_00521c20(struct sUnk00521c20* a);
void FUN_00521cd4(struct sUnk00521cd4* a);
void FUN_00521d32(struct sUnk00401b8e* a, struct sUnk00521cd4* b, struct Vector3* c, float d);
int FUN_00522164(struct Vector3* a, float* b, struct Vector3* c, struct Vector3 d, struct Vector3* e);

#endif
