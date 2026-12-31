#include <string.h>

#include "Collision.h"
#include "DrawHUD.h"
#include "Load.h"
#include "Manager.h"
#include "Material2.h"
#include "PCDBG_File.h"
#include "SDAnim.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "hOLO.h"
#include "seabed.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"
#include "unk00878340.h"

#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "Common/Z40OGL/c_hdrs/AGobs.h"
#include "Common/Z40OGL/c_hdrs/Overlay.h"
#include "Common/Z40OGL/c_hdrs/PeppSwit.h"
#include "Common/Z40OGL/c_hdrs/unk0077a510.h"
#include "Common/Z40OGL/c_hdrs/unk0077dda0.h"
#include "Common/Z40OGL/c_hdrs/unk007a8010.h"

// No assert names this file.

int g_unk0x05d509a8;
int g_unk0x05d509ac;
int g_unk0x05d509b0;
int g_unk0x05d509b4;
int g_unk0x05d509b8;
int g_unk0x05d509bc;
int g_unk0x05d509c0;
int g_unk0x05d509c4;
int g_unk0x05d509c8;
int g_unk0x05d509cc;
int g_unk0x05d509d0;
int g_unk0x05d509d4;
int g_unk0x05d509d8;
int g_unk0x05d509dc;
int g_unk0x05d509e0;
int g_unk0x05d509e4;
int g_unk0x05d509e8;
int g_unk0x05d509ec;
int g_unk0x05d509f0;
int g_unk0x05d509f4;
int g_unk0x05d509f8;
int g_unk0x05d509fc;
int g_unk0x05d50a00;
int g_unk0x05d50a04;
int g_unk0x05d50a08;
int g_unk0x05d50a0c;
int g_unk0x05d50a10;
int g_unk0x05d50a14;
int g_unk0x05d50a18;
int g_unk0x05d50a1c;
class cUnk860c80* g_unk0x05d50a20;
int g_unk0x05d50a24;
int g_unk0x05d50a28;
int g_unk0x05d50a2c;
int g_unk0x05d50a30;
int g_unk0x05d50a34;
int g_unk0x05d50a38;
int g_unk0x05d50a3c;
int g_unk0x05d50a40;
int g_unk0x05d50a44;
int g_unk0x05d50a48;
int g_unk0x05d50a4c;
int g_unk0x05d50a50;
int g_unk0x05d50a54;
int g_unk0x05d50a58;

// FUNCTION: ISLAND2 0x0077a510
void FUN_0077a510()
{
	FUN_0041dcc5();
	g_unk0x05d509c4 = FUN_00429fb0(244);
	g_unk0x05d50a58 = FUN_00429fb0(619);
	g_unk0x05d509d8 = FUN_00429fb0(615);
	g_unk0x05d509e0 = FUN_00429fb0(615);
	g_unk0x05d509dc = FUN_00429fb0(615);
	g_unk0x05d509f4 = FUN_00429fb0(615);
	g_unk0x05d509f0 = FUN_00429fb0(615);
	g_unk0x05d509fc = FUN_00429fb0(615);
	g_unk0x05d509f8 = FUN_00429fb0(615);
	g_unk0x05d509e8 = FUN_00429fb0(615);
	g_unk0x05d509e4 = FUN_00429fb0(615);
	g_unk0x05d509ec = FUN_00429fb0(615);
	g_unk0x05d509c0 = FUN_00429fb0(620);
	g_unk0x05d50a04 = FUN_00429fb0(614);
	g_unk0x05d509ac = FUN_00429fb0(678);
	g_unk0x05d509b0 = FUN_00429fb0(679);
	g_unk0x05d509b4 = FUN_00429fb0(680);
	g_unk0x05d509b8 = FUN_00429fb0(679);
	g_unk0x05d509bc = FUN_00429fb0(680);
	g_unk0x05d50a00 = FUN_0042a180(626);
	g_unk0x05d50a14 = FUN_0042a180(616);
	g_unk0x05d50a54 = FUN_0042a180(618);
	g_unk0x05d509c8 = FUN_0042a180(617);
	g_unk0x05d50a50 = FUN_0042a180(806);
	g_unk0x05d509d0 = FUN_0042a180(807);
	g_unk0x05d509cc = FUN_0042a180(809);
	g_unk0x05d509d4 = FUN_0042a180(808);
	g_unk0x05d509a8 = FUN_00429fb0(817);
	g_unk0x05d50a18 = FUN_00429fb0(811);
	g_unk0x05d50a1c = FUN_00429fb0(811);
	g_unk0x05d50a24 = FUN_00429fb0(812);
	g_unk0x05d50a28 = FUN_00429fb0(812);
	g_unk0x05d50a2c = FUN_00429fb0(810);
	g_unk0x05d50a10 = FUN_00429fb0(814);
	g_unk0x05d50a0c = FUN_00429fb0(815);
	g_unk0x05d50a08 = FUN_00429fb0(816);
	g_unk0x05d50a30 = FUN_00429fb0(813);
	g_unk0x05d50a38 = FUN_00429fb0(813);
	g_unk0x05d50a34 = FUN_00429fb0(813);
	g_unk0x05d50a40 = FUN_00429fb0(813);
	g_unk0x05d50a3c = FUN_00429fb0(813);
	g_unk0x05d50a48 = FUN_00429fb0(813);
	g_unk0x05d50a44 = FUN_00429fb0(813);
	g_unk0x05d50a4c = FUN_00429fb0(813);
}

// FUNCTION: ISLAND2 0x0077a839
void FUN_0077a839()
{
	FUN_00440fe0(3);
	FUN_00441036("z40OGL", "og");
	FUN_00441067(0, "OGL01", "OGL01");
	FUN_00441067(1, "OGL03", "OGL03");
	FUN_00441067(2, "OGL04", "OGL04");
}

// The parts that the player collects.
// FUNCTION: ISLAND2 0x0077a89d
void FUN_0077a89d(void* a)
{
	int flag;

	flag = 1;
	g_unk0x00975e44[6].unk0x60 |= 0x10;
	g_unk0x00975e44[7].unk0x60 |= 0x10;
	g_unk0x00975e44[8].unk0x60 |= 0x10;
	g_unk0x00975e44[9].unk0x60 |= 0x10;
	g_unk0x00975e44[10].unk0x60 |= 0x10;
	FUN_0086d47c(&g_unk0x00975e44[96]);
	FUN_0086d182(&g_unk0x00975e44[96], FUN_0077a3bc, 0, 0, 49, flag, 0);
	flag <<= 1;
	FUN_0086d47c(&g_unk0x00975e44[97]);
	FUN_0086d182(&g_unk0x00975e44[97], FUN_0077a3bc, 0, 0, 49, flag, 0);
	flag <<= 1;
	FUN_0086d47c(&g_unk0x00975e44[88]);
	FUN_0086d182(&g_unk0x00975e44[88], FUN_0077a3bc, 0, 0, 49, flag, 0);
	flag <<= 1;
	FUN_0086d47c(&g_unk0x00975e44[89]);
	FUN_0086d182(&g_unk0x00975e44[89], FUN_0077a3bc, 0, 0, 49, flag, 0);
	flag <<= 1;
	FUN_0086d47c(&g_unk0x00975e44[90]);
	FUN_0086d182(&g_unk0x00975e44[90], FUN_0077a3bc, 0, 0, 49, flag, 0);
	flag <<= 1;
	FUN_0086d47c(&g_unk0x00975e44[91]);
	FUN_0086d182(&g_unk0x00975e44[91], FUN_0077a3bc, 0, 0, 49, flag, 0);
	flag <<= 1;
	FUN_0086d47c(&g_unk0x00975e44[92]);
	FUN_0086d182(&g_unk0x00975e44[92], FUN_0077a3bc, 0, 0, 49, flag, 0);
	flag <<= 1;
	FUN_0086d47c(&g_unk0x00975e44[94]);
	FUN_0086d182(&g_unk0x00975e44[94], FUN_0077a3bc, 0, 0, 49, flag, 0);
	flag <<= 1;
	FUN_0086d47c(&g_unk0x00975e44[95]);
	FUN_0086d182(&g_unk0x00975e44[95], FUN_0077a3bc, 0, 0, 49, flag, 0);
}

// FUNCTION: ISLAND2 0x0077ab99
void FUN_0077ab99(void* a)
{
	FUN_0077a89d(a);
	FUN_0086d47c(&g_unk0x00975e44[16]);
	FUN_0086d507(g_unk0x00975e44[16].unk0x5c, 67);
	memset(a, 0, sizeof(struct sUnk0077d329));
	FUN_0086d182(&g_unk0x00975e44[16], FUN_0077d329, a, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[17]);
	FUN_0086d507(g_unk0x00975e44[17].unk0x5c, 67);
	memset(a, 0, sizeof(struct sUnk0077d329));
	FUN_0086d182(&g_unk0x00975e44[17], FUN_0077d329, a, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[18]);
	FUN_0086d507(g_unk0x00975e44[18].unk0x5c, 67);
	memset(a, 0, sizeof(struct sUnk0077d329));
	FUN_0086d182(&g_unk0x00975e44[18], FUN_0077d329, a, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[19]);
	FUN_0086d507(g_unk0x00975e44[19].unk0x5c, 67);
	memset(a, 0, sizeof(struct sUnk0077d329));
	FUN_0086d182(&g_unk0x00975e44[19], FUN_0077d329, a, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[20]);
	FUN_0086d507(g_unk0x00975e44[20].unk0x5c, 67);
	memset(a, 0, sizeof(struct sUnk0077d329));
	FUN_0086d182(&g_unk0x00975e44[20], FUN_0077d329, a, 0, 2, 0, 0);
}

// Gives the actors their behaviours, the first time (1) or again (0).
// FUNCTION: ISLAND2 0x0077ad91
void FUN_0077ad91(int a)
{
	struct Vector3 pos;
	struct sUnk004b882c data;

	FUN_0086d406(a);
	FUN_0042b740("_Data\\GENERICBITS\\Backdrop\\");
	if (g_unk0x00979ca0)
		FUN_00429d30(4.0f, 80.0f, 200.0f, 100.0f, 0, 1);
	else
		FUN_00429d30(4.0f, 100.0f, 300.0f, 200.0f, 0, 1);
	g_unk0x05de1e80 = 0;
	FUN_0087b769(0, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(1, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(2, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(3, 113, 121, 130, 129, 0.032f);
	FUN_004232a3(g_unk0x00975e44[2].unk0x08, 27, 0.0f);
	g_unk0x009749b8 = 27;
	FUN_00429580(&g_unk0x00975e44[1]);
	FUN_00884370(1, "_Data\\z40OGL\\Waypoints\\W_PATH");
	FUN_00884370(2, "_Data\\z40OGL\\Waypoints\\W_CSM");
	FUN_0077ab99(&data);
	if (FUN_00411495(88) < 65) {
		FUN_0077ed96();
		FUN_0087b9f9(63, 16.0f);
		FUN_004478a9(1, 62, &pos);
		g_unk0x00975e44[2].unk0x0c.y = pos.y;
		g_unk0x00975e44[2].unk0x0c.x = pos.x;
		g_unk0x00975e44[2].unk0x0c.z = pos.z;
		FUN_0087dc90("_DATA/messages/OG/English/OGLhol1.str");
	}
	else {
		FUN_0087b9f9(3, 16.0f);
		FUN_0087b720("_DATA/messages/OG/English/OGLfsm2.str");
		FUN_0087dc90("_DATA/messages/OG/English/OGLhol2.str");
		FUN_0077f448();
	}
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 11);
	FUN_004114b7(94, 1);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_0077c0dc, 0, 0, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_00873d10, 0, 1, 94, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_00878c2c, 0, 2, 94, 4, 4);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_0077c4de, 0, 3, 94, 32, 32);
	g_unk0x05de1e7c = 29;
	g_unk0x05de1da4 = -7.0f;
	g_unk0x05de1ca0 = -96.0f;
	g_unk0x009ccb08 = &g_unk0x00975e44[2].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	FUN_0042b150(&g_unk0x00975e44[5], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[5]);
	FUN_0086d507(g_unk0x00975e44[5].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[5], FUN_0077dcf2, 0, 0, 2, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[5], FUN_0087e961, 0, 1, 98, 0, 0);
	// Only in the German program.
	if (!IsEnglishEdition()) {
		struct sUnk0087d84eB figure;

		memset(&figure, 0, sizeof(figure));
		figure.unk0x04 = 0.75f;
		figure.unk0x08 = 0.75f;
		figure.unk0x10 = 1;
		figure.unk0x14 = -1;
		figure.unk0x18 = 136;
		figure.unk0x1c = 'A';
		figure.unk0x1e = 'C';
		figure.unk0x20 = -1;
		FUN_0086d182(&g_unk0x00975e44[5], FUN_0087d84e, &figure, 2, 1, 1, 1);
	}
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d507(g_unk0x00975e44[0].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_0077d5d8, &data, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[72]);
	FUN_0086d507(g_unk0x00975e44[72].unk0x5c, 19);
	memset(&data, 0, sizeof(data));
	data.unk0x17 = 255;
	data.unk0x14 = -1;
	data.unk0x18 = 0.0f;
	data.unk0x28 = 2;
	data.unk0x24 = 0;
	FUN_0086d182(&g_unk0x00975e44[72], FUN_004b882c, &data, 0, 88, 0x7fff, 0x40);
	memset(&data, 0, sizeof(data));
	data.unk0x17 = 1;
	data.unk0x14 = 63;
	data.unk0x18 = 2.0f;
	data.unk0x28 = -1;
	data.unk0x1c = 256;
	data.unk0x20 = 1;
	data.unk0x24 = 2;
	data.unk0x34 = 32;
	FUN_0086d182(&g_unk0x00975e44[72], FUN_004b882c, &data, 1, 88, 0x7fff, 0x40);
	memset(&data, 0, sizeof(data));
	data.unk0x17 = 255;
	data.unk0x14 = -1;
	data.unk0x18 = 0.0f;
	data.unk0x28 = 0;
	data.unk0x24 = 0;
	FUN_0086d182(&g_unk0x00975e44[72], FUN_004b882c, &data, 2, 88, 0x7fff, 0x42);
	memset(&data, 0, sizeof(data));
	data.unk0x17 = 1;
	data.unk0x14 = 3;
	data.unk0x18 = 2.0f;
	data.unk0x28 = 1;
	data.unk0x1c = 257;
	data.unk0x20 = 1;
	data.unk0x24 = 2;
	data.unk0x34 = 32;
	FUN_0086d182(&g_unk0x00975e44[72], FUN_004b882c, &data, 3, 88, 0x7fff, 0x42);
	g_unk0x00975e44[122].unk0x60 = 0x20;
	g_unk0x00975e44[0].unk0x60 |= 0x10;
}

// FUNCTION: ISLAND2 0x0077b33f
void FUN_0077b33f()
{
	FUN_0086d724();
	FUN_0087b736();
	FUN_0087dca6();
}

// FUNCTION: ISLAND2 0x0077b35a
void FUN_0077b35a()
{
	g_unk0x05d50a20 = FUN_00429eb0("ogel");
	FUN_007a8010();
	FUN_00795abe();
	FUN_004298a0("z40OGL");
	FUN_0042c9a0("GENERICBITS");
	FUN_0077a510();
	FUN_0077ad91(1);
	FUN_0077a839();
}

// FUNCTION: ISLAND2 0x0077b3b0
void FUN_0077b3b0()
{
	FUN_0077f940();
	FUN_0077ad91(0);
}

// FUNCTION: ISLAND2 0x0077b3cb
void FUN_0077b3cb()
{
	FUN_0077b33f();
	FUN_0086cef0();
}
