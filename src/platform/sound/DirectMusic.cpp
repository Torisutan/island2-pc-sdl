// The objects of DirectMusic for src/ms/Sound/c_src/DirectMusic.cpp. Performer.cpp plays the music, Synth.cpp has the instruments.
#include <windows.h>
#include <dmusici.h>
#include <dmksctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Performer.h"
#include "Platform.h"
#include "Synth.h"
#include "Voice.h"

// The game only compares them.
const GUID CLSID_DirectMusic = {1, 0, 0, {0}};
const GUID IID_IDirectMusic = {2, 0, 0, {0}};
const GUID CLSID_DirectMusicPerformance = {3, 0, 0, {0}};
const GUID IID_IDirectMusicPerformance = {4, 0, 0, {0}};
const GUID CLSID_DirectMusicLoader = {5, 0, 0, {0}};
const GUID IID_IDirectMusicLoader = {6, 0, 0, {0}};
const GUID CLSID_DirectMusicComposer = {7, 0, 0, {0}};
const GUID IID_IDirectMusicComposer = {8, 0, 0, {0}};
const GUID CLSID_DirectMusicSegment = {9, 0, 0, {0}};
const GUID IID_IDirectMusicSegment = {10, 0, 0, {0}};
const GUID CLSID_DirectMusicChordMap = {11, 0, 0, {0}};
const GUID IID_IDirectMusicChordMap = {12, 0, 0, {0}};
const GUID CLSID_DirectMusicStyle = {13, 0, 0, {0}};
const GUID IID_IDirectMusicStyle = {14, 0, 0, {0}};
const GUID CLSID_DirectMusicCollection = {15, 0, 0, {0}};
const GUID IID_IDirectMusicCollection = {16, 0, 0, {0}};
const GUID GUID_DirectMusicAllTypes = {17, 0, 0, {0}};
const GUID GUID_DefaultGMCollection = {18, 0, 0, {0}};
const GUID GUID_ConnectToDLSCollection = {19, 0, 0, {0}};
const GUID GUID_IDirectMusicStyle = {20, 0, 0, {0}};
const GUID GUID_NOTIFICATION_SEGMENT = {21, 0, 0, {0}};
const GUID GUID_PerfAutoDownload = {22, 0, 0, {0}};
const GUID GUID_PerfMasterVolume = {23, 0, 0, {0}};
const GUID GUID_PerfMasterGrooveLevel = {24, 0, 0, {0}};
const GUID IID_IKsControl = {25, 0, 0, {0}};
const GUID GUID_DMUS_PROP_Effects = {26, 0, 0, {0}};
static const GUID portId = {27, 0, 0, {0}};

// Counts who uses an object, and frees it.
template <class Interface> class Counted : public Interface {
public:
	Counted() : count(1) {}
	virtual ~Counted() {}
	virtual HRESULT QueryInterface(REFIID, void** object)
	{
		*object = NULL;
		return E_NOINTERFACE;
	}
	virtual ULONG AddRef() { return ++count; }
	virtual ULONG Release()
	{
		ULONG left = --count;

		if (!left)
			delete this;
		return left;
	}

private:
	ULONG count;
};

class Collection : public Counted<IDirectMusicCollection> {
public:
	Collection(struct Instruments* loaded, const char* file) : instruments(loaded), next(first)
	{
		snprintf(path, sizeof(path), "%s", file);
		first = this;
	}
	virtual ~Collection()
	{
		Collection** link = &first;

		while (*link != this)
			link = &(*link)->next;
		*link = next;
		{
			VoiceLock lock;

			PerformerForget(instruments);
		}
		InstrumentsFree(instruments);
	}

	// Several pieces of a zone use the same instruments, which are several megabytes.
	static Collection* Find(const char* path)
	{
		Collection* collection;

		for (collection = first; collection; collection = collection->next) {
			if (!strcasecmp(collection->path, path))
				return collection;
		}
		return NULL;
	}

	struct Instruments* instruments;

private:
	char path[2 * DMUS_MAX_FILENAME];
	Collection* next;
	static Collection* first;
};

Collection* Collection::first;

class MusicSegment : public Counted<IDirectMusicSegment> {
public:
	MusicSegment(struct Segment* loaded) : segment(loaded), collection(NULL) {}
	virtual ~MusicSegment()
	{
		{
			VoiceLock lock;

			PerformerStop(segment);
		}
		SegmentFree(segment);
		if (collection)
			collection->Release();
	}
	virtual HRESULT GetParam(REFGUID, DWORD, DWORD, LONG, LONG*, void*) { return E_FAIL; }
	virtual HRESULT SetParam(REFGUID type, DWORD, DWORD, LONG, void* parameter)
	{
		VoiceLock lock;
		Collection* given = (Collection*) (IDirectMusicCollection*) parameter;

		if (!(type == GUID_ConnectToDLSCollection) || !given || collection)
			return E_FAIL;
		given->AddRef();
		collection = given;
		SegmentInstruments(segment, given->instruments);
		return S_OK;
	}

	struct Segment* segment;

private:
	Collection* collection;
};

class Loader : public Counted<IDirectMusicLoader> {
public:
	Loader() { folder[0] = 0; }
	virtual HRESULT GetObject(DMUS_OBJECTDESC* desc, REFIID, void** object)
	{
		char name[DMUS_MAX_FILENAME];
		char path[2 * DMUS_MAX_FILENAME];

		*object = NULL;
		// There are no instruments that every PC has.
		if (!(desc->dwValidData & DMUS_OBJ_FILENAME))
			return E_FAIL;
		Narrow(name, desc->wszFileName);
		if (desc->guidClass == CLSID_DirectMusicSegment) {
			struct Segment* segment = SegmentLoad(folder, name);

			if (segment)
				*object = (IDirectMusicSegment*) new MusicSegment(segment);
		} else if (desc->guidClass == CLSID_DirectMusicCollection) {
			snprintf(path, sizeof(path), "%s\\%s", folder, name);
			*object = (IDirectMusicCollection*) LoadCollection(path);
		}
		if (!*object)
			fprintf(stderr, "no music: %s\\%s\n", folder, name);
		return *object ? S_OK : E_FAIL;
	}
	virtual HRESULT SetSearchDirectory(REFGUID, WCHAR* path, BOOL)
	{
		Narrow(folder, path);
		return S_OK;
	}
	virtual HRESULT EnableCache(REFGUID, BOOL) { return S_OK; }

private:
	static void Narrow(char* to, const WCHAR* from)
	{
		int i;

		for (i = 0; i < DMUS_MAX_FILENAME - 1 && from[i]; i++)
			to[i] = (char) from[i];
		to[i] = 0;
	}
	static Collection* LoadCollection(const char* path)
	{
		Collection* collection = Collection::Find(path);
		struct Instruments* instruments;

		if (collection) {
			collection->AddRef();
			return collection;
		}
		instruments = InstrumentsOpen(path);
		return instruments ? new Collection(instruments, path) : NULL;
	}

	// Where the segments, their styles and the instruments are.
	char folder[DMUS_MAX_FILENAME];
};

class Port : public Counted<IDirectMusicPort> {
public:
	virtual HRESULT GetCaps(DMUS_PORTCAPS* caps)
	{
		caps->dwFlags = DMUS_PC_DLS;
		caps->guidPort = portId;
		caps->dwClass = DMUS_PC_OUTPUTCLASS;
		caps->dwMaxVoices = SYNTH_VOICES;
		return S_OK;
	}
};

class Music : public Counted<IDirectMusic> {
public:
	virtual HRESULT EnumPort(DWORD, DMUS_PORTCAPS*) { return S_FALSE; }
	virtual HRESULT CreatePort(REFGUID, DMUS_PORTPARAMS*, IDirectMusicPort** port, IUnknown*)
	{
		*port = new Port;
		return S_OK;
	}
	virtual HRESULT Activate(BOOL) { return S_OK; }
	virtual HRESULT GetDefaultPort(GUID* id)
	{
		*id = portId;
		return S_OK;
	}
	virtual HRESULT SetDirectSound(LPDIRECTSOUND, HWND) { return S_OK; }
};

class Performance : public Counted<IDirectMusicPerformance> {
public:
	Performance() : volume(0), groove(0) {}
	virtual HRESULT Init(IDirectMusic**, LPDIRECTSOUND, HWND) { return S_OK; }
	virtual HRESULT PlaySegment(IDirectMusicSegment* segment, DWORD flags, REFERENCE_TIME, void**)
	{
		VoiceLock lock;

		// The game has no music that plays along with other music.
		if (!segment || flags & (DMUS_SEGF_SECONDARY | DMUS_SEGF_CONTROL))
			return E_FAIL;
		PerformerPlay(((MusicSegment*) segment)->segment);
		return S_OK;
	}
	virtual HRESULT Stop(IDirectMusicSegment* segment, void*, LONG, DWORD)
	{
		VoiceLock lock;

		PerformerStop(segment ? ((MusicSegment*) segment)->segment : NULL);
		return S_OK;
	}
	virtual HRESULT FreePMsg(DMUS_PMSG*) { return S_OK; }
	virtual HRESULT GetNotificationPMsg(DMUS_NOTIFICATION_PMSG** result)
	{
		VoiceLock lock;
		int option = PerformerMessage();

		if (option < 0)
			return S_FALSE;
		message.dwSize = sizeof(message);
		message.dwNotificationOption = (DWORD) option;
		*result = &message;
		return S_OK;
	}
	virtual HRESULT AddNotificationType(REFGUID) { return S_OK; }
	virtual HRESULT AddPort(IDirectMusicPort*) { return S_OK; }
	virtual HRESULT AssignPChannelBlock(DWORD, IDirectMusicPort*, DWORD) { return S_OK; }
	virtual HRESULT Invalidate(LONG, DWORD) { return S_OK; }
	virtual HRESULT GetGlobalParam(REFGUID type, void* parameter, DWORD size)
	{
		if (type == GUID_PerfMasterVolume && size == sizeof(volume))
			memcpy(parameter, &volume, size);
		else if (type == GUID_PerfMasterGrooveLevel && size == sizeof(groove))
			memcpy(parameter, &groove, size);
		else
			return E_FAIL;
		return S_OK;
	}
	virtual HRESULT SetGlobalParam(REFGUID type, void* parameter, DWORD size)
	{
		VoiceLock lock;

		if (type == GUID_PerfMasterVolume && size == sizeof(volume)) {
			memcpy(&volume, parameter, size);
			PerformerVolume((float) volume / 100.0f);
		} else if (type == GUID_PerfMasterGrooveLevel && size == sizeof(groove)) {
			memcpy(&groove, parameter, size);
			PerformerGroove(groove);
		}
		return S_OK;
	}
	virtual HRESULT CloseDown() { return S_OK; }

private:
	// Hundredths of a decibel. The game gives a long, which is longer here than on Windows.
	long volume;
	signed char groove;
	DMUS_NOTIFICATION_PMSG message;
};

HRESULT CoCreateInstance(REFGUID type, IUnknown*, DWORD, REFIID, void** object)
{
	if (type == CLSID_DirectMusic)
		*object = (IDirectMusic*) new Music;
	else if (type == CLSID_DirectMusicPerformance)
		*object = (IDirectMusicPerformance*) new Performance;
	else if (type == CLSID_DirectMusicLoader)
		*object = (IDirectMusicLoader*) new Loader;
	else {
		*object = NULL;
		return E_NOINTERFACE;
	}
	return S_OK;
}
