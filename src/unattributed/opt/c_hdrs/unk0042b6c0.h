#ifndef UNK0042B6C0_H
#define UNK0042B6C0_H

#include "compiler.h"
#include "vector.h"

struct sUnk00401b8e;
struct sUnk00425a90;

// Lists of textures.
// GLOBAL: ISLAND2 0x05ca77f8
extern int g_unk0x05ca77f8[9];
// GLOBAL: ISLAND2 0x05ca7820
extern struct Matrix4 g_unk0x05ca7820;
// A mesh of five points that is drawn again and again with other points.
// GLOBAL: ISLAND2 0x05ca7964
extern void* g_unk0x05ca7964;

// How far and how fast bricks turn: the limits, what is added in a frame, and the range of a random amount added to that.
struct sUnk0042ffa0 {
	struct Vector3 unk0x00;
	struct Vector3 unk0x0c;
	struct Vector3 unk0x18;
};

// How bricks fly from one place to another.
struct sUnk0042fae0 {
	float unk0x00;
	float unk0x04;
	struct sUnk0042ffa0 unk0x08;
	struct sUnk0042ffa0 unk0x2c;
	struct Vector3 unk0x50;
};

// How the bricks of a brick morph move. FUN_0042ecb0 copies all 0x60 bytes; the callers fill in a part of it.
// Which part is used depends on the function that FUN_0042ec20 returns.
struct sUnk0042ca50 {
	union {
		UNNAMED struct {
			float unk0x00;
			float unk0x04;
			struct Vector3 unk0x08;
			union {
				struct Vector3 unk0x14;
				int unk0x14Int[2]; // the first and the last brick that move, or -1 for all
			};
			struct Vector3 unk0x20;
			struct Vector3 unk0x2c;
			float unk0x38;
			float unk0x3c;
			int unk0x40;
			struct Vector3 unk0x44;
			struct Vector3 unk0x50;
			float unk0x5c;
		};
		struct sUnk0042fae0 unk0042fae0; // FUN_00431130, FUN_00431390 to FUN_004317a0 and FUN_00431a30
		UNNAMED struct {
			float unk0x00;
			float unk0x04;
			struct sUnk0042ffa0 unk0x08;
			struct Vector3 unk0x2c;
			float unk0x38;
		} unk004318b0; // FUN_004318b0
		UNNAMED struct {
			float unk0x00;
			float unk0x04;
			float unk0x08;
			float unk0x0c;
			float unk0x10;
			int unk0x14;
			int unk0x18;
		} unk00431ba0; // FUN_00431ba0 and FUN_00431ce0
	};
};

// GLOBAL: ISLAND2 0x05ca77dc
extern int g_unk0x05ca77dc;
// The dictionaries of the bricks, the parts, the colours and the kinds of part.
// GLOBAL: ISLAND2 0x05ca7984
extern void* g_unk0x05ca7984;
// GLOBAL: ISLAND2 0x05d0458c
extern void* g_unk0x05d0458c;
// GLOBAL: ISLAND2 0x05d04590
extern void* g_unk0x05d04590;
// GLOBAL: ISLAND2 0x05d04594
extern void* g_unk0x05d04594;

void FUN_0042b6d0(int a, float b, int c);
void FUN_0042b6f0(int a, int b, const char* c, ...) LIKE_PRINTF(3, 4);
void FUN_0042b740(const char* a);
int FUN_0042b750();
void FUN_0042b760();
void FUN_0042b920(int a);
int FUN_0042ca20(struct sUnk00401b8e* a, int b, int c);
void FUN_0042cb90(int a, int b);
void FUN_0042cbd0(int a);
int FUN_0042b6c0();
void FUN_0042b8d0(struct Vector3* a, struct Matrix4* b, int c, const char* d, ...) LIKE_PRINTF(4, 5);
void FUN_0042b770(struct sUnk00425a90* a, int b, int c, int d, int e);
void FUN_0042bab0();
void FUN_0042c090();
void* FUN_0042c940(const char* name, int b);
void FUN_0042b730();
void FUN_0042c6d0();
void FUN_0042c960(void* a);
int FUN_0042c970(void* a);
void FUN_0042c980(void* a, int b);
int FUN_0042cb40(int a);
void FUN_0042cac0();
void FUN_0042cb00();
void FUN_0042b930(struct Vector3* a, struct Vector3* b, unsigned int c, unsigned int d);
void FUN_0042ba00(struct Vector3* a, int b, float c, unsigned int d);
void FUN_0042c180(struct sUnk00401b8e* a);
void FUN_0042c710(int a);
int FUN_0042c9a0(const char* name);
int FUN_0042ca00(struct sUnk00401b8e* a, int b);
void FUN_0042ca50(int a, int b, int c, struct sUnk0042ca50* d, int e);
void FUN_0042ca80(int a, const char* name, struct Matrix4* c);
void FUN_0042cb50(int a, struct Matrix4* b);
void FUN_0042cb70(struct sUnk00401b8e* a, int b);
void FUN_0042cbb0(int a, float b);
void FUN_0042cbe0(int a, float b);

#endif
