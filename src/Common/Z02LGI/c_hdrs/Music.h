#ifndef Z02LGI_MUSIC_H
#define Z02LGI_MUSIC_H

#include "unk00401a20.h"

class cUnk860c80;

struct sUnk004535f0 {
	struct sUnk0041abfe unk0x00;
	unsigned int unk0x14;
	class cUnk860c80* unk0x18; // the tunes
	class cUnk860c80* unk0x1c;
	class cUnk860c80* unk0x20;
	class cUnk860c80* unk0x24;
	class cUnk860c80* unk0x28;
	class cUnk860c80* unk0x2c;
	class cUnk860c80* unk0x30;
	class cUnk860c80* unk0x34;
	class cUnk860c80* unk0x38;
	class cUnk860c80* unk0x3c;
	class cUnk860c80* unk0x40;
	int unk0x44;
	int unk0x48;
	unsigned char unk0x4c;
	int unk0x50;
	unsigned char unk0x54;
	int unk0x58;
	int unk0x5c;
	int unk0x60;
	int unk0x64;
	int unk0x68;
	int unk0x6c;
	unsigned char unk0x70;
	int unk0x74;
};

// GLOBAL: ISLAND2 0x008a8e60
extern struct sUnk0041af55 g_unk0x008a8e60;
// GLOBAL: ISLAND2 0x05d4a308
extern unsigned char g_unk0x05d4a308;
// GLOBAL: ISLAND2 0x05d4a309
extern unsigned char g_unk0x05d4a309;

void FUN_004535f0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, int c);
void FUN_00453987(unsigned char a);
int FUN_00453a08(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
int FUN_00453bb9(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
int FUN_00453bd3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
int FUN_00453bea(struct sUnk0041abfe* a, void** b);
int FUN_00453c0f(struct sUnk0041abfe* a, void* b);
struct sUnk0041abfe* FUN_00453c48(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f);
int FUN_00454086(struct sUnk00401b8e* a, struct sUnk0041abfe* b);

#endif
