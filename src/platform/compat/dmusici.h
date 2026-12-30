// The part of DirectMusic that the game uses. src/platform/sound/DirectMusic.cpp makes the objects.
#ifndef COMPAT_DMUSICI_H
#define COMPAT_DMUSICI_H

#include <ddraw.h>

#define CLSCTX_INPROC_SERVER 1
#define CLSCTX_INPROC 3
#define CLSCTX_ALL 0x17

#define DMUS_OBJ_OBJECT 1
#define DMUS_OBJ_CLASS 2
#define DMUS_OBJ_FILENAME 0x10
#define DMUS_MAX_FILENAME 0x104
#define DMUS_PORTPARAMS_VOICES 1
#define DMUS_PORTPARAMS_CHANNELGROUPS 2
#define DMUS_PC_OUTPUTCLASS 1
#define DMUS_PC_DLS 1
#define DMUS_EFFECT_REVERB 1
#define DMUS_SEGF_SECONDARY 0x80
#define DMUS_SEGF_CONTROL 0x200
#define DMUS_SEGF_AFTERPREPARETIME 0x400
#define DMUS_SEGF_BEAT 0x1000
#define DMUS_SEGF_DEFAULT 0x4000
#define DMUS_SEGF_NOINVALIDATE 0x8000

typedef struct IDirectSound* LPDIRECTSOUND;
typedef long long REFERENCE_TIME;

typedef struct _DMUS_OBJECTDESC {
	DWORD dwSize;
	DWORD dwValidData;
	GUID guidObject;
	GUID guidClass;
	WCHAR wszFileName[DMUS_MAX_FILENAME];
} DMUS_OBJECTDESC;

typedef struct _DMUS_PORTPARAMS {
	DWORD dwSize;
	DWORD dwValidParams;
	DWORD dwVoices;
	DWORD dwChannelGroups;
} DMUS_PORTPARAMS;

typedef struct _DMUS_PORTCAPS {
	DWORD dwSize;
	DWORD dwFlags;
	GUID guidPort;
	DWORD dwClass;
	DWORD dwMaxVoices;
} DMUS_PORTCAPS;

struct DMUS_PMSG {
	DWORD dwSize;
};

struct DMUS_NOTIFICATION_PMSG : DMUS_PMSG {
	DWORD dwNotificationOption;
};

struct IDirectMusicCollection : IUnknown {};
struct IDirectMusicChordMap : IUnknown {};
struct IDirectMusicComposer : IUnknown {};
struct IDirectMusicPort : IUnknown {
	virtual HRESULT GetCaps(DMUS_PORTCAPS* caps) = 0;
};

struct IDirectMusic : IUnknown {
	virtual HRESULT EnumPort(DWORD index, DMUS_PORTCAPS* caps) = 0;
	virtual HRESULT CreatePort(REFGUID id, DMUS_PORTPARAMS* params, IDirectMusicPort** port, IUnknown* outer) = 0;
	virtual HRESULT Activate(BOOL enable) = 0;
	virtual HRESULT GetDefaultPort(GUID* id) = 0;
	virtual HRESULT SetDirectSound(LPDIRECTSOUND directSound, HWND window) = 0;
};

struct IDirectMusicLoader : IUnknown {
	virtual HRESULT GetObject(DMUS_OBJECTDESC* desc, REFIID id, void** object) = 0;
	virtual HRESULT SetSearchDirectory(REFGUID type, WCHAR* path, BOOL clear) = 0;
	virtual HRESULT EnableCache(REFGUID type, BOOL enable) = 0;
};

struct IDirectMusicSegment : IUnknown {
	virtual HRESULT GetParam(REFGUID type, DWORD track, DWORD index, LONG time, LONG* next, void* parameter) = 0;
	virtual HRESULT SetParam(REFGUID type, DWORD track, DWORD index, LONG time, void* parameter) = 0;
};

struct IDirectMusicStyle : IUnknown {
	virtual HRESULT GetMotif(WCHAR* name, IDirectMusicSegment** motif) = 0;
};

struct IDirectMusicPerformance : IUnknown {
	virtual HRESULT Init(IDirectMusic** directMusic, LPDIRECTSOUND directSound, HWND window) = 0;
	virtual HRESULT PlaySegment(IDirectMusicSegment* segment, DWORD flags, REFERENCE_TIME start, void** state) = 0;
	virtual HRESULT Stop(IDirectMusicSegment* segment, void* state, LONG time, DWORD flags) = 0;
	virtual HRESULT FreePMsg(DMUS_PMSG* message) = 0;
	virtual HRESULT GetNotificationPMsg(DMUS_NOTIFICATION_PMSG** message) = 0;
	virtual HRESULT AddNotificationType(REFGUID type) = 0;
	virtual HRESULT AddPort(IDirectMusicPort* port) = 0;
	virtual HRESULT AssignPChannelBlock(DWORD block, IDirectMusicPort* port, DWORD group) = 0;
	virtual HRESULT Invalidate(LONG time, DWORD flags) = 0;
	virtual HRESULT GetGlobalParam(REFGUID type, void* parameter, DWORD size) = 0;
	virtual HRESULT SetGlobalParam(REFGUID type, void* parameter, DWORD size) = 0;
	virtual HRESULT CloseDown() = 0;
};

HRESULT CoCreateInstance(REFGUID type, IUnknown* outer, DWORD context, REFIID id, void** object);

extern const GUID CLSID_DirectMusic;
extern const GUID IID_IDirectMusic;
extern const GUID CLSID_DirectMusicPerformance;
extern const GUID IID_IDirectMusicPerformance;
extern const GUID CLSID_DirectMusicLoader;
extern const GUID IID_IDirectMusicLoader;
extern const GUID CLSID_DirectMusicComposer;
extern const GUID IID_IDirectMusicComposer;
extern const GUID CLSID_DirectMusicSegment;
extern const GUID IID_IDirectMusicSegment;
extern const GUID CLSID_DirectMusicChordMap;
extern const GUID IID_IDirectMusicChordMap;
extern const GUID CLSID_DirectMusicStyle;
extern const GUID IID_IDirectMusicStyle;
extern const GUID CLSID_DirectMusicCollection;
extern const GUID IID_IDirectMusicCollection;
extern const GUID GUID_DirectMusicAllTypes;
extern const GUID GUID_DefaultGMCollection;
extern const GUID GUID_ConnectToDLSCollection;
extern const GUID GUID_IDirectMusicStyle;
extern const GUID GUID_NOTIFICATION_SEGMENT;
extern const GUID GUID_PerfAutoDownload;
extern const GUID GUID_PerfMasterVolume;
extern const GUID GUID_PerfMasterGrooveLevel;

#endif
