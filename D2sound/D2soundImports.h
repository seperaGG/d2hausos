#ifndef MATCH_D2SOUND_IMPORTS_H
#define MATCH_D2SOUND_IMPORTS_H

#include <windows.h>
#include "Storm.h"

BOOL __stdcall SRegSaveValue(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD dwValue);
void __fastcall QServerNoteThread(DWORD dwThreadId, HANDLE hThread, BOOL fUnused);
void __fastcall QServerEndThread(DWORD dwThreadId);
BOOL __stdcall SFileDdaBeginEx(HANDLE hFile, DWORD dwBufferSize, DWORD dwFlags, DWORD dwOffset, LONG lVolume, LONG lPan, LPDIRECTSOUNDBUFFER pBuffer);
BOOL __stdcall SFileDdaDestroy(void);
BOOL __stdcall SFileDdaEnd(HANDLE hFile);
BOOL __stdcall SFileDdaGetPos(HANDLE hFile, DWORD *pdwPosition, DWORD *pdwMaxPosition);
BOOL __stdcall SFileDdaInitialize(LPDIRECTSOUND pDirectSound);
#include "D2gfx.h"

#endif
