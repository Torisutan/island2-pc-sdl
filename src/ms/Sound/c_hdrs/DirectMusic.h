#ifndef DIRECTMUSIC_H
#define DIRECTMUSIC_H

#include <windows.h>
#include <dmusici.h>
#include "AIT2BFile.h"
#include "SoundClass.h"

// Plays the music of a zone: a segment and the collection of instruments it needs.
class cUnk85a160 {
public:
	cUnk85a160();
	~cUnk85a160();

	void FUN_0085a1d7(unsigned char a);
	void FUN_0085a1f5(float a);
	HRESULT FUN_0085a223();
	HRESULT FUN_0085a331();
	HRESULT FUN_0085a3d3();
	HRESULT FUN_0085a693();
	HRESULT FUN_0085a7f1();
	HRESULT FUN_0085a86f();
	cUnk8610a2* FUN_0085a8a9(const char* a);
	cUnk860c80* FUN_0085a991(const char* a);
	HRESULT FUN_0085aa50();
	HRESULT FUN_0085aa94();
	HRESULT FUN_0085aadc();
	HRESULT FUN_0085ab6e();
	void FUN_0085abb6();
	void FUN_0085ac5d();
	void FUN_0085ad46();
	void FUN_0085ae50(const char* a, int b);
	cUnk860c80* FUN_0085aefb(const char* a, const char* b);
	unsigned char FUN_0085b038();
	HRESULT FUN_0085b07b(cUnk860c80* a);
	HRESULT FUN_0085b12a(unsigned char a);
	char FUN_0085b15f();
	void FUN_0085b18f();
	HRESULT FUN_0085b2ba(char* a);
	HRESULT FUN_0085b38b(cUnk860c80* a);
	HRESULT FUN_0085b43a(cUnk860c80* a);
	void FUN_0085b470(const char* a, HRESULT b);
	int FUN_0085b480();

	IDirectMusic* unk0x00;
	IDirectMusicPort* unk0x04;
	IDirectMusicPerformance* unk0x08;
	IDirectMusicLoader* unk0x0c;
	IDirectMusicComposer* unk0x10;
	IDirectMusicSegment* unk0x14;
	IDirectMusicCollection* unk0x18;
	int unk0x1c;
	int unk0x20;
	unsigned char unk0x24;
	float unk0x28;
};

// GLOBAL: ISLAND2 0x009d0d20
extern class cUnk85a160 g_unk0x009d0d20;
// GLOBAL: ISLAND2 0x05d51b14
extern int g_unk0x05d51b14;
// GLOBAL: ISLAND2 0x05d51b18
extern int g_unk0x05d51b18;
// GLOBAL: ISLAND2 0x05d51b1c
extern cUnk860c80* g_unk0x05d51b1c[10];
// GLOBAL: ISLAND2 0x05d51b44
extern cUnk8610a2* g_unk0x05d51b44[10];
// GLOBAL: ISLAND2 0x05d51b6c
extern int g_unk0x05d51b6c;

inline int cUnk85a160::FUN_0085b480()
{
	return g_unk0x05d51b6c;
}

#endif
