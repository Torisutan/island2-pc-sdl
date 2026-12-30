#ifndef SDMEM2_H
#define SDMEM2_H

#include <stddef.h>

char* FUN_0041bb00(int size);
int FUN_0041bbe9(int a);
void FUN_0041bc0c();
void FUN_0041bc25(char* a, int size, int heap, char* name, int line);
int FUN_0041bdb5(int a);
char* FUN_0041bde5(int size);
char* FUN_0041be62(int size);
char* FUN_0041bed1(int size);
char* FUN_0041bf3f(int size);
char* FUN_0041bf80(int size);
char* FUN_0041bfee(int size, int heap);
void* FUN_0041c028(int size, int heap, const char* file, int line);
void FUN_0041c050(void* p);
void* FUN_0041c061(void* p, int size, int heap);
void* FUN_0041c0b0(void* p, int size, int heap, const char* file, int line);
void FUN_0041c1a7(int heap, int b);
void FUN_0041c1ee(int a);
int FUN_0041c318();
void FUN_0041c31f(char* mark);
int FUN_0041c350();
void FUN_0041c357();
void FUN_0041c35c(int a);
void FUN_0041c372();
void FUN_0041c38b();
void FUN_0041c3a4();
void FUN_0041c3bd(int heap);
void FUN_0041c443();

void* operator new(size_t size);
void* operator new[](size_t size);
void* operator new(size_t size, const char* file, int line);
void* operator new[](size_t size, const char* file, int line);
void operator delete(void* p);
void operator delete[](void* p);
void operator delete(void* p, const char* file, int line);
void operator delete[](void* p, const char* file, int line);

#endif
