#ifndef MSFMV_H
#define MSFMV_H

#include <windows.h>
#include <dshow.h>

// An error and its name.
struct sUnk0094c0a0 {
	HRESULT unk0x00;
	const char* unk0x04;
};

// GLOBAL: ISLAND2 0x0094c0a0
extern struct sUnk0094c0a0 g_unk0x0094c0a0[18];

// A movie plays.
// GLOBAL: ISLAND2 0x05d516e8
extern int g_unk0x05d516e8;
// The window it plays in.
// GLOBAL: ISLAND2 0x05d516ec
extern HWND g_unk0x05d516ec;
// A key stops it.
// GLOBAL: ISLAND2 0x05d516f0
extern int g_unk0x05d516f0;
// GLOBAL: ISLAND2 0x05d516f4
extern IGraphBuilder* g_unk0x05d516f4;
// GLOBAL: ISLAND2 0x05d516f8
extern IMediaControl* g_unk0x05d516f8;
// GLOBAL: ISLAND2 0x05d516fc
extern IMediaEventEx* g_unk0x05d516fc;
// GLOBAL: ISLAND2 0x05d51700
extern IVideoWindow* g_unk0x05d51700;
// GLOBAL: ISLAND2 0x05d51708
extern IBasicVideo* g_unk0x05d51708;
// GLOBAL: ISLAND2 0x05d5170c
extern IMediaSeeking* g_unk0x05d5170c;
// GLOBAL: ISLAND2 0x05d51714
extern int g_unk0x05d51714;
// 0 stopped, 1 paused, 2 running.
// GLOBAL: ISLAND2 0x05d51718
extern int g_unk0x05d51718;
// A movie is open.
// GLOBAL: ISLAND2 0x05d5171c
extern unsigned char g_unk0x05d5171c;
// It has ended, or was stopped.
// GLOBAL: ISLAND2 0x05d5171d
extern unsigned char g_unk0x05d5171d;

void FUN_0081c670(const char* name);
int FUN_0081c6d3(char* name, HWND window, int a);
int FUN_0081c850(char* name);
int FUN_0081cb45();
int FUN_0081cbd0();
int FUN_0081cc5d();
int FUN_0081cd16();
int FUN_0081cea0();
int __stdcall FUN_0081ceb2(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
void FUN_0081cff6();
int FUN_0081d007();
int FUN_0081d019();
void FUN_0081d128();

inline const char* FUN_0081d180(HRESULT hr)
{
	int i = 0;

	while (g_unk0x0094c0a0[i].unk0x04) {
		if (g_unk0x0094c0a0[i].unk0x00 == hr)
			return g_unk0x0094c0a0[i].unk0x04;
		i++;
	}
	return "Unknown Error";
}

#endif
