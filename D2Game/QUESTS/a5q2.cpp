#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Quests\\a5q2.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "QUESTS.h"
#include "a5q2.h"

#define A5Q2_NPC 515
#define A5Q2_PRISONER 534
#define A5Q2_DOOR 434
#define A5Q2_PRISONS 3
#define A5Q2_ROWSIZE 5

struct A5Q2RECORD
{
	QUESTPLAYERS tPlayers;
	BYTE bNpcMessageDone;
	BYTE unobserved_85;
	BYTE abSpawned[A5Q2_PRISONS];
	BYTE unobserved_89[140 - 137];
	GAMECOORD atPrisonSpot[A5Q2_PRISONS];
	int nSpawned;
	int nKilled;
	int nRescued;
	DWORD adwPrisonerIds[A5Q2_PRISONS][A5Q2_ROWSIZE];
	DWORD adwPortalIds[A5Q2_PRISONS];
	BYTE abPortalMade[A5Q2_PRISONS];
	BYTE unobserved_fb;
	int anPortalSteps[A5Q2_PRISONS];
	BYTE abRowDone[A5Q2_PRISONS];
	BYTE abPortalClosing[A5Q2_PRISONS];
	BYTE abOpened[A5Q2_PRISONS];
	BYTE unobserved_111[276 - 273];
	int anRowCount[A5Q2_PRISONS];
	DWORD adwFreedIds[A5Q2_PRISONS * A5Q2_ROWSIZE];
	int nFreed;
};
typedef struct A5Q2RECORD A5Q2RECORD;

struct A5Q2CMD
{
	BYTE bCmd;
	BYTE bQuest;
	BYTE bStatusFlags;
	BYTE unobserved_03[8 - 3];
};
typedef struct A5Q2CMD A5Q2CMD;

static QUESTNPCTABLE sgtA5Q2Npcs[12] =
	{
		{{{515, 20096, {0, 0}, 0}}, 1},
		{{{511, 20100, {0, 0}, 2}, {520, 20098, {0, 0}, 2}, {512, 20099, {0, 0}, 2}, {513, 20101, {0, 0}, 2}, {514, 20102, {0, 0}, 2}, {515, 20097, {0, 0}, 2}}, 6},
		{{{511, 20107, {0, 0}, 2}, {520, 20105, {0, 0}, 2}, {512, 20106, {0, 0}, 2}, {513, 20108, {0, 0}, 2}, {514, 20109, {0, 0}, 2}, {515, 20103, {0, 0}, 2}}, 6},
		{{{511, 20113, {0, 0}, 2}, {520, 20111, {0, 0}, 2}, {512, 20112, {0, 0}, 2}, {513, 20114, {0, 0}, 2}, {514, 20115, {0, 0}, 2}, {515, 20110, {0, 0}, 0}}, 6},
		{{{511, 20113, {0, 0}, 2}, {520, 20111, {0, 0}, 2}, {512, 20112, {0, 0}, 2}, {513, 20114, {0, 0}, 2}, {514, 20115, {0, 0}, 2}, {515, 20110, {0, 0}, 2}}, 6},
		{{{515, 20104, {0, 0}, 2}}, 1},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
};

static int sgnA5Q2NpcTable[6] = {-1, 0, 1, 2, 3, 4};

static DWORD sgdwA5Q2RewardRunes[3] = {540487794, 540553330, 540618866};

DWORD gdwA5Q2Runes[31] = {540094578, 540160114, 540225650, 540291186, 540356722, 540422258, 540487794, 540553330, 540618866, 540029298, 540094834, 540160370, 540225906, 540291442, 540356978, 540422514, 540488050, 540553586, 540619122, 540029554, 540095090, 540160626, 540226162, 540291698, 540357234, 540422770, 540488306, 540553842, 540619378, 540029810, 540095346};

static void __fastcall A5Q2Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q2SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q2NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q2FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q2Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q2UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q2FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q2ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A5Q2Sequence(QUEST *pQuestInfo);
static void __fastcall A5Q2PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q2PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
int __fastcall A5Q2SpawnPrisoners(QUEST *pQuest, OBJINIT *ptInit, int nPrison);
BOOL __fastcall A5Q2FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg);
BOOL __fastcall A5Q2UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg);

static __inline int A5Q2FindPrison(A5Q2RECORD *pQuestRecord, DWORD dwUnitId)
{
	int i;
	int j;

	for (i = 0; i < A5Q2_PRISONS; i++)
	{
		for (j = 0; j < A5Q2_ROWSIZE; j++)
		{
			if (dwUnitId == pQuestRecord->adwPrisonerIds[i][j])
				return i;
		}
	}
	return -1;
}

static __inline void A5Q2CountKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q2RECORD *pQuestRecord;
	int nPrison;

	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	nPrison = A5Q2FindPrison(pQuestRecord, pqParam->hEventUnit->dwId);
	if (nPrison >= 0)
	{
		pQuestRecord->anRowCount[nPrison]++;
		if (pQuestRecord->anRowCount[nPrison] >= A5Q2_ROWSIZE)
			pQuestRecord->abRowDone[nPrison] = 1;
	}
}

void __fastcall A5Q2CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 36, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 36, 1) == 1)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 4)
		return;
	QuestRecordSetBit(pRecord, 36, 13);
	QuestRecordSetBit(pRecord, 36, 1);
	pQuest = QuestsFind(ptGame, 32);
	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nRescued == 15)
	{
		QuestRecordSetBit(pRecord, 36, 5);
		return;
	}
	if (pQuestRecord->nRescued == 14)
	{
		QuestRecordSetBit(pRecord, 36, 6);
		return;
	}
	QuestRecordSetBit(pRecord, 36, 7);
}

BYTE __fastcall A5Q2Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A5Q2_NPC)
	{
		if (pQuest->bState == 1)
		{
			if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 0) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 1))
				return TRUE;
		}
		else if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 1))
			return TRUE;
	}
	else if (nNpcClass == A5Q2_PRISONER)
	{
		if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 36, 0) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 36, 1))
			return TRUE;
	}
	return FALSE;
}

static void __fastcall A5Q2Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q2RECORD *pQuestRecord;

	if ((WORD)pqParam->hEventUnit->dwClassId != A5Q2_NPC)
		return;
	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bNpcMessageDone != 1)
		return;
	if (pQuestRecord->nKilled >= 5)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 1, NULL, A5Q2SendStatus, TRUE);
	pQuestRecord->bNpcMessageDone = 0;
	pQuest->pCallback[2] = NULL;
}

static BOOL __fastcall A5Q2SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if ((StepTestGridBit(pRecord, 36, 0) || StepTestGridBit(pRecord, 36, 15)) && !StepTestGridBit(pRecord, 36, 13) && !StepTestGridBit(pRecord, 36, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 32);
	return FALSE;
}

static void __fastcall A5Q2NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam)
{
	A5Q2RECORD *pQuestRecord;
	QUESTBITARRAY *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;
	BYTE fCreated;
	int nItems;
	int i;

	wNpcClass = (WORD)pqParam->field_14;
	wMessage = (WORD)pqParam->field_18;
	pQuestRecord = (A5Q2RECORD *)pQuestInfo->pQuestRecord;
	if (wNpcClass != A5Q2_NPC)
		return;
	hPlayer = pqParam->hPlayer;
	ptGame = pQuestInfo->ptGame;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (wMessage == 20096)
	{
		pQuestRecord->bNpcMessageDone = 1;
#line 256
		QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		SUnitIterate(pQuestInfo->ptGame, 0, NULL, A5Q2FlagPlayer);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wMessage == 20110 && StepTestGridBit(pRecord, pQuestInfo->eFilter, 1) == 1)
	{
		fCreated = FALSE;
		if (StepTestGridBit(pRecord, pQuestInfo->eFilter, 13))
		{
			if (pQuestInfo->bState != 5)
			{
#line 295
				QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
#line 296
				D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
				pQuestInfo->pSequence(pQuestInfo);
				pQuestInfo->bStatusFlags = 0;
				QuestsSetStatus(pQuestInfo, 13, NULL, A5Q2SendStatus, FALSE);
			}
			pQuestInfo->pCallback[2] = NULL;
		}
		nItems = 3;
		if (StepTestGridBit(pRecord, 36, 6))
			nItems = 2;
		else if (StepTestGridBit(pRecord, 36, 7))
			nItems = 1;
		for (i = 0; i < nItems; i++)
		{
			if (QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, sgdwA5Q2RewardRunes[i], 0, 2, TRUE))
				fCreated = TRUE;
		}
		if (fCreated)
		{
			A5Q2CMD tCmd;

			QuestRecordSetBit(pRecord, pQuestInfo->eFilter, 0);
			QuestRecordClearBit(pRecord, pQuestInfo->eFilter, 1);
			QuestRecordClearMidBits(pRecord, pQuestInfo->eFilter);
			QuestsPlayersAdd(&pQuestInfo->tPlayers, pqParam->hPlayer->dwId);
			tCmd.bCmd = 93;
			tCmd.bQuest = 32;
			tCmd.bStatusFlags = 2;
			SCmdSendQuestStatus(SUnitGetClient(pqParam->hPlayer), &tCmd);
		}
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
	}
}

static BOOL __fastcall A5Q2FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 36, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 36, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 32);
	if (!pQuest)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 36, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
		QuestRecordSetBit(pRecord, 36, 3);
	return FALSE;
}

static void __fastcall A5Q2Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	int nNpcClass;
	int nTable;
	GAME *ptGame = pQuest->ptGame;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	dwBit0 = StepTestGridBit(pRecord, pQuest->eFilter, 0);
	dwBit13 = StepTestGridBit(pRecord, pQuest->eFilter, 13);
	nNpcClass = (int)pqParam->hEventUnit->dwClassId;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1))
	{
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
		return;
	}
	if (QuestsHasPlayer(pQuest, pqParam->hPlayer->dwId) == 1)
	{
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 4);
		return;
	}
	if (dwBit0 == 1)
		return;
	if (pQuest->bState >= 4 && !dwBit13)
		return;
	if (!pQuest->bActive)
		return;
	nTable = sgnA5Q2NpcTable[pQuest->bState];
	if (sgnA5Q2NpcTable[pQuest->bState] == 2 && nNpcClass == A5Q2_NPC)
	{
		if (StepTestGridBit(pRecord, 36, 4))
		{
			QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 5);
			return;
		}
		goto lSend;
	}
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 12)
		return;
lSend:
	QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, nTable);
}

static void __fastcall A5Q2PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QuestsPlayersRemove(&pQuest->tPlayers, pqParam->hPlayer->dwId);
	QuestsPlayersRemove(&((A5Q2RECORD *)pQuest->pQuestRecord)->tPlayers, pqParam->hPlayer->dwId);
}

static void __fastcall A5Q2UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q2RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM **phNear;
	DWORD dwNear;
	DWORD i;
	int j;
	UNIT *hUnit;

	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	if (!pQuest->bActive)
		return;
	if (pqParam->hEventUnit->dwClassId == A5Q2_DOOR)
	{
		DungeonRoomSetHold((GAMEROOM *)UnitGetPathRoom(pqParam->hEventUnit), FALSE);
		hRoom = (GAMEROOM *)UnitGetPathRoom(pqParam->hEventUnit);
		if (hRoom)
		{
			DungeonRoomGetNear(hRoom, &phNear, &dwNear);
			for (i = 0; i < dwNear; i++)
			{
				for (hUnit = phNear[i]->ptUnitFirst; hUnit; hUnit = hUnit->ptRoomNext)
				{
					if (hUnit->eType == 1 && hUnit->dwClassId == A5Q2_PRISONER && hUnit->dwMode != 12 && hUnit->dwMode != 0 && UnitGetProximityMetric(hUnit, pqParam->hEventUnit) < 15)
					{
						pQuestRecord->adwFreedIds[pQuestRecord->nFreed] = hUnit->dwId;
						pQuestRecord->nFreed++;
						pQuestRecord->nRescued++;
					}
				}
			}
		}
	}
	else
	{
		for (j = 0; j < pQuestRecord->nFreed; j++)
		{
			if (pqParam->hEventUnit->dwId == pQuestRecord->adwFreedIds[j])
			{
				A5Q2CountKilled(pQuest, pqParam);
				return;
			}
		}
		pQuestRecord->nKilled++;
	}
	if (pQuestRecord->nKilled >= 5 && pQuest->bStatus != 12)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 12, NULL, A5Q2SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
		SUnitIterate(pQuest->ptGame, 0, pqParam->hPlayer, A5Q2FlagSeen);
	}
	A5Q2CountKilled(pQuest, pqParam);
}

static BOOL __fastcall A5Q2FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 36, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 36, 1) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 36, 13) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 36, 14);
	QuestsSendFlagInAct(hUnit, 32, 0);
	return FALSE;
}

static void __fastcall A5Q2ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;
	int nLevelOld;
	int nLevelNew;
	BYTE fChanged;

	nLevelOld = (int)pqParam->field_14;
	nLevelNew = (int)pqParam->field_18;
	if (nLevelNew >= 111 && nLevelNew <= 112 && pQuest->bActive && ((A5Q2RECORD *)pQuest->pQuestRecord)->nKilled < 5)
	{
		fChanged = FALSE;
		if (pQuest->bState == 1 || pQuest->bState == 2)
		{
#line 629
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
			fChanged = TRUE;
		}
		if (!pQuest->bStatus)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 1, NULL, A5Q2SendStatus, TRUE);
			pQuest->pCallback[2] = NULL;
			fChanged = TRUE;
		}
		if (fChanged)
			SUnitIterate(pQuest->ptGame, 0, NULL, A5Q2FlagPlayer);
		return;
	}
	if (nLevelOld != 109)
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
#line 657
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	SUnitIterate(pQuest->ptGame, 0, NULL, A5Q2FlagPlayer);
	if (!pQuest->bStatus && pQuest->bActive && ((A5Q2RECORD *)pQuest->pQuestRecord)->nKilled < 5)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q2SendStatus, TRUE);
		pQuest->pCallback[2] = NULL;
	}
}

static BYTE __fastcall A5Q2Sequence(QUEST *pQuestInfo)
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
#line 714
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static void __fastcall A5Q2PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;

	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	QuestRecordClearBit(pRecord, 36, 4);
}

static void __fastcall A5Q2PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	GAME *ptGame = pqParam->ptGame;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	QuestRecordClearBit(pRecord, pQuest->eFilter, 4);
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0))
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 15))
		return;
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
		return;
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
}

void __fastcall A5Q2Init(QUEST *pQuest)
{
	A5Q2RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A5Q2PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q2ChangedLevel;
	pQuest->pCallback[8] = A5Q2UnitKilled;
	pQuest->pCallback[0] = A5Q2Talk;
	pQuest->pCallback[2] = A5Q2Activate;
	pQuest->pCallback[11] = A5Q2NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q2PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A5Q2PlayerJoined;
	pQuest->ptNpcTables = sgtA5Q2Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 800
	pQuestRecord = (A5Q2RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q2RECORD));
	pQuest->pQuestRecord = (QUESTBITARRAY *)pQuestRecord;
	pQuest->eFilter = 36;
	pQuest->pStatusFilter = NULL;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A5Q2Active;
	pQuest->pSequence = A5Q2Sequence;
	pQuest->dwNextQuestId = 33;
	for (i = 0; i < (int)(sizeof(A5Q2RECORD) / sizeof(DWORD)); i++)
		((DWORD *)pQuestRecord)[i] = 0;
	QuestsPlayersClear(&pQuestRecord->tPlayers);
}

int __fastcall A5Q2SpawnPrisoners(QUEST *pQuest, OBJINIT *ptInit, int nPrison)
{
	A5Q2RECORD *pQuestRecord;
	UNIT *hMonster;
	int nSpawned;
	int i;

	nSpawned = 0;
	if (pQuest && pQuest->bActive)
	{
		for (i = 0; i < 25; i++)
		{
			hMonster = MonsterSpawn(pQuest->ptGame, ptInit->hRoom, ptInit->nX, ptInit->nY, A5Q2_PRISONER, 1, 5, 0);
			if (hMonster)
			{
				hMonster->dwFlags0 |= 50331648;
				pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
				pQuestRecord->adwPrisonerIds[nPrison][nSpawned] = hMonster->dwId;
				nSpawned++;
				QuestsAttachUnit(pQuest->ptGame, hMonster, 32);
				if (nSpawned >= A5Q2_ROWSIZE)
					break;
			}
		}
	}
	return nSpawned;
}

void __fastcall A5Q2ObjInitPrison(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	int i;
	int j;

	pQuest = QuestsFind(ptInit->ptGame, 32);
	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	if (!pQuest->bActive)
		return;
	if (pQuest->bState < 2)
	{
#line 857
		QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
	}
	if (!pQuest->bStatus && pQuestRecord->nKilled < 5)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q2SendStatus, TRUE);
	}
	for (i = 0; i < A5Q2_PRISONS; i++)
	{
		if (!pQuestRecord->abSpawned[i])
		{
			for (j = 0; j < i; j++)
			{
				if (pQuestRecord->atPrisonSpot[j].dwX == (DWORD)ptInit->nX && pQuestRecord->atPrisonSpot[j].dwY == (DWORD)ptInit->nY)
					return;
			}
			pQuestRecord->atPrisonSpot[i].dwX = ptInit->nX;
			pQuestRecord->atPrisonSpot[i].dwY = ptInit->nY;
			pQuestRecord->nSpawned += A5Q2SpawnPrisoners(pQuest, ptInit, i);
			pQuestRecord->abSpawned[i] = 1;
			pQuestRecord->abOpened[i] = 0;
			return;
		}
	}
}

BOOL __fastcall A5Q2RowStarted(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	int nPrison;

	pQuest = QuestsFind(ptGame, 32);
	if (pQuest && pQuest->bActive)
	{
		pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
		nPrison = A5Q2FindPrison(pQuestRecord, hUnit->dwId);
		if (nPrison >= 0 && pQuestRecord->anRowCount[nPrison])
			return TRUE;
	}
	return FALSE;
}

void __fastcall A5Q2PrisonerSaved(GAME *ptGame, UNIT *hUnused, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	int nPrison;

	pQuest = QuestsFind(ptGame, 32);
	if (pQuest && pQuest->bActive)
	{
		pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
		nPrison = A5Q2FindPrison(pQuestRecord, hUnit->dwId);
		if (nPrison >= 0)
		{
			pQuestRecord->anRowCount[nPrison]++;
			if (pQuestRecord->anRowCount[nPrison] >= A5Q2_ROWSIZE)
				pQuestRecord->abRowDone[nPrison] = 1;
		}
	}
}

static __inline UNIT *A5Q2CreatePortalI(QUEST *pQuest, A5Q2RECORD *pQuestRecord, int nPrison, UNIT *hPlayer, UNIT *hUnit)
{
	GAMECOORD tCoord;
	GAMEROOM *hRoom;
	GAMEROOM *hNearRoom;
	GAMEROOM **phNear;
	DWORD dwNear;
	DWORD i;
	UNIT *hDoor;
	int nX;
	int nY;
	UNIT *hPortal;

	nX = (int)pQuestRecord->atPrisonSpot[nPrison].dwX + 12;
	tCoord.dwX = nX;
	nY = (int)pQuestRecord->atPrisonSpot[nPrison].dwY;
	tCoord.dwY = nY;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	hNearRoom = (GAMEROOM *)UnitGetPathRoom(hPlayer);
	if (hNearRoom)
	{
		DungeonRoomGetNear(hNearRoom, &phNear, &dwNear);
		for (i = 0; i < dwNear; i++)
		{
			for (hDoor = phNear[i]->ptUnitFirst; hDoor; hDoor = hDoor->ptRoomNext)
			{
				if (hDoor->eType == 1 && hDoor->dwClassId == A5Q2_DOOR && hDoor->dwMode == 12)
				{
					hRoom = (GAMEROOM *)UnitGetPathRoom(hDoor);
					UnitGetPosition(hDoor, &tCoord);
					tCoord.dwX += 2;
					break;
				}
			}
		}
	}
	hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, tCoord.dwX, tCoord.dwY);
	hPortal = SUnitCreate(2, 189, (int)tCoord.dwX, (int)tCoord.dwY, pQuest->ptGame, hRoom, 1, 1, 0);
	if (!hPortal)
		hPortal = SUnitCreate(2, 189, (int)tCoord.dwX - 2, (int)tCoord.dwY, pQuest->ptGame, hRoom, 1, 1, 0);
	if (!hPortal && hRoom)
	{
		GAMEROOM *hSpotRoom;

		hSpotRoom = hRoom;
		QuestsFindSpot(hRoom, &tCoord, 2, 32768, &hSpotRoom);
		if (hSpotRoom)
			hPortal = SUnitCreate(2, 189, (int)tCoord.dwX, (int)tCoord.dwY, pQuest->ptGame, hSpotRoom, 1, 1, 0);
		else
			hPortal = SUnitCreate(2, 189, (int)tCoord.dwX, (int)tCoord.dwY, pQuest->ptGame, hRoom, 1, 1, 0);
	}
	return hPortal;
}

void __fastcall A5Q2OpenPortal(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	void *pRecord;
	UNIT *hPortal;
	int nPrison;

	pQuest = QuestsFind(ptGame, 32);
	if (!pQuest)
		return;
	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	nPrison = A5Q2FindPrison(pQuestRecord, hUnit->dwId);
	if (nPrison < 0)
		return;
	if (pQuestRecord->abOpened[nPrison] == 1)
		return;
	pQuestRecord->abOpened[nPrison] = 1;
	hPortal = A5Q2CreatePortalI(pQuest, pQuestRecord, nPrison, hPlayer, hUnit);
	if (hPortal)
	{
		pQuestRecord->abPortalMade[nPrison] = 1;
		pQuestRecord->adwPortalIds[nPrison] = hPortal->dwId;
		EventAdd(pQuest->ptGame, hPortal, 7, pQuest->ptGame->nFrame + 25);
		DungeonRoomSetHold(UnitGetPathRoom(hPortal), FALSE);
	}
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (pQuestRecord->nSpawned == pQuestRecord->nRescued + pQuestRecord->nKilled && pQuestRecord->abSpawned[0] && pQuestRecord->abSpawned[1] && pQuestRecord->abSpawned[2])
	{
		if (pQuestRecord->nRescued > 11)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 3, NULL, A5Q2SendStatus, TRUE);
			QuestRecordSetBit(pRecord, 36, 13);
			QuestRecordSetBit(pRecord, 36, 1);
			if (pQuestRecord->nRescued == 15)
				QuestRecordSetBit(pRecord, 36, 5);
			else if (pQuestRecord->nRescued == 14)
				QuestRecordSetBit(pRecord, 36, 6);
			else
				QuestRecordSetBit(pRecord, 36, 7);
			SUnitIterate(ptGame, 0, hPlayer, A5Q2FlagParty);
			SUnitIterate(ptGame, 0, hPlayer, A5Q2FlagSeen);
			SUnitIterate(ptGame, 0, hPlayer, A5Q2UnitEvent);
		}
		else
			SUnitIterate(ptGame, 0, hPlayer, A5Q2FlagSeen);
		return;
	}
	QuestRecordSetBit(pRecord, 36, 4);
	if (pQuestRecord->nKilled < 5)
	{
		pQuest->bStatusFlags = 32;
		QuestsSetStatus(pQuest, 2, NULL, A5Q2SendStatus, TRUE);
	}
	pQuestRecord->bNpcMessageDone = 0;
}

BOOL __fastcall A5Q2FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;
	WORD wParty;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (!StepTestGridBit(pRecord, 36, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q2CreditPartyMember, NULL);
	return FALSE;
}

BOOL __fastcall A5Q2UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 36, 13))
		SUnitSetEvent(hUnit, 80, hUnit);
	return FALSE;
}

int __fastcall A5Q2GetPrisonersLeft(QUEST *pQuest)
{
	A5Q2RECORD *pQuestRecord;
	int nLeft;
	int i;

	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	nLeft = 0;
	for (i = 0; i < A5Q2_PRISONS; i++)
	{
		if (!pQuestRecord->abSpawned[i])
			nLeft += A5Q2_ROWSIZE;
	}
	nLeft += pQuestRecord->nSpawned - pQuestRecord->nRescued - pQuestRecord->nKilled;
	if (nLeft < 0)
		nLeft = 0;
	return nLeft;
}

void __fastcall A5Q2PortalStep(QUEST *pQuest, UNIT *hPortal)
{
	A5Q2RECORD *pQuestRecord;
	int i = 0;

	pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
	for (; i < A5Q2_PRISONS; i++)
	{
		if (hPortal->dwId == pQuestRecord->adwPortalIds[i])
		{
			switch (hPortal->dwMode)
			{
			case 1:
				UnitSetMode(hPortal, 2);
				break;
			case 2:
				if (pQuestRecord->abRowDone[i] == 1)
					pQuestRecord->anPortalSteps[i]++;
				if (pQuestRecord->anPortalSteps[i] > 5)
					pQuestRecord->abPortalClosing[i] = 1;
				if (pQuestRecord->abPortalClosing[i])
					UnitSetMode(hPortal, 3);
				break;
			case 3:
				UnitSetMode(hPortal, 4);
				break;
			}
			EventAdd(pQuest->ptGame, hPortal, 7, pQuest->ptGame->nFrame + 25);
			return;
		}
	}
}

BOOL __fastcall A5Q2GetPortal(GAME *ptGame, UNIT *hUnit, UNIT **phPortal)
{
	QUEST *pQuest;
	A5Q2RECORD *pQuestRecord;
	UNIT *hPortal;
	int nPrison;

	pQuest = QuestsFind(ptGame, 32);
	if (pQuest)
	{
		pQuestRecord = (A5Q2RECORD *)pQuest->pQuestRecord;
		nPrison = A5Q2FindPrison(pQuestRecord, hUnit->dwId);
		if (nPrison >= 0 && pQuestRecord->abPortalMade[nPrison])
		{
			hPortal = SUnitFind(ptGame, 2, pQuestRecord->adwPortalIds[nPrison]);
			if (hPortal)
			{
				*phPortal = hPortal;
				return TRUE;
			}
		}
	}
	return FALSE;
}

void __fastcall A5Q2PrisonersSeen(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 32);
	if (!pQuest)
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bStatus == 5)
		return;
	if (((A5Q2RECORD *)pQuest->pQuestRecord)->nKilled >= 5)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 5, NULL, A5Q2SendStatus, TRUE);
}

BOOL __fastcall A5Q2PrisonDoorDead(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit)
{
	CLIENT *ptClient;
	GAMEROOM *hRoom;
	GAMEROOM **phNear;
	DWORD dwNear;
	DWORD i;
	UNIT *hDoor;

	if (!hPlayer)
	{
		if (ptGame->bGameType == 3)
		{
			ptClient = ClientsGetFirst(ptGame);
			if (ptClient)
				hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		}
		if (!hPlayer)
			hPlayer = hUnit;
	}
	hRoom = (GAMEROOM *)UnitGetPathRoom(hPlayer);
	if (hRoom)
	{
		DungeonRoomGetNear(hRoom, &phNear, &dwNear);
		for (i = 0; i < dwNear; i++)
		{
			for (hDoor = phNear[i]->ptUnitFirst; hDoor; hDoor = hDoor->ptRoomNext)
			{
				if (hDoor->eType == 1 && hDoor->dwClassId == A5Q2_DOOR && hDoor->dwMode == 12)
					return TRUE;
			}
		}
	}
	return FALSE;
}
