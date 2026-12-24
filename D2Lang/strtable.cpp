#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Lang\\StrTable\\strtable.cpp"
#include <windows.h>
#include "D2Lang.h"
#include "strtable.h"
#include "Archive.h"
#include "Macros.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_LANGUAGES		13

static STRMISSING *sgptMissing = NULL;
static STRTABLEHEADER *sghStringTable = NULL;
static Unicode **sgpUnicode = NULL;
static Unicode **sgpPatchUnicode = NULL;
static Unicode **sgpExpansionUnicode = NULL;
static Unicode *sgpUnicodeText = NULL;
static Unicode *sgpPatchUnicodeText = NULL;
static Unicode *sgpExpansionUnicodeText = NULL;
static STRTABLEHEADER *sghPatchStringTable = NULL;
static STRTABLEHEADER *sghExpansionStringTable = NULL;
static int sgnRefCount = 0;
static HD2ARCHIVE sghD2ArchiveData = NULL;
static HD2ARCHIVE sghD2ArchivePatch = NULL;
static HD2ARCHIVE sghD2ArchiveExpansion = NULL;
static Unicode sgtGroupThousandSuffix('K');
static Unicode sgtGroupMillionSuffix('M');
static Unicode sgtGroupBillionSuffix('B');
static Unicode sgtGroupTrillionSuffix('T');
static BYTE sgbUseLoaded = 0;
static int sgnUseLanguage = 0;

const char *const sgpszStringTableFormat = "data\\local\\lng\\%s\\string.tbl";
const char *const sgpszSysMapFormat = "data\\local\\font\\%s\\default.map";
const char *const sgpszDefaultLanguage = "ENG";
const char *const sgpszPatchStringTableFormat = "data\\local\\lng\\%s\\patchstring.tbl";
const char *const sgpszExpansionStringTableFormat = "data\\local\\lng\\%s\\expansionstring.tbl";
const char *const sgpszD2DataArchive = "d2data.mpq";
const char *const sgpszPatchArchive = "patch_d2.mpq";
const char *const sgpszExpansionArchive = "d2exp.mpq";
const char *const sgpszProbeFile = "DATA\\DUMMY";

static char sgszNotTranslated[] = " -not xlated call ken w";

static WORD sgcwCRCTable[256] =
{
	0, 4129, 8258, 12387, 16516, 20645, 24774, 28903,
	33032, 37161, 41290, 45419, 49548, 53677, 57806, 61935,
	4657, 528, 12915, 8786, 21173, 17044, 29431, 25302,
	37689, 33560, 45947, 41818, 54205, 50076, 62463, 58334,
	9314, 13379, 1056, 5121, 25830, 29895, 17572, 21637,
	42346, 46411, 34088, 38153, 58862, 62927, 50604, 54669,
	13907, 9842, 5649, 1584, 30423, 26358, 22165, 18100,
	46939, 42874, 38681, 34616, 63455, 59390, 55197, 51132,
	18628, 22757, 26758, 30887, 2112, 6241, 10242, 14371,
	51660, 55789, 59790, 63919, 35144, 39273, 43274, 47403,
	23285, 19156, 31415, 27286, 6769, 2640, 14899, 10770,
	56317, 52188, 64447, 60318, 39801, 35672, 47931, 43802,
	27814, 31879, 19684, 23749, 11298, 15363, 3168, 7233,
	60846, 64911, 52716, 56781, 44330, 48395, 36200, 40265,
	32407, 28342, 24277, 20212, 15891, 11826, 7761, 3696,
	65439, 61374, 57309, 53244, 48923, 44858, 40793, 36728,
	37256, 33193, 45514, 41451, 53516, 49453, 61774, 57711,
	4224, 161, 12482, 8419, 20484, 16421, 28742, 24679,
	33721, 37784, 41979, 46042, 49981, 54044, 58239, 62302,
	689, 4752, 8947, 13010, 16949, 21012, 25207, 29270,
	46570, 42443, 38312, 34185, 62830, 58703, 54572, 50445,
	13538, 9411, 5280, 1153, 29798, 25671, 21540, 17413,
	42971, 47098, 34713, 38840, 59231, 63358, 50973, 55100,
	9939, 14066, 1681, 5808, 26199, 30326, 17941, 22068,
	55628, 51565, 63758, 59695, 39368, 35305, 47498, 43435,
	22596, 18533, 30726, 26663, 6336, 2273, 14466, 10403,
	52093, 56156, 60223, 64286, 35833, 39896, 43963, 48026,
	19061, 23124, 27191, 31254, 2801, 6864, 10931, 14994,
	64814, 60687, 56684, 52557, 48554, 44427, 40424, 36297,
	31782, 27655, 23652, 19525, 15522, 11395, 7392, 3265,
	61215, 65342, 53085, 57212, 44955, 49082, 36825, 40952,
	28183, 32310, 20053, 24180, 11923, 16050, 3793, 7920
};

static LOCALE sgLocaleTable[NUM_LANGUAGES] =
{
	{ "ENU", "ENG", "ENG", "USA", 0 },
	{ "ESP", "ESP", "ESP", "ESP", 1 },
	{ "DEU", "DEU", "DEU", "DEU", 2 },
	{ "FRA", "FRA", "FRA", "FRA", 3 },
	{ "POR", "POR", "POR", "BRA", 4 },
	{ "ITA", "ITA", "ITA", "ITA", 5 },
	{ "JPN", "JPN", "ENG", "JPN", 6 },
	{ "KOR", "KOR", "ENG", "HAN", 7 },
	{ "SIN", "SIN", "ENG", "SIN", 8 },
	{ "CHI", "CHI", "ENG", "CHI", 9 },
	{ "POL", "POL", "POL", "POL", 10 },
	{ "RUS", "RUS", "RUS", "RUS", 11 },
	{ "ENU", "ENG", "ENG", "HAN", 12 },
};

Unicode * __fastcall StrAddMissing(const char *pszKey);

BOOL __cdecl StrOpenArchives(void)
{
#line 167
	D2ASSERT(!sghD2ArchiveData);
	sghD2ArchiveData = ArchiveOpen(gpszD2LangModuleName, sgpszD2DataArchive, "D2DATA", sgpszProbeFile, FALSE, NULL);
	if (!sghD2ArchiveData)
		return FALSE;
	sghD2ArchivePatch =
		ArchiveOpen(gpszD2LangModuleName, sgpszPatchArchive, "PATCH_D2", sgpszProbeFile, FALSE, NULL);
	if (!sghD2ArchivePatch)
	{
		ArchiveClose(sghD2ArchiveData);
		sghD2ArchiveData = NULL;
		return FALSE;
	}
	sghD2ArchiveExpansion = ArchiveOpen(gpszD2LangModuleName, sgpszExpansionArchive, "D2EXP", sgpszProbeFile, FALSE, NULL);
	if (!sghD2ArchiveExpansion)
	{
		ArchiveClose(sghD2ArchiveData);
		sghD2ArchiveData = NULL;
		ArchiveClose(sghD2ArchivePatch);
		sghD2ArchivePatch = NULL;
		return FALSE;
	}
	return TRUE;
}
void __cdecl StrCloseArchives(void)
{
	if (sghD2ArchiveData)
	{
		ArchiveClose(sghD2ArchiveData);
		sghD2ArchiveData = NULL;
	}
	if (sghD2ArchivePatch)
	{
		ArchiveClose(sghD2ArchivePatch);
		sghD2ArchivePatch = NULL;
	}
	if (sghD2ArchiveExpansion)
	{
		ArchiveClose(sghD2ArchiveExpansion);
		sghD2ArchiveExpansion = NULL;
	}
}
Unicode * __fastcall StrGetString(STRTABLEHEADER *hStringTable, Unicode **pUnicode, WORD usStr)
{
	STRTABLEHEADER *pHeader = hStringTable;
	WORD *lpDefine;
	STRTABLENODE *pNode;

	lpDefine = (WORD *)((BYTE *)hStringTable + sizeof(STRTABLEHEADER));
	pNode = (STRTABLENODE *)(lpDefine + pHeader->usNumElements);
	if (usStr >= pHeader->usNumElements)
	{
		ErrorManagerLog("%d string id requested but larger than number of elements:%d\n", usStr, pHeader->usNumElements);
		usStr = 500;
	}
#line 270
	D2ASSERT(lpDefine[usStr] < pHeader->iHashTableSize);
#line 274
	D2ASSERT((LPBYTE)(&pNode[lpDefine[usStr]]) < (LPBYTE)hStringTable + pHeader->dwFileLen);
#line 275
	D2ASSERT(pNode[lpDefine[usStr]].bUsed == TRUE);
#line 277
	D2ASSERT(pUnicode[lpDefine[usStr]] != NULL);
	return pUnicode[lpDefine[usStr]];
}

static __inline void StrFreeTable(void *pTable)
{
#line 301
	D2FREE2(pTable);
}
DWORD __stdcall StrHashString(const char *pszKey, DWORD dwTableSize)
{
	DWORD dwHash = 0;
	DWORD dwHigh;

	while (*pszKey)
	{
		dwHash = (dwHash << 4) + *pszKey;
		dwHigh = dwHash & 0xF0000000;
		if (dwHigh)
		{
			dwHash &= 268435455;
			dwHash ^= dwHigh >> 24;
		}
		pszKey++;
	}
	return dwHash % dwTableSize;
}
static STRTABLEHEADER * __fastcall StrLoadTable(const char *pszPath)
{
	STRTABLEHEADER *pHeader;
	STRTABLENODE *pNode;
	WORD usCRC;
	int i;

	pHeader = (STRTABLEHEADER *)
#line 206
		ArchiveAllocBufferAndRead(sghD2ArchiveData, pszPath, NULL, D2_THIS_FILE, __LINE__);
	{
		DWORD dwIndexEnd = pHeader->dwFileLen;
		DWORD dwIndexStart = pHeader->dwIndexStart;
		const BYTE *pbData = (const BYTE *)pHeader;
		WORD *pusCRC = &usCRC;

#line 1043
		D2ASSERT(dwIndexStart < dwIndexEnd);
		DWORD i = dwIndexStart;
		*pusCRC = 65535;
		do
		{
			*pusCRC = (WORD)(sgcwCRCTable[(*pusCRC >> 8) ^ pbData[i]] ^ (*pusCRC << 8));
			i++;
		} while (i < dwIndexEnd);
	}
#line 220
	D2ASSERT(usCRC == pHeader->usCRC);
	pNode = (STRTABLENODE *)((WORD *)((BYTE *)pHeader + sizeof(STRTABLEHEADER)) + pHeader->usNumElements);
	for (i = 0; i < pHeader->iHashTableSize; i++, pNode++)
	{
#line 238
		D2ASSERT(pNode->dwKeyOffset < pHeader->dwFileLen);
#line 239
		D2ASSERT(pNode->dwStringOffset < pHeader->dwFileLen);
	}
	return pHeader;
}
BOOL __fastcall StrNewTable(HD2ARCHIVE hArchive, const char *pszLanguage, BOOL fExpansion)
{
	char szLanguage[4];
	char szDirectory[32];
	char szFormat[260];
	char szPath[260];
	char szSysMap[260];
	STRTABLEHEADER *pHeader;
	STRTABLENODE *pNode;
	Unicode *pszCur;
	char *pszText;
	int nTotal;
	int nUnits;
	int i;

	if (sghStringTable)
	{
		sgnRefCount++;
		return TRUE;
	}
	if (pszLanguage)
		::strcpy(szLanguage, pszLanguage);
	else
		StrGetLanguageName(szLanguage, 0);
	if (!_stricmp(szLanguage, "JPN"))
		::strcpy(szDirectory, "JPN");
	else if (!_stricmp(szLanguage, "KOR"))
		::strcpy(szDirectory, "KOR");
	else if (!_stricmp(szLanguage, "POL"))
		::strcpy(szDirectory, "LATIN2");
	else if (!_stricmp(szLanguage, "RUS"))
		::strcpy(szDirectory, "CYR");
	else
		::strcpy(szDirectory, "LATIN");
	sprintf(szSysMap, sgpszSysMapFormat, szDirectory);
	Unicode::loadSysMap(sghD2ArchiveData, szSysMap);
	::strncpy(szFormat, sgpszStringTableFormat, 259);
	sprintf(szPath, szFormat, szLanguage);
	sghStringTable = StrLoadTable(szPath);
	if (!sghStringTable)
		return FALSE;
	pHeader = sghStringTable;

#line 411
	sgpUnicode = (Unicode **)D2ALLOC2(pHeader->iHashTableSize * sizeof(Unicode *));
	memset(sgpUnicode, 0, pHeader->iHashTableSize * sizeof(Unicode *));
	sgnRefCount++;
	nTotal = 0;
	pNode = (STRTABLENODE *)((WORD *)((BYTE *)sghStringTable + sizeof(STRTABLEHEADER)) + pHeader->usNumElements);
	for (i = 0; i < pHeader->iHashTableSize; i++)
	{
		pszText = (char *)sghStringTable + pNode[i].dwStringOffset;
		nTotal += Unicode::unicodeWidth(pszText, pNode[i].wStringLength) + 1;
	}
#line 437
	sgpUnicodeText = (Unicode *)D2ALLOC2(nTotal * sizeof(Unicode));
	pszCur = sgpUnicodeText;
	for (i = 0; i < pHeader->iHashTableSize; i++)
	{
		sgpUnicode[i] = pszCur;
		pszText = (char *)sghStringTable + pNode[i].dwStringOffset;
		nUnits = Unicode::unicodeWidth(pszText, pNode[i].wStringLength) + 1;
		Unicode::toUnicode(sgpUnicode[i], pszText, nUnits);
		pszCur += nUnits;
	}
	::strncpy(szFormat, sgpszPatchStringTableFormat, 259);
	sprintf(szPath, szFormat, szLanguage);
	sghPatchStringTable = StrLoadTable(szPath);
#line 463
	D2ASSERT(sghPatchStringTable != NULL);
	pHeader = sghPatchStringTable;
#line 465
	sgpPatchUnicode = (Unicode **)D2ALLOC2(pHeader->iHashTableSize * sizeof(Unicode *));
	memset(sgpPatchUnicode, 0, pHeader->iHashTableSize * sizeof(Unicode *));
	nTotal = 0;
	pHeader = sghPatchStringTable;
	pNode = (STRTABLENODE *)((WORD *)((BYTE *)sghPatchStringTable + sizeof(STRTABLEHEADER)) + pHeader->usNumElements);
	for (i = 0; i < pHeader->iHashTableSize; i++)
	{
		pszText = (char *)sghPatchStringTable + pNode[i].dwStringOffset;
		nTotal += Unicode::unicodeWidth(pszText, pNode[i].wStringLength) + 1;
	}
#line 488
	sgpPatchUnicodeText = (Unicode *)D2ALLOC2(nTotal * sizeof(Unicode));
	pszCur = sgpPatchUnicodeText;
	for (i = 0; i < pHeader->iHashTableSize; i++)
	{
		sgpPatchUnicode[i] = pszCur;
		pszText = (char *)sghPatchStringTable + pNode[i].dwStringOffset;
		nUnits = Unicode::unicodeWidth(pszText, pNode[i].wStringLength) + 1;
		Unicode::toUnicode(sgpPatchUnicode[i], pszText, nUnits);
		pszCur += nUnits;
	}
	if (fExpansion)
	{
		::strncpy(szFormat, sgpszExpansionStringTableFormat, 259);
		sprintf(szPath, szFormat, szLanguage);
		sghExpansionStringTable = StrLoadTable(szPath);
#line 514
		D2ASSERT(sghExpansionStringTable != NULL);
		pHeader = sghExpansionStringTable;
#line 516
		sgpExpansionUnicode = (Unicode **)D2ALLOC2(pHeader->iHashTableSize * sizeof(Unicode *));
		memset(sgpExpansionUnicode, 0, pHeader->iHashTableSize * sizeof(Unicode *));
		nTotal = 0;
		pHeader = sghExpansionStringTable;
		pNode = (STRTABLENODE *)((WORD *)((BYTE *)sghExpansionStringTable + sizeof(STRTABLEHEADER)) + pHeader->usNumElements);
		for (i = 0; i < pHeader->iHashTableSize; i++)
		{
			pszText = (char *)sghExpansionStringTable + pNode[i].dwStringOffset;
			nTotal += Unicode::unicodeWidth(pszText, pNode[i].wStringLength) + 1;
		}
#line 539
		sgpExpansionUnicodeText = (Unicode *)D2ALLOC2(nTotal * sizeof(Unicode));
		pszCur = sgpExpansionUnicodeText;
		for (i = 0; i < pHeader->iHashTableSize; i++)
		{
			sgpExpansionUnicode[i] = pszCur;
			pszText = (char *)sghExpansionStringTable + pNode[i].dwStringOffset;
			nUnits = Unicode::unicodeWidth(pszText, pNode[i].wStringLength) + 1;
			Unicode::toUnicode(sgpExpansionUnicode[i], pszText, nUnits);
			pszCur += nUnits;
		}
	}
	{
		char szChar[8];
		Unicode *pszSuffix;

#line 607
		D2ASSERT(sghStringTable != NULL);
		pszSuffix = StrGetString(sghStringTable, sgpUnicode, 5328);
		Unicode::unicode2Win(szChar, pszSuffix, 5);
		if (::strlen(szChar) > 1)
			sgtGroupThousandSuffix.wUnit = 'K';
		else
			sgtGroupThousandSuffix.wUnit = (WORD)(signed char)szChar[0];
#line 607
		D2ASSERT(sghStringTable != NULL);
		pszSuffix = StrGetString(sghStringTable, sgpUnicode, 5329);
		Unicode::unicode2Win(szChar, pszSuffix, 5);
		if (::strlen(szChar) > 1)
			sgtGroupMillionSuffix.wUnit = 'M';
		else
			sgtGroupMillionSuffix.wUnit = (WORD)(signed char)szChar[0];
#line 607
		D2ASSERT(sghStringTable != NULL);
		pszSuffix = StrGetString(sghStringTable, sgpUnicode, 5330);
		Unicode::unicode2Win(szChar, pszSuffix, 5);
		if (::strlen(szChar) > 1)
			sgtGroupBillionSuffix.wUnit = 'B';
		else
			sgtGroupBillionSuffix.wUnit = (WORD)(signed char)szChar[0];
#line 607
		D2ASSERT(sghStringTable != NULL);
		pszSuffix = StrGetString(sghStringTable, sgpUnicode, 5331);
		Unicode::unicode2Win(szChar, pszSuffix, 5);
		if (::strlen(szChar) > 1)
			sgtGroupTrillionSuffix.wUnit = 'T';
		else
			sgtGroupTrillionSuffix.wUnit = (WORD)(signed char)szChar[0];
	}
	return TRUE;
}
Unicode * __fastcall StrGetStringByIndex(WORD wStringId)
{
	Unicode *pszString;

	if (sghExpansionStringTable && wStringId >= 20000)
	{
		pszString = StrGetString(sghExpansionStringTable, sgpExpansionUnicode, wStringId - 20000);
		if (pszString)
			return pszString;
	}
	if (sghPatchStringTable && wStringId >= 10000)
	{
		pszString = StrGetString(sghPatchStringTable, sgpPatchUnicode, wStringId - 10000);
		if (pszString)
			return pszString;
	}
#line 607
	D2ASSERT(sghStringTable != NULL);
	return StrGetString(sghStringTable, sgpUnicode, wStringId);
}
Unicode * __fastcall StrAddMissing(const char *pszKey)
{
	STRMISSING *ptMissing;
	char *pszText;
	int nLength;
	int nUnits;

	for (ptMissing = sgptMissing; ptMissing; ptMissing = ptMissing->ptNext)
	{
		if (!::strcmp(pszKey, ptMissing->pszKey))
			return ptMissing->pszText;
	}
#line 626
	ptMissing = (STRMISSING *)D2ALLOC2(sizeof(STRMISSING));
	ptMissing->ptNext = sgptMissing;
	sgptMissing = ptMissing;
#line 637
	ptMissing->pszKey = (char *)D2ALLOC2(::strlen(pszKey) + 1);
	::strcpy(ptMissing->pszKey, pszKey);
	nLength = ::strlen(sgszNotTranslated) + ::strlen(pszKey);
#line 645
	pszText = (char *)D2ALLOC2(nLength + 1);
	::strcpy(pszText, pszKey);
	::strcat(pszText, sgszNotTranslated);
	nUnits = Unicode::unicodeWidth(pszText, nLength);
#line 650
	ptMissing->pszText = (Unicode *)D2ALLOC2(nUnits * sizeof(Unicode) + sizeof(Unicode));
	Unicode::toUnicode(ptMissing->pszText, pszText, nUnits);
#line 656
	D2FREE2(pszText);
	return ptMissing->pszText;
}

static WORD __fastcall StrFindKey(STRTABLEHEADER *pTable, Unicode **psTable, const char *pszKey, Unicode **ppString)
{
	STRTABLENODE *pNodes;
	DWORD iHash;
	DWORD nTries = 0;

	pNodes = (STRTABLENODE *)((WORD *)((BYTE *)pTable + sizeof(STRTABLEHEADER)) + pTable->usNumElements);
	{
		const char *pszHash = pszKey;
		DWORD dwHash = 0;
		DWORD dwHigh;

		while (*pszHash)
		{
			dwHash = (dwHash << 4) + *pszHash;
			dwHigh = dwHash & 0xF0000000;
			if (dwHigh)
			{
				dwHash &= 268435455;
				dwHash ^= dwHigh >> 24;
			}
			pszHash++;
		}
		iHash = dwHash % pTable->iHashTableSize;
	}
	while (nTries < pTable->dwMaxTries)
	{
		nTries++;
		if (pNodes[iHash].bUsed == 1 && !::strcmp((char *)pTable + pNodes[iHash].dwKeyOffset, pszKey))
		{
#line 687
			D2ASSERT(psTable[iHash] != NULL);
			*ppString = psTable[iHash];
			return pNodes[iHash].wStringIndex;
		}
		iHash = (int)(iHash + 1) % pTable->iHashTableSize;
	}
	return 65535;
}

WORD __stdcall StrGetStringIdByKey(const char *pszKey, Unicode **ppString)
{
	WORD wIndex;

#line 720
	D2ASSERT(sghStringTable != NULL);
#line 721
	D2ASSERT(sghPatchStringTable != NULL);
	if (!pszKey)
	{
#line 726
		D2ASSERT(0);
	}
	if (!*pszKey)
	{
		static Unicode sgtEmpty;

		*ppString = &sgtEmpty;
		return 0;
	}
	wIndex = StrFindKey(sghPatchStringTable, sgpPatchUnicode, pszKey, ppString);
	if (wIndex != 65535)
		return wIndex + 10000;
	if (sghExpansionStringTable)
	{
		wIndex = StrFindKey(sghExpansionStringTable, sgpExpansionUnicode, pszKey, ppString);
		if (wIndex != 65535)
			return wIndex + 20000;
	}
	wIndex = StrFindKey(sghStringTable, sgpUnicode, pszKey, ppString);
	if (wIndex == 65535)
	{
		*ppString = StrAddMissing(pszKey);
		return 0;
	}
	return wIndex;
}
Unicode * __fastcall StrGetStringByKey(const char *pszKey)
{
	Unicode *pszString = NULL;

	StrGetStringIdByKey(pszKey, &pszString);
	return pszString;
}
void __fastcall StrDeleteTable(void)
{
	STRMISSING *ptMissing;
	STRMISSING *ptNext;

	if (!sghStringTable)
		return;
	if (--sgnRefCount)
		return;
	if (sgpUnicode)
	{
#line 832
		D2FREE2(sgpUnicodeText);
		sgpUnicodeText = NULL;
#line 837
		D2FREE2(sgpUnicode);
		sgpUnicode = NULL;
	}
	StrFreeTable(sghStringTable);
	sghStringTable = NULL;
	if (sgpPatchUnicode)
	{
#line 851
		D2FREE2(sgpPatchUnicode);
		sgpPatchUnicode = NULL;
	}
	if (sgpPatchUnicodeText)
	{
#line 856
		D2FREE2(sgpPatchUnicodeText);
		sgpPatchUnicodeText = NULL;
	}
	StrFreeTable(sghPatchStringTable);
	sghPatchStringTable = NULL;
	if (sgpExpansionUnicode)
	{
#line 865
		D2FREE2(sgpExpansionUnicode);
		sgpExpansionUnicode = NULL;
	}
	if (sgpExpansionUnicodeText)
	{
#line 870
		D2FREE2(sgpExpansionUnicodeText);
		sgpExpansionUnicodeText = NULL;
	}
	if (sghExpansionStringTable)
	{
		StrFreeTable(sghExpansionStringTable);
		sghExpansionStringTable = NULL;
	}
	for (ptMissing = sgptMissing; ptMissing; ptMissing = ptNext)
	{
		ptNext = ptMissing->ptNext;
#line 928
		D2FREE2(ptMissing->pszText);
#line 929
		D2FREE2(ptMissing->pszKey);
#line 930
		D2FREE2(ptMissing);
	}
	sgptMissing = NULL;
	Unicode::unloadSysMap();
}

void __cdecl StrCRCInit(WORD *pusCRC)
{
	*pusCRC = 65535;
}

void __cdecl StrCRCUpdate(WORD *pusCRC, BYTE bData)
{
	*pusCRC = (WORD)(sgcwCRCTable[(*pusCRC >> 8) ^ bData] ^ (*pusCRC << 8));
}

WORD __fastcall StrCRCResult(WORD usCRC)
{
	return usCRC;
}
void __stdcall StrComputeCRC(WORD *pusCRC, const BYTE *pbData, DWORD dwIndexStart, DWORD dwIndexEnd)
{
#line 1043
	D2ASSERT(dwIndexStart < dwIndexEnd);
	DWORD i = dwIndexStart;
	*pusCRC = 65535;
	do
	{
		*pusCRC = (WORD)(sgcwCRCTable[(*pusCRC >> 8) ^ pbData[i]] ^ (*pusCRC << 8));
		i++;
	} while (i < dwIndexEnd);
}

void __fastcall StrLocaleToDirectory(char *pszLanguage)
{
	int i;

	for (i = 0; i < NUM_LANGUAGES; i++)
	{
		if (!_stricmp(pszLanguage, sgLocaleTable[i].pszSystemLanguage))
		{
			::strcpy(pszLanguage, sgLocaleTable[i].pszDirectory);
			return;
		}
	}
	::strcpy(pszLanguage, sgLocaleTable[0].pszDirectory);
}

int __fastcall StrLocaleToLanguage(const char *pszLanguage)
{
	int i;

	for (i = 0; i < NUM_LANGUAGES; i++)
	{
		if (!_stricmp(pszLanguage, sgLocaleTable[i].pszSystemLanguage))
			return sgLocaleTable[i].eLanguage;
	}
	return 0;
}
int __cdecl StrGetUseLanguage(void)
{
	BYTE *pbUse;

	if (!sgbUseLoaded)
	{
		sgbUseLoaded = 1;
		pbUse = (BYTE *)
#line 1139
			ArchiveAllocBufferAndRead(sghD2ArchiveData, "data\\local\\use", NULL, D2_THIS_FILE, __LINE__);
		sgnUseLanguage = *pbUse;
#line 1141
		D2FREE2(pbUse);
		if (sgnUseLanguage >= NUM_LANGUAGES)
			sgnUseLanguage = 0;
	}
	return sgnUseLanguage;
}
int __cdecl StrGetSystemLanguage(void)
{
	HKEY hKey;
	DWORD dwSize;
	char szIntl[4];
	DWORD dwType;
	OSVERSIONINFOA tVersion;
	char szLanguage[256];
	int i;

	tVersion.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
	if (!GetVersionExA(&tVersion))
		return 0;
	if (tVersion.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS)
	{
		GetProfileStringA("Intl", "sLanguage", sgpszDefaultLanguage, szIntl, 4);
		for (i = 0; i < NUM_LANGUAGES; i++)
		{
			if (!_stricmp(szIntl, sgLocaleTable[i].pszSystemLanguage))
				return sgLocaleTable[i].eLanguage;
		}
		return 0;
	}
	else if (tVersion.dwPlatformId == VER_PLATFORM_WIN32_NT)
	{
		if (RegOpenKeyExA(HKEY_CURRENT_USER, "Control Panel\\International", 0, KEY_READ, &hKey))
			return 0;
		if (RegQueryValueExA(hKey, "sLanguage", NULL, &dwType, (BYTE *)szLanguage, &dwSize))
			return 0;
		if (!::strlen(szLanguage) || ::strlen(szLanguage) >= 4)
			return 0;
		RegCloseKey(hKey);
		for (i = 0; i < NUM_LANGUAGES; i++)
		{
			if (!_stricmp(szLanguage, sgLocaleTable[i].pszSystemLanguage))
				return sgLocaleTable[i].eLanguage;
		}
		return 0;
	}
	return 0;
}
void __stdcall StrGetLanguageName(char *pszDst, int eField)
{
	int nLanguage;
	BYTE *pbUse;
	int i;

	if (!sgbUseLoaded)
	{
		sgbUseLoaded = 1;
		pbUse = (BYTE *)
#line 1139
			ArchiveAllocBufferAndRead(sghD2ArchiveData, "data\\local\\use", NULL, D2_THIS_FILE, __LINE__);
		sgnUseLanguage = *pbUse;
#line 1141
		D2FREE2(pbUse);
		if (sgnUseLanguage >= NUM_LANGUAGES)
			sgnUseLanguage = 0;
	}
	nLanguage = sgnUseLanguage;
#line 1220
	D2ASSERT(sgLocaleTable[0].eLanguage == LANGUAGE_ENGLISH);
	i = 0;
	if (nLanguage < NUM_LANGUAGES)
	{
		for (i = 0; i < NUM_LANGUAGES; i++)
		{
			if (sgLocaleTable[i].eLanguage == nLanguage)
				break;
		}
		if (i >= NUM_LANGUAGES)
			i = 0;
	}
	switch (eField)
	{
	case 1:
		::strcpy(pszDst, sgLocaleTable[i].pszFallbackLanguage);
		break;
	case 2:
		::strcpy(pszDst, sgLocaleTable[i].pszRegion);
		break;
	default:
		::strcpy(pszDst, sgLocaleTable[i].pszDirectory);
		break;
	}
}

void __stdcall StrFormatInt(Unicode *pszDst, int nValue, int nMaxLength)
{
	char szNumber[64];
	Unicode *pszOut;
	int nGroup = 0;
	WORD wChar;
	int nLen;
	int i;

#line 1259
	D2ASSERT(nMaxLength > 2);
	if (nValue < 0)
	{
		pszDst->wUnit = '-';
		pszDst++;
		nMaxLength--;
		nValue = -nValue;
	}
	_itoa(nValue, szNumber, 10);
	nLen = ::strlen(szNumber);
	if (nLen)
	{
		i = (nLen - 1) / 3 + nLen;
		if (i >= 1 && i < --nMaxLength)
		{
			pszOut = pszDst + i;
			pszOut->wUnit = 0;
			while (nLen)
			{
#line 1285
				D2ASSERT(i);
				wChar = (signed char)szNumber[--nLen];
				i--;
				pszOut--;
				pszOut->wUnit = wChar;
				if (++nGroup >= 3 && ::strlen(szNumber) > 3)
				{
					nGroup = 0;
					if (i > 0)
					{
						i--;
						(--pszOut)->wUnit = ',';
					}
				}
			}
			return;
		}
	}
	{
		Unicode tStar[2];

		Unicode::toUnicode(tStar, "*", 2);
		Unicode::strcpy(pszDst, tStar);
	}
}
void __stdcall StrFormatUnsigned(Unicode *pszDst, unsigned int nValue, int nMaxLength)
{
	char szNumber[64];
	Unicode *pszOut;
	int nGroup = 0;
	WORD wChar;
	int nLen;
	int i;

#line 1311
	D2ASSERT(nMaxLength > 2);
	_ultoa(nValue, szNumber, 10);
	nLen = ::strlen(szNumber);
	if (nLen)
	{
		i = (nLen - 1) / 3 + nLen;
		if (i >= 1 && i < --nMaxLength)
		{
			pszDst[i].wUnit = 0;
			pszOut = pszDst + i;
			while (nLen)
			{
#line 1330
				D2ASSERT(i);
				wChar = (signed char)szNumber[--nLen];
				i--;
				pszOut--;
				pszOut->wUnit = wChar;
				if (++nGroup >= 3 && ::strlen(szNumber) > 3)
				{
					nGroup = 0;
					if (i > 0)
					{
						i--;
						(--pszOut)->wUnit = ',';
					}
				}
			}
			return;
		}
	}
	{
		Unicode tStar[2];

		Unicode::toUnicode(tStar, "*", 2);
		Unicode::strcpy(pszDst, tStar);
	}
}
void __stdcall StrFormatInt64(Unicode *pszDst, __int64 nValue, int nMaxLength)
{
	char szNumber[64];
	Unicode *pszOut;
	int nGroup = 0;
	WORD wChar;
	int nLen;
	int i;

#line 1355
	D2ASSERT(nMaxLength > 2);
	if (nValue < 0)
	{
		pszDst->wUnit = '-';
		pszDst++;
		nMaxLength--;
		nValue = -nValue;
	}
	_i64toa(nValue, szNumber, 10);
	nLen = ::strlen(szNumber);
	if (nLen)
	{
		i = (nLen - 1) / 3 + nLen;
		if (i >= 1 && i < --nMaxLength)
		{
			pszOut = pszDst + i;
			pszOut->wUnit = 0;
			while (nLen)
			{
#line 1381
				D2ASSERT(i);
				wChar = (signed char)szNumber[--nLen];
				i--;
				pszOut--;
				pszOut->wUnit = wChar;
				if (++nGroup >= 3)
				{
					nGroup = 0;
					if (i > 0)
					{
						i--;
						(--pszOut)->wUnit = ',';
					}
				}
			}
			return;
		}
	}
	{
		Unicode tStar[2];

		Unicode::toUnicode(tStar, "*", 2);
		Unicode::strcpy(pszDst, tStar);
	}
}
void __stdcall StrFormatUInt64Suffix(Unicode *pszDst, unsigned __int64 nValue, int nMaxLength)
{
	char szNumber[64];
	Unicode *pszOut;
	int nGroup = 0;
	WORD wChar;
	int nSuffix;
	int nLen;
	int i;

#line 1405
	D2ASSERT(nMaxLength > 2);
	_ui64toa(nValue, szNumber, 10);
	nLen = ::strlen(szNumber);
	if (nLen)
	{
		nSuffix = (nLen - 1) / 3 - 1;
		if (nSuffix >= 4)
			nSuffix = 4;
		else if (nSuffix < 0)
			nSuffix = 0;
		nLen -= 3 * nSuffix;
		i = (nLen - 1) / 3 + nLen;
		nMaxLength -= 2;
		if (i >= 1 && i < nMaxLength)
		{
			pszDst[i + 1].wUnit = 0;
			switch (nSuffix)
			{
			case 0:
				pszDst[i].wUnit = 0;
				break;
			case 1:
				pszDst[i].wUnit = sgtGroupThousandSuffix.wUnit;
				break;
			case 2:
				pszDst[i].wUnit = sgtGroupMillionSuffix.wUnit;
				break;
			case 3:
				pszDst[i].wUnit = sgtGroupBillionSuffix.wUnit;
				break;
			case 4:
				pszDst[i].wUnit = sgtGroupTrillionSuffix.wUnit;
				break;
			}
			if (!nLen)
				return;
			pszOut = pszDst + i;
			while (nLen)
			{
#line 1458
				D2ASSERT(i);
				wChar = (signed char)szNumber[--nLen];
				i--;
				pszOut--;
				pszOut->wUnit = wChar;
				if (++nGroup >= 3)
				{
					nGroup = 0;
					if (i > 0)
					{
						i--;
						(--pszOut)->wUnit = ',';
					}
				}
			}
			return;
		}
	}
	{
		Unicode tStar[2];

		Unicode::toUnicode(tStar, "*", 2);
		Unicode::strcpy(pszDst, tStar);
	}
}
