#include <string.h>

#include "Common/Z39ASB/c_hdrs/AGobs.h"
#include "Common/Z39ASB/c_hdrs/Init.h"
#include "Common/Z39ASB/c_hdrs/Shuttle.h"
#include "DrawHUD.h"
#include "GSMS_TXT.h"
#include "Manager.h"
#include "Material2.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z39ASB\\c_src\\Init.c"

int g_unk0x05d4e478[2];
int g_unk0x05d4e480;
int g_unk0x05d4e484;
int g_unk0x05d4e488;
int g_unk0x05d4e48c;
int g_unk0x05d4e490;
struct sUnk00421226* g_unk0x05d4e494;
class cUnk860c80* g_unk0x05d4e498;
int g_unk0x05d4e49c;
int g_unk0x05d4e4a4;
int g_unk0x05d4e4a8;
int g_unk0x05d4e4b4;
int g_unk0x05d4e4b8;
struct sUnk05d4e4c0 g_unk0x05d4e4c0[256];
int g_unk0x05d4fcc0[2];
int g_unk0x05d4fcc8;
int g_unk0x05d4fccc[3];
int g_unk0x05d4fcd8;
int g_unk0x05d4fce0;
int g_unk0x05d4fce4;
int g_unk0x05d4fce8;
char g_unk0x05d4fcec[4];

// FUNCTION: ISLAND2 0x006e1780
void FUN_006e1780()
{
	FUN_0041dcc5();
	FUN_00417c0c(14);
	g_unk0x05d4e478[0] = FUN_00429fb0(458);
	g_unk0x05d4e478[1] = FUN_00429fb0(459);
	g_unk0x05d4fccc[0] = FUN_0042a180(462);
	g_unk0x05d4fccc[1] = FUN_0042a180(461);
	g_unk0x05d4fccc[2] = FUN_0042a180(460);
	g_unk0x05d4e4b8 = FUN_0042a180(510);
	g_unk0x05d4fce0 = FUN_0042a180(591);
	g_unk0x05d4e490 = FUN_0042a180(589);
	g_unk0x05d4e4a4 = FUN_0042a180(512);
	g_unk0x05d4fcc0[0] = FUN_0042a180(514);
	g_unk0x05d4fcc0[1] = FUN_0042a180(513);
	g_unk0x05d4e488 = FUN_0042a180(515);
	g_unk0x05d4e48c = FUN_0042a180(516);
	g_unk0x05d4e484 = FUN_0042a180(511);
	g_unk0x05d4fce4 = FUN_0042a180(877);
	g_unk0x05d4fcd8 = FUN_0042a180(592);
	FUN_006e1b2f();
}

// FUNCTION: ISLAND2 0x006e18c0
void FUN_006e18c0()
{
	FUN_0042a1b0(g_unk0x05d4e4b8);
	FUN_0042a1b0(g_unk0x05d4fce0);
	FUN_0042a1b0(g_unk0x05d4e490);
	FUN_0042a1b0(g_unk0x05d4e4a4);
	FUN_0042a1b0(g_unk0x05d4e488);
	FUN_0042a1b0(g_unk0x05d4e48c);
	FUN_0042a1b0(g_unk0x05d4fcd8);
}

// FUNCTION: ISLAND2 0x006e1932
void FUN_006e1932()
{
	FUN_0041dcc0();
}

// FUNCTION: ISLAND2 0x006e1943
void FUN_006e1943(unsigned char a)
{
	if (a) {
		if (g_unk0x05d4e4b4 < 2950) {
			g_unk0x05d4e4b4 = (int) (g_unk0x05d4e4b4 + PER_FRAME(98.0f));
			FUN_0042a200(g_unk0x05d4fcd8, g_unk0x05d4e4b4 + 22050);
		}
		if (g_unk0x05d4e480 < 4050) {
			g_unk0x05d4e480 = (int) (g_unk0x05d4e480 + PER_FRAME(270.0f));
			FUN_0042a200(g_unk0x05d4e490, g_unk0x05d4e49c + 22050 - g_unk0x05d4e480);
		}
	}
	else {
		if (g_unk0x05d4e4b4 > 0) {
			g_unk0x05d4e4b4 = (int) (g_unk0x05d4e4b4 - PER_FRAME(98.0f));
			FUN_0042a200(g_unk0x05d4fcd8, g_unk0x05d4e4b4 + 22050);
		}
		if (g_unk0x05d4e480 > 0) {
			g_unk0x05d4e480 = (int) (g_unk0x05d4e480 - PER_FRAME(200.0f));
			FUN_0042a200(g_unk0x05d4e490, g_unk0x05d4e49c + 22050 - g_unk0x05d4e480);
		}
	}
}

// FUNCTION: ISLAND2 0x006e1a7f
void FUN_006e1a7f(unsigned char a)
{
	if (a) {
		if (g_unk0x05d4e49c < 22050) {
			g_unk0x05d4e49c = (int) (g_unk0x05d4e49c + PER_FRAME(245.0f));
			FUN_0042a200(g_unk0x05d4e490, g_unk0x05d4e49c + 22050);
		}
	}
	else if (g_unk0x05d4e49c > 0) {
		g_unk0x05d4e49c = (int) (g_unk0x05d4e49c - PER_FRAME(245.0f));
		FUN_0042a200(g_unk0x05d4e490, g_unk0x05d4e49c + 22050);
		FUN_0042a1b0(g_unk0x05d4fcd8);
	}
}

// FUNCTION: ISLAND2 0x006e1b2f
void FUN_006e1b2f()
{
	g_unk0x05d4e480 = 0;
	g_unk0x05d4e4b4 = 0;
	g_unk0x05d4e49c = 0;
}

// FUNCTION: ISLAND2 0x006e1b52
void FUN_006e1b52()
{
	int i;
	struct sUnk00401b8e* pActor;
	int count;

	count = 0;
	for (i = 0; i < g_unk0x00975e40; i++) {
		pActor = &g_unk0x00975e44[i];
		if (pActor->unk0x00[0] == 'A' && pActor->unk0x00[1] == 'S' && pActor->unk0x00[2] == 'T') {
			g_unk0x05d4e4c0[count].unk0x00 = &g_unk0x00975e44[i];
			count++;
			if (count == 256)
				break;
		}
	}
	g_unk0x05d4fcc8 = count;
}

// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x006e1c01
void FUN_006e1c01(int a)
{
	int i;
	int loop;

	FUN_006e1b52();
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_006e4200, 0, 0, 2, 1, 1);
	FUN_00440fe0(0);
	FUN_004114b7(252, 0);
	for (loop = 0; loop < 5; loop++)
		g_unk0x05d3fde0.unk0x42c.unk0x08[loop].unk0x04 = 0xffffff;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
	g_unk0x009ccb08 = &g_unk0x00975e44[1].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	g_unk0x00975e44[3].unk0x60 = 0;
	g_unk0x00975e44[4].unk0x60 = 0;
	g_unk0x00975e44[5].unk0x60 = 0;
	g_unk0x00975e44[6].unk0x60 = 0;
	g_unk0x00975e44[7].unk0x60 = 0;
	g_unk0x00975e44[8].unk0x60 = 0;
	g_unk0x00975e44[9].unk0x60 = 0;
	g_unk0x00975e44[10].unk0x60 = 0;
	g_unk0x00975e44[11].unk0x60 = 0;
	for (loop = 0; loop < g_unk0x00975e40; loop++) {
		if (!strnicmp("ASTA", g_unk0x00975e44[loop].unk0x00, 4))
			FUN_0042b150(&g_unk0x00975e44[loop], 255, 1);
	}
}

// FUNCTION: ISLAND2 0x006e1dd0
void FUN_006e1dd0()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x006e1de1
void FUN_006e1de1()
{
	g_unk0x05d4e494 = FUN_00421226("_data/messages/OG/English/asb.str");
	FUN_006e1f08("_data\\Overlays\\Z39ASB\\");
	FUN_006e1780();
	FUN_006f41bf();
	FUN_004298a0("z39asb");
	FUN_00407f00(1);
	FUN_00429d30(1.0f, 3200.0f, 3200.0f, 100.0f, 0, 0);
	FUN_00407f00(0);
	g_unk0x008929a8 = 0.3f;
	g_unk0x05d4e498 = FUN_00429eb0("Z38PAR");
	FUN_00429e30("Asteroid", g_unk0x05d4fcec);
	FUN_006e1c01(1);
	g_unk0x05d4fce8 = FUN_00424886("Data/fonts/main/main");
}

// FUNCTION: ISLAND2 0x006e1ea1
void FUN_006e1ea1()
{
	FUN_006e46b0();
	FUN_006e1c01(0);
	FUN_004114b7(252, 0);
}

// FUNCTION: ISLAND2 0x006e1ecb
void FUN_006e1ecb()
{
	FUN_00424897(g_unk0x05d4fce8);
	FUN_004216f7(g_unk0x05d4e494);
	FUN_006e1dd0();
	FUN_0086cef0();
	FUN_006e1932();
	FUN_00429ea0();
}

// FUNCTION: ISLAND2 0x006e1f08
void FUN_006e1f08(const char* a)
{
	int endTex;
	int* texList;
	int i;
	int startTex;

	texList = 0;
	startTex = FUN_0042b6c0();
	FUN_0042b4d0(a, "Text.opt");
	endTex = FUN_0042b6c0();
	texList = (int*) FUN_0041c028((endTex - startTex + 1) * sizeof(int), 1, FILE_NAME, 450);
	for (i = 0; i < endTex - startTex; i++)
		texList[i] = i - (endTex - startTex);
	g_unk0x05d4e4a8 = FUN_0042b490(endTex - startTex, texList);
	FUN_0041c050(texList);
	g_unk0x05d3fde0.unk0x3a8.unk0x04 = g_unk0x05d4e4a8;
	g_unk0x05d3fde0.unk0x30.unk0x00 = 0;
	for (i = 0; i < 12; i++)
		g_unk0x05d3fde0.unk0x3a8.unk0x10[i].unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[0].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[1].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[2].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[3].unk0x00 = 3;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[4].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[5].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[6].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[7].unk0x00 = 2;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[8].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[9].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[10].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x10[11].unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x3a8.unk0x7c = 0.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x78 = 1.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x80 = 1.0f;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x3a8.unk0x70.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x00 = 5;
	g_unk0x05d3fde0.unk0x3a8.unk0x08.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x42c.unk0x04 = g_unk0x05d4e4a8;
	for (i = 0; i < 5; i++) {
		g_unk0x05d3fde0.unk0x42c.unk0x08[i].unk0x00 = 4;
		g_unk0x05d3fde0.unk0x42c.unk0x08[i].unk0x04 = 0xffffff;
	}
	g_unk0x05d3fde0.unk0x42c.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x68.unk0x04[0] = 0;
	g_unk0x05d3fde0.unk0x00 = g_unk0x05d4e4a8;
}
