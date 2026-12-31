// A separate file in COMMON\CSM\c_src or common\HUD\c_src.
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <wchar.h>

#include "DrawHUD.h"
#include "GSMS_MI.h"
#include "Manager.h"
#include "Pizza.h"
#include "SD2d.h"
#include "SDAnim.h"
#include "SDText.h"
#include "TDict.h"
#include "unk00411490.h"
#include "unk00414d00.h"
#include "unk0041dcc0.h"
#include "unk00420990.h"
#include "unk00421f40.h"
#include "unk00426290.h"
#include "unk00440fe0.h"
#include "unk004431f0.h"
#include "unset.h"

// Runs the commands that belong to an actor.

// Evidence: the float is stored twice, which takes both casts and parentheses around the whole. MATH.H has this macro for C, as atan2f.
#define ATAN2(x, y) ((float) atan2((double) (x), (double) (y)))

// GLOBAL: ISLAND2 0x008a81bc
float g_unk0x008a81bc = 2.0f;
// GLOBAL: ISLAND2 0x008a81c0
float g_unk0x008a81c0 = 4.0f;
// GLOBAL: ISLAND2 0x05d3fd6c
unsigned char g_unk0x05d3fd6c;
// GLOBAL: ISLAND2 0x05d3fd70
int g_unk0x05d3fd70;

// FUNCTION: ISLAND2 0x004431f0
int FUN_004431f0(struct sUnk00401b8e* a)
{
	struct sUnk0044406e* data = a->unk0x5c;

	if (data && data->unk0x10)
		return data->unk0x10;
	return g_unk0x05d3fd70;
}

// FUNCTION: ISLAND2 0x0044321d
int FUN_0044321d(struct sUnk0043e267* a)
{
	switch (a->unk0x00) {
	case SETVISIBILITY:
		return FUN_00443315(a);
	case SETPOSITION:
		return FUN_00443362(a);
	case MOVEPOSITION:
		return FUN_004433eb(a);
	case SETTARGET:
		return FUN_00443a90(a);
	case FOLLOW:
		return FUN_004438d0(a);
	case SETANIM:
		return FUN_00443be4(a);
	case SAYTEXT:
		return FUN_00443cf0(a);
	case SETEXPRESSION:
		return FUN_00444001(a);
	case ATTACH:
		return FUN_00444026(a);
	case ENABLEAI:
		return FUN_0044406e(a);
	}
	return 2;
}

// FUNCTION: ISLAND2 0x00443315
int FUN_00443315(struct sUnk0043e267* a)
{
	switch (a->unk0x24) {
	case 0:
		a->unk0x14->unk0x60 &= ~2;
		break;
	default:
		a->unk0x14->unk0x60 |= 2;
		break;
	}
	return 2;
}

// FUNCTION: ISLAND2 0x00443362
int FUN_00443362(struct sUnk0043e267* a)
{
	struct sUnk00401b8e* actor = a->unk0x14;
	int path = FUN_004431f0(actor);
	struct Vector3 position;

	FUN_004478a9(1, a->unk0x24Set.unk0x04, &position);
	FUN_004221e4(&actor->unk0x0c, actor->unk0x4c, actor->unk0x50, actor->unk0x54, position.x, position.y, position.z);
	if (path)
		FUN_00447297(path, actor, a->unk0x24Set.unk0x04);
	return 2;
}

// FUNCTION: ISLAND2 0x004433eb
int FUN_004433eb(struct sUnk0043e267* a)
{
	struct sUnk00401b8e* character = a->unk0x14;
	struct sUnk0043dc76* info;
	struct Vector3 pos;
	int done;

	if (!a->unk0x18) {
		switch (a->unk0x24Move.unk0x00) {
		case WAYPOINT:
			a->unk0x24Move.unk0x14Waypoint.unk0x08 = FUN_004431f0(character);
			if (!a->unk0x24Move.unk0x14Waypoint.unk0x08)
				return 2;
			FUN_004468e4(a->unk0x24Move.unk0x14Waypoint.unk0x08, a->unk0x24Move.unk0x14Waypoint.unk0x00, 0);
			FUN_00446ec6(a->unk0x24Move.unk0x14Waypoint.unk0x08, 0.05f);
			FUN_00446796(a->unk0x24Move.unk0x14Waypoint.unk0x08, 0.0f);
			FUN_00446fe4(a->unk0x24Move.unk0x14Waypoint.unk0x08, DEGREES(30));
			FUN_0044706a(a->unk0x24Move.unk0x14Waypoint.unk0x08, 0.2f);
			FUN_0044708d(a->unk0x24Move.unk0x14Waypoint.unk0x08, 0.75f);
			FUN_004470f6(a->unk0x24Move.unk0x14Waypoint.unk0x08, 0.25f);
			FUN_00446ca4(a->unk0x24Move.unk0x14Waypoint.unk0x08, a->unk0x14);
			FUN_00446c02(a->unk0x24Move.unk0x14Waypoint.unk0x08);
			FUN_004478a9(1, a->unk0x24Move.unk0x14Waypoint.unk0x00, &pos);
			break;
		case SPLINE:
			a->unk0x24Move.unk0x14ActorSpline.unk0x08 = 0.0f;
			info = FUN_0043dda0(character);
			info->unk0x1c = 2;
			break;
		}
		a->unk0x18 = 1;
	}
	done = FUN_0044358d(a);
	if (done) {
		a->unk0x10 -= PER_FRAME(0.03333f);
		if (a->unk0x10 <= 0.0f)
			return 2;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x0044358d
int FUN_0044358d(struct sUnk0043e267* a)
{
	struct Vector3 pos;
	int arrived = 0;
	struct sUnk00401b8e* man = a->unk0x14;
	struct sUnk0043dc76* info = FUN_0043dda0(man);
	struct sUnk0044358d* follow;
	float newAngle;
	float dummy;
	int count;

	if (g_unk0x00975e80 & 0x40) {
		switch (a->unk0x24Move.unk0x00) {
		case WAYPOINT:
			COPY_POSITION(pos, man);
			newAngle = man->unk0x50;
			count = 0;
			while (FUN_00447390(a->unk0x24Move.unk0x14Waypoint.unk0x08, &pos, &newAngle, &dummy) != -1) {
				FUN_00446565(a->unk0x24Move.unk0x14Waypoint.unk0x08, &info->unk0x20, &info->unk0x24);
				FUN_004465cf(a->unk0x24Move.unk0x14Waypoint.unk0x08, 1, 1);
				man->unk0x0c.x = pos.x;
				man->unk0x0c.y = pos.y;
				man->unk0x0c.z = pos.z;
				man->unk0x50 = newAngle;
				COPY_POSITION(pos, man);
				newAngle = a->unk0x14->unk0x50;
				count++;
				if (count > 1500) {
					FUN_004478a9(1, a->unk0x24Move.unk0x14Waypoint.unk0x00, &pos);
					man->unk0x0c.x = pos.x;
					man->unk0x0c.y = pos.y;
					man->unk0x0c.z = pos.z;
					FUN_00447297(a->unk0x24Move.unk0x14Waypoint.unk0x08, man, a->unk0x24Move.unk0x14Waypoint.unk0x00);
					break;
				}
			}
			FUN_004465cf(a->unk0x24Move.unk0x14Waypoint.unk0x08, info->unk0x20, info->unk0x24);
			FUN_004221e4(&man->unk0x0c, man->unk0x4c, man->unk0x50, man->unk0x54, pos.x, pos.y, pos.z);
			break;
		case SPLINE:
			follow = &a->unk0x24Move.unk0x14ActorSpline;
			FUN_00425f40(follow->unk0x00, &man->unk0x0c, 1.0f);
			break;
		}
		a->unk0x10 = 0.0f;
		return 1;
	}
	switch (a->unk0x24Move.unk0x00) {
	case WAYPOINT:
		COPY_POSITION(pos, man);
		newAngle = man->unk0x50;
		arrived = FUN_00447390(a->unk0x24Move.unk0x14Waypoint.unk0x08, &pos, &newAngle, &dummy);
		if (arrived == -1)
			arrived = 1;
		else
			arrived = 0;
		man->unk0x50 = newAngle;
		FUN_004221e4(&man->unk0x0c, man->unk0x4c, man->unk0x50, man->unk0x54, pos.x, pos.y, pos.z);
		break;
	case SPLINE:
		follow = &a->unk0x24Move.unk0x14ActorSpline;
		FUN_00425f40(follow->unk0x00, &man->unk0x0c, follow->unk0x08);
		follow->unk0x08 += PER_FRAME(follow->unk0x04);
		arrived = follow->unk0x08 >= 1.0f ? 1 : 0;
		if (arrived) {
			struct sUnk0043dc76* state = FUN_0043dda0(man);

			state->unk0x1c = 1;
		}
		break;
	}
	return arrived;
}

// FUNCTION: ISLAND2 0x004438d0
int FUN_004438d0(struct sUnk0043e267* a)
{
	struct sUnk00401b8e* man = a->unk0x14;
	float maxTurn;
	float newAngle;
	struct Vector3 point;
	float speed;
	int ret;

	if (!a->unk0x18) {
		a->unk0x24Follow.unk0x04 = FUN_004431f0(a->unk0x14);
		// The decompiled program goes on without a way. The German one ends here.
		if (!a->unk0x24Follow.unk0x04)
			return 2;
		if (a->unk0x24Follow.unk0x00)
			FUN_004473e9(a->unk0x24Follow.unk0x04, a->unk0x24Follow.unk0x00);
		else {
			FUN_004473e9(a->unk0x24Follow.unk0x04, 0);
			return 2;
		}
		a->unk0x18 = 1;
	}
	if (g_unk0x00975e80 & 0x40) {
		FUN_0044701a(a->unk0x24Follow.unk0x04, &maxTurn);
		FUN_00446fe4(a->unk0x24Follow.unk0x04, PI);
		FUN_00447390(a->unk0x24Follow.unk0x04, &point, &maxTurn, &speed);
		FUN_00446fe4(a->unk0x24Follow.unk0x04, maxTurn);
		FUN_004221e4(&man->unk0x0c, man->unk0x4c, man->unk0x50, man->unk0x54, man->unk0x0c.x, man->unk0x0c.y, man->unk0x0c.z);
		a->unk0x10 = 0.0f;
		return 2;
	}
	COPY_POSITION(point, man);
	newAngle = man->unk0x50;
	ret = FUN_00447390(a->unk0x24Follow.unk0x04, &point, &newAngle, &speed);
	man->unk0x50 = newAngle;
	FUN_004221e4(&man->unk0x0c, man->unk0x4c, man->unk0x50, man->unk0x54, man->unk0x0c.x, man->unk0x0c.y, man->unk0x0c.z);
	if (ret == -3)
		return 2;
	return 1;
}

// FUNCTION: ISLAND2 0x00443a90
int FUN_00443a90(struct sUnk0043e267* a)
{
	struct sUnk00401b8e* actor = a->unk0x14;
	struct sUnk00401b8e* dest = a->unk0x24Set.unk0x04Actor;
	struct Vector3 place;
	struct Vector3 dir;
	float newAngle;
	float angle;

	place.x = actor->unk0x0c.x;
	place.y = actor->unk0x0c.y;
	place.z = actor->unk0x0c.z;
	switch (a->unk0x24Set.unk0x00) {
	case ACTOR:
		if (!a->unk0x24Set.unk0x04Actor)
			return 2;
		a->unk0x24Set.unk0x08Position.x = dest->unk0x0c.x;
		a->unk0x24Set.unk0x08Position.y = dest->unk0x0c.y;
		a->unk0x24Set.unk0x08Position.z = dest->unk0x0c.z;
		break;
	}
	dir.x = a->unk0x24Set.unk0x08Position.x - place.x;
	dir.y = a->unk0x24Set.unk0x08Position.y - place.y;
	dir.z = a->unk0x24Set.unk0x08Position.z - place.z;
	angle = ATAN2(-dir.x, dir.z);
	newAngle = angle + actor->unk0x50;
	if (newAngle > PI)
		newAngle -= 2 * PI;
	else if (newAngle < -PI)
		newAngle += 2 * PI;
	a->unk0x14->unk0x50 = -angle;
	FUN_004221e4(&actor->unk0x0c, actor->unk0x4c, actor->unk0x50, actor->unk0x54, actor->unk0x0c.x, actor->unk0x0c.y, actor->unk0x0c.z);
	return 2;
}

// FUNCTION: ISLAND2 0x00443be4
int FUN_00443be4(struct sUnk0043e267* a)
{
	struct sUnk0043dc76* info;
	int result;

	if (!a->unk0x18) {
		FUN_004232a3(a->unk0x14->unk0x08, FUN_00440e14(g_unk0x05d3f544, FUN_00440f5e(g_unk0x05d3f544, a->unk0x24Anim.unk0x00)), 0.0f);
		a->unk0x24Anim.unk0x08 = 0;
		a->unk0x24Anim.unk0x04 = 0;
		info = FUN_0043dda0(a->unk0x14);
		info->unk0x14 = 1;
		a->unk0x18 = 1;
	}
	result = FUN_0042352a(a->unk0x14->unk0x08, 2.0f);
	if (g_unk0x00975e80 & 0x40) {
		result = 2;
		a->unk0x10 = 0.0f;
	}
	if (result)
		a->unk0x24Anim.unk0x04 = 1;
	if (a->unk0x24Anim.unk0x04) {
		a->unk0x10 -= PER_FRAME(0.03333f);
		if (a->unk0x10 <= 0.0f)
			return 2;
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00443cf0
int FUN_00443cf0(struct sUnk0043e267* a)
{
	int state = UNSET_INT;
	int playing;

	if (!a->unk0x18) {
		a->unk0x10 += strlen(FUN_004217a0(g_unk0x05d3a3e0, a->unk0x24Text.unk0x04)) + 20.0f;
		a->unk0x10 /= 20.0f;
		if (FUN_00411495(0)) {
			g_unk0x05d3fde0.unk0x68.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x138.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x208.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x2d8.unk0x04[0] = 0;
			FUN_004441ec(FUN_00421c4d(g_unk0x05d3a3e0, a->unk0x24Text.unk0x04, &a->unk0x24Text.unk0x08));
		}
		else
			FUN_00421c4d(g_unk0x05d3a3e0, a->unk0x24Text.unk0x04, &a->unk0x24Text.unk0x08);
		a->unk0x24Text.unk0x10 = FUN_004262b0(a->unk0x14->unk0x04);
		a->unk0x24Text.unk0x0c = 0;
		a->unk0x18 = 1;
	}
	if (!FUN_00411495(9))
		a->unk0x24Text.unk0x0c = 0;
	if (!a->unk0x24Text.unk0x0c) {
		playing = FUN_0041dd9c();
		if (FUN_00411495(9)) {
			if (playing == 1) {
				if (!g_unk0x05d3fd6c) {
					if (a->unk0x24Text.unk0x08 > -1) {
						FUN_0041dd01(a->unk0x24Text.unk0x08, -1);
						state = 1;
					}
					g_unk0x05d3fd6c = 1;
				}
				else
					state = -1;
			}
			else
				state = 1;
		}
		else
			state = 1;
		if (state != 1) {
			a->unk0x24Text.unk0x0c = 1;
			a->unk0x24Text.unk0x12 = a->unk0x24Text.unk0x10;
		}
		else if (0.0f >= a->unk0x24Text.unk0x14) {
			a->unk0x24Text.unk0x12 = FUN_004209ae(10.0f);
			if (a->unk0x24Text.unk0x12 < 6) {
				a->unk0x24Text.unk0x14 = g_unk0x008a81bc;
				a->unk0x24Text.unk0x14 += FUN_004209ae(g_unk0x008a81c0);
			}
			else
				a->unk0x24Text.unk0x14 = FUN_004209ae(g_unk0x008a81c0) + 1.0f;
		}
		a->unk0x24Text.unk0x14 -= PER_FRAME(1.0f);
		FUN_00426290(a->unk0x14->unk0x04, a->unk0x24Text.unk0x12);
	}
	else
		g_unk0x05d3fd6c = 0;
	if (g_unk0x00975e80 & 0x40) {
		FUN_0041ddd0(0);
		a->unk0x24Text.unk0x0c = 1;
		a->unk0x10 = 0.0f;
		g_unk0x05d3fd6c = 0;
	}
	if (!FUN_00411495(9))
		a->unk0x24Text.unk0x0c = 1;
	a->unk0x10 -= PER_FRAME(0.03333f);
	if (a->unk0x24Text.unk0x0c) {
		g_unk0x05d3fd6c = 0;
		if (a->unk0x10 <= 0.0f) {
			g_unk0x05d3fde0.unk0x68.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x138.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x208.unk0x04[0] = 0;
			g_unk0x05d3fde0.unk0x2d8.unk0x04[0] = 0;
			return 2;
		}
	}
	return 1;
}

// FUNCTION: ISLAND2 0x00444001
int FUN_00444001(struct sUnk0043e267* a)
{
	FUN_00426290(a->unk0x14->unk0x04, a->unk0x24Expression);
	return 2;
}

// FUNCTION: ISLAND2 0x00444026
int FUN_00444026(struct sUnk0043e267* a)
{
	struct sUnk0044406e* data;

	FUN_00875cf8(a->unk0x14->unk0x5c, a->unk0x24Attach.unk0x00, a->unk0x24Attach.unk0x04);
	data = a->unk0x14->unk0x5c;
	data->unk0x0c |= 2;
	return 2;
}

// FUNCTION: ISLAND2 0x0044406e
int FUN_0044406e(struct sUnk0043e267* a)
{
	struct sUnk0044406e* data = a->unk0x14->unk0x5c;

	switch (a->unk0x24) {
	case 0:
		data->unk0x0c &= ~2;
		break;
	default:
		data->unk0x0c |= 2;
		break;
	}
	return 2;
}

// FUNCTION: ISLAND2 0x004440b8
char* FUN_004440b8(char* a, char* b, int c, int d, int e)
{
	char seps[] = " .";
	int width;
	int h;
	int i = 0;
	int j;

	memset(a, 0, e);
	while (*b == ' ')
		b++;
	while (i < e - 1) {
		a[i] = b[i];
		FUN_00424c65(a, c, &width, &h);
		if (width > d) {
			do {
				do {
					a[i] = 0;
					i--;
				} while (strcspn(&a[i], seps));
				j = i;
				FUN_00424c65(a, c, &width, &h);
			} while (width > d);
			break;
		}
		if (!a[i])
			break;
		i++;
	}
	j = i;
	while (a[j] == 0 || a[j] == ' ') {
		a[j] = 0;
		j--;
	}
	return b + i;
}

// FUNCTION: ISLAND2 0x004441ec
void FUN_004441ec(char* a)
{
	int w;
	char* part = FUN_004442f3(a);
	int font;
	int count;

	FUN_00446053(&w, &font);
	for (count = 0; count < (int) strlen(a); count++) {
		if (a[count] == '\x92')
			a[count] = '\'';
	}
	part = FUN_004440b8(g_unk0x05d3fde0.unk0x208.unk0x04, a, font, w, sizeof(g_unk0x05d3fde0.unk0x208.unk0x04));
	if (*part)
		part = FUN_004440b8(g_unk0x05d3fde0.unk0x2d8.unk0x04, part, font, w, sizeof(g_unk0x05d3fde0.unk0x2d8.unk0x04));
	if (*part)
		part = FUN_004440b8(g_unk0x05d3fde0.unk0x68.unk0x04, part, font, w, sizeof(g_unk0x05d3fde0.unk0x68.unk0x04));
	if (*part)
		part = FUN_004440b8(g_unk0x05d3fde0.unk0x138.unk0x04, part, font, w, sizeof(g_unk0x05d3fde0.unk0x138.unk0x04));
}

// FUNCTION: ISLAND2 0x004442f3
char* FUN_004442f3(char* a)
{
	while (iswspace(*a) || !*a)
		a++;
	return a;
}
