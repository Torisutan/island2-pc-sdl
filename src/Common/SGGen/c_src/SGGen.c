#include <string.h>

#include "F_CurveMgr.h"
#include "GSMS_MI.h"
#include "notset.h"
#include "PCDBG_File.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00401a20.h"
#include "unk00404a40.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"
#include "unk00882470.h"
#include "Common/WayPt/c_hdrs/Load.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\SGGen\\c_src\\SGGen.c"

int g_unk0x009747d8 = -1;
int g_unk0x05de1c8c;
int g_unk0x05de1c90;

// Unproven: the cast. The comparison is unsigned here and in 38 other places, but signed in nine.
// FUNCTION: ISLAND2 0x0086cef0
void FUN_0086cef0()
{
	unsigned int i;

	FUN_0042b4c0();
	if (g_unk0x00975e38) {
		for (i = 0; i < g_unk0x00975e38; i++)
			FUN_0042308f(g_unk0x00975e3c[i]);
		FUN_0041c050(g_unk0x00975e3c);
	}
	FUN_00425aa0(g_unk0x00975e48, g_unk0x00975e4c);
	for (i = 0; i < g_unk0x00975e74; i++)
		FUN_00425aa0(g_unk0x00975e78[i].unk0x04, g_unk0x00975e78[i].unk0x08);
	FUN_0041c050(g_unk0x00975e78);
	if (g_unk0x00975e50) {
		for (i = 0; i < g_unk0x00975e50; i++)
			FUN_0042c960(g_unk0x00975e54[i]);
		FUN_0041c050(g_unk0x00975e54);
	}
	if (g_unk0x00975e60)
		FUN_0041c050(g_unk0x00975e64);
	if (g_unk0x00975e58)
		FUN_0041c050(g_unk0x00975e5c);
	FUN_008824b0();
	FUN_0042b730();
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++)
		FUN_00423211(g_unk0x00975e44[i].unk0x08);
	for (i = 0; i < g_unk0x00975e68; i++) {
		if (g_unk0x00975e6c[i] != NOT_SET && g_unk0x00975e6c[i]) {
			FUN_004296d0(g_unk0x00975e6c[i]);
			FUN_0041c050((void*) g_unk0x00975e6c[i]);
		}
	}
	if ((unsigned int) g_unk0x00975e40 > 0)
		FUN_0041c050(g_unk0x00975e44);
	if (g_unk0x00975e68 > 0)
		FUN_0041c050(g_unk0x00975e6c);
	FUN_008849b1();
	g_unk0x00975e38 = 0;
	g_unk0x00975e74 = 0;
	g_unk0x00975e68 = 0;
	g_unk0x00975e40 = 0;
	g_unk0x00975e60 = 0;
	g_unk0x00975e50 = 0;
	g_unk0x00975e48 = 0;
	g_unk0x00975e58 = 0;
	FUN_00440ff1();
	FUN_004298e0();
	FUN_00882050();
	g_unk0x009747d8 = -1;
	FUN_0042c6d0();
	FUN_0041dc54();
}

// Unproven: the empty if. The registers show a test there; what it tested and reported was compiled out.
// FUNCTION: ISLAND2 0x0086d182
struct sUnk0041abfe* FUN_0086d182(struct sUnk00401b8e* a, Unk0086d182Func b, void* c, int d, int e, unsigned short f, unsigned short g)
{
	struct sUnk0044406e* info = a->unk0x5c;
	struct sUnk0041abfe* last;
	struct sUnk0041abfe* node;
	int count;

	FUN_0042a870(4);
	if (!info)
		return 0;
	last = info->unk0x00;
	if (d == 0) {
		if (g_unk0x009747d8) {
			info->unk0x00 = b(a, c, 0, e, f, g);
			if (g_unk0x009747d8)
				info->unk0x00->unk0x10 = 0;
			info->unk0x00->unk0x08 = -2;
			return info->unk0x00;
		}
		b(a, c, info->unk0x00, e, f, g);
		return info->unk0x00;
	}
	node = info->unk0x00->unk0x10;
	count = 1;
	while (node) {
		if (d == count) {
			if (g_unk0x009747d8) {
				last->unk0x10 = b(a, c, 0, e, f, g);
				last->unk0x10->unk0x10 = node;
			}
			else
				b(a, c, node, e, f, g);
			last->unk0x10->unk0x08 = -2;
			return last->unk0x10;
		}
		last = node;
		node = node->unk0x10;
		count++;
	}
	if (d != count) {
	}
	if (g_unk0x009747d8) {
		last->unk0x10 = b(a, c, 0, e, f, g);
		last->unk0x10->unk0x08 = -2;
		last->unk0x10->unk0x10 = 0;
		return last->unk0x10;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0086d343
void FUN_0086d343(struct sUnk0041abfe* a, int b, unsigned short c, unsigned short d)
{
	a->unk0x00 = b;
	a->unk0x0e = d;
	a->unk0x0c = c;
}

// FUNCTION: ISLAND2 0x0086d366
void FUN_0086d366(struct sUnk0044406e* a, float b)
{
	struct sUnk0044406e* info = a;
}

// FUNCTION: ISLAND2 0x0086d374
float FUN_0086d374(struct sUnk0044406e* a)
{
	struct sUnk0044406e* info = a;

	return info->unk0x1c * 0.125f;
}

// FUNCTION: ISLAND2 0x0086d38e
float FUN_0086d38e(struct sUnk00401b8e* a)
{
	struct sUnk0044406e* info = a->unk0x5c;

	if (!info || a->unk0x5c == (struct sUnk0044406e*) NOT_SET)
		return FUN_0041aaff(a, 1.0e38f);
	return info->unk0x18;
}

// FUNCTION: ISLAND2 0x0086d3ca
float FUN_0086d3ca(struct sUnk00401b8e* a)
{
	struct sUnk0044406e* info = a->unk0x5c;

	if (!info || a->unk0x5c == (struct sUnk0044406e*) NOT_SET)
		return FUN_0041ab82(a, 1.0e38f);
	return info->unk0x18;
}

// FUNCTION: ISLAND2 0x0086d406
void FUN_0086d406(int a)
{
	g_unk0x009ccafc = 0;
	g_unk0x009747d8 = a;
}

// FUNCTION: ISLAND2 0x0086d41d
struct sUnk0044406e* FUN_0086d41d()
{
	struct sUnk0044406e* info = (struct sUnk0044406e*) FUN_0041c028(sizeof(struct sUnk0044406e), 1, FILE_NAME, 242);

	info->unk0x00 = 0;
	info->unk0x04 = 0;
	info->unk0x08 = 0;
	info->unk0x10 = 0;
	info->unk0x1c = 512.0f;
	info->unk0x0c = 6;
	return info;
}

// Unproven: the empty if. The registers show a test there; what it tested and reported was compiled out.
// FUNCTION: ISLAND2 0x0086d47c
void FUN_0086d47c(struct sUnk00401b8e* a)
{
	struct sUnk0044406e* info;

	if (g_unk0x009747d8) {
		info = (struct sUnk0044406e*) FUN_0041c028(sizeof(struct sUnk0044406e), 1, FILE_NAME, 262);
		if (a->unk0x5c) {
		}
		info->unk0x00 = 0;
		info->unk0x04 = 0;
		info->unk0x08 = 0;
		info->unk0x10 = 0;
		info->unk0x1c = 512.0f;
		info->unk0x0c = 6;
		memset(&info->unk0x20, 0, sizeof(info->unk0x20));
		info->unk0x20.unk0x40 = -1.0f;
		a->unk0x5c = info;
	}
}

// FUNCTION: ISLAND2 0x0086d507
void FUN_0086d507(struct sUnk0044406e* a, int b)
{
	struct sUnk0044406e* info = a;

	info->unk0x0c = b;
}

// FUNCTION: ISLAND2 0x0086d51e
int FUN_0086d51e(struct sUnk0044406e* a)
{
	struct sUnk0044406e* info = a;

	return info->unk0x0c;
}

// FUNCTION: ISLAND2 0x0086d532
void FUN_0086d532(struct sUnk0044406e* a, int b)
{
	FUN_0086d507(a, b | 2);
}

// FUNCTION: ISLAND2 0x0086d549
int FUN_0086d549(struct sUnk0044406e* a, int b, int c)
{
	struct sUnk0044406e* ai = a;
	struct sUnk0041abfe* node = ai->unk0x00;
	int state;

	if (node->unk0x00 <= 2)
		return 0;
	switch (c) {
	case 0:
		FUN_0041153b(node->unk0x00, b);
		break;
	case 1:
		state = FUN_00411495(node->unk0x00);
		state &= b;
		FUN_004114b7(node->unk0x00, state);
		break;
	case 2:
		FUN_0041158c(node->unk0x00, b);
		break;
	case 3:
		FUN_004114b7(node->unk0x00, b);
		break;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0086d603
int FUN_0086d603(struct sUnk0044406e* a)
{
	struct sUnk0044406e* ai = a;
	struct sUnk0041abfe* node = ai->unk0x00;

	return FUN_00411495(node->unk0x00);
}

// FUNCTION: ISLAND2 0x0086d629
struct sUnk0041abfe* FUN_0086d629(struct sUnk0044406e* a)
{
	struct sUnk0044406e* info = a;

	return info->unk0x00;
}

// FUNCTION: ISLAND2 0x0086d63c
int FUN_0086d63c(struct sUnk0044406e* a)
{
	struct sUnk0044406e* info = a;

	return info->unk0x10;
}

// FUNCTION: ISLAND2 0x0086d650
void FUN_0086d650(struct sUnk0044406e* a)
{
	struct sUnk0044406e* info = a;

	FUN_0041c050(info);
}

// FUNCTION: ISLAND2 0x0086d66a
void FUN_0086d66a(struct sUnk0041abfe* a)
{
	FUN_0041c050(a);
}

// FUNCTION: ISLAND2 0x0086d67b
void FUN_0086d67b(struct sUnk00401b8e* a, int b)
{
	int i;
	struct sUnk0044406e* ai;
	struct sUnk0041abfe* node;
	struct sUnk0041abfe* next;

	for (i = 0; i < b; i++, a++) {
		ai = a->unk0x5c;
		if (!ai)
			continue;
		node = ai->unk0x00;
		while (node) {
			next = node->unk0x10;
			if (node->unk0x04->unk0x08)
				node->unk0x04->unk0x08(a, node);
			else
				FUN_0086d66a(node);
			node = next;
		}
		FUN_0086d650(a->unk0x5c);
	}
	g_unk0x009747d8 = -1;
}

// FUNCTION: ISLAND2 0x0086d724
void FUN_0086d724()
{
	unsigned int i;
	struct sUnk0044406e* ai;
	struct sUnk0041abfe* node;
	struct sUnk0041abfe* next;

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		ai = g_unk0x00975e44[i].unk0x5c;
		if (!ai)
			continue;
		node = ai->unk0x00;
		while (node) {
			next = node->unk0x10;
			if (node->unk0x04->unk0x08)
				node->unk0x04->unk0x08(&g_unk0x00975e44[i], node);
			else
				FUN_0086d66a(node);
			node = next;
		}
		FUN_0086d650(g_unk0x00975e44[i].unk0x5c);
		g_unk0x00975e44[i].unk0x5c = 0;
	}
	g_unk0x009747d8 = -1;
}

// FUNCTION: ISLAND2 0x0086d7fd
int FUN_0086d7fd()
{
	int zone = FUN_00411495(89);

	if (zone == FUN_00404b87() && FUN_00404a40()) {
		FUN_00404b52();
		if (zone != FUN_00404b87())
			return 6;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0086d840
void FUN_0086d840()
{
	int total;

	total = FUN_00411495(24);
	total += FUN_00411495(59);
	total += FUN_00411495(47);
	FUN_004114b7(45, total);
	total += FUN_00411495(175);
	FUN_004114b7(206, total);
	if (total > 35000)
		FUN_004114b7(144, 3);
	else if (total > 30000)
		FUN_004114b7(144, 2);
	else if (total > 0)
		FUN_004114b7(144, 1);
	else
		FUN_004114b7(144, 0);
	total = FUN_00411495(75);
	total += FUN_00411495(200);
	total += FUN_00411495(20);
	total += FUN_00411495(30);
	total += FUN_00411495(56);
	total += FUN_00411495(39);
	total += FUN_00411495(135);
	total += FUN_00411495(74);
	FUN_004114b7(160, total);
	total += FUN_00411495(202);
	FUN_004114b7(23, total);
	if (total > 70000)
		FUN_004114b7(185, 3);
	else if (total > 60000)
		FUN_004114b7(185, 2);
	else if (total > 0)
		FUN_004114b7(185, 1);
	else
		FUN_004114b7(185, 0);
	total = FUN_00411495(44);
	total += FUN_00411495(41);
	total += FUN_00411495(218);
	total += FUN_00411495(150);
	FUN_004114b7(156, total);
	total += FUN_00411495(199);
	FUN_004114b7(37, total);
	if (total > 42000)
		FUN_004114b7(143, 3);
	else if (total > 35000)
		FUN_004114b7(143, 2);
	else if (total > 0)
		FUN_004114b7(143, 1);
	else
		FUN_004114b7(143, 0);
	total = FUN_00411495(32);
	total += FUN_00411495(155);
	total += FUN_00411495(170);
	total += FUN_00411495(192);
	FUN_004114b7(184, total);
	total += FUN_00411495(166);
	FUN_004114b7(18, total);
	if (total > 55000)
		FUN_004114b7(73, 3);
	else if (total > 47000)
		FUN_004114b7(73, 2);
	else if (total > 0)
		FUN_004114b7(73, 1);
	else
		FUN_004114b7(73, 0);
}

// FUNCTION: ISLAND2 0x0086dbcb
int FUN_0086dbcb()
{
	int zone = FUN_00411495(89);
	int newZone;

	if (g_unk0x05de1c8c) {
		g_unk0x05de1c90++;
		if (g_unk0x05de1c90 > 150) {
			g_unk0x05de1c90 = 0;
			do {
				FUN_00404b52();
				newZone = FUN_00404b87();
			} while (zone == newZone);
			return 1;
		}
	}
	return 0;
}
