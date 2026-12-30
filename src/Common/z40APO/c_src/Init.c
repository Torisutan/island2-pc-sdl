#include "DrawHUD.h"
#include "GSMS_TXT.h"
#include "Load.h"
#include "Material2.h"
#include "SD2d.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk00401a20.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"

#include "Common/z40APO/c_hdrs/AGobs.h"
#include "Common/z40APO/c_hdrs/Asteroid.h"
#include "Common/z40APO/c_hdrs/Brickbot.h"
#include "Common/z40APO/c_hdrs/Galaxy.h"
#include "Common/z40APO/c_hdrs/Init.h"
#include "Common/z40APO/c_hdrs/Para.h"
#include "Common/z40APO/c_hdrs/Parogel.h"
#include "Common/z40APO/c_hdrs/Rockmon.h"
#include "Common/z40APO/c_hdrs/unk006fb810.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z40APO\\c_src\\Init.c"

class cUnk860c80* g_unk0x05d4fd58;
struct sUnk00421226* g_unk0x05d4fd5c;
int g_unk0x05d4fd60;

// FUNCTION: ISLAND2 0x006fb2a0
void FUN_006fb2a0(int a)
{
	FUN_00407f00(1);
	FUN_00429d30(4.0f, 4000.0f, 4000.0f, 600.0f, 0xff000000, 1);
	FUN_00407f00(0);
}

// Loads the pictures of the display.
// FUNCTION: ISLAND2 0x006fb2dc
void FUN_006fb2dc(const char* path)
{
	int startTex;
	int endTex;
	int* texList;
	int i;

	FUN_00445342();
	startTex = FUN_0042b6c0();
	FUN_0042b4d0(path, "Text.opt");
	endTex = FUN_0042b6c0();
	texList = (int*) FUN_0041c028((endTex - startTex + 1) * sizeof(int), 1, FILE_NAME, 46);
	for (i = 0; i < endTex - startTex; i++)
		texList[i] = i - (endTex - startTex);
	g_unk0x05d3fde0.unk0x00 = FUN_0042b490(endTex - startTex, texList);
	g_unk0x05d3fde0.unk0x28.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x28.unk0x04 = -1;
	FUN_0041c050(texList);
}

// Gives the actors their behaviours, the first time (1) or again (0), and places the camera.
// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x006fb399
void FUN_006fb399(int a)
{
	int i; // not used

	FUN_0086d406(a);
	FUN_006fb2a0(1);
	FUN_00440fe0(1);
	FUN_00441036("z40OGL", "og");
	FUN_00441067(0, "ogl02", "apo01");
	FUN_0086d47c(&g_unk0x00975e44[6]);
	FUN_0086d507(g_unk0x00975e44[6].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[6], FUN_006fff0f, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[79]);
	FUN_0086d182(&g_unk0x00975e44[79], FUN_006fdb0e, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[7]);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_006fd752, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[69]);
	FUN_0086d182(&g_unk0x00975e44[69], FUN_006fd1b0, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[86]);
	FUN_0086d182(&g_unk0x00975e44[86], FUN_006fc2d8, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[0]);
	FUN_0086d182(&g_unk0x00975e44[0], FUN_006fbf89, 0, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[79], 255, 2);
	g_unk0x00975e44[42].unk0x60 &= ~2;
	g_unk0x00975e44[3].unk0x60 &= ~2;
	g_unk0x00975e44[5].unk0x60 &= ~2;
	g_unk0x00975e44[4].unk0x60 &= ~2;
	FUN_0042b150(&g_unk0x00975e44[0], 255, 3);
	FUN_0042b150(&g_unk0x00975e44[3], 255, 3);
	FUN_0042b150(&g_unk0x00975e44[5], 255, 3);
	FUN_0042b150(&g_unk0x00975e44[4], 255, 3);
	g_unk0x00975e44[77].unk0x60 &= ~2;
	g_unk0x00975e44[78].unk0x60 &= ~2;
	FUN_00429780(&g_unk0x00975e44[43]);
	g_unk0x009ccb08 = &g_unk0x00975e44[6].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
}

// FUNCTION: ISLAND2 0x006fb6a6
void FUN_006fb6a6()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x006fb6b0
void FUN_006fb6b0()
{
	FUN_00884370(1, "_Data\\z40apo\\Waypoints\\W_PATH");
	FUN_00884370(2, "_Data\\z40apo\\Waypoints\\W_CSM");
	g_unk0x05d4fd60 = FUN_00424886("data/fonts/main/main");
	g_unk0x05d4fd5c = FUN_00421226("_data/messages/OG/English/apo.str");
	FUN_006fb2dc("_data\\Overlays\\Z40APO\\");
	FUN_007085ba();
	FUN_004298a0("z40apo");
	g_unk0x05d4fd58 = FUN_00429eb0("Z40APO");
	FUN_006fb399(1);
}

// FUNCTION: ISLAND2 0x006fb732
void FUN_006fb732()
{
	g_unk0x00975e44[42].unk0x60 &= ~2;
	g_unk0x00975e44[3].unk0x60 &= ~2;
	g_unk0x00975e44[5].unk0x60 &= ~2;
	g_unk0x00975e44[4].unk0x60 &= ~2;
	FUN_0042a1b0(g_unk0x05d4fd88);
	FUN_0042a1b0(g_unk0x05d4fdac);
	FUN_0042a1b0(g_unk0x05d4fd8c);
	FUN_007005d0();
	FUN_006fb399(0);
}

// FUNCTION: ISLAND2 0x006fb7e2
void FUN_006fb7e2()
{
	FUN_006fb6a6();
	FUN_0086cef0();
	FUN_004216f7(g_unk0x05d4fd5c);
	FUN_00424897(g_unk0x05d4fd60);
}
