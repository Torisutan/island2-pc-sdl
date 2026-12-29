#ifndef UNK004391A0_H
#define UNK004391A0_H

#include "vector.h"

// Something with a name in the scripts and its number.
struct sUnk004392c0 {
	char unk0x00[80];
	int unk0x50;
};

// What a script can change or do.
// GLOBAL: ISLAND2 0x008a5fc8
extern struct sUnk004392c0 g_unk0x008a5fc8[45];
// The shapes that particles come out of, and what they have.
// GLOBAL: ISLAND2 0x008a6e90
extern struct sUnk004392c0 g_unk0x008a6e90[5];
// GLOBAL: ISLAND2 0x008a7038
extern struct sUnk004392c0 g_unk0x008a7038[12];

float FUN_004391a0(struct Vector3* a);
void FUN_00439230();
struct Matrix4 FUN_00439240(int a);
void FUN_00439280(struct Matrix4* a, int b);
int FUN_004392c0(struct sUnk004392c0* a, int count, char* name);
struct sUnk004392c0* FUN_00439320(struct sUnk004392c0* a, int count, int b);

// The original looks at 48 entries, whatever the table. These two pass on how many there are.
template <int count>
int FUN_004392c0(struct sUnk004392c0 (&a)[count], char* name)
{
	return FUN_004392c0(a, count, name);
}
template <int count>
struct sUnk004392c0* FUN_00439320(struct sUnk004392c0 (&a)[count], int b)
{
	return FUN_00439320(a, count, b);
}

#endif
