#include <string.h>

#include "SGGen.h"
#include "SGPauseM.h"
#include "unk00401a20.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00440fe0.h"

#include "Common/Z02LGI/c_hdrs/Bunny.h"
#include "Common/Z02LGI/c_hdrs/Human1.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/z60FRE/c_hdrs/AGobs.h"
#include "Common/z60FRE/c_hdrs/Walk.h"
#include "Common/z60FRE/c_hdrs/unk007a8da0.h"

// No assert names this file.

class cUnk860c80* g_unk0x05d50a78;

// Gives the actors their behaviours and places the camera.
// Unproven: the type of person. Its size is right, and only its first 4 bytes are used.
// FUNCTION: ISLAND2 0x007a8da0
void FUN_007a8da0(int a)
{
	struct sUnk00459290 person;
	float* base = (float*) &person;
	int index;
	struct sUnk0041abfe* entry;

	FUN_0086d406(a);
	FUN_00429d30(4.0f, 1500.0f, 1500.0f, 600.0f, -1, 0);
	FUN_0086d47c(g_unk0x00975e44);
	FUN_0086d507(g_unk0x00975e44[0].unk0x5c, 19);
	FUN_0086d182(g_unk0x00975e44, FUN_007aa473, 0, 0, 2, 1, 1);
	FUN_0042b150(g_unk0x00975e44, 255, 1);
	FUN_0042b2c0(g_unk0x00975e44, 1);
	g_unk0x009ccb08 = &g_unk0x00975e44[0].unk0x0c;
	FUN_0041b4e0(&g_unk0x009ccb18, g_unk0x009ccb08, 0);
	g_unk0x009ccb18.unk0x00.x = 0.0f;
	g_unk0x009ccb18.unk0x00.y = 11.0f;
	g_unk0x009ccb18.unk0x00.z = 56.8f;
	g_unk0x009ccb18.unk0x0c.x = 0.0f;
	g_unk0x009ccb18.unk0x0c.y = 11.0f;
	g_unk0x009ccb18.unk0x0c.z = 0.0f;
	FUN_00422342(&g_unk0x00975e44[42].unk0x0c, 0.0f, 0.0f, 0.0f, -7.478f, 13.806f, -2.771f, 1.2f, 1.2f, 1.2f);
	FUN_00422342(&g_unk0x00975e44[43].unk0x0c, 0.0f, 0.0f, 0.0f, -6.805f, 13.806f, 11.395f, 0.975f, 0.975f, 0.975f);
	FUN_0086d47c(&g_unk0x00975e44[8]);
	FUN_0086d507(g_unk0x00975e44[8].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[8], FUN_007aa726, 0, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[8], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[8], 1);
	FUN_0086d47c(&g_unk0x00975e44[2]);
	FUN_0086d507(g_unk0x00975e44[2].unk0x5c, 19);
	FUN_0086d182(&g_unk0x00975e44[2], FUN_007aad08, 0, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[2], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[2], 1);
	FUN_0086d47c(&g_unk0x00975e44[44]);
	FUN_0086d507(g_unk0x00975e44[44].unk0x5c, 3);
	FUN_0086d182(&g_unk0x00975e44[44], FUN_007aa975, 0, 0, 2, 1, 1);
	FUN_0042b150(&g_unk0x00975e44[44], 255, 1);
	FUN_0042b2c0(&g_unk0x00975e44[44], 1);
	FUN_0086d47c(&g_unk0x00975e44[41]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[41].unk0x5c, 134);
	memset(base, 0, sizeof(float));
	*base = 8.0f;
	entry = FUN_0086d182(&g_unk0x00975e44[41], FUN_00455ae4, base, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[40]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[40].unk0x5c, 134);
	memset(base, 0, sizeof(float));
	*base = 8.0f;
	entry = FUN_0086d182(&g_unk0x00975e44[40], FUN_00455ae4, base, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[39]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[39].unk0x5c, 134);
	memset(base, 0, sizeof(float));
	*base = 8.0f;
	entry = FUN_0086d182(&g_unk0x00975e44[39], FUN_00455ae4, base, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[38]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[38].unk0x5c, 134);
	memset(base, 0, sizeof(float));
	*base = 8.0f;
	entry = FUN_0086d182(&g_unk0x00975e44[38], FUN_00455ae4, base, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[37]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[37].unk0x5c, 134);
	memset(base, 0, sizeof(float));
	*base = 8.0f;
	entry = FUN_0086d182(&g_unk0x00975e44[37], FUN_00455ae4, base, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[36]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[36].unk0x5c, 134);
	memset(base, 0, sizeof(float));
	*base = 8.0f;
	entry = FUN_0086d182(&g_unk0x00975e44[36], FUN_00455ae4, base, index++, 2, 1, 1);
	FUN_0086d47c(&g_unk0x00975e44[35]);
	index = 0;
	FUN_0086d507(g_unk0x00975e44[35].unk0x5c, 134);
	memset(base, 0, sizeof(float));
	*base = 8.0f;
	entry = FUN_0086d182(&g_unk0x00975e44[35], FUN_00455ae4, base, index++, 2, 1, 1);
	FUN_0086ccff();
}

// FUNCTION: ISLAND2 0x007a9452
void FUN_007a9452()
{
	FUN_0086d724();
}

// FUNCTION: ISLAND2 0x007a945c
void FUN_007a945c()
{
	FUN_007b69b5();
	FUN_004298a0("z60FRE");
	g_unk0x05d50a78 = FUN_00429eb0("menu");
	FUN_00440fe0(0);
	FUN_007a8da0(1);
	g_unk0x05d49dd0 = FUN_00429fb0(300);
}

// FUNCTION: ISLAND2 0x007a94ab
void FUN_007a94ab()
{
	FUN_007aaf00();
	FUN_007a8da0(0);
}

// FUNCTION: ISLAND2 0x007a94bf
void FUN_007a94bf()
{
	FUN_007a9452();
	FUN_0086cef0();
}
