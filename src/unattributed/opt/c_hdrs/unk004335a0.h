#ifndef UNK004335A0_H
#define UNK004335A0_H

#include "vector.h"

// Not zero in one of ten frames or so: then the particle sources are updated by FUN_00433ef0.
// GLOBAL: ISLAND2 0x05d290e8
extern int g_unk0x05d290e8;

void FUN_004338a0(int a, int b, void* c);
int FUN_004335f0(const char* name, struct Matrix4* b, float c, float d, float e, float f, float g, float h, int i, int j, int k);
int FUN_00433660(const char* name, struct Matrix4* b, float c, float d, float e, float f, float g, float h, int i, int j, int k);
void FUN_004336d0(int a, struct Matrix4* b);
void FUN_00433730(int a, int b, int c, int d);
void FUN_004335a0();
void FUN_004335b0();
void FUN_004335e0();
void FUN_004337c0(int a);
void FUN_00433820(int a, struct sUnk00401b8e* b);
int FUN_00433890();
void FUN_00433900();
void FUN_00433910();
int FUN_00433880(const char* name, float b, float c, float d, float e, float f, float g, int h, int i, int j);

#endif
