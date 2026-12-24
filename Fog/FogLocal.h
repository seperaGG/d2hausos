#ifndef FOGLOCAL_H
#define FOGLOCAL_H
#define MATCH_FOGIMPORTS_H
#include <windows.h>
#include "FogLinkNames.h"

void __cdecl ErrorManagerAssert(const char *pszExpression, const char *pszFile, int nLine);
void __cdecl ErrorManagerHalt(const char *pszMessage, const char *pszFile, int nLine);
void __cdecl ErrorManagerWarn(const char *pszMessage, const char *pszFile, int nLine);
void *__fastcall ErrorManagerAlloc(int nSize, const char *pszFile, int nLine, int nUnused);
BOOL __fastcall ErrorManagerFree(void *pMemory, const char *pszFile, int nLine, int nUnused);
char *__cdecl DataArraysSprintf(char *pszBuffer, const char *pszFormat, ...);

int __stdcall QServerGetNumMessages(struct QSERVER *ptServer);
void __stdcall QServerNothing(struct QSERVER *ptServer);

extern BOOL gfTimeCriticalSections;
extern DWORD gcsCriticalSectionTimer;
extern DWORD gqwCriticalSectionTimer;
void __fastcall FogEnterCriticalSection(CRITICAL_SECTION *ptLock, int nLine);
void __fastcall FogLeaveCriticalSection(CRITICAL_SECTION *ptLock, int nLine);
#define FOG_ENTER_CRITICAL_SECTION(ptLock) FogEnterCriticalSection(ptLock, __LINE__)
#define FOG_LEAVE_CRITICAL_SECTION(ptLock) FogLeaveCriticalSection(ptLock, __LINE__)
void __stdcall QServerClose(HANDLE hServer, SOCKET hSocket, const char *pszFile, int nLine);

#define FogErrorManagerHalt(pszMessage, pszFile, nLine) \
	ErrorManagerHalt((const char *)(pszMessage), (const char *)(pszFile), (int)(nLine))
#define ErrorManagerAssertRaw ErrorManagerAssert
#define ErrorManagerHaltRaw ErrorManagerHalt
#define ErrorManagerWarnRaw ErrorManagerWarn
#define ErrorManagerAllocRaw(nSize, pszFile, nLine, nUnused) \
	ErrorManagerAlloc((int)(nSize), (const char *)(pszFile), (int)(nLine), (int)(nUnused))
#define ErrorManagerFreeRaw(pMemory, pszFile, nLine, nUnused) \
	ErrorManagerFree((void *)(pMemory), (const char *)(pszFile), (int)(nLine), (int)(nUnused))
#define FogDataArraysSprintf DataArraysSprintf

#endif
