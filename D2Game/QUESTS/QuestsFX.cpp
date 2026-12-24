#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\QUESTS\\QuestsFX.cpp"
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
#define QUESTSFX_STAIRS		386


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

void __fastcall FriendlyAffectNear(GAME *ptGame, UNIT *hUnit)
{
	QuestsFXAffectNear(ptGame, hUnit, 35, 25, 125, FALSE);
}

void __fastcall QuestsFXOnAncientDeath(GAME *ptGame, UNIT *hUnit)
{
}
