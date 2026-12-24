#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\Fog\\Src\\ErrorManager.cpp"
#include "FogLocal.h"
#include <imagehlp.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <time.h>
#include <eh.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "Storm.h"
#include "FogLocalSafesock.h"
#include "Mem/mem.h"
#include "ErrorManager.h"
#include "D2Macros.h"

#define FogErrorManagerReport	ErrorManagerReport
#define FogErrorManagerLog	ErrorManagerLog

extern const DWORD gdwBitMasks[32];
extern const DWORD gdwInvBitMasks[32];

void __fastcall AsyncDataTimeInit(void);
void __fastcall AsyncDataTimeShutdown(void);
void __fastcall AsyncDataShutdown(void);
void __fastcall MemPerformanceInit(void);
void __fastcall CpuLogInfo(void);
BOOL __fastcall FogStringIsWindowsNT(void);
const char * __fastcall SafesockGetLocalAddress(void);
BOOL __fastcall SafesockCleanup(void);

void __cdecl ErrorManagerReport(int nLevel, const char *pszFile, int nLine, const char *pszFormat, ...);
void __cdecl ErrorManagerLog(const char *pszFormat, ...);
void __cdecl ErrorManagerLogHex(const char *pszLog, const char *pszPrefix, const void *pData, UINT nBytes, BOOL fRelative);
void __cdecl ErrorManagerLogTo(const char *pszLog, const char *pszFormat, ...);
void __cdecl ErrorManagerLogToPart(const char *pszLog, const char *pszFormat, ...);
void __cdecl ErrorManagerLogTextTo(const char *pszLog, const char *pszFormat, ...);
void __fastcall ErrorManagerCloseLogs(void);
void __fastcall LogManagerCloseLogs(void);
void __fastcall LogManagerStart(void);
void __fastcall LogManagerStop(void);
void __fastcall LogManagerSetLogName(const char *pszName);

static const char *sgpszErrorLevels[11] =
{
	"No Error", "Unknown Error", "Out of Memory Error", "File Read Error", "File Write Error",
	"Assertion Failure", "Halt", "Warning", "Missing Dll", "Registry Error", "Deadlock",
};
static char sgszAppName[MAX_PATH] = "Diablo II";
static char sgszLogFile[MAX_PATH] = "D2";
static const char sgszNoReason[] = "<no reason given>";

BOOL gfTimeCriticalSections;
DWORD gcsCriticalSectionTimer;
DWORD gqwCriticalSectionTimer;
ERRORMANAGERSYSINFO gtErrorManagerSysInfo;
static CRITICAL_SECTION sgtLogLock = { 0 };
static CRITICAL_SECTION sgtReportLock;
static void (__cdecl *sgpfnErrorCallback)(void) = 0;
static BOOL sgfInError = 0;
static BOOL sgfIsWindowsNT = 0;
static BOOL sgfInitialized = 0;
HMODULE sghImageHlp = 0;
static LONG sglExceptionDepth = -1;
static char sgszPatchVersion[MAX_PATH];
static CONTEXT sgtReportContext;

BOOL __fastcall ErrorManagerCrashReport(HANDLE hThread, CONTEXT *ptContext);
BOOL __fastcall ErrorManagerStartWatchdog(void);
void __fastcall sDumpStack(HANDLE hThread);
BOOL __fastcall ErrorManagerGetModuleDir(char *pszPath, DWORD dwSize);

LONG WINAPI ErrorManagerExceptionFilter(EXCEPTION_POINTERS *ptException);
static void __cdecl ErrorManagerShutdown(void);
BOOL __fastcall ErrorManagerStopWatchdog(void);
char * __cdecl DataArraysSprintf(char *pszBuffer, const char *pszFormat, ...);

void __fastcall CriticalSectionTimerEnable(BOOL fEnable)
{
}

void __fastcall CriticalSectionTimerDump(void)
{
}

static void __fastcall FogValidateCriticalSection(CRITICAL_SECTION *ptLock, int nLine);

void __fastcall FogEnterCriticalSection(CRITICAL_SECTION *ptLock, int nLine)
{
	FogValidateCriticalSection(ptLock, nLine);
	EnterCriticalSection(ptLock);
}

void __fastcall FogLeaveCriticalSection(CRITICAL_SECTION *ptLock, int nLine)
{
	FogValidateCriticalSection(ptLock, nLine);
	LeaveCriticalSection(ptLock);
}

static void __fastcall FogValidateCriticalSection(CRITICAL_SECTION *ptLock, int nLine)
{
	int nError;

	if (!sgfIsWindowsNT)
		return;
	nError = 1;
	if (!ptLock->DebugInfo)
		goto bad;
	nError = 2;
	if ((DWORD)ptLock->DebugInfo & 3)
		goto bad;
	nError = 3;
	if ((DWORD)ptLock->DebugInfo > 2147483647)
		goto bad;
	nError = 4;
	if (ptLock->LockCount > 10 && ptLock->LockCount != -1)
		goto bad;
	nError = 5;
	if (ptLock->RecursionCount > 10)
		goto bad;
	nError = 8;
	if (ptLock->DebugInfo->CriticalSection != ptLock)
		goto bad;
	nError = 9;
	if (!ptLock->DebugInfo->ProcessLocksList.Flink)
		goto bad;
	nError = 10;
	if ((DWORD)ptLock->DebugInfo->ProcessLocksList.Flink & 3)
		goto bad;
	nError = 11;
	if ((DWORD)ptLock->DebugInfo->ProcessLocksList.Flink > 2147483647)
		goto bad;
	nError = 14;
	if (!ptLock->DebugInfo->ProcessLocksList.Blink)
		goto bad;
	nError = 15;
	if ((DWORD)ptLock->DebugInfo->ProcessLocksList.Blink & 3)
		goto bad;
	nError = 16;
	if ((DWORD)ptLock->DebugInfo->ProcessLocksList.Blink > 2147483647)
		goto bad;
	return;
bad:
	ErrorManagerLogTo("", "FogValidateCriticalSection(%d) - bad critical section err=%d", nLine, nError);
	ErrorManagerLogHex("", "   ", ptLock, sizeof(*ptLock), 0);
	ErrorManagerLogHex("", "   ", ptLock->DebugInfo, 32, 0);
#line 338
	D2ASSERT(!"FogValidateCriticalSection - bad critical section");
}

char *__cdecl DataArraysSprintf(char *pszBuffer, const char *pszFormat, ...)
{
	va_list pArgs;

	va_start(pArgs, pszFormat);
	vsprintf(pszBuffer, pszFormat, pArgs);
	va_end(pArgs);
	return pszBuffer;
}

#undef FogAssert
#define FogAssert(pszExpr, pszFile, nLine)	ErrorManagerAssert((pszExpr), (pszFile), (nLine))

static int __fastcall ErrorManagerOutput(DWORD dwFlags, const char *pszFormat, va_list pArgs)
{
	char szBuffer[4096];
	int nLength;
	int nResult;

	szBuffer[0] = 0;
	if (dwFlags & 4)
	{
		SYSTEMTIME tTime;

		GetLocalTime(&tTime);
		_snprintf(szBuffer, sizeof(szBuffer), "%02d:%02d:%02d.%03d    ", tTime.wHour, tTime.wMinute, tTime.wSecond, tTime.wMilliseconds);
	}
	nLength = strlen(szBuffer);
	nResult = _vsnprintf(szBuffer + nLength, sizeof(szBuffer) - nLength, pszFormat, pArgs);
	szBuffer[sizeof(szBuffer) - 1] = 0;
	if (!(dwFlags & 2))
		OutputDebugStringA(szBuffer);
	if (dwFlags & 1)
		ErrorManagerLogTextTo("LOG", "%s", szBuffer);
	if (dwFlags & 24)
		return GetKeyState(VK_CAPITAL) & 1;
}

int __cdecl ErrorManagerDebugPrint(const char *pszFormat, ...)
{
	va_list pArgs;

	va_start(pArgs, pszFormat);
	return ErrorManagerOutput(0, pszFormat, pArgs);
}

void __cdecl ErrorManagerDebugPrintCaps(const char *pszFormat, ...)
{
	va_list pArgs;

	if (GetKeyState(VK_CAPITAL) & 1)
	{
		va_start(pArgs, pszFormat);
		ErrorManagerOutput(0, pszFormat, pArgs);
	}
}

int __cdecl ErrorManagerDebugPrintFlags(DWORD dwFlags, const char *pszFormat, ...)
{
	va_list pArgs;

	va_start(pArgs, pszFormat);
	return ErrorManagerOutput(dwFlags, pszFormat, pArgs);
}

int __cdecl ErrorManagerDebugLog(const char *pszFormat, ...)
{
	va_list pArgs;

	va_start(pArgs, pszFormat);
	return ErrorManagerOutput(1, pszFormat, pArgs);
}

ERRORMANAGERSYSINFO * __fastcall ErrorManagerGetSysInfo(void)
{
	return gtErrorManagerSysInfo.fValid ? &gtErrorManagerSysInfo : NULL;
}

BOOL __fastcall SafesockCreateDirectories(const char *pszPath);

static __inline void ErrorManagerCreateLogDir(char *pszDir)
{
	pszDir[0] = 0;
	if (ErrorManagerGetModuleDir(pszDir, MAX_PATH))
	{
		SStrAppend(pszDir, "\\", MAX_PATH);
		SafesockCreateDirectories(pszDir);
	}
}

#define GREGORIAN_START	(15 + 31L * (10 + 12L * 1582))

extern __inline long __fastcall ErrorManagerGetDayNumber(int nYear, int nMonth, int nDay)
{
	long nDayNumber;
	int nCentury;
	int nY;
	int nM;

	nY = nYear;
	if (nY == 0)
		return 0;
	if (nY < 0)
		++nY;
	if (nMonth > 2)
		nM = nMonth + 1;
	else
	{
		--nY;
		nM = nMonth + 13;
	}
	nDayNumber = (long)(floor(365.25 * nY) + floor(30.6001 * nM) + nDay + 1720995);
	if (nDay + 31L * (nMonth + 12L * nYear) >= GREGORIAN_START)
	{
		nCentury = (int)(0.01 * nY);
		nDayNumber += 2 - nCentury + (int)(0.25 * nCentury);
	}
	return nDayNumber;
}

void __fastcall ErrorManagerGetDate(long nDayNumber, int *pnYear, int *pnMonth, int *pnDay)
{
	long nA;
	long nAlpha;
	long nB;
	long nC;
	long nD;
	long nE;

	if (nDayNumber >= GREGORIAN_START)
	{
		nAlpha = (long)(((double)(nDayNumber - 1867216) - 0.25) / 36524.25);
		nA = nDayNumber + 1 + nAlpha - (long)(0.25 * nAlpha);
	}
	else
		nA = nDayNumber;
	nB = nA + 1524;
	nC = (long)(6680.0 + ((double)(nB - 2439870) - 122.1) / 365.25);
	nD = (long)(365 * nC + (0.25 * nC));
	nE = (long)((nB - nD) / 30.6001);
	*pnDay = nB - nD - (long)(30.6001 * nE);
	*pnMonth = nE - 1;
	if (*pnMonth > 12)
		*pnMonth -= 12;
	*pnYear = nC - 4715;
	if (*pnMonth > 2)
		--(*pnYear);
	if (*pnYear <= 0)
		--(*pnYear);
}

extern __inline void __fastcall ErrorManagerDeleteOldLogs(const char *pszName)
{
	SYSTEMTIME tTime;
	char szDir[MAX_PATH];
	char szPath[MAX_PATH];
	long nDayNumber;
	int nYear;
	int nMonth;
	int nDay;
	int i;

	GetLocalTime(&tTime);
	ErrorManagerCreateLogDir(szDir);
	nYear = tTime.wYear;
	nMonth = tTime.wMonth;
	nDay = tTime.wDay;
	nDayNumber = ErrorManagerGetDayNumber(nYear, nMonth, nDay);
	nDayNumber -= 5;
	for (i = 0; i < 10; i++)
	{
		ErrorManagerGetDate(nDayNumber, &nYear, &nMonth, &nDay);
		SStrPrintf(szPath, MAX_PATH, "%s%s%02d%02d%02d.txt", szDir, pszName, nYear % 100, nMonth, nDay);
		DeleteFileA(szPath);
		nDayNumber--;
	}
}

void __fastcall ErrorManagerLogHeader(void)
{
	SYSTEMTIME tTime;
	DWORD dwSize;
	char szComputer[64];
	char szDir[MAX_PATH];
	char szSystem[4096];

	FogErrorManagerLog("------------------------------------------------------");
	GetLocalTime(&tTime);
	FogErrorManagerLog("%02d/%02d/%04d  %02d:%02d:%02d", tTime.wDay, tTime.wMonth, tTime.wYear, tTime.wHour, tTime.wMinute, tTime.wSecond);
	switch (gtErrorManagerSysInfo.dwOsType)
	{
	case 1:
		strcpy(szSystem, "Windows 95");
		break;
	case 2:
		strcpy(szSystem, "Windows 98");
		break;
	case 3:
		strcpy(szSystem, "Windows NT");
		break;
	case 4:
		strcpy(szSystem, "Windows 2000");
		break;
	case 5:
		strcpy(szSystem, "MacOS");
		break;
	}
	FogErrorManagerLog("%s running under %s (Version %.3f)", sgszAppName, szSystem, (double)gtErrorManagerSysInfo.flVersion);
	CpuLogInfo();
	FogErrorManagerLog("Total Physical Memory: %.2fMB", gtErrorManagerSysInfo.dwTotalPhysMemory / 1048576.0f);
	if (ErrorManagerGetModuleDir(szDir, sizeof(szDir)))
		FogErrorManagerLog("Application Path: %s", szDir);
	FogErrorManagerLog("Local IP: %s", SafesockGetLocalAddress());
	dwSize = sizeof(szComputer);
	if (!GetComputerNameA(szComputer, &dwSize))
		szComputer[0] = 0;
	FogErrorManagerLog("Computer name: %s", szComputer);
	FogErrorManagerLog("------------------------------------------------------");
	FogErrorManagerLog("");
}

void __fastcall ErrorManagerSetLogName(const char *pszName)
{
	LogManagerSetLogName(pszName);
}

static __inline void ErrorManagerSetCallback(void (__cdecl *pfnCallback)(void))
{
	sgpfnErrorCallback = pfnCallback;
}

void __fastcall ErrorManagerInit(const char *pszAppName, void (__cdecl *pfnCallback)(void), const char *pszVersion, BOOL fLogHeader)
{
	DWORD dwTrace;
	int i;

	dwTrace = 0;
	SStrCopy(sgszAppName, pszAppName, MAX_PATH);
	if (pszVersion)
		SStrCopy(sgszPatchVersion, pszVersion, MAX_PATH);
	if (sgfInitialized)
	{
		if (fLogHeader)
			ErrorManagerLogHeader();
		return;
	}
	sgfIsWindowsNT = FogStringIsWindowsNT();
	InitializeCriticalSection(&sgtLogLock);
	InitializeCriticalSection(&sgtReportLock);
	sgfInitialized = TRUE;
	AsyncDataTimeInit();
	SRegLoadValue("Diablo II", "TraceUnfreedMemory", 0, &dwTrace);
	gdwTraceUnfreedMemory = dwTrace;
	MemPoolSystemInit(NULL, "Global Pool System", 262144, 32768);
	SetUnhandledExceptionFilter(ErrorManagerExceptionFilter);
	MemPerformanceInit();
	for (i = 0; i < 32; i++)
	{
#line 910
		D2ASSERT(gdwBitMasks[i] == (DWORD)(1 << i));
#line 911
		D2ASSERT(gdwInvBitMasks[i] == ~(DWORD)(1 << i));
	}
	{
		OSVERSIONINFOA tVersion;
		MEMORYSTATUS tMemory;
		float flVersion;

		tVersion.dwOSVersionInfoSize = sizeof(tVersion);
		if (GetVersionExA(&tVersion))
		{
			flVersion = (float)tVersion.dwMinorVersion;
			while (flVersion > 1.0f)
				flVersion *= 0.1f;
			flVersion *= 0.01f;
			gtErrorManagerSysInfo.flVersion = flVersion + (float)tVersion.dwMajorVersion;
			switch (tVersion.dwPlatformId)
			{
			case VER_PLATFORM_WIN32_NT:
				gtErrorManagerSysInfo.dwOsType = 3;
				if (tVersion.dwMajorVersion == 5)
					gtErrorManagerSysInfo.dwOsType = 4;
				break;
			case VER_PLATFORM_WIN32_WINDOWS:
				gtErrorManagerSysInfo.dwOsType = 1;
				if (tVersion.dwMinorVersion > 0)
					gtErrorManagerSysInfo.dwOsType = 2;
				break;
			default:
				gtErrorManagerSysInfo.dwOsType = 0;
			}
		}
		GlobalMemoryStatus(&tMemory);
		gtErrorManagerSysInfo.dwTotalPhysMemory = tMemory.dwTotalPhys;
		GetSystemInfo(&gtErrorManagerSysInfo.tSystemInfo);
		gtErrorManagerSysInfo.fValid = TRUE;
	}
	LogManagerStart();
	if (fLogHeader)
		ErrorManagerLogHeader();
	atexit(ErrorManagerShutdown);
	ErrorManagerSetCallback(pfnCallback);
	ErrorManagerStartWatchdog();
}

void __fastcall ErrorManagerSetExceptionFilter(void)
{
	SetUnhandledExceptionFilter(ErrorManagerExceptionFilter);
}

static void __cdecl ErrorManagerShutdown(void)
{
	if (sgfInitialized)
	{
		AsyncDataShutdown();
		MemPoolSystemDestroy(NULL);
		sgpfnErrorCallback = NULL;
		ErrorManagerStopWatchdog();
		LogManagerCloseLogs();
		AsyncDataTimeShutdown();
		LogManagerStop();
		sgfInitialized = FALSE;
		DeleteCriticalSection(&sgtLogLock);
		DeleteCriticalSection(&sgtReportLock);
	}
}

extern __inline void __fastcall ErrorManagerDumpBytes(const BYTE *pbStack, const BYTE *pbCode)
{
	ErrorManagerLogTo("", "Stack bytes:");
	ErrorManagerLogHex("", "", pbStack, 4096, 0);
	ErrorManagerLogTo("", "Code bytes:");
	ErrorManagerLogHex("", "", pbCode, 32, 0);
	ErrorManagerCloseLogs();
}

void __fastcall ErrorManagerLogCrashHeader(void *pContext, void (__fastcall *pfnWrite)(void *pContext, const char *pszLine))
{
	SYSTEMTIME tTime;
	DWORD dwUserSize;
	DWORD dwComputerSize;
	char szUser[64];
	char szComputer[64];
	char szLine[512];
	char szProgram[MAX_PATH];

	GetLocalTime(&tTime);
	dwUserSize = sizeof(szUser);
	if (!GetUserNameA(szUser, &dwUserSize))
		szUser[0] = 0;
	dwComputerSize = sizeof(szComputer);
	if (!GetComputerNameA(szComputer, &dwComputerSize))
		szComputer[0] = 0;
	if (sgszPatchVersion[0])
		SStrPrintf(szProgram, MAX_PATH, "%s %s", sgszAppName, sgszPatchVersion);
	else
		SStrCopy(szProgram, sgszAppName, MAX_PATH);
	SStrPrintf(szLine, sizeof(szLine), "");
	pfnWrite(pContext, szLine);
	SStrPrintf(szLine, sizeof(szLine), "");
	pfnWrite(pContext, szLine);
	SStrPrintf(szLine, sizeof(szLine), "------------------------------------------------------");
	pfnWrite(pContext, szLine);
	SStrPrintf(szLine, sizeof(szLine), "PROGRAM:       %s", szProgram);
	pfnWrite(pContext, szLine);
	SStrPrintf(szLine, sizeof(szLine), "COMPUTER NAME: %s", szComputer);
	pfnWrite(pContext, szLine);
	SStrPrintf(szLine, sizeof(szLine), "USER NAME:     %s", szUser);
	pfnWrite(pContext, szLine);
	SStrPrintf(szLine, sizeof(szLine), "TIME:          %02u/%02u/%02u %02u:%02u:%02u.%3d", tTime.wMonth, tTime.wDay, tTime.wYear % 100, tTime.wHour, tTime.wMinute, tTime.wSecond, tTime.wMilliseconds);
	pfnWrite(pContext, szLine);
	SStrPrintf(szLine, sizeof(szLine), "");
	pfnWrite(pContext, szLine);
}

void __fastcall ErrorManagerWriteLine(void *pContext, const char *pszLine)
{
	ErrorManagerLogTo("", pszLine);
}

static const char sgszUnknownModule[] = "*unknown*";

static __inline void ErrorManagerGetLogicalAddress(void *pAddress, char *pszModule, DWORD dwSize, DWORD *pdwSection, DWORD *pdwOffset)
{
	MEMORY_BASIC_INFORMATION tInfo;
	HMODULE hModule;
	IMAGE_NT_HEADERS *ptNt;
	IMAGE_SECTION_HEADER *ptSection;
	DWORD dwRva;
	DWORD dwStart;
	DWORD dwEnd;
	UINT i;

	SStrCopy(pszModule, sgszUnknownModule, dwSize);
	*pdwSection = 0;
	*pdwOffset = 0;
	if (!VirtualQuery(pAddress, &tInfo, sizeof(tInfo)))
		return;
	hModule = (HMODULE)tInfo.AllocationBase;
	if (!hModule)
		hModule = GetModuleHandleA(NULL);
	if (!GetModuleFileNameA(hModule, pszModule, dwSize))
	{
		SStrCopy(pszModule, sgszUnknownModule, dwSize);
		return;
	}
	if (!hModule || ((IMAGE_DOS_HEADER *)hModule)->e_magic != IMAGE_DOS_SIGNATURE || !((IMAGE_DOS_HEADER *)hModule)->e_lfanew)
		return;
	ptNt = (IMAGE_NT_HEADERS *)((BYTE *)hModule + ((IMAGE_DOS_HEADER *)hModule)->e_lfanew);
	if (ptNt->Signature != IMAGE_NT_SIGNATURE)
		return;
	dwRva = (DWORD)pAddress - (DWORD)hModule;
	ptSection = IMAGE_FIRST_SECTION(ptNt);
	for (i = 0; i < ptNt->FileHeader.NumberOfSections; i++, ptSection++)
	{
		dwStart = ptSection->VirtualAddress;
		dwEnd = dwStart + max(ptSection->SizeOfRawData, ptSection->Misc.VirtualSize);
		if (dwRva >= dwStart && dwRva <= dwEnd)
		{
			*pdwSection = i + 1;
			*pdwOffset = dwRva - dwStart;
			return;
		}
	}
}

static __inline void ErrorManagerLogFaultAddress(EXCEPTION_RECORD *ptRecord)
{
	char szModule[MAX_PATH];
	DWORD dwSection;
	DWORD dwOffset;

	ErrorManagerGetLogicalAddress(ptRecord->ExceptionAddress, szModule, sizeof(szModule), &dwSection, &dwOffset);
	ErrorManagerLogTo("", "Fault address:  %08X %02X:%08X %s", ptRecord->ExceptionAddress, dwSection, dwOffset, szModule);
}

static __inline void ErrorManagerDumpThread(EXCEPTION_POINTERS *ptException)
{
	HANDLE hThread;

	DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &hThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
	ErrorManagerCrashReport(hThread, ptException->ContextRecord);
	CloseHandle(hThread);
}

static __inline void ErrorManagerGetExceptionName(DWORD dwCode, char *pszBuffer)
{
	const char *pszName;
	BOOL fCopy;

	char szUnknown[18] = "Unknown Exception";
	pszName = szUnknown;
	fCopy = TRUE;
	switch (dwCode)
	{
	case EXCEPTION_DATATYPE_MISALIGNMENT:	pszName = "DATATYPE_MISALIGNMENT";	break;
	case EXCEPTION_GUARD_PAGE:				pszName = "GUARD_PAGE";				break;
	case EXCEPTION_BREAKPOINT:				pszName = "BREAKPOINT";				break;
	case EXCEPTION_SINGLE_STEP:				pszName = "SINGLE_STEP";			break;
	case EXCEPTION_ACCESS_VIOLATION:		pszName = "ACCESS_VIOLATION";		break;
	case EXCEPTION_IN_PAGE_ERROR:			pszName = "IN_PAGE_ERROR";			break;
	case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:	pszName = "ARRAY_BOUNDS_EXCEEDED";	break;
	case EXCEPTION_ILLEGAL_INSTRUCTION:		pszName = "ILLEGAL_INSTRUCTION";	break;
	case EXCEPTION_NONCONTINUABLE_EXCEPTION:	pszName = "NONCONTINUABLE_EXCEPTION";	break;
	case EXCEPTION_INVALID_DISPOSITION:		pszName = "INVALID_DISPOSITION";	break;
	case EXCEPTION_INVALID_HANDLE:			pszName = "INVALID_HANDLE";			break;
	case EXCEPTION_FLT_DENORMAL_OPERAND:	pszName = "FLT_DENORMAL_OPERAND";	break;
	case EXCEPTION_FLT_DIVIDE_BY_ZERO:		pszName = "FLT_DIVIDE_BY_ZERO";		break;
	case EXCEPTION_FLT_INEXACT_RESULT:		pszName = "FLT_INEXACT_RESULT";		break;
	case EXCEPTION_FLT_INVALID_OPERATION:	pszName = "FLT_INVALID_OPERATION";	break;
	case EXCEPTION_FLT_OVERFLOW:			pszName = "FLT_OVERFLOW";			break;
	case EXCEPTION_FLT_STACK_CHECK:			pszName = "FLT_STACK_CHECK";		break;
	case EXCEPTION_FLT_UNDERFLOW:			pszName = "FLT_UNDERFLOW";			break;
	case EXCEPTION_INT_DIVIDE_BY_ZERO:		pszName = "INT_DIVIDE_BY_ZERO";		break;
	case EXCEPTION_INT_OVERFLOW:			pszName = "INT_OVERFLOW";			break;
	case EXCEPTION_PRIV_INSTRUCTION:		pszName = "PRIV_INSTRUCTION";		break;
	case EXCEPTION_STACK_OVERFLOW:			pszName = "STACK_OVERFLOW";			break;
	default:
		if (FormatMessageA(FORMAT_MESSAGE_FROM_HMODULE | FORMAT_MESSAGE_IGNORE_INSERTS, GetModuleHandleA("NTDLL.DLL"), dwCode, 0, pszBuffer, 256, NULL))
			fCopy = FALSE;
		break;
	}
	if (fCopy)
		strncpy(pszBuffer, pszName, 256);
}

LONG WINAPI ErrorManagerExceptionFilter(EXCEPTION_POINTERS *ptException)
{
	char szName[256];
	char szTitle[256];
	char szMessage[4096];
	char szModule[MAX_PATH];
	DWORD dwSection;
	DWORD dwOffset;
	EXCEPTION_RECORD *ptRecord;
	CONTEXT *ptContext;
	DWORD dwCode;

	if (!InterlockedIncrement(&sglExceptionDepth))
	{
		sgfInError = TRUE;
		ErrorManagerLogCrashHeader(NULL, ErrorManagerWriteLine);
		ptRecord = ptException->ExceptionRecord;
		dwCode = ptRecord->ExceptionCode;
		ErrorManagerGetExceptionName(dwCode, szName);
		ErrorManagerLogTo("", "***** UNHANDLED EXCEPTION: %s (%08x)", szName, ptRecord->ExceptionCode);
		ErrorManagerGetLogicalAddress(ptRecord->ExceptionAddress, szModule, sizeof(szModule), &dwSection, &dwOffset);
		ErrorManagerLogTo("", "Fault address:  %08X %02X:%08X %s", ptRecord->ExceptionAddress, dwSection, dwOffset, szModule);
		ptContext = ptException->ContextRecord;
		ErrorManagerLogTo("", "eax:%08x ebx:%08x ecx:%08x edx:%08x esi:%08x", ptContext->Eax, ptContext->Ebx, ptContext->Ecx, ptContext->Edx, ptContext->Esi);
		ErrorManagerLogTo("", "edi:%08x ebp:%08x esp:%08x eip:%08x flg:%08x", ptContext->Edi, ptContext->Ebp, ptContext->Esp, ptContext->Eip, ptContext->EFlags);
		ErrorManagerLogTo("", "cs:%04x ds:%04x es:%04x ss:%04x fs:%04x gs:%04x", ptContext->SegCs, ptContext->SegDs, ptContext->SegEs, ptContext->SegSs, ptContext->SegFs, ptContext->SegGs);
		ErrorManagerDumpBytes((const BYTE *)(INT_PTR)ptContext->Esp, (const BYTE *)(INT_PTR)ptContext->Eip);
		ErrorManagerDumpThread(ptException);
		if (sgpfnErrorCallback)
			sgpfnErrorCallback();
		SStrPrintf(szTitle, sizeof(szTitle), "%s Exception", sgszAppName);
		SStrPrintf(szMessage, sizeof(szMessage), "UNHANDLED EXCEPTION:\n%s (%08x)", szName, ptRecord->ExceptionCode);
		MessageBoxA(NULL, szMessage, szTitle, MB_ICONEXCLAMATION);
	}
	InterlockedDecrement(&sglExceptionDepth);
	return EXCEPTION_EXECUTE_HANDLER;
}

void __fastcall QServerNoteThread(DWORD dwThreadId, HANDLE hThread)
{
}

void __fastcall QServerEndThread(DWORD dwThreadId)
{
}

extern __inline void __cdecl ErrorManagerAssert(const char *pszExpression, const char *pszFile, int nLine)
{
	SafesockCleanup();
	FogErrorManagerReport(5, pszFile, nLine, pszExpression);
	ErrorManagerCloseLogs();
}

void __cdecl ErrorManagerHalt(const char *pszMessage, const char *pszFile, int nLine)
{
	SafesockCleanup();
	FogErrorManagerReport(6, pszFile, nLine, pszMessage);
	ErrorManagerCloseLogs();
}

void __cdecl ErrorManagerWarn(const char *pszMessage, const char *pszFile, int nLine)
{
	SafesockCleanup();
	FogErrorManagerReport(7, pszFile, nLine, pszMessage);
	ErrorManagerCloseLogs();
}

void __cdecl ErrorManagerReportDeadlock(HANDLE hThread, int nTicks)
{
	SafesockCleanup();
#line 1642
	FogErrorManagerReport(10, (const char *)hThread, __LINE__, "Deadlocked in thread %X for %d ticks", hThread, nTicks);
	ErrorManagerCloseLogs();
}

void __cdecl ErrorManagerError(int nLevel, const char *pszMessage, const char *pszFile, int nLine)
{
	SafesockCleanup();
	FogErrorManagerReport(nLevel, pszFile, nLine, pszMessage);
	ErrorManagerCloseLogs();
}

BOOL __fastcall ErrorManagerCheckInError(const char *pszFile, int nLine, const char *pszFormat)
{
	if (sgfInError)
	{
		ErrorManagerLogTo("", "\n***** ENCOUNTERED ERROR DURING ERROR HANDLING!!!\n%s,%d\n%s\n*****", pszFile, nLine, pszFormat);
		return TRUE;
	}
	return FALSE;
}

void __fastcall ErrorManagerShowReport(int nLevel, const char *pszFile, int nLine, const char *szFormat, va_list pArgs)
{
	char szTitle[256];
	char szText[4096];
	char szDisplay[4096];
	char szBox[4096];

	ErrorManagerLogCrashHeader(NULL, ErrorManagerWriteLine);
	if (pszFile)
	{
		SStrPrintf(szText, sizeof(szText), "--------  FILE: %s    LINE: %d  --------\n\n", pszFile, nLine);
		ErrorManagerLogToPart("", "%s", szText);
	}
#line 1728
	D2ASSERT(szFormat != NULL);
	_vsnprintf(szText, sizeof(szText), szFormat, pArgs);
	szText[sizeof(szText) - 1] = 0;
	if (pszFile)
		SStrPrintf(szDisplay, sizeof(szDisplay), "%s\nLocation : %s, line #%d\nExpression : %s", sgpszErrorLevels[nLevel], pszFile, nLine, szText);
	else
		strcpy(szDisplay, szText);
	SStrPrintf(szTitle, sizeof(szTitle), "%s Error", sgszAppName);
	strcpy(szBox, szDisplay);
	strcat(szDisplay, "\n");
	ErrorManagerLogTextTo("", "%s", szDisplay);
	ErrorManagerCloseLogs();
	MessageBoxA(NULL, szBox, szTitle, MB_ICONEXCLAMATION);
}

void __cdecl ErrorManagerReport(int nLevel, const char *pszFile, int nLine, const char *pszFormat, ...)
{
	HANDLE hThread;
	DWORD dwEip;
	DWORD dwEsp;
	DWORD dwEbp;
	va_list pArgs;

	hThread = NULL;
	if (nLevel == 10)
	{
		hThread = (HANDLE)pszFile;
		pszFile = D2_THIS_FILE;
	}
	if (ErrorManagerCheckInError(pszFile, nLine, pszFormat))
		return;
	sgfInError = TRUE;
	if (!pszFormat)
		pszFormat = sgszNoReason;
	va_start(pArgs, pszFormat);
	ErrorManagerShowReport(nLevel, pszFile, nLine, pszFormat, pArgs);
	memset(&sgtReportContext, 0, sizeof(sgtReportContext));
	sgtReportContext.ContextFlags = CONTEXT_FULL;
	if (hThread)
		GetThreadContext(hThread, &sgtReportContext);
	else
	{
		__asm
		{
			call here
here:
			pop dwEip
			push esp
			pop dwEsp
			push ebp
			pop dwEbp
		}
		sgtReportContext.Eip = dwEip;
		sgtReportContext.Esp = dwEsp;
		sgtReportContext.Ebp = dwEbp;
		hThread = GetCurrentThread();
	}
	if (nLevel == 5 || nLevel == 6 || nLevel == 7 || nLevel == 10 || nLevel == 2)
	{
		ErrorManagerDumpBytes((const BYTE *)sgtReportContext.Esp, (const BYTE *)sgtReportContext.Eip);
		ErrorManagerCrashReport(hThread, &sgtReportContext);
	}
	if (sgpfnErrorCallback)
		sgpfnErrorCallback();
	ErrorManagerLogTextTo("", "%s", "---finished error callback---\n");
	ErrorManagerCloseLogs();
	if (nLevel != 5 && nLevel != 6 && nLevel != 2)
		sgfInError = FALSE;
}

BOOL __fastcall ErrorManagerIsInError(void)
{
	return sgfInError;
}
