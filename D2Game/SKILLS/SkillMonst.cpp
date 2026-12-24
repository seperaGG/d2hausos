#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillMonst.cpp"

#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../GAME/Event.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/Objects.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkilPal.h"
#include "SkillAma.h"
#include "SkillBar.h"
#include "SkillEMonst.h"
#include "SkillMonst.h"
#include "SkillNec.h"
#include "Skills.h"
#include "SkillCurse.h"
#include "SkillSor.h"

#define MONSTER_INFERNOSENTRY	415
#define MONSTER_492				492
#define MONSTER_506				506
#define MONSTER_NEST528			528
#define SKILL_311				311
#define SKILL_MONSTER_START		156
#define NUM_MONSTER_SKILLS		61
#define MONSTER_PRISONFL		340
#define NUM_MONSTER_CURSES		8

typedef void (__fastcall *PFNSKILLMONSTCURSE)(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel);

BOOL __fastcall SkillsShamanFire(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nRunCount;
	int nRunIndex;

	hUnit->dwFlags0 |= 64;
	MonsterTblsGetRun(hUnit->dwClassId, &nRunCount, &nRunIndex);
	SkillsCreateMissile(ptGame, nRunIndex + MISSILE_SHAFIRE1, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsUnHolyBolt(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nRunCount;
	int nRunIndex;

	hUnit->dwFlags0 |= 64;
	MonsterTblsGetRun(hUnit->dwClassId, &nRunCount, &nRunIndex);
	SkillsCreateMissile(ptGame, nRunIndex + MISSILE_UNHOLYBOLT1, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsFireHitStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int nDamage;
	int i;
	SKILL *hSkill;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	SkillsSetNodeFlags(hSkill, 8);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	if (hUnit->eType == UNIT_PLAYER)
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 100);
	else
		tDamage.wFlags = MonsterEvalHit(ptGame, hUnit, hTarget, (DWORD)(nLevel * 5 + 15), 0);
	if (tDamage.wFlags & 1)
	{
		nDamage = (int)((SeedRand(&hUnit->tSeed, 3) + nLevel) << 8);
		tDamage.nFireDamage = nDamage;
		if (hUnit->dwClassId == 30 || hUnit->dwClassId == 32)
		{
			tDamage.nColdDamage = nDamage;
			tDamage.nColdLength = SkillsCalcParamThreeByLevel(SKILL_MONSTER_START, nLevel);
			tDamage.nFireDamage = 0;
		}
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsFireHit(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsMaggotEggStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nRunIndex;
	int nRunCount;
	SKILL *hSkill;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	MonsterTblsGetRun(hUnit->dwClassId, &nRunCount, &nRunIndex);
	SkillsSetNodeScratchD(hSkill, 0);
	SkillsSetNodeScratchE(hSkill, nLevel);
	SkillsSetNodeScratchF(hSkill, nRunIndex + 180);
	hUnit->dwFlags0 &= ~14;
	PathReplaceCollisionMask(hUnit, TRUE);
	return TRUE;
}

BOOL __fastcall SkillsMaggotEgg(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DWORD dwFrame;
	DWORD dwCount;
	SKILL *hSkill;
	UNIT *hSpawn;
	int nSpawned;
	int nRadius;
	int nTries;

	UnitGetAnimFrameAndCount(hUnit, &dwFrame, &dwCount);
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	nSpawned = 0;
	hUnit->nSeqRate = 0;
	hSpawn = MonsterSpawnNear(ptGame, hUnit, (int)SkillsGetNodeScratchF(hSkill), 8, -1, 0);
	if (hSpawn)
	{
		nSpawned = 1;
		hSpawn->dwFlags0 |= 67108864;
	}
	nRadius = 1;
	for (nTries = 0; nSpawned < nLevel && nRadius < 5 && nSpawned < 12 && nTries < 24; nTries++)
	{
		hSpawn = MonsterSpawnNear(ptGame, hUnit, (int)SkillsGetNodeScratchF(hSkill), 8, nRadius, 0);
		if (hSpawn)
		{
			hSpawn->dwFlags0 |= 67108864;
			nSpawned++;
		}
		else
			nRadius++;
	}
	SUnitDmgKill(ptGame, hUnit, SUnitGetTarget(ptGame, hUnit), TRUE);
	return TRUE;
}

BOOL __fastcall SkillsMagottUpStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	GAMEROOM *hRoom;
	int nX;
	int nY;
	BOOL fRet;

	hUnit->dwFlags0 |= 14;

	fRet = SUnitMoveToRoom(ptGame, hUnit, ((GAMEROOM *)UnitGetPathRoom(hUnit)), ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), FALSE, FALSE);
#line 196
	D2WARN(fRet);

	CollisnSetPattern(((GAMEROOM *)UnitGetPathRoom(hUnit)), ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), 1, 4096);
	return TRUE;
}

BOOL __fastcall SkillsMagottDownStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	GAMEROOM *hRoom;
	int nX;
	int nY;

	hUnit->dwFlags0 &= ~14;

	CollisnClearPattern(((GAMEROOM *)UnitGetPathRoom(hUnit)), ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), 5, 4096);
	return TRUE;
}

BOOL __fastcall SkillsMagottDown(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DWORD dwFrame;
	DWORD dwCount;
	int nLife;
	int nMaxLife;

	UnitGetAnimFrameAndCount(hUnit, &dwFrame, &dwCount);
	if ((int)dwFrame <= 0)
		hUnit->nSeqRate = 0;
	nLife = StatsUnitGetValue(hUnit, 6);
	nMaxLife = StatsUnitCalcMaxHp(hUnit);
	if (nLife < nMaxLife * 3 / 4)
		StatsUnitAddValue(hUnit, 6, nMaxLife / 10);
	hUnit->dwFlags0 |= 64;
	return TRUE;
}

BOOL __fastcall SkillsMagottLay(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hEgg;
	BYTE abSteps[8];
	GAMEROOM *hRoom;
	UNIT *hTarget;
	int nOffsetX;
	int nOffsetY;
	int nRunIndex;
	int nRunCount;
	int nX;
	int nY;
	BYTE bDir;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	bDir = (BYTE)UnitSetPositionExtra(hUnit, (int)UnitGetX(hTarget), (int)UnitGetY(hTarget));
	abSteps[0] = 10;
	abSteps[1] = 8;
	abSteps[2] = 22;
	abSteps[3] = 20;
	abSteps[4] = 18;
	abSteps[5] = 16;
	abSteps[6] = 14;
	abSteps[7] = 12;
	bDir = abSteps[MonsterRegionLookupTableB(bDir)];
	MonsterRegionGetOffsetPair(bDir, &nOffsetX, &nOffsetY);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nX = (int)UnitGetX(hUnit) + nOffsetX;
	nY = (int)UnitGetY(hUnit) + nOffsetY;
	MonsterTblsGetRun(hUnit->dwClassId, &nRunCount, &nRunIndex);
	hEgg = MonsterSpawn(ptGame, hRoom, nX, nY, nRunIndex + MONSTER_SANDMAGGOTEGG, 8, -1, 0);
	if (hEgg)
		hEgg->dwFlags0 |= 67108864;
	hUnit->bAnimEvent = 0;
	return TRUE;
}

BOOL __fastcall SkillsAndrialSprayStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *hSkill;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	SkillsSetNodeScratchC(hSkill, UnitGetX(hTarget));
	SkillsSetNodeScratchD(hSkill, UnitGetY(hTarget));
	return TRUE;
}

BOOL __fastcall SkillsAndrialSpray(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	SKILL *hSkill;
	DWORD dwSpotX;
	DWORD dwSpotY;
	DWORD dwFrame;
	DWORD dwCount;
	int nOffsetX;
	int nOffsetY;
	int nX;
	int nY;
	int i;
	BYTE bDir;
	BYTE bStep;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	dwSpotX = SkillsGetNodeScratchC(hSkill);
	dwSpotY = SkillsGetNodeScratchD(hSkill);
	BYTE aabSpray[8][9] = {
		{ 27, 14, 15, 3, 99, 7, 21, 22, 31 },
		{ 26, 12, 13, 2, 99, 6, 19, 20, 30 },
		{ 25, 10, 11, 1, 99, 5, 17, 18, 29 },
		{ 24, 8, 9, 0, 99, 4, 15, 16, 28 },
		{ 31, 22, 23, 7, 99, 3, 13, 14, 27 },
		{ 30, 20, 7, 6, 99, 2, 1, 12, 26 },
		{ 29, 18, 19, 5, 99, 1, 9, 10, 25 },
		{ 28, 16, 17, 4, 99, 0, 23, 8, 24 } };
	bDir = (BYTE)UnitSetPositionExtra(hUnit, dwSpotX, dwSpotY);
	bDir = MonsterRegionLookupTableB(bDir);
	BYTE abSteps[8] = { 29, 28, 27, 26, 25, 24, 31, 30 };
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	MonsterRegionGetOffsetPair(abSteps[bDir], &nOffsetX, &nOffsetY);
	nX += nOffsetX;
	nY += nOffsetY;
	UnitGetAnimFrameAndCount(hUnit, &dwFrame, &dwCount);
	bStep = (&aabSpray[bDir][0])[dwFrame - 4];
	if (bStep != 99)
	{
		MonsterRegionGetOffsetPair(bStep, &nOffsetX, &nOffsetY);
		nX += nOffsetX;
		nY += nOffsetY;
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = 1;
	tCreate.eMissile = MISSILE_ANDRIAL;
	MissilesCreate(ptGame, &tCreate);
	return TRUE;
}

BOOL __fastcall SkillsAndyPoisonBolt(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	hUnit->dwFlags0 |= 64;
	SkillsCreateMissile(ptGame, MISSILE_ANDYPOISONBOLT, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsPoisonBallTrap(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	hUnit->dwFlags0 |= 64;
	SkillsCreateMissile(ptGame, MISSILE_TRAP_POISON_BALL_LEFT, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsCursedBallTrapRight(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	hUnit->dwFlags0 |= 64;
	SkillsCreateMissile(ptGame, MISSILE_TRAP_CURSED_SKULL_RIGHT, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsCursedBallTrapLeft(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	hUnit->dwFlags0 |= 64;
	SkillsCreateMissile(ptGame, MISSILE_TRAP_CURSED_SKULL_LEFT, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsUseLevelAsMissile(GAME *ptGame, UNIT *hUnit, int nMissile)
{
	UNIT *hOwner;
	int nLevel;

	nLevel = 1;
	hUnit->dwFlags0 |= 64;
	switch (nMissile) {
	case 208: case 209: case 210: case 211:
		hOwner = AiGetOwner(hUnit);
		if (hOwner)
			nLevel = (int)SkillsCalcNodeLevel(hOwner, (SKILL *)SkillsFindByKey(hOwner, SKILL_SKELETON_MASTERY, -1), 1) + 1;
		break;
	case 247:
		hOwner = AiGetOwner(hUnit);
		if (hOwner)
			nLevel = (int)SkillsCalcNodeLevel(hOwner, (SKILL *)SkillsFindByKey(hOwner, SKILL_HYDRA, -1), nLevel);
		break;
	default:
		nLevel = StatsUnitGetValue(hUnit, 12); }

	SkillsCreateMissile(ptGame, nMissile, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsJumpStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	GAMEROOM *hRoom;
	UNIT *hTarget;
	SKILL *hSkill;
	int nX;
	int nY;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
#line 413
	D2ASSERT(hSkill);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
	{
		nX = (int)PathGetTargetX(hUnit->ptPath);
		nY = (int)PathGetTargetY(hUnit->ptPath);
		SkillsSetNodeScratchF(hSkill, -1);
	}
	else
	{
		nX = (int)UnitGetX(hTarget);
		nY = (int)UnitGetY(hTarget);
		nX = nX * 2 - (int)UnitGetX(hUnit);
		nY = nY * 2 - (int)UnitGetY(hUnit);
		SkillsSetNodeFlags(hSkill, 8);
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.wFlags = MonsterEvalHit(ptGame, hUnit, hTarget, (DWORD)(nLevel * 5 + 15), 0);
		if (tDamage.wFlags & 1)
			tDamage.nPhysicalDamage = (int)((SeedRand(&hUnit->tSeed, 3) + nLevel) << 8);
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
		SkillsSetNodeScratchE(hSkill, hTarget->eType);
		SkillsSetNodeScratchF(hSkill, hTarget->dwId);
	}
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
	CollisnSetPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), 256);
	SUnitSetStateEndLinked(hUnit, TRUE);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	SkillsSetNodeFlags(hSkill, 128);
	return TRUE;
}

BOOL __fastcall SkillsJump(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	void *ptPath;
	SKILL *hSkill;
	DWORD dwSkillFlags;
	DWORD dwId;
	int nPos;
	int nClass;
	int nX;
	int nY;
	int nPathX;

	hSkill = (SKILL *)SkillsFindByKey(hUnit, SKILL_JUMP, -1);
	dwSkillFlags = SkillsGetNodeFlags((void *)hSkill);
#line 484
	D2ASSERT(hSkill);
	EventRemoveByType(ptGame, hUnit, 1);
	if (hUnit->bAnimEvent == 2)
	{
		hUnit->bAnimEvent = 0;
		dwId = SkillsGetNodeScratchF((void *)hSkill);
		hTarget = SUnitFind(ptGame, SkillsGetNodeScratchE((void *)hSkill), dwId);
		if (hTarget)
			SUnitDmgDeliver(ptGame, hUnit, hTarget);
		return TRUE;
	}
	nClass = (int)MonsterUnitGetTypeLocalIndex(hUnit);
	nX = (int)SkillsGetNodeScratchC((void *)hSkill);
	nY = (int)SkillsGetNodeScratchD((void *)hSkill);
	if (dwSkillFlags & 256)
	{
		if ((int)UnitGetX(hUnit) != nX || (int)UnitGetY(hUnit) != nY)
		{
			nPos = 0;
			if (nClass == MONSTER_SANDLEAPER)
				nPos = 8;
			UnitSetAnimSequencePos(hUnit, nPos);
			hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
			return TRUE;
		}
		SUnitSetStateEndLinked(hUnit, FALSE);
		ptPath = hUnit->ptPath;
		CollisnClearPattern(UnitGetPathRoom(hUnit), nX, nY, PathGetCollisionPatternByUnit(hUnit), 256);
		PathSetCollisionMask(ptPath, 256);
		PathSetCollisionTestMask(ptPath, 15361);
		PathSetType(ptPath, 101);
		SkillsSetNodeFlags((void *)hSkill, 0);
		if (nClass != MONSTER_SANDLEAPER)
			return TRUE;
		dwId = SkillsGetNodeScratchF((void *)hSkill);
		hTarget = SUnitFind(ptGame, SkillsGetNodeScratchE((void *)hSkill), dwId);
		if (!hTarget)
			return TRUE;
		SkillsSetNodeFlags((void *)hSkill, 1);
		UnitSetAnimSequencePos(hUnit, 12);
		hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
		StepSnapToSquare(ptPath);
		PathSetDistMax(ptPath, 5);
		PathSetStopDistance(ptPath, 1);
		PathSetTarget(ptPath, 0);
		nPathX = nX * 3 - (int)(UnitGetX(hTarget) << 1);
		nY = nY * 3 - (int)(UnitGetY(hTarget) * 2);
		PathSetTargetCoord(ptPath, nPathX, nY);
		PathSetType(ptPath, 8);
		PathSetSquareCountdown(ptPath, 5);
		PathCompute(ptPath, hUnit, 0);
		return TRUE;
	}
	if (dwSkillFlags & 128)
	{
		SkillsSetNodeFlags((void *)hSkill, 257);
		ptPath = hUnit->ptPath;
		PathSetCollisionTestMask(ptPath, 0);
		PathSetCollisionMask(ptPath, 0);
		PathSetTargetCoord(ptPath, nX, nY);
		PathSetType(ptPath, 9);
		ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
		PathSetVelocity(ptPath, ptMonStats->Run << 8);
		PathCompute(ptPath, hUnit, 0);
		return TRUE;
	}
	SkillsSetNodeFlags((void *)hSkill, 0);
	return TRUE;
}

BOOL __fastcall SkillsSwarmMoveStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	PATH *ptPath;
	SKILL *hSkill;

	if (!SUnitGetTarget(ptGame, hUnit))
		return FALSE;
	ptPath = hUnit->ptPath;
	PathSetDistMax(ptPath, 5);
	PathSetType(ptPath, 2);
	PathCompute(ptPath, hUnit, 0);
	if (!PathGetStepCount(ptPath))
	{
		PathSetType(ptPath, 1);
		PathCompute(ptPath, hUnit, 0);
		if (!PathGetStepCount(ptPath))
			return FALSE;
	}
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	SkillsSetNodeFlags(hSkill, 1);
	return TRUE;
}

BOOL __fastcall SkillsSwarmMove(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (SkillsGetNodeFlags(hSkill) & 2)
	{
		SkillsSetNodeFlags(hSkill, 0);
		UnitSetAnimSequencePos(hUnit, 19);
		return TRUE;
	}
	UnitSetAnimSequencePos(hUnit, 11);
	return TRUE;
}

BOOL __fastcall SkillsNestStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;
	int nClass;
	int nX;
	int nY;
	int nMode;
	GAMEROOM *pRoom;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	MonsterGetSpecialPosition(hUnit, &nClass, &nX, &nY, &nMode, 0, AiGetField3C);
	SkillsSetNodeScratchC(hSkill, nClass);
	SkillsSetNodeScratchD(hSkill, nX);
	SkillsSetNodeScratchE(hSkill, nY);
	SkillsSetNodeScratchF(hSkill, nMode);
	pRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
	CollisnSetPattern(pRoom, nX, nY, 1, 256);
	SUnitSetStateEndLinked(hUnit, TRUE);
	EventRemoveByType(ptGame, hUnit, 1);
	return TRUE;
}

BOOL __fastcall SkillsNest(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	GAMEROOM *hRoom;
	UNIT *hMonster;
	GAMEROOM *ptCollRoom;
	SKILL *hSkill;
	int nClass;
	int nX;
	int nY;
	int nMode;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	EventRemoveByType(ptGame, hUnit, 1);
	nClass = (int)SkillsGetNodeScratchC(hSkill);
	nX = (int)SkillsGetNodeScratchD(hSkill);
	nY = (int)SkillsGetNodeScratchE(hSkill);
	nMode = (int)SkillsGetNodeScratchF(hSkill);
	if (hUnit->dwClassId == MONSTER_NEST528)
		nY += 3;
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
	SUnitSetStateEndLinked(hUnit, FALSE);
	if (hRoom)
	{
		ptCollRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
		CollisnClearPattern(ptCollRoom, nX, nY, 1, 256);
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, (DWORD)nMode, -1, 0);
		if (hMonster)
		{
			hMonster->dwFlags0 |= 67239936;
			if (hUnit->dwClassId == MONSTER_NEST528)
				UnitAddAnimOverlay(hMonster, 221, 0);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsQuickStrikeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MonsterEvalAttack(hUnit, ptGame);
	return TRUE;
}

BOOL __fastcall SkillsQuickStrike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	MonsterModeUseSkill(ptGame, hUnit, 1);
	return TRUE;
}

BOOL __fastcall SkillsVampireFireball(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	hUnit->dwFlags0 |= 64;
	SkillsCreateMissile(ptGame, MISSILE_VAMPIREFIREBALL, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsVampireFirewall(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!(DungeonRoomIsTown((DUNGEONROOM *)DungeonFindRoomGame(hRoom, nX, nY)))) {
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 33;
		tCreate.hSource = hUnit;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = nLevel;
		tCreate.eMissile = MISSILE_VAMPIREFIREWALLMAKER;
		nDX = (int)UnitGetX(hUnit) - nX;
		nDY = (int)UnitGetY(hUnit) - nY;
		tCreate.nDX = nX - nDY;
		tCreate.nDY = nY + nDX;
		MissilesCreate(ptGame, &tCreate);
		tCreate.nDX = nX + nDY;
		tCreate.nDY = nY - nDX;
		MissilesCreate(ptGame, &tCreate);
		tCreate.dwFlags = 1;
		if (hUnit->dwClassId == MONSTER_DARKSTALKER)
			tCreate.eMissile = MISSILE_COUNTESSFIREWALL;
		else
			tCreate.eMissile = MISSILE_VAMPIREFIREWALL;
		tCreate.nDX = 0;
		tCreate.nDY = 0;
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

BOOL __fastcall SkillsVampireMeteor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, (DWORD)nLevel, MISSILE_VAMPIREMETEORCENTER, 0, 0);
	return TRUE;
}

static __inline int GargoyleTrapAbs(int n)
{
	if (n < 0)
		return -n;
	else
		return n;
}

BOOL __fastcall SkillsGargoyleTrap(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	int nTargetX;
	int nTargetY;
	int nUnitX;
	int nUnitY;
	int nDistX;
	int nDistY;
	int nX;
	int nY;
	int i;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		nTargetX = (int)UnitGetX(hTarget);
		nTargetY = (int)UnitGetY(hTarget);
		nUnitX = (int)UnitGetX(hUnit);
		nUnitY = (int)UnitGetY(hUnit);
		nX = nTargetX;
		nY = nTargetY;
		nDistX = GargoyleTrapAbs(nTargetX - nUnitX);
		nDistY = nTargetY - nUnitY;
		if (nDistY < 0)
			nDistY = -nDistY;
		if (nDistX < nDistY)
		{
			nX = nUnitX;
			for (i = 0; i < 4; i++)
			{
				if (nX > nTargetX)
					nX--;
				else if (nX < nTargetX)
					nX++;
			}
		}
		else
		{
			nY = nUnitY;
			for (i = 0; i < 4; i++)
			{
				if (nY > nTargetY)
					nY--;
				else if (nY < nTargetY)
					nY++;
			} }
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.hSource = hUnit;
		tCreate.dwFlags = 3;
		tCreate.nDX = nX - nUnitX;
		tCreate.eMissile = MISSILE_SHAFIRE3;
		tCreate.nDY = nY - nUnitY;
		tCreate.nX = tCreate.nDX / 6 + nUnitX - 1;
		tCreate.nY = tCreate.nDY / 6 + nUnitY - 1;
		tCreate.nLevel = nLevel;
		MissilesCreate(ptGame, &tCreate);
		return TRUE; }
	return TRUE;
}

static int sganTurretOffsets[3] = { 0, 1, 2 };

BOOL __fastcall SkillsDesertTurret(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	int nSpotX;
	int nSpotY;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;
	int i;
	int *pnOffset;

	hUnit->dwFlags0 |= 64;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nSpotX, &nSpotY))
		return FALSE;
	nUnitX = (int)UnitGetX(hUnit);
	nUnitY = (int)UnitGetY(hUnit);
	nDX = nSpotX - nUnitX;
	nDY = nSpotY - nUnitY;
	if (nDX < 0 && nDY < 0)
		nDX = 0;
	else if (nDX == 0 && nDY < 0)
		nDX = -nDY;
	else if (nDX > 0 && nDY < 0)
		nDY = 0;
	else if (nDX > 0 && nDY == 0)
		nDY = nDX;
	else if (nDX > 0 && nDY > 0)
		nDX = 0;
	else if (nDX == 0 && nDY > 0)
		nDX = -nDY;
	else if (nDX < 0 && nDY > 0)
		nDY = 0;
	else if (nDX < 0 && nDY == 0)
		nDY = nDX;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 3;
	for (pnOffset = sganTurretOffsets; (int)pnOffset < (int)&sganTurretOffsets[3]; pnOffset++)
	{
		if (nDY)
			nDX += *pnOffset;
		else
		{
			nDY = *pnOffset;
			nDX += nDY;
		}
		tCreate.hSource = hUnit;
		tCreate.nDX = nDX;
		tCreate.nDY = nDY;
		tCreate.nLevel = nLevel;
		tCreate.eMissile = MISSILE_DESERTFIREBALL;
		tCreate.nX = nDX / 8 + nUnitX;
		tCreate.nY = nDX / 8 + nUnitY;
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

BOOL __fastcall SkillsArcaneTower(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;
	int nTargetX;
	int nTargetY;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	hUnit->dwFlags0 |= 64;
	if (!hTarget)
		return FALSE;
	nTargetX = (int)UnitGetX(hTarget);
	nTargetY = (int)UnitGetY(hTarget);
	nUnitX = (int)UnitGetX(hUnit);
	nUnitY = (int)UnitGetY(hUnit);
	nDX = nTargetX - nUnitX;
	nDY = nTargetY - nUnitY;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nDX = nDX;
	tCreate.nDY = nDY;
	tCreate.nLevel = nLevel;
	tCreate.dwFlags = 3;
	tCreate.hSource = hUnit;
	tCreate.nX = nUnitX - nDX / 8;
	tCreate.nY = nUnitY - nDY / 8;
	tCreate.eMissile = 643;
	MissilesCreate(ptGame, &tCreate);
	return TRUE;
}

BOOL __fastcall SkillsSpiderLayStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsSetSkillState(hUnit, hUnit, SKILL_SPIDERLAY, nLevel, (DWORD)-1, 22, 0);
	return TRUE;
}

UNIT * __fastcall SkillsSpiderLayWalk(GAME *ptGame, UNIT *hUnit)
{
	BYTE abSteps[8];
	MISSILECREATE tCreate;
	void *ptPath;
	int nOffsetX;
	int nOffsetY;
	int nLevel;
	int nX;
	int nY;
	int i;
	BYTE bStep;
	UNIT *hMissile;
	void *ptRoom;

	hMissile = NULL;
	ptPath = hUnit->ptPath;
	if (ptPath && StepTestSquareCrossed(ptPath))
	{
		abSteps[0] = 10;
		abSteps[1] = 8;
		abSteps[2] = 22;
		abSteps[3] = 20;
		abSteps[4] = 18;
		abSteps[5] = 16;
		abSteps[6] = 14;
		abSteps[7] = 12;
		bStep = abSteps[MonsterRegionLookupTableB(PathGetTargetFacing(ptPath))];
		MonsterRegionGetOffsetPair(bStep, &nOffsetX, &nOffsetY);
		nLevel = (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_SPIDERLAY, -1), 1);
		nX = (int)UnitGetX(hUnit);
		nY = (int)UnitGetY(hUnit);
		nX += nOffsetX;
		nY += nOffsetY;
		ptRoom = (void *)UnitGetPathRoom(hUnit);
		DungeonFindRoomGame(ptRoom, nX, nY);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 33;
		tCreate.hSource = hUnit;
		tCreate.nDX = nX + nOffsetX * 2;
		tCreate.nDY = nY + nOffsetY * 2;
		tCreate.nLevel = nLevel;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nVelocity = 3;
		tCreate.eMissile = MISSILE_SPIDERGOOLAY;
		hMissile = MissilesCreate(ptGame, &tCreate);
	}
	return hMissile;
}

BOOL __fastcall SkillsFetishAura(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNITFINDDATA *ptFind;
	SKILLSTXT *ptSkillsTxt;
	UNIT *hOther;
	int nX;
	int nY;
	int i;
	int nRadius;

	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(SKILL_FETISHAURA);
	nRadius = ptSkillsTxt->Param[3] + nLevel * 2;
	ptFind = SkillsFindUnits(ptGame, hUnit, nRadius, nX, nY);
	for (i = 0; i < ptFind->nNumUnits; i++)
	{
		hOther = ptFind->phUnitsArray[i];
		if (SUnitIsHostile(ptGame, hUnit, hOther))
			continue;
		if (hOther->dwClassId > MONSTER_STYGIANDOLL_400)
			continue;
		if (hOther->dwClassId < MONSTER_RATMAN_396 && (hOther->dwClassId < MONSTER_RATMAN || hOther->dwClassId > MONSTER_STYGIANDOLL))
			continue;
		if (SkillsMonstValidTarget(ptGame, hUnit, hOther))
			SkillsSetSkillState(hUnit, hOther, SKILL_FETISHAURA, nLevel, 68, 25, 0);
	}
	SkillsFreeUnits(ptGame, ptFind);
	return TRUE;
}

BOOL __fastcall SkillsZakarumHealStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	int nMaxLife;
	int nBase;
	int nRange;
	int nHeal;
	int nLife;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hUnit->dwFlags0 |= 64;
	nMaxLife = StatsUnitCalcMaxHp(hTarget);
	nBase = nLevel * 5;
	nRange = nBase + 15;
	if (nRange >= 100)
		nRange = 100;
	nHeal = nRange - nBase;
	if (nHeal)
		nHeal = (int)SeedRand(&hUnit->tSeed, nHeal);
	else
		nHeal = 0;
	nHeal = (nHeal + nBase) * nMaxLife / 100;
	nLife = StatsUnitGetValue(hTarget, 6);
	if (nLife + nHeal > nMaxLife)
		nHeal = nMaxLife - nLife;
	StatsUnitAddValue(hTarget, 6, nHeal);
	return TRUE;
}

BOOL __fastcall SkillsSubmergeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	hUnit->dwFlags0 &= ~14;
	return TRUE;
}

BOOL __fastcall SkillsSubmerge(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DWORD dwFrame;
	DWORD dwCount;

	UnitGetAnimFrameAndCount(hUnit, &dwFrame, &dwCount);
	if ((int)dwFrame <= 0)
		hUnit->nSeqRate = 0;
	hUnit->bAnimEvent = 0;
	return TRUE;
}

BOOL __fastcall SkillsEmergeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	hUnit->dwFlags0 |= 14;
	return TRUE;
}

void __fastcall SkillsMonstRevive(GAME *ptGame, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	int nLife;
	DWORD *padwRegions;

#line 1186
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nLife = StatsUnitGetBaseValue(hUnit, 7);
	StatsUnitSetValue(hUnit, 6, nLife);
	hUnit->dwFlags0 |= 14;
	hUnit->dwFlags0 |= 131072;
	hUnit->dwFlags0 |= 67108864;
	MonsterRestartAi(ptGame, hUnit);
	padwRegions = (DWORD *)&ptGame->pMonRegions;
	MonsterRegionRemoveAligned(padwRegions, hUnit);
	QuestsAttachLevelQuest(ptGame, hUnit, hRoom, FALSE);
	CollisnSetPattern(hRoom, UnitGetX(hUnit), UnitGetY(hUnit), 1, 256);
	PathSetCollisionPatternByUnit(hUnit, 1);
	PathSetCollisionMask(hUnit->ptPath, 256);
}

BOOL __fastcall SkillsResurrectStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MONMODECHANGE tReq;
	GAMEROOM *hRoom;
	UNIT *hTarget;
	int eMode;
	int nX;
	int nY;
	DWORD nPattern;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	nX = (int)UnitGetX(hTarget);
	nY = (int)UnitGetY(hTarget);
	hUnit->dwFlags0 |= 64;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hTarget);
	nPattern = PathGetCollisionPatternByUnit(hTarget);
	if (CollisnTestPatternAny(hRoom, nX, nY, nPattern, 15361))
		return FALSE;
	UnitSetTarget(hUnit, hTarget);
	PathSetTarget(hUnit->ptPath, hTarget);
	SkillsMonstRevive(ptGame, hTarget);
	eMode = MonsterGetSpawnMode(hTarget, SKILL_RESURRECT, 0);
	MonsterModeInit(hTarget, eMode, &tReq);
	MonsterGetSpawnMode(hTarget, SKILL_RESURRECT, 0);
	MonsterModeSet(ptGame, &tReq, eMode != 14);
	UnitAddAnimOverlay(hTarget, 27, 0);
	return TRUE;
}

BOOL __fastcall SkillsBestowStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	int nMaxLife;
	int nLife;
	int nBase;
	int nRange;
	int nHeal;

	DataTblsGetSkill(SKILL_BESTOW);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hUnit->dwFlags0 |= 64;
	nMaxLife = StatsUnitCalcMaxHp(hTarget) >> 8;
	nLife = StatsUnitGetValue(hTarget, 6) >> 8;
	nBase = nLevel * 5;
	nRange = nBase + 15;
	if (nRange > 100)
		nRange = 100;
	nHeal = nRange - nBase;
	if (nHeal)
		nHeal = (int)SeedRand(&hUnit->tSeed, nHeal);
	else
		nHeal = 0;
	nHeal = (nHeal + nBase) * nMaxLife / 100;
	if (nHeal + nLife > nMaxLife)
		nHeal = nMaxLife - nLife;
	StatsUnitAddValue(hTarget, 6, nHeal << 8);
	UnitAddAnimOverlay(hTarget, 27, 0);
	return TRUE;
}

BOOL __fastcall SkillsPrimeBolt(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	int nMissile;
	int nCount;
	int i;
	int j;

	nCount = nLevel + 2;
	hUnit->dwFlags0 |= 64;
	nMissile = MISSILE_CHARGEDSTRIKEBOLT;
	if (hUnit->eType == UNIT_MONSTER && MonsterUnitGetTypeLocalIndex(hUnit) == MONSTER_492)
		nMissile = 450;
	for (i = 0; i < nCount; i++)
	{
		memset(&tCreateMissile, 0, sizeof(tCreateMissile));
		tCreateMissile.dwFlags = 33;
		tCreateMissile.hSource = hUnit;
		tCreateMissile.nX = (int)UnitGetX(hUnit);
		tCreateMissile.nY = (int)UnitGetY(hUnit);
		tCreateMissile.nLevel = nLevel;
		tCreateMissile.eMissile = nMissile;
		tCreateMissile.pfnModify = SkillsChargedBoltModify;
		tCreateMissile.dwModifyArg = (DWORD)i;
		if (SkillsGetTargetSpot(ptGame, hUnit, &tCreateMissile.nDX, &tCreateMissile.nDY))
		{
#line 1333
			D2ASSERT(tCreateMissile.nDX && tCreateMissile.nDY);
			MissilesCreate(ptGame, &tCreateMissile);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsPrimeLightning(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	hUnit->dwFlags0 |= 64;
	SkillsCreateMissile(ptGame, MISSILE_MONSTERLIGHT, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsPrimeBlaze(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsSetSkillState(hUnit, hUnit, SKILL_BLAZE, nLevel, (DWORD)-1, 13, 0);
	return TRUE;
}

BOOL __fastcall SkillsMonTeleport(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	GAMEROOM *hRoom;
	UNIT *hOwner;
	GAMEROOM *hPathRoom;
	int nX;
	int nY;

	nX = (int)PathGetTargetX(hUnit->ptPath);
	nY = (int)PathGetTargetY(hUnit->ptPath);
	hPathRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	hRoom = (GAMEROOM *)DungeonFindRoomGame(hPathRoom, nX, nY);
	if (!hRoom)
	{
		hOwner = AiGetOwner(hUnit);
		if (hOwner)
			hRoom = (GAMEROOM *)UnitGetPathRoom(hOwner);
	}
	if (!SUnitMoveToRoom(ptGame, hUnit, hRoom, nX, nY, FALSE, FALSE))
		return FALSE;
	UnitRoomAddToChangedList(hUnit);
	hUnit->dwFlags |= 65536;
	return TRUE;
}

BOOL __fastcall SkillsPrimeSpike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	hUnit->dwFlags0 |= 64;
	SkillsCreateMissile(ptGame, MISSILE_MONGLACIALSPIKE, hUnit, nLevel, 0, 0, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsPrimeIceNova(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nMissile;

	if (hUnit->dwClassId == MONSTER_DIABLO)
		nMissile = MISSILE_DIABFIRE;
	else
		nMissile = MISSILE_FROSTNOVA;
	hUnit->dwFlags0 |= 64;
	SkillsNova(ptGame, hUnit, hUnit, nMissile, nLevel, MissileTblsGetVel(nMissile));
	return TRUE;
}

BOOL __fastcall SkillsPrimePoisonball(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;
	int nOffsetX;
	int nOffsetY;
	int i;

	hUnit->dwFlags0 |= 64;
	SkillsCreateMissile(ptGame, MISSILE_POISONBALL, hUnit, nLevel, 0, 0, 0, 0, 0);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nOffsetY = 5;
	nOffsetX = 5;
	for (i = 3; i; i--)
	{
		if (SeedNext(&hUnit->tSeed) & 1)
			nOffsetX = -nOffsetX;
		if (SeedNext(&hUnit->tSeed) & 1)
			nOffsetY = -nOffsetY;
		SkillsCreateMissile(ptGame, MISSILE_POISONBALL, hUnit, nLevel, 0, 0, nX + nOffsetX, nY + nOffsetY, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsPrimePoisonNova(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	MISSILESTXT *ptMissile;
	int i;

	hUnit->dwFlags0 |= 64;
	ptMissile = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_PRIMEPOISONCLOUD);
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 31;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.hSpawnLocation = hUnit;
	tCreateMissile.eMissile = MISSILE_PRIMEPOISONCLOUD;
	tCreateMissile.nX = (int)UnitGetX(hUnit);
	tCreateMissile.nY = (int)UnitGetY(hUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.nSubLoops = nLevel - 1;
	tCreateMissile.nVelocity = ptMissile->Param1 << 6;
	{
	int anRingX[16] = { 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 };
	int anRingY[16] = { 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 };
	for (i = 0; i < 16; i += 2)
	{
		tCreateMissile.nDX = anRingX[i];
		tCreateMissile.nDY = anRingY[i];
		MissilesCreate(ptGame, &tCreateMissile);
	}
	tCreateMissile.nVelocity = ptMissile->Param2 << 6;
	for (i = 1; i < 16; i += 2)
	{
		tCreateMissile.nDX = anRingX[i];
		tCreateMissile.nDY = anRingY[i];
		MissilesCreate(ptGame, &tCreateMissile);
	}
	}
	return TRUE;
}

static __inline int SkillsMonstInfernoDelay(int nBaseClass)
{
	switch (nBaseClass)
	{
	case MONSTER_DIABLO:
		return 6;
	case MONSTER_IRON_WOLF:
		return 7;
	case MONSTER_RATMANSHAMAN:
	case MONSTER_INFERNOSENTRY:
		return 14;
	default:
		return 1;
	}
}

BOOL __fastcall SkillsFetishInfernoStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nDelay;
	SKILL *hSkill;

	nDelay = 15;
	if (hUnit->dwClassId == MONSTER_DIABLO)
		nDelay = 40;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	SkillsSetNodeScratchC(hSkill, ptGame->nFrame + nDelay);
	if (!StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, 1);
	return TRUE;
}

BOOL __fastcall SkillsFetishInferno(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	MISSILESTXT *ptMissile;
	MISSILESTXT *ptMissileB;
	UNIT *hMissile;
	UNIT *hOwner;
	int nBaseClass;
	int nMissile;
	int nRange;
	int nDelay;

	nBaseClass = (int)MonsterUnitGetTypeLocalIndex(hUnit);
	if (nBaseClass != MONSTER_DIABLO)
	{
		if (nBaseClass == MONSTER_INFERNOSENTRY)
			nMissile = 523;
		else
			nMissile = MISSILE_FETISHINFERNO1;
	}
	else
		nMissile = MISSILE_DIABLIGHT;
	ptMissile = (MISSILESTXT *)MissileTblsGetMissile(nMissile);
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 37;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.nX = (int)UnitGetX(hUnit);
	tCreateMissile.nY = (int)UnitGetY(hUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.eMissile = nMissile;
	tCreateMissile.nVelocity = ptMissile->Vel;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreateMissile.nDX, &tCreateMissile.nDY))
	{
		nDelay = SkillsMonstInfernoDelay(nBaseClass);
		EventRemoveByType(ptGame, hUnit, 0);
		EventAdd(ptGame, hUnit, 1, ptGame->nFrame + nDelay);
		return FALSE;
	}
	hMissile = MissilesCreate(ptGame, &tCreateMissile);
	if (!hMissile)
	{
		nDelay = SkillsMonstInfernoDelay(nBaseClass);
		EventRemoveByType(ptGame, hUnit, 0);
		EventAdd(ptGame, hUnit, 1, ptGame->nFrame + nDelay);
		return FALSE;
	}
	hOwner = SUnitGetOwner(SUnitGetGame(hMissile), hMissile);
	ptMissileB = (MISSILESTXT *)MissileTblsGetMissile(hMissile->dwClassId);
	nRange = ptMissileB->Param2 + nLevel - 1;
	switch (hOwner->dwClassId)
	{
	case MONSTER_INFERNOSENTRY:
		nRange = SkillsCalcParamOneByLevel(SKILL_311, nLevel) >> 1;
		break;
	case MONSTER_IRON_WOLF:
		nRange += 3;
		break;
	}
	PathSetDistMax(hMissile->ptPath, nRange);
	UnitSetMissileAnimRate(hMissile, ((int)ptMissileB->AnimLen << 8) / nRange);
	MissileSetRange(hMissile, nRange);
	MissileSetRangeLeft(hMissile, nRange);
	if (nBaseClass != MONSTER_INFERNOSENTRY)
		hUnit->nAnimPos = 2816;
	else
	{
		UnitSetAnimSequencePos(hUnit, 8);
		hUnit->nAnimLength = 1280;
	}
	if (ptGame->nFrame < (int)SkillsGetNodeScratchC((SKILL *)UnitGetSkillThirdCached(hUnit)) && StatsGetState(hUnit, 12))
	{
		EventRemoveByType(ptGame, hUnit, 1);
		EventAdd(ptGame, hUnit, 0, ptGame->nFrame + 2);
	}
	else
	{
		nDelay = SkillsMonstInfernoDelay(nBaseClass);
		EventRemoveByType(ptGame, hUnit, 0);
		nDelay += ptGame->nFrame;
		EventAdd(ptGame, hUnit, 1, nDelay);
	}
	return TRUE;
}

BOOL __fastcall SkillsDiabCold(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	int nMin;
	int nRange;
	int i;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return TRUE;
	ptSkill = (SKILLSTXT *)DataTblsGetSkill(SKILL_DIABCOLD);
	memset(&tDamage, 0, sizeof(tDamage));
	nMin = SkillsCalcEMinByLevel(SKILL_DIABCOLD, nLevel);
	nRange = SkillsCalcEMaxByLevel(SKILL_DIABCOLD, nLevel) - nMin;
	tDamage.nColdDamage = (nRange ? (int)SeedRand(&hUnit->tSeed, nRange) : 0) + nMin;
	tDamage.nColdDamage <<= ptSkill->HitShift;
	tDamage.nMagicDamage = tDamage.nColdDamage * 2;
	tDamage.nFreezeLength = ptSkill->Param[1] * (ptGame->bDifficultyLevel + ptGame->fExpansion + 1);
	tDamage.wFlags |= 1;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	if (!StatsUnitGetValue(hTarget, 6))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsFingerMageSpider(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	UNIT *hTarget;
	int nX;
	int nY;
	int i;

	hUnit->dwFlags0 |= 64;
	MissileTblsGetMissile(MISSILE_FINGERMAGESPIDER);
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 3;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.hSpawnLocation = hUnit;
	tCreateMissile.eMissile = MISSILE_FINGERMAGESPIDER;
	tCreateMissile.nX = (int)UnitGetX(hUnit);
	tCreateMissile.nY = (int)UnitGetY(hUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.nSubLoops = nLevel - 1;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		PathTurnToSquare(hUnit->ptPath, (int)UnitGetX(hTarget), (int)UnitGetY(hTarget), 0);
		tCreateMissile.nDX = (int)UnitGetX(hTarget) - (int)UnitGetX(hUnit);
		tCreateMissile.nDY = (int)UnitGetY(hTarget) - (int)UnitGetY(hUnit);
	}
	else
	{
		nX = (int)UnitGetX(hUnit);
		tCreateMissile.nDX = (int)PathGetTargetX(hUnit->ptPath) - nX;
		nY = (int)UnitGetY(hUnit);
		tCreateMissile.nDY = (int)PathGetTargetY(hUnit->ptPath) - nY;
	}
	MissilesCreate(ptGame, &tCreateMissile);
	return TRUE;
}

BOOL __fastcall SkillsRegurgitatorEat(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || hTarget->eType != UNIT_MONSTER || hTarget->dwMode != 12)
		return FALSE;
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hTarget), 1, hTarget->dwId);
	SUnitFree(ptGame, hTarget);
	return TRUE;
}

BOOL __fastcall SkillsDiabWall(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.nX = (int)UnitGetX(hUnit);
	tCreateMissile.nY = (int)UnitGetY(hUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.eMissile = MISSILE_DIABWALLMAKER;
	tCreateMissile.pfnModify = SkillsDiabWallModify;
	if (SkillsGetTargetSpot(ptGame, hUnit, &tCreateMissile.nDX, &tCreateMissile.nDY))
	{
		for (i = 0; i < nLevel; i++)
		{
			tCreateMissile.dwModifyArg = (DWORD)i;
			MissilesCreate(ptGame, &tCreateMissile);
		}
	}
	return TRUE;
}


void __fastcall SkillsDiabWallModify(UNIT *hMissile, DWORD dwIndex)
{
	PATH *ptPath;
	int nRange;

	if (!hMissile)
		return;
	nRange = (int)MissileGetRange(hMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		MissileSetRange(hMissile, nRange);
		MissileSetRangeLeft(hMissile, nRange);
	}
	ptPath = hMissile->ptPath;
	SeedSet(&hMissile->tSeed, PathGetTargetX(ptPath) + dwIndex);
	if (SeedRand(&hMissile->tSeed, 100) < 20)
		return;
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, hMissile, 0);
}

BOOL __fastcall SkillsDiabRunStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *hSkill;
	int nY;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	SkillsSetNodeFlags(hSkill, 0);
	SkillsSetNodeScratchC(hSkill, hTarget->dwId);
	SkillsSetNodeScratchD(hSkill, hTarget->eType);
	PathSetTarget(hUnit->ptPath, 0);
	nY = (int)UnitGetY(hTarget);
	PathSetTargetCoord(hUnit->ptPath, UnitGetX(hTarget), nY);
	return TRUE;
}

BOOL __fastcall SkillsDiabRun(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *hSkill;
	PATH *ptPath;
	int nFrame;
	int nCount;
	int nMin;
	int nRange;
	int nDamage;
	DWORD dwId;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (SkillsGetNodeFlags(hSkill) & 2)
	{
		SkillsSetNodeFlags(hSkill, 0);
		hUnit->nAnimLength = 2048;
		UnitSetAnimSequencePos(hUnit, 14);
		return TRUE;
	}
	UnitGetAnimFrameAndCount(hUnit, (DWORD *)&nFrame, (DWORD *)&nCount);
	if (nFrame == 5)
	{
		ptPath = hUnit->ptPath;
		PathSetVelocity(ptPath, (int)((DWORD)StatsUnitGetValue(hUnit, 67) * 5 << 10) / 100);
		PathSetType(ptPath, 1);
		PathCompute(ptPath, hUnit, 0);
		SkillsSetNodeFlags(hSkill, 1);
		return TRUE;
	}
	if (nFrame == 13)
	{
		hUnit->nAnimLength = 4096;
		UnitSetAnimSequencePos(hUnit, 6);
		return TRUE;
	}
	if (hUnit->bAnimEvent != 1)
		return TRUE;
	dwId = SkillsGetNodeScratchC(hSkill);
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchD(hSkill), dwId);
	if (!hTarget || !UnitTestPositionClear(hUnit, hTarget, 0))
		return TRUE;
	hUnit->bAnimEvent = 0;
	memset(&tDamage, 0, sizeof(tDamage));
	nMin = SkillsCalcValueA(SKILL_DIABRUN, hUnit, nLevel);
	nRange = SkillsCalcValueB(SKILL_DIABRUN, hUnit, nLevel) - nMin;
	if (nRange)
		nDamage = (int)SeedRand(&hUnit->tSeed, nRange);
	else
		nDamage = 0;
	tDamage.nPhysicalDamage = (nDamage + nMin) << 8;
	tDamage.wFlags = 5;
	tDamage.dwFlags0 = 32;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	if (!StatsUnitGetValue(hTarget, 6))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsDiabPrisonStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	PATH *ptPath;
	int eType;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
	{
		ptPath = hUnit->ptPath;
		if (!ptPath)
			return FALSE;
		eType = (int)PathGetTargetY(ptPath);
		if (eType == 2)
			hTarget = SUnitFind(ptGame, eType, PathGetTargetX(ptPath));
		if (!hTarget)
			return FALSE;
	}
	MonsterSpawnFormationAt(ptGame, (GAMEROOM *)UnitGetPathRoom(hTarget), 0, 0, hTarget, MONSTER_PRISONFL, 0);
	return TRUE;
}

BOOL __fastcall SkillsMonBlizzard(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, (DWORD)nLevel, MISSILE_MONBLIZCENTER, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsMosquitoStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	D2SEED tSeed;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	SKILL *hSkill;
	int nRange;
	int nCount;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	SeedInit(&tSeed);
	SeedSet(&tSeed, 1397049683);
	tSeed.dwHigh = hUnit->dwId;
	nRange = (int)ptMonStats->AIParam[1] - (int)ptMonStats->AIParam[0];
	nCount = (nRange ? (int)SeedRand(&tSeed, nRange) : 0) + ptMonStats->AIParam[0];
	if (nCount < 1)
		nCount = 1;
	SkillsSetNodeScratchC(hSkill, nCount);
	SkillsSetNodeScratchD(hSkill, hTarget->dwId);
	SkillsSetNodeScratchE(hSkill, hTarget->eType);
	return TRUE;
}

BOOL __fastcall SkillsMosquito(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	D2SEED *ptSeed;
	UNIT *hTarget;
	SKILL *hSkill;
	int nCount;
	int nMin;
	int nMax;
	int nLength;
	int nLife;
	int nMaxLife;
	int nDamage;
	DWORD dwId;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	nCount = (int)SkillsGetNodeScratchC(hSkill);
	dwId = SkillsGetNodeScratchD(hSkill);
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchE(hSkill), dwId);
	if (!hTarget || !UnitTestPositionClear(hUnit, hTarget, 0))
		return TRUE;
	memset(&tDamage, 0, sizeof(tDamage));
	ptSeed = &hUnit->tSeed;
	nMin = SkillsCalcValueA(SKILL_MOSQUITO, hUnit, nLevel);
	nMax = SkillsCalcValueB(SKILL_MOSQUITO, hUnit, nLevel);
	SkillsCalcEMinByLevel(SKILL_MOSQUITO, nLevel);
	SkillsCalcEMaxByLevel(SKILL_MOSQUITO, nLevel);
	nLength = SkillsCalcELenByLevel(SKILL_MOSQUITO, nLevel);
	if (nMax - nMin)
		nDamage = (int)SeedRand(ptSeed, nMax - nMin);
	else
		nDamage = 0;
	tDamage.nPhysicalDamage = (nDamage + nMin) << 8;
	if (nMax - nMin)
		nDamage = (int)SeedRand(ptSeed, nMax - nMin);
	else
		nDamage = 0;
	tDamage.nPoisonDamage = (nDamage + nMin) << 1;
	tDamage.nPoisonLength = nLength;
	if (nMax - nMin)
		nDamage = (int)SeedRand(ptSeed, nMax - nMin);
	else
		nDamage = 0;
	tDamage.nManaDrain = (nDamage + nMin) << 8;
	if (nMax - nMin)
		nDamage = (int)SeedRand(ptSeed, nMax - nMin);
	else
		nDamage = 0;
	tDamage.nStaminaDrain = (nDamage + nMin) << 8;
	tDamage.wFlags = 1;
	nLife = StatsUnitGetValue(hUnit, 6);
	nMaxLife = StatsUnitCalcMaxHp(hUnit);
	nLife += tDamage.nPhysicalDamage >> 8;
	if (nLife > nMaxLife)
		nLife = nMaxLife;
	StatsUnitSetValue(hUnit, 6, nLife);
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	if (!StatsUnitGetValue(hTarget, 6))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	nCount--;
	if (nCount)
	{
		UnitSetAnimSequencePos(hUnit, 12);
		hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
		SkillsSetNodeScratchC(hSkill, nCount);
	}
	return TRUE;
}

BOOL __fastcall SkillsMonFrozenArmor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	STATLIST *hList;
	int i;

	hList = (STATLIST *)StatsFindListByState(hUnit, 10);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = SKILL_MONFROZENARMOR;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamThreeByLevel(SKILL_MONFROZENARMOR, nLevel);
	tState.dwStatId = 171;
	tState.nStatValue = SkillsCalcParamOneByLevel(SKILL_MONFROZENARMOR, nLevel);
	tState.dwState = 10;
	return (BOOL)(DWORD)SkillsSetState(&tState);
}

BOOL __fastcall SkillsMonBoneArmor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	STATLIST *hList;
	int nArmor;

	nArmor = SkillsCalcParamOneByLevel(SKILL_MONBONEARMOR, nLevel);
	nArmor <<= 8;
	hUnit->dwFlags0 |= 64;
	UnitRoomAddToChangedList(hUnit);
	hList = (STATLIST *)StatsFindListByState(hUnit, 14);
	if (!hList)
	{
		StatsUnitSetActiveStateBit(hUnit, 14, 1);
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hUnit->eType, hUnit->dwId);
		StatsSetListState(hList, 14);
		StatsListSetValueB(hList, 132, nArmor);
		StatsListSetValueB(hList, 133, nArmor);
		StatsUnitLinkList(hUnit, hList);
		return TRUE;
	}
	StatsUnitSetActiveStateValue(hUnit, 14, 1);
	StatsListSetValueB(hList, 132, nArmor);
	StatsListSetValueB(hList, 133, nArmor);
	return TRUE;
}


BOOL __fastcall SkillsMonBoneSpirit(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	UNIT *hTarget;
	UNIT *hMissile;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;
	int *pnOffset;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 32;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.hSpawnLocation = hUnit;
	tCreateMissile.hTarget = hTarget;
	tCreateMissile.nDX = nX;
	tCreateMissile.nDY = nY;
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.eMissile = MISSILE_MONBONESPIRIT;
	if (!hTarget)
		tCreateMissile.dwFlags = 1056;
	hMissile = MissilesCreate(ptGame, &tCreateMissile);
	if (hMissile)
	{
		if (hTarget)
			MissileSetScratchFirst(hMissile, 1);
		else
		{
			MissileSetScratchFirst(hMissile, 2);
			nDX = nX - (int)UnitGetX(hUnit);
			nDY = nY - (int)UnitGetY(hUnit);
			MissileSetScratchSecond(hMissile, ((DWORD)(int)(short)nDY << 16) + (DWORD)(int)(short)nDX);
		}
	}
	return TRUE;
}

void __fastcall SkillsMonstAmplifyDamage(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTATE tState;
	int i;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = SKILL_NECROMANCER_START;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamThreeByLevel(SKILL_NECROMANCER_START, nLevel);
	tState.dwStatId = 36;
	tState.nStatValue = -(int)SkillsGetTypeParamFive(SKILL_NECROMANCER_START);
	tState.dwState = 9;
	tState.pfnRemove = 0;
	SkillsSetState(&tState);
}

void __fastcall SkillsMonstWeaken(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTATE tState;
	int i;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = SKILL_WEAKEN;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamThreeByLevel(SKILL_WEAKEN, nLevel);
	tState.dwStatId = 25;
	tState.nStatValue = -(int)SkillsGetTypeParamFive(SKILL_WEAKEN);
	tState.dwState = 19;
	tState.pfnRemove = 0;
	SkillsSetState(&tState);
}

void __fastcall SkillsMonstDecrepify(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	STATLIST *hList;
	DWORD dwValue;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	hList = (STATLIST *)SkillsSetCurseState(hUnit, hTarget, SKILL_DECREPIFY, nLevel, 170, nLevel, 60);
	if (!hList)
		return;
	dwValue = SkillsGetTypeParamFive(SKILL_DECREPIFY);
	StatsListSetValueB(hList, 67, dwValue);
	StatsListSetValueB(hList, 36, dwValue);
	StatsListSetValueB(hList, 25, dwValue);
}

void __fastcall SkillsMonstLowerResist(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	STATLIST *hList;
	int nResist;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	nResist = -SkillsCalcCurveParamFive(nLevel, SKILL_LOWER_RESIST);
	hList = (STATLIST *)SkillsSetCurseState(hUnit, hTarget, SKILL_LOWER_RESIST, nLevel, 39, nResist, 61);
	if (!hList)
		return;
	StatsListSetValueA(hList, 41, nResist);
	StatsListSetValueA(hList, 43, nResist);
	StatsListSetValueA(hList, 45, nResist);
}

struct MONSTERCURSE
{
 	int			nSkill;
 	int			nRange;
 	PFNSKILLMONSTCURSE	pfnCurse;
};
typedef struct MONSTERCURSE MONSTERCURSE;

static MONSTERCURSE sgatMonsterCurses[NUM_MONSTER_CURSES] =
{
	{ SKILL_NECROMANCER_START, 3, SkillsMonstAmplifyDamage },
	{ SKILL_WEAKEN, 3, SkillsMonstWeaken },
	{ SKILL_IRON_MAIDEN, 3, SkillsMonstIronMaiden },
	{ SKILL_LIFE_TAP, 3, SkillsMonstLifeTap },
	{ SKILL_DECREPIFY, 3, SkillsMonstDecrepify },
	{ SKILL_LOWER_RESIST, 3, SkillsMonstLowerResist },
	{ 309, 3, SkillsDefenseCurse },
	{ 310, 3, SkillsLifeForManaCurse },
};

BOOL __fastcall SkillsMonCurseCast(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nCurseLevel;
	int nCurse;

	nCurse = (int)((DWORD)nLevel >> 16);
	nCurseLevel = nLevel & 65535;
	if (!ptGame || !hUnit)
		return FALSE;
	if (nCurseLevel <= 0)
		nCurseLevel = 1;
	if (nCurse > 8)
		return FALSE;
	SkillsCurseArea(ptGame, sgatMonsterCurses[nCurse].nRange, hUnit, nCurseLevel, SkillsCalcParamOneByLevel(sgatMonsterCurses[nCurse].nSkill, nCurseLevel), sgatMonsterCurses[nCurse].pfnCurse);
	return TRUE;
}


BOOL __fastcall SkillsHellMeteorStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, (DWORD)nLevel, MISSILE_HELLMETEORDOWN, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsMonFrenzyStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *hSkill;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_MONFRENZY, nLevel));
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	if (hSkill)
	{
		if (tDamage.wFlags & 1)
		{
			SkillsSetNodeScratchC(hSkill, 1);
			return TRUE;
		}
		SkillsSetNodeScratchC(hSkill, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsMonFrenzy(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *hSkill;
	STATLIST *hList;
	BOOL fHit;
	int nLength;
	int nEndFrame;
	int nCount;
	int nValue;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	nLength = SkillsCalcParamOneByLevel(SKILL_MONFRENZY, nLevel);
	if (!hTarget)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	hUnit->dwFlags0 |= 64;
	fHit = hSkill && !SkillsGetNodeScratchC(hSkill);
	if (MonsterUnitGetTypeLocalIndex(hUnit) == MONSTER_506)
		SkillsMonFrenzyStart(ptGame, hUnit, nLevel);
	if (!fHit)
		return FALSE;
	hList = (STATLIST *)StatsFindListByState(hUnit, 103);
	nEndFrame = ptGame->nFrame + nLength;
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEndFrame, hUnit->eType, hUnit->dwId);
		if (!hList)
			return FALSE;
		StatsSetListState(hList, 103);
		StatsSetListRemoveCallback(hList, SkillsMonFrenzyStateEnd);
		StatsListSetValueB(hList, 169, 0);
		StatsUnitLinkList(hUnit, hList);
		StatsUnitSetActiveStateBit(hUnit, 103, 1);
	}
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hUnit, 12, nEndFrame);
	StatsUnitSetActiveStateValue(hUnit, 103, 1);
	nCount = (int)StatsListGetValueA(hList, 169) + 1;
	StatsListSetValueB(hList, 169, nCount);
	nValue = SkillsCalcCurveParamThree(nCount, SKILL_MONFRENZY);
	StatsListSetValueB(hList, 67, nValue);
	StatsListSetValueB(hList, 68, nValue);
	StatsListSetValueB(hList, 69, nValue);
	UnitUpdateAnimRate(hUnit);
	return TRUE;
}

void __fastcall SkillsMonFrenzyStateEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	UnitUpdateAnimRate(hUnit);
}

struct MONSTERSKILLCHART
{
 	PFNSKILLFN	pfnStart;
 	PFNSKILLFN	pfnUse;
};
typedef struct MONSTERSKILLCHART MONSTERSKILLCHART;

#define Objects31480	((PFNSKILLFN)MissModeHitNone)   /* FIT: names MissModeHitNone, the right function is SkillsMagottUpUse */

static MONSTERSKILLCHART sgptSkillChart[NUM_MONSTER_SKILLS] =
{
	{ SkillsFireHitStart, SkillsFireHit },
	{ NULL, SkillsUnHolyBolt },
	{ NULL, NULL },
	{ SkillsMaggotEggStart, SkillsMaggotEgg },
	{ NULL, SkillsShamanFire },
	{ SkillsMagottUpStart, Objects31480 },
	{ SkillsMagottDownStart, SkillsMagottDown },
	{ NULL, SkillsMagottLay },
	{ SkillsAndrialSprayStart, SkillsAndrialSpray },
	{ SkillsJumpStart, SkillsJump },
	{ SkillsSwarmMoveStart, SkillsSwarmMove },
	{ SkillsNestStart, SkillsNest },
	{ SkillsQuickStrikeStart, SkillsQuickStrike },
	{ NULL, SkillsVampireFireball },
	{ NULL, SkillsVampireFirewall },
	{ NULL, SkillsVampireMeteor },
	{ NULL, SkillsGargoyleTrap },
	{ SkillsSpiderLayStart, NULL },
	{ NULL, NULL },
	{ NULL, NULL },
	{ SkillsSubmergeStart, SkillsSubmerge },
	{ NULL, SkillsFetishAura },
	{ SkillsFetishInfernoStart, SkillsFetishInferno },
	{ SkillsZakarumHealStart, NULL },
	{ SkillsEmergeStart, NULL },
	{ SkillsResurrectStart, NULL },
	{ SkillsBestowStart, NULL },
	{ NULL, SkillsUseLevelAsMissile },
	{ NULL, SkillsMonTeleport },
	{ NULL, SkillsPrimeLightning },
	{ NULL, SkillsPrimeBolt },
	{ NULL, SkillsPrimeBlaze },
	{ NULL, SkillsVampireFirewall },
	{ NULL, SkillsPrimeSpike },
	{ NULL, SkillsPrimeIceNova },
	{ NULL, SkillsPrimePoisonball },
	{ NULL, SkillsPrimePoisonNova },
	{ SkillsFetishInfernoStart, SkillsFetishInferno },
	{ NULL, SkillsDiabCold },
	{ NULL, SkillsPrimeIceNova },
	{ NULL, SkillsFingerMageSpider },
	{ NULL, SkillsDiabWall },
	{ SkillsDiabRunStart, SkillsDiabRun },
	{ SkillsDiabPrisonStart, NULL },
	{ NULL, SkillsPoisonBallTrap },
	{ NULL, SkillsAndyPoisonBolt },
	{ NULL, SkillsUseLevelAsMissile },
	{ NULL, SkillsDesertTurret },
	{ NULL, SkillsArcaneTower },
	{ NULL, SkillsMonBlizzard },
	{ SkillsMosquitoStart, SkillsMosquito },
	{ NULL, SkillsCursedBallTrapRight },
	{ NULL, SkillsCursedBallTrapLeft },
	{ NULL, SkillsMonFrozenArmor },
	{ NULL, SkillsMonBoneArmor },
	{ NULL, SkillsMonBoneSpirit },
	{ NULL, SkillsMonCurseCast },
	{ SkillsHellMeteorStart, NULL },
	{ NULL, SkillsRegurgitatorEat },
	{ SkillsMonFrenzyStart, SkillsMonFrenzy },
	{ NULL, NULL },
};

BOOL __fastcall SkillsMonstStart(GAME *ptGame, UNIT *hUnit, int nSkillId  , int nLevel)
{
#line 2537
	D2ASSERT(nSkillId >= SKILL_MONSTER_START);
#line 2538
	D2ASSERT(nSkillId - SKILL_MONSTER_START < NUM_MONSTER_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_MONSTER_START].pfnStart) {
#line 2543
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nSkillId - SKILL_MONSTER_START].pfnStart), "sgptSkillChart [nSkillId - SKILL_MONSTER_START].pfnStart");
		if (sgptSkillChart[nSkillId - SKILL_MONSTER_START].pfnStart(ptGame, hUnit, nLevel)) {
			SkillsUseMana(ptGame, hUnit);
			return TRUE; }
		return FALSE; }
	return TRUE;
}

#line 2054
void __fastcall SkillsMonstIronMaiden(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	SkillsSetCurseState(hUnit, hTarget, SKILL_IRON_MAIDEN, nLevel, 129, nLevel, 55);
}

BOOL __fastcall SkillsMonstUse(GAME *ptGame, UNIT *hUnit, int nSkillId  , int nLevel)
{
#line 2557
	D2ASSERT(nSkillId >= SKILL_MONSTER_START);
#line 2558
	D2ASSERT(nSkillId - SKILL_MONSTER_START < NUM_MONSTER_SKILLS);
	if (sgptSkillChart[nSkillId - SKILL_MONSTER_START].pfnUse) {
#line 2561
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nSkillId - SKILL_MONSTER_START].pfnUse), "sgptSkillChart [nSkillId - SKILL_MONSTER_START].pfnUse");
		if (sgptSkillChart[nSkillId - SKILL_MONSTER_START].pfnUse(ptGame, hUnit, nLevel)) {
			if (!sgptSkillChart[nSkillId - SKILL_MONSTER_START].pfnStart)
				SkillsUseMana(ptGame, hUnit);
			return TRUE; }
		return FALSE; }
	return TRUE;
}

#line 2062
void __fastcall SkillsMonstLifeTap(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	SkillsSetCurseState(hUnit, hTarget, SKILL_LIFE_TAP, nLevel, 130, nLevel, 58);
}
