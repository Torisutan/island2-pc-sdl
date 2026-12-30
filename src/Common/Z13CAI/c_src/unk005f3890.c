#include <math.h>
#include <string.h>

#include "Collision.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Load.h"
#include "maths.h"
#include "SDAnim.h"
#include "SGGen.h"
#include "SGHeli.h"
#include "SGMFIG.h"
#include "SGVehic.h"
#include "hOLO.h"
#include "seabed.h"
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

#include "Common/Z02LGI/c_hdrs/Bunny.h"
#include "Common/Z02LGI/c_hdrs/Ptera.h"
#include "Common/Z02LGI/c_hdrs/SeaAmin.h"
#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z13CAI/c_hdrs/AGobs.h"
#include "Common/Z13CAI/c_hdrs/pepswitc.h"
#include "Common/Z13CAI/c_hdrs/unk005f3890.h"

// No assert names this file.

int g_unk0x05d4da2c;
class cUnk860c80* g_unk0x05d4da38;
int g_unk0x05d4da3c;
int g_unk0x05d4da48;
int g_unk0x05d4da4c;

// Loads the sounds.
// FUNCTION: ISLAND2 0x005f3890
void FUN_005f3890()
{
	FUN_0041dcc5();
	g_unk0x05d4da3c = FUN_0042a180(757);
	g_unk0x05d4da4c = FUN_00429fb0(771);
	g_unk0x05d4da48 = FUN_00429fb0(770);
	g_unk0x05d4da2c = FUN_00429fb0(755);
	g_unk0x05de1e4c = FUN_0042a180(306);
}

// FUNCTION: ISLAND2 0x005f38fb
void FUN_005f38fb(struct sUnk00456da0* a)
{
	unsigned int i;

	a->unk0x00 = 1;
	a->unk0x04 = 1;
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x00[0] == 'G' && g_unk0x00975e44[i].unk0x00[1] == 'L') {
			FUN_0086d47c(&g_unk0x00975e44[i]);
			FUN_0086d182(&g_unk0x00975e44[i], FUN_00456da0, a, 0, 2, 1, 1);
		}
	}
}

// Hides the gems that were found.
// FUNCTION: ISLAND2 0x005f39b0
void FUN_005f39b0()
{
	int flag = 1;
	int found = FUN_00411495(29);
	unsigned int i;

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x00[0] == 'G' && g_unk0x00975e44[i].unk0x00[1] == 'E' && g_unk0x00975e44[i].unk0x00[2] == 'M') {
			if (found & flag)
				g_unk0x00975e44[i].unk0x60 &= ~2;
			flag <<= 1;
		}
	}
}

// Gives the actors their behaviours.
// Unproven: the union. The code shows one buffer of 36 bytes for the data of all behaviours, but not how it was declared.
// FUNCTION: ISLAND2 0x005f3a84
void FUN_005f3a84(int a)
{
	int level;
	int where;
	struct sUnk00401b8e* pActor;
	struct sUnk0041abfe* entry;
	union {
		struct sUnk004b90cc unk0x00a;
		struct sUnk0086e5f5 unk0x00b;
		struct sUnk005f4b34 unk0x00c;
		struct sUnk00456da0 unk0x00d;
		struct sUnk00401b8e* unk0x00e;
	} buffer;

	FUN_0086d406(a);
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[4].unk0x04, 0), 8, 1, 8);
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[0].unk0x04, 0), 8, 1, 8);
	FUN_00884370(1, "_Data\\z13CAI\\Waypoints\\W_PATH");
	g_unk0x05d4da38 = FUN_00429eb0("ad2");
	FUN_004b8b05(2, &g_unk0x00975e44[50], &g_unk0x00975e44[54], &g_unk0x00975e44[24]);
	if (FUN_00411495(88) < 51)
		FUN_0087b9f9(0, 16.0f);
	else
		FUN_0087b9b0(&g_unk0x00975e44[53], 16.0f);
	FUN_0042b150(&g_unk0x00975e44[53], 255, 2);
	g_unk0x05de1e18[0] = 0;
	g_unk0x05de1e38[0] = 0;
	g_unk0x05de1e2c[0] = 1;
	g_unk0x05de1e14 = 1;
	where = FUN_00411495(163);
	pActor = FUN_004b8b40(2, 1);
	if (where == 19) {
		struct Vector3 here;

		FUN_004478a9(1, 1, &here);
		COPY_VECTOR(pActor->unk0x0c, here);
	}
	else if (where == 11) {
		FUN_004478a9(1, 0, &pActor->unk0x0c.position);
		pActor->unk0x0c.y += 16.0f;
	}
	else {
		float heading;
		struct Vector3 diff;
		struct Vector3 there;

		pActor->unk0x0c = g_unk0x00975e44[53].unk0x0c;
		FUN_004478a9(1, 0, &there);
		diff.x = there.x - g_unk0x00975e44[53].unk0x0c.x;
		diff.y = there.y - g_unk0x00975e44[53].unk0x0c.y;
		diff.z = there.z - g_unk0x00975e44[53].unk0x0c.z;
		heading = (float) atan2(diff.x, diff.z);
		if (heading < -PI)
			heading += 2 * PI;
		else if (heading > PI)
			heading -= 2 * PI;
		pActor->unk0x50 = heading;
		FUN_004220a1(&pActor->unk0x0c, pActor->unk0x4c, pActor->unk0x50, pActor->unk0x54);
		COPY_ROW(diff, pActor->unk0x0c, 2);
		diff.x *= 64.0f;
		diff.y *= 64.0f;
		diff.z *= 64.0f;
		pActor->unk0x0c.x += diff.x;
		pActor->unk0x0c.y += diff.y;
		pActor->unk0x0c.z += diff.z;
	}
	g_unk0x00975e44[40].unk0x0c = pActor->unk0x0c;
	FUN_0086d47c(&g_unk0x00975e44[53]);
	FUN_0086d507(g_unk0x00975e44[53].unk0x5c, 38);
	memset(&buffer, 0, sizeof(buffer.unk0x00a));
	buffer.unk0x00a.unk0x00.x = 21.0f;
	buffer.unk0x00a.unk0x00.y = 21.0f;
	buffer.unk0x00a.unk0x00.z = 21.0f;
	buffer.unk0x00a.unk0x1a = 1;
	buffer.unk0x00a.unk0x1b = 1;
	buffer.unk0x00a.unk0x0c = 250;
	buffer.unk0x00a.unk0x10 = 1;
	level = FUN_00411495(88);
	if (level < 6)
		buffer.unk0x00a.unk0x18 = 2;
	else if (level < 30)
		buffer.unk0x00a.unk0x18 = 31;
	else if (level < 51)
		buffer.unk0x00a.unk0x18 = 32;
	else if (level < 61)
		buffer.unk0x00a.unk0x18 = 33;
	else
		buffer.unk0x00a.unk0x18 = 2;
	buffer.unk0x00a.unk0x14 = 2;
	FUN_0086d182(&g_unk0x00975e44[53], FUN_004b90cc, &buffer, 0, 2, 1, 1);
	FUN_0086d47c(g_unk0x00975e44);
	FUN_0086d507(g_unk0x00975e44[0].unk0x5c, 131);
	FUN_0086d182(g_unk0x00975e44, FUN_0086dd6a, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_0086e444, 0, 0, 94, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 134);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_00457172, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[3]);
	FUN_0086d507(g_unk0x00975e44[3].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_0086dfb5, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[5]);
	FUN_0086d507(g_unk0x00975e44[5].unk0x5c, 131);
	memset(&buffer, 0, sizeof(buffer.unk0x00b));
	buffer.unk0x00b.unk0x04 = 0;
	buffer.unk0x00b.unk0x00 = 0.0025f;
	FUN_0086d182(&g_unk0x00975e44[5], FUN_0086e5f5, &buffer, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[6]);
	FUN_0086d507(g_unk0x00975e44[6].unk0x5c, 131);
	memset(&buffer, 0, sizeof(buffer.unk0x00b));
	buffer.unk0x00b.unk0x04 = 0;
	buffer.unk0x00b.unk0x00 = 0.01f;
	FUN_0086d182(&g_unk0x00975e44[6], FUN_0086e5f5, &buffer, 0, 2, 1, 1);
	if (pActor != &g_unk0x00975e44[24]) {
		FUN_0086d47c(&g_unk0x00975e44[40]);
		FUN_0086d507(g_unk0x00975e44[40].unk0x5c, 11);
		FUN_0086d182(&g_unk0x00975e44[40], FUN_00878ee2, 0, 0, 94, 0, 0);
		FUN_004114b7(94, 8);
		FUN_004232a3(g_unk0x00975e44[40].unk0x08, 67, 0.0f);
		FUN_0086d47c(pActor);
		FUN_0086d507(pActor->unk0x5c, 35);
		buffer.unk0x00c.unk0x00 = 0;
		FUN_0086d182(pActor, FUN_005f4b34, &buffer, 0, 94, 0, 0);
		g_unk0x05de1e18[0] = 0;
		g_unk0x05de1e38[0] = 0;
		g_unk0x05de1e2c[0] = 1;
		entry = FUN_0086d182(pActor, FUN_00878108, &buffer, 1, 62, 0, 0);
	}
	else {
		FUN_0086d47c(&g_unk0x00975e44[40]);
		FUN_0086d507(g_unk0x00975e44[40].unk0x5c, 11);
		buffer.unk0x00e = &g_unk0x00975e44[24];
		FUN_0086d182(&g_unk0x00975e44[40], FUN_004529a2, &buffer, 0, 94, 0, 0);
		FUN_004114b7(94, 64);
		FUN_004232a3(g_unk0x00975e44[40].unk0x08, 67, 0.0f);
		FUN_004232a3(g_unk0x00975e44[40].unk0x08, 67, 0.0f);
		FUN_0086d47c(&g_unk0x00975e44[24]);
		FUN_0086d507(g_unk0x00975e44[24].unk0x5c, 35);
		buffer.unk0x00c.unk0x00 = 0;
		FUN_0086d182(pActor, FUN_005f4b34, &buffer, 0, 94, 0, 0);
		entry = FUN_0086d182(&g_unk0x00975e44[24], FUN_004525c6, &buffer, 1, 62, 0, 0);
	}
	FUN_004114b7(62, 1);
	g_unk0x05de1e80 = pActor;
	if (pActor != &g_unk0x00975e44[24]) {
		g_unk0x00975e44[24].unk0x60 |= 2;
		FUN_0086d47c(&g_unk0x00975e44[24]);
		FUN_0086d507(g_unk0x00975e44[24].unk0x5c, 35);
		buffer.unk0x00d.unk0x00 = 1;
		buffer.unk0x00d.unk0x04 = 1;
		entry = FUN_0086d182(&g_unk0x00975e44[24], FUN_00456da0, &buffer, 0, 62, 0, 0);
	}
	FUN_005f38fb(&buffer.unk0x00d);
	FUN_00429d30(4.0f, 100.0f, 800.0f, 500.0f, 0xffff, 1);
	FUN_0042b740("_Data\\GENERICBITS\\Backdrop\\");
	FUN_00429580(&g_unk0x00975e44[4]);
	FUN_0042a890(500.0f);
	FUN_0042a8a0(8.0f);
	g_unk0x009ccb08 = &g_unk0x00975e44[40].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	FUN_00429ee0(g_unk0x05d4da38);
	FUN_0042b150(&g_unk0x00975e44[41], 255, 2);
	g_unk0x00975e44[41].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[41]);
	FUN_0086d507(g_unk0x00975e44[41].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[41], FUN_0087e961, 0, 0, 98, 0, 0);
	g_unk0x00975e44[52].unk0x60 = 0;
	if (FUN_00411495(88) == 51)
		FUN_0087dc90("_DATA/messages/ai/English/advhol0.str");
	else
		FUN_0087dc90("_DATA/messages/ai/English/advholA.str");
}

// FUNCTION: ISLAND2 0x005f44b3
void FUN_005f44b3()
{
	FUN_0086d724();
	FUN_0042a8a0(2.0f);
}

// Starts the particles of the volcano and the sea.
// FUNCTION: ISLAND2 0x005f44d1
void FUN_005f44d1()
{
	int effect;

	if (g_unk0x009747d8) {
		effect = FUN_00429900("vol03", &g_unk0x00975e44[4].unk0x0c, -248.5f, 130.4f, -223.3f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		effect = FUN_00429900("vol02", &g_unk0x00975e44[4].unk0x0c, -723.5f, 47.0f, 73.6f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		effect = FUN_00429900("vol01", &g_unk0x00975e44[4].unk0x0c, -878.5f, 30.0f, 596.3f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		effect = FUN_00429900("lava01.par", &g_unk0x00975e44[4].unk0x0c, -878.5f, 30.0f, 596.3f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		effect = FUN_00429900("lava02.par", &g_unk0x00975e44[4].unk0x0c, -571.9f, 65.0f, -59.8f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		effect = FUN_00429900("lava03.par", &g_unk0x00975e44[4].unk0x0c, -571.9f, 65.0f, -59.8f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		effect = FUN_00429900("vol04", &g_unk0x00975e44[4].unk0x0c, -571.9f, 65.0f, -59.8f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		effect = FUN_00429900("vol01", &g_unk0x00975e44[4].unk0x0c, -890.0f, 28.0f, 133.8f, -PI / 2, 0.0f, 0.0f, 2, 1, 1);
		effect = FUN_00429900("spray01", &g_unk0x00975e44[4].unk0x0c, -826.0f, 0.0f, -82.0f, 0.0f, -PI / 2, 0.0f, 2, 1, 1);
		effect = FUN_00429900("spray02", &g_unk0x00975e44[4].unk0x0c, 55.0f, 0.0f, -16.2f, 0.0f, -PI / 2, 0.0f, 2, 1, 1);
	}
	else
		FUN_00433900();
}

// FUNCTION: ISLAND2 0x005f473e
void FUN_005f473e()
{
	FUN_004298a0("z13cai");
	FUN_0042c9a0("z13cai");
	FUN_005fa595();
	FUN_005f3a84(1);
	FUN_00440fe0(0);
	FUN_005f44d1();
}

// FUNCTION: ISLAND2 0x005f4782
void FUN_005f4782()
{
	FUN_005f4c30();
	FUN_005f3a84(0);
	g_unk0x00975e44[52].unk0x60 = 0;
}

// FUNCTION: ISLAND2 0x005f47ab
void FUN_005f47ab()
{
	FUN_0042a8a0(2.0f);
	FUN_005f44b3();
	FUN_0086cef0();
	FUN_0087dca6();
}
