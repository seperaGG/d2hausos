#define D2_THIS_FILE "C:\\D2\\Source\\Fog\\Src\\Exceptions.cpp"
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

void __cdecl ErrorManagerLog(const char *pszFormat, ...);
void __fastcall ErrorManagerCloseLogs(void);
void __cdecl ErrorManagerReport(int nLevel, const char *pszFile, int nLine, const char *pszFormat, ...);
void __fastcall CriticalSectionTimerDump(void);
void __fastcall sDumpStack(HANDLE hThread);
void __fastcall SafesockGetModuleDirectory(char *pszPath, DWORD dwSize);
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
static BOOL sgfStackDumpReady = 0;
static HANDLE sghStackDumpEvent = 0;
static HANDLE sghStackDumpThread = 0;
static BOOL sgfStackDumpDone = 0;

struct ERRORMANAGERMODULE
{
 	char		szImagePath[260];
 	char		szModuleName[256];
 	DWORD		dwBaseAddress;
 	DWORD		dwImageSize;
 	ERRORMANAGERMODULE	*ptNext;
};

BOOL __fastcall ErrorManagerCrashReport(HANDLE hThread, CONTEXT *ptContext);

void __cdecl ErrorManagerSeTranslator(unsigned int nCode, EXCEPTION_POINTERS *ptException)
{
	HANDLE hThread;

	DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &hThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
	ErrorManagerCrashReport(hThread, ptException->ContextRecord);
	CloseHandle(hThread);
}

DWORD WINAPI ErrorManagerWatchdog(void *pParam)
{
	CONTEXT tContext;
	int i;

	WaitForSingleObject(sghStackDumpEvent, INFINITE);
	CloseHandle(sghStackDumpEvent);
	if (SuspendThread(sghStackDumpThread) == (DWORD)-1)
		printf("SuspendThread(): gle = %lu\n", GetLastError());
	else
	{
		FogErrorManagerLog("Suspended Victim Thread...");
		for (i = 0; i < (int)(sizeof(tContext) / 4); i++)
			((DWORD *)&tContext)[i] = 0;
		tContext.ContextFlags = CONTEXT_FULL;
		if (!GetThreadContext(sghStackDumpThread, &tContext))
			printf("GetThreadContext(): gle = %lu\n", GetLastError());
		else
			ErrorManagerCrashReport(sghStackDumpThread, &tContext);
	}
	sgfStackDumpDone++;
	Sleep(100);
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
		FogErrorManagerLog("Missing imagehlp.dll.  Can't generate better stack crawls!");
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
		FogErrorManagerLog("Missing functions in imagehlp.dll.  Can't generate better stack crawls!");
		return FALSE;
	}
	sgfStackDumpReady = TRUE;
	FogErrorManagerLog("imagehlp.dll loaded for better stack crawls.");
	sghStackDumpEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
	CreateThread(NULL, 0, ErrorManagerWatchdog, NULL, 0, &dwThreadId);
	return TRUE;
}

extern __inline void __fastcall sDumpStack(HANDLE hThread)
{
	DWORD dwNoStackDump;

	dwNoStackDump = 0;
	SRegLoadValue("Diablo II", "NoStackDump", 0, &dwNoStackDump);
	if (dwNoStackDump)
	{
		FogErrorManagerLog("sDumpStack: Stack dump turned off in registry");
		return;
	}
	if (!sgfStackDumpReady)
	{
		FogErrorManagerLog("sDumpStack: imagehlp.dll not loaded");
		return;
	}
	FogErrorManagerLog("\nImageHelp Stack Crawl:");
	if (!hThread)
		DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &sghStackDumpThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
	else
		sghStackDumpThread = hThread;
	SetEvent(sghStackDumpEvent);
	SetThreadPriority(sghStackDumpThread, THREAD_PRIORITY_IDLE);
	while (!sgfStackDumpDone)
		Sleep(10);
	SetThreadPriority(sghStackDumpThread, THREAD_PRIORITY_NORMAL);
	CloseHandle(sghStackDumpThread);
}

void __cdecl ErrorManagerArgh(const char *pszFormat, ...)
{
	char szFile[256];
	char szDirectory[256];
	char szText[4096];
	va_list pArgs;
	FILE *pFile;

	if (!pszFormat)
		return;
	va_start(pArgs, pszFormat);
	_vsnprintf(szText, sizeof(szText), pszFormat, pArgs);
	szText[sizeof(szText) - 1] = 0;
	SafesockGetModuleDirectory(szDirectory, sizeof(szDirectory));
	sprintf(szFile, "%s%s", szDirectory, "argh.txt");
	pFile = fopen(szFile, "a");
	if (pFile)
	{
		fprintf(pFile, "%s", szText);
		fclose(pFile);
	}
}

void __fastcall ErrorManagerArghHex(const char *pszPrefix, const void *pData, UINT nBytes)
{
	SYSTEMTIME tTime;
	char szTime[32];
	char szBlank[32];
	char szLine[256];
	const BYTE *pbData;
	BOOL fFirst;
	UINT nLine;
	UINT nLength;
	UINT i;
	UINT j;
	BYTE c;

	GetLocalTime(&tTime);
	SStrPrintf(szTime, sizeof(szTime), "%02d:%02d:%02d.%03d  ", tTime.wHour, tTime.wMinute, tTime.wSecond, tTime.wMilliseconds);
	SStrCopy(szBlank, "              ", sizeof(szBlank));
	pbData = (const BYTE *)pData;
	fFirst = TRUE;
	while (nBytes > 0)
	{
		ErrorManagerArgh("%s%s%08x:", fFirst ? szTime : szBlank, pszPrefix, pbData);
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
		ErrorManagerArgh("%s\n", szLine);
		pbData += nLine;
		nBytes -= nLine;
	}
}

void __fastcall ErrorManagerDumpThread(HANDLE hThread)
{
	CONTEXT tContext;

	ErrorManagerArgh("Dumping stack for thread handle: %08x\n", hThread);
	CriticalSectionTimerDump();
	memset(&tContext, 0, sizeof(tContext));
	tContext.ContextFlags = CONTEXT_FULL;
	GetThreadContext(hThread, &tContext);
	ErrorManagerArgh("Stack bytes:\n");
	ErrorManagerArghHex("", (void *)tContext.Esp, 16384);
	ErrorManagerArgh("Code bytes:\n");
	ErrorManagerArghHex("", (void *)tContext.Eip, 16);
	sDumpStack(hThread);
	ErrorManagerCloseLogs();
}

void __fastcall ErrorManagerDeadlockDump(HANDLE hThread)
{
	FogErrorManagerLog("Dumping stack for thread handle: %08x", hThread);
	CriticalSectionTimerDump();
#line 443
	ErrorManagerReport(1, D2_THIS_FILE, __LINE__, "Deadlock Detected");
	sDumpStack(hThread);
	ErrorManagerCloseLogs();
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
#line 681
		ErrorManagerFree(ptModule, D2_THIS_FILE, __LINE__, 0);
		ptModule = ptNext;
	}
}

static ERRORMANAGERMODULE * __fastcall ErrorManagerListModulesToolhelp(DWORD dwProcessId);
static ERRORMANAGERMODULE * __fastcall ErrorManagerListModulesPsapi(DWORD dwProcessId, HANDLE hProcess);
static __inline ERRORMANAGERMODULE *ErrorManagerListModules(DWORD dwProcessId, HANDLE hProcess)
{
	ERRORMANAGERMODULE *ptModules;

	ptModules = ErrorManagerListModulesToolhelp(dwProcessId);
	if (!ptModules)
		ptModules = ErrorManagerListModulesPsapi(dwProcessId, hProcess);
	return ptModules;
}
static DWORD WINAPI ErrorManagerGetModuleBase(HANDLE hProcess, DWORD dwAddress);
static int __fastcall ErrorManagerDescribeAddress(HANDLE hProcess, DWORD dwAddress, char *pszOut);

BOOL __fastcall ErrorManagerCrashReport(HANDLE hThread, CONTEXT *ptContext)
{
	STACKFRAME tFrame;
	char szPath[512];
	char szModule[256];
	char szSymbolPath[4096];
	char *pszSearch;
	char szDescription[4096];
	ERRORMANAGERMODULE *ptModules;
	ERRORMANAGERMODULE *ptModule;
	ERRORMANAGERMODULE *ptNext;
	HANDLE hProcess;
	int nLength;
	int i;

	hProcess = GetCurrentProcess();
	szSymbolPath[0] = 0;
	if (GetCurrentDirectoryA(sizeof(szPath), szPath))
	{
		strcat(szSymbolPath, szPath);
		strcat(szSymbolPath, ";");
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
			strcat(szSymbolPath, szPath);
			strcat(szSymbolPath, ";");
		}
	}
	if (GetEnvironmentVariableA("_NT_SYMBOL_PATH", szPath, sizeof(szPath)))
	{
		strcat(szSymbolPath, szPath);
		strcat(szSymbolPath, ";");
	}
	if (GetEnvironmentVariableA("_NT_ALTERNATE_SYMBOL_PATH", szPath, sizeof(szPath)))
	{
		strcat(szSymbolPath, szPath);
		strcat(szSymbolPath, ";");
	}
	if (GetEnvironmentVariableA("SYSTEMROOT", szPath, sizeof(szPath)))
	{
		strcat(szSymbolPath, szPath);
		strcat(szSymbolPath, ";");
	}
	nLength = strlen(szSymbolPath);
	if (nLength)
	{
		szSymbolPath[nLength - 1] = 0;
		FogErrorManagerLog("User defined symbols path: %s", szSymbolPath);
	}
	else
		FogErrorManagerLog("Unable to generate symbols search path");
	pszSearch = szSymbolPath[0] ? szSymbolPath : NULL;
	if (!sgpfnSymInitialize(hProcess, pszSearch, FALSE))
		FogErrorManagerLog("SymInitialize(): gle = %lu", GetLastError());
	else
	{
		sgpfnSymSetOptions(sgpfnSymGetOptions() | SYMOPT_LOAD_LINES);
		i = GetCurrentProcessId();
		ptModules = ErrorManagerListModules(i, hProcess);
		for (ptModule = ptModules; ptModule; ptModule = ptModule->ptNext)
			FogErrorManagerLog("    Base:%08lXh  Size:%7lXh  Name:%-15.15s  Path:%s", ptModule->dwBaseAddress, ptModule->dwImageSize, ptModule->szModuleName, ptModule->szImagePath);
		FogErrorManagerLog("\nLoad symbols...");
		ptModule = ptModules;
		while (ptModule)
		{
			ptNext = ptModule->ptNext;
			strcpy(szPath, ptModule->szImagePath);
			strcpy(szModule, ptModule->szModuleName);
			if (!sgpfnSymLoadModule(hProcess, NULL, szPath, szModule, ptModule->dwBaseAddress, ptModule->dwImageSize))
				FogErrorManagerLog("Error (%d) loading symbols for '%s'", GetLastError(), szModule);
			else
				FogErrorManagerLog("Symbols Loaded for '%s'", szModule);
			ptModule = ptNext;
		}
		ErrorManagerFreeModules(ptModules);
		ErrorManagerCloseLogs();
		for (i = 0; i < (int)(sizeof(tFrame) / 4); i++)
			((DWORD *)&tFrame)[i] = 0;
		tFrame.AddrPC.Offset = ptContext->Eip;
		tFrame.AddrPC.Mode = AddrModeFlat;
		tFrame.AddrStack.Mode = AddrModeFlat;
		tFrame.AddrStack.Offset = ptContext->Esp;
		tFrame.AddrFrame.Offset = ptContext->Ebp;
		tFrame.AddrFrame.Mode = AddrModeFlat;
		FogErrorManagerLog("\nStack Crawl:");
		ErrorManagerCloseLogs();
		for (i = 0; i < 512; i++)
		{
			if (!sgpfnStackWalk(IMAGE_FILE_MACHINE_I386, hProcess, hThread, &tFrame, ptContext, NULL, sgpfnSymFunctionTableAccess, ErrorManagerGetModuleBase, NULL))
			{
				FogErrorManagerLog("Stack walk error: %d\n", GetLastError());
				ErrorManagerCloseLogs();
				break;
			}
			if (i > 1)
			{
				FogErrorManagerLog("%3d  %c%c  addr:%08lx  ret:%08lx  frame:%08lx  stack:%08lx", i - 1, tFrame.Far ? 'F' : '.', tFrame.Virtual ? 'V' : '.', tFrame.AddrPC.Offset, tFrame.AddrReturn.Offset, tFrame.AddrFrame.Offset, tFrame.AddrStack.Offset);
				if (tFrame.AddrPC.Offset && ErrorManagerDescribeAddress(hProcess, tFrame.AddrPC.Offset, szDescription))
					FogErrorManagerLog("%s", szDescription);
				ErrorManagerCloseLogs();
			}
		}
		FogErrorManagerLog("%d frames dumped", i);
		ErrorManagerCloseLogs();
	}
	ResumeThread(hThread);
	sgpfnSymCleanup(hProcess);
	return TRUE;
}

static DWORD WINAPI ErrorManagerGetModuleBase(HANDLE hProcess, DWORD dwAddress)
{
	MEMORY_BASIC_INFORMATION tMemory;
	char szFile[MAX_PATH];
	IMAGEHLP_MODULE tModule;
	DWORD dwLength;
	HANDLE hFile;

	if (!sgfStackDumpReady)
	{
		FogErrorManagerLog("DumpStack: imagehlp.dll not loaded");
		return 0;
	}
	tModule.SizeOfStruct = sizeof(tModule);
	if (sgpfnSymGetModuleInfo(hProcess, dwAddress, &tModule))
		return tModule.BaseOfImage;
	if (!(!VirtualQueryEx(hProcess, (void *)(INT_PTR)dwAddress, &tMemory, sizeof(tMemory)))) {
		dwLength = GetModuleFileNameA((HMODULE)tMemory.AllocationBase, szFile, sizeof(szFile));
		hFile = NULL;
		if (dwLength)
			hFile = CreateFileA(szFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
		sgpfnSymLoadModule(hProcess, hFile, dwLength ? szFile : NULL, NULL, (DWORD)(INT_PTR)tMemory.AllocationBase, 0);
		return (DWORD)(INT_PTR)tMemory.AllocationBase; }
	return 0;
}

static int __fastcall ErrorManagerDescribeAddress(HANDLE hProcess, DWORD dwAddress, char *pszOut)
{
	BYTE abSymbol[284];
	IMAGEHLP_SYMBOL *ptSymbol;
	IMAGEHLP_MODULE tModule;
	IMAGEHLP_LINE tLine;
	DWORD dwDisplacement;
	char *pszText;
	char *pszSlash;
	int i;

	ptSymbol = (IMAGEHLP_SYMBOL *)abSymbol;
	for (i = 0; i < 71; i++)
		((DWORD *)abSymbol)[i] = 0;
	ptSymbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
	for (i = 0; i < 143; i++)
		((DWORD *)&tModule)[i] = 0;
	ptSymbol->Address = dwAddress;
	ptSymbol->MaxNameLength = MAX_PATH;
	tModule.SizeOfStruct = sizeof(tModule);
	pszText = pszOut + wsprintfA(pszOut, "0x%08X ", dwAddress);
	if (sgpfnSymGetModuleInfo(hProcess, dwAddress, &tModule))
	{
		pszSlash = strrchr(tModule.ImageName, '\\');
		pszText += wsprintfA(pszText, "%s: ", pszSlash ? pszSlash + 1 : tModule.ImageName);
	}
	else
		pszText += wsprintfA(pszText, "<unknown module>: ");
	if (sgpfnSymGetSymFromAddr(hProcess, dwAddress, &dwDisplacement, ptSymbol))
	{
		if (!dwDisplacement)
			pszText += wsprintfA(pszText, "%s", ptSymbol->Name);
		else
			pszText += wsprintfA(pszText, "%s + %d bytes", ptSymbol->Name, dwDisplacement);
		memset(&tLine, 0, sizeof(tLine));
		tLine.SizeOfStruct = sizeof(tLine);
		if (!sgfStackDumpReady)
			FogErrorManagerLog("DumpStack: imagehlp.dll not loaded");
		else if (sgpfnSymGetLineFromAddr)
		{
			i = 0;
			while (!sgpfnSymGetLineFromAddr(hProcess, dwAddress - i, &dwDisplacement, &tLine))
			{
				i++;
				if (i == 100)
					return pszText - pszOut;
			}
			if (i)
				dwDisplacement = i;
			pszText += wsprintfA(pszText, "\n\t\t%s, Line %d", tLine.FileName, tLine.LineNumber);
			if (dwDisplacement)
				pszText += wsprintfA(pszText, " + %d bytes", dwDisplacement);
		}
	}
	else
	{
		FogErrorManagerLog("GetLastError: %d", GetLastError());
		pszText += wsprintfA(pszText, "<unknown symbol>");
	}
	return pszText - pszOut;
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
		FogErrorManagerLog("Unable to load toolhelp library");
		return NULL;
	}
	hSnapshot = pfnCreateSnapshot(TH32CS_SNAPMODULE, dwProcessId);
	if (hSnapshot == INVALID_HANDLE_VALUE)
	{
		FogErrorManagerLog("Unable to get toolhelp snapshot");
		return NULL;
	}
	FogErrorManagerLog("Enumerate modules...");
	if (pfnModuleFirst(hSnapshot, &tEntry))
	{
		do
		{
#line 773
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
		FogErrorManagerLog("Unable to load psapi library");
		goto Failed;
	}
	if (!pfnEnumModules(hProcess, ahModules, sizeof(ahModules), &dwNeeded))
	{
		FogErrorManagerLog("Error enumerating modules using PSAPI:  error(%d)", GetLastError());
		goto Failed;
	}
	nModules = dwNeeded >> 2;
	if (nModules > 256)
	{
		FogErrorManagerLog("PSAPI EnumProcessModules returned invalid number of modules");
		goto Failed;
	}
	FogErrorManagerLog("\nEnumerate modules...");
	for (i = 0; i < nModules; i++)
	{
		if (!pfnGetInformation(hProcess, ahModules[i], &tInfo, sizeof(tInfo)))
			goto InformationFailed;
		if (!pfnGetFileNameEx(hProcess, ahModules[i], szPath, sizeof(szPath)))
			goto FileNameFailed;
		if (!pfnGetBaseName(hProcess, ahModules[i], szName, 255))
			goto BaseNameFailed;
#line 901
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
InformationFailed:
	FogErrorManagerLog("ERROR: PSAPI GetModuleInformation (%d)", GetLastError());
	goto Failed;
FileNameFailed:
	FogErrorManagerLog("ERROR: PSAPI GetModuleFileNameExA (%d)", GetLastError());
	goto Failed;
BaseNameFailed:
	FogErrorManagerLog("ERROR: PSAPI GetModuleBaseNameA (%d)", GetLastError());
Failed:
	FreeLibrary(hLibrary);
	ErrorManagerFreeModules(ptModules);
	return NULL;
}
