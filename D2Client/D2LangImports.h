#ifndef MATCHC_D2LANG_IMPORTS_WRAPPERS_H
#define MATCHC_D2LANG_IMPORTS_WRAPPERS_H

#include "D2Lang.imports.h"

#ifndef StrNewTable
#define StrNewTable() \
	((BOOL)D2LangOrdinal10000())
#endif

#ifndef StrDeleteTable
#define StrDeleteTable() \
	D2LangOrdinal10001()
#endif

#ifndef StrHashString
#define StrHashString(pszKey, dwTableSize) \
	D2LangOrdinal10002((DWORD)(pszKey), (DWORD)(dwTableSize))
#endif

#ifndef StrGetStringByKey
#define StrGetStringByKey(pszKey) \
	((void *)D2LangOrdinal10003((DWORD)(pszKey)))
#endif

#ifndef D2LangStrGetStringByIndex
#define D2LangStrGetStringByIndex(wStringId) \
	((void *)D2LangOrdinal10004((WORD)(wStringId)))
#endif

#ifndef StrComputeCRC
#define StrComputeCRC(pusCRC, pbData, dwIndexStart, dwIndexEnd)                       \
	((void(__stdcall *)(void *, void *, DWORD, DWORD))D2LangOrdinal10005)((void *)(pusCRC), \
		(void *)(pbData), (DWORD)(dwIndexStart), (DWORD)(dwIndexEnd))
#endif

#ifndef StrGetLanguageName
#define StrGetLanguageName(pszDst, eField) \
	D2LangOrdinal10006((DWORD)(pszDst), (DWORD)(eField))
#endif

#ifndef StrGetUseLanguage
#define StrGetUseLanguage() \
	((int)D2LangOrdinal10007())
#endif

#ifndef StrGetSystemLanguage
#define StrGetSystemLanguage() \
	((int)D2LangOrdinal10008())
#endif

#ifndef StrFormatInt
#define StrFormatInt(pszDst, nValue, nMaxLength) \
	D2LangOrdinal10009((DWORD)(pszDst), (DWORD)(nValue), (DWORD)(nMaxLength))
#endif

#ifndef StrFormatUnsigned
#define StrFormatUnsigned(pszDst, nValue, nMaxLength) \
	D2LangOrdinal10010((DWORD)(pszDst), (DWORD)(nValue), (DWORD)(nMaxLength))
#endif

#ifndef StrGetStringIdByKey
#define StrGetStringIdByKey(pszKey, ppString) \
	((WORD)D2LangOrdinal10013(0, 0, (DWORD)(pszKey), (DWORD)(ppString)))
#endif

#ifndef D2LangUnicodeConstruct
#define D2LangUnicodeConstruct(ptThis, wChar) \
	((void *)D2LangOrdinal10014((DWORD)(ptThis), (DWORD)(wChar)))
#endif

#ifndef D2LangUnicodeCastToUnsignedShort
#define D2LangUnicodeCastToUnsignedShort(ptThis) \
	((unsigned short)D2LangOrdinal10016((DWORD)(ptThis)))
#endif

#ifndef D2LangUnicodeDefaultConstructorClosure
#define D2LangUnicodeDefaultConstructorClosure(ptThis) \
	D2LangOrdinal10017((DWORD)(ptThis))
#endif

#ifndef D2LangUnicodecompare
#define D2LangUnicodecompare(ptThis, tOther)                                         \
	((int)((DWORD(__fastcall *)(void *, DWORD))D2LangOrdinal10020)((void *)(ptThis), \
		(DWORD)(tOther)))
#endif

#ifndef D2LangUnicodedirectionality
#define D2LangUnicodedirectionality(ptThis) \
	D2LangOrdinal10022((DWORD)(ptThis))
#endif

#ifndef D2LangUnicodeisASCII
#define D2LangUnicodeisASCII(ptThis) \
	((int)D2LangOrdinal10023((DWORD)(ptThis)))
#endif

#ifndef D2LangUnicodeisAlpha
#define D2LangUnicodeisAlpha(ptThis) \
	((int)D2LangOrdinal10024((DWORD)(ptThis)))
#endif

#ifndef D2LangUnicodeisLeftToRight
#define D2LangUnicodeisLeftToRight(ptThis) \
	((int)D2LangOrdinal10025((DWORD)(ptThis)))
#endif

#ifndef D2LangUnicodeisLineBreak
#define D2LangUnicodeisLineBreak(pszStr, nIndex) \
	((int)Unicode::isLineBreak((const Unicode *)(DWORD)(pszStr), (unsigned int)(nIndex)))
#endif

#ifndef D2LangUnicodeisNewline
#define D2LangUnicodeisNewline(ptThis) \
	((int)D2LangOrdinal10027((DWORD)(ptThis)))
#endif

#ifndef D2LangUnicodeisPipe
#define D2LangUnicodeisPipe(ptThis) \
	((int)D2LangOrdinal10028((DWORD)(ptThis)))
#endif

#ifndef D2LangUnicodeisWhitespace
#define D2LangUnicodeisWhitespace(ptThis) \
	((int)D2LangOrdinal10029((DWORD)(ptThis)))
#endif

#ifndef D2LangUnicodeisWordEnd
#define D2LangUnicodeisWordEnd(pszStr, nIndex) \
	((int)D2LangOrdinal10030((DWORD)(pszStr), (DWORD)(nIndex)))
#endif

#ifndef D2LangUnicodeloadSysMap
#define D2LangUnicodeloadSysMap(hArchive, pszFileName)                                  \
	((int)((DWORD(__fastcall *)(void *, void *))D2LangOrdinal10031)((void *)(hArchive), \
		(void *)(pszFileName)))
#endif

#ifndef D2LangUnicodesprintf
#define D2LangUnicodesprintf \
	((DWORD(__cdecl *)(...))Unicode::sprintf)
#endif

#ifndef D2LangUnicodestrcat
#define D2LangUnicodestrcat(pszDst, pszSrc) \
	((void *)Unicode::strcat((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc)))
#endif

#ifndef D2LangUnicodestrchr
#define D2LangUnicodestrchr(pszStr, tChar) \
	((void *)((void *(__fastcall *)(void *, DWORD))D2LangOrdinal10034)((void *)(pszStr), (DWORD)(tChar)))
#endif

#ifndef D2LangUnicodestrcmp
#define D2LangUnicodestrcmp(pszStr1, pszStr2) \
	((int)D2LangOrdinal10035((DWORD)(pszStr1), (DWORD)(pszStr2)))
#endif

#ifndef D2LangUnicodestrcoll
#define D2LangUnicodestrcoll(pszStr1, pszStr2) \
	((int)((DWORD(__fastcall *)(void *, void *))D2LangOrdinal10036)((void *)(pszStr1), (void *)(pszStr2)))
#endif

#ifndef D2LangUnicodestrcpy
#define D2LangUnicodestrcpy(pszDst, pszSrc) \
	((void *)Unicode::strcpy((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc)))
#endif

#ifndef D2LangUnicodestricmp
#define D2LangUnicodestricmp(pszStr1, pszStr2) \
	((int)D2LangOrdinal10038((DWORD)(pszStr1), (DWORD)(pszStr2)))
#endif

#ifndef D2LangUnicodestrlen
#define D2LangUnicodestrlen(pszStr) \
	(Unicode::strlen((const Unicode *)(DWORD)(pszStr)))
#endif

#ifndef D2LangUnicodestrncat
#define D2LangUnicodestrncat(pszDst, pszSrc, nCount) \
	((void *)D2LangOrdinal10040((DWORD)(pszDst), (DWORD)(pszSrc), (DWORD)(nCount)))
#endif

#ifndef D2LangUnicodestrncoll
#define D2LangUnicodestrncoll(pszStr1, pszStr2, nCount) \
	((int)D2LangOrdinal10041((DWORD)(pszStr1), (DWORD)(pszStr2), (DWORD)(nCount)))
#endif

#ifndef D2LangUnicodestrncpy
#define D2LangUnicodestrncpy(pszDst, pszSrc, nCount) \
	((void *)Unicode::strncpy((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc), (int)(nCount)))
#endif

#ifndef D2LangUnicodestrnicmp
#define D2LangUnicodestrnicmp(pszStr1, pszStr2, nCount) \
	((int)D2LangOrdinal10043((DWORD)(pszStr1), (DWORD)(pszStr2), (DWORD)(nCount)))
#endif

#ifndef D2LangUnicodestrstr
#define D2LangUnicodestrstr(pszStr, pszSub) \
	((void *)Unicode::strstr((const Unicode *)(DWORD)(pszStr), (const Unicode *)(DWORD)(pszSub)))
#endif

#ifndef D2LangUnicodestrstri
#define D2LangUnicodestrstri(pszStr, pszSub) \
	((void *)D2LangOrdinal10045((DWORD)(pszStr), (DWORD)(pszSub)))
#endif

#ifndef D2LangUnicodesys2Unicode
#define D2LangUnicodesys2Unicode(pszDst, pszSrc, nCount) \
	((void *)D2LangOrdinal10046((DWORD)(pszDst), (DWORD)(pszSrc), (DWORD)(nCount)))
#endif

#ifndef D2LangUnicodesysWidth
#define D2LangUnicodesysWidth(pszStr, nCount) \
	((unsigned long)D2LangOrdinal10047((DWORD)(pszStr), (DWORD)(nCount)))
#endif

#ifndef D2LangUnicodetoLowerInto
#define D2LangUnicodetoLowerInto(ptThis, ptResult) \
	((void *)D2LangOrdinal10048((DWORD)(ptThis), (DWORD)(ptResult)))
#endif

#ifndef D2LangUnicodetoUnicode
#define D2LangUnicodetoUnicode(pszDst, pszSrc, nCount) \
	((void *)Unicode::toUnicode((Unicode *)(DWORD)(pszDst), (const char *)(DWORD)(pszSrc), (int)(nCount)))
#endif

#ifndef D2LangUnicodetoUpperInto
#define D2LangUnicodetoUpperInto(ptThis, ptResult) \
	((void *)D2LangOrdinal10050((DWORD)(ptThis), (DWORD)(ptResult)))
#endif

#ifndef D2LangUnicodetoUtf
#define D2LangUnicodetoUtf(pszDst, pszSrc, nCount) \
	((char *)Unicode::toUtf((char *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc), (int)(nCount)))
#endif

#ifndef D2LangUnicodeunicode2Sys
#define D2LangUnicodeunicode2Sys(pszDst, pszSrc, nCount) \
	((char *)D2LangOrdinal10052((DWORD)(pszDst), (DWORD)(pszSrc), (DWORD)(nCount)))
#endif

#ifndef D2LangUnicodeunicode2Win
#define D2LangUnicodeunicode2Win(pszDst, pszSrc, nCount) \
	((char *)D2LangOrdinal10053((DWORD)(pszDst), (DWORD)(pszSrc), (DWORD)(nCount)))
#endif

#ifndef D2LangUnicodeunicodeWidth
#define D2LangUnicodeunicodeWidth(pszStr, nBytes) \
	((unsigned long)D2LangOrdinal10054((DWORD)(pszStr), (DWORD)(nBytes)))
#endif

#ifndef D2LangUnicodeunicodenwidth
#define D2LangUnicodeunicodenwidth(pszSrc, nBytes) \
	((unsigned int)Unicode::unicodenwidth((const char *)(DWORD)(pszSrc), (int)(nBytes)))
#endif

#ifndef D2LangUnicodeunloadSysMap
#define D2LangUnicodeunloadSysMap() \
	((DWORD(__fastcall *)(void))D2LangOrdinal10056)()
#endif

#ifndef D2LangUnicodeutfnwidth
#define D2LangUnicodeutfnwidth(pszSrc, nCount) \
	((unsigned int)D2LangOrdinal10057((DWORD)(pszSrc), (DWORD)(nCount)))
#endif

#ifndef D2LangUnicodeutfwidth
#define D2LangUnicodeutfwidth(ptThis) \
	((int)D2LangOrdinal10058((DWORD)(ptThis)))
#endif

#ifndef D2LangUnicodewin2Unicode
#define D2LangUnicodewin2Unicode(pszDst, pszSrc, nCount) \
	((void *)Unicode::win2Unicode((Unicode *)(DWORD)(pszDst), (const char *)(DWORD)(pszSrc), (int)(nCount)))
#endif

#ifndef StrNewTableRaw
#define StrNewTableRaw D2LangOrdinal10000
#endif
#ifndef StrDeleteTableRaw
#define StrDeleteTableRaw D2LangOrdinal10001
#endif
#ifndef StrHashStringRaw
#define StrHashStringRaw D2LangOrdinal10002
#endif
#ifndef StrGetStringByKeyRaw
#define StrGetStringByKeyRaw D2LangOrdinal10003
#endif
#ifndef StrGetStringByIndexRaw
#define StrGetStringByIndexRaw D2LangOrdinal10004
#endif
#ifndef StrComputeCRCRaw
#define StrComputeCRCRaw D2LangOrdinal10005
#endif
#ifndef StrGetLanguageNameRaw
#define StrGetLanguageNameRaw D2LangOrdinal10006
#endif
#ifndef StrGetUseLanguageRaw
#define StrGetUseLanguageRaw D2LangOrdinal10007
#endif
#ifndef StrGetSystemLanguageRaw
#define StrGetSystemLanguageRaw D2LangOrdinal10008
#endif
#ifndef StrFormatIntRaw
#define StrFormatIntRaw D2LangOrdinal10009
#endif
#ifndef StrFormatUnsignedRaw
#define StrFormatUnsignedRaw D2LangOrdinal10010
#endif
#ifndef StrFormatInt64Raw
#define StrFormatInt64Raw D2LangOrdinal10011
#endif
#ifndef StrFormatUInt64SuffixRaw
#define StrFormatUInt64SuffixRaw D2LangOrdinal10012
#endif
#ifndef StrGetStringIdByKeyRaw
#define StrGetStringIdByKeyRaw D2LangOrdinal10013
#endif
#ifndef D2LangUnicodeConstructRaw
#define D2LangUnicodeConstructRaw D2LangOrdinal10014_ThisCall
#endif
#ifndef D2LangUnicodeCastToUnsignedShortRaw
#define D2LangUnicodeCastToUnsignedShortRaw D2LangOrdinal10016
#endif
#ifndef D2LangUnicodeDefaultConstructorClosureRaw
#define D2LangUnicodeDefaultConstructorClosureRaw D2LangOrdinal10017
#endif
#ifndef D2LangUnicode_toLowerTable
#define D2LangUnicode_toLowerTable (Unicode::toLowerTable())
#endif
#ifndef D2LangUnicode_toUpperTable
#define D2LangUnicode_toUpperTable (Unicode::toUpperTable())
#endif
#ifndef D2LangUnicodedirectionalityRaw
#define D2LangUnicodedirectionalityRaw D2LangOrdinal10022
#endif
#ifndef D2LangUnicodeisASCIIRaw
#define D2LangUnicodeisASCIIRaw D2LangOrdinal10023
#endif
#ifndef D2LangUnicodeisAlphaRaw
#define D2LangUnicodeisAlphaRaw D2LangOrdinal10024
#endif
#ifndef D2LangUnicodeisLeftToRightRaw
#define D2LangUnicodeisLeftToRightRaw D2LangOrdinal10025
#endif
#ifndef D2LangUnicodeisLineBreakRaw
#define D2LangUnicodeisLineBreakRaw Unicode::isLineBreak
#endif
#ifndef D2LangUnicodeisNewlineRaw
#define D2LangUnicodeisNewlineRaw D2LangOrdinal10027
#endif
#ifndef D2LangUnicodeisPipeRaw
#define D2LangUnicodeisPipeRaw D2LangOrdinal10028
#endif
#ifndef D2LangUnicodeisWhitespaceRaw
#define D2LangUnicodeisWhitespaceRaw D2LangOrdinal10029
#endif
#ifndef D2LangUnicodeisWordEndRaw
#define D2LangUnicodeisWordEndRaw D2LangOrdinal10030
#endif
#ifndef D2LangUnicodeloadSysMapRaw
#define D2LangUnicodeloadSysMapRaw D2LangOrdinal10031
#endif
#ifndef D2LangUnicodesprintfRaw
#define D2LangUnicodesprintfRaw Unicode::sprintf
#endif
#ifndef D2LangUnicodestrcatRaw
#define D2LangUnicodestrcatRaw Unicode::strcat
#endif
#ifndef D2LangUnicodestrchrRaw
#define D2LangUnicodestrchrRaw D2LangOrdinal10034_ThisCall
#endif
#ifndef D2LangUnicodestrcmpRaw
#define D2LangUnicodestrcmpRaw D2LangOrdinal10035
#endif
#ifndef D2LangUnicodestrcollRaw
#define D2LangUnicodestrcollRaw D2LangOrdinal10036
#endif
#ifndef D2LangUnicodestrcpyRaw
#define D2LangUnicodestrcpyRaw Unicode::strcpy
#endif
#ifndef D2LangUnicodestricmpRaw
#define D2LangUnicodestricmpRaw D2LangOrdinal10038
#endif
#ifndef D2LangUnicodestrlenRaw
#define D2LangUnicodestrlenRaw Unicode::strlen
#endif
#ifndef D2LangUnicodestrncatRaw
#define D2LangUnicodestrncatRaw D2LangOrdinal10040
#endif
#ifndef D2LangUnicodestrncollRaw
#define D2LangUnicodestrncollRaw D2LangOrdinal10041
#endif
#ifndef D2LangUnicodestrncpyRaw
#define D2LangUnicodestrncpyRaw Unicode::strncpy
#endif
#ifndef D2LangUnicodestrnicmpRaw
#define D2LangUnicodestrnicmpRaw D2LangOrdinal10043
#endif
#ifndef D2LangUnicodestrstrRaw
#define D2LangUnicodestrstrRaw Unicode::strstr
#endif
#ifndef D2LangUnicodestrstriRaw
#define D2LangUnicodestrstriRaw D2LangOrdinal10045
#endif
#ifndef D2LangUnicodesys2UnicodeRaw
#define D2LangUnicodesys2UnicodeRaw D2LangOrdinal10046
#endif
#ifndef D2LangUnicodesysWidthRaw
#define D2LangUnicodesysWidthRaw D2LangOrdinal10047
#endif
#ifndef D2LangUnicodetoLowerIntoRaw
#define D2LangUnicodetoLowerIntoRaw D2LangOrdinal10048_ThisCall
#endif
#ifndef D2LangUnicodetoUnicodeRaw
#define D2LangUnicodetoUnicodeRaw Unicode::toUnicode
#endif
#ifndef D2LangUnicodetoUpperIntoRaw
#define D2LangUnicodetoUpperIntoRaw D2LangOrdinal10050_ThisCall
#endif
#ifndef D2LangUnicodetoUtfRaw
#define D2LangUnicodetoUtfRaw Unicode::toUtf
#endif
#ifndef D2LangUnicodeunicode2SysRaw
#define D2LangUnicodeunicode2SysRaw D2LangOrdinal10052
#endif
#ifndef D2LangUnicodeunicode2WinRaw
#define D2LangUnicodeunicode2WinRaw D2LangOrdinal10053
#endif
#ifndef D2LangUnicodeunicodeWidthRaw
#define D2LangUnicodeunicodeWidthRaw D2LangOrdinal10054
#endif
#ifndef D2LangUnicodeunicodenwidthRaw
#define D2LangUnicodeunicodenwidthRaw Unicode::unicodenwidth
#endif
#ifndef D2LangUnicodeunloadSysMapRaw
#define D2LangUnicodeunloadSysMapRaw D2LangOrdinal10056
#endif
#ifndef D2LangUnicodeutfnwidthRaw
#define D2LangUnicodeutfnwidthRaw D2LangOrdinal10057
#endif
#ifndef D2LangUnicodeutfwidthRaw
#define D2LangUnicodeutfwidthRaw D2LangOrdinal10058
#endif
#ifndef D2LangUnicodewin2UnicodeRaw
#define D2LangUnicodewin2UnicodeRaw Unicode::win2Unicode
#endif

#endif
