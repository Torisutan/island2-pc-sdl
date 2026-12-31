#include <math.h>
#include <string.h>

#include "Restored.h"
#include "Collision.h"
#include "Common/Z18MMP/c_hdrs/GameLoop.h"
#include "Common/Z18MMP/c_hdrs/unk00654a00.h"
#include "Common/Z18MMP/c_hdrs/unk0065c2b0.h"
#include "Common/Z18MMP/c_hdrs/Walk.h"
#include "FileLayout.h"
#include "SDAnim.h"
#include "SDMem2.h"
#include "SDPad.h"
#include "SDText.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041b4e0.h"
#include "unk0041dcc0.h"
#include "unk0041df20.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk004296d0.h"
#include "unk0042a870.h"
#include "unk00881810.h"
#include "unset.h"

// The path the original was compiled at, as its allocations have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\Common\\Z18MMP\\c_src\\Walk.c"

float g_unk0x008f61b0 = -0.9f;
unsigned char g_unk0x05d4dc98;
int g_unk0x05d4dc9c;
int g_unk0x05d4dca0;
int g_unk0x05d4dca4;
struct sUnk0041af55 g_unk0x008f61b8 = {FUN_00654f70, FUN_006580e2, FUN_006582b3, FUN_006580fc, FUN_0065815d, FUN_00658138};

// They have said that the rock is dangerous.
static int warned;

// Evidence: the 0.0 that is added to z is in the code.
// FUNCTION: ISLAND2 0x00654f70
int FUN_00654f70(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct sUnk0044406e* c, int d)
{
	struct sUnk00654f70* pThis = (struct sUnk00654f70*) b;
	struct Vector3 velocity;
	struct Vector3 point;
	int endSound;
	struct Vector3 vPos;
	int soundId;
	struct Vector3 dirMove;
	float moveSpeed = UNSET_FLOAT;
	struct sUnk00401b8e* bHit;
	struct sUnk0041f9c9 stick;
	struct Vector3 side;
	int pressed;
	float rate;
	struct Vector3 view;
	struct Vector3 front;
	struct Vector3 look = UNSET_VECTOR;
	unsigned char flags;

	point.x = 0.0f;
	point.y = 0.0f;
	point.z = 25.0f;
	FUN_00429ff0(g_unk0x05d4dbe8, &point.x);
	point.z = 180.0f;
	FUN_00429ff0(g_unk0x05d4dc80, &point.x);
	COPY_POSITION(vPos, a);
	velocity = pThis->unk0x1c;
	COPY_ROW(front, a->unk0x0c, 2);
	front.y = 0.0f;
	FUN_00881810(&front);
	COPY_ROW(side, a->unk0x0c, 0);
	side.y = 0.0f;
	FUN_00881810(&side);
	if (vPos.z >= 50.0f && !pThis->unk0x3c) {
		FUN_00429ee0(g_unk0x05d4db98);
		pThis->unk0x3c = 1;
	}
	pressed = g_unk0x00975e7c;
	stick = g_unk0x00975e88;
	dirMove.x = 0.0f;
	dirMove.y = 0.0f;
	dirMove.z = 0.0f;
	stick.unk0x04 = 0;
	stick.unk0x08 = 0;
	if (stick.unk0x00 & 1) {
		if (stick.unk0x00 & 4) {
			stick.unk0x04 = -1;
			stick.unk0x08 = -1;
		}
		else if (stick.unk0x00 & 8) {
			stick.unk0x04 = -1;
			stick.unk0x08 = 1;
		}
		else
			stick.unk0x04 = -1;
	}
	else if (stick.unk0x00 & 2) {
		if (stick.unk0x00 & 4) {
			stick.unk0x04 = 1;
			stick.unk0x08 = -1;
		}
		else if (stick.unk0x00 & 8) {
			stick.unk0x04 = 1;
			stick.unk0x08 = 1;
		}
		else
			stick.unk0x04 = 1;
	}
	else if (stick.unk0x00 & 4)
		stick.unk0x08 = -1;
	else if (stick.unk0x00 & 8)
		stick.unk0x08 = 1;
	view = g_unk0x009ccb18.unk0x24;
	view.y = 0.0f;
	FUN_00881810(&view);
	dirMove.x += stick.unk0x04 * view.x;
	dirMove.z += stick.unk0x04 * view.z;
	view = g_unk0x009ccb18.unk0x3c;
	view.y = 0.0f;
	FUN_00881810(&view);
	dirMove.x += -stick.unk0x08 * view.x;
	dirMove.z += -stick.unk0x08 * view.z;
	if (vPos.z > 200.0f) {
		if (vPos.x < -4.0f)
			vPos.x = -4.0f;
		if (vPos.x > 4.0f)
			vPos.x = 4.0f;
	}
	if (!pThis->unk0x28 && FUN_00411495(254) & 0x4000) {
		static const char* const danger[] = {"ADSGMM04", "ADSGMM05"};

		if (!warned)
			RestoredTalk(g_unk0x05d4db18, danger, 2);
		warned = 1;
		pThis->unk0x28 = 10;
	}
	else if (!(FUN_00411495(254) & 0x4000))
		warned = 0;
	if (pThis->unk0x28 != 5 && pThis->unk0x28 != 6 && FUN_00411495(255) & 0x2000 && !(FUN_00411495(253) & 0x2000)) {
		pThis->unk0x28 = 5;
		FUN_0041153b(255, 0x4000);
		FUN_00421c4d(g_unk0x05d4db18, "ADSGMM02", &soundId);
		FUN_00421c4d(g_unk0x05d4db18, "ADSGMM13", &endSound);
		FUN_0041dd01(soundId, endSound);
	}
	if (pThis->unk0x28 != 4 && pThis->unk0x28 != 8 && pThis->unk0x28 != 11 && pThis->unk0x28 != 9) {
		float nearest;
		struct Vector3 there;
		int alive;
		struct sUnk00401b8e* pActor;
		float dist;
		char what;
		struct Vector3 diff;

		pActor = 0;
		nearest = 2.88f;
		what = 0;
		COPY_VECTOR(there, g_unk0x00975e44[123].unk0x0c);
		diff.x = there.x - vPos.x;
		diff.y = there.y - vPos.y;
		diff.z = there.z - vPos.z;
		dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
		if (dist < nearest) {
			nearest = dist;
			pActor = &g_unk0x00975e44[123];
			what = 1;
		}
		COPY_VECTOR(there, g_unk0x00975e44[124].unk0x0c);
		diff.x = there.x - vPos.x;
		diff.y = there.y - vPos.y;
		diff.z = there.z - vPos.z;
		dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
		if (dist < nearest) {
			nearest = dist;
			pActor = &g_unk0x00975e44[124];
			what = 2;
		}
		COPY_VECTOR(there, g_unk0x00975e44[125].unk0x0c);
		diff.x = there.x - vPos.x;
		diff.y = there.y - vPos.y;
		diff.z = there.z - vPos.z;
		dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
		if (dist < nearest) {
			nearest = dist;
			pActor = &g_unk0x00975e44[125];
			what = 3;
		}
		if (g_unk0x00975e44[122].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[122].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[122].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[122];
					what = 0;
				}
			}
		}
		if (g_unk0x00975e44[126].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[126].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[126].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[126];
					what = 4;
				}
			}
		}
		if (g_unk0x00975e44[127].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[127].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[127].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[127];
					what = 5;
				}
			}
		}
		if (g_unk0x00975e44[128].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[128].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[128].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[128];
					what = 6;
				}
			}
		}
		if (g_unk0x00975e44[129].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[129].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[129].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[129];
					what = 7;
				}
			}
		}
		if (g_unk0x00975e44[130].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[130].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[130].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[130];
					what = 8;
				}
			}
		}
		if (g_unk0x00975e44[131].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[131].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[131].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[131];
					what = 9;
				}
			}
		}
		if (g_unk0x00975e44[132].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[132].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[132].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[132];
					what = 10;
				}
			}
		}
		if (g_unk0x00975e44[133].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[133].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[133].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[133];
					what = 11;
				}
			}
		}
		if (g_unk0x00975e44[134].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[134].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[134].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[134];
					what = 12;
				}
			}
		}
		if (g_unk0x00975e44[135].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[135].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[135].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[135];
					what = 13;
				}
			}
		}
		if (g_unk0x00975e44[136].unk0x60 & 2) {
			alive = FUN_0042332b(g_unk0x00975e44[136].unk0x08) == 90;
			if (alive) {
				COPY_VECTOR(there, g_unk0x00975e44[136].unk0x0c);
				diff.x = there.x - vPos.x;
				diff.y = there.y - vPos.y;
				diff.z = there.z - vPos.z;
				dist = (float) sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
				if (dist < nearest) {
					nearest = dist;
					pActor = &g_unk0x00975e44[136];
					what = 14;
				}
			}
		}
		if (pActor) {
			int random = (int) FUN_004209ae(FUN_0041df61()) % 3;

			switch (random) {
			case 0:
				FUN_0042a1a0(g_unk0x05d4dc30);
				break;
			case 1:
				FUN_0042a1a0(g_unk0x05d4dc34);
				break;
			case 2:
				FUN_0042a1a0(g_unk0x05d4dc38);
				break;
			}
			switch (what) {
			case 1:
				FUN_00429ff0(g_unk0x05d4dba0, &pActor->unk0x0c.x);
				break;
			case 2:
				FUN_00429ff0(g_unk0x05d4db9c, &pActor->unk0x0c.x);
				break;
			case 3:
				FUN_00429ff0(g_unk0x05d4dbb8, &pActor->unk0x0c.x);
				break;
			}
			FUN_004232a3(a->unk0x08, 80, 0.0f);
			pThis->unk0x28 = 4;
			pThis->unk0x30 = pActor;
			if ((g_unk0x05d4db94 += 24.0f) > 145.0f)
				g_unk0x05d4db94 = 145.0f;
		}
	}
	if (g_unk0x00975e7c & 0x40 && !pThis->unk0x28) {
		int button = FUN_00411495(252);

		if (FUN_0065c639(button) && !(FUN_00411495(254) & button) && !(FUN_00411495(253) & button)) {
			struct Vector3 delta;
			struct Vector3 place;
			struct Vector3 heading;

			COPY_POSITION(place, FUN_0065c4ca(button));
			COPY_ROW(heading, FUN_0065c4ca(button)->unk0x0c, 2);
			delta.x = vPos.x - place.x;
			delta.y = vPos.y - place.y;
			delta.z = vPos.z - place.z;
			pThis->unk0x2c = button;
			pThis->unk0x34 = FUN_0065c639(button);
			pThis->unk0x28 = 1;
		}
	}
	if (pThis->unk0x28 == 4) {
		struct Vector3 there;
		struct Vector3 delta;
		int ended;
		struct Vector3 heading;

		ended = FUN_0042336a(a->unk0x08, 2.5f);
		if (ended) {
			pThis->unk0x28 = 0;
			FUN_004232a3(a->unk0x08, 58, 0.0f);
			pThis->unk0x18 = 0;
			pThis->unk0x19 = 58;
		}
		COPY_POSITION(there, pThis->unk0x30);
		COPY_ROW(heading, a->unk0x0c, 2);
		delta.x = vPos.x - there.x;
		delta.z = vPos.z - there.z;
		delta.y = 0.0f;
		FUN_00881810(&delta);
		pThis->unk0x1c.x = delta.x * 0.64f;
		pThis->unk0x1c.z = delta.z * 0.64f;
		if (heading.x * delta.x + heading.y * delta.y + heading.z * delta.z >= 0.0f) {
			look.x = delta.x * 0.64f;
			look.z = delta.z * 0.64f;
		}
		else {
			look.x = delta.x * -0.64f;
			look.z = delta.z * -0.64f;
		}
	}
	else if (pThis->unk0x28 == 5) {
		struct Vector3 toTarget;
		struct Vector3 place;
		float dot;
		float dist;

		COPY_VECTOR(place, g_unk0x00975e44[10].unk0x0c);
		look.x = place.x - vPos.x;
		look.z = place.z - vPos.z;
		look.y = 0.0f;
		toTarget = look;
		FUN_00881810(&toTarget);
		place.z -= 8.0f;
		FUN_0041153b(253, 0x4000);
		dirMove.x = place.x - vPos.x;
		dirMove.z = place.z - vPos.z;
		dirMove.y = 0.0f;
		dist = (float) sqrt(dirMove.x * dirMove.x + dirMove.y * dirMove.y + dirMove.z * dirMove.z);
		dot = front.x * toTarget.x + front.y * toTarget.y + front.z * toTarget.z;
		if (dist < 0.8f && dot > 0.95f) {
			pThis->unk0x28 = 6;
			FUN_004232a3(a->unk0x08, 71, 0.0f);
			COPY_POSITION(point, a);
			g_unk0x00975e44[115].unk0x60 &= ~2;
			g_unk0x00975e44[116].unk0x60 &= ~2;
		}
		else {
			FUN_00881810(&dirMove);
			pThis->unk0x1c.x = dirMove.x * 0.32f;
			pThis->unk0x1c.z = dirMove.z * 0.32f;
		}
	}
	else if (pThis->unk0x28 == 6) {
		int frame;
		int ended = FUN_0042336a(a->unk0x08, 1.0f);

		frame = (int) FUN_0042333f(a->unk0x08);
		if (frame > 24) {
			g_unk0x00975e44[94].unk0x60 &= ~2;
			FUN_0041153b(253, 0x2000);
		}
		if (ended) {
			pThis->unk0x28 = 7;
			FUN_004232a3(a->unk0x08, 81, 0.0f);
			FUN_0041158c(255, 0x4000);
			FUN_0042a1a0(g_unk0x05d4dbb0);
		}
		pThis->unk0x1c.x = 0.0f;
		pThis->unk0x1c.y = 0.0f;
		pThis->unk0x1c.z = 0.0f;
		look.x = 0.0f;
		look.y = 0.0f;
		look.z = 8.0f;
	}
	else if (pThis->unk0x28 == 7) {
		int ended = FUN_0042336a(a->unk0x08, 1.0f);

		if (ended) {
			FUN_0041158c(253, 0x4000);
			pThis->unk0x28 = 0;
			FUN_004232a3(a->unk0x08, 58, 0.0f);
			pThis->unk0x18 = 0;
			pThis->unk0x19 = 58;
		}
		pThis->unk0x1c.x = 0.0f;
		pThis->unk0x1c.y = 0.0f;
		pThis->unk0x1c.z = -0.4f;
		look.x = 0.0f;
		look.y = 0.0f;
		look.z = -8.0f;
	}
	else if (pThis->unk0x28 == 1) {
		struct Vector3 toTarget;
		struct Vector3 place;
		float dot;
		float dist;
		struct Vector3 heading;

		COPY_POSITION(place, pThis->unk0x34);
		COPY_ROW(heading, FUN_0065c4ca(pThis->unk0x2c)->unk0x0c, 2);
		look.x = place.x - vPos.x;
		look.z = place.z - vPos.z;
		look.y = 0.0f;
		toTarget = look;
		FUN_00881810(&toTarget);
		place.x += heading.x * 4.0f;
		place.z += heading.z * 4.0f;
		dirMove.x = place.x - vPos.x;
		dirMove.z = place.z - vPos.z;
		dirMove.y = 0.0f;
		dist = (float) sqrt(dirMove.x * dirMove.x + dirMove.y * dirMove.y + dirMove.z * dirMove.z);
		dot = front.x * toTarget.x + front.y * toTarget.y + front.z * toTarget.z;
		if (dist < 0.8f && dot > 0.95f) {
			pThis->unk0x28 = 2;
			pThis->unk0x19 = 4;
			FUN_004232a3(a->unk0x08, 77, 0.0f);
			FUN_00429ff0(g_unk0x05d4dc24, &a->unk0x0c.x);
		}
		else {
			FUN_00881810(&dirMove);
			pThis->unk0x1c.x = dirMove.x * 0.32f;
			pThis->unk0x1c.z = dirMove.z * 0.32f;
		}
	}
	else if (pThis->unk0x28 == 2) {
		int ended;

		pThis->unk0x1c.x = 0.0f;
		pThis->unk0x1c.z = 0.0f;
		ended = FUN_0042336a(a->unk0x08, 1.5f);
		if (ended) {
			FUN_0041153b(254, pThis->unk0x2c);
			pThis->unk0x28 = 3;
		}
	}
	else if (pThis->unk0x28 == 3) {
		struct Vector3 toTarget;
		struct Vector3 place;
		float dot;
		float dist;
		struct Vector3 heading;

		COPY_POSITION(place, pThis->unk0x34);
		COPY_ROW(heading, FUN_0065c4ca(pThis->unk0x2c)->unk0x0c, 2);
		look.x = place.x - vPos.x;
		look.z = place.z - vPos.z;
		look.y = 0.0f;
		toTarget = look;
		FUN_00881810(&toTarget);
		place.x += heading.x * 8.0f;
		place.z += heading.z * 8.0f;
		dirMove.x = place.x - vPos.x;
		dirMove.z = place.z - vPos.z;
		dirMove.y = 0.0f;
		dist = (float) sqrt(dirMove.x * dirMove.x + dirMove.y * dirMove.y + dirMove.z * dirMove.z);
		dot = front.x * toTarget.x + front.y * toTarget.y + front.z * toTarget.z;
		if (dist < 1.6f && dot > 0.95f) {
			pThis->unk0x28 = 0;
			FUN_004232a3(a->unk0x08, 58, 0.0f);
			pThis->unk0x18 = 0;
			pThis->unk0x19 = 58;
		}
		else {
			FUN_00881810(&dirMove);
			pThis->unk0x1c.x = dirMove.x * 0.32f;
			pThis->unk0x1c.z = dirMove.z * 0.32f;
		}
	}
	else if (pThis->unk0x28 == 8) {
		int ended = FUN_0042336a(a->unk0x08, 1.0f);

		if (ended)
			pThis->unk0x28 = 9;
	}
	else if (pThis->unk0x28 == 11) {
		int ended = FUN_0042332b(a->unk0x08);

		ended = FUN_0042336a(a->unk0x08, 1.0f);
		if (ended)
			pThis->unk0x28 = 9;
	}
	else if (pThis->unk0x28 == 9) {
		struct Vector3 ray;
		struct Vector3 outVec;
		struct Vector3 from;
		struct Vector3 contact;

		COPY_VECTOR(vPos, g_unk0x00975e44[10].unk0x0c);
		vPos.z -= 8.0f;
		from = vPos;
		ray.x = 0.0f;
		ray.y = -40.0f;
		ray.z = 0.0f;
		bHit = FUN_00428210(a, &from, &ray, &outVec, &contact, 3, 0.8f, 4.8f);
		vPos.y = contact.y;
		pThis->unk0x28 = 7;
		FUN_004232a3(a->unk0x08, 81, 0.0f);
		FUN_0041153b(253, 0x4000);
	}
	else if (pThis->unk0x28 == 10) {
		pThis->unk0x1c.x = dirMove.x * 0.32f;
		if (vPos.x < -4.0f)
			vPos.x = -4.0f;
		if (vPos.x > 4.0f)
			vPos.x = 4.0f;
		pThis->unk0x1c.z = g_unk0x008f61b0;
	}
	else {
		pThis->unk0x2c = 0;
		pThis->unk0x34 = 0;
		pThis->unk0x1c.x = dirMove.x * 0.32f;
		pThis->unk0x1c.z = dirMove.z * 0.32f;
	}
	if (FUN_00411495(254) & 0x4000 && pThis->unk0x28 != 8 && pThis->unk0x28 != 9) {
		struct Vector3 slab;
		struct Vector3 place;

		COPY_VECTOR(place, g_unk0x00975e44[83].unk0x0c);
		if ((float) fabs(place.z - vPos.z) < 3.2f && !g_unk0x05d4dc9c) {
			pThis->unk0x28 = 8;
			pThis->unk0x1c.x = 0.0f;
			pThis->unk0x1c.y = 0.0f;
			pThis->unk0x1c.z = 0.0f;
			FUN_004232a3(a->unk0x08, 85, 0.0f);
			static const char* const queen[] = {"ADSGMM15"};

			FUN_00421c4d(g_unk0x05d4db18, "ADSGMM14", &soundId);
			FUN_0041dd01(soundId, -1);
			RestoredTalk(g_unk0x05d4db18, queen, 1);
		}
		if ((float) fabs(vPos.x + pThis->unk0x1c.x) >= (float) fabs(4.4)) {
			pThis->unk0x28 = 11;
			pThis->unk0x1c.x = 0.0f;
			FUN_004232a3(a->unk0x08, 80, 0.0f);
		}
		COPY_VECTOR(slab, g_unk0x00975e44[114].unk0x0c);
		if (slab.z + 0.0f > vPos.z) {
			g_unk0x05d4dc9c = 1;
			if (slab.y > 8.47f)
				slab.y -= PER_FRAME(0.4f);
			else {
				slab.y = 8.47f;
				FUN_0041153b(253, 0x4000);
				if (!(a->unk0x60 & 2))
					FUN_0041153b(252, 0x4000);
			}
			if (slab.z + 8.0f > vPos.z) {
				pThis->unk0x18 = 5;
				pThis->unk0x1c.x = 0.0f;
				pThis->unk0x1c.y = 0.0f;
				pThis->unk0x1c.z = 0.0f;
				if (FUN_0042332b(a->unk0x08) == 91 && FUN_0042352a(a->unk0x08, 1.5f))
					a->unk0x60 &= ~2;
			}
			COPY_VECTOR(g_unk0x00975e44[114].unk0x0c, slab);
		}
	}
	{
		struct Vector3 ray;
		struct Vector3 outVec;
		struct Vector3 from;
		struct Vector3 contact;

		from = vPos;
		from.y += 2.8f;
		ray.x = PER_FRAME(pThis->unk0x1c.x);
		ray.y = 0.0f;
		ray.z = PER_FRAME(pThis->unk0x1c.z);
		bHit = FUN_00428210(a, &from, &ray, &outVec, &contact, 3, 1.2f, 1.2f);
		if (bHit) {
			float dot;
			struct Vector3 move;

			move.x = pThis->unk0x1c.x;
			move.y = 0.0f;
			move.z = pThis->unk0x1c.z;
			dot = outVec.x * move.x + outVec.y * move.y + outVec.z * move.z;
			pThis->unk0x1c.x -= outVec.x * dot;
			pThis->unk0x1c.z -= outVec.z * dot;
			from = vPos;
			from.y += 2.8f;
			ray.x = PER_FRAME(pThis->unk0x1c.x);
			ray.y = 0.0f;
			ray.z = PER_FRAME(pThis->unk0x1c.z);
			if (FUN_00428210(a, &from, &ray, &outVec, &contact, 3, 1.2f, 1.2f)) {
				pThis->unk0x1c.x = 0.0f;
				pThis->unk0x1c.z = 0.0f;
				if (look.z == -8.0f) {
					pThis->unk0x28 = 11;
					FUN_004232a3(a->unk0x08, 80, 0.0f);
				}
			}
		}
	}
	{
		struct Vector3 ray;
		struct Vector3 outVec;
		struct Vector3 from;
		struct Vector3 contact;

		from = vPos;
		from.y += 2.8f;
		ray.x = 0.0f;
		ray.y = PER_FRAME(pThis->unk0x1c.y) - 2.8f;
		ray.z = 0.0f;
		if (vPos.y < -12.5f) {
			vPos.y = 187.5f;
			vPos.x = 0.0f;
		}
		if (pThis->unk0x1c.y <= 0.0f && FUN_00428210(a, &from, &ray, &outVec, &contact, 3, 0.8f, 0.0f)) {
			vPos.y = contact.y;
			pThis->unk0x1c.y = 0.0f;
		}
		else
			pThis->unk0x1c.y -= 0.08f;
	}
	if (pThis->unk0x28 == 1)
		flags = 15;
	else if (pThis->unk0x28 == 2)
		flags = 0;
	else if (pThis->unk0x28 == 3)
		flags = 15;
	else if (pThis->unk0x28 == 4)
		flags = 3;
	else if (pThis->unk0x28 == 6)
		flags = 3;
	else if (pThis->unk0x28 == 7)
		flags = 3;
	else if (pThis->unk0x28 == 5)
		flags = 15;
	else if (pThis->unk0x28 == 8)
		flags = 0;
	else if (pThis->unk0x28 == 11)
		flags = 0;
	else if (pThis->unk0x28 == 9)
		flags = 0;
	else if (pThis->unk0x28 == 10)
		flags = 13;
	else {
		flags = 15;
		look = pThis->unk0x1c;
		look.y = 0.0f;
	}
	if (flags & 8) {
		struct Vector3 move;

		if (pThis->unk0x1a > 0)
			pThis->unk0x1a--;
		move = pThis->unk0x1c;
		move.y = 0.0f;
		moveSpeed = (float) sqrt(move.x * move.x + move.y * move.y + move.z * move.z);
		if (pThis->unk0x18 != 5) {
			if (moveSpeed > 0.576f) {
				if (pThis->unk0x18 != 3) {
					pThis->unk0x18 = 3;
					pThis->unk0x1a = 2;
				}
			}
			else if (moveSpeed > 0.256f) {
				if (pThis->unk0x18 != 2) {
					pThis->unk0x18 = 2;
					pThis->unk0x1a = 0;
				}
			}
			else if (moveSpeed > 0.128f) {
				if (pThis->unk0x18 != 1) {
					pThis->unk0x18 = 1;
					pThis->unk0x1a = 2;
				}
			}
			else if (pThis->unk0x18) {
				pThis->unk0x18 = 0;
				pThis->unk0x1a = 2;
			}
		}
		if (!pThis->unk0x1a && pThis->unk0x19 != pThis->unk0x18) {
			switch (pThis->unk0x18) {
			case 3:
				FUN_004232a3(a->unk0x08, 36, 0.0f);
				pThis->unk0x19 = 3;
				break;
			case 2:
				FUN_004232a3(a->unk0x08, 13, 0.0f);
				pThis->unk0x19 = 2;
				break;
			case 1:
				FUN_004232a3(a->unk0x08, 8, 0.0f);
				pThis->unk0x19 = 1;
				break;
			case 0:
				FUN_004232a3(a->unk0x08, 58, 0.0f);
				pThis->unk0x19 = 0;
				break;
			case 5:
				FUN_004232a3(a->unk0x08, 91, 0.0f);
				pThis->unk0x19 = 5;
				break;
			}
		}
	}
	switch (pThis->unk0x19) {
	case 0:
		rate = 0.0f;
		break;
	case 1:
		rate = moveSpeed * 0.125f * 40.0f;
		break;
	case 2:
		rate = moveSpeed * 0.125f * 35.0f;
		break;
	case 3:
		rate = moveSpeed * 0.125f * 17.0f;
		break;
	case 4:
		rate = 1.5f;
		break;
	case 5:
		if (a->unk0x60 & 2)
			rate = 1.5f;
		else
			rate = 0.0f;
		break;
	default:
		rate = 1.0f;
		break;
	}
	if (flags & 1 && pThis->unk0x18) {
		vPos.x += PER_FRAME(pThis->unk0x1c.x);
		vPos.y += PER_FRAME(pThis->unk0x1c.y);
		vPos.z += PER_FRAME(pThis->unk0x1c.z);
	}
	if (flags & 2 && pThis->unk0x18 && (look.x != 0.0f || look.z != 0.0f)) {
		FUN_00881810(&look);
		if (front.x * look.x + front.y * look.y + front.z * look.z > 0.9f)
			a->unk0x50 = (float) atan2(look.x, look.z);
		else if (side.x * look.x + side.y * look.y + side.z * look.z > 0.0f)
			a->unk0x50 += PER_FRAME(DEGREES(20.0f));
		else
			a->unk0x50 -= PER_FRAME(DEGREES(20.0f));
	}
	if (flags & 4 && rate > 0.0f) {
		g_unk0x05d4dc98 = FUN_0042336a(a->unk0x08, rate) != 0;
		FUN_00657ed7(a);
	}
	FUN_004221e4(&a->unk0x0c, 0.0f, a->unk0x50, 0.0f, vPos.x, vPos.y, vPos.z);
	return 1;
}

// FUNCTION: ISLAND2 0x00657ed7
void FUN_00657ed7(struct sUnk00401b8e* a)
{
	int curAnim;
	int loop;
	unsigned char flag;

	flag = 0;
	loop = (int) FUN_0042333f(a->unk0x08);
	curAnim = FUN_0042332b(a->unk0x08);
	switch (curAnim) {
	case 36:
		switch (g_unk0x05d4dca0) {
		case 0:
			g_unk0x05d4dc98 = 0;
			if (loop >= 5) {
				g_unk0x05d4dca0 = 1;
				flag = 1;
			}
			break;
		case 1:
			if (loop >= 15) {
				g_unk0x05d4dca0 = 2;
				flag = 1;
			}
			break;
		case 2:
			if (g_unk0x05d4dc98)
				g_unk0x05d4dca0 = 0;
			break;
		}
		break;
	case 8:
	case 13:
		switch (g_unk0x05d4dca0) {
		case 0:
			g_unk0x05d4dc98 = 0;
			if (loop >= 7) {
				g_unk0x05d4dca0 = 1;
				flag = 1;
			}
			break;
		case 1:
			if (loop >= 20) {
				g_unk0x05d4dca0 = 2;
				flag = 1;
			}
			break;
		case 2:
			if (g_unk0x05d4dc98)
				g_unk0x05d4dca0 = 0;
			break;
		}
		break;
	}
	if (flag) {
		if (g_unk0x00975e44[121].unk0x0c.z > 18.0 && g_unk0x00975e44[121].unk0x0c.z < 32.0)
			FUN_0042a1a0(g_unk0x05d4dbd0[g_unk0x05d4dca4]);
		else if (g_unk0x00975e44[121].unk0x0c.z > 173.0 && g_unk0x00975e44[121].unk0x0c.z < 188.0)
			FUN_0042a1a0(g_unk0x05d4dbd0[g_unk0x05d4dca4]);
		else
			FUN_0042a1a0(g_unk0x05d4dc3c[g_unk0x05d4dca4]);
		g_unk0x05d4dca4 = (g_unk0x05d4dca4 + 1) & 3;
	}
}

// FUNCTION: ISLAND2 0x006580e2
int FUN_006580e2(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00654f70* pThis = (struct sUnk00654f70*) b;

	return 1;
}

// FUNCTION: ISLAND2 0x006580fc
int FUN_006580fc(struct sUnk00401b8e* a, struct sUnk0041abfe* b, struct Matrix4* c, struct sUnk00424c9c* d)
{
	struct sUnk00654f70* pThis = (struct sUnk00654f70*) b;

	FUN_0042b080(a, b, c, d);
	return 1;
}

static const struct FilePart saved00654f70[] = {
	FILE_PART(0x18, struct sUnk00654f70, unk0x18),
	FILE_POINTER(0x30, struct sUnk00654f70, unk0x30),
	FILE_POINTER(0x34, struct sUnk00654f70, unk0x34)
};

// FUNCTION: ISLAND2 0x00658138
int FUN_00658138(struct sUnk0041abfe* a, void** b)
{
	struct sUnk00654f70* pThis = (struct sUnk00654f70*) a;

	if (!*b)
		return -1;
	return WriteLayout(*b, pThis, 0x40, saved00654f70, PART_COUNT(saved00654f70));
}

// FUNCTION: ISLAND2 0x0065815d
int FUN_0065815d(struct sUnk0041abfe* a, void* b)
{
	struct sUnk00654f70* pThis = (struct sUnk00654f70*) a;

	LoadLayout(pThis, b, 0x40, saved00654f70, PART_COUNT(saved00654f70));
	return 1;
}

// FUNCTION: ISLAND2 0x00658196
struct sUnk0041abfe* FUN_00658196(struct sUnk00401b8e* a, void* b, struct sUnk0041abfe* c, int d, short e, short f)
{
	void* pData = b;
	struct sUnk00654f70* pThis;

	if (!c) {
		pThis = (struct sUnk00654f70*) FUN_0041c028(sizeof(struct sUnk00654f70), 1, FILE_NAME, 1756);
		pThis->unk0x00.unk0x04 = &g_unk0x008f61b8;
	}
	else {
		pThis = (struct sUnk00654f70*) c;
		FUN_00654e88();
	}
	pThis->unk0x00.unk0x00 = d;
	pThis->unk0x00.unk0x0c = e;
	pThis->unk0x00.unk0x0e = f;
	FUN_004232a3(a->unk0x08, 58, 0.0f);
	pThis->unk0x18 = 0;
	pThis->unk0x19 = 0;
	pThis->unk0x1a = 0;
	pThis->unk0x1c.x = 0.0f;
	pThis->unk0x1c.y = 0.0f;
	pThis->unk0x1c.z = 0.0f;
	pThis->unk0x28 = 0;
	pThis->unk0x2c = 0;
	pThis->unk0x30 = 0;
	pThis->unk0x34 = 0;
	pThis->unk0x38 = 255;
	pThis->unk0x39 = 0;
	pThis->unk0x3c = 0;
	g_unk0x05d4dc98 = 0;
	g_unk0x05d4dc9c = 0;
	g_unk0x05d4db94 = 0.0f;
	return &pThis->unk0x00;
}

// FUNCTION: ISLAND2 0x006582b3
int FUN_006582b3(struct sUnk00401b8e* a, struct sUnk0041abfe* b)
{
	struct sUnk00654f70* pThis = (struct sUnk00654f70*) b;

	FUN_00654e88();
	FUN_0041c050(b);
	return 1;
}
