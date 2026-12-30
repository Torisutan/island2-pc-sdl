#include <string.h>
#include <windows.h>

#include "MSFMV.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGPauseM.h"
#include "unk00401a20.h"
#include "unk00404210.h"
#include "unk00404d20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00424c90.h"
#include "unk008764c0.h"

#include "Common/Z03PPH/c_hdrs/PeppComp.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z03PPH\\c_src\\PeppComp.c"

struct sUnk0041af55 g_unk0x008dab30 = {FUN_005b7d89, FUN_005b7dc1, FUN_005b7fb8, FUN_005b7e5e, FUN_005b7ebc, FUN_005b7e97};
struct sUnk0086ce26* g_unk0x05d4d37c;
int g_unk0x05d4d380;
int g_unk0x05d4d384;
int g_unk0x05d4d424;
struct sUnk00421226* g_unk0x05d4d430;
struct sUnk00421226* g_unk0x05de1c80;

// FUNCTION: ISLAND2 0x005b79e0
int FUN_005b79e0()
{
	int res = 0;
	int option = 3;
	intptr_t item;
	char zone;
	char data1;
	char data2;
	char page;
	char mode;
	int choice;
	int index;

	FUN_008764c0(&option);
	g_unk0x05d4d380 = 1;
	item = FUN_00411495(77);
	page = item & 0x7f;
	mode = (item >> 7) & 1;
	zone = (item >> 8) & 0xff;
	data2 = (item >> 16) & 0xff;
	data1 = (item >> 24) & 0xff;
	item &= ~0x80;
	FUN_004114b7(77, item);
	FUN_004114b7(163, data1);
	if (mode) {
		g_unk0x05d4d37c->unk0x00 = page;
		g_unk0x05d4d37c->unk0x04 = zone;
		g_unk0x05d4d37c->unk0x08 = 1;
		g_unk0x05d4d37c->unk0x24[0].unk0x00 = 21;
		g_unk0x05d4d37c->unk0x24[0].unk0x04 = 1;
		g_unk0x05d4d37c->unk0x18 = data2;
		g_unk0x05d4d37c->unk0x0c = 0;
		g_unk0x05d4d37c->unk0x14 = 0;
		g_unk0x05d4d37c->unk0x20 = -1;
		g_unk0x05d4d37c->unk0x1c = 0;
		FUN_004114b7(11, 0);
		return 0;
	}
	if (g_unk0x05d4d37c->unk0x1c == -1) {
		g_unk0x05d4d37c->unk0x00 = 21;
		g_unk0x05d4d37c->unk0x04 = 1;
		g_unk0x05d4d37c->unk0x08 = 0;
		g_unk0x05d4d37c->unk0x0c = 0;
		g_unk0x05d4d37c->unk0x14 = 0;
		g_unk0x05d4d37c->unk0x20 = -1;
		g_unk0x05d4d37c->unk0x1c = 0;
		FUN_004114b7(11, 0);
		return 0;
	}
	choice = FUN_004187d5(g_unk0x05d4d37c, &item, &index, 3);
	res = FUN_0086c665(choice, item, index, 0);
	switch (choice) {
	case 2:
		if (index == -1)
			res = 1;
		break;
	case 4:
		if (item == 18)
			g_unk0x05d4d384 = 1;
		else if (item == 19)
			g_unk0x05d4d384 = 2;
		break;
	}
	if (res) {
		g_unk0x05d4d380 = 0;
		g_unk0x05d4d37c->unk0x1c = -1;
	}
	return res;
}

// Shows the film that was chosen.
// FUNCTION: ISLAND2 0x005b7c4b
void FUN_005b7c4b()
{
	if (!g_unk0x05d4d384)
		return;
	g_unk0x00975d28 = 1;
	FUN_00404f49(1);
	FUN_0041dce3();
	ShowCursor(FALSE);
	if (g_unk0x05d4d384 == 1)
		FUN_0081c670("_data\\FMV\\LegoIntro.mpg");
	else if (g_unk0x05d4d384 == 2)
		FUN_0081c670("_data\\FMV\\LegoOutro.mpg");
	ShowCursor(TRUE);
	FUN_0041dcd4();
	FUN_00404f49(0);
	g_unk0x00975d28 = 0;
	g_unk0x05d4d384 = 0;
}

// FUNCTION: ISLAND2 0x005b7cf3
int FUN_005b7cf3(int a)
{
	int value = FUN_00411495(77);
	char flag = (value >> 7) & 1;
	char last;

	FUN_00418c3a(g_unk0x05d4d37c);
	if (!a || flag) {
		FUN_004114b7(94, 4);
		return 1;
	}
	last = FUN_00411495(163);
	FUN_004114b7(77, last << 24);
	return 0;
}

// FUNCTION: ISLAND2 0x005b7d89
int FUN_005b7d89(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk005b7d89* pThis = (struct sUnk005b7d89*) b;

	a->unk0x0c.x = -6.52f;
	a->unk0x0c.y = 0.96f;
	a->unk0x0c.z = -6.704f;
	return 1;
}

// FUNCTION: ISLAND2 0x005b7dc1
int FUN_005b7dc1(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005b7d89* pThis = (struct sUnk005b7d89*) b;
	struct Matrix4 camMatrix;

	g_unk0x009ccb18.unk0x00.x = -8.4f;
	g_unk0x009ccb18.unk0x00.y = 4.88f;
	g_unk0x009ccb18.unk0x00.z = -6.704f;
	g_unk0x009ccb18.unk0x0c.x = -10.92f;
	g_unk0x009ccb18.unk0x0c.y = 4.88f;
	g_unk0x009ccb18.unk0x0c.z = -6.704f;
	g_unk0x009ccb18.unk0x18.x = g_unk0x009ccb18.unk0x18.z = 0.0f;
	g_unk0x009ccb18.unk0x18.y = 1.0f;
	FUN_00424c9c(&camMatrix, &g_unk0x009ccb18);
	return 1;
}

// FUNCTION: ISLAND2 0x005b7e5e
int FUN_005b7e5e(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk005b7d89* pThis = (struct sUnk005b7d89*) b;

	if (FUN_005b79e0())
		FUN_004114b7(94, 1);
	return 1;
}

// FUNCTION: ISLAND2 0x005b7e97
int FUN_005b7e97(struct sUnk0041abfe* a, void** b)
{
	struct sUnk005b7d89* pThis = (struct sUnk005b7d89*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x005b7ebc
int FUN_005b7ebc(struct sUnk0041abfe* a, void* b)
{
	struct sUnk005b7d89* pThis = (struct sUnk005b7d89*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x005b7ef5
struct sUnk0041abfe* FUN_005b7ef5(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk005b7d89* pThis;

	if (!c) {
		pThis = (struct sUnk005b7d89*) FUN_0041c028(sizeof(struct sUnk005b7d89), 1, FILE_NAME, 577);
		pThis->unk0x00.unk0x04 = &g_unk0x008dab30;
	}
	else
		pThis = (struct sUnk005b7d89*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	g_unk0x05de1c80 = FUN_00421226("_data/sounds/DirectMusic/levels");
	g_unk0x05d4d430 = FUN_00421226("_data/messages/FE/English/FRONTEND.str");
	g_unk0x05d4d37c = &g_unk0x00974450;
	g_unk0x05d4d37c->unk0x1c = -1;
	g_unk0x05d4d424 = g_unk0x05d4d37c->unk0x6c;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x005b7fb8
int FUN_005b7fb8(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk005b7d89* pThis = (struct sUnk005b7d89*) b;

	FUN_004216f7(g_unk0x05de1c80);
	FUN_0041c050(b);
	return 1;
}
