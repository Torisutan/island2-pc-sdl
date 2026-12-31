#include <math.h>
#include <stdio.h>
#include <string.h>

#include "DrawHUD.h"
#include "Platform.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDText.h"
#include "SGPauseM.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk00424c90.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk008764c0.h"

#include "Common/Z04IFC/c_hdrs/Map.h"
#include "Common/Z04IFC/c_hdrs/unk0073dc60.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z04IFC\\c_src\\Map.c"

struct sUnk00971600 g_unk0x00910250[4] = {
	{"!IFCHSE2", 0, 0, 0},
	{"!IFCREDG", 1, 42, 0},
	{"!IFCSNAP", 1, 43, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910380[3] = {
	{"!IFCRADI", 0, 0, 0},
	{"!IFCDJAB", 1, 29, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910468[4] = {
	{"!IFCHSE1", 0, 0, 0},
	{"!IFCDARR", 1, 45, 0},
	{"!IFCRICH", 1, 31, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910598[3] = {
	{"!IFCINFC", 0, 0, 0},
	{"!IFCINFO", 1, 18, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910680[4] = {
	{"!IFCHOSP", 0, 0, 0},
	{"!IFCCLIK", 1, 35, 0},
	{"!IFCPETE", 1, 44, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009107b0[3] = {
	{"!IFCPHSE", 0, 0, 0},
	{"!IFCPEPP", 1, 23, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910898[4] = {
	{"!IFCHSE3", 0, 0, 0},
	{"!IFCSTEV", 1, 30, 0},
	{"!IFCROBB", 1, 32, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009109c8[3] = {
	{"!IFCCTRL", 0, 0, 0},
	{"!IFCTBOB", 1, 28, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910ab0[3] = {
	{"!IFCSKTP", 0, 0, 0},
	{"!IFCHOGG", 1, 41, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910b98[4] = {
	{"!IFCGRGE", 0, 0, 0},
	{"!IFCNANC", 1, 24, 0},
	{"!IFCNUBB", 1, 25, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910cc8[3] = {
	{"!IFCSHP2", 0, 0, 0},
	{"!IFCJACK", 1, 34, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910db0[4] = {
	{"!IFCPOLB", 0, 0, 0},
	{"!IFCNICK", 1, 21, 0},
	{"!IFCLICK", 1, 26, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910ee0[3] = {
	{"!IFCJAIL", 0, 0, 0},
	{"!IFCBRIK", 1, 17, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00910fc8[3] = {
	{"!IFCRESQ", 0, 0, 0},
	{"!IFCVALS", 1, 27, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009110b0[4] = {
	{"!IFCPIZB", 0, 0, 0},
	{"!IFCPAPA", 1, 19, 0},
	{"!IFCMAMA", 1, 20, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009111e0[4] = {
	{"!IFCSHP1", 0, 0, 0},
	{"!IFCPOST", 1, 33, 0},
	{"!IFCMAIL", 1, 39, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911310[3] = {
	{"!IFCTRNS", 0, 0, 0},
	{"!IFCSUPE", 1, 40, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009113f8[3] = {
	{"!IFCBRIK", 0, (intptr_t) &g_unk0x00975e44[1], 0},
	{"!IFCBRIK02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009114e0[3] = {
	{"!IFCINFO", 0, (intptr_t) &g_unk0x00975e44[2], 0},
	{"!IFCINFO02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009115c8[3] = {
	{"!IFCPAPA", 0, (intptr_t) &g_unk0x00975e44[3], 0},
	{"!IFCPAPA02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009116b0[3] = {
	{"!IFCMAMA", 0, (intptr_t) &g_unk0x00975e44[4], 0},
	{"!IFCMAMA02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911798[3] = {
	{"!IFCNICK", 0, (intptr_t) &g_unk0x00975e44[5], 0},
	{"!IFCNICK02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911880[3] = {
	{"!IFCBILL", 0, (intptr_t) &g_unk0x00975e44[6], 0},
	{"!IFCBILL02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911968[3] = {
	{"!IFCPEPP", 0, (intptr_t) &g_unk0x00975e44[7], 0},
	{"!IFCPEPP02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911a50[3] = {
	{"!IFCNANC", 0, (intptr_t) &g_unk0x00975e44[8], 0},
	{"!IFCNANC02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911b38[3] = {
	{"!IFCNUBB", 0, (intptr_t) &g_unk0x00975e44[9], 0},
	{"!IFCNUBB02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911c20[3] = {
	{"!IFCLICK", 0, (intptr_t) &g_unk0x00975e44[10], 0},
	{"!IFCLICK02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911d08[3] = {
	{"!IFCVALS", 0, (intptr_t) &g_unk0x00975e44[11], 0},
	{"!IFCVALS02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911df0[3] = {
	{"!IFCTBOB", 0, (intptr_t) &g_unk0x00975e44[12], 0},
	{"!IFCTBOB02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911ed8[3] = {
	{"!IFCDJAB", 0, (intptr_t) &g_unk0x00975e44[13], 0},
	{"!IFCDJAB02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00911fc0[3] = {
	{"!IFCSTEV", 0, (intptr_t) &g_unk0x00975e44[14], 0},
	{"!IFCSTEV02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009120a8[3] = {
	{"!IFCRICH", 0, (intptr_t) &g_unk0x00975e44[15], 0},
	{"!IFCRICH02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912190[3] = {
	{"!IFCROBB", 0, (intptr_t) &g_unk0x00975e44[16], 0},
	{"!IFCROBB02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912278[3] = {
	{"!IFCPOST", 0, (intptr_t) &g_unk0x00975e44[17], 0},
	{"!IFCPOST02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912360[3] = {
	{"!IFCJACK", 0, (intptr_t) &g_unk0x00975e44[18], 0},
	{"!IFCJACK02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912448[3] = {
	{"!IFCCLIK", 0, (intptr_t) &g_unk0x00975e44[19], 0},
	{"!IFCCLIK02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912530[3] = {
	{"!IFCXXX0", 0, (intptr_t) &g_unk0x00975e44[20], 0},
	{"!IFCXXX002", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912618[3] = {
	{"!IFCXXX1", 0, (intptr_t) &g_unk0x00975e44[21], 0},
	{"!IFCXXX102", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912700[3] = {
	{"!IFCXXX2", 0, (intptr_t) &g_unk0x00975e44[22], 0},
	{"!IFCXXX202", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009127e8[3] = {
	{"!IFCMAIL", 0, (intptr_t) &g_unk0x00975e44[23], 0},
	{"!IFCMAIL02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009128d0[3] = {
	{"!IFCSUPE", 0, (intptr_t) &g_unk0x00975e44[24], 0},
	{"!IFCSUPE02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x009129b8[3] = {
	{"!IFCHOGG", 0, (intptr_t) &g_unk0x00975e44[25], 0},
	{"!IFCHOGG02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912aa0[3] = {
	{"!IFCREDG", 0, (intptr_t) &g_unk0x00975e44[26], 0},
	{"!IFCREDG02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912b88[3] = {
	{"!IFCSNAP", 0, (intptr_t) &g_unk0x00975e44[27], 0},
	{"!IFCSNAP02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912c70[3] = {
	{"!IFCPETE", 0, (intptr_t) &g_unk0x00975e44[28], 0},
	{"!IFCPETE02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk00971600 g_unk0x00912d58[3] = {
	{"!IFCDARR", 0, (intptr_t) &g_unk0x00975e44[29], 0},
	{"!IFCDARR02", 0, 0, 0},
	{"!BACK", 2, 0, 0},
};
struct sUnk009741f8 g_unk0x00912e40[46] = {
	{0, 4, g_unk0x00910250, 0, 0},
	{0, 3, g_unk0x00910380, 0, 0},
	{0, 4, g_unk0x00910468, 0, 0},
	{0, 3, g_unk0x00910598, 0, 0},
	{0, 4, g_unk0x00910680, 0, 0},
	{0, 3, g_unk0x009107b0, 0, 0},
	{0, 4, g_unk0x00910898, 0, 0},
	{0, 3, g_unk0x009109c8, 0, 0},
	{0, 3, g_unk0x00910ab0, 0, 0},
	{0, 4, g_unk0x00910b98, 0, 0},
	{0, 3, g_unk0x00910cc8, 0, 0},
	{0, 4, g_unk0x00910db0, 0, 0},
	{0, 3, g_unk0x00910ee0, 0, 0},
	{0, 3, g_unk0x00910fc8, 0, 0},
	{0, 4, g_unk0x009110b0, 0, 0},
	{0, 4, g_unk0x009111e0, 0, 0},
	{0, 3, g_unk0x00911310, 0, 0},
	{2, 3, g_unk0x009113f8, 0, 0},
	{2, 3, g_unk0x009114e0, 0, 0},
	{2, 3, g_unk0x009115c8, 0, 0},
	{2, 3, g_unk0x009116b0, 0, 0},
	{2, 3, g_unk0x00911798, 0, 0},
	{2, 3, g_unk0x00911880, 0, 0},
	{2, 3, g_unk0x00911968, 0, 0},
	{2, 3, g_unk0x00911a50, 0, 0},
	{2, 3, g_unk0x00911b38, 0, 0},
	{2, 3, g_unk0x00911c20, 0, 0},
	{2, 3, g_unk0x00911d08, 0, 0},
	{2, 3, g_unk0x00911df0, 0, 0},
	{2, 3, g_unk0x00911ed8, 0, 0},
	{2, 3, g_unk0x00911fc0, 0, 0},
	{2, 3, g_unk0x009120a8, 0, 0},
	{2, 3, g_unk0x00912190, 0, 0},
	{2, 3, g_unk0x00912278, 0, 0},
	{2, 3, g_unk0x00912360, 0, 0},
	{2, 3, g_unk0x00912448, 0, 0},
	{2, 3, g_unk0x00912530, 0, 0},
	{2, 3, g_unk0x00912618, 0, 0},
	{2, 3, g_unk0x00912700, 0, 0},
	{2, 3, g_unk0x009127e8, 0, 0},
	{2, 3, g_unk0x009128d0, 0, 0},
	{2, 3, g_unk0x009129b8, 0, 0},
	{2, 3, g_unk0x00912aa0, 0, 0},
	{2, 3, g_unk0x00912b88, 0, 0},
	{2, 3, g_unk0x00912c70, 0, 0},
	{2, 3, g_unk0x00912d58, 0, 0},
};
struct sUnk0041af55 g_unk0x009131d8 = {FUN_0073c872, FUN_0073ca1f, FUN_0073cba3, FUN_0073ca39, FUN_0073cabb, FUN_0073ca96};
struct sUnk0041af55 g_unk0x009131f0 = {FUN_0073cbd3, FUN_0073cefd, FUN_0073d7cb, FUN_0073d288, FUN_0073d35e, FUN_0073d339};
struct sUnk0041af55 g_unk0x00913208 = {FUN_0073d7fb, FUN_0073d833, FUN_0073d961, FUN_0073d84d, FUN_0073d8ae, FUN_0073d889};
struct sUnk0041af55 g_unk0x00913220 = {FUN_0073d991, FUN_0073daea, FUN_0073dc2c, FUN_0073db04, FUN_0073db65, FUN_0073db40};
struct sUnk0086ce26* g_unk0x05d50844;
int g_unk0x05d50848;
struct sUnk00421226* g_unk0x05d5084c;
int g_unk0x05d50850;
int g_unk0x05d50854;
int g_unk0x05d50858;
int g_unk0x05d5085c;
int g_unk0x05d50860;

// Generated by the compiler for the pages of the menu that hold the address of an actor: a call, and the assignments.
// SYNTHETIC: ISLAND2 0x0073aee0
// $E2
// SYNTHETIC: ISLAND2 0x0073aef1
// $E1
// SYNTHETIC: ISLAND2 0x0073afb2
// $E5
// SYNTHETIC: ISLAND2 0x0073afc3
// $E4
// SYNTHETIC: ISLAND2 0x0073b086
// $E8
// SYNTHETIC: ISLAND2 0x0073b097
// $E7
// SYNTHETIC: ISLAND2 0x0073b15a
// $E11
// SYNTHETIC: ISLAND2 0x0073b16b
// $E10
// SYNTHETIC: ISLAND2 0x0073b22e
// $E14
// SYNTHETIC: ISLAND2 0x0073b23f
// $E13
// SYNTHETIC: ISLAND2 0x0073b302
// $E17
// SYNTHETIC: ISLAND2 0x0073b313
// $E16
// SYNTHETIC: ISLAND2 0x0073b3d6
// $E20
// SYNTHETIC: ISLAND2 0x0073b3e7
// $E19
// SYNTHETIC: ISLAND2 0x0073b4aa
// $E23
// SYNTHETIC: ISLAND2 0x0073b4bb
// $E22
// SYNTHETIC: ISLAND2 0x0073b57e
// $E26
// SYNTHETIC: ISLAND2 0x0073b58f
// $E25
// SYNTHETIC: ISLAND2 0x0073b652
// $E29
// SYNTHETIC: ISLAND2 0x0073b663
// $E28
// SYNTHETIC: ISLAND2 0x0073b726
// $E32
// SYNTHETIC: ISLAND2 0x0073b737
// $E31
// SYNTHETIC: ISLAND2 0x0073b7fa
// $E35
// SYNTHETIC: ISLAND2 0x0073b80b
// $E34
// SYNTHETIC: ISLAND2 0x0073b8ce
// $E38
// SYNTHETIC: ISLAND2 0x0073b8df
// $E37
// SYNTHETIC: ISLAND2 0x0073b9a2
// $E41
// SYNTHETIC: ISLAND2 0x0073b9b3
// $E40
// SYNTHETIC: ISLAND2 0x0073ba76
// $E44
// SYNTHETIC: ISLAND2 0x0073ba87
// $E43
// SYNTHETIC: ISLAND2 0x0073bb4a
// $E47
// SYNTHETIC: ISLAND2 0x0073bb5b
// $E46
// SYNTHETIC: ISLAND2 0x0073bc1e
// $E50
// SYNTHETIC: ISLAND2 0x0073bc2f
// $E49
// SYNTHETIC: ISLAND2 0x0073bcf2
// $E53
// SYNTHETIC: ISLAND2 0x0073bd03
// $E52
// SYNTHETIC: ISLAND2 0x0073bdc6
// $E56
// SYNTHETIC: ISLAND2 0x0073bdd7
// $E55
// SYNTHETIC: ISLAND2 0x0073be9a
// $E59
// SYNTHETIC: ISLAND2 0x0073beab
// $E58
// SYNTHETIC: ISLAND2 0x0073bf6e
// $E62
// SYNTHETIC: ISLAND2 0x0073bf7f
// $E61
// SYNTHETIC: ISLAND2 0x0073c042
// $E65
// SYNTHETIC: ISLAND2 0x0073c053
// $E64
// SYNTHETIC: ISLAND2 0x0073c116
// $E68
// SYNTHETIC: ISLAND2 0x0073c127
// $E67
// SYNTHETIC: ISLAND2 0x0073c1ea
// $E71
// SYNTHETIC: ISLAND2 0x0073c1fb
// $E70
// SYNTHETIC: ISLAND2 0x0073c2be
// $E74
// SYNTHETIC: ISLAND2 0x0073c2cf
// $E73
// SYNTHETIC: ISLAND2 0x0073c392
// $E77
// SYNTHETIC: ISLAND2 0x0073c3a3
// $E76
// SYNTHETIC: ISLAND2 0x0073c466
// $E80
// SYNTHETIC: ISLAND2 0x0073c477
// $E79
// SYNTHETIC: ISLAND2 0x0073c53a
// $E83
// SYNTHETIC: ISLAND2 0x0073c54b
// $E82
// SYNTHETIC: ISLAND2 0x0073c60e
// $E86
// SYNTHETIC: ISLAND2 0x0073c61f
// $E85

// Shows a page of the menu. Returns 1 when it is left.
// FUNCTION: ISLAND2 0x0073c6e2
int FUN_0073c6e2(int a)
{
	int res = 0;
	int option = 3;
	intptr_t item;
	int index;

	FUN_008764c0(&option);
	if (g_unk0x05d50844->unk0x1c == -1) {
		g_unk0x05d50844->unk0x00 = a;
		g_unk0x05d50844->unk0x04 = 1;
		g_unk0x05d50844->unk0x08 = 0;
		g_unk0x05d50844->unk0x0c = 0;
		g_unk0x05d50844->unk0x14 = 0;
		g_unk0x05d50844->unk0x20 = -1;
		g_unk0x05d50844->unk0x1c = 0;
		return 0;
	}
	switch (FUN_004187d5(g_unk0x05d50844, &item, &index, 3)) {
	case 1:
		g_unk0x05d50848 = (int) FUN_004209ae(FUN_0041df61()) % 3;
		if (g_unk0x05d50848 == 0)
			FUN_0042a1a0(g_unk0x05d50884);
		else if (g_unk0x05d50848 == 1)
			FUN_0042a1a0(g_unk0x05d50888);
		else
			FUN_0042a1a0(g_unk0x05d5088c);
		break;
	case 2:
		if (index == -1)
			res = 1;
		break;
	}
	if (res)
		g_unk0x05d50844->unk0x1c = -1;
	return res;
}

// FUNCTION: ISLAND2 0x0073c858
void FUN_0073c858()
{
	FUN_00418c3a(g_unk0x05d50844);
}

// The place on the map that is selected. A save of the original has the address of the actor in this variable, not its index.
static struct sUnk00401b8e* SelectedActor()
{
	int index = FUN_00411495(250);

	return &g_unk0x00975e44[index >= 0 && index < g_unk0x00975e40 ? index : 47];
}

// FUNCTION: ISLAND2 0x0073c872
int FUN_0073c872(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00401b8e* actor;
	struct sUnk0073c872* pThis = (struct sUnk0073c872*) b;

	actor = SelectedActor();
	if (actor == a) {
		if (g_unk0x05d50854 || g_unk0x05d5085c)
			g_unk0x05d3fde0.unk0x68.unk0x04[0] = '\0';
		else {
			sprintf(g_unk0x05d3fde0.unk0x68.unk0x04, "%s", FUN_00421888(g_unk0x05d5084c, pThis->unk0x1c));
			if (g_unk0x00975e80 & 1) {
				if (!memcmp(actor - 1, "PONT", 4)) {
					FUN_004114b7(250, FUN_00411495(250) - 1);
					g_unk0x00975e80 = 0;
					FUN_0042a1b0(g_unk0x05d5087c);
					FUN_0042a1a0(g_unk0x05d5087c);
				}
			}
			if (g_unk0x00975e80 & 2) {
				if (!memcmp(actor + 1, "PONT", 4)) {
					FUN_004114b7(250, FUN_00411495(250) + 1);
					g_unk0x00975e80 = 0;
					FUN_0042a1b0(g_unk0x05d5087c);
					FUN_0042a1a0(g_unk0x05d5087c);
				}
			}
		}
		a->unk0x0c.y += (float) (sin(pThis->unk0x24) * pThis->unk0x14);
		pThis->unk0x24 += DEGREES(10);
		if (pThis->unk0x24 > 2 * PI)
			pThis->unk0x24 = 0.0f;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0073ca1f
int FUN_0073ca1f(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0073c872* pThis = (struct sUnk0073c872*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0073ca39
int FUN_0073ca39(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00401b8e* actor;
	struct sUnk0073c872* pThis = (struct sUnk0073c872*) b;

	actor = SelectedActor();
	if (actor == a)
		FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0073ca96
int FUN_0073ca96(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0073c872* pThis = (struct sUnk0073c872*) a;

	*b = &pThis->unk0x24;
	return SAVED_TO(0x28, 0x24);
}

// FUNCTION: ISLAND2 0x0073cabb
int FUN_0073cabb(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0073c872* pThis = (struct sUnk0073c872*) a;

	memcpy(&pThis->unk0x24, b, SAVED_TO(0x28, 0x24));
	return 1;
}

// FUNCTION: ISLAND2 0x0073caf4
struct sUnk0041abfe* FUN_0073caf4(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0073caf4* pData = (struct sUnk0073caf4*) b;
	struct sUnk0073c872* pThis;

	if (!c) {
		pThis = (struct sUnk0073c872*) FUN_0041c028(sizeof(struct sUnk0073c872), 1, FILE_NAME, 584);
		pThis->unk0x00.unk0x04 = &g_unk0x009131d8;
	}
	else
		pThis = (struct sUnk0073c872*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x14 = 0.04f;
	pThis->unk0x24 = 0.0f;
	pThis->unk0x18 = pData->unk0x00;
	strcpy(pThis->unk0x1c, pData->unk0x04);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0073cba3
int FUN_0073cba3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0073c872* pThis = (struct sUnk0073c872*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0073cbd3
int FUN_0073cbd3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	int index;
	struct sUnk0073cbd3* pThis = (struct sUnk0073cbd3*) b;

	FUN_0042a1a0(g_unk0x05d50878);
	FUN_0042a1a0(g_unk0x05d50890);
	FUN_0042a1a0(g_unk0x05d50894);
	index = (int) FUN_004209ae(FUN_0041df61()) % 2000;
	switch (index) {
	case 1589:
		FUN_0042a1a0(g_unk0x05d50868);
		break;
	case 244:
		FUN_0042a1a0(g_unk0x05d5086c);
		break;
	case 816:
		FUN_0042a1a0(g_unk0x05d50870);
		break;
	case 1145:
		FUN_0042a1a0(g_unk0x05d50874);
		break;
	}
	if (pThis->unk0x18 != 2) {
		a->unk0x60 |= 2;
		FUN_004221e4(&a->unk0x0c, 0.0f, PI, 0.0f, 2.657f, 0.0f, -3.761f);
	}
	if (pThis->unk0x18 == 1) {
		if (g_unk0x00975e80 & 0x40) {
			pThis->unk0x18 = 2;
			FUN_0073c858();
			g_unk0x05d50854 = 1;
			FUN_004232a3(g_unk0x00975e44[7].unk0x08, 115, 0.0f);
		}
		if (g_unk0x00975e80 & 0x10000) {
			pThis->unk0x18 = 2;
			FUN_0073c858();
			g_unk0x05d50854 = 1;
			FUN_004232a3(g_unk0x00975e44[7].unk0x08, 115, 0.0f);
		}
		if (g_unk0x00975e80 & 8) {
			FUN_0042a1b0(g_unk0x05d50898);
			FUN_0042a1a0(g_unk0x05d50898);
			pThis->unk0x18 = 6;
			pThis->unk0x1c = 0;
		}
	}
	if (pThis->unk0x18 == 3) {
		if (g_unk0x00975e80 & 4) {
			FUN_0042a1b0(g_unk0x05d50864);
			FUN_0042a1a0(g_unk0x05d50864);
			pThis->unk0x18 = 5;
			pThis->unk0x1c = 0;
		}
		if (g_unk0x00975e80 & 0x40) {
			FUN_0042a1b0(g_unk0x05d50864);
			FUN_0042a1a0(g_unk0x05d50864);
			pThis->unk0x18 = 5;
			pThis->unk0x1c = 0;
		}
		if (g_unk0x00975e80 & 0x10000) {
			FUN_0042a1b0(g_unk0x05d50864);
			FUN_0042a1a0(g_unk0x05d50864);
			pThis->unk0x18 = 5;
			pThis->unk0x1c = 0;
		}
		if (g_unk0x00975e80 & 1) {
			pThis->unk0x18 = 7;
			pThis->unk0x1c = 0;
			g_unk0x05d50860 = 1;
		}
		if (g_unk0x00975e80 & 8) {
			pThis->unk0x18 = 7;
			pThis->unk0x1c = 0;
			g_unk0x05d50860 = 1;
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0073cefd
int FUN_0073cefd(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct Matrix4 camMatrix;
	struct sUnk0073cbd3* pThis = (struct sUnk0073cbd3*) b;

	g_unk0x009ccb18.unk0x00.x = 0.0f;
	g_unk0x009ccb18.unk0x00.y = 7.04f;
	g_unk0x009ccb18.unk0x00.z = -4.8f;
	g_unk0x009ccb18.unk0x0c.x = 0.0f;
	g_unk0x009ccb18.unk0x0c.y = 7.04f;
	g_unk0x009ccb18.unk0x0c.z = -12.8f;
	if (pThis->unk0x18 == 0) {
		g_unk0x009ccb18.unk0x00.x = 24.0f - pThis->unk0x1c * 0.15f * 8.0f;
		g_unk0x009ccb18.unk0x00.z = 7.2f;
		pThis->unk0x1c++;
		if (pThis->unk0x1c > 20)
			pThis->unk0x18 = 4;
	}
	if (pThis->unk0x18 == 5) {
		g_unk0x009ccb18.unk0x00.z = 7.2f - pThis->unk0x1c * 0.065f * 8.0f;
		pThis->unk0x1c++;
		if (pThis->unk0x1c > 20)
			pThis->unk0x18 = 1;
	}
	if (pThis->unk0x18 == 6) {
		g_unk0x009ccb18.unk0x00.z = -4.8f + pThis->unk0x1c * 0.065f * 8.0f;
		pThis->unk0x1c++;
		if (pThis->unk0x1c > 20)
			pThis->unk0x18 = 3;
	}
	if (pThis->unk0x18 == 7) {
		g_unk0x009ccb18.unk0x00.z = 7.2f;
		g_unk0x009ccb18.unk0x0c.x = sin(pThis->unk0x1c * PI / 20.0f);
		g_unk0x009ccb18.unk0x0c.z = 7.2f - cos(pThis->unk0x1c * PI / 20.0f);
		pThis->unk0x1c++;
		if (pThis->unk0x1c > 8) {
			g_unk0x05d50858 = 1;
			pThis->unk0x18 = 8;
		}
	}
	if (pThis->unk0x18 == 9) {
		g_unk0x009ccb18.unk0x00.z = 7.2f;
		g_unk0x009ccb18.unk0x0c.x = sin((10 - pThis->unk0x1c) * PI / 20.0f);
		g_unk0x009ccb18.unk0x0c.z = 7.2f - cos((10 - pThis->unk0x1c) * PI / 20.0f);
		pThis->unk0x1c++;
		if (pThis->unk0x1c > 8)
			pThis->unk0x18 = 3;
	}
	if (pThis->unk0x18 == 8) {
		if (!g_unk0x05d50858) {
			pThis->unk0x1c = 0;
			pThis->unk0x18 = 9;
			g_unk0x05d50860 = 0;
		}
		g_unk0x009ccb18.unk0x00.z = 7.2f;
		g_unk0x009ccb18.unk0x0c.x = sin(8 * PI / 20.0f);
		g_unk0x009ccb18.unk0x0c.z = 7.2f - cos(8 * PI / 20.0f);
	}
	if (pThis->unk0x18 == 4) {
		g_unk0x009ccb18.unk0x00.z = 7.2f;
		pThis->unk0x18 = 3;
	}
	if (pThis->unk0x18 == 3)
		g_unk0x009ccb18.unk0x00.z = 7.2f;
	if (pThis->unk0x18 == 1)
		g_unk0x05d5085c = 0;
	else
		g_unk0x05d5085c = 1;
	g_unk0x009ccb18.unk0x18.x = g_unk0x009ccb18.unk0x18.z = 0.0f;
	g_unk0x009ccb18.unk0x18.y = 1.0f;
	FUN_00424c9c(&camMatrix, &g_unk0x009ccb18);
	FUN_0042336a(a->unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x0073d288
int FUN_0073d288(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0044406e* node;
	struct sUnk0073c872* info;
	struct sUnk00401b8e* pActor;
	struct sUnk0073cbd3* pThis = (struct sUnk0073cbd3*) b;

	pActor = SelectedActor();
	node = pActor->unk0x5c;
	info = (struct sUnk0073c872*) node->unk0x00;
	if (pThis->unk0x18 == 2 && FUN_0073c6e2(info->unk0x18)) {
		g_unk0x05d50854 = 0;
		pThis->unk0x18 = 1;
		FUN_004232a3(g_unk0x00975e44[7].unk0x08, 120, 0.0f);
	}
	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0073d339
int FUN_0073d339(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0073cbd3* pThis = (struct sUnk0073cbd3*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x20, 0x18);
}

// FUNCTION: ISLAND2 0x0073d35e
int FUN_0073d35e(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0073cbd3* pThis = (struct sUnk0073cbd3*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x20, 0x18));
	return 1;
}

// The texts have the age of everybody, but the original begins with the one after it, the job.
static void AddAges()
{
	int i;

	for (i = 17; i < 46; i++) {
		struct sUnk00971600* lines = g_unk0x00912e40[i].unk0x08;

		// Only the Infomaniac's is spelt in another way.
		sprintf(lines[1].unk0x00, "%s01", strcmp(lines[0].unk0x00, "!IFCINFO") ? lines[0].unk0x00 : "!IFCINF");
	}
}

// FUNCTION: ISLAND2 0x0073d397
struct sUnk0041abfe* FUN_0073d397(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0073cbd3* pThis;

	if (!c) {
		pThis = (struct sUnk0073cbd3*) FUN_0041c028(sizeof(struct sUnk0073cbd3), 1, FILE_NAME, 1102);
		pThis->unk0x00.unk0x04 = &g_unk0x009131f0;
	}
	else
		pThis = (struct sUnk0073cbd3*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	pThis->unk0x1c = 0;
	g_unk0x05d5084c = FUN_00421226("_data/messages/FE/English/IFC.str");
	g_unk0x05d50844 = FUN_0086ce26(0, 0, g_unk0x05d5084c, 0);
	g_unk0x05d50844->unk0x64 = g_unk0x00912e40;
	g_unk0x05d50844->unk0x1c = -1;
	g_unk0x05d50850 = g_unk0x05d50844->unk0x6c;
	g_unk0x05d3fde0.unk0x68.unk0x00 = g_unk0x05d5084c;
	g_unk0x05d50844->unk0x64[17].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[1];
	g_unk0x05d50844->unk0x64[18].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[2];
	g_unk0x05d50844->unk0x64[19].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[3];
	g_unk0x05d50844->unk0x64[20].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[4];
	g_unk0x05d50844->unk0x64[21].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[5];
	g_unk0x05d50844->unk0x64[22].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[6];
	g_unk0x05d50844->unk0x64[23].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[7];
	g_unk0x05d50844->unk0x64[24].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[8];
	g_unk0x05d50844->unk0x64[25].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[9];
	g_unk0x05d50844->unk0x64[26].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[10];
	g_unk0x05d50844->unk0x64[27].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[11];
	g_unk0x05d50844->unk0x64[28].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[12];
	g_unk0x05d50844->unk0x64[29].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[13];
	g_unk0x05d50844->unk0x64[30].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[14];
	g_unk0x05d50844->unk0x64[31].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[15];
	g_unk0x05d50844->unk0x64[32].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[16];
	g_unk0x05d50844->unk0x64[33].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[17];
	g_unk0x05d50844->unk0x64[34].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[18];
	g_unk0x05d50844->unk0x64[35].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[19];
	g_unk0x05d50844->unk0x64[36].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[20];
	g_unk0x05d50844->unk0x64[37].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[21];
	g_unk0x05d50844->unk0x64[38].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[22];
	g_unk0x05d50844->unk0x64[39].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[23];
	g_unk0x05d50844->unk0x64[40].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[24];
	g_unk0x05d50844->unk0x64[41].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[25];
	g_unk0x05d50844->unk0x64[42].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[26];
	g_unk0x05d50844->unk0x64[43].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[27];
	g_unk0x05d50844->unk0x64[44].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[28];
	g_unk0x05d50844->unk0x64[45].unk0x08->unk0x44 = (intptr_t) &g_unk0x00975e44[29];
	if (PlatformRestores())
		AddAges();
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0073d7cb
int FUN_0073d7cb(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0073cbd3* pThis = (struct sUnk0073cbd3*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0073d7fb
int FUN_0073d7fb(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0073d7fb* pThis = (struct sUnk0073d7fb*) b;

	FUN_0042336a(a->unk0x08, 1.0f);
	return 1;
}

// FUNCTION: ISLAND2 0x0073d833
int FUN_0073d833(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0073d7fb* pThis = (struct sUnk0073d7fb*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0073d84d
int FUN_0073d84d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0073d7fb* pThis = (struct sUnk0073d7fb*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0073d889
int FUN_0073d889(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0073d7fb* pThis = (struct sUnk0073d7fb*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x0073d8ae
int FUN_0073d8ae(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0073d7fb* pThis = (struct sUnk0073d7fb*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x0073d8e7
struct sUnk0041abfe* FUN_0073d8e7(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0073d7fb* pThis;

	if (!c) {
		pThis = (struct sUnk0073d7fb*) FUN_0041c028(sizeof(struct sUnk0073d7fb), 1, FILE_NAME, 1398);
		pThis->unk0x00.unk0x04 = &g_unk0x00913208;
	}
	else
		pThis = (struct sUnk0073d7fb*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0073d961
int FUN_0073d961(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0073d7fb* pThis = (struct sUnk0073d7fb*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0073d991
int FUN_0073d991(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0073d991* pThis = (struct sUnk0073d991*) b;

	switch (pThis->unk0x18) {
	case 0:
		pThis->unk0x1c = 0.0f;
		if (g_unk0x05d50860 == 1)
			pThis->unk0x18 = 1;
		break;
	case 1:
		pThis->unk0x1c -= 5.0f;
		if (pThis->unk0x1c <= -90.0f)
			pThis->unk0x18 = 2;
		if (!g_unk0x05d50860)
			pThis->unk0x18 = 3;
		break;
	case 2:
		pThis->unk0x1c = -90.0f;
		if (!g_unk0x05d50860)
			pThis->unk0x18 = 3;
		break;
	case 3:
		pThis->unk0x1c += 5.0f;
		if (pThis->unk0x1c >= 0.0f)
			pThis->unk0x18 = 0;
		if (g_unk0x05d50860 == 1)
			pThis->unk0x18 = 1;
		break;
	}
	FUN_004221e4(&g_unk0x00975e44[30].unk0x0c, 0.0f, DEGREES(pThis->unk0x1c), 0.0f, 17.792f, 4.455f, -0.559f);
	return 1;
}

// FUNCTION: ISLAND2 0x0073daea
int FUN_0073daea(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0073d991* pThis = (struct sUnk0073d991*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0073db04
int FUN_0073db04(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0073d991* pThis = (struct sUnk0073d991*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0073db40
int FUN_0073db40(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0073d991* pThis = (struct sUnk0073d991*) a;

	*b = &pThis->unk0x18;
	return SAVED_TO(0x20, 0x18);
}

// FUNCTION: ISLAND2 0x0073db65
int FUN_0073db65(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0073d991* pThis = (struct sUnk0073d991*) a;

	memcpy(&pThis->unk0x18, b, SAVED_TO(0x20, 0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0073db9e
struct sUnk0041abfe* FUN_0073db9e(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0073d991* pThis;

	if (!c) {
		pThis = (struct sUnk0073d991*) FUN_0041c028(sizeof(struct sUnk0073d991), 1, FILE_NAME, 1683);
		pThis->unk0x00.unk0x04 = &g_unk0x00913220;
	}
	else
		pThis = (struct sUnk0073d991*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x18 = 0;
	pThis->unk0x1c = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0073dc2c
int FUN_0073dc2c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0073d991* pThis = (struct sUnk0073d991*) b;

	FUN_0041c050(b);
	return 1;
}
