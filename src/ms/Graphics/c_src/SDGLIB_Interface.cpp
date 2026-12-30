#include <stdlib.h>
#include <windows.h>
#include <d3d.h>

#include "Material2.h"
#include "ModelIni.h"
#include "PCDBG_File.h"
#include "SDGLIB_Interface.h"
#include "SDMem2.h"
#include "SDMode.h"
#include "TextureManager.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Graphics\\c_src\\SDGLIB_Interface.cpp"

int g_unk0x00892a24 = 1;

// FUNCTION: ISLAND2 0x008619e0
void* FUN_008619e0(const char* name, int b)
{
	FILE* fp = FUN_0041db33(name, "rb", FILE_NAME, 68);
	class cUnk8620c0* mesh;

	g_unk0x00892a24 = b != 0;
	if (!fp) {
		MessageBoxA(NULL, name, "File does not exist!", 0);
		exit(0);
	}
	mesh = new (FILE_NAME, 115) cUnk8620c0(fp, name);
	FUN_0041dbd9(fp, FILE_NAME, 116);
	return mesh;
}

// FUNCTION: ISLAND2 0x00861aa0
void* FUN_00861aa0(int a, char** b)
{
	return new (FILE_NAME, 122) cUnk8620c0(a, b);
}

// FUNCTION: ISLAND2 0x00861b10
void FUN_00861b10(void* a, void* b, int c)
{
	((class cUnk8620c0*) a)->FUN_0086a900(b, c);
}

// FUNCTION: ISLAND2 0x00861b30
void FUN_00861b30(void* a, int b, int c)
{
	((class cUnk8620c0*) a)->FUN_0086ae40(b, c);
}

// FUNCTION: ISLAND2 0x00861b50
void FUN_00861b50(void* a, int b, int c, struct Matrix4* d)
{
	g_unk0x0097a0f8.FUN_0040dd70(b);
	((class cUnk8620c0*) a)->FUN_0086b0a0(d);
}

// FUNCTION: ISLAND2 0x00861b70
void FUN_00861b70(struct Vector3* a, struct Vector3* b, int c, int d)
{
	struct {
		float x, y, z;
		int color;
	} line[2];

	FUN_00407ba0(14);
	g_unk0x0097a0f8.FUN_0040ddb0(0);
	line[0].x = a->x;
	line[0].y = a->y;
	line[0].z = a->z;
	line[0].color = c;
	line[1].x = b->x;
	line[1].y = b->y;
	line[1].z = b->z;
	line[1].color = d;
	FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_LINELIST, D3DFVF_XYZ | D3DFVF_DIFFUSE, line, 2, D3DDP_WAIT));
}

// FUNCTION: ISLAND2 0x00861bf0
void FUN_00861bf0(struct Vector3* a, struct Vector3* b, int c, int d)
{
	struct {
		float x, y, z, rhw;
		int color;
	} line[2];

	line[0].x = a->x;
	line[0].y = a->y;
	line[0].z = a->z;
	line[0].rhw = a->z;
	line[0].color = c;
	line[1].x = b->x;
	line[1].y = b->y;
	line[1].z = b->z;
	line[1].rhw = b->z;
	line[1].color = d;
	FUN_0040a8f0(g_unk0x00976078->DrawPrimitive(D3DPT_LINELIST, D3DFVF_XYZRHW | D3DFVF_DIFFUSE, line, 2, D3DDP_WAIT));
}

// FUNCTION: ISLAND2 0x00861c70
void FUN_00861c70(void* a)
{
	delete (class cUnk8620c0*) a;
}

// FUNCTION: ISLAND2 0x00861c90
void FUN_00861c90(void* a, void* b)
{
	class cUnk8620c0* mesh = (class cUnk8620c0*) a;
	class cUnk8620c0* other = (class cUnk8620c0*) b;

	if (mesh->unk0x80 && other->unk0x80 && mesh->unk0x7c == other->unk0x7c) {
		if (mesh->unk0x78 != 1)
			FUN_0041c050(mesh->unk0x80);
		mesh->unk0x80 = other->unk0x80;
		mesh->unk0x78 = 1;
	}
}

// FUNCTION: ISLAND2 0x00861ce0
int FUN_00861ce0(void* a, int* b, class cUnk8620c0*** c, struct Vector3** d)
{
	class cUnk8620c0* mesh = (class cUnk8620c0*) a;

	*b = mesh->unk0x70;
	*c = mesh->unk0x74;
	*d = mesh->unk0x6c;
	return 0;
}

// FUNCTION: ISLAND2 0x00861d10
int FUN_00861d10(void* a, D3DVERTEX** b)
{
	class cUnk8620c0* mesh = (class cUnk8620c0*) a;

	*b = mesh->unk0x08;
	return mesh->unk0x04;
}

// FUNCTION: ISLAND2 0x00861d30
int FUN_00861d30(void* a, unsigned short** b)
{
	class cUnk8620c0* mesh = (class cUnk8620c0*) a;

	*b = mesh->unk0x14;
	return mesh->unk0x10;
}

// FUNCTION: ISLAND2 0x00861d50
char* cUnk8620c0::FUN_00861d50()
{
	return unk0x40;
}

// FUNCTION: ISLAND2 0x00861d60
char* FUN_00861d60(void* a)
{
	return ((class cUnk8620c0*) a)->FUN_00861d50();
}

// FUNCTION: ISLAND2 0x00861d70
struct Vector3* FUN_00861d70(void* a)
{
	return ((class cUnk8620c0*) a)->unk0x6c;
}

// FUNCTION: ISLAND2 0x00861d80
int FUN_00861d80(void* a, struct sUnk008620c0** b)
{
	class cUnk8620c0* mesh = (class cUnk8620c0*) a;

	*b = mesh->unk0x28;
	return mesh->unk0x24;
}

// FUNCTION: ISLAND2 0x00861da0
void* FUN_00861da0(struct sUnk008620c0* a, D3DVERTEX* b, unsigned short* c, int d, int e, int f, struct Vector3* g, int* h, int* i, char* j)
{
	return new (FILE_NAME, 250) cUnk8620c0(a, b, c, d, e, f, g, h, i, j);
}
