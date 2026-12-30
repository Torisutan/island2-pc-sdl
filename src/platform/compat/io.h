// The game includes it and uses nothing of it. Other headers of Windows need theirs.
#ifdef _WIN32
#include_next <io.h>
#else
#include <windows.h>
#endif
