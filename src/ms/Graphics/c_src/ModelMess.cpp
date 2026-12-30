#include <stdio.h>

#include "FileLayout.h"
#include "Platform.h"
#include "ModelIni.h"
#include "ModelMess.h"
#include "SDMem2.h"
#include "debugbreak.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Graphics\\c_src\\ModelMess.cpp"

int g_unk0x00892a14 = 'STRV';
int g_unk0x00892a18 = 'LDNI';
int g_unk0x00892a1c = 'LPRG';
int g_unk0x00892a20 = 'BIMC';

// Unproven: the difference of the indices in a variable of its own.
// FUNCTION: ISLAND2 0x008651f0
void cUnk8620c0::FUN_008651f0(char* a)
{
	FILE* fp = PlatformOpen(a, "wb");
	void* buffer;
	int i;

	fwrite(&g_unk0x00892a20, 1, 4, fp);
	fwrite(unk0x50, 1, 12, fp);
	fwrite(unk0x6c, 8, sizeof(struct Vector3), fp);
	fwrite(&g_unk0x00892a14, 1, 4, fp);
	fwrite(&unk0x04, 1, 4, fp);
	buffer = FUN_0041c028(unk0x04 * sizeof(D3DVERTEX), 1, FILE_NAME, 72);
	fwrite(unk0x08, sizeof(D3DVERTEX), unk0x04, fp);
	fwrite(&g_unk0x00892a18, 1, 4, fp);
	fwrite(&unk0x10, 1, 4, fp);
	fwrite(unk0x14, 2, unk0x10, fp);
	FUN_0041c050(buffer);
	fwrite(&g_unk0x00892a1c, 1, 4, fp);
	fwrite(&unk0x24, 1, 4, fp);
	for (i = 0; i < unk0x24; i++) {
		intptr_t offset = unk0x28[i].unk0x10 - unk0x14;
		unk0x28[i].unk0x10 = (unsigned short*) offset;
		if (unk0x28[i].unk0x03 == (char) 0xff || unk0x28[i].unk0x03 == 0xff)
			DEBUG_BREAK();
	}
	for (i = 0; i < unk0x24; i++) {
		char data[MESH_PART_SIZE];

		WriteLayout(data, &unk0x28[i], MESH_PART_SIZE, g_meshParts, PART_COUNT(g_meshParts));
		fwrite(data, MESH_PART_SIZE, 1, fp);
	}
	fclose(fp);
	for (i = 0; i < unk0x24; i++)
		unk0x28[i].unk0x10 = &unk0x14[(intptr_t) unk0x28[i].unk0x10];
}
