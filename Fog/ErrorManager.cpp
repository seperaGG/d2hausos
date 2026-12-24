#define D2_THIS_FILE "C:\\D2\\Source\\Fog\\Src\\ErrorManager.cpp"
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

void __cdecl ErrorManagerReport(int nLevel, const char *pszFile, int nLine, const char *pszFormat, ...);
void __cdecl ErrorManagerLog(const char *pszFormat, ...);
void __fastcall ErrorManagerRotateLogs(void);
void __cdecl ErrorManagerLogHex(const char *pszLog, const char *pszPrefix, const void *pData, UINT nBytes);

static const char *sgpszErrorLevels[10] =
{
	"No Error", "Unknown Error", "Out of Memory Error", "File Read Error", "File Write Error",
	"Assertion Failure", "Halt", "Warning", "Missing Dll", "Registry Error",
};
static char sgszAppName[MAX_PATH] = "Diablo II";
static char sgszLogFile[MAX_PATH] = "D2";

BOOL gfTimeCriticalSections;
DWORD gcsCriticalSectionTimer;
DWORD gqwCriticalSectionTimer;
ERRORMANAGERSYSINFO gtErrorManagerSysInfo;
static CRITICAL_SECTION sgtLogLock = { 0 };
static CRITICAL_SECTION sgtReportLock;
static void (__cdecl *sgpfnErrorCallback)(void) = 0;
HMODULE sghImageHlp = 0;
static BOOL sgfInError = 0;
static BOOL sgfIsWindowsNT = 0;
static BOOL sgfInitialized = 0;
static DWORD sgdwLogRotateTick = 0;
static LONG sglExceptionDepth = -1;
static char sgszPatchVersion[MAX_PATH];
static FILE *sgpLogFile[10];
static char sgszLogNames[10][256];
static DWORD sgdwLogCreateTick[10];
static DWORD sgdwLogUsed[10];
static char sgszReportBuffer[4096];
static char sgszDisplayText[4096];

BOOL __fastcall ErrorManagerCrashReport(HANDLE hThread, CONTEXT *ptContext);
BOOL __fastcall ErrorManagerStartWatchdog(void);
void __fastcall sDumpStack(HANDLE hThread);
BOOL __fastcall ErrorManagerGetModuleDir(char *pszPath, DWORD dwSize);

LONG WINAPI ErrorManagerExceptionFilter(EXCEPTION_POINTERS *ptException);
static void __cdecl ErrorManagerShutdown(void);
void __fastcall ErrorManagerDumpBytes(const BYTE *pbStack, const BYTE *pbCode);
__inline void __fastcall ErrorManagerCloseLogs(void);
static __inline void __fastcall ErrorManagerLogWrite(const char *pszLog, const char *pszText, BOOL fTimestamp);
char * __cdecl DataArraysSprintf(char *pszBuffer, const char *pszFormat, ...);
void __fastcall ErrorManagerFormat(char *pszBuffer, int nSize, const char *pszFormat, va_list pArgs);

void __fastcall CriticalSectionTimerEnable(BOOL fEnable)
{
}

char *__cdecl DataArraysSprintf(char *pszBuffer, const char *pszFormat, ...)
{
	va_list pArgs;

	va_start(pArgs, pszFormat);
	vsprintf(pszBuffer, pszFormat, pArgs);
	va_end(pArgs);
	return pszBuffer;
}

extern __inline void __fastcall ErrorManagerFormat(char *pszBuffer, int nSize, const char *pszFormat, va_list pArgs)
{
	_vsnprintf(pszBuffer, nSize, pszFormat, pArgs);
	pszBuffer[nSize - 1] = 0;
}

#undef FogAssert
#define FogAssert(pszExpr, pszFile, nLine)	ErrorManagerAssert((pszExpr), (pszFile), (nLine))

char * __fastcall ErrorManagerEscapeString(char *destbuf, const char *src, int destsize, char bCQuote)
{
	char *dst;
	const char *srcp;
	int bytesleft;
	char c;

	srcp = src;
	dst = destbuf;
#line 405
	D2ASSERT(destbuf != NULL);
	if (!src)
	{
		SStrPrintf(destbuf, destsize, "<NULL>");
		return destbuf;
	}
	bytesleft = destsize - 1;
	if (!destsize)
		return destbuf;
	if (bCQuote && bytesleft > 0)
	{
		*dst++ = bCQuote;
		bytesleft--;
	}
	while (bytesleft > 0 && *srcp)
	{
		c = *srcp++;
		bytesleft--;
		if (c >= ' ')
		{
			*dst++ = c;
			continue;
		}
		*dst++ = '\\';
		if (!bytesleft)
			break;
		bytesleft--;
		if (c == '\r')
			*dst++ = 'r';
		else if (c == '\n')
			*dst++ = 'n';
		else if (c == '\t')
			*dst++ = 't';
		else
		{
			if (bytesleft < 2)
				break;
			*dst++ = 'x';
			*dst++ = (char)(((c >> 4) & 15) < 10 ? ((c >> 4) & 15) + '0' : ((c >> 4) & 15) + 'A' - 10);
			*dst++ = (char)((c & 15) < 10 ? (c & 15) + '0' : (c & 15) + 'A' - 10);
			bytesleft -= 2;
		}
	}
	if (bCQuote && bytesleft > 0)
	{
		*dst++ = bCQuote;
		bytesleft--;
	}
	*dst++ = 0;
#line 469
	D2ASSERT(bytesleft >= 0);
#line 470
	D2ASSERT(dst - destbuf <= (int) destsize);
	return destbuf;
}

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
		ErrorManagerLogWrite("LOG", szBuffer, FALSE);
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

void __fastcall CriticalSectionTimerDump(void)
{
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
	char szDir[MAX_PATH];
	char szSystem[4096];

	FogErrorManagerLog("------------------------------------------------------");
	GetLocalTime(&tTime);
	FogErrorManagerLog("%02d/%02d/%04d  %02d:%02d:%02d\n", tTime.wDay, tTime.wMonth, tTime.wYear, tTime.wHour, tTime.wMinute, tTime.wSecond);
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
	FogErrorManagerLog("%s running under %s (Version %.3f)\n", sgszAppName, szSystem, (double)gtErrorManagerSysInfo.flVersion);
	CpuLogInfo();
	FogErrorManagerLog("Total Physical Memory: %.2fMB\n", gtErrorManagerSysInfo.dwTotalPhysMemory / 1048576.0f);
	if (ErrorManagerGetModuleDir(szDir, sizeof(szDir)))
		FogErrorManagerLog("Application Path: %s\n", szDir);
	FogErrorManagerLog("Local IP: %s\n", SafesockGetLocalAddress());
	FogErrorManagerLog("------------------------------------------------------\n\n");
}

extern __inline void __fastcall ErrorManagerSetLogName(const char *pszName)
{
	SYSTEMTIME tTime;
	char szDir[MAX_PATH];

	ErrorManagerCloseLogs();
	GetLocalTime(&tTime);
	ErrorManagerCreateLogDir(szDir);
	SStrPrintf(sgszLogFile, MAX_PATH, "%s\\%s", szDir, pszName);
	ErrorManagerDeleteOldLogs(pszName);
	ErrorManagerLogHeader();
}

static __inline void ErrorManagerSetCallback(void (__cdecl *pfnCallback)(void))
{
	sgpfnErrorCallback = pfnCallback;
}

void __fastcall ErrorManagerInit(const char *pszAppName, void (__cdecl *pfnCallback)(void), const char *pszVersion)
{
	DWORD dwTrace;
	int i;

	dwTrace = 0;
	SStrCopy(sgszAppName, pszAppName, MAX_PATH);
	if (pszVersion)
		SStrCopy(sgszPatchVersion, pszVersion, MAX_PATH);
	if (sgfInitialized)
		return;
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
#line 943
		D2ASSERT(gdwBitMasks[i] == (DWORD)(1 << i));
#line 944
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
	ErrorManagerSetLogName("D2");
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
		if (sghImageHlp)
		{
			FreeLibrary(sghImageHlp);
			sghImageHlp = NULL;
		}
		ErrorManagerCloseLogs();
		AsyncDataTimeShutdown();
		sgfInitialized = FALSE;
		DeleteCriticalSection(&sgtLogLock);
		DeleteCriticalSection(&sgtReportLock);
	}
}

extern __inline void __fastcall ErrorManagerDumpBytes(const BYTE *pbStack, const BYTE *pbCode)
{
	FogErrorManagerLog("Stack bytes:");
	ErrorManagerLogHex("", "", pbStack, 16384);
	FogErrorManagerLog("Code bytes:");
	ErrorManagerLogHex("", "", pbCode, 32);
	ErrorManagerCloseLogs();
}

void __fastcall ErrorManagerLogCrashHeader(void)
{
	SYSTEMTIME tTime;
	DWORD dwUserSize;
	DWORD dwComputerSize;
	char szUser[64];
	char szComputer[64];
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
	FogErrorManagerLog("");
	FogErrorManagerLog("------------------------------------------------------");
	FogErrorManagerLog("PROGRAM:       %s", szProgram);
	FogErrorManagerLog("COMPUTER NAME: %s", szComputer);
	FogErrorManagerLog("USER NAME:\t   %s", szUser);
	FogErrorManagerLog("TIME:          %02u/%02u/%02u %02u:%02u:%02u.%3d", tTime.wMonth, tTime.wDay, tTime.wYear % 100, tTime.wHour, tTime.wMinute, tTime.wSecond, tTime.wMilliseconds);
	FogErrorManagerLog("");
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
	FogErrorManagerLog("Fault address:  %08X %02X:%08X %s", ptRecord->ExceptionAddress, dwSection, dwOffset, szModule);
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
		ErrorManagerLogCrashHeader();
		ptRecord = ptException->ExceptionRecord;
		dwCode = ptRecord->ExceptionCode;
		ErrorManagerGetExceptionName(dwCode, szName);
		FogErrorManagerLog("***** UNHANDLED EXCEPTION: %s (%08x)", szName, ptRecord->ExceptionCode);
		ErrorManagerGetLogicalAddress(ptRecord->ExceptionAddress, szModule, sizeof(szModule), &dwSection, &dwOffset);
		FogErrorManagerLog("Fault address:  %08X %02X:%08X %s", ptRecord->ExceptionAddress, dwSection, dwOffset, szModule);
		ptContext = ptException->ContextRecord;
		FogErrorManagerLog("eax:%08x ebx:%08x ecx:%08x edx:%08x esi:%08x", ptContext->Eax, ptContext->Ebx, ptContext->Ecx, ptContext->Edx, ptContext->Esi);
		FogErrorManagerLog("edi:%08x ebp:%08x esp:%08x eip:%08x flg:%08x", ptContext->Edi, ptContext->Ebp, ptContext->Esp, ptContext->Eip, ptContext->EFlags);
		FogErrorManagerLog("cs:%04x ds:%04x es:%04x ss:%04x fs:%04x gs:%04x", ptContext->SegCs, ptContext->SegDs, ptContext->SegEs, ptContext->SegSs, ptContext->SegFs, ptContext->SegGs);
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

void __fastcall FogGammaNothing1(void)
{
}

extern __inline void __cdecl ErrorManagerAssert(const char *pszExpression, const char *pszFile, int nLine)
{
	FogErrorManagerReport(5, pszFile, nLine, pszExpression ? pszExpression : "<no reason given>");
	sDumpStack(NULL);
	ErrorManagerCloseLogs();
}

void __cdecl ErrorManagerHalt(const char *pszMessage, const char *pszFile, int nLine)
{
	FogErrorManagerReport(6, pszFile, nLine, pszMessage);
	sDumpStack(NULL);
	ErrorManagerCloseLogs();
}

void __cdecl ErrorManagerWarn(const char *pszMessage, const char *pszFile, int nLine)
{
	if (pszMessage)
	{
		FogErrorManagerReport(7, pszFile, nLine, pszMessage);
		ErrorManagerCloseLogs();
	}
}

void __cdecl ErrorManagerError(int nLevel, const char *pszMessage, const char *pszFile, int nLine)
{
	FogErrorManagerReport(nLevel, pszFile, nLine, pszMessage);
	sDumpStack(NULL);
	ErrorManagerCloseLogs();
}

void __cdecl ErrorManagerReport(int nLevel, const char *pszFile, int nLine, const char *pszFormat, ...)
{
	char szBox[4096];
	char szTitle[256];
	const BYTE *pbCode;
	const BYTE *pbStack;
	va_list pArgs;
	BOOL fFatal;

	if (sgfInError)
	{
		ErrorManagerLogWrite("", "***** ENCOUNTERED ERROR DURING ERROR HANDLING!!!\n", FALSE);
		if (pszFile)
		{
			ErrorManagerLogWrite("", pszFile, FALSE);
			ErrorManagerLogWrite("", "\n", FALSE);
		}
		if (pszFormat)
		{
			ErrorManagerLogWrite("", pszFormat, FALSE);
			ErrorManagerLogWrite("", "\n", FALSE);
		}
		return;
	}
	sgfInError = TRUE;
	fFatal = nLevel == 5 || nLevel == 6 || nLevel == 2;
	if (pszFile)
	{
		SStrPrintf(sgszReportBuffer, sizeof(sgszReportBuffer), "--------  FILE: %s    LINE: %d  --------\n\n", pszFile, nLine);
		ErrorManagerLogWrite("", sgszReportBuffer, TRUE);
	}
	if (pszFormat)
	{
		va_start(pArgs, pszFormat);
		_vsnprintf(sgszReportBuffer, sizeof(sgszReportBuffer), pszFormat, pArgs);
		va_end(pArgs);
		sgszReportBuffer[sizeof(sgszReportBuffer) - 1] = 0;
		if (pszFile)
			SStrPrintf(sgszDisplayText, sizeof(sgszDisplayText), "%s\nLocation : %s, line #%d\nExpression : %s", sgpszErrorLevels[nLevel], pszFile, nLine, sgszReportBuffer);
		else
			strcpy(sgszDisplayText, sgszReportBuffer);
	}
	else
		SStrPrintf(sgszDisplayText, sizeof(sgszDisplayText), "%s\nLocation : %s, line #%d", sgpszErrorLevels[nLevel], pszFile, nLine);
	SStrPrintf(szTitle, sizeof(szTitle), "%s Error", sgszAppName);
	strcpy(szBox, sgszDisplayText);
	strcat(sgszDisplayText, "\n");
	ErrorManagerLogWrite("", sgszDisplayText, FALSE);
	ErrorManagerCloseLogs();
	if (nLevel != 7)
	{
		__asm
		{
			call here
here:
			pop pbCode
			push esp
			pop pbStack
		}
		ErrorManagerDumpBytes(pbStack, pbCode);
	}
	if (sgpfnErrorCallback)
		sgpfnErrorCallback();
	ErrorManagerLogWrite("", "---finished error callback---\n", FALSE);
	ErrorManagerCloseLogs();
	MessageBoxA(NULL, szBox, szTitle, MB_ICONEXCLAMATION);
	if (!fFatal)
		sgfInError = FALSE;
}

void __cdecl ErrorManagerLog(const char *pszFormat, ...)
{
	char szText[4096];
	char szLine[4096];
	va_list pArgs;

	if (!pszFormat)
		return;
	va_start(pArgs, pszFormat);
	ErrorManagerFormat(szText, sizeof(szText), pszFormat, pArgs);
	va_end(pArgs);
	SStrPrintf(szLine, sizeof(szLine), "%s\n", szText);
	ErrorManagerLogWrite("", szLine, TRUE);
}

void __cdecl ErrorManagerLogTo(const char *pszLog, const char *pszFormat, ...)
{
	char szText[4096];
	char szLine[4096];
	va_list pArgs;

	if (!pszFormat)
		return;
	va_start(pArgs, pszFormat);
	ErrorManagerFormat(szText, sizeof(szText), pszFormat, pArgs);
	va_end(pArgs);
	SStrPrintf(szLine, sizeof(szLine), "%s\n", szText);
	ErrorManagerLogWrite(pszLog, szLine, TRUE);
}

void __cdecl ErrorManagerLogText(const char *pszFormat, ...)
{
	char szText[4096];
	va_list pArgs;

	if (!pszFormat)
		return;
	va_start(pArgs, pszFormat);
	ErrorManagerFormat(szText, sizeof(szText), pszFormat, pArgs);
	va_end(pArgs);
	ErrorManagerLogWrite("", szText, FALSE);
}

void __fastcall D2QSSocketNop(void)
{
}

BOOL __fastcall ErrorManagerIsInError(void)
{
	return sgfInError;
}

__inline void __fastcall ErrorManagerCloseLogs(void)
{
	int i;

#line 1921
	D2ASSERT(sgfInitialized);
	for (i = 0; i < 10; i++)
	{
		EnterCriticalSection(&sgtLogLock);
		if (sgpLogFile[i])
		{
			fclose(sgpLogFile[i]);
			sgpLogFile[i] = NULL;
			sgszLogNames[i][0] = 0;
		}
		LeaveCriticalSection(&sgtLogLock);
	}
}

const char * __fastcall ErrorManagerLogMode(void)
{
	return "a";
}

void __fastcall ErrorManagerRotateLogs(void)
{
	WIN32_FIND_DATAA tFind;
	SYSTEMTIME tTime;
	char szDir[MAX_PATH];
	char szPath[MAX_PATH];
	char szFrom[MAX_PATH];
	char szTo[MAX_PATH];
	char szMask[MAX_PATH];
	HANDLE hFind;
	DWORD dwNow;
	BOOL fFork;
	int i;

	EnterCriticalSection(&sgtLogLock);
	fFork = FALSE;
	szDir[0] = 0;
	if (!sgdwLogRotateTick)
		sgdwLogRotateTick = GetTickCount();
	if (GetTickCount() - sgdwLogRotateTick > 500)
	{
		sgdwLogRotateTick = GetTickCount();
		ErrorManagerCreateLogDir(szDir);
		SStrPrintf(szPath, MAX_PATH, "%sforklogs", szDir);
		if (GetFileAttributesA(szPath) != (DWORD)-1)
		{
			fFork = TRUE;
			RemoveDirectoryA(szPath);
			DeleteFileA(szPath);
		}
	}
	LeaveCriticalSection(&sgtLogLock);
	dwNow = GetTickCount();
	for (i = 0; i < 10; i++)
	{
		EnterCriticalSection(&sgtLogLock);
		if (sgpLogFile[i] && (dwNow - sgdwLogCreateTick[i] > 30000 || dwNow - sgdwLogUsed[i] > 10000 || fFork))
		{
			fclose(sgpLogFile[i]);
			sgpLogFile[i] = NULL;
			sgszLogNames[i][0] = 0;
		}
		LeaveCriticalSection(&sgtLogLock);
	}
	if (fFork)
	{
		EnterCriticalSection(&sgtLogLock);
		GetLocalTime(&tTime);
		SStrPrintf(szPath, MAX_PATH, "%ss%02d%02d%02d-%02d%02d", szDir, tTime.wYear % 100, tTime.wMonth, tTime.wDay, tTime.wHour, tTime.wMinute);
		if (CreateDirectoryA(szPath, NULL))
		{
			SStrPrintf(szMask, MAX_PATH, "%sd2*.txt", szDir);
			hFind = FindFirstFileA(szMask, &tFind);
			if (hFind != INVALID_HANDLE_VALUE)
			{
				do
				{
					SStrPrintf(szFrom, MAX_PATH, "%s%s", szDir, tFind.cFileName);
					SStrPrintf(szTo, MAX_PATH, "%s\\%s", szPath, tFind.cFileName);
					MoveFileA(szFrom, szTo);
				} while (FindNextFileA(hFind, &tFind));
				FindClose(hFind);
			}
		}
		LeaveCriticalSection(&sgtLogLock);
	}
}

static FILE * __fastcall ErrorManagerOpenLog(const char *pszLog, int *pnSlot)
{
	SYSTEMTIME tTime;
	char szPath[MAX_PATH];
	FILE *pFile;
	DWORD dwNow;
	int nSlot;
	int i;

	dwNow = GetTickCount();
	pFile = NULL;
	for (i = 0; i < 10; i++)
	{
		if (sgpLogFile[i] && !strcmp(sgszLogNames[i], pszLog))
		{
			pFile = sgpLogFile[i];
			break;
		}
	}
	if (!pFile)
	{
		nSlot = 0;
		for (i = 0; i < 10; i++)
		{
			if (!sgpLogFile[i])
			{
				nSlot = i;
				break;
			}
			if (dwNow - sgdwLogUsed[i] > dwNow - sgdwLogUsed[nSlot])
				nSlot = i;
		}
		i = nSlot;
		if (sgpLogFile[i])
		{
			fclose(sgpLogFile[i]);
			sgpLogFile[i] = NULL;
			sgszLogNames[i][0] = 0;
		}
		strcpy(sgszLogNames[i], pszLog);
		GetLocalTime(&tTime);
		SStrPrintf(szPath, MAX_PATH, "%s%s%02d%02d%02d.txt", sgszLogFile, pszLog, tTime.wYear % 100, tTime.wMonth, tTime.wDay);
		pFile = fopen(szPath, "a");
		sgpLogFile[i] = pFile;
		sgdwLogCreateTick[i] = dwNow;
		sgdwLogUsed[i] = dwNow;
	}
	if (pFile && pnSlot)
		*pnSlot = i;
	return pFile;
}

static __inline void __fastcall ErrorManagerLogWrite(const char *pszLog, const char *pszText, BOOL fTimestamp)
{
	SYSTEMTIME tTime;
	FILE *pFile;
	DWORD dwNow;
	int nSlot;

	EnterCriticalSection(&sgtLogLock);
	dwNow = GetTickCount();
	pFile = ErrorManagerOpenLog(pszLog, &nSlot);
	if (pFile)
	{
		if (fTimestamp)
		{
			GetLocalTime(&tTime);
			fprintf(pFile, "%02d:%02d:%02d.%03d  ", tTime.wHour, tTime.wMinute, tTime.wSecond, tTime.wMilliseconds);
		}
		fwrite(pszText, strlen(pszText), 1, pFile);
		sgdwLogUsed[nSlot] = dwNow;
	}
	LeaveCriticalSection(&sgtLogLock);
	ErrorManagerRotateLogs();
}

void __cdecl ErrorManagerLogHex(const char *pszLog, const char *pszPrefix, const void *pData, UINT nBytes)
{
	SYSTEMTIME tTime;
	char szTime[32];
	char szBlank[32];
	char szLine[256];
	const BYTE *pbData;
	FILE *pFile;
	BOOL fFirst;
	UINT nLine;
	UINT nLength;
	UINT i;
	UINT j;
	BYTE c;
	int nSlot;

	EnterCriticalSection(&sgtLogLock);
	pFile = ErrorManagerOpenLog(pszLog, &nSlot);
	if (!pFile)
	{
		LeaveCriticalSection(&sgtLogLock);
		return;
	}
	GetLocalTime(&tTime);
	SStrPrintf(szTime, sizeof(szTime), "%02d:%02d:%02d.%03d  ", tTime.wHour, tTime.wMinute, tTime.wSecond, tTime.wMilliseconds);
	SStrCopy(szBlank, "              ", sizeof(szBlank));
	fFirst = TRUE;
	pbData = (const BYTE *)pData;
	while (nBytes > 0)
	{
		fprintf(pFile, "%s%s%08x:", fFirst ? szTime : szBlank, pszPrefix, pbData);
		fFirst = FALSE;
		nLine = (int)nBytes < 16 ? nBytes : 16;
		szLine[0] = 0;
		if (IsBadReadPtr(pbData, nLine))
			SStrCopy(szLine, "<unreadable>", 2147483647);
		else
		{
			for (i = 0; i < nLine; i++)
			{
				nLength = strlen(szLine);
				SStrPrintf(szLine + nLength, sizeof(szLine) - nLength, (i & 3) ? "%02X" : " %02X", pbData[i]);
			}
			for (j = (16 - nLine) * 9 / 4 + 2; j; j--)
				SStrAppend(szLine, " ", sizeof(szLine));
			nLength = strlen(szLine);
			for (i = 0; i < nLine; i++)
			{
				c = pbData[i];
				szLine[nLength + i] = (c & 127) < ' ' ? '.' : c;
			}
			szLine[nLength + i] = 0;
		}
		fprintf(pFile, "%s\n", szLine);
		pbData += nLine;
		nBytes -= nLine;
	}
	LeaveCriticalSection(&sgtLogLock);
	ErrorManagerRotateLogs();
}

void __fastcall QServerEndThread(DWORD dwThreadId)
{
}
