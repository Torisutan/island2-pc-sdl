#include <stdio.h>
#include <string.h>

#include "BrickFX_Manager.h"
#include "Common/CSM/c_hdrs/Loader.h"
#include "Common/CSM/c_hdrs/TDict.h"
#include "notset.h"
#include "PCDBG_File.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "TBrickModel.h"
#include "unattributed/opt/c_hdrs/unk0042ec20.h"
#include "unattributed/opt/c_hdrs/unk0042f8c0.h"
#include "unattributed/opt/c_hdrs/unk00431ea0.h"
#include "unk00401a20.h"
#include "unk00404210.h"
#include "unk00411490.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\FX_Bricks\\c_src\\BrickFX_Manager.c"

// Copies between a morph and the place in a buffer, and moves on to the next place.
#define WRITE(to, from, size) \
	written += size; \
	memcpy(to, from, size); \
	to += size
#define READ(to, from, size) \
	memcpy(to, from, size); \
	from += size

float g_unk0x008a4b48 = 10.0f;
struct sUnk0042e600 g_unk0x05ca7988;
struct Vector3* g_unk0x05d04598;
struct Vector3* g_unk0x05d0459c;

// FUNCTION: ISLAND2 0x0042e600
void FUN_0042e600(int a)
{
	int i;

	for (i = 0; i < NUM_MORPHS; i++) {
		g_unk0x05ca7988.unk0x04[i].unk0x1710 = 0;
		g_unk0x05ca7988.unk0x04[i].unk0x1723 = 0;
		g_unk0x05ca7988.unk0x04[i].unk0x1727 = 0;
		g_unk0x05ca7988.unk0x04[i].unk0x1726 = 0;
	}
	g_unk0x05ca7988.unk0x00 = 0;
	FUN_0042f940();
	g_unk0x05d04598 = (struct Vector3*) FUN_0041c028(a * sizeof(struct Vector3), 1, FILE_NAME, 423);
	g_unk0x05d0459c = (struct Vector3*) FUN_0041c028(a * sizeof(struct Vector3), 1, FILE_NAME, 424);
}

// FUNCTION: ISLAND2 0x0042e670
void FUN_0042e670()
{
	int i;

	FUN_0041c050(g_unk0x05d04598);
	FUN_0041c050(g_unk0x05d0459c);
	FUN_00440c95(g_unk0x05d04590);
	FUN_00440c95(g_unk0x05ca7984);
	FUN_00440c95(g_unk0x05d0458c);
	FUN_00440c95(g_unk0x05d04594);
	for (i = 0; i < NUM_MORPHS; i++) {
		if (g_unk0x05ca7988.unk0x04[i].unk0x1710) {
			FUN_00430f50(&g_unk0x05ca7988.unk0x04[i]);
			g_unk0x05ca7988.unk0x04[i].unk0x1710 = 0;
		}
	}
}

// Writes the morphs into a buffer and returns the size.
// FUNCTION: ISLAND2 0x0042e6f0
int FUN_0042e6f0(void* a)
{
	char* p = (char*) a;
	int written = 0;
	int i;

	for (i = 0; i < NUM_MORPHS; i++) {
		struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[i];

		WRITE(p, &morph->unk0x1710, 1);
		if (morph->unk0x1710) {
			WRITE(p, morph->unk0x1704, 4);
			WRITE(p, morph->unk0x1712, 16);
			WRITE(p, &morph->unk0x1708, 4);
			WRITE(p, &morph->unk0x1722, 1);
			WRITE(p, &morph->unk0x170c, 4);
			WRITE(p, &morph->unk0x1724, 1);
			WRITE(p, &morph->unk0x1728, 4);
			WRITE(p, morph->unk0x00, sizeof(morph->unk0x00));
			WRITE(p, &morph->unk0x1726, 1);
			WRITE(p, morph->unk0x80, sizeof(morph->unk0x80));
			WRITE(p, &morph->unk0x1727, 1);
			WRITE(p, &morph->unk0x172c, 4);
			WRITE(p, &morph->unk0x1723, 1);
			WRITE(p, morph->unk0x680, sizeof(morph->unk0x680));
		}
	}
	return written;
}

// FUNCTION: ISLAND2 0x0042e7e0
void FUN_0042e7e0(int a)
{
	struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[a];
	float speed = g_unk0x008a0850;
	int busy;
	int i;

	g_unk0x008a0850 = 1.0f;
	for (;;) {
		if (morph->unk0x1708 == 2)
			break;
		FUN_00430fd0(morph);
		busy = 0;
		for (i = 0; i < morph->unk0x1723; i++) {
			struct sUnk00431e40* brick = morph->unk0x16c0[i]->unk0x00;

			while (brick) {
				if (morph->unk0x16c0[i]->unk0x00->unk0x54)
					busy = 1;
				FUN_00432000(brick);
				brick = brick->unk0x48;
			}
		}
		if (!busy)
			break;
	}
	g_unk0x008a0850 = speed;
}

// A save holds the whole names of the files, with the folder of the game that wrote it. The original finds no bricks if that is another one.
static void UseOwnFolder(char (&path)[260])
{
	char file[sizeof(path)];
	const char* name;

	path[sizeof(path) - 1] = 0;
	name = strrchr(path, '\\');
	if (!name)
		return;
	strcpy(file, name + 1);
	snprintf(path, sizeof(path), "%s\\brickmorph\\%s", g_unk0x00975d38, file);
}

// Reads the morphs that FUN_0042e6f0 wrote.
// FUNCTION: ISLAND2 0x0042e8c0
void FUN_0042e8c0(void* a, int b)
{
	char* p = (char*) a;
	int i;

	for (i = 0; i < NUM_MORPHS; i++) {
		struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[i];

		morph->unk0x1710 = *p++;
		if (morph->unk0x1710) {
			char name[4];
			int step;
			int j;

			FUN_00430f50(morph);
			memset(morph, 0, sizeof(struct sUnk0042eb90));
			morph->unk0x1710 = 1;
			READ(name, p, 4);
			morph->unk0x1704 = FUN_00441140(name);
			READ(morph->unk0x1712, p, 16);
			for (j = 0; j < MORPH_STEPS; j++)
				morph->unk0x40[j] = FUN_0042ec20(morph->unk0x1712[j]);
			READ(&morph->unk0x1708, p, 4);
			READ(&morph->unk0x1722, p, 1);
			READ(&morph->unk0x170c, p, 4);
			READ(&morph->unk0x1724, p, 1);
			READ(&morph->unk0x1728, p, 4);
			READ(morph->unk0x00, p, sizeof(morph->unk0x00));
			READ(&morph->unk0x1726, p, 1);
			READ(morph->unk0x80, p, sizeof(morph->unk0x80));
			READ(&morph->unk0x1727, p, 1);
			READ(&morph->unk0x172c, p, 4);
			READ(&morph->unk0x1723, p, 1);
			READ(morph->unk0x680, p, sizeof(morph->unk0x680));
			for (j = 0; j < morph->unk0x1723; j++) {
				UseOwnFolder(morph->unk0x680[j]);
				morph->unk0x16c0[j] = FUN_00432240(morph->unk0x680[j]);
				morph->unk0x16c0[j]->unk0x08 = &morph->unk0x1704->unk0x0c;
			}
			step = FUN_00411495(morph->unk0x170c);
			step %= morph->unk0x1723;
			// The German program also does this if unk0x1724 is set.
			if (step != morph->unk0x1727 || (!IsEnglishEdition() && morph->unk0x1724)) {
				int frames;

				g_unk0x008a0850 = 1.0f / g_unk0x008a4b48;
				frames = (int) (morph->unk0x1728 * g_unk0x008a4b48);
				morph->unk0x40[step](morph, &morph->unk0x80[step], step);
				morph->unk0x1728 = 0.0f;
				morph->unk0x1726 = 1;
				morph->unk0x1722 = 1;
				for (j = 0; j < frames; j++) {
					int k;

					FUN_00430fd0(morph);
					for (k = 0; k < morph->unk0x1723; k++) {
						struct sUnk00431e40* brick = morph->unk0x16c0[k]->unk0x00;

						while (brick) {
							FUN_00432000(brick);
							brick = brick->unk0x48;
						}
					}
					morph->unk0x1728 += 1.0f / g_unk0x008a4b48 * g_unk0x008a0850;
				}
			}
			else if (morph->unk0x00[morph->unk0x1727] == 2) {
				struct sUnk00431e40* brick = morph->unk0x16c0[morph->unk0x1727]->unk0x00;

				while (brick) {
					brick->unk0xde = 1;
					brick = brick->unk0x48;
				}
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0042eb90
int FUN_0042eb90(struct sUnk00401b8e* a, int b, char c)
{
	int i;

	if (g_unk0x05ca7988.unk0x00 < NUM_MORPHS) {
		for (i = 0; i < NUM_MORPHS; i++) {
			if (!g_unk0x05ca7988.unk0x04[i].unk0x1710) {
				memset(&g_unk0x05ca7988.unk0x04[i], 0, sizeof(struct sUnk0042eb90));
				g_unk0x05ca7988.unk0x04[i].unk0x1710 = 1;
				g_unk0x05ca7988.unk0x04[i].unk0x170c = b;
				g_unk0x05ca7988.unk0x04[i].unk0x1704 = a;
				g_unk0x05ca7988.unk0x04[i].unk0x1711 = c;
				g_unk0x05ca7988.unk0x04[i].unk0x1700 = NOT_SET;
				g_unk0x05ca7988.unk0x00++;
				return i;
			}
		}
	}
	return NOT_SET;
}
