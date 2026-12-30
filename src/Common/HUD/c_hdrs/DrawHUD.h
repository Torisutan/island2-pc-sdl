#ifndef DRAWHUD_H
#define DRAWHUD_H

#include "unk00401a20.h"
#include "unk0044a0e0.h"
#include "vector.h"

// A picture: its place in a list of textures, -1 for none, and the second parameter of FUN_00423e67.
struct sUnk05d40198 {
	int unk0x00;
	int unk0x04;
};

struct sUnk00421226;

// A number or word at the edge of the screen.
struct sUnk004456b5 {
	struct sUnk00421226* unk0x00; // if set, the text is a name in there
	char unk0x04[20];
	int unk0x18;
};

// A line of text.
struct sUnk00445973 {
	struct sUnk00421226* unk0x00;
	char unk0x04[200];
	int unk0xcc;
};

// A column of pictures.
struct sUnk00445589 {
	int unk0x00;
	int unk0x04;
	struct sUnk05d40198 unk0x08[5];
};

// A column of pictures that shows a value between two limits.
struct sUnk00445b84 {
	int unk0x00;
	int unk0x04;
	struct sUnk05d40198 unk0x08;
	struct sUnk05d40198 unk0x10[12];
	struct sUnk05d40198 unk0x70;
	float unk0x78;
	float unk0x7c;
	float unk0x80;
};

// What the display shows, at 0x05d3fde0. FUN_00445342 clears all 0x48c bytes with one memset, so it is one structure.
struct sUnk00445342 {
	int unk0x00;
	struct sUnk05d40198 unk0x04;
	struct sUnk004456b5 unk0x0c;
	struct sUnk05d40198 unk0x28;
	struct sUnk004456b5 unk0x30;
	struct sUnk004456b5 unk0x4c;
	struct sUnk00445973 unk0x68;
	struct sUnk00445973 unk0x138;
	struct sUnk00445973 unk0x208;
	struct sUnk00445973 unk0x2d8;
	struct sUnk00445b84 unk0x3a8;
	struct sUnk00445589 unk0x42c;
	struct sUnk00445589 unk0x45c;
};

// GLOBAL: ISLAND2 0x05d3fde0
extern struct sUnk00445342 g_unk0x05d3fde0;

// One that follows a path of waypoints. The functions take its number, which is the index in g_unk0x05d40270 plus 1.
struct sUnk05d40270 {
	int unk0x00; // flags
	int unk0x04; // the index in g_unk0x05d42178
	struct sUnk00401b8e* unk0x08;
	char unk0x0c[4]; // the name of the actor
	struct sUnk05d40270* unk0x10;
	struct sUnk00401b8e* unk0x14;
	short unk0x18; // waypoints
	short unk0x1a;
	short unk0x1c;
	short unk0x1e;
	float unk0x20;
	struct sUnk05d40270* unk0x24[3]; // the next one at the same waypoint
	struct Vector3 unk0x30;
	int unk0x3c;
	float unk0x40;
	float unk0x44;
	float unk0x48;
	float unk0x4c;
	float unk0x50;
	float unk0x54;
	float unk0x58;
	float unk0x5c;
	float unk0x60;
	int unk0x64;
	float unk0x68;
	float unk0x6c;
	float unk0x70;
	float unk0x74;
	float unk0x78;
	float unk0x7c;
	float unk0x80;
};

// A waypoint, as the file has it.
struct sUnk05d44070 {
	struct Vector3 unk0x00;
	short unk0x0c; // the index of its area, or -1
	short unk0x0e;
	unsigned char unk0x10;
	unsigned char unk0x11;
	short unk0x12;
	struct sUnk05d40270* unk0x14[3]; // the first one at this waypoint
};

// An area: a table that tells the next waypoint on the way to another.
struct sUnk05d44074 {
	int unk0x00;
	int unk0x04;
	short* unk0x08;
	int unk0x0c;
};

// The waypoints of one file. Each has 0x1f08 bytes, which leaves room for 60 structures of 0x84 bytes that no code uses.
struct sUnk05d42178 {
	int unk0x00;
	int unk0x04;
	struct sUnk05d40270 unk0x08[60];
	struct sUnk05d44070* unk0x1ef8;
	struct sUnk05d44074* unk0x1efc;
	char* unk0x1f00; // the names
	int* unk0x1f04; // where each name starts
};

// Where one is and where it looks, for FUN_00449a5e.
struct sUnk00449a5e {
	float unk0x00;
	struct sUnk0044a0f6 unk0x04;
	int unk0x0c;
	int unk0x10;
	float unk0x14;
	float unk0x18;
};

// The font of the numbers.
// GLOBAL: ISLAND2 0x05d3fdd8
extern int g_unk0x05d3fdd8;
// GLOBAL: ISLAND2 0x05d40270
extern struct sUnk05d40270 g_unk0x05d40270[60];
// GLOBAL: ISLAND2 0x05d42160
extern int g_unk0x05d42160;
// GLOBAL: ISLAND2 0x05d42178
extern struct sUnk05d42178 g_unk0x05d42178[4];

void FUN_004450c0(int a);
void FUN_00445316();
void FUN_00445320();
void FUN_00445342();
void FUN_00445ecf();
void FUN_00446053(int* a, int* b);
void FUN_004460cf(int a, int b, struct sUnk00401b8e* c);
int FUN_004466af(int a);
int FUN_004466cf(int a);
void FUN_00446565(int a, int* b, int* c);
void FUN_004465cf(int a, int b, int c);
void FUN_004466fb(int a);
void FUN_00446771(int a, float* b);
void FUN_00446796(int a, float b);
int FUN_00446852(int a);
void FUN_004468e4(int a, int b, int c);
int FUN_00446ac6(int a);
int FUN_00446ae7(int a);
int FUN_00446b08(int a);
void FUN_00446b29(int a);
int FUN_00446b7f(int a);
int FUN_00446ba4(int a);
void FUN_00446c02(int a);
void FUN_00446ca4(int a, struct sUnk00401b8e* b);
void FUN_00446ec6(int a, float b);
float FUN_00446fc4(int a);
void FUN_00446fe4(int a, float b);
void FUN_0044701a(int a, float* b);
void FUN_0044706a(int a, float b);
void FUN_0044708d(int a, float b);
void FUN_004470f6(int a, float b);
void FUN_00447297(int a, struct sUnk00401b8e* b, int c);
void FUN_0044731d(int a, void* b);
int FUN_00447390(int a, struct Vector3* b, float* c, float* d);
void FUN_004473e9(int a, struct sUnk00401b8e* b);
float FUN_004476b1(int a);
void FUN_004476d1(int a, struct Vector3* b);
int FUN_0044780e(char* name, int b);
int FUN_00447890(int a, int b, int c);
void FUN_004478a9(int a, int b, struct Vector3* c);
struct Vector3* FUN_004478d8(int a, int b);
int FUN_00447a0f(int a, struct sUnk00401b8e* b, int c);
int FUN_00447a4b(void* a);
int FUN_00447b35(void* a);

int FUN_004450d7();
void FUN_004450e1();
void FUN_00445118();
void FUN_00445211();
void FUN_00445311();
void FUN_00445589(int a, struct sUnk00445589* b);
void FUN_0044566f(char* a, struct sUnk00421226* b, int c);
void FUN_004456b5();
void FUN_00445973();
void FUN_00445b84(int a, int b, int c, struct sUnk00445b84* d);
int FUN_00445fab(const char* a);
void FUN_00446081();
void FUN_00446090();
int FUN_00446195(int a, struct sUnk00401b8e* b, int c);
void FUN_0044668c(int a, int b);
void FUN_004467b9(int a);
void FUN_004467ea(int a);
struct sUnk00401b8e* FUN_00446bc9(int a);
int FUN_00446c58(int a);
void FUN_00446c80(int a);
void FUN_00446e87(int a, float b);
float FUN_0044703f(int a);
void FUN_004470b0(int a, float b);
float FUN_004470d6(int a);
float FUN_00447119(int a);
void FUN_00447139(int a, struct sUnk00401b8e* b);
void FUN_0044714a(int a, int b, float c);
void FUN_00447346(int a, struct sUnk00401b8e* b);
void FUN_004474a2(int a, struct Vector3* b);
void FUN_004475d8(int a, int b);
void FUN_00447612(int a, float b);
void FUN_004477fd(int a);
int FUN_004478f4(int a);
void FUN_00447908(int a, int b, int* c, int* d, int* e);
int FUN_00447d80(int a, int b);
int FUN_00447dac(int a, int b);
int FUN_00447dd4(int a, int b, int c);
int FUN_00447ea7(int a, int b, int c);
float FUN_0044803b(int a);
int FUN_00448049(int a, int b, int c);

#endif
