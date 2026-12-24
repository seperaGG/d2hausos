#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\ITEMS\\Items.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"


extern const DWORD sgcadwItemSkillStats[];
extern DWORD sgcnItemSkillStats;
extern const DWORD sgcadwItemSkillTabStats[];
extern DWORD sgcnItemSkillTabStats;
DWORD __fastcall ITEMSCalcPrice(HUNIT hUnit, int nDifficulty, DWORD dwQuestArg, int nVendor, int nType, int nPlayerLevel);


struct RUNEWORDSTBLDESC
{
	int nSize;
	PTRUNESTXT ptRuneWords;
};
typedef struct RUNEWORDSTBLDESC RUNEWORDSTBLDESC;

extern "C" void __stdcall FogOrdinal10131(DWORD);
#define BitBufferByteAlign(ptBuffer) FogOrdinal10131((DWORD)(ptBuffer))

const DWORD sgcadwItemSkillStats[] = { 107, 108, 109, 181, 182, 183, 184, 185, 186, 187 };
const DWORD sgcadwItemSkillTabStats[] = { 188, 189, 190, 191, 192, 193 };
static const int sgcanItemAttackSkillStats[] = { 195, 196, 197 };
extern const int scnItemAttackSkillStats = sizeof(sgcanItemAttackSkillStats) / sizeof(sgcanItemAttackSkillStats[0]);
static const int sgcanItemHitSkillStats[] = { 198, 199, 200 };
extern const int scnItemHitSkillStats = sizeof(sgcanItemHitSkillStats) / sizeof(sgcanItemHitSkillStats[0]);
static const int sgcanItemGetHitSkillStats[] = { 201, 202, 203 };
extern const int scnItemGetHitSkillStats = sizeof(sgcanItemGetHitSkillStats) / sizeof(sgcanItemGetHitSkillStats[0]);
static const int sgcanItemChargedSkillStats[] = { 204, 205, 206, 207, 208, 209, 210, 211, 212, 213 };
extern const int scnItemChargedSkillStats = sizeof(sgcanItemChargedSkillStats) / sizeof(sgcanItemChargedSkillStats[0]);

void __stdcall ITEMSCreateItemData(DWORD dwPool, HUNIT hItem)
{
	PTITEMDATA ptItemData;
	int i;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 614
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataInit. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
#line 615
		D2ASSERT(hItem);
#line 616
		D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	}
#line 619
	ptItemData = (PTITEMDATA)D2ALLOCPOOL(dwPool, sizeof(ITEMDATA));
#line 620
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
#line 635
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataRelease. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
#line 636
		D2ASSERT(hItem);
#line 637
		D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	}
#line 641
	D2FREEPOOL(dwPool, hItem->uTypeData);
}

int __fastcall ITEMSGetLastSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	DWORD i;

#line 649
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		if (StatsGetTotalValue(hItem, sgcadwItemSkillStats[i]) <= 0)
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
	PTSTATLIST ptList;

#line 670
	D2ASSERT(hItem);
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		nStat = sgcadwItemSkillStats[i];
		dwValue = StatsGetTotalValue(hItem, nStat);
		if (dwValue == 0)
			return nStat;
		for (ptList = StatsGetListWithStateOrFlag(hItem, 0, 64); ptList != NULL; ptList = StatsGetNextListWithFlag(ptList, 64))
		{
			if (!StatsGetListState(ptList))
				continue;
			dwValue = StatsListGetValueB(ptList, nStat);
			nLevel = 0;
			LoggingUnpackDword((int)dwValue, &dwSkill, &nLevel);
			if ((int)dwSkill == nSkill)
				return nStat;
		}
	}
	return -1;
}

int __fastcall ITEMSGetLastSkillTabStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	DWORD i;

#line 712
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < sgcnItemSkillTabStats; i++)
	{
		if (StatsGetTotalValue(hItem, sgcadwItemSkillTabStats[i]) <= 0)
			break;
		nLastStat = sgcadwItemSkillTabStats[i];
	}
	if (pnFreeStat != NULL && i < sgcnItemSkillTabStats)
		*pnFreeStat = sgcadwItemSkillTabStats[i];
	return nLastStat;
}

int __fastcall ITEMSGetLastAttackSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	int i;

#line 742
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < scnItemAttackSkillStats; i++)
	{
		if (StatsGetTotalValue(hItem, sgcanItemAttackSkillStats[i]) <= 0)
			break;
		nLastStat = sgcanItemAttackSkillStats[i];
	}
	if (pnFreeStat != NULL)
		*pnFreeStat = i < scnItemAttackSkillStats ? sgcanItemAttackSkillStats[i] : -1;
	return nLastStat;
}

int __fastcall ITEMSGetLastHitSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	int i;

#line 773
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < scnItemHitSkillStats; i++)
	{
		if (StatsGetTotalValue(hItem, sgcanItemHitSkillStats[i]) <= 0)
			break;
		nLastStat = sgcanItemHitSkillStats[i];
	}
	if (pnFreeStat != NULL)
		*pnFreeStat = i < scnItemHitSkillStats ? sgcanItemHitSkillStats[i] : -1;
	return nLastStat;
}

int __fastcall ITEMSGetLastGetHitSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	int i;

#line 804
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < scnItemGetHitSkillStats; i++)
	{
		if (StatsGetTotalValue(hItem, sgcanItemGetHitSkillStats[i]) <= 0)
			break;
		nLastStat = sgcanItemGetHitSkillStats[i];
	}
	if (pnFreeStat != NULL)
		*pnFreeStat = i < scnItemGetHitSkillStats ? sgcanItemGetHitSkillStats[i] : -1;
	return nLastStat;
}

int __fastcall ITEMSGetLastChargedSkillStat(HUNIT hItem, int *pnFreeStat)
{
	int nLastStat;
	int i;

#line 843
	D2ASSERT(hItem);
	nLastStat = -1;
	for (i = 0; i < scnItemChargedSkillStats; i++)
	{
		if (StatsGetTotalValue(hItem, sgcanItemChargedSkillStats[i]) <= 0)
			break;
		nLastStat = sgcanItemChargedSkillStats[i];
	}
	if (pnFreeStat != NULL)
		*pnFreeStat = i < scnItemChargedSkillStats ? sgcanItemChargedSkillStats[i] : -1;
	return nLastStat;
}

BYTE __stdcall ITEMSGetCategory(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 871
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetBodyLocation. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 876
	D2ASSERT(ptItemData);
	return ptItemData->bCategory;
}

void __stdcall ITEMSSetCategory(HUNIT hItem, BYTE bCategory)
{
	PTITEMDATA ptItemData;

#line 885
	D2ASSERT(hItem);
#line 886
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 889
	D2ASSERT(ptItemData);
	ptItemData->bCategory = bCategory;
}

struct D2SEED * __stdcall ITEMSGetItemSeed(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 902
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetHRand. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return NULL;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 907
	D2ASSERT(ptItemData);
	return &ptItemData->tSeed;
}

void __stdcall ITEMSAdvanceItemSeed(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 916
	D2ASSERT(hItem);
#line 917
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 920
	D2ASSERT(ptItemData);
	SeedInit(&ptItemData->tSeed);
}

DWORD __stdcall ITEMSGetItemSeedValue(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 929
	D2ASSERT(hItem);
#line 930
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 933
	D2ASSERT(ptItemData);
	return ptItemData->dwSeedValue;
}

void __stdcall ITEMSSetItemSeedValue(HUNIT hItem, DWORD dwSeedValue)
{
	PTITEMDATA ptItemData;

#line 942
	D2ASSERT(hItem);
#line 943
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 946
	D2ASSERT(ptItemData);
	ptItemData->dwSeedValue = dwSeedValue;
}

DWORD __stdcall ITEMSDataGetModType(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 955
	D2ASSERT(hItem);
#line 956
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 959
	D2ASSERT(ptItemData);
	return ptItemData->dwModType;
}

void __stdcall ITEMSDataSetModType(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 968
	D2ASSERT(hItem);
#line 969
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 972
	D2ASSERT(ptItemData);
	ptItemData->dwModType = dwValue;
}

DWORD __stdcall ITEMSDataGetMagicPrefixAt(HUNIT hItem, int nIndex)
{
	PTITEMDATA ptItemData;

#line 981
	D2ASSERT(hItem);
#line 982
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 985
	D2ASSERT(ptItemData);
	return ptItemData->adwMagicPrefixes[nIndex];
}

void __stdcall ITEMSDataSetMagicPrefixAt(HUNIT hItem, DWORD dwValue, int nIndex)
{
	PTITEMDATA ptItemData;

#line 994
	D2ASSERT(hItem);
#line 995
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 998
	D2ASSERT(ptItemData);
	ptItemData->adwMagicPrefixes[nIndex] = dwValue;
}

DWORD __stdcall ITEMSDataGetAutoAffix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1007
	D2ASSERT(hItem);
#line 1008
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1011
	D2ASSERT(ptItemData);
	return ptItemData->dwAutoAffix;
}

void __stdcall ITEMSDataSetAutoAffix(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 1020
	D2ASSERT(hItem);
#line 1021
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1024
	D2ASSERT(ptItemData);
	ptItemData->dwAutoAffix = dwValue;
}

DWORD __stdcall ITEMSDataGetMagicSuffixAt(HUNIT hItem, int nIndex)
{
	PTITEMDATA ptItemData;

#line 1033
	D2ASSERT(hItem);
#line 1034
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1037
	D2ASSERT(ptItemData);
	return ptItemData->adwMagicSuffixes[nIndex];
}

void __stdcall ITEMSDataSetMagicSuffixAt(HUNIT hItem, DWORD dwValue, int nIndex)
{
	PTITEMDATA ptItemData;

#line 1046
	D2ASSERT(hItem);
#line 1047
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1050
	D2ASSERT(ptItemData);
	ptItemData->adwMagicSuffixes[nIndex] = dwValue;
}

DWORD __stdcall ITEMSDataGetRarePrefix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1059
	D2ASSERT(hItem);
#line 1060
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1063
	D2ASSERT(ptItemData);
	return ptItemData->dwRarePrefix;
}

void __stdcall ITEMSDataSetRarePrefix(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 1072
	D2ASSERT(hItem);
#line 1073
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1076
	D2ASSERT(ptItemData);
	ptItemData->dwRarePrefix = dwValue;
}

DWORD __stdcall ITEMSDataGetRareSuffix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1085
	D2ASSERT(hItem);
#line 1086
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1089
	D2ASSERT(ptItemData);
	return ptItemData->dwRareSuffix;
}

void __stdcall ITEMSDataSetRareSuffix(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 1098
	D2ASSERT(hItem);
#line 1099
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1102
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
#line 1120
	D2ASSERT(ptItemData);
	return ptItemData->dwFlags & dwMask;
}

void __stdcall ITEMSDataSetFlags(HUNIT hItem, DWORD dwMask, DWORD fSet)
{
	PTITEMDATA ptItemData;

#line 1129
	D2ASSERT(hItem);
#line 1130
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1133
	D2ASSERT(ptItemData);
	if (fSet)
		ptItemData->dwFlags |= dwMask;
	else
		ptItemData->dwFlags &= ~dwMask;
}

DWORD __stdcall ITEMSDataGetFlags(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1142
	D2ASSERT(hItem);
#line 1143
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1146
	D2ASSERT(ptItemData);
	return ptItemData->dwFlags;
}

DWORD __stdcall ITEMSDataTestCmdFlags(HUNIT hItem, DWORD dwMask)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1159
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataTestCmdFlags. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1164
	D2ASSERT(ptItemData);
	return ptItemData->dwCmdFlags & dwMask;
}

void __stdcall ITEMSDataSetCmdFlags(HUNIT hItem, DWORD dwMask, DWORD fSet)
{
	PTITEMDATA ptItemData;

#line 1173
	D2ASSERT(hItem);
#line 1174
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1177
	D2ASSERT(ptItemData);
	if (fSet)
		ptItemData->dwCmdFlags |= dwMask;
	else
		ptItemData->dwCmdFlags &= ~dwMask;
}

DWORD __stdcall ITEMSDataGetCmdFlags(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1186
	D2ASSERT(hItem);
#line 1187
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1190
	D2ASSERT(ptItemData);
	return ptItemData->dwCmdFlags;
}

void __stdcall ITEMSDataSetMagicPrefix(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 1199
	D2ASSERT(hItem);
#line 1200
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1203
	D2ASSERT(ptItemData);
	if (dwValue == 65535)
		dwValue = 0xFFFFFFFF;
	ptItemData->dwMagicPrefix = dwValue;
}

DWORD __stdcall ITEMSDataGetMagicPrefix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1215
	D2ASSERT(hItem);
#line 1216
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1219
	D2ASSERT(ptItemData);
	return ptItemData->dwMagicPrefix;
}

void __stdcall ITEMSDataSetMagicSuffix(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 1228
	D2ASSERT(hItem);
#line 1229
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1232
	D2ASSERT(ptItemData);
	if (dwValue == 65535)
		dwValue = 0xFFFFFFFF;
	ptItemData->dwMagicSuffix = dwValue;
}

DWORD __stdcall ITEMSDataGetMagicSuffix(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1244
	D2ASSERT(hItem);
#line 1245
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1248
	D2ASSERT(ptItemData);
	return ptItemData->dwMagicSuffix;
}

DWORD __stdcall ITEMSGetLevelId(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1261
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetLevelId. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return -1;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1266
	D2ASSERT(ptItemData);
#line 1267
	D2ASSERT(ptItemData->nLevelId != 0);
	return ptItemData->nLevelId;
}

void __stdcall ITEMSSetLevelId(HUNIT hItem, DWORD nLevelId)
{
	PTITEMDATA ptItemData;

#line 1276
	D2ASSERT(hItem);
#line 1277
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1280
	D2ASSERT(ptItemData);
#line 1281
	D2ASSERT(nLevelId != 0);
	ptItemData->nLevelId = nLevelId;
}

BYTE __stdcall ITEMSDataGetPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1294
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSDataGetPage. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 255;
	}
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1299
	D2ASSERT(ptItemData);
	return ptItemData->bPage;
}

void __stdcall ITEMSDataSetPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1308
	D2ASSERT(hItem);
#line 1309
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1312
	D2ASSERT(ptItemData);
	ptItemData->bPage = bValue;
}

BYTE __stdcall ITEMSDataGetSwapPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1321
	D2ASSERT(hItem);
#line 1322
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1325
	D2ASSERT(ptItemData);
	return ptItemData->bSwapPage;
}

void __stdcall ITEMSDataSetSwapPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1334
	D2ASSERT(hItem);
#line 1335
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1338
	D2ASSERT(ptItemData);
	ptItemData->bSwapPage = bValue;
}

BYTE __stdcall ITEMSDataGetPreviousPage(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1348
	D2ASSERT(hItem);
#line 1349
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1352
	D2ASSERT(ptItemData);
	return ptItemData->bPreviousPage;
}

void __stdcall ITEMSDataSetPreviousPage(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1361
	D2ASSERT(hItem);
#line 1362
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1365
	D2ASSERT(ptItemData);
	ptItemData->bPreviousPage = bValue;
}

char * __stdcall ITEMSGetNameBuffer(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1374
	D2ASSERT(hItem);
#line 1375
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1378
	D2ASSERT(ptItemData);
	return ptItemData->achBuf;
}

void __stdcall ITEMSSetNameBuffer(HUNIT hItem, const char *pszSrc)
{
	PTITEMDATA ptItemData;

#line 1387
	D2ASSERT(hItem);
#line 1388
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1391
	D2ASSERT(ptItemData);
	strcpy(ptItemData->achBuf, pszSrc);
}

BYTE __stdcall ITEMSDataGetEarLevel(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1400
	D2ASSERT(hItem);
#line 1401
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1404
	D2ASSERT(ptItemData);
	return ptItemData->bEarLevel;
}

void __stdcall ITEMSDataSetEarLevel(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1413
	D2ASSERT(hItem);
#line 1414
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1417
	D2ASSERT(ptItemData);
	ptItemData->bEarLevel = bValue;
}

BYTE __stdcall ITEMSDataGetGfxIndex(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 1426
	D2ASSERT(hItem);
#line 1427
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1430
	D2ASSERT(ptItemData);
	return ptItemData->bGfxIndex;
}

void __stdcall ITEMSDataSetGfxIndex(HUNIT hItem, BYTE bValue)
{
	PTITEMDATA ptItemData;

#line 1450
	D2ASSERT(hItem);
#line 1451
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 1454
	D2ASSERT(ptItemData);
	ptItemData->bGfxIndex = bValue;
}

struct ITEMMODCOSTREC
{
	DWORD	field_00;
	DWORD	field_04;
};
typedef struct ITEMMODCOSTREC ITEMMODCOSTREC;

extern ITEMMODCOSTREC sgtModCostTbl[];
extern DWORD sgnModCostSize;
ITEMMODCOSTREC sgtModCostTbl[319] =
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
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
	{ 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};
DWORD sgnModCostSize = arrsize(sgtModCostTbl);

static DWORD __fastcall ITEMSCostCalcByDefense(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType);
static DWORD __fastcall ITEMSCostCalcPlain(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType);
extern PFNITEMCOSTCALC sgapfnCostCalc[];
extern int sgnCostCalc;
PFNITEMCOSTCALC sgapfnCostCalc[] = { NULL, ITEMSCostCalcByDefense, ITEMSCostCalcPlain };
int sgnCostCalc = arrsize(sgapfnCostCalc);
extern DWORD sgcadwVendorQuests[];
DWORD sgcadwVendorQuests[5] = { 4, 9, 17, 41, 41 };
DWORD sgcnItemSkillStats = arrsize(sgcadwItemSkillStats);
DWORD sgcnItemSkillTabStats = arrsize(sgcadwItemSkillTabStats);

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
	{ 540111976, 12, 0 },
};
static DWORD sgnWClassTblSize = arrsize(sgtWClassTbl);

static DWORD sgadwNoStackQualities[] = { 0, 4, 5, 6, 8, 7 };
static DWORD sgdwNoStackQualities = arrsize(sgadwNoStackQualities);

DWORD __stdcall ITEMSGetTranslateTblFirst(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1466
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].order;
}

DWORD __stdcall ITEMSTestTypeIdentifiable(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1482
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].identify;
}


static BOOL ITEMSTestRepairQuantity(HUNIT hItem)
{
	if (ITEMSGetTypeThrowable(hItem) && ITEMSGetTypeStackable(hItem) && !ITEMSTestEthereal(hItem))
		return TRUE;
	return FALSE;
}

static DWORD ITEMSGetRepairByIndex(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1545
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].repair;
}

DWORD __stdcall ITEMSTestRepairable(HUNIT hItem)
{
	DWORD dwRepair;
	BOOL fFull;
	int eType;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1501
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSCanBeRepaired. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	if (!ITEMSDataTestFlags(hItem, 16))
		return 0;
	if (ITEMSTestEthereal(hItem))
		return 0;
	if (ITEMSTestRepairQuantity(hItem))
		return TRUE;
	if (ITEMSTestHasCharges(hItem, &fFull) && !fFull)
		return TRUE;
	if (hItem->eType != UNIT_ITEM)
		eType = 1;
	else
		eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
	dwRepair = ITEMSGetRepairByIndex(eType);
	if (ITEMSTestTypeHasDurability(hItem))
		return dwRepair;
	return 0;
}

int __stdcall ITEMSGetShootsByIndex(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1570
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].shoots;
}

int __stdcall ITEMSGetShoots(HUNIT hItem)
{
	if (!hItem)
		return 0;
	return ITEMSGetShootsByIndex(ITEMSGetType(hItem));
}

int __stdcall ITEMSGetQuiverByIndex(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1605
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].quiver;
}

int __stdcall ITEMSGetQuiver(HUNIT hItem)
{
	if (!hItem)
		return 0;
	return ITEMSGetQuiverByIndex(ITEMSGetType(hItem));
}

BOOL __stdcall ITEMSAutoStacksByIndex(int eType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1641
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].autostack;
}

BOOL __stdcall ITEMSAutoStacks(HUNIT hItem)
{
	return ITEMSAutoStacksByIndex(ITEMSGetType(hItem));
}

BOOL __stdcall ITEMSIsReload(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1668
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].reload;
}

BOOL __stdcall ITEMSIsReEquip(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1697
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].reequip;
}

BYTE __stdcall ITEMSGetStorePage(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1723
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	if (ptItemTypesTbl->ptItemTypeStats[eType].storepage == 255)
		return (BYTE)-1;
	return ptItemTypesTbl->ptItemTypeStats[eType].storepage;
}

BYTE __stdcall ITEMSGetVarInvGfx(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1746
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].bVarInvGfx;
}

const char * __stdcall ITEMSGetVarInvGfxFile(HUNIT hItem, int nVariant)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1775
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
#line 1776
	D2ASSERT(ptItemTypesTbl->ptItemTypeStats[eType].bVarInvGfx);
	nVariant = min(max(nVariant, 0), ptItemTypesTbl->ptItemTypeStats[eType].bVarInvGfx - 1);
	return ptItemTypesTbl->ptItemTypeStats[eType].invgfx[nVariant];
}

BOOL __stdcall ITEMSIsMagicOnly(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1810
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].rare;
}

BOOL __stdcall ITEMSIsNormalOnly(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1827
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].magic;
}

BOOL __stdcall ITEMSIsTypeNormal(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	eType = ITEMSGetType(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 1851
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].normal;
}

DWORD __stdcall ITEMSGetTypeWClass(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1876
	D2ASSERT(hItem);
#line 1877
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1880
	D2ASSERT(ptStats);
	return ptStats->wclass;
}

DWORD __stdcall ITEMSGetTypeTwoHandedWClass(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1889
	D2ASSERT(hItem);
#line 1890
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1893
	D2ASSERT(ptStats);
	return ptStats->dwTwoHandedWClass;
}

DWORD __stdcall ITEMSGetTypeCode(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1907
	D2ASSERT(hItem);
#line 1908
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1911
	D2ASSERT(ptStats);
	return ptStats->code;
}

DWORD __stdcall ITEMSGetTypeAlternateGfxOrCode(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1920
	D2ASSERT(hItem);
#line 1921
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1924
	D2ASSERT(ptStats);
	if (ptStats->alternategfx != 0)
		return ptStats->alternategfx;
	return ptStats->code;
}

BYTE __stdcall ITEMSGetTypeComponent(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 1933
	D2ASSERT(hItem);
#line 1934
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1937
	D2ASSERT(ptStats);
	return ptStats->component;
}

void __stdcall ITEMSGetTypeInvWidthHeight(HUNIT hItem, BYTE *pbInvWidth, BYTE *pbInvHeight, const char *pszFile, int nLine)
{
	PTITEMTYPEDATA ptStats;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1954
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSGetItemDimensions. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return;
	}
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 1959
	D2ASSERT(ptStats);
	*pbInvWidth = ptStats->invwidth;
	*pbInvHeight = ptStats->invheight;
}

void __stdcall ITEMSGetTypeBodyLocs(HUNIT hItem, BYTE *pbBodyLoc1, BYTE *pbBodyLoc2)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 1977
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSGetBodyLocs. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return;
	}
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetType(hItem);
	if (eType >= ptItemTypesTbl->nSize)
	{
#line 1987
		ErrorManagerLog("would have crashed again at line %d file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	*pbBodyLoc1 = ptItemTypesTbl->ptItemTypeStats[eType].bodyloc1;
	*pbBodyLoc2 = ptItemTypesTbl->ptItemTypeStats[eType].bodyloc2;
}

DWORD __stdcall ITEMSGetType(HUNIT hItem)
{
#line 2009
	D2ASSERT(hItem);
	if (UnitGetType(hItem) != UNIT_ITEM)
		return 1;
	return ITEMSGetTypeNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 2025
	D2ASSERT(ptItemStats);
	return ptItemStats->type;
}

BYTE __stdcall ITEMSGetTypeLevel(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 2034
	D2ASSERT(hItem);
#line 2035
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2038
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
		*pdwFlags = *pdwFlags | dwMask;
	else
		*pdwFlags = *pdwFlags & ~dwMask;
}

static int __fastcall ITEMSCalcRequiredLevel(HUNIT hItem, HUNIT hUnit);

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
	int nRequiredLevel;
	int fFitsWidth, fFitsHeight, fFitsCount;
	int eType;
	int nClass;

#line 2097
	D2ASSERT(hItem);
#line 2098
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	fFitsWidth = 1;
	fFitsHeight = 1;
	fFitsCount = 1;
	dwSocketFlag = ITEMSDataTestFlags(hItem, 16);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2105
	D2ASSERT(ptItemStats);

	nHeightScaled = nWidthScaled = 0;
	nStatVal = StatsGetTotalValue(hItem, 91);
	if (nStatVal != 0)
	{
		nWidthScaled = ((int)ptItemStats->reqstr * nStatVal) / 100;
		nHeightScaled = ((int)ptItemStats->reqdex * nStatVal) / 100;
	}
#line 2116
	if (ITEMSDataTestFlags(hItem, 4194304))
	{
		nWidthScaled -= 10;
		nHeightScaled -= 10;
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
		nRequiredLevel = ITEMSGetRequiredLevel(hItem, hOwner);
		if (nRequiredLevel != -1)
		{
			nCountStatResult = StatsUnitGetValue(hOwner, 12);
			if (nCountStatResult < nRequiredLevel)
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
		eType = ITEMSGetType(hItem);
		if (eType == 18 && StatsUnitGetValue(hItem, 70) <= 0)
			return FALSE;
		nClass = ITEMSGetClassSpecific(hItem);
		if (nClass != NUM_PLAYERCLASS)
		{
			if (hOwner->eType == UNIT_MONSTER && (hOwner->dwClassId == 560 || hOwner->dwClassId == 561) && nClass == 4)
				return TRUE;
			if (hOwner->eType != UNIT_PLAYER || nClass != hOwner->dwClassId)
				return FALSE;
		}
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
	if (ptItemStats->ubercode != ptItemStats->code && ptItemStats->ultracode != ptItemStats->code)
		return FALSE;
	if (ITEMSGetTypeNoCheck(dwItemClassIndex) == 38)
		return FALSE;
	return ptItemStats->quest == 0;
}

BOOL __stdcall ITEMSTestUbercodeUnset(HUNIT hItem)
{
#line 2244
	D2ASSERT(hItem);
#line 2245
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
	return ITEMSTestUbercodeUnsetNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetNormalCode(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

#line 2255
	D2ASSERT(hItem);
#line 2256
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats->normcode)
		return ptItemStats->normcode;
	return ptItemStats->code;
}

static int ITEMSMaxAffixLevel(int nLevel, PTMAGICAFFIXTXT ptAffix, HUNIT hUnit)
{
	if (!ptAffix)
		return nLevel;
	if (ptAffix->Class != 255)
	{
		if (ptAffix->Class == hUnit->dwClassId)
			nLevel = max(nLevel, ptAffix->classlevelreq);
		else
			nLevel = max(nLevel, ptAffix->levelreq);
	}
	else
		nLevel = max(nLevel, ptAffix->levelreq);
	return nLevel;
}


static int __fastcall ITEMSCalcRequiredLevel(HUNIT hItem, HUNIT hUnit)
{
	int nLevel;
	int nReqLevel;
	int nBonus;
	int nIndex;
	PTMAGICAFFIXTXT ptPrefix;
	PTMAGICAFFIXTXT ptSuffix;
	PTMAGICAFFIXTXT ptAuto;
	PTUNIQUEITEMSTXT ptUniqueMods;
	PTSETITEMSTXT ptSetMods;
	PTITEMSTXT ptItemStats;
	PTINVLISTNODE ptNode;
	HUNIT hSocketed;
	PTSKILLSTXT ptSkill;
	DWORD dwStat;
	DWORD dwModType;
	int i;

	dwModType = ITEMSDataGetModType(hItem);
	nLevel = -1;
	switch (dwModType)
	{
	case 4:
		ptPrefix = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, 0));
		ptSuffix = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, 0));
		ptAuto = ItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
		nLevel = ITEMSMaxAffixLevel(nLevel, ptPrefix, hUnit);
		nLevel = ITEMSMaxAffixLevel(nLevel, ptSuffix, hUnit);
		nLevel = ITEMSMaxAffixLevel(nLevel, ptAuto, hUnit);
		break;
	case 6:
		for (i = 0; i < 3; i++)
		{
			ptPrefix = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
			ptSuffix = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
			nLevel = ITEMSMaxAffixLevel(nLevel, ptPrefix, hUnit);
			nLevel = ITEMSMaxAffixLevel(nLevel, ptSuffix, hUnit);
		}
		ptAuto = ItemTblsGetMagicAffix(ITEMSDataGetAutoAffix(hItem));
		nLevel = ITEMSMaxAffixLevel(nLevel, ptAuto, hUnit);
		break;
	case 8:
		nBonus = 10;
		for (i = 0; i < 3; i++)
		{
			ptPrefix = ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(hItem, i));
			ptSuffix = ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(hItem, i));
			nLevel = ITEMSMaxAffixLevel(nLevel, ptPrefix, hUnit);
			nLevel = ITEMSMaxAffixLevel(nLevel, ptSuffix, hUnit);
			if (ptPrefix)
				nBonus += 3;
			if (ptSuffix)
				nBonus += 3;
		}
		nLevel += nBonus;
		break;
	case 7:
		ptUniqueMods = ItemTblsGetUniqueItem(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptUniqueMods)
		{
			if (!(hUnit->dwFlags & 33554432) && ITEMSDataGetVersion(hItem) < 1)
				nLevel = 0;
			else
				nLevel = max(nLevel, ptUniqueMods->levelreq);
		}
		break;
	case 5:
		ptSetMods = ItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
		if (ptSetMods)
		{
			nIndex = ITEMSGetIndexInSet(hItem);
			if (nIndex >= 0)
				nLevel = max(nLevel, ptSetMods->items[nIndex].lvlreq);
		}
		break;
	}
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats && ptItemStats->levelreq > nLevel)
		nLevel = ptItemStats->levelreq;
	if (hItem->ptInventory)
	{
		for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hItem->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			hSocketed = INVENTORYNodeGetKeyA(ptNode);
			if (!hSocketed)
				break;
			nReqLevel = ITEMSCalcRequiredLevel(hSocketed, hUnit);
			nLevel = max(nReqLevel, nLevel);
		}
	}
	for (i = 0; i < sgcnItemSkillStats; i++)
	{
		dwStat = StatsGetTotalValue(hItem, sgcadwItemSkillStats[i]);
		if (dwStat)
		{
			DWORD dwSkill;
			int nSkillLevel;

			LoggingUnpackDword((int)dwStat, &dwSkill, &nSkillLevel);
			ptSkill = DataTblsGetSkill(dwSkill);
#line 2427
			D2ASSERT(ptSkill);
			if ((int)ptSkill->reqlevel > nLevel)
				nLevel = ptSkill->reqlevel;
		}
	}
	return nLevel;
}

int __stdcall ITEMSGetRequiredLevel(HUNIT hItem, HUNIT hUnit)
{
	return ITEMSCalcRequiredLevel(hItem, hUnit);
}

DWORD __stdcall ITEMSTestTypeBodyLocEqual(HUNIT hItem, DWORD dwValue)
{
	BYTE bBodyLoc1, bBodyLoc2;

	if (!hItem || UnitGetType(hItem) != UNIT_ITEM)
	{
#line 2462
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSCheckBodyLocation. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	bBodyLoc1 = 0;
	bBodyLoc2 = 0;
	ITEMSGetTypeBodyLocs(hItem, &bBodyLoc1, &bBodyLoc2);
	if (bBodyLoc1 == dwValue || bBodyLoc2 == dwValue)
		return TRUE;
	if ((dwValue == 11 || dwValue == 12) && (bBodyLoc1 == 4 || bBodyLoc2 == 4 || bBodyLoc1 == 5 || bBodyLoc2 == 5))
		return TRUE;
	return FALSE;
}

DWORD __stdcall ITEMSGetTypeThrowableNoCheck(DWORD dwItemClassIndex)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetTypeNoCheck(dwItemClassIndex);
#line 2495
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].throwable;
}

DWORD __stdcall ITEMSGetTypeThrowable(HUNIT hItem)
{
#line 2509
	D2ASSERT(hItem);
#line 2510
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeThrowableNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeMissileType(HUNIT hUnit)
{
	PTITEMTYPEDATA ptStats;

#line 2519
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
#line 2540
	D2ASSERT(ptItemStats);
	return ptItemStats->wclass == dwValue;
}

DWORD __stdcall ITEMSTestTypeWClassEqual(HUNIT hItem, DWORD dwValue)
{
#line 2553
	D2ASSERT(hItem);
#line 2554
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSTestTypeWClassEqualNoCheck(hItem->dwClassId, dwValue);
}

DWORD __stdcall ITEMSGetTypeTwoHandedNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 2564
	D2ASSERT(ptItemStats);
	return ptItemStats->bTwoHanded;
}

DWORD __stdcall ITEMSGetTypeTwoHanded(HUNIT hItem)
{
#line 2573
	D2ASSERT(hItem);
#line 2574
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeTwoHandedNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeStackable(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2583
	D2ASSERT(hItem);
#line 2584
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2586
	D2ASSERT(ptItemStats);
	return ptItemStats->stackable;
}

DWORD __stdcall ITEMSGetTypeBelt(HUNIT hItem)
{
	PTITEMTYPESTXT ptItemTypeStats;

#line 2595
	D2ASSERT(hItem);
#line 2596
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemTypeStats = ItemTblsGetItemType(ITEMSGetTypeNoCheck(hItem->dwClassId));
#line 2599
	D2ASSERT(ptItemTypeStats);
	return ptItemTypeStats->beltable;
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

#line 2708
	D2ASSERT(hItem);
#line 2709
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2711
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
#line 2731
		ErrorManagerLog(" ----- JONM NOTE: Would have crashed, see code at ITEMSIsUseable. From FILE: %s  LINE: %d", D2_THIS_FILE, __LINE__);
		return 0;
	}
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2736
	D2ASSERT(ptItemStats);
	return ptItemStats->useable;
}

DWORD __stdcall ITEMSGetTypeUnique(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2745
	D2ASSERT(hItem);
#line 2746
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2749
	D2ASSERT(ptItemStats);
	return ptItemStats->unique;
}

DWORD __stdcall ITEMSGetTypeQuest(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 2758
	D2ASSERT(hItem);
#line 2759
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 2762
	D2ASSERT(ptItemStats);
	return ptItemStats->quest;
}


static DWORD __fastcall ITEMSCostCalcByDefense(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType)
{
	int nDefense;

#line 2773
	if (ITEMSDataTestFlags(hItem, 16))
		nDefense = StatsUnitCalcArmorClass(hItem);
	else
		nDefense = StatsUnitGetBaseValue(hItem, 31);
	if (ptItemStats->maxac - ptItemStats->minac + 1 != 0 && ptItemStats->maxac != 0)
		return (DWORD)(nDefense * dwCost) / (DWORD)ptItemStats->minac;
	return dwCost;
}

static DWORD __fastcall ITEMSCostCalcPlain(HUNIT hItem, PTITEMSTXT ptItemStats, DWORD dwCost, DWORD dwModType)
{
	return dwCost;
}


static BOOL ITEMSTestEar(HUNIT hItem)
{
	if (ITEMSDataGetFlags(hItem) & 65536)
		return TRUE;
	return FALSE;
}

static BOOL ITEMSTestNewVersion(HUNIT hItem)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return TRUE;
	return FALSE;
}

static int ITEMSMax(int nA, int nB)
{
	return nA > nB ? nA : nB;
}

static int ITEMSMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

#define ITEMPACK_STATS		326
#define ADD_ITEM_COST_N(nMult, nAdd, nTimes, nSellDivisor) \
	if (*pnBuy * nTimes > 65535 && nMult) \
	{ \
		nBuyAdd += *pnBuy * nTimes / 1024 * nMult + nAdd; \
		nSellAdd += *pnSell * nTimes / nSellDivisor * nMult + nAdd; \
		nRepairAdd += *pnRepair * nTimes / 1024 * nMult + nAdd; \
	} \
	else \
	{ \
		nBuyAdd += nMult * *pnBuy * nTimes / 1024 + nAdd; \
		nSellAdd += nMult * *pnSell * nTimes / nSellDivisor + nAdd; \
		nRepairAdd += nMult * *pnRepair * nTimes / 1024 + nAdd; \
	}
#define ADD_ITEM_COST(nMult, nAdd) \
	if (nBuy > 65535 && nMult) \
	{ \
		nBuyAdd += nBuy / 1024 * nMult + nAdd; \
		nSellAdd += nSell / 1024 * nMult + nAdd; \
		nRepairAdd += nRepair / 1024 * nMult + nAdd; \
	} \
	else \
	{ \
		nBuyAdd += nMult * nBuy / 1024 + nAdd; \
		nSellAdd += nMult * nSell / 1024 + nAdd; \
		nRepairAdd += nMult * nRepair / 1024 + nAdd; \
	}
#define SCALE_ITEM_COST(nCost, nMult, nTest) \
	if (nCost > 65535 && nTest) \
		nCost = nCost / 1024 * nMult; \
	else \
		nCost = ITEMSScaleCost(nCost, nMult);

static int ITEMSScaleCost(int nCost, int nMult)
{
	return nCost * nMult / 1024;
}

static const int sgcanRepairChargeStats[] = { 204, 205, 206, 207, 208, 209, 210, 211, 212, 213 };
extern const int scnRepairChargeStats = sizeof(sgcanRepairChargeStats) / sizeof(sgcanRepairChargeStats[0]);


int ITEMSGetChargesCost(HUNIT hItem, int nCost)
{
	PTSKILLSTXT ptSkill;
	int nSkill, nLevel, nCharges, nMaxCharges;
	int nTotal;
	int nChargeCost;
	int nValue;
	int i;

	nTotal = 0;
	for (i = 0; i < scnRepairChargeStats; i++)
	{
		nValue = StatsUnitGetBonusValue(hItem, sgcanRepairChargeStats[i]);
		if (nValue == 0)
			break;
		ITEMSUnpackCharges(nValue, &nSkill, &nLevel, &nCharges, &nMaxCharges);
		if (nCharges < nMaxCharges)
		{
			ptSkill = DataTblsGetSkill(nSkill);
			if (nLevel * nCost > 65535 && ptSkill->cost_mult)
				nChargeCost = nLevel * nCost / 1024 * ptSkill->cost_mult + ptSkill->cost_add;
			else
				nChargeCost = ptSkill->cost_mult * nLevel * nCost / 1024 + ptSkill->cost_add;
			nTotal += (nMaxCharges - nCharges) * nChargeCost / nMaxCharges;
		}
	}
	return nTotal;
}

void ITEMSAddStatCosts(HUNIT hItem, int *pnBuy, int *pnSell, int *pnRepair)
{
	PTITEMSTATCOSTTXT ptStatCost;
	PTSKILLSTXT ptSkill;
	int nBuyAdd, nSellAdd, nRepairAdd;
	int nValue;
	int i;

	nBuyAdd = 0;
	nSellAdd = 0;
	nRepairAdd = 0;
	for (i = 0; i < ITEMPACK_STATS; i++)
	{
		nValue = StatsUnitGetBonusValue(hItem, i);
		if (nValue == 0)
			continue;
		ptStatCost = ItemTblsGetItemStatCost(i);
		if (ptStatCost->valshift)
			nValue >>= ptStatCost->valshift;
		switch (ptStatCost->encode)
		{
		case 1:
		{
			DWORD dwSkill;
			int nLevel;

			LoggingUnpackDword(nValue, &dwSkill, &nLevel);
			ptSkill = DataTblsGetSkill(dwSkill);
			ADD_ITEM_COST_N(ptSkill->cost_mult, ptSkill->cost_add, nLevel * nLevel, 4096)
			break;
		}
		case 2:
		{
			int nSkill, nLevel, nChance;

			ITEMSUnpackCastSkill(nValue, &nSkill, &nLevel, &nChance);
			ptSkill = DataTblsGetSkill(nSkill);
			ADD_ITEM_COST_N(ptSkill->cost_mult, ptSkill->cost_add, nLevel, 4096)
			break;
		}
		case 3:
		{
			int nSkill, nLevel, nCharges, nMaxCharges;

			ITEMSUnpackCharges(nValue, &nSkill, &nLevel, &nCharges, &nMaxCharges);
			ptSkill = DataTblsGetSkill(nSkill);
			ADD_ITEM_COST_N(ptSkill->cost_mult, ptSkill->cost_add, nLevel, 4096)
			break;
		}
		case 4:
		{
			int nPeriod, nMin, nMax, nMean;

			ITEMSUnpackByTime(nValue, 0, &nPeriod, &nMin, &nMax);
			nMean = (nMin + nMax) / 2;
			ADD_ITEM_COST_N(ptStatCost->multiply, ptStatCost->add, nMean, 1024)
			break;
		}
		case 5:
		{
			int nClass, nTab, nLevel;

			ITEMSDecodeSkillTab(nValue, &nClass, &nTab, &nLevel);
			ADD_ITEM_COST_N(ptStatCost->multiply, ptStatCost->add, nLevel * nLevel, 4096)
			break;
		}
		default:
			ADD_ITEM_COST_N(ptStatCost->multiply, ptStatCost->add, nValue, 1024)
			break;
		}
	}
	*pnBuy += nBuyAdd;
	*pnSell += nSellAdd;
	*pnRepair += nRepairAdd;
}

static int ITEMSGetOldGambleCost(HUNIT hItem)
{
	return (ItemTblsGetItemStats(ItemTblsFindItemIndexByCode(ITEMSGetNormalCode(hItem))))->gamble_cost;
}

static int ITEMSGetGambleCost(HUNIT hItem, int nPlayerLevel)
{
	PTITEMSTXT ptItemStats;
	PTITEMSTXT ptBetter;
	DWORD dwUberCode, dwUltraCode;
	int nUberIndex, nUltraIndex;
	int nUberChance, nUltraChance;
	int nUberCost, nUltraCost;
	int nTypeLevel;
	int nStack;
	int nLevel;
	int nCost;

	nLevel = nPlayerLevel;
	ptItemStats = ItemTblsGetItemStats(ItemTblsFindItemIndexByCode(ITEMSGetNormalCode(hItem)));
#line 3314
	D2ASSERT(ptItemStats);
	dwUltraCode = ptItemStats->ultracode;
	dwUberCode = ptItemStats->ubercode;
	nUberIndex = 0;
	nUltraIndex = 0;
	nUberChance = 0;
	nUltraChance = 0;
	nUberCost = 0;
	nUltraCost = 0;
	if (ptItemStats->code == 544106866 || ptItemStats->code == 544566625)
		return ptItemStats->gamble_cost;
	nStack = (ptItemStats->minstack + ptItemStats->maxstack) / 2;
	if (nStack < 1)
		nStack = 1;
	nCost = ptItemStats->cost * nStack;
	nTypeLevel = ptItemStats->level;
	if (dwUberCode && ptItemStats->ubercode != 538976304)
	{
		ptBetter = ItemTblsFindItemByCode(dwUberCode, &nUberIndex);
		if (ptBetter)
		{
			nUberChance = (nPlayerLevel - ptBetter->level) * 100 / 2 + 1;
			if (nUberChance < 0)
				nUberChance = 0;
			nUberCost = ptBetter->cost;
		}
	}
	if (dwUltraCode && ptItemStats->ultracode != 538976304)
	{
		ptBetter = ItemTblsFindItemByCode(dwUltraCode, &nUltraIndex);
		if (ptBetter)
		{
			nUltraChance = (nPlayerLevel - ptBetter->level) * 100 / 4 + 1;
			if (nUltraChance < 0)
				nUltraChance = 0;
			nUltraCost = ptBetter->cost;
		}
	}
	nCost = ((10000 - nUltraChance - nUberChance) * nCost + nUltraCost * nUltraChance + nUberCost * nUberChance) / 10000;
	nLevel = ITEMSMax(nLevel, 5);
	return ((max(0, nTypeLevel - 45) - nTypeLevel / 2 + nLevel) * 250 / 3 + nCost) * ((nLevel * 2 + 1) / 3 + 20) / 15;
}

static void ITEMSAddSkillCosts(HUNIT hItem, int *pnBuy, int *pnSell, int *pnRepair);

DWORD __fastcall ITEMSCalcPrice(HUNIT hUnit, int nDifficulty, DWORD dwQuestArg, int nVendor, int nType, int nPlayerLevel)
{
	HUNIT hItem = hUnit;
	int nMode = nType;
	PTITEMSTXT ptItemStats;
	PTMONSTATS ptMonStats;
	PTBOOKSTXT ptBookMods;
	PTMAGICAFFIXTXT ptMods;
	PTUNIQUEITEMSTXT ptUniqueMods;
	PTSETITEMSTXT ptSetMods;
	PTNPCTXT ptNpcStats;
	PTINVLISTNODE ptNode;
	HUNIT hSocketed;
	int nBuy, nSell, nRepair;
	int nBuyAdd, nSellAdd, nRepairAdd;
	int nQuantity;
	int nMaxStack;
	int nDefense;
	int nQuality;
	int nIndex;
	int nAffix;
	int nCost;
	PTITEMSTXT ptSocketStats;
	int nChargesCost;
	int nDurability, nMaxDurability;
	BOOL fIdentified;
	BOOL fMagic;
	int i, j;

#line 3400
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
#line 3403
	if (ITEMSDataTestFlags(hItem, 131072))
		return 1;
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
	nQuantity = StatsUnitGetValue(hItem, 70);
	if (nQuantity <= 0)
		nQuantity = 1;
	if (nMode == 2)
	{
		if (ITEMSTestNewVersion(hItem))
			return ITEMSGetGambleCost(hItem, nPlayerLevel);
		return ITEMSGetOldGambleCost(hItem);
	}
	nBuy = 0;
	nSell = 0;
	nRepair = 0;
	if (ITEMSTestEar(hItem))
	{
		nBuy = ITEMSDataGetEarLevel(hItem) * ptItemStats->cost;
		nSell = nBuy;
	}
	else if (ITEMSIsA(hItem, 40))
	{
		ptMonStats = MonsterTblsGetStats(ITEMSDataGetUniqueOrSetRow(hItem));
		nBuy = ptItemStats->cost + (ptMonStats ? ptMonStats->Level[nDifficulty] * 8 : 0);
		nSell = nBuy;
	}
	else if (ITEMSIsA(hItem, 18))
	{
		ptBookMods = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3449
		D2ASSERT(ptBookMods);
		nBuy = ptBookMods->costpercharge * nQuantity + ptItemStats->cost;
		nSell = nBuy;
	}
	else if (ITEMSGetQuiver(hItem))
	{
		nBuy = ptItemStats->cost * nQuantity / 1024;
		nSell = nBuy;
		nMaxStack = ITEMSGetTypeMaxStack(hItem);
		nRepair = ptItemStats->cost * nMaxStack / 1024;
	}
	else
	{
		nBuy = ptItemStats->cost * nQuantity;
		nSell = nBuy;
		if (ITEMSGetTypeStackable(hItem))
		{
			nMaxStack = ITEMSGetTypeMaxStack(hItem);
			if (nQuantity > nMaxStack)
				nQuantity = nMaxStack;
			if (nQuantity < nMaxStack && StatsUnitGetValue(hItem, 253))
				nRepair = ptItemStats->cost;
			else
				nRepair = (nMaxStack - nQuantity) * ptItemStats->cost;
		}
		else
			nRepair = ptItemStats->cost;
	}
	if (ITEMSIsA(hItem, 50))
	{
		nDefense = StatsUnitGetBaseValue(hItem, 31);
		if (ptItemStats->maxac - ptItemStats->minac + 1 != 0 && ptItemStats->maxac != 0)
		{
			nBuy = ptItemStats->cost * nDefense / ptItemStats->maxac;
			nSell = ptItemStats->cost * nDefense / ptItemStats->maxac;
			nRepair = ptItemStats->cost * nDefense / ptItemStats->maxac;
		}
	}
#line 3496
	fIdentified = ITEMSDataTestFlags(hItem, 16);
	fMagic = ITEMSTestModTypeMagicOrAbove(hItem);
	nQuality = ITEMSDataGetModType(hItem);
	if (!fMagic)
		ITEMSAddSkillCosts(hItem, &nBuy, &nSell, &nRepair);
	if (fIdentified)
	{
		nBuyAdd = 0;
		nSellAdd = 0;
		nRepairAdd = 0;
		nAffix = (int)ITEMSDataGetAutoAffix(hItem);
		if (nAffix >= 0)
		{
			ptMods = ItemTblsGetMagicAffix(nAffix);
			ADD_ITEM_COST(ptMods->multiply, ptMods->add)
		}
		switch (nQuality)
		{
		case 6:
		case 8:
			for (j = 0; j < 3; j++)
			{
				nAffix = (int)ITEMSDataGetMagicPrefixAt(hItem, j);
				if (nAffix >= 0)
				{
					ptMods = ItemTblsGetMagicAffix(nAffix);
					ADD_ITEM_COST(ptMods->multiply, ptMods->add)
				}
				nAffix = (int)ITEMSDataGetMagicSuffixAt(hItem, j);
				if (nAffix >= 0)
				{
					ptMods = ItemTblsGetMagicAffix(nAffix);
					ADD_ITEM_COST(ptMods->multiply, ptMods->add)
				}
			}
			ITEMSAddStatCosts(hItem, &nBuy, &nSell, &nRepair);
			break;
		case 7:
			ptUniqueMods = ItemTblsGetUniqueItem(ITEMSDataGetUniqueOrSetRow(hItem));
			if (ptUniqueMods)
			{
				ADD_ITEM_COST(ptUniqueMods->cost_mult, ptUniqueMods->cost_add)
				break;
			}
		case 4:
			nAffix = (int)ITEMSDataGetMagicPrefixAt(hItem, 0);
			if (nAffix >= 0)
			{
				ptMods = ItemTblsGetMagicAffix(nAffix);
				ADD_ITEM_COST(ptMods->multiply, ptMods->add)
			}
			nAffix = (int)ITEMSDataGetMagicSuffixAt(hItem, 0);
			if (nAffix >= 0)
			{
				ptMods = ItemTblsGetMagicAffix(nAffix);
				ADD_ITEM_COST(ptMods->multiply, ptMods->add)
			}
			ITEMSAddStatCosts(hItem, &nBuy, &nSell, &nRepair);
			break;
		case 5:
			ptSetMods = ItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
			nIndex = ITEMSGetIndexInSet(hItem);
			if (nIndex >= 0)
			{
				ADD_ITEM_COST(ptSetMods->items[nIndex].cost_mult, ptSetMods->items[nIndex].cost_add)
			}
			break;
		case 1:
			nBuyAdd = -(nBuy / 2);
			nSellAdd = -(nSell / 2);
			nRepairAdd = -(nRepair / 2);
			break;
		case 3:
			ITEMSAddStatCosts(hItem, &nBuy, &nSell, &nRepair);
			break;
		}
		nBuy += nBuyAdd;
		nSell += nSellAdd;
		nRepair += nRepairAdd;
		if (fMagic)
			ITEMSAddSkillCosts(hItem, &nBuy, &nSell, &nRepair);
	}
	nBuyAdd = 0;
	nSellAdd = 0;
	nRepairAdd = 0;
	if (hItem->ptInventory)
	{
		ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hItem->ptInventory);
		while (ptNode)
		{
			hSocketed = INVENTORYNodeGetKeyA(ptNode);
			ptNode = INVENTORYNodeGetNext(ptNode);
			if (hSocketed)
			{
				ptSocketStats = ItemTblsGetItemStats(hSocketed->dwClassId);
				nCost = ptSocketStats->cost / 2;
				nBuyAdd += nCost;
				nSellAdd += nCost;
				nRepairAdd += nCost;
			}
		}
		nBuy += nBuyAdd;
		nSell += nSellAdd;
		nRepair += nRepairAdd;
	}
#line 3690
	if (ITEMSDataTestFlags(hUnit, 4194304))
		nSell /= 4;
	if (ITEMSIsClassSpecific(hItem))
		nSell /= 4;
	switch (nMode)
	{
	case 3:
		if (!ITEMSGetQuiverByIndex(ITEMSGetType(hItem)) && !ITEMSGetTypeThrowable(hItem) && ITEMSTestTypeHasDurability(hItem))
		{
			nChargesCost = ITEMSGetChargesCost(hItem, nRepair);
			nDurability = StatsUnitGetValue(hItem, 72);
			nMaxDurability = StatsUnitCalcMaxDurability(hItem);
			if (nMaxDurability && nDurability < nMaxDurability)
			{
				if (StatsUnitGetValue(hItem, 252))
					nRepair = (nMaxDurability - 1) * nRepair / nMaxDurability;
				else
					nRepair = (nMaxDurability - nDurability) * nRepair / nMaxDurability;
			}
			else
				nRepair = 0;
			nRepair += nChargesCost;
		}
		break;
	}
	ptNpcStats = MonsterTblsGetNpc(nVendor);
#line 3740
	D2ASSERT(ptNpcStats);
	SCALE_ITEM_COST(nBuy, ptNpcStats->sell_mult, ptNpcStats->sell_mult)
	SCALE_ITEM_COST(nSell, ptNpcStats->buy_mult, ptNpcStats->sell_mult)
	SCALE_ITEM_COST(nRepair, ptNpcStats->rep_mult, ptNpcStats->rep_mult)
	for (i = 0; i < 3; i++)
	{
		if (ptNpcStats->questflag[i] && (StepTestGridBit((void **)dwQuestArg, ptNpcStats->questflag[i], 0) == 1 || StepTestGridBit((void **)dwQuestArg, ptNpcStats->questflag[i], 1) == 1))
		{
			SCALE_ITEM_COST(nBuy, ptNpcStats->questsellmult[i], ptNpcStats->questsellmult[i])
			SCALE_ITEM_COST(nSell, ptNpcStats->questbuymult[i], ptNpcStats->questbuymult[i])
			SCALE_ITEM_COST(nRepair, ptNpcStats->questrepmult[i], ptNpcStats->questrepmult[i])
		}
	}
	if (nSell > ptNpcStats->max_buy[nDifficulty])
		nSell = ptNpcStats->max_buy[nDifficulty];
	switch (nMode)
	{
	case 1:
		return ITEMSMax(1, nSell);
	case 3:
		return ITEMSMax(1, nRepair);
	}
	return ITEMSMax(1, nBuy);
}

static __inline int ITEMSCalcSkillCostBig(int nCost, int nMult, int nAdd, int nDiv, int nLevel)
{
	return (nMult / nDiv * nCost + nAdd) * nLevel;
}

static __inline int ITEMSCalcSkillCost(int nCost, int nMult, int nAdd, int nDiv, int nLevel)
{
	return (nMult * nCost / nDiv + nAdd) * nLevel;
}

static void ITEMSAddSkillCosts(HUNIT hItem, int *pnBuy, int *pnSell, int *pnRepair)
{
	PTSKILLSTXT ptSkill;
	int nBuyAdd, nSellAdd, nRepairAdd;
	DWORD dwStat;
	DWORD dwSkill;
	int nLevel;
	int nFactor;
	int i;

	if (ITEMSGetStaffMods(hItem) == NUM_PLAYERCLASS)
		return;
	nBuyAdd = 0;
	nSellAdd = 0;
	nRepairAdd = 0;
	for (i = 0; i < (int)sgcnItemSkillStats; i++)
	{
		dwStat = StatsGetTotalValue(hItem, sgcadwItemSkillStats[i]);
		if ((int)dwStat > 0)
		{
			LoggingUnpackDword(dwStat, &dwSkill, &nLevel);
			ptSkill = DataTblsGetSkill(dwSkill);
			nFactor = 2 * nLevel - 1;
			if (*pnBuy > 65535 && ptSkill->cost_mult)
			{
				nBuyAdd += ITEMSCalcSkillCostBig(*pnBuy, ptSkill->cost_mult, ptSkill->cost_add, 1024, nFactor);
				nSellAdd += ITEMSCalcSkillCostBig(*pnSell, ptSkill->cost_mult, ptSkill->cost_add, 4096, nFactor);
				nRepairAdd += ITEMSCalcSkillCostBig(*pnRepair, ptSkill->cost_mult, ptSkill->cost_add, 1024, nFactor);
			}
			else
			{
				nBuyAdd += ITEMSCalcSkillCost(*pnBuy, ptSkill->cost_mult, ptSkill->cost_add, 1024, nFactor);
				nSellAdd += ITEMSCalcSkillCost(*pnSell, ptSkill->cost_mult, ptSkill->cost_add, 4096, nFactor);
				nRepairAdd += ITEMSCalcSkillCost(*pnRepair, ptSkill->cost_mult, ptSkill->cost_add, 1024, nFactor);
			}
		}
	}
	*pnBuy += nBuyAdd;
	*pnSell += nSellAdd;
	*pnRepair += nRepairAdd;
}

DWORD __stdcall ITEMSGetPrice(HUNIT hItem, int nDifficulty, DWORD dwQuestArg, int nVendor, int nMode, int nPlayerLevel)
{
	return ITEMSCalcPrice(hItem, nDifficulty, dwQuestArg, nVendor, nMode, nPlayerLevel);
}

DWORD __stdcall ITEMSGetTypeMaxStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3811
	D2ASSERT(ptItemStats);
	return ptItemStats->maxstack;
}

DWORD __stdcall ITEMSGetTypeMaxStack(HUNIT hItem)
{
	int nMaxStack;

#line 3822
	D2ASSERT(hItem);
#line 3823
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	nMaxStack = ITEMSGetTypeMaxStackNoCheck(hItem->dwClassId);
	nMaxStack += StatsUnitGetValue(hItem, 254);
	nMaxStack = min(nMaxStack, 511);
	return nMaxStack;
}

DWORD __stdcall ITEMSGetTypeSpawnStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3840
	D2ASSERT(ptItemStats);
	return ptItemStats->spawnstack;
}

DWORD __stdcall ITEMSGetTypeSpawnStack(HUNIT hItem)
{
#line 3855
	D2ASSERT(hItem);
#line 3856
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeSpawnStackNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSGetTypeMinStackNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3870
	D2ASSERT(ptItemStats);
	return ptItemStats->minstack;
}

DWORD __stdcall ITEMSGetTypeMinStack(HUNIT hItem)
{
#line 3879
	D2ASSERT(hItem);
#line 3880
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGetTypeMinStackNoCheck(hItem->dwClassId);
}

DWORD __stdcall ITEMSTestTypeBitfieldFourthBit(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3889
	D2ASSERT(hItem);
#line 3890
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3892
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 8;
}

int __stdcall ITEMSGetSpellIcon(HUNIT hItem)
{
	PTBOOKSTXT ptBookMods;
	PTITEMSTXT ptItemStats;
	BYTE bIcon;

#line 3904
	D2ASSERT(hItem);
#line 3905
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	if (ITEMSGetType(hItem) == 18 || ITEMSGetType(hItem) == 22)
	{
		ptBookMods = ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
		if (!ptBookMods)
			return -1;
		bIcon = ptBookMods->spellicon;
	}
	else
	{
		ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 3917
		D2ASSERT(ptItemStats);
		bIcon = ptItemStats->spellicon;
	}
	return bIcon;
}

BYTE __stdcall ITEMSGetTypeDurWarning(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3928
	D2ASSERT(hItem);
#line 3929
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3931
	D2ASSERT(ptItemStats);
	return ptItemStats->durwarning;
}

BYTE __stdcall ITEMSGetTypeQntWarning(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 3940
	D2ASSERT(hItem);
#line 3941
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3943
	D2ASSERT(ptItemStats);
	return ptItemStats->qntwarning;
}

BYTE __stdcall ITEMSGetTypeStrBonus(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;
	BYTE bBonus;

#line 3952
	D2ASSERT(hItem);
#line 3953
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3956
	D2ASSERT(ptItemStats);
	bBonus = ptItemStats->strbonus;
	if (bBonus == 1)
		bBonus = 100;
	return bBonus;
}

BYTE __stdcall ITEMSGetTypeDexBonus(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;
	BYTE bBonus;

#line 3969
	D2ASSERT(hItem);
#line 3970
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3973
	D2ASSERT(ptItemStats);
	bBonus = ptItemStats->dexbonus;
	if (bBonus == 1)
		bBonus = 100;
	return bBonus;
}

DWORD __stdcall ITEMSGetTypeHasInvNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 3987
	D2ASSERT(ptItemStats);
	return ptItemStats->hasinv;
}

DWORD __stdcall ITEMSGetTypeHasInv(HUNIT hItem)
{
#line 3996
	D2ASSERT(hItem);
#line 3997
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
#line 3998
	D2ASSERT(UnitGetClass(hItem) != -1);
	return ITEMSGetTypeHasInvNoCheck(UnitGetClass(hItem));
}

BOOL __stdcall ITEMSTestTypeHasDurability(HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 4009
	D2ASSERT(hItem);
#line 4010
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 4012
	D2ASSERT(ptItemStats);
	if (ptItemStats->durability > 0 && ptItemStats->nodurability == 0)
	{
		if (StatsUnitCalcMaxDurability(hItem))
			return TRUE;
		return FALSE;
	}
	return FALSE;
}

DWORD __stdcall ITEMSTestKeepsRolledQuality(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

#line 4028
	D2ASSERT(hItem);
#line 4029
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 4034
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].mods;
}

int __stdcall ITEMSGetStaffMods(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

#line 4046
	D2ASSERT(hItem);
#line 4047
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	if (hItem->eType != UNIT_ITEM)
		eType = 1;
	else
		eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 4053
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	if (ptItemTypesTbl->ptItemTypeStats[eType].staffmods == 255)
		return NUM_PLAYERCLASS;
	return ptItemTypesTbl->ptItemTypeStats[eType].staffmods;
}

BYTE __stdcall ITEMSGetTypeGemSocketsNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 4079
	D2ASSERT(ptItemStats);
	return ptItemStats->gemsockets;
}

BYTE __stdcall ITEMSGetTypeGemSockets(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;
	int nLevel;
	int nMax;
	int nSockets;

#line 4088
	D2ASSERT(hItem);
#line 4089
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	nSockets = ITEMSGetTypeGemSocketsNoCheck(hItem->dwClassId);
	nLevel = ITEMSGetLevelId(hItem);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetType(hItem);
#line 4102
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	if (nLevel <= 25)
		nMax = ptItemTypesTbl->ptItemTypeStats[eType].maxsock1;
	else if (nLevel <= 40)
		nMax = ptItemTypesTbl->ptItemTypeStats[eType].maxsock25;
	else
		nMax = ptItemTypesTbl->ptItemTypeStats[eType].maxsock40;
	nSockets = min(nSockets, nMax);
	return nSockets;
}

BYTE __stdcall ITEMSCurGemSockets(HUNIT hItem)
{
#line 4123
	D2ASSERT(hItem);
#line 4124
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return StatsUnitGetValue(hItem, 194);
}

void __stdcall ITEMSAddGemSockets(HUNIT hItem, int nSockets)
{
	BYTE bInvWidth = 0, bInvHeight = 0;
	int nMax;
	int nLimit;
	int nOld;

#line 4147
	D2ASSERT(hItem);
#line 4148
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	nMax = 6;
	ITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
	nMax = min(nMax, bInvWidth * bInvHeight);
	if (bInvWidth * bInvHeight == 0)
		return;
	switch (ITEMSDataGetModType(hItem))
	{
	case 5:
	case 7:
		nOld = StatsUnitGetValue(hItem, 194);
		if (nOld > 0)
			nSockets = nOld;
		else
			nMax = min(nMax, 1);
		break;
	case 6:
		nMax = min(nMax, 1);
		break;
	case 4:
		nMax = min(nMax, 4);
		break;
	case 8:
		nMax = min(nMax, 3);
		break;
	}
	nLimit = ITEMSGetTypeGemSockets(hItem);
	nMax = min(nMax, nLimit);
	nSockets = max(nSockets, 1);
	nSockets = min(nSockets, nMax);
	ITEMSDataSetFlags(hItem, 2048, TRUE);
	StatsUnitSetValue(hItem, 194, nSockets);
}

void __stdcall ITEMSSetGemSockets(HUNIT hItem, int nSockets)
{
	BYTE bInvWidth = 0, bInvHeight = 0;
	int nMax;
	int nLimit;

#line 4208
	D2ASSERT(hItem);
#line 4209
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	nMax = 6;
	ITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
	nMax = ITEMSMin(nMax, bInvWidth * bInvHeight);
	if (nMax == 0)
		return;
	nLimit = ITEMSGetTypeGemSockets(hItem);
	nMax = min(nMax, nLimit);
	nSockets = max(nSockets, 1);
	nSockets = min(nSockets, nMax);
	ITEMSDataSetFlags(hItem, 2048, TRUE);
	StatsUnitSetValue(hItem, 194, nSockets);
}

int __stdcall ITEMSGemApplyTypeByIndex(DWORD nIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(nIndex);
#line 4241
	D2ASSERT(ptItemStats);
	return ptItemStats->gemapplytype;
}

int __stdcall ITEMSGemApplyType(HUNIT hItem)
{
#line 4262
	D2ASSERT(hItem);
#line 4263
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSGemApplyTypeByIndex(hItem->dwClassId);
}

BOOL __stdcall ITEMSIsGem(HUNIT hItem)
{
	return ITEMSIsA(hItem, 53);
}

DWORD __stdcall ITEMSGetRuneWord(HUNIT hItem)
{
	RUNEWORDSTBLDESC *ptRuneWordsTbl;
	PTRUNESTXT ptRuneWord;
	PTITEMSTXT ptItemStats;
	PTINVLISTNODE ptNode;
	HUNIT hRune;
	int anRunes[6];
	int nRunes;
	int nSockets;
	int nQuality;
	int i, j;

	if (!hItem)
		return 0;
	nQuality = ITEMSDataGetModType(hItem);
	if (nQuality >= 4 && nQuality <= 8)
		return 0;
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats->quest)
		return 0;
	if (!hItem->ptInventory)
		return 0;
	ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hItem->ptInventory);
	if (!ptNode)
		return 0;
	nRunes = 0;
	while (ptNode)
	{
		hRune = INVENTORYNodeGetKeyA(ptNode);
		if (!hRune)
			return 0;
		if (!ITEMSIsA(hRune, 74))
			return 0;
		anRunes[nRunes] = hRune->dwClassId;
		nRunes++;
		ptNode = INVENTORYNodeGetNext(ptNode);
	}
	nSockets = ITEMSCurGemSockets(hItem);
	if (nSockets != nRunes)
		return 0;
	ptRuneWordsTbl = ItemTblsGetRuneWordDesc();
#line 4345
	D2ASSERT(ptRuneWordsTbl);
	for (i = 0; i < ptRuneWordsTbl->nSize; i++)
	{
		ptRuneWord = &ptRuneWordsTbl->ptRuneWords[i];
		if (!ptRuneWord->complete)
			goto next;
		for (j = 0; j < 6; j++)
		{
			if (ptRuneWord->rune[j] <= 0)
				break;
			if (nRunes < j || anRunes[j] != ptRuneWord->rune[j])
				goto next;
		}
		if (j < nSockets)
			goto next;
		for (j = 0; j < 3 && ptRuneWord->etype[j]; j++)
		{
			if (ITEMSIsA(hItem, ptRuneWord->etype[j]))
				goto next;
		}
		for (j = 0; j < 6 && ptRuneWord->itype[j]; j++)
		{
			if (ITEMSIsA(hItem, ptRuneWord->itype[j]))
				return (DWORD)ptRuneWord;
		}
next:	;
	}
	return 0;
}

BOOL __stdcall ITEMSIsAByIndex(DWORD dwItemClassIndex, int nType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	PTITEMTYPESTXT ptItemTypes;
	int anTypeStack[16];
	int nStackIndex;
	int eType;

	eType = ITEMSGetTypeNoCheck(dwItemClassIndex);
	if (!nType)
		return TRUE;
	if (!eType || (BYTE)eType == 255)
		return FALSE;
	nStackIndex = 0;
	anTypeStack[0] = eType;
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	ptItemTypes = ptItemTypesTbl->ptItemTypeStats;
	for (;;)
	{
		if (nType == eType)
			return TRUE;
		if (eType >= ptItemTypesTbl->nSize)
		{
#line 4421
			ErrorManagerLog("Invalid item type at line %d of file %s", __LINE__, D2_THIS_FILE);
			return FALSE;
		}
		if (ptItemTypes[eType].equiv1)
		{
			anTypeStack[nStackIndex++] = ptItemTypes[eType].equiv1;
			if (ptItemTypes[eType].equiv2)
				anTypeStack[nStackIndex++] = ptItemTypes[eType].equiv2;
		}
#line 4431
		D2ASSERT(nStackIndex < 14);
		if (nStackIndex == 0)
			return FALSE;
		eType = anTypeStack[--nStackIndex];
	}
}

BOOL __stdcall ITEMSTypeIsA(int eType, int nType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	PTITEMTYPESTXT ptItemTypes;
	int anTypeStack[16];
	int nStackIndex;

	if (!nType)
		return TRUE;
	if (!eType)
		return FALSE;
	nStackIndex = 0;
	anTypeStack[0] = eType;
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	ptItemTypes = ptItemTypesTbl->ptItemTypeStats;
	for (;;)
	{
		if (nType == eType)
			return TRUE;
#line 4480
		D2ASSERT(eType <= ptItemTypesTbl->nSize);
		if (ptItemTypes[eType].equiv1)
		{
			anTypeStack[nStackIndex++] = ptItemTypes[eType].equiv1;
			if (ptItemTypes[eType].equiv2)
				anTypeStack[nStackIndex++] = ptItemTypes[eType].equiv2;
		}
#line 4488
		D2ASSERT(nStackIndex < 14);
		if (nStackIndex == 0)
			return FALSE;
		eType = anTypeStack[--nStackIndex];
	}
}

BOOL __stdcall ITEMSIsA(HUNIT hItem, int nType)
{
	if (!hItem)
		return FALSE;
#line 4519
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSIsAByIndex(hItem->dwClassId, nType);
}

DWORD __stdcall ITEMSTestTypeBitfieldFirstBit(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 4529
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 1;
}

DWORD __stdcall ITEMSTestTypeBitfieldSecondBit(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 4539
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 2;
}

DWORD __stdcall ITEMSTestTypeBitfieldThirdBit(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 4549
	D2ASSERT(ptItemStats);
	return ptItemStats->bitfield1 & 4;
}

BOOL __stdcall ITEMSTestTypeSellableNoCheck(DWORD dwItemClassIndex)
{
	PTITEMTYPEDATA ptItemStats;

	ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(dwItemClassIndex);
#line 4559
	D2ASSERT(ptItemStats);
	if (!(ptItemStats->quest >= 1)) {
		if (ptItemStats->type != 39)
			return TRUE; }
	return FALSE;
}

DWORD __stdcall ITEMSDataGetUniqueOrSetRow(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 4577
	D2ASSERT(hItem);
#line 4578
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4580
	D2ASSERT(ptItemData);
	return ptItemData->dwUniqueOrSetRow;
}

void __stdcall ITEMSDataSetUniqueOrSetRow(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 4589
	D2ASSERT(hItem);
#line 4590
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4592
	D2ASSERT(ptItemData);
	ptItemData->dwUniqueOrSetRow = dwValue;
}

void __stdcall ITEMSDataGetRealmData(HUNIT hItem, DWORD *pdwLow, DWORD *pdwHigh)
{
	PTITEMDATA ptItemData;

#line 4601
	D2ASSERT(hItem);
#line 4602
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4604
	D2ASSERT(ptItemData);
	*pdwLow = ptItemData->adwRealmData[0];
	*pdwHigh = ptItemData->adwRealmData[1];
}

void __stdcall ITEMSDataSetRealmData(HUNIT hItem, DWORD dwLow, DWORD dwHigh)
{
	PTITEMDATA ptItemData;

#line 4615
	D2ASSERT(hItem);
#line 4616
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4618
	D2ASSERT(ptItemData);
	ptItemData->adwRealmData[0] = dwLow;
	ptItemData->adwRealmData[1] = dwHigh;
}

void __stdcall ITEMSDataSetOwnerId(HUNIT hItem, DWORD dwValue)
{
	PTITEMDATA ptItemData;

#line 4628
	D2ASSERT(hItem);
#line 4629
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4631
	D2ASSERT(ptItemData);
	ptItemData->dwOwnerId = dwValue;
}

DWORD __stdcall ITEMSDataGetOwnerId(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 4639
	D2ASSERT(hItem);
#line 4640
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 4642
	D2ASSERT(ptItemData);
	return ptItemData->dwOwnerId;
}

DWORD __stdcall ITEMSTestHasBodyLoc(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	BYTE bBodyLoc1, bBodyLoc2;
	int eType;

#line 4651
	D2ASSERT(hItem);
#line 4652
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	bBodyLoc1 = 0;
	bBodyLoc2 = 0;
	ITEMSGetTypeBodyLocs(hItem, &bBodyLoc1, &bBodyLoc2);
	if (bBodyLoc1 == 0 && bBodyLoc2 == 0)
		return 0;
	if (hItem->eType != UNIT_ITEM)
		eType = 1;
	else
		eType = (int)ITEMSGetTypeNoCheck(hItem->dwClassId);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
#line 4665
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].body;
}

BOOL __stdcall ITEMSIsClassSpecific(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

#line 4678
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetType(hItem);
#line 4684
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].Class != 255;
}

BOOL __stdcall ITEMSIsClassSpecificByIndex(DWORD dwItemClassIndex)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetTypeNoCheck(dwItemClassIndex);
#line 4701
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	return ptItemTypesTbl->ptItemTypeStats[eType].Class != 255;
}

int __stdcall ITEMSGetClassSpecific(HUNIT hItem)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	int eType;

#line 4713
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemTypesTbl = ItemTblsGetItemTypeDesc();
	eType = ITEMSGetType(hItem);
#line 4719
	D2ASSERT(eType <= ptItemTypesTbl->nSize);
	if (ptItemTypesTbl->ptItemTypeStats[eType].Class != 255)
		return ptItemTypesTbl->ptItemTypeStats[eType].Class;
	return NUM_PLAYERCLASS;
}

WORD __stdcall ITEMSGetWClassIndex(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;
	DWORD i;

	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 4753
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
#line 4769
	D2ASSERT(ptItemStats);
	return ptItemStats->Transmogrify != 0;
}

BOOL __stdcall ITEMSTestTypeTransmogrify(HUNIT hItem)
{
#line 4782
	D2ASSERT(hItem);
#line 4783
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	return ITEMSTestTypeTransmogrifyNoCheck(hItem->dwClassId);
}

BOOL __stdcall ITEMSTestModTypeMagicOrAbove(HUNIT hItem)
{
	int nModType;

	nModType = ITEMSDataGetModType(hItem);
	if (nModType >= 4 && nModType <= 8)
		return TRUE;
	return FALSE;
}

BOOL __stdcall ITEMSTestSellable(HUNIT hItem)
{
#line 4814
	if (!(ITEMSDataTestFlags(hItem, 4096) != 0)) {
		return ITEMSTestTypeSellableNoCheck(hItem->dwClassId); }
	return FALSE;
}

BYTE __stdcall ITEMSGetTypeHitClass(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;

#line 4826
	D2ASSERT(hItem);
#line 4827
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 4829
	D2ASSERT(ptStats);
	return ptStats->bHitClass;
}

BOOL __stdcall ITEMSTestOneOrTwoHanded(HUNIT hPlayer, HUNIT hItem)
{
	PTITEMTYPEDATA ptItemStats;

#line 4838
	D2ASSERT(hItem);
#line 4840
	D2ASSERT(hPlayer);
	if (hPlayer->eType == UNIT_PLAYER && hPlayer->dwClassId == 4)
	{
		ptItemStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 4848
		D2ASSERT(ptItemStats);
		if (ptItemStats->bOneOrTwoHanded)
			return TRUE;
	}
	return FALSE;
}

#define NUM_ICLASSES		9
#define NUM_ITRANSFORMS		21

static void ITEMSPackTransform(int nClass, int nTransform, BYTE *pbTransform)
{
#line 4882
	D2ASSERT(nClass < NUM_ICLASSES);
#line 4883
	D2ASSERT(nTransform < NUM_ITRANSFORMS);
	*pbTransform = (BYTE)((nTransform & 31) + (nClass << 5));
}

BYTE * __stdcall ITEMSGetColorTransform(HUNIT hUnit, HUNIT hItem, BYTE *pbTransform, BOOL fInventory)
{
	PTITEMSTXT ptItemStats;
	PTITEMSTXT ptGemItemStats;
	PTGEMSTXT ptGemMods;
	PTMAGICAFFIXTXT ptMagicMods;
	PTUNIQUEITEMSTXT ptUniqueMods;
	PTSETITEMSTXT ptSetItemMods;
	DWORD dwQuality;
	DWORD dwAffix;
	void *pNode;
	HUNIT hGem;
	DWORD i;

	if (hItem == NULL)
		return NULL;
	if (hUnit != NULL)
	{
		if (StatsGetState(hUnit, 16) && ITEMSIsA(hItem, 46))
		{
			ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, 9);
		}
		if (StatsGetState(hUnit, 31) && ITEMSIsA(hItem, 46))
		{
			ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, 12);
		}
	}
	dwQuality = ITEMSDataGetModType(hItem);
	if (dwQuality == 4 || dwQuality == 6)
	{
		for (i = 0; i < 3; i++)
		{
			dwAffix = (DWORD)ITEMSDataGetMagicSuffixAt(hItem, i);
			if (dwAffix == (DWORD)-1)
				continue;
			ptMagicMods = ItemTblsGetMagicAffix(dwAffix);
#line 4930
			D2ASSERT(ptMagicMods);
			if (ptMagicMods->transformcolor != 255)
			{
				ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
				ITEMSPackTransform(ptItemStats->Transform, ptMagicMods->transformcolor, pbTransform);
				if (fInventory)
					return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptMagicMods->transformcolor);
				return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
			}
		}
		for (i = 0; i < 3; i++)
		{
			dwAffix = (DWORD)ITEMSDataGetMagicPrefixAt(hItem, i);
			if (dwAffix == (DWORD)-1)
				continue;
			ptMagicMods = ItemTblsGetMagicAffix(dwAffix);
#line 4949
			D2ASSERT(ptMagicMods);
			if (ptMagicMods->transformcolor != 255)
			{
				ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
				ITEMSPackTransform(ptItemStats->Transform, ptMagicMods->transformcolor, pbTransform);
				if (fInventory)
					return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptMagicMods->transformcolor);
				return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
			}
		}
	}
	else if (dwQuality == 7)
	{
		ptUniqueMods = ItemTblsGetUniqueItem(ITEMSDataGetUniqueOrSetRow(hItem));
		if (!ptUniqueMods)
			return NULL;
		if (ptUniqueMods->transform)
		{
			ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
			ITEMSPackTransform(ptItemStats->Transform, ptUniqueMods->transformcolor, pbTransform);
			if (fInventory)
			{
				if (!ptUniqueMods->invtransform)
					return NULL;
				return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptUniqueMods->transformcolor);
			}
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptUniqueMods->transformcolor);
		}
	}
	else if (dwQuality == 5)
	{
		ptSetItemMods = ItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
#line 4982
		D2ASSERT(ptSetItemMods);
		if (ptSetItemMods->transform)
		{
			ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
			ITEMSPackTransform(ptItemStats->Transform, ptSetItemMods->transformcolor, pbTransform);
			if (fInventory)
				return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptSetItemMods->transformcolor);
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptSetItemMods->transformcolor);
		}
	}
#line 4995
	else if (ITEMSGetTypeHasInv(hItem) && ITEMSGetTypeGemSockets(hItem) > 0 && ITEMSDataTestFlags(hItem, 2048))
	{
		pNode = INVENTORYGetCategoryListHead((PTINVENTORY)hItem->ptInventory);
		if (pNode != NULL)
		{
			hGem = INVENTORYNodeGetKeyA((PTINVLISTNODE)pNode);
			if (hGem != NULL && UnitGetType(hGem) == UNIT_ITEM && ITEMSGetType(hGem) == 20)
			{
				ptGemItemStats = ItemTblsGetItemStats(hGem->dwClassId);
#line 5009
				D2ASSERT(ptGemItemStats);
				ptGemMods = ItemTblsGetGem(ptGemItemStats->gemoffset);
				ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
				ITEMSPackTransform(ptItemStats->Transform, ptGemMods->transform, pbTransform);
				if (fInventory)
					return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptGemMods->transform);
				return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptGemMods->transform);
			}
		}
	}
	dwAffix = (DWORD)ITEMSDataGetAutoAffix(hItem);
	if (dwAffix != (DWORD)-1)
	{
		ptMagicMods = ItemTblsGetMagicAffix(dwAffix);
		if (ptMagicMods && ptMagicMods->transformcolor != 255)
		{
			ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
			ITEMSPackTransform(ptItemStats->Transform, ptMagicMods->transformcolor, pbTransform);
			if (fInventory)
				return D2CMPPalShiftGetTransform(ptItemStats->InvTrans, ptMagicMods->transformcolor);
			return D2CMPPalShiftGetTransform(ptItemStats->Transform, ptMagicMods->transformcolor);
		}
	}
	return NULL;
}

static BOOL ITEMSTestSetOrMagic(DWORD dwQuality)
{
	return dwQuality == 5 || dwQuality == 4;
}

static BOOL ITEMSTestRareOrUnique(DWORD dwQuality)
{
	return dwQuality == 6 || dwQuality == 7;
}

static BOOL ITEMSTestHasSocketed(HUNIT hItem)
{
	PTINVLISTNODE ptNode;
	DWORD dwInventory;

	dwInventory = hItem->ptInventory;
	for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)dwInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		if (INVENTORYNodeGetKeyA(ptNode))
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSTestModifiable(HUNIT hItem)
{
	DWORD dwClass;
	DWORD dwQuality;
	PTITEMSTXT ptItemStats;

	if (ITEMSGetType(hItem) == 4)
		return FALSE;
#line 5067
	if (ITEMSDataTestFlags(hItem, 4096))
		return FALSE;
	dwClass = hItem->dwClassId;
	if (!ITEMSTestTypeBitfieldFirstBit(dwClass))
		return FALSE;
	if (!(hItem->dwFlags & 33554432) && ITEMSGetTypeThrowable(hItem))
		return FALSE;
	ptItemStats = ItemTblsGetItemStats(dwClass);
	if (ptItemStats->quest && ITEMSGetTypeCode(hItem) != 543647084)
		return FALSE;
	if (ITEMSTestHasSocketed(hItem))
		return FALSE;
#line 5096
	if (ITEMSDataTestFlags(hItem, 2048))
		return FALSE;
	dwQuality = ITEMSDataGetModType(hItem);
	if (ITEMSTestSetOrMagic(dwQuality) || ITEMSTestRareOrUnique(dwQuality))
		return FALSE;
	return TRUE;
}

static BOOL ITEMSGetTypeCompactSave(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;

	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 5119
	D2ASSERT(ptItemStats);
	return ptItemStats->compactsave;
}

BOOL __stdcall ITEMSTestNameable(HUNIT hItem)
{
	if (ITEMSGetType(hItem) == 4)
		return FALSE;
#line 5131
	if (ITEMSDataTestFlags(hItem, 4096))
		return FALSE;
	if (ITEMSGetType(hItem) == 7)
		return FALSE;
	if (ITEMSGetType(hItem) == 5)
		return FALSE;
	if (ITEMSGetType(hItem) == 6)
		return FALSE;
#line 5142
	if (ITEMSDataTestFlags(hItem, 256))
		return FALSE;
	if (ITEMSDataGetFlags(hItem) & 16777216)
		return FALSE;
	if (!ITEMSGetTypeCompactSave(hItem))
		return (ItemTblsGetItemStats(hItem->dwClassId))->Nameable != 0;
	return FALSE;
}

BOOL __stdcall ITEMSTestSocketable(HUNIT hItem)
{
	PTITEMSTXT ptItemStats;
	DWORD dwClass;

	if (ITEMSGetType(hItem) == 4)
		return FALSE;
#line 5172
	if (ITEMSDataTestFlags(hItem, 4096))
		return FALSE;
	dwClass = hItem->dwClassId;
	ptItemStats = ItemTblsGetItemStats(dwClass);
	if (ptItemStats->quest && ITEMSGetTypeCode(hItem) != 543647084)
		return FALSE;
#line 5188
	if (ITEMSDataTestFlags(hItem, 256))
		return FALSE;
	if (ITEMSTestHasSocketed(hItem))
		return FALSE;
#line 5194
	if (ITEMSDataTestFlags(hItem, 2048))
		return FALSE;
	if (ITEMSGetTypeGemSockets(hItem))
		return ITEMSCurGemSockets(hItem) == 0;
	return FALSE;
}

DWORD __stdcall ITEMSGetAllRepairCosts(void *pGame, HUNIT hUnit, int nVendor, int nDifficulty, DWORD dwQuestArg, void (__fastcall *pfnRepair)(void *pGame, HUNIT hItem, HUNIT hUnit))
{
	DWORD dwTotal;
	DWORD ptInventory;
	PTINVLISTNODE ptNode;
	PTINVLISTNODE ptNext;
	HUNIT hItem;
	int nCategory;
	int nMaxDurability;
	int nDurability;
	int nMaxStack;
	BOOL fRepair;
	BOOL fFull;

	dwTotal = 0;
	ptInventory = hUnit->ptInventory;
	ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)ptInventory);
	while (ptNode != NULL)
	{
		ptNext = INVENTORYNodeGetNext(ptNode);
		nCategory = INVENTORYNodeGetCategory(ptNode);
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if ((nCategory == 3 || nCategory == 4) && INVENTORYFindSlotIndex((PTINVENTORY)ptInventory, hItem))
		{
			fRepair = FALSE;
			if (ITEMSTestRepairable(hItem) && ITEMSTestTypeHasDurability(hItem))
			{
				nMaxDurability = StatsUnitCalcMaxDurability(hItem);
				nDurability = StatsUnitGetValue(hItem, 72);
				if (nMaxDurability && nDurability != nMaxDurability)
					fRepair = TRUE;
			}
			if (ITEMSTestRepairQuantity(hItem))
			{
				nMaxStack = ITEMSGetTypeMaxStack(hItem);
				if (StatsUnitGetValue(hItem, 70) < nMaxStack)
					fRepair = TRUE;
			}
			ITEMSTestHasCharges(hItem, &fFull);
			if (!fFull || fRepair)
			{
				dwTotal += ITEMSCalcPrice(hItem, nDifficulty, dwQuestArg, nVendor, 3, StatsUnitGetValue(hUnit, 12));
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

	if (ITEMSGetTypeStackable(hItem1))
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
				return FALSE;
		}
		dwValue1 = ITEMSDataGetUniqueOrSetRow(hItem1);
		if (dwValue1 != ITEMSDataGetUniqueOrSetRow(hItem2))
			return FALSE;
		if (StatsUnitGetValue(hItem1, 21) != StatsUnitGetValue(hItem2, 21))
			return FALSE;
		if (StatsUnitGetValue(hItem1, 22) != StatsUnitGetValue(hItem2, 22))
			return FALSE;
		if (StatsUnitGetValue(hItem1, 23) != StatsUnitGetValue(hItem2, 23))
			return FALSE;
		if (StatsUnitGetValue(hItem1, 24) == StatsUnitGetValue(hItem2, 24))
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
	return FALSE;
}

DWORD __stdcall ITEMSGetSetCompletionRecord(HUNIT hOwner, HUNIT hItem, DWORD fWithItem)
{
	DWORD dwItems;
	DWORD dwSetId;
	PTSETITEMSTXT ptSetMods;
	PTSETITEMINFO ptSetItemInfo;
	PTINVLISTNODE ptNode;
	HUNIT hEquip;
	PTITEMSTXT ptItemStats;
	int i;

	dwItems = 0;
	if (hItem == NULL)
		return 0;
	if (ITEMSDataGetModType(hItem) != 5)
		return 0;
	dwSetId = ITEMSDataGetUniqueOrSetRow(hItem);
	ptSetMods = ItemTblsGetSetItem(dwSetId);
#line 5461
	D2ASSERT(ptSetMods);
	ptSetItemInfo = ptSetMods->items;
#line 5464
	D2ASSERT(ptSetItemInfo);
	if (hOwner->ptInventory != 0)
	{
		for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hOwner->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			if (INVENTORYNodeGetCategory(ptNode) != 3)
				continue;
			hEquip = INVENTORYNodeGetKeyA(ptNode);
			if (hEquip == NULL)
				continue;
			if (!fWithItem && hEquip == hItem)
				continue;
			if (ITEMSDataGetModType(hEquip) != 5)
				continue;
			if (ITEMSDataGetUniqueOrSetRow(hEquip) != dwSetId)
				continue;
			if (ITEMSDataTestFlags(hEquip, 16384))
				continue;
			if (ITEMSDataTestFlags(hEquip, 256))
				continue;
			ptItemStats = ItemTblsGetItemStats(hEquip->dwClassId);
#line 5485
			D2ASSERT(ptItemStats);
			for (i = 0; i < 6; i++)
			{
				if (ptItemStats->code == ptSetItemInfo[i].item)
					dwItems |= 1 << i;
			}
		}
	}
	return dwItems;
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
#line 5513
	D2ASSERT(ptSetMods);
	ptSetItemInfo = ptSetMods->items;
#line 5516
	D2ASSERT(ptSetItemInfo);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 5519
	D2ASSERT(ptItemStats);
	for (i = 0; i < 6; i++)
	{
		if (ptItemStats->code == ptSetItemInfo[i].item)
			return &ptSetItemInfo[i];
	}
	return NULL;
}

BOOL __stdcall ITEMSTestEffectsActive(HUNIT hItem)
{
#line 5542
	if (hItem != NULL && !ITEMSDataTestFlags(hItem, 256)
		&& !ITEMSDataTestFlags(hItem, 16384))
		return TRUE;
	return FALSE;
}

BOOL __stdcall ITEMSTestCharmActive(HUNIT hItem, HUNIT hUnit)
{
	if (!ITEMSTestEffectsActive(hItem))
		return FALSE;
	if (!ITEMSIsA(hItem, 13))
		return FALSE;
	if (ITEMSDataGetPage(hItem) != 0)
		return FALSE;
	return ITEMSTestFitsInventorySpace(hItem, hUnit, FALSE, NULL, NULL, NULL) != 0;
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
#line 5586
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
		case 6:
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
		case 5:
			dwResult = dwValue * 2;
			break;
		case 0:
		case 3:
		case 6:
			dwResult = dwValue + ((int)dwValue >> 1);
			break;
		}
	}
	return dwResult;
}

WORD __stdcall ITEMSDataGetVersion(HUNIT hItem)
{
	PTITEMDATA ptItemData;

#line 5670
	D2ASSERT(hItem);
#line 5671
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 5673
	D2ASSERT(ptItemData);
	return ptItemData->wVersion;
}

void __stdcall ITEMSDataSetVersion(HUNIT hItem, WORD wVersion)
{
	PTITEMDATA ptItemData;

#line 5681
	D2ASSERT(hItem);
#line 5682
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptItemData = (PTITEMDATA)hItem->uTypeData;
#line 5684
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

#line 5695
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
#line 5696
	D2ASSERT(ITEMSIsA(hItem, ITEMTYPE_WEAPON_TYPE));
#line 5697
	D2ASSERT(hControlUnit);
	nLength = 0;
	nAnimSpeed = 0;
	nFirstFrame = 0;
	dwWClass = ITEMSGetTypeWClass(hItem);
	COMPOSITGetCofName(hControlUnit, hControlUnit->dwClassId, 7, hControlUnit->eType, hControlUnit->ptInventory, szCof, &dwWClass, 0, 0);
	if (!AnimTblsGetAnimInfo(szCof, &nLength, &nAnimSpeed, &nFirstFrame))
		return 45;
#line 5722
	D2ASSERT(nLength);
	nSpeed = 100;
	nSpeed += StatsGetTotalValue(hItem, 92);
	nSpeed += StatsGetTotalValue(hItem, 93);
	nSpeed += StatsGetTotalValue(hItem, 94);
	nSpeed += StatsUnitGetValue(hItem, 68);
	nAnimSpeed = nSpeed * nAnimSpeed / 100;
	return (nLength << 8) / nAnimSpeed;
}

BOOL __stdcall ITEMSTestHasCharges(HUNIT hItem, BOOL *pfFull)
{
	BOOL fHas;
	int nStat;
	int nValue;
	int nSkill, nLevel, nCharges, nMaxCharges;

	*pfFull = TRUE;
	fHas = FALSE;
	for (nStat = 204; nStat <= 213; nStat++)
	{
		nValue = StatsUnitGetValue(hItem, nStat);
		if (nValue == 0)
			break;
		fHas = TRUE;
		ITEMSUnpackCharges(nValue, &nSkill, &nLevel, &nCharges, &nMaxCharges);
		if (nCharges < nMaxCharges)
		{
			*pfFull = FALSE;
			break;
		}
	}
	return fHas;
}

DWORD __stdcall ITEMSTestEthereal(HUNIT hItem)
{
#line 5783
	return ITEMSDataTestFlags(hItem, 4194304);
}

struct ITEMBRIEF
{
	int nClassId;
	WORD wX;
	WORD wY;
	BYTE bMode;
	DWORD dwFlags;
	BYTE bPage;
	BYTE bCategory;
	int nSocketed;
};
typedef struct ITEMBRIEF ITEMBRIEF;

struct BITBUFFER
{
	BYTE *pbData;
	int nLength;
	int nCurByte;
	int nCurBit;
};
typedef struct BITBUFFER BITBUFFER;

#define ITEMPACK_TAG		19786
#define ITEMPACK_EAR_CODE	544366949


static const int sgcanSetBonusStates[] = { 161, 162, 163, 164, 165 };
extern const DWORD scdwTownScrollCode = 543388532;
extern const DWORD scdwIdScrollCode = 543388521;

BOOL __stdcall ITEMSUnpackBrief(BYTE *pbBuffer, int nSize, BOOL fSave, ITEMBRIEF *ptBrief)
{
	BITBUFFER tBuffer;
	int nSocketed;
	DWORD dwFlags;

	nSocketed = 0;
	BitManipInitBuffer(&tBuffer, pbBuffer, nSize);
	if (fSave && BitManipReadSigned(&tBuffer, 16) != ITEMPACK_TAG)
		return FALSE;
	dwFlags = BitManipReadUnsigned(&tBuffer, 32);
	ptBrief->dwFlags = dwFlags;
	BitManipReadUnsigned(&tBuffer, 10);
	ptBrief->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
	if (ptBrief->bMode != 3 && ptBrief->bMode != 5)
	{
		ptBrief->bCategory = (BYTE)BitManipReadUnsigned(&tBuffer, 4);
		ptBrief->wX = (WORD)BitManipReadUnsigned(&tBuffer, 4);
		ptBrief->wY = (WORD)BitManipReadUnsigned(&tBuffer, 4);
		ptBrief->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 3) - 1;
	}
	else
	{
		ptBrief->wX = (WORD)BitManipReadUnsigned(&tBuffer, 16);
		ptBrief->wY = (WORD)BitManipReadUnsigned(&tBuffer, 16);
	}
	if (dwFlags & 65536)
		ptBrief->nClassId = ItemTblsFindItemIndexByCode(ITEMPACK_EAR_CODE);
	else
		ptBrief->nClassId = ItemTblsFindItemIndexByCode(BitManipReadUnsigned(&tBuffer, 32));
	if (!(dwFlags & 35651584))
		nSocketed = BitManipReadUnsigned(&tBuffer, 3);
	ptBrief->nSocketed = nSocketed;
	return TRUE;
}

static BOOL ITEMSUnpackShort(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, DWORD dwVersion);
static BOOL ITEMSUnpackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief, int *pnSocketed, DWORD dwVersion);

int __stdcall ITEMSUnpackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, int *pnSocketed, DWORD dwVersion)
{
	BITBUFFER tBuffer;
	DWORD dwFlags;
	BOOL fBrief;
	int i;

	fBrief = FALSE;
	BitManipInitBuffer(&tBuffer, pbBuffer, nSize);
	if (fSave && BitManipReadSigned(&tBuffer, 16) != ITEMPACK_TAG)
		return 0;
	dwFlags = BitManipReadUnsigned(&tBuffer, 32);
	if (ITEMSMaskFlags(dwFlags, 33554432))
	{
		fBrief = TRUE;
		ITEMSSetOrClearFlags(&dwFlags, 33554432, FALSE);
	}
	ITEMSDataSetFlags(hItem, 0xFFFFFFFF, FALSE);
	ITEMSDataSetFlags(hItem, dwFlags, TRUE);
	ITEMSDataSetFlags(hItem, 524288, FALSE);
	ITEMSSetLevelId(hItem, 1);
	ITEMSDataSetMagicPrefix(hItem, (DWORD)-1);
	ITEMSDataSetMagicSuffix(hItem, (DWORD)-1);
	for (i = 0; i < 3; i++)
	{
		ITEMSDataSetMagicPrefixAt(hItem, (DWORD)-1, i);
		ITEMSDataSetMagicSuffixAt(hItem, (DWORD)-1, i);
	}
	ITEMSDataSetRarePrefix(hItem, (DWORD)-1);
	ITEMSDataSetRareSuffix(hItem, (DWORD)-1);
	if (dwFlags & 2097152)
	{
		ITEMSUnpackShort(hItem, &tBuffer, fSave, dwVersion);
		if (pnSocketed)
			*pnSocketed = 0;
	}
	else if (!ITEMSUnpackFull(hItem, &tBuffer, fSave, fBrief, pnSocketed, dwVersion))
		return 0;
	return BitManipGetBytesUsed(&tBuffer);
}

static BOOL ITEMSUnpackShort(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, DWORD dwVersion)
{
	DWORD dwMode;
	DWORD dwCode;
	DWORD dwLow, dwHigh;
	char *pszName;

	ITEMSDataSetVersion(hItem, (WORD)BitManipReadUnsigned(ptBuffer, 10));
	dwMode = BitManipReadUnsigned(ptBuffer, 3);
	if (dwMode != 3 && dwMode != 5)
	{
		ITEMSSetCategory(hItem, (BYTE)BitManipReadUnsigned(ptBuffer, 4));
		UnitSetX(hItem, BitManipReadUnsigned(ptBuffer, 4));
		UnitSetY(hItem, BitManipReadUnsigned(ptBuffer, 4));
		ITEMSDataSetPage(hItem, (BYTE)BitManipReadUnsigned(ptBuffer, 3) - 1);
	}
	else
	{
		UnitSetX(hItem, BitManipReadUnsigned(ptBuffer, 16));
		UnitSetY(hItem, BitManipReadUnsigned(ptBuffer, 16));
	}
	UnitSetMode(hItem, dwMode);
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSDataSetUniqueOrSetRow(hItem, BitManipReadUnsigned(ptBuffer, 3));
		ITEMSDataSetEarLevel(hItem, (BYTE)BitManipReadUnsigned(ptBuffer, 7));
		do
			*pszName = (char)BitManipReadUnsigned(ptBuffer, 7);
		while (*pszName++);
	}
	else
	{
		dwCode = BitManipReadUnsigned(ptBuffer, 32);
		hItem->dwClassId = ItemTblsFindItemIndexByCode(dwCode);
		if (ITEMSIsA(hItem, 4))
			StatsUnitSetValue(hItem, 14, BitManipReadUnsigned(ptBuffer, 1) ? BitManipReadUnsigned(ptBuffer, 32) : BitManipReadUnsigned(ptBuffer, 12));
		if (ITEMSIsA(hItem, 22))
		{
			if (dwCode == scdwTownScrollCode)
				ITEMSDataSetMagicSuffixAt(hItem, 0, 0);
			else if (dwCode == scdwIdScrollCode)
				ITEMSDataSetMagicSuffixAt(hItem, 1, 0);
		}
	}
	if (fSave && dwVersion > 86 && BitManipReadUnsigned(ptBuffer, 1))
	{
		dwLow = BitManipReadUnsigned(ptBuffer, 32);
		dwHigh = BitManipReadUnsigned(ptBuffer, 32);
		ITEMSDataSetRealmData(hItem, dwLow, dwHigh);
	}
	hItem->dwInitSeed = 0;
	SeedSet((struct D2SEED *)&hItem->tSeed, 0);
	ITEMSSetLevelId(hItem, 1);
	ITEMSDataSetModType(hItem, 2);
	return TRUE;
}

static BOOL ITEMSUnpackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief, int *pnSocketed, DWORD dwVersion)
{
	PTITEMSTATCOSTTXT ptStatCost;
	PTITEMSTXT ptItemStats;
	PTSTATLIST ptList;
	DWORD dwMode;
	DWORD dwLow, dwHigh;
	DWORD dwLists;
	DWORD dwState, dwFlag;
	char *pszName;
	int nSocketed;
	int nLists;
	int nValue;
	int nBits;
	int nStat;
	int i;
	MAGICITEMMODSDATATBLDESC *ptAffixTbl;
	int nPrefixFirst;
	int nAutoFirst;
	int nAffix;

	ITEMSDataSetVersion(hItem, (WORD)BitManipReadUnsigned(ptBuffer, 10));
	dwMode = BitManipReadUnsigned(ptBuffer, 3);
	if (dwMode != 3 && dwMode != 5)
	{
		ITEMSSetCategory(hItem, (BYTE)BitManipReadUnsigned(ptBuffer, 4));
		UnitSetX(hItem, BitManipReadUnsigned(ptBuffer, 4));
		UnitSetY(hItem, BitManipReadUnsigned(ptBuffer, 4));
		ITEMSDataSetPage(hItem, (BYTE)BitManipReadUnsigned(ptBuffer, 3) - 1);
	}
	else
	{
		UnitSetX(hItem, BitManipReadUnsigned(ptBuffer, 16));
		UnitSetY(hItem, BitManipReadUnsigned(ptBuffer, 16));
	}
	UnitSetMode(hItem, dwMode);
	hItem->dwClassId = ItemTblsFindItemIndexByCode(BitManipReadUnsigned(ptBuffer, 32));
	if (fBrief)
	{
		ITEMSSetLevelId(hItem, 1);
		ITEMSDataSetModType(hItem, 1);
		return TRUE;
	}
	nSocketed = BitManipReadUnsigned(ptBuffer, 3);
	if (pnSocketed)
		*pnSocketed = nSocketed;
	if (fSave)
	{
		hItem->dwInitSeed = BitManipReadUnsigned(ptBuffer, 32);
		SeedSet((struct D2SEED *)&hItem->tSeed, hItem->dwInitSeed);
	}
	ITEMSSetLevelId(hItem, BitManipReadUnsigned(ptBuffer, 7));
	ITEMSDataSetModType(hItem, BitManipReadUnsigned(ptBuffer, 4));
	if (BitManipReadUnsigned(ptBuffer, 1))
		ITEMSDataSetGfxIndex(hItem, (BYTE)BitManipReadUnsigned(ptBuffer, 3));
	ptAffixTbl = ItemTblsGetMagicAffixDesc();
	nPrefixFirst = ptAffixTbl->ptPrefixes - ptAffixTbl->ptItemMods;
	nAutoFirst = ptAffixTbl->ptAutoMagic - ptAffixTbl->ptItemMods;
	switch (dwVersion)
	{
	case 72:
	case 73:
	case 80:
	case 81:
	case 82:
		nPrefixFirst -= 661;
		nAutoFirst -= 1262;
		break;
	case 83:
	case 84:
		nPrefixFirst -= 674;
		nAutoFirst -= 1265;
		break;
	case 85:
	case 86:
	case 87:
		nPrefixFirst -= 675;
		nAutoFirst -= 1266;
		break;
	case 88:
		nPrefixFirst -= 729;
		nAutoFirst -= 1440;
		break;
	}
	if (BitManipReadUnsigned(ptBuffer, 1))
	{
		nAffix = BitManipReadUnsigned(ptBuffer, 11);
		if (nAffix >= 0)
			nAffix += nAutoFirst;
		if (dwVersion <= 88)
			nAffix = -1;
		ITEMSDataSetAutoAffix(hItem, nAffix);
	}
	else
		ITEMSDataSetAutoAffix(hItem, (DWORD)-1);
	switch (ITEMSDataGetModType(hItem))
	{
	case 1:
		ITEMSDataSetUniqueOrSetRow(hItem, BitManipReadUnsigned(ptBuffer, 3));
		break;
	case 2:
		switch (ITEMSGetTypeNoCheck(hItem->dwClassId))
		{
		case 13:
			if (fSave || (ITEMSDataGetFlags(hItem) & 16))
			{
				if (BitManipReadUnsigned(ptBuffer, 1))
				{
					nAffix = BitManipReadUnsigned(ptBuffer, 11);
					if (nAffix >= 0)
						nAffix += nPrefixFirst;
					ITEMSDataSetMagicPrefixAt(hItem, nAffix, 0);
				}
				else
					ITEMSDataSetMagicSuffixAt(hItem, BitManipReadUnsigned(ptBuffer, 11), 0);
			}
			break;
		case 40:
			ITEMSDataSetUniqueOrSetRow(hItem, BitManipReadUnsigned(ptBuffer, 10));
			break;
		case 18:
		case 22:
			ITEMSDataSetMagicSuffixAt(hItem, BitManipReadUnsigned(ptBuffer, 5), 0);
			break;
		}
		break;
	case 3:
		ITEMSDataSetUniqueOrSetRow(hItem, BitManipReadUnsigned(ptBuffer, 3));
		break;
	case 6:
	case 8:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			ITEMSDataSetRarePrefix(hItem, BitManipReadUnsigned(ptBuffer, 8) - 1);
			ITEMSDataSetRareSuffix(hItem, BitManipReadUnsigned(ptBuffer, 8) - 1);
		}
		for (i = 0; i < 3; i++)
		{
			if (BitManipReadUnsigned(ptBuffer, 1))
			{
				nAffix = BitManipReadUnsigned(ptBuffer, 11);
				if (nAffix >= 0)
					nAffix += nPrefixFirst;
				if (nAffix >= 0)
					ITEMSDataSetMagicPrefixAt(hItem, nAffix, i);
			}
			else
				ITEMSDataSetMagicPrefixAt(hItem, (DWORD)-1, i);
			if (BitManipReadUnsigned(ptBuffer, 1))
				ITEMSDataSetMagicSuffixAt(hItem, BitManipReadUnsigned(ptBuffer, 11), i);
			else
				ITEMSDataSetMagicSuffixAt(hItem, (DWORD)-1, i);
		}
		break;
	case 4:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			nAffix = BitManipReadUnsigned(ptBuffer, 11) - 1;
			if (nAffix >= 0)
				nAffix += nPrefixFirst;
			else
				nAffix = -1;
			ITEMSDataSetMagicPrefixAt(hItem, nAffix, 0);
			ITEMSDataSetMagicSuffixAt(hItem, BitManipReadUnsigned(ptBuffer, 11) - 1, 0);
		}
		break;
	case 5:
	case 7:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			nValue = BitManipReadUnsigned(ptBuffer, 12);
			if (nValue < 0)
				nValue = -1;
			ITEMSDataSetUniqueOrSetRow(hItem, nValue);
		}
		break;
	default:
#line 6129
		ErrorManagerWarn("Invalid mod type.", D2_THIS_FILE, __LINE__);
		break;
	}
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSDataSetUniqueOrSetRow(hItem, BitManipReadUnsigned(ptBuffer, 3));
		ITEMSDataSetEarLevel(hItem, (BYTE)BitManipReadUnsigned(ptBuffer, 7));
		do
			*pszName = (char)BitManipReadUnsigned(ptBuffer, 7);
		while (*pszName++);
	}
	else if (ITEMSDataGetFlags(hItem) & 16777216)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		do
			*pszName = (char)BitManipReadUnsigned(ptBuffer, 7);
		while (*pszName++);
	}
	if (fSave && dwVersion > 86 && BitManipReadUnsigned(ptBuffer, 1))
	{
		dwLow = BitManipReadUnsigned(ptBuffer, 32);
		dwHigh = BitManipReadUnsigned(ptBuffer, 32);
		ITEMSDataSetRealmData(hItem, dwLow, dwHigh);
	}
	if (ITEMSIsA(hItem, 50))
	{
		ptStatCost = ItemTblsGetItemStatCost(31);
		nBits = ptStatCost->save_bits;
		nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
		StatsUnitSetValue(hItem, 31, nValue);
		ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 6186
		D2ASSERT(ptItemStats);
		StatsUnitSetValue(hItem, 20, ptItemStats->block);
		StatsUnitSetValue(hItem, 67, -ptItemStats->speed);
		ptStatCost = ItemTblsGetItemStatCost(73);
		nBits = ptStatCost->save_bits;
		nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
		StatsUnitSetValue(hItem, 73, nValue);
		if (nValue)
		{
			ptStatCost = ItemTblsGetItemStatCost(72);
			nBits = ptStatCost->save_bits;
			nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
			StatsUnitSetValue(hItem, 72, nValue);
		}
	}
	else if (ITEMSIsA(hItem, 45))
	{
		ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 6210
		D2ASSERT(ptItemStats);
		StatsUnitSetValue(hItem, 68, -ptItemStats->speed);
		if (ITEMSDataGetModType(hItem) == 1)
		{
			if (ptItemStats->maxdam)
				StatsUnitSetValue(hItem, 22, ptItemStats->maxdam * 3 / 4);
			if (ptItemStats->mindam)
				StatsUnitSetValue(hItem, 21, ptItemStats->mindam * 3 / 4);
			if (ptItemStats->bTwoHandMaxDam)
				StatsUnitSetValue(hItem, 24, ptItemStats->bTwoHandMaxDam * 3 / 4);
			if (ptItemStats->bTwoHandMinDam)
				StatsUnitSetValue(hItem, 23, ptItemStats->bTwoHandMinDam * 3 / 4);
			if (ptItemStats->maxmisdam)
			{
				StatsUnitSetValue(hItem, 159, ptItemStats->minmisdam * 3 / 4);
				StatsUnitSetValue(hItem, 160, ptItemStats->maxmisdam * 3 / 4);
			}
		}
		else
		{
			StatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
			StatsUnitSetValue(hItem, 21, ptItemStats->mindam);
			StatsUnitSetValue(hItem, 24, ptItemStats->bTwoHandMaxDam);
			StatsUnitSetValue(hItem, 23, ptItemStats->bTwoHandMinDam);
			if (ptItemStats->maxmisdam)
			{
				StatsUnitSetValue(hItem, 159, ptItemStats->minmisdam);
				StatsUnitSetValue(hItem, 160, ptItemStats->maxmisdam);
			}
		}
		ptStatCost = ItemTblsGetItemStatCost(73);
		nBits = ptStatCost->save_bits;
		nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
		StatsUnitSetValue(hItem, 73, nValue);
		if (nValue)
		{
			ptStatCost = ItemTblsGetItemStatCost(72);
			nBits = ptStatCost->save_bits;
			nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
			StatsUnitSetValue(hItem, 72, nValue);
		}
	}
	else if (ITEMSIsA(hItem, 4))
		StatsUnitSetValue(hItem, 14, BitManipReadUnsigned(ptBuffer, 1) ? BitManipReadUnsigned(ptBuffer, 32) : BitManipReadUnsigned(ptBuffer, 12));
	if (ITEMSGetTypeStackable(hItem))
		StatsUnitSetValue(hItem, 70, dwVersion <= 80 ? BitManipReadUnsigned(ptBuffer, 8) : BitManipReadUnsigned(ptBuffer, 9));
	if (ITEMSDataGetFlags(hItem) & 2048)
	{
		nBits = ItemTblsGetItemStatCost(194)->save_bits;
		ITEMSSetGemSockets(hItem, BitManipReadUnsigned(ptBuffer, nBits));
	}
	if (fSave || (ITEMSDataGetFlags(hItem) & 16))
	{
		nLists = 0;
		dwLists = 0;
		if (dwVersion > 84 && ITEMSDataGetModType(hItem) == 5)
		{
			nLists = 5;
			dwLists = BitManipReadUnsigned(ptBuffer, 5);
		}
		for (i = -1; i < nLists; i++)
		{
			ptList = NULL;
			if (i >= 0 && !(dwLists & (1 << i)))
				continue;
			while (TRUE)
			{
				nStat = BitManipReadUnsigned(ptBuffer, 9);
				if (nStat == 511 || nStat >= ITEMPACK_STATS)
					break;
				if (ptList == NULL)
				{
					if (i < 0)
					{
						dwState = 0;
						dwFlag = 64;
					}
					else
					{
						dwState = sgcanSetBonusStates[i];
						dwFlag = 8256;
					}
					ptList = StatsGetListWithStateOrFlag(hItem, dwState, dwFlag);
					if (ptList == NULL)
					{
						ptList = StatsAllocList(hItem->dwMemPool, dwFlag, 0, 4, hItem->dwId);
						StatsUnitLinkList(hItem, ptList);
						StatsSetListState(ptList, dwState);
					}
				}
				ptStatCost = ItemTblsGetItemStatCost(nStat);
				if (ptStatCost == NULL)
					break;
				switch (nStat)
				{
				case 3:
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, nStat, nValue);
					if (dwVersion <= 85)
					{
						ptStatCost = ItemTblsGetItemStatCost(7);
						nBits = ptStatCost->save_bits;
						nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
						StatsListSetValueB(ptList, 7, nValue << 8);
					}
					break;
				case 1:
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, nStat, nValue);
					if (dwVersion <= 85)
					{
						ptStatCost = ItemTblsGetItemStatCost(9);
						nBits = ptStatCost->save_bits;
						nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
						StatsListSetValueB(ptList, 9, nValue);
					}
					break;
				case 17:
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, nStat, nValue);
					ptStatCost = ItemTblsGetItemStatCost(18);
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, 18, nValue);
					break;
				case 48:
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 6;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, nStat, nValue);
					ptStatCost = ItemTblsGetItemStatCost(49);
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 7;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, 49, nValue);
					break;
				case 50:
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, nStat, nValue);
					ptStatCost = ItemTblsGetItemStatCost(51);
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 7;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, 51, nValue);
					break;
				case 52:
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, nStat, nValue);
					ptStatCost = ItemTblsGetItemStatCost(53);
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, 53, nValue);
					break;
				case 54:
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, nStat, nValue);
					ptStatCost = ItemTblsGetItemStatCost(55);
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 7;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, 55, nValue);
					ptStatCost = ItemTblsGetItemStatCost(56);
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, 56, nValue);
					break;
				case 57:
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 7;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, nStat, nValue);
					ptStatCost = ItemTblsGetItemStatCost(58);
					nBits = ptStatCost->save_bits;
					if (dwVersion <= 81)
						nBits = 8;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, 58, nValue);
					ptStatCost = ItemTblsGetItemStatCost(59);
					nBits = ptStatCost->save_bits;
					nValue = BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add;
					StatsListSetValueB(ptList, 59, nValue);
					break;
				default:
					nBits = ptStatCost->save_bits;
					switch (nStat)
					{
					case 204:
					case 205:
					case 206:
					case 207:
					case 208:
					case 209:
					case 210:
					case 211:
					case 212:
					case 213:
						if (dwVersion <= 73)
							nBits = 29;
						break;
					case 93:
					case 96:
					case 99:
					case 102:
					case 105:
						if (dwVersion <= 87)
							nBits = 6;
						break;
					case 92:
					case 94:
						nStat = 93;
						break;
					case 95:
					case 97:
						nStat = 96;
						break;
					case 98:
					case 100:
						nStat = 99;
						break;
					case 101:
					case 103:
						nStat = 102;
						break;
					case 104:
					case 106:
						nStat = 105;
						break;
					}
					nValue = (BitManipReadUnsigned(ptBuffer, nBits) - ptStatCost->save_add) << ptStatCost->valshift;
					StatsListSetValueB(ptList, nStat, nValue);
					break;
				}
			}
		}
	}
	return TRUE;
}

static int ITEMSPackItemBits(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fSocketed, BOOL fBrief);

int __stdcall ITEMSPackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, BOOL fSocketed, BOOL fBrief)
{
	BITBUFFER tBuffer;

	BitManipInitBuffer(&tBuffer, pbBuffer, nSize);
	ITEMSPackItemBits(hItem, &tBuffer, fSave, fSocketed, fBrief);
	return BitManipGetBytesUsed(&tBuffer);
}

static void ITEMSWriteBits(BITBUFFER *ptBuffer, int nValue, int nBits);

static int ITEMSClamp(int nValue, int nMin, int nMax)
{
	return ITEMSMin(ITEMSMax(nValue, nMin), nMax);
}

static void ITEMSPackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief);

static void ITEMSPackShort(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave)
{
	DWORD dwLow, dwHigh;
	DWORD dwCode;
	char *pszName;
	int nGold;

	ITEMSWriteBits(ptBuffer, ITEMSDataGetVersion(hItem), 10);
	ITEMSWriteBits(ptBuffer, hItem->dwMode, 3);
	if (hItem->dwMode != 3 && hItem->dwMode != 5)
	{
		ITEMSWriteBits(ptBuffer, ITEMSGetCategory(hItem), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(UnitGetX(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(UnitGetY(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, (char)(ITEMSDataGetPage(hItem) + 1), 3);
	}
	else
	{
		ITEMSWriteBits(ptBuffer, UnitGetX(hItem), 16);
		ITEMSWriteBits(ptBuffer, UnitGetY(hItem), 16);
	}
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSWriteBits(ptBuffer, ITEMSDataGetUniqueOrSetRow(hItem), 3);
		ITEMSWriteBits(ptBuffer, ITEMSDataGetEarLevel(hItem), 7);
		do
			ITEMSWriteBits(ptBuffer, *pszName, 7);
		while (*pszName++);
	}
	else
	{
		dwCode = ITEMSGetTypeCode(hItem);
		ITEMSWriteBits(ptBuffer, dwCode, 32);
		if (ITEMSIsA(hItem, 4))
		{
			nGold = StatsUnitGetValue(hItem, 14);
			ITEMSWriteBits(ptBuffer, nGold >= 4096, 1);
			ITEMSWriteBits(ptBuffer, nGold, nGold >= 4096 ? 32 : 12);
		}
	}
	if (fSave)
	{
		dwLow = 0;
		dwHigh = 0;
		ITEMSDataGetRealmData(hItem, &dwLow, &dwHigh);
		if (dwHigh)
		{
			ITEMSWriteBits(ptBuffer, 1, 1);
			ITEMSWriteBits(ptBuffer, dwLow, 32);
			ITEMSWriteBits(ptBuffer, dwHigh, 32);
		}
		else
			ITEMSWriteBits(ptBuffer, 0, 1);
	}
}

static int ITEMSPackItemBits(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fSocketed, BOOL fBrief)
{
	DWORD dwFlags;
	PTINVLISTNODE ptNode;
	HUNIT hSocketed;

	BitManipGetBytesUsed(ptBuffer);
	dwFlags = ITEMSDataGetFlags(hItem);
	dwFlags &= ~524288;
	dwFlags |= 8388608;
	if (ITEMSGetTypeCompactSave(hItem))
		ITEMSSetOrClearFlags(&dwFlags, 2097152, TRUE);
	if (fBrief)
		ITEMSSetOrClearFlags(&dwFlags, 33554432, TRUE);
	if (fSave)
		BitManipWrite(ptBuffer, ITEMPACK_TAG, 16);
	else if (!(dwFlags & 16))
		dwFlags &= ~2048;
	BitManipWrite(ptBuffer, dwFlags, 32);
	if (dwFlags & 2097152)
		ITEMSPackShort(hItem, ptBuffer, fSave);
	else
		ITEMSPackFull(hItem, ptBuffer, fSave, fBrief);
	if (!fBrief && fSocketed && hItem->ptInventory)
	{
		for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hItem->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
		{
			hSocketed = INVENTORYNodeGetKeyA(ptNode);
			BitBufferByteAlign(ptBuffer);
			ITEMSPackItemBits(hSocketed, ptBuffer, fSave, fSocketed, FALSE);
		}
	}
	return BitManipGetBytesUsed(ptBuffer);
}

static void ITEMSWriteBits(BITBUFFER *ptBuffer, int nValue, int nBits)
{
	int nMax;

	if (nBits != 32)
	{
		nMax = (1 << nBits) - 1;
		nValue = ITEMSClamp(nValue, 0, nMax);
	}
	BitManipWrite(ptBuffer, nValue, nBits);
}

static int ITEMSCountSocketed(HUNIT hItem)
{
	PTINVLISTNODE ptNode;
	int nSocketed;

	nSocketed = 0;
	if (ITEMSGetTypeHasInv(hItem) && hItem->ptInventory)
	{
		for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hItem->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
			nSocketed++;
	}
	return nSocketed;
}

static void ITEMSPackFull(HUNIT hItem, BITBUFFER *ptBuffer, BOOL fSave, BOOL fBrief)
{
	int anDone[ITEMPACK_STATS];
	int anStats[ITEMPACK_STATS];
	int anValues[ITEMPACK_STATS];
	PTITEMSTATCOSTTXT ptStatCost;
	PTSTATLIST ptList;
	DWORD dwLists;
	char *pszName;
	int nPrefix, nSuffix;
	int nLists;
	int nStats;
	int nStat;
	int nValue;
	int nGold;
	int nRow;
	int i, j;
	MAGICITEMMODSDATATBLDESC *ptAffixTbl;
	int nPrefixFirst;
	int nAutoFirst;
	int nAffix;

	ITEMSWriteBits(ptBuffer, ITEMSDataGetVersion(hItem), 10);
	ITEMSWriteBits(ptBuffer, hItem->dwMode, 3);
	if (hItem->dwMode != 3 && hItem->dwMode != 5)
	{
		ITEMSWriteBits(ptBuffer, ITEMSGetCategory(hItem), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(UnitGetX(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, ITEMSClamp(UnitGetY(hItem), 0, 15), 4);
		ITEMSWriteBits(ptBuffer, (char)(ITEMSDataGetPage(hItem) + 1), 3);
	}
	else
	{
		ITEMSWriteBits(ptBuffer, UnitGetX(hItem), 16);
		ITEMSWriteBits(ptBuffer, UnitGetY(hItem), 16);
	}
	if (fBrief)
	{
		BitManipWrite(ptBuffer, ITEMSGetNormalCode(hItem), 32);
		return;
	}
	BitManipWrite(ptBuffer, ITEMSGetTypeCode(hItem), 32);
	ITEMSWriteBits(ptBuffer, ITEMSCountSocketed(hItem), 3);
	if (fSave)
		BitManipWrite(ptBuffer, hItem->dwInitSeed, 32);
	ITEMSWriteBits(ptBuffer, ITEMSMin(ITEMSGetLevelId(hItem), 99), 7);
	ITEMSWriteBits(ptBuffer, ITEMSDataGetModType(hItem), 4);
	ITEMSWriteBits(ptBuffer, ITEMSGetVarInvGfx(hItem) != 0, 1);
	if (ITEMSGetVarInvGfx(hItem))
		ITEMSWriteBits(ptBuffer, ITEMSDataGetGfxIndex(hItem), 3);
	ptAffixTbl = ItemTblsGetMagicAffixDesc();
	nPrefixFirst = ptAffixTbl->ptPrefixes - ptAffixTbl->ptItemMods;
	nAutoFirst = ptAffixTbl->ptAutoMagic - ptAffixTbl->ptItemMods;
	nAffix = (int)ITEMSDataGetAutoAffix(hItem);
	if (nAffix >= 0)
	{
		if (nAffix < nAutoFirst)
			nAffix = -1;
		else
			nAffix -= nAutoFirst;
	}
	ITEMSWriteBits(ptBuffer, nAffix >= 0, 1);
	if (nAffix >= 0)
		ITEMSWriteBits(ptBuffer, nAffix, 11);
	switch (ITEMSDataGetModType(hItem))
	{
	case 1:
		ITEMSWriteBits(ptBuffer, ITEMSDataGetUniqueOrSetRow(hItem), 3);
		break;
	case 2:
		switch (ITEMSGetType(hItem))
		{
		case 13:
			if (fSave || (ITEMSDataGetFlags(hItem) & 16))
			{
				nAffix = (int)ITEMSDataGetMagicPrefixAt(hItem, 0);
				if (nAffix >= 0)
				{
					if (nAffix < nPrefixFirst)
						nAffix = -1;
					else
						nAffix -= nPrefixFirst;
				}
				ITEMSWriteBits(ptBuffer, nAffix >= 0, 1);
				if (nAffix >= 0)
					ITEMSWriteBits(ptBuffer, nAffix, 11);
				else
					ITEMSWriteBits(ptBuffer, ITEMSDataGetMagicSuffixAt(hItem, 0), 11);
			}
			break;
		case 40:
			ITEMSWriteBits(ptBuffer, ITEMSDataGetUniqueOrSetRow(hItem), 10);
			break;
		case 18:
		case 22:
			ITEMSWriteBits(ptBuffer, ITEMSDataGetMagicSuffixAt(hItem, 0), 5);
			break;
		}
		break;
	case 3:
		ITEMSWriteBits(ptBuffer, ITEMSDataGetUniqueOrSetRow(hItem), 3);
		break;
	case 6:
	case 8:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			ITEMSWriteBits(ptBuffer, ITEMSDataGetRarePrefix(hItem) + 1, 8);
			ITEMSWriteBits(ptBuffer, ITEMSDataGetRareSuffix(hItem) + 1, 8);
		}
		for (i = 0; i < 3; i++)
		{
			nAffix = (int)ITEMSDataGetMagicPrefixAt(hItem, i);
			if (nAffix >= 0)
			{
				if (nAffix < nPrefixFirst)
					nAffix = -1;
				else
					nAffix -= nPrefixFirst;
			}
			if (nAffix >= 0)
			{
				ITEMSWriteBits(ptBuffer, 1, 1);
				ITEMSWriteBits(ptBuffer, nAffix, 11);
			}
			else
				ITEMSWriteBits(ptBuffer, 0, 1);
			if ((int)ITEMSDataGetMagicSuffixAt(hItem, i) >= 0)
			{
				ITEMSWriteBits(ptBuffer, 1, 1);
				ITEMSWriteBits(ptBuffer, ITEMSDataGetMagicSuffixAt(hItem, i), 11);
			}
			else
				ITEMSWriteBits(ptBuffer, 0, 1);
		}
		break;
	case 4:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			nPrefix = (int)ITEMSDataGetMagicPrefixAt(hItem, 0);
			nSuffix = (int)ITEMSDataGetMagicSuffixAt(hItem, 0);
			if (nPrefix >= 0 && nPrefix < nPrefixFirst)
				nPrefix = -1;
			else if (nPrefix > 0)
				nPrefix -= nPrefixFirst;
#line 6884
			D2ASSERT(nPrefix != -1 || nSuffix != -1);
			ITEMSWriteBits(ptBuffer, nPrefix + 1, 11);
			ITEMSWriteBits(ptBuffer, nSuffix + 1, 11);
		}
		break;
	case 5:
	case 7:
		if (fSave || (ITEMSDataGetFlags(hItem) & 16))
		{
			nRow = ITEMSDataGetUniqueOrSetRow(hItem);
			if (nRow < 0)
				nRow = 4095;
			BitManipWrite(ptBuffer, ITEMSClamp(nRow, 0, 4095), 12);
		}
		break;
	default:
#line 6900
		ErrorManagerWarn("Invalid mod type.", D2_THIS_FILE, __LINE__);
		break;
	}
	if (ITEMSDataGetFlags(hItem) & 65536)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		ITEMSWriteBits(ptBuffer, ITEMSDataGetUniqueOrSetRow(hItem), 3);
		ITEMSWriteBits(ptBuffer, ITEMSDataGetEarLevel(hItem), 7);
		do
			ITEMSWriteBits(ptBuffer, *pszName, 7);
		while (*pszName++);
	}
	else if (ITEMSDataGetFlags(hItem) & 16777216)
	{
		pszName = ITEMSGetNameBuffer(hItem);
		do
			ITEMSWriteBits(ptBuffer, *pszName, 7);
		while (*pszName++);
	}
	if (fSave)
	{
		DWORD dwLow, dwHigh;

		dwLow = 0;
		dwHigh = 0;
		ITEMSDataGetRealmData(hItem, &dwLow, &dwHigh);
		if (dwHigh)
		{
			ITEMSWriteBits(ptBuffer, 1, 1);
			ITEMSWriteBits(ptBuffer, dwLow, 32);
			ITEMSWriteBits(ptBuffer, dwHigh, 32);
		}
		else
			ITEMSWriteBits(ptBuffer, 0, 1);
	}
	if (ITEMSIsA(hItem, 50))
	{
		ptStatCost = ItemTblsGetItemStatCost(31);
		ITEMSWriteBits(ptBuffer, StatsUnitGetBaseValue(hItem, 31) + ptStatCost->save_add, ptStatCost->save_bits);
		ptStatCost = ItemTblsGetItemStatCost(73);
		nValue = StatsUnitGetBaseValue(hItem, 73);
		ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
		if (nValue)
		{
			ptStatCost = ItemTblsGetItemStatCost(72);
			ITEMSWriteBits(ptBuffer, StatsUnitGetValue(hItem, 72) + ptStatCost->save_add, ptStatCost->save_bits);
		}
	}
	else if (ITEMSIsA(hItem, 45))
	{
		ptStatCost = ItemTblsGetItemStatCost(73);
		nValue = StatsUnitGetBaseValue(hItem, 73);
		ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
		if (nValue)
		{
			ptStatCost = ItemTblsGetItemStatCost(72);
			ITEMSWriteBits(ptBuffer, StatsUnitGetValue(hItem, 72) + ptStatCost->save_add, ptStatCost->save_bits);
		}
	}
	else if (ITEMSIsA(hItem, 4))
	{
		nGold = StatsUnitGetValue(hItem, 14);
		ITEMSWriteBits(ptBuffer, nGold >= 4096, 1);
		ITEMSWriteBits(ptBuffer, nGold, nGold >= 4096 ? 32 : 12);
	}
	if (ITEMSGetTypeStackable(hItem))
		ITEMSWriteBits(ptBuffer, StatsUnitGetValue(hItem, 70), 9);
	if (ITEMSDataGetFlags(hItem) & 2048)
	{
		ptStatCost = ItemTblsGetItemStatCost(194);
		ITEMSWriteBits(ptBuffer, StatsUnitGetBaseValue(hItem, 194), ptStatCost->save_bits);
	}
	if (fSave || (ITEMSDataGetFlags(hItem) & 16))
	{
		nLists = 0;
		if (ITEMSDataGetModType(hItem) == 5)
		{
			dwLists = 0;
			for (i = 0; i < 5; i++)
			{
				ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[i], 8256);
				if (!ptList)
					ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[i], 64);
				if (ptList)
				{
					dwLists += 1 << i;
					nLists = i + 1;
				}
			}
			ITEMSWriteBits(ptBuffer, dwLists, 5);
		}
		for (i = -1; i < nLists; i++)
		{
			if (i < 0)
				ptList = StatsGetListWithStateAndFlag(hItem, 0, 64);
			else
			{
				ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[i], 8256);
				if (!ptList)
					ptList = StatsGetListWithStateAndFlag(hItem, sgcanSetBonusStates[i], 64);
			}
			if (ptList)
			{
				memset(anDone, 0, sizeof(anDone));
				nStats = StatsListGetEntries(ptList, anStats, anValues, ITEMPACK_STATS);
				for (j = 0; j < nStats; j++)
				{
					nStat = anStats[j];
					ptStatCost = ItemTblsGetItemStatCost(nStat);
					nValue = anValues[j] >> ptStatCost->valshift;
					if (nValue && nValue - anDone[nStat])
					{
						anDone[nStat] = nValue;
						ITEMSWriteBits(ptBuffer, nStat, 9);
						switch (nStat)
						{
						case 17:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
							ptStatCost = ItemTblsGetItemStatCost(18);
							anDone[18] = StatsListGetValueB(ptList, 18);
							ITEMSWriteBits(ptBuffer, anDone[18] + ptStatCost->save_add, ptStatCost->save_bits);
							break;
						case 48:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
							ptStatCost = ItemTblsGetItemStatCost(49);
							anDone[49] = StatsListGetValueB(ptList, 49);
							ITEMSWriteBits(ptBuffer, anDone[49] + ptStatCost->save_add, ptStatCost->save_bits);
							break;
						case 50:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
							ptStatCost = ItemTblsGetItemStatCost(51);
							anDone[51] = StatsListGetValueB(ptList, 51);
							ITEMSWriteBits(ptBuffer, anDone[51] + ptStatCost->save_add, ptStatCost->save_bits);
							break;
						case 52:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
							ptStatCost = ItemTblsGetItemStatCost(53);
							anDone[53] = StatsListGetValueB(ptList, 53);
							ITEMSWriteBits(ptBuffer, anDone[53] + ptStatCost->save_add, ptStatCost->save_bits);
							break;
						case 54:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
							ptStatCost = ItemTblsGetItemStatCost(55);
							anDone[55] = StatsListGetValueB(ptList, 55);
							ITEMSWriteBits(ptBuffer, anDone[55] + ptStatCost->save_add, ptStatCost->save_bits);
							ptStatCost = ItemTblsGetItemStatCost(56);
							anDone[56] = StatsListGetValueB(ptList, 56);
							ITEMSWriteBits(ptBuffer, anDone[56] + ptStatCost->save_add, ptStatCost->save_bits);
							break;
						case 57:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
							ptStatCost = ItemTblsGetItemStatCost(58);
							anDone[58] = StatsListGetValueB(ptList, 58);
							ITEMSWriteBits(ptBuffer, anDone[58] + ptStatCost->save_add, ptStatCost->save_bits);
							ptStatCost = ItemTblsGetItemStatCost(59);
							anDone[59] = StatsListGetValueB(ptList, 59);
							ITEMSWriteBits(ptBuffer, anDone[59] + ptStatCost->save_add, ptStatCost->save_bits);
							break;
						default:
							ITEMSWriteBits(ptBuffer, nValue + ptStatCost->save_add, ptStatCost->save_bits);
							break;
						}
					}
				}
			}
			if (i < 0 || ptList)
				ITEMSWriteBits(ptBuffer, 511, 9);
		}
	}
}

int __stdcall ITEMSGetIndexInSet(HUNIT hItem)
{
	PTSETITEMSTXT ptMods;
	DWORD dwCode;
	int i;

	if (ITEMSDataGetModType(hItem) == 5)
	{
		dwCode = ITEMSGetTypeCode(hItem);
		ptMods = ItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
#line 7247
		D2ASSERT(ptMods);
		for (i = 0; i < ptMods->numitems; i++)
		{
			if (ptMods->items[i].item == dwCode)
				return i;
		}
	}
	return -1;
}
