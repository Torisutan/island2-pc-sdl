#ifndef SDPAD_H
#define SDPAD_H

#include <windows.h>

// What the buttons and sticks of a pad say. unk0x00 has one bit for each button.
struct sUnk0041f9c9 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
};

// A key of the controls.
struct sUnk0089e190 {
	char unk0x00[32];
	int unk0x20;
	int unk0x24;
	int unk0x28;
	bool unk0x2c;
};

// GLOBAL: ISLAND2 0x0089e18c
extern int g_unk0x0089e18c;

// GLOBAL: ISLAND2 0x009ccc48
extern int g_unk0x009ccc48;

void FUN_0041e534();
void FUN_0041eabf();
void FUN_0041f155();
int FUN_0041f24d(int a);
void FUN_0041f3cd();
int FUN_0041f3e1();
int FUN_0041f418(int device, int key);
void FUN_0041f476(int device, int key);
int FUN_0041f4ba(int device, int key);
int FUN_0041f5a2(int device, int axis);
int FUN_0041f6e1();
int FUN_0041f717();
void FUN_0041f7e5(int a);
void FUN_0041f878();
int FUN_0041f9c9(int a, struct sUnk0041f9c9* b);
int FUN_0041ff75(struct sUnk0041f9c9* a);
void FUN_0042002b(int a);
int FUN_00420138();
struct sUnk0089e190* FUN_00420142(int a);
void FUN_00420152(int a, int b);
void FUN_0042023e();
int FUN_004202af();
void FUN_0042035c(int a);
int FUN_00420369();
const char* FUN_004204e2(int a);
const char* FUN_004205c1(int a);
void FUN_00420610(int a, int b, int c);

#endif
