// Lies next to ms\FX_Particles\c_src\CParticleSource.cpp or ms\FX_Particles\c_src\CParticleActionManager.cpp. Can hold parts of that, or files without a name.
#include <string.h>

#include "CParticleSource.h"
#include "unk004391a0.h"

struct sUnk004392c0 g_unk0x008a5fc8[45] = {
	{"", 0},
	{"fSSize", 5},
	{"fESize", 6},
	{"fVSSize", 13},
	{"fVESize", 14},
	{"fSCTIndex", 1},
	{"fSCTIndexInc", 2},
	{"iSSprite", 3},
	{"iESprite", 4},
	{"rgbaSColour", 7},
	{"rgbaEColour", 8},
	{"fVSColour", 9},
	{"fVEColour", 10},
	{"fVSAlpha", 11},
	{"fVEAlpha", 12},
	{"iUseModel", 15},
	{"iMaterial", 16},
	{"fAir", 18},
	{"fDAir", 19},
	{"fBounce", 20},
	{"fDBounce", 21},
	{"fGround", 22},
	{"fDForce", 33},
	{"vGravity", 24},
	{"vDGravity", 25},
	{"bRandInitRot", 26},
	{"bRandBounceRot", 27},
	{"bRandBounceAngle", 28},
	{"fDensity", 30},
	{"fDDensity", 31},
	{"fForce", 32},
	{"fDGround", 23},
	{"fIncAngle", 34},
	{"fExcAngle", 35},
	{"fSpeedScale", 36},
	{"fLifespan", 37},
	{"fDLifespan", 38},
	{"iMaxParticles", 39},
	{"SetEmiPrimitive", 41},
	{"SetEmissionParticle", 42},
	{"ForNew", 43},
	{"ForAll", 44},
	{"ResetScript", 45},
	{"EndSource", 46},
	{"ExecuteScript", 47},
};
struct sUnk004392c0 g_unk0x008a6e90[5] = {
	{"Box", 0},
	{"Line", 1},
	{"Sphere", 2},
	{"Ring", 3},
	{"Circle", 4},
};
struct sUnk004392c0 g_unk0x008a7038[12] = {
	{"Set", -1},
	{"EmitMode", 0},
	{"AngleMode", 1},
	{"Radius", 2},
	{"Size", 3},
	{"Points", 4},
	{"Angle0", 5},
	{"Angle1", 6},
	{"DAngle0", 7},
	{"DAngle1", 8},
	{"LineStart", 9},
	{"LineEnd", 10},
};

inline float LengthSquared(float x, float y, float z)
{
	return x * x + y * y + z * z;
}

// Gives a vector the length 1 and returns the length it had, both only nearly.
// FUNCTION: ISLAND2 0x004391a0
float FUN_004391a0(struct Vector3* a)
{
	float square = LengthSquared(a->x, a->y, a->z);
	int bits;
	float root;
	float scale;

	if (square != 0.0f) {
		memcpy(&bits, &square, sizeof(bits));
		bits = ((bits - 0x3f800000) >> 1) + 0x3f800000;
		memcpy(&root, &bits, sizeof(root));
		scale = 1.0f / root;
		a->x *= scale;
		a->y *= scale;
		a->z *= scale;
		return root;
	}
	else
		return 0.0f;
}

// FUNCTION: ISLAND2 0x00439230
void FUN_00439230()
{
}

// Gets one of the random rotations.
// FUNCTION: ISLAND2 0x00439240
struct Matrix4 FUN_00439240(int a)
{
	g_unk0x05d399b4 = (g_unk0x05d399b4 + 1) & 0xff;
	return g_unk0x05d319b0[a][g_unk0x05d399b4];
}

// FUNCTION: ISLAND2 0x00439280
void FUN_00439280(struct Matrix4* a, int b)
{
	g_unk0x05d399b4 = (g_unk0x05d399b4 + 1) & 0xff;
	*a = g_unk0x05d319b0[b][g_unk0x05d399b4];
}

// The number of a name.
// FUNCTION: ISLAND2 0x004392c0
int FUN_004392c0(struct sUnk004392c0* a, int count, char* name)
{
	int i;

	for (i = 0; i < count; i++) {
		if (!strnicmp(name, a[i].unk0x00, strlen(name)))
			return a[i].unk0x50;
	}
	return 0;
}

// The name of a number.
// FUNCTION: ISLAND2 0x00439320
struct sUnk004392c0* FUN_00439320(struct sUnk004392c0* a, int count, int b)
{
	int i;

	for (i = 0; i < count; i++) {
		if (b == a[i].unk0x50)
			return &a[i];
	}
	return NULL;
}
