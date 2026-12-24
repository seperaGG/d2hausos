#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Common\\ITEMS\\ItemMods.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"

typedef int (__fastcall *PFNITEMMOD)(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag);

struct ITEMMODCALL
{
 	PFNITEMMOD	pfnFunction;
 	int			nStatId;
};
typedef struct ITEMMODCALL ITEMMODCALL;

#define MAX_MAGICITEM_PROPERTIES	3
#define MAX_UNIQUEITEM_PROPERTIES	10
#define MAX_SETITEM_PROPERTIES		25
#define MAX_GEMITEM_PROPERTIES		3

int __fastcall ITEMSFindSkillStat(HUNIT hItem, int nSkill);

#define ITEM_SKILL_LEVEL_SHIFT	16

static void __fastcall ITEMSModsScaleValue(int nStatId, int *pnValue)
{
	switch (nStatId)
	{
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
		*pnValue <<= 8;
	case 57:
	case 58:
		return;
	}
}

static int __fastcall ITEMSModsRollSigned(HUNIT hItem, int nMin, int nMax)
{
	BOOL fNegative;
	int nRange;
	DWORD dwSeed;
	int nValue;

	fNegative = FALSE;
	if (nMin < 0)
	{
		if (nMax < 0)
			fNegative = TRUE;
		nMin = -nMin;
	}
	if (nMax < 0)
		nMax = -nMax;
	if (nMin == 0 && nMax == 0)
		return 0;
#line 52
	D2ASSERT(nMin <= nMax);
	nRange = nMax - nMin;
	dwSeed = (DWORD)ITEMSGetItemSeed(hItem);
	nValue = (nRange != 0 ? (int)SeedRand((struct D2SEED *)dwSeed, nRange) : 0) + nMin;
#line 55
	D2ASSERT(nValue <= nMax);
	if (fNegative)
		nValue = -nValue;
	return nValue;
}

static int __fastcall ITEMSModsRollAbs(HUNIT hItem, int nMin, int nMax)
{
	int nRange;
	DWORD dwSeed;
	int nValue;

	if (nMin < 0)
		nMin = -nMin;
	if (nMax < 0)
		nMax = -nMax;
	if (nMin == 0 && nMax == 0)
		return 0;
#line 72
	D2ASSERT(nMin <= nMax);
	nRange = nMax - nMin;
	dwSeed = (DWORD)ITEMSGetItemSeed(hItem);
	nValue = (nRange != 0 ? (int)SeedRand((struct D2SEED *)dwSeed, nRange) : 0) + nMin;
#line 75
	D2ASSERT(nValue <= nMax);
	return nValue;
}

static PTITEMMODTXT __fastcall ITEMSModsGetSetProperty(PTSETITEMSTXT ptMods, DWORD nMod)
{
#line 85
	D2ASSERT(ptMods);
#line 86
	D2ASSERT(nMod < MAX_SETITEM_PROPERTIES && nMod >= 0);
	return &ptMods->propertymod[nMod];
}

static PTITEMMODTXT __fastcall ITEMSModsGetUniqueProperty(PTUNIQUEITEMSTXT ptMods, DWORD nMod)
{
#line 93
	D2ASSERT(ptMods);
#line 94
	D2ASSERT(nMod < MAX_UNIQUEITEM_PROPERTIES && nMod >= 0);
	return &ptMods->itemmod[nMod];
}

static PTITEMMODTXT __fastcall ITEMSModsGetMagicProperty(PTMAGICAFFIXTXT ptMods, DWORD nMod)
{
#line 101
	D2ASSERT(ptMods);
#line 102
	D2ASSERT(nMod < MAX_MAGICITEM_PROPERTIES && nMod >= 0);
	return &ptMods->mod[nMod];
}

static PTITEMMODTXT __fastcall ITEMSModsGetQualityProperty(PTQUALITYITEMSTXT ptMods, DWORD nMod)
{
#line 109
	D2ASSERT(nMod < MAX_UNIQUEITEM_PROPERTIES && nMod >= 0);
	return &ptMods->mod[nMod];
}

static PTITEMMODTXT __fastcall ITEMSModsGetGemProperty(PTGEMSTXT ptMods, DWORD nMod, DWORD nType)
{
	PTITEMMODTXT aptGemProperties[3];
	DWORD nNumGemProperties;

	aptGemProperties[0] = ptMods->weaponmod;
	aptGemProperties[1] = ptMods->helmmod;
	aptGemProperties[2] = ptMods->shieldmod;
	nNumGemProperties = arrsize(aptGemProperties);
#line 122
	D2ASSERT(nType < nNumGemProperties);
#line 123
	D2ASSERT(nMod < MAX_GEMITEM_PROPERTIES && nMod >= 0);
	return &aptGemProperties[nType][nMod];
}

static PTITEMMODTXT __fastcall ITEMSModsGetProperty(int eMods, void *pMods, DWORD nMod, DWORD nType)
{
	switch (eMods)
	{
	case 0:
		return ITEMSModsGetMagicProperty((PTMAGICAFFIXTXT)pMods, nMod);
	case 1:
		return ITEMSModsGetQualityProperty((PTQUALITYITEMSTXT)pMods, nMod);
	case 2:
		return ITEMSModsGetGemProperty((PTGEMSTXT)pMods, nMod, nType);
	case 3:
		return ITEMSModsGetUniqueProperty((PTUNIQUEITEMSTXT)pMods, nMod);
	case 4:
		return ITEMSModsGetSetProperty((PTSETITEMSTXT)pMods, nMod);
	}
#line 150
	D2ASSERT(0);
	return NULL;
}

static PTSTATLIST __fastcall ITEMSModsGetItemStatList(HUNIT hItem, DWORD nState, DWORD nFlag)
{
	PTSTATLIST hStatsList;

	hStatsList = StatsGetListWithStateOrFlag(hItem, nState, nFlag);
	if (hStatsList == NULL)
	{
		hStatsList = StatsAllocList(hItem->dwMemPool, nFlag, 0, 4, hItem->dwId);
		StatsUnitLinkList(hItem, hStatsList);
		StatsSetListState(hStatsList, nState);
	}
	return hStatsList;
}

static void __fastcall ITEMSModsAddSkillStat(HUNIT hItem, int eSkill, int nSkillLevel)
{
	int nStat;
	DWORD dwValue;
	int eSkillPrev;
	PTSTATLIST hStatsList;

#line 188
	D2ASSERT(hItem);
#line 189
	D2ASSERT(nSkillLevel < (1 << ITEM_SKILL_LEVEL_SHIFT));
	nStat = ITEMSFindSkillStat(hItem, eSkill);
	if (nStat == -1)
		return;
	dwValue = StatsGetTotalValue(hItem, nStat);
	if (dwValue != 0)
	{
		eSkillPrev = dwValue & 65535;
#line 202
		D2ASSERT(eSkillPrev == eSkill);
		nSkillLevel += (dwValue & 16711680) >> 16;
	}
	dwValue = (nSkillLevel << ITEM_SKILL_LEVEL_SHIFT) | eSkill;
	hStatsList = ITEMSModsGetItemStatList(hItem, 0, 64);
	StatsListSetValueB(hStatsList, nStat, dwValue);
}

void __stdcall ITEMSDecodeSkillTab(int nValue, int *pePlayer, int *pnTab, int *pnLevel)
{
	int nTab;

#line 224
	D2ASSERT(pePlayer && pnTab && pnLevel);
	nTab = nValue & 65535;
	*pePlayer = nTab / 3;
	*pnTab = nTab % 3;
	*pnLevel = nValue >> 16;
}

static int __fastcall ITEMSModsApplyStat(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, BOOL fAbs, DWORD nState, DWORD nFlag)
{
	PTITEMMODTXT ptProperty;
	int nValue;
	PTITEMSTXT ptItemStats;
	PTSTATLIST hStatsList;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 362
	D2ASSERT(ptProperty);
	if (fAbs)
		nValue = ITEMSModsRollAbs(hItem, ptProperty->min, ptProperty->max);
	else
		nValue = ITEMSModsRollSigned(hItem, ptProperty->min, ptProperty->max);
	if (fAbs || eMods == 1)
	{
		int nItemIndex;
		ptItemStats = ItemTblsFindItemByCode(ITEMSGetTypeCode(hItem), &nItemIndex);
		switch (nStatId)
		{
		case 16:
		case 31:
			StatsUnitSetValue(hItem, 31, ptItemStats->maxac + 1);
			break;
		case 17:
		case 22:
			StatsUnitSetValue(hItem, 22, ptItemStats->maxdam + 1);
			break;
		case 18:
		case 21:
			StatsUnitSetValue(hItem, 21, ptItemStats->mindam + 1);
			break;
		}
	}
	if (nValue == 0)
		return 0;
	ITEMSModsScaleValue(nStatId, &nValue);
	if (hOwner != NULL)
		hStatsList = StatsGetListWithStateOrFlag(hOwner, nState, 4096);
	else
	{
		hStatsList = StatsGetListWithStateOrFlag(hItem, nState, nFlag);
		if (hStatsList == NULL)
		{
			hStatsList = StatsAllocList(hItem->dwMemPool, nFlag, 0, 4, hItem->dwId);
			StatsUnitLinkList(hItem, hStatsList);
			StatsSetListState(hStatsList, nState);
		}
	}
#line 396
	D2ASSERT(hStatsList);
	if (fRemove)
		nValue = -(int)StatsListGetValueA(hStatsList, nStatId);
	StatsListAddValue(hStatsList, nStatId, nValue);
	if (!fAbs)
	{
		switch (nStatId)
		{
		case 1:
			StatsListAddValue(hStatsList, 9, nValue << 9);
			break;
		case 3:
			StatsListAddValue(hStatsList, 7, nValue << 9);
			break;
		}
	}
	return 1;
}

static int __fastcall ITEMSModsApplyStatSigned(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag)
{
	return ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, nStatId, fRemove, FALSE, nState, nFlag);
}

static int __fastcall ITEMSModsApplyStatAbs(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag)
{
	return ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, nStatId, fRemove, TRUE, nState, nFlag);
}

static int __fastcall ITEMSModsApplyResists(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag)
{
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 39, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 41, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 43, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 45, fRemove, FALSE, nState, nFlag);
	return nStatId;
}

static int __fastcall ITEMSModsApplyMaxResists(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag)
{
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 40, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 42, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 44, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 46, fRemove, FALSE, nState, nFlag);
	return nStatId;
}

static int __fastcall ITEMSModsApplyDamagePercents(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag)
{
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 17, fRemove, TRUE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 18, fRemove, TRUE, nState, nFlag);
	return nStatId;
}

static int __fastcall ITEMSModsApplyClassSkillPoints(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag)
{
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 83, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 84, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 85, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 86, fRemove, FALSE, nState, nFlag);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 87, fRemove, FALSE, nState, nFlag);
	return nStatId;
}

static ITEMMODCALL sgtItemModCall[] =
{
	{ ITEMSModsApplyStatSigned, 31 }, { ITEMSModsApplyStatSigned, 32 }, { ITEMSModsApplyStatSigned, 33 },
	{ ITEMSModsApplyStatSigned, 34 }, { ITEMSModsApplyStatSigned, 36 }, { ITEMSModsApplyStatAbs, 16 },
	{ ITEMSModsApplyStatSigned, 35 }, { ITEMSModsApplyStatSigned, 0 }, { ITEMSModsApplyStatSigned, 2 },
	{ ITEMSModsApplyStatSigned, 3 }, { ITEMSModsApplyStatSigned, 1 }, { ITEMSModsApplyStatSigned, 9 },
	{ ITEMSModsApplyStatAbs, 77 }, { ITEMSModsApplyStatSigned, 7 }, { ITEMSModsApplyStatAbs, 76 },
	{ ITEMSModsApplyStatSigned, 19 }, { ITEMSModsApplyStatSigned, 20 }, { ITEMSModsApplyStatSigned, 54 },
	{ ITEMSModsApplyStatSigned, 55 }, { ITEMSModsApplyStatSigned, 56 }, { ITEMSModsApplyStatSigned, 48 },
	{ ITEMSModsApplyStatSigned, 49 }, { ITEMSModsApplyStatSigned, 50 }, { ITEMSModsApplyStatSigned, 51 },
	{ ITEMSModsApplyStatSigned, 57 }, { ITEMSModsApplyStatSigned, 58 }, { ITEMSModsApplyStatSigned, 59 },
	{ ITEMSModsApplyStatSigned, 21 }, { ITEMSModsApplyStatSigned, 22 }, { ITEMSModsApplyDamagePercents, -1 },
	{ ITEMSModsApplyStatAbs, 114 }, { ITEMSModsApplyStatSigned, 39 }, { ITEMSModsApplyStatSigned, 40 },
	{ ITEMSModsApplyStatSigned, 41 }, { ITEMSModsApplyStatSigned, 42 }, { ITEMSModsApplyStatSigned, 43 },
	{ ITEMSModsApplyStatSigned, 44 }, { ITEMSModsApplyStatSigned, 37 }, { ITEMSModsApplyStatSigned, 38 },
	{ ITEMSModsApplyStatSigned, 45 }, { ITEMSModsApplyStatSigned, 46 }, { ITEMSModsApplyResists, -1 },
	{ ITEMSModsApplyMaxResists, -1 }, { ITEMSModsApplyStatSigned, 142 }, { ITEMSModsApplyStatSigned, 143 },
	{ ITEMSModsApplyStatSigned, 144 }, { ITEMSModsApplyStatSigned, 145 }, { ITEMSModsApplyStatSigned, 146 },
	{ ITEMSModsApplyStatSigned, 147 }, { ITEMSModsApplyStatSigned, 148 }, { ITEMSModsApplyStatSigned, 149 },
	{ ITEMSModsApplyStatSigned, 73 }, { ITEMSModsApplyStatAbs, 75 }, { ITEMSModsApplyStatSigned, 74 },
	{ ITEMSModsApplyStatSigned, 78 }, { ITEMSModsApplyStatSigned, 92 }, { ITEMSModsApplyStatSigned, 93 },
	{ ITEMSModsApplyStatSigned, 94 }, { ITEMSModsApplyStatSigned, 79 }, { ITEMSModsApplyStatSigned, 80 },
	{ ITEMSModsApplyStatSigned, 81 }, { ITEMSModsApplyStatAbs, 28 }, { ITEMSModsApplyStatAbs, 27 },
	{ ITEMSModsApplyStatSigned, 11 }, { ITEMSModsApplyStatSigned, 82 }, { ITEMSModsApplyStatSigned, 62 },
	{ ITEMSModsApplyStatSigned, 60 }, { ITEMSModsApplyStatSigned, 83 }, { ITEMSModsApplyStatSigned, 84 },
	{ ITEMSModsApplyStatSigned, 85 }, { ITEMSModsApplyStatSigned, 86 }, { ITEMSModsApplyStatSigned, 87 },
	{ ITEMSModsApplyStatSigned, 88 }, { ITEMSModsApplyStatSigned, 89 }, { ITEMSModsApplyStatSigned, 90 },
	{ ITEMSModsApplyStatSigned, 91 }, { ITEMSModsApplyStatSigned, 95 }, { ITEMSModsApplyStatSigned, 96 },
	{ ITEMSModsApplyStatSigned, 97 }, { ITEMSModsApplyStatSigned, 98 }, { ITEMSModsApplyStatSigned, 99 },
	{ ITEMSModsApplyStatSigned, 100 }, { ITEMSModsApplyStatSigned, 101 }, { ITEMSModsApplyStatSigned, 102 },
	{ ITEMSModsApplyStatSigned, 103 }, { ITEMSModsApplyStatSigned, 104 }, { ITEMSModsApplyStatSigned, 105 },
	{ ITEMSModsApplyStatSigned, 106 }, { ITEMSModsApplyStatSigned, 110 }, { ITEMSModsApplyStatSigned, 111 },
	{ ITEMSModsApplyStatSigned, 112 }, { ITEMSModsApplyStatSigned, 113 }, { ITEMSModsApplyStatSigned, 115 },
	{ ITEMSModsApplyStatSigned, 116 }, { ITEMSModsApplyStatSigned, 117 }, { ITEMSModsApplyStatSigned, 118 },
	{ ITEMSModsApplyStatAbs, 119 }, { ITEMSModsApplyStatSigned, 120 }, { ITEMSModsApplyStatAbs, 121 },
	{ ITEMSModsApplyStatAbs, 122 }, { ITEMSModsApplyStatSigned, 123 }, { ITEMSModsApplyStatSigned, 124 },
	{ ITEMSModsApplyStatSigned, 125 }, { ITEMSModsApplyStatSigned, 126 }, { ITEMSModsApplyClassSkillPoints, 127 },
	{ ITEMSModsApplyStatSigned, 128 }, { ITEMSModsApplyStatSigned, 134 }, { ITEMSModsApplyStatSigned, 135 },
	{ ITEMSModsApplyStatSigned, 136 }, { ITEMSModsApplyStatSigned, 137 }, { ITEMSModsApplyStatSigned, 138 },
	{ ITEMSModsApplyStatSigned, 139 }, { ITEMSModsApplyStatSigned, 140 }, { ITEMSModsApplyStatSigned, 141 },
	{ ITEMSModsApplyStatSigned, 150 }, { ITEMSModsApplyStatSigned, 153 }, { ITEMSModsApplyStatSigned, 154 },
	{ ITEMSModsApplyStatSigned, 155 }, { ITEMSModsApplyStatSigned, 156 }, { ITEMSModsApplyStatSigned, 157 },
	{ ITEMSModsApplyStatSigned, 158 },
};
static int sgnNumItemMods = arrsize(sgtItemModCall);

static void __fastcall ITEMSModsApplyProperty(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, BOOL fRemove, PTITEMMODTXT ptProperty, DWORD nState, DWORD nFlag)
{
#line 868
	D2ASSERT(ptProperty);
	if (ptProperty->nModOffset != -1)
	{
#line 870
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtItemModCall[ptProperty->nModOffset].pfnFunction), "sgtItemModCall[ptProperty->nModOffset].pfnFunction");
#line 871
		D2ASSERT(ptProperty->nModOffset < sgnNumItemMods && ptProperty->nModOffset >= 0);
		sgtItemModCall[ptProperty->nModOffset].pfnFunction(eMods, hOwner, hItem, pMods, nIndex, nType, sgtItemModCall[ptProperty->nModOffset].nStatId, fRemove, nState, nFlag);
	}
}

void __stdcall ITEMSModsApply(int eMods, HUNIT hItem, void *pMods, DWORD nType, BOOL fRemove)
{
	int i;
	int nMods;

#line 881
	D2ASSERT(pMods);
	i = 0;
	switch (eMods)
	{
	case 0:
		nMods = ((PTMAGICAFFIXTXT)pMods)->nummods;
		break;
	case 1:
		nMods = ((PTQUALITYITEMSTXT)pMods)->nummods;
		break;
	case 2:
		nMods = ((PTGEMSTXT)pMods)->bNumProperties;
		break;
	case 3:
		nMods = ((PTUNIQUEITEMSTXT)pMods)->nummods;
		break;
	case 4:
		i = nType * 2;
		nMods = i + 2;
		break;
	default:
#line 961
		D2ASSERT(0);
	}
	for (; i < nMods; i++)
		ITEMSModsApplyProperty(eMods, NULL, hItem, pMods, i, nType, fRemove, ITEMSModsGetProperty(eMods, pMods, i, nType), 0, 64);
}

DWORD __stdcall ITEMSCalculateRuneItemMods(HUNIT hOwner, HUNIT hItem, DWORD dwArg3)
{
	return 0;
}

void __stdcall ITEMSModsApplySetProperties(HUNIT hOwner, HUNIT hItem, PTSETITEMSTXT ptSetMods)
{
	DWORD i;
	DWORD nCount;

	if (ITEMSDataGetModType(hItem) != 5)
		return;
#line 1066
	D2ASSERT(ptSetMods);
	nCount = ptSetMods->numproperties;
	for (i = ptSetMods->numitems * 2; i < nCount; i++)
		ITEMSModsApplyProperty(4, hOwner, hItem, ptSetMods, (int)i, 0, FALSE, ITEMSModsGetSetProperty(ptSetMods, (int)i), 0, 64);
}

int __stdcall ITEMSModsGetStatId(int nOffset)
{
#line 1084
	D2ASSERT(nOffset < sgnNumItemMods);
#line 1085
	D2ASSERT(nOffset != -1);
	return sgtItemModCall[nOffset].nStatId;
}

struct ITEMMODSREC1
{
	BYTE unobserved_0[124];
	BYTE ab[12];
};
typedef struct ITEMMODSREC1 ITEMMODSREC1, *PTITEMMODSREC1;

struct ITEMMODSREC2
{
	BYTE ab[16];
};
typedef struct ITEMMODSREC2 ITEMMODSREC2, *PTITEMMODSREC2;

struct ITEMMODSREC3
{
	BYTE ab[10];
};
typedef struct ITEMMODSREC3 ITEMMODSREC3, *PTITEMMODSREC3;

BOOL __stdcall ITEMSModsTestMagicFits(DWORD dwItem, PTITEMMODSREC1 ptRec)
{
	struct ITEMMODSENTRY atTable[11];
	DWORD dwId;
	DWORD i;

	if (ITEMSDataGetVersion((HUNIT)dwItem) < 100)
	{
		if (ITEMSGetTypeStackable((HUNIT)dwItem))
			return FALSE;
		if (ITEMSGetTypeThrowable((HUNIT)dwItem))
			return FALSE;
	}

	atTable[0].bFlag = ptRec->ab[65 - 64]; atTable[0].dwId = 2;
	atTable[1].bFlag = ptRec->ab[67 - 64]; atTable[1].dwId = 24;
	atTable[2].bFlag = ptRec->ab[68 - 64]; atTable[2].dwId = 25;
	atTable[3].bFlag = ptRec->ab[69 - 64]; atTable[3].dwId = 26;
	atTable[4].bFlag = ptRec->ab[70 - 64]; atTable[4].dwId = 35;
	atTable[5].bFlag = ptRec->ab[70 - 64]; atTable[5].dwId = 27;
	atTable[6].bFlag = ptRec->ab[71 - 64]; atTable[6].dwId = 15;
	atTable[7].bFlag = ptRec->ab[72 - 64]; atTable[7].dwId = 16;
	atTable[8].bFlag = ptRec->ab[73 - 64]; atTable[8].dwId = 19;
	atTable[9].bFlag = ptRec->ab[74 - 64]; atTable[9].dwId = 10;
	atTable[10].bFlag = ptRec->ab[75 - 64]; atTable[10].dwId = 12;

#line 1146
	dwId = ITEMSGetTypeDebug((HUNIT)dwItem, D2_THIS_FILE, __LINE__);
	if (ptRec->ab[66 - 64] != 0 && ITEMSIsA((HUNIT)dwItem, 45) && dwId != 26 && dwId != 27 && dwId != 35 && dwId != 24 && dwId != 25)
		return TRUE;
	if (ptRec->ab[64 - 64] != 0 && ITEMSIsA((HUNIT)dwItem, 50) && dwId != 2 && dwId != 15 && dwId != 16 && dwId != 19)
		return TRUE;
	for (i = 0; i < 11; i++)
		if (dwId == atTable[i].dwId && atTable[i].bFlag != 0)
			return TRUE;
	return FALSE;
}

BOOL __stdcall ITEMSModsTestRareFits(DWORD dwItem, PTITEMMODSREC2 ptRec)
{
	struct ITEMMODSENTRY atTable[20];
	DWORD dwId;
	DWORD i;

	atTable[0].bFlag = ptRec->ab[1]; atTable[0].dwId = 37;
	atTable[1].bFlag = ptRec->ab[2]; atTable[1].dwId = 2;
	atTable[2].bFlag = ptRec->ab[3]; atTable[2].dwId = 32;
	atTable[3].bFlag = ptRec->ab[3]; atTable[3].dwId = 30;
	atTable[4].bFlag = ptRec->ab[4]; atTable[4].dwId = 28;
	atTable[5].bFlag = ptRec->ab[5]; atTable[5].dwId = 29;
	atTable[6].bFlag = ptRec->ab[5]; atTable[6].dwId = 36;
	atTable[7].bFlag = ptRec->ab[5]; atTable[7].dwId = 31;
	atTable[8].bFlag = ptRec->ab[6]; atTable[8].dwId = 34;
	atTable[9].bFlag = ptRec->ab[6]; atTable[9].dwId = 33;
	atTable[10].bFlag = ptRec->ab[7]; atTable[10].dwId = 24;
	atTable[11].bFlag = ptRec->ab[8]; atTable[11].dwId = 25;
	atTable[12].bFlag = ptRec->ab[9]; atTable[12].dwId = 26;
	atTable[13].bFlag = ptRec->ab[10]; atTable[13].dwId = 35;
	atTable[14].bFlag = ptRec->ab[10]; atTable[14].dwId = 27;
	atTable[15].bFlag = ptRec->ab[11]; atTable[15].dwId = 15;
	atTable[16].bFlag = ptRec->ab[12]; atTable[16].dwId = 16;
	atTable[17].bFlag = ptRec->ab[13]; atTable[17].dwId = 19;
	atTable[18].bFlag = ptRec->ab[14]; atTable[18].dwId = 10;
	atTable[19].bFlag = ptRec->ab[15]; atTable[19].dwId = 12;

	if (ITEMSDataGetVersion((HUNIT)dwItem) < 100)
	{
		if (ITEMSGetTypeStackable((HUNIT)dwItem))
			return FALSE;
		if (ITEMSGetTypeThrowable((HUNIT)dwItem))
			return FALSE;
	}
#line 1215
	dwId = ITEMSGetTypeDebug((HUNIT)dwItem, D2_THIS_FILE, __LINE__);
	if (ptRec->ab[0] != 0 && ITEMSIsA((HUNIT)dwItem, 50) && dwId != 2 && dwId != 15 && dwId != 16 && dwId != 19 && dwId != 37)
		return TRUE;
	for (i = 0; i < 20; i++)
		if (dwId == atTable[i].dwId && atTable[i].bFlag != 0)
			return TRUE;
	return FALSE;
}

BOOL __stdcall ITEMSModsTestQualityFits(DWORD dwItem, PTITEMMODSREC3 ptRec)
{
	struct ITEMMODSENTRY atTable[9];
	DWORD dwId;
	DWORD i;

	atTable[0].bFlag = ptRec->ab[2]; atTable[0].dwId = 2;
	atTable[1].bFlag = ptRec->ab[3]; atTable[1].dwId = 24;
	atTable[2].bFlag = ptRec->ab[4]; atTable[2].dwId = 25;
	atTable[3].bFlag = ptRec->ab[5]; atTable[3].dwId = 26;
	atTable[4].bFlag = ptRec->ab[6]; atTable[4].dwId = 27;
	atTable[5].bFlag = ptRec->ab[6]; atTable[5].dwId = 35;
	atTable[6].bFlag = ptRec->ab[7]; atTable[6].dwId = 15;
	atTable[7].bFlag = ptRec->ab[8]; atTable[7].dwId = 16;
	atTable[8].bFlag = ptRec->ab[9]; atTable[8].dwId = 19;

#line 1254
	dwId = ITEMSGetTypeDebug((HUNIT)dwItem, D2_THIS_FILE, __LINE__);
	if (ptRec->ab[1] != 0 && ITEMSIsA((HUNIT)dwItem, 45) && dwId != 26 && dwId != 27 && dwId != 35 && dwId != 24 && dwId != 25)
		return TRUE;
	if (ptRec->ab[0] != 0 && ITEMSIsA((HUNIT)dwItem, 50) && dwId != 2 && dwId != 15 && dwId != 16 && dwId != 19)
		return TRUE;
	for (i = 0; i < 9; i++)
		if (dwId == atTable[i].dwId && atTable[i].bFlag != 0)
			return TRUE;
	return FALSE;
}


static DWORD sgcadwItemField24Values[] = { 0, 1, 2, 3, 9, 7 };
static DWORD sgcnItemField24Values = arrsize(sgcadwItemField24Values);

void __stdcall ITEMSRollElixirKind(HUNIT hItem)
{
	DWORD nIndex;
	int nValue;

	nIndex = SeedRand(ITEMSGetItemSeed(hItem), sgcnItemField24Values);
	ITEMSDataSetUniqueOrSetRow(hItem, sgcadwItemField24Values[nIndex]);
	if (sgcadwItemField24Values[nIndex] == 9)
		nValue = ((SeedNext(ITEMSGetItemSeed(hItem)) & 3) + 1) << 8;
	else if (sgcadwItemField24Values[nIndex] == 7)
		nValue = ((SeedNext(ITEMSGetItemSeed(hItem)) & 3) + 1) << 8;
	else
		nValue = 1;
	StatsUnitSetValue(hItem, 71, nValue);
}

void __stdcall ITEMSAddRandomSkillStatsByType(HUNIT hItem, int nLevel)
{
	int eClass;
	int nSkills;
	int nFirstSkill;
	int nCount;
	int nTier;
	int nSkillTier;
	int nFirst;
	int nSkill;
	int nSkillLevel;
	int anUsed[3];
	int nRand;
	int i;

	eClass = ITEMSGetStaffMods(hItem);
	if (eClass == 5)
		return;
	nSkills = SkillsGetCountByClass(eClass);
	nFirstSkill = SkillsGetFirstByClass(eClass);
	nRand = (int)SeedRand(ITEMSGetItemSeed(hItem), 100);
	if (nRand > 90)
		nCount = 3;
	else if (nRand > 70)
		nCount = 2;
	else if (nRand > 30)
		nCount = 1;
	else
		return;
	nTier = 1;
	if (nLevel > 24)
		nTier = 4;
	else if (nLevel > 18)
		nTier = 3;
	else if (nLevel > 11)
		nTier = 2;
	anUsed[0] = -1;
	anUsed[1] = -1;
	anUsed[2] = -1;
	for (i = 0; i < nCount; i++)
	{
		nRand = (int)SeedRand(ITEMSGetItemSeed(hItem), 100);
		if (nRand > 80)
			nSkillTier = nTier + 1;
		else if (nRand > 30)
			nSkillTier = nTier;
		else if (nRand > 10)
			nSkillTier = nTier - 1;
		else
			nSkillTier = nTier - 2;
		if (nSkillTier < 1)
			nSkillTier = 1;
		nFirst = nFirstSkill + nSkillTier * 5 - 5;
		do
		{
			nSkill = (int)SeedRand(ITEMSGetItemSeed(hItem), 5) + nFirst;
		}
		while (nSkill == 73 || nSkill == anUsed[0] || nSkill == anUsed[1] || nSkill == anUsed[2]);
		anUsed[i] = nSkill;
		nSkillLevel = 1;
		nRand = (int)SeedRand(ITEMSGetItemSeed(hItem), 100);
		if (nRand >= 90)
			nSkillLevel = 3;
		else if (nRand >= 60)
			nSkillLevel = 2;
		ITEMSModsAddSkillStat(hItem, nSkill, nSkillLevel);
	}
}
