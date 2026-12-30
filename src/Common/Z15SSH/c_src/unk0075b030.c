#include "Collision.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "SD2d.h"
#include "SDText.h"
#include "SGGen.h"
#include "seabed.h"
#include "unk00401a20.h"
#include "unk0041b4e0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"

#include "Common/Z15SSH/c_hdrs/AGobs.h"
#include "Common/Z15SSH/c_hdrs/Snake.h"
#include "Common/Z15SSH/c_hdrs/Walk.h"
#include "Common/Z15SSH/c_hdrs/unk0075b030.h"
#include "Common/Z15SSH/c_hdrs/unk0075e040.h"

// No assert names this file.

class cUnk860c80* g_unk0x05d508a0;
struct sUnk00421226* g_unk0x05d508a4;
int g_unk0x05d508a8;
int g_unk0x05d508ac;
int g_unk0x05d508b0;
int g_unk0x05d508b4;

// Gives the actors their behaviours, the first time (1) or again (0).
// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x0075b030
void FUN_0075b030(int a)
{
	int i;

	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[22]);
	FUN_0086d182(&g_unk0x00975e44[22], FUN_0075d964, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[4]);
	FUN_0086d182(&g_unk0x00975e44[4], FUN_0075df93, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[5]);
	FUN_0086d182(&g_unk0x00975e44[5], FUN_0075df93, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[6]);
	FUN_0086d182(&g_unk0x00975e44[6], FUN_0075df93, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d507(g_unk0x00975e44[0].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_0086dfb5, 0, 0, 2, 1, 1);
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[1].unk0x04, 0), 1, 1, 20);
	g_unk0x00975e44[11].unk0x60 = 0;
	g_unk0x00975e44[12].unk0x60 = 0;
	g_unk0x00975e44[37].unk0x60 = 0;
}

// FUNCTION: ISLAND2 0x0075b1c6
void FUN_0075b1c6()
{
}

// FUNCTION: ISLAND2 0x0075b1cb
void FUN_0075b1cb()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x0075b1dc
void FUN_0075b1dc()
{
	struct Vector3 pos;

	g_unk0x05d508b4 = 0;
	FUN_00429d30(4.0f, 400.0f, 400.0f, 400.0f, 0xffaaaaff, 1);
	g_unk0x05d508a8 = FUN_00424886("data/fonts/main/bknw");
	g_unk0x05d508a4 = FUN_00421226("_data/messages/AI/English/ssh.str");
	g_unk0x05d3fde0.unk0x00 = FUN_00445fab("_data\\Overlays\\z15ssh\\");
	FUN_004298a0("z15ssh");
	FUN_0077304d();
	FUN_00440fe0(0);
	FUN_00429580(&g_unk0x00975e44[1]);
	COPY_POSITION(pos, &g_unk0x00975e44[22]);
	pos.z -= 20.0f;
	COPY_VECTOR(g_unk0x00975e44[4].unk0x0c, pos);
	pos.z += 5.0f;
	COPY_VECTOR(g_unk0x00975e44[5].unk0x0c, pos);
	pos.z += 3.0f;
	COPY_VECTOR(g_unk0x00975e44[6].unk0x0c, pos);
	g_unk0x00975e44[21].unk0x60 = 0;
	g_unk0x05d508a0 = FUN_00429eb0("z15ssh");
	g_unk0x009ccb18.unk0x00.x = -53.1273f;
	g_unk0x009ccb18.unk0x00.y = 104.152f;
	g_unk0x009ccb18.unk0x00.z = -173.621f;
	g_unk0x009ccb18.unk0x0c.x = -52.5251f;
	g_unk0x009ccb18.unk0x0c.y = 92.1516f;
	g_unk0x009ccb18.unk0x0c.z = -205.62f;
	FUN_0075b030(1);
	FUN_0075e040();
}

// FUNCTION: ISLAND2 0x0075b3d2
void FUN_0075b3d2()
{
	g_unk0x05d508b4 = 0;
	FUN_0075e190();
	FUN_0075b030(0);
}

// FUNCTION: ISLAND2 0x0075b3f7
void FUN_0075b3f7()
{
	FUN_0075b1cb();
	FUN_0086cef0();
	FUN_004216f7(g_unk0x05d508a4);
	g_unk0x05d508a8 = 0;
}
