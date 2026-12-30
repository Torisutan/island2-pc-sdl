// Keyboard, mouse and joystick.
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <string.h>

#include "Platform.h"
#include "keynames.h"
#include "sdl/Sdl.h"

struct Key {
	SDL_Scancode scancode;
	int number;
};

// Both name places on the keyboard, not letters.
static const struct Key keyNumbers[] = {
	{SDL_SCANCODE_ESCAPE, DIK_ESCAPE},
	{SDL_SCANCODE_1, DIK_1},
	{SDL_SCANCODE_2, DIK_2},
	{SDL_SCANCODE_3, DIK_3},
	{SDL_SCANCODE_4, DIK_4},
	{SDL_SCANCODE_5, DIK_5},
	{SDL_SCANCODE_6, DIK_6},
	{SDL_SCANCODE_7, DIK_7},
	{SDL_SCANCODE_8, DIK_8},
	{SDL_SCANCODE_9, DIK_9},
	{SDL_SCANCODE_0, DIK_0},
	{SDL_SCANCODE_MINUS, DIK_MINUS},
	{SDL_SCANCODE_EQUALS, DIK_EQUALS},
	{SDL_SCANCODE_BACKSPACE, DIK_BACK},
	{SDL_SCANCODE_TAB, DIK_TAB},
	{SDL_SCANCODE_Q, DIK_Q},
	{SDL_SCANCODE_W, DIK_W},
	{SDL_SCANCODE_E, DIK_E},
	{SDL_SCANCODE_R, DIK_R},
	{SDL_SCANCODE_T, DIK_T},
	{SDL_SCANCODE_Y, DIK_Y},
	{SDL_SCANCODE_U, DIK_U},
	{SDL_SCANCODE_I, DIK_I},
	{SDL_SCANCODE_O, DIK_O},
	{SDL_SCANCODE_P, DIK_P},
	{SDL_SCANCODE_LEFTBRACKET, DIK_LBRACKET},
	{SDL_SCANCODE_RIGHTBRACKET, DIK_RBRACKET},
	{SDL_SCANCODE_RETURN, DIK_RETURN},
	{SDL_SCANCODE_LCTRL, DIK_LCONTROL},
	{SDL_SCANCODE_A, DIK_A},
	{SDL_SCANCODE_S, DIK_S},
	{SDL_SCANCODE_D, DIK_D},
	{SDL_SCANCODE_F, DIK_F},
	{SDL_SCANCODE_G, DIK_G},
	{SDL_SCANCODE_H, DIK_H},
	{SDL_SCANCODE_J, DIK_J},
	{SDL_SCANCODE_K, DIK_K},
	{SDL_SCANCODE_L, DIK_L},
	{SDL_SCANCODE_SEMICOLON, DIK_SEMICOLON},
	{SDL_SCANCODE_APOSTROPHE, DIK_APOSTROPHE},
	{SDL_SCANCODE_GRAVE, DIK_GRAVE},
	{SDL_SCANCODE_LSHIFT, DIK_LSHIFT},
	{SDL_SCANCODE_BACKSLASH, DIK_BACKSLASH},
	{SDL_SCANCODE_Z, DIK_Z},
	{SDL_SCANCODE_X, DIK_X},
	{SDL_SCANCODE_C, DIK_C},
	{SDL_SCANCODE_V, DIK_V},
	{SDL_SCANCODE_B, DIK_B},
	{SDL_SCANCODE_N, DIK_N},
	{SDL_SCANCODE_M, DIK_M},
	{SDL_SCANCODE_COMMA, DIK_COMMA},
	{SDL_SCANCODE_PERIOD, DIK_PERIOD},
	{SDL_SCANCODE_SLASH, DIK_SLASH},
	{SDL_SCANCODE_RSHIFT, DIK_RSHIFT},
	{SDL_SCANCODE_KP_MULTIPLY, DIK_MULTIPLY},
	{SDL_SCANCODE_LALT, DIK_LMENU},
	{SDL_SCANCODE_SPACE, DIK_SPACE},
	{SDL_SCANCODE_CAPSLOCK, DIK_CAPITAL},
	{SDL_SCANCODE_F1, DIK_F1},
	{SDL_SCANCODE_F2, DIK_F2},
	{SDL_SCANCODE_F3, DIK_F3},
	{SDL_SCANCODE_F4, DIK_F4},
	{SDL_SCANCODE_F5, DIK_F5},
	{SDL_SCANCODE_F6, DIK_F6},
	{SDL_SCANCODE_F7, DIK_F7},
	{SDL_SCANCODE_F8, DIK_F8},
	{SDL_SCANCODE_F9, DIK_F9},
	{SDL_SCANCODE_F10, DIK_F10},
	{SDL_SCANCODE_NUMLOCKCLEAR, DIK_NUMLOCK},
	{SDL_SCANCODE_SCROLLLOCK, DIK_SCROLL},
	{SDL_SCANCODE_KP_7, DIK_NUMPAD7},
	{SDL_SCANCODE_KP_8, DIK_NUMPAD8},
	{SDL_SCANCODE_KP_9, DIK_NUMPAD9},
	{SDL_SCANCODE_KP_MINUS, DIK_SUBTRACT},
	{SDL_SCANCODE_KP_4, DIK_NUMPAD4},
	{SDL_SCANCODE_KP_5, DIK_NUMPAD5},
	{SDL_SCANCODE_KP_6, DIK_NUMPAD6},
	{SDL_SCANCODE_KP_PLUS, DIK_ADD},
	{SDL_SCANCODE_KP_1, DIK_NUMPAD1},
	{SDL_SCANCODE_KP_2, DIK_NUMPAD2},
	{SDL_SCANCODE_KP_3, DIK_NUMPAD3},
	{SDL_SCANCODE_KP_0, DIK_NUMPAD0},
	{SDL_SCANCODE_KP_PERIOD, DIK_DECIMAL},
	{SDL_SCANCODE_NONUSBACKSLASH, DIK_OEM_102},
	{SDL_SCANCODE_F11, DIK_F11},
	{SDL_SCANCODE_F12, DIK_F12},
	{SDL_SCANCODE_F13, DIK_F13},
	{SDL_SCANCODE_F14, DIK_F14},
	{SDL_SCANCODE_F15, DIK_F15},
	{SDL_SCANCODE_INTERNATIONAL2, DIK_KANA},
	{SDL_SCANCODE_INTERNATIONAL1, DIK_ABNT_C1},
	{SDL_SCANCODE_INTERNATIONAL4, DIK_CONVERT},
	{SDL_SCANCODE_INTERNATIONAL5, DIK_NOCONVERT},
	{SDL_SCANCODE_INTERNATIONAL3, DIK_YEN},
	{SDL_SCANCODE_KP_EQUALS, DIK_NUMPADEQUALS},
	{SDL_SCANCODE_MEDIA_PREVIOUS_TRACK, DIK_PREVTRACK},
	{SDL_SCANCODE_MEDIA_NEXT_TRACK, DIK_NEXTTRACK},
	{SDL_SCANCODE_KP_ENTER, DIK_NUMPADENTER},
	{SDL_SCANCODE_RCTRL, DIK_RCONTROL},
	{SDL_SCANCODE_MUTE, DIK_MUTE},
	{SDL_SCANCODE_MEDIA_PLAY_PAUSE, DIK_PLAYPAUSE},
	{SDL_SCANCODE_MEDIA_STOP, DIK_MEDIASTOP},
	{SDL_SCANCODE_VOLUMEDOWN, DIK_VOLUMEDOWN},
	{SDL_SCANCODE_VOLUMEUP, DIK_VOLUMEUP},
	{SDL_SCANCODE_AC_HOME, DIK_WEBHOME},
	{SDL_SCANCODE_KP_COMMA, DIK_NUMPADCOMMA},
	{SDL_SCANCODE_KP_DIVIDE, DIK_DIVIDE},
	{SDL_SCANCODE_PRINTSCREEN, DIK_SYSRQ},
	{SDL_SCANCODE_RALT, DIK_RMENU},
	{SDL_SCANCODE_PAUSE, DIK_PAUSE},
	{SDL_SCANCODE_HOME, DIK_HOME},
	{SDL_SCANCODE_UP, DIK_UP},
	{SDL_SCANCODE_PAGEUP, DIK_PRIOR},
	{SDL_SCANCODE_LEFT, DIK_LEFT},
	{SDL_SCANCODE_RIGHT, DIK_RIGHT},
	{SDL_SCANCODE_END, DIK_END},
	{SDL_SCANCODE_DOWN, DIK_DOWN},
	{SDL_SCANCODE_PAGEDOWN, DIK_NEXT},
	{SDL_SCANCODE_INSERT, DIK_INSERT},
	{SDL_SCANCODE_DELETE, DIK_DELETE},
	{SDL_SCANCODE_LGUI, DIK_LWIN},
	{SDL_SCANCODE_RGUI, DIK_RWIN},
	{SDL_SCANCODE_APPLICATION, DIK_APPS},
	{SDL_SCANCODE_POWER, DIK_POWER},
	{SDL_SCANCODE_SLEEP, DIK_SLEEP},
	{SDL_SCANCODE_WAKE, DIK_WAKE},
	{SDL_SCANCODE_AC_SEARCH, DIK_WEBSEARCH},
	{SDL_SCANCODE_AC_BOOKMARKS, DIK_WEBFAVORITES},
	{SDL_SCANCODE_AC_REFRESH, DIK_WEBREFRESH},
	{SDL_SCANCODE_AC_STOP, DIK_WEBSTOP},
	{SDL_SCANCODE_AC_FORWARD, DIK_WEBFORWARD},
	{SDL_SCANCODE_AC_BACK, DIK_WEBBACK},
	{SDL_SCANCODE_MEDIA_SELECT, DIK_MEDIASELECT},
};

static float wheel;
static SDL_Gamepad* gamepad;
static SDL_Joystick* joystick;

void PlatformKeys(unsigned char* keys)
{
	int count;
	const bool* state = SDL_GetKeyboardState(&count);
	int i;

	memset(keys, 0, PLATFORM_KEYS);
	for (i = 0; i < (int) (sizeof(keyNumbers) / sizeof(keyNumbers[0])); i++) {
		if (keyNumbers[i].scancode < count && state[keyNumbers[i].scancode])
			keys[keyNumbers[i].number] = 0x80;
	}
}

void PlatformMouse(int* move, unsigned char* buttons)
{
	// What is less than one step waits for the next call.
	static float restX, restY;
	float x, y;
	SDL_MouseButtonFlags state = SDL_GetRelativeMouseState(&x, &y);

	restX += x;
	restY += y;
	move[0] = (int) restX;
	move[1] = (int) restY;
	// One notch is 120.
	move[2] = (int) (wheel * 120.0f);
	restX -= (float) move[0];
	restY -= (float) move[1];
	wheel = 0.0f;
	memset(buttons, 0, PLATFORM_MOUSE_BUTTONS);
	buttons[0] = (unsigned char) (state & SDL_BUTTON_LMASK ? 0x80 : 0);
	buttons[1] = (unsigned char) (state & SDL_BUTTON_RMASK ? 0x80 : 0);
	buttons[2] = (unsigned char) (state & SDL_BUTTON_MMASK ? 0x80 : 0);
	buttons[3] = (unsigned char) (state & SDL_BUTTON_X1MASK ? 0x80 : 0);
	buttons[4] = (unsigned char) (state & SDL_BUTTON_X2MASK ? 0x80 : 0);
}

static void CloseJoystick()
{
	if (gamepad)
		SDL_CloseGamepad(gamepad);
	if (joystick)
		SDL_CloseJoystick(joystick);
	gamepad = NULL;
	joystick = NULL;
}

// Takes the first one, as the original does.
static void OpenJoystick()
{
	int count;
	SDL_JoystickID* ids = SDL_GetJoysticks(&count);
	int i;

	if (!ids)
		return;
	for (i = 0; i < count && !gamepad && !joystick; i++) {
		if (SDL_IsGamepad(ids[i]))
			gamepad = SDL_OpenGamepad(ids[i]);
		if (!gamepad)
			joystick = SDL_OpenJoystick(ids[i]);
	}
	SDL_free(ids);
}

void PlatformStartJoystick()
{
	if (IsTestMode())
		return;
	SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "0");
	if (SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMEPAD))
		OpenJoystick();
}

void PlatformStopJoystick()
{
	CloseJoystick();
}

void InputEvent(const SDL_Event* event)
{
	SDL_JoystickID mine;

	switch (event->type) {
	case SDL_EVENT_MOUSE_WHEEL:
		wheel += event->wheel.y;
		break;
	case SDL_EVENT_JOYSTICK_ADDED:
		if (!gamepad && !joystick)
			OpenJoystick();
		break;
	case SDL_EVENT_JOYSTICK_REMOVED:
		mine = gamepad ? SDL_GetGamepadID(gamepad) : joystick ? SDL_GetJoystickID(joystick) : 0;
		if (event->jdevice.which == mine) {
			CloseJoystick();
			OpenJoystick();
		}
		break;
	}
}

// As the original sets up DirectInput: 5 % in the middle count as nothing, 95 % as all, and the ends are 65536.
static int Axis(int value)
{
	float x = (float) value / 32767.0f;
	float size = SDL_fabsf(x);

	if (size <= 0.05f)
		return 0;
	size = SDL_min((size - 0.05f) / 0.9f, 1.0f);
	return (int) (x < 0.0f ? -size * 65536.0f : size * 65536.0f);
}

int PlatformJoystick(int* axes, unsigned char* buttons)
{
	// A controller for the Xbox has them in this order with DirectInput.
	static const SDL_GamepadButton order[] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_BUTTON_NORTH,
		SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_BACK, SDL_GAMEPAD_BUTTON_START,
		SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_BUTTON_RIGHT_STICK};
	int i;

	memset(axes, 0, PLATFORM_AXES * sizeof(int));
	memset(buttons, 0, PLATFORM_JOYSTICK_BUTTONS);
	if (gamepad) {
		axes[0] = Axis(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTX));
		axes[1] = Axis(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTY));
		axes[2] = Axis(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) - SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER));
		axes[3] = Axis(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHTX));
		axes[4] = Axis(SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHTY));
		for (i = 0; i < (int) (sizeof(order) / sizeof(order[0])); i++)
			buttons[i] = SDL_GetGamepadButton(gamepad, order[i]) ? 0x80 : 0;
		return 1;
	}
	if (joystick) {
		for (i = 0; i < PLATFORM_AXES && i < SDL_GetNumJoystickAxes(joystick); i++)
			axes[i] = Axis(SDL_GetJoystickAxis(joystick, i));
		for (i = 0; i < PLATFORM_JOYSTICK_BUTTONS && i < SDL_GetNumJoystickButtons(joystick); i++)
			buttons[i] = SDL_GetJoystickButton(joystick, i) ? 0x80 : 0;
		return 1;
	}
	return 0;
}
