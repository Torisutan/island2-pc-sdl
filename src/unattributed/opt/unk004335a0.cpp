// Lies next to ms\FX_Particles\c_src\FX_Particle.c or ms\FX_Particles\c_src\CParticleManager.cpp. Can hold parts of that, or files without a name.
#include "CParticleManager.h"
#include "FX_Particle.h"
#include "notset.h"
#include "ParticleEngine_File.h"
#include "unk004335a0.h"
#include "unk00411490.h"

// Swirls have numbers from this one on.
#define FIRST_SWIRL 0x1000
#define NUM_SOURCES 150

// The same test stands in five functions, in one of them twice.
#define IS_NUMBER(a) \
	(((a) & FIRST_SWIRL) == FIRST_SWIRL ? (a) - FIRST_SWIRL < NUM_SOURCES && (a) > 0 : (a) < NUM_SOURCES && (a) >= 0)

int g_unk0x05d290e8;

// FUNCTION: ISLAND2 0x004335a0
void FUN_004335a0()
{
	g_unk0x05d2d15c->FUN_00433d60();
}

// FUNCTION: ISLAND2 0x004335b0
void FUN_004335b0()
{
	g_unk0x05d290e8 = FUN_00411495(10);
	if (g_unk0x05d290e8)
		g_unk0x05d2d15c->FUN_00433ef0();
	else
		g_unk0x05d2d15c->FUN_00433f90();
	g_unk0x05d2d15c->FUN_00434050();
}

// FUNCTION: ISLAND2 0x004335e0
void FUN_004335e0()
{
	FUN_00433910();
	FUN_00434c40();
}

// FUNCTION: ISLAND2 0x004335f0
int FUN_004335f0(const char* name, struct Matrix4* b, float c, float d, float e, float f, float g, float h, int i, int j, int k)
{
	struct Vector3 pos;
	struct Vector3 rot;

	pos.x = c;
	pos.y = d;
	pos.z = e;
	rot.x = f;
	rot.y = g;
	rot.z = h;
	return g_unk0x05d2d15c->FUN_004343e0(name, b, &pos, &rot, i, j, k);
}

// FUNCTION: ISLAND2 0x00433660
int FUN_00433660(const char* name, struct Matrix4* b, float c, float d, float e, float f, float g, float h, int i, int j, int k)
{
	struct Vector3 pos;
	struct Vector3 rot;

	pos.x = c;
	pos.y = d;
	pos.z = e;
	rot.x = f;
	rot.y = g;
	rot.z = h;
	return g_unk0x05d2d15c->FUN_00434490(name, b, &pos, &rot, i, j, k);
}

// FUNCTION: ISLAND2 0x004336d0
void FUN_004336d0(int a, struct Matrix4* b)
{
	if (a == NOT_SET || a - FIRST_SWIRL == NOT_SET)
		return;
	if (!IS_NUMBER(a))
		return;
	g_unk0x05d2d15c->FUN_00434520(a, b);
}

// FUNCTION: ISLAND2 0x00433730
void FUN_00433730(int a, int b, int c, int d)
{
	if (a == NOT_SET || a - FIRST_SWIRL == NOT_SET)
		return;
	if (!IS_NUMBER(a))
		return;
	if (!IS_NUMBER(a))
		return;
	g_unk0x05d2d15c->FUN_004345d0(a, b, c, d);
}

// FUNCTION: ISLAND2 0x004337c0
void FUN_004337c0(int a)
{
	if (a == NOT_SET || a - FIRST_SWIRL == NOT_SET)
		return;
	if (!IS_NUMBER(a))
		return;
	g_unk0x05d2d15c->FUN_004346b0(a);
}

// FUNCTION: ISLAND2 0x00433820
void FUN_00433820(int a, struct sUnk00401b8e* b)
{
	if (a == NOT_SET || a - FIRST_SWIRL == NOT_SET)
		return;
	if (!IS_NUMBER(a))
		return;
	g_unk0x05d2d15c->FUN_004346d0(a, b);
}

// FUNCTION: ISLAND2 0x00433880
int FUN_00433880(const char* name, float b, float c, float d, float e, float f, float g, int h, int i, int j)
{
	return NOT_SET;
}

// FUNCTION: ISLAND2 0x00433890
int FUN_00433890()
{
	return NOT_SET;
}

// FUNCTION: ISLAND2 0x004338a0
void FUN_004338a0(int a, int b, void* c)
{
	if (a == NOT_SET || a - FIRST_SWIRL == NOT_SET)
		return;
	if (!IS_NUMBER(a))
		return;
	g_unk0x05d2d15c->FUN_00434700(a, b, c);
}

// FUNCTION: ISLAND2 0x00433900
void FUN_00433900()
{
	g_unk0x05d2d15c->FUN_00434780();
}

// FUNCTION: ISLAND2 0x00433910
void FUN_00433910()
{
	delete g_unk0x05d2d15c;
}
