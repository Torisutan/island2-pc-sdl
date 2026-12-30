#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "Platform.h"
#include "AIT2BFile.h"
#include "CParticleActionManager.h"
#include "CParticleSwirl.h"
#include "PCDBG_File.h"
#include "ParticleEngine_File.h"
#include "SDMem2.h"
#include "unk0042a870.h"
#include "unk00435f80.h"
#include "unk004391a0.h"
#include "unk0043b430.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\FX_Particles\\c_src\\ParticleEngine_File.cpp"

struct sUnk05d2d168 g_unk0x05d2d168;

// The .app file with a name.
// FUNCTION: ISLAND2 0x004347d0
class cUnk436970* FUN_004347d0(char* name)
{
	int i;

	for (i = 0; i < g_unk0x05d2d168.unk0x00; i++) {
		if (!strnicmp(name, g_unk0x05d2d168.unk0x14[i].unk0x00, strlen(g_unk0x05d2d168.unk0x14[i].unk0x00)) &&
			!strnicmp(name, g_unk0x05d2d168.unk0x14[i].unk0x00, strlen(name)))
			return &g_unk0x05d2d168.unk0x14[i];
	}
	return NULL;
}

// FUNCTION: ISLAND2 0x00434860
int FUN_00434860()
{
	return -1;
}

// The .par file with a name.
// FUNCTION: ISLAND2 0x00434870
class cUnk43b4e0* FUN_00434870(const char* name)
{
	int i;

	for (i = 0; i < g_unk0x05d2d168.unk0x0c; i++) {
		if (!strnicmp(name, g_unk0x05d2d168.unk0x20[i].unk0x00, strlen(g_unk0x05d2d168.unk0x20[i].unk0x00)) &&
			!strnicmp(name, g_unk0x05d2d168.unk0x20[i].unk0x00, strlen(name)))
			return &g_unk0x05d2d168.unk0x20[i];
	}
	return NULL;
}

// FUNCTION: ISLAND2 0x00434900
int FUN_00434900()
{
	return -1;
}

// The .emi file with a name.
// FUNCTION: ISLAND2 0x00434910
struct sUnk0043bab0* FUN_00434910(char* name)
{
	int i;

	for (i = 0; i < g_unk0x05d2d168.unk0x04; i++) {
		if (!strnicmp(name, g_unk0x05d2d168.unk0x18[i].unk0x00, strlen(g_unk0x05d2d168.unk0x18[i].unk0x00)) &&
			!strnicmp(name, g_unk0x05d2d168.unk0x18[i].unk0x00, strlen(name)))
			return &g_unk0x05d2d168.unk0x18[i];
	}
	return NULL;
}

// FUNCTION: ISLAND2 0x004349a0
int FUN_004349a0()
{
	return -1;
}

// The .mov file with a name.
// FUNCTION: ISLAND2 0x004349b0
class cUnk43b800* FUN_004349b0(char* name)
{
	int i;

	for (i = 0; i < g_unk0x05d2d168.unk0x08; i++) {
		if (!strnicmp(name, g_unk0x05d2d168.unk0x1c[i].unk0x00, strlen(g_unk0x05d2d168.unk0x1c[i].unk0x00)) &&
			!strnicmp(name, g_unk0x05d2d168.unk0x1c[i].unk0x00, strlen(name)))
			return &g_unk0x05d2d168.unk0x1c[i];
	}
	return NULL;
}

// FUNCTION: ISLAND2 0x00434a40
int FUN_00434a40()
{
	return -1;
}

// The .swl file with a name.
// FUNCTION: ISLAND2 0x00434a50
class cUnk436260* FUN_00434a50(const char* name)
{
	int i;

	for (i = 0; i < g_unk0x05d2d168.unk0x10; i++) {
		if (!strnicmp(name, g_unk0x05d2d168.unk0x24[i].unk0x0c, strlen(g_unk0x05d2d168.unk0x24[i].unk0x0c)) &&
			!strnicmp(name, g_unk0x05d2d168.unk0x24[i].unk0x0c, strlen(name)))
			return &g_unk0x05d2d168.unk0x24[i];
	}
	return NULL;
}

// FUNCTION: ISLAND2 0x00434ae0
int FUN_00434ae0()
{
	return -1;
}

// FUNCTION: ISLAND2 0x00434af0
void FUN_00434af0(char* path)
{
	FUN_00434b00(path);
}

// Reads all files of a folder.
// FUNCTION: ISLAND2 0x00434b00
void FUN_00434b00(char* path)
{
	memset(&g_unk0x05d2d168, 0, sizeof(g_unk0x05d2d168));
	g_unk0x05d2d168.unk0x00 = FUN_00436150("app", path);
	g_unk0x05d2d168.unk0x08 = FUN_00436150("mov", path);
	g_unk0x05d2d168.unk0x04 = FUN_00436150("emi", path);
	g_unk0x05d2d168.unk0x0c = FUN_00436150("par", path);
	g_unk0x05d2d168.unk0x10 = FUN_00436150("swl", path);
	g_unk0x05d2d168.unk0x14 = (class cUnk436970*) FUN_0041c028(g_unk0x05d2d168.unk0x00 * sizeof(class cUnk436970), 1, FILE_NAME, 80);
	g_unk0x05d2d168.unk0x1c = (class cUnk43b800*) FUN_0041c028(g_unk0x05d2d168.unk0x08 * sizeof(class cUnk43b800), 1, FILE_NAME, 81);
	g_unk0x05d2d168.unk0x18 = (struct sUnk0043bab0*) FUN_0041c028(g_unk0x05d2d168.unk0x04 * sizeof(struct sUnk0043bab0), 1, FILE_NAME, 82);
	g_unk0x05d2d168.unk0x20 = (class cUnk43b4e0*) FUN_0041c028(g_unk0x05d2d168.unk0x0c * sizeof(class cUnk43b4e0), 1, FILE_NAME, 83);
	g_unk0x05d2d168.unk0x24 = (class cUnk436260*) FUN_0041c028(g_unk0x05d2d168.unk0x10 * sizeof(class cUnk436260), 1, FILE_NAME, 84);
	FUN_00434df0(path);
	FUN_004351e0(path);
	FUN_00435550(path);
	FUN_004357f0(path);
	FUN_00435ec0(path);
}

// FUNCTION: ISLAND2 0x00434c40
void FUN_00434c40()
{
	int i;

	FUN_0041c050(g_unk0x05d2d168.unk0x14);
	FUN_0041c050(g_unk0x05d2d168.unk0x1c);
	FUN_0041c050(g_unk0x05d2d168.unk0x18);
	for (i = 0; i < g_unk0x05d2d168.unk0x0c; i++) {
		if (g_unk0x05d2d168.unk0x20[i].unk0x60)
			delete[] g_unk0x05d2d168.unk0x20[i].unk0x60;
		if (g_unk0x05d2d168.unk0x20[i].unk0x50) {
			FUN_0086184b(g_unk0x05d2d168.unk0x20[i].unk0x50);
			g_unk0x05d2d168.unk0x20[i].unk0x50 = NULL;
		}
		if (g_unk0x05d2d168.unk0x20[i].unk0x64)
			delete[] g_unk0x05d2d168.unk0x20[i].unk0x64;
	}
	FUN_0041c050(g_unk0x05d2d168.unk0x20);
	FUN_0041c050(g_unk0x05d2d168.unk0x24);
}

// SYNTHETIC: ISLAND2 0x00434d30
// cUnk43b540::`vector deleting destructor'

// SYNTHETIC: ISLAND2 0x00434d90
// cUnk43b4e0::`vector deleting destructor'

// Reads all .app files of a folder.
// FUNCTION: ISLAND2 0x00434df0
void FUN_00434df0(char* path)
{
	struct PlatformSearch* search;
	const char* found;
	char name[32];
	intptr_t file;
	int i = 0;

	search = PlatformStartSearch(path, "app");
	while ((found = PlatformNextFile(search))) {
		FUN_00434eb0(path, found, i);
		i++;
	}
	PlatformEndSearch(search);
	if (!i) {
		file = FUN_0041d281(path, "app", name);
		while (file) {
			FUN_00434eb0(path, name, i);
			i++;
			file = FUN_0041d19a(file, name);
		}
	}
}

// FUNCTION: ISLAND2 0x00434eb0
void FUN_00434eb0(char* path, const char* name, int c)
{
	char file[260];
	struct sUnk008613f8* lines;

	sprintf(file, "%s%s", path, name);
	lines = FUN_008613f8(file, 1);
	FUN_00434f20(lines, &g_unk0x05d2d168.unk0x14[c]);
	FUN_0086184b(lines);
	FUN_0042a870(5);
}

// FUNCTION: ISLAND2 0x00434f20
void FUN_00434f20(struct sUnk008613f8* a, class cUnk436970* b)
{
	char name[260];
	float values[4];
	int i;

	memset(b, 0, sizeof(*b));
	strcpy(b->unk0x00, a->unk0x110[0]);
	b->unk0x94 = b->unk0x98 = b->unk0xb0 = b->unk0xac = b->unk0x9c = b->unk0xa0 = -1.0f;
	for (i = 1; i < a->unk0x108; i++) {
		switch (sscanf(a->unk0x110[i], "%s = %f %f %f %f", name, &values[0], &values[1], &values[2], &values[3]) - 1) {
		case 0:
		case 1:
			switch (FUN_004392c0(g_unk0x008a5fc8, name)) {
			case 3:	// iSSprite
				b->unk0x54 = (int) values[0];
				break;
			case 4:	// iESprite
				b->unk0x58 = (int) values[0];
				break;
			case 5:	// fSSize
				b->unk0xa4 = values[0];
				break;
			case 14:	// fVESize
				b->unk0xb0 = values[0];
				break;
			case 13:	// fVSSize
				b->unk0xac = values[0];
				break;
			case 6:	// fESize
				b->unk0xa8 = values[0];
				break;
			case 15:	// iUseModel
				b->unk0x5c = (int) values[0];
				break;
			case 1:	// fSCTIndex
				b->unk0xbc = values[0];
				break;
			case 2:	// fSCTIndexInc
				b->unk0xc0 = values[0];
				break;
			case 16:	// iMaterial
				b->unk0x60 = (int) values[0];
				break;
			case 9:	// fVSColour
				b->unk0x94 = values[0];
				break;
			case 10:	// fVEColour
				b->unk0x98 = values[0];
				break;
			case 11:	// fVSAlpha
				b->unk0x9c = values[0];
				break;
			case 12:	// fVEAlpha
				b->unk0xa0 = values[0];
				break;
			}
			break;
		case 4:
			switch (FUN_004392c0(g_unk0x008a5fc8, name)) {
			case 7:	// rgbaSColour
				b->unk0x64[0] = (int) values[0];
				b->unk0x64[1] = (int) values[1];
				b->unk0x64[2] = (int) values[2];
				b->unk0x64[3] = (int) values[3];
				break;
			case 8:	// rgbaEColour
				b->unk0x74[0] = (int) values[0];
				b->unk0x74[1] = (int) values[1];
				b->unk0x74[2] = (int) values[2];
				b->unk0x74[3] = (int) values[3];
				break;
			}
			break;
		}
	}
	b->unk0xb8 = b->unk0xc0 != 0.0 ? 1 : 0;
}

// Reads all .mov files of a folder.
// FUNCTION: ISLAND2 0x004351e0
void FUN_004351e0(char* path)
{
	struct PlatformSearch* search;
	const char* found;
	char name[32];
	intptr_t file;
	int i = 0;

	search = PlatformStartSearch(path, "mov");
	while ((found = PlatformNextFile(search))) {
		FUN_004352a0(path, found, i);
		i++;
	}
	PlatformEndSearch(search);
	if (!i) {
		file = FUN_0041d281(path, "mov", name);
		while (file) {
			FUN_004352a0(path, name, i);
			i++;
			file = FUN_0041d19a(file, name);
		}
	}
}

// FUNCTION: ISLAND2 0x004352a0
void FUN_004352a0(char* path, const char* name, int c)
{
	char file[260];
	struct sUnk008613f8* lines;

	sprintf(file, "%s%s", path, name);
	lines = FUN_008613f8(file, 1);
	FUN_00435310(lines, &g_unk0x05d2d168.unk0x1c[c]);
	FUN_0086184b(lines);
	FUN_0042a870(5);
}

// FUNCTION: ISLAND2 0x00435310
void FUN_00435310(struct sUnk008613f8* a, class cUnk43b800* b)
{
	char name[260];
	float values[4];
	int i;

	memset(b, 0, sizeof(*b));
	strcpy(b->unk0x00, a->unk0x110[0]);
	for (i = 1; i < a->unk0x108; i++) {
		switch (sscanf(a->unk0x110[i], "%s = %f %f %f %f", name, &values[0], &values[1], &values[2], &values[3]) - 1) {
		case 1:
			switch (FUN_004392c0(g_unk0x008a5fc8, name)) {
			case 20:	// fBounce
				b->unk0x54 = values[0];
				break;
			case 21:	// fDBounce
				b->unk0x58 = values[0];
				break;
			case 18:	// fAir
				b->unk0x64 = values[0];
				break;
			case 19:	// fDAir
				b->unk0x68 = values[0];
				break;
			case 22:	// fGround
				b->unk0x5c = values[0];
				break;
			case 23:	// fDGround
				b->unk0x60 = values[0];
				break;
			case 27:	// bRandBounceRot
				b->unk0x136 = values[0] != 0.0f ? 1 : 0;
				break;
			case 26:	// bRandInitRot
				b->unk0x138 = values[0] != 0.0f ? 1 : 0;
				break;
			case 28:	// bRandBounceAngle
				b->unk0x139 = values[0] != 0.0f ? 1 : 0;
				break;
			}
			break;
		case 3:
			switch (FUN_004392c0(g_unk0x008a5fc8, name)) {
			case 24:	// vGravity
				b->unk0x11c = *(struct Vector3*) values;
				break;
			case 25:	// vDGravity
				b->unk0x128 = *(struct Vector3*) values;
				break;
			}
			break;
		}
	}
	b->unk0x134 = b->unk0x138;
}

// Reads all .emi files of a folder.
// FUNCTION: ISLAND2 0x00435550
void FUN_00435550(char* path)
{
	struct PlatformSearch* search;
	const char* found;
	char name[32];
	intptr_t file;
	int i = 0;

	search = PlatformStartSearch(path, "emi");
	while ((found = PlatformNextFile(search))) {
		FUN_00435610(path, found, i);
		i++;
	}
	PlatformEndSearch(search);
	if (!i) {
		file = FUN_0041d281(path, "emi", name);
		while (file) {
			FUN_00435610(path, name, i);
			i++;
			file = FUN_0041d19a(file, name);
		}
	}
}

// FUNCTION: ISLAND2 0x00435610
void FUN_00435610(char* path, const char* name, int c)
{
	char file[260];
	struct sUnk008613f8* lines;

	sprintf(file, "%s%s", path, name);
	lines = FUN_008613f8(file, 1);
	FUN_00435680(lines, &g_unk0x05d2d168.unk0x18[c]);
	FUN_0086184b(lines);
	FUN_0042a870(5);
}

// FUNCTION: ISLAND2 0x00435680
void FUN_00435680(struct sUnk008613f8* a, struct sUnk0043bab0* b)
{
	char name[260];
	float values[3];
	int i;

	memset(b, 0, sizeof(*b));
	strcpy(b->unk0x00, a->unk0x110[0]);
	for (i = 1; i < a->unk0x108; i++) {
		switch (sscanf(a->unk0x110[i], "%s = %f %f %f", name, &values[0], &values[1], &values[2]) - 1) {
		case 1:
			switch (FUN_004392c0(g_unk0x008a5fc8, name)) {
			case 39:	// iMaxParticles
				b->unk0x50 = (int) values[0];
				break;
			case 37:	// fLifespan
				b->unk0x58 = values[0];
				b->unk0x54 = values[0] < 0.0f ? 1 : 0;
				break;
			case 38:	// fDLifespan
				b->unk0x5c = values[0];
				break;
			case 30:	// fDensity
				b->unk0x60 = values[0];
				break;
			case 31:	// fDDensity
				b->unk0x64 = values[0];
				break;
			case 32:	// fForce
				b->unk0x68 = values[0];
				break;
			case 33:	// fDForce
				b->unk0x6c = values[0];
				break;
			case 34:	// fIncAngle
				b->unk0x70 = values[0];
				break;
			case 35:	// fExcAngle
				b->unk0x74 = values[0];
				break;
			}
			break;
		}
	}
}

// Reads all .par files of a folder.
// FUNCTION: ISLAND2 0x004357f0
void FUN_004357f0(char* path)
{
	struct PlatformSearch* search;
	const char* found;
	char name[32];
	intptr_t file;
	int i = 0;

	search = PlatformStartSearch(path, "par");
	while ((found = PlatformNextFile(search))) {
		FUN_004358b0(path, found, i);
		i++;
	}
	PlatformEndSearch(search);
	if (!i) {
		file = FUN_0041d281(path, "par", name);
		while (file) {
			FUN_004358b0(path, name, i);
			i++;
			file = FUN_0041d19a(file, name);
		}
	}
	FUN_00435920();
}

// FUNCTION: ISLAND2 0x004358b0
void FUN_004358b0(char* path, const char* name, int c)
{
	char file[260];

	sprintf(file, "%s%s", path, name);
	g_unk0x05d2d168.unk0x20[c].unk0x50 = FUN_008613f8(file, 1);
	FUN_00435950(&g_unk0x05d2d168.unk0x20[c]);
	FUN_0042a870(5);
}

// FUNCTION: ISLAND2 0x00435920
void FUN_00435920()
{
	int i;

	for (i = 0; i < g_unk0x05d2d168.unk0x0c; i++)
		FUN_00435af0(&g_unk0x05d2d168.unk0x20[i]);
}

// Finds the files that a .par file starts with.
// FUNCTION: ISLAND2 0x00435950
void FUN_00435950(class cUnk43b4e0* a)
{
	struct sUnk008613f8* lines = a->unk0x50;
	char file[80];
	char word[80];
	float time;
	int i;

	memset((void*) a, 0, sizeof(*a));
	strcpy(a->unk0x00, lines->unk0x110[0]);
	for (i = 1; i < lines->unk0x108; i++) {
		if (sscanf(lines->unk0x110[i], "%s %s %f %s", word, word, &time, file) == 4 && 0.0f == time) {
			a->unk0x54 = FUN_004347d0(file);
			if (a->unk0x54)
				break;
		}
	}
	for (i = 1; i < lines->unk0x108; i++) {
		if (sscanf(lines->unk0x110[i], "%s %s %f %s", word, word, &time, file) == 4 && 0.0f == time) {
			a->unk0x58 = FUN_00434910(file);
			if (a->unk0x58)
				break;
		}
	}
	for (i = 1; i < lines->unk0x108; i++) {
		if (sscanf(lines->unk0x110[i], "%s %s %f %s", word, word, &time, file) == 4 && 0.0f == time) {
			a->unk0x5c = FUN_004349b0(file);
			if (a->unk0x5c)
				break;
		}
	}
	a->unk0x50 = lines;
}

// Reads the lists of other .par files, and the script to see how many particles there can be.
// FUNCTION: ISLAND2 0x00435af0
void FUN_00435af0(class cUnk43b4e0* a)
{
	class cUnk4393b0 script(NULL);
	struct sUnk008613f8* lines;
	class cUnk43b4e0* file;
	class cUnk43b540* emission;
	class cUnk43b4e0* splash;
	int firstEmission = 0;
	int firstSplash = 0;
	int i = 0;

	lines = a->unk0x50;
	a->unk0x68 = 0;
	a->unk0x6c = 0;
	a->unk0x70 = 0;
	a->unk0x74 = 0;
	strcpy(a->unk0x00, lines->unk0x110[0]);
	do {
		i++;
		if (!strnicmp(lines->unk0x110[i], "[EMITS]", strlen("[EMITS]"))) {
			i++;
			firstEmission = i;
			do {
				a->unk0x6c++;
				i++;
			} while (strnicmp(lines->unk0x110[i], "[SCRIPT]", strlen("[SCRIPT]")) && strnicmp(lines->unk0x110[i], "[SPLASH]", strlen("[SPLASH]")));
		}
		if (!strnicmp(lines->unk0x110[i], "[SPLASH]", strlen("[SPLASH]"))) {
			i++;
			firstSplash = i;
			do {
				a->unk0x70++;
				i++;
			} while (strnicmp(lines->unk0x110[i], "[SCRIPT]", strlen("[SCRIPT]")) && strnicmp(lines->unk0x110[i], "[EMITS]", strlen("[EMITS]")));
		}
	} while (strnicmp(lines->unk0x110[i], "[SCRIPT]", strlen("[SCRIPT]")));
	if (a->unk0x6c) {
		emission = a->unk0x60 = new (FILE_NAME, 645) class cUnk43b540[a->unk0x6c];
		for (i = firstEmission; i < a->unk0x6c + firstEmission; i++) {
			file = FUN_00434870(lines->unk0x110[i]);
			if (file) {
				strcpy(emission->unk0x000, file->unk0x00);
				emission->unk0x248 = *file->unk0x54;
				emission->unk0x104 = *file->unk0x5c;
				emission->unk0x050 = *file->unk0x58;
				a->unk0x74 += file->unk0x58->unk0x50;
				emission++;
			}
		}
	}
	else
		a->unk0x60 = NULL;
	script.FUN_00439430(lines, NULL);
	a->unk0x68 = script.FUN_0043b480();
	if (a->unk0x70) {
		splash = a->unk0x64 = new (FILE_NAME, 674) class cUnk43b4e0[a->unk0x70];
		for (i = firstSplash; i < a->unk0x70 + firstSplash; i++) {
			file = FUN_00434870(lines->unk0x110[i]);
			if (file) {
				*splash = *file;
				splash++;
			}
		}
	}
	else
		a->unk0x64 = NULL;
}

// Reads all .swl files of a folder.
// FUNCTION: ISLAND2 0x00435ec0
void FUN_00435ec0(char* path)
{
	struct PlatformSearch* search;
	const char* found;
	char name[32];
	intptr_t file;
	int i = 0;

	search = PlatformStartSearch(path, "swl");
	while ((found = PlatformNextFile(search))) {
		FUN_00435f80(path, found, i);
		i++;
	}
	PlatformEndSearch(search);
	if (!i) {
		file = FUN_0041d281(path, "swl", name);
		while (file) {
			FUN_00435f80(path, name, i);
			i++;
			file = FUN_0041d19a(file, name);
		}
	}
}
