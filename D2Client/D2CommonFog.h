#ifndef MATCH_D2COMMONFOG_H
#define MATCH_D2COMMONFOG_H

#include <windows.h>
#include "FogImports.h"

struct SAFESOCK;
struct ERRORMANAGERSYSINFO;
struct DATAARRAY;
struct D2QSSOCKET;
struct ASYNCDATA;
struct BITBUFFER;
struct STRPACK;
struct D2POOLSYSTEM;
struct QSERVER;

typedef void(__fastcall *QSADDRESSHOOK)(DWORD, const char *, int);
typedef int(__fastcall *QSLOCALSEND)(QSERVER *, const BYTE *, int);
typedef BOOL(__fastcall *QSCLIENTHOOK)(QSERVER *, int, const char *, int);
typedef int(__fastcall *QSPARSE)(BYTE *, int, int *, int *, int *, int *, int, DWORD);
typedef BOOL (__fastcall *D2QSDISPATCH)(BYTE *, DWORD, void *);

BOOL __fastcall SafesockStartup(void);
SAFESOCK *__fastcall SafesockConnect(const char *, DWORD, LPTHREAD_START_ROUTINE, LPVOID, const char *);
SAFESOCK *__fastcall SafesockConnectWithFlags(const char *, u_short, LPTHREAD_START_ROUTINE, LPVOID, const char *, DWORD);
void __fastcall SafesockClose(SAFESOCK *);
int __fastcall SafesockRecv(SAFESOCK *, char *, int);
int __fastcall SafesockSend(SAFESOCK *, const char *, int);
BOOL __fastcall SafesockCanRead(SAFESOCK *);
int __fastcall SafesockSendUnlocked(SAFESOCK *, const char *, int);
void __fastcall SafesockLock(SAFESOCK *);
void __fastcall SafesockUnlock(SAFESOCK *);
BOOL __fastcall SafesockGetPeerName(SAFESOCK *, SOCKADDR *, int *);
const char *__fastcall SafesockGetLocalAddress(void);
const char *__fastcall SafesockAddressToString(u_long);
const char *__fastcall SafesockResolve(const char *);
BOOL __fastcall SafesockGetError(SAFESOCK *, DWORD *, DWORD *);
char *__cdecl DataArraysSprintf(char *, const char *, ...);
void __fastcall ErrorManagerInit(const char *, void (__cdecl *pfnCallback)(void), const char *, BOOL);
void __fastcall ErrorManagerSetExceptionFilter(void);
void __fastcall ErrorManagerSetLogName(const char *);
ERRORMANAGERSYSINFO *__fastcall ErrorManagerGetSysInfo(void);
void __cdecl ErrorManagerReport(int, const char *, int, const char *, ...);
void __cdecl ErrorManagerLogText(const char *, ...);
int __cdecl ErrorManagerDebugPrint(const char *, ...);
int __cdecl ErrorManagerDebugPrintFlags(DWORD, const char *, ...);
void __cdecl ErrorManagerDebugPrintCaps(const char *, ...);
int __cdecl ErrorManagerDebugLog(const char *, ...);
BOOL __fastcall ErrorManagerIsInError(void);
void *__fastcall ErrorManagerRealloc(void *, int, const char *, int, int);
DWORD __cdecl AsyncDataGetTime(void);
void __fastcall MemPerformanceReset(void);
void __fastcall DataArraysFree(DATAARRAY *);
DWORD __fastcall DataArraysAlloc(DATAARRAY *);
BYTE *__fastcall DataArraysGetUsed(DATAARRAY *, DWORD);
BYTE *__fastcall DataArraysGetElement(DATAARRAY *, DWORD);
D2QSSOCKET *__stdcall D2QSSocketCreate(const char *, DWORD, const char *);
void __stdcall D2QSSocketDestroy(D2QSSOCKET *);
BOOL __stdcall D2QSSocketSend(D2QSSOCKET *, const BYTE *, WORD);
BOOL __stdcall D2QSSocketSendRaw(D2QSSOCKET *, const BYTE *, WORD);
DWORD __stdcall D2QSSocketReceive(D2QSSOCKET *, BYTE *, WORD);
void __stdcall D2QSSocketStart(D2QSSOCKET *);
HANDLE __stdcall D2QSSocketStartAsync(D2QSSOCKET *);
void __stdcall D2QSSocketStop(D2QSSOCKET *);
DWORD __stdcall D2QSSocketWait(D2QSSOCKET *, DWORD);
void __stdcall D2QSSocketSetDispatcher(D2QSSOCKET *, D2QSDISPATCH, void *);
void __stdcall D2QSSocketSetHeader(D2QSSOCKET *, int, int);
SAFESOCK *__stdcall D2QSSocketGetConnection(D2QSSOCKET *);
void __stdcall D2QSSocketSignal(D2QSSOCKET *);
void __fastcall D2QSSocketNop(void);
int __stdcall D2QSSocketReadSevenBitPair(const BYTE *);
void __stdcall D2QSSocketWriteSevenBitPair(BYTE *, DWORD);
void __fastcall AsyncDataInit(BOOL);
BOOL __fastcall AsyncDataIsLoaded(ASYNCDATA *);
void __fastcall AsyncDataWait(ASYNCDATA *);
BYTE *__fastcall AsyncDataGetBuffer(ASYNCDATA *);
DWORD __fastcall AsyncDataGetSize(ASYNCDATA *);
void __fastcall AsyncDataSetBuffer(ASYNCDATA *, int, BYTE *, DWORD);
BOOL __fastcall AsyncDataNothing(void);
void __fastcall SafesockSetFileOptions(DWORD, DWORD);
HANDLE __fastcall SafesockCreateFile(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
BOOL __fastcall SafesockDeleteFile(LPCSTR);
void __stdcall BitManipSetBit(BYTE *, int);
DWORD __stdcall BitManipTestBit(const BYTE *, int);
void __stdcall BitManipClearBit(BYTE *, int);
void __stdcall BitManipToggleBit(BYTE *, int);
void __stdcall BitManipAnd(const BYTE *, const BYTE *, BYTE *, int);
void __stdcall BitManipOr(const BYTE *, const BYTE *, BYTE *, int);
void __stdcall BitManipNot(const BYTE *, BYTE *, int);
void __stdcall BitManipXor(const BYTE *, const BYTE *, BYTE *, int);
void __stdcall BitManipInitBuffer(BITBUFFER *, BYTE *, int);
int __stdcall BitManipGetBytesUsed(const BITBUFFER *);
void __stdcall BitManipWrite(BITBUFFER *, int, int);
int __stdcall BitManipReadSigned(BITBUFFER *, int);
DWORD __stdcall BitManipReadUnsigned(BITBUFFER *, int);
void __stdcall BitManipWriteCode(BITBUFFER *, const int *, int);
int __stdcall BitManipDecode(BITBUFFER *, const int *);
void __stdcall StringPackCreate(STRPACK *, int, const char *);
void __stdcall StringPackPack(const STRPACK *, const char *, BYTE *, int, BOOL);
void __stdcall StringPackUnpack(const STRPACK *, char *, BYTE *, int, int);
WORD __stdcall StringPackHash(const char *);
void __stdcall FogStringCapitalize(char *);
void __cdecl MemPoolSystemCompact(D2POOLSYSTEM *);
void __cdecl MemPoolSystemDebug(D2POOLSYSTEM *, int);
QSERVER *__stdcall QSInit(int, int, u_short, BOOL, QSPARSE, QSCLIENTHOOK, QSCLIENTHOOK, QSLOCALSEND);
BOOL __stdcall QServerDestroy(QSERVER *, const BYTE *, int);
BOOL __stdcall QServerBroadcast(QSERVER *, const BYTE *, int);
DWORD __stdcall QServerWait(QSERVER *, DWORD);
BOOL __stdcall QServerFlushMessages(QSERVER *);
int __stdcall QServerGetMessage(QSERVER *, int, BYTE *, DWORD);
int __stdcall QServerSend(QSERVER *, int, const BYTE *, int);
DWORD __stdcall QServerGetAddress(QSERVER *, int);
void __stdcall QServerGetAddressString(QSERVER *, int, char *, int);
void __stdcall QSHackList(HANDLE, int, const char *, int);
void __stdcall QSHackListIP(HANDLE, struct in_addr, const char *, int);
void __stdcall QServerClose(HANDLE, int, const char *, int);
QSADDRESSHOOK __stdcall QServerSetBlockHook(QSERVER *, QSADDRESSHOOK);
QSADDRESSHOOK __stdcall QServerSetUnusedHook(QSERVER *, QSADDRESSHOOK);
void __stdcall QServerSetClientValue(QSERVER *, int, DWORD);
DWORD __stdcall QServerGetClientValue(QSERVER *, int);
BOOL __stdcall QServerIsLocal(QSERVER *);
BOOL __stdcall QServerInject(QSERVER *, BYTE *, int, int);
BOOL __fastcall FogStringIsWindowsNT(void);
BOOL __stdcall QServerPump(QSERVER *, DWORD);
void __fastcall SafesockDigest(DWORD *, const BYTE *, DWORD);
void __fastcall CpuLogInfo(void);
BOOL __fastcall CpuIsSlow(void);
DATAARRAY *__fastcall DataArraysCreate(const char *, int, int);
void __fastcall ErrorManagerSetPoolsEnabled(BOOL);
void *__fastcall ErrorManagerPoolRealloc(D2POOLSYSTEM *, void *, int, const char *, int, int);
char *__fastcall ErrorManagerEscapeString(char *, const char *, int, char);
void __fastcall SafesockAddBackslash(char *, DWORD);
BOOL __fastcall SafesockCreateDirectories(const char *);
BOOL __fastcall SafesockSetNonBlocking(SAFESOCK *, u_long);
void __fastcall SafesockGetInstallPath(char *, DWORD);
void __fastcall AsyncDataShutdown(void);
DWORD __fastcall SafesockGetFileOption(void);
BOOL __stdcall QServerSetBlocking(QSERVER *, BOOL);
DWORD __cdecl MemPoolSystemGetSize(D2POOLSYSTEM *);
unsigned __int64 __fastcall AsyncDataGetFreeDiskSpace(void);
void __cdecl AsyncDataGetMemoryStatus(MEMORYSTATUS *);
void __stdcall QServerSetAddressLimit(QSERVER *, DWORD);

extern "C"
{
	DWORD __cdecl FogOrdinal10021(...);
	DWORD __cdecl FogOrdinal10022(const char *, const char *, int);
	DWORD __cdecl FogOrdinal10023(...);
	DWORD __cdecl FogOrdinal10024(...);
	DWORD __cdecl FogOrdinal10026(...);
	DWORD __fastcall FogOrdinal10033(DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10034(DWORD, DWORD, DWORD, DWORD);
	extern __declspec(dllimport) DWORD FogOrdinal10039[];
	void __fastcall FogOrdinal10044(DWORD, DWORD);
	DWORD __stdcall FogOrdinal10061(DWORD);
	DWORD __stdcall FogOrdinal10062(DWORD);
	DWORD __fastcall FogOrdinal10066(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10072(DWORD, DWORD);
	DWORD __fastcall FogOrdinal10075(DWORD, DWORD);
	DWORD __fastcall FogOrdinal10076(DWORD);
	DWORD __fastcall FogOrdinal10077(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10078(DWORD, DWORD);
	DWORD __fastcall FogOrdinal10079(DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10082(DWORD);
	DWORD __fastcall FogOrdinal10083(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10084(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10085(DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10086(DWORD, DWORD);
	extern __declspec(dllimport) DWORD FogOrdinal10106[];
	extern __declspec(dllimport) DWORD FogOrdinal10107[];
	DWORD __fastcall FogOrdinal10109(DWORD, DWORD);
	void __cdecl FogOrdinal10110(...);
	void __cdecl FogOrdinal10112(DWORD, DWORD);
	extern __declspec(dllimport) DWORD FogOrdinal10137[];
	DWORD __fastcall FogOrdinal10140(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall FogOrdinal10141(DWORD, DWORD, DWORD, DWORD, DWORD);
	extern __declspec(dllimport) DWORD FogOrdinal10156[];
	void __stdcall FogOrdinal10200(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall FogOrdinal10201(DWORD, DWORD);
	void __stdcall FogOrdinal10202(DWORD);
	DWORD __stdcall FogOrdinal10203(DWORD);
}

#ifndef FogSafesockClose
#define FogSafesockClose(ptSock) \
	SafesockClose((ptSock), 0)
#endif

#ifndef FogErrorManagerInit
#define FogErrorManagerInit(pszAppName, pfnCallback) \
	ErrorManagerInit((pszAppName), (pfnCallback))
#endif

#ifndef ErrorManagerAssert
#define ErrorManagerAssert(pszExpression, pszFile, nLine) \
	FogOrdinal10021((DWORD)(pszExpression), (DWORD)(pszFile), (DWORD)(nLine))
#endif

#ifndef ErrorManagerHalt
#define ErrorManagerHalt(pszMessage, pszFile, nLine) \
	FogOrdinal10022((const char *)(pszMessage), (const char *)(pszFile), (int)(nLine))
#endif

#ifndef ErrorManagerWarn
#define ErrorManagerWarn(pszMessage, pszFile, nLine) \
	FogOrdinal10023((DWORD)(pszMessage), (DWORD)(pszFile), (DWORD)(nLine))
#endif

#ifndef ErrorManagerError
#define ErrorManagerError(nLevel, pszMessage, pszFile, nLine) \
	FogOrdinal10024((DWORD)(nLevel), (DWORD)(pszMessage), (DWORD)(pszFile), (DWORD)(nLine))
#endif

#ifndef ErrorManagerLog
#define ErrorManagerLog \
	FogOrdinal10026
#endif

#ifndef ErrorManagerAlloc
#define ErrorManagerAlloc(nSize, pszFile, nLine, nUnused) \
	((void *)FogOrdinal10033((DWORD)(nSize), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(nUnused)))
#endif

#ifndef ErrorManagerFree
#define ErrorManagerFree(pMemory, pszFile, nLine, nUnused) \
	((BOOL)FogOrdinal10034((DWORD)(pMemory), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(nUnused)))
#endif

#ifndef FogDataArraysInit
#define FogDataArraysInit(lptDataArray) \
	((D2THISCALL *)(lptDataArray))->FogOrdinal10041()
#endif

#ifndef FogDataArraysReset
#define FogDataArraysReset(lptDataArray) \
	((D2THISCALL *)(lptDataArray))->FogOrdinal10042()
#endif

#ifndef FogDataArraysFreeElement
#define FogDataArraysFreeElement(lptDataArray, dwHandle) \
	FogOrdinal10044((DWORD)(lptDataArray), (DWORD)(dwHandle))
#endif

#ifndef FogAsyncDataInit
#define FogAsyncDataInit(fEnable) \
	AsyncDataInit((DWORD)(fEnable), 0)
#endif

#ifndef AsyncDataLoad
#define AsyncDataLoad(pPool, pszFile, fAsync, dwOffset, nSize, pbBuffer, pCallback, nPriority, pszSrcFile, nSrcLine) \
	((void *)FogOrdinal10066((DWORD)(pPool), (DWORD)(pszFile), (DWORD)(fAsync), (DWORD)(dwOffset),                      \
		(DWORD)(nSize), (DWORD)(pbBuffer), (DWORD)(pCallback), (DWORD)(nPriority), (DWORD)(pszSrcFile), (DWORD)(nSrcLine)))
#endif

#ifndef FogAsyncDataIsLoaded
#define FogAsyncDataIsLoaded(ptAsyncData) \
	(AsyncDataIsLoaded((ptAsyncData), 0))
#endif

#ifndef FogAsyncDataGetBuffer
#define FogAsyncDataGetBuffer(ptAsyncData) \
	(AsyncDataGetBuffer((ptAsyncData), 0))
#endif

#ifndef FogAsyncDataGetSize
#define FogAsyncDataGetSize(ptAsyncData) \
	AsyncDataGetSize((ptAsyncData), 0)
#endif

#undef AsyncDataFree
#define AsyncDataFree(ptAsyncData) \
	((D2THISCALL *)(ptAsyncData))->FogOrdinal10072()

#ifndef SafesockOpenStormFile
#define SafesockOpenStormFile(dwFileName, dwFileHandleOut) \
	FogOrdinal10075((DWORD)(dwFileName), (DWORD)(dwFileHandleOut))
#endif

#ifndef SafesockCloseStormFile
#define SafesockCloseStormFile(dwArg) \
	FogOrdinal10076((DWORD)(dwArg))
#endif

#ifndef SafesockReadStormFile
#define SafesockReadStormFile(dwFile, dwBuffer, dwBytes, dwBytesReadOut, dwOverlapped, dwCallback, dwUnused) \
	FogOrdinal10077((DWORD)(dwFile), (DWORD)(dwBuffer), (DWORD)(dwBytes), (DWORD)(dwBytesReadOut),              \
		(DWORD)(dwOverlapped), (DWORD)(dwCallback), (DWORD)(dwUnused))
#endif

#ifndef SafesockGetStormFileSize
#define SafesockGetStormFileSize(dwFile, dwFileSizeHighOut) \
	FogOrdinal10078((DWORD)(dwFile), (DWORD)(dwFileSizeHighOut))
#endif

#ifndef SafesockSetStormFilePointer
#define SafesockSetStormFilePointer(dwFile, dwDistance, dwDistanceHighOut, dwMethod) \
	FogOrdinal10079((DWORD)(dwFile), (DWORD)(dwDistance), (DWORD)(dwDistanceHighOut), (DWORD)(dwMethod))
#endif

#ifndef SafesockCloseHandle
#define SafesockCloseHandle(hObject) \
	((BOOL)FogOrdinal10082((DWORD)(hObject)))
#endif

#ifndef SafesockReadFile
#define SafesockReadFile(hFile, lpBuffer, dwToRead, lpdwRead, lpOverlapped)                      \
	((BOOL)FogOrdinal10083((DWORD)(hFile), (DWORD)(lpBuffer), (DWORD)(dwToRead), (DWORD)(lpdwRead), \
		(DWORD)(lpOverlapped)))
#endif

#ifndef SafesockWriteFile
#define SafesockWriteFile(hFile, lpBuffer, dwToWrite, lpdwWritten, lpOverlapped)                     \
	((BOOL)FogOrdinal10084((DWORD)(hFile), (DWORD)(lpBuffer), (DWORD)(dwToWrite), (DWORD)(lpdwWritten), \
		(DWORD)(lpOverlapped)))
#endif

#ifndef SafesockSetFilePointer
#define SafesockSetFilePointer(hFile, lDistance, plDistanceHigh, dwMoveMethod) \
	FogOrdinal10085((DWORD)(hFile), (DWORD)(lDistance), (DWORD)(plDistanceHigh), (DWORD)(dwMoveMethod))
#endif

#ifndef SafesockGetSavePath
#define SafesockGetSavePath(pszPath, dwSize) \
	((BOOL)FogOrdinal10086((DWORD)(pszPath), (DWORD)(dwSize)))
#endif

#ifndef MemPoolSystemInit
#define MemPoolSystemInit(pptPoolSystem, pszName, nLargestSize, nMaxPoolBlocks)                   \
	((DWORD(__cdecl *)(void *, const char *, DWORD, DWORD))FogOrdinal10109)((void *)(pptPoolSystem), \
		(pszName), (DWORD)(nLargestSize), (DWORD)(nMaxPoolBlocks))
#endif

#ifndef MemPoolSystemDestroy
#define MemPoolSystemDestroy(ptPoolSystem) \
	FogOrdinal10110((DWORD)(ptPoolSystem))
#endif

#ifndef MemPoolSystemDisable
#define MemPoolSystemDisable(ptPoolSystem, fDisable) \
	FogOrdinal10112((DWORD)(ptPoolSystem), (DWORD)(fDisable))
#endif

#ifndef FogMemNothing
#define FogMemNothing() \
	MemPoolSystemDebug()
#endif



#ifndef FogQServerDisconnectAddress
#define FogQServerDisconnectAddress(ptServer, dwAddress) \
	QSHackListIP((ptServer), (DWORD)(dwAddress))
#endif


#ifndef ErrorManagerPoolAlloc
#define ErrorManagerPoolAlloc(pPool, nSize, pszFile, nLine, nUnused)                        \
	((void *)FogOrdinal10140((DWORD)(pPool), (DWORD)(nSize), (DWORD)(pszFile), (DWORD)(nLine), \
		(DWORD)(nUnused)))
#endif

#ifndef ErrorManagerPoolFree
#define ErrorManagerPoolFree(pPool, pMemory, pszFile, nLine, nUnused)                       \
	((BOOL)FogOrdinal10141((DWORD)(pPool), (DWORD)(pMemory), (DWORD)(pszFile), (DWORD)(nLine), \
		(DWORD)(nUnused)))
#endif

#ifndef FogMemZero
#define FogMemZero() \
	MemPoolSystemGetSize()
#endif

#ifndef FogAsyncDataGetMemoryStatus
#define FogAsyncDataGetMemoryStatus(pdwAvailPhys, pdwTotalPhys, pdwAvailPageFile, pdwTotalPageFile) \
	AsyncDataGetMemoryStatus((pdwAvailPhys), (DWORD)(pdwTotalPhys), (DWORD)(pdwAvailPageFile),        \
		(DWORD)(pdwTotalPageFile))
#endif

#ifndef SafesockCleanupRaw
#define SafesockCleanupRaw FogOrdinal10001
#endif
#ifndef ErrorManagerAssertRaw
#define ErrorManagerAssertRaw FogOrdinal10021
#endif
#ifndef ErrorManagerHaltRaw
#define ErrorManagerHaltRaw FogOrdinal10022
#endif
#ifndef ErrorManagerWarnRaw
#define ErrorManagerWarnRaw FogOrdinal10023
#endif
#ifndef ErrorManagerErrorRaw
#define ErrorManagerErrorRaw FogOrdinal10024
#endif
#ifndef ErrorManagerLogRaw
#define ErrorManagerLogRaw FogOrdinal10026
#endif
#ifndef ErrorManagerAllocRaw
#define ErrorManagerAllocRaw FogOrdinal10033
#endif
#ifndef ErrorManagerFreeRaw
#define ErrorManagerFreeRaw FogOrdinal10034
#endif
#ifndef MemGetTickCountRaw
#define MemGetTickCountRaw FogOrdinal10038
#endif
#ifndef PERFORMANCE_ACCUMULATOR
#define PERFORMANCE_ACCUMULATOR FogOrdinal10039
#endif
#ifndef DataArraysFreeElementRaw
#define DataArraysFreeElementRaw FogOrdinal10044
#endif
#ifndef D2QSSocketCosineRaw
#define D2QSSocketCosineRaw FogOrdinal10061
#endif
#ifndef D2QSSocketSineRaw
#define D2QSSocketSineRaw FogOrdinal10062
#endif
#ifndef AsyncDataLoadRaw
#define AsyncDataLoadRaw FogOrdinal10066
#endif
#ifndef AsyncDataFreeRaw
#define AsyncDataFreeRaw FogOrdinal10072
#endif
#ifndef SafesockOpenStormFileRaw
#define SafesockOpenStormFileRaw FogOrdinal10075
#endif
#ifndef SafesockCloseStormFileRaw
#define SafesockCloseStormFileRaw FogOrdinal10076
#endif
#ifndef SafesockReadStormFileRaw
#define SafesockReadStormFileRaw FogOrdinal10077
#endif
#ifndef SafesockGetStormFileSizeRaw
#define SafesockGetStormFileSizeRaw FogOrdinal10078
#endif
#ifndef SafesockSetStormFilePointerRaw
#define SafesockSetStormFilePointerRaw FogOrdinal10079
#endif
#ifndef SafesockCloseHandleRaw
#define SafesockCloseHandleRaw FogOrdinal10082
#endif
#ifndef SafesockReadFileRaw
#define SafesockReadFileRaw FogOrdinal10083
#endif
#ifndef SafesockWriteFileRaw
#define SafesockWriteFileRaw FogOrdinal10084
#endif
#ifndef SafesockSetFilePointerRaw
#define SafesockSetFilePointerRaw FogOrdinal10085
#endif
#ifndef SafesockGetSavePathRaw
#define SafesockGetSavePathRaw FogOrdinal10086
#endif
#ifndef PERFORMANCE_ACCUMULATOR_INDEX
#define PERFORMANCE_ACCUMULATOR_INDEX FogOrdinal10106
#endif
#ifndef PERFORMANCE_FREQUENCY_TICKS_PER_MICROSEC
#define PERFORMANCE_FREQUENCY_TICKS_PER_MICROSEC FogOrdinal10107
#endif
#ifndef MemPoolSystemInitRaw
#define MemPoolSystemInitRaw FogOrdinal10109
#endif
#ifndef MemPoolSystemDestroyRaw
#define MemPoolSystemDestroyRaw FogOrdinal10110
#endif
#ifndef MemPoolSystemDisableRaw
#define MemPoolSystemDisableRaw FogOrdinal10112
#endif
#ifndef PERFORMANCE_FREQUENCY_TICKS_PER_MILLISEC
#define PERFORMANCE_FREQUENCY_TICKS_PER_MILLISEC FogOrdinal10137
#endif
#ifndef ErrorManagerPoolAllocRaw
#define ErrorManagerPoolAllocRaw FogOrdinal10140
#endif
#ifndef ErrorManagerPoolFreeRaw
#define ErrorManagerPoolFreeRaw FogOrdinal10141
#endif
#ifndef FoggdwBitMasks
#define FoggdwBitMasks gdwBitMasks
#endif
#ifndef QServerValidate
#define QServerValidate FogOrdinal10156
#endif

#endif
