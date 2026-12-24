#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterEval.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "MonsterEval.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../SKILLS/Skills.h"
#include "MonsterMode.h"

#define NUM_DIFFICULTY_LEVELS	3
#define UNIT_MONSTER			1

static FORMATIONPOINT sgatFormation0[5] =
{
	{ 4, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 2, 1, 0 }, { 1, 2, 0 },
};
static const FORMATIONPOINT *sgaptFormations[1] =
{
	sgatFormation0,
};

FORMATIONPOINT * __fastcall MonsterPickFormation(GAMEROOM *hRoom)
{
	D2SEED *ptSeed;
	if (hRoom)
		ptSeed = &ROOM5(hRoom)->tSeed;
	else
		ptSeed = 0;
	return (FORMATIONPOINT *)sgaptFormations[SeedRand(ptSeed, 1)];
}

int __fastcall MonsterRegionGetKind(MONREGION *ptRegion, GAMEROOM *hRoom)
{
	BYTE bCount;
	BYTE bMax2;
	int nRooms;
	int nPop;

	bMax2 = ptRegion->bMonUMax;
	bCount = (BYTE)ptRegion->nUniques;
	if (bCount < ptRegion->bMonUMin && (nRooms = ptRegion->nRooms) != 0)
	{
		nPop = ptRegion->dwRoomsPopulated;
		if ((int)SeedRand((D2SEED *)(hRoom ? (DWORD)&ROOM5(hRoom)->tSeed : 0), 100) < (int)(nPop * 100) / nRooms)
			return 0;
	}
	if (bCount < bMax2)
	{
		if ((int)SeedRand((D2SEED *)(hRoom ? (DWORD)&ROOM5(hRoom)->tSeed : 0), 100) <= 5)
			return 0;
	}
	return ((int)SeedRand((D2SEED *)(hRoom ? (DWORD)&ROOM5(hRoom)->tSeed : 0), 100) > 35) + 1;
}

BOOL __fastcall MonsterEvalIsAlive(UNIT *hUnit)
{
	return hUnit->eType == UNIT_MONSTER;
}

void __fastcall MonsterEvalKilled(UNIT *hKiller  , UNIT *hUnit, GAME *ptGame)
{
	int nStat13;

#line 32
	D2ASSERT(hKiller);
	if ((hUnit->dwFlags0 & 67108864) == 67108864)
		return;
	nStat13 = StatsUnitGetBaseValue(hUnit, 13);
	DWORD nBase = StatsUnitGetBaseValue(hUnit, 12);
	SUnitDmgAwardExp(ptGame, hKiller, hUnit, nBase, nStat13);
}

struct MONSTATSEVAL7
{
 	BYTE		unobserved_000[508];
 	int			nElMinD;
 	int			nElMaxD;
 	int			nElDur;
};

void __fastcall MonsterEvalSetDamage(UNIT *hUnit, int eMode)
{
	MONSTATSTXT *ptStats;
	int anBonus[4];
	DWORD dwStatList;
	GAME *ptGame;
	int nDifficulty;
	int nMinDamage;
	int nMaxDamage;
	int nToHit;
	int nElMin;
	int nElMax;
	int nElDur;
	BYTE bElType;

	ptStats = ((MONSTERDATA *)(hUnit->uTypeData))->ptMonStats;
	memset(anBonus, 0, sizeof(anBonus));
	SkillsGetDamage(hUnit, eMode, anBonus);
	dwStatList = (DWORD)(STATLIST *)StatsFindListByMask(hUnit, 1);
	StatsListReset((void *)dwStatList);
	ptGame = SUnitGetGame(hUnit);
	nDifficulty = ptGame->bDifficultyLevel;
#line 82
	D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	switch (eMode)
	{
	case 4:
		nMinDamage = ptStats->pnAttack1MinDamage[nDifficulty] + anBonus[0];
		nMaxDamage = ptStats->pnAttack1MaxDamage[nDifficulty] + anBonus[1];
		nToHit = ptStats->A1ToHit[nDifficulty] + anBonus[2];
		goto setdamage;
	case 5:
		nMinDamage = ptStats->A2MinD[nDifficulty] + anBonus[0];
		nMaxDamage = ptStats->A2MaxD[nDifficulty] + anBonus[1];
		nToHit = ptStats->A2ToHit[nDifficulty] + anBonus[2];
		goto setdamage;
	case 8:
		nMinDamage = ptStats->S1MinD[nDifficulty] + anBonus[0];
		nMaxDamage = ptStats->S1MaxD[nDifficulty] + anBonus[1];
		nToHit = ptStats->S1ToHit[nDifficulty] + anBonus[2];
	setdamage:
		StatsListSetValueB((void *)dwStatList, 21, nMinDamage);
		StatsListSetValueB((void *)dwStatList, 22, nMaxDamage);
		StatsListSetValueB((void *)dwStatList, 19, nToHit);
		break;
	}
	StatsListSetValueB((void *)dwStatList, 20, anBonus[3]);
	if (ptStats->ElMode <= 0 || eMode != ptStats->ElMode)
		return;
	if (ptStats->ElPct < 100 && SeedRand(&hUnit->tSeed, 100) >= ptStats->ElPct)
		return;
	nElMin = ((struct MONSTATSEVAL7 *)ptStats)->nElMinD;
	nElMax = ((struct MONSTATSEVAL7 *)ptStats)->nElMaxD;
	nElDur = ((struct MONSTATSEVAL7 *)ptStats)->nElDur;
	bElType = ptStats->ElType;
	if (bElType == 10)
		bElType = (BYTE)(SeedRand(&hUnit->tSeed, 5) + 1);
	switch (bElType)
	{
	case 1:
		StatsListSetValueB((void *)dwStatList, 48, nElMin);
		StatsListSetValueB((void *)dwStatList, 49, nElMax);
		break;
	case 2:
		StatsListSetValueB((void *)dwStatList, 50, nElMin);
		StatsListSetValueB((void *)dwStatList, 51, nElMax);
		break;
	case 3:
		StatsListSetValueB((void *)dwStatList, 52, nElMin);
		StatsListSetValueB((void *)dwStatList, 53, nElMax);
		break;
	case 4:
		StatsListSetValueB((void *)dwStatList, 54, nElMin);
		StatsListSetValueB((void *)dwStatList, 55, nElMax);
		StatsListSetValueB((void *)dwStatList, 56, nElDur);
		break;
	case 5:
		StatsListSetValueB((void *)dwStatList, 57, nElMin);
		StatsListSetValueB((void *)dwStatList, 58, nElMax);
		StatsListSetValueB((void *)dwStatList, 59, nElDur * 5);
		break;
	case 6:
		StatsListSetValueB((void *)dwStatList, 60, nElMin);
		StatsListSetValueB((void *)dwStatList, 61, nElMax);
		break;
	case 7:
		StatsListSetValueB((void *)dwStatList, 62, nElMin);
		StatsListSetValueB((void *)dwStatList, 63, nElMax);
		break;
	case 8:
		StatsListSetValueB((void *)dwStatList, 64, nElMin);
		StatsListSetValueB((void *)dwStatList, 65, nElMax);
		break;
	case 9:
		StatsListSetValueB((void *)dwStatList, 66, nElDur);
		break;
	case 11:
		StatsListSetValueB((void *)dwStatList, 316, nElMin);
		StatsListSetValueB((void *)dwStatList, 317, nElMax);
		StatsListSetValueB((void *)dwStatList, 315, nElDur);
		break;
	}
}

WORD __fastcall MonsterEvalHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, DWORD dwUnused)
{
	if (!dwUnused)
		return SUnitDmgHit(ptGame, hUnit, hTarget, (int)dwArg);
	return SUnitDmgHit(ptGame, hUnit, hTarget, (int)dwArg);
}

void __fastcall MonsterEvalAttack(UNIT *hUnit, GAME *ptGame)
{
	UNIT *hTarget;
	DAMAGE tDamage;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = (WORD)SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
}

void __fastcall MonsterEvalDamageFlags(GAME *ptGame, UNIT *hAttacker, UNIT *hUnit, DAMAGE *ptDamage)
{
	if (!(ptDamage->wFlags & 4))
		return;
	if (MonsterUnitGetTypeLocalIndex(hUnit) != 78)
		return;
	if ((ptDamage->wFlags & 4) && !StatsGetState(hUnit, 1))
		ptDamage->wFlags |= 8;
}
