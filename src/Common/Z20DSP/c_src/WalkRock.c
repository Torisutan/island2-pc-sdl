#include <math.h>
#include <string.h>

#include "Common/Z20DSP/c_hdrs/WalkRock.h"
#include "Common/Z20DSP/c_hdrs/unk0066e6a0.h"
#include "Collision.h"
#include "Common/z22bip/c_hdrs/Init.h"
#include "F_CurveMgr.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SGGen.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk00881810.h"
#include "unk00881b60.h"
#include "unk008825b0.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z20DSP\\c_src\\WalkRock.c"

struct sUnk0041af55 g_unk0x008f9c18 = {FUN_006701f0, FUN_006706c9, 0, 0, FUN_00670722, FUN_006706fd};
int g_unk0x05d4de58;
int g_unk0x05d4de5c;

// Evidence: the first factor is loaded before the second, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x006701f0
int FUN_006701f0(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk006701f0* pThis = (struct sUnk006701f0*) b;
	int anim = 0;
	float swing;
	struct sUnk00401b8e* pActor = pThis->unk0x14;
	float tilt;
	float height = pThis->unk0x28;
	struct Vector3 up;
	struct Vector3 p2;
	struct Vector3 p1;
	int area;

	FUN_00429580(&g_unk0x00975e44[3]);
	switch (pThis->unk0x58) {
		case 0: {
			struct Vector3* pFrom = &a->unk0x0c.position;
			float dist2;
			struct Vector3* pTarget = &pThis->unk0x18->unk0x0c.position;
			float range = pThis->unk0x48;
			float dx;
			float dz;

			swing = pThis->unk0x64;
			dz = pFrom->z - pTarget->z;
			if (dz < range && -range < dz) {
				dx = pFrom->x - pTarget->x;
				if (dx < range && -range < dx) {
					dist2 = dx * dx + dz * dz;
					if (dist2 < pThis->unk0x4c) {
						pThis->unk0x58 = 1;
						anim = 9;
					}
				}
			}
			break;
		}
		case 1:
			swing = (float) ((pThis->unk0x44) * sin(pThis->unk0x5c));
			pThis->unk0x64 = swing;
			pThis->unk0x60 = (swing - pThis->unk0x44) * pThis->unk0x24;
			pThis->unk0x5c += PER_FRAME(DEGREES(3));
			if (pThis->unk0x5c > PI / 2) {
				FUN_0042a0b0(pThis->unk0x54);
				if (pActor) {
					if (pThis->unk0x20 == 0) {
						anim = 13;
						pThis->unk0x58 = 2;
					}
					else if (pThis->unk0x20 == 1) {
						anim = 16;
						pThis->unk0x58 = 2;
					}
					else {
						anim = 15;
						pThis->unk0x58 = 3;
						pThis->unk0x68 = pThis->unk0x50;
					}
				}
				else
					pThis->unk0x58 = 3;
			}
			else
				FUN_00429ff0(pThis->unk0x54, &a->unk0x0c.x);
			{
				struct Vector3 offset;
				struct Matrix4 matrix;
				struct Matrix4 tiltMat;
				struct Vector3 pos;

				pos.x = (pThis->unk0x38.x) * swing + pThis->unk0x2c.x;
				pos.z = (pThis->unk0x38.z) * swing + pThis->unk0x2c.z;
				offset.x = pThis->unk0x38.x * 8.0f;
				offset.z = pThis->unk0x38.z * 8.0f;
				area = a->unk0x64;
				p1.x = pos.x + offset.x;
				p1.z = pos.z + offset.z;
				p1.y = 30.0f;
				p1.y = FUN_00881b65(&p1, 4.0f, &area);
				area = a->unk0x64;
				p2.x = pos.x - offset.x;
				p2.z = pos.z - offset.z;
				p2.y = 30.0f;
				p2.y = FUN_00881b65(&p2, 4.0f, &area);
				a->unk0x64 = area;
				pos.y = (p1.y + p2.y) * 0.5f;
				tilt = (float) atan2(p2.y - p1.y, 16.0);
				FUN_004221e4(&matrix, 0.0f, a->unk0x50, tilt, pos.x, pos.y, pos.z);
				up.x = matrix.m[1][0];
				up.y = matrix.m[1][1];
				up.z = matrix.m[1][2];
				matrix.x += up.x * height;
				matrix.y += up.y * height;
				matrix.z += up.z * height;
				FUN_004221e4(&tiltMat, pThis->unk0x60, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
				FUN_004225e5(&a->unk0x0c, &matrix, &tiltMat);
			}
			break;
	}
	if (pActor) {
		if (anim)
			FUN_004232a3(pActor->unk0x08, anim, 0.0f);
		else {
			int done = FUN_0042336a(pActor->unk0x08, 1.0f);

			if (done) {
				if (pThis->unk0x58 == 3)
					FUN_004232a3(pActor->unk0x08, 15, 0.0f);
				else if (pThis->unk0x58 == 2) {
					FUN_004232a3(pActor->unk0x08, 15, 0.0f);
					pThis->unk0x58 = 3;
					pThis->unk0x68 = pThis->unk0x50;
				}
			}
		}
		FUN_004221e4(&pActor->unk0x0c, 0.0f, pThis->unk0x68, 0.0f, a->unk0x0c.x, height + a->unk0x0c.y, a->unk0x0c.z);
		pActor->unk0x64 = a->unk0x64;
	}
	FUN_00429580(0);
	return 1;
}

// FUNCTION: ISLAND2 0x006706c9
int FUN_006706c9(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk006701f0* pThis = (struct sUnk006701f0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006706e3
int FUN_006706e3(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk006701f0* pThis = (struct sUnk006701f0*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006706fd
int FUN_006706fd(struct sUnk0041abfe* a, void** b)
{
	struct sUnk006701f0* pThis = (struct sUnk006701f0*) a;

	*b = &pThis->unk0x58;
	return SAVED_SIZE(struct sUnk006701f0, unk0x58);
}

// FUNCTION: ISLAND2 0x00670722
int FUN_00670722(struct sUnk0041abfe* a, void* b)
{
	struct sUnk006701f0* pThis = (struct sUnk006701f0*) a;

	memcpy(&pThis->unk0x58, b, SAVED_SIZE(struct sUnk006701f0, unk0x58));
	return 1;
}

// FUNCTION: ISLAND2 0x0067075b
void FUN_0067075b()
{
	g_unk0x05d4de58 = 0;
	g_unk0x05d4de5c = 0;
}

// Unused space: one word that is not used, before pData.
// Evidence: the divisor is loaded before the value, which shows its parentheses (docs/matching.md).
// FUNCTION: ISLAND2 0x00670774
struct sUnk0041abfe* FUN_00670774(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	struct sUnk00670774* pData = (struct sUnk00670774*) b;
	float dist;
	struct Vector3 vec;
	float dot;
	struct sUnk006701f0* pThis;

	if (!c) {
		struct Vector3 pathPos;
		float pathTime;

		pThis = (struct sUnk006701f0*) FUN_0041c028(sizeof(struct sUnk006701f0), 1, FILE_NAME, 408);
		pThis->unk0x00.unk0x04 = &g_unk0x008f9c18;
		pThis->unk0x00.unk0x00 = d;
		pThis->unk0x00.unk0x0c = e;
		pThis->unk0x00.unk0x0e = f;
		COPY_POSITION(pThis->unk0x2c, a);
		pathTime = FUN_00882710(a);
		FUN_00882160(g_unk0x05d5037c, pathTime, &pathPos, 0, 0);
		pThis->unk0x38.x = pThis->unk0x2c.x - pathPos.x;
		pThis->unk0x38.y = pThis->unk0x2c.y - pathPos.y;
		pThis->unk0x38.z = pThis->unk0x2c.z - pathPos.z;
		FUN_00881810(&pThis->unk0x38);
		pThis->unk0x38.x *= -1.0f;
		pThis->unk0x38.y *= -1.0f;
		pThis->unk0x38.z *= -1.0f;
		pThis->unk0x28 = pData->unk0x08;
		pThis->unk0x24 = pThis->unk0x28 != 0.0f ? 1.0f / (pThis->unk0x28) : 0.0f;
		pThis->unk0x14 = pData->unk0x00;
		pThis->unk0x1c = pData->unk0x04;
		pThis->unk0x44 = pData->unk0x0c;
		pThis->unk0x48 = pData->unk0x10;
		pThis->unk0x4c = pThis->unk0x48 * pThis->unk0x48;
		pThis->unk0x18 = &g_unk0x00975e44[38];
		FUN_00881b9d(a->unk0x64, &vec);
		dot = vec.z * pThis->unk0x38.x + -vec.x * pThis->unk0x38.z;
		if (dot > 0.0f) {
			pThis->unk0x50 = a->unk0x50 + PI / 2;
			pThis->unk0x20 = 1;
			pThis->unk0x54 = g_unk0x05d4de5c ? g_unk0x05d4ddb4 : g_unk0x05d4ddb0;
			g_unk0x05d4de5c++;
		}
		else {
			pThis->unk0x50 = a->unk0x50 - PI / 2;
			pThis->unk0x20 = 0;
			pThis->unk0x54 = g_unk0x05d4de58 ? g_unk0x05d4ddbc : g_unk0x05d4ddb8;
			g_unk0x05d4de58++;
		}
	}
	else {
		pThis = (struct sUnk006701f0*) c;
		COPY_VECTOR(a->unk0x0c, pThis->unk0x2c);
	}
	if (pThis->unk0x14)
		FUN_004232a3(pThis->unk0x14->unk0x08, 15, 0.0f);
	pThis->unk0x5c = 0.0f;
	pThis->unk0x58 = 0;
	pThis->unk0x64 = 0.0f;
	pThis->unk0x68 = a->unk0x50;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x00670a91
void FUN_00670a91(struct sUnk00401b8e* a)
{
	int anim;
	struct sUnk00401b8e* pActor;
	struct sUnk006701f0* pThis;

	pThis = (struct sUnk006701f0*) FUN_0086d629(a->unk0x5c);
	pActor = pThis->unk0x14;
	if (pActor) {
		anim = FUN_0042332b(pActor->unk0x08);
		if (anim != 12)
			FUN_004232a3(pActor->unk0x08, 12, 0.0f);
	}
}
