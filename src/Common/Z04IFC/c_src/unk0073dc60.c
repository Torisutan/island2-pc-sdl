#include <string.h>

#include "DrawHUD.h"
#include "SDAnim.h"
#include "SGGen.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"

#include "Common/Z04IFC/c_hdrs/AGobs.h"
#include "Common/Z04IFC/c_hdrs/Map.h"
#include "Common/Z04IFC/c_hdrs/unk0073dc60.h"

// No assert names this file.

int g_unk0x05d50864;
int g_unk0x05d50868;
int g_unk0x05d5086c;
int g_unk0x05d50870;
int g_unk0x05d50874;
int g_unk0x05d50878;
int g_unk0x05d5087c;
class cUnk860c80* g_unk0x05d50880;
int g_unk0x05d50884;
int g_unk0x05d50888;
int g_unk0x05d5088c;
int g_unk0x05d50890;
int g_unk0x05d50894;
int g_unk0x05d50898;

// Loads the sounds.
// FUNCTION: ISLAND2 0x0073dc60
void FUN_0073dc60()
{
	FUN_0041dcc5();
	FUN_00417c0c(11);
	g_unk0x05d50878 = FUN_0042a180(635);
	g_unk0x05d50864 = FUN_0042a180(636);
	g_unk0x05d50898 = FUN_0042a180(637);
	g_unk0x05d5087c = FUN_0042a180(638);
	g_unk0x05d50884 = FUN_0042a180(639);
	g_unk0x05d50888 = FUN_0042a180(640);
	g_unk0x05d5088c = FUN_0042a180(641);
	g_unk0x05d50894 = FUN_0042a180(698);
	g_unk0x05d50890 = FUN_0042a180(697);
	g_unk0x05d50868 = FUN_0042a180(699);
	g_unk0x05d5086c = FUN_0042a180(700);
	g_unk0x05d50870 = FUN_0042a180(701);
	g_unk0x05d50874 = FUN_0042a180(702);
}

// FUNCTION: ISLAND2 0x0073dd65
void FUN_0073dd65()
{
	FUN_0041dcc0();
}

// Gives the actors their behaviours, the first time (1) or again (0).
// FUNCTION: ISLAND2 0x0073dd76
void FUN_0073dd76(int a)
{
	struct sUnk0073caf4 params;

	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[7]);
	FUN_0086d507(g_unk0x00975e44[7].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_0073d397, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[32]);
	FUN_0086d507(g_unk0x00975e44[32].unk0x5c, 3);
	params.unk0x00 = 7;
	strcpy(params.unk0x04, "IFCCTRL");
	FUN_0086d182(&g_unk0x00975e44[32], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[32], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[32], 1);
	FUN_0086d47c(&g_unk0x00975e44[33]);
	FUN_0086d507(g_unk0x00975e44[33].unk0x5c, 3);
	params.unk0x00 = 0;
	strcpy(params.unk0x04, "IFCHSE2");
	FUN_0086d182(&g_unk0x00975e44[33], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[33], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[33], 1);
	FUN_0086d47c(&g_unk0x00975e44[34]);
	FUN_0086d507(g_unk0x00975e44[34].unk0x5c, 3);
	params.unk0x00 = 16;
	strcpy(params.unk0x04, "IFCTRNS");
	FUN_0086d182(&g_unk0x00975e44[34], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[34], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[34], 1);
	FUN_0086d47c(&g_unk0x00975e44[35]);
	FUN_0086d507(g_unk0x00975e44[35].unk0x5c, 3);
	params.unk0x00 = 15;
	strcpy(params.unk0x04, "IFCSHP1");
	FUN_0086d182(&g_unk0x00975e44[35], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[35], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[35], 1);
	FUN_0086d47c(&g_unk0x00975e44[36]);
	FUN_0086d507(g_unk0x00975e44[36].unk0x5c, 3);
	params.unk0x00 = 6;
	strcpy(params.unk0x04, "IFCHSE3");
	FUN_0086d182(&g_unk0x00975e44[36], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[36], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[36], 1);
	FUN_0086d47c(&g_unk0x00975e44[37]);
	FUN_0086d507(g_unk0x00975e44[37].unk0x5c, 3);
	params.unk0x00 = 8;
	strcpy(params.unk0x04, "IFCSKTP");
	FUN_0086d182(&g_unk0x00975e44[37], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[37], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[37], 1);
	FUN_0086d47c(&g_unk0x00975e44[38]);
	FUN_0086d507(g_unk0x00975e44[38].unk0x5c, 3);
	params.unk0x00 = 1;
	strcpy(params.unk0x04, "IFCRADI");
	FUN_0086d182(&g_unk0x00975e44[38], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[38], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[38], 1);
	FUN_0086d47c(&g_unk0x00975e44[39]);
	FUN_0086d507(g_unk0x00975e44[39].unk0x5c, 3);
	params.unk0x00 = 5;
	strcpy(params.unk0x04, "IFCPHSE");
	FUN_0086d182(&g_unk0x00975e44[39], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[39], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[39], 1);
	FUN_0086d47c(&g_unk0x00975e44[40]);
	FUN_0086d507(g_unk0x00975e44[40].unk0x5c, 3);
	params.unk0x00 = 14;
	strcpy(params.unk0x04, "IFCPIZB");
	FUN_0086d182(&g_unk0x00975e44[40], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[40], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[40], 1);
	FUN_0086d47c(&g_unk0x00975e44[41]);
	FUN_0086d507(g_unk0x00975e44[41].unk0x5c, 3);
	params.unk0x00 = 2;
	strcpy(params.unk0x04, "IFCHSE1");
	FUN_0086d182(&g_unk0x00975e44[41], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[41], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[41], 1);
	FUN_0086d47c(&g_unk0x00975e44[42]);
	FUN_0086d507(g_unk0x00975e44[42].unk0x5c, 3);
	params.unk0x00 = 13;
	strcpy(params.unk0x04, "IFCRESQ");
	FUN_0086d182(&g_unk0x00975e44[42], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[42], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[42], 1);
	FUN_0086d47c(&g_unk0x00975e44[43]);
	FUN_0086d507(g_unk0x00975e44[43].unk0x5c, 3);
	params.unk0x00 = 9;
	strcpy(params.unk0x04, "IFCGRGE");
	FUN_0086d182(&g_unk0x00975e44[43], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[43], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[43], 1);
	FUN_0086d47c(&g_unk0x00975e44[44]);
	FUN_0086d507(g_unk0x00975e44[44].unk0x5c, 3);
	params.unk0x00 = 4;
	strcpy(params.unk0x04, "IFCHOSP");
	FUN_0086d182(&g_unk0x00975e44[44], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[44], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[44], 1);
	FUN_0086d47c(&g_unk0x00975e44[45]);
	FUN_0086d507(g_unk0x00975e44[45].unk0x5c, 3);
	params.unk0x00 = 11;
	strcpy(params.unk0x04, "IFCPOLB");
	FUN_0086d182(&g_unk0x00975e44[45], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[45], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[45], 1);
	FUN_0086d47c(&g_unk0x00975e44[46]);
	FUN_0086d507(g_unk0x00975e44[46].unk0x5c, 3);
	params.unk0x00 = 10;
	strcpy(params.unk0x04, "IFCSHP2");
	FUN_0086d182(&g_unk0x00975e44[46], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[46], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[46], 1);
	FUN_0086d47c(&g_unk0x00975e44[47]);
	FUN_0086d507(g_unk0x00975e44[47].unk0x5c, 3);
	params.unk0x00 = 3;
	strcpy(params.unk0x04, "IFCINFC");
	FUN_0086d182(&g_unk0x00975e44[47], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[47], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[47], 1);
	FUN_0086d47c(&g_unk0x00975e44[48]);
	FUN_0086d507(g_unk0x00975e44[48].unk0x5c, 3);
	params.unk0x00 = 12;
	strcpy(params.unk0x04, "IFCJAIL");
	FUN_0086d182(&g_unk0x00975e44[48], FUN_0073caf4, &params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[48], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[48], 1);
	// The original stores the address of the actor.
	FUN_004114b7(250, 47);
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[1].unk0x08, 115, 0.0f);
	g_unk0x00975e44[1].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[2].unk0x08, 115, 0.0f);
	g_unk0x00975e44[2].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[3]);
	FUN_0086d507(g_unk0x00975e44[3].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[3], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[3].unk0x08, 115, 0.0f);
	g_unk0x00975e44[3].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[4]);
	FUN_0086d507(g_unk0x00975e44[4].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[4], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[4].unk0x08, 115, 0.0f);
	g_unk0x00975e44[4].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[5]);
	FUN_0086d507(g_unk0x00975e44[5].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[5], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[5].unk0x08, 115, 0.0f);
	g_unk0x00975e44[5].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[6]);
	FUN_0086d507(g_unk0x00975e44[6].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[6], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[6].unk0x08, 115, 0.0f);
	g_unk0x00975e44[6].unk0x60 = 0;
	FUN_004232a3(g_unk0x00975e44[7].unk0x08, 58, 0.0f);
	FUN_0086d47c(&g_unk0x00975e44[8]);
	FUN_0086d507(g_unk0x00975e44[8].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[8], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[8].unk0x08, 115, 0.0f);
	g_unk0x00975e44[8].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[9]);
	FUN_0086d507(g_unk0x00975e44[9].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[9], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[9].unk0x08, 115, 0.0f);
	g_unk0x00975e44[9].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[10]);
	FUN_0086d507(g_unk0x00975e44[10].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[10], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[10].unk0x08, 115, 0.0f);
	g_unk0x00975e44[10].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[11]);
	FUN_0086d507(g_unk0x00975e44[11].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[11], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[11].unk0x08, 115, 0.0f);
	g_unk0x00975e44[11].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[12]);
	FUN_0086d507(g_unk0x00975e44[12].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[12], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[12].unk0x08, 115, 0.0f);
	g_unk0x00975e44[12].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[13]);
	FUN_0086d507(g_unk0x00975e44[13].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[13], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[13].unk0x08, 115, 0.0f);
	g_unk0x00975e44[13].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[14]);
	FUN_0086d507(g_unk0x00975e44[14].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[14], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[14].unk0x08, 115, 0.0f);
	g_unk0x00975e44[14].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[15]);
	FUN_0086d507(g_unk0x00975e44[15].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[15], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[15].unk0x08, 115, 0.0f);
	g_unk0x00975e44[15].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[16]);
	FUN_0086d507(g_unk0x00975e44[16].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[16], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[16].unk0x08, 115, 0.0f);
	g_unk0x00975e44[16].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[17]);
	FUN_0086d507(g_unk0x00975e44[17].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[17], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[17].unk0x08, 115, 0.0f);
	g_unk0x00975e44[17].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[18]);
	FUN_0086d507(g_unk0x00975e44[18].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[18], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[18].unk0x08, 115, 0.0f);
	g_unk0x00975e44[18].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[19]);
	FUN_0086d507(g_unk0x00975e44[19].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[19], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[19].unk0x08, 115, 0.0f);
	g_unk0x00975e44[19].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[20]);
	FUN_0086d507(g_unk0x00975e44[20].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[20], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[20].unk0x08, 115, 0.0f);
	g_unk0x00975e44[20].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[21]);
	FUN_0086d507(g_unk0x00975e44[21].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[21], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[21].unk0x08, 115, 0.0f);
	g_unk0x00975e44[21].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[22]);
	FUN_0086d507(g_unk0x00975e44[22].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[22], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[22].unk0x08, 115, 0.0f);
	g_unk0x00975e44[22].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[23]);
	FUN_0086d507(g_unk0x00975e44[23].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[23], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[23].unk0x08, 115, 0.0f);
	g_unk0x00975e44[23].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[24]);
	FUN_0086d507(g_unk0x00975e44[24].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[24], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[24].unk0x08, 115, 0.0f);
	g_unk0x00975e44[24].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[25]);
	FUN_0086d507(g_unk0x00975e44[25].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[25], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[25].unk0x08, 115, 0.0f);
	g_unk0x00975e44[25].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[26]);
	FUN_0086d507(g_unk0x00975e44[26].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[26], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[26].unk0x08, 115, 0.0f);
	g_unk0x00975e44[26].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[27]);
	FUN_0086d507(g_unk0x00975e44[27].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[27], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[27].unk0x08, 115, 0.0f);
	g_unk0x00975e44[27].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[28]);
	FUN_0086d507(g_unk0x00975e44[28].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[28], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[28].unk0x08, 115, 0.0f);
	g_unk0x00975e44[28].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[29]);
	FUN_0086d507(g_unk0x00975e44[29].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[29], FUN_0073d8e7, 0, 0, 2, 1, 1);
	FUN_004232a3(g_unk0x00975e44[29].unk0x08, 115, 0.0f);
	g_unk0x00975e44[29].unk0x60 = 0;
	FUN_0086d47c(&g_unk0x00975e44[30]);
	FUN_0086d182(&g_unk0x00975e44[30], FUN_0073db9e, 0, 0, 2, 1, 1);
	g_unk0x009ccb08 = &g_unk0x00975e44[7].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	g_unk0x05d3fde0.unk0x42c.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x45c.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x3a8.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x68.unk0xcc = 0;
	g_unk0x05d3fde0.unk0x68.unk0x04[0] = '\0';
}

// FUNCTION: ISLAND2 0x0073f5c3
void FUN_0073f5c3()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x0073f5d4
void FUN_0073f5d4()
{
	FUN_0073dc60();
	FUN_0074d3e9();
	FUN_004298a0("z04IFC");
	g_unk0x05d50880 = FUN_00429eb0("menu");
	FUN_0073dd76(1);
}

// FUNCTION: ISLAND2 0x0073f613
void FUN_0073f613()
{
	FUN_0073f650();
	FUN_0073dd76(0);
}

// FUNCTION: ISLAND2 0x0073f62e
void FUN_0073f62e()
{
	FUN_0073f5c3();
	FUN_0086cef0();
	FUN_0073dd65();
}
