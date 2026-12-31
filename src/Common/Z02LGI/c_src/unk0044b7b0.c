// No assert names this file.
#include <string.h>

#include "Collision.h"
#include "Common/CSM/c_hdrs/Manager.h"
#include "Common/Z02LGI/c_hdrs/AGobs.h"
#include "Common/Z02LGI/c_hdrs/Brikimal.h"
#include "Common/Z02LGI/c_hdrs/Bunny.h"
#include "Common/Z02LGI/c_hdrs/Human1.h"
#include "Common/Z02LGI/c_hdrs/LGI_FSM.h"
#include "Common/Z02LGI/c_hdrs/Music.h"
#include "Common/Z02LGI/c_hdrs/PepSwitc.h"
#include "Common/Z02LGI/c_hdrs/Ptera.h"
#include "Common/Z02LGI/c_hdrs/SeaAmin.h"
#include "Common/Z02LGI/c_hdrs/Spin.h"
#include "Common/Z02LGI/c_hdrs/unk0044b7b0.h"
#include "Common/Z02LGI/c_hdrs/unk00450310.h"
#include "Common/Z02LGI/c_hdrs/unk00459c60.h"
#include "Common/Z02LGI/c_hdrs/unk0045a450.h"
#include "Common/Z02LGI/c_hdrs/unk0045a830.h"
#include "Common/Z02LGI/c_hdrs/unk0045ade0.h"
#include "Common/Z02LGI/c_hdrs/unk0045c6a0.h"
#include "GSMS_MI.h"
#include "PCDBG_File.h"
#include "SDAnim.h"
#include "SGBoat.h"
#include "SGGen.h"
#include "SGHeli.h"
#include "SGMFIG.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "hOLO.h"
#include "seabed.h"
#include "sgswim.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk004335a0.h"
#include "unk00878340.h"
#include "unk0087ea40.h"

// FUNCTION: ISLAND2 0x0044b7b0
void FUN_0044b7b0(void* a)
{
	g_unk0x05de1e80 = NULL;
	FUN_004114b7(94, 1);
	FUN_0086d47c(&g_unk0x00975e44[16]);
	FUN_0086d507(g_unk0x00975e44[16].unk0x5c, 11);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00453c48, NULL, 0, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00453358, NULL, 1, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00873d10, NULL, 2, 94, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00879743, NULL, 3, 94, 2, 2);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00878c2c, NULL, 4, 94, 4, 4);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_00878ee2, NULL, 5, 94, 8, 8);
	memset(a, 0, 4);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_004529a2, a, 6, 94, 64, 64);
	if (FUN_00411495(88) >= 52) {
		FUN_0086d47c(&g_unk0x00975e44[66]);
		FUN_0086d507(g_unk0x00975e44[66].unk0x5c, 35);
		memset(a, 0, 4);
		((struct sUnk004525c6*) a)->unk0x00 = 406;
		FUN_0086d182(&g_unk0x00975e44[66], FUN_004525c6, a, 0, 182, 0, 0);
	}
	else
		g_unk0x00975e44[66].unk0x60 &= ~2;
	g_unk0x00975e44[157].unk0x60 &= ~2;
	g_unk0x00975e44[75].unk0x60 &= ~2;
	g_unk0x00975e44[76].unk0x60 &= ~2;
	g_unk0x00975e44[77].unk0x60 &= ~2;
	g_unk0x00975e44[78].unk0x60 &= ~2;
	g_unk0x00975e44[79].unk0x60 &= ~2;
	g_unk0x00975e44[294].unk0x60 &= ~2;
	g_unk0x00975e44[380].unk0x60 &= ~2;
	g_unk0x00975e44[318].unk0x60 &= ~2;
	g_unk0x00975e44[319].unk0x60 &= ~2;
	g_unk0x00975e44[320].unk0x60 &= ~2;
	g_unk0x00975e44[321].unk0x60 &= ~2;
	g_unk0x00975e44[322].unk0x60 &= ~2;
	g_unk0x00975e44[323].unk0x60 &= ~2;
	g_unk0x00975e44[324].unk0x60 &= ~2;
	g_unk0x00975e44[325].unk0x60 &= ~2;
	g_unk0x00975e44[326].unk0x60 &= ~2;
	g_unk0x00975e44[327].unk0x60 &= ~2;
	g_unk0x00975e44[328].unk0x60 &= ~2;
	g_unk0x00975e44[329].unk0x60 &= ~2;
	g_unk0x00975e44[330].unk0x60 &= ~2;
	g_unk0x00975e44[331].unk0x60 &= ~2;
	g_unk0x00975e44[332].unk0x60 &= ~2;
	g_unk0x00975e44[333].unk0x60 &= ~2;
	g_unk0x00975e44[334].unk0x60 &= ~2;
	g_unk0x00975e44[335].unk0x60 &= ~2;
	g_unk0x00975e44[336].unk0x60 &= ~2;
	g_unk0x00975e44[337].unk0x60 &= ~2;
	g_unk0x00975e44[338].unk0x60 &= ~2;
	g_unk0x00975e44[339].unk0x60 &= ~2;
	g_unk0x00975e44[340].unk0x60 &= ~2;
	g_unk0x00975e44[341].unk0x60 &= ~2;
	g_unk0x00975e44[342].unk0x60 &= ~2;
	g_unk0x00975e44[343].unk0x60 &= ~2;
	g_unk0x00975e44[344].unk0x60 &= ~2;
	g_unk0x00975e44[345].unk0x60 &= ~2;
	g_unk0x00975e44[346].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[16].unk0x08, 27, 0.0f);
	g_unk0x009749b8 = 27;
	g_unk0x05de1e7c = 9;
	g_unk0x00975e44[9].unk0x60 &= ~2;
	g_unk0x00975e44[68].unk0x60 &= ~2;
	g_unk0x00975e44[16].unk0x60 &= ~0x40;
	g_unk0x00975e44[16].unk0x60 |= 0x10;
	FUN_004114b7(94, 1);
	g_unk0x009ccb08 = &g_unk0x00975e44[16].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	FUN_004232a3(g_unk0x00975e44[9].unk0x08, 0, 0.0f);
	g_unk0x05de1da4 = -10.0f;
}

// Unproven: the union. The code shows one buffer of 92 bytes for the data of all behaviours, but not how it was declared.
// FUNCTION: ISLAND2 0x0044be97
void FUN_0044be97()
{
	struct sUnk0041abfe* behaviour;
	union uUnk0044be97 {
		char unk0x00[92];
		struct sUnk00458242 unk0x00a;
		struct sUnk00454ee9 unk0x00b;
		struct sUnk00455f7b unk0x00c;
		struct sUnk00401b8e* unk0x00d;
		float unk0x00e;
	} temp;
	int index;
	union uUnk0044be97* setup;

	setup = &temp;
	g_unk0x00975e44[2].unk0x60 |= 0x10;
	FUN_0042b150(&g_unk0x00975e44[2], 255, 2);
	FUN_0042b150(&g_unk0x00975e44[44], 255, 2);
	FUN_0042b150(&g_unk0x00975e44[162], 255, 2);
	FUN_0042b150(&g_unk0x00975e44[161], 255, 2);
	setup->unk0x00a.unk0x00 = 0;
	setup->unk0x00a.unk0x02 = 1;
	setup->unk0x00a.unk0x04 = 0.0087266f;
	if (!g_unk0x00975e44[162].unk0x5c) {
		FUN_0086d47c(&g_unk0x00975e44[162]);
		FUN_0086d507(g_unk0x00975e44[162].unk0x5c, 134);
		behaviour = FUN_0086d182(&g_unk0x00975e44[162], FUN_00458242, setup, 0, 2, 1, 1);
	}
	if (!g_unk0x00975e44[161].unk0x5c) {
		FUN_0086d47c(&g_unk0x00975e44[161]);
		FUN_0086d507(g_unk0x00975e44[161].unk0x5c, 134);
		behaviour = FUN_0086d182(&g_unk0x00975e44[161], FUN_00458242, setup, 0, 2, 1, 1);
	}
	FUN_0042b150(&g_unk0x00975e44[156], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[156], 1);
	FUN_0042b150(&g_unk0x00975e44[9], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[9], 1);
	FUN_0042b150(&g_unk0x00975e44[174], 255, 1);
	FUN_0042b150(&g_unk0x00975e44[175], 255, 1);
	FUN_0042b150(&g_unk0x00975e44[176], 255, 1);
	FUN_0042b150(&g_unk0x00975e44[177], 255, 1);
	FUN_0042b150(&g_unk0x00975e44[178], 255, 1);
	FUN_0042b150(&g_unk0x00975e44[179], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[174], 1);
	FUN_0042b2c0(&g_unk0x00975e44[175], 1);
	FUN_0042b2c0(&g_unk0x00975e44[176], 1);
	FUN_0042b2c0(&g_unk0x00975e44[177], 1);
	FUN_0042b2c0(&g_unk0x00975e44[178], 1);
	FUN_0042b2c0(&g_unk0x00975e44[179], 1);
	g_unk0x00975e44[42].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[366]);
	FUN_0086d507(g_unk0x00975e44[366].unk0x5c, 22);
	FUN_0086d182(&g_unk0x00975e44[366], FUN_00457b38, NULL, 0, 195, 0, 0);
	g_unk0x00975e44[367].unk0x60 = 32;
	FUN_0086d47c(&g_unk0x00975e44[368]);
	FUN_0086d507(g_unk0x00975e44[368].unk0x5c, 22);
	FUN_0086d182(&g_unk0x00975e44[368], FUN_00457b38, NULL, 0, 224, 0, 0);
	g_unk0x00975e44[369].unk0x60 = 0;
	FUN_0086d47c(g_unk0x00975e44);
	FUN_0086d507(g_unk0x00975e44->unk0x5c, 134);
	FUN_0086d182(g_unk0x00975e44, FUN_0086dd6a, NULL, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 134);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_00457172, NULL, 0, 2, 1, 1);
	g_unk0x00975e44[67].unk0x0c.y = g_unk0x05de1ca0;
	FUN_0086d47c(&g_unk0x00975e44[67]);
	FUN_0086d507(g_unk0x00975e44[67].unk0x5c, 14);
	setup->unk0x00d = &g_unk0x00975e44[2];
	FUN_0086d182(&g_unk0x00975e44[67], FUN_00879a26, setup, 0, 94, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 14);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_0086e444, NULL, 0, 94, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[3]);
	FUN_0086d507(g_unk0x00975e44[3].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_0086dfb5, setup, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[65]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[65].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[65].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00454ee9));
	setup->unk0x00b.unk0x00 = 2.5f;
	setup->unk0x00b.unk0x04 = 0.01f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[65], FUN_00454ee9, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[64]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[64].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[64].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00454ee9));
	setup->unk0x00b.unk0x00 = 3.0f;
	setup->unk0x00b.unk0x04 = 0.01f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[64], FUN_00454ee9, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[63]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[63].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[63].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00454ee9));
	setup->unk0x00b.unk0x00 = 2.1f;
	setup->unk0x00b.unk0x04 = 0.01f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[63], FUN_00454ee9, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[62]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[62].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[62].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00454ee9));
	setup->unk0x00b.unk0x00 = 2.75f;
	setup->unk0x00b.unk0x04 = 0.01f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[62], FUN_00454ee9, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[61]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[61].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[61].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00454ee9));
	setup->unk0x00b.unk0x00 = 3.2f;
	setup->unk0x00b.unk0x04 = 0.01f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[61], FUN_00454ee9, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[51]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[51].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[51].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00455f7b));
	setup->unk0x00c.unk0x00 = 1;
	setup->unk0x00c.unk0x04 = 0.01f;
	setup->unk0x00c.unk0x08 = 0.0001f;
	setup->unk0x00c.unk0x0c = 0;
	setup->unk0x00c.unk0x10 = 1;
	setup->unk0x00c.unk0x14 = 1;
	setup->unk0x00c.unk0x18 = 0.03333f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[51], FUN_00455f7b, setup, index++, 2, 1, 1);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[51], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[52]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[52].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[52].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[52], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[53]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[53].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[53].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[53], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[54]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[54].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[54].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[54], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[55]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[55].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[55].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[55], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[56]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[56].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[56].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[56], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[57]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[57].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[57].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[57], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[58]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[58].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[58].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[58], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[59]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[59].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[59].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[59], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[60]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[60].unk0x5c, 134);
	FUN_0086d366(g_unk0x00975e44[60].unk0x5c, 80.0f);
	memset(setup, 0, sizeof(struct sUnk00401b8e*));
	setup->unk0x00d = &g_unk0x00975e44[51];
	behaviour = FUN_0086d182(&g_unk0x00975e44[60], FUN_00456832, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[153]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[153].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[153], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[152]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[152].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[152], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[151]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[151].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[151], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[150]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[150].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[150], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[149]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[149].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 3.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[149], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[148]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[148].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[148], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[147]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[147].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[147], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[146]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[146].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[146], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[145]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[145].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[145], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[144]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[144].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[144], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[143]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[143].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[143], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[142]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[142].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[142], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[141]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[141].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[141], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[140]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[140].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[140], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[139]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[139].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[139], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[138]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[138].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[138], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[137]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[137].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[137], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[136]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[136].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[136], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[135]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[135].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[135], FUN_00455ae4, setup, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[134]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[134].unk0x5c, 134);
	memset(setup, 0, sizeof(float));
	setup->unk0x00e = 2.0f;
	behaviour = FUN_0086d182(&g_unk0x00975e44[134], FUN_00455ae4, setup, index++, 2, 1, 1);
}

// FUNCTION: ISLAND2 0x0044da05
void FUN_0044da05()
{
	int a;
	int progress;
	int y;
	unsigned int i;
	float from;
	int parts;
	float top;
	int n;

	g_unk0x05de1ca0 = 2.4f;
	FUN_00490aeb();
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[4].unk0x04, 0), 8, 1, 8);
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[0].unk0x04, 0), 8, 1, 8);
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		g_unk0x00975e44[i].unk0x50 = -g_unk0x00975e44[i].unk0x50;
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "ROCK", 4))
			FUN_00429780(&g_unk0x00975e44[i]);
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "TREE", 4))
			FUN_00429850(&g_unk0x00975e44[i], 4.0f, 16.0f);
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "OAKS", 4))
			FUN_00429850(&g_unk0x00975e44[i], 1.6f, 16.0f);
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "PALM", 4))
			FUN_00429850(&g_unk0x00975e44[i], 1.6f, 16.0f);
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "GAR3", 4))
			FUN_00429780(&g_unk0x00975e44[i]);
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "PLAT", 4))
			FUN_00429780(&g_unk0x00975e44[i]);
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "CTRL", 4))
			FUN_00429780(&g_unk0x00975e44[i]);
	}
	FUN_00429720(&g_unk0x00975e44[165], 4.0f, 8.0f, 4.0f);
	FUN_00429720(&g_unk0x00975e44[170], 4.0f, 8.0f, 6.0f);
	FUN_00429720(&g_unk0x00975e44[66], 4.0f, 5.93f, 2.78f);
	FUN_00429780(&g_unk0x00975e44[73]);
	g_unk0x00975e44[81].unk0x60 |= 0x10;
	g_unk0x00975e44[82].unk0x60 |= 0x10;
	FUN_00429780(&g_unk0x00975e44[163]);
	FUN_00429780(&g_unk0x00975e44[171]);
	FUN_00429780(&g_unk0x00975e44[164]);
	g_unk0x00975e44[164].unk0x0c.y = g_unk0x05de1ca0;
	g_unk0x00975e44[171].unk0x0c.y = g_unk0x05de1ca0;
	g_unk0x00975e44[163].unk0x0c.y = g_unk0x05de1ca0;
	top = 2.0f;
	from = -1.0f;
	FUN_00425b80(g_unk0x00975e44[365].unk0x04, 30, &top, &from);
	FUN_0042b150(&g_unk0x00975e44[365], 255, 5);
	FUN_00429850(&g_unk0x00975e44[111], 2.664f, 16.0f);
	FUN_00429850(&g_unk0x00975e44[360], 2.664f, 16.0f);
	g_unk0x00975e44[111].unk0x0c.x = -25.0f;
	g_unk0x00975e44[111].unk0x0c.z = 230.0f;
	g_unk0x00975e44[360].unk0x0c.x = -35.0f;
	g_unk0x00975e44[360].unk0x0c.z = 220.0f;
	parts = FUN_00414c96(79);
	g_unk0x00975e44[350].unk0x60 &= ~2;
	g_unk0x00975e44[351].unk0x60 &= ~2;
	g_unk0x00975e44[352].unk0x60 &= ~2;
	g_unk0x00975e44[353].unk0x60 &= ~2;
	g_unk0x00975e44[354].unk0x60 &= ~2;
	g_unk0x00975e44[355].unk0x60 &= ~2;
	g_unk0x00975e44[356].unk0x60 &= ~2;
	g_unk0x00975e44[357].unk0x60 &= ~2;
	g_unk0x00975e44[358].unk0x60 &= ~2;
	g_unk0x00975e44[359].unk0x60 &= ~2;
	if (parts == 10)
		g_unk0x00975e44[350].unk0x60 |= 2;
	if (parts == 9)
		g_unk0x00975e44[351].unk0x60 |= 2;
	if (parts == 8)
		g_unk0x00975e44[352].unk0x60 |= 2;
	if (parts == 7)
		g_unk0x00975e44[353].unk0x60 |= 2;
	if (parts == 6)
		g_unk0x00975e44[354].unk0x60 |= 2;
	if (parts == 5)
		g_unk0x00975e44[355].unk0x60 |= 2;
	if (parts == 4)
		g_unk0x00975e44[356].unk0x60 |= 2;
	if (parts == 3)
		g_unk0x00975e44[357].unk0x60 |= 2;
	if (parts == 2)
		g_unk0x00975e44[358].unk0x60 |= 2;
	if (parts == 1)
		g_unk0x00975e44[359].unk0x60 |= 2;
	FUN_00429d30(4.0f, 100.0f, 800.0f, 500.0f, 65535, 1);
	FUN_0042b740("_Data\\GENERICBITS\\Backdrop\\");
	FUN_00429580(&g_unk0x00975e44[4]);
	FUN_0087b769(0, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(1, 113, 121, 183, 129, 0.032f);
	FUN_0087b769(2, -1, -1, 194, -1, 0.032f);
	FUN_0087b769(3, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(4, -1, -1, 130, 129, 0.032f);
	FUN_0087b769(5, 113, 121, 156, 156, 0.032f);
	progress = FUN_00411495(88);
	FUN_0041170d();
	FUN_00450310();
	FUN_0044e5a0(&a, &y, progress);
	g_unk0x00975e44[68].unk0x60 &= ~2;
	strncpy(g_unk0x00975e44[378].unk0x00, "FECM", 4);
	strncpy(g_unk0x00975e44[379].unk0x00, "FECN", 4);
	g_unk0x05de1e18[0] = 400;
	g_unk0x05de1e38[0] = 86;
	g_unk0x05de1e2c[0] = 1;
	g_unk0x05de1e18[1] = 399;
	g_unk0x05de1e38[1] = 158;
	g_unk0x05de1e2c[1] = 1;
	g_unk0x05de1e18[2] = 422;
	g_unk0x05de1e38[2] = 439;
	g_unk0x05de1e2c[2] = 1;
	g_unk0x05de1e18[3] = 424;
	g_unk0x05de1e38[3] = 423;
	g_unk0x05de1e2c[3] = 1;
	g_unk0x05de1e18[4] = 426;
	g_unk0x05de1e38[4] = 425;
	g_unk0x05de1e2c[4] = 1;
	g_unk0x05de1e18[5] = 428;
	g_unk0x05de1e38[5] = 427;
	g_unk0x05de1e2c[5] = 1;
	g_unk0x05de1e18[6] = 430;
	g_unk0x05de1e38[6] = 429;
	g_unk0x05de1e2c[6] = 1;
	g_unk0x05de1e18[7] = 432;
	g_unk0x05de1e38[7] = 431;
	g_unk0x05de1e2c[7] = 1;
	g_unk0x05de1e18[8] = 433;
	g_unk0x05de1e38[8] = 246;
	g_unk0x05de1e2c[8] = 1;
	g_unk0x05de1e18[9] = 435;
	g_unk0x05de1e38[9] = 434;
	g_unk0x05de1e2c[9] = 1;
	g_unk0x05de1e14 = 10;
	// Only in the German program.
	for (i = 0; !IsEnglishEdition() && i < (unsigned int) g_unk0x05de1e14; i++)
		g_unk0x05de1e50[i] = 0;
	g_unk0x05de1ea4[0] = 414;
	g_unk0x05de1ec0[0] = 398;
	g_unk0x05de1eb4[0] = 1;
	g_unk0x05de1ea4[1] = 416;
	g_unk0x05de1ec0[1] = 398;
	g_unk0x05de1eb4[1] = 1;
	g_unk0x05de1ea4[2] = 415;
	g_unk0x05de1ec0[2] = 398;
	g_unk0x05de1eb4[2] = 1;
	g_unk0x05de1ea4[3] = 437;
	g_unk0x05de1ec0[3] = 436;
	g_unk0x05de1eb4[3] = 1;
	g_unk0x05de1eb9 = 4;
	for (n = 0; n < g_unk0x05de1eb9; n++)
		g_unk0x05de1ecc[n] = 0;
	if (progress <= 6) {
		FUN_0045d8b6(0);
		FUN_0045b339();
	}
	else if (progress < 30) {
		FUN_0045d8b6(1);
		FUN_0045ad9c();
	}
	else if (progress < 52) {
		FUN_0045d8b6(2);
		FUN_0045a7ee();
	}
	else if (progress < 61) {
		FUN_0045d8b6(3);
		FUN_0045a40d();
	}
	else {
		FUN_0045d8b6(4);
		FUN_0045b339();
	}
	i = 0;
	g_unk0x05d4a318[i] = &g_unk0x00975e44[167];
	i++;
	g_unk0x05d4a318[i] = &g_unk0x00975e44[166];
	i++;
	g_unk0x05d4a318[i] = &g_unk0x00975e44[173];
	i++;
	g_unk0x05d4a318[i] = &g_unk0x00975e44[168];
	i++;
	g_unk0x05d4a318[i] = &g_unk0x00975e44[169];
	i++;
	g_unk0x05d4a318[i] = NULL;
	i++;
	g_unk0x00975e44[128].unk0x0c.x = -40.15f;
	g_unk0x00975e44[128].unk0x0c.z = -434.66f;
	g_unk0x00975e44[125].unk0x60 |= 0x20;
	FUN_0044be97();
	g_unk0x009ccb08 = &g_unk0x00975e44[16].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	FUN_004335a0();
}

// FUNCTION: ISLAND2 0x0044e578
void FUN_0044e578()
{
}

// FUNCTION: ISLAND2 0x0044e57d
void FUN_0044e57d()
{
	FUN_0087b736();
	FUN_0087dca6();
	g_unk0x05de207c = NULL;
}
