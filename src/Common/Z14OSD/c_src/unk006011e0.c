#include <string.h>

#include "Platform.h"
#include "Collision.h"
#include "DrawHUD.h"
#include "Load.h"
#include "Manager.h"
#include "SDAnim.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "hOLO.h"
#include "seabed.h"
#include "sgswim.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk004335a0.h"
#include "unk00440fe0.h"
#include "unk00878340.h"

#include "Common/Z02LGI/c_hdrs/Bunny.h"
#include "Common/Z02LGI/c_hdrs/MeetPepp.h"
#include "Common/Z02LGI/c_hdrs/SeaAmin.h"
#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "Common/Z14OSD/c_hdrs/AGobs.h"
#include "Common/Z14OSD/c_hdrs/Gems.h"
#include "Common/Z14OSD/c_hdrs/PEPPSW.h"
#include "Common/Z14OSD/c_hdrs/Tumblewd.h"
#include "Common/Z14OSD/c_hdrs/scorpion.h"
#include "Common/Z14OSD/c_hdrs/unk006011e0.h"
#include "Common/Z14OSD/c_hdrs/unk00604410.h"
#include "Common/Z14OSD/c_hdrs/unk00604d90.h"
#include "unset.h"

// No assert names this file.

int g_unk0x05d4da64;
int g_unk0x05d4da68;
int g_unk0x05d4da6c;
int g_unk0x05d4da70;
int g_unk0x05d4da74;
int g_unk0x05d4da78;
int g_unk0x05d4da7c;
int g_unk0x05d4da80;
int g_unk0x05d4da84;
int g_unk0x05d4da88;
int g_unk0x05d4da8c;
int g_unk0x05d4da90;
int g_unk0x05d4da94;
int g_unk0x05d4da98;
int g_unk0x05d4da9c;
int g_unk0x05d4daa0;
int g_unk0x05d4daa4;
int g_unk0x05d4daa8;
int g_unk0x05d4daac;
int g_unk0x05d4dab0;
int g_unk0x05d4dab4;
int g_unk0x05d4dab8;
int g_unk0x05d4dabc;
int g_unk0x05d4dac0;
int g_unk0x05d4dac4;
int g_unk0x05d4dac8;

// Loads the sounds.
// FUNCTION: ISLAND2 0x006011e0
void FUN_006011e0()
{
	FUN_0041dcc5();
	g_unk0x05d4da9c = FUN_00429fb0(768);
	g_unk0x05d4daa8 = FUN_00429fb0(767);
	g_unk0x05d4da98 = FUN_0042a180(804);
	g_unk0x05d4da8c = FUN_00429fb0(772);
	g_unk0x05d4daac = FUN_0042a180(761);
	g_unk0x05d4dac8 = FUN_00429fb0(763);
	g_unk0x05d4dab8 = FUN_00429fb0(763);
	g_unk0x05d4dabc = FUN_00429fb0(763);
	g_unk0x05d4dac0 = FUN_00429fb0(763);
	g_unk0x05d4dac4 = FUN_00429fb0(763);
	g_unk0x05d4dab0 = FUN_00429fb0(763);
	g_unk0x05d4dab4 = FUN_00429fb0(763);
	g_unk0x05d4da94 = FUN_00429fb0(762);
	g_unk0x05d4da90 = FUN_0042a180(776);
	g_unk0x05d4daa0 = FUN_00429fb0(766);
	g_unk0x05d4daa4 = FUN_00429fb0(765);
	g_unk0x05d4da6c = FUN_00429fb0(764);
	g_unk0x05d4da64 = FUN_00429fb0(764);
	g_unk0x05d4da68 = FUN_00429fb0(764);
	g_unk0x05d4da78 = FUN_00429fb0(764);
	g_unk0x05d4da7c = FUN_00429fb0(764);
	g_unk0x05d4da70 = FUN_00429fb0(764);
	g_unk0x05d4da74 = FUN_00429fb0(764);
	g_unk0x05d4da84 = FUN_00429fb0(764);
	g_unk0x05d4da88 = FUN_00429fb0(764);
	g_unk0x05d4da80 = FUN_00429fb0(764);
}

// FUNCTION: ISLAND2 0x006013c5
void FUN_006013c5()
{
	FUN_0041dcc0();
}

// The tumbleweeds.
// FUNCTION: ISLAND2 0x006013d6
void FUN_006013d6(void* a)
{
	FUN_0086d47c(&g_unk0x00975e44[104]);
	FUN_0086d182(&g_unk0x00975e44[104], FUN_0060297e, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[105]);
	FUN_0086d182(&g_unk0x00975e44[105], FUN_0060297e, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[106]);
	FUN_0086d182(&g_unk0x00975e44[106], FUN_0060297e, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[107]);
	FUN_0086d182(&g_unk0x00975e44[107], FUN_0060297e, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[108]);
	FUN_0086d182(&g_unk0x00975e44[108], FUN_0060297e, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[109]);
	FUN_0086d182(&g_unk0x00975e44[109], FUN_0060297e, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[111]);
	FUN_0086d182(&g_unk0x00975e44[111], FUN_0060297e, 0, 0, 2, 1, 1);
}

// The scorpions.
// FUNCTION: ISLAND2 0x00601567
void FUN_00601567(void* a)
{
	FUN_0086d47c(&g_unk0x00975e44[8]);
	FUN_0086d182(&g_unk0x00975e44[8], FUN_00603935, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[9]);
	FUN_0086d182(&g_unk0x00975e44[9], FUN_00603935, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[10]);
	FUN_0086d182(&g_unk0x00975e44[10], FUN_00603935, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[11]);
	FUN_0086d182(&g_unk0x00975e44[11], FUN_00603935, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[12]);
	FUN_0086d182(&g_unk0x00975e44[12], FUN_00603935, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[13]);
	FUN_0086d182(&g_unk0x00975e44[13], FUN_00603935, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[14]);
	FUN_0086d182(&g_unk0x00975e44[14], FUN_00603935, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[15]);
	FUN_0086d182(&g_unk0x00975e44[15], FUN_00603935, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[16]);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00603935, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[17]);
	FUN_0086d182(&g_unk0x00975e44[17], FUN_00603935, 0, 0, 2, 1, 1);
}

// FUNCTION: ISLAND2 0x0060179f
void FUN_0060179f(void* a)
{
	unsigned int i;
	int flag;

	flag = 1;
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x00[0] == 'G' && g_unk0x00975e44[i].unk0x00[1] == 'E' && g_unk0x00975e44[i].unk0x00[2] == 'M') {
			FUN_0086d47c(&g_unk0x00975e44[i]);
			FUN_0086d182(&g_unk0x00975e44[i], FUN_00600e30, 0, 0, 29, flag, 0);
			flag <<= 1;
		}
		else if (g_unk0x00975e44[i].unk0x00[0] == 'P' && g_unk0x00975e44[i].unk0x00[1] == 'M')
			FUN_00429850(&g_unk0x00975e44[i], 1.6f, 16.0f);
		else if (g_unk0x00975e44[i].unk0x00[0] == 'C' && g_unk0x00975e44[i].unk0x00[1] == 'A' && g_unk0x00975e44[i].unk0x00[2] == 'C')
			FUN_00429850(&g_unk0x00975e44[i], 2.0f, 8.0f);
		else if (g_unk0x00975e44[i].unk0x00[0] == 'R' && g_unk0x00975e44[i].unk0x00[1] == 'K')
			FUN_00429780(&g_unk0x00975e44[i]);
		else if (g_unk0x00975e44[i].unk0x00[0] == 'B' && g_unk0x00975e44[i].unk0x00[1] == 'L')
			g_unk0x00975e44[i].unk0x60 |= 0x10;
		else if (g_unk0x00975e44[i].unk0x00[0] == 'B' && g_unk0x00975e44[i].unk0x00[1] == 'S')
			g_unk0x00975e44[i].unk0x60 |= 0x10;
		else if (g_unk0x00975e44[i].unk0x00[0] == 'S' && g_unk0x00975e44[i].unk0x00[1] == 'H')
			g_unk0x00975e44[i].unk0x60 &= ~2;
		else if (g_unk0x00975e44[i].unk0x00[0] == 'S' && g_unk0x00975e44[i].unk0x00[1] == 'F')
			g_unk0x00975e44[i].unk0x60 &= ~2;
		// A dolphin in the sea.
		if (!PlatformRestores())
			g_unk0x00975e44[62].unk0x60 &= ~2;
		g_unk0x00975e44[112].unk0x60 |= 0x10;
		FUN_00429780(&g_unk0x00975e44[68]);
		FUN_00429780(&g_unk0x00975e44[69]);
		FUN_00429780(&g_unk0x00975e44[124]);
		FUN_00429780(&g_unk0x00975e44[206]);
		FUN_00429780(&g_unk0x00975e44[65]);
		FUN_00429780(&g_unk0x00975e44[78]);
		FUN_0042b150(&g_unk0x00975e44[211], 255, 2);
		FUN_0042b150(&g_unk0x00975e44[205], 255, 2);
		FUN_0042b150(&g_unk0x00975e44[1], 255, 2);
	}
}

// FUNCTION: ISLAND2 0x00601bb8
void FUN_00601bb8(struct sUnk00456da0* a)
{
	unsigned int i;

	a->unk0x00 = 1;
	// The original does not set it: the seagulls stay at the height they have, and do not look for the ground.
	a->unk0x04 = UNSET_INT;
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x00[0] == 'G' && g_unk0x00975e44[i].unk0x00[1] == 'U' && g_unk0x00975e44[i].unk0x00[2] == 'L') {
			FUN_0086d47c(&g_unk0x00975e44[i]);
			FUN_0086d182(&g_unk0x00975e44[i], FUN_00456da0, a, 0, 2, 1, 1);
		}
	}
}

// FUNCTION: ISLAND2 0x00601c80
void FUN_00601c80()
{
	int state;

	state = FUN_00411495(88);
	FUN_00440fe0(2);
	FUN_00441036("z14osd", "ai");
	FUN_00441067(0, "ADV01", "ADV01");
	FUN_00441067(1, "ADV05", "ADV05");
}

// Gives the actors their behaviours.
// Unproven: the type of buffer. The code shows one buffer of 92 bytes for the data of several behaviours.
// Evidence: the extra jmp of an empty branch, for place 10.
// FUNCTION: ISLAND2 0x00601cea
void FUN_00601cea(int a)
{
	struct Vector3 pos;
	char buffer[92];
	int place;
	struct sUnk00401b8e* pActor;
	int level;

	place = FUN_00411495(163);
	FUN_004232a3(g_unk0x00975e44[4].unk0x08, 27, 0.0f);
	g_unk0x009749b8 = 27;
	FUN_0086d406(a);
	FUN_004b8b05(2, &g_unk0x00975e44[124], &g_unk0x00975e44[206], &g_unk0x00975e44[65]);
	g_unk0x00975e44[65].unk0x0c = g_unk0x00975e44[124].unk0x0c;
	g_unk0x00975e44[206].unk0x0c = g_unk0x00975e44[124].unk0x0c;
	pActor = FUN_004b8b40(2, 1);
	if (a) {
		FUN_00884370(1, "_Data\\z14OSD\\Waypoints\\W_PATH");
		FUN_00601c80();
	}
	FUN_00429580(&g_unk0x00975e44[3]);
	FUN_0087b769(0, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(1, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(2, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(3, 113, 121, 130, 129, 0.032f);
	if (place == 10) {
	}
	else {
		FUN_004478a9(1, 16, &pos);
		g_unk0x00975e44[4].unk0x50 = DEGREES(90);
		FUN_004221e4(&g_unk0x00975e44[4].unk0x0c, g_unk0x00975e44[4].unk0x4c, g_unk0x00975e44[4].unk0x50, g_unk0x00975e44[4].unk0x54, pos.x, pos.y, pos.z);
	}
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 134);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_00457172, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[66]);
	FUN_0086d507(g_unk0x00975e44[66].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[66], FUN_0086dfb5, buffer, 0, 2, 1, 1);
	g_unk0x05de1e7c = 64;
	g_unk0x00975e44[64].unk0x60 &= ~2;
	FUN_0042b150(&g_unk0x00975e44[63], 255, 2);
	FUN_006013d6(buffer);
	FUN_00601567(buffer);
	FUN_0060179f(buffer);
	FUN_00601bb8((struct sUnk00456da0*) buffer);
	level = FUN_00411495(88);
	if (level <= 34)
		FUN_00604d90();
	else if (level <= 45)
		FUN_00604410();
	else {
		g_unk0x00975e44[6].unk0x60 &= ~2;
		g_unk0x00975e44[5].unk0x60 &= ~2;
		g_unk0x00975e44[7].unk0x60 &= ~2;
		g_unk0x00975e44[63].unk0x60 &= ~2;
	}
	FUN_004114b7(94, 1);
	g_unk0x05de1e80 = 0;
	FUN_0086d47c(&g_unk0x00975e44[4]);
	FUN_0086d507(g_unk0x00975e44[4].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[4], FUN_006042cb, 0, 0, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[4], FUN_00603b8d, 0, 1, 94, 32, 32);
	FUN_0086d182(&g_unk0x00975e44[4], FUN_00873d10, 0, 2, 94, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[4], FUN_00879743, 0, 3, 94, 2, 2);
	FUN_0086d182(&g_unk0x00975e44[4], FUN_00878c2c, 0, 4, 94, 4, 4);
	FUN_004232a3(g_unk0x00975e44[4].unk0x08, 27, 0.0f);
	pActor->unk0x50 = DEGREES(3);
	FUN_004220a1(&pActor->unk0x0c, pActor->unk0x4c, pActor->unk0x50, pActor->unk0x54);
	FUN_0086d47c(pActor);
	FUN_0086d507(pActor->unk0x5c, 35);
	memset(buffer, 0, sizeof(struct sUnk004b90cc));
	((struct sUnk004b90cc*) buffer)->unk0x18 = 10;
	((struct sUnk004b90cc*) buffer)->unk0x00.x = 16.0f;
	((struct sUnk004b90cc*) buffer)->unk0x00.y = 8.0f;
	((struct sUnk004b90cc*) buffer)->unk0x00.z = 16.0f;
	((struct sUnk004b90cc*) buffer)->unk0x1c = 16;
	FUN_0086d182(pActor, FUN_004b90cc, buffer, 0, 2, 1, 1);
	if (pActor == &g_unk0x00975e44[65]) {
		memset(buffer, 0, sizeof(struct sUnk004cb3f9Data));
		((struct sUnk004cb3f9Data*) buffer)->unk0x04 = -1;
		((struct sUnk004cb3f9Data*) buffer)->unk0x08 = 0;
		((struct sUnk004cb3f9Data*) buffer)->unk0x00 = 2;
		FUN_0086d182(&g_unk0x00975e44[65], FUN_004cb3f9, buffer, 1, 2, 1, 1);
	}
	FUN_0086d47c(&g_unk0x00975e44[205]);
	FUN_0086d507(g_unk0x00975e44[205].unk0x5c, 11);
	*(struct sUnk00401b8e**) buffer = &g_unk0x00975e44[1];
	FUN_0086d182(&g_unk0x00975e44[205], FUN_00879a26, buffer, 0, 94, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_0086e444, 0, 0, 94, 0, 0);
	g_unk0x009ccb08 = &g_unk0x00975e44[4].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	FUN_004232a3(g_unk0x00975e44[4].unk0x08, 27, 0.0f);
	g_unk0x05de1da4 = -10.0f;
	g_unk0x05de1ca0 = 0.0f;
}

// FUNCTION: ISLAND2 0x00602377
void FUN_00602377()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x00602388
void FUN_00602388()
{
	FUN_0042b740("_Data\\GENERICBITS\\Backdrop\\");
	FUN_00429d30(4.0f, 100.0f, 800.0f, 500.0f, 0xffff, 1);
	FUN_004298a0("GENERICBITS");
	FUN_0042c9a0("GENERICBITS");
	FUN_0061e5f5();
	FUN_00601cea(1);
	FUN_004335a0();
}

// FUNCTION: ISLAND2 0x006023f2
void FUN_006023f2()
{
	FUN_00605590();
	FUN_00601cea(0);
}

// FUNCTION: ISLAND2 0x0060240d
void FUN_0060240d()
{
	FUN_00602377();
	FUN_0086cef0();
	FUN_0087b736();
	FUN_0087dca6();
}
