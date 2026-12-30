#ifndef UNK00404210_H
#define UNK00404210_H

#include <windows.h>

// GLOBAL: ISLAND2 0x00975b90
extern HWND g_unk0x00975b90;
// GLOBAL: ISLAND2 0x00975b98
extern HINSTANCE g_unk0x00975b98;
// GLOBAL: ISLAND2 0x00975d28
extern int g_unk0x00975d28;
// GLOBAL: ISLAND2 0x00975d38
extern char g_unk0x00975d38[0x100];

void FUN_0040427e(HWND window);
void FUN_004042b3(HINSTANCE instance, char* cmdLine);
int FUN_00404560();
void FUN_004045e7();
void FUN_0040465d();
void FUN_00404855(int stop, const char* message, const char* file, int line);

#endif
