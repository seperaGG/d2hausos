#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Quests\\a5q5.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterMode.h"
#include "../PLAYER/Player.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitInactive.h"
#include "QUESTS.h"
#include "a2q6.h"
#include "a5q5.h"

#define A5Q5_NPC 515
#define A5Q5_LEVEL 120

static QUESTNPCTABLE sgtA5Q5Npcs[9] =
	{
		{{{515, 20153, {0, 0}, 0}}, 1},
		{{{511, 20157, {0, 0}, 2}, {520, 20155, {0, 0}, 2}, {513, 20158, {0, 0}, 2}, {515, 20154, {0, 0}, 2}, {512, 20156, {0, 0}, 2}}, 5},
		{{{511, 20162, {0, 0}, 2}, {520, 20160, {0, 0}, 2}, {512, 20161, {0, 0}, 2}, {513, 20163, {0, 0}, 2}, {515, 20159, {0, 0}, 2}}, 5},
		{{{511, 20167, {0, 0}, 2}, {520, 20165, {0, 0}, 2}, {512, 20166, {0, 0}, 2}, {513, 20168, {0, 0}, 2}, {515, 20164, {0, 0}, 2}}, 5},
		{{{537, 20002, {0, 0}, 0}, {538, 20002, {0, 0}, 0}, {539, 20002, {0, 0}, 0}}, 3},
		{{{511, 20167, {0, 0}, 0}, {520, 20165, {0, 0}, 0}, {512, 20166, {0, 0}, 0}, {513, 20168, {0, 0}, 0}, {515, 20164, {0, 0}, 0}}, 5},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
};

static int sgnA5Q5NpcTable[7] = {-1, 0, 1, 2, 3, 4, 0};

void __fastcall A4Q3PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);
UNIT *__fastcall QuestsSpawnPreset(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord, int nClass);
void __fastcall PlrEvalLevelUp(UNIT *hPlayer, GAME *ptGame);

void __fastcall A5Q5ResetAncients(GAME *ptGame, QUEST *pQuest, A5Q5RECORD *pQuestRecord);
void __fastcall A5Q5Reward(GAME *ptGame, UNIT *hPlayer);
BYTE __fastcall A5Q5Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
static void __fastcall A5Q5Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q5SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q5NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q5FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q5Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q5UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A5Q5Timer(GAME *ptGame, QUEST *pQuest);
static BOOL __fastcall A5Q5FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q5CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q5ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A5Q5Sequence(QUEST *pQuestInfo);
static void __fastcall A5Q5PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A5Q5RemovePortal(GAME *ptGame, UNIT *hPlayer, void *pArg);
BOOL __fastcall A5Q5CountPlayers(GAME *ptGame, UNIT *hUnit, void *pArg);

static __inline void *A5Q5RecordI(GAME *ptGame, UNIT *hPlayer)
{
	return ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
}

static __inline void A5Q5PutToSleep(GAME *ptGame, QUEST *pQuest)
{
	((A5Q5RECORD *)pQuest->pQuestRecord)->bActivatable = 0;
	((A5Q5RECORD *)pQuest->pQuestRecord)->bStarted = 0;
	A5Q5ResetAncients(ptGame, pQuest, (A5Q5RECORD *)pQuest->pQuestRecord);
}

void __fastcall A5Q5SpawnAncient(QUEST *pQuest, UNIT *hObject)
{
	A5Q5RECORD *pQuestRecord;
	GAMECOORD tCoord;
	UNIT *hMonster;
	int nStatue;
	int nClass;

	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (hObject->dwMode == 4)
		return;
	if (pQuestRecord->nSpawned >= A5Q5_STATUES)
		return;
	switch (hObject->dwClassId)
	{
	case 474:
		nStatue = 1;
		nClass = 657;
		break;
	case 475:
		nStatue = 0;
		nClass = 655;
		break;
	case 476:
		nStatue = 2;
		nClass = 656;
		break;
	default:
		return;
	}
	if (pQuestRecord->nPortals > 0)
	{
		A5Q5ResetAncients(pQuest->ptGame, pQuest, pQuestRecord);
		return;
	}
	UnitGetPosition(hObject, &tCoord);
	hMonster = QuestsSpawnPreset(pQuest->ptGame, hObject, &tCoord, nClass);
	if (!hMonster)
	{
		EventAdd(pQuest->ptGame, hObject, 7, pQuest->ptGame->nFrame + 10);
		return;
	}
	if (hObject->dwMode != 4)
	{
		UnitSetMode(hObject, 4);
		pQuestRecord->anStatueModes[nStatue] = 4;
	}
	pQuestRecord->abAncientAlive[pQuestRecord->nSpawned] = 1;
	pQuestRecord->adwAncientIds[pQuestRecord->nSpawned] = hMonster->dwId;
	pQuestRecord->nSpawned++;
	pQuestRecord->nLeft++;
	pQuestRecord->bAncientsUp = 1;
}

void __fastcall A5Q5ResetAncients(GAME *ptGame, QUEST *pQuest, A5Q5RECORD *pQuestRecord)
{
	MONMODECHANGE tModeChange;
	UNIT *hMonster;
	UNIT *hObject;
	DWORD dwId;
	int i;

	for (i = 0; i < A5Q5_STATUES; i++)
	{
		if (!pQuestRecord->abAncientAlive[i])
			continue;
		dwId = pQuestRecord->adwAncientIds[i];
		hMonster = SUnitFind(ptGame, 1, dwId);
		if (hMonster)
		{
			if (StatsGetState(hMonster, 54))
				SUnitSetStateEndLinked(hMonster, FALSE);
			if (UnitGetPathRoom(hMonster))
			{
				MonsterModeInit(hMonster, 12, &tModeChange);
				MonsterModeSet(ptGame, &tModeChange, TRUE);
				DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hMonster), 1, dwId);
				UnitClearCollision(hMonster);
				UnitRoomRemoveUnit(hMonster);
			}
			pQuestRecord->nSpawned--;
			pQuestRecord->nLeft--;
		}
		else
			SUnitInactiveRemoveClass(ptGame, 1, (WORD)(540 + i), 4);
		pQuestRecord->abAncientAlive[i] = 0;
	}
	pQuestRecord->bAncientsUp = 0;
	for (i = 0; i < A5Q5_STATUES; i++)
	{
		pQuestRecord->abStatueWaking[i] = 0;
		hObject = SUnitFind(pQuest->ptGame, 2, pQuestRecord->adwStatueIds[i]);
		if (hObject)
			UnitSetMode(hObject, 0);
		pQuestRecord->anStatueModes[i] = 0;
	}
	pQuestRecord->nAltarMode = 0;
	hObject = SUnitFind(ptGame, 2, pQuestRecord->dwAltarId);
	if (hObject)
		UnitSetMode(hObject, 0);
}

void __fastcall A5Q5CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 39, 0))
		return;
	if (StatsUnitGetBaseValue(hUnit, 12) < (ptGame->bDifficultyLevel + 1) * 20)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 4)
		return;
	QuestRecordSetBit(pRecord, 39, 0);
	QuestRecordSetBit(pRecord, 39, 13);
	A5Q5Reward(ptGame, hUnit);
}

void __fastcall A5Q5Reward(GAME *ptGame, UNIT *hPlayer)
{
	DWORD dwExperience;
	DWORD dwNeeded;
	int nMaxLevel;
	int nLevel;
	int nNext;
	DWORD dwClassId;

	QuestsSendPlayerRecord(ptGame, hPlayer);
	dwExperience = 1400000;
	switch (ptGame->bDifficultyLevel)
	{
	case 1:
		dwExperience = 20000000;
		break;
	case 2:
		dwExperience = 40000000;
		break;
	}
	dwClassId = hPlayer->dwClassId;
	nMaxLevel = DataTblsGetMaxLevel(dwClassId);
	nLevel = StatsUnitGetValue(hPlayer, 12);
	while (nLevel < nMaxLevel && dwExperience)
	{
		nNext = StatsUnitGetBaseValue(hPlayer, 30);
		dwNeeded = nNext - StatsUnitGetBaseValue(hPlayer, 13);
		if (dwExperience >= dwNeeded)
		{
			StatsUnitSetValue(hPlayer, 13, nNext);
			StatsUnitSetValue(hPlayer, 29, dwNeeded);
			PlrEvalLevelUp(hPlayer, ptGame);
			dwExperience -= dwNeeded;
			nLevel = StatsUnitGetValue(hPlayer, 12);
		}
		else
		{
			dwExperience += StatsUnitGetBaseValue(hPlayer, 13);
			StatsUnitSetValue(hPlayer, 13, dwExperience);
			dwExperience = 0;
		}
	}
}

BYTE __fastcall A5Q5Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A5Q5_NPC && pQuest->bState == 1)
	{
		if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 0))
			return TRUE;
		return FALSE;
	}
	return FALSE;
}

static void __fastcall A5Q5Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;

	if ((WORD)pqParam->hEventUnit->dwClassId != A5Q5_NPC)
		return;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bNpcMessageDone == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q5SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
	}
}

static BOOL __fastcall A5Q5SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if ((StepTestGridBit(pRecord, 39, 0) || StepTestGridBit(pRecord, 39, 15)) && !StepTestGridBit(pRecord, 39, 13) && !StepTestGridBit(pRecord, 39, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 35);
	return FALSE;
}

static void __fastcall A5Q5NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;
	UNIT *ahStatues[A5Q5_STATUES];
	WORD wNpcClass;
	WORD wMessage;
	int i;

	wMessage = (WORD)pqParam->field_18;
	wNpcClass = (WORD)pqParam->field_14;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (wMessage == 20153)
	{
		if (wNpcClass == A5Q5_NPC)
		{
			if (!pQuest->bActive || pQuest->bState != 1)
				return;
#line 412
			QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
			if (pQuest->bStatus != 1)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A5Q5SendStatus, TRUE);
			}
			SUnitIterate(pQuest->ptGame, 0, NULL, A5Q5FlagPlayer);
			pQuestRecord->bNpcMessageDone = 1;
			return;
		}
	}
	else if (wMessage == 20002)
	{
		if (pQuest->bActive && pQuest->bState < 4 && pQuest->bStatus != 3)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 3, NULL, A5Q5SendStatus, TRUE);
		}
		if (pQuestRecord->nPortals > 0)
			return;
		for (i = 0; i < A5Q5_STATUES; i++)
		{
			if (pQuestRecord->anStatueModes[i])
				return;
		}
		for (i = 0; i < A5Q5_STATUES; i++)
		{
			ahStatues[i] = SUnitFind(pQuest->ptGame, 2, pQuestRecord->adwStatueIds[i]);
			if (!ahStatues[i])
				return;
			DungeonRoomSetHold((GAMEROOM *)UnitGetPathRoom(ahStatues[i]), 0);
		}
		for (i = 0; i < A5Q5_STATUES; i++)
		{
			UnitSetMode(ahStatues[i], 3);
			UnitClearCollision(ahStatues[i]);
			EventAdd(pQuest->ptGame, ahStatues[i], 7, pQuest->ptGame->nFrame + 20);
			pQuestRecord->anStatueModes[i] = 3;
		}
		pQuestRecord->nSpawned = 0;
		pQuestRecord->nLeft = 0;
		pQuestRecord->bStarted = 1;
		pQuestRecord->bActivatable = 1;
		return;
	}
	else if (wMessage == 20169)
	{
		QuestRecordSetBit((QUESTBITARRAY *)A5Q5RecordI(pQuest->ptGame, pqParam->hPlayer), 39, 4);
		return;
	}
	switch (wNpcClass)
	{
	case 511:
		if (wMessage == 20167)
			QuestRecordSetBit((QUESTBITARRAY *)A5Q5RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 5);
		break;
	case 520:
		if (wMessage == 20165)
			QuestRecordSetBit((QUESTBITARRAY *)A5Q5RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 6);
		break;
	case 512:
		if (wMessage == 20166)
			QuestRecordSetBit((QUESTBITARRAY *)A5Q5RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 7);
		break;
	case 513:
		if (wMessage == 20168)
			QuestRecordSetBit((QUESTBITARRAY *)A5Q5RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 8);
		break;
	case 515:
		if (wMessage == 20164)
			QuestRecordSetBit((QUESTBITARRAY *)A5Q5RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 9);
		break;
	}
}

static BOOL __fastcall A5Q5FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 39, 0) == 1)
		return FALSE;
	if (StatsUnitGetBaseValue(hUnit, 12) < (ptGame->bDifficultyLevel + 1) * 20)
		return FALSE;
	pQuest = QuestsFind(ptGame, 35);
	if (!pQuest)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 39, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
		QuestRecordSetBit(pRecord, 39, 3);
	return FALSE;
}

static void __fastcall A5Q5Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;
	QUESTBITARRAY *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	int nNpcClass;
	int nTable;

	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	pRecord = (QUESTBITARRAY *)A5Q5RecordI(pQuest->ptGame, pqParam->hPlayer);
	dwBit0 = StepTestGridBit(pRecord, pQuest->eFilter, 0);
	nNpcClass = (int)pqParam->hEventUnit->dwClassId;
	if (!pQuest->bActive)
		return;
	if (dwBit0)
	{
		dwBit13 = StepTestGridBit(pRecord, pQuest->eFilter, 13);
		switch (nNpcClass)
		{
		case 511:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 5))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			break;
		case 520:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 6))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			break;
		case 512:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 7))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			break;
		case 513:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 8))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			break;
		case 515:
			if (!StepTestGridBit(pRecord, pQuest->eFilter, 9))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 5);
			else if (dwBit13)
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			break;
		}
		return;
	}
	if (nNpcClass >= 537 && nNpcClass <= 539 && !pQuestRecord->bStarted)
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 4);
	nTable = sgnA5Q5NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 9)
		return;
	QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, nTable);
}

static void __fastcall A5Q5UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;
	MISSILECREATE tCreate;
	QUEST *pNextQuest;
	UNIT *hStatue;
	UNIT *hMissile;
	DWORD dwStatueId;
	QUESTBITARRAY *pRecord;

	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->bActivatable || !pQuestRecord->bStarted || pQuestRecord->nPortals)
		return;
	if (!pQuestRecord->bTimerSet)
	{
		pQuestRecord->bTimerSet = 1;
		QuestsAddTimer(pQuest, A5Q5Timer, 2);
	}
	switch (pqParam->hEventUnit->dwClassId)
	{
	case 540:
		pQuestRecord->abStatueWaking[2] = 1;
		dwStatueId = pQuestRecord->adwStatueIds[2];
		break;
	case 541:
		pQuestRecord->abStatueWaking[0] = 1;
		dwStatueId = pQuestRecord->adwStatueIds[0];
		break;
	case 542:
		pQuestRecord->abStatueWaking[1] = 1;
		dwStatueId = pQuestRecord->adwStatueIds[1];
		break;
	default:
		return;
	}
	hStatue = SUnitFind(pQuest->ptGame, 2, dwStatueId);
	if (hStatue)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 1056;
		tCreate.eMissile = 541;
		tCreate.hSource = pqParam->hEventUnit;
		tCreate.hSpawnLocation = pqParam->hEventUnit;
		tCreate.nDX = UnitGetX(hStatue);
		tCreate.nDY = UnitGetY(hStatue);
		tCreate.nLevel = 1;
		hMissile = MissilesCreate(pQuest->ptGame, &tCreate);
		if (hMissile)
			MissileSetScratchFirst(hMissile, dwStatueId);
	}
	QuestsSetAll(pQuest->ptGame, 18);
	pQuestRecord->nLeft--;
	if (pQuestRecord->nLeft)
		return;
	pQuestRecord->bDone = 1;
	if (!pQuest->bActive)
		return;
	if (pqParam->hPlayer)
	{
		pRecord = (QUESTBITARRAY *)A5Q5RecordI(pQuest->ptGame, pqParam->hPlayer);
		if (!StepTestGridBit(pRecord, 39, 0) && StatsUnitGetBaseValue(pqParam->hPlayer, 12) >= (pQuest->ptGame->bDifficultyLevel + 1) * 20)
		{
			QuestRecordSetBit(pRecord, 39, 0);
			QuestRecordSetBit(pRecord, 39, 13);
			A5Q5Reward(pqParam->ptGame, pqParam->hPlayer);
		}
	}
	SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q5CreditNear);
	SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q5FlagSeen);
#line 828
	QuestsSetState(pQuest, 5, D2_THIS_FILE, __LINE__);
	SUnitCreate(2, 561, UnitGetX(pqParam->hEventUnit), UnitGetY(pqParam->hEventUnit), pqParam->ptGame, (GAMEROOM *)UnitGetPathRoom(pqParam->hEventUnit), 1, 0, 0);
	pNextQuest = QuestsFind(pQuest->ptGame, (int)pQuest->dwNextQuestId);
	if (pNextQuest)
	{
#line 841
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuest->pSequence), "pQuestInfo->pSequence");
		pNextQuest->pSequence(pNextQuest);
	}
	if (pQuest->bStatus != 13)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 13, NULL, A5Q5SendStatus, TRUE);
	}
}

static BYTE __fastcall A5Q5Timer(GAME *ptGame, QUEST *pQuest)
{
	A5Q5RECORD *pQuestRecord;
	UNIT *hStatue;
	BYTE fMissing;
	int i;

	fMissing = FALSE;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->nPortals && pQuestRecord->bActivatable)
	{
		for (i = 0; i < A5Q5_STATUES; i++)
		{
			if (!pQuestRecord->abStatueWaking[i])
				continue;
			hStatue = SUnitFind(pQuest->ptGame, 2, pQuestRecord->adwStatueIds[i]);
			if (hStatue)
			{
				UnitSetMode(hStatue, 1);
				EventAdd(ptGame, hStatue, 1, ((DWORD)((MISSOBJECTSTXT *)ObjTblsGetObject(hStatue->dwClassId))->FrameCnt[1] >> 8) + ptGame->nFrame);
				pQuestRecord->abStatueWaking[i] = 0;
				pQuestRecord->anStatueModes[i] = 2;
			}
			else
				fMissing = TRUE;
		}
		if (fMissing)
			return FALSE;
	}
	pQuestRecord->bTimerSet = 0;
	return TRUE;
}

static BOOL __fastcall A5Q5FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 39, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 39, 13) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 39, 14);
	QuestsSendFlagInAct(hUnit, 35, 0);
	return FALSE;
}

static BOOL __fastcall A5Q5CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuestInfo;
	GAMEROOM *hRoom;
	QUESTBITARRAY *pRecord;
	WORD wParty;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return FALSE;
	pQuestInfo = QuestsFind(ptGame, 35);
#line 711
	D2ASSERT(pQuestInfo != NULL);
	if (StatsUnitGetBaseValue(hUnit, 12) < (ptGame->bDifficultyLevel + 1) * 20)
		return FALSE;
	if (DungeonRoomGetLevelId(hRoom) != A5Q5_LEVEL)
		return FALSE;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, pQuestInfo->eFilter, 0))
		return FALSE;
	QuestRecordSetBit(pRecord, pQuestInfo->eFilter, 13);
	QuestRecordSetBit(pRecord, pQuestInfo->eFilter, 0);
	A5Q5Reward(ptGame, hUnit);
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q5CreditPartyMember, NULL);
	return FALSE;
}

static void __fastcall A5Q5ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q5RECORD *pQuestRecord;
	QUESTBITARRAY *pRecord;
	UNIT *hPlayer;
	UNIT *hDoor;
	GAME *ptGame;
	int nLevelOld;
	int nLevelNew;
	BYTE fChanged;

	nLevelOld = (int)pqParam->field_14;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	nLevelNew = (int)pqParam->field_18;
	if (nLevelOld == 109)
	{
		QuestsPlayerLeft(pQuest, pqParam);
		if (!pQuest->bActive)
			return;
		if (pQuest->bState == 2)
		{
			hPlayer = pqParam->hPlayer;
			ptGame = pqParam->ptGame;
			pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
			if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
				return;
#line 885
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
			if (pQuest->bStatus != 1)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A5Q5SendStatus, TRUE);
			}
			SUnitIterate(pQuest->ptGame, 0, NULL, A5Q5FlagPlayer);
		}
	}
	if (nLevelNew != A5Q5_LEVEL)
		return;
	fChanged = FALSE;
	if (pQuest->bStatus < 2 && pQuest->bState > 2)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 2, NULL, A5Q5SendStatus, TRUE);
		fChanged = TRUE;
	}
	if (pQuest->bState < 3)
	{
#line 905
		QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
		fChanged = TRUE;
	}
	if (fChanged)
		SUnitIterate(pQuest->ptGame, 0, NULL, A5Q5FlagPlayer);
	if (!pQuestRecord->bDone && pQuestRecord->bDoorPending)
	{
		hDoor = SUnitFind(pQuest->ptGame, 2, pQuestRecord->dwDoorId);
		if (hDoor && !pQuestRecord->nDoorMode)
		{
			pQuestRecord->nDoorMode = 2;
			UnitSetMode(hDoor, 1);
		}
	}
}

static BYTE __fastcall A5Q5Sequence(QUEST *pQuestInfo)
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState != 5 && pQuestInfo->bActive)
	{
		if (!pQuestInfo->bState)
			pQuestInfo->bState = 1;
		return TRUE;
	}
	pNextQuest = QuestsFind(pQuestInfo->ptGame, (int)pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 967
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static void __fastcall A5Q5PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;

	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (!StepTestGridBit(pRecord, pQuest->eFilter, 0) && !StepTestGridBit(pRecord, pQuest->eFilter, 15))
	{
		if (StepTestGridBit(pRecord, pQuest->eFilter, 3) == 1)
		{
			pQuest->bStatus = 1;
			pQuest->bState = 3;
			return;
		}
		if (StepTestGridBit(pRecord, pQuest->eFilter, 2) == 1)
		{
			pQuest->bStatus = 1;
			pQuest->bState = 2;
		}
		return;
	}
	((A5Q5RECORD *)pQuest->pQuestRecord)->bDoorOpen = 1;
}

void __fastcall A5Q5Init(QUEST *pQuest)
{
	A5Q5RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A4Q3PlayerLeft;   /* FIT: names A4Q3PlayerLeft, the right function is A5Q5PlayerLeft */
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q5ChangedLevel;
	pQuest->pCallback[8] = A5Q5UnitKilled;
	pQuest->pCallback[0] = A5Q5Talk;
	pQuest->pCallback[2] = A5Q5Activate;
	pQuest->pCallback[11] = A5Q5NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q5PlayerStarted;
	pQuest->ptNpcTables = sgtA5Q5Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 1039
	pQuestRecord = (A5Q5RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q5RECORD));
	pQuest->pQuestRecord = (QUESTBITARRAY *)pQuestRecord;
	pQuest->eFilter = 39;
	pQuest->pStatusFilter = NULL;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A5Q5Active;
	pQuest->pSequence = A5Q5Sequence;
	pQuest->dwNextQuestId = 36;
	for (i = 0; i < (int)(sizeof(A5Q5RECORD) / sizeof(DWORD)); i++)
		((DWORD *)pQuestRecord)[i] = 0;
}

void __fastcall A5Q5PortalOpened(GAME *ptGame, UNIT *hPortal)
{
	QUEST *pQuest;

	if (DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPortal)) != A5Q5_LEVEL)
		return;
	pQuest = QuestsFind(ptGame, 35);
	if (((A5Q5RECORD *)pQuest->pQuestRecord)->bDone)
		return;
	((A5Q5RECORD *)pQuest->pQuestRecord)->nPortals++;
	A5Q5PutToSleep(ptGame, pQuest);
}

void __fastcall A5Q5PortalClosed(GAME *ptGame, UNIT *hPortal)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	if (DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPortal)) != A5Q5_LEVEL)
		return;
	pQuest = QuestsFind(ptGame, 35);
	((A5Q5RECORD *)pQuest->pQuestRecord)->nPortals--;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->nPortals && pQuestRecord->bStarted)
		pQuestRecord->bActivatable = 1;
}

BOOL __fastcall A5Q5NotActivatable(GAME *ptGame)
{
	return !((A5Q5RECORD *)QuestsFind(ptGame, 35)->pQuestRecord)->bActivatable;
}

int __fastcall A5Q5GetPortals(GAME *ptGame)
{
	return ((A5Q5RECORD *)QuestsFind(ptGame, 35)->pQuestRecord)->nPortals;
}

BOOL __fastcall A5Q5IsActivatable(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 35);
	if (pQuest && ((A5Q5RECORD *)pQuest->pQuestRecord)->bActivatable)
		return TRUE;
	return FALSE;
}

BOOL __fastcall A5Q5SummitClosed(GAME *ptGame, UNIT *hPlayer, int nLevelId)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 35);
	if (!pQuest->bActive)
		return FALSE;
	return !((A5Q5RECORD *)pQuest->pQuestRecord)->bDone;
}

static __inline void A5Q5SetStatueMode(A5Q5RECORD *pQuestRecord, UNIT *hObject)
{
	int nStatue;

	switch (hObject->dwClassId)
	{
	case 474:
		nStatue = 1;
		break;
	case 475:
		nStatue = 0;
		break;
	case 476:
		nStatue = 2;
		break;
	default:
		return;
	}
	UnitSetMode(hObject, pQuestRecord->anStatueModes[nStatue]);
}

void __fastcall A5Q5ObjInitStatueA(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	pQuestRecord->adwStatueIds[0] = ptInit->hObject->dwId;
	A5Q5SetStatueMode(pQuestRecord, ptInit->hObject);
}

void __fastcall A5Q5ObjInitStatueB(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	pQuestRecord->adwStatueIds[1] = ptInit->hObject->dwId;
	A5Q5SetStatueMode(pQuestRecord, ptInit->hObject);
}

void __fastcall A5Q5ObjInitStatueC(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	pQuestRecord->adwStatueIds[2] = ptInit->hObject->dwId;
	A5Q5SetStatueMode(pQuestRecord, ptInit->hObject);
}

BOOL __fastcall A5Q5OperateStatueA(OBJOPERATE *pObjectParam)
{
	SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
	return FALSE;
}

void __fastcall A5Q5ObjInitAltar(OBJINIT *ptInit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	if (!pQuest)
		return;
	((A5Q5RECORD *)pQuest->pQuestRecord)->dwAltarId = ptInit->hObject->dwId;
	UnitSetMode(ptInit->hObject, ((A5Q5RECORD *)pQuest->pQuestRecord)->nAltarMode);
}

void __fastcall A5Q5ObjInitDoor(OBJINIT *ptInit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 35);
	if (!pQuest)
		return;
	if (((A5Q5RECORD *)pQuest->pQuestRecord)->bDoorOpen)
	{
		UnitSetMode(ptInit->hObject, 2);
		return;
	}
	UnitSetMode(ptInit->hObject, 0);
}

BOOL __fastcall A5Q5OperateAltar(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;
	UNIT *hObject;

	pQuest = QuestsFind(pObjectParam->ptGame, 35);
	if (!pQuest)
		return FALSE;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (pObjectParam->hObject->dwMode)
		return FALSE;
	if (!pQuest->bActive)
	{
		if (pQuestRecord->nPortals > 0)
			SUnitIterate(pObjectParam->ptGame, 0, NULL, A5Q5RemovePortal);
		QuestsSendUnitMessage(pObjectParam->hPlayer, pObjectParam->hObject, 20002);
	}
	else if (pQuest->bState < 4)
	{
		if (pQuestRecord->nPortals > 0)
			SUnitIterate(pObjectParam->ptGame, 0, NULL, A5Q5RemovePortal);
		QuestsSendUnitMessage(pObjectParam->hPlayer, pObjectParam->hObject, 20002);
		if (pQuest->bState < 2)
#line 1425
			QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
		if (pQuest->bStatus != 3)
			QuestsSetStatus(pQuest, 3, NULL, A5Q5SendStatus, TRUE);
	}
	hObject = pObjectParam->hObject;
	if (!hObject->dwMode)
	{
		UnitSetMode(hObject, 1);
		pQuestRecord->nAltarMode = 2;
	}
	return FALSE;
}

BOOL __fastcall A5Q5RemovePortal(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	UNIT *hPortal;

	hPortal = SUnitFind(ptGame, 2, PlayerGetPortalId(hPlayer));
	if (hPortal && DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPortal)) == A5Q5_LEVEL)
		PlayerRemovePortal(ptGame, hPlayer);
	return FALSE;
}

BOOL __fastcall A5Q5OperateDoor(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;
	MISSOBJECTSTXT *pObjectTxt;
	QUESTBITARRAY *pRecord;

	pQuest = QuestsFind(pObjectParam->ptGame, 35);
	if (!pQuest)
		return FALSE;
	pRecord = (QUESTBITARRAY *)A5Q5RecordI(pObjectParam->ptGame, pObjectParam->hPlayer);
	if (!StepTestGridBit(pRecord, pQuest->eFilter, 0) && !StepTestGridBit(pRecord, pQuest->eFilter, 1))
	{
		SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
		return FALSE;
	}
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (pQuest->bActive && !pQuestRecord->bDone)
	{
		SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
		return FALSE;
	}
	if (pQuestRecord->bAncientsUp && !pQuestRecord->bDone)
	{
		SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
		return FALSE;
	}
	pObjectTxt = (MISSOBJECTSTXT *)ObjTblsGetObject(pObjectParam->dwClassId);
	switch (pObjectParam->hObject->dwMode)
	{
	case 0:
		UnitSetMode(pObjectParam->hObject, 1);
		DungeonRoomSetHold((GAMEROOM *)UnitGetPathRoom(pObjectParam->hObject), 0);
		EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 1, ((DWORD)pObjectTxt->FrameCnt[1] >> 8) + pObjectParam->ptGame->nFrame);
		break;
	case 2:
		A2Q6OperateTiles(pObjectParam);
		DungeonRoomSetHold((GAMEROOM *)UnitGetPathRoom(pObjectParam->hObject), 1);
		break;
	}
	return FALSE;
}

void __fastcall A5Q5PlayerDied(GAME *ptGame, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	if (DungeonRoomGetLevelId(hRoom) != A5Q5_LEVEL)
		return;
	pQuest = QuestsFind(ptGame, 35);
	if (!pQuest || !pQuest->bActive)
		return;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nPortals || pQuestRecord->bDone || !pQuestRecord->bActivatable)
		return;
	pQuestRecord->nPlayers = 0;
	SUnitIterate(ptGame, 0, NULL, A5Q5CountPlayers);
	if (pQuestRecord->nPlayers)
		return;
	A5Q5PutToSleep(ptGame, pQuest);
}

BOOL __fastcall A5Q5CountPlayers(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (hRoom && DungeonRoomGetLevelId(hRoom) == A5Q5_LEVEL && hUnit->dwMode && hUnit->dwMode != 17)
		((A5Q5RECORD *)QuestsFind(ptGame, 35)->pQuestRecord)->nPlayers++;
	return FALSE;
}

BOOL __fastcall A5Q5OperateSign(OBJOPERATE *pObjectParam)
{
	if (StepTestGridBit((QUESTBITARRAY *)A5Q5RecordI(pObjectParam->ptGame, pObjectParam->hPlayer), 39, 0) && !StepTestGridBit((QUESTBITARRAY *)A5Q5RecordI(pObjectParam->ptGame, pObjectParam->hPlayer), 39, 4))
		QuestsSendUnitMessage(pObjectParam->hPlayer, pObjectParam->hObject, 20169);
	return FALSE;
}

void __fastcall A5Q5ObjInitGate(OBJINIT *ptInit)
{
	A5Q5RECORD *pQuestRecord;

	pQuestRecord = (A5Q5RECORD *)QuestsFind(ptInit->ptGame, 35)->pQuestRecord;
	pQuestRecord->bDoorPending = 1;
	pQuestRecord->dwDoorId = ptInit->hObject->dwId;
	UnitSetMode(ptInit->hObject, pQuestRecord->nDoorMode);
	if (!pQuestRecord->bDone && pQuestRecord->nDoorMode != 2)
	{
		pQuestRecord->nDoorMode = 2;
		UnitSetMode(ptInit->hObject, 1);
	}
}

BOOL __fastcall A5Q5OperateGate(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	A5Q5RECORD *pQuestRecord;
	UNIT *hObject;

	pQuest = QuestsFind(pObjectParam->ptGame, 35);
	if (!pQuest)
		return FALSE;
	hObject = pObjectParam->hObject;
	pQuestRecord = (A5Q5RECORD *)pQuest->pQuestRecord;
	switch (hObject->dwMode)
	{
	case 2:
		if (!pQuestRecord->bDone)
			SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
		else if (pQuestRecord->bAncientsUp)
		{
			UnitSetMode(hObject, 0);
			pQuestRecord->nDoorMode = 0;
		}
	case 1:
		if (!pQuestRecord->bDone)
		{
			SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
			UnitSetMode(pObjectParam->hObject, 2);
			break;
		}
		pQuestRecord->nDoorMode = 0;
		UnitSetMode(pObjectParam->hObject, 0);
		break;
	case 0:
		if (!pQuestRecord->bDone)
		{
			UnitSetMode(hObject, 1);
			pQuestRecord->nDoorMode = 2;
			break;
		}
		A2Q6OperateTiles(pObjectParam);
		break;
	}
	return FALSE;
}
