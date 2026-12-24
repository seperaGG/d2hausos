#ifndef MATCH_BNCLIENT_IMPORTS_H
#define MATCH_BNCLIENT_IMPORTS_H
#include <windows.h>
#include "StormImports.h"

struct D2CELFILE;

BOOL WINAPI D2CMPPaletteLoad(const char *pszPalette, int PaletteStartEntry, int PaletteEndEntry);
DWORD WINAPI D2CMPPaletteQuantize(const BYTE *pbRgb, BYTE *pbOut, DWORD dwCount, BYTE (WINAPI *pfnMatch)(BYTE bColor2, BYTE bColor1, BYTE bColor0));
void WINAPI D2CMPPaletteSetKeyColor(DWORD dwColor);
void WINAPI D2CMPPaletteSetMatchKeyColor(BOOL fMatch);
void WINAPI D2CMPPaletteSetDarkToBlack(BOOL fDark);
DWORD WINAPI D2CMPCelListCreate(int format, DWORD dwNumDirections, const DWORD *pdwKeyColor, BOOL f24Bit);
void WINAPI D2CMPCelListFree(DWORD dwHandle);
void WINAPI D2CMPCelListAddImage(DWORD dwHandle, const BYTE *pbImage, DWORD dwImageByteStride, DWORD dwPixelHeight, DWORD dwPixelWidth, DWORD dwOffsetX, DWORD dwOffsetY, DWORD dwValue);
DWORD WINAPI D2CMPCelListBuild(DWORD dwHandle, D2CELFILE **ppFile);
BOOL WINAPI D2CMPCelFileSerialize(D2CELFILE *pFile, D2CELFILE **ppSerializedFile, DWORD *pdwSize);
void WINAPI D2CMPCelFileFree(D2CELFILE *pCelFile);
void WINAPI D2CMPCelFileFreeSerialized(void *pSerializedFile);
void __stdcall StrGetLanguageName(char *pszDst, int eField);
BOOL __fastcall SafesockStartup(void);
SAFESOCK *__fastcall SafesockConnectWithFlags(const char *pszHost, u_short nPort, LPTHREAD_START_ROUTINE pfnThread, LPVOID pThreadArg, const char *pszName, DWORD dwFlags);
void __fastcall SafesockClose(SAFESOCK *ptSock);
int __fastcall SafesockRecv(SAFESOCK *ptSock, char *pBuffer, int nLength);
int __fastcall SafesockSend(SAFESOCK *ptSock, const char *pBuffer, int nLength);
BOOL __fastcall SafesockCanRead(SAFESOCK *ptSock);
BOOL __fastcall SafesockGetPeerName(SAFESOCK *ptSock, SOCKADDR *ptAddress, int *pnLength);
HANDLE __fastcall SafesockCreateFile(LPCSTR pszFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
BOOL __fastcall SafesockCloseHandle(HANDLE hObject);
BOOL __fastcall SafesockWriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD dwToWrite, LPDWORD lpdwWritten, LPOVERLAPPED lpOverlapped);
DWORD __fastcall SafesockSetFilePointer(HANDLE hFile, LONG lDistance, PLONG plDistanceHigh, DWORD dwMoveMethod);
BOOL __fastcall SafesockSetNonBlocking(SAFESOCK *ptSock, u_long dwNonBlocking);
BOOL __stdcall SFileAuthenticateArchive(HANDLE hArchive, DWORD *pdwResult);
BOOL __stdcall SFileCloseFile(HANDLE hFile);
DWORD __stdcall SFileGetFileSize(HANDLE hFile, DWORD *pdwFileSizeHigh);
BOOL __stdcall SFileOpenFileEx(HANDLE hArchive, const char *pszName, DWORD dwFlags, HANDLE *phFile);
BOOL __stdcall SFileReadFile(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, LPOVERLAPPED ptOverlapped);
BOOL __stdcall SFileLoadFile(const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, LPOVERLAPPED ptOverlapped);
BOOL __stdcall SFileUnloadFile(void *pBuffer);
BOOL __stdcall SRegLoadData(const char *pszKey, const char *pszValue, DWORD dwFlags, void *pData, DWORD dwBufferSize, DWORD *pdwDataSize);
BOOL __stdcall SRegLoadString(const char *pszKey, const char *pszValue, DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars);
BOOL __stdcall SRegSaveData(const char *pszKey, const char *pszValue, DWORD dwFlags, const void *pData, DWORD dwDataSize);
BOOL __stdcall SRegSaveString(const char *pszKey, const char *pszValue, DWORD dwFlags, const char *pszString);
BOOL __stdcall SRegSaveValue(const char *pszKey, const char *pszValue, DWORD dwFlags, DWORD dwValue);
BOOL __stdcall SRegDeleteValue(const char *pszKey, const char *pszValue, DWORD dwFlags);
void __stdcall SErrSetLastError(DWORD dwError);
void __stdcall SMemCopy(void *pDest, const void *pSource, DWORD dwBytes);
void __stdcall SMemZero(void *pDest, DWORD dwBytes);
DWORD __stdcall SStrLen(const char *pszString);
void __stdcall SLogClose(DWORD dwLog);
BOOL __stdcall SLogCreate(const char *pszFile, DWORD dwUnused, DWORD *pdwLog);
int __stdcall SLogAddIndent(DWORD dwLog, int nDelta);
char *__stdcall SStrChr(const char *pszString, char chFind);

#undef SFileCloseArchiveRaw
#define SFileCloseArchiveRaw(a, b) StormOrdinal252((DWORD)(b))

#endif
