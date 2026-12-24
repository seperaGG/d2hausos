#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Game\\ITEMS\\ItemMode.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "ItemMode.h"
#include "Items.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a2q2.h"
#include "../SKILLS/SkillItem.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../SKILLS/Skills.h"
#include "UnitStat.h"
static void __fastcall ITEMSModeClearMarkedItems(UNIT *hUnit, const char *szFile, int nLine);
#include "../PLAYER/PlrModes.h"
static void __fastcall ITEMSModeUseBookCharge(UNIT *hUnit, int nSkill);

static void __fastcall ITEMSModeApplySetBonus(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fEvent);
static void __fastcall ITEMSModeUpdateWeaponSkills(UNIT *hUnit);

static void __fastcall ITEMSModeCheckSkill(UNIT *hUnit, BOOL fLeft, SKILL *hSkillCurr);
static void __fastcall ITEMSModeApplyEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce);

static BOOL __fastcall ITEMSModePlaceInGrid(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fFromGround, DWORD dwPage);
static void __fastcall ITEMSModeAddBookCharges(UNIT *hUnit, UNIT *hItem, int nCharges);

static BOOL __fastcall ITEMSModeStackItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
static BOOL __fastcall ITEMSModeCanHoldTogether(ITEMHANDINFO *ptA, ITEMHANDINFO *ptB);

static void __fastcall ITEMSModeGetHandInfo(UNIT *hUnit, UNIT *hItem, ITEMHANDINFO *ptInfo);
#define UNIT_ITEM			4
#define ITEMTYPE_GOLD		4
#define ITEMTYPE_GEM		20
#define ITEM_MODE_INVBELT	2
#define STAT_GOLD			14
#define STAT_QUANTITY		70
#define NUM_EVENTS			14

typedef struct BELTSTXT BELTSTXT;

struct ITEMQUEST
{
 	int			nQuest;
 	BYTE		bItemQuest;
 	BYTE		unobserved_05[3];
};
static ITEMQUEST sgatItemQuests[4] =
{
	{ 3, 4 }, { 18, 17 }, { 19, 18 }, { 27, 25 },
};
static DWORD sgadwRefreshCategories[4] =
{
	1, 3, 4, 5,
};
static DWORD sgnRefreshCategories = 4;

struct ITEMHANDINFO
{
 	BOOL		field_00;
 	BOOL		field_04;
 	BOOL		field_08;
 	BOOL		field_0c;
 	BOOL		field_10;
 	BOOL		field_14;
 	BOOL		field_18;
 	BOOL		field_1c;
 	BOOL		field_20;
 	BOOL		field_24;
};

static void __fastcall ITEMSModeClearMarkedItems(UNIT *hUnit, const char *szFile, int nLine)
{
	void *hInventory;
	void *ptNode;
	UNIT *hItem;

#line 103
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 106
	D2ASSERT(hInventory);
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (void *)INVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (!ITEMSDataTestFlagsDebug(hItem, 4, nLine, szFile))
			continue;
		ITEMSDataSetFlags(hItem, 4, 0);
		SCmdSendSpellIcon(SUnitGetClient(hUnit), hItem, 255, 1, 0, 65535);
	}
}

#line 66
static void *ITEMSModeGetItemInventory(UNIT *hItem)
{
	return hItem->ptInventory;
}

extern void * __fastcall ITEMSModeGetInventory(UNIT *hItem);
__inline void * __fastcall ITEMSModeGetInventory(UNIT *hItem)
{
	D2ASSERT(hItem);
	return hItem->ptInventory;
}

static int __fastcall ITEMSModeGetBookSkill(UNIT *hItem)
{
	DWORD nType;
	BOOKSTXT *pSuffix;

#line 127
	D2ASSERT(hItem);

	nType = ITEMSGetType(hItem);
	if (nType == 22 || nType == 18)
	{
		pSuffix = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 133
		D2ASSERT(pSuffix);
		if (nType == 22)
			return pSuffix->skillscrolloffset;
		if (nType == 18)
			return pSuffix->skillbookoffset;
#line 139
		D2ASSERT(0);
	}
	return -1;
}

BOOL __fastcall ITEMSModeUpdateBookSkill(UNIT *hUnit, UNIT *hItem, BOOL fAdd)
{
	int nSkill;
	int nQuantity;
	int nCount;
	SKILL *hSkill;
	BOOL bOk;

	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill != -1)
	{
		nQuantity = StatsUnitGetValue(hItem, STAT_QUANTITY);
		if (nQuantity || !ITEMSIsA(hItem, 18))
		{
			if (!nQuantity)
				nQuantity = 1;
			hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill);
			bOk = TRUE;
			if (fAdd)
			{
				if (!hSkill)
				{
					nCount = nQuantity;
					StatsUnitAddValue(hUnit, 5, nQuantity);
					SkillsAdd(hUnit, nSkill);
					hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill);
#line 186
					D2ASSERT(hSkill);
				}
				else
					nCount = SkillsGetNodeCount(hSkill) + nQuantity;
			}
			else if (hSkill)
			{
				nCount = SkillsGetNodeCount(hSkill) - nQuantity;
				if (nCount < 0)
					nCount = 0;
			}
			else
			{
#line 197
				D2ASSERT(0);
				bOk = FALSE;
			}
			if (bOk)
			{
				SkillsSetNodeCount(hSkill, nCount);
				SCmdSendSkillState(SUnitGetClient(hUnit), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount);
				return TRUE;
			}
		}
	}
	return FALSE;
}

extern void ITEMSModeRemoveItemSkill(UNIT *hUnit, UNIT *hItem); __inline void ITEMSModeRemoveItemSkill(UNIT *hUnit, UNIT *hItem)
{
#line 416
	D2ASSERT(hUnit);
#line 417
	D2ASSERT(hItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
}

void __fastcall ITEMSModeRemoveEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce, BOOL fClamp)
{
	UNIT *hOther;

	if (!hUnit)
		return;
	hOther = NULL;
	if (hUnit->eType == UNIT_PLAYER)
		hOther = (UNIT *)INVENTORYFindEquippedMatch(hUnit->ptInventory);

#line 452
	if (!ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE) || *(volatile BOOL *)&fForce)
	{
		StatsUnitRemoveDye(hUnit, hItem);
		SkillsItemRemovePassiveMods(ptGame, hUnit, hItem, 4);
	}
	if (UnitIsBarbarian(hUnit) && hOther && ITEMSIsA(hItem, 45) && hOther != hItem)
	{
#line 467
		if ((!ITEMSDataTestFlagsDebug(hOther, 256, __LINE__, D2_THIS_FILE) || fForce) && StatsTestModifying(hOther))
		{
			StatsUnitRemoveDye(hUnit, hOther);
			StatsUnitApplyDye(hUnit, hOther, 1);
		}
	}
	ITEMSModeRemoveItemSkill(hUnit, hItem);
	if (fClamp)
		StatsUnitClampToMax(hUnit);
}

static __inline void *ITEMSModeQuestRecord(GAME *ptGame, UNIT *hUnit)
{
	return ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
}

BOOL __fastcall ITEMSModeCanTakeQuestItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	GAMEITEMSTXT *ptItemStats;
	GAMEITEMSTXT *ptInvStats;
	void *ptNode;
	void *ptNext;
	UNIT *hInvItem;
	DWORD dwCode;
	int nQuest;
	int i;
	void *pInventory;

	ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptItemStats->quest)
		return TRUE;
	dwCode = ptItemStats->code;
	if (dwCode == 544437089)
	{
		if (!StepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 9, 5))
			return FALSE;
	}
	else if (dwCode == 540291946)
	{
		if (StepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 20, 0))
			return FALSE;
	}
	else if (dwCode == 544897400)
	{
		if (!StepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 20, 5))
			return FALSE;
	}
	nQuest = ptItemStats->quest - 1;
	if (nQuest == 9)
	{
		if (StepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 10, 0) && ptItemStats->code != 544763746)
			return FALSE;
	}
	else if (nQuest == 4)
	{
		if (StepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), 4, 0) && ptItemStats->code != 543647084)
			return FALSE;
	}
	else
	{
		for (i = 0; i < arrsize(sgatItemQuests); i++)
			if (ptItemStats->quest == sgatItemQuests[i].bItemQuest && StepTestGridBit(ITEMSModeQuestRecord(ptGame, hUnit), sgatItemQuests[i].nQuest, 0))
				return FALSE;
	}
	pInventory = hUnit->ptInventory;
	for (ptNode = INVENTORYGetCategoryListHead(pInventory); ptNode; ptNode = ptNext)
	{
		hInvItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		ptInvStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hInvItem->dwClassId);
		if (!ptInvStats->quest || ITEMSDataGetPage(hInvItem) == 1 || ptInvStats->quest != ptItemStats->quest)
			continue;
		if (ptItemStats->code == ptInvStats->code
			|| (ptItemStats->code == 540291946 && ptInvStats->code == 540291943)
			|| (ptItemStats->code == 540291943 && ptInvStats->code == 540291946)
			|| (ptItemStats->code == 544435042 && ptInvStats->code == 543452002)
			|| (ptItemStats->code == 543452002 && ptInvStats->code == 544435042)
			|| (ptItemStats->code == 540226404 && ptInvStats->code == 540226407)
			|| (ptItemStats->code == 540226407 && ptInvStats->code == 540226404)
			|| (ptItemStats->code == 544502632 && ptInvStats->code == 543585133)
			|| (ptItemStats->code == 543585133 && ptInvStats->code == 544502632)
			|| (ptItemStats->code == 544502632 && ptInvStats->code == 544237942)
			|| (ptItemStats->code == 544237942 && ptInvStats->code == 544502632)
			|| (ptItemStats->code == 540173937 && ptInvStats->code == 540108401)
			|| (ptItemStats->code == 540108401 && ptInvStats->code == 540173937)
			|| (ptItemStats->code == 540173937 && ptInvStats->code == 544368753)
			|| (ptItemStats->code == 544368753 && ptInvStats->code == 540173937)
			|| (ptItemStats->code == 540173937 && ptInvStats->code == 544826737)
			|| (ptItemStats->code == 544826737 && ptInvStats->code == 540173937)
			|| (ptItemStats->code == 540173937 && ptInvStats->code == 544367217)
			|| (ptItemStats->code == 544367217 && ptInvStats->code == 540173937))
			return FALSE;
	}
	return TRUE;
}

void __fastcall ITEMSModePickupToCursor(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	INVENTORY *hInventory;
	UNIT *hItem;

#line 730
	D2ASSERT(ptGame);
#line 731
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 736
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return;
	if (PlayerIsBusy(hUnit))
		return;
#line 752
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM)
		return;
	if (hItem->dwMode != 3)
	{
		*pnResult = 1;
		return;
	}
	if (!ITEMSModeCanTakeQuestItem(ptGame, hUnit, hItem))
	{
		DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
		ITEMSDataSetPage(hItem, 255);
		hItem->dwFlags0 |= 4096;
		UnitSetMode(hItem, 3);
		SUnitSetEvent(hUnit, 18, hUnit);
		return;
	}
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
#line 783
	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
		ITEMSModePickupGold(ptGame, hUnit, hItem);
	else
	{
		UnitClearCollision(hItem);
		UnitRoomRemoveUnit(hItem);
		hItem->dwFlags0 &= ~2;
		INVENTORYSetCursorItem(hInventory, hItem);
		UnitSetMode(hItem, 4);
		ITEMSDataSetCmdFlags(hItem, 64, 1);
		ITEMSDataSetPage(hItem, 255);
		UnitSetChanged(hUnit, 1);
		hItem->dwFlags0 &= ~33554432;
		INVENTORYAddDeltaNode(hInventory, hItem);
		QuestsItemAcquired(ptGame, hUnit, hItem);
	}
	SUnitSetEvent(hUnit, 1, hUnit);
}

void __fastcall ITEMSModePickupGold(GAME *ptGame, UNIT *hUnit, UNIT *hGold)
{
	int nMaxGold;
	int nGold;
	int nAmount;
	int nTake;
	int nLeft;
	UNIT *hOwner;

	nMaxGold = UnitCalcGoldLimit(hUnit);
	nGold = StatsUnitGetValue(hUnit, STAT_GOLD);
	nAmount = StatsUnitGetValue(hGold, STAT_GOLD);
	nLeft = 0;
	nTake = nAmount;
	if (nAmount + nGold > nMaxGold)
	{
		nTake = nMaxGold - nGold;
		nLeft = nAmount - nTake;
	}
	hOwner = SUnitGetOwner(ptGame, hGold);
	if (hOwner && hOwner->eType == UNIT_PLAYER)
		UnitStatAdd(hUnit, STAT_GOLD, nTake);
	else if (SUnitGetParty(hUnit) != 65535)
		nLeft = PartyShareGold(ptGame, hUnit, nAmount);
	else
		UnitStatAdd(hUnit, STAT_GOLD, nTake);
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hGold), hGold->eType, hGold->dwId);
	UnitClearCollision(hGold);
	UnitRoomRemoveUnit(hGold);
	hGold->dwFlags0 &= ~2;
	ITEMSFree(ptGame, hGold);
	if (nLeft > 0)
	{
		ITEMSDropGoldPiles(ptGame, hUnit, nLeft);
		SUnitSetEvent(hUnit, 22, hUnit);
	}
}

static void __fastcall ITEMSModeGetHandInfo(UNIT *hUnit, UNIT *hItem, ITEMHANDINFO *ptInfo)
{
	int i;

#line 1026
	D2ASSERT(hItem);
#line 1027
	D2ASSERT(hUnit);
	for (i = 0; i < (int)(sizeof(ITEMHANDINFO) / sizeof(DWORD)); i++)
		((DWORD *)ptInfo)[i] = 0;
	if (UnitIsBarbarian(hUnit))
		ptInfo->field_1c = TRUE;
#line 1045
	if (ITEMSGetType(hItem) == 27)
		ptInfo->field_00 = TRUE;
#line 1049
	if (ITEMSGetType(hItem) == 35)
		ptInfo->field_04 = TRUE;
#line 1053
	if (ITEMSGetType(hItem) == 5)
		ptInfo->field_08 = TRUE;
#line 1057
	if (ITEMSGetType(hItem) == 6)
		ptInfo->field_0c = TRUE;
	if (ITEMSIsA(hItem, 2))
		ptInfo->field_10 = TRUE;
	if (ITEMSGetTypeTwoHanded(hItem))
		ptInfo->field_18 = TRUE;
	if (ITEMSIsA(hItem, 45))
		ptInfo->field_14 = TRUE;
	if (ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, 125))
		ptInfo->field_20 = TRUE;
#line 1078
	if (ITEMSGetType(hItem) == 10)
		ptInfo->field_24 = TRUE;
}

static BOOL __fastcall ITEMSModeCanHoldTogether(ITEMHANDINFO *ptA, ITEMHANDINFO *ptB)
{
	if ((ptA->field_00 && ptB->field_08) || (ptA->field_08 && ptB->field_00))
		return TRUE;
	if ((ptA->field_04 && ptB->field_0c) || (ptA->field_0c && ptB->field_04))
		return TRUE;
	if ((ptA->field_14 && !ptA->field_18 && ptB->field_10) || (ptB->field_14 && !ptB->field_18 && ptA->field_10))
		return TRUE;
	if (ptA->field_14 && !ptA->field_18 && ptB->field_14 && !ptB->field_18 && (ptA->field_1c || ptB->field_1c))
		return TRUE;
	if (ptA->field_24 && ptB->field_24)
		return TRUE;
	return FALSE;
}

BOOL __fastcall ITEMSModeFindBodyLoc(UNIT *hUnit, UNIT *hItem, int *pnLoc, BOOL fNoFit)
{
	void *hInventory;
	UNIT *hRight;
	UNIT *hLeft;
	UNIT *hFirst;
	UNIT *hSecond;
	DWORD nType;
	BYTE bLoc1;
	BYTE bLoc2;
	ITEMHANDINFO tOther;
	ITEMHANDINFO tItem;

#line 1129
	D2ASSERT(hUnit);
#line 1130
	D2ASSERT(hItem);
	{
		if (fNoFit)
		{
			if (!ITEMSTestHasBodyLoc(hItem))
				return FALSE;
#line 1135
			if (!ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE))
				return FALSE;
			if (!ITEMSTestEffectsActive(hItem))
				return FALSE;
#line 1137
			if (ITEMSGetType(hItem) == 38)
				return FALSE;
		}
#line 1144
		else if (!ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0) || !ITEMSTestHasBodyLoc(hItem) || !ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE) || !ITEMSTestEffectsActive(hItem))
			return FALSE;
		else if (ITEMSGetType(hItem) == 38)
			return FALSE;
		hInventory = hUnit->ptInventory;
		hRight = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
		hLeft = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
#line 1154
		nType = ITEMSGetType(hItem);
		if (ITEMSGetQuiverByIndex(nType))
		{
			if (!(hRight && ITEMSGetShoots(hRight) == (int)nType) && !(hLeft && ITEMSGetShoots(hLeft) == (int)nType))
				return FALSE;
		}
		ITEMSGetTypeBodyLocs(hItem, &bLoc1, &bLoc2);
		if (bLoc1 == bLoc2)
		{
			if (INVENTORYGetLocSlot(hInventory, bLoc1))
				return FALSE;
			*pnLoc = bLoc1;
			return TRUE;
		}
		ITEMSModeGetHandInfo(hUnit, hItem, &tItem);
		hFirst = (UNIT *)INVENTORYGetLocSlot(hInventory, bLoc1);
		hSecond = (UNIT *)INVENTORYGetLocSlot(hInventory, bLoc2);
		if (hFirst && hSecond)
			return FALSE;
		if (!hFirst && !hSecond)
		{
			*pnLoc = bLoc1;
			return TRUE;
		}
		if (hFirst)
		{
			ITEMSModeGetHandInfo(hUnit, hFirst, &tOther);
			if (!ITEMSModeCanHoldTogether(&tItem, &tOther))
				return FALSE;
			*pnLoc = bLoc2;
			return TRUE;
		}
		ITEMSModeGetHandInfo(hUnit, hSecond, &tOther);
		if (!ITEMSModeCanHoldTogether(&tItem, &tOther))
			return FALSE;
		*pnLoc = bLoc1;
		return TRUE; }
}

static __inline BOOL ITEMSModeStackOntoInventory(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult);

static __inline void ITEMSModeDropBack(UNIT *hUnit, UNIT *hItem, int nEvent)
{
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
	ITEMSDataSetPage(hItem, 255);
	hItem->dwFlags0 |= 4096;
	UnitSetMode(hItem, 3);
	SUnitSetEvent(hUnit, nEvent, hUnit);
}

static __inline void ITEMSModeLeaveRoom(UNIT *hItem)
{
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hItem);
	if (hRoom)
	{
		DungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
		UnitClearCollision(hItem);
		UnitRoomRemoveUnit(hItem);
	}
}

static BOOL __fastcall ITEMSModeStackItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	UNIT *hDest;
	int nTries;
	DWORD nType;
	int nSrcValue;
	int nDstValue;
	int nMaxStack;
	int nQuantity;
	GAMEROOM *hRoom;

	hInventory = hUnit->ptInventory;
	hDest = NULL;
	nTries = 0;
	while (StatsUnitGetValue(hItem, STAT_QUANTITY) > 0)
	{
		nTries++;
#line 816
		nType = ITEMSGetType(hItem);
		if (ITEMSAutoStacks(hItem))
		{
			if (ITEMSGetQuiver(hItem))
			{
				hDest = (UNIT *)INVENTORYFindEquippedStack(hInventory, nType, hDest);
				if (!hDest)
					hDest = (UNIT *)INVENTORYFindGridStack(hInventory, nType, hDest);
			}
			else
				hDest = (UNIT *)INVENTORYFindGridStack(hInventory, nType, hDest);
		}
		if (!hDest)
			return FALSE;
		if (!ITEMSTestCanStack(hItem, hDest))
			continue;
		nSrcValue = StatsUnitGetValue(hItem, STAT_QUANTITY);
		nDstValue = StatsUnitGetValue(hDest, STAT_QUANTITY);
		if (nDstValue + nSrcValue > (int)ITEMSGetTypeMaxStack(hDest))
		{
			nMaxStack = ITEMSGetTypeMaxStack(hDest);
#line 844
			D2ASSERT(nMaxStack >= 0);
			StatsUnitSetValue(hDest, STAT_QUANTITY, nMaxStack);
			SCmdSendItemStat(SUnitGetClient(hUnit), hDest, 1, STAT_QUANTITY, nMaxStack);
			nQuantity = nDstValue - nMaxStack + nSrcValue;
#line 849
			D2ASSERT(nQuantity >= 0);
			StatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
#line 852
			if (ITEMSGetType(hItem) == 18)
				if (ITEMSGetType(hDest) == 18)
				{
					nMaxStack = ITEMSGetTypeMaxStack(hDest);
					ITEMSModeAddBookCharges(hUnit, hDest, nMaxStack - nDstValue);
				}
			continue;
		}
		nQuantity = nDstValue + nSrcValue;
#line 860
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hDest, STAT_QUANTITY, nQuantity);
		StatsUnitSetValue(hItem, STAT_QUANTITY, 0);
		SCmdSendItemStat(SUnitGetClient(hUnit), hDest, 1, STAT_QUANTITY, nQuantity);
#line 884
		if (ITEMSGetType(hItem) == 18)
			if (ITEMSGetType(hDest) == 18)
				ITEMSModeAddBookCharges(hUnit, hDest, nSrcValue);
		hRoom = (GAMEROOM *)UnitGetPathRoom(hItem);
		if (hRoom)
		{
			DungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
		hItem->dwFlags0 &= ~2;
		ITEMSFree(ptGame, hItem);
		INVENTORYSetCursorItem(hInventory, 0);
		return TRUE;
	}
	if (!nTries)
		return FALSE;
#line 907
	D2ASSERT(0);
	return FALSE;
}

static void __fastcall ITEMSModeAddBookCharges(UNIT *hUnit, UNIT *hItem, int nCharges)
{
	int nSkill;
	SKILL *hSkill;
	int nCount;

#line 150
	D2ASSERT(hUnit);
#line 151
	D2ASSERT(hItem);
	nSkill = ITEMSModeGetBookSkill(hItem);
	if (nSkill == -1)
		return;
	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill);
	if (!hSkill)
		return;
	nCount = SkillsGetNodeCount(hSkill);
	nCount += nCharges;
	SkillsSetNodeCount(hSkill, nCount);
	SCmdSendSkillState(SUnitGetClient(hUnit), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount);
}

static __inline BOOL ITEMSModeStackTome(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;
	UNIT *hDest;
	int nSrcValue;
	int nDstValue;
	int nDstMaxValue;
	int nQuantity;
	GAMEROOM *hRoom;

#line 935
	D2ASSERT(ptGame);
	hInventory = hUnit->ptInventory;
	hDest = (UNIT *)INVENTORYFindGridBook(hInventory, hItem, 0);
	if (!hDest)
		return FALSE;
	nSrcValue = StatsUnitGetValue(hItem, STAT_QUANTITY);
#line 947
	D2ASSERT(nSrcValue >= 0);
	nDstValue = StatsUnitGetValue(hDest, STAT_QUANTITY);
#line 949
	D2ASSERT(nDstValue >= 0);
	nDstMaxValue = ITEMSGetTypeMaxStack(hDest);
#line 951
	D2ASSERT(nDstMaxValue >= 0);
	if (nDstValue + nSrcValue > nDstMaxValue)
	{
		StatsUnitSetValue(hDest, STAT_QUANTITY, nDstMaxValue);
		SCmdSendItemStat(SUnitGetClient(hUnit), hDest, 1, STAT_QUANTITY, nDstMaxValue);
		nQuantity = nDstValue - nDstMaxValue + nSrcValue;
#line 959
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
		SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, STAT_QUANTITY, nQuantity);
		ITEMSModeAddBookCharges(hUnit, hDest, nDstMaxValue - nDstValue);
	}
	else
	{
		nQuantity = nDstValue + nSrcValue;
#line 970
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hDest, STAT_QUANTITY, nQuantity);
		SCmdSendItemStat(SUnitGetClient(hUnit), hDest, 1, STAT_QUANTITY, nQuantity);
		ITEMSModeAddBookCharges(hUnit, hDest, nSrcValue);
		hRoom = (GAMEROOM *)UnitGetPathRoom(hItem);
		if (hRoom)
		{
			DungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
		hItem->dwFlags0 &= ~2;
		ITEMSFree(ptGame, hItem);
		INVENTORYSetCursorItem(hInventory, 0);
	}
	return TRUE;
}

static __inline BOOL ITEMSModeScrollOntoTome(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult)
{
	INVENTORY *hInventory;
	UNIT *hDest;

	hInventory = hUnit->ptInventory;
	hDest = (UNIT *)INVENTORYFindGridBook(hInventory, hItem, 0);
	if (hDest)
		return ITEMSModeScrollToTome(ptGame, hUnit, hItem->dwId, hDest->dwId, pnResult);
	return FALSE;
}

static __inline BOOL ITEMSModeStackOntoInventory(GAME *ptGame, UNIT *hUnit, UNIT *hItem, int *pnResult)
{
	DWORD nType;

#line 997
	nType = ITEMSGetType(hItem);
	if (nType == 22)
		return ITEMSModeScrollOntoTome(ptGame, hUnit, hItem, pnResult);
	if (nType == 18)
		return ITEMSModeStackTome(ptGame, hUnit, hItem);
	if (ITEMSGetTypeStackable(hItem) && ITEMSAutoStacks(hItem))
		return ITEMSModeStackItem(ptGame, hUnit, hItem);
	return FALSE;
}

extern void ITEMSModeAddItemSkill(UNIT *hUnit, UNIT *hItem);
__inline void ITEMSModeAddItemSkill(UNIT *hUnit, UNIT *hItem)
{
#line 214
	D2ASSERT(hUnit);
#line 215
	D2ASSERT(hItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
}

static BOOL __fastcall ITEMSModePlaceInGrid(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fFromGround, DWORD dwPage)
{
	void *hInventory;
	GAMEROOM *hRoom;

#line 1233
	D2ASSERT(ptGame);
	hInventory = hUnit->ptInventory;
#line 1236
	D2ASSERT(hInventory);
	if (INVENTORYPlaceItem(hInventory, hItem, UnitGetInvRecordIndex(hUnit, dwPage), 0, 0))
	{
	if (fFromGround)
	{
		hRoom = (GAMEROOM *)UnitGetPathRoom(hItem);
		if (hRoom)
		{
			DungeonRoomAddNode(hRoom, hItem->eType, hItem->dwId);
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
	}
	if (INVENTORYAddItem(hInventory, hItem, 1))
	{
		INVENTORYSetCursorItem(hInventory, 0);
		ITEMSModeAddItemSkill(hUnit, hItem);
		hItem->dwFlags0 &= ~2;
		UnitSetMode(hItem, 0);
		ITEMSDataSetCmdFlags(hItem, 128, 1);
		INVENTORYAddDeltaNode(hInventory, hItem);
		UnitSetChanged(hUnit, 1);
		hItem->dwFlags0 &= ~33554432;
		ITEMSDataSetPage(hItem, dwPage);
		QuestsItemAcquired(ptGame, hUnit, hItem);
		return TRUE;
	}
#line 1266
	D2ASSERT(0);
	}
	return FALSE;
}

BOOL __fastcall ITEMSModePickupToInventory(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	void *hInventory;
	UNIT *hItem;

#line 1277
	D2ASSERT(ptGame);
#line 1278
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 1283
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	if (PlayerIsBusy(hUnit))
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 3)
	{
		*pnResult = 1;
		return FALSE;
	}
#line 1317
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	if (!ITEMSModeCanTakeQuestItem(ptGame, hUnit, hItem))
	{
		ITEMSModeDropBack(hUnit, hItem, 18);
		return FALSE;
	}
	SUnitSetEvent(hUnit, 1, hUnit);
#line 1328
	if (ITEMSGetType(hItem) == ITEMTYPE_GOLD)
	{
		ITEMSModePickupGold(ptGame, hUnit, hItem);
		return TRUE;
	}
	if (ITEMSModeStackOntoInventory(ptGame, hUnit, hItem, (int *)&dwItemId))
		return FALSE;
	if (ITEMSModeFindBodyLoc(hUnit, hItem, (int *)&dwItemId, FALSE))
	{
		if (INVENTORYTestBodyLocPlace(hUnit, dwItemId, hItem, 0) != 1)
		{
			*pnResult = 1;
			return FALSE;
		}
		ITEMSModeLeaveRoom(hItem);
		if (!ITEMSModeEquipFromGround(ptGame, hUnit, hItem, FALSE))
			return FALSE;
		QuestsItemAcquired(ptGame, hUnit, hItem);
		return TRUE;
	}
	if (ITEMSGetTypeBelt(hItem) && ITEMSTestAutobeltOrFits(hInventory, hItem) && INVENTORYAddBeltItem(hInventory, hItem))
	{
		if (UnitGetPathRoom(hItem))
		{
			DungeonRoomAddNode(UnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
		}
		if (INVENTORYAddItem(hInventory, hItem, 2))
		{
			INVENTORYSetCursorItem(hInventory, 0);
			if (hUnit->eType == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, ITEM_MODE_INVBELT);
			ITEMSDataSetCmdFlags(hItem, 8192, 1);
			hItem->dwFlags0 &= ~33554432;
			INVENTORYAddDeltaNode(hInventory, hItem);
			UnitSetChanged(hUnit, 1);
			return TRUE;
		}
#line 1382
		D2ASSERT(0);
	}
	if (ITEMSModePlaceInGrid(ptGame, hUnit, hItem, TRUE, 0))
		return TRUE;
	ITEMSModeDropBack(hUnit, hItem, 22);
	return FALSE;
}

static inline void ITEMSModeDropCubeContents(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	GAMEITEMSTXT *ptItemStats;
	void *hInventory;
	void *ptNode;
	void *ptNext;
	UNIT *hInvItem;
	UNIT *hRemove;
	DWORD dwFlags;
	BYTE bPage;
	DWORD dwRecord;
	GAMEROOM *hRoom;
	COLPOINT tFrom;
	COLPOINT tTo;

	ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1400
	D2ASSERT(ptItemStats);
	if (ptItemStats->code != 544763746)
		return;
	hInventory = hUnit->ptInventory;
	ptNode = INVENTORYGetCategoryListHead(hInventory);
	while (ptNode)
	{
		hInvItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hInvItem) == 3)
		{
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			ITEMSDataSetPreviousPage(hItem, 3);
			SCmdSendItemFromGrid(SUnitGetClient(hUnit), hUnit, hInvItem, dwFlags);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hInvItem);
#line 1416
			D2ASSERT(hRemove);
#line 1417
			D2ASSERT(hInvItem == hRemove);
			bPage = ITEMSDataGetPage(hInvItem);
			dwRecord = UnitGetInvRecordIndex(hUnit, bPage);
#line 1421
			INVENTORYClearGridLocationSafe(hInventory, hUnit, hItem, UnitGetX(hInvItem), UnitGetY(hInvItem), dwRecord, 0, bPage, D2_THIS_FILE, __LINE__);
			UnitSetMode(hRemove, 4);
			ITEMSDataSetPage(hInvItem, 0);
			if (!ITEMSModePlaceCursorItem(ptGame, hUnit, hInvItem->dwId, 0, 0, TRUE, TRUE, NULL))
			{
				ITEMSDataSetPage(hInvItem, 255);
				UnitGetPosition(hUnit, &tFrom);
				hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
				if (!hRoom)
				{
#line 1436
					D2WARN("lost item, oh well");
					continue;
				}
				UnitInitPosition(hInvItem, hRoom, tTo.nX, tTo.nY);
				UnitSetCollision(hInvItem, hRoom, tTo.nX, tTo.nY);
				AddUnitToRoom(hInvItem, hRoom);
				hInvItem->dwFlags0 |= 4098;
				UnitSetMode(hInvItem, 3);
				QuestsItemDropped(ptGame, hUnit, hInvItem);
			}
		}
		ptNode = ptNext;
	}
}

void __fastcall ITEMSModeDropCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId)
{
	UNIT *hItem;
	GAMEROOM *hRoom;
	COLPOINT tFrom;
	COLPOINT tTo;

#line 1459
	D2ASSERT(ptGame);
#line 1460
	D2ASSERT(hUnit);
#line 1463
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4)
		return;
	UnitGetPosition(hUnit, (GAMECOORD *)&tFrom);
	hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
	if (!hRoom)
	{
#line 1492
		D2WARN("lost item");
		return;
	}
	UnitInitPosition(hItem, hRoom, tTo.nX, tTo.nY);
	UnitSetCollision(hItem, hRoom, tTo.nX, tTo.nY);
	AddUnitToRoom(hItem, (DUNGEONROOM *)hRoom);
	hItem->dwFlags0 |= 2;
	INVENTORYSetCursorItem(hUnit->ptInventory, 0);
	if (ITEMSModeHasContents(hItem))
		ITEMSDataSetFlags(hItem, 1, 1);
#line 1503
	if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hItem, 16384, 0);
	hItem->dwFlags0 |= 4096;
	UnitSetMode(hItem, 3);
	hItem->dwFlags0 |= 33554432;
	ITEMSDataSetPage(hItem, 255);
	QuestsItemDropped(ptGame, hUnit, hItem);
	ITEMSModeDropCubeContents(ptGame, hUnit, hItem);
}

BOOL __fastcall ITEMSModePlaceCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int nX, int nY, BOOL fAnywhere, BOOL fSend, INVENTORY *hOtherInventory)
{
	UNIT *hItem;
	BYTE bPage;
	void *hInventory;
	DWORD dwRecord;
	BOOL fClearCursor;
	BOOL fTrade;

#line 1528
	D2ASSERT(ptGame);
#line 1529
	D2ASSERT(hUnit);
#line 1532
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4)
		return FALSE;
	bPage = ITEMSDataGetPage(hItem);
	hInventory = hUnit->ptInventory;
	if (hOtherInventory)
		hInventory = hOtherInventory;
	fTrade = FALSE;
	fClearCursor = TRUE;
	dwRecord = UnitGetInvRecordIndex(hUnit, bPage);
	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (bPage)
		{
		case 1:
			fClearCursor = FALSE;
			break;
		case 2:
			fTrade = TRUE;
			break;
		}
	}
	if (fAnywhere)
	{
		if (!INVENTORYPlaceItem(hInventory, hItem, dwRecord, 0, bPage))
			goto fail;
	}
	else
	{
		if (nX < 0)
			nX = 0;
		if (nY < 0)
			nY = 0;
		if (!INVENTORYPlaceItemAt(hInventory, hItem, nX, nY, dwRecord, 0, bPage))
			return FALSE;
	}
	if (!INVENTORYAddItem(hInventory, hItem, 1))
		goto fail;
	if (ITEMSDataGetPage(hItem) != 4 && hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
	hItem->dwFlags0 &= ~2;
	if (fClearCursor)
		INVENTORYSetCursorItem(hInventory, 0);
	UnitSetMode(hItem, 0);
	if (fSend)
	{
		ITEMSDataSetCmdFlags(hItem, 2, 1);
		if (ITEMSModeHasContents(hItem))
			ITEMSDataSetFlags(hItem, 1, 1);
#line 1641
		if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
			ITEMSDataSetFlags(hItem, 16384, 0);
		UnitSetChanged(hUnit, 1);
		INVENTORYAddDeltaNode(hInventory, hItem);
	}
	if (fTrade == TRUE)
		PlrTradeAddItem(ptGame, hUnit, hItem);
	return TRUE;
	fail: return FALSE;
}

BOOL __fastcall ITEMSModeTakeToCursor(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult, int nSend, BOOL fFlag20, INVENTORY *hOtherInventory, BOOL fForce)
{
	void *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	BYTE bPage;
	DWORD dwRecord;
	DWORD dwX;
	DWORD dwY;
	BOOL fClearCursor;
	BOOL fTrade;

#line 1662
	D2ASSERT(ptGame);
#line 1663
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
	if (hOtherInventory)
		hInventory = hOtherInventory;
#line 1672
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory) && !fForce)
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hUnit->eType == UNIT_PLAYER && !PlayerIsBusy(hUnit) && ITEMSDataGetPage(hItem))
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hItem->dwMode != 0)
	{
		*pnResult = 0;
		return FALSE;
	}
#line 1709
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem->dwFlags0 &= ~2;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 1714
	D2ASSERT(hRemove);
#line 1715
	D2ASSERT(hItem == hRemove);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
	bPage = ITEMSDataGetPage(hItem);
	dwRecord = UnitGetInvRecordIndex(hUnit, bPage);
	fClearCursor = TRUE;
	fTrade = FALSE;
	if (hUnit->eType == UNIT_PLAYER)
	{
		switch (bPage)
		{
		case 1:
			fClearCursor = FALSE;
			break;
		case 2:
			fTrade = TRUE;
			break;
		}
	}
	else
		fClearCursor = FALSE;

#line 1742
	INVENTORYClearGridLocationSafe(hInventory, hUnit, hItem, UnitGetX(hItem), UnitGetY(hItem), dwRecord, 0, bPage, D2_THIS_FILE, __LINE__);
	ITEMSDataSetPreviousPage(hItem, bPage);
	ITEMSDataSetPage(hItem, 255);
	if (fClearCursor)
		INVENTORYSetCursorItem(hInventory, hItem);
	UnitSetMode(hItem, 4);
	if (nSend == 1)
	{
		if (fFlag20)
			ITEMSDataSetFlags(hItem, 32, 1);
		if (fTrade == TRUE)
			PlrTradeRemoveItem(ptGame, hUnit, hItem);
		ITEMSDataSetCmdFlags(hItem, 4, 1);
		if (ITEMSModeHasContents(hItem))
			ITEMSDataSetFlags(hItem, 1, 1);
#line 1761
		if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
			ITEMSDataSetFlags(hItem, 16384, 0);
		INVENTORYAddDeltaNode(hInventory, hItem);
		UnitSetChanged(hUnit, 1);
	}
	return TRUE;
}

void __fastcall ITEMSModeRemoveSetBonus(UNIT *hUnit, UNIT *hItem, BOOL fForce)
{
	void *ptList;
	GAME *ptGame;

	if (!fForce && ITEMSTestSetComplete(hUnit, hItem))
		return;
	ptList = (void *)StatsFindListByMask(hUnit, 4096);
	if (!ptList)
		return;
	ptGame = SUnitGetGame(hUnit);
	SkillsItemRemovePassiveMods(ptGame, hUnit, hUnit, 4);
	StatsUnitSetActiveStateBit(hUnit, 97, 0);
	StatsUnitUnlinkList(hUnit, ptList);
	StatsListFree(ptList);
}

static __inline BOOL ITEMSModeIsRefreshLoc(BYTE nLoc)
{
	DWORD i;

	for (i = 0; i < sgnRefreshCategories; i++)
	{
		if (sgadwRefreshCategories[i] == nLoc)
			return TRUE;
	}
	return FALSE;
}

static void __fastcall ITEMSModeApplyEffects(GAME *ptGame, UNIT *hItem, UNIT *hUnit, BOOL fForce)
{
	GAMEITEMSTXT *ptItemStats;
	void *ptGemMods;
	UNIT *hOther;
	BOOL fDyeMode;
	BOOL fApply;

	if (!hUnit)
		return;
#line 231
	if (ITEMSGetType(hItem) == ITEMTYPE_GEM)
	{
#line 233
		D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
		ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 235
		D2ASSERT(ptItemStats);
		ptGemMods = (void *)ItemTblsGetGem(ptItemStats->gemoffset);
#line 237
		D2ASSERT(ptGemMods);
		ITEMSModsApply(2, hItem, ptGemMods, ITEMSGemApplyType(hUnit), 0);
	}
	ITEMSModeAddItemSkill(hUnit, hItem);
	hOther = NULL;
	if (hUnit->eType == UNIT_PLAYER)
		hOther = (UNIT *)INVENTORYFindEquippedMatch(ITEMSModeGetItemInventory(hUnit));
	fDyeMode = TRUE;
	fApply = TRUE;
	if (UnitIsBarbarian(hUnit))
	{
		if (hItem != hOther && ITEMSIsA(hItem, 45))
			fDyeMode = FALSE;
#line 285
		if (ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE) && !fForce)
			fApply = FALSE;
	}
#line 291
	else if (ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE) && !fForce)
		fApply = FALSE;
	if (fApply)
	{
		StatsUnitApplyDye(hUnit, hItem, fDyeMode);
		SkillsItemApplyPassiveMods(ptGame, hUnit, hItem, 4, NULL, 0, FALSE);
	}
	UnitUpdateAnimRate(hUnit);
}

void __fastcall ITEMSModeCheckEquipment(GAME *ptGame, UNIT *hUnit, BOOL fRecheck, BOOL fSend)
{
	void *hInventory;
	UNIT *hItem;
	void *hSkill;
	int nLife;
	int nMana;
	int nStamina;
	int nMax;
	int nLeftSkill;
	int nRightSkill;
	int nAdded;
	BOOL fRefresh;
	int i;
	BOOL afRemoved[11];

	if (hUnit->eType != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	memset(afRemoved, 0, sizeof(afRemoved));
	nLife = StatsUnitGetValue(hUnit, 6);
	nMana = StatsUnitGetValue(hUnit, 8);
	nStamina = StatsGetCurrentStamina(hUnit);
	hSkill = (void *)UnitGetLeftSkill(hUnit);
	if (hSkill)
#line 1945
		nLeftSkill = SkillsGetNodeType(hSkill);
	else
		nLeftSkill = 0;
	hSkill = (void *)UnitGetRightSkill(hUnit);
	if (hSkill)
#line 1951
		nRightSkill = SkillsGetNodeType(hSkill);
	else
		nRightSkill = 0;
	for (i = 0; i < 11; i++)
	{
		hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, i);
#line 1962
		if (hItem && !ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
		{
			if (!ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
			{
				ITEMSDataSetFlags(hItem, 16384, 1);
				INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
				if (UnitGetAnimMode(hItem) == 1)
					ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
				if (ITEMSModeIsRefreshLoc((BYTE)i))
					afRemoved[i] = TRUE;
			}
		}
	}
	fRefresh = FALSE;
	do
	{
		nAdded = 0;
		for (i = 0; i < 11; i++)
		{
			hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, i);
#line 1988
			if (hItem && !ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
			{
#line 1990
				if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE) && ITEMSTestFitsInventorySpace(hItem, hUnit, fRecheck, 0, 0, 0))
				{
					ITEMSDataSetFlags(hItem, 16384, 0);
					INVENTORYOfferAddDelta(hUnit->ptInventory, hItem);
					if (UnitGetAnimMode(hItem) == 1)
						ITEMSModeApplyEffects(ptGame, hItem, hUnit, TRUE);
					nAdded++;
					if (ITEMSModeIsRefreshLoc((BYTE)i))
					{
						if (afRemoved[i])
							afRemoved[i] = FALSE;
						else
							fRefresh = TRUE;
					}
				}
			}
		}
	} while (nAdded);
	nMax = StatsUnitCalcMaxHp(hUnit);
	if (nLife >= nMax)
		nLife = nMax;
	nMax = StatsUnitCalcMaxMana(hUnit);
	if (nMana >= nMax)
		nMana = nMax;
	nMax = StatsUnitCalcMaxStamina(hUnit);
	if (nStamina >= nMax)
		nStamina = nMax;
	StatsUnitSetValue(hUnit, 6, nLife);
	StatsUnitSetValue(hUnit, 8, nMana);
	StatsUnitSetValue(hUnit, 10, nStamina);
	if (nLeftSkill)
	{
		hSkill = (void *)SkillsFindByKey(hUnit, nLeftSkill);
		if (hSkill && hSkill != (void *)UnitGetLeftSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsSetCurrent(hUnit, TRUE, nLeftSkill);
				break;
			}
		}
	}
	if (nRightSkill)
	{
		hSkill = (void *)SkillsFindByKey(hUnit, nRightSkill);
		if (hSkill && hSkill != (void *)UnitGetRightSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsSetCurrent(hUnit, FALSE, nRightSkill);
				break;
			}
		}
	}
	if (hUnit->eType != UNIT_PLAYER)
		return;
	UnitSetChanged(hUnit, 1);
	if (fSend)
		SCmdSendEquipmentChecked(SUnitGetClient(hUnit), hUnit, fRecheck);
	if (!fRefresh)
	{
		for (i = 0; i < 11; i++)
		{
			if (afRemoved[i] && ITEMSModeIsRefreshLoc((BYTE)i))
				fRefresh = TRUE;
		}
		if (!fRefresh)
			return;
	}
	{
		void *hItemInventory = hUnit->ptInventory;
		void *ptItemNode;
		DWORD j;

		for (ptItemNode = INVENTORYGetCategoryListHead(hItemInventory); ptItemNode; ptItemNode = (void *)INVENTORYNodeGetNext(ptItemNode))
		{
			hItem = (UNIT *)INVENTORYNodeGetKeyA(ptItemNode);
			if (!hItem)
				continue;
			for (j = 0; j < sgnRefreshCategories; j++)
			{
				if (sgadwRefreshCategories[j] == ITEMSGetCategory(hItem))
				{
					if (INVENTORYNodeGetCategory(ptItemNode) == 3 && !INVENTORYTestHasDeltaKey(hItemInventory, hItem->dwId))
					{
						ITEMSDataSetFlags(hItem, 262144, 1);
						ITEMSDataSetFlags(hItem, 1, 1);
						INVENTORYAddDeltaNode(hItemInventory, hItem);
						UnitSetChanged(hUnit, 1);
					}
					break;
				}
			}
		}
	}
}

static void __fastcall ITEMSModeCheckSkill(UNIT *hUnit, BOOL fLeft, void *hSkillCurr)
{
	int nSkill;
	void *hSkill;

#line 340
	D2ASSERT(hUnit);
#line 341
	D2ASSERT(hSkillCurr);
	if (fLeft)
		nSkill = UnitGetPlayerLeftSkill(hUnit);
	else
		nSkill = UnitGetPlayerRightSkill(hUnit);
	hSkill = (void *)SkillsFindByKey(hUnit, nSkill);
	if (hSkill && hSkill != hSkillCurr)
	{
		switch ((DWORD)SkillsTestUsable(hUnit, hSkill))
		{
		case 2:
		case 7:
			break;
		default:
			SkillsSetCurrent(hUnit, fLeft, nSkill);
			return;
		}
	}
	switch ((DWORD)SkillsTestUsable(hUnit, hSkillCurr))
	{
	case 2:
	case 7:
		SkillsSetCurrent(hUnit, fLeft, SKILL_ATTACK);
		break;
	}
}

static void __fastcall ITEMSModeUpdateWeaponSkills(UNIT *hUnit)
{
	void *hInventory;
	UNIT *hWeapon;
	UNIT *hOther;
	UNIT *hLeftHand;
	void *hSkillRight;
	void *hSkillLeft;
	BOOL fLeftSet;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
	hOther = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
	hLeftHand = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
	if (hWeapon == hOther)
		hOther = hLeftHand;
	if (!ITEMSIsA(hOther, 45))
		hOther = NULL;
	hSkillRight = (void *)UnitGetRightSkill(hUnit);
	hSkillLeft = (void *)UnitGetLeftSkill(hUnit);
	if (!hWeapon)
		return;
	fLeftSet = FALSE;
#line 382
	if (hOther && ITEMSGetType(hOther) == 38)
	{
#line 383
		if (SkillsGetNodeType(hSkillRight) != 4)
			if (SkillsGetNodeType(hSkillRight) != 140)
			{
				UnitSyncPlayerRightSkill(hUnit);
				SkillsSetCurrent(hUnit, FALSE, SKILL_LEFT_HAND_THROW);
				hSkillRight = (void *)UnitGetRightSkill(hUnit);
			}
		fLeftSet = TRUE;
	}
	if (ITEMSGetType(hWeapon) == 38)
	{
#line 393
		if (SkillsGetNodeType(hSkillLeft) != 2)
		{
			UnitSyncPlayerLeftSkill(hUnit);
			SkillsSetCurrent(hUnit, TRUE, SKILL_THROW);
			UnitGetLeftSkill(hUnit);
		}
	}
	else
		ITEMSModeCheckSkill(hUnit, TRUE, hSkillLeft);
	if (!fLeftSet)
		ITEMSModeCheckSkill(hUnit, FALSE, hSkillRight);
}

static void __fastcall ITEMSModeApplySetBonus(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fEvent)
{
	void *ptList;
	void *ptSetMods;

	if (!ITEMSTestSetComplete(hUnit, hItem))
		return;
	if (!StatsFindListByState(hUnit, 97))
	{
		ptList = (void *)StatsAllocList(ptGame->pMemPool, 4096, 0, hUnit->eType, hUnit->dwId);
		if (ptList)
		{
			StatsSetListState(ptList, 97);
			StatsUnitLinkList(hUnit, ptList);
			StatsUnitSetActiveStateBit(hUnit, 97, 1);
			StatsListAddValue(ptList, 71, hItem->dwId);
			ptSetMods = (void *)ItemTblsGetSetItem(ITEMSDataGetUniqueOrSetRow(hItem));
#line 1795
			D2ASSERT(ptSetMods);
			ITEMSModsApplySetProperties(hUnit, hItem, ptSetMods);
			SkillsItemApplyPassiveMods(ptGame, hUnit, hUnit, 4, NULL, 0, FALSE);
		}
	}
	if (fEvent)
		SUnitSetEvent(hUnit, 10, hUnit);
}

BOOL __fastcall ITEMSModeEquipCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	int nPlace;
	void *hInventory;
	UNIT *hOther;

#line 2075
	D2ASSERT(ptGame);
#line 2076
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 2081
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	nPlace = INVENTORYTestBodyLocPlace(hUnit, bLoc, hItem, fNoFitTest);
	if (nPlace != 1 && nPlace != 2)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	hOther = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
	if (hOther)
		UnitSetPlayerWeaponId(hUnit, hOther);
	if (INVENTORYSetLocSlot(hInventory, hItem, bLoc))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			INVENTORYSetCursorItem(hInventory, 0);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, 1);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 8, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 2152
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hItem);
			UnitSetChanged(hUnit, 1);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeApplySetBonus(ptGame, hUnit, hItem, TRUE);
			ITEMSModeCheckEquipment(ptGame, hUnit, FALSE, FALSE);
			return TRUE;
		}
		*pnResult = 1;
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapHands(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	BYTE bOther;
	INVENTORY *hInventory;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hWeapon;
	DWORD dwLocIndex;
	BOOL fSetComplete;

#line 2192
	D2ASSERT(ptGame);
#line 2193
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 2198
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (bLoc != 5 && bLoc != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (bLoc == 5)
		bOther = 4;
	else
		bOther = 5;
	hInventory = hUnit->ptInventory;
	hOpposite = (UNIT *)INVENTORYGetLocSlot(hInventory, bOther);
	if (!hOpposite)
	{
		*pnResult = 1;
		return FALSE;
	}
	INVENTORYGetEquipField(hUnit, hInventory, (DWORD *)&hOpposite, bOther);
	if (!hOpposite)
	{
		*pnResult = 1;
		return FALSE;
	}
	dwLocIndex = bLoc;
	if (INVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, fNoFitTest) != 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hOpposite, hUnit, FALSE, TRUE);
	if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hOpposite, hUnit, FALSE);
		SUnitSetEvent(hUnit, 19, NULL);
		return FALSE;
	}
	hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
	if (hWeapon)
		UnitSetPlayerWeaponId(hUnit, hWeapon);
	fSetComplete = ITEMSTestSetComplete(hUnit, hOpposite);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hOpposite);
#line 2269
	D2ASSERT(hRemove);
#line 2270
	D2ASSERT(hOpposite == hRemove);
	INVENTORYClearLocSlot(hInventory, bOther);
	if (ITEMSGetType(hRemove) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, NULL);
	INVENTORYSetCursorItem(hInventory, hOpposite);
	hOpposite->dwFlags0 &= ~2;
	UnitSetMode(hOpposite, 4);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hOpposite, FALSE);
	if (INVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, 1);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetCmdFlags(hItem, 65536, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 2299
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeApplySetBonus(ptGame, hUnit, hItem, TRUE);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
	}
	UnitSetChanged(hUnit, 1);
	return TRUE;
}

void __fastcall ITEMSModeDropBeltOverflow(GAME *ptGame, UNIT *hUnit, UNIT *hBelt)
{
	void *hInventory;
	int i;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD dwFlags;
	GAMEROOM *hRoom;
	COLPOINT tTo;
	COLPOINT tFrom;
	BELTSTXT tBelt;

	hInventory = hUnit->ptInventory;
#line 2337
	D2ASSERT(hInventory);
	if (hBelt)
		BeltTblsGetBelt(UnitGetItemCodeValue(hBelt), &tBelt);
	else
		BeltTblsGetBelt(2, &tBelt);
	for (i = 0; i < 16; i++)
	{
		hItem = (UNIT *)INVENTORYGetBeltSlot(hInventory, i);
		if (i < tBelt.numboxes || !hItem)
			continue;
		dwFlags = 0;
		ITEMSSetOrClearFlags(&dwFlags, 32, 1);
		SCmdSendItemFromBelt(SUnitGetClient(hUnit), hUnit, hItem, dwFlags);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2354
		D2ASSERT(hRemove);
#line 2355
		D2ASSERT(hItem == hRemove);
		INVENTORYClearBeltSlot(hInventory, UnitGetX(hItem));
		UnitSetMode(hRemove, 4);
		ITEMSModeRemoveItemSkill(hUnit, hItem);
		ITEMSDataSetPage(hItem, 0);
		if (ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL))
			continue;
		UnitGetPosition(hUnit, &tFrom);
		hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
		if (!hRoom)
		{
#line 2371
			D2WARN("lost item, oh well");
			continue;
		}
		UnitInitPosition(hItem, hRoom, tTo.nX, tTo.nY);
		UnitSetCollision(hItem, hRoom, tTo.nX, tTo.nY);
		AddUnitToRoom(hItem, hRoom);
		hItem->dwFlags0 |= 4098;
		UnitSetMode(hItem, 3);
		ITEMSDataSetPage(hItem, 255);
		QuestsItemDropped(ptGame, hUnit, hItem);
	}
}

BOOL __fastcall ITEMSModeUnequipToCursor(GAME *ptGame, UNIT *hUnit, BYTE bLoc, BOOL fFlag20, int *pnResult)
{
	INVENTORY *hInventory;
	UNIT *hItem;
	UNIT *hRemove;
	int nPlace;
	BOOL fSetComplete;

#line 2396
	D2ASSERT(ptGame);
#line 2397
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 2402
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, bLoc);
	if (!hItem)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
#line 2428
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	nPlace = INVENTORYTestBodyLocPlace(hUnit, bLoc, 0, 0);
	if (nPlace != 3 && nPlace != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	INVENTORYGetEquipField(hUnit, hInventory, (DWORD *)&hItem, bLoc);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	fSetComplete = ITEMSTestSetComplete(hUnit, hItem);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2445
	D2ASSERT(hRemove);
#line 2446
	D2ASSERT(hItem == hRemove);
	INVENTORYClearLocSlot(hInventory, bLoc);
#line 2450
	if (ITEMSGetType(hRemove) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, NULL);
	if (fFlag20)
		ITEMSDataSetFlags(hItem, 32, 1);
	else
		INVENTORYSetCursorItem(hInventory, hItem);
	ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
	ITEMSModeRefreshItems(ptGame, hUnit, 0);
	hItem->dwFlags0 &= ~2;
	UnitSetMode(hItem, 4);
	ITEMSDataSetCmdFlags(hItem, 16, 1);
	if (ITEMSModeHasContents(hItem))
		ITEMSDataSetFlags(hItem, 1, 1);
#line 2469
	if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hItem, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hUnit, 1);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hItem, FALSE);
	ITEMSModeUpdateWeaponSkills(hUnit);
	ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapBodyItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, BOOL fNoFitTest, int *pnResult)
{
	UNIT *hItem;
	BYTE dwLocIndex;
	INVENTORY *hInventory;
	UNIT *hWeapon;
	UNIT *hBodyItem;
	UNIT *hRemove;
	BOOL fSetComplete;

#line 2494
	D2ASSERT(ptGame);
#line 2495
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 2500
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
	{
		*pnResult = 0;
		return FALSE;
	}
	dwLocIndex = bLoc;
	if (INVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, fNoFitTest) != 5)
	{
		*pnResult = 0;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
	if (hWeapon)
		UnitSetPlayerWeaponId(hUnit, hWeapon);
	hBodyItem = (UNIT *)INVENTORYGetLocSlot(hInventory, dwLocIndex);
	INVENTORYGetEquipField(hUnit, hInventory, (DWORD *)&hBodyItem, dwLocIndex);
	if (hBodyItem->dwMode != 1)
	{
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hBodyItem, hUnit, FALSE, TRUE);
	if (!fNoFitTest && !ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hBodyItem, hUnit, FALSE);
		SUnitSetEvent(hUnit, 19, NULL);
		return FALSE;
	}
#line 2554
	if (ITEMSGetType(hItem) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hUnit, hItem);
	fSetComplete = ITEMSTestSetComplete(hUnit, hBodyItem);
	INVENTORYOfferRemoveDelta(hInventory, hBodyItem);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBodyItem);
#line 2562
	D2ASSERT(hRemove);
#line 2563
	D2ASSERT(hBodyItem == hRemove);
	INVENTORYClearLocSlot(hInventory, dwLocIndex);
	INVENTORYSetCursorItem(hInventory, hBodyItem);
	hBodyItem->dwFlags0 &= ~2;
	UnitSetMode(hBodyItem, 4);
	ITEMSDataSetFlags(hBodyItem, 128, 1);
	ITEMSDataSetCmdFlags(hBodyItem, 32, 1);
	ITEMSDataSetFlags(hBodyItem, 1, 1);
	if (ITEMSDataTestFlagsDebug(hBodyItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hBodyItem, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hBodyItem);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hBodyItem, FALSE);
	if (INVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, 1);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetFlags(hItem, 64, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
			ITEMSDataSetCmdFlags(hItem, 32, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 2598
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeApplySetBonus(ptGame, hUnit, hItem, TRUE);
			UnitSetChanged(hUnit, 1);
			ITEMSModeCheckEquipment(ptGame, hUnit, FALSE, FALSE);
			return TRUE;
		}
		*pnResult = 1;
		return FALSE;
	}
	*pnResult = 1;
	return FALSE;
}

BOOL __fastcall ITEMSModeEquipTwoHands(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc, int *pnResult)
{
	UNIT *hItem;
	DWORD dwLocIndex;
	DWORD dwRecord;
	INVENTORY *hInventory;
	UNIT *hOpposite;
	DWORD dwOther;
	UNIT *hRemove;
	UNIT *hSelected;
	BOOL fSetComplete;

#line 2638
	D2ASSERT(ptGame);
#line 2639
	D2ASSERT(hUnit);
	*pnResult = 0;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
		return FALSE;
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
		return FALSE;
	dwLocIndex = bLoc;
	if (INVENTORYTestBodyLocPlace(hUnit, dwLocIndex, hItem, 0) != 7)
		return FALSE;
	if (!ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
		return FALSE;
#line 2678
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	dwRecord = UnitGetInvRecordIndex(hUnit, 0);
	hInventory = hUnit->ptInventory;
	if (bLoc == 5)
	{
		hOpposite = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
		dwOther = 4;
	}
	else
	{
		hOpposite = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
		dwOther = 5;
	}
	if (!INVENTORYTestSlotFits(hInventory, hItem, dwOther, dwRecord))
	{
#line 2693
		PlrModeLogHack("ITEMSDoubleSwapBody failed INVENTORYTestDoubleItemSwap", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
#line 2697
	D2ASSERT(hOpposite);
	if (hOpposite->dwMode != 1)
	{
#line 2699
		PlrModeLogHack("ITEMSDoubleSwapBody Opposite item not on body", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
	fSetComplete = ITEMSTestSetComplete(hUnit, hOpposite);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hOpposite);
#line 2707
	D2ASSERT(hRemove);
#line 2708
	D2ASSERT(hOpposite == hRemove);
	INVENTORYClearLocSlot(hInventory, dwOther);
	ITEMSModeRemoveEffects(ptGame, hRemove, hUnit, FALSE, TRUE);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hOpposite, FALSE);
	if (INVENTORYPlaceItem(hInventory, hRemove, dwRecord, 0, 0))
	{
		if (INVENTORYAddItem(hInventory, hRemove, 1))
		{
			ITEMSDataSetPage(hRemove, 0);
			hRemove->dwFlags0 &= ~2;
			INVENTORYSetCursorItem(hInventory, 0);
			UnitSetMode(hRemove, 0);
			if (ITEMSModeHasContents(hRemove))
				ITEMSDataSetFlags(hRemove, 1, 1);
#line 2725
			if (ITEMSDataTestFlagsDebug(hRemove, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hRemove, 16384, 0);
			ITEMSDataSetCmdFlags(hRemove, 16384, 1);
			ITEMSDataSetFlags(hRemove, 1, 1);
			INVENTORYAddDeltaNode(hInventory, hRemove);
		}
		else
		{
#line 2732
			PlrModeLogHack("ITEMSDoubleSwapBody Could not add item to grid", D2_THIS_FILE, __LINE__);
			*pnResult = 1;
			return FALSE;
		}
	}
	hSelected = (UNIT *)INVENTORYGetLocSlot(hInventory, dwLocIndex);
#line 2740
	D2ASSERT(hSelected);
	if (hSelected->dwMode != 1)
	{
#line 2742
		PlrModeLogHack("ITEMSDoubleSwapBody Could not add selected item to body", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
	ITEMSModeRemoveEffects(ptGame, hSelected, hUnit, FALSE, TRUE);
	if (!ITEMSTestFitsInventorySpace(hItem, hUnit, 0, 0, 0, 0))
	{
		ITEMSModeApplyEffects(ptGame, hSelected, hUnit, FALSE);
		INVENTORYSetCursorItem(hInventory, hItem);
		UnitSetMode(hItem, 4);
		ITEMSDataSetCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM, 1);
		INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
		UnitSetChanged(hUnit, 1);
		SUnitSetEvent(hUnit, 19, NULL);
		UnitSetChanged(hUnit, 1);
		return FALSE;
	}
	fSetComplete = ITEMSTestSetComplete(hUnit, hSelected);
	INVENTORYOfferRemoveDelta(hInventory, hSelected);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hSelected);
#line 2763
	D2ASSERT(hRemove);
#line 2764
	D2ASSERT(hSelected == hRemove);
	INVENTORYClearLocSlot(hInventory, dwLocIndex);
	INVENTORYSetCursorItem(hInventory, hSelected);
	hSelected->dwFlags0 &= ~2;
	UnitSetMode(hSelected, 4);
	ITEMSDataSetCmdFlags(hSelected, 16, 1);
	ITEMSDataSetFlags(hSelected, 1, 1);
	if (ITEMSDataTestFlagsDebug(hSelected, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hSelected, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hSelected);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hUnit, hSelected, FALSE);
	if (INVENTORYSetLocSlot(hInventory, hItem, dwLocIndex))
	{
		if (INVENTORYAddItem(hInventory, hItem, 3))
		{
			ITEMSSetCategory(hItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, 1);
			ITEMSDataSetPage(hItem, 255);
			ITEMSDataSetFlags(hItem, 8, 1);
			ITEMSDataSetCmdFlags(hItem, 8, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
			if (ITEMSModeHasContents(hItem))
				ITEMSDataSetFlags(hItem, 1, 1);
#line 2797
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			ITEMSModeApplySetBonus(ptGame, hUnit, hItem, TRUE);
			UnitSetChanged(hUnit, 1);
			ITEMSModeCheckEquipment(ptGame, hUnit, FALSE, FALSE);
			return TRUE;
		}
#line 2817
		PlrModeLogHack("ITEMSDoubleSwapBody Failed INVENTORYAddItem", D2_THIS_FILE, __LINE__);
		*pnResult = 1;
		return FALSE;
	}
#line 2822
	PlrModeLogHack("ITEMSDoubleSwapBody Failed INVENTORYInsertBodyLocation", D2_THIS_FILE, __LINE__);
	*pnResult = 1;
	return FALSE;
}

static BYTE sgfCubeClassFound;
static int sgnCubeClass;

BOOL __fastcall ITEMSModeSwapGridItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwGridItemId, int nX, int nY, int *pnResult)
{
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hRemove;
	BYTE bPage;
	void *hInventory;

	DWORD dwX;
	DWORD dwY;

#line 3003
	D2ASSERT(ptGame);
#line 3004
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3009
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4)
		return FALSE;
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwGridItemId);
	if (!hGridItem || hGridItem->eType != UNIT_ITEM)
		return FALSE;
	bPage = ITEMSDataGetPage(hGridItem);
	if (bPage == 3)
	{
		if (!sgfCubeClassFound)
		{
			if (!ItemTblsFindItemByCode(544763746, &sgnCubeClass))
				return FALSE;
			sgfCubeClassFound = TRUE;
		}
		if (hItem->dwClassId == (DWORD)sgnCubeClass)
			return FALSE;
	}
	else if (bPage == 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hGridItem->dwMode != 0)
		return FALSE;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 3085
	D2ASSERT(hRemove);
#line 3086
	D2ASSERT(hGridItem == hRemove);

	INVENTORYClearGridLocationSafe(hInventory, hUnit, hGridItem, UnitGetX(hGridItem), UnitGetY(hGridItem), UnitGetInvRecordIndex(hUnit, bPage), 0, bPage, D2_THIS_FILE, __LINE__);
	ITEMSDataSetPage(hGridItem, 255);
	INVENTORYSetCursorItem(hInventory, hGridItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hGridItem, FALSE);
	ITEMSDataSetSwapPage(hGridItem, bPage);
	hGridItem->dwFlags0 &= ~2;
	UnitSetMode(hGridItem, 4);
	ITEMSDataSetCmdFlags(hGridItem, 262144, 1);
	if (ITEMSModeHasContents(hGridItem))
		ITEMSDataSetFlags(hGridItem, 1, 1);
#line 3104
	if (ITEMSDataTestFlagsDebug(hGridItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hGridItem, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hGridItem);
	if (INVENTORYPlaceItemAt(hInventory, hItem, nX, nY, UnitGetInvRecordIndex(hUnit, bPage), 0, bPage))
	{
		ITEMSDataSetSwapPage(hItem, 0);
		ITEMSDataSetPage(hItem, bPage);
		UnitSetX(hItem, nX);
		UnitSetY(hItem, nY);
		if (INVENTORYAddItem(hInventory, hItem, 1))
		{
			hItem->dwFlags0 &= ~2;
			if (hUnit->eType == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			UnitSetMode(hItem, 0);
			if (ITEMSModeHasContents(hItem))
				ITEMSDataSetFlags(hItem, 1, 1);
#line 3141
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			ITEMSDataSetCmdFlags(hItem, 262144, 1);
			INVENTORYAddDeltaNode(hInventory, hItem);
			if (bPage == 2)
				PlrTradeAddItem(ptGame, hUnit, hItem);
			UnitSetChanged(hUnit, 1);
			return TRUE;
		}
		*pnResult = 1;
		return FALSE;
	}
	*pnResult = 1;
	return FALSE;
}

void __fastcall ITEMSModeRemoveGridItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fSend)
{
	void *hInventory;
	UNIT *hRemove;
	BYTE bPage;
	DWORD dwRecord;
	DWORD dwX;
	DWORD dwY;

#line 3172
	D2ASSERT(ptGame);
#line 3173
	D2ASSERT(hUnit);
	hItem->dwFlags0 &= ~2;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 3179
	D2ASSERT(hRemove);
#line 3180
	D2ASSERT(hItem == hRemove);
	bPage = ITEMSDataGetPage(hItem);
	dwRecord = UnitGetInvRecordIndex(hUnit, bPage);

	INVENTORYClearGridLocationSafe(hInventory, hUnit, hItem, UnitGetX(hItem), UnitGetY(hItem), dwRecord, 0, bPage, D2_THIS_FILE, __LINE__);
	ITEMSDataSetPage(hItem, 255);
	if (fSend)
		SUnitMsgSendRemove(hItem, SUnitGetClient(hUnit));
	ITEMSFree(ptGame, hItem);
}

void __fastcall ITEMSModeUseUpBeltItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	CLIENT *ptClient;
	DWORD dwFlags;

	ptClient = SUnitGetClient(hUnit);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendItemFromBelt(ptClient, hUnit, hItem, dwFlags);
	ITEMSModeFreeBeltItem(ptGame, hUnit, hItem);
}

static int __fastcall ITEMSModeGetTomeSkill(UNIT *hItem)
{
	BOOKSTXT *pSuffix;
	int nSkill;

	nSkill = -1;
#line 3223
	if (ITEMSGetType(hItem) == 18)
	{
		pSuffix = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3225
		D2ASSERT(pSuffix);
		nSkill = pSuffix->skillbookoffset;
	}
#line 3227
	else if (ITEMSGetType(hItem) == 22)
	{
		pSuffix = (BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0));
#line 3229
		D2ASSERT(pSuffix);
		nSkill = pSuffix->skillscrolloffset;
	}
	return nSkill;
}

#define ITEMSModeIsEmptyTome(hItem) \
	(ITEMSGetType(hItem) == 18 && StatsUnitGetValue(hItem, STAT_QUANTITY) <= 0)

static __inline void ITEMSModeSendUseFailed(UNIT *hUnit, UNIT *hTarget)
{
	SCmdSendUnitTypeId(SUnitGetClient(hUnit), 124, (BYTE)hTarget->eType, hTarget->dwId);
}

#line 117
static void __fastcall ITEMSModeUseBookCharge(UNIT *hUnit, int nSkill)
{
	SKILL *hSkill;
	int nCount;
	SKILL *hRightSkill;
	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill);
	if (hSkill)
	{
	nCount = SkillsGetNodeCount(hSkill);
	nCount--;
	if (nCount <= 0)
	{
		hRightSkill = (SKILL *)UnitGetRightSkill(hUnit);
		if (hRightSkill == hSkill)
			SkillsSetCurrent(hUnit, FALSE, SKILL_ATTACK);
		nCount = 0;
	}
	SkillsSetNodeCount(hSkill, nCount);
	SCmdSendSkillState(SUnitGetClient(hUnit), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount); }
	else
#line 3254
		D2ASSERT(0);
}

BOOL __fastcall ITEMSModeUseItemOnItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwTargetId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hTarget;
	DWORD dwTargetMode;
	int nQuantity;
	int nSkill;
	CLIENT *ptClient;
	INVENTORY *hInventory;

#line 3265
	D2ASSERT(ptGame);
#line 3266
	D2ASSERT(hUnit);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	hTarget = SUnitFind(ptGame, UNIT_ITEM, dwTargetId);
	*pnResult = 0;
	if (!hTarget)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (!hItem || hItem == hTarget)
	{
#line 3279
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hTarget->eType != UNIT_ITEM)
		return FALSE;
	hInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	dwTargetMode = hTarget->dwMode;
	if (hItem->dwMode != 0 && hItem->dwMode != 1)
	{
		if (dwTargetMode == ITEM_MODE_INVBELT)
		{
#line 3316
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
			ITEMSModeUseUpBeltItem(ptGame, hUnit, hTarget);
		}
		else if (dwTargetMode == 0)
		{
#line 3319
			if (ITEMSGetType(hTarget) == 18)
			{
				nQuantity = (DWORD)StatsUnitGetValue(hTarget, STAT_QUANTITY) - 1;
#line 3321
				D2ASSERT(nQuantity >= 0);
				StatsUnitSetValue(hTarget, STAT_QUANTITY, nQuantity);
				SCmdSendItemStat(SUnitGetClient(hUnit), hTarget, 1, STAT_QUANTITY, nQuantity);
			}
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
		return FALSE;
	}
#line 3331
	if (ITEMSModeIsEmptyTome(hTarget))
	{
#line 3333
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		ITEMSModeSendUseFailed(hUnit, hTarget);
		return FALSE;
	}
	if (SkillsItemUseSpell(ptGame, hUnit, hTarget, hItem, 0, 0))
	{
		if (dwTargetMode == ITEM_MODE_INVBELT)
		{
			nSkill = ITEMSModeGetTomeSkill(hTarget);
			if (nSkill != -1)
			{
				ITEMSModeUseBookCharge(hUnit, nSkill);
				ITEMSModeUseUpBeltItem(ptGame, hUnit, hTarget);
			}
			else
				ITEMSModeSendUseFailed(hUnit, hTarget);
#line 3350
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		}
		else if (dwTargetMode == 0)
		{
			DWORD dwFlags;
			BOOL fUsedUp;

			fUsedUp = TRUE;
#line 3353
			if (ITEMSGetType(hTarget) == 18)
			{
				nSkill = ITEMSModeGetTomeSkill(hTarget);
				if (nSkill != -1 && StatsUnitGetValue(hTarget, STAT_QUANTITY) > 0)
				{
					StatsUnitAddValue(hTarget, STAT_QUANTITY, -1);
					nQuantity = StatsUnitGetValue(hTarget, STAT_QUANTITY);
					SCmdSendItemStat(SUnitGetClient(hUnit), hTarget, 1, STAT_QUANTITY, nQuantity);
					ITEMSModeUseBookCharge(hUnit, nSkill);
					fUsedUp = FALSE;
				}
			}
			else
			{
				nSkill = ITEMSModeGetTomeSkill(hTarget);
				if (nSkill != -1)
					ITEMSModeUseBookCharge(hUnit, nSkill);
			}
			if (fUsedUp)
			{
				ptClient = SUnitGetClient(hUnit);
				dwFlags = 0;
				ITEMSSetOrClearFlags(&dwFlags, 32, 1);
				SCmdSendItemFromGrid(ptClient, hUnit, hTarget, dwFlags);
				ITEMSModeRemoveGridItem(ptGame, hUnit, hTarget, FALSE);
			}
			else
				ITEMSModeSendUseFailed(hUnit, hTarget);
#line 3374
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		}
		else
		{
			*pnResult = 1;
			return FALSE;
		}
	}
	return TRUE;
}

static inline void ITEMSModeSpendSkillCharge(UNIT *hUnit, int nSkill)
{
	void *hSkill;
	int nCount;

	hSkill = (void *)SkillsFindByKey(hUnit, nSkill);
	if (!hSkill)
		return;
	nCount = SkillsGetNodeCount(hSkill) - 1;
	if (nCount <= 0)
	{
		if ((void *)UnitGetRightSkill(hUnit) == hSkill)
			SkillsSetCurrent(hUnit, FALSE, SKILL_ATTACK);
		nCount = 0;
	}
	SkillsSetNodeCount(hSkill, nCount);
	SCmdSendSkillState(SUnitGetClient(hUnit), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, (BYTE)nCount);
}

static __inline void ITEMSModeUseItemRemove(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	CLIENT *ptClient;
	DWORD dwFlags;

	ptClient = SUnitGetClient(hUnit);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
	ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
}

BOOL __fastcall ITEMSModeUseItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwX, DWORD dwY, int *pnResult)
{
	void *pInventory;
	UNIT *hItem;
	int nSkill;
	GAMEITEMSTXT *ptItemStats;
	void *ptQuest;

#line 3388
	D2ASSERT(ptGame);
#line 3389
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3394
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	pInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(pInventory))
		return FALSE;
	if (hItem->dwMode != 0 || !ITEMSGetTypeUseable(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
#line 3420
	if (ITEMSModeIsEmptyTome(hItem))
		return FALSE;
	if (PlrTradeIsTrading(ptGame, hUnit))
		return FALSE;
	if (SkillsItemUseSpell(ptGame, hUnit, hItem, hItem, dwX, dwY))
	{
#line 3431
		if (ITEMSGetType(hItem) == 18)
#line 3415
		{
			nSkill = ITEMSModeGetTomeSkill(hItem);
			if (nSkill != -1 && StatsUnitGetValue(hItem, STAT_QUANTITY) > 0)
			{
				StatsUnitAddValue(hItem, STAT_QUANTITY, -1);
				SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, STAT_QUANTITY, StatsUnitGetValue(hItem, STAT_QUANTITY));
				SCmdSendUnitTypeId(SUnitGetClient(hUnit), 124, (BYTE)hItem->eType, hItem->dwId);
				ITEMSModeUseBookCharge(hUnit, nSkill);
				return TRUE;
			}
		}
		else
		{
			nSkill = ITEMSModeGetTomeSkill(hItem);
			if (nSkill != -1)
				ITEMSModeSpendSkillCharge(hUnit, nSkill);
#line 3459
			ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		return TRUE;
	}
	ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	ptQuest = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (ptItemStats->code == 544437089)
	{
#line 3467
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		if (StepTestGridBit(ptQuest, 9, 5))
		{
			QuestRecordClearBit(ptQuest, 9, 5);
			StatsUnitAddValue(hUnit, 5, 1);
			QuestsSendFlag(hUnit, 8);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		else
			SUnitSetEvent(hUnit, 18, hUnit);
		return TRUE;
	}
	if (ptItemStats->code == 544897400)
	{
#line 3483
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		if (StepTestGridBit(ptQuest, 20, 5))
		{
			QuestRecordClearBit(ptQuest, 20, 5);
			StatsUnitAddValue(hUnit, 7, 5120);
			StatsUnitAddValue(hUnit, 6, 5120);
			QuestsSendFlag(hUnit, 18);
			ITEMSModeUseItemRemove(ptGame, hUnit, hItem);
		}
		else
			SUnitSetEvent(hUnit, 18, hUnit);
		return TRUE;
	}
	return FALSE;
}

extern BOOL ITEMSModeStackOnto(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget);
__inline BOOL ITEMSModeStackOnto(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget)
{
	void *hInventory;
	int nSrcValue;
	int nDstValue;
	int nMaxStack;
	int nQuantity;

	hInventory = hUnit->ptInventory;
	nSrcValue = StatsUnitGetValue(hItem, STAT_QUANTITY);
#line 3516
	D2ASSERT(nSrcValue >= 0);
	nDstValue = StatsUnitGetValue(hTarget, STAT_QUANTITY);
#line 3518
	D2ASSERT(nDstValue >= 0);
	nMaxStack = ITEMSGetTypeMaxStack(hTarget);
#line 3520
	D2ASSERT(nMaxStack >= 0);
	if (nDstValue + nSrcValue > nMaxStack)
	{
		StatsUnitSetValue(hTarget, STAT_QUANTITY, nMaxStack);
		SCmdSendItemStat(SUnitGetClient(hUnit), hTarget, 1, STAT_QUANTITY, nMaxStack);
		nQuantity = nDstValue - nMaxStack + nSrcValue;
#line 3529
		D2ASSERT(nQuantity >= 0);
		StatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
		SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, STAT_QUANTITY, nQuantity);
#line 3533
		if (ITEMSGetType(hItem) == 18)
			if (ITEMSGetType(hTarget) == 18)
				ITEMSModeAddBookCharges(hUnit, hTarget, ITEMSGetTypeMaxStack(hTarget) - nDstValue);
		return TRUE;
	}
	nQuantity = nDstValue + nSrcValue;
#line 3559
	D2ASSERT(nQuantity >= 0);
	StatsUnitSetValue(hTarget, STAT_QUANTITY, nQuantity);
	SCmdSendItemStat(SUnitGetClient(hUnit), hTarget, 1, STAT_QUANTITY, nQuantity);
#line 3563
	if (ITEMSGetType(hItem) == 18)
		if (ITEMSGetType(hTarget) == 18)
			ITEMSModeAddBookCharges(hUnit, hTarget, nSrcValue);
	INVENTORYSetCursorItem(hInventory, 0);
	SCmdSendCursorCleared(SUnitGetClient(hUnit), hUnit);
	ITEMSFree(ptGame, hItem);
	return FALSE;
}

BOOL __fastcall ITEMSModeStackCursorItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwTargetId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hTarget;

#line 3587
	D2ASSERT(ptGame);
#line 3588
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3593
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	if (dwItemId == dwTargetId)
	{
		*pnResult = 1;
		return FALSE;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	hTarget = SUnitFind(ptGame, UNIT_ITEM, dwTargetId);
	if (!hTarget)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hTarget->eType != UNIT_ITEM)
		return FALSE;
	if (ITEMSDataGetPage(hTarget) == 2)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (!ITEMSTestCanStack(hItem, hTarget))
		return FALSE;
	if (hItem->dwClassId == hTarget->dwClassId)
	{
		if (ITEMSTestCanStack(hItem, hTarget) && ITEMSModeStackOnto(ptGame, hUnit, hItem, hTarget))
			ITEMSDataSetFlags(hTarget, 8, 1);
		ITEMSDataSetCmdFlags(hTarget, 256, 1);
		INVENTORYAddDeltaNode(hUnit->ptInventory, hTarget);
		UnitSetChanged(hUnit, 1);
	}
	return TRUE;
}

BOOL __fastcall ITEMSModeNone(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwResult)
{
	return FALSE;
}

BOOL __fastcall ITEMSModePutInBelt(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwSlot, BOOL fAnywhere, int *pnResult)
{
	UNIT *hItem;
	void *hInventory;

#line 3731
	D2ASSERT(ptGame);
#line 3732
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3737
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 4)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (!ITEMSGetTypeBelt(hItem))
		goto fail;
	hInventory = hUnit->ptInventory;
	if (fAnywhere)
	{
		if (!INVENTORYAddBeltItem(hInventory, hItem))
			goto fail;
	}
	else
	{
		BYTE bInvWidth;
		BYTE bInvHeight;
#line 3770
		ITEMSGetTypeInvWidthHeight(hItem, &bInvWidth, &bInvHeight, D2_THIS_FILE, __LINE__);
		if (!INVENTORYPlaceBeltItem(hInventory, hItem, dwSlot))
			goto fail;
		ITEMSDataSetPage(hItem, 255);
	}
	if (INVENTORYAddItem(hInventory, hItem, 2))
	{
		INVENTORYSetCursorItem(hInventory, 0);
		if (hUnit->eType == UNIT_PLAYER)
			ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
		hItem->dwFlags0 &= ~2;
		ITEMSDataSetPage(hItem, 255);
		UnitSetMode(hItem, ITEM_MODE_INVBELT);
		ITEMSDataSetCmdFlags(hItem, 1024, 1);
		UnitSetChanged(hUnit, 1);
		INVENTORYAddDeltaNode(hInventory, hItem);
		return TRUE;
	}
	*pnResult = 1;
fail:
	return FALSE;
}

BOOL __fastcall ITEMSModeTakeFromBelt(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, int *pnResult)
{
	void *hInventory;
	UNIT *hItem;
	UNIT *hRemove;

#line 3804
	D2ASSERT(ptGame);
#line 3805
	D2ASSERT(hUnit);
	*pnResult = 0;
	hInventory = hUnit->ptInventory;
#line 3810
	D2ASSERT(hInventory);
	if (INVENTORYGetCursorItem(hInventory))
		return FALSE;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != ITEM_MODE_INVBELT)
	{
		*pnResult = 1;
		return FALSE;
	}
#line 3840
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 3843
	D2ASSERT(hRemove);
#line 3844
	D2ASSERT(hItem == hRemove);
	INVENTORYClearBeltSlot(hInventory, UnitGetX(hItem));
	INVENTORYSetCursorItem(hInventory, hItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hItem, FALSE);
	hItem->dwFlags0 &= ~2;
	UnitSetMode(hItem, 4);
	ITEMSDataSetCmdFlags(hItem, 2048, 1);
	UnitSetChanged(hUnit, 1);
	INVENTORYAddDeltaNode(hInventory, hItem);
	return TRUE;
}

BOOL __fastcall ITEMSModeSwapBeltItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwBeltItemId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hBeltItem;
	UNIT *hRemove;
	void *hInventory;

#line 3866
	D2ASSERT(ptGame);
#line 3867
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 3872
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->eType != UNIT_ITEM || hItem->dwMode != 4 || !ITEMSGetTypeBelt(hItem))
		return FALSE;
	hBeltItem = SUnitFind(ptGame, UNIT_ITEM, dwBeltItemId);
	if (!hBeltItem || hBeltItem->eType != UNIT_ITEM)
		return FALSE;
	if (hBeltItem->dwMode != ITEM_MODE_INVBELT)
	{
		*pnResult = 1;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
#line 3912
	D2ASSERT(hRemove);
#line 3913
	D2ASSERT(hBeltItem == hRemove);
	INVENTORYClearBeltSlot(hInventory, UnitGetX(hBeltItem));
	INVENTORYSetCursorItem(hInventory, hBeltItem);
	if (hUnit->eType == UNIT_PLAYER)
		ITEMSModeUpdateBookSkill(hUnit, hBeltItem, FALSE);
	hBeltItem->dwFlags0 &= ~2;
	UnitSetMode(hBeltItem, 4);
	ITEMSDataSetCmdFlags(hBeltItem, 4096, 1);
	INVENTORYAddDeltaNode(hInventory, hBeltItem);
	if (INVENTORYPlaceBeltItem(hInventory, hItem, UnitGetX(hBeltItem)))
	{
		UnitSetX(hItem, UnitGetX(hBeltItem));
		UnitSetY(hItem, 0);
		if (INVENTORYAddItem(hInventory, hItem, 2))
		{
			if (hUnit->eType == UNIT_PLAYER)
				ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
			hItem->dwFlags0 &= ~2;
			UnitSetMode(hItem, ITEM_MODE_INVBELT);
			ITEMSDataSetCmdFlags(hItem, 4096, 1);
			INVENTORYAddDeltaNode(hInventory, hItem);
			UnitSetChanged(hUnit, 1);
			return TRUE;
		}
#line 3940
		D2ASSERT(0);
	}
#line 3944
	D2ASSERT(0);
	return FALSE;
}

__inline void __fastcall ITEMSModeFreeBeltItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;
	UNIT *hRemove;

	hItem->dwFlags0 &= ~2;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 3961
	D2ASSERT(hRemove);
#line 3962
	D2ASSERT(hItem == hRemove);
	INVENTORYClearBeltSlot(hInventory, UnitGetX(hItem));
	ITEMSFree(ptGame, hItem);
}

void __fastcall ITEMSModeBeltShiftDown(GAME *ptGame, UNIT *hUnit, DWORD dwSlot)
{
	void *hInventory;
	DWORD dwRow;
	DWORD dwIndex;
	DWORD dwGap;
	DWORD dwToRow;
	UNIT *hItem;

	if (dwSlot >= 4)
		return;
	hInventory = hUnit->ptInventory;
	dwGap = 1;
	for (dwRow = 1, dwIndex = dwSlot + 4; dwRow < 4; dwRow++, dwIndex += 4)
	{
		hItem = (UNIT *)INVENTORYGetBeltSlot(hInventory, dwIndex);
		dwToRow = hItem ? dwRow - dwGap : 0;
		if (hItem)
		{
			if (!INVENTORYPlaceBeltItem(hInventory, hItem, dwSlot + dwToRow * 4))
			{
#line 3985
				D2ASSERT(0);
			}
			ITEMSDataSetFlags(hItem, 1024, 1);
			ITEMSDataSetFlags(hItem, 1, 1);
#line 3990
			if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hItem, 16384, 0);
			UnitSetChanged(hUnit, 1);
			INVENTORYAddDeltaNode(hInventory, hItem);
		}
		else
			dwGap++;
		INVENTORYClearBeltSlot(hInventory, dwIndex);
	}
}

BOOL __fastcall ITEMSModeUseBeltItem(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwX, DWORD dwY, int *pnResult)
{
	void *pInventory;
	UNIT *hItem;
	int nSkill;
	DWORD dwSlot;

#line 4011
	D2ASSERT(ptGame);
#line 4012
	D2ASSERT(hUnit);
	*pnResult = 0;
#line 4017
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	pInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(pInventory))
		return FALSE;
	if (hItem->dwMode != ITEM_MODE_INVBELT || !ITEMSGetTypeUseable(hItem))
	{
		*pnResult = 1;
		return FALSE;
	}
	if (PlrTradeIsTrading(ptGame, hUnit))
		return FALSE;
	if (!SkillsItemUseSpell(ptGame, hUnit, hItem, hItem, dwX, dwY))
		return FALSE;
	nSkill = ITEMSModeGetTomeSkill(hItem);
	if (nSkill != -1)
		ITEMSModeSpendSkillCharge(hUnit, nSkill);
#line 4066
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	dwSlot = UnitGetX(hItem);
	ITEMSModeUseUpBeltItem(ptGame, hUnit, hItem);
	ITEMSModeBeltShiftDown(ptGame, hUnit, dwSlot);
	return TRUE;
}

void __fastcall ITEMSModeMarkHandItem(UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;

	hInventory = hUnit->ptInventory;
#line 4083
	if (ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE) || !hInventory)
		return;
#line 4086
	D2ASSERT(!ITEMSDataTestCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM));
	ITEMSDataSetFlags(hItem, 16, 1);
	ITEMSDataSetFlags(hItem, 1, 1);
#line 4092
	if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
		ITEMSDataSetFlags(hItem, 16384, 0);
	INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hUnit, 1);
	SUnitSetEvent(hUnit, 6, hUnit);
}

BOOL __fastcall ITEMSModeFreeCursorItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *hInventory;
	CLIENT *ptClient;
	DWORD dwFlags;

	hInventory = hUnit->ptInventory;
	if (!hItem || (UNIT *)INVENTORYGetCursorItem(hInventory) != hItem)
		return FALSE;
	ptClient = SUnitGetClient(hUnit);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	SCmdSendCursorCleared(ptClient, hUnit);
	INVENTORYSetCursorItem(hInventory, 0);
	ITEMSFree(ptGame, hItem);
	return TRUE;
}

BOOL __fastcall ITEMSModeSocketGem(GAME *ptGame, UNIT *hUnit, DWORD dwGemId, DWORD dwItemId, int *pnResult, BOOL fSend, BOOL fClearCursor, BOOL fCheckMode)
{
	UNIT *hGem;
	UNIT *hItem;
	void *hInventory;

#line 4135
	D2ASSERT(ptGame);
	*pnResult = 0;
	if (hUnit)
#line 4141
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hGem = SUnitFind(ptGame, UNIT_ITEM, dwGemId);
	if (!hGem)
	{
		*pnResult = 1;
		return FALSE;
	}
	if (hGem->eType != UNIT_ITEM)
		return FALSE;
	if (hGem->dwMode == 4)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		if (!hItem)
		{
			*pnResult = 1;
			return FALSE;
		}
		if (hItem->eType != UNIT_ITEM)
			return FALSE;
		if (fCheckMode && hItem->dwMode != 0 && hItem->dwMode != 1)
			return FALSE;
		if (hGem->eType != UNIT_ITEM || hItem->eType != UNIT_ITEM)
			return FALSE;
		if (!ITEMSIsGem(hGem))
			return FALSE;
#line 4193
		if (!ITEMSDataTestFlagsDebug(hItem, 2048, __LINE__, D2_THIS_FILE))
			return FALSE;
		if (!ITEMSGetTypeHasInv(hItem))
			return FALSE;
		hInventory = hItem->ptInventory;
#line 4200
		D2ASSERT(hInventory);
		if (INVENTORYGetCategoryListCount(hInventory) >= ITEMSCurGemSockets(hItem))
			return FALSE;
		if (INVENTORYAddItem(hInventory, hGem, 1))
		{
			hGem->dwFlags0 &= ~2;
			if (fClearCursor && hUnit)
				INVENTORYSetCursorItem(hUnit->ptInventory, 0);
			ITEMSModeApplyEffects(ptGame, hGem, hItem, FALSE);
			StatsUnitRebuildExport(hItem);
			UnitSetMode(hGem, 6);
			if (fSend)
			{
				ITEMSDataSetFlags(hItem, 1, 1);
#line 4219
				if (ITEMSDataTestFlagsDebug(hItem, 16384, __LINE__, D2_THIS_FILE))
					ITEMSDataSetFlags(hItem, 16384, 0);
				if (hUnit)
				{
					UnitSetChanged(hUnit, 1);
					INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
				}
			}
			return TRUE;
		}
#line 4229
		D2ASSERT(0);
	}
	*pnResult = 1;
	return FALSE;
}

BOOL __fastcall ITEMSModeScrollToTome(GAME *ptGame, UNIT *hUnit, DWORD dwScrollId, DWORD dwTomeId, int *pnResult)
{
	UNIT *hScroll;
	UNIT *hTome;
	void *hInventory;
	void *hCursorInventory;
	DWORD dwTomeBook;
	int nCharges;
	CLIENT *ptClient;

	GAMEROOM *hRoom;

#line 4239
	D2ASSERT(ptGame);
#line 4240
	D2ASSERT(hUnit);
#line 4243
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	*pnResult = 0;
	hScroll = SUnitFind(ptGame, UNIT_ITEM, dwScrollId);
	if (!hScroll)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hScroll->eType != UNIT_ITEM)
		return FALSE;
#line 4263
	if ((hScroll->dwMode != 3 && hScroll->dwMode != 4) || ITEMSGetType(hScroll) != 22)
	{
		*pnResult = 0;
		return FALSE;
	}
	hTome = SUnitFind(ptGame, UNIT_ITEM, dwTomeId);
	if (!hTome)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hTome->eType != UNIT_ITEM)
		return FALSE;
#line 4282
	if (hTome->dwMode != 0 || ITEMSGetType(hTome) != 18)
	{
		*pnResult = 0;
		return FALSE;
	}
	hInventory = hUnit->ptInventory;
#line 4288
	D2ASSERT(hInventory);

	if (ITEMSDataGetMagicSuffixAt(hScroll, 0) == ITEMSDataGetMagicSuffixAt(hTome, 0))
	{
		nCharges = StatsUnitGetValue(hTome, STAT_QUANTITY);
		if (nCharges >= (int)ITEMSGetTypeMaxStack(hTome))
			return FALSE;
		hCursorInventory = hUnit->ptInventory;
		if ((UNIT *)INVENTORYGetCursorItem(hCursorInventory) == hScroll)
		{ DWORD dwFlags;
			ptClient = SUnitGetClient(hUnit);
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			SCmdSendCursorCleared(ptClient, hUnit);
			INVENTORYSetCursorItem(hCursorInventory, 0);
			ITEMSFree(ptGame, hScroll);
		}
		else
		{
			hRoom = (GAMEROOM *)UnitGetPathRoom(hScroll);
			if (hRoom)
			{
				DungeonRoomAddNode(hRoom, hScroll->eType, hScroll->dwId);
				UnitClearCollision(hScroll);
				UnitRoomRemoveUnit(hScroll);
			}
			hScroll->dwFlags0 &= ~2;
			ITEMSFree(ptGame, hScroll);
			INVENTORYSetCursorItem(hInventory, 0);
		}
		StatsUnitAddValue(hTome, STAT_QUANTITY, 1);

		SCmdSendItemStat(SUnitGetClient(hUnit), hTome, 1, STAT_QUANTITY, StatsUnitGetValue(hTome, STAT_QUANTITY));
		ITEMSModeAddBookCharges(hUnit, hTome, 1);
		return TRUE;
	}
#line 4311
	D2ASSERT(0);
	*pnResult = 0;
	return FALSE;
}

BOOL __fastcall ITEMSModePutInCube(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, DWORD dwCubeId, int *pnResult)
{
	UNIT *hItem;
	UNIT *hCube;
	BYTE bPage;

#line 4321
	D2ASSERT(ptGame);
#line 4322
	D2ASSERT(hUnit);
#line 4325
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	*pnResult = 0;
	hCube = SUnitFind(ptGame, UNIT_ITEM, dwCubeId);
	if (!hCube || hCube->dwMode != 0 || ITEMSGetTypeCode(hCube) != 544763746)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (PlrTradeIsTrading(ptGame, hUnit) && ITEMSDataGetPage(hCube))
	{
		ErrorManagerLog("pointless cube-trade cheat\n");
		*pnResult = 0;
		return FALSE;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hItem->eType != UNIT_ITEM)
		return FALSE;
	if (hItem->dwMode != 3 && hItem->dwMode != 4)
	{
		*pnResult = 0;
		return FALSE;
	}
	if (hCube->eType != UNIT_ITEM)
		return FALSE;
	bPage = ITEMSDataGetPage(hItem);
	ITEMSDataSetPage(hItem, 3);
	if (!ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL))
	{
		ITEMSDataSetPage(hItem, bPage);
		*pnResult = 0;
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall ITEMSModeEquipFromGrid(GAME *ptGame, UNIT *hUnit, DWORD dwItemId, BYTE bLoc)
{
	UNIT *hGridItem;
	UNIT *hRemove;
	void *hInventory;
	DWORD dwRecord;
	DWORD dwX;
	DWORD dwY;
	DWORD dwLocIndex;

#line 4403
	D2ASSERT(ptGame);
#line 4404
	D2ASSERT(hUnit);
#line 4407
	ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hGridItem || hGridItem->eType != UNIT_ITEM || hGridItem->dwMode != 0)
		return FALSE;
	if (!ITEMSTestFitsInventorySpace(hGridItem, hUnit, 0, 0, 0, 0))
		return FALSE;
	hInventory = hUnit->ptInventory;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 4431
	D2ASSERT(hRemove);
#line 4432
	D2ASSERT(hGridItem == hRemove);
	dwRecord = UnitGetInvRecordIndex(hUnit, 0);

	INVENTORYClearGridLocationSafe(hInventory, hUnit, hGridItem, UnitGetX(hGridItem), UnitGetY(hGridItem), dwRecord, 0, 0, D2_THIS_FILE, __LINE__);
	ITEMSDataSetPage(hGridItem, 255);
	dwLocIndex = bLoc;
	if (INVENTORYSetLocSlot(hInventory, hGridItem, dwLocIndex))
	{
		if (INVENTORYAddItem(hInventory, hGridItem, 3))
		{
			ITEMSSetCategory(hGridItem, bLoc);
			INVENTORYOfferAddDelta(hInventory, hGridItem);
			INVENTORYSetCursorItem(hInventory, 0);
			ITEMSModeApplyEffects(ptGame, hGridItem, hUnit, FALSE);
			ITEMSModeRefreshItems(ptGame, hUnit, 0);
			hGridItem->dwFlags0 &= ~2;
			UnitSetMode(hGridItem, 1);
			ITEMSDataSetPage(hGridItem, 255);
			ITEMSDataSetCmdFlags(hGridItem, 32768, 1);
			if (ITEMSModeHasContents(hGridItem))
				ITEMSDataSetFlags(hGridItem, 1, 1);
#line 4456
			if (ITEMSDataTestFlagsDebug(hGridItem, 16384, __LINE__, D2_THIS_FILE))
				ITEMSDataSetFlags(hGridItem, 16384, 0);
			INVENTORYAddDeltaNode(hInventory, hGridItem);
			ITEMSModeUpdateWeaponSkills(hUnit);
			UnitSetChanged(hUnit, 1);
			ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
			return TRUE;
		}
		INVENTORYClearLocSlot(hInventory, dwLocIndex);
#line 4466
		D2ASSERT(0);
	}
#line 4469
	D2ASSERT(0);
	return FALSE;
}

extern void __fastcall ITEMSModeEventExpireI(GAME *ptGame, UNIT *hUnit);
__inline void __fastcall ITEMSModeEventExpireI(GAME *ptGame, UNIT *hUnit)
{
	StatsUnitExpireLists(hUnit, ptGame->nFrame);
}

typedef void (__fastcall *PFNITEMEVENT)(GAME *ptGame, UNIT *hUnit);
static const PFNITEMEVENT scpfnEventFunctions[NUM_EVENTS] =
{
	NULL, NULL, NULL, NULL, (PFNITEMEVENT)A2Q2UnitKilled, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
	ITEMSModeEventExpire,
};

void __fastcall ITEMSModeRunEvent(GAME *ptGame, UNIT *hUnit, int eEventType)
{
#line 4512
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)scpfnEventFunctions[eEventType]), "scpfnEventFunctions[eEventType]");
	scpfnEventFunctions[eEventType](ptGame, hUnit);
}

BOOL __fastcall ITEMSModeUseKey(GAME *ptGame, UNIT *hUnit)
{
	void *ptNode;
	UNIT *hItem;
	BYTE bPage;
	int nQuantity;
	CLIENT *ptClient;
	DWORD dwFlags;

#line 4521
	D2ASSERT(ptGame);
#line 4522
	D2ASSERT(hUnit);
	{
#line 4525
		ITEMSModeClearMarkedItems(hUnit, D2_THIS_FILE, __LINE__);
		ptNode = INVENTORYGetCategoryListHead(ITEMSModeGetItemInventory(hUnit));
		if (ptNode) while (1)
		{
			hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
#line 4533
			if (ITEMSGetType(hItem) == 41)
#line 4530
			{
				bPage = ITEMSDataGetPage(hItem);
				if (!bPage || ITEMSDataGetPage(hItem) == 3)
				{
					if (StatsUnitGetValue(hItem, STAT_QUANTITY) - 1 > 0)
					{
						StatsUnitAddValue(hItem, STAT_QUANTITY, -1);
						nQuantity = StatsUnitGetValue(hItem, STAT_QUANTITY);
						SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, STAT_QUANTITY, nQuantity);
						return TRUE;
					}
					ptClient = SUnitGetClient(hUnit);
					dwFlags = 0;
					ITEMSSetOrClearFlags(&dwFlags, 32, 1);
					SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
					ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
					return TRUE;
				}
			}
			ptNode = (void *)INVENTORYNodeGetNext(ptNode);
			if (!ptNode)
				break;
		}
		return FALSE; }
}

struct ITEMMODEDIFFICULTY
{
 	BYTE		unobserved_00[8];
 	int			UberCodeOddsNormal;
 	int			UberCodeOddsGood;
 	BYTE		unobserved_10[32 - 16];
};

BOOL __fastcall ITEMSModeTransmogrify(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	GAMEITEMSTXT *ptOldItemStats;
	GAMEITEMSTXT *ptNewItemStats;
	int nNewClass;
	int i;
	ITEMCREATE tCreate;
	CLIENT *ptClient;
	UNIT *hNewItem;
	DWORD dwRange;
	DWORD dwRand;

#line 4559
	D2ASSERT(ptGame);
#line 4560
	D2ASSERT(hUnit);
#line 4561
	D2ASSERT(hItem);
#line 4562
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptOldItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 4568
	D2ASSERT(ptOldItemStats);
	if (ptOldItemStats->Transmogrify)
	{
		ptNewItemStats = (GAMEITEMSTXT *)ItemTblsFindItemByCode(ptOldItemStats->TMogType, &nNewClass);
#line 4573
		D2ASSERT(ptNewItemStats);
		if (hItem->dwMode == 0)
		{
			{
			int nClassId = nNewClass;
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.ptGame = ptGame;
			tCreate.nLevel = ITEMSGetLevelId(hItem);
			tCreate.wVersion = ptGame->wField50New;
			tCreate.dwMode = 4;
			tCreate.dwClassId = nClassId;
			tCreate.nX = UnitGetX(hItem);
			tCreate.nY = UnitGetY(hItem);
			tCreate.ptSeed = &hItem->tSeed;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = 2;
			tCreate.dwSeed = hItem->dwInitSeed;
			tCreate.dwItemSeed = ITEMSGetItemSeedValue(hItem);
			tCreate.dwFileIndex = 2;
			}
			{
			DWORD dwFlags;
			ptClient = SUnitGetClient(hUnit);
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
			}
			ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
			hNewItem = ITEMSCreateFromRecord(ptGame, &tCreate, 0);
#line 4579
			D2ASSERT(hNewItem);
			if (ptOldItemStats->TMogMin > 0 && ptOldItemStats->TMogMax > 0)
			{
				dwRange = ptOldItemStats->TMogMax - ptOldItemStats->TMogMin;
				if (dwRange)
					dwRand = SeedRand(&hUnit->tSeed, dwRange);
				else
					dwRand = 0;
				StatsUnitSetValue(hNewItem, STAT_QUANTITY, ptOldItemStats->TMogMin + dwRand);
			}
			else
				StatsUnitSetValue(hNewItem, STAT_QUANTITY, 0);
			ITEMSDataSetPage(hNewItem, 0);
			if (!ITEMSModePlaceCursorItem(ptGame, hUnit, hNewItem->dwId, tCreate.nX, tCreate.nY, FALSE, TRUE, NULL) && !ITEMSModePlaceCursorItem(ptGame, hUnit, hNewItem->dwId, 0, 0, TRUE, TRUE, NULL))
				ITEMSModeDropCursorItem(ptGame, hUnit, hNewItem->dwId);
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall ITEMSModeEquipFromGround(GAME *ptGame, UNIT *hUnit, UNIT *hItem, BOOL fNoFit)
{
	INVENTORY *hInventory;
	int nLoc;

	hInventory = hUnit->ptInventory;
	if (!(!ITEMSModeFindBodyLoc(hUnit, hItem, &nLoc, fNoFit)))
	{
		if (INVENTORYSetLocSlot(hInventory, hItem, nLoc))
		{
			if (INVENTORYAddItem(hInventory, hItem, 3))
			{
				ITEMSSetCategory(hItem, nLoc);
				INVENTORYOfferAddDelta(hInventory, hItem);
				INVENTORYSetCursorItem(hInventory, 0);
				ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
				ITEMSModeRefreshItems(ptGame, hUnit, 0);
				hItem->dwFlags0 &= ~2;
				UnitSetMode(hItem, 1);
				ITEMSDataSetCmdFlags(hItem, 512, 1);
				hItem->dwFlags0 &= ~33554432;
				INVENTORYAddDeltaNode(hInventory, hItem);
				UnitSetChanged(hUnit, 1);
				ITEMSDataSetPage(hItem, 255);
				ITEMSModeUpdateWeaponSkills(hUnit);
				ITEMSModeApplySetBonus(ptGame, hUnit, hItem, TRUE);
				return TRUE;
			}
			INVENTORYClearLocSlot(hInventory, nLoc);
#line 4647
			D2ASSERT(0);
		}
#line 4650
		D2ASSERT(0);
		return FALSE;
	}
	return FALSE;
}

BOOL __fastcall ITEMSTransferDeadBodyItemsToPlayer(GAME *ptGame, UNIT *hPlayer, UNIT *hDeadBody)
{
	void *hBodyInventory;
	void *hInventory;
	BOOL fAll;
	BOOL fGrid;
	BOOL fMoved;
	int nMoved;
	int nResult;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;
	UNIT *hRemove;
	GAMEROOM *hRoom;
	COLPOINT tFrom;
	COLPOINT tTo;

#line 4693
	D2ASSERT(ptGame);
#line 4694
	D2ASSERT(hDeadBody);
#line 4695
	D2ASSERT(hPlayer);
	hBodyInventory = hDeadBody->ptInventory;
	hInventory = hPlayer->ptInventory;
	fGrid = FALSE;
	nMoved = 0;
	fAll = TRUE;
	ptNode = INVENTORYGetCategoryListHead(hBodyInventory);
	while (ptNode)
	{
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ITEMSDataSetFlags(hItem, 1, 1);
		fMoved = TRUE;
		if (!ITEMSModeCanTakeQuestItem(ptGame, hPlayer, hItem))
		{
			UnitGetPosition(hPlayer, &tFrom);
			hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hPlayer), &tFrom, &tTo, 1);
			if (!hRoom)
			{
#line 4746
				D2WARN("lost item");
			}
			else
			{
				UnitInitPosition(hItem, hRoom, tTo.nX, tTo.nY);
				UnitSetCollision(hItem, hRoom, tTo.nX, tTo.nY);
				AddUnitToRoom(hItem, hRoom);
				hItem->dwFlags0 |= 2;
			}
			ITEMSDataSetPage(hItem, 255);
			hItem->dwFlags0 |= 4096;
			UnitSetMode(hItem, 3);
			QuestsItemDropped(ptGame, hPlayer, hItem);
		}
		else if (!ITEMSModeEquipFromGround(ptGame, hPlayer, hItem, FALSE) && !ITEMSModeStackOntoInventory(ptGame, hPlayer, hItem, &nResult))
		{
			if (ITEMSGetTypeBelt(hItem) && INVENTORYAddBeltItem(hInventory, hItem))
			{
				if (INVENTORYAddItem(hInventory, hItem, 2))
				{
					INVENTORYSetCursorItem(hInventory, 0);
					ITEMSModeAddItemSkill(hPlayer, hItem);
					hItem->dwFlags0 &= ~2;
					UnitSetMode(hItem, ITEM_MODE_INVBELT);
					hItem->dwFlags0 &= ~33554432;
					ITEMSDataSetCmdFlags(hItem, 8192, 1);
					ITEMSDataSetPage(hItem, 255);
					INVENTORYAddDeltaNode(hInventory, hItem);
					UnitSetChanged(hPlayer, 1);
				}
				else
				{
#line 4790
					D2FATAL("ITEMSTransferDeadBodyItemsToPlayer => INVENTORYAddItem() failed!");
				}
			}
			else if (fGrid)
			{
				if (!ITEMSModePlaceInGrid(ptGame, hPlayer, hItem, FALSE, 0))
				{
					fAll = FALSE;
					fMoved = FALSE;
				}
			}
			else
			{
				fAll = FALSE;
				fMoved = FALSE;
			}
		}
		if (fMoved)
		{
			hRemove = (UNIT *)INVENTORYRemoveItem(hBodyInventory, hItem);
#line 4820
			D2ASSERT(hRemove);
#line 4821
			D2ASSERT(hItem == hRemove);
			nMoved++;
		}
		else
			ITEMSDataSetFlags(hItem, 1, 0);
		ptNode = ptNext;
		if (!ptNode)
		{
			if (!nMoved)
			{
				if (fGrid)
					break;
				fGrid = TRUE;
			}
			nMoved = 0;
			fAll = TRUE;
			ptNode = INVENTORYGetCategoryListHead(hBodyInventory);
		}
	}
	return fAll;
}

void __fastcall ITEMSModeRefreshItems(GAME *ptGame, UNIT *hUnit, BOOL fSend)
{
	int nSkillRight;
	int nSkillLeft;
	void *hInventory;
	void *hSkill;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;

	nSkillRight = -1;
	nSkillLeft = -1;
	hInventory = hUnit->ptInventory;
	if (hUnit->eType == UNIT_PLAYER)
	{
		PlayerPetsLock(hUnit);
		hSkill = (void *)UnitGetLeftSkill(hUnit);
		if (hSkill)
#line 4860
			nSkillRight = SkillsGetNodeType(hSkill);
#line 4862
		hSkill = (void *)UnitGetRightSkill(hUnit);
		if (hSkill)
			nSkillLeft = SkillsGetNodeType(hSkill);
	}
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (INVENTORYNodeGetCategory(ptNode) == 3 && ITEMSTestEffectsActive(hItem))
		{
#line 4882
			D2ASSERT(hItem);
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, FALSE);
		}
	}
	ITEMSModeRemoveSetBonus(hUnit, NULL, TRUE);
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (INVENTORYNodeGetCategory(ptNode) == 3 && ITEMSTestEffectsActive(hItem))
		{
#line 4907
			D2ASSERT(hItem);
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, FALSE);
			ITEMSModeApplySetBonus(ptGame, hUnit, hItem, FALSE);
		}
	}
	StatsUnitClampToMax(hUnit);
	if (fSend)
		SCmdSendItemsRefreshed(SUnitGetClient(hUnit), hUnit);
	if (hUnit->eType == UNIT_PLAYER)
	{
		PlayerPetsUnlock(hUnit);
		if (nSkillRight != -1)
			SkillsSetCurrent(hUnit, TRUE, nSkillRight);
		if (nSkillLeft != -1)
			SkillsSetCurrent(hUnit, FALSE, nSkillLeft);
	}
}

BOOL __fastcall ITEMSModeHasContents(UNIT *hItem)
{
	void *hItemInventory;

	if (ITEMSGetTypeHasInv(hItem))
	{
		hItemInventory = hItem->ptInventory;
#line 4951
		D2ASSERT(hItemInventory);
		if ((DWORD)INVENTORYGetCategoryListCount(hItemInventory) > 0)
			return TRUE;
	}
	return FALSE;
}

BOOL __fastcall ITEMSModeCopySockets(GAME *ptGame, UNIT *hUnit, UNIT *hSource, UNIT *hDest, BOOL fSend)
{
	void *pInventory;
	void *ptNode;
	UNIT *hGem;
	UNIT *hNewItem;
	int nResult;
	ITEMCREATE tCreate;

	if (!ITEMSGetTypeHasInv(hSource))
		return TRUE;
	pInventory = hSource->ptInventory;
	for (ptNode = INVENTORYGetCategoryListHead(pInventory); ptNode; ptNode = (void *)INVENTORYNodeGetNext(ptNode))
	{
		hGem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ITEMSFillCreate(ptGame, &tCreate, hGem, 1);
		hNewItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		UnitSetMode(hNewItem, 4);
		UnitSetX(hNewItem, UnitGetX(hGem));
		UnitSetY(hNewItem, UnitGetY(hGem));
		if (!ITEMSModeSocketGem(ptGame, hUnit, hNewItem->dwId, hDest->dwId, &nResult, fSend, FALSE, TRUE))
			return FALSE;
	}
	return TRUE;
}

static __inline int ITEMSModeAtLeastOneI(int n)
{
	if (n < 1)
		return 1;
	else
		return n;
}

UNIT * __fastcall ITEMSModeFindTomeFor(GAME *ptGame, UNIT *hUnit, UNIT *hScroll, BOOL fTestOnly)
{
	void *ptNode;
	void *ptNext;
	UNIT *hTome;
	int i;
	int nCount;
	int nCharges;

#line 5016
	if (ITEMSGetType(hScroll) != 22)
		return NULL;
	for (ptNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		hTome = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
#line 5027
		if (ITEMSGetType(hTome) != 18 || ITEMSDataGetPage(hTome))
#line 4982
			continue;
		for (i = 0; i < 3; i++)
		{
			if (ITEMSDataGetMagicPrefixAt(hTome, i) != ITEMSDataGetMagicPrefixAt(hScroll, i))
				goto lNext;
			if (ITEMSDataGetMagicSuffixAt(hTome, i) != ITEMSDataGetMagicSuffixAt(hScroll, i))
				goto lNext;
		}
		nCount = ITEMSModeAtLeastOneI(StatsUnitGetValue(hScroll, STAT_QUANTITY));
		nCharges = StatsUnitGetValue(hTome, STAT_QUANTITY);
		if (nCharges + nCount > (int)ITEMSGetTypeMaxStack(hTome))
			continue;
		if (fTestOnly)
			return hTome;
		StatsUnitSetValue(hTome, STAT_QUANTITY, nCharges + nCount);
		SCmdSendItemStat(SUnitGetClient(hUnit), hTome, 1, STAT_QUANTITY, nCharges + nCount);
		ITEMSModeAddBookCharges(hUnit, hTome, nCount);
		return hTome;
lNext:
		;
	}
	return NULL;
}

void __fastcall ITEMSModeBreakItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;

	hInventory = hUnit->ptInventory;
	ITEMSDataSetFlags(hItem, 256, 1);
	INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
	if (UnitGetAnimMode(hItem) == 1)
		ITEMSModeRemoveEffects(ptGame, hItem, hUnit, TRUE, TRUE);
	ITEMSModeCheckEquipment(ptGame, hUnit, FALSE, FALSE);
	INVENTORYAddDeltaNode(hInventory, hItem);
	UnitSetChanged(hUnit, 1);
	StatsUnitSetValue(hItem, 72, 0);
	SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, 0);
	SUnitSetEvent(hUnit, 9, hUnit);
}

void __fastcall ITEMSModeRepairItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	void *hInventory;
	int nDurability;

	hInventory = NULL;
	if (hUnit)
		hInventory = hUnit->ptInventory;
	ITEMSDataSetFlags(hItem, 512, 1);
	ITEMSDataSetFlags(hItem, 256, 0);
	if (hInventory)
	{
		INVENTORYOfferAddDelta(hUnit->ptInventory, hItem);
		if (UnitGetAnimMode(hItem) == 1)
			ITEMSModeApplyEffects(ptGame, hItem, hUnit, TRUE);
		ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
		INVENTORYAddDeltaNode(hInventory, hItem);
		UnitSetChanged(hUnit, 1);
	}
	nDurability = StatsUnitCalcMaxDurability(hItem);
	if (nDurability > 0)
	{
		StatsUnitSetValue(hItem, 72, nDurability);
		if (hUnit)
			SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, 72, nDurability);
	}
	if (hUnit)
		ITEMSModeUpdateWeaponSkills(hUnit);
}

void __fastcall ITEMSModeResetBookSkills(GAME *ptGame, UNIT *hUnit)
{
	int nBooks;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;
	int nSkill;
	void *hSkill;
	void *hInventory;

	hInventory = hUnit->ptInventory;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory), nBooks = 0; ptNode; ptNode = ptNext)
	{
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (hItem->dwMode != 0)
			continue;
		nSkill = ITEMSModeGetBookSkill(hItem);
		if (nSkill != -1)
		{
			StatsUnitGetValue(hItem, STAT_QUANTITY);
			hSkill = (void *)SkillsFindByKey(hUnit, nSkill);
			if (hSkill)
				SkillsGetNodeCount(hSkill);
			SkillsSetNodeCount(hSkill, 0);
			SCmdSendSkillState(SUnitGetClient(hUnit), (BYTE)hUnit->eType, hUnit->dwId, (WORD)nSkill, 0);
		}
		if (!ITEMSDataGetPage(hItem))
			nBooks++;
	}
	if (!nBooks)
		return;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (hItem->dwMode != 0 || ITEMSDataGetPage(hItem))
			continue;
		ITEMSModeUpdateBookSkill(hUnit, hItem, TRUE);
		if (!--nBooks)
			return;
	}
}

BOOL __fastcall ITEMSModeSetHandItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
#line 5195
	D2ASSERT(hUnit);
#line 5196
	D2ASSERT(hItem);
	UnitSetMode(hItem, 4);
	ITEMSDataSetCmdFlags(hItem, ITEM_CMDFLAG_SETHANDITEM, 1);
	INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
	UnitSetChanged(hUnit, 1);
	return TRUE;
}

struct ITEMCODELIST
{
 	BYTE		bCount;
 	BYTE		unobserved_01[3];
 	DWORD		adwCode[1];
};

DWORD __fastcall ITEMSModeDrawCode(GAME *ptGame, ITEMCODELIST *ptList, UNIT *hUnit, BOOL fGood)
{
	DWORD dwIndex;
	DWORD dwCode;
	int nClass;
	GAMEITEMSTXT *ptItemStats;
	ITEMMODEDIFFICULTY *ptDifficulty;
	int nOdds;
	D2SEED *ptSeed;
	int nCount;

	ptSeed = &hUnit->tSeed;
	nCount = ptList->bCount;
	if (nCount)
		dwIndex = SeedRand(ptSeed, nCount);
	else
		dwIndex = 0;
	dwCode = ptList->adwCode[dwIndex];
	ptItemStats = (GAMEITEMSTXT *)ItemTblsFindItemByCode(dwCode, &nClass);
	if (!ptItemStats)
		return dwCode;
#line 5232
	D2ASSERTMSG(((ITEMSTXT *)ptItemStats)->wVersion <= ptGame->wField50New, "A treasure class contains items which don't match the game's item version");
	if (ptItemStats->ubercode == 538976304 || !ptItemStats->ubercode)
		return dwCode;
	ptDifficulty = (ITEMMODEDIFFICULTY *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (fGood)
		nOdds = ptDifficulty->UberCodeOddsGood;
	else
		nOdds = ptDifficulty->UberCodeOddsNormal;
	if ((int)SeedRand(ptSeed, 100) < nOdds)
		dwCode = ptItemStats->ubercode;
	return dwCode;
}

void __fastcall ITEMSModeUnequipAll(GAME *ptGame, UNIT *hUnit)
{
	void *hInventory;
	void *ptNode;
	void *ptNext;
	UNIT *hInvItem;
	UNIT *hRemove;
	BOOL fSetComplete;

	if (!hUnit)
		return;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		if (INVENTORYNodeGetCategory(ptNode) != 3)
			continue;
		hInvItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
#line 5272
		D2ASSERT(hInvItem);
		fSetComplete = ITEMSTestSetComplete(hUnit, hInvItem);
		INVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hInvItem);
#line 5278
		D2ASSERT(hRemove);
#line 5279
		D2ASSERT(hInvItem == hRemove);
		INVENTORYClearLocSlot(hInventory, INVENTORYFindSlotIndex(hInventory, hInvItem));
		ITEMSModeRemoveEffects(ptGame, hInvItem, hUnit, FALSE, TRUE);
		ITEMSModeRefreshItems(ptGame, hUnit, 0);
		if (fSetComplete)
			ITEMSModeRemoveSetBonus(hUnit, hInvItem, FALSE);
		ITEMSModeCheckEquipment(ptGame, hUnit, TRUE, FALSE);
	}
	INVENTORYSoftReset(hInventory);
}
