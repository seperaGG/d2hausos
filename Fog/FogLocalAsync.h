#ifndef FOGLOCALASYNC_H
#define FOGLOCALASYNC_H
#include <windows.h>
#include "Storm.h"

BOOL __fastcall SafesockGetSavePath(char *pszPath, DWORD dwSize);
BOOL __fastcall SafesockOpenStormFile(const char *pszFileName, HANDLE *phFile);
BOOL __fastcall SafesockCloseStormFile(HANDLE hFile);
BOOL __fastcall SafesockReadStormFile(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, OVERLAPPED *ptOverlapped, FILECALLBACK *ptCallback, int nPriority);
DWORD __fastcall SafesockGetStormFileSize(HANDLE hFile, DWORD *pdwFileSizeHigh);
DWORD __fastcall SafesockSetStormFilePointer(HANDLE hFile, LONG lDistance, LONG *plDistanceHigh, DWORD dwMethod);
void __cdecl ErrorManagerError(int nLevel, const char *pszMessage, const char *pszFile, int nLine);
struct D2POOLSYSTEM;
void *__fastcall ErrorManagerPoolAlloc(D2POOLSYSTEM *pPool, int nSize, const char *pszFile, int nLine, int nUnused);
BOOL __fastcall ErrorManagerPoolFree(D2POOLSYSTEM *pPool, void *pMemory, const char *pszFile, int nLine, int nUnused);

#define FogErrorManagerError(nLevel, pszMessage, pszFile, nLine) \
	ErrorManagerError((int)(nLevel), (const char *)(pszMessage), (const char *)(pszFile), (int)(nLine))
void __cdecl ErrorManagerLog(const char *pszFormat, ...);
#define FogErrorManagerLog ErrorManagerLog
#define ErrorManagerPoolAllocRaw(pPool, nSize, pszFile, nLine, nUnused) \
	ErrorManagerPoolAlloc((D2POOLSYSTEM *)(pPool), (int)(nSize), (const char *)(pszFile), (int)(nLine), (int)(nUnused))
#define ErrorManagerPoolFreeRaw(pPool, pMemory, pszFile, nLine, nUnused) \
	ErrorManagerPoolFree((D2POOLSYSTEM *)(pPool), (void *)(pMemory), (const char *)(pszFile), (int)(nLine), (int)(nUnused))

#endif
