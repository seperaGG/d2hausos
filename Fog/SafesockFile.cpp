#include "FogLocal.h"
#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Storm.h"
#include "FogLocalSafesock.h"
#include "Safesock.h"

void __cdecl ErrorManagerLog(const char *pszFormat, ...);

static DWORD sgdwFileOption = 0;

void __stdcall FogNothing10179(void *pUnused)
{
}

void __fastcall SafesockSetFileOptions(DWORD dwOption, DWORD dwOption2)
{
	DWORD dwValue2;
	DWORD dwValue;

	SFileSetBasePath(".\\");
	SFileEnableDirectAccess(dwOption);
	SFileSetIoErrorMode(0, 0);
	SFileEnableSeekOptimization(dwOption2);
	sgdwFileOption = dwOption;
	dwValue2 = 32768;
	StormSetOption(2, &dwValue2, sizeof(dwValue2));
	dwValue = 1;
	StormSetOption(1, &dwValue, sizeof(dwValue));
	StormSetOption(3, &dwValue, sizeof(dwValue));
}

BOOL __fastcall SafesockOpenStormFile(const char *pszFileName, HANDLE *phFile)
{
	return SFileOpenFile(pszFileName, phFile);
}

BOOL __fastcall SafesockCloseStormFile(HANDLE hFile)
{
	return SFileCloseFile(hFile);
}

BOOL __fastcall SafesockReadStormFile(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, OVERLAPPED *ptOverlapped, FILECALLBACK *ptCallback, int nPriority)
{
	return SFileReadFileEx2(hFile, pBuffer, dwBytes, pdwRead, ptOverlapped, nPriority, ptCallback);
}

DWORD __fastcall SafesockGetStormFileSize(HANDLE hFile, DWORD *pdwFileSizeHigh)
{
	return SFileGetFileSize(hFile, pdwFileSizeHigh);
}

DWORD __fastcall SafesockSetStormFilePointer(HANDLE hFile, LONG lDistance, LONG *plDistanceHigh, DWORD dwMethod)
{
	return SFileSetFilePointer(hFile, lDistance, plDistanceHigh, dwMethod);
}
HANDLE __fastcall SafesockCreateFile(LPCSTR pszFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile)
{
	return CreateFileA(pszFileName, dwDesiredAccess, dwShareMode, lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile);
}

BOOL __fastcall SafesockDeleteFile(LPCSTR pszFileName)
{
	return DeleteFileA(pszFileName);
}

BOOL __fastcall SafesockCloseHandle(HANDLE hObject)
{
	return CloseHandle(hObject);
}

BOOL __fastcall SafesockReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD dwToRead, LPDWORD lpdwRead, LPOVERLAPPED lpOverlapped)
{
	return ReadFile(hFile, lpBuffer, dwToRead, lpdwRead, lpOverlapped);
}

BOOL __fastcall SafesockWriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD dwToWrite, LPDWORD lpdwWritten, LPOVERLAPPED lpOverlapped)
{
	return WriteFile(hFile, lpBuffer, dwToWrite, lpdwWritten, lpOverlapped);
}

DWORD __fastcall SafesockSetFilePointer(HANDLE hFile, LONG lDistance, PLONG plDistanceHigh, DWORD dwMoveMethod)
{
	return SetFilePointer(hFile, lDistance, plDistanceHigh, dwMoveMethod);
}

BOOL __fastcall SafesockCreateDirectories(const char *pszPath)
{
	BOOL fResult;
	char szDirectory[MAX_PATH];
	const char *pszSlash;
	DWORD dwLength;
	DWORD dwError;

	fResult = TRUE;
	if (!pszPath || !*pszPath)
		return FALSE;
	pszSlash = SStrChr(pszPath + 1, '\\');
	while (pszSlash)
	{
		dwLength = pszSlash - pszPath;
		if (dwLength >= MAX_PATH)
		{
			fResult = FALSE;
			break;
		}
		memcpy(szDirectory, pszPath, dwLength);
		szDirectory[dwLength] = 0;
		if (!CreateDirectoryA(szDirectory, NULL))
		{
			dwError = GetLastError();
			if ((dwError != ERROR_ALREADY_EXISTS && dwError != ERROR_ACCESS_DENIED) || !(GetFileAttributesA(szDirectory) & FILE_ATTRIBUTE_DIRECTORY))
			{
				fResult = FALSE;
				break;
			}
		}
		pszSlash = SStrChr(pszSlash + 1, '\\');
	}
	return fResult;
}

void __fastcall SafesockAddBackslash(char *pszPath, DWORD dwSize)
{
	DWORD dwLength;

	if (!pszPath || !dwSize)
		return;
	dwLength = SStrLen(pszPath);
	if (dwLength > 0 && pszPath[dwLength - 1] == '\\')
		return;
	if (dwLength + 1 < dwSize)
	{
		pszPath[dwLength] = '\\';
		pszPath[dwLength + 1] = 0;
	}
}

void __fastcall SafesockGetModuleDirectory(char *pszPath, DWORD dwSize)
{
	char *pszSlash;

	GetModuleFileNameA(NULL, pszPath, dwSize);
	pszPath[dwSize - 1] = 0;
	pszSlash = SStrChrR(pszPath, '\\');
	if (pszSlash)
		pszSlash[1] = 0;
}

void __fastcall SafesockGetInstallPath(char *pszPath, DWORD dwSize)
{
	if (!SRegLoadString("Diablo II", "InstallPath", 0, pszPath, dwSize))
		*pszPath = 0;
	if (GetFileAttributesA(pszPath) == (DWORD)-1)
		*pszPath = 0;
	if (!*pszPath)
	{
		SafesockGetModuleDirectory(pszPath, dwSize);
		SRegSaveString("Diablo II", "InstallPath", 0, pszPath);
	}
	SafesockAddBackslash(pszPath, dwSize);
}

BOOL __fastcall SafesockGetSavePath(char *pszPath, DWORD dwSize)
{
	if (!SRegLoadString("Diablo II", "Save Path", 0, pszPath, dwSize))
		*pszPath = 0;
	if (GetFileAttributesA(pszPath) == (DWORD)-1)
		*pszPath = 0;
	if (!*pszPath)
	{
		SafesockGetInstallPath(pszPath, dwSize);
		SStrAppend(pszPath, "Save\\", dwSize);
		SRegSaveString("Diablo II", "Save Path", 0, pszPath);
	}
	SafesockAddBackslash(pszPath, dwSize);
	return SafesockCreateDirectories(pszPath);
}

DWORD __fastcall SafesockGetFileOption(void)
{
	return sgdwFileOption;
}
