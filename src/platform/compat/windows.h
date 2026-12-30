// What the game takes from the headers of Windows, for all programs but the 32-bit one for Windows. Only the names it uses, with the values and the layout they have there.
// The dialogs of the original, which are for its developers, do nothing here. The constants were read from the headers of Wine.
#ifndef COMPAT_WINDOWS_H
#define COMPAT_WINDOWS_H

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifndef _MSC_VER
#include <unistd.h>
#endif

typedef void VOID;
typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned int DWORD;
typedef unsigned int UINT;
typedef unsigned int ULONG;
typedef int LONG;
typedef long long LONGLONG;
typedef int HRESULT;
typedef float FLOAT;
typedef unsigned short WCHAR;
typedef char* LPSTR;
typedef char* LPTSTR;
typedef const char* LPCSTR;
typedef void* LPVOID;
typedef DWORD* LPDWORD;
// These hold pointers.
typedef uintptr_t WPARAM;
typedef intptr_t LPARAM;
typedef intptr_t LRESULT;
typedef intptr_t INT_PTR;

typedef void* HANDLE;
typedef struct HWND__* HWND;
typedef struct HDC__* HDC;
typedef struct HINSTANCE__* HINSTANCE;
typedef struct HBITMAP__* HBITMAP;
typedef struct HMONITOR__* HMONITOR;

#define CALLBACK
#undef WINAPI
#define WINAPI
#define TRUE 1
#define FALSE 0
#define SUCCEEDED(result) ((result) >= 0)
#define FAILED(result) ((result) < 0)
#define S_OK 0
#define S_FALSE 1
#define E_FAIL ((HRESULT) 0x80004005)
#define E_NOINTERFACE ((HRESULT) 0x80004002)
#define E_INVALIDARG ((HRESULT) 0x80070057)
#define LOWORD(value) ((WORD) ((uintptr_t) (value) & 0xffff))
#define HIWORD(value) ((WORD) (((uintptr_t) (value) >> 16) & 0xffff))
#define MAKELANGID(primary, sub) ((((WORD) (sub)) << 10) | (WORD) (primary))
#define MAKEINTRESOURCE(number) ((LPSTR) (uintptr_t) (WORD) (number))
#define HWND_TOP ((HWND) 0)
#define ZeroMemory(to, size) memset(to, 0, size)
#define CopyMemory(to, from, size) memcpy(to, from, size)

#define BI_RGB 0
#define BITSPIXEL 0xc
#define BM_GETCHECK 0xf0
#define BM_SETCHECK 0xf1
#define BST_UNCHECKED 0
#define BST_CHECKED 1
#define CB_ADDSTRING 0x143
#define CB_GETCURSEL 0x147
#define CB_GETLBTEXT 0x148
#define CB_RESETCONTENT 0x14b
#define CB_SETCURSEL 0x14e
#define CB_FINDSTRINGEXACT 0x158
#define CB_ERR 0xffffffff
#define CBN_SELCHANGE 1
#define CP_ACP 0
#define DRIVE_REMOVABLE 2
#define ERROR_ALREADY_EXISTS 0xb7
#define FORMAT_MESSAGE_ALLOCATE_BUFFER 0x100
#define FORMAT_MESSAGE_FROM_SYSTEM 0x1000
#define IDCANCEL 2
#define IDNO 7
#define IDOK 1
#define IMAGE_BITMAP 0
#define LANG_NEUTRAL 0
#define LB_ADDSTRING 0x180
#define LB_RESETCONTENT 0x184
#define LB_SETCURSEL 0x186
#define LB_GETCURSEL 0x188
#define LB_GETTEXT 0x189
#define LBN_SELCHANGE 1
#define LR_LOADFROMFILE 0x10
#define MAX_PATH 0x104
#define MB_OK 0
#define MB_YESNO 4
#define MB_ICONINFORMATION 0x40
#define SUBLANG_DEFAULT 1
#define SWP_NOSIZE 1
#define SWP_NOZORDER 4
#define VK_SHIFT 0x10
#define WAVE_FORMAT_PCM 1
#define WM_INITDIALOG 0x110
#define WM_COMMAND 0x111
#define WM_TIMER 0x113

struct GUID {
	DWORD Data1;
	WORD Data2;
	WORD Data3;
	BYTE Data4[8];
};
typedef const GUID& REFGUID;
typedef const GUID& REFIID;

inline bool operator==(const GUID& a, const GUID& b)
{
	return !memcmp(&a, &b, sizeof(GUID));
}

typedef struct tagRECT {
	LONG left;
	LONG top;
	LONG right;
	LONG bottom;
} RECT;

typedef struct tagPOINT {
	LONG x;
	LONG y;
} POINT, *LPPOINT;

typedef union _LARGE_INTEGER {
	LONGLONG QuadPart;
} LARGE_INTEGER;

typedef struct tagBITMAP {
	LONG bmWidth;
	LONG bmHeight;
} BITMAP;

#pragma pack(push, 2)
typedef struct tagBITMAPFILEHEADER {
	WORD bfType;
	DWORD bfSize;
	WORD bfReserved1;
	WORD bfReserved2;
	DWORD bfOffBits;
} BITMAPFILEHEADER;
#pragma pack(pop)

typedef struct tagBITMAPINFOHEADER {
	DWORD biSize;
	LONG biWidth;
	LONG biHeight;
	WORD biPlanes;
	WORD biBitCount;
	DWORD biCompression;
	DWORD biSizeImage;
	LONG biXPelsPerMeter;
	LONG biYPelsPerMeter;
	DWORD biClrUsed;
	DWORD biClrImportant;
} BITMAPINFOHEADER;

typedef struct _MEMORYSTATUS {
	DWORD dwLength;
} MEMORYSTATUS;

typedef struct _SECURITY_ATTRIBUTES {
	DWORD nLength;
	void* lpSecurityDescriptor;
	BOOL bInheritHandle;
} SECURITY_ATTRIBUTES;

typedef struct tagWNDCLASSEXA {
	UINT cbSize;
} WNDCLASSEX;

typedef struct tagPAINTSTRUCT {
	HDC hdc;
} PAINTSTRUCT;

typedef BOOL (*DLGPROC)(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

// There are no dialogs, and no window of Windows to ask or to change.
inline HWND GetDlgItem(HWND, int) { return NULL; }
inline LRESULT SendMessage(HWND, UINT, WPARAM, LPARAM) { return 0; }
inline LRESULT SendDlgItemMessage(HWND, int, UINT, WPARAM, LPARAM) { return 0; }
inline BOOL SetWindowText(HWND, LPCSTR) { return FALSE; }
inline int GetWindowText(HWND, LPSTR text, int size) { if (size > 0) text[0] = 0; return 0; }
inline BOOL EndDialog(HWND, INT_PTR) { return FALSE; }
inline HWND CreateDialog(HINSTANCE, LPCSTR, HWND, DLGPROC) { return NULL; }
// As if its first button had been pressed.
inline INT_PTR DialogBoxParam(HINSTANCE, LPCSTR, HWND, DLGPROC, LPARAM) { return 1; }
inline INT_PTR DialogBox(HINSTANCE, LPCSTR, HWND, DLGPROC) { return 1; }
inline short GetKeyState(int) { return 0; }
inline BOOL EnableWindow(HWND, BOOL) { return FALSE; }
inline HWND GetDesktopWindow() { return NULL; }
inline BOOL GetWindowRect(HWND, RECT* rect) { memset(rect, 0, sizeof(*rect)); return FALSE; }
inline BOOL SetWindowPos(HWND, HWND, int, int, int, int, UINT) { return FALSE; }
inline BOOL ClientToScreen(HWND, LPPOINT) { return TRUE; }
inline BOOL UpdateWindow(HWND) { return TRUE; }
inline HWND SetFocus(HWND) { return NULL; }
inline int ShowCursor(BOOL show) { return show ? 0 : -1; }
inline UINT SetTimer(HWND, UINT, UINT, void*) { return 0; }
inline BOOL KillTimer(HWND, UINT) { return FALSE; }

inline HDC GetDC(HWND) { return NULL; }
inline int ReleaseDC(HWND, HDC) { return 1; }
inline HDC BeginPaint(HWND, PAINTSTRUCT*) { return NULL; }
inline BOOL EndPaint(HWND, const PAINTSTRUCT*) { return TRUE; }
inline HDC CreateCompatibleDC(HDC) { return NULL; }
inline int GetDeviceCaps(HDC, int what) { return what == BITSPIXEL ? 32 : 0; }
inline HANDLE LoadImage(HINSTANCE, LPCSTR, UINT, int, int, UINT) { return NULL; }
inline int GetObject(HANDLE, int, void*) { return 0; }
inline void InitCommonControls() {}

inline DWORD GetLastError() { return 0; }
inline HANDLE GetCurrentProcess() { return NULL; }
inline BOOL TerminateProcess(HANDLE, UINT code) { _exit((int) code); }
inline HANDLE CreateMutex(SECURITY_ATTRIBUTES*, BOOL, LPCSTR) { return NULL; }
inline UINT GetDriveType(LPCSTR) { return 0; }
inline void GlobalMemoryStatus(MEMORYSTATUS*) {}
inline HRESULT CoInitialize(void*) { return S_OK; }
inline void CoUninitialize() {}
// With FORMAT_MESSAGE_ALLOCATE_BUFFER: gives a new text.
inline DWORD FormatMessage(DWORD, const void*, DWORD, DWORD, LPTSTR text, DWORD, void*) { *(char**) (void*) text = strdup(""); return 0; }
inline HANDLE LocalFree(HANDLE memory) { free(memory); return NULL; }
// The names of files for DirectMusic.
inline int MultiByteToWideChar(UINT, DWORD, LPCSTR from, int, WCHAR* to, int size)
{
	int i;

	for (i = 0; i < size - 1 && from[i]; i++)
		to[i] = (unsigned char) from[i];
	to[i] = 0;
	return i + 1;
}

// In src/platform/linux/Runtime.cpp, where they write to the standard error output, and src/platform/windows64/Runtime.cpp.
void OutputDebugString(LPCSTR text);
int MessageBox(HWND owner, LPCSTR text, LPCSTR title, UINT type);
#define OutputDebugStringA OutputDebugString
#define MessageBoxA MessageBox

#endif
