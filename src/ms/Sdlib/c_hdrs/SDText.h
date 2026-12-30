#ifndef SDTEXT_H
#define SDTEXT_H

#include <stdarg.h>

// A file of messages: "NAME:text" lines, sorted by name. The pointers go into the file's data.
struct sUnk00421226 {
	int unk0x00; // how many are used
	int unk0x04; // how many there is room for
	int unk0x08; // size of the data
	char* unk0x0c;
	char* unk0x10[1];
};

struct sUnk00421226* FUN_00421190(struct sUnk00421226* a, int b, int c);
struct sUnk00421226* FUN_00421226(const char* name);
void FUN_00421673(struct sUnk00421226* a);
void FUN_004216f7(struct sUnk00421226* a);
int FUN_00421724(char* a, int b);
int FUN_00421743(int a, char* b);
int FUN_00421758(struct sUnk00421226* a, int b, char* c, ...);
char* FUN_004217a0(struct sUnk00421226* a, const char* b);
char* FUN_00421888(struct sUnk00421226* a, const char* b, ...);
char* FUN_004218b9(struct sUnk00421226* a, const char* b, va_list c);
void FUN_00421ad5(va_list a, const char* b, char** c, char d, char e);
void FUN_00421b5e(struct sUnk00421226* a, int b, int c, int d, int e, char* f, ...);
void FUN_00421b8c(int a, int b, float c, float d, int e, char* f);
char* FUN_00421c4d(struct sUnk00421226* a, const char* b, int* c);
void FUN_00421cc4(struct sUnk00421226* a, int b, const char* c, unsigned char d, unsigned char e, unsigned short f, unsigned short g, unsigned char h);

#endif
