#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdio.h>

// What the game takes from outside: the time, the seed of its random numbers, the window, the keys; and the end of its frames.
// In test mode (/test:<script>, see docs/TESTING.md) all of it is fixed, so that two runs are the same.

// Milliseconds, like GetTickCount.
unsigned long PlatformTicks();
// A fine clock and its steps per second, like QueryPerformanceCounter.
long long PlatformCounter();
long long PlatformCounterFrequency();
int PlatformSeed();
// The length of a frame, as measured, or as it should be if it is near that. The game calculates 30 frames per second, whatever the screen shows, and a frame that is
// a little longer or shorter would only make its movements uneven.
long long PlatformFrameLength(long long measured, long long wanted);
// Whether showing a frame takes as long as it should, so that nothing else has to wait.
int PlatformKeepsRate();
// While the game loads, pictures are shown at once, and none in between.
void PlatformSetLoading(int loading);
int PlatformIsLoading();
void PlatformSleep(int milliseconds);
// The same without test mode (src/platform/sdl/Time.cpp).
unsigned long SystemTicks();
long long SystemCounter();
long long SystemCounterFrequency();
void SystemSleep(int milliseconds);

// Files, named as on Windows: \ or / between the folders, no difference between upper and lower case. Names are relative to the folder of the game.
FILE* PlatformOpen(const char* name, const char* mode);
int PlatformExists(const char* name);
// The folder that the saved games, settings, photos and logs go into, whatever folder the game names them with. The name is in UTF-8. Returns 0 if it cannot
// be made. Without this call they go beside the files of the game, as in the original.
int PlatformSetDataFolder(const char* folder);
// Where a file of that name goes.
void PlatformUserPath(char* path, size_t size, const char* name);
void PlatformRemove(const char* name);
// In a folder for this user, if the one of the game cannot be written to.
FILE* PlatformOpenUserFile(const char* name, const char* mode);
// The names of all files in a folder with an extension, sorted. PlatformNextFile returns NULL after the last one.
struct PlatformSearch;
struct PlatformSearch* PlatformStartSearch(const char* folder, const char* extension);
const char* PlatformNextFile(struct PlatformSearch* search);
void PlatformEndSearch(struct PlatformSearch* search);
// Makes the folder of the game the current one: that of the option /game:<folder>, which it takes out of the options, or the one beside the program.
// It also takes out /data:<folder>. Without the game it shows a message and ends the program with PLATFORM_NO_GAME.
void PlatformEnterGameFolder(char* commandLine);

// The window. It has no border until PlatformShowInWindow, because DirectDraw fills the screen with it.
void PlatformOpenWindow(const char* title, int width, int height);
void PlatformWindowTitle(const char* title);
void PlatformShowInWindow(int width, int height);
void PlatformMinimize();
void PlatformRestore();
// Shows a message and ends the program, if the game cannot start.
[[noreturn]] void PlatformFail(const char* text);
// recomplauncher.json has this number: RecompLauncher then shows a message of its own.
#define PLATFORM_NO_GAME 20
[[noreturn]] void PlatformFailWith(const char* text, int result);
// The game always draws a screen of 4:3. In a wider picture the world goes on at both sides of it, by this many of its pixels when it is this wide. 0 with
// DirectX, and in tests without the option /aspect:<width>:<height>.
int PlatformSide(int width);
// How much wider the picture is than that screen: exactly 1 without the sides.
float PlatformStretch(int width);
// The HWND in the 32-bit Windows program, for DirectX.
void* PlatformNativeWindow();
// From here to PlatformCheckVulkan: not in that program. A window over the whole screen, with the resolution the screen has.
void PlatformFillScreen();
void PlatformWindowPixels(int* width, int* height);
// Width / height of the whole picture as it is shown: 4:3, or wider.
double PlatformShape();
// What to draw with: /renderer opengl (which is used without the option), vulkan or none. /opengles is OpenGL too, but always ES.
enum { PLATFORM_NO_RENDERER, PLATFORM_OPENGL, PLATFORM_OPENGLES, PLATFORM_VULKAN };
int PlatformRenderer();
// Whether /size:<width>x<height> asks for one of the sizes of the game.
int PlatformWantedSize(int* width, int* height);
// How many pixels /pixels:<width>x<height> asks the picture to have at most, whatever the window has.
int PlatformWantedPixels(int* width, int* height);
// How many pixels the picture has, and how many pictures the screen shows per second.
void PlatformPicturePixels(int* width, int* height);
int PlatformRefreshRate();
// /between:<percent>: the pictures of a test are drawn that far on the way from the frame before; -1 without it.
int PlatformWantedBetween();
// Not with /nobetween: then only the 30 pictures per second that the game calculates are shown, as they are.
int PlatformShowsBetween();
// Whether the game shows and plays what its makers left in its files and the original never uses. Not with /norestored, and in a test only with /restored.
int PlatformRestores();
// Whether there are also the obstacles that the makers have hidden, which makes some games harder.
int PlatformIsHarder();
// Whether the main menu has the list of the levels of the makers. Nothing is saved then.
int PlatformShowsLevels();
// What /aspect:<width>:<height> asks for, or 0.
double PlatformWantedShape();
// OpenGL, for src/platform/gl. The window has 3.3, or ES 3.0 if there is no 3.3.
void* PlatformGLFunction(const char* name);
int PlatformIsGLES();
void PlatformShowGL();
// Vulkan, for src/platform/vulkan: its first function, or NULL; which extensions an instance needs for the window; the VkSurfaceKHR of the window for a
// VkInstance, or 0 if there is none. /checkvulkan switches on the checks of Vulkan.
void* PlatformVulkanFunctions();
const char* const* PlatformVulkanExtensions(unsigned int* count);
int PlatformVulkanSurface(void* instance, void* surface);
int PlatformCheckVulkan();
// Hides the mouse pointer and keeps it in the window; only its movement counts then.
void PlatformCaptureMouse(int capture);
void PlatformShowPointer(int show);

enum {
	PLATFORM_NOTHING,
	PLATFORM_QUIT,
	// The window has become the one that gets the keys, or another one has.
	PLATFORM_ACTIVE,
	PLATFORM_INACTIVE
};
// Takes the next event. After PLATFORM_QUIT it always returns that.
int PlatformNextEvent();
// Whether a key was pressed since the last call, or goes on being pressed. It counts the events that PlatformNextEvent has taken.
int PlatformKeyPressed();
// Waits for an event, at most a tenth of a second.
void PlatformWaitEvent();

#define PLATFORM_KEYS 256
#define PLATFORM_MOUSE_BUTTONS 8
#define PLATFORM_AXES 6
#define PLATFORM_JOYSTICK_BUTTONS 128
// What is down has 0x80. The keys are numbered as in keynames.h.
void PlatformKeys(unsigned char* keys);
// How far the mouse has moved since the last call: right, down, and the wheel. Buttons: left, right, middle, two more.
void PlatformMouse(int* move, unsigned char* buttons);
void PlatformStartJoystick();
void PlatformStopJoystick();
// Axes from -65536 to 65536. Returns 0 if there is none.
int PlatformJoystick(int* axes, unsigned char* buttons);

// The zone given with /zone:<number>, to start there and not in the main menu; or -1.
int PlatformStartZone();

// Reads /test:<script>, /zone:<number>, /renderer, /opengles, /checkvulkan, /recordsound, /size, /pixels and /aspect from the command line. The other functions work without it.
void StartTestMode(const char* commandLine);
int IsTestMode();
void SetTestMode();
// Sets the bytes of the keys that the script holds down, numbered as DirectInput does.
void TestModeKeys(unsigned char* keys);
// The same for the mouse, as PlatformMouse gives it.
void TestModeMouse(int* move, unsigned char* buttons);
// Speech, for which the story waits, lasts as many frames as its length says (in milliseconds). The status is one of Miles: 4 plays, 2 is at the end.
void TestModeStartStream(void* stream, int length);
// Writes a line into the log of a test.
void TestModeNote(const char* what, const char* name);
int TestModeStreamStatus(void* stream);
// The clock of the test for the sounds, in milliseconds. Unlike with PlatformTicks, it makes no difference how often they ask.
unsigned long TestModeTicks();
// Whether /recordsound asks for test.wav with all that would be heard.
int TestModeRecordsSound();
// What the next random number comes from (src/platform/Random.cpp), and to call for each number, with the frame pointer of the caller.
extern unsigned int g_randomState;
void TestModeRandom(void* const* frame);
// To call when a zone starts.
void TestModeZone();
// To call before a finished frame is shown. Returns whether it has to be shown.
int TestModeFrame();

#endif
