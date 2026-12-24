#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\ITEMS\\Items.cpp"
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
#include "../AI/AiGeneral.h"
#include "UnitStat.h"

#define MAX_CHOOSE_LIST		512
#define BASE_GOLD_RAND		65
#define NUM_ITEMSETS		18
#define LEVEL_ID_NONE		0
#define UNIT_MONSTER		1
#define UNIT_MISSILE		3
#define UNIT_ITEM			4

#define ITEMTYPE_ANY		91
#define ITEMCODE_GOLD		543452263
#define ITEMCODE_EAR		544366949

#define ITEMQUAL_LOW		1
#define ITEMQUAL_NORMAL		2
#define ITEMQUAL_HIQUALITY	3
#define ITEMQUAL_MAGIC		4
#define ITEMQUAL_SET		5
#define ITEMQUAL_RARE		6
#define ITEMQUAL_UNIQUE		7
#define ITEMQUAL_CRAFTED	8

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};
typedef struct ITEMCHOOSENODE ITEMCHOOSENODE;

struct ITEMBRIEF
{
 	DWORD		dwClassId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bMode;
 	BYTE		unobserved_09[20 - 9];
 	int			nSockets;
};
typedef struct ITEMBRIEF ITEMBRIEF;

struct ITEMSUNIQUETXT
{
 	DWORD		code;
 	WORD		wVersion;
 	BYTE		unobserved_06[44 - 6];
 	int			nLevel;
 	BYTE		unobserved_30[60 - 48];
 	BYTE		bEnabled;
 	int			nRarity;
};
typedef struct ITEMSUNIQUETXT ITEMSUNIQUETXT;

struct ITEMSAUTOTXT
{
 	BYTE		unobserved_00[80];
 	DWORD		dwAutoPrefix;
};
typedef struct ITEMSAUTOTXT ITEMSAUTOTXT;

struct ITEMSUNIQUECHOICE
{
 	int			nIndex;
 	int			nSum;
};
typedef struct ITEMSUNIQUECHOICE ITEMSUNIQUECHOICE;

struct TREASURECLASSNODE
{
 	int			nClassicProb;
 	int			nProb;
 	int			nIndex;
 	WORD		wSpecial;
 	BYTE		bUnique : 1;
 	BYTE		bSet : 1;
 	BYTE		bTreasureClass : 1;
 	BYTE		bUnused : 1;
 	BYTE		bExpansion : 1;
 	WORD		awQuality[6];
};
typedef struct TREASURECLASSNODE TREASURECLASSNODE;

struct TREASUREQUALITY
{
 	WORD		aw[6];
};
typedef struct TREASUREQUALITY TREASUREQUALITY;

struct TREASURECLASSREC
{
 	int			nNumEntries;
 	int			nClassicTotal;
 	int			nTotal;
 	int			nPicks;
 	int			nNoDrop;
 	WORD		unobserved_14;
 	TREASUREQUALITY	tQuality;
 	TREASURECLASSNODE	*ptEntries;
};
typedef struct TREASURECLASSREC TREASURECLASSREC;

#define MAX_TREASURECLASS_STACK	64
#define ABS(n)				((n) >= 0 ? (n) : -(n))
struct TREASURECLASSSTACK
{
 	TREASURECLASSREC	*ptTC;
 	int			nPicks;
 	TREASUREQUALITY	tQuality;
};
typedef struct TREASURECLASSSTACK TREASURECLASSSTACK;

int PartyCountLivingInLevel(GAME *ptGame, UNIT *hUnit);
int __fastcall PlayerCountAlive(GAME *ptGame);

static int sgnItemsForcedPrefix = -1;
static int sgnItemsForcedSuffix = -1;
static BYTE sgbGoldIndexGuardB;
static int sgnGoldIndexB;
static BYTE sgbGoldIndexGuardA = 0;
static int sgnGoldA;
static int sgnItemsGoldIndex = 0;
static ITEMSUNIQUECHOICE sgatItemsUniqueChoices[MAX_UNIQUE_ITEMS];

static DWORD sgadwItemsQualities[] = { ITEMQUAL_UNIQUE, ITEMQUAL_RARE, ITEMQUAL_SET, ITEMQUAL_MAGIC,
	ITEMQUAL_HIQUALITY, ITEMQUAL_NORMAL };
static DWORD sgnItemsQualities = arrsize(sgadwItemsQualities);
static DWORD sgadwItemsNpcs[] = { 148, 154, 150, 147, 155, 266, 175, 176, 177, 178, 202, 200, 210, 201, 198, 199, 377, 378, 251, 252, 253, 254, 255, 264, 406, 367, 408, 257, 405, 297, 331, 515, 512, 511, 513, 514, 527 };
static DWORD sgnItemsNpcs = arrsize(sgadwItemsNpcs);
static DWORD sgadwItemsHealingPotions[] = { 540110952, 540176488, 540242024, 540307560 };
static DWORD sgnItemsHealingPotions = arrsize(sgadwItemsHealingPotions);
static DWORD sgadwItemsManaPotions[] = { 540110957, 540176493, 540242029, 540307565 };
static DWORD sgnItemsManaPotions = arrsize(sgadwItemsManaPotions);
static const int sganItemsMagicQualities[4] = { ITEMQUAL_UNIQUE, ITEMQUAL_RARE, ITEMQUAL_SET,
	ITEMQUAL_MAGIC }; extern const int PLACEHOLDER_UnreferencedData_6fd57d3c = 4;   extern const int PLACEHOLDER_UnreferencedData_6fd2ae74[10] = { 100, 100, 50, 33, 25, 20, 16, 14, 12, 9 };

static inline DWORD ITEMSRandom(D2SEED *ptSeed, DWORD dwMax)
{
	if (dwMax)
		return SeedRand(ptSeed, dwMax);
	else
		return 0;
}

static inline void ITEMSChooseListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
#line 93
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ITEMCHOOSENODE *ptNode = &ptChooseList[*pnCount];
	int nNext = *pnCount + 1;
	ptNode->ptStat = ptStat;
	ptNode->nIndex = nIndex;
	*pnCount = nNext;
}

static inline ITEMCHOOSENODE *ITEMSChooseListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
#line 109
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
#line 132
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
	return (GAMEROOM *)CollisnFindSpawnPointField(hRoom, ptSpawn, ptCoord, nSize, 15873, 2049, 1);
}

static inline BOOL ITEMSCanSpawn(GAME *ptGame, D2SEED *ptSeed, ITEMSTXT *ptStat, int nLevelId, int nType, BOOL fNoRarity)
{
	BYTE bAct;
	int nChance;

	if (nLevelId <= 0)
		nLevelId = 1;
	if (ptStat->spawnable != 1 || ptStat->quest || ptStat->level > nLevelId)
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
	if (!ptGame->fExpansion && ptStat->wVersion >= 100)
		return FALSE;
	return TRUE;
}

int __fastcall ITEMSChooseArmor(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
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
#line 217
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
#line 220
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptGame, ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
#line 228
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
#line 231
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

int __fastcall ITEMSChooseWeapon(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity)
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
#line 251
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
#line 254
		D2ASSERT(ptStat);
		if (ITEMSCanSpawn(ptGame, ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
#line 262
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
#line 265
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

int __fastcall ITEMSChooseOtherItem(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseList;
	ITEMCHOOSENODE *ptChooseNode;
	ITEMSTATSDATATBLDESC *ptDesc;
	ITEMSTXT *ptItemStats;
	ITEMSTXT *ptStat;
	int nBase, nNum, nCount, i;
	int &snGoldIndex = sgnGoldA;

	if (!(sgbGoldIndexGuardA & 1))
	{
		sgbGoldIndexGuardA |= 1;
		snGoldIndex = ItemTblsFindItemIndexByCode(ITEMCODE_GOLD);
	}
#line 282
	D2ASSERT(snGoldIndex != -1);
	ptDesc = (ITEMSTATSDATATBLDESC *)ItemTblsGetItemStatsDesc();
	ptItemStats = ptDesc->ptMiscStart;
	nBase = ptItemStats - ptDesc->ptItemStats;
	nNum = &ptDesc->ptItemStats[ptDesc->nSize] - ptItemStats;
	nCount = 0;
#line 290
	D2ASSERT(ptItemStats);
	ptChooseList = atChooseList;
	for (i = 0; i < nNum; i++)
	{
		ptStat = &ptItemStats[i];
#line 294
		D2ASSERT(ptStat);
		if ((fType28 || ptStat->type != 40) && ITEMSCanSpawn(ptGame, ptSeed, ptStat, nLevelId, nType, fNoRarity))
			ITEMSChooseListAdd(atChooseList, &nCount, nBase + i, ptStat);
	}
#line 305
	D2ASSERT(ptChooseList);
	ptChooseNode = ITEMSChooseListPick(ptSeed, ptChooseList, nCount);
#line 308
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

#line 524
	D2ASSERT(ptGame);
#line 525
	D2ASSERT(hItem);
	if (ITEMSDataGetModType(hItem) != ITEMQUAL_UNIQUE)
		return FALSE;
	nClass = ITEMSDataGetUniqueOrSetRow(hItem);
	if (nClass < 0)
		return FALSE;
	ptHead = ptGame->aptUniqueItems[nClass];
	if (!ptHead)
		return FALSE;
	ptPrev = NULL;
	for (ptNode = ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hItem == hItem)
		{
			ptNext = ptNode->ptNext;
#line 545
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
	return FALSE;
}

extern void __fastcall ITEMSRollMagicQuality(UNIT *hUnit, int nLevel, int nDivisor, DWORD dwClassId, DWORD *pdwQuality);
__inline void __fastcall ITEMSRollMagicQuality(UNIT *hUnit, int nLevel, int nDivisor, DWORD dwClassId, DWORD *pdwQuality)
{
	GAME *ptGame;
	ITEMRATIOTXT *ptRatio;
	const int *pnQuality;
	int nChance, nQuality;

	if (nDivisor <= 0)
		return;
	ptGame = SUnitGetGame(hUnit);
#line 912
	D2ASSERT(ptGame);
	ptRatio = (ITEMRATIOTXT *)((void *(__stdcall *)(DWORD, BYTE))ItemTblsGetItemRatio)(dwClassId, ptGame->bDifficultyLevel);
#line 914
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
	ITEMSUNIQUETXT *ptUniqueMods;
	int nDurability, nMaxDurability;
	WORD wVersion;
	int nCount, nTotal, nRoll, nIndex;
	int i, j;

	ptDataTblDesc = (UNIQUEITEMMODSDATATBLDESC *)ItemTblsGetUniqueItemDesc();
#line 636
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 639
	D2ASSERT(ptItemStats);
	wVersion = ITEMSDataGetVersion(hItem);
	if (ITEMSTestTypeHasDurability(hItem) && wVersion < 1)
	{
		nDurability = StatsUnitGetValue(hItem, 72);
		nMaxDurability = StatsUnitGetBaseValue(hItem, 73);
		StatsUnitSetValue(hItem, 72, min(nDurability * 5, 255));
		StatsUnitSetValue(hItem, 73, min(nMaxDurability * 5, 255));
	}
	if (ptCreate->dwRecreate)
	{
		ptUniqueMods = (ITEMSUNIQUETXT *)ItemTblsGetUniqueItem(ptCreate->dwFileIndex);
		ITEMSDataSetUniqueOrSetRow(hItem, ptCreate->dwFileIndex);
		if (ptUniqueMods->code != ptItemStats->code)
			return TRUE;
#line 666
		D2ASSERTMSG(wVersion >= ptUniqueMods->wVersion, "Unique Item being created had the wrong item version set!");
		if (ITEMSAddUniqueToGame(ptGame, hItem, ptCreate->dwRecreate))
		{
			ITEMSDataSetFlags(hItem, 16, 0);
			ITEMSModsApply(3, 0, hItem, ptUniqueMods, 0, 0);
			return TRUE;
		}
#line 675
		D2FATAL("Could not insert a recreated unique item into game unique item list!");
	}
	if (wVersion == 0)
	{
		for (i = 0; i < ptDataTblDesc->nSize; i++)
		{
			ptUniqueMods = (ITEMSUNIQUETXT *)ItemTblsGetUniqueItem(i);
#line 686
			D2ASSERT(ptUniqueMods);
			if (ptUniqueMods->wVersion <= wVersion && ptUniqueMods->bEnabled && ptItemStats->code == ptUniqueMods->code && (!ITEMSIsUniqueInGame(ptGame, i) || ptItemStats->quest))
			{
				ITEMSDataSetUniqueOrSetRow(hItem, i);
				if (ITEMSAddUniqueToGame(ptGame, hItem, ptCreate->dwRecreate))
				{
					ITEMSDataSetFlags(hItem, 16, 0);
					ITEMSModsApply(3, 0, hItem, ptUniqueMods, 0, 0);
					return TRUE;
				}
				ITEMSDataSetUniqueOrSetRow(hItem, -1);
			}
		}
		return FALSE;
	}
	nCount = 0;
	nTotal = 0;
	for (j = 0; j < ptDataTblDesc->nSize; j++)
	{
		ptUniqueMods = (ITEMSUNIQUETXT *)ItemTblsGetUniqueItem(j);
#line 730
		D2ASSERT(ptUniqueMods);
		if (ptUniqueMods->wVersion <= wVersion && ptUniqueMods->bEnabled && ptItemStats->code == ptUniqueMods->code && ptUniqueMods->nLevel <= (int)ITEMSGetLevelId(hItem))
		{
			sgatItemsUniqueChoices[nCount].nIndex = j;
			sgatItemsUniqueChoices[nCount].nSum = nTotal;
			nCount++;
			nTotal += max(1, ptUniqueMods->nRarity);
		}
	}
	if (nCount <= 0)
	{
		if (ITEMSGetTypeUnique(hItem))
			return TRUE;
		ITEMSDataSetUniqueOrSetRow(hItem, -1);
		return FALSE;
	}
	nRoll = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nTotal);
	for (i = 1; i < nCount; i++)
	{
		if (nRoll < sgatItemsUniqueChoices[i].nSum)
			break;
	}
	nIndex = sgatItemsUniqueChoices[i - 1].nIndex;
	if (ptItemStats->quest || !ITEMSIsUniqueInGame(ptGame, nIndex))
	{
		ITEMSDataSetUniqueOrSetRow(hItem, nIndex);
		if (ITEMSAddUniqueToGame(ptGame, hItem, FALSE))
		{
			ptUniqueMods = (ITEMSUNIQUETXT *)ItemTblsGetUniqueItem(nIndex);
			ITEMSDataSetFlags(hItem, 16, 0);
			ITEMSModsApply(3, 0, hItem, ptUniqueMods, 0, 0);
			return TRUE;
		}
	}
	ITEMSDataSetUniqueOrSetRow(hItem, -1);
	return FALSE;
}

void __fastcall ITEMSAddRandomSkillStats(UNIT *hItem, ITEMCREATE *ptCreate);
int __fastcall ITEMSChooseNormalMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix);
int __fastcall ITEMSChooseMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nAutoGroup);
BOOL __fastcall ITEMSMakeRare(UNIT *hItem, ITEMCREATE *ptCreate);
BOOL __fastcall ITEMSMakeCrafted(UNIT *hItem, ITEMCREATE *ptCreate);
int __fastcall ITEMSFindBook(UNIT *hItem, BOOL fScroll);
BOOL __fastcall ITEMSMakeSet(UNIT *hItem, DWORD dwFlags);
BOOL __fastcall ITEMSMakeHiQuality(UNIT *hItem, ITEMCREATE *ptCreate);
BOOL __fastcall ITEMSMakeLowQuality(UNIT *hItem, ITEMCREATE *ptCreate);
static BOOL __fastcall ITEMSTryMagic(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed);
static BOOL __fastcall ITEMSTryRare(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed);
void __fastcall ITEMSAddSockets(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate);
void __fastcall ITEMSRollEthereal(UNIT *hItem, ITEMCREATE *ptCreate);

static inline int ITEMSMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

static inline BOOL ITEMSIsNormalQuality(UNIT **phItem)
{
	int nQuality;

	nQuality = ITEMSDataGetModType(*phItem);
	return nQuality > 0 && nQuality <= ITEMQUAL_HIQUALITY;
}

BOOL __fastcall ITEMSApplyQuality(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate)
{
	ITEMSTXT *ptItemStats;
	DWORD dwSeed;
	DWORD i;
	DWORD dwQuality, dwAutoPrefix;
	void *ptMagicMods;
	int nDurability, nMaxDurability;
	int nAffix;

	ITEMSDataSetMagicPrefix(*phItem, -1);
	ITEMSDataSetMagicSuffix(*phItem, -1);
	ITEMSDataSetAutoAffix(*phItem, -1);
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
	if (ITEMSIsNormalOnly(*phItem))
	{
		if (ITEMSGetTypeQuest(*phItem))
		{
			ITEMSDataSetModType(*phItem, ITEMQUAL_UNIQUE);
		}
		else if (!ITEMSTestModTypeMagicOrAbove(*phItem))
		{
			ITEMSDataSetModType(*phItem, ITEMQUAL_MAGIC);
		}
	}
	if (ITEMSIsMagicOnly(*phItem))
	{
		ITEMSDataSetModType(*phItem, ITEMQUAL_RARE);
	}
	if (ITEMSGetTypeUnique(*phItem))
	{
		ITEMSDataSetModType(*phItem, ITEMQUAL_UNIQUE);
	}
	if (ITEMSIsTypeNormal(*phItem))
	{
		ITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	}
	switch (ITEMSDataGetModType(*phItem))
	{
	case ITEMQUAL_LOW:
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeLowQuality(*phItem, ptCreate))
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
		if (ITEMSMakeHiQuality(*phItem, ptCreate))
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
		if (ITEMSTestTypeHasDurability(*phItem) && ITEMSDataGetVersion(*phItem) >= 1)
		{
			nDurability = StatsUnitGetValue(*phItem, 72);
			nMaxDurability = StatsUnitGetBaseValue(*phItem, 73);
			nDurability = ITEMSMin(nDurability * 3, 255);
			StatsUnitSetValue(*phItem, 72, nDurability);
			nMaxDurability = ITEMSMin(nMaxDurability * 3, 255);
			StatsUnitSetValue(*phItem, 73, nMaxDurability);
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
	case ITEMQUAL_CRAFTED:
		ITEMSDataSetRarePrefix(*phItem, -1);
		ITEMSDataSetRareSuffix(*phItem, -1);
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeCrafted(*phItem, ptCreate))
		{
			break;
		}
		ITEMSMakeNormalSeeded(ptGame, ptCreate, phItem, dwSeed);
		break;
	case ITEMQUAL_SET:
		ITEMSDataSetUniqueOrSetRow(*phItem, -1);
		dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
		if (ITEMSMakeSet(*phItem, ptCreate->dwRollFlags))
		{
			break;
		}
		if (ITEMSTestTypeHasDurability(*phItem) && ITEMSDataGetVersion(*phItem) >= 1)
		{
			nDurability = StatsUnitGetValue(*phItem, 72);
			nMaxDurability = StatsUnitGetBaseValue(*phItem, 73);
			nDurability = ITEMSMin(nDurability * 2, 255);
			StatsUnitSetValue(*phItem, 72, nDurability);
			nMaxDurability = ITEMSMin(nMaxDurability * 2, 255);
			StatsUnitSetValue(*phItem, 73, nMaxDurability);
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
	default:
#line 1495
		D2ASSERT(0);
		break;
	}
	if (ITEMSDataGetVersion(*phItem) >= 100)
		ITEMSRollEthereal(*phItem, ptCreate);
	if (ITEMSIsNormalQuality(phItem))
		ITEMSAddSockets(ptGame, *phItem, ptCreate);
	if (ITEMSDataGetVersion(*phItem) >= 100)
	{
#line 1517
		D2ASSERT(*phItem);
#line 1518
		D2ASSERT(UnitGetType(*phItem) == UNIT_ITEM);
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats((*phItem)->dwClassId);
#line 1520
		D2ASSERT(ptItemStats);
		dwAutoPrefix = ((ITEMSAUTOTXT *)ptItemStats)->dwAutoPrefix;
		if (dwAutoPrefix)
		{
			nAffix = ITEMSChooseMagicAffix(*phItem, FALSE, TRUE, FALSE, 1, dwAutoPrefix);
			if (nAffix >= 0)
			{
				ITEMSDataSetAutoAffix(*phItem, nAffix);
				ptMagicMods = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nAffix);
				ITEMSModsApply(0, 0, *phItem, ptMagicMods, 0, 0);
			}
		}
	}
	return TRUE;
}

BOOL __fastcall ITEMSIsUniqueInGame(GAME *ptGame, int nClass)
{
#line 440
	D2ASSERT(ptGame);
#line 441
	D2ASSERT(nClass < MAX_UNIQUE_ITEMS);
	return ptGame->aptUniqueItems[nClass] != NULL;
}

BOOL __fastcall ITEMSAddUniqueToGame(GAME *ptGame, UNIT *hItem, BOOL fRecreate)
{
	ITEMSTXT *ptItemStats;
	ITEMUNIQUENODE *ptNewNode;
	ITEMUNIQUENODE *ptHead;
	int nModClass;

#line 472
	D2ASSERT(ptGame);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (ITEMSDataGetModType(hItem) == ITEMQUAL_UNIQUE && ITEMSIsUniqueInGame(ptGame, ITEMSDataGetUniqueOrSetRow(hItem)) && !fRecreate && !ptItemStats->quest)
		return FALSE;
	nModClass = ITEMSDataGetUniqueOrSetRow(hItem);
#line 480
	D2ASSERT(nModClass < MAX_UNIQUE_ITEMS);
	ptHead = ptGame->aptUniqueItems[nModClass];
#line 482
	ptNewNode = (ITEMUNIQUENODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(ITEMUNIQUENODE));
#line 483
	D2ASSERT(ptNewNode);
	memset(ptNewNode, 0, sizeof(ITEMUNIQUENODE));
	ptNewNode->hItem = hItem;
	ptNewNode->ptNext = ptHead;
	ptGame->aptUniqueItems[nModClass] = ptNewNode;
	return TRUE;
}

BOOL __fastcall ITEMSMakeMagic(UNIT **phItem, ITEMCREATE *ptCreate)
{
	BOOL fNeedSuffix;
	int nPrefix, nSuffix;

	fNeedSuffix = FALSE;
	nPrefix = -1;
	nSuffix = -1;
	if (sgnItemsForcedPrefix != -1)
	{
		ITEMSDataSetMagicPrefix(*phItem, sgnItemsForcedPrefix);
		nPrefix = ITEMSChooseNormalMagicAffix(*phItem, TRUE, TRUE, TRUE, TRUE);
		ITEMSDataSetMagicPrefixAt(*phItem, nPrefix, 0);
	}
	else if (sgnItemsForcedSuffix == -1)
	{
		nSuffix = ITEMSChooseNormalMagicAffix(*phItem, TRUE, FALSE, TRUE, TRUE);
		ITEMSDataSetMagicPrefixAt(*phItem, nSuffix, 0);
		if (ITEMSDataGetMagicPrefixAt(*phItem, 0) == (DWORD)-1)
			fNeedSuffix = TRUE;
	}
	if (sgnItemsForcedSuffix != -1)
	{
		ITEMSDataSetMagicSuffix(*phItem, sgnItemsForcedSuffix);
		nSuffix = ITEMSChooseNormalMagicAffix(*phItem, TRUE, TRUE, TRUE, FALSE);
		ITEMSDataSetMagicSuffixAt(*phItem, nSuffix, 0);
	}
	else if (sgnItemsForcedPrefix == -1)
	{
		nPrefix = ITEMSChooseNormalMagicAffix(*phItem, TRUE, fNeedSuffix, TRUE, FALSE);
		ITEMSDataSetMagicSuffixAt(*phItem, nPrefix, 0);
	}
	if (nPrefix == -1 && nSuffix == -1)
		return FALSE;
	ITEMSDataSetFlags(*phItem, 16, 0);
	ITEMSAddRandomSkillStats(*phItem, ptCreate);
	return TRUE;
}

void __fastcall ITEMSAddSockets(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	int nSockets, nChance, nAdd;

	if ((int)ITEMSDataGetModType(hItem) < ITEMQUAL_NORMAL)
		return;
	if (!ITEMSGetTypeHasInv(hItem) || ITEMSGetTypeStackable(hItem) || !ITEMSGetTypeGemSockets(hItem))
		return;
	nSockets = ITEMSGetTypeGemSockets(hItem);
	switch (ptGame->bDifficultyLevel)
	{
	case 0:
		nSockets = min(nSockets, 3);
		break;
	case 1:
		nSockets = min(nSockets, 4);
		break;
	case 2:
		nSockets = min(nSockets, 6);
		break;
	}
	if (nSockets <= 0)
		return;
	if (ITEMSDataGetVersion(hItem) <= 1 && ITEMSIsA(hItem, 3))
		return;
	nChance = SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
	if (ptCreate->dwRollFlags & 8)
		return;
	if (ptCreate->dwRollFlags & 16)
		nChance = 0;
	if ((ptCreate->dwFlags & 2048) || nChance < 33)
	{
		ITEMSDataSetFlags(hItem, 2048, 1);
		if (ITEMSDataGetVersion(hItem) >= 1)
			nAdd = ITEMSGetItemSeedValue(hItem) % (DWORD)nSockets + 1;
		else
		{
			if (nSockets > 3)
				nSockets = 3;
			if (ITEMSIsA(hItem, 37) && nSockets > 2)
				nSockets = 2;
			nAdd = nSockets;
		}
		ITEMSAddGemSockets(hItem, nAdd);
	}
}

void __fastcall ITEMSRollEthereal(UNIT *hItem, ITEMCREATE *ptCreate)
{
	BOOL fEthereal;
	int nDurability;

	if (ptCreate->dwRollFlags & 2)
		return;
	if (!ITEMSIsA(hItem, 45) && !ITEMSIsA(hItem, 50))
		return;
	if (!ITEMSTestTypeHasDurability(hItem))
		return;
	switch (ITEMSDataGetModType(hItem))
	{
	case ITEMQUAL_LOW:
	case ITEMQUAL_SET:
		return;
	}
	if (ITEMSGetTypeQuest(hItem))
		return;
	fEthereal = FALSE;
	if (SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100) < 5)
		fEthereal = TRUE;
	if (ptCreate->dwFlags & 4194304)
		fEthereal = TRUE;
	if ((ptCreate->dwRollFlags & 4) || fEthereal)
	{
		ITEMSModsCalcEtherealMods(hItem);
		if (ITEMSTestTypeHasDurability(hItem))
		{
			nDurability = StatsGetTotalValue(hItem, 73);
			StatsUnitSetValue(hItem, 73, nDurability / 2 + 1);
			StatsUnitSetValue(hItem, 72, nDurability / 2 + 1);
		}
	}
}

static __inline void ITEMSCodeToString(char *psz, DWORD dwCode)
{
	BYTE *pb;

	pb = (BYTE *)&dwCode;
	psz[0] = pb[0] == ' ' ? 0 : pb[0];
	psz[1] = pb[1] == ' ' ? 0 : pb[1];
	psz[2] = pb[2] == ' ' ? 0 : pb[2];
	psz[3] = 0;
}

void __fastcall ITEMSMakeNormal(GAME *ptGame, UNIT *hItem, ITEMCREATE *ptCreate)
{
	DWORD dwFileIdx;
	BOOL fNeedSuffix;
	int nPrefix, nSuffix;

	switch (ITEMSGetType(hItem))
	{
	case 13:
		fNeedSuffix = FALSE;
		nPrefix = -1;
		nSuffix = -1;
		if (sgnItemsForcedPrefix != -1)
		{
			ITEMSDataSetMagicPrefix(hItem, sgnItemsForcedPrefix);
			nPrefix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE);
			ITEMSDataSetMagicPrefixAt(hItem, nPrefix, 0);
		}
		else if (sgnItemsForcedSuffix == -1)
		{
			nSuffix = ITEMSChooseNormalMagicAffix(hItem, TRUE, FALSE, TRUE, TRUE);
			ITEMSDataSetMagicPrefixAt(hItem, nSuffix, 0);
			if (ITEMSDataGetMagicPrefixAt(hItem, 0) == (DWORD)-1)
				fNeedSuffix = TRUE;
		}
		if (sgnItemsForcedSuffix != -1)
		{
			ITEMSDataSetMagicSuffix(hItem, sgnItemsForcedSuffix);
			nSuffix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE);
			ITEMSDataSetMagicSuffixAt(hItem, nSuffix, 0);
		}
		else if (sgnItemsForcedPrefix == -1)
		{
			nPrefix = ITEMSChooseNormalMagicAffix(hItem, TRUE, fNeedSuffix, TRUE, FALSE);
			ITEMSDataSetMagicSuffixAt(hItem, nPrefix, 0);
		}
		if (nPrefix == -1 && nSuffix == -1)
		{
			char szCode[4];

			ITEMSCodeToString(szCode, ITEMSGetTypeCode(hItem));
			ErrorManagerLog("Couldn't assign random magic modifiers to charm (code:%s, level:%d)\n", szCode, ITEMSGetTypeLevel(hItem));
		}
#line 838
		D2ASSERT(nPrefix != -1 || nSuffix != -1);
		ITEMSDataSetFlags(hItem, 16, 0);
		return;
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
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	if (ITEMSDataGetVersion(hItem) < 1)
		ITEMSAddSockets(ptGame, hItem, ptCreate);
}

int __fastcall ITEMSRollQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	GAME *ptGame;
	ITEMRATIOTXT *ptRatio;
	ITEMSTXT *ptItemStats;
	int nChance, nQuality, nLevel;
	DWORD i;

	ptGame = SUnitGetGame(hItem);
#line 1151
	D2ASSERT(ptGame);
	ptRatio = (ITEMRATIOTXT *)ItemTblsGetItemRatio(hItem->dwClassId, ptGame->bDifficultyLevel, ITEMSDataGetVersion(hItem) < 1 ? 0 : 100);
#line 1153
	D2ASSERT(ptRatio);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1156
	D2ASSERT(ptItemStats);
	if (ptItemStats->quest)
		return ITEMQUAL_NORMAL;
	nChance = 0;
	nLevel = ptCreate->nLevel;
	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		if (ITEMSIsA(hItem, 52))
			nLevel = 1;
		else
		{
			nLevel -= ptItemStats->level;
			if (nLevel < 1)
				nLevel = 1;
		}
	}
	nQuality = ITEMQUAL_LOW;
	for (i = 0; i < sgnItemsQualities; i++)
	{
		switch (sgadwItemsQualities[i])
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
		case ITEMQUAL_HIQUALITY:
			nChance = ptRatio->HiQuality - nLevel / ptRatio->HiQualityDivisor;
			nQuality = ITEMQUAL_HIQUALITY;
			break;
		case ITEMQUAL_NORMAL:
			nChance = ptRatio->Normal - nLevel / ptRatio->NormalDivisor;
			nQuality = ITEMQUAL_NORMAL;
			break;
		}
		if (nChance <= 0)
			nChance = 1;
		if (!ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nChance))
			return nQuality;
	}
	if (ptCreate->dwRollFlags & 64)
		return ITEMQUAL_HIQUALITY;
	else
		return ITEMQUAL_LOW;
}

void __fastcall ITEMSClearMods(UNIT **phItem)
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

void __fastcall ITEMSMakeNormalSeeded(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD dwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, dwSeed);
	SeedSet((D2SEED *)ITEMSGetItemSeed(*phItem), dwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_NORMAL);
	ptCreate->dwQuality = ITEMQUAL_NORMAL;
	ITEMSMakeNormal(ptGame, *phItem, ptCreate);
}

BOOL __fastcall ITEMSTryHiQuality(GAME *ptGame, ITEMCREATE *ptCreate, UNIT **phItem, DWORD *pdwSeed)
{
	ITEMSClearMods(phItem);
	ITEMSSetItemSeedValue(*phItem, *pdwSeed);
	SeedSet((D2SEED *)ITEMSGetItemSeed(*phItem), *pdwSeed);
	ITEMSRollQuality(*phItem, ptCreate);
	ITEMSDataSetModType(*phItem, ITEMQUAL_HIQUALITY);
	ptCreate->dwQuality = ITEMQUAL_HIQUALITY;
	*pdwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(*phItem));
	return ITEMSMakeHiQuality(*phItem, ptCreate);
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
	return ITEMSMakeRare(*phItem, ptCreate);
}

static inline void ITEMSInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 396
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEMSRandom(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 401
	D2ASSERT(nACValue <= nMaxAC);
	StatsUnitSetValue(hItem, 31, nACValue);
}

static inline void ITEMSInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 414
	D2ASSERT(ptItemStats);
	if (ptItemStats->maxdam)
		StatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
	if (ptItemStats->mindam)
		StatsUnitSetValue(hItem, 21, ptItemStats->mindam);
	if (ptItemStats->bTwoHandMinDam)
		StatsUnitSetValue(hItem, 23, ptItemStats->bTwoHandMinDam);
	if (ptItemStats->bTwoHandMaxDam)
		StatsUnitSetValue(hItem, 24, ptItemStats->bTwoHandMaxDam);
	if (ptItemStats->maxmisdam)
	{
		StatsUnitSetValue(hItem, 159, ptItemStats->minmisdam);
		StatsUnitSetValue(hItem, 160, ptItemStats->maxmisdam);
	}
}

static inline void ITEMSInitGfx(UNIT *hItem)
{
	if ((BYTE)ITEMSGetVarInvGfx(hItem))
		ITEMSDataSetGfxIndex(hItem, ITEMSRandom(&hItem->tSeed, (BYTE)ITEMSGetVarInvGfx(hItem)));
}

BOOL __fastcall ITEMSInitStats(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate)
{
	ITEMSTXT *ptItemStats;
	DWORD dwQuality;
	int nGold, nDurability, nMaxDurability, nQuantity, nMin, nMax, nSpawn, nLevel;
	int nMinStack;
	int nMaxStack;

	dwQuality = ITEMSDataGetModType(*phItem);
	if (ITEMSGetType(*phItem) == 4)
	{
		nLevel = ptCreate->nLevel;
		nGold = SeedRand(&(*phItem)->tSeed, nLevel * 5) + nLevel;
		if (nGold <= 0)
			nGold = 1;
		if (ptCreate->nForceQuantity > 0)
			nGold = ptCreate->nForceQuantity;
		UnitStatSet(*phItem, 14, nGold);
	}
	else if (ITEMSGetQuiver(*phItem))
	{
		nMinStack = ITEMSGetTypeMinStack(*phItem);
#line 1592
		D2ASSERT(nMinStack >= 0);
		nMaxStack = ITEMSGetTypeMaxStack(*phItem);
#line 1594
		D2ASSERT(nMaxStack >= 0);
		nQuantity = ITEMSRandom(&(*phItem)->tSeed, nMaxStack - nMinStack) + nMinStack;
#line 1596
		D2ASSERT(nQuantity >= 0);
		if (ptCreate->nForceQuantity > 0)
			nQuantity = ptCreate->nForceQuantity;
		StatsUnitSetValue(*phItem, 70, nQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats((*phItem)->dwClassId);
#line 1602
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
				if (ptCreate->nForceQuantity > 0)
					nQuantity = ptCreate->nForceQuantity;
				if (dwQuality == ITEMQUAL_MAGIC || dwQuality == ITEMQUAL_RARE || dwQuality == ITEMQUAL_CRAFTED || dwQuality == ITEMQUAL_UNIQUE)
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
				nSpawn = ITEMSGetTypeSpawnStack(*phItem);
				if (nSpawn < nMin || !nSpawn)
					nSpawn = max(nMin, nMax);
				nQuantity = ITEMSRandom(&(*phItem)->tSeed, nSpawn - nMin) + nMin;
				if (ptCreate->nForceQuantity > 0)
					nQuantity = ptCreate->nForceQuantity;
				if (dwQuality == ITEMQUAL_MAGIC || dwQuality == ITEMQUAL_RARE || dwQuality == ITEMQUAL_CRAFTED || dwQuality == ITEMQUAL_UNIQUE)
					nQuantity = 1;
				StatsUnitSetValue(*phItem, 70, nQuantity);
			}
			if (ITEMSGetType(*phItem) == 11)
				ITEMSRollElixirKind(*phItem);
		}
	}
	ITEMSInitGfx(*phItem);
	return ITEMSApplyQuality(ptGame, phItem, ptCreate);
}

typedef UNIT *(__fastcall *PFNSUNITCREATEW)(DWORD, DWORD, int, int, GAME *, GAMEROOM *, WORD, DWORD, DWORD);
#define SUnitCreateW ((PFNSUNITCREATEW)SUnitCreate)

UNIT *__fastcall ITEMSCreateFromBuffer(GAME *ptGame, GAMEROOM *hRoom, BYTE *pbData, int nSize, BOOL fSave, ITEMBRIEF *ptBrief, int *pnUsed, int nVersion)
{
	UNIT *hNewItem;

	hNewItem = SUnitCreate(UNIT_ITEM, ptBrief->dwClassId, ptBrief->wX, ptBrief->wY, ptGame, hRoom, 1, ptBrief->bMode, 0);
#line 1706
	D2ASSERT(hNewItem);
	*pnUsed = ITEMSUnpackItem(hNewItem, pbData, nSize, fSave, 0, nVersion);
	ITEMSDataSetFlags(hNewItem, 524288, 1);
	ITEMSDataSetFlags(hNewItem, 8192, 0);
	ITEMSStartRepair(ptGame, hNewItem);
	ITEMSStartReplenish(ptGame, hNewItem);
	return hNewItem;
}

UNIT *__fastcall ITEMSCreateFromRecord(GAME *ptGame, ITEMCREATE *ptCreate, BOOL fSeeds)
{
	ITEMSTXT *ptItemStats;
	UNIT *hNewItem;
	PLRINFO *ptPlayerInfo;
	CLIENT *hClient;

	if (!ptGame->fExpansion)
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(ptCreate->dwClassId);
		if (!ptItemStats)
			return NULL;
		if (ptItemStats->wVersion >= 100)
			return NULL;
	}
	hNewItem = SUnitCreateW(UNIT_ITEM, ptCreate->dwClassId, ptCreate->nX, ptCreate->nY, ptCreate->ptGame, ptCreate->hRoom, ptCreate->wCreateFlags, ptCreate->dwMode, 0);
#line 1748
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
		if (ITEMSDataGetVersion(hNewItem) < 1 && !ITEMSIsA(hNewItem, 3) && ITEMSMaskFlags(ptCreate->dwFlags, 2048) && !ITEMSMaskFlags(ITEMSDataGetFlags(hNewItem), 2048))
		{
			if (ITEMSGetTypeGemSockets(hNewItem))
				ITEMSAddGemSockets(hNewItem, ITEMSGetItemSeedValue(hNewItem) % ITEMSGetTypeGemSockets(hNewItem) + 1);
			else
				ITEMSDataSetFlags(hNewItem, 2048, 0);
		}
		ITEMSDataSetFlags(hNewItem, 2048, ITEMSMaskFlags(ptCreate->dwFlags, 2048));
		ITEMSDataSetFlags(hNewItem, 256, ITEMSMaskFlags(ptCreate->dwFlags, 256));
		ITEMSDataSetFlags(hNewItem, 131072, ITEMSMaskFlags(ptCreate->dwFlags, 131072));
		if (ITEMSGetType(hNewItem) == 4)
			UnitStatSet(hNewItem, 14, ptCreate->nQuantity);
		else
			StatsUnitSetValue(hNewItem, 70, ptCreate->nQuantity);
		ptCreate->nMaxDurability = min(ptCreate->nMaxDurability, 255);
		ptCreate->nDurability = min(ptCreate->nDurability, ptCreate->nMaxDurability);
		StatsUnitSetValue(hNewItem, 72, ptCreate->nDurability);
		StatsUnitSetValue(hNewItem, 73, ptCreate->nMaxDurability);
	}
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
#line 1839
			D2ASSERT(ptCreate->hSpawner);
#line 1840
			D2ASSERT(UnitGetType(ptCreate->hSpawner) == UNIT_PLAYER);
			ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(ptCreate->hSpawner);
#line 1842
			D2ASSERT(ptPlayerInfo);
			ITEMSSetNameBuffer(hNewItem, (const char *)ptPlayerInfo);
			ITEMSDataSetEarLevel(hNewItem, StatsUnitGetValue(ptCreate->hSpawner, 12));
			hClient = SUnitGetClient(ptCreate->hSpawner);
#line 1846
			D2ASSERT(hClient);
			ITEMSDataSetFlags(hNewItem, 32768, ClientTestFlags(hClient, 4));
		}
	}
	if (ITEMSMaskFlags(ITEMSDataGetFlags(hNewItem), 16777216))
	{
		if (ptCreate->dwRecreate)
			ITEMSSetNameBuffer(hNewItem, ptCreate->szName);
		else
		{
			ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(ptCreate->hSpawner);
#line 1860
			D2ASSERT(ptPlayerInfo);
			ITEMSSetNameBuffer(hNewItem, (const char *)ptPlayerInfo);
		}
	}
	sgnItemsForcedPrefix = -1;
	sgnItemsForcedSuffix = -1;
	ITEMSStartRepair(ptGame, hNewItem);
	ITEMSStartReplenish(ptGame, hNewItem);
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
#line 1918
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
	nItemIndex = ITEMSChooseItem(ptGame, ptSeed, nLevel, ITEMTYPE_ANY, FALSE, FALSE);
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

int __fastcall ITEMSChooseItem(GAME *ptGame, D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28)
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
#line 319
	D2ASSERT(snGoldIndex != -1);
#line 322
	D2ASSERT(nItemIndex != 0);
#line 323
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
		nItemIndex = ITEMSChooseArmor(ptGame, ptSeed, nLevelId, nType, fNoRarity);
	else if (nWeaponChance < nWeaponLimit)
		nItemIndex = ITEMSChooseWeapon(ptGame, ptSeed, nLevelId, nType, fNoRarity);
	else if (nWeaponChance < 100)
		nItemIndex = ITEMSChooseOtherItem(ptGame, ptSeed, nLevelId, nType, fNoRarity, fType28);
	else
	{
#line 381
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
#line 1966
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
#line 2017
	D2ASSERT(eLevelId != LEVEL_ID_NONE);
	ptLevelData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel > 1)
		nLevel--;
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	nItemIndex = ITEMSChooseArmor(ptGame, ptSeed, nLevel, nType, fNoRarity);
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
		tCreate.dwMode = 3;
		tCreate.nX = tSpawn.nX;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hSpawnRoom;
		tCreate.wCreateFlags = 1;
		tCreate.dwQuality = 0;
		tCreate.nLevel = nLevel;
		tCreate.dwRollFlags |= 64;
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
#line 2063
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
		nItemIndex = ITEMSChooseWeapon(ptGame, ptSeed, nLevel, nType, fNoRarity);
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
		tCreate.dwRollFlags |= 64;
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
#line 2117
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
	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	fMonster = FALSE;
	if (hSpawner && UnitGetType(hSpawner) == UNIT_MONSTER)
		fMonster = TRUE;
	nItemIndex = ITEMSChooseOtherItem(ptGame, ptSeed, nLevel, nType, fNoRarity, fMonster);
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

#line 2165
	D2ASSERT(ptGame);
	ptSeed = &hUnit->tSeed;
	fMonster = FALSE;
	if (hUnit && UnitGetType(hUnit) == UNIT_MONSTER)
		fMonster = TRUE;
	*pnLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
	if (!UNIT7(hUnit)->dwDropItemCode)
	{
		nItemIndex = ITEMSChooseItem(ptGame, ptSeed, *pnLevel, nType, fNoRarity, fMonster);
		if (dwQuality == ITEMQUAL_MAGIC)
		{
			nTries = 0;
			ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(nItemIndex);
			while (!ptItemStats || !(ptItemStats->bitfield1 & 1))
			{
				if (nTries > 10)
					nItemIndex = ITEMSChooseWeapon(ptGame, &hUnit->tSeed, *pnLevel, nType, fNoRarity);
				else
					nItemIndex = ITEMSChooseItem(ptGame, &hUnit->tSeed, *pnLevel, nType, fNoRarity, fMonster);
				ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(nItemIndex);
				nTries++;
			}
		}
	}
	else
	{
		nItemIndex = ItemTblsFindItemIndexByCode(UNIT7(hUnit)->dwDropItemCode);
#line 2196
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

UNIT *__fastcall ITEMSCreate(UNIT *hSpawner, DWORD dwClassId, GAME *ptGame, DWORD dwMode, DWORD dwQuality, DWORD dwNoSockets, DWORD dwNoEthereal, int nLevel, BOOL fSeeds, DWORD dwSeed, DWORD dwItemSeed)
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
	tCreate.dwRollFlags |= (dwNoSockets ? 8 : 0) | (dwNoEthereal ? 2 : 0);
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

extern __inline int ITEMSGetMagicAffixBase(BOOL fSuffix)
{
	MAGICITEMMODSDATATBLDESC *ptDesc;

	ptDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	if (fSuffix)
		return ptDesc->ptSuffixes - ptDesc->ptItemMods;
	return ptDesc->ptPrefixes - ptDesc->ptItemMods;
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
	INVENTORY *ptInventory;
	INVLISTNODE *hNode;
	void *hCursor;

	ptInventory = hPlayer->ptInventory;
	for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(ptInventory); hNode; hNode = (INVLISTNODE *)INVENTORYNodeGetNext(hNode))
	{
		if ((void *)INVENTORYNodeGetKeyA(hNode) == pArg)
		{
			ErrorManagerLog("[JON MORIN TESTING] sDestroyItemReferences - In Inventory\n");
			INVENTORYRemoveItem(ptInventory, (UNIT *)pArg);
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
#line 2461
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
	{
		nLevel = StatsUnitGetValue(hUnit, 12);
		if (nLevel <= 1)
			return 1;
		if (nLevel >= 99)
			return 99;
		return nLevel;
	}
	if (UnitGetType(hUnit) == UNIT_PLAYER)
	{
		nLevel = StatsUnitGetBaseValue(hUnit, 12);
		if (nLevel <= 1)
			return 1;
		if (nLevel >= 99)
			return 99;
		return nLevel;
	}
	if (hUnit)
		eLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hUnit));
	else
	{
#line 2754
		D2ASSERT(eLevelId != LEVEL_ID_NONE);
	}
	ptLvlData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
	ptGame = SUnitGetGame(hUnit);
#line 2759
	D2ASSERT(ptLvlData);
	nLevel = ptLvlData->abLevel[ptGame->bDifficultyLevel];
	if (nLevel <= 1)
		return 1;
	if (nLevel >= 99)
		return 99;
	return nLevel;
}

void __fastcall ITEMSFreeUniqueLists(GAME *ptGame)
{
	ITEMUNIQUENODE **pptHead, *ptNode, *ptNext;
	int i;

#line 2771
	D2ASSERT(ptGame);
	for (i = 0, pptHead = ptGame->aptUniqueItems; i < MAX_UNIQUE_ITEMS; i++, pptHead++)
	{
		for (ptNode = *pptHead; ptNode; ptNode = ptNext)
		{
			ptNext = ptNode->ptNext;
#line 2777
			D2FREEPOOL(ptGame->pMemPool, ptNode);
		}
		*pptHead = NULL;
	}
}

void __fastcall ITEMSWear(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	BOOL fArmor, fWeapon;
	DWORD dwChance;
	int nDurability, nMaxDurability, nQuantity;

	fArmor = ITEMSIsA(hItem, 50);
	fWeapon = ITEMSIsA(hItem, 45);
	if (!fArmor && !fWeapon)
		return;
	if (!ITEMSTestTypeHasDurability(hItem))
		return;
	dwChance = 5;
	if (fArmor)
		dwChance = 10;
	else if (ITEMSGetTypeThrowable(hItem))
	{
		if (!ptGame->fExpansion)
			return;
		dwChance = 5;
	}
	if (SeedRand(&hUnit->tSeed, 100) >= dwChance)
		return;
	nDurability = (DWORD)StatsUnitGetValue(hItem, 72) - 1;
	if (nDurability > 0)
	{
		nMaxDurability = StatsUnitCalcMaxDurability(hItem);
		if (nDurability >= nMaxDurability)
			nDurability = nMaxDurability;
		ITEMSStartRepair(ptGame, hItem);
		StatsUnitSetValue(hItem, 72, nDurability);
		SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, nDurability);
		return;
	}
#line 2824
	if (!fWeapon && !ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
	{
		ITEMSModeBreakItem(ptGame, hUnit, hItem);
		return;
	}
	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		nQuantity = StatsUnitGetValue(hItem, 70);
		if (nQuantity > 1)
		{
			nQuantity--;
			StatsUnitSetValue(hItem, 70, nQuantity);
			SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 70, nQuantity);
			nMaxDurability = StatsUnitCalcMaxDurability(hItem);
			StatsUnitSetValue(hItem, 72, nMaxDurability);
			SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, nMaxDurability);
		}
		else
		{
			StatsUnitSetValue(hItem, 72, 0);
			SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, 0);
		}
		if ((int)ITEMSGetTypeMaxStack(hItem) > 0)
			ITEMSStartRepair(ptGame, hItem);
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
	if (ITEMSGetType(hItem) == 4)
		ptCreate->nQuantity = StatsUnitGetValue(hItem, 14);
	else if (ITEMSGetTypeStackable(hItem))
	{
		nQuantity = StatsUnitGetValue(hItem, 70);
#line 2888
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
#line 2908
	else if (ITEMSDataTestFlagsDebug(hItem, 16777216, __LINE__, D2_THIS_FILE))
		strcpy(ptCreate->szName, ITEMSGetNameBuffer(hItem));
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
			hGold = ITEMSCreate(hUnit, nGoldIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, 1, FALSE, 0, 0);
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
#line 2999
	D2ASSERT(ptItem);
	UnitGetPosition(hUnit, (GAMECOORD *)&tPos);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	hRoom = ITEMSFindDropSpot(hRoom, &tPos, &tSpawn, 1);
	if (!hRoom)
		return;
	hEar = ITEMSCreate(hUnit, nEarIndex, ptGame, 4, ITEMQUAL_NORMAL, 1, 1, 1, FALSE, 0, 0);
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
#line 3034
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
#line 3065
	D2ASSERT(hRoom);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptGame = SUnitGetGame(hUnit);
	if (ptGame && ptGame->bDifficultyLevel > 0)
		bAct += 2;
	if (!(bAct < sgnItemsManaPotions)) {
		return sgadwItemsManaPotions[arrsize(sgadwItemsManaPotions) - 1]; }
	return sgadwItemsManaPotions[bAct];
}

UNIT *__fastcall ITEMSDuplicate(GAME *ptGame, UNIT *hItem, UNIT *hOwner, BOOL fSockets)
{
	BYTE abBuffer[1024];
	ITEMBRIEF tBrief;
	BYTE *pbData;
	GAMEROOM *hRoom;
	UNIT *hNewItem;
	UNIT *hNewItemItem;
	int nSize, nUsed, nSockets, i;
	int nResult;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hItem);
	pbData = abBuffer;
	nSize = ITEMSPackItem(hItem, abBuffer, sizeof(abBuffer), TRUE, TRUE, FALSE);
	ITEMSUnpackBrief(abBuffer, nSize, TRUE, &tBrief);
	hNewItem = ITEMSCreateFromBuffer(ptGame, hRoom, pbData, nSize, TRUE, &tBrief, &nUsed, 89);
	pbData += nUsed;
	nSize -= nUsed;
	ITEMSDataSetFlags(hNewItem, 524288, 1);
	ITEMSDataSetFlags(hNewItem, 8192, 0);
	if (fSockets && tBrief.nSockets)
	{
		nSockets = tBrief.nSockets;
		for (i = 0; i < nSockets; i++)
		{
			ITEMSUnpackBrief(pbData, nSize, TRUE, &tBrief);
			hNewItemItem = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize, TRUE, &tBrief, &nUsed, 89);
			pbData += nUsed;
			nSize -= nUsed;
			UnitSetMode(hNewItemItem, 4);
			if (!ITEMSModeSocketGem(ptGame, hNewItem, hNewItemItem->dwId, hNewItem->dwId, &nResult, FALSE, TRUE, FALSE))
			{
#line 3130
				D2ASSERT(0);
			}
			ITEMSDataSetFlags(hNewItemItem, 524288, 1);
			ITEMSDataSetFlags(hNewItemItem, 8192, 0);
			ITEMSDataSetCmdFlags(hNewItemItem, 1, 0);
		}
	}
	ITEMSStartRepair(ptGame, hNewItem);
	ITEMSStartReplenish(ptGame, hNewItem);
	INVENTORYModeClearItemFlags(ptGame, hNewItem);
	ITEMSDataSetCmdFlags(hNewItem, 1, 0);
	return hNewItem;
}

void __fastcall ITEMSStartRepair(GAME *ptGame, UNIT *hItem)
{
	int nRate, nFrames, nFrame;

	nRate = StatsUnitGetValue(hItem, 252);
	if (nRate)
	{
		nFrame = EventGetFirstFrame(ptGame, hItem, 3);
		if (!nFrame)
		{
			nFrames = 2500 / nRate + 1;
			nFrame = ptGame->nFrame + nFrames;
			EventAdd(ptGame, hItem, 3, nFrame);
		}
	}
}

void __fastcall ITEMSStartReplenish(GAME *ptGame, UNIT *hItem)
{
	int nRate, nFrames, nFrame;

	nRate = StatsUnitGetValue(hItem, 253);
	if (nRate)
	{
		nFrame = EventGetFirstFrame(ptGame, hItem, 3);
		if (!nFrame)
		{
			nFrames = 2500 / nRate + 1;
			nFrame = ptGame->nFrame + nFrames;
			EventAdd(ptGame, hItem, 3, nFrame);
		}
	}
}

static inline void ITEMSTreasurePush(TREASURECLASSSTACK *ptStack, TREASURECLASSREC *ptTC)
{
	ptStack->ptTC = ptTC;
	ptStack->nPicks = ABS(ptTC->nPicks);
	ptStack->nPicks = max(ptStack->nPicks, 1);
}

static inline int ITEMSTreasurePlayers(GAME *ptGame, UNIT *hKiller)
{
	UNIT *hPlayer;
	int nPlayers;

	hPlayer = hKiller;
	if (hPlayer && UnitGetType(hPlayer) != UNIT_PLAYER)
		hPlayer = AiGetOwner(hKiller);
	nPlayers = 1;
	if (hPlayer && UnitGetType(hPlayer) == UNIT_PLAYER)
		nPlayers = PartyCountLivingInLevel(ptGame, hPlayer);
	nPlayers = max(nPlayers, 1);
	return min(nPlayers, 8);
}

static inline int ITEMSTreasureNoDrop(GAME *ptGame, UNIT *hKiller, int nNoDrop, int nTotal)
{
	double dChance, dNoDrop;
	int nPlayers, i;

	nPlayers = ITEMSTreasurePlayers(ptGame, hKiller);
	nPlayers += (PlayerCountAlive(ptGame) - nPlayers) / 2;
	if (nPlayers <= 1)
		return nNoDrop;
	dChance = (double)nNoDrop / (double)(nNoDrop + nTotal);
	dNoDrop = dChance;
	for (i = 1; i < nPlayers; i++)
		dNoDrop *= dChance;
	dNoDrop = 1.0 - dNoDrop;
	if (dNoDrop != 0.0)
		return (int)((1.0 - dNoDrop) * nTotal / dNoDrop);
	return 0;
}

static inline int ITEMSGetFindStat(UNIT *hUnit, int nStat)
{
	UNIT *hOwner;
	int nValue;

	if (hUnit)
	{
		switch ((int)UnitGetType(hUnit))
		{
		case UNIT_PLAYER:
		case UNIT_MONSTER:
			nValue = StatsGetTotalValue(hUnit, nStat);
			hOwner = AiGetOwner(hUnit);
			if (hOwner)
				nValue += StatsGetTotalValue(hOwner, nStat);
			return nValue;
		}
	}
	return 0;
}

static inline DWORD ITEMSRollTreasureQuality(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, int nItem, int nLevel, TREASUREQUALITY *ptQuality)
{
	ITEMSTXT *ptItemStats;
	ITEMRATIOTXT *ptRatio;
	int nFind, nChance;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(nItem);
	if (!ptItemStats)
		return 0;
	nFind = ITEMSGetFindStat(hUnit, 80);
	nFind += ITEMSGetFindStat(hKiller, 80);
	ptRatio = (ITEMRATIOTXT *)ItemTblsGetItemRatio(nItem, ptGame->bDifficultyLevel, 100);
#line 3320
	D2ASSERT(ptRatio);
	nLevel -= ptItemStats->level;
	nChance = (ptRatio->Unique - nLevel / ptRatio->UniqueDivisor) * 128;
	nChance = nChance - ptQuality->aw[3] * nChance / 1024 - nFind;
	if (nChance <= 0)
		return ITEMQUAL_UNIQUE;
	if (SeedRand(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_UNIQUE;
	nChance = (ptRatio->Rare - nLevel / ptRatio->RareDivisor) * 128;
	nChance = nChance - ptQuality->aw[1] * nChance / 1024 - nFind;
	if (nChance <= 0)
		return ITEMQUAL_RARE;
	if (SeedRand(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_RARE;
	nChance = (ptRatio->Set - nLevel / ptRatio->SetDivisor) * 128;
	nChance = nChance - ptQuality->aw[2] * nChance / 1024 - nFind;
	if (nChance <= 0)
		return ITEMQUAL_SET;
	if (SeedRand(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_SET;
	nChance = (ptRatio->Magic - nLevel / ptRatio->MagicDivisor) * 128;
	nChance = nChance - ptQuality->aw[0] * nChance / 1024 - nFind;
	if (nChance <= 0)
		return ITEMQUAL_MAGIC;
	if (SeedRand(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_MAGIC;
	nChance = (ptRatio->HiQuality - nLevel / ptRatio->HiQualityDivisor) * 128 - nFind;
	if (nChance <= 0)
		return ITEMQUAL_HIQUALITY;
	if (SeedRand(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_HIQUALITY;
	nChance = (ptRatio->Normal - nLevel / ptRatio->NormalDivisor) * 128 - nFind;
	if (nChance <= 0)
		return ITEMQUAL_NORMAL;
	if (SeedRand(&hUnit->tSeed, nChance) < 128)
		return ITEMQUAL_NORMAL;
	return ITEMQUAL_LOW;
}

void __fastcall ITEMSDropTreasureClass(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, TREASURECLASSREC *ptTC, DWORD dwQuality, int nLevel, BOOL fAlways, UNIT **ptItems, int *pnItems, int nMaxItems)
{
	TREASURECLASSSTACK atStack[MAX_TREASURECLASS_STACK];
	TREASURECLASSREC *ptNewTC;
	ITEMCREATE tCreate;
	COLPOINT tPos, tSpawn;
	GAMEROOM *hSpawnRoom;
	ITEMSTXT *ptItemStats;
	UNIT *hItem, *hOwner;
	BOOL fExpansion;
	DWORD dwItemQuality;
	int nItems, nTCStackTop, nOldTop, nPicks, nLeft, nLow, nHigh, nTotal, nNoDrop, nRoll, nNode, nItem, nGold;
	DWORD i;
	int nEntries;
	int nFixed;
	DWORD dwRolled;
	int nRange;

	fExpansion = ptGame->fExpansion;
#line 3441
	D2ASSERT(ptTC);
	if (!pnItems)
		pnItems = &nItems;
	*pnItems = 0;
	if (!ptItems && nMaxItems <= 0)
		nMaxItems = 6;
#line 3449
	D2ASSERT(!ptItems || nMaxItems);
	atStack[0].ptTC = ptTC;
	atStack[0].nPicks = ABS(ptTC->nPicks);
	atStack[0].nPicks = max(atStack[0].nPicks, 1);
	atStack[0].tQuality = ptTC->tQuality;
	nTCStackTop = 1;
	do
	{
		nTCStackTop--;
		if (!atStack[nTCStackTop].ptTC)
			continue;
		if (!(fExpansion ? atStack[nTCStackTop].ptTC->nTotal : atStack[nTCStackTop].ptTC->nClassicTotal))
			continue;
		for (;;)
		{
			nPicks = atStack[nTCStackTop].nPicks;
			if (!nPicks)
				break;
			ptTC = atStack[nTCStackTop].ptTC;
			nTotal = fExpansion ? ptTC->nTotal : ptTC->nClassicTotal;
			if (!nTotal)
				break;
			if (ptTC->nPicks >= 0)
			{
				nRange = nTotal;
				nNoDrop = ptTC->nNoDrop;
				if (nNoDrop)
					nNoDrop = ITEMSTreasureNoDrop(ptGame, hKiller, nNoDrop, nTotal);
				if (!fAlways)
					nRange += nNoDrop;
				nRoll = SeedRand(&hUnit->tSeed, nRange);
				if (!fAlways)
				{
					if (nRoll < nNoDrop)
					{
						atStack[nTCStackTop].nPicks = nPicks - 1;
						continue;
					}
					nRoll -= nNoDrop;
				}
			}
			else
			{
				nFixed = ABS(ptTC->nPicks);
				nRoll = nFixed - nPicks;
				if (nRoll >= nTotal)
					break;
			}
			nLeft = nPicks - 1;
			atStack[nTCStackTop].nPicks = nLeft;
			if (fExpansion)
			{
				nLow = 0;
				nEntries = ptTC->nNumEntries;
				nHigh = ptTC->nNumEntries;
				while (nLow < nHigh)
				{
					nNode = nLow + (nHigh - nLow) / 2;
					if (nRoll > ptTC->ptEntries[nNode].nProb)
						nLow = nNode + 1;
					else if (nRoll < ptTC->ptEntries[nNode].nProb)
						nHigh = nNode;
					else
						break;
				}
				if (nLow >= nHigh)
					nNode = max(0, nLow - 1);
			}
			else
			{
				nEntries = ptTC->nNumEntries;
				for (nNode = 0; nNode < ptTC->nNumEntries; nNode++)
				{
					if (!ptTC->ptEntries[nNode].bExpansion && (nNode >= ptTC->nNumEntries - 1 || ptTC->ptEntries[nNode + 1].nClassicProb > nRoll))
						break;
				}
			}
			if (nNode >= nEntries)
				continue;
			if (ptTC->ptEntries[nNode].bTreasureClass)
			{
				ptNewTC = (TREASURECLASSREC *)MonsterTblsGetTreasureClassRec(ptTC->ptEntries[nNode].nIndex);
				nOldTop = nTCStackTop;
				if (nLeft > 0)
					nTCStackTop++;
#line 3604
				D2ASSERT(nTCStackTop < MAX_TREASURECLASS_STACK);
				atStack[nTCStackTop].ptTC = ptNewTC;
				atStack[nTCStackTop].nPicks = ABS(ptNewTC->nPicks);
				atStack[nTCStackTop].nPicks = max(atStack[nTCStackTop].nPicks, 1);
				for (int j = 0; j < 6; j++)
				{
					if (!atStack[nOldTop].tQuality.aw[j])
						atStack[nTCStackTop].tQuality.aw[j] = ptNewTC->tQuality.aw[j];
					else
						atStack[nTCStackTop].tQuality.aw[j] = (atStack[nOldTop].tQuality.aw[j] + 1024) * (ptNewTC->tQuality.aw[j] + 1024) / 1024 - 1024;
				}
				continue;
			}
			nItem = ptTC->ptEntries[nNode].nIndex;
			if (nItem < 0)
				continue;
			if (!fExpansion)
			{
				ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(nItem);
				if (!ptItemStats)
					continue;
				if (ptItemStats->wVersion >= 100)
					continue;
			}
			if (ptTC->ptEntries[nNode].bUnique)
				dwItemQuality = ITEMQUAL_UNIQUE;
			else if (ptTC->ptEntries[nNode].bSet)
				dwItemQuality = ITEMQUAL_SET;
			else if (dwQuality)
				dwItemQuality = dwQuality;
			else
			{
				dwRolled = ITEMSRollTreasureQuality(ptGame, hUnit, hKiller, nItem, nLevel, &atStack[nTCStackTop].tQuality);
				dwItemQuality = dwRolled;
			}
			UnitGetPosition(hUnit, &tPos);
			hSpawnRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tPos, &tSpawn, 1);
			if (!hSpawnRoom)
				continue;
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.hSpawner = hUnit;
			tCreate.ptSeed = NULL;
			tCreate.wVersion = ptGame->wField50New;
			tCreate.ptGame = ptGame;
			tCreate.dwClassId = nItem;
			tCreate.dwMode = 3;
			tCreate.nX = tSpawn.nX;
			tCreate.nY = tSpawn.nY;
			tCreate.hRoom = hSpawnRoom;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = dwItemQuality;
			tCreate.nLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
			if (UnitGetType(hUnit) == UNIT_MONSTER && hUnit->dwClassId == 391)
				tCreate.dwRollFlags = 1;
			hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
			if (!hItem)
				continue;
			if (ITEMSIsA(hItem, 4) && ptTC->ptEntries[nNode].wSpecial)
				UnitStatSet(hItem, 14, (int)(StatsUnitGetValue(hItem, 14) * ptTC->ptEntries[nNode].wSpecial) >> 8);
			if (ptItems)
				ptItems[*pnItems] = hItem;
			(*pnItems)++;
			if (*pnItems >= nMaxItems)
				return;
			if (hKiller && ITEMSGetType(hItem) == 4)
			{
				nGold = StatsGetTotalValue(hKiller, 79) + 100;
				hOwner = AiGetOwner(hKiller);
				if (hOwner)
					nGold += StatsGetTotalValue(hOwner, 79);
				UnitStatSet(hItem, 14, (int)(StatsUnitGetValue(hItem, 14) * nGold) / 100);
			}
		}
	} while (nTCStackTop);
}

void __fastcall ITEMSDropTreasureClassIndex(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, int nTC, DWORD dwQuality, int nLevel, BOOL fAlways, UNIT **ptItems, int *pnItems, int nMaxItems)
{
	TREASURECLASSREC *ptTC;

	ptTC = (TREASURECLASSREC *)MonsterTblsGetTreasureClassRec(nTC);
	if (ptTC)
		ITEMSDropTreasureClass(ptGame, hUnit, hKiller, ptTC, dwQuality, nLevel, fAlways, ptItems, pnItems, nMaxItems);
}
