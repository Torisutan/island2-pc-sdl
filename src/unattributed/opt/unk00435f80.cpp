// Lies next to ms\FX_Particles\c_src\ParticleEngine_File.cpp or ms\FX_Particles\c_src\CParticleSwirl.cpp. Can hold parts of that, or files without a name.
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "Platform.h"
#include "AIT2BFile.h"
#include "CParticleSwirl.h"
#include "PCDBG_File.h"
#include "ParticleEngine_File.h"
#include "unk0042a870.h"
#include "unk00435f80.h"

#define NUM_RINGS 8

// FUNCTION: ISLAND2 0x00435f80
void FUN_00435f80(char* path, const char* name, int c)
{
	char file[260];
	struct sUnk008613f8* lines;

	sprintf(file, "%s%s", path, name);
	lines = FUN_008613f8(file, 1);
	FUN_00435ff0(lines, &g_unk0x05d2d168.unk0x24[c]);
	FUN_0086184b(lines);
	FUN_0042a870(5);
}

// FUNCTION: ISLAND2 0x00435ff0
void FUN_00435ff0(struct sUnk008613f8* a, class cUnk436260* b)
{
	int i;
	struct sUnk004362d0* ring;
	int line = 0;

	memset((void*) b, 0, sizeof(*b));
	strcpy(b->unk0x0c, a->unk0x110[line++]);
	sscanf(a->unk0x110[line++], "%i", &b->unk0x5c);
	b->unk0x5c = b->unk0x5c > NUM_RINGS ? NUM_RINGS : b->unk0x5c;
	for (i = 0; i < b->unk0x5c; i++) {
		ring = &b->unk0x60[i];
		ring->unk0x00 = FUN_004347d0(a->unk0x110[line]);
		line++;
		sscanf(a->unk0x110[line++], "%i", &ring->unk0x04);
		sscanf(a->unk0x110[line++], "%i", &ring->unk0x08);
		sscanf(a->unk0x110[line++], "%f", &ring->unk0x0c);
		sscanf(a->unk0x110[line++], "%f", &ring->unk0x10);
		sscanf(a->unk0x110[line++], "%f", &ring->unk0x14);
		sscanf(a->unk0x110[line++], "%f %f", &ring->unk0x18, &ring->unk0x1c);
	}
}

// How many files with an extension a folder has.
// FUNCTION: ISLAND2 0x00436150
int FUN_00436150(const char* extension, char* path)
{
	struct PlatformSearch* search;
	const char* found;
	char file[260];
	char name[32];
	struct sUnk008613f8* lines;
	intptr_t next;
	int count = 0;

	search = PlatformStartSearch(path, extension);
	while ((found = PlatformNextFile(search))) {
		sprintf(file, "%s%s", path, found);
		lines = FUN_008613f8(file, 1);
		if (lines) {
			FUN_0086184b(lines);
			count++;
		}
	}
	PlatformEndSearch(search);
	if (!count) {
		next = FUN_0041d281(path, extension, name);
		while (next) {
			sprintf(file, "%s%s", path, name);
			next = FUN_0041d19a(next, name);
			lines = FUN_008613f8(file, 1);
			if (lines) {
				FUN_0086184b(lines);
				count++;
			}
		}
	}
	return count;
}
