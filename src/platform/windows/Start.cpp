// What the start code of Wine and the compiler ask for, in programs and DLLs.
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
