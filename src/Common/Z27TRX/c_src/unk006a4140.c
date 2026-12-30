#include "Collision.h"
#include "Common/Z27TRX/c_hdrs/AGobs.h"
#include "Common/Z27TRX/c_hdrs/anim.h"
#include "Common/Z27TRX/c_hdrs/boulder.h"
#include "Common/Z27TRX/c_hdrs/bronty.h"
#include "Common/Z27TRX/c_hdrs/egg.h"
#include "Common/Z27TRX/c_hdrs/fly.h"
#include "Common/Z27TRX/c_hdrs/GameLoop.h"
#include "Common/Z27TRX/c_hdrs/gate.h"
#include "Common/Z27TRX/c_hdrs/logs.h"
#include "Common/Z27TRX/c_hdrs/trex.h"
#include "Common/Z27TRX/c_hdrs/unk006a4140.h"
#include "Common/Z27TRX/c_hdrs/volcano.h"
#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Material2.h"
#include "notset.h"
#include "SDText.h"
#include "SGGen.h"
#include "unk0040a640.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041dcc0.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"

int g_unk0x008fde78 = NOT_SET;
int g_unk0x008fde7c = NOT_SET;
int g_unk0x008fde80 = NOT_SET;
int g_unk0x008fde84 = NOT_SET;
int g_unk0x05d4e0a0;
int g_unk0x05d4e0a4;
struct sUnk006a5e0e g_unk0x05d4e0a8;
int g_unk0x05d4e0ac;
int g_unk0x05d4e0b0;
int g_unk0x05d4e0b4[2];
int g_unk0x05d4e0bc;
struct sUnk006a8ea5 g_unk0x05d4e0c0;
class cUnk860c80* g_unk0x05d4e0c8;
int g_unk0x05d4e0cc;
int g_unk0x05d4e0d0;
struct sUnk00421226* g_unk0x05d4e0d4;
int g_unk0x05d4e0d8[2];
int g_unk0x05d4e0e0;
int g_unk0x05d4e0e4;
int g_unk0x05d4e0e8;
int g_unk0x05d4e0ec;
int g_unk0x05d4e0f0;
int g_unk0x05d4e0f4;
int g_unk0x05d4e0f8;
int g_unk0x05d4e0fc;
int g_unk0x05d4e100;
struct sUnk006a60f5 g_unk0x05d4e104;
struct sUnk006a6268 g_unk0x05d4e108;
int g_unk0x05d4e10c;
int g_unk0x05d4e11c;
int g_unk0x05d4e120;
int g_unk0x05d4e124;
int g_unk0x05d4e128;
int g_unk0x05d4e12c;
struct sUnk00401b8e* g_unk0x05d4e130;
int g_unk0x05d4e134[2];
int g_unk0x05d4e13c;
int g_unk0x05d4e140;
int g_unk0x05d4e144;
int g_unk0x05d4e148;
int g_unk0x05d4e14c;
int g_unk0x05d4e150[2];
int g_unk0x05d4e158;
int g_unk0x05d4e15c;
int g_unk0x05d4e160;
int g_unk0x05d4e164;
int g_unk0x05d4e168;
int g_unk0x05d4e16c;
struct sUnk006a5466 g_unk0x05d4e170;
struct sUnk006a655b g_unk0x05d4e180;
int g_unk0x05d4e184;
int g_unk0x05d4e188;
int g_unk0x05d4e18c;
int g_unk0x05d4e190;
int g_unk0x05d4e194;
int g_unk0x05d4e198;
int g_unk0x05d4e19c;
int g_unk0x05d4e1a8;
char g_unk0x05d4e1ac[4];
char g_unk0x05d4e1b0[4];

// FUNCTION: ISLAND2 0x006a4140
void FUN_006a4140()
{
	FUN_0041dcc5();
	FUN_00417c0c(61);
	g_unk0x05d4e13c = FUN_0042a180(518);
	g_unk0x05d4e140 = FUN_0042a180(519);
	g_unk0x05d4e144 = FUN_0042a180(520);
	g_unk0x05d4e148 = FUN_0042a180(521);
	g_unk0x05d4e184 = FUN_0042a180(540);
	g_unk0x05d4e188 = FUN_0042a180(541);
	g_unk0x05d4e18c = FUN_0042a180(542);
	g_unk0x05d4e190 = FUN_0042a180(543);
	g_unk0x05d4e120 = FUN_0042a180(544);
	g_unk0x05d4e124 = FUN_0042a180(545);
	g_unk0x05d4e128 = FUN_0042a180(546);
	g_unk0x05d4e12c = FUN_0042a180(547);
	g_unk0x05d4e134[0] = FUN_0042a180(522);
	g_unk0x05d4e134[1] = FUN_0042a180(523);
	g_unk0x05d4e0b4[0] = FUN_0042a180(524);
	g_unk0x05d4e0b4[1] = FUN_0042a180(525);
	g_unk0x05d4e11c = FUN_0042a180(524);
	g_unk0x05d4e0bc = FUN_00429fb0(526);
	g_unk0x05d4e10c = FUN_00429fb0(531);
	g_unk0x05d4e194 = FUN_0042a180(527);
	g_unk0x05d4e19c = FUN_0042a180(528);
	g_unk0x05d4e1a8 = FUN_0042a180(529);
	g_unk0x05d4e0e8 = FUN_0042a180(530);
	g_unk0x05d4e0ac = FUN_0042a180(556);
	g_unk0x05d4e0e4 = FUN_00429fb0(532);
	g_unk0x05d4e0d0 = FUN_00429fb0(533);
	g_unk0x05d4e14c = FUN_00429fb0(534);
	g_unk0x05d4e198 = FUN_00429fb0(535);
	g_unk0x05d4e0d8[0] = FUN_0042a180(536);
	g_unk0x05d4e0d8[1] = FUN_0042a180(537);
	g_unk0x05d4e150[0] = FUN_0042a180(538);
	g_unk0x05d4e150[1] = FUN_0042a180(539);
	g_unk0x05d4e16c = FUN_0042a180(548);
	g_unk0x05d4e160 = FUN_0042a180(549);
	g_unk0x05d4e168 = FUN_00429fb0(550);
	g_unk0x05d4e100 = FUN_0042a180(554);
	g_unk0x05d4e0ec = FUN_0042a180(624);
	g_unk0x05d4e0f0 = FUN_0042a180(621);
	g_unk0x05d4e0f4 = FUN_0042a180(622);
	g_unk0x05d4e0f8 = FUN_0042a180(623);
	g_unk0x05d4e0e0 = FUN_0042a180(613);
	g_unk0x05d4e0fc = FUN_00429fb0(612);
	g_unk0x05d4e0cc = FUN_00429fb0(754);
	g_unk0x05d4e0b0 = FUN_00429fb0(610);
	g_unk0x05d4e0a4 = FUN_00429fb0(611);
	g_unk0x05d4e0a0 = FUN_0042a180(555);
	g_unk0x05d4e158 = FUN_0042a180(737);
	g_unk0x05d4e15c = FUN_0042a180(734);
}

// FUNCTION: ISLAND2 0x006a44bb
void FUN_006a44bb()
{
	FUN_0041dcc0();
	FUN_00417c0c(-1);
}

// FUNCTION: ISLAND2 0x006a44d6
void FUN_006a44d6()
{
	FUN_004298a0("z27trx");
	g_unk0x05d4e0c8 = FUN_00429eb0("Flying");
}

// FUNCTION: ISLAND2 0x006a4501
void FUN_006a4501()
{
	g_unk0x05d4e164 = FUN_00445fab("_data\\Overlays\\z27trx\\");
	g_unk0x05d3fde0.unk0x00 = g_unk0x05d4e164;
	g_unk0x05d3fde0.unk0x04.unk0x00 = 0;
	g_unk0x05d3fde0.unk0x04.unk0x04 = -1;
	g_unk0x05d3fde0.unk0x28.unk0x00 = 1;
	g_unk0x05d3fde0.unk0x28.unk0x04 = -1;
	strcpy(g_unk0x05d3fde0.unk0x0c.unk0x04, "0");
	strcpy(g_unk0x05d3fde0.unk0x4c.unk0x04, g_unk0x05d4e1ac);
}

// FUNCTION: ISLAND2 0x006a4575
void FUN_006a4575()
{
}

// FUNCTION: ISLAND2 0x006a457a
void FUN_006a457a(int a)
{
	char name[6];
	unsigned int tag;
	int i;
	int colour;
	struct sUnk00401b8e* pActor;
	int count;

	FUN_004114b7(250, 0);
	FUN_004114b7(251, 0);
	FUN_004114b7(252, 0);
	FUN_004114b7(253, 0);
	FUN_004114b7(254, 0);
	FUN_004114b7(255, 0);
	FUN_006a5840();
	FUN_0086d406(a);
	FUN_0086d47c(&g_unk0x00975e44[335]);
	g_unk0x05d4e0c0.unk0x04 = &g_unk0x00975e44[336];
	g_unk0x00975e44[335].unk0x60 |= 0x200;
	g_unk0x00975e44[336].unk0x60 |= 0x200;
	FUN_0086d182(&g_unk0x00975e44[335], FUN_006a8ea5, &g_unk0x05d4e0c0, 0, 2, 0, 0);
	for (i = 0; i < g_unk0x00975e40; i++) {
		switch (*(int*) g_unk0x00975e44[i].unk0x00) {
		case 'GETS':
			FUN_0086d47c(&g_unk0x00975e44[i]);
			g_unk0x05d4e180.unk0x00 = 4;
			FUN_0086d182(&g_unk0x00975e44[i], FUN_006a655b, &g_unk0x05d4e180, 0, 2, 0, 0);
			break;
		case 'CIRT':
			FUN_0086d47c(&g_unk0x00975e44[i]);
			g_unk0x05d4e180.unk0x00 = 3;
			FUN_0086d182(&g_unk0x00975e44[i], FUN_006a655b, &g_unk0x05d4e180, 0, 2, 0, 0);
			break;
		case 'XERB':
			FUN_0086d47c(&g_unk0x00975e44[i]);
			g_unk0x05d4e180.unk0x00 = 1;
			FUN_0086d182(&g_unk0x00975e44[i], FUN_006a655b, &g_unk0x05d4e180, 0, 2, 0, 0);
			break;
		}
	}
	FUN_0086d47c(&g_unk0x00975e44[2]);
	g_unk0x05d4e108.unk0x00 = -1.0f;
	FUN_0086d182(&g_unk0x00975e44[2], FUN_006a6268, &g_unk0x05d4e108, 0, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[28]);
	g_unk0x05d4e104.unk0x00 = &g_unk0x00975e44[335];
	FUN_0086d182(&g_unk0x00975e44[28], FUN_006a60f5, &g_unk0x05d4e104, 0, 2, 0, 0);
	FUN_00429580(&g_unk0x00975e44[0]);
	count = g_unk0x00975e40;
	pActor = g_unk0x00975e44;
	g_unk0x009ccb0c = 0;
	for (i = 0; i < count; i++, pActor++) {
		pActor->unk0x00[0] = toupper(pActor->unk0x00[0]);
		pActor->unk0x00[1] = toupper(pActor->unk0x00[1]);
		pActor->unk0x00[2] = toupper(pActor->unk0x00[2]);
		pActor->unk0x00[3] = toupper(pActor->unk0x00[3]);
		tag = *(unsigned int*) pActor->unk0x00;
		switch (tag) {
		case 'FDLB':
			break;
		case 'RDLB':
			g_unk0x05d4e0a8.unk0x00 = &g_unk0x00975e44[335].unk0x0c.position;
			FUN_0086d47c(pActor);
			FUN_0086d182(pActor, FUN_006a5e0e, &g_unk0x05d4e0a8, 0, 2, 0, 0);
			break;
		case 'SGOL':
			break;
		case 'CLOV':
			FUN_0086d47c(pActor);
			FUN_0086d182(pActor, FUN_006a5ac2, 0, 0, 2, 0, 0);
			break;
		case 'CNEF':
			break;
		case 'TATS':
			break;
		case 'KCOR':
			break;
		case 'GOLS':
			FUN_0086d47c(pActor);
			FUN_0086d182(pActor, FUN_006a5746, 0, 0, 2, 0, 0);
			break;
		case 'NRUB':
			pActor->unk0x60 &= ~0x20;
			break;
		case 'KLOY':
		case 'SGGE':
			g_unk0x05d4e170.unk0x04 = FUN_00425a90(g_unk0x00975e4c, 46);
			g_unk0x05d4e170.unk0x00 = FUN_00425a90(g_unk0x00975e4c, 289);
			g_unk0x05d4e170.unk0x08 = FUN_00425a90(g_unk0x00975e4c, 45);
			g_unk0x05d4e170.unk0x0c = &g_unk0x00975e44[335].unk0x0c.position;
			FUN_0086d47c(pActor);
			FUN_0086d182(pActor, FUN_006a5466, &g_unk0x05d4e170, 0, 2, 0, 0);
			break;
		case 'AVAL':
			break;
		case 'ETAG':
			FUN_0086d47c(pActor);
			FUN_0086d182(pActor, FUN_006a5103, 0, 0, 2, 0, 0);
			break;
		case 'GDRB':
			g_unk0x05d4e130 = pActor;
			break;
		case '2PTS':
		case 'PMTS':
			break;
		default:
			name[0] = pActor->unk0x00[0];
			name[1] = pActor->unk0x00[1];
			name[2] = pActor->unk0x00[2];
			name[3] = pActor->unk0x00[3];
			name[4] = '\n';
			name[5] = 0;
			break;
		}
	}
	FUN_0042b150(&g_unk0x00975e44[29], 255, 2);
	FUN_0042b150(&g_unk0x00975e44[30], 255, 2);
	colour = -1;
	FUN_00425b80(g_unk0x00975e44[29].unk0x04, 20, &colour, 0);
	FUN_00425b80(g_unk0x00975e44[30].unk0x04, 20, &colour, 0);
}

// FUNCTION: ISLAND2 0x006a4c4f
void FUN_006a4c4f()
{
}

// FUNCTION: ISLAND2 0x006a4c54
void FUN_006a4c54()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x006a4c65
void FUN_006a4c65()
{
	FUN_006a44d6();
	FUN_006c4c5c();
	FUN_0040a700(0.75f);
	FUN_006a9150();
	FUN_00440fe0(0);
	FUN_00429580(&g_unk0x00975e44[0]);
	if (g_unk0x00979ca0) {
		FUN_00429d30(4.0f, 250.0f, 250.0f, 100.0f, 0xcacce1, 1);
		g_unk0x00975e44[29].unk0x60 = 0;
		g_unk0x00975e44[30].unk0x60 = 0;
		g_unk0x00975e44[31].unk0x60 = 0;
		g_unk0x00975e44[32].unk0x60 = 0;
		g_unk0x00975e44[335].unk0x60 = 0;
		g_unk0x00975e44[336].unk0x60 = 0;
	}
	else {
		FUN_00429d30(4.0f, 450.0f, 450.0f, 100.0f, 0xcacce1, 1);
		FUN_0042b150(&g_unk0x00975e44[29], 255, 2);
		FUN_0042b150(&g_unk0x00975e44[30], 255, 2);
		FUN_0042b150(&g_unk0x00975e44[31], 255, 2);
		FUN_0042b150(&g_unk0x00975e44[32], 255, 2);
		FUN_0042b150(&g_unk0x00975e44[335], 255, 1);
		FUN_0042b150(&g_unk0x00975e44[336], 255, 1);
	}
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[0].unk0x04, 0), 1, 1, 150);
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[29].unk0x04, 0), 1, 1, 20);
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[30].unk0x04, 0), 1, 1, 20);
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[31].unk0x04, 0), 1, 1, 20);
	FUN_0042b130(FUN_00426100(g_unk0x00975e44[32].unk0x04, 0), 1, 1, 20);
	FUN_006a457a(1);
	FUN_006a4501();
	g_unk0x05d4e078 = g_unk0x05d3fdd8;
	g_unk0x05d4e0d4 = FUN_00421226("_data/messages/AI/English/trx.str");
	FUN_006a4140();
	FUN_00429e30("TRex", g_unk0x05d4e1b0);
}

// FUNCTION: ISLAND2 0x006a4ef9
void FUN_006a4ef9()
{
	FUN_006a9310();
	FUN_006a457a(0);
	if (!g_unk0x009747d8)
		FUN_006a9150();
	if (g_unk0x00979ca0)
		FUN_00429d30(4.0f, 250.0f, 250.0f, 100.0f, 0xcacce1, 1);
	else
		FUN_00429d30(4.0f, 450.0f, 450.0f, 100.0f, 0xcacce1, 1);
	FUN_004299a0(g_unk0x05d4e1c0, &g_unk0x00975e44[335].unk0x0c);
}

// FUNCTION: ISLAND2 0x006a4f8d
void FUN_006a4f8d()
{
	FUN_006a44bb();
	FUN_006a4575();
	FUN_004216f7(g_unk0x05d4e0d4);
	FUN_006a4c54();
	FUN_0086cef0();
	FUN_00429ea0();
	g_unk0x05d4e078 = 0;
}
