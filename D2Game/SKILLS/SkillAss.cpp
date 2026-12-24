#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillAss.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../MISSILES/Missiles.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "Skills.h"
#include "SkillAss.h"
#include "../AI/AiGeneral.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../AI/AiThink.h"
#include "SkillSor.h"
#include "SkilPal.h"
#include "../GAME/Targets.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterEval.h"
#include "SkillAma.h"
#include "../MISSILES/MissMode.h"

#define SKILL_ASSASSIN_START 251
#define NUM_ASSASSIN_SKILLS 30
#define STATE_HITSTATE 156
#define UNIT_STATE_UNINTERRUPTABLE 54

struct SKILLINITITEM
{
	DWORD dwCode;
	BYTE bLocation;
	BYTE field_05;
	BYTE unobserved_06[2];
};
typedef struct SKILLINITITEM SKILLINITITEM;

static SKILLINITITEM sgatShadowWarriorItems[2] =
	{
		{544433507, 4, 1, {0, 0}},
		{543978594, 5, 1, {0, 0}},
};

static SKILLINITITEM sgatShadowMasterItems[6][3] =
	{
		{{544366903, 4, 1, {0, 0}}, {543586359, 4, 1, {0, 0}}, {544370999, 4, 1, {0, 0}}},
		{{544432951, 5, 1, {0, 0}}, {544699447, 5, 1, {0, 0}}, {544370999, 5, 1, {0, 0}}},
		{{543648885, 10, 1, {0, 0}}, {543649141, 10, 1, {0, 0}}, {543647861, 10, 1, {0, 0}}},
		{{544106866, 6, 1, {0, 0}}, {544106866, 6, 1, {0, 0}}, {544106866, 6, 1, {0, 0}}},
		{{544106866, 7, 1, {0, 0}}, {544106866, 7, 1, {0, 0}}, {544106866, 7, 1, {0, 0}}},
		{{544566625, 2, 1, {0, 0}}, {544566625, 2, 1, {0, 0}}, {544566625, 2, 1, {0, 0}}},
};

struct ASSTRAP
{
	int nLevel;
	DWORD dwClassId;
	int eMod;
	int eMode;
	int nSkill;
	int nState;
	UNIT *hSource;
	BOOL fAlly;
	int nX;
	int nY;
};
typedef struct ASSTRAP ASSTRAP;

BOOL __fastcall SkillsAssCreateTrap(GAME *ptGame, ASSTRAP *ptTrap, UNIT **phTrap);
void __fastcall SkillsAssCloakAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);

BOOL __fastcall SkillsAssFanVolley(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nCount;

	ptSkill = (SKILLSTXT *)DataTblsGetSkill(256);
#line 134
	D2ASSERT(ptSkill);
	D2ASSERTMSG(ptSkill->Param[1], "ptSkill->nParam2");
	nCount = (nLevel - 1) / ptSkill->Param[1] + ptSkill->Param[0];
	SkillsMissileVolley(ptGame, hUnit, hUnit, 388, nCount, nCount / 3, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsAssWakeOfFire(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 410;
	tTrap.eMod = 32;
	tTrap.eMode = 8;
	tTrap.nSkill = 281;
	tTrap.fAlly = TRUE;
	hTrap = NULL;
	return SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
}

BOOL __fastcall SkillsAssCreateTrap(GAME *ptGame, ASSTRAP *ptTrap, UNIT **phTrap)
{
	SKILLSUMMON tSummon;
	MONMODECHANGE tMode;
	UNIT *hSource;
	UNIT *hTrap;
	GAMEROOM *hRoom;
	STATLIST *hList;
	int nPetType;
	int nMaxLife;
	int nValue;

	hSource = ptTrap->hSource;
	nPetType = 17;
#line 159
	D2ASSERT(hSource);
	*phTrap = NULL;
	if (hSource->eType == UNIT_MONSTER)
	{
		nPetType = 18;
		hSource = AiGetOwner(hSource);
	}
	if (ptTrap->dwClassId == 413)
		nPetType = 0;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hSource;
	tSummon.dwFlags = 0;
	tSummon.dwClassId = ptTrap->dwClassId;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 1;
	tSummon.dwPetType = nPetType;
	if (!ptTrap->nX && !ptTrap->nY)
		SkillsGetTargetSpot(ptGame, ptTrap->hSource, &ptTrap->nX, &ptTrap->nY);
	tSummon.dwFlags |= 1;
	tSummon.nX = ptTrap->nX;
	tSummon.nY = ptTrap->nY;
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(ptTrap->hSource), ptTrap->nX, ptTrap->nY);
	if (!hRoom)
		return FALSE;
	if (DungeonRoomIsTown((DUNGEONROOM *)hRoom))
		return FALSE;
	hTrap = SkillsSummon(ptGame, &tSummon);
	if (!hTrap)
		return FALSE;
	if (ptTrap->eMod)
		MonsterUniqueAddMod(ptGame, hTrap, ptTrap->eMod, FALSE);
	if (ptTrap->nSkill)
		SkillsSetLevel(hTrap, ptTrap->nSkill, ptTrap->nLevel, 0);
	if (ptTrap->nState)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, UNIT_MONSTER, hTrap->dwId);
		StatsSetListState(hList, ptTrap->nState);
		StatsUnitLinkList(hTrap, hList);
		StatsUnitSetActiveStateBit(hTrap, ptTrap->nState, 1);
		if (StatsUnitTestHasAction(hTrap))
		{
			EventRemoveByType(ptGame, hTrap, 5);
			EventAddPersistent(ptGame, hTrap, 5);
		}
	}
	nMaxLife = StatsUnitCalcMaxHp(hTrap);
	nValue = StatsUnitGetValue(hTrap, 31);
	StatsUnitSetValue(hTrap, 12, StatsUnitGetValue(ptTrap->hSource, 12));
	StatsUnitSetValue(hTrap, 7, ptTrap->nLevel * nMaxLife);
	StatsUnitSetValue(hTrap, 6, ptTrap->nLevel * nMaxLife);
	StatsUnitSetValue(hTrap, 31, ptTrap->nLevel * nValue);
	if (ptTrap->fAlly)
		SUnitSetAlignment(hTrap, 0, TRUE);
	else
		SUnitSetAlignment(hTrap, 2, TRUE);
	MonsterModeInit(hTrap, ptTrap->eMode, &tMode);
	MonsterModeSet(ptGame, &tMode, TRUE);
	*phTrap = hTrap;
	return TRUE;
}

BOOL __fastcall SkillsAssChargedBoltSentry(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;
	BOOL fResult;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	hTrap = NULL;
	tTrap.dwClassId = 411;
	tTrap.eMode = 8;
	tTrap.nSkill = 38;
	tTrap.fAlly = TRUE;
	fResult = SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
	if (hTrap)
		SkillsSetLevel(hTrap, 306, nLevel, 0);
	return fResult;
}

BOOL __fastcall SkillsAssLightningSentry(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 412;
	tTrap.eMode = 8;
	tTrap.nSkill = 313;
	tTrap.fAlly = TRUE;
	hTrap = NULL;
	return SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
}

BOOL __fastcall SkillsAssBladeSentinel(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	AICOMMAND tCommand;
	UNIT *hTrap;
	int nX;
	int nY;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 413;
	tTrap.eMode = 8;
	tTrap.nSkill = 257;
	tTrap.fAlly = TRUE;
	tTrap.nX = UnitGetX(hUnit);
	tTrap.nY = UnitGetY(hUnit);
	hTrap = NULL;
	SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
	if (hTrap)
	{
		SUnitMoveToRoom(ptGame, hTrap, (GAMEROOM *)UnitGetPathRoom(hUnit), UnitGetX(hUnit), UnitGetY(hUnit), FALSE, FALSE);
		StatsUnitSetValue(hTrap, 12, nLevel);
		SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
		memset(&tCommand, 0, sizeof(tCommand));
		tCommand.nCommand = 0;
		tCommand.dwArg1 = UnitGetX(hUnit);
		tCommand.dwArg2 = UnitGetY(hUnit);
		tCommand.dwArg3 = nX;
		tCommand.dwArg4 = nY;
		AiPushCommand(ptGame, hTrap, &tCommand);
		EventRemoveByType(ptGame, hTrap, 2);
		EventAdd(ptGame, hTrap, 2, ptGame->nFrame + 1);
		hTrap->dwFlags0 &= ~8;
		return TRUE;
	}
	return FALSE;
}

void __fastcall SkillsAssCloakEnd(UNIT *hUnit, DWORD dwState)
{
	GAME *ptGame;

	ptGame = SUnitGetGame(hUnit);
#line 383
	D2WARN(!StatsGetState (hUnit, UNIT_STATE_UNINTERRUPTABLE));
	if (hUnit->eType == UNIT_MONSTER)
		AiThinkSet(ptGame, hUnit, ((MONSTERDATA *)hUnit->uTypeData)->ptAi, 0);
	SkillsStateRemove(hUnit, dwState);
}

void __fastcall SkillsAssRemoveHitState(UNIT *hUnit)
{
	STATLIST *ptList;

	if (StatsGetState(hUnit, STATE_HITSTATE))
	{
		ptList = (STATLIST *)StatsFindListByState(hUnit, STATE_HITSTATE);
		if (ptList)
		{
			StatsUnitUnlinkList(hUnit, ptList);
			StatsListFree(ptList);
		}
	}
}

BOOL __fastcall SkillsAssCloakOfShadows(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	SKILLEFFECT tEffect;
	int i;

	if (StatsGetState(hUnit, 153))
		return FALSE;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = 264;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamThreeByLevel(264, nLevel);
	tState.dwStatId = 0xFFFFFFFF;
	tState.dwState = 153;
	tState.pfnRemove = (DWORD)SkillsStateRemove;
	SkillsSetState(&tState);
	memset(&tEffect, 0, sizeof(tEffect));
	tEffect.dwFlags = 8195;
	tEffect.nX = UnitGetX(hUnit);
	tEffect.nY = UnitGetY(hUnit);
	tEffect.hUnit = hUnit;
	tEffect.nSkill = 264;
	tEffect.nLevel = nLevel;
	tEffect.nRange = SkillsCalcCurveParamOne(nLevel, 264);
	tEffect.pfnAreaAffect = SkillsAssCloakAffect;
	SkillsAreaEffect(ptGame, &tEffect);
	return TRUE;
}

void __fastcall SkillsAssCloakAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	SKILLSTATE tState;
	int nDuration;
	int i;

	nDuration = SkillsCalcParamThreeByLevel(264, nLevel);
	if (hTarget->eType == UNIT_MONSTER)
	{
		if (StatsUnitGetAlignment(hTarget) == 1)
			return;
		if (!SkillsCanBeAffected(hTarget, 10))
			return;
	}
	if (!SUnitIsHostile(ptGame, hUnit, hTarget) || SUnitIsDead(hTarget))
		return;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 264;
	tState.nLevel = nLevel;
	tState.nDuration = nDuration;
	tState.dwStatId = 171;
	tState.nStatValue = -(int)SkillsCalcCurveParamFive(nLevel, 264);
	tState.dwState = STATE_HITSTATE;
	tState.pfnRemove = (DWORD)SkillsAssCloakEnd;
	SkillsSetState(&tState);
	if (hTarget->eType == UNIT_MONSTER)
		AiThinkSet(ptGame, hTarget, ((MONSTERDATA *)hTarget->uTypeData)->ptAi, 10);
}

BOOL __fastcall SkillsAssHammerStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)) || DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hTarget)))
		return FALSE;
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		return TRUE;
	case UNIT_MONSTER:
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssPsychicHammer(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int nMin;
	int nRange;
	int nRoll;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsAssHammerStart(ptGame, hUnit, nLevel))
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	nMin = SkillsCalcValueA(253, hUnit, nLevel);
	nRange = SkillsCalcValueB(253, hUnit, nLevel) - nMin;
	if (nRange)
		nRoll = (int)SeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	tDamage.nPhysicalDamage = nRoll + nMin;
	tDamage.nPhysicalDamage <<= ((SKILLSTXT *)DataTblsGetSkill(253))->HitShift;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	tDamage.wFlags |= 9;
	if (!(StatsUnitGetValue(hTarget, 6) & 0xFFFFFF00))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

void __fastcall SkillsAssMindBlastArea(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRadius, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	DAMAGE tDamage;
	UNIT *hTarget;
	UNIT *hOwner;
	STATLIST *hList;
	STATLIST *hLevelList;
	void *hRoom;
	BOOL bCanConvert;
	int nChance;
	int nEnd;
	int nTargetLevel;
	int nUnitLevel;
	int nLife;
	int nMaxLife;
	int i;

	hRoom = (void *)UnitGetPathRoom(hUnit);
	hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nY);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1411;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRadius;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (hUnit == tFind.phUnitsArray[i] || !SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
			continue;
		tDamage = *ptDamage;
		if (nSkill != 273)
			continue;
		bCanConvert = TRUE;
		hTarget = tFind.phUnitsArray[i];
		if (hTarget->eType != UNIT_MONSTER || StatsUnitGetAlignment(hTarget) != 2)
			bCanConvert = FALSE;
		else if (!SkillsCanBeAffected(hTarget, 11))
			bCanConvert = FALSE;
		nChance = SkillsCalcCurveParamFive(nLevel, 273);
		if ((int)SeedRand(&hUnit->tSeed, 100) <= nChance && bCanConvert)
		{
			nEnd = SeedRand(&hUnit->tSeed, SkillsGetTypeParamFour(273)) + SkillsGetTypeParamThree(273) + ptGame->nFrame;
			hList = (STATLIST *)StatsFindListByState(hTarget, 53);
			if (!hList)
			{
				hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2050, nEnd, hUnit->eType, hUnit->dwId);
				if (!hList)
					goto Damage;
				StatsSetListState((void *)hList, 53);
				StatsSetListRemoveCallback((void *)hList, SkillsConversionEnd);
				StatsUnitLinkList(hTarget, (void *)hList);
				StatsUnitSetActiveStateBit(hTarget, 53, 1);
			}
			StatsSetListEndFrame((void *)hList, nEnd);
			EventAdd(ptGame, hTarget, 12, nEnd);
			hOwner = AiGetOwner(hTarget);
			if (hOwner && hOwner->eType == UNIT_MONSTER)
			{
				if (hOwner == hTarget)
					AiFreeMinions(hTarget);
				else
					AiRemoveFromOwner(hTarget);
			}
			SUnitSetAlignment(hTarget, 0, TRUE);
			TargetsAddToList(ptGame, hTarget, 0, hUnit->nTargetListNo);
			UnitSetTarget(hUnit, 0);
			nTargetLevel = StatsUnitGetValue(hTarget, 12);
			nUnitLevel = StatsUnitGetValue(hUnit, 12);
			if (!nTargetLevel || nUnitLevel >= nTargetLevel || StatsFindListByState(hTarget, 109))
				continue;
			hLevelList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hTarget->eType, hTarget->dwId);
			if (!hLevelList)
				continue;
			StatsSetListState((void *)hLevelList, 109);
			StatsUnitLinkList(hTarget, (void *)hLevelList);
			nLife = StatsUnitGetValue(hTarget, 6) >> 8;
			nMaxLife = StatsUnitCalcMaxHp(hTarget) >> 8;
			StatsListSetValueB((void *)hLevelList, 176, nTargetLevel);
			StatsListSetValueB((void *)hLevelList, 177, nMaxLife);
			nLife = (nLife * nUnitLevel / nTargetLevel) << 8;
			nMaxLife = (nMaxLife * nUnitLevel / nTargetLevel) << 8;
			if (nLife <= 0)
				nLife = 1;
			if (nMaxLife <= 0)
				nMaxLife = 1;
			if (nLife > nMaxLife)
				nLife = nMaxLife;
			StatsUnitSetValue(hTarget, 12, nUnitLevel);
			StatsUnitSetValue(hTarget, 6, nLife);
			StatsUnitSetValue(hTarget, 7, nMaxLife);
			continue;
		}
	Damage:
		tDamage.nStunLength = SkillsCalcParamOneByLevel(273, nLevel);
		SUnitDmgApply(ptGame, hUnit, tFind.phUnitsArray[i], TRUE, &tDamage);
		SUnitDmgReact(ptGame, hUnit, tFind.phUnitsArray[i], &tDamage);
	}
	UnitFindsFreeArray(&tFind);
}

BOOL __fastcall SkillsAssMindBlast(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	int nX;
	int nY;
	int nMin;
	int nRange;
	int nRoll;
	SKILL *hSkill;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	SkillsSetNodeFlags(hSkill, 8);
	nX = 0;
	nY = 0;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	nMin = SkillsCalcValueA(273, hUnit, nLevel);
	nRange = SkillsCalcValueB(273, hUnit, nLevel) - nMin;
	if (nRange)
		nRoll = (int)SeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	tDamage.nPhysicalDamage = nRoll + nMin;
	tDamage.nPhysicalDamage <<= ((SKILLSTXT *)DataTblsGetSkill(273))->HitShift;
	tDamage.wFlags |= 9;
	SkillsAssMindBlastArea(ptGame, hUnit, nX, nY, 4, &tDamage, 273, nLevel);
	return TRUE;
}

void __fastcall SkillsAssChargeEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitClearLastSix(hUnit);
}

static __inline void SkillsAssElemCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage, int nStat, int nSkill)
{
#line 970
	D2ASSERT(hList);
	if (StatsListGetValueA(hList, nStat) == 1)
	{
		SkillsElemDamage(hUnit, ptDamage, nSkill, SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, nSkill, -1), 1));
		ptDamage->wFlags |= 16384;
	}
}

static __inline void SkillsAssColdCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	int nCharges;
	int nDivisor;

#line 1286
	D2ASSERT(hList);
	nCharges = StatsListGetValueA(hList, 322);
	if (nCharges)
	{
		SkillsElemDamage(hUnit, ptDamage, 274, SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 274, -1), 1));
		if (nCharges >= 2 && nCharges <= 3)
		{
			nDivisor = SkillsGetTypeParamTwo(274);
#line 1300
			D2ASSERT(nDivisor);
			ptDamage->nFreezeLength += ptDamage->nColdLength / nDivisor;
		}
	}
}

static __inline void SkillsAssTigerCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	int nCharges;
	int nLevel;
	int nValue;
	UNIT *hTarget;

	nCharges = StatsListGetValueA(hList, 318);
	nLevel = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 254, -1), 1);
	nValue = SkillsCalcParamOneByLevel(254, nLevel);
	if (nCharges)
	{
		ptDamage->dwDamagePercent += nValue * nCharges;
		hTarget = SUnitGetTarget(SUnitGetGame(hUnit), hUnit);
		if (hTarget)
			UnitAddAnimOverlay(hTarget, 215, 0);
	}
}

static __inline void SkillsAssCobraCharge(UNIT *hUnit, void *hList, DAMAGE *ptDamage)
{
	int nCharges;
	int nValue;

	nCharges = StatsListGetValueA(hList, 319);
	if (nCharges)
	{
		nValue = SkillsCalcParamOneByLevel(265, SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 265, -1), 1));
		switch (nCharges)
		{
		case 1:
			ptDamage->nLifeDrain = nValue;
			break;
		case 3:
			nValue *= 2;
		case 2:
			ptDamage->nLifeDrain = nValue;
			ptDamage->nManaDrain = nValue;
			break;
		}
	}
}

static __inline void SkillsAssChargeBonus(UNIT *hUnit, DAMAGE *ptDamage)
{
	STATLIST *ptList;

	ptList = (STATLIST *)StatsFindListByMask(hUnit, 16);
	if (!ptList || !(ptDamage->wFlags & 1))
		return;
	SkillsAssTigerCharge(hUnit, ptList, ptDamage);
	SkillsAssCobraCharge(hUnit, ptList, ptDamage);
	SkillsAssElemCharge(hUnit, ptList, ptDamage, 321, 259);
	SkillsAssColdCharge(hUnit, ptList, ptDamage);
	SkillsAssElemCharge(hUnit, ptList, ptDamage, 323, 269);
}

void __fastcall SkillsAssChargeDamage(UNIT *hUnit, DAMAGE *ptDamage)
{
	SkillsAssChargeBonus(hUnit, ptDamage);
}

void __fastcall SkillsAssReleaseArea(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRadius, DAMAGE *ptDamage);
void __fastcall SkillsAssReleaseDisc(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nRadius, int nLevel);
void __fastcall SkillsAssMissileRing(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nLevel, int nStep);
void __fastcall SkillsAssPhoenixRelease(GAME *ptGame, UNIT *hUnit, STATLIST *hList);
void __fastcall SkillsAssModifyPath(UNIT *hMissile, DWORD dwSeed);
BOOL __fastcall SkillsAssRemoveCharges(UNIT *hUnit);
void __fastcall SUnitMsgSkillEvent(UNIT *hUnit, UNIT *hTarget, WORD wSkill, WORD wLevel, DWORD dwSeed, DWORD dwArg4, BYTE bCharges);
static __inline void SkillsAssFistsRelease(GAME *ptGame, UNIT *hUnit, void *hList)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	DWORD dwSeed;
	int nCharges;
	int nLevel;
	int nRadius;
	int nSize;
	int nX;
	int nY;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	dwSeed = SeedRand(&hUnit->tSeed, 1000000);
	nCharges = StatsListGetValueA(hList, 321);
	nLevel = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 259, -1), 1);
	nRadius = SkillsGetTypeParamOne(259);
	nSize = SkillsGetTypeParamTwo(259);
	if (hTarget && nLevel > 0 && nCharges)
	{
		nX = UnitGetX(hTarget);
		nY = UnitGetY(hTarget);
		for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
			((DWORD *)&tDamage)[i] = 0;
		SkillsElemDamage(hUnit, &tDamage, 259, nLevel);
		tDamage.wFlags = 1;
		switch (nCharges)
		{
		case 2:
			SkillsAssReleaseArea(ptGame, hUnit, nX, nY, nRadius, &tDamage);
			break;
		case 3:
			SkillsAssReleaseArea(ptGame, hUnit, nX, nY, nRadius, &tDamage);
			SkillsAssReleaseDisc(ptGame, hUnit, dwSeed, 557, nX, nY, nSize, nLevel);
			break;
		default:
			return;
		}
		SUnitMsgSkillEvent(hUnit, hTarget, 259, nLevel, dwSeed, 0, nCharges);
	}
}

static __inline void SkillsAssClawsRelease(GAME *ptGame, UNIT *hUnit, void *hList)
{
	UNIT *hTarget;
	DWORD dwSeed;
	int nCharges;
	int nLevel;
	int nX;
	int nY;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	dwSeed = SeedRand(&hUnit->tSeed, 1000000);
	nCharges = StatsListGetValueA(hList, 323);
	nLevel = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 269, -1), 1);
	if (hTarget && nLevel > 0 && nCharges)
	{
		nX = UnitGetX(hTarget);
		nY = UnitGetY(hTarget);
		switch (nCharges)
		{
		case 2:
			SkillsNova(ptGame, hUnit, hTarget, 559, nLevel, MissileTblsGetVel(559));
			break;
		case 3:
			SkillsAssMissileRing(ptGame, hUnit, dwSeed, 558, nX, nY, nLevel, 4);
			break;
		default:
			return;
		}
		SUnitMsgSkillEvent(hUnit, hTarget, 269, nLevel, dwSeed, 0, nCharges);
	}
}

static __inline void SkillsAssBladesRelease(GAME *ptGame, UNIT *hUnit, void *hList)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	DWORD dwSeed;
	int nCharges;
	int nLevel;
	int nRadius;
	int nSize;
	int nX;
	int nY;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	dwSeed = SeedRand(&hUnit->tSeed, 1000000);
	nCharges = StatsListGetValueA(hList, 322);
	nLevel = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 274, -1), 1);
	nRadius = SkillsGetTypeParamOne(274);
	nSize = SkillsGetTypeParamTwo(274);
	if (hTarget && nLevel > 0 && nCharges)
	{
		nX = UnitGetX(hTarget);
		nY = UnitGetY(hTarget);
		for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
			((DWORD *)&tDamage)[i] = 0;
		SkillsElemDamage(hUnit, &tDamage, 274, nLevel);
		tDamage.wFlags = 1;
		switch (nCharges)
		{
		case 2:
			tDamage.nColdLength = 0;
			SkillsAssReleaseArea(ptGame, hUnit, nX, nY, nRadius, &tDamage);
			break;
		case 3:
			SkillsAssReleaseArea(ptGame, hUnit, nX, nY, nRadius, &tDamage);
			SkillsAssReleaseDisc(ptGame, hUnit, dwSeed, 561, nX, nY, nSize, nLevel);
			break;
		default:
			return;
		}
		SUnitMsgSkillEvent(hUnit, hTarget, 274, nLevel, dwSeed, 0, nCharges);
	}
}

static __inline void SkillsAssChargeEvent(GAME *ptGame, UNIT *hUnit, STATLIST *hList, int nSkill, int nStat)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	SUnitMsgSkillEvent(hUnit, hTarget, nSkill, 0, 0, 0, StatsListGetValueA(hList, nStat));
}

void __fastcall SkillsAssChargeRelease(GAME *ptGame, UNIT *hUnit, DAMAGE *ptDamage)
{
	STATLIST *hList;
	UNIT *hTarget;
	int nAdjust;

	hList = (STATLIST *)StatsFindListByMask(hUnit, 16);
	if (!ptDamage || !hList || !(ptDamage->wFlags & 1))
		return;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	nAdjust = UnitTestModeGroup(hTarget) ? -1 : 0;
	if (!hTarget || !UnitTestPositionClear(hUnit, hTarget, nAdjust))
		return;
	SkillsAssChargeEvent(ptGame, hUnit, hList, 254, 318);
	SkillsAssChargeEvent(ptGame, hUnit, hList, 265, 319);
	SkillsAssFistsRelease(ptGame, hUnit, hList);
	SkillsAssClawsRelease(ptGame, hUnit, hList);
	SkillsAssBladesRelease(ptGame, hUnit, hList);
	SkillsAssPhoenixRelease(ptGame, hUnit, hList);
	SkillsAssRemoveCharges(hUnit);
}

BOOL __fastcall SkillsAssRemoveCharges(UNIT *hUnit)
{
	STATLIST *ptList;

	ptList = (STATLIST *)StatsFindListByMask(hUnit, 16);
	if (ptList)
	{
		StatsUnitUnlinkList(hUnit, ptList);
		StatsListFree(ptList);
		return TRUE;
	}
	return FALSE;
}

void __fastcall SkillsAssReleaseArea(GAME *ptGame, UNIT *hUnit, int nX, int nY, int nRadius, DAMAGE *ptDamage)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	DAMAGE tDamage;
	GAMEROOM *hRoom;
	int i;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1923;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRadius;
	tArgs.pFieldPair = (DWORD *)FieldTblsAllocPair();
	FieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	FieldTblsFreePair(tArgs.pFieldPair);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
		{
			tDamage = *ptDamage;
			SUnitDmgHold(ptGame, hUnit, tFind.phUnitsArray[i], &tDamage);
			SUnitDmgDeliver(ptGame, hUnit, tFind.phUnitsArray[i]);
		}
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
}

void __fastcall SkillsAssReleaseDisc(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nRadius, int nLevel)
{
	MISSILECREATE tCreate;
	D2SEED *ptSeed;
	GAMEROOM *hRoom;
	int nRadiusSq;
	int nDiameter;
	int nDX;
	int nDY;
	int i;

	ptSeed = &hUnit->tSeed;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	SeedSet(ptSeed, dwSeed);
	nRadiusSq = nRadius * nRadius;
	nDiameter = nRadius * 2;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = hUnit;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	for (i = nRadiusSq; i > 0; i--)
	{
		nDX = nRadius - SeedRand(ptSeed, nDiameter);
		nDY = nRadius - SeedRand(ptSeed, nDiameter);
		if (nDX * nDX + nDY * nDY <= nRadiusSq)
		{
			tCreate.nX = nDX + nX;
			tCreate.nY = nDY + nY;
			if (DungeonFindRoomGame(hRoom, tCreate.nX, tCreate.nY))
				MissilesCreate(ptGame, &tCreate);
		}
	}
}

void __fastcall SkillsAssMissileRing(GAME *ptGame, UNIT *hUnit, DWORD dwSeed, int nMissile, int nX, int nY, int nLevel, int nStep)
{
	D2SEED *ptSeed = &hUnit->tSeed;
	int anCircleX[64] = {30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29};
	int anCircleY[64] = {0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2};
	MISSILECREATE tCreate;
	UNIT *hMissile;
	int i;

	SeedSet(ptSeed, dwSeed);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 3;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.eMissile = nMissile;
	tCreate.nLevel = nLevel;
	if (nMissile != 568)
		tCreate.pfnModify = SkillsAssModifyPath;
	for (i = 0; i < 64; i += nStep)
	{
		tCreate.nDX = anCircleX[i];
		tCreate.nDY = anCircleY[i];
		tCreate.dwModifyArg = SeedRand(ptSeed, 1000000);
		hMissile = MissilesCreate(ptGame, &tCreate);
		if (hMissile && nMissile == 568)
			MissileSetScratchFirst(hMissile, SkillsGetTypeParamTwo(280) + 1);
	}
}

void __fastcall SkillsAssModifyPath(UNIT *hMissile, DWORD dwSeed)
{
	int nRange;
	PATH *hPath;

	if (hMissile)
	{
		nRange = MissileGetRange(hMissile);
		if (nRange >= 78)
		{
			nRange = 77;
			MissileSetRange(hMissile, nRange);
			MissileSetRangeLeft(hMissile, nRange);
		}
		hPath = hMissile->ptPath;
		SeedSet(&hMissile->tSeed, dwSeed);
		PathSetType(hPath, 10);
		PathSetDistMax(hPath, nRange);
		PathCompute(hPath, hMissile, 0);
	}
}

void __fastcall SkillsAssPhoenixRelease(GAME *ptGame, UNIT *hUnit, STATLIST *hList)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	UNIT *hMissile;
	DWORD dwSeed;
	int nCharges;
	int nLevel;
	int nCount;
	int nX;
	int nY;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	dwSeed = SeedRand(&hUnit->tSeed, 1000000);
	nCharges = StatsListGetValueA(hList, 320);
	nLevel = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 280, -1), 1);
	if (!hTarget || nLevel <= 0 || !nCharges)
		return;
	nX = UnitGetX(hTarget);
	nY = UnitGetY(hTarget);
	switch (nCharges)
	{
	case 1:
		SkillsCreateMissileAt(ptGame, hUnit, nLevel, 564, nX, nY);
		break;
	case 2:
		SkillsAssMissileRing(ptGame, hUnit, dwSeed, 568, nX, nY, nLevel, 16);
		break;
	case 3:
		nCount = SkillsGetTypeParamFive(280);
		SeedSet(&hUnit->tSeed, dwSeed);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 3;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.hSource = hUnit;
		tCreate.eMissile = 569;
		tCreate.nLevel = nLevel;
		for (i = nCount; i > 0; i--)
		{
			tCreate.nDX = SeedRand(&hUnit->tSeed, 40) - 20;
			tCreate.nDY = SeedRand(&hUnit->tSeed, 40) - 20;
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = 20;
			hMissile = MissilesCreate(ptGame, &tCreate);
			if (hMissile)
			{
				MissileSetScratchFirst(hMissile, SeedGetLow(&hUnit->tSeed));
				MissileSetScratchSecond(hMissile, ((tCreate.nDY & 65535) << 16) + (tCreate.nDX & 65535));
			}
		}
		break;
	}
	SUnitMsgSkillEvent(hUnit, hTarget, 280, nLevel, dwSeed, 0, nCharges);
}

BOOL __fastcall SkillsAssChargeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return UnitTestPositionClear(hUnit, hTarget, 0);
}

static __inline BOOL SkillsAssChargeUp(GAME *ptGame, UNIT *hUnit, int nState, int nStat)
{
	STATLIST *ptList;
	int nEnd;
	int nLength;
	int nCharges;
	int nNew;

	ptList = (STATLIST *)StatsFindListByMask(hUnit, 16);
	nLength = SkillsGetTypeParamThree(254);
	nEnd = ptGame->nFrame + nLength;
	if (!ptList)
	{
		ptList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 18, nEnd, hUnit->eType, hUnit->dwId);
		if (!ptList)
			return FALSE;
		StatsSetListRemoveCallback(ptList, SkillsAssChargeEnd);
		StatsUnitLinkList(hUnit, ptList);
	}
	StatsSetListEndFrame(ptList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	nCharges = StatsListGetValueA(ptList, nStat);
	nNew = nCharges + 1;
	if (nNew > 3)
		nNew = 3;
	if (nCharges != nNew)
	{
		StatsListSetValueB(ptList, nStat, nNew);
		StatsListAddValue(ptList, 325, SkillsGetTypeParamFour(254));
		StatsUnitSetActiveStateBit(hUnit, nState, 1);
		StatsUnitSetActiveStateValue(hUnit, nState, 1);
	}
	return TRUE;
}

static __inline void SkillsAssAddCharge(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nStat, int nState)
{
	DAMAGE *ptHeld;

	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (ptHeld && (ptHeld->wFlags & 1))
		SkillsAssChargeUp(ptGame, hUnit, nState, nStat);
}

BOOL __fastcall SkillsAssTigerStrike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		SkillsAssAddCharge(ptGame, hUnit, hTarget, 318, 122);
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssCobraStrike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		SkillsAssAddCharge(ptGame, hUnit, hTarget, 319, 123);
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssPhoenixStrike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		SkillsAssAddCharge(ptGame, hUnit, hTarget, 320, 124);
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsAssChargeUpAt(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nStat);
static __inline BOOL SkillsAssFinisher(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nStat)
{
	UNIT *hTarget;
	DAMAGE *ptHeld;
	DAMAGE tDamage;
	int i;

	if ((hUnit->nSeqPos & ~255) < 2560)
	{
		hUnit->dwFlags0 &= ~64;
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
			if (ptHeld && (ptHeld->wFlags & 1))
				SkillsAssChargeUpAt(ptGame, hUnit, nSkill, nState, nStat);
			SUnitDmgDeliver(ptGame, hUnit, hTarget);
			SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		}
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			memset(&tDamage, 0, sizeof(tDamage));
			tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
			SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
			UnitTestPositionClear(hUnit, hTarget, 0);
		}
	}
	else
	{
		hUnit->dwFlags0 |= 64;
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			SkillsAssAddCharge(ptGame, hUnit, hTarget, nStat, nState);
			SUnitDmgDeliver(ptGame, hUnit, hTarget);
			SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsAssFistsOfFire(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsAssFinisher(ptGame, hUnit, 259, 125, 321);
}

BOOL __fastcall SkillsAssChargeUpAt(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nStat)
{
	STATLIST *ptList;
	int nEnd;
	int nLength;
	int nCharges;
	int nNew;

	ptList = (STATLIST *)StatsFindListByMask(hUnit, 16);
	nLength = SkillsGetTypeParamThree(254);
	nEnd = ptGame->nFrame + nLength;
	if (!ptList)
	{
		ptList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 18, nEnd, hUnit->eType, hUnit->dwId);
		if (!ptList)
			return FALSE;
		StatsSetListRemoveCallback(ptList, SkillsAssChargeEnd);
		StatsUnitLinkList(hUnit, ptList);
	}
	StatsSetListEndFrame(ptList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	nCharges = StatsListGetValueA(ptList, nStat);
	nNew = nCharges + 1;
	if (nNew > 3)
		nNew = 3;
	if (nCharges != nNew)
	{
		StatsListSetValueB(ptList, nStat, nNew);
		StatsListAddValue(ptList, 325, SkillsGetTypeParamFour(254));
		StatsUnitSetActiveStateBit(hUnit, nState, 1);
		StatsUnitSetActiveStateValue(hUnit, nState, 1);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssBladesOfIce(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsAssFinisher(ptGame, hUnit, 274, 126, 322);
}

BOOL __fastcall SkillsAssClawsOfThunder(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsAssFinisher(ptGame, hUnit, 269, 127, 323);
}

BOOL __fastcall SkillsAssBladeFuryStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hSkill;

	hSkill = (void *)SkillsFindByKey(hUnit, 266, -1);
#line 1683
	D2ASSERT(hSkill);
	if (!StatsGetState(hUnit, 12) && !SkillsSpendMana(hUnit, SkillsGetTypeParamThree(266) << 8))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, 0);
	return SkillsSorInfernoStart(ptGame, hUnit, 266, nLevel, 506);
}

BOOL __fastcall SkillsAssBladeFury(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	void *hSkill;
	BOOL fResult;
	int nX;
	int nY;
	int nCount;
	int i;

	hSkill = (void *)SkillsFindByKey(hUnit, 266, -1);
	fResult = FALSE;
#line 1709
	D2ASSERT(hSkill);
	hUnit->dwFlags0 &= ~64;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nCount = SkillsGetNodeScratchC(hSkill);
	if (!nCount)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 32;
		tCreate.eMissile = 506;
		tCreate.hSource = hUnit;
		tCreate.hSpawnLocation = hUnit;
		tCreate.nLevel = nLevel;
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		fResult = TRUE;
		nCount = SkillsGetTypeParamFour(266);
	}
	SkillsSetNodeScratchC(hSkill, nCount - 1);
	if (StatsGetState(hUnit, 12))
	{
		UnitSetAnimSequencePos(hUnit, 11);
		hUnit->nAnimLength = 2048;
	}
	return fResult;
}

static __inline void SkillsAssKickHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nSkill, int nLevel)
{
	DAMAGE tDamage;
	int nToHit;
	int i;

	memset(&tDamage, 0, sizeof(tDamage));
	nToHit = StatsUnitGetValue(hUnit, 325) + SkillsCalcToHitByLevel(nSkill, nLevel);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
		SkillsAssChargeBonus(hUnit, &tDamage);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
}

BOOL __fastcall SkillsAssDragonClawStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	SkillsAssKickHit(ptGame, hUnit, hTarget, 260, nLevel);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonClaw(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	DAMAGE *ptHeld;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (!ptHeld)
		return FALSE;
	if ((hUnit->nSeqPos & ~255) < 2560)
	{
		SkillsAssChargeRelease(ptGame, hUnit, ptHeld);
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
		SUnitDmgFreeHold(ptGame, hUnit, hTarget);
		SkillsAssKickHit(ptGame, hUnit, hTarget, 260, nLevel);
		hUnit->dwFlags0 &= ~64;
	}
	else
	{
		hUnit->dwFlags0 |= 64;
		SkillsAssChargeRelease(ptGame, hUnit, ptHeld);
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	}
	return TRUE;
}

static __inline void SkillsAssKickPhysical(UNIT *hUnit, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	int nMin;
	int nMax;
	int nPercent;
	int nRoll;
	int nRange;

	nPercent = ptDamage->dwDamagePercent;
	nMin = SkillsCalcValueA(nSkill, hUnit, nLevel);
	nMax = SkillsCalcValueB(nSkill, hUnit, nLevel);
	nMin += nMin * nPercent / 100;
	nMax += nMax * nPercent / 100;
	nRange = nMax - nMin;
	if (nRange)
		nRoll = (int)SeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	ptDamage->nPhysicalDamage = nRoll + nMin;
	ptDamage->nPhysicalDamage <<= ((SKILLSTXT *)DataTblsGetSkill(nSkill))->HitShift;
	ptDamage->dwFlags0 |= 2;
}

static __inline BOOL SkillsAssTailKick(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	DAMAGE tDamage;
	int nToHit;
	int i;

	nToHit = StatsUnitGetValue(hUnit, 325) + SkillsCalcToHitByLevel(270, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (!(tDamage.wFlags & 1))
		return FALSE;
	SkillsAssChargeBonus(hUnit, &tDamage);
	SkillsAssKickPhysical(hUnit, &tDamage, 270, nLevel);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonTailStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	void *hList;

	hList = (void *)StatsAllocList(ptGame->pMemPool, 4, 0, hUnit->eType, hUnit->dwId);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hList)
	{
		StatsUnitLinkList(hUnit, hList);
		StatsListSetValueB(hList, 68, SkillsGetTypeParamFour(270));
		UnitUpdateAnimRate(hUnit);
	}
	if (!hTarget)
		return FALSE;
	return SkillsAssTailKick(ptGame, hUnit, hTarget, nLevel);
}

BOOL __fastcall SkillsAssDragonTail(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	DAMAGE tDamage;
	DAMAGE tHeld;
	UNIT *hTarget;
	UNIT *hMissile;
	DAMAGE *ptHeld;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (!ptHeld)
		return FALSE;
	tHeld = *ptHeld;
	SkillsAssChargeRelease(ptGame, hUnit, ptHeld);
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	if (SUnitIsDead(hUnit))
		return TRUE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hTarget;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 533;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (!hMissile)
		return TRUE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nFireDamage = SkillsCalcParamOneByLevel(270, nLevel) * tHeld.nPhysicalDamage / 100;
	tDamage.wFlags = 9;
	SUnitDmgSplash(ptGame, hMissile, UnitGetX(hTarget), UnitGetY(hTarget), SkillsGetTypeParamThree(270), &tDamage, FALSE, FALSE, NULL, 0);
	MissModeCollide(ptGame, hMissile, NULL, FALSE);
	return TRUE;
}

static __inline void SkillsAssTalonKick(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, BOOL bLast)
{
	DAMAGE tDamage;
	int nToHit;
	int nPercent;
	int i;

	for (i = 0; i < (int)(sizeof(DAMAGE) / sizeof(DWORD)); i++)
		((DWORD *)&tDamage)[i] = 0;
	nToHit = StatsUnitGetValue(hUnit, 325) + SkillsCalcToHitByLevel(255, nLevel);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
	{
		if (bLast)
			tDamage.wFlags |= 8;
		nPercent = SkillsCalcParamOneByLevel(255, nLevel);
		tDamage.dwDamagePercent = nPercent;
		SkillsAssChargeBonus(hUnit, &tDamage);
		SkillsAssKickPhysical(hUnit, &tDamage, 270, nLevel);
	}
	tDamage.dwHitClass = 1;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
}

BOOL __fastcall SkillsAssDragonTalonStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *hSkill;
	int nKicks;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hTarget)
	{
		SkillsSetNodeScratchC(hSkill, 0);
		return FALSE;
	}
	if (!UnitTestPositionClear(hUnit, hTarget, 0))
		return FALSE;
	SkillsAssTalonKick(ptGame, hUnit, hTarget, nLevel, nLevel < 6);
	nKicks = 1;
	if (nLevel >= 6)
		nKicks = (nLevel >= 12) + 2;
	SkillsSetNodeScratchC(hSkill, nKicks);
	return TRUE;
}

BOOL __fastcall SkillsAssDragonTalon(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *hSkill;
	int nKicks;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	nKicks = SkillsGetNodeScratchC(hSkill);
	if (!hTarget)
		return FALSE;
	nKicks--;
	if (nKicks < 0)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, nKicks);
	SkillsAssChargeRelease(ptGame, hUnit, SUnitDmgFindHeld(hUnit, hTarget));
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	SkillsAssTalonKick(ptGame, hUnit, hTarget, nLevel, nKicks <= 0);
	if (nKicks)
	{
		hUnit->dwFlags0 &= ~64;
		SkillsSlowAnim(hUnit, 100);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssBladeShieldStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	void *hSkill;
	UNIT *hMissile;
	int nDuration;
	int i;

	hSkill = (void *)SkillsFindByKey(hUnit, 277, -1);
	nDuration = SkillsCalcParamOneByLevel(277, nLevel);
	if (!hSkill)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, ptGame->nFrame + nDuration);
	SkillsSetNodeScratchD(hSkill, 1);
	EventRemoveByType(ptGame, hUnit, 8);
	{
		int nX;
		int nY;

		if (SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		{
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.dwFlags = 32;
			tCreate.hSource = hUnit;
			tCreate.hSpawnLocation = hUnit;
			tCreate.nLevel = nLevel;
			tCreate.eMissile = 553;
			tCreate.nDX = nX;
			tCreate.nDY = nY;
			hMissile = MissilesCreate(ptGame, &tCreate);
			if (hMissile)
			{
				MissileSetRange(hMissile, 0);
				MissileSetScratchFirst(hMissile, SkillsGetTypeParamThree(277));
				MissileSetScratchSecond(hMissile, 0);
			}
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsAssBladeShield(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLFINDTARGET tTarget;
	UNITFINDDATA tFind;
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	void *hSkill;
	int nDelay;
	int nEnd;
	UNIT *hTarget;
	int nBonus;
	int nMin;
	int nMax;
	int i;

	hSkill = (void *)SkillsFindByKey(hUnit, 277, -1);
	nDelay = SkillsGetTypeParamThree(277);
	if (!hSkill)
		return FALSE;
	if (!StatsGetState(hUnit, 158))
		StatsUnitSetActiveStateBit(hUnit, 158, 1);
	nEnd = SkillsGetNodeScratchC(hSkill);
	if (ptGame->nFrame < nEnd)
		EventAdd(ptGame, hUnit, 8, ptGame->nFrame + nDelay);
	else
	{
		StatsUnitSetActiveStateBit(hUnit, 158, 0);
		SkillsSetNodeScratchD(hSkill, 0);
	}
	if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
		return TRUE;
	ptSkill = (SKILLSTXT *)DataTblsGetSkill(277);
	memset(&tTarget, 0, sizeof(tTarget));
	tTarget.dwFlags = 11;
	tTarget.hUnit = hUnit;
	tTarget.nX = UnitGetX(hUnit);
	tTarget.nY = UnitGetY(hUnit);
	tTarget.nRange = SkillsGetTypeParamFour(277);
	memset(&tFind, 0, sizeof(tFind));
	SkillsFindTargets(ptGame, &tTarget, &tFind);
	nBonus = SkillsCalcLevDamage(ptSkill->nSkillId, nLevel);
	nMin = (ptSkill->MinDam + nBonus) << ptSkill->HitShift;
	nMax = (ptSkill->MaxDam + nBonus) << ptSkill->HitShift;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.dwFlags0 = 2;
	tDamage.wFlags = 1;
	tDamage.nPhysicalDamage = SeedRand(&hUnit->tSeed, nMax - nMin) + nMin;
	tDamage.dwHitClass = 3;
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		hTarget = tFind.phUnitsArray[i];
		if (SUnitIsHostile(ptGame, hUnit, hTarget))
		{
			SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
			SUnitDmgDeliver(ptGame, hUnit, hTarget);
		}
	}
	UnitFindsFreeArray(&tFind);
	return TRUE;
}

static __inline void SkillsAssRemoveState(UNIT *hUnit, int nState)
{
	STATLIST *hList;

	hList = (STATLIST *)StatsFindListByState(hUnit, nState);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
		StatsUnitSetActiveStateBit(hUnit, nState, 0);
	}
}

BOOL __fastcall SkillsAssVenom(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	SKILLSTXT *ptSkill;
	STATLIST *hList;
	int i;

	SkillsAssRemoveState(hUnit, 157);
	SkillsAssRemoveState(hUnit, 159);
	SkillsAssRemoveState(hUnit, 31);
	ptSkill = (SKILLSTXT *)DataTblsGetSkill(278);
#line 2282
	D2ASSERT(ptSkill);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = 278;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamOneByLevel(278, nLevel);
	tState.dwStatId = 57;
	tState.nStatValue = SkillsCalcEMinByLevel(278, nLevel) << ptSkill->HitShift;
	tState.dwState = 31;
	hList = (STATLIST *)SkillsSetState(&tState);
	if (hList)
	{
		StatsListSetValueB(hList, 58, SkillsCalcEMaxByLevel(278, nLevel) << ptSkill->HitShift);
		StatsListSetValueB(hList, 59, SkillsCalcELenByLevel(278, nLevel));
	}
	return TRUE;
}

BOOL __fastcall SkillsAssFade(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	STATLIST *hList;
	int nResist;
	int i;

	nResist = SkillsCalcCurveParamOne(nLevel, 267);
	SkillsAssRemoveState(hUnit, 157);
	SkillsAssRemoveState(hUnit, 159);
	SkillsAssRemoveState(hUnit, 31);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = 267;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamFiveByLevel(267, nLevel);
	tState.dwStatId = 39;
	tState.nStatValue = SkillsCalcCurveParamOne(nLevel, 267);
	tState.dwState = 159;
	hList = (STATLIST *)SkillsSetState(&tState);
	if (hList)
	{
		StatsListSetValueB(hList, 39, nResist);
		StatsListSetValueB(hList, 41, nResist);
		StatsListSetValueB(hList, 43, nResist);
		StatsListSetValueB(hList, 45, nResist);
	}
	return TRUE;
}

BOOL __fastcall SkillsAssWakeOfInferno(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 415;
	tTrap.eMod = 32;
	tTrap.eMode = 8;
	tTrap.nSkill = 311;
	tTrap.fAlly = TRUE;
	hTrap = NULL;
	return SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
}

BOOL __fastcall SkillsAssDeathSentry(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	ASSTRAP tTrap;
	UNIT *hTrap;

	memset(&tTrap, 0, sizeof(tTrap));
	tTrap.hSource = hUnit;
	tTrap.nLevel = nLevel;
	tTrap.dwClassId = 416;
	tTrap.eMod = 32;
	tTrap.eMode = 8;
	tTrap.nSkill = 312;
	tTrap.fAlly = TRUE;
	hTrap = NULL;
	return SkillsAssCreateTrap(ptGame, &tTrap, &hTrap);
}

BOOL __fastcall SkillsAssShadowWarrior(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	const SKILLINITITEM *ptInitItem;
	UNIT *hPet;
	UNIT *hRight;
	UNIT *hLeft;
	INVENTORY *ptInventory;
	int nItemLevel;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 417;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 1;
	tSummon.dwPetType = 16;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	if (nLevel > 1)
	{
		DWORD dwStats;
		int nCount;
		int nLifePct;
		int nValue1;
		int nValue2;
		int nLife;

		nCount = nLevel - 1;
		nLifePct = SkillsGetTypeParamOne(268) * nCount;
		nValue1 = SkillsGetTypeParamTwo(268) * nCount;
		nValue2 = SkillsGetTypeParamThree(268) * nCount;
		nLife = StatsUnitCalcMaxHp(hPet);
		nLife += nLife * nLifePct / 100;
		StatsUnitSetValue(hPet, 7, nLife);
		StatsUnitSetValue(hPet, 6, nLife);
		dwStats = (DWORD)(STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hPet->eType, hPet->dwId);
		if (dwStats)
		{
			StatsUnitLinkList(hPet, (STATLIST *)dwStats);
			StatsListSetValueB((STATLIST *)dwStats, 119, nValue1);
			StatsListSetValueB((STATLIST *)dwStats, 171, nValue2);
			MonsterUniqueAddMod(ptGame, hPet, 42, TRUE);
		}
	}
	nItemLevel = SkillsGetTypeParamSix(268) * (nLevel + 1) + 5;
	if (nItemLevel > 99)
		nItemLevel = 99;
	for (i = 0; i < 2; i++)
	{
		ptInitItem = &sgatShadowWarriorItems[i];
#line 2406
		D2ASSERT(ptInitItem);
		MonsterAddInitItem(ptGame, hPet, ptInitItem, nItemLevel, 4);
	}
	ptInventory = hUnit->ptInventory;
	hRight = (UNIT *)INVENTORYGetLocSlot(ptInventory, 3);
	hLeft = (UNIT *)INVENTORYGetLocSlot(ptInventory, 1);
	if (hRight)
	{
		SKILLINITITEM tItem;

		tItem.bLocation = 3;
		tItem.dwCode = ITEMSGetTypeCode(hRight);
		MonsterAddInitItem(ptGame, hPet, &tItem, nItemLevel, 4);
	}
	if (hLeft)
	{
		SKILLINITITEM tItem;

		tItem.bLocation = 1;
		tItem.dwCode = ITEMSGetTypeCode(hLeft);
		MonsterAddInitItem(ptGame, hPet, &tItem, nItemLevel, 4);
	}
	EventRemoveByType(ptGame, hPet, 2);
	EventAdd(ptGame, hPet, 2, ptGame->nFrame + 20);
	StatsUnitSetActiveStateBit(hPet, 119, 1);
	UnitSetLinkedUnit(hPet, (DWORD *)hUnit);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsAssShadowMaster(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	const SKILLINITITEM *ptInitItem;
	UNIT *hPet;
	UNIT *hRight;
	UNIT *hLeft;
	INVENTORY *ptInventory;
	int nItemLevel;
	int nItems;
	int nQuality;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 418;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 1;
	tSummon.dwPetType = 16;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	if (nLevel > 1)
	{
		DWORD dwStats;
		int nCount;
		int nLifePct;
		int nValue;
		int nResist;
		int nLife;

		nCount = nLevel - 1;
		nLifePct = SkillsGetTypeParamOne(279) * nCount;
		nValue = SkillsGetTypeParamTwo(279) * nCount;
		nResist = SkillsCalcCurveParamThree(nCount, 279);
		nLife = StatsUnitCalcMaxHp(hPet);
		nLife += nLife * nLifePct / 100;
		StatsUnitSetValue(hPet, 7, nLife);
		StatsUnitSetValue(hPet, 6, nLife);
		dwStats = (DWORD)(STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hPet->eType, hPet->dwId);
		if (dwStats)
		{
			StatsUnitLinkList(hPet, (STATLIST *)dwStats);
			StatsListSetValueB((STATLIST *)dwStats, 119, nValue);
			StatsListSetValueB((STATLIST *)dwStats, 39, nResist);
			StatsListSetValueB((STATLIST *)dwStats, 41, nResist);
			StatsListSetValueB((STATLIST *)dwStats, 43, nResist);
			StatsListSetValueB((STATLIST *)dwStats, 45, nResist);
			MonsterUniqueAddMod(ptGame, hPet, 42, TRUE);
		}
	}
	nItems = 2;
	if (nLevel > 16)
		nItems = 6;
	else if (nLevel > 12)
		nItems = 5;
	else if (nLevel > 8)
		nItems = 4;
	else if (nLevel > 4)
		nItems = 3;
	nQuality = 3;
	if (nLevel > 10)
		nQuality = 6;
	else if (nLevel > 5)
		nQuality = 4;
	nItemLevel = SkillsGetTypeParamSix(279) * (nLevel + 1) + 15;
	if (nItemLevel > 99)
		nItemLevel = 99;
	for (i = 0; i < nItems; i++)
	{
		ptInitItem = &sgatShadowMasterItems[i][SeedRand(&hPet->tSeed, 3)];
#line 2571
		D2ASSERT(ptInitItem);
		MonsterAddInitItem(ptGame, hPet, ptInitItem, nItemLevel, nQuality);
	}
	ptInventory = hUnit->ptInventory;
	hRight = (UNIT *)INVENTORYGetLocSlot(ptInventory, 3);
	hLeft = (UNIT *)INVENTORYGetLocSlot(ptInventory, 1);
	if (hRight)
	{
		SKILLINITITEM tItem;

		tItem.bLocation = 3;
		tItem.dwCode = ITEMSGetTypeCode(hRight);
		MonsterAddInitItem(ptGame, hPet, &tItem, nItemLevel, nQuality);
	}
	if (hLeft)
	{
		SKILLINITITEM tItem;

		tItem.bLocation = 1;
		tItem.dwCode = ITEMSGetTypeCode(hLeft);
		MonsterAddInitItem(ptGame, hPet, &tItem, nItemLevel, nQuality);
	}
	EventRemoveByType(ptGame, hPet, 2);
	EventAdd(ptGame, hPet, 2, ptGame->nFrame + 20);
	StatsUnitSetActiveStateBit(hPet, 119, 1);
	UnitSetLinkedUnit(hPet, (DWORD *)hUnit);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsAssBurstOfSpeed(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	STATLIST *hList;
	int i;

	SkillsAssRemoveState(hUnit, 157);
	SkillsAssRemoveState(hUnit, 159);
	SkillsAssRemoveState(hUnit, 31);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = 258;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamFiveByLevel(258, nLevel);
	tState.dwStatId = 67;
	tState.nStatValue = SkillsCalcCurveParamOne(nLevel, 258);
	tState.dwState = 157;
	hList = (STATLIST *)SkillsSetState(&tState);
	if (hList)
		StatsListSetValueA(hList, 68, SkillsCalcCurveParamThree(nLevel, 258));
	return TRUE;
}

BOOL __fastcall SkillsAssHasTarget(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SUnitGetTarget(ptGame, hUnit) != NULL;
}

static __inline void SkillsAssFlightKick(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	DAMAGE tDamage;
	int nToHit;
	int i;

	memset(&tDamage, 0, sizeof(tDamage));
	nToHit = StatsUnitGetValue(hUnit, 325) + SkillsCalcToHitByLevel(275, nLevel);
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
	{
		tDamage.dwDamagePercent = SkillsCalcParamOneByLevel(275, nLevel);
		SkillsAssChargeBonus(hUnit, &tDamage);
		SkillsAssKickPhysical(hUnit, &tDamage, 275, nLevel);
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
}

static __inline void *SkillsAssFlightRoom(GAME *ptGame, UNIT *hUnit, UNIT **phTarget)
{
	*phTarget = SUnitGetTarget(ptGame, hUnit);
	return (void *)UnitGetPathRoom(hUnit);
}

BOOL __fastcall SkillsAssDragonFlight(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	GAMEROOM *hRoom;
	int nX;
	int nY;

	hRoom = (GAMEROOM *)SkillsAssFlightRoom(ptGame, hUnit, &hTarget);
	if (!hTarget)
		return FALSE;
	if ((hUnit->nSeqPos & ~255) < 3072)
	{
		if (!hRoom)
			return FALSE;
		hUnit->dwFlags0 &= ~64;
		SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
		if (DungeonRoomGetLevelId(hRoom) == 73 && UnitTestLineBlockedToPoint(hUnit, nX, nY, 2052))
			return FALSE;
		SUnitMoveToRoom(ptGame, hUnit, NULL, nX, nY, FALSE, FALSE);
		return TRUE;
	}
	SkillsAssFlightKick(ptGame, hUnit, hTarget, nLevel);
	SkillsAssChargeRelease(ptGame, hUnit, SUnitDmgFindHeld(hUnit, hTarget));
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	return TRUE;
}

static SKILLCHART sgptSkillChart[NUM_ASSASSIN_SKILLS] =
	{
		{NULL, SkillsThrowMissile385, SKILLCHART_NOMISSILE},
		{NULL, NULL, SKILLCHART_NOMISSILE},
		{SkillsAssHammerStart, SkillsAssPsychicHammer, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssTigerStrike, SKILLCHART_NOMISSILE},
		{SkillsAssDragonTalonStart, SkillsAssDragonTalon, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssFanVolley, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssBladeSentinel, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssBurstOfSpeed, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssFistsOfFire, SKILLCHART_NOMISSILE},
		{SkillsAssDragonClawStart, SkillsAssDragonClaw, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssChargedBoltSentry, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssWakeOfFire, SKILLCHART_NOMISSILE},
		{NULL, NULL, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssCloakOfShadows, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssCobraStrike, SKILLCHART_NOMISSILE},
		{SkillsAssBladeFuryStart, SkillsAssBladeFury, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssFade, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssShadowWarrior, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssClawsOfThunder, SKILLCHART_NOMISSILE},
		{SkillsAssDragonTailStart, SkillsAssDragonTail, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssLightningSentry, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssWakeOfInferno, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssMindBlast, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssBladesOfIce, SKILLCHART_NOMISSILE},
		{SkillsAssHasTarget, SkillsAssDragonFlight, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssDeathSentry, SKILLCHART_NOMISSILE},
		{SkillsAssBladeShieldStart, SkillsAssBladeShield, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssVenom, SKILLCHART_NOMISSILE},
		{NULL, SkillsAssShadowMaster, SKILLCHART_NOMISSILE},
		{SkillsAssChargeStart, SkillsAssPhoenixStrike, SKILLCHART_NOMISSILE},
};
BOOL __fastcall SkillsAssStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
#line 2903
	D2ASSERT(nSkillId >= SKILL_ASSASSIN_START);
#line 2904
	D2ASSERT(nSkillId - SKILL_ASSASSIN_START < NUM_ASSASSIN_SKILLS);
	if (hUnit->eType == UNIT_MONSTER)
		MonsterEvalSetDamage(hUnit, 4);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_ASSASSIN_START].pfnStart)
	{
		if (sgptSkillChart[nSkillId - SKILL_ASSASSIN_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(ptGame, hUnit);
		else
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsAssUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	MISSILESTXT *ptStats;
	int nAssassinSkillId;

	nAssassinSkillId = nSkillId - SKILL_ASSASSIN_START;
#line 2936
	D2ASSERT(nAssassinSkillId >= 0);
#line 2937
	D2ASSERT(nAssassinSkillId < NUM_ASSASSIN_SKILLS);
	if (sgptSkillChart[nAssassinSkillId].pfnUse)
	{
		hUnit->dwFlags0 |= 64;
		if (sgptSkillChart[nAssassinSkillId].pfnUse(ptGame, hUnit, nLevel))
		{
			if (!sgptSkillChart[nAssassinSkillId].pfnStart)
				SkillsUseMana(ptGame, hUnit);
		}
		else
			return FALSE;
	}
	if (sgptSkillChart[nAssassinSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptStats = (MISSILESTXT *)MissileTblsGetMissile(sgptSkillChart[nAssassinSkillId].nMissile);
#line 2955
		D2ASSERT(ptStats);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nAssassinSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptStats->Qty);
		if (!sgptSkillChart[nAssassinSkillId].pfnStart)
			SkillsUseMana(ptGame, hUnit);
	}
	return TRUE;
}
