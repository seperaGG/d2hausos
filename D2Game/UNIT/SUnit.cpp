#include <stdio.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\UNIT\\SUnit.cpp"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMsg.h"
#include "../OBJECTS/ObjMode.h"
#include "../OBJECTS/Objects.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrModes.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a2q6.h"
#include "Party.h"
#include "PlayerList.h"
#include "SUnit.h"
#include "SUnitDmg.h"
#include "SUnitMsg.h"
#include "sunitproxy.h"
#include "../AI/AiGeneral.h"
#include "Fog.imports.h"

#define UNIT_PLAYER			0
void __fastcall SUnitMsgFreeQueue(UNIT *hUnit);
void __fastcall QuestsObjectPreset(GAME *ptGame, UNIT *hObject, void *pArg);
BOOL __fastcall QuestsWarpBlocked(GAME *ptGame, UNIT *hPlayer, DWORD dwFromLevel, DWORD dwToLevel);
#define UNIT_OBJECT			2
#define UNIT_MISSILE		3
#define UNIT_ITEM			4
#define UNIT_ROOMTILE		5
#define NUM_UNITTYPE		6
#define NUM_UNITBUCKETS		128
#define TARGET_LISTNO_NULL	11
#define PARTY_NONE			65535
#define UNITFLAG_7			7
#define LEVEL_7F			73
#define LEVEL_49			73
#define LEVEL_80			128
#define LEVEL_84			132
#define LEVEL_76			118
#define LEVEL_64			100
#define LEVEL_100			100
#define OBJECT_PRESET_INVALID	573
#define NUM_ALIGNMENT		3
#define ALIGNMENT_BAD		2
#define ALIGNMENT_UNSET		4
#define MONSTERCLASS_HYDRA1	351
#define MONSTERCLASS_HYDRA2	352
#define MONSTERCLASS_HYDRA3	353
#define UNIT_MASK_PET		0x80000000
#define UnitTestFlag(hUnit, dwMask)	((hUnit)->dwFlags0 & (dwMask))
#define STATE_ALIGNMENT		105
#define STAT_ALIGNMENT		172
#define STATE_36			54
#define STATE_5C			92
#define UNITFLAG_OWNED		131072
#define EVENT_MODE_FRAME	0
#define EVENT_MODE_END		1
#define EVENT_TYPE_2		2
#define UNITFLAG_TELEPORTED	2048
#define UNITFLAG_10000		65536
#define UNITFLAG_EXPANSION	33554432
#define PLAYERLIST_HOSTILE	8
#define INVNODE_EQUIPPED	3

static DWORD sgdwSeedSalt = GetTickCount();

static const int scpnTypeOffsetTable[NUM_UNITTYPE] =
	{ 784, 1296, 1808, 2832, 2320, -1 };

extern UNIT **SUnitGetListHead(GAME *ptGame, int eTOU, DWORD dwId);
extern void SUnitListInsert(GAME *ptGame, UNIT *ptUnit);

static void SUnitDropInteract(GAME *ptGame, UNIT *ptUnit)
{
	UNIT *hOther;
	DWORD dwOtherType;
	DWORD dwOtherId;

	dwOtherId = ptUnit->field_84;
	dwOtherType = ptUnit->field_88;
	if (ptUnit->field_8c)
	{
		hOther = SUnitFind(ptGame, dwOtherType, dwOtherId);
		if (hOther)
		{
			switch (hOther->eType)
			{
			case UNIT_MONSTER:
				MonsterAIRemoveThreat(ptGame, ptUnit, ((MONSTERDATA *)hOther->uTypeData)->pptThreats);
				SUnitProxyRemovePlayer(ptGame, ptUnit, hOther);
				break;
			case UNIT_OBJECT:
				ObjectModeReset(ptGame, hOther);
				break;
			}
			ptUnit->field_84 = (DWORD)-1;
			ptUnit->field_88 = NUM_UNITTYPE;
			ptUnit->field_8c = 0;
		}
	}
}

static void SUnitLeaveRoom(GAME *ptGame, UNIT *ptUnit)
{
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		SUnitDropInteract(ptGame, ptUnit);
	case UNIT_MONSTER:
		PathClearIfExists(ptUnit);
		break;
	case UNIT_OBJECT:
		PathClearIfExists(ptUnit);
		break;
	case UNIT_MISSILE:
		PathClearIfExists(ptUnit);
		break;
	}
	UnitRoomRemoveUnit(ptUnit);
}

static void SUnitFreePath(GAME *ptGame, UNIT *ptUnit)
{
	if (ptUnit->ptPath)
		PathFreePool(ptGame->pMemPool, ptUnit->ptPath);
}

void __fastcall SUnitFree(GAME *ptGame  , UNIT *ptUnit  )
{
	UNIT **pptHead;
	UNIT *ptUnitCurr;
	UNIT *ptUnitPrev;

#line 55
	D2ASSERT(ptGame != 0);
#line 58
	D2ASSERT(ptUnit);
#line 59
	D2ASSERTMSG((int)ptUnit->eType < NUM_UNITTYPE, "ptUnit->eType < NUM_UNITTYPE");
	SUnitLeaveRoom(ptGame, ptUnit);
	pptHead = SUnitGetListHead(ptGame, ptUnit->eType, ptUnit->dwId);
	ptUnitPrev = NULL;
	for (ptUnitCurr = *pptHead; ptUnitCurr; ptUnitCurr = ptUnitCurr->ptListNext)
	{
		if (ptUnitCurr == ptUnit)
			break;
		ptUnitPrev = ptUnitCurr;
	}
	if (ptUnitCurr)
	{
		if (!ptUnitPrev)
			*pptHead = ptUnitCurr->ptListNext;
		else
			ptUnitPrev->ptListNext = ptUnitCurr->ptListNext;
	}
	if (ptUnit->field_94)
	{
		QuestsFreeUnitLinks(ptGame, ptUnit->field_94);
		ptUnit->field_94 = NULL;
	}
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		TargetsFreeList(ptGame, ptUnit);
		PlayerRemovePortal(ptGame, ptUnit);
		PartyRemovePlayer(ptGame, ptUnit);
		PlayerFreeUnit(ptGame, ptUnit);
		SUnitFreePath(ptGame, ptUnit);
		break;
	case UNIT_MONSTER:
		TargetsRemove(ptGame, ptUnit);
		SUnitFreePath(ptGame, ptUnit);
		MonsterUnitFree(ptGame, ptUnit);
		break;
	case UNIT_OBJECT:
		ObjectFreeUnit(ptGame, ptUnit);
		UnitFreeAuxBlock(ptUnit);
#line 93
		D2FREEPOOL(ptGame->pMemPool, ptUnit->uTypeData);
		break;
	case UNIT_MISSILE:
		SUnitFreePath(ptGame, ptUnit);
		MissilesUnitFree(ptGame, ptUnit);
		break;
	case UNIT_ITEM:
		ITEMSUnitFree(ptGame, ptUnit);
		UnitFreeAuxBlock(ptUnit);
		ITEMSFreeItemData(ptGame->pMemPool, ptUnit);
		break;
	case UNIT_ROOMTILE:
		UnitFreeAuxBlock(ptUnit);
		break;
	}
	SUnitMsgFreeQueue(ptUnit);
#line 129
	D2FREEPOOL(ptGame->pMemPool, ptUnit);
}

UNIT *__fastcall SUnitGetNextInList(UNIT *ptUnit  )
{
#line 153
	D2ASSERT(ptUnit);
	return ptUnit->ptListNext;
}

void __fastcall SUnitUpdateClients(GAME *ptGame  , UNIT *ptUnit , GAMEROOM *hPrevRoom)
{
	GAMEROOM *hRoom;
	GAMEROOM *hActRoom;
	GAMEROOM *hLastRoom;
	PATH *hPath;
	DWORD dwLevelId;
	BYTE bAct;
	CLIENT **phClientsCurr;
	CLIENT **phClientsPrev;
	DWORD nClientsCurr;
	DWORD nClientsPrev;
	DWORD i;
	DWORD j;

	if (!UnitGetRoomChanged(ptUnit))
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(ptUnit);
	if (!hPrevRoom)
	{
		hPath = ptUnit->ptPath;
		hLastRoom = (GAMEROOM *)PathGetPrevRoom(hPath);
		dwLevelId = DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(ptUnit));
		if (dwLevelId)
		{
			bAct = DrlgGetActNum(dwLevelId);
			for (hActRoom = (GAMEROOM *)DungeonActGetFirstRoom(ptGame->ptAct[bAct]); hActRoom; hActRoom = hActRoom->ptActNext)
			{
				if (hActRoom == hLastRoom)
				{
					hPrevRoom = hLastRoom;
					goto found;
				}
			}
		}
		PathClearPrevRoom(hPath);
		hPrevRoom = NULL;
	}
found:
	if (hPrevRoom && hRoom == hPrevRoom)
		return;
	if (ptUnit->eType == UNIT_MONSTER)
		((MONSTERDATA *)ptUnit->uTypeData)->ptArea = NULL;
	phClientsCurr = NULL;
	nClientsCurr = 0;
	if (hRoom)
	{
		phClientsCurr = hRoom->phClients;
		nClientsCurr = hRoom->nNumClients;
	}
	phClientsPrev = NULL;
	nClientsPrev = 0;
	if (hPrevRoom)
	{
		phClientsPrev = hPrevRoom->phClients;
		nClientsPrev = hPrevRoom->nNumClients;
	}
	i = 0;
	j = 0;
	while (i < nClientsCurr && j < nClientsPrev)
	{
#line 190
		D2ASSERT(phClientsCurr);
#line 191
		D2ASSERT(phClientsPrev);
		if ((DWORD)phClientsCurr[i] < (DWORD)phClientsPrev[j])
		{
			if (ptUnit != ClientGetPlayerUnit(phClientsCurr[i], FALSE))
				SUnitMsgSendUnit(ptGame, ptUnit, phClientsCurr[i]);
			i++;
		}
		else if ((DWORD)phClientsCurr[i] > (DWORD)phClientsPrev[j])
		{
			if (ptUnit != ClientGetPlayerUnit(phClientsPrev[j], FALSE))
				SUnitMsgSendRemove(ptUnit, phClientsPrev[j]);
			j++;
		}
		else
		{
			i++;
			j++;
		}
	}
	while (i < nClientsCurr)
	{
#line 211
		D2ASSERT(phClientsCurr);
		if (ptUnit != ClientGetPlayerUnit(phClientsCurr[i], FALSE))
			SUnitMsgSendUnit(ptGame, ptUnit, phClientsCurr[i]);
		i++;
	}
	while (j < nClientsPrev)
	{
#line 217
		D2ASSERT(phClientsPrev);
		if (ptUnit != ClientGetPlayerUnit(phClientsPrev[j], FALSE))
			SUnitMsgSendRemove(ptUnit, phClientsPrev[j]);
		j++;
	}
	PathSetLeftRoom(ptUnit->ptPath, FALSE);
}

void __fastcall SUnitFreeTiles(GAME *ptGame  )
{
	UNIT *ptNext;
	UNIT *ptUnit;

#line 229
	D2ASSERT(ptGame);
	for (ptNext = ptGame->ptRoomTileList; ptNext; )
	{
		ptUnit = ptNext;
		ptNext = ptUnit->ptListNext;
		SUnitFree(ptGame, ptUnit);
	}
	ptGame->ptRoomTileList = NULL;
}

void __fastcall SUnitWarp(GAME *ptGame  , UNIT *hTarget  , UNIT *hTile)
{
	LVLWARPTXT *ptWarpDef;
	UNIT *hDestTile;
	GAMEROOM *hTileRoom;
	GAMEROOM *hRoom;
	GAMEROOM *hSpawnRoom;
	COLPOINT tPoint;
	CLIENT *ptClient;
	BOOL fRet;
	int nX;
	int nY;
	int nWalkX;
	int nWalkY;
	DWORD dwLevelId;
	DWORD dwDestLevelId;
	BYTE bLife;

#line 257
	D2ASSERT(ptGame);
#line 258
	D2ASSERT(hTarget);
	hTileRoom = (GAMEROOM *)UnitGetPathRoom(hTile);
	hDestTile = (UNIT *)DungeonRoomGetWarpUnit((DUNGEONROOM *)hTileRoom, hTile->dwClassId, &ptWarpDef);
	if (!hDestTile)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hDestTile);
	tPoint.nX = UnitGetX(hDestTile);
	tPoint.nY = UnitGetY(hDestTile);
#line 276
	D2ASSERT(UnitGetType( hTarget ) == UNIT_PLAYER);
	hSpawnRoom = (GAMEROOM *)CollisnFindSpawnPointNear(hRoom, &tPoint, UnitGetSizeX(hTarget), 7177, 1);
	if (!hSpawnRoom)
		return;
	dwLevelId = DungeonRoomGetLevelId(hTileRoom);
	dwDestLevelId = DungeonRoomGetLevelId(hSpawnRoom);
	if (dwDestLevelId == LEVEL_49 || dwDestLevelId == LEVEL_80 || dwDestLevelId == LEVEL_84 || dwDestLevelId == LEVEL_76 || dwDestLevelId == LEVEL_64)
	{
		if (QuestsWarpBlocked(ptGame, hTarget, dwLevelId, dwDestLevelId))
			return;
	}
	nX = tPoint.nX;
	nY = tPoint.nY;
	fRet = SUnitMoveToRoom(ptGame, hTarget, hRoom, nX, nY, 0, 0);
#line 302
	D2ASSERT(fRet);
	ptClient = SUnitGetClient(hTarget);
	nWalkX = ptWarpDef->ExitWalkX + nX;
	nWalkY = ptWarpDef->ExitWalkY + nY;
	PlrModeStartXY(ptGame, hTarget, NULL, 2, nWalkX, nWalkY, FALSE);
	bLife = (BYTE)UnitCalcLifePercent(hTarget);
	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, (BYTE)hTarget->eType, hTarget->dwId, 1, (WORD)nWalkX, (WORD)nWalkY, 0, bLife);
}

void __fastcall SUnitInitSeed(UNIT *ptUnit  , D2SEED *ptSeed)
{
#line 343
	D2ASSERT(ptUnit);
	SeedInit(&ptUnit->tSeed);
	if (ptSeed)
		ptUnit->dwInitSeed = SeedNext(ptSeed);
	else
		ptUnit->dwInitSeed = SeedInvent(sgdwSeedSalt++ * 2);
	SeedSet(&ptUnit->tSeed, ptUnit->dwInitSeed);
}

extern void __fastcall SUnitSeedItem(UNIT *hItem);
__inline void __fastcall SUnitSeedItem(UNIT *hItem)
{
	ITEMSAdvanceItemSeed(hItem);
}

UNIT *__fastcall SUnitCreate(DWORD eType, DWORD dwClassId, int nX, int nY, GAME *ptGame  , GAMEROOM *hRoom, DWORD dwFlags, DWORD dwMode, DWORD dwUnitId)
{
	UNIT *ptUnit;
	OBJECTDATA *ptObjectData;
	MONSTATSTXT *ptMonStats;
	DWORD dwSeed;
	DWORD dwItemSeed;
	BYTE bAct;
	int i;

#line 380
	D2ASSERT(ptGame != 0);
#line 383
	ptUnit = (UNIT *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(UNIT));
#line 384
	D2ASSERT(ptUnit);
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit->eType = eType;
	ptUnit->dwClassId = dwClassId;
	ptUnit->pMemPool = ptGame->pMemPool;
	ptUnit->field_a0 = ptGame;
	if (ptGame->fExpansion)
		ptUnit->dwFlags |= UNITFLAG_EXPANSION;
	else
		ptUnit->dwFlags &= ~UNITFLAG_EXPANSION;
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptUnit->bAct = bAct;
	ptUnit->ptAct = ptGame->ptAct[bAct];
	ptUnit->field_94 = NULL;
	if (eType != UNIT_PLAYER)
	{
		SUnitInitSeed(ptUnit, NULL);
		if (eType == UNIT_ITEM)
		{
			ITEMSCreateItemData(ptGame->pMemPool, ptUnit);
			SUnitSeedItem(ptUnit);
			dwSeed = SeedInvent((int)ptUnit / 8 + sgdwSeedSalt++);
			ITEMSSetItemSeedValue(ptUnit, dwSeed);
			dwItemSeed = ITEMSGetItemSeedValue(ptUnit);
			SeedSet((D2SEED *)ITEMSGetItemSeed(ptUnit), dwItemSeed);
		}
	}
	ptUnit->dwFlags0 |= 16;
	ptUnit->nTargetListNo = TARGET_LISTNO_NULL;
	switch (eType)
	{
	case UNIT_PLAYER:
		if (++ptGame->field_60 == (DWORD)-1)
			ptGame->field_60 = 0;
		PlayerInitUnit(ptGame, ptUnit, ptGame->field_60);
		if (dwMode != PLRMODE_DEAD)
			TargetsNewList(ptGame, ptUnit, 0);
		break;
	case UNIT_MONSTER:
		ptUnit->dwMode = dwMode;
		if (dwFlags & 2)
			MonsterInitUnit(ptGame, hRoom, ptUnit, dwUnitId);
		else
		{
			if (++ptGame->field_260 == (DWORD)-1)
				ptGame->field_260 = 0;
			MonsterInitUnit(ptGame, hRoom, ptUnit, ptGame->field_260);
		}
		break;
	case UNIT_OBJECT:
#line 438
		ptObjectData = (OBJECTDATA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(OBJECTDATA));
		ptUnit->uTypeData = ptObjectData;
		for (i = 0; i < (int)(sizeof(OBJECTDATA) / sizeof(DWORD)); i++)
			((DWORD *)ptObjectData)[i] = 0;
		((OBJECTDATA *)ptUnit->uTypeData)->ptTypeData = (MISSOBJECTSTXT *)ObjTblsGetObject(dwClassId);
		ptUnit->dwMode = dwMode;
		UnitAllocAuxBlock(ptUnit);
		if (++ptGame->field_264 == (DWORD)-1)
			ptGame->field_264 = 0;
		ObjectInitUnit(ptGame, ptUnit, ptGame->field_264, hRoom, nX, nY);
		break;
	case UNIT_ITEM:
		ptUnit->dwMode = dwMode;
		UnitAllocAuxBlock(ptUnit);
		if (++ptGame->field_268 == (DWORD)-1)
			ptGame->field_268 = 0;
		ITEMSInitUnit(ptUnit, ptGame, ptGame->field_268, (DWORD)hRoom);
		break;
	case UNIT_MISSILE:
		ptUnit->dwMode = dwMode;
		if (++ptGame->field_26c == (DWORD)-1)
			ptGame->field_26c = 0;
		MissilesUnitInit(ptGame, ptUnit, ptGame->field_26c);
		break;
	case UNIT_ROOMTILE:
		UnitAllocAuxBlock(ptUnit);
		ptUnit->dwId = ptGame->field_270;
		ptUnit->dwFlags0 |= 2;
		if (++ptGame->field_270 == (DWORD)-1)
			ptGame->field_270 = 0;
		break;
	}
	if (dwFlags & 1)
	{
		SUnitPlace(ptUnit, nX, nY, ptGame, hRoom, TRUE);
		switch (eType)
		{
		case UNIT_PLAYER:
			if (ptUnit->dwMode == PLRMODE_DEAD || ptUnit->dwMode == PLRMODE_DEATH)
			{
				PathClearCollisionByType(ptUnit, 1);
				PathSetCollisionPatternByUnit(ptUnit, 5);
				PathSetCollisionMask(ptUnit->ptPath, 32768);
			}
			break;
		case UNIT_MONSTER:
			ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(ptUnit->dwClassId);
			if (MonsterUnitTestFieldC(ptUnit) && !ptMonStats->bDeadCollision)
			{
				PathClearCollisionByType(ptUnit, 1);
				PathSetCollisionPatternByUnit(ptUnit, 5);
				PathSetCollisionMask(ptUnit->ptPath, 32768);
			}
			break;
		}
	}
	return ptUnit;
}

__inline UNIT **SUnitGetListHead(GAME *ptGame  , int eTOU  , DWORD dwId)
{
	DWORD dwBucket;

	if (eTOU == UNIT_ROOMTILE)
		return &ptGame->ptRoomTileList;
	dwBucket = dwId & (NUM_UNITBUCKETS - 1);
#line 532
	D2ASSERT(scpnTypeOffsetTable[ eTOU ] != -1);
	return (UNIT **)((BYTE *)ptGame + scpnTypeOffsetTable[eTOU]) + dwBucket;
}

UNIT *__fastcall SUnitFind(GAME *ptGame  , DWORD eType, DWORD dwId)
{
	UNIT *ptUnit;

#line 545
	D2ASSERT(ptGame);
	for (ptUnit = *SUnitGetListHead(ptGame, eType, dwId); ptUnit; ptUnit = ptUnit->ptListNext)
	{
		if (ptUnit->dwId == dwId)
			return ptUnit;
	}
	return NULL;
}

UNIT *__fastcall SUnitGetOwner(GAME *ptGame  , UNIT *ptUnit  )
{
#line 571
	D2ASSERT(ptUnit);
	if (!(ptUnit->dwFlags & 1024))
		return NULL;
	return SUnitFind(ptGame, ptUnit->dwLinkedUnitType, ptUnit->dwLinkedUnitId);
}

UNIT *__fastcall SUnitGetLastAttacker(GAME *ptGame  , UNIT *ptUnit  )
{
#line 584
	D2ASSERT(ptUnit);
	if (!(ptUnit->dwFlags & UNITFLAG_OWNED))
		return NULL;
	return SUnitFind(ptGame, ptUnit->dwLastAttackerType, ptUnit->dwLastAttackerId);
}

__inline void SUnitListInsert(GAME *ptGame  , UNIT *ptUnit )
{
	UNIT **pptHead;
	UNIT *ptUnitCurr;
	UNIT *ptUnitPrev;

	pptHead = SUnitGetListHead(ptGame, ptUnit->eType, ptUnit->dwId);
	ptUnitPrev = NULL;
	for (ptUnitCurr = *pptHead; ptUnitCurr; ptUnitCurr = ptUnitCurr->ptListNext)
	{
		if (ptUnitCurr->dwId <= ptUnit->dwId)
			break;
		ptUnitPrev = ptUnitCurr;
	}
	if (ptUnitCurr && ptUnitCurr->dwId == ptUnit->dwId)
	{
		char szMessage[256];

#line 610
		D2ASSERTMSG(FALSE, DataArraysSprintf(szMessage, "Tried to add a duplicate unit - Type:%d Class:%d Id:%d\n", ptUnit->eType, ptUnit->dwClassId, ptUnit->dwId));
	}
	ptUnit->ptListNext = ptUnitCurr;
	if (ptUnitPrev)
		ptUnitPrev->ptListNext = ptUnit;
	else
		*pptHead = ptUnit;
}

void __fastcall SUnitPlace(UNIT *ptUnit  , int nX, int nY, GAME *ptGame  , GAMEROOM *hRoom, BOOL bNoFlag)
{
	MISSOBJECTSTXT *ptObjTxt;
	GAMEROOM *hPathRoom;
	BYTE bAct;

#line 719
	D2ASSERT(ptGame);
#line 723
	D2ASSERT(ptUnit);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptUnit->bAct = bAct;
	ptUnit->ptAct = ptGame->ptAct[bAct];
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, ptUnit, 0);
		PlayerStartMode(ptGame, ptUnit, nX, nY);
		break;
	case UNIT_MONSTER:
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, ptUnit, 0);
		MonsterStartMode(ptGame, ptUnit, nX, nY, bNoFlag);
		hPathRoom = (GAMEROOM *)UnitGetPathRoom(ptUnit);
		if (hPathRoom && hPathRoom->nNumClients)
			MonsterRestartAi(ptGame, ptUnit);
		else
			SUnitReset(ptGame, ptUnit);
		break;
	case UNIT_OBJECT:
		ptObjTxt = (MISSOBJECTSTXT *)ObjTblsGetObject(ptUnit->dwClassId);
		UnitInitPosition(ptUnit, hRoom, nX, nY);
		if (ptObjTxt->HasCollision[ptUnit->dwMode])
			UnitSetCollision(ptUnit, hRoom, nX, nY);
#line 752
		D2ASSERT(hRoom);
		AddUnitToRoom(ptUnit, (DUNGEONROOM *)hRoom);
		break;
	case UNIT_ITEM:
		if (ptUnit->dwMode == 3)
		{
			UnitInitPosition(ptUnit, hRoom, nX, nY);
			UnitSetCollision(ptUnit, hRoom, nX, nY);
			if (hRoom)
				AddUnitToRoom(ptUnit, (DUNGEONROOM *)hRoom);
		}
		break;
	case UNIT_MISSILE:
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, ptUnit, 0);
		break;
	case UNIT_ROOMTILE:
		UnitInitPosition(ptUnit, hRoom, nX, nY);
		UnitSetCollision(ptUnit, hRoom, nX, nY);
#line 776
		D2ASSERT(hRoom);
		AddUnitToRoom(ptUnit, (DUNGEONROOM *)hRoom);
		break;
	default:
#line 781
		D2ASSERT(0);
	}
	SUnitListInsert(ptGame, ptUnit);
	if (UnitGetPathRoom(ptUnit))
		UnitRoomAddToChangedList(ptUnit);
	if (!bNoFlag)
		UnitSetRoomChanged(ptUnit, 1);
}

void __fastcall SUnitReplace(GAME *ptGame  , UNIT *hUnit  , GAMEROOM *hRoom, int nX, int nY)
{
	MISSOBJECTSTXT *ptObjTxt;
	GAMEROOM *hPathRoom;
	BYTE bAct;

#line 802
	D2ASSERT(ptGame);
#line 803
	D2ASSERT(hUnit);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	hUnit->bAct = bAct;
	hUnit->ptAct = ptGame->ptAct[bAct];
	hUnit->dwFlags &= ~256;
	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		PathFreePool(ptGame->pMemPool, hUnit->ptPath);
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, hUnit, 0);
		PlayerStartMode(ptGame, hUnit, nX, nY);
		if (hUnit->dwMode == PLRMODE_DEAD || hUnit->dwMode == PLRMODE_DEATH)
		{
			PathClearCollisionByType(hUnit, 1);
			PathSetCollisionPatternByUnit(hUnit, 5);
			PathSetCollisionMask(hUnit->ptPath, 32768);
		}
		break;
	case UNIT_MONSTER:
		PathFreePool(ptGame->pMemPool, hUnit->ptPath);
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, hUnit, 0);
		MonsterStartMode(ptGame, hUnit, nX, nY, 0);
		hPathRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
		if (hPathRoom && hPathRoom->nNumClients)
			MonsterRestartAi(ptGame, hUnit);
		else
			SUnitReset(ptGame, hUnit);
		if (MonsterUnitTestFieldC(hUnit))
		{
			PathClearCollisionByType(hUnit, 1);
			PathSetCollisionPatternByUnit(hUnit, 5);
			PathSetCollisionMask(hUnit->ptPath, 32768);
		}
		break;
	case UNIT_OBJECT:
		ptObjTxt = (MISSOBJECTSTXT *)ObjTblsGetObject(hUnit->dwClassId);
		UnitInitPosition(hUnit, hRoom, nX, nY);
		if (ptObjTxt->HasCollision[hUnit->dwMode])
			UnitSetCollision(hUnit, hRoom, nX, nY);
		AddUnitToRoom(hUnit, (DUNGEONROOM *)hRoom);
		break;
	case UNIT_ITEM:
		if (hUnit->dwMode == 3)
		{
			UnitInitPosition(hUnit, hRoom, nX, nY);
			UnitSetCollision(hUnit, hRoom, nX, nY);
			AddUnitToRoom(hUnit, (DUNGEONROOM *)hRoom);
		}
		break;
	case UNIT_MISSILE:
		PathFreePool(ptGame->pMemPool, hUnit->ptPath);
		PathCreate(ptGame->pMemPool, hRoom, nX, nY, hUnit, 0);
		break;
	case UNIT_ROOMTILE:
		UnitInitPosition(hUnit, hRoom, nX, nY);
		UnitSetCollision(hUnit, hRoom, nX, nY);
		AddUnitToRoom(hUnit, (DUNGEONROOM *)hRoom);
		break;
	default:
#line 876
		D2FATAL("Illegal unit type");
	}
	if (UnitGetPathRoom(hUnit))
		UnitRoomAddToChangedList(hUnit);
	UnitSetRoomChanged(hUnit, 1);
}

void __fastcall SUnitSetClient(UNIT *ptUnit  , CLIENT *ptClient)
{
#line 892
	D2ASSERT(ptUnit);
#line 893
	D2ASSERTMSG(UnitGetType(ptUnit) == UNIT_PLAYER, "UnitGetType(hUnit) == UNIT_PLAYER");
	((PLRINFO *)UnitGetPlrInfo(ptUnit))->ptClient = ptClient;
}

CLIENT *__fastcall SUnitGetClient(UNIT *ptUnit  )
{
#line 912
	D2ASSERTMSG(UnitGetType(ptUnit) == UNIT_PLAYER, "UnitGetType(hUnit) == UNIT_PLAYER");
	return ((PLRINFO *)UnitGetPlrInfo(ptUnit))->ptClient;
}

void __fastcall SUnitReset(GAME *ptGame  , UNIT *ptUnit  )
{
#line 932
	D2ASSERT(ptUnit);
	StatsUnitClearFieldEc(ptUnit);
	SUnitMsgFreeQueue(ptUnit);
	ptUnit->dwFlags0 &= ~17;
	UnitSetRoomChanged(ptUnit, 0);
	ptUnit->dwFlags0 &= ~33792;
	ptUnit->dwFlags &= 0xFFDEE7FF;
	StatsUnitClearActiveStates(ptUnit);
	INVENTORYModeResetItems(ptGame, ptUnit);
	if (StatsTestHasOverlay(ptUnit))
		StatsUnitClearHasOverlay(ptUnit);
	if (StatsTestHasOverlay(ptUnit))
		StatsUnitClearHasOverlay(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		StatsUnitSetValue(ptUnit, 29, -1);
		ptUnit->dwFlags0 &= ~256;
		ArenaUnitClear(ptGame, ptUnit);
		break;
	case UNIT_OBJECT:
		ptUnit->dwFlags0 &= ~256;
		break;
	case UNIT_MONSTER:
		ptUnit->dwFlags0 &= ~2304;
		ptUnit->dwFlags &= ~UNITFLAG_10000;
		break;
	case UNIT_MISSILE:
		break;
	case UNIT_ITEM:
		ptUnit->dwFlags0 &= ~4096;
		ITEMSDataSetFlags(ptUnit, 32, 0);
		ITEMSDataSetFlags(ptUnit, 8192, 0);
		break;
	}
}

void __fastcall SUnitSetEvent(UNIT *ptUnit  , WORD wEvent, UNIT *hOther)
{
#line 991
	D2ASSERT(ptUnit);
	ptUnit->wEvent = wEvent;
	ptUnit->field_90 = hOther;
	UnitRoomAddToChangedList(ptUnit);
	ptUnit->dwFlags0 |= 1024;
}

void __fastcall SUnitResetAnim(UNIT *ptUnit  )
{
	BOOL bSequence;

#line 1001
	D2ASSERT(ptUnit);
	ptUnit->bAnimEvent = 0;
	bSequence = FALSE;
	if (ptUnit->eType == UNIT_PLAYER && ptUnit->dwMode == 18)
		bSequence = TRUE;
	if ((ptUnit->eType == UNIT_MONSTER && ptUnit->dwMode == 14) || bSequence)
	{
		UnitInitAnimState(ptUnit);
		UnitUpdateAnimRate(ptUnit);
		return;
	}
	ptUnit->hAnimSequence = NULL;
	ptUnit->nAnimPos = 0;
	if (ptUnit->ptPath)
		UnitUpdateAnimRate(ptUnit);
	else
		UnitSetAnimRecord(ptUnit, ptUnit->eType, ptUnit->dwClassId, ptUnit->dwMode);
	ptUnit->nAnimLength = ptUnit->ptAnimRecord->dwFrames << 8;
}

UNIT *__fastcall SUnitSpawnPreset(GAME *ptGame  , GAMEROOM *hRoom, int eType, int nClass, int nX, int nY, DWORD dwMode, DWORD dwUnused)
{
	UNIT *hUnit;
	ITEMCREATE tCreate;
	int i;

	hUnit = NULL;
	switch (eType)
	{
	case UNIT_MONSTER:
		hUnit = MonsterSpawnClass(ptGame, hRoom, nClass, nX, nY, dwMode);
		if (hUnit)
			hUnit->dwFlags0 |= 50331648;
		return hUnit;
	case UNIT_OBJECT:
		if (nClass > OBJECT_PRESET_INVALID)
		{
			hUnit = ObjectPresetCreate(ptGame, hRoom, nClass, nX, nY, dwMode);
			if (hUnit)
				hUnit->dwFlags0 |= 50331648;
			return hUnit;
		}
		if (nClass == OBJECT_PRESET_INVALID)
		{
			ErrorManagerLog(" could not place object due to invalid preset data\n");
			return NULL;
		}
	default:
		hUnit = SUnitCreate(eType, nClass, nX, nY, ptGame, hRoom, 1, dwMode, 0);
		if (eType == UNIT_ITEM)
		{
			if (!hUnit)
				return hUnit;
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.dwQuality = 2;
			tCreate.nLevel = DungeonRoomGetLevelId(hRoom);
			ITEMSInitStats(ptGame, &hUnit, &tCreate);
		}
		break;
	}
	if (hUnit)
		hUnit->dwFlags0 |= 50331648;
	return hUnit;
}

void __fastcall SUnitSpawnRoomPreset(GAME *ptGame, GAMEROOM *hRoom, PRESETUNIT *ptPreset)
{
	GAMERECT atRects[2] = { 0 };
	UNIT *hUnit;
	DWORD *pPathCell;
	int nX;
	int nY;

	DungeonRoomCopyRects(hRoom, atRects);
	nX = ptPreset->nX + atRects[0].nX;
	nY = ptPreset->nY + atRects[0].nY;
	hUnit = SUnitSpawnPreset(ptGame, hRoom, ptPreset->nUnitType, ptPreset->nClassId, nX, nY, ptPreset->nMode, 0);
	if (!hUnit)
		return;
	if (ptPreset->nUnitType == UNIT_MONSTER)
	{
		void **ppPath = (void **)&ptPreset->ptPath;
		pPathCell = (DWORD *)AiGetCell(hUnit);
		if (*ppPath)
			PresetInfoDetachFirstDword((PRESETINFO *)ppPath, pPathCell);
	}
	else if (ptPreset->nUnitType == UNIT_OBJECT)
		QuestsObjectPreset(ptGame, hUnit, ptPreset->ptPath);
}

void __fastcall SUnitSpawnRoomPresets(GAME *ptGame  , GAMEROOM *hRoom)
{
	PRESETUNIT *ptFirst;
	PRESETUNIT *ptPreset;

#line 1209
	D2ASSERT(ptGame);
	ptFirst = (PRESETUNIT *)DungeonRoomGetPresetUnits(hRoom);
	for (ptPreset = ptFirst; ptPreset; ptPreset = ptPreset->ptNext)
	{
		if (ptPreset->nUnitType == UNIT_MONSTER || (ptPreset->dwFlags & 1))
			continue;
		SUnitSpawnRoomPreset(ptGame, hRoom, ptPreset);
	}
	for (ptPreset = ptFirst; ptPreset; ptPreset = ptPreset->ptNext)
	{
		if (ptPreset->nUnitType != UNIT_MONSTER || (ptPreset->dwFlags & 1))
			continue;
		SUnitSpawnRoomPreset(ptGame, hRoom, ptPreset);
	}
}

void __fastcall SUnitUpdateTarget(GAME *ptGame  , UNIT *hUnit  )
{
	PATH *hPath;
	DWORD dwTargetType;
	DWORD dwTargetId;
	UNIT *hTarget;

#line 1242
	D2ASSERT(hUnit);
#line 1243
	D2ASSERT(ptGame);
	hPath = hUnit->ptPath;
#line 1246
	D2ASSERT(hPath);
	if (!PathGetTarget(hPath))
		return;
	PathGetTargetSnapshot(hPath, &dwTargetType, &dwTargetId);
	hTarget = SUnitFind(ptGame, dwTargetType, dwTargetId);
	if (hTarget != (UNIT *)PathGetTarget(hPath))
		PathSetTarget(hPath, 0);
	if (hTarget && hTarget->eType == UNIT_ITEM && (hTarget->dwMode == 2 || hTarget->dwMode == 1))
		PathSetTarget(hPath, 0);
}

UNIT *__stdcall SUnitGetTarget(GAME *ptGame  , UNIT *hUnit  )
{
	PATH *ptPath;

	SUnitUpdateTarget(ptGame, hUnit);
	ptPath = hUnit->ptPath;
	return (UNIT *)PathGetTarget(ptPath);
}

int __fastcall SUnitStepAnim(GAME *ptGame  , UNIT *hUnit  )
{
	int nRet;

#line 1283
	D2ASSERT(ptGame);
	SUnitUpdateTarget(ptGame, hUnit);
	nRet = StepUnitWalk(hUnit, 1024) ? 1 : 2;
	if (UnitGetRoomChanged(hUnit))
		SUnitUpdateClients(ptGame, hUnit, NULL);
	return nRet;
}

void __fastcall SUnitSetMode(GAME *ptGame  , UNIT *hUnit  , DWORD dwMode)
{
	SUnitDmgFreeHeld(ptGame, hUnit);
	UnitSetMode(hUnit, dwMode);
}

void __fastcall SUnitLinkPortals(UNIT *ptFirst  , UNIT *ptSecond )
{
	GAMERECT atRects[2];
	GAMEROOM *hRoom;

#line 1320
	D2ASSERT(ptFirst);
#line 1322
	D2ASSERT(ptSecond);
	OBJDATA(ptFirst)->nLinkedX = UnitGetX(ptSecond);
	OBJDATA(ptFirst)->nLinkedY = UnitGetY(ptSecond);
	OBJDATA(ptSecond)->nLinkedX = UnitGetX(ptFirst);
	OBJDATA(ptSecond)->nLinkedY = UnitGetY(ptFirst);
	hRoom = (GAMEROOM *)UnitGetPathRoom(ptSecond);
	if (hRoom)
	{
		DungeonRoomCopyRects(hRoom, atRects);
		OBJDATA(ptFirst)->nTargetX = atRects[1].nX;
		OBJDATA(ptFirst)->nTargetY = atRects[1].nY;
	}
	hRoom = (GAMEROOM *)UnitGetPathRoom(ptFirst);
	if (hRoom)
	{
		DungeonRoomCopyRects(hRoom, atRects);
		OBJDATA(ptSecond)->nTargetX = atRects[1].nX;
		OBJDATA(ptSecond)->nTargetY = atRects[1].nY;
	}
}

UNIT *__fastcall SUnitGetPortalTarget(GAME *ptGame  , UNIT *ptPortal )
{
	DWORD dwAct;
	int nX;
	int nY;
	BYTE bLevel;
	GAMEROOM *hRoom;

#line 1375
	D2ASSERT(ptPortal);
	bLevel = OBJDATA(ptPortal)->field_04;
	dwAct = DrlgGetActNum(bLevel);
	nX = OBJDATA(ptPortal)->nTargetX;
	nY = OBJDATA(ptPortal)->nTargetY;
	if (!DungeonActFindRoomByPoint(ptGame->ptAct[dwAct], nX, nY))
	{
		hRoom = (GAMEROOM *)DungeonActGetLevelRoom(ptGame->ptAct[dwAct], nX, nY);
		if (hRoom)
			GameRespawnRoom(ptGame, hRoom);
	}
	return SUnitFind(ptGame, ptPortal->dwLinkedUnitType, ptPortal->dwLinkedUnitId);
}

UNIT *__fastcall SUnitIterate(GAME *ptGame  , DWORD eType, void *pArg, PFNSUNITITERATE pfnIterate  )
{
	UNIT **pptList;
	UNIT *ptUnit;
	int i;

#line 1415
	D2ASSERT(ptGame);
#line 1416
	D2ASSERT(pfnIterate);
	if (eType == UNIT_PLAYER)
		pptList = ptGame->pUnitList[UNIT_PLAYER];
	else if (eType == UNIT_MONSTER)
		pptList = ptGame->pUnitList[UNIT_MONSTER];
	else
		return NULL;
#line 1436
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnIterate), "pfnIterate");
	for (i = 0; i < NUM_UNITBUCKETS; pptList++, i++)
	{
		for (ptUnit = *pptList; ptUnit; ptUnit = SUnitGetNextInList(ptUnit))
		{
			if (!StatsGetState(ptUnit, UNITFLAG_7) && pfnIterate(ptGame, ptUnit, pArg) == 1)
				return ptUnit;
		}
	}
	return NULL;
}

void __fastcall SUnitForEachPlayer(GAME *ptGame  , PFNSUNITCALLBACK pfnIterate , void *pArg)
{
	UNIT *ptUnit;
	UNIT **pptList;
	int i;

	pptList = ptGame->pUnitList[UNIT_PLAYER];
#line 1467
	D2ASSERT(ptGame && pfnIterate);
	for (i = 0; i < NUM_UNITBUCKETS; pptList++, i++)
	{
		for (ptUnit = *pptList; ptUnit; ptUnit = SUnitGetNextInList(ptUnit))
		{
			if (!StatsGetState(ptUnit, UNITFLAG_7))
				pfnIterate(ptGame, ptUnit, pArg);
		}
	}
}

void __fastcall UnitSetEventList(UNIT *ptUnit  , struct EVENT **phEvents)
{
#line 1491
	D2ASSERT(ptUnit);
	ptUnit->hUnitEvents = phEvents;
}

struct EVENT **__fastcall UnitGetEventList(UNIT *ptUnit  )
{
#line 1499
	D2ASSERT(ptUnit);
	return ptUnit->hUnitEvents;
}

void __fastcall SUnitClearModeEvents(GAME *ptGame  , UNIT *hUnit  )
{
	EventRemoveByType(ptGame, hUnit, EVENT_MODE_FRAME);
	EventRemoveByType(ptGame, hUnit, EVENT_MODE_END);
}

void __fastcall SUnitScheduleModeEvents(GAME *ptGame  , UNIT *hUnit  )
{
	struct UNITANIMREC *ptAnimRec;
	int nEventFrame;
	int nPos;
	int nPrevPos;
	int nNextPos;
	int nAnimRate;
	int nAnimLength;
	int nLastFrame;
	int nAnimFrame;
	int nEvent;

	nEventFrame = ptGame->nFrame;
	nPos = UnitGetWClassModeValue(hUnit) << 8;
	nPrevPos = nPos;
	if (hUnit->hAnimSequence)
	{
		nAnimRate = hUnit->nSeqRate;
		nAnimLength = hUnit->nSeqLength;
	}
	else
	{
		nAnimRate = hUnit->nAnimRate;
		nAnimLength = hUnit->nAnimLength;
	}
#line 1534
	D2ASSERT(nAnimRate);
	ptAnimRec = hUnit->ptAnimRecord;
	nLastFrame = -1;
	nNextPos = nAnimRate + nPos;
	while (nNextPos < nAnimLength)
	{
		for (nAnimFrame = nPrevPos >> 8; nAnimFrame <= nPos >> 8 && nAnimFrame < 144; nAnimFrame++)
		{
			if (hUnit->hAnimSequence)
				TokTblsGetFrameClass(hUnit->hAnimSequence, nAnimFrame << 8, (DWORD *)&nEvent);
			else
				nEvent = ptAnimRec->abFrameEvents[nAnimFrame];
			if (nEvent && nLastFrame != nAnimFrame && nEvent > 0 && nEvent <= 4)
			{
				nLastFrame = nAnimFrame;
				if (nEventFrame == ptGame->nFrame)
					nEventFrame++;
				EventAdd(ptGame, hUnit, EVENT_MODE_FRAME, nEventFrame);
			}
		}
		nPrevPos = nPos;
		nPos += nAnimRate;
		nEventFrame++;
		nNextPos = nAnimRate + nPos;
	}
	if (nEventFrame == ptGame->nFrame)
		nEventFrame++;
	EventAdd(ptGame, hUnit, EVENT_MODE_END, nEventFrame);
}

void __fastcall SUnitSetStandingEvent(GAME *ptGame  , UNIT *hUnit  )
{
	EventRemoveByType(ptGame, hUnit, EVENT_MODE_FRAME);
	EventAddPersistent(ptGame, hUnit, EVENT_MODE_FRAME);
}

void __fastcall SUnitGetInfo(UNIT *ptUnit  , GAMEUNITINFO *ptInfo  )
{
	PLRINFO *ptPlrInfo;

#line 1601
	D2ASSERT(ptInfo);
#line 1602
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_PLAYER && (ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(ptUnit)) != NULL)
		strcpy(ptInfo->szDesc, ptPlrInfo->szName);
	else
		ptInfo->szDesc[0] = 0;
	ptInfo->eType = ptUnit->eType;
	ptInfo->dwClassId = ptUnit->dwClassId;
	ptInfo->dwUnitId = ptUnit->dwId;
	ptInfo->dwMode = ptUnit->dwMode;
	ptInfo->dwX = UnitGetX(ptUnit);
	ptInfo->dwY = UnitGetY(ptUnit);
	ptInfo->dwLinkedUnitType = ptUnit->dwLinkedUnitType;
	ptInfo->dwLinkedUnitId = ptUnit->dwLinkedUnitId;
}

UNIT *__fastcall SUnitGetInteractUnit(GAME *ptGame  , UNIT *hUnit  )
{
	if (!hUnit->field_8c)
		return NULL;
	return SUnitFind(ptGame, hUnit->field_88, hUnit->field_84);
}

void __fastcall SUnitFreeInventory(GAME *ptGame  , UNIT *hUnit  )
{
	INVENTORY *hInventory;
	INVLISTNODE *hNode;
	INVLISTNODE *hNext;
	UNIT *hItem;
	UNIT *hRemovedItem;

#line 1645
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = (INVLISTNODE *)INVENTORYNodeGetNext(hNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(hNode);
#line 1656
		D2ASSERT(hItem);
		if (INVENTORYNodeGetCategory(hNode) == INVNODE_EQUIPPED || ITEMSTestCharmActive(hItem, hUnit))
			ITEMSModeRemoveEffects(ptGame, hItem, hUnit, FALSE, TRUE);
		hRemovedItem = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 1667
		D2ASSERT(hRemovedItem);
		SUnitFree(ptGame, hItem);
	}
}

GAME *__fastcall SUnitGetGame(UNIT *hUnit  )
{
#line 1679
	D2ASSERT(hUnit);
	return hUnit->field_a0;
}

void __fastcall SUnitSetPetId(UNIT *hUnit  , DWORD dwValue)
{
#line 1688
	D2ASSERT(hUnit);
	((PLRINFO *)hUnit->uTypeData)->dwPetId = dwValue;
}

DWORD __fastcall SUnitGetPetId(UNIT *hUnit  )
{
#line 1698
	D2ASSERT(hUnit);
	return ((PLRINFO *)hUnit->uTypeData)->dwPetId;
}

void __fastcall SUnitSetObjectFlags(UNIT *hUnit  , BYTE bValue)
{
#line 1709
	D2ASSERT(hUnit);
	hUnit->field_98 = bValue;
}

BYTE __fastcall SUnitGetObjectFlags(UNIT *hUnit  )
{
#line 1718
	D2ASSERT(hUnit);
	return hUnit->field_98;
}

BOOL __stdcall SUnitGetInteract(UNIT *hUnit  , DWORD *pdwType, DWORD *pdwUnitId)
{
	*pdwUnitId = hUnit->field_84;
	*pdwType = hUnit->field_88;
	return hUnit->field_8c;
}

void __stdcall SUnitSetInteract(UNIT *hUnit  , DWORD dwType, DWORD dwUnitId)
{
	char szMessage[80];
	PLRINFO *ptPlrInfo;

	if (hUnit->field_8c)
	{
		if (hUnit->eType == UNIT_PLAYER && (ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit)) != NULL)
			sprintf(szMessage, "Player %s attempted to operate while busy\n", ptPlrInfo->szName);
		return;
	}
	hUnit->field_84 = dwUnitId;
	hUnit->field_88 = dwType;
	hUnit->field_8c = 1;
}

UNIT *__stdcall SUnitResetInteract(UNIT *hUnit  )
{
	hUnit->field_84 = (DWORD)-1;
	hUnit->field_88 = NUM_UNITTYPE;
	hUnit->field_8c = 0;
	return hUnit;
}

BOOL __fastcall SUnitIsDead(UNIT *hUnit  )
{
	DWORD dwMode;

#line 1812
	D2ASSERT(hUnit);
	if (hUnit->dwFlags0 & UNITFLAG_10000)
		return TRUE;
	dwMode = hUnit->dwMode;
	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		if (dwMode && dwMode != PLRMODE_DEAD)
			return FALSE;
		break;
	case UNIT_MONSTER:
		if (dwMode && dwMode != MONMODE_DEAD)
			return FALSE;
		break;
	}
	return TRUE;
}

BOOL __fastcall SUnitIsHostile(GAME *ptGame  , UNIT *hUnit , UNIT *hOther)
{
	UNIT *hOwner;

	if (hUnit->eType == UNIT_MONSTER && (hOwner = AiGetOwner(hUnit)) != NULL)
		hUnit = hOwner;
	if (hOther->eType == UNIT_MONSTER && (hOwner = AiGetOwner(hOther)) != NULL)
		hOther = hOwner;
	if (hUnit == hOther)
		return FALSE;
	if (hUnit->eType == UNIT_PLAYER && hOther->eType == UNIT_PLAYER)
		return PlayerListTestFlag(hUnit, hOther, PLAYERLIST_HOSTILE);
	return !StatsUnitsTestSameAlignment(hUnit, hOther);
}

BOOL __fastcall SUnitIsTargetPet(GAME *ptGame  , UNIT *hUnit , UNIT *hOther, int nSkill)
{
	DWORD dwOwnerId;
	DWORD dwOwnerType;

	if (!hUnit || !hOther)
		return FALSE;
	if (hUnit->eType != UNIT_PLAYER && hOther->eType != UNIT_MONSTER)
		return FALSE;
	if (!((SKILLSTXT *)DataTblsGetSkill(nSkill))->TargetPet)
		return FALSE;
	AiGetOwnerId(hOther, &dwOwnerId, &dwOwnerType);
	if (dwOwnerType != UNIT_PLAYER || dwOwnerId != hUnit->dwId)
		return FALSE;
	return TRUE;
}

BOOL __fastcall SUnitIsTargetAlly(GAME *ptGame  , UNIT *hUnit , UNIT *hOther, int nSkill)
{
	DWORD dwType;
	DWORD dwUnitId;
	WORD wParty;

	if (!hUnit || !hOther || hUnit->eType != UNIT_PLAYER)
		return FALSE;
	dwType = hOther->eType;
	if (dwType != UNIT_PLAYER && dwType != UNIT_MONSTER)
		return FALSE;
	if (!((SKILLSTXT *)DataTblsGetSkill(nSkill))->TargetAlly)
		return FALSE;
	dwUnitId = hOther->dwId;
	if (dwType == UNIT_MONSTER)
	{
		AiGetOwnerId(hOther, &dwUnitId, &dwType);
		if (dwUnitId == (DWORD)-1 || dwType != UNIT_PLAYER)
			return FALSE;
	}
	wParty = SUnitGetParty(hUnit);
	if (wParty == PARTY_NONE)
		return FALSE;
	hOther = SUnitFind(ptGame, dwType, dwUnitId);
	if (!hOther)
		return FALSE;
	return wParty == SUnitGetParty(hOther);
}

BOOL __fastcall SUnitIsAlly(GAME *ptGame  , UNIT *hUnit , UNIT *hOther)
{
	UNIT *hOwner;
	DWORD wParty;
	DWORD wOtherParty;

	if (hUnit->eType == UNIT_MONSTER && (hOwner = AiGetOwner(hUnit)) != NULL)
		hUnit = hOwner;
	if (hOther->eType == UNIT_MONSTER && (hOwner = AiGetOwner(hOther)) != NULL)
		hOther = hOwner;
	if (hUnit == hOther)
		return TRUE;
	if (hUnit->eType == UNIT_PLAYER && hOther->eType == UNIT_PLAYER)
	{
		wParty = SUnitGetParty(hUnit);
		wOtherParty = SUnitGetParty(hOther);
		return wParty == wOtherParty && wOtherParty != PARTY_NONE;
	}
	return StatsUnitsTestSameAlignment(hUnit, hOther);
}

void __fastcall SUnitSetAlignment(UNIT *hUnit  , BYTE bAlignNew, BOOL fRegion)
{
	STATLIST *hList;
	int eAlignOld;
	int eAlignNew  ;
	GAMEROOM *hRoom;

	eAlignNew = bAlignNew;
	eAlignOld = ALIGNMENT_UNSET;
	if (!hUnit)
		return;
#line 2098
	D2ASSERT(eAlignNew < NUM_ALIGNMENT);
	if (UnitGetClass(hUnit) != MONSTERCLASS_HYDRA1 && UnitGetClass(hUnit) != MONSTERCLASS_HYDRA2 && UnitGetClass(hUnit) != MONSTERCLASS_HYDRA3 && eAlignNew == ALIGNMENT_BAD && UnitTestFlag(hUnit, (DWORD)UNIT_MASK_PET))
		return;
	hList = (STATLIST *)StatsFindListByState(hUnit, STATE_ALIGNMENT);
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(hUnit->pMemPool, 0, 0, hUnit->eType, hUnit->dwId);
#line 2123
		D2WARN(hList);
		if (hList)
		{
			StatsSetListState(hList, STATE_ALIGNMENT);
			StatsUnitLinkList(hUnit, hList);
			StatsUnitSetActiveStateBit(hUnit, STATE_ALIGNMENT, TRUE);
		}
	}
	else
		eAlignOld = (int)StatsListGetValueA(hList, STAT_ALIGNMENT);
	StatsListSetValueB(hList, STAT_ALIGNMENT, eAlignNew);
	StatsUnitSetActiveStateValue(hUnit, STATE_ALIGNMENT, TRUE);
	if (hUnit->eType != UNIT_MONSTER || !hUnit->field_a0)
		return;
	if (fRegion)
		MonsterRegionModeChange((DWORD *)&hUnit->field_a0->pMonRegions, hUnit, eAlignOld, eAlignNew);
	if (eAlignOld == eAlignNew)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	if (!eAlignNew)
		DungeonRoomIncPlayerUnits((DUNGEONROOM *)hRoom);
	else if (!eAlignOld)
		DungeonRoomDecPlayerUnits((DUNGEONROOM *)hRoom);
	if (!MonsterUnitTestFieldC(hUnit))
		PathResetCollisionPattern(hUnit);
}

void __fastcall SUnitSetStateEndLinked(UNIT *hUnit  , BOOL bSet)
{
	DAMAGE tDamage;
	GAME *ptGame;
	UNIT *hOwner;
	int i;

	StatsUnitSetActiveStateBit(hUnit, STATE_36, bSet);
	if (!bSet && StatsGetState(hUnit, STATE_5C))
	{
		StatsUnitSetActiveStateBit(hUnit, STATE_5C, bSet);
		ptGame = SUnitGetGame(hUnit);
		if ((hUnit->dwFlags & UNITFLAG_OWNED) && (hOwner = SUnitFind(ptGame, hUnit->dwLastAttackerType, hUnit->dwLastAttackerId)) != NULL)
		{
			memset(&tDamage, 0, sizeof(tDamage));
			tDamage.wFlags |= 2;
			SUnitDmgReact(ptGame, hOwner, hUnit, &tDamage);
		}
		else
			SUnitDmgKill(ptGame, hUnit, NULL, 1);
	}
	if (hUnit->eType == UNIT_MONSTER)
		EventRemoveByType(SUnitGetGame(hUnit), hUnit, EVENT_TYPE_2);
}

BOOL __fastcall SUnitMoveToRoom(GAME *ptGame  , UNIT *hUnit , GAMEROOM *hRoom, int nX, int nY, BOOL bExact, BOOL bTeleported)
{
	GAMEROOM *hUnitRoom;
	PATH *hPath;
	GAMECOORD tPoint;
	GAMERECT atRects[2];
	CLIENT *ptClient;
	PLRINFO *ptInfo;
	BYTE bTrail;

#line 2176
	D2ASSERT(hUnit);
	hUnitRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	hPath = hUnit->ptPath;
#line 2180
	D2ASSERT(hPath);
	tPoint.dwX = nX;
	tPoint.dwY = nY;
	if (!hRoom)
	{
		hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, tPoint.dwX, tPoint.dwY);
		if (!hRoom)
		{
			hRoom = (GAMEROOM *)DungeonFindRoomGame(hUnitRoom, tPoint.dwX, tPoint.dwY);
			if (!hRoom)
				return FALSE;
		}
	}
	if (!bExact)
		hRoom = (GAMEROOM *)CollisnFindSpawnPointNear(hRoom, (COLPOINT *)&tPoint, UnitGetSizeX(hUnit), 7177, 0);
	if (!hRoom)
		return FALSE;
	if (!StepTeleportUnit(hPath, hUnit, hRoom, tPoint.dwX, tPoint.dwY))
		return FALSE;
	if (hUnit->eType == UNIT_PLAYER)
	{
		ptClient = SUnitGetClient(hUnit);
		DungeonRoomCopyRects(hRoom, atRects);
		SCmdSendRoom(ptClient, DungeonRoomGetLevelId(hRoom), (WORD)atRects[1].nX, (WORD)atRects[1].nY);
		if (bTeleported)
		{
			UnitRoomAddToChangedList(hUnit);
			hUnit->dwFlags |= UNITFLAG_TELEPORTED;
		}
		else
		{
			UnitRoomAddToChangedList(hUnit);
			hUnit->dwFlags |= UNITFLAG_10000;
		}
		SUnitUpdateClients(ptGame, hUnit, NULL);
		ptInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
		bTrail = ptInfo->bTrail;
		ptInfo->tWarp.nX = tPoint.dwX;
		ptInfo->tWarp.nY = tPoint.dwY;
		ptInfo->dwTrailTick = GetTickCount();
		ptInfo->atTrail[bTrail].nX = tPoint.dwX;
		ptInfo->atTrail[bTrail].nY = tPoint.dwY;
		ptInfo->bTrail++;
		if (ptInfo->bTrail >= PLR_TRAIL_POINTS)
			ptInfo->bTrail = 0;
		PlayerPetsWarp(ptGame, hUnit, tPoint.dwX, tPoint.dwY);
		return TRUE;
	}
	if (bTeleported)
	{
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags |= UNITFLAG_TELEPORTED;
	}
	else
	{
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags |= UNITFLAG_10000;
	}
	SUnitUpdateClients(ptGame, hUnit, NULL);
	return TRUE;
}

WORD __fastcall SUnitGetParty(UNIT *hUnit  )
{
	if (hUnit && hUnit->field_a0 && hUnit->eType == UNIT_PLAYER)
		return PartyGetId(hUnit->field_a0, hUnit);
	return PARTY_NONE;
}
