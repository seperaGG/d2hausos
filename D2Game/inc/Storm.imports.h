#ifndef D2GAME_STORM_IMPORTS_H
#define D2GAME_STORM_IMPORTS_H

#include <windows.h>

extern "C" DWORD __stdcall StormOrdinal401(DWORD, DWORD, DWORD, DWORD);
#define SMemAlloc(dwBytes, pszFile, nLine, dwFlags) ((void *)StormOrdinal401((DWORD)(dwBytes), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(dwFlags)))
BOOL __stdcall SMemFree(void *pMemory, const char *pszFile, int nLine, DWORD dwFlags);
void * __stdcall SMemReAlloc(void *pMemory, DWORD dwBytes, const char *pszFile, int nLine, DWORD dwFlags);
void __stdcall SMemCopy(void *pDest, const void *pSource, DWORD dwBytes);
BOOL __stdcall SRegLoadString(const char *pszKey, const char *pszValue, DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars);
BOOL __stdcall SRegLoadValue(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD *pdwValue);
BOOL __stdcall SRegSaveString(const char *pszKey, const char *pszValue, DWORD dwFlags, const char *pszString);
DWORD __stdcall SStrCopy(char *pszDest, const char *pszSource, DWORD dwMaxLength);
DWORD __stdcall SStrLen(const char *pszString);
int __stdcall SStrCmp(const char *pszString1, const char *pszString2, DWORD dwMaxLength);
int __stdcall SStrCmpI(const char *pszString1, const char *pszString2, DWORD dwMaxLength);

#endif
