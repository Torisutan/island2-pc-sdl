#include <string.h>

#include "GSMS_MI.h"
#include "SGGen.h"
#include "SGMFIG.h"
#include "unk00401a20.h"
#include "unk0042a870.h"

#include "Common/Z02LGI/c_hdrs/MeetPepp.h"
#include "Common/Z02LGI/c_hdrs/Turn2Pep.h"
#include "Common/Z40OGL/c_hdrs/PeppSwit.h"
#include "Common/Z40OGL/c_hdrs/unk0077a510.h"
#include "Common/Z40OGL/c_hdrs/unk0077dda0.h"

// No assert names this file.

// Gives the figures that are always there their behaviours. The buffer is for the data of the behaviours.
// Unproven: the union. The code shows one pointer to the data of all behaviours, but not how it was declared.
// FUNCTION: ISLAND2 0x0077dda0
void FUN_0077dda0(union uUnk0077dda0* a)
{
	struct sUnk0041abfe* item;
	int count;
	unsigned int i;

	g_unk0x00975e44[11].unk0x60 &= ~2;
	g_unk0x00975e44[3].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[3]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[3].unk0x5c, 67);
	memset(a, 0, sizeof(struct sUnk0087d84eB));
	a->unk0x00a.unk0x28 = 1;
	a->unk0x00a.unk0x04 = 2.0f;
	a->unk0x00a.unk0x08 = 3.0f;
	a->unk0x00a.unk0x0c = 0;
	a->unk0x00a.unk0x10 = 170;
	a->unk0x00a.unk0x14 = 20;
	a->unk0x00a.unk0x18 = 0;
	a->unk0x00a.unk0x20 = -1;
	a->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[3], FUN_0087d84e, a, count++, 104, 0, 0);
	memset(a, 0, sizeof(struct sUnk004ca5c9));
	a->unk0x00b.unk0x00 = 116;
	a->unk0x00b.unk0x04 = 120;
	a->unk0x00b.unk0x08 = 112;
	a->unk0x00b.unk0x10 = &g_unk0x00975e44[2];
	item = FUN_0086d182(&g_unk0x00975e44[3], FUN_004ca5c9, a, count++, 104, 256, 256);
	memset(a, 0, sizeof(struct sUnk004cad75));
	a->unk0x00c.unk0x02 = 120;
	a->unk0x00c.unk0x1a = -1;
	a->unk0x00c.unk0x06 = -3;
	a->unk0x00c.unk0x08 = &g_unk0x00975e44[2];
	item = FUN_0086d182(&g_unk0x00975e44[3], FUN_004cad75, a, count++, 104, 0, 0);
	g_unk0x00975e44[4].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[4]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[4].unk0x5c, 67);
	memset(a, 0, sizeof(struct sUnk0087d84eB));
	a->unk0x00a.unk0x28 = 1;
	a->unk0x00a.unk0x04 = 2.0f;
	a->unk0x00a.unk0x08 = 3.0f;
	a->unk0x00a.unk0x0c = 0;
	a->unk0x00a.unk0x10 = 170;
	a->unk0x00a.unk0x14 = 20;
	a->unk0x00a.unk0x18 = 0;
	a->unk0x00a.unk0x20 = -1;
	a->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[4], FUN_0087d84e, a, count++, 97, 0, 0);
	memset(a, 0, sizeof(struct sUnk004ca5c9));
	a->unk0x00b.unk0x00 = 116;
	a->unk0x00b.unk0x04 = 120;
	a->unk0x00b.unk0x08 = 112;
	a->unk0x00b.unk0x10 = &g_unk0x00975e44[2];
	item = FUN_0086d182(&g_unk0x00975e44[4], FUN_004ca5c9, a, count++, 97, 256, 256);
	memset(a, 0, sizeof(struct sUnk004cad75));
	a->unk0x00c.unk0x02 = 120;
	a->unk0x00c.unk0x1a = -1;
	a->unk0x00c.unk0x06 = -3;
	a->unk0x00c.unk0x08 = &g_unk0x00975e44[2];
	item = FUN_0086d182(&g_unk0x00975e44[4], FUN_004cad75, a, count++, 97, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[21]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[21].unk0x5c, 67);
	item = FUN_0086d182(&g_unk0x00975e44[21], FUN_0077cfe7, a, count++, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[22]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[22].unk0x5c, 67);
	item = FUN_0086d182(&g_unk0x00975e44[22], FUN_0077cfe7, a, count++, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[23]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[23].unk0x5c, 67);
	item = FUN_0086d182(&g_unk0x00975e44[23], FUN_0077cfe7, a, count++, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[24]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[24].unk0x5c, 67);
	item = FUN_0086d182(&g_unk0x00975e44[24], FUN_0077cfe7, a, count++, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[25]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[25].unk0x5c, 67);
	item = FUN_0086d182(&g_unk0x00975e44[25], FUN_0077cfe7, a, count++, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[26]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[26].unk0x5c, 67);
	item = FUN_0086d182(&g_unk0x00975e44[26], FUN_0077cfe7, a, count++, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[27]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[27].unk0x5c, 67);
	item = FUN_0086d182(&g_unk0x00975e44[27], FUN_0077cfe7, a, count++, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[28]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[28].unk0x5c, 67);
	item = FUN_0086d182(&g_unk0x00975e44[28], FUN_0077cfe7, a, count++, 2, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[12]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[12].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 4;
	item = FUN_0086d182(&g_unk0x00975e44[12], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[13]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[13].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 1;
	item = FUN_0086d182(&g_unk0x00975e44[13], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[14]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[14].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 3;
	item = FUN_0086d182(&g_unk0x00975e44[14], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[15]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[15].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 4;
	item = FUN_0086d182(&g_unk0x00975e44[15], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[30]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[30].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[30], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[31]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[31].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[31], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[32]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[32].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[32], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[33]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[33].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[33], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[34]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[34].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[34], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[35]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[35].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[35], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[36]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[36].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[36], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[37]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[37].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[37], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[38]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[38].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[38], FUN_004cb3f9, a, count++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[39]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[39].unk0x5c, 19);
	memset(a, 0, sizeof(struct sUnk004cb3f9Data));
	a->unk0x00d.unk0x04 = -1;
	a->unk0x00d.unk0x08 = 0;
	a->unk0x00d.unk0x00 = 2;
	item = FUN_0086d182(&g_unk0x00975e44[39], FUN_004cb3f9, a, count++, 2, 1, 1);
	for (i = 0; i < (unsigned int) g_unk0x00975e40; i++) {
		if (!strncmp("MRK", g_unk0x00975e44[i].unk0x00, 3))
			FUN_0042b150(&g_unk0x00975e44[i], 255, 2);
	}
}

// Gives the five figures of the first visit their ways.
// Unproven: the union. The code shows one buffer of 56 bytes for the data of all behaviours, but not how it was declared.
// FUNCTION: ISLAND2 0x0077ed96
void FUN_0077ed96()
{
	union uUnk0077dda0* pParams;
	int count;
	struct sUnk0041abfe* item; // not used
	union uUnk0077dda0 data;

	pParams = &data;
	FUN_0077dda0(pParams);
	g_unk0x05d50a5c = 1;
	FUN_0086d47c(&g_unk0x00975e44[6]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[6].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 0;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[6], FUN_0087d84e, pParams, count++, 161, 0, 0);
	memset(pParams, 0, sizeof(struct sUnk0077dae2));
	pParams->unk0x00e.unk0x02 = 1;
	pParams->unk0x00e.unk0x08 = g_unk0x05d50a18;
	pParams->unk0x00e.unk0x00 = 0;
	pParams->unk0x00e.unk0x04 = 1.1f;
	item = FUN_0086d182(&g_unk0x00975e44[6], FUN_0077dae2, pParams, count++, 161, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[7]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[7].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 63;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[7], FUN_0087d84e, pParams, count++, 161, 0, 0);
	memset(pParams, 0, sizeof(struct sUnk0077dae2));
	pParams->unk0x00e.unk0x02 = 3;
	pParams->unk0x00e.unk0x08 = g_unk0x05d50a1c;
	pParams->unk0x00e.unk0x00 = 1;
	pParams->unk0x00e.unk0x04 = 1.5f;
	item = FUN_0086d182(&g_unk0x00975e44[7], FUN_0077dae2, pParams, count++, 161, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[8]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[8].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 12;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[8], FUN_0087d84e, pParams, count++, 161, 0, 0);
	memset(pParams, 0, sizeof(struct sUnk0077dae2));
	pParams->unk0x00e.unk0x02 = 2;
	pParams->unk0x00e.unk0x08 = g_unk0x05d50a24;
	pParams->unk0x00e.unk0x00 = 2;
	pParams->unk0x00e.unk0x04 = 1.25f;
	item = FUN_0086d182(&g_unk0x00975e44[8], FUN_0077dae2, pParams, count++, 161, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[9]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[9].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 3;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[9], FUN_0087d84e, pParams, count++, 161, 0, 0);
	memset(pParams, 0, sizeof(struct sUnk0077dae2));
	pParams->unk0x00e.unk0x02 = 2;
	pParams->unk0x00e.unk0x08 = g_unk0x05d50a28;
	pParams->unk0x00e.unk0x00 = 3;
	pParams->unk0x00e.unk0x04 = 1.333f;
	item = FUN_0086d182(&g_unk0x00975e44[9], FUN_0077dae2, pParams, count++, 161, 0, 0);
	FUN_0086d47c(&g_unk0x00975e44[10]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[10].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 62;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[10], FUN_0087d84e, pParams, count++, 161, 0, 0);
	memset(pParams, 0, sizeof(struct sUnk0077dae2));
	pParams->unk0x00e.unk0x02 = 1;
	pParams->unk0x00e.unk0x08 = g_unk0x05d50a2c;
	pParams->unk0x00e.unk0x00 = 0;
	pParams->unk0x00e.unk0x04 = 1.2f;
	item = FUN_0086d182(&g_unk0x00975e44[10], FUN_0077dae2, pParams, count++, 161, 0, 0);
}

// The same figures on the later visits, when they stand still.
// Unproven: the union. The code shows one buffer of 56 bytes for the data of all behaviours, but not how it was declared.
// FUNCTION: ISLAND2 0x0077f448
void FUN_0077f448()
{
	union uUnk0077dda0* pParams;
	int count;
	struct sUnk0041abfe* item; // not used
	union uUnk0077dda0 data;

	pParams = &data;
	FUN_0077dda0(pParams);
	g_unk0x05d50a5c = 2;
	g_unk0x00975e44[6].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[6]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[6].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 0;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[6], FUN_0087d84e, pParams, count++, 161, 0, 0);
	g_unk0x00975e44[7].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[7]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[7].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 63;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[7], FUN_0087d84e, pParams, count++, 161, 0, 0);
	g_unk0x00975e44[8].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[8]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[8].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 12;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[8], FUN_0087d84e, pParams, count++, 161, 0, 0);
	g_unk0x00975e44[9].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[9]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[9].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 3;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[9], FUN_0087d84e, pParams, count++, 161, 0, 0);
	g_unk0x00975e44[10].unk0x60 &= ~2;
	FUN_0086d47c(&g_unk0x00975e44[10]);
	count = 0;
	FUN_0086d507(g_unk0x00975e44[10].unk0x5c, 67);
	memset(pParams, 0, sizeof(struct sUnk0087d84eB));
	pParams->unk0x00a.unk0x28 = 1;
	pParams->unk0x00a.unk0x04 = 2.0f;
	pParams->unk0x00a.unk0x08 = 3.0f;
	pParams->unk0x00a.unk0x0c = 0;
	pParams->unk0x00a.unk0x10 = 170;
	pParams->unk0x00a.unk0x14 = 62;
	pParams->unk0x00a.unk0x18 = 0;
	pParams->unk0x00a.unk0x20 = -1;
	pParams->unk0x00a.unk0x24 = 0.2f;
	item = FUN_0086d182(&g_unk0x00975e44[10], FUN_0087d84e, pParams, count++, 161, 0, 0);
}
