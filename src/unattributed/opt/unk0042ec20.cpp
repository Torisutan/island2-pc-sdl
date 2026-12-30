// Lies next to ms\FX_Bricks\c_src\BrickFX_Manager.c or ms\FX_Bricks\c_src\Bricks.c. Can hold parts of that, or files without a name.
#include <string.h>

#include "BrickFX_Manager.h"
#include "compiler.h"
#include "notset.h"
#include "SDAnim.h"
#include "TBrickModel.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042b6c0.h"
#include "unk0042ec20.h"
#include "unk0042f8c0.h"
#include "unk004327b0.h"

float g_unk0x008a4b4c = 6.4f;
float g_unk0x008a4b50 = 6.0f;

// FUNCTION: ISLAND2 0x0042ec20
void (*FUN_0042ec20(int a))(struct sUnk0042eb90* a, struct sUnk0042ca50* b, int c)
{
	switch (a) {
	case 0:
		return FUN_00431190;
	case 1:
		return FUN_00431220;
	case 2:
		return FUN_004312b0;
	case 10:
		return FUN_00431390;
	case 11:
		return FUN_004314f0;
	case 12:
		return FUN_00431650;
	case 13:
		return FUN_004317a0;
	case 4:
		return FUN_004318b0;
	case 5:
		return FUN_00431a30;
	case 7:
		return FUN_00431ba0;
	case 8:
		return FUN_00431ce0;
	default:
		return FUN_00431a00;
	}
}

// FUNCTION: ISLAND2 0x0042ecb0
void FUN_0042ecb0(int a, int b, int c, struct sUnk0042ca50* d, int e)
{
	struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[a];

	morph->unk0x1708 = 0;
	morph->unk0x80[b] = *d;
	morph->unk0x00[b] = e;
	morph->unk0x1712[b] = c;
	morph->unk0x40[b] = FUN_0042ec20(c);
	morph->unk0x1727 = FUN_00411495(morph->unk0x170c) % morph->unk0x1723;
}

// FUNCTION: ISLAND2 0x0042ed40
void FUN_0042ed40(int a, char* b, struct Matrix4* c)
{
	struct sUnk0042eb90* morph;
	struct Matrix4 mat;

	if (a == NOT_SET)
		return;
	morph = &g_unk0x05ca7988.unk0x04[a];
	if (morph->unk0x1723 == MORPH_STEPS)
		return;
	strcpy(morph->unk0x680[morph->unk0x1723], b);
	morph->unk0x16c0[morph->unk0x1723] = FUN_00432240(b);
	if (c)
		mat = *c;
	else
		FUN_00422878(&mat);
	morph->unk0x16c0[morph->unk0x1723]->unk0x0c = mat;
	morph->unk0x16c0[morph->unk0x1723]->unk0x08 = &morph->unk0x1704->unk0x0c;
	FUN_00432870(morph->unk0x16c0[morph->unk0x1723]);
	morph->unk0x1723++;
}

// FUNCTION: ISLAND2 0x0042ee50
void FUN_0042ee50()
{
	int stopped = FUN_00411495(10);
	int i;

	for (i = 0; i < NUM_MORPHS; i++) {
		struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[i];

		if (morph->unk0x1710) {
			int step = FUN_00411495(morph->unk0x170c);
			step %= morph->unk0x1723;

			if (morph->unk0x1727 == step && !morph->unk0x1724) {
				if (morph->unk0x00[morph->unk0x1727] == 2)
					FUN_00430f90(morph);
			}
			else {
				if (!morph->unk0x1726) {
					if (morph->unk0x40[step])
						morph->unk0x40[step](morph, &morph->unk0x80[step], step);
					morph->unk0x1728 = 0;
					morph->unk0x1726 = 1;
					morph->unk0x1722 = 1;
				}
				if (!stopped) {
					morph->unk0x1708 = FUN_00430fd0(morph);
					morph->unk0x1728 += g_unk0x008a0850;
					if (morph->unk0x1708 == 2) {
						switch (morph->unk0x00[step]) {
						case 1:
							morph->unk0x1704->unk0x60 &= 0x7fff;
							morph->unk0x1704->unk0x60 |= 2;
							morph->unk0x1704->unk0x60 &= ~0x4000;
							break;
						case 0:
							morph->unk0x1704->unk0x60 &= ~2;
							FALLTHROUGH;
						default:
							morph->unk0x1704->unk0x60 &= ~0x4000;
							morph->unk0x1704->unk0x60 &= 0x7fff;
							break;
						}
						morph->unk0x1708 = 0;
						if (!morph->unk0x1724) {
							morph->unk0x1727++;
							morph->unk0x1727 %= morph->unk0x1723;
						}
						else
							morph->unk0x1724 = 0;
						FUN_004310c0(morph);
						morph->unk0x1726 = 0;
						morph->unk0x1722 = 0;
						morph->unk0x1725 = 0;
						if (morph->unk0x1700 != NOT_SET) {
							FUN_0042a0b0(morph->unk0x1700);
							morph->unk0x1700 = NOT_SET;
						}
					}
				}
				FUN_00430f90(morph);
			}
		}
	}
}

// FUNCTION: ISLAND2 0x0042efd0
int FUN_0042efd0(int a)
{
	struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[a];

	if (morph == (struct sUnk0042eb90*) NOT_SET)
		return 2;
	if (!morph->unk0x1722 && !(morph->unk0x1704->unk0x60 & 0x8000))
		return 2;
	return morph->unk0x1708;
}

// FUNCTION: ISLAND2 0x0042f020
void FUN_0042f020(int a, struct Matrix4* b)
{
	struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[a];
	int i;

	if (morph != (struct sUnk0042eb90*) NOT_SET && b) {
		for (i = 0; i < morph->unk0x1723; i++)
			morph->unk0x16c0[i]->unk0x08 = b;
	}
}

// FUNCTION: ISLAND2 0x0042f080
void FUN_0042f080(struct sUnk00401b8e* a, int b)
{
	struct sUnk0042ca50 data;
	int i;

	data.unk0x04 = g_unk0x008a4b4c;
	data.unk0x00 = g_unk0x008a4b50;
	data.unk0x50.x = 0.0f;
	data.unk0x50.y = -5.0f;
	data.unk0x50.z = 0.0f;
	data.unk0x2c.x = 0.0f;
	data.unk0x2c.y = 0.5f;
	data.unk0x2c.z = 0.0f;
	data.unk0x08.x = 0.3f;
	data.unk0x08.y = 0.2f;
	data.unk0x08.z = 0.5f;
	data.unk0x14 = data.unk0x08;
	data.unk0x3c = 0.05f;
	data.unk0x20.x = 0.0f;
	data.unk0x20.y = 0.0f;
	data.unk0x20.z = 0.0f;
	data.unk0x44.x = 0.0f;
	data.unk0x44.y = 0.0f;
	data.unk0x44.z = 0.0f;
	for (i = 0; i < NUM_MORPHS; i++) {
		struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[i];

		if (morph->unk0x1710 && morph->unk0x1704 == a && !morph->unk0x1722) {
			morph->unk0x1726 = 0;
			switch (b) {
			case 11:
				FUN_004314f0(morph, &data, morph->unk0x1727);
				break;
			case 12:
				FUN_00431650(morph, &data, morph->unk0x1727);
				break;
			case 13:
				FUN_004317a0(morph, &data, morph->unk0x1727);
				break;
			case 6:
				FUN_00431a00(morph, &data, morph->unk0x1727);
				break;
			default:
				FUN_00431390(morph, &data, morph->unk0x1727);
				break;
			}
			morph->unk0x1724 = 1;
		}
	}
}

// FUNCTION: ISLAND2 0x0042f230
void FUN_0042f230(int a, int b)
{
	struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[a];

	if (morph != (struct sUnk0042eb90*) NOT_SET)
		morph->unk0x1727 = b % morph->unk0x1723;
}

// FUNCTION: ISLAND2 0x0042f270
void FUN_0042f270(int a, float b)
{
	struct sUnk0042eb90* morph = &g_unk0x05ca7988.unk0x04[a];

	if (morph != (struct sUnk0042eb90*) NOT_SET)
		morph->unk0x172c = b;
}

// FUNCTION: ISLAND2 0x0042f2a0
void FUN_0042f2a0(int a, float b)
{
}
