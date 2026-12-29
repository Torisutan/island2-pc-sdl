// Lies next to ms\Graphics\c_src\Carve.c or ms\Graphics\c_src\ModelMess.cpp. Can hold parts of that, or files without a name.
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d.h>

#include "Platform.h"
#include "ModelIni.h"
#include "SDMode.h"
#include "unk0040a640.h"
#include "unk0040f790.h"
#include "unk00864e00.h"

// FUNCTION: ISLAND2 0x00864e00
void cUnk8620c0::FUN_00864e00(int a, int b, int c)
{
	if (!g_unk0x00979c8c) {
		D3DVERTEX* vertices = (D3DVERTEX*) unk0x0c->FUN_0040f8a0(0);

		FUN_008638c0(vertices, a, b, c);
	}
}

// FUNCTION: ISLAND2 0x00864e40
void FUN_00864e40(void* a, int b, int c, int d)
{
	((class cUnk8620c0*) a)->FUN_00864e00(b, c, d);
}

// FUNCTION: ISLAND2 0x00864e60
void cUnk8620c0::FUN_00864e60()
{
	char name[128];
	int i;
	int j;
	int k;

	for (i = 0; i < unk0x70; i++) {
		FILE* fp;
		class cUnk8620c0* mesh;

		sprintf(name, "c:\\DData\\Zone%d.obj", i);
		fp = PlatformOpen(name, "wt");
		mesh = unk0x74[i];
		for (j = 0; j < mesh->unk0x24; j++) {
			for (k = 0; k < mesh->unk0x28[j].unk0x0c; k++)
				fprintf(fp, "v %f %f %f\n", mesh->unk0x08[mesh->unk0x28[j].unk0x08 + k].x, mesh->unk0x08[mesh->unk0x28[j].unk0x08 + k].y, mesh->unk0x08[mesh->unk0x28[j].unk0x08 + k].z);
			for (k = 0; k < mesh->unk0x28[j].unk0x04 / 3; k++)
				fprintf(fp, "f %d %d %d\n", mesh->unk0x28[j].unk0x10[k * 3] + mesh->unk0x28[j].unk0x08 + 1, mesh->unk0x28[j].unk0x10[k * 3 + 1] + mesh->unk0x28[j].unk0x08 + 1, mesh->unk0x28[j].unk0x10[k * 3 + 2] + mesh->unk0x28[j].unk0x08 + 1);
			fprintf(fp, "\n");
			fprintf(fp, "\n");
		}
		fclose(fp);
	}
}

// FUNCTION: ISLAND2 0x00864ff0
void FUN_00864ff0(void* a)
{
	((class cUnk8620c0*) a)->FUN_00864e60();
}

// FUNCTION: ISLAND2 0x00865000
void cUnk8620c0::FUN_00865000(int a)
{
	unk0x0c->FUN_0040f8e0(a, (void**) &unk0x08);
}

// FUNCTION: ISLAND2 0x00865020
void FUN_00865020(void* a, int b)
{
	switch (b) {
	case 1:
		((class cUnk8620c0*) a)->FUN_00865000(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX2);
		break;
	case 0:
		((class cUnk8620c0*) a)->FUN_00865000(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX2);
		break;
	}
}

// FUNCTION: ISLAND2 0x00865050
void cUnk8620c0::FUN_00865050(char* a, int b)
{
	char name[260];
	char folder[260];
	char part[256];
	char old[260];
	FILE* fp;
	char* end;
	int i;

	if (!unk0x70 || !unk0x40)
		return;
	_getcwd(old, 260);
	end = unk0x40 + strlen(unk0x40);
	while (end > unk0x40 && *end != '.')
		end--;
	strncpy(name, unk0x40, end - unk0x40);
	name[end - unk0x40] = 0;
	sprintf(folder, "%sMods", name);
	if (!FUN_0040a830(folder))
		_mkdir(folder);
	_chdir(folder);
	fp = PlatformOpen("Info.dat", "wb");
	fwrite(unk0x44, 1, 12, fp);
	fwrite(&b, 1, 4, fp);
	fclose(fp);
	for (i = 0; i < unk0x70; i++) {
		class cUnk8620c0* mesh = unk0x74[i];

		sprintf(part, "Part_%d_%d_%d.msh", mesh->unk0x50[0], mesh->unk0x50[1], mesh->unk0x50[2]);
		mesh->FUN_008651f0(part);
	}
	_chdir(old);
	strncpy(name, unk0x40, end - unk0x40);
	sprintf(a, "%sShad", name);
	if (!FUN_0040a830(a))
		_mkdir(a);
}
