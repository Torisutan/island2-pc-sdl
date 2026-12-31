// No assert names this file.
#include <string.h>

#include "PCDBG_File.h"
#include "Collision.h"
#include "GSMS_MI.h"
#include "notset.h"
#include "SwapText.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00418c80.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"

#define max(a, b) (((a) > (b)) ? (a) : (b))

struct sUnk008998d8 {
	int unk0x00; // an index into g_unk0x00975e78, or -1 for an actor
	int unk0x04;
	struct sUnk00425a90* unk0x08;
	intptr_t unk0x0c;
	struct sUnk00425a90* unk0x10;
	int unk0x14;
};

struct sUnk0089c830 {
	int unk0x00;
	int unk0x04;
	int unk0x08;
};

struct sUnk0089c9b0 {
	int unk0x00;
	struct sUnk008998d8* unk0x04;
	int unk0x08;
	int unk0x0c;
	int unk0x10;
	struct sUnk0089c830* unk0x14;
};

struct sUnk0089cbd8 {
	int unk0x00;
	int unk0x04;
};

struct sUnk0089cc08 {
	int unk0x00;
	unsigned char unk0x04;
	unsigned char unk0x05;
};

struct sUnk009cc500 {
	unsigned char unk0x00;
	unsigned char unk0x01;
};

struct sUnk009cc880 {
	int unk0x00;
	int unk0x04;
	struct Matrix4 unk0x08;
};

// GLOBAL: ISLAND2 0x008998d8
struct sUnk008998d8 g_unk0x008998d8[] = {
	{ -1, 83, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 252, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 180, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 312, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 313, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 315, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 316, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 317, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 111, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 314, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 305, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 306, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 307, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 308, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 309, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 310, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 311, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 371, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 372, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 373, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 349, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 348, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 347, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x00899b00
struct sUnk008998d8 g_unk0x00899b00[] = {
	{ -1, 89, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 152, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 166, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 174, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 175, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 176, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 177, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 178, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 78, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 167, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 168, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 169, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 170, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 171, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 172, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 173, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 196, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 195, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 194, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x00899cc8
struct sUnk008998d8 g_unk0x00899cc8[] = {
	{ -1, 125, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 126, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 95, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 130, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 131, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 133, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 134, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 135, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 132, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 87, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 127, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 128, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 73, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 80, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 79, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 129, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 209, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 208, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 207, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x00899e90
struct sUnk008998d8 g_unk0x00899e90[] = {
	{ -1, 88, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 89, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 34, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 94, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 95, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 97, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 98, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 99, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 96, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 19, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 22, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 76, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 90, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 91, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 92, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 93, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 102, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 101, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 100, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x0089a058
struct sUnk008998d8 g_unk0x0089a058[] = {
	{ -1, 253, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 254, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 44, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 260, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 261, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 263, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 264, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 265, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 262, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 34, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 255, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 256, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 49, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 257, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 258, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 259, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 269, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 268, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 267, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x0089a220
struct sUnk008998d8 g_unk0x0089a220[] = {
	{ -1, 104, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 105, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 106, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 111, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 112, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 114, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 115, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 116, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 113, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 107, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 108, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 109, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 110, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 117, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 118, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 74, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 77, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 80, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 135, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 121, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 120, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ -1, 119, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x0089a430
struct sUnk008998d8 g_unk0x0089a430[] = {
	{ 1, 1, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 5, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 9, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 13, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 15, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 19, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 30, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 33, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 43, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 45, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 49, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 51, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 57, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 58, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 75, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 77, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 80, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 73, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 131, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 38, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 36, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 55, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 62, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 101, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 180, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 110, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 159, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 160, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 125, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 162, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 116, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 140, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 148, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 98, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 120, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 128, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 176, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 117, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 126, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 166, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 141, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 108, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 109, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 168, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 171, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 174, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 175, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 114, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 177, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 122, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 94, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 143, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 169, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 179, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 95, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 107, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 87, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 127, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 127, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 139, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 165, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 133, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 121, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 1, 136, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x0089aa30
struct sUnk008998d8 g_unk0x0089aa30[] = {
	{ 0, 129, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 107, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 95, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 68, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 123, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 2, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 108, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 114, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 149, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 71, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 116, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 113, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 106, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 139, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 118, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 70, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 79, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 100, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 102, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 150, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 80, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 74, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 63, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 46, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 26, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 30, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 125, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 127, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 97, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 13, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 16, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 6, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 21, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 76, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 91, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 51, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 144, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 90, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 98, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 132, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 110, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 85, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 86, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 136, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 141, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 142, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 143, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 88, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 145, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 93, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 73, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 111, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 137, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 148, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 75, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 84, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 65, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 99, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 99, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 109, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 131, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 103, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 92, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 104, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x0089b030
struct sUnk008998d8 g_unk0x0089b030[] = {
	{ 0, 67, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 53, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 41, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 19, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 64, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 2, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 54, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 59, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 81, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 21, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 60, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 58, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 52, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 73, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 63, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 20, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 28, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 46, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 48, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 82, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 30, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 23, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 17, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 27, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 80, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 34, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 65, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 66, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 42, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 68, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 36, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 56, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 61, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 25, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 38, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 45, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 6, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 37, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 43, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 70, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 10, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 32, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 33, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 71, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 74, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 75, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 76, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 35, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 77, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 40, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 22, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 57, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 72, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 79, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 24, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 31, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 18, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 44, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 44, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 55, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 69, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 49, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 39, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 50, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x0089b630
struct sUnk008998d8 g_unk0x0089b630[] = {
	{ 0, 66, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 52, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 40, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 19, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 63, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 2, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 53, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 58, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 81, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 21, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 59, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 57, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 51, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 72, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 62, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 20, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 27, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 45, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 47, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 82, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 29, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 23, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 17, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 26, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 80, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 33, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 64, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 65, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 41, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 67, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 35, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 55, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 60, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 25, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 37, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 44, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 6, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 36, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 42, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 69, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 10, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 31, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 32, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 70, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 73, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 75, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 76, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 34, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 77, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 39, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 22, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 56, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 71, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 79, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 24, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 30, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 18, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 43, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 43, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 54, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 68, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 48, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 38, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 49, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x0089bc30
struct sUnk008998d8 g_unk0x0089bc30[] = {
	{ 0, 75, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 61, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 47, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 27, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 72, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 19, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 62, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 67, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 89, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 29, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 68, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 66, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 60, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 81, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 71, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 28, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 35, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 53, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 55, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 90, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 37, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 31, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 24, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 34, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 88, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 41, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 73, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 74, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 49, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 76, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 43, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 64, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 69, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 1, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 44, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 52, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 10, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 5, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 50, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 78, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 14, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 39, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 40, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 79, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 82, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 83, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 84, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 42, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 85, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 46, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 30, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 65, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 80, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 87, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 32, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 38, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 26, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 51, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 51, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 63, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 77, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 56, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 45, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 58, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x0089c230
struct sUnk008998d8 g_unk0x0089c230[] = {
	{ 0, 73, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 57, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 9, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 19, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 70, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 69, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 58, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 64, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 92, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 21, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 65, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 63, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 56, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 79, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 68, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 20, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 28, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 46, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 51, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 93, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 30, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 24, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 17, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 27, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 91, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 34, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 71, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 72, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 42, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 74, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 36, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 60, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 66, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 26, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 38, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 45, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 86, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 37, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 43, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 76, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 61, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 32, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 33, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 77, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 80, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 84, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 85, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 35, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 88, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 40, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 22, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 62, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 78, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 90, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 25, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 31, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 18, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 44, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 44, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 59, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 75, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 53, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 39, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
	{ 0, 54, (struct sUnk00425a90*) NOT_SET, NOT_SET, (struct sUnk00425a90*) NOT_SET, 0 },
};

// GLOBAL: ISLAND2 0x0089c830
struct sUnk0089c830 g_unk0x0089c830[] = {
	{ 73, 71, 10 },
	{ 140, 104, 10 },
	{ 128, 129, 10 },
	{ 143, 137, 3 },
	{ -1, -1, 0 },
};

// GLOBAL: ISLAND2 0x0089c870
struct sUnk0089c830 g_unk0x0089c870[] = {
	{ 100, 146, 10 },
	{ 6, 5, 10 },
	{ 51, 48, 10 },
	{ 111, 105, 3 },
	{ -1, -1, 0 },
};

// GLOBAL: ISLAND2 0x0089c8b0
struct sUnk0089c830 g_unk0x0089c8b0[] = {
	{ 46, 78, 10 },
	{ 56, 29, 10 },
	{ 45, 47, 10 },
	{ 57, 51, 3 },
	{ -1, -1, 0 },
};

// GLOBAL: ISLAND2 0x0089c8f0
struct sUnk0089c830 g_unk0x0089c8f0[] = {
	{ 45, 78, 10 },
	{ 55, 28, 10 },
	{ 44, 46, 10 },
	{ 56, 50, 3 },
	{ -1, -1, 0 },
};

// GLOBAL: ISLAND2 0x0089c930
struct sUnk0089c830 g_unk0x0089c930[] = {
	{ 53, 86, 10 },
	{ 64, 36, 10 },
	{ 52, 54, 10 },
	{ 65, 59, 3 },
	{ -1, -1, 0 },
};

// GLOBAL: ISLAND2 0x0089c970
struct sUnk0089c830 g_unk0x0089c970[] = {
	{ 46, 89, 10 },
	{ 60, 29, 10 },
	{ 45, 47, 10 },
	{ 62, 55, 3 },
	{ -1, -1, 0 },
};

// GLOBAL: ISLAND2 0x0089c9b0
struct sUnk0089c9b0 g_unk0x0089c9b0[] = {
	{ 23, g_unk0x008998d8, 0, -1, -1, NULL },
	{ 64, g_unk0x0089a430, 10, 5, 0, g_unk0x0089c830 },
	{ 19, g_unk0x00899b00, 0, -1, -1, NULL },
	{ 64, g_unk0x0089aa30, 10, 5, 0, g_unk0x0089c870 },
	{ 19, g_unk0x00899cc8, 0, -1, -1, NULL },
	{ 64, g_unk0x0089b030, 10, 5, 0, g_unk0x0089c8b0 },
	{ 19, g_unk0x00899e90, 0, -1, -1, NULL },
	{ 64, g_unk0x0089b630, 10, 5, 0, g_unk0x0089c8f0 },
	{ 19, g_unk0x0089a058, 0, -1, -1, NULL },
	{ 64, g_unk0x0089bc30, 10, 5, 0, g_unk0x0089c930 },
	{ 22, g_unk0x0089a220, 0, -1, -1, NULL },
	{ 64, g_unk0x0089c230, 10, 5, 0, g_unk0x0089c970 },
	{ -1, NULL, 0, -1, 0, NULL },
};

// The number of entries in each list of g_unk0x0089c9b0 at the five stages of the story.
// GLOBAL: ISLAND2 0x0089cae8
int g_unk0x0089cae8[][5] = {
	{ 9, 10, 16, 23, 23 },
	{ 23, 33, 41, 44, 64 },
	{ 8, 9, 15, 19, 19 },
	{ 23, 33, 41, 44, 64 },
	{ 8, 9, 15, 19, 19 },
	{ 23, 33, 41, 44, 64 },
	{ 8, 9, 15, 19, 19 },
	{ 23, 33, 41, 44, 64 },
	{ 8, 9, 15, 19, 19 },
	{ 23, 33, 41, 44, 64 },
	{ 8, 9, 19, 22, 22 },
	{ 23, 33, 41, 44, 64 },
};

// GLOBAL: ISLAND2 0x0089cbd8
struct sUnk0089cbd8 g_unk0x0089cbd8[] = {
	{ 0, 176 },
	{ 176, 98 },
	{ 274, 91 },
	{ 365, 48 },
	{ 413, 22 },
	{ 435, 13 },
};

// GLOBAL: ISLAND2 0x0089cc08
struct sUnk0089cc08 g_unk0x0089cc08[448] = {
	{ 73, 0, 6 },
	{ 81, 0, 3 },
	{ 82, 0, 3 },
	{ 83, 0, 0 },
	{ 84, 0, 0 },
	{ 85, 0, 0 },
	{ 86, 0, 0 },
	{ 87, 0, 0 },
	{ 88, 0, 0 },
	{ 89, 0, 0 },
	{ 90, 0, 0 },
	{ 91, 0, 0 },
	{ 92, 0, 0 },
	{ 93, 0, 0 },
	{ 94, 0, 0 },
	{ 95, 0, 0 },
	{ 96, 0, 0 },
	{ 97, 0, 0 },
	{ 98, 0, 0 },
	{ 99, 0, 0 },
	{ 100, 0, 0 },
	{ 101, 0, 0 },
	{ 102, 0, 0 },
	{ 103, 0, 0 },
	{ 104, 0, 0 },
	{ 105, 0, 0 },
	{ 106, 0, 0 },
	{ 107, 0, 0 },
	{ 108, 0, 0 },
	{ 109, 0, 0 },
	{ 110, 0, 0 },
	{ 180, 0, 2 },
	{ 181, 0, 2 },
	{ 182, 0, 2 },
	{ 183, 0, 2 },
	{ 184, 0, 2 },
	{ 185, 0, 2 },
	{ 186, 0, 2 },
	{ 187, 0, 2 },
	{ 188, 0, 2 },
	{ 189, 0, 2 },
	{ 190, 0, 2 },
	{ 191, 0, 2 },
	{ 192, 0, 2 },
	{ 193, 0, 2 },
	{ 194, 0, 2 },
	{ 195, 0, 2 },
	{ 196, 0, 2 },
	{ 197, 0, 2 },
	{ 198, 0, 2 },
	{ 199, 0, 2 },
	{ 200, 0, 2 },
	{ 201, 0, 2 },
	{ 202, 0, 2 },
	{ 203, 0, 2 },
	{ 204, 0, 2 },
	{ 205, 0, 2 },
	{ 206, 0, 2 },
	{ 207, 0, 2 },
	{ 208, 0, 2 },
	{ 209, 0, 2 },
	{ 210, 0, 2 },
	{ 211, 0, 2 },
	{ 212, 0, 2 },
	{ 213, 0, 2 },
	{ 214, 0, 2 },
	{ 215, 0, 2 },
	{ 216, 0, 2 },
	{ 217, 0, 2 },
	{ 218, 0, 2 },
	{ 219, 0, 2 },
	{ 220, 0, 2 },
	{ 221, 0, 2 },
	{ 222, 0, 2 },
	{ 223, 0, 2 },
	{ 224, 0, 2 },
	{ 225, 0, 2 },
	{ 226, 0, 2 },
	{ 227, 0, 2 },
	{ 228, 0, 2 },
	{ 229, 0, 2 },
	{ 230, 0, 2 },
	{ 231, 0, 2 },
	{ 232, 0, 2 },
	{ 233, 0, 2 },
	{ 234, 0, 2 },
	{ 235, 0, 2 },
	{ 236, 0, 2 },
	{ 237, 0, 2 },
	{ 238, 0, 2 },
	{ 239, 0, 2 },
	{ 240, 0, 2 },
	{ 241, 0, 2 },
	{ 242, 0, 2 },
	{ 243, 0, 2 },
	{ 244, 0, 2 },
	{ 245, 0, 2 },
	{ 246, 0, 2 },
	{ 247, 0, 2 },
	{ 248, 0, 2 },
	{ 249, 0, 2 },
	{ 250, 0, 2 },
	{ 251, 0, 2 },
	{ 252, 0, 1 },
	{ 253, 0, 1 },
	{ 254, 0, 1 },
	{ 255, 0, 1 },
	{ 256, 0, 1 },
	{ 257, 0, 1 },
	{ 258, 0, 1 },
	{ 259, 0, 1 },
	{ 260, 0, 1 },
	{ 261, 0, 1 },
	{ 262, 0, 1 },
	{ 263, 0, 1 },
	{ 264, 0, 1 },
	{ 265, 0, 1 },
	{ 266, 0, 1 },
	{ 267, 0, 1 },
	{ 268, 0, 1 },
	{ 269, 0, 1 },
	{ 270, 0, 1 },
	{ 271, 0, 1 },
	{ 272, 0, 1 },
	{ 273, 0, 1 },
	{ 274, 0, 1 },
	{ 275, 0, 1 },
	{ 276, 0, 1 },
	{ 277, 0, 1 },
	{ 278, 0, 1 },
	{ 279, 0, 1 },
	{ 280, 0, 1 },
	{ 281, 0, 1 },
	{ 282, 0, 1 },
	{ 283, 0, 1 },
	{ 284, 0, 1 },
	{ 285, 0, 1 },
	{ 286, 0, 1 },
	{ 287, 0, 1 },
	{ 288, 0, 1 },
	{ 289, 0, 1 },
	{ 290, 0, 1 },
	{ 291, 0, 1 },
	{ 292, 0, 1 },
	{ 293, 0, 1 },
	{ 10, 1, 0 },
	{ 11, 1, 1 },
	{ 12, 1, 2 },
	{ 13, 1, 2 },
	{ 14, 1, 3 },
	{ 15, 1, 4 },
	{ 27, 1, 6 },
	{ 28, 1, 7 },
	{ 31, 1, 4 },
	{ 32, 1, 8 },
	{ 33, 1, 9 },
	{ 34, 1, 0 },
	{ 35, 1, 10 },
	{ 36, 1, 11 },
	{ 37, 1, 7 },
	{ 38, 1, 21 },
	{ 40, 1, 12 },
	{ 39, 1, 13 },
	{ 41, 1, 13 },
	{ 42, 1, 13 },
	{ 43, 1, 22 },
	{ 45, 1, 1 },
	{ 47, 1, 14 },
	{ 48, 1, 15 },
	{ 50, 1, 16 },
	{ 49, 1, 18 },
	{ 29, 1, 20 },
	{ 30, 1, 19 },
	{ 46, 1, 17 },
	{ 111, 0, 8 },
	{ 360, 0, 8 },
	{ 89, 2, 0 },
	{ 90, 2, 0 },
	{ 91, 2, 0 },
	{ 92, 2, 0 },
	{ 93, 2, 0 },
	{ 94, 2, 0 },
	{ 95, 2, 0 },
	{ 96, 2, 0 },
	{ 97, 2, 0 },
	{ 98, 2, 0 },
	{ 99, 2, 0 },
	{ 100, 2, 0 },
	{ 101, 2, 0 },
	{ 102, 2, 0 },
	{ 103, 2, 0 },
	{ 104, 2, 0 },
	{ 105, 2, 0 },
	{ 106, 2, 0 },
	{ 107, 2, 0 },
	{ 108, 2, 0 },
	{ 109, 2, 0 },
	{ 110, 2, 0 },
	{ 111, 2, 0 },
	{ 112, 2, 0 },
	{ 113, 2, 0 },
	{ 114, 2, 0 },
	{ 115, 2, 0 },
	{ 116, 2, 0 },
	{ 117, 2, 0 },
	{ 118, 2, 0 },
	{ 119, 2, 0 },
	{ 120, 2, 0 },
	{ 121, 2, 0 },
	{ 122, 2, 0 },
	{ 123, 2, 0 },
	{ 124, 2, 0 },
	{ 125, 2, 0 },
	{ 126, 2, 0 },
	{ 127, 2, 0 },
	{ 128, 2, 0 },
	{ 129, 2, 0 },
	{ 130, 2, 0 },
	{ 131, 2, 0 },
	{ 132, 2, 0 },
	{ 133, 2, 0 },
	{ 134, 2, 0 },
	{ 135, 2, 0 },
	{ 136, 2, 0 },
	{ 137, 2, 0 },
	{ 138, 2, 0 },
	{ 139, 2, 0 },
	{ 140, 2, 0 },
	{ 141, 2, 0 },
	{ 142, 2, 0 },
	{ 143, 2, 0 },
	{ 144, 2, 0 },
	{ 145, 2, 0 },
	{ 146, 2, 0 },
	{ 147, 2, 0 },
	{ 148, 2, 0 },
	{ 149, 2, 0 },
	{ 152, 2, 1 },
	{ 153, 2, 1 },
	{ 154, 2, 1 },
	{ 155, 2, 1 },
	{ 156, 2, 1 },
	{ 157, 2, 1 },
	{ 158, 2, 1 },
	{ 159, 2, 1 },
	{ 78, 2, 8 },
	{ 79, 2, 8 },
	{ 80, 2, 8 },
	{ 81, 2, 8 },
	{ 82, 2, 8 },
	{ 83, 2, 8 },
	{ 24, 3, 31 },
	{ 25, 3, 29 },
	{ 26, 3, 30 },
	{ 27, 3, 29 },
	{ 28, 3, 30 },
	{ 29, 3, 32 },
	{ 30, 3, 32 },
	{ 31, 3, 32 },
	{ 32, 3, 32 },
	{ 33, 3, 24 },
	{ 34, 3, 25 },
	{ 35, 3, 12 },
	{ 36, 3, 13 },
	{ 37, 3, 23 },
	{ 38, 3, 23 },
	{ 39, 3, 23 },
	{ 40, 3, 13 },
	{ 41, 3, 23 },
	{ 42, 3, 23 },
	{ 43, 3, 23 },
	{ 44, 3, 23 },
	{ 45, 3, 23 },
	{ 47, 3, 30 },
	{ 5, 5, 36 },
	{ 6, 5, 40 },
	{ 7, 5, 28 },
	{ 73, 4, 12 },
	{ 74, 4, 12 },
	{ 75, 4, 12 },
	{ 76, 4, 12 },
	{ 77, 4, 12 },
	{ 87, 4, 9 },
	{ 88, 4, 9 },
	{ 89, 4, 9 },
	{ 95, 4, 2 },
	{ 96, 4, 2 },
	{ 97, 4, 2 },
	{ 98, 4, 2 },
	{ 99, 4, 2 },
	{ 100, 4, 2 },
	{ 101, 4, 2 },
	{ 102, 4, 2 },
	{ 103, 4, 2 },
	{ 79, 4, 14 },
	{ 136, 4, 14 },
	{ 137, 4, 14 },
	{ 138, 4, 14 },
	{ 139, 4, 14 },
	{ 140, 4, 14 },
	{ 141, 4, 14 },
	{ 142, 4, 14 },
	{ 143, 4, 14 },
	{ 144, 4, 14 },
	{ 145, 4, 14 },
	{ 146, 4, 14 },
	{ 147, 4, 14 },
	{ 148, 4, 14 },
	{ 149, 4, 14 },
	{ 150, 4, 14 },
	{ 151, 4, 14 },
	{ 152, 4, 14 },
	{ 153, 4, 14 },
	{ 154, 4, 14 },
	{ 155, 4, 14 },
	{ 156, 4, 14 },
	{ 157, 4, 14 },
	{ 158, 4, 14 },
	{ 159, 4, 14 },
	{ 160, 4, 14 },
	{ 161, 4, 14 },
	{ 162, 4, 14 },
	{ 163, 4, 14 },
	{ 164, 4, 14 },
	{ 165, 4, 14 },
	{ 166, 4, 14 },
	{ 194, 4, 14 },
	{ 195, 4, 14 },
	{ 196, 4, 14 },
	{ 197, 4, 14 },
	{ 198, 4, 14 },
	{ 199, 4, 14 },
	{ 200, 4, 14 },
	{ 201, 4, 14 },
	{ 202, 4, 14 },
	{ 203, 4, 14 },
	{ 204, 4, 14 },
	{ 80, 4, 13 },
	{ 167, 4, 13 },
	{ 168, 4, 13 },
	{ 169, 4, 13 },
	{ 170, 4, 13 },
	{ 171, 4, 13 },
	{ 172, 4, 13 },
	{ 173, 4, 13 },
	{ 174, 4, 13 },
	{ 175, 4, 13 },
	{ 176, 4, 13 },
	{ 177, 4, 13 },
	{ 178, 4, 13 },
	{ 179, 4, 13 },
	{ 180, 4, 13 },
	{ 181, 4, 13 },
	{ 182, 4, 13 },
	{ 183, 4, 13 },
	{ 184, 4, 13 },
	{ 185, 4, 13 },
	{ 186, 4, 13 },
	{ 187, 4, 13 },
	{ 188, 4, 13 },
	{ 189, 4, 13 },
	{ 190, 4, 13 },
	{ 191, 4, 13 },
	{ 192, 4, 13 },
	{ 193, 4, 13 },
	{ 34, 6, 2 },
	{ 35, 6, 2 },
	{ 36, 6, 2 },
	{ 37, 6, 2 },
	{ 38, 6, 2 },
	{ 39, 6, 2 },
	{ 40, 6, 2 },
	{ 41, 6, 2 },
	{ 42, 6, 2 },
	{ 43, 6, 2 },
	{ 44, 6, 2 },
	{ 45, 6, 2 },
	{ 46, 6, 2 },
	{ 47, 6, 2 },
	{ 48, 6, 2 },
	{ 49, 6, 2 },
	{ 58, 6, 2 },
	{ 59, 6, 2 },
	{ 60, 6, 2 },
	{ 61, 6, 2 },
	{ 66, 6, 2 },
	{ 67, 6, 2 },
	{ 73, 6, 2 },
	{ 74, 6, 2 },
	{ 19, 6, 9 },
	{ 50, 6, 9 },
	{ 51, 6, 9 },
	{ 52, 6, 9 },
	{ 53, 6, 9 },
	{ 54, 6, 9 },
	{ 55, 6, 9 },
	{ 64, 6, 9 },
	{ 65, 6, 9 },
	{ 22, 6, 10 },
	{ 25, 6, 10 },
	{ 26, 6, 10 },
	{ 27, 6, 10 },
	{ 28, 6, 10 },
	{ 29, 6, 10 },
	{ 30, 6, 10 },
	{ 31, 6, 10 },
	{ 32, 6, 10 },
	{ 33, 6, 10 },
	{ 76, 6, 11 },
	{ 77, 6, 11 },
	{ 14, 7, 36 },
	{ 15, 7, 40 },
	{ 16, 7, 28 },
	{ 44, 8, 3 },
	{ 87, 8, 3 },
	{ 34, 8, 9 },
	{ 94, 8, 9 },
	{ 95, 8, 9 },
	{ 168, 8, 9 },
	{ 207, 8, 9 },
	{ 226, 8, 9 },
	{ 227, 8, 9 },
	{ 228, 8, 9 },
	{ 49, 8, 12 },
	{ 51, 8, 12 },
	{ 52, 8, 12 },
	{ 57, 8, 12 },
	{ 58, 8, 12 },
	{ 4, 9, 33 },
	{ 5, 9, 37 },
	{ 6, 9, 37 },
	{ 7, 9, 37 },
	{ 13, 9, 36 },
	{ 14, 9, 40 },
	{ 15, 9, 28 },
	{ 3, 11, 2 },
	{ 4, 11, 2 },
	{ 74, 10, 15 },
	{ 75, 10, 16 },
	{ 76, 10, 17 },
	{ 77, 10, 15 },
	{ 78, 10, 16 },
	{ 79, 10, 17 },
	{ 80, 10, 15 },
	{ 81, 10, 16 },
	{ 82, 10, 17 },
	{ 135, 10, 18 },
	{ 136, 10, 18 },
};

// GLOBAL: ISLAND2 0x0089da08
unsigned char g_unk0x0089da08 = 1;

// GLOBAL: ISLAND2 0x009cc500
struct sUnk009cc500 g_unk0x009cc500[448];

// GLOBAL: ISLAND2 0x009cc880
struct sUnk009cc880 g_unk0x009cc880[8];

// GLOBAL: ISLAND2 0x009ccac0
int g_unk0x009ccac0[8];

int g_unk0x009ccae0;

int g_unk0x009ccae4;

// GLOBAL: ISLAND2 0x009ccae8
int g_unk0x009ccae8;

// FUNCTION: ISLAND2 0x00418c80
int FUN_00418c80(struct sUnk00401b8e* a)
{
	int i;
	float range;
	int ret;
	struct Vector3 d;
	float dist;

	ret = -1;
	range = 800.0f;
	for (i = 0; i < g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x64 == 0)
			continue;
		if (&g_unk0x00975e44[i] == a)
			continue;
		if (g_unk0x00975e44[i].unk0x60 & 1) {
			d.x = g_unk0x00975e44[i].unk0x0c.x - a->unk0x0c.x;
			d.y = g_unk0x00975e44[i].unk0x0c.y - a->unk0x0c.y;
			d.z = g_unk0x00975e44[i].unk0x0c.z - a->unk0x0c.z;
			dist = d.x * d.x + d.y * d.y + d.z * d.z;
			if (dist < range) {
				range = dist;
				ret = i;
			}
		}
	}
	return ret;
}

// FUNCTION: ISLAND2 0x00418d7f
void FUN_00418d7f(struct sUnk00418d7f* a)
{
	int i;
	int value;

	for (i = 0; a[i].unk0x00 != -1; i++) {
		a[i].unk0x04 = &g_unk0x00975e44[a[i].unk0x00];
		if (a[i].unk0x08 == (void*) NOT_SET)
			a[i].unk0x08 = FUN_0042a410(a[i].unk0x0c, a[i].unk0x04->unk0x04);
		if (a[i].unk0x10 != -1) {
			value = FUN_00411495(a[i].unk0x10);
			FUN_0042a5f0(a[i].unk0x08, value & 0xff, value >> 8);
		}
	}
	for (i = 0; i < 8; i++)
		g_unk0x009ccac0[i] = -1;
}

// FUNCTION: ISLAND2 0x00418e94
void FUN_00418e94(struct sUnk00418d7f* a, struct sUnk00401b8e* b)
{
	int page;
	int j;
	int i;
	int time;

	FUN_0042a1a0(g_unk0x009ccae0);
	for (i = 0; a[i].unk0x00 != -1; i++) {
		if (b == a[i].unk0x04) {
			if (a[i].unk0x04->unk0x60 & 0x8000)
				return;
			for (j = 0; j < 8; j++) {
				if (g_unk0x009ccac0[j] == i)
					return;
			}
			FUN_0042a700(a[i].unk0x08);
			FUN_0042a5c0(a[i].unk0x08, &page, &time);
			FUN_004114b7(a[i].unk0x10, page + (time << 8));
			if (a[i].unk0x14 != NOT_SET) {
				for (j = 0; j < 8; j++) {
					if (g_unk0x009ccac0[j] == -1) {
						a[i].unk0x04->unk0x60 |= 0x8020;
						g_unk0x009ccac0[j] = i;
						break;
					}
				}
			}
		}
	}
}

// FUNCTION: ISLAND2 0x00419000
void FUN_00419000(struct sUnk00418d7f* a, int b)
{
	FUN_00418e94(a, &g_unk0x00975e44[b]);
}

// FUNCTION: ISLAND2 0x00419020
void FUN_00419020(struct sUnk00418d7f* a)
{
	int status;
	int i;
	int value;

	for (i = 0; i < 8; i++) {
		if (g_unk0x009ccac0[i] > -1) {
			value = g_unk0x009ccac0[i];
			status = FUN_0042cb40(a[value].unk0x14);
			if (status == 2) {
				a[value].unk0x04->unk0x60 &= ~0x8020;
				g_unk0x009ccac0[i] = -1;
			}
		}
	}
}

// FUNCTION: ISLAND2 0x004190b2
void FUN_004190b2(struct sUnk00418d7f* a)
{
	int i;

	for (i = 0; a[i].unk0x00 != -1; i++) {
		FUN_0042a770(a[i].unk0x08);
		a[i].unk0x08 = (void*) NOT_SET;
	}
}

// FUNCTION: ISLAND2 0x00419104
void FUN_00419104(int a)
{
	int phase;
	int newCount;
	int i;
	int less;
	int value;

	value = FUN_00411495(88);
	less = 3;
	if (value < 15)
		phase = 0;
	else if (value < 33)
		phase = 1;
	else if (value < 64)
		phase = 2;
	else if (g_unk0x009ccae4)
		phase = 4;
	else
		phase = 3;
	if (FUN_00411495(73) >= 1 && FUN_00411495(144) >= 1 && FUN_00411495(185) >= 1 && FUN_00411495(143) >= 1)
		less = 2;
	if (FUN_00411495(73) >= 2 && FUN_00411495(144) >= 2 && FUN_00411495(185) >= 2 && FUN_00411495(143) >= 2)
		less = 1;
	if (FUN_00411495(73) >= 3 && FUN_00411495(144) >= 3 && FUN_00411495(185) >= 3 && FUN_00411495(143) >= 3)
		less = 0;
	if (value < 68)
		less = 3;
	for (i = 0; g_unk0x0089c9b0[i].unk0x00 != -1; i++) {
		newCount = g_unk0x0089cae8[i][phase];
		if (i % 2 == 0 && (phase == 3 || phase == 4))
			newCount -= less;
		g_unk0x0089c9b0[i].unk0x00 = newCount;
	}
}

// FUNCTION: ISLAND2 0x004192c7
void FUN_004192c7(int a)
{
	int k;
	int j;
	unsigned int i;

	for (i = 0; i < 8; i++) {
		g_unk0x009cc880[i].unk0x00 = -1;
		g_unk0x009cc880[i].unk0x04 = -1;
	}
	for (i = a * 2; i < (unsigned int) (a * 2 + 2); i++) {
		for (j = 0; j < g_unk0x0089cae8[i][4]; j++) {
			if (g_unk0x0089c9b0[i].unk0x04[j].unk0x00 == -1) {
				g_unk0x0089c9b0[i].unk0x04[j].unk0x08 = g_unk0x00975e44[g_unk0x0089c9b0[i].unk0x04[j].unk0x04].unk0x04;
				g_unk0x0089c9b0[i].unk0x04[j].unk0x0c = g_unk0x00975e44[g_unk0x0089c9b0[i].unk0x04[j].unk0x04].unk0x58;
			}
			else {
				g_unk0x0089c9b0[i].unk0x04[j].unk0x08 = FUN_00425a90(g_unk0x00975e78[g_unk0x0089c9b0[i].unk0x04[j].unk0x00].unk0x08, g_unk0x0089c9b0[i].unk0x04[j].unk0x04);
				FUN_0042b200(g_unk0x0089c9b0[i].unk0x04[j].unk0x08, 1);
				if (g_unk0x0089c9b0[i].unk0x14 != NULL) {
					for (k = 0; g_unk0x0089c9b0[i].unk0x14[k].unk0x00 != -1; k++) {
						if (g_unk0x0089c9b0[i].unk0x14[k].unk0x00 == g_unk0x0089c9b0[i].unk0x04[j].unk0x04) {
							g_unk0x0089c9b0[i].unk0x04[j].unk0x10 = FUN_00425a90(g_unk0x00975e78[g_unk0x0089c9b0[i].unk0x04[j].unk0x00].unk0x08, g_unk0x0089c9b0[i].unk0x14[k].unk0x04);
							FUN_0042b200(g_unk0x0089c9b0[i].unk0x04[j].unk0x10, 1);
							g_unk0x0089c9b0[i].unk0x04[j].unk0x14 = g_unk0x0089c9b0[i].unk0x14[k].unk0x08;
						}
					}
				}
			}
		}
	}
	if (g_unk0x0089da08) {
		for (i = 0; i < 448; i++) {
			g_unk0x009cc500[i].unk0x00 = g_unk0x0089cc08[i].unk0x04;
			g_unk0x009cc500[i].unk0x01 = g_unk0x0089cc08[i].unk0x05;
		}
		g_unk0x0089da08 = 0;
	}
	for (i = g_unk0x0089cbd8[a].unk0x00; i < (unsigned int) (g_unk0x0089cbd8[a].unk0x00 + g_unk0x0089cbd8[a].unk0x04); i++)
		g_unk0x00975e44[g_unk0x0089cc08[i].unk0x00].unk0x64 = (g_unk0x0089cc08[i].unk0x04 << 8) | 1 | (g_unk0x0089cc08[i].unk0x05 << 16);
}

// FUNCTION: ISLAND2 0x00419647
void FUN_00419647(int a, int b)
{
	int i;
	int oldest;
	int least;

	least = 91;
	oldest = 0;

	FUN_0042a1a0(g_unk0x009ccae0);
	for (i = 0; i < 8; i++) {
		if (g_unk0x009cc880[i].unk0x04 == a && g_unk0x009cc880[i].unk0x00 != -2)
			break;
	}
	if (i != 8)
		return;
	for (i = 0; i < 8; i++) {
		if (least > g_unk0x009cc880[i].unk0x00) {
			least = g_unk0x009cc880[i].unk0x00;
			oldest = i;
		}
		if (g_unk0x009cc880[i].unk0x00 < 0) {
			g_unk0x009cc880[i].unk0x00 = 30;
			g_unk0x009cc880[i].unk0x04 = a;
			g_unk0x009cc880[i].unk0x08 = g_unk0x00975e44[a].unk0x0c;
			if (g_unk0x0089c9b0[(g_unk0x00975e44[a].unk0x64 >> 8) & 0xff].unk0x0c == -1)
				g_unk0x00975e44[a].unk0x58 = NOT_SET;
			break;
		}
	}
	if (i == 8) {
		if (g_unk0x0089c9b0[(g_unk0x00975e44[g_unk0x009cc880[oldest].unk0x04].unk0x64 >> 8) & 0xff].unk0x0c == -1) {
			g_unk0x00975e44[g_unk0x009cc880[oldest].unk0x04].unk0x0c = g_unk0x009cc880[oldest].unk0x08;
			g_unk0x00975e44[g_unk0x009cc880[oldest].unk0x04].unk0x58 = NOT_SET;
		}
		g_unk0x009cc880[oldest].unk0x00 = 30;
		g_unk0x009cc880[oldest].unk0x04 = a;
		g_unk0x009cc880[oldest].unk0x08 = g_unk0x00975e44[g_unk0x009cc880[oldest].unk0x04].unk0x0c;
	}
}

// FUNCTION: ISLAND2 0x00419854
void FUN_00419854(int a, struct sUnk00401b8e* b)
{
	unsigned char block;
	unsigned char kind;
	struct Vector3 between;
	struct Vector3 pos;
	int n;
	struct Matrix4 matrix;
	struct Vector3 sizes;
	struct Vector3 here;
	float rad;
	struct Vector3 other;
	float dist;
	struct Vector3 bbox;
	float turn;
	struct Vector3 size;

	FUN_00429510(b, &pos, &bbox);
	FUN_004227e6(&here, &b->unk0x0c, &pos);
	COPY_POSITION(pos, b);
	here.x += pos.x;
	here.y += pos.y;
	here.z += pos.z;
	rad = max(bbox.x, bbox.z);
	for (n = 0; n < 8; n++) {
		if (g_unk0x009cc880[n].unk0x00 == -1)
			continue;
		kind = (g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x64 >> 8) & 0xff;
		block = (g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x64 >> 16) & 0xff;
		if (g_unk0x009cc880[n].unk0x00 == 15) {
			block++;
			if (block >= g_unk0x0089c9b0[kind].unk0x00)
				block = 0;
			if (g_unk0x0089c9b0[kind].unk0x0c == -1) {
				g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x04 = g_unk0x0089c9b0[kind].unk0x04[block].unk0x08;
			}
			else {
				FUN_004258d0(g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x04, g_unk0x0089c9b0[kind].unk0x04[block].unk0x08, g_unk0x0089c9b0[kind].unk0x08, g_unk0x0089c9b0[kind].unk0x0c);
				if (g_unk0x0089c9b0[kind].unk0x10 != -1)
					FUN_00425910(g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x04, g_unk0x0089c9b0[kind].unk0x10);
				if (g_unk0x0089c9b0[kind].unk0x04[block].unk0x10 != (struct sUnk00425a90*) NOT_SET)
					FUN_004258d0(g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x04, g_unk0x0089c9b0[kind].unk0x04[block].unk0x10, g_unk0x0089c9b0[kind].unk0x04[block].unk0x14, g_unk0x0089c9b0[kind].unk0x10);
			}
			g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x64 = (kind << 8) | 1 | (block << 16);
		}
		if (g_unk0x009cc880[n].unk0x00 != -2) {
			if (g_unk0x0089c9b0[kind].unk0x0c == -1) {
				if (g_unk0x009cc880[n].unk0x00 <= 15) {
					turn = g_unk0x009cc880[n].unk0x00 * PI / 8.5f;
					sizes.x = (15 - g_unk0x009cc880[n].unk0x00) / 15.0f;
					sizes.y = (15 - g_unk0x009cc880[n].unk0x00) / 15.0f;
					sizes.z = (15 - g_unk0x009cc880[n].unk0x00) / 15.0f;
				}
				else {
					turn = (30 - g_unk0x009cc880[n].unk0x00) * PI / 8.5f;
					sizes.x = (g_unk0x009cc880[n].unk0x00 - 15) / 15.0f;
					sizes.y = (g_unk0x009cc880[n].unk0x00 - 15) / 15.0f;
					sizes.z = (g_unk0x009cc880[n].unk0x00 - 15) / 15.0f;
				}
				FUN_00422342(&matrix, 0.0f, turn, 0.0f, 0.0f, 0.0f, 0.0f, sizes.x, sizes.y, sizes.z);
				FUN_004225e5(&g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x0c, &g_unk0x009cc880[n].unk0x08, &matrix);
			}
			else {
				if (g_unk0x009cc880[n].unk0x00 <= 15) {
					turn = g_unk0x009cc880[n].unk0x00 * PI / 8.5f;
					sizes.x = (g_unk0x009cc880[n].unk0x00 + 5) / 5.0f;
					sizes.y = (g_unk0x009cc880[n].unk0x00 + 5) / 5.0f;
					sizes.z = (g_unk0x009cc880[n].unk0x00 + 5) / 5.0f;
				}
				else {
					turn = (30 - g_unk0x009cc880[n].unk0x00) * PI / 8.5f;
					sizes.x = (35 - g_unk0x009cc880[n].unk0x00) / 5.0f;
					sizes.y = (35 - g_unk0x009cc880[n].unk0x00) / 5.0f;
					sizes.z = (35 - g_unk0x009cc880[n].unk0x00) / 5.0f;
				}
				FUN_00422342(&g_unk0x009cc880[n].unk0x08, 0.0f, turn, 0.0f, 0.0f, 0.0f, 0.0f, sizes.x, sizes.y, sizes.z);
				FUN_004258b0(g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x04, g_unk0x0089c9b0[kind].unk0x0c, &g_unk0x009cc880[n].unk0x08);
				if (g_unk0x0089c9b0[kind].unk0x04[block].unk0x10 != (struct sUnk00425a90*) NOT_SET)
					FUN_004258b0(g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x04, g_unk0x0089c9b0[kind].unk0x10, &g_unk0x009cc880[n].unk0x08);
			}
			g_unk0x009cc880[n].unk0x00--;
		}
		if (g_unk0x009cc880[n].unk0x00 == -1) {
			if (g_unk0x0089c9b0[kind].unk0x0c == -1) {
				g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x0c = g_unk0x009cc880[n].unk0x08;
				g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x58 = g_unk0x0089c9b0[kind].unk0x04[block].unk0x0c;
				FUN_00429510(&g_unk0x00975e44[g_unk0x009cc880[n].unk0x04], &pos, &size);
				FUN_004227e6(&other, &g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x0c, &pos);
				COPY_POSITION(pos, &g_unk0x00975e44[g_unk0x009cc880[n].unk0x04]);
				other.x += pos.x;
				other.y += pos.y;
				other.z += pos.z;
				between.x = other.x - here.x;
				between.y = other.y - here.y;
				between.z = other.z - here.z;
				dist = rad + max(size.x, size.z);
				dist = dist * dist;
				if (between.x * between.x + between.y * between.y + between.z * between.z < dist) {
					g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x58 = NOT_SET;
					g_unk0x009cc880[n].unk0x00 = -2;
				}
				else {
					g_unk0x009cc880[n].unk0x04 = -1;
				}
			}
			else {
				FUN_004258b0(g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x04, g_unk0x0089c9b0[kind].unk0x0c, NULL);
				if (g_unk0x0089c9b0[kind].unk0x04[block].unk0x10 != (struct sUnk00425a90*) NOT_SET)
					FUN_004258b0(g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x04, g_unk0x0089c9b0[kind].unk0x10, NULL);
				g_unk0x009cc880[n].unk0x04 = -1;
			}
		}
		if (g_unk0x009cc880[n].unk0x00 == -2) {
			g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x58 = g_unk0x0089c9b0[kind].unk0x04[block].unk0x0c;
			FUN_00429510(&g_unk0x00975e44[g_unk0x009cc880[n].unk0x04], &pos, &size);
			FUN_004227e6(&other, &g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x0c, &pos);
			COPY_POSITION(pos, &g_unk0x00975e44[g_unk0x009cc880[n].unk0x04]);
			other.x += pos.x;
			other.y += pos.y;
			other.z += pos.z;
			between.x = other.x - here.x;
			between.y = other.y - here.y;
			between.z = other.z - here.z;
			dist = rad + max(size.x, size.z);
			dist = dist * dist;
			if (between.x * between.x + between.y * between.y + between.z * between.z < dist) {
				g_unk0x00975e44[g_unk0x009cc880[n].unk0x04].unk0x58 = NOT_SET;
			}
			else {
				g_unk0x009cc880[n].unk0x00 = -1;
				g_unk0x009cc880[n].unk0x04 = -1;
			}
		}
	}
	g_unk0x009ccae8++;
}

// FUNCTION: ISLAND2 0x0041a5a8
int FUN_0041a5a8()
{
	int value;

	value = FUN_00411495(89);
	switch (value) {
	case 2:
	case 31:
	case 32:
	case 33:
		return 0;
	case 6:
		return 1;
	case 11:
		return 2;
	case 13:
		return 3;
	case 19:
		return 4;
	case 27:
		return 5;
	}
	return -2;
}

// FUNCTION: ISLAND2 0x0041a64e
void FUN_0041a64e(int a)
{
	int i;

	if (a == -1)
		a = FUN_0041a5a8();
	if (a < 0)
		return;
	if (a != FUN_0041a5a8())
		return;
	for (i = g_unk0x0089cbd8[a].unk0x00; i < g_unk0x0089cbd8[a].unk0x00 + g_unk0x0089cbd8[a].unk0x04; i++) {
		if (g_unk0x009cc500[i].unk0x01 > g_unk0x0089c9b0[g_unk0x009cc500[i].unk0x00].unk0x00)
			g_unk0x009cc500[i].unk0x01 = g_unk0x0089cc08[i].unk0x05;
		g_unk0x00975e44[g_unk0x0089cc08[i].unk0x00].unk0x64 = (g_unk0x009cc500[i].unk0x00 << 8) | 1 | (g_unk0x009cc500[i].unk0x01 << 16);
		if (g_unk0x0089c9b0[g_unk0x009cc500[i].unk0x00].unk0x0c == -1) {
			g_unk0x00975e44[g_unk0x0089cc08[i].unk0x00].unk0x04 = g_unk0x0089c9b0[g_unk0x009cc500[i].unk0x00].unk0x04[g_unk0x009cc500[i].unk0x01].unk0x08;
			g_unk0x00975e44[g_unk0x0089cc08[i].unk0x00].unk0x58 = g_unk0x0089c9b0[g_unk0x009cc500[i].unk0x00].unk0x04[g_unk0x009cc500[i].unk0x01].unk0x0c;
		}
		else {
			FUN_004258d0(g_unk0x00975e44[g_unk0x0089cc08[i].unk0x00].unk0x04, g_unk0x0089c9b0[g_unk0x009cc500[i].unk0x00].unk0x04[g_unk0x009cc500[i].unk0x01].unk0x08, g_unk0x0089c9b0[g_unk0x009cc500[i].unk0x00].unk0x08, g_unk0x0089c9b0[g_unk0x009cc500[i].unk0x00].unk0x0c);
		}
		// Only in the German program. FUN_00419854 does the same in both.
		if (!IsEnglishEdition()) {
			const struct sUnk0089c9b0* kind = &g_unk0x0089c9b0[g_unk0x009cc500[i].unk0x00];
			const struct sUnk008998d8* block = &kind->unk0x04[g_unk0x009cc500[i].unk0x01];
			struct sUnk00425a90* model = g_unk0x00975e44[g_unk0x0089cc08[i].unk0x00].unk0x04;

			if (kind->unk0x10 != -1)
				FUN_00425910(model, kind->unk0x10);
			if (block->unk0x10 != (struct sUnk00425a90*) NOT_SET)
				FUN_004258d0(model, block->unk0x10, block->unk0x14, kind->unk0x10);
		}
	}
}

// FUNCTION: ISLAND2 0x0041a83b
void FUN_0041a83b()
{
	int region;
	int i;

	region = FUN_0041a5a8();
	if (region < 0)
		return;
	for (i = g_unk0x0089cbd8[region].unk0x00; i < g_unk0x0089cbd8[region].unk0x00 + g_unk0x0089cbd8[region].unk0x04; i++) {
		g_unk0x009cc500[i].unk0x00 = (g_unk0x00975e44[g_unk0x0089cc08[i].unk0x00].unk0x64 >> 8) & 0xff;
		g_unk0x009cc500[i].unk0x01 = (g_unk0x00975e44[g_unk0x0089cc08[i].unk0x00].unk0x64 >> 16) & 0xff;
	}
}

// FUNCTION: ISLAND2 0x0041a8de
int FUN_0041a8de(void* a)
{
	FUN_0041a83b();
	memcpy(a, g_unk0x009cc500, sizeof(g_unk0x009cc500));
	return sizeof(g_unk0x009cc500);
}

// FUNCTION: ISLAND2 0x0041a903
void FUN_0041a903(void* a, int b)
{
	if (b != sizeof(g_unk0x009cc500))
		return;
	memcpy(g_unk0x009cc500, a, b);
}

// FUNCTION: ISLAND2 0x0041a928
void FUN_0041a928(int a)
{
	int region;
	int i;

	region = FUN_0041a5a8();
	if (a) {
		for (i = 0; i < 448; i++) {
			g_unk0x009cc500[i].unk0x00 = g_unk0x0089cc08[i].unk0x04;
			g_unk0x009cc500[i].unk0x01 = g_unk0x0089cc08[i].unk0x05;
		}
	}
	else {
		if (region < 0)
			return;
		for (i = g_unk0x0089cbd8[region].unk0x00; i < g_unk0x0089cbd8[region].unk0x00 + g_unk0x0089cbd8[region].unk0x04; i++) {
			g_unk0x009cc500[i].unk0x00 = g_unk0x0089cc08[i].unk0x04;
			g_unk0x009cc500[i].unk0x01 = g_unk0x0089cc08[i].unk0x05;
		}
	}
	FUN_0041a64e(region);
}
