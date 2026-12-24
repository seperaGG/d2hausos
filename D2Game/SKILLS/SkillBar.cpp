#include "../D2game.h"
#define D2_THIS_FILE "C:\\D2\\Source\\D2Game\\SKILLS\\SkillBar.cpp"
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
#include "SkillAma.h"
#include "SkillBar.h"
#include "Skills.h"
#include "../ITEMS/ItemMode.h"

#define SKILL_BARBARIAN_START	126
#define NUM_BARBARIAN_SKILLS	30
#define STATE_TAUNT				27
#define STATE_SHOUT				26
#define STATE_CORPSEUSED		104
#define STATE_LEAPING			18
#define STATE_FRENZY			94
#define STATE_BATTLEORDERS		32
#define STATE_BATTLECOMMAND		51
#define STATE_BERSERK			95
#define STATE_CONCENTRATE		15

static DWORD sgadwPotionCodes[4][3] =
{
	{ 540176488, 540176493, 544437874 },
	{ 540242024, 540242029, 544437874 },
	{ 540307560, 540307565, 543979122 },
	{ 540307560, 540307565, 543979122 },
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
	if ((hUnit->nAnimPos & ~255) == 2304)
	{
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
		hNext = SkillsBarNextTarget(ptGame, hUnit);
		if (!hNext)
			return FALSE;
		UnitSetTarget(hUnit, hNext);
		memset(&tDamage, 0, sizeof(tDamage));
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
	void *hRoom;
	DWORD dwLowest;
	DWORD dwHighest;
	DWORD dwId;
	int nX;
	int nY;
	int i;

	hKept = SUnitGetTarget(ptGame, hUnit);
	hLowest = NULL;
	hHighest = NULL;
	hRoom = UnitGetPathRoom(hUnit);
	dwLowest = 0xFFFFFFFF;
	dwHighest = 0;
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1411;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = 3;
	tArgs.pFieldPair = (DWORD *)FieldTblsAllocPair();
	FieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, 3, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (!SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
			continue;
		dwId = tFind.phUnitsArray[i]->dwId;
		if (dwId < dwLowest)
		{
			dwLowest = dwId;
			hLowest = tFind.phUnitsArray[i];
		}
		if (dwId > dwHighest)
		{
			dwHighest = dwId;
			hHighest = tFind.phUnitsArray[i];
		}
		hKept = tFind.phUnitsArray[0];
	}
	hFound = hLowest;
	if (hKept == hFound)
		hFound = hHighest;
	if (!hFound)
		hFound = SUnitGetTarget(ptGame, hUnit);
	UnitFindsFreeArray(&tFind);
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

static BYTE SkillsBarGetAct(UNIT *hUnit)
{
	void *hRoom;

	hRoom = UnitGetPathRoom(hUnit);
#line 220
	D2ASSERT(hRoom);
	return DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
}

BOOL __fastcall SkillsFindPotion(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MONSTATSTXT *ptStats;
	UNIT *hCorpse;
	DWORD dwCode;
	BYTE bAct;
	int nChance;
	int nRoll;
	int nKind;
	int nHealing;

	hCorpse = SUnitGetTarget(ptGame, hUnit);
	if (!(!SkillsUnitTestGuardD(hCorpse)))
	{
		nChance = SkillsCalcCurveParamOne(nLevel, SKILL_FIND_POTION);
		if ((int)SeedRand(&hUnit->tSeed, 100) < nChance)
		{
			ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hCorpse->dwClassId);
#line 254
			D2ASSERT(ptStats->bSoft);
			bAct = SkillsBarGetAct(hUnit);
			nKind = 0;
			nRoll = (int)SeedRand(&hUnit->tSeed, 100);
			nHealing = (int)SkillsGetTypeParamThree(SKILL_FIND_POTION);
			if (nRoll < nHealing)
				nKind = 1;
			else if (nRoll < (int)SkillsGetTypeParamFour(SKILL_FIND_POTION) + nHealing)
				nKind = 2;
			if ((DWORD)bAct >= (DWORD)sgnPotionCodes)
				dwCode = sgadwPotionCodes[3][nKind];
			else
				dwCode = sgadwPotionCodes[bAct][nKind];
#line 257
			D2ASSERT(dwCode);
			SkillsDropItem(ptGame, hCorpse, dwCode, 2); }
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
	DWORD dwOwnerId;
	DWORD dwOwnerType;
	BOOL bFind;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	bFind = TRUE;
	if (hTarget && hTarget->eType == UNIT_MONSTER && !StatsGetState(hTarget, STATE_TAUNT) && SkillsCanBeAffected(hTarget, 12) && !SUnitIsDead(hTarget))
	{
		AiGetOwnerId(hTarget, &dwOwnerId, &dwOwnerType);
		if ((dwOwnerId == 0xFFFFFFFF || dwOwnerType) && SUnitIsHostile(ptGame, hUnit, hTarget))
			bFind = FALSE;
	}
	if (bFind)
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
		StatsListSetValueA(hList, 19, SkillsCalcParamOneByLevel(SKILL_TAUNT, nLevel));
		StatsListSetValueA(hList, 25, SkillsCalcParamThreeByLevel(SKILL_TAUNT, nLevel));
	}
	AiThinkSet(ptGame, hTarget, ((MONSTERDATA *)hTarget->uTypeData)->ptAi, 12);
	AiSetParams(((MONSTERDATA *)hTarget->uTypeData)->ptAi, -666, -666, -666);
	AiSetUnitRef(hTarget, NULL);
	EventRemoveByType(ptGame, hTarget, 2);
	EventAdd(ptGame, hTarget, 2, ptGame->nFrame + 1);
	UnitSetTarget(hTarget, hUnit);
	return TRUE;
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
		StatsSetListRemoveCallback(hList, (DWORD)PlrMsgStateEnd);
		StatsUnitLinkList(hTarget, hList);
		StatsUnitSetActiveStateBit(hTarget, STATE_SHOUT, 1);
	}
	StatsUnitSetActiveStateValue(hTarget, STATE_SHOUT, 1);
	StatsListSetValueB(hList, 171, SkillsCalcParamOneByLevel(SKILL_SHOUT, nLevel));
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hTarget, 12, nEndFrame);
}

void __fastcall PlrMsgStateEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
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

	hItem = (UNIT *)UnitGetActiveWeapon(hUnit);
	if (!hItem)
		return FALSE;
	nMissile = (int)ITEMSGetTypeMissileType(hItem);
	if (nMissile == 65535)
		return FALSE;
#line 504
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
		MonsterModeDropTreasureItem(ptGame, hCorpse, nQuality);
	}
	StatsUnitSetActiveStateBit(hCorpse, STATE_CORPSEUSED, 1);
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
#line 727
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
		if (!CollisnFindSpawnPointNear(UnitGetPathRoom(hUnit), &tCoord, UnitGetSizeX(hUnit), 7169, 0))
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
#line 767
		nSkillId = (int)SkillsGetNodeType((void *)hSkill);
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
			hRoom = (GAMEROOM *)DungeonFindRoomGame(UnitGetPathRoom(hUnit), tCoord.dwX, tCoord.dwY);
			hRoom = (GAMEROOM *)CollisnFindSpawnPointNear(hRoom, &tCoord, UnitGetSizeX(hUnit), 7177, 1);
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

	hRoom = (GAMEROOM *)DungeonFindRoomGame(UnitGetPathRoom(hUnit), nX, nY);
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
	PathCompute(ptPath, hUnit);
	return TRUE;
}

BOOL __fastcall SkillsLeapStep(GAME *ptGame, UNIT *hUnit, SKILL *hSkill)
{
	UNIT *hTarget;
	void *ptPath;
	void *hRoom;
	void *hNode;
	BOOL bMonster;
	int nClass;
	int nX;
	int nY;

	ptPath = hUnit->ptPath;
	hRoom = UnitGetPathRoom(hUnit);
	hNode = hSkill;
	nX = (int)SkillsGetNodeScratchC(hNode);
	nY = (int)SkillsGetNodeScratchD(hNode);
	bMonster = hUnit->eType == UNIT_MONSTER;
	if (bMonster)
		nClass = (int)MonsterUnitGetTypeLocalIndex(hUnit);
	else
		nClass = 410;
	if ((int)UnitGetX(hUnit) == nX && (int)UnitGetY(hUnit) == nY)
	{
		if (bMonster)
		{
			CollisnClearPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(hUnit), 256);
			PathSetCollisionMask(ptPath, 256);
			PathSetCollisionTestMask(ptPath, 7169);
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
					SkillsSetNodeFlags(hSkill, 1);
					UnitSetAnimSequencePos(hUnit, 12);
					hUnit->nAnimLength = (hUnit->nAnimLength & ~255) + 256;
					StepSnapToSquare(ptPath);
					PathSetDistMax(ptPath, 5);
					PathSetStopDistance(ptPath, 1);
					PathSetTarget(ptPath, 0);
					nX = 3 * nX - 2 * (int)UnitGetX(hTarget);
					nY = 3 * nY - 2 * (int)UnitGetY(hTarget);
					hRoom = (GAMEROOM *)DungeonFindRoomGame(UnitGetPathRoom(hUnit), nX, nY);
					if (!hRoom || !DungeonRoomIsTown(hRoom))
					{
						PathSetTargetCoord(ptPath, nX, nY);
						PathSetType(ptPath, 8);
						PathSetSquareCountdown(ptPath, 5);
						PathCompute(ptPath, hUnit);
					}
				}
			}
		}
		else
		{
			SkillsSetNodeFlags(hSkill, 512);
			hUnit->nAnimLength = (hUnit->nAnimLength & ~255) - 256;
		}
		SUnitSetStateEndLinked(hUnit, FALSE);
		StatsUnitSetActiveStateBit(hUnit, STATE_LEAPING, 0);
		return TRUE;
	}
	if (bMonster)
	{
		int nSeq;

		nSeq = 0;
		if (nClass == 78)
			nSeq = 8;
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

	hSkill = (SKILL *)SkillsFindByKey(hUnit, SKILL_LEAP);
	dwFlags = SkillsGetNodeFlags(hSkill);
	bMonster = hUnit->eType == UNIT_MONSTER;
#line 961
	D2ASSERT(hSkill);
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

	hSkill = (SKILL *)SkillsFindByKey(hUnit, SKILL_LEAP_ATTACK);
	dwPattern = PathGetCollisionPatternByUnit(hUnit);
#line 1045
	D2ASSERT(hSkill);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!SkillsGetFieldPastTarget(hUnit, hTarget, &nX, &nY))
	{
		if (!hTarget || !UnitTestPositionClear(hUnit, hTarget, 0))
			return FALSE;
		SUnitSetMode(ptGame, hUnit, 1);
		UnitSetSkillThirdCached(hUnit, 0);
		SKILL *hBasic = (SKILL *)SkillsFindByKey(hUnit, 0);
		PlrModeStartID(ptGame, hUnit, (SKILL *)hBasic, 7, hTarget->eType, hTarget->dwId, TRUE);
		return TRUE;
	}
	void *hRoom = UnitGetPathRoom(hUnit);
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
		SkillsLeapHit(ptGame, hUnit, hTarget);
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

	hSkill = (SKILL *)SkillsFindByKey(hUnit, SKILL_LEAP_ATTACK);
#line 1109
	D2ASSERT(hSkill);
	hTarget = SkillsLeapAttackTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	if (hUnit->eType == UNIT_PLAYER)
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_LEAP_ATTACK, nLevel)) | 8;
	else
		tDamage.wFlags = 9;
	tDamage.dwDamagePercent = SkillsCalcParamThreeByLevel(SKILL_LEAP_ATTACK, nLevel);
	tDamage.dwHitClass = UnitGetStateByte(hUnit);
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
	return TRUE;
}

BOOL __fastcall SkillsLeapAttack(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;
	DWORD dwFlags;

	hSkill = (SKILL *)SkillsFindByKey(hUnit, SKILL_LEAP_ATTACK);
	dwFlags = SkillsGetNodeFlags(hSkill);
#line 1160
	D2ASSERT(hSkill);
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
	hSkill = (SKILL *)SkillsFindByKey(hUnit, SKILL_LEAP_ATTACK);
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
	memset(&tDamage, 0, sizeof(tDamage));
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
	if ((hUnit->nAnimPos & ~255) <= 2304)
	{
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	SkillsFrenzyState(ptGame, hUnit, nLevel);
	hNext = SkillsBarNextTarget(ptGame, hUnit);
	if (!hNext)
		return FALSE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	memset(&tDamage, 0, sizeof(tDamage));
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

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (hSkill && !SkillsGetNodeScratchC(hSkill))
		return;
	hList = (STATLIST *)StatsFindListByState(hUnit, STATE_FRENZY);
	nEndFrame = SkillsCalcParamOneByLevel(SKILL_FRENZY, nLevel) + ptGame->nFrame;
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEndFrame, hUnit->eType, hUnit->dwId);
		if (!hList)
			return;
		StatsSetListState(hList, STATE_FRENZY);
		StatsSetListRemoveCallback(hList, (DWORD)SkillsFrenzyStateEnd);
		StatsListSetValueB(hList, 169, 0);
		StatsUnitLinkList(hUnit, hList);
		StatsUnitSetActiveStateBit(hUnit, STATE_FRENZY, 1);
	}
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hUnit, 12, nEndFrame);
	StatsUnitSetActiveStateValue(hUnit, STATE_FRENZY, 1);
	nCount = (int)StatsListGetValueA(hList, 169) + 1;
	StatsListSetValueB(hList, 169, nCount);
	nValue = SkillsCalcCurveParamThree(nCount, SKILL_FRENZY);
	StatsListSetValueB(hList, 67, nValue);
	StatsListSetValueB(hList, 68, nValue);
	StatsListSetValueB(hList, 69, nValue);
	UnitUpdateAnimRate(hUnit);
}

void __fastcall SkillsFrenzyStateEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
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
			StatsSetListRemoveCallback(hList, (DWORD)SkillsBattleCommandEnd);
			StatsUnitLinkList(hTarget, hList);
			StatsUnitSetActiveStateBit(hTarget, STATE_BATTLECOMMAND, 1);
		}
	}
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hTarget, 12, nEndFrame);
	if (hTarget->eType == UNIT_PLAYER)
		PlayerPetsUpdateMax(hTarget);
	SkillsRefreshPassives(hTarget);
}

void __fastcall SkillsBattleCommandEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	if (hUnit->eType == UNIT_PLAYER)
		PlayerPetsUpdateMax(hUnit);
	SkillsRefreshPassives(hUnit);
}

void __fastcall SkillsBattleOrdersApply(GAME *ptGame, UNIT *hTarget, UNIT *hOwner, int nLevel)
{
	SKILLSTATE tState;
	void *hList;
	int nValue;
	int nLife, nStamina, nMana;

	if (!hTarget || !hOwner || !SUnitIsAlly(ptGame, hOwner, hTarget))
		return;
	nLife = StatsUnitGetValue(hTarget, 6);
	nStamina = StatsUnitGetValue(hTarget, 10);
	nMana = StatsUnitGetValue(hTarget, 8);
	nValue = SkillsCalcCurveParamThree(nLevel, SKILL_BATTLE_ORDERS);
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
	hList = SkillsSetState(&tState);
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

BOOL __fastcall SkillsWhirlwindStart(GAME *ptGame, UNIT *hPlayer  , int nLevel)
{
	CHARSTATSTXT *ptStats;
	PATHPOINT *ptPoints;
	UNIT *hTarget;
	void *ptPath;
	SKILL *hSkill;
	DWORD dwPattern;
	int nLength;
	int nX;
	int nY;

	hSkill = (SKILL *)SkillsFindByKey(hPlayer, SKILL_WHIRLWIND);
	ptPath = hPlayer->ptPath;
#line 1574
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
#line 1575
	D2ASSERT(hSkill);
	if (!SkillsGetTargetSpot(ptGame, hPlayer, &nX, &nY))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hPlayer);
	if (hTarget && UnitTestPositionClear(hPlayer, hTarget, 0))
		return SkillsWhirlAt(ptGame, hPlayer, hTarget);
	PathSetCollisionTestMask(ptPath, 3073);
	PathSetType(ptPath, 7);
	if (!PathCompute(ptPath, hPlayer))
	{
		PathSetCollisionTestMask(ptPath, 7177);
		return FALSE;
	}
	ptStats = (CHARSTATSTXT *)DataTblsGetCharStats(hPlayer->dwClassId);
#line 1599
	D2ASSERT(ptStats);
	PathSetVelocity(ptPath, ptStats->WalkVelocity << 8);
	PathSetCollisionTestMask(ptPath, 1025);
	nLength = (int)PathGetSteps(ptPath, (DWORD **)&ptPoints);
#line 1608
	D2ASSERT(nLength);
	nX = ptPoints[nLength - 1].wX;
	nY = ptPoints[nLength - 1].wY;

	CollisnSetPattern(UnitGetPathRoom(hPlayer), nX, nY, PathGetCollisionPatternByUnit(hPlayer), 128);
	SUnitSetStateEndLinked(hPlayer, TRUE);
	StatsUnitSetActiveStateBit(hPlayer, STATE_LEAPING, 1);
	SkillsSetNodeFlags(hSkill, 1);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	SkillsSetNodeScratchE(hSkill, 0xFFFFFFFF);
	return TRUE;
}

BOOL __fastcall SkillsWhirlwind(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	void *ptPath;
	SKILL *hSkill;
	DWORD dwFlags;
	DWORD dwPattern;
	int nX;
	int nY;
	int nHits;
	int nHit;
	int i;

	hSkill = (SKILL *)SkillsFindByKey(hUnit, SKILL_WHIRLWIND);
	ptPath = hUnit->ptPath;
#line 1643
	D2ASSERT(hSkill);
	nX = (int)SkillsGetNodeScratchC(hSkill);
	nY = (int)SkillsGetNodeScratchD(hSkill);
	dwFlags = SkillsGetNodeFlags(hSkill);
	if ((dwFlags & 3) == 3)
	{

		CollisnClearPattern(UnitGetPathRoom(hUnit), nX, nY, PathGetCollisionPatternByUnit(hUnit), 128);
		PathSetCollisionMask(ptPath, 128);
		PathSetCollisionTestMask(ptPath, 7177);
		SkillsSetNodeFlags(hSkill, 0);
		SUnitSetStateEndLinked(hUnit, FALSE);
		StatsUnitSetActiveStateBit(hUnit, STATE_LEAPING, 0);
	}
	else if (dwFlags & 1)
	{
		UnitSetAnimSequencePos(hUnit, 3);
		hUnit->nAnimLength = 1280;
		nHits = (int)SkillsGetTypeParamThree(SKILL_WHIRLWIND);
		for (nHit = 0; nHit < nHits; nHit++)
		{
			if (SUnitIsDead(hUnit))
				break;
			hTarget = SkillsFindNext(ptGame, hUnit, SkillsGetNodeScratchE(hSkill), 5, 0);
			if (!hTarget)
				break;
			SkillsSetNodeScratchE(hSkill, hTarget->dwId);
			memset(&tDamage, 0, sizeof(tDamage));
			tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_WHIRLWIND, nLevel));
			tDamage.dwDamagePercent = SkillsCalcParamOneByLevel(SKILL_WHIRLWIND, nLevel);
			SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
			SUnitDmgDeliver(ptGame, hUnit, hTarget);
			if (!StatsUnitGetValue(hTarget, 6) && !SUnitIsDead(hTarget))
				StatsUnitSetValue(hTarget, 6, 1);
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
	nToHit = SkillsGetDifficultyTableEntry(nLevel, SKILL_BERSERK, 1) << 1;
	nDamage = SkillsGetDifficultyTableEntry(nLevel, SKILL_BERSERK, 0) << 1;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	tDamage.dwDamagePercent = nDamage;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	if (tDamage.wFlags & 1)
	{
		tDamage.nMagicDamage += tDamage.nPhysicalDamage;
		tDamage.nPhysicalDamage = 0;
	}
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
		StatsSetListRemoveCallback(hList, (DWORD)SkillsStateRemove);
		StatsUnitLinkList(hUnit, hList);
		StatsUnitSetActiveStateBit(hUnit, STATE_BERSERK, 1);
	}
	StatsSetListEndFrame(hList, nEndFrame);
	EventAdd(ptGame, hUnit, 12, nEndFrame);
	StatsListSetValueB(hList, 31, -UnitCalcArmorClassWithBonus(hUnit));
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
			StatsSetListRemoveCallback(hList, (DWORD)SkillsConcentrateEnd);
			StatsListSetValueB(hList, 171, SkillsCalcParamOneByLevel(SKILL_CONCENTRATE, nLevel));
			SUnitSetStateEndLinked(hUnit, TRUE);
		}
	}
	return TRUE;
}

void __fastcall SkillsConcentrateEnd(UNIT *hUnit, DWORD dwState)
{
	SUnitSetStateEndLinked(hUnit, FALSE);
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
#line 1933
	D2ASSERT(nSkillId >= SKILL_BARBARIAN_START);
#line 1934
	D2ASSERT(nSkillId - SKILL_BARBARIAN_START < NUM_BARBARIAN_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_BARBARIAN_START].pfnStart) {
#line 1941
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nSkillId - SKILL_BARBARIAN_START].pfnStart),
			"sgptSkillChart[nSkillId - SKILL_BARBARIAN_START].pfnStart");
		if (sgptSkillChart[nSkillId - SKILL_BARBARIAN_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(hUnit);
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
#line 1963
	D2ASSERT(nBarSkillId >= 0);
#line 1964
	D2ASSERT(nBarSkillId < NUM_BARBARIAN_SKILLS);
	if (sgptSkillChart[nBarSkillId].pfnUse)
	{
#line 1967
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nBarSkillId].pfnUse),
			"sgptSkillChart[nBarSkillId].pfnUse");
		if (sgptSkillChart[nBarSkillId].pfnUse(ptGame, hUnit, nLevel)) {
			if (!sgptSkillChart[nBarSkillId].pfnStart)
				SkillsUseMana(hUnit);
		} else
			return FALSE;
	}
	if (sgptSkillChart[nBarSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptMissilesTxt = (MISSILESTXT *)MissileTblsGetMissile(sgptSkillChart[nBarSkillId].nMissile);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nBarSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptMissilesTxt->Qty);
		if (!sgptSkillChart[nBarSkillId].pfnStart)
			SkillsUseMana(hUnit);
	}
	return TRUE;
}
