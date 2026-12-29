#include <string.h>

#include "Collision.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "unk00401a20.h"
#include "unk00414d00.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00881810.h"

#include "Common/z40APO/c_hdrs/Brickbot.h"
#include "Common/z40APO/c_hdrs/unk006fb810.h"
#include "Common/z40APO/c_hdrs/unk006fba60.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\z40APO\\c_src\\Brickbot.c"

struct sUnk0041af55 g_unk0x009078f8 = {FUN_006fc540, FUN_006fd12c, FUN_006fd419, FUN_006fd13f, FUN_006fd188, FUN_006fd16a};
struct sUnk05d4fe58 g_unk0x05d4fe58[8];

// Moves the brickbots.
// Evidence: the double comparison of hitText. The code tests twice, here and in two other functions; the game loops write out TRUE as well.
// FUNCTION: ISLAND2 0x006fc540
int FUN_006fc540(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006fc540* pThis = (struct sUnk006fc540*) b;
	struct Vector3 pos;
	struct Vector3 moveDir;
	struct Vector3 point;
	struct Vector3 dir;
	char i;
	struct Vector3 positions[8];
	char* hitText;
	struct Vector3 firstPos;
	struct Vector3 contact;
	struct Vector3 norm;

	firstPos.x = 38.6f;
	firstPos.y = 64.5f;
	firstPos.z = 54.1f;
	for (i = 0; i < 8; i++) {
		COPY_POSITION(positions[i], g_unk0x05d4fe58[i].unk0x00);
	}
	for (i = 0; i < 8; i++) {
		if (!g_unk0x05d5001c) {
			if (!g_unk0x05d4fe58[i].unk0x24) {
				COPY_POSITION(pos, &g_unk0x00975e44[6]);
				if (!g_unk0x05d4fe58[i].unk0x18) {
					if (pos.y > 500.0f) {
						g_unk0x05d4fe58[i].unk0x18 = 1;
						COPY_VECTOR(g_unk0x05d4fe58[i].unk0x00->unk0x0c, firstPos);
						COPY_POSITION(g_unk0x05d4fe58[i].unk0x04, &g_unk0x00975e44[6]);
						FUN_004299c0(g_unk0x05d4fe58[i].unk0x14, 2, 1, 1);
					}
					else {
						g_unk0x05d4fe58[i].unk0x00->unk0x60 &= ~2;
						FUN_004299c0(g_unk0x05d4fe58[i].unk0x14, 1, 1, 1);
					}
				}
				else {
					COPY_POSITION(point, g_unk0x05d4fe58[i].unk0x00);
					dir.x = point.x - g_unk0x05d4fe58[i].unk0x04.x;
					dir.y = point.y - g_unk0x05d4fe58[i].unk0x04.y;
					dir.z = point.z - g_unk0x05d4fe58[i].unk0x04.z;
					g_unk0x05d4fe58[i].unk0x1c += PER_FRAME(1.0f);
					if (g_unk0x05d4fe58[i].unk0x1c >= 30.0f) {
						g_unk0x05d4fe58[i].unk0x20 += 1.0f;
						g_unk0x05d4fe58[i].unk0x1c = 0.0f;
					}
					if (g_unk0x05d4fe58[i].unk0x20 >= 30.0f) {
						g_unk0x05d4fe58[i].unk0x18 = 0;
						g_unk0x05d4fe58[i].unk0x1c = 0.0f;
						g_unk0x05d4fe58[i].unk0x20 = 0.0f;
					}
					else {
						if ((int) g_unk0x05d4fe58[i].unk0x20 % 3 == 0 && g_unk0x05d4fe58[i].unk0x1c == 0.0f && pos.y - 100.0f > point.y) {
							COPY_POSITION(g_unk0x05d4fe58[i].unk0x04, &g_unk0x00975e44[6]);
						}
						FUN_00881810(&dir);
						dir.x = -PER_FRAME(2.0f) * dir.x;
						dir.y = -PER_FRAME(2.0f) * dir.y;
						dir.z = -PER_FRAME(2.0f) * dir.z;
						point.x += dir.x;
						point.y += dir.y;
						point.z += dir.z;
						g_unk0x05d4fe58[i].unk0x00->unk0x50 += PER_FRAME(0.3f);
						FUN_004221e4(&g_unk0x05d4fe58[i].unk0x00->unk0x0c, g_unk0x05d4fe58[i].unk0x00->unk0x4c, g_unk0x05d4fe58[i].unk0x00->unk0x50, g_unk0x05d4fe58[i].unk0x00->unk0x54, point.x, point.y, point.z);
					}
				}
			}
			else {
				FUN_004299a0(g_unk0x05d4fe58[i].unk0x10, &g_unk0x05d4fe58[i].unk0x00->unk0x0c);
				g_unk0x05d4fe58[i].unk0x1c += PER_FRAME(1.0f);
				if (g_unk0x05d4fe58[i].unk0x1c >= 30.0f) {
					FUN_004299c0(g_unk0x05d4fe58[i].unk0x10, 1, 1, 1);
					g_unk0x05d4fe58[i].unk0x00->unk0x60 = 2;
					g_unk0x05d4fe58[i].unk0x24 = 0;
					g_unk0x05d4fe58[i].unk0x18 = 0;
					g_unk0x05d4fe58[i].unk0x1c = 0.0f;
					g_unk0x05d4fe58[i].unk0x20 = 0.0f;
					COPY_VECTOR(g_unk0x05d4fe58[i].unk0x00->unk0x0c, firstPos);
				}
			}
		}
	}
	for (i = 0; i < 8; i++) {
		if (!g_unk0x05d4fe58[i].unk0x24) {
			COPY_POSITION(pos, g_unk0x05d4fe58[i].unk0x00);
			moveDir.x = positions[i].x - pos.x;
			moveDir.y = positions[i].y - pos.y;
			moveDir.z = positions[i].z - pos.z;
			hitText = (char*) FUN_00428210(g_unk0x05d4fe58[i].unk0x00, &pos, &moveDir, &norm, &contact, 3, 1.2f, 1.2f);
			if ((hitText == NULL) == FALSE && strnicmp(hitText, "BB", 2) && strnicmp(hitText, "RC", 2) && strnicmp(hitText, "OGEL", 4)) {
				FUN_004299c0(g_unk0x05d4fe58[i].unk0x10, 2, 1, 1);
				g_unk0x05d4fe58[i].unk0x00->unk0x60 &= ~2;
				g_unk0x05d4fe58[i].unk0x24 = 1;
				g_unk0x05d4fe58[i].unk0x20 = 0.0f;
				g_unk0x05d4fe58[i].unk0x1c = 0.0f;
			}
		}
	}
	if (g_unk0x05d4fe58[0].unk0x00->unk0x0c.y > 500.0f) {
		COPY_POSITION(point, g_unk0x05d4fe58[0].unk0x00);
		FUN_00429ff0(g_unk0x05d4fd68, &point.x);
	}
	if (g_unk0x05d4fe58[1].unk0x00->unk0x0c.y > 500.0f) {
		COPY_POSITION(point, g_unk0x05d4fe58[1].unk0x00);
		FUN_00429ff0(g_unk0x05d4fd70, &point.x);
	}
	if (g_unk0x05d4fe58[2].unk0x00->unk0x0c.y > 500.0f) {
		COPY_POSITION(point, g_unk0x05d4fe58[2].unk0x00);
		FUN_00429ff0(g_unk0x05d4fd6c, &point.x);
	}
	if (g_unk0x05d4fe58[3].unk0x00->unk0x0c.y > 500.0f) {
		COPY_POSITION(point, g_unk0x05d4fe58[3].unk0x00);
		FUN_00429ff0(g_unk0x05d4fd78, &point.x);
	}
	if (g_unk0x05d4fe58[4].unk0x00->unk0x0c.y > 500.0f) {
		COPY_POSITION(point, g_unk0x05d4fe58[4].unk0x00);
		FUN_00429ff0(g_unk0x05d4fd74, &point.x);
	}
	if (g_unk0x05d4fe58[5].unk0x00->unk0x0c.y > 500.0f) {
		COPY_POSITION(point, g_unk0x05d4fe58[5].unk0x00);
		FUN_00429ff0(g_unk0x05d4fd80, &point.x);
	}
	if (g_unk0x05d4fe58[6].unk0x00->unk0x0c.y > 500.0f) {
		COPY_POSITION(point, g_unk0x05d4fe58[6].unk0x00);
		FUN_00429ff0(g_unk0x05d4fd7c, &point.x);
	}
	if (g_unk0x05d4fe58[7].unk0x00->unk0x0c.y > 500.0f) {
		COPY_POSITION(point, g_unk0x05d4fe58[7].unk0x00);
		FUN_00429ff0(g_unk0x05d4fd84, &point.x);
	}
	return 1;
}

// FUNCTION: ISLAND2 0x006fd12c
int FUN_006fd12c(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006fc540* pThis = (struct sUnk006fc540*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006fd13f
int FUN_006fd13f(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006fc540* pThis = (struct sUnk006fc540*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

// FUNCTION: ISLAND2 0x006fd16a
int FUN_006fd16a(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006fc540* pThis = (struct sUnk006fc540*) a;

	*b = &pThis->unk0x15;
	return sizeof(pThis->unk0x15);
}

// FUNCTION: ISLAND2 0x006fd188
int FUN_006fd188(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006fc540* pThis = (struct sUnk006fc540*) a;

	memcpy(&pThis->unk0x15, b, sizeof(pThis->unk0x15));
	return 1;
}

// Evidence: ten actors are stored in the array of eight. The last two land in the asteroids, which are filled later.
// FUNCTION: ISLAND2 0x006fd1b0
struct sUnk0041abfe* FUN_006fd1b0(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk006fc540* pThis;
	struct Vector3 start;

	start.x = 38.6f;
	start.y = 3000.0f;
	start.z = 54.1f;
	if (!c) {
		int i;

		pThis = (struct sUnk006fc540*) FUN_0041c028(sizeof(struct sUnk006fc540), 1, FILE_NAME, 350);
		pThis->unk0x00.unk0x04 = &g_unk0x009078f8;
		g_unk0x05d4fe58[0].unk0x00 = &g_unk0x00975e44[69];
		g_unk0x05d4fe58[1].unk0x00 = &g_unk0x00975e44[70];
		g_unk0x05d4fe58[2].unk0x00 = &g_unk0x00975e44[71];
		g_unk0x05d4fe58[3].unk0x00 = &g_unk0x00975e44[72];
		g_unk0x05d4fe58[4].unk0x00 = &g_unk0x00975e44[73];
		g_unk0x05d4fe58[5].unk0x00 = &g_unk0x00975e44[74];
		g_unk0x05d4fe58[6].unk0x00 = &g_unk0x00975e44[75];
		g_unk0x05d4fe58[7].unk0x00 = &g_unk0x00975e44[76];
		for (i = 0; i < 8; i++) {
			COPY_VECTOR(g_unk0x05d4fe58[i].unk0x00->unk0x0c, start);
			COPY_POSITION(g_unk0x05d4fe58[i].unk0x04, &g_unk0x00975e44[6]);
			g_unk0x05d4fe58[i].unk0x10 = FUN_00429980("botexpl01.par", 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 1, 1);
			g_unk0x05d4fe58[i].unk0x14 = FUN_00429900("rocket01.par", &g_unk0x05d4fe58[i].unk0x00->unk0x0c, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2, 1, 1);
			g_unk0x05d4fe58[i].unk0x18 = 1;
			g_unk0x05d4fe58[i].unk0x1c = 0.0f;
			g_unk0x05d4fe58[i].unk0x20 = i * 3.0f;
			g_unk0x05d4fe58[i].unk0x24 = 0;
		}
	}
	else
		pThis = (struct sUnk006fc540*) c;
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006fd419
int FUN_006fd419(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006fc540* pThis = (struct sUnk006fc540*) b;

	FUN_0041c050(b);
	return 1;
}
