#include <math.h>
#include <stdio.h>
#include <string.h>

#include "BrickRead.h"
#include "Bricks.h"
#include "Common/CSM/c_hdrs/TDict.h"
#include "compiler.h"
#include "GSMS_TXT.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\FX_Bricks\\c_src\\Bricks.c"
#define PATH_SIZE 260
#define LINE_SIZE 1024

// The sizes in the files are in units of the bricks: 0.8 cm wide and 0.96 cm high.
#define SCALE(vector) \
	(vector).x *= 0.8f; \
	(vector).y *= 0.96f; \
	(vector).z *= 0.8f

// Uses the mesh of another level of detail for one that is not there.
#define USE_LOD(kind, to, from) \
	g_unk0x05d045a8[kind].unk0x2a[to] = g_unk0x05d045a8[kind].unk0x2a[from]; \
	g_unk0x05d045a8[kind].unk0x30[to] = g_unk0x05d045a8[kind].unk0x30[from]; \
	g_unk0x05d045a8[kind].unk0x00[to] = g_unk0x05d045a8[kind].unk0x00[from]; \
	g_unk0x05d045a8[kind].unk0x0c[to] = g_unk0x05d045a8[kind].unk0x0c[from]; \
	g_unk0x05d045a8[kind].unk0x18[to] = g_unk0x05d045a8[kind].unk0x18[from]

#define SET_FIRST_COLOUR(kind, high, middle, low) \
	g_unk0x05d045a8[kind].unk0x24[0] = high; \
	g_unk0x05d045a8[kind].unk0x24[1] = middle; \
	g_unk0x05d045a8[kind].unk0x24[2] = low

int g_unk0x05d045a0;
struct sUnk0042f2b0 g_unk0x05d045a8[NUM_BRICKS];

// Reads the textures and the meshes of the bricks from a directory. Returns the highest number of points of a mesh.
// FUNCTION: ISLAND2 0x0042f2b0
int FUN_0042f2b0(char* a)
{
	char path[PATH_SIZE];
	char name[PATH_SIZE];
	char line[LINE_SIZE];
	struct Vector3 size;
	FILE* fp;
	int* textures;
	int first;
	int last;
	int number;
	int kind;
	int i;
	int j;
	int most;
	int studs[3];

	first = FUN_0042b6c0();
	sprintf(path, "%sbricks/", a);
	FUN_0042b4d0(path, "Text.opt");
	last = FUN_0042b6c0();
	number = last - first;
	textures = (int*) FUN_0041c028(number * sizeof(int), 1, FILE_NAME, 25);
	for (i = 0; i < number; i++)
		textures[i] = i - last + first;
	g_unk0x05d045a0 = FUN_0042b490(number, textures);
	FUN_0041c050(textures);
	memset(g_unk0x05d045a8, 0, sizeof(g_unk0x05d045a8));
	sprintf(path, "%sbricks/brickset.txt", a);
	fp = FUN_0041db33(path, "rt", FILE_NAME, 38);
	if (!fp)
		return 0;
	while (!FUN_0041da95(fp)) {
		line[0] = 0;
		fgets(line, LINE_SIZE, FUN_0041d5bd(fp));
		if (sscanf(line, "%s %i %i %i %f %f %f", name, &studs[0], &studs[1], &studs[2], &size.x, &size.y, &size.z) == 7) {
			kind = FUN_00440e14(g_unk0x05ca7984, name);
			if (kind != -1) {
				SCALE(size);
				g_unk0x05d045a8[kind].unk0x36 = studs[0];
				g_unk0x05d045a8[kind].unk0x37 = studs[1];
				g_unk0x05d045a8[kind].unk0x38 = studs[2];
				g_unk0x05d045a8[kind].unk0x3c = size;
				for (i = 0; i < NUM_LODS; i++) {
					sprintf(path, "%sBRICKS/LODS/%s_lod%i.msh", a, name, i);
					if (FUN_00432aa0(&g_unk0x05d045a8[kind], i, path))
						g_unk0x05d045a8[kind].unk0x39 |= (int) pow(2, i);
				}
			}
		}
	}
	FUN_0041dbd9(fp, FILE_NAME, 93);
	for (i = 0; i < NUM_BRICKS; i++) {
		switch (g_unk0x05d045a8[i].unk0x39) {
		case 1:
			USE_LOD(i, 1, 0);
			USE_LOD(i, 2, 0);
			break;
		case 2:
			USE_LOD(i, 0, 1);
			FALLTHROUGH;
		case 3:
			USE_LOD(i, 2, 1);
			break;
		case 4:
			USE_LOD(i, 0, 2);
			FALLTHROUGH;
		case 5:
			USE_LOD(i, 1, 2);
			break;
		case 6:
			USE_LOD(i, 0, 1);
			break;
		}
		switch (i) {
		case 34:
		case 137:
		case 223:
		case 226:
		case 235:
			number = 16;
			break;
		case 36:
		case 225:
		case 229:
			number = 32;
			break;
		case 220:
			number = 72;
			break;
		case 37:
			number = 48;
			break;
		case 35:
		case 38:
		case 141:
		case 227:
		case 228:
		case 230:
		case 231:
		case 232:
		case 234:
		case 238:
		case 254:
			number = 8;
			break;
		case 16:
		case 236:
			number = 24;
			break;
		default:
			number = 0;
			break;
		}
		g_unk0x05d045a8[i].unk0x24[0] = g_unk0x05d045a8[i].unk0x2a[0] - number;
		g_unk0x05d045a8[i].unk0x24[1] = g_unk0x05d045a8[i].unk0x2a[1] - number;
		g_unk0x05d045a8[i].unk0x24[2] = g_unk0x05d045a8[i].unk0x2a[2] - number;
	}
	SET_FIRST_COLOUR(128, 16, 24, 14);
	SET_FIRST_COLOUR(212, 172, 144, 111);
	SET_FIRST_COLOUR(210, 1190, 800, 675);
	SET_FIRST_COLOUR(217, 120, 120, 60);
	SET_FIRST_COLOUR(216, 72, 60, 48);
	SET_FIRST_COLOUR(24, 90, 70, 40);
	SET_FIRST_COLOUR(256, 252, 150, 72);
	SET_FIRST_COLOUR(255, 129, 70, 48);
	most = 0;
	for (i = 0; i < NUM_BRICKS; i++) {
		for (j = 0; j < NUM_LODS; j++) {
			if (g_unk0x05d045a8[i].unk0x2a[j] > most)
				most = g_unk0x05d045a8[i].unk0x2a[j];
		}
	}
	return most;
}
