#include "Common/Z18MMP/c_hdrs/AGobs.h"
#include "Common/Z18MMP/c_hdrs/camera.h"
#include "Common/Z18MMP/c_hdrs/debris.h"
#include "Common/Z18MMP/c_hdrs/GameLoop.h"
#include "Common/Z18MMP/c_hdrs/key.h"
#include "Common/Z18MMP/c_hdrs/mummy.h"
#include "Common/Z18MMP/c_hdrs/page.h"
#include "Common/Z18MMP/c_hdrs/pillar.h"
#include "Common/Z18MMP/c_hdrs/Rat.h"
#include "Common/Z18MMP/c_hdrs/rock.h"
#include "Common/Z18MMP/c_hdrs/spider.h"
#include "Common/Z18MMP/c_hdrs/symbol.h"
#include "Common/Z18MMP/c_hdrs/Torch.h"
#include "Common/Z18MMP/c_hdrs/unk00653060.h"
#include "Common/Z18MMP/c_hdrs/unk00654a00.h"
#include "Common/Z18MMP/c_hdrs/unk0065c2b0.h"
#include "Common/Z18MMP/c_hdrs/Walk.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "SDAnim.h"
#include "SDText.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"

int g_unk0x008f6034[12] = {12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23};
void* g_unk0x05d4db1c[12];
void* g_unk0x05d4db58[12];

// FUNCTION: ISLAND2 0x00653060
void FUN_00653060()
{
	void* actor;
	int i;
	void* pActor;
	int loop;

	if (g_unk0x00979ca0) {
		pActor = FUN_00426100(g_unk0x00975e44[120].unk0x04, 0);
		actor = FUN_00426120(g_unk0x00975e44[120].unk0x04, 0);
		for (i = 0; i < 12; i++) {
			g_unk0x05d4db58[i] = FUN_00426100(g_unk0x00975e44[g_unk0x008f6034[i]].unk0x04, 0);
			g_unk0x05d4db1c[i] = FUN_00426120(g_unk0x00975e44[g_unk0x008f6034[i]].unk0x04, 0);
			FUN_00425af0(g_unk0x00975e44[g_unk0x008f6034[i]].unk0x04, 0, pActor);
			FUN_00425b10(g_unk0x00975e44[g_unk0x008f6034[i]].unk0x04, 0, (int) (intptr_t) actor);
		}
	}
	for (loop = 0; loop < 137; loop++) {
		g_unk0x00975e44[loop].unk0x60 |= 2;
		g_unk0x00975e44[loop].unk0x62 = 15;
	}
	g_unk0x00975e44[115].unk0x60 |= 2;
	g_unk0x00975e44[116].unk0x60 |= 2;
	g_unk0x00975e44[43].unk0x60 &= ~2;
	g_unk0x00975e44[44].unk0x60 &= ~2;
	g_unk0x00975e44[45].unk0x60 &= ~2;
	g_unk0x00975e44[46].unk0x60 &= ~2;
	g_unk0x00975e44[47].unk0x60 &= ~2;
	g_unk0x00975e44[48].unk0x60 &= ~2;
	g_unk0x00975e44[49].unk0x60 &= ~2;
	g_unk0x00975e44[50].unk0x60 &= ~2;
	g_unk0x00975e44[51].unk0x60 &= ~2;
	g_unk0x00975e44[52].unk0x60 &= ~2;
	g_unk0x00975e44[80].unk0x60 &= ~2;
	g_unk0x00975e44[81].unk0x60 &= ~2;
	g_unk0x00975e44[82].unk0x60 &= ~2;
	g_unk0x00975e44[117].unk0x0c.y = 4.07f;
	g_unk0x00975e44[122].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[126].unk0x08, 89, 0.0f);
	g_unk0x00975e44[122].unk0x0c.y = 4.35f;
	g_unk0x00975e44[126].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[127].unk0x08, 89, 0.0f);
	g_unk0x00975e44[126].unk0x0c.y = 4.35f;
	g_unk0x00975e44[127].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[128].unk0x08, 89, 0.0f);
	g_unk0x00975e44[127].unk0x0c.y = 4.35f;
	g_unk0x00975e44[128].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[129].unk0x08, 89, 0.0f);
	g_unk0x00975e44[128].unk0x0c.y = 4.35f;
	g_unk0x00975e44[129].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[130].unk0x08, 89, 0.0f);
	g_unk0x00975e44[129].unk0x0c.y = 4.35f;
	g_unk0x00975e44[130].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[130].unk0x08, 89, 0.0f);
	g_unk0x00975e44[130].unk0x0c.y = 4.35f;
	g_unk0x00975e44[131].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[131].unk0x08, 89, 0.0f);
	g_unk0x00975e44[131].unk0x0c.y = 4.35f;
	g_unk0x00975e44[132].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[132].unk0x08, 89, 0.0f);
	g_unk0x00975e44[132].unk0x0c.y = 4.35f;
	g_unk0x00975e44[133].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[133].unk0x08, 89, 0.0f);
	g_unk0x00975e44[133].unk0x0c.y = 4.35f;
	g_unk0x00975e44[134].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[134].unk0x08, 89, 0.0f);
	g_unk0x00975e44[134].unk0x0c.y = 4.35f;
	g_unk0x00975e44[135].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[135].unk0x08, 89, 0.0f);
	g_unk0x00975e44[135].unk0x0c.y = 4.35f;
	g_unk0x00975e44[136].unk0x60 &= ~2;
	FUN_004232a3(g_unk0x00975e44[136].unk0x08, 89, 0.0f);
	g_unk0x00975e44[136].unk0x0c.y = 4.35f;
	g_unk0x00975e44[85].unk0x60 &= ~2;
	g_unk0x00975e44[86].unk0x60 &= ~2;
	g_unk0x00975e44[87].unk0x60 &= ~2;
	g_unk0x00975e44[88].unk0x60 &= ~2;
	g_unk0x00975e44[89].unk0x60 &= ~2;
	g_unk0x00975e44[90].unk0x60 &= ~2;
	g_unk0x00975e44[91].unk0x60 &= ~2;
	g_unk0x00975e44[84].unk0x60 &= ~2;
	FUN_004114b7(252, 0);
	FUN_004114b7(251, 0);
	FUN_004114b7(254, 0);
	FUN_004114b7(255, 0);
	FUN_004114b7(253, 0);
	g_unk0x05d4db54 = 0;
	g_unk0x05d4db90 = 10;
}

// FUNCTION: ISLAND2 0x00653801
void FUN_00653801(int a)
{
	struct Vector3 target;
	struct sUnk0065bee7 setup;
	int swapWith;
	struct sUnk00401b8e swap;
	int index;
	struct Vector3 secondPlace;
	struct Vector3 place;
	int loop;

	for (loop = 0; loop < 50; loop++) {
		index = 0;
		swapWith = 0;
		while (index == swapWith) {
			index = (int) FUN_004209ae(FUN_0041df61()) % 12;
			swapWith = (int) FUN_004209ae(FUN_0041df61()) % 12;
		}
		COPY_POSITION(place, FUN_0065c639(FUN_0065c2b0(index)));
		COPY_POSITION(secondPlace, FUN_0065c639(FUN_0065c2b0(swapWith)));
		swap = *FUN_0065c639(FUN_0065c2b0(index));
		*FUN_0065c639(FUN_0065c2b0(index)) = *FUN_0065c639(FUN_0065c2b0(swapWith));
		*FUN_0065c639(FUN_0065c2b0(swapWith)) = swap;
		FUN_0065c639(FUN_0065c2b0(index));
		COPY_VECTOR(FUN_0065c639(FUN_0065c2b0(index))->unk0x0c, place);
		FUN_0065c639(FUN_0065c2b0(swapWith));
		COPY_VECTOR(FUN_0065c639(FUN_0065c2b0(swapWith))->unk0x0c, secondPlace);
	}
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[121]);
	FUN_0086d182(&g_unk0x00975e44[121], FUN_00658196, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_0065ca37, 0, 0, 2, 0, 0);
	for (loop = 0; loop < 12; loop++) {
		setup.unk0x00 = loop;
		setup.unk0x04 = FUN_0065c2b0(loop);
		setup.unk0x08 = FUN_0065c35b(FUN_0065c2b0(loop));
		FUN_0086d47c(FUN_0065c639(FUN_0065c2b0(loop)));
		FUN_0086d182(FUN_0065c639(FUN_0065c2b0(loop)), FUN_0065bee7, &setup, 0, 2, 0, 0);
	}
	COPY_VECTOR(target, g_unk0x00975e44[81].unk0x0c);
	FUN_0086d47c(&g_unk0x00975e44[123]);
	FUN_0086d507(g_unk0x00975e44[123].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[123], FUN_0065aa26, &target, 0, 2, 0, 0);
	COPY_VECTOR(target, g_unk0x00975e44[82].unk0x0c);
	FUN_0086d47c(&g_unk0x00975e44[124]);
	FUN_0086d507(g_unk0x00975e44[124].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[124], FUN_0065aa26, &target, 0, 2, 0, 0);
	COPY_VECTOR(target, g_unk0x00975e44[80].unk0x0c);
	FUN_0086d47c(&g_unk0x00975e44[125]);
	FUN_0086d507(g_unk0x00975e44[125].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[125], FUN_0065aa26, &target, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[11]);
	FUN_0086d182(&g_unk0x00975e44[11], FUN_0065a451, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[94]);
	FUN_0086d182(&g_unk0x00975e44[94], FUN_00659f27, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[83]);
	FUN_0086d182(&g_unk0x00975e44[83], FUN_00659b72, 0, 0, 254, 16384, 16384);
	FUN_0086d47c(&g_unk0x00975e44[37]);
	FUN_0086d182(&g_unk0x00975e44[37], FUN_0065980d, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[40]);
	FUN_0086d182(&g_unk0x00975e44[40], FUN_0065980d, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[41]);
	FUN_0086d182(&g_unk0x00975e44[41], FUN_0065980d, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[42]);
	FUN_0086d182(&g_unk0x00975e44[42], FUN_0065980d, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[84]);
	FUN_0086d182(&g_unk0x00975e44[84], FUN_0065942b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[85]);
	FUN_0086d182(&g_unk0x00975e44[85], FUN_0065942b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[86]);
	FUN_0086d182(&g_unk0x00975e44[86], FUN_0065942b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[87]);
	FUN_0086d182(&g_unk0x00975e44[87], FUN_0065942b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[88]);
	FUN_0086d182(&g_unk0x00975e44[88], FUN_0065942b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[89]);
	FUN_0086d182(&g_unk0x00975e44[89], FUN_0065942b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[90]);
	FUN_0086d182(&g_unk0x00975e44[90], FUN_0065942b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[91]);
	FUN_0086d182(&g_unk0x00975e44[91], FUN_0065942b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[61]);
	FUN_0086d182(&g_unk0x00975e44[61], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[62]);
	FUN_0086d182(&g_unk0x00975e44[62], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[63]);
	FUN_0086d182(&g_unk0x00975e44[63], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[64]);
	FUN_0086d182(&g_unk0x00975e44[64], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[65]);
	FUN_0086d182(&g_unk0x00975e44[65], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[66]);
	FUN_0086d182(&g_unk0x00975e44[66], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[67]);
	FUN_0086d182(&g_unk0x00975e44[67], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[68]);
	FUN_0086d182(&g_unk0x00975e44[68], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[69]);
	FUN_0086d182(&g_unk0x00975e44[69], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[70]);
	FUN_0086d182(&g_unk0x00975e44[70], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[71]);
	FUN_0086d182(&g_unk0x00975e44[71], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[72]);
	FUN_0086d182(&g_unk0x00975e44[72], FUN_00658f78, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_00658bbf, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_00658bbf, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[3]);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_00658bbf, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[4]);
	FUN_0086d182(&g_unk0x00975e44[4], FUN_00658bbf, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[5]);
	FUN_0086d182(&g_unk0x00975e44[5], FUN_00658bbf, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[6]);
	FUN_0086d182(&g_unk0x00975e44[6], FUN_0065887b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[7]);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_0065887b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[8]);
	FUN_0086d182(&g_unk0x00975e44[8], FUN_0065887b, 0, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[9]);
	FUN_0086d182(&g_unk0x00975e44[9], FUN_0065887b, 0, 0, 2, 0, 0);
	g_unk0x00975e44[121].unk0x0c.y = 11.9f;
	g_unk0x00975e44[121].unk0x0c.z += 15.0f;
	FUN_0042b2c0(&g_unk0x00975e44[121], 1);
	FUN_0042b2c0(&g_unk0x00975e44[123], 1);
	FUN_0042b2c0(&g_unk0x00975e44[124], 1);
	FUN_0042b2c0(&g_unk0x00975e44[125], 1);
	FUN_0042b2c0(&g_unk0x00975e44[1], 1);
	FUN_0042b2c0(&g_unk0x00975e44[2], 1);
	FUN_0042b2c0(&g_unk0x00975e44[3], 1);
	FUN_0042b2c0(&g_unk0x00975e44[4], 1);
	FUN_0042b2c0(&g_unk0x00975e44[5], 1);
	FUN_0042b2c0(&g_unk0x00975e44[12], 1);
	FUN_0042b2c0(&g_unk0x00975e44[13], 1);
	FUN_0042b2c0(&g_unk0x00975e44[14], 1);
	FUN_0042b2c0(&g_unk0x00975e44[15], 1);
	FUN_0042b2c0(&g_unk0x00975e44[16], 1);
	FUN_0042b2c0(&g_unk0x00975e44[17], 1);
	FUN_0042b2c0(&g_unk0x00975e44[18], 1);
	FUN_0042b2c0(&g_unk0x00975e44[19], 1);
	FUN_0042b2c0(&g_unk0x00975e44[20], 1);
	FUN_0042b2c0(&g_unk0x00975e44[21], 1);
	FUN_0042b2c0(&g_unk0x00975e44[22], 1);
	FUN_0042b2c0(&g_unk0x00975e44[23], 1);
	FUN_00653060();
}

// FUNCTION: ISLAND2 0x00654773
void FUN_00654773()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x00654784
void FUN_00654784()
{
	int i;

	g_unk0x05d3fde0.unk0x00 = FUN_00445fab("_data\\Overlays\\z18mmp\\");
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
	for (i = 0; i < 12; i++) {
		g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x04 = -1;
		g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x00 = 2;
	}
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = g_unk0x05d3fde0.unk0x00;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 145.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
}

// FUNCTION: ISLAND2 0x00654835
void FUN_00654835()
{
}

// Unused space: 4 bytes, here loop.
// FUNCTION: ISLAND2 0x0065483a
void FUN_0065483a()
{
	int loop;

	FUN_004298a0("z18mmp");
	FUN_00654a00();
	FUN_00445342();
	FUN_00654784();
	FUN_0086c0ce();
	g_unk0x05d4db0c = g_unk0x05d3fdd8;
	g_unk0x05d4db18 = FUN_00421226("_data/messages/AI/English/mmp.str");
	FUN_00440fe0(0);
	FUN_00668096();
	FUN_00653801(1);
	FUN_0041df7b();
	FUN_0041df51();
	FUN_0041aa0d(&g_unk0x00975e44[121]);
	FUN_0042a9e0(g_unk0x009ccafc);
	FUN_00429d30(5.0f, 150.0f, 150.0f, 50.0f, 0, 1);
}

// FUNCTION: ISLAND2 0x006548f7
void FUN_006548f7()
{
	int i;

	g_unk0x008929a8 = 1.0f;
	if (g_unk0x00979ca0) {
		for (i = 0; i < 12; i++) {
			FUN_00425af0(g_unk0x00975e44[g_unk0x008f6034[i]].unk0x04, 0, g_unk0x05d4db58[i]);
			FUN_00425b10(g_unk0x00975e44[g_unk0x008f6034[i]].unk0x04, 0, (int) (intptr_t) g_unk0x05d4db1c[i]);
		}
	}
	FUN_0041aa0d(0);
	FUN_00654773();
	FUN_0086cef0();
	FUN_00429f20();
	FUN_004216f7(g_unk0x05d4db18);
	FUN_0086c163();
	FUN_00654835();
	FUN_00446081();
	FUN_00654e77();
}

// Unused space: 4 bytes, here loop.
// FUNCTION: ISLAND2 0x006549d3
void FUN_006549d3()
{
	int loop;

	FUN_0065cba0();
	FUN_00653801(0);
}
