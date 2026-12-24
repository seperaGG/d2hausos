#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillNec.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../GUILDS/Guilds.h"
#include "../ITEMS/ItemMode.h"
#include "../MISSILES/Missiles.h"
#include "../MISSILES/MissMode.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlayerPets.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillAma.h"
#include "SkillMonst.h"
#include "SkillNec.h"
#include "Skills.h"
#include "SkillCurse.h"

#define PLRCLASS_PALADIN		3
#define SKILL_NECROMANCER_START	66
#define NUM_NECROMANCER_SKILLS	30
#define STATE_BONEARMOR			14
#define STATE_IRONGOLEM			36
#define STATE_IRONMAIDEN		55
#define STATE_LIFETAP			58
#define UNIT_ITEM				4
#define UNIT_STATE_UNINTERRUPTABLE	54
#define STATE_REVIVE			96
#define NUM_SKELETON_LOOKS		11

static inline int SkillsNecCurseLength(GAME *ptGame, int nLength)
{
	MONDIFFICULTYTXT *ptDifficultyLevel;
	BYTE bDifficulty;

	bDifficulty = ptGame->bDifficultyLevel;
	ptDifficultyLevel = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(bDifficulty);
#line 27
	D2ASSERT(ptDifficultyLevel->nMonsterAICurseDivisor);
	return nLength / ptDifficultyLevel->nMonsterAICurseDivisor;
}


BOOL __fastcall SkillsMonstValidTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	MONSTATSTXT *ptMonStats;
	struct MONSTERUNIQUE *ptUnique;
	DWORD dwFlags;

	if (!hTarget)
		return FALSE;
	if (hTarget->eType == UNIT_MONSTER)
	{
		ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId);
		if (!ptMonStats->bModeW)
			return FALSE;
		ptUnique = ((MONSTERDATA *)hTarget->uTypeData)->ptUnique;
		if (MonsterUniqueGetField18(ptUnique))
			return FALSE;
	}
	dwFlags = hTarget->dwFlags0;
	if (!(dwFlags & 4))
		return FALSE;
	if (!(dwFlags & 8))
		return FALSE;
	if (!(dwFlags & 2))
		return FALSE;
	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return FALSE;
	if (SUnitIsDead(hTarget))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsTeeth(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nCount;
	int nX;
	int nY;
	int nDX;
	int nDY;

	nCount = SkillsCalcParamOneByLevel(SKILL_TEETH, nLevel);
	hUnit->dwFlags0 |= 64;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nDX = nX - (int)UnitGetX(hUnit);
	nDY = nY - (int)UnitGetY(hUnit);
	SkillsStepLengthen(&nDX, &nDY);
	SkillsStepTurn(&nDX, &nDY);
	nX += -(nDX * nCount / 2);
	nY += -(nDY * nCount / 2);
	for (; nCount > 0; nCount--)
	{
		SkillsCreateMissile(ptGame, MISSILE_TEETH, hUnit, nLevel, 0, 0, nX, nY, 0);
		nX += nDX;
		nY += nDY;
	}
	return TRUE;
}

BOOL __fastcall SkillsPoisonNova(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_POISONNOVA, nLevel, MissileTblsGetVel(MISSILE_POISONNOVA));
	return TRUE;
}


BOOL __fastcall SkillsExplodeCorpse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkillId, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	MONSTATSTXT *ptMonStats;
	UNIT *hMissile;
	int nMaxLife;
	int nMin;
	int nRange;
	int nDamage;
	int nX;
	int nY;
	int nParam;
	int nRadius;
	int nRadius2;
	int nTargetLevel;
	int nUnitLevel;
	int i;

	if (!hTarget || !SkillsUnitTestGuardB(hTarget))
		return FALSE;
	ptSkill = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
	nMaxLife = StatsUnitGetBaseValue(hTarget, 7);
	if (hTarget->eType == UNIT_MONSTER)
	{
		ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId);
		if (ptMonStats)
			nMaxLife = (ptMonStats->MaxHP[ptGame->bDifficultyLevel] + ptMonStats->anMinHP[ptGame->bDifficultyLevel]) << 7;
	}
	nMin = ptSkill->Param[0] * nMaxLife / 100;
	nRange = ptSkill->Param[1] * nMaxLife / 100 - nMin;
	nDamage = (nRange ? (int)SeedRand(&hTarget->tSeed, nRange) : 0) + nMin;
	nX = (int)UnitGetX(hTarget);
	nY = (int)UnitGetY(hTarget);
	nParam = SkillsCalcParamThreeByLevel(nSkillId, nLevel);
	nTargetLevel = StatsUnitGetValue(hTarget, 12);
	nUnitLevel = StatsUnitGetValue(hUnit, 12);
	nRadius = nParam / 2;
	nRadius2 = (nParam + 1) / 2;
	if (nTargetLevel && nUnitLevel < nTargetLevel)
		nDamage = nUnitLevel * nDamage / nTargetLevel;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = (nDamage + 1) / 4;
	tDamage.nFireDamage = (nDamage + 1) / 4;
	hMissile = SkillsCreateMissileAt(ptGame, hUnit, (DWORD)nLevel, MISSILE_CORPSEEXPLOSION, nX, nY);
	if (!hMissile)
		return FALSE;
	SUnitDmgSplash(ptGame, hMissile, nX, nY, nRadius2, &tDamage, FALSE, FALSE, NULL, 0);
	SUnitDmgSplash(ptGame, hMissile, nX, nY, nRadius, &tDamage, FALSE, FALSE, NULL, 0);
	MissModeCollide(ptGame, hMissile, NULL, FALSE);
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hTarget), 1, hTarget->dwId);
	SUnitFree(ptGame, hTarget);
	return TRUE;
}

BOOL __fastcall SkillsCorpseExplosion(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	return SkillsExplodeCorpse(ptGame, hUnit, hTarget, SKILL_CORPSE_EXPLOSION, nLevel);
}

BOOL __fastcall SkillsBoneArmor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	STATLIST *hList;
	int nAbsorb;

	nAbsorb = SkillsCalcParamOneByLevel(SKILL_BONE_ARMOR, nLevel) << 8;
	hUnit->dwFlags0 |= 64;
	UnitRoomAddToChangedList(hUnit);
	hList = (STATLIST *)StatsFindListByState(hUnit, STATE_BONEARMOR);
	if (!hList)
	{
		StatsUnitSetActiveStateBit(hUnit, STATE_BONEARMOR, 1);
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hUnit->eType, hUnit->dwId);
		StatsSetListState(hList, STATE_BONEARMOR);
		StatsListSetValueB(hList, 132, nAbsorb);
		StatsListSetValueB(hList, 133, nAbsorb);
		StatsUnitLinkList(hUnit, hList);
		return TRUE;
	}
	StatsUnitSetActiveStateValue(hUnit, STATE_BONEARMOR, 1);
	StatsListSetValueB(hList, 132, nAbsorb);
	StatsListSetValueB(hList, 133, nAbsorb);
	return TRUE;
}

void __fastcall SkillsBoneArmorAbsorb(UNIT *hUnit, DAMAGE *ptDamage)
{
	STATLIST *hList;
	int nAbsorb;

	hList = (STATLIST *)StatsFindListByState(hUnit, STATE_BONEARMOR);
#line 286
	D2WARN(hList);
	nAbsorb = (int)StatsListGetValueA(hList, 132);
	if (nAbsorb)
	{
		if (nAbsorb <= ptDamage->nPhysicalDamage)
		{
			ptDamage->nPhysicalDamage -= nAbsorb;
			nAbsorb = 0;
		}
		else
		{
			nAbsorb -= ptDamage->nPhysicalDamage;
			ptDamage->nPhysicalDamage = 0;
		}
		StatsListSetValueB(hList, 132, nAbsorb);
		if (nAbsorb)
		{
			StatsUnitSetActiveStateValue(hUnit, STATE_BONEARMOR, 1);
			return;
		}
	}
	StatsUnitSetActiveStateBit(hUnit, STATE_BONEARMOR, 0);
	StatsUnitUnlinkList(hUnit, hList);
	StatsListFree(hList);
}

BOOL __fastcall SkillsClayGolem(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsNecGolem(ptGame, hUnit, nLevel, SKILL_CLAY_GOLEM);
}

BOOL __fastcall SkillsNecGolem(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkillId)
{
	SKILLSUMMON tSummon;
	UNIT *hGolem;
	UNIT *hTarget;
	UNIT *hItem;
	DWORD dwClass;
	STATLIST *hList;
	SKILL *hSkill;
	BYTE bLoc;

	BOOL fRet;
	int nResult;
	int nPercent;
	int nLife;
	int nValue;
	int nSkillLevel;
	int i;

	switch (nSkillId)
	{
	case SKILL_CLAY_GOLEM:
		dwClass = MONSTER_CLAYGOLEM;
		break;
	case SKILL_BLOODGOLEM:
		dwClass = MONSTER_BLOODGOLEM;
		break;
	case SKILL_IRONGOLEM:
		dwClass = MONSTER_IRONGOLEM;
		break;
	case SKILL_FIREGOLEM:
		dwClass = MONSTER_FIREGOLEM;
		break;
	default:
		return FALSE;
	}
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = dwClass;
	tSummon.dwAiKind = 7;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 3;
	if (nSkillId == SKILL_IRONGOLEM)
	{
		tSummon.dwFlags = 1;
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			tSummon.nX = (int)UnitGetX(hTarget);
			tSummon.nY = (int)UnitGetY(hTarget);
		}
		else
		{
			tSummon.nX = (int)UnitGetX(hUnit);
			tSummon.nY = (int)UnitGetY(hUnit);
		}
	}
	hGolem = SkillsSummon(ptGame, &tSummon);
	if (!hGolem)
		return FALSE;
	StatsUnitSetValue(hGolem, 12, StatsUnitGetValue(hUnit, 12));
	switch (nSkillId)
	{
	case SKILL_CLAY_GOLEM:
		nSkillLevel = nLevel - 1;
		nValue = (int)SkillsGetTypeParamOne(SKILL_CLAY_GOLEM) * nSkillLevel + 100;
		nLife = StatsUnitCalcMaxHp(hGolem) * nValue / 100;
		StatsUnitSetValue(hGolem, 7, nLife);
		StatsUnitSetValue(hGolem, 6, nLife);
		StatsUnitSetValue(hGolem, 25, SkillsGetTypeParamTwo(SKILL_CLAY_GOLEM) * nSkillLevel);
		StatsUnitSetValue(hGolem, 74, 0);
		break;
	case SKILL_BLOODGOLEM:
		StatsUnitSetValue(hGolem, 25, SkillsGetTypeParamFour(SKILL_BLOODGOLEM) * (nLevel - 1));
		break;
	case SKILL_IRONGOLEM:
		hItem = SUnitGetTarget(ptGame, hUnit);
		if (hItem && hItem->eType == UNIT_ITEM && ITEMSTestTypeBitfieldSecondBit(hItem->dwClassId) && hItem->dwMode == 3)
		{ BYTE bLoc2;
			DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hItem), hItem->eType, hItem->dwId);
			UnitClearCollision(hItem);
			UnitRoomRemoveUnit(hItem);
			ITEMSGetTypeBodyLocs(hItem, &bLoc, &bLoc2);
			UnitSetMode(hItem, 4);
			fRet = ITEMSModeEquipCursorItem(ptGame, hGolem, hItem->dwId, bLoc, TRUE, &nResult);
#line 468
			D2ASSERT(fRet);
		}
		if (nLevel > 1)
		{
			StatsUnitSetActiveStateBit(hGolem, STATE_IRONGOLEM, 1);
			hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hGolem->eType, hGolem->dwId);
			StatsSetListState(hList, STATE_IRONGOLEM);
			StatsListSetValueB(hList, 131, nLevel - 1);
			StatsUnitLinkList(hGolem, hList);
		}
		break;
	case SKILL_FIREGOLEM:
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hGolem->eType, hGolem->dwId);
		if (hList)
		{
			StatsListSetValueA(hList, 39, 100 - (DWORD)SkillsCalcCurveParamOne(nLevel, SKILL_FIREGOLEM));
			StatsListSetValueA(hList, 142, 100);
			StatsUnitLinkList(hGolem, hList);
		}
		nValue = SkillsCalcParamFiveByLevel(SKILL_FIREGOLEM, nLevel);
		if (nValue > 20)
			nValue = 20;
		SkillsSetLevel(hGolem, SKILL_HOLY_FIRE, (DWORD)nValue, 1);
		SkillsSetCurrent(hGolem, FALSE, SKILL_HOLY_FIRE, -1);
		UnitAddAnimOverlay(hGolem, 164, 0);
		break;
	}
	nSkillLevel = (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_SUMMON_RESIST), 1);
	if (nSkillLevel)
	{
		nValue = SkillsCalcCurveParamOne(nSkillLevel, SKILL_SUMMON_RESIST);
		hList = (STATLIST *)StatsAllocList(hUnit->pMemPool, 0, 0, hGolem->eType, hGolem->dwId);
		if (hList)
		{
			StatsUnitLinkList(hGolem, hList);
			if (hGolem->dwClassId != MONSTER_FIREGOLEM)
				StatsListSetValueB(hList, 39, nValue);
			StatsListSetValueB(hList, 41, nValue);
			StatsListSetValueB(hList, 43, nValue);
			StatsListSetValueB(hList, 45, nValue);
		}
	}
	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_GOLEM_MASTERY);
	if (hSkill)
	{
		nSkillLevel = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1);
		if (nSkillLevel)
		{
			nLife = StatsUnitCalcMaxHp(hGolem);
			nLife += (int)SkillsGetTypeParamOne(SKILL_GOLEM_MASTERY) * nLife * nSkillLevel / 100;
			StatsUnitSetValue(hGolem, 7, nLife);
			StatsUnitSetValue(hGolem, 6, nLife);
			nValue = SkillsCalcCurveParamThree(nSkillLevel, SKILL_GOLEM_MASTERY);
			hList = (STATLIST *)StatsAllocList(hUnit->pMemPool, 0, 0, UNIT_MONSTER, hGolem->dwId);
			if (hList)
			{
				StatsUnitLinkList(hGolem, hList);
				StatsListSetValueB(hList, 67, nValue);
			}
		}
	}
	SCmdSendLife(SUnitGetClient(hUnit), hGolem);
	TargetsAddToList(ptGame, hGolem, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsBloodGolem(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsNecGolem(ptGame, hUnit, nLevel, SKILL_BLOODGOLEM);
}

BOOL __fastcall SkillsIronGolemStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	if (hTarget->eType != UNIT_ITEM)
		return FALSE;
	if (!ITEMSTestTypeBitfieldSecondBit(hTarget->dwClassId))
		return FALSE;
#line 647
	if (!ITEMSDataTestFlagsDebug(hTarget, 16, __LINE__, D2_THIS_FILE))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsIronGolem(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	if (!SkillsIronGolemStart(ptGame, hUnit, nLevel))
		return FALSE;
	return SkillsNecGolem(ptGame, hUnit, nLevel, SKILL_IRONGOLEM);
}

static __inline void SkillsNecPaladinPenalty(GAME *ptGame, UNIT *hUnit)
{
	DAMAGE tDamage;
	int nMax;
	int i;

	if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == PLRCLASS_PALADIN)
	{
		nMax = StatsUnitCalcMaxHp(hUnit);
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.dwFlags0 |= 4096;
		tDamage.wFlags |= 4;
		tDamage.nPhysicalDamage = nMax / 8;
		tDamage.nTotalDamage = nMax / 8;
		SUnitDmgApply(ptGame, hUnit, hUnit, FALSE, &tDamage);
		SUnitDmgReact(ptGame, hUnit, hUnit, &tDamage);
	}
}

BOOL __fastcall SkillsFireGolem(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsNecGolem(ptGame, hUnit, nLevel, SKILL_FIREGOLEM);
}

BOOL __fastcall SkillsReviveStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && hTarget->eType == UNIT_MONSTER && MonsterUnitGetTypeLocalIndex(hTarget) != MONSTER_SANDLEAPER && (!hTarget->dwMode || hTarget->dwMode == 12) && SkillsUnitTestGuardF(hTarget, 0) && SkillsCanBeAffected(hTarget, 7))
		return TRUE;
	return FALSE;
}

#define NUM_DIFFICULTY_LEVELS	3
BOOL __fastcall SkillsRevive(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MONMODECHANGE tReq;
	COLPOINT tPoint;
	UNIT *hTarget;
	UNIT *hOwner;
	GAMEROOM *hRoom;
	STATLIST *hList;
	BOOL fRet;
	int nLife;
	int nUnitLevel;
	int nTargetLevel;
	MONSTATSTXT *ptStats;
	int nMin;
	int nRange;
	int nRoll;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if ((BOOL)(!hTarget || hTarget->eType != UNIT_MONSTER || MonsterUnitGetTypeLocalIndex(hTarget) == MONSTER_SANDLEAPER || (hTarget->dwMode && hTarget->dwMode != 12) || !SkillsUnitTestGuardF(hTarget, 0) || !SkillsCanBeAffected(hTarget, 7)))
		return FALSE;
	SkillsNecPaladinPenalty(ptGame, hUnit);
	CollisnClearPattern((GAMEROOM *)UnitGetPathRoom(hTarget), (int)UnitGetX(hTarget), (int)UnitGetY(hTarget), PathGetCollisionPatternByUnit(hTarget), 32768);
	hTarget->dwFlags0 |= 67239950;
	MonsterRestartAi(ptGame, hTarget);
	memset(&tReq, 0, sizeof(tReq));
	MonsterModeInit(hTarget, 1, &tReq);
	MonsterModeSet(ptGame, &tReq, TRUE);
	tPoint.nX = (int)UnitGetX(hTarget);
	tPoint.nY = (int)UnitGetY(hTarget);
	hRoom = (GAMEROOM *)CollisnFindSpawnPointNear((GAMEROOM *)UnitGetPathRoom(hTarget), &tPoint, UnitGetSizeX(hTarget), 15361, 1);
	hOwner = AiGetOwner(hTarget);
	if (hOwner && hOwner->eType == UNIT_MONSTER)
	{
		if (hOwner == hTarget)
			AiFreeMinions(hTarget);
		else
			AiRemoveFromOwner(hTarget);
	}
	hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hTarget->eType, hTarget->dwId);
	if (hList)
	{
		StatsListSetValueB(hList, 67, SkillsGetTypeParamFive(SKILL_REVIVE));
		StatsUnitLinkList(hTarget, hList);
	}
	EventRemoveByType(ptGame, hTarget, 8);
	if (UnitGetRightSkill(hTarget))
		SkillsCacheRightSkill(hTarget, 0, (DWORD)-1);
	fRet = SUnitMoveToRoom(ptGame, hTarget, hRoom, tPoint.nX, tPoint.nY, FALSE, FALSE);
#line 795
	D2ASSERT(fRet);
	ptStats = ((MONSTERDATA *)hTarget->uTypeData)->ptMonStats;
#line 856
	D2ASSERT(ptStats);
	D2ASSERT(ptGame->bDifficultyLevel >= 0 && ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	nMin = ptStats->anMinHP[ptGame->bDifficultyLevel] << 8;
	nRange = (ptStats->MaxHP[ptGame->bDifficultyLevel] << 8) - nMin + 1;
	if (nRange)
		nRoll = (int)SeedRand(&hTarget->tSeed, nRange);
	else
		nRoll = 0;
	nLife = nMin + nRoll;
	nLife += (int)SkillsGetTypeParamOne(SKILL_REVIVE) * nLife / 100;
	nLife += ((int)SkillsGetTypeParamOne(SKILL_SKELETON_MASTERY) * nLevel) << 8;
	StatsUnitSetValue(hTarget, 6, nLife);
	StatsUnitSetValue(hTarget, 7, nLife);
	nUnitLevel = StatsUnitGetValue(hUnit, 12);
	nTargetLevel = StatsUnitGetValue(hTarget, 12);
	if (nTargetLevel && nUnitLevel < nTargetLevel)
	{
		nLife = nUnitLevel * nLife / nTargetLevel;
		if (nLife <= 0)
			nLife = 1;
		StatsUnitSetValue(hTarget, 6, nLife);
		StatsUnitSetValue(hTarget, 7, nLife);
		StatsUnitSetValue(hTarget, 12, nUnitLevel);
	}
	StatsUnitSetValue(hTarget, 25, SkillsGetTypeParamTwo(SKILL_SKELETON_MASTERY) * nLevel + 100);
	AiSetOwner(ptGame, hTarget, hUnit->dwId, hUnit->eType, FALSE, FALSE);
	AiSetUnitRef(hTarget, hUnit);
	EventRemoveByType(ptGame, hTarget, 2);
	EventAdd(ptGame, hTarget, 2, ptGame->nFrame + 15);
	SUnitSetAlignment(hTarget, 0, FALSE);
	MonsterAIClearTargetCmd(hTarget);
	hTarget->dwFlags0 |= 0x80000000;
	StatsUnitSetActiveStateBit(hTarget, STATE_REVIVE, 1);
	MonsterUniqueAddMod(ptGame, hTarget, 21, FALSE);
	EventAdd(ptGame, hTarget, 7, SkillsCalcParamThreeByLevel(SKILL_REVIVE, nLevel) + ptGame->nFrame);
	PathResetCollisionPattern(hTarget);
	PlayerPetsAdd(ptGame, hUnit, hTarget, 6);
	TargetsAddToList(ptGame, hTarget, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsRaiseStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsUnitTestGuardF(SUnitGetTarget(ptGame, hUnit), 0);
}

BOOL __fastcall SkillsRaise(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hTarget;
	UNIT *hPet;
	SKILL *hSkill;
	DWORD dwClass;
	STATLIST *hList;
	BOOL bShield;
	int nKind;
	int nX;
	int nY;
	int nMastery;
	int nLife;
	int nChance;
	int nSkillLevel;
	int nValue;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsUnitTestGuardF(hTarget, 0))
		return FALSE;
	SkillsNecPaladinPenalty(ptGame, hUnit);
	switch (SkillsGetNodeType(hSkill))
	{
	case SKILL_RAISESKELETON:
		dwClass = MONSTER_NECROSKELETON;
		nKind = 4;
		break;
	case SKILL_RAISESKELETONMAGE:
		dwClass = MONSTER_NECROMAGE;
		nKind = 5;
		break;
	default:
		return FALSE;
	}
	nX = (int)UnitGetX(hTarget);
	nY = (int)UnitGetY(hTarget);
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hTarget), 1, hTarget->dwId);
	SUnitFree(ptGame, hTarget);
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 1;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = dwClass;
	tSummon.dwAiKind = 7;
	tSummon.dwMode = 8;
	tSummon.nX = nX;
	tSummon.nY = nY;
	tSummon.dwPetType = (DWORD)nKind;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet)
	{
		switch (dwClass)
		{
		case MONSTER_NECROSKELETON:
			hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_SKELETON_MASTERY);
			bShield = FALSE;
			nMastery = 1;
			if (hSkill)
				nMastery = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1);
			StatsUnitSetValue(hPet, 12, StatsUnitGetValue(hUnit, 12));
			StatsUnitSetValue(hPet, 74, 0);
			StatsUnitSetValue(hPet, 67, 200);
			nLife = StatsUnitGetValue(hPet, 6);
			nLife += ((int)SkillsGetTypeParamOne(SKILL_SKELETON_MASTERY) * nMastery) << 8;
			StatsUnitSetValue(hPet, 6, nLife);
			StatsUnitSetValue(hPet, 7, nLife);
			if (nLevel > 2)
			{
				nChance = (int)SkillsGetTypeParamOne(SKILL_RAISESKELETON);
				if ((int)SeedRand(&hUnit->tSeed, 100) < nChance)
					bShield = TRUE;
			}
			SkillsNecSkeletonLook(hUnit, hPet, nMastery, bShield, FALSE);
			break;
		case MONSTER_NECROMAGE:
			hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_SKELETON_MASTERY);
			nMastery = 0;
			if (hSkill)
				nMastery = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1);
			StatsUnitSetValue(hPet, 12, StatsUnitGetValue(hUnit, 12));
			StatsUnitSetValue(hPet, 74, 0);
			SkillsNecSkeletonLook(hUnit, hPet, nMastery, FALSE, TRUE);
			break;
		}
		nSkillLevel = (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_SUMMON_RESIST), 1);
		if (nSkillLevel)
		{
			nValue = SkillsCalcCurveParamOne(nSkillLevel, SKILL_SUMMON_RESIST);
			hList = (STATLIST *)StatsAllocList(hUnit->pMemPool, 0, 0, hPet->eType, hPet->dwId);
			if (hList)
			{
				StatsUnitLinkList(hPet, hList);
				if (hPet->dwClassId != MONSTER_FIREGOLEM)
					StatsListSetValueB(hList, 39, nValue);
				StatsListSetValueB(hList, 41, nValue);
				StatsListSetValueB(hList, 43, nValue);
				StatsListSetValueB(hList, 45, nValue);
			} }
		TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
		return TRUE; }
	return FALSE;
}

static BYTE sgabSkeletonLooks[NUM_SKELETON_LOOKS][9] =
{
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 0, 0, 0, 0, 0, 0, 0, 0 },
	{ 0, 1, 0, 0, 0, 0, 0, 0, 1 },
	{ 0, 1, 0, 0, 0, 0, 0, 1, 1 },
	{ 1, 1, 0, 0, 0, 0, 1, 1, 2 },
	{ 1, 1, 0, 0, 0, 0, 1, 1, 2 },
	{ 1, 1, 1, 0, 0, 1, 1, 1, 3 },
	{ 2, 2, 1, 0, 0, 1, 1, 1, 3 },
	{ 2, 2, 1, 0, 0, 1, 1, 2, 4 },
	{ 2, 3, 1, 0, 0, 1, 2, 2, 4 },
	{ 2, 3, 1, 0, 0, 1, 2, 2, 4 },
};

void __fastcall SkillsNecSkeletonLook(UNIT *hOwner, UNIT *hPet, int nMastery, BOOL bShield, BOOL bMage)
{
	int nRand;

	nRand = (int)(SeedNext(&hOwner->tSeed) & 3);
	if (nMastery > 10)
		nMastery = 10;
	hPet->abComponentVariations[0] = sgabSkeletonLooks[nMastery][0];
	hPet->abComponentVariations[1] = sgabSkeletonLooks[nMastery][2];
	hPet->abComponentVariations[8] = sgabSkeletonLooks[nMastery][3];
	hPet->abComponentVariations[9] = sgabSkeletonLooks[nMastery][4];
	hPet->abComponentVariations[2] = sgabSkeletonLooks[nMastery][5];
	hPet->abComponentVariations[3] = sgabSkeletonLooks[nMastery][6];
	hPet->abComponentVariations[4] = sgabSkeletonLooks[nMastery][7];
	if (bShield)
		hPet->abComponentVariations[7] = sgabSkeletonLooks[nMastery][1];
	if (bMage)
	{
		hPet->abComponentVariations[11] = (BYTE)nRand;
		hPet->abComponentVariations[12] = (BYTE)nRand;
		AiSetParams(((MONSTERDATA *)hPet->uTypeData)->ptAi, 1, nRand + 208, -666);
		return;
	}
	hPet->abComponentVariations[5] = sgabSkeletonLooks[nMastery][8];
}

BOOL __fastcall SkillsAmplifyDamage(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCurseArea(ptGame, 3, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_NECROMANCER_START, nLevel), SkillsAmplifyDamageCurse);
	return TRUE;
}

void __fastcall SkillsAmplifyDamageCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTATE tState;
	int i;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	if (StatsUnitGetValue(hTarget, 36) >= 100)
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

void __fastcall SkillsDimVisionEnd(UNIT *hUnit, DWORD dwState)
{
	GAME *ptGame;

	ptGame = SUnitGetGame(hUnit);
#line 1230
	D2WARN(!StatsGetState (hUnit, UNIT_STATE_UNINTERRUPTABLE));
	AiThinkSet(ptGame, hUnit, ((MONSTERDATA *)hUnit->uTypeData)->ptAi, 0);
	SkillsStateRemove(hUnit, dwState);
}

void __fastcall SkillsDimVisionCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTATE tState;
	int nLength;
	int i;

	if (hTarget->eType != UNIT_MONSTER)
		return;
	if (StatsUnitGetAlignment(hTarget) == 1)
		return;
	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return;
	if (SUnitIsDead(hTarget))
		return;
	if (!SkillsCanBeAffected(hTarget, 10))
		return;
	nLength = SkillsNecCurseLength(ptGame, SkillsCalcParamThreeByLevel(SKILL_DIM_VISION, nLevel));
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = SKILL_DIM_VISION;
	tState.nLevel = nLevel;
	tState.nDuration = nLength;
	tState.dwStatId = 0xFFFFFFFF;
	tState.nStatValue = 0;
	tState.dwState = 23;
	tState.pfnRemove = (DWORD)SkillsDimVisionEnd;
	SkillsSetState(&tState);
	AiThinkSet(ptGame, hTarget, ((MONSTERDATA *)hTarget->uTypeData)->ptAi, 10);
}

BOOL __fastcall SkillsDimVision(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCurseArea(ptGame, 2, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_DIM_VISION, nLevel), SkillsDimVisionCurse);
	return TRUE;
}

BOOL __fastcall SkillsWeaken(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCurseArea(ptGame, 3, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_WEAKEN, nLevel), SkillsWeakenCurse);
	return TRUE;
}



BOOL __fastcall SkillsIronMaiden(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCurseArea(ptGame, 3, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_IRON_MAIDEN, nLevel), SkillsIronMaidenCurse);
	return TRUE;
}

void __fastcall SkillsIronMaidenCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	SkillsSetCurseState(hUnit, hTarget, SKILL_IRON_MAIDEN, nLevel, 129, nLevel, STATE_IRONMAIDEN);
}



BOOL __fastcall SkillsTerror(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCurseArea(ptGame, 3, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_TERROR, nLevel), SkillsTerrorCurse);
	return TRUE;
}

void __fastcall SkillsTerrorCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	int nLength;
	int nValue;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	if (hTarget->eType != UNIT_MONSTER)
		return;
	MonsterScare(ptGame, hUnit, hTarget, SKILL_TERROR, (DWORD)SkillsCalcParamFiveByLevel(SKILL_TERROR, nLevel), SkillsCalcParamThreeByLevel(SKILL_TERROR, nLevel));
}

BOOL __fastcall SkillsAttractStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *hSkill;

	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_ATTRACT);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if ((BOOL)(!hTarget || StatsUnitGetAlignment(hTarget) != 2 || !SkillsCanBeAffected(hTarget, 19) || SUnitIsDead(hTarget) || !SUnitIsHostile(ptGame, hUnit, hTarget)))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, hTarget->eType);
	SkillsSetNodeScratchD(hSkill, hTarget->dwId);
	return TRUE;
}

BOOL __fastcall SkillsAttract(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	UNIT *hTarget;
	UNIT *hOwner;
	SKILL *hSkill;
	DWORD dwId;
	int nLength;
	int i;

	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_ATTRACT);
	dwId = SkillsGetNodeScratchD(hSkill) & 65535;
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchC(hSkill), dwId);
	if ((BOOL)(!hTarget || StatsUnitGetAlignment(hTarget) != 2 || !SkillsCanBeAffected(hTarget, 19) || SUnitIsDead(hTarget) || !SUnitIsHostile(ptGame, hUnit, hTarget)))
		return FALSE;
	SUnitSetAlignment(hTarget, 1, TRUE);
	TargetsAddToFurtherList(ptGame, hTarget, 0, 9);
	hOwner = AiGetOwner(hTarget);
	if (hOwner && hOwner->eType == UNIT_MONSTER)
	{
		if (hOwner == hTarget)
			AiFreeMinions(hTarget);
		else
			AiRemoveFromOwner(hTarget);
	}
	SkillsCurseArea(ptGame, 2, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_ATTRACT, nLevel), SkillsAttractCurse);
	nLength = SkillsNecCurseLength(ptGame, SkillsCalcParamThreeByLevel(SKILL_ATTRACT, nLevel));
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = SKILL_ATTRACT;
	tState.nLevel = nLevel;
	tState.nDuration = nLength;
	tState.dwStatId = 0xFFFFFFFF;
	tState.dwState = 57;
	tState.pfnRemove = (DWORD)SkillsAttractEnd;
	SkillsSetState(&tState);
	return TRUE;
}

void __fastcall SkillsAttractCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILL *hSkill;
	DWORD dwType;
	DWORD dwId;
	int nLength;

	hSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_ATTRACT);
	if (!hTarget || StatsUnitGetAlignment(hTarget) != 2 || !SkillsCanBeAffected(hTarget, 19) || SUnitIsDead(hTarget) || !SUnitIsHostile(ptGame, hUnit, hTarget))
		return;
	dwType = SkillsGetNodeScratchC(hSkill);
	dwId = SkillsGetNodeScratchD(hSkill);
	if (hTarget->eType == dwType && hTarget->dwId == dwId)
		return;
	nLength = SkillsNecCurseLength(ptGame, SkillsCalcParamThreeByLevel(SKILL_ATTRACT, nLevel));
	if (!dwType) MonsterAISetTargetCmd(hTarget, 1, dwId); else MonsterAISetTargetCmd(hTarget, 2, dwId);
	EventAdd(ptGame, hTarget, 10, ptGame->nFrame + nLength);
}

BOOL __fastcall SkillsLifeTap(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCurseArea(ptGame, 3, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_LIFE_TAP, nLevel), SkillsLifeTapCurse);
	return TRUE;
}

void __fastcall SkillsLifeTapCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	SkillsSetCurseState(hUnit, hTarget, SKILL_LIFE_TAP, nLevel, 130, nLevel, STATE_LIFETAP);
}

BOOL __fastcall SkillsConfuse(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCurseArea(ptGame, 2, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_CONFUSE, nLevel), SkillsConfuseCurse);
	return TRUE;
}

void __fastcall SkillsConfuseCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTATE tState;
	STATLIST *hList;
	int nLength;
	int i;

	if (hTarget->eType != UNIT_MONSTER)
		return;
	if (StatsUnitGetAlignment(hTarget) == 1)
		return;
	if (StatsUnitGetAlignment(hTarget) != 2)
		return;
	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return;
	if (SUnitIsDead(hTarget))
		return;
	if (!SkillsCanBeAffected(hTarget, 11))
		return;
	nLength = SkillsNecCurseLength(ptGame, SkillsCalcParamThreeByLevel(SKILL_CONFUSE, nLevel));
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = SKILL_CONFUSE;
	tState.nLevel = nLevel;
	tState.nDuration = nLength;
	tState.dwStatId = 0xFFFFFFFF;
	tState.dwState = 59;
	tState.pfnRemove = 0;
	hList = (STATLIST *)SkillsSetState(&tState);
	if (hList)
	{
		SUnitSetAlignment(hTarget, 1, TRUE);
		StatsSetListRemoveCallback(hList, SkillsAttractEnd);   /* FIT: names SkillsAttractEnd, the right function is SkillsConfuseEnd */
		TargetsAddToFurtherList(ptGame, hTarget, 0, 9);
	}
	MonsterAISetTargetCmd(hTarget, 3, 0);
	EventAdd(ptGame, hTarget, 10, ptGame->nFrame + nLength);
}

void __fastcall SkillsAttractEnd(UNIT *hUnit, DWORD dwState)
{
	SUnitSetAlignment(hUnit, 2, TRUE);
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	TargetsRemove(SUnitGetGame(hUnit), hUnit);
}

BOOL __fastcall SkillsDecrepify(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCurseArea(ptGame, 3, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_DECREPIFY, nLevel), SkillsDecrepifyCurse);
	return TRUE;
}

BOOL __fastcall SkillsLowerResist(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCurseArea(ptGame, 3, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_LOWER_RESIST, nLevel), SkillsLowerResistCurse);
	return TRUE;
}

void __fastcall SkillsLowerResistCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTATE tData;
	void *hList;
	int nResist;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	nResist = -SkillsCalcCurveParamFive(nLevel, SKILL_LOWER_RESIST);
	memset(&tData, 0, sizeof(tData));
	tData.hSource = hUnit;
	tData.hTarget = hTarget;
	tData.nSkill = SKILL_LOWER_RESIST;
	tData.nLevel = nLevel;
	tData.nDuration = SkillsCalcParamThreeByLevel(SKILL_LOWER_RESIST, nLevel);
	tData.dwState = 61;
	tData.pfnRemove = 0;
	hList = (void *)SkillsSetState(&tData);
	if (!hList)
		return;
	if (StatsUnitGetValue(hTarget, 41) < 100)
		StatsListSetValueA(hList, 41, nResist);
	if (StatsUnitGetValue(hTarget, 43) < 100)
		StatsListSetValueA(hList, 43, nResist);
	if (StatsUnitGetValue(hTarget, 45) < 100)
		StatsListSetValueA(hList, 45, nResist);
	if (StatsUnitGetValue(hTarget, 39) < 100)
		StatsListSetValueA(hList, 39, nResist);
}

BOOL __fastcall SkillsPoisonDaggerStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_POISON_DAGGER, nLevel));
	if (tDamage.wFlags & 1)
		SkillsElemDamage(hUnit, &tDamage, SKILL_POISON_DAGGER, nLevel);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return tDamage.wFlags & 1;
}

BOOL __fastcall SkillsCorpseExplosionStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && SkillsUnitTestGuardB(hTarget))
		return TRUE;
	return FALSE;
}

BOOL __fastcall SkillsPoisonExplosion(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || hTarget->eType != UNIT_MONSTER || hTarget->dwMode != 12)
		return FALSE;
	MissModeCreateRingOfSixteen(ptGame, hUnit, hTarget, MISSILE_POISONEXPLOSIONCLOUD, 0, nLevel);
	DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hTarget), 1, hTarget->dwId);
	SUnitFree(ptGame, hTarget);
	return TRUE;
}

BOOL __fastcall SkillsBoneSpirit(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	UNIT *hTarget;
	UNIT *hMissile;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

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
	tCreateMissile.eMissile = MISSILE_BONESPIRIT;
	tCreateMissile.nLevel = nLevel;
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

BOOL __fastcall SkillsBoneWall(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	SKILLSUMMON tSummon;
	UNIT *hTarget;
	UNIT *hWall;
	UNIT *hMissile;
	int nX;
	int nY;
	int nLife;
	int nHalf;
	int nDX;
	int nDY;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		nX = (int)UnitGetX(hTarget);
		nY = (int)UnitGetY(hTarget);
	}
	else
	{
		nX = (int)PathGetTargetX(hUnit->ptPath);
		nY = (int)PathGetTargetY(hUnit->ptPath);
	}
	if (DungeonRoomIsTown((DUNGEONROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY)))
		return FALSE;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 9;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = MONSTER_BONEWALL;
	tSummon.dwAiKind = 0;
	tSummon.nY = nY;
	tSummon.dwMode = 8;
	tSummon.nX = nX;
	tSummon.dwPetType = 0;
	hWall = SkillsSummon(ptGame, &tSummon);
	if (!hWall)
		return FALSE;
	AiSetOwner(ptGame, hWall, hWall->dwId, UNIT_MONSTER, FALSE, TRUE);
	MonsterUniqueAddMod(ptGame, hWall, 15, FALSE);
	nLife = StatsUnitCalcMaxHp(hWall);
	nLife += (int)SkillsGetTypeParamOne(SKILL_BONE_WALL) * nLife * nLevel / 100;
	StatsUnitSetValue(hWall, 6, nLife);
	StatsUnitSetValue(hWall, 7, nLife);
	TargetsAddToFurtherList(ptGame, hWall, 0, 9);
	nX = (int)UnitGetX(hWall);
	nY = (int)UnitGetY(hWall);
	if (DungeonRoomIsTown((DUNGEONROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY)))
		return FALSE;
	nHalf = SkillsCalcParamThreeByLevel(SKILL_BONE_WALL, nLevel) / 2;
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.nX = nX;
	tCreateMissile.nY = nY;
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.eMissile = MISSILE_BONEWALLMAKER;
	nDX = (int)UnitGetX(hUnit) - nX;
	nDY = (int)UnitGetY(hUnit) - nY;
	tCreateMissile.nDX = nX - nDY;
	tCreateMissile.nDY = nDX + nY;
	hMissile = MissilesCreate(ptGame, &tCreateMissile);
	if (hMissile)
	{
		MissileSetScratchFirst(hMissile, hWall->dwId);
		MissileSetScratchSecond(hMissile, nHalf);
	}
	tCreateMissile.nDX = nDY + nX;
	tCreateMissile.nDY = nY - nDX;
	hMissile = MissilesCreate(ptGame, &tCreateMissile);
	if (hMissile)
	{
		MissileSetScratchFirst(hMissile, hWall->dwId);
		MissileSetScratchSecond(hMissile, nHalf);
	}
	return TRUE;
}

BOOL __fastcall SkillsBonePrisonStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	return DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hTarget)) == 0;
}

BOOL __fastcall SkillsBonePrison(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hFirst = NULL;
	int anDX[10] = { -1, 1, 3, 3, 2, 0, -2, -4, -4, -3 };
	int anDY[10] = { 4, 3, 2, -1, -4, -4, -3, -2, 1, 3 };
	UNIT *hTarget;
	UNIT *hWall;
	DWORD dwSpot;
	int nX;
	int nY;
	int nLife;
	int i;
	int k;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	nX = (int)UnitGetX(hTarget);
	nY = (int)UnitGetY(hTarget);
	for (i = 0; i < 10; i++)
	{
		memset(&tSummon, 0, sizeof(tSummon));
		tSummon.dwAiKind = 0;
		tSummon.dwPetType = 0;
		tSummon.hOwner = hUnit;
		tSummon.dwFlags = 9;
		tSummon.dwClassId = MONSTER_BONEWALL;
		tSummon.dwMode = 8;
		tSummon.nX = anDX[i] + nX;
		tSummon.nY = anDY[i] + nY;
		hWall = SkillsSummon(ptGame, &tSummon);
		if (!hWall)
			continue;
		MonsterUniqueAddMod(ptGame, hWall, 15, FALSE);
		nLife = StatsUnitCalcMaxHp(hWall);
		nLife += (int)SkillsGetTypeParamOne(SKILL_BONE_PRISON) * nLife * nLevel / 100;
		StatsUnitSetValue(hWall, 6, nLife);
		StatsUnitSetValue(hWall, 7, nLife);
		TargetsAddToFurtherList(ptGame, hWall, 0, 9);
		if (hFirst)
		{
			AiSetOwner(ptGame, hWall, hFirst->dwId, hFirst->eType, FALSE, FALSE);
			AiAddMinion(ptGame, hFirst, hWall);
		}
		else
		{
			hFirst = hWall;
			AiSetOwner(ptGame, hWall, hWall->dwId, UNIT_MONSTER, FALSE, TRUE);
		}
		dwSpot = StepGetSquareDirection((int)UnitGetX(hWall), (int)UnitGetY(hWall), nX, nY);
		PathSetFacingImmediate(hWall->ptPath, dwSpot);
	}
	return TRUE;
}

static SKILLCHART sgptSkillChart[NUM_NECROMANCER_SKILLS] =
{
	{ NULL, SkillsAmplifyDamage, SKILLCHART_NOMISSILE },
	{ NULL, SkillsTeeth, SKILLCHART_NOMISSILE },
	{ NULL, SkillsBoneArmor, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsRaiseStart, SkillsRaise, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDimVision, SKILLCHART_NOMISSILE },
	{ NULL, SkillsWeaken, SKILLCHART_NOMISSILE },
	{ SkillsPoisonDaggerStart, SkillsUseHit, SKILLCHART_NOMISSILE },
	{ SkillsCorpseExplosionStart, SkillsCorpseExplosion, SKILLCHART_NOMISSILE },
	{ NULL, SkillsClayGolem, SKILLCHART_NOMISSILE },
	{ NULL, SkillsIronMaiden, SKILLCHART_NOMISSILE },
	{ NULL, SkillsTerror, SKILLCHART_NOMISSILE },
	{ NULL, SkillsBoneWall, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsRaiseStart, SkillsRaise, SKILLCHART_NOMISSILE },
	{ NULL, SkillsConfuse, SKILLCHART_NOMISSILE },
	{ NULL, SkillsLifeTap, SKILLCHART_NOMISSILE },
	{ SkillsCorpseExplosionStart, SkillsPoisonExplosion, SKILLCHART_NOMISSILE },   /* FIT: names SkillsCorpseExplosionStart, the right function is SkillsPoisonExplosionStart */
	{ NULL, NULL, MISSILE_BONESPEAR },
	{ NULL, SkillsBloodGolem, SKILLCHART_NOMISSILE },
	{ SkillsAttractStart, SkillsAttract, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDecrepify, SKILLCHART_NOMISSILE },
	{ SkillsBonePrisonStart, SkillsBonePrison, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsIronGolemStart, SkillsIronGolem, SKILLCHART_NOMISSILE },
	{ NULL, SkillsLowerResist, SKILLCHART_NOMISSILE },
	{ NULL, SkillsPoisonNova, SKILLCHART_NOMISSILE },
	{ NULL, SkillsBoneSpirit, SKILLCHART_NOMISSILE },
	{ NULL, SkillsFireGolem, SKILLCHART_NOMISSILE },
	{ SkillsReviveStart, SkillsRevive, SKILLCHART_NOMISSILE },
};

BOOL __fastcall SkillsNecStart(GAME *ptGame, UNIT *hUnit, int nSkillId  , int nLevel)
{
#line 2290
	D2ASSERT(nSkillId >= SKILL_NECROMANCER_START);
#line 2291
	D2ASSERT(nSkillId - SKILL_NECROMANCER_START < NUM_NECROMANCER_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_NECROMANCER_START].pfnStart) {
#line 2298
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nSkillId - SKILL_NECROMANCER_START].pfnStart), "sgptSkillChart[nSkillId - SKILL_NECROMANCER_START].pfnStart");
		if (sgptSkillChart[nSkillId - SKILL_NECROMANCER_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(ptGame, hUnit);
		else
			return FALSE;
	}
	return TRUE;

}

BOOL __fastcall SkillsNecUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	MISSILESTXT *ptMissilesTxt;
	int nNecSkillId;

	nNecSkillId = nSkillId - SKILL_NECROMANCER_START;
#line 2319
	D2ASSERT(nNecSkillId >= 0);
#line 2320
	D2ASSERT(nNecSkillId < NUM_NECROMANCER_SKILLS);
	if (sgptSkillChart[nNecSkillId].pfnUse)
	{
#line 2324
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nNecSkillId].pfnUse), "sgptSkillChart[nNecSkillId].pfnUse");
		if (sgptSkillChart[nNecSkillId].pfnUse(ptGame, hUnit, nLevel))
		{
			if (!sgptSkillChart[nNecSkillId].pfnStart)
				SkillsUseMana(ptGame, hUnit);
		}
		else
			return FALSE;
	}
	if (sgptSkillChart[nNecSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptMissilesTxt = (MISSILESTXT *)MissileTblsGetMissile(sgptSkillChart[nNecSkillId].nMissile);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nNecSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptMissilesTxt->Qty);
		if (!sgptSkillChart[nNecSkillId].pfnStart)
			SkillsUseMana(ptGame, hUnit);
	}
	return TRUE;
}

WORD __fastcall SkillsIronMaidenHit(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	DAMAGE tDamage;
	STATLIST *hList;
	int nSkillLevel;
	int nPercent;
	int i;

	hList = (STATLIST *)StatsFindListByState(hAttacker, STATE_IRONMAIDEN);
	if (!hList)
		return 0;
	nSkillLevel = (int)StatsListGetValueA((void *)hList, 129);
#line 2370
	D2WARN(nSkillLevel);
	nPercent = SkillsCalcParamFiveByLevel(SKILL_IRON_MAIDEN, nSkillLevel);
	if (hAttacker->eType == UNIT_PLAYER)
		nPercent /= 10;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = 16385;
	tDamage.dwHitClass = 141;
	tDamage.nPhysicalDamage = ptDamage->nPhysicalDamage * nPercent / 100;
	SUnitDmgApply(ptGame, hTarget, hAttacker, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hTarget, hAttacker, &tDamage);
	return tDamage.wFlags;
}

WORD __fastcall SkillsLifeTapHit(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	STATLIST *hList;
	int nSkillLevel;
	int nHeal;
	int nLife;
	int nMax;

	hList = (STATLIST *)StatsFindListByState(hTarget, STATE_LIFETAP);
	if (!hList)
		return 0;
	nSkillLevel = (int)StatsListGetValueA(hList, 130);
#line 2412
	D2WARN(nSkillLevel);
	nHeal = SkillsCalcParamFiveByLevel(SKILL_LIFE_TAP, nSkillLevel);
	nHeal = nHeal * ptDamage->nPhysicalDamage / 100;
	nLife = StatsUnitGetValue(hAttacker, 6);
	nMax = StatsUnitCalcMaxHp(hAttacker);
	if (nLife + nHeal > nMax)
		nHeal = nMax - nLife;
	StatsUnitAddValue(hAttacker, 6, nHeal);
	UnitAddAnimOverlay(hAttacker, 151, 0);
	return 0;
}

static inline int SkillsNecAddLife(UNIT *hUnit, int nAmount)
{
	int nLife;
	int nMax;

	if (!nAmount)
		return 0;
	nLife = StatsUnitGetValue(hUnit, 6);
	nMax = StatsUnitCalcMaxHp(hUnit);
	nLife += nAmount;
	if (nLife > nMax)
	{
		nAmount += nMax - nLife;
		nLife = nMax;
	}
	StatsUnitSetValue(hUnit, 6, nLife);
	return nAmount;
}

void __fastcall SkillsBloodGolemLife(UNIT *hGolem, UNIT *hTarget, int nDamage)
{
	UNIT *hOwner;
	int nShare;
	int nPart;
	int nTaken;

	hOwner = AiGetOwner(hGolem);
	if (!hOwner)
		return;
	if (StatsUnitGetAlignment(hTarget) == 1)
		return;
	if (SUnitIsDead(hOwner))
		return;
	nShare = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(hOwner, (SKILL *)SkillsFindByKeyAnyItem(hOwner, SKILL_BLOODGOLEM), 1), SKILL_BLOODGOLEM) * nDamage / 100;
	if (!nShare)
		return;
	nPart = SkillsNecAddLife(hOwner, (int)SkillsGetTypeParamThree(SKILL_BLOODGOLEM) * nShare / 100);
	nShare -= nPart;
	nTaken = SkillsNecAddLife(hGolem, nShare);
	nShare -= nTaken;
	SkillsNecAddLife(hOwner, nShare);
	UnitAddAnimOverlay(hGolem, 151, 0);
	if (nTaken)
		UnitAddAnimOverlay(hOwner, 151, 0);
}

#line 1279
void __fastcall SkillsWeakenCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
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

int __fastcall SkillsBloodGolemShare(UNIT *hUnit, int nDamage)
{
	UNIT *hOwner;
	int nPart;
	int nLife;

	hOwner = AiGetOwner(hUnit);
	if (!hOwner || !hOwner->dwMode || hOwner->dwMode == 17)
		return nDamage;
	nPart = (int)SkillsGetTypeParamFive(SKILL_BLOODGOLEM) * nDamage / 100;
	nLife = StatsUnitGetValue(hOwner, 6);
	if (nLife < 256)
		return nDamage;
	if (nLife - nPart < 256)
		nPart = nLife - 256;
	StatsUnitSetValue(hOwner, 6, nLife - nPart);
	return nDamage - nPart;
}

int __fastcall SkillsBloodGolemHeal(GAME *ptGame, UNIT *hUnit, int nValue)
{
	UNIT *hGolem;
	int nPart;
	int nLife;
	int nMax;

	hGolem = PlayerPetsFind(ptGame, hUnit, 3, 0);
	if (!hGolem || hGolem->dwClassId != MONSTER_BLOODGOLEM)
		return nValue;
	if (nValue)
	{
		nPart = (int)SkillsGetTypeParamSix(SKILL_BLOODGOLEM) * nValue / 100;
		if (!nPart)
			nPart = 0;
		else
		{
			nLife = StatsUnitGetValue(hGolem, 6);
			nMax = StatsUnitCalcMaxHp(hGolem);
			nLife += nPart;
			if (nLife > nMax)
			{
				nPart += nMax - nLife;
				nLife = nMax;
			}
			StatsUnitSetValue(hGolem, 6, nLife);
		}
		nValue -= nPart;
	}
	else
		StatsUnitSetValue(hGolem, 6, StatsUnitCalcMaxHp(hGolem));
	return nValue;
}

#line 1480
void __fastcall SkillsDecrepifyCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	void *hList;
	DWORD dwValue;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	hList = (void *)SkillsSetCurseState(hUnit, hTarget, SKILL_DECREPIFY, nLevel, 170, nLevel, 60);
	if (!hList)
		return;
	dwValue = SkillsGetTypeParamFive(SKILL_DECREPIFY);
	StatsListSetValueB(hList, 67, dwValue);
	StatsListSetValueB(hList, 36, dwValue);
	StatsListSetValueB(hList, 25, dwValue);
}
