#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "Platform.h"
#include "keynames.h"

#include "SDError.h"
#include "SDPad.h"
#include "SGGen.h"
#include "SGPauseM.h"
#include "unk00403e10.h"
#include "unk00404210.h"
#include "unk00404a40.h"
#include "unk00404d20.h"
#include "unk004080a0.h"
#include "unk0040a640.h"
#include "unk00411490.h"
#include "unk00418c80.h"
#include "unk0041df20.h"
#include "PCDBG_File.h"
#include "SDText.h"

// The path the original was compiled at, as its asserts have it.
#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sdlib\\c_src\\SDPad.cpp"

#define NUM_KEYS 13

// The devices, and the number of one of their keys or buttons: the device is in the high word.
#define MOUSE 0
#define KEYBOARD 1
#define JOYSTICK 2
#define KEY(device, code) ((code) | (device) << 16)

int g_unk0x0089e18c = 1;

// GLOBAL: ISLAND2 0x0089e190
struct sUnk0089e190 g_unk0x0089e190[NUM_KEYS] = {
	{"!UP", KEY(KEYBOARD, DIK_UP), KEY(KEYBOARD, DIK_UP), 0x4, 0},
	{"!DOWN", KEY(KEYBOARD, DIK_DOWN), KEY(KEYBOARD, DIK_DOWN), 0x8, 0},
	{"!LEFT", KEY(KEYBOARD, DIK_LEFT), KEY(KEYBOARD, DIK_LEFT), 0x1, 0},
	{"!RIGHT", KEY(KEYBOARD, DIK_RIGHT), KEY(KEYBOARD, DIK_RIGHT), 0x2, 0},
	{"@ 1!ACTION", KEY(KEYBOARD, DIK_LCONTROL), KEY(KEYBOARD, DIK_LCONTROL), 0x10, 0},
	{"@ 2!ACTION", KEY(KEYBOARD, DIK_LMENU), KEY(KEYBOARD, DIK_LMENU), 0x20, 0},
	{"@ 3!ACTION", KEY(KEYBOARD, DIK_LSHIFT), KEY(KEYBOARD, DIK_LSHIFT), 0x40, 0},
	{"@ 4!ACTION", KEY(KEYBOARD, DIK_SPACE), KEY(KEYBOARD, DIK_SPACE), 0x80, 0},
	{"@ 5!ACTION", KEY(KEYBOARD, DIK_OEM_102), KEY(KEYBOARD, DIK_OEM_102), 0x1000, 0},
	{"@ 6!ACTION", KEY(KEYBOARD, DIK_Z), KEY(KEYBOARD, DIK_Z), 0x2000, 0},
	{"@ 7!ACTION", KEY(KEYBOARD, DIK_X), KEY(KEYBOARD, DIK_X), 0x4000, 0},
	{"@ 8!ACTION", KEY(KEYBOARD, DIK_C), KEY(KEYBOARD, DIK_C), 0x8000, 0},
	{"!RETURN", KEY(KEYBOARD, DIK_RETURN), KEY(KEYBOARD, DIK_RETURN), 0x10000, 0},
};

// The cheats: keys to press one after the other, ended by 0.
// GLOBAL: ISLAND2 0x0089e400
int g_unk0x0089e400[6][16] = {
	{DIK_P, DIK_E, DIK_P, DIK_P, DIK_E, DIK_R, DIK_O, DIK_N, DIK_I, 0, 10, 11, 12, 13, 14, 15},
	{DIK_F, DIK_S, DIK_M, DIK_A, DIK_D, DIK_V, DIK_A, DIK_N, DIK_C, DIK_E, 0, 11, 12, 13, 14, 15},
	{DIK_R, DIK_H, DIK_U, DIK_N, DIK_R, DIK_H, DIK_E, DIK_G, DIK_E, DIK_D, 0, 11, 12, 13, 14, 15},
	{DIK_B, DIK_A, DIK_A, DIK_T, DIK_A, DIK_T, 0, 7, 8, 9, 10, 11, 12, 13, 14, 15},
	{DIK_S, DIK_D, DIK_R, DIK_E, DIK_A, DIK_M, DIK_S, 0, 8, 9, 10, 11, 12, 13, 14, 15},
	{DIK_D, DIK_A, DIK_F, DIK_F, DIK_O, DIK_D, DIK_I, DIK_L, DIK_E, 0, 10, 11, 12, 13, 14, 15},
};

// Which of them the keys pressed so far still fit.
// GLOBAL: ISLAND2 0x0089e580
int g_unk0x0089e580[6] = {1, 1, 1, 1};

// Keys that cannot be chosen.
// GLOBAL: ISLAND2 0x0089e598
int g_unk0x0089e598[3] = {KEY(KEYBOARD, DIK_ESCAPE), KEY(KEYBOARD, DIK_F10), -1};

struct sUnk0089e5a8 {
	int unk0x00;
	const char* unk0x04;
};

// GLOBAL: ISLAND2 0x0089e5a8
struct sUnk0089e5a8 g_unk0x0089e5a8[] = {
	{DIK_ESCAPE, "ESCAPE"},
	{DIK_1, "1"},
	{DIK_2, "2"},
	{DIK_3, "3"},
	{DIK_4, "4"},
	{DIK_5, "5"},
	{DIK_6, "6"},
	{DIK_7, "7"},
	{DIK_8, "8"},
	{DIK_9, "9"},
	{DIK_0, "0"},
	{DIK_MINUS, "-"},
	{DIK_EQUALS, "="},
	{DIK_BACK, "BACKSPACE"},
	{DIK_TAB, "TAB"},
	{DIK_Q, "Q"},
	{DIK_W, "W"},
	{DIK_E, "E"},
	{DIK_R, "R"},
	{DIK_T, "T"},
	{DIK_Y, "Y"},
	{DIK_U, "U"},
	{DIK_I, "I"},
	{DIK_O, "O"},
	{DIK_P, "P"},
	{DIK_LBRACKET, "["},
	{DIK_RBRACKET, "]"},
	{DIK_RETURN, "RETURN"},
	{DIK_LCONTROL, "LCTRL"},
	{DIK_A, "A"},
	{DIK_S, "S"},
	{DIK_D, "D"},
	{DIK_F, "F"},
	{DIK_G, "G"},
	{DIK_H, "H"},
	{DIK_J, "J"},
	{DIK_K, "K"},
	{DIK_L, "L"},
	{DIK_SEMICOLON, ";"},
	{DIK_APOSTROPHE, "'"},
	{DIK_GRAVE, "#"},
	{DIK_LSHIFT, "LSHIFT"},
	{DIK_BACKSLASH, "\\"},
	{DIK_Z, "Z"},
	{DIK_X, "X"},
	{DIK_C, "C"},
	{DIK_V, "V"},
	{DIK_B, "B"},
	{DIK_N, "N"},
	{DIK_M, "M"},
	{DIK_COMMA, ","},
	{DIK_PERIOD, "."},
	{DIK_SLASH, "/"},
	{DIK_RSHIFT, "RSHIFT"},
	{DIK_MULTIPLY, "NUM*"},
	{DIK_LMENU, "LALT"},
	{DIK_SPACE, "SPACE"},
	{DIK_CAPITAL, "CAPSLOCK"},
	{DIK_F1, "F1"},
	{DIK_F2, "F2"},
	{DIK_F3, "F3"},
	{DIK_F4, "F4"},
	{DIK_F5, "F5"},
	{DIK_F6, "F6"},
	{DIK_F7, "F7"},
	{DIK_F8, "F8"},
	{DIK_F9, "F9"},
	{DIK_F10, "F10"},
	{DIK_NUMLOCK, "NUMLOCK"},
	{DIK_SCROLL, "SCROLLOCK"},
	{DIK_NUMPAD7, "NUM7"},
	{DIK_NUMPAD8, "NUM8"},
	{DIK_NUMPAD9, "NUM9"},
	{DIK_SUBTRACT, "NUM-"},
	{DIK_NUMPAD4, "NUM4"},
	{DIK_NUMPAD5, "NUM5"},
	{DIK_NUMPAD6, "NUM6"},
	{DIK_ADD, "NUM+"},
	{DIK_NUMPAD1, "NUM1"},
	{DIK_NUMPAD2, "NUM2"},
	{DIK_NUMPAD3, "NUM3"},
	{DIK_NUMPAD0, "NUM0"},
	{DIK_DECIMAL, "NUM."},
	{DIK_OEM_102, "BAR"},
	{DIK_F11, "F11"},
	{DIK_F12, "F12"},
	{DIK_F13, "F13"},
	{DIK_F14, "F14"},
	{DIK_F15, "F15"},
	{DIK_KANA, "KANA"},
	{DIK_ABNT_C1, "ABNT_C1"},
	{DIK_CONVERT, "CONVERT"},
	{DIK_NOCONVERT, "NOCONVERT"},
	{DIK_YEN, "YEN"},
	{DIK_ABNT_C2, "ABNT_C2"},
	{DIK_NUMPADEQUALS, "NUM="},
	{DIK_PREVTRACK, "PREVTRACK"},
	{DIK_AT, "@"},
	{DIK_COLON, ":"},
	{DIK_UNDERLINE, "_"},
	{DIK_KANJI, "KANJI"},
	{DIK_STOP, "."},
	{DIK_AX, "AX"},
	{DIK_UNLABELED, "???"},
	{DIK_NEXTTRACK, "NEXTTRACK"},
	{DIK_NUMPADENTER, "ENTER"},
	{DIK_RCONTROL, "RCTRL"},
	{DIK_MUTE, "MUTE"},
	{DIK_CALCULATOR, "CALC"},
	{DIK_PLAYPAUSE, "PLAY"},
	{DIK_MEDIASTOP, "MEDIASTOP"},
	{DIK_VOLUMEDOWN, "VOL-"},
	{DIK_VOLUMEUP, "VOL+"},
	{DIK_WEBHOME, "WEBHOME"},
	{DIK_NUMPADCOMMA, "NUM,"},
	{DIK_DIVIDE, "NUM/"},
	{DIK_SYSRQ, "PRTSN"},
	{DIK_RMENU, "RALT"},
	{DIK_PAUSE, "PAUSE"},
	{DIK_HOME, "HOME"},
	{DIK_UP, "UP"},
	{DIK_PRIOR, "PAGEUP"},
	{DIK_LEFT, "LEFT"},
	{DIK_RIGHT, "RIGHT"},
	{DIK_END, "END"},
	{DIK_DOWN, "DOWN"},
	{DIK_NEXT, "PAGEDOWN"},
	{DIK_INSERT, "INSERT"},
	{DIK_DELETE, "DELETE"},
	{DIK_LWIN, "LWIN"},
	{DIK_RWIN, "RWIN"},
	{DIK_APPS, "APPMENU"},
	{DIK_POWER, "POWER"},
	{DIK_SLEEP, "SLEEP"},
	{DIK_WAKE, "WAKE"},
	{DIK_WEBSEARCH, "WEBSRCH"},
	{DIK_WEBFAVORITES, "WEBFAV"},
	{DIK_WEBREFRESH, "WEBRFRSH"},
	{DIK_WEBSTOP, "WEBSTOP"},
	{DIK_WEBFORWARD, "WEBFOR"},
	{DIK_WEBBACK, "WEBBACK"},
	{DIK_MYCOMPUTER, "MYCOMP"},
	{DIK_MAIL, "MAIL"},
	{DIK_MEDIASELECT, "MEDIASEL"},
	{-1, "---"},
};

int g_unk0x009ccc48;
// The states of the devices, in the order of DirectInput.
struct MouseState {
	int move[3];
	BYTE rgbButtons[PLATFORM_MOUSE_BUTTONS];
};
struct JoystickState {
	int axes[PLATFORM_AXES];
	BYTE rgbButtons[PLATFORM_JOYSTICK_BUTTONS];
};

// GLOBAL: ISLAND2 0x009ccc50
struct MouseState g_unk0x009ccc50;
// GLOBAL: ISLAND2 0x009ccc64
char g_unk0x009ccc64[32];
// The states before those: always empty, see BUGS.md.
// GLOBAL: ISLAND2 0x009ccc84
BYTE g_unk0x009ccc84[PLATFORM_KEYS];
// GLOBAL: ISLAND2 0x009ccd88
BYTE g_unk0x009ccd88[PLATFORM_KEYS];
// GLOBAL: ISLAND2 0x009cce88
struct JoystickState g_unk0x009cce88;
// GLOBAL: ISLAND2 0x009ccf98
struct MouseState g_unk0x009ccf98;
// GLOBAL: ISLAND2 0x009ccfb0
struct JoystickState g_unk0x009ccfb0;
// GLOBAL: ISLAND2 0x009cd0c0
bool g_unk0x009cd0c0;
// GLOBAL: ISLAND2 0x009cd0d0
int g_unk0x009cd0d0;
// GLOBAL: ISLAND2 0x009cd0d4
int g_unk0x009cd0d4;
// GLOBAL: ISLAND2 0x009cd0dc
int g_unk0x009cd0dc;
// GLOBAL: ISLAND2 0x009cd0e0
int g_unk0x009cd0e0;
// GLOBAL: ISLAND2 0x009cd0e8
int g_unk0x009cd0e8;
// GLOBAL: ISLAND2 0x009cd0f0
struct sUnk0089e190 g_unk0x009cd0f0[NUM_KEYS];
// GLOBAL: ISLAND2 0x009cd360
int g_unk0x009cd360;

// FUNCTION: ISLAND2 0x0041e534
void FUN_0041e534()
{
	memset(&g_unk0x009ccc50, 0, sizeof(g_unk0x009ccc50));
	memset(&g_unk0x009ccf98, 0, sizeof(g_unk0x009ccf98));
	if (IsTestMode())
		TestModeMouse(g_unk0x009ccc50.move, g_unk0x009ccc50.rgbButtons);
	else
		PlatformMouse(g_unk0x009ccc50.move, g_unk0x009ccc50.rgbButtons);
}

// FUNCTION: ISLAND2 0x0041eabf
void FUN_0041eabf()
{
	memset(g_unk0x009ccd88, 0, sizeof(g_unk0x009ccd88));
	memset(g_unk0x009ccc84, 0, sizeof(g_unk0x009ccc84));
	if (IsTestMode())
		TestModeKeys(g_unk0x009ccd88);
	else
		PlatformKeys(g_unk0x009ccd88);
}

// FUNCTION: ISLAND2 0x0041f155
void FUN_0041f155()
{
	memset(&g_unk0x009cce88, 0, sizeof(g_unk0x009cce88));
	memset(&g_unk0x009ccfb0, 0, sizeof(g_unk0x009ccfb0));
	if (!IsTestMode())
		g_unk0x009cd0d4 = PlatformJoystick(g_unk0x009cce88.axes, g_unk0x009cce88.rgbButtons);
}

// FUNCTION: ISLAND2 0x0041f24d
int FUN_0041f24d(int a)
{
	int* setting;
	int sw, sh;
	int i, j;
	int colours;

	FUN_0041df20(&sw, &sh, &colours, &g_unk0x009ccc48);
	PlatformStartJoystick();
	g_unk0x009cd0d0 = 1;
	g_unk0x009cd0c0 = true;
	for (j = 0; j < NUM_KEYS; j++) {
		setting = FUN_004040cc(j + 4);
		g_unk0x0089e190[j].unk0x24 = *setting;
	}
	for (i = 0; i < NUM_KEYS; i++) {
		g_unk0x0089e190[i].unk0x2c = true;
		for (j = 0; j < NUM_KEYS; j++) {
			if (g_unk0x0089e190[i].unk0x20 == g_unk0x0089e190[j].unk0x24)
				g_unk0x0089e190[i].unk0x2c = false;
		}
	}
	setting = FUN_004040cc(19);
	g_unk0x0089e18c = *setting;
	return 1;
}

// FUNCTION: ISLAND2 0x0041f3cd
void FUN_0041f3cd()
{
	PlatformStopJoystick();
}

// FUNCTION: ISLAND2 0x0041f3e1
int FUN_0041f3e1()
{
	if (g_unk0x009cd0d0 > 0)
		g_unk0x009cd0d0--;
	if (g_unk0x009cd0d0)
		return 0;
	FUN_0041eabf();
	FUN_0041e534();
	return 1;
}

// FUNCTION: ISLAND2 0x0041f418
int FUN_0041f418(int device, int key)
{
	switch (device) {
	case MOUSE:
		return g_unk0x009ccc50.rgbButtons[key] & 0x80;
	case KEYBOARD:
		return g_unk0x009ccd88[key] & 0x80;
	case JOYSTICK:
		return g_unk0x009cce88.rgbButtons[key] & 0x80;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0041f476
void FUN_0041f476(int device, int key)
{
	switch (device) {
	case MOUSE:
		g_unk0x009ccc50.rgbButtons[key] = 0;
		break;
	case KEYBOARD:
		g_unk0x009ccd88[key] = 0;
		break;
	case JOYSTICK:
		g_unk0x009cce88.rgbButtons[key] = 0;
		break;
	}
}

// FUNCTION: ISLAND2 0x0041f4ba
int FUN_0041f4ba(int device, int key)
{
	switch (device) {
	case MOUSE:
		return (g_unk0x009ccc50.rgbButtons[key] & 0x80) && !(g_unk0x009ccf98.rgbButtons[key] & 0x80);
	case KEYBOARD:
		return (g_unk0x009ccd88[key] & 0x80) && !(g_unk0x009ccc84[key] & 0x80);
	case JOYSTICK:
		return (g_unk0x009cce88.rgbButtons[key] & 0x80) && !(g_unk0x009ccfb0.rgbButtons[key] & 0x80);
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0041f5a2
int FUN_0041f5a2(int device, int axis)
{
	int* setting = FUN_004040cc(20);
	float sensitivity = (*setting + 5) * 0.05f;

	switch (device) {
	case MOUSE:
		switch (axis) {
		case 0:
			return g_unk0x009ccc50.move[0] * sensitivity;
		case 1:
			return g_unk0x009ccc50.move[1] * sensitivity;
		case 2:
			return g_unk0x009ccc50.move[2] * sensitivity;
		}
		break;
	case JOYSTICK:
		switch (axis) {
		case 0:
			return g_unk0x009cce88.axes[0] / 512;
		case 1:
			return g_unk0x009cce88.axes[1] / 512;
		case 2:
			return g_unk0x009cce88.axes[2] / 512;
		case 3:
			return g_unk0x009cce88.axes[3] / 512;
		case 4:
			return g_unk0x009cce88.axes[4] / 512;
		case 5:
			return g_unk0x009cce88.axes[5] / 512;
		}
		break;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0041f6e1
int FUN_0041f6e1()
{
	if (!g_unk0x009cd0c0)
		return 0;
	if (g_unk0x009cd0d0 > 0)
		FUN_0041f3e1();
	FUN_0041eabf();
	FUN_0041e534();
	FUN_0041f155();
	return 1;
}

// FUNCTION: ISLAND2 0x0041f717
int FUN_0041f717()
{
	int pad = 0;
	int i;

	for (i = 0; i < NUM_KEYS; i++) {
		if (FUN_0041f4ba(g_unk0x0089e190[i].unk0x24 >> 16, g_unk0x0089e190[i].unk0x24 & 0xffff))
			pad |= g_unk0x0089e190[i].unk0x28;
		if (FUN_0041f4ba(g_unk0x0089e190[i].unk0x20 >> 16, g_unk0x0089e190[i].unk0x20 & 0xffff))
			pad |= g_unk0x0089e190[i].unk0x28;
	}
	if (FUN_0041f4ba(KEYBOARD, DIK_ESCAPE))
		pad = 0x40000000;
	return pad;
}

// Does what the cheat with this number is for.
// FUNCTION: ISLAND2 0x0041f7e5
void FUN_0041f7e5(int a)
{
	if (a == 2) {
		SDERROR_ASSERT(0, FILE_NAME, 758, ("You found something better than EQ?"));
	} else if (a == 3) {
		g_unk0x009ccae4 = 1;
		FUN_00419104(-1);
	} else if (a == 0)
		FUN_0086c017();
	else if (a == 1)
		FUN_00404ba7(FUN_00411495(88) + 1);
	else if (a == 4)
		FUN_004114b7(13, 1);
}

// FUNCTION: ISLAND2 0x0041f878
void FUN_0041f878()
{
	int key = FUN_004202af();
	int i;
	int partial = 0;

	if (g_unk0x009cd0e0 == key)
		return;
	g_unk0x009cd0e0 = key;
	if (!key)
		return;
	if (g_unk0x009ccc48)
		i = 2;
	else
		i = 0;
	for (; i < 6; i++) {
		if (!g_unk0x0089e580[i])
			continue;
		if (KEY(KEYBOARD, g_unk0x0089e400[i][g_unk0x009cd0dc]) == key) {
			if (!g_unk0x0089e400[i][g_unk0x009cd0dc + 1]) {
				FUN_0041f7e5(i);
				for (i = 0; i < 6; i++)
					g_unk0x0089e580[i] = 1;
				g_unk0x009cd0dc = 0;
				return;
			}
			partial = 1;
		} else
			g_unk0x0089e580[i] = 0;
	}
	if (partial)
		g_unk0x009cd0dc++;
	else {
		for (i = 0; i < 6; i++)
			g_unk0x0089e580[i] = 1;
		g_unk0x009cd0dc = 0;
	}
}

// FUNCTION: ISLAND2 0x0041f9c9
int FUN_0041f9c9(int a, struct sUnk0041f9c9* b)
{
	int pad;
	int i;

	if (!g_unk0x009cd0c0)
		return 0;
	pad = 0;
	for (i = 0; i < NUM_KEYS; i++) {
		if (FUN_0041f418(g_unk0x0089e190[i].unk0x24 >> 16, g_unk0x0089e190[i].unk0x24 & 0xffff))
			pad |= g_unk0x0089e190[i].unk0x28;
		if (FUN_0041f418(g_unk0x0089e190[i].unk0x20 >> 16, g_unk0x0089e190[i].unk0x20 & 0xffff) && g_unk0x0089e190[i].unk0x2c)
			pad |= g_unk0x0089e190[i].unk0x28;
	}
	b->unk0x04 = 0;
	b->unk0x08 = 0;
	if (g_unk0x009cd0d4 && g_unk0x0089e18c) {
		b->unk0x04 = FUN_0041f5a2(JOYSTICK, 0);
		b->unk0x08 = FUN_0041f5a2(JOYSTICK, 1);
		if (b->unk0x08 > 64)
			pad |= 0x8;
		if (b->unk0x08 < -64)
			pad |= 0x4;
		if (b->unk0x04 < -64)
			pad |= 0x1;
		if (b->unk0x04 > 64)
			pad |= 0x2;
		b->unk0x04 = 0;
		b->unk0x08 = 0;
		if (FUN_0041f4ba(JOYSTICK, 0))
			pad |= 0x10;
		if (FUN_0041f4ba(JOYSTICK, 1))
			pad |= 0x20;
		if (FUN_0041f4ba(JOYSTICK, 2))
			pad |= 0x40;
		if (FUN_0041f4ba(JOYSTICK, 3))
			pad |= 0x80;
		if (FUN_0041f4ba(JOYSTICK, 4))
			pad |= 0x1000;
		if (FUN_0041f4ba(JOYSTICK, 5))
			pad |= 0x2000;
		if (FUN_0041f4ba(JOYSTICK, 6))
			pad |= 0x4000;
		if (FUN_0041f4ba(JOYSTICK, 7))
			pad |= 0x8000;
		if (FUN_0041f4ba(JOYSTICK, 8))
			pad |= 0x10000;
		if (FUN_0041f4ba(JOYSTICK, 9))
			pad |= 0x20000;
	}
	if (FUN_0041f4ba(KEYBOARD, DIK_ESCAPE))
		pad = 0x40000000;
	if (!g_unk0x009ccc48) {
		if (FUN_0041f4ba(KEYBOARD, DIK_F8)) {
			if (!g_unk0x009cd0e8) {
				g_unk0x05de1c8c = !g_unk0x05de1c8c;
				g_unk0x009cd0e8 = 1;
			}
		} else
			g_unk0x009cd0e8 = 0;
		if (FUN_0041f4ba(KEYBOARD, DIK_F9)) {
			pad = 0x20000000;
			FUN_00404f88();
		}
		FUN_0041f4ba(KEYBOARD, DIK_F12);
		if (FUN_0041f4ba(KEYBOARD, DIK_F4)) {
			FUN_00408120();
			exit(0);
		}
	}
	if (FUN_0041f4ba(KEYBOARD, DIK_F10))
		FUN_0040a710();
	FUN_0041f878();
	if (!pad && FUN_004202af())
		pad |= 0x80000000;
	b->unk0x00 = pad;
	return pad;
}

// FUNCTION: ISLAND2 0x0041ff75
int FUN_0041ff75(struct sUnk0041f9c9* a)
{
	int pad = 0;

	if (!g_unk0x009cd0c0)
		return pad;
	if (FUN_0041f418(MOUSE, 0))
		pad |= 0x10;
	if (FUN_0041f418(MOUSE, 1))
		pad |= 0x20;
	if (FUN_0041f418(MOUSE, 2))
		pad |= 0x40;
	if (FUN_0041f418(MOUSE, 3))
		pad |= 0x80;
	a->unk0x04 = FUN_0041f5a2(MOUSE, 0);
	a->unk0x08 = -FUN_0041f5a2(MOUSE, 1);
	a->unk0x00 = pad;
	return pad;
}

// FUNCTION: ISLAND2 0x0042002b
void FUN_0042002b(int a)
{
	if (!g_unk0x009cd0c0)
		return;
	if (a)
		g_unk0x009cd0d0 = 2;
	PlatformCaptureMouse(a);
}

// FUNCTION: ISLAND2 0x00420138
int FUN_00420138()
{
	return 1;
}

// FUNCTION: ISLAND2 0x00420142
struct sUnk0089e190* FUN_00420142(int a)
{
	return &g_unk0x0089e190[a];
}

// Gives a key of the controls another key of the keyboard and keeps the old one for FUN_0042023e.
// FUNCTION: ISLAND2 0x00420152
void FUN_00420152(int a, int b)
{
	int* setting = FUN_004040cc(a + 4);
	int i;

	g_unk0x009cd0f0[a].unk0x24 = g_unk0x0089e190[a].unk0x24;
	g_unk0x009cd0f0[a].unk0x2c = g_unk0x0089e190[a].unk0x2c;
	g_unk0x009cd0f0[a].unk0x20 = 1;
	*setting = b;
	for (i = 0; i < NUM_KEYS; i++) {
		if (g_unk0x0089e190[i].unk0x20 == g_unk0x0089e190[a].unk0x24)
			g_unk0x0089e190[i].unk0x2c = true;
	}
	g_unk0x0089e190[a].unk0x24 = b;
	for (i = 0; i < NUM_KEYS; i++) {
		if (g_unk0x0089e190[i].unk0x20 == b)
			g_unk0x0089e190[i].unk0x2c = false;
	}
}

// FUNCTION: ISLAND2 0x0042023e
void FUN_0042023e()
{
	int i;

	for (i = 0; i < NUM_KEYS; i++) {
		if (g_unk0x009cd0f0[i].unk0x20 == 1) {
			g_unk0x0089e190[i].unk0x24 = g_unk0x009cd0f0[i].unk0x24;
			g_unk0x0089e190[i].unk0x2c = g_unk0x009cd0f0[i].unk0x2c;
			g_unk0x009cd0f0[i].unk0x20 = 0;
		}
	}
}

// The key or button that is down.
// FUNCTION: ISLAND2 0x004202af
int FUN_004202af()
{
	int i;

	for (i = 0; i < 8; i++) {
		if (FUN_0041f418(MOUSE, i))
			return i;
	}
	for (i = 0; i < 256; i++) {
		if (FUN_0041f418(KEYBOARD, i))
			return KEY(KEYBOARD, i);
	}
	for (i = 0; i < 128; i++) {
		if (FUN_0041f418(JOYSTICK, i))
			return KEY(JOYSTICK, i);
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0042035c
void FUN_0042035c(int a)
{
	g_unk0x009cd360 = a;
}

// Waits for a new key: one that is down and that no control uses. Returns 0 if there is none.
// FUNCTION: ISLAND2 0x00420369
int FUN_00420369()
{
	int key = 0;
	int i;
	int j;

	if (FUN_0041f418(KEYBOARD, g_unk0x009cd360 & ~KEY(KEYBOARD, 0))) {
		FUN_0041f476(KEYBOARD, g_unk0x009cd360 & ~KEY(KEYBOARD, 0));
		return g_unk0x009cd360;
	}
	for (i = 2; i < 8; i++) {
		if (FUN_0041f418(MOUSE, i)) {
			for (j = 0; j < NUM_KEYS; j++) {
				if (i == g_unk0x0089e190[j].unk0x24)
					break;
			}
			if (j == NUM_KEYS) {
				FUN_0041f476(MOUSE, i);
				key = i;
				break;
			}
		}
	}
	for (i = 0; i < 256; i++) {
		if (FUN_0041f418(KEYBOARD, i)) {
			for (j = 0; j < NUM_KEYS; j++) {
				if (KEY(KEYBOARD, i) == g_unk0x0089e190[j].unk0x24)
					break;
			}
			if (j == NUM_KEYS) {
				FUN_0041f476(KEYBOARD, i);
				key = KEY(KEYBOARD, i);
				break;
			}
		}
	}
	for (j = 0; g_unk0x0089e598[j] != -1; j++) {
		if (g_unk0x0089e598[j] == key)
			return 0;
	}
	return key;
}

// The name of a key or button.
// The keys with another name on the keyboards of other countries, from the German program (0x8a3488 to 0x8a3667).
static struct sUnk0089e5a8 frenchKeys[] = {
	{DIK_MINUS, ")"}, {DIK_Q, "A"}, {DIK_W, "Z"}, {DIK_LBRACKET, "^"}, {DIK_RBRACKET, "$$"}, {DIK_A, "Q"}, {DIK_SEMICOLON, "M"},
	{DIK_APOSTROPHE, "\xd9"}, {DIK_BACKSLASH, "*"}, {DIK_OEM_102, "<"}, {DIK_Z, "W"}, {DIK_M, ","}, {DIK_COMMA, ";"}, {DIK_PERIOD, ":"},
	{DIK_SLASH, "!"}, {-1, "---"}
};
static struct sUnk0089e5a8 germanKeys[] = {
	{DIK_GRAVE, "^"}, {DIK_MINUS, "\\\\"}, {DIK_EQUALS, "'"}, {DIK_Y, "Z"}, {DIK_Z, "Y"}, {DIK_LBRACKET, "\xdc"}, {DIK_RBRACKET, "+"},
	{DIK_SEMICOLON, "\xd6"}, {DIK_APOSTROPHE, "\xc4"}, {DIK_BACKSLASH, "#"}, {DIK_OEM_102, "<"}, {DIK_SLASH, "-"}, {-1, "---"}
};
static struct sUnk0089e5a8 dutchKeys[] = {
	{DIK_GRAVE, "@"}, {DIK_MINUS, "/"}, {DIK_EQUALS, "\xb0"}, {DIK_LBRACKET, "\""}, {DIK_RBRACKET, "*"}, {DIK_SEMICOLON, "+"},
	{DIK_APOSTROPHE, "'"}, {DIK_BACKSLASH, "<"}, {DIK_OEM_102, "]"}, {DIK_SLASH, "-"}, {-1, "---"}
};
static struct sUnk0089e5a8 spanishKeys[] = {
	{DIK_GRAVE, "\\\\"}, {DIK_MINUS, "'"}, {DIK_EQUALS, "\xa1"}, {DIK_SEMICOLON, "\xd1"}, {DIK_APOSTROPHE, "{"}, {DIK_BACKSLASH, "}"},
	{DIK_OEM_102, "<"}, {DIK_SLASH, "-"}, {-1, "---"}
};
static struct sUnk0089e5a8 italianKeys[] = {
	{DIK_GRAVE, "\\\\"}, {DIK_MINUS, "'"}, {DIK_EQUALS, "\xcc"}, {DIK_LBRACKET, "\xc8"}, {DIK_RBRACKET, "+"}, {DIK_SEMICOLON, "\xd2"},
	{DIK_APOSTROPHE, "\xc0"}, {DIK_BACKSLASH, "\xd9"}, {DIK_OEM_102, "<"}, {DIK_SLASH, "-"}, {-1, "---"}
};

// Only in the German program (0x432742): finds the language by the word for erasing, and gives the keys their names in it.
static void NameKeys()
{
	struct sUnk0089e5a8* names = frenchKeys;
	char* word = FUN_00421888(g_unk0x00974450.unk0x70, "FEERASE");
	int i, j;

	if (!stricmp(word, "SLET") || !stricmp(word, "SLETT") || !stricmp(word, "APAGAR") || !stricmp(word, "RADERA"))
		return;
	if (!stricmp(word, "WISSEN"))
		names = dutchKeys;
	if (!stricmp(word, "L\xd6" "SCHEN"))
		names = germanKeys;
	if (!stricmp(word, "ELIMINA"))
		names = italianKeys;
	if (!stricmp(word, "BORRAR"))
		names = spanishKeys;
	for (i = 0; names[i].unk0x00 != -1; i++) {
		for (j = 0; g_unk0x0089e5a8[j].unk0x00 != -1; j++) {
			if (g_unk0x0089e5a8[j].unk0x00 == names[i].unk0x00)
				g_unk0x0089e5a8[j].unk0x04 = names[i].unk0x04;
		}
	}
}

// The name as the German program returns it: with a sign that has it looked up in the texts.
static const char* KeyName(const char* name)
{
	if (IsEnglishEdition())
		return name;
	sprintf(g_unk0x009ccc64, "!%s", name);
	return g_unk0x009ccc64;
}

// FUNCTION: ISLAND2 0x004204e2
const char* FUN_004204e2(int a)
{
	static int named;
	int kind = a >> 16;
	int i;

	if (!named && !IsEnglishEdition()) {
		NameKeys();
		named = 1;
	}

	a &= 0xffff;
	switch (kind) {
	case MOUSE:
		sprintf(g_unk0x009ccc64, "MOUSE%d", a);
		return g_unk0x009ccc64;
	case KEYBOARD:
		for (i = 0; g_unk0x0089e5a8[i].unk0x00 != -1; i++) {
			if (g_unk0x0089e5a8[i].unk0x00 == a)
				return KeyName(g_unk0x0089e5a8[i].unk0x04);
		}
		break;
	case JOYSTICK:
		sprintf(g_unk0x009ccc64, "JOY:%d", a);
		return g_unk0x009ccc64;
	}
	for (i = 0; g_unk0x0089e5a8[i].unk0x00 != -1; i++) {
	}
	return KeyName(g_unk0x0089e5a8[i].unk0x04);
}

// The name of the key for a button.
// FUNCTION: ISLAND2 0x004205c1
const char* FUN_004205c1(int a)
{
	int i;

	for (i = 0; i < NUM_KEYS; i++) {
		if (g_unk0x0089e190[i].unk0x28 == a)
			return FUN_004204e2(g_unk0x0089e190[i].unk0x24);
	}
	return "---";
}

// FUNCTION: ISLAND2 0x00420610
void FUN_00420610(int a, int b, int c)
{
}
