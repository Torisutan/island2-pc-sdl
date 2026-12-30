#ifndef PCDBG_FILE_H
#define PCDBG_FILE_H

#include <stdint.h>
#include <stdio.h>

void FUN_0041c500(int a);
intptr_t FUN_0041c50d(const char* name);
void FUN_0041c84a(intptr_t a);
FILE* FUN_0041cbef(const char* name, const char* mode);
int FUN_0041cec4(char* name, int mode);
void UseLanguageFolder(char* name);
int IsEnglishEdition();
intptr_t FUN_0041d19a(intptr_t a, char* name);
intptr_t FUN_0041d281(char* name, const char* extension, char* c);
void FUN_0041d544(FILE* fp);
FILE* FUN_0041d5bd(FILE* fp);
size_t FUN_0041d640(void* b, size_t size, size_t count, FILE* fp);
int FUN_0041d7ad(FILE* fp);
char* FUN_0041d822(char* string, int n, FILE* fp);
long FUN_0041d901(FILE* fp);
int FUN_0041d994(FILE* fp, long offset, int origin);
int FUN_0041da95(FILE* fp);
FILE* FUN_0041db33(const char* name, const char* mode, const char* file, int line);
void FUN_0041dbd9(FILE* fp, const char* file, int line);
void FUN_0041dc54();

#endif
