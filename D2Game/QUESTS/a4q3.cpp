#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\QUESTS\\a4q3.cpp"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../UNIT/Party.h"
#include "QUESTS.h"
#include "a1q2.h"
#include "a4q2.h"
#include "a4q3.h"
#include "../UNIT/SUnit.h"

#define UNIT_MONSTER		1
#define UNIT_OBJECT			2
#define A4Q3_LEVEL			108
#define A4Q3_LEVEL_ENTERED	103
#define A4Q3_NPC			246
#define A4Q3_OBJECT			131
#define A4Q3_CODE_HFH		543712872
#define A4Q3_CODE_MSS		544437101
#define PARTY_NONE			65535

static QUESTNPCTABLE sgtA4Q3Npcs[5] =
{
	{ { { 246, 678, { 0, 0 }, 1 } }, 1 },
	{ { { 246, 679, { 0, 0 }, 1 } }, 1 },
	{ { { 246, 680, { 0, 0 }, 1 } }, 1 },
	{ { { 246, 680, { 0, 0 }, 2 } }, 1 },
	{ { { 575, 0, { 0, 0 }, 2 } }, 0 },
};

UNIT *__fastcall QuestsSpawnPreset(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord, int nClass);
void __fastcall PlrMsgWarpToLevel(GAME *ptGame, UNIT *hUnit, DWORD dwLevelId, DWORD dwArg);
int __fastcall A4Q3OperateObject(OBJOPERATE *pObjectParam);
void __fastcall A4Q3CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A4Q3SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A4Q3FlagInAct(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A4Q3Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
static void __fastcall A4Q3ItemAcquired(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A4Q3Sequence(QUEST *pQuestThis);
static void __fastcall A4Q3ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A4Q3FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A4Q3NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static void __fastcall A4Q3Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A4Q3Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A4Q3PlayerDropped(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A4Q3PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A4Q3PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A4Q3UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);

void __fastcall A4Q3ReleaseMonsters(GAME *ptGame  , A4Q2RECORD *pQuestRecord)
{
	MONMODECHANGE tReq;
	GAMEROOM *hRoom;
	UNIT *hUnit;
	UNIT *hNext;

	if (pQuestRecord->bMonstersReleased)
		return;
	pQuestRecord->bMonstersReleased = 1;
	QuestsSetAll(ptGame, 12);
	for (hRoom = (GAMEROOM *)DungeonActGetFirstRoom(ptGame->ptAct[3]); hRoom; hRoom = hRoom->ptActNext)
	{
		if (DungeonRoomGetLevelId(hRoom) != A4Q3_LEVEL)
			continue;
		for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hNext)
		{
			hNext = hUnit->ptRoomNext;
			if (hUnit->eType != UNIT_MONSTER)
				continue;
			if (hUnit->dwClassId == 243)
				continue;
			if (SUnitIsDead(hUnit))
				continue;
			if (StatsUnitGetAlignment(hUnit) != 2)
				continue;
			MonsterModeInit(hUnit, 0, &tReq);
			MonsterModeSet(ptGame, &tReq, TRUE);
		}
	}
}

void __fastcall A4Q3InitObject(OBJINIT *ptInit  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	int i;

	pQuest = QuestsFind(ptInit->ptGame, 23);
	if (!pQuest)
		return;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bDiabloSpawned)
		return;
	pQuestRecord->bSpawnObjectKnown = 1;
	pQuestRecord->dwSpawnObjectId = ptInit->hObject->dwId;
	for (i = 0; i < 5; i++)
		if (!pQuestRecord->abSealsOperated[i])
			return;
	if (pQuestRecord->nOtherKills != 3)
		return;
	A4Q3ReleaseMonsters(ptInit->ptGame, pQuestRecord);
	if (pQuestRecord->bTimerPending)
		return;
	pQuestRecord->field_18 = 0;
	pQuestRecord->bSpawnPhase = 1;
	pQuestRecord->bEndPhase = 0;
	pQuestRecord->bTimerPending = 1;
	QuestsAddTimer(pQuest, A4Q2Timer, 1);
}

int __fastcall A4Q3OperateSealFirst(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM *hSpotRoom;
	GAMECOORD *ptSpot;

	if (pObjectParam->hObject->dwMode)
		return 0;
	pQuest = QuestsFind(pObjectParam->ptGame, 23);
	if (!pQuest)
		return 0;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	ptSpot = &pQuestRecord->tFirstSpawnSpot;
	UnitGetPosition(pObjectParam->hObject, ptSpot);
	pQuestRecord->tFirstSpawnSpot.dwX -= 12;
	pQuestRecord->tFirstSpawnSpot.dwY -= 52;
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(pObjectParam->hObject), ptSpot->dwX, ptSpot->dwY);
	if (!hRoom)
		return 0;
	hSpotRoom = NULL;
	QuestsFindSpot(hRoom, ptSpot, 3, 16145, &hSpotRoom);
	if (!hSpotRoom)
		return 0;
	if (SUnitCreate(UNIT_OBJECT, A4Q3_OBJECT, (int)ptSpot->dwX, (int)ptSpot->dwY, pObjectParam->ptGame, hSpotRoom, 1, 0, 0))
	{
		DungeonRoomSetHold(hSpotRoom, 0);
		A4Q3OperateObject(pObjectParam);
	}
	return 0;
}

int __fastcall A4Q3OperateSealSecond(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM *hSpotRoom;
	GAMECOORD *ptSpot;

	if (pObjectParam->hObject->dwMode)
		return 0;
	pQuest = QuestsFind(pObjectParam->ptGame, 23);
	if (!pQuest)
		return 0;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	ptSpot = &pQuestRecord->tSecondSpawnSpot;
	UnitGetPosition(pObjectParam->hObject, ptSpot);
	pQuestRecord->tSecondSpawnSpot.dwX -= 39;
	pQuestRecord->tSecondSpawnSpot.dwY += 33;
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(pObjectParam->hObject), ptSpot->dwX, ptSpot->dwY);
	if (!hRoom)
		return 0;
	hSpotRoom = NULL;
	QuestsFindSpot(hRoom, ptSpot, 3, 16145, &hSpotRoom);
	if (!hSpotRoom)
		return 0;
	if (SUnitCreate(UNIT_OBJECT, A4Q3_OBJECT, (int)ptSpot->dwX, (int)ptSpot->dwY, pObjectParam->ptGame, hSpotRoom, 1, 0, 0))
	{
		DungeonRoomSetHold(hSpotRoom, 0);
		A4Q3OperateObject(pObjectParam);
	}
	return 0;
}

int __fastcall A4Q3OperateSealThird(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM *hSpotRoom;
	GAMECOORD *ptSpot;

	if (pObjectParam->hObject->dwMode)
		return 0;
	pQuest = QuestsFind(pObjectParam->ptGame, 23);
	if (!pQuest)
		return 0;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	ptSpot = &pQuestRecord->tThirdSpawnSpot;
	UnitGetPosition(pObjectParam->hObject, ptSpot);
	pQuestRecord->tThirdSpawnSpot.dwX += 32;
	pQuestRecord->tThirdSpawnSpot.dwY += 16;
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(pObjectParam->hObject), ptSpot->dwX, ptSpot->dwY);
	if (!hRoom)
		return 0;
	hSpotRoom = NULL;
	QuestsFindSpot(hRoom, ptSpot, 3, 16145, &hSpotRoom);
	if (!hSpotRoom)
		return 0;
	if (SUnitCreate(UNIT_OBJECT, A4Q3_OBJECT, (int)ptSpot->dwX, (int)ptSpot->dwY, pObjectParam->ptGame, hSpotRoom, 1, 0, 0))
	{
		DungeonRoomSetHold(hSpotRoom, 0);
		A4Q3OperateObject(pObjectParam);
	}
	return 0;
}

int __fastcall A4Q3OperateObject(OBJOPERATE *pObjectParam  )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	MISSOBJECTSTXT *ptObjectTxt;
	int i;

	if (pObjectParam->hObject->dwMode)
		return 0;
	UnitSetMode(pObjectParam->hObject, 1);
	ptObjectTxt = (MISSOBJECTSTXT *)ObjTblsGetObject(pObjectParam->dwClassId);
	EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 1, pObjectParam->ptGame->nFrame + (int)((DWORD)ptObjectTxt->FrameCnt[1] >> 7));
	pQuest = QuestsFind(pObjectParam->ptGame, 23);
	if (!pQuest)
		return 0;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	switch (pObjectParam->hObject->dwClassId)
	{
	case 392:
		pQuestRecord->abSealsOperated[0] = 1;
		break;
	case 393:
		pQuestRecord->abSealsOperated[1] = 1;
		break;
	case 394:
		pQuestRecord->abSealsOperated[2] = 1;
		break;
	case 395:
		pQuestRecord->abSealsOperated[3] = 1;
		break;
	case 396:
		pQuestRecord->abSealsOperated[4] = 1;
		break;
	}
	for (i = 0; i < 5; i++)
		if (!pQuestRecord->abSealsOperated[i])
			return 0;
	if (pQuestRecord->nOtherKills != 3)
		return 0;
	A4Q3ReleaseMonsters(pObjectParam->ptGame, pQuestRecord);
	if (pQuestRecord->bTimerPending)
		return 0;
	pQuestRecord->field_18 = 0;
	pQuestRecord->bSpawnPhase = 1;
	pQuestRecord->bEndPhase = 0;
	pQuestRecord->bTimerPending = 1;
	QuestsAddTimer(pQuest, A4Q2Timer, 1);
	return 0;
}

void __fastcall A4Q3ObjectEvent(GAME *ptGame  , UNIT *hObject )
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;
	GAMECOORD tCoord;

	UnitGetPosition(hObject, &tCoord);
	pQuest = QuestsFind(ptGame, 23);
	if (!pQuest)
		return;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (tCoord.dwX == pQuestRecord->tFirstSpawnSpot.dwX && tCoord.dwY == pQuestRecord->tFirstSpawnSpot.dwY)
	{
		if (!QuestsSpawnPreset(ptGame, hObject, &pQuestRecord->tFirstSpawnSpot, 648))
			EventAdd(ptGame, hObject, 7, ptGame->nFrame + 10);
	}
	else if (tCoord.dwX == pQuestRecord->tSecondSpawnSpot.dwX && tCoord.dwY == pQuestRecord->tSecondSpawnSpot.dwY)
	{
		if (!QuestsSpawnPreset(ptGame, hObject, &pQuestRecord->tSecondSpawnSpot, 649))
			EventAdd(ptGame, hObject, 7, ptGame->nFrame + 10);
	}
	else if (tCoord.dwX == pQuestRecord->tThirdSpawnSpot.dwX && tCoord.dwY == pQuestRecord->tThirdSpawnSpot.dwY)
	{
		if (!QuestsSpawnPreset(ptGame, hObject, &pQuestRecord->tThirdSpawnSpot, 650))
			EventAdd(ptGame, hObject, 7, ptGame->nFrame + 10);
	}
}

BOOL __fastcall A4Q3MonsterKilled(GAME *ptGame  )
{
	QUEST *pQuest;

	if (ptGame->fExpansion)
		return FALSE;
	pQuest = QuestsFind(ptGame, 23);
	if (pQuest)
	{
		if (!((A4Q2RECORD *)pQuest->pQuestRecord)->bDiabloKilled)
			return FALSE;
	}
	return TRUE;
}

void __fastcall A4Q3ObjInitAct5Portal(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A4Q2RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 23);
	if (!pQuest)
		return;
	pQuestRecord = (A4Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nPortalMode != 2)
	{
		pQuestRecord->nPortalMode = 2;
		UnitSetMode(ptInit->hObject, 1);
		return;
	}
	UnitSetMode(ptInit->hObject, 2);
}

int __fastcall A4Q3OperateAct5Portal(OBJOPERATE *pObjectParam)
{
	QUESTBITARRAY *pRecord;
	GAMEROOM *hRoom;
	CLIENT *ptClient;
	PLRINFO *ptInfo;
	GAME *ptGame;

	ptGame = pObjectParam->ptGame;
	if (!ptGame->fExpansion)
		return 0;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(pObjectParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (!StepTestGridBit(pRecord, 26, 0) && !StepTestGridBit(pRecord, 26, 13))
	{
		SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
		return 0;
	}
	hRoom = (GAMEROOM *)UnitGetPathRoom(pObjectParam->hPlayer);
	if (!hRoom)
		return 0;
	if (DrlgGetActNum(DungeonRoomGetLevelId(hRoom)) != 3)
		return 0;
	if (!StepTestGridBit(pRecord, 28, 0))
	{
		QuestRecordSetBit(pRecord, 28, 0);
		QuestRecordSetBit(pRecord, 28, 13);
		ptClient = SUnitGetClient(pObjectParam->hPlayer);
		ptInfo = (PLRINFO *)UnitGetPlrInfo(pObjectParam->hPlayer);
		if (ptClient && !PlayerIsBusy(pObjectParam->hPlayer))
		{
			A4Q2CMD56 tCmd;

			SUnitResetInteract(pObjectParam->hPlayer);
			ptInfo->bBusy = TRUE;
			tCmd.bCmd = 93;
			tCmd.bQuest = 23;
			tCmd.bStatusFlags = 2;
			SCmdSendQuestStatus(ptClient, &tCmd);
			SCmdSendVideo(ptClient, 5);
		}
	}
	PlrMsgWarpToLevel(pObjectParam->ptGame, pObjectParam->hPlayer, 109, 5);
	QuestsSendPlayerRecord(pObjectParam->ptGame, pObjectParam->hPlayer);
	A4Q2SetTownWaypointI(pObjectParam->ptGame, pObjectParam->hPlayer);
	return 0;
}

void __fastcall A4Q3InitObjectMode(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 24);
	if (pQuest && pQuest->bActive)
	{
		UnitSetMode(ptInit->hObject, ((A4Q3RECORD *)pQuest->pQuestRecord)->wHellforgeMode);
		if (pQuest->bStatus == 13 || pQuest->bStatus == 2 || pQuest->bStatus == 3)
			return;
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 2, NULL, A4Q3SendStatus, TRUE);
		return;
	}
	UnitSetMode(ptInit->hObject, 3);
}

BOOL __fastcall A4Q3SendStatus(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if ((StepTestGridBit(pRecord, 27, 0) || StepTestGridBit(pRecord, 27, 15)) && !StepTestGridBit(pRecord, 27, 13) && !StepTestGridBit(pRecord, 27, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 24);
	return FALSE;
}

void __fastcall A4Q3CreditPartyMember(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	QUESTBITARRAY *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 27, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 27, 1) == 1)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 3)
		return;
	QuestsRemoveItem(ptGame, hUnit, A4Q3_CODE_HFH);
	QuestsRemoveItem(ptGame, hUnit, A4Q3_CODE_MSS);
	QuestRecordSetBit(pRecord, 27, 13);
	QuestRecordSetBit(pRecord, 27, 1);
	QuestRecordClearMidBits(pRecord, 27);
	pQuest = QuestsFind(ptGame, 24);
	if (pQuest)
		((A4Q3RECORD *)pQuest->pQuestRecord)->nGemsPerDrop++;
}

int __fastcall A4Q3OperateHellforge(OBJOPERATE *pObjectParam  )
{
	GAME *ptGame;
	QUEST *pQuest;
	A4Q3RECORD *pQuestRecord;
	MISSOBJECTSTXT *ptObjectTxt;
	UNIT *hPlayer;
	UNIT *hItem;
	QUESTBITARRAY *pRecord;
	WORD wParty;

	pQuest = QuestsFind(pObjectParam->ptGame, 24);
	if (!pQuest)
		return 0;
	ptGame = pObjectParam->ptGame;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(pObjectParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 27, 0) == 1 || StepTestGridBit(pRecord, 27, 1) == 1)
	{
		SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
		return 0;
	}
	pQuestRecord = (A4Q3RECORD *)pQuest->pQuestRecord;
	ptObjectTxt = (MISSOBJECTSTXT *)ObjTblsGetObject(pObjectParam->hObject->dwClassId);
	switch (pObjectParam->hObject->dwMode)
	{
	case 0:
		if (ITEMSFindByType(pObjectParam->hPlayer, A4Q3_CODE_MSS))
		{
			UnitSetMode(pObjectParam->hObject, 1);
			EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 1, pObjectParam->ptGame->nFrame + (int)((DWORD)ptObjectTxt->FrameCnt[1] >> 8));
			pQuestRecord->wHellforgeMode = 2;
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 3, NULL, A4Q3SendStatus, TRUE);
			QuestsRemoveItem(pObjectParam->ptGame, pObjectParam->hPlayer, A4Q3_CODE_MSS);
			return 0;
		}
		SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
		if (pQuest->bActive && !pQuest->bState)
		{
#line 239
			QuestsSetState(pQuest, 1, D2_THIS_FILE, __LINE__);
		}
		return 0;
	case 2:
		hItem = ITEMSFindByType(pObjectParam->hPlayer, A4Q3_CODE_HFH);
		hPlayer = pObjectParam->hPlayer;
		if (!hItem || !hPlayer->ptInventory)
		{
			SUnitSetEvent(hPlayer, 18, hPlayer);
			return 0;
		}
		hItem = (UNIT *)INVENTORYFindEquippedMatch(hPlayer->ptInventory);
		if (!hItem || ((ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->code != A4Q3_CODE_HFH)
		{
			SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
			return 0;
		}
		if (++pQuestRecord->nOperations <= 2)
			return 0;
		UnitSetMode(pObjectParam->hObject, 3);
		pQuestRecord->wHellforgeMode = 3;
		QuestsRemoveItem(pObjectParam->ptGame, pObjectParam->hPlayer, A4Q3_CODE_HFH);
		ptGame = pObjectParam->ptGame;
		hPlayer = pObjectParam->hPlayer;
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		QuestRecordSetBit(pRecord, 27, 13);
		QuestRecordSetBit(pRecord, 27, 1);
		QuestRecordClearMidBits(pRecord, pQuest->eFilter);
		pQuestRecord->bFinished = 1;
		pQuestRecord->bGemsPending = 1;
		pQuestRecord->nDropsLeft = 4;
		pQuestRecord->nGemsPerDrop = 1;
		wParty = SUnitGetParty(pObjectParam->hPlayer);
		if (wParty != PARTY_NONE)
			PartyForEach(pObjectParam->ptGame, wParty, A4Q3CreditPartyMember, NULL);
#line 291
		QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 13, NULL, A4Q3SendStatus, TRUE);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 7, pObjectParam->ptGame->nFrame + (int)((DWORD)ptObjectTxt->FrameCnt[3] >> 8));
		SUnitIterate(pObjectParam->ptGame, 0, pObjectParam->hPlayer, A4Q3FlagInAct);
		QuestsSetAll(pObjectParam->ptGame, 14);
		return 0;
	}
	return 0;
}

BOOL __fastcall A4Q3FlagInAct(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 27, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 27, 1) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 27, 14);
	QuestsSendFlagInAct(hUnit, 24, 0);
	return FALSE;
}

BYTE __fastcall A4Q3Active(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A4Q3_NPC && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 27, 0) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 27, 1) && pQuest->bActive && pQuest->bState == 1 && !((A4Q3RECORD *)pQuest->pQuestRecord)->bStoneGiven)
		return TRUE;
	return FALSE;
}

static void __fastcall A4Q3ItemAcquired(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	QUESTBITARRAY *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;
	ptGame = pQuest->ptGame;
	hPlayer = pqParam->hPlayer;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))
		->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 27, 0))
		return;
	if (StepTestGridBit(pRecord, 27, 13))
		return;
	if (StepTestGridBit(pRecord, 27, 1))
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bStatus == 13)
		return;
	if (pQuest->bState)
		return;
#line 133
	QuestsSetState(pQuest, 1, D2_THIS_FILE, __LINE__);
}

static BYTE __fastcall A4Q3Sequence(QUEST *pQuestThis  )
{
	QUEST *pQuest;

	if (!pQuestThis->bState && pQuestThis->bActive == 1)
	{
#line 339
		QuestsSetState(pQuestThis, 1, D2_THIS_FILE, __LINE__);
		return TRUE;
	}
	if (pQuestThis->bState != 5 && pQuestThis->bActive)
		return TRUE;
	pQuest = QuestsFind(pQuestThis->ptGame, (int)pQuestThis->dwNextQuestId);
	if (pQuest)
	{
#line 347
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuest->pSequence), "pQuest->pSequence");
		return pQuest->pSequence(pQuest);
	}
	return FALSE;
}

static void __fastcall A4Q3ChangedLevel(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	QUESTBITARRAY *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;

	if (pqParam->field_14 != A4Q3_LEVEL_ENTERED)
		return;
	QuestsPlayerLeft(pQuest, pqParam);
	if (pQuest->bState != 2)
		return;
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
		return;
#line 431
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	SUnitIterate(pQuest->ptGame, 0, NULL, A4Q3FlagPlayer);
}

static BOOL __fastcall A4Q3FlagPlayer(GAME *ptGame  , UNIT *hUnit , void *pArg)
{
	QUEST *pQuest;
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 27, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 27, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 24);
	if (!pQuest)
		return FALSE;
	if (pQuest->bState == 2)
	{
		if (((A4Q3RECORD *)pQuest->pQuestRecord)->bStoneGiven == 1)
		{
			QuestRecordSetBit(pRecord, 27, 5);
			return FALSE;
		}
		QuestRecordSetBit(pRecord, 27, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
		QuestRecordSetBit(pRecord, 27, 3);
	return FALSE;
}

static void __fastcall A4Q3NpcMessage(QUEST *pQuestInfo  , QUESTPARAM *pqParam )
{
	A4Q3RECORD *pQuestRecord;
	QUESTBITARRAY *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;

	wMessage = (WORD)pqParam->field_18;
	wNpcClass = (WORD)pqParam->field_14;
	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))
		->apQuestRecords[ptGame->bDifficultyLevel];
	if (wNpcClass != A4Q3_NPC)
		return;
	pQuestRecord = (A4Q3RECORD *)pQuestInfo->pQuestRecord;
	if (wMessage == 678)
	{
		pQuestRecord->bCainMessageDone = 1;
#line 460
		QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wMessage == 679)
	{
		if (!QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A4Q3_CODE_MSS, 0, 2, TRUE))
			return;
		pQuestRecord->bCainMessageDone = 1;
		if (pQuestInfo->bState < 2)
		{
#line 472
			QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		}
		pQuestRecord->bStoneGiven = 1;
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wMessage != 680)
		return;
	if (!StepTestGridBit(pRecord, pQuestInfo->eFilter, 1))
		return;
	if (StepTestGridBit(pRecord, pQuestInfo->eFilter, 13) && pQuestInfo->bState != 5)
	{
		pQuestInfo->bStatusFlags = 0;
		QuestsSetStatus(pQuestInfo, 13, NULL, A4Q3SendStatus, FALSE);
#line 487
		QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
#line 488
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		pQuestInfo->pSequence(pQuestInfo);
	}
	QuestRecordSetBit(pRecord, pQuestInfo->eFilter, 0);
	QuestRecordClearBit(pRecord, pQuestInfo->eFilter, 1);
	QuestsPlayersAdd(&pQuestInfo->tPlayers, pqParam->hPlayer->dwId);
	QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
}

static void __fastcall A4Q3Talk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	QUESTBITARRAY *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	int nNpcClass;
	GAME *ptGame = pqParam->ptGame;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(pqParam->hPlayer))
		->apQuestRecords[ptGame->bDifficultyLevel];
	nNpcClass = (int)pqParam->hEventUnit->dwClassId;
	dwBit0 = StepTestGridBit(pRecord, pQuest->eFilter, 0);
	dwBit13 = StepTestGridBit(pRecord, pQuest->eFilter, 13);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1))
	{
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 2);
		return;
	}
	if (QuestsHasPlayer(pQuest, pqParam->hPlayer->dwId) == 1)
	{
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
		return;
	}
	if (!pQuest->bState)
		return;
	if (dwBit0 == 1)
		return;
	if (pQuest->bState >= 4 && !dwBit13)
		return;
	if (StepTestGridBit(pRecord, 27, 1))
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bState == 1)
	{
		if (ITEMSFindByType(pqParam->hPlayer, A4Q3_CODE_MSS))
		{
			QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 0);
			return;
		}
		if (((A4Q3RECORD *)pQuest->pQuestRecord)->bStoneGiven)
			return;
		if (pQuest->bStatus >= 3)
			return;
	}
	else
	{
		if (ITEMSFindByType(pqParam->hPlayer, A4Q3_CODE_MSS))
			return;
		if (pQuest->bStatus >= 3)
			return;
		if (((A4Q3RECORD *)pQuest->pQuestRecord)->bStoneGiven)
			return;
	}
	QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 1);
}

static void __fastcall A4Q3Activate(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A4Q3RECORD *pQuestRecord;

	if ((WORD)pqParam->hEventUnit->dwClassId != A4Q3_NPC)
		return;
	pQuestRecord = (A4Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bCainMessageDone != 1)
		return;
	if (pQuestRecord->bStoneGiven)
		QuestsSetStatus(pQuest, 4, NULL, A4Q3SendStatus, TRUE);
	else
		QuestsSetStatus(pQuest, 1, NULL, A4Q3SendStatus, TRUE);
	pQuest->bStatusFlags = 0;
	pQuestRecord->bCainMessageDone = 0;
	pQuest->pCallback[2] = NULL;
	SUnitIterate(pQuest->ptGame, 0, NULL, A4Q3FlagPlayer);
}

static void __fastcall A4Q3PlayerDropped(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A4Q3RECORD *pQuestRecord;

	pQuestRecord = (A4Q3RECORD *)pQuest->pQuestRecord;
	if (ITEMSGetTypeCode(pqParam->hEventUnit) == A4Q3_CODE_HFH)
		pQuestRecord->nHammers--;
}

static void __fastcall A4Q3PlayerJoined(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A4Q3RECORD *pQuestRecord;

	pQuestRecord = (A4Q3RECORD *)pQuest->pQuestRecord;
	if (ITEMSFindByType(pqParam->hPlayer, A4Q3_CODE_HFH))
		pQuestRecord->nHammers++;
}

static void __fastcall A4Q3PlayerStarted(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A4Q3RECORD *pQuestRecord;
	GAME *ptGame = pqParam->ptGame;
	QUESTBITARRAY *pRecord;

	UNIT *f61 = pqParam->hPlayer;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(f61))
		->apQuestRecords[ptGame->bDifficultyLevel];
	pQuestRecord = (A4Q3RECORD *)pQuest->pQuestRecord;
	if (ITEMSFindByType(pqParam->hPlayer, A4Q3_CODE_HFH))
		pQuestRecord->nHammers++;
	if (!(StepTestGridBit(pRecord, pQuest->eFilter, 0)))
	{
		if (!(StepTestGridBit(pRecord, pQuest->eFilter, 15)))
		{
			if (!ITEMSFindByType(pqParam->hPlayer, A4Q3_CODE_MSS))
			{
				pQuest->bState = 1;
				return;
			}
			if (StepTestGridBit(pRecord, 27, 5) == 1)
			{
				((A4Q3RECORD *)pQuest->pQuestRecord)->bStoneGiven = 1;
				pQuest->bStatus = 4;
				pQuest->bState = 2;
				return;
			}
			if (StepTestGridBit(pRecord, 27, 3) == 1)
			{
				pQuest->bStatus = 1;
				pQuest->bState = 3;
				return;
			}
			if (StepTestGridBit(pRecord, 27, 2) == 1) {
				pQuest->bStatus = 1;
				pQuest->bState = 2; }
		} }
}

static void __fastcall A4Q3UnitKilled(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	A4Q3RECORD *pQuestRecord;
	int nLevel;

	pQuestRecord = (A4Q3RECORD *)pQuest->pQuestRecord;
	if (!pQuest->bActive)
		return;
	pqParam->hEventUnit->dwDropItemCode = A4Q3_CODE_HFH;
	if (ITEMSDropFromUnit(pqParam->ptGame, pqParam->hEventUnit, 7, &nLevel, NULL, 91, FALSE))
		pQuestRecord->nHammers++;
}

void __fastcall A4Q3Init(QUEST *pQuest  )
{
	A4Q3RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pQuestRecord = NULL;
	pQuest->bStatus = 0;
	pQuest->bState = 0;
	pQuest->pActiveFilter = A4Q3Active;
	pQuest->pStatusFilter = NULL;
	pQuest->ptNpcTables = sgtA4Q3Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->pSequence = A4Q3Sequence;
	pQuest->dwNextQuestId = 23;
	pQuest->eFilter = 27;
	pQuest->bDoneStateMin = 4;
	pQuest->pCallback[10] = A1Q2PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A4Q3ChangedLevel;
	pQuest->pCallback[0] = A4Q3Talk;
	pQuest->pCallback[2] = A4Q3Activate;
	pQuest->pCallback[11] = A4Q3NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A4Q3PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A4Q3PlayerJoined;
	pQuest->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM] = A4Q3PlayerDropped;
	pQuest->pCallback[8] = A4Q3UnitKilled;
	pQuest->pCallback[4] = A4Q3ItemAcquired;
#line 813
	pQuestRecord = (A4Q3RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A4Q3RECORD));
	pQuest->pQuestRecord = (QUESTBITARRAY *)pQuestRecord;
	for (i = 0; i < (int)(sizeof(A4Q3RECORD) / sizeof(DWORD)); i++)
		((DWORD *)pQuestRecord)[i] = 0;
}

#include "QuestsFX.h"
#define QUESTSFX_NPC		408

static DWORD sgadwQuestsFXRunes1[11] =
{
	540094578, 540160114, 540225650, 540291186, 540356722, 540422258, 540487794, 540553330, 540618866, 540029298, 540094834,
};
static DWORD sgadwQuestsFXRunes2[11] =
{
	540160370, 540225906, 540291442, 540356978, 540422514, 540488050, 540553586, 540619122, 540029554, 540095090, 540160626,
};
static DWORD sgadwQuestsFXGems4[7] =
{
	544632935, 544370791, 543322215, 544829543, 543649895, 544698471, 544893811,
};
static DWORD sgadwQuestsFXGems2[7] =
{
	544635495, 544369767, 543321191, 544828519, 543648871, 544697447, 543976307,
};
static DWORD sgadwQuestsFXGems1[7] =
{
	544633703, 544371559, 543322983, 544830311, 543650663, 544699239, 544566131,
};

static QUESTNPCTABLE sgtQuestsFXNpcs[3] =
{
	{ { { 408, 668, { 0, 0 }, 1 } }, 1 },
	{ { { 408, 669, { 0, 0 }, 1 } }, 1 },
	{ { { 575, 0, { 0, 0 }, 2 } }, 0 },
};

void __fastcall QuestsFXDropGems(QUEST *pQuest  , UNIT *hObject)
{
	A4Q3RECORD *pQuestRecord;
	DWORD *pdwRunes;
	int nDropped;
	int i;

	pQuestRecord = (A4Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bFinished)
		UnitSetMode(hObject, 4);
	if (pQuestRecord->bGemsPending)
	{ int nLevel;
		nLevel = 50;
		nDropped = 0;
		for (i = 0; i < pQuestRecord->nGemsPerDrop; i++)
		{
			switch (pQuestRecord->nDropsLeft)
			{
			case 4:
				hObject->dwDropItemCode = sgadwQuestsFXGems4[SeedRand(QuestsGetSeed(pQuest->ptGame), 7)];
				break;
			case 2:
			case 3:
				hObject->dwDropItemCode = sgadwQuestsFXGems2[SeedRand(QuestsGetSeed(pQuest->ptGame), 7)];
				break;
			case 1:
				hObject->dwDropItemCode = sgadwQuestsFXGems1[SeedRand(QuestsGetSeed(pQuest->ptGame), 7)];
				break;
			default:
				return;
			}
			if (ITEMSDropFromUnit(pQuest->ptGame, hObject, 2, &nLevel, NULL, 91, FALSE))
				nDropped++;
		}
		if (!nDropped)
			return;
		pQuestRecord->nDropsLeft--;
		if (pQuestRecord->nDropsLeft <= 0)
		{
			pQuestRecord->bGemsPending = 0;
			if (pQuest->ptGame->fExpansion)
			{
				pdwRunes = sgadwQuestsFXRunes1;
				if (pQuest->ptGame->bDifficultyLevel > 0 && pQuest->ptGame->bDifficultyLevel <= 2)
					pdwRunes = sgadwQuestsFXRunes2;
				hObject->dwDropItemCode = pdwRunes[SeedRand(QuestsGetSeed(pQuest->ptGame), 11)];
				ITEMSDropFromUnit(pQuest->ptGame, hObject, 2, &nLevel, NULL, 91, FALSE);
			}
			return;
		}
		EventAdd(pQuest->ptGame, hObject, 7, pQuest->ptGame->nFrame + 20); }
}

void __fastcall QuestsFXInit(QUEST *pQuest  )
{
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[0] = QuestsFXTalk;
	pQuest->ptNpcTables = sgtQuestsFXNpcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
	pQuest->bStatus = 0;
	pQuest->pQuestRecord = NULL;
	pQuest->eFilter = 33;
	pQuest->pStatusFilter = A2Q8StatusFilter;
	pQuest->pActiveFilter = QuestsFXActive;
}

void __fastcall QuestsFXTalk(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	QUEST *pQuestFound;
	QUESTBITARRAY *pRecord;
	DWORD nClass;
	GAME *ptGame;
	UNIT *hPlayer;

	nClass = pqParam->hEventUnit->dwClassId;
	if (nClass != QUESTSFX_NPC)
		return;
	if (nClass != QUESTSFX_NPC)
		return;
	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))
		->apQuestRecords[ptGame->bDifficultyLevel];
	if (!StepTestGridBit(pRecord, 27, 0) && !StepTestGridBit(pRecord, 27, 1) && !StepTestGridBit(pRecord, 27, 13))
	{
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, QUESTSFX_NPC, 0);
		return;
	}
	pQuestFound = QuestsFind(pQuest->ptGame, 23);
	if (pQuestFound && ((A4Q2RECORD *)pQuestFound->pQuestRecord)->bDiabloKilled)
		return;
	QuestsNpcTable(pQuest, (void *)pqParam->field_14, QUESTSFX_NPC, 1);
}

BYTE __fastcall A2Q8StatusFilter(QUEST *pQuest  , UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	return FALSE;
}

BYTE __fastcall QuestsFXActive(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	QUESTBITARRAY *pRecord;
	GAME *ptGame;
	ptGame = pQuest->ptGame;

	if (nNpcClass != QUESTSFX_NPC)
		return FALSE;
	GAME * ptGameCopy = ptGame;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGameCopy->bDifficultyLevel];
	if (!StepTestGridBit(pRecord, 27, 0) && !StepTestGridBit(pRecord, 27, 1) && !StepTestGridBit(pRecord, 27, 13))
		return TRUE;
	if (!StepTestGridBit(pRecord, 26, 13) && !StepTestGridBit(pRecord, 26, 0))
		return TRUE;
	return FALSE;
}
