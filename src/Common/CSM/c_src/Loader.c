#include <stdio.h>
#include <string.h>

#include "Convert.h"
#include "DrawHUD.h"
#include "F_CurveMgr.h"
#include "GSMS_MI.h"
#include "Loader.h"
#include "Manager.h"
#include "maths.h"
#include "notset.h"
#include "SDFile.h"
#include "SDMem2.h"
#include "SDText.h"
#include "TDict.h"
#include "unk00401a20.h"
#include "unk00404210.h"
#include "unk0040f790.h"
#include "unk00440fe0.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\COMMON\\CSM\\c_src\\Loader.c"

// GLOBAL: ISLAND2 0x05d3fd50
char g_unk0x05d3fd50[5];

// FUNCTION: ISLAND2 0x00441140
struct sUnk00401b8e* FUN_00441140(char* name)
{
	int i;

	for (i = 0; i < g_unk0x00975e40; i++) {
		if (!strncmp(name, g_unk0x00975e44[i].unk0x00, 4))
			return &g_unk0x00975e44[i];
	}
	return 0;
}

// FUNCTION: ISLAND2 0x00441198
const char* FUN_00441198(struct sUnk0043e267* a)
{
	if (!a->unk0x14)
		return "CMRA";
	memcpy(g_unk0x05d3fd50, a->unk0x14->unk0x00, 4);
	g_unk0x05d3fd50[4] = 0;
	return g_unk0x05d3fd50;
}

// Unproven: the empty if. A test that loads two values stood there; that it asked for a scene loaded before is a guess.
// FUNCTION: ISLAND2 0x004411cf
void FUN_004411cf(int index, char* name, char* messages)
{
	if (g_unk0x05d399cc[index].unk0x00) {
	}
	FUN_0044120a(index, name);
	g_unk0x05d399cc[index].unk0x54 = FUN_00421226(messages);
	g_unk0x05d39bd8 = 0;
}

// Unproven: the cases of the last switch and the empty if in FOLLOW, which left no code. Only that a test stood there can be seen.
// Evidence: goto. Each of these exits jumps through its own jump at the end of the function, in reverse order, as VC6 writes a forward goto.
// FUNCTION: ISLAND2 0x0044120a
void FUN_0044120a(int index, char* name)
{
	int error = 0;
	intptr_t hFile = 0;
	char fullPath[80];
	char* pDot;
	char buffer[80];
	int k;
	int len;
	struct sUnk00401b8e* pActor;
	int fixedDelay;
	int duration2;
	char actorName[80];
	char switchName[80];
	int first;
	int size;

	pDot = strrchr(name, '.');
	if (!pDot) {
		error = 1;
		goto failed;
	}
	if (!strnicmp(pDot, ".txt", 4))
		hFile = FUN_0043e916(name);
	else if (!strnicmp(pDot, ".cut", 4))
		hFile = FUN_00423bb7((const unsigned char*) name);
	else {
		error = 1;
		goto failed;
	}
	if (!hFile) {
		error = 2;
		goto failed;
	}
	g_unk0x05d39bd8 = &g_unk0x05d399cc[index];
	FUN_00423da0(hFile, &len, 4);
	FUN_00423da0(hFile, g_unk0x05d39bd8->unk0x04, len);
	FUN_00423da0(hFile, &size, 4);
	FUN_00423da0(hFile, &g_unk0x05d39bd8->unk0x00, 4);
	g_unk0x05d39bd8->unk0x58 = (struct sUnk0043e267*) FUN_0041c028(g_unk0x05d39bd8->unk0x00 * sizeof(struct sUnk0043e267), 1, FILE_NAME, 153);
	for (k = 0; k < g_unk0x05d39bd8->unk0x00; k++) {
		FUN_00423da0(hFile, &g_unk0x05d39bd8->unk0x58[k].unk0x00, 4);
		FUN_00423da0(hFile, actorName, 4);
		pActor = FUN_00441140(actorName);
		if (!pActor && strncmp(actorName, "CMRA", 4) && strncmp(actorName, "SWCH", 4) && strncmp(actorName, "PLAY", 4)) {
			error = 3;
			goto failed;
		}
		switch (g_unk0x05d39bd8->unk0x58[k].unk0x00) {
		case SETPOSITION:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			if (g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x00 == WAYPOINT) {
				FUN_00423da0(hFile, &len, 4);
				FUN_00423da0(hFile, buffer, len);
				g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04 = FUN_0044780e(buffer, 2);
				if (g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04 == -1) {
					g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04 = FUN_0044780e(buffer, 1);
					if (g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04 == -1) {
					}
					else
						FUN_004478a9(1, g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04, &g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x08Position);
				}
				else
					FUN_004478a9(2, g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04, &g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x08Position);
			}
			else {
				FUN_00423da0(hFile, buffer, 4);
				g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04Actor = FUN_00441140(buffer);
			}
			break;
		case SETTARGET:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			if (g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x00 == WAYPOINT) {
				FUN_00423da0(hFile, &len, 4);
				FUN_00423da0(hFile, buffer, len);
				g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04 = FUN_0044780e(buffer, 2);
				if (g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04 == -1) {
					g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04 = FUN_0044780e(buffer, 1);
					if (g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04 == -1) {
					}
					else
						FUN_004478a9(1, g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04, &g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x08Position);
				}
				else
					FUN_004478a9(2, g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04, &g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x08Position);
			}
			else {
				FUN_00423da0(hFile, buffer, 4);
				g_unk0x05d39bd8->unk0x58[k].unk0x24Set.unk0x04Actor = FUN_00441140(buffer);
			}
			break;
		case SETVISIBILITY:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x24 &= 1;
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			break;
		case MOVETARGET:
		case MOVEPOSITION:
			g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Waypoint.unk0x00 = -1;
			g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Waypoint.unk0x04 = -1;
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			switch (g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x00) {
			case WAYPOINT:
				FUN_00423da0(hFile, &len, 4);
				FUN_00423da0(hFile, buffer, len);
				if (pActor)
					g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Waypoint.unk0x00 = FUN_0044780e(buffer, 1);
				else {
					g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Waypoint.unk0x00 = FUN_0044780e(buffer, 2);
					if (g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Waypoint.unk0x00 == -1) {
						g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Waypoint.unk0x00 = FUN_0044780e(buffer, 1);
						if (g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Waypoint.unk0x00 == -1) {
						}
						else
							FUN_004478a9(1, g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Waypoint.unk0x00, &g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x04);
					}
					else
						FUN_004478a9(2, g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Waypoint.unk0x00, &g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x04);
				}
				break;
			case ACTOR:
				FUN_00423da0(hFile, buffer, 4);
				g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x10 = FUN_00441140(buffer);
				break;
			case SPLINE:
				FUN_00423da0(hFile, &len, 4);
				FUN_00423da0(hFile, buffer, len);
				sprintf(fullPath, "%s%s", g_unk0x00975d38, buffer);
				if (!pActor) {
					g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Spline.unk0x00 = FUN_00881fc0(fullPath);
					if (g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Spline.unk0x00 != NOT_SET) {
						g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Spline.unk0x04 = 1.0f / FUN_008821c0(g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Spline.unk0x00);
						g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14Spline.unk0x08 = 0.0f;
					}
				}
				else {
					g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14ActorSpline.unk0x00 = FUN_00425de0(fullPath);
					if (g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14ActorSpline.unk0x00) {
						g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14ActorSpline.unk0x04 = 1.0f / g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14ActorSpline.unk0x00->unk0x00;
						g_unk0x05d39bd8->unk0x58[k].unk0x24Move.unk0x14ActorSpline.unk0x08 = 0.0f;
					}
				}
				FUN_00423da0(hFile, &first, 4);
				FUN_00423da0(hFile, &first, 4);
				break;
			}
			break;
		case FOLLOW:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			FUN_00423da0(hFile, buffer, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x24Follow.unk0x00 = FUN_00441140(buffer);
			if (g_unk0x05d39bd8->unk0x58[k].unk0x24Follow.unk0x00 == pActor) {
			}
			break;
		case SETANIM:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			FUN_00423da0(hFile, &len, 4);
			FUN_00423da0(hFile, fullPath, len);
			len = AT_MOST(len, 79);
			fullPath[len] = 0;
			g_unk0x05d39bd8->unk0x58[k].unk0x24Anim.unk0x00 = FUN_00440e14(g_unk0x05d3f544, fullPath);
			break;
		case SAYTEXT:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x24Text.unk0x04 = (char*) FUN_0041c028(g_unk0x05d39bd8->unk0x58[k].unk0x24Text.unk0x00, 1, FILE_NAME, 440);
			FUN_00423da0(hFile, &len, 4);
			FUN_00423da0(hFile, g_unk0x05d39bd8->unk0x58[k].unk0x24Text.unk0x04, g_unk0x05d39bd8->unk0x58[k].unk0x24Text.unk0x00);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			break;
		case SETSWITCH:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			FUN_00423da0(hFile, &len, 4);
			FUN_00423da0(hFile, switchName, len);
			g_unk0x05d39bd8->unk0x58[k].unk0x24Switch.unk0x00 = FUN_00440e14(g_unk0x0097a368, switchName);
			if (g_unk0x05d39bd8->unk0x58[k].unk0x24Switch.unk0x00 == -1)
				g_unk0x05d39bd8->unk0x58[k].unk0x24Switch.unk0x00 = FUN_00440e14(g_unk0x0097a364, switchName);
			break;
		case MIDI:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			if (!g_unk0x05d39bd8->unk0x58[k].unk0x24Sound.unk0x08) {
				FUN_00423da0(hFile, &len, 4);
				FUN_00423da0(hFile, buffer, len);
				g_unk0x05d39bd8->unk0x58[k].unk0x24Sound.unk0x0c = FUN_0044780e(buffer, 2);
			}
			else {
				FUN_00423da0(hFile, buffer, 4);
				g_unk0x05d39bd8->unk0x58[k].unk0x24Sound.unk0x0cActor = FUN_00441140(buffer);
			}
			break;
		case SETMOVESPEED:
		case SETTARGETSPEED:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			break;
		case SETFOV:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			break;
		case SETEXPRESSION:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			break;
		case ATTACH:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			FUN_00423da0(hFile, buffer, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x24Attach.unk0x00 = FUN_00441140(buffer);
			break;
		case ENABLEAI:
			ReadCommand(hFile, &g_unk0x05d39bd8->unk0x58[k]);
			FUN_00423da0(hFile, &fixedDelay, 4);
			FUN_00423da0(hFile, &duration2, 4);
			g_unk0x05d39bd8->unk0x58[k].unk0x24 &= 1;
			g_unk0x05d39bd8->unk0x58[k].unk0x14 = pActor;
			break;
		}
	}
	FUN_00423da0(hFile, &g_unk0x05d39bd8->unk0x5c, 4);
	if (g_unk0x05d39bd8->unk0x5c) {
		g_unk0x05d39bd8->unk0x60 = (short*) FUN_0041c028(g_unk0x05d39bd8->unk0x5c * sizeof(short), 1, FILE_NAME, 580);
		for (k = 0; k < g_unk0x05d39bd8->unk0x5c; k++) {
			FUN_00423da0(hFile, &len, 4);
			FUN_00423da0(hFile, buffer, len);
			g_unk0x05d39bd8->unk0x60[k] = FUN_0044780e(buffer, 2);
		}
	}
	else
		g_unk0x05d39bd8->unk0x60 = 0;
	FUN_00423e2e(hFile);
	return;
failed:
	switch (error) {
	case 1:
		break;
	case 2:
		break;
	case 3:
		break;
	}
	FUN_00423e2e(hFile);
}
