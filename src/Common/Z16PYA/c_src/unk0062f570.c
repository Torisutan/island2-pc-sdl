#include "Collision.h"
#include "Common/Z14OSD/c_hdrs/Gems.h"
#include "Common/Z14OSD/c_hdrs/scorpion.h"
#include "Common/Z14OSD/c_hdrs/Tumblewd.h"
#include "Common/Z14OSD/c_hdrs/unk006011e0.h"
#include "Common/Z16PYA/c_hdrs/AGobs.h"
#include "Common/Z16PYA/c_hdrs/PeppSw.h"
#include "Common/Z16PYA/c_hdrs/unk0062f570.h"
#include "Common/Z16PYA/c_hdrs/unk006308a0.h"
#include "Common/Z16PYA/c_hdrs/unk00630bd0.h"
#include "hOLO.h"
#include "Load.h"
#include "Manager.h"
#include "SDAnim.h"
#include "seabed.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "sgswim.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"
#include "unk00878340.h"

int g_unk0x05d4dae4;
int g_unk0x05d4dae8;
int g_unk0x05d4daec;
int g_unk0x05d4daf0;
int g_unk0x05d4daf4;
int g_unk0x05d4daf8;

// FUNCTION: ISLAND2 0x0062f570
void FUN_0062f570()
{
	FUN_0041dcc5();
	g_unk0x05d4daf4 = FUN_00429fb0(775);
	g_unk0x05d4daf0 = FUN_0042a180(803);
	g_unk0x05d4daf8 = FUN_0042a180(774);
	g_unk0x05d4dae4 = FUN_0042a180(779);
	g_unk0x05d4dae8 = FUN_0042a180(778);
	g_unk0x05d4daec = FUN_0042a180(777);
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

// FUNCTION: ISLAND2 0x0062f6d7
void FUN_0062f6d7()
{
	FUN_0041dcc0();
}

// FUNCTION: ISLAND2 0x0062f6e8
void FUN_0062f6e8()
{
	int state;

	state = FUN_00411495(88);
	FUN_00440fe0(2);
	FUN_00441036("z16PYA", "ai");
	FUN_00441067(0, "ADV02", "ADV02");
	FUN_00441067(1, "ADV03", "ADV03");
}

// FUNCTION: ISLAND2 0x0062f752
void FUN_0062f752(void* a)
{
	unsigned int i;

	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x00[0] == 'T' && g_unk0x00975e44[i].unk0x00[1] == 'U' && g_unk0x00975e44[i].unk0x00[2] == 'M') {
			if (g_unk0x00975e44[i].unk0x00[3] >= '0' && g_unk0x00975e44[i].unk0x00[3] <= '9') {
				FUN_0086d47c(&g_unk0x00975e44[i]);
				FUN_0086d182(&g_unk0x00975e44[i], FUN_0060297e, 0, 0, 2, 1, 1);
			}
		}
		else if (g_unk0x00975e44[i].unk0x00[0] == 'S' && g_unk0x00975e44[i].unk0x00[1] == 'C' && g_unk0x00975e44[i].unk0x00[2] == 'R') {
			if (g_unk0x00975e44[i].unk0x00[3] >= '0' && g_unk0x00975e44[i].unk0x00[3] <= '9') {
				FUN_0086d47c(&g_unk0x00975e44[i]);
				FUN_0086d182(&g_unk0x00975e44[i], FUN_00603935, 0, 0, 2, 1, 1);
			}
		}
		else if (g_unk0x00975e44[i].unk0x00[0] == 'P' && g_unk0x00975e44[i].unk0x00[1] == 'M') {
			if (g_unk0x00975e44[i].unk0x00[2] != 'C')
				FUN_00429850(&g_unk0x00975e44[i], 1.6f, 16.0f);
		}
		else if (g_unk0x00975e44[i].unk0x00[0] == 'R' && g_unk0x00975e44[i].unk0x00[1] == 'K')
			FUN_00429780(&g_unk0x00975e44[i]);
		else if (g_unk0x00975e44[i].unk0x00[0] == 'B' && g_unk0x00975e44[i].unk0x00[1] == 'L')
			g_unk0x00975e44[i].unk0x60 |= 0x10;
		else if (g_unk0x00975e44[i].unk0x00[0] == 'B' && g_unk0x00975e44[i].unk0x00[1] == 'S')
			g_unk0x00975e44[i].unk0x60 |= 0x10;
		else if (g_unk0x00975e44[i].unk0x00[0] == 'J' && g_unk0x00975e44[i].unk0x00[1] == 'A' && g_unk0x00975e44[i].unk0x00[2] == 'K')
			FUN_00429780(&g_unk0x00975e44[i]);
		FUN_00429780(&g_unk0x00975e44[112]);
		FUN_00429780(&g_unk0x00975e44[21]);
	}
}

// FUNCTION: ISLAND2 0x0062fac8
void FUN_0062fac8(void* a)
{
	unsigned int i;
	int flag;

	flag = 1;
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x00[0] == 'G' && g_unk0x00975e44[i].unk0x00[1] == 'E' && g_unk0x00975e44[i].unk0x00[2] == 'M') {
			FUN_0086d47c(&g_unk0x00975e44[i]);
			FUN_0086d182(&g_unk0x00975e44[i], FUN_00600e30, 0, 0, 222, flag, 0);
			flag <<= 1;
		}
	}
}

// FUNCTION: ISLAND2 0x0062fb9e
void FUN_0062fb9e(int a)
{
	char buffer[92];
	int level;

	FUN_00429580(&g_unk0x00975e44[1]);
	FUN_004232a3(g_unk0x00975e44[3].unk0x08, 27, 0.0f);
	g_unk0x009749b8 = 27;
	FUN_0086d406(a);
	FUN_0087b769(0, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(1, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(2, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(3, 113, 121, 130, 129, 0.032f);
	if (a) {
		FUN_00884370(1, "_Data\\z16PYA\\Waypoints\\W_PATH");
		FUN_0062f6e8();
	}
	level = FUN_00411495(88);
	if (level <= 36)
		FUN_006312d0();
	else if (level <= 38)
		FUN_00630bd0();
	else if (level <= 40)
		FUN_006308a0();
	else {
		g_unk0x00975e44[15].unk0x60 &= ~2;
		g_unk0x00975e44[14].unk0x60 &= ~2;
		g_unk0x00975e44[16].unk0x60 &= ~2;
	}
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d507(g_unk0x00975e44[0].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_0086dfb5, buffer, 0, 2, 1, 1);
	FUN_0062fac8(buffer);
	FUN_0062f752(buffer);
	g_unk0x05de1e7c = 17;
	g_unk0x00975e44[17].unk0x60 &= ~2;
	FUN_0042b150(&g_unk0x00975e44[114], 255, 2);
	FUN_004114b7(94, 1);
	g_unk0x05de1e80 = 0;
	FUN_0086d47c(&g_unk0x00975e44[3]);
	FUN_0086d507(g_unk0x00975e44[3].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_00630620, 0, 0, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_00603b8d, 0, 1, 94, 32, 32);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_00873d10, 0, 2, 94, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_00879743, 0, 3, 94, 2, 2);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_00878c2c, 0, 4, 94, 4, 4);
	g_unk0x009ccb08 = &g_unk0x00975e44[3].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	g_unk0x05de1ca0 = -400.0f;
	g_unk0x05de1da4 = -10.0f;
}

// FUNCTION: ISLAND2 0x0062fee1
void FUN_0062fee1()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x0062fef2
void FUN_0062fef2()
{
	FUN_00429d30(4.0f, 400.0f, 400.0f, 100.0f, 65535, 1);
	FUN_0042b740("_Data\\GENERICBITS\\Backdrop\\");
	FUN_004298a0("GENERICBITS");
	FUN_0042c9a0("GENERICBITS");
	FUN_00643c57();
	FUN_0062fb9e(1);
}

// FUNCTION: ISLAND2 0x0062ff57
void FUN_0062ff57()
{
	FUN_00631da0();
	FUN_0062fb9e(0);
}

// FUNCTION: ISLAND2 0x0062ff72
void FUN_0062ff72()
{
	FUN_0062fee1();
	FUN_0086cef0();
	FUN_0087b736();
	FUN_0087dca6();
}
