#ifndef D2GAME_FOG_IMPORTS_H
#define D2GAME_FOG_IMPORTS_H

#include <windows.h>

struct ASYNCDATA;
struct BITBUFFER;
struct D2POOLSYSTEM;

extern "C" __declspec(dllimport) DWORD gdwBitMasks[];

void * __fastcall AsyncDataLoad(void *pPool, const char *pszFile, BOOL fAsync, DWORD dwOffset, int nSize, BYTE *pbBuffer, DWORD *pCallback, int nPriority, const char *pszSrcFile, int nSrcLine);
void __stdcall BitManipSetBit(BYTE *pbBits, int nBit);
DWORD __stdcall BitManipTestBit(const BYTE *pbBits, int nBit);
void __stdcall BitManipClearBit(BYTE *pbBits, int nBit);
void __stdcall BitManipInitBuffer(void *ptBuffer, BYTE *pbData, int nBytes);
int __stdcall BitManipGetBytesUsed(void *ptBuffer);
void __stdcall BitManipWrite(void *ptBuffer, int nValue, int nBits);
void __stdcall D2QSSocketWriteSevenBitPair(BYTE *pbData, WORD wValue);
void __cdecl ErrorManagerAssert(char *pszExpression, char *pszFile, int nLine);
void __cdecl ErrorManagerHalt(char *pszMessage, char *pszFile, int nLine);
void __cdecl ErrorManagerWarn(char *pszMessage, char *pszFile, int nLine);
void __cdecl ErrorManagerLog(char *pszFormat, ...);
void __cdecl ErrorManagerLogTo(const char *pszLog, const char *pszFormat, ...);
void __cdecl ErrorManagerLogHex(char *pszLog, char *pszPrefix, const void *pData, UINT nBytes);
DWORD __cdecl AsyncDataGetTime(void);
DWORD __cdecl MemPoolSystemInit(D2POOLSYSTEM **pptPoolSystem, const char *pszName, int nLargestSize, int nMaxPoolBlocks);
void __cdecl MemPoolSystemDestroy(void *ptPoolSystem);
DWORD __cdecl MemPoolSystemGetSize(void *ptPoolSystem);
void * __fastcall ErrorManagerAlloc(int nSize, char *pszFile, int nLine, int nUnused);
BOOL __fastcall ErrorManagerFree(void *pMemory, char *pszFile, int nLine, int nUnused);
void * __fastcall ErrorManagerPoolAlloc(void *pPool, int nSize, char *pszFile, int nLine, int nUnused);
BOOL __fastcall ErrorManagerPoolFree(void *pPool, void *pMemory, char *pszFile, int nLine, int nUnused);
void * __fastcall ErrorManagerPoolRealloc(void *pPool, void *pMemory, int nSize, char *pszFile, int nLine, int nUnused);
BOOL __fastcall SafesockGetSavePath(char *pszPath, DWORD dwSize);
WORD __stdcall StringPackHash(const char *szString);

#endif
