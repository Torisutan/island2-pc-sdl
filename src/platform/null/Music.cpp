// Stands for src/ms/Sound/c_src/DirectMusic.cpp where DirectMusic is missing. There is no music, as in the original if DirectMusic does not start.
#include "DirectMusic.h"
#include "SoundClass.h"
#include "unk00403e10.h"

const GUID CLSID_DirectMusicSegment = {0};
const GUID IID_IDirectMusicSegment = {0};
const GUID CLSID_DirectMusicChordMap = {0};
const GUID IID_IDirectMusicChordMap = {0};
const GUID CLSID_DirectMusicStyle = {0};
const GUID IID_IDirectMusicStyle = {0};
const GUID CLSID_DirectMusicCollection = {0};
const GUID IID_IDirectMusicCollection = {0};
const GUID GUID_DefaultGMCollection = {0};
const GUID GUID_ConnectToDLSCollection = {0};

int g_unk0x05d51b14;
int g_unk0x05d51b18;
cUnk860c80* g_unk0x05d51b1c[10];
cUnk8610a2* g_unk0x05d51b44[10];
int g_unk0x05d51b6c;

cUnk85a160::cUnk85a160()
{
	unk0x00 = NULL;
	unk0x04 = NULL;
	unk0x08 = NULL;
	unk0x0c = NULL;
	unk0x10 = NULL;
	unk0x14 = NULL;
	unk0x18 = NULL;
	unk0x24 = 0;
	unk0x28 = 1.0f;
}

cUnk85a160::~cUnk85a160()
{
}

void cUnk85a160::FUN_0085a1d7(unsigned char a)
{
	unk0x24 = a;
	FUN_0085ac5d();
}

void cUnk85a160::FUN_0085a1f5(float a)
{
	unk0x28 = a;
	FUN_0085ac5d();
}

HRESULT cUnk85a160::FUN_0085a223()
{
	return E_FAIL;
}

cUnk860c80* cUnk85a160::FUN_0085a991(char* a)
{
	return NULL;
}

void cUnk85a160::FUN_0085abb6()
{
}

// Remembers the volume, as the real one does.
void cUnk85a160::FUN_0085ac5d()
{
	if (!unk0x24)
		g_unk0x05d51b08 = *FUN_004040cc(0);
}

void cUnk85a160::FUN_0085ae50(char* a, int b)
{
}

cUnk860c80* cUnk85a160::FUN_0085aefb(char* a, char* b)
{
	return NULL;
}

unsigned char cUnk85a160::FUN_0085b038()
{
	return 0;
}

HRESULT cUnk85a160::FUN_0085b07b(cUnk860c80* a)
{
	return S_OK;
}

HRESULT cUnk85a160::FUN_0085b12a(unsigned char a)
{
	return S_OK;
}

char cUnk85a160::FUN_0085b15f()
{
	return 0;
}

void cUnk85a160::FUN_0085b18f()
{
}

HRESULT cUnk85a160::FUN_0085b38b(cUnk860c80* a)
{
	return S_OK;
}

HRESULT cUnk85a160::FUN_0085b43a(cUnk860c80* a)
{
	return S_OK;
}
