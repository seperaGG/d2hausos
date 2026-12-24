#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\ITEMS\\ItemMods.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"

typedef int (__fastcall *PFNITEMMOD)(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent);

struct ITEMMODCALL
{
 	PFNITEMMOD	pfnFunction;
 	int			nStatId;
};
typedef struct ITEMMODCALL ITEMMODCALL;

#define MAX_MAGICITEM_PROPERTIES	3
#define MAX_UNIQUEITEM_PROPERTIES	10
#define MAX_SETITEM_PROPERTIES		52
#define MAX_GEMITEM_PROPERTIES		3

#define NUM_SKILLS				319
#define ITEM_SKILL_LEVEL_SHIFT	9
#define ITEM_BYTIME_VAL_BITS	10
#define UNIT_STATE_NONE			0

int __fastcall ITEMSFindSkillStat(HUNIT hItem, int nSkill);
int __fastcall ITEMSGetLastSkillTabStat(HUNIT hItem, int *pnFreeStat);
int __fastcall ITEMSGetLastAttackSkillStat(HUNIT hItem, int *pnFreeStat);
int __fastcall ITEMSGetLastHitSkillStat(HUNIT hItem, int *pnFreeStat);
int __fastcall ITEMSGetLastGetHitSkillStat(HUNIT hItem, int *pnFreeStat);
int __fastcall ITEMSGetLastChargedSkillStat(HUNIT hItem, int *pnFreeStat);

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
	case 216:
		*pnValue <<= 8;
		break;
	case 217:
		*pnValue <<= 8;
		break;
	}
}

static int __fastcall ITEMSModsMax(int nA, int nB)
{
	return nA > nB ? nA : nB;
}

static int __fastcall ITEMSModsMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

static int __fastcall ITEMSModsRand(D2SEED *ptSeed, int nMax)
{
	return nMax != 0 ? (int)SeedRand(ptSeed, nMax) : 0;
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
#line 54
	D2ASSERT(nMin <= nMax);
	nRange = ITEMSDataGetVersion(hItem) >= 1 ? nMax - nMin + 1 : nMax - nMin;
	dwSeed = (DWORD)ITEMSGetItemSeed(hItem);
	nValue = (nRange != 0 ? (int)SeedRand((struct D2SEED *)dwSeed, nRange) : 0) + nMin;
#line 62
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
#line 81
	D2ASSERT(nMin <= nMax);
	nRange = ITEMSDataGetVersion(hItem) >= 1 ? nMax - nMin + 1 : nMax - nMin;
	dwSeed = (DWORD)ITEMSGetItemSeed(hItem);
	nValue = (nRange != 0 ? (int)SeedRand((struct D2SEED *)dwSeed, nRange) : 0) + nMin;
#line 89
	D2ASSERT(nValue <= nMax);
	return nValue;
}

static PTITEMMODTXT __fastcall ITEMSModsGetSetProperty(PTSETITEMSTXT ptMods, DWORD nMod)
{
	PTITEMMODTXT ptProperty = &ptMods->itemmod[0][nMod];

#line 99
	D2ASSERT(ptMods);
#line 100
	D2ASSERT(nMod < MAX_SETITEM_PROPERTIES && nMod >= 0);
	return ptProperty;
}

static PTITEMMODTXT __fastcall ITEMSModsGetUniqueProperty(PTUNIQUEITEMSTXT ptMods, DWORD nMod)
{
	PTITEMMODTXT ptProperty = &ptMods->itemmod[nMod];

#line 107
	D2ASSERT(ptMods);
#line 108
	D2ASSERT(nMod < MAX_UNIQUEITEM_PROPERTIES && nMod >= 0);
	return ptProperty;
}

static PTITEMMODTXT __fastcall ITEMSModsGetMagicProperty(PTMAGICAFFIXTXT ptMods, DWORD nMod)
{
	PTITEMMODTXT ptProperty = &ptMods->mod[nMod];

#line 115
	D2ASSERT(ptMods);
#line 116
	D2ASSERT(nMod < MAX_MAGICITEM_PROPERTIES && nMod >= 0);
	return ptProperty;
}

static PTITEMMODTXT __fastcall ITEMSModsGetQualityProperty(PTQUALITYITEMSTXT ptMods, DWORD nMod)
{
	PTITEMMODTXT ptProperty = &ptMods->mod[nMod];

#line 123
	D2ASSERT(nMod < MAX_UNIQUEITEM_PROPERTIES && nMod >= 0);
	return ptProperty;
}
extern const DWORD scnGemProperties = 3;
static PTITEMMODTXT __fastcall ITEMSModsGetGemProperty(PTGEMSTXT ptMods, DWORD nMod, DWORD nType)
{
	PTITEMMODTXT aptGemProperties[scnGemProperties];
	DWORD nNumGemProperties;

	aptGemProperties[0] = ptMods->weaponmod;
	aptGemProperties[1] = ptMods->helmmod;
	aptGemProperties[2] = ptMods->shieldmod;
	nNumGemProperties = scnGemProperties;
#line 136
	D2ASSERT(nType < nNumGemProperties);
#line 137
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
	case 5:
		return ITEMSModsGetGemProperty((PTGEMSTXT)pMods, nMod, nType);
	case 6:
		return (PTITEMMODTXT)pMods;
	case 7:
		return (PTITEMMODTXT)pMods;
	default:
#line 166
		D2ASSERT(0);
		return NULL;
	}
}

static int __fastcall ITEMSModsGetLevel(int eMods, void *pMods)
{
	switch (eMods)
	{
	case 0:
		return ((PTMAGICAFFIXTXT)pMods)->level;
	case 1:
	case 2:
	case 5:
	case 6:
	case 7:
		return 1;
	case 3:
		return ((PTUNIQUEITEMSTXT)pMods)->level;
	case 4:
		return ((PTSETITEMSTXT)pMods)->level;
	}
#line 197
	D2ASSERT(0);
	return 1;
}

void __stdcall ITEMSDecodeSkillTab(int nValue, int *pePlayer, int *pnTab, int *pnLevel)
{
	int nTab;

#line 331
	D2ASSERT(pePlayer && pnTab && pnLevel);
	nTab = nValue & 31;
	*pePlayer = nTab / 3;
	*pnTab = nTab % 3;
	*pnLevel = (nValue >> 5) & 31;
}

int __stdcall ITEMSEncodeSkillTab(int ePlayer, int nTab, int nLevel)
{
	return (nLevel << 5) + ePlayer * 3 + nTab;
}

void __stdcall ITEMSDecodeBytePair(int nValue, int *pnHigh, int *pnLow)
{
	if (pnHigh != NULL)
		*pnHigh = (nValue >> 8) & 255;
	if (pnLow != NULL)
		*pnLow = nValue & 255;
}

static int __fastcall ITEMSEncodeBytePair(int nHigh, int nLow)
{
	return (nHigh << 8) + nLow;
}

static PTSTATLIST __fastcall ITEMSModsGetStatList(HUNIT hOwner, HUNIT hItem, DWORD nState, DWORD nFlag)
{
	PTSTATLIST hStatsList;

	if (hOwner != NULL)
	{
		hStatsList = StatsGetListWithStateOrFlag(hOwner, nState, nFlag);
		if (hStatsList == NULL)
		{
			hStatsList = StatsAllocList(hOwner->dwMemPool, nFlag, 0, 4, hOwner->dwId);
			StatsUnitLinkList(hOwner, hStatsList);
			StatsSetListState(hStatsList, nState);
		}
	}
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
#line 406
	D2ASSERT(hStatsList);
	return hStatsList;
}

int __stdcall ITEMSModsAddSkillStat(HUNIT hOwner, HUNIT hItem, int eSkill, int nSkillLevel, DWORD nState, DWORD nFlag)
{
	int nStat;
	int nValue;
	int eSkillPrev;
	PTSTATLIST hStatsList;

#line 414
	D2ASSERT(hItem);
#line 415
	D2ASSERT(nSkillLevel < (1 << ITEM_SKILL_LEVEL_SHIFT));
	if (hOwner && hOwner->eType == UNIT_ITEM)
		hItem = hOwner;
	nStat = ITEMSFindSkillStat(hItem, eSkill);
	if (nStat == -1)
		return 0;
	nValue = StatsGetTotalValue(hItem, nStat);
	if (nValue != 0)
	{
		eSkillPrev = nValue & 511;
#line 433
		D2ASSERT(eSkillPrev == eSkill);
		nSkillLevel += (nValue >> ITEM_SKILL_LEVEL_SHIFT) & 31;
	}
	nValue = (nSkillLevel << ITEM_SKILL_LEVEL_SHIFT) | eSkill;
	if (hItem)
	{
		hStatsList = StatsGetListWithStateOrFlag(hItem, nState, nFlag);
		if (hStatsList == NULL)
		{
			hStatsList = StatsAllocList(hItem->dwMemPool, nFlag, 0, 4, hOwner->dwId);
			StatsUnitLinkList(hItem, hStatsList);
			StatsSetListState(hStatsList, nState);
		}
		if (hStatsList)
			StatsListSetValueB(hStatsList, nStat, nValue);
	}
	return 1;
}

int __stdcall ITEMSModsAddSkillTabStat(HUNIT hOwner, HUNIT hItem, int nTab, int nSkillLevel, DWORD nState, DWORD nFlag)
{
	PTSTATLIST hStatsList;
	int nStat;

#line 467
	D2ASSERT(hItem);
#line 468
	D2ASSERT(nSkillLevel < (1 << ITEM_SKILL_LEVEL_SHIFT));
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	nStat = -1;
	ITEMSGetLastSkillTabStat(hItem, &nStat);
	if (nStat == -1)
		return 0;
	StatsListSetValueB(hStatsList, nStat, (nSkillLevel << 5) | nTab);
	return 1;
}

static int __fastcall ITEMSModsAddAttackSkillStat(HUNIT hOwner, HUNIT hItem, int nSkill, int nSkillLevel, int nChance, DWORD nState, DWORD nFlag)
{
	PTSTATLIST hStatsList;
	int nStat;
	int nLevel;

#line 491
	D2ASSERT(hItem);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	ITEMSGetLastAttackSkillStat(hItem, &nStat);
	if (nStat == -1)
		return 0;
	if (nSkillLevel == 0)
	{
		nLevel = (int)ITEMSGetLevelId(hItem) / 3 - (int)SkillsGetTypeReqLevel(nSkill) + 1;
		nSkillLevel = ITEMSModsMin(ITEMSModsMax(nLevel, 1), 31);
	}
	StatsListSetValueB(hStatsList, nStat, (((nChance << 5) | nSkillLevel) << ITEM_SKILL_LEVEL_SHIFT) | nSkill);
	return 1;
}

static int __fastcall ITEMSModsAddHitSkillStat(HUNIT hOwner, HUNIT hItem, int nSkill, int nSkillLevel, int nChance, DWORD nState, DWORD nFlag)
{
	PTSTATLIST hStatsList;
	int nStat;
	int nLevel;

#line 520
	D2ASSERT(hItem);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	ITEMSGetLastHitSkillStat(hItem, &nStat);
	if (nStat == -1)
		return 0;
	if (nSkillLevel == 0)
	{
		nLevel = (int)ITEMSGetLevelId(hItem) / 3 - (int)SkillsGetTypeReqLevel(nSkill) + 1;
		nSkillLevel = ITEMSModsMin(ITEMSModsMax(nLevel, 1), 31);
	}
	StatsListSetValueB(hStatsList, nStat, (((nChance << 5) | nSkillLevel) << ITEM_SKILL_LEVEL_SHIFT) | nSkill);
	return 1;
}

static int __fastcall ITEMSModsAddGetHitSkillStat(HUNIT hOwner, HUNIT hItem, int nSkill, int nSkillLevel, int nChance, DWORD nState, DWORD nFlag)
{
	PTSTATLIST hStatsList;
	int nStat;
	int nLevel;

#line 549
	D2ASSERT(hItem);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	ITEMSGetLastGetHitSkillStat(hItem, &nStat);
	if (nStat == -1)
		return 0;
	if (nSkillLevel == 0)
	{
		nLevel = (int)ITEMSGetLevelId(hItem) / 3 - (int)SkillsGetTypeReqLevel(nSkill) + 1;
		nSkillLevel = ITEMSModsMin(ITEMSModsMax(nLevel, 1), 31);
	}
	StatsListSetValueB(hStatsList, nStat, (((nChance << 5) | nSkillLevel) << ITEM_SKILL_LEVEL_SHIFT) | nSkill);
	return 1;
}

static void __fastcall ITEMSModsSetBaseStats(HUNIT hItem, int nStatId)
{
	PTITEMSTXT ptItemStats;
	int nItemIndex;

	ptItemStats = ItemTblsFindItemByCode(ITEMSGetTypeCode(hItem), &nItemIndex);
	switch (nStatId)
	{
	case 16:
	case 31:
		if (ITEMSIsA(hItem, 50))
			StatsUnitSetValue(hItem, 31, ptItemStats->maxac + 1);
		break;
	case 17:
	case 22:
		if (ITEMSIsA(hItem, 45))
		{
			if (ptItemStats->maxdam != 0)
				StatsUnitSetValue(hItem, 22, ptItemStats->maxdam + 1);
			if (ptItemStats->bTwoHandMaxDam != 0)
				StatsUnitSetValue(hItem, 24, ptItemStats->bTwoHandMaxDam + 1);
		}
		break;
	case 18:
	case 21:
		if (ITEMSIsA(hItem, 45))
		{
			if (ptItemStats->mindam != 0)
				StatsUnitSetValue(hItem, 21, ptItemStats->mindam + 1);
			if (ptItemStats->bTwoHandMinDam != 0)
				StatsUnitSetValue(hItem, 23, ptItemStats->bTwoHandMinDam + 1);
		}
		break;
	}
}

static BOOL __fastcall ITEMSModsIsPercentStat(int nStatId)
{
	return nStatId >= 16 && nStatId <= 18;
}

static int __fastcall ITEMSModsApplyStat(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, BOOL fAbs, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nValue;
	PTSTATLIST hStatsList;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 662
	D2ASSERT(ptProperty);
	if (fAbs)
		nValue = ITEMSModsRollAbs(hItem, ptProperty->nModMin, ptProperty->nModMax);
	else
		nValue = ITEMSModsRollSigned(hItem, ptProperty->nModMin, ptProperty->nModMax);
	if (fAbs || eMods == 1)
		ITEMSModsSetBaseStats(hItem, nStatId);
	if (nValue == 0)
		return 0;
	ITEMSModsScaleValue(nStatId, &nValue);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 680
	D2ASSERT(hStatsList);
	if (fRemove)
	{
		nValue = (int)StatsListGetValueA(hStatsList, nStatId);
		nValue = -nValue;
	}
	StatsListAddValue(hStatsList, nStatId, nValue);
	return 1;
}

static int __fastcall ITEMSModsApplyValue(int eMods, HUNIT hOwner, HUNIT hItem, int nValue, DWORD nType, int nStatId, BOOL fRemove, BOOL fAbs, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTSTATLIST hStatsList;

	if (fAbs || eMods == 1)
		ITEMSModsSetBaseStats(hItem, nStatId);
	if (nValue == 0)
		return 0;
	ITEMSModsScaleValue(nStatId, &nValue);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 722
	D2ASSERT(hStatsList);
	if (fRemove)
	{
		nValue = (int)StatsListGetValueB(hStatsList, nStatId);
		nValue = -nValue;
	}
	StatsListAddValue(hStatsList, nStatId, nValue);
	return 1;
}

static int __fastcall ITEMSModsApplyValueSigned(int eMods, HUNIT hOwner, HUNIT hItem, int nValue, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nType, nStatId, fRemove, FALSE, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsApplyValueAbs(int eMods, HUNIT hOwner, HUNIT hItem, int nValue, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nType, nStatId, fRemove, TRUE, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsApplyParam(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nValue;
	PTSTATLIST hStatsList;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 758
	D2ASSERT(ptProperty);
	nValue = ptProperty->param;
	if (nValue == 0)
		return 0;
	if (ITEMSModsIsPercentStat(nStatId) || eMods == 1)
		ITEMSModsSetBaseStats(hItem, nStatId);
	ITEMSModsScaleValue(nStatId, &nValue);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 772
	D2ASSERT(hStatsList);
	if (fRemove)
	{
		nValue = (int)StatsListGetValueB(hStatsList, nStatId);
		nValue = -nValue;
	}
	StatsListAddValue(hStatsList, nStatId, nValue);
	return 1;
}

static int __fastcall ITEMSModsApplyStatSigned(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, nStatId, fRemove, FALSE, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsApplySockets(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 821
	D2ASSERT(ptProperty);
	ITEMSDataSetFlags(hItem, 2048, TRUE);
	ITEMSSetGemSockets(hItem, ptProperty->param);
	return 1;
}

static int __fastcall ITEMSModsApplyIndestructible(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	if (hParent != NULL && UnitGetType(hParent) == UNIT_ITEM)
	{
		StatsUnitSetValue(hParent, 73, 0);
		StatsUnitSetValue(hParent, 72, 0);
	}
	else
	{
		StatsUnitSetValue(hItem, 73, 0);
		StatsUnitSetValue(hItem, 72, 0);
	}
	return 1;
}

static int __fastcall ITEMSModsApplyStatAbs(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, nStatId, fRemove, TRUE, nState, nFlag, hParent);
}

static int __fastcall ITEMSModsApplyResists(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nValue;

	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 877
		D2ASSERT(ptProperty);
		nValue = ITEMSModsRollSigned(hItem, ptProperty->nModMin, ptProperty->nModMax);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nType, 39, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nType, 41, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nType, 43, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nType, 45, fRemove, nState, nFlag, hParent);
	}
	else
	{
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, pMods, nIndex, nType, 39, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, pMods, nIndex, nType, 41, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, pMods, nIndex, nType, 43, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, pMods, nIndex, nType, 45, fRemove, nState, nFlag, hParent);
	}
	return nStatId;
}

static int __fastcall ITEMSModsApplyMaxResists(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nValue;

	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 905
		D2ASSERT(ptProperty);
		nValue = ITEMSModsRollSigned(hItem, ptProperty->nModMin, ptProperty->nModMax);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nType, 40, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nType, 42, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nType, 44, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nType, 46, fRemove, nState, nFlag, hParent);
	}
	else
	{
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, pMods, nIndex, nType, 40, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, pMods, nIndex, nType, 42, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, pMods, nIndex, nType, 44, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatSigned(eMods, hOwner, hItem, pMods, nIndex, nType, 46, fRemove, nState, nFlag, hParent);
	}
	return nStatId;
}

static int __fastcall ITEMSModsApplyMinDamage(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nValue;
	PTITEMSTXT ptItemStats;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 929
	D2ASSERT(ptProperty);
	nValue = ITEMSModsRollSigned(hItem, ptProperty->nModMin, ptProperty->nModMax);
	ptItemStats = (PTITEMSTXT)(hOwner != NULL && UnitGetType(hOwner) == UNIT_ITEM ? ItemTblsGetItemStats(hOwner->dwClassId) : ItemTblsGetItemStats(hItem->dwClassId));
	if (!ITEMSIsA(hItem, 45) || ptItemStats->mindam != 0 || ptItemStats->bTwoHandMinDam == 0)
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nType, 21, fRemove, FALSE, nState, nFlag, hParent);
	if (!ITEMSIsA(hItem, 45) || ptItemStats->bTwoHandMinDam != 0 || ptItemStats->mindam == 0)
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nType, 23, fRemove, FALSE, nState, nFlag, hParent);
	if (ITEMSGetTypeThrowable(hItem))
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nType, 159, fRemove, FALSE, nState, nFlag, hParent);
	return 1;
}

static int __fastcall ITEMSModsApplyMaxDamage(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nValue;
	PTITEMSTXT ptItemStats;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 958
	D2ASSERT(ptProperty);
	nValue = ITEMSModsRollSigned(hItem, ptProperty->nModMin, ptProperty->nModMax);
	ptItemStats = (PTITEMSTXT)(hOwner != NULL && UnitGetType(hOwner) == UNIT_ITEM ? ItemTblsGetItemStats(hOwner->dwClassId) : ItemTblsGetItemStats(hItem->dwClassId));
	if (!ITEMSIsA(hItem, 45) || ptItemStats->maxdam != 0 || ptItemStats->bTwoHandMaxDam == 0)
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nType, 22, fRemove, FALSE, nState, nFlag, hParent);
	if (!ITEMSIsA(hItem, 45) || ptItemStats->bTwoHandMaxDam != 0 || ptItemStats->mindam == 0)
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nType, 24, fRemove, FALSE, nState, nFlag, hParent);
	if (ITEMSGetTypeThrowable(hItem))
		ITEMSModsApplyValue(eMods, hOwner, hItem, nValue, nType, 160, fRemove, FALSE, nState, nFlag, hParent);
	return 1;
}

static int __fastcall ITEMSModsApplyDamagePercents(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nValue;
	PTITEMSTXT ptItemStats;
	int nMaxDamage;

	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 989
		D2ASSERT(ptProperty);
		nValue = ITEMSModsRollSigned(hItem, ptProperty->nModMin, ptProperty->nModMax);
		ptItemStats = (PTITEMSTXT)(hOwner != NULL && UnitGetType(hOwner) == UNIT_ITEM ? ItemTblsGetItemStats(hOwner->dwClassId) : ItemTblsGetItemStats(hItem->dwClassId));
#line 1000
		D2ASSERT(ptItemStats);
		nMaxDamage = ITEMSModsMax(ptItemStats->bTwoHandMaxDam, ptItemStats->maxdam);
		if (ITEMSIsA(hItem, 45) && nMaxDamage * nValue / 100 + nMaxDamage <= nMaxDamage)
		{
			if (ptItemStats->mindam)
				ITEMSModsApplyValue(eMods, hOwner, hItem, 1, nType, 22, fRemove, FALSE, nState, nFlag, hParent);
			if (ptItemStats->bTwoHandMinDam)
				ITEMSModsApplyValue(eMods, hOwner, hItem, 1, nType, 24, fRemove, FALSE, nState, nFlag, hParent);
			if (ITEMSGetTypeThrowable(hItem))
				ITEMSModsApplyValue(eMods, hOwner, hItem, 1, nType, 160, fRemove, FALSE, nState, nFlag, hParent);
		}
		else
		{
			ITEMSModsApplyValueAbs(eMods, hOwner, hItem, nValue, nType, 17, fRemove, nState, nFlag, hParent);
			ITEMSModsApplyValueAbs(eMods, hOwner, hItem, nValue, nType, 18, fRemove, nState, nFlag, hParent);
		}
	}
	else
	{
		ITEMSModsApplyStatAbs(eMods, hOwner, hItem, pMods, nIndex, nType, 17, fRemove, nState, nFlag, hParent);
		ITEMSModsApplyStatAbs(eMods, hOwner, hItem, pMods, nIndex, nType, 18, fRemove, nState, nFlag, hParent);
	}
	return nStatId;
}

static int __fastcall ITEMSModsApplyClassSkillPoints(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 83, fRemove, FALSE, nState, nFlag, hParent);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 84, fRemove, FALSE, nState, nFlag, hParent);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 85, fRemove, FALSE, nState, nFlag, hParent);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 86, fRemove, FALSE, nState, nFlag, hParent);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 87, fRemove, FALSE, nState, nFlag, hParent);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 179, fRemove, FALSE, nState, nFlag, hParent);
	ITEMSModsApplyStat(eMods, hOwner, hItem, pMods, nIndex, nType, 180, fRemove, FALSE, nState, nFlag, hParent);
	return nStatId;
}

static int __fastcall ITEMSModsApplySkill(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nSkillLevel;
	int nSkill;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 1053
	D2ASSERT(ptProperty);
	nSkillLevel = ITEMSModsRollSigned(hItem, ptProperty->nModMin, ptProperty->nModMax);
	nSkill = ptProperty->param;
#line 1057
	D2ASSERTMSG(nSkill < NUM_SKILLS && nSkill > 6, "Invalid param for plus to skill item ability sk09");
	return ITEMSModsAddSkillStat(hOwner, hItem, nSkill, nSkillLevel, nState, nFlag);
}

static int __fastcall ITEMSModsApplySkillTab(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nSkillLevel;
	int nTab;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 1069
	D2ASSERT(ptProperty);
	nSkillLevel = ITEMSModsRollSigned(hItem, ptProperty->nModMin, ptProperty->nModMax);
	nTab = ptProperty->param;
#line 1073
	D2ASSERTMSG(nTab >= 0 && nTab < 21, "Invalid param for plus to tab of skills item ability sk10");
	return ITEMSModsAddSkillTabStat(hOwner, hItem, nTab, nSkillLevel, nState, nFlag);
}

static int __fastcall ITEMSModsApplyAttackSkill(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nSkill;
	int nChance;
	int nSkillLevel;
	PTSKILLSTXT pSkillInfo;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 1089
	D2ASSERT(ptProperty);
	nSkill = ptProperty->param;
#line 1092
	D2ASSERT(nSkill >= 0 && nSkill < NUM_SKILLS);
	nChance = ptProperty->nModMin;
	if (nChance == 0)
		nChance = 5;
	nSkillLevel = ptProperty->nModMax;
	pSkillInfo = DataTblsGetSkill(nSkill);
#line 1101
	D2ASSERTMSG(pSkillInfo && pSkillInfo->itemeffect, "pSkillInfo && pSkillInfo->fCanBeItemEffect");
	return ITEMSModsAddAttackSkillStat(hOwner, hItem, nSkill, nSkillLevel, nChance, nState, nFlag);
}

static int __fastcall ITEMSModsApplyHitSkill(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nSkill;
	int nChance;
	int nSkillLevel;
	PTSKILLSTXT pSkillInfo;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 1117
	D2ASSERT(ptProperty);
	nSkill = ptProperty->param;
#line 1120
	D2ASSERT(nSkill >= 0 && nSkill < NUM_SKILLS);
	nChance = ptProperty->nModMin;
	if (nChance == 0)
		nChance = 5;
	nSkillLevel = ptProperty->nModMax;
	pSkillInfo = DataTblsGetSkill(nSkill);
#line 1129
	D2ASSERTMSG(pSkillInfo && pSkillInfo->itemeffect, "pSkillInfo && pSkillInfo->fCanBeItemEffect");
	return ITEMSModsAddHitSkillStat(hOwner, hItem, nSkill, nSkillLevel, nChance, nState, nFlag);
}

static int __fastcall ITEMSModsApplyGetHitSkill(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nSkill;
	int nChance;
	int nSkillLevel;
	PTSKILLSTXT pSkillInfo;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 1145
	D2ASSERT(ptProperty);
	nSkill = ptProperty->param;
#line 1148
	D2ASSERT(nSkill >= 0 && nSkill < NUM_SKILLS);
	nChance = ptProperty->nModMin;
	if (nChance == 0)
		nChance = 5;
	nSkillLevel = ptProperty->nModMax;
	pSkillInfo = DataTblsGetSkill(nSkill);
#line 1157
	D2ASSERTMSG(pSkillInfo && pSkillInfo->itemeffect, "pSkillInfo && pSkillInfo->fCanBeItemEffect");
	return ITEMSModsAddGetHitSkillStat(hOwner, hItem, nSkill, nSkillLevel, nChance, nState, nFlag);
}

static int __fastcall ITEMSModsApplyChargedSkill(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nSkill;
	int nSkillLevel;
	int nReqLevel;
	int nModLevel;
	int nStep;
	int nMaxCharges;
	int nCharges;
	PTSKILLSTXT pSkillInfo;
	PTSTATLIST hStatsList;
	HUNIT hUnit;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 1174
	D2ASSERT(ptProperty);
	nSkill = ptProperty->param;
#line 1177
	D2ASSERT(nSkill >= 0 && nSkill < NUM_SKILLS);
	nSkillLevel = ptProperty->nModMax;
	if (nSkillLevel == 0)
	{
		nStep = (int)ITEMSGetLevelId(hItem);
		nStep = (nStep - (int)SkillsGetTypeReqLevel(nSkill)) / 4 + 1;
		nSkillLevel = ITEMSModsMin(ITEMSModsMax(nStep, 1), 20);
	}
	else if (nSkillLevel < 0)
	{
		nModLevel = ITEMSModsGetLevel(eMods, pMods);
		nReqLevel = (int)SkillsGetTypeReqLevel(nSkill);
		nReqLevel = ITEMSModsMax(nReqLevel, nModLevel);
		nStep = ITEMSModsMax(1, 99 - nReqLevel);
		nStep = -(nStep / nSkillLevel);
		if (nStep < 1)
			nStep = 1;
		nSkillLevel = ((int)ITEMSGetLevelId(hItem) - nReqLevel) / nStep;
		if (nSkillLevel <= 0)
			nSkillLevel = 1;
	}
	nCharges = ptProperty->nModMin;
	if (nCharges == 0)
		nCharges = 5;
	else if (nCharges < 0)
	{
		nCharges = -nCharges;
		nCharges += nCharges * nSkillLevel / 8;
	}
	nMaxCharges = ITEMSModsMin(ITEMSModsMax(nCharges, 1), 255);
	nCharges = ITEMSModsRand(ITEMSGetItemSeed(hItem), nMaxCharges - nMaxCharges / 8) + nMaxCharges / 8 + 1;
	pSkillInfo = DataTblsGetSkill(nSkill);
#line 1219
	D2ASSERT(pSkillInfo);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
	hUnit = hItem;
	if (hOwner && hOwner->eType == UNIT_ITEM)
		hUnit = hOwner;
	ITEMSGetLastChargedSkillStat(hUnit, &nStatId);
	if (nStatId == -1)
		return 0;
	StatsListSetValueB(hStatsList, nStatId, (((((nMaxCharges << 8) | nCharges) << 5) | nSkillLevel) << ITEM_SKILL_LEVEL_SHIFT) | nSkill);
	return 1;
}

static int __fastcall ITEMSModsApplyByTime(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nPeriod;
	int nMin;
	int nMax;
	PTSTATLIST hStatsList;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 1252
	D2ASSERTMSG(ptProperty->nModMin <= ptProperty->nModMax, "ptProperty->nModMin <= ptProperty->nModMax");
	nPeriod = ptProperty->param;
	nMin = ptProperty->nModMin + 256;
	nMax = ptProperty->nModMax + 256;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 1258
	D2ASSERT(hStatsList);
#line 1260
	D2ASSERT(nPeriod >= 0 && nPeriod <= 3);
#line 1261
	D2ASSERT(nMin >= 0 && nMin < (1 << ITEM_BYTIME_VAL_BITS));
#line 1262
	D2ASSERT(nMax >= 0 && nMax < (1 << ITEM_BYTIME_VAL_BITS));
	StatsListSetValueB(hStatsList, nStatId, (((nMax << ITEM_BYTIME_VAL_BITS) + nMin) << 2) + nPeriod);
	return 1;
}

static int __fastcall ITEMSModsApplyFreeze(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nParam;
	int nValue;
	PTSTATLIST hStatsList;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
	nParam = ptProperty->param;
	nValue = ptProperty->nModMin;
	if (nValue <= 0)
		nValue = 25;
	else if (nValue >= 256)
		nValue = 255;
	if (nParam <= 0)
		nParam = 10;
	else if (nParam >= 256)
		nParam = 255;
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 1286
	D2ASSERT(hStatsList);
	StatsListSetValueB(hStatsList, nStatId, ITEMSEncodeBytePair(nParam, nValue));
	return 1;
}

static int __fastcall ITEMSModsApplyMinMax(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nMin;
	int nMax;
	int nMaxStatId;
	PTSTATLIST hStatsList;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
	nMin = ptProperty->nModMin;
	nMax = ptProperty->nModMax;
	nMaxStatId = nStatId + 1;
	ITEMSModsScaleValue(nStatId, &nMin);
	ITEMSModsScaleValue(nMaxStatId, &nMax);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 1315
	D2ASSERT(hStatsList);
	if (fRemove)
	{
		nMin = -(int)StatsListGetValueB(hStatsList, nStatId);
		nMax = -(int)StatsListGetValueB(hStatsList, nMaxStatId);
	}
	StatsListAddValue(hStatsList, nStatId, nMin);
	StatsListAddValue(hStatsList, nMaxStatId, nMax);
	return 1;
}

static int __fastcall ITEMSModsApplyMinMaxLength(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	PTITEMMODTXT ptProperty;
	int nMin;
	int nMax;
	int nLength;
	int nMaxStatId;
	int nLengthStatId;
	PTSTATLIST hStatsList;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
	nMin = ptProperty->nModMin;
	nMax = ptProperty->nModMax;
	nMaxStatId = nStatId + 1;
	nLength = ptProperty->param;
	nLengthStatId = nStatId + 2;
	ITEMSModsScaleValue(nStatId, &nMin);
	ITEMSModsScaleValue(nMaxStatId, &nMax);
	ITEMSModsScaleValue(nLengthStatId, &nLength);
	hStatsList = ITEMSModsGetStatList(hOwner, hItem, nState, nFlag);
#line 1354
	D2ASSERT(hStatsList);
	if (fRemove)
	{
		nMin = -(int)StatsListGetValueB(hStatsList, nStatId);
		nMax = -(int)StatsListGetValueB(hStatsList, nMaxStatId);
		nLength = -(int)StatsListGetValueB(hStatsList, nLengthStatId);
	}
	StatsListAddValue(hStatsList, nStatId, nMin);
	StatsListAddValue(hStatsList, nMaxStatId, nMax);
	StatsListAddValue(hStatsList, nLengthStatId, nLength);
	return 1;
}

static int __fastcall ITEMSModsApplyNothing(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	return 1;
}

typedef struct
{
	int nFirst;
	int nLast;
	int nMin;
	int nStepOne;
	int nStepTwo;
} ITEMSTATGROUP;

extern const int scnItemStatGroups = 5;

static int __fastcall ITEMSModsApplyStatGroup(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, int nStatId, BOOL fRemove, DWORD nState, DWORD nFlag, HUNIT hParent)
{
	ITEMSTATGROUP atGroups[scnItemStatGroups] =
	{
		{ 92, 94, 5, 0, -1 },
		{ 95, 97, 5, 0, -1 },
		{ 98, 100, 5, 0, -1 },
		{ 101, 103, 5, 0, -1 },
		{ 104, 106, 5, 0, -1 },
	};
	PTITEMMODTXT ptProperty;
	int nValue;
	int i;

	ptProperty = ITEMSModsGetProperty(eMods, pMods, nIndex, nType);
#line 1412
	D2ASSERT(ptProperty);
	nValue = ITEMSModsRollSigned(hItem, ptProperty->nModMin, ptProperty->nModMax);
	for (i = 0; i < scnItemStatGroups; i++)
	{
		if (nStatId >= atGroups[i].nFirst && nStatId <= atGroups[i].nLast)
		{
			nStatId = atGroups[i].nFirst;
			if (nValue < atGroups[i].nMin)
				nValue = atGroups[i].nMin;
			if (atGroups[i].nStepOne >= 0 && nValue > atGroups[i].nStepOne)
				nStatId++;
			if (atGroups[i].nStepTwo >= 0 && nValue > atGroups[i].nStepTwo)
				nStatId++;
			return ITEMSModsApplyValueSigned(eMods, hOwner, hItem, nValue, nType, nStatId, fRemove, nState, nFlag, hParent);
		}
	}
	return ITEMSModsApplyStatSigned(eMods, hOwner, hItem, pMods, nIndex, nType, nStatId, fRemove, nState, nFlag, hParent);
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
	{ ITEMSModsApplyMinDamage, 21 }, { ITEMSModsApplyMaxDamage, 22 }, { ITEMSModsApplyDamagePercents, -1 },
	{ ITEMSModsApplyStatAbs, 114 }, { ITEMSModsApplyStatSigned, 39 }, { ITEMSModsApplyStatSigned, 40 },
	{ ITEMSModsApplyStatSigned, 41 }, { ITEMSModsApplyStatSigned, 42 }, { ITEMSModsApplyStatSigned, 43 },
	{ ITEMSModsApplyStatSigned, 44 }, { ITEMSModsApplyStatSigned, 37 }, { ITEMSModsApplyStatSigned, 38 },
	{ ITEMSModsApplyStatSigned, 45 }, { ITEMSModsApplyStatSigned, 46 }, { ITEMSModsApplyResists, -1 },
	{ ITEMSModsApplyMaxResists, -1 }, { ITEMSModsApplyStatSigned, 142 }, { ITEMSModsApplyStatSigned, 143 },
	{ ITEMSModsApplyStatSigned, 144 }, { ITEMSModsApplyStatSigned, 145 }, { ITEMSModsApplyStatSigned, 146 },
	{ ITEMSModsApplyStatSigned, 147 }, { ITEMSModsApplyStatSigned, 148 }, { ITEMSModsApplyStatSigned, 149 },
	{ ITEMSModsApplyStatSigned, 73 }, { ITEMSModsApplyStatAbs, 75 }, { ITEMSModsApplyStatSigned, 74 },
	{ ITEMSModsApplyStatSigned, 78 }, { ITEMSModsApplyStatGroup, 92 }, { ITEMSModsApplyStatGroup, 93 },
	{ ITEMSModsApplyStatGroup, 94 }, { ITEMSModsApplyStatSigned, 79 }, { ITEMSModsApplyStatSigned, 80 },
	{ ITEMSModsApplyStatSigned, 81 }, { ITEMSModsApplyStatAbs, 28 }, { ITEMSModsApplyStatAbs, 27 },
	{ ITEMSModsApplyStatSigned, 11 }, { ITEMSModsApplyStatSigned, 82 }, { ITEMSModsApplyStatSigned, 62 },
	{ ITEMSModsApplyStatSigned, 60 }, { ITEMSModsApplyStatSigned, 83 }, { ITEMSModsApplyStatSigned, 84 },
	{ ITEMSModsApplyStatSigned, 85 }, { ITEMSModsApplyStatSigned, 86 }, { ITEMSModsApplyStatSigned, 87 },
	{ ITEMSModsApplyStatSigned, 88 }, { ITEMSModsApplyStatSigned, 89 }, { ITEMSModsApplyStatSigned, 90 },
	{ ITEMSModsApplyStatSigned, 91 }, { ITEMSModsApplyStatGroup, 95 }, { ITEMSModsApplyStatGroup, 96 },
	{ ITEMSModsApplyStatGroup, 97 }, { ITEMSModsApplyStatGroup, 98 }, { ITEMSModsApplyStatGroup, 99 },
	{ ITEMSModsApplyStatGroup, 100 }, { ITEMSModsApplyStatGroup, 101 }, { ITEMSModsApplyStatGroup, 102 },
	{ ITEMSModsApplyStatGroup, 103 }, { ITEMSModsApplyStatGroup, 104 }, { ITEMSModsApplyStatGroup, 105 },
	{ ITEMSModsApplyStatGroup, 106 }, { ITEMSModsApplyStatSigned, 110 }, { ITEMSModsApplyStatSigned, 111 },
	{ ITEMSModsApplyStatSigned, 112 }, { ITEMSModsApplyStatSigned, 113 }, { ITEMSModsApplyStatSigned, 115 },
	{ ITEMSModsApplyStatSigned, 116 }, { ITEMSModsApplyStatSigned, 117 }, { ITEMSModsApplyStatSigned, 118 },
	{ ITEMSModsApplyStatAbs, 119 }, { ITEMSModsApplyStatSigned, 120 }, { ITEMSModsApplyStatAbs, 121 },
	{ ITEMSModsApplyStatAbs, 122 }, { ITEMSModsApplyStatSigned, 123 }, { ITEMSModsApplyStatSigned, 124 },
	{ ITEMSModsApplyStatSigned, 125 }, { ITEMSModsApplyStatSigned, 126 }, { ITEMSModsApplyClassSkillPoints, 127 },
	{ ITEMSModsApplyStatSigned, 128 }, { ITEMSModsApplyFreeze, 134 }, { ITEMSModsApplyStatSigned, 135 },
	{ ITEMSModsApplyStatSigned, 136 }, { ITEMSModsApplyStatSigned, 137 }, { ITEMSModsApplyStatSigned, 138 },
	{ ITEMSModsApplyStatSigned, 139 }, { ITEMSModsApplyStatSigned, 140 }, { ITEMSModsApplyStatSigned, 141 },
	{ ITEMSModsApplyStatSigned, 150 }, { ITEMSModsApplyStatSigned, 153 }, { ITEMSModsApplyStatSigned, 154 },
	{ ITEMSModsApplyStatSigned, 155 }, { ITEMSModsApplyStatSigned, 156 }, { ITEMSModsApplyStatSigned, 157 },
	{ ITEMSModsApplyStatSigned, 158 }, { ITEMSModsApplyStatSigned, 179 }, { ITEMSModsApplyStatSigned, 180 },
	{ ITEMSModsApplySkill, 107 }, { ITEMSModsApplySkillTab, 188 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyAttackSkill, -1 }, { ITEMSModsApplyHitSkill, -1 }, { ITEMSModsApplyGetHitSkill, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplySockets, 194 }, { ITEMSModsApplyMinMax, 48 },
	{ ITEMSModsApplyMinMax, 50 }, { ITEMSModsApplyMinMax, 52 }, { ITEMSModsApplyMinMaxLength, 54 },
	{ ITEMSModsApplyMinMaxLength, 57 }, { ITEMSModsApplyMinMax, 159 }, { ITEMSModsApplyMinMax, 21 },
	{ ITEMSModsApplyParam, 214 }, { ITEMSModsApplyParam, 215 }, { ITEMSModsApplyParam, 216 },
	{ ITEMSModsApplyParam, 217 }, { ITEMSModsApplyParam, 218 }, { ITEMSModsApplyParam, 219 },
	{ ITEMSModsApplyParam, 220 }, { ITEMSModsApplyParam, 221 }, { ITEMSModsApplyParam, 222 },
	{ ITEMSModsApplyParam, 223 }, { ITEMSModsApplyParam, 224 }, { ITEMSModsApplyParam, 225 },
	{ ITEMSModsApplyParam, 226 }, { ITEMSModsApplyParam, 227 }, { ITEMSModsApplyParam, 228 },
	{ ITEMSModsApplyParam, 229 }, { ITEMSModsApplyParam, 230 }, { ITEMSModsApplyParam, 231 },
	{ ITEMSModsApplyParam, 232 }, { ITEMSModsApplyParam, 233 }, { ITEMSModsApplyParam, 234 },
	{ ITEMSModsApplyParam, 235 }, { ITEMSModsApplyParam, 236 }, { ITEMSModsApplyParam, 237 },
	{ ITEMSModsApplyParam, 238 }, { ITEMSModsApplyParam, 239 }, { ITEMSModsApplyParam, 240 },
	{ ITEMSModsApplyParam, 241 }, { ITEMSModsApplyParam, 242 }, { ITEMSModsApplyParam, 243 },
	{ ITEMSModsApplyParam, 244 }, { ITEMSModsApplyParam, 245 }, { ITEMSModsApplyParam, 246 },
	{ ITEMSModsApplyParam, 247 }, { ITEMSModsApplyParam, 248 }, { ITEMSModsApplyParam, 249 },
	{ ITEMSModsApplyParam, 250 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyParam, 252 },
	{ ITEMSModsApplyParam, 253 }, { ITEMSModsApplyStatSigned, 254 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyByTime, 268 }, { ITEMSModsApplyByTime, 269 }, { ITEMSModsApplyByTime, 270 },
	{ ITEMSModsApplyByTime, 271 }, { ITEMSModsApplyByTime, 272 }, { ITEMSModsApplyByTime, 273 },
	{ ITEMSModsApplyByTime, 274 }, { ITEMSModsApplyByTime, 275 }, { ITEMSModsApplyByTime, 276 },
	{ ITEMSModsApplyByTime, 277 }, { ITEMSModsApplyByTime, 278 }, { ITEMSModsApplyByTime, 279 },
	{ ITEMSModsApplyByTime, 280 }, { ITEMSModsApplyByTime, 281 }, { ITEMSModsApplyByTime, 282 },
	{ ITEMSModsApplyByTime, 283 }, { ITEMSModsApplyByTime, 284 }, { ITEMSModsApplyByTime, 285 },
	{ ITEMSModsApplyByTime, 286 }, { ITEMSModsApplyByTime, 287 }, { ITEMSModsApplyByTime, 288 },
	{ ITEMSModsApplyByTime, 289 }, { ITEMSModsApplyByTime, 290 }, { ITEMSModsApplyByTime, 291 },
	{ ITEMSModsApplyByTime, 292 }, { ITEMSModsApplyByTime, 293 }, { ITEMSModsApplyByTime, 294 },
	{ ITEMSModsApplyByTime, 295 }, { ITEMSModsApplyByTime, 296 }, { ITEMSModsApplyByTime, 297 },
	{ ITEMSModsApplyByTime, 298 }, { ITEMSModsApplyByTime, 299 }, { ITEMSModsApplyByTime, 300 },
	{ ITEMSModsApplyByTime, 301 }, { ITEMSModsApplyByTime, 302 }, { ITEMSModsApplyByTime, 303 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 },
	{ ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyNothing, -1 }, { ITEMSModsApplyIndestructible, -1 },
	{ ITEMSModsApplyChargedSkill, -1 },
};
static int sgnNumItemMods = arrsize(sgtItemModCall);

static void __fastcall ITEMSModsApplyProperty(int eMods, HUNIT hOwner, HUNIT hItem, void *pMods, int nIndex, DWORD nType, BOOL fRemove, PTITEMMODTXT ptProperty, DWORD nState, DWORD nFlag, HUNIT hParent)
{
#line 1698
	D2ASSERT(ptProperty);
	if (ptProperty->nModOffset != -1)
	{
#line 1700
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtItemModCall[ptProperty->nModOffset].pfnFunction), "sgtItemModCall[ptProperty->nModOffset].pfnFunction");
#line 1701
		D2ASSERT(ptProperty->nModOffset < sgnNumItemMods && ptProperty->nModOffset >= 0);
		sgtItemModCall[ptProperty->nModOffset].pfnFunction(eMods, hOwner, hItem, pMods, nIndex, nType, sgtItemModCall[ptProperty->nModOffset].nStatId, fRemove, nState, nFlag, hParent);
	}
}

static const DWORD sgcadwSetItemFlags[7] = { 64, 64, 8256, 8256, 8256, 8256, 8256 };
static const DWORD sgcadwSetItemStates[7] = { 0, 0, 161, 162, 163, 164, 165 };

void __stdcall ITEMSModsApply(int eMods, HUNIT hParent, HUNIT hItem, void *pMods, DWORD nType, BOOL fRemove)
{
	int i;
	int nMods;
	int nFirst;
	PTITEMMODTXT ptProperty;
	PTSETITEMINFO ptSetItemInfo;

#line 1711
	D2ASSERT(pMods);
	nMods = 0;
	switch (eMods)
	{
	case 0:
	case 2:
	case 5:
		nMods = 3;
		break;
	case 1:
		nMods = 2;
		break;
	case 3:
		nMods = 10;
		break;
	case 4:
		nFirst = nType * 7;
		if (ITEMSDataGetVersion(hItem) < 1)
			nMods = nFirst + 2;
		else
			nMods = nFirst + 7;
		ptSetItemInfo = ITEMSGetSetItemInfo(hItem);
#line 1774
		D2ASSERT(ptSetItemInfo);
		for (i = nFirst; i < nMods; i++)
		{
			ptProperty = ITEMSModsGetProperty(eMods, pMods, i, nType);
			ITEMSModsApplyProperty(eMods, NULL, hItem, pMods, i, nType, fRemove, ptProperty, ptSetItemInfo->add == 0 ? 0 : sgcadwSetItemStates[i - nFirst], ptSetItemInfo->add == 0 ? 64 : sgcadwSetItemFlags[i - nFirst], NULL);
		}
		return;
	}
	for (i = 0; i < nMods; i++)
	{
		ptProperty = ITEMSModsGetProperty(eMods, pMods, i, nType);
		if (ptProperty == NULL || ptProperty->nModOffset < 0)
			break;
		ITEMSModsApplyProperty(eMods, NULL, hItem, pMods, i, nType, fRemove, ptProperty, 0, 64, hParent);
	}
}

void __stdcall ITEMSModsCalcEtherealMods(HUNIT hItem)
{
	PTSTATLIST hStatsList;

#line 1820
	D2ASSERT(hItem);
	ITEMSDataSetFlags(hItem, 4194304, TRUE);
	hStatsList = StatsFindListByMask(hItem, 64);
	if (hStatsList == NULL)
	{
		hStatsList = StatsAllocList(hItem->dwMemPool, 64, 0, 4, hItem->dwId);
		StatsUnitLinkList(hItem, hStatsList);
	}
	if (ITEMSIsA(hItem, 45))
	{
		ITEMSModsSetBaseStats(hItem, 22);
		StatsListAddValue(hStatsList, 17, 50);
	}
	else
	{
		ITEMSModsSetBaseStats(hItem, 31);
		StatsListAddValue(hStatsList, 16, 50);
	}
}

BOOL __stdcall ITEMSCalculateRuneItemMods(HUNIT hOwner, HUNIT hItem, DWORD dwArg3)
{
	PTRUNESTXT ptRuneWord;
	PTSTATLIST hStatsList;
	PTITEMMODTXT ptProperty;
	int i;

	ptRuneWord = (PTRUNESTXT)ITEMSGetRuneWord(hOwner);
	if (ptRuneWord == NULL)
		return FALSE;
	hStatsList = StatsGetListWithStateOrFlag(hOwner, 167, 64);
	if (hStatsList != NULL)
		StatsUnitUnlinkList(hOwner, hStatsList);
	for (i = 0; i < 7; i++)
	{
		ptProperty = &ptRuneWord->t1[i];
		if (ptProperty->nModOffset < 0)
			break;
		ITEMSModsApplyProperty(6, hOwner, hItem, ptProperty, i, 0, FALSE, ptProperty, 167, 64, NULL);
	}
	return TRUE;
}

static const int sgcanSetItemCount[64] =
{
	0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
	1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
};

void __fastcall ITEMSModsApplySetBonuses(HUNIT hOwner, HUNIT hItem, DWORD nUnitState)
{
	PTSETITEMSTXT ptSetMods;
	PTITEMMODTXT ptProperty;
	DWORD dwItems;
	int nItems;
	int nBonuses;
	int i;

#line 1905
	D2ASSERT(nUnitState != UNIT_STATE_NONE);
	ptSetMods = ItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
	if (ptSetMods == NULL)
		return;
	dwItems = ITEMSGetSetCompletionRecord(hOwner, hItem, TRUE);
	nItems = dwItems >= 64 ? 0 : sgcanSetItemCount[dwItems];
	i = 42;
	nBonuses = min(nItems, ptSetMods->numitems - 1);
	for (; i - 41 < nBonuses; i++)
	{
		ptProperty = ITEMSModsGetSetProperty(ptSetMods, i);
		if (ptProperty->nModOffset >= 0)
			ITEMSModsApplyProperty(4, hOwner, hItem, ptSetMods, i, 0, FALSE, ptProperty, nUnitState, 0, NULL);
	}
	if (nItems >= ptSetMods->numitems)
	{
		for (i = 46; i < MAX_SETITEM_PROPERTIES; i++)
		{
			ptProperty = ITEMSModsGetSetProperty(ptSetMods, i);
			if (ptProperty->nModOffset < 0)
				break;
			ITEMSModsApplyProperty(4, hOwner, hItem, ptSetMods, i, 0, FALSE, ptProperty, nUnitState, 0, NULL);
		}
	}
}

void __stdcall ITEMSModsApplySetProperties(HUNIT hOwner, HUNIT hItem, PTSETITEMSTXT ptSetMods)
{
}

int __stdcall ITEMSModsGetStatId(int nOffset)
{
#line 1968
	D2ASSERT(nOffset < sgnNumItemMods);
#line 1969
	D2ASSERT(nOffset != -1);
	return sgtItemModCall[nOffset].nStatId;
}

struct ITEMMODSREC3
{
	BYTE ab[10];
};
typedef struct ITEMMODSREC3 ITEMMODSREC3, *PTITEMMODSREC3;

BOOL __stdcall ITEMSModsTestMagicFits(HUNIT hItem, PTMAGICAFFIXTXT ptMod)
{
	int i;

	if (ITEMSDataGetVersion(hItem) < 100)
	{
		if (ITEMSGetTypeStackable(hItem))
			return FALSE;
		if (ITEMSGetTypeThrowable(hItem))
			return FALSE;
	}
	if (!ITEMSGetTypeHasInv(hItem) || ITEMSGetTypeGemSockets(hItem) <= 0)
	{
		if (sgtItemModCall[ptMod->mod[0].nModOffset].nStatId == 194)
			return FALSE;
	}
	for (i = 0; i < 5; i++)
	{
		if (ptMod->etype[i] <= 0)
			break;
		if (ITEMSIsA(hItem, ptMod->etype[i]))
			return FALSE;
	}
	for (i = 0; i < 7; i++)
	{
		if (ptMod->itype[i] <= 0)
			break;
		if (ITEMSIsA(hItem, ptMod->itype[i]))
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall ITEMSModsTestRareFits(HUNIT hItem, PTRAREAFFIXTXT ptMod)
{
	int i;

	if (ITEMSDataGetVersion(hItem) < 100)
	{
		if (ITEMSGetTypeStackable(hItem))
			return FALSE;
		if (ITEMSGetTypeThrowable(hItem))
			return FALSE;
	}
	if (ptMod->version > ITEMSDataGetVersion(hItem))
		return FALSE;
	for (i = 0; i < 4; i++)
	{
		if (ptMod->etype[i] <= 0)
			break;
		if (ITEMSIsA(hItem, ptMod->etype[i]))
			return FALSE;
	}
	for (i = 0; i < 7; i++)
	{
		if (ptMod->itype[i] <= 0)
			break;
		if (ITEMSIsA(hItem, ptMod->itype[i]))
			return TRUE;
	}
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

	dwId = ITEMSGetType((HUNIT)dwItem);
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

void __stdcall ITEMSModsApplyAffixProperty(HUNIT hItem, PTITEMMODTXT ptProperty, BOOL fExpansion)
{
	PTMAGICAFFIXTXT ptAffix;
	PTMAGICAFFIXTXT ptFound;
	PTMAGICAFFIXTXT ptMod;
	PTITEMMODTXT ptAffixProperty;
	int nPrefix;
	int nSuffix;
	MAGICITEMMODSDATATBLDESC *ptAffixTbl;
	int nAffixes;
	int nGroup;
	int i;
	int j;
	int k;

#line 2225
	D2ASSERT(hItem);
	ptAffixTbl = ItemTblsGetMagicAffixDesc();
	nAffixes = ptAffixTbl->nSize;
	ptFound = NULL;
	nGroup = -1;
	j = 0;
	while (j < nAffixes && ptFound == NULL)
	{
		ptMod = ItemTblsGetMagicAffix(j);
		if (fExpansion)
		{
			if (ptMod->version < 100)
			{
				j++;
				continue;
			}
		}
		else if (ptMod->version >= 100)
		{
			j++;
			continue;
		}
		for (k = 0; k < MAX_MAGICITEM_PROPERTIES; k++)
		{
			if (ITEMSModsGetMagicProperty(ptMod, k)->nModOffset == ptProperty->nModOffset)
			{
				ptFound = ptMod;
				nGroup = ptMod->group;
				break;
			}
		}
		j++;
	}
	for (i = 0; i < MAX_MAGICITEM_PROPERTIES; i++)
	{
		nSuffix = (int)ITEMSDataGetMagicSuffixAt(hItem, i);
		nPrefix = (int)ITEMSDataGetMagicPrefixAt(hItem, i);
		if (nSuffix != -1)
		{
			ptAffix = ItemTblsGetMagicAffix(nSuffix);
			if (ptFound != NULL && ptAffix != NULL)
			{
				for (k = 0; k < MAX_MAGICITEM_PROPERTIES; k++)
				{
					ptAffixProperty = ITEMSModsGetMagicProperty(ptAffix, k);
					if (nGroup != -1 && nGroup == ptAffix->group)
					{
						ptProperty->nModOffset = ptAffixProperty->nModOffset;
						ptProperty->param = ptAffixProperty->param;
					}
				}
			}
			if (ptFound == NULL && ptAffix != NULL && ptProperty->nModOffset == 104 && ptAffix->group == 125)
			{
				ptAffixProperty = ITEMSModsGetMagicProperty(ptAffix, 0);
				if (ptAffixProperty != NULL)
				{
					ptProperty->nModOffset = ptAffixProperty->nModOffset;
					ptProperty->param = ptAffixProperty->param;
				}
			}
		}
		if (nPrefix != -1)
		{
			ptAffix = ItemTblsGetMagicAffix(nPrefix);
			if (ptFound != NULL && ptAffix != NULL)
			{
				for (k = 0; k < MAX_MAGICITEM_PROPERTIES; k++)
				{
					ptAffixProperty = ITEMSModsGetMagicProperty(ptAffix, k);
					if (nGroup != -1 && nGroup == ptAffix->group)
					{
						ptProperty->nModOffset = ptAffixProperty->nModOffset;
						ptProperty->param = ptAffixProperty->param;
					}
				}
			}
			if (ptFound == NULL && ptAffix != NULL && ptProperty->nModOffset == 104 && ptAffix->group == 125)
			{
				ptAffixProperty = ITEMSModsGetMagicProperty(ptAffix, 0);
				if (ptAffixProperty != NULL)
				{
					ptProperty->nModOffset = ptAffixProperty->nModOffset;
					ptProperty->param = ptAffixProperty->param;
				}
			}
		}
	}
	ITEMSModsApplyProperty(7, NULL, hItem, ptProperty, 0, 0, FALSE, ptProperty, 0, 64, NULL);
}
