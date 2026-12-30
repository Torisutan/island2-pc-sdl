#ifndef SWAPTEXT_H
#define SWAPTEXT_H

struct sUnk00425a90;

// A list of textures of a model, and the material made of them.
struct sUnk0042b490 {
	int unk0x00;
	int unk0x04;
	int* unk0x08;
};

struct sUnk0042a790 {
	int* unk0x00;
	int* unk0x04;
	int unk0x08;
};

struct sUnk0042a5f0 {
	int unk0x00;
	struct sUnk0042b490* unk0x04;
	int unk0x08;
	int unk0x0c;
	struct sUnk0042a790* unk0x10;
	int unk0x14;
};

// The texture animations.
extern struct sUnk0042a5f0 g_unk0x008a40d0[74];

void FUN_0042a3d0(const char* a);
void* FUN_0042a410(int a, struct sUnk00425a90* b);
void FUN_0042a5c0(void* a, int* b, int* c);
void FUN_0042a5f0(void* a, int b, int c);
void FUN_0042a700(void* a);
void FUN_0042a770(void* a);
void FUN_0042a790();

#endif
