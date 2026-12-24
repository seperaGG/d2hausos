#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\PLAYER\\Player.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../OBJECTS/ObjMode.h"
#include "Player.h"
#include "PlayerPets.h"
#include "PlrIntro.h"
#include "PlrModes.h"
#include "PlrTrade.h"
#include "../UNIT/Party.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUNITNPC.h"
#include "UnitStat.h"

#define UNIT_PLAYER				0
#define UNIT_MONSTER			1
#define UNIT_OBJECT				2
#define UNIT_MISSILE			3
#define UNIT_ITEM				4
#define ITEMTYPE_GOLD			4

#define STAT_LEVEL				12
#define STAT_EXPERIENCE			13
#define STAT_GOLD				14
#define STAT_GOLDBANK			15
#define STAT_QUANTITY			70
#define STAT_DURABILITY			72
#define STAT_GOLDLOST			175
#define OBJECT_PORTAL			59
#define PLAYER_MAX_GOLD_DROP	2000000000
#define ITEMCODE_WAND			543452791
#define ITEMCODE_SHORTSTAFF		544502643
#define ITEMCODE_KATAR			544371819
#define ITEMCODE_BOX			544763746
#define PLAYER_NUM_ACTS			4
#define PLAYER_NUM_CLASSES		5
#define PLAYER_NUM_INITITEMS	10

void __fastcall ArenaUnitNew(GAME *ptGame, UNIT *hUnit);
PLRINTRO * __fastcall PlrIntroNew(GAME *ptGame);
void __fastcall A5Q5PlayerDied(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q5PortalClosed(GAME *ptGame, UNIT *hPortal);
void __fastcall ClientsSetExpLoss(CLIENT *ptClient, int nExpLoss);
UNIT *__fastcall AiGetOwner(UNIT *hUnit);

void __fastcall PlayerCountAliveEach(GAME *ptGame, UNIT *hPlayer, void *pArg);

static DWORD sgdwWandSeed = 0xFFFFFFFF, sgdwWandItemSeed = 0xFFFFFFFF;
static DWORD sgdwStaffSeed = 0xFFFFFFFF, sgdwStaffItemSeed = 0xFFFFFFFF;
static DWORD sgdwKatarSeed = 0xFFFFFFFF, sgdwKatarItemSeed = 0xFFFFFFFF;

void __fastcall PlayerInitUnit(GAME *ptGame, UNIT *hUnit  , DWORD dwUnitId)
{
	INVENTORY *hInventory;
	PLRINFO *ptPlrInfo;
	int i;

#line 70
	D2ASSERT(hUnit);
	hUnit->dwId = dwUnitId;
	hUnit->dwFlags0 |= 14;
	hInventory = (INVENTORY *)INVENTORYCreate(ptGame->pMemPool, dwUnitId, hUnit->eType, hUnit->dwClassId, 0);
#line 77
	D2ASSERT(hInventory);
	hUnit->ptInventory = (INVENTORY *)hInventory;
	hUnit->field_c8 = (void *)SkillsAllocNode(ptGame->pMemPool);
	SkillsRebuildCaches(hUnit);
	StatsUnitAllocStats(hUnit, 0);
	UnitCreatePlrInfo(hUnit);
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (ptPlrInfo)
	{
		for (i = 0; i < 3; i++)
			ptPlrInfo->ptIntro[i] = PlrIntroNew(ptGame);
		ptPlrInfo->dwBoughtItemId = 0;
	}
	SUnitSetClient(hUnit, 0);
	EventUnitInit(ptGame, hUnit);
	ArenaUnitNew(ptGame, hUnit);
	PlayerPetsNew(ptGame, hUnit);
	SUnitSetAlignment(hUnit, 0, TRUE);
}

void __fastcall PlayerFreeUnit(GAME *ptGame, UNIT *hPlayer)
{
	INVLISTNODE *ptNode;
	UNIT *hUnit;
	GAMEROOM *hRoom;
	PLRINFO *ptPlrInfo;
	HPTRACK *ptTrack;
	HPTRACK *ptNext;
	PLRINTRO **pptIntro;
	int i;

	PlayerPetsFree(ptGame, hPlayer);
	PartyRemovePlayer(ptGame, hPlayer);
	PlayerListFree(ptGame, hPlayer);
	SUnitDmgFreeHeld(ptGame, hPlayer);
	for (ptNode = (INVLISTNODE *)INVENTORYGetTrackedListHead(hPlayer->ptInventory); ptNode; ptNode = (INVLISTNODE *)INVENTORYNodeGetTrackedNext(ptNode))
	{
		hUnit = SUnitFind(ptGame, UNIT_PLAYER, (DWORD)(UNIT *)INVENTORYNodeGetTrackedKey(ptNode));
		if (hUnit)
		{
			hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
			if (hRoom)
				DungeonRoomAddNode(hRoom, hUnit->eType, hUnit->dwId);
			SUnitFree(ptGame, hUnit);
		}
	}
	SUnitFreeInventory(ptGame, hPlayer);
	INVENTORYDestroy(hPlayer->ptInventory);
	hPlayer->ptInventory = NULL;
	StatsUnitFreeStats(hPlayer);
	SkillsFreeList(hPlayer);
	ArenaUnitFree(ptGame, hPlayer);
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
	if (ptPlrInfo)
	{
		for (ptTrack = ptPlrInfo->ptHpTrack; ptTrack; ptTrack = ptNext)
		{
			ptNext = ptTrack->ptNext;
#line 42
			D2FREEPOOL(ptGame->pMemPool, ptTrack);
		}
		ptPlrInfo->ptHpTrack = NULL;
		pptIntro = ptPlrInfo->ptIntro;
		for (i = 3; i; i--, pptIntro++)
		{
			PlrIntroFree(ptGame, *pptIntro);
			*pptIntro = NULL;
		}
	}
	UnitFreePlrInfo(ptGame->pMemPool, hPlayer);
	if (UNIT5(hPlayer)->ptChatNode)
		ChatNodeFree(ptGame->pMemPool, UNIT5(hPlayer)->ptChatNode);
	EventUnitFree(ptGame, hPlayer);
}

void __fastcall PlayerFreeAll(GAME *ptGame)
{
	UNIT *hUnit;
	UNIT *hNext;
	int i;

	for (i = 0; i < 128; i++)
	{
		for (hUnit = ptGame->pUnitList[UNIT_PLAYER][i]; hUnit; )
		{
			hNext = hUnit;
			hUnit = SUnitGetNextInList(hNext);
			SUnitFree(ptGame, hNext);
		}
	}
}

void __fastcall PlayerStartMode(GAME *ptGame, UNIT *hUnit, DWORD dwX, DWORD dwY)
{
	PlrModeStartXY(ptGame, hUnit, NULL, 1, (int)dwX, (int)dwY, TRUE);
	EventAdd(ptGame, hUnit, 3, ptGame->nFrame + 1);
	EventAdd(ptGame, hUnit, 11, ptGame->nFrame + 250);
}

static __inline BOOL __fastcall PlayerItemToInventory(UNIT *hItem, UNIT *hPlayer, GAME *ptGame, BOOL fAnywhere)
{
#line 184
	D2ASSERT(hItem);
#line 185
	D2ASSERT(hPlayer);
	ITEMSDataSetPage(hItem, 0);
	return ITEMSModePlaceCursorItem(ptGame, hPlayer, hItem->dwId, UnitGetX(hItem), UnitGetY(hItem), fAnywhere, TRUE, NULL) != 0;
}

static __inline BOOL __fastcall PlayerEquipNewItem(UNIT *hItem, UNIT *hPlayer, GAME *ptGame)
{
	int nResult;

#line 202
	D2ASSERT(hItem);
#line 203
	D2ASSERT(hPlayer);
	return ITEMSModeEquipCursorItem(ptGame, hPlayer, hItem->dwId, ITEMSGetCategory(hItem), TRUE, &nResult) != 0;
}

static __inline BOOL __fastcall PlayerStartItemHasTab(UNIT *hItem, int nWantedTab)
{
	int nTab;
	int nSkillLevel;
	int nSkill;
	int nStat108;
	int nStat109;

	nSkill = StatsGetTotalValue(hItem, 107);
	nStat108 = StatsGetTotalValue(hItem, 108);
	nStat109 = StatsGetTotalValue(hItem, 109);
	LoggingUnpackDword(nSkill, (DWORD *)&nTab, &nSkillLevel);
	return nTab == nWantedTab && nSkillLevel == 1 && !nStat108 && !nStat109;
}

static __inline BOOL __fastcall PlayerStartItemHasSkills(UNIT *hItem)
{
	int nSkill;
	int nStat108;
	int nStat109;

	nSkill = StatsGetTotalValue(hItem, 107);
	nStat108 = StatsGetTotalValue(hItem, 108);
	nStat109 = StatsGetTotalValue(hItem, 109);
	return nSkill || nStat108 || nStat109;
}

static inline BOOL PlayerItemToBelt(GAME *ptGame, UNIT *hPlayer  , UNIT *hItem  )
{
	int nResult;

#line 220
	D2ASSERT(hItem);
#line 221
	D2ASSERT(hPlayer);
	return ITEMSModePutInBelt(ptGame, hPlayer, hItem->dwId, UnitGetX(hItem), TRUE, &nResult);
}

#define PlayerItemFill(hItem) if (ITEMSIsA(hItem, 5)) StatsUnitSetValue(hItem, STAT_QUANTITY, 250); else StatsUnitSetValue(hItem, STAT_DURABILITY, StatsUnitCalcMaxDurability(hItem))

static __inline UNIT *PlayerCreateStartItem(GAME *ptGame, UNIT *hPlayer, DWORD dwCode, DWORD dwClass)
{
	UNIT *hNewItem;
	int nLevel;
	BOOL fValid;
	BOOL fNew;

	nLevel = ITEMSGetUnitLevel(hPlayer, LEVEL_ID_NONE);
	if (hPlayer->dwClassId == 2 && dwCode == ITEMCODE_WAND)
	{
		fValid = FALSE;
		fNew = FALSE;
		while (!fValid && (sgdwWandSeed != 0xFFFFFFFF || sgdwWandItemSeed != 0xFFFFFFFF))
		{
			hNewItem = ITEMSCreate(hPlayer, dwClass, ptGame, 4, 2, 1, 1, nLevel, TRUE, sgdwWandSeed, sgdwWandItemSeed);
			if (PlayerStartItemHasTab(hNewItem, 70))
				fValid = TRUE;
			else
			{
				sgdwWandSeed = 0xFFFFFFFF;
				sgdwWandItemSeed = 0xFFFFFFFF;
			}
		}
		if (!fValid)
		{
			fNew = TRUE;
			while (!fValid)
			{
				hNewItem = ITEMSCreate(hPlayer, dwClass, ptGame, 4, 2, 1, 1, nLevel, FALSE, 0, 0);
				if (PlayerStartItemHasTab(hNewItem, 70))
					fValid = TRUE;
				else
					ITEMSFree(ptGame, hNewItem);
			}
		}
		if (fNew)
		{
			sgdwWandSeed = hNewItem->dwInitSeed;
			sgdwWandItemSeed = ITEMSGetItemSeedValue(hNewItem);
		}
	}
	else if (hPlayer->dwClassId == 1 && dwCode == ITEMCODE_SHORTSTAFF)
	{
		fValid = FALSE;
		fNew = FALSE;
		while (!fValid && (sgdwStaffSeed != 0xFFFFFFFF || sgdwStaffItemSeed != 0xFFFFFFFF))
		{
			hNewItem = ITEMSCreate(hPlayer, dwClass, ptGame, 4, 2, 1, 1, nLevel, TRUE, sgdwStaffSeed, sgdwStaffItemSeed);
			if (PlayerStartItemHasTab(hNewItem, 36))
				fValid = TRUE;
			else
			{
				sgdwStaffSeed = 0xFFFFFFFF;
				sgdwStaffItemSeed = 0xFFFFFFFF;
			}
		}
		if (!fValid)
		{
			fNew = TRUE;
			while (!fValid)
			{
				hNewItem = ITEMSCreate(hPlayer, dwClass, ptGame, 4, 2, 1, 1, nLevel, FALSE, 0, 0);
				if (PlayerStartItemHasTab(hNewItem, 36))
					fValid = TRUE;
				else
					ITEMSFree(ptGame, hNewItem);
			}
		}
		if (fNew)
		{
			sgdwStaffSeed = hNewItem->dwInitSeed;
			sgdwStaffItemSeed = ITEMSGetItemSeedValue(hNewItem);
		}
	}
	else if (hPlayer->dwClassId == 6 && dwCode == ITEMCODE_KATAR)
	{
		fValid = FALSE;
		fNew = FALSE;
		while (!fValid && (sgdwKatarSeed != 0xFFFFFFFF || sgdwKatarItemSeed != 0xFFFFFFFF))
		{
			hNewItem = ITEMSCreate(hPlayer, dwClass, ptGame, 4, 2, 1, 1, nLevel, TRUE, sgdwKatarSeed, sgdwKatarItemSeed);
			if (!PlayerStartItemHasSkills(hNewItem))
				fValid = TRUE;
			else
			{
				sgdwKatarSeed = 0xFFFFFFFF;
				sgdwKatarItemSeed = 0xFFFFFFFF;
			}
		}
		if (!fValid)
		{
			fNew = TRUE;
			while (!fValid)
			{
				hNewItem = ITEMSCreate(hPlayer, dwClass, ptGame, 4, 2, 1, 1, nLevel, FALSE, 0, 0);
				if (!PlayerStartItemHasSkills(hNewItem))
					fValid = TRUE;
				else
					ITEMSFree(ptGame, hNewItem);
			}
		}
		if (fNew)
		{
			sgdwKatarSeed = hNewItem->dwInitSeed;
			sgdwKatarItemSeed = ITEMSGetItemSeedValue(hNewItem);
		}
	}
	else
	{
		hNewItem = ITEMSCreate(hPlayer, dwClass, ptGame, 4, 2, 1, 1, nLevel, FALSE, 0, 0);
		if (ITEMSGetTypeStackable(hNewItem))
			StatsUnitSetValue(hNewItem, STAT_QUANTITY, ITEMSGetTypeMaxStack(hNewItem));
	}
#line 374
	D2ASSERT(hNewItem);
	return hNewItem;
}

void __fastcall PlayerAddStartItem(GAME *ptGame, UNIT *hPlayer, INITITEM *ptInitItem  )
{
	UNIT *hItem;
	DWORD dwClass;
	int i;

#line 648
	D2ASSERT(ptInitItem);
	if (!ItemTblsFindItemByCode(ptInitItem->dwCode, (int *)&dwClass))
		return;
	for (i = 0; i < ptInitItem->bCount; i++)
	{
		hItem = PlayerCreateStartItem(ptGame, hPlayer, ptInitItem->dwCode, dwClass);
		ITEMSDataSetFlags(hItem, 131072, 1);
		ITEMSSetCategory(hItem, ptInitItem->bLoc);
		if (ITEMSGetTypeBelt(hItem))
		{
			if (!PlayerItemToBelt(ptGame, hPlayer, hItem) && !PlayerItemToInventory(hItem, hPlayer, ptGame, TRUE))
			{
#line 660
				D2ASSERT(0);
			}
		}
		else if (ptInitItem->bLoc)
		{
			if (!PlayerEquipNewItem(hItem, hPlayer, ptGame) && !PlayerItemToInventory(hItem, hPlayer, ptGame, TRUE))
			{
#line 666
				D2ASSERT(0);
			}
			PlayerItemFill(hItem);
		}
		else
		{
			PlayerItemToInventory(hItem, hPlayer, ptGame, TRUE);
			PlayerItemFill(hItem);
			if (ITEMSIsA(hItem, 5))
				StatsUnitSetValue(hItem, STAT_QUANTITY, 100);
		}
	}
}

void __fastcall PlayerAddStartItems(UNIT *hPlayer, GAME *ptGame, BYTE bType)
{
	CHARSTATSTXT *ptPlrStats;
	int i;

	ptPlrStats = (CHARSTATSTXT *)DataTblsGetCharStats(hPlayer->dwClassId);
#line 703
	D2ASSERT(ptPlrStats);
	for (i = 0; i < PLAYER_NUM_INITITEMS; i++)
		PlayerAddStartItem(ptGame, hPlayer, &ptPlrStats->atItems[i]);
}

void __fastcall PlayerSendItems(UNIT *hPlayer, CLIENT *ptClient)
{
	INVENTORY *hInventory;
	INVLISTNODE *ptNode;
	UNIT *hItem;

	hInventory = hPlayer->ptInventory;
#line 751
	D2ASSERT(hInventory);
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (INVENTORYNodeGetCategory(ptNode) == 3)
			SCmdSendItemEquip(ptClient, hPlayer, hItem, 0);
		else if (hPlayer == ClientGetPlayerUnit(ptClient, FALSE) && INVENTORYNodeGetCategory(ptNode) == 1)
			SCmdSendItemToGrid(ptClient, hPlayer, hItem, 0);
		else if (hPlayer == ClientGetPlayerUnit(ptClient, FALSE) && INVENTORYNodeGetCategory(ptNode) == 2)
			SCmdSendItemToBelt(ptClient, hPlayer, hItem, 0);
	}
}

BOOL __fastcall PlayerIsBusy(UNIT *hUnit)
{
	INVENTORY *pInventory;
	DWORD dwType;
	DWORD dwUnitId;

	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId))
		return TRUE;
	pInventory = hUnit->ptInventory;
	if (INVENTORYGetCursorItem(pInventory))
		return TRUE;
	return ((PLRINFO *)UnitGetPlrInfo(hUnit))->bBusy;
}

void __fastcall PlayerClearBusy(UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;

	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
#line 802
	D2ASSERT(ptPlayerInfo->bBusy != FALSE);
	ptPlayerInfo->bBusy = FALSE;
}

void __fastcall PlayerInteractEnd(GAME *ptGame, UNIT *hUnit)
{
	ITEMSTXT *ptItemsTxt;
	UNIT *hTarget;
	DWORD dwType;
	DWORD dwUnitId;

	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId))
	{
		hTarget = SUnitFind(ptGame, dwType, dwUnitId);
		if (hTarget)
		{
			switch (dwType)
			{
			case UNIT_MONSTER:
				SUnitNpcLeave(ptGame, hUnit, hTarget);
				break;
			case UNIT_OBJECT:
				ObjectModeReleasePlayer(ptGame, hUnit, hTarget);
				break;
			case UNIT_PLAYER:
				PlrTradeInteractEnd(ptGame, hUnit);
				break;
			case UNIT_ITEM:
				ptItemsTxt = (ITEMSTXT *)ItemTblsGetItemStats(hTarget->dwClassId);
				if (ptItemsTxt->code == ITEMCODE_BOX)
					PlrTradeEndInteract(ptGame, hUnit);
				break;
			}
		}
	}
	A5Q5PlayerDied(ptGame, hUnit);
}

void __fastcall PlayerInteractStart(GAME *ptGame, UNIT *hUnit)
{
	ITEMSTXT *ptItemsTxt;
	UNIT *hTarget;
	DWORD dwType;
	DWORD dwUnitId;

	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId))
	{
		hTarget = SUnitFind(ptGame, dwType, dwUnitId);
		if (hTarget)
		{
			switch (dwType)
			{
			case UNIT_MONSTER:
				SUnitNpcLeave(ptGame, hUnit, hTarget);
				SCmdSendInteractionStop(SUnitGetClient(hUnit), 98, 1, hTarget->dwId, 0);
				return;
			case UNIT_OBJECT:
				ObjectModeReleasePlayer(ptGame, hUnit, hTarget);
				SCmdSendInteractionStop(SUnitGetClient(hUnit), 98, 2, hTarget->dwId, 0);
				return;
			case UNIT_PLAYER:
				PlrTradeCommand(ptGame, hUnit, 6, 0);
				return;
			case UNIT_ITEM:
				ptItemsTxt = (ITEMSTXT *)ItemTblsGetItemStats(hTarget->dwClassId);
				if (ptItemsTxt->code != ITEMCODE_BOX)
					return;
				PlrTradeEndInteract(ptGame, hUnit);
				SCmdSendInteractionStop(SUnitGetClient(hUnit), 98, 4, hTarget->dwId, 0);
				return;
			}
		}
	}
	SCmdSendInteractionStop(SUnitGetClient(hUnit), 98, 6, 0, 0);
}

void __fastcall PlayerPlaceDeadBody(GAME *ptGame, GAMEROOM *hRoom  , DWORD dwUnitId, COLPOINT *ptCoord)
{
	UNIT *hDeadBody;
	PATH *ptPath;
	int nItem;

#line 890
	D2ASSERT(hRoom);
	CollisnFindSpawnPointStep(hRoom, ptCoord, 2, 39961, 4);
	hDeadBody = SUnitFind(ptGame, UNIT_PLAYER, dwUnitId);
	ptPath = hDeadBody->ptPath;
#line 897
	D2ASSERT(hDeadBody);
	StepPlaceUnit(ptPath, hDeadBody, hRoom, ptCoord->nX, ptCoord->nY);
	hDeadBody->dwFlags0 |= 2;
	UnitSetMode(hDeadBody, 17);
	StatsUnitSetActiveStateBit(hDeadBody, 7, 1);
	hDeadBody->dwFlags0 |= 16;
	EventRemoveByType(ptGame, hDeadBody, 3);
	EventRemoveByType(ptGame, hDeadBody, 4);
	EventRemoveByType(ptGame, hDeadBody, 6);
	nItem = INVENTORYGetOwnerId(hDeadBody->ptInventory);
	if (nItem != -1)
		SCmdSendAllCorpse(ptGame, nItem, dwUnitId, 1);
}

void __fastcall PlayerSetPortalId(UNIT *hPlayer  , DWORD dwPortalId)
{
	PLRINFO *ptPlayerInfo;

#line 919
	D2ASSERT(hPlayer);
	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 922
	D2ASSERT(ptPlayerInfo);
	ptPlayerInfo->dwPortalId = dwPortalId;
}

DWORD __fastcall PlayerGetPortalId(UNIT *hPlayer  )
{
	PLRINFO *ptPlayerInfo;

#line 932
	D2ASSERT(hPlayer);
	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 935
	D2ASSERT(ptPlayerInfo);
	return ptPlayerInfo->dwPortalId;
}

void __fastcall PlayerRemovePortal(GAME *ptGame, UNIT *hPlayer  )
{
	PLRINFO *ptPlayerInfo;
	UNIT *hPortal;
	UNIT *hOther;
	GAMEROOM *hRoom;

#line 945
	D2ASSERT(hPlayer);
	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 948
	D2ASSERT(ptPlayerInfo);
	hPortal = SUnitFind(ptGame, UNIT_OBJECT, ptPlayerInfo->dwPortalId);
	if (!hPortal || hPortal->dwClassId != OBJECT_PORTAL)
		return;
	A5Q5PortalClosed(ptGame, hPortal);
	hOther = SUnitGetPortalTarget(ptGame, hPortal);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hPortal);
	if (hRoom)
		DungeonRoomAddNode(hRoom, UNIT_OBJECT, hPortal->dwId);
	SUnitFree(ptGame, hPortal);
	DungeonRoomSetHold(hRoom, 1);
	if (!hOther)
		return;
	A5Q5PortalClosed(ptGame, hOther);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hOther);
	if (hRoom)
		DungeonRoomAddNode(hRoom, UNIT_OBJECT, hOther->dwId);
	SUnitFree(ptGame, hOther);
	DungeonRoomSetHold(hRoom, 1);
}

BOOL __fastcall PlayerDropGold(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitId, int nAmount)
{
	COLPOINT tCoord;
	UNIT *hGold;
	DWORD dwPile;

	if (SUnitFind(ptGame, UNIT_PLAYER, dwUnitId) != hPlayer)
		return FALSE;
	if (nAmount > StatsUnitGetValue(hPlayer, STAT_GOLD))
		return FALSE;
	if (nAmount < 0)
		return FALSE;
	if (nAmount > (int)UnitCalcGoldLimit(hPlayer))
		return FALSE;
	if ((DWORD)nAmount <= 0)
		return TRUE;
	UnitGetPosition(hPlayer, (GAMECOORD *)&tCoord);
	dwPile = nAmount;
	if (dwPile > PLAYER_MAX_GOLD_DROP)
		dwPile = PLAYER_MAX_GOLD_DROP;
	hGold = ITEMSDropOtherItem(ptGame, (GAMEROOM *)UnitGetPathRoom(hPlayer), &tCoord, 4, TRUE, hPlayer);
	if (!hGold)
		return TRUE;
	UnitStatSet(hGold, STAT_GOLD, dwPile);
	if (hPlayer && hPlayer->eType == UNIT_PLAYER)
		UnitSetLinkedUnit(hGold, (DWORD *)hPlayer);
	UnitStatSet(hPlayer, STAT_GOLD, StatsUnitGetValue(hPlayer, STAT_GOLD) - nAmount);
	return TRUE;
}

int __fastcall PlayerInteract(GAME *ptGame, UNIT *hPlayer, DWORD dwArg)
{
	UNIT *hTarget;
	DWORD dwType;
	DWORD dwUnitId;

	if (SUnitGetInteract(hPlayer, &dwType, &dwUnitId))
	{
		hTarget = SUnitFind(ptGame, dwType, dwUnitId);
		if (!hTarget)
		{
			SUnitResetInteract(hPlayer);
			return 0;
		}
		switch (dwType)
		{
		case UNIT_PLAYER:
			return PlrTradeCanAddItem(ptGame, hPlayer, (UNIT *)dwArg);
		case UNIT_MONSTER:
			return MonsterAIThreatTold(hTarget, hPlayer);
		}
	}
	else if (((PLRINFO *)UnitGetPlrInfo(hPlayer))->bBusy)
	{
		return 0;
	}
	return PlrTradeCanAddItem(ptGame, hPlayer, (UNIT *)dwArg);
}

BOOL __fastcall PlayerSetClientPair(GAME *ptGame, UNIT *hPlayer, int nIndex, DWORD dwSkillId, DWORD dwHand, DWORD dwUnitId)
{
	CLIENT *ptClient;

	ptClient = SUnitGetClient(hPlayer);
	if (!ptClient)
		return FALSE;
	ClientSetPair(ptClient, nIndex, dwSkillId, dwHand, dwUnitId);
	return TRUE;
}

static int sgnPlayersOverride;

int __fastcall PlayerCountAlive(GAME *ptGame)
{
	int nCount;

	nCount = 0;
	SUnitForEachPlayer(ptGame, PlayerCountAliveEach, &nCount);
	if (sgnPlayersOverride && ptGame->bGameType == 3)
		return sgnPlayersOverride;
	return nCount;
}

void __fastcall PlayerCountAliveEach(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	if (!SUnitIsDead(hPlayer))
		(*(int *)pArg)++;
}

static void PlayerLoseGold(GAME *ptGame, UNIT *hPlayer, UNIT *hKiller)
{
	int nLevel;
	int nGold;
	int nGoldBank;
	int nTotal;
	int nPercent;
	int nLoss;
	int nKept;
	int nRemain;
	BOOL fKilledByPlayer;

	nLevel = StatsUnitGetValue(hPlayer, STAT_LEVEL);
	nGold = StatsUnitGetValue(hPlayer, STAT_GOLD);
	nGoldBank = StatsUnitGetValue(hPlayer, STAT_GOLDBANK);
	nTotal = nGoldBank + nGold;
	if (nLevel < 20)
		nPercent = nLevel;
	else
		nPercent = 20;
	nKept = nLevel * 500;
	nLoss = nPercent * nTotal / 100;
	nRemain = nTotal - nLoss;
	if (hKiller && hKiller->eType == UNIT_PLAYER && hKiller != hPlayer)
		fKilledByPlayer = TRUE;
	else
		fKilledByPlayer = FALSE;
	if (ptGame->bGameType == 3)
	{
		if (nRemain < nKept)
		{
			nLoss = nTotal - nKept;
			if (nLoss < 0)
				nLoss = 0;
		}
		if (nLoss > nGold)
			nLoss = nGold;
	}
	if (fKilledByPlayer)
	{
		if (nLoss > nGold)
		{
			UnitStatSet(hPlayer, STAT_GOLDBANK, nGoldBank - nLoss + nGold);
			UnitStatSet(hPlayer, STAT_GOLD, nLoss);
		}
		PlayerDropGold(ptGame, hPlayer, hPlayer->dwId, nLoss);
	}
	else
	{
		if (nLoss <= nGold)
			PlayerDropGold(ptGame, hPlayer, hPlayer->dwId, nGold - nLoss);
		else if (ptGame->bGameType != 3)
			UnitStatSet(hPlayer, STAT_GOLDBANK, nGoldBank - nLoss + nGold);
		UnitStatSet(hPlayer, STAT_GOLD, 0);
	}
	UnitStatSet(hPlayer, STAT_GOLDLOST, nLoss);

}

static void PlayerLoseExperience(GAME *ptGame, UNIT *hPlayer)
{
	MONDIFFICULTYTXT *ptDifficulty;
	int nLevel;
	DWORD dwClass;
	DWORD dwLevelExp;
	DWORD dwSpan;
	DWORD dwExp;
	int nExpLoss;

	ptDifficulty = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	dwClass = hPlayer->dwClassId;
	nLevel = StatsUnitGetValue(hPlayer, STAT_LEVEL);
	if (nLevel <= 1)
		return;
	dwLevelExp = DataTblsGetExperience(dwClass, nLevel - 1);
	dwSpan = DataTblsGetExperience(dwClass, nLevel) - dwLevelExp;
	dwExp = StatsUnitGetValue(hPlayer, STAT_EXPERIENCE);
	nExpLoss = (DWORD)(ptDifficulty->DeathExpPenalty * dwSpan) / 100;
	if (!nExpLoss)
		return;
	dwExp -= nExpLoss;
	if (dwExp <= dwLevelExp)
	{
		nExpLoss += dwExp - dwLevelExp;
		if (nExpLoss < 0)
			nExpLoss = 0;
		dwExp = dwLevelExp + 1;
	}
	ClientsSetExpLoss(SUnitGetClient(hPlayer), nExpLoss);
	StatsUnitSetValue(hPlayer, STAT_EXPERIENCE, dwExp);
}

void __fastcall PlayerDeathPenalty(GAME *ptGame, UNIT *hPlayer, UNIT *hKiller)
{
	UNIT *hOwner;

	PlayerLoseGold(ptGame, hPlayer, hKiller);
	if (hKiller)
	{
		if (hKiller->eType == UNIT_PLAYER)
			return;
		hOwner = AiGetOwner(hKiller);
		if (hOwner && hOwner->eType == UNIT_PLAYER)
			return;
	}
	PlayerLoseExperience(ptGame, hPlayer);
}

struct PETTESTARG
{
	BOOL bFound;
	UNIT *hPlayer;
};
typedef struct PETTESTARG PETTESTARG;

void __fastcall PlayerPetsTestAnyPlayerEach(GAME *ptGame, UNIT *hUnit, void *pArg);

BOOL __fastcall PlayerPetsTestAnyPlayer(GAME *ptGame, UNIT *hPlayer)
{
	PETTESTARG tArg;

	if (!ptGame || !hPlayer || hPlayer->eType != UNIT_PLAYER)
		return FALSE;
	memset(&tArg, 0, sizeof(tArg));
	tArg.hPlayer = hPlayer;
	tArg.bFound = FALSE;
	SUnitForEachPlayer(ptGame, PlayerPetsTestAnyPlayerEach, &tArg);
	return tArg.bFound;
}

void __fastcall PlayerPetsTestAnyPlayerEach(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	PETTESTARG *ptArg = (PETTESTARG *)pArg;

	if (PlayerListTestFlag(ptArg->hPlayer, hUnit, 8))
		ptArg->bFound = TRUE;
}
