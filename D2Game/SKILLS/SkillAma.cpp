#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillAma.cpp"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/Monster.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlrModes.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillAma.h"
#include "SkillAss.h"
#include "Skills.h"
#include "SkillSor.h"

#define SKILL_AMAZON_START		6
#define NUM_AMAZON_SKILLS		30
#define STAT_MINDAMAGE			21
#define STAT_MAXDAMAGE			22
#define STAT_QUANTITY			70
#define STAT_DURABILITY			72
#define MON_DOPPLEZON			356
#define MON_VALKYRIE			357
#define EVENT_RUN_AI			2
#define EVENT_7					7
#define MISSFLAG_TARGETABS		32
#define MISSFLAG_ARRIVE			1024

struct SKILLINITITEM
{
 	DWORD		dwCode;
 	BYTE		bLocation;
 	BYTE		field_05;
 	BYTE		unobserved_06[2];
};
typedef struct SKILLINITITEM SKILLINITITEM;

static SKILLINITITEM sgatValkyrieItems[2] =
{
	{ 544370803, 4, 1, { 0, 0 } },
	{ 543978854, 3, 1, { 0, 0 } },
};

static SKILLCHART sgptSkillChart[NUM_AMAZON_SKILLS] =
{
	{ NULL, NULL, 27 },
	{ SkillsAmaMissileStart, NULL, 12 },
	{ NULL, SkillsInnerSight, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsJabStart, SkillsJabHit, SKILLCHART_NOMISSILE },
	{ SkillsAmaMissileStart, NULL, 40 },
	{ SkillsMultipleShotStart, SkillsMultipleShot, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsPowerStrikeStart, SkillsUseHit, SKILLCHART_NOMISSILE },
	{ SkillsAmaMissileStart, NULL, 38 },
	{ SkillsAmaMissileStart, NULL, 41 },
	{ NULL, SkillsSlowMissiles, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsImpaleStart, SkillsUseHit, SKILLCHART_NOMISSILE },
	{ SkillsAmaMissileStart, NULL, 205 },
	{ SkillsAmaMissileStart, NULL, 28 },
	{ SkillsGuidedArrowStart, SkillsGuidedArrow, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsChargedStrikeStart, SkillsChargedStrike, SKILLCHART_NOMISSILE },
	{ SkillsAmaMissileStart, NULL, 43 },
	{ SkillsStrafeStart, SkillsStrafe, SKILLCHART_NOMISSILE },
	{ SkillsAmaMissileStart, NULL, 85 },
	{ NULL, SkillsDopplezon, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsFendStart, SkillsFend, SKILLCHART_NOMISSILE },
	{ SkillsAmaMissileStart, NULL, 87 },
	{ NULL, SkillsValkyrie, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsLightningStrikeStart, SkillsLightningStrike, SKILLCHART_NOMISSILE },
	{ SkillsAmaMissileStart, NULL, 206 },
};

BOOL __fastcall SkillsInnerSight(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	SKILLSTATE tState;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	int nRadius;
	int nLength;
	int nValue;
	int i;
	int k;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	nRadius = SkillsCalcParamFiveByLevel(SKILL_INNER_SIGHT, nLevel);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.nDistance = nRadius;
	tArgs.nY = nY;
	tArgs.dwFlags = 1411;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	nLength = SkillsCalcParamThreeByLevel(SKILL_INNER_SIGHT, nLevel);
	nValue = SkillsCalcCurveParamOne(nLevel, SKILL_INNER_SIGHT);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (!SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
			continue;
		memset(&tState, 0, sizeof(tState));
		tState.hSource = hUnit;
		tState.hTarget = tFind.phUnitsArray[i];
		tState.nSkill = SKILL_INNER_SIGHT;
		tState.nLevel = nLevel;
		tState.nDuration = nLength;
		tState.dwStatId = 31;
		tState.nStatValue = -nValue;
		tState.dwState = 17;
		SkillsSetState(&tState);
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	return TRUE;
}

BOOL __fastcall SkillsJabStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	DWORD eType;
	int i;

	SKILL *hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	SkillsSetNodeFlags(hSkill, 8);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	eType = hUnit->eType;
	if (eType == UNIT_PLAYER)
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_JAB, nLevel));
	else
		tDamage.wFlags = MonsterEvalHit(ptGame, hUnit, hTarget, nLevel * 5 + 15, 0);
	if (tDamage.wFlags & 1)
	{
		if (eType == UNIT_PLAYER)
			tDamage.dwDamagePercent = SkillsCalcParamThreeByLevel(SKILL_JAB, nLevel);
		else
			tDamage.nPhysicalDamage = ((int)SeedRand(&hUnit->tSeed, 3) + nLevel) << 8;
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsJabHit(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	memset(&tDamage, 0, sizeof(tDamage));
	if (hUnit->eType == UNIT_PLAYER)
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_JAB, nLevel));
	else
		tDamage.wFlags = MonsterEvalHit(ptGame, hUnit, hTarget, nLevel * 5 + 15, 0);
	if (tDamage.wFlags & 1)
		tDamage.dwDamagePercent = SkillsCalcParamThreeByLevel(SKILL_JAB, nLevel);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsMultipleShotStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	if (!COMPOSITIsRangedAttack(hUnit))
		return FALSE;
	if (!(SkillsHasThrowQuantity(hUnit))) {
		PlrModeWearWeapons(ptGame, hUnit);
		PlrModeBreakItems(ptGame, hUnit);
		return FALSE; }
	return TRUE;
}

BOOL __fastcall SkillsMultipleShot(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	int nCount;
	int nX;
	int nY;
	int nDx;
	int nDy;
	int nMissile;
	int i;

	hUnit->dwFlags0 |= 64;
	nCount = SkillsCalcParamOneByLevel(SKILL_MULTIPLE_SHOT, nLevel);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return TRUE;
	nDx = nX - (int)UnitGetX(hUnit);
	nDy = nY - (int)UnitGetY(hUnit);
	SkillsStepLengthen(&nDx, &nDy);
	SkillsStepTurn(&nDx, &nDy);
	nX += -(nDx * nCount / 2);
	nY += -(nDy * nCount / 2);
	nMissile = (UnitGetItemFlagsWord(hUnit) != 1) + 213;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 2080;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	tCreate.nActivate = (int)SkillsGetTypeParamThree(SKILL_MULTIPLE_SHOT);
	for (i = 0; i < nCount; i++)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		nX += nDx;
		nY += nDy;
	}
	if (nMissile != 27)
		SkillsUseThrowQuantity(ptGame, hUnit);
	return TRUE;
}

BOOL __fastcall SkillsPowerStrikeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *dwSkill;
	int i;

	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	SkillsSetNodeFlags(dwSkill, 8);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	if (tDamage.wFlags & 1)
		SkillsElemDamage(hUnit, &tDamage, SKILL_POWER_STRIKE, nLevel);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsSlowMissiles(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	SKILLSTATE tState;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	int nRadius;
	int nLength;
	int nValue;
	int i;
	int k;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	nRadius = SkillsCalcParamFiveByLevel(SKILL_SLOW_MISSILES, nLevel);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.nDistance = nRadius;
	tArgs.nY = nY;
	tArgs.dwFlags = 1411;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	nLength = SkillsCalcParamThreeByLevel(SKILL_SLOW_MISSILES, nLevel);
	nValue = SkillsCalcParamOneByLevel(SKILL_SLOW_MISSILES, nLevel);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (!SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
			continue;
		if (MonsterUnitTestBoss(tFind.phUnitsArray[i]))
			continue;
		memset(&tState, 0, sizeof(tState));
		tState.hSource = hUnit;
		tState.hTarget = tFind.phUnitsArray[i];
		tState.nSkill = SKILL_SLOW_MISSILES;
		tState.nLevel = nLevel;
		tState.nDuration = nLength;
		tState.dwStatId = 161;
		tState.nStatValue = nValue;
		tState.dwState = 87;
		SkillsSetState(&tState);
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	return TRUE;
}

BOOL __fastcall SkillsImpaleStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	ITEMSTXT *ptItemsTxt;
	UNIT *hTarget;
	UNIT *hWeapon;
	SKILL *dwSkill;
	int nPercent;
	int nMin;
	int nMax;
	int nLoss;
	int nChance;
	int nLeft;
	int nQty;
	int i;

	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || !SUnitIsHostile(ptGame, hUnit, hTarget))
		return FALSE;
	SkillsSetNodeFlags(dwSkill, 8);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_IMPALE, nLevel));
	if (tDamage.wFlags & 1)
	{
		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, TRUE, 0, 0, SkillsCalcParamOneByLevel(SKILL_IMPALE, nLevel), 0);
		tDamage.dwFlags0 = 1;
		hWeapon = (UNIT *)UnitGetActiveWeapon(hUnit, 1);
		if (hWeapon && ITEMSTestTypeHasDurability(hWeapon))
		{
			nChance = (int)SkillsGetTypeParamSix(SKILL_IMPALE) - SkillsCalcCurveParamThree(nLevel, SKILL_IMPALE);
			nLoss = (int)SkillsGetTypeParamFive(SKILL_IMPALE);
			if (ITEMSIsA(hWeapon, 45))
			{
				if (!ITEMSTestTypeHasDurability(hWeapon))
				{
					if ((int)SeedRand(&hUnit->tSeed, 100) < nChance)
					{
						nLeft = StatsUnitGetValue(hWeapon, STAT_DURABILITY) - nLoss;
						if (nLeft < 0 || nLeft == 0)
							ITEMSModeBreakItem(ptGame, hUnit, hWeapon);
						else
						{
							StatsUnitSetValue(hWeapon, STAT_DURABILITY, nLeft);
							SCmdSendItemStat(SUnitGetClient(hUnit), hWeapon, 1, STAT_DURABILITY, nLeft);
						}
					}
				}
				else if (ITEMSGetTypeStackable(hWeapon))
				{
					nQty = StatsUnitGetValue(hWeapon, STAT_QUANTITY);
#line 379
					D2ASSERT(nQty >= 0);
					if (nQty && (int)SeedRand(&hUnit->tSeed, 100) < nChance)
						SkillsUseThrowQuantity(ptGame, hUnit);
				}
			}
		}
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsGuidedArrowStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsUseThrowQuantity(ptGame, hUnit) > 0;
}

BOOL __fastcall SkillsGuidedArrow(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	UNIT *hMissile;
	int nX;
	int nY;
	int nDx;
	int nDy;
	int nPercent;
	int i;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nPercent = SkillsCalcParamThreeByLevel(SKILL_GUIDED_ARROW, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.hTarget = hTarget;
	tCreate.nLevel = nLevel;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.eMissile = 86;
	tCreate.pfnModify = SkillsStrafeModify;
	tCreate.dwModifyArg = (DWORD)nPercent;
	if (!hTarget)
		tCreate.dwFlags = 1056;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		if (hTarget)
			MissileSetScratchFirst(hMissile, 1);
		else
		{
			MissileSetScratchFirst(hMissile, 2);
			nDx = nX - (int)UnitGetX(hUnit);
			nDy = nY - (int)UnitGetY(hUnit);
			MissileSetScratchSecond(hMissile, ((int)(short)nDy << 16) + (short)nDx);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsChargedStrikeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *dwSkill;
	int i;

	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	SkillsSetNodeFlags(dwSkill, 8);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	if (tDamage.wFlags & 1)
		SkillsElemDamage(hUnit, &tDamage, SKILL_CHARGED_STRIKE, nLevel);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsChargedStrike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	int nCount;
	int nX;
	int nY;
	int nTargetX;
	int nTargetY;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	hUnit->dwFlags0 |= 64;
	if (!hTarget)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	nCount = SkillsCalcParamOneByLevel(SKILL_CHARGED_STRIKE, nLevel);
	nX = (int)UnitGetX(hTarget);
	nY = (int)UnitGetY(hTarget);
	nTargetX = nX * 2 - (int)UnitGetX(hUnit);
	nTargetY = nY * 2 - (int)UnitGetY(hUnit);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = hUnit;
	tCreate.nDY = nTargetY;
	tCreate.nX = nX;
	tCreate.dwFlags = 33;
	tCreate.nY = nY;
	tCreate.nDX = nTargetX;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 215;
	tCreate.pfnModify = SkillsChargedBoltModify;
	for (i = 0; i < nCount; i++)
	{
		tCreate.dwModifyArg = (DWORD)i;
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

BOOL __fastcall SkillsStrafeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *dwSkill;
	DWORD dwSkillId;
	int nCount;
	int nMax;

	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!COMPOSITIsRangedAttack(hUnit))
		goto lbFalse;
	if (!SkillsHasThrowQuantity(hUnit))
	{
		PlrModeWearWeapons(ptGame, hUnit);
		PlrModeBreakItems(ptGame, hUnit);
	lbFalse:
		return FALSE;
	}
	if (!dwSkill)
		return FALSE;
	dwSkillId = SkillsGetNodeType(dwSkill);
	if (!hTarget)
		hTarget = SkillsFindNext(ptGame, hUnit, (DWORD)-1, SkillsGetTypeParamFive(dwSkillId), 0);
	UnitGetItemFlagsWord(hUnit);
	if (SkillsUseThrowQuantity(ptGame, hUnit) <= 0)
		return FALSE;
	nCount = SkillsCountTargets(ptGame, hUnit, SkillsGetTypeParamFive(dwSkillId));
	nMax = (int)SkillsGetTypeParamThree(dwSkillId) + nLevel - 1;
	if (nCount >= nMax)
		nCount = nMax;
	nMax = (int)SkillsGetTypeParamFour(dwSkillId);
	if (nCount >= nMax)
		nCount = nMax;
	if (!nCount)
		nCount = 1;
	SkillsSetNodeScratchC(dwSkill, nCount);
	if (hTarget)
	{
		SkillsSetNodeScratchD(dwSkill, hTarget->eType);
		SkillsSetNodeScratchE(dwSkill, hTarget->dwId);
		return TRUE;
	}
	SkillsSetNodeScratchD(dwSkill, 1);
	SkillsSetNodeScratchE(dwSkill, -1);
	return TRUE;
}

BOOL __fastcall SkillsStrafe(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	UNIT *hNext;
	SKILL *dwSkill;
	DWORD dwSkillId;
	DWORD dwId;
	int nLeft;
	int nTargetX;
	int nTargetY;
	int nMissile;
	int nPercent;
	int i;

	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!dwSkill)
		return FALSE;
	dwSkillId = SkillsGetNodeType(dwSkill);
	nLeft = (int)SkillsGetNodeScratchC(dwSkill);
	if (!nLeft)
		return FALSE;
	dwId = SkillsGetNodeScratchE(dwSkill);
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchD(dwSkill), dwId);
	if (!hTarget)
		hTarget = SkillsFindNext(ptGame, hUnit, (DWORD)-1, SkillsGetTypeParamFive(dwSkillId), 0);
	if (hTarget)
		UnitSetTarget(hUnit, hTarget);
	nTargetX = 0;
	nTargetY = 0;
	SkillsGetTargetSpot(ptGame, hUnit, &nTargetX, &nTargetY);
	nMissile = (UnitGetItemFlagsWord(hUnit) != 1) + 213;
	nPercent = SkillsCalcParamOneByLevel(dwSkillId, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = hUnit;
	tCreate.nX = (int)UnitGetX(hUnit);
	tCreate.nY = (int)UnitGetY(hUnit);
	tCreate.eMissile = nMissile;
	tCreate.pfnModify = SkillsStrafeModify;
	tCreate.nLevel = nLevel;
	tCreate.nDX = nTargetX;
	tCreate.nDY = nTargetY;
	tCreate.dwModifyArg = (DWORD)nPercent;
	MissilesCreate(ptGame, &tCreate);
	nLeft--;
	SkillsSetNodeScratchC(dwSkill, nLeft);
	if (!nLeft)
		return FALSE;
	if (hTarget)
		hNext = SkillsFindNext(ptGame, hUnit, hTarget->dwId, SkillsGetTypeParamFive(dwSkillId), 0);
	else
		hNext = SkillsFindNext(ptGame, hUnit, (DWORD)-1, SkillsGetTypeParamFive(dwSkillId), 0);
	if (hNext)
	{
		SkillsSetNodeScratchD(dwSkill, hNext->eType);
		SkillsSetNodeScratchE(dwSkill, hNext->dwId);
		SkillsSlowAnim(hUnit, (int)SkillsGetTypeParamSix(dwSkillId));
	}
	return FALSE;
}

void __fastcall SkillsStrafeModify(UNIT *hMissile, DWORD dwPercent)
{
	StatsUnitSetValue(hMissile, 25, StatsUnitGetValue(hMissile, 25) + dwPercent);
}

BOOL __fastcall SkillsFendStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *dwSkill;

	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!dwSkill)
		return FALSE;
	if (!hTarget)
	{
		hTarget = SkillsFindNext(ptGame, hUnit, (DWORD)-1, 4, 4);
		if (!hTarget)
		{
			SkillsSetNodeScratchC(dwSkill, 0);
			return FALSE;
		}
	}
	DWORD nTargets = SkillsCountTargets(ptGame, hUnit, 4);
	SkillsSetNodeScratchC(dwSkill, nTargets);
	SkillsSetNodeScratchD(dwSkill, hTarget->eType);
	SkillsSetNodeScratchE(dwSkill, hTarget->dwId);
	return TRUE;
}

BOOL __fastcall SkillsFend(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	UNIT *hNext;
	SKILL *dwSkill;
	DWORD dwId;
	int nLeft;
	int i;

	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	dwId = SkillsGetNodeScratchE(dwSkill);
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchD(dwSkill), dwId);
	if (!hTarget || !UnitTestPositionClear(hUnit, hTarget, 0))
	{
		hTarget = SkillsFindNext(ptGame, hUnit, SkillsGetNodeScratchE(dwSkill), 4, 4);
		if (!hTarget)
			return FALSE;
	}
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_FEND, nLevel));
	tDamage.dwDamagePercent = SkillsCalcParamThreeByLevel(SKILL_FEND, nLevel);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	nLeft = (int)SkillsGetNodeScratchC(dwSkill) - 1;
	SkillsSetNodeScratchC(dwSkill, nLeft);
	if (nLeft > 0)
	{
		hNext = SkillsFindNext(ptGame, hUnit, hTarget->dwId, 4, 4);
		if (hNext)
		{
			SkillsSetNodeScratchD(dwSkill, hNext->eType);
			SkillsSetNodeScratchE(dwSkill, hNext->dwId);
			SkillsSlowAnim(hUnit, (int)SkillsGetTypeParamTwo(SkillsGetNodeType(dwSkill)));
		}
	}
	return FALSE;
}

BOOL __fastcall SkillsLightningStrikeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkillsTxt;
	UNIT *hTarget;
	int nMin;
	int nRange;
	int nRoll;
	int i;

	ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(SKILL_LIGHTNING_STRIKE);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	nMin = SkillsCalcEMinByLevel(SKILL_LIGHTNING_STRIKE, nLevel);
	nRange = SkillsCalcEMaxByLevel(SKILL_LIGHTNING_STRIKE, nLevel) - nMin;
	if (nRange)
		nRoll = (int)SeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	tDamage.nLightningDamage = nRoll + nMin;
	tDamage.nLightningDamage <<= ptSkillsTxt->HitShift;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsLightningStrike(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLFINDTARGET tFind;
	MISSILECREATE tCreate;
	UNIT *hTarget;
	UNIT *hNext;
	UNIT *hMissile;
	DWORD dwValue;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	memset(&tFind, 0, sizeof(tFind));
	tFind.dwFlags = 3;
	tFind.hUnit = hUnit;
	tFind.dwUnitId = hTarget->dwId;
	tFind.nX = (int)UnitGetX(hTarget);
	tFind.nY = (int)UnitGetY(hTarget);
	tFind.nRange = (int)SkillsGetTypeParamOne(SKILL_LIGHTNING_STRIKE);
	hNext = SkillsFindTarget(ptGame, &tFind);
	if (!hNext)
		return TRUE;
	dwValue = SkillsCalcParamThreeByLevel(SKILL_LIGHTNING_STRIKE, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hTarget;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 232;
	tCreate.nDX = (int)UnitGetX(hNext);
	tCreate.nDY = (int)UnitGetY(hNext);
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
		MissileSetScratchFirst(hMissile, dwValue);
	return TRUE;
}

BOOL __fastcall SkillsDopplezon(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	UNIT *hPet;
	DWORD dwLife;
	int nLength;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = MON_DOPPLEZON;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 1;
	tSummon.dwPetType = 8;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	UnitSetLinkedUnit(hPet, (DWORD *)hUnit);
	StatsUnitSetValue(hPet, 74, 0);
	dwLife = StatsUnitCalcMaxHp(hUnit);
	StatsUnitSetValue(hPet, 6, dwLife);
	StatsUnitSetValue(hPet, 7, dwLife);
	StatsUnitSetActiveStateBit(hPet, 63, 1);
	nLength = SkillsCalcParamOneByLevel(SKILL_DOPPLEZON, nLevel);
	EventAdd(ptGame, hPet, EVENT_7, ptGame->nFrame + nLength);
	MonsterUniqueAddMod(ptGame, hPet, 21, FALSE);
	UnitAddAnimOverlay(hPet, 171, 0);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsValkyrie(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	const SKILLINITITEM *ptInitItem;
	UNIT *hPet;
	DWORD dwStats;
	int nCount;
	int nLife;
	int i;

	hUnit->dwFlags0 |= 64;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.hOwner = hUnit;
	tSummon.dwClassId = MON_VALKYRIE;
	tSummon.dwAiKind = 7;
	tSummon.dwMode = 1;
	tSummon.dwPetType = 2;
	hPet = SkillsSummon(ptGame, &tSummon);
	if (!hPet)
		return FALSE;
	if (nLevel > 1)
	{
		nCount = nLevel - 1;
		dwStats = (DWORD)(STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hPet->eType, hPet->dwId);
		if (dwStats)
		{
			StatsUnitLinkList(hPet, (STATLIST *)dwStats);
			StatsListSetValueA((STATLIST *)dwStats, 171, (int)SkillsGetTypeParamThree(SKILL_VALKYRIE) * nCount);
			StatsListSetValueA((STATLIST *)dwStats, 25, (int)SkillsGetTypeParamTwo(SKILL_VALKYRIE) * nCount);
			StatsListSetValueA((STATLIST *)dwStats, 119, (int)SkillsGetTypeParamFour(SKILL_VALKYRIE) * nCount);
		}
		nLife = StatsUnitCalcMaxHp(hPet);
		nLife += (int)SkillsGetTypeParamOne(SKILL_VALKYRIE) * nLife * nCount / 100;
		StatsUnitSetValue(hPet, 7, nLife);
		StatsUnitSetValue(hPet, 6, nLife);
	}
	for (i = 0; i < 2; i++)
	{
		ptInitItem = &sgatValkyrieItems[i];
#line 1036
		D2ASSERT(ptInitItem);
		MonsterAddInitItem(ptGame, hPet, ptInitItem, SkillsCalcParamFiveByLevel(SKILL_VALKYRIE, nLevel), 4);
	}
	EventRemoveByType(ptGame, hPet, EVENT_RUN_AI);
	EventAdd(ptGame, hPet, EVENT_RUN_AI, ptGame->nFrame + 20);
	StatsUnitSetActiveStateBit(hPet, 93, 1);
	UnitSetLinkedUnit(hPet, (DWORD *)hUnit);
	TargetsAddToList(ptGame, hPet, 0, hUnit->nTargetListNo);
	return TRUE;
}

BOOL __fastcall SkillsAmaMissileStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{

	if (!(SkillsHasThrowQuantity(hUnit))) {
		GAME *ptUnusedGame = ptGame;
		PlrModeWearWeapons(ptGame, hUnit);
		PlrModeBreakItems(ptGame, hUnit);
		return FALSE; }
	return TRUE;
}

BOOL __fastcall SkillsAmaStart(GAME *ptGame, UNIT *hUnit, int nSkillId  , int nLevel)
{
#line 1235
	D2ASSERT(nSkillId >= SKILL_AMAZON_START);
#line 1236
	D2ASSERT(nSkillId - SKILL_AMAZON_START < NUM_AMAZON_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_AMAZON_START].pfnStart) {
#line 1242
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nSkillId - SKILL_AMAZON_START].pfnStart),
			"sgptSkillChart[nSkillId - SKILL_AMAZON_START].pfnStart");
		if (sgptSkillChart[nSkillId - SKILL_AMAZON_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(ptGame, hUnit);
		else
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsAmaUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	MISSILESTXT *ptMissilesTxt;
	int nAmaSkillId;

	nAmaSkillId = nSkillId - SKILL_AMAZON_START;
#line 1264
	D2ASSERT(nAmaSkillId >= 0);
#line 1265
	D2ASSERT(nAmaSkillId < NUM_AMAZON_SKILLS);
	if (sgptSkillChart[nAmaSkillId].pfnUse)
	{
#line 1268
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nAmaSkillId].pfnUse),
			"sgptSkillChart[nAmaSkillId].pfnUse");
		if (sgptSkillChart[nAmaSkillId].pfnUse(ptGame, hUnit, nLevel)) {
			if (!sgptSkillChart[nAmaSkillId].pfnStart)
				SkillsUseMana(ptGame, hUnit);
		} else
			return FALSE;
	}
	if (sgptSkillChart[nAmaSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptMissilesTxt = (MISSILESTXT *)MissileTblsGetMissile(sgptSkillChart[nAmaSkillId].nMissile);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nAmaSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptMissilesTxt->Qty);
		if (!sgptSkillChart[nAmaSkillId].pfnStart)
			SkillsUseMana(ptGame, hUnit);
	}
	return TRUE;
}

void __fastcall SkillsMissileVolley(GAME *ptGame, UNIT *hUnit, UNIT *hSource, int nMissile, int nCount, int nSpread, int nLevel)
{
	MISSILECREATE tCreate;
	int nX;
	int nY;
	int nRange;
	int i;

	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return;
	SeedSet(&hUnit->tSeed, nX);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_ARRIVE | MISSFLAG_TARGETABS;
	tCreate.hSource = hSource;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	if (nCount == 1)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		return;
	}
	for (i = 0; i < nCount; i++)
	{
		nRange = nSpread * 2;
		tCreate.nDX = (nRange ? (int)SeedRand(&hUnit->tSeed, nRange) : 0) - nSpread + nX;
		tCreate.nDY = (nRange ? (int)SeedRand(&hUnit->tSeed, nRange) : 0) - nSpread + nY;
		if (UnitUtilGetDistance(hUnit, tCreate.nDX, tCreate.nDY) < 2)
			i--;
		else
			MissilesCreate(ptGame, &tCreate);
	}
}

BOOL __fastcall SkillsThrowMissile385(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hMissile;

	hMissile = SkillsThrowMissile(ptGame, 385, hUnit, nLevel, FALSE);
	if (hMissile)
		MissileSetScratchFirst(hMissile, 0);
	return TRUE;
}
