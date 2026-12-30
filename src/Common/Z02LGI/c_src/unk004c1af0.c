#include <string.h>

#include "Common/Z02LGI/c_hdrs/botPConly.h"
#include "Common/Z02LGI/c_hdrs/BrickBot.h"
#include "Common/Z02LGI/c_hdrs/building.h"
#include "Common/Z02LGI/c_hdrs/Footy.h"
#include "Common/Z02LGI/c_hdrs/Human1.h"
#include "Common/Z02LGI/c_hdrs/LGI_FSM.h"
#include "Common/Z02LGI/c_hdrs/MeetPepp.h"
#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "Common/Z02LGI/c_hdrs/SupaStat.h"
#include "Common/Z02LGI/c_hdrs/Turn2Pep.h"
#include "Common/Z02LGI/c_hdrs/unk0045c6a0.h"
#include "Common/Z02LGI/c_hdrs/unk004b9290.h"
#include "Common/Z02LGI/c_hdrs/unk004c1af0.h"
#include "hOLO.h"
#include "maths.h"
#include "Pizza.h"
#include "SGBoat.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00421f40.h"

// No assert names this file.
// Evidence for "g_unk0x05d4a350 < 59 ? -1 : -1": the code still has the choice, and FUN_004c7230 has the same with 20 and -1.

// FUNCTION: ISLAND2 0x004c1af0
void FUN_004c1af0()
{
	g_unk0x00975e44[131].unk0x60 &= ~2;
	g_unk0x00975e44[377].unk0x60 &= ~2;
	g_unk0x00975e44[376].unk0x60 &= ~2;
	g_unk0x00975e44[375].unk0x60 &= ~2;
	g_unk0x00975e44[167].unk0x60 &= ~2;
	g_unk0x00975e44[168].unk0x60 &= ~2;
	g_unk0x00975e44[169].unk0x60 &= ~2;
	g_unk0x00975e44[129].unk0x60 &= ~2;
	g_unk0x00975e44[166].unk0x60 &= ~2;
	if (g_unk0x05d4a350 < 8)
		g_unk0x00975e44[128].unk0x60 &= ~2;
	FUN_0045c6e7(&g_unk0x00975e44[128]);
	FUN_0086d366(g_unk0x05d4a34c->unk0x5c, 32.0f);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004b90cc));
	FUN_0086d182(g_unk0x05d4a34c, FUN_004b90cc, g_unk0x05d4a338, g_unk0x05d4a348++, 1, 1, 1);
	FUN_0045d274(0.1f, 2, DEGREES(135), 257, -1);
	FUN_0045d274(-0.1f, 3, DEGREES(-135), 513, -1);
	FUN_0045d274(0.1f, 4, DEGREES(135), 513, -1);
	FUN_0045d274(-0.1f, 5, DEGREES(-135), 257, -1);
	g_unk0x00975e44[127].unk0x60 &= ~2;
	g_unk0x00975e44[126].unk0x60 &= ~2;
	if (g_unk0x05d4a350 < 8)
		g_unk0x00975e44[124].unk0x60 &= ~2;
	FUN_0045c6e7(&g_unk0x00975e44[124]);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004b882c));
	DATA(sUnk004b882c)->unk0x14 = -1;
	DATA(sUnk004b882c)->unk0x28 = 0;
	DATA(sUnk004b882c)->unk0x24 = 1;
	DATA(sUnk004b882c)->unk0x20 = 2;
	DATA(sUnk004b882c)->unk0x1c = 81;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004b882c, g_unk0x05d4a338, g_unk0x05d4a348++, 81, 32767, 1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004b882c));
	DATA(sUnk004b882c)->unk0x14 = -1;
	DATA(sUnk004b882c)->unk0x28 = 5;
	DATA(sUnk004b882c)->unk0x24 = 1;
	DATA(sUnk004b882c)->unk0x20 = 256;
	DATA(sUnk004b882c)->unk0x1c = 277;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004b882c, g_unk0x05d4a338, g_unk0x05d4a348++, 88, 32767, 11);
	if (g_unk0x05d4a350 <= 10) {
		memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004d0510));
		DATA(sUnk004d0510)->unk0x00 = 0.1f;
		DATA(sUnk004d0510)->unk0x04 = 1;
		DATA(sUnk004d0510)->unk0x08 = PI / 2;
		DATA(sUnk004d0510)->unk0x0c = 512;
		DATA(sUnk004d0510)->unk0x10 = 5;
		FUN_0086d182(g_unk0x05d4a34c, FUN_004d0510, g_unk0x05d4a338, g_unk0x05d4a348++, 88, 32767, 9);
		memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004d0510));
		DATA(sUnk004d0510)->unk0x00 = -0.1f;
		DATA(sUnk004d0510)->unk0x04 = 2;
		DATA(sUnk004d0510)->unk0x08 = -PI / 2;
		DATA(sUnk004d0510)->unk0x0c = 256;
		DATA(sUnk004d0510)->unk0x10 = 5;
		FUN_0086d182(g_unk0x05d4a34c, FUN_004d0510, g_unk0x05d4a338, g_unk0x05d4a348++, 88, 32767, 9);
	}
	else {
		FUN_0045d274(0.1f, 1, PI / 2, 512, 4);
		FUN_0045d274(-0.1f, 2, -PI / 2, 256, 4);
	}
	FUN_0045d313(0.01f, 4, DEGREES(90), DEGREES(-210), 32);
	if (g_unk0x05d4a350 < 8)
		g_unk0x00975e44[125].unk0x60 &= ~2;
	FUN_0045c6e7(&g_unk0x00975e44[125]);
	FUN_0045d274(-0.1f, 1, -PI / 2, 256, 3);
	FUN_0045d274(0.1f, 2, DEGREES(135), 257, -1);
	FUN_0045d274(-0.1f, 3, DEGREES(-135), 513, -1);
	FUN_0045d274(0.1f, 4, DEGREES(135), 513, -1);
	FUN_0045d274(-0.1f, 5, DEGREES(-135), 257, -1);
	g_unk0x00975e44[115].unk0x60 &= ~2;
	g_unk0x00975e44[113].unk0x60 &= ~2;
	g_unk0x00975e44[114].unk0x60 &= ~2;
	g_unk0x00975e44[155].unk0x60 &= ~2;
	g_unk0x00975e44[130].unk0x60 &= ~2;
	g_unk0x00975e44[118].unk0x60 &= ~2;
	g_unk0x00975e44[117].unk0x60 &= ~2;
	g_unk0x00975e44[123].unk0x60 &= ~2;
	g_unk0x00975e44[112].unk0x60 &= ~2;
	g_unk0x00975e44[121].unk0x60 &= ~2;
	g_unk0x00975e44[173].unk0x60 &= ~2;
	g_unk0x00975e44[165].unk0x60 &= ~2;
	g_unk0x00975e44[122].unk0x60 &= ~2;
	g_unk0x00975e44[374].unk0x60 &= ~2;
	g_unk0x00975e44[378].unk0x60 &= ~2;
	g_unk0x00975e44[379].unk0x60 &= ~2;
	g_unk0x00975e44[120].unk0x60 &= ~2;
	g_unk0x00975e44[119].unk0x60 &= ~2;
	if (g_unk0x05d4a350 < 8)
		g_unk0x00975e44[116].unk0x60 &= ~2;
	FUN_0045c6e7(&g_unk0x00975e44[116]);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004b882c));
	DATA(sUnk004b882c)->unk0x16 = 6;
	DATA(sUnk004b882c)->unk0x00[0] = 201;
	DATA(sUnk004b882c)->unk0x00[1] = 87;
	DATA(sUnk004b882c)->unk0x00[2] = 168;
	DATA(sUnk004b882c)->unk0x00[3] = 398;
	DATA(sUnk004b882c)->unk0x00[4] = 192;
	DATA(sUnk004b882c)->unk0x00[5] = 196;
	DATA(sUnk004b882c)->unk0x17 = 1;
	DATA(sUnk004b882c)->unk0x18 = 4.0f;
	DATA(sUnk004b882c)->unk0x28 = 6;
	DATA(sUnk004b882c)->unk0x24 = 1;
	DATA(sUnk004b882c)->unk0x20 = 512;
	DATA(sUnk004b882c)->unk0x1c = 277;
	DATA(sUnk004b882c)->unk0x26 = 1;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004b882c, g_unk0x05d4a338, g_unk0x05d4a348++, 88, 32767, 12);
	FUN_0045d313(-0.01f, 4, DEGREES(60), DEGREES(-230), 32);
	DATA(sUnk0087b32c)->unk0x00 = 0;
	DATA(sUnk0087b32c)->unk0x08 = &g_unk0x00975e44[365];
	DATA(sUnk0087b32c)->unk0x0c = &g_unk0x00975e44[364];
	DATA(sUnk0087b32c)->unk0x04 = &g_unk0x00975e44[361];
	DATA(sUnk0087b32c)->unk0x10 = &g_unk0x00975e44[392];
	if (g_unk0x05d4a350 < 10)
		g_unk0x00975e44[163].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[163]);
	FUN_0086d507(g_unk0x00975e44[163].unk0x5c, 38);
	FUN_0086d182(&g_unk0x00975e44[163], FUN_0087b32c, g_unk0x05d4a338, 0, 130, 0, 0);
	g_unk0x00975e44[170].unk0x60 &= ~2;
	g_unk0x00975e44[171].unk0x60 &= ~2;
	g_unk0x00975e44[164].unk0x60 &= ~2;
}

// FUNCTION: ISLAND2 0x004c2555
void FUN_004c2555()
{
	FUN_0045c6a0(&g_unk0x00975e44[31], 92, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 216, 0.22f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
	DATA(sUnk00459290)->unk0x50 = -3;
	DATA(sUnk00459290)->unk0x52 = 115;
	FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 1, 1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
	DATA(sUnk00459290)->unk0x50 = 1;
	DATA(sUnk00459290)->unk0x52 = 114;
	DATA(sUnk00459290)->unk0x00[0] = 216;
	DATA(sUnk00459290)->unk0x3c[0] = 4;
	DATA(sUnk00459290)->unk0x14[0] = 48;
	DATA(sUnk00459290)->unk0x58 = 1.5f;
	FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 32, 32);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004caf83));
	DATA(sUnk004caf83)->unk0x04 = g_unk0x05d4a334;
	DATA(sUnk004caf83)->unk0x00 = 16;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004caf83, g_unk0x05d4a338, g_unk0x05d4a348++, 145, 16, 16);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
	DATA(sUnk00459290)->unk0x50 = 1;
	DATA(sUnk00459290)->unk0x00[0] = 252;
	DATA(sUnk00459290)->unk0x3c[0] = 4;
	DATA(sUnk00459290)->unk0x14[0] = 16;
	DATA(sUnk00459290)->unk0x52 = 125;
	DATA(sUnk00459290)->unk0x58 = 2.2f;
	FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 16, 16);
	FUN_0045cef4(120, &g_unk0x00975e44[17], 0, 0);
	if (FUN_00411495(27) & 0x4000)
		g_unk0x00975e44[22].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[22], 27, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 215, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	DATA(sUnk004cce41)->unk0x00 = 92;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004d84a3));
	DATA(sUnk004d84a3)->unk0x00 = 255;
	DATA(sUnk004d84a3)->unk0x04 = 252;
	DATA(sUnk004d84a3)->unk0x08 = &g_unk0x00975e44[31];
	FUN_0086d182(g_unk0x05d4a34c, FUN_004d84a3, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 1, 0);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
	DATA(sUnk00459290)->unk0x3c[0] = 2;
	DATA(sUnk00459290)->unk0x00[0] = 212;
	DATA(sUnk00459290)->unk0x14[0] = 16;
	DATA(sUnk00459290)->unk0x50 = 2;
	DATA(sUnk00459290)->unk0x52 = 275;
	FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 17, 0);
	FUN_0045d13f(289);
	g_unk0x008aa330 = 1.5f;
	FUN_0045cb15(-5, 280);
	g_unk0x008aa330 = 1.0f;
	FUN_0087b7bf(&g_unk0x00975e44[32], &g_unk0x00975e44[20], &g_unk0x00975e44[21]);
	FUN_0045c6a0(&g_unk0x00975e44[32], 107, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 409, 0.22f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 1);
	DATA(sUnk004cb3f9Data)->unk0x00 = 112;
	DATA(sUnk004cb3f9Data)->unk0x04 = 0;
	DATA(sUnk004cb3f9Data)->unk0x0e = 1;
	DATA(sUnk004cb3f9Data)->unk0x0c = 410;
	DATA(sUnk004cb3f9Data)->unk0x0a = 128;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cb3f9, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 144, 144);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cb3f9Data));
	DATA(sUnk004cb3f9Data)->unk0x00 = 112;
	DATA(sUnk004cb3f9Data)->unk0x04 = 0;
	DATA(sUnk004cb3f9Data)->unk0x0e = 1;
	DATA(sUnk004cb3f9Data)->unk0x0c = 407;
	DATA(sUnk004cb3f9Data)->unk0x08 = 16;
	DATA(sUnk004cb3f9Data)->unk0x06 = 2;
	DATA(sUnk004cb3f9Data)->unk0x0a = 128;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cb3f9, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 128, 128);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
	DATA(sUnk00459290)->unk0x50 = 2;
	DATA(sUnk00459290)->unk0x51 = 1;
	DATA(sUnk00459290)->unk0x00[0] = 413;
	DATA(sUnk00459290)->unk0x3c[0] = 16;
	DATA(sUnk00459290)->unk0x14[0] = 32;
	DATA(sUnk00459290)->unk0x00[1] = 407;
	DATA(sUnk00459290)->unk0x52 = 125;
	DATA(sUnk00459290)->unk0x58 = 2.0f;
	FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 17, 16);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
	DATA(sUnk00459290)->unk0x50 = 2;
	DATA(sUnk00459290)->unk0x51 = 1;
	DATA(sUnk00459290)->unk0x00[0] = 408;
	DATA(sUnk00459290)->unk0x3c[0] = 16;
	DATA(sUnk00459290)->unk0x14[0] = 64;
	DATA(sUnk00459290)->unk0x00[1] = 410;
	DATA(sUnk00459290)->unk0x52 = 125;
	DATA(sUnk00459290)->unk0x58 = 2.0f;
	FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 17, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-4, 115);
	if (FUN_00411495(65) & 0x4000)
		g_unk0x00975e44[20].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[20], 65, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 407, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	DATA(sUnk004cb3f9Data)->unk0x00 = 145;
	DATA(sUnk004cb3f9Data)->unk0x04 = 0;
	DATA(sUnk004cb3f9Data)->unk0x0e = 1;
	DATA(sUnk004cb3f9Data)->unk0x0c = 410;
	DATA(sUnk004cb3f9Data)->unk0x0a = 32;
	DATA(sUnk004cb3f9Data)->unk0x08 = 128;
	DATA(sUnk004cb3f9Data)->unk0x06 = 16;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cb3f9, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 32, 32);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004ce238));
	DATA(sUnk004ce238)->unk0x04 = 407;
	DATA(sUnk004ce238)->unk0x0c = &g_unk0x00975e44[32];
	FUN_0086d182(g_unk0x05d4a34c, FUN_004ce238, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 1, 0);
	FUN_0045d13f(289);
	g_unk0x008aa330 = 1.5f;
	FUN_0045cb15(-5, 280);
	g_unk0x008aa330 = 1.0f;
	if (FUN_00411495(223) & 0x4000)
		g_unk0x00975e44[21].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[21], 223, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 410, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	DATA(sUnk004cb3f9Data)->unk0x00 = 145;
	DATA(sUnk004cb3f9Data)->unk0x04 = 0;
	DATA(sUnk004cb3f9Data)->unk0x0e = 1;
	DATA(sUnk004cb3f9Data)->unk0x0c = 407;
	DATA(sUnk004cb3f9Data)->unk0x0a = 64;
	DATA(sUnk004cb3f9Data)->unk0x08 = 128;
	DATA(sUnk004cb3f9Data)->unk0x06 = 16;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cb3f9, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 64, 64);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004ce238));
	DATA(sUnk004ce238)->unk0x04 = 410;
	DATA(sUnk004ce238)->unk0x0c = &g_unk0x00975e44[32];
	FUN_0086d182(g_unk0x05d4a34c, FUN_004ce238, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 1, 0);
	FUN_0045d13f(289);
	g_unk0x008aa330 = 1.5f;
	FUN_0045cb15(-5, 280);
	g_unk0x008aa330 = 1.0f;
}

// FUNCTION: ISLAND2 0x004c3173
void FUN_004c3173()
{
	g_unk0x00975e44[80].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[45], 168, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk0087d84eB));
	DATA(sUnk0087d84eB)->unk0x28 = g_unk0x05d4a33c;
	DATA(sUnk0087d84eB)->unk0x00 = g_unk0x05d4a340;
	DATA(sUnk0087d84eB)->unk0x04 = 2.0f;
	DATA(sUnk0087d84eB)->unk0x08 = 35.0f;
	DATA(sUnk0087d84eB)->unk0x0c = 0;
	DATA(sUnk0087d84eB)->unk0x10 = 120;
	DATA(sUnk0087d84eB)->unk0x14 = -1;
	DATA(sUnk0087d84eB)->unk0x18 = 0;
	DATA(sUnk0087d84eB)->unk0x1c = 65;
	DATA(sUnk0087d84eB)->unk0x1e = 67;
	DATA(sUnk0087d84eB)->unk0x20 = -1;
	DATA(sUnk0087d84eB)->unk0x24 = 0.0f;
	FUN_0086d182(g_unk0x05d4a34c, FUN_0087d84e, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 0, 0);
	FUN_0086d182(g_unk0x05d4a34c, FUN_004d697c, 0, g_unk0x05d4a348++, g_unk0x05d4a334, 0, 0);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cef4(120, &g_unk0x00975e44[16], 0, 0);
	g_unk0x008aa330 = 0.6f;
	g_unk0x008aa32c = 261;
	FUN_0045c6a0(&g_unk0x00975e44[43], 125, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(156, 202, 0.2f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(273, 156, 156, 0);
	FUN_0045cf96(128);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
	DATA(sUnk00459290)->unk0x58 = 0.6f;
	DATA(sUnk00459290)->unk0x50 = 5;
	DATA(sUnk00459290)->unk0x00[0] = 225;
	DATA(sUnk00459290)->unk0x00[1] = 229;
	DATA(sUnk00459290)->unk0x00[2] = 231;
	DATA(sUnk00459290)->unk0x00[3] = 202;
	DATA(sUnk00459290)->unk0x00[4] = 82;
	DATA(sUnk00459290)->unk0x52 = 261;
	FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 0, 0);
	g_unk0x008aa32c = 115;
	g_unk0x008aa330 = 1.0f;
	FUN_0045c6a0(&g_unk0x00975e44[37], 126, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 204, 0.2f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-2, 115);
	FUN_0045c6a0(&g_unk0x00975e44[36], 122, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 4, 0.2f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-2, 115);
	FUN_0045c6a0(&g_unk0x00975e44[35], 123, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 233, 0.22f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-3, 115);
	FUN_0045c6a0(&g_unk0x00975e44[34], 164, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 225, 0.175f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-3, 115);
	FUN_0045c6a0(&g_unk0x00975e44[33], 124, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 170, 0.15f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cb3f9Data));
	DATA(sUnk004cb3f9Data)->unk0x00 = 127;
	DATA(sUnk004cb3f9Data)->unk0x04 = 0;
	DATA(sUnk004cb3f9Data)->unk0x08 = 0;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cb3f9, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 64, 64);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
	DATA(sUnk00459290)->unk0x50 = 2;
	DATA(sUnk00459290)->unk0x00[0] = 169;
	DATA(sUnk00459290)->unk0x14[0] = 96;
	DATA(sUnk00459290)->unk0x3c[0] = 2;
	DATA(sUnk00459290)->unk0x00[1] = 170;
	DATA(sUnk00459290)->unk0x14[1] = 80;
	DATA(sUnk00459290)->unk0x3c[1] = 2;
	DATA(sUnk00459290)->unk0x52 = 115;
	FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[81]);
	g_unk0x05d4a348 = 0;
	FUN_0086d507(g_unk0x00975e44[81].unk0x5c, 134);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004d4068));
	FUN_0086d182(&g_unk0x00975e44[81], FUN_004d4068, g_unk0x05d4a338, g_unk0x05d4a348++, 124, 32, 32);
	FUN_0086d47c(&g_unk0x00975e44[82]);
	g_unk0x05d4a348 = 0;
	FUN_0086d507(g_unk0x00975e44[82].unk0x5c, 134);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004d4068));
	FUN_0086d182(&g_unk0x00975e44[82], FUN_004d4068, g_unk0x05d4a338, g_unk0x05d4a348++, 124, 16, 16);
	FUN_0045c6a0(&g_unk0x00975e44[28], 128, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 29, 0.21f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-2, 115);
	FUN_0045c6a0(&g_unk0x00975e44[27], 127, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 206, 0.2f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-2, 115);
	g_unk0x00975e44[10].unk0x60 &= ~2;
	FUN_0045c6e7(&g_unk0x00975e44[44]);
	FUN_0086d182(g_unk0x05d4a34c, FUN_0087e961, 0, g_unk0x05d4a348++, 98, 0, 0);
	FUN_0045c6a0(&g_unk0x00975e44[11], 98, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 185, 0.1f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	if (g_unk0x05d4a350 < 10)
		FUN_0045cc5b(184, 32, 32, 0);
	else {
		FUN_0041158c(98, 16384);
		memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
		DATA(sUnk00459290)->unk0x50 = 2;
		DATA(sUnk00459290)->unk0x00[0] = 184;
		DATA(sUnk00459290)->unk0x46[1] = 2;
		DATA(sUnk00459290)->unk0x00[1] = 192;
		DATA(sUnk00459290)->unk0x14[1] = 64;
		DATA(sUnk00459290)->unk0x3c[1] = 2;
		DATA(sUnk00459290)->unk0x52 = g_unk0x008aa32c;
		FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 64, 0);
	}
	FUN_0045cef4(120, &g_unk0x00975e44[16], 0, 0);
	FUN_0045c6a0(&g_unk0x00975e44[12], 97, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 164, 0.25f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-2, 115);
	FUN_0045c6a0(&g_unk0x00975e44[13], 104, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 180, 0.15f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-2, 115);
	FUN_0045c6a0(&g_unk0x00975e44[14], 96, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 19, 0.22f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-4, 115);
	FUN_0045c6a0(&g_unk0x00975e44[29], 105, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 76, 0.22f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-3, 115);
	g_unk0x00975e44[15].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[15], 95, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	if (g_unk0x05d4a350 < 10) {
		FUN_0045c6a0(&g_unk0x00975e44[30], 106, 0, 0);
		FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
		FUN_0045c838(115, 201, 0.22f, g_unk0x05d4a350 < 59 ? -1 : -1);
		FUN_0045ca69(116, 120, 112, 0);
		FUN_0045cf96(128);
		memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cb3f9Data));
		DATA(sUnk004cb3f9Data)->unk0x00 = 67;
		DATA(sUnk004cb3f9Data)->unk0x04 = 150;
		DATA(sUnk004cb3f9Data)->unk0x08 = 64;
		DATA(sUnk004cb3f9Data)->unk0x06 = 4;
		FUN_0086d182(g_unk0x05d4a34c, FUN_004cb3f9, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 64, 64);
		memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00459290));
		DATA(sUnk00459290)->unk0x50 = 3;
		DATA(sUnk00459290)->unk0x00[0] = 201;
		DATA(sUnk00459290)->unk0x00[1] = 87;
		DATA(sUnk00459290)->unk0x00[2] = 398;
		DATA(sUnk00459290)->unk0x3c[2] = 2;
		DATA(sUnk00459290)->unk0x28[2] = 120;
		DATA(sUnk00459290)->unk0x14[2] = 64;
		DATA(sUnk00459290)->unk0x52 = 115;
		FUN_0086d182(g_unk0x05d4a34c, FUN_00459290, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 0, 0);
		FUN_0045cef4(120, &g_unk0x00975e44[14], 0, 0);
	}
	else
		g_unk0x00975e44[30].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[46], 90, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 121, 0.22f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cef4(67, &g_unk0x00975e44[48], 0, 0);
	FUN_0045c6a0(&g_unk0x00975e44[48], 91, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 165, 0.18f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cef4(67, &g_unk0x00975e44[46], 0, 0);
	FUN_0045c6a0(&g_unk0x00975e44[47], 121, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 228, 0.2f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cef4(67, &g_unk0x00975e44[46], 0, 0);
	FUN_0045c6a0(&g_unk0x00975e44[38], 103, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 219, 0.15f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cba8(219, 63, 0, 0);
	FUN_0045c6a0(&g_unk0x00975e44[49], 167, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 63, 0.18f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-3, 115);
	FUN_0045c6a0(&g_unk0x00975e44[50], 120, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 393, 0.25f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cb15(-4, 115);
	FUN_0045c6a0(&g_unk0x00975e44[39], 115, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 175, 0.15f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cef4(67, &g_unk0x00975e44[40], 0, 0);
	FUN_0045c6a0(&g_unk0x00975e44[40], 116, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 176, 0.15f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cef4(67, &g_unk0x00975e44[41], 0, 0);
	FUN_0045c6a0(&g_unk0x00975e44[41], 117, 0, 0);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 19);
	FUN_0045c838(115, 177, 0.15f, g_unk0x05d4a350 < 59 ? -1 : -1);
	FUN_0045ca69(116, 120, 112, 0);
	FUN_0045cf96(128);
	FUN_0045cef4(67, &g_unk0x00975e44[39], 0, 0);
}

// FUNCTION: ISLAND2 0x004c44e8
void FUN_004c44e8()
{
	if (FUN_00411495(161) & 0x4000)
		g_unk0x00975e44[17].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[17], 161, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 369, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004ce238));
	DATA(sUnk004ce238)->unk0x04 = -1;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004ce238, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 0, 0);
	if (FUN_00411495(162) & 0x4000)
		g_unk0x00975e44[18].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[18], 162, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 178, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	DATA(sUnk004cce41)->unk0x00 = 97;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cc3d5));
	DATA(sUnk004cc3d5)->unk0x00 = &g_unk0x00975e44[12];
	DATA(sUnk004cc3d5)->unk0x04 = 0.125f;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cc3d5, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 1, 0);
	FUN_0045d13f(289);
	g_unk0x008aa330 = 1.5f;
	FUN_0045cb15(-5, 280);
	g_unk0x008aa330 = 1.0f;
	if (FUN_00411495(201) & 0x4000)
		g_unk0x00975e44[24].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[24], 201, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 178, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cc3d5));
	DATA(sUnk004cc3d5)->unk0x00 = &g_unk0x00975e44[37];
	DATA(sUnk004cc3d5)->unk0x04 = 0.125f;
	DATA(sUnk004cc3d5)->unk0x08 = 3;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cc3d5, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 1, 0);
	FUN_0045d13f(289);
	g_unk0x008aa330 = 1.5f;
	FUN_0045cb15(-5, 280);
	g_unk0x008aa330 = 1.0f;
	if (FUN_00411495(43) & 0x4000)
		g_unk0x00975e44[25].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[25], 43, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 227, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	DATA(sUnk004cce41)->unk0x00 = 96;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	DATA(sUnk004cc3d5)->unk0x00 = &g_unk0x00975e44[14];
	DATA(sUnk004cc3d5)->unk0x04 = 0.125f;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cc3d5, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 1, 0);
	FUN_0045d13f(289);
	g_unk0x008aa330 = 1.5f;
	FUN_0045cb15(-5, 280);
	g_unk0x008aa330 = 1.0f;
	if (FUN_00411495(145) & 0x4000)
		g_unk0x00975e44[19].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[19], 145, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 221, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	FUN_0045d13f(289);
	g_unk0x008aa330 = 1.5f;
	FUN_0045cb15(-5, 280);
	g_unk0x008aa330 = 1.0f;
	if (FUN_00411495(15) & 0x4000)
		g_unk0x00975e44[23].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[23], 15, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 112, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	DATA(sUnk004cce41)->unk0x00 = 122;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004caf83));
	DATA(sUnk004caf83)->unk0x04 = 15;
	DATA(sUnk004caf83)->unk0x00 = 1;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004caf83, g_unk0x05d4a338, g_unk0x05d4a348++, 162, 1, 1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cc3d5));
	DATA(sUnk004cc3d5)->unk0x00 = &g_unk0x00975e44[18];
	DATA(sUnk004cc3d5)->unk0x04 = 0.125f;
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cc3d5, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 1, 0);
	FUN_0045d13f(289);
	g_unk0x008aa330 = 1.5f;
	FUN_0045cb15(-5, 280);
	g_unk0x008aa330 = 1.0f;
	if (FUN_00411495(138) & 0x4000)
		g_unk0x00975e44[26].unk0x60 &= ~2;
	FUN_0045c6a0(&g_unk0x00975e44[26], 138, 1, 4);
	FUN_0086d507(g_unk0x05d4a34c->unk0x5c, 67);
	FUN_0045c838(278, 190, 0.3f, g_unk0x05d4a350 < 59 ? -1 : -1);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cce41));
	FUN_0086d182(g_unk0x05d4a34c, FUN_004cce41, g_unk0x05d4a338, g_unk0x05d4a348++, g_unk0x05d4a334, 4096, 4096);
	FUN_0045d13f(289);
	g_unk0x008aa330 = 1.5f;
	FUN_0045cb15(-5, 280);
	g_unk0x008aa330 = 1.0f;
}

// FUNCTION: ISLAND2 0x004c4f19
void FUN_004c4f19(void* a)
{
	unsigned int i;
	unsigned int loop;
	int flag;

	g_unk0x05d4a338 = a;
	g_unk0x05d4a350 = FUN_00411495(88);
	FUN_004cf3da(&g_unk0x00975e44[116], &g_unk0x00975e44[128], &g_unk0x00975e44[125], &g_unk0x00975e44[124]);
	FUN_004cf401(1, 2, 3, 4);
	FUN_004b8b05(1, &g_unk0x00975e44[163], 0, 0);
	FUN_004b8b05(2, 0, 0, 0);
	FUN_0087b75c(13);
	FUN_0045d3b2(&g_unk0x00975e44[16]);
	FUN_004c3173();
	FUN_004c1af0();
	FUN_004c44e8();
	FUN_004c2555();
	g_unk0x00975e44[365].unk0x60 &= ~2;
	g_unk0x00975e44[364].unk0x60 &= ~2;
	g_unk0x00975e44[392].unk0x60 &= ~2;
	g_unk0x00975e44[361].unk0x60 &= ~2;
	g_unk0x00975e44[363].unk0x60 &= ~2;
	g_unk0x00975e44[362].unk0x60 &= ~2;
	if (g_unk0x05d4a350 < 10) {
		flag = 1;
		for (loop = 0; loop < (unsigned int) g_unk0x00975e40; loop++) {
			if (g_unk0x00975e44[loop].unk0x00[0] == 'P' && g_unk0x00975e44[loop].unk0x00[1] == 'A' && g_unk0x00975e44[loop].unk0x00[2] == 'G') {
				FUN_0086d47c(&g_unk0x00975e44[loop]);
				g_unk0x05d4a348 = 0;
				FUN_0086d507(g_unk0x00975e44[loop].unk0x5c, 134);
				memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004cf911));
				FUN_0086d182(&g_unk0x00975e44[loop], FUN_004cf911, g_unk0x05d4a338, g_unk0x05d4a348++, 38, flag, 0);
				flag <<= 1;
			}
		}
	}
	else {
		for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
			if (g_unk0x00975e44[i].unk0x00[0] == 'P' && g_unk0x00975e44[i].unk0x00[1] == 'A' && g_unk0x00975e44[i].unk0x00[2] == 'G')
				g_unk0x00975e44[i].unk0x60 &= ~2;
		}
	}
	g_unk0x00975e44[161].unk0x60 &= ~2;
	if (g_unk0x05d4a350 < 10)
		g_unk0x00975e44[162].unk0x60 &= ~2;
	else {
		FUN_0086d47c(&g_unk0x00975e44[162]);
		FUN_0086d507(g_unk0x00975e44[162].unk0x5c, 38);
		memset(g_unk0x05d4a338, 0, sizeof(struct sUnk004b90cc));
		DATA(sUnk004b90cc)->unk0x00.x = 21.0f;
		DATA(sUnk004b90cc)->unk0x00.y = 21.0f;
		DATA(sUnk004b90cc)->unk0x00.z = 21.0f;
		DATA(sUnk004b90cc)->unk0x1a = 1;
		DATA(sUnk004b90cc)->unk0x14 = 1;
		DATA(sUnk004b90cc)->unk0x18 = 6;
		if (g_unk0x05d4a350 <= 14) {
			DATA(sUnk004b90cc)->unk0x0c = 302;
			DATA(sUnk004b90cc)->unk0x10 = 1;
			FUN_0086d182(&g_unk0x00975e44[162], FUN_004b90cc, g_unk0x05d4a338, 0, 88, 32767, 14);
		}
		else
			FUN_0086d182(&g_unk0x00975e44[162], FUN_004b90cc, g_unk0x05d4a338, 0, 2, 1, 1);
	}
	g_unk0x00975e44[172].unk0x60 &= ~2;
	g_unk0x00975e44[156].unk0x60 &= ~2;
	g_unk0x00975e44[68].unk0x60 &= ~2;
	g_unk0x00975e44[295].unk0x60 &= ~2;
	g_unk0x00975e44[296].unk0x60 &= ~2;
	g_unk0x00975e44[297].unk0x60 &= ~2;
	g_unk0x00975e44[298].unk0x60 &= ~2;
	g_unk0x00975e44[299].unk0x60 &= ~2;
	g_unk0x00975e44[300].unk0x60 &= ~2;
	g_unk0x00975e44[301].unk0x60 &= ~2;
	g_unk0x00975e44[302].unk0x60 &= ~2;
	g_unk0x00975e44[303].unk0x60 &= ~2;
	g_unk0x00975e44[304].unk0x60 &= ~2;
	g_unk0x00975e44[154].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[75]);
	FUN_0086d507(g_unk0x00975e44[75].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[75].unk0x5c, 200.0f);
	FUN_0086d182(&g_unk0x00975e44[75], FUN_00874f3c, 0, 0, 99, 1, 1);
	g_unk0x00975e44[75].unk0x60 |= 0x10;
	FUN_0086d47c(&g_unk0x00975e44[76]);
	FUN_0086d507(g_unk0x00975e44[76].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[76].unk0x5c, 200.0f);
	FUN_0086d182(&g_unk0x00975e44[76], FUN_00874f3c, 0, 0, 99, 2, 2);
	g_unk0x00975e44[76].unk0x60 |= 0x10;
	FUN_0086d47c(&g_unk0x00975e44[77]);
	FUN_0086d507(g_unk0x00975e44[77].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[77].unk0x5c, 200.0f);
	FUN_0086d182(&g_unk0x00975e44[77], FUN_00874f3c, 0, 0, 99, 4, 4);
	g_unk0x00975e44[77].unk0x60 |= 0x10;
	FUN_0086d47c(&g_unk0x00975e44[78]);
	FUN_0086d507(g_unk0x00975e44[78].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[78].unk0x5c, 200.0f);
	FUN_0086d182(&g_unk0x00975e44[78], FUN_008756cb, 0, 0, 99, 8, 8);
	g_unk0x00975e44[78].unk0x60 |= 0x10;
	FUN_0086d47c(&g_unk0x00975e44[79]);
	FUN_0086d507(g_unk0x00975e44[79].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[79].unk0x5c, 200.0f);
	FUN_0086d182(&g_unk0x00975e44[79], FUN_008756cb, 0, 0, 99, 16, 16);
	g_unk0x00975e44[79].unk0x60 |= 0x10;
	FUN_0086d47c(&g_unk0x00975e44[68]);
	FUN_0086d507(g_unk0x00975e44[68].unk0x5c, 134);
	memset(g_unk0x05d4a338, 0, sizeof(struct sUnk00450098));
	FUN_0086d182(&g_unk0x00975e44[68], FUN_00450098, g_unk0x05d4a338, 0, 2, 1, 1);
}
