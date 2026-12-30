#include "DrawHUD.h"
#include "Manager.h"
#include "SGGen.h"
#include "SGwalk.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"

#include "Common/Z03PPH/c_hdrs/AGobs.h"
#include "Common/Z03PPH/c_hdrs/ClimLadr.h"
#include "Common/Z03PPH/c_hdrs/PeppComp.h"
#include "Common/Z03PPH/c_hdrs/PeppHse.h"
#include "Common/Z03PPH/c_hdrs/Trophy.h"
#include "Common/Z03PPH/c_hdrs/unk005b8000.h"
#include "Common/Z03PPH/c_hdrs/unk005bb730.h"

// No assert names this file.

int g_unk0x05d4d388;
class cUnk860c80* g_unk0x05d4d38c;
int g_unk0x05d4d390;
int g_unk0x05d4d394;
int g_unk0x05d4d398;
int g_unk0x05d4d39c;
int g_unk0x05d4d3a0;
int g_unk0x05d4d3a4;
int g_unk0x05d4d3a8[23];
int g_unk0x05d4d404;
int g_unk0x05d4d408;
int g_unk0x05d4d40c;
int g_unk0x05d4d410;

// Loads the sounds.
// FUNCTION: ISLAND2 0x005b8000
void FUN_005b8000()
{
	FUN_0041dcc5();
	FUN_00417c0c(27);
	g_unk0x05d4d388 = FUN_0042a180(642);
	g_unk0x05d4d410 = FUN_0042a180(643);
	g_unk0x05d4d3a4 = FUN_0042a180(644);
	g_unk0x05d4d404 = FUN_0042a180(645);
	g_unk0x05d4d408 = FUN_0042a180(646);
	g_unk0x05d4d40c = FUN_0042a180(665);
	g_unk0x05d4d3a0 = FUN_0042a180(666);
	g_unk0x05d4d3a8[0] = FUN_0042a180(650);
	g_unk0x05d4d3a8[1] = FUN_0042a180(664);
	g_unk0x05d4d3a8[2] = FUN_0042a180(651);
	g_unk0x05d4d3a8[3] = FUN_0042a180(654);
	g_unk0x05d4d3a8[4] = FUN_0042a180(658);
	g_unk0x05d4d3a8[5] = FUN_0042a180(659);
	g_unk0x05d4d3a8[6] = FUN_0042a180(663);
	g_unk0x05d4d3a8[7] = FUN_0042a180(655);
	g_unk0x05d4d3a8[8] = FUN_0042a180(653);
	g_unk0x05d4d3a8[9] = FUN_0042a180(648);
	g_unk0x05d4d3a8[10] = FUN_0042a180(662);
	g_unk0x05d4d3a8[11] = FUN_0042a180(656);
	g_unk0x05d4d3a8[12] = FUN_0042a180(652);
	g_unk0x05d4d3a8[13] = FUN_0042a180(660);
	g_unk0x05d4d3a8[14] = FUN_0042a180(661);
	g_unk0x05d4d3a8[15] = FUN_0042a180(657);
	g_unk0x05d4d3a8[16] = FUN_0042a180(46);
	g_unk0x05d4d3a8[17] = FUN_0042a180(227);
	g_unk0x05d4d3a8[18] = FUN_0042a180(338);
	g_unk0x05d4d3a8[19] = FUN_0042a180(258);
	g_unk0x05d4d3a8[20] = FUN_0042a180(669);
	g_unk0x05d4d3a8[21] = FUN_0042a180(764);
	g_unk0x05d4d3a8[22] = FUN_0042a180(814);
	g_unk0x05d4d390 = FUN_0042a180(674);
	g_unk0x05d4d394 = FUN_0042a180(675);
	g_unk0x05d4d398 = FUN_0042a180(676);
	g_unk0x05d4d39c = FUN_0042a180(677);
}

// FUNCTION: ISLAND2 0x005b827c
void FUN_005b827c()
{
	FUN_0041dcc0();
}

// Gives the actors their behaviours, the first time (1) or again (0).
// Unused space: 4 bytes, here tmp.
// FUNCTION: ISLAND2 0x005b828d
void FUN_005b828d(int a)
{
	int tmp;
	struct sUnk0041abfe* pNode;
	struct sUnk005ba38c params;
	int type = 0;

	FUN_0086d406(a);
	g_unk0x009749b8 = 27;
	FUN_0086d47c(&g_unk0x00975e44[33]);
	FUN_0086d507(g_unk0x00975e44[33].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[33], FUN_005bb3bf, 0, 0, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[33], FUN_00873d10, &type, 1, 94, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[33], FUN_005b7ef5, 0, 2, 94, 4, 4);
	FUN_0086d182(&g_unk0x00975e44[33], FUN_005bad87, 0, 3, 94, 2, 2);
	FUN_0086d182(&g_unk0x00975e44[33], FUN_005bb1a2, 0, 4, 94, 32, 32);
	FUN_0042b150(&g_unk0x00975e44[33], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[33], 1);
	FUN_004114b7(94, 1);
	g_unk0x009ccb08 = &g_unk0x00975e44[33].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	FUN_0086d47c(&g_unk0x00975e44[6]);
	FUN_0086d507(g_unk0x00975e44[6].unk0x5c, 11);
	pNode = FUN_0086d182(&g_unk0x00975e44[6], FUN_005b9ae4, 0, 0, 2, 1, 1);
	params.unk0x00 = 64;
	params.unk0x04 = 32;
	params.unk0x08 = 1;
	FUN_0086d47c(&g_unk0x00975e44[18]);
	pNode = FUN_0086d182(&g_unk0x00975e44[18], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[18].unk0x64 = 5;
	FUN_0042b150(&g_unk0x00975e44[18], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[18], 1);
	params.unk0x00 = 213;
	params.unk0x04 = 200;
	params.unk0x08 = 6;
	FUN_0086d47c(&g_unk0x00975e44[19]);
	pNode = FUN_0086d182(&g_unk0x00975e44[19], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[19].unk0x64 = 17;
	FUN_0042b150(&g_unk0x00975e44[19], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[19], 1);
	params.unk0x00 = 147;
	params.unk0x04 = 75;
	params.unk0x08 = 5;
	FUN_0086d47c(&g_unk0x00975e44[26]);
	pNode = FUN_0086d182(&g_unk0x00975e44[26], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[26].unk0x64 = 15;
	FUN_0042b150(&g_unk0x00975e44[26], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[26], 1);
	params.unk0x00 = 220;
	params.unk0x04 = 30;
	params.unk0x08 = 8;
	FUN_0086d47c(&g_unk0x00975e44[27]);
	pNode = FUN_0086d182(&g_unk0x00975e44[27], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[27].unk0x64 = 20;
	FUN_0042b150(&g_unk0x00975e44[27], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[27], 1);
	params.unk0x00 = 214;
	params.unk0x04 = 39;
	params.unk0x08 = 9;
	FUN_0086d47c(&g_unk0x00975e44[28]);
	pNode = FUN_0086d182(&g_unk0x00975e44[28], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[28].unk0x64 = 22;
	FUN_0042b150(&g_unk0x00975e44[28], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[28], 1);
	params.unk0x00 = 26;
	params.unk0x04 = 135;
	params.unk0x08 = 10;
	FUN_0086d47c(&g_unk0x00975e44[29]);
	pNode = FUN_0086d182(&g_unk0x00975e44[29], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[29].unk0x64 = 27;
	FUN_0042b150(&g_unk0x00975e44[29], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[29], 1);
	params.unk0x00 = 68;
	params.unk0x04 = 41;
	params.unk0x08 = 13;
	FUN_0086d47c(&g_unk0x00975e44[30]);
	pNode = FUN_0086d182(&g_unk0x00975e44[30], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[30].unk0x64 = 39;
	FUN_0042b150(&g_unk0x00975e44[30], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[30], 1);
	params.unk0x00 = 61;
	params.unk0x04 = 47;
	params.unk0x08 = 2;
	FUN_0086d47c(&g_unk0x00975e44[12]);
	pNode = FUN_0086d182(&g_unk0x00975e44[12], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[12].unk0x64 = 8;
	FUN_0042b150(&g_unk0x00975e44[12], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[12], 1);
	params.unk0x00 = 203;
	params.unk0x04 = 24;
	params.unk0x08 = 3;
	FUN_0086d47c(&g_unk0x00975e44[13]);
	pNode = FUN_0086d182(&g_unk0x00975e44[13], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[13].unk0x64 = 9;
	FUN_0042b150(&g_unk0x00975e44[13], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[13], 1);
	params.unk0x00 = 35;
	params.unk0x04 = 59;
	params.unk0x08 = 4;
	FUN_0086d47c(&g_unk0x00975e44[24]);
	pNode = FUN_0086d182(&g_unk0x00975e44[24], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[24].unk0x64 = 10;
	FUN_0042b150(&g_unk0x00975e44[24], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[24], 1);
	params.unk0x00 = 72;
	params.unk0x04 = 20;
	params.unk0x08 = 7;
	FUN_0086d47c(&g_unk0x00975e44[15]);
	pNode = FUN_0086d182(&g_unk0x00975e44[15], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[15].unk0x64 = 18;
	FUN_0042b150(&g_unk0x00975e44[15], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[15], 1);
	params.unk0x00 = 136;
	params.unk0x04 = 56;
	params.unk0x08 = 18;
	FUN_0086d47c(&g_unk0x00975e44[16]);
	pNode = FUN_0086d182(&g_unk0x00975e44[16], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[16].unk0x64 = 21;
	FUN_0042b150(&g_unk0x00975e44[16], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[16], 1);
	params.unk0x00 = 157;
	params.unk0x04 = 74;
	params.unk0x08 = 11;
	FUN_0086d47c(&g_unk0x00975e44[20]);
	pNode = FUN_0086d182(&g_unk0x00975e44[20], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[20].unk0x64 = 28;
	FUN_0042b150(&g_unk0x00975e44[20], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[20], 1);
	params.unk0x00 = 134;
	params.unk0x04 = 155;
	params.unk0x08 = 12;
	FUN_0086d47c(&g_unk0x00975e44[21]);
	pNode = FUN_0086d182(&g_unk0x00975e44[21], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[21].unk0x64 = 36;
	FUN_0042b150(&g_unk0x00975e44[21], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[21], 1);
	params.unk0x00 = 63;
	params.unk0x04 = 218;
	params.unk0x08 = 14;
	FUN_0086d47c(&g_unk0x00975e44[22]);
	pNode = FUN_0086d182(&g_unk0x00975e44[22], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[22].unk0x64 = 41;
	FUN_0042b150(&g_unk0x00975e44[22], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[22], 1);
	params.unk0x00 = 207;
	params.unk0x04 = 150;
	params.unk0x08 = 15;
	FUN_0086d47c(&g_unk0x00975e44[23]);
	pNode = FUN_0086d182(&g_unk0x00975e44[23], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[23].unk0x64 = 0;
	FUN_0042b150(&g_unk0x00975e44[23], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[23], 1);
	params.unk0x00 = 209;
	params.unk0x04 = 170;
	params.unk0x08 = 16;
	FUN_0086d47c(&g_unk0x00975e44[14]);
	pNode = FUN_0086d182(&g_unk0x00975e44[14], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[14].unk0x64 = 38;
	FUN_0042b150(&g_unk0x00975e44[14], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[14], 1);
	params.unk0x00 = 67;
	params.unk0x04 = 44;
	params.unk0x08 = 17;
	FUN_0086d47c(&g_unk0x00975e44[25]);
	pNode = FUN_0086d182(&g_unk0x00975e44[25], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[25].unk0x64 = 39;
	FUN_0042b150(&g_unk0x00975e44[25], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[25], 1);
	params.unk0x00 = 144;
	params.unk0x04 = 206;
	params.unk0x08 = 20;
	FUN_0086d47c(&g_unk0x00975e44[11]);
	pNode = FUN_0086d182(&g_unk0x00975e44[11], FUN_005ba5e4, &params, 0, 2, 1, 1);
	g_unk0x00975e44[11].unk0x64 = 7;
	FUN_0042b150(&g_unk0x00975e44[20], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[20], 1);
	params.unk0x00 = 185;
	params.unk0x04 = 23;
	params.unk0x08 = 21;
	FUN_0086d47c(&g_unk0x00975e44[9]);
	pNode = FUN_0086d182(&g_unk0x00975e44[9], FUN_005ba5e4, &params, 0, 2, 1, 1);
	g_unk0x00975e44[9].unk0x64 = 0;
	FUN_0042b150(&g_unk0x00975e44[20], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[20], 1);
	params.unk0x00 = 143;
	params.unk0x04 = 37;
	params.unk0x08 = 22;
	FUN_0086d47c(&g_unk0x00975e44[8]);
	pNode = FUN_0086d182(&g_unk0x00975e44[8], FUN_005ba5e4, &params, 0, 2, 1, 1);
	g_unk0x00975e44[8].unk0x64 = 40;
	FUN_0042b150(&g_unk0x00975e44[20], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[20], 1);
	params.unk0x00 = 73;
	params.unk0x04 = 18;
	params.unk0x08 = 19;
	FUN_0086d47c(&g_unk0x00975e44[10]);
	pNode = FUN_0086d182(&g_unk0x00975e44[10], FUN_005ba5e4, &params, 0, 2, 1, 1);
	g_unk0x00975e44[10].unk0x64 = 2;
	FUN_0042b150(&g_unk0x00975e44[20], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[20], 1);
	params.unk0x00 = 141;
	params.unk0x04 = 192;
	params.unk0x08 = 0;
	FUN_0086d47c(&g_unk0x00975e44[17]);
	pNode = FUN_0086d182(&g_unk0x00975e44[17], FUN_005ba38c, &params, 0, 2, 1, 1);
	g_unk0x00975e44[17].unk0x64 = 2;
	FUN_0042b150(&g_unk0x00975e44[17], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[17], 1);
	g_unk0x05d3fde0.unk0x42c.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x42c.unk0x04 = FUN_00445fab("_data\\Overlays\\z03pph\\");
	g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x08[0].unk0x00 = -1;
	g_unk0x05d3fde0.unk0x45c.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x68.unk0xcc = 0;
	g_unk0x05d3fde0.unk0x68.unk0x04[0] = '\0';
	g_unk0x05d3fde0.unk0x208.unk0xcc = 0;
	g_unk0x05d3fde0.unk0x208.unk0x04[0] = '\0';
	FUN_0042b150(&g_unk0x00975e44[0], 255, 4);
	FUN_0042b150(&g_unk0x00975e44[1], 255, 4);
	FUN_0042b150(&g_unk0x00975e44[2], 255, 4);
	FUN_0042b150(&g_unk0x00975e44[3], 255, 4);
	FUN_0042b150(&g_unk0x00975e44[31], 255, 4);
	FUN_0042b150(&g_unk0x00975e44[32], 255, 4);
	g_unk0x00975e44[3].unk0x60 |= 0x10;
	FUN_0086d47c(&g_unk0x00975e44[0]);
	pNode = FUN_0086d182(&g_unk0x00975e44[0], FUN_005ba16e, &params, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	pNode = FUN_0086d182(&g_unk0x00975e44[2], FUN_005b9fd1, &params, 0, 2, 1, 1);
}

// FUNCTION: ISLAND2 0x005b9326
void FUN_005b9326()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x005b9337
void FUN_005b9337()
{
	FUN_00440fe0(0);
	FUN_00441036("z02lgi", "li");
}

// FUNCTION: ISLAND2 0x005b935f
void FUN_005b935f()
{
	FUN_005bf222();
	FUN_005bb730();
	FUN_005b9337();
	FUN_004298a0("z03pph");
	g_unk0x05d4d38c = FUN_00429eb0("menu");
	FUN_005b828d(1);
	FUN_00429d30(5.0f, 400.0f, 400.0f, 100.0f, 0xffff, 1);
}

// FUNCTION: ISLAND2 0x005b93c6
void FUN_005b93c6()
{
	FUN_005bbd40();
	FUN_005b828d(0);
}

// FUNCTION: ISLAND2 0x005b93e1
void FUN_005b93e1()
{
	FUN_005b9326();
	FUN_0086cef0();
}
