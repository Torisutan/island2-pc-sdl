#include <windows.h>
#include <dmusici.h>
#include <dmksctrl.h>
#include <string.h>
#include "DirectMusic.h"
#include "Miles.h"
#include "Platform.h"
#include "SDMem2.h"
#include "SoundClass.h"
#include "unk00403e10.h"
#include "unk00959030.h"

#define FILE_NAME "C:\\projects\\LegoIsland2\\ms\\Sound\\c_src\\DirectMusic.cpp"
// The volume of silence, in hundredths of a decibel.
#define SILENCE -20000

// The music and the instruments that are loaded.
int g_unk0x05d51b14;
int g_unk0x05d51b18;
cUnk860c80* g_unk0x05d51b1c[10];
cUnk8610a2* g_unk0x05d51b44[10];
// Everything is ready to play.
int g_unk0x05d51b6c;

// FUNCTION: ISLAND2 0x0085a160
cUnk85a160::cUnk85a160()
{
	unk0x00 = 0;
	unk0x04 = 0;
	unk0x08 = 0;
	unk0x0c = 0;
	unk0x10 = 0;
	g_unk0x05d51b14 = 0;
	g_unk0x05d51b18 = 0;
	unk0x24 = 0;
	unk0x28 = 1.0f;
}

// FUNCTION: ISLAND2 0x0085a1c4
cUnk85a160::~cUnk85a160()
{
	FUN_0085abb6();
}

// Makes the music silent, or loud again.
// FUNCTION: ISLAND2 0x0085a1d7
void cUnk85a160::FUN_0085a1d7(unsigned char a)
{
	unk0x24 = a;
	FUN_0085ac5d();
}

// FUNCTION: ISLAND2 0x0085a1f5
void cUnk85a160::FUN_0085a1f5(float a)
{
	if (unk0x28 != a) {
		unk0x28 = a;
		FUN_0085ac5d();
	}
}

// FUNCTION: ISLAND2 0x0085a223
HRESULT cUnk85a160::FUN_0085a223()
{
	HRESULT hr;

	if (g_unk0x05d51b6c)
		return 1000;
	hr = FUN_0085a331();
	if (FAILED(hr)) {
		FUN_0085b470("Initialise Direct Music", hr);
		return hr;
	}
	hr = FUN_0085a3d3();
	if (FAILED(hr)) {
		FUN_0085aa50();
		FUN_0085b470("Initialise Port", hr);
		return hr;
	}
	hr = FUN_0085a693();
	if (FAILED(hr)) {
		FUN_0085aa94();
		FUN_0085aa50();
		FUN_0085b470("Initialise Performance", hr);
		return hr;
	}
	hr = FUN_0085a7f1();
	if (FAILED(hr)) {
		FUN_0085aadc();
		FUN_0085aa94();
		FUN_0085aa50();
		FUN_0085b470("Initialise Loader", hr);
		return hr;
	}
	FUN_0085ac5d();
	FUN_0085ad46();
	g_unk0x05d51b6c = 1;
	return 0;
}

// FUNCTION: ISLAND2 0x0085a331
HRESULT cUnk85a160::FUN_0085a331()
{
	HRESULT hr;
	LPDIRECTSOUND ds;

	AIL_lock();
	hr = CoCreateInstance(CLSID_DirectMusic, NULL, CLSCTX_INPROC_SERVER, IID_IDirectMusic, (void**) &unk0x00);
	AIL_unlock();
	if (FAILED(hr)) {
		FUN_0085b470("InitialiseDirectMusic", hr);
		return hr;
	}
	AIL_lock();
	AIL_get_DirectSound_info(NULL, (void**) &ds, NULL);
	hr = unk0x00->SetDirectSound(ds, NULL);
	if (FAILED(hr)) {
		FUN_0085b470("InitialiseDirectMusic", hr);
		return hr;
	}
	AIL_unlock();
	return hr;
}

// Opens the default port, or if that cannot load instruments the first that can.
// FUNCTION: ISLAND2 0x0085a3d3
HRESULT cUnk85a160::FUN_0085a3d3()
{
	HRESULT hr;
	DMUS_PORTPARAMS dmpp;
	DMUS_PORTCAPS portCaps;
	GUID guidPort;
	DWORD voices;

	AIL_lock();
	hr = unk0x00->GetDefaultPort(&guidPort);
	AIL_unlock();
	if (FAILED(hr))
		return hr;
	ZeroMemory(&dmpp, sizeof(dmpp));
	dmpp.dwSize = sizeof(dmpp);
	dmpp.dwChannelGroups = 2;
	dmpp.dwVoices = 99;
	dmpp.dwValidParams = DMUS_PORTPARAMS_VOICES | DMUS_PORTPARAMS_CHANNELGROUPS;
	AIL_lock();
	hr = unk0x00->CreatePort(guidPort, &dmpp, &unk0x04, NULL);
	AIL_unlock();
	if (FAILED(hr)) {
		FUN_0085b470("InitialisePort", hr);
		return hr;
	}
	ZeroMemory(&portCaps, sizeof(portCaps));
	portCaps.dwSize = sizeof(portCaps);
	AIL_lock();
	hr = unk0x04->GetCaps(&portCaps);
	AIL_unlock();
	if (FAILED(hr))
		return hr;
	if (portCaps.dwClass != DMUS_PC_OUTPUTCLASS || !(portCaps.dwFlags & DMUS_PC_DLS)) {
		AIL_lock();
		unk0x04->Release();
		AIL_unlock();
		unk0x04 = NULL;
	}
	if (unk0x04 == NULL) {
		hr = E_FAIL;
		for (DWORD port = 0;; port++) {
			ZeroMemory(&portCaps, sizeof(portCaps));
			portCaps.dwSize = sizeof(portCaps);
			AIL_lock();
			hr = unk0x00->EnumPort(port, &portCaps);
			AIL_unlock();
			if (SUCCEEDED(hr) && hr != S_FALSE) {
				if (portCaps.dwClass == DMUS_PC_OUTPUTCLASS && (portCaps.dwFlags & DMUS_PC_DLS)) {
					CopyMemory(&guidPort, &portCaps.guidPort, sizeof(GUID));
					ZeroMemory(&dmpp, sizeof(dmpp));
					dmpp.dwSize = sizeof(dmpp);
					dmpp.dwChannelGroups = 1;
					dmpp.dwValidParams = DMUS_PORTPARAMS_CHANNELGROUPS;
					AIL_lock();
					hr = unk0x00->CreatePort(guidPort, &dmpp, &unk0x04, NULL);
					AIL_unlock();
					break;
				}
			} else
				break;
		}
	}
	voices = portCaps.dwMaxVoices;
	return hr;
}

// FUNCTION: ISLAND2 0x0085a693
HRESULT cUnk85a160::FUN_0085a693()
{
	HRESULT hr;
	BOOL autoDownload;

	AIL_lock();
	hr = CoCreateInstance(CLSID_DirectMusicPerformance, NULL, CLSCTX_ALL, IID_IDirectMusicPerformance,
		(void**) &unk0x08);
	AIL_unlock();
	if (FAILED(hr))
		return hr;
	AIL_lock();
	hr = unk0x08->Init(&unk0x00, NULL, NULL);
	AIL_unlock();
	if (FAILED(hr)) {
		FUN_0085b470("InitialisePerformance", hr);
		return hr;
	}
	autoDownload = TRUE;
	AIL_lock();
	hr = unk0x08->SetGlobalParam(GUID_PerfAutoDownload, &autoDownload, sizeof(autoDownload));
	AIL_unlock();
	AIL_lock();
	unk0x08->AddPort(unk0x04);
	unk0x08->AssignPChannelBlock(0, unk0x04, 1);
	unk0x08->AssignPChannelBlock(1, unk0x04, 2);
	GUID guid = GUID_NOTIFICATION_SEGMENT;
	unk0x08->AddNotificationType(guid);
	AIL_unlock();
	return hr;
}

// FUNCTION: ISLAND2 0x0085a7f1
HRESULT cUnk85a160::FUN_0085a7f1()
{
	HRESULT hr;

	AIL_lock();
	hr = CoCreateInstance(CLSID_DirectMusicLoader, NULL, CLSCTX_INPROC, IID_IDirectMusicLoader, (void**) &unk0x0c);
	AIL_unlock();
	if (FAILED(hr)) {
		FUN_0085b470("InitialiseLoader", hr);
		return hr;
	}
	AIL_lock();
	hr = unk0x0c->EnableCache(GUID_DirectMusicAllTypes, TRUE);
	AIL_unlock();
	return hr;
}

// FUNCTION: ISLAND2 0x0085a86f
HRESULT cUnk85a160::FUN_0085a86f()
{
	HRESULT hr;

	AIL_lock();
	hr = CoCreateInstance(CLSID_DirectMusicComposer, NULL, CLSCTX_INPROC, IID_IDirectMusicComposer,
		(void**) &unk0x10);
	AIL_unlock();
	return hr;
}

// Loads a collection of instruments.
// FUNCTION: ISLAND2 0x0085a8a9
cUnk8610a2* cUnk85a160::FUN_0085a8a9(const char* a)
{
	HRESULT hr;
	cUnk8610a2* collection;

	if (!FUN_0085b480())
		return NULL;
	collection = new (FILE_NAME, 396) cUnk8610a2;
	hr = collection->FUN_008610f1(unk0x0c, a);
	if (FAILED(hr)) {
		FUN_0085b470("Load Collection", hr);
		delete collection;
		return NULL;
	}
	return collection;
}

// Loads the music with this name.
// FUNCTION: ISLAND2 0x0085a991
cUnk860c80* cUnk85a160::FUN_0085a991(const char* a)
{
	int i;
	cUnk860c80* seg = NULL;

	for (i = 0; i < 41; i++) {
		if (stricmp(a, g_unk0x0096ed68[i].unk0x00) == 0) {
			FUN_0085b12a(0);
			FUN_0085ae50(g_unk0x0096ed68[i].unk0x04, 1);
			// The original asks for "Lego Town Bridge.sgt", which is not there.
			if (PlatformRestores() && !strcmp(a, "Z02LGIB"))
				seg = FUN_0085aefb("Town Bridge.sgt", g_unk0x0096ed68[i].unk0x0c);
			else
				seg = FUN_0085aefb(g_unk0x0096ed68[i].unk0x08, g_unk0x0096ed68[i].unk0x0c);
			g_unk0x05d51b1c[g_unk0x05d51b14] = seg;
			g_unk0x05d51b14++;
			return seg;
		}
	}
	return seg;
}

// FUNCTION: ISLAND2 0x0085aa50
HRESULT cUnk85a160::FUN_0085aa50()
{
	HRESULT hr;

	if (unk0x00) {
		AIL_lock();
		hr = unk0x00->Release();
		AIL_unlock();
		unk0x00 = NULL;
		return hr;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0085aa94
HRESULT cUnk85a160::FUN_0085aa94()
{
	HRESULT hr;

	if (unk0x04) {
		AIL_lock();
		hr = unk0x04->Release();
		AIL_unlock();
		unk0x04 = NULL;
		return hr;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0085aadc
HRESULT cUnk85a160::FUN_0085aadc()
{
	HRESULT hr;

	if (unk0x08) {
		AIL_lock();
		unk0x08->Stop(NULL, NULL, 0, 0);
		if (unk0x14)
			unk0x14->Release();
		unk0x08->CloseDown();
		hr = unk0x08->Release();
		AIL_unlock();
		unk0x08 = NULL;
		return hr;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0085ab6e
HRESULT cUnk85a160::FUN_0085ab6e()
{
	HRESULT hr;

	if (unk0x0c) {
		AIL_lock();
		hr = unk0x0c->Release();
		AIL_unlock();
		unk0x0c = NULL;
		return hr;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0085abb6
void cUnk85a160::FUN_0085abb6()
{
	HRESULT hr;

	hr = FUN_0085aa50();
	if (FAILED(hr)) {
		FUN_0085b470("Release Direct Music", hr);
		return;
	}
	hr = FUN_0085aa94();
	if (FAILED(hr)) {
		FUN_0085b470("Release Port", hr);
		return;
	}
	hr = FUN_0085aadc();
	if (FAILED(hr)) {
		FUN_0085b470("Release Performance", hr);
		return;
	}
	hr = FUN_0085ab6e();
	if (FAILED(hr)) {
		FUN_0085b470("Release Loader", hr);
		return;
	}
	g_unk0x05d51b6c = 0;
}

// Gives the music its volume: the setting, times unk0x28.
// FUNCTION: ISLAND2 0x0085ac5d
void cUnk85a160::FUN_0085ac5d()
{
	long current;
	long vol;
	HRESULT hr;

	if (!unk0x24) {
		int* volumeSetting = FUN_004040cc(0);
		g_unk0x05d51b08 = *volumeSetting;
		vol = g_unk0x05d51b08 * unk0x28 * 22.0f - 2200.0f;
		if (g_unk0x05d51b08 * unk0x28 == 0.0f)
			vol = SILENCE;
	} else
		vol = SILENCE;
	AIL_lock();
	hr = unk0x08->GetGlobalParam(GUID_PerfMasterVolume, &current, sizeof(current));
	if (current != vol) {
		hr = unk0x08->SetGlobalParam(GUID_PerfMasterVolume, &vol, sizeof(vol));
		unk0x08->Invalidate(0, 0);
	}
	AIL_unlock();
}

// Turns off the reverberation.
// FUNCTION: ISLAND2 0x0085ad46
void cUnk85a160::FUN_0085ad46()
{
	IKsControl* control;
	DWORD effect = 0;
	HRESULT hr;
	KSPROPERTY prop;
	ULONG cbReturned;

	hr = unk0x04->QueryInterface(IID_IKsControl, (void**) &control);
	if (SUCCEEDED(hr)) {
		ZeroMemory(&prop, sizeof(prop));
		prop.Set = GUID_DMUS_PROP_Effects;
		prop.Id = 0;
		prop.Flags = KSPROPERTY_TYPE_GET;
		control->KsProperty(&prop, sizeof(prop), &effect, sizeof(effect), &cbReturned);
		ZeroMemory(&prop, sizeof(prop));
		effect &= ~DMUS_EFFECT_REVERB;
		prop.Set = GUID_DMUS_PROP_Effects;
		prop.Id = 0;
		prop.Flags = KSPROPERTY_TYPE_SET;
		control->KsProperty(&prop, sizeof(prop), &effect, sizeof(effect), &cbReturned);
		control->Release();
	}
}

// Tells the loader in which folder the music is.
// FUNCTION: ISLAND2 0x0085ae50
void cUnk85a160::FUN_0085ae50(const char* a, int b)
{
	WCHAR path[512];
	HRESULT hr;

	if (!FUN_0085b480())
		return;
	if (!unk0x0c)
		return;
	MultiByteToWideChar(CP_ACP, 0, a, -1, path, MAX_PATH);
	AIL_lock();
	hr = unk0x0c->SetSearchDirectory(GUID_DirectMusicAllTypes, path, FALSE);
	AIL_unlock();
	if (FAILED(hr))
		FUN_0085b470("SetSearchPath", hr);
}

// Loads a segment and its instruments.
// FUNCTION: ISLAND2 0x0085aefb
cUnk860c80* cUnk85a160::FUN_0085aefb(const char* a, const char* b)
{
	HRESULT hr;
	cUnk860c80* segment;

	if (!FUN_0085b480())
		return NULL;
	segment = new (FILE_NAME, 663) cUnk860c80;
	hr = segment->FUN_00860cc6(unk0x0c, a);
	if (FAILED(hr)) {
		FUN_0085b470("Load Segment", hr);
		delete segment;
		return NULL;
	}
	if (b) {
		g_unk0x05d51b44[g_unk0x05d51b18] = FUN_0085a8a9(b);
		// The original does not expect a failure here. Wine cannot read all of the game's collections.
		if (g_unk0x05d51b44[g_unk0x05d51b18]) {
			unk0x18 = g_unk0x05d51b44[g_unk0x05d51b18]->FUN_0085b4c0();
			segment->FUN_00860d70(unk0x18);
			g_unk0x05d51b18++;
		}
	}
	return segment;
}

// Takes one message about the music. Returns whether there was one.
// FUNCTION: ISLAND2 0x0085b038
unsigned char cUnk85a160::FUN_0085b038()
{
	DMUS_NOTIFICATION_PMSG* msg;

	if (unk0x08->GetNotificationPMsg(&msg) == S_OK) {
		unk0x08->FreePMsg((DMUS_PMSG*) msg);
		return 1;
	}
	return 0;
}

// FUNCTION: ISLAND2 0x0085b07b
HRESULT cUnk85a160::FUN_0085b07b(cUnk860c80* a)
{
	HRESULT hr;

	if (!FUN_0085b480())
		return 0;
	AIL_lock();
	hr = unk0x00->Activate(TRUE);
	AIL_unlock();
	if (FAILED(hr))
		FUN_0085b470("Play", hr);
	AIL_lock();
	if (a)
		hr = unk0x08->PlaySegment(a->FUN_0085b500(), DMUS_SEGF_AFTERPREPARETIME, 0, NULL);
	AIL_unlock();
	if (FAILED(hr))
		FUN_0085b470("Play", hr);
	return hr;
}

// FUNCTION: ISLAND2 0x0085b12a
HRESULT cUnk85a160::FUN_0085b12a(unsigned char a)
{
	HRESULT hr;

	hr = unk0x08->SetGlobalParam(GUID_PerfMasterGrooveLevel, &a, sizeof(a));
	return hr;
}

// FUNCTION: ISLAND2 0x0085b15f
char cUnk85a160::FUN_0085b15f()
{
	char level;

	unk0x08->GetGlobalParam(GUID_PerfMasterGrooveLevel, &level, sizeof(level));
	return level;
}

// Stops the music and frees it.
// FUNCTION: ISLAND2 0x0085b18f
void cUnk85a160::FUN_0085b18f()
{
	int i;

	if (!FUN_0085b480())
		return;
	if (unk0x08) {
		unk0x08->Stop(NULL, NULL, 0, 0);
		for (i = 0; i < g_unk0x05d51b14; i++) {
			if (g_unk0x05d51b1c[i]) {
				delete g_unk0x05d51b1c[i];
				g_unk0x05d51b1c[i] = NULL;
			}
		}
		for (i = 0; i < g_unk0x05d51b18; i++) {
			if (g_unk0x05d51b44[i]) {
				delete g_unk0x05d51b44[i];
				g_unk0x05d51b44[i] = NULL;
			}
		}
		g_unk0x05d51b14 = 0;
		g_unk0x05d51b18 = 0;
	}
}

// Plays the motif with this name from the style of the music.
// FUNCTION: ISLAND2 0x0085b2ba
HRESULT cUnk85a160::FUN_0085b2ba(char* a)
{
	IDirectMusicSegment* motif;
	HRESULT hr;
	IDirectMusicStyle* pStyle;
	WCHAR wname[512];

	hr = unk0x14->GetParam(GUID_IDirectMusicStyle, 0xffffffff, 0, 0, NULL, &pStyle);
	if (FAILED(hr)) {
		FUN_0085b470("Get Style", hr);
		return 0;
	}
	MultiByteToWideChar(CP_ACP, 0, a, -1, wname, MAX_PATH);
	hr = pStyle->GetMotif(wname, &motif);
	if (hr == S_OK) {
		unk0x08->PlaySegment(motif, DMUS_SEGF_SECONDARY | DMUS_SEGF_BEAT, 0, NULL);
		motif->Release();
	}
	return hr;
}

// FUNCTION: ISLAND2 0x0085b38b
HRESULT cUnk85a160::FUN_0085b38b(cUnk860c80* a)
{
	HRESULT hr;

	if (!FUN_0085b480())
		return 0;
	AIL_lock();
	hr = unk0x00->Activate(TRUE);
	AIL_unlock();
	if (FAILED(hr))
		FUN_0085b470("PlayCSS", hr);
	AIL_lock();
	if (a)
		hr = unk0x08->PlaySegment(a->FUN_0085b500(), DMUS_SEGF_CONTROL | DMUS_SEGF_DEFAULT | DMUS_SEGF_NOINVALIDATE, 0, NULL);
	AIL_unlock();
	if (FAILED(hr))
		FUN_0085b470("Play CSS", hr);
	return hr;
}

// FUNCTION: ISLAND2 0x0085b43a
HRESULT cUnk85a160::FUN_0085b43a(cUnk860c80* a)
{
	HRESULT hr;

	hr = unk0x08->Stop(a->FUN_0085b500(), NULL, 0, 0);
	return hr;
}

// FUNCTION: ISLAND2 0x0085b470
void cUnk85a160::FUN_0085b470(const char* a, HRESULT b)
{
}

// SYNTHETIC: ISLAND2 0x0085b480 SYMBOL
// ?FUN_0085b480@cUnk85a160@@QAEHXZ
// SYNTHETIC: ISLAND2 0x0085b490
// cUnk8610a2::`scalar deleting destructor'
// SYNTHETIC: ISLAND2 0x0085b4c0 SYMBOL
// ?FUN_0085b4c0@cUnk8610a2@@QAEPAUIDirectMusicCollection@@XZ
// SYNTHETIC: ISLAND2 0x0085b4d0
// cUnk860c80::`scalar deleting destructor'
// SYNTHETIC: ISLAND2 0x0085b500 SYMBOL
// ?FUN_0085b500@cUnk860c80@@QAEPAUIDirectMusicSegment@@XZ
