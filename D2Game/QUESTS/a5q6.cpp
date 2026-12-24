#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Quests\\a5q6.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/Items.h"
#include "../PLAYER/Player.h"
#include "../SKILLS/Skills.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "QUESTS.h"
#include "a2q6.h"
#include "a5q5.h"
#include "a5q6.h"

#define A5Q6_LEVEL 132

struct A5Q6ZOOMSG
{
	BYTE abData[15];
};
typedef struct A5Q6ZOOMSG A5Q6ZOOMSG;

struct A5Q6CMD
{
	BYTE bCmd;
	BYTE bQuest;
	BYTE bStatusFlags;
	BYTE unobserved_03[8 - 3];
};
typedef struct A5Q6CMD A5Q6CMD;

static QUESTNPCTABLE sgtA5Q6Npcs[9] =
	{
		{{{511, 20171, {0, 0}, 2}, {520, 20170, {0, 0}, 2}, {513, 20172, {0, 0}, 2}, {515, 20174, {0, 0}, 2}, {512, 20173, {0, 0}, 2}}, 5},
		{{{511, 20178, {0, 0}, 0}, {520, 20177, {0, 0}, 0}, {513, 20179, {0, 0}, 0}, {521, 20175, {0, 0}, 0}, {515, 20180, {0, 0}, 0}, {512, 20176, {0, 0}, 0}}, 6},
		{{{511, 20178, {0, 0}, 0}, {513, 20179, {0, 0}, 0}, {521, 20175, {0, 0}, 0}, {515, 20180, {0, 0}, 0}, {512, 20176, {0, 0}, 0}}, 5},
		{{{511, 20178, {0, 0}, 2}, {513, 20179, {0, 0}, 2}, {521, 20175, {0, 0}, 2}, {515, 20180, {0, 0}, 2}, {512, 20176, {0, 0}, 2}}, 5},
		{{{520, 20177, {0, 0}, 0}}, 1},
		{{{520, 20177, {0, 0}, 2}}, 1},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
};

static int sgnA5Q6NpcTable[6] = {-1, -1, -1, 0, 1, 2};

void __fastcall A5Q4PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);

void __fastcall A5Q6CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A5Q6Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused);
static void __fastcall A5Q6Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q6SpawnPortal(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q6NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q6Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q6UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q6SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q6FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q6FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q6UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q6CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q6ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A5Q6FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A5Q6Sequence(QUEST *pQuestInfo);
void __fastcall A5Q6PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A5Q6PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A5Q6SendZoo(GAME *ptGame, UNIT *hUnit, void *pArg);

static __inline void *A5Q6RecordI(GAME *ptGame, UNIT *hPlayer)
{
	return ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
}

static __inline void A5Q6SendZooI(GAME *ptGame, UNIT *hUnit)
{
	A5Q6ZOOMSG tMsg;
	CLIENT *ptClient;
	QUEST *pQuest;

	ptClient = SUnitGetClient(hUnit);
	tMsg.abData[0] = 80;
	*(WORD *)&tMsg.abData[1] = 36;
	pQuest = QuestsFind(ptGame, 36);
	*(WORD *)&tMsg.abData[3] = (WORD)((A5Q6RECORD *)pQuest->pQuestRecord)->dwZooClass;
	SCmdSendQuestCommand(SUnitGetClient(hUnit), (const struct SCMDCOPY15 *)&tMsg);
}

void __fastcall A5Q6CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 40, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 40, 1) == 1)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 4)
		return;
	QuestRecordSetBit(pRecord, 40, 0);
	QuestRecordSetBit(pRecord, 40, 13);
	ClientSetStep(SUnitGetClient(hUnit), 5, ptGame->bDifficultyLevel);
}

BYTE __fastcall A5Q6Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	QUEST *pAncients;
	A5Q5RECORD *pAncientsRecord;

	if (nNpcClass >= 537 && nNpcClass <= 539)
	{
		pAncients = QuestsFind(pQuest->ptGame, 35);
		if (pAncients)
		{
			pAncientsRecord = (A5Q5RECORD *)pAncients->pQuestRecord;
			if (pAncientsRecord->bAncientsUp && !pAncientsRecord->nLeft && pQuest->bState == 1 && !((A5Q6RECORD *)pQuest->pQuestRecord)->bNpcMet)
				return TRUE;
		}
	}
	if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 40, 0))
		return FALSE;
	switch (nNpcClass)
	{
	case 511:
		if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 40, 4))
			return TRUE;
		break;
	case 520:
		if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 40, 10))
			return FALSE;
		if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 40, 5))
			return TRUE;
		break;
	case 513:
		if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 40, 6))
			return TRUE;
		break;
	case 521:
		if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 40, 7))
			return TRUE;
		break;
	case 515:
		if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 40, 8))
			return TRUE;
		break;
	case 512:
		if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 40, 9))
			return TRUE;
		break;
	}
	return FALSE;
}

static void __fastcall A5Q6Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q6RECORD *pQuestRecord;

	pQuestRecord = (A5Q6RECORD *)pQuest->pQuestRecord;
	if ((WORD)pqParam->hEventUnit->dwClassId != 521)
		return;
	if (pQuestRecord->bPortalMade)
		return;
	SUnitIterate(pQuest->ptGame, 0, pqParam->hPlayer, A5Q6SpawnPortal);
	pQuestRecord->bPortalMade = 1;
}

static BOOL __fastcall A5Q6SpawnPortal(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	GAMEROOM *hRoom;
	GAMEROOM *hSpot;
	GAMECOORD tCoord;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom || DungeonRoomGetLevelId(hRoom) != A5Q6_LEVEL)
		return FALSE;
	UnitGetPosition(hUnit, &tCoord);
	tCoord.dwX += 5;
	hSpot = (GAMEROOM *)UnitGetPathRoom(hUnit);
	QuestsFindSpot(hRoom, &tCoord, 5, 1024, &hSpot);
	if (hSpot)
		SUnitCreate(2, 565, tCoord.dwX, tCoord.dwY, ptGame, hSpot, 1, 1, 0);
	return TRUE;
}

static void __fastcall A5Q6NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam)
{
	switch ((WORD)pqParam->field_18)
	{
	case 20178:
		QuestRecordSetBit((QUESTBITARRAY *)A5Q6RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 4);
		break;
	case 20177:
		QuestRecordSetBit((QUESTBITARRAY *)A5Q6RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 5);
		break;
	case 20179:
		QuestRecordSetBit((QUESTBITARRAY *)A5Q6RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 6);
		break;
	case 20175:
		QuestRecordSetBit((QUESTBITARRAY *)A5Q6RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 7);
		break;
	case 20180:
		QuestRecordSetBit((QUESTBITARRAY *)A5Q6RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 8);
		break;
	case 20176:
		QuestRecordSetBit((QUESTBITARRAY *)A5Q6RecordI(pQuest->ptGame, pqParam->hPlayer), pQuest->eFilter, 9);
		break;
	}
}

static void __fastcall A5Q6Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q6RECORD *pQuestRecord;
	A5Q5RECORD *pAncientsRecord;
	QUEST *pAncients;
	QUESTBITARRAY *pRecord;
	int nNpcClass;
	int nTable;
	GAME *ptGame = pQuest->ptGame;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	nNpcClass = (int)pqParam->hEventUnit->dwClassId;
	pQuestRecord = (A5Q6RECORD *)pQuest->pQuestRecord;
	if (nNpcClass >= 537 && nNpcClass <= 539)
	{
		pAncients = QuestsFind(pQuest->ptGame, 35);
		if (!pAncients)
			return;
		pAncientsRecord = (A5Q5RECORD *)pAncients->pQuestRecord;
		if (!pAncientsRecord->bAncientsUp || pAncientsRecord->nLeft)
			return;
		if (pQuest->bState == 1 && !pQuestRecord->bNpcMet || pQuest->bState == 2 && pQuestRecord->bNpcMet)
			QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
		return;
	}
	if (StepTestGridBit(pRecord, 40, 0))
	{
		switch (nNpcClass)
		{
		case 511:
			if (!StepTestGridBit(pRecord, 40, 4))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 2);
			else if (StepTestGridBit(pRecord, 40, 13))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			break;
		case 520:
			if (StepTestGridBit(pRecord, pQuest->eFilter, 10))
				return;
			if (!StepTestGridBit(pRecord, 40, 5))
			{
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 4);
				return;
			}
			if (StepTestGridBit(pRecord, 40, 13))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 5);
			return;
		case 513:
			if (!StepTestGridBit(pRecord, 40, 6))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 2);
			else if (StepTestGridBit(pRecord, 40, 13))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			break;
		case 521:
			if (StepTestGridBit(pRecord, 40, 13))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 2);
			return;
		case 515:
			if (!StepTestGridBit(pRecord, 40, 8))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 2);
			else if (StepTestGridBit(pRecord, 40, 13))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			break;
		case 512:
			if (!StepTestGridBit(pRecord, 40, 9))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 2);
			else if (StepTestGridBit(pRecord, 40, 13))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			break;
		}
		return;
	}
	if (pQuest->bState >= 4)
		return;
	nTable = sgnA5Q6NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 9)
		return;
	QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, nTable);
}

static void __fastcall A5Q6UnitKilled(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q6RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	UNIT *hMissile;
	QUESTBITARRAY *pRecord;
	BYTE fCredit;
	int i;
	int nMin;
	int nMax;

	pQuestRecord = (A5Q6RECORD *)pQuest->pQuestRecord;
	QuestsSetAll(pQuest->ptGame, 19);
	if (pQuest->bActive)
	{
		fCredit = FALSE;
		hRoom = (GAMEROOM *)UnitGetPathRoom(pqParam->hEventUnit);
		pQuestRecord->hDeathRoom = hRoom;
		if (!hRoom)
			return;
		QuestsSetStatus(pQuest, 4, NULL, A5Q6SendStatus, TRUE);
		if (pqParam->hPlayer)
		{
			if (pQuest->bActive)
			{
				pRecord = (QUESTBITARRAY *)A5Q6RecordI(pqParam->ptGame, pqParam->hPlayer);
				if (!StepTestGridBit(pRecord, 40, 0))
					fCredit = TRUE;
			}
			pQuestRecord->nCredited = 0;
			SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q6CreditNear);
			SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q6FlagParty);
			SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q6FlagSeen);
			SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q6UnitEvent);
			if (fCredit)
			{
				nMin = pQuest->ptGame->bDifficultyLevel * 6000 + 1500;
				nMax = pQuest->ptGame->bDifficultyLevel * 6000 + 3000;
				if (nMax >= 65535)
					nMax = 65535;
				for (i = 0; i < pQuestRecord->nCredited; i++)
				{
					QuestsDropItem(pQuest, pqParam, 95);
					ITEMSDropGoldPiles(pQuest->ptGame, pqParam->hEventUnit, SeedBetween(QuestsGetSeed(pQuest->ptGame), nMin, nMax));
				}
			}
			GameFlushClients(pQuest->ptGame);
		}
		if (pQuest->bState != 5)
			pQuest->bState = 5;
	}
	hMissile = SkillsCreateMissileAt(pqParam->ptGame, pqParam->hEventUnit, 1, 625, UnitGetX(pqParam->hEventUnit), UnitGetY(pqParam->hEventUnit));
	if (hMissile)
	{
		hRoom = (GAMEROOM *)UnitGetPathRoom(hMissile);
		DungeonRoomSetHold(hRoom, 0);
	}
}

static BOOL __fastcall A5Q6SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if ((StepTestGridBit(pRecord, 40, 0) || StepTestGridBit(pRecord, 40, 15)) && !StepTestGridBit(pRecord, 40, 13) && !StepTestGridBit(pRecord, 40, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 36);
	return FALSE;
}

static BOOL __fastcall A5Q6FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;
	WORD wParty;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (!StepTestGridBit(pRecord, 40, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q6CreditPartyMember, NULL);
	return FALSE;
}

static BOOL __fastcall A5Q6FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 40, 0) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 40, 14);
	QuestsSendFlagInAct(hUnit, 36, 0);
	return FALSE;
}

static BOOL __fastcall A5Q6UnitEvent(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	A5Q6CMD tCmd;
	CLIENT *ptClient;
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 40, 13))
	{
		ptClient = SUnitGetClient(hUnit);
		tCmd.bCmd = 93;
		tCmd.bQuest = 36;
		tCmd.bStatusFlags = 2;
		SCmdSendQuestStatus(ptClient, &tCmd);
		SUnitSetEvent(hUnit, 82, hUnit);
	}
	return FALSE;
}

static BOOL __fastcall A5Q6CreditNear(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	GAMEROOM *hRoom;
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 40, 0) == 1)
		return FALSE;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (hRoom)
	{
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
		if (DungeonRoomGetLevelId(hRoom) == A5Q6_LEVEL && !StepTestGridBit(pRecord, 40, 0) && !StepTestGridBit(pRecord, 40, 1))
		{
			QuestRecordSetBit(pRecord, 40, 13);
			QuestRecordSetBit(pRecord, 40, 0);
			ClientSetStep(SUnitGetClient(hUnit), 5, ptGame->bDifficultyLevel);
			pQuest = QuestsFind(ptGame, 36);
			if (pQuest)
				((A5Q6RECORD *)pQuest->pQuestRecord)->nCredited++;
		}
	}
	return FALSE;
}

static void __fastcall A5Q6ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;
	int nLevelOld;
	int nLevelNew;

	nLevelOld = (int)pqParam->field_14;
	nLevelNew = (int)pqParam->field_18;
	if (nLevelNew == 109)
		A5Q6SendZooI(pqParam->ptGame, pqParam->hPlayer);
	if (nLevelOld == 109)
	{
		QuestsPlayerLeft(pQuest, pqParam);
		if (pQuest->bState == 2)
		{
			hPlayer = pqParam->hPlayer;
			ptGame = pqParam->ptGame;
			pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
			if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
				return;
			if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
				return;
#line 625
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
			if (pQuest->bStatus != 1)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A5Q6SendStatus, TRUE);
			}
			SUnitIterate(pQuest->ptGame, 0, NULL, A5Q6FlagPlayer);
		}
	}
	if (nLevelNew >= 131)
	{
		if (pQuest->bActive && pQuest->bStatus < 2)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 2, NULL, A5Q6SendStatus, TRUE);
		}
		SUnitIterate(pQuest->ptGame, 0, NULL, A5Q6FlagPlayer);
	}
}

void __fastcall A5Q6Init(QUEST *pQuest)
{
	A5Q6RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A5Q4PlayerLeft;   /* FIT: names A5Q4PlayerLeft, the right function is A5Q6PlayerLeft */
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q6ChangedLevel;
	pQuest->pCallback[8] = A5Q6UnitKilled;
	pQuest->pCallback[0] = A5Q6Talk;
	pQuest->pCallback[2] = A5Q6Activate;
	pQuest->pCallback[11] = A5Q6NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q6PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A5Q6PlayerJoined;
	pQuest->ptNpcTables = sgtA5Q6Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 808
	pQuestRecord = (A5Q6RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q6RECORD));
	pQuest->pQuestRecord = (QUESTBITARRAY *)pQuestRecord;
	pQuest->eFilter = 40;
	pQuest->pStatusFilter = NULL;
	pQuest->bDoneStateMin = 4;
	pQuest->pActiveFilter = A5Q6Active;
	pQuest->pSequence = A5Q6Sequence;
	pQuest->dwNextQuestId = 37;
	for (i = 0; i < (int)(sizeof(A5Q6RECORD) / sizeof(DWORD)); i++)
		((DWORD *)pQuestRecord)[i] = 0;
	QuestsPlayersClear(&pQuestRecord->tPlayers);
	pQuestRecord->nPortalMode = 1;
	pQuestRecord->nLastPortalMode = 1;
}

BOOL __fastcall A5Q6FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	QUESTBITARRAY *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 40, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 40, 1) == 1)
		return FALSE;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return FALSE;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return FALSE;
	if (DrlgGetActNum(dwLevelId) != 4)
		return FALSE;
	pQuest = QuestsFind(ptGame, 36);
	if (!pQuest)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 40, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
		QuestRecordSetBit(pRecord, 40, 3);
	return FALSE;
}

BYTE __fastcall A5Q6Sequence(QUEST *pQuestInfo)
{
	QUEST *pQuest;

	pQuest = QuestsFind(pQuestInfo->ptGame, 36);
	if (pQuest->bActive && !pQuest->bState)
	{
		((A5Q6RECORD *)pQuest->pQuestRecord)->bNpcMet = 1;
		pQuest->bState = 2;
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q6SendStatus, TRUE);
		SUnitIterate(pQuest->ptGame, 0, NULL, A5Q6FlagPlayer);
	}
	return TRUE;
}

void __fastcall A5Q6PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;

	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0))
		QuestRecordSetBit(pRecord, pQuest->eFilter, 10);
}

void __fastcall A5Q6PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUESTBITARRAY *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;

	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, pQuest->eFilter, 0) || StepTestGridBit(pRecord, pQuest->eFilter, 15))
	{
		QuestRecordSetBit(pRecord, pQuest->eFilter, 10);
		ClientSetStep(SUnitGetClient(pqParam->hPlayer), 5, pQuest->ptGame->bDifficultyLevel);
		return;
	}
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
		((A5Q6RECORD *)pQuest->pQuestRecord)->bNpcMet = 1;
		pQuest->bStatus = 1;
		pQuest->bState = 3;
	}
}

void __fastcall A5Q6OpenChamber(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 36);
	if (!pQuest)
		return;
	((A5Q6RECORD *)pQuest->pQuestRecord)->bChamberOpen = 1;
	if (!pQuest->bActive || pQuest->bStatus >= 3)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 3, NULL, A5Q6SendStatus, TRUE);
}

BOOL __fastcall A5Q6ChamberClosed(GAME *ptGame, UNIT *hPlayer)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 36);
	if (pQuest && ((A5Q6RECORD *)pQuest->pQuestRecord)->bChamberOpen == 1)
		return FALSE;
	return TRUE;
}

void __fastcall A5Q6ObjInitPortal(OBJINIT *ptInit)
{
	A5Q6RECORD *pQuestRecord;

	pQuestRecord = (A5Q6RECORD *)QuestsFind(ptInit->ptGame, 36)->pQuestRecord;
	UnitSetMode(ptInit->hObject, pQuestRecord->nPortalMode);
	pQuestRecord->nPortalMode = 2;
}

BOOL __fastcall A5Q6OperatePortal(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	GAMEROOM *hRoom;

	pQuest = QuestsFind(pObjectParam->ptGame, 36);
	if (!pQuest)
		return FALSE;
	hRoom = (GAMEROOM *)UnitGetPathRoom(pObjectParam->hPlayer);
	if (!hRoom)
		return FALSE;
	if (DungeonRoomGetLevelId(hRoom) == 131)
	{
		if (((A5Q6RECORD *)pQuest->pQuestRecord)->bChamberOpen == 1)
		{
			LevelWarpUnit(pObjectParam->ptGame, pObjectParam->hPlayer, A5Q6_LEVEL, 11);
			return FALSE;
		}
	}
	else
		LevelWarpUnit(pObjectParam->ptGame, pObjectParam->hPlayer, 131, 0);
	return FALSE;
}

void __fastcall A5Q6ObjInitLastPortal(OBJINIT *ptInit)
{
	A5Q6RECORD *pQuestRecord;

	pQuestRecord = (A5Q6RECORD *)QuestsFind(ptInit->ptGame, 36)->pQuestRecord;
	UnitSetMode(ptInit->hObject, pQuestRecord->nLastPortalMode);
	pQuestRecord->nLastPortalMode = 2;
}

BOOL __fastcall A5Q6OperateLastPortal(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	PLRINFO *ptInfo;
	CLIENT *ptClient;
	QUESTBITARRAY *pRecord;

	pQuest = QuestsFind(pObjectParam->ptGame, 36);
	if (((A5Q6RECORD *)pQuest->pQuestRecord)->nLastPortalMode != 2)
		return FALSE;
	pRecord = (QUESTBITARRAY *)A5Q6RecordI(pObjectParam->ptGame, pObjectParam->hPlayer);
	if (StepTestGridBit(pRecord, 40, 13))
	{
		LevelWarpUnit(pObjectParam->ptGame, pObjectParam->hPlayer, 109, 0);
		ptClient = SUnitGetClient(pObjectParam->hPlayer);
		ptInfo = (PLRINFO *)UnitGetPlrInfo(pObjectParam->hPlayer);
		GameFlushClients(pQuest->ptGame);
		if (ptClient && !PlayerIsBusy(pObjectParam->hPlayer))
		{
			SUnitResetInteract(pObjectParam->hPlayer);
			ptInfo->bBusy = TRUE;
			SCmdSendVideo(ptClient, 7);
			QuestRecordSetBit(pRecord, pQuest->eFilter, 10);
		}
		return FALSE;
	}
	SUnitSetEvent(pObjectParam->hPlayer, 18, pObjectParam->hPlayer);
	return FALSE;
}

void __fastcall A5Q6ObjInitZoo(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q6RECORD *pQuestRecord;
	int i;

	pQuest = QuestsFind(ptInit->ptGame, 36);
	pQuestRecord = (A5Q6RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bZooChosen)
		return;
	i = 0;
	while (!pQuestRecord->bZooChosen && i < 10)
	{
		pQuestRecord->dwZooClass = SeedBetween(QuestsGetSeed(pQuest->ptGame), 1, 575);
		i++;
		if (((MONSTATSTXT *)MonsterTblsGetStats(pQuestRecord->dwZooClass))->bZoo)
			pQuestRecord->bZooChosen = 1;
	}
	if (!pQuestRecord->bZooChosen)
	{
		pQuestRecord->bZooChosen = 1;
		pQuestRecord->dwZooClass = 0;
	}
	if (pQuestRecord->bZooChosen)
		SUnitIterate(ptInit->ptGame, 0, NULL, A5Q6SendZoo);
}

BOOL __fastcall A5Q6SendZoo(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	A5Q6SendZooI(ptGame, hUnit);
	return FALSE;
}

void __fastcall A5Q6SpawnMinion(GAME *ptGame, GAMEROOM *hRoom, UNIT *hMissile)
{
	GAMECOORD tCoord;
	GAMEROOM *hSpotRoom;

	hSpotRoom = NULL;
	UnitGetPosition(hMissile, &tCoord);
	tCoord.dwX -= 5;
	tCoord.dwY -= 5;
	QuestsFindSpot(hRoom, &tCoord, 5, 1024, &hSpotRoom);
	if (hSpotRoom)
		MonsterSpawn(ptGame, hSpotRoom, (int)tCoord.dwX, (int)tCoord.dwY, 521, 1, 4, 66);
}
