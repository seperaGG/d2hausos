#ifndef MATCH_FOGIMPORTS_H
#define MATCH_FOGIMPORTS_H
#include <windows.h>

extern "C" DWORD __fastcall FogOrdinal10015(DWORD);
#ifdef D2_FOG_ASSERT_PROTOTYPE
extern "C" DWORD __cdecl FogOrdinal10023(const char *, const char *, int);
#else
extern "C" DWORD __cdecl FogOrdinal10023(...);
#endif
extern "C" DWORD __cdecl FogOrdinal10024(const char *, const char *, int);
extern "C" DWORD __fastcall FogOrdinal10042(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10043(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10149(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10152(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10154(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10156(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10157(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10159(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10162(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10165(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10170(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10171(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10172(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10173(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10175(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10177(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10178(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10151(DWORD, DWORD);

#define FogSafesockResolve(pszHost) \
	((const char *)FogOrdinal10015((DWORD)(pszHost)))

#define ErrorManagerAssertRaw FogOrdinal10023
#define ErrorManagerHaltRaw FogOrdinal10024
#define ErrorManagerAllocRaw FogOrdinal10042
#define ErrorManagerFreeRaw FogOrdinal10043

extern "C" DWORD __cdecl FogOrdinal10026(...);
#define ErrorManagerAlloc(nSize, pszFile, nLine, nUnused) \
	((void *)FogOrdinal10042((DWORD)(nSize), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(nUnused)))
extern "C" DWORD __fastcall FogOrdinal10102(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10103(DWORD);
extern "C" DWORD __fastcall FogOrdinal10104(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10105(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10106(DWORD, DWORD, DWORD, DWORD);
#define ErrorManagerError(nLevel, pszMessage, pszFile, nLine) \
	FogOrdinal10026((DWORD)(nLevel), (DWORD)(pszMessage), (DWORD)(pszFile), (DWORD)(nLine))
#define ErrorManagerHalt(pszMessage, pszFile, nLine) \
	FogOrdinal10024((const char *)(pszMessage), (const char *)(pszFile), (int)(nLine))
#define ErrorManagerAssertRaw FogOrdinal10023
#define ErrorManagerHaltRaw FogOrdinal10024
#define ErrorManagerAllocRaw FogOrdinal10042
#define ErrorManagerFreeRaw FogOrdinal10043
#define SafesockOpenStormFileRaw FogOrdinal10102
#define SafesockCloseStormFileRaw FogOrdinal10103
#define SafesockReadStormFileRaw FogOrdinal10104
#define SafesockGetStormFileSizeRaw FogOrdinal10105
#define SafesockSetStormFilePointerRaw FogOrdinal10106

extern "C" DWORD __cdecl FogOrdinal10018(...);
extern "C" DWORD __cdecl FogOrdinal10022(...);
extern "C" DWORD __cdecl FogOrdinal10025(...);
extern "C" DWORD __cdecl FogOrdinal10029(...);
extern "C" DWORD __fastcall FogOrdinal10091(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10092(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10094(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10095(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10097(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10045(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10046(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD gdwBitMasks[];
#define FogDataArraysSprintf FogOrdinal10018
#define ErrorManagerWarnRaw FogOrdinal10025
#define ErrorManagerLog FogOrdinal10029
#define AsyncDataLoadRaw FogOrdinal10091
#define FogAsyncDataIsLoaded(ptAsyncData) ((BOOL)((DWORD(__fastcall *)(DWORD))FogOrdinal10092)((DWORD)(ptAsyncData)))
#define FogAsyncDataGetBuffer(ptAsyncData) ((BYTE *)((DWORD(__fastcall *)(DWORD))FogOrdinal10094)((DWORD)(ptAsyncData)))
#define FogAsyncDataGetSize(ptAsyncData) ((DWORD(__fastcall *)(DWORD))FogOrdinal10095)((DWORD)(ptAsyncData))
#define AsyncDataFree(ptAsyncData) ((DWORD(__fastcall *)(DWORD))FogOrdinal10097)((DWORD)(ptAsyncData))
#define ErrorManagerPoolAllocRaw FogOrdinal10045
#define ErrorManagerPoolFreeRaw FogOrdinal10046
#define SafesockOpenStormFile(dwFileName, dwFileHandleOut) \
	FogOrdinal10102((DWORD)(dwFileName), (DWORD)(dwFileHandleOut))
#define SafesockCloseStormFile(dwArg) FogOrdinal10103((DWORD)(dwArg))
#define SafesockReadStormFile(dwFile, dwBuffer, dwBytes, dwBytesReadOut, dwOverlapped, dwCallback, dwUnused) \
	FogOrdinal10104((DWORD)(dwFile), (DWORD)(dwBuffer), (DWORD)(dwBytes), (DWORD)(dwBytesReadOut),              \
		(DWORD)(dwOverlapped), (DWORD)(dwCallback), (DWORD)(dwUnused))
#define SafesockGetStormFileSize(dwFile, dwFileSizeHighOut) \
	FogOrdinal10105((DWORD)(dwFile), (DWORD)(dwFileSizeHighOut))

#endif
