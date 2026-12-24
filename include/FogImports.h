#ifndef MATCH_FOGIMPORTS_H
#define MATCH_FOGIMPORTS_H
#include <windows.h>

extern "C" DWORD __fastcall FogOrdinal10014(DWORD);
#ifdef D2_FOG_ASSERT_PROTOTYPE
extern "C" DWORD __cdecl FogOrdinal10021(const char *, const char *, int);
#else
extern "C" DWORD __cdecl FogOrdinal10021(...);
#endif
extern "C" DWORD __cdecl FogOrdinal10022(const char *, const char *, int);
extern "C" DWORD __fastcall FogOrdinal10033(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10034(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10114(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10115(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10117(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10119(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10120(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10122(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10123(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10125(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10126(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10127(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10128(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10129(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10131(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10133(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10151(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10155(DWORD, DWORD);

#define FogSafesockResolve(pszHost) \
	((const char *)FogOrdinal10014((DWORD)(pszHost)))

#define ErrorManagerAssertRaw FogOrdinal10021
#define ErrorManagerHaltRaw FogOrdinal10022
#define ErrorManagerAllocRaw FogOrdinal10033
#define ErrorManagerFreeRaw FogOrdinal10034

extern "C" DWORD __cdecl FogOrdinal10024(...);
#define ErrorManagerAlloc(nSize, pszFile, nLine, nUnused) \
	((void *)FogOrdinal10033((DWORD)(nSize), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(nUnused)))
extern "C" DWORD __fastcall FogOrdinal10075(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10076(DWORD);
extern "C" DWORD __fastcall FogOrdinal10077(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10078(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10079(DWORD, DWORD, DWORD, DWORD);
#define ErrorManagerError(nLevel, pszMessage, pszFile, nLine) \
	FogOrdinal10024((DWORD)(nLevel), (DWORD)(pszMessage), (DWORD)(pszFile), (DWORD)(nLine))
#define ErrorManagerHalt(pszMessage, pszFile, nLine) \
	FogOrdinal10022((const char *)(pszMessage), (const char *)(pszFile), (int)(nLine))
#define ErrorManagerAssertRaw FogOrdinal10021
#define ErrorManagerHaltRaw FogOrdinal10022
#define ErrorManagerAllocRaw FogOrdinal10033
#define ErrorManagerFreeRaw FogOrdinal10034
#define SafesockOpenStormFileRaw FogOrdinal10075
#define SafesockCloseStormFileRaw FogOrdinal10076
#define SafesockReadStormFileRaw FogOrdinal10077
#define SafesockGetStormFileSizeRaw FogOrdinal10078
#define SafesockSetStormFilePointerRaw FogOrdinal10079

extern "C" DWORD __cdecl FogOrdinal10016(...);
extern "C" DWORD __cdecl FogOrdinal10020(...);
extern "C" DWORD __cdecl FogOrdinal10023(...);
extern "C" DWORD __cdecl FogOrdinal10026(...);
extern "C" DWORD __fastcall FogOrdinal10066(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10067(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10069(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10070(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10072(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10140(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10141(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD gdwBitMasks[];
#define FogDataArraysSprintf FogOrdinal10016
#define FogErrorManagerGetSysInfo() ((void *)FogOrdinal10020())
#define ErrorManagerWarnRaw FogOrdinal10023
#define ErrorManagerLog FogOrdinal10026
#define AsyncDataLoadRaw FogOrdinal10066
#define FogAsyncDataIsLoaded(ptAsyncData) ((BOOL)((DWORD(__fastcall *)(DWORD))FogOrdinal10067)((DWORD)(ptAsyncData)))
#define FogAsyncDataGetBuffer(ptAsyncData) ((BYTE *)((DWORD(__fastcall *)(DWORD))FogOrdinal10069)((DWORD)(ptAsyncData)))
#define FogAsyncDataGetSize(ptAsyncData) ((DWORD(__fastcall *)(DWORD))FogOrdinal10070)((DWORD)(ptAsyncData))
#define AsyncDataFree(ptAsyncData) ((DWORD(__fastcall *)(DWORD))FogOrdinal10072)((DWORD)(ptAsyncData))
#define ErrorManagerPoolAllocRaw FogOrdinal10140
#define ErrorManagerPoolFreeRaw FogOrdinal10141
#define SafesockOpenStormFile(dwFileName, dwFileHandleOut) \
	FogOrdinal10075((DWORD)(dwFileName), (DWORD)(dwFileHandleOut))
#define SafesockCloseStormFile(dwArg) FogOrdinal10076((DWORD)(dwArg))
#define SafesockReadStormFile(dwFile, dwBuffer, dwBytes, dwBytesReadOut, dwOverlapped, dwCallback, dwUnused) \
	FogOrdinal10077((DWORD)(dwFile), (DWORD)(dwBuffer), (DWORD)(dwBytes), (DWORD)(dwBytesReadOut),              \
		(DWORD)(dwOverlapped), (DWORD)(dwCallback), (DWORD)(dwUnused))
#define SafesockGetStormFileSize(dwFile, dwFileSizeHighOut) \
	FogOrdinal10078((DWORD)(dwFile), (DWORD)(dwFileSizeHighOut))

#endif
