#ifndef MATCH_STORMIMPORTS_H
#define MATCH_STORMIMPORTS_H
#include <windows.h>

extern "C" DWORD __stdcall StormOrdinal401(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal403(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal501(DWORD, DWORD, DWORD);

#define SMemAlloc(dwBytes, pszFile, nLine, dwFlags) \
	((void *)StormOrdinal401((DWORD)(dwBytes), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(dwFlags)))

#define SMemFree(pMemory, pszFile, nLine, dwFlags) \
	((BOOL)StormOrdinal403((DWORD)(pMemory), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(dwFlags)))

#define SStrCopy(pszDest, pszSource, dwMaxLength) \
	StormOrdinal501((DWORD)(pszDest), (DWORD)(pszSource), (DWORD)(dwMaxLength))

extern "C" DWORD __stdcall StormOrdinal252(DWORD);
extern "C" DWORD __stdcall StormOrdinal266(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal276(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal503(DWORD, DWORD, DWORD);
#define SFileCloseArchiveRaw StormOrdinal252
#define SFileOpenArchive(pszName, nPriority, dwFlags, phArchive) \
	((BOOL)StormOrdinal266((DWORD)(pszName), (DWORD)(nPriority), (DWORD)(dwFlags), (DWORD)(phArchive)))
#define SFileGetFileName(hFile, pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal276((DWORD)(hFile), (DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#define SStrAppend(pszDest, pszSource, dwMaxLength) \
	StormOrdinal503((DWORD)(pszDest), (DWORD)(pszSource), (DWORD)(dwMaxLength))

extern "C" DWORD __stdcall StormOrdinal405(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal423(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal502(DWORD, DWORD, DWORD);
#define SMemReAlloc(pMemory, dwBytes, pszFile, nLine, dwFlags)                                \
	((void *)StormOrdinal405((DWORD)(pMemory), (DWORD)(dwBytes), (DWORD)(pszFile), (DWORD)(nLine), \
		(DWORD)(dwFlags)))
#define SRegLoadValue(pszKey, pszValue, dwFlags, pdwValue) \
	((BOOL)StormOrdinal423((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pdwValue)))
#define SStrHash(pszString, dwFlags, dwSeed) \
	StormOrdinal502((DWORD)(pszString), (DWORD)(dwFlags), (DWORD)(dwSeed))

#endif
