#ifndef UNK00401A20_H
#define UNK00401A20_H

#include <stddef.h>
#include <stdint.h>

#include "vector.h"

struct sUnk00401b8e;
struct sUnk0044406e;
struct sUnk0041abfe;
struct sUnk00424c9c;
struct sUnk00425a90;

struct sUnk0041af55 {
	int (*unk0x00)(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d);
	int (*unk0x04)(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
	int (*unk0x08)(struct sUnk00401b8e* a, struct sUnk0041abfe* b);
	int (*unk0x0c)(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d);
	int (*unk0x10)(struct sUnk0041abfe* a, void* b);
	int (*unk0x14)(struct sUnk0041abfe* a, void** b);
};

struct sUnk0041abfe {
	int unk0x00;
	struct sUnk0041af55* unk0x04;
	int unk0x08;
	unsigned short unk0x0c;
	unsigned short unk0x0e;
	struct sUnk0041abfe* unk0x10;
};

// The move of an actor that FUN_00876813 checks for collisions.
struct sUnk00876813 {
	struct Vector3 unk0x00;
	struct Vector3 unk0x0c;
	struct Vector3 unk0x18;
	float unk0x24;
	float unk0x28;
	int unk0x2c;
	struct Vector3 unk0x30;
	int unk0x3c;
	float unk0x40;
	intptr_t unk0x44; // the actor that was hit, or 1
};

struct sUnk0044406e {
	struct sUnk0041abfe* unk0x00;
	struct sUnk0041abfe* unk0x04;
	int unk0x08;
	int unk0x0c;
	int unk0x10;
	int unk0x14;
	float unk0x18;
	float unk0x1c;
	struct sUnk00876813 unk0x20;
};

struct sUnk00401b8e {
	char unk0x00[4];
	struct sUnk00425a90* unk0x04;
	void* unk0x08;
	struct Matrix4 unk0x0c;
	float unk0x4c;
	float unk0x50;
	float unk0x54;
	intptr_t unk0x58; // the collision file: struct sUnk00426310*, struct sUnk00429720*
	struct sUnk0044406e* unk0x5c;
	short unk0x60;
	short unk0x62;
	int unk0x64;
};

// The parts of a kind of figure.
struct sUnk00975e78 {
	char unk0x00[4];
	int unk0x04;
	struct sUnk00425a90* unk0x08;
};

// Copies the position of an actor. The order and the parentheses show in 145 functions (docs/matching.md).
#define COPY_POSITION(to, from) \
	(to).y = ((from)->unk0x0c.y); \
	(to).x = ((from)->unk0x0c.x); \
	(to).z = ((from)->unk0x0c.z)

// The height of an actor. Copies with fld and fstp show its parentheses in 34 places of 15 files; no other member has them as often.
#define ACTOR_HEIGHT(actor) ((actor)->unk0x0c.y)

// The same copy between any two vectors or matrices.
#define COPY_VECTOR(to, from) \
	(to).y = ((from).y); \
	(to).x = ((from).x); \
	(to).z = ((from).z)

// Copies a row of a matrix, such as the direction of an actor. The values are copied with fld and fstp, which shows their parentheses.
#define COPY_ROW(to, matrix, row) \
	(to).x = ((matrix).m[row][0]); \
	(to).y = ((matrix).m[row][1]); \
	(to).z = ((matrix).m[row][2])

// The names of actors have four letters.
#define SAME_NAME(a, b) (*(const int*) (a) == *(const int*) (b))

// What a behaviour saves is the end of its structure, from one member on.
#define SAVED_SIZE(type, member) (sizeof(type) - offsetof(type, member))
// The same for a structure that systems with larger pointers make longer: from the offset of the member to that of the end, as in the original.
// If there are pointers among what is saved, FileLayout.h has to be used.
#define SAVED_TO(end, offset) ((end) - (offset))

// GLOBAL: ISLAND2 0x00975e40
extern int g_unk0x00975e40;
// GLOBAL: ISLAND2 0x00975e44
extern struct sUnk00401b8e* g_unk0x00975e44;
// Each list of what a zone has loaded stands behind its length. First the animations, before the actors.
// GLOBAL: ISLAND2 0x00975e38
extern unsigned int g_unk0x00975e38;
// GLOBAL: ISLAND2 0x00975e3c
extern void** g_unk0x00975e3c;
// GLOBAL: ISLAND2 0x00975e48
extern unsigned int g_unk0x00975e48;
// GLOBAL: ISLAND2 0x00975e4c
extern struct sUnk00425a90* g_unk0x00975e4c;
// The meshes.
// GLOBAL: ISLAND2 0x00975e50
extern unsigned int g_unk0x00975e50;
// GLOBAL: ISLAND2 0x00975e54
extern void** g_unk0x00975e54;
// The lists of textures.
// GLOBAL: ISLAND2 0x00975e58
extern unsigned int g_unk0x00975e58;
// GLOBAL: ISLAND2 0x00975e5c
extern int* g_unk0x00975e5c;
// GLOBAL: ISLAND2 0x00975e60
extern unsigned int g_unk0x00975e60;
// GLOBAL: ISLAND2 0x00975e64
extern int* g_unk0x00975e64;
// The collision files.
// GLOBAL: ISLAND2 0x00975e68
extern unsigned int g_unk0x00975e68;
// GLOBAL: ISLAND2 0x00975e6c
extern intptr_t* g_unk0x00975e6c;
// GLOBAL: ISLAND2 0x00975e70
extern int g_unk0x00975e70;
// GLOBAL: ISLAND2 0x00975e74
extern unsigned int g_unk0x00975e74;
// GLOBAL: ISLAND2 0x00975e78
extern struct sUnk00975e78* g_unk0x00975e78;
// The buttons that are held down.
// GLOBAL: ISLAND2 0x00975e7c
extern int g_unk0x00975e7c;

void FUN_00402898();

#endif
