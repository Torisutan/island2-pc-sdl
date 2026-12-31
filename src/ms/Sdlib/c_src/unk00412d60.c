// No assert names this file.
#include <direct.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "Platform.h"
#include "Common/HUD/c_hdrs/DrawHUD.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00418c80.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"
#include "PCDBG_File.h"

// Saves and loads games. A save is a row of values, with a mark after each part:
//   its size, 13, the zone, the time, the state of the story, the game's variables, the HUD, the camera, the animation of each
//   actor, the textures, position and behaviours of each actor, and a checksum.

#define SAVE_SIZE 334988
#define SAVE_VERSION 13

#define MARK_TEXTURES 0x06066006
#define MARK_ACTORS 0x07077007
#define MARK_HEAD 0x08088008
#define MARK_ANIMATIONS 0x09099009
#define MARK_CAMERA 0x0a0aa00a
#define MARK_BEHAVIOUR 0x0b0bb00b
#define MARK_END 0x0c0cc00c
#define MARK_ACTOR 0x0d0dd00d
#define MARK_HUD 0x0e0ee00e
#define MARK_VARIABLES 0x0f0ff00f

// Goes on behind the numBytes bytes that were just copied, unless that is the end of the save.
#define ADVANCE(at, used) \
	at += numBytes; \
	used += numBytes; \
	if (used > SAVE_SIZE) \
	return 0

// What the menu shows of a save.
struct sUnk0097a36c {
	int unk0x00; // the zone, -1 if there is no save
	int unk0x04; // the time
	int unk0x08; // the state of the story
};

// GLOBAL: ISLAND2 0x008993a8
char g_unk0x008993a8 = -1;
// The message of each state of the story.
// GLOBAL: ISLAND2 0x008993ac
char g_unk0x008993ac[71][12] = {
	"FSMSTATE02", "FSMSTATE02", "FSMSTATE02", "FSMSTATE02", "FSMSTATE03", "FSMSTATE04", "FSMSTATE05", "FSMSTATE06",
	"FSMSTATE07", "FSMSTATE08", "FSMSTATE08", "FSMSTATE10", "FSMSTATE10", "FSMSTATE10", "FSMSTATE11", "FSMSTATE15",
	"FSMSTATE15", "FSMSTATE15", "FSMSTATE15", "FSMSTATE17", "FSMSTATE17", "FSMSTATE18", "FSMSTATE19", "FSMSTATE20",
	"FSMSTATE23", "FSMSTATE23", "FSMSTATE23", "FSMSTATE25", "FSMSTATE25", "FSMSTATE26", "FSMSTATE27", "FSMSTATE28",
	"FSMSTATE29", "FSMSTATE30", "FSMSTATE32", "FSMSTATE32", "FSMSTATE34", "FSMSTATE34", "FSMSTATE36", "FSMSTATE36",
	"FSMSTATE38", "FSMSTATE38", "FSMSTATE40", "FSMSTATE40", "FSMSTATE41", "FSMSTATE43", "FSMSTATE43", "FSMSTATE46",
	"FSMSTATE46", "FSMSTATE47", "FSMSTATE47", "FSMSTATE48", "FSMSTATE49", "FSMSTATE51", "FSMSTATE51", "FSMSTATE51",
	"FSMSTATE52", "FSMSTATE58", "FSMSTATE58", "FSMSTATE58", "FSMSTATE58", "FSMSTATE58", "FSMSTATE58", "FSMSTATE58",
	"FSMSTATE60", "FSMSTATE60", "FSMSTATE62", "FSMSTATE62", "FSMSTATE65", "FSMSTATE65", "FSMSTATE65",
};
// GLOBAL: ISLAND2 0x0097a36c
struct sUnk0097a36c g_unk0x0097a36c[7];
// GLOBAL: ISLAND2 0x0097a3c0
struct sUnk00401b8e* g_unk0x0097a3c0;
// GLOBAL: ISLAND2 0x0097a3c4
int g_unk0x0097a3c4;
// GLOBAL: ISLAND2 0x0097a3c8
char g_unk0x0097a3c8[SAVE_SIZE];
// GLOBAL: ISLAND2 0x009cc054
char* g_unk0x009cc054;
// GLOBAL: ISLAND2 0x009cc058
char g_unk0x009cc058[256];
// GLOBAL: ISLAND2 0x009cc158
short g_unk0x009cc158;
// GLOBAL: ISLAND2 0x009cc15c
int g_unk0x009cc15c;
// GLOBAL: ISLAND2 0x009cc160
unsigned char g_unk0x009cc160;
// GLOBAL: ISLAND2 0x009cc161
unsigned char g_unk0x009cc161;
// GLOBAL: ISLAND2 0x009cc162
unsigned char g_unk0x009cc162;

// FUNCTION: ISLAND2 0x00412d60
char* FUN_00412d60(int a)
{
	if (a == -2) {
		sprintf(g_unk0x009cc058, "_data//SaveDef.lgo");
		return g_unk0x009cc058;
	}
	sprintf(g_unk0x009cc058, "_data//Save%02d.lgo", a);
	return g_unk0x009cc058;
}

// The checksum of the first a bytes of the save.
// FUNCTION: ISLAND2 0x00412d9f
int FUN_00412d9f(int a)
{
	int i;
	int value;
	int sum = 0;

	for (i = 8; i < a - 4; i += 4) {
		value = *(int*) &g_unk0x0097a3c8[i];
		sum ^= value;
	}
	return sum;
}

// FUNCTION: ISLAND2 0x00412de7
int FUN_00412de7(int a)
{
	FILE* fp;
	char* pos;
	void* start;
	int chunk;
	int now; // 4 bytes in the file
	unsigned int i;
	int curAnim;
	struct sUnk0044406e* pInfo;
	int numBytes;
	int offset;
	int total;
	struct sUnk0041abfe* link;
	int mark;
	float animFrame;
	void* data;

	if (FUN_00441102())
		return 0;
	// Whoever starts the levels from the list has a story that does not fit together. -2 is no save of the player.
	if (PlatformShowsLevels() && a != -2)
		return 0;
	memset(g_unk0x0097a3c8, 0, SAVE_SIZE);
	pos = &g_unk0x0097a3c8[4];
	offset = 4;

	mark = SAVE_VERSION;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);
	mark = FUN_00411495(89);
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);
	now = (int) time(0);
	numBytes = sizeof(now);
	memcpy(pos, &now, numBytes);
	ADVANCE(pos, offset);
	mark = FUN_00411495(88);
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);
	mark = MARK_HEAD;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);

	g_unk0x009cc162 = 0;
	numBytes = FUN_00411828(pos);
	ADVANCE(pos, offset);
	mark = MARK_VARIABLES;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);

	numBytes = FUN_00447a4b(pos);
	ADVANCE(pos, offset);
	mark = MARK_HUD;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);

	numBytes = sizeof(g_unk0x009ccb18);
	memcpy(pos, &g_unk0x009ccb18, numBytes);
	ADVANCE(pos, offset);
	numBytes = sizeof(g_unk0x009ccafc);
	memcpy(pos, &g_unk0x009ccafc, numBytes);
	ADVANCE(pos, offset);
	mark = MARK_CAMERA;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x08) {
			numBytes = sizeof(g_unk0x00975e44[i].unk0x00);
			memcpy(pos, g_unk0x00975e44[i].unk0x00, numBytes);
			ADVANCE(pos, offset);
			numBytes = sizeof(curAnim);
			curAnim = FUN_0042332b(g_unk0x00975e44[i].unk0x08);
			memcpy(pos, &curAnim, numBytes);
			ADVANCE(pos, offset);
			numBytes = sizeof(animFrame);
			animFrame = FUN_0042333f(g_unk0x00975e44[i].unk0x08);
			memcpy(pos, &animFrame, numBytes);
			ADVANCE(pos, offset);
			mark = MARK_ACTOR;
			numBytes = sizeof(mark);
			memcpy(pos, &mark, numBytes);
			ADVANCE(pos, offset);
		}
	}
	mark = MARK_ANIMATIONS;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);

	start = pos + sizeof(chunk);
	chunk = FUN_0041a8de(start);
	numBytes = sizeof(chunk);
	memcpy(pos, &chunk, numBytes);
	ADVANCE(pos, offset);
	numBytes = chunk;
	ADVANCE(pos, offset);
	mark = MARK_TEXTURES;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		pInfo = g_unk0x00975e44[i].unk0x5c;
		if (!pInfo)
			continue;
		g_unk0x0097a3c0 = &g_unk0x00975e44[i];
		link = pInfo->unk0x00;
		if (link) {
			numBytes = sizeof(g_unk0x00975e44[i].unk0x00);
			memcpy(pos, g_unk0x00975e44[i].unk0x00, numBytes);
			ADVANCE(pos, offset);
			numBytes = sizeof(struct Vector3);
			memcpy(pos, &g_unk0x00975e44[i].unk0x0c.x, numBytes);
			ADVANCE(pos, offset);
			numBytes = sizeof(struct Vector3);
			memcpy(pos, &g_unk0x00975e44[i].unk0x4c, numBytes);
			ADVANCE(pos, offset);
			numBytes = sizeof(g_unk0x00975e44[i].unk0x60);
			memcpy(pos, &g_unk0x00975e44[i].unk0x60, numBytes);
			ADVANCE(pos, offset);
			while (link) {
				numBytes = sizeof(link->unk0x08);
				memcpy(pos, &link->unk0x08, numBytes);
				ADVANCE(pos, offset);
				if (link->unk0x04->unk0x14) {
					data = 0;
					chunk = link->unk0x04->unk0x14(link, &data);
					if (chunk == -1) {
						start = pos + sizeof(chunk);
						chunk = link->unk0x04->unk0x14(link, &start);
						numBytes = sizeof(chunk);
						memcpy(pos, &chunk, numBytes);
						ADVANCE(pos, offset);
						numBytes = chunk;
						ADVANCE(pos, offset);
					} else {
						numBytes = sizeof(chunk);
						memcpy(pos, &chunk, numBytes);
						ADVANCE(pos, offset);
						numBytes = chunk;
						memcpy(pos, data, numBytes);
						ADVANCE(pos, offset);
					}
					mark = MARK_BEHAVIOUR;
					numBytes = sizeof(mark);
					memcpy(pos, &mark, numBytes);
					ADVANCE(pos, offset);
				}
				link = link->unk0x10;
			}
			mark = MARK_ACTOR;
			numBytes = sizeof(mark);
			memcpy(pos, &mark, numBytes);
			ADVANCE(pos, offset);
		}
	}
	mark = MARK_ACTORS;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);

	start = pos + sizeof(chunk);
	chunk = FUN_0042c970(start);
	numBytes = sizeof(chunk);
	memcpy(pos, &chunk, numBytes);
	ADVANCE(pos, offset);
	numBytes = chunk;
	ADVANCE(pos, offset);
	mark = MARK_ACTORS;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);

	mark = MARK_END;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);
	numBytes = sizeof(total);
	total = FUN_00412d9f(offset);
	memcpy(pos, &total, numBytes);
	ADVANCE(pos, offset);
	mark = MARK_END;
	numBytes = sizeof(mark);
	memcpy(pos, &mark, numBytes);
	ADVANCE(pos, offset);

	memcpy(g_unk0x0097a3c8, &offset, sizeof(offset));
	fp = PlatformOpen(FUN_00412d60(a), "wb");
	if (!fp)
		return 0;
	fwrite(g_unk0x0097a3c8, SAVE_SIZE, 1, fp);
	fclose(fp);
	FUN_00414ba5();
	return 1;
}

// Finds an actor by the four letters of its name.
// FUNCTION: ISLAND2 0x00413999
struct sUnk00401b8e* FUN_00413999(char* name)
{
	unsigned int i;
	int j;
	int match;

	if (!*name)
		return 0;
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		match = 1;
		for (j = 0; j < 4; j++) {
			if (name[j] != g_unk0x00975e44[i].unk0x00[j]) {
				match = 0;
				break;
			}
		}
		if (match)
			return &g_unk0x00975e44[i];
	}
	return 0;
}

// Skips an actor that the zone does not have. Returns 1 if it reaches the end.
// FUNCTION: ISLAND2 0x00413a37
int FUN_00413a37(char* a, int* b, int c)
{
	int cursor = *b;
	int amount;
	int mark;

	do {
		amount = sizeof(mark);
		memcpy(&mark, a, amount);
		a += amount;
		cursor += amount;
		if (cursor > SAVE_SIZE)
			return 1;
		if (mark == MARK_END || mark == MARK_ACTOR || mark == MARK_ANIMATIONS)
			return 1;
	} while (cursor <= c);
	*b = cursor;
	return 0;
}

// FUNCTION: ISLAND2 0x00413aba
int FUN_00413aba(int a)
{
	if (a == -1)
		return g_unk0x008993a8;
	g_unk0x008993a8 = a;
	return a;
}

// Loads the save a. Returns 1 if that is done, 2 if its zone has to be loaded first.
// FUNCTION: ISLAND2 0x00413ad9
int FUN_00413ad9(int a)
{
	int zone;
	int stamp;
	int state;

	if (FUN_00413aba(a) == -1)
		return 0;
	if (!FUN_00413b65(g_unk0x008993a8, &zone, &stamp, &state))
		return 0;
	if (state == FUN_00411495(88) && zone == FUN_00411495(89)) {
		FUN_00413da2();
		return 1;
	}
	g_unk0x009cc158 = state;
	g_unk0x009cc160 = zone;
	g_unk0x009cc161 = 1;
	return 2;
}

// Reads a save and its first values.
// FUNCTION: ISLAND2 0x00413b65
int FUN_00413b65(int a, int* b, int* c, int* d)
{
	FILE* fp;
	char tag[4];
	int numBytes;
	int mark;
	int* p = (int*) tag;

	if (FUN_00441102())
		return 0;
	g_unk0x009cc054 = g_unk0x0097a3c8;
	fp = PlatformOpen(FUN_00412d60(a), "rb");
	if (!fp)
		return 0;
	fread(g_unk0x0097a3c8, SAVE_SIZE, 1, fp);
	fclose(fp);
	memcpy(&g_unk0x009cc15c, g_unk0x0097a3c8, sizeof(g_unk0x009cc15c));
	g_unk0x009cc054 = &g_unk0x0097a3c8[4];
	g_unk0x0097a3c4 = 0;

	numBytes = sizeof(mark);
	memcpy(&mark, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	if (mark != SAVE_VERSION)
		return 0;
	numBytes = sizeof(*b);
	memcpy(b, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	numBytes = sizeof(*c);
	memcpy(c, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	numBytes = sizeof(*d);
	memcpy(d, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	numBytes = sizeof(mark);
	memcpy(&mark, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	if (mark != MARK_HEAD)
		return 0;
	return 1;
}

// Applies the save that FUN_00413b65 read.
// FUNCTION: ISLAND2 0x00413da2
int FUN_00413da2()
{
	int chunk;
	char tag[4];
	int curAnim;
	struct sUnk0044406e* pInfo;
	int numBytes;
	struct sUnk00401b8e* figure;
	struct sUnk0041abfe* link;
	int mark;
	float animFrame;
	int* p = (int*) tag;

	numBytes = FUN_0041184f(g_unk0x009cc054);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	numBytes = sizeof(mark);
	memcpy(&mark, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	if (mark != MARK_VARIABLES)
		return 0;

	numBytes = FUN_00447b35(g_unk0x009cc054);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	numBytes = sizeof(mark);
	memcpy(&mark, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	if (mark != MARK_HUD)
		return 0;

	numBytes = sizeof(g_unk0x009ccb18);
	memcpy(&g_unk0x009ccb18, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	numBytes = sizeof(g_unk0x009ccafc);
	memcpy(&g_unk0x009ccafc, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	numBytes = sizeof(mark);
	memcpy(&mark, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	if (mark != MARK_CAMERA)
		return 0;

	while (g_unk0x0097a3c4 <= g_unk0x009cc15c) {
		numBytes = sizeof(tag);
		memcpy(tag, g_unk0x009cc054, numBytes);
		ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
		if (*p == MARK_ANIMATIONS)
			break;
		figure = FUN_00413999(tag);
		g_unk0x0097a3c0 = figure;
		if (!figure) {
			figure = FUN_00413999(tag);
			if (FUN_00413a37(g_unk0x009cc054, &g_unk0x0097a3c4, g_unk0x009cc15c))
				return 0;
		} else if (!figure->unk0x08) {
			if (FUN_00413a37(g_unk0x009cc054, &g_unk0x0097a3c4, g_unk0x009cc15c))
				return 0;
		} else {
			numBytes = sizeof(curAnim);
			memcpy(&curAnim, g_unk0x009cc054, numBytes);
			ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
			numBytes = sizeof(animFrame);
			memcpy(&animFrame, g_unk0x009cc054, numBytes);
			ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
			FUN_004232a3(figure->unk0x08, curAnim, animFrame);
			numBytes = sizeof(mark);
			memcpy(&mark, g_unk0x009cc054, numBytes);
			ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
			if (mark != MARK_ACTOR)
				return 0;
		}
	}

	numBytes = sizeof(chunk);
	memcpy(&chunk, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	FUN_0041a903(g_unk0x009cc054, chunk);
	numBytes = chunk;
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	numBytes = sizeof(mark);
	memcpy(&mark, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	if (mark != MARK_TEXTURES)
		return 0;

	while (g_unk0x0097a3c4 <= g_unk0x009cc15c) {
		numBytes = sizeof(tag);
		memcpy(tag, g_unk0x009cc054, numBytes);
		ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
		if (*p == MARK_ACTORS)
			break;
		figure = FUN_00413999(tag);
		if (!figure) {
			if (FUN_00413a37(g_unk0x009cc054, &g_unk0x0097a3c4, g_unk0x009cc15c))
				return 0;
		} else {
			numBytes = sizeof(struct Vector3);
			memcpy(&figure->unk0x0c.x, g_unk0x009cc054, numBytes);
			ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
			numBytes = sizeof(struct Vector3);
			memcpy(&figure->unk0x4c, g_unk0x009cc054, numBytes);
			ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
			FUN_004220a1(&figure->unk0x0c, figure->unk0x4c, figure->unk0x50, figure->unk0x54);
			numBytes = sizeof(figure->unk0x60);
			memcpy(&figure->unk0x60, g_unk0x009cc054, numBytes);
			ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
			pInfo = figure->unk0x5c;
			if (!pInfo) {
				if (FUN_00413a37(g_unk0x009cc054, &g_unk0x0097a3c4, g_unk0x009cc15c))
					return 0;
			} else {
				link = pInfo->unk0x00;
				while (link) {
					numBytes = sizeof(link->unk0x08);
					memcpy(&link->unk0x08, g_unk0x009cc054, numBytes);
					ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
					if (link->unk0x04->unk0x10) {
						numBytes = sizeof(chunk);
						memcpy(&chunk, g_unk0x009cc054, numBytes);
						ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
						link->unk0x04->unk0x10(link, g_unk0x009cc054);
						numBytes = chunk;
						ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
						numBytes = sizeof(mark);
						memcpy(&mark, g_unk0x009cc054, numBytes);
						ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
						if (mark != MARK_BEHAVIOUR)
							return 0;
					}
					link = link->unk0x10;
				}
				numBytes = sizeof(mark);
				memcpy(&mark, g_unk0x009cc054, numBytes);
				ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
				if (mark != MARK_ACTOR)
					return 0;
			}
		}
		if (*p == MARK_ACTORS)
			break;
	}

	numBytes = sizeof(chunk);
	memcpy(&chunk, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	FUN_0042c980(g_unk0x009cc054, chunk);
	numBytes = chunk;
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	numBytes = sizeof(mark);
	memcpy(&mark, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	if (mark != MARK_ACTORS)
		return 0;
	numBytes = sizeof(mark);
	memcpy(&mark, g_unk0x009cc054, numBytes);
	ADVANCE(g_unk0x009cc054, g_unk0x0097a3c4);
	if (mark != MARK_END)
		return 0;
	return 1;
}

// FUNCTION: ISLAND2 0x00414819
int FUN_00414819(int a)
{
	if (FUN_00413aba(a) == -1)
		return 0;
	// Only the German program forgets here what the objects of the game before looked like.
	if (!IsEnglishEdition())
		FUN_0041a928(1);
	g_unk0x009cc158 = 2;
	g_unk0x009cc160 = 2;
	g_unk0x009cc161 = 2;
	return 1;
}

// FUNCTION: ISLAND2 0x0041484f
int FUN_0041484f(int a)
{
	if (FUN_00413aba(a) == -1)
		return 0;
	FUN_00412de7(g_unk0x008993a8);
	return 1;
}

// Deletes the save a. It calls _rmdir on a file, so nothing happens.
// FUNCTION: ISLAND2 0x0041487e
int FUN_0041487e(int a)
{
	if (a == -1)
		return 0;
	_rmdir(FUN_00412d60(a));
	g_unk0x009cc162 = 0;
	return 0;
}

// FUNCTION: ISLAND2 0x004148ab
int FUN_004148ab()
{
	if (g_unk0x008993a8 == -1)
		return 0;
	FUN_00412de7(g_unk0x008993a8);
	return 1;
}

// FUNCTION: ISLAND2 0x004148d5
void FUN_004148d5()
{
	int i;

	for (i = 0; i < 7; i++) {
		if (!FUN_00414944(i, &g_unk0x0097a36c[i].unk0x00, &g_unk0x0097a36c[i].unk0x04, &g_unk0x0097a36c[i].unk0x08))
			g_unk0x0097a36c[i].unk0x00 = -1;
	}
	g_unk0x009cc162 = 1;
}

// Like FUN_00413b65, but does not keep the place.
// FUNCTION: ISLAND2 0x00414944
int FUN_00414944(int a, int* b, int* c, int* d)
{
	FILE* fp;
	char* pos;
	int len;
	char tag[4];
	int numBytes;
	int offset;
	int mark;
	int* p = (int*) tag;

	if (FUN_00441102())
		return 0;
	pos = g_unk0x0097a3c8;
	fp = PlatformOpen(FUN_00412d60(a), "rb");
	if (!fp)
		return 0;
	fread(g_unk0x0097a3c8, SAVE_SIZE, 1, fp);
	fclose(fp);
	memcpy(&len, g_unk0x0097a3c8, sizeof(len));
	pos = &g_unk0x0097a3c8[4];
	offset = 0;

	numBytes = sizeof(mark);
	memcpy(&mark, pos, numBytes);
	ADVANCE(pos, offset);
	if (mark != SAVE_VERSION)
		return 0;
	numBytes = sizeof(*b);
	memcpy(b, pos, numBytes);
	ADVANCE(pos, offset);
	numBytes = sizeof(*c);
	memcpy(c, pos, numBytes);
	ADVANCE(pos, offset);
	numBytes = sizeof(*d);
	memcpy(d, pos, numBytes);
	ADVANCE(pos, offset);
	numBytes = sizeof(mark);
	memcpy(&mark, pos, numBytes);
	ADVANCE(pos, offset);
	if (mark != MARK_HEAD)
		return 0;
	return 1;
}

// The text for the save a in the menu.
// Unused space: 12 bytes, here n, i and idx.
// FUNCTION: ISLAND2 0x00414b24
const char* FUN_00414b24(int a, struct sUnk00421226* b)
{
	// Three locals are unused: the frame has room for four.
	int n;
	int i;
	char* str;
	int idx;

	if (!g_unk0x009cc162)
		FUN_004148d5();
	if (g_unk0x0097a36c[a].unk0x00 == -1)
		return IsEnglishEdition() ? "<unused>" : "<-------->";
	sprintf(g_unk0x009cc058, "%s", g_unk0x008993ac[g_unk0x0097a36c[a].unk0x08]);
	str = FUN_00421888(b, g_unk0x009cc058);
	sprintf(g_unk0x009cc058, "%s", str);
	return g_unk0x009cc058;
}

// Checks the save in memory. FUN_00412de7 ignores the result.
// FUNCTION: ISLAND2 0x00414ba5
int FUN_00414ba5()
{
	int end;
	int used;
	int sum;
	int value;
	char* p;

	p = g_unk0x0097a3c8;
	memcpy(&used, p, sizeof(used));
	p += 4;
	memcpy(&value, p, sizeof(value));
	p = &g_unk0x0097a3c8[used - 4];
	memcpy(&end, p, sizeof(end));
	if (value != SAVE_VERSION)
		return 0;
	if (end != MARK_END)
		return 0;
	sum = FUN_00412d9f(used - 8);
	p = &g_unk0x0097a3c8[used - 8];
	memcpy(&value, p, sizeof(value));
	if (value != sum)
		return 0;
	return 1;
}

// The zone that a load waits for, or -1.
// FUNCTION: ISLAND2 0x00414c59
int FUN_00414c59()
{
	if (!g_unk0x009cc161)
		return -1;
	FUN_004114b7(88, g_unk0x009cc158);
	return g_unk0x009cc160;
}

// FUNCTION: ISLAND2 0x00414c87
void FUN_00414c87()
{
	FUN_00412de7(-2);
}

// The value of a variable, from the save if a load waits.
// FUNCTION: ISLAND2 0x00414c96
int FUN_00414c96(int a)
{
	int* values;

	if (g_unk0x009cc161 != 1)
		return FUN_00411495(a);
	values = (int*) g_unk0x009cc054;
	return values[a - 15];
}

// FUNCTION: ISLAND2 0x00414ccb
void FUN_00414ccb()
{
	if (g_unk0x009cc161 == 1)
		FUN_00413da2();
	g_unk0x009cc161 = 0;
	FUN_0041c1ee(3);
}
