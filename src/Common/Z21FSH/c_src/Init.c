#include <string.h>

#include "Common/Z21FSH/c_hdrs/AGobs.h"
#include "Common/Z21FSH/c_hdrs/Bertha.h"
#include "Common/Z21FSH/c_hdrs/FSwitch.h"
#include "Common/Z21FSH/c_hdrs/Fisherman.h"
#include "Common/Z21FSH/c_hdrs/Fishing.h"
#include "Common/Z21FSH/c_hdrs/GameLoop.h"
#include "Common/Z21FSH/c_hdrs/Init.h"
#include "Common/Z21FSH/c_hdrs/Shoal.h"
#include "Common/Z21FSH/c_hdrs/Splash.h"
#include "Common/Z21FSH/c_hdrs/rod.h"
#include "Common/Z21FSH/c_hdrs/unk0081b690.h"
#include "Collision.h"
#include "Common/Z02LGI/c_hdrs/Turn2Pep.h"
#include "Load.h"
#include "Pizza.h"
#include "SD2d.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "hOLO.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"
#include "unk00881810.h"
#include "unk008819f0.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\common\\Z21FSH\\c_src\\Init.c"

int g_unk0x009498d8[8] = {12, 13, 14, 15, 16, 17, 20, 21};
int g_unk0x009498f8[3] = {8, 9, 10};
struct Vector3 g_unk0x00949908[10] = {
	{-25.0f, -1.0f, -25.0f},
	{-2.0f, -1.0f, -32.0f},
	{25.0f, -1.0f, 40.0f},
	{28.0f, -1.0f, 10.0f},
	{2.0f, -1.0f, 3.0f},
	{-13.0f, -1.0f, 3.0f},
	{17.0f, -1.0f, -10.0f},
	{9.0f, -1.0f, 17.0f},
	{-6.0f, -1.0f, -16.0f},
	{26.0f, -1.0f, 25.0f}
};
class cUnk860c80* g_unk0x05d50eec;
struct sUnk05d50ef8 g_unk0x05d50ef8[8];
struct Vector3 g_unk0x05d50fe0;
char g_unk0x05d50fec[4];

// Makes the fish.
// FUNCTION: ISLAND2 0x008098a0
void FUN_008098a0(int a)
{
	struct sUnk0080b200B info;
	int i;
	struct sUnk0080bb64B data;

	data.unk0x00 = 15;
	data.unk0x04 = 3;
	data.unk0x10 = g_unk0x00949908;
	data.unk0x0c = 10;
	data.unk0x08 = (struct sUnk00401b8e**) FUN_0041c028(data.unk0x04 * sizeof(struct sUnk00401b8e*), 1, FILE_NAME, 96);
	for (i = 0; i < data.unk0x04; i++)
		data.unk0x08[i] = &g_unk0x00975e44[g_unk0x009498f8[i]];
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_0080bb64, &data, 0, 2, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_0080b5d1, 0, 1, 2, 1, 1);
	info.unk0x08 = g_unk0x00949908;
	info.unk0x04 = 10;
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_0080b200, &info, 0, 2, 1, 1);
	FUN_0041c050(data.unk0x08);
}

// Gives the actors their behaviours, the first time (1) or again (0), and finds the places to fish.
// Unproven: the union. The code shows one buffer of 48 bytes for the data of two behaviours, but not how it was declared.
// FUNCTION: ISLAND2 0x00809a1c
void FUN_00809a1c(int a)
{
	float bottom;
	union {
		struct sUnk0087d84eB figure;
		struct sUnk004ca5c9 turn;
	} actor;
	struct Vector3 dir;
	struct sUnk0080e98aB src;
	struct Vector3 delta;
	int j;
	struct sUnk008763db info;
	struct Vector3 local;
	struct Vector3 upVec;
	unsigned int loop = 0;

	upVec.x = 0.0f;
	upVec.y = 1.0f;
	upVec.z = 0.0f;
	FUN_0086d406(a);
	FUN_004114b7(94, 1);
	g_unk0x05de1e7c = -1;
	FUN_004114b7(180, 0);
	FUN_0086d47c(&g_unk0x00975e44[5]);
	FUN_0086d507(g_unk0x00975e44[5].unk0x5c, 134);
	memset(&info, 0, sizeof(info));
	info.unk0x00 = 14;
	info.unk0x04.y = -0.5f;
	FUN_004114b7(180, 1);
	FUN_0086d182(&g_unk0x00975e44[5], FUN_008763db, &info, 0, 180, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[5], FUN_0080f80c, 0, 1, 2, 1, 1);
	g_unk0x00975e44[5].unk0x60 |= 0x10;
	FUN_0086d47c(&g_unk0x00975e44[7]);
	j = 0;
	FUN_0086d507(g_unk0x00975e44[7].unk0x5c, 19);
	memset(&actor.figure, 0, sizeof(actor.figure));
	actor.figure.unk0x28 = 0;
	actor.figure.unk0x04 = 2.0f;
	actor.figure.unk0x08 = 3.0f;
	actor.figure.unk0x0c = 1;
	actor.figure.unk0x10 = 58;
	actor.figure.unk0x14 = -1;
	actor.figure.unk0x18 = 0;
	actor.figure.unk0x20 = -1;
	actor.figure.unk0x24 = 0.0f;
	actor.figure.unk0x2c = 1;
	actor.figure.unk0x2a = 252;
	FUN_0086d182(&g_unk0x00975e44[7], FUN_0087d84e, &actor.figure, j++, 250, 0, 0);
	memset(&actor.turn, 0, sizeof(actor.turn));
	actor.turn.unk0x00 = 79;
	actor.turn.unk0x04 = 58;
	actor.turn.unk0x08 = 1;
	actor.turn.unk0x10 = &g_unk0x00975e44[6];
	FUN_0086d182(&g_unk0x00975e44[7], FUN_004ca5c9, &actor.turn, j++, 250, 0x100, 0x100);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_0080eead, 0, j++, 250, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[6]);
	FUN_0086d507(g_unk0x00975e44[6].unk0x5c, 19);
	FUN_0086d507(g_unk0x00975e44[6].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[6], FUN_0080ad16, 0, 0, 2, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[6], FUN_00873d10, 0, 1, 251, 1, 1);
	src.unk0x00 = &g_unk0x00975e44[79];
	FUN_0086d182(&g_unk0x00975e44[6], FUN_0080e98a, &src, 2, 251, 2, 2);
	g_unk0x009ccb08 = &g_unk0x00975e44[6].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	g_unk0x05de1da4 = -10.0f;
	for (loop = 0; loop < 8; loop++) {
		g_unk0x05d50ef8[loop].unk0x00 = g_unk0x009498d8[loop];
		COPY_POSITION(g_unk0x05d50ef8[loop].unk0x04, &g_unk0x00975e44[g_unk0x009498d8[loop]]);
		g_unk0x05d50ef8[loop].unk0x10.x = g_unk0x05d50fe0.x - g_unk0x05d50ef8[loop].unk0x04.x;
		g_unk0x05d50ef8[loop].unk0x10.y = g_unk0x05d50fe0.y - g_unk0x05d50ef8[loop].unk0x04.y;
		g_unk0x05d50ef8[loop].unk0x10.z = g_unk0x05d50fe0.z - g_unk0x05d50ef8[loop].unk0x04.z;
		FUN_00881810(&g_unk0x05d50ef8[loop].unk0x10);
		delta.x = g_unk0x05d50ef8[loop].unk0x10.x * 4.0f;
		delta.y = g_unk0x05d50ef8[loop].unk0x10.y * 4.0f;
		delta.z = g_unk0x05d50ef8[loop].unk0x10.z * 4.0f;
		g_unk0x05d50ef8[loop].unk0x04.x += delta.x;
		g_unk0x05d50ef8[loop].unk0x04.y += delta.y;
		g_unk0x05d50ef8[loop].unk0x04.z += delta.z;
		dir.x = upVec.z * g_unk0x05d50ef8[loop].unk0x10.y - upVec.y * g_unk0x05d50ef8[loop].unk0x10.z;
		dir.y = upVec.x * g_unk0x05d50ef8[loop].unk0x10.z - upVec.z * g_unk0x05d50ef8[loop].unk0x10.x;
		dir.z = upVec.y * g_unk0x05d50ef8[loop].unk0x10.x - upVec.x * g_unk0x05d50ef8[loop].unk0x10.y;
		dir.x *= 4.0f;
		dir.y *= 4.0f;
		dir.z *= 4.0f;
		g_unk0x05d50ef8[loop].unk0x04.x += dir.x;
		g_unk0x05d50ef8[loop].unk0x04.y += dir.y;
		g_unk0x05d50ef8[loop].unk0x04.z += dir.z;
	}
	FUN_008098a0(a);
	FUN_00429580(&g_unk0x00975e44[4]);
	bottom = FUN_00881a12(&g_unk0x00975e44[6].unk0x0c.position, 8.0f);
	if (bottom > -1e38f)
		g_unk0x00975e44[6].unk0x0c.y = bottom;
	local.x = 52.7f;
	local.y = 3.66f;
	local.z = -37.42f;
	COPY_VECTOR(g_unk0x00975e44[7].unk0x0c, local);
	FUN_00429720(&g_unk0x00975e44[30], 8.0f, 12.0f, 2.0f);
	if (a && FUN_00411495(88) == 42) {
		FUN_004410dc(0);
		FUN_004114b7(252, 1);
	}
}

// FUNCTION: ISLAND2 0x0080a142
void FUN_0080a142()
{
	FUN_0086d724();
}

// Loads the scenes with the messages of the zone.
// FUNCTION: ISLAND2 0x0080a153
void FUN_0080a153()
{
	int state = FUN_00411495(88);

	FUN_00440fe0(2);
	FUN_00441036("z21fsh", "ai");
	FUN_00441067(0, "ADV04", "ADV04");
	FUN_00441067(1, "ADV11", "ADV11");
}

// FUNCTION: ISLAND2 0x0080a1bd
void FUN_0080a1bd()
{
	FUN_00429d30(4.0f, 100.0f, 800.0f, 500.0f, 0xffff, 0);
	FUN_0081b690("_data\\Overlays\\Z21FSH\\");
	FUN_00884370(1, "_Data\\z21FSH\\Waypoints\\W_PATH");
	g_unk0x05d50ef0 = FUN_00424886("data/fonts/main/bknw");
	g_unk0x05d50fd8 = FUN_00421226("_data/messages/AI/English/fsh.str");
	FUN_0087b720("_data/messages/AI/English/fsh.str");
	FUN_0087dc90("_data/messages/AI/English/fshhol.str");
	FUN_008175a8();
	FUN_004298a0("z21fsh");
	g_unk0x05d50ee8 = FUN_00429eb0("Z21FSH");
	g_unk0x05d50eec = FUN_00429eb0("Z21Jaws");
	FUN_0080a153();
	FUN_00809a1c(1);
	g_unk0x00975e44[81].unk0x60 = 32;
	g_unk0x00975e44[79].unk0x60 &= ~2;
	FUN_0042b150(&g_unk0x00975e44[22], 255, 2);
	FUN_0042b150(&g_unk0x00975e44[80], 255, 2);
	FUN_0042b150(&g_unk0x00975e44[11], 255, 2);
	g_unk0x00975e44[11].unk0x60 &= ~2;
	FUN_00429e30("Fishing", g_unk0x05d50fec);
	FUN_00429580(&g_unk0x00975e44[4]);
}

// FUNCTION: ISLAND2 0x0080a34a
void FUN_0080a34a()
{
	FUN_0080f900();
	g_unk0x00975e44[11].unk0x60 &= ~2;
	FUN_00809a1c(0);
	FUN_0081b690(0);
}

// FUNCTION: ISLAND2 0x0080a38b
void FUN_0080a38b()
{
	FUN_004216f7(g_unk0x05d50fd8);
	FUN_0080a142();
	FUN_0086cef0();
	FUN_00429ea0();
	FUN_0087b736();
	FUN_0087dca6();
}
