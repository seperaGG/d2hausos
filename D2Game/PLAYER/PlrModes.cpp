#include <windows.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\PLAYER\\PlrModes.cpp"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "Player.h"
#include "PlayerPets.h"
#define D2_PLRMODES_CPP
#include "PlrModes.h"
#include "PlrMsg.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a2q2.h"
#include "../UNIT/Party.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/SUNITNPC.h"
#include "../AI/AiGeneral.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillSor.h"
#include "UnitStat.h"

#define UNIT_PLAYER			0
#define ITEM_MODE_INVBODY	1
#define ITEM_MODE_HAND		4
#define ITEMTYPE_GOLD		4
#define UnitGetType(hUnit)	((hUnit)->eType)
#define UnitGetMode(hUnit)	((hUnit)->dwMode)
#define UnitGetId(hUnit)	((hUnit)->dwId)

BOOL __fastcall PlrCanBeInterrupted(UNIT *hUnit, BOOL bCheckSkill, BOOL bCheckChance);
void __fastcall ClientSetLifeManaUnit(CLIENT *ptClient, UNIT *hUnit);
void __fastcall ClientChangeFlags(CLIENT *ptClient, WORD wMask, BOOL bSet);
void __fastcall SCmdSendAllCorpse(GAME *ptGame, DWORD dwUnitId, DWORD dwBodyId, BYTE bAdd);
void __fastcall SCmdSendUnitModeAt(CLIENT *ptClient, BYTE bCmd, BYTE bTOU, DWORD dwUnitId, BYTE bMode, WORD wX, WORD wY, BYTE bHitClass, BYTE bLife);
void __fastcall SUnitDmgAddExpNoScale(GAME *ptGame, UNIT *hPlayer, int nExp);
void __fastcall ArenaUnitKilled(GAME *ptGame, UNIT *hKiller, UNIT *hUnit);
void __fastcall ClientsSetExpLoss(CLIENT *ptClient, int nExpLoss);
int __fastcall ClientsGetExpLoss(CLIENT *ptClient);
void __fastcall SUnitMsgSendQueued(UNIT *hUnit, CLIENT *ptClient);

typedef void (__fastcall *PFNGAMEUNIT)(GAME *ptGame, UNIT *hUnit);

struct PLRMODESTARTCHART
{
	PFNPLRMODESTARTXY	pfnStartXY;
	PFNPLRMODESTARTID	pfnStartID;
};
static const PLRMODESTARTCHART sgtStartChart[20] =
{
	{ NULL,                     PlrModeStartDeath },
	{ PlrModeStartNeutral,      NULL },
	{ PlrModeStartMoveTo,       PlrModeStartMoveToUnit },
	{ PlrModeStartMoveTo,       PlrModeStartMoveToUnit },
	{ PlrModeStartGetHit,        NULL },
	{ PlrModeStartNeutral,      NULL },
	{ PlrModeStartMoveTo,       PlrModeStartMoveToUnit },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartBlock,        NULL },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartDead,         NULL },
	{ PlrModeStartSkillXY,      PlrModeStartSkillID },
	{ PlrModeStartMoveTo,       PlrModeStartMoveToUnit },
};

static const PFNPLRMODEEVENT scpfnEventFunctions[14] =
{
	PlrModeEventUpdateMode,
	PlrModeEventEndMode,
	NULL,
	PlrModeEventRegenerate,
	NULL,
	SkillsActiveStates,
	PlrModeEventChatEnd,
	NULL,
	SkillsEventPeriodic,
	SkillsEventAura,
	NULL,
	PlrModeEventPeriodic,
	ITEMSModeEventExpire,   /* FIT: names ITEMSModeEventExpire, the right function is PlrModeEventExpire */
	PlrTradeUpdate,
};

static DWORD sgdwPlrModeWearModes[3] = { 7, 8, 11 };
static int sgnPlrModeWearModes = 3;
static PFNPLRMODEDO sgpfnDoMode[40] =
{
	PlrModeUpdateDead,      PlrModeUpdateDead,      PlrModeUpdateMove,      PlrModeUpdateMove,   /* FIT: names PlrModeUpdateDead, the right function is PlrModeUpdateNeutral */
	PlrModeUpdateAnim,      PlrModeUpdateDead,      PlrModeUpdateMove,      PlrModeUpdateSkill,   /* FIT: names PlrModeUpdateDead, the right function is PlrModeUpdateNeutral */
	PlrModeUpdateSkill,     PlrModeUpdateAnim,      PlrModeUpdateSkill,     PlrModeUpdateSkill,
	PlrModeUpdateSkill,    PlrModeUpdateSkill,     PlrModeUpdateSkill,     PlrModeUpdateSkill,
	PlrModeUpdateSkill,    PlrModeUpdateDead,      PlrModeUpdateSkill,     PlrModeUpdateMove,
	NULL,                               NULL,
	(PFNPLRMODEDO)PlrModeStartMoveToUnit,  (PFNPLRMODEDO)PlrModeStartMoveToUnit,
	NULL,                               NULL,
	(PFNPLRMODEDO)PlrModeStartMoveToUnit,  (PFNPLRMODEDO)PlrModeStartSkillID,
	(PFNPLRMODEDO)PlrModeStartSkillID,     NULL,
	(PFNPLRMODEDO)PlrModeStartSkillID,     (PFNPLRMODEDO)PlrModeStartSkillID,
	(PFNPLRMODEDO)PlrModeStartSkillID,     (PFNPLRMODEDO)PlrModeStartSkillID,
	(PFNPLRMODEDO)PlrModeStartSkillID,     (PFNPLRMODEDO)PlrModeStartSkillID,
	(PFNPLRMODEDO)PlrModeStartSkillID,     NULL,
	(PFNPLRMODEDO)PlrModeStartSkillID,     (PFNPLRMODEDO)PlrModeStartMoveToUnit,
};

BOOL __fastcall PlrCanBeInterrupted(UNIT *hUnit, BOOL bCheckSkill, BOOL bCheckChance)
{
	void *hSkill;
	SKILLSTXT *ptSkillsTxt;
	int nChance;

	if (StatsGetState(hUnit, 54))
		return FALSE;
	if (!hUnit->dwMode || hUnit->dwMode == 17)
		return FALSE;
	if (!bCheckSkill)
		return TRUE;
	if (bCheckChance)
	{
		hSkill = (void *)UnitGetSkillThirdCached(hUnit);
		if (!hSkill)
			return TRUE;
		ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(SkillsGetNodeType(hSkill));
		if (!ptSkillsTxt->Interrupt)
			return FALSE;
		if (StatsGetState(hUnit, 42))
		{
			STATLIST *hStateList = (STATLIST *)StatsFindListByState(hUnit, 42);
			nChance = StatsListGetValueA((void *)hStateList, 164);
			if ((int)SeedRand(&hUnit->tSeed, 100) < nChance)
				return FALSE;
		}
		return !StatsGetState(hUnit, 15);
	}
	return TRUE;
}

void __fastcall PlrModeStartNeutral(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hPlayer);
	if (hRoom)
	{
		if (DungeonRoomIsTown((DUNGEONROOM *)hRoom))
			nMode = 5;
		else
			nMode = 1;
	}
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitSetMode(ptGame, hPlayer, nMode);
	UnitSetSkillThirdCached(hPlayer, 0);
}

int __fastcall PlrModeUpdateDead(GAME *ptGame, UNIT *hPlayer)
{
	return 1;
}

void __fastcall PlrModeStartMoveToUnit(GAME *ptGame, UNIT *hPlayer, int nMode, UNIT *hTarget)
{
	PATH *ptPath;

#line 267
	D2ASSERT(ptGame);
	ptPath = hPlayer->ptPath;
	if (nMode == 19 && UnitGetMode(hPlayer) == 19)
		return;
	PathSetTarget(ptPath, hTarget);
	PlrModeStartMove(ptGame, hPlayer, nMode);
}

void __fastcall PlrModeStartMove(GAME *ptGame, UNIT *hPlayer, int nMode)
{
	PATH *ptPath;

#line 217
	D2ASSERT(ptGame);
	ptPath = hPlayer->ptPath;
	PathRestoreType(ptPath);
	switch (nMode)
	{
	case 3:
		if (StatsUnitGetValue(hPlayer, 10))
			break;
	case 2:
	case 6:
		if (DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hPlayer)))
			nMode = 6;
		else
			nMode = 2;
		break;
	case 19:
		PathSetType(ptPath, 8);
		PathSetSquareCountdown(ptPath, 5);
		break;
	}
	PathCompute(ptPath, hPlayer, 0);
	UnitSetSkillThirdCached(hPlayer, 0);
	if (!PathGetStepCount(ptPath))
	{
		PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
		return;
	}
	SUnitSetMode(ptGame, hPlayer, nMode);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitSetStandingEvent(ptGame, hPlayer);
}

void __fastcall PlrModeStartMoveTo(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
#line 281
	D2ASSERT(ptGame);
	PathSetTargetCoord(hPlayer->ptPath, nX, nY);
	PlrModeStartMove(ptGame, hPlayer, nMode);
}

int __fastcall PlrModeUpdateMove(GAME *ptGame, UNIT *hPlayer)
{
	void *pInventory;
	CHARSTATSTXT *ptCharStats;
	UNIT *hArmor;
	ITEMSTXT *ptItemsTxt;
	int nDrain;
	int nBonus;
	int nStep;
	int nSkill;
	SKILL *ptSkill;
	DWORD dwMode;
	DWORD dwTick;
	PLRINFO *ptInfo;
	BYTE bTrail;
	BYTE bPrev;
	int nPrevX;
	int nPrevY;
	int nX;
	int nY;

	SUnitUpdateTarget(ptGame, hPlayer);
	if (StatsGetState(hPlayer, 13))
		SkillsBlazeStep(ptGame, hPlayer);
	if (UnitGetMode(hPlayer) == 3)
	{
#line 304
		D2ASSERT(hPlayer);
		if (!DungeonRoomIsTown(UnitGetPathRoom(hPlayer)))
		{
			ptCharStats = (CHARSTATSTXT *)DataTblsGetCharStats(hPlayer->dwClassId);
			nDrain = ptCharStats->RunDrain * 2;
			pInventory = hPlayer->ptInventory;
			hArmor = (UNIT *)INVENTORYGetLocSlot(pInventory, 3);
			if (hArmor)
			{
				ptItemsTxt = (ITEMSTXT *)ItemTblsGetItemStats(hArmor->dwClassId);
				nDrain *= ptItemsTxt->speed / 10 + 1;
			}
			nBonus = (int)StatsGetTotalValue(hPlayer, 154);
			if (nBonus)
				nDrain += nBonus * nDrain / -100;
			if (nDrain < 1)
				nDrain = 1;
			StatsUnitAddValue(hPlayer, 10, -nDrain);
			if (StatsUnitGetValue(hPlayer, 10) < 0)
			{
				StatsUnitSetValue(hPlayer, 10, 0);
				PlrModeStartMove(ptGame, hPlayer, 2);
			}
		}
	}
	nStep = SUnitStepAnim(ptGame, hPlayer);
	dwTick = GetTickCount();
	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
	if (dwTick > ptInfo->dwTrailTick + 25)
	{
		bTrail = ptInfo->bTrail;
		if (!bTrail)
			bPrev = PLR_TRAIL_POINTS - 1;
		else
			bPrev = bTrail - 1;
		nX = UnitGetX(hPlayer);
		nY = UnitGetY(hPlayer);
		nPrevX = ptInfo->atTrail[bPrev].nX;
		nPrevY = ptInfo->atTrail[bPrev].nY;
		if (PathDistanceSquared(nX, nY, nPrevX, nPrevY) > 45)
		{
			ptInfo->atTrail[bTrail].nX = nX;
			ptInfo->atTrail[bTrail].nY = nY;
			ptInfo->dwTrailTick = dwTick;
			ptInfo->bTrail++;
			if (ptInfo->bTrail >= PLR_TRAIL_POINTS)
				ptInfo->bTrail = 0;
		}
	}
	if (nStep == 2)
	{
		if (hPlayer->dwKeptCmdPending)
		{
			nSkill = hPlayer->nKeptCmd;
			if (nSkill >= 0)
			{
				ptSkill = (SKILL *)SkillsFindByKey(hPlayer, nSkill, -1);
				if (ptSkill)
				{
					dwMode = SkillsGetNodeModeIfAny(hPlayer, ptSkill);
					PlrModeStartID(ptGame, hPlayer, ptSkill, (int)dwMode, hPlayer->dwKeptTargetType, hPlayer->dwKeptTargetId, FALSE);
				}
				else
					PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
				hPlayer->dwKeptCmdPending = 0;
			}
			else
			{
				PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
				PlrMsgInteract(hPlayer, hPlayer->dwKeptTargetType, hPlayer->dwKeptTargetId, nSkill == -2, ptGame);
				hPlayer->dwKeptCmdPending = 0;
			}
		}
		else
			PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
	}
	return nStep;
}

extern void PlrModeDropGold(GAME *ptGame, UNIT *hUnit, UNIT *hPlayer, int nGold);
__inline void PlrModeDropGold(GAME *ptGame, UNIT *hUnit, UNIT *hPlayer, int nGold)
{
	COLPOINT tCoord;
	UNIT *hGold;

	UnitGetPosition(hUnit, (GAMECOORD *)&tCoord);
	hGold = ITEMSDropOtherItem(ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), &tCoord, ITEMTYPE_GOLD, TRUE, hPlayer);
	if (hGold)
	{
#line 459
		D2ASSERT(ITEMSGetType(hGold) == ITEMTYPE_GOLD);
		UnitStatSet(hGold, 14, nGold);
		ITEMSDataSetOwnerId(hGold, hPlayer->dwId);
	}
}

static void __fastcall PlrModeRemoveBodyItem(GAME *ptGame, int nLoc, UNIT *hItem, UNIT *hPlayer)
{
	INVENTORY *hInventory;
	BOOL fSetComplete;
	UNIT *hRemove;

	hInventory = hPlayer->ptInventory;
	fSetComplete = ITEMSTestSetComplete(hPlayer, hItem);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 476
	D2ASSERT(hRemove);
#line 477
	D2ASSERT(hItem == hRemove);
	INVENTORYClearLocSlot(hInventory, nLoc);
	if (ITEMSGetType(hItem) == 19)
		ITEMSModeDropBeltOverflow(ptGame, hPlayer, NULL);
	hItem->dwFlags0 &= ~2;
	ITEMSModeRemoveEffects(ptGame, hItem, hPlayer, FALSE, TRUE);
	ITEMSDataSetFlags(hItem, 32, 1);
	ITEMSDataSetCmdFlags(hItem, 1, 1);
	ITEMSDataSetCmdFlags(hItem, 16, 1);
	INVENTORYAddDeltaNode(hInventory, hItem);
	if (fSetComplete)
		ITEMSModeRemoveSetBonus(hPlayer, hItem, FALSE);
	UnitSetChanged(hPlayer, 1);
}

UNIT * __fastcall PlrModeCreateCorpse(GAME *ptGame, UNIT *hPlayer, int nX, int nY, GAMEROOM *hRoom)
{
	void *hInventory;
	void *hBodyInventory;
	void *hCursorInventory;
	void *ptNode;
	void *ptNext;
	DWORD dwCorpseId;
	int nLoc;
	UNIT *hItem;
	UNIT *hCopy;
	UNIT *hDeadBody;
	GAMEROOM *hDropRoom;
	CLIENT *ptClient;
	int nGold;
	int nRecord;
	int nExp;
	int nType;

	hInventory = hPlayer->ptInventory;
	for (ptNode = INVENTORYGetTrackedListHead(hInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)INVENTORYNodeGetTrackedNext(ptNode);
		dwCorpseId = (DWORD)INVENTORYNodeGetTrackedKey(ptNode);
		if (!SUnitFind(ptGame, UNIT_PLAYER, dwCorpseId))
			INVENTORYRemoveTrackedNode(hInventory, dwCorpseId, 1);
	}
	hInventory = hPlayer->ptInventory;
	if ((DWORD)INVENTORYGetTrackedListCount(hInventory) > 0)
	{
		void *hDropInventory;
		int nDropLoc;

		hDropInventory = hPlayer->ptInventory;
		for (nDropLoc = -1; nDropLoc < 13; nDropLoc++)
		{
			COLPOINT tCoord;
			COLPOINT tSpawn;
			if (nDropLoc == -1)
				hItem = (UNIT *)INVENTORYGetCursorItem(hDropInventory);
			else
				hItem = (UNIT *)INVENTORYGetLocSlot(hDropInventory, nDropLoc);
			if (!hItem)
				continue;
			if (nDropLoc == -1)
			{
#line 540
				D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_HAND);
				hCursorInventory = hPlayer->ptInventory;
				ptClient = SUnitGetClient(hPlayer);
				SCmdSendCursorCleared(ptClient, hPlayer);
				INVENTORYSetCursorItem(hCursorInventory, 0);
				ITEMSDataSetCmdFlags(hItem, 1, 1);
				INVENTORYAddDeltaNode(hCursorInventory, hItem);
				UnitSetChanged(hPlayer, 1);
			}
			else
			{
#line 546
				D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_INVBODY);
				PlrModeRemoveBodyItem(ptGame, nDropLoc, hItem, hPlayer);
			}
			hCopy = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
			UnitGetPosition(hPlayer, &tCoord);
			hDropRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hPlayer), &tCoord, &tSpawn, 1);
			if (!hDropRoom)
			{
#line 561
				D2ASSERT(0);
			}
			UnitInitPosition(hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
			UnitSetCollision(hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
			AddUnitToRoom(hCopy, hDropRoom);
			hCopy->dwFlags0 |= 2;
			UnitSetMode(hCopy, 3);
			ITEMSDataSetFlags(hCopy, 8192, 1);
			hCopy->dwFlags0 |= 33554432;
			QuestsItemDropped(ptGame, hPlayer, hCopy);
		}
		nGold = StatsUnitGetValue(hPlayer, 14);
		UnitStatSet(hPlayer, 14, 0);
		PlayerDropGold(ptGame, hPlayer, hPlayer->dwId, nGold);
		return NULL;
	}

	hDeadBody = SUnitCreate(UNIT_PLAYER, (int)hPlayer->dwClassId, nX, nY, ptGame, hRoom, 1, 17, 0);
#line 621
	D2ASSERT(hDeadBody);
#line 622
	D2ASSERT(hRoom);
	ptClient = SUnitGetClient(hPlayer);
	hDeadBody->dwFlags0 &= ~4;
	SUnitSetClient(hDeadBody, ptClient);
	UnitSetPlayerName(hDeadBody, ClientGetName(ptClient));
	SUnitInitSeed(hDeadBody, (D2SEED *)&ptGame->ptAct[NUM_ACTS]);
	UnitSetMode(hDeadBody, 17);
	StatsUnitSetActiveStateBit(hDeadBody, 7, 1);
	hDeadBody->dwFlags |= 4096;
	hDeadBody->dwFlags0 |= 2;
	nExp = ClientsGetExpLoss(ptClient) / 2;
	ClientsSetExpLoss(ptClient, 0);
	StatsUnitSetValue(hDeadBody, 13, nExp);
	INVENTORYAppendTrackedNode(hInventory, hDeadBody->dwId, 0, 1);
	hBodyInventory = hDeadBody->ptInventory;
#line 643
	D2ASSERT(UnitGetId(hDeadBody) != UnitGetId(hPlayer));
	INVENTORYSetOwnerId(hBodyInventory, hPlayer->dwId);
	for (nLoc = -1; nLoc < 13; nLoc++)
	{
		COLPOINT tCoord;
		COLPOINT tSpawn;
		if (nLoc == -1)
			hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
		else
			hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, nLoc);
		if (!hItem)
			continue;
		if (nLoc == -1)
		{
#line 663
			D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_HAND);
			hCursorInventory = hPlayer->ptInventory;
			ptClient = SUnitGetClient(hPlayer);
			SCmdSendCursorCleared(ptClient, hPlayer);
			INVENTORYSetCursorItem(hCursorInventory, 0);
			ITEMSDataSetCmdFlags(hItem, 1, 1);
			INVENTORYAddDeltaNode(hCursorInventory, hItem);
			UnitSetChanged(hPlayer, 1);
		}
		else
		{
#line 670
			D2ASSERT(UnitGetMode(hItem) == ITEM_MODE_INVBODY);
			PlrModeRemoveBodyItem(ptGame, nLoc, hItem, hPlayer);
		}
		ITEMSDataSetPage(hItem, 0);
		hCopy = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
		if (nLoc == -1)
		{
			nRecord = UnitGetInvRecordIndex(hDeadBody, 0, ptGame->fExpansion);
			if (INVENTORYPlaceItem(hBodyInventory, hCopy, nRecord, 0, 0) && INVENTORYAddItem(hBodyInventory, hCopy, 1))
			{
				hCopy->dwFlags0 &= ~2;
				UnitSetMode(hCopy, 0);
				hCopy->dwFlags0 &= ~33554432;
				ITEMSDataSetCmdFlags(hCopy, 2, 1);
				INVENTORYAddDeltaNode(hBodyInventory, hCopy);
				UnitSetChanged(hDeadBody, 1);
				QuestsItemAcquired(ptGame, hDeadBody, hCopy);
				continue;
			}
		}
		else if (INVENTORYSetLocSlot(hBodyInventory, hCopy, nLoc))
		{
			nType = 3;
			if (nLoc == 11 || nLoc == 12)
				nType = 4;
			if (INVENTORYAddItem(hBodyInventory, hCopy, nType))
			{
				ITEMSSetCategory(hCopy, nLoc);
				hCopy->dwFlags0 &= ~2;
				UnitSetMode(hCopy, 1);
				ITEMSDataSetPage(hCopy, 255);
				ITEMSDataSetCmdFlags(hCopy, 8, 1);
				hCopy->dwFlags0 &= ~33554432;
				INVENTORYAddDeltaNode(hBodyInventory, hCopy);
				UnitSetChanged(hDeadBody, 1);
				QuestsItemAcquired(ptGame, hDeadBody, hCopy);
				continue;
			}
		}
		UnitGetPosition(hPlayer, &tCoord);
		hDropRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hPlayer), &tCoord, &tSpawn, 1);
		if (!hDropRoom)
		{
#line 757
			D2WARN("lost item");
		}
		else
		{
			UnitInitPosition(hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
			UnitSetCollision(hCopy, hDropRoom, tSpawn.nX, tSpawn.nY);
			AddUnitToRoom(hCopy, hDropRoom);
			hCopy->dwFlags0 |= 2;
		}
		hCopy->dwFlags0 |= 4096;
		UnitSetMode(hCopy, 3);
		QuestsItemDropped(ptGame, hPlayer, hCopy);
	}
	nGold = StatsUnitGetValue(hPlayer, 14);
	UnitStatSet(hPlayer, 14, 0);
	if (nGold > 0)
		PlrModeDropGold(ptGame, hDeadBody, hPlayer, nGold);
	SCmdSendAllCorpse(ptGame, hPlayer->dwId, hDeadBody->dwId, 1);
	return hDeadBody;
}

static BOOL __fastcall PlrModeCanPickupCorpse(GAME *ptGame, UNIT *hPlayer, UNIT *hDeadBody)
{
	INVENTORY *pInventory;
	DWORD dwOwnerId;
	UNIT *hOwner;

#line 787
	D2ASSERT(hPlayer);
#line 788
	D2ASSERT(hDeadBody);
#line 789
	D2ASSERT(UnitGetType(hPlayer) == UNIT_PLAYER);
	pInventory = hDeadBody->ptInventory;
	dwOwnerId = INVENTORYGetOwnerId(pInventory);
	if (hPlayer->dwId == dwOwnerId)
		return TRUE;
	hOwner = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
	if (hOwner)
		return PlayerListTestFlag(hOwner, hPlayer, 1);
	return FALSE;
}

void __fastcall PlrModePickupCorpse(GAME *ptGame, UNIT *hPlayer, UNIT *hDeadBody)
{
	INVENTORY *pInventory;
	DWORD dwOwnerId;
	int nExp;

	if (!StatsGetState(hDeadBody, 7))
		return;
	if (!PlrModeCanPickupCorpse(ptGame, hPlayer, hDeadBody))
		return;
	pInventory = hDeadBody->ptInventory;
	dwOwnerId = INVENTORYGetOwnerId(pInventory);
	if (hPlayer->dwId == dwOwnerId)
	{
		nExp = StatsUnitGetValue(hDeadBody, 13);
		if (nExp)
		{
			StatsUnitSetValue(hDeadBody, 13, 0);
			SUnitDmgAddExpNoScale(ptGame, hPlayer, nExp);
		}
	}
	if (ITEMSTransferDeadBodyItemsToPlayer(ptGame, hPlayer, hDeadBody))
	{
		INVENTORYRemoveTrackedNode(hPlayer->ptInventory, hDeadBody->dwId, 1);
		DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hDeadBody), hDeadBody->eType, hDeadBody->dwId);
		SCmdSendAllCorpse(ptGame, hPlayer->dwId, hDeadBody->dwId, 0);
		UnitClearCollision(hDeadBody);
		SUnitFree(ptGame, hDeadBody);
		SUnitSetEvent(hPlayer, 92, hPlayer);
		return;
	}
	SUnitSetEvent(hPlayer, 22, hPlayer);
}

void __fastcall PlrModeStartDeath(GAME *ptGame, UNIT *hPlayer, int nMode, UNIT *hTarget)
{

	UNIT *hOwner;

	if (hPlayer->dwClassId == 5)
	{
		if (StatsGetState(hPlayer, 139))
		{
			SkillsEndWolfForm(hPlayer);
			PlrModeStartXY(ptGame, hPlayer, NULL, 1, 0, 0, TRUE);
			return;
		}
		if (StatsGetState(hPlayer, 140))
		{
			SkillsEndBearForm(hPlayer);
			PlrModeStartXY(ptGame, hPlayer, NULL, 1, 0, 0, TRUE);
			return;
		}
	}
	PlayerDeathPenalty(ptGame, hPlayer, hTarget);
	SUnitSetMode(ptGame, hPlayer, 0);
	CLIENT *t31 = SUnitGetClient(hPlayer);
	ClientChangeFlags(t31, 8, TRUE);
	SUnitResetAnim(hPlayer);
	StatsUnitSetValue(hPlayer, 6, 0);
	StatsUnitFreeLists(hPlayer);
	StatsUnitCommitPendingFlags(hPlayer, 0);
	CLIENT *t22 = SUnitGetClient(hPlayer);
	ClientSetLifeManaUnit(t22, NULL);
	PathReplaceCollisionMask(hPlayer, 1);
	EventRemoveByType(ptGame, hPlayer, 8);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
	if (!StatsGetState(hPlayer, 7))
		hPlayer->dwFlags0 &= ~2;
	if (hPlayer && hTarget && hPlayer->eType == UNIT_PLAYER && hPlayer != hTarget) {
		if (hTarget->eType == UNIT_PLAYER)
			ITEMSDropEar(ptGame, hPlayer);
		else if (hTarget->eType == 1) {
			hOwner = AiGetOwner(hTarget);
			if (hOwner && hOwner->eType == UNIT_PLAYER && hOwner != hPlayer)
				ITEMSDropEar(ptGame, hPlayer);
		} }
	if (hTarget)
	{
		PlrMsgSendKilled(ptGame, hTarget, hPlayer);
		ArenaUnitKilled(ptGame, hTarget, hPlayer);
	}
	PlayerInteractEnd(ptGame, hPlayer);
}

static __inline void __fastcall PlrModeStartDead(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
	CLIENT *ptClient;
	GAMEROOM *hRoom;
	int nUnitY;

	PlrModeCreateCorpse(ptGame, hPlayer, (int)UnitGetX(hPlayer), (int)UnitGetY(hPlayer), (GAMEROOM *)UnitGetPathRoom(hPlayer));
	PlayerPetsClearAll(ptGame, hPlayer);
	ptClient = SUnitGetClient(hPlayer);
	ClientChangeFlags(ptClient, 8, TRUE);
	if (!ptEventCallbackTable || ClientTestFlags(ptClient, 4))
		PlrSaveCharacter(ptGame, hPlayer, ClientGetName(SUnitGetClient(hPlayer)), FALSE);
	SUnitSetMode(ptGame, hPlayer, 17);
	SUnitResetAnim(hPlayer);
	StatsUnitSetValue(hPlayer, 6, 0);
	StatsUnitFreeLists(hPlayer);
	StatsUnitCommitPendingFlags(hPlayer, 0);
	ptClient = SUnitGetClient(hPlayer);
	ClientSetLifeManaUnit(ptClient, NULL);
	PathReplaceCollisionMask(hPlayer, 1);
	EventRemoveByType(ptGame, hPlayer, 8);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
}

void __fastcall PlrModeStartBlock(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
#line 961
	D2ASSERT(hPlayer);
	SUnitSetMode(ptGame, hPlayer, nMode);
	SUnitResetAnim(hPlayer);
	UnitSetSkillThirdCached(hPlayer, 0);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
}

int __fastcall PlrModeUpdateAnim(GAME *ptGame, UNIT *hPlayer)
{
	UnitStepAnimState(hPlayer);
	if (UnitTestAnimComplete(hPlayer))
		return 2;
	else
		return 1;
}

void __fastcall PlrModeStartGetHit(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
#line 988
	D2ASSERT(hPlayer);
	SUnitSetMode(ptGame, hPlayer, nMode);
	SUnitResetAnim(hPlayer);
	UnitSetSkillThirdCached(hPlayer, 0);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitScheduleModeEvents(ptGame, hPlayer);
}

void __fastcall PlrModeStartSkillXY(GAME *ptGame, UNIT *hPlayer, int nMode, int nX, int nY)
{
	PathSetTargetCoord(hPlayer->ptPath, nX, nY);
	SUnitSetMode(ptGame, hPlayer, nMode);
	UnitSetTarget(hPlayer, 0);
	SUnitResetAnim(hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitSetStandingEvent(ptGame, hPlayer);
	hPlayer->dwFlags0 &= ~64;
	SkillsStart(ptGame, hPlayer);
}

void __fastcall PlrModeStartSkillID(GAME *ptGame, UNIT *hPlayer, int nMode, UNIT *hTarget)
{
	SUnitSetMode(ptGame, hPlayer, nMode);
#line 1066
	D2ASSERT(hTarget);
	UnitSetTarget(hPlayer, hTarget);
	SUnitResetAnim(hPlayer);
	SUnitClearModeEvents(ptGame, hPlayer);
	SUnitSetStandingEvent(ptGame, hPlayer);
	hPlayer->dwFlags0 &= ~64;
	SkillsStart(ptGame, hPlayer);
}

void __fastcall PlrModeWearWeapons(GAME *ptGame, UNIT *hUnit)
{
	INVENTORY *hInventory;
	UNIT *hItem;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
	if (hItem)
		PlrModeWearItem(ptGame, hUnit, hItem);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
	if (hItem)
		PlrModeWearItem(ptGame, hUnit, hItem);
}

void __fastcall PlrModeWearItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	DWORD dwType;
	BYTE bLoc, bSlot;
	BOOL fWear;
	BOOL fReload;
	DWORD i;
	UNIT *hSame;
	DWORD dwLastId;
	UNIT *hLast;
	void *hInventory;
	int nResult;

	if (!ITEMSGetTypeStackable(hItem) && !ITEMSGetTypeThrowable(hItem) && !StatsGetTotalValue(hItem, 125))
		return;
	if (StatsUnitGetValue(hItem, 70) > 0)
		return;
	if (StatsGetTotalValue(hItem, 125))
	{
		StatsUnitSetValue(hItem, 70, 0);
		return;
	}
	if (ITEMSIsA(hItem, 45) && ITEMSTestModTypeMagicOrAbove(hItem))
	{
#line 1142
		if (ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
			return;
		ITEMSModeBreakItem(ptGame, hUnit, hItem);
		return;
	}
	fWear = ITEMSIsReload(hItem);
	dwType = ITEMSGetType(hItem);
	bLoc = ITEMSGetCategory(hItem);
	fReload = ITEMSIsReEquip(hItem);
	UnitSetMode(hUnit, 1);
	ITEMSModeUnequipToCursor(ptGame, hUnit, ITEMSGetCategory(hItem), TRUE, &nResult);
	ITEMSDataSetCmdFlags(hItem, 1, 1);
	if (fWear)
	{
		hSame = (UNIT *)INVENTORYFindGridItemByType(hUnit->ptInventory, dwType, 0);
		if (hSame && hItem->dwClassId == hSame->dwClassId)
		{
			if (INVENTORYGetLocSlot(hUnit->ptInventory, bLoc))
			{
				ErrorManagerLog("sRestoreWeapon: trying to restore weapon to already occupied spot!  location: %d", bLoc);
#line 1169
				D2ASSERT(0);
			}
			if (ITEMSModeEquipFromGrid(ptGame, hUnit, hSame->dwId, bLoc))
				return;
		}
	}
	if (!fReload)
		return;
	{
		int nLoc;
		nLoc = bLoc;
		dwLastId = UnitGetPlayerWeaponId(hUnit);
		if (!dwLastId)
			return;
		hLast = SUnitFind(ptGame, 4, dwLastId);
		hInventory = hUnit->ptInventory;
		if (hLast && hInventory && !ITEMSDataGetPage(hLast) && INVENTORYTestHasItem(hInventory, hLast) && ITEMSModeFindBodyLoc(hUnit, hLast, &nLoc, FALSE))
		{
			bSlot = (BYTE)nLoc;
			if (INVENTORYGetLocSlot(hInventory, nLoc))
			{
				ErrorManagerLog("sRestoreWeapon: trying to restore weapon to already occupied spot!  location: %d", bSlot);
#line 1105
				D2ASSERT(0);
			}
			ITEMSModeEquipFromGrid(ptGame, hUnit, dwLastId, bSlot);
		}
	}
	UnitSetPlayerWeaponId(hUnit, 0);
}

void __fastcall PlrModeBreakItems(GAME *ptGame, UNIT *hUnit)
{
	INVENTORY *hInventory;
	INVLISTNODE *ptNode;
	UNIT *hItem;
	BOOL fModeSet;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	hInventory = hUnit->ptInventory;
	ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory);
	fModeSet = FALSE;
	while (ptNode)
	{
		if (INVENTORYNodeGetCategory(ptNode) == 3)
		{
			hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
#line 1216
			if (ITEMSIsA(hItem, 45) && ITEMSTestTypeHasDurability(hItem) && StatsUnitGetValue(hItem, 72) <= 0 && !ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
			{
				if (!fModeSet)
				{
					UnitSetMode(hUnit, 1);
					fModeSet = TRUE;
				}
				ITEMSModeBreakItem(ptGame, hUnit, hItem);
				ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory);
				continue;
			}
		}
		ptNode = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
	}
}

int __fastcall PlrModeUpdateSkill(GAME *ptGame, UNIT *hPlayer)
{
	SKILL *ptSkill;
	DWORD dwFlags;
	BOOL fRun;
	BOOL fWorn;
	DWORD dwPathKind;
	SKILLSTXT *ptSkillsTxt;
	int i;

	ptSkill = (SKILL *)UnitGetSkillThirdCached(hPlayer);
	dwFlags = SkillsGetNodeFlags(ptSkill);
	fRun = TRUE;
	if (dwFlags & 1)
	{
		SUnitUpdateTarget(ptGame, hPlayer);
		if (SUnitStepAnim(ptGame, hPlayer) == 2)
		{
			dwFlags |= 2;
			SkillsSetNodeFlags(ptSkill, dwFlags);
			SkillsUse(ptGame, hPlayer);
			fRun = FALSE;
		}
	}
	dwPathKind = hPlayer->bAnimEvent;
	if (fRun && !(hPlayer->dwFlags0 & 64) && (dwPathKind == 1 || dwPathKind == 2))
		SkillsUse(ptGame, hPlayer);
	if (SUnitIsDead(hPlayer))
		return 2;
	UnitStepAnimState(hPlayer);
	if (!(!UnitTestAnimComplete(hPlayer)))
	{
		SUnitClearModeEvents(ptGame, hPlayer);
		fWorn = FALSE;
		for (i = 0; i < sgnPlrModeWearModes; i++)
			if (UnitGetMode(hPlayer) == sgdwPlrModeWearModes[i])
			{
				PlrModeWearWeapons(ptGame, hPlayer);
				PlrModeBreakItems(ptGame, hPlayer);
				fWorn = TRUE;
				break;
			}
		if (ptSkill && !fWorn)
		{
			ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(SkillsGetNodeType(ptSkill));
			if (ptSkillsTxt && ptSkillsTxt->Durability)
			{
				PlrModeWearWeapons(ptGame, hPlayer);
				PlrModeBreakItems(ptGame, hPlayer);
			}
		}
		return 2;
	}
	return 1;
}

void __fastcall PlrModeEventRegenerate(GAME *ptGame, UNIT *hPlayer)
{
	int nRegen;
	int nLife;
	int nMax;
	void *ptList;
	int nStamina;
	int nShift;
	int nAdd;
	int nBonus;
	int nMana;
	int nRate;
	int nDivisor;
	CHARSTATSTXT *ptPlayerInitStats;

	EventAdd(ptGame, hPlayer, 3, ptGame->nFrame + 1);
	if (SUnitIsDead(hPlayer))
		return;
	nRegen = StatsUnitGetValue(hPlayer, 74);
	if (nRegen)
	{
		nLife = StatsUnitGetValue(hPlayer, 6);
		nMax = StatsUnitCalcMaxHp(hPlayer);
		nLife += nRegen;
		if (nLife > nMax)
		{
			nLife = nMax;
			ptList = (void *)StatsFindListByState(hPlayer, 100);
			if (ptList)
			{
				StatsUnitUnlinkList(hPlayer, ptList);
				StatsListFree(ptList);
			}
		}
		if (nLife < 256)
			nLife = 256;
		StatsUnitSetValue(hPlayer, 6, nLife);
	}
	nStamina = StatsUnitGetValue(hPlayer, 10);
	nShift = 8;
	switch (UnitGetMode(hPlayer))
	{
	case 6:
		nShift = 9;
		goto regenerate;
	case 2:
		nShift = 9;
		if (!(nStamina & 0xFFFFFF00))
			break;
		goto regenerate;
	case 1:
	case 5:
	regenerate:
		nMax = StatsUnitCalcMaxStamina(hPlayer);
		if (nStamina < nMax)
		{
			nAdd = nMax >> nShift;
			nBonus = StatsUnitGetValue(hPlayer, 28);
			if (nBonus)
				nAdd += nBonus * nAdd / 100;
			nStamina += nAdd;
			if (nStamina > nMax)
				nStamina = nMax;
			StatsUnitSetValue(hPlayer, 10, nStamina);
		}
		break;
	}
	nMana = StatsUnitGetValue(hPlayer, 8);
	nMax = StatsUnitCalcMaxMana(hPlayer);
	nAdd = 0;
	if (!StatsGetState(hPlayer, 85))
	{
		ptPlayerInitStats = (CHARSTATSTXT *)DataTblsGetCharStats(hPlayer->dwClassId);
#line 1466
		D2ASSERT(ptPlayerInitStats);
		nDivisor = ptPlayerInitStats->ManaRegen * 25;
		if (!nDivisor)
			nDivisor = 7500;
		if (nMax / nDivisor < 1)
			nRate = 1;
		else
			nRate = nMax / nDivisor;
		nBonus = StatsUnitGetValue(hPlayer, 27);
		if (hPlayer->dwClassId == 1 && StatsGetState(hPlayer, 70))
		{
			DataTblsGetSkill(SKILL_WARMTH);
			nBonus += SkillsCalcParamOneByLevel(SKILL_WARMTH, SkillsCalcNodeLevel(hPlayer, (SKILL *)SkillsFindByKey(hPlayer, 37, -1), 1));
		}
		nAdd = (nBonus + 100) * nRate / 100;
	}
	nAdd += StatsUnitGetValue(hPlayer, 26);
	if (nMax <= nMana && nAdd > 0)
	{
		ptList = (void *)StatsFindListByState(hPlayer, 106);
		if (ptList)
		{
			StatsUnitUnlinkList(hPlayer, ptList);
			StatsListFree(ptList);
		}
	}
	if (nAdd > nMax - nMana)
		nAdd = nMax - nMana;
	if (nAdd < -nMana)
		nAdd = -nMana;
	StatsUnitAddValue(hPlayer, 8, nAdd);
}

void __fastcall PlrModeEventEndMode(GAME *ptGame, UNIT *hPlayer)
{
	switch (UnitGetMode(hPlayer))
	{
	case 0:
		PlrModeStartDead(ptGame, hPlayer, 17, 0, 0);
		return;
	case 19:
		PlrModeStartXY(ptGame, hPlayer, NULL, 4, -1, 0, FALSE);
		return;
	}
	PlrModeStartNeutral(ptGame, hPlayer, 1, 0, 0);
}

void __fastcall PlrModeEventUpdateMode(GAME *ptGame, UNIT *hPlayer)
{
	DWORD dwMode;

#line 1564
	D2ASSERT(ptGame);
	dwMode = UnitGetMode(hPlayer);
#line 1570
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnDoMode[dwMode]), "sgpfnDoMode[UnitGetMode(hPlayer)]");
	if (sgpfnDoMode[dwMode](ptGame, hPlayer) == 2)
		PlrModeEventEndMode(ptGame, hPlayer);
}

void __fastcall PlrModeSendUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, BOOL fNoItems)
{
	UNIT *hPlayer;

	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit->dwFlags & 65536)
		PlrModeSendPosition(hUnit, ptClient, TRUE);
	else if ((hUnit->dwFlags & 2048) && hUnit != hPlayer)
		PlrModeSendPosition(hUnit, ptClient, FALSE);
	if (!fNoItems && (hUnit->dwFlags & 1))
	{
		INVENTORYModeSendItems(ptGame, hUnit, ptClient, NULL);
		SCmdSendItemsRefreshed(ptClient, hUnit);
		SCmdSendEquipmentChecked(ptClient, hUnit, 0);
	}
	if (hUnit->dwFlags0 & 1)
		PlrMsgSendMode(ptGame, hUnit, ptClient);
	SUnitMsgSendQueued(hUnit, ptClient);
	if (hUnit->dwFlags0 & 1024)
		SUnitNpcSendUnitEvent(hUnit, ptClient);
	if (hUnit->dwFlags0 & 256)
		SUnitMsgSendChat(hUnit, ptClient);
	if (hUnit->dwFlags0 & 32768)
		PlrModeSendLife(hUnit, ptClient);
	if (StatsUnitTestAnyActiveState(hUnit))
		SUnitMsgSendStates(hUnit, ptClient, 0);
	if (StatsTestHasOverlay(hUnit))
		SUnitMsgSendOverlay(hUnit, ptClient);
	StatsUnitCallChanged(hUnit, hPlayer, 67, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	StatsUnitCallChanged(hUnit, hPlayer, 68, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
	StatsUnitCallChanged(hUnit, hPlayer, 12, (void (__fastcall *)(UNIT *,int,int,unsigned long))PlrMsgStatChanged);
}

void __fastcall PlrModeStartXY(GAME *ptGame, UNIT *hPlayer, SKILL *ptSkill, int nMode, int nX, int nY, BOOL fForce)
{
	const PLRMODESTARTCHART *cptStartChart;
	BOOL fCanStart;

#line 1663
	D2ASSERT(ptGame);
	fCanStart = PlrModeCanStart(hPlayer, nMode);
	if (!fCanStart)
		return;
	if (!fForce && !PlrCanBeInterrupted(hPlayer, nMode, TRUE))
		return;
	cptStartChart = &sgtStartChart[nMode];
#line 1676
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptStartChart->pfnStartXY), "cptStartChart->pfnStartXY");
	if (ptSkill)
		UnitSetSkillThirdCached(hPlayer, ptSkill);
	cptStartChart->pfnStartXY(ptGame, hPlayer, nMode, nX, nY);
}

static BOOL PlrModeIsSequenceSkill(int nSkill)
{
	switch (nSkill)
	{
	case 41:
	case 230:
	case 266:
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall PlrModeCanStart(UNIT *hPlayer, int nMode)
{
	SKILL *ptSkill;

	if (hPlayer->ptInventory && INVENTORYGetCursorItem(hPlayer->ptInventory) && nMode != 0)
	{
		if (nMode != 17)
			return FALSE;
	}
	switch (nMode)
	{
	case 0:
	case 1:
	case 5:
	case 17:
		return TRUE;
	}
	switch (UnitGetMode(hPlayer))
	{
	case 0:
	case 4:
	case 9:
	case 12:
	case 17:
		return FALSE;
	case 7:
	case 8:
	case 10:
	case 11:
		if ((hPlayer->nAnimPos >> 8) + 3 < (hPlayer->nAnimLength >> 8) && nMode != 4 && nMode != 9)
			return FALSE;
		return TRUE;
	case 13:
		if (!hPlayer->dwClassId)
			return FALSE;
		break;
	case 15:
		if (hPlayer->dwClassId == 5)
			return FALSE;
		break;
	case 18:
		ptSkill = (SKILL *)UnitGetSkillThirdCached(hPlayer);
		return ptSkill && PlrModeIsSequenceSkill(SkillsGetNodeType(ptSkill));
	}
	return TRUE;
}

void __fastcall PlrModeStartID(GAME *ptGame, UNIT *hPlayer, SKILL *ptSkill, int nMode, DWORD dwType, DWORD dwId, BOOL fForce)
{
	UNIT *hTarget;
	const PLRMODESTARTCHART *cptStartChart;

#line 1711
	D2ASSERT(ptGame);
	hTarget = SUnitFind(ptGame, dwType, dwId);
	if (!hTarget)
	{
#line 1716
		LoggingWrite(1, 2, 4, 4, D2_THIS_FILE, __LINE__, "StartModeID: Bad Target");
		return;
	}
	if (!PlrModeCanStart(hPlayer, nMode))
		return;
	if (!fForce && !PlrCanBeInterrupted(hPlayer, nMode, TRUE))
		return;
	hPlayer->nKeptCmd = 0;
	hPlayer->dwKeptCmdPending = 0;
	cptStartChart = &sgtStartChart[nMode];
#line 1739
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptStartChart->pfnStartID), "cptStartChart->pfnStartID");
	if (ptSkill)
		UnitSetSkillThirdCached(hPlayer, ptSkill);
	cptStartChart->pfnStartID(ptGame, hPlayer, nMode, hTarget);
}

void __fastcall PlrModeEventChatEnd(GAME *ptGame, UNIT *hPlayer)
{
	void *ptChatNode;
	DWORD dwFrame;

	ptChatNode = hPlayer->ptChatNode;
	if (!ptChatNode)
		return;
	dwFrame = PathGetRawY(ptChatNode);
	if (dwFrame <= (DWORD)ptGame->nFrame)
	{
		ChatNodeFree(ptGame->pMemPool, ptChatNode);
		hPlayer->ptChatNode = NULL;
		UnitRoomAddToChangedList(hPlayer);
		hPlayer->dwFlags0 |= 256;
		return;
	}
	EventAdd(ptGame, hPlayer, 6, (int)dwFrame);
}

void __fastcall PlrModeEventPeriodic(GAME *ptGame, UNIT *hPlayer)
{
#line 1782
	D2ASSERT(ptGame);
#line 1783
	D2ASSERT(hPlayer);
	PartySendLives(ptGame, hPlayer);
	PlayerPetsSendLife(ptGame, hPlayer);
	EventAdd(ptGame, hPlayer, 11, ptGame->nFrame + 30);
}

void __fastcall PlrModeEvent(GAME *ptGame, UNIT *hPlayer, int eEventType)
{
#line 1820
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)scpfnEventFunctions[eEventType]), "scpfnEventFunctions[eEventType]");
	scpfnEventFunctions[eEventType](ptGame, hPlayer);
}
