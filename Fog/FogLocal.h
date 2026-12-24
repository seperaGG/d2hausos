#ifndef FOGLOCAL_H
#define FOGLOCAL_H
#define MATCH_FOGIMPORTS_H
#include <windows.h>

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
void __stdcall QServerNothing(struct QSERVER *ptServer);

extern BOOL gfTimeCriticalSections;
extern DWORD gcsCriticalSectionTimer;
extern DWORD gqwCriticalSectionTimer;
#define FOG_ENTER_CRITICAL_SECTION(ptLock) EnterCriticalSection(ptLock)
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
