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

#define ITEMTYPE_ANY		57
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
	ITEMQUAL_MAGIC }; extern const int PLACEHOLDER_UnreferencedData_6fd57d3c = 4;

static inline DWORD ITEMSRandom(D2SEED *ptSeed, DWORD dwMax)
{
	if (dwMax)
		return SeedRand(ptSeed, dwMax);
	else
		return 0;
}

static inline void ITEMSChooseListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
#line 89
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ITEMCHOOSENODE *ptNode = &ptChooseList[*pnCount];
	int nNext = *pnCount + 1;
	ptNode->ptStat = ptStat;
	ptNode->nIndex = nIndex;
	*pnCount = nNext;
}

static inline ITEMCHOOSENODE *ITEMSChooseListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
#line 105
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
#line 128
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

static inline BOOL ITEMSCanSpawn(D2SEED *ptSeed, ITEMSTXT *ptStat, int nLevelId, int nType, BOOL fNoRarity)
{
	BYTE bAct;
	int nChance;

	if (nLevelId <= 0)
		nLevelId = 1;
	if (ptStat->spawnable != 1 || ptStat->completed != 1 || ptStat->quest || ptStat->level > nLevelId)
		return FALSE;
	if (!fNoRarity)
	{
		bAct = DrlgGetActNum(nLevelId);
		nChance = ptStat->rarity - bAct;
		if (nChance > 0 && SeedRand(ptSeed, nChance))
			return FALSE;
	}
	if (nType != ITEMTYPE_ANY && ptStat->type != nType)
		return FALSE;
	return TRUE;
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
#line 213
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
#line 216
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
#line 224
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
#line 227
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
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
#line 247
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
#line 250
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
#line 258
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
#line 261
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
#line 278
	D2ASSERT(snGoldIndex != -1);
	ptDesc = (ITEMSTATSDATATBLDESC *)ItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptMiscStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = &ptDesc->ptItemStats[ptDesc->nSize] - ptItemStats;
	nCount = 0;
#line 286
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
#line 289
		D2ASSERT(ptStat);
		if ((fType28 || ptStat->type != 40) && ITEMSCanSpawn(ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
#line 299
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
#line 302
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

#line 507
	D2ASSERT(ptGame);
#line 508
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
#line 524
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
#line 551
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
#line 891
	D2ASSERT(ptGame);
	ptRatio = (ITEMRATIOTXT *)((void *(__stdcall *)(DWORD, BYTE))ItemTblsGetItemRatio)(dwClassId, ptGame->bDifficultyLevel);
#line 893
	D2ASSERT(ptRatio);
	nChance = 0;
	nQuality = 0;
	for (pnQuality = sganItemsMagicQualities; pnQuality < &sganItemsMagicQualities[4]; pnQuality++)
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

static inline BOOL ITEMSMakeUnique(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	UNIQUEITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	UNIQUEITEMSTXT *ptUniqueMods;
	int nDurability, nMaxDurability;
	WORD wVersion;
	int i;

	ptDataTblDesc = (UNIQUEITEMMODSDATATBLDESC *)ItemTblsGetUniqueItemDesc();
#line 600
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 603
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
	wVersion = ITEMSDataGetVersion(hItem);
	if (ptCreate->dwRecreate)
	{
		ptUniqueMods = (UNIQUEITEMSTXT *)ItemTblsGetUniqueItem(ptCreate->dwFileIndex);
#line 622
		D2ASSERTMSG(ptItemStats->code == ptUniqueMods->code, "Unique Item being created did not have nModClass set!");
		ITEMSDataSetUniqueOrSetRow(hItem, ptCreate->dwFileIndex);
#line 624
		D2ASSERTMSG(wVersion >= ptUniqueMods->wVersion, "Unique Item being created had the wrong item version set!");
		if (ITEMSAddUniqueToGame(ptGame, hItem, ptCreate->dwRecreate))
		{
			ITEMSDataSetFlags(hItem, 16, 0);
			ITEMSModsApply(3, hItem, ptUniqueMods, 0, 0);
			return TRUE;
		}
#line 633
		D2FATAL("Could not insert a recreated unique item into game unique item list!");
	}
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		ptUniqueMods = (UNIQUEITEMSTXT *)ItemTblsGetUniqueItem(i);
#line 641
		D2ASSERT(ptUniqueMods);
		if (ptUniqueMods->wVersion <= wVersion && ptItemStats->code == ptUniqueMods->code && (!ITEMSIsUniqueInGame(ptGame, i) || ptItemStats->quest))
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

static BOOL __fastcall ITEMSTryRare(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed);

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
	if (ITEMSIsMagicOnly(*phItem) && !ITEMSTestModTypeMagicOrAbove(*phItem))
		ITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
	if (ITEMSIsNormalOnly(*phItem))
		ITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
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
		if (ITEMSMakeHiQuality(*phItem, ptCreate->nLevel))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_RARE:
		ITEMSDataSetRarePrefix(*phItem, -1);
		ITEMSDataSetRareSuffix(*phItem, -1);
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeRare(*phItem, ptCreate->nLevel))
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
		return TRUE;
	case ITEMQUAL_SET:
		ITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeSet(*phItem))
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
#line 1219
		D2ASSERT(0);
		return FALSE;
		break;
	}
	return TRUE;
}

static BOOL __fastcall ITEMSIsUniqueInGame(GAME *ptGame, int nClass)
{
#line 423
	D2ASSERT(ptGame);
#line 424
	D2ASSERT(nClass < MAX_UNIQUE_ITEMS);
	return ptGame->aptUniqueItems[nClass] != NULL;
}

static BOOL __fastcall ITEMSAddUniqueToGame(GAME *ptGame, UNIT *hItem, BOOL fRecreate)
{
	ITEMSTXT *ptItemStats;
	ITEMUNIQUENODE *ptNewNode;
	ITEMUNIQUENODE *ptHead;
	int nModClass;

#line 455
	D2ASSERT(ptGame);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (ITEMSDataGetModType(hItem) == ITEMQUAL_UNIQUE && ITEMSIsUniqueInGame(ptGame, ITEMSDataGetUniqueOrSetRow(hItem)) && !fRecreate && !ptItemStats->quest)
		return FALSE;
	nModClass = ITEMSDataGetUniqueOrSetRow(hItem);
#line 463
	D2ASSERT(nModClass < MAX_UNIQUE_ITEMS);
	ptHead = ptGame->aptUniqueItems[nModClass];
#line 465
	ptNewNode = (ITEMUNIQUENODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(ITEMUNIQUENODE));
#line 466
	D2ASSERT(ptNewNode);
	memset(ptNewNode, 0, sizeof(ITEMUNIQUENODE));
	ptNewNode->hItem = hItem;
	ptNewNode->ptNext = ptHead;
	ptGame->aptUniqueItems[nModClass] = ptNewNode;
	return TRUE;
}

static BOOL __fastcall ITEMSMakeMagic(UNIT **phItem, ITEMCREATE *ptCreate)
{
	BOOL fNeedSuffix;

	fNeedSuffix = FALSE;
	if (sgnItemsForcedPrefix != -1)
	{
		ITEMSDataSetMagicPrefix(*phItem, sgnItemsForcedPrefix);
		ITEMSDataSetMagicPrefixAt(*phItem, ITEMSChooseMagicAffix(*phItem, TRUE, TRUE, TRUE), 0);
	}
	else if (sgnItemsForcedSuffix == -1)
	{
		ITEMSDataSetMagicPrefixAt(*phItem, ITEMSChooseMagicAffix(*phItem, FALSE, TRUE, TRUE), 0);
		if (ITEMSDataGetMagicPrefixAt(*phItem, 0) == (DWORD)-1)
			fNeedSuffix = TRUE;
	}
	if (sgnItemsForcedSuffix != -1)
	{
		ITEMSDataSetMagicSuffix(*phItem, sgnItemsForcedSuffix);
		ITEMSDataSetMagicSuffixAt(*phItem, ITEMSChooseMagicAffix(*phItem, TRUE, TRUE, FALSE), 0);
	}
	else if (sgnItemsForcedPrefix == -1)
		ITEMSDataSetMagicSuffixAt(*phItem, ITEMSChooseMagicAffix(*phItem, fNeedSuffix, TRUE, FALSE), 0);
	if (ITEMSDataGetMagicPrefixAt(*phItem, 0) == (DWORD)-1 && ITEMSDataGetMagicSuffixAt(*phItem, 0) == (DWORD)-1)
		return FALSE;
	ITEMSDataSetFlags(*phItem, 16, 0);
	ITEMSAddRandomSkillStatsByType(*phItem, ptCreate->nLevel);
	return TRUE;
}

static void __fastcall ITEMSMakeNormal(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	DWORD dwFileIdx;
	int nChance;

#line 817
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
	if (ITEMSDataGetVersion(hItem) < 100 && ITEMSGetTypeHasInv(hItem) && !ITEMSGetTypeStackable(hItem) && ITEMSGetTypeGemSockets(hItem))
	{
		nChance = SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
		if (((ptCreate->dwFlags & 2048) || nChance < 33) && !ptCreate->dwNoSockets)
			ITEMSDataSetFlags(hItem, 2048, 1);
	}
}

static int __fastcall ITEMSRollQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	GAME *ptGame;
	ITEMRATIOTXT *ptRatio;
	int nChance, nQuality;
	DWORD i;

	ptGame = SUnitGetGame(hItem);
#line 946
	D2ASSERT(ptGame);
	ptRatio = (ITEMRATIOTXT *)ItemTblsGetItemRatio(hItem->dwClassId, ptGame->bDifficultyLevel);
#line 948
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
	return ITEMSMakeHiQuality(*phItem, ptCreate->nLevel);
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

static BOOL __fastcall ITEMSTryRare(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, *pdwSeed);
	SeedSet((D2SEED *)ITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_RARE);
	ptCreate->dwQuality = ITEMQUAL_RARE;
	*pdwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
	return ITEMSMakeRare(*phItem, ptCreate->nLevel);
}

static inline void ITEMSInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 390
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEMSRandom(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 395
	D2ASSERT(nACValue <= nMaxAC);
	StatsUnitSetValue(hItem, 31, nACValue);
}

static inline void ITEMSInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	void *ptStatList;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 408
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
#line 1278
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
	else if (ITEMSGetQuiver(*phItem))
	{
		nMinStack = ITEMSGetTypeMinStack(*phItem);
#line 1296
		D2ASSERT(nMinStack >= 0);
		nMaxStack = ITEMSGetTypeMaxStack(*phItem);
#line 1298
		D2ASSERT(nMaxStack >= 0);
		nQuantity = ITEMSRandom(&(*phItem)->tSeed, nMaxStack - nMinStack) + nMinStack;
#line 1300
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(*phItem, 70, nQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats((*phItem)->dwClassId);
#line 1304
		D2ASSERT(ptItemStats);
		if (ITEMSIsA(*phItem, 50))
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
		else if (ITEMSIsA(*phItem, 45))
		{
			if (ITEMSGetTypeStackable(*phItem))
			{
				nMin = ITEMSGetTypeMinStack(*phItem);
				nQuantity = ITEMSRandom(&(*phItem)->tSeed, ITEMSGetTypeMaxStack(*phItem) - nMin) + nMin;
#line 1325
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
#line 1343
				if (ITEMSGetType(*phItem) == 18)
#line 1349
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
#line 1250
	if (ITEMSGetType(hItem) == 10)
		ITEMSDataSetGfxIndex(hItem, SeedRand(&hItem->tSeed, 5));
#line 1257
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
	CLIENT *hClient;
	int nMaxDurability;

	hNewItem = SUnitCreateW(UNIT_ITEM, ptCreate->dwClassId, ptCreate->nX, ptCreate->nY, ptCreate->ptGame, ptCreate->hRoom, ptCreate->wCreateFlags, ptCreate->dwMode, 0);
#line 1391
	D2ASSERT(hNewItem);
	ITEMSDataSetFlags(hNewItem, 524288, 1);
	ITEMSDataSetVersion(hNewItem, ptCreate->wVersion);
	if (fSeeds || ptCreate->dwRecreate)
	{
		hNewItem->dwInitSeed = ptCreate->dwSeed;
		SeedSet(&hNewItem->tSeed, ptCreate->dwSeed);
		ITEMSSetItemSeedValue(hNewItem, ptCreate->dwItemSeed);
		SeedSet((D2SEED *)ITEMSGetItemSeed(hNewItem), ptCreate->dwItemSeed);
	}
	if (ptCreate->nLevel <= 0)
		ptCreate->nLevel = 1;
	ITEMSSetLevelId(hNewItem, ptCreate->nLevel);
	if (!ptCreate->dwRecreate)
		ITEMSDataSetFlags(hNewItem, 8192, 1);
	ITEMSDataSetPage(hNewItem, 255);
	ITEMSInitStats(ptGame, &hNewItem, ptCreate);
	if (ptCreate->dwRecreate)
	{
		ITEMSDataSetFlags(hNewItem, 16, ITEMSMaskFlags(ptCreate->dwFlags, 16));
		ITEMSDataSetFlags(hNewItem, 4096, ITEMSMaskFlags(ptCreate->dwFlags, 4096));
		ITEMSDataSetFlags(hNewItem, 2048, ITEMSMaskFlags(ptCreate->dwFlags, 2048));
		ITEMSDataSetFlags(hNewItem, 256, ITEMSMaskFlags(ptCreate->dwFlags, 256));
		ITEMSDataSetFlags(hNewItem, 131072, ITEMSMaskFlags(ptCreate->dwFlags, 131072));
#line 1445
		if (ITEMSGetType(hNewItem) == 4)
			UnitStatSet(hNewItem, 14, ptCreate->nQuantity);
		else
			StatsUnitSetValue(hNewItem, 70, ptCreate->nQuantity);
		nMaxDurability = ptCreate->nMaxDurability;
		nMaxDurability *= StatsGetTotalValue(hNewItem, 75) + 1;
		if (nMaxDurability > 255)
			nMaxDurability = 255;
		ptCreate->nDurability = min(ptCreate->nDurability, nMaxDurability);
		StatsUnitSetValue(hNewItem, 72, ptCreate->nDurability);
		StatsUnitSetValue(hNewItem, 73, ptCreate->nMaxDurability);
	}
#line 1464
	if (ITEMSGetType(hNewItem) == 7)
	{
		if (ptCreate->dwRecreate)
		{
			ITEMSSetNameBuffer(hNewItem, ptCreate->szName);
			ITEMSDataSetEarLevel(hNewItem, ptCreate->bEarLevel);
			ITEMSDataSetFlags(hNewItem, 32768, ITEMSMaskFlags(ptCreate->dwFlags, 32768));
		}
		else
		{
#line 1470
			D2ASSERT(ptCreate->hSpawner);
#line 1471
			D2ASSERT(UnitGetType(ptCreate->hSpawner) == UNIT_PLAYER);
			ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(ptCreate->hSpawner);
#line 1473
			D2ASSERT(ptPlayerInfo);
			ITEMSSetNameBuffer(hNewItem, (const char *)ptPlayerInfo);
			ITEMSDataSetEarLevel(hNewItem, StatsUnitGetValue(ptCreate->hSpawner, 12));
			hClient = SUnitGetClient(ptCreate->hSpawner);
#line 1477
			D2ASSERT(hClient);
			ITEMSDataSetFlags(hNewItem, 32768, ClientTestFlags(hClient, 4));
		}
	}
	sgnItemsForcedPrefix = -1;
	sgnItemsForcedSuffix = -1;
	return hNewItem;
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
#line 1494
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (nLevel >= 65)
		nLevel = 64;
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
		tCreate.wVersion = ptGame->wField50New;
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
#line 313
	D2ASSERT(snGoldIndex != -1);
#line 316
	D2ASSERT(nItemIndex != 0);
#line 317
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
#line 375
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
#line 1541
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
		tCreate.wVersion = ptGame->wField50New;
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
#line 1590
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
		tCreate.wVersion = ptGame->wField50New;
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
#line 1630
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
		tCreate.wVersion = ptGame->wField50New;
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
#line 1678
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
		tCreate.wVersion = ptGame->wField50New;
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

#line 1726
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
#line 1757
		D2ASSERT(nItemIndex != -1);
	}
	UnitGetPosition(hUnit, (GAMECOORD *)&tPos);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	hSpawnRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
	if (hSpawnRoom)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.ptSeed = NULL;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.nX = tSpawn.nX;
		tCreate.hSpawner = hUnit;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nItemIndex;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.dwMode = 3;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = dwQuality;
		tCreate.nLevel = *pnLevel;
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
	tCreate.wVersion = ptGame->wField50New;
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
#line 2004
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
#line 2298
		D2ASSERT(eLevelId != LEVEL_ID_NONE);
	}
	ptLvlData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	ptGame = SUnitGetGame(hUnit);
#line 2303
	D2ASSERT(ptLvlData);
	nLevel = ptLvlData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel <= 0)
		return 1;
	if (nLevel >= 65)
		nLevel = 64;
	return nLevel;
}

void __fastcall ITEMSFreeUniqueLists(GAME *ptGame)
{
	ITEMUNIQUENODE **pptHead, *ptNode, *ptNext;
	int i;

#line 2323
	D2ASSERT(ptGame);
	for (i = 0, pptHead = ptGame->aptUniqueItems; i < MAX_UNIQUE_ITEMS; i++, pptHead++)
	{
		for (ptNode = *pptHead; ptNode; ptNode = ptNext)
		{
			ptNext = ptNode->ptNext;
#line 2329
			D2FREEPOOL(ptGame->pMemPool, ptNode);
		}
		*pptHead = NULL;
	}
}

void __fastcall ITEMSWear(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	BOOL fArmor, fWeapon;
	DWORD dwChance;
	int nDurability, nMaxDurability;

	fArmor = ITEMSIsA(hItem, 50);
	fWeapon = ITEMSIsA(hItem, 45);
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
		nMaxDurability = StatsUnitCalcMaxDurability(hItem);
		if (nDurability >= nMaxDurability)
			nDurability = nMaxDurability;
		StatsUnitSetValue(hItem, 72, nDurability);
		SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, nDurability);
		return;
	}
#line 2370
	if (!fWeapon && !ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
#line 2360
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
	ptCreate->wVersion = ITEMSDataGetVersion(hItem);
	ptCreate->nLevel = ITEMSGetLevelId(hItem);
	if (ptCreate->nLevel <= 0)
		ptCreate->nLevel = 1;
	ptCreate->dwClassId = hItem->dwClassId;
	ptCreate->dwMode = hItem->dwMode;
	ptCreate->dwQuality = ITEMSDataGetModType(hItem);
	ptCreate->nX = UnitGetX(hItem);
	ptCreate->nY = UnitGetY(hItem);
#line 2427
	if (ITEMSGetType(hItem) == 4)
		ptCreate->nQuantity = StatsUnitGetValue(hItem, 14);
	else if (ITEMSGetTypeStackable(hItem))
	{
		nQuantity = StatsUnitGetValue(hItem, 70);
#line 2431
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
#line 2445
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
#line 2536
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
#line 2571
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
#line 2602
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
	hNewItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
#line 2628
	D2ASSERT(hNewItem);
	ITEMSDataSetPage(hNewItem, ITEMSDataGetPage(hItem));
	if (ITEMSModeHasContents(hItem))
	{
		pInventory = hItem->ptInventory;
		for (pNode = INVENTORYGetCategoryListHead(pInventory); pNode; pNode = (void *)INVENTORYNodeGetNext(pNode))
		{
			hInItem = (UNIT *)INVENTORYNodeGetKeyA(pNode);
			ITEMSFillCreate(ptGame, &tCreate, hInItem, 1);
			hNewItemItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
#line 2643
			D2ASSERT(hNewItemItem);
			ITEMSDataSetPage(hNewItemItem, ITEMSDataGetPage(hInItem));
			INVENTORYModeClearItemFlags(ptGame, hNewItemItem);
			ITEMSDataSetCmdFlags(hNewItemItem, 1, 0);
			UnitSetMode(hNewItemItem, 4);
			if (!ITEMSModeSocketGem(ptGame, hOwner, hNewItemItem->dwId, hNewItem->dwId, &nResult, FALSE, TRUE, FALSE))
			{
#line 2655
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

extern __inline int ITEMSGetMagicAffixBase(BOOL fSuffix)
{
	MAGICITEMMODSDATATBLDESC *ptDesc;

	ptDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	if (fSuffix)
		return ptDesc->ptSuffixes - ptDesc->ptItemMods;
	return ptDesc->ptPrefixes - ptDesc->ptItemMods;
}
