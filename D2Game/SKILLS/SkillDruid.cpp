#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillDruid.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../MISSILES/Missiles.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "Skills.h"
#include "SkillDruid.h"
#include "../GAME/Targets.h"
#include "../PLAYER/PlayerPets.h"
#include "SkillSor.h"
#include "SkillBar.h"
#include "SkillAma.h"
#include "SkilPal.h"
#include "MinMax.h"
#include "SkillCurse.h"

#define SKILL_DRUID_START 221
#define NUM_DRUID_SKILLS 30
#define UNIT_STATE_WOLF 139
#define UNIT_STATE_BEAR 140
#define UnitGetType(hUnit) ((hUnit)->eType)
#define UnitGetClass(hUnit) ((hUnit)->dwClassId)
#define MONSTERCLASS_DRUID_SPIRITWOLF 420
#define MONSTERCLASS_DRUID_FENRIS 421
#define MONSTERCLASS_DRUID_BEAR 428
typedef void(__fastcall *PFNDRUIDCHARGE)(void *hList, int nLevel, int nCount);
#define D2ASSERTEXPR(expr) ((expr) ? (void)0 : (FogAssert(#expr, D2_THIS_FILE, __LINE__), exit(-1)))

static __inline BOOL SkillsDruidEndShape(UNIT *hUnit)
{
	BOOL fEnded;

	fEnded = FALSE;
	if (StatsGetState(hUnit, UNIT_STATE_WOLF))
	{
		SkillsEndWolfForm(hUnit);
#line 158
		D2ASSERT(!StatsGetState (hUnit, UNIT_STATE_BEAR));
		fEnded = TRUE;
	}
	if (!fEnded && StatsGetState(hUnit, UNIT_STATE_BEAR))
	{
		SkillsEndBearForm(hUnit);
#line 165
		D2ASSERT(!StatsGetState (hUnit, UNIT_STATE_WOLF));
		fEnded = TRUE;
	}
	return fEnded;
}

static __inline BOOL SkillsDruidLeaveShape(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	if (SkillsDruidEndShape(hUnit))
	{
		SkillsStartSkillDelay(ptGame, hUnit, nSkill);
		return TRUE;
	}
	return FALSE;
}

void __fastcall SkillsDruidWolfEnd(UNIT *hUnit, DWORD dwState);

BOOL __fastcall SkillsDruidWerewolf(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	STATLIST *hList;
	int nLength;

	hUnit->dwFlags0 |= 64;
	if (SkillsDruidLeaveShape(ptGame, hUnit, 223))
		return FALSE;
	nLength = SkillsGetFormLength(hUnit);
	hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nLength + ptGame->nFrame, hUnit->eType, hUnit->dwId);
	StatsSetListRemoveCallback(hList, SkillsDruidWolfEnd);
	EventAdd(ptGame, hUnit, 12, ptGame->nFrame + nLength);
#line 209
	D2ASSERT(!StatsGetState (hUnit, UNIT_STATE_WOLF));
	SkillsSetWolfForm(hUnit, hList, nLevel);
	return TRUE;
}

void __fastcall SkillsDruidWolfEnd(UNIT *hUnit, DWORD dwState)
{
	STATLIST *hList;

	hList = (STATLIST *)StatsFindListByState(hUnit, 120);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	if (StatsGetState(hUnit, UNIT_STATE_WOLF))
		SkillsEndWolfForm(hUnit);
}

BOOL __fastcall SkillsWerewolfAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILL *hSkill;
	UNIT *hTarget;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	SkillsSetNodeFlags(hSkill, 8);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(223, nLevel));
	tDamage.dwHitClass = 1;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

void __fastcall SkillsDruidBearEnd(UNIT *hUnit, DWORD dwState);

BOOL __fastcall SkillsDruidWerebear(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	STATLIST *hList;
	int nLength;

	hUnit->dwFlags0 |= 64;
	if (SkillsDruidEndShape(hUnit))
	{
		SkillsStartSkillDelay(ptGame, hUnit, 228);
		return FALSE;
	}
	nLength = SkillsGetFormLength(hUnit);
	hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, ptGame->nFrame + nLength, hUnit->eType, hUnit->dwId);
	StatsSetListRemoveCallback(hList, SkillsDruidBearEnd);
	EventAdd(ptGame, hUnit, 12, ptGame->nFrame + nLength);
#line 303
	D2ASSERT(!StatsGetState (hUnit, UNIT_STATE_BEAR));
	SkillsSetBearForm(hUnit, hList, nLevel);
	return TRUE;
}

void __fastcall SkillsDruidBearEnd(UNIT *hUnit, DWORD dwState)
{
	STATLIST *hList;

	hList = (STATLIST *)StatsFindListByState(hUnit, 117);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
	if (StatsGetState(hUnit, UNIT_STATE_BEAR))
		SkillsEndBearForm(hUnit);
}

BOOL __fastcall SkillsWerebearAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *hSkill;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	SkillsSetNodeFlags(hSkill, 8);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(228, nLevel));
	tDamage.dwHitClass = 1;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsDruidRaven(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nPetLevel;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 419;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 10;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	hPet->dwFlags0 &= ~4;
	nPetLevel = nLevel + StatsUnitGetValue(hUnit, 12) + SkillsGetTypeParamOne(221);
	if (nPetLevel <= 0)
		nPetLevel = 1;
	StatsUnitSetValue(hPet, 12, nPetLevel);
	StatsUnitSetValue(hPet, 74, 0);
	return TRUE;
}

static __inline void SkillsDruidRemovePets(GAME *ptGame, UNIT *hUnit, int nPetType)
{
	UNIT *hPet;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	for (hPet = PlayerPetsFind(ptGame, hUnit, nPetType, 1); hPet; hPet = PlayerPetsFind(ptGame, hUnit, nPetType, 1))
		PlayerPetsRemove(ptGame, hUnit, hPet->dwId, TRUE);
}

void __fastcall SkillsDruidPetBonus(UNIT *hUnit, UNIT *hPet);
BOOL __fastcall SkillsDruidSpiritWolf(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nValue;
	int i;

	hUnit->dwFlags0 |= 64;
	for (i = 0; i < (int)(sizeof(SKILLSUMMON) / sizeof(DWORD)); i++)
		((DWORD *)&tSummon)[i] = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 420;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 11;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	SkillsDruidPetBonus(hUnit, hPet);
	if (nLevel)
	{
		nValue = StatsUnitGetValue(hPet, 16);
		nValue += SkillsGetTypeParamFour(227) * nLevel;
		StatsUnitSetValue(hPet, 16, nValue);
	}
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	SkillsDruidRemovePets(ptGame, hUnit, 15);
	SkillsDruidRemovePets(ptGame, hUnit, 12);
	return TRUE;
}

void __fastcall SkillsDruidPetBonus(UNIT *hUnit, UNIT *hPet)
{
	int nWolfLevel;
	int nDireLevel;
	int nBearLevel;
	void *hWolf;
	void *hDire;
	void *hBear;
	int nPercent;
	int nLife;
	int nValue;
	int nBonus;

	hWolf = (void *)SkillsFindByKey(hUnit, 227, -1);
	hDire = (void *)SkillsFindByKey(hUnit, 237, -1);
	hBear = (void *)SkillsFindByKey(hUnit, 247, -1);
	nWolfLevel = SkillsCalcNodeLevel(hUnit, hWolf, 1);
	nDireLevel = SkillsCalcNodeLevel(hUnit, hDire, 1);
	nBearLevel = SkillsCalcNodeLevel(hUnit, hBear, 1);
#line 393
	D2ASSERT(UnitGetType (hPet) == UNIT_MONSTER);
#line 396
	D2ASSERT(UnitGetClass (hPet) == MONSTERCLASS_DRUID_SPIRITWOLF || UnitGetClass (hPet) == MONSTERCLASS_DRUID_FENRIS || UnitGetClass (hPet) == MONSTERCLASS_DRUID_BEAR);
	if (nWolfLevel)
	{
		nBonus = SkillsCalcParamOneByLevel(227, nWolfLevel);
		nValue = StatsUnitGetBaseValue(hPet, 19) + nBonus;
		StatsUnitSetValue(hPet, 19, nValue);
		nBonus = SkillsCalcParamFiveByLevel(227, nWolfLevel);
		nValue = StatsUnitGetBaseValue(hPet, 16) + nBonus;
		StatsUnitSetValue(hPet, 16, nValue);
	}
	if (nDireLevel)
	{
		nPercent = SkillsCalcParamOneByLevel(237, nDireLevel);
		nLife = StatsUnitCalcMaxHp(hPet);
		nBonus = nLife * nPercent / 100;
		nLife += nBonus;
		StatsUnitSetValue(hPet, 7, nLife);
		StatsUnitSetValue(hPet, 6, nLife);
	}
	if (nBearLevel)
	{
		nBonus = SkillsCalcParamOneByLevel(247, nBearLevel);
		nValue = StatsUnitGetBaseValue(hPet, 25) + nBonus;
		StatsUnitSetValue(hPet, 25, nValue);
	}
	StatsUnitSetValue(hPet, 12, StatsUnitGetValue(hUnit, 12));
}

BOOL __fastcall SkillsDruidDireWolf(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nValue;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 421;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 12;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	SkillsDruidPetBonus(hUnit, hPet);
	if (nLevel)
	{
		nValue = StatsUnitGetValue(hPet, 16);
		nValue += SkillsGetTypeParamSix(237) * nLevel;
		StatsUnitSetValue(hPet, 16, nValue);
	}
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	SkillsDruidRemovePets(ptGame, hUnit, 15);
	SkillsDruidRemovePets(ptGame, hUnit, 11);
	return TRUE;
}

BOOL __fastcall SkillsDruidGrizzly(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = 428;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 15;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	SkillsDruidPetBonus(hUnit, hPet);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	SkillsDruidRemovePets(ptGame, hUnit, 11);
	SkillsDruidRemovePets(ptGame, hUnit, 12);
	return TRUE;
}

static BOOL __fastcall SkillsDruidMissileFan(GAME *ptGame, UNIT *hUnit, int nMissile, int nCount, int nLevel, BOOL fFirstAtAim);

void __fastcall SkillsDruidModifyPath(UNIT *hMissile, DWORD dwIndex);

static BOOL __fastcall SkillsDruidMissileFan(GAME *ptGame, UNIT *hUnit, int nMissile, int nCount, int nLevel, BOOL fFirstAtAim)
{
	MISSILECREATE tCreateMissile;
	int i;

	hUnit->dwFlags0 |= 64;
	if (fFirstAtAim)
	{
		SkillsCreateMissile(ptGame, nMissile, hUnit, nLevel, 0, 0, 0, 0, FALSE);
		nCount--;
	}
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.nX = UnitGetX(hUnit);
	tCreateMissile.nY = UnitGetY(hUnit);
	tCreateMissile.pfnModify = SkillsDruidModifyPath;
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.eMissile = nMissile;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreateMissile.nDX, &tCreateMissile.nDY))
		return FALSE;
#line 89
	D2ASSERTEXPR(tCreateMissile.nDX && tCreateMissile.nDY);
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = i;
		MissilesCreate(ptGame, &tCreateMissile);
	}
	return TRUE;
}

BOOL __fastcall SkillsFirestorm(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nCount;

	nCount = SkillsCalcParamOneByLevel(225, nLevel);
	return SkillsDruidMissileFan(ptGame, hUnit, 458, nCount, nLevel, TRUE);
}

void __fastcall SkillsDruidModifyPath(UNIT *hMissile, DWORD dwIndex)
{
	PATH *hPath;
	D2SEED *ptSeed;
	int nRange;
	int nDist;

	if (!hMissile)
		return;
	hPath = hMissile->ptPath;
	ptSeed = &hMissile->tSeed;
	SeedSet(ptSeed, PathGetTargetX(hPath) + dwIndex);
	nRange = MissileGetRange(hMissile);
	nRange += SeedRand(ptSeed, nRange);
	nDist = nRange;
	if (nRange >= 78)
		nDist = 77;
	MissileSetRange(hMissile, nRange);
	MissileSetRangeLeft(hMissile, nRange);
	MissileSetActivateAt(hMissile, nRange);
	PathSetType(hPath, 10);
	PathSetDistMax(hPath, nDist);
	PathCompute(hPath, hMissile, 0);
}

BOOL __fastcall SkillsTwister(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nCount;

	nCount = SkillsGetTypeParamOne(240);
	return SkillsDruidMissileFan(ptGame, hUnit, 477, nCount, nLevel, FALSE);
}

BOOL __fastcall SkillsTornado(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsDruidMissileFan(ptGame, hUnit, 478, 1, nLevel, FALSE);
}

UNIT *__fastcall SkillsDruidSummonSpirit(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkill, int nClass, int nPetSkill);
BOOL __fastcall SkillsDruidSpiritOfBarbs(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsDruidSummonSpirit(ptGame, hUnit, nLevel, 246, 422, 296) != NULL;
}

UNIT *__fastcall SkillsDruidSummonSpirit(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkill, int nClass, int nPetSkill)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nX;
	int nY;
	int nPetLevel;
	int nSkillLevel;
	int nLife;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 1;
	tSummon.dwPetType = 13;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return NULL;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return NULL;
	nPetLevel = StatsUnitGetValue(hUnit, 12);
	if (nPetLevel <= 0)
		nPetLevel = 1;
	StatsUnitSetValue(hPet, 12, nPetLevel);
	StatsUnitSetValue(hPet, 45, 100);
	StatsUnitSetValue(hPet, 46, 100);
	nSkillLevel = nLevel;
	if (nSkillLevel > 20)
		nSkillLevel = 20;
	if (nPetSkill)
	{
		SkillsSetLevel(hPet, nPetSkill, nSkillLevel, 0);
		SkillsSetCurrent(hPet, FALSE, nPetSkill, -1);
	}
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	if (nSkillLevel > 1)
	{
		nLife = StatsUnitCalcMaxHp(hPet);
		nLife += (int)SkillsGetTypeParamOne(nSkill) * (nPetLevel - 1) * nLife / 100;
		StatsUnitSetValue(hPet, 6, nLife);
		StatsUnitSetValue(hPet, 7, nLife);
	}
	return hPet;
}

BOOL __fastcall SkillsDruidWolverine(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsDruidSummonSpirit(ptGame, hUnit, nLevel, 236, 423, 297) != NULL;
}

static __inline BOOL SkillsDruidAddBiteState(GAME *ptGame, UNIT *hOwner, UNIT *hTarget, int nFrames, int nLevel)
{
	MISSILECREATE tCreate;
	STATLIST *hList;
	UNIT *hMissile;
	int nEnd;
	int i;

#line 795
	D2ASSERT(nLevel);
	nEnd = ptGame->nFrame + nFrames;
	if (!StatsFindListByState(hTarget, 112))
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hTarget->eType, hTarget->dwId);
		if (hList)
		{
			StatsSetListState(hList, 112);
			StatsSetListRemoveCallback(hList, SkillsStateRemove);
			StatsUnitLinkList(hTarget, hList);
			StatsUnitSetActiveStateBit(hTarget, 112, 1);
			EventAdd(ptGame, hTarget, 12, nEnd);
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.dwFlags = 32768;
			tCreate.eMissile = 515;
			tCreate.hSource = hTarget;
			tCreate.hSpawnLocation = hTarget;
			tCreate.nLevel = nLevel;
			tCreate.nRange = nFrames;
			hMissile = MissilesCreate(ptGame, &tCreate);
			if (hMissile)
			{
				MissileSetScratchFirst(hMissile, hOwner->eType);
				MissileSetScratchSecond(hMissile, hOwner->dwId);
			}
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsDruidMissileHit(GAME *ptGame, UNIT *hOwner, UNIT *hTarget, int nFrames, int nLevel)
{
	return SkillsDruidAddBiteState(ptGame, hOwner, hTarget, nFrames, nLevel);
}

static __inline void SkillsDruidHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage)
{
	ptDamage->wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
}

BOOL __fastcall SkillsDruidRabiesStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILL *hSkill;
	UNIT *hTarget;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill || !StatsGetState(hUnit, UNIT_STATE_WOLF))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || StatsGetState(hTarget, 112))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, 0);
	SkillsDruidHit(ptGame, hUnit, hTarget, &tDamage);
	if (!(tDamage.wFlags & 1))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, 1);
	return TRUE;
}

BOOL __fastcall SkillsDruidRabies(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;
	STATLIST *hList;
	UNIT *hTarget;
	int nLength;
	int nPoisonLength;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hSkill)
		return FALSE;
	if (!SkillsGetNodeScratchC(hSkill))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, 0);
	if (!hTarget)
		return FALSE;
	if (StatsGetState(hTarget, 112))
	{
		hList = (STATLIST *)StatsFindListByState(hTarget, 112);
		if (hList)
		{
			StatsUnitUnlinkList(hTarget, hList);
			StatsListFree(hList);
		}
		StatsUnitSetActiveStateBit(hTarget, 112, 0);
	}
	nLength = SkillsCalcELenByLevel(238, nLevel);
	SkillsDruidAddBiteState(ptGame, hUnit, hTarget, nLength, nLevel);
	{
		DAMAGE tDamage;
		int i;

		nPoisonLength = nLength;
		if (nPoisonLength < 10)
			nPoisonLength = 10;
		memset(&tDamage, 0, sizeof(tDamage));
		SkillsElemDamage(hUnit, &tDamage, 238, nLevel);
		tDamage.dwFlags0 = 2;
		tDamage.wFlags = 1;
		tDamage.nPoisonLength = nPoisonLength;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
		return TRUE;
	}
}

void __fastcall SkillsDruidLifeStateEnd(UNIT *hUnit, DWORD dwState);

void __fastcall SkillsDruidOakSageAffect(GAME *ptGame, UNIT *hTarget, int nLevel)
{
	MONSTATSTXT *ptStats;
	STATLIST *hList;
	int nDuration;
	int nPercent;

	hList = (STATLIST *)StatsFindListByState(hTarget, 149);
	nDuration = SkillsGetTypeParamThree(226);
	nPercent = SkillsCalcParamOneByLevel(226, nLevel);
	if (hTarget->eType == UNIT_MONSTER && hTarget->dwClassId == 424)
		return;
	if (hTarget->eType == UNIT_MONSTER)
	{
		ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId);
		if (ptStats && (ptStats->bIsNPC || !ptStats->bIsAtt))
			return;
	}
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, ptGame->nFrame + nDuration, hTarget->eType, hTarget->dwId);
#line 987
		D2ASSERT(hList);
		StatsSetListState(hList, 149);
		StatsSetListRemoveCallback(hList, SkillsDruidLifeStateEnd);
		SkillsSetLifeState(hTarget, hList, nPercent);
	}
	StatsSetListEndFrame(hList, nDuration + ptGame->nFrame);
	EventAdd(ptGame, hTarget, 12, nDuration + ptGame->nFrame);
}

void __fastcall SkillsDruidLifeStateEnd(UNIT *hUnit, DWORD dwState)
{
	SkillsEndLifeState(hUnit);
}

BOOL __fastcall SkillsDruidOakSage(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsDruidSummonSpirit(ptGame, hUnit, nLevel, 226, 424, 298) != NULL;
}

UNIT *__fastcall SkillsDruidSummonVine(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkill, int nClass);

BOOL __fastcall SkillsDruidPoppy(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return (BOOL)SkillsDruidSummonVine(ptGame, hUnit, nLevel, 222, 425);
}

UNIT *__fastcall SkillsDruidSummonVine(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkill, int nClass)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	int nLife;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags = 0;
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = nClass;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 8;
	tSummon.dwPetType = 14;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (hPet)
	{
		if (nLevel > 1)
		{
			nLife = StatsUnitCalcMaxHp(hPet);
			nLife += (int)SkillsGetTypeParamThree(nSkill) * (nLevel - 1) * nLife / 100;
			StatsUnitSetValue(hPet, 7, nLife);
			StatsUnitSetValue(hPet, 6, nLife);
		}
		TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
		StatsUnitSetActiveStateBit(hPet, 150, 1);
		SkillsSetSkillLevel(hPet, 294, nLevel, 0);
		if (nClass >= 426 && nClass <= 427)
			SkillsSetSkillLevel(hPet, 307, nLevel, 0);
	}
	return hPet;
}

BOOL __fastcall SkillsDruidCarrionVine(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return (BOOL)SkillsDruidSummonVine(ptGame, hUnit, nLevel, 231, 426);
}

BOOL __fastcall SkillsDruidSolarCreeper(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return (BOOL)SkillsDruidSummonVine(ptGame, hUnit, nLevel, 241, 427);
}

BOOL __fastcall SkillsDruidHunger(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int nLifeDrain;
	int nManaDrain;
	int nPercent;
	int nToHit;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	nLifeDrain = SkillsCalcCurveParamOne(nLevel, 242);
	nManaDrain = SkillsCalcCurveParamThree(nLevel, 242);
	nPercent = SkillsGetTypeParamFive(242);
	nToHit = SkillsCalcToHitByLevel(242, nLevel);
	hUnit->dwFlags0 |= 64;
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
	{
		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, TRUE, 0, 0, 0, 0);
		tDamage.nPhysicalDamage += tDamage.nPhysicalDamage * nPercent / 100;
		tDamage.dwFlags0 |= 1;
		tDamage.nLifeDrain += nLifeDrain;
		tDamage.nManaDrain += nManaDrain;
		SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	}
	return TRUE;
}

BOOL __fastcall SkillsDruidShockWave(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	hUnit->dwFlags0 |= 64;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nDX = nX - UnitGetX(hUnit);
	nDY = nY - UnitGetY(hUnit);
	SkillsStepLengthen(&nDX, &nDY);
	SkillsStepTurn(&nDX, &nDY);
	nX -= 2 * nDX;
	nY -= 2 * nDY;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.dwFlags = 32;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 511;
	for (i = 5; i; i--)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		nX += nDX;
		nY += nDY;
	}
	return TRUE;
}

static __inline int SkillsDruidArcticMissile(UNIT *hUnit)
{
	if (hUnit->eType == UNIT_PLAYER)
		return 459;
	if (hUnit->eType == UNIT_MONSTER)
	{
		switch (MonsterUnitGetTypeLocalIndex(hUnit))
		{
		case 501:
		case 526:
			return 493;
		}
	}
	return 459;
}

BOOL __fastcall SkillsDruidArcticBlastStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	if (!StatsGetState(hUnit, 12) && !SkillsSpendMana(hUnit, SkillsGetTypeParamThree(230) << 8))
		return FALSE;
	return SkillsSorInfernoStart(ptGame, hUnit, 230, nLevel, SkillsDruidArcticMissile(hUnit));
}

BOOL __fastcall SkillsDruidArcticBlast(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsInferno(ptGame, hUnit, 230, nLevel, SkillsDruidArcticMissile(hUnit));
}

void __fastcall SUnitDmgSkillDamage(UNIT *hUnit, int nSkill, int nLevel, DAMAGE *ptDamage, int nPercent, int nAdd);

BOOL __fastcall SkillsDruidFireClawsStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILL *hSkill;
	UNIT *hTarget;
	int nToHit;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || !hSkill || !SkillsGetNodeTypeRecord(hSkill))
		return FALSE;
	SkillsSetNodeFlags(hSkill, 8);
	nToHit = SkillsCalcToHitByLevel(239, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
		SUnitDmgSkillDamage(hUnit, 239, nLevel, &tDamage, 0, 0);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsEruption(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 461, 0, 0);
	hUnit->dwFlags0 |= 64;
	return TRUE;
}

BOOL __fastcall SkillsDruidCycloneArmor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	STATLIST *hList;
	int nAbsorb;

	nAbsorb = SkillsCalcParamOneByLevel(235, nLevel) << 8;
	hUnit->dwFlags0 |= 64;
	UnitRoomAddToChangedList(hUnit);
	hList = (STATLIST *)StatsFindListByState(hUnit, 151);
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hUnit->eType, hUnit->dwId);
		StatsSetListState(hList, 151);
		StatsUnitLinkList(hUnit, hList);
		StatsUnitSetActiveStateBit(hUnit, 151, 1);
	}
	else
		StatsUnitSetActiveStateValue(hUnit, 151, 1);
	StatsListSetValueB(hList, 132, nAbsorb);
	StatsListSetValueB(hList, 133, nAbsorb);
	return TRUE;
}

void __fastcall SkillsCycloneArmorAbsorb(UNIT *hUnit, DAMAGE *ptDamage)
{
	STATLIST *hList;
	int nAbsorb;

	hList = (STATLIST *)StatsFindListByState(hUnit, 151);
#line 1493
	D2WARN(hList);
	nAbsorb = StatsListGetValueA(hList, 132);
	if (nAbsorb)
	{
		if (ptDamage->nFireDamage)
		{
			if (nAbsorb <= ptDamage->nFireDamage)
			{
				ptDamage->nFireDamage -= nAbsorb;
				nAbsorb = 0;
			}
			else
			{
				nAbsorb -= ptDamage->nFireDamage;
				ptDamage->nFireDamage = 0;
			}
		}
		if (ptDamage->nColdDamage)
		{
			if (nAbsorb <= ptDamage->nColdDamage)
			{
				ptDamage->nColdDamage -= nAbsorb;
				nAbsorb = 0;
			}
			else
			{
				nAbsorb -= ptDamage->nColdDamage;
				ptDamage->nColdDamage = 0;
			}
		}
		if (ptDamage->nLightningDamage)
		{
			if (nAbsorb <= ptDamage->nLightningDamage)
			{
				ptDamage->nLightningDamage -= nAbsorb;
				nAbsorb = 0;
			}
			else
			{
				nAbsorb -= ptDamage->nLightningDamage;
				ptDamage->nLightningDamage = 0;
			}
		}
		StatsListSetValueB(hList, 132, nAbsorb);
		if (nAbsorb)
		{
			StatsUnitSetActiveStateValue(hUnit, 151, 1);
			return;
		}
	}
	StatsUnitSetActiveStateBit(hUnit, 151, 0);
	StatsUnitUnlinkList(hUnit, hList);
	StatsListFree(hList);
}

BOOL __fastcall SkillsDruidFeralRageStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILL *hSkill;
	UNIT *hTarget;
	int nPercent;
	int i;

	nPercent = SkillsCalcParamFiveByLevel(232, nLevel);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(232, nLevel));
	tDamage.dwDamagePercent = nPercent;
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

void __fastcall SkillsDruidCharge(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nDuration, int nLevel, PFNDRUIDCHARGE pfnApply);
void __fastcall SkillsDruidFeralRageApply(void *hList, int nLevel, int nCount);
BOOL __fastcall SkillsDruidFeralRage(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	int nDuration;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	nDuration = SkillsGetTypeParamOne(232);
	hUnit->dwFlags0 |= 64;
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	SkillsDruidCharge(ptGame, hUnit, 232, 120, nDuration, nLevel, SkillsDruidFeralRageApply);
	return TRUE;
}

void __fastcall SkillsDruidCharge(GAME *ptGame, UNIT *hUnit, int nSkill, int nState, int nDuration, int nLevel, PFNDRUIDCHARGE pfnApply)
{
	SKILL *hSkill;
	STATLIST *hList;
	int nEnd;
	int nMax;
	int nCount;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill || (int)SkillsGetNodeType(hSkill) != nSkill || !SkillsGetNodeScratchC(hSkill))
		return;
	hList = (STATLIST *)StatsFindListByState(hUnit, nState);
	nEnd = ptGame->nFrame + nDuration;
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
		if (!hList)
			return;
		StatsSetListState(hList, nState);
		StatsSetListRemoveCallback(hList, SkillsMonFrenzyStateEnd);   /* FIT: names SkillsMonFrenzyStateEnd, the right function is SkillsDruidChargeStateEnd */
		StatsUnitLinkList(hUnit, hList);
		StatsUnitSetActiveStateBit(hUnit, nState, 1);
	}
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	StatsUnitSetActiveStateValue(hUnit, nState, 1);
	nMax = SkillsCalcMaulValue(nLevel);
	nCount = StatsListGetValueA(hList, 169) + 1;
	if (nMax >= nCount)
		nMax = nCount;
	StatsListSetValueB(hList, 169, nMax);
	if (pfnApply)
		pfnApply(hList, nLevel, nMax);
	UnitUpdateAnimRate(hUnit);
}

void __fastcall SkillsDruidFeralRageApply(void *hList, int nLevel, int nCount)
{
	int nValue;

	nValue = SkillsGetTypeParamTwo(232) * nCount;
	StatsListSetValueB((STATLIST *)hList, 67, SkillsCalcCurveParamThree(nCount, 232));
	StatsListSetValueB((STATLIST *)hList, 60, nValue);
	StatsListSetValueB((STATLIST *)hList, 61, nValue);
}

BOOL __fastcall SkillsDruidMaulStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILL *hSkill;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(233, nLevel));
	tDamage.dwDamagePercent = 0;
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

void __fastcall SkillsDruidMaulApply(void *hList, int nLevel, int nCount);
BOOL __fastcall SkillsDruidMaul(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	int nDuration;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	nDuration = SkillsGetTypeParamFour(233);
#line 1719
	D2ASSERT(nDuration);
	SkillsDruidCharge(ptGame, hUnit, 233, 117, nDuration, nLevel, SkillsDruidMaulApply);
	return TRUE;
}

void __fastcall SkillsDruidMaulApply(void *hList, int nLevel, int nCount)
{
	StatsListSetValueB((STATLIST *)hList, 25, SkillsGetTypeParamThree(233) * nCount);
	StatsListSetValueB((STATLIST *)hList, 66, SkillsCalcCurveParamFive(nCount, 233));
}

void __fastcall SUnitMsgSkillEvent(UNIT *hUnit, UNIT *hTarget, WORD wSkill, WORD wLevel, DWORD dwSeed, DWORD dwArg4, BYTE bCharges);
BOOL __fastcall SkillsVolcano(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hMissile;
	BYTE bSeed;
	int nX;
	int nY;
	int i;

	if (!SkillsTargetSpotIsFree(ptGame, hUnit, 479))
		return FALSE;
	SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
	bSeed = (BYTE)SeedRand(&hUnit->tSeed, 256);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 479;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		MissileSetScratchFirst(hMissile, bSeed);
		SUnitMsgSkillEvent(hUnit, NULL, 244, nLevel, nX, nY, bSeed);
	}
	hUnit->dwFlags0 |= 64;
	return TRUE;
}

BOOL __fastcall SkillsDruidArmageddon(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hList;
	void *hSkill;
	DWORD dwSeed;
	int nEnd;

	hList = (void *)StatsFindListByState(hUnit, 145);
	hSkill = (void *)SkillsFindByKey(hUnit, 249, -1);
	dwSeed = SeedRand(&hUnit->tSeed, 1000000);
	nEnd = ptGame->nFrame;
#line 1789
	D2ASSERT(hSkill);
	hUnit->dwFlags0 |= 64;
	nEnd += SkillsCalcParamOneByLevel(249, nLevel);
	if (!hList)
	{
		hList = (void *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
		if (!hList)
			return FALSE;
		StatsSetListState(hList, 145);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList);
		StatsUnitSetActiveStateBit(hUnit, 145, 1);
	}
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	EventRemoveByType(ptGame, hUnit, 5);
	EventAddPersistent(ptGame, hUnit, 5);
	SkillsSetNodeScratchC(hSkill, dwSeed);
	SUnitMsgSkillEvent(hUnit, NULL, 249, nLevel, dwSeed, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsDruidHurricane(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	STATLIST *hList;
	int nEnd;

	hList = (STATLIST *)StatsFindListByState(hUnit, 144);
	nEnd = ptGame->nFrame;
	hUnit->dwFlags0 |= 64;
	nEnd += SkillsCalcParamOneByLevel(250, nLevel);
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
		if (!hList)
			return FALSE;
		StatsSetListState(hList, 144);
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList);
		StatsUnitSetActiveStateBit(hUnit, 144, 1);
	}
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hUnit, 12, nEnd);
	EventRemoveByType(ptGame, hUnit, 5);
	EventAddPersistent(ptGame, hUnit, 5);
	return TRUE;
}

void __fastcall SkillsHurricaneStep(GAME *ptGame, UNIT *hUnit)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	DAMAGE tDamage;
	DAMAGE tCopy;
	void *hRoom;
	int nRadius;
	int nLevel;
	int nX;
	int nY;
	int i;

	nRadius = SkillsGetTypeParamThree(250);
	if (ptGame->nFrame % (int)SkillsGetTypeParamFour(250))
		return;
	nLevel = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 250, -1), 1);
	nX = UnitGetX(hUnit);
	nY = UnitGetY(hUnit);
	hRoom = (void *)UnitGetPathRoom(hUnit);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1923;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRadius;
	tArgs.pFieldPair = (DWORD *)FieldTblsAllocPair();
	FieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	FieldTblsFreePair(tArgs.pFieldPair);
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsPhysDamage(hUnit, &tDamage, 250, nLevel);
	SkillsElemDamage(hUnit, &tDamage, 250, nLevel);
	tDamage.wFlags = 1;
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
		{
			tCopy = tDamage;
			SUnitDmgApply(ptGame, hUnit, tFind.phUnitsArray[i], TRUE, &tCopy);
			SUnitDmgReact(ptGame, hUnit, tFind.phUnitsArray[i], &tCopy);
		}
	}
	UnitFindsFreeArray(&tFind);
}

void __fastcall SkillsArmageddonStep(GAME *ptGame, UNIT *hUnit)
{
	D2SEED *ptSeed;
	void *hSkill;
	void *hRoom;
	void *hDest;
	int nRadius;
	int nLevel;
	int nX;
	int nY;

	ptSeed = &hUnit->tSeed;
	hSkill = (void *)SkillsFindByKey(hUnit, 249, -1);
	hRoom = (void *)UnitGetPathRoom(hUnit);
	nRadius = SkillsGetTypeParamThree(249);
	nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);
	if (DungeonRoomIsTown(hRoom) || !hSkill || !ptSeed)
		return;
	if (ptGame->nFrame % (int)SkillsGetTypeParamFour(249))
		return;
	SeedSet(ptSeed, SkillsGetNodeScratchC(hSkill));
	SkillsSetNodeScratchC(hSkill, SeedRand(ptSeed, 1000000));
	nX = nRadius - SeedRand(ptSeed, nRadius * 2) + UnitGetX(hUnit);
	nY = nRadius - SeedRand(ptSeed, nRadius * 2) + UnitGetY(hUnit);
	if (!SkillsAddFieldB(nX, nY, hUnit, 2053))
		return;
	hDest = (GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nY);
	if (!hDest || CollisnTestPoint(hDest, nX, nY, 1))
		return;
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 577, nX, nY);
}

static SKILLCHART sgptSkillChart[NUM_DRUID_SKILLS] =
	{
		{NULL, SkillsDruidRaven, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidPoppy, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidWerewolf, SKILLCHART_NOMISSILE},
		{NULL, NULL, SKILLCHART_NOMISSILE},
		{NULL, SkillsFirestorm, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidOakSage, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidSpiritWolf, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidWerebear, SKILLCHART_NOMISSILE},
		{NULL, NULL, 453},
		{SkillsDruidArcticBlastStart, SkillsDruidArcticBlast, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidCarrionVine, SKILLCHART_NOMISSILE},
		{SkillsDruidFeralRageStart, SkillsDruidFeralRage, SKILLCHART_NOMISSILE},
		{SkillsDruidMaulStart, SkillsDruidMaul, SKILLCHART_NOMISSILE},
		{NULL, SkillsEruption, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidCycloneArmor, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidWolverine, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidDireWolf, SKILLCHART_NOMISSILE},
		{SkillsDruidRabiesStart, SkillsDruidRabies, SKILLCHART_NOMISSILE},
		{SkillsDruidFireClawsStart, SkillsUseHit, SKILLCHART_NOMISSILE},
		{NULL, SkillsTwister, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidSolarCreeper, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidHunger, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidShockWave, SKILLCHART_NOMISSILE},
		{NULL, SkillsVolcano, SKILLCHART_NOMISSILE},
		{NULL, SkillsTornado, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidSpiritOfBarbs, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidGrizzly, SKILLCHART_NOMISSILE},
		{SkillsZealStart, SkillsZeal, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidArmageddon, SKILLCHART_NOMISSILE},
		{NULL, SkillsDruidHurricane, SKILLCHART_NOMISSILE},
};
BOOL __fastcall SkillsDruidStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
#line 2066
	D2ASSERT(nSkillId >= SKILL_DRUID_START);
#line 2067
	D2ASSERT(nSkillId - SKILL_DRUID_START < NUM_DRUID_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_DRUID_START].pfnStart)
	{
		if (sgptSkillChart[nSkillId - SKILL_DRUID_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(ptGame, hUnit);
		else
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsDruidUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	MISSILESTXT *ptMissilesTxt;
	int nDruidSkillId;

	nDruidSkillId = nSkillId - SKILL_DRUID_START;
#line 2094
	D2ASSERT(nDruidSkillId >= 0);
#line 2095
	D2ASSERT(nDruidSkillId < NUM_DRUID_SKILLS);
	if (sgptSkillChart[nDruidSkillId].pfnUse)
	{
		if (sgptSkillChart[nDruidSkillId].pfnUse(ptGame, hUnit, nLevel))
		{
			if (!sgptSkillChart[nDruidSkillId].pfnStart)
				SkillsUseMana(ptGame, hUnit);
		}
		else
			return FALSE;
	}
	if (sgptSkillChart[nDruidSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptMissilesTxt = (MISSILESTXT *)MissileTblsGetMissile(sgptSkillChart[nDruidSkillId].nMissile);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nDruidSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptMissilesTxt->Qty);
		if (!sgptSkillChart[nDruidSkillId].pfnStart)
			SkillsUseMana(ptGame, hUnit);
	}
	return TRUE;
}
