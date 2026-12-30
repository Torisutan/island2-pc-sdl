#ifndef CPARTICLEMANAGER_H
#define CPARTICLEMANAGER_H

#include "vector.h"

class cUnk436260;
class cUnk436d20;
struct sUnk00401b8e;
struct sUnk00436bc0;
struct sUnk00868de0;
struct sUnk00868f30;

// Three distances in units of 8.0f, at which particle sources are drawn with less detail. The constructor of cUnk887150 and Z27TRX set them.
// GLOBAL: ISLAND2 0x05d29130
extern float g_unk0x05d29130;
// GLOBAL: ISLAND2 0x05d29134
extern float g_unk0x05d29134;
// GLOBAL: ISLAND2 0x05d29138
extern float g_unk0x05d29138;
// GLOBAL: ISLAND2 0x05d2d160
extern int g_unk0x05d2d160;
// GLOBAL: ISLAND2 0x05d290f0
extern struct Matrix4 g_unk0x05d290f0;
// 1 divided by the distance at which nothing is drawn any more.
// GLOBAL: ISLAND2 0x05d2d158
extern float g_unk0x05d2d158;

// Keeps the particle sources and draws them. FUN_00433530 makes the only one.
// VTABLE: ISLAND2 0x00887150
class cUnk887150 {
public:
	cUnk887150(char* a, const char* b, int c);
	virtual ~cUnk887150();

	void FUN_00433d60();
	class cUnk436d20* FUN_00433ea0();
	void FUN_00433ec0(class cUnk436d20* a);
	void FUN_00433ed0();
	void FUN_00433ee0();
	void FUN_00433ef0();
	int FUN_00433f90();
	void FUN_00434050();
	int FUN_00434190(int a, struct sUnk00868de0* b, struct sUnk00868f30* c);
	void FUN_00434360();
	void FUN_00434390(struct sUnk00436bc0* a);
	int FUN_004343e0(const char* name, struct Matrix4* b, struct Vector3* c, struct Vector3* d, int e, int f, int g);
	int FUN_00434490(const char* name, struct Matrix4* b, struct Vector3* c, struct Vector3* d, int e, int f, int g);
	void FUN_00434520(int a, struct Matrix4* b);
	void FUN_004345d0(int a, int b, short c, short d);
	void FUN_004346b0(int a);
	void FUN_004346d0(int a, struct sUnk00401b8e* b);
	void FUN_00434700(int a, int b, void* c);
	void FUN_00434780();

	class cUnk436d20* unk0x04;		// 150 sources
	class cUnk436d20* unk0x08;		// the sources of the splashes
	class cUnk436d20* unk0x0c;		// the first of those that is free
	class cUnk436260* unk0x10;		// 150 swirls
	int unk0x14;				// how many of unk0x20
	int unk0x18;				// how many of unk0x28
	int unk0x1c;				// how many of unk0x08
	struct sUnk00436bc0** unk0x20;		// what is drawn in this frame
	float* unk0x24;				// the sizes of those
	struct sUnk00436bc0** unk0x28;
	float unk0x2c;				// from FUN_0040a6b0
	float unk0x30;
	float unk0x34;
	float unk0x38;				// unk0x2c divided by unk0x34
	int unk0x3c;				// the sprites
	struct Vector3* unk0x40;
	struct sUnk00868de0* unk0x44;
	struct sUnk00868f30* unk0x48;
	int unk0x4c;
	int unk0x50;
};

#endif
