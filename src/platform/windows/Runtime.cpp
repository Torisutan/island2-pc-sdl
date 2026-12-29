// What the runtime and import libraries of Wine lack when Clang builds the game for 32-bit Windows.
// All GUIDs of the DirectX headers are defined here: the libraries dxguid and strmiids of Wine lack those of DirectMusic.
#define INITGUID
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <dinput.h>
#include <dmksctrl.h>
#include <dmusici.h>
#include <dshow.h>
#include <stdlib.h>

// The compiler calls this for a virtual function that has no body.
extern "C" void __cxa_pure_virtual()
{
	abort();
}

typedef void (*Function)();

// Tables of functions that the start code of Wine calls. This compiler has none for them.
extern "C" {
Function __xi_a[1] = {0};
Function __xi_z[1] = {0};
Function __xc_a[1] = {0};
Function __xc_z[1] = {0};
Function __xt_a[1] = {0};
Function __xt_z[1] = {0};
}

// The constructors of the global objects, in the order of the linked files. The linker makes this list: -1, the functions, 0.
extern "C" Function __CTOR_LIST__[];

// Runs before WinMain. The one of Wine would call the constructors from the last to the first; Visual C++ does it from the first to the last.
extern "C" void __main()
{
	int i;

	for (i = 1; __CTOR_LIST__[i]; i++)
		__CTOR_LIST__[i]();
}
