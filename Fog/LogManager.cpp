#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\Fog\\Src\\LogManager.cpp"
#include "FogLocal.h"
#include <stdio.h>
#include <string.h>
#include "Storm.h"
#include "FogLocalSafesock.h"
#include "FogStormTpl.h"
#include "D2Macros.h"

#define LOGMANAGER_FILES 12

BOOL __fastcall ErrorManagerGetModuleDir(char *pszPath, DWORD dwSize);
BOOL __fastcall SafesockCreateDirectories(const char *pszPath);
void __cdecl ErrorManagerLogTo(const char *pszLog, const char *pszFormat, ...);

namespace LogManager
{
struct Message : TSLinkedNode<Message>
{
	SYSTEMTIME m_tTime;
	char m_szLog[16];
	BOOL m_fTimestamp;
	const BYTE *m_pbData;
	UINT m_nBytes;
	BOOL m_fRelative;
	BOOL m_fContinue;
	UINT m_nLength;
	char m_szText[1];
};
} // namespace LogManager

using namespace LogManager;

static CCritSect sgtQueueLock;
static CCritSect sgtFileLock;
static TSList<Message> sgtMessages;
static char sgszLogPath[MAX_PATH] = "D2";
static BOOL s_Initialized;
static BOOL sgfStopThread;
static HANDLE sghLogThread;
static DWORD sgdwLogThreadId;
static int sgnMessages;
static UINT sgnMessageBytes;
static FILE *sgpLogFile[LOGMANAGER_FILES];
static char sgszLogNames[LOGMANAGER_FILES][256];
static DWORD sgdwLogCreateTick[LOGMANAGER_FILES];
static DWORD sgdwLogUsed[LOGMANAGER_FILES];
static DWORD sgdwLogRotateTick;
static DWORD sgdwLogCleanTick;

static DWORD WINAPI LogManagerThread(LPVOID pParam);

void __fastcall LogManagerStart(void)
{
	sgfStopThread = FALSE;
	sghLogThread = CreateThread(NULL, 0, LogManagerThread, NULL, 0, &sgdwLogThreadId);
	s_Initialized = TRUE;
}

void __fastcall LogManagerStop(void)
{
	sgfStopThread = TRUE;
	WaitForSingleObject(sghLogThread, 30000);
	CloseHandle(sghLogThread);
	sgtQueueLock.Enter(TRUE);
	sgtMessages.DeleteAll();
	sgnMessages = 0;
	sgnMessageBytes = 0;
	sghLogThread = NULL;
	sgdwLogThreadId = 0;
	s_Initialized = FALSE;
	sgfStopThread = FALSE;
	sgtQueueLock.Leave(TRUE);
}

static __inline void LogManagerCreateLogDir(char *pszDir)
{
	pszDir[0] = 0;
	if (ErrorManagerGetModuleDir(pszDir, MAX_PATH))
	{
		SStrAppend(pszDir, "\\", MAX_PATH);
		SafesockCreateDirectories(pszDir);
	}
}

void __fastcall LogManagerSetLogName(const char *pszName)
{
	char szDir[MAX_PATH];

	LogManagerCreateLogDir(szDir);
	SStrPrintf(sgszLogPath, MAX_PATH, "%s%s", szDir, pszName);
}

static __inline void LogManagerCloseLog(const char *pszLog)
{
	int i;

	for (i = 0; i < LOGMANAGER_FILES; i++)
	{
		if (sgpLogFile[i] && !strcmp(sgszLogNames[i], pszLog))
		{
			fclose(sgpLogFile[i]);
			sgpLogFile[i] = NULL;
			sgszLogNames[i][0] = 0;
			return;
		}
	}
}

static __inline FILE *LogManagerOpenDated(const char *pszLog, const char *pszMode)
{
	SYSTEMTIME tTime;
	char szPath[MAX_PATH];

	GetLocalTime(&tTime);
	SStrPrintf(szPath, MAX_PATH, "%s%s%02d%02d%02d.txt", sgszLogPath, pszLog, tTime.wYear % 100, tTime.wMonth, tTime.wDay);
	return fopen(szPath, pszMode);
}

long __fastcall LogManagerGetLogSize(const char *pszLog)
{
	FILE *pFile;
	long nSize;

	sgtFileLock.Enter(TRUE);
	LogManagerCloseLog(pszLog);
	nSize = 0;
	pFile = LogManagerOpenDated(pszLog, "r");
	if (pFile)
	{
		fseek(pFile, 0, SEEK_END);
		nSize = ftell(pFile);
		fclose(pFile);
	}
	sgtFileLock.Leave(TRUE);
	return nSize;
}

char *__fastcall LogManagerReadLog(const char *pszLog, long nStart, long nEnd)
{
	FILE *pFile;
	char *pBuffer;
	long nLength;

	nLength = nEnd - nStart;
	pBuffer = (char *)D2ALLOC2(nLength + 1);
	memset(pBuffer, 0, nLength + 1);
	sgtFileLock.Enter(TRUE);
	LogManagerCloseLog(pszLog);
	pFile = LogManagerOpenDated(pszLog, "r");
	if (pFile)
	{
		if (!fseek(pFile, nStart, SEEK_SET))
			fread(pBuffer, 1, nLength, pFile);
		fclose(pFile);
	}
	sgtFileLock.Leave(TRUE);
	return pBuffer;
}

static void __fastcall LogManagerQueue(const char *pszLog, BOOL fTimestamp, BOOL fNewline, const char *pszFormat, va_list pArgs);

#line 225
void __cdecl ErrorManagerLog(const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue("", TRUE, TRUE, format, pArgs);
}

#line 242
void __cdecl ErrorManagerLogTo(const char *pszLog, const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue(pszLog ? pszLog : "", TRUE, TRUE, format, pArgs);
}

#line 261
void __cdecl ErrorManagerLogToPart(const char *pszLog, const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue(pszLog ? pszLog : "", TRUE, FALSE, format, pArgs);
}

#line 280
void __cdecl ErrorManagerLogText(const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue("", FALSE, FALSE, format, pArgs);
}

#line 297
void __cdecl ErrorManagerLogTextTo(const char *pszLog, const char *format, ...)
{
	va_list pArgs;

	D2ASSERT(format);
	va_start(pArgs, format);
	LogManagerQueue(pszLog ? pszLog : "", FALSE, FALSE, format, pArgs);
}

void __cdecl ErrorManagerLogHex(const char *pszLog, const char *pszPrefix, const void *pData, UINT nBytes, BOOL fRelative, BOOL fContinue)
{
	Message *printMsg;
	UINT nLength;

	if (sgfStopThread || !s_Initialized)
		return;
	nLength = SStrLen(pszPrefix);
	sgtQueueLock.Enter(TRUE);
	printMsg = sgtMessages.NewNode(0, nLength + 1, 0);
	sgtQueueLock.Leave(TRUE);
	SStrCopy(printMsg->m_szText, pszPrefix, 2147483647);
	printMsg->m_nLength = nLength + 1;
	SStrCopy(printMsg->m_szLog, pszLog, sizeof(printMsg->m_szLog));
	GetLocalTime(&printMsg->m_tTime);
	printMsg->m_fTimestamp = TRUE;
	printMsg->m_pbData = (const BYTE *)pData;
	printMsg->m_nBytes = nBytes;
	printMsg->m_fRelative = fRelative;
	printMsg->m_fContinue = fContinue;
	sgtQueueLock.Enter(TRUE);
	sgtMessages.LinkNode(printMsg, LINK_BEFORE, NULL);
	sgnMessages++;
	sgnMessageBytes += printMsg->m_nLength;
	sgtQueueLock.Leave(TRUE);
}

#line 354
void __fastcall ErrorManagerCloseLogs(void)
{
	DWORD dwStart;
	Message *ptHead;
	int i;

	D2ASSERT(s_Initialized);
	dwStart = GetTickCount();
	while (GetTickCount() - dwStart < 1000)
	{
		sgtQueueLock.Enter(TRUE);
		ptHead = sgtMessages.Head();
		sgtQueueLock.Leave(TRUE);
		if (!ptHead)
			break;
		Sleep(50);
	}
	for (i = 0; i < LOGMANAGER_FILES; i++)
	{
		sgtFileLock.Enter(TRUE);
		if (sgpLogFile[i])
		{
			fclose(sgpLogFile[i]);
			sgpLogFile[i] = NULL;
			sgszLogNames[i][0] = 0;
		}
		sgtFileLock.Leave(TRUE);
	}
}

void __fastcall LogManagerRotateLogs(void);
void __fastcall LogManagerCleanLogs(void);
static FILE *__fastcall ErrorManagerOpenLog(const char *pszLog, int *pnSlot);
void __fastcall LogManagerWriteHex(Message *printMsg);

void __fastcall ErrorManagerRotateLogs(void)
{
	sgtFileLock.Enter(TRUE);
	LogManagerRotateLogs();
	sgtFileLock.Leave(TRUE);
}

static DWORD WINAPI LogManagerThread(LPVOID pParam)
{
	DWORD dwStopTick;
	DWORD dwSleep;
	Message *printMsg;
	FILE *pFile;
	int nSlot;

	dwStopTick = 0;
	for (;;)
	{
		sgtQueueLock.Enter(TRUE);
		printMsg = sgtMessages.Head();
		if (printMsg)
		{
			sgtMessages.UnlinkNode(printMsg);
			sgnMessages--;
			sgnMessageBytes -= printMsg->m_nLength;
		}
		sgtQueueLock.Leave(TRUE);
		if (sgfStopThread)
		{
			if (!dwStopTick)
				dwStopTick = GetTickCount();
			if (!printMsg || GetTickCount() - dwStopTick >= 15000)
				break;
		}
		dwSleep = 0;
		if (!printMsg)
			dwSleep = 50;
		else
		{
			sgtFileLock.Enter(TRUE);
			if (!printMsg->m_pbData)
			{
				pFile = ErrorManagerOpenLog(printMsg->m_szLog, &nSlot);
				if (pFile)
				{
					if (printMsg->m_fTimestamp)
						fprintf(pFile, "%02d:%02d:%02d.%03d  ", printMsg->m_tTime.wHour, printMsg->m_tTime.wMinute, printMsg->m_tTime.wSecond, printMsg->m_tTime.wMilliseconds);
					fwrite(printMsg->m_szText, SStrLen(printMsg->m_szText), 1, pFile);
					sgdwLogUsed[nSlot] = GetTickCount();
				}
			}
			else
				LogManagerWriteHex(printMsg);
			sgtFileLock.Leave(TRUE);
			delete printMsg;
		}
		if (!sgfStopThread)
		{
			Sleep(dwSleep);
			sgtFileLock.Enter(TRUE);
			LogManagerRotateLogs();
			LogManagerCleanLogs();
			sgtFileLock.Leave(TRUE);
		}
	}
	return TRUE;
}

static void __fastcall LogManagerQueue(const char *pszLog, BOOL fTimestamp, BOOL fNewline, const char *pszFormat, va_list pArgs)
{
	char szText[4096];
	Message *printMsg;
	char *pszEnd;
	UINT nLength;

	if (sgfStopThread || !s_Initialized)
		return;
	_vsnprintf(szText, sizeof(szText), pszFormat, pArgs);
	szText[sizeof(szText) - 1] = 0;
	nLength = SStrLen(szText);
	sgtQueueLock.Enter(TRUE);
	printMsg = sgtMessages.NewNode(0, nLength + 1, 0);
	sgtQueueLock.Leave(TRUE);
	pszEnd = printMsg->m_szText;
	pszEnd += SStrCopy(pszEnd, szText, 2147483647);
	if (fNewline == TRUE)
		SStrCopy(pszEnd, "\n", 2147483647);
	printMsg->m_nLength = nLength + 1;
	SStrCopy(printMsg->m_szLog, pszLog, sizeof(printMsg->m_szLog));
	GetLocalTime(&printMsg->m_tTime);
	printMsg->m_fTimestamp = fTimestamp == TRUE;
	printMsg->m_pbData = NULL;
	sgtQueueLock.Enter(TRUE);
	sgtMessages.LinkNode(printMsg, LINK_BEFORE, NULL);
	sgnMessages++;
	sgnMessageBytes += printMsg->m_nLength;
	sgtQueueLock.Leave(TRUE);
}

static FILE *__fastcall ErrorManagerOpenLog(const char *pszLog, int *pnSlot)
{
	SYSTEMTIME tTime;
	char szPath[MAX_PATH];
	FILE *pFile;
	DWORD dwNow;
	int nSlot;
	int i;

	dwNow = GetTickCount();
	pFile = NULL;
	for (i = 0; i < LOGMANAGER_FILES; i++)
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
		for (i = 0; i < LOGMANAGER_FILES; i++)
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
		SStrPrintf(szPath, MAX_PATH, "%s%s%02d%02d%02d.txt", sgszLogPath, pszLog, tTime.wYear % 100, tTime.wMonth, tTime.wDay);
		pFile = fopen(szPath, "a");
		sgpLogFile[i] = pFile;
		sgdwLogCreateTick[i] = dwNow;
		sgdwLogUsed[i] = dwNow;
	}
	if (pFile && pnSlot)
		*pnSlot = i;
	return pFile;
}

void __fastcall LogManagerWriteHex(Message *printMsg)
{
	SYSTEMTIME tTime;
	char szTime[32];
	char szBlank[32];
	char szLine[256];
	const BYTE *pbData;
	FILE *pFile;
	BOOL fFirst;
	UINT nBytes;
	UINT nLine;
	UINT nLength;
	UINT i;
	UINT j;
	BYTE c;
	int nSlot;

	pFile = ErrorManagerOpenLog(printMsg->m_szLog, &nSlot);
	if (!pFile)
		return;
	GetLocalTime(&tTime);
	SStrPrintf(szTime, sizeof(szTime), "%02d:%02d:%02d.%03d  ", tTime.wHour, tTime.wMinute, tTime.wSecond, tTime.wMilliseconds);
	SStrCopy(szBlank, "              ", sizeof(szBlank));
	pbData = printMsg->m_pbData;
	nBytes = printMsg->m_nBytes;
	fFirst = TRUE;
	while (nBytes > 0)
	{
		fprintf(pFile, printMsg->m_fRelative ? "%s%s%04X:" : "%s%s%08X:", fFirst ? szTime : szBlank, printMsg->m_szText, printMsg->m_fRelative ? pbData - printMsg->m_pbData : (INT_PTR)pbData);
		fFirst = FALSE;
		nLine = (int)nBytes < 16 ? nBytes : 16;
		szLine[0] = 0;
		if (IsBadReadPtr(pbData, nLine))
		{
			SStrCopy(szLine, "<unreadable>", 2147483647);
			if (!printMsg->m_fContinue)
			{
				fprintf(pFile, "%s\n", szLine);
				break;
			}
		}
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
}

void __fastcall LogManagerRotateLogs(void)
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

	fFork = FALSE;
	szDir[0] = 0;
	if (!sgdwLogRotateTick)
		sgdwLogRotateTick = GetTickCount();
	if (GetTickCount() - sgdwLogRotateTick > 500)
	{
		sgdwLogRotateTick = GetTickCount();
		LogManagerCreateLogDir(szDir);
		SStrPrintf(szPath, MAX_PATH, "%sforklogs", szDir);
		if (GetFileAttributesA(szPath) != (DWORD)-1)
		{
			fFork = TRUE;
			RemoveDirectoryA(szPath);
			DeleteFileA(szPath);
		}
	}
	dwNow = GetTickCount();
	for (i = 0; i < LOGMANAGER_FILES; i++)
	{
		if (sgpLogFile[i] && (dwNow - sgdwLogCreateTick[i] > 15000 || dwNow - sgdwLogUsed[i] > 5000 || fFork))
		{
			fclose(sgpLogFile[i]);
			sgpLogFile[i] = NULL;
			sgszLogNames[i][0] = 0;
		}
	}
	if (fFork)
	{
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
	}
}

void __fastcall CleanBackupFile(const FILETIME *ptNow, const char *pszPath);

void __fastcall LogManagerCleanLogs(void)
{
	FILETIME tNow;
	SYSTEMTIME tTime;
	char szDir[MAX_PATH];
	WIN32_FIND_DATAA tFind;
	char szPath[MAX_PATH];
	char szMask[MAX_PATH];
	HANDLE hFind;

	if (sgdwLogCleanTick && GetTickCount() - sgdwLogCleanTick < 86400000)
		return;
	sgdwLogCleanTick = GetTickCount();
	sgtFileLock.Leave(TRUE);
	ErrorManagerCloseLogs();
	sgtFileLock.Enter(TRUE);
	GetLocalTime(&tTime);
	SystemTimeToFileTime(&tTime, &tNow);
	LogManagerCreateLogDir(szDir);
	SStrPrintf(szMask, MAX_PATH, "%sd2*.txt", szDir);
	hFind = FindFirstFileA(szMask, &tFind);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			SStrPrintf(szPath, MAX_PATH, "%s%s", szDir, tFind.cFileName);
			CleanBackupFile(&tNow, szPath);
		} while (FindNextFileA(hFind, &tFind));
		FindClose(hFind);
	}
}

void __fastcall CleanBackupFile(const FILETIME *ptNow, const char *pszPath)
{
	int nYear;
	int nMonth;
	int nDay;
	FILETIME tFile;
	SYSTEMTIME tTime;
	int nOffset;

	nOffset = SStrLen(pszPath) - 10;
	if (nOffset <= 0)
		return;
	sscanf(pszPath + nOffset, "%2d%2d%2d", &nYear, &nMonth, &nDay);
	memset(&tTime, 0, sizeof(tTime));
	if (nYear > 90)
		tTime.wYear = nYear + 1900;
	else
		tTime.wYear = nYear + 2000;
	tTime.wMonth = nMonth;
	tTime.wDay = nDay;
	SystemTimeToFileTime(&tTime, &tFile);
	if (ptNow->dwHighDateTime >= tFile.dwHighDateTime && ptNow->dwHighDateTime - tFile.dwHighDateTime >= 1006)
	{
		ErrorManagerLogTo("", "CleanBackupFile: deleting %s", pszPath);
		DeleteFileA(pszPath);
	}
}
