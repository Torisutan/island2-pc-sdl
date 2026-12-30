#ifndef SDGLIB_INTERFACE_H
#define SDGLIB_INTERFACE_H

#include <windows.h>
#include <d3d.h>

#include "vector.h"

class cUnk8620c0;
struct sUnk008620c0;

// GLOBAL: ISLAND2 0x00892a24
extern int g_unk0x00892a24;

void* FUN_00861aa0(int a, char** b);
int FUN_00861ce0(void* a, int* b, class cUnk8620c0*** c, struct Vector3** d);
int FUN_00861d10(void* a, D3DVERTEX** b);
int FUN_00861d30(void* a, unsigned short** b);
char* FUN_00861d60(void* a);
struct Vector3* FUN_00861d70(void* a);
int FUN_00861d80(void* a, struct sUnk008620c0** b);
void* FUN_00861da0(struct sUnk008620c0* a, D3DVERTEX* b, unsigned short* c, int d, int e, int f, struct Vector3* g, int* h, int* i, char* j);
void FUN_00861b10(void* a, void* b, int c);
void FUN_00861b30(void* a, int b, int c);
void FUN_00861b50(void* a, int b, int c, struct Matrix4* d);
void FUN_00861b70(struct Vector3* a, struct Vector3* b, int c, int d);
void FUN_00861bf0(struct Vector3* a, struct Vector3* b, int c, int d);
void FUN_00861c70(void* a);
void* FUN_008619e0(const char* name, int b);
void FUN_00861c90(void* a, void* b);

#endif
