#ifndef COMPAT_MMSYSTEM_H
#define COMPAT_MMSYSTEM_H

#include <windows.h>

typedef struct HWAVEOUT__** LPHWAVEOUT;
typedef struct HMIDIOUT__** LPHMIDIOUT;

typedef struct waveformat_tag {
	WORD wFormatTag;
	WORD nChannels;
	DWORD nSamplesPerSec;
	DWORD nAvgBytesPerSec;
	WORD nBlockAlign;
} WAVEFORMAT, *LPWAVEFORMAT;

typedef struct pcmwaveformat_tag {
	WAVEFORMAT wf;
	WORD wBitsPerSample;
} PCMWAVEFORMAT;

#endif
