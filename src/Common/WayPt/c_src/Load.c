#include <string.h>

#include "DrawHUD.h"
#include "FileLayout.h"
#include "Load.h"
#include "SDFile.h"
#include "SDMem2.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\WayPt\\c_src\\Load.c"

// Loads the waypoints of a level.

#define WAYPOINT_SIZE 0x20
#define AREA_SIZE 0x10

static const struct FilePart waypointParts[] = {
	FILE_PART(0, struct sUnk05d44070, unk0x00),
	FILE_POINTER(0x14, struct sUnk05d44070, unk0x14[0]),
	FILE_POINTER(0x18, struct sUnk05d44070, unk0x14[1]),
	FILE_POINTER(0x1c, struct sUnk05d44070, unk0x14[2])
};
static const struct FilePart areaParts[] = {
	FILE_PART(0, struct sUnk05d44074, unk0x00),
	FILE_POINTER(0x08, struct sUnk05d44074, unk0x08)
};

// Reads count structures. Returns how many bytes of the file that were.
static unsigned int ReadStructures(intptr_t file, void* to, int count, int size, int fileSize, const struct FilePart* parts, int partCount)
{
	char data[WAYPOINT_SIZE];
	unsigned int total = 0;
	int i;

	for (i = 0; i < count; i++) {
		int bytes = FUN_00423da0(file, data, fileSize);

		total += bytes;
		if (bytes < fileSize)
			break;
		ReadLayout((char*) to + i * size, data, fileSize, parts, partCount);
	}
	return total;
}

// FUNCTION: ISLAND2 0x00884370
void FUN_00884370(int a, const char* b)
{
	char name[256];
	int header[4];
	unsigned int count;
	int bytes;
	intptr_t file;
	int i;

	g_unk0x05d42160 = 1;
	strcpy(name, b);
	if (0)
		strcat(name, "_X.wpt");
	else
		strcat(name, "_C.wpt");
	file = FUN_00423bb7((const unsigned char*) name);
	if (!file)
		return;
	FUN_00423da0(file, header, 8);
	if (header[0] != -1 || header[1] != 5)
		return;
	FUN_00423da0(file, header, 3 * sizeof(int));
	if (header[0]) {
		g_unk0x05d42178[a].unk0x00 = 0;
		g_unk0x05d42178[a].unk0x04 = 0;
		FUN_00423e2e(file);
		return;
	}
	g_unk0x05d42178[a].unk0x00 = header[1];
	g_unk0x05d42178[a].unk0x04 = header[2];
	g_unk0x05d42178[a].unk0x1efc = (struct sUnk05d44074*) FUN_0041c028(g_unk0x05d42178[a].unk0x04 * sizeof(struct sUnk05d44074), 1, FILE_NAME, 70);
	g_unk0x05d42178[a].unk0x1ef8 = (struct sUnk05d44070*) FUN_0041c028(g_unk0x05d42178[a].unk0x00 * sizeof(struct sUnk05d44070), 1, FILE_NAME, 71);
	count = ReadStructures(file, g_unk0x05d42178[a].unk0x1ef8, g_unk0x05d42178[a].unk0x00, sizeof(struct sUnk05d44070), WAYPOINT_SIZE, waypointParts, PART_COUNT(waypointParts));
	if (count < (unsigned int) (g_unk0x05d42178[a].unk0x00 * WAYPOINT_SIZE)) {
		g_unk0x05d42178[a].unk0x00 = 0;
		g_unk0x05d42178[a].unk0x04 = 0;
		FUN_00423e2e(file);
		return;
	}
	count = ReadStructures(file, g_unk0x05d42178[a].unk0x1efc, g_unk0x05d42178[a].unk0x04, sizeof(struct sUnk05d44074), AREA_SIZE, areaParts, PART_COUNT(areaParts));
	if (count != (unsigned int) (g_unk0x05d42178[a].unk0x04 * AREA_SIZE)) {
		g_unk0x05d42178[a].unk0x00 = 0;
		g_unk0x05d42178[a].unk0x04 = 0;
		FUN_00423e2e(file);
		return;
	}
	for (i = 0; i < g_unk0x05d42178[a].unk0x04; i++) {
		if (g_unk0x05d42178[a].unk0x1efc[i].unk0x00 < 0 || g_unk0x05d42178[a].unk0x1efc[i].unk0x04 < 0) {
			g_unk0x05d42178[a].unk0x00 = 0;
			g_unk0x05d42178[a].unk0x04 = 0;
			FUN_00423e2e(file);
			return;
		}
		bytes = g_unk0x05d42178[a].unk0x1efc[i].unk0x00 * g_unk0x05d42178[a].unk0x1efc[i].unk0x04;
		g_unk0x05d42178[a].unk0x1efc[i].unk0x08 = (short*) FUN_0041c028(bytes * sizeof(short), 1, FILE_NAME, 91);
		count = FUN_00423da0(file, g_unk0x05d42178[a].unk0x1efc[i].unk0x08, bytes * sizeof(short));
		if (count != bytes * sizeof(short)) {
			g_unk0x05d42178[a].unk0x00 = 0;
			g_unk0x05d42178[a].unk0x04 = 0;
			FUN_00423e2e(file);
			return;
		}
	}
	count = FUN_00423da0(file, header, sizeof(int));
	if (count < sizeof(int)) {
		g_unk0x05d42178[a].unk0x1f00 = 0;
		g_unk0x05d42178[a].unk0x1f04 = 0;
		FUN_00423e2e(file);
		return;
	}
	for (i = 0; i < g_unk0x05d42178[a].unk0x00; i++) {
		g_unk0x05d42178[a].unk0x1ef8[i].unk0x14[0] = 0;
		g_unk0x05d42178[a].unk0x1ef8[i].unk0x14[1] = 0;
		g_unk0x05d42178[a].unk0x1ef8[i].unk0x14[2] = 0;
	}
	g_unk0x05d42178[a].unk0x1f04 = (int*) FUN_0041c028(g_unk0x05d42178[a].unk0x00 * sizeof(int), 1, FILE_NAME, 120);
	g_unk0x05d42178[a].unk0x1f00 = (char*) FUN_0041c028(header[0], 1, FILE_NAME, 121);
	count = FUN_00423da0(file, g_unk0x05d42178[a].unk0x1f04, g_unk0x05d42178[a].unk0x00 * sizeof(int));
	if (count < g_unk0x05d42178[a].unk0x00 * sizeof(int)) {
		g_unk0x05d42178[a].unk0x00 = 0;
		g_unk0x05d42178[a].unk0x04 = 0;
		FUN_00423e2e(file);
		return;
	}
	count = FUN_00423da0(file, g_unk0x05d42178[a].unk0x1f00, header[0]);
	if (count < (unsigned int) header[0]) {
		g_unk0x05d42178[a].unk0x00 = 0;
		g_unk0x05d42178[a].unk0x04 = 0;
		FUN_00423e2e(file);
		return;
	}
	FUN_00423e2e(file);
}

// FUNCTION: ISLAND2 0x008849ac
void FUN_008849ac()
{
}

// FUNCTION: ISLAND2 0x008849b1
void FUN_008849b1()
{
	int i;
	int j;

	for (i = 0; i < 4; i++) {
		if (g_unk0x05d42178[i].unk0x00 > 0) {
			for (j = 0; j < g_unk0x05d42178[i].unk0x04; j++) {
				if (g_unk0x05d42178[i].unk0x1efc[j].unk0x08)
					FUN_0041c050(g_unk0x05d42178[i].unk0x1efc[j].unk0x08);
			}
			if (g_unk0x05d42178[i].unk0x1efc)
				FUN_0041c050(g_unk0x05d42178[i].unk0x1efc);
			if (g_unk0x05d42178[i].unk0x1ef8)
				FUN_0041c050(g_unk0x05d42178[i].unk0x1ef8);
			if (g_unk0x05d42178[i].unk0x1f00)
				FUN_0041c050(g_unk0x05d42178[i].unk0x1f00);
			if (g_unk0x05d42178[i].unk0x1f04)
				FUN_0041c050(g_unk0x05d42178[i].unk0x1f04);
		}
		memset(&g_unk0x05d42178[i], 0, sizeof(struct sUnk05d42178));
	}
	g_unk0x05d42160 = 0;
	FUN_00446090();
}
