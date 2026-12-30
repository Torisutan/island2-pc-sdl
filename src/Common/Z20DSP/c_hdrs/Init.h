#ifndef INIT_Z20DSP_H
#define INIT_Z20DSP_H

#include "Common/Z20DSP/c_hdrs/Replay.h"
#include "Common/Z20DSP/c_hdrs/Saucer.h"
#include "Common/Z20DSP/c_hdrs/ScrCone.h"
#include "Common/Z20DSP/c_hdrs/SpeedStr.h"
#include "Common/Z20DSP/c_hdrs/Spin.h"
#include "Common/Z20DSP/c_hdrs/WalkRock.h"
#include "Common/Z20DSP/c_hdrs/falling.h"
#include "Common/Z20DSP/c_hdrs/whirlwnd.h"

// A figure and the rock it walks on: indices into g_unk0x00975e44.
struct sUnk008f9a58 {
	int unk0x00;
	int unk0x04;
};

// Ends with -1.
// GLOBAL: ISLAND2 0x008f9a58
extern struct sUnk008f9a58 g_unk0x008f9a58[6];
// What the behaviours of the actors are made from.
// GLOBAL: ISLAND2 0x05d4ddd8
extern struct sUnk0066feae g_unk0x05d4ddd8;
// GLOBAL: ISLAND2 0x05d4dde0
extern struct sUnk00670774 g_unk0x05d4dde0;
// The particles.
// GLOBAL: ISLAND2 0x05d4ddf4
extern int g_unk0x05d4ddf4;
// GLOBAL: ISLAND2 0x05d4ddf8
extern int g_unk0x05d4ddf8;
// GLOBAL: ISLAND2 0x05d4ddfc
extern int g_unk0x05d4ddfc;
// GLOBAL: ISLAND2 0x05d4de00
extern int g_unk0x05d4de00;
// GLOBAL: ISLAND2 0x05d4de04
extern int g_unk0x05d4de04;
// GLOBAL: ISLAND2 0x05d4de08
extern int g_unk0x05d4de08;
// GLOBAL: ISLAND2 0x05d4de0c
extern int g_unk0x05d4de0c;
// GLOBAL: ISLAND2 0x05d4de14
extern struct sUnk006714c4 g_unk0x05d4de14;
// GLOBAL: ISLAND2 0x05d4de18
extern struct sUnk00676435 g_unk0x05d4de18;
// GLOBAL: ISLAND2 0x05d4de20
extern struct sUnk006717f6 g_unk0x05d4de20;
// GLOBAL: ISLAND2 0x05d4de38
extern struct sUnk00671d19 g_unk0x05d4de38;
// GLOBAL: ISLAND2 0x05d4de40
extern struct sUnk00670f21 g_unk0x05d4de40;
// The music.
// GLOBAL: ISLAND2 0x05d4de48
extern class cUnk860c80* g_unk0x05d4de48;
// The path of the track.
// GLOBAL: ISLAND2 0x05d4de4c
extern int g_unk0x05d4de4c;
// The recording of the run.
// GLOBAL: ISLAND2 0x05d4de50
extern struct sUnk006a3210* g_unk0x05d4de50;

void FUN_0066e8d0(int a);
void FUN_0066f5d3();
void FUN_0066f76c();
void FUN_0066f87b();
void FUN_0066f891();
void FUN_0066f8c9();
void FUN_0066f9d0();
void FUN_0066f9e6();
void FUN_0066fa3c();
void FUN_0066fb9f();

#endif
