#ifndef SGPAUSEM_H
#define SGPAUSEM_H

struct sUnk00421226;
struct sUnk0086ce26;

// A line of a menu.
struct sUnk00971600 {
	char unk0x00[64]; // the text, or "!" and the name of a text
	int unk0x40; // what it does: FUN_004187d5 returns it
	intptr_t unk0x44; // its value: a number, a text, or the actor that a page shows
	int unk0x48; // flags
};

// A page of the menu. The first line is the title.
struct sUnk009741f8 {
	int unk0x00;
	int unk0x04; // how many lines
	struct sUnk00971600* unk0x08;
	int (*unk0x0c)(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d); // changes a line before it is drawn
	int unk0x10;
};

// The pages before this one.
struct sUnk0086baa0 {
	int unk0x00; // a page
	int unk0x04; // a line
};

// The menu: FUN_0086ce26 allocates one of 0x78 bytes. unk0x00 is the page, unk0x04 the line, unk0x08 how many pages are before it.
struct sUnk0086ce26 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
	int unk0x0c;
	int unk0x10;
	int unk0x14;
	int unk0x18;
	int unk0x1c;
	int unk0x20;
	struct sUnk0086baa0 unk0x24[8];
	struct sUnk009741f8* unk0x64;
	int unk0x68; // a font
	int unk0x6c; // a font
	struct sUnk00421226* unk0x70;
	int unk0x74; // a list of textures
};

// GLOBAL: ISLAND2 0x00974110
extern struct sUnk00971600 g_unk0x00974110[];
// GLOBAL: ISLAND2 0x00974450
extern struct sUnk0086ce26 g_unk0x00974450;

void FUN_0086c0ce();
void FUN_0086c163();
int FUN_0086c9bc(int* a, int b, int c);
void FUN_0086ccff();
int FUN_0086cd11(int* a, int b, int c);
int FUN_0086baa0(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bb2e(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bbb3(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bc38(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bc7c(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bcb8(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bcf7(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bd4c(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bd92(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bded(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bee7(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bf34(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bf81(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
int FUN_0086bfbd(struct sUnk0086ce26* a, struct sUnk00971600* b, int c, int d);
void FUN_0086c017();
int FUN_0086c026(const char* a);
int FUN_0086c1b4(int a, intptr_t b, int c);
int FUN_0086c665(int a, intptr_t b, int c, int d);
void FUN_0086c855();
int FUN_0086cacd(int* a, int b);
void FUN_0086cebc(struct sUnk0086ce26* a);
struct sUnk0086ce26* FUN_0086ce26(int a, int b, struct sUnk00421226* c, int d);

#endif
