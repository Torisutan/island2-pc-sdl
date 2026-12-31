#include "Common/Z01BPK/c_hdrs/AGobs.h"
#include "Common/Z01BPK/c_hdrs/GameLoop.h"
#include "Common/Z01BPK/c_hdrs/Init.h"
#include "Common/Z01BPK/c_hdrs/PepSwitc.h"
#include "Common/Z01BPK/c_hdrs/skate.h"
#include "Common/Z01BPK/c_hdrs/Walk.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "DrawHUD.h"
#include "GSMS_TXT.h"
#include "Manager.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "seabed.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00421f40.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z01BPK\\c_src\\Init.c"

int g_unk0x05d50dd4;
int g_unk0x05d50dd8;
int g_unk0x05d50ddc;
int g_unk0x05d50de0;
int g_unk0x05d50de4;
int g_unk0x05d50de8;
int g_unk0x05d50dec;
int g_unk0x05d50df0;
int g_unk0x05d50df4;
int g_unk0x05d50df8;
int g_unk0x05d50e00;
int g_unk0x05d50e08;
int g_unk0x05d50e10;
int g_unk0x05d50e14;
int g_unk0x05d50e18;
int g_unk0x05d50e1c;
int g_unk0x05d50e24;
int g_unk0x05d50e28;
int g_unk0x05d50e2c;
int g_unk0x05d50e30;
int g_unk0x05d50e34;
int g_unk0x05d50e38;
int g_unk0x05d50e3c;
int g_unk0x05d50e40;
int g_unk0x05d50e44;
int g_unk0x05d50e48;
int g_unk0x05d50e4c;
int g_unk0x05d50e50;
int g_unk0x05d50e54;
int g_unk0x05d50e58;
int g_unk0x05d50e5c;
int g_unk0x05d50e60;
int g_unk0x05d50e64;
int g_unk0x05d50e68;
int g_unk0x05d50e70;
int g_unk0x05d50e74;
int g_unk0x05d50e78;
int g_unk0x05d50e7c;
int g_unk0x05d50e80;
unsigned char g_unk0x05d50ed8;

// FUNCTION: ISLAND2 0x007e7710
void FUN_007e7710()
{
	FUN_0041dcc5();
	FUN_00417c0c(30);
	g_unk0x05d50e14 = FUN_00429fb0(148);
	g_unk0x05d50e7c = FUN_00429fb0(149);
	g_unk0x05d50df4 = FUN_00429fb0(300);
	g_unk0x05d50e64 = FUN_00429fb0(151);
	g_unk0x05d50e5c = FUN_00429fb0(152);
	g_unk0x05d50e68 = FUN_00429fb0(153);
	g_unk0x05d50e58 = FUN_00429fb0(154);
	g_unk0x05d50de4 = FUN_00429fb0(160);
	g_unk0x05d50e2c = FUN_00429fb0(424);
	g_unk0x05d50e28 = FUN_00429fb0(425);
	g_unk0x05d50dd8 = FUN_00429fb0(426);
	g_unk0x05d50e60 = FUN_00429fb0(427);
	g_unk0x05d50e78 = FUN_00429fb0(428);
	g_unk0x05d50e00 = FUN_00429fb0(429);
	g_unk0x05d50e24 = FUN_00429fb0(430);
	g_unk0x05d50e08 = FUN_0042a180(431);
	g_unk0x05d50df0 = FUN_0042a180(432);
	g_unk0x05d50e38 = FUN_0042a180(433);
	g_unk0x05d50de0 = FUN_0042a180(434);
	g_unk0x05d50e34 = FUN_0042a180(435);
	g_unk0x05d50de8 = FUN_0042a180(436);
	g_unk0x05d50e80 = FUN_0042a180(437);
	g_unk0x05d50e18 = FUN_0042a180(438);
	g_unk0x05d50dd4 = FUN_0042a180(439);
	g_unk0x05d50e10 = FUN_0042a180(440);
	g_unk0x05d50e1c = FUN_0042a180(441);
	g_unk0x05d50df8 = FUN_0042a180(442);
	g_unk0x05d50ddc = FUN_0042a180(443);
	g_unk0x05d50e54 = FUN_00429fb0(444);
	g_unk0x05d50dec = FUN_00429fb0(445);
	g_unk0x05d50e74 = FUN_0042a180(446);
	g_unk0x05d50e70 = FUN_0042a180(447);
	g_unk0x05d50e4c = FUN_0042a180(448);
	g_unk0x05d50e50 = FUN_0042a180(449);
	g_unk0x05d50e30 = FUN_0042a180(685);
	g_unk0x05d50e3c = FUN_0042a180(681);
	g_unk0x05d50e40 = FUN_0042a180(682);
	g_unk0x05d50e44 = FUN_0042a180(684);
	g_unk0x05d50e48 = FUN_0042a180(683);
	g_unk0x05d50e6c = 1;
}

// The sounds of the tricks, for the island. Its own list of sounds asks for them in a folder "IsleStunts" that is not there; these are the same ones.
void LoadTrickSounds()
{
	g_unk0x05d50dd8 = FUN_00429fb0(426);
	g_unk0x05d50e60 = FUN_00429fb0(427);
	g_unk0x05d50e78 = FUN_00429fb0(428);
	g_unk0x05d50e00 = FUN_00429fb0(429);
	g_unk0x05d50e24 = FUN_00429fb0(430);
	g_unk0x05d50e08 = FUN_0042a180(431);
	g_unk0x05d50df0 = FUN_0042a180(432);
	g_unk0x05d50de0 = FUN_0042a180(434);
	g_unk0x05d50e34 = FUN_0042a180(435);
	g_unk0x05d50de8 = FUN_0042a180(436);
	g_unk0x05d50e80 = FUN_0042a180(437);
	g_unk0x05d50e18 = FUN_0042a180(438);
	g_unk0x05d50dd4 = FUN_0042a180(439);
	g_unk0x05d50e10 = FUN_0042a180(440);
	g_unk0x05d50df8 = FUN_0042a180(442);
	g_unk0x05d50ddc = FUN_0042a180(443);
}

// FUNCTION: ISLAND2 0x007e79f0
void FUN_007e79f0()
{
	FUN_0041dcc0();
}

// FUNCTION: ISLAND2 0x007e7a01
void FUN_007e7a01(const char* a)
{
	int endTex;
	int* texList;
	int i;
	int startTex;

	startTex = FUN_0042b6c0();
	endTex = 0;
	texList = 0;
	FUN_0042b4d0(a, "Text.opt");
	endTex = FUN_0042b6c0();
	texList = (int*) FUN_0041c028((endTex - startTex) * 4 + 4, 1, FILE_NAME, 197);
	for (i = 0; i < endTex - startTex; i++)
		texList[i] = i - (endTex - startTex);
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = FUN_0042b490(endTex - startTex, texList);
	g_unk0x05d3fde0.unk0x00 = g_unk0x05d3fde0.unk0x3a8.unk0x04;
	g_unk0x05d3fde0.unk0x42c.unk0x04 = g_unk0x05d3fde0.unk0x00;
	FUN_0041c050(texList);
	g_unk0x05d3fde0.unk0x04.unk0x00 = -1;
	g_unk0x05d3fde0.unk0x04.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 1.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
	for (i = 0; i < 12; i++)
		g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[0].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[1].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[2].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[3].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[4].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[5].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[6].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[7].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[8].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[9].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[10].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[11].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = g_unk0x05d3fde0.unk0x42c.unk0x04;
}

// FUNCTION: ISLAND2 0x007e7bf7
void FUN_007e7bf7(const char* a)
{
	g_unk0x05d50dfc = FUN_00421226(a);
}

// Gives the player its behaviours.
// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x007e7c14
void FUN_007e7c14(int a)
{
	int i;
	struct sUnk0041abfe* pNode;

	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[35]);
	FUN_0086d507(g_unk0x00975e44[35].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[35], FUN_007ed641, 0, 0, 94, 0, 0);
	pNode = FUN_0086d182(&g_unk0x00975e44[35], FUN_007edaa3, 0, 1, 94, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[35], FUN_007ecf4d, 0, 2, 94, 4, 4);
	FUN_004114b7(94, 1);
	g_unk0x009749b8 = 27;
	g_unk0x05de1e7c = 36;
	FUN_004232a3(g_unk0x00975e44[36].unk0x08, 0, 0.0f);
	g_unk0x05de1ca0 = 0.0f;
	g_unk0x05de1da4 = -10.0f;
	g_unk0x05d50ec0 = 0.0f;
}

// FUNCTION: ISLAND2 0x007e7d2f
void FUN_007e7d2f()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x007e7d40
void FUN_007e7d40()
{
	FUN_00440fe0(0);
}

// Unused space: 264 bytes, here count and path.
// FUNCTION: ISLAND2 0x007e7d56
void FUN_007e7d56()
{
	int loop;
	int count;
	char path[260];

	FUN_004298a0("GENERICBITS");
	FUN_00429d30(1.0f, 100.0f, 200.0f, 20.0f, 0, 1);
	FUN_007e7710();
	FUN_00445342();
	FUN_007e7a01("_data/Overlays/z36cnt/");
	g_unk0x05d50e20 = FUN_00424886("Data/fonts/main/main");
	FUN_0086c0ce();
	FUN_007e7bf7("_Data/messages/LI/English/bpk.str");
	g_unk0x05d50e0c = FUN_00429eb0("z01bpk");
	FUN_007fbc8f();
	FUN_007e7c14(1);
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[35]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_007edb70();
	FUN_004232a3(g_unk0x00975e44[35].unk0x08, 27, 0.0f);
	loop = 37;
	while (loop <= 54) {
		FUN_004232a3(g_unk0x00975e44[loop].unk0x08, 122, 0.0f);
		FUN_004232a3(g_unk0x00975e44[loop + 1].unk0x08, 123, 0.0f);
		loop += 2;
	}
	FUN_004232a3(g_unk0x00975e44[55].unk0x08, 122, 0.0f);
	g_unk0x00975e44[36].unk0x60 &= ~2;
	g_unk0x00975e44[35].unk0x0c.x = 0.25f;
	g_unk0x00975e44[35].unk0x0c.y = 16.0f;
	g_unk0x00975e44[35].unk0x0c.z = -38.0f;
	g_unk0x00975e44[35].unk0x0c.m[0][0] = 0.998889f;
	g_unk0x00975e44[35].unk0x0c.m[0][1] = -0.00291538f;
	g_unk0x00975e44[35].unk0x0c.m[0][2] = 0.0470468f;
	g_unk0x00975e44[35].unk0x0c.m[1][0] = 0.00256475f;
	g_unk0x00975e44[35].unk0x0c.m[1][1] = 0.999969f;
	g_unk0x00975e44[35].unk0x0c.m[1][2] = 0.00751142f;
	g_unk0x00975e44[35].unk0x0c.m[2][0] = -0.0470672f;
	g_unk0x00975e44[35].unk0x0c.m[2][1] = -0.0073824f;
	g_unk0x00975e44[35].unk0x0c.m[2][2] = 0.998864f;
	g_unk0x009ccb08 = &g_unk0x00975e44[35].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, g_unk0x009ccb10);
	{
		// GLOBAL: ISLAND2 0x00942948
		static struct Vector3 g_unk0x00942948[] = {{0.0f, 12.0f, -16.0f}};
		// GLOBAL: ISLAND2 0x00942958
		static struct Vector3 g_unk0x00942958 = {0.0f, 3.0f, 0.0f};
		struct Matrix4 mView;
		struct Matrix4 matrix;
		int type = g_unk0x009ccb10;
		struct sUnk00424c9c* cam = &g_unk0x009ccb18;
		struct Matrix4* pTarget = g_unk0x009ccb08;

		cam->unk0x18.x = 0.0f;
		cam->unk0x18.y = 1.0f;
		cam->unk0x18.z = 0.0f;
		cam->unk0x0c.x = g_unk0x00942958.x + pTarget->x;
		cam->unk0x0c.y = g_unk0x00942958.y + pTarget->y;
		cam->unk0x0c.z = g_unk0x00942958.z + pTarget->z;
		FUN_004221e4(&matrix, 0.0f, PI, 0.0f, g_unk0x009ccb08->x, g_unk0x009ccb08->y, g_unk0x009ccb08->z);
		FUN_00422772(&cam->unk0x00, &matrix, &g_unk0x00942948[type]);
		FUN_00424c9c(&mView, cam);
	}
	g_unk0x05d50ec8 = 0;
}

// FUNCTION: ISLAND2 0x007e80e7
void FUN_007e80e7()
{
	FUN_0041aa0d(0);
	FUN_007e7d2f();
	FUN_0086cef0();
	FUN_00429f20();
	FUN_0086c163();
	FUN_004216f7(g_unk0x05d50dfc);
	FUN_00424897(g_unk0x05d50e20);
	FUN_00446081();
	FUN_007e79f0();
}

// FUNCTION: ISLAND2 0x007e8138
void FUN_007e8138()
{
	int loop;

	FUN_007edb70();
	g_unk0x009ccb08 = &g_unk0x00975e44[35].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, g_unk0x009ccb10);
	FUN_004232a3(g_unk0x00975e44[35].unk0x08, 27, 0.0f);
	loop = 37;
	while (loop <= 54) {
		FUN_004232a3(g_unk0x00975e44[loop].unk0x08, 122, 0.0f);
		FUN_004232a3(g_unk0x00975e44[loop + 1].unk0x08, 123, 0.0f);
		loop += 2;
	}
	FUN_004232a3(g_unk0x00975e44[55].unk0x08, 122, 0.0f);
	g_unk0x00975e44[36].unk0x60 &= ~2;
	g_unk0x00975e44[35].unk0x0c.x = 0.25f;
	g_unk0x00975e44[35].unk0x0c.y = 16.0f;
	g_unk0x00975e44[35].unk0x0c.z = -38.0f;
	g_unk0x00975e44[35].unk0x0c.m[0][0] = 0.998889f;
	g_unk0x00975e44[35].unk0x0c.m[0][1] = -0.00291538f;
	g_unk0x00975e44[35].unk0x0c.m[0][2] = 0.0470468f;
	g_unk0x00975e44[35].unk0x0c.m[1][0] = 0.00256475f;
	g_unk0x00975e44[35].unk0x0c.m[1][1] = 0.999969f;
	g_unk0x00975e44[35].unk0x0c.m[1][2] = 0.00751142f;
	g_unk0x00975e44[35].unk0x0c.m[2][0] = -0.0470672f;
	g_unk0x00975e44[35].unk0x0c.m[2][1] = -0.0073824f;
	g_unk0x00975e44[35].unk0x0c.m[2][2] = 0.998864f;
	{
		// GLOBAL: ISLAND2 0x00942968
		static struct Vector3 g_unk0x00942968[] = {{0.0f, 12.0f, -16.0f}};
		// GLOBAL: ISLAND2 0x00942978
		static struct Vector3 g_unk0x00942978 = {0.0f, 3.0f, 0.0f};
		struct Matrix4 mView;
		struct Matrix4 matrix;
		int type = g_unk0x009ccb10;
		struct sUnk00424c9c* cam = &g_unk0x009ccb18;
		struct Matrix4* pTarget = g_unk0x009ccb08;

		cam->unk0x18.x = 0.0f;
		cam->unk0x18.y = 1.0f;
		cam->unk0x18.z = 0.0f;
		cam->unk0x0c.x = g_unk0x00942978.x + pTarget->x;
		cam->unk0x0c.y = g_unk0x00942978.y + pTarget->y;
		cam->unk0x0c.z = g_unk0x00942978.z + pTarget->z;
		FUN_004221e4(&matrix, 0.0f, PI, 0.0f, g_unk0x009ccb08->x, g_unk0x009ccb08->y, g_unk0x009ccb08->z);
		FUN_00422772(&cam->unk0x00, &matrix, &g_unk0x00942968[type]);
		FUN_00424c9c(&mView, cam);
	}
	g_unk0x05d50ec0 = 0.0f;
	g_unk0x05d50ecc = 0;
	g_unk0x05d50ed0 = 0;
	g_unk0x05d50ed8 = 0;
	FUN_007e7c14(0);
}
