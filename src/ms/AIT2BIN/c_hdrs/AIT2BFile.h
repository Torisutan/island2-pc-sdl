#ifndef AIT2BFILE_H
#define AIT2BFILE_H

#include <windows.h>
#include <dmusici.h>

// A text file with a script, split into lines.
struct sUnk008613f8 {
	char unk0x00[260];	// name of the file
	int unk0x104;		// its size
	int unk0x108;		// how many lines there are
	int unk0x10c;		// the line that is read next
	char** unk0x110;	// the lines
	char* unk0x114;		// their text
};

// The names of the sound effects and their numbers in g_unk0x00959030.
// GLOBAL: ISLAND2 0x05d51b74
extern void* g_unk0x05d51b74;

// A piece of music.
class cUnk860c80 {
public:
	cUnk860c80();
	~cUnk860c80();
	HRESULT FUN_00860cc6(IDirectMusicLoader* a, const char* b);
	HRESULT FUN_00860d70(IDirectMusicCollection* a);
	IDirectMusicSegment* FUN_0085b500();

	IDirectMusicSegment* unk0x00;
};

class cUnk860da4 {
public:
	cUnk860da4();
	~cUnk860da4();
	HRESULT FUN_00860dea(IDirectMusicLoader* a, char* b);

	IDirectMusicSegment* unk0x00;
};

// The chords a piece of music can use.
class cUnk860e94 {
public:
	cUnk860e94();
	~cUnk860e94();
	HRESULT FUN_00860eda(IDirectMusicLoader* a, char* b);

	IDirectMusicChordMap* unk0x00;
};

// A style, which holds the patterns and motifs of the music.
class cUnk860f84 {
public:
	cUnk860f84();
	~cUnk860f84();
	HRESULT FUN_00860fca(IDirectMusicLoader* a, char* b);

	IDirectMusicStyle* unk0x00;
};

// A collection of instruments.
class cUnk8610a2 {
public:
	cUnk8610a2();
	~cUnk8610a2();
	HRESULT FUN_008610f1(IDirectMusicLoader* a, const char* b);
	IDirectMusicCollection* FUN_0085b4c0();

	IDirectMusicCollection* unk0x00;
};

inline IDirectMusicSegment* cUnk860c80::FUN_0085b500()
{
	return unk0x00;
}

inline IDirectMusicCollection* cUnk8610a2::FUN_0085b4c0()
{
	return unk0x00;
}

void FUN_0085b700();
int FUN_008612b0(struct sUnk008613f8* a);
int FUN_008612f5(char* a);
char* FUN_00861373(char* a);
char* FUN_008613a3(char* a);
char* FUN_008613de(char* a);
struct sUnk008613f8* FUN_008613f8(char* a, int b);
void FUN_008617d4(char* a, char* b, int c);
void FUN_0086184b(struct sUnk008613f8* a);
int FUN_008618a0(struct sUnk008613f8* a, int b);
char* FUN_008618e3(struct sUnk008613f8* a, unsigned char b);

#endif
