// The interfaces of DirectMusic that the classes in AIT2BFile.h hold. Nothing makes such objects here; src/platform/null/Music.cpp stands for the music.
#ifndef COMPAT_DMUSICI_H
#define COMPAT_DMUSICI_H

#include <ddraw.h>

#define DMUS_OBJ_OBJECT 1
#define DMUS_OBJ_CLASS 2
#define DMUS_OBJ_FILENAME 0x10
#define DMUS_MAX_FILENAME 0x104

typedef struct _DMUS_OBJECTDESC {
	DWORD dwSize;
	DWORD dwValidData;
	GUID guidObject;
	GUID guidClass;
	WCHAR wszFileName[DMUS_MAX_FILENAME];
} DMUS_OBJECTDESC;

struct IDirectMusicLoader : IUnknown {
	virtual HRESULT GetObject(DMUS_OBJECTDESC* desc, REFIID id, void** object) = 0;
};

struct IDirectMusicSegment : IUnknown {
	virtual HRESULT SetParam(REFGUID type, DWORD track, DWORD index, LONG time, void* parameter) = 0;
};

struct IDirectMusicCollection : IUnknown {};
struct IDirectMusicChordMap : IUnknown {};
struct IDirectMusicStyle : IUnknown {};
struct IDirectMusic;
struct IDirectMusicPort;
struct IDirectMusicPerformance;
struct IDirectMusicComposer;

extern const GUID CLSID_DirectMusicSegment;
extern const GUID IID_IDirectMusicSegment;
extern const GUID CLSID_DirectMusicChordMap;
extern const GUID IID_IDirectMusicChordMap;
extern const GUID CLSID_DirectMusicStyle;
extern const GUID IID_IDirectMusicStyle;
extern const GUID CLSID_DirectMusicCollection;
extern const GUID IID_IDirectMusicCollection;
extern const GUID GUID_DefaultGMCollection;
extern const GUID GUID_ConnectToDLSCollection;

#endif
