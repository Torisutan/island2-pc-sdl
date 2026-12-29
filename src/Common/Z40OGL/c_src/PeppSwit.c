#include <math.h>
#include <string.h>

#include "Collision.h"
#include "DrawHUD.h"
#include "Manager.h"
#include "maths.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGMFIG.h"
#include "SGVehic.h"
#include "SGwalk.h"
#include "seabed.h"
#include "unk00401a20.h"
#include "unk00411490.h"
#include "unk00412d60.h"
#include "unk00414d00.h"
#include "unk0041aa00.h"
#include "unk0041b4e0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk0042b6c0.h"
#include "unk00440fe0.h"
#include "unk00862050.h"
#include "unk008809f0.h"
#include "unk00881810.h"
#include "unk008819f0.h"

#include "Common/Z01BPK/c_hdrs/skate.h"
#include "Common/Z02LGI/c_hdrs/unk0044a990.h"
#include "Common/Z40OGL/c_hdrs/PeppSwit.h"
#include "Common/Z40OGL/c_hdrs/unk0077a510.h"
#include "Common/Z40OGL/c_hdrs/unk007a8530.h"
#include "unset.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z40OGL\\c_src\\PeppSwit.c"

struct sUnk0041af55 g_unk0x0091bc78 = {FUN_0077b9db, FUN_0077bc52, FUN_0077c18c, FUN_0077bf76, FUN_0077c05a, FUN_0077bfb2};
struct sUnk0041af55 g_unk0x0091bc90 = {FUN_0077c278, FUN_0077c42a, FUN_0077c558, FUN_0077c444, FUN_0077c4a5, FUN_0077c480};
struct sUnk0041af55 g_unk0x0091bca8 = {FUN_0077c588, FUN_0077cf33, FUN_0077d0b5, FUN_0077cf4d, FUN_0077cfae, FUN_0077cf89};
struct sUnk0041af55 g_unk0x0091bcc0 = {FUN_0077d0f4, FUN_0077d275, FUN_0077d3b6, FUN_0077d28f, FUN_0077d2f0, FUN_0077d2cb};
struct sUnk0041af55 g_unk0x0091bcd8 = {FUN_0077d3e6, FUN_0077d400, FUN_0077d652, FUN_0077d41a, FUN_0077d59f, FUN_0077d57a};
int g_unk0x0091bcf0 = 1;
int g_unk0x0091bcf4 = 1;
struct sUnk0041af55 g_unk0x0091bcf8 = {FUN_0077d682, FUN_0077da2e, FUN_0077dc06, FUN_0077da48, FUN_0077daa9, FUN_0077da84};
int g_unk0x0091bd10[4][4] = {
	{1, 0, 3, -1},
	{1, 63, 62, -1},
	{1, 63, 58, -1},
	{1, 62, 58, -1},
};
struct sUnk0041af55 g_unk0x0091bd50 = {FUN_0077dc45, 0, FUN_0077dd69, 0, 0, 0};
struct sUnk008ef348 g_unk0x0091bd68[1] = {{-1}};
int g_unk0x05d50a5c;
float g_unk0x05d50a60;
float g_unk0x05d50a64;
int g_unk0x05d50a68;

// Shows one group of the lamps after the other.
// FUNCTION: ISLAND2 0x0077b3f0
void FUN_0077b3f0()
{
	int level;

	level = FUN_00411495(88);
	if (g_unk0x05d50a64 <= 0.0f) {
		if (level == 64) {
			switch (g_unk0x05d50a68) {
			case 0:
				FUN_0042b150(&g_unk0x00975e44[132], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[126], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[133], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[127], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[134], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[128], 255, 0);
				break;
			case 1:
				FUN_0042b150(&g_unk0x00975e44[132], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[126], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[133], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[127], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[134], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[128], 255, 0);
				break;
			case 2:
				FUN_0042b150(&g_unk0x00975e44[132], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[126], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[133], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[127], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[134], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[128], 255, 2);
				break;
			default:
				g_unk0x05d50a68 = 0;
				break;
			}
		}
		else {
			switch (g_unk0x05d50a68) {
			case 0:
				FUN_0042b150(&g_unk0x00975e44[129], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[134], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[123], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[130], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[133], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[124], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[131], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[132], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[125], 255, 0);
				break;
			case 1:
				FUN_0042b150(&g_unk0x00975e44[129], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[134], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[123], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[130], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[133], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[124], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[131], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[132], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[125], 255, 0);
				break;
			case 2:
				FUN_0042b150(&g_unk0x00975e44[129], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[134], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[123], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[130], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[133], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[124], 255, 0);
				FUN_0042b150(&g_unk0x00975e44[131], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[132], 255, 2);
				FUN_0042b150(&g_unk0x00975e44[125], 255, 2);
				break;
			default:
				g_unk0x05d50a68 = 0;
				break;
			}
		}
		g_unk0x05d50a68++;
		if (g_unk0x05d50a68 >= 3)
			g_unk0x05d50a68 = 0;
		g_unk0x05d50a64 = 10.0f;
	}
	else
		g_unk0x05d50a64 -= PER_FRAME(1.0f);
}

// FUNCTION: ISLAND2 0x0077b9db
int FUN_0077b9db(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0077b9db* pThis;
	struct Vector3 pos;
	char found; // not used, and neither are count and status
	int status;
	int pick;
	int count;

	found = 0;
	count = 0;
	FUN_0077b3f0();
	pThis = (struct sUnk0077b9db*) b;
	status = FUN_00411495(pThis->unk0x00.unk0x00);
	pos.x = 20.0f;
	pos.y = 49.0f;
	pos.z = 101.0f;
	pick = (int) FUN_004209ae(300.0f);
	if (pick >= 299)
		FUN_0042a1a0(g_unk0x05d509d0);
	else if (pick >= 298)
		FUN_0042a1a0(g_unk0x05d509cc);
	else if (pick >= 297)
		FUN_0042a1a0(g_unk0x05d509d4);
	FUN_0042a1a0(g_unk0x05d50a50);
	FUN_00429ff0(g_unk0x05d509a8, &pos.x);
	FUN_00429ff0(g_unk0x05d509c4, &g_unk0x00975e44[40].unk0x0c.x);
	FUN_00429ff0(g_unk0x05d50a58, &g_unk0x00975e44[42].unk0x0c.x);
	FUN_00429ff0(g_unk0x05d50a04, &g_unk0x00975e44[41].unk0x0c.x);
	pick = (int) FUN_004209ae(120.0f);
	if (pick >= 59)
		FUN_00429ff0(g_unk0x05d50a10, &g_unk0x00975e44[12].unk0x0c.x);
	else if (pick >= 58)
		FUN_00429ff0(g_unk0x05d50a0c, &g_unk0x00975e44[13].unk0x0c.x);
	else if (pick >= 57)
		FUN_00429ff0(g_unk0x05d50a08, &g_unk0x00975e44[14].unk0x0c.x);
	if (g_unk0x05d50a5c == 2) {
		FUN_00429ff0(g_unk0x05d509ac, &g_unk0x00975e44[6].unk0x0c.x);
		FUN_00429ff0(g_unk0x05d509b0, &g_unk0x00975e44[7].unk0x0c.x);
		FUN_00429ff0(g_unk0x05d509b4, &g_unk0x00975e44[8].unk0x0c.x);
		FUN_00429ff0(g_unk0x05d509b8, &g_unk0x00975e44[9].unk0x0c.x);
		FUN_00429ff0(g_unk0x05d509bc, &g_unk0x00975e44[10].unk0x0c.x);
	}
	COPY_POSITION(pThis->unk0x18, a);
	return 2;
}

// Unproven: the empty if in case 8. The registers show a test of one loaded value there; case 1 has a test of this button.
// FUNCTION: ISLAND2 0x0077bc52
int FUN_0077bc52(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077b9db* pThis;
	int next;
	int status;
	int newStatus;

	pThis = (struct sUnk0077b9db*) b;
	status = FUN_00411495(pThis->unk0x00.unk0x00);
	newStatus = 0;
	next = 0;
	if (a->unk0x0c.y < g_unk0x05de1ca0) {
		newStatus = 32;
		g_unk0x05d50ec5 = 1;
		g_unk0x05d50a60 = a->unk0x0c.y - pThis->unk0x18.y;
	}
	else {
		switch (status & 0xfff) {
		case 1:
			if (g_unk0x00975e80 & 0x10 && g_unk0x009749b8 != 1 && g_unk0x009749b8 != 2 && g_unk0x009749b8 != 87 && g_unk0x009749b8 != 31 && g_unk0x009749b8 != 56 && FUN_0042332b(a->unk0x08) != 99 && FUN_0042332b(a->unk0x08) != 98 && !g_unk0x05de1e80) {
				newStatus = 4;
				next = 22;
				FUN_004232a3(g_unk0x00975e44[29].unk0x08, 1, 0.0f);
				g_unk0x00975e44[g_unk0x05de1e7c].unk0x60 |= 2;
				FUN_0042a1a0(g_unk0x05de1d64);
			}
			else if (g_unk0x05de1e80) {
				newStatus = 8;
				next = 67;
			}
			break;
		case 4:
			if ((g_unk0x00975e80 & 0x10 || status & 0x1000) && g_unk0x009749b8 != 32 && g_unk0x009749b8 != 50) {
				newStatus = 1;
				next = 28;
				FUN_004232a3(g_unk0x00975e44[29].unk0x08, 2, 0.0f);
				FUN_0042a1b0(g_unk0x05d50e9c);
				FUN_0042a1b0(g_unk0x05d50e8c);
				FUN_0042a1b0(g_unk0x05d50ea4);
				FUN_0042a1b0(g_unk0x05d50e88);
				FUN_0042a1b0(g_unk0x05d50e98);
				FUN_0042a1b0(g_unk0x05d50e94);
				FUN_0042a1b0(g_unk0x05d50e84);
				FUN_0042a1b0(g_unk0x05d50e90);
				FUN_0042a1a0(g_unk0x05de1d2c);
			}
			break;
		case 8:
			if (g_unk0x00975e80 & 0x10) {
			}
			break;
		}
	}
	if (next) {
		g_unk0x009749b8 = next;
		FUN_004232a3(g_unk0x00975e44[2].unk0x08, next, 0.0f);
	}
	if (newStatus)
		FUN_004114b7(pThis->unk0x00.unk0x00, newStatus | status & 0x1000);
	if (g_unk0x00975e80 & 0x10000)
		FUN_007a866d(a);
	FUN_007a8702(a);
	return 1;
}

// FUNCTION: ISLAND2 0x0077bf76
int FUN_0077bf76(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0077b9db* pThis = (struct sUnk0077b9db*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0077bfb2
int FUN_0077bfb2(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0077b9db* pThis = (struct sUnk0077b9db*) a;
	int len;
	int total;
	char* ptr;

	if (!*b)
		return -1;
	total = 0;
	ptr = (char*) *b;
	len = SAVED_SIZE(struct sUnk0077b9db, unk0x18);
	memcpy(ptr, &pThis->unk0x18, len);
	total += len;
	ptr += len;
	len = sizeof(g_unk0x05d50a60);
	memcpy(ptr, &g_unk0x05d50a60, len);
	total += len;
	ptr += len;
	return total;
}

// FUNCTION: ISLAND2 0x0077c05a
int FUN_0077c05a(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0077b9db* pThis = (struct sUnk0077b9db*) a;
	int len;
	char* ptr;

	ptr = (char*) b;
	len = SAVED_SIZE(struct sUnk0077b9db, unk0x18);
	memcpy(&pThis->unk0x18, ptr, len);
	ptr += len;
	len = sizeof(g_unk0x05d50a60);
	memcpy(&g_unk0x05d50a60, ptr, len);
	FUN_007a8530();
	return 1;
}

// FUNCTION: ISLAND2 0x0077c0dc
struct sUnk0041abfe* FUN_0077c0dc(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0077b9db* pThis;
	int level; // not used

	if (!c) {
		pThis = (struct sUnk0077b9db*) FUN_0041c028(sizeof(struct sUnk0077b9db), 1, FILE_NAME, 585);
		pThis->unk0x00.unk0x04 = &g_unk0x0091bc78;
	}
	else
		pThis = (struct sUnk0077b9db*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	level = FUN_00411495(88);
	FUN_00880ab1(&a->unk0x0c, &a->unk0x4c);
	FUN_007a8553(a);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0077c18c
int FUN_0077c18c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077b9db* pThis = (struct sUnk0077b9db*) b;

	FUN_007a8729(a);
	FUN_0042a1b0(g_unk0x05d50a50);
	FUN_0042a0b0(g_unk0x05d509c4);
	FUN_0042a0b0(g_unk0x05d50a58);
	FUN_0042a0b0(g_unk0x05d50a04);
	FUN_0042a0b0(g_unk0x05d50a10);
	FUN_0042a0b0(g_unk0x05d50a0c);
	FUN_0042a0b0(g_unk0x05d50a08);
	FUN_0042a0b0(g_unk0x05d509ac);
	FUN_0042a0b0(g_unk0x05d509b0);
	FUN_0042a0b0(g_unk0x05d509b4);
	FUN_0042a0b0(g_unk0x05d509b8);
	FUN_0042a0b0(g_unk0x05d509bc);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0077c278
int FUN_0077c278(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0077c278* pThis = (struct sUnk0077c278*) b;
	struct Vector3 pos;

	FUN_004478a9(1, 62, &pos);
	if (g_unk0x05d50a60 > -2.0f)
		g_unk0x05d50a60 = -2.0f;
	if (pThis->unk0x00.unk0x08 != g_unk0x009ccafc) {
		pThis->unk0x18.x = g_unk0x009ccb18.unk0x00.x - a->unk0x0c.x;
		pThis->unk0x18.y = g_unk0x009ccb18.unk0x00.y - a->unk0x0c.y;
		pThis->unk0x18.z = g_unk0x009ccb18.unk0x00.z - a->unk0x0c.z;
		COPY_VECTOR(a->unk0x0c, pos);
		a->unk0x0c.y += 160.0f;
	}
	COPY_POSITION(g_unk0x009ccb18.unk0x0c, a);
	g_unk0x009ccb18.unk0x00.x = pThis->unk0x18.x + a->unk0x0c.x;
	g_unk0x009ccb18.unk0x00.y = pThis->unk0x18.y + a->unk0x0c.y;
	g_unk0x009ccb18.unk0x00.z = pThis->unk0x18.z + a->unk0x0c.z;
	a->unk0x0c.y += g_unk0x05d50a60;
	if (a->unk0x0c.y < pos.y) {
		FUN_004114b7(pThis->unk0x00.unk0x00, 1);
		g_unk0x009749b8 = 27;
		FUN_004232a3(a->unk0x08, 27, 0.0f);
		a->unk0x0c.y = pos.y;
		FUN_0042a1b0(g_unk0x05d50a54);
		FUN_0041b4e0(&g_unk0x009ccb18, &a->unk0x0c, 0);
	}
	else
		FUN_0042a1a0(g_unk0x05d50a54);
	return 1;
}

// FUNCTION: ISLAND2 0x0077c42a
int FUN_0077c42a(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077c278* pThis = (struct sUnk0077c278*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0077c444
int FUN_0077c444(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0077c278* pThis = (struct sUnk0077c278*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0077c480
int FUN_0077c480(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0077c278* pThis = (struct sUnk0077c278*) a;

	*b = &pThis->unk0x18;
	return SAVED_SIZE(struct sUnk0077c278, unk0x18);
}

// FUNCTION: ISLAND2 0x0077c4a5
int FUN_0077c4a5(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0077c278* pThis = (struct sUnk0077c278*) a;

	memcpy(&pThis->unk0x18, b, SAVED_SIZE(struct sUnk0077c278, unk0x18));
	return 1;
}

// FUNCTION: ISLAND2 0x0077c4de
struct sUnk0041abfe* FUN_0077c4de(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0077c278* pThis;

	if (!c) {
		pThis = (struct sUnk0077c278*) FUN_0041c028(sizeof(struct sUnk0077c278), 1, FILE_NAME, 934);
		pThis->unk0x00.unk0x04 = &g_unk0x0091bc90;
	}
	else
		pThis = (struct sUnk0077c278*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0077c558
int FUN_0077c558(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077c278* pThis = (struct sUnk0077c278*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0077c588
int FUN_0077c588(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0077c588* pThis = (struct sUnk0077c588*) b;
	struct Vector3 vSide;
	float remaining;
	struct Vector3 ray;
	struct Vector3 move;
	float dot;
	struct Vector3 newNormal;
	struct Vector3 offset;
	struct Vector3 upward;
	struct Vector3 probe;
	struct sUnk00401b8e* res = (struct sUnk00401b8e*) UNSET_INT;
	int flag;
	struct Vector3 end;
	struct Vector3 towards;
	struct Vector3 position;
	struct Vector3 front;

	flag = 0;
	if (FUN_00441102())
		return 0;
	if (!strncmp(a->unk0x00, "SLG0", 4))
		FUN_00429ff0(g_unk0x05d50a30, &a->unk0x0c.x);
	else if (!strncmp(a->unk0x00, "SLG1", 4))
		FUN_00429ff0(g_unk0x05d50a38, &a->unk0x0c.x);
	else if (!strncmp(a->unk0x00, "SLG2", 4))
		FUN_00429ff0(g_unk0x05d50a34, &a->unk0x0c.x);
	else if (!strncmp(a->unk0x00, "SLG3", 4))
		FUN_00429ff0(g_unk0x05d50a40, &a->unk0x0c.x);
	else if (!strncmp(a->unk0x00, "SLG4", 4))
		FUN_00429ff0(g_unk0x05d50a3c, &a->unk0x0c.x);
	else if (!strncmp(a->unk0x00, "SLG5", 4))
		FUN_00429ff0(g_unk0x05d50a48, &a->unk0x0c.x);
	else if (!strncmp(a->unk0x00, "SLG6", 4))
		FUN_00429ff0(g_unk0x05d50a44, &a->unk0x0c.x);
	else if (!strncmp(a->unk0x00, "SLG7", 4))
		FUN_00429ff0(g_unk0x05d50a4c, &a->unk0x0c.x);
	if (pThis->unk0x20 == 2) {
		if (FUN_0042336a(a->unk0x08, 1.0f)) {
			pThis->unk0x20 = 0;
			FUN_004232a3(a->unk0x08, 2, 0.0f);
		}
		else
			return 1;
	}
	FUN_0042336a(a->unk0x08, 1.0f);
	COPY_ROW(towards, a->unk0x0c, 2);
	towards.x *= 0.08f;
	towards.y *= 0.08f;
	towards.z *= 0.08f;
	a->unk0x0c.x += towards.x;
	a->unk0x0c.y += towards.y;
	a->unk0x0c.z += towards.z;
	COPY_POSITION(position, a);
	COPY_ROW(probe, a->unk0x0c, 1);
	probe.x *= -8.0f;
	probe.y *= -8.0f;
	probe.z *= -8.0f;
	COPY_ROW(towards, a->unk0x0c, 2);
	COPY_ROW(upward, a->unk0x0c, 1);
	pThis->unk0x2c += PER_FRAME(1.0f);
	switch (pThis->unk0x24) {
	case 0:
		end.x = position.x + probe.x;
		end.y = position.y + probe.y;
		end.z = position.z + probe.z;
		FUN_0042b930(&position, &end, 0xffff0000, 0xffffffff);
		upward.x *= 4.0f;
		upward.y *= 4.0f;
		upward.z *= 4.0f;
		position.x += upward.x;
		position.y += upward.y;
		position.z += upward.z;
		res = FUN_00428210(a, &position, &probe, &upward, &end, 2, 0.8f, 0.0f);
		break;
	case 1:
		move.x = towards.x * 0.8f;
		move.y = towards.y * 0.8f;
		move.z = towards.z * 0.8f;
		front.x = position.x + move.x;
		front.y = position.y + move.y;
		front.z = position.z + move.z;
		ray.x = towards.x * -4.0f;
		ray.y = towards.y * -4.0f;
		ray.z = towards.z * -4.0f;
		end.x = front.x + ray.x;
		end.y = front.y + ray.y;
		end.z = front.z + ray.z;
		FUN_0042b930(&front, &end, 0xff00ff00, 0xffffffff);
		res = FUN_00428210(a, &front, &ray, &upward, &end, 2, 0.8f, 0.0f);
		break;
	case 2:
		position.x -= upward.x;
		position.y -= upward.y;
		position.z -= upward.z;
		position.x -= upward.x;
		position.y -= upward.y;
		position.z -= upward.z;
		move.x = towards.x * 0.8f;
		move.y = towards.y * 0.8f;
		move.z = towards.z * 0.8f;
		front.x = position.x + move.x;
		front.y = position.y + move.y;
		front.z = position.z + move.z;
		ray.x = towards.x * -4.0f;
		ray.y = towards.y * -4.0f;
		ray.z = towards.z * -4.0f;
		end.x = front.x + ray.x;
		end.y = front.y + ray.y;
		end.z = front.z + ray.z;
		FUN_0042b930(&front, &end, 0xff0000ff, 0xffffffff);
		res = FUN_00428210(a, &front, &ray, &upward, &end, 2, 0.8f, 0.0f);
		break;
	}
	if (!res) {
		pThis->unk0x24++;
		if (pThis->unk0x24 > 2) {
			pThis->unk0x24 = 0;
			pThis->unk0x28++;
			if (pThis->unk0x28 > 2) {
				FUN_004221e4(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54, pThis->unk0x14.x, pThis->unk0x14.y, pThis->unk0x14.z);
				pThis->unk0x28 = 0;
			}
		}
	}
	else {
		pThis->unk0x28 = 0;
		towards.x = pThis->unk0x14.x - a->unk0x0c.x;
		towards.y = pThis->unk0x14.y - a->unk0x0c.y;
		towards.z = pThis->unk0x14.z - a->unk0x0c.z;
		remaining = FUN_008818a7(&towards);
		if (remaining < 40.0f) {
			if (remaining < 16.0f && pThis->unk0x20 != 1) {
				pThis->unk0x20 = 1;
				pThis->unk0x2c = 0.0f;
			}
			if (pThis->unk0x20 == 1) {
				towards.x = g_unk0x009ccb00->unk0x0c.x - a->unk0x0c.x;
				towards.y = g_unk0x009ccb00->unk0x0c.y - a->unk0x0c.y;
				towards.z = g_unk0x009ccb00->unk0x0c.z - a->unk0x0c.z;
				remaining = FUN_008818a7(&towards);
			}
			if (remaining < 4.0f) {
				g_unk0x009749b8 = 1;
				FUN_0042a1a0(g_unk0x05d50a14);
				FUN_0042a1a0(g_unk0x05d509c8);
				g_unk0x05de1d94 = a;
				FUN_004232a3(a->unk0x08, 1, 0.0f);
				pThis->unk0x20 = 2;
			}
		}
		else if (pThis->unk0x20) {
			pThis->unk0x20 = 0;
			pThis->unk0x2c = 0.0f;
		}
		if (pThis->unk0x2c > 120.0f) {
			pThis->unk0x2c = 0.0f;
			if (!pThis->unk0x20)
				pThis->unk0x20 = 1;
			else
				pThis->unk0x20 = 0;
		}
		offset.x = towards.x - upward.x;
		offset.y = towards.y - upward.y;
		offset.z = towards.z - upward.z;
		if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z < 0.1f)
			flag = 1;
		else {
			dot = upward.x * towards.x + upward.y * towards.y + upward.z * towards.z;
			newNormal.x = upward.x - dot * towards.x;
			newNormal.y = upward.y - dot * towards.y;
			newNormal.z = upward.z - dot * towards.z;
			FUN_00881810(&newNormal);
			vSide.x = newNormal.y * towards.z - newNormal.z * towards.y;
			vSide.y = newNormal.z * towards.x - newNormal.x * towards.z;
			vSide.z = newNormal.x * towards.y - newNormal.y * towards.x;
			a->unk0x0c.m[0][0] = vSide.x;
			a->unk0x0c.m[0][1] = vSide.y;
			a->unk0x0c.m[0][2] = vSide.z;
			a->unk0x0c.m[1][0] = newNormal.x;
			a->unk0x0c.m[1][1] = newNormal.y;
			a->unk0x0c.m[1][2] = newNormal.z;
			a->unk0x0c.m[2][0] = towards.x;
			a->unk0x0c.m[2][1] = towards.y;
			a->unk0x0c.m[2][2] = towards.z;
			COPY_VECTOR(a->unk0x0c, end);
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0077cf33
int FUN_0077cf33(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077c588* pThis = (struct sUnk0077c588*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0077cf4d
int FUN_0077cf4d(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0077c588* pThis = (struct sUnk0077c588*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0077cf89
int FUN_0077cf89(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0077c588* pThis = (struct sUnk0077c588*) a;

	*b = &pThis->unk0x20;
	return SAVED_SIZE(struct sUnk0077c588, unk0x20);
}

// FUNCTION: ISLAND2 0x0077cfae
int FUN_0077cfae(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0077c588* pThis = (struct sUnk0077c588*) a;

	memcpy(&pThis->unk0x20, b, SAVED_SIZE(struct sUnk0077c588, unk0x20));
	return 1;
}

// FUNCTION: ISLAND2 0x0077cfe7
struct sUnk0041abfe* FUN_0077cfe7(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0077c588* pThis;

	if (!c) {
		pThis = (struct sUnk0077c588*) FUN_0041c028(sizeof(struct sUnk0077c588), 1, FILE_NAME, 1451);
		pThis->unk0x00.unk0x04 = &g_unk0x0091bca8;
	}
	else
		pThis = (struct sUnk0077c588*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	COPY_POSITION(pThis->unk0x14, a);
	pThis->unk0x20 = 1;
	pThis->unk0x24 = 0;
	pThis->unk0x28 = 0;
	FUN_004232a3(a->unk0x08, 2, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0077d0b5
int FUN_0077d0b5(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077c588* pThis = (struct sUnk0077c588*) b;

	FUN_0042a0b0(g_unk0x05d50a18);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0077d0f4
int FUN_0077d0f4(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0077d0f4* pThis = (struct sUnk0077d0f4*) b;
	int ended;
	int newAnim;
	struct Vector3 diff;
	int nAnim;
	float time;

	nAnim = FUN_0042332b(a->unk0x08);
	if (c->unk0x18 < 256.0f && nAnim == 3) {
		time = FUN_0042333f(a->unk0x08);
		if (time < 10.0f)
			ended = FUN_0042336a(a->unk0x08, 1.0f);
	}
	else {
		ended = FUN_0042336a(a->unk0x08, 1.0f);
		if (ended) {
			if (c->unk0x18 < 256.0f)
				newAnim = 3;
			else
				newAnim = 1;
			if (nAnim != newAnim) {
				FUN_004232a3(a->unk0x08, newAnim, 0.0f);
				nAnim = newAnim;
			}
		}
	}
	if (nAnim == 3) {
		diff.x = g_unk0x009ccb00->unk0x0c.x - a->unk0x0c.x;
		diff.y = g_unk0x009ccb00->unk0x0c.y - a->unk0x0c.y;
		diff.z = g_unk0x009ccb00->unk0x0c.z - a->unk0x0c.z;
		a->unk0x50 = (float) atan2(diff.x, diff.z);
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0077d275
int FUN_0077d275(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077d0f4* pThis = (struct sUnk0077d0f4*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0077d28f
int FUN_0077d28f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0077d0f4* pThis = (struct sUnk0077d0f4*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0077d2cb
int FUN_0077d2cb(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0077d0f4* pThis = (struct sUnk0077d0f4*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x0077d2f0
int FUN_0077d2f0(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0077d0f4* pThis = (struct sUnk0077d0f4*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x0077d329
struct sUnk0041abfe* FUN_0077d329(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0077d0f4* pThis;

	if (!c) {
		pThis = (struct sUnk0077d0f4*) FUN_0041c028(sizeof(struct sUnk0077d0f4), 1, FILE_NAME, 1751);
		pThis->unk0x00.unk0x04 = &g_unk0x0091bcc0;
	}
	else
		pThis = (struct sUnk0077d0f4*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004232a3(a->unk0x08, 1, 0.0f);
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0077d3b6
int FUN_0077d3b6(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077d0f4* pThis = (struct sUnk0077d0f4*) b;

	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0077d3e6
int FUN_0077d3e6(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0077d3e6* pThis = (struct sUnk0077d3e6*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0077d400
int FUN_0077d400(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077d3e6* pThis = (struct sUnk0077d3e6*) b;

	return 1;
}

// Evidence: the factor 1.0 is in the code.
// FUNCTION: ISLAND2 0x0077d41a
int FUN_0077d41a(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0077d3e6* pThis = (struct sUnk0077d3e6*) b;
	unsigned int fogRange;
	int shade;
	int fog;
	int density;
	float width;
	float depth;

	a->unk0x60 |= 1;
	FUN_00429d00(&fog, &shade, &fogRange, &density);
	depth = FUN_0042a8b0();
	if (fogRange > depth || !fog)
		width = depth * 1.0f;
	else
		width = (float) fogRange;
	FUN_00422342(&a->unk0x0c, 0.0f, 0.0f, 0.0f, d->unk0x00.x, d->unk0x00.y, d->unk0x00.z, width, width * 0.8f, width);
	if (g_unk0x0091bcf0) {
		int light = (int) FUN_0042b1b0();

		FUN_0042b1a0(0);
		FUN_00429cf0(0, shade, fogRange, density);
		FUN_00862c10();
		if (g_unk0x0091bcf4)
			FUN_0042b080(a, b, c, d);
		FUN_00429cf0(fog, shade, fogRange, density);
		FUN_0042b1a0(light);
		FUN_00862c10();
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0077d57a
int FUN_0077d57a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0077d3e6* pThis = (struct sUnk0077d3e6*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x0077d59f
int FUN_0077d59f(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0077d3e6* pThis = (struct sUnk0077d3e6*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// FUNCTION: ISLAND2 0x0077d5d8
struct sUnk0041abfe* FUN_0077d5d8(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0077d3e6* pThis;

	if (!c) {
		pThis = (struct sUnk0077d3e6*) FUN_0041c028(sizeof(struct sUnk0077d3e6), 1, FILE_NAME, 2059);
		pThis->unk0x00.unk0x04 = &g_unk0x0091bcd8;
	}
	else
		pThis = (struct sUnk0077d3e6*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0077d652
int FUN_0077d652(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077d3e6* pThis = (struct sUnk0077d3e6*) b;

	FUN_0041c050(b);
	return 1;
}

// Unused space: 16 bytes, here n, k, j and i.
// FUNCTION: ISLAND2 0x0077d682
int FUN_0077d682(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0077d682* pThis = (struct sUnk0077d682*) b;
	int n;
	int next;
	struct Vector3 point;
	int status;
	int k;
	int j;
	int i;
	float angle;
	float turn;
	int hit;

	if (pThis->unk0x28 != 2) {
		hit = FUN_0087ba30(a, &turn, 576.0f, DEGREES(45));
		status = 0;
		if (status != pThis->unk0x28) {
			pThis->unk0x28 = status;
			FUN_004468e4(c->unk0x10, g_unk0x0091bd10[pThis->unk0x14][pThis->unk0x20], 0);
		}
		COPY_POSITION(point, a);
		angle = a->unk0x50;
		next = FUN_00447390(c->unk0x10, &point, &angle, &turn);
		point.y = FUN_00881a12(&point, 4.0f);
		if (point.y < g_unk0x05de1ca0) {
			FUN_004478a9(1, g_unk0x0091bd10[pThis->unk0x14][pThis->unk0x20], &point);
			point.y += 40.0f;
			pThis->unk0x28 = 2;
		}
		if (next == g_unk0x0091bd10[pThis->unk0x14][pThis->unk0x20] || next == -1) {
			pThis->unk0x20++;
			if (g_unk0x0091bd10[pThis->unk0x14][pThis->unk0x20] == -1)
				pThis->unk0x20 = 1;
			FUN_004468e4(c->unk0x10, g_unk0x0091bd10[pThis->unk0x14][pThis->unk0x20], 0);
		}
		COPY_VECTOR(a->unk0x0c, point);
		a->unk0x50 = angle;
		FUN_004220a1(&a->unk0x0c, a->unk0x4c, a->unk0x50, a->unk0x54);
		if (!strncmp(a->unk0x00, "CIT4", 4))
			a->unk0x0c.y += 4.0f;
		if (pThis->unk0x16)
			FUN_0042336a(a->unk0x08, 1.0f);
	}
	else {
		FUN_004478a9(1, g_unk0x0091bd10[pThis->unk0x14][pThis->unk0x20], &point);
		if (a->unk0x0c.y > point.y)
			a->unk0x0c.y -= 0.8f;
		else {
			a->unk0x0c.y = point.y;
			pThis->unk0x28 = 0;
			FUN_00447297(c->unk0x10, a, g_unk0x0091bd10[pThis->unk0x14][pThis->unk0x20]);
			FUN_00446e87(c->unk0x10, 1.0f);
			pThis->unk0x20++;
			if (g_unk0x0091bd10[pThis->unk0x14][pThis->unk0x20] == -1)
				pThis->unk0x20 = 1;
			FUN_004468e4(c->unk0x10, g_unk0x0091bd10[pThis->unk0x14][pThis->unk0x20], 0);
			pThis->unk0x28 = 0;
		}
	}
	FUN_0042ba00(&a->unk0x0c.position, 0, 3.0f, 0xffff00ff);
	if (g_unk0x05d50a5c == 1) {
		if (!pThis->unk0x28)
			FUN_00429ff0(pThis->unk0x1c, &a->unk0x0c.x);
		else
			FUN_0042a0b0(pThis->unk0x1c);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0077da2e
int FUN_0077da2e(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077d682* pThis = (struct sUnk0077d682*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x0077da48
int FUN_0077da48(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk0077d682* pThis = (struct sUnk0077d682*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x0077da84
int FUN_0077da84(struct sUnk0041abfe* a, void** b)
{
	struct sUnk0077d682* pThis = (struct sUnk0077d682*) a;

	*b = &pThis->unk0x20;
	return SAVED_SIZE(struct sUnk0077d682, unk0x20);
}

// FUNCTION: ISLAND2 0x0077daa9
int FUN_0077daa9(struct sUnk0041abfe* a, void* b)
{
	struct sUnk0077d682* pThis = (struct sUnk0077d682*) a;

	memcpy(&pThis->unk0x20, b, SAVED_SIZE(struct sUnk0077d682, unk0x20));
	return 1;
}

// FUNCTION: ISLAND2 0x0077dae2
struct sUnk0041abfe* FUN_0077dae2(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk0077dae2* pData = (struct sUnk0077dae2*) b;
	struct sUnk0044406e* info = a->unk0x5c;
	struct sUnk0077d682* pThis;

	if (!c) {
		pThis = (struct sUnk0077d682*) FUN_0041c028(sizeof(struct sUnk0077d682), 1, FILE_NAME, 2505);
		pThis->unk0x00.unk0x04 = &g_unk0x0091bcf8;
	}
	else
		pThis = (struct sUnk0077d682*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	pThis->unk0x28 = -1;
	pThis->unk0x14 = pData->unk0x00;
	pThis->unk0x1c = pData->unk0x08;
	pThis->unk0x18 = FUN_00446fc4(info->unk0x10);
	pThis->unk0x18 = SCALED(pThis->unk0x18, pData->unk0x04);
	FUN_00446e87(info->unk0x10, 1.0f);
	pThis->unk0x16 = pData->unk0x02;
	if (pThis->unk0x16)
		FUN_004232a3(a->unk0x08, pThis->unk0x16, 0.0f);
	pThis->unk0x20 = 1;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0077dc06
int FUN_0077dc06(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077d682* pThis = (struct sUnk0077d682*) b;

	FUN_0042a0b0(pThis->unk0x1c);
	FUN_0041c050(b);
	return 1;
}

// FUNCTION: ISLAND2 0x0077dc45
int FUN_0077dc45(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk0077dc45* pThis = (struct sUnk0077dc45*) b;
	int loop;
	int value;

	loop = 0;
	while (g_unk0x0091bd68[loop].unk0x00 > 0) {
		value = FUN_00411495(g_unk0x0091bd68[loop].unk0x00);
		switch (value) {
		case 1:
			FUN_004114b7(g_unk0x0091bd68[loop].unk0x00, 2);
			break;
		case 8:
			FUN_004114b7(g_unk0x0091bd68[loop].unk0x00, 2);
			break;
		}
		loop++;
	}
	return 2;
}

// FUNCTION: ISLAND2 0x0077dcf2
struct sUnk0041abfe* FUN_0077dcf2(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk0077dc45* pThis;

	if (!c) {
		pThis = (struct sUnk0077dc45*) FUN_0041c028(sizeof(struct sUnk0077dc45), 1, FILE_NAME, 2745);
		pThis->unk0x00.unk0x04 = &g_unk0x0091bd50;
	}
	else
		pThis = (struct sUnk0077dc45*) c;
	pThis->unk0x00.unk0x00 = 2;
	pThis->unk0x00.unk0x0c = 1;
	pThis->unk0x00.unk0x0e = 1;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x0077dd69
int FUN_0077dd69(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk0077dc45* pThis = (struct sUnk0077dc45*) b;

	FUN_0041c050(b);
	return 1;
}
