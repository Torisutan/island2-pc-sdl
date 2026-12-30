#include <string.h>

#include "Collision.h"
#include "Common/Z28HAT/c_hdrs/AGobs.h"
#include "Common/Z28HAT/c_hdrs/Balloon.h"
#include "Common/Z28HAT/c_hdrs/Bronty.h"
#include "Common/Z28HAT/c_hdrs/Dino.h"
#include "Common/Z28HAT/c_hdrs/DinoBaby.h"
#include "Common/Z28HAT/c_hdrs/Fireball.h"
#include "Common/Z28HAT/c_hdrs/flying.h"
#include "Common/Z28HAT/c_hdrs/GameLoop.h"
#include "Common/Z28HAT/c_hdrs/MrHates.h"
#include "Common/Z28HAT/c_hdrs/pepp.h"
#include "Common/Z28HAT/c_hdrs/Sandbag.h"
#include "Common/Z28HAT/c_hdrs/unk0055a6a0.h"
#include "Common/Z28HAT/c_hdrs/unk0055b6b0.h"
#include "Common/Z28HAT/c_hdrs/Winch.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Load.h"
#include "Manager.h"
#include "Pizza.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDText.h"
#include "seabed.h"
#include "SGGen.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk004335a0.h"
#include "unk00440fe0.h"

struct Vector3 g_unk0x05d4d1f8;

// FUNCTION: ISLAND2 0x0055a6a0
void FUN_0055a6a0()
{
	FUN_00440fe0(2);
	FUN_00441036("z28HAT", "ai");
	FUN_00441067(0, "ADV08", "ADV08");
	FUN_00441067(1, "ADV09", "ADV09");
}

// Gives the actors their behaviours, the first time (1) or again (0).
// Unproven: the union. The code shows one buffer of 24 bytes for the data of three behaviours, but not how it was declared.
// FUNCTION: ISLAND2 0x0055a6f0
void FUN_0055a6f0(int a)
{
	struct sUnk0044406e* actor;
	union {
		struct sUnk0055e134 dino;
		struct sUnk0055d3d9 baby;
		struct sUnk008763db sign;
	} buffer;
	unsigned int loop;

	FUN_0086d406(a);
	if (a) {
		FUN_0042b130(FUN_00426100(g_unk0x00975e44[1].unk0x04, 0), 8, 1, 8);
		FUN_0042b130(FUN_00426100(g_unk0x00975e44[4].unk0x04, 0), 8, 1, 8);
		FUN_0042b130(FUN_00426100(g_unk0x00975e44[5].unk0x04, 0), 8, 1, 8);
	}
	FUN_0086d47c(&g_unk0x00975e44[151]);
	FUN_0086d507(g_unk0x00975e44[151].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[151], FUN_00560ac7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[153]);
	FUN_0086d507(g_unk0x00975e44[153].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[153], FUN_005606ef, 0, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[153], 255, 1);
	FUN_0086d47c(&g_unk0x00975e44[8]);
	FUN_0086d507(g_unk0x00975e44[8].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[8], FUN_0055f765, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[65]);
	FUN_0086d507(g_unk0x00975e44[65].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[65], FUN_0055eb00, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[7]);
	FUN_0086d507(g_unk0x00975e44[7].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_0055e41e, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[9]);
	FUN_0086d507(g_unk0x00975e44[9].unk0x5c, 11);
	buffer.dino.unk0x00 = 16.0f;
	buffer.dino.unk0x04 = 5.6f;
	buffer.dino.unk0x08 = 0.8f;
	buffer.dino.unk0x0c = 4;
	buffer.dino.unk0x0d = 5;
	buffer.dino.unk0x0e = 3;
	buffer.dino.unk0x0f = 2;
	buffer.dino.unk0x10 = 1;
	buffer.dino.unk0x11 = 6;
	buffer.dino.unk0x14 = g_unk0x05d4d29c;
	FUN_0086d182(&g_unk0x00975e44[9], FUN_0055e134, &buffer.dino, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[9].unk0x08, 4, 0.0f);
	FUN_0086d47c(&g_unk0x00975e44[14]);
	FUN_0086d507(g_unk0x00975e44[14].unk0x5c, 11);
	buffer.dino.unk0x00 = 16.0f;
	buffer.dino.unk0x04 = 5.6f;
	buffer.dino.unk0x08 = 0.8f;
	buffer.dino.unk0x0c = 4;
	buffer.dino.unk0x0d = 5;
	buffer.dino.unk0x0e = 3;
	buffer.dino.unk0x0f = 2;
	buffer.dino.unk0x10 = 1;
	buffer.dino.unk0x11 = 6;
	buffer.dino.unk0x14 = g_unk0x05d4d29c;
	FUN_0086d182(&g_unk0x00975e44[14], FUN_0055e134, &buffer.dino, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[14].unk0x08, 5, 0.0f);
	FUN_0086d47c(&g_unk0x00975e44[11]);
	FUN_0086d507(g_unk0x00975e44[11].unk0x5c, 11);
	buffer.dino.unk0x00 = 16.0f;
	buffer.dino.unk0x04 = 5.6f;
	buffer.dino.unk0x08 = 0.8f;
	buffer.dino.unk0x0c = 4;
	buffer.dino.unk0x0d = 5;
	buffer.dino.unk0x0e = 3;
	buffer.dino.unk0x0f = 2;
	buffer.dino.unk0x10 = 1;
	buffer.dino.unk0x11 = 6;
	buffer.dino.unk0x14 = g_unk0x05d4d29c;
	FUN_0086d182(&g_unk0x00975e44[11], FUN_0055e134, &buffer.dino, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[11].unk0x08, 4, 0.0f);
	FUN_0086d47c(&g_unk0x00975e44[12]);
	FUN_0086d507(g_unk0x00975e44[12].unk0x5c, 11);
	buffer.dino.unk0x00 = 16.0f;
	buffer.dino.unk0x04 = 5.6f;
	buffer.dino.unk0x08 = 0.8f;
	buffer.dino.unk0x0c = 2;
	buffer.dino.unk0x0d = 3;
	buffer.dino.unk0x0e = 7;
	buffer.dino.unk0x0f = 6;
	buffer.dino.unk0x10 = 4;
	buffer.dino.unk0x11 = 5;
	buffer.dino.unk0x14 = g_unk0x05d4d2ac;
	FUN_0086d182(&g_unk0x00975e44[12], FUN_0055e134, &buffer.dino, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[12].unk0x08, 2, 0.0f);
	FUN_0086d47c(&g_unk0x00975e44[15]);
	FUN_0086d507(g_unk0x00975e44[15].unk0x5c, 11);
	buffer.dino.unk0x00 = 16.0f;
	buffer.dino.unk0x04 = 5.6f;
	buffer.dino.unk0x08 = 0.8f;
	buffer.dino.unk0x0c = 2;
	buffer.dino.unk0x0d = 3;
	buffer.dino.unk0x0e = 7;
	buffer.dino.unk0x0f = 6;
	buffer.dino.unk0x10 = 4;
	buffer.dino.unk0x11 = 5;
	buffer.dino.unk0x14 = g_unk0x05d4d2ac;
	FUN_0086d182(&g_unk0x00975e44[15], FUN_0055e134, &buffer.dino, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[15].unk0x08, 3, 0.0f);
	FUN_0086d47c(&g_unk0x00975e44[13]);
	FUN_0086d507(g_unk0x00975e44[13].unk0x5c, 11);
	buffer.dino.unk0x00 = 16.0f;
	buffer.dino.unk0x04 = 8.0f;
	buffer.dino.unk0x08 = 1.2f;
	buffer.dino.unk0x0c = 4;
	buffer.dino.unk0x0d = 4;
	buffer.dino.unk0x0e = 2;
	buffer.dino.unk0x0f = 2;
	buffer.dino.unk0x10 = 5;
	buffer.dino.unk0x11 = 1;
	FUN_0086d182(&g_unk0x00975e44[13], FUN_0055e134, &buffer.dino, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[13].unk0x08, 1, 0.0f);
	FUN_0086d47c(&g_unk0x00975e44[10]);
	FUN_0086d507(g_unk0x00975e44[10].unk0x5c, 11);
	buffer.baby.unk0x00 = 16.0f;
	buffer.baby.unk0x04 = 2.08f;
	buffer.baby.unk0x08 = 2.0f;
	FUN_0086d182(&g_unk0x00975e44[10], FUN_0055d3d9, &buffer.baby, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[17]);
	FUN_0086d507(g_unk0x00975e44[17].unk0x5c, 11);
	buffer.baby.unk0x00 = 16.0f;
	buffer.baby.unk0x04 = 2.08f;
	buffer.baby.unk0x08 = 3.6f;
	FUN_0086d182(&g_unk0x00975e44[17], FUN_0055d3d9, &buffer.baby, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[18]);
	FUN_0086d507(g_unk0x00975e44[18].unk0x5c, 11);
	buffer.baby.unk0x00 = 16.0f;
	buffer.baby.unk0x04 = 2.08f;
	buffer.baby.unk0x08 = 2.0f;
	FUN_0086d182(&g_unk0x00975e44[18], FUN_0055d3d9, &buffer.baby, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[19]);
	FUN_0086d507(g_unk0x00975e44[19].unk0x5c, 11);
	buffer.baby.unk0x00 = 16.0f;
	buffer.baby.unk0x04 = 2.08f;
	buffer.baby.unk0x08 = 2.0f;
	FUN_0086d182(&g_unk0x00975e44[19], FUN_0055d3d9, &buffer.baby, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[20]);
	FUN_0086d507(g_unk0x00975e44[20].unk0x5c, 11);
	buffer.baby.unk0x00 = 16.0f;
	buffer.baby.unk0x04 = 2.08f;
	buffer.baby.unk0x08 = 2.0f;
	FUN_0086d182(&g_unk0x00975e44[20], FUN_0055d3d9, &buffer.baby, 0, 2, 1, 1);
	FUN_0042324d(g_unk0x00975e44[17].unk0x08, 7.0f);
	FUN_0042324d(g_unk0x00975e44[18].unk0x08, 2.0f);
	FUN_0042324d(g_unk0x00975e44[19].unk0x08, 5.0f);
	FUN_0042324d(g_unk0x00975e44[20].unk0x08, 10.0f);
	FUN_0086d47c(&g_unk0x00975e44[22]);
	FUN_0086d507(g_unk0x00975e44[22].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[22], FUN_0055c5c7, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[76]);
	FUN_0086d507(g_unk0x00975e44[76].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[76], FUN_0055c016, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[77]);
	FUN_0086d507(g_unk0x00975e44[77].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[77], FUN_0055c016, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[78]);
	FUN_0086d507(g_unk0x00975e44[78].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[78], FUN_0055c016, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[16]);
	FUN_0086d507(g_unk0x00975e44[16].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_0055ba98, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d507(g_unk0x00975e44[0].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_0086dfb5, 0, 0, 2, 1, 1);
	g_unk0x00975e44[80].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[152]);
	FUN_0086d507(g_unk0x00975e44[152].unk0x5c, 134);
	memset(&buffer.sign, 0, sizeof(buffer.sign));
	buffer.sign.unk0x00 = 16;
	buffer.sign.unk0x04.y = -1.0f;
	FUN_0086d182(&g_unk0x00975e44[152], FUN_008763db, &buffer.sign, 0, 1, 0, 0);
	g_unk0x00975e44[152].unk0x60 |= 0x10;
	g_unk0x00975e44[152].unk0x60 &= ~2;
	for (loop = 0; loop <= (unsigned int) g_unk0x00975e40; loop++) {
		if (!strncmp(g_unk0x00975e44[loop].unk0x00, "G0", 2) && strncmp(g_unk0x00975e44[loop].unk0x00, "G000", 4))
			g_unk0x00975e44[loop].unk0x60 = 0;
	}
	g_unk0x00975e44[64].unk0x60 &= ~2;
	g_unk0x00975e44[22].unk0x60 &= ~2;
	g_unk0x00975e44[63].unk0x60 &= ~2;
	g_unk0x00975e44[76].unk0x60 &= ~2;
	g_unk0x00975e44[77].unk0x60 &= ~2;
	g_unk0x00975e44[78].unk0x60 &= ~2;
	COPY_VECTOR(g_unk0x05d4d1f8, g_unk0x00975e44[10].unk0x0c);
	actor = g_unk0x00975e44[151].unk0x5c;
	if (!actor->unk0x10) {
		actor->unk0x10 = FUN_00447a0f(1, &g_unk0x00975e44[151], 0);
		FUN_00446ec6(actor->unk0x10, 0.05f);
		FUN_00446796(actor->unk0x10, 0.0f);
		FUN_00446fe4(actor->unk0x10, DEGREES(30));
		FUN_0044706a(actor->unk0x10, 0.2f);
		FUN_0044708d(actor->unk0x10, 0.75f);
		FUN_004470f6(actor->unk0x10, 0.25f);
		FUN_00446ca4(actor->unk0x10, &g_unk0x00975e44[151]);
		FUN_00446c02(actor->unk0x10);
	}
	actor = g_unk0x00975e44[7].unk0x5c;
	if (!actor->unk0x10) {
		actor->unk0x10 = FUN_00447a0f(1, &g_unk0x00975e44[7], 0);
		FUN_00446ec6(actor->unk0x10, 0.05f);
		FUN_00446796(actor->unk0x10, 0.0f);
		FUN_00446fe4(actor->unk0x10, DEGREES(30));
		FUN_0044706a(actor->unk0x10, 0.2f);
		FUN_0044708d(actor->unk0x10, 0.75f);
		FUN_004470f6(actor->unk0x10, 0.25f);
		FUN_00446ca4(actor->unk0x10, &g_unk0x00975e44[7]);
		FUN_00446c02(actor->unk0x10);
	}
}

// FUNCTION: ISLAND2 0x0055b4e7
void FUN_0055b4e7(const char* a)
{
	g_unk0x05d3fde0.unk0x00 = FUN_00445fab(a);
}

// FUNCTION: ISLAND2 0x0055b504
void FUN_0055b504()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x0055b515
void FUN_0055b515()
{
	FUN_00884370(1, "_Data\\z28hat\\Waypoints\\W_PATH");
	FUN_0056f953();
	FUN_004298a0("z28HAT");
	FUN_0055a6f0(1);
	FUN_0055a6a0();
	FUN_00429580(&g_unk0x00975e44[1]);
	FUN_00429d30(4.0f, 80.0f, 300.0f, 150.0f, 0xffe8a6, 1);
	g_unk0x05d4d258 = FUN_00424886("data/fonts/main/bknw");
	g_unk0x05d4d250 = FUN_00421226("_data/messages/AI/English/hat.str");
	FUN_0055b4e7("_data\\Overlays\\Z28hat\\");
	g_unk0x05d4d254 = FUN_00429eb0("z28HAT");
}

// FUNCTION: ISLAND2 0x0055b5c8
void FUN_0055b5c8()
{
	FUN_00560bf0();
	FUN_0055a6f0(0);
	FUN_00433900();
}

// FUNCTION: ISLAND2 0x0055b5e8
void FUN_0055b5e8()
{
	FUN_0055b504();
	FUN_0086cef0();
}
