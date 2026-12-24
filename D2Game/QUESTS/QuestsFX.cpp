#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Game\\QUESTS\\QuestsFX.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../ITEMS/Items.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterUnique.h"
#include "QUESTS.h"
#include "a2q8.h"
#include "QuestsFX.h"
#include "../SKILLS/Skills.h"

#define UNIT_MONSTER		1
#define QUESTSFX_NPC		408
#define QUESTSFX_STAIRS		386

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
	{ { { 410, 0, { 0, 0 }, 2 } }, 0 },
};

void __fastcall QuestsFXDropGems(QUEST *pQuest  , UNIT *hObject)
{
	A4Q3RECORD *pQuestRecord;
	int nLevel;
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
			if (ITEMSDropFromUnit(pQuest->ptGame, hObject, 2, &nLevel, NULL, 57, FALSE))
				nDropped++;
		}
		if (!nDropped)
			return;
		pQuestRecord->nDropsLeft--;
		if (pQuestRecord->nDropsLeft <= 0)
		{
			pQuestRecord->bGemsPending = 0;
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

BYTE __fastcall QuestsFXActive(QUEST *pQuest  , int nNpcClass, UNIT *hPlayer, void *pPlayerRecord)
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

void __fastcall QuestsFXOnBloodravenDeath(GAME *ptGame  , UNIT *hUnit)
{
	QuestsFXAffectNear(ptGame, hUnit, 35, 25, 125, TRUE);
}

void __fastcall QuestsFXAffectNear(GAME *ptGame  , UNIT *hUnit, int nRange, int nDelayMin  , int nDelayMax , BOOL fUndead)
{
	UNITFINDDATA tFind;
	UNITFINDARGS tArgs;
	MONSTATSTXT *ptMonStats;
	GAMEROOM *hRoom;
	BOOL fAffected;
	int nX;
	int nY;
	int nDelay;
	int i;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
#line 32
	D2ASSERT(nDelayMax);
#line 33
	D2ASSERT(nDelayMax > nDelayMin);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.hExcluded = hUnit;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	tArgs.dwFlags = 1411;
	tArgs.nX = nX;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (tFind.phUnitsArray[i]->eType != UNIT_MONSTER)
			continue;
		ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(tFind.phUnitsArray[i]->dwClassId);
		fAffected = FALSE;
		if (StatsUnitGetAlignment(tFind.phUnitsArray[i]) == 2)
			fAffected = TRUE;
		if (fUndead && !ptMonStats->bLUndead && !ptMonStats->bHUndead)
			continue;
		if (!fAffected)
			continue;
		if (nDelayMax - nDelayMin)
			nDelay = (int)SeedRand(&hUnit->tSeed, nDelayMax - nDelayMin);
		else
			nDelay = 0;
		EventAdd(ptGame, tFind.phUnitsArray[i], 7, ptGame->nFrame + nDelay + nDelayMin);
		MonsterUniqueAddMod(ptGame, tFind.phUnitsArray[i], 21, FALSE);
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
}

void __fastcall QuestsFXOnMephistoDeath(GAME *ptGame  , UNIT *hUnit)
{
	MISSILECREATE tCreate;
	int i;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.dwFlags = 32768;
	tCreate.eMissile = 299;
	tCreate.nLevel = 1;
	tCreate.nRange = 100;
	MissilesCreate(ptGame, &tCreate);
}

void __fastcall QuestsFXOnAndarielDeath(GAME *ptGame  , UNIT *hUnit)
{
	QuestsFXAffectNear(ptGame, hUnit, 35, 1, 51, FALSE);
}

void __fastcall QuestsFXOnRadamentDeath(GAME *ptGame  , UNIT *hUnit)
{
	int nDelayMax;
	int nX;
	int nY;

	nDelayMax = ((MISSILESTXT *)MissileTblsGetMissile(MISSILE_RADAMENTDEATH))->Range - 100;
	if (nDelayMax < 100)
		nDelayMax = 100;
	QuestsFXAffectNear(ptGame, hUnit, 35, 40, nDelayMax, FALSE);
	nY = (int)UnitGetY(hUnit);

	SkillsCreateMissileAt(ptGame, hUnit, 1, MISSILE_RADAMENTDEATH, ((int)UnitGetX(hUnit)), nY);
}

void __fastcall QuestsFXOpenStairs(GAME *ptGame  , UNIT *hUnit)
{
	MISSILECREATE tCreate;
	MISSOBJECTSTXT *ptObjectTxt;
	UNIT *hStairs;
	UNIT *hMissile;
	int i;
	GAMEROOM *hRoom;

	hStairs = (UNIT *)UnitFindsTestUnitNearRoom((DUNGEONROOM *)UnitGetPathRoom(hUnit), 2, QUESTSFX_STAIRS);
#line 136
	D2ASSERT(hStairs);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1056;
	tCreate.eMissile = 368;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nDX = (int)UnitGetX(hStairs);
	tCreate.nDY = (int)UnitGetY(hStairs);
	tCreate.nLevel = 1;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		MissileSetScratchFirst(hMissile, hStairs->dwId);
		hRoom = (GAMEROOM *)UnitGetPathRoom(hStairs);
		DungeonRoomSetHold(hRoom, 0);
		return;
	}
	if (hStairs->dwMode)
		return;
	UnitSetMode(hStairs, 1);
	ptObjectTxt = (MISSOBJECTSTXT *)ObjTblsGetObject(QUESTSFX_STAIRS);
	EventAdd(ptGame, hStairs, 1, ptGame->nFrame + (int)((DWORD)ptObjectTxt->FrameCnt[1] >> 8));
}

void __fastcall QuestsFXOnIzualDeath(GAME *ptGame  , UNIT *hUnit)
{
	QuestsFXAffectNear(ptGame, hUnit, 105, 1, 2, FALSE);
}
