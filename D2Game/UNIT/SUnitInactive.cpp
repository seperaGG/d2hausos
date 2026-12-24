#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\UNIT\\SUnitInactive.cpp"
#include "../D2game.h"
#include "../AI/AiThink.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/Objects.h"
#include "../PLAYER/PlayerPets.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a4q2.h"
#include "SUnit.h"
#include "../AI/AiGeneral.h"
#include "../GUILDS/Guilds.h"
#include "SUnitInactive.h"

#define UNIT_OBJECT				2
#define UNIT_ITEM				4
#define UNIT_ROOMTILE			5

#define PMODE_DEAD				17

#define TARGET_LISTNO_MAX_REGULAR	8
#define TARGET_LISTNO_NULL		11
#define TARGET_LISTNO_9			9
#define UnitGetTargetListNo(hUnit)	((hUnit)->nTargetListNo)

#define ALIGNMENT_0				0
#define ALIGNMENT_NEUTRAL		1
#define ALIGNMENT_BAD			2

#define MAXIMUM_ATTACHED_ITEMS	4
#define NUM_UNIQUEMODS			9

#define STAT_MAXLIFE			7
#define STAT_LIFE				6
#define STAT_EXPERIENCE			13
#define STAT_GOLD				14
#define STAT_QUANTITY			70
#define STAT_DURABILITY			72
#define STAT_MAXDURABILITY		73

#define ITEMTYPE_GOLD			4
#define ITEMTYPE_EAR			7
#define ITEMFLAG_SOCKETED		2048

#define IM_UNIQUE				1
#define IM_FIELD0C				2
#define IM_DEAD					4
#define IM_AIFLAG1				8
#define IM_AIFLAG2				16
#define IM_MINION				32
#define IM_NOCOUNT				64
#define IM_ALIGN1				128
#define IM_ALIGN0				256
#define IM_ALIGN2				512
#define IM_INLIST				1024

#define UNITFLAG0_10			16
#define UNITFLAG0_0200			512
#define UNITFLAG0_KEEP			33554432
#define UNITFLAG0_20000			131072
#define UNITFLAG0_4000000		67108864
#define UNITFLAG0_RESPAWNED		50331648
#define UNIT_MASK_PET			0x80000000
#define UNITFLAG_HELD			256
#define UNITFLAG_200			512

#define UNITFLAG_7				7
#define EVENT_1					1
#define EVENT_REGENERATE		2
#define EVENT_5					5

#define LEVEL_6C				108
#define MONCLASS_F3				243
#define MONCLASS_10B			267
#define MONCLASS_137			311
#define MONCLASS_138			312
#define MONCLASS_16B			363
#define MONCLASS_16C			364
#define OBJCLASS_3B				59
#define OBJCLASS_3C				60
#define OBJCLASS_64				100
#define UNIQUE_FIRSTSUPER		65469
#define SUPERUNIQUE_6			6
#define AISTATE_A				10

#define SPAWNFLAGS				98
#define SPAWNFLAGS_NOCOUNT		106
#define SPAWNFLAG_FLYING		128
#define SPAWN_RADIUS_NONE		(-1)
#define SPAWN_RADIUS			5
#define FREEAREA_PATTERN		15361

#define FRAMES_LIFEBACK			7500
#define FRAMES_ITEMKEPT			22500
#define FRAMES_GOODITEMKEPT		90000
#define ITEMQUALITY_4			4
#define ITEMQUALITY_7			7

struct INACTIVEITEM
{
 	struct INACTIVEITEM	*ptNext;
 	int			nFrame;
 	DWORD		dwOwnerId;
 	WORD		wSize;
 	BYTE		abData[1024];
};
typedef struct INACTIVEITEM INACTIVEITEM;

struct INACTIVEMONSTER
{
 	int			nX;
 	int			nY;
 	DWORD		dwClassId;
 	DWORD		dwUnitId;
 	DWORD		dwUnitFlags0;
 	DWORD		dwUnitFlags;
 	DWORD		dwFlags;
 	DWORD		dwOwnerId;
 	AIMINION	*pAiList;
 	DWORD		dwAiCell;
 	int			nAiKind;

 	DWORD		dwRegionLevel;
 	WORD		wUniqueId;
 	BYTE		unobserved_32[2];
 	int			aeMods[NUM_UNIQUEMODS];
 	int			nExperience;
 	int			nMaxLife;
 	int			nLife;
 	DWORD		field_64;
 	DWORD		dwAiArg2;
 	int			nFrame;
 	struct INACTIVEMONSTER	*ptNext;
};
typedef struct INACTIVEMONSTER INACTIVEMONSTER;

struct INACTIVEUNIT
{
 	int			nX;
 	int			nY;
 	DWORD		eType;
 	DWORD		dwClassId;
 	DWORD		nMode;
 	int			nFrame;
 	DWORD		dwUnitFlags0;
 	DWORD		dwUnitFlags;
 	DWORD		field_20;
 	DWORD		field_24;
 	BYTE		bField28;
 	BYTE		unobserved_29[3];
 	DWORD		dwDropItemCode;
 	struct INACTIVEUNIT	*ptNext;
};
typedef struct INACTIVEUNIT INACTIVEUNIT;

struct INACTIVENODE
{
 	int			nX;
 	int			nY;
 	INACTIVEITEM	*ptItems;
 	INACTIVEMONSTER	*ptMonsters;
 	INACTIVEUNIT	*ptUnits;
 	struct INACTIVENODE	*ptNext;
};
typedef struct INACTIVENODE INACTIVENODE;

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

BOOL __fastcall PlayerPetsInactivate(GAME *ptGame, UNIT *hPlayer, UNIT *hPet);
UNIT *__fastcall ITEMSCreateFromBuffer(GAME *ptGame, GAMEROOM *hRoom, BYTE *pbData, int nSize, BOOL fSave, ITEMBRIEF *ptBrief, int *pnUsed, int nVersion);

#define MONDATA(hUnit)	((MONSTERDATA *)(hUnit)->uTypeData)

static DWORD sgdwInactiveMarker = 0xDEADDEAD;
static DWORD sgdwInactiveFlagA = 1;
static DWORD sgdwInactiveFlagB = 2;

void __fastcall SUnitInactiveSaveAi(GAME *ptGame, UNIT *hUnit, INACTIVEMONSTER *ptRecord);

static void SUnitInactiveFreeMonster(GAME *ptGame, INACTIVEMONSTER *ptRecord)
{
	if (ptRecord->dwAiCell)
		PresetFileListFree(ptGame->pMemPool, (PRESETFILELIST *)ptRecord->dwAiCell);
#line 165
	D2FREEPOOL(ptGame->pMemPool, ptRecord);
}

static __inline INACTIVENODE *SUnitInactiveRoomNode(GAME *ptGame, GAMEROOM *hRoom, BOOL fCreate)
{
	GAMERECT atRect[2];
	DWORD dwAct;

	DungeonRoomCopyRects(hRoom, atRect);
	dwAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	return SUnitInactiveFindNode(ptGame, dwAct, atRect[0].nX, atRect[0].nY, fCreate);
}

static void SUnitInactiveTakeNode(GAME *ptGame, GAMEROOM *hRoom, INACTIVEITEM **ppItems, INACTIVEUNIT **ppUnits)
{
	GAMERECT atRect[2];
	INACTIVENODE *ptNode;
	INACTIVENODE *ptPrev;
	DWORD dwAct;

	*ppUnits = NULL;
	*ppItems = NULL;
	dwAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	DungeonRoomCopyRects(hRoom, atRect);
	ptPrev = NULL;
	for (ptNode = ptGame->ptInactive[dwAct]; ptNode; ptNode = ptNode->ptNext)
	{
		if (atRect[0].nX > ptNode->nX)
			goto done;
		if (atRect[0].nX == ptNode->nX && atRect[0].nY == ptNode->nY)
			break;
		ptPrev = ptNode;
	}
	if (ptNode)
	{
		if (ptPrev)
			ptPrev->ptNext = ptNode->ptNext;
		else
			ptGame->ptInactive[dwAct] = ptNode->ptNext;
		*ppUnits = ptNode->ptUnits;
		*ppItems = ptNode->ptItems;
#line 207
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
done:
	;
}

static int ObjChargesRegained(int nFrames, int nFrameDelta)
{
	int nCount;

	nCount = nFrames / nFrameDelta;
	if (nCount >= 1)
		nCount = 1;
	return nCount;
}

static int SUnitInactiveAlignment(DWORD dwFlags)
{
	int eAlign;

	eAlign = ALIGNMENT_BAD;
	if (dwFlags & IM_ALIGN0)
		eAlign = ALIGNMENT_0;
	if (dwFlags & IM_ALIGN1)
		eAlign = ALIGNMENT_NEUTRAL;
	return eAlign;
}

#define ObjSetCharges(hUnit, bCharges)	{ D2ASSERT(hUnit); OBJDATA(hUnit)->field_04 = (bCharges); }

static void SUnitInactiveSaveUnit(GAME *ptGame, UNIT *hUnit)
{
	GAMERECT atRect[2];
	GAMEROOM *hRoom;
	INACTIVENODE *ptNode;
	INACTIVENODE *ptPrev;
	INACTIVENODE *ptNew;
	INACTIVEUNIT *ptRecord;
	MISSOBJECTSTXT *ptObj;
	DWORD eType;
	DWORD bAct;
	int i;
	INACTIVEITEM tItem;
	INACTIVEITEM *ptItem;
	int nSize;
	INVENTORY *ptInventory;
	INVLISTNODE *ptInvNode;
	INVLISTNODE *ptNextNode;
	UNIT *hGem;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	DungeonRoomCopyRects(hRoom, atRect);
	ptNode = ptGame->ptInactive[bAct];
	ptPrev = NULL;
	for (; ptNode; ptNode = ptNode->ptNext)
	{
		if (atRect[0].nX == ptNode->nX && atRect[0].nY == ptNode->nY)
			break;
		if (atRect[0].nX > ptNode->nX)
			break;
		ptPrev = ptNode;
	}
	if (!ptNode || atRect[0].nX > ptNode->nX)
	{
#line 701
		ptNew = (INACTIVENODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(INACTIVENODE));
		for (i = 0; i < (int)(sizeof(INACTIVENODE) / sizeof(DWORD)); i++)
			((DWORD *)ptNew)[i] = 0;
		ptNew->nX = atRect[0].nX;
		ptNew->nY = atRect[0].nY;
		ptNew->ptNext = ptNode;
		if (ptPrev)
			ptPrev->ptNext = ptNew;
		else
			ptGame->ptInactive[bAct] = ptNew;
		ptNode = ptNew;
	}
	eType = hUnit->eType;
	if (eType == UNIT_ITEM)
	{
		tItem.dwOwnerId = ITEMSDataGetOwnerId(hUnit);
		tItem.ptNext = NULL;
		tItem.wSize = (WORD)ITEMSPackItem(hUnit, tItem.abData, sizeof(tItem.abData), TRUE, TRUE, FALSE);
		if (ITEMSGetTypeQuest(hUnit))
			tItem.nFrame = 0;
		else if (ITEMSTestModTypeMagicOrAbove(hUnit))
			tItem.nFrame = ptGame->nFrame + FRAMES_GOODITEMKEPT;
		else
			tItem.nFrame = ptGame->nFrame + FRAMES_ITEMKEPT;
		nSize = tItem.wSize + 15;
#line 544
		ptItem = (INACTIVEITEM *)D2ALLOCPOOL(ptGame->pMemPool, nSize);
		memcpy(ptItem, &tItem, nSize);
		if (ITEMSGetTypeHasInv(hUnit))
		{
			ptInventory = hUnit->ptInventory;
			if (ptInventory)
			{
				for (ptInvNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(ptInventory); ptInvNode; ptInvNode = ptNextNode)
				{
					ptNextNode = (INVLISTNODE *)INVENTORYNodeGetNext(ptInvNode);
					hGem = (UNIT *)INVENTORYNodeGetKeyA(ptInvNode);
					INVENTORYRemoveItem(ptInventory, hGem);
					SUnitFree(ptGame, hGem);
				}
			}
		}
		SUnitFree(ptGame, hUnit);
		ptItem->ptNext = ptNode->ptItems;
		ptNode->ptItems = ptItem;
		return;
	}
#line 723
	ptRecord = (INACTIVEUNIT *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(INACTIVEUNIT));
	for (i = 0; i < (int)(sizeof(INACTIVEUNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptRecord)[i] = 0;
	ptRecord->nX = (int)UnitGetX(hUnit);
	ptRecord->nY = (int)UnitGetY(hUnit);
	ptRecord->eType = eType;
	ptRecord->dwClassId = hUnit->dwClassId;
	switch (eType)
	{
	case UNIT_PLAYER:
		ptRecord->field_20 = hUnit->dwId;
		ptRecord->nMode = hUnit->dwMode;
		break;
	case UNIT_OBJECT:
	{
		ptObj = (MISSOBJECTSTXT *)ObjTblsGetObject(hUnit->dwClassId);
		if (hUnit->dwMode == OBJMODE_OPERATING && !ptObj->CycleAnim[OBJMODE_OPERATING] && ptObj->Mode[OBJMODE_OPENED])
			hUnit->dwMode = OBJMODE_OPENED;
		ptRecord->nMode = hUnit->dwMode;
		if (UnitTestObjectSubclassBitZero(hUnit))
		{
			ptRecord->field_20 = (DWORD)EventGetFirstFrame(ptGame, hUnit, EVENT_5) >> 16;
			ptRecord->field_24 = (DWORD)EventGetFirstFrame(ptGame, hUnit, EVENT_5) & 65535;
		}
		else if (hUnit->dwClassId == OBJCLASS_3B || hUnit->dwClassId == OBJCLASS_3C || hUnit->dwClassId == OBJCLASS_64)
			ptRecord->field_20 = hUnit->dwId;
		else
			ptRecord->field_24 = hUnit->field_98;
		ptRecord->dwDropItemCode = hUnit->dwDropItemCode;
		ptRecord->bField28 = OBJDATA(hUnit)->field_04;
		break;
	}
	default:
		ptRecord->nMode = hUnit->dwMode;
		break;
	}
	ptRecord->nFrame = ptGame->nFrame;
	ptRecord->dwUnitFlags0 = hUnit->dwFlags0;
	ptRecord->dwUnitFlags = hUnit->dwFlags;
	ptRecord->ptNext = ptNode->ptUnits;
	ptNode->ptUnits = ptRecord;
}

static void SUnitInactiveRestoreItems(GAME *ptGame, GAMEROOM *hRoom, INACTIVEITEM *ptNextItem)
{
	INACTIVEITEM *ptItem;

	while ((ptItem = ptNextItem) != NULL)
	{
		ptNextItem = ptItem->ptNext;
		if (!ptItem->nFrame || ptGame->nFrame <= ptItem->nFrame)
			SUnitInactiveRestoreItem(ptGame, hRoom, ptItem);
#line 349
		D2FREEPOOL(ptGame->pMemPool, ptItem);
	}
}

static void SUnitInactiveRestoreMonsters(GAME *ptGame, GAMEROOM *hRoom);

void __fastcall SUnitInactiveRestoreRoom(GAME *ptGame, GAMEROOM *hRoom)
{
	INACTIVEITEM *ptNextItem;
	INACTIVEUNIT *ptNextUnit;
	INACTIVEUNIT *ptInactiveUnitPrev;
	UNIT *hUnit;
	MISSOBJECTSTXT *ptObj;
	DWORD eType;
	int nMode;
	int nEventFrame;
	int nFrameDelta;
	int nCount;
	int nAt;
	BYTE bMax;
	BYTE bCharges;
	BYTE bCur;
	int nUnitsUnused = (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame + (int)ptGame->nFrame;

	SUnitInactiveRestoreMonsters(ptGame, hRoom);
	SUnitInactiveTakeNode(ptGame, hRoom, &ptNextItem, &ptNextUnit);
	SUnitInactiveRestoreItems(ptGame, hRoom, ptNextItem);
	while (ptNextUnit)
	{
		ptInactiveUnitPrev = ptNextUnit;
		ptNextUnit = ptInactiveUnitPrev->ptNext;
		hUnit = NULL;
		eType = ptInactiveUnitPrev->eType;
		nMode = ptInactiveUnitPrev->nMode;
		if (ptInactiveUnitPrev->dwUnitFlags & UNITFLAG_HELD)
		{
			hUnit = SUnitFind(ptGame, eType, ptInactiveUnitPrev->field_20);
			if (hUnit)
			{
				SUnitReplace(ptGame, hUnit, hRoom, ptInactiveUnitPrev->nX, ptInactiveUnitPrev->nY);
				hUnit->dwFlags0 |= UNITFLAG0_10;
				switch (eType)
				{
				case UNIT_PLAYER:
#line 397
					D2ASSERT(ptInactiveUnitPrev->nMode == PMODE_DEAD);
					UnitSetMode(hUnit, PMODE_DEAD);
					break;
				case UNIT_OBJECT:
					ObjSetCharges(hUnit, ptInactiveUnitPrev->bField28);
					break;
				}
			}
#line 403
			D2FREEPOOL(ptGame->pMemPool, ptInactiveUnitPrev);
			continue;
		}
		if (eType != UNIT_MONSTER)
			hUnit = SUnitSpawnPreset(ptGame, hRoom, (int)eType, (int)ptInactiveUnitPrev->dwClassId, ptInactiveUnitPrev->nX, ptInactiveUnitPrev->nY, nMode, ptInactiveUnitPrev->dwUnitFlags0);
		switch (eType)
		{
		case UNIT_OBJECT:
#line 423
			D2ASSERT(hUnit);
			ptObj = (MISSOBJECTSTXT *)ObjTblsGetObject(hUnit->dwClassId);
			if (UnitTestObjectSubclassBitZero(hUnit) && ptInactiveUnitPrev->nFrame)
			{
				nEventFrame = (int)((DWORD)(WORD)ptInactiveUnitPrev->field_20 << 16 | (WORD)ptInactiveUnitPrev->field_24);
				if (nEventFrame > 0)
				{
					if (nEventFrame <= ptGame->nFrame)
						nEventFrame = ptGame->nFrame + 1;
					EventAdd(ptGame, hUnit, EVENT_5, nEventFrame);
				}
				ObjSetCharges(hUnit, ptInactiveUnitPrev->bField28);
				UnitSetObjectShrine(hUnit, (DWORD)(SHRINESTXT *)ObjTblsGetShrine(ptInactiveUnitPrev->bField28));
			}
			else if (ptObj->SubClass & 32)
			{
				bMax = ObjectRegenerateMax(ptObj);
				if (ptInactiveUnitPrev->bField28 < bMax)
				{
					nFrameDelta = ptObj->Param[0];
#line 450
					D2ASSERT(nFrameDelta);
					if (ptInactiveUnitPrev->nFrame < ptGame->nFrame + nFrameDelta)
					{
						bCur = ptInactiveUnitPrev->bField28;
						bCharges = (BYTE)ObjChargesRegained(ptGame->nFrame - ptInactiveUnitPrev->nFrame, nFrameDelta) + bCur;
						if (bCharges > bMax)
							bCharges = bMax;
						hUnit->dwMode = (DWORD)((int)ObjectRegenerateModes() - (int)bCharges / ptObj->Param[2]);
						if (hUnit->dwMode > 2)
						{
							hUnit->dwMode = 0;
							ObjSetCharges(hUnit, bMax);
							break;
						}
					}
					else
						bCharges = ptInactiveUnitPrev->bField28;
					ObjSetCharges(hUnit, bCharges);
					if (bCharges < bMax)
					{
						nCount = (int)bMax - (int)bCharges;
						for (nAt = 0; nAt < nCount; nAt++)
							EventAdd(ptGame, hUnit, EVENT_REGENERATE, ptGame->nFrame + (nAt + 1) * nFrameDelta);
					}
				}
			}
			else
			{
				ObjSetCharges(hUnit, ptInactiveUnitPrev->bField28);
				hUnit->field_98 = (BYTE)ptInactiveUnitPrev->field_24;
				if (ptInactiveUnitPrev->dwDropItemCode)
					hUnit->dwDropItemCode = ptInactiveUnitPrev->dwDropItemCode;
			}
			break;
		}
#line 506
		D2FREEPOOL(ptGame->pMemPool, ptInactiveUnitPrev);
	}
}

static void SUnitInactiveRestoreMonsters(GAME *ptGame, GAMEROOM *hRoom)
{
	INACTIVENODE *ptNode;
	INACTIVEMONSTER *ptInactiveUnitPrev;
	INACTIVEMONSTER *ptNextMonster;
	UNIT *hUnit;
	COLPOINT tPoint;
	BOOL fReleased;
	DWORD dwFlags;
	DWORD dwClassId;
	DWORD dwMode;
	WORD wSpawnFlags;
	int nX;
	int nY;
	int nSpawnX;
	int nSpawnY;
	int nKind;
	int eOldAlign;
	int nList;
	int nRegionLevel;
	int nLevelId;
	MONSTERDATA *ptMonData;
	int *peMods;
	int i;

	ptNode = SUnitInactiveRoomNode(ptGame, hRoom, FALSE);
	if (ptNode)
	{
		ptNextMonster = ptNode->ptMonsters;
		fReleased = FALSE;
		if (DungeonRoomGetLevelId(hRoom) == LEVEL_6C && A4Q2MonstersReleased(ptGame))
			fReleased = TRUE;
		while (ptNextMonster)
		{
			ptInactiveUnitPrev = ptNextMonster;
			ptNextMonster = ptInactiveUnitPrev->ptNext;
			dwMode = MONMODE_NEUTRAL;
			nX = ptInactiveUnitPrev->nX;
			nY = ptInactiveUnitPrev->nY;
			dwClassId = ptInactiveUnitPrev->dwClassId;
			dwFlags = ptInactiveUnitPrev->dwFlags;
			if (dwFlags & IM_DEAD)
				dwMode = MONMODE_DEAD;
			else if (fReleased && dwClassId != MONCLASS_F3)
			{
				SUnitInactiveFreeMonster(ptGame, ptInactiveUnitPrev);
				continue;
			}
			hUnit = NULL;
			if (ptInactiveUnitPrev->dwUnitFlags & UNITFLAG_HELD)
			{
				hUnit = SUnitFind(ptGame, UNIT_MONSTER, ptInactiveUnitPrev->dwUnitId);
				if (hUnit)
					SUnitReplace(ptGame, hUnit, hRoom, nX, nY);
				AiFreeMinionList(ptGame, ptInactiveUnitPrev->pAiList);
				SUnitInactiveFreeMonster(ptGame, ptInactiveUnitPrev);
				continue;
			}
			wSpawnFlags = SPAWNFLAGS;
			if (dwFlags & IM_NOCOUNT)
				wSpawnFlags = SPAWNFLAGS_NOCOUNT;
			if (((MONSTATSTXT *)MonsterTblsGetStats(dwClassId))->bFlying)
				wSpawnFlags |= SPAWNFLAG_FLYING;
			nKind = 0;
			if (ptInactiveUnitPrev->dwFlags & IM_UNIQUE)
				nKind = 1;
			if (ptInactiveUnitPrev->dwFlags & IM_MINION)
				nKind = 2;
			switch (nKind)
			{
			case 0:
				hUnit = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, (int)dwClassId, dwMode, ptInactiveUnitPrev->dwUnitId, SPAWN_RADIUS_NONE, wSpawnFlags);
				if (hUnit)
					break;
				hUnit = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, (int)dwClassId, dwMode, ptInactiveUnitPrev->dwUnitId, SPAWN_RADIUS, wSpawnFlags);
				if (hUnit)
					break;
				if (MonsterFindSpawnPoint(ptGame, hRoom, NULL, (int)dwClassId, &nSpawnX, &nSpawnY, FALSE))
				{
					hUnit = MonsterSpawnWithArg(ptGame, hRoom, nSpawnX, nSpawnY, (int)dwClassId, dwMode, ptInactiveUnitPrev->dwUnitId, SPAWN_RADIUS_NONE, wSpawnFlags);
					if (hUnit)
						break;
				}
				{
					GAMEROOM *hFreeRoom;

					tPoint.nX = nX;
					tPoint.nY = nY;
					CollisnFindFreeArea(hRoom, &tPoint, 1, FREEAREA_PATTERN, &hFreeRoom);
					if (hFreeRoom)
						hUnit = MonsterSpawnWithArg(ptGame, hFreeRoom, tPoint.nX, tPoint.nY, (int)dwClassId, dwMode, ptInactiveUnitPrev->dwUnitId, SPAWN_RADIUS_NONE, wSpawnFlags);
				}
				break;
			case 1:
#line 1733
				D2WARN(! (ptInactiveUnitPrev->dwFlags & IM_NOCOUNT));
				hUnit = MonsterUniqueRecreate(ptGame, hRoom, nX, nY, (int)dwClassId, (int)ptInactiveUnitPrev->dwUnitId, ptInactiveUnitPrev->wUniqueId, ptInactiveUnitPrev->dwFlags & IM_FIELD0C, ptInactiveUnitPrev->aeMods);
				break;
			case 2:
#line 1737
				D2WARN(! (ptInactiveUnitPrev->dwFlags & IM_NOCOUNT));
				hUnit = MonsterUniqueSpawnWithMods(ptGame, hRoom, nX, nY, (int)dwClassId, (int)ptInactiveUnitPrev->dwUnitId, ptInactiveUnitPrev->aeMods);
				break;
			}
			dwFlags = ptInactiveUnitPrev->dwFlags;
			eOldAlign = SUnitInactiveAlignment(dwFlags);
			if (hUnit)
			{
				AiRestoreOwner(ptGame, hUnit, ptInactiveUnitPrev->dwOwnerId, 1, dwFlags & IM_AIFLAG1, dwFlags & IM_AIFLAG2, ptInactiveUnitPrev->pAiList);
				StatsUnitSetValue(hUnit, STAT_EXPERIENCE, ptInactiveUnitPrev->nExperience);
				if ((DWORD)(ptGame->nFrame - ptInactiveUnitPrev->nFrame) >= FRAMES_LIFEBACK)
				{
					StatsUnitSetValue(hUnit, STAT_MAXLIFE, ptInactiveUnitPrev->nMaxLife);
					StatsUnitSetValue(hUnit, STAT_LIFE, ptInactiveUnitPrev->nMaxLife);
				}
				else
				{
					StatsUnitSetValue(hUnit, STAT_MAXLIFE, ptInactiveUnitPrev->nMaxLife);
					StatsUnitSetValue(hUnit, STAT_LIFE, ptInactiveUnitPrev->nLife);
				}
				AiThinkSet(ptGame, hUnit, MONDATA(hUnit)->ptAi, (int)ptInactiveUnitPrev->nAiKind);

				SUnitInactiveRestoreAi(ptGame, hUnit, ptInactiveUnitPrev);
				if (ptInactiveUnitPrev->dwFlags & IM_INLIST)
				{
					if (eOldAlign == ALIGNMENT_0)
					{ nList = TARGET_LISTNO_MAX_REGULAR; TargetsAddToFurtherList(ptGame, hUnit, 0, nList); }
					else
					{
#line 1774
						D2ASSERT(eOldAlign == ALIGNMENT_NEUTRAL);
						nList = TARGET_LISTNO_9; TargetsAddToFurtherList(ptGame, hUnit, 0, nList);
					}

				}
				ptMonData = MONDATA(hUnit);
				peMods = MonsterUniqueGetMods(ptMonData->ptUnique);
				for (i = 0; i < NUM_UNIQUEMODS; i++)
				{
					if (peMods[i] != ptInactiveUnitPrev->aeMods[i])
						MonsterUniqueAddMod(ptGame, hUnit, ptInactiveUnitPrev->aeMods[i], FALSE);
				}
				SUnitSetAlignment(hUnit, (BYTE)eOldAlign, TRUE);
				if (ptInactiveUnitPrev->dwUnitFlags & UNITFLAG_200)
					hUnit->dwFlags |= UNITFLAG_200;
				hUnit->dwFlags0 |= (ptInactiveUnitPrev->dwUnitFlags0 & UNITFLAG0_20000) | UNITFLAG0_RESPAWNED;
			}
			else
				AiFreeMinionList(ptGame, ptInactiveUnitPrev->pAiList);
			nRegionLevel = (int)ptInactiveUnitPrev->dwRegionLevel;
			nLevelId = (int)DungeonRoomGetLevelId(hRoom);
			MonsterRegionRemove((DWORD *)&ptGame->pMonRegions, nRegionLevel, nLevelId, eOldAlign, dwMode == MONMODE_DEAD, (BOOL)(ptInactiveUnitPrev->dwFlags & IM_NOCOUNT), hUnit);
			SUnitInactiveFreeMonster(ptGame, ptInactiveUnitPrev);
		}
	}
}

UNIT *__fastcall SUnitInactiveRestoreItem(GAME *ptGame, GAMEROOM *hRoom, INACTIVEITEM *ptRecord)
{
	ITEMBRIEF tBrief;
	BYTE *pbData;
	int nSize;
	int nUsed;
	UNIT *hItem;
	void *ptInventory;
	int nSockets;
	UNIT *hSocket;

	nSize = ptRecord->wSize;
	pbData = ptRecord->abData;
	ITEMSUnpackBrief(pbData, nSize, TRUE, &tBrief);
	hItem = ITEMSCreateFromBuffer(ptGame, hRoom, pbData, nSize, TRUE, &tBrief, &nUsed, 89);
	pbData += nUsed;
	nSize -= nUsed;
	nSockets = tBrief.nSockets;
	if (nSockets)
	{
		ptInventory = hItem->ptInventory;
		for (; nSockets > 0; nSockets--)
		{
			ITEMSUnpackBrief(pbData, nSize, TRUE, &tBrief);
			hSocket = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize, TRUE, &tBrief, &nUsed, 89);
			pbData += nUsed;
			nSize -= nUsed;
			INVENTORYAddItem(ptInventory, hSocket, 1);
		}
	}
	return hItem;
}

void __fastcall SUnitInactiveFreeAll(GAME *ptGame)
{
	INACTIVENODE **pptList;
	INACTIVENODE *ptNode;
	INACTIVENODE *ptNextNode;
	INACTIVEUNIT *ptUnit;
	INACTIVEUNIT *ptNextUnit;
	INACTIVEITEM *ptItem;
	INACTIVEITEM *ptNextItem;
	INACTIVEMONSTER *ptMonster;
	INACTIVEMONSTER *ptNextMonster;
	int nAct;

	pptList = ptGame->ptInactive;
	for (nAct = NUM_ACTS; nAct; nAct--, pptList++)
	{
		for (ptNextNode = *pptList; ptNextNode; )
		{
			ptNode = ptNextNode;
			ptNextNode = ptNode->ptNext;
			for (ptNextUnit = ptNode->ptUnits; ptNextUnit; )
			{
				ptUnit = ptNextUnit;
				ptNextUnit = ptUnit->ptNext;
#line 809
				D2FREEPOOL(ptGame->pMemPool, ptUnit);
			}
			for (ptItem = ptNode->ptItems; ptItem; ptItem = ptNextItem)
			{
				ptNextItem = ptItem->ptNext;
#line 819
				D2FREEPOOL(ptGame->pMemPool, ptItem);
			}
			for (ptNextMonster = ptNode->ptMonsters; ptNextMonster; )
			{
				ptMonster = ptNextMonster;
				ptNextMonster = ptMonster->ptNext;
				AiFreeMinionList(ptGame, ptMonster->pAiList);
				SUnitInactiveFreeMonster(ptGame, ptMonster);
			}
#line 826
			D2FREEPOOL(ptGame->pMemPool, ptNode);
		}
	}
}

void __fastcall SUnitInactiveRemoveUnit(GAME *ptGame, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	UNIT *hOwner;
	struct MONSTERUNIQUE *ptUnique;
	MISSOBJECTSTXT *ptObj;
	DWORD eType, dwClassId, dwMode;
	BOOL fKeep, fDead, fHeld;
	MONSTATSTXT *ptStats;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	eType = hUnit->eType;
	dwClassId = hUnit->dwClassId;
	fKeep = FALSE;
	if (eType == UNIT_MONSTER)
	{
		hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
		dwMode = hUnit->dwMode;
		fKeep = FALSE;
		fDead = FALSE;
		if (SUnitIsDead(hUnit))
			fDead = TRUE;
		fHeld = FALSE;
		if (DrlgGetLevelSaveMonsters(DungeonRoomGetLevelId(hRoom)))
			fKeep = TRUE;
		if (hUnit->dwFlags0 & UNITFLAG0_KEEP)
			fKeep = TRUE;
		if (dwMode == MONMODE_DEAD)
		{
			if (hRoom)
				hRoom = (GAMEROOM *)&ROOM5(hRoom)->tSeed;
			else
				hRoom = NULL;
			if (SeedRand((D2SEED *)hRoom, 3))
				fKeep = FALSE;
		}
		if (fDead)
		{
			if (StatsUnitTestStateGroupC(hUnit))
				fKeep = FALSE;
			if (!StatsUnitGetAlignment(hUnit))
				fKeep = FALSE;
		}
		if (hUnit->nTargetListNo < TARGET_LISTNO_MAX_REGULAR)
		{
			if (!fDead)
			{
				fKeep = TRUE;
				SUnitSetAlignment(hUnit, 2, TRUE);
				TargetsRemove(ptGame, hUnit);
			}
			else
				fKeep = FALSE;
		}
		if (fDead && (hUnit->dwClassId == MONCLASS_16B || hUnit->dwClassId == MONCLASS_16C))
			fKeep = FALSE;
		ptUnique = MONDATA(hUnit)->ptUnique;
		if (MonsterUniqueIsCounted(ptUnique) && fDead)
			fKeep = FALSE;
		if (MonsterUniqueIsMinion(ptUnique) && fDead)
			fKeep = FALSE;
		if (hUnit->dwFlags0 & UNIT_MASK_PET)
		{
			hOwner = AiGetOwner(hUnit);
			if (hOwner && hOwner->eType == UNIT_PLAYER)
				fHeld = PlayerPetsInactivate(ptGame, hOwner, hUnit);
			fKeep = FALSE;
		}
		if (hUnit->dwFlags0 & UNITFLAG0_0200)
			fKeep = FALSE;
		ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
		if (!ptStats->bRestore)
			fKeep = FALSE;
		if (ptStats->bRestore == 2)
			fKeep = TRUE;
		if (fHeld)
		{
			hUnit->dwFlags |= UNITFLAG_HELD;
			if (fKeep)
				SUnitInactiveSave(ptGame, hUnit);
			UnitRoomLeave(hUnit);
			return;
		}
		if (fKeep)
			SUnitInactiveSave(ptGame, hUnit);
		SUnitFree(ptGame, hUnit);
		return;
	}
	if (DrlgGetLevelSaveMonsters(DungeonRoomGetLevelId(hRoom)) || (hUnit->dwFlags0 & UNITFLAG0_KEEP))
		fKeep = TRUE;
	switch (eType)
	{
	case UNIT_OBJECT:
		if (dwClassId == OBJCLASS_3B || dwClassId == OBJCLASS_3C)
		{
			EventRemoveByType(ptGame, hUnit, EVENT_1);
			goto held;
		}
		ptObj = (MISSOBJECTSTXT *)ObjTblsGetObject(dwClassId);
		if (!ptObj->Restore || (SUnitGetObjectFlags(hUnit) & 2))
			fKeep = FALSE;
		if (ptObj->RestoreVirgins && hUnit->dwMode)
			fKeep = FALSE;
		EventRemoveByType(ptGame, hUnit, EVENT_1);
		break;
	case UNIT_PLAYER:
		if (StatsGetState(hUnit, UNITFLAG_7))
		{
			EventRemoveByType(ptGame, hUnit, EVENT_1);
			goto held;
		}
		break;
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		fKeep = TRUE;
		break;
	default:
		fKeep = FALSE;
		break;
	}
	if (fKeep)
		SUnitInactiveSave(ptGame, hUnit);
	if (eType != UNIT_ITEM)
		SUnitFree(ptGame, hUnit);
	return;

held:
	hUnit->dwFlags |= UNITFLAG_HELD;
	SUnitInactiveSave(ptGame, hUnit);
	UnitRoomLeave(hUnit);
}

void __fastcall SUnitInactiveSave(GAME *ptGame, UNIT *hUnit  )
{
	GAMERECT atRect[2];

	if (hUnit->eType == UNIT_MONSTER)
	{
		GAMEROOM *hRoom;
		INACTIVEMONSTER *ptRecord;
		INACTIVENODE *ptNode;
		MONSTERDATA *ptMonData;
		struct MONSTERUNIQUE *ptUnique;
		DWORD dwOwnerId;
		DWORD dwKind;
		DWORD dwAct;
		BOOL fFlag1;
		BOOL fFlag2;
		AIMINION *ptList;
		int nListNo;
		int nAlign;
		int *peMods;
		int i;

		hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 1437
		ptRecord = (INACTIVEMONSTER *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(INACTIVEMONSTER));
		for (i = 0; i < (int)(sizeof(INACTIVEMONSTER) / sizeof(DWORD)); i++)
			((DWORD *)ptRecord)[i] = 0;
		ptRecord->dwOwnerId = (DWORD)-1;
		ptRecord->nX = (int)UnitGetX(hUnit);
		ptRecord->nY = (int)UnitGetY(hUnit);
		ptRecord->dwClassId = hUnit->dwClassId;
		ptRecord->nFrame = ptGame->nFrame;
		ptRecord->nAiKind = MonsterRegionRefGetPrevMode((AIRECORDHEAD *)MONDATA(hUnit)->ptAi);   /* FIT: names MonsterRegionRefGetPrevMode, the right function is AiGetKind */
		ptMonData = MONDATA(hUnit);
		ptUnique = ptMonData->ptUnique;
		ptRecord->wUniqueId = MonsterUniqueGetId(ptUnique);
		SUnitInactiveSaveAi(ptGame, hUnit, ptRecord);
		if (MonsterUniqueIsChampion(ptUnique))
			ptRecord->dwFlags |= IM_FIELD0C;
		if (MonsterUniqueIsUnique(ptUnique))
		{
			ptRecord->dwFlags |= IM_UNIQUE;
			QuestsReleasePickedMonster(ptGame, hUnit);
		}
		if (MonsterUniqueIsMinion(ptUnique))
			ptRecord->dwFlags |= IM_MINION;
		if (AiRecordTestFlags((AIRECORDHEAD *)ptMonData->pRegionRef, AIFLAG_02))   /* FIT: names AiRecordTestFlags, the right function is MonsterRegionRefTestFlags */
			ptRecord->dwFlags |= IM_NOCOUNT;
		nAlign = StatsUnitGetAlignment(hUnit);
		if (nAlign == 0)
			ptRecord->dwFlags |= IM_ALIGN0;
		else if (nAlign == 2)
			ptRecord->dwFlags |= IM_ALIGN2;
		else if (nAlign == 1)
			ptRecord->dwFlags |= IM_ALIGN1;
		nListNo = UnitGetTargetListNo(hUnit);
#line 1491
		D2ASSERT(UnitGetTargetListNo (hUnit) >= TARGET_LISTNO_MAX_REGULAR);
		if (nListNo != TARGET_LISTNO_NULL)
			ptRecord->dwFlags |= IM_INLIST;
		ptRecord->nExperience = StatsUnitGetValue(hUnit, STAT_EXPERIENCE);
		ptRecord->nMaxLife = StatsUnitCalcMaxHp(hUnit);
		ptRecord->nLife = StatsUnitGetValue(hUnit, STAT_LIFE);
		ptRecord->dwRegionLevel = MonsterRegionRefGetLevel(ptMonData->pRegionRef);
		peMods = MonsterUniqueGetMods(ptUnique);
		for (i = 0; i < NUM_UNIQUEMODS; i++)
			ptRecord->aeMods[i] = peMods[i];
		if (hUnit->dwMode == MONMODE_DEAD || hUnit->dwMode == MONMODE_DEATH)
			ptRecord->dwFlags |= IM_DEAD;
		AiTakeOwner(hUnit, &dwOwnerId, &dwKind, &fFlag1, &fFlag2, &ptList);
		if (dwOwnerId != (DWORD)-1 && dwKind == 1)
		{
			ptRecord->dwOwnerId = dwOwnerId;
			ptRecord->pAiList = ptList;
			if (fFlag1)
				ptRecord->dwFlags |= IM_AIFLAG1;
			if (fFlag2)
				ptRecord->dwFlags |= IM_AIFLAG2;
		}
		ptRecord->dwUnitId = hUnit->dwId;
		ptRecord->dwUnitFlags0 = hUnit->dwFlags0;
		ptRecord->dwUnitFlags = hUnit->dwFlags;
		DungeonRoomCopyRects(hRoom, atRect);
		dwAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
		ptNode = SUnitInactiveFindNode(ptGame, dwAct, atRect[0].nX, atRect[0].nY, TRUE);
		ptRecord->ptNext = ptNode->ptMonsters;
		ptNode->ptMonsters = ptRecord;
	}
	else
		SUnitInactiveSaveUnit(ptGame, hUnit);
}

void __fastcall SUnitInactiveRemoveClass(GAME *ptGame, WORD wType, WORD wClassId, BYTE bAct)
{
	INACTIVENODE *ptNode;
	INACTIVEMONSTER *ptMonster;
	INACTIVEMONSTER *ptPrevMonster;
	INACTIVEUNIT *ptUnit;
	INACTIVEUNIT *ptPrevUnit;

	if (wType == UNIT_MONSTER)
	{
		for (ptNode = ptGame->ptInactive[bAct]; ptNode; ptNode = ptNode->ptNext)
		{
			ptPrevMonster = NULL;
			for (ptMonster = ptNode->ptMonsters; ptMonster; ptMonster = ptMonster->ptNext)
			{
				if (ptMonster->dwClassId == wClassId)
				{
					if (ptMonster == ptNode->ptMonsters)
						ptNode->ptMonsters = ptMonster->ptNext;
					else
						ptPrevMonster->ptNext = ptMonster->ptNext;
					AiFreeMinionList(ptGame, ptMonster->pAiList);
					SUnitInactiveFreeMonster(ptGame, ptMonster);
					return;
				}
				ptPrevMonster = ptMonster;
			}
		}
		return;
	}
	for (ptNode = ptGame->ptInactive[bAct]; ptNode; ptNode = ptNode->ptNext)
	{
		ptPrevUnit = NULL;
		for (ptUnit = ptNode->ptUnits; ptUnit; ptUnit = ptUnit->ptNext)
		{
			if (ptUnit->eType == wType && ptUnit->dwClassId == wClassId)
			{
				if (ptUnit == ptNode->ptUnits)
					ptNode->ptUnits = ptUnit->ptNext;
				else
					ptPrevUnit->ptNext = ptUnit->ptNext;
#line 947
				D2FREEPOOL(ptGame->pMemPool, ptUnit);
				return;
			}
			ptPrevUnit = ptUnit;
		}
	}
}

INACTIVENODE *__fastcall SUnitInactiveFindNode(GAME *ptGame, DWORD dwAct, int nX, int nY, BOOL fCreate)
{
	INACTIVENODE *ptNode;
	INACTIVENODE *ptPrev;
	INACTIVENODE *ptNew;
	BOOL fFound;
	int i;

	fFound = FALSE;
	ptNode = ptGame->ptInactive[dwAct];
	ptPrev = NULL;
	for (; ptNode; ptNode = ptNode->ptNext)
	{
		if (nX == ptNode->nX && nY == ptNode->nY)
		{
			fFound = TRUE;
			break;
		}
		if (nX > ptNode->nX)
			break;
		ptPrev = ptNode;
	}
	if (!fCreate)
	{
		if (fFound)
			return ptNode;
		else
			return NULL;
	}
	if (!(fFound))
	{
#line 1205
		ptNew = (INACTIVENODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(INACTIVENODE));
		for (i = 0; i < (int)(sizeof(INACTIVENODE) / sizeof(DWORD)); i++)
			((DWORD *)ptNew)[i] = 0;
		ptNew->nX = nX;
		ptNew->nY = nY;
		ptNew->ptNext = ptNode;
		if (ptPrev)
			ptPrev->ptNext = ptNew; else
			ptGame->ptInactive[dwAct] = ptNew;
		ptNode = ptNew;
	}
	return ptNode;
}

void __fastcall SUnitInactiveRestoreAi(GAME *ptGame, UNIT *hUnit, INACTIVEMONSTER *ptRecord)
{
	MONSTATSTXT *ptStats;
	AICOMMAND *ptState;
	void **ppCell;
	DWORD *pdwCell;
	BYTE bVar;
	DWORD dwClassId;

	dwClassId = hUnit->dwClassId;
	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(dwClassId);
	if (ptStats->bInteract || ptStats->bIsNPC || ptStats->bInTown)
	{
		ptState = AiFindOrAddCommand(ptGame, hUnit, AISTATE_A, FALSE);
		if (ptState)
		{
			ptState->dwArg1 = ptRecord->field_64;
			ptState->dwArg2 = ptRecord->dwAiArg2;
			ptState->dwArg3 = 0;
		}
		pdwCell = &ptRecord->dwAiCell;
		ppCell = AiGetCell(hUnit);
		if (*pdwCell)
			PresetInfoDetachFirstDword((PRESETINFO *)pdwCell, (DWORD *)ppCell);
	}
	if (dwClassId == MONCLASS_10B || (int)ptRecord->wUniqueId - UNIQUE_FIRSTSUPER == SUPERUNIQUE_6 || dwClassId == MONCLASS_F3)
	{
		if (ptRecord->field_64 || ptRecord->dwAiArg2)
		{
			ptState = AiFindOrAddCommand(ptGame, hUnit, AISTATE_A, FALSE);
			if (ptState)
			{
				ptState->dwArg1 = ptRecord->field_64;
				ptState->dwArg2 = ptRecord->dwAiArg2;
			}
		}
	}
	if (MonsterUnitGetTypeLocalIndex(hUnit) == 68)
		AiSetParam(hUnit, 3, ptRecord->field_64);
	if (MonsterUnitGetTypeLocalIndex(hUnit) == 543)
		AiSetParam(hUnit, 1, ptRecord->field_64);
	if (dwClassId == MONCLASS_138)
	{
		bVar = (BYTE)ptRecord->field_64;
		hUnit->abComponentVariations[10] = bVar;
		hUnit->abComponentVariations[11] = bVar;
	}
	else if (dwClassId == MONCLASS_137)
		hUnit->abComponentVariations[10] = (BYTE)ptRecord->field_64;
	if (ptRecord->field_64 == sgdwInactiveMarker)
	{
		if (sgdwInactiveFlagA & ptRecord->dwAiArg2)
			hUnit->dwFlags0 |= UNITFLAG0_4000000;
		if (sgdwInactiveFlagB & ptRecord->dwAiArg2)
			hUnit->dwFlags0 |= UNITFLAG0_20000;
	}
}

void __fastcall SUnitInactiveSaveAi(GAME *ptGame, UNIT *hUnit, INACTIVEMONSTER *ptRecord)
{
	DWORD dwClassId;
	MONSTATSTXT *ptStats;
	AICOMMAND *ptState;
	void **ppCell;

	dwClassId = hUnit->dwClassId;
	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(dwClassId);
	if ((hUnit->dwFlags0 & UNITFLAG0_4000000) == UNITFLAG0_4000000)
	{
		ptRecord->field_64 = sgdwInactiveMarker;
		ptRecord->dwAiArg2 |= sgdwInactiveFlagA;
	}
	if ((hUnit->dwFlags0 & UNITFLAG0_20000) == UNITFLAG0_20000)
	{
		ptRecord->field_64 = sgdwInactiveMarker;
		ptRecord->dwAiArg2 |= sgdwInactiveFlagB;
	}
	if (ptStats->bInteract || ptStats->bIsNPC || ptStats->bInTown)
	{
		ptState = AiFindOrAddCommand(ptGame, hUnit, AISTATE_A, FALSE);
		if (ptState && ptState->dwArg1)
		{
			ptRecord->field_64 = ptState->dwArg1;
			ptRecord->dwAiArg2 = ptState->dwArg2;
		}
		ppCell = AiGetCell(hUnit);
		if (*ppCell)
			PresetInfoDetachFirstDword((PRESETINFO *)ppCell, &ptRecord->dwAiCell);
	}
	if (dwClassId == MONCLASS_10B || (int)ptRecord->wUniqueId - UNIQUE_FIRSTSUPER == SUPERUNIQUE_6 || dwClassId == MONCLASS_F3)
	{
		ptState = AiFindOrAddCommand(ptGame, hUnit, AISTATE_A, FALSE);
		if (ptState)
		{
			ptRecord->field_64 = ptState->dwArg1;
			ptRecord->dwAiArg2 = ptState->dwArg2;
		}
	}
	if (MonsterUnitGetTypeLocalIndex(hUnit) == 68)
		ptRecord->field_64 = AiGetParam(hUnit, 3);
	if (MonsterUnitGetTypeLocalIndex(hUnit) == 543)
		ptRecord->field_64 = AiGetParam(hUnit, 1);
	if (dwClassId == MONCLASS_138)
		ptRecord->field_64 = hUnit->abComponentVariations[10];
	else if (dwClassId == MONCLASS_137)
		ptRecord->field_64 = hUnit->abComponentVariations[10];
}

BOOL __fastcall SUnitInactiveFindDeadMonster(GAME *ptGame, GAMEROOM *hRoomNear, int nGameX, int nGameY, DWORD dwClassId)
{
	GAMEROOM *hRoom;
	DWORD dwAct;
	UNIT *hUnit;
	INACTIVENODE *ptNode;
	INACTIVEMONSTER *ptRecord;

#line 1846
	D2ASSERT(ptGame);
	D2ASSERT(hRoomNear);
	D2ASSERT(nGameX && nGameY);
	hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoomNear, nGameX, nGameY);
	dwAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoomNear));
	if (!hRoom)
		hRoom = (GAMEROOM *)DungeonActFindRoomByPoint(ptGame->ptAct[dwAct], nGameX, nGameY);
	if (hRoom)
	{
		for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
		{
			if (hUnit->eType == UNIT_MONSTER && hUnit->dwClassId == dwClassId && SUnitIsDead(hUnit))
				return TRUE;
		}
	}
	ptNode = SUnitInactiveFindNode(ptGame, dwAct, nGameX, nGameY, FALSE);
	if (ptNode)
	{
		for (ptRecord = ptNode->ptMonsters; ptRecord; ptRecord = ptRecord->ptNext)
		{
			if (ptRecord->dwClassId == dwClassId && (ptRecord->dwFlags & IM_DEAD))
				return TRUE;
		}
	}
	return FALSE;
}
