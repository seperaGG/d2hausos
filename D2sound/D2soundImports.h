#ifndef MATCH_D2SOUND_IMPORTS_H
#define MATCH_D2SOUND_IMPORTS_H

#include <windows.h>
#include "Storm.h"

BOOL __stdcall SFileDdaBeginEx(HANDLE hFile, DWORD dwBufferSize, DWORD dwFlags, DWORD dwOffset, LONG lVolume, LONG lPan, LPDIRECTSOUNDBUFFER pBuffer);
BOOL __stdcall SFileDdaDestroy(void);
BOOL __stdcall SFileDdaEnd(HANDLE hFile);
BOOL __stdcall SFileDdaGetPos(HANDLE hFile, DWORD *pdwPosition, DWORD *pdwMaxPosition);
BOOL __stdcall SFileDdaInitialize(LPDIRECTSOUND pDirectSound);
#include "D2gfx.h"

#endif
