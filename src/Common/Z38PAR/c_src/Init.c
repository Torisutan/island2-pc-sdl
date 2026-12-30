#include "DrawHUD.h"
#include "GSMS_TXT.h"
#include "Material2.h"
#include "SD2d.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGGen.h"
#include "seabed.h"
#include "unk00401a20.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"

#include "Common/Z02LGI/c_hdrs/SeaAmin.h"
#include "Common/Z38PAR/c_hdrs/AGobs.h"
#include "Common/Z38PAR/c_hdrs/Balloon.h"
#include "Common/Z38PAR/c_hdrs/Bird.h"
#include "Common/Z38PAR/c_hdrs/Boat.h"
#include "Common/Z38PAR/c_hdrs/Init.h"
#include "Common/Z38PAR/c_hdrs/Para.h"
#include "Common/Z38PAR/c_hdrs/Plane.h"
#include "Common/Z38PAR/c_hdrs/test.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z38PAR\\c_src\\Init.c"

int g_unk0x05d4e2f4;
struct sUnk00421226* g_unk0x05d4e2f8;
class cUnk860c80* g_unk0x05d4e300;

// Loads the pictures of the display.
// FUNCTION: ISLAND2 0x006d6ce0
void FUN_006d6ce0(const char* path)
{
	int startTex;
	int endTex;
	int* texList;
	int i;

	FUN_00445342();
	startTex = FUN_0042b6c0();
	FUN_0042b4d0(path, "Text.opt");
	endTex = FUN_0042b6c0();
	texList = (int*) FUN_0041c028((endTex - startTex + 1) * sizeof(int), 1, FILE_NAME, 39);
	for (i = 0; i < endTex - startTex; i++)
		texList[i] = i - (endTex - startTex);
	g_unk0x05d3fde0.unk0x00 = FUN_0042b490(endTex - startTex, texList);
	g_unk0x05d3fde0.unk0x28.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x28.unk0x04 = -1;
	FUN_0041c050(texList);
}

// FUNCTION: ISLAND2 0x006d6d9d
void FUN_006d6d9d(int a)
{
	FUN_00407f00(1);
	FUN_00429d30(4.0f, 1600.0f, 1600.0f, 200.0f, -1, 1);
	FUN_00407f00(0);
}

// Gives the actors their behaviours, the first time (1) or again (0), and places the camera.
// Unused space: 4 bytes, here i.
// FUNCTION: ISLAND2 0x006d6dd6
void FUN_006d6dd6(int a)
{
	int i;

	FUN_0086d406(a);
	FUN_006d6d9d(1);
	FUN_00440fe0(0);
	FUN_0086d47c(&g_unk0x00975e44[8]);
	FUN_0086d507(g_unk0x00975e44[8].unk0x5c, 19);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 134);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_00457172, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 14);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_0086e444, 0, 0, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[8], FUN_006daac6, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[34]);
	FUN_0086d182(&g_unk0x00975e44[34], FUN_006d868c, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[35]);
	FUN_0086d182(&g_unk0x00975e44[35], FUN_006d8360, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[13]);
	FUN_0086d182(&g_unk0x00975e44[13], FUN_006d814e, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[9]);
	FUN_0086d182(&g_unk0x00975e44[9], FUN_006d7ed8, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[40]);
	FUN_0086d182(&g_unk0x00975e44[40], FUN_006d786d, 0, 0, 2, 1, 1);
	g_unk0x009ccb08 = &g_unk0x00975e44[8].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
}

// FUNCTION: ISLAND2 0x006d7026
void FUN_006d7026()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x006d7030
void FUN_006d7030()
{
	FUN_0042b740("_Data\\GENERICBITS\\Backdrop\\");
	g_unk0x05d4e2f4 = FUN_00424886("data/fonts/main/main");
	g_unk0x05d4e2f8 = FUN_00421226("_data/messages/LI/English/parstr.str");
	FUN_006d6ce0("_Data\\Overlays\\Z38PAR\\");
	FUN_006dec10();
	FUN_004298a0("z38par");
	g_unk0x05d4e300 = FUN_00429eb0("Z38PAR");
	FUN_006d6dd6(1);
}

// FUNCTION: ISLAND2 0x006d70a1
void FUN_006d70a1()
{
	FUN_006daf70();
	FUN_006d6dd6(0);
}

// FUNCTION: ISLAND2 0x006d70b5
void FUN_006d70b5()
{
	FUN_006d7026();
	FUN_0086cef0();
	FUN_004216f7(g_unk0x05d4e2f8);
	FUN_00424897(g_unk0x05d4e2f4);
}
