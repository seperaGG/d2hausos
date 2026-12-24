#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Stats\\Stats.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"
#include "../UNITS/UnitsLocal.h"
#include "../PATH/PathLocal.h"
struct STATCONTAINER
{
 	BYTE	unobserved_0[76];
 	int	nNum;
};

static void __fastcall StatsListSetValue(PTSTATLIST ptStatsList, int eStat, int nValue, BOOL fAdd, BOOL fGlobal);
static int __fastcall StatsListGetValueIndexed(PTSTATLIST ptList, int eStat, int nIndex, DWORD dwMask);
static int __fastcall StatsGetChainValue(STATS_STRUCT *ptStats, int eStat, PTSTATLIST ptList);
static void __fastcall StatsBuildExportList(HUNIT hOwner, HUNIT hItem, STATS_STRUCT *ptStats, BOOL fNoDamage);
static void __fastcall StatsListFreeBlocks(PTSTATLIST ptList);



void __stdcall StatsListAddValue(PTSTATLIST ptStatsList, int eStat, int nValue)
{
	StatsListSetValue(ptStatsList, eStat, nValue, TRUE, FALSE);
}

static STATENTRY * __fastcall StatsListFindEntry(PTSTATLIST ptList, int eStat, int nIndex, DWORD dwMask)
{
	STATBLOCK *ptContainer;
	int i;

	if (!dwMask)
	{
		nIndex = eStat / 32;
		dwMask = 1 << (eStat - nIndex * 32);
	}
	if (!(ptList->dwPresenceBits[nIndex] & dwMask))
		return NULL;
	for (ptContainer = &ptList->tBlock0; ptContainer; ptContainer = ptContainer->ptNext)
	{
		for (i = 0; i < ptContainer->nNum; i++)
		{
			if ((int)ptContainer->atEntries[i].dwStatId == eStat)
				return &ptContainer->atEntries[i];
		}
	}
	return NULL;
}

static STATENTRY *StatsListAppendEntry(PTSTATLIST ptStatsList, int eStat, int nValue)
{
	STATBLOCK *ptContainer;
	STATENTRY *ptEntry;
	unsigned i;

	ptContainer = &ptStatsList->tBlock0;
	while (ptContainer->ptNext != NULL && ptContainer->nNum == 15)
		ptContainer = ptContainer->ptNext;
	if (ptContainer->nNum == 15)
	{
		if (ptContainer->ptNext != NULL)
		{
			ptContainer = ptContainer->ptNext;
#line 120
			D2WARN(! ptContainer->nNum);
		}
		else
		{
#line 122
			ptContainer->ptNext = (STATBLOCK *)D2ALLOCPOOL(ptStatsList->dwMemPool, sizeof(STATBLOCK));
			ptContainer = ptContainer->ptNext;
			for (i = 0; i < sizeof(STATBLOCK) / sizeof(DWORD); i++)
				((DWORD *)ptContainer)[i] = 0;
		}
	}
	ptEntry = &ptContainer->atEntries[ptContainer->nNum];
	ptEntry->dwStatId = eStat;
	ptEntry->dwValue = nValue;
	ptContainer->nNum++;
	return ptEntry;
}

static void __fastcall StatsListSetValue(PTSTATLIST ptStatsList, int eStat, int nValue, BOOL fAdd, BOOL fGlobal)
{
	int nIndex;
	DWORD dwMask;
	STATENTRY *ptEntry;

#line 141
	D2WARN(ptStatsList);
#line 142
	D2WARN(eStat != STATS_NONE);
	if (fAdd && !nValue)
		return;

	nIndex = eStat / 32;
	dwMask = 1 << (eStat - nIndex * 32);
	ptEntry = StatsListFindEntry(ptStatsList, eStat, nIndex, dwMask);
	if (ptEntry != NULL)
	{
		if (fAdd)
			ptEntry->dwValue += nValue;
		else
			ptEntry->dwValue = nValue;
	}
	else
	{
		ptStatsList->dwPresenceBits[nIndex] |= dwMask;
		StatsListAppendEntry(ptStatsList, eStat, nValue);
	}

	if (fGlobal)
	{
		ptStatsList->ptStats->adwChangedStats[nIndex] |= dwMask;
		ptStatsList->ptStats->dwChangedStatsFlag = 1;
	}
#line 169
	D2WARN(fGlobal || !ptStatsList->ptStats || (&(ptStatsList->ptStats->tGlobalList) != ptStatsList));
}

void __stdcall StatsListSetValueA(PTSTATLIST ptStatsList, int eStat, int nValue)
{
	StatsListSetValue(ptStatsList, eStat, nValue, FALSE, FALSE);
}

void __stdcall StatsListSetValueB(PTSTATLIST ptStatsList, int eStat, int nValue)
{
	StatsListSetValue(ptStatsList, eStat, nValue, FALSE, FALSE);
}

void __stdcall StatsUnitSetValue(HUNIT hUnit, int eStat, int nValue)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 198
	D2WARN(ptStats);
	StatsListSetValue(&ptStats->tGlobalList, eStat, nValue, FALSE, TRUE);
}

void __stdcall StatsUnitAddValue(HUNIT hUnit, int eStat, int nValue)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 207
	D2WARN(ptStats);
	StatsListSetValue(&ptStats->tGlobalList, eStat, nValue, TRUE, TRUE);
}

int __stdcall StatsUnitGetBaseValue(HUNIT hUnit, int eStat)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 217
	D2WARN(ptStats);
	return StatsListGetValueIndexed(&ptStats->tGlobalList, eStat, 0, 0);
}

int __stdcall StatsUnitGetValue(HUNIT hUnit, int eStat)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList;
	int nIndex;
	DWORD dwMask;
	int nSum;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return 0;
#line 256
	D2WARN(eStat != STATS_NONE);
	D2WARN(eStat != STATS_MAXHP);
	D2WARN(eStat != STATS_MAXMANA);
	D2WARN(eStat != STATS_MAXSTAMINA);
	D2WARN(eStat != STATS_MAXDURABILITY);
	nIndex = eStat / 32;
	dwMask = 1 << (eStat - nIndex * 32);
	nSum = 0;
	for (ptList = ptStats->ptList; ptList != NULL; ptList = ptList->ptNext)
		nSum += StatsListGetValueIndexed(ptList, eStat, nIndex, dwMask);
	return nSum;
}

DWORD __stdcall StatsContainerGetEntry(STATCONTAINER *ptContainer, int nIndex)
{
#line 273
	D2WARN(ptContainer->nNum);
#line 274
	D2WARN(nIndex < ptContainer->nNum);
	return *(DWORD *)((BYTE *)ptContainer + 84 + nIndex * 8);
}

int __stdcall StatsGetTotalValue(HUNIT hUnit, int nStat)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 283
	D2WARN(ptStats);
	return StatsGetChainValue(ptStats, nStat, NULL);
}

int __stdcall StatsUnitGetBonusValue(HUNIT hUnit, int eStat)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 292
	D2WARN(ptStats);
	if (!(ptStats->tGlobalList.ptNext == NULL)) {
		return StatsGetChainValue(ptStats, eStat, ptStats->tGlobalList.ptNext); }
	return 0;
}

DWORD __stdcall StatsListGetValueA(PTSTATLIST ptStatsList, int nStat)
{
	STATBLOCK *ptBlock;
	int nWord;
	DWORD dwBit;
	int i;
	struct STATENTRY *ptEntry;

#line 304
	D2WARN(ptStatsList);
	nWord = nStat / 32;
	dwBit = 1u << (nStat - nWord * 32);
	if (!(ptStatsList->dwPresenceBits[nWord] & dwBit))
		return 0;
	for (ptBlock = &ptStatsList->tBlock0; ptBlock != NULL; ptBlock = ptBlock->ptNext)
	{
		for (i = 0; i < (int)ptBlock->nNum; i++)
		{
			if ((int)ptBlock->atEntries[i].dwStatId == nStat)
			{
				ptEntry = &ptBlock->atEntries[i];
				if (ptEntry == NULL)
					return 0;
				return ptEntry->dwValue;
			}
		}
	}
	return 0;
}

void __stdcall StatsSetListEndFrame(PTSTATLIST ptStatsList, DWORD dwValue)
{
#line 313
	D2WARN(ptStatsList);
	ptStatsList->dwExpiry = dwValue;
}

void __stdcall StatsSetListRemoveCallback(PTSTATLIST ptStatsList, PFNSTATLISTREMOVED pfnRemove)
{
#line 323
	D2WARN(ptStatsList);
	ptStatsList->pfnRemoveCallback = pfnRemove;
	if (pfnRemove != NULL)
	{
#line 328
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnRemove), "pfnRemove");
	}
}

void __stdcall StatsListReset(PTSTATLIST ptList)
{
	STATBLOCK *ptBlock;

	if (!ptList)
		return;
#line 341
	D2WARN(!ptList->ptStats || &(ptList->ptStats->tGlobalList) != ptList);
	for (ptBlock = &ptList->tBlock0; ptBlock != NULL; ptBlock = ptBlock->ptNext)
		ptBlock->nNum = 0;
	memset(ptList->dwPresenceBits, 0, sizeof(ptList->dwPresenceBits));
}

PTSTATLIST __stdcall StatsAllocList(DWORD dwPool, DWORD dwFlags, DWORD dwExpiry, DWORD dwSourceType, DWORD dwSourceId)
{
	PTSTATLIST ptList;
	unsigned i;

#line 672
	ptList = (PTSTATLIST)D2ALLOCPOOL(dwPool, sizeof(STATLIST));
	for (i = 0; i < sizeof(STATLIST) / sizeof(DWORD); i++)
		((DWORD *)ptList)[i] = 0;
	ptList->dwSourceType = dwSourceType;
	ptList->dwSourceId = dwSourceId;
	ptList->dwFlags = dwFlags;
	ptList->dwExpiry = dwExpiry;
	ptList->dwMemPool = dwPool;
	return ptList;
}

DWORD __stdcall StatsGetListSourceType(PTSTATLIST ptList)
{
#line 687
	D2WARN(ptList);
	return ptList->dwSourceType;
}

DWORD __stdcall StatsGetListSourceId(PTSTATLIST ptList)
{
#line 696
	D2WARN(ptList);
	return ptList->dwSourceId;
}

DWORD __stdcall StatsGetListEndFrame(PTSTATLIST ptList)
{
#line 705
	D2WARN(ptList);
	return ptList->dwExpiry;
}

void __stdcall StatsSetListState(PTSTATLIST ptList, DWORD dwValue)
{
#line 714
	D2WARN(ptList);
	ptList->dwState = dwValue;
}

DWORD __stdcall StatsGetListState(PTSTATLIST ptList)
{
#line 723
	D2WARN(ptList);
	return ptList->dwState;
}

PTSTATLIST __stdcall StatsFindListByState(HUNIT hUnit, DWORD dwKey)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList;

	ptStats = hUnit->ptStats;
#line 732
	D2WARN(ptStats);
	for (ptList = ptStats->ptList; ptList != NULL; ptList = ptList->ptNext)
	{
		if (ptList->dwState == dwKey)
			return ptList;
	}
	for (ptList = ptStats->ptListsEx; ptList != NULL; ptList = ptList->ptNext)
	{
		if (ptList->dwState == dwKey)
			return ptList;
	}
	return NULL;
}

PTSTATLIST __stdcall StatsFindListByMask(HUNIT hUnit, DWORD dwMask)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return NULL;
	if (dwMask & 8192)
	{
		ptList = ptStats->ptListsEx;
		dwMask &= ~8192;
	}
	else
		ptList = ptStats->ptList;
	while (ptList != NULL)
	{
		if (ptList->dwFlags & dwMask)
			return ptList;
		ptList = ptList->ptNext;
	}
	return NULL;
}

PTSTATLIST __stdcall StatsGetListWithStateOrFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 785
	D2WARN(ptStats);
	if (dwState)
		return StatsFindListByState(hUnit, dwState);
	return StatsFindListByMask(hUnit, dwFlag);
}

PTSTATLIST __stdcall StatsGetListWithStateAndFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList;

	ptStats = hUnit->ptStats;
#line 798
	D2WARN(ptStats);
	if (dwFlag & 8192)
	{
		ptList = ptStats->ptListsEx;
		dwFlag &= ~8192;
	}
	else
		ptList = ptStats->ptList;
	while (ptList != NULL)
	{
		if (ptList->dwState == dwState && (!dwFlag || (ptList->dwFlags & dwFlag)))
			return ptList;
		ptList = ptList->ptNext;
	}
	return NULL;
}

void __stdcall StatsListFree(PTSTATLIST ptList)
{
#line 837
	D2WARN(ptList);
	StatsListFreeBlocks(ptList);
#line 841
	D2FREEPOOL(ptList->dwMemPool, ptList);
}

void __stdcall StatsUnitUnlinkList(HUNIT hUnit, PTSTATLIST ptListVictim)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptListCurr;
	PTSTATLIST *pptHead;

#line 873
	D2WARN(ptListVictim);
	ptStats = hUnit->ptStats;
#line 876
	D2WARN(ptStats);
#line 878
	D2WARN(&(ptListVictim->ptStats->tGlobalList) != ptListVictim);
	if (ptListVictim->dwFlags & 8192)
		pptHead = &ptStats->ptListsEx;
	else
		pptHead = &ptStats->ptList;
	ptListCurr = *pptHead;
	if (ptListCurr != NULL)
	{
		if (ptListCurr != ptListVictim)
		{
			while (ptListCurr->ptNext != ptListVictim)
				ptListCurr = ptListCurr->ptNext;
#line 896
			D2WARN(ptListCurr);
			ptListCurr->ptNext = ptListVictim->ptNext;
		}
		else
			*pptHead = ptListCurr->ptNext;
	}
	ptListVictim->ptStats = NULL;
	ptListVictim->ptNext = NULL;
	if (ptListVictim->pfnRemoveCallback != NULL)
	{
#line 908
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptListVictim->pfnRemoveCallback), "ptListVictim->pfnRemove");
		ptListVictim->pfnRemoveCallback(hUnit, ptListVictim->dwState);
	}
}

void __stdcall StatsUnitLinkList(HUNIT hUnit, PTSTATLIST ptList)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST *pptHead;

#line 918
	D2WARN(ptList);
	ptStats = hUnit->ptStats;
#line 921
	D2WARN(ptStats);
#line 923
	D2WARN(ptList);
#line 924
	D2WARN(ptList->ptNext == NULL);
	ptList->ptStats = ptStats;
	if ((BYTE)ptList->dwFlags & 4)
		ptStats->dwFlags |= 2;
	if (ptList->dwFlags & 8192)
		pptHead = &ptStats->ptListsEx;
	else
		pptHead = &ptStats->ptList;
	if (*pptHead != NULL)
	{
		ptList->ptNext = (*pptHead)->ptNext;
		(*pptHead)->ptNext = ptList;
	}
	else
	{
		ptList->ptNext = NULL;
		*pptHead = ptList;
	}
}

BOOL __stdcall StatsChangeSetInactiveFlag(HUNIT hUnit, DWORD dwState, BOOL fSet)
{
	PTSTATLIST ptList;

	if (dwState)
	{
		ptList = StatsFindListByState(hUnit, dwState);
		if (ptList)
		{
			if (fSet)
			{
				if (!(ptList->dwFlags & 8192))
				{
					StatsUnitUnlinkList(hUnit, ptList);
					ptList->dwFlags |= 8192;
					StatsUnitLinkList(hUnit, ptList);
					return TRUE;
				}
			}
			else if (ptList->dwFlags & 8192)
			{
				StatsUnitUnlinkList(hUnit, ptList);
				ptList->dwFlags &= ~8192;
				StatsUnitLinkList(hUnit, ptList);
				return TRUE;
			}
		}
	}
	return FALSE;
}

void __stdcall StatsUnitFreeLists(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList, ptNext;

	ptStats = hUnit->ptStats;
#line 989
	D2WARN(ptStats);
#line 990
	D2WARN(! (ptStats->dwFlags & STATS_MODIFYING_MASK));
	for (ptList = ptStats->ptList; ptList != NULL; ptList = ptNext)
	{
		ptNext = ptList->ptNext;
		if (ptList->dwSourceType != UNIT_ITEM && !(ptList->dwFlags & 385) && !StatsUnitTestStateKept(hUnit, (int)ptList->dwState) && ptList != &ptStats->tGlobalList)
		{
			StatsUnitUnlinkList(hUnit, ptList);
			StatsListFree(ptList);
		}
	}
}

void __stdcall StatsUnitClearFieldEc(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return;
	if (!ptStats->dwChangedStatsFlag)
		return;
	memset(ptStats->adwChangedStats, 0, sizeof(ptStats->adwChangedStats));
	ptStats->dwChangedStatsFlag = 0;
}


static void StatsCallChangeFunction(HUNIT hUnit, int eStat, int nValue, DWORD dwArg, PFNSTATCHANGE pfnChangeFunction)
{
#line 1035
	D2WARN(pfnChangeFunction);
	pfnChangeFunction(hUnit, eStat, nValue, dwArg);
}

void __stdcall StatsUnitCallChanged(HUNIT hUnit, DWORD dwArg, int eStat, PFNSTATCHANGE pfnChangeFunction)
{
	STATS_STRUCT *ptStats;
	int nIndex;
	DWORD dwMask;

	ptStats = hUnit->ptStats;
#line 1044
	D2WARN(ptStats);
	if (!ptStats->dwChangedStatsFlag)
		return;
	nIndex = eStat / 32;
	dwMask = 1 << (eStat - nIndex * 32);
	if (!(ptStats->adwChangedStats[nIndex] & dwMask))
		return;
	StatsCallChangeFunction(hUnit, eStat, StatsListGetValueIndexed(&ptStats->tGlobalList, eStat, nIndex, dwMask), dwArg, pfnChangeFunction);
}

void __stdcall StatsUnitCallChangedAll(HUNIT hUnit, DWORD dwArg, PFNSTATCHANGE pfnChangeFunction)
{
	STATS_STRUCT *ptStats;
	int eStat;
	int nIndex;
	DWORD dwMask;

	ptStats = hUnit->ptStats;
	for (eStat = 0; eStat < 16; eStat++)
	{
		switch (eStat)
		{
		case 6:
		case 8:
		case 10:
		case 13:
		case 14:
			continue;
		}
		nIndex = eStat / 32;
		dwMask = 1 << (eStat - nIndex * 32);
		if (ptStats->adwChangedStats[nIndex] & dwMask)
			StatsCallChangeFunction(hUnit, eStat, StatsListGetValueIndexed(&ptStats->tGlobalList, eStat, nIndex, dwMask), dwArg, pfnChangeFunction);
	}
}

void __stdcall StatsUnitClampToMax(HUNIT hUnit)
{
	int nValue, nMax;

	if (!hUnit->ptStats)
		return;

	nValue = StatsUnitGetValue(hUnit, 10);
	nMax = StatsUnitCalcMaxStamina(hUnit);
	if (nValue > nMax)
		StatsUnitAddValue(hUnit, 10, nMax - nValue);

	nValue = StatsUnitGetValue(hUnit, 8);
	nMax = StatsUnitCalcMaxMana(hUnit);
	if (nValue > nMax)
		StatsUnitAddValue(hUnit, 8, nMax - nValue);

	nValue = StatsUnitGetValue(hUnit, 6);
	nMax = StatsUnitCalcMaxHp(hUnit);
	if (nValue > nMax)
		StatsUnitAddValue(hUnit, 6, nMax - nValue);
}

static int __fastcall StatsListGetValueIndexed(PTSTATLIST ptList, int eStat, int nIndex, DWORD dwMask)
{
	STATENTRY *ptEntry;

	ptEntry = StatsListFindEntry(ptList, eStat, nIndex, dwMask);
	return ptEntry ? ptEntry->dwValue : 0;
}

static int __fastcall StatsGetChainValue(STATS_STRUCT *ptStats, int eStat, PTSTATLIST ptList)
{
	int nIndex;
	DWORD dwMask;
	int nSum;

	nIndex = eStat / 32;
	dwMask = 1 << (eStat - nIndex * 32);
	nSum = 0;
	if (!ptList)
		ptList = ptStats->ptList;
	for ( ; ptList; ptList = ptList->ptNext)
		nSum += StatsListGetValueIndexed(ptList, eStat, nIndex, dwMask);
	return nSum;
}

void __stdcall StatsUnitFreeStateLists(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList, ptNext;

	ptStats = hUnit->ptStats;
	if (!ptStats || !(ptStats->dwFlags & 2))
		return;
	for (ptList = ptStats->ptList; ptList != NULL; ptList = ptNext)
	{
		ptNext = ptList->ptNext;
		if ((BYTE)ptList->dwFlags & 4)
		{
			if (ptList->dwState)
				StatsUnitSetActiveStateBit(hUnit, ptList->dwState, FALSE);
			StatsUnitUnlinkList(hUnit, ptList);
			StatsListFree(ptList);
		}
	}
	ptStats->dwFlags &= ~2;
}

void __stdcall StatsUnitExpireLists(HUNIT hUnit, int nFrame)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList, ptNext;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return;
	if (nFrame)
	{
		for (ptList = ptStats->ptList; ptList != NULL; ptList = ptNext)
		{
			ptNext = ptList->ptNext;
			if (((BYTE)ptList->dwFlags & 2) && (int)ptList->dwExpiry <= nFrame)
			{
				StatsUnitUnlinkList(hUnit, ptList);
				StatsListFree(ptList);
			}
		}
	}
	else
	{
		for (ptList = ptStats->ptList; ptList != NULL; ptList = ptNext)
		{
			ptNext = ptList->ptNext;
			if ((BYTE)ptList->dwFlags & 2)
			{
				ptList->dwExpiry--;
				if ((int)ptList->dwExpiry <= 0)
				{
					StatsUnitUnlinkList(hUnit, ptList);
					StatsListFree(ptList);
				}
			}
		}
	}
}

void __stdcall StatsUnitApplyDye(HUNIT hCloth, HUNIT hDye, int nMode)
{
	STATS_STRUCT *ptDyeStats;
	BYTE bCategory;

	ptDyeStats = hDye->ptStats;
#line 1169
	D2WARN(ptDyeStats);
#line 1171
	D2WARN(hCloth);
#line 1173
	D2WARN(! (ptDyeStats->dwFlags & STATS_MODIFYING_MASK));
	if (hDye->eType == UNIT_ITEM)
	{
		bCategory = ITEMSGetCategory(hDye);
		if (bCategory == 11 || bCategory == 12)
			return;
	}
	if (!(ptDyeStats->dwFlags & STATS_EXPORT_MASK))
	{
		ptDyeStats->dwFlags |= STATS_EXPORT_MASK;
		if (ptDyeStats->ptExportList == NULL)
			ptDyeStats->ptExportList = StatsAllocList(hDye->dwMemPool, 0, 0, hDye->eType, hDye->dwId);
		ptDyeStats->ptExportList->dwFlags |= 256;
	}
	if (nMode == 0)
		ptDyeStats->ptExportList->dwFlags |= 1024;
	else
		ptDyeStats->ptExportList->dwFlags &= ~1024;
	StatsBuildExportList(hCloth, hDye, ptDyeStats, nMode == 0);
	StatsUnitLinkList(hCloth, ptDyeStats->ptExportList);
	ptDyeStats->hCloth = hCloth;
	ptDyeStats->dwFlags |= STATS_MODIFYING_MASK;
}

static int __fastcall StatsGetCombinedValue(STATS_STRUCT *ptStats, int eStat, int ePercentStat, BOOL fExport)
{
	int nPercent;
	int nBase;
	int nExport;
	int nBonus;

#line 357
	D2ASSERT(ptStats);
	nPercent = StatsGetChainValue(ptStats, ePercentStat, NULL);
	nBase = StatsListGetValueIndexed(&ptStats->tGlobalList, eStat, 0, 0);
	if (fExport)
		nExport = StatsListGetValueIndexed(ptStats->ptExportList, eStat, 0, 0) - nBase;
	else
		nExport = 0;
	nBonus = 0;
	if (ptStats->tGlobalList.ptNext != NULL)
		nBonus = StatsGetChainValue(ptStats, eStat, ptStats->tGlobalList.ptNext);
	nBonus = nPercent * nBase / 100 + nBonus + nExport + nBase;
	return nBonus;
}

#define NUM_EXPORT_STATS 326

struct STATEXPORT
{
	int eStat;
	int eTarget;
	int nValue;
};

static __inline void StatsExportAttribute(HUNIT hOwner, STATS_STRUCT *ptStats, int eStat, int nValue)
{
	PTCHARSTATSTXT ptCharStats;

	switch (eStat)
	{
	case 1:
		if (hOwner != NULL && hOwner->eType == UNIT_PLAYER)
		{
			ptCharStats = DataTblsGetCharStats(hOwner->dwClassId);
			StatsListSetValue(ptStats->ptExportList, STATS_MAXMANA, ptCharStats->ManaPerMagic * nValue << 6, TRUE, FALSE);
		}
		break;
	case 3:
		if (hOwner != NULL)
		{
			if (hOwner->eType == UNIT_PLAYER)
			{
				ptCharStats = DataTblsGetCharStats(hOwner->dwClassId);
				StatsListSetValue(ptStats->ptExportList, STATS_MAXHP, ptCharStats->LifePerVitality * nValue << 6, TRUE, FALSE);
				StatsListSetValue(ptStats->ptExportList, STATS_MAXSTAMINA, ptCharStats->StaminaPerVitality * nValue << 6, TRUE, FALSE);
			}
			else if (hOwner->eType == UNIT_MONSTER)
				StatsListSetValue(ptStats->ptExportList, STATS_MAXHP, nValue * 2, TRUE, FALSE);
		}
		break;
	}
}

static void __fastcall StatsBuildExportList(HUNIT hOwner, HUNIT hItem, STATS_STRUCT *ptStats, BOOL fNoDamage)
{
	struct STATEXPORT atExports[NUM_EXPORT_STATS];
	PTSTATLIST ptList;
	STATBLOCK *ptBlock;
	STATENTRY *ptEntry;
	PTITEMSTATCOSTTXT ptCost;
	unsigned nExports;
	int i;
	int eStat, eTarget, nValue, nPeriod;

#line 396
	D2WARN(ptStats);
#line 397
	D2WARN(ptStats->dwFlags & STATS_EXPORT_MASK);
#line 398
	D2WARN(ptStats->ptExportList);
	StatsListReset(ptStats->ptExportList);
	nExports = 0;
	for (ptList = ptStats->ptList; ptList != NULL; ptList = ptList->ptNext)
	{
		for (ptBlock = &ptList->tBlock0; ptBlock != NULL; ptBlock = ptBlock->ptNext)
		{
			for (i = 0; i < ptBlock->nNum; i++)
			{
				eStat = (int)ptBlock->atEntries[i].dwStatId;
				ptCost = ItemTblsGetItemStatCost(eStat);
				if (fNoDamage && ptCost->damagerelated)
					continue;
				nValue = (int)ptBlock->atEntries[i].dwValue;
				if (nValue > 0 && ptCost->target_stat >= 0)
				{
					if ((ptCost->percent || ptCost->bytime || ptCost->perlevel) && hOwner != NULL && hOwner->eType == UNIT_ITEM)
					{
						StatsListSetValue(ptStats->ptExportList, eStat, nValue, TRUE, FALSE);
						continue;
					}
					switch (eStat)
					{
					case 16:
						if (hItem != NULL && hItem->eType == UNIT_ITEM && !ITEMSIsA(hItem, 50))
						{
							StatsListSetValue(ptStats->ptExportList, eStat, nValue, TRUE, FALSE);
							continue;
						}
						break;
					case 17:
					case 18:
						if (hItem != NULL && hItem->eType == UNIT_ITEM && !ITEMSIsA(hItem, 45))
						{
							StatsListSetValue(ptStats->ptExportList, eStat, nValue, TRUE, FALSE);
							continue;
						}
						break;
					}
					atExports[nExports].eStat = eStat;
					atExports[nExports].nValue = nValue;
					eTarget = ptCost->target_stat;
					atExports[nExports].eTarget = eTarget;
					nExports++;
					switch (eStat)
					{
					case 21:
						atExports[nExports].eStat = 23;
						atExports[nExports].eTarget = 23;
						atExports[nExports].nValue = nValue;
						nExports++;
						break;
					case 22:
						atExports[nExports].eStat = 24;
						atExports[nExports].eTarget = 24;
						atExports[nExports].nValue = nValue;
						nExports++;
						break;
					}
					switch (eTarget)
					{
					case 21:
						atExports[nExports].eStat = eStat;
						atExports[nExports].eTarget = 23;
						atExports[nExports].nValue = nValue;
						nExports++;
						break;
					case 22:
						atExports[nExports].eStat = eStat;
						atExports[nExports].eTarget = 24;
						atExports[nExports].nValue = nValue;
						nExports++;
						break;
					}
				}
				else
					StatsListSetValue(ptStats->ptExportList, eStat, nValue, TRUE, FALSE);
				StatsExportAttribute(hOwner, ptStats, eStat, nValue);
			}
		}
	}
	while (nExports--)
	{
		eStat = atExports[nExports].eStat;
		nValue = atExports[nExports].nValue;
		eTarget = atExports[nExports].eTarget;
		ptCost = ItemTblsGetItemStatCost(eStat);
		if (ptCost->perlevel)
		{
			if (hOwner == NULL)
				continue;
			nValue = StatsUnitGetValue(hOwner, 12) * nValue >> ptCost->perlevelshift;
		}
		else if (ptCost->bytime)
		{
			if (hOwner == NULL || !hOwner->hAct)
				continue;
			nPeriod = EnvGetCycleValue((struct ACT *)hOwner->hAct);
			nValue = ITEMSUnpackByTime(nValue, nPeriod, NULL, NULL, NULL);
		}
		if (ptCost->percent)
		{
			ptEntry = StatsListFindEntry(ptStats->ptExportList, eTarget, 0, 0);
			if (ptEntry == NULL)
				continue;
			ptEntry->dwValue = StatsGetCombinedValue(ptStats, eTarget, eStat, FALSE);
			ptStats->dwChangedStatsFlag = 1;
		}
		else
		{
			StatsListSetValue(ptStats->ptExportList, eTarget, nValue, TRUE, FALSE);
			StatsExportAttribute(hOwner, ptStats, eTarget, nValue);
		}
	}
}

void __stdcall StatsUnitRemoveDye(HUNIT hCloth, HUNIT hDye)
{
	STATS_STRUCT *ptDyeStats;

	ptDyeStats = hDye->ptStats;
#line 1215
	D2WARN(ptDyeStats);
	if (ptDyeStats->dwFlags & STATS_MODIFYING_MASK)
	{
		if (!(ptDyeStats->ptExportList->dwFlags & 512))
			StatsUnitUnlinkList(hCloth, ptDyeStats->ptExportList);
	}
	ptDyeStats->dwFlags &= ~(STATS_MODIFYING_MASK | 512);
}

void __stdcall StatsUnitRebuildExport(HUNIT hUnit, HUNIT hItem)
{
	STATS_STRUCT *ptStats;

	ptStats = hItem->ptStats;
	if (ptStats->dwFlags & STATS_EXPORT_MASK)
		StatsBuildExportList(hUnit, hItem, ptStats, (ptStats->dwFlags >> 10) & 1);
}

void __stdcall StatsUnitAllocStats(HUNIT hUnit, DWORD dwFlags)
{
	STATS_STRUCT *ptStats;
	unsigned i;

#line 1238
	D2ASSERT(! UnitGetStats (hUnit));
#line 1239
	ptStats = (STATS_STRUCT *)D2ALLOCPOOL(hUnit->dwMemPool, sizeof(STATS_STRUCT));
	for (i = 0; i < sizeof(STATS_STRUCT) / sizeof(DWORD); i++)
		((DWORD *)ptStats)[i] = 0;
	hUnit->ptStats = ptStats;
	ptStats->dwFlags = dwFlags & STATS_EXPORT_MASK;
	if (ptStats->dwFlags & STATS_EXPORT_MASK)
		ptStats->ptExportList = StatsAllocList(hUnit->dwMemPool, 0, 0, hUnit->eType, hUnit->dwId);
	ptStats->tGlobalList.dwSourceType = hUnit->eType;
	ptStats->tGlobalList.dwSourceId = hUnit->dwId;
	StatsUnitLinkList(hUnit, &ptStats->tGlobalList);
}

static void StatsListFreeOrDetach(PTSTATLIST ptList)
{
	if (ptList->dwFlags & 256)
	{
		ptList->dwFlags |= 512;
		ptList->ptNext = NULL;
	}
	else
		StatsListFree(ptList);
}

static void StatsUnitFreeChainLists(STATS_STRUCT *ptStats)
{
	PTSTATLIST ptList, ptNext;

	for (ptList = ptStats->tGlobalList.ptNext; ptList != NULL; ptList = ptNext)
	{
		ptNext = ptList->ptNext;
		StatsListFreeOrDetach(ptList);
	}
	StatsListFreeBlocks(&ptStats->tGlobalList);
}

static void StatsUnitFreeExportLists(HUNIT hUnit, STATS_STRUCT *ptStats)
{
	PTSTATLIST ptList, ptNext;

	if (ptStats->ptExportList != NULL)
	{
		if (ptStats->dwFlags & STATS_MODIFYING_MASK)
			StatsUnitRemoveDye(ptStats->hCloth, hUnit);
		for (ptList = ptStats->ptExportList; ptList != NULL; ptList = ptNext)
		{
			ptNext = ptList->ptNext;
			StatsListFree(ptList);
		}
	}
	for (ptList = ptStats->ptListsEx; ptList != NULL; ptList = ptNext)
	{
		ptNext = ptList->ptNext;
		StatsListFree(ptList);
	}
}

extern void StatsUnitFreeBlock(HUNIT hUnit, STATS_STRUCT *ptStats);   __inline void StatsUnitFreeBlock(HUNIT hUnit, STATS_STRUCT *ptStats)
{
#line 1279
	D2FREEPOOL(hUnit->dwMemPool, ptStats);
	hUnit->ptStats = NULL;
}

void __stdcall StatsUnitFreeStats(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return;
#line 1263
	D2ASSERT(ptStats->ptList == &(ptStats->tGlobalList));
	StatsUnitFreeChainLists(ptStats);
	StatsUnitFreeExportLists(hUnit, ptStats);
	StatsUnitFreeBlock(hUnit, ptStats);
}

static void __fastcall StatsListFreeBlocks(PTSTATLIST ptList)
{
	STATBLOCK *ptBlock, *ptNext;

	ptBlock = ptList->tBlock0.ptNext;
	while (ptBlock != NULL)
	{
		ptNext = ptBlock->ptNext;
#line 827
		D2FREEPOOL(ptList->dwMemPool, ptBlock);
		ptBlock = ptNext;
	}
}

void __stdcall StatsSetListEndFrameSecond(PTSTATLIST ptStatsList, DWORD dwValue)
{
#line 1288
	D2WARN(ptStatsList);
	ptStatsList->dwExpiry = dwValue;
}

DWORD __stdcall StatsGetGlobalListEndFrame(PTSTATS ptStatsList)
{
#line 1297
	D2WARN(ptStatsList);
	return ptStatsList->tGlobalList.dwSourceType;
}

void __stdcall StatsListSetValuePacked(PTSTATLIST ptStatsList, int eStat, int nVal1, int nVal2)
{
#line 1309
	D2ASSERT(! nVal2);
	StatsListSetValue(ptStatsList, eStat, nVal1, FALSE, FALSE);
}

void __stdcall StatsUnitSetHasOverlay(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
	{
#line 1322
		D2WARN(ptStats);
		return;
	}
	ptStats->dwFlags |= 256;
}

BOOL __stdcall StatsTestHasOverlay(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	return (ptStats->dwFlags >> 8) & 1;
}

DWORD __stdcall StatsListGetValueB(PTSTATLIST ptStatsList, int nStat)
{
	STATBLOCK *ptBlock;
	int nWord;
	DWORD dwBit;
	int i;
	struct STATENTRY *ptEntry;

#line 304
	D2WARN(ptStatsList);
	nWord = nStat / 32;
	dwBit = 1u << (nStat - nWord * 32);
	if (!(ptStatsList->dwPresenceBits[nWord] & dwBit))
		return 0;
	for (ptBlock = &ptStatsList->tBlock0; ptBlock != NULL; ptBlock = ptBlock->ptNext)
	{
		for (i = 0; i < (int)ptBlock->nNum; i++)
		{
			if ((int)ptBlock->atEntries[i].dwStatId == nStat)
			{
				ptEntry = &ptBlock->atEntries[i];
				if (ptEntry == NULL)
					return 0;
				return ptEntry->dwValue;
			}
		}
	}
	return 0;
}

void __stdcall StatsUnitClearHasOverlay(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList;

	ptStats = hUnit->ptStats;
	if (!ptStats)
	{
#line 1360
		D2WARN(ptStats);
		return;
	}
	ptStats->dwFlags &= ~256;
	ptList = NULL;
	if (hUnit->ptStats)
		ptList = hUnit->ptStats->ptList;
	while (ptList != NULL && !(ptList->dwFlags & 128))
		ptList = ptList->ptNext;
	StatsListReset(ptList);
}

BOOL __stdcall StatsTestModifying(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 1379
	D2WARN(ptStats);
	if (ptStats->dwFlags & 64)
		return TRUE;
	return FALSE;
}

static __inline DWORD StatsListGetAlignmentValue(PTSTATLIST ptList)
{
	STATBLOCK *ptBlock;
	struct STATENTRY *ptEnt;
	int i;

	if (!(!(ptList->dwPresenceBits[172 / 32] & (1u << (172 % 32)))))
	{
		for (ptBlock = &ptList->tBlock0; ptBlock != NULL; ptBlock = ptBlock->ptNext)
		{
			for (i = 0; i < (int)ptBlock->nNum; i++)
			{
				if (ptBlock->atEntries[i].dwStatId == 172)
				{
					ptEnt = &ptBlock->atEntries[i];
					if (ptEnt)
						return ptEnt->dwValue;
					return 0; }
			} }
		return 0; }
	return 0;
}

static __inline PTSTATLIST StatsListsFindState(STATS_STRUCT *ptStats, DWORD dwState)
{
	PTSTATLIST ptList;

	for (ptList = ptStats->ptList; ptList != NULL; ptList = ptList->ptNext)
	{
		if (ptList->dwState == dwState)
			return ptList;
	}
	for (ptList = ptStats->ptListsEx; ptList != NULL; ptList = ptList->ptNext)
	{
		if (ptList->dwState == dwState)
			return ptList;
	}
	return NULL;
}

static __inline DWORD StatsUnitGetAlignmentInline(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;
	PTSTATLIST ptList;

	if (!hUnit || !hUnit->ptStats)
		return 2;
	if ((int)hUnit->eType < 0 || (int)hUnit->eType > 1)
		return 2;
	ptStats = hUnit->ptStats;
#line 732
	D2WARN(ptStats);
	ptList = StatsListsFindState(ptStats, 105);
	if (!ptList)
		return 2;
	return StatsListGetAlignmentValue(ptList);
}

DWORD __stdcall StatsUnitGetAlignment(HUNIT hUnit)
{
	return StatsUnitGetAlignmentInline(hUnit);
}

BOOL __stdcall StatsUnitsTestSameAlignment(HUNIT hUnitA, HUNIT hUnitB)
{
	DWORD dwValueA, dwValueB;

	if (!hUnitA || !hUnitB)
		return FALSE;
	if (hUnitA == hUnitB)
		return TRUE;
	dwValueA = StatsUnitGetAlignmentInline(hUnitA);
	dwValueB = StatsUnitGetAlignmentInline(hUnitB);
	switch (dwValueA)
	{
	case 0:
		if (dwValueB == 0)
			return TRUE;
		break;
	case 1:
		return FALSE;
	case 2:
		if (dwValueB == 0 || dwValueB == 1)
			return FALSE;
		if (dwValueB == 2)
			return TRUE;
		break;
	}
	return FALSE;
}

static int StatsUnitCalcRaisedMax(HUNIT hUnit, int eStat, int ePercentStat)
{
	STATS_STRUCT *ptStats;
	int nBase, nPercent, nBonus, nMax;

	ptStats = hUnit->ptStats;
#line 1456
	D2WARN(ptStats);
	D2WARN(eStat != STATS_NONE);
	nBase = StatsGetChainValue(ptStats, eStat, NULL);
	nPercent = StatsGetTotalValue(hUnit, ePercentStat);
	nMax = nBase;
	nBonus = nPercent * nBase;
	nBonus = nBonus / 100;
	nMax += nBonus;
	return nMax;
}

int __stdcall StatsUnitCalcMaxHp(HUNIT hUnit)
{
	return StatsUnitCalcRaisedMax(hUnit, 7, 76);
}

int __stdcall StatsUnitCalcMaxMana(HUNIT hUnit)
{
	return StatsUnitCalcRaisedMax(hUnit, 9, 77);
}

int __stdcall StatsUnitCalcMaxStamina(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;
	int nBase, nPercent, nBonus, nMax;

	ptStats = hUnit->ptStats;
#line 1479
	D2WARN(ptStats);
	nBase = StatsGetChainValue(ptStats, STATS_MAXSTAMINA, NULL);
	nPercent = StatsGetTotalValue(hUnit, 162) + StatsGetTotalValue(hUnit, 163);
	nMax = nBase;
	nBonus = nPercent * nBase;
	nBonus = nBonus / 100;
	nMax += nBonus;
	return nMax;
}

int __stdcall StatsUnitCalcMaxDurability(HUNIT hUnit)
{
	return StatsUnitCalcRaisedMax(hUnit, 73, 75);
}

int __stdcall StatsUnitCalcMaxDamage(HUNIT hUnit, BOOL fTwoHand)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (fTwoHand)
		return StatsGetCombinedValue(ptStats, 24, 17, FALSE);
	else
		return StatsGetCombinedValue(ptStats, 22, 17, FALSE);
}

int __stdcall StatsUnitCalcMinDamage(HUNIT hUnit, BOOL fTwoHand)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (fTwoHand)
		return StatsGetCombinedValue(ptStats, 23, 18, FALSE);
	else
		return StatsGetCombinedValue(ptStats, 21, 18, FALSE);
}

int __stdcall StatsUnitCalcMaxThrowDamage(HUNIT hUnit)
{
	return StatsGetCombinedValue(hUnit->ptStats, 160, 17, FALSE);
}

int __stdcall StatsUnitCalcMinThrowDamage(HUNIT hUnit)
{
	return StatsGetCombinedValue(hUnit->ptStats, 159, 18, FALSE);
}

int __stdcall StatsUnitCalcArmorClass(HUNIT hUnit)
{
	return StatsGetCombinedValue(hUnit->ptStats, 31, 16, FALSE);
}

void __stdcall StatsListAddToList(PTSTATLIST ptList, PTSTATLIST ptAddList)
{
	STATBLOCK *ptBlock;
	int i;

#line 1539
	D2WARN(ptAddList);
	for (ptBlock = &ptAddList->tBlock0; ptBlock != NULL; ptBlock = ptBlock->ptNext)
	{
		for (i = 0; i < ptBlock->nNum; i++)
			StatsListSetValue(ptList, ptBlock->atEntries[i].dwStatId, ptBlock->atEntries[i].dwValue, TRUE, FALSE);
	}
}

PTSTATLIST __stdcall StatsGetNextListWithFlag(PTSTATLIST ptList, DWORD dwFlag)
{
	if (!ptList)
		return NULL;
	for (ptList = ptList->ptNext; ptList != NULL; ptList = ptList->ptNext)
	{
		if (ptList->dwFlags & dwFlag)
			return ptList;
	}
	return NULL;
}

int __stdcall StatsListGetEntries(PTSTATLIST ptList, int *pnStats, int *pnValues, int nMax)
{
	STATBLOCK *ptBlock;
	int nCount;
	int i;

	nCount = 0;
	for (ptBlock = &ptList->tBlock0; ptBlock != NULL && nCount < nMax; ptBlock = ptBlock->ptNext)
	{
		for (i = 0; i < ptBlock->nNum && nCount < nMax; i++)
		{
			pnStats[nCount] = ptBlock->atEntries[i].dwStatId;
			pnValues[nCount] = ptBlock->atEntries[i].dwValue;
			nCount++;
		}
	}
	return nCount;
}

int ganStatsUnread[4] = { 67, 68, 12, -1 };
