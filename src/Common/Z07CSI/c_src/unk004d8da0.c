// No assert names this file.

#include <math.h>
#include <string.h>

#include "Collision.h"
#include "Common/Z02LGI/c_hdrs/MeetPepp.h"
#include "Common/Z02LGI/c_hdrs/SeaAmin.h"
#include "Common/Z02LGI/c_hdrs/StartCSM.h"
#include "Common/Z07CSI/c_hdrs/AGobs.h"
#include "Common/Z07CSI/c_hdrs/Control.h"
#include "Common/Z07CSI/c_hdrs/CSIFSM.h"
#include "Common/Z07CSI/c_hdrs/Horse.h"
#include "Common/Z07CSI/c_hdrs/Rattus.h"
#include "Common/Z07CSI/c_hdrs/unk004d8da0.h"
#include "Common/Z07CSI/c_hdrs/unk004dbb00.h"
#include "Common/Z07CSI/c_hdrs/unk004e0510.h"
#include "Common/Z07CSI/c_hdrs/unk004e06e0.h"
#include "Common/Z07CSI/c_hdrs/unk004e09c0.h"
#include "Common/Z07CSI/c_hdrs/unk004e0dd0.h"
#include "Common/Z07CSI/c_hdrs/unk004e0ff0.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "hOLO.h"
#include "Load.h"
#include "Manager.h"
#include "Pizza.h"
#include "SDAnim.h"
#include "seabed.h"
#include "SGBoat.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "sgswim.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "unk00411490.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00878340.h"

// The data of the behaviour that is made next.
#define DATA(type) ((struct type*) params)

class cUnk860c80* g_unk0x05d4a3e4;
int g_unk0x05d4a3e8;
int g_unk0x05d4a3ec;
int g_unk0x05d4a3f0;
int g_unk0x05d4a3f4;
int g_unk0x05d4a3fc;
int g_unk0x05d4a400;
int g_unk0x05d4a404;
int g_unk0x05d4a408;
int g_unk0x05d4a40c;
int g_unk0x05d4a410;
int g_unk0x05d4a414;
int g_unk0x05d4a418;
int g_unk0x05d4a41c;
int g_unk0x05d4a420;
int g_unk0x05d4a424;
int g_unk0x05d4a428;
int g_unk0x05d4a42c;
int g_unk0x05d4a430;
int g_unk0x05d4a434;
int g_unk0x05d4a438;
int g_unk0x05d4a43c;
int g_unk0x05d4a440;
int g_unk0x05d4a444;
int g_unk0x05d4a448;
int g_unk0x05d4a44c;
int g_unk0x05d4a450;
int g_unk0x05d4a454;
int g_unk0x05d4a458;
int g_unk0x05d4a45c[14];
int g_unk0x05d4a498;
char g_unk0x05d4a49c[8];

// FUNCTION: ISLAND2 0x004d8da0
void FUN_004d8da0()
{
	FUN_0041dcc5();
	g_unk0x05d4a448 = FUN_00429fb0(627);
	g_unk0x05d4a444 = FUN_00429fb0(628);
	g_unk0x05d4a44c = FUN_00429fb0(629);
	g_unk0x05d4a40c = FUN_0042a180(667);
	g_unk0x05d4a434 = FUN_0042a180(647);
	g_unk0x05d4a438 = FUN_0042a180(649);
	g_unk0x05d4a3f0 = FUN_00429fb0(669);
	g_unk0x05d4a440 = FUN_0042a180(631);
	g_unk0x05d4a43c = FUN_0042a180(668);
	g_unk0x05d4a498 = FUN_00429fb0(632);
	g_unk0x05d4a400 = FUN_0042a180(633);
	g_unk0x05d4a408 = FUN_00429fb0(630);
	g_unk0x05d4a418 = FUN_00429fb0(716);
	g_unk0x05d4a41c = FUN_00429fb0(717);
	g_unk0x05d4a420 = FUN_00429fb0(718);
	g_unk0x05d4a424 = FUN_00429fb0(719);
	g_unk0x05d4a3e8 = FUN_00429fb0(738);
	g_unk0x05d4a3ec = FUN_00429fb0(738);
	g_unk0x05d4a3fc = FUN_00429fb0(869);
	g_unk0x05d4a404 = FUN_00429fb0(870);
	g_unk0x05d4a450 = FUN_00429fb0(871);
	g_unk0x05d4a42c = FUN_00429fb0(874);
	g_unk0x05d4a3f4 = FUN_00429fb0(873);
	g_unk0x05d4a428 = FUN_00429fb0(875);
	g_unk0x05d4a410 = FUN_00429fb0(876);
	g_unk0x05d4a454 = FUN_00429fb0(872);
	g_unk0x05d4a430 = FUN_00429fb0(889);
	g_unk0x05d4a414 = FUN_00429fb0(752);
	g_unk0x05d4a458 = FUN_00429fb0(890);
	g_unk0x05d4a45c[0] = g_unk0x05d4a3fc;
	g_unk0x05d4a45c[1] = g_unk0x05d4a404;
	g_unk0x05d4a45c[2] = g_unk0x05d4a450;
	g_unk0x05d4a45c[3] = g_unk0x05d4a42c;
	g_unk0x05d4a45c[4] = g_unk0x05d4a3f4;
	g_unk0x05d4a45c[5] = g_unk0x05d4a428;
	g_unk0x05d4a45c[6] = g_unk0x05d4a410;
	g_unk0x05d4a45c[7] = g_unk0x05d4a3f0;
	g_unk0x05d4a45c[8] = g_unk0x05d4a498;
	g_unk0x05d4a45c[9] = g_unk0x05d4a408;
	g_unk0x05d4a45c[10] = g_unk0x05d4a454;
	g_unk0x05d4a45c[11] = g_unk0x05d4a430;
	g_unk0x05d4a45c[12] = g_unk0x05d4a414;
	g_unk0x05d4a45c[13] = g_unk0x05d4a458;
}

// FUNCTION: ISLAND2 0x004d9059
void FUN_004d9059()
{
	FUN_0041dcc0();
}

// FUNCTION: ISLAND2 0x004d906a
void FUN_004d906a(void* a)
{
	unsigned int i;
	int flag;

	flag = 1;
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (g_unk0x00975e44[i].unk0x00[0] == 'G' && g_unk0x00975e44[i].unk0x00[1] == 'O' && g_unk0x00975e44[i].unk0x00[2] == 'B') {
			FUN_0086d47c(&g_unk0x00975e44[i]);
			FUN_0086d182(&g_unk0x00975e44[i], FUN_004dc5ab, 0, 0, 188, flag, 0);
			flag <<= 1;
		}
	}
}

// FUNCTION: ISLAND2 0x004d9140
void FUN_004d9140()
{
	struct Vector3 pos;
	unsigned int i;

	FUN_0042b130(FUN_00426100(g_unk0x00975e44[3].unk0x04, 0), 8, 1, 8);
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		g_unk0x00975e44[i].unk0x50 = -g_unk0x00975e44[i].unk0x50;
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "TREE", 4))
			FUN_00429850(&g_unk0x00975e44[i], 2.0f, 14.0f);
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "OAKS", 4))
			FUN_00429850(&g_unk0x00975e44[i], 1.6f, 16.0f);
		if (!strncmp(g_unk0x00975e44[i].unk0x00, "FLOW", 4))
			g_unk0x00975e44[i].unk0x60 |= 0x10;
	}
	FUN_004297b0(&g_unk0x00975e44[71], &pos);
	pos.y += 2.0f;
	FUN_00429720(&g_unk0x00975e44[71], pos.x, pos.y, pos.z);
	FUN_004297b0(&g_unk0x00975e44[86], &pos);
	pos.y += 2.0f;
	FUN_00429720(&g_unk0x00975e44[86], pos.x, pos.y, pos.z);
	FUN_00429780(&g_unk0x00975e44[87]);
	FUN_00429780(&g_unk0x00975e44[183]);
	FUN_00429780(&g_unk0x00975e44[182]);
	FUN_00429780(&g_unk0x00975e44[77]);
	FUN_00429780(&g_unk0x00975e44[85]);
	FUN_00429780(&g_unk0x00975e44[88]);
	g_unk0x00975e44[6].unk0x60 |= 0x10;
	g_unk0x00975e44[4].unk0x60 |= 0x10;
}

// FUNCTION: ISLAND2 0x004d93d7
void FUN_004d93d7(int a)
{
	float amount1;
	float amount2;
	struct Vector3 dir;
	struct Vector3 vAhead;
	struct Vector3 spot;
	float bearing;
	int i;
	struct sUnk00401b8e* vehicle;
	char params[92];
	unsigned int number;
	int state;
	int loop;
	int count;
	int value;
	int level;

	FUN_00429580(&g_unk0x00975e44[3]);
	FUN_00429d30(4.0f, 100.0f, 800.0f, 500.0f, 0xff9966, 1);
	g_unk0x05de1ca0 = 0.0f;
	g_unk0x05de1e80 = NULL;
	FUN_0087b769(0, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(1, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(2, 113, 121, 130, 129, 0.032f);
	FUN_0087b769(3, 113, 121, 130, 129, 0.032f);
	FUN_004d9140();
	FUN_004b8b05(1, &g_unk0x00975e44[87], &g_unk0x00975e44[183], &g_unk0x00975e44[182]);
	vehicle = FUN_004b8b40(1, 1);
	FUN_0086d406(a);
	g_unk0x05de1ea4[0] = 111;
	g_unk0x05de1ec0[0] = 114;
	g_unk0x05de1eb4[0] = 1;
	g_unk0x05de1eb9 = 1;
	for (i = 0; i < g_unk0x05de1eb9; i++)
		g_unk0x05de1ecc[i] = 0;
	FUN_004e0ff0();
	FUN_004dbb00();
	FUN_004d906a(params);
	FUN_004232a3(g_unk0x00975e44[7].unk0x08, 27, 0.0f);
	g_unk0x009749b8 = 27;
	FUN_00884370(1, "_Data\\z07CSI\\Waypoints\\W_PATH");
	FUN_00884370(2, "_Data\\z07CSI\\Waypoints\\W_CSM");
	loop = -1;
	level = FUN_00411495(88);
	FUN_004dacf0(&state, &loop, level);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 134);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_00457172, 0, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[150]);
	FUN_0086d507(g_unk0x00975e44[150].unk0x5c, 14);
	*(struct sUnk00401b8e**) params = &g_unk0x00975e44[2];
	FUN_0086d182(&g_unk0x00975e44[150], FUN_00879a26, params, 0, 94, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[1]);
	FUN_0086d507(g_unk0x00975e44[1].unk0x5c, 14);
	FUN_0086d182(&g_unk0x00975e44[1], FUN_0086e444, 0, 0, 94, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[151]);
	FUN_0086d507(g_unk0x00975e44[151].unk0x5c, 131);
	FUN_0086d182(&g_unk0x00975e44[151], FUN_0086dfb5, 0, 0, 2, 1, 1);
	g_unk0x00975e44[45].unk0x60 &= ~2;
	if (level < 18)
		FUN_004e0e26((struct sUnk004b882c*) params);
	else if (level < 23)
		FUN_004e0a79((struct sUnk004b882c*) params);
	else if (level < 26)
		FUN_004e075e((struct sUnk004b882c*) params);
	else
		FUN_004e0566((struct sUnk004b882c*) params);
	g_unk0x05de1e7c = 68;
	FUN_0086d47c(&g_unk0x00975e44[7]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[7].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_004e0429, 0, count++, 94, 0, 0);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_00873d10, 0, count++, 94, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_00879743, 0, count++, 94, 2, 2);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_00878c2c, 0, count++, 94, 4, 4);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_00878ee2, 0, count++, 94, 8, 8);
	FUN_0086d182(&g_unk0x00975e44[7], FUN_004df5d5, 0, count++, 94, 16, 16);
	FUN_0086d47c(&g_unk0x00975e44[46]);
	FUN_0086d182(&g_unk0x00975e44[46], FUN_004df5d5, 0, 0, 94, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[48]);
	FUN_0086d507(g_unk0x00975e44[7].unk0x5c, 19);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[48].unk0x5c, 6);
	memset(params, 0, sizeof(struct sUnk0087d84eB));
	DATA(sUnk0087d84eB)->unk0x04 = 2.0f;
	DATA(sUnk0087d84eB)->unk0x08 = 40.0f;
	DATA(sUnk0087d84eB)->unk0x0c = 1;
	DATA(sUnk0087d84eB)->unk0x10 = 120;
	DATA(sUnk0087d84eB)->unk0x14 = 72;
	DATA(sUnk0087d84eB)->unk0x18 = 136;
	DATA(sUnk0087d84eB)->unk0x1c = 'A';
	DATA(sUnk0087d84eB)->unk0x1e = 'C';
	DATA(sUnk0087d84eB)->unk0x20 = -1;
	DATA(sUnk0087d84eB)->unk0x24 = 0.25f;
	FUN_0086d182(&g_unk0x00975e44[48], FUN_0087d84e, params, count++, 2, 1, 0);
	FUN_0086d182(&g_unk0x00975e44[48], FUN_004df028, 0, count++, 274, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[51]);
	DATA(sUnk004df7f8)->unk0x00 = 21;
	DATA(sUnk004df7f8)->unk0x04 = 25;
	FUN_0086d182(&g_unk0x00975e44[51], FUN_004df7f8, params, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[52]);
	DATA(sUnk004df7f8)->unk0x00 = 21;
	DATA(sUnk004df7f8)->unk0x04 = 25;
	FUN_0086d182(&g_unk0x00975e44[52], FUN_004df7f8, params, 0, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[53]);
	DATA(sUnk004df7f8)->unk0x00 = 22;
	DATA(sUnk004df7f8)->unk0x04 = 24;
	FUN_0086d182(&g_unk0x00975e44[53], FUN_004df7f8, params, 0, 2, 1, 1);
	g_unk0x00975e44[56].unk0x60 &= ~2;
	if (level > 20) {
		g_unk0x00975e44[48].unk0x60 |= 2;
		FUN_004232a3(g_unk0x00975e44[7].unk0x08, 184, 0.0f);
		FUN_004232a3(g_unk0x00975e44[48].unk0x08, 2, 0.0f);
		FUN_004232a3(g_unk0x00975e44[46].unk0x08, 184, 0.0f);
		FUN_004232a3(g_unk0x00975e44[52].unk0x08, 2, 0.0f);
		FUN_004232a3(g_unk0x00975e44[51].unk0x08, 2, 0.0f);
		g_unk0x00975e44[52].unk0x60 |= 2;
	}
	else {
		g_unk0x00975e44[48].unk0x60 &= ~2;
		g_unk0x00975e44[51].unk0x60 &= ~2;
		g_unk0x00975e44[52].unk0x60 &= ~2;
		g_unk0x00975e44[53].unk0x60 &= ~2;
	}
	if (level >= 22 && level <= 24) {
		g_unk0x00975e44[46].unk0x60 |= 2;
		g_unk0x00975e44[51].unk0x60 |= 2;
		g_unk0x00975e44[52].unk0x60 &= ~2;
		g_unk0x00975e44[53].unk0x60 |= 2;
		FUN_004232a3(g_unk0x00975e44[52].unk0x08, 2, 0.0f);
		FUN_004232a3(g_unk0x00975e44[51].unk0x08, 2, 0.0f);
	}
	else {
		g_unk0x00975e44[51].unk0x60 &= ~2;
		g_unk0x00975e44[53].unk0x60 &= ~2;
		g_unk0x00975e44[46].unk0x60 &= ~2;
	}
	value = FUN_00411495(163);
	if (value == 2 || value == 31 || value == 32 || value == 33 || !value) {
		FUN_004232a3(g_unk0x00975e44[7].unk0x08, 67, 0.0f);
		FUN_004114b7(94, 8);
		COPY_VECTOR(spot, g_unk0x00975e44[165].unk0x0c);
		FUN_004478a9(1, 90, &g_unk0x00975e44[48].unk0x0c.position);
		FUN_004478a9(1, 90, &g_unk0x00975e44[46].unk0x0c.position);
		vAhead.x = g_unk0x00975e44[3].unk0x0c.x - spot.x;
		vAhead.y = g_unk0x00975e44[3].unk0x0c.y - spot.y;
		vAhead.z = g_unk0x00975e44[3].unk0x0c.z - spot.z;
		bearing = (float) atan2(vAhead.x, vAhead.z);
		if (bearing < -PI)
			bearing += 2 * PI;
		else if (bearing > PI)
			bearing -= 2 * PI;
		vehicle->unk0x50 = bearing;
		FUN_00421f40(&vehicle->unk0x0c, 0.0f, bearing, 0.0f);
		COPY_ROW(vAhead, vehicle->unk0x0c, 2);
		vAhead.x *= 48.0f;
		vAhead.y *= 48.0f;
		vAhead.z *= 48.0f;
		spot.x += vAhead.x;
		spot.y += vAhead.y;
		spot.z += vAhead.z;
		COPY_VECTOR(vehicle->unk0x0c, spot);
		FUN_004114b7(130, 1);
		g_unk0x00975e44[7].unk0x0c = vehicle->unk0x0c;
		g_unk0x05de1e80 = vehicle;
		if (g_unk0x05de1e80 == &g_unk0x00975e44[182])
			FUN_004232a3(g_unk0x00975e44[7].unk0x08, 110, 0.0f);
		else if (g_unk0x05de1e80 == &g_unk0x00975e44[183])
			FUN_004232a3(g_unk0x00975e44[7].unk0x08, 111, 0.0f);
		else
			FUN_004232a3(g_unk0x00975e44[7].unk0x08, 76, 0.0f);
	}
	else {
		FUN_004114b7(94, 1);
		FUN_004114b7(130, 0);
		FUN_004114b7(274, 0);
		g_unk0x05de1e80 = NULL;
		FUN_004478a9(1, 111, &vehicle->unk0x0c.position);
		FUN_004232a3(g_unk0x00975e44[7].unk0x08, 27, 0.0f);
		if (value == 8) {
			g_unk0x00975e44[46].unk0x60 |= 2;
			FUN_004114b7(94, 16);
			FUN_004114b7(274, 1);
			g_unk0x05de1e80 = &g_unk0x00975e44[48];
			if (level > 23) {
				FUN_004478a9(1, 6, &g_unk0x00975e44[48].unk0x0c.position);
				FUN_004478a9(1, 6, &g_unk0x00975e44[46].unk0x0c.position);
				g_unk0x00975e44[7].unk0x0c = g_unk0x00975e44[48].unk0x0c;
				*(struct Vector3*) &g_unk0x00975e44[7].unk0x4c = *(struct Vector3*) &g_unk0x00975e44[48].unk0x4c;
				g_unk0x00975e44[46].unk0x0c = g_unk0x00975e44[48].unk0x0c;
				*(struct Vector3*) &g_unk0x00975e44[46].unk0x4c = *(struct Vector3*) &g_unk0x00975e44[48].unk0x4c;
			}
			else {
				FUN_004478a9(1, 34, &g_unk0x00975e44[7].unk0x0c.position);
				FUN_004478a9(1, 34, &g_unk0x00975e44[48].unk0x0c.position);
				FUN_004478a9(1, 34, &g_unk0x00975e44[46].unk0x0c.position);
			}
		}
		else if (value == 7) {
			if (level > 18)
				FUN_004478a9(1, 94, &g_unk0x00975e44[7].unk0x0c.position);
			else
				FUN_004478a9(1, 90, &g_unk0x00975e44[7].unk0x0c.position);
		}
		else if (value == 9) {
			if (level < 26)
				FUN_004478a9(1, 94, &g_unk0x00975e44[7].unk0x0c.position);
			else
				FUN_004478a9(1, 80, &g_unk0x00975e44[7].unk0x0c.position);
		}
		else
			FUN_004478a9(1, 114, &g_unk0x00975e44[7].unk0x0c.position);
		COPY_ROW(dir, g_unk0x00975e44[7].unk0x0c, 2);
		dir.x *= 4.0f;
		dir.y *= 4.0f;
		dir.z *= 4.0f;
		g_unk0x00975e44[7].unk0x0c.x += dir.x;
		g_unk0x00975e44[7].unk0x0c.y += dir.y;
		g_unk0x00975e44[7].unk0x0c.z += dir.z;
	}
	if (level == 22) {
		g_unk0x00975e44[24].unk0x60 |= 2;
		FUN_004478a9(1, 150, &g_unk0x00975e44[24].unk0x0c.position);
		g_unk0x00975e44[24].unk0x50 = DEGREES(90);
		FUN_004220a1(&g_unk0x00975e44[24].unk0x0c, g_unk0x00975e44[24].unk0x4c, g_unk0x00975e44[24].unk0x50, g_unk0x00975e44[24].unk0x54);
		FUN_004232a3(g_unk0x00975e44[24].unk0x08, 184, 0.0f);
		g_unk0x00975e44[50].unk0x60 |= 2;
		FUN_004232a3(g_unk0x00975e44[50].unk0x08, 2, 0.0f);
		FUN_004478a9(1, 150, &g_unk0x00975e44[50].unk0x0c.position);
		FUN_004220a1(&g_unk0x00975e44[50].unk0x0c, g_unk0x00975e44[24].unk0x4c, g_unk0x00975e44[24].unk0x50, g_unk0x00975e44[24].unk0x54);
	}
	FUN_0086d47c(vehicle);
	FUN_0086d507(vehicle->unk0x5c, 35);
	memset(params, 0, sizeof(params));
	amount1 = 2.0f;
	amount2 = -1.0f;
	FUN_00425b80(g_unk0x00975e44[201].unk0x04, 30, &amount1, &amount2);
	FUN_0042b150(&g_unk0x00975e44[201], 255, 5);
	amount1 = 1.0f;
	FUN_00425b80(g_unk0x00975e44[0].unk0x04, 30, &amount1, &amount2);
	FUN_0042b150(&g_unk0x00975e44[0], 255, 5);
	FUN_00425b80(g_unk0x00975e44[200].unk0x04, 30, &amount1, &amount2);
	FUN_0042b150(&g_unk0x00975e44[200], 255, 5);
	FUN_00425b80(g_unk0x00975e44[207].unk0x04, 30, &amount1, &amount2);
	FUN_0042b150(&g_unk0x00975e44[207], 255, 5);
	DATA(sUnk0087b32c)->unk0x00 = 0;
	DATA(sUnk0087b32c)->unk0x08 = &g_unk0x00975e44[201];
	DATA(sUnk0087b32c)->unk0x0c = &g_unk0x00975e44[200];
	DATA(sUnk0087b32c)->unk0x10 = &g_unk0x00975e44[207];
	if (vehicle == &g_unk0x00975e44[182])
		DATA(sUnk0087b32c)->unk0x04 = &g_unk0x00975e44[198];
	else if (vehicle == &g_unk0x00975e44[183])
		DATA(sUnk0087b32c)->unk0x04 = &g_unk0x00975e44[199];
	else
		DATA(sUnk0087b32c)->unk0x04 = &g_unk0x00975e44[197];
	FUN_0086d182(vehicle, FUN_0087b32c, params, 0, 130, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[165]);
	FUN_0086d507(g_unk0x00975e44[165].unk0x5c, 38);
	memset(params, 0, sizeof(struct sUnk004b90cc));
	DATA(sUnk004b90cc)->unk0x00.x = 21.0f;
	DATA(sUnk004b90cc)->unk0x00.y = 21.0f;
	DATA(sUnk004b90cc)->unk0x00.z = 21.0f;
	DATA(sUnk004b90cc)->unk0x1a = 1;
	DATA(sUnk004b90cc)->unk0x14 = 1;
	if (level < 6)
		DATA(sUnk004b90cc)->unk0x18 = 2;
	else if (level < 26)
		DATA(sUnk004b90cc)->unk0x18 = 31;
	else if (level < 52)
		DATA(sUnk004b90cc)->unk0x18 = 32;
	else if (level < 61)
		DATA(sUnk004b90cc)->unk0x18 = 33;
	else
		DATA(sUnk004b90cc)->unk0x18 = 2;
	FUN_0086d182(&g_unk0x00975e44[165], FUN_004b90cc, params, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[165], 255, 2);
	FUN_0086d47c(&g_unk0x00975e44[69]);
	FUN_0086d507(g_unk0x00975e44[69].unk0x5c, 38);
	FUN_0086d182(&g_unk0x00975e44[69], FUN_004db9f4, 0, 0, 2, 1, 1);
	FUN_0086d182(&g_unk0x00975e44[69], FUN_0087e961, 0, 1, 98, 0, 0);
	memset(params, 0, sizeof(struct sUnk0087d84eB));
	DATA(sUnk0087d84eB)->unk0x04 = 2.0f;
	DATA(sUnk0087d84eB)->unk0x08 = 4.0f;
	DATA(sUnk0087d84eB)->unk0x0c = 1;
	DATA(sUnk0087d84eB)->unk0x10 = 115;
	DATA(sUnk0087d84eB)->unk0x14 = -2;
	DATA(sUnk0087d84eB)->unk0x18 = 136;
	DATA(sUnk0087d84eB)->unk0x1c = 'A';
	DATA(sUnk0087d84eB)->unk0x1e = 'C';
	DATA(sUnk0087d84eB)->unk0x20 = -1;
	DATA(sUnk0087d84eB)->unk0x24 = 0.0f;
	FUN_0086d182(&g_unk0x00975e44[69], FUN_0087d84e, params, 2, 98, 0, 1);
	for (number = 0; number < (unsigned int) g_unk0x00975e40; number++) {
		if (g_unk0x00975e44[number].unk0x00[0] == 'R' && g_unk0x00975e44[number].unk0x00[1] == 'A' && g_unk0x00975e44[number].unk0x00[2] == 'T') {
			FUN_0086d47c(&g_unk0x00975e44[number]);
			FUN_0086d507(g_unk0x00975e44[number].unk0x5c, 134);
			FUN_0086d182(&g_unk0x00975e44[number], FUN_004dc27a, 0, 0, 2, 1, 1);
		}
		else if (g_unk0x00975e44[number].unk0x00[1] == 'L' && g_unk0x00975e44[number].unk0x00[2] == 'F' && g_unk0x00975e44[number].unk0x00[3] == 'G') {
			FUN_0086d47c(&g_unk0x00975e44[number]);
			FUN_0086d507(g_unk0x00975e44[number].unk0x5c, 134);
			memset(params, 0, sizeof(struct sUnk004cb3f9Data));
			DATA(sUnk004cb3f9Data)->unk0x00 = 1;
			DATA(sUnk004cb3f9Data)->unk0x04 = -1;
			DATA(sUnk004cb3f9Data)->unk0x08 = 0;
			FUN_0086d182(&g_unk0x00975e44[number], FUN_004cb3f9, params, 0, 2, 1, 1);
		}
		else if (g_unk0x00975e44[number].unk0x00[0] == 'B' && g_unk0x00975e44[number].unk0x00[1] == 'F' && g_unk0x00975e44[number].unk0x00[2] == 'G') {
			FUN_0086d47c(&g_unk0x00975e44[number]);
			FUN_0086d507(g_unk0x00975e44[number].unk0x5c, 134);
			memset(params, 0, sizeof(struct sUnk004cb3f9Data));
			DATA(sUnk004cb3f9Data)->unk0x00 = 1;
			DATA(sUnk004cb3f9Data)->unk0x04 = -1;
			DATA(sUnk004cb3f9Data)->unk0x08 = 0;
			FUN_0086d182(&g_unk0x00975e44[number], FUN_004cb3f9, params, 0, 2, 1, 1);
		}
	}
	FUN_004114b7(146, 1);
	FUN_0086d47c(&g_unk0x00975e44[67]);
	FUN_0086d507(g_unk0x00975e44[67].unk0x5c, 131);
	memset(params, 0, sizeof(struct sUnk008763db));
	FUN_0086d182(&g_unk0x00975e44[67], FUN_008763db, params, 0, 146, 0, 0);
	memset(params, 0, sizeof(struct sUnk004cb3f9Data));
	DATA(sUnk004cb3f9Data)->unk0x00 = 2;
	DATA(sUnk004cb3f9Data)->unk0x04 = -1;
	DATA(sUnk004cb3f9Data)->unk0x08 = 0;
	FUN_0086d182(&g_unk0x00975e44[67], FUN_004cb3f9, params, 1, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[70]);
	FUN_0086d507(g_unk0x00975e44[70].unk0x5c, 134);
	memset(params, 0, sizeof(struct sUnk004cb3f9Data));
	DATA(sUnk004cb3f9Data)->unk0x00 = 2;
	DATA(sUnk004cb3f9Data)->unk0x04 = -1;
	DATA(sUnk004cb3f9Data)->unk0x08 = 0;
	FUN_0086d182(&g_unk0x00975e44[70], FUN_004cb3f9, params, 0, 2, 1, 1);
	g_unk0x009ccb08 = &g_unk0x00975e44[7].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	g_unk0x05de1da4 = -10.0f;
}

// FUNCTION: ISLAND2 0x004dac3b
void FUN_004dac3b()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x004dac4c
void FUN_004dac4c()
{
	FUN_004298a0("Z07CSI");
	FUN_0042c9a0("Z07CSI");
	g_unk0x05d4a3e4 = FUN_00429eb0("Z07CSI");
	FUN_00429e30("Castle", g_unk0x05d4a49c);
	FUN_0050127b();
	FUN_004d93d7(1);
}

// FUNCTION: ISLAND2 0x004daca5
void FUN_004daca5()
{
	FUN_004e1670();
	FUN_004d93d7(0);
}

// FUNCTION: ISLAND2 0x004dacc0
void FUN_004dacc0()
{
	FUN_004dac3b();
	FUN_0086cef0();
	FUN_004dbd0f();
	FUN_0087b736();
	FUN_0087dca6();
	FUN_00429ea0();
}
