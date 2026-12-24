#ifndef MATCH_D2COMMONEXT_H
#define MATCH_D2COMMONEXT_H

#include <windows.h>
#include "StormImports.h"

extern "C" DWORD __stdcall StormOrdinal494(DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal508(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal509(DWORD, DWORD, DWORD);
#define SMemZero(pDest, dwBytes) \
	StormOrdinal494((DWORD)(pDest), (DWORD)(dwBytes))
#define SStrCmp(pszString1, pszString2, dwMaxLength) \
	((int)StormOrdinal508((DWORD)(pszString1), (DWORD)(pszString2), (DWORD)(dwMaxLength)))
#define SStrCmpI(pszString1, pszString2, dwMaxLength) \
	((int)StormOrdinal509((DWORD)(pszString1), (DWORD)(pszString2), (DWORD)(dwMaxLength)))

extern "C" DWORD __stdcall D2CMPOrdinal10078(DWORD);
extern "C" DWORD __stdcall D2CMPOrdinal10079(DWORD);
struct Unicode;

WORD __stdcall StrGetStringIndexByKey(const char *, Unicode **);

extern "C" DWORD __stdcall D2CMPOrdinal10082(DWORD);
#define D2CMPTileGetStyle(hTile) \
	D2CMPOrdinal10078((DWORD)(hTile))
#define D2CMPTileGetFlags(hTile) \
	D2CMPOrdinal10079((DWORD)(hTile))
#define D2CMPTileGetSequence(hTile) \
	D2CMPOrdinal10082((DWORD)(hTile))

extern "C" DWORD __fastcall D2LangOrdinal10003(DWORD);
extern "C" DWORD __fastcall D2LangOrdinal10004(WORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10042(DWORD, DWORD, DWORD);
#define D2LangStrGetStringIndexByKey(pszKey, ppString) \
	(StrGetStringIndexByKey(0, 0, (DWORD)(pszKey), (DWORD)(ppString)))
#define StrGetStringByKey(pszKey) \
	((void *)D2LangOrdinal10003((DWORD)(pszKey)))
#define D2LangUnicodestrncpy(pszDst, pszSrc, nCount) \
	((void *)Unicode::strncpy((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc), (int)(nCount)))
#define D2LangStrGetStringByIndex(wStringId) \
	((void *)D2LangOrdinal10004((WORD)(wStringId)))

#endif
