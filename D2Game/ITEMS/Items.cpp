#define D2_THIS_FILE "C:\\D2\\Source\\D2Game\\ITEMS\\Items.cpp"
#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../GAME/Event.h"
#include "../INVENTORY/InvMode.h"
#include "ItemMode.h"
#include "Items.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "UnitStat.h"

static int __fastcall ITEMSChooseItem(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28);
static BOOL __fastcall ITEMSTryMagic(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed);

static BOOL __fastcall ITEMSTryHiQuality(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed);
static void __fastcall ITEMSMakeNormalSeeded(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD dwSeed);

static void __fastcall ITEMSClearMods(UNIT **phItem);
static int __fastcall ITEMSRollQuality(UNIT *hItem, ITEMCREATE *ptCreate);

static void __fastcall ITEMSMakeNormal(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate);
static BOOL __fastcall ITEMSMakeMagic(UNIT **phItem, ITEMCREATE *ptCreate);

static BOOL __fastcall ITEMSAddUniqueToGame(GAME *ptGame, UNIT *hItem, BOOL fRecreate);
static BOOL __fastcall ITEMSIsUniqueInGame(GAME *ptGame, int nClass);

#define MAX_CHOOSE_LIST		512
#define BASE_GOLD_RAND		65
#define NUM_ITEMSETS		18
#define LEVEL_ID_NONE		0
#define UNIT_MONSTER		1
#define UNIT_MISSILE		3
#define UNIT_ITEM			4

#define ITEMTYPE_ANY		44
#define ITEMCODE_GOLD		543452263
#define ITEMCODE_EAR		544366949

#define ITEMQUAL_LOW		1
#define ITEMQUAL_NORMAL		2
#define ITEMQUAL_HIQUALITY	3
#define ITEMQUAL_MAGIC		4
#define ITEMQUAL_SET		5
#define ITEMQUAL_RARE		6
#define ITEMQUAL_UNIQUE		7

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};
typedef struct ITEMCHOOSENODE ITEMCHOOSENODE;

static int sgnItemsForcedPrefix = -1;
static int sgnItemsForcedSuffix = -1;
static BYTE sgbGoldIndexGuardB = 0;
static int sgnGoldIndexB = 0;
static BYTE sgbGoldIndexGuardA = 0;
static int sgnGoldIndexA = 0;
static int sgnItemsGoldIndex = 0;

static DWORD sgadwItemsMagicTypes[] = { 10, 12 };
static DWORD sgnItemsMagicTypes = arrsize(sgadwItemsMagicTypes);
static DWORD sgadwItemsNormalTypes[] = { 20, 18, 38, 22, 40, 9, 41, 7 };
static DWORD sgnItemsNormalTypes = arrsize(sgadwItemsNormalTypes);
static DWORD sgadwItemsQualities[] = { ITEMQUAL_UNIQUE, ITEMQUAL_RARE, ITEMQUAL_SET, ITEMQUAL_MAGIC,
	ITEMQUAL_HIQUALITY, ITEMQUAL_NORMAL };
static DWORD sgnItemsQualities = arrsize(sgadwItemsQualities);
static DWORD sgadwItemsNpcs[] = { 148, 154, 150, 147, 155, 266, 175, 176, 177, 178, 202, 200, 210, 201, 198, 199, 377, 378, 251, 252, 253, 254, 255, 264, 406, 367, 408, 257, 405, 297, 331 };
static DWORD sgnItemsNpcs = arrsize(sgadwItemsNpcs);
static DWORD sgadwItemsHealingPotions[] = { 540110952, 540176488, 540242024, 540307560 };
static DWORD sgnItemsHealingPotions = arrsize(sgadwItemsHealingPotions);
static DWORD sgadwItemsManaPotions[] = { 540110957, 540176493, 540242029, 540307565 };
static DWORD sgnItemsManaPotions = arrsize(sgadwItemsManaPotions);
static const int sganItemsMagicQualities[4] = { ITEMQUAL_UNIQUE, ITEMQUAL_RARE, ITEMQUAL_SET,
	ITEMQUAL_MAGIC };

static inline DWORD ITEMSRandom(D2SEED *ptSeed, int nMax)
{
	if (nMax)
		return SeedRand(ptSeed, nMax);
	else
		return 0;
}

static inline void ITEMSChooseListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
#line 117
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ITEMCHOOSENODE *ptNode = &ptChooseList[*pnCount];
	int nNext = *pnCount + 1;
	ptNode->ptStat = ptStat;
	ptNode->nIndex = nIndex;
	*pnCount = nNext;
}

static inline ITEMCHOOSENODE *ITEMSChooseListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
#line 133
	D2ASSERT(nFindIndex < nCount);
	return &ptChooseList[nFindIndex];
}

static inline ITEMCHOOSENODE *ITEMSChooseListPick(D2SEED *ptSeed, ITEMCHOOSENODE *ptChooseList, int nCount)
{
	return ITEMSChooseListAt(ptChooseList, nCount, ITEMSRandom(ptSeed, nCount));
}

void __fastcall ITEMSInitUnit(UNIT *hItem, GAME *ptGame, DWORD dwUnitId, DWORD dwUnused)
{
	ITEMSTXT *ptItemStats;
	INVENTORY *hInventory;

	hItem->dwId = dwUnitId;
	hItem->dwFlags0 = (hItem->dwFlags0 & ~8) | 2;
	ITEMSDataSetFlags(hItem, 16, 1);
	StatsUnitAllocStats(hItem, 0);
	StatsUnitLinkList(hItem, (STATLIST *)StatsAllocList(ptGame->pMemPool, 64, 0, 4, hItem->dwId));
	if (ITEMSGetTypeHasInv(hItem))
	{
		hInventory = (INVENTORY *)INVENTORYCreate(ptGame->pMemPool, hItem->dwId, hItem->eType, hItem->dwClassId, 1);
#line 155
		D2ASSERT(hInventory);
		hItem->ptInventory = (INVENTORY *)hInventory;
	}
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats->quest)
		QuestsAttachUnit(ptGame, hItem, ptItemStats->quest - 1);
	EventUnitInit(ptGame, hItem);
}

GAMEROOM *__fastcall ITEMSFindDropSpot(GAMEROOM *hRoom, COLPOINT *ptCoord, COLPOINT *ptSpawn, int nSize)
{
	int nX, nY;

	nX = ptCoord->nX + 2;
	nY = ptCoord->nY + 3;
	if (DungeonFindRoomGame(hRoom, nX, nY))
	{
		ptSpawn->nX = nX;
		ptSpawn->nY = nY;
	}
	else
	{
		ptSpawn->nX = ptCoord->nX;
		ptSpawn->nY = ptCoord->nY;
	}
	return (GAMEROOM *)CollisnFindSpawnPointField(hRoom, ptSpawn, ptCoord, nSize, 7681, 2049, 1);
}

int __fastcall ITEMSChooseArmor(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseList;
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	ITEMSTXT *ptStat;
	int nBase, nNum, nCount, i;

	ptDesc = (ITEMSTATSDATATBLDESC *)ItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptArmorStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = ptDesc->ptMiscStart - ptItemStats;
	nCount = 0;
#line 237
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
#line 240
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
#line 248
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
#line 251
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

BOOL __fastcall ITEMSCanSpawn(D2SEED *ptSeed, ITEMSTXT *ptStat, int nLevelId, int nType, BOOL fNoRarity)
{
	BYTE bAct;
	int nChance;
	BOOL fSpawn;

	if (nLevelId <= 0)
		nLevelId = 1;
	if (ptStat->completed != 1 || ptStat->spawnable != 1 || ptStat->quest || ptStat->level > nLevelId)
		fSpawn = FALSE;
	else
	{
		if (!fNoRarity)
		{
			bAct = DrlgGetActNum(nLevelId);
			nChance = ptStat->rarity - bAct;
			if (nChance > 0 && SeedRand(ptSeed, nChance))
			{
				fSpawn = FALSE;
				goto done;
			}
		}
		if (nType != ITEMTYPE_ANY && ptStat->type != nType)
			fSpawn = FALSE;
		else
			fSpawn = TRUE;
	}
done:
	return fSpawn;
}

int __fastcall ITEMSChooseWeapon(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseList;
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	ITEMSTXT *ptStat;
	int nBase, nNum, nCount, i;

	ptDesc = (ITEMSTATSDATATBLDESC *)ItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptWeaponsStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = ptDesc->ptArmorStart - ptItemStats;
	nCount = 0;
#line 271
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
#line 274
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
#line 282
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
#line 285
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

int __fastcall ITEMSChooseOtherItem(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseList;
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	ITEMSTXT *ptStat;
	int nBase, nNum, nCount, i;
	int &snGoldIndex = sgnGoldIndexA;

	if (!(sgbGoldIndexGuardA & 1))
	{
		sgbGoldIndexGuardA |= 1;
		snGoldIndex = ItemTblsFindItemIndexByCode(ITEMCODE_GOLD);
	}
#line 302
	D2ASSERT(snGoldIndex != -1);
	ptDesc = (ITEMSTATSDATATBLDESC *)ItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptMiscStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = &ptDesc->ptItemStats[ptDesc->nSize] - ptItemStats;
	nCount = 0;
#line 310
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
#line 313
		D2ASSERT(ptStat);
		if ((fType28 || ptStat->type != 40) && ITEMSCanSpawn(ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
#line 323
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
#line 326
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

extern void * __fastcall ITEMSGetUniqueList(GAME *ptGame, int nClass);
__inline void * __fastcall ITEMSGetUniqueList(GAME *ptGame, int nClass)
{
	D2ASSERT(ptGame);
	D2ASSERT(nClass < MAX_UNIQUE_ITEMS);
	return ptGame->aptUniqueItems[nClass];
}

BOOL __fastcall ITEMSRemoveUnique(GAME *ptGame, UNIT *hItem)
{
	ITEMUNIQUENODE *ptNode, *ptPrev, *ptHead, *ptNext;
	int nClass;

#line 744
	D2ASSERT(ptGame);
#line 745
	D2ASSERT(hItem);
	if (ITEMSDataGetModType(hItem) != ITEMQUAL_UNIQUE)
		return FALSE;
	nClass = ITEMSDataGetUniqueOrSetRow(hItem);
	ptHead = ptGame->aptUniqueItems[nClass];
	if (!ptHead)
		return FALSE;
	ptPrev = NULL;
	for (ptNode = ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hItem == hItem)
		{
			ptNext = ptNode->ptNext;
#line 761
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			if (!ptPrev)
				ptHead = ptNext;
			else
				ptPrev->ptNext = ptNext;
			ptGame->aptUniqueItems[nClass] = ptHead;
			return TRUE;
		}
		ptPrev = ptNode;
	}
#line 788
	D2ASSERT(0);
	return FALSE;
}

void __fastcall ITEMSRollMagicQuality(UNIT *hUnit, int nLevel, int nDivisor, DWORD dwClassId, DWORD *pdwQuality)
{
	GAME *ptGame;
	ITEMRATIOTXT *ptRatio;
	const int *pnQuality;
	int nChance, nQuality;

	if (nDivisor <= 0)
		return;
	ptGame = SUnitGetGame(hUnit);
#line 1411
	D2ASSERT(ptGame);
	ptRatio = (ITEMRATIOTXT *)((void *(__stdcall *)(DWORD, BYTE))ItemTblsGetItemRatio)(dwClassId, ptGame->bDifficultyLevel);
#line 1413
	D2ASSERT(ptRatio);
	nChance = 0;
	nQuality = 0;
	for (pnQuality = sganItemsMagicQualities; (int)pnQuality < (int)&sganItemsMagicQualities[4]; pnQuality++)
	{
		switch (*pnQuality)
		{
		case ITEMQUAL_UNIQUE:
			nChance = ptRatio->Unique - nLevel;
			nQuality = ITEMQUAL_UNIQUE;
			break;
		case ITEMQUAL_RARE:
			nChance = ptRatio->Rare - nLevel;
			nQuality = ITEMQUAL_RARE;
			break;
		case ITEMQUAL_SET:
			nChance = ptRatio->Set - nLevel;
			nQuality = ITEMQUAL_SET;
			break;
		case ITEMQUAL_MAGIC:
			nChance = ptRatio->Magic - nLevel / ptRatio->MagicDivisor;
			nQuality = ITEMQUAL_MAGIC;
			break;
		}
		nChance = nChance * 100 / nDivisor;
		if (nChance <= 0)
			nChance = 1;
		if (!(nChance ? SeedRand(&hUnit->tSeed, nChance) : 0))
		{
			*pdwQuality = nQuality;
			return;
		}
	}
}

static inline BOOL ITEMSMakeLowQuality(UNIT *hItem)
{
	LOWQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	void *ptStatList;
	DWORD dwMaxDurability, dwDurability;
	int nValue;
	BOOL fResult;

	fResult = FALSE;
	ptDataTblDesc = (LOWQUALITYITEMMODSDATATBLDESC *)ItemTblsGetLowQualityItemDesc();
#line 1341
	D2ASSERT(ptDataTblDesc);
	ITEMSDataSetUniqueOrSetRow(hItem, SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	if (ITEMSTestTypeHasDurability(hItem))
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1348
		D2ASSERT(ptItemStats);
		dwMaxDurability = ptItemStats->durability / 3;
		dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2);
		dwDurability += dwMaxDurability / 2;
		if (!dwMaxDurability)
		{
			dwMaxDurability = 1;
			dwDurability = dwMaxDurability;
		}
		StatsUnitSetValue(hItem, 72, dwDurability);
		StatsUnitSetValue(hItem, 73, dwMaxDurability);
	}
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1362
	D2ASSERT(ptItemStats);
	ptStatList = (void *)StatsFindListByMask(hItem, 64);
	if (ITEMSIsWeapon(hItem))
	{
		StatsUnitSetValue(hItem, 22, ITEMSPercent(StatsUnitGetBaseValue(hItem, 22), 75, 1));
		StatsUnitSetValue(hItem, 21, ITEMSPercent(StatsUnitGetBaseValue(hItem, 21), 75, 0));
		if (ITEMSGetTypeThrowable(hItem))
		{
			StatsListSetValueB(ptStatList, 159, ITEMSPercent(StatsGetTotalValue(hItem, 159), 75, 0));
			StatsListSetValueB(ptStatList, 160, ITEMSPercent(StatsGetTotalValue(hItem, 160), 75, 0));
		}
		fResult = TRUE;
	}
	else if (ITEMSIsArmor(hItem))
	{
		nValue = StatsUnitGetBaseValue(hItem, 31) * 75 / 100;
		if (nValue <= 0)
			nValue = 1;
		StatsUnitSetValue(hItem, 31, nValue);
		fResult = TRUE;
	}
	return fResult;
}

static inline BOOL ITEMSMakeUnique(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	UNIQUEITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	UNIQUEITEMSTXT *ptUniqueMods;
	int nDurability, nMaxDurability;
	DWORD i;

	ptDataTblDesc = (UNIQUEITEMMODSDATATBLDESC *)ItemTblsGetUniqueItemDesc();
#line 1005
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1008
	D2ASSERT(ptItemStats);
	if (ITEMSTestTypeHasDurability(hItem))
	{
		nDurability = StatsUnitGetValue(hItem, 72);
		nMaxDurability = StatsUnitGetBaseValue(hItem, 73);
		nDurability = min(nDurability * 5, 255);
		StatsUnitSetValue(hItem, 72, nDurability);
		nMaxDurability = min(nMaxDurability * 5, 255);
		StatsUnitSetValue(hItem, 73, nMaxDurability);
	}
	if (ptCreate->dwRecreate)
	{
		ptUniqueMods = (UNIQUEITEMSTXT *)ItemTblsGetUniqueItem(ptCreate->dwFileIndex);
#line 1025
		D2ASSERTMSG(ptItemStats->code == ptUniqueMods->code, "Unique Item being created did not have nModClass set!");
		ITEMSDataSetUniqueOrSetRow(hItem, ptCreate->dwFileIndex);
		if (ITEMSAddUniqueToGame(ptGame, hItem, ptCreate->dwRecreate))
		{
			ITEMSDataSetFlags(hItem, 16, 0);
			ITEMSModsApply(3, hItem, ptUniqueMods, 0, 0);
			return TRUE;
		}
#line 1035
		D2FATAL("Could not insert a recreated unique item into game unique item list!");
	}
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		ptUniqueMods = (UNIQUEITEMSTXT *)ItemTblsGetUniqueItem(i);
#line 1043
		D2ASSERT(ptUniqueMods);
		if (ptItemStats->code == ptUniqueMods->code && (!ITEMSIsUniqueInGame(ptGame, i) || ptItemStats->quest))
		{
			ITEMSDataSetUniqueOrSetRow(hItem, i);
			if (ITEMSAddUniqueToGame(ptGame, hItem, ptCreate->dwRecreate))
			{
				ITEMSDataSetFlags(hItem, 16, 0);
				ITEMSModsApply(3, hItem, ptUniqueMods, 0, 0);
				return TRUE;
			}
			ITEMSDataSetUniqueOrSetRow(hItem, -1);
		}
	}
	return FALSE;
}

BOOL __fastcall ITEMSApplyQuality(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate)
{
	DWORD dwSeed;
	DWORD i;
	DWORD dwQuality;

	ITEMSDataSetMagicPrefix(*phItem, -1);
	ITEMSDataSetMagicSuffix(*phItem, -1);
	for (i = 0; i < 3; i++)
	{
		ITEMSDataSetMagicPrefixAt(*phItem, -1, i);
		ITEMSDataSetMagicSuffixAt(*phItem, -1, i);
	}
	ITEMSDataSetRarePrefix(*phItem, -1);
	ITEMSDataSetRareSuffix(*phItem, -1);
	dwQuality = ITEMSRollQuality(*phItem, ptCreate);
	if (ptCreate->dwQuality)
	{
		dwQuality = ptCreate->dwQuality;
	}
	if (!ITEMSTestKeepsRolledQuality(*phItem))
	{
		ITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	}
	else
	{
		ITEMSDataSetModType(*phItem, dwQuality);
	}
	for (i = 0; i < sgnItemsMagicTypes; i++)
	{
		if (ITEMSGetType(*phItem) == sgadwItemsMagicTypes[i] && !ITEMSTestModTypeMagicOrAbove(*phItem))
		{
			ITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
			break;
		}
	}
	for (i = 0; i < sgnItemsNormalTypes; i++)
	{
		if (ITEMSGetType(*phItem) == sgadwItemsNormalTypes[i])
		{
			ITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
			break;
		}
	}
	switch (ITEMSDataGetModType(*phItem))
	{
	case ITEMQUAL_LOW:
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeLowQuality(*phItem))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_NORMAL:
		ITEMSMakeNormal(ptGame, *phItem, ptCreate);
		break;
	case ITEMQUAL_HIQUALITY:
		ITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeHiQuality(ptGame, *phItem, ptCreate))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_RARE:
		ITEMSDataSetRarePrefix(*phItem, -1);
		ITEMSDataSetRareSuffix(*phItem, -1);
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeRare(*phItem, ptCreate))
		{
			break;
		}
		if (ITEMSTryMagic(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		if (ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_MAGIC:
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeMagic(phItem, ptCreate))
		{
			break;
		}
		if (ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_UNIQUE:
		ITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeUnique(ptGame, *phItem, ptCreate))
		{
			break;
		}
		if (ITEMSTryRare(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		if (ITEMSTryMagic(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		if (ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_SET:
		ITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeSet(ptGame, *phItem))
		{
			break;
		}
		if (ITEMSTryMagic(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		if (ITEMSTryHiQuality(ptGame, ptCreate, phItem, &dwSeed))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		return TRUE;
	default:
#line 1751
		D2ASSERT(0);
		return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall ITEMSIsUniqueInGame(GAME *ptGame, int nClass)
{
#line 660
	D2ASSERT(ptGame);
#line 661
	D2ASSERT(nClass < MAX_UNIQUE_ITEMS);
	return ptGame->aptUniqueItems[nClass] != NULL;
}

static BOOL __fastcall ITEMSAddUniqueToGame(GAME *ptGame, UNIT *hItem, BOOL fRecreate)
{
	ITEMSTXT *ptItemStats;
	ITEMUNIQUENODE *ptNewNode;
	ITEMUNIQUENODE *ptHead;
	int nModClass;

#line 692
	D2ASSERT(ptGame);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (ITEMSDataGetModType(hItem) == ITEMQUAL_UNIQUE && ITEMSIsUniqueInGame(ptGame, ITEMSDataGetUniqueOrSetRow(hItem)) && !fRecreate && !ptItemStats->quest)
		return FALSE;
	nModClass = ITEMSDataGetUniqueOrSetRow(hItem);
#line 700
	D2ASSERT(nModClass < MAX_UNIQUE_ITEMS);
	ptHead = ptGame->aptUniqueItems[nModClass];
#line 702
	ptNewNode = (ITEMUNIQUENODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(ITEMUNIQUENODE));
#line 703
	D2ASSERT(ptNewNode);
	memset(ptNewNode, 0, sizeof(ITEMUNIQUENODE));
	ptNewNode->hItem = hItem;
	ptNewNode->ptNext = ptHead;
	ptGame->aptUniqueItems[nModClass] = ptNewNode;
	return TRUE;
}

static inline int ITEMSChooseRarePrefix(UNIT *hItem)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptDesc;
	RAREAFFIXTXT *ptPrefixMods;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;
	int nFindIndex;
	D2SEED *ptSeed;

	ptDesc = (RAREITEMMODSDATATBLDESC *)ItemTblsGetRareAffixDesc();
	ptPrefixMods = ptDesc->ptPrefixes;
	nBase = ptPrefixMods - ptDesc->ptItemMods;
	nNum = &ptDesc->ptItemMods[ptDesc->nSize] - ptPrefixMods;
	nCount = 0;
#line 633
	D2ASSERT(ptPrefixMods);
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptPrefixMods[i];
#line 636
		D2ASSERT(ptMod);
		if (ITEMSModsTestRareFits((DWORD)hItem, ptMod))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (nCount <= 0)
		return -1;
	ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
	nFindIndex = SeedRand(ptSeed, nCount);
	ptChooseNode = ITEMSChooseListAt(atChooseList, nCount, nFindIndex);
#line 649
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

static inline int ITEMSChooseRareSuffix(UNIT *hItem)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptDesc;
	RAREAFFIXTXT *ptSuffixMods;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;
	int nFindIndex;
	D2SEED *ptSeed;

	ptDesc = (RAREITEMMODSDATATBLDESC *)ItemTblsGetRareAffixDesc();
	ptSuffixMods = ptDesc->ptSuffixes;
	nBase = ptSuffixMods - ptDesc->ptItemMods;
	nNum = ptDesc->ptPrefixes - ptSuffixMods;
	nCount = 0;
#line 595
	D2ASSERT(ptSuffixMods);
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptSuffixMods[i];
#line 598
		D2ASSERT(ptMod);
		if (ITEMSModsTestRareFits((DWORD)hItem, ptMod))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (nCount <= 0)
		return -1;
	ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
	nFindIndex = SeedRand(ptSeed, nCount);
	ptChooseNode = ITEMSChooseListAt(atChooseList, nCount, nFindIndex);
#line 611
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

BOOL __fastcall ITEMSMakeRare(UNIT *hItem, ITEMCREATE *ptCreate)
{
	D2SEED *ptSeed;
	DWORD dwSide;
	int nPrefix, nSuffix, nPrefixes, nSuffixes, nMods, nMod, nOld, j;

	nPrefix = ITEMSChooseRarePrefix(hItem);
	nSuffix = ITEMSChooseRareSuffix(hItem);
	if (nPrefix == -1 || nSuffix == -1)
		return FALSE;
	ITEMSDataSetRarePrefix(hItem, nPrefix);
	ITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
	for (nMods = SeedRand(ptSeed, 3) + 4; nMods; nMods--)
	{
		dwSide = SeedNext(ptSeed) & 1;
		if (nPrefixes != 3 && (nSuffixes == 3 || !dwSide))
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ITEMSChooseMagicPrefix(hItem, TRUE, FALSE);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld, *ptNew;

						ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicPrefixAt(hItem, -1, nPrefixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicPrefixAt(hItem, nMod, nPrefixes);
					nPrefixes++;
					break;
				}
			}
		}
		else
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ITEMSChooseMagicSuffix(hItem, TRUE, FALSE);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld, *ptNew;

						ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicSuffixAt(hItem, -1, nSuffixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicSuffixAt(hItem, nMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	ITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < 3; j++)
	{
		nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, hItem, ptOld, 0, 0);
		}
		nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, hItem, ptOld, 0, 0);
		}
	}
	ITEMSAddRandomSkillStatsByType(hItem, ptCreate->nLevel);
	return TRUE;
}

int __fastcall ITEMSChooseMagicSuffix(UNIT *hItem, BOOL fForce, BOOL fApply)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	MAGICITEMMODSDATATBLDESC *ptDesc;
	MAGICAFFIXTXT *ptSuffixMods;
	MAGICAFFIXTXT *ptMod;
	int nBase, nNum, nCount, nLevel, nIndex, i;
	BOOL fFound;

	ptDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	nBase = ptDesc->ptSuffixes - ptDesc->ptItemMods;
	nCount = 0;
	nNum = ptDesc->ptPrefixes - ptDesc->ptSuffixes;
	nIndex = -1;
	if ((SeedNext((void *)((D2SEED *)ITEMSGetItemSeed(hItem))) & 1) || fForce)
	{
		nLevel = ITEMSGetLevelId(hItem);
		ptSuffixMods = ptDesc->ptSuffixes;
#line 461
		D2ASSERT(ptSuffixMods);
		for (i = 0, ptMod = ptSuffixMods; i < nNum; i++, ptMod++)
		{
#line 464
			D2ASSERT(ptMod);
			if (ptMod->level <= nLevel + 2 && ptMod->spawnable && ITEMSModsTestMagicFits((DWORD)hItem, ptMod))
				ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
		}
		if (nCount <= 0)
			return -1;
		{
			D2SEED *ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
			int nFindIndex = SeedRand(ptSeed, nCount);

			ptChooseNode = ITEMSChooseListAt(atChooseList, nCount, nFindIndex);
		}
#line 481
		D2ASSERT(ptChooseNode);
		nIndex = ptChooseNode->nIndex;
		if (sgnItemsForcedSuffix != -1)
		{
			ITEMCHOOSENODE *ptNode;

			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nBase + sgnItemsForcedSuffix)
				{
					fFound = TRUE;
					break;
				}
			}
#line 500
			D2ASSERT(fFound);
			ptChooseNode = ptNode;
			nIndex = ptChooseNode->nIndex;
			ITEMSDataSetMagicSuffix(hItem, nIndex);
		}
		if (fApply)
			ITEMSModsApply(0, hItem, ptChooseNode->ptStat, 0, 0);
	}
	return nIndex;
}

int __fastcall ITEMSChooseMagicPrefix(UNIT *hItem, BOOL fForce, BOOL fApply)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	MAGICITEMMODSDATATBLDESC *ptDesc;
	MAGICAFFIXTXT *ptPrefixMods;
	MAGICAFFIXTXT *ptMod;
	int nBase, nNum, nCount, nLevel, nIndex, i;
	BOOL fFound;
	D2SEED *ptCoinSeed;

	ptDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	nBase = ptDesc->ptPrefixes - ptDesc->ptItemMods;
	nNum = &ptDesc->ptItemMods[ptDesc->nSize] - ptDesc->ptPrefixes;
	nIndex = -1;
	nCount = 0;
	ptCoinSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
	if (SeedRand(ptCoinSeed, 2) || fForce)
	{
		nLevel = ITEMSGetLevelId(hItem);
		ptPrefixMods = ptDesc->ptPrefixes;
#line 530
		D2ASSERT(ptPrefixMods);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptPrefixMods[i];
#line 533
			D2ASSERT(ptMod);
			if (ptMod->level <= nLevel + 2 && ptMod->spawnable && ITEMSModsTestMagicFits((DWORD)hItem, ptMod))
				ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
		}
		if (nCount <= 0)
			return -1;
		{
			D2SEED *ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
			int nFindIndex = SeedRand(ptSeed, nCount);

			ptChooseNode = ITEMSChooseListAt(atChooseList, nCount, nFindIndex);
		}
#line 550
		D2ASSERT(ptChooseNode);
		nIndex = ptChooseNode->nIndex;
		if (sgnItemsForcedPrefix != -1)
		{
			ITEMCHOOSENODE *ptNode;

			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nBase + sgnItemsForcedPrefix)
				{
					fFound = TRUE;
					break;
				}
			}
#line 568
			D2ASSERT(fFound);
			ptChooseNode = ptNode;
			nIndex = ptChooseNode->nIndex;
			ITEMSDataSetMagicPrefix(hItem, nIndex);
		}
		if (fApply)
			ITEMSModsApply(0, hItem, ptChooseNode->ptStat, 0, 0);
	}
	return nIndex;
}

static BOOL __fastcall ITEMSMakeMagic(UNIT **phItem, ITEMCREATE *ptCreate)
{
	BOOL fNeedSuffix;

	fNeedSuffix = FALSE;
	if (sgnItemsForcedPrefix != -1)
		ITEMSDataSetMagicPrefixAt(*phItem, ITEMSChooseMagicPrefix(*phItem, TRUE, TRUE), 0);
	else if (sgnItemsForcedSuffix == -1)
	{
		ITEMSDataSetMagicPrefixAt(*phItem, ITEMSChooseMagicPrefix(*phItem, FALSE, TRUE), 0);
		if (ITEMSDataGetMagicPrefixAt(*phItem, 0) == (DWORD)-1)
			fNeedSuffix = TRUE;
	}
	if (sgnItemsForcedSuffix != -1)
		ITEMSDataSetMagicSuffixAt(*phItem, ITEMSChooseMagicSuffix(*phItem, TRUE, TRUE), 0);
	else if (sgnItemsForcedPrefix == -1)
		ITEMSDataSetMagicSuffixAt(*phItem, ITEMSChooseMagicSuffix(*phItem, fNeedSuffix, TRUE), 0);
	if (ITEMSDataGetMagicPrefixAt(*phItem, 0) == (DWORD)-1 && ITEMSDataGetMagicSuffixAt(*phItem, 0) == (DWORD)-1)
		return FALSE;
	ITEMSDataSetFlags(*phItem, 16, 0);
	ITEMSAddRandomSkillStatsByType(*phItem, ptCreate->nLevel);
	return TRUE;
}

BOOL __fastcall ITEMSMakeSet(GAME *ptGame, UNIT *hItem)
{
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetMods;
	SETITEMINFO *ptSetInfo;
	DWORD dwSeed, dwStart, j;
	int nDurability, nDur2, nMaxDurability, nSet, nItem, nIndex, i;

	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)ItemTblsGetSetItemDesc();
#line 1082
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1085
	D2ASSERT(ptItemStats);
#line 1087
	D2ASSERT(ptDataTblDesc->nSize <= NUM_ITEMSETS);
	dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(hItem));
	dwStart = SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize);

	nDurability = StatsUnitGetValue(hItem, 72);
	nMaxDurability = StatsUnitGetBaseValue(hItem, 73);
	nDur2 = nDurability * 2;
	if (nDur2 >= 255)
		nDur2 = 255;
	StatsUnitSetValue(hItem, 72, nDur2);
	nDur2 = nMaxDurability * 2;
	if (nDur2 >= 255)
		nDur2 = 255;
	StatsUnitSetValue(hItem, 73, nDur2);
	nSet = -1;
	nItem = -1;
	for (i = 0; i < (int)ptDataTblDesc->nSize; i++)
	{
		nIndex = (i + dwStart) % ptDataTblDesc->nSize;
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(nIndex);
#line 1113
		D2ASSERT(ptSetMods);
		for (j = 0, ptSetInfo = ptSetMods->atItems; j < 6; j++, ptSetInfo++)
		{
#line 1117
			D2ASSERT(ptSetInfo);
			if (ptItemStats->code == ptSetInfo->code)
			{
				nItem = j;
				nSet = nIndex;
				break;
			}
		}
	}
	if (nItem != -1)
	{
		ITEMSDataSetUniqueOrSetRow(hItem, nSet);
		ITEMSDataSetFlags(hItem, 16, 0);
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(nSet);
		ITEMSModsApply(4, hItem, ptSetMods, nItem, 0);
		return TRUE;
	}
	SeedSet((D2SEED *)ITEMSGetItemSeed(hItem), dwSeed);
	return FALSE;
}

static inline BOOL ITEMSAnyUntried(BYTE *abTried, int nCount)
{
	int j;

	for (j = 0; j < nCount; j++)
		if (!abTried[j])
			return TRUE;
	return FALSE;
}

BOOL __fastcall ITEMSMakeHiQuality(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	HIQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	struct QUALITYITEMSTXT *ptHiqualityMods;
	BYTE abTried[10];
	BYTE *pbTried;
	int nCount, nIndex, j;

	ptDataTblDesc = (HIQUALITYITEMMODSDATATBLDESC *)ItemTblsGetQualityItemDesc();
#line 1151
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1154
	D2ASSERT(ptItemStats);
	nCount = ptDataTblDesc->nSize;
	memset(abTried, 0, sizeof(abTried));
	if (ITEMSGetTypeThrowable(hItem) || ptItemStats->nodurability)
		nCount = 4;
	for (;;)
	{
		nIndex = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nCount);
		pbTried = &abTried[nIndex];
		if (*pbTried)
			continue;
		ptHiqualityMods = (struct QUALITYITEMSTXT *)ItemTblsGetQualityItem(nIndex);
#line 1172
		D2ASSERT(ptHiqualityMods);
		if (ITEMSModsTestQualityFits(hItem, ptHiqualityMods))
			break;
		*pbTried = 1;
		if (!ITEMSAnyUntried(abTried, nCount))
			return FALSE;

	}
	ITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	ITEMSModsApply(1, hItem, ptHiqualityMods, 0, 0);
	ITEMSAddRandomSkillStatsByType(hItem, ptCreate->nLevel);
	return TRUE;
}

static void __fastcall ITEMSMakeNormal(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	DWORD dwFileIdx;

	switch (ITEMSGetType(hItem))
	{
	case 40:
		dwFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			dwFileIdx = ptCreate->hSpawner->dwClassId;
		ITEMSDataSetUniqueOrSetRow(hItem, dwFileIdx);
		return;
	case 7:
		dwFileIdx = ptCreate->dwFileIndex;
		if (ptCreate->hSpawner)
			dwFileIdx = ptCreate->hSpawner->dwClassId;
		ITEMSDataSetUniqueOrSetRow(hItem, dwFileIdx);
		ITEMSDataSetFlags(hItem, 65536, 1);
		return;
	case 22:
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, TRUE), 0);
		return;
	case 18:
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, FALSE), 0);
		return;
	}
	ITEMSAddRandomSkillStatsByType(hItem, ptCreate->nLevel);
	if (ITEMSGetTypeHasInv(hItem) && !ITEMSGetTypeStackable(hItem) && (ITEMSIsWeapon(hItem) || ITEMSGetType(hItem) == 2 || ITEMSGetType(hItem) == 37) && SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100) < 33 && !ptCreate->dwNoSockets)
		ITEMSDataSetFlags(hItem, 2048, 1);
}

int __fastcall ITEMSFindBook(UNIT *hItem, BOOL fScroll)
{
	ITEMSTXT *ptItemStats;
	BOOKITEMMODSDATATBLDESC *ptBookModsDataTblDesc;
	BOOKSTXT *ptBookMods;
	BOOKSTXT *ptMod;
	int nIndex;
	DWORD i;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 803
	D2ASSERT(ptItemStats);
	ptBookModsDataTblDesc = (BOOKITEMMODSDATATBLDESC *)ItemTblsGetBookDesc();
#line 805
	D2ASSERT(ptBookModsDataTblDesc);
	ptBookMods = ptBookModsDataTblDesc->ptItemMods;
	nIndex = -1;
#line 808
	D2ASSERT(ptBookMods);
	for (i = 0, ptMod = ptBookMods; i < ptBookModsDataTblDesc->nSize; i++, ptMod++)
	{
#line 811
		D2ASSERT(ptMod);
		if (fScroll)
		{
			if (ptItemStats->code == ptMod->scrollspellcode)
			{
				nIndex = i;
				break;
			}
		}
		else
		{
			if (ptItemStats->code == ptMod->bookspellcode)
			{
				nIndex = i;
				break;
			}
		}
	}
	return nIndex;
}

int __fastcall ITEMSPercent(int nValue, int nPercent, int nMin)
{
	int nResult;

	nResult = nValue * nPercent / 100;
	if (nResult < nMin)
		return nMin;
	return nResult;
}

static int __fastcall ITEMSRollQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	GAME *ptGame;
	ITEMRATIOTXT *ptRatio;
	int nChance, nQuality;
	DWORD i;

	ptGame = SUnitGetGame(hItem);
#line 1466
	D2ASSERT(ptGame);
	ptRatio = (ITEMRATIOTXT *)ItemTblsGetItemRatio(hItem->dwClassId, ptGame->bDifficultyLevel);
#line 1468
	D2ASSERT(ptRatio);
	nChance = 0;
	nQuality = ITEMQUAL_LOW;
	for (i = 0; i < sgnItemsQualities; i++)
	{
		switch (sgadwItemsQualities[i])
		{
		case ITEMQUAL_UNIQUE:
			nChance = ptRatio->Unique - ptCreate->nLevel;
			nQuality = ITEMQUAL_UNIQUE;
			break;
		case ITEMQUAL_RARE:
			nChance = ptRatio->Rare - ptCreate->nLevel;
			nQuality = ITEMQUAL_RARE;
			break;
		case ITEMQUAL_SET:
			nChance = ptRatio->Set - ptCreate->nLevel;
			nQuality = ITEMQUAL_SET;
			break;
		case ITEMQUAL_MAGIC:
			nChance = ptRatio->Magic - ptCreate->nLevel / ptRatio->MagicDivisor;
			nQuality = ITEMQUAL_MAGIC;
			break;
		case ITEMQUAL_HIQUALITY:
			nChance = ptRatio->HiQuality - ptCreate->nLevel / ptRatio->HiQualityDivisor;
			nQuality = ITEMQUAL_HIQUALITY;
			break;
		case ITEMQUAL_NORMAL:
			nChance = ptRatio->Normal - ptCreate->nLevel / ptRatio->NormalDivisor;
			nQuality = ITEMQUAL_NORMAL;
			break;
		}
		if (nChance <= 0)
			nChance = 1;
		if (!ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nChance))
			return nQuality;
	}
	if (ptCreate->dwHiQualityDefault)
		return ITEMQUAL_HIQUALITY;
	else
		return ITEMQUAL_LOW;
}

static void __fastcall ITEMSClearMods(UNIT **phItem)
{
	DWORD i;

	ITEMSDataSetMagicPrefix(*phItem, -1);
	ITEMSDataSetMagicSuffix(*phItem, -1);
	for (i = 0; i < 3; i++)
	{
		ITEMSDataSetMagicPrefixAt(*phItem, -1, i);
		ITEMSDataSetMagicSuffixAt(*phItem, -1, i);
	}
	ITEMSDataSetRarePrefix(*phItem, -1);
	ITEMSDataSetRareSuffix(*phItem, -1);
	ITEMSDataSetUniqueOrSetRow(*phItem, -1);
}

static void __fastcall ITEMSMakeNormalSeeded(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD dwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, dwSeed);
	SeedSet((D2SEED *)ITEMSGetItemSeed(*phItem), dwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	ptCreate->dwQuality = ITEMQUAL_NORMAL;
	ITEMSMakeNormal(ptGame, *phItem, ptCreate);
}

static BOOL __fastcall ITEMSTryHiQuality(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, *pdwSeed);
	SeedSet((D2SEED *)ITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_HIQUALITY);
	ptCreate->dwQuality = ITEMQUAL_HIQUALITY;
	*pdwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
	return ITEMSMakeHiQuality(ptGame, *phItem, ptCreate);
}

static BOOL __fastcall ITEMSTryMagic(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, *pdwSeed);
	SeedSet((D2SEED *)ITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
	ptCreate->dwQuality = ITEMQUAL_MAGIC;
	*pdwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
	return ITEMSMakeMagic(phItem, ptCreate);
}

BOOL __fastcall ITEMSTryRare(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, *pdwSeed);
	SeedSet((D2SEED *)ITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_RARE);
	ptCreate->dwQuality = ITEMQUAL_RARE;
	*pdwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
	return ITEMSMakeRare(*phItem, ptCreate);
}

static inline void ITEMSInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 414
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEMSRandom(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 419
	D2ASSERT(nACValue <= nMaxAC);
	StatsUnitSetValue(hItem, 31, nACValue);
}

static inline void ITEMSInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	void *ptStatList;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 432
	D2ASSERT(ptItemStats);
	StatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
	StatsUnitSetValue(hItem, 21, ptItemStats->mindam);
	if (ptItemStats->maxmisdam)
	{
		ptStatList = (void *)StatsFindListByMask(hItem, 64);
		StatsListSetValueA(ptStatList, 159, ptItemStats->minmisdam);
		StatsListSetValueA(ptStatList, 160, ptItemStats->maxmisdam);
	}
}

BOOL __fastcall ITEMSInitStats(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate)
{
	ITEMSTXT *ptItemStats;
	UNIT *hItem;
	DWORD dwQuality, dwGold;
	int nGold, nDurability, nMaxDurability, nQuantity, nMin, nMax;
	int nMinStack;
	int nMaxStack;

	dwQuality = ITEMSDataGetModType(*phItem);
	if (ITEMSGetType(*phItem) == 4)
	{
		nGold = ptCreate->nLevel * 2 / 3;
		if (nGold <= 0)
			nGold = 1;
		dwGold = (SeedRand(&(*phItem)->tSeed, nGold * 60) + nGold * 15) / 8;
		if (!dwGold)
			dwGold = 1;
		UnitStatSet(*phItem, 14, dwGold);
	}
	else if (ITEMSGetType(*phItem) == 5 || ITEMSGetType(*phItem) == 6)
	{
		nMinStack = ITEMSGetTypeMinStack(*phItem);
#line 1807
		D2ASSERT(nMinStack >= 0);
		nMaxStack = ITEMSGetTypeMaxStack(*phItem);
#line 1809
		D2ASSERT(nMaxStack >= 0);
		nQuantity = ITEMSRandom(&(*phItem)->tSeed, nMaxStack - nMinStack) + nMinStack;
#line 1811
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(*phItem, 70, nQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats((*phItem)->dwClassId);
#line 1815
		D2ASSERT(ptItemStats);
		if (ITEMSIsArmor(*phItem))
		{
			StatsUnitSetValue(*phItem, 20, ptItemStats->block);
			StatsUnitSetValue(*phItem, 67, -ptItemStats->speed);
			nMaxDurability = ptItemStats->durability;
			nDurability = ITEMSRandom(&(*phItem)->tSeed, (DWORD)nMaxDurability / 2);
			nDurability += (DWORD)nMaxDurability / 2;
			if (nDurability >= 255)
				nDurability = 255;
			StatsUnitSetValue(*phItem, 72, nDurability);
			if (nMaxDurability >= 255)
				nMaxDurability = 255;
			StatsUnitSetValue(*phItem, 73, nMaxDurability);
			ITEMSInitArmorClass(*phItem);
		}
		else if (ITEMSIsWeapon(*phItem))
		{
			if (ITEMSGetTypeStackable(*phItem))
			{
				nMin = ITEMSGetTypeMinStack(*phItem);
				nQuantity = ITEMSRandom(&(*phItem)->tSeed, ITEMSGetTypeMaxStack(*phItem) - nMin) + nMin;
				if (dwQuality == ITEMQUAL_MAGIC || dwQuality == ITEMQUAL_RARE || dwQuality == ITEMQUAL_UNIQUE || ITEMSGetType(*phItem) == 38)
					nQuantity = 1;
				StatsUnitSetValue(*phItem, 70, nQuantity);
			}
			nMaxDurability = ptItemStats->durability;
			nDurability = (DWORD)nMaxDurability / 2;
			nDurability += ITEMSRandom(&(*phItem)->tSeed, nDurability);
			if (nDurability >= 255)
				nDurability = 255;
			StatsUnitSetValue(*phItem, 72, nDurability);
			if (nMaxDurability >= 255)
				nMaxDurability = 255;
			StatsUnitSetValue(*phItem, 73, nMaxDurability);
			ITEMSInitWeaponDamage(*phItem);
			StatsUnitSetValue(*phItem, 68, -ptItemStats->speed);
		}
		else
		{
			if (ITEMSGetTypeStackable(*phItem))
			{
				nMin = ITEMSGetTypeMinStack(*phItem);
				nMax = ITEMSGetTypeMaxStack(*phItem);
				if (ITEMSGetType(*phItem) == 18)
				{
					nQuantity = SeedRand(&(*phItem)->tSeed, 5) + 1;
					nQuantity += DrlgGetActNum(ptCreate->nLevel);
				}
				else
					nQuantity = ITEMSRandom(&(*phItem)->tSeed, nMax - nMin) + nMin;
				if (dwQuality == ITEMQUAL_MAGIC || dwQuality == ITEMQUAL_RARE || dwQuality == ITEMQUAL_UNIQUE)
					nQuantity = 1;
				StatsUnitSetValue(*phItem, 70, nQuantity);
			}
			if (ITEMSGetType(*phItem) == 11)
				ITEMSRollElixirKind(*phItem);
		}
	}
	hItem = *phItem;
	if (ITEMSGetType(hItem) == 10)
		ITEMSDataSetGfxIndex(hItem, SeedRand(&hItem->tSeed, 5));
	if (ITEMSGetType(hItem) == 12)
		ITEMSDataSetGfxIndex(hItem, SeedRand(&hItem->tSeed, 3));
	return ITEMSApplyQuality(ptGame, phItem, ptCreate);
}

typedef UNIT *(__fastcall *PFNSUNITCREATEW)(DWORD, DWORD, int, int, GAME *, GAMEROOM *, WORD, DWORD, DWORD);
#define SUnitCreateW ((PFNSUNITCREATEW)SUnitCreate)

UNIT *__fastcall ITEMSCreateFromRecord(GAME *ptGame, ITEMCREATE *ptCreate, BOOL fSeeds)
{
	UNIT *hNewItem;
	PLRINFO *ptPlayerInfo;
	CLIENT *ptClient;

	hNewItem = SUnitCreateW(UNIT_ITEM, ptCreate->dwClassId, ptCreate->nX, ptCreate->nY, ptCreate->ptGame, ptCreate->hRoom, ptCreate->wCreateFlags, ptCreate->dwMode, 0);
#line 1902
	D2ASSERT(hNewItem);
	if (fSeeds)
	{
		hNewItem->dwInitSeed = ptCreate->dwSeed;
		SeedSet(&hNewItem->tSeed, ptCreate->dwSeed);
		ITEMSSetItemSeedValue(hNewItem, ptCreate->dwItemSeed);
		SeedSet((D2SEED *)ITEMSGetItemSeed(hNewItem), ptCreate->dwItemSeed);
	}
	if (ptCreate->nLevel <= 0)
		ptCreate->nLevel = 1;
	ITEMSSetLevelId(hNewItem, ptCreate->nLevel);
	ITEMSDataSetFlags(hNewItem, 8192, 1);
	ITEMSDataSetPage(hNewItem, 255);
	ITEMSInitStats(ptGame, &hNewItem, ptCreate);
	if (ITEMSGetType(hNewItem) == 7)
	{
#line 1925
		D2ASSERT(ptCreate->hSpawner);
#line 1926
		D2ASSERT(UnitGetType(ptCreate->hSpawner) == UNIT_PLAYER);
		ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(ptCreate->hSpawner);
#line 1928
		D2ASSERT(ptPlayerInfo);
		ITEMSSetNameBuffer(hNewItem, (const char *)ptPlayerInfo);
		ITEMSDataSetEarLevel(hNewItem, StatsUnitGetValue(ptCreate->hSpawner, 12));
		ptClient = SUnitGetClient(ptCreate->hSpawner);
		ITEMSDataSetFlags(hNewItem, 32768, ClientTestFlags(ptClient, 4));
	}
	sgnItemsForcedPrefix = -1;
	sgnItemsForcedSuffix = -1;
	return hNewItem;
}

UNIT *__fastcall ITEMSRecreate(GAME *ptGame, ITEMCREATE *ptCreate)
{
	UNIT *hItem;
	DWORD dwClassId;

	dwClassId = ptCreate->dwClassId;
	hItem = SUnitCreateW(UNIT_ITEM, dwClassId, ptCreate->nX, ptCreate->nY, ptCreate->ptGame, ptCreate->hRoom, ptCreate->wCreateFlags, ptCreate->dwMode, 0);
#line 1965
	D2ASSERT(hItem);
	ptCreate->dwRecreate = 1;
	hItem->dwInitSeed = ptCreate->dwSeed;
	SeedSet(&hItem->tSeed, ptCreate->dwSeed);
	ITEMSSetItemSeedValue(hItem, ptCreate->dwItemSeed);
	SeedSet((D2SEED *)ITEMSGetItemSeed(hItem), ptCreate->dwItemSeed);
	ITEMSSetLevelId(hItem, ptCreate->nLevel);
	ITEMSDataSetPage(hItem, 255);
	ITEMSInitStats(ptGame, &hItem, ptCreate);
	ITEMSDataSetFlags(hItem, 16, ITEMSMaskFlags(ptCreate->dwFlags, 16));
	ITEMSDataSetFlags(hItem, 4096, ITEMSMaskFlags(ptCreate->dwFlags, 4096));
	ITEMSDataSetFlags(hItem, 2048, ITEMSMaskFlags(ptCreate->dwFlags, 2048));
	ITEMSDataSetFlags(hItem, 256, ITEMSMaskFlags(ptCreate->dwFlags, 256));
	ITEMSDataSetFlags(hItem, 131072, ITEMSMaskFlags(ptCreate->dwFlags, 131072));
	if (ITEMSGetType(hItem) == 4)
		UnitStatSet(hItem, 14, ptCreate->nQuantity);
	else
		StatsUnitSetValue(hItem, 70, ptCreate->nQuantity);
	StatsUnitSetValue(hItem, 72, ptCreate->nDurability);
	StatsUnitSetValue(hItem, 73, ptCreate->nMaxDurability);
	if (ITEMSGetType(hItem) == 7)
	{
		ITEMSSetNameBuffer(hItem, ptCreate->szName);
		ITEMSDataSetEarLevel(hItem, ptCreate->bEarLevel);
		ITEMSDataSetFlags(hItem, 32768, ITEMSMaskFlags(ptCreate->dwFlags, 32768));
	}
	sgnItemsForcedPrefix = -1;
	sgnItemsForcedSuffix = -1;
	return hItem;
}

UNIT *__fastcall ITEMSDropRandom(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, ITEMCREATE *ptCreateOut)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	UNIT *hItem;
	int eLevelId;
	int nLevel, nItemIndex;
	DWORD i;

	eLevelId = DungeonRoomGetLevelId(hRoom);
#line 2015
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	nItemIndex = ITEMSChooseItem(ptSeed, nLevel, ITEMTYPE_ANY, FALSE, FALSE);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.hSpawner = NULL;
		tCreate.ptSeed = ptSeed;
		tCreate.ptGame = ptGame;
		tCreate.dwMode = 3;
		tCreate.dwClassId = nItemIndex;
		tCreate.nX = tSpawn.nX;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (ptCreateOut)
			*ptCreateOut = tCreate;
		return hItem;
	}
	return NULL;
}

static int __fastcall ITEMSChooseItem(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
{
	int nItemIndex;
	int nGoldChance, nArmorChance, nWeaponChance, nWeaponLimit;
	int &snGoldIndex = sgnGoldIndexB;

	if (!(sgbGoldIndexGuardB & 1))
	{
		sgbGoldIndexGuardB |= 1;
		snGoldIndex = ItemTblsFindItemIndexByCode(ITEMCODE_GOLD);
	}
	nItemIndex = snGoldIndex;
#line 337
	D2ASSERT(snGoldIndex != -1);
#line 340
	D2ASSERT(nItemIndex != 0);
#line 341
	D2ASSERT(nLevelId <= BASE_GOLD_RAND);
	nGoldChance = BASE_GOLD_RAND - nLevelId;
	nWeaponChance = (nLevelId >> 1) + 10;
	if (nLevelId % 2)
		nWeaponChance++;
	nArmorChance = (nLevelId >> 1) + nGoldChance + 5;
	nWeaponLimit = nArmorChance + nWeaponChance;
	nWeaponChance = SeedRand(ptSeed, 100);
	if (nWeaponChance < nGoldChance)
		nItemIndex = snGoldIndex;
	else if (nWeaponChance < nArmorChance)
		nItemIndex = ITEMSChooseArmor(ptSeed, nLevelId, nType, fNoRarity);
	else if (nWeaponChance < nWeaponLimit)
		nItemIndex = ITEMSChooseWeapon(ptSeed, nLevelId, nType, fNoRarity);
	else if (nWeaponChance < 100)
		nItemIndex = ITEMSChooseOtherItem(ptSeed, nLevelId, nType, fNoRarity, fType28);
	else
	{
#line 399
		D2ASSERT(0);
		nItemIndex = 0;
	}
	return nItemIndex;
}

UNIT *__fastcall ITEMSDropGold(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	UNIT *hItem;
	int eLevelId;
	int nLevel;
	DWORD i;

	eLevelId = DungeonRoomGetLevelId(hRoom);
#line 2056
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	if (!sgnItemsGoldIndex)
		ItemTblsFindItemByCode(ITEMCODE_GOLD, &sgnItemsGoldIndex);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.hSpawner = NULL;
		tCreate.ptSeed = ptSeed;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = sgnItemsGoldIndex;
		tCreate.dwMode = 3;
		tCreate.nX = tSpawn.nX;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (hItem)
			ITEMSDataSetFlags(hItem, 8192, 0);
		return hItem;
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropArmor(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	DWORD i;

	eLevelId = DungeonRoomGetLevelId(hRoom);
#line 2104
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	nItemIndex = ITEMSChooseArmor(ptSeed, nLevel, nType, fNoRarity);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.hSpawner = hSpawner;
		tCreate.ptGame = ptGame;
		tCreate.ptSeed = ptSeed;
		tCreate.dwClassId = nItemIndex;
		tCreate.nX = tSpawn.nX;
		tCreate.dwMode = 3;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		tCreate.dwHiQualityDefault = 1;
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropWeapon(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	DWORD i;

	eLevelId = DungeonRoomGetLevelId(hRoom);
#line 2143
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	do
		nItemIndex = ITEMSChooseWeapon(ptSeed, nLevel, nType, fNoRarity);
	while (!ITEMSTestTypeBitfieldSecondBit(nItemIndex) || nItemIndex == -1);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.hSpawner = hSpawner;
		tCreate.ptSeed = ptSeed;
		tCreate.nX = tSpawn.nX;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nItemIndex;
		tCreate.dwMode = 3;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		tCreate.dwHiQualityDefault = 1;
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropOtherItem(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner)
{
	ITEMCREATE tCreate;
	ITEMLEVELDATA *ptLevelData;
	COLPOINT tCoord, tSpawn;
	D2SEED *ptSeed;
	GAMEROOM *hSpawnRoom;
	int eLevelId;
	int nLevel, nItemIndex;
	BOOL fMonster;
	DWORD i;

	eLevelId = DungeonRoomGetLevelId(hRoom);
#line 2190
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	if (DungeonRoomIsTown(hRoom))
		nLevel = 1;
	else
	{
		nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
		if (nLevel > 1)
			nLevel--;
	}
	fMonster = FALSE;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	if (hSpawner && UnitGetType(hSpawner) == UNIT_MONSTER)
		fMonster = TRUE;
	nItemIndex = ITEMSChooseOtherItem(ptSeed, nLevel, nType, fNoRarity, fMonster);
	tCoord = *ptCoord;
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.hSpawner = hSpawner;
		tCreate.ptSeed = ptSeed;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nItemIndex;
		tCreate.nX = tSpawn.nX;
		tCreate.dwMode = 3;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	}
	return NULL;
}

UNIT *__fastcall ITEMSDropFromUnit(GAME *ptGame, UNIT *hUnit, DWORD dwQuality, int *pnLevel, ITEMCREATE *ptCreateOut, int nType, BOOL fNoRarity)
{
	ITEMCREATE tCreate;
	ITEMSTXT *ptItemStats;
	COLPOINT tPos, tSpawn;
	GAMEROOM *hRoom, *hSpawnRoom;
	UNIT *hItem;
	BOOL fMonster;
	int nItemIndex;
	int nTries;
	D2SEED *ptSeed;
	DWORD i;

#line 2237
	D2ASSERT(ptGame);
	ptSeed = &hUnit->tSeed;
	fMonster = FALSE;
	if (hUnit && UnitGetType(hUnit) == UNIT_MONSTER)
		fMonster = TRUE;
	*pnLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
	if (!UNIT7(hUnit)->dwDropItemCode)
	{
		nItemIndex = ITEMSChooseItem(ptSeed, *pnLevel, nType, fNoRarity, fMonster);
		if (dwQuality == ITEMQUAL_MAGIC)
		{
			nTries = 0;
			ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(nItemIndex);
			while (!ptItemStats || !(ptItemStats->bitfield1 & 1))
			{
				if (nTries > 10)
					nItemIndex = ITEMSChooseWeapon(&hUnit->tSeed, *pnLevel, nType, fNoRarity);
				else
					nItemIndex = ITEMSChooseItem(&hUnit->tSeed, *pnLevel, nType, fNoRarity, fMonster);
				ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(nItemIndex);
				nTries++;
			}
		}
	}
	else
	{
		nItemIndex = ItemTblsFindItemIndexByCode(UNIT7(hUnit)->dwDropItemCode);
#line 2268
		D2ASSERT(nItemIndex != -1);
	}
	UnitGetPosition(hUnit, (GAMECOORD *)&tPos);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.ptSeed = NULL;
		tCreate.nX = tSpawn.nX;
		tCreate.hSpawner = hUnit;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nItemIndex;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.dwMode = 3;
		tCreate.dwQuality = dwQuality;
		tCreate.nLevel = *pnLevel;
		tCreate.wCreateFlags = 1;
		hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (ptCreateOut)
			*ptCreateOut = tCreate;
		return hItem;
	}
	return NULL;
}

UNIT *__fastcall ITEMSCreate(UNIT *hSpawner, DWORD dwClassId, GAME *ptGame, DWORD dwMode, DWORD dwQuality, DWORD dwNoSockets, int nLevel, BOOL fSeeds, DWORD dwSeed, DWORD dwItemSeed)
{
	ITEMCREATE tCreate;
	UNIT *hItem;
	DWORD i;
	if (nLevel <= 0)
		nLevel = 1;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwClassId = dwClassId;
	tCreate.dwMode = dwMode;
	tCreate.dwQuality = dwQuality;
	tCreate.hSpawner = hSpawner;
	tCreate.ptSeed = NULL;
	tCreate.ptGame = ptGame;
	tCreate.nX = 0;
	tCreate.nY = 0;
	tCreate.hRoom = NULL;
	tCreate.wCreateFlags = 1;
	tCreate.dwNoSockets = dwNoSockets;
	tCreate.dwSeed = dwSeed;
	tCreate.dwItemSeed = dwItemSeed;
	if (nLevel == -1)
		tCreate.nLevel = ITEMSGetUnitLevel(hSpawner, LEVEL_ID_NONE);
	else
		tCreate.nLevel = nLevel;
	if (tCreate.nLevel <= 0)
		tCreate.nLevel = 1;
	hItem = ITEMSCreateFromRecord(ptGame, &tCreate, fSeeds);
	ITEMSDataSetFlags(hItem, 16, 1);
	return hItem;
}

void __fastcall ITEMSUnitFree(GAME *ptGame, UNIT *hUnit)
{
	if (ITEMSGetTypeHasInv(hUnit))
	{
		SUnitFreeInventory(ptGame, hUnit);
		INVENTORYDestroy(hUnit->ptInventory);
		hUnit->ptInventory = NULL;
	}
	ITEMSRemoveUnique(ptGame, hUnit);
	StatsUnitFreeStats(hUnit);
	EventUnitFree(ptGame, hUnit);
}

void __fastcall GameFreeMissileUnits(GAME *ptGame)
{
	UNIT *hUnit;
	int i;

	for (i = 0; i < 128; i++)
	{
		hUnit = ptGame->pUnitList[UNIT_MISSILE][i];
		while (hUnit)
		{
			if (hUnit->dwMode != 6)
			{
				SUnitFree(ptGame, hUnit);
				hUnit = ptGame->pUnitList[UNIT_MISSILE][i];
			}
			else
				hUnit = SUnitGetNextInList(hUnit);
		}
	}
}

static void __fastcall sDestroyItemReferences(GAME *ptGame, UNIT *hPlayer, void *pArg);

void __fastcall ITEMSFree(GAME *ptGame, UNIT *hItem)
{
	SUnitForEachPlayer(ptGame, sDestroyItemReferences, hItem);
	SUnitFree(ptGame, hItem);
}

static void __fastcall sDestroyItemReferences(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	void *ptInventory;
	void *hNode;
	void *hCursor;

	ptInventory = hPlayer->ptInventory;
	for (hNode = INVENTORYGetCategoryListHead(ptInventory); hNode; hNode = (void *)INVENTORYNodeGetNext(hNode))
	{
		if ((void *)INVENTORYNodeGetKeyA(hNode) == pArg)
		{
			ErrorManagerLog("[JON MORIN TESTING] sDestroyItemReferences - In Inventory\n");
			INVENTORYRemoveItem(ptInventory, pArg);
			return;
		}
	}
	hCursor = (void *)INVENTORYGetCursorItem(ptInventory);
	if (hCursor && hCursor == pArg)
	{
		ErrorManagerLog("[JON MORIN TESTING] sDestroyItemReferences - In Hand\n");
		INVENTORYSetCursorItem(ptInventory, 0);
	}
}

BOOL __fastcall ITEMSIsInInventory(UNIT *hUnit, UNIT *hItem, INVENTORY *hOtherInventory)
{
	INVENTORY *hInventory;
	INVLISTNODE *pNode;

	hInventory = hUnit->ptInventory;
#line 2513
	D2ASSERT(hInventory);
	if (hOtherInventory)
		hInventory = hOtherInventory;
	if (hItem == (UNIT *)INVENTORYGetCursorItem(hInventory))
		return TRUE;
	for (pNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); pNode; pNode = (INVLISTNODE *)INVENTORYNodeGetNext(pNode))
	{
		if (hItem == (UNIT *)INVENTORYNodeGetKeyA(pNode))
			return TRUE;
	}
	return FALSE;
}

UNIT *__fastcall ITEMSFindByType(UNIT *hUnit, DWORD dwType)
{
	INVLISTNODE *pNode; INVENTORY *hInventory;
	UNIT *hItem;

	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return NULL;
	hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
	if (hItem && dwType == ITEMSGetTypeCode(hItem))
		return hItem;
	for (pNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); pNode; pNode = (INVLISTNODE *)INVENTORYNodeGetNext(pNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(pNode);
		if (dwType == ITEMSGetTypeCode(hItem) && (BYTE)ITEMSDataGetPage(hItem) != 1)
			return hItem;
	}
	return NULL;
}

void __fastcall ITEMSSetForcedPrefix(int nPrefix)
{
	MAGICITEMMODSDATATBLDESC *ptDesc;
	int nBase;

	if (nPrefix == -1)
		return;
	ptDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	nBase = ptDesc->ptPrefixes - ptDesc->ptItemMods;
	if ((int)((DWORD)nBase + (DWORD)nPrefix) >= nBase && nPrefix <= &ptDesc->ptItemMods[ptDesc->nSize] - ptDesc->ptPrefixes + nBase)
	{
		sgnItemsForcedPrefix = nPrefix;
		return;
	}
#line 2699
	D2ASSERT(0);
}

void __fastcall ITEMSSetForcedSuffix(int nSuffix)
{
	MAGICITEMMODSDATATBLDESC *ptDesc;
	int nBase, nNum;

	if (nSuffix == -1)
		return;
	ptDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	nBase = ptDesc->ptSuffixes - ptDesc->ptItemMods;
	nNum = ptDesc->ptPrefixes - ptDesc->ptSuffixes;
	if ((int)((DWORD)nBase + (DWORD)nSuffix) >= nBase && nSuffix <= nNum + nBase)
		sgnItemsForcedSuffix = nSuffix;
	else
	{
#line 2719
		D2ASSERT(0);
	}
}

int __fastcall ITEMSGetUnitLevel(UNIT *hUnit, int eLevelId)
{
	ITEMLEVELDATA *ptLvlData;
	GAME *ptGame;
	int nLevel;

	if (UnitGetType(hUnit) == UNIT_MONSTER)
		return StatsUnitGetValue(hUnit, 12);
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		nLevel = StatsUnitGetBaseValue(hUnit, 12);
		if (nLevel > 0)
			return nLevel;
		return 1;
	}
	if (hUnit)
		eLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hUnit));
	else
	{
#line 2797
		D2ASSERT(eLevelId != LEVEL_ID_NONE);
	}
	ptLvlData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	ptGame = SUnitGetGame(hUnit);
#line 2802
	D2ASSERT(ptLvlData);
	nLevel = ptLvlData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 0)
		return nLevel;
	return 1;
}

void __fastcall ITEMSFreeUniqueLists(GAME *ptGame)
{
	ITEMUNIQUENODE **pptHead, *ptNode, *ptNext;
	int i;

#line 2816
	D2ASSERT(ptGame);
	for (i = 0, pptHead = ptGame->aptUniqueItems; i < MAX_UNIQUE_ITEMS; i++, pptHead++)
	{
		for (ptNode = *pptHead; ptNode; ptNode = ptNext)
		{
			ptNext = ptNode->ptNext;
#line 2822
			D2FREEPOOL(ptGame->pMemPool, ptNode);
		}
		*pptHead = NULL;
	}
}

void __fastcall ITEMSWear(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	BOOL fArmor, fWeapon;
	DWORD dwChance;
	int nDurability;

	fArmor = ITEMSIsArmor(hItem);
	fWeapon = ITEMSIsWeapon(hItem);
	if (!fArmor && !fWeapon)
		return;
	if (!ITEMSTestTypeHasDurability(hItem))
		return;
	dwChance = 5;
	if (fArmor)
		dwChance = 10;
	if (SeedRand(&hUnit->tSeed, 100) >= dwChance)
		return;
	nDurability = (DWORD)StatsUnitGetValue(hItem, 72) - 1;
	if (nDurability > 0)
	{
		StatsUnitSetValue(hItem, 72, nDurability);
		SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, nDurability);
		return;
	}
	if (!fWeapon && !ITEMSDataTestFlags(hItem, 256))
	{
		ITEMSModeBreakItem(ptGame, hUnit, hItem);
		return;
	}
	StatsUnitSetValue(hItem, 72, 0);
	SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, 0);
}

void __fastcall ITEMSFillCreate(GAME *ptGame, ITEMCREATE *ptCreate, UNIT *hItem, DWORD dwRecreate)
{
	int nQuantity;
	DWORD i;

	for (i = 0; i < sizeof(ITEMCREATE) / sizeof(DWORD); i++)
		((DWORD *)ptCreate)[i] = 0;
	ptCreate->ptGame = ptGame;
	ptCreate->nLevel = ITEMSGetLevelId(hItem);
	if (ptCreate->nLevel <= 0)
		ptCreate->nLevel = 1;
	ptCreate->dwClassId = hItem->dwClassId;
	ptCreate->dwMode = hItem->dwMode;
	ptCreate->dwQuality = ITEMSDataGetModType(hItem);
	ptCreate->nX = UnitGetX(hItem);
	ptCreate->nY = UnitGetY(hItem);
	if (ITEMSGetType(hItem) == 4)
		ptCreate->nQuantity = StatsUnitGetValue(hItem, 14);
	else if (ITEMSGetTypeStackable(hItem))
	{
		nQuantity = StatsUnitGetValue(hItem, 70);
#line 2883
		D2ASSERT(nQuantity >= 0);
		ptCreate->nQuantity = nQuantity;
	}
	ptCreate->wCreateFlags = 1;
	ptCreate->ptSeed = &hItem->tSeed;
	ptCreate->dwSeed = hItem->dwInitSeed;
	ptCreate->dwItemSeed = ITEMSGetItemSeedValue(hItem);
	ptCreate->dwFileIndex = ITEMSDataGetUniqueOrSetRow(hItem);
	ptCreate->dwFlags = ITEMSDataGetFlags(hItem);
	ptCreate->nDurability = StatsUnitGetValue(hItem, 72);
	ptCreate->nMaxDurability = StatsUnitGetBaseValue(hItem, 73);
	ptCreate->dwFileIndex = ITEMSDataGetUniqueOrSetRow(hItem);
	ptCreate->dwRecreate = dwRecreate;
	if (ITEMSGetType(hItem) == 7)
	{
		strcpy(ptCreate->szName, ITEMSGetNameBuffer(hItem));
		ptCreate->bEarLevel = ITEMSDataGetEarLevel(hItem);
	}
}

void __fastcall ITEMSDropGoldPiles(GAME *ptGame, UNIT *hUnit, DWORD dwGold)
{
	COLPOINT tPos, tSpawn;
	GAMEROOM *hRoom;
	UNIT *hGold;
	DWORD dwAll, dwTotal, dwPile;
	int nGoldIndex;

	if (!ItemTblsFindItemByCode(ITEMCODE_GOLD, &nGoldIndex))
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	dwTotal = 0;
	dwAll = dwGold;
	while (dwTotal < dwAll)
	{
		if (dwGold > 2000000000)
			dwPile = 2000000000;
		else
			dwPile = dwGold;
		dwTotal += dwPile;
		dwGold -= dwPile;
		UnitGetPosition(hUnit, (GAMECOORD *)&tPos);
		hRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
		if (hRoom)
		{
			hGold = ITEMSCreate(hUnit, nGoldIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, FALSE, 0, 0);
			if (hGold)
			{
				UnitStatSet(hGold, 14, dwPile);
				UnitSetMode(hGold, 3);
				UnitInitPosition(hGold, hRoom, tSpawn.nX, tSpawn.nY);
				UnitSetCollision(hGold, hRoom, tSpawn.nX, tSpawn.nY);
				AddUnitToRoom(hGold, (DUNGEONROOM *)hRoom);
				hGold->dwFlags0 |= 4098;
				UnitSetMode(hGold, 3);
				hGold->dwFlags0 |= 33554432;
			}
		}
	}
}

void __fastcall ITEMSAddGold(GAME *ptGame, UNIT *hUnit, DWORD dwAmount)
{
	DWORD dwMax, dwGold;

	dwMax = UnitCalcGoldLimit(hUnit);
	dwGold = StatsUnitGetValue(hUnit, 14);
	if (dwGold == dwMax)
	{
		ITEMSDropGoldPiles(ptGame, hUnit, dwAmount);
		return;
	}
	if (dwGold + dwAmount > dwMax)
	{
		UnitStatAdd(hUnit, 14, dwMax - dwGold);
		ITEMSDropGoldPiles(ptGame, hUnit, dwGold - dwMax + dwAmount);
		return;
	}
	UnitStatAdd(hUnit, 14, dwAmount);
}

void __fastcall ITEMSDropEar(GAME *ptGame, UNIT *hUnit)
{
	COLPOINT tPos, tSpawn;
	GAMEROOM *hRoom;
	UNIT *hEar;
	void *ptItem;
	int nEarIndex;

	ptItem = (void *)ItemTblsFindItemByCode(ITEMCODE_EAR, &nEarIndex);
#line 2988
	D2ASSERT(ptItem);
	UnitGetPosition(hUnit, (GAMECOORD *)&tPos);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	hRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
	if (!hRoom)
		return;
	hEar = ITEMSCreate(hUnit, nEarIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, FALSE, 0, 0);
	if (!hEar)
		return;
	UnitSetMode(hEar, 3);
	UnitInitPosition(hEar, hRoom, tSpawn.nX, tSpawn.nY);
	UnitSetCollision(hEar, hRoom, tSpawn.nX, tSpawn.nY);
	AddUnitToRoom(hEar, (DUNGEONROOM *)hRoom);
	hEar->dwFlags0 |= 33558530;
}

DWORD __fastcall ITEMSGetHealingPotion(UNIT *hUnit)
{
	GAMEROOM *hRoom;
	GAME *ptGame;
	BYTE bAct;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 3023
	D2ASSERT(hRoom);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptGame = SUnitGetGame(hUnit);
	if (ptGame && ptGame->bDifficultyLevel > 0)
		bAct += 2;
	if (!(bAct < sgnItemsHealingPotions)) {
		return sgadwItemsHealingPotions[arrsize(sgadwItemsHealingPotions) - 1]; }
	return sgadwItemsHealingPotions[bAct];
}

DWORD __fastcall ITEMSGetManaPotion(UNIT *hUnit)
{
	GAMEROOM *hRoom;
	GAME *ptGame;
	BYTE bAct;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 3054
	D2ASSERT(hRoom);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptGame = SUnitGetGame(hUnit);
	if (ptGame && ptGame->bDifficultyLevel > 0)
		bAct += 2;
	if (!(bAct < sgnItemsManaPotions)) {
		return sgadwItemsManaPotions[arrsize(sgadwItemsManaPotions) - 1]; }
	return sgadwItemsManaPotions[bAct];
}

UNIT *__fastcall ITEMSDuplicate(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	void *pInventory;
	ITEMCREATE tCreate;
	UNIT *hNewItem;
	UNIT *hNewItemItem;
	UNIT *hInItem;
	void *pNode;
	int nResult;

	ITEMSFillCreate(ptGame, &tCreate, hItem, 1);
	hNewItem = ITEMSRecreate(ptGame, &tCreate);
#line 3080
	D2ASSERT(hNewItem);
	ITEMSDataSetPage(hNewItem, ITEMSDataGetPage(hItem));
	if (ITEMSModeHasContents(hItem))
	{
		pInventory = hItem->ptInventory;
		for (pNode = INVENTORYGetCategoryListHead(pInventory); pNode; pNode = (void *)INVENTORYNodeGetNext(pNode))
		{
			hInItem = (UNIT *)INVENTORYNodeGetKeyA(pNode);
			ITEMSFillCreate(ptGame, &tCreate, hInItem, 1);
			hNewItemItem = ITEMSRecreate(ptGame, &tCreate);
#line 3095
			D2ASSERT(hNewItemItem);
			ITEMSDataSetPage(hNewItemItem, ITEMSDataGetPage(hInItem));
			INVENTORYModeClearItemFlags(ptGame, hNewItemItem);
			ITEMSDataSetCmdFlags(hNewItemItem, 1, 0);
			UnitSetMode(hNewItemItem, 4);
			if (!ITEMSModeSocketGem(ptGame, hOwner, hNewItemItem->dwId, hNewItem->dwId, &nResult, FALSE, TRUE, FALSE))
			{
#line 3107
				D2ASSERT(0);
			}
		}
	}
	INVENTORYModeClearItemFlags(ptGame, hNewItem);
	ITEMSDataSetCmdFlags(hNewItem, 1, 0);
	return hNewItem;
}

void __fastcall ITEMSFreeAll(GAME *ptGame)
{
	UNIT *hUnit, *hNext;
	int i;

	for (i = 0; i < 128; i++)
	{
		for (hNext = ptGame->pUnitList[UNIT_ITEM][i]; hNext; )
		{
			hUnit = hNext;
			hNext = SUnitGetNextInList(hUnit);
			SUnitFree(ptGame, hUnit);
		}
	}
}
