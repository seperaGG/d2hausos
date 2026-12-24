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
BOOL __fastcall FogStubIsActive(void);
void __stdcall FogStubSetValue(DWORD dwArg1, DWORD dwArg2, DWORD dwArg3);
void __fastcall FogStubFlush(void);
void __fastcall FogStubReset(void);
void __fastcall FogStubBegin(void);
void __fastcall FogStubEnd(void);
void __stdcall QServerNothing(struct QSERVER *ptServer);   extern int sgnFogPad00; extern int sgnFogPad01; extern int sgnFogPad02; extern int sgnFogPad03; extern int sgnFogPad04; extern int sgnFogPad05; extern int sgnFogPad06; extern int sgnFogPad07; extern int sgnFogPad08; extern int sgnFogPad09; extern int sgnFogPad10; extern int sgnFogPad11; extern int sgnFogPad12; extern int sgnFogPad13; extern int sgnFogPad14; extern int sgnFogPad15; extern int sgnFogPad16; extern int sgnFogPad17; extern int sgnFogPad18; extern int sgnFogPad19; extern int sgnFogPad20;

extern "C" BOOL gfTimeCriticalSections;
extern "C" CRITICAL_SECTION gcsCriticalSectionTimer;
extern "C" __int64 gqwCriticalSectionTimer[4096];
template <class T> __inline void FogEnterCriticalSection(T *ptLock, int nLine)
{
	if (gfTimeCriticalSections)
	{
		LARGE_INTEGER tStart;
		LARGE_INTEGER tEnd;
		LARGE_INTEGER tTime;

		QueryPerformanceCounter(&tStart);
		EnterCriticalSection(ptLock);
		QueryPerformanceCounter(&tEnd);
		tTime.QuadPart = tEnd.QuadPart - tStart.QuadPart;
		EnterCriticalSection(&gcsCriticalSectionTimer);
		gqwCriticalSectionTimer[nLine] += tTime.QuadPart;
		LeaveCriticalSection(&gcsCriticalSectionTimer);
	}
	else
	{
		EnterCriticalSection(ptLock);
	}
}
#define FOG_ENTER_CRITICAL_SECTION(ptLock) FogEnterCriticalSection(ptLock, __LINE__)
void __stdcall QServerClose(struct QSERVER *ptServer, SOCKET hSocket, const char *pszFile, int nLine);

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
