#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Common\\ITEMS\\Items.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"
extern "C" DWORD __stdcall D2CommonOrdinal10274(DWORD);
extern "C" DWORD __stdcall D2CommonOrdinal10280(DWORD);
extern "C" DWORD __stdcall D2CommonOrdinal10299(DWORD);
extern "C" DWORD __stdcall D2CommonOrdinal10300(DWORD);
extern "C" DWORD __stdcall D2CommonOrdinal10497(DWORD, DWORD);
extern "C" DWORD __stdcall D2CommonOrdinal10655(DWORD);
extern "C" DWORD __stdcall D2CommonOrdinal10710(DWORD);
extern "C" DWORD __stdcall D2CommonOrdinal10767(DWORD);
extern "C" DWORD __stdcall D2CommonOrdinal10985(DWORD, DWORD, DWORD);


extern const DWORD sgcadwItemSkillStats[];
extern DWORD sgcnItemSkillStats;

void __stdcall ITEMSCreateItemData(DWORD dwPool, HUNIT hItem)
{
	PTITEMDATA ptItemData;
	int i;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 446
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataInit. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
#line 447
		D2ASSERT(hItem);
#line 448
		D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	}
#line 451
	ptItemData = (PTITEMDATA)D2ALLOCPOOL(dwPool, sizeof(ITEMDATA));
#line 452
	D2ASSERT(ptItemData);
	for (i = 0; i < (int)(sizeof(ITEMDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptItemData)[i] = 0;
	ptItemData->dwOwnerId = (DWORD)-1;
	hItem->uTypeData = (DWORD)ptItemData;
}

void __stdcall ITEMSFreeItemData(DWORD dwPool, HUNIT hItem)
{
	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 467
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataRelease. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
#line 468
		D2ASSERT(hItem);
#line 469
		D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	}
#line 473
	D2FREEPOOL(dwPool, hItem->uTypeData);
}

int __fastcall ITEMSGetLastSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	DWORD i;

#line 481
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		if ((int)StatsGetTotalValue(hItem, sgcadwItemSkillStats[i]) <= 0)
			break;
		nLastStat = sgcadwItemSkillStats[i];
	}
	if (pnFreeStat != NULL && i < sgcnItemSkillStats)
		*pnFreeStat = sgcadwItemSkillStats[i];
	return nLastStat;
}

int __fastcall ITEMSFindSkillStat(HUNIT hItem, int nSkill)
{
	DWORD i;
	int nStat;
	DWORD dwValue;
	int nLevel;
	DWORD dwSkill;

#line 502
	D2ASSERT(hItem);
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		nStat = sgcadwItemSkillStats[i];
		dwValue = StatsGetTotalValue(hItem, nStat);
		if (dwValue == 0)
			return nStat;
		nLevel = 0;
		LoggingUnpackDword((int)dwValue, &dwSkill, &nLevel);
		if ((int)dwSkill == nSkill)
			return nStat;
	}
	return -1;
}

BYTE __stdcall ITEMSGetCategory(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 625
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetBodyLocation. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 630
	D2ASSERT(ptItemData);
	return ptItemData->bCategory;
}

void __stdcall ITEMSSetCategory(HUNIT hItem, BYTE bCategory)
{
	PTITEMDATA ptItemData;

#line 639
	D2ASSERT(hItem);
#line 640
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 643
	D2ASSERT(ptItemData);
	ptItemData->bCategory = bCategory;
}

struct D2SEED * __stdcall ITEMSGetItemSeed(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 656
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetHRand. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return NULL;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 661
	D2ASSERT(ptItemData);
	return &ptItemData->tSeed;
}

void __stdcall ITEMSAdvanceItemSeed(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 670
	D2ASSERT(hItem);
#line 671
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 674
	D2ASSERT(ptItemData);
	SeedInit(&ptItemData->tSeed);
}

DWORD __stdcall ITEMSGetItemSeedValue(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 683
	D2ASSERT(hItem);
#line 684
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 687
	D2ASSERT(ptItemData);
	return ptItemData->dwSeedValue;
}

void __stdcall ITEMSSetItemSeedValue(HUNIT hItem, DWORD dwSeedValue)
{
	PTITEMDATA ptItemData;

#line 696
	D2ASSERT(hItem);
#line 697
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 700
	D2ASSERT(ptItemData);
	ptItemData->dwSeedValue = dwSeedValue;
}

DWORD __stdcall ITEMSDataGetModType(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 709
	D2ASSERT(hItem);
#line 710
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 713
	D2ASSERT(ptItemData);
	return ptItemData->dwModType;
}

void __stdcall ITEMSDataSetModType(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 722
	D2ASSERT(hItem);
#line 723
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 726
	D2ASSERT(ptItemData);
	ptItemData->dwModType = dwValue;
}

DWORD __stdcall ITEMSDataGetMagicPrefixAt(HUNIT hItem, int nIndex)
{
	PTITEMDATA ptItemData;

#line 735
	D2ASSERT(hItem);
#line 736
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 739
	D2ASSERT(ptItemData);
	return ptItemData->adwMagicPrefixes[nIndex];
}

void __stdcall ITEMSDataSetMagicPrefixAt(HUNIT hItem, DWORD dwValue, int nIndex)
{
	PTITEMDATA ptItemData;

#line 748
	D2ASSERT(hItem);
#line 749
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 752
	D2ASSERT(ptItemData);
	ptItemData->adwMagicPrefixes[nIndex] = dwValue;
}

DWORD __stdcall ITEMSDataGetMagicSuffixAt(HUNIT hItem, int nIndex)
{
	PTITEMDATA ptItemData;

#line 761
	D2ASSERT(hItem);
#line 762
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 765
	D2ASSERT(ptItemData);
	return ptItemData->adwMagicSuffixes[nIndex];
}

void __stdcall ITEMSDataSetMagicSuffixAt(HUNIT hItem, DWORD dwValue, int nIndex)
{
	PTITEMDATA ptItemData;

#line 774
	D2ASSERT(hItem);
#line 775
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 778
	D2ASSERT(ptItemData);
	ptItemData->adwMagicSuffixes[nIndex] = dwValue;
}

DWORD __stdcall ITEMSDataGetRarePrefix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 787
	D2ASSERT(hItem);
#line 788
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 791
	D2ASSERT(ptItemData);
	return ptItemData->dwRarePrefix;
}

void __stdcall ITEMSDataSetRarePrefix(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 800
	D2ASSERT(hItem);
#line 801
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 804
	D2ASSERT(ptItemData);
	ptItemData->dwRarePrefix = dwValue;
}

DWORD __stdcall ITEMSDataGetRareSuffix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 813
	D2ASSERT(hItem);
#line 814
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 817
	D2ASSERT(ptItemData);
	return ptItemData->dwRareSuffix;
}

void __stdcall ITEMSDataSetRareSuffix(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 826
	D2ASSERT(hItem);
#line 827
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 830
	D2ASSERT(ptItemData);
	ptItemData->dwRareSuffix = dwValue;
}

#define ITEMSDataTestFlags(hItem, dwMask) ITEMSDataTestFlagsDebug(hItem, dwMask, __LINE__, D2_THIS_FILE)

DWORD __stdcall ITEMSDataTestFlagsDebug(HUNIT hItem, DWORD dwMask, int nLine, const char *pszFile)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataTestFlags. From FILE: %s  LINE: %d", pszFile, nLine);
		return 0;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 848
	D2ASSERT(ptItemData);
	return ptItemData->dwFlags & dwMask;
}

void __stdcall ITEMSDataSetFlags(HUNIT hItem, DWORD dwMask, DWORD fSet)
{
	PTITEMDATA ptItemData;

#line 857
	D2ASSERT(hItem);
#line 858
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 861
	D2ASSERT(ptItemData);
	if (fSet)
		ptItemData->dwFlags |= dwMask;
	else
		ptItemData->dwFlags &= ~dwMask;
}

DWORD __stdcall ITEMSDataGetFlags(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 870
	D2ASSERT(hItem);
#line 871
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 874
	D2ASSERT(ptItemData);
	return ptItemData->dwFlags;
}

DWORD __stdcall ITEMSDataTestCmdFlags(HUNIT hItem, DWORD dwMask)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 887
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataTestCmdFlags. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 892
	D2ASSERT(ptItemData);
	return ptItemData->dwCmdFlags & dwMask;
}

void __stdcall ITEMSDataSetCmdFlags(HUNIT hItem, DWORD dwMask, DWORD fSet)
{
	PTITEMDATA ptItemData;

#line 901
	D2ASSERT(hItem);
#line 902
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 905
	D2ASSERT(ptItemData);
	if (fSet)
		ptItemData->dwCmdFlags |= dwMask;
	else
		ptItemData->dwCmdFlags &= ~dwMask;
}

DWORD __stdcall ITEMSDataGetCmdFlags(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 914
	D2ASSERT(hItem);
#line 915
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 918
	D2ASSERT(ptItemData);
	return ptItemData->dwCmdFlags;
}

void __stdcall ITEMSDataSetMagicPrefix(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 927
	D2ASSERT(hItem);
#line 928
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 931
	D2ASSERT(ptItemData);
	if (dwValue == 65535)
		dwValue = 0xFFFFFFFF;
	ptItemData->dwMagicPrefix = dwValue;
}

DWORD __stdcall ITEMSDataGetMagicPrefix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 943
	D2ASSERT(hItem);
#line 944
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 947
	D2ASSERT(ptItemData);
	return ptItemData->dwMagicPrefix;
}

void __stdcall ITEMSDataSetMagicSuffix(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 956
	D2ASSERT(hItem);
#line 957
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 960
	D2ASSERT(ptItemData);
	if (dwValue == 65535)
		dwValue = 0xFFFFFFFF;
	ptItemData->dwMagicSuffix = dwValue;
}

DWORD __stdcall ITEMSDataGetMagicSuffix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 972
	D2ASSERT(hItem);
#line 973
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 976
	D2ASSERT(ptItemData);
	return ptItemData->dwMagicSuffix;
}

DWORD __stdcall ITEMSGetLevelId(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 989
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetLevelId. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return -1;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 994
	D2ASSERT(ptItemData);
#line 995
	D2ASSERT(ptItemData->nLevelId != 0);
	return ptItemData->nLevelId;
}

void __stdcall ITEMSSetLevelId(HUNIT hItem, DWORD nLevelId)
{
	PTITEMDATA ptItemData;

#line 1004
	D2ASSERT(hItem);
#line 1005
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1008
	D2ASSERT(ptItemData);
	if ((int)nLevelId <= 0)
		nLevelId = 1;
	ptItemData->nLevelId = nLevelId;
}

BYTE __stdcall ITEMSDataGetPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1023
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetPage. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 255;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1028
	D2ASSERT(ptItemData);
	return ptItemData->bPage;
}

void __stdcall ITEMSDataSetPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1037
	D2ASSERT(hItem);
#line 1038
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1041
	D2ASSERT(ptItemData);
	ptItemData->bPage = bValue;
}

BYTE __stdcall ITEMSDataGetSwapPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1050
	D2ASSERT(hItem);
#line 1051
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1054
	D2ASSERT(ptItemData);
	return ptItemData->bSwapPage;
}

void __stdcall ITEMSDataSetSwapPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1063
	D2ASSERT(hItem);
#line 1064
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1067
	D2ASSERT(ptItemData);
	ptItemData->bSwapPage = bValue;
}

BYTE __stdcall ITEMSDataGetPreviousPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1077
	D2ASSERT(hItem);
#line 1078
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1081
	D2ASSERT(ptItemData);
	return ptItemData->bPreviousPage;
}

void __stdcall ITEMSDataSetPreviousPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1090
	D2ASSERT(hItem);
#line 1091
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1094
	D2ASSERT(ptItemData);
	ptItemData->bPreviousPage = bValue;
}

char * __stdcall ITEMSGetNameBuffer(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1103
	D2ASSERT(hItem);
#line 1104
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1107
	D2ASSERT(ptItemData);
	return ptItemData->achBuf;
}

void __stdcall ITEMSSetNameBuffer(HUNIT hItem, const char *pszSrc)
{
	PTITEMDATA ptItemData;

#line 1116
	D2ASSERT(hItem);
#line 1117
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1120
	D2ASSERT(ptItemData);
	strcpy(ptItemData->achBuf, pszSrc);
}

BYTE __stdcall ITEMSDataGetEarLevel(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1129
	D2ASSERT(hItem);
#line 1130
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1133
	D2ASSERT(ptItemData);
	return ptItemData->bEarLevel;
}

void __stdcall ITEMSDataSetEarLevel(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1142
	D2ASSERT(hItem);
#line 1143
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1146
	D2ASSERT(ptItemData);
	ptItemData->bEarLevel = bValue;
}

BYTE __stdcall ITEMSDataGetGfxIndex(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1155
	D2ASSERT(hItem);
#line 1156
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1159
	D2ASSERT(ptItemData);
	return ptItemData->bGfxIndex;
}

void __stdcall ITEMSDataSetGfxIndex(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1168
	D2ASSERT(hItem);
#line 1169
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1172
	D2ASSERT(ptItemData);
	ptItemData->bGfxIndex = bValue;
}

struct ITEMMODCOSTREC
{
	DWORD	field_00;
	DWORD	field_04;
};
typedef struct ITEMMODCOSTREC ITEMMODCOSTREC;

static ITEMMODCOSTREC sgtModCostTbl[] =
{
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 1, 8 }, { 1, 8 },
	{ 1, 8 }, { 1, 8 }, { 1, 8 }, { 1, 8 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 2, 100 }, { 0, 0 }, { 2, 100 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 2, 100 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 },
};
static DWORD sgnModCostSize = arrsize(sgtModCostTbl);

static DWORD __fastcall ITEMSCostCalcByDefense(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType);
static DWORD __fastcall ITEMSCostCalcPlain(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType);

static ITEMTRANSLATEREC sgTranslateTbl[NUM_ITEM_TRANSLATE_ENTRIES] =
{
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 2, 51, 0, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, ITEMSCostCalcByDefense },
	{ 3, 50, 0, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, ITEMSCostCalcByDefense },
	{ 4, 52, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 255, NULL },
	{ 5, 56, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 3, NULL },
	{ 6, 56, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 3, NULL },
	{ 7, 52, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 3, NULL },
	{ 8, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 3, NULL },
	{ 9, 52, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 3, NULL },
	{ 10, 52, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 3, NULL },
	{ 11, 52, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 3, NULL },
	{ 12, 52, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 3, NULL },
	{ 13, 52, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 3, NULL },
	{ 14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 15, 50, 0, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, ITEMSCostCalcByDefense },
	{ 16, 50, 0, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, ITEMSCostCalcByDefense },
	{ 17, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 255, NULL },
	{ 18, 52, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 3, NULL },
	{ 19, 50, 0, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, ITEMSCostCalcByDefense },
	{ 20, 53, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 3, NULL },
	{ 21, 52, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 3, NULL },
	{ 22, 52, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 3, NULL },
	{ 23, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 24, 46, 36, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 25, 46, 36, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 26, 46, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 27, 47, 0, 0, 1, 0, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 28, 46, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 29, 46, 36, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 30, 46, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 31, 46, 36, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 32, 46, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 33, 46, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1, 1, NULL },
	{ 34, 46, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 35, 47, 0, 0, 1, 0, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 36, 46, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 1, NULL },
	{ 37, 50, 0, 0, 1, 1, 0, 1, 1, 1, 0, 0, 0, ITEMSCostCalcByDefense },
	{ 38, 48, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 3, NULL },
	{ 39, 52, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 40, 52, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 3, ITEMSCostCalcPlain },
	{ 41, 52, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 3, NULL },
	{ 42, 49, 32, 0, 1, 0, 1, 0, 1, 1, 0, 1, 1, NULL },
	{ 43, 49, 28, 0, 1, 0, 1, 0, 1, 1, 0, 1, 1, NULL },
	{ 44, 49, 33, 0, 1, 0, 1, 0, 1, 1, 0, 1, 1, NULL },
	{ 45, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 46, 45, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 47, 45, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 48, 45, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 49, 45, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 50, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 51, 50, 54, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 52, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 53, 52, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 54, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 55, 46, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
	{ 56, 52, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 255, NULL },
};
static int sgTranslateTblSize = NUM_ITEM_TRANSLATE_ENTRIES;

static char *sgapszRingInvFiles[] = { "invrin1", "invrin2", "invrin3", "invrin4", "invrin5" };
static int sgnRingInvFiles = arrsize(sgapszRingInvFiles);
static char *sgapszAmuletInvFiles[] = { "invamu1", "invamu2", "invamu3" };
static int sgnAmuletInvFiles = arrsize(sgapszAmuletInvFiles);

static DWORD sgcadwVendorQuests[4] = { 4, 9, 17, 41 };
extern const DWORD sgcadwItemsUnused[2]; const DWORD sgcadwItemsUnused[2] = { 3, 11 };
const DWORD sgcadwItemSkillStats[] = { 107, 108, 109 };
DWORD sgcnItemSkillStats = arrsize(sgcadwItemSkillStats);

static DWORD sgPotionTierTbl1[5] =
	{ 540110952u, 540176488u, 540242024u, 540307560u, 540373096u };
static int sgnPotionTierCount1 = 5;
static DWORD sgPotionTierTbl2[5] =
	{ 540110957u, 540176493u, 540242029u, 540307565u, 540373101u };
static int sgnPotionTierCount2 = 5;
static DWORD sgPotionTierTbl3[2] =
	{ 543979122u, 544437874u };
static int sgnPotionTierCount3 = 2;

struct ITEMWCLASSREC
{
	DWORD	dwCode;
	WORD	wIndex;
	WORD	unobserved_6;
};
typedef struct ITEMWCLASSREC ITEMWCLASSREC;

static ITEMWCLASSREC sgtWClassTbl[] =
{
	{ 544698210, 1, 0 },
	{ 544434225, 2, 0 },
	{ 544499761, 3, 0 },
	{ 543585395, 4, 0 },
	{ 544434226, 5, 0 },
	{ 544499762, 6, 0 },
	{ 544694904, 7, 0 },
};
static DWORD sgnWClassTblSize = arrsize(sgtWClassTbl);

static DWORD sgItemField00Tbl[4] =
	{ 7u, 5u, 6u, 4u };
static DWORD sgdwItemField00TblSize = 4;

static BYTE sgabRepairSlots[12] = { 0, 1, 0, 1, 1, 1, 0, 0, 1, 1, 1, 0 };

static DWORD sgadwNoStackQualities[] = { 0, 4, 5, 6, 7 };
static DWORD sgdwNoStackQualities = arrsize(sgadwNoStackQualities);

DWORD __stdcall ITEMSGetTranslateTblFirst(int eType)
{
#line 1187
	D2ASSERT(eType <= sgTranslateTblSize);
	return sgTranslateTbl[eType].field_00;
}

DWORD __stdcall ITEMSTestTypeIdentifiable(int eType)
{
#line 1203
	D2ASSERT(eType <= sgTranslateTblSize);
	return sgTranslateTbl[eType].dwIdentifiable;
}


DWORD __stdcall ITEMSTestRepairable(HUNIT hItem)
{
	int eType;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1217
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSCanBeRepaired. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	if (!ITEMSDataTestFlags(hItem, 16))
		return 0;
	if (ITEMSGetTypeThrowableNoCheck(hItem->dwClassId))
		return 0;
	if (hItem->eType != UNIT_ITEM)
		eType = 1;
	else
		eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
#line 1249
	D2ASSERT(eType <= sgTranslateTblSize);
	return sgTranslateTbl[eType].dwRepairable;
}

static __inline int ITEMSGetTypeFast(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

	if (UnitGetType(hItem) != UNIT_ITEM)
		return 1;
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1699
	D2ASSERT(ptItemStats);
	return ptItemStats->type;
}

int __stdcall ITEMSGetShootsByIndex(int eType)
{
	if (eType != 27)
		return (eType != 35) ? 0 : 6;
	return 5;
}

int __stdcall ITEMSGetShoots(HUNIT hItem)
{
	if (!hItem)
		return 0;
	switch (ITEMSGetTypeFast(hItem))
	{
	case 27:
		return 5;
	case 35:
		return 6;
	}
	return 0;
}

int __stdcall ITEMSGetQuiverByIndex(int eType)
{
	switch (eType)
	{
	case 5:
		return 27;
	case 6:
		return 35;
	}
	return 0;
}

int __stdcall ITEMSGetQuiver(HUNIT hItem)
{
	if (!hItem)
		return 0;
	return ITEMSGetQuiverByIndex(ITEMSGetTypeFast(hItem));
}

BOOL __stdcall ITEMSAutoStacksByIndex(int eType)
{
#line 1339
	D2ASSERT(eType <= sgTranslateTblSize);
	return sgTranslateTbl[eType].dwAutoStacks;
}

BOOL __stdcall ITEMSAutoStacks(HUNIT hItem)
{
#line 1350
	return ITEMSAutoStacksByIndex(ITEMSGetType(hItem));
}

BOOL __stdcall ITEMSIsReload(HUNIT hItem)
{
	int eType;

#line 1358
	eType = ITEMSGetType(hItem);
#line 1366
	D2ASSERT(eType <= sgTranslateTblSize);
	switch (eType)
	{
	case 5:
	case 6:
	case 33:
	case 42:
	case 43:
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSIsReEquip(HUNIT hItem)
{
#line 1387
	switch (ITEMSGetType(hItem))
	{
	case 33:
	case 38:
	case 42:
	case 43:
		return TRUE;
	}
	return FALSE;
}

BYTE __stdcall ITEMSGetStorePage(HUNIT hItem)
{
	int eType;

#line 1413
	eType = ITEMSGetType(hItem);
#line 1425
	D2ASSERT(eType <= sgTranslateTblSize);
	return sgTranslateTbl[eType].bStorePage;
}

BYTE __stdcall ITEMSGetVarInvGfx(HUNIT hItem)
{
	int eType;

#line 1436
	eType = ITEMSGetType(hItem);
#line 1444
	D2ASSERT(eType <= sgTranslateTblSize);
	switch (eType)
	{
	case 10:
		return (BYTE)sgnRingInvFiles;
	case 12:
		return (BYTE)sgnAmuletInvFiles;
	}
	return 0;
}

const char * __stdcall ITEMSGetVarInvGfxFile(HUNIT hItem, int nVariant)
{
	int eType;
	int nMax;

#line 1463
	eType = ITEMSGetType(hItem);
#line 1474
	D2ASSERT(eType <= sgTranslateTblSize);
	switch (eType)
	{
	case 10:
		nMax = sgnRingInvFiles - 1;
		nVariant = max(nVariant, 0);
		return sgapszRingInvFiles[nVariant < nMax ? nVariant : nMax];
	case 12:
		nMax = sgnAmuletInvFiles - 1;
		nVariant = max(nVariant, 0);
		return sgapszAmuletInvFiles[nVariant < nMax ? nVariant : nMax];
	}
	return NULL;
}

BOOL __stdcall ITEMSIsMagicOnly(HUNIT hItem)
{
#line 1495
	switch (ITEMSGetType(hItem))
	{
	case 10:
	case 12:
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSIsNormalOnly(HUNIT hItem)
{
#line 1519
	switch (ITEMSGetType(hItem))
	{
	case 7:
	case 9:
	case 18:
	case 20:
	case 22:
	case 38:
	case 40:
	case 41:
		return TRUE;
	}
	return FALSE;
}

DWORD __stdcall ITEMSGetTypeWClass(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1549
	D2ASSERT(hItem);
#line 1550
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1553
	D2ASSERT(ptStats);
	return ptStats->wclass;
}

DWORD __stdcall ITEMSGetTypeTwoHandedWClass(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1562
	D2ASSERT(hItem);
#line 1563
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1566
	D2ASSERT(ptStats);
	return ptStats->dwTwoHandedWClass;
}

DWORD __stdcall ITEMSGetTypeCode(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1580
	D2ASSERT(hItem);
#line 1581
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1584
	D2ASSERT(ptStats);
	return ptStats->code;
}

DWORD __stdcall ITEMSGetTypeAlternateGfxOrCode(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1593
	D2ASSERT(hItem);
#line 1594
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1597
	D2ASSERT(ptStats);
	if (ptStats->alternategfx != 0)
		return ptStats->alternategfx;
	return ptStats->code;
}

BYTE __stdcall ITEMSGetTypeComponent(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1606
	D2ASSERT(hItem);
#line 1607
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1610
	D2ASSERT(ptStats);
	return ptStats->component;
}

void __stdcall ITEMSGetTypeInvWidthHeight(HUNIT hItem, BYTE *pbInvWidth, BYTE *pbInvHeight, const char *pszFile, int nLine)
{
	PTITEMTYPEDATA ptStats;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1627
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSGetItemDimensions. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return;
	}
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1632
	D2ASSERT(ptStats);
	*pbInvWidth = ptStats->invwidth;
	*pbInvHeight = ptStats->invheight;
}

void __stdcall ITEMSGetTypeBodyLocs(HUNIT hItem, BYTE *pbBodyLoc1, BYTE *pbBodyLoc2)
{
	PTITEMTYPEDATA ptStats;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1650
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSGetBodyLocs. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return;
	}
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1664
	D2ASSERT(ptStats);
	if (ptStats != NULL)
	{
		*pbBodyLoc1 = ptStats->bodyloc1;
		*pbBodyLoc2 = ptStats->bodyloc2;
	}
}

DWORD __stdcall ITEMSGetTypeDebug(HUNIT hItem, const char *pszFile, int nLine)
{
	PTITEMTYPEDATA ptItemStats;
	DWORD dwClassId;

	if (!hItem)
	{
		ErrorManagerLog("ITEMSGetTypeDebug: Null item.  File:%s  Line:%d", pszFile, nLine);
#line 1681
		D2ASSERT(hItem);
	}
	if (UnitGetType(hItem) != UNIT_ITEM)
		return 1;
	dwClassId = hItem->dwClassId;
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwClassId);
#line 1699
	D2ASSERT(ptItemStats);
	return ptItemStats->type;
}

DWORD __stdcall ITEMSGetTypeNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 1699
	D2ASSERT(ptItemStats);
	return ptItemStats->type;
}

BYTE __stdcall ITEMSGetTypeLevel(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1708
	D2ASSERT(hItem);
#line 1709
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1712
	D2ASSERT(ptStats);
	return ptStats->level;
}

DWORD __stdcall ITEMSMaskFlags(DWORD dwFlagsA, DWORD dwFlagsB)
{
	return dwFlagsA & dwFlagsB;
}

void __stdcall ITEMSSetOrClearFlags(DWORD *pdwFlags, DWORD dwMask, DWORD fSet)
{
	if (fSet)
		*pdwFlags |= dwMask;
	else
		*pdwFlags &= ~dwMask;
}

static int __fastcall ITEMSCalcRequiredLevel(HUNIT hItem, BOOL fScale);

static int ITEMSSumSocketedStat(HUNIT hItem, int nStat)
{
	PTINVLISTNODE ptNode;
	int nSum;
	DWORD dwInventory;

	nSum = 0;
	if (ITEMSGetTypeHasInv(hItem))
	{
		dwInventory = hItem->ptInventory;
		for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)dwInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			HUNIT hSocketed = INVENTORYNodeGetKeyA(ptNode);
			if (hItem->dwMode == 1)
				nSum += StatsUnitGetValue(hSocketed, nStat);
		}
	}
	return nSum;
}

DWORD __stdcall ITEMSTestFitsInventorySpace(HUNIT hItem, HUNIT hOwner, BOOL fSockets, int *pnFitsWidth, int *pnFitsHeight, int *pnFitsCount)
{
	PTITEMTYPEDATA ptItemStats;
	DWORD dwSocketFlag;
	int nStatVal;
	int nWidthScaled, nHeightScaled;
	int nWidthStatResult, nHeightStatResult, nCountStatResult;
	int nSocketSum;
	int nOrd10715Result;
	int fFitsWidth, fFitsHeight, fFitsCount;
	int eType;

#line 1771
	D2ASSERT(hItem);
#line 1772
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	fFitsWidth = 1;
	fFitsHeight = 1;
	fFitsCount = 1;
	dwSocketFlag = ITEMSDataTestFlags(hItem, 16);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1779
	D2ASSERT(ptItemStats);

	nHeightScaled = nWidthScaled = 0;
	nStatVal = (int)StatsGetTotalValue(hItem, 91);
	if (nStatVal != 0)
	{
		nWidthScaled = ((int)ptItemStats->reqstr * nStatVal) / 100;
		nHeightScaled = ((int)ptItemStats->reqdex * nStatVal) / 100;
	}

	nWidthStatResult = StatsUnitGetValue(hOwner, 0);
	if (nWidthStatResult > 0 && nWidthStatResult < (int)ptItemStats->reqstr + nWidthScaled)
		fFitsWidth = 0;
	else if (fSockets && StatsTestModifying(hItem))
	{
		nSocketSum = ITEMSSumSocketedStat(hItem, 0);
		nWidthStatResult -= nSocketSum;
		if (nWidthStatResult > 0 && nWidthStatResult < (int)ptItemStats->reqstr + nWidthScaled)
			fFitsWidth = 0;
	}

	nHeightStatResult = StatsUnitGetValue(hOwner, 2);
	if (nHeightStatResult > 0 && nHeightStatResult < (int)ptItemStats->reqdex + nHeightScaled)
		fFitsHeight = 0;
	else if (fSockets)
	{
		nSocketSum = ITEMSSumSocketedStat(hItem, 2);
		nHeightStatResult -= nSocketSum;
		if (nHeightStatResult > 0 && nHeightStatResult < (int)ptItemStats->reqdex + nHeightScaled)
			fFitsHeight = 0;
	}

	if (dwSocketFlag != 0)
	{
		nOrd10715Result = ITEMSGetRequiredLevel(hItem);
		if (nOrd10715Result != -1)
		{
			nCountStatResult = StatsUnitGetValue(hOwner, 12);
			if (nCountStatResult > 0 && nCountStatResult < nOrd10715Result)
				fFitsCount = 0;
		}
	}

	if (pnFitsWidth != NULL)
		*pnFitsWidth = fFitsWidth;
	if (pnFitsHeight != NULL)
		*pnFitsHeight = fFitsHeight;
	if (pnFitsCount != NULL)
		*pnFitsCount = fFitsCount;

	if (fFitsWidth && fFitsHeight && fFitsCount && dwSocketFlag != 0)
	{
		if (UnitGetType(hItem) == UNIT_ITEM)
			eType = ITEMSGetTypeNoCheck(hItem->dwClassId);
		else
			eType = 1;
		if (eType != 18 || StatsUnitGetValue(hItem, 70) > 0)
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSTestUbercodeUnsetNoCheck(DWORD dwItemClassIndex)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(dwItemClassIndex);
	if (!ITEMSIsAByIndex(dwItemClassIndex, 50) && !ITEMSIsAByIndex(dwItemClassIndex, 45))
		return FALSE;
	if (ptItemStats->ubercode != 538976304)
		return FALSE;
	if (ITEMSGetTypeNoCheck(dwItemClassIndex) == 38)
		return FALSE;
	return ptItemStats->quest == 0;
}

BOOL __stdcall ITEMSTestUbercodeUnset(HUNIT hItem)
{
#line 1902
	D2ASSERT(hItem);
#line 1903
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
	return ITEMSTestUbercodeUnsetNoCheck(hItem->dwClassId);
}


static int __fastcall ITEMSCalcRequiredLevel(HUNIT hItem, BOOL fScale)
{
	int nLevel;
	PTMAGICAFFIXTXT ptPrefix;
	PTMAGICAFFIXTXT ptSuffix;
	PTUNIQUEITEMSTXT ptUniqueMods;
	PTSETITEMSTXT ptSetMods;
	PTSKILLSTXT ptSkill;
	DWORD dwStat;
	DWORD dwModType;
	int i;

	dwModType = ITEMSDataGetModType(hItem);
	nLevel = -1;
	switch (dwModType)
	{
	case 4:
		ptPrefix = (PTMAGICAFFIXTXT)ItemTblsGetMagicAffix((DWORD)(ITEMSDataGetMagicPrefixAt(hItem, 0)));
		ptSuffix = (PTMAGICAFFIXTXT)ItemTblsGetMagicAffix((DWORD)(ITEMSDataGetMagicSuffixAt(hItem, 0)));
		if (ptPrefix && nLevel <= ptPrefix->level)
			nLevel = ptPrefix->level;
		if (ptSuffix && nLevel <= ptSuffix->level)
			nLevel = ptSuffix->level;
		break;
	case 6:
		for (i = 0; i < 3; i++)
		{
			ptPrefix = (PTMAGICAFFIXTXT)ItemTblsGetMagicAffix((DWORD)(ITEMSDataGetMagicPrefixAt(hItem, i)));
			ptSuffix = (PTMAGICAFFIXTXT)ItemTblsGetMagicAffix((DWORD)(ITEMSDataGetMagicSuffixAt(hItem, i)));
			if (ptPrefix && nLevel <= ptPrefix->level)
				nLevel = ptPrefix->level;
			if (ptSuffix && nLevel <= ptSuffix->level)
				nLevel = ptSuffix->level;
		}
		break;
	case 7:
		ptUniqueMods = (PTUNIQUEITEMSTXT)ItemTblsGetUniqueItem((DWORD)(ITEMSDataGetUniqueOrSetRow(hItem)));
		if (ptUniqueMods && nLevel <= ptUniqueMods->level)
			nLevel = ptUniqueMods->level;
		break;
	case 5:
		ptSetMods = (PTSETITEMSTXT)ItemTblsGetSetItem((DWORD)(ITEMSDataGetUniqueOrSetRow(hItem)));
		if (ptSetMods && nLevel <= ptSetMods->level)
			nLevel = ptSetMods->level;
		break;
	}
	if (nLevel != -1 && fScale)
	{
		nLevel = nLevel * 3 / 4;
		if (nLevel < 1)
			nLevel = 1;
	}
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		dwStat = StatsGetTotalValue(hItem, (DWORD)(sgcadwItemSkillStats[i]));
		if (dwStat)
		{
			DWORD dwSkill;
			int nSkillLevel;

			LoggingUnpackDword((int)dwStat, &dwSkill, &nSkillLevel);
			ptSkill = (PTSKILLSTXT)DataTblsGetSkill((DWORD)dwSkill);
#line 2019
			D2ASSERT(ptSkill);
			if ((int)ptSkill->reqlevel > nLevel)
				nLevel = ptSkill->reqlevel;
		}
	}
	if (ITEMSTestUbercodeUnset(hItem) && nLevel < 25)
		nLevel = 25;
	return nLevel;
}

int __stdcall ITEMSGetRequiredLevel(HUNIT hItem)
{
	return ITEMSCalcRequiredLevel(hItem, TRUE);
}

DWORD __stdcall ITEMSTestTypeBodyLocEqual(HUNIT hItem, DWORD dwValue)
{
	BYTE bBodyLoc1, bBodyLoc2;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 2048
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSCheckBodyLocation. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	ITEMSGetTypeBodyLocs(hItem, &bBodyLoc1, &bBodyLoc2);
	if (bBodyLoc1 == dwValue || bBodyLoc2 == dwValue)
		return TRUE;
	return FALSE;
}

DWORD __stdcall ITEMSGetTypeThrowableNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 2085
	D2ASSERT(ptItemStats);
	return ptItemStats->throwable;
}

DWORD __stdcall ITEMSGetTypeThrowable(HUNIT hItem)
{
#line 2095
	D2ASSERT(hItem);
#line 2096
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeThrowableNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeMissileType(HUNIT hUnit)
{
	PTITEMTYPEDATA ptStats;

#line 2105
	D2ASSERT(hUnit);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hUnit->dwClassId);
	return ptStats->missiletype;
}

BYTE __stdcall ITEMSGetTypeRangeAdder(HUNIT hUnit)
{
	PTITEMTYPEDATA ptStats;

	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hUnit->dwClassId);
	return ptStats->rangeadder;
}

DWORD __stdcall ITEMSTestTypeWClassEqualNoCheck(DWORD dwItemClassIndex, DWORD dwValue)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 2126
	D2ASSERT(ptItemStats);
	return ptItemStats->wclass == dwValue;
}

DWORD __stdcall ITEMSTestTypeWClassEqual(HUNIT hItem, DWORD dwValue)
{
#line 2139
	D2ASSERT(hItem);
#line 2140
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSTestTypeWClassEqualNoCheck(hItem->dwClassId, dwValue);
}

DWORD __stdcall ITEMSGetTypeTwoHandedNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 2150
	D2ASSERT(ptItemStats);
	return ptItemStats->bTwoHanded;
}

DWORD __stdcall ITEMSGetTypeTwoHanded(HUNIT hItem)
{
#line 2159
	D2ASSERT(hItem);
#line 2160
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeTwoHandedNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeStackable(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2169
	D2ASSERT(hItem);
#line 2170
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2172
	D2ASSERT(ptItemStats);
	return ptItemStats->stackable;
}

DWORD __stdcall ITEMSGetTypeBelt(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2181
	D2ASSERT(hItem);
#line 2182
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2184
	D2ASSERT(ptItemStats);
	return ptItemStats->belt;
}

DWORD __stdcall ITEMSTestTypeGroupMatch(HUNIT hItem1, HUNIT hItem2)
{
	PTITEMTYPEDATA ptStats1, ptStats2;
	BOOL fFound1, fFound2;
	DWORD dwClass1, dwClass2;
	DWORD i;

	if (hItem1 && hItem2)
	{
		dwClass1 = hItem1->dwClassId;
		dwClass2 = hItem2->dwClassId;
		if (dwClass1 == dwClass2)
			return TRUE;
		ptStats1 = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwClass1);
		ptStats2 = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwClass2);

		fFound1 = FALSE;
		fFound2 = FALSE;
		for (i = 0; i < sgnPotionTierCount1; i++)
		{
			if (!fFound1 && ptStats1->code == sgPotionTierTbl1[i])
				fFound1 = TRUE;
			if (!fFound2 && ptStats2->code == sgPotionTierTbl1[i])
				fFound2 = TRUE;
			if (fFound1 && fFound2)
				return TRUE;
		}

		fFound1 = FALSE;
		fFound2 = FALSE;
		for (i = 0; i < sgnPotionTierCount2; i++)
		{
			if (!fFound1 && ptStats1->code == sgPotionTierTbl2[i])
				fFound1 = TRUE;
			if (!fFound2 && ptStats2->code == sgPotionTierTbl2[i])
				fFound2 = TRUE;
			if (fFound1 && fFound2)
				return TRUE;
		}

		fFound1 = FALSE;
		fFound2 = FALSE;
		for (i = 0; i < sgnPotionTierCount3; i++)
		{
			if (!fFound1 && ptStats1->code == sgPotionTierTbl3[i])
				fFound1 = TRUE;
			if (!fFound2 && ptStats2->code == sgPotionTierTbl3[i])
				fFound2 = TRUE;
			if (fFound1 && fFound2)
				return TRUE;
		}
	}
	return FALSE;
}

DWORD __stdcall ITEMSTestAutobeltOrFits(PTINVENTORY ptInventory, HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2293
	D2ASSERT(hItem);
#line 2294
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2296
	D2ASSERT(ptItemStats);
	if (!(ptItemStats->autobelt)) {
		if (INVENTORYTestItemFits(ptInventory, hItem) == (DWORD)-1)
			return FALSE; }
	return TRUE;
}

DWORD __stdcall ITEMSGetTypeUseable(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 2316
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSIsUseable. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2321
	D2ASSERT(ptItemStats);
	return ptItemStats->useable;
}

DWORD __stdcall ITEMSGetTypeUnique(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2330
	D2ASSERT(hItem);
#line 2331
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2334
	D2ASSERT(ptItemStats);
	return ptItemStats->unique;
}

DWORD __stdcall ITEMSGetTypeQuest(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2343
	D2ASSERT(hItem);
#line 2344
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2347
	D2ASSERT(ptItemStats);
	return ptItemStats->quest;
}


static DWORD __fastcall ITEMSCostCalcByDefense(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType)
{
	int nDefense;

	nDefense = StatsUnitCalcArmorClass(hItem);
	if (ptItemStats->maxac - ptItemStats->minac + 1 != 0 && ptItemStats->maxac != 0)
		return (DWORD)(nDefense * dwCost) / (DWORD)ptItemStats->minac;
	return dwCost;
}

static DWORD __fastcall ITEMSCostCalcPlain(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType)
{
	return dwCost;
}

PTITEMSTATCOSTTXT __stdcall ItemTblsGetItemStatCost(int nStat);

void __fastcall ITEMSGetStatModsCost(HUNIT hItem, DWORD dwCost, DWORD *pdwCost)
{
	ITEMMODCOSTREC *ptModCost;
	PTITEMSTATCOSTTXT ptItemStatCost;
	int nBonus;
	int nValue;
	DWORD i;

	*pdwCost = 0;
#line 2453
	D2ASSERT(sgnModCostSize < NUM_STATS);
	for (i = 0; i < NUM_STATS; i++)
	{
		nBonus = StatsUnitGetBonusValue(hItem, i);
		if (nBonus == 0)
			continue;
		nValue = nBonus;
		if ((DWORD)i < sgnModCostSize)
		{
			ptModCost = &sgtModCostTbl[i];
			if (ptModCost->field_04 != 0 && ptModCost->field_00 != 0)
			{
				if (ptModCost->field_04 == 2)
					nValue = nBonus / ptModCost->field_04;
				else
					nValue = nBonus >> ptModCost->field_04;
			}
		}
		if (nValue < 0)
			nValue = -nValue;
		ptItemStatCost = ItemTblsGetItemStatCost(i);
		if (ptItemStatCost == NULL)
			continue;
		*pdwCost += ptItemStatCost->add * nValue;
		if (ptItemStatCost->multiply != 0 && ptItemStatCost->divide != 0)
			*pdwCost += (DWORD)(ptItemStatCost->multiply * dwCost) / (DWORD)(ptItemStatCost->divide * 4);
	}
}

DWORD __fastcall ITEMSGetRepairCost(HUNIT hItem, DWORD dwCost)
{
	int nMaxDurability; (void)((int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize);
	int nMissing;
	DWORD dwRepair;

	nMaxDurability = StatsUnitCalcMaxDurability(hItem);
	if (nMaxDurability > 0)
	{
		nMissing = ((nMaxDurability - ((int)D2CommonOrdinal10497((DWORD)hItem, (DWORD)72))) << 10) / nMaxDurability;
		dwRepair = max(1, (nMissing * dwCost + 512) >> 10);
	}
	else
		dwRepair = 0;
	return dwRepair;
}

static int ITEMSGetTypeOrOne(HUNIT hUnit)
{
	if (UnitGetType(hUnit) != UNIT_ITEM)
		return 1;
	return (int)D2CommonOrdinal10710((DWORD)(hUnit->dwClassId));
}

static BOOL ITEMSTestSkillItem(HUNIT hItem)
{
	int eType;

	eType = ITEMSGetTypeOrOne(hItem);
	if (eType < 24 || eType > 26)
		return FALSE;
	return TRUE;
}

static DWORD ITEMSGetSkillStatsCost(HUNIT hItem, DWORD dwCost)
{
	DWORD dwStat;
	DWORD dwSkill;
	int nLevel;
	BYTE bRow;
	DWORD dwSum;
	DWORD dwSumCubed;
	int i;
	PTSKILLSTXT ptSkill;

	if (!ITEMSTestSkillItem(hItem))
		return 0;
	dwSum = 0;
	dwSumCubed = 0;
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		dwStat = StatsGetTotalValue(hItem, sgcadwItemSkillStats[i]);
		if (dwStat == 0)
			continue;
		LoggingUnpackDword(dwStat, &dwSkill, &nLevel);
		ptSkill = DataTblsGetSkill(dwSkill);
		bRow = ptSkill->skillrow + 1;
		dwSum += nLevel * bRow;
		dwSumCubed += nLevel * bRow * bRow * bRow;
	}
	return (dwSum + 10) * dwCost / 5 + dwSumCubed * 200;
}

static DWORD ITEMSGetSellCost(DWORD dwCost)
{
	return dwCost >> 2;
}

static __inline DWORD __fastcall ITEMSGetRepairCostInline(HUNIT hItem, DWORD dwCost)
{
	int nMaxDurability;
	int nMissing;
	DWORD dwRepair;

	nMaxDurability = StatsUnitCalcMaxDurability(hItem);
	if (nMaxDurability > 0)
	{
		nMissing = ((nMaxDurability - StatsUnitGetValue(hItem, 72)) << 10) / nMaxDurability;
		dwRepair = max(1, (nMissing * dwCost + 512) >> 10);
	}
	else
		dwRepair = 0;
	return dwRepair;
}
static PFNITEMCOSTCALC ITEMSGetCostCalc(int eType)
{
#line 2550
	D2ASSERT(eType <= sgTranslateTblSize);
	return sgTranslateTbl[eType].pfnCostCalc;
}

DWORD __stdcall ITEMSGetPrice(HUNIT hItem, DWORD dwCapFlag, DWORD dwQuestArg, int nVendor, int nMode)
{
	DWORD dwQuantity;
	PTITEMSTXT ptItemStats;
	int nClass;
	int eItemType;
	DWORD dwCost;
	DWORD dwAdd;
	DWORD dwModType;
	BOOL fFixed;
	BOOL fSocketed;
	BOOL fAffixed;
	BOOL fBit10;
	PTBOOKSTXT ptBookMods;
	PTMAGICAFFIXTXT ptPrefix;
	PTMAGICAFFIXTXT ptSuffix;
	PTRAREAFFIXTXT ptRare1;
	PTRAREAFFIXTXT ptRare2;
	int nMaxDurability;
	DWORD hItemInventory;
	DWORD dwNode;
	HUNIT hSocket;
	BYTE bAct;
	DWORD dwQuest;
	DWORD dwMax;
	PFNITEMCOSTCALC pfnCostCalc;

	fFixed = FALSE;
	dwQuantity = ((int)D2CommonOrdinal10497((DWORD)hItem, (DWORD)70));
	ptItemStats = (PTITEMSTXT)ItemTblsFindItemByCode((ITEMSGetTypeCode(hItem)), (&nClass));
	eItemType = (int)ITEMSGetTypeNoCheck(nClass);
	fAffixed = FALSE;
	fSocketed = FALSE;
#line 2570
	if (ITEMSDataTestFlags(hItem, 131072))
		return 1;

	if (((int)D2CommonOrdinal10767((DWORD)(ITEMSGetTypeOrOne(hItem)))))
	{
		dwCost = max(5, dwQuantity >> 2);
		fFixed = TRUE;
	}
	else if (eItemType == 18)
	{
		ptBookMods = (PTBOOKSTXT)ItemTblsGetBook((DWORD)(ITEMSDataGetMagicSuffixAt(hItem, 0)));
#line 2583
		D2ASSERT(ptBookMods);
		dwCost = ptBookMods->costpercharge * dwQuantity + ptBookMods->basecost;
		fFixed = TRUE;
	}
	else if (eItemType == 22)
	{
		ptBookMods = (PTBOOKSTXT)ItemTblsGetBook((DWORD)(ITEMSDataGetMagicSuffixAt(hItem, 0)));
#line 2590
		D2ASSERT(ptBookMods);
		dwCost = ptBookMods->costpercharge * 2;
		fFixed = TRUE;
	}
	else
	{
		dwCost = ptItemStats->cost;
		if (ITEMSGetTypeStackable(hItem) && dwQuantity > 1)
			dwCost *= dwQuantity;
	}

	if (nMode == 2)
	{
		dwCost = (dwCost * 5 + 600) * 5;
		if (ITEMSIsA(hItem, 50))
			dwCost >>= 1;
		if (dwCost > 800000)
			dwCost = 800000;
		return dwCost;
	}

	if (ITEMSGetTypeHasInv(hItem))
	{
		hItemInventory = hItem->ptInventory;
#line 2622
		D2ASSERT(hItemInventory);
		if (D2CommonOrdinal10280((DWORD)hItemInventory) > 0)
		{
			fFixed = TRUE;
			fSocketed = TRUE;
		}
	}
#line 2633
	fBit10 = ITEMSDataTestFlags(hItem, 16) != 0;
	dwModType = ITEMSDataGetModType(hItem);
	ptPrefix = (PTMAGICAFFIXTXT)ItemTblsGetMagicAffix((DWORD)(ITEMSDataGetMagicPrefixAt(hItem, 0)));
	ptSuffix = (PTMAGICAFFIXTXT)ItemTblsGetMagicAffix((DWORD)(ITEMSDataGetMagicSuffixAt(hItem, 0)));
	if (fBit10 && !fFixed)
	{
		DWORD dwModsCost;
		int nMul, nDiv;

		dwAdd = 0;
		if (ptPrefix != NULL)
		{
			if ((nMul = ptPrefix->multiply) > 0 && (nDiv = ptPrefix->divide) > 0)
				dwAdd = (DWORD)(nMul * dwCost) / (DWORD)nDiv;
			dwAdd += ptPrefix->add;
		}
		if (ptSuffix != NULL)
		{
			if ((nMul = ptSuffix->multiply) > 0 && (nDiv = ptSuffix->divide) > 0)
				dwAdd += (DWORD)(nMul * dwCost) / (DWORD)nDiv;
			dwAdd += ptSuffix->add;
		}
		ITEMSGetStatModsCost(hItem, dwCost, &dwModsCost);
		dwAdd += dwModsCost;
		if (dwModType == 6)
		{
			ptRare1 = (PTRAREAFFIXTXT)ItemTblsGetRareAffix((DWORD)(ITEMSDataGetRarePrefix(hItem)));
			ptRare2 = (PTRAREAFFIXTXT)ItemTblsGetRareAffix((DWORD)(ITEMSDataGetRareSuffix(hItem)));
			if (ptRare1 != NULL)
			{
				if ((nDiv = ptRare1->divide) > 0 && (nMul = ptRare1->multiply) > 0)
					dwAdd += (DWORD)(nMul * dwCost) / (DWORD)nDiv;
				dwAdd += ptRare1->add;
			}
			if (ptRare2 != NULL)
			{
				if ((nDiv = ptRare2->divide) > 0 && (nMul = ptRare2->multiply) > 0)
					dwAdd += (DWORD)(nMul * dwCost) / (DWORD)nDiv;
				dwAdd += ptRare2->add;
			}
		}
		dwCost += dwAdd;
		if (dwAdd != 0)
			fAffixed = TRUE;
		}
	if (fBit10 && !fSocketed)
		dwCost += ITEMSGetSkillStatsCost(hItem, dwCost);

	if (dwModType == 1)
		dwCost = ITEMSGetSellCost(dwCost);
	else if (eItemType < NUM_ITEM_TRANSLATE_ENTRIES)
	{
		pfnCostCalc = ITEMSGetCostCalc(eItemType);
		if (pfnCostCalc != NULL)
			dwCost = pfnCostCalc(hItem, ptItemStats, dwCost, dwModType);
	}

	if (!((int)D2CommonOrdinal10767((DWORD)(ITEMSGetTypeOrOne(hItem)))) && !ITEMSGetTypeThrowable(hItem))
	{
		nMaxDurability = StatsUnitCalcMaxDurability(hItem);
		if (nMaxDurability != 0 && nMaxDurability != ((int)D2CommonOrdinal10497((DWORD)hItem, (DWORD)72)) && nMode == 1)
			dwCost = (DWORD)(((((int)D2CommonOrdinal10497((DWORD)hItem, (DWORD)72)) << 10) / nMaxDurability) * dwCost) >> 10;
	}

	if (fSocketed)
	{
		dwCost <<= 1;
		if (ITEMSGetTypeHasInv(hItem))
		{
			hItemInventory = hItem->ptInventory;
			for (dwNode = (DWORD)((void *)D2CommonOrdinal10274((DWORD)hItemInventory)); dwNode != 0; dwNode = D2CommonOrdinal10299((DWORD)dwNode))
			{
				hSocket = (HUNIT)D2CommonOrdinal10300((DWORD)dwNode);
				if (hSocket != NULL && ITEMSGetTypeOrOne(hSocket) == 20)
					dwCost += ((PTITEMSTXT)ItemTblsGetItemStats((DWORD)(hSocket->dwClassId)))->cost / 10;
			}
		}
	}

	switch (nVendor)
	{
	case 147:
		if (nMode == 0)
			dwCost += dwCost >> 4;
		else if (nMode == 1)
			dwCost = ITEMSGetSellCost(dwCost);
		bAct = 0;
		break;
	case 154:
		bAct = 0;
		if (nMode != 0)
		{
			if (nMode == 1)
				dwCost = ITEMSGetSellCost(dwCost);
			else
			{
				dwCost = ITEMSGetRepairCostInline(hItem, dwCost >> 3);
				goto priced;
			}
		}
		else
			dwCost -= dwCost >> 4;
		break;
	case 178:
		bAct = 1;
		if (nMode != 0)
		{
			if (nMode == 1)
				dwCost = ITEMSGetSellCost(dwCost);
			else
				dwCost = ITEMSGetRepairCostInline(hItem, dwCost >> 3);
		}
		break;
	case 177:
	case 199:
	case 202:
		if (nMode == 1)
			dwCost = ITEMSGetSellCost(dwCost);
		bAct = 1;
		break;
	case 253:
		bAct = 2;
		if (nMode != 0)
		{
			if (nMode == 1)
				dwCost = ITEMSGetSellCost(dwCost);
			else
				dwCost = ITEMSGetRepairCost(hItem, dwCost >> 3);
		}
		break;
	case 257:
		bAct = 3;
		if (nMode != 0)
		{
			if (nMode == 1)
				dwCost = ITEMSGetSellCost(dwCost);
			else
				dwCost = ITEMSGetRepairCost(hItem, dwCost >> 3);
		}
		break;
	case 252:
	case 254:
	case 255:
		if (nMode == 1)
			dwCost = ITEMSGetSellCost(dwCost);
		bAct = 2;
		break;
	case 405:
		if (nMode == 1)
			dwCost = ITEMSGetSellCost(dwCost);
		bAct = 3;
		break;
	default:
		if (nMode == 1)
			dwCost = ITEMSGetSellCost(dwCost);
		bAct = 0;
		break;
	}
	if (nMode == 0)
	{
		dwQuest = sgcadwVendorQuests[bAct];
		if (dwQuest != 41 && ((BOOL)D2CommonOrdinal10985((DWORD)dwQuestArg, (DWORD)dwQuest, (DWORD)0)) == 1)
			dwCost = dwCost * 90 / 100;
	}

priced:
	if (dwCost <= 0)
		return 1;
	if (fAffixed == TRUE && nMode == 0)
		dwCost += 100;
	else if (nMode == 1)
	{
		if (dwCapFlag == 0)
		{
			dwMax = (bAct + 1) * 5000;
			if (dwMax < dwCost)
				dwCost = dwMax;
		}
		else if ((int)dwCost > 25000)
			dwCost = 25000;
	}
	return dwCost;
}

DWORD __stdcall ITEMSGetTypeMaxStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 2909
	D2ASSERT(ptItemStats);
	return ptItemStats->maxstack;
}

DWORD __stdcall ITEMSGetTypeMaxStack(HUNIT hItem)
{
#line 2918
	D2ASSERT(hItem);
#line 2919
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeMaxStackNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeMinStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 2929
	D2ASSERT(ptItemStats);
	return ptItemStats->minstack;
}

DWORD __stdcall ITEMSGetTypeMinStack(HUNIT hItem)
{
#line 2938
	D2ASSERT(hItem);
#line 2939
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeMinStackNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSTestTypeBitfieldFourthBit(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2948
	D2ASSERT(hItem);
#line 2949
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2951
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 8;
}

BYTE __stdcall ITEMSGetSpellIcon(HUNIT hItem)
{
	PTBOOKSTXT ptBookMods;
	PTITEMSTXT ptItemStats;

#line 2963
	D2ASSERT(hItem);
#line 2964
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	if (ITEMSGetType(hItem) == 18 || ITEMSGetType(hItem) == 22)
	{
		ptBookMods = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 2968
		D2ASSERT(ptBookMods);
		return ptBookMods->spellicon;
	}
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 2972
	D2ASSERT(ptItemStats);
	return ptItemStats->spellicon;
}

BYTE __stdcall ITEMSGetTypeDurWarning(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2983
	D2ASSERT(hItem);
#line 2984
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2986
	D2ASSERT(ptItemStats);
	return ptItemStats->durwarning;
}

BYTE __stdcall ITEMSGetTypeQntWarning(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2995
	D2ASSERT(hItem);
#line 2996
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2998
	D2ASSERT(ptItemStats);
	return ptItemStats->qntwarning;
}

DWORD __stdcall ITEMSGetTypeStrBonus(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3007
	D2ASSERT(hItem);
#line 3008
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3011
	D2ASSERT(ptItemStats);
	return ptItemStats->strbonus;
}

DWORD __stdcall ITEMSGetTypeDexBonus(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3020
	D2ASSERT(hItem);
#line 3021
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3024
	D2ASSERT(ptItemStats);
	return ptItemStats->dexbonus;
}

DWORD __stdcall ITEMSGetTypeHasInvNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3034
	D2ASSERT(ptItemStats);
	return ptItemStats->hasinv;
}

DWORD __stdcall ITEMSGetTypeHasInv(HUNIT hItem)
{
#line 3043
	D2ASSERT(hItem);
#line 3044
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeHasInvNoCheck(hItem->dwClassId);
}

BOOL __stdcall ITEMSTestTypeHasDurability(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3053
	D2ASSERT(hItem);
#line 3054
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3056
	D2ASSERT(ptItemStats);
	if (ptItemStats->durability > 0)
	{
		if (ptItemStats->nodurability == 0)
			return TRUE;
	}
	return FALSE;
}

DWORD __stdcall ITEMSTestKeepsRolledQuality(HUNIT hItem)
{
	int eType;

#line 3069
	D2ASSERT(hItem);
#line 3070
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
#line 3078
	D2ASSERT(eType <= sgTranslateTblSize);
	return sgTranslateTbl[eType].dwKeepsRolledQuality;
}

int __stdcall ITEMSGetStaffMods(HUNIT hItem)
{
#line 3087
	D2ASSERT(hItem);
#line 3088
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	switch (ITEMSGetTypeNoCheck(hItem->dwClassId))
	{
	case 24:
		return 3;
	case 25:
		return 2;
	case 26:
		return 1;
	}
	return 5;
}

BYTE __stdcall ITEMSGetTypeGemSocketsNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3120
	D2ASSERT(ptItemStats);
	return ptItemStats->gemsockets;
}

BYTE __stdcall ITEMSGetTypeGemSockets(HUNIT hItem)
{
#line 3130
	D2ASSERT(hItem);
#line 3131
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeGemSocketsNoCheck(hItem->dwClassId);
}

BYTE __stdcall ITEMSCurGemSockets(HUNIT hItem)
{
#line 3140
	D2ASSERT(hItem);
#line 3141
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeGemSocketsNoCheck(hItem->dwClassId);
}

void __stdcall ITEMSSetGemSockets(HUNIT hItem, int nSockets)
{
}

int __stdcall ITEMSGemApplyTypeByIndex(DWORD nIndex)
{
	switch (ITEMSGetTypeNoCheck(nIndex))
	{
	case 2:
		return 2;
	case 37:
		return 1;
	}
#line 3196
	D2ASSERT(ITEMSIsAByIndex(nIndex, ITEMTYPE_WEAPON_TYPE));
	return 0;
}

int __stdcall ITEMSGemApplyType(HUNIT hItem)
{
#line 3207
	D2ASSERT(hItem);
#line 3208
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGemApplyTypeByIndex(hItem->dwClassId);
}

BOOL __stdcall ITEMSIsGem(HUNIT hItem)
{
#line 3221
	switch (ITEMSGetType(hItem))
	{
	case 20:
		return TRUE;
	}
	return FALSE;
}

DWORD __stdcall ITEMSGetRuneWord(HUNIT hItem)
{
	return 0;
}

BOOL __stdcall ITEMSIsAByIndex(DWORD dwItemClassIndex, int nType)
{
	PTITEMTYPEDATA ptItemStats;
	int anTypeStack[16];
	int nStackIndex;
	int eType;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 1699
	D2ASSERT(ptItemStats);
	eType = (int)ptItemStats->type;
	if (!nType)
		return TRUE;
	if (!eType)
		return FALSE;
	nStackIndex = 0;
	anTypeStack[0] = eType;
	for (;;)
	{
		if (nType == eType)
			return TRUE;
#line 3345
		D2ASSERT(eType <= sgTranslateTblSize);
		if (sgTranslateTbl[eType].nEquiv1)
		{
			anTypeStack[nStackIndex++] = sgTranslateTbl[eType].nEquiv1;
			if (sgTranslateTbl[eType].nEquiv2)
				anTypeStack[nStackIndex++] = sgTranslateTbl[eType].nEquiv2;
		}
		if (nStackIndex >= 14)
			break;
		if (nStackIndex == 0)
			return FALSE;
		eType = anTypeStack[--nStackIndex];
	}
#line 3353
	D2ASSERT(nStackIndex < 14);
	return FALSE;
}

BOOL __stdcall ITEMSIsA(HUNIT hItem, int nType)
{
	if (!hItem)
		return FALSE;
#line 3368
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSIsAByIndex(hItem->dwClassId, nType);
}

DWORD __stdcall ITEMSTestTypeBitfieldFirstBit(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3378
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 1;
}

DWORD __stdcall ITEMSTestTypeBitfieldSecondBit(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3388
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 2;
}

DWORD __stdcall ITEMSTestTypeBitfieldThirdBit(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3398
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 4;
}

BOOL __stdcall ITEMSTestTypeSellableNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3408
	D2ASSERT(ptItemStats);
	if (!(ptItemStats->quest >= 1)) {
		if (ptItemStats->type != 39)
			return TRUE; }
	return FALSE;
}

DWORD __stdcall ITEMSDataGetUniqueOrSetRow(HUNIT hItem)
{
	PTITEMDATA ptItemData; (void)((int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize + (int)sgnModCostSize);

#line 3426
	D2ASSERT(hItem);
#line 3427
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 3429
	D2ASSERT(ptItemData);
	return ptItemData->dwUniqueOrSetRow;
}

void __stdcall ITEMSDataSetUniqueOrSetRow(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 3438
	D2ASSERT(hItem);
#line 3439
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 3441
	D2ASSERT(ptItemData);
	ptItemData->dwUniqueOrSetRow = dwValue;
}

void __stdcall ITEMSDataSetOwnerId(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 3449
	D2ASSERT(hItem);
#line 3450
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 3452
	D2ASSERT(ptItemData);
	ptItemData->dwOwnerId = dwValue;
}

DWORD __stdcall ITEMSDataGetOwnerId(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 3460
	D2ASSERT(hItem);
#line 3461
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 3463
	D2ASSERT(ptItemData);
	return ptItemData->dwOwnerId;
}

DWORD __stdcall ITEMSTestHasBodyLoc(HUNIT hItem)
{
	BYTE bBodyLoc1, bBodyLoc2;
	int eType;

#line 3472
	D2ASSERT(hItem);
#line 3473
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ITEMSGetTypeBodyLocs(hItem, &bBodyLoc1, &bBodyLoc2);
	if (bBodyLoc1 == 0 && bBodyLoc2 == 0)
		return 0;
	if (hItem->eType != UNIT_ITEM)
		eType = 1;
	else
		eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
#line 3489
	D2ASSERT(eType <= sgTranslateTblSize);
	return sgTranslateTbl[eType].dwHasBodyLoc;
}

DWORD __stdcall ITEMSGetZeroB(HUNIT hItem)
{
#line 3499
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return 0;
}

DWORD __stdcall ITEMSGetConstantFive(HUNIT hItem)
{
#line 3517
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return 5;
}

WORD __stdcall ITEMSGetWClassIndex(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;
	DWORD i;

	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 3557
	D2ASSERT(ptItemStats);
	for (i = 0; i < sgnWClassTblSize; i++)
	{
		if (ptItemStats->wclass == sgtWClassTbl[i].dwCode)
			return sgtWClassTbl[i].wIndex;
	}
	return 0;
}

BOOL __stdcall ITEMSTestTypeTransmogrifyNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3573
	D2ASSERT(ptItemStats);
	return ptItemStats->Transmogrify != 0;
}

BOOL __stdcall ITEMSTestTypeTransmogrify(HUNIT hItem)
{
#line 3586
	D2ASSERT(hItem);
#line 3587
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSTestTypeTransmogrifyNoCheck(hItem->dwClassId);
}

BOOL __stdcall ITEMSTestModTypeMagicOrAbove(HUNIT hItem)
{
	DWORD dwModType;
	DWORD i;

	dwModType = ITEMSDataGetModType(hItem);
	for (i = 0; i < sgdwItemField00TblSize; i++)
	{
		if (dwModType == sgItemField00Tbl[i])
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSTestSellable(HUNIT hItem)
{
#line 3618
	if (!(ITEMSDataTestFlags(hItem, 4096) != 0)) {
		return ITEMSTestTypeSellableNoCheck(hItem->dwClassId); }
	return FALSE;
}

BYTE __stdcall ITEMSGetTypeHitClass(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 3630
	D2ASSERT(hItem);
#line 3631
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3633
	D2ASSERT(ptStats);
	return ptStats->bHitClass;
}

BOOL __stdcall ITEMSTestOneOrTwoHanded(HUNIT hPlayer, HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3642
	D2ASSERT(hItem);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3645
	D2ASSERT(ptItemStats);
	if (ptItemStats->bOneOrTwoHanded != 0)
		return TRUE;
#line 3651
	D2ASSERT(hPlayer);
	if (hPlayer->eType == UNIT_PLAYER && hPlayer->dwClassId == 4 && ITEMSGetType(hItem) == 30 && ITEMSGetTypeTwoHanded(hItem))
		return TRUE;
	return FALSE;
}

#define NUM_ICLASSES		9
#define NUM_ITRANSFORMS		21

static void ITEMSPackTransform(int nClass, int nTransform, BYTE *pbTransform)
{
#line 3682
	D2ASSERT(nClass < NUM_ICLASSES);
#line 3683
	D2ASSERT(nTransform < NUM_ITRANSFORMS);
	*pbTransform = (BYTE)((nTransform & 31) + (nClass << 5));
}

BYTE * __stdcall ITEMSGetColorTransform(HUNIT hUnit, HUNIT hItemUnit, BYTE *pbTransform, BOOL fInventory)
{
	HUNIT hItem = hItemUnit;
	PTITEMSTXT ptItemStats;
	PTITEMSTXT ptGemItemStats;
	PTGEMSTXT ptGemMods;
	DWORD dwQuality;
	DWORD ptInventory;
	void *pNode;
	HUNIT hGem;
	DWORD i;

	if (hItem == NULL)
		return NULL;
	if (hUnit != NULL && StatsGetState(hUnit, 16) && ITEMSIsA(hItem, 46))
	{
		ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
		return D2CMPPalShiftGetTransform(ptItemStats->Transform, 9);
	}
	dwQuality = ITEMSDataGetModType(hItem);
	if (dwQuality == 4 || dwQuality == 6)
	{
		for (i = 0; i < 3; i++)
		{
			DWORD dwAffix;
			PTMAGICAFFIXTXT ptMagicMods;

			dwAffix = ITEMSDataGetMagicSuffixAt(hItem, i);
			if (dwAffix == (DWORD)-1)
				continue;
			ptMagicMods = ItemTblsGetMagicAffix(dwAffix);
#line 3719
			D2ASSERT(ptMagicMods);
			if (ptMagicMods->transform)
			{
				PTITEMSTXT ptAffixStats = ItemTblsGetItemStats(hItem->dwClassId);

				ITEMSPackTransform(ptAffixStats->Transform, ptMagicMods->transformcolor, pbTransform);
				if (fInventory)
					return D2CMPPalShiftGetTransform(ptAffixStats->InvTrans, ptMagicMods->transformcolor);
				return D2CMPPalShiftGetTransform(ptAffixStats->Transform, ptMagicMods->transformcolor);
			}
		}
		for (i = 0; i < 3; i++)
		{
			DWORD dwAffix;
			PTMAGICAFFIXTXT ptMagicMods;

			dwAffix = ITEMSDataGetMagicPrefixAt(hItem, i);
			if (dwAffix == (DWORD)-1)
				continue;
			ptMagicMods = ItemTblsGetMagicAffix(dwAffix);
#line 3737
			D2ASSERT(ptMagicMods);
			if (ptMagicMods->transform)
			{
				PTITEMSTXT ptAffixStats = ItemTblsGetItemStats(hItem->dwClassId);

				ITEMSPackTransform(ptAffixStats->Transform, ptMagicMods->transformcolor, pbTransform);
				if (fInventory)
					return D2CMPPalShiftGetTransform(ptAffixStats->InvTrans, ptMagicMods->transformcolor);
				return D2CMPPalShiftGetTransform(ptAffixStats->Transform, ptMagicMods->transformcolor);
			}
		}
		return NULL;
	}
	if (dwQuality == 7)
	{
		DWORD dwRow = ITEMSDataGetUniqueOrSetRow(hItem);
		PTUNIQUEITEMSTXT ptUniqueMods;
		PTITEMSTXT ptUniqueStats;

		ptUniqueMods = ItemTblsGetUniqueItem(dwRow);
#line 3752
		D2ASSERT(ptUniqueMods);
		if (!ptUniqueMods->transform)
			return NULL;
		ptUniqueStats = ItemTblsGetItemStats(hItem->dwClassId);
		ITEMSPackTransform(ptUniqueStats->Transform, ptUniqueMods->transformcolor, pbTransform);
		if (fInventory)
		{
			if (!ptUniqueMods->invtransform)
				return NULL;
			return D2CMPPalShiftGetTransform(ptUniqueStats->InvTrans, ptUniqueMods->transformcolor);
		}
		return D2CMPPalShiftGetTransform(ptUniqueStats->Transform, ptUniqueMods->transformcolor);
	}
	if (dwQuality == 5)
	{
		DWORD dwRow = ITEMSDataGetUniqueOrSetRow(hItem);
		PTSETITEMSTXT ptSetItemMods;
		PTITEMSTXT ptSetStats;

		ptSetItemMods = ItemTblsGetSetItem(dwRow);
#line 3768
		D2ASSERT(ptSetItemMods);
		if (!ptSetItemMods->transform)
			return NULL;
		ptSetStats = ItemTblsGetItemStats(hItem->dwClassId);
		ITEMSPackTransform(ptSetStats->Transform, ptSetItemMods->transformcolor, pbTransform);
		if (fInventory)
			return D2CMPPalShiftGetTransform(ptSetStats->InvTrans, ptSetItemMods->transformcolor);
		return D2CMPPalShiftGetTransform(ptSetStats->Transform, ptSetItemMods->transformcolor);
	}
	if (!ITEMSGetTypeHasInv(hItem))
		return NULL;
	if (ITEMSGetTypeGemSockets(hItem) <= 0)
		return NULL;
	if (!ITEMSDataTestFlags(hItem, 2048))
		return NULL;
	ptInventory = hItem->ptInventory;
	pNode = INVENTORYGetCategoryListHead((PTINVENTORY)ptInventory);
	if (pNode == NULL)
		return NULL;
	hGem = INVENTORYNodeGetKeyA((PTINVLISTNODE)pNode);
	if (hGem == NULL)
		return NULL;
	if (UnitGetType(hGem) != UNIT_ITEM)
		return NULL;
	if (ITEMSGetType(hGem) != 20)
		return NULL;
	ptGemItemStats = ItemTblsGetItemStats(hGem->dwClassId);
#line 3795
	D2ASSERT(ptGemItemStats);
	ptGemMods = ItemTblsGetGem(ptGemItemStats->gemoffset);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
	ITEMSPackTransform(ptItemStats->Transform, ptGemMods->transform, pbTransform);
	if (fInventory)
		return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptGemMods->transform);
	return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptGemMods->transform);
}

static BOOL ITEMSTestSetOrMagic(DWORD dwQuality)
{
	return dwQuality == 5 || dwQuality == 4;
}

static BOOL ITEMSTestRareOrUnique(DWORD dwQuality)
{
	return dwQuality == 6 || dwQuality == 7;
}

BOOL __stdcall ITEMSTestModifiable(HUNIT hItem)
{
	DWORD dwClass;
	DWORD dwQuality;
	PTITEMSTXT ptItemStats;

#line 3816
	if (ITEMSGetType(hItem) == 4)
		return FALSE;
#line 3817
	if (ITEMSDataTestFlags(hItem, 4096))
		return FALSE;
	dwClass = hItem->dwClassId;
	if (!ITEMSTestTypeBitfieldFirstBit(dwClass))
		return FALSE;
	if (ITEMSGetTypeThrowable(hItem))
		return FALSE;
	ptItemStats = (PTITEMSTXT)ItemTblsGetItemStats((DWORD)dwClass);
	if (ptItemStats->quest && ITEMSGetTypeCode(hItem) != 543647084)
		return FALSE;
#line 3852
	if (ITEMSGetTypeHasInv(hItem) && ITEMSGetTypeGemSockets(hItem) > 0 && ITEMSDataTestFlags(hItem, 2048))
		return FALSE;
	dwQuality = D2CommonOrdinal10655((DWORD)hItem);
	if (ITEMSTestSetOrMagic(dwQuality) || ITEMSTestRareOrUnique(dwQuality))
		return FALSE;
	return TRUE;
}

DWORD __stdcall ITEMSGetAllRepairCosts(void *pGame, HUNIT hUnit, int nVendor, DWORD dwCapFlag, DWORD dwQuestArg, void (__fastcall *pfnRepair)(void *pGame, HUNIT hItem, HUNIT hUnit))
{
	DWORD dwTotal;
	DWORD ptInventory;
	PTINVLISTNODE ptNode;
	PTINVLISTNODE ptNext;
	HUNIT hItem;
	int nCategory;
	int nMaxDurability;
	int nDurability;

	dwTotal = 0;
	ptInventory = hUnit->ptInventory;
	ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)ptInventory);
	while (ptNode != NULL)
	{
		ptNext = INVENTORYNodeGetNext(ptNode);
		nCategory = INVENTORYNodeGetCategory(ptNode);
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (nCategory == 3 && sgabRepairSlots[INVENTORYFindSlotIndex((PTINVENTORY)ptInventory, hItem)])
		{
			nMaxDurability = StatsUnitCalcMaxDurability(hItem);
			nDurability = StatsUnitGetValue(hItem, 72);
			if (nMaxDurability && nDurability != nMaxDurability)
			{
				dwTotal += ITEMSGetPrice(hItem, dwCapFlag, dwQuestArg, nVendor, 3);
				if (pfnRepair)
					pfnRepair(pGame, hItem, hUnit);
			}
		}
		ptNode = ptNext;
	}
	return dwTotal;
}

BOOL __stdcall ITEMSTestCanStack(HUNIT hItem1, HUNIT hItem2)
{
	DWORD dwQuality1, dwQuality2;
	DWORD dwValue1;
	DWORD i;

	if (!(!ITEMSGetTypeStackable(hItem1)))
	{
		if (!ITEMSGetTypeStackable(hItem2))
			return FALSE;
		if (hItem1->eType != hItem2->eType)
			return FALSE;
		if (hItem1->dwClassId != hItem2->dwClassId)
			return FALSE;
		dwQuality1 = ITEMSDataGetModType(hItem1);
		dwQuality2 = ITEMSDataGetModType(hItem2);
		if (dwQuality1 != dwQuality2)
			return FALSE;
		for (i = 0; i < sgdwNoStackQualities; i++)
		{
			if (dwQuality1 == sgadwNoStackQualities[i])
				return FALSE;
			if (dwQuality2 == sgadwNoStackQualities[i])
				return FALSE; }
		dwValue1 = ITEMSDataGetUniqueOrSetRow(hItem1);
		if (dwValue1 != ITEMSDataGetUniqueOrSetRow(hItem2))
			return FALSE;
		if (StatsUnitGetValue(hItem1, 21) != StatsUnitGetValue(hItem2, 21))
			return FALSE;
		if (StatsUnitGetValue(hItem1, 22) == StatsUnitGetValue(hItem2, 22))
			return TRUE;

	}
	return FALSE;
}

BOOL __stdcall ITEMSValidateQuantity(HUNIT hUnit)
{
	int n;

	if (!(hUnit == NULL)) {
		n = StatsUnitGetValue(hUnit, 70);
		if (n >= 0)
			return TRUE;
		if (!StatsGetTotalValue(hUnit, 125))
			return FALSE;
		StatsUnitSetValue(hUnit, 70, 0);
		return TRUE; }
	return FALSE;
}

BOOL __stdcall ITEMSTestSetComplete(HUNIT hUnit, HUNIT hItem)
{
	BYTE abFound[6];
	DWORD nFound;
	DWORD dwSetId;
	PTSETITEMSTXT ptSetMods;
	PTSETITEMINFO ptSetItemInfo;
	PTINVLISTNODE ptNode;
	HUNIT hEquip;
	PTITEMSTXT ptItemStats;
	DWORD i;

	if (hItem == NULL)
		return FALSE;
	if (ITEMSDataGetModType(hItem) != 5)
		return FALSE;
	for (i = 0; i < 6; i++)
		abFound[i] = 0;
	nFound = 0;
	dwSetId = ITEMSDataGetUniqueOrSetRow(hItem);
	ptSetMods = ItemTblsGetSetItem(dwSetId);
#line 4031
	D2ASSERT(ptSetMods);
	ptSetItemInfo = ptSetMods->items;
#line 4033
	D2ASSERT(ptSetItemInfo);
	if (hUnit->ptInventory != 0)
	{
		for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hUnit->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			if (INVENTORYNodeGetCategory(ptNode) != 3)
				continue;
			hEquip = INVENTORYNodeGetKeyA(ptNode);
			if (hEquip == NULL)
				continue;
			if (ITEMSDataGetModType(hEquip) != 5)
				continue;
			if (ITEMSDataGetUniqueOrSetRow(hEquip) != dwSetId)
				continue;
			ptItemStats = ItemTblsGetItemStats(hEquip->dwClassId);
#line 4044
			D2ASSERT(ptItemStats);
			for (i = 0; i < 6; i++)
			{
				if (ptItemStats->code == ptSetItemInfo[i].item && !abFound[i])
				{
					abFound[i] = 1;
					nFound++;
				}
			}
		}
	}
	return nFound == ptSetMods->numitems;
}

DWORD __stdcall ITEMSRecalculateSetItemMods(HUNIT hOwner, HUNIT hItem, DWORD dwArg3)
{
	return 0;
}

DWORD __stdcall ITEMSGetSetCompletionRecord(HUNIT hOwner, HUNIT hItem, DWORD dwArg3)
{
	return 0;
}

PTSETITEMINFO __stdcall ITEMSGetSetItemInfo(HUNIT hItem)
{
	PTSETITEMSTXT ptSetMods;
	PTSETITEMINFO ptSetItemInfo;
	PTITEMSTXT ptItemStats;
	int i;

	if (hItem == NULL)
		return NULL;
	if (ITEMSDataGetModType(hItem) != 5)
		return NULL;
	ptSetMods = ItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
#line 4136
	D2ASSERT(ptSetMods);
	ptSetItemInfo = ptSetMods->items;
#line 4139
	D2ASSERT(ptSetItemInfo);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 4142
	D2ASSERT(ptItemStats);
	for (i = 0; i < 6; i++)
	{
		if (ptItemStats->code == ptSetItemInfo[i].item)
			return &ptSetItemInfo[i];
	}
	return NULL;
}

int __stdcall ITEMSGetIndexInSet(HUNIT hItem)
{
	PTSETITEMSTXT ptSetMods;
	PTSETITEMINFO ptSetItemInfo;
	PTITEMSTXT ptItemStats;
	int i;

	if (hItem == NULL)
		return 0;
	if (ITEMSDataGetModType(hItem) != 5)
		return 0;
	ptSetMods = ItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
#line 4164
	D2ASSERT(ptSetMods);
	ptSetItemInfo = ptSetMods->items;
#line 4167
	D2ASSERT(ptSetItemInfo);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 4170
	D2ASSERT(ptItemStats);
	for (i = 0; i < 6; i++)
	{
		if (ptItemStats->code == ptSetItemInfo[i].item)
			return i;
	}
	return 0;
}

BOOL __stdcall ITEMSTestEffectsActive(HUNIT hItem)
{
#line 4193
	if (hItem != NULL && !ITEMSDataTestFlags(hItem, 256)
		&& !ITEMSDataTestFlags(hItem, 16384))
		return TRUE;
	return FALSE;
}

DWORD __stdcall ITEMSCountUnidentified(HUNIT hUnit)
{
	DWORD dwNode;
	HUNIT hItem;
	DWORD dwResult;
	int nCount;
	DWORD ptInventory;

	ptInventory = hUnit->ptInventory;
	nCount = 0;
	dwNode = (DWORD)INVENTORYGetCategoryListHead((PTINVENTORY)ptInventory);
	while (dwNode != 0)
	{
		hItem = INVENTORYNodeGetKeyA((PTINVLISTNODE)dwNode);
#line 4213
		if (!ITEMSDataTestFlags(hItem, 16))
		{
			dwResult = INVENTORYNodeGetCategory((PTINVLISTNODE)dwNode);
			if (dwResult == 1)
			{
				if (ITEMSDataGetPage(hItem) == 0 || ITEMSDataGetPage(hItem) == 3)
					nCount++;
			}
			else if (dwResult == 3)
			{
				nCount++;
			}
		}
		dwNode = (DWORD)INVENTORYNodeGetNext((PTINVLISTNODE)dwNode);
	}
	return nCount;
}

DWORD __stdcall ITEMSScaleValueByPlayerClass(HUNIT hUnit, DWORD dwValue)
{
	DWORD dwRes = dwValue;

	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (hUnit->dwClassId)
		{
		case 0:
		case 3:
			dwRes = dwValue + ((int)dwValue >> 1);
			break;
		case 4:
			dwRes = dwValue * 2;
			break;
		}
	}
	return dwRes;
}

DWORD __stdcall ITEMSScaleValueByPlayerClassAlt(HUNIT hUnit, DWORD dwValue)
{
	DWORD dwResult = dwValue;

	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (hUnit->dwClassId)
		{
		case 1:
		case 2:
			dwResult = dwValue * 2;
			break;
		case 0:
		case 3:
			dwResult = dwValue + ((int)dwValue >> 1);
			break;
		}
	}
	return dwResult;
}

DWORD ITEMSTestFlag80000(HUNIT hItem)
{
#line 4292
	return ITEMSDataTestFlags(hItem, 524288);
}

WORD __stdcall ITEMSDataGetVersion(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 4299
	D2ASSERT(hItem);
#line 4300
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4302
	D2ASSERT(ptItemData);
	return ptItemData->wVersion;
}

void __stdcall ITEMSDataSetVersion(HUNIT hItem, WORD wVersion)
{
	PTITEMDATA ptItemData;

#line 4310
	D2ASSERT(hItem);
#line 4311
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4313
	D2ASSERT(ptItemData);
	ptItemData->wVersion = wVersion;
}

int __stdcall ITEMSGetAttackFrames(HUNIT hControlUnit, HUNIT hItem)
{
	char szCof[8];
	DWORD dwWClass;
	int nLength;
	int nAnimSpeed;
	int nFirstFrame;
	int nSpeed;

#line 4324
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
#line 4325
	D2ASSERT(ITEMSIsA(hItem, ITEMTYPE_WEAPON_TYPE));
#line 4326
	D2ASSERT(hControlUnit);
	nLength = 0;
	nAnimSpeed = 0;
	nFirstFrame = 0;
	dwWClass = ITEMSGetTypeWClass(hItem);
	COMPOSITGetCofName(hControlUnit, hControlUnit->dwClassId, 7, hControlUnit->eType, hControlUnit->ptInventory, szCof, &dwWClass, 0, 0);
	if (!AnimTblsGetAnimInfo(szCof, (DWORD *)&nLength, (DWORD *)&nAnimSpeed, (DWORD *)&nFirstFrame))
		return 45;
#line 4351
	D2ASSERT(nLength);
	nSpeed = 100;
	nSpeed += StatsGetTotalValue(hItem, 92);
	nSpeed += StatsGetTotalValue(hItem, 93);
	nSpeed += StatsGetTotalValue(hItem, 94);
	nSpeed += StatsUnitGetValue(hItem, 68);
	nAnimSpeed = nSpeed * nAnimSpeed / 100;
	return (nLength << 8) / nAnimSpeed;
}
