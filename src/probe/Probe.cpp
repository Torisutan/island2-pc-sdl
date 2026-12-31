// A dinput8.dll for the retail program, to compare the port with it: the program gets the clock, the random numbers and the keys of the test mode
// (src/platform/TestMode.cpp, compiled into this DLL) and writes the same log. It changes the running program only, not its file.
//
// The addresses are those of the German edition, "LEGO Insel 2.exe" of 6406196 bytes. See docs/TESTING.md.
#define INITGUID
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <dinput.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "Manager.h"
#include "Platform.h"
#include "SDMode.h"
#include "unk00401a20.h"
#include "unk00404fb0.h"
#include "unk00411490.h"
#include "unk0041aa00.h"

#define AT(type, address) (*(type*) (address))

#define PROBE
#define EXTRA_FIRST_FRAMES 2
#define g_unk0x00975e40 AT(int, 0x976140)
#define g_unk0x00975e44 AT(struct sUnk00401b8e*, 0x976144)
#define g_unk0x009ccb00 AT(struct sUnk00401b8e*, 0x9ccf10)
#define g_unk0x00896c90 ((int*) 0x896e14)
#define g_unk0x05d39bd8 AT(struct sUnk0043d589*, 0x5d3a458)
#define g_unk0x00976078 AT(LPDIRECT3DDEVICE7, 0x976378)
#define g_unk0x0089e5a8 ((struct sUnk0089e5a8*) 0x8a3000)
// The state of the random numbers is a variable of the program, which has its own runtime library.
#define g_randomState AT(unsigned int, 0x958950)
#define srand(seed) (g_randomState = (seed))

#include "../platform/TestMode.cpp"

// The retail program is only for tests, whose clock counts frames.
unsigned long SystemTicks() { return 0; }
long long SystemCounter() { return 0; }
long long SystemCounterFrequency() { return 1; }
void SystemSleep(int milliseconds) { Sleep(milliseconds); }

#undef srand

#define PRESENT 0x40a825	   // in FUN_0040a510, after EndScene
#define PRESENTED 0x40a8b5	   // the same, after Flip or Blt
#define LOADING_PICTURE 0x43e1a0 // FUN_0042a870
#define FIRST_ZONE 0x404de6	   // in FUN_00404d69, the call of FUN_00404b87
#define ZONE_START 0x4301b1	   // FUN_0041df51
#define RANDOM 0x857ed0	   // rand
#define SEED 0x432e8b
#define IS_WINDOW 0x892958	   // g_unk0x0089285c, read at PRESENT
#define TICKS 0x9cd4a4		   // g_unk0x009ccc3c
#define IMPORT_TICKS 0x5de44bc
#define IMPORT_COUNTER 0x5de44cc
#define IMPORT_FREQUENCY 0x5de44d0
#define IMPORT_START_STREAM 0x5de4724
#define IMPORT_STREAM_STATUS 0x5de473c

static void SetFpu();
static int resets;

static DWORD WINAPI Ticks()
{
	SetFpu();
	return PlatformTicks();
}

static BOOL WINAPI Counter(LARGE_INTEGER* counter)
{
	counter->QuadPart = PlatformCounter();
	return TRUE;
}

static BOOL WINAPI Frequency(LARGE_INTEGER* frequency)
{
	frequency->QuadPart = PlatformCounterFrequency();
	return TRUE;
}

// Direct3D 7 sets the FPU to 24 bits when a program does not ask it to keep the state, and this one does not. Wine does not leave it so.
static void SetFpu()
{
	unsigned short control = 0x007f;
	unsigned short old;

	__asm__("fnstcw %0" : "=m"(old));
	if (old != control && trace && resets++ < 200)
		fprintf(trace, "  FPU was reset to %04x, seen from %p\n", old, __builtin_return_address(0));
	__asm__("fldcw %0" : : "m"(control));
}

static void(WINAPI* realStartStream)(void* stream);

static void WINAPI StartStream(void* stream)
{
	typedef void(WINAPI* Position)(void* stream, long* length, long* position);
	Position position = (Position) GetProcAddress(GetModuleHandleA("mss32.dll"), "_AIL_stream_ms_position@12");
	long length = 0;

	realStartStream(stream);
	if (stream)
		position(stream, &length, NULL);
	TestModeStartStream(stream, length);
}

static int WINAPI StreamStatus(void* stream)
{
	return TestModeStreamStatus(stream);
}

// The program takes the time as the seed. What is made for the main menu gets its random numbers before ZoneStart.
static void __cdecl Seed()
{
	g_randomState = PlatformSeed();
}

static void __cdecl ZoneStart()
{
	SetFpu();
	TestModeZone();
	AT(DWORD, TICKS) = PlatformTicks();
}

static int __cdecl Present()
{
	int show = TestModeFrame();

	SetFpu();
	return show;
}

// Called in place of the instruction that reads IS_WINDOW.
static void __declspec(naked) PresentHook()
{
	__asm {
		pushad
		call Present
		test eax, eax
		popad
		jz hidden
		mov eax, dword ptr ds:[0x892958]
		ret
	hidden:
		add esp, 4
		push 0x40a8b5
		ret
	}
}

static int __cdecl Random()
{
	TestModeRandom((void* const*) __builtin_frame_address(0));
	g_randomState = g_randomState * 214013 + 2531011;
	return (g_randomState >> 16) & 0x7fff;
}

static void Write(DWORD address, const void* data, int size)
{
	DWORD old;

	VirtualProtect((void*) address, size, PAGE_EXECUTE_READWRITE, &old);
	memcpy((void*) address, data, size);
	VirtualProtect((void*) address, size, old, &old);
	FlushInstructionCache(GetCurrentProcess(), (void*) address, size);
}

static void WriteJump(DWORD address, unsigned char opcode, void* target)
{
	unsigned char code[5];

	code[0] = opcode;
	*(DWORD*) (code + 1) = (DWORD) target - address - 5;
	Write(address, code, sizeof(code));
}

static void WritePointer(DWORD address, void* target)
{
	Write(address, &target, sizeof(target));
}

// Movies end when a key is pressed.
static BOOL CALLBACK PressKey(HWND window, LPARAM process)
{
	DWORD owner;

	GetWindowThreadProcessId(window, &owner);
	if (owner == (DWORD) process && IsWindowVisible(window))
		PostMessage(window, WM_KEYDOWN, 'A', 0);
	return TRUE;
}

static DWORD WINAPI SkipMovies(void*)
{
	while (!zone) {
		Sleep(500);
		EnumWindows(PressKey, GetCurrentProcessId());
	}
	return 0;
}

// Keyboard, mouse and joystick: only what the script does.
class Device : public IDirectInputDevice8A {
public:
	Device(int isKeyboard, int isMouse) : isKeyboard(isKeyboard), isMouse(isMouse) {}
	STDMETHOD(QueryInterface)(REFIID, void**) { return E_NOINTERFACE; }
	STDMETHOD_(ULONG, AddRef)() { return 1; }
	STDMETHOD_(ULONG, Release)() { return 0; }
	STDMETHOD(GetCapabilities)(LPDIDEVCAPS) { return DI_OK; }
	STDMETHOD(EnumObjects)(LPDIENUMDEVICEOBJECTSCALLBACKA, LPVOID, DWORD) { return DI_OK; }
	STDMETHOD(GetProperty)(REFGUID, LPDIPROPHEADER) { return DI_OK; }
	STDMETHOD(SetProperty)(REFGUID, LPCDIPROPHEADER) { return DI_OK; }
	STDMETHOD(Acquire)() { return DI_OK; }
	STDMETHOD(Unacquire)() { return DI_OK; }
	STDMETHOD(GetDeviceState)(DWORD size, LPVOID data)
	{
		memset(data, 0, size);
		if (isKeyboard)
			TestModeKeys((unsigned char*) data);
		if (isMouse)
			TestModeMouse((int*) data, ((DIMOUSESTATE2*) data)->rgbButtons);
		return DI_OK;
	}
	STDMETHOD(GetDeviceData)(DWORD, LPDIDEVICEOBJECTDATA, LPDWORD count, DWORD)
	{
		*count = 0;
		return DI_OK;
	}
	STDMETHOD(SetDataFormat)(LPCDIDATAFORMAT) { return DI_OK; }
	STDMETHOD(SetEventNotification)(HANDLE) { return DI_OK; }
	STDMETHOD(SetCooperativeLevel)(HWND, DWORD) { return DI_OK; }
	STDMETHOD(GetObjectInfo)(LPDIDEVICEOBJECTINSTANCEA, DWORD, DWORD) { return DI_OK; }
	STDMETHOD(GetDeviceInfo)(LPDIDEVICEINSTANCEA) { return DI_OK; }
	STDMETHOD(RunControlPanel)(HWND, DWORD) { return DI_OK; }
	STDMETHOD(Initialize)(HINSTANCE, DWORD, REFGUID) { return DI_OK; }
	STDMETHOD(CreateEffect)(REFGUID, LPCDIEFFECT, LPDIRECTINPUTEFFECT*, LPUNKNOWN) { return E_NOTIMPL; }
	STDMETHOD(EnumEffects)(LPDIENUMEFFECTSCALLBACKA, LPVOID, DWORD) { return DI_OK; }
	STDMETHOD(GetEffectInfo)(LPDIEFFECTINFOA, REFGUID) { return E_NOTIMPL; }
	STDMETHOD(GetForceFeedbackState)(LPDWORD) { return E_NOTIMPL; }
	STDMETHOD(SendForceFeedbackCommand)(DWORD) { return E_NOTIMPL; }
	STDMETHOD(EnumCreatedEffectObjects)(LPDIENUMCREATEDEFFECTOBJECTSCALLBACK, LPVOID, DWORD) { return DI_OK; }
	STDMETHOD(Escape)(LPDIEFFESCAPE) { return E_NOTIMPL; }
	STDMETHOD(Poll)() { return DI_OK; }
	STDMETHOD(SendDeviceData)(DWORD, LPCDIDEVICEOBJECTDATA, LPDWORD, DWORD) { return E_NOTIMPL; }
	STDMETHOD(EnumEffectsInFile)(LPCSTR, LPDIENUMEFFECTSINFILECALLBACK, LPVOID, DWORD) { return E_NOTIMPL; }
	STDMETHOD(WriteEffectToFile)(LPCSTR, DWORD, LPDIFILEEFFECT, DWORD) { return E_NOTIMPL; }
	STDMETHOD(BuildActionMap)(LPDIACTIONFORMATA, LPCSTR, DWORD) { return E_NOTIMPL; }
	STDMETHOD(SetActionMap)(LPDIACTIONFORMATA, LPCSTR, DWORD) { return E_NOTIMPL; }
	STDMETHOD(GetImageInfo)(LPDIDEVICEIMAGEINFOHEADERA) { return E_NOTIMPL; }

private:
	int isKeyboard;
	int isMouse;
};

class Input : public IDirectInput8A {
public:
	STDMETHOD(QueryInterface)(REFIID, void**) { return E_NOINTERFACE; }
	STDMETHOD_(ULONG, AddRef)() { return 1; }
	STDMETHOD_(ULONG, Release)() { return 0; }
	STDMETHOD(CreateDevice)(REFGUID id, LPDIRECTINPUTDEVICE8A* device, LPUNKNOWN)
	{
		static Device keyboard(1, 0);
		static Device mouse(0, 1);
		static Device other(0, 0);

		*device = IsEqualGUID(id, GUID_SysKeyboard) ? &keyboard : IsEqualGUID(id, GUID_SysMouse) ? &mouse : &other;
		return DI_OK;
	}
	STDMETHOD(EnumDevices)(DWORD, LPDIENUMDEVICESCALLBACKA, LPVOID, DWORD) { return DI_OK; }
	STDMETHOD(GetDeviceStatus)(REFGUID) { return DI_OK; }
	STDMETHOD(RunControlPanel)(HWND, DWORD) { return DI_OK; }
	STDMETHOD(Initialize)(HINSTANCE, DWORD) { return DI_OK; }
	STDMETHOD(FindDevice)(REFGUID, LPCSTR, LPGUID) { return E_NOTIMPL; }
	STDMETHOD(EnumDevicesBySemantics)(LPCSTR, LPDIACTIONFORMATA, LPDIENUMDEVICESBYSEMANTICSCBA, LPVOID, DWORD) { return DI_OK; }
	STDMETHOD(ConfigureDevices)(LPDICONFIGUREDEVICESCALLBACK, LPDICONFIGUREDEVICESPARAMSA, DWORD, LPVOID) { return E_NOTIMPL; }
};

// The first that the program calls here, before the main menu.
extern "C" __declspec(dllexport) HRESULT WINAPI DirectInput8Create(HINSTANCE, DWORD, REFIID, LPVOID* out, LPUNKNOWN)
{
	static const unsigned char expected[5] = {0xa1, 0x58, 0x29, 0x89, 0x00};
	static const unsigned char ret = 0xc3;
	static Input input;

	*out = &input;
	StartTestMode(GetCommandLineA());
	if (!IsTestMode())
		Fail("no /test: in", GetCommandLineA());
	if (memcmp((void*) PRESENT, expected, sizeof(expected)))
		Fail("this is not the program that the probe was made for", "");
	WritePointer(IMPORT_TICKS, (void*) Ticks);
	WritePointer(IMPORT_COUNTER, (void*) Counter);
	WritePointer(IMPORT_FREQUENCY, (void*) Frequency);
	*(DWORD*) &realStartStream = AT(DWORD, IMPORT_START_STREAM);
	WritePointer(IMPORT_START_STREAM, (void*) StartStream);
	WritePointer(IMPORT_STREAM_STATUS, (void*) StreamStatus);
	Write(LOADING_PICTURE, &ret, 1);
	WriteJump(RANDOM, 0xe9, (void*) Random);
	WriteJump(SEED, 0xe9, (void*) Seed);
	Seed();
	WriteJump(ZONE_START, 0xe9, (void*) ZoneStart);
	WriteJump(PRESENT, 0xe8, (void*) PresentHook);
	if (startZone >= 0)
		WriteJump(FIRST_ZONE, 0xe8, (void*) PlatformStartZone);
	else
		CreateThread(NULL, 0, SkipMovies, NULL, 0, NULL);
	return DI_OK;
}
