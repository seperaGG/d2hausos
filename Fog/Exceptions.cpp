#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\Fog\\Src\\Exceptions.cpp"
#include "FogLocal.h"
#include <imagehlp.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <eh.h>
#include <string.h>
#include "Storm.h"
#include "FogLocalSafesock.h"
#include "D2Macros.h"

#define FogErrorManagerLog	ErrorManagerLog
#undef FogAssert
#define FogAssert(pszExpr, pszFile, nLine)	ErrorManagerAssert((pszExpr), (pszFile), (nLine))

void __cdecl ErrorManagerLog(const char *pszFormat, ...);
void __cdecl ErrorManagerLogTo(const char *pszLog, const char *pszFormat, ...);
void __fastcall ErrorManagerCloseLogs(void);
void __cdecl ErrorManagerReport(int nLevel, const char *pszFile, int nLine, const char *pszFormat, ...);
void __fastcall CriticalSectionTimerDump(void);
void __fastcall sDumpStack(HANDLE hThread);
void __cdecl ErrorManagerLogToPart(const char *pszLog, const char *format, ...);
void __cdecl ErrorManagerLogTextTo(const char *pszLog, const char *format, ...);
void __cdecl ErrorManagerLogHex(const char *pszLog, const char *pszPrefix, const void *pData, UINT nBytes, BOOL fRelative, BOOL fContinue);
void __cdecl ErrorManagerAssert(const char *pszExpression, const char *pszFile, int nLine);
char * __fastcall ErrorManagerEscapeString(char *destbuf, const char *src, int destsize, char bCQuote);
extern HMODULE sghImageHlp;

typedef struct _MODULEINFO
{
	LPVOID lpBaseOfDll;
	DWORD SizeOfImage;
	LPVOID EntryPoint;
} MODULEINFO, *LPMODULEINFO;

static BOOL (WINAPI *sgpfnSymCleanup)(HANDLE) = 0;
static PFUNCTION_TABLE_ACCESS_ROUTINE sgpfnSymFunctionTableAccess = 0;
static BOOL (WINAPI *sgpfnSymGetLineFromAddr)(HANDLE, DWORD, PDWORD, PIMAGEHLP_LINE) = 0;
static PGET_MODULE_BASE_ROUTINE sgpfnSymGetModuleBase = 0;
static BOOL (WINAPI *sgpfnSymGetModuleInfo)(HANDLE, DWORD, PIMAGEHLP_MODULE) = 0;
static DWORD (WINAPI *sgpfnSymGetOptions)(void) = 0;
static BOOL (WINAPI *sgpfnSymGetSymFromAddr)(HANDLE, DWORD, PDWORD, PIMAGEHLP_SYMBOL) = 0;
static BOOL (WINAPI *sgpfnSymInitialize)(HANDLE, LPSTR, BOOL) = 0;
static DWORD (WINAPI *sgpfnSymLoadModule)(HANDLE, HANDLE, PSTR, PSTR, DWORD, DWORD) = 0;
static DWORD (WINAPI *sgpfnSymSetOptions)(DWORD) = 0;
static BOOL (WINAPI *sgpfnStackWalk)(DWORD, HANDLE, HANDLE, LPSTACKFRAME, PVOID, PREAD_PROCESS_MEMORY_ROUTINE, PFUNCTION_TABLE_ACCESS_ROUTINE, PGET_MODULE_BASE_ROUTINE, PTRANSLATE_ADDRESS_ROUTINE) = 0;
static FARPROC sgpfnUnDecorateSymbolName = 0;
static FARPROC sgpfnSplitSymbols = 0;

struct ERRORMANAGERMODULE
{
 	char		szImagePath[260];
 	char		szModuleName[256];
 	DWORD		dwBaseAddress;
 	DWORD		dwImageSize;
 	ERRORMANAGERMODULE	*ptNext;
};

BOOL __fastcall ErrorManagerCrashReport(HANDLE hThread, CONTEXT *ptContext);

static BOOL sgfStackDumpReady = 0;
static HANDLE ghStackWalkThread = 0;
static HANDLE sghStackDumpEvent = 0;
static HANDLE sghStackDumpDoneEvent = 0;
static HANDLE ghThreadToStackWalk = 0;
static const char sgszUnknown[] = "unknown";

void __cdecl ErrorManagerSeTranslator(unsigned int nCode, EXCEPTION_POINTERS *ptException)
{
	HANDLE hThread;

	if (!sgfStackDumpReady)
	{
		ErrorManagerLogTo("", "ExceptionHandler: imagehlp.dll not loaded");
		return;
	}
	DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &hThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
	ErrorManagerCrashReport(hThread, ptException->ContextRecord);
	CloseHandle(hThread);
}

DWORD WINAPI ErrorManagerWatchdog(void *pParam)
{
	CONTEXT tContext;
	int i;

	while (TRUE)
	{
		if (WaitForSingleObject(sghStackDumpEvent, INFINITE) != WAIT_OBJECT_0)
			break;
#line 170
		D2ASSERT(ghThreadToStackWalk != ghStackWalkThread);
		if (SuspendThread(ghThreadToStackWalk) == (DWORD)-1)
			ErrorManagerLogTo("", "[StackWalkThread]: SuspendThread() err = %lu", GetLastError());
		else
		{
			ErrorManagerLogTo("", "Suspended Victim Thread...");
			for (i = 0; i < (int)(sizeof(tContext) / 4); i++)
				((DWORD *)&tContext)[i] = 0;
			tContext.ContextFlags = CONTEXT_FULL;
			if (!GetThreadContext(ghThreadToStackWalk, &tContext))
				ErrorManagerLogTo("", "[StackWalkThread]: GetThreadContext() err = %lu", GetLastError());
			else
				ErrorManagerCrashReport(ghThreadToStackWalk, &tContext);
			ResumeThread(ghThreadToStackWalk);
		}
		CloseHandle(ghThreadToStackWalk);
		ghThreadToStackWalk = NULL;
		SetEvent(sghStackDumpDoneEvent);
	}
	if (sghStackDumpEvent)
	{
		CloseHandle(sghStackDumpEvent);
		sghStackDumpEvent = NULL;
	}
	if (sghStackDumpDoneEvent)
	{
		CloseHandle(sghStackDumpDoneEvent);
		sghStackDumpDoneEvent = NULL;
	}
	if (ghStackWalkThread)
	{
		CloseHandle(ghStackWalkThread);
		ghStackWalkThread = NULL;
	}
	return 0;
}

BOOL __fastcall ErrorManagerStartWatchdog(void)
{
	DWORD dwThreadId;

	if (sgfStackDumpReady)
		return TRUE;
	_set_se_translator(ErrorManagerSeTranslator);
	sghImageHlp = LoadLibraryA("imagehlp.dll");
	if (!sghImageHlp)
	{
		ErrorManagerLog("Missing imagehlp.dll.  Can't generate better stack crawls!");
		return FALSE;
	}
	*(FARPROC *)&sgpfnSymCleanup = GetProcAddress(sghImageHlp, "SymCleanup");
	*(FARPROC *)&sgpfnSymFunctionTableAccess = GetProcAddress(sghImageHlp, "SymFunctionTableAccess");
	*(FARPROC *)&sgpfnSymGetLineFromAddr = GetProcAddress(sghImageHlp, "SymGetLineFromAddr");
	*(FARPROC *)&sgpfnSymGetModuleBase = GetProcAddress(sghImageHlp, "SymGetModuleBase");
	*(FARPROC *)&sgpfnSymGetModuleInfo = GetProcAddress(sghImageHlp, "SymGetModuleInfo");
	*(FARPROC *)&sgpfnSymGetOptions = GetProcAddress(sghImageHlp, "SymGetOptions");
	*(FARPROC *)&sgpfnSymGetSymFromAddr = GetProcAddress(sghImageHlp, "SymGetSymFromAddr");
	*(FARPROC *)&sgpfnSymInitialize = GetProcAddress(sghImageHlp, "SymInitialize");
	*(FARPROC *)&sgpfnSymSetOptions = GetProcAddress(sghImageHlp, "SymSetOptions");
	*(FARPROC *)&sgpfnSymLoadModule = GetProcAddress(sghImageHlp, "SymLoadModule");
	*(FARPROC *)&sgpfnStackWalk = GetProcAddress(sghImageHlp, "StackWalk");
	sgpfnUnDecorateSymbolName = GetProcAddress(sghImageHlp, "UnDecorateSymbolName");
	sgpfnSplitSymbols = GetProcAddress(sghImageHlp, "SplitSymbols");
	if (!sgpfnSymCleanup || !sgpfnSymFunctionTableAccess || !sgpfnSymGetModuleBase || !sgpfnSymGetModuleInfo || !sgpfnSymGetOptions || !sgpfnSymGetSymFromAddr || !sgpfnSymInitialize || !sgpfnSymSetOptions || !sgpfnStackWalk || !sgpfnUnDecorateSymbolName || !sgpfnSymLoadModule || !sgpfnSplitSymbols)
	{
		ErrorManagerLog("Missing functions in imagehlp.dll.  Can't generate better stack crawls!");
		return FALSE;
	}
	sgfStackDumpReady = TRUE;
	ErrorManagerLog("imagehlp.dll loaded for better stack crawls.");
	sghStackDumpEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
	sghStackDumpDoneEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
	ghStackWalkThread = CreateThread(NULL, 0, ErrorManagerWatchdog, NULL, 0, &dwThreadId);
	return TRUE;
}

BOOL __fastcall ErrorManagerStopWatchdog(void)
{
	if (ghStackWalkThread)
	{
		if (sghStackDumpEvent)
		{
			CloseHandle(sghStackDumpEvent);
			sghStackDumpEvent = NULL;
		}
		WaitForSingleObject(ghStackWalkThread, 100);
	}
	if (sghImageHlp)
	{
		FreeLibrary(sghImageHlp);
		sghImageHlp = NULL;
	}
	return TRUE;
}

void __fastcall sDumpStack(HANDLE hThread)
{
	DWORD dwNoStackDump;
	int nPriority;

	dwNoStackDump = 0;
	SRegLoadValue("Diablo II", "NoStackDump", 0, &dwNoStackDump);
	if (dwNoStackDump)
	{
		ErrorManagerLogTo("", "sDumpStack: Stack dump turned off in registry");
		return;
	}
	if (!sgfStackDumpReady)
	{
		ErrorManagerLogTo("", "sDumpStack: imagehlp.dll not loaded");
		return;
	}
	if (!sghStackDumpEvent)
	{
		ErrorManagerLogTo("", "No event to trigger stack walk thread");
		return;
	}
	if (!ghStackWalkThread)
		ErrorManagerLogTo("", "No stack walk thread");
	ErrorManagerLogTo("", "");
	ErrorManagerLogTo("", "ImageHelp Stack Crawl:");
	if (!hThread)
		hThread = GetCurrentThread();
	DuplicateHandle(GetCurrentProcess(), hThread, GetCurrentProcess(), &ghThreadToStackWalk, 0, FALSE, DUPLICATE_SAME_ACCESS);
	SetEvent(sghStackDumpEvent);
	nPriority = GetThreadPriority(ghThreadToStackWalk);
	if (nPriority == THREAD_PRIORITY_ERROR_RETURN)
		nPriority = THREAD_PRIORITY_NORMAL;
	SetThreadPriority(ghThreadToStackWalk, THREAD_PRIORITY_IDLE);
	WaitForSingleObject(sghStackDumpDoneEvent, INFINITE);
	SetThreadPriority(ghThreadToStackWalk, nPriority);
	CloseHandle(ghThreadToStackWalk);
}

void __fastcall ErrorManagerDumpThread(HANDLE hThread)
{
	CONTEXT tContext;

	ErrorManagerLogTo("", "Dumping stack for thread handle: %08x", hThread);
	CriticalSectionTimerDump();
	memset(&tContext, 0, sizeof(tContext));
	tContext.ContextFlags = CONTEXT_FULL;
	GetThreadContext(hThread, &tContext);
	ErrorManagerLogTextTo("", "Stack bytes:\n");
	ErrorManagerLogHex("ERR", "", (void *)tContext.Esp, 4096, FALSE, FALSE);
	ErrorManagerLogTextTo("", "Code bytes:\n");
	ErrorManagerLogHex("ERR", "", (void *)tContext.Eip, 32, FALSE, FALSE);
	sDumpStack(hThread);
	ErrorManagerCloseLogs();
}

void __fastcall ErrorManagerDeadlockDump(HANDLE hThread)
{
	ErrorManagerLogTo("", "Dumping stack for thread handle: %08x", hThread);
	CriticalSectionTimerDump();
#line 563
	ErrorManagerReport(1, D2_THIS_FILE, __LINE__, "Deadlock Detected");
	sDumpStack(hThread);
	ErrorManagerCloseLogs();
}

extern __inline ERRORMANAGERMODULE * __fastcall ErrorManagerFindModule(DWORD dwAddress, ERRORMANAGERMODULE *ptModule)
{
	for (; ptModule; ptModule = ptModule->ptNext)
	{
		if (dwAddress >= ptModule->dwBaseAddress && dwAddress < ptModule->dwBaseAddress + ptModule->dwImageSize)
			return ptModule;
	}
	return NULL;
}

BOOL __fastcall ErrorManagerGetModuleDir(char *pszPath, DWORD dwSize)
{
	int i;

	pszPath[0] = 0;
	if (!GetModuleFileNameA(NULL, pszPath, dwSize))
		return FALSE;
	for (i = (int)strlen(pszPath) - 1; i > 0; i--)
	{
		if (pszPath[i] == '\\' || pszPath[i] == '/' || pszPath[i] == ':')
			break;
	}
	if (i <= 0)
		return FALSE;
	if (pszPath[i] == ':')
		i++;
	pszPath[i] = 0;
	return TRUE;
}

static __inline void ErrorManagerFreeModules(ERRORMANAGERMODULE *ptModule)
{
	ERRORMANAGERMODULE *ptNext;

	while (ptModule)
	{
		ptNext = ptModule->ptNext;
#line 798
		ErrorManagerFree(ptModule, D2_THIS_FILE, __LINE__, 0);
		ptModule = ptNext;
	}
}

static ERRORMANAGERMODULE * __fastcall ErrorManagerListModulesToolhelp(DWORD dwProcessId);
static ERRORMANAGERMODULE * __fastcall ErrorManagerListModulesPsapi(DWORD dwProcessId, HANDLE hProcess);
static __inline ERRORMANAGERMODULE *ErrorManagerListModules(DWORD dwProcessId, HANDLE hProcess)
{
	ERRORMANAGERMODULE *ptModules;
	ERRORMANAGERMODULE *ptModule;

	ptModules = ErrorManagerListModulesToolhelp(dwProcessId);
	if (!ptModules)
		ptModules = ErrorManagerListModulesPsapi(dwProcessId, hProcess);
	for (ptModule = ptModules; ptModule; ptModule = ptModule->ptNext)
		ErrorManagerLogTo("", "    Base:%08lXh  Size:%7lXh  Name:%-15.15s  Path:%s", ptModule->dwBaseAddress, ptModule->dwImageSize, ptModule->szModuleName, ptModule->szImagePath);
	return ptModules;
}

static __inline BOOL ErrorManagerGetLogicalAddress(void *pAddress, char *pszModule, DWORD dwLength, DWORD &dwSection, DWORD &dwOffset)
{
	MEMORY_BASIC_INFORMATION tMemory;
	HMODULE hModule;
	IMAGE_DOS_HEADER *ptDosHeader;
	IMAGE_NT_HEADERS *ptNtHeaders;
	IMAGE_SECTION_HEADER *ptSection;
	DWORD dwRva;
	DWORD dwStart;
	DWORD dwEnd;
	UINT i;

	SStrCopy(pszModule, sgszUnknown, dwLength);
	if (!VirtualQuery(pAddress, &tMemory, sizeof(tMemory)))
		return FALSE;
	hModule = (HMODULE)tMemory.AllocationBase;
	if (!hModule)
		hModule = GetModuleHandleA(NULL);
	if (!GetModuleFileNameA(hModule, pszModule, dwLength))
	{
		SStrCopy(pszModule, sgszUnknown, dwLength);
		return FALSE;
	}
	if (!hModule)
		return FALSE;
	ptDosHeader = (IMAGE_DOS_HEADER *)hModule;
	if (ptDosHeader->e_magic != IMAGE_DOS_SIGNATURE)
		return FALSE;
	if (!ptDosHeader->e_lfanew)
		return FALSE;
	ptNtHeaders = (IMAGE_NT_HEADERS *)((BYTE *)hModule + ptDosHeader->e_lfanew);
	if (ptNtHeaders->Signature != IMAGE_NT_SIGNATURE)
		return FALSE;
	ptSection = IMAGE_FIRST_SECTION(ptNtHeaders);
	dwRva = (DWORD)pAddress - (DWORD)hModule;
	for (i = 0; i < ptNtHeaders->FileHeader.NumberOfSections; i++, ptSection++)
	{
		dwStart = ptSection->VirtualAddress;
		dwEnd = dwStart + max(ptSection->SizeOfRawData, ptSection->Misc.VirtualSize);
		if (dwRva >= dwStart && dwRva <= dwEnd)
		{
			dwSection = i + 1;
			dwOffset = dwRva - dwStart;
			return TRUE;
		}
	}
	return FALSE;
}

struct ERRORMANAGERSYMBOL
{
	IMAGEHLP_SYMBOL tSymbol;
	char szName[256];
};

static __inline void ErrorManagerAnnotateStack(HANDLE hProcess, CONTEXT *ptContext, ERRORMANAGERMODULE *ptModules)
{
	ERRORMANAGERSYMBOL tSymbol;
	char szLine[256];
	const char *pszName;
	ERRORMANAGERMODULE *entry;
	BYTE *pbStack;
	DWORD dwAddress;
	UINT nRemaining;
	BOOL fFound;
	int nLength;
	int nLines;
	int nLine;
	int nDumped;
	int i;
	int j;
	BYTE c;

	pbStack = (BYTE *)ptContext->Esp;
	tSymbol.tSymbol.SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
	tSymbol.tSymbol.MaxNameLength = sizeof(tSymbol.szName);
	ErrorManagerLogTo("", "");
	ErrorManagerLogTo("", "Annotated stack dump");
	{
		DWORD dwDisplacement;

		dwAddress = ptContext->Eip;
		entry = ErrorManagerFindModule(dwAddress, ptModules);
		pszName = sgpfnSymGetSymFromAddr(hProcess, dwAddress, &dwDisplacement, &tSymbol.tSymbol) ? tSymbol.tSymbol.Name : sgszUnknown;
		ErrorManagerLogTextTo("", "\n                     // EIP = 0x%08X - %s - %s+%04X\n\n", dwAddress, entry ? entry->szModuleName : sgszUnknown, pszName, dwDisplacement);
	}
	nLines = 0;
	nRemaining = 4096;
	while (nRemaining > 0 && nLines < 400)
	{
		ErrorManagerLogTextTo("", "              %08X:", pbStack);
		nLine = (int)nRemaining < 16 ? nRemaining : 16;
		szLine[0] = 0;
		fFound = FALSE;
		if (IsBadReadPtr(pbStack, nLine))
		{
			SStrCopy(szLine, "<unreadable>", 2147483647);
			break;
		}
		for (i = 0; i < nLine; i += 4)
		{
			nLength = strlen(szLine);
			SStrPrintf(szLine + nLength, sizeof(szLine) - nLength, " %02X%02X%02X%02X", pbStack[i], pbStack[i + 1], pbStack[i + 2], pbStack[i + 3]);
			if (ErrorManagerFindModule(*(DWORD *)&pbStack[i], ptModules))
			{
				fFound = TRUE;
				i += 4;
				break;
			}
		}
		nDumped = i;
		for (j = (16 - (UINT)nDumped) * 9 / 4 + 2; j > 0; j--)
			SStrAppend(szLine, " ", sizeof(szLine));
		nLength = strlen(szLine);
		for (i = 0; i < nDumped; i++)
		{
			c = pbStack[i];
			szLine[nLength + i] = (c & 127) < ' ' ? '.' : c;
		}
		szLine[nLength + i] = 0;
		ErrorManagerLogTextTo("", "%s\n", szLine);
		if (fFound)
		{
			char szEscaped[80];
			DWORD dwDisplacement;

			dwAddress = *(DWORD *)&pbStack[nDumped - 4];
			entry = ErrorManagerFindModule(dwAddress, ptModules);
#line 1228
			D2ASSERT(entry);
			pszName = sgpfnSymGetSymFromAddr(hProcess, dwAddress, &dwDisplacement, &tSymbol.tSymbol) ? tSymbol.tSymbol.Name : sgszUnknown;
			if (!_stricmp(pszName, "`string'") && !dwDisplacement)
				ErrorManagerLogTextTo("", "\n                           // 0x%08X - %s - %s='%s'\n\n", dwAddress, entry->szModuleName, pszName, ErrorManagerEscapeString(szEscaped, (const char *)dwAddress, sizeof(szEscaped), 0));
			else
				ErrorManagerLogTextTo("", "\n                           // 0x%08X - %s - %s+%04X\n\n", dwAddress, entry->szModuleName, pszName, dwDisplacement);
			nLines += 3;
		}
		pbStack += nDumped;
		nRemaining -= nDumped;
		nLines++;
	}
}

static __inline char *ErrorManagerSymbolPath(char *pszPath)
{
	char szPath[512];
	int nLength;
	int i;

	pszPath[0] = 0;
	if (GetCurrentDirectoryA(sizeof(szPath), szPath))
	{
		strcat(pszPath, szPath);
		strcat(pszPath, ";");
	}
	szPath[0] = 0;
	if (GetModuleFileNameA(NULL, szPath, sizeof(szPath)))
	{
		for (i = (int)strlen(szPath) - 1; i > 0; i--)
		{
			if (szPath[i] == '\\' || szPath[i] == '/' || szPath[i] == ':')
				break;
		}
		if (i > 0)
		{
			if (szPath[i] == ':')
				i++;
			szPath[i] = 0;
			strcat(pszPath, szPath);
			strcat(pszPath, ";");
		}
	}
	if (GetEnvironmentVariableA("_NT_SYMBOL_PATH", szPath, sizeof(szPath)))
	{
		strcat(pszPath, szPath);
		strcat(pszPath, ";");
	}
	if (GetEnvironmentVariableA("_NT_ALTERNATE_SYMBOL_PATH", szPath, sizeof(szPath)))
	{
		strcat(pszPath, szPath);
		strcat(pszPath, ";");
	}
	if (GetEnvironmentVariableA("SYSTEMROOT", szPath, sizeof(szPath)))
	{
		strcat(pszPath, szPath);
		strcat(pszPath, ";");
	}
	nLength = strlen(pszPath);
	if (nLength)
	{
		pszPath[nLength - 1] = 0;
		ErrorManagerLogTo("", "User defined symbols path: %s", pszPath);
	}
	else
		ErrorManagerLogTo("", "Unable to generate symbols search path");
	return pszPath[0] ? pszPath : NULL;
}

static __inline ERRORMANAGERMODULE *ErrorManagerLoadSymbols(DWORD dwProcessId, HANDLE hProcess)
{
	char szImage[MAX_PATH];
	char szModule[MAX_MODULE_NAME32];
	ERRORMANAGERMODULE *ptModules;
	ERRORMANAGERMODULE *ptModule;
	ERRORMANAGERMODULE *ptNext;

	ptModules = ErrorManagerListModules(dwProcessId, hProcess);
	ErrorManagerLogTo("", "");
	ErrorManagerLogTo("", "Load symbols...");
	ptModule = ptModules;
	while (ptModule)
	{
		ptNext = ptModule->ptNext;
		strcpy(szImage, ptModule->szImagePath);
		strcpy(szModule, ptModule->szModuleName);
		if (!sgpfnSymLoadModule(hProcess, NULL, szImage, szModule, ptModule->dwBaseAddress, ptModule->dwImageSize))
			ErrorManagerLogTo("", "Error (%d) loading symbols for '%s'", GetLastError(), szModule);
		else
			ErrorManagerLogTo("", "Symbols Loaded for '%s'", szModule);
		ptModule = ptNext;
	}
	return ptModules;
}

static __inline BOOL ErrorManagerGetLine(HANDLE hProcess, DWORD dwAddress, DWORD *pdwDisplacement, IMAGEHLP_LINE *ptLine)
{
	DWORD dwBack;

	if (!sgpfnSymGetLineFromAddr)
		return FALSE;
	dwBack = 0;
	while (!sgpfnSymGetLineFromAddr(hProcess, dwAddress - dwBack, pdwDisplacement, ptLine))
	{
		if (++dwBack == 100)
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall ErrorManagerCrashReport(HANDLE hThread, CONTEXT *ptContext)
{
	STACKFRAME tFrame;
	ERRORMANAGERSYMBOL tFrameSymbol;
	FPO_DATA *ptFpo;
	char szSymbolPath[4096];
	const char *pszName;
	const char *pszFile;
	char *pszSearch;
	ERRORMANAGERMODULE *ptModules;
	HANDLE hProcess;
	DWORD dwNoStackDump;
	DWORD dwSection;
	DWORD dwOffset;
	int nErrors;
	int nWidth;
	int i;

	dwNoStackDump = 0;
	SRegLoadValue("Diablo II", "NoStackDump", 0, &dwNoStackDump);
	if (dwNoStackDump)
	{
		ErrorManagerLogTo("", "sShowStack: Stack dump turned off in registry");
		return FALSE;
	}
	if (!sgfStackDumpReady)
	{
		ErrorManagerLogTo("", "sShowStack: imagehlp.dll not loaded");
		return FALSE;
	}
	hProcess = NULL;
	DuplicateHandle(GetCurrentProcess(), GetCurrentProcess(), GetCurrentProcess(), &hProcess, 0, FALSE, DUPLICATE_SAME_ACCESS);
	pszSearch = ErrorManagerSymbolPath(szSymbolPath);
	if (!sgpfnSymInitialize(hProcess, pszSearch, FALSE))
	{
		ErrorManagerLogTo("", "SymInitialize(): gle = %lu", GetLastError());
		sgpfnSymCleanup(hProcess);
		CloseHandle(hProcess);
		return FALSE;
	}
	sgpfnSymSetOptions(sgpfnSymGetOptions() | SYMOPT_LOAD_LINES);
	i = GetCurrentProcessId();
	ptModules = ErrorManagerLoadSymbols(i, hProcess);
	ErrorManagerAnnotateStack(hProcess, ptContext, ptModules);
	ErrorManagerFreeModules(ptModules);
	ErrorManagerCloseLogs();

	ErrorManagerLogTo("", "");
	ErrorManagerLogTo("", "Stack Crawl:");
	ErrorManagerLogTo("", "Address  Frame    Module       Return    Stack");
	memset(&tFrame, 0, sizeof(tFrame));
	tFrameSymbol.tSymbol.SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
	tFrameSymbol.tSymbol.MaxNameLength = sizeof(tFrameSymbol.szName);
	nErrors = 0;
	tFrame.AddrPC.Offset = ptContext->Eip;
	tFrame.AddrPC.Mode = AddrModeFlat;
	tFrame.AddrStack.Offset = ptContext->Esp;
	tFrame.AddrStack.Mode = AddrModeFlat;
	tFrame.AddrFrame.Offset = ptContext->Ebp;
	tFrame.AddrFrame.Mode = AddrModeFlat;
	for (i = 0; i < 64 && nErrors < 3; i++)
	{
		IMAGEHLP_MODULE tModule;
		IMAGEHLP_LINE tLine;
		char szModuleFile[MAX_PATH];
		DWORD dwDisplacement;
		DWORD dwLineDisplacement;

		if (!sgpfnStackWalk(IMAGE_FILE_MACHINE_I386, hProcess, hThread, &tFrame, ptContext, NULL, sgpfnSymFunctionTableAccess, sgpfnSymGetModuleBase, NULL))
		{
			ErrorManagerLogTo("", "Stack walk error: %d", GetLastError());
			break;
		}
		dwDisplacement = 0;
		memset(&tLine, 0, sizeof(tLine));
		if (sgpfnSymGetSymFromAddr(hProcess, tFrame.AddrPC.Offset, &dwDisplacement, &tFrameSymbol.tSymbol))
		{
			pszName = tFrameSymbol.tSymbol.Name;
			dwLineDisplacement = dwDisplacement;
			tLine.SizeOfStruct = sizeof(tLine);
			if (!ErrorManagerGetLine(hProcess, tFrame.AddrPC.Offset, &dwLineDisplacement, &tLine))
				tLine.LineNumber = 0;
		}
		else
		{
			pszName = sgszUnknown;
			nErrors++;
		}
		ErrorManagerGetLogicalAddress((void *)tFrame.AddrPC.Offset, szModuleFile, sizeof(szModuleFile), dwSection, dwOffset);
		pszFile = strrchr(szModuleFile, '\\');
		pszFile = pszFile ? pszFile + 1 : szModuleFile;
		ErrorManagerLogToPart("", "%08x %08x %-12s ", tFrame.AddrPC.Offset, tFrame.AddrFrame.Offset, pszFile);
		if (sgpfnSymGetModuleInfo(hProcess, tFrame.AddrPC.Offset, &tModule))
			ErrorManagerLogTextTo("", "%s!", tModule.ModuleName);
		ErrorManagerLogTextTo("", "%s+%04X ", pszName, dwDisplacement);
		if (tFrameSymbol.tSymbol.Flags & (SYMF_OMAP_GENERATED | SYMF_OMAP_MODIFIED))
			ErrorManagerLogTextTo("", "[omap] ");
		if (tFrame.FuncTableEntry)
		{
			ptFpo = (FPO_DATA *)tFrame.FuncTableEntry;
			switch (ptFpo->cbFrame)
			{
			case FRAME_FPO:
				if (ptFpo->fHasSEH)
					ErrorManagerLogTextTo("", "(FPO: [SEH])");
				else
				{
					ErrorManagerLogTextTo("", " (FPO:");
					if (ptFpo->fUseBP)
						ErrorManagerLogTextTo("", " [EBP 0x%08x]", tFrame.Reserved[0]);
					ErrorManagerLogTextTo("", " [%d, %d, %d])", ptFpo->cdwParams, ptFpo->cdwLocals, ptFpo->cbRegs);
				}
				break;
			case FRAME_NONFPO:
				ErrorManagerLogTextTo("", "(FPO: Non-FPO [%d, %d, %d])", ptFpo->cdwParams, ptFpo->cdwLocals, ptFpo->cbRegs);
				break;
			default:
				ErrorManagerLogTextTo("", "(UNKNOWN FPO TYPE)");
				break;
			}
		}
		if (tLine.LineNumber)
		{
			pszFile = strrchr(tLine.FileName, '\\');
			pszFile = pszFile ? pszFile + 1 : tLine.FileName;
			nWidth = 24 - SStrLen(pszName);
			if (nWidth < 1)
				nWidth = 1;
			ErrorManagerLogTextTo("", "%*s %s, %d", nWidth, " ", pszFile, tLine.LineNumber);
		}
		ErrorManagerLogTextTo("", "\n");
	}
	ErrorManagerLogTo("", "%d frames dumped", i);
	ErrorManagerCloseLogs();
	sgpfnSymCleanup(hProcess);
	CloseHandle(hProcess);
	return TRUE;
}
static ERRORMANAGERMODULE * __fastcall ErrorManagerListModulesToolhelp(DWORD dwProcessId)
{
	HANDLE (WINAPI *pfnCreateSnapshot)(DWORD, DWORD);
	BOOL (WINAPI *pfnModuleFirst)(HANDLE, LPMODULEENTRY32);
	BOOL (WINAPI *pfnModuleNext)(HANDLE, LPMODULEENTRY32);
	MODULEENTRY32 tEntry;
	ERRORMANAGERMODULE *ptModules;
	ERRORMANAGERMODULE *ptModule;
	ERRORMANAGERMODULE *ptNext;
	ERRORMANAGERMODULE *ptPrev;
	HMODULE hLibrary;
	HANDLE hSnapshot;
	int i;

	ptModules = NULL;
	pfnCreateSnapshot = NULL;
	pfnModuleFirst = NULL;
	pfnModuleNext = NULL;
	hLibrary = NULL;
	const char *apszLibraries[2] = { "kernel32.dll", "tlhelp32.dll" };
	for (i = 0; i < 2; i++)
	{
		hLibrary = LoadLibraryA(apszLibraries[i]);
		if (!hLibrary)
			continue;
		*(FARPROC *)&pfnCreateSnapshot = GetProcAddress(hLibrary, "CreateToolhelp32Snapshot");
		*(FARPROC *)&pfnModuleFirst = GetProcAddress(hLibrary, "Module32First");
		*(FARPROC *)&pfnModuleNext = GetProcAddress(hLibrary, "Module32Next");
		if (pfnCreateSnapshot && pfnModuleFirst && pfnModuleNext)
			break;
		FreeLibrary(hLibrary);
		hLibrary = NULL;
	}
	if (!hLibrary)
	{
		ErrorManagerLogTo("", "Unable to load toolhelp library");
		return NULL;
	}
	hSnapshot = pfnCreateSnapshot(TH32CS_SNAPMODULE, dwProcessId);
	if (hSnapshot == INVALID_HANDLE_VALUE)
	{
		ErrorManagerLogTo("", "Unable to get toolhelp snapshot");
		return NULL;
	}
	ErrorManagerLogTo("", "Enumerate modules...");
	if (pfnModuleFirst(hSnapshot, &tEntry))
	{
		do
		{
#line 890
			ptModule = (ERRORMANAGERMODULE *)ErrorManagerAlloc(sizeof(ERRORMANAGERMODULE), D2_THIS_FILE, __LINE__, 0);
			for (i = 0; i < (int)(sizeof(ERRORMANAGERMODULE) / 4); i++)
				((DWORD *)ptModule)[i] = 0;
			strcpy(ptModule->szImagePath, tEntry.szExePath);
			strcpy(ptModule->szModuleName, tEntry.szModule);
			ptModule->dwBaseAddress = (DWORD)(INT_PTR)tEntry.modBaseAddr;
			ptModule->dwImageSize = tEntry.modBaseSize;
			ptModule->ptNext = ptModules;
			ptModules = ptModule;
			ptPrev = NULL;
			for (ptModule = ptModules; ptModule; ptModule = ptPrev->ptNext)
			{
				ptNext = ptModule->ptNext;
				if (!ptNext || ptModule->dwBaseAddress <= ptNext->dwBaseAddress)
					break;
				if (ptModule == ptModules)
					ptModules = ptNext;
				else
					ptPrev->ptNext = ptNext;
				ptModule->ptNext = ptNext->ptNext;
				ptNext->ptNext = ptModule;
				ptPrev = ptNext;
			}
		}
		while (pfnModuleNext(hSnapshot, &tEntry));
	}
	CloseHandle(hSnapshot);
	FreeLibrary(hLibrary);
	return ptModules;
}

static ERRORMANAGERMODULE * __fastcall ErrorManagerListModulesPsapi(DWORD dwProcessId, HANDLE hProcess)
{
	BOOL (WINAPI *pfnEnumModules)(HANDLE, HMODULE *, DWORD, LPDWORD);
	DWORD (WINAPI *pfnGetFileNameEx)(HANDLE, HMODULE, LPSTR, DWORD);
	DWORD (WINAPI *pfnGetBaseName)(HANDLE, HMODULE, LPSTR, DWORD);
	BOOL (WINAPI *pfnGetInformation)(HANDLE, HMODULE, LPMODULEINFO, DWORD);
	HMODULE ahModules[256];
	MODULEINFO tInfo;
	char szPath[MAX_PATH];
	char szName[256];
	ERRORMANAGERMODULE *ptModules;
	ERRORMANAGERMODULE *ptModule;
	ERRORMANAGERMODULE *ptNext;
	ERRORMANAGERMODULE *ptPrev;
	HMODULE hLibrary;
	DWORD dwNeeded;
	int nModules;
	int i;
	int k;

	ptModules = NULL;
	hLibrary = LoadLibraryA("psapi.dll");
	if (!hLibrary)
		return NULL;
	*(FARPROC *)&pfnEnumModules = GetProcAddress(hLibrary, "EnumProcessModules");
	*(FARPROC *)&pfnGetFileNameEx = GetProcAddress(hLibrary, "GetModuleFileNameExA");
	*(FARPROC *)&pfnGetBaseName = GetProcAddress(hLibrary, "GetModuleBaseNameA");
	*(FARPROC *)&pfnGetInformation = GetProcAddress(hLibrary, "GetModuleInformation");
	if (!pfnEnumModules || !pfnGetFileNameEx || !pfnGetBaseName || !pfnGetInformation)
	{
		ErrorManagerLogTo("", "Unable to load psapi library");
		goto Failed;
	}
	if (!pfnEnumModules(hProcess, ahModules, sizeof(ahModules), &dwNeeded))
	{
		ErrorManagerLogTo("", "Error enumerating modules using PSAPI:  error(%d)", GetLastError());
		goto Failed;
	}
	nModules = dwNeeded >> 2;
	if (nModules > 256)
	{
		ErrorManagerLogTo("", "PSAPI EnumProcessModules returned invalid number of modules");
		goto Failed;
	}
	ErrorManagerLogTo("", "\nEnumerate modules...");
	for (i = 0; i < nModules; i++)
	{
		if (!pfnGetInformation(hProcess, ahModules[i], &tInfo, sizeof(tInfo)))
		{
			ErrorManagerLogTo("", "ERROR: PSAPI GetModuleInformation (%d)", GetLastError());
			goto Failed;
		}
		if (!pfnGetFileNameEx(hProcess, ahModules[i], szPath, sizeof(szPath)))
		{
			ErrorManagerLogTo("", "ERROR: PSAPI GetModuleFileNameExA (%d)", GetLastError());
			goto Failed;
		}
		if (!pfnGetBaseName(hProcess, ahModules[i], szName, 255))
		{
			ErrorManagerLogTo("", "ERROR: PSAPI GetModuleBaseNameA (%d)", GetLastError());
			goto Failed;
		}
#line 1018
		ptModule = (ERRORMANAGERMODULE *)ErrorManagerAlloc(sizeof(ERRORMANAGERMODULE), D2_THIS_FILE, __LINE__, 0);
		for (k = 0; k < (int)(sizeof(ERRORMANAGERMODULE) / 4); k++)
			((DWORD *)ptModule)[k] = 0;
		strcpy(ptModule->szImagePath, szPath);
		strcpy(ptModule->szModuleName, szName);
		ptModule->dwBaseAddress = (DWORD)(INT_PTR)tInfo.lpBaseOfDll;
		ptModule->dwImageSize = tInfo.SizeOfImage;
		ptModule->ptNext = ptModules;
		ptModules = ptModule;
		ptPrev = NULL;
		while (ptModule && ptModule->ptNext && ptModule->dwBaseAddress > ptModule->ptNext->dwBaseAddress)
		{
			ptNext = ptModule->ptNext;
			if (ptModule == ptModules)
				ptModules = ptNext;
			else
				ptPrev->ptNext = ptNext;
			ptModule->ptNext = ptNext->ptNext;
			ptNext->ptNext = ptModule;
			ptPrev = ptNext;
		}
	}
	FreeLibrary(hLibrary);
	return ptModules;
Failed:
	FreeLibrary(hLibrary);
	ErrorManagerFreeModules(ptModules);
	return NULL;
}
