#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillBar.cpp"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GAME/Event.h"
#include "../GUILDS/Guilds.h"
#include "../MISSILES/Missiles.h"
#include "../MISSILES/MissMode.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterMode.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrModes.h"
#include "../PLAYER/PlrMsg.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitMsg.h"
#include "SkillAma.h"
#include "SkillBar.h"
#include "Skills.h"
#define SKILL_BARBARIAN_START	126
#define NUM_BARBARIAN_SKILLS	30
#define STATE_TAUNT				27
#define NUM_MONSTERS			575
#define UNIT_STATE_UNINTERRUPTABLE	54
#define MONSTER_540				540
#define STATE_SHOUT				26
#define STATE_CORPSEUSED		104
#define STATE_LEAPING			18
#define STATE_FRENZY			94
#define STATE_BATTLEORDERS		32
#define STATE_BATTLECOMMAND		51
#define STATE_BERSERK			95
#define STATE_CONCENTRATE		15

static DWORD sgadwPotionCodes[15][3] =
{
	{ 540176488, 540176493, 544437874 },
	{ 540242024, 540242029, 544437874 },
	{ 540242024, 540242029, 544437874 },
	{ 540307560, 540307565, 543979122 },
	{ 540307560, 540307565, 543979122 },
	{ 540307560, 540307565, 543979122 },
	{ 540307560, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
	{ 540373096, 540373101, 543979122 },
};
static int sgnPotionCodes = sizeof(sgadwPotionCodes) / sizeof(DWORD);

static SKILLCHART sgptSkillChart[NUM_BARBARIAN_SKILLS] =
{
	{ SkillsBashStart, SkillsUseHit, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsHowl, SKILLCHART_NOMISSILE },
	{ SkillsFindPotionStart, SkillsFindPotion, SKILLCHART_NOMISSILE },
	{ SkillsLeapStart, SkillsLeap, SKILLCHART_NOMISSILE },
	{ SkillsDoubleSwingStart, SkillsDoubleSwing, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsTaunt, SKILLCHART_NOMISSILE },
	{ NULL, SkillsShout, SKILLCHART_NOMISSILE },
	{ SkillsStunStart, SkillsUseHit, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDoubleThrow, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsFindItemStart, SkillsFindItem, SKILLCHART_NOMISSILE },
	{ SkillsLeapAttackStart, SkillsLeapAttack, SKILLCHART_NOMISSILE },
	{ SkillsConcentrateStart, SkillsConcentrate, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsBattleCry, SKILLCHART_NOMISSILE },
	{ SkillsFrenzyStart, SkillsFrenzy, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsBattleOrders, SKILLCHART_NOMISSILE },
	{ SkillsGrimWardStart, SkillsGrimWard, SKILLCHART_NOMISSILE },
	{ SkillsWhirlwindStart, SkillsWhirlwind, SKILLCHART_NOMISSILE },
	{ SkillsBerserkStart, SkillsUseHit, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsWarCry, SKILLCHART_NOMISSILE },
	{ NULL, SkillsBattleCommand, SKILLCHART_NOMISSILE },
};

BOOL __fastcall SkillsBashStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	DAMAGE *ptHeld;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_BARBARIAN_START, nLevel));
	if (tDamage.wFlags & 1)
	{
		tDamage.wFlags |= 8;
		tDamage.dwDamagePercent = SkillsCalcParamOneByLevel(SKILL_BARBARIAN_START, nLevel);
		tDamage.dwHitClass = 112;
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (ptHeld)
		ptHeld->nPhysicalDamage += SkillsCalcParamThreeByLevel(SKILL_BARBARIAN_START, nLevel) << 8;
	return TRUE;
}

BOOL __fastcall SkillsDoubleSwingStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_DOUBLE_SWING, nLevel));
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsDoubleSwing(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	UNIT *hNext;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if ((hUnit->nSeqPos & ~255) < 3072)
	{
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		hNext = SkillsBarNextTarget(ptGame, hUnit);
		if (!hNext)
			return FALSE;
		UnitSetTarget(hUnit, hNext);
		for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
			((DWORD *)&tDamage)[i] = 0;
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hNext, SkillsCalcToHitByLevel(SKILL_DOUBLE_SWING, nLevel));
		SUnitDmgHold(ptGame, hUnit, hNext, &tDamage);
		return TRUE;
	}
	hUnit->dwFlags0 |= 64;
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	return TRUE;
}

UNIT * __fastcall SkillsBarNextTarget(GAME *ptGame, UNIT *hUnit)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	UNIT *hKept;
	UNIT *hLowest;
	UNIT *hHighest;
	UNIT *hFound;
	UNIT *hOther;
	GAMEROOM *hRoom;
	DWORD dwLowest;
	DWORD dwHighest;
	DWORD dwId;
	int nX;
	int nY;
	int i;

	hKept = SUnitGetTarget(ptGame, hUnit);
	hLowest = NULL;
	hHighest = NULL;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	dwLowest = 0xFFFFFFFF;
	dwHighest = 0;
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	for (i = 0; i < (int)(sizeof(UNITFINDARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tArgs)[i] = 0;
	tArgs.dwFlags = 1411;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = 5;
	tArgs.pFieldPair = (DWORD *)FieldTblsAllocPair();
	FieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, 3, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		hOther = tFind.phUnitsArray[i];
		if (!SUnitIsHostile(ptGame, hUnit, hOther))
			continue;
		if (!UnitTestPositionClear(hUnit, hOther, 0))
			continue;
		dwId = hOther->dwId;
		if (dwId < dwLowest)
		{
			dwLowest = dwId;
			hLowest = hOther;
		}
		if (dwId > dwHighest)
		{
			dwHighest = dwId;
			hHighest = hOther;
		}
		hKept = hOther;
	}
	hFound = hLowest;
	if (hKept == hFound)
		hFound = hHighest;
	if (!hFound)
		hFound = SUnitGetTarget(ptGame, hUnit);
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	FieldTblsFreePair(tArgs.pFieldPair);
	return hFound;
}

BOOL __fastcall SkillsHowl(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nValue;

	nValue = (int)SkillsGetTypeParamOne(SKILL_HOWL) * (nLevel - 1);
	nValue += MissileTblsGetVel(MISSILE_HOWL);
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_HOWL, nLevel, nValue);
	return TRUE;
}

BOOL __fastcall SkillsFindPotionStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsUnitTestGuardD(SUnitGetTarget(ptGame, hUnit));
}

static DWORD SkillsBarGetPotionCode(GAME *ptGame, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	int nLevelId;
	int nAct;
	int nRow;
	int nRoll;
	int nKind;
	int nHealing;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nKind = 0;
#line 247
	D2ASSERT(hRoom);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	nAct = DrlgGetActNum(nLevelId);
	nRow = nAct;
	nRow += ptGame->bDifficultyLevel * 5;
	nRoll = (int)SeedRand(&hUnit->tSeed, 100);
	nHealing = (int)SkillsGetTypeParamThree(SKILL_FIND_POTION);
	if (nRoll < nHealing)
		nKind = 1;
	else if (nRoll < (int)SkillsGetTypeParamFour(SKILL_FIND_POTION) + nHealing)
		nKind = 2;
	if (nRow > sgnPotionCodes)
		return sgadwPotionCodes[sgnPotionCodes - 1][nKind];
	return sgadwPotionCodes[nRow][nKind];
}

BOOL __fastcall SkillsFindPotion(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MONSTATSTXT *ptStats;
	UNIT *hCorpse;
	DWORD dwCode;
	int nChance;

	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (!(!SkillsUnitTestGuardD(hCorpse)))
	{
		nChance = SkillsCalcCurveParamOne(nLevel, SKILL_FIND_POTION);
		if ((int)SeedRand(&hUnit->tSeed, 100) < nChance)
		{
			ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hCorpse->dwClassId);
#line 285
			D2ASSERT(ptStats->bSoft);
			dwCode = SkillsBarGetPotionCode(ptGame, hUnit);
#line 288
			D2ASSERT(dwCode);
			ObjectModeDropItem(ptGame, hCorpse, dwCode, 2); }   /* FIT: names ObjectModeDropItem, the right function is SkillsDropItem */
		StatsUnitSetActiveStateBit(hCorpse, STATE_CORPSEUSED, 1);
		return TRUE; }
	return FALSE;
}

BOOL __fastcall SkillsTauntTest(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwOwnerId;
	DWORD dwOwnerType;

	if (hUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (StatsGetState(hUnit, STATE_TAUNT))
		return FALSE;
	if (!SkillsCanBeAffected(hUnit, 12))
		return FALSE;
	if (SUnitIsDead(hUnit))
		return FALSE;
	AiGetOwnerId(hUnit, &dwOwnerId, &dwOwnerType);
	if (dwOwnerId != 0xFFFFFFFF && !dwOwnerType)
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsTaunt(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	STATLIST *hList;
	int nValue;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || !SkillsTauntTest(ptGame, hTarget) || !SUnitIsHostile(ptGame, hUnit, hTarget))
		hTarget = SkillsFindNearest(ptGame, hUnit, 20, SkillsTauntTest);
	if (!hTarget)
		return FALSE;
	hList = (STATLIST *)StatsFindListByMask(hTarget, 32);
	if (hList)
	{
		StatsUnitUnlinkList(hTarget, hList);
		StatsListFree(hList);
	}
	StatsUnitSetActiveStateBit(hTarget, STATE_TAUNT, 1);
	hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 32, 0xFFFFFFFF, hUnit->eType, hUnit->dwId);
	if (hList)
	{
		StatsSetListState(hList, STATE_TAUNT);
		StatsUnitLinkList(hTarget, hList);
		nValue = SkillsCalcParamOneByLevel(SKILL_TAUNT, nLevel);
		StatsListSetValueA(hList, 19, nValue);
		nValue = SkillsCalcParamThreeByLevel(SKILL_TAUNT, nLevel);
		StatsListSetValueA(hList, 25, nValue);
		StatsSetListRemoveCallback(hList, SkillsTauntEnd);
	}
	AiThinkSet(ptGame, hTarget, ((MONSTERDATA *)hTarget->uTypeData)->ptAi, 12);
	AiSetParams(((MONSTERDATA *)hTarget->uTypeData)->ptAi, -666, -666, -666);
	AiSetUnitRef(hTarget, NULL);
	EventRemoveByType(ptGame, hTarget, 2);
	EventAdd(ptGame, hTarget, 2, ptGame->nFrame + 1);
	UnitSetTarget(hTarget, hUnit);
	return TRUE;
}

void __fastcall SkillsTauntEnd(UNIT *hUnit, DWORD dwState)
{
	GAME *ptGame;

	ptGame = SUnitGetGame(hUnit);
#line 342
	D2WARN(!StatsGetState (hUnit, UNIT_STATE_UNINTERRUPTABLE));
	AiThinkSet(ptGame, hUnit, ((MONSTERDATA *)hUnit->uTypeData)->ptAi, 0);
	SkillsStateRemove(hUnit, dwState);
}

void __fastcall SkillsShoutApply(GAME *ptGame, UNIT *hTarget, UNIT *hOwner, int nLevel)
{
	STATLIST *hList;
	int nEndFrame;

	nEndFrame = SkillsCalcParamThreeByLevel(SKILL_SHOUT, nLevel) + ptGame->nFrame;
	hList = (STATLIST *)StatsFindListByState(hTarget, STATE_SHOUT);
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEndFrame, hTarget->eType, hTarget->dwId);
		if (!hList)
			return;
		StatsSetListState(hList, STATE_SHOUT);
		StatsSetListRemoveCallback(hList, MissModeStateEnd);   /* FIT: names MissModeStateEnd, the right function is SkillsShoutEnd */
		StatsUnitLinkList(hTarget, hList);
		StatsUnitSetActiveStateBit(hTarget, STATE_SHOUT, 1);
	}
	StatsUnitSetActiveStateValue(hTarget, STATE_SHOUT, 1);
	StatsListSetValueB(hList, 171, SkillsCalcParamOneByLevel(SKILL_SHOUT, nLevel));
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hTarget, 12, nEndFrame);
}


BOOL __fastcall SkillsShout(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILESTXT *ptMissile;
	int nValue;

	ptMissile = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_SHOUT);
	nValue = MissileTblsGetVel(MISSILE_SHOUT) + ptMissile->Param1 * (nLevel - 1);
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_SHOUT, nLevel, nValue);
	SkillsShoutApply(ptGame, hUnit, hUnit, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsStunStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_STUN, nLevel));
	if (tDamage.wFlags & 1)
	{
		tDamage.nStunLength = SkillsCalcParamOneByLevel(SKILL_STUN, nLevel);
		tDamage.dwHitClass = 96;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	}
	return TRUE;
}

BOOL __fastcall SkillsDoubleThrow(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hItem;
	UNIT *hMissile;
	int nMissile;

	hItem = (UNIT *)UnitGetActiveWeapon(hUnit, 1);
	if (!hItem)
		return FALSE;
	nMissile = (int)ITEMSGetTypeMissileType(hItem);
	if (nMissile == 65535)
		return FALSE;
	if (ITEMSGetType(hItem) == 38)
		hMissile = SkillsThrowMissile(ptGame, nMissile, hUnit, nLevel, 1);
	else
		hMissile = SkillsCreateMissile(ptGame, nMissile, hUnit, nLevel, 0, 0, 0, 0, 1);
	if (hMissile)
	{
		SkillsThrowDamage(hUnit, hMissile, hItem);
		StatsUnitAddValue(hMissile, 19, SkillsCalcToHitByLevel(SKILL_DOUBLE_THROW, nLevel));
	}
	return TRUE;
}

BOOL __fastcall SkillsFindItemStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && SkillsUnitTestGuardA(hTarget))
		return TRUE;
	return FALSE;
}

BOOL __fastcall SkillsFindItem(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hCorpse;
	int nQuality;
	int nChance;
	int nRoll;
	int nLow;
	int nHigh;

	ptSkill = (SKILLSTXT *)DataTblsGetSkill(SKILL_FIND_ITEM);
	nQuality = 1;
	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (!hCorpse || !SkillsUnitTestGuardA(hCorpse))
		return FALSE;
	nChance = SkillsCalcCurveParamOne(nLevel, SKILL_FIND_ITEM);
	if ((int)SeedRand(&hUnit->tSeed, 100) < nChance)
	{
		nRoll = (int)SeedRand(&hUnit->tSeed, 100);
		nLow = 0;
		nHigh = ptSkill->Param[0];
		if (nRoll >= nLow && nRoll < nHigh)
			nQuality = 1;
		nLow += ptSkill->Param[0];
		nHigh += ptSkill->Param[1];
		if (nRoll >= nLow && nRoll < nHigh)
			nQuality = 2;
		nLow += ptSkill->Param[1];
		nHigh += ptSkill->Param[2];
		if (nRoll >= nLow && nRoll < nHigh)
			nQuality = 3;
		if (nRoll >= ptSkill->Param[2] + nLow && nRoll < ptSkill->Param[3] + nHigh)
			nQuality = 4;
		MonsterModeFindItemDrop(ptGame, hCorpse, hUnit, nQuality);
	}
	StatsUnitSetActiveStateBit(hCorpse, STATE_CORPSEUSED, 1);
	return TRUE;
}

static __inline BOOL SkillsLeapCanLandAt(UNIT *hUnit, int nX, int nY)
{
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return FALSE;
	hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nY);
	if (!hRoom)
		return FALSE;
	if (DungeonRoomIsTown((DUNGEONROOM *)hRoom))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsLeapStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	GAMECOORD tCoord;
	UNIT *hTarget;
	SKILL *hSkill;
	GAMEROOM *hRoom;
	BOOL bMonster;
	int nX;
	int nY;
	int nUnitX;
	int nUnitY;
	int nRange;
	int nDist;
	int nSkillId;
	int nOffY;
	int nTries;
	int nTx;
	int nTy;
	BOOL bFound;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	bMonster = hUnit->eType == UNIT_MONSTER;
#line 800
	D2ASSERT(hSkill);
	if (bMonster)
	{
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (!hTarget)
		{
			if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
			{
				UnitSetSkillThirdCached(hUnit, 0);
				return FALSE;
			}
			SkillsSetNodeScratchF(hSkill, 0xFFFFFFFF);
		}
		else
		{
			SkillsSetNodeFlags(hSkill, 8);
			MonsterEvalSetDamage(hUnit, 4);
			MonsterEvalAttack(hUnit, ptGame);
			SUnitDmgDeliver(ptGame, hUnit, hTarget);
			SkillsSetNodeScratchE(hSkill, hTarget->eType);
			SkillsSetNodeScratchF(hSkill, hTarget->dwId);
			if (SUnitIsDead(hUnit))
				return FALSE;
			nX = (int)UnitGetX(hTarget);
			nY = (int)UnitGetY(hTarget);
			nX = 2 * nX - (int)UnitGetX(hUnit);
			nY = 2 * nY - (int)UnitGetY(hUnit);
		}
		tCoord.dwX = nX;
		tCoord.dwY = nY;
		if (!CollisnFindSpawnPointNear((GAMEROOM *)UnitGetPathRoom(hUnit), (COLPOINT *)&tCoord, UnitGetSizeX(hUnit), 15361, 0))
		{
			UnitSetSkillThirdCached(hUnit, 0);
			return FALSE;
		}
		nX = tCoord.dwX;
		nY = tCoord.dwY;
	}
	else
	{
		if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
			return FALSE;
		if (!SkillsLeapCanLandAt(hUnit, nX, nY))
			return FALSE;
		nSkillId = (int)SkillsGetNodeType(hSkill);
		nRange = SkillsCalcCurveParamOne(nLevel, nSkillId);
		nDist = UnitUtilGetDistance(hUnit, nX, nY);
		if (!nDist)
			nDist = 1;
		nUnitX = (int)UnitGetX(hUnit);
		nUnitY = (int)UnitGetY(hUnit);
		if (nDist > nRange)
		{
			nX = (nX - nUnitX) * nRange / nDist + nUnitX;
			nY = (nY - nUnitY) * nRange / nDist + nUnitY;
		}
		nTries = 3;
		bFound = TRUE;
		nLevel = nY - nUnitY;
		if (nLevel > 2)
			nLevel = 2;
		else if (nLevel < -2)
			nLevel = -2;
		nOffY = nUnitX - nX;
		if (nOffY > 2)
			nOffY = 2;
		else if (nOffY < -2)
			nOffY = -2;
		tCoord.dwX = nX;
		tCoord.dwY = nY;
		for (;;)
		{
			hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), tCoord.dwX, tCoord.dwY);
			hRoom = (GAMEROOM *)CollisnFindSpawnPointNear(hRoom, (COLPOINT *)&tCoord, UnitGetSizeX(hUnit), 7177, 1);
			nTx = tCoord.dwX;
			nTy = tCoord.dwY;
			if (hRoom && !CollisnTestPatternAny(hRoom, nTx, nTy, PathGetCollisionPatternByUnit(hUnit), 7177) && SkillsAddFieldA(nUnitX, nUnitY, nTx, nTy, hRoom, 2052) && (int)UnitUtilGetDistance(hUnit, nTx, nTy) <= nRange)
				break;
			nTries--;
			if (nTries == 2)
			{
				tCoord.dwX = nX + nLevel;
				tCoord.dwY = nY + nOffY;
			}
			else if (nTries == 1)
			{
				tCoord.dwX = nX - nLevel;
				tCoord.dwY = nY - nOffY;
			}
			else if (!nTries)
			{
				bFound = FALSE;
				break;
			}
		}
		if (!bFound)
			return FALSE;
		nX = nTx;
		nY = nTy;
	}

	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
	CollisnSetPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), 128);
	SUnitSetStateEndLinked(hUnit, TRUE);
	StatsUnitSetActiveStateBit(hUnit, STATE_LEAPING, 1);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	if (bMonster)
	{
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			SkillsSetNodeScratchE(hSkill, hTarget->eType);
			SkillsSetNodeScratchF(hSkill, hTarget->dwId);
		}
	}
	SkillsSetNodeFlags(hSkill, 128);
	return TRUE;
}

BOOL __fastcall SkillsLeapBegin(GAME *ptGame, UNIT *hUnit, SKILL *hSkill)
{
	PATH *ptPath;
	DWORD dwSpeed;
	BOOL bMonster;
	int nX;
	int nY;

	ptPath = hUnit->ptPath;
	nX = (int)SkillsGetNodeScratchC(hSkill);
	nY = (int)SkillsGetNodeScratchD((SKILL *)hSkill);
	bMonster = hUnit->eType == UNIT_MONSTER;
	SkillsSetNodeFlags((SKILL *)hSkill, 4353);
	PathSetCollisionTestMask(ptPath, 0);
	PathSetCollisionMask(ptPath, 0);
	PathSetTargetCoord(ptPath, nX, nY);
	PathSetType(ptPath, 9);
	if (bMonster)
		dwSpeed = ((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->Run << 8;
	else
		dwSpeed = (DWORD)((CHARSTATSTXT *)DataTblsGetCharStats(hUnit->dwClassId))->RunVelocity << 8;
	PathSetVelocity(ptPath, dwSpeed);
	PathCompute(ptPath, hUnit, 0);
	return TRUE;
}

BOOL __fastcall SkillsLeapStep(GAME *ptGame, UNIT *hUnit, SKILL *hSkill)
{
	UNIT *hTarget;
	PATH *ptPath;
	GAMEROOM *hRoom;
	SKILL *hNode;
	BOOL bMonster;
	int nClass;
	int nX;
	int nY;

	ptPath = hUnit->ptPath;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	hNode = hSkill;
	nX = (int)SkillsGetNodeScratchC(hNode);
	nY = (int)SkillsGetNodeScratchD(hNode);
	bMonster = hUnit->eType == UNIT_MONSTER;
	if (bMonster)
		nClass = (int)MonsterUnitGetTypeLocalIndex(hUnit);
	else
		nClass = NUM_MONSTERS;
	if ((int)UnitGetX(hUnit) == nX && (int)UnitGetY(hUnit) == nY)
	{
		if (bMonster)
		{
			CollisnClearPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), 256);
			PathSetCollisionMask(ptPath, 256);
			PathSetCollisionTestMask(ptPath, 15361);
			PathSetType(ptPath, 2);
		}
		else
		{
			CollisnClearPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), 128);
			PathSetCollisionMask(ptPath, 128);
			PathSetCollisionTestMask(ptPath, 7177);
			PathSetType(ptPath, 7);
		}
		if (bMonster)
		{
			if (nClass == 78)
			{
				ptPath = hUnit->ptPath;
				hTarget = SUnitFind(ptGame, SkillsGetNodeScratchE(hSkill), SkillsGetNodeScratchF(hSkill));
				if (hTarget)
				{
					SkillsSetNodeFlags((SKILL *)hSkill, 1);
					UnitSetAnimSequencePos(hUnit, 12);
					hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
					StepSnapToSquare((PATH *)ptPath);
					PathSetDistMax((PATH *)ptPath, 5);
					PathSetStopDistance((PATH *)ptPath, 1);
					PathSetTarget((PATH *)ptPath, 0);
					nX = 3 * nX - 2 * (int)UnitGetX(hTarget);
					nY = 3 * nY - 2 * (int)UnitGetY(hTarget);
					hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
					if (!hRoom || !DungeonRoomIsTown((DUNGEONROOM *)hRoom))
					{
						PathSetTargetCoord((PATH *)ptPath, nX, nY);
						PathSetType((PATH *)ptPath, 8);
						PathSetSquareCountdown((PATH *)ptPath, 5);
						PathCompute((PATH *)ptPath, hUnit, 0);
					}
				}
			}
			else
			{
				SkillsSetNodeFlags((SKILL *)hSkill, 512);
				hUnit->nAnimLength = (hUnit->nAnimLength & ~255) - 256;
			}
		}
		else
		{
			SkillsSetNodeFlags((SKILL *)hSkill, 512);
			hUnit->nAnimLength = (hUnit->nAnimLength & ~255) - 256;
		}
		SUnitSetStateEndLinked(hUnit, FALSE);
		SUnitMsgSkillDone(hUnit, (int)SkillsGetNodeType((SKILL *)hSkill));
		return TRUE;
	}
	if (bMonster)
	{
		int nSeq;

		nSeq = 0;
		if (nClass == 78)
			nSeq = 8;
		else if (nClass == MONSTER_540)
			nSeq = UnitUtilGetDistance(hUnit, nX, nY) < 2 ? 12 : 10;
		UnitSetAnimSequencePos(hUnit, nSeq);
		hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
		return FALSE;
	}
	UnitSetAnimSequencePos(hUnit, 10);
	hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
	return FALSE;
}

BOOL __fastcall SkillsLeap(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	DAMAGE tDamage;
	UNIT *hMissile;
	SKILL *hSkill;
	DWORD dwFlags;
	BOOL bMonster;
	int nRadius;
	int nX;
	int nY;
	int i;

	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_LEAP);
	dwFlags = SkillsGetNodeFlags(hSkill);
	bMonster = hUnit->eType == UNIT_MONSTER;
	if (!hSkill)
		return FALSE;
	EventRemoveByType(ptGame, hUnit, 1);
	if (dwFlags & 256)
	{
		if (!SkillsLeapStep(ptGame, hUnit, hSkill) || bMonster)
			return TRUE;
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.hSource = hUnit;
		tCreate.hSpawnLocation = hUnit;
		tCreate.nLevel = 1;
		tCreate.eMissile = MISSILE_LEAPKNOCKBACK;
		hMissile = MissilesCreate(ptGame, &tCreate);
		if (!hMissile)
			return TRUE;
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.wFlags = 9;

		SUnitDmgSplash(ptGame, hMissile, ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), SkillsCalcParamThreeByLevel(SKILL_LEAP, nLevel), &tDamage, FALSE, FALSE, NULL, 0);
		MissModeCollide(ptGame, hMissile, NULL, FALSE);
		return TRUE;
	}
	if (dwFlags & 128)
		return SkillsLeapBegin(ptGame, hUnit, hSkill);
	if (!bMonster)
		SkillsSetNodeFlags(hSkill, 0);
	return TRUE;
}

BOOL __fastcall SkillsLeapAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *hSkill;
	DWORD dwPattern;
	int nX;
	int nY;

	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_LEAP_ATTACK);
	if (!hSkill)
		return FALSE;
	dwPattern = PathGetCollisionPatternByUnit(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsGetFieldPastTarget(hUnit, hTarget, &nX, &nY))
	{
		if (!hTarget || !UnitTestPositionClear(hUnit, hTarget, 0))
			return FALSE;
		SkillsWhirlAt(ptGame, hUnit, hTarget);
		return TRUE;
	}
	GAMEROOM *hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	CollisnSetPattern(hRoom, nX, nY, dwPattern, 128);
	SUnitSetStateEndLinked(hUnit, TRUE);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	if (hTarget)
	{
		SkillsSetNodeScratchE(hSkill, hTarget->eType);
		SkillsSetNodeScratchF(hSkill, hTarget->dwId);
	}
	else
		SkillsSetNodeScratchE(hSkill, 6);
	SkillsSetNodeFlags(hSkill, 4224);
	StatsUnitSetActiveStateBit(hUnit, STATE_LEAPING, 1);
	if (hTarget && StatsGetState(hTarget, 54))
		SkillsLeapHit(ptGame, hUnit, hTarget, 100);
	return TRUE;
}

extern BOOL SkillsLeapAttackHit(GAME *ptGame, UNIT *hUnit, int nLevel);
__inline BOOL SkillsLeapAttackHit(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *hSkill;
	STATLIST *hList;
	int i;

	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_LEAP_ATTACK);
	if (!hSkill)
		return FALSE;
	hTarget = SkillsLeapAttackTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	if (hUnit->eType == UNIT_PLAYER)
	{
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_LEAP_ATTACK, nLevel));
		tDamage.wFlags |= 8;
	}
	else
	{
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_LEAP_ATTACK, nLevel));
		if (tDamage.wFlags & 1)
			tDamage.wFlags |= 8;
	}
	if (tDamage.wFlags & 1)
	{
		tDamage.dwDamagePercent = SkillsCalcParamThreeByLevel(SKILL_LEAP_ATTACK, nLevel);
		tDamage.dwHitClass = UnitGetStateByte(hUnit);
		tDamage.dwFlags0 |= 32;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
		SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
		SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
		UnitAddAnimOverlay(hTarget, 147, 0);
		hList = (STATLIST *)StatsFindListByState(hTarget, 21);
		if (hList)
		{
			StatsUnitUnlinkList(hTarget, hList);
			StatsListFree(hList);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsLeapAttack(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;
	DWORD dwFlags;

	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_LEAP_ATTACK);
	dwFlags = SkillsGetNodeFlags(hSkill);
	if (!hSkill)
		return FALSE;
	if (dwFlags & 256)
	{
		if (SkillsLeapStep(ptGame, hUnit, hSkill) && !SkillsLeapAttackTarget(ptGame, hUnit))
			hUnit->nAnimLength = 1024;
		return TRUE;
	}
	if (dwFlags & 128)
		return SkillsLeapBegin(ptGame, hUnit, hSkill);
	if (dwFlags & 512)
		return SkillsLeapAttackHit(ptGame, hUnit, nLevel);
	SkillsSetNodeFlags(hSkill, 4096);
	return TRUE;
}

UNIT * __fastcall SkillsLeapAttackTarget(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hTarget;
	SKILL *hSkill;
	DWORD eType;
	DWORD dwId;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && !UnitTestPositionClear(hUnit, hTarget, 0))
		hTarget = NULL;
	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_LEAP_ATTACK);
	if (!hSkill)
		return NULL;
	if (!hTarget)
	{
		eType = SkillsGetNodeScratchE(hSkill);
		dwId = SkillsGetNodeScratchF(hSkill);
		if (eType != 6)
			hTarget = SUnitFind(ptGame, eType, dwId);
		if (!hTarget)
			hTarget = SkillsBarNextTarget(ptGame, hUnit);
	}
	if (hTarget)
	{
		SkillsSetNodeScratchE(hSkill, hTarget->eType);
		SkillsSetNodeScratchF(hSkill, hTarget->dwId);
	}
	else
		SkillsSetNodeScratchE(hSkill, 6);
	return hTarget;
}


BOOL __fastcall SkillsBattleCry(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_BATTLECRY, nLevel, 0);
	return TRUE;
}


BOOL __fastcall SkillsFrenzyStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *hSkill;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hTarget)
		return FALSE;
	UnitSetTarget(hUnit, hTarget);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.dwDamagePercent = SkillsCalcParamOneByLevel(SKILL_FRENZY, nLevel);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_FRENZY, nLevel));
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

BOOL __fastcall SkillsFrenzy(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	UNIT *hNext;
	SKILL *hSkill;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if ((hUnit->nSeqPos & ~255) < 3072)
	{
	if (hTarget)
	{
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
	}
	SkillsFrenzyState(ptGame, hUnit, nLevel);
	hNext = SkillsBarNextTarget(ptGame, hUnit);
	if (!hNext)
		return FALSE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	UnitSetTarget(hUnit, hNext);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.dwDamagePercent = SkillsCalcParamOneByLevel(SKILL_FRENZY, nLevel);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hNext, SkillsCalcToHitByLevel(SKILL_FRENZY, nLevel));
	SUnitDmgHold(ptGame, hUnit, hNext, &tDamage);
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
	hUnit->dwFlags0 |= 64;
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	SkillsFrenzyState(ptGame, hUnit, nLevel);
	return TRUE;
}

void __fastcall SkillsFrenzyState(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;
	STATLIST *hList;
	int nEndFrame;
	int nCount;
	int nValue;
	int nAttack;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (hSkill && !SkillsGetNodeScratchC(hSkill))
		return;
	hList = (STATLIST *)StatsFindListByState(hUnit, STATE_FRENZY);
	nEndFrame = ptGame->nFrame + 150;
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEndFrame, hUnit->eType, hUnit->dwId);
		if (!hList)
			return;
		StatsSetListState(hList, STATE_FRENZY);
		StatsSetListRemoveCallback(hList, SkillsMonFrenzyStateEnd);   /* FIT: names SkillsMonFrenzyStateEnd, the right function is SkillsFrenzyStateEnd */
		StatsListSetValueB(hList, 169, 0);
		StatsUnitLinkList(hUnit, hList);
		StatsUnitSetActiveStateBit(hUnit, STATE_FRENZY, 1);
	}
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hUnit, 12, nEndFrame);
	StatsUnitSetActiveStateValue(hUnit, STATE_FRENZY, 1);
	nCount = (int)StatsListGetValueA(hList, 169) + 1;
	if (nCount > nLevel)
		nCount = nLevel;
	StatsListSetValueB(hList, 169, nCount);
	nValue = SkillsCalcCurveParamThree(nCount, SKILL_FRENZY);
	nAttack = SkillsCalcCurveParamFive(nCount, SKILL_FRENZY);
	StatsListSetValueB(hList, 67, nValue);
	StatsListSetValueB(hList, 68, nAttack);
	UnitUpdateAnimRate(hUnit);
}

void __fastcall SkillsBattleCommandApply(GAME *ptGame, UNIT *hTarget, UNIT *hOwner, int nLevel)
{
	STATLIST *hList;
	int nEndFrame;

	if (!hTarget || hTarget->eType != UNIT_PLAYER || !hOwner || !SUnitIsAlly(ptGame, hOwner, hTarget))
		return;
	nEndFrame = SkillsCalcParamOneByLevel(SKILL_BATTLE_COMMAND, nLevel) + ptGame->nFrame;
	hList = (STATLIST *)StatsFindListByState(hTarget, STATE_BATTLECOMMAND);
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEndFrame, hTarget->eType, hTarget->dwId);
		if (hList)
		{
			StatsSetListState(hList, STATE_BATTLECOMMAND);
			StatsSetListRemoveCallback(hList, SkillsBattleCommandEnd);
			StatsUnitLinkList(hTarget, hList);
			StatsUnitSetActiveStateBit(hTarget, STATE_BATTLECOMMAND, 1);
		}
	}
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hTarget, 12, nEndFrame);
	SkillsRefreshUnit(hTarget);
}

void __fastcall SkillsBattleCommandEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	SkillsRefreshUnit(hUnit);
}

void __fastcall SkillsBattleOrdersApply(GAME *ptGame, UNIT *hTarget, UNIT *hOwner, int nLevel)
{
	SKILLSTATE tState;
	STATLIST *hList;
	int nValue;
	int nLife, nStamina, nMana;

	if (!hTarget || !hOwner || !SUnitIsAlly(ptGame, hOwner, hTarget))
		return;
	nLife = StatsUnitGetValue(hTarget, 6);
	nStamina = StatsUnitGetValue(hTarget, 10);
	nMana = StatsUnitGetValue(hTarget, 8);
	nValue = SkillsCalcParamThreeByLevel(SKILL_BATTLE_ORDERS, nLevel);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hOwner;
	tState.hTarget = hTarget;
	tState.nSkill = SKILL_BATTLE_ORDERS;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamOneByLevel(SKILL_BATTLE_ORDERS, nLevel);
	tState.dwStatId = 77;
	tState.nStatValue = nValue;
	tState.dwState = STATE_BATTLEORDERS;
	tState.pfnRemove = (DWORD)SkillsBattleOrdersEnd;
	hList = (STATLIST *)SkillsSetState(&tState);
	if (hList)
	{
		StatsListSetValueB(hList, 76, nValue);
		StatsListSetValueB(hList, 162, nValue);
		if (StatsUnitGetValue(hTarget, 6) < nLife && nLife <= StatsUnitCalcMaxHp(hTarget))
			StatsUnitSetValue(hTarget, 6, nLife);
		if (StatsUnitGetValue(hTarget, 10) < nStamina && nStamina <= StatsUnitCalcMaxStamina(hTarget))
			StatsUnitSetValue(hTarget, 10, nStamina);
		if (StatsUnitGetValue(hTarget, 8) < nMana && nMana <= StatsUnitCalcMaxMana(hTarget))
			StatsUnitSetValue(hTarget, 8, nMana);
	}
}

void __fastcall SkillsBattleOrdersEnd(UNIT *hUnit, DWORD dwState)
{
	int nMana;
	int nMaxMana;
	int nLife;
	int nMaxLife;
	int nStamina;
	int nMaxStamina;

	StatsUnitSetActiveStateBit(hUnit, STATE_BATTLEORDERS, 0);
	nMana = StatsUnitGetValue(hUnit, 8);
	nMaxMana = StatsUnitCalcMaxMana(hUnit);
	nLife = StatsUnitGetValue(hUnit, 6);
	nMaxLife = StatsUnitCalcMaxHp(hUnit);
	nStamina = StatsUnitGetValue(hUnit, 10);
	nMaxStamina = StatsUnitCalcMaxStamina(hUnit);
	if (nMana > nMaxMana)
		StatsUnitSetValue(hUnit, 8, nMaxMana);
	if (nLife > nMaxLife)
		StatsUnitSetValue(hUnit, 6, nMaxLife);
	if (nStamina > nMaxStamina)
		StatsUnitSetValue(hUnit, 10, nMaxStamina);
}

BOOL __fastcall SkillsBattleOrders(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_BATTLEORDERS, nLevel, 0);
	SkillsBattleOrdersApply(ptGame, hUnit, hUnit, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsGrimWardStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && SkillsUnitTestGuardE(hTarget))
		return TRUE;
	return FALSE;
}


BOOL __fastcall SkillsGrimWard(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	GAMECOORD tCoord;
	UNIT *hCorpse;
	GAMEROOM *hRoom;
	int i;

	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (!hCorpse || !SkillsUnitTestGuardE(hCorpse))
		return FALSE;
	tCoord.dwX = UnitGetX(hCorpse);
	tCoord.dwY = UnitGetY(hCorpse);
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hCorpse), tCoord.dwX, tCoord.dwY);
	CollisnFindSpawnPointNear(hRoom, (COLPOINT *)&tCoord, 2, 4096, 1);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = hUnit;
	tCreate.nLevel = nLevel;
	switch (((MONSTATSTXT *)MonsterTblsGetStats(hCorpse->dwClassId))->OverlayHeight)
	{
	case 2:
		tCreate.eMissile = MISSILE_GRIMWARDMEDIUMSTART;
		break;
	case 3:
		tCreate.eMissile = MISSILE_GRIMWARDLARGESTART;
		break;
	default:
		tCreate.eMissile = MISSILE_GRIMWARDSMALLSTART;
		break;
	}
	tCreate.nX = tCoord.dwX;
	tCreate.nY = tCoord.dwY;
	MissilesCreate(ptGame, &tCreate);
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hCorpse), hCorpse->eType, hCorpse->dwId);
	SUnitFree(ptGame, hCorpse);
	return TRUE;
}

BOOL __fastcall SkillsWhirlwindStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	CHARSTATSTXT *ptStats;
	PATHPOINT *ptPoints;
	UNIT *hTarget;
	PATH *ptPath;
	SKILL *hSkill;
	DWORD dwTestMask;
	DWORD dwMask;
	BOOL bPlayer;
	int nLength;
	int nX;
	int nY;

	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_WHIRLWIND);
	bPlayer = hUnit->eType == UNIT_PLAYER;
	dwTestMask = bPlayer ? 7177 : 15361;
	ptPath = hUnit->ptPath;
	dwMask = bPlayer ? 128 : 256;
	if (!hSkill)
	{
		SUnitMsgSkillDone(hUnit, SKILL_WHIRLWIND);
		return FALSE;
	}
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
	{
		SUnitMsgSkillDone(hUnit, (int)SkillsGetNodeType(hSkill));
		return FALSE;
	}
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && UnitTestPositionClear(hUnit, hTarget, 0))
	{
		SUnitMsgSkillDone(hUnit, (int)SkillsGetNodeType(hSkill));
		return SkillsWhirlAt(ptGame, hUnit, hTarget);
	}
	PathSetCollisionTestMask(ptPath, 3073);
	PathSetType(ptPath, 7);
	if (!PathCompute(ptPath, hUnit, 0))
	{
		SUnitMsgSkillDone(hUnit, (int)SkillsGetNodeType(hSkill));
		PathSetCollisionTestMask(ptPath, dwTestMask);
		return FALSE;
	}
	if (bPlayer)
	{
		ptStats = (CHARSTATSTXT *)DataTblsGetCharStats(hUnit->dwClassId);
#line 1726
		D2ASSERT(ptStats);
		PathSetVelocity(ptPath, ptStats->WalkVelocity << 8);
	}
	else
	{
#line 1729
		D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
		PathSetVelocity(ptPath, ((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->nVelocity << 8);
		MonsterEvalSetDamage(hUnit, 4);
	}
	PathSetCollisionTestMask(ptPath, 1025);
	nLength = (int)PathGetSteps(ptPath, (DWORD **)&ptPoints);
#line 1741
	D2ASSERT(nLength);
	nX = ptPoints[nLength - 1].wX;
	nY = ptPoints[nLength - 1].wY;

	CollisnSetPattern((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY, PathGetCollisionPatternByUnit(hUnit), dwMask);
	SUnitSetStateEndLinked(hUnit, TRUE);
	StatsUnitSetActiveStateBit(hUnit, STATE_LEAPING, 1);
	SkillsSetNodeFlags(hSkill, 1);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	SkillsSetNodeScratchE(hSkill, 0xFFFFFFFF);
	SkillsSetNodeScratchF(hSkill, 0);
	return TRUE;
}

static __inline int SkillsWhirlwindGetHits(GAME *ptGame, UNIT *hUnit, SKILL *hSkill)
{
	INVENTORY *ptInventory;
	UNIT *hWeapon;
	UNIT *hLeft;
	UNIT *hRight;
	int nAttackFrame;
	int nFrames;
	int nDelay;
	int nHits;

	nAttackFrame = (int)SkillsGetNodeScratchF(hSkill);
	nHits = 0;
	switch (hUnit->eType)
	{
	case UNIT_MONSTER:
		if (!SeedRand(&hUnit->tSeed, 2))
			nHits = 1;
		break;
	case UNIT_PLAYER:
		if (!ptGame->fExpansion)
			return 1;
		if (!nAttackFrame)
		{
			nHits = 1;
			SkillsSetNodeScratchF((SKILL *)hSkill, ptGame->nFrame + 4);
		}
		else if (ptGame->nFrame >= nAttackFrame)
		{
			nHits = 1;
			ptInventory = hUnit->ptInventory;
			if (ptInventory)
			{
				hLeft = (UNIT *)INVENTORYGetBodyLocItem(ptInventory, 6);
				hRight = (UNIT *)INVENTORYGetBodyLocItem(ptInventory, 5);
				if (hLeft && hRight && ITEMSIsA(hLeft, 46) && ITEMSIsA((UNIT *)hRight, 46))
					nHits = 2;
			}
			hWeapon = (UNIT *)UnitGetActiveWeapon(hUnit, 1);
			if (!hWeapon)
				nDelay = 10;
			else
			{
				nFrames = ITEMSGetAttackFrames(hUnit, hWeapon);
				if (nFrames < 12)
					nDelay = 4;
				else if (nFrames < 15)
					nDelay = 6;
				else if (nFrames < 18)
					nDelay = 8;
				else if (nFrames < 20)
					nDelay = 10;
				else if (nFrames < 23)
					nDelay = 12;
				else if (nFrames < 26)
					nDelay = 14;
				else
					nDelay = 16;
			}
			nAttackFrame += nDelay;
			SkillsSetNodeScratchF((SKILL *)hSkill, nAttackFrame);
#line 1888
			D2WARN(nAttackFrame >= ptGame->nFrame);
		}
		break;
	}
	return nHits;
}

BOOL __fastcall SkillsWhirlwind(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	void *ptPath;
	SKILL *hSkill;
	DWORD dwFlags;
	DWORD dwMask;
	BOOL bPlayer;
	int nX;
	int nY;
	int nHits;
	int nHit;
	int i;

	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_WHIRLWIND);
	ptPath = hUnit->ptPath;
	bPlayer = hUnit->eType == UNIT_PLAYER;
	dwMask = bPlayer ? 128 : 256;
	if (!hSkill)
		return FALSE;
	nX = (int)SkillsGetNodeScratchC((void *)hSkill);
	nY = (int)SkillsGetNodeScratchD((void *)hSkill);
	dwFlags = SkillsGetNodeFlags((void *)hSkill);
	if ((dwFlags & 3) == 3)
	{
		CollisnClearPattern(UnitGetPathRoom(hUnit), nX, nY, PathGetCollisionPatternByUnit(hUnit), dwMask);
		PathSetCollisionMask(ptPath, dwMask);
		PathSetCollisionTestMask(ptPath, bPlayer ? 7177 : 15361);
		SkillsSetNodeFlags((void *)hSkill, 0);
		SUnitSetStateEndLinked(hUnit, FALSE);
		SUnitMsgSkillDone(hUnit, SKILL_WHIRLWIND);
		return TRUE;
	}
	if ((dwFlags & 1) && !SUnitIsDead(hUnit))
	{
		UnitSetAnimSequencePos(hUnit, 3);
		hUnit->nAnimLength = 1280;
		nHits = SkillsWhirlwindGetHits(ptGame, hUnit, hSkill);
		for (nHit = 0; nHit < nHits; nHit++)
		{
			hTarget = SkillsFindNext(ptGame, hUnit, SkillsGetNodeScratchE((void *)hSkill), 5, 0);
			if (!hTarget)
			{
				SkillsSetNodeScratchE((void *)hSkill, 0xFFFFFFFF);
				nHits = 0;
			}
			else
			{
				SkillsSetNodeScratchE((void *)hSkill, hTarget->dwId);
				memset(&tDamage, 0, sizeof(tDamage));
				tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_WHIRLWIND, nLevel));
				tDamage.dwDamagePercent = SkillsCalcParamOneByLevel(SKILL_WHIRLWIND, nLevel);
				SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
				SUnitDmgDeliver(ptGame, hUnit, hTarget);
				if (!StatsUnitGetValue(hTarget, 6) && !SUnitIsDead(hTarget))
					StatsUnitSetValue(hTarget, 6, 1);
			}
			dwFlags = SkillsGetNodeFlags((void *)hSkill);
			if (dwFlags & 8192)
				dwFlags &= ~8192;
			else
				dwFlags |= 8192;
			SkillsSetNodeFlags((void *)hSkill, dwFlags);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsBerserkStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	STATLIST *hList;
	int nToHit;
	int nDamage;
	int nMin;
	int nMax;
	int nEndFrame;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	nToHit = SkillsCalcToHitByLevel(SKILL_BERSERK, nLevel);
	nDamage = SkillsCalcParamOneByLevel(SKILL_BERSERK, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	tDamage.dwDamagePercent = nDamage;
	tDamage.dwFlags0 |= 64;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	nMin = (int)SkillsGetTypeParamThree(SKILL_BERSERK);
	nMax = (int)SkillsGetTypeParamFour(SKILL_BERSERK);
	nEndFrame = ptGame->nFrame + nMax - SkillsCalcCurveValue(nLevel, 0, nMax - nMin);
	hList = (STATLIST *)StatsFindListByState(hUnit, STATE_BERSERK);
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEndFrame, hUnit->eType, hUnit->dwId);
		if (!hList)
			return TRUE;
		StatsSetListState(hList, STATE_BERSERK);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList);
		StatsUnitSetActiveStateBit(hUnit, STATE_BERSERK, 1);
	}
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hUnit, 12, nEndFrame);
	StatsListSetValueB(hList, 36, SkillsGetTypeParamFive(SKILL_BERSERK));
	return TRUE;
}

BOOL __fastcall SkillsWarCry(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_WARCRY, nLevel, 0);
	return TRUE;
}

BOOL __fastcall SkillsBattleCommand(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_BATTLECOMMAND, nLevel, 0);
	SkillsBattleCommandApply(ptGame, hUnit, hUnit, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsConcentrateStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	STATLIST *hList;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.dwDamagePercent = SkillsCalcParamOneByLevel(SKILL_CONCENTRATE, nLevel);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_CONCENTRATE, nLevel));
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	if (!StatsFindListByState(hUnit, STATE_CONCENTRATE))
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 4, 0, hUnit->eType, hUnit->dwId);
		if (hList)
		{
			StatsUnitLinkList(hUnit, hList);
			StatsSetListState(hList, STATE_CONCENTRATE);
			StatsUnitSetActiveStateBit(hUnit, STATE_CONCENTRATE, 1);
			StatsSetListRemoveCallback(hList, MissModeStateEnd);   /* FIT: names MissModeStateEnd, the right function is SkillsConcentrateEnd */
			StatsListSetValueB(hList, 171, SkillsCalcParamThreeByLevel(SKILL_CONCENTRATE, nLevel));
		}
	}
	return TRUE;
}



BOOL __fastcall SkillsConcentrate(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE *ptHeld;
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (!ptHeld)
		return TRUE;
	if (ptHeld->wFlags & 1)
		UnitAddAnimOverlay(hTarget, 54, 0);
	return SkillsUseHit(ptGame, hUnit, nLevel);
}

BOOL __fastcall SkillsBarStart(GAME *ptGame, UNIT *hUnit, int nSkillId  , int nLevel)
{
#line 2220
	D2ASSERT(nSkillId >= SKILL_BARBARIAN_START);
#line 2221
	D2ASSERT(nSkillId - SKILL_BARBARIAN_START < NUM_BARBARIAN_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_BARBARIAN_START].pfnStart) {
#line 2228
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nSkillId - SKILL_BARBARIAN_START].pfnStart),
			"sgptSkillChart[nSkillId - SKILL_BARBARIAN_START].pfnStart");
		if (sgptSkillChart[nSkillId - SKILL_BARBARIAN_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(ptGame, hUnit);
		else
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsBarUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	MISSILESTXT *ptMissilesTxt;
	int nBarSkillId;

	nBarSkillId = nSkillId - SKILL_BARBARIAN_START;
#line 2250
	D2ASSERT(nBarSkillId >= 0);
#line 2251
	D2ASSERT(nBarSkillId < NUM_BARBARIAN_SKILLS);
	if (sgptSkillChart[nBarSkillId].pfnUse)
	{
#line 2254
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nBarSkillId].pfnUse),
			"sgptSkillChart[nBarSkillId].pfnUse");
		if (sgptSkillChart[nBarSkillId].pfnUse(ptGame, hUnit, nLevel)) {
			if (!sgptSkillChart[nBarSkillId].pfnStart)
				SkillsUseMana(ptGame, hUnit);
		} else
			return FALSE;
	}
	if (sgptSkillChart[nBarSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptMissilesTxt = (MISSILESTXT *)MissileTblsGetMissile(sgptSkillChart[nBarSkillId].nMissile);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nBarSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptMissilesTxt->Qty);
		if (!sgptSkillChart[nBarSkillId].pfnStart)
			SkillsUseMana(ptGame, hUnit);
	}
	return TRUE;
}
