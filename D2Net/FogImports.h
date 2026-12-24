#ifndef MATCH_FOGIMPORTS_H
#define MATCH_FOGIMPORTS_H
#include <windows.h>

extern "C" DWORD __fastcall FogOrdinal10014(DWORD);
extern "C" DWORD __cdecl FogOrdinal10021(...);
extern "C" DWORD __cdecl FogOrdinal10022(...);
extern "C" DWORD __fastcall FogOrdinal10033(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10034(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10114(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10115(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10117(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10119(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10120(DWORD, DWORD, DWORD, DWORD);
extern "C" void __stdcall FogOrdinal10122(DWORD, DWORD, DWORD);
extern "C" void __stdcall FogOrdinal10123(DWORD, DWORD, DWORD, DWORD);
extern "C" void __stdcall FogOrdinal10125(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10126(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10127(DWORD, DWORD);
extern "C" void __stdcall FogOrdinal10128(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10129(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10131(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10133(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10151(DWORD, DWORD);
extern "C" void __stdcall FogOrdinal10155(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10157(DWORD);
extern "C" void __stdcall FogOrdinal10165(DWORD);
extern "C" void __stdcall FogOrdinal10166(DWORD, DWORD);

extern "C" __declspec(dllimport) CRITICAL_SECTION gcsCriticalSectionTimer;
extern "C" __declspec(dllimport) BOOL gfTimeCriticalSections;
extern "C" __declspec(dllimport) __int64 gqwCriticalSectionTimer[];

__inline void FogEnterCriticalSection(CRITICAL_SECTION *ptLock, int nLine)
{
	if (gfTimeCriticalSections)
	{
		LARGE_INTEGER tStart;
		LARGE_INTEGER tEnd;
		__int64 qwTime;

		QueryPerformanceCounter(&tStart);
		EnterCriticalSection(ptLock);
		QueryPerformanceCounter(&tEnd);
		qwTime = tEnd.QuadPart - tStart.QuadPart;
		EnterCriticalSection(&gcsCriticalSectionTimer);
		gqwCriticalSectionTimer[nLine] += qwTime;
		LeaveCriticalSection(&gcsCriticalSectionTimer);
	}
	else
		EnterCriticalSection(ptLock);
}
#define FOG_ENTER_CRITICAL_SECTION(ptLock) FogEnterCriticalSection(ptLock, __LINE__)

#define FogSafesockResolve(pszHost) \
	((const char *)FogOrdinal10014((DWORD)(pszHost)))

#define FogQServerCreate(nMode, nNumMsgLists, nPort, fForce98, pfnParse, pfnAccept, pfnClose, pfnLocalSend) \
	((void *)FogOrdinal10114((DWORD)(nMode), (DWORD)(nNumMsgLists), (DWORD)(nPort), (DWORD)(fForce98),      \
		(DWORD)(pfnParse), (DWORD)(pfnAccept), (DWORD)(pfnClose), (DWORD)(pfnLocalSend)))

#define FogQServerDestroy(ptServer, pbData, nBytes) \
	((BOOL)FogOrdinal10115((DWORD)(ptServer), (DWORD)(pbData), (DWORD)(nBytes)))

#define FogQServerWait(ptServer, dwMilliseconds) \
	FogOrdinal10117((DWORD)(ptServer), (DWORD)(dwMilliseconds))

#define FogQServerGetMessage(ptServer, nMsgType, pbBuffer, dwBuffSize) \
	((int)FogOrdinal10119((DWORD)(ptServer), (DWORD)(nMsgType), (DWORD)(pbBuffer), (DWORD)(dwBuffSize)))

#define FogQServerSend(ptServer, hSocket, pbData, nBytes) \
	((int)FogOrdinal10120((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(pbData), (DWORD)(nBytes)))

#define FogQServerGetAddressString(ptServer, hSocket, pszAddress) \
	FogOrdinal10122((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(pszAddress))

#define QServerDisconnect(ptServer, hSocket, pszFile, nLine) \
	FogOrdinal10123((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(pszFile), (DWORD)(nLine))

#define FogQServerClose(ptServer, hSocket, pszFile, nLine) \
	FogOrdinal10125((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(pszFile), (DWORD)(nLine))

#define FogQServerSetBlockHook(ptServer, pfnHook) \
	FogOrdinal10126((DWORD)(ptServer), (DWORD)(pfnHook))

#define FogQServerSetUnusedHook(ptServer, pfnHook) \
	FogOrdinal10127((DWORD)(ptServer), (DWORD)(pfnHook))

#define FogQServerSetClientValue(ptServer, hSocket, dwValue) \
	FogOrdinal10128((DWORD)(ptServer), (DWORD)(hSocket), (DWORD)(dwValue))

#define FogQServerGetClientValue(ptServer, hSocket) \
	FogOrdinal10129((DWORD)(ptServer), (DWORD)(hSocket))

#define FogQServerInject(ptServer, pbData, nBytes, hSocket) \
	((BOOL)FogOrdinal10131((DWORD)(ptServer), (DWORD)(pbData), (DWORD)(nBytes), (DWORD)(hSocket)))

#define FogQServerPump(ptServer, dwMilliseconds) \
	((BOOL)FogOrdinal10133((DWORD)(ptServer), (DWORD)(dwMilliseconds)))

#define FogQServerSetBlocking(ptServer, fBlocking) \
	((BOOL)FogOrdinal10151((DWORD)(ptServer), (DWORD)(fBlocking)))

#define FogQServerSetAddressLimit(ptServer, dwLimit) \
	FogOrdinal10155((DWORD)(ptServer), (DWORD)(dwLimit))

#define QServerGetNumClients(ptServer) \
	FogOrdinal10157((DWORD)(ptServer))

#define QServerNothing(ptServer) FogOrdinal10165((DWORD)(ptServer))
#define QServerNothing2(ptServer, dwValue) FogOrdinal10166((DWORD)(ptServer), (DWORD)(dwValue))

#define ErrorManagerAssertRaw FogOrdinal10021
#define ErrorManagerHaltRaw FogOrdinal10022
#define ErrorManagerAllocRaw FogOrdinal10033
#define ErrorManagerFreeRaw FogOrdinal10034

extern "C" DWORD __cdecl FogOrdinal10024(...);
#define ErrorManagerAlloc(nSize, pszFile, nLine, nUnused) \
	((void *)FogOrdinal10033((DWORD)(nSize), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(nUnused)))
extern "C" DWORD __fastcall FogOrdinal10075(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10076(DWORD);
extern "C" DWORD __fastcall FogOrdinal10077(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10078(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10079(DWORD, DWORD, DWORD, DWORD);
#define ErrorManagerError(nLevel, pszMessage, pszFile, nLine) \
	FogOrdinal10024((DWORD)(nLevel), (DWORD)(pszMessage), (DWORD)(pszFile), (DWORD)(nLine))
#define ErrorManagerHalt(pszMessage, pszFile, nLine) \
	FogOrdinal10022((DWORD)(pszMessage), (DWORD)(pszFile), (DWORD)(nLine))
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
extern "C" DWORD __fastcall FogOrdinal10066(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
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
#define SafesockReadStormFile(dwFile, dwBuffer, dwBytes, dwBytesReadOut, dwOverlapped, dwCallback) \
	FogOrdinal10077((DWORD)(dwFile), (DWORD)(dwBuffer), (DWORD)(dwBytes), (DWORD)(dwBytesReadOut),    \
		(DWORD)(dwOverlapped), (DWORD)(dwCallback))
#define SafesockGetStormFileSize(dwFile, dwFileSizeHighOut) \
	FogOrdinal10078((DWORD)(dwFile), (DWORD)(dwFileSizeHighOut))

#endif
