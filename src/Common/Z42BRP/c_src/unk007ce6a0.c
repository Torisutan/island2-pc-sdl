#include <stdio.h>

#include "Common/Z42BRP/c_hdrs/AGobs.h"
#include "Common/Z42BRP/c_hdrs/bottop.h"
#include "Common/Z42BRP/c_hdrs/brickst.h"
#include "Common/Z42BRP/c_hdrs/GameLoop.h"
#include "Common/Z42BRP/c_hdrs/pepbrp.h"
#include "Common/Z42BRP/c_hdrs/peptop.h"
#include "Common/Z42BRP/c_hdrs/unk007ce6a0.h"
#include "Common/Z42BRP/c_hdrs/unk007e62f0.h"
#include "Common/Z42BRP/c_hdrs/zonebrp.h"
#include "Common/Z42BRP/c_hdrs/zonetop.h"
#include "Load.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk004296d0.h"
#include "unk00440fe0.h"

int g_unk0x05d50c54;
class cUnk860c80* g_unk0x05d50c58;
int g_unk0x05d50c5c[6];
int g_unk0x05d50c74;
int g_unk0x05d50c78;
int g_unk0x05d50c7c;
int g_unk0x05d50c80;
int g_unk0x05d50c84;
int g_unk0x05d50c88;
int g_unk0x05d50c8c;
int g_unk0x05d50c90;
int g_unk0x05d50c94;
int g_unk0x05d50c98;
int g_unk0x05d50c9c[3];
int g_unk0x05d50ca8[8];
int g_unk0x05d50cc8;
int g_unk0x05d50ccc;
int g_unk0x05d50cd0;
int g_unk0x05d50cd4;
int g_unk0x05d50cd8;
int g_unk0x05d50cdc;
struct sUnk00421226* g_unk0x05d50ce0;
int g_unk0x05d50ce4;
int g_unk0x05d50ce8;
int g_unk0x05d50cec;
int g_unk0x05d50cf0;
int g_unk0x05d50cf4;
int g_unk0x05d50cf8;
int g_unk0x05d50cfc;
struct sUnk00421226* g_unk0x05d50d00;
int g_unk0x05d50d04;
int g_unk0x05d50d08;
int g_unk0x05d50d0c;
int g_unk0x05d50d10;
int g_unk0x05d50d14;
int g_unk0x05d50d18;
int g_unk0x05d50d1c;
int g_unk0x05d50d20;
int g_unk0x05d50d24;

// FUNCTION: ISLAND2 0x007ce6a0
void FUN_007ce6a0()
{
	FUN_0041dcc5();
	FUN_00417c0c(57);
	g_unk0x05d50c7c = FUN_0042a180(569);
	g_unk0x05d50c78 = FUN_0042a180(570);
	g_unk0x05d50cd8 = FUN_0042a180(571);
	g_unk0x05d50c88 = FUN_0042a180(572);
	g_unk0x05d50ce4 = FUN_0042a180(573);
	g_unk0x05d50c84 = FUN_0042a180(574);
	g_unk0x05d50c98 = FUN_0042a180(575);
	g_unk0x05d50c9c[0] = FUN_00429fb0(576);
	g_unk0x05d50c9c[1] = FUN_00429fb0(577);
	g_unk0x05d50c9c[2] = FUN_00429fb0(578);
	g_unk0x05d50cdc = FUN_00429fb0(581);
	g_unk0x05d50c94 = FUN_00429fb0(587);
	g_unk0x05d50c74 = FUN_00429fb0(584);
	g_unk0x05d50c5c[0] = FUN_00429fb0(585);
	g_unk0x05d50c5c[1] = FUN_00429fb0(585);
	g_unk0x05d50c5c[2] = FUN_00429fb0(585);
	g_unk0x05d50c5c[3] = FUN_00429fb0(585);
	g_unk0x05d50c5c[4] = FUN_00429fb0(585);
	g_unk0x05d50c5c[5] = FUN_00429fb0(585);
	g_unk0x05d50cc8 = FUN_00429fb0(586);
	g_unk0x05d50ccc = FUN_00429fb0(586);
	g_unk0x05d50cd0 = FUN_00429fb0(586);
	g_unk0x05d50cd4 = FUN_00429fb0(586);
	g_unk0x05d50d24 = FUN_00429fb0(588);
	g_unk0x05d50d14 = FUN_0042a180(557);
	g_unk0x05d50d18 = FUN_0042a180(560);
	g_unk0x05d50d1c = FUN_0042a180(558);
	g_unk0x05d50d20 = FUN_0042a180(559);
	g_unk0x05d50d04 = FUN_0042a180(561);
	g_unk0x05d50d08 = FUN_0042a180(564);
	g_unk0x05d50d0c = FUN_0042a180(563);
	g_unk0x05d50d10 = FUN_0042a180(562);
	g_unk0x05d50cf0 = FUN_0042a180(568);
	g_unk0x05d50cf4 = FUN_0042a180(566);
	g_unk0x05d50cf8 = FUN_0042a180(565);
	g_unk0x05d50cfc = FUN_0042a180(567);
	g_unk0x05d50ce8 = FUN_00429fb0(579);
	g_unk0x05d50cec = FUN_00429fb0(580);
	g_unk0x05d50ca8[0] = FUN_00429fb0(582);
	g_unk0x05d50ca8[1] = FUN_00429fb0(583);
	g_unk0x05d50ca8[2] = FUN_00429fb0(582);
	g_unk0x05d50ca8[3] = FUN_00429fb0(583);
	g_unk0x05d50ca8[4] = FUN_00429fb0(582);
	g_unk0x05d50ca8[5] = FUN_00429fb0(583);
	g_unk0x05d50ca8[6] = FUN_00429fb0(582);
	g_unk0x05d50ca8[7] = FUN_00429fb0(583);
	g_unk0x05d50c54 = FUN_00429fb0(898);
	g_unk0x05d50c80 = FUN_00429fb0(897);
	g_unk0x05d50c8c = g_unk0x05d50c54;
	g_unk0x05d50c90 = g_unk0x05d50c80;
}

// FUNCTION: ISLAND2 0x007cea31
void FUN_007cea31()
{
	FUN_0041dcc0();
}

// FUNCTION: ISLAND2 0x007cea42
void FUN_007cea42()
{
	FUN_00440fe0(1);
	FUN_00441036("z42brp", "og");
	FUN_00441067(0, "BRP01", "ogl02");
}

// FUNCTION: ISLAND2 0x007cea7e
void FUN_007cea7e(int a)
{
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[90]);
	FUN_0086d47c(&g_unk0x00975e44[14]);
	FUN_0086d47c(&g_unk0x00975e44[92]);
	FUN_0086d47c(&g_unk0x00975e44[93]);
	FUN_0086d47c(&g_unk0x00975e44[94]);
	FUN_0086d47c(&g_unk0x00975e44[95]);
	FUN_0086d47c(&g_unk0x00975e44[91]);
	FUN_00429d30(4.0f, 1500.0f, 1500.0f, 600.0f, 0, 0);
	FUN_0086d507(g_unk0x00975e44[90].unk0x5c, 19);
	FUN_0086d507(g_unk0x00975e44[14].unk0x5c, 19);
	FUN_0086d507(g_unk0x00975e44[92].unk0x5c, 19);
	FUN_0086d507(g_unk0x00975e44[93].unk0x5c, 19);
	FUN_0086d507(g_unk0x00975e44[94].unk0x5c, 19);
	FUN_0086d507(g_unk0x00975e44[95].unk0x5c, 19);
	FUN_0086d507(g_unk0x00975e44[91].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[91], FUN_007d4c7a, 0, 0, 250, 32767, 2);
	FUN_0086d182(&g_unk0x00975e44[90], FUN_007d1a38, 0, 0, 250, 32767, 1);
	FUN_0086d182(&g_unk0x00975e44[90], FUN_007cffea, 0, 1, 250, 32767, 2);
	FUN_0086d182(&g_unk0x00975e44[14], FUN_007d4046, 0, 0, 250, 32767, 1);
	FUN_0086d182(&g_unk0x00975e44[14], FUN_007d2ea8, 0, 1, 250, 32767, 2);
	FUN_004114b7(250, 1);
	FUN_004232a3(g_unk0x00975e44[90].unk0x08, 1, 0.0f);
	FUN_0086d182(&g_unk0x00975e44[92], FUN_007d2532, 0, 0, 250, 32767, 2);
	FUN_0086d182(&g_unk0x00975e44[93], FUN_007d2532, 0, 0, 250, 32767, 2);
	FUN_0086d182(&g_unk0x00975e44[94], FUN_007d2532, 0, 0, 250, 32767, 2);
	FUN_0086d182(&g_unk0x00975e44[95], FUN_007d2532, 0, 0, 250, 32767, 2);
	g_unk0x00975e44[87].unk0x60 |= 0x10;
	g_unk0x009ccb08 = &g_unk0x00975e44[90].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
}

// FUNCTION: ISLAND2 0x007cedc2
void FUN_007cedc2()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x007cedd3
void FUN_007cedd3()
{
	struct Vector3 dir2;
	struct Vector3 dir1;
	struct Vector3 col3;
	struct Vector3 col2;
	struct Vector3 col1;
	struct Vector3 light3;

	dir1.x = 0.0f;
	dir1.y = 0.5f;
	dir1.z = -0.3f;
	dir2.x = 0.0f;
	dir2.y = -1.0f;
	dir2.z = 0.0f;
	light3.x = 0.0f;
	light3.y = 0.5f;
	light3.z = 0.3f;
	col1.x = 0.0f;
	col1.y = 0.0f;
	col1.z = 1.0f;
	col2.x = 1.0f;
	col2.y = 0.5f;
	col2.z = 0.3f;
	col3.x = 0.45f;
	col3.y = 0.25f;
	col3.z = 1.0f;
	g_unk0x05d50c58 = FUN_00429eb0("Z42BRP");
	FUN_00429d30(4.0f, 400.0f, 400.0f, 350.0f, 0, 1);
	FUN_007ce6a0();
	FUN_007e62f0();
	FUN_007df1c0();
	FUN_00884370(1, "_Data/z42brp/waypoints/W_PATH");
	FUN_00884370(2, "_Data/z42brp/waypoints/W_CSM");
	FUN_007cea42();
	FUN_004298a0("z42brp");
	FUN_007cea7e(1);
	g_unk0x05d50c4c = FUN_00424886("data/fonts/main/main");
	g_unk0x05d50d00 = FUN_00421226("_Data/messages/OG/English/brp.str");
	g_unk0x05d50ce0 = FUN_00421226("_Data/messages/OG/English/brp2.str");
	if (!g_unk0x05d50d00)
		printf("Failed to load BRP Game text\n");
	if (!g_unk0x05d50ce0)
		printf("Failed to load BRP Game text\n");
	FUN_00420a5b();
}

// FUNCTION: ISLAND2 0x007cef58
void FUN_007cef58()
{
	FUN_007d5220();
	FUN_007cea7e(0);
}

// FUNCTION: ISLAND2 0x007cef73
void FUN_007cef73()
{
	FUN_007cedc2();
	FUN_0086cef0();
	FUN_00424897(g_unk0x05d50c4c);
	FUN_007cea31();
}
