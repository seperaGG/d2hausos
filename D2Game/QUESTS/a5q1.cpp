#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Quests\\a5q1.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../GAME/Clients.h"
#include "../GAME/Game.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlrIntro.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "QUESTS.h"
#include "a1q2.h"
#include "a5q1.h"

#define A5Q1_NPC 511

struct A5Q1RECORD
{
	A5QPATHINFO *pPathInfo;
	GAMEROOM *hDeathRoom;
	BYTE bNpcMessageDone;
	BYTE unobserved_09[16 - 9];
	DWORD dwNpcId;
	BYTE unobserved_14;
	BYTE bNpcSpawned;
	BYTE bRewardMessageDone;
	BYTE bPathGiven;
};
typedef struct A5Q1RECORD A5Q1RECORD;

static QUESTNPCTABLE sgtA5Q0Npcs[4] =
	{
		{{{512, 20014, {0, 0}, 0}, {513, 20037, {0, 0}, 0}, {514, 20053, {0, 0}, 0}, {515, 20065, {0, 0}, 0}, {520, 20003, {0, 0}, 0}}, 5},
		{{{512, 20014, {0, 0}, 0}, {513, 20039, {0, 0}, 0}, {514, 20054, {0, 0}, 0}, {515, 20067, {0, 0}, 0}, {520, 20003, {0, 0}, 0}}, 5},
		{{{512, 20014, {0, 0}, 0}, {513, 20038, {0, 0}, 0}, {514, 20055, {0, 0}, 0}, {515, 20066, {0, 0}, 0}, {520, 20003, {0, 0}, 0}}, 5},
		{{{575, 0, {0, 0}, 2}}, 0},
};

static QUESTNPCTABLE sgtA5Q1Npcs[8] =
	{
		{{{511, 20077, {0, 0}, 0}}, 1},
		{{{511, 20078, {0, 0}, 2}, {520, 20079, {0, 0}, 2}, {512, 20080, {0, 0}, 2}, {513, 20081, {0, 0}, 2}, {514, 20082, {0, 0}, 2}, {515, 20083, {0, 0}, 2}}, 6},
		{{{511, 20084, {0, 0}, 2}, {520, 20085, {0, 0}, 2}, {512, 20086, {0, 0}, 2}, {513, 20087, {0, 0}, 2}, {514, 20088, {0, 0}, 2}, {515, 20089, {0, 0}, 2}}, 6},
		{{{511, 20090, {0, 0}, 0}, {520, 20091, {0, 0}, 2}, {512, 20092, {0, 0}, 2}, {513, 20093, {0, 0}, 2}, {514, 20094, {0, 0}, 2}, {515, 20095, {0, 0}, 2}}, 6},
		{{{511, 20090, {0, 0}, 2}, {520, 20091, {0, 0}, 2}, {512, 20092, {0, 0}, 2}, {513, 20093, {0, 0}, 2}, {514, 20094, {0, 0}, 2}, {515, 20095, {0, 0}, 2}}, 6},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
};

static int sgnA5Q1NpcTable[6] = {-1, 0, 1, 2, 3, 4};

void __fastcall A5Q0NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A5Q0Talk(QUEST *pQuest, QUESTPARAM *pqParam);
BYTE __fastcall QuestsIntroStatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
BYTE __fastcall A5Q0Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
static BYTE __fastcall A5Q1StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
static void __fastcall A5Q1Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q1SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q1NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q1FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q1Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q1UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q1CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q1FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q1FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q1UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q1ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
static BYTE __fastcall A5Q1Sequence(QUEST *pQuestInfo);
static void __fastcall A5Q1PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);

void __fastcall A5Q0Init(QUEST *pQuest)
{
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[0] = A5Q0Talk;
	pQuest->pCallback[11] = A5Q0NpcMessage;
	pQuest->ptNpcTables = sgtA5Q0Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
	pQuest->bStatus = 0;
	pQuest->pQuestRecord = NULL;
	pQuest->eFilter = 41;
	pQuest->pStatusFilter = QuestsIntroStatusFilter;   /* FIT: names QuestsIntroStatusFilter, the right function is A5Q0StatusFilter */
	pQuest->pActiveFilter = A5Q0Active;
}

void __fastcall A5Q0NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUEST *pFirst;
	int nNpcClass;
	WORD wMessage;

	nNpcClass = (int)pqParam->field_14;
	wMessage = (WORD)pqParam->field_18;
	switch (nNpcClass)
	{
	case 520:
		if (wMessage == 20003)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case 512:
		if (wMessage == 20014)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case 513:
		if (wMessage == 20039 || wMessage == 20038 || wMessage == 20037)
		{
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
			pFirst = QuestsFind(pqParam->ptGame, 31);
			if (pFirst && !pFirst->bState && pFirst->bActive)
				pFirst->bState = 1;
		}
		break;
	case 514:
		if (wMessage == 20054 || wMessage == 20053 || wMessage == 20055)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	case 515:
		if (wMessage == 20067 || wMessage == 20066 || wMessage == 20065)
			PlrIntroSetMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass);
		break;
	}
}

void __fastcall A5Q0Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	int nNpcClass;
	DWORD dwPlayerClass;
	DWORD dwClassA;
	DWORD dwClassB;

	nNpcClass = (int)pqParam->hEventUnit->dwClassId;
	dwPlayerClass = pqParam->hPlayer->dwClassId;
	dwClassA = 7;
	dwClassB = 7;
	switch (nNpcClass)
	{
	case 513:
		dwClassA = 4;
		dwClassB = 1;
		break;
	case 514:
		dwClassA = 6;
		dwClassB = 2;
		break;
	case 515:
		dwClassA = 5;
		dwClassB = 3;
		break;
	case 512:
	case 520:
		break;
	default:
		return;
	}
	if (PlrIntroTestMet(pqParam->hPlayer, pqParam->ptGame, nNpcClass))
		return;
	if (dwPlayerClass == dwClassA)
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 1);
	else if (dwPlayerClass == dwClassB)
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 2);
	else
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 0);
}

BYTE __fastcall A5Q0Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == 513 && !PlrIntroTestMet(hPlayer, pQuest->ptGame, nNpcClass))
		return TRUE;
	return FALSE;
}

void __fastcall A5Q1CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 35, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 35, 1) == 1)
		return;
	if (StepTestGridBit(pRecord, 35, 13) == 1)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 4)
		return;
	QuestRecordSetBit(pRecord, 35, 1);
	QuestRecordSetBit(pRecord, 35, 13);
}

BYTE __fastcall A5Q1Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A5Q1_NPC)
	{
		if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 1) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 5))
			return TRUE;
		if (pQuest->bActive && pQuest->bState == 1 && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 0) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 1))
			return TRUE;
	}
	return FALSE;
}

static BYTE __fastcall A5Q1StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	*pbStatus = 0;
	if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 35, 1) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 35, 13))
	{
		if (!pQuest->bActive)
			return TRUE;
		if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 35, 0))
			return TRUE;
		if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 35, 14))
		{
			*pbStatus = 12;
			return TRUE;
		}
		if (pQuest->bState < 5)
			*pbStatus = pQuest->bStatus;
		return TRUE;
	}
	if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 5))
	{
		*pbStatus = 4;
		return TRUE;
	}
	*pbStatus = 3;
	return TRUE;
}

static void __fastcall A5Q1Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q1RECORD *pQuestRecord;

	if ((WORD)pqParam->hEventUnit->dwClassId != A5Q1_NPC)
		return;
	pQuestRecord = (A5Q1RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bNpcMessageDone == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q1SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
	}
	if (pQuestRecord->bRewardMessageDone == 1)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 4, NULL, A5Q1SendStatus, TRUE);
		pQuestRecord->bRewardMessageDone = 0;
	}
}

static BOOL __fastcall A5Q1SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if ((StepTestGridBit(pRecord, 35, 0) || StepTestGridBit(pRecord, 35, 15)) && !StepTestGridBit(pRecord, 35, 13) && !StepTestGridBit(pRecord, 35, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 31);
	return FALSE;
}

static void __fastcall A5Q1NpcMessage(QUEST *pQuestInfo, QUESTPARAM *pqParam)
{
	A5Q1RECORD *pQuestRecord;
	QUESTBITARRAY *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;

	wNpcClass = (WORD)pqParam->field_14;
	wMessage = (WORD)pqParam->field_18;
	pQuestRecord = (A5Q1RECORD *)pQuestInfo->pQuestRecord;
	if (wNpcClass != A5Q1_NPC)
		return;
	hPlayer = pqParam->hPlayer;
	ptGame = pQuestInfo->ptGame;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (wMessage == 20077)
	{
		pQuestRecord->bNpcMessageDone = 1;
#line 248
		QuestsSetState(pQuestInfo, 2, D2_THIS_FILE, __LINE__);
		SUnitIterate(pQuestInfo->ptGame, 0, NULL, A5Q1FlagPlayer);
		QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
		return;
	}
	if (wMessage == 20090 && StepTestGridBit(pRecord, pQuestInfo->eFilter, 1) == 1)
	{
		pQuestRecord->bRewardMessageDone = 1;
		QuestRecordClearMidBits(pRecord, pQuestInfo->eFilter);
		QuestRecordSetBit(pRecord, pQuestInfo->eFilter, 5);
		if (StepTestGridBit(pRecord, pQuestInfo->eFilter, 13) && pQuestInfo->bState != 5)
		{
#line 264
			QuestsSetState(pQuestInfo, 5, D2_THIS_FILE, __LINE__);
#line 265
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
			pQuestInfo->pSequence(pQuestInfo);
			pQuestInfo->bStatusFlags = 0;
			QuestsSetStatus(pQuestInfo, 13, NULL, A5Q1SendStatus, TRUE);
		}
		QuestsPlayersAdd(&pQuestInfo->tPlayers, pqParam->hPlayer->dwId);
	}
}

static BOOL __fastcall A5Q1FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 35, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 35, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 31);
	if (!pQuest)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 35, 2);
		return FALSE;
	}
	if (pQuest->bState != 3)
		return FALSE;
	if (pQuest->bStatus == 2)
	{
		QuestRecordSetBit(pRecord, 35, 4);
		return FALSE;
	}
	QuestRecordSetBit(pRecord, 35, 3);
	return FALSE;
}

static void __fastcall A5Q1Talk(QUEST *pQuest, QUESTPARAM *pqParam)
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
		if (!StepTestGridBit(pRecord, pQuest->eFilter, 5))
			QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
		return;
	}
	if (dwBit0 == 1)
		return;
	if (pQuest->bState >= 4 && !dwBit13)
		return;
	if (!pQuest->bActive)
		return;
	nTable = sgnA5Q1NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 8)
		return;
	QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, nTable);
}

static void __fastcall A5Q1UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
	GAMEROOM *hRoom;

	if (!pQuest->bActive)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(pqParam->hEventUnit);
	if (!hRoom)
		return;
	((A5Q1RECORD *)pQuest->pQuestRecord)->hDeathRoom = hRoom;
	SUnitIterate(pQuest->ptGame, 0, NULL, A5Q1CreditNear);
	SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q1FlagParty);
	SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q1FlagSeen);
	SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q1UnitEvent);
	QuestsSetRecordBit(pQuest->ptGame, 35, 13);
	QuestsSetAll(pQuest->ptGame, 15);
	if (pQuest->bStatus >= 3)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 3, NULL, A5Q1SendStatus, TRUE);
}

static BOOL __fastcall A5Q1CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	A5Q1RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	GAMEROOM **phNear;
	DWORD dwNear;
	DWORD i;
	BYTE fNear;
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (hRoom && !StepTestGridBit(pRecord, 35, 0))
	{
		pQuestRecord = (A5Q1RECORD *)QuestsFind(ptGame, 31)->pQuestRecord;
		fNear = FALSE;
		if (hRoom == pQuestRecord->hDeathRoom)
			fNear = TRUE;
		else
		{
			DungeonRoomGetNear(hRoom, &phNear, &dwNear);
			for (i = 0; i < dwNear; i++)
			{
				if (phNear[i] == pQuestRecord->hDeathRoom)
				{
					fNear = TRUE;
					break;
				}
			}
		}
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
		if (fNear)
		{
			QuestRecordSetBit(pRecord, 35, 1);
			QuestRecordSetBit(pRecord, 35, 13);
		}
	}
	return FALSE;
}

static BOOL __fastcall A5Q1FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;
	WORD wParty;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (!StepTestGridBit(pRecord, 35, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q1CreditPartyMember, NULL);
	return FALSE;
}

static BOOL __fastcall A5Q1FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 35, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 35, 1) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 35, 13) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 35, 14);
	QuestsSendFlagInAct(hUnit, 31, 0);
	return FALSE;
}

static BOOL __fastcall A5Q1UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 35, 13))
		SUnitSetEvent(hUnit, 79, hUnit);
	return FALSE;
}

static void __fastcall A5Q1ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;
	int nLevelOld;
	int nLevelNew;

	nLevelOld = (int)pqParam->field_14;
	nLevelNew = (int)pqParam->field_18;
	if (nLevelNew >= 110 && nLevelNew <= 112)
	{
		if (!pQuest->bActive)
			return;
		if (pQuest->bState == 1 || pQuest->bState == 2)
		{
#line 553
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
			SUnitIterate(pQuest->ptGame, 0, NULL, A5Q1FlagPlayer);
		}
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
#line 575
	QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
	if (!pQuest->bStatus)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q1SendStatus, TRUE);
	}
	SUnitIterate(pQuest->ptGame, 0, NULL, A5Q1FlagPlayer);
}

static BYTE __fastcall A5Q1Sequence(QUEST *pQuestInfo)
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState != 5 && pQuestInfo->bActive)
		return TRUE;
	pNextQuest = QuestsFind(pQuestInfo->ptGame, (int)pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 626
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static void __fastcall A5Q1PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	GAME *ptGame = pqParam->ptGame;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) || StepTestGridBit(pRecord, pQuest->eFilter, 15) || StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
	{
		pQuest->bStatus = 5;
		return;
	}
	if (StepTestGridBit(pRecord, pQuest->eFilter, 4) == 1)
	{
		pQuest->bStatus = 2;
		pQuest->bState = 3;
		return;
	}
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

void __fastcall A5Q1Init(QUEST *pQuest)
{
	A5Q1RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A4Q3PlayerLeft;   /* FIT: names A4Q3PlayerLeft, the right function is A5Q1PlayerLeft */
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q1ChangedLevel;
	pQuest->pCallback[8] = A5Q1UnitKilled;
	pQuest->pCallback[0] = A5Q1Talk;
	pQuest->pCallback[2] = A5Q1Activate;
	pQuest->pCallback[11] = A5Q1NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q1PlayerStarted;
	pQuest->ptNpcTables = sgtA5Q1Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 716
	pQuestRecord = (A5Q1RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q1RECORD));
	pQuest->pQuestRecord = (QUESTBITARRAY *)pQuestRecord;
	pQuest->eFilter = 35;
	pQuest->pStatusFilter = A5Q1StatusFilter;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A5Q1Active;
	pQuest->pSequence = A5Q1Sequence;
	pQuest->dwNextQuestId = 32;
	for (i = 0; i < (int)(sizeof(A5Q1RECORD) / sizeof(DWORD)); i++)
		((DWORD *)pQuestRecord)[i] = 0;
}

void __fastcall A5Q1SetDone(GAME *ptGame, UNIT *hUnit)
{
	QUESTBITARRAY *pRecord;
	QUEST *pQuestInfo;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	QuestRecordSetBit(pRecord, 35, 0);
	QuestRecordClearBit(pRecord, 35, 1);
	if (StepTestGridBit(pRecord, 35, 15))
		return;
	pQuestInfo = QuestsFind(ptGame, 31);
#line 743
	D2ASSERT(pQuestInfo != NULL);
}

void __fastcall A5Q1ObjInitNpc(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q1RECORD *pQuestRecord;
	GAMECOORD tCoord;
	GAMEROOM *hRoom;
	UNIT *hNpc;

	pQuest = QuestsFind(ptInit->ptGame, 31);
	if (!pQuest)
		return;
	pQuestRecord = (A5Q1RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bNpcSpawned)
		return;
	tCoord.dwX = ptInit->nX;
	tCoord.dwY = ptInit->nY;
	QuestsFindSpot(ptInit->hRoom, &tCoord, 2, 256, &hRoom);
	if (!hRoom)
		return;
	hNpc = MonsterSpawn(ptInit->ptGame, hRoom, (int)tCoord.dwX, (int)tCoord.dwY, A5Q1_NPC, 1, 5, 0);
	if (!hNpc)
		return;
	pQuestRecord->bNpcSpawned = 1;
	pQuestRecord->dwNpcId = hNpc->dwId;
	hNpc->dwFlags0 |= 50331648;
	if (pQuestRecord->pPathInfo && pQuestRecord->pPathInfo->field_04 && !pQuestRecord->bPathGiven)
	{
		PresetInfoDetachFirstDword((PRESETINFO *)&pQuestRecord->pPathInfo, (DWORD *)AiGetCell(hNpc));
		pQuestRecord->bPathGiven = 1;
	}
}

void __fastcall A5Q1MonsterSeen(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;
	struct MONSTERUNIQUE *ptUnique;

	pQuest = QuestsFind(ptGame, 31);
	if (!pQuest)
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bStatus >= 2)
		return;
	ptUnique = ((MONSTERDATA *)hUnit->uTypeData)->ptUnique;
	if (!MonsterUniqueIsSuperUnique(ptUnique))
		return;
	if ((int)MonsterUniqueGetId(ptUnique) - 65469 != 42)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A5Q1SendStatus, TRUE);
}

void __fastcall A5Q1ObjectPreset(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource)
{
	QUEST *pQuest;
	A5Q1RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptGame, 31);
	if (!pQuest || !pSource)
		return;
	pQuestRecord = (A5Q1RECORD *)pQuest->pQuestRecord;
	pQuestRecord->pPathInfo = (A5QPATHINFO *)PresetFileListClone(pQuest->ptGame->pMemPool, pSource);
	if (!pQuestRecord->bNpcSpawned)
		return;
	hNpc = SUnitFind(pQuest->ptGame, 1, pQuestRecord->dwNpcId);
	if (hNpc && pQuestRecord->pPathInfo && pQuestRecord->pPathInfo->field_04 && !pQuestRecord->bPathGiven)
	{
		PresetInfoDetachFirstDword((PRESETINFO *)&pQuestRecord->pPathInfo, (DWORD *)AiGetCell(hNpc));
		pQuestRecord->bPathGiven = 1;
	}
}
