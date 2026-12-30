#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "BrickFX_Manager.h"
#include "Common/CSM/c_hdrs/TDict.h"
#include "compiler.h"
#include "maths.h"
#include "PCDBG_File.h"
#include "SDMem2.h"
#include "TBrick.h"
#include "TBrickModel.h"
#include "unk00431ea0.h"
#include "unk004327b0.h"
#include "unk004330e0.h"
#include "unk0042b6c0.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\FX_Bricks\\c_src\\TBrickModel.c"
#define LINE_SIZE 260
#define NEW_LAYER "NEWLAYER"

// The sizes in the files are in units of the bricks: 0.8 cm wide and 0.96 cm high.
#define SCALE(vector) \
	(vector).x *= 0.8f; \
	(vector).y *= 0.96f; \
	(vector).z *= 0.8f

// Reads a model from a text file.
// FUNCTION: ISLAND2 0x00432240
struct sUnk00432240* FUN_00432240(char* name)
{
	FILE* fp = FUN_0041db33(name, "rt", FILE_NAME, 26);
	int haveLow = 0;
	int haveHigh = 0;
	struct sUnk00432240* model = (struct sUnk00432240*) FUN_0041c028(sizeof(struct sUnk00432240), 1, FILE_NAME, 32);
	struct sUnk00431e40* brick;
	struct Vector3 low = UNSET_VECTOR;
	struct Vector3 high = UNSET_VECTOR;
	struct Vector3 place;
	struct Vector3 angles;
	int kind;
	int layer;
	int i;
	char line[LINE_SIZE];
	char word[LINE_SIZE];
	char value[LINE_SIZE];
	char secondColour[LINE_SIZE];
	char colour[LINE_SIZE];
	char part[LINE_SIZE];

	model->unk0x00 = 0;
	model->unk0x04 = 0;
	model->unk0x64 = 0;
	model->unk0x08 = 0;
	model->unk0x6c.x = 0;
	model->unk0x6c.y = 0;
	model->unk0x6c.z = 0;
	if (!fp)
		return model;
	fgets(line, LINE_SIZE, FUN_0041d5bd(fp));
	sscanf(line, "%s %s", word, value);
	fgets(line, LINE_SIZE, FUN_0041d5bd(fp));
	sscanf(line, "%s %s", word, value);
	fgets(line, LINE_SIZE, FUN_0041d5bd(fp));
	sscanf(line, "%s %s", word, value);
	kind = FUN_00440e14(g_unk0x05d04594, value);
	if (kind == 2) {
		sscanf(line, "%s %s %f %f %f", word, value, &model->unk0x58.x, &model->unk0x58.y, &model->unk0x58.z);
		SCALE(model->unk0x58);
	}
	angles.x = 0.0f;
	angles.z = 0.0f;
	layer = 0;
	while (!FUN_0041da95(fp) && fgets(line, LINE_SIZE, FUN_0041d5bd(fp))) {
		if (strnicmp(line, "//", 2)) {
			for (i = 0; i < (int) strlen(line); i++)
				line[i] = toupper(line[i]);
			angles.x = angles.y = angles.z = 0.0f;
			switch (sscanf(line, "%s %s %f %f %f %f %f %f %s %s", part, word, &place.x, &place.y, &place.z, &angles.x, &angles.y, &angles.z, colour, secondColour)) {
			case 9:
				secondColour[0] = 0;
				FALLTHROUGH;
			case 10:
				SCALE(place);
				brick = FUN_004333f0(word, &place, &angles, colour, secondColour);
				if (brick) {
					brick->unk0xf0 = layer;
					brick->unk0xf3 = FUN_00440e14(g_unk0x05d0458c, part);
					brick->unk0x48 = model->unk0x00;
					model->unk0x00 = brick;
					model->unk0x64++;
					if (!kind) {
						if (!haveLow) {
							haveLow = 1;
							low = brick->unk0x13c;
						}
						if (!haveHigh) {
							haveHigh = 1;
							high = brick->unk0x13c;
						}
						low.x = MIN(low.x, brick->unk0x13c.x);
						low.z = MIN(low.z, brick->unk0x13c.z);
						high.x = MAX(high.x, brick->unk0x13c.x);
						high.z = MAX(high.z, brick->unk0x13c.z);
					}
				}
				break;
			case 1:
				if (!strnicmp(line, NEW_LAYER, strlen(NEW_LAYER)))
					layer++;
				break;
			}
		}
	}
	FUN_0041dbd9(fp, FILE_NAME, 155);
	if (!kind) {
		model->unk0x58.x = high.x;
		model->unk0x58.y = high.y;
		model->unk0x58.z = high.z;
		high.x -= low.x;
		high.y -= low.y;
		high.z -= low.z;
		high.x *= 0.5f;
		high.y *= 0.5f;
		high.z *= 0.5f;
		model->unk0x58.x -= high.x;
		model->unk0x58.y -= high.y;
		model->unk0x58.z -= high.z;
	}
	brick = model->unk0x00;
	while (brick) {
		brick->unk0x13c.x += model->unk0x58.x;
		brick->unk0x13c.y += model->unk0x58.y;
		brick->unk0x13c.z += model->unk0x58.z;
		brick->unk0xdc = 1;
		brick->unk0x148.x = brick->unk0x00.unk0x3c.x + brick->unk0x13c.x;
		brick->unk0x148.y = brick->unk0x00.unk0x3c.y + brick->unk0x13c.y;
		brick->unk0x148.z = brick->unk0x00.unk0x3c.z + brick->unk0x13c.z;
		FUN_00432000(brick);
		brick = brick->unk0x48;
	}
	model->unk0x68 = layer;
	FUN_00432840(model);
	model->unk0x4c.x = 0;
	model->unk0x4c.y = 0;
	model->unk0x4c.z = 0;
	return model;
}
