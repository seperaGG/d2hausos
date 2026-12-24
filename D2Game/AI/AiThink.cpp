#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Ai\\AiThink.cpp"

#include <stdio.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/ObjMode.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../GUILDS/Guilds.h"
#include "../QUESTS/a1q4.h"
#include "../QUESTS/a1q5.h"
#include "../QUESTS/a2q1.h"
#include "../QUESTS/a2q4.h"
#include "../QUESTS/a2q5.h"
#include "../QUESTS/a2q6.h"
#include "../QUESTS/a3q3.h"
#include "../QUESTS/a3q4.h"
#include "../QUESTS/a3q7.h"
#include "../QUESTS/a4q1.h"
#include "AiGeneral.h"
#include "AiUtil.h"
#include "AiTatics.h"
#include "AiThink.h"
#include "../SKILLS/Skills.h"
#include "Fog.imports.h"
#define UNIT_PLAYER				0
#define UNIT_MONSTER			1
#define EVENT_RUN_AI			2
#define AIMOVE_ALL				7
#define AIMOVE_EVENTDELETE		4
#define AIMOVE_MARK				1
#define MONDATA(hUnit)	((MONSTERDATA *)(hUnit)->uTypeData)
#define UNIT_STATE_UNINTERRUPTABLE	54
#define UnitIsDead(hUnit)		SUnitIsDead(hUnit)
#define AIPARAM_KEEP			(-666)
#define AITHINK_ROWS			266
#define AITHINK_SPECIALS		18
static inline int AiThinkAbs(int nValue)
{
	if (nValue < 0)
		nValue = -nValue;
	return nValue;
}
#define ABS(nValue)				AiThinkAbs(nValue)
#define NUM_MONSTERS107			575
#define NUM_SKILLS				319
#define AISPAWNCLASS(ptAi)		(*(int *)(ptAi)->unobserved_3c)
#define MONSTATS_GENERICSPAWN(ptStats)	(((BYTE *)(ptStats))[856])
BOOL __fastcall A5Q3CreateObject(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall A5Q3GetObjectSpot(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord);
BOOL __fastcall A5Q3SetSpot(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q3UnitArrived(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall A5Q3TestWaiting(GAME *ptGame);
void __fastcall A5Q3NpcSeen(GAME *ptGame);
void __fastcall A5Q4OpenPortal(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall AiRunToTargetFlags(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD fFlags);
BOOL __fastcall AiStepAsideOther(GAME *ptGame, UNIT *hUnit, UNIT *hOther, BYTE bRange);
BOOL __fastcall AiWalkToTargetPlain(GAME *ptGame, UNIT *hUnit, UNIT *hTarget);
BOOL __fastcall AiWalkToPointDelete(GAME *ptGame, UNIT *hUnit, int nX, int nY);
BOOL __fastcall AiRunToPointDelete(GAME *ptGame, UNIT *hUnit, int nX, int nY);
static BOOL gbAiThink91Toggle = 0;
static int gnAiThinkNpcWalks = 0;

void __fastcall AiThinkCircleTarget(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	AIGENERAL *ptAi;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	if (!MonsterTestPrevModeGetHit(hUnit) && nDist >= 4)
	{
		ptAi = ptParms->ptAi;
		if (nDist > 10 && !ptAi->adwParam[0])
		{
			ptAi->adwParam[0] = 1;
			AiWalkAround(ptGame, hUnit, hTarget, 12);
			return;
		}
		if ((SeedNext(&hUnit->tSeed) & 255) < 77)
		{
			AiStepAside(ptGame, hUnit, 4);
			return;
		}
		if ((SeedNext(&hUnit->tSeed) & 255) < 26)
			ptAi->adwParam[0] = 0;
		AiStand(ptGame, hUnit, 10);
		return;
	}
	AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkAttackOnce(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	AIGENERAL *ptAi;

	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	if (ptAi->adwParam[0])
	{
		AiStand(ptGame, hUnit, 50);
		return;
	}
	if (bInReach)
	{
		ptAi->adwParam[0] = 1;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkTheSmith(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nLife;

	hTarget = ptParms->hTarget;
	if (ptParms->fTargetInReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	nLife = UnitCalcLifePercent(hUnit);
	if (nLife < 0)
		nLife = 0;
	else if (nLife > 100)
		nLife = 100;
	AiSetVelocity(hUnit, 0, (100 - nLife) >> 1, 0);
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiThinkDoomKnight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < 90)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (SeedRand(ptSeed, 100) < 80)
	{
		AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkAbyssKnight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;
	BYTE bGfxIndex;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	if (UnitCalcLifePercent(hUnit) < 40 && !StatsGetState(hUnit, 14) && SeedRand(ptSeed, 100) < 80)
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_MONBONEARMOR, NULL, 0, 0);
		return;
	}
	if (bInReach)
	{
		if (SeedRand(ptSeed, 100) < 90)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (nDist < 6)
		ptAi->adwParam[0] = 1;
	if (!ptAi->adwParam[0])
	{
		bGfxIndex = hUnit->abComponentVariations[10];
#line 329
		D2ASSERT(bGfxIndex < 4);
		SkillsSetLevel(hUnit, SKILL_MISSILESKILL1, bGfxIndex + 323, 0);
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_MISSILESKILL1, hTarget, 0, 0);
		ptAi->adwParam[0] = 1;
		return;
	}
	if (SeedRand(ptSeed, 100) < 70)
	{
		AiSetVelocity(hUnit, 2, 0, (BYTE)(SeedRand(ptSeed, 2) + 6));
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
	}
	else
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
	ptAi->adwParam[0] = 0;
}

void __fastcall AiThinkOblivionKnight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;
	int nElapsed;
	AIFINDRECORD tFind;
	UNIT *hFound;
	UNIT *hNear;
	int nNearDist;
	DWORD dwNearDir;
	int nArg;
	BYTE bGfxIndex;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptAi = ptParms->ptAi;
	nElapsed = ABS(ptGame->nFrame - (int)ptAi->adwParam[0]);
	tFind.tKin.hFound = NULL;
	tFind.tKin.hWeak = NULL;
	AiFind(ptGame, hUnit, &tFind, AiThinkFindKnight, 1);
	hFound = tFind.tKin.hFound;
	if (nDist < 6)
	{
		if (!StatsGetState(hTarget, 60))
		{
			ptAi->adwParam[0] = ptGame->nFrame;
			AiUseMonCurseCast(ptGame, hUnit, MONMODE_SKILL2, hTarget, ptGame->bDifficultyLevel + 3, 4);
			return;
		}
		if (hFound && (DWORD)AiThinkDistance(hFound, hTarget) > (DWORD)nDist && AiWalkToTarget(ptGame, hUnit, hFound, AIMOVE_EVENTDELETE))
			return;
		AiSetVelocity(hUnit, 2, 50, 0);
		if (AiWalkAway(ptGame, hUnit, hTarget, 10, TRUE))
			return;
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_MONBONESPIRIT, hTarget, 0, 0);
		return;
	}
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNearDist, &dwNearDir);
	if (hNear && nNearDist < 25)
	{
		if (nElapsed > 500 && SeedRand(ptSeed, 100) < 50)
		{
			nArg = (int)SeedRand(ptSeed, 6);
			ptAi->adwParam[0] = ptGame->nFrame;
			AiUseMonCurseCast(ptGame, hUnit, MONMODE_SKILL2, hNear, 3, nArg);
			return;
		}
		if (SeedRand(ptSeed, 100) < 80)
		{
			if (SeedRand(ptSeed, 100) < 70)
			{
				bGfxIndex = hUnit->abComponentVariations[10];
#line 514
				D2ASSERT(bGfxIndex < 4);
				SkillsSetLevel(hUnit, SKILL_MISSILESKILL1, bGfxIndex + 323, 0);
				AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_MISSILESKILL1, hNear, 0, 0);
				return;
			}
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_MONBONESPIRIT, hNear, 0, 0);
			return;
		}
	}
	if (nDist > 9 && SeedRand(ptSeed, 100) < 30)
	{
		AiWalkAround(ptGame, hUnit, hTarget, 6);
		return;
	}
	if (SeedRand(ptSeed, 100) < 70)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

UNIT * __fastcall AiThinkFindKnight(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (hCandidate->eType == UNIT_MONSTER && (hCandidate->dwClassId == 310 || hCandidate->dwClassId == 311) && !SUnitIsDead(hCandidate) && (hCandidate->dwFlags0 & 2) && (DWORD)AiThinkDistance(hUnit, hCandidate) <= 30 && StatsUnitsTestSameAlignment(hUnit, hCandidate) && StatsUnitGetAlignment(hCandidate))
	{
		ptFind->tKin.hFound = hCandidate;
		if (UnitCalcLifePercent(hCandidate) < 40)
			ptFind->tKin.hWeak = hCandidate;
		if (ptFind->tKin.hFound && ptFind->tKin.hWeak)
			return hUnit;
	}
	return NULL;
}

void __fastcall AiThinkMoonClan(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if ((SeedNext(ptSeed) & 255) < 205)
		{
			if ((SeedNext(ptSeed) & 255) < 128)
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if ((SeedNext(ptSeed) & 255) < 192)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkBrute(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;
	int nLife;

	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	nLife = UnitCalcLifePercent(hUnit);
	if (nLife < 40)
		nLife = 40;
	else if (nLife > 100)
		nLife = 100;
	AiSetVelocity(hUnit, 0, 100 - nLife, 0);
	AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiThinkThornedHulk(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (ptAi->adwParam[0])
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, SKILL_MONFRENZY, hTarget, 0, 0);
			ptAi->adwParam[0]--;
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
			{
				ptAi->adwParam[0] = 5;
				AiStand(ptGame, hUnit, 1);
				return;
			}
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	ptAi->adwParam[0] = 0;
	AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiThinkCarrionBird(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATSTXT *ptMonStats;
	BOOL bInReach;
	AIGENERAL *ptAi;
	int nParam;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	int nUnitX;
	int nUnitY;
	int nRange;
	int nSpan;
	int nDraw;
	int nMin;
	BOOL bStay;
	AIFINDRECORD tFind;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	nParam = (int)ptAi->adwParam[0];
	if (!hTarget)
	{
		if (nParam < 1)
		{
			AiThinkIn(ptGame, hUnit, 12);
			return;
		}
		if (AiThinkEmerge(ptGame, hUnit))
		{
			AiMoveToDistance(ptGame, hUnit, hUnit, MONMODE_SKILL2, 2, 3);
			AiThinkIn(ptGame, hUnit, 12);
			ptParms->ptAi->adwParam[0] = (DWORD)-1;
			return;
		}
	}
	else
	{
		if (UnitGetPathRoom(hTarget) != UnitGetPathRoom(hUnit) && (DWORD)AiThinkDistance(hUnit, hTarget) > 12)
		{
			if (nParam >= 1)
			{
				if (AiThinkEmerge(ptGame, hUnit))
				{
					AiMoveToDistance(ptGame, hUnit, hUnit, MONMODE_SKILL2, 2, 3);
					AiThinkIn(ptGame, hUnit, 12);
					ptParms->ptAi->adwParam[0] = (DWORD)-1;
					return;
				}
			}
			else
			{
				AiWalkToDistance(ptGame, hUnit, hTarget, 9, 0);
				return;
			}
		}
	}
	if (!nParam && !AiGetOwner(hUnit) && hTarget && (DWORD)AiThinkDistance(hUnit, hTarget) > 12 && SeedRand(ptSeed, 100) < 60)
	{
		hUnit->dwFlags0 &= ~14;
		CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 4096);
		CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 256);
		PathSetCollisionPatternByUnit(hUnit, 5);
		PathSetCollisionTestMask(hUnit->ptPath, 0);
		AiThinkIn(ptGame, hUnit, 12);
		ptParms->ptAi->adwParam[0] = (SeedNext(ptSeed) & 7) + 24;
		AiMoveToDistance(ptGame, hUnit, hTarget, MONMODE_SKILL1, 8, 8);
		AiThinkIn(ptGame, hUnit, 12);
		return;
	}
	tFind.tUnit.hUnit = NULL;
	tFind.tUnit.nDist = 11;
	AiFind(ptGame, hUnit, &tFind, AiThinkFindHurtUnit, 1);
	if (nParam > 1)
	{
		bStay = tFind.tUnit.hUnit || (nDist < 6 && SeedRand(ptSeed, 100) < 15);
		if (bStay)
		{
			nParam = 1;
			ptParms->ptAi->adwParam[0] = 1;
		}
		else
		{
			hUnit->dwFlags0 &= ~14;
			CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 4096);
			CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 256);
			PathSetCollisionPatternByUnit(hUnit, 5);
			PathSetCollisionTestMask(hUnit->ptPath, 0);
			AiThinkIn(ptGame, hUnit, 12);
			nUnitX = (int)UnitGetX(hUnit);
			nUnitY = (int)UnitGetY(hUnit);
			if (ptParms->ptAi->adwParam[1] && ptParms->ptAi->adwParam[2] && (DWORD)AiThinkPointDistance(hUnit, ptParms->ptAi->adwParam[1], ptParms->ptAi->adwParam[2]) > 1)
			{
				COLPOINT tPoint;

				tPoint.nX = (int)ptParms->ptAi->adwParam[1];
				tPoint.nY = (int)ptParms->ptAi->adwParam[2];
				if (hTarget && CollisnFindSpawnPointNear((GAMEROOM *)UnitGetPathRoom(hTarget), &tPoint, (int)UnitGetSizeX(hUnit), 65535, 1))
				{
					ptParms->ptAi->adwParam[1] = tPoint.nX;
					ptParms->ptAi->adwParam[2] = tPoint.nY;
				}
				else
				{

					if (CollisnFindSpawnPointNear((GAMEROOM *)UnitGetPathRoom(hUnit), &tPoint, ((int)UnitGetSizeX(hUnit)), 65535, 1))
					{
						ptParms->ptAi->adwParam[1] = tPoint.nX;
						ptParms->ptAi->adwParam[2] = tPoint.nY;
					}
				}
				ptParms->ptAi->adwParam[0]--;
				AiSetVelocity(hUnit, 7, 0, 0);
				ptAi = ptParms->ptAi;
				AiSetModeToPoint(ptGame, hUnit, ptAi->adwParam[1], ptAi->adwParam[2], MONMODE_SKILL1);
				AiThinkIn(ptGame, hUnit, 12);
				return;
			}
			nRange = nParam + 8;
			nSpan = nRange << 1;
			if (nSpan)
				nDraw = (int)SeedRand(ptSeed, nSpan);
			else
				nDraw = 0;
			nX = (int)UnitGetX(hTarget) + nDraw - nRange;

			nY = (int)UnitGetY(hTarget) + (nSpan ? (int)SeedRand(ptSeed, nSpan) : 0) - nRange;
			if (nRange * 2 < 12)
				nMin = 12;
			else
			{
				nMin = nRange * 2;
				if (nMin > 36)
					nMin = 36;
			}
			while ((DWORD)AiThinkPointDistance(hUnit, nX, nY) < (DWORD)nMin)
			{
				if (nX < nUnitX)
					nX--;
				else if (nX > nUnitX)
					nX++;
				if (nY < nUnitY)
					nY--;
				else if (nY > nUnitY)
					nY++;
				if (nX == nUnitX && nY == nUnitY)
				{
					nX++;
					nY++;
				}
			}
			ptParms->ptAi->adwParam[1] = nX;
			ptParms->ptAi->adwParam[2] = nY;
			AiSetVelocity(hUnit, 1, 0, 0);
			AiSetModeToPoint(ptGame, hUnit, nX, nY, MONMODE_SKILL1);
			AiThinkIn(ptGame, hUnit, 12);
			ptParms->ptAi->adwParam[0]--;
			return;
		}
	}
	if (nParam >= 1)
	{
		if (AiThinkEmerge(ptGame, hUnit))
		{
			AiMoveToDistance(ptGame, hUnit, hTarget, MONMODE_SKILL2, 2, 3);
			AiThinkIn(ptGame, hUnit, 12);
			ptParms->ptAi->adwParam[0] = (DWORD)-1;
			return;
		}
		ptParms->ptAi->adwParam[0] = 8;
		AiThinkIn(ptGame, hUnit, 12);
	}
	if (bInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			AiThinkIn(ptGame, hUnit, SeedRand(ptSeed, 7) + 17 - ptGame->bDifficultyLevel * 2);
			return;
		}
		AiThinkIn(ptGame, hUnit, 8);
		return;
	}
	if (nParam != -1 && SeedRand(ptSeed, 100) >= ptMonStats->AIParam[4])
	{
		AiThinkIn(ptGame, hUnit, 8);
		return;
	}
	if (SeedRand(ptSeed, 100) < 70)
		AiWalkToDistance(ptGame, hUnit, hTarget, 9, 0);
	else
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, FALSE);
	ptParms->ptAi->adwParam[0] = 0;
	AiThinkIn(ptGame, hUnit, 12);
}

BOOL __fastcall AiThinkEmerge(GAME *ptGame, UNIT *hUnit)
{
	BOOL bOut;
	hUnit->dwFlags0 |= 2;
	hUnit->dwFlags0 |= 4;
	hUnit->dwFlags0 |= 8;
	if (PathGetCollisionPatternByUnit(hUnit) != 1) {
		if (!SUnitMoveToRoom(ptGame, hUnit, (GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), FALSE, FALSE))
			bOut = FALSE;
		else {
			CollisnSetPattern((GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 1, 256);
			PathSetCollisionPatternByUnit(hUnit, 1);
			PathSetCollisionTestMask(hUnit->ptPath, 15361);
			AiThinkIn(ptGame, hUnit, 12);
			bOut = TRUE;
		}
	} else
		bOut = FALSE;
	return bOut;
}

UNIT * __fastcall AiThinkFindHurtUnit(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	double dLife;
	int nDist;

	if ((hCandidate->eType == UNIT_MONSTER || hCandidate->eType == UNIT_PLAYER) && hUnit != hCandidate)
	{
		dLife = StatsUnitGetValue(hCandidate, 6);
		if (!(StatsUnitCalcMaxHp(hCandidate) * 0.75 < dLife) && hCandidate->dwMode && hCandidate->dwMode != MONMODE_DEAD)
		{
			nDist = AiThinkDistance(hUnit, hCandidate);
			if (nDist < ptFind->tUnit.nDist)
			{
				ptFind->tUnit.hUnit = hCandidate;
				ptFind->tUnit.nDist = nDist;
			}
		}
	}
	return NULL;
}

void __fastcall AiThinkDuneBeast(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	int nDist;
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	int nLife;
	int nVel;
	int nStat;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	nLife = UnitCalcLifePercent(hUnit);
	if ((DWORD)ptMonStats->nVelocity > 0) nVel = (int)(ptMonStats->Run * 100 / (DWORD)ptMonStats->nVelocity); else nVel = 0;
	if (nVel < 100) nVel = 0;
	else
	{
		nVel -= 100;
		if (nVel > 120)
			nVel = 120;
	}
	if (ptAi->adwParam[0])
	{
		ptAi->adwParam[1] = 0;
		ptAi->adwParam[0]--;
		if (!ptAi->adwParam[0] || nLife > 75)
		{
			StatsUnitSetValue(hUnit, 74, StatsUnitGetValue(hUnit, 74) - ptAi->adwParam[2]);
			if (nLife > 75)
			{
				ptAi->adwParam[0] = 0;
				AiSetVelocity(hUnit, 13, nVel, 0);
				AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
				return;
			}
		}
		if (bInReach && SeedRand(ptSeed, 100) < 33)
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (nDist >= 24 && !MonsterTestPrevModeGetHit(hUnit))
		{
			if (SeedRand(ptSeed, 100) < 33)
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			AiStand(ptGame, hUnit, 20);
			return;
		}
		AiSetVelocity(hUnit, 2, nVel, 0);
		if (AiWalkAway(ptGame, hUnit, hTarget, 15, TRUE))
			return;
		if (bInReach)
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		else
			AiStepAside(ptGame, hUnit, 5);
		return;
	}
	if (!bInReach)
	{
		AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		if (nLife < 33 && SeedRand(ptSeed, 100) < 50)
		{
			ptAi->adwParam[0] = SeedRand(ptSeed, 5) + 1;
			nStat = StatsUnitGetValue(hUnit, 74);
			if (nStat)
				ptAi->adwParam[2] = nStat >> 3;
			else
				ptAi->adwParam[2] = 0;
			StatsUnitSetValue(hUnit, 74, ptAi->adwParam[2] + nStat);
			AiSetVelocity(hUnit, 2, nVel, 0);
			AiWalkAway(ptGame, hUnit, hTarget, 15, FALSE);
			return;
		}
		if (ptAi->adwParam[1] && SeedRand(ptSeed, 100) < 20)
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			ptAi->adwParam[1] = 0;
			return;
		}
	}
	if (ptAi->adwParam[1] && SeedRand(ptSeed, 100) >= ptMonStats->AIParam[0])
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			ptAi->adwParam[1] = 0;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	ptAi->adwParam[1] = 1;
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
	else
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
}

BOOL __fastcall AiThinkShadowMove(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nAction, BOOL fRun, int nVel, BYTE bRange);
BOOL __fastcall AiThinkShadowFollow(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, UNIT *hOwner, DWORD dwInReach, AIPARMS *ptParms, BOOL fStay, int nRange);
void __fastcall AiThinkFollowOwnerMelee(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);

void __fastcall AiThinkFollowOwner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	UNIT *hFound;
	UNIT *hNear;
	int nOwnerDist;
	DWORD dwOwnerDir;
	int nNearDist;
	DWORD dwNearDir;
	D2SEED *ptSeed;

	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
	ptAi = ptParms->ptAi;
	if (ptAi->adwParam[0])
	{
		hOwner = AiGetOwner(hUnit);
		if (!hOwner)
		{
			if (ptAi->adwParam[2])
			{
				hOwner = SUnitFind(ptGame, UNIT_PLAYER, ptAi->adwParam[2]);
				if (hOwner)
				{
					AiThinkShadowMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
					return;
				}
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
		ptSeed = &hUnit->tSeed;
		ptAi->adwParam[2] = hOwner->dwId;
		AiThinkDistance(hUnit, hOwner);
		hFound = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerDist, &dwOwnerDir);
		if (hFound && (hFound->dwFlags0 & 1073741824))
			hFound = NULL;
		hNear = AiFindTargetInSight(ptGame, hUnit, &nNearDist, &dwNearDir);
		if (!hNear || nNearDist > 15)
		{
			hNear = NULL;
			if (hFound && !UnitTestLineBlocked(hUnit, hFound, 4))
			{
				nNearDist = AiThinkDistance(hUnit, hFound);
				if (nNearDist < 20)
					hNear = hFound;
			}
		}
		if (SeedRand(ptSeed, 100) < 15)
		{
			if (AiThinkShadowFollow(ptGame, hUnit, hNear, hOwner, dwNearDir, ptParms, TRUE, 8))
				return;
		}
		else if (AiThinkShadowFollow(ptGame, hUnit, hNear, hOwner, dwNearDir, ptParms, FALSE, 7))
			return;
		if ((!hNear && hOwner) || DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
			AiStepAsideOther(ptGame, hUnit, hOwner, 4);
		else if (hNear && !DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
		{
			if (SeedRand(ptSeed, 100) < 80)
			{
				SkillsSetLevel(hUnit, SKILL_HIREABLEMISSILE, ptAi->adwParam[1], 0);
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_HIREABLEMISSILE, hNear, 0, 0);
				return;
			}
			if (SeedRand(ptSeed, 100) < 75)
			{
				AiStand(ptGame, hUnit, 10);
				return;
			}
			AiWalkToTargetFast(ptGame, hUnit, hNear, 3, FALSE);
			return;
		}
		else
			AiStand(ptGame, hUnit, 20);
	}
	else
		AiThinkFollowOwnerMelee(ptGame, hUnit, ptParms);
}

BOOL __fastcall AiThinkOwnerMove(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nAction, BOOL fRun, int nVel, BYTE bRange);

static const BYTE sgabAiOpposite[8] = { 4, 3, 2, 1, 0, 7, 6, 5 };

struct AIOWNERNEAR
{
	UNIT *hUnit;
	UNIT *hPet;
	int nCount;
};

static void __fastcall AiThinkOwnerMoveCountNear(GAME *ptGame, UNIT *hOwner, UNIT *hPet, void *pArg);

static const BYTE sgabAiShadowDir[8] = { 4, 3, 2, 1, 0, 7, 6, 5 };

BOOL __fastcall AiThinkShadowMove(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nAction, BOOL fRun, int nVel, BYTE bRange)
{
	PATH *ptPath;
	int eOwnerMode;
	PLRINFO *ptInfo;
	int nTargetX;
	int nTargetY;
	int nUnitX;
	int nUnitY;
	int nOwnerX;
	int nOwnerY;
	int nStep;
	GAMEROOM *hRoom;
	void *hNewRoom;
	MONMODEDATA *ptModeData;
	BOOL fOverride;
	BYTE bTrail;
	int i;
	int nSpeed;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	ptPath = hOwner->ptPath;
	eOwnerMode = (int)hOwner->dwMode;
	ptInfo = (PLRINFO *)UnitGetPlrInfo(hOwner);
	nTargetX = (int)PathGetEndX(ptPath);
	nTargetY = (int)PathGetEndY(ptPath);
	nUnitX = (int)UnitGetX(hUnit);
	nUnitY = (int)UnitGetY(hUnit);
	nOwnerX = (int)UnitGetX(hOwner);
	nOwnerY = (int)UnitGetY(hOwner);
	switch (nAction)
	{
	case 0:
	{
		DWORD nX;
		DWORD nY;
		int nDX;
		int nDY;
		BYTE bDir;
		int nLogic;
		int nTry;

		bDir = (BYTE)UnitSetPositionExtra(hOwner, nTargetX, nTargetY);
		bDir = MonsterRegionLookupTableB(bDir);
		nLogic = DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hOwner), UnitGetX(hOwner), UnitGetY(hOwner));
		for (nTry = 0; nTry < 8; nTry++)
		{
			MonsterRegionGetOffsetPair(sgabAiShadowDir[bDir], &nDX, &nDY);
			nX = nTargetX + nDX * 8;
			nY = nTargetY + nDY * 8;
			if (DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hOwner), nX, nY) == nLogic)
			{
				AiSetVelocity(hUnit, 0, nVel, 40);
				if (fRun)
				{
					if (AiRunToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
					if (AiRunToPointDelete(ptGame, hUnit, (nX + nUnitX) / 2, (nY + nUnitY) / 2))
						return TRUE;
				}
				else
				{
					if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
					if (AiWalkToPointDelete(ptGame, hUnit, (nX + nUnitX) / 2, (nY + nUnitY) / 2))
						return TRUE;
				}
			}
			bDir = (BYTE)((bDir + 1) & 7);
		}
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		if (AiStepAsideOther(ptGame, hUnit, hOwner, 4))
			return TRUE;
		if (fRun && AiRunToPointDelete(ptGame, hUnit, (nOwnerX + nUnitX) / 2, (nOwnerY + nUnitY) / 2))
			return TRUE;
		if (AiWalkToPointDelete(ptGame, hUnit, (nOwnerX + nUnitX) / 2, (nOwnerY + nUnitY) / 2))
			return TRUE;
		return AiWalkToPoint(ptGame, hUnit, nOwnerX, nOwnerY);
	}
	case 1:
	{
		DWORD nX;
		DWORD nY;

		if (eOwnerMode == PLRMODE_WALK)
		{
			AiSetVelocity(hUnit, 0, 0, 100);
			if (AiWalkToPointDelete(ptGame, hUnit, nTargetX, nTargetY))
				return TRUE;
			if (AiWalkToPointDelete(ptGame, hUnit, (nTargetX + nUnitX) / 2, (nTargetY + nUnitY) / 2))
				return TRUE;
		}
		if (nVel)
			nSpeed = nVel;
		else
			nSpeed = SeedRand(ptSeed, 40) + 40;
		fOverride = FALSE;
		bTrail = ptInfo->bTrail;
		ptModeData = (MONMODEDATA *)((MONSTERDATA *)hUnit->uTypeData)->ptModeData;
		for (i = 0; i < PLR_TRAIL_POINTS; i++)
		{
			if (!bTrail)
				bTrail = PLR_TRAIL_POINTS - 1;
			else
				bTrail--;
			nX = ptInfo->atTrail[bTrail].nX;
			nY = ptInfo->atTrail[bTrail].nY;
			if ((DWORD)AiThinkPointDistance(hUnit, nX, nY) > 5)
			{
				AiSetVelocity(hUnit, 0, nSpeed, 100);
				if (fRun)
				{
					if (AiRunToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				else
				{
					if (AiWalkToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
				AiSetVelocity(hUnit, 15, nSpeed, 100);
				if (fRun)
				{
					if (AiRunToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				else
				{
					if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				if (!fOverride)
				{
					fOverride = TRUE;
					MonsterModeSetOverride(ptModeData, 1, nSpeed, 100);
					if (fRun)
					{
						if (AiRunToPointDelete(ptGame, hUnit, nX, nY))
							return TRUE;
					}
					else
					{
						if (AiWalkToPointDelete(ptGame, hUnit, nX, nY))
							return TRUE;
					}
				}
			}
		}
		nStep = (int)((DWORD)AiThinkDistance(hUnit, hOwner) >> 2);
		if (nStep < 4)
			nStep = 4;
		AiSetVelocity(hUnit, 0, 15, 0);
		if (AiStepAsideOther(ptGame, hUnit, hOwner, (BYTE)nStep))
			return TRUE;
		break;
	}
	case 2:
		if (SeedRand(ptSeed, 100) < 10)
		{
			if (AiStepAsideOther(ptGame, hUnit, hOwner, (BYTE)(SeedRand(ptSeed, 3) + 3)))
				return TRUE;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			AiSetVelocity(hUnit, 0, 0, 40);
			if (AiWalkToPointDelete(ptGame, hUnit, nTargetX, nTargetY))
				return TRUE;
		}
		AiStand(ptGame, hUnit, 15);
		return TRUE;
	case 3:
	{
		int nSpawnX;
		int nSpawnY;
		DRLGLOGICNODE *ptNode;

		hRoom = (GAMEROOM *)UnitGetPathRoom(hOwner);
		ptNode = (DRLGLOGICNODE *)DungeonRoomGetLogicNode(hRoom, UnitGetX(hOwner), UnitGetY(hOwner));
		if (!MonsterFindSpawnPoint(ptGame, (GAMEROOM *)hRoom, ptNode, 363, &nSpawnX, &nSpawnY, FALSE))
			return FALSE;
		hNewRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, nSpawnX, nSpawnY);
		if (!hNewRoom || !SUnitMoveToRoom(ptGame, hUnit, (GAMEROOM *)hNewRoom, nSpawnX, nSpawnY, FALSE, FALSE))
			return FALSE;
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags |= 65536;
		AiStand(ptGame, hUnit, 5);
		return TRUE;
	}
	case 4:
	{
		AIOWNERNEAR tNear;

		tNear.hUnit = hUnit;
		tNear.nCount = 0;
		PlayerPetsForEach(ptGame, hOwner, AiThinkOwnerMoveCountNear, &tNear);
		if (tNear.nCount >= 1)
		{
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			if (AiWalkAway(ptGame, hUnit, hOwner, bRange, TRUE))
				return TRUE;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			if (AiStepAsideOther(ptGame, hUnit, hOwner, bRange))
				return TRUE;
		}
		AiStand(ptGame, hUnit, 15);
		return TRUE;
	}
	case 5:
		AiSetVelocity(hUnit, 7, 0, 0);
		if (AiWalkAround(ptGame, hUnit, hOwner, bRange))
			return TRUE;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		if (AiWalkAway(ptGame, hUnit, hOwner, bRange, TRUE))
			return TRUE;
		AiSetVelocity(hUnit, 0, 0, 40);
		if (AiWalkToPointDelete(ptGame, hUnit, nTargetX, nTargetY))
			return TRUE;
		break;
	}
	return FALSE;
}

static void __fastcall AiThinkOwnerMoveCountNear(GAME *ptGame, UNIT *hOwner, UNIT *hPet, void *pArg)
{
	AIOWNERNEAR *ptNear;

	ptNear = (AIOWNERNEAR *)pArg;
	if (ptNear->hUnit == hPet)
		return;
	if (AiThinkDistance(ptNear->hUnit, hPet) > 1)
		return;
	ptNear->hPet = hPet;
	ptNear->nCount++;
}

BOOL __fastcall AiThinkShadowFollow(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, UNIT *hOwner, DWORD dwInReach, AIPARMS *ptParms, BOOL fStay, int nRange)
{
	PATH *ptPath;
	int nOwnerDist;
	int eOwnerMode;
	PLRINFO *ptInfo;
	int nOwnerLogic;
	int nUnitLogic;
	int nPathX;
	int nPathY;
	int nTargetX;
	int nTargetY;
	int nCase;

	ptPath = hOwner->ptPath;
	nOwnerDist = AiThinkDistance(hUnit, hOwner);
	eOwnerMode = (int)hOwner->dwMode;
	ptInfo = (PLRINFO *)UnitGetPlrInfo(hOwner);
	nRange += PlayerPetsCount(hOwner) >> 1;
	if (nRange > 36)
		nRange = 36;
	if (nOwnerDist <= 1 && eOwnerMode == PLRMODE_NEUTRAL && !dwInReach)
		return AiThinkShadowMove(ptGame, hOwner, hUnit, 5, FALSE, 0, (BYTE)nRange);
	if (hTarget && !DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
		return FALSE;
	nOwnerLogic = DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hOwner), UnitGetX(hOwner), UnitGetY(hOwner));
	nUnitLogic = DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hUnit), UnitGetX(hUnit), UnitGetY(hUnit));
	nPathX = (int)PathGetTargetX(ptPath);
	nPathY = (int)PathGetTargetY(ptPath);
	nTargetX = (int)PathGetEndX(ptPath);
	nTargetY = (int)PathGetEndY(ptPath);
	nCase = 2;
	if (eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK || eOwnerMode == PLRMODE_RUN)
		nCase = 0;
	if (nPathX != nTargetX && nPathY != nTargetY)
		nCase = 0;
	if (nOwnerLogic != nUnitLogic)
		nCase = 1;
	if (nOwnerDist > nRange)
		nCase = 1;
	if (nOwnerDist > 50)
		nCase = 3;
	if ((DWORD)AiThinkPointDistance(hUnit, ptInfo->tWarp.nX, ptInfo->tWarp.nY) < 28)
	{
		if ((nCase == 1 && nOwnerDist < 30) || nCase == 2)
			nCase = 4;
	}
	if (fStay && nCase == 2)
		return FALSE;
	return AiThinkShadowMove(ptGame, hOwner, hUnit, nCase, FALSE, 0, (BYTE)nRange);
}

void __fastcall AiThinkFollowOwnerMelee(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	UNIT *hOwner;
	UNIT *hFound;
	UNIT *hNear;
	int nOwnerDist;
	DWORD dwOwnerDir;
	int nNearDist;
	DWORD dwNearDir;
	D2SEED *ptSeed;
	int nDist;
	int nVel;

	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
	{
		if (ptAi->adwParam[2])
		{
			hOwner = SUnitFind(ptGame, UNIT_PLAYER, ptAi->adwParam[2]);
			if (hOwner)
			{
				AiThinkShadowMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
				return;
			}
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi->adwParam[2] = hOwner->dwId;
	ptMonStats = ptParms->ptMonStats;
	nDist = AiThinkDistance(hUnit, hOwner);
	if (nDist > 50)
	{
		AiThinkShadowMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
		return;
	}
	if ((DWORD)ptMonStats->nVelocity > 0)
	{
		nVel = (int)(ptMonStats->Run * 100 / (DWORD)ptMonStats->nVelocity) - 100;
		if (nVel >= 100)
			nVel = 100;
	}
	else
		nVel = 100;
	if (nDist > 28)
	{
		AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, nVel, 0);
		return;
	}
	hFound = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerDist, &dwOwnerDir);
	if (hFound && (hFound->dwFlags0 & 1073741824))
		hFound = NULL;
	hNear = AiTryWithin(ptGame, hUnit, ptAi, &nNearDist, &dwNearDir, 24);
	if (!hNear || nNearDist > 6)
	{
		hNear = NULL;
		if (hFound)
		{
			nNearDist = AiThinkDistance(hUnit, hFound);
			if (nNearDist < 36)
				hNear = hFound;
		}
	}
	if (!AiThinkSees(hUnit, hNear))
		hNear = NULL;
	if (SeedRand(ptSeed, 100) < 15)
	{
		if (AiThinkShadowFollow(ptGame, hUnit, hNear, hOwner, dwNearDir, ptParms, TRUE, 8))
			return;
	}
	else if (AiThinkShadowFollow(ptGame, hUnit, hNear, hOwner, dwNearDir, ptParms, FALSE, 7))
		return;
	if ((!hNear && hOwner) || DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
		AiStepAsideOther(ptGame, hUnit, hOwner, 4);
	else if (hNear && !DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
	{
		if (dwNearDir)
		{
			if (SeedRand(ptSeed, 100) < 80)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
		AiSetVelocity(hUnit, 0, 0, 12);
		AiChargeTarget(ptGame, hUnit, hNear, AIMOVE_ALL);
		return;
	}
	else
		AiStand(ptGame, hUnit, 20);
}

static __inline void AiThinkHirelingFallback(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, int nClass)
{
	if (nClass == 271)
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 5);
	else
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 6);
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkHireling(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nClass;
	AIGENERAL *ptAi;
	UNIT *hOwner;
	int eMode;
	int nParam;
	int nStep;
	DWORD dwFar;
	DWORD dwNear;
	DWORD dwDist;
	int eOwnerMode;
	D2SEED *ptSeed;
	UNIT *hTarget;
	DWORD dwSize;
	BOOL bRanged;
	BOOL bBlocked;
	int nChance;
	int nLogic;

	nClass = (int)hUnit->dwClassId;
	ptSeed = &hUnit->tSeed;
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
	{
		AiThinkHirelingFallback(ptGame, hUnit, ptParms, nClass);
		return;
	}
	if (hOwner->eType != UNIT_PLAYER)
	{
		AiThinkHirelingFallback(ptGame, hUnit, ptParms, nClass);
		return;
	}
	if (StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, 0);
	eMode = (int)hUnit->dwMode;
	if (eMode == 2 || eMode == 15)
		return;
	ptAi = ptParms->ptAi;
	AiGetCommand(hUnit);
	nParam = (int)ptAi->adwParam[0];
	if (nParam > 10 && nParam < 20)
	{
		dwFar = (DWORD)(nParam * 2);
		dwNear = (DWORD)nParam;
		nStep = nParam >> 1;
	}
	else
	{
		dwFar = 20;
		dwNear = 10;
		nStep = 5;
	}
	dwDist = (DWORD)AiThinkDistance(hUnit, hOwner);
	eOwnerMode = (int)hOwner->dwMode;
	if (dwDist > 100)
	{
		AiThinkOwnerMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
		return;
	}
	if (dwDist > dwFar)
	{
		AiThinkOwnerMove(ptGame, hOwner, hUnit, 1, TRUE, 60, 0);
		return;
	}
	if (dwDist > dwNear)
	{
		if (eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK)
		{
			AiThinkOwnerMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0);
			return;
		}
		if (eOwnerMode == PLRMODE_RUN)
		{
			AiThinkOwnerMove(ptGame, hOwner, hUnit, 0, TRUE, 60, 0);
			return;
		}
	}
	if (eMode != 1)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		AiStand(ptGame, hUnit, 5);
		return;
	}
	switch (nClass)
	{
		case 338:
		case 560:
		case 561:
			bRanged = FALSE;
			break;
		default:
			bRanged = TRUE;
			break;
	}
	bBlocked = FALSE;
	dwSize = PathGetCollisionPatternByUnit(hUnit);
	if (CollisnTestPatternAny((GAMEROOM *)UnitGetPathRoom(hUnit), UnitGetX(hUnit), UnitGetY(hUnit), dwSize, 64))
	{
		bBlocked = TRUE;
		nChance = 6;
		if (bRanged)
			nChance = 12;
		if ((int)(SeedNext(ptSeed) & 127) < nChance)
		{
			AiStepAside(ptGame, hUnit, 5);
			return;
		}
	}
	if (!DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
	{ DWORD dwDir;
		hTarget = AiFindTargetInSight(ptGame, hUnit, (int *)&dwDist, &dwDir);
		if (hTarget && dwDist < 25)
		{
			AiThinkHirelingFight(ptGame, hUnit, nClass, hOwner, hTarget, ptSeed, ptParms);
			return;
		}
	}
	if (bBlocked)
	{
		AiStepAside(ptGame, hUnit, 5);
		return;
	}
	nLogic = DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hOwner), UnitGetX(hOwner), UnitGetY(hOwner));
	if (DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hUnit), UnitGetX(hUnit), UnitGetY(hUnit)) != nLogic)
	{
		AiThinkOwnerMove(ptGame, hOwner, hUnit, 0, TRUE, 60, 0);
		return;
	}
	dwDist = (DWORD)AiThinkDistance(hUnit, hOwner);
	if (dwDist <= 1)
	{
		AiThinkOwnerMove(ptGame, hOwner, hUnit, 5, FALSE, 0, (BYTE)(nStep - 1));
		return;
	}
	if (SeedRand(ptSeed, 100) < 5)
	{
		AiWalkAround(ptGame, hUnit, hOwner, (BYTE)dwNear);
		return;
	}
	AiStand(ptGame, hUnit, 5);
}

BOOL __fastcall AiThinkOwnerMove(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nAction, BOOL fRun, int nVel, BYTE bRange)
{
	PATH *ptPath;
	int eOwnerMode;
	PLRINFO *ptInfo;
	int nTargetX;
	int nTargetY;
	int nX;
	int nY;
	int nStep;
	GAMEROOM *hRoom;
	void *hNewRoom;
	MONMODEDATA *ptModeData;
	BOOL fOverride;
	BYTE bTrail;
	int i;
	int nSpeed;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	ptPath = hOwner->ptPath;
	eOwnerMode = (int)hOwner->dwMode;
	ptInfo = (PLRINFO *)UnitGetPlrInfo(hOwner);
	nTargetX = (int)PathGetEndX(ptPath);
	nTargetY = (int)PathGetEndY(ptPath);
	switch (nAction)
	{
	case 0:
	{
		int nDX;
		int nDY;
		BYTE bDir;
		int nLogic;
		int nTry;

		bDir = (BYTE)UnitSetPositionExtra(hOwner, nTargetX, nTargetY);
		bDir = MonsterRegionLookupTableB(bDir);
		nLogic = DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hOwner), UnitGetX(hOwner), UnitGetY(hOwner));
		for (nTry = 0; nTry < 8; nTry++)
		{
			MonsterRegionGetOffsetPair(sgabAiOpposite[bDir], &nDX, &nDY);
			nX = nTargetX + nDX * 8;
			nY = nTargetY + nDY * 8;
			if (DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hOwner), nX, nY) == nLogic)
			{
				AiSetVelocity(hUnit, 0, nVel, 40);
				if (fRun)
				{
					if (AiRunToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				else
				{
					if (AiWalkToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
			}
			bDir = (BYTE)((bDir + 1) & 7);
		}
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		AiStepAsideOther(ptGame, hUnit, hOwner, 4);
		return TRUE;
	}
	case 1:
		if (eOwnerMode == PLRMODE_WALK)
		{
			AiSetVelocity(hUnit, 0, 0, 100);
			AiWalkToPoint(ptGame, hUnit, nTargetX, nTargetY);
			return TRUE;
		}
		if (nVel)
			nSpeed = nVel;
		else
			nSpeed = SeedRand(ptSeed, 15) + 50;
		fOverride = FALSE;
		bTrail = ptInfo->bTrail;
		ptModeData = (MONMODEDATA *)((MONSTERDATA *)hUnit->uTypeData)->ptModeData;
		for (i = 0; i < PLR_TRAIL_POINTS; i++)
		{
			if (!bTrail)
				bTrail = PLR_TRAIL_POINTS - 1;
			else
				bTrail--;
			nX = ptInfo->atTrail[bTrail].nX;
			nY = ptInfo->atTrail[bTrail].nY;
			if ((DWORD)AiThinkPointDistance(hUnit, nX, nY) > 5)
			{
				AiSetVelocity(hUnit, 0, nSpeed, 100);
				if (fRun)
				{
					if (AiRunToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				else
				{
					if (AiWalkToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
				AiSetVelocity(hUnit, 15, nSpeed, 100);
				if (fRun)
				{
					if (AiRunToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				else
				{
					if (AiWalkToPoint(ptGame, hUnit, nX, nY))
						return TRUE;
				}
				EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
				if (!fOverride)
				{
					fOverride = TRUE;
					MonsterModeSetOverride(ptModeData, 1, nSpeed, 100);
					if (fRun)
					{
						if (AiRunToPoint(ptGame, hUnit, nX, nY))
							return TRUE;
					}
					else
					{
						if (AiWalkToPoint(ptGame, hUnit, nX, nY))
							return TRUE;
					}
					EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
				}
			}
		}
		nStep = (int)((DWORD)AiThinkDistance(hUnit, hOwner) >> 2);
		if (nStep < 4)
			nStep = 4;
		AiSetVelocity(hUnit, 0, 15, 0);
		AiStepAsideOther(ptGame, hUnit, hOwner, (BYTE)nStep);
		return TRUE;
	case 2:
		if (SeedRand(ptSeed, 100) < 10)
		{
			if (AiStepAsideOther(ptGame, hUnit, hOwner, (BYTE)(SeedRand(ptSeed, 3) + 3)))
				return TRUE;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			AiSetVelocity(hUnit, 0, 0, 40);
			AiWalkToPoint(ptGame, hUnit, nTargetX, nTargetY);
			return TRUE;
		}
		AiStand(ptGame, hUnit, 15);
		return TRUE;
	case 3:
	{
		int nSpawnX;
		int nSpawnY;
		DRLGLOGICNODE *ptNode;

		hRoom = (GAMEROOM *)UnitGetPathRoom(hOwner);
		ptNode = (DRLGLOGICNODE *)DungeonRoomGetLogicNode(hRoom, UnitGetX(hOwner), UnitGetY(hOwner));
		if (!MonsterFindSpawnPoint(ptGame, (GAMEROOM *)hRoom, ptNode, 363, &nSpawnX, &nSpawnY, FALSE))
			return FALSE;
		hNewRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, nSpawnX, nSpawnY);
		if (!hNewRoom || !SUnitMoveToRoom(ptGame, hUnit, (GAMEROOM *)hNewRoom, nSpawnX, nSpawnY, FALSE, FALSE))
			return FALSE;
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags |= 65536;
		AiStand(ptGame, hUnit, 5);
		return TRUE;
	}
	case 4:
	{
		AIOWNERNEAR tNear;

		tNear.hUnit = hUnit;
		tNear.nCount = 0;
		PlayerPetsForEach(ptGame, hOwner, AiThinkOwnerMoveCountNear, &tNear);
		if (tNear.nCount >= 1)
		{
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			if (AiWalkAway(ptGame, hUnit, hOwner, bRange, TRUE))
				return TRUE;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			AiStepAsideOther(ptGame, hUnit, hOwner, bRange);
			return TRUE;
		}
		AiStand(ptGame, hUnit, 15);
		return TRUE;
	}
	case 5:
		AiSetVelocity(hUnit, 7, 0, 0);
		if (AiWalkAround(ptGame, hUnit, hOwner, bRange))
			return TRUE;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		if (AiWalkAway(ptGame, hUnit, hOwner, bRange, TRUE))
			return TRUE;
		AiSetVelocity(hUnit, 0, 0, 40);
		AiWalkToPoint(ptGame, hUnit, nTargetX, nTargetY);
		return TRUE;
	}
	return FALSE;
}

void __fastcall AiThinkHirelingFight(GAME *ptGame, UNIT *hUnit, int nClass, UNIT *hOwner, UNIT *hTarget, D2SEED *ptSeed, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	AIGENERAL *ptAi;
	DWORD dwChance;
	PETDATA *ptPet;
	int nDist;
	BOOL bAct;
	DWORD dwPetSeed;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	switch (nClass)
	{
		case 338:
		case 560:
		case 561:
			dwChance = 98;
			break;
		default:
			dwChance = ptAi->adwParam[0] + 40;
			dwChance += StatsUnitGetValue(hUnit, 12) * 2;
			if ((int)dwChance >= 95)
				dwChance = 95;
			break;
	}
	nDist = AiThinkDistance(hUnit, hTarget);
	ptPet = PlayerPetsGetData(hOwner, hUnit->dwId);
	if (!ptPet)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	dwPetSeed = ptPet->dwField08New;
	bAct = FALSE;
	if (SeedRand(ptSeed, 100) < dwChance)
	{
		bAct = TRUE;
		ptAi->adwParam[0] = 0;
	}
	else
		ptAi->adwParam[0] += 10;
	if (!ptMonStats->AIParam[0])
	{
		if (nDist < 4 && SeedRand(ptSeed, 100) < 50)
		{
			if (AiWalkAround(ptGame, hUnit, hOwner, 4))
				return;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			if (AiWalkAway(ptGame, hUnit, hTarget, 4, TRUE))
				return;
			goto skill;
		}
		else if (bAct)
		{
skill:
			AiThinkHirelingSkill(ptGame, hUnit, nClass, dwPetSeed, hTarget, ptSeed);
			return;
		}
		else
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
	}
	if (nDist < 3 && UnitTestPositionClear(hUnit, hTarget, 0))
	{
		if (bAct)
		{
			AiThinkHirelingSkill(ptGame, hUnit, nClass, dwPetSeed, hTarget, ptSeed);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	PathSetStopDistance(hUnit->ptPath, ptMonStats->bMeleeRng);
	AiRunToTargetFlags(ptGame, hUnit, hTarget, 1);
}

struct AIHIRELINGTXT
{
	BYTE		unobserved_00[24];
	int			nLevel;
	BYTE		unobserved_1c[96 - 28];
	int			nDefaultChance;
	BYTE		unobserved_64[116 - 100];
	int			nSkill[6];
	int			anChance[6];
	int			anChancePerLvl[6];
	BYTE		abMode[6];
};

struct AISKILLTXT
{
	BYTE		unobserved_00[172];
	int			nCasterState;
	BYTE		unobserved_b0[180 - 176];
	BYTE		bIsAura;
};

void __fastcall AiThinkHirelingSkill(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwPetSeed, UNIT *hTarget, D2SEED *ptSeed)
{
	struct AIHIRELINGTXT *ptHireStats;
	struct AISKILLTXT *ptSkill;
	int anChance[6];
	void *hSkill;
	int nLevel;
	int nLevels;
	int nTotal;
	int nSkill;
	int nRand;
	int i;

	nLevel = StatsUnitGetValue(hUnit, 12);
	ptHireStats = (struct AIHIRELINGTXT *)MonsterTblsGetHireling(dwPetSeed, nLevel);
	if (!ptHireStats)
		return;
	nTotal = ptHireStats->nDefaultChance;
	nLevels = nLevel - ptHireStats->nLevel;
	if (nLevels < 0)
		nLevels = 0;
	for (i = 0; i < 6; i++)
	{
		nSkill = ptHireStats->nSkill[i];
		if (nSkill <= 0)
			break;
#line 2204
		D2ASSERT(ptHireStats->nSkill[i] < NUM_SKILLS);
		ptSkill = (struct AISKILLTXT *)DataTblsGetSkill(nSkill);
		anChance[i] = 0;
		if (ptSkill->nCasterState > 0 && StatsGetState(hUnit, ptSkill->nCasterState))
			continue;
		if (nSkill == 41)
		{
			hSkill = (void *)SkillsFindByKey(hUnit, nSkill, -1);
			if (hTarget)
			{
				if ((int)UnitGetProximityMetric(hUnit, hTarget) > (int)SkillsCalcNodeLevel(hUnit, hSkill, 1) / 2 + 4)
					continue;
			}
		}
		nTotal += ptHireStats->anChance[i] + ptHireStats->anChancePerLvl[i] * nLevels;
		anChance[i] = nTotal;
	}
	nRand = (int)SeedRand(ptSeed, nTotal + 1);
	if (nRand >= ptHireStats->nDefaultChance)
	{
		i = 0;
		while (nRand > anChance[i] && i < 6)
			i++;
		if (i < 6)
		{
			nSkill = ptHireStats->nSkill[i];
			if (nSkill > 0)
			{
				ptSkill = (struct AISKILLTXT *)DataTblsGetSkill(nSkill);
				if (ptSkill->bIsAura)
				{
					SkillsSetCurrent(hUnit, FALSE, nSkill, -1);
					AiStand(ptGame, hUnit, 10);
					return;
				}
				AiUseSkillInMode(ptGame, hUnit, ptHireStats->abMode[i], nSkill, hTarget, 0, 0);
				return;
			}
		}
	}
	switch (nClass)
	{
		case 271:
			SkillsSetLevel(hUnit, SKILL_HIREABLEMISSILE, 120, 0);
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_HIREABLEMISSILE, hTarget, 0, 0);
			return;
		case 338:
		case 359:
		case 560:
		case 561:
			if (UnitTestPositionClear(hUnit, hTarget, 0))
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			break;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkArach(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATSTXT *ptMonStats;
	AIGENERAL *ptAi;
	int nLife;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	nLife = UnitCalcLifePercent(hUnit);
	if (ptAi->adwParam[0] == 1)
	{
		ptAi->adwParam[1] = 0;
		if (nLife > ptMonStats->AIParam[3])
		{
			ptAi->adwParam[0] = 0;
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
			{
				ptAi->adwParam[0] = 2;
				AiChargeTarget(ptGame, hUnit, hTarget, 0);
				return;
			}
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, FALSE);
			return;
		}
		if (bInReach && SeedRand(ptSeed, 100) < (DWORD)(ptMonStats->AIParam[0] - 25))
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (nDist >= 8 && !MonsterTestPrevModeGetHit(hUnit))
		{
			ptAi->adwParam[0] = 0;
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 12, FALSE);
			return;
		}
		AiWalkAway(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	if (bInReach)
	{
		ptAi->adwParam[0] = 2;
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (nLife < ptMonStats->AIParam[4])
		{
			ptAi->adwParam[0] = 1;
			if (!StatsGetState(hUnit, 22))
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, SKILL_SPIDERLAY, NULL, 0, 0);
				return;
			}
			AiWalkAway(ptGame, hUnit, hTarget, 8, FALSE);
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	if (!MonsterTestPrevModeGetHit(hUnit) && ptAi->adwParam[1] != 1)
	{
		ptAi->adwParam[1] = 0;
		if (ptAi->adwParam[2] || SeedRand(ptSeed, 100) >= ptMonStats->AIParam[2])
		{
			if (SeedRand(ptSeed, 100) < 20)
			{
				AiStepAside(ptGame, hUnit, 6);
				return;
			}
			AiStand(ptGame, hUnit, 15);
			return;
		}
	}
	ptAi->adwParam[1] = 1;
	AiChargeTarget(ptGame, hUnit, hTarget, 0);
}

void __fastcall AiThinkSwampDwellerOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	int nX;
	int nY;

	ptAi = ptParms->ptAi;
	if ((int)ptAi->adwParam[2] >= 2)
	{
		AiUseSkill(ptGame, hUnit, SKILL_SUBMERGE, ptParms->hTarget, 0, 0);
		ptAi->adwParam[2] = 1;
		hUnit->dwFlags0 &= ~14;
		CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 4096);
		CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 256);
		PathSetCollisionPatternByUnit(hUnit, 5);
		PathSetCollisionTestMask(hUnit->ptPath, 0);
		AiThinkIn(ptGame, hUnit, 12);
		return;
	}
	AiThinkSet(ptGame, hUnit, ptAi, ptAi->nThinkKind);
	AiThinkIn(ptGame, hUnit, 1);
}

void __fastcall AiThinkSwampDweller(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	BOOL bInReach;
	int nDist;
	MONSTATSTXT *ptMonStats;
	int nRoll;
	int nX;
	int nY;

	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	if (!ptAi->adwParam[2])
	{
		if (nDist > 32)
		{
			AiUseSkill(ptGame, hUnit, SKILL_SUBMERGE, hTarget, 0, 0);
			AiThinkIn(ptGame, hUnit, 8);
			ptAi->adwParam[2] = 1;
			hUnit->dwFlags0 &= ~14;
			CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 4096);

			CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), 256);
			PathSetCollisionPatternByUnit(hUnit, 5);
			PathSetCollisionTestMask(hUnit->ptPath, 0);
			AiThinkIn(ptGame, hUnit, 12);
			return;
		}
		if (AiThinkEmerge(ptGame, hUnit))
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_EMERGE, hUnit, 0, 0);
			ptAi->adwParam[2] = 2;
		}
		else
			AiStand(ptGame, hUnit, 8);
	}
	else if (ptAi->adwParam[2] == 1)
	{
		if ((nDist < 9 && AiThinkEmerge(ptGame, hUnit)) || (nDist < 20 && (int)ptAi->adwParam[1] > 64 && AiThinkEmerge(ptGame, hUnit)))
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_EMERGE, hUnit, 0, 0);
			ptAi->adwParam[2] = 2;
			return;
		}
		hUnit->dwFlags0 &= ~14;

		CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), 4096);

		CollisnClearPoint((GAMEROOM *)UnitGetPathRoom(hUnit), ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), 256);
		PathSetCollisionPatternByUnit(hUnit, 5);
		PathSetCollisionTestMask(hUnit->ptPath, 0);
		AiThinkIn(ptGame, hUnit, 12);
		AiThinkIn(ptGame, hUnit, 24);
		ptAi->adwParam[2] = 1;
		ptAi->adwParam[1]++;
		return;
	}
	else
	{
		if (!hTarget)
		{
			AiThinkIn(ptGame, hUnit, 32);
			return;
		}
		ptMonStats = ptParms->ptMonStats;
		nRoll = (int)SeedRand(&hUnit->tSeed, 100);
		if (bInReach)
		{
			if (nRoll < ptMonStats->AIParam[0])
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else if (nRoll < ptMonStats->AIParam[0] + 20)
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			else if (nRoll < ptMonStats->AIParam[0] + 25)
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			else if (nRoll < ptMonStats->AIParam[0] + 30)
				AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			else
				AiThinkIn(ptGame, hUnit, 25);
			return;
		}
		if (nDist < 12 && nRoll < ptMonStats->AIParam[1])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (nRoll < 66)
		{
			AiWalkToTargetStep(ptGame, hUnit, hTarget, 4);
			return;
		}
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
	}
}

void __fastcall AiThinkGhoulLord(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	int nDist;
	MONSTATSTXT *ptMonStats;
	BOOL bInReach;
	int nVel;
	int nSkills;
	int fSkill1;
	int fSkill2;
	int fSkill4;
	UNIT *hNear;
	int nNearDist;
	DWORD dwNearDir;
	int nLife;
	int nMax;
	int nRoll;
	D2SEED *ptSeed;

	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	if (!hTarget)
	{
		ptAi->adwParam[2] = 0;
		AiStand(ptGame, hUnit, 10);
		return;
	}
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	bInReach = ptParms->fTargetInReach;
	ptSeed = &hUnit->tSeed;
	if ((DWORD)ptMonStats->nVelocity > 0)
		nVel = (int)(ptMonStats->Run * 100 / (DWORD)ptMonStats->nVelocity);
	else
		nVel = 0;
	if (nVel < 100)
		nVel = 0;
	else
	{
		nVel -= 100;
		if (nVel > 120)
			nVel = 120;
	}

	nSkills = ptMonStats->AIParam[4];
	fSkill1 = nSkills & 1;
	fSkill2 = nSkills & 2;
	fSkill4 = nSkills & 4;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNearDist, &dwNearDir);
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		ptAi->adwParam[2] = 1;
		if (nDist < 20 && nDist > (int)ptAi->adwParam[1])
			ptAi->adwParam[1] = nDist;
		if (bInReach)
		{
			if (SeedRand(ptSeed, 100) <= 30 && fSkill1)
			{
				if (SeedRand(ptSeed, 100) < 50)
				{
					AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_VAMPIREFIREBALL, hTarget, 0, 0);
				}
				else
				{
					SkillsSetLevel(hUnit, SKILL_MISSILESKILL1, 277, 0);
					AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_MISSILESKILL1, hTarget, 0, 0);
				}
			}
			else AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	nLife = UnitCalcLifePercent(hUnit);
	if (ptAi->adwParam[0] == 1)
	{
		if (nLife > 75)
		{
			ptAi->adwParam[0] = 0;
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
		if (nDist < 14 || nDist <= (int)ptAi->adwParam[1])
		{
			AiSetVelocity(hUnit, 0, nVel, 0);
			if (AiWalkAway(ptGame, hUnit, hTarget, 8, TRUE))
				return;
		}
		if (nDist < ptMonStats->AIParam[2] && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			if (!(SeedRand(ptSeed, 100) <= 20 && fSkill2) && nNearDist <= 20 && fSkill1)
			{
				if (!hNear)
				{
					AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
					return;
				}
				if (SeedRand(ptSeed, 100) < 50)
				{
					AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_VAMPIREFIREBALL, hNear, 0, 0);
					return;
				}
				SkillsSetLevel(hUnit, SKILL_MISSILESKILL1, 277, 0);
				AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_MISSILESKILL1, hNear, 0, 0);
				return;
			}
			if (fSkill2)
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_VAMPIREFIREWALL, hTarget, 0, 0);
				return;
			}
		}
	}
	else
	{
		ptAi->adwParam[0] = 0;
		if (nLife < 33)
		{
			ptAi->adwParam[0] = 1;
			if (AiWalkAway(ptGame, hUnit, hTarget, 8, FALSE))
				return;
		}
		if (bInReach)
		{
			ptAi->adwParam[2] = 1;
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
			{
				if (!(SeedRand(ptSeed, 100) <= 30 && fSkill1))
				{
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
					return;
				}
				if (hNear)
				{
					if (SeedRand(ptSeed, 100) < 50)
					{
						AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_VAMPIREFIREBALL, hNear, 0, 0);
						return;
					}
					SkillsSetLevel(hUnit, SKILL_MISSILESKILL1, 277, 0);
					AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_MISSILESKILL1, hNear, 0, 0);
					return;
				}
			}
			if (SeedRand(ptSeed, 100) < 33)
			{
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
				return;
			}
			AiStand(ptGame, hUnit, 15);
			return;
		}
		if (nDist < ptMonStats->AIParam[2])
		{
			ptAi->adwParam[2] = 1;
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
			{
				nMax = 0;
				if (fSkill1)
					nMax = 50;
				if (fSkill2)
					nMax += 25;
				if (fSkill4)
					nMax += 25;
				if (nMax)
					nRoll = (int)SeedRand(ptSeed, nMax);
				else
					nRoll = 0;
				if (!DrlgGetActNum(DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hUnit))))
					nRoll = 0;
				if (nRoll < 50 && nNearDist <= 20 && fSkill1)
				{
					if (hNear)
					{
						if (SeedRand(ptSeed, 100) < 50)
							AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_VAMPIREFIREBALL, hNear, 0, 0);
						else
						{
							SkillsSetLevel(hUnit, SKILL_MISSILESKILL1, 277, 0);
							AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_MISSILESKILL1, hNear, 0, 0);
						}
					}
					else AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
					return;
				}
				if (nRoll < 75 && fSkill2)
				{
					AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_VAMPIREFIREWALL, hTarget, 0, 0);
					return;
				}
				if (fSkill4)
				{
					AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_VAMPIREMETEOR, hTarget, 0, 0);
					return;
				}
				AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
				return;
			}
			if (nDist > 10)
			{
				AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
				return;
			}
			if (SeedRand(ptSeed, 100) < 33)
			{
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
				return;
			}
			if (nDist < 5 && SeedRand(ptSeed, 100) < 50)
			{
				AiWalkAway(ptGame, hUnit, hTarget, 8, FALSE);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
		if (ptAi->adwParam[2])
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkZakarumite(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	UNIT *hLeader;
	DWORD dwOwnerType;
	MONSTATSTXT *ptMonStats;
	int nVel;
	PLRINFO *ptInfo;
	BOOL bInReach;
	AIGENERAL *ptAi;
	int nLife;
	int nX;
	int nY;
	MONSTERSCALE tScale;
	DWORD dwChance;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	hLeader = hTarget;
	if (hTarget->eType == UNIT_MONSTER)
	{ DWORD dwOwnerId;
		AiGetOwnerId(hTarget, &dwOwnerId, &dwOwnerType);
		if (dwOwnerType == UNIT_PLAYER)
			hLeader = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
	}
	ptMonStats = ptParms->ptMonStats;
	if ((DWORD)ptMonStats->nVelocity > 0)
		nVel = (int)(ptMonStats->Run * 100 / (DWORD)ptMonStats->nVelocity);
	else
		nVel = 0;
	if (nVel < 100)
		nVel = 0;
	else
	{
		nVel -= 100;
		if (nVel > 120)
			nVel = 120;
	}

	if (hLeader && hLeader->eType == UNIT_PLAYER)
	{
		ptInfo = (PLRINFO *)UnitGetPlrInfo(hLeader);
		if (StepTestGridBit(ptInfo->apQuestRecords[ptGame->bDifficultyLevel], 21, 0))
		{
			AiSetVelocity(hUnit, 0, nVel, 0);
			if (AiRunAway(ptGame, hUnit, hTarget, 8, TRUE))
				return;
			AiStepAside(ptGame, hUnit, 6);
			return;
		}
	}
	bInReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	nLife = UnitCalcLifePercent(hUnit);
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		if (!ptAi->adwParam[1] && nLife < ptMonStats->AIParam[2])
		{
			ptAi->adwParam[0] = 0;
			AiSetVelocity(hUnit, 0, nVel, 0);
			if (AiRunAway(ptGame, hUnit, hTarget, 8, TRUE))
				return;
			ptAi->adwParam[1] = 5;
		}
		if (CollisnTestPoint((GAMEROOM *)UnitGetPathRoom(hUnit), ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), 64))
		{
			if (bInReach)
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			else
				AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
	}
	if (ptAi->adwParam[1])
		ptAi->adwParam[1]--;
	if (bInReach)
	{
		if (ptAi->adwParam[0] && SeedRand(ptSeed, 100) >= ptMonStats->AIParam[0])
		{
			if (SeedRand(ptSeed, 100) < 80)
				AiStand(ptGame, hUnit, 10);
			else
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
			return;
		}
		ptAi->adwParam[0] = 1;
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		else
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	MonsterGetScale(&tScale, ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), hUnit);
	dwChance = (DWORD)(ptMonStats->AIParam[3] + tScale.nDifficulty * 10);
	ptAi->adwParam[0] = 0;
	if (SeedRand(ptSeed, 100) < dwChance)
	{
		AiSetVelocity(hUnit, 0, nVel, 0);
		AiRunToTarget(ptGame, hUnit, hTarget);
		return;
	}
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiThinkSexton(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	int nLife;
	int nX;
	int nY;
	int nTargetX;
	int nTargetY;
	int nShift;
	DWORD dwChance;
	AIFINDRECORD tFind;
	UNIT *hFound;

	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	nLife = UnitCalcLifePercent(hUnit);
	if ((MonsterTestPrevModeGetHit(hUnit) || bInReach) && nLife < 33 && !ptAi->adwParam[0])
	{
		ptAi->adwParam[0] = 1;
		nX = (int)UnitGetX(hUnit);
		nY = (int)UnitGetY(hUnit);
		nTargetX = (int)UnitGetX(hTarget);
		nTargetY = (int)UnitGetY(hTarget);
		if (bInReach)
			nShift = 2;
		else
			nShift = 0;
		nTargetX += (nTargetX - nX) << nShift;
		nTargetY += (nTargetY - nY) << nShift;
		if (MonsterCanUseSkill(ptGame, hUnit, 184, NULL, nTargetX, nTargetY))
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_MONTELEPORT, NULL, nTargetX, nTargetY);
			return;
		}
	}
	ptAi->adwParam[0] = 0;
	dwChance = ptMonStats->AIParam[0];
	if (nLife > 0 && nLife < 100)
		dwChance += (100 - nLife) >> 3;
	if (bInReach)
	{
		if (SeedRand(&hUnit->tSeed, 100) < dwChance)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	tFind.tHurt.hFound = NULL;
	tFind.tHurt.nFound = 0;
	AiFind(ptGame, hUnit, &tFind, AiThinkFindHurtZakarum, 1);
	hFound = tFind.tHurt.hFound;
	if (hFound && SeedRand(&hUnit->tSeed, 100) < 25)
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_ZAKARUMHEAL, hFound, 0, 0);
		return;
	}
	if (UnitLineClear(hUnit, hTarget))
	{
		if (SeedRand(&hUnit->tSeed, 100) < dwChance)
		{
			if (!ptAi->adwParam[2] && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_MONBLIZZARD, hTarget, 0, 0);
				ptAi->adwParam[2] = 1;
				return;
			}
			ptAi->adwParam[2] = 0;
			if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[2])
			{
				SkillsSetLevel(hUnit, SKILL_MISSILESKILL1, 170, 0);
				AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_MISSILESKILL1, hTarget, 0, 0);
				return;
			}
			AiStand(ptGame, hUnit, 12);
			return;
		}
	}
	else if (SeedRand(&hUnit->tSeed, 100) < dwChance && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_MONBLIZZARD, hTarget, 0, 0);
		return;
	}
	if (SeedRand(&hUnit->tSeed, 100) < 30)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 20);
}

UNIT * __fastcall AiThinkFindHurtZakarum(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	DWORD dwLife;

	if (hUnit != hCandidate && hCandidate->eType == UNIT_MONSTER && StatsUnitsTestSameAlignment(hUnit, hCandidate) && StatsUnitGetAlignment(hCandidate) && hCandidate->dwClassId >= 235 && hCandidate->dwClassId <= 241 && hCandidate->dwMode && hCandidate->dwMode != MONMODE_DEAD && UnitCalcLifePercent(hCandidate) <= 60)
	{

		if ((DWORD)StatsUnitCalcMaxHp(hCandidate) != StatsUnitGetValue(hCandidate, 6) && (DWORD)AiThinkDistance(hUnit, hCandidate) < 36)
		{
			ptFind->tHurt.hFound = hCandidate;
			ptFind->tHurt.nFound++;
		}
	}
	return NULL;
}

void __fastcall AiThinkCouncilMember(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	BOOL bInReach;
	UNIT *hTarget;
	int nLife;
	int nRoll;
	int nX;
	int nY;
	AIFINDRECORD tFind;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	nLife = UnitCalcLifePercent(hUnit);
	MonsterTestPrevModeGetHit(hUnit);
	ptSeed = &hUnit->tSeed;
	if (ptAi->adwParam[0] == 2)
	{
		if (bInReach)
		{
			AiWalkAway(ptGame, hUnit, hTarget, 6, TRUE);
			return;
		}
		nRoll = (int)SeedRand(ptSeed, 100);
		if (nRoll < 40)
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_HYDRA, hTarget, (int)UnitGetX(hTarget) - 5, (int)UnitGetY(hTarget) - 5);
			goto lRoam;
		}
		if (nRoll < 80)
		{
			tFind.tWeak.hFound = NULL;
			tFind.tWeak.nLife = 0;
			AiFind(ptGame, hUnit, &tFind, AiThinkFindWeakestFellow, 1);
			if (tFind.tWeak.hFound)
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_ZAKARUMHEAL, tFind.tWeak.hFound, 0, 0);
				ptAi->adwParam[0] = 0;
				return;
			}
		}
		AiStand(ptGame, hUnit, 12);
		goto lRoam;
	}
	if (bInReach)
	{
		if (!ptAi->adwParam[0] && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (ptAi->adwParam[0] == 1 || SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
			goto lRoam;
		}
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1] && nLife < 99)
	{
		ptAi->adwParam[0] = 2;
		AiStand(ptGame, hUnit, 8);
		return;
	}
	if (nLife < ptMonStats->AIParam[3] && (int)ptAi->adwParam[1] < 5)
	{
		ptAi->adwParam[0] = 1;
		AiWalkAway(ptGame, hUnit, hTarget, 6, TRUE);
		AiThinkIn(ptGame, hUnit, 32);
		ptAi->adwParam[1]++;
		return;
	}
	if (bInReach)
	{
		ptAi->adwParam[0] = 1;
		AiStand(ptGame, hUnit, 12);
		return;
	}
	if (!ptAi->adwParam[0])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	ptAi->adwParam[0] = 0;
	AiStepAside(ptGame, hUnit, 12);
	return;
lRoam:
	ptAi->adwParam[0] = 0;
}

UNIT * __fastcall AiThinkFindWeakestFellow(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nLife;
	DWORD dwLife;

	if (hCandidate->eType != UNIT_MONSTER || !StatsUnitsTestSameAlignment(hUnit, hCandidate) || !StatsUnitGetAlignment(hCandidate) || !hCandidate->dwMode || hCandidate->dwMode == MONMODE_DEAD)
		return NULL;
	nLife = UnitCalcLifePercent(hCandidate);
	if (nLife > 75)
		return NULL;
	if (ptFind->tWeak.nLife <= 0)
		ptFind->tWeak.nLife = 100;
	dwLife = StatsUnitGetValue(hCandidate, 6);
	if ((DWORD)StatsUnitCalcMaxHp(hCandidate) != dwLife && (DWORD)AiThinkDistance(hUnit, hCandidate) < 30 && ptFind->tWeak.nLife > nLife)
	{
		ptFind->tWeak.nLife = nLife;
		ptFind->tWeak.hFound = hCandidate;
	}
	return NULL;
}

void __fastcall AiThinkRatManHitAndBackOff(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	int nTargetLife;
	AICOMMAND *ptCommand;
	UNIT *hGoal;
	D2SEED *ptSeed;

	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	if (!hTarget)
	{
		ptAi->adwParam[0] = (DWORD)ptParms->hTarget;
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	nTargetLife = UnitCalcLifePercent(hTarget);
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand)
	{
		if (ptCommand->nCommand == 1)
		{
			hGoal = SUnitFind(ptGame, ptCommand->dwArg2, ptCommand->dwArg1);
			if (hGoal)
			{
				ptAi->adwParam[0] = 0;
				ptAi->adwParam[1] = 0;
				AiSetVelocity(hUnit, 13, 50, 0);
				AiWalkToTarget(ptGame, hUnit, hGoal, 0);
				AiPopCommand(ptGame, hUnit);
				return;
			}
		}
		if (ptCommand->nCommand == 14)
		{
			hGoal = SUnitFind(ptGame, ptCommand->dwArg2, ptCommand->dwArg1);
			if (hGoal)
			{
				ptAi->adwParam[0] = 0;
				ptAi->adwParam[1] = 0;
				AiSetVelocity(hUnit, 13, 50, 0);
				AiWalkToTarget(ptGame, hUnit, hGoal, 0);
				AiPopCommand(ptGame, hUnit);
				return;
			}
		}
		AiPopCommand(ptGame, hUnit);
	}
	if (bInReach && ptAi->adwParam[0] != 2)
	{
		if (!ptAi->adwParam[0])
		{
			ptAi->adwParam[0] = 1;
			ptAi->adwParam[1] = 0;
		}
		ptAi->adwParam[1]++;
		if ((int)ptAi->adwParam[1] > 4 && nTargetLife > 33)
			ptAi->adwParam[0] = 2;
		else
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	switch (ptAi->adwParam[0])
	{
	case 0:
		AiSetVelocity(hUnit, 13, 50, 0);
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	case 1:
		ptAi->adwParam[1]++;
		if ((int)ptAi->adwParam[1] > 4 && nTargetLife > 33)
			ptAi->adwParam[0] = 2;
	default:
		AiStand(ptGame, hUnit, 10);
		return;
	case 2:
		if (nDist > 12)
		{
			if (SeedRand(ptSeed, 100) < 20)
			{
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
				return;
			}
		}
		else
		{
			AiSetVelocity(hUnit, 2, 50, 0);
			if (AiWalkAway(ptGame, hUnit, hTarget, 14, TRUE))
				return;
		}
		ptAi->adwParam[0] = 0;
		AiStand(ptGame, hUnit, 10);
		return;
	}
}

void __fastcall AiThinkRatManBackOffInSight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	AICOMMAND *ptCommand;
	UNIT *hGoal;
	UNIT *hNear;
	int nNearDist;
	DWORD dwNearDir;

	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	if (!hTarget)
	{
		ptAi->adwParam[0] = 0;
		AiStand(ptGame, hUnit, 10);
		return;
	}
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand)
	{
		if (ptCommand->nCommand == 1)
		{
			hGoal = SUnitFind(ptGame, ptCommand->dwArg2, ptCommand->dwArg1);
			if (hGoal)
			{
				ptAi->adwParam[0] = 0;
				ptAi->adwParam[1] = 0;
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hGoal);
				AiPopCommand(ptGame, hUnit);
				return;
			}
		}
		if (ptCommand->nCommand == 14)
		{
			hGoal = SUnitFind(ptGame, ptCommand->dwArg2, ptCommand->dwArg1);
			if (hGoal)
			{
				ptAi->adwParam[0] = 0;
				ptAi->adwParam[1] = 0;
				AiSetVelocity(hUnit, 13, 50, 0);
				AiWalkToTarget(ptGame, hUnit, hGoal, 0);
				AiPopCommand(ptGame, hUnit);
				return;
			}
		}
		AiPopCommand(ptGame, hUnit);
	}
	if (!bInReach && nDist > 20)
	{
		AiSetVelocity(hUnit, 0, 50, 0);
		AiWalkAround(ptGame, hUnit, hTarget, 6);
		return;
	}
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNearDist, &dwNearDir);
	if ((bInReach || nDist < 6) && SeedRand(&hUnit->tSeed, 100) < 30)
		ptAi->adwParam[0] = 2;
	switch (ptAi->adwParam[0])
	{
	case 0:
		ptAi->adwParam[1]++;
		if ((int)ptAi->adwParam[1] > (int)SeedRand(&hUnit->tSeed, 3) + 3)
		{
			ptAi->adwParam[0] = 1;
			ptAi->adwParam[1] = 0;
		}
		if (hNear)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
			return;
		}
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	case 1:
		ptAi->adwParam[0] = 0;
		ptAi->adwParam[1] = 0;
		AiSetVelocity(hUnit, 0, 50, 0);
		if (AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, TRUE))
			return;
		goto lStand;
	case 2:
		if (nDist > 12)
		{
			if (SeedRand(&hUnit->tSeed, 100) < 20 && AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, TRUE))
				return;
			ptAi->adwParam[0] = 0;
			ptAi->adwParam[1] = 0;
			goto lStand;
		}
		AiSetVelocity(hUnit, 2, 50, 0);
		if (AiWalkAway(ptGame, hUnit, hTarget, 14, TRUE))
			return;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		ptAi->adwParam[0] = 0;
		ptAi->adwParam[1] = 0;
		return;
	default:
lStand:
		AiStand(ptGame, hUnit, 10);
		return;
	}
}

void __fastcall AiThinkResetThinkOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	AIPARMS *ptAiParms = ptParms;
	ptAi = ptParms->ptAi;
	if (StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, 0);
	AiThinkSet(ptGame, hUnit, ptAiParms->ptAi, ptAi->nThinkKind);
	AiStand(ptGame, hUnit, 1);
}

void __fastcall AiThinkRatManShaman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATSTXT *ptMonStats;
	int nLevel;
	AIFINDRECORD tFind;
	UNIT *hDead;
	int nDead;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	nLevel = (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 178, -1), 1);
	if (nLevel <= 0)
		nLevel = 1;
	if (nDist < nLevel && !StatsGetState(hUnit, 12))
	{
		AICOMMAND tCommand;

		tCommand.nCommand = 1;
		tCommand.dwArg1 = hTarget->dwId;
		tCommand.dwArg2 = hTarget->eType;
		AiCommandMinions(ptGame, hUnit, &tCommand);
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_FETISHINFERNO, hTarget, 0, 0);
		return;
	}
	if (StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, 0);
	tFind.tDead.hUnit = NULL;
	tFind.tDead.nCount = 0;
	tFind.tDead.nMax = 100;
	AiFind(ptGame, hUnit, &tFind, NULL, 9);
	hDead = tFind.tDead.hUnit;
	nDead = tFind.tDead.nCount;
	if (hDead && SeedRand(&hUnit->tSeed, 100) < (DWORD)(ptMonStats->AIParam[0] + nDead * 8) && MonsterCanUseSkill(ptGame, hUnit, 181, hDead, 0, 0))
	{
		if (tFind.tDead.nDist > 15)
		{
			AiWalkAround(ptGame, hUnit, hDead, 10);
			return;
		}
		{
			AICOMMAND tCommand;

			tCommand.nCommand = 14;
			tCommand.dwArg1 = hDead->dwId;
			tCommand.dwArg2 = UNIT_MONSTER;
			AiCommandMinions(ptGame, hUnit, &tCommand);
			AiUseSkill(ptGame, hUnit, SKILL_RESURRECT, hDead, 0, 0);
			return;
		}
	}
	if (nDist > nLevel)
	{
		UNIT *hFound;

		tFind.nCount = 0;
		hFound = AiFind(ptGame, hUnit, &tFind, AiThinkCountFellows, 10);
		if (!tFind.nCount && SeedRand(&hUnit->tSeed, 100) < 80)
		{
			AiWalkAround(ptGame, hUnit, hTarget, (BYTE)(nLevel - 1));
			return;
		}
		if (hFound && nDist < 20 && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_FETISHAURA, hFound, 0, 0);
			return;
		}
	}
	if (SeedRand(&hUnit->tSeed, 100) < 50)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

UNIT * __fastcall AiThinkCountFellows(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	DWORD dwClass;

	dwClass = MonsterUnitGetTypeLocalIndex(hCandidate);
	if ((dwClass == 141 || dwClass == 396) && (hCandidate->dwFlags0 & 2))
		ptFind->nCount++;
	if ((DWORD)AiThinkDistance(hUnit, hCandidate) > 26)
		return NULL;
	if (StatsGetState(hCandidate, 25))
		return NULL;
	if (SUnitIsDead(hCandidate))
		return NULL;
	else
		return hCandidate;
}

void __fastcall AiThinkWaterWatcherLimb(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATSTXT *ptMonStats;
	UNIT *hOwner;
	DWORD dwOwnerMode;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	dwOwnerMode = hOwner->dwMode;
	if (dwOwnerMode == MONMODE_DEAD && SeedRand(ptSeed, 100) < 40)
	{
		SUnitDmgKill(ptGame, hUnit, SUnitGetTarget(ptGame, hOwner), TRUE);
		return;
	}
	if (!ptAi->adwParam[2])
	{
		AiUseSkill(ptGame, hUnit, SKILL_SUBMERGE, hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, 8);
		ptAi->adwParam[1] = ptMonStats->AIParam[2] * 25 + ptGame->nFrame;
		ptAi->adwParam[2] = 1;
		return;
	}
	if (ptAi->adwParam[2] != 1 && (nDist > 12 || (!bInReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1]) || (dwOwnerMode == 14 && SeedRand(ptSeed, 100) < 50)) && ptGame->nFrame > (int)ptAi->adwParam[1])
	{
		AiUseSkill(ptGame, hUnit, SKILL_SUBMERGE, hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, 8);
		ptAi->adwParam[1] = ptMonStats->AIParam[2] * 25 + ptGame->nFrame;
		ptAi->adwParam[2] = 1;
		return;
	}
	if (ptAi->adwParam[2] == 1)
	{
		if ((bInReach || nDist < 12) && ptGame->nFrame > (int)ptAi->adwParam[1] && (dwOwnerMode != 14 || SeedRand(ptSeed, 100) < 5))
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_EMERGE, hUnit, 0, 0);
			ptAi->adwParam[1] = ptMonStats->AIParam[3] * 25 + ptGame->nFrame;
			ptAi->adwParam[2] = 2;
			return;
		}
		if (ptAi->adwParam[2] == 1)
		{
			AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[4]);
			return;
		}
	}
	if (bInReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[4]);
}

void __fastcall AiThinkWaterWatcherHead(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	UNIT *hNear;

	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, (DWORD *)&bInReach);
	if (!ptAi->adwParam[2])
	{
		AiUseSkill(ptGame, hUnit, SKILL_SUBMERGE, hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, 8);
		ptAi->adwParam[1] = ptMonStats->AIParam[2] * 25 + ptGame->nFrame;
		ptAi->adwParam[2] = 1;
		return;
	}
	if (ptAi->adwParam[2] != 1 && (nDist > 12 || (!bInReach && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])) && ptGame->nFrame > (int)ptAi->adwParam[1])
	{
		AiUseSkill(ptGame, hUnit, SKILL_SUBMERGE, hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, 20);
		ptAi->adwParam[1] = ptMonStats->AIParam[2] * 25 + ptGame->nFrame;
		ptAi->adwParam[2] = 1;
		return;
	}
	if (ptAi->adwParam[2] == 1)
	{
		if ((bInReach || (hTarget && SeedRand(&hUnit->tSeed, 100) < 75)) && ptGame->nFrame > (int)ptAi->adwParam[1])
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_EMERGE, hUnit, 0, 0);
			ptAi->adwParam[1] = ptMonStats->AIParam[3] * 25 + ptGame->nFrame;
			ptAi->adwParam[2] = 2;
			return;
		}
		if (ptAi->adwParam[2] == 1)
		{
			AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[4]);
			return;
		}
	}
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[4]);
}

void __fastcall AiThinkPatrolInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hOwner;
	int nOwnerX;
	int nOwnerY;
	int nX;
	int nY;
	AIGENERAL *ptAi;

	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
	{
#line 4693
		D2ASSERT(0);
	}
	nOwnerX = (int)UnitGetX(hOwner);
	nOwnerY = (int)UnitGetY(hOwner);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	ptAi = ptParms->ptAi;
	ptAi->adwParam[0] = nX - nOwnerX;
	ptAi->adwParam[1] = nY - nOwnerY;
	if (hOwner == hUnit)
		ptAi->adwParam[2] = SeedRand(&hUnit->tSeed, 100);
}

void __fastcall AiThinkPatrol(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	BOOL bBroken;
	AICOMMAND tCommand;
	int nStep;
	int nX;
	int nY;
	int nAside;
	D2SEED *ptSeed;

	ptAi = ptParms->ptAi;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand && ptCommand->nCommand == 8)
	{
		AiRemoveFromOwner(hUnit);
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
		AiStand(ptGame, hUnit, 10);
		return;
	}
	bBroken = FALSE;
	AiForEachMinion(hUnit, (DWORD)&bBroken, 0, (PFNAIMINIONFN)AiThinkPatrolOnMinion);
	if (!MonsterTestPrevModeGetHit(hUnit) && !bBroken)
	{
		if (AiGetOwner(hUnit) == hUnit)
		{
			ptSeed = &hUnit->tSeed;
			if (SeedRand(ptSeed, 100) < 30)
			{
				AiStand(ptGame, hUnit, 10);
				return;
			}
			nStep = (int)ptAi->adwParam[2] + 1;
			if (nStep >= 100)
				nStep = 0;
			nX = (int)UnitGetX(hUnit);
			nY = (int)UnitGetY(hUnit);
			nAside = (int)SeedRand(ptSeed, 10);
			if (nStep < 25)
			{
				if (SeedNext(&hUnit->tSeed) & 1)
					nAside = -nAside;
				nX += nAside;
				nY -= 5;
			}
			else if (nStep < 50)
			{
				if (SeedNext(&hUnit->tSeed) & 1)
					nAside = -nAside;
				nX += 5;
				nY += nAside;
			}
			if (nStep >= 50 && nStep < 75)
			{
				if (SeedNext(&hUnit->tSeed) & 1)
					nAside = -nAside;
				nX += nAside;
				nY += 5;
			}
			if (nStep >= 75)
			{
				if (SeedNext(&hUnit->tSeed) & 1)
					nAside = -nAside;
				nX -= 5;
				nY += nAside;
			}
			if (AiWalkToPoint(ptGame, hUnit, nX, nY))
			{
				tCommand.nCommand = 2;
				tCommand.dwArg1 = (DWORD)nX;
				tCommand.dwArg2 = (DWORD)nY;
				AiCommandMinions(ptGame, hUnit, &tCommand);
			}
			else
				nStep += 25;
			ptAi->adwParam[2] = (DWORD)nStep;
			return;
		}
		if (!ptCommand)
		{
			AiStand(ptGame, hUnit, 15);
			return;
		}
		nX = (int)(ptCommand->dwArg1 + ptAi->adwParam[0]);
		nY = (int)(ptCommand->dwArg2 + ptAi->adwParam[1]);
		AiPopCommand(ptGame, hUnit);
		AiWalkToPoint(ptGame, hUnit, nX, nY);
		return;
	}
	tCommand.nCommand = 8;
	AiCommandMinions(ptGame, hUnit, &tCommand);
	AiRemoveFromOwner(hUnit);
	AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkPatrolOnMinion(UNIT *hMinion, BOOL *pbFlag, DWORD dwUnused)
{
	if (!hMinion || MonsterUnitTestFieldC(hMinion))
		*pbFlag = TRUE;
}

void __fastcall AiThinkGriswold(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < 80)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (SeedRand(ptSeed, 100) < 50)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkSkeleton(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]); return; }
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkSkeletonArcher(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	DWORD dwNearDir;
	UNIT *hNear;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwNearDir);
		if (hNear)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
			return;
		}
	}
	ptMonStats = ptParms->ptMonStats;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwNearDir);
	if (hNear && nDist < 20)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
			return;
		}
		if (SeedRand(ptSeed, 100) < 20)
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		AiWalkToDistance(ptGame, hUnit, hTarget, ptMonStats->AIParam[3], ptMonStats->AIParam[4]);
		return;
	}
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiThinkGhost(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]); return; }
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiWalkToDistance(ptGame, hUnit, hTarget, 12, 0);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkFlyingScimitar(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	D2SEED *ptSeed;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 2, FALSE);
			return;
		} AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
	}
	else
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiWalkToDistance(ptGame, hUnit, hTarget, 8, 1);
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		} AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
	}

}

void __fastcall AiThinkHuntress(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	AIFINDRECORD tFind;
	D2SEED *ptSeed;
	UNIT *hFound;

	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[3]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetVelocity(hUnit, 0, 75, 0);
		AiChargeTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[4])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	tFind.tUnit.hUnit = NULL;
	tFind.tUnit.nDist = 2147483647;
	AiFind(ptGame, hUnit, &tFind, AiThinkKinFindFn, 1);
	hFound = tFind.tUnit.hUnit;
	if (hFound && tFind.tUnit.nDist > ptMonStats->AIParam[2])
	{
		AiSetVelocity(hUnit, 0, 75, 0);
		AiWalkToTarget(ptGame, hUnit, hFound, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[3]);
}

UNIT * __fastcall AiThinkKinFindFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	if (hCandidate->eType == UNIT_MONSTER && hUnit != hCandidate && hUnit->dwClassId == hCandidate->dwClassId && hCandidate->dwMode && hCandidate->dwMode != MONMODE_DEAD)
	{
		nDist = AiThinkDistance(hUnit, hCandidate);
		if (nDist < ptFind->tUnit.nDist)
		{
			ptFind->tUnit.hUnit = hCandidate;
			ptFind->tUnit.nDist = nDist;
		}
	}
	return NULL;
}

void __fastcall AiThinkSlinger(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bInReach;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nDist;
	DWORD dwNearDir;
	UNIT *hNear;
	AIFINDRECORD tFind;

	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwNearDir);
	if ((bInReach || nDist < 8) && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[3])
	{
		AiWalkAway(ptGame, hUnit, hTarget, 16, TRUE);
		AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[4]);
		return;
	}
	if (nDist > 12 && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
	{
		AiWalkAround(ptGame, hUnit, hTarget, 4);
		return;
	}
	if (hNear && nDist < 30)
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
			return;
		} AiStand(ptGame, hUnit, ptMonStats->AIParam[4]);
	}
	else
	{
		tFind.tUnit.hUnit = NULL;
		tFind.tUnit.nDist = 2147483647;
		AiFind(ptGame, hUnit, &tFind, AiThinkKinFindFn, 1);
		if (tFind.tUnit.hUnit && tFind.tUnit.nDist > ptMonStats->AIParam[2])
		{
			AiWalkToTarget(ptGame, hUnit, tFind.tUnit.hUnit, AIMOVE_ALL);
			return;
		} AiStand(ptGame, hUnit, ptMonStats->AIParam[4]);
	}

}

void __fastcall AiThinkSandMaggotOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	AIGENERAL *ptAi;
	DWORD dwParam;

	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 14, FALSE);
	ptAi = ptParms->ptAi;
	if (ptCommand->dwArg4 == 1)
	{
		AiUseSkill(ptGame, hUnit, SKILL_MAGOTTUP, SUnitGetTarget(ptGame, hUnit), 0, 0);
		AiThinkWithin(ptGame, hUnit, 30);
		ptCommand->dwArg4 = 0;
		return;
	}
	dwParam = ptAi->adwParam[2];
	AiThinkSet(ptGame, hUnit, ptAi, ptAi->nThinkKind);
	ptAi->adwParam[2] = dwParam;
	AiThinkWithin(ptGame, hUnit, 1);
}

void __fastcall AiThinkSandMaggot(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	BOOL bInReach;
	MONSTATSTXT *ptMonStats;
	int nNearDist;
	DWORD dwNearDir;
	UNIT *hNear;
	D2SEED *ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNearDist, &dwNearDir);
	if ((int)ptAi->adwParam[0] < 3 && !hTarget && (!hNear || nNearDist > 10) && ptGame->nFrame > (int)ptAi->adwParam[1])
	{
		AiUseSkill(ptGame, hUnit, SKILL_MAGOTTDOWN, NULL, 0, 0);
		AiThinkWithin(ptGame, hUnit, 30);
		ptAi->adwParam[1] = ptMonStats->AIParam[4] + ptGame->nFrame;
		ptAi->adwParam[0] = 3;
		return;
	}
	if ((hTarget || (hNear && nNearDist < 16)) && ptAi->adwParam[0] == 3 && ptGame->nFrame > (int)ptAi->adwParam[1])
	{
		AiUseSkill(ptGame, hUnit, SKILL_MAGOTTUP, hTarget, 0, 0);
		AiThinkWithin(ptGame, hUnit, 25);
		ptAi->adwParam[1] = ptMonStats->AIParam[4] + ptGame->nFrame;
		ptAi->adwParam[0] = 1;
		return;
	}
	if (ptAi->adwParam[0] == 3)
	{
		AiThinkWithin(ptGame, hUnit, 20);
		return;
	}
	if ((DWORD)MonsterGetLifePercent(hUnit) < 25 && nNearDist < 7 && ptGame->nFrame > (int)ptAi->adwParam[1] && SeedRand(ptSeed, 100) < 20)
	{
		AiUseSkill(ptGame, hUnit, SKILL_MAGOTTDOWN, hTarget, 0, 0);
		AiThinkWithin(ptGame, hUnit, 30);
		ptAi->adwParam[1] = ptMonStats->AIParam[4] + ptGame->nFrame;
		ptAi->adwParam[0] = 3;
		return;
	}
	if (bInReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (hNear && nNearDist < 15 && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hNear);
		return;
	}
	if (SeedRand(ptSeed, 100) < 20)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, FALSE);
		return;
	}
	if ((int)ptAi->adwParam[2] < ptMonStats->AIParam[2] && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		if (ptAi->adwParam[0] == 2)
		{
			ptAi->adwParam[2]++;
			ptAi->adwParam[0] = 1;
			AiUseSkill(ptGame, hUnit, SKILL_MAGOTTLAY, hTarget, 0, 0);
			AiThinkWithin(ptGame, hUnit, 20);
			return;
		}
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, FALSE);
		ptAi->adwParam[0] = 2;
		return;
	}
	AiThinkWithin(ptGame, hUnit, 12);
}

void __fastcall AiThinkSandMaggotQueen(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hSpawn;
	MONSTATSTXT *ptMonStats;

	int nX;
	int nY;
	int nClass;
	int nMode;
	GAMEROOM *hRoom;

	ptMonStats = ptParms->ptMonStats;

	if (ptParms->ptAi->adwParam[2])
	{
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1] * 25);
		ptParms->ptAi->adwParam[2] = 0;
		return;
	}
	if (!ptParms->ptAi->adwParam[1])
	{
		if ((int)ptParms->ptAi->adwParam[0] < ptMonStats->AIParam[0])
		{
			AiSetModeToPoint(ptGame, hUnit, UnitGetX(hUnit), UnitGetY(hUnit), MONMODE_SKILL1);

			AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[1]);
			ptParms->ptAi->adwParam[1] = 1;
			return;
		}
	}
	if (ptParms->ptAi->adwParam[1])
	{
		MonsterGetSpecialPosition(hUnit, &nClass, &nX, &nY, &nMode, 0, AiGetField3C);
		hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
		if (hRoom)
		{
			hSpawn = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, (DWORD)nMode, 2, 66);
			if (hSpawn)
			{
				hSpawn->dwFlags0 |= 67108864;
				ptParms->ptAi->adwParam[0]++;
			}
		}
		AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[1]);
		ptParms->ptAi->adwParam[1] = 0;
		ptParms->ptAi->adwParam[2] = 1;
	}
}

void __fastcall AiThinkTombViper(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	BOOL bInReach;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nX;
	int nY;
	D2SEED *ptSeed;

	nDist = ptParms->nDist;
	ptSeed = &hUnit->tSeed;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	if (ptParms->ptAi->adwParam[0])
		StatsUnitSetActiveStateBit(hUnit, 90, 0);
	if (bInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[4]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (nDist < 8 && SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
	{
		nY = (int)UnitGetY(hTarget);

		if (MonsterCanUseSkill(ptGame, hUnit, 107, hTarget, ((int)UnitGetX(hTarget)), nY))
		{
			AiUseSkill(ptGame, hUnit, SKILL_CHARGE, hTarget, 0, 0);
			StatsUnitSetActiveStateBit(hUnit, 90, 1);
			ptParms->ptAi->adwParam[0] = 1;
			return;
		}
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[4]);
}

void __fastcall AiThinkBalrog(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	MONSTATSTXT *ptMonStats;

	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	if (StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, 0);
	if (bInReach)
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_FETISHINFERNO, hTarget, 0, 0);
		return;
	}
	if (SeedRand(&hUnit->tSeed, 100) < 80)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkBlunderbore(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	MONSTERSCALE tScale;
	DWORD dwChance;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		MonsterGetScale(&tScale, ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), hUnit);
		dwChance = (DWORD)(ptMonStats->AIParam[0] + tScale.nDifficulty * 10);
		if (SeedRand(ptSeed, 100) < dwChance)
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[4])
				AiUseSkill(ptGame, hUnit, SKILL_SMITE, hTarget, 0, 0);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[3]);
}

void __fastcall AiThinkDungSoldier(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	int nDist;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	MONSTATSTXT *ptMonStats;
	AIGENERAL *ptAi;
	D2SEED *ptSeed;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptSeed = &hUnit->tSeed;
	ptCommand = AiGetCommand(hUnit);
	if (!ptCommand && nDist < 20 && AiGetOwner(hUnit) == hUnit && SeedRand(ptSeed, 100) < 20)
	{
		tCommand.nCommand = 1;
		AiCommandMinions(ptGame, hUnit, &tCommand);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptCommand = &tCommand;
	}
	if (ptCommand && ptCommand->nCommand == 1)
	{
		if (bInReach)
		{
			AiPopCommand(ptGame, hUnit);
			AiUseSkill(ptGame, hUnit, SKILL_JAB, hTarget, 0, 0);
			return;
		}
		AiSetVelocity(hUnit, 2, 100, 0);
		if (AiWalkToTarget(ptGame, hUnit, hTarget, 0))
			return;
		AiPopCommand(ptGame, hUnit);
		return;
	}
	if (bInReach)
	{
		ptMonStats = ptParms->ptMonStats;
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
			{
				AiUseSkill(ptGame, hUnit, SKILL_JAB, hTarget, 0, 0);
				return;
			}
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
		return;
	}
	ptAi = ptParms->ptAi;
	if (!ptAi->adwParam[0])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 0, FALSE);
		ptAi->adwParam[0] = 1;
		return;
	}
	AiSetVelocity(hUnit, 2, 0, 4);
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
	if (SeedRand(ptSeed, 100) > 10)
		ptAi->adwParam[0] = 0;
}

void __fastcall AiThinkSandMaggotYoung(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_MARK);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[3]);
}

void __fastcall AiThinkSandMaggotEgg(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;

	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	AiFindOrAddCommand(ptGame, hUnit, 14, FALSE);
	if (ptAi->adwParam[0] != 1 && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
	{
		AiUseSkill(ptGame, hUnit, SKILL_MAGGOTEGG, hTarget, 0, 0);
		AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[0]);
		ptAi->adwParam[0] = 1;
		return;
	}
	if (ptAi->adwParam[0] == 1)
		SUnitDmgKill(ptGame, hUnit, SUnitGetTarget(ptGame, hUnit), TRUE);
	AiStand(ptGame, hUnit, ptMonStats->AIParam[0]);
}

void __fastcall AiThinkAndariel(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < 30)
		{
			AiUseSkill(ptGame, hUnit, SKILL_ANDRIALSPRAY, hTarget, 0, 0);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (SeedRand(ptSeed, 100) < 10)
	{
		AiStand(ptGame, hUnit, 5);
		return;
	}
	if (SeedRand(ptSeed, 100) < 30)
	{
		if (SeedRand(ptSeed, 100) < 50)
		{
			AiUseSkill(ptGame, hUnit, SKILL_ANDRIALSPRAY, hTarget, 0, 0);
			return;
		}
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_ANDYPOISONBOLT, hTarget, 0, 0);
		return;
	}
	AiSetVelocity(hUnit, 1, 0, 0);
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiThinkSummoner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	AIGENERAL *ptAi;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	BOOL bFirst;
	int nStat;
	int nX;
	int nY;

	nDist = ptParms->nDist;
	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	if (!ptAi->adwParam[0])
		A2Q5BossSeen(ptGame);
	ptAi->adwParam[0]++;
	ptMonStats = ptParms->ptMonStats;
	if (nDist < 5 && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[4])
		AiWalkAway(ptGame, hUnit, hTarget, 6, FALSE);
	bFirst = TRUE;
	if (hTarget)
	{
		nStat = StatsUnitGetValue(hTarget, 43);
		if (StatsUnitGetValue(hTarget, 39) < nStat)
			bFirst = FALSE;
	}
	nX = (int)UnitGetX(hTarget);
	nY = (int)UnitGetY(hTarget);
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0] || (bFirst && SeedRand(&hUnit->tSeed, 100) < 33))
	{
		gbAiThink91Toggle = !gbAiThink91Toggle;
		if (gbAiThink91Toggle && nDist < 4)
			AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_FROST_NOVA, hTarget, nX, nY);
		else
			AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_GLACIAL_SPIKE, hTarget, nX, nY);
		return;
	}
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1] || (!bFirst && SeedRand(&hUnit->tSeed, 100) < 33))
	{
		gbAiThink91Toggle = !gbAiThink91Toggle;
		if (gbAiThink91Toggle)
			AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_FIRE_BALL, hTarget, nX, nY);
		else
			AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_FIRE_WALL, hTarget, nX, nY);
		return;
	}
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[2])
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_WEAKEN, hTarget, nX, nY);
		return;
	}
	AiStepAside(ptGame, hUnit, 4);
}

void __fastcall AiThinkGloam(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget = ptParms->hTarget;
	BOOL bInReach = ptParms->fTargetInReach;
	MONSTATSTXT *ptMonStats = ptParms->ptMonStats;
	AIGENERAL *ptAi = ptParms->ptAi;
	D2SEED *ptSeed;
	int aaanGo6[7][4][2] = {
		{ { -10, -3 }, { 1, -5 }, { 6, 0 }, { 4, 10 } },
		{ { -9, -2 }, { -6, -11 }, { -2, -5 }, { 6, 1 } },
		{ { 0, 13 }, { -12, 0 }, { 7, 5 }, { -3, -11 } },
		{ { -15, -3 }, { -6, -3 }, { -4, -5 }, { -6, -13 } },
		{ { -12, -2 }, { -6, 2 }, { -5, 5 }, { 1, 11 } },
		{ { -13, -6 }, { -8, -11 }, { -7, 0 }, { 1, 8 } },
		{ { -5, -8 }, { -8, 1 }, { 1, -6 }, { 6, 9 } },
	};
	int aaanCast6[7][4][2] = {
		{ { 1, -5 }, { 6, 0 }, { 4, 10 }, { -10, -3 } },
		{ { 1, 8 }, { -9, -2 }, { -5, 4 }, { 1, 8 } },
		{ { -12, 0 }, { 7, 5 }, { -3, -11 }, { 11, -2 } },
		{ { 7, 9 }, { -15, -3 }, { -6, -13 }, { 9, 7 } },
		{ { -5, -7 }, { -5, -7 }, { 9, 0 }, { -12, -2 } },
		{ { -8, -11 }, { -2, -6 }, { -2, -6 }, { -13, -6 } },
		{ { -8, 1 }, { 1, -6 }, { 6, 9 }, { 0, 0 } },
	};
	int aanGo5[5][2] = {
		{ -5, -5 }, { 3, -5 }, { 6, 3 }, { 3, 6 }, { -5, 3 },
	};
	int aanCast5[5][2] = {
		{ 6, 3 }, { 3, 6 }, { -5, 3 }, { -5, -5 }, { 3, -5 },
	};
	ptSeed = &hUnit->tSeed;

	if (hTarget && ptGame->nFrame > (int)ptAi->adwParam[2] && hTarget->eType == UNIT_PLAYER && (DWORD)AiThinkDistance(hUnit, hTarget) < 32 && SeedRand(ptSeed, 1000) <= (DWORD)ptGame->bDifficultyLevel + 2 && (int)ptAi->adwParam[0] < 4)
		ptAi->adwParam[0] = 4;
	if (ptAi->adwParam[0] == 4)
	{
		GAMEROOM *hRoom;
		int j;
		int i;
		UNITFINDDATA tFind;
		UNITFINDARGS tArgs;
		int nX;
		int nY;

		hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
		nX = (int)UnitGetX(hUnit);
		nY = (int)UnitGetY(hUnit);
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.nY = nY;
		tArgs.nX = nX;
		tArgs.dwFlags = 1411;
		tArgs.nDistance = 32;
		UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, 32, (DWORD)AiThinkTestRingUnit, &tArgs);
		UnitFindsFindUnits(&tFind);
		if (tFind.nNumUnits == 4)
		{
			for (i = 0; i < 4; i++)
			{
				AiSetParam(tFind.phUnitsArray[i], 1, 6);
				AiSetParam(tFind.phUnitsArray[i], 2, 0);
				AiSetParam(tFind.phUnitsArray[i], 3, (DWORD)(i + 1));
				AiStand(ptGame, tFind.phUnitsArray[i], 337 - ptGame->nFrame % 337);
			}
		}
		else if (tFind.nNumUnits == 5)
		{
			for (j = 0; j < 5; j++)
			{
				AiSetParam(tFind.phUnitsArray[j], 1, 5);
				AiSetParam(tFind.phUnitsArray[j], 2, 0);
				AiSetParam(tFind.phUnitsArray[j], 3, (DWORD)(j + 1));
				AiStand(ptGame, tFind.phUnitsArray[j], 337 - ptGame->nFrame % 337);
			}
		}
		else
		{
			ptAi->adwParam[0] = 2;
			AiStand(ptGame, hUnit, 8);
			UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
			return;
		}
		AiStand(ptGame, hUnit, 337 - ptGame->nFrame % 337);
		UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
		return;
	}
	if ((int)ptAi->adwParam[0] >= 6)
	{
		int nX;
		int nY;

		if ((int)ptAi->adwParam[2] > 4)
		{
			ptAi->adwParam[0] = 2;
			AiStand(ptGame, hUnit, 8);
			return;
		}
		nX = (int)UnitGetX(hTarget)
			+ aaanGo6[ptAi->adwParam[0] - 6][ptAi->adwParam[2] - 1][0];
		nY = (int)UnitGetY(hTarget)
			+ aaanGo6[ptAi->adwParam[0] - 6][ptAi->adwParam[2] - 1][1];
		if ((DWORD)AiThinkPointDistance(hUnit, nX, nY) > 3)
		{
			if (SeedRand(ptSeed, 100) < 34)
			{
				AiStepAside(ptGame, hUnit, 4);
				return;
			}
			AiSetModeToPointPathZero(ptGame, hUnit, nX, nY, 2);
			return;
		}
		if (ptGame->nFrame % 67)
		{
			AiStand(ptGame, hUnit, 67 - ptGame->nFrame % 67);
			return;
		}
		if ((int)ptAi->adwParam[1] < 3)
		{
			if (!aaanCast6[ptAi->adwParam[0] - 6][ptAi->adwParam[2] - 1][0] && !aaanCast6[ptAi->adwParam[0] - 6][ptAi->adwParam[2] - 1][1])
			{
				ptAi->adwParam[1]++;
				AiStand(ptGame, hUnit, 67 - ptGame->nFrame % 67);
				return;
			}
			nX = (int)UnitGetX(hTarget)
				+ aaanCast6[ptAi->adwParam[0] - 6][ptAi->adwParam[2] - 1][0];
			nY = (int)UnitGetY(hTarget)
				+ aaanCast6[ptAi->adwParam[0] - 6][ptAi->adwParam[2] - 1][1];
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_CAST, nX, nY);
			ptAi->adwParam[1]++;
			return;
		}
		ptAi->adwParam[1] = 0;
		ptAi->adwParam[0]++;
		if ((int)ptAi->adwParam[0] - 6 > 6)
		{
			ptAi->adwParam[0] = 2;
			ptAi->adwParam[2] = ptGame->nFrame + 1800;
		}
		AiStand(ptGame, hUnit, 337 - ptGame->nFrame % 337);
		if (hTarget && hTarget->eType == UNIT_PLAYER && hUnit && hUnit->eType == UNIT_MONSTER && !SUnitIsDead(hUnit) && !SUnitIsDead(hTarget))
		{
			int nEnd;
			DWORD dwStatList;

			nEnd = ptGame->nFrame + 1728000;
			dwStatList = (DWORD)(STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hTarget->eType, hTarget->dwId);
			if (dwStatList)
			{
				StatsListSetValueB((STATLIST *)dwStatList, 80, (ptGame->bDifficultyLevel + 1) * 50);
				StatsSetListEndFrame((STATLIST *)dwStatList, nEnd);
				EventAdd(ptGame, hTarget, 12, nEnd);
				StatsUnitLinkList(hTarget, (STATLIST *)dwStatList);
			}
		}
		return;
	}
	if (ptAi->adwParam[0] == 5)
	{
		int nX;
		int nY;

		if ((int)ptAi->adwParam[2] > 5)
		{
			ptAi->adwParam[0] = 2;
			AiStand(ptGame, hUnit, 8);
			return;
		}
		nX = (int)UnitGetX(hTarget) + aanGo5[ptAi->adwParam[2] - 1][0];
		nY = (int)UnitGetY(hTarget) + aanGo5[ptAi->adwParam[2] - 1][1];
		if ((DWORD)AiThinkPointDistance(hUnit, nX, nY) > 3)
		{
			if (SeedRand(ptSeed, 100) < 34)
			{
				AiStepAside(ptGame, hUnit, 4);
				return;
			}
			AiSetModeToPointPathZero(ptGame, hUnit, nX, nY, 2);
			return;
		}
		if (ptGame->nFrame % 67)
		{
			AiStand(ptGame, hUnit, 67 - ptGame->nFrame % 67);
			return;
		}
		if ((int)ptAi->adwParam[1] < 3)
		{
			if (!aanCast5[ptAi->adwParam[2] - 1][0] && !aanCast5[ptAi->adwParam[2] - 1][1])
			{
				ptAi->adwParam[1]++;
				AiStand(ptGame, hUnit, 337 - ptGame->nFrame % 337);
			}
			else
			{
				nX = (int)UnitGetX(hTarget) + aanCast5[ptAi->adwParam[2] - 1][0];
				nY = (int)UnitGetY(hTarget) + aanCast5[ptAi->adwParam[2] - 1][1];
				AiSetModeAtPoint(ptGame, hUnit, MONMODE_CAST, nX, nY);
				ptAi->adwParam[1]++;
			}
			return;
		}
		ptAi->adwParam[0] = 2;
		ptAi->adwParam[2] = ptGame->nFrame + 1800;
		AiStand(ptGame, hUnit, 337 - ptGame->nFrame % 337);
		return;
	}
	if (ptAi->adwParam[0] == 1)
	{
		if ((int)ptAi->adwParam[1] <= 0)
		{
			if (bInReach)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, NULL);
				ptAi->adwParam[0] = 3;
				return;
			}
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, NULL);
				ptAi->adwParam[0] = 2;
				return;
			}
		}
		ptAi->adwParam[1]--;
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
		{
			ptAi->adwParam[0] = 1;
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		ptAi->adwParam[0] = 1;
		AiStepAside(ptGame, hUnit, 6);
		return;
	}
	if ((!bInReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0]) || ptAi->adwParam[0] == 2)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_CAST, hTarget);
		ptAi->adwParam[0] = 0;
		return;
	}
	if ((bInReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1]) || ptAi->adwParam[0] == 3)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		ptAi->adwParam[0] = 0;
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		ptAi->adwParam[0] = 1;
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		ptAi->adwParam[1] = 3;
		return;
	}
	ptAi->adwParam[0] = 1;
	AiStepAside(ptGame, hUnit, 4);
	ptAi->adwParam[1] = 3;
}

BOOL __fastcall AiThinkTestRingUnit(UNIT *hUnit, DWORD dwArgs)
{
	if (hUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (MonsterUnitTestFieldC(hUnit))
		return FALSE;
	return MonsterUnitGetTypeLocalIndex(hUnit) == 118;
}

void __fastcall AiThinkFoulCrow(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	BOOL bInReach;
	int nDist;
	D2SEED *ptSeed;

	ptAi = ptParms->ptAi;
	bInReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	if (ptAi->adwParam[0] == 1 && bInReach)
	{
		ptAi->adwParam[0] = 0;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	ptAi->adwParam[0] = 0;
	if (bInReach)
	{
		AiSetVelocity(hUnit, 0, 50, 0);
		if (!AiWalkAway(ptGame, hUnit, hTarget, 4, TRUE))
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (SeedRand(ptSeed, 100) < 70)
	{
		if (nDist > 3)
		{
			if (SeedRand(ptSeed, 100) > 10)
			{
				AiSetVelocity(hUnit, 0, -50, 0);
				AiStepAside(ptGame, hUnit, 4);
				return;
			}
			AiSetVelocity(hUnit, 0, 0, 0);
			AiStepAside(ptGame, hUnit, 3);
			return;
		}
	}
	else
	{
		AiSetVelocity(hUnit, 0, 100, nDist);
		ptAi->adwParam[0] = 1;
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	AiSetVelocity(hUnit, 0, 50, 0);
	if (!AiWalkAway(ptGame, hUnit, hTarget, 4, TRUE))
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
}

void __fastcall AiThinkAfflicted(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bInReach;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	int nDist;

	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	if (!bInReach && MonsterTestPrevModeGetHit(hUnit))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	if ((DWORD)MonsterGetLifePercent(hUnit) < ptMonStats->AIParam[0])
	{ DWORD dwNearDir;
		if (nDist < 3)
		{
			AiSetVelocity(hUnit, 0, 50, 0);
			if (!AiWalkAway(ptGame, hUnit, hTarget, 5, TRUE))
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (nDist > 15)
		{
			AiWalkToTargetStep(ptGame, hUnit, hTarget, 6);
			return;
		}
		if (AiFindTargetInSight(ptGame, hUnit, &nDist, &dwNearDir) && SeedRand(&hUnit->tSeed, 100) < 60)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (SeedRand(&hUnit->tSeed, 100) < 60)
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	if (bInReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
}

void __fastcall AiThinkDarkRanger(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	DWORD dwNearDir;
	UNIT *hNear;
	MONSTERSCALE tScale;
	DWORD dwChance;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwNearDir);
	if (!hNear)
	{
		if (SeedRand(&hUnit->tSeed, 100) < 50)
		{
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
		return;
	}
	if (!bInReach && MonsterTestPrevModeGetHit(hUnit))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		return;
	}
	MonsterGetScale(&tScale, ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), hUnit);
	dwChance = (DWORD)(ptMonStats->AIParam[3] + tScale.nDifficulty * 10);
	if (nDist < 6 && SeedRand(&hUnit->tSeed, 100) < dwChance)
	{
		AiSetVelocity(hUnit, 0, 100, 0);
		if (AiRunAway(ptGame, hUnit, hNear, 12, TRUE))
			return;
	}
	if (nDist > 10 && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetVelocity(hUnit, 0, 10, 0);
		AiWalkToTargetStep(ptGame, hUnit, hNear, 9);
		return;
	}
	if (nDist > 20 - tScale.nDifficulty * 3)
	{
		AiSetVelocity(hUnit, 0, 100, 0);
		AiRunToTargetStep(ptGame, hUnit, hNear, 9);
		return;
	}
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkDarkHunter(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	int nDist;
	MONSTERSCALE tScale;
	MONSTATSTXT *ptMonStats;
	DWORD dwChance;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	MonsterGetScale(&tScale, ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), hUnit);
	if (nDist > 20 - tScale.nDifficulty * 3)
	{
		AiSetVelocity(hUnit, 13, 100, 0);
		AiRunToTargetStep(ptGame, hUnit, hTarget, 3);
		return;
	}
	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	if (bInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		dwChance = (DWORD)(tScale.nDifficulty * 15);
		if (SeedRand(ptSeed, 100) < dwChance)
		{
			AiSetVelocity(hUnit, 13, 100, 0);
			AiRunToTargetStep(ptGame, hUnit, hTarget, 3);
			return;
		}
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkGuardPlace(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	GAMEROOM *hRoom;
	MONSTATSTXT *ptMonStats;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	int nLogic;
	D2SEED *ptSeed;
	AIGENERAL *ptAi;
	PRESETFILELIST *ptPath;
	PRESETPATHNODE *ptNode;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (!ptCommand)
	{
		tCommand.nCommand = 10;
		tCommand.dwArg1 = UnitGetX(hUnit);
		tCommand.dwArg2 = UnitGetY(hUnit);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptCommand = AiFindCommand(hUnit, 10, FALSE);
	}
	if (!ptCommand->dwArg1 || !ptCommand->dwArg2)
	{
		ptCommand->dwArg1 = UnitGetX(hUnit);
		ptCommand->dwArg2 = UnitGetY(hUnit);
	}
	nLogic = DungeonGetLogicValue(hRoom, ptCommand->dwArg1, ptCommand->dwArg2);
	if (nLogic != DungeonGetLogicValue(hRoom, UnitGetX(hUnit), UnitGetY(hUnit)))
	{
		MonsterModeSetOverride(MONDATA(hUnit)->ptModeData, 1, 0, 0);
		if (AiRunToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2))
			return;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
	}
	if (nLogic != DungeonGetLogicValue(hRoom, UnitGetX(hTarget), UnitGetY(hTarget)))
	{
		if (UnitGetX(hUnit) == ptCommand->dwArg1 && UnitGetY(hUnit) == ptCommand->dwArg2)
		{
			if (nDist < 25)
			{
				ptAi = ptParms->ptAi;
				ptPath = (PRESETFILELIST *)ptAi->pCell;
				if (ptPath && (int)ptAi->adwParam[0] < ptPath->nNodes)
				{
					ptNode = &ptPath->pArray[ptAi->adwParam[0]];
					AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_VAMPIREFIREWALL, NULL, ptNode->nX, ptNode->nY);
					ptAi->adwParam[0]++;
					ptAi->adwParam[1] = (DWORD)ptGame->nFrame;
					return;
				}
				if (ABS(ptGame->nFrame - (int)ptAi->adwParam[1]) > 700)
					ptAi->adwParam[0] = 0;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
		MonsterModeSetOverride(MONDATA(hUnit)->ptModeData, 1, 0, 0);
		if (AiRunToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2))
			return;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
	}
	if ((DWORD)AiThinkPointDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) > 40)
	{
		MonsterModeSetOverride(MONDATA(hUnit)->ptModeData, 1, 0, 0);
		if (AiRunToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2))
			return;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
	}
	ptAi = ptParms->ptAi;
	ptPath = (PRESETFILELIST *)ptAi->pCell;
	if (ptPath && (int)ptAi->adwParam[0] < ptPath->nNodes)
	{
		ptNode = &ptPath->pArray[ptAi->adwParam[0]];
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_VAMPIREFIREWALL, NULL, ptNode->nX, ptNode->nY);
		ptAi->adwParam[0]++;
		ptAi->adwParam[1] = (DWORD)ptGame->nFrame;
		return;
	}
	if (ABS(ptGame->nFrame - (int)ptAi->adwParam[1]) > 700)
		ptAi->adwParam[0] = 0;
	if (bInReach)
	{
		if (SeedRand(ptSeed, 100) < (DWORD)(ptMonStats->AIParam[1] + 10))
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetVelocity(hUnit, 0, 100, 0);
		AiRunToTarget(ptGame, hUnit, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkDarkSpearwoman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	MONSTATSTXT *ptMonStats;
	MONSTERSCALE tScale;
	DWORD dwChance;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	if (nDist > 15)
	{
		PathSetStopDistance(hUnit->ptPath, ptMonStats->bMeleeRng);
		AiSetVelocity(hUnit, 13, 100, 0);
		AiRunToTargetStep(ptGame, hUnit, hTarget, ptMonStats->bMeleeRng);
		return;
	}
	ptSeed = &hUnit->tSeed;
	if (bInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		MonsterGetScale(&tScale, ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), hUnit);
		dwChance = (DWORD)(tScale.nDifficulty * 15);
		PathSetStopDistance(hUnit->ptPath, ptMonStats->bMeleeRng);
		if (SeedRand(ptSeed, 100) < dwChance)
		{
			AiSetVelocity(hUnit, 13, 100, 0);
			AiRunToTargetStep(ptGame, hUnit, hTarget, ptMonStats->bMeleeRng);
			return;
		}
		AiWalkToTargetStep(ptGame, hUnit, hTarget, 3);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkFallen(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	DWORD dwMode;
	int nX;
	int nY;
	GAMEROOM *hRoom;
	GAMEROOM **phNear;
	int nNear;
	DWORD i;
	DWORD *pdwRing;
	UNIT *hFound;
	int nDX;
	int nDY;
	int nBodyDist;
	int nDist;
	BOOL bInReach;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	D2SEED *ptSeed;

	ptAi = ptParms->ptAi;
	dwMode = hUnit->dwMode;
	ptSeed = &hUnit->tSeed;
	if (!dwMode || dwMode == MONMODE_DEAD)
		return;
	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 6679
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &phNear, (DWORD *)&nNear);
	while (nNear)
	{
		pdwRing = (*phNear)->adwRing;
		for (i = 0; i < 4; pdwRing++, i++)
		{
			hFound = SUnitFind(ptGame, UNIT_MONSTER, *pdwRing);
			if (!hFound || hFound->dwMode)
				continue;
			nDX = (int)UnitGetX(hFound) - nX;
			nDY = (int)UnitGetY(hFound) - nY;
			nDX = ABS(nDX);
			nDY = ABS(nDY);
			if (nDX > nDY)
				nBodyDist = (nDY + nDX * 2) >> 1;
			else
				nBodyDist = (nDX + nDY * 2) >> 1;
			if ((DWORD)nBodyDist < 20)
			{
				ptAi->adwParam[0] = 1;
				AiPopCommand(ptGame, hUnit);
				AiSetVelocity(hUnit, 0, 50, 0);
				if (AiWalkAway(ptGame, hUnit, ptParms->hTarget, 12, TRUE))
				{
					if (!SeedRand(ptSeed, 20))
						SUnitSetEvent(hUnit, 16, NULL);
					return;
				}
				nNear = 1;
				break;
			}
		}
		phNear++;
		nNear--;
	}
	if (dwMode != 1)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptCommand = AiGetCommand(hUnit);
	if (!ptCommand)
	{
		if (!bInReach && MonsterTestPrevModeGetHit(hUnit))
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		if (nDist < 15 && AiGetOwner(hUnit) == hUnit && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			tCommand.nCommand = 1;
			AiCommandMinions(ptGame, hUnit, &tCommand);
			AiPushCommand(ptGame, hUnit, &tCommand);
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, hTarget);
			return;
		}
		if (bInReach)
		{
			if (!ptAi->adwParam[0] && SeedRand(ptSeed, 100) >= ptMonStats->AIParam[3])
			{
				if (SeedRand(ptSeed, 100) < 30)
				{
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, hTarget);
					return;
				}
				AiStand(ptGame, hUnit, 10);
				return;
			}
			ptAi->adwParam[0] = 0;
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (nDist > ptMonStats->AIParam[2])
		{
			if (SeedRand(ptSeed, 100) < 30)
			{
				AiStepAside(ptGame, hUnit, 3);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (ptCommand->nCommand == 1)
	{
		if (bInReach)
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
			{
				if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				else
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
				return;
			}
			AiStand(ptGame, hUnit, 5);
			return;
		}
		if (!AiWalkToTarget(ptGame, hUnit, hTarget, 0))
			AiPopCommand(ptGame, hUnit);
		return;
	}
	AiPopCommand(ptGame, hUnit);
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkHollowOne(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATSTXT *ptMonStats;
	AIFINDRECORD tFind;
	UNIT *hNear;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->fTargetInReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (nDist < 5 && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	tFind.tRaise.hDead = NULL;
	tFind.tRaise.nDead = 0;
	tFind.tRaise.hHurt = NULL;
	tFind.tRaise.nHurt = 0;
	tFind.tRaise.nFound = 0;
	AiFind(ptGame, hUnit, &tFind, AiThinkFindUndeadFellow, 1);
	{
		UNIT *hRaise;
		int nChance;

		hRaise = tFind.tRaise.hHurt;
		if (tFind.tRaise.nHurt)
		{
			nChance = ptMonStats->AIParam[2];
			if (SeedRand(ptSeed, 100) < nChance)
			{
				UnitSetTarget(hUnit, hRaise);
				AiUseSkill(ptGame, hUnit, SKILL_BESTOW, hRaise, 0, 0);
				return;
			}
		}
		hRaise = tFind.tRaise.hDead;
		if (tFind.tRaise.nDead)
		{
			nChance = ptMonStats->AIParam[1];
			if (SeedRand(ptSeed, 100) < nChance && MonsterCanUseSkill(ptGame, hUnit, 181, hRaise, 0, 0))
			{
				UnitSetTarget(hUnit, hRaise);
				AiUseSkill(ptGame, hUnit, SKILL_RESURRECT, hRaise, 0, 0);
				return;
			}
		}
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
	{
		DWORD dwNearDir;
		hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwNearDir);
		if (hNear)
		{
			AiUseSkill(ptGame, hUnit, SKILL_UNHOLYBOLT, hNear, 0, 0);
			return;
		}
	}
	if (!tFind.tRaise.nFound)
	{
		AiSetVelocity(hUnit, 0, 50, 0);
		AiWalkToTargetStep(ptGame, hUnit, hTarget, 3);
		return;
	}
	AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
}

UNIT * __fastcall AiThinkFindUndeadFellow(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	MONSTATSTXT *ptMonStats;
	DWORD dwRange;
	DWORD dwMode;
	int nLife;

	if (hCandidate->eType != UNIT_MONSTER || hUnit == hCandidate)
		return NULL;
	if (!StatsUnitsTestSameAlignment(hUnit, hCandidate))
		return NULL;
	if (!StatsUnitGetAlignment(hCandidate))
		return NULL;
	ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hCandidate->dwClassId);
	if (hUnit->dwClassId == 229)
	{
		A2Q1MonsterThink(ptGame, hUnit);
		dwRange = 35;
		if (!ptMonStats->bLUndead && !ptMonStats->bHUndead)
			return NULL;
	}
	else
	{
		dwRange = 25;
		if (!ptMonStats->bLUndead)
			return NULL;
	}
	if (MonsterUniqueIsCounted(MONDATA(hCandidate)->ptUnique))
		return NULL;
	if ((DWORD)AiThinkDistance(hUnit, hCandidate) > dwRange)
		return NULL;
	if (!(hCandidate->dwFlags0 & 2))
		return NULL;
	if (StatsUnitTestStateGroupC(hCandidate))
		return NULL;
	ptFind->tRaise.nFound++;
	dwMode = hCandidate->dwMode;
	if (dwMode == MONMODE_DEAD)
	{
		ptFind->tRaise.hDead = hCandidate;
		ptFind->tRaise.nDead++;
		return NULL;
	}
	nLife = StatsUnitGetValue(hCandidate, 6);
	if (StatsUnitCalcMaxHp(hCandidate) != nLife && dwMode)
	{
		ptFind->tRaise.hHurt = hCandidate;
		ptFind->tRaise.nHurt++;
	}
	return NULL;
}

void __fastcall AiThinkSandRaider(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	int nDist;
	BOOL bInReach;
	AIFINDRECORD tFind;
	DWORD dwChance;

	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	if (!ptAi->adwParam[0])
	{
		StatsUnitSetActiveStateBit(hUnit, 90, 0);
		StatsUnitSetActiveStateBit(hUnit, 91, 0);
		ptAi->adwParam[1] = 0;
	}
	ptAi->adwParam[0]++;
	if ((int)ptAi->adwParam[0] == ptMonStats->AIParam[4])
	{
		if (hUnit->dwClassId != 30 && hUnit->dwClassId != 32)
			UnitAddAnimOverlay(hUnit, 46, 0);
		else
			UnitAddAnimOverlay(hUnit, 150, 0);
	}
	else if ((int)ptAi->adwParam[0] > ptMonStats->AIParam[4])
	{
		if (hUnit->dwClassId != 30 && hUnit->dwClassId != 32)
			StatsUnitSetActiveStateBit(hUnit, 91, 1);
		else
			StatsUnitSetActiveStateBit(hUnit, 90, 1);
		ptAi->adwParam[1] = 1;
	}
	if ((int)ptAi->adwParam[2] < 10 && (DWORD)MonsterGetLifePercent(hUnit) < ptMonStats->AIParam[0])
	{
		tFind.tUnit.hUnit = NULL;
		tFind.tUnit.nDist = 2147483647;
		AiFind(ptGame, hUnit, &tFind, AiThinkFindNearFellow, 1);
		if (tFind.tUnit.hUnit)
		{
			AiWalkToTarget(ptGame, hUnit, tFind.tUnit.hUnit, 0);
			return;
		}
		ptAi->adwParam[2]++;
	}
	dwChance = ptMonStats->AIParam[1] - ptAi->adwParam[1] * 35;
	if (SeedRand(&hUnit->tSeed, 100) < dwChance && nDist > 3)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 0, FALSE);
		return;
	}
	if (bInReach)
	{
		if (ptAi->adwParam[1] == 1)
		{
			AiUseSkill(ptGame, hUnit, SKILL_MONSTER_START, hTarget, 0, 0);
			ptAi->adwParam[0] = 0;
			ptAi->adwParam[1] = 0;
			return;
		}
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[2])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	if ((int)ptAi->adwParam[0] > ptMonStats->AIParam[4] + 6)
	{
		ptAi->adwParam[0] = 0;
		ptAi->adwParam[1] = 0; }
	AiStand(ptGame, hUnit, ptMonStats->AIParam[3]);
}

UNIT * __fastcall AiThinkFindNearFellow(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDist;

	if (hCandidate->eType == UNIT_MONSTER && hCandidate->dwMode && hCandidate->dwMode != MONMODE_DEAD)
	{
		nDist = AiThinkDistance(hUnit, hCandidate);
		if (nDist >= 3 && nDist < ptFind->tUnit.nDist)
		{
			ptFind->tUnit.hUnit = hCandidate;
			ptFind->tUnit.nDist = nDist;
		}
	}
	return NULL;
}

void __fastcall AiThinkQuillRat(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	UNIT *hTarget;
	BOOL bInReach;
	AICOMMAND *ptCommand;
	MONSTATSTXT *ptMonStats;
	BYTE bRange;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand)
	{
		if (SUnitFind(ptGame, ptCommand->dwArg1, ptCommand->dwArg2))
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			AiPopCommand(ptGame, hUnit);
			return;
		}
		AiPopCommand(ptGame, hUnit);
	}
	if (bInReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (MonsterTestPrevModeGetHit(hUnit))
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	ptMonStats = ptParms->ptMonStats;
	if (nDist < ptMonStats->AIParam[0])
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (AiWalkAway(ptGame, hUnit, hTarget, ptMonStats->AIParam[3], TRUE))
			return;
		if (nDist < 4)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
	}
	bRange = 3;
	if (ptMonStats->AIParam[3] >= 3)
		bRange = ptMonStats->AIParam[3];
	AiStepAside(ptGame, hUnit, bRange);
}

void __fastcall AiThinkQuillBear(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	BOOL bInReach;

	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	if (MonsterTestPrevModeGetHit(hUnit))
	{ AICOMMAND tCommand;
		tCommand.dwArg1 = hTarget->eType;
		tCommand.nCommand = 1;
		tCommand.dwArg2 = hTarget->dwId;
		AiCommandMinions(ptGame, hUnit, &tCommand);
		if (bInReach)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	if (bInReach)
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
		return;
	}
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkZombie(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bInReach;
	int nDist;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	MONSTERSCALE tScale;
	int nNear;
	DWORD dwChance;
	BOOL bRun;
	D2SEED *ptSeed;

	bInReach = ptParms->fTargetInReach;
	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	MonsterGetScale(&tScale, ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), hUnit);
	if (bInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	nNear = ptMonStats->AIParam[0] + tScale.nDifficulty * 5;
	bRun = FALSE;
	dwChance = (DWORD)(ptMonStats->AIParam[1] + tScale.nDifficulty * 10);
	if (MonsterTestPrevModeGetHit(hUnit))
		bRun = TRUE;
	if (nDist < nNear && SeedRand(ptSeed, 100) < dwChance)
		bRun = TRUE;
	if (DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hUnit)) == 17)
		bRun = TRUE;
	if ((BOOL)(hUnit->dwClassId == 8 || bRun))
	{
		AiSetVelocity(hUnit, 0, 100, 0);
		AiRunToTarget(ptGame, hUnit, hTarget);
		return;
	}
	AiStepAside(ptGame, hUnit, 3);
}

UNIT * __fastcall AiThinkFindDeadFallen(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);

void __fastcall AiThinkFallenShaman(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bInReach;
	int nDist;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	AIFINDRECORD tFind;
	AICOMMAND tCommand;
	UNIT *hNear;
	DWORD dwNearDir;
	D2SEED *ptSeed;
	struct MONSTERUNIQUE *ptUnique;

	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	if (bInReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	tFind.tDead.hUnit = NULL;
	tFind.tDead.nCount = 0;
	tFind.tDead.nMax = 24;
	ptUnique = MONDATA(hUnit)->ptUnique;
	if (MonsterUniqueIsCounted(ptUnique) && !MonsterUniqueIsChampion(ptUnique))
		AiFind(ptGame, hUnit, &tFind, AiThinkFindDeadFallen, 1);
	else
		AiFind(ptGame, hUnit, &tFind, NULL, 9);
	hNear = tFind.tDead.hUnit;
	if (hNear && tFind.tDead.nCount && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		tCommand.nCommand = 1;
		AiCommandMinions(ptGame, hUnit, &tCommand);
		if (MonsterCanUseSkill(ptGame, hUnit, 181, hNear, 0, 0))
		{
			AiUseSkill(ptGame, hUnit, SKILL_RESURRECT, hNear, 0, 0);
			return;
		}
		if (nDist < 15)
		{
			AiUseSkill(ptGame, hUnit, SKILL_SHAMANFIRE, hTarget, 0, 0);
			return;
		}
	}
	hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwNearDir);
	if (hNear && nDist < 15 && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
	{
		tCommand.nCommand = 1;
		AiCommandMinions(ptGame, hUnit, &tCommand);
		AiUseSkill(ptGame, hUnit, SKILL_SHAMANFIRE, hNear, 0, 0);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

UNIT * __fastcall AiThinkFindDeadFallen(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	struct MONSTERUNIQUE *ptUnique;
	int nType;
	int nDist;

	if (hUnit->eType == UNIT_MONSTER && ((nType = (int)MonsterUnitGetTypeLocalIndex(hCandidate)) == 19 || nType == 58) && StatsUnitGetAlignment(hCandidate) == 2 && hCandidate->dwMode == MONMODE_DEAD && (hCandidate->dwFlags0 & 2))
	{
		nDist = AiThinkDistance(hUnit, hCandidate);
		if (nDist <= ptFind->tDead.nMax && !StatsUnitTestStateGroupC(hCandidate))
		{
			ptUnique = MONDATA(hCandidate)->ptUnique;
			if (ptUnique && !MonsterUniqueIsCounted(ptUnique) && !MonsterUniqueIsChampion(ptUnique))
			{
				ptFind->tDead.hUnit = hCandidate;
				ptFind->tDead.nCount++;
				ptFind->tDead.nDist = nDist;
			}
		}
	}
	return NULL;
}

static BYTE gabAiThinkQuarter[64] = {
	0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2,
	2, 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0,
};
static BYTE gabAiThinkQuarterDir[4] = {
	31, 49, 0, 17,
};

void __fastcall AiThinkGargoyleTrap(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATSTXT *ptMonStats;
	AIGENERAL *ptAi;
	int nTargetX;
	int nTargetY;
	int nX;
	int nY;
	int nDX, nDY;
	BYTE bDir;
	D2SEED *ptSeed;
	int nAbsX;
	int nPX, nPY;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptAi->adwParam[0])
	{
		ptAi->adwParam[0] = 0;
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
		return;
	}
	UnitSetTarget(hUnit, hTarget);
	nTargetX = (int)UnitGetX(hTarget);
	nTargetY = (int)UnitGetY(hTarget);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	nDX = nTargetX;
	nTargetX -= nX;
	nDY = nTargetY;
	nAbsX = ABS(nTargetX);
	nTargetY -= nY;
	if (nAbsX < ABS(nTargetY))
	{
		nPX = nX;
		nPY = nDY;
	}
	else
	{
		nPX = nDX;
		nPY = nY;
	}
	ptSeed = &hUnit->tSeed;
	bDir = (BYTE)UnitSetPositionExtra(hUnit, nPX, nPY);
	PathSetFacingImmediate(hUnit->ptPath, gabAiThinkQuarterDir[gabAiThinkQuarter[bDir]]);
	if ((ABS(nTargetX) < 6 || (nTargetY < 0 && (nTargetY = -nTargetY), nTargetY < 6)) && nDist < ptMonStats->AIParam[0] && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
	{
		AiUseSkill(ptGame, hUnit, SKILL_GARGOYLETRAP, hTarget, 0, 0);
		ptAi->adwParam[0] = 1;
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkFireTower(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	int nTargetX;
	int nTargetY;
	int nX;
	int nY;
	BYTE bDir;
	BYTE bTurn;
	BYTE bNew;
	int nDiff;
	int nAheadX;
	int nAheadY;

	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptAi->adwParam[0])
	{
		ptAi->adwParam[0] = 0;
		AiStand(ptGame, hUnit, ptMonStats->AIParam[4]);
		return;
	}
	if (!ptAi->adwParam[1])
	{
		ptAi->adwParam[1] = 1;
		AiUseSkillInMode(ptGame, hUnit, 14, SKILL_DESERTTURRET, NULL, 0, 0);
		ptAi->adwParam[2] = 0;
		AiStand(ptGame, hUnit, ptMonStats->AIParam[4]);
		return;
	}
	nTargetX = (int)UnitGetX(hTarget);
	nTargetY = (int)UnitGetY(hTarget);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	bDir = (BYTE)UnitSetPositionExtra(hUnit, nTargetX, nTargetY);
	bDir = MonsterRegionLookupTableB(bDir);
	bNew = (BYTE)ptAi->adwParam[2];
	bTurn = bNew;
	if (bDir != bNew)
	{
		nDiff = AiMoveAbs((int)bDir - (int)bNew);
		if (nDiff < 4)
		{
			if (bTurn < bDir)
				bTurn++;
			else
				bTurn--;
		}
		else if (bTurn == 7)
			goto lWrap;
		else if (bTurn == 0)
		{
			bNew = 7;
			goto lStore;
		}
		else if (bTurn < 4)
			bTurn--;
		else
			bTurn++;
		bNew = bTurn;
		if (bTurn == 8)
		{
lWrap:
			bNew = 0;
		}
		else if (bTurn == 255)
			bNew = 7;
		else if (bTurn > 7)
			bNew = 0;
lStore:
		ptAi->adwParam[2] = bNew;
	}
	{
		signed char acStepX[8] = { 1, 1, 0, -1, -1, -1, 0, 1 };
		signed char acStepY[8] = { 0, 1, 1, 1, 0, -1, -1, -1 };

		nAheadX = nX + (acStepX[bNew] << 4);
		nAheadY = nY + (acStepY[bNew] << 4);
	}
	UnitSetTarget(hUnit, hTarget);
	if (MonsterCanUseSkill(ptGame, hUnit, 203, hTarget, nAheadX, nAheadY))
	{
		nTargetY = (int)UnitGetY(hTarget);
		if (MonsterCanUseSkill(ptGame, hUnit, 203, hTarget, (int)UnitGetX(hTarget), nTargetY))
			AiUseSkillInMode(ptGame, hUnit, 14, SKILL_DESERTTURRET, NULL, nAheadX, nAheadY);
	}
	AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[4]);
}

void __fastcall AiThinkLightningSpire(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;

	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (!ptAi->adwParam[0])
	{
		if (!ptAi->adwParam[1])
		{
			AiUseSkillInMode(ptGame, hUnit, 14, SKILL_ARCANETOWER, hTarget, 0, 0);
			AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[4]);
			ptAi->adwParam[0] = 1;
			ptAi->adwParam[1] = 1;
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		ptAi->adwParam[0] = 1;
		ptAi->adwParam[1] = 0;
		return;
	}
	ptAi->adwParam[0] = 0;
	AiStand(ptGame, hUnit, 150);
}

void __fastcall AiThinkAttackThenDie(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;
	BOOL bInReach; D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed; hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (ptAi->adwParam[0] == 2)
	{
		if (hTarget)
			SUnitDmgKill(ptGame, hUnit, hTarget, TRUE);
		else
			SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	if (nDist < 16 && !ptAi->adwParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
		ptAi->adwParam[0] = 1;
		return;
	}
	if (!bInReach && ptAi->adwParam[0] == 1 && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	if (!bInReach && ptAi->adwParam[0] == 1)
	{
		AiStepAside(ptGame, hUnit, 8);
		return;
	}
	if (bInReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		EventAdd(ptGame, hUnit, 0, ptGame->nFrame + 1);
		ptAi->adwParam[0] = 2;
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkDriedCorpse(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bInReach;
	int nDist;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	if (MonsterTestPrevModeGetHit(hUnit) && !bInReach)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 7);
		return;
	}
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (nDist > ptMonStats->AIParam[0])
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
			AiStepAside(ptGame, hUnit, 3);
		else
			AiStand(ptGame, hUnit, 10);
		return;
	}
	if (bInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		else
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
	}
	else
		AiWalkToTarget(ptGame, hUnit, hTarget, 7);
}

void __fastcall AiThinkSandLeaper(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	UNIT *hTarget;
	BOOL bInReach;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (nDist < 5 && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0] && MonsterCanUseSkill(ptGame, hUnit, 132, hTarget, 0, 0))
	{
		AiUseSkill(ptGame, hUnit, SKILL_LEAP, hTarget, 0, 0);
		return;
	}
	if (bInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
	}
	else if (nDist > 10)
	{
		AiSetVelocity(hUnit, 0, 75, 0);
		AiWalkAround(ptGame, hUnit, hTarget, 5);
		return;
	}
	else if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 7);
		return;
	}
	else if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkItchies(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < 50)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (SeedRand(ptSeed, 100) < 60)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 7);
		return;
	}
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiThinkFoulCrowNest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	int nFrame;
	int nX;
	int nY;
	GAMEROOM *hRoom;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	if (nDist <= 20)
	{
		if ((int)ptAi->adwParam[1] >= ptMonStats->AIParam[2])
		{
			hUnit->dwFlags0 |= 131072;
			AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
			return;
		}
		nFrame = ptGame->nFrame;
		if (ABS(nFrame - (int)ptAi->adwParam[0]) >= ptMonStats->AIParam[0])
		{
			ptAi->adwParam[0] = (DWORD)nFrame;

			if (MonsterHasRoom(206, ((GAMEROOM *)UnitGetPathRoom(hUnit)), ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), FALSE))
			{
				ptAi->adwParam[1]++;
				AiUseSkill(ptGame, hUnit, SKILL_NEST, hTarget, 0, 0);
				return;
			}
		}
	}
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiThinkMinionNestInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	ptAi->adwParam[0] = (DWORD)ptGame->nFrame;
	ptAi->adwParam[1] = 0;
	AISPAWNCLASS(ptParms->ptAi) = NUM_MONSTERS107;
}

void __fastcall AiThinkMinionNest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	int nDist;
	MONSTATSTXT *ptMonStats;
	MONREGION *ptRegion;
	int nClass;
	int i;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (!hTarget)
	{
		AiStand(ptGame, hUnit, 20);
		return;
	}
	if (AISPAWNCLASS(ptAi) == NUM_MONSTERS107)
	{
		AISPAWNCLASS(ptAi) = 453;
		ptRegion = (MONREGION *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, MonsterRegionRefGetLevel(MONDATA(hUnit)->pRegionRef));
		nClass = ptRegion->atSlots[SeedRand(&hUnit->tSeed, ptRegion->bNumLevelSlots)].nClass;
		if (nClass >= 0 && nClass < NUM_MONSTERS107 && MONSTATS_GENERICSPAWN((MONSTATS *)MonsterTblsGetStats(nClass)))
			AISPAWNCLASS(ptAi) = nClass;
		else
		{
			for (i = 0; i < ptRegion->bNumLevelSlots; i++)
			{
				nClass = ptRegion->atSlots[i].nClass;
				if (nClass >= 0 && nClass < NUM_MONSTERS107 && MONSTATS_GENERICSPAWN((MONSTATS *)MonsterTblsGetStats(nClass)))
				{
					AISPAWNCLASS(ptAi) = nClass;
					goto lPicked;
				}
			}
			AISPAWNCLASS(ptAi) = 496;
		}
	}
lPicked:
	if (nDist > 20)
	{
		AiStand(ptGame, hUnit, 20);
		return;
	}
	if ((int)ptAi->adwParam[1] >= ptMonStats->AIParam[2])
	{
		hUnit->dwFlags0 |= 131072;
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	if (ABS(ptGame->nFrame - (int)ptAi->adwParam[0]) >= ptMonStats->AIParam[0])
	{
		ptAi->adwParam[0] = (DWORD)ptGame->nFrame;
		if (MonsterHasRoom(528, (GAMEROOM *)UnitGetPathRoom(hUnit), UnitGetX(hUnit), UnitGetY(hUnit), FALSE))
		{
			ptAi->adwParam[1]++;
			AiUseSkill(ptGame, hUnit, SKILL_NEST, hTarget, 0, 0);
			return;
		}
	}
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiThinkDuriel(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL bInReach;
	int nRoll;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	bInReach = ptParms->fTargetInReach;
	ptSeed = &hUnit->tSeed;
	if (!SkillsFindByKey(hUnit, 114, -1))
	{
		SkillsSetLevel(hUnit, SKILL_HOLY_FREEZE, 5, 1);
		SkillsSetCurrent(hUnit, FALSE, SKILL_HOLY_FREEZE, -1);
	}
	if (bInReach)
	{
		nRoll = (int)SeedRand(ptSeed, 100);
		if (nRoll < 33)
		{
			if (SeedRand(ptSeed, 100) < 50)
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (nRoll < 66)
		{
			AiUseSkill(ptGame, hUnit, SKILL_JAB, hTarget, 0, 0);
			return;
		}
		if (nRoll < 100)
		{
			AiUseSkill(ptGame, hUnit, SKILL_SMITE, hTarget, 0, 0);
			return;
		}
	}
	if (SeedRand(ptSeed, 100) < 60)
	{
		AiUseSkill(ptGame, hUnit, SKILL_CHARGE, hTarget, 0, 0);
		return;
	}
	AiSetVelocity(hUnit, 13, 0, 0);
	AiWalkToTarget(ptGame, hUnit, hTarget, 7);
}

void __fastcall AiThinkBloodravenInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	ptParms->ptAi->adwParam[2] = 0;
}

void __fastcall AiThinkBloodraven(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	AIGENERAL *ptAi;
	int nPlaceDist;
	int nLimit;
	int nRange;
	int nOffX;
	int nOffY;
	int nX;
	int nY;
	UNIT *hFound;
	int nFoundDist;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (!ptCommand)
	{
		tCommand.nCommand = 10;
		tCommand.dwArg1 = UnitGetX(hUnit);
		tCommand.dwArg2 = UnitGetY(hUnit);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptCommand = AiFindCommand(hUnit, 10, FALSE);
	}
	ptAi = ptParms->ptAi;
	nPlaceDist = 0;
	if (ptCommand)
	{
		nPlaceDist = AiThinkEdgeDistance(hTarget, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2);
		if (nDist > 45)
		{
			AiStand(ptGame, hUnit, 5);
			return;
		}
		if (nPlaceDist >= 50 || (DWORD)AiThinkEdgeDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) > 50)
		{
			ptAi->adwParam[2] = 1;
			AiSetVelocity(hUnit, 7, 100, 0);
			if (AiRunToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2))
				return;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		}
		if (ptAi->adwParam[2] && (DWORD)AiThinkEdgeDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) > 5)
		{
			AiSetVelocity(hUnit, 7, 100, 0);
			if (AiRunToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2))
				return;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		}
		ptAi->adwParam[2] = 0;
	}
	if (nDist > 20 && nPlaceDist < 50)
	{
		nDist >>= 1;
		if (nDist < 12)
			nDist = 12;
		AiSetVelocity(hUnit, 7, 100, 0);
		if (AiRunAround(ptGame, hUnit, hTarget, (BYTE)nDist))
			return;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
	}
	ptSeed = &hUnit->tSeed;
	nLimit = ptGame->bDifficultyLevel * 2 + 8;
	ptAi->adwParam[0] += 3;
	if (!bInReach && (int)ptAi->adwParam[1] < nLimit && SeedRand(ptSeed, 100) < ptAi->adwParam[0])
	{
		nRange = (int)SeedRand(ptSeed, 15) + 5;
		if (SeedNext(ptSeed) & 1)
		{
			nOffX = nRange;
			if (nRange)
				nOffY = (int)SeedRand(ptSeed, nRange);
			else
				nOffY = 0;
		}
		else
		{
			if (nRange)
				nOffX = (int)SeedRand(ptSeed, nRange);
			else
				nOffX = 0;
			nOffY = nRange;
		}
		if (SeedNext(ptSeed) & 1)
			nOffX = -nOffX;
		if (SeedNext(ptSeed) & 1)
			nOffY = -nOffY;
		nY = (int)UnitGetY(hTarget) + nOffY;

		AiUseSkill(ptGame, hUnit, SKILL_NEST, NULL, ((int)UnitGetX(hTarget) + nOffX), nY);
		ptAi->adwParam[0] = 0;
		ptAi->adwParam[1]++;
		return;
	}
	if (nDist > 5)
	{ DWORD dwFoundDir;
		if (SeedRand(ptSeed, 100) < 5 && nPlaceDist < 50)
		{
			AiSetVelocity(hUnit, 7, 100, 0);
			AiRunAround(ptGame, hUnit, hTarget, 12);
			return;
		}
		hFound = AiFindTargetInSight(ptGame, hUnit, &nFoundDist, &dwFoundDir);
		if (hFound && !MonsterTestPrevModeGetHit(hUnit) && SeedRand(ptSeed, 100) < 80)
		{
			nLimit = (ptGame->bDifficultyLevel + 4) * 10;
			if (SeedRand(ptSeed, 100) < (DWORD)nLimit)
				AiUseSkill(ptGame, hUnit, SKILL_QUICK_STRIKE, hFound, 0, 0);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hFound);
			return;
		}
		AiSetVelocity(hUnit, 0, 50, 0);
		if (AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, TRUE))
			return;
	}
	if (SeedRand(ptSeed, 100) < 30 && nDist < 12)
	{
		AiSetVelocity(hUnit, 7, 100, 0);
		if (AiRunAway(ptGame, hUnit, hTarget, (BYTE)(12 - nDist), FALSE))
			return;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
	}
	AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
}

void __fastcall AiThinkMummyGenerator(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nX;
	int nY;
	GAMEROOM *hRoom;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	if (ptParms->nDist > 25)
	{
		AiStand(ptGame, hUnit, 20);
		return;
	}
	if ((int)ptAi->adwParam[1] > 16)
	{
		hUnit->dwFlags0 |= 131072;
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	if (ABS(ptGame->nFrame - (int)ptAi->adwParam[0]) >= 125)
	{

		if (MonsterHasRoom(228, ((GAMEROOM *)UnitGetPathRoom(hUnit)), ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), FALSE))
		{
			ptAi->adwParam[0] = (DWORD)ptGame->nFrame;
			ptAi->adwParam[1]++;
			AiUseSkill(ptGame, hUnit, SKILL_NEST, hTarget, 0, 0);
			return;
		}
	}
	AiStand(ptGame, hUnit, (int)SeedRand(&hUnit->tSeed, 10) + 20);
}

void __fastcall AiThinkSuckerNestInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi = ptParms->ptAi;

	ptAi->adwParam[0] = (DWORD)ptGame->nFrame;
	ptAi->adwParam[1] = 0;
}

void __fastcall AiThinkSuckerNest(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	int nX;
	int nY;
	GAMEROOM *hRoom;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	if (ptParms->nDist <= 25)
	{
		if ((int)ptAi->adwParam[1] > 16)
		{
			hUnit->dwFlags0 |= 131072;
			AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
			return;
		}
		if (ABS(ptGame->nFrame - (int)ptAi->adwParam[0]) >= ptMonStats->AIParam[0])
		{

			if (MonsterHasRoom(334, ((GAMEROOM *)UnitGetPathRoom(hUnit)), ((int)UnitGetX(hUnit)), (int)UnitGetY(hUnit), FALSE))
			{
				ptAi->adwParam[0] = (DWORD)ptGame->nFrame;
				ptAi->adwParam[1]++;
				AiUseSkill(ptGame, hUnit, SKILL_NEST, hTarget, 0, 0);
				return;
			}
		}
		AiStand(ptGame, hUnit, 20); return; }
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiThinkDesertWingOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	if (hUnit->dwMode == 11)
	{
		ptAi->adwParam[0] = 1;
		AiThinkIn(ptGame, hUnit, 1);
		return;
	}
	if (ptAi->adwParam[0] == 4)
	{
		ptAi->adwParam[0] = 1;
		AiSetModeOnTarget(ptGame, hUnit, 10, NULL);
		return;
	}
	AiThinkSet(ptGame, hUnit, ptAi, ptAi->nThinkKind);
	AiStand(ptGame, hUnit, 1);
}

void __fastcall AiThinkDesertWing(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	int nDist;
	BOOL bInReach;
	DWORD dwStep;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bInReach = ptParms->fTargetInReach;
	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	dwStep = ptAi->adwParam[0];
	if (dwStep == 0 || dwStep == 4)
	{
		AiSetModeOnTarget(ptGame, hUnit, 10, NULL);
		AiThinkIn(ptGame, hUnit, 8);
		ptAi->adwParam[0] = 1;
		return;
	}
	if (dwStep == 1)
	{
		if (MonsterTestPrevModeGetHit(hUnit) || (hTarget && SeedRand(ptSeed, 100) >= 80 && (nDist <= 5 || UnitCalcLifePercent(hUnit) >= 55)))
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, NULL);
			ptAi->adwParam[0] = 2;
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, 11, NULL);
		AiThinkIn(ptGame, hUnit, 8);
		return;
	}
	if (dwStep == 2)
	{
		if ((int)ptAi->adwParam[1] < 20 && UnitCalcLifePercent(hUnit) < 30 && SeedRand(ptSeed, 100) < 33)
		{
			AiWalkAway(ptGame, hUnit, hTarget, 12, FALSE);
			ptAi->adwParam[0] = 4;
			ptAi->adwParam[1]++;
			return;
		}
		if (SeedRand(ptSeed, 100) < 15)
		{
			AiStepAside(ptGame, hUnit, 6);
			return;
		}
		if (nDist < 11)
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			ptAi->adwParam[0] = 3;
			return;
		}
	}
	else if (dwStep == 3)
	{
		if (!bInReach)
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		if (SeedRand(ptSeed, 100) < 50)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		if (UnitCalcLifePercent(hUnit) < 30 && SeedRand(ptSeed, 100) < 33)
		{
			AiWalkAway(ptGame, hUnit, hTarget, 12, FALSE);
			ptAi->adwParam[0] = 2;
			return;
		}
		if (SeedRand(ptSeed, 100) < 66)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (nDist < 15)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		ptAi->adwParam[0] = 3;
		return;
	}
	AiStand(ptGame, hUnit, 30);
}

void __fastcall AiThinkReturnedMage(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nNearDist;
	DWORD dwNearDir;
	UNIT *hNear;
	MONSTATSTXT *ptMonStats;
	int nDist;
	MONSTERSCALE tScale;
	int anChance[3];
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	nNearDist = ptParms->nDist;
	hNear = AiFindTargetInSight(ptGame, hUnit, &nNearDist, &dwNearDir);
	ptMonStats = ptParms->ptMonStats;
	if (hNear)
	{
		nDist = AiThinkDistance(hUnit, hNear);
		if (nDist > 9 && SeedRand(ptSeed, 100) < 30)
		{
			AiSetVelocity(hUnit, 0, 10, 0);
			AiWalkToTargetStep(ptGame, hUnit, hNear, 10);
			return;
		}
		anChance[0] = 0;
		anChance[1] = 30;
		anChance[2] = 50;
		MonsterGetScale(&tScale, ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), hUnit);
		if (nDist <= 5 && SeedRand(ptSeed, 100) < (DWORD)anChance[tScale.nDifficulty])
		{
			AiSetVelocity(hUnit, 0, 25, 0);
			if (AiWalkAway(ptGame, hUnit, hNear, 5, TRUE))
				return;
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (nDist < 25 && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hNear);
			return;
		}
	}
	if (SeedRand(ptSeed, 100) < 20)
	{
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 5);
}

BYTE __fastcall AiThinkNpcOnWalkPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode)
{
	AICOMMAND *ptCommand;
	BYTE bWalked;

	bWalked = FALSE;
	if (hUnit && ptNode && ptNode->nX && ptNode->nY && (DWORD)AiThinkPointDistance(hUnit, ptNode->nX, ptNode->nY) > 0)
	{
		AiSetVelocity(hUnit, 7, 0, 0);
		AiWalkToPointZeroStop(ptGame, hUnit, ptNode->nX, ptNode->nY);
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
		if (ptCommand)
		{
			ptCommand->dwArg1 = (DWORD)ptNode->nX;
			ptCommand->dwArg2 = (DWORD)ptNode->nY;
			ptCommand->dwArg3 = 12;
			ptCommand->dwArg4 = 10;
		}
		bWalked = TRUE;
	}
	return bWalked;
}

BYTE __fastcall AiThinkNpcOnHoldPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode)
{
	BYTE bWalked;
	BYTE bResult;
	AICOMMAND *ptCommand;

	bResult = FALSE;
	if (hUnit && ptNode && ptNode->nX && ptNode->nY)
	{
		bWalked = FALSE;
		if ((DWORD)AiThinkPointDistance(hUnit, ptNode->nX, ptNode->nY) > 0)
		{
			AiSetVelocity(hUnit, 7, 0, 0);
			AiWalkToPointZeroStop(ptGame, hUnit, ptNode->nX, ptNode->nY);
			ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
			if (ptCommand)
			{
				ptCommand->dwArg1 = (DWORD)ptNode->nX;
				ptCommand->dwArg2 = (DWORD)ptNode->nY;
				ptCommand->dwArg3 = 12;
				ptCommand->dwArg4 = 10;
			}
			bWalked = TRUE;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
		if (ptCommand)
		{
			ptCommand->dwArg1 = (DWORD)ptNode->nX;
			ptCommand->dwArg2 = (DWORD)ptNode->nY;
			ptCommand->dwArg3 = 20;
			ptCommand->dwArg4 = 10;
			bResult = bWalked;
			return bResult;
		}
		bResult = bWalked;
	}
	return bResult;
}

BYTE __fastcall AiThinkNpcOnFirstSkillPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode)
{
	BYTE bWalked;
	BYTE bResult;
	AICOMMAND *ptCommand;

	bResult = FALSE;
	if (hUnit && ptNode && ptNode->nX && ptNode->nY)
	{
		bWalked = FALSE;
		if ((DWORD)AiThinkPointDistance(hUnit, ptNode->nX, ptNode->nY) > 0)
		{
			AiSetVelocity(hUnit, 7, 0, 0);
			AiWalkToPointZeroStop(ptGame, hUnit, ptNode->nX, ptNode->nY);
			ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
			if (ptCommand)
			{
				ptCommand->dwArg1 = (DWORD)ptNode->nX;
				ptCommand->dwArg2 = (DWORD)ptNode->nY;
				ptCommand->dwArg3 = 12;
				ptCommand->dwArg4 = 10;
			}
			bWalked = TRUE;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 7, FALSE);
		if (ptCommand)
		{
			if (ptParms->ptMonStats->bModeS1)
				ptCommand->dwArg1 = MONMODE_SKILL1;
			else
			{
				ErrorManagerLog("NPC: %d tried to skill1", hUnit->dwClassId);
				ptCommand->dwArg1 = 1;
			}
			ptCommand->dwArg2 = (DWORD)ptNode->nX;
			ptCommand->dwArg3 = (DWORD)ptNode->nY;
			ptCommand->dwArg4 = 4;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
		if (ptCommand)
		{
			ptCommand->dwArg1 = (DWORD)ptNode->nX;
			ptCommand->dwArg2 = (DWORD)ptNode->nY;
			ptCommand->dwArg3 = 12;
			ptCommand->dwArg4 = 10;
		}
		bResult = bWalked;
	}
	return bResult;
}

BYTE __fastcall AiThinkNpcOnSecondSkillPoint(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms, PRESETPATHNODE *ptNode)
{
	BYTE bWalked;
	BYTE bResult;
	AICOMMAND *ptCommand;

	bResult = FALSE;
	if (hUnit && ptNode && ptNode->nX && ptNode->nY)
	{
		bWalked = FALSE;
		if ((DWORD)AiThinkPointDistance(hUnit, ptNode->nX, ptNode->nY) > 0)
		{
			AiSetVelocity(hUnit, 7, 0, 0);
			AiWalkToPointZeroStop(ptGame, hUnit, ptNode->nX, ptNode->nY);
			ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
			if (ptCommand)
			{
				ptCommand->dwArg1 = (DWORD)ptNode->nX;
				ptCommand->dwArg2 = (DWORD)ptNode->nY;
				ptCommand->dwArg3 = 12;
				ptCommand->dwArg4 = 10;
			}
			bWalked = TRUE;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 7, FALSE);
		if (ptCommand)
		{
			if (ptParms->ptMonStats->bModeS2)
				ptCommand->dwArg1 = MONMODE_SKILL2;
			else
			{
				ErrorManagerLog("NPC: %d tried to skill1", hUnit->dwClassId);
				ptCommand->dwArg1 = 1;
			}
			ptCommand->dwArg2 = (DWORD)ptNode->nX;
			ptCommand->dwArg3 = (DWORD)ptNode->nY;
			ptCommand->dwArg4 = 4;
		}
		ptCommand = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
		if (ptCommand)
		{
			ptCommand->dwArg1 = (DWORD)ptNode->nX;
			ptCommand->dwArg2 = (DWORD)ptNode->nY;
			ptCommand->dwArg3 = 12;
			ptCommand->dwArg4 = 10;
		}
		bResult = bWalked;
	}
	return bResult;
}

void __fastcall AiThinkNpc(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	DWORD dwBusy;
	DWORD dwIdle;
	GAMECOORD tCoord;

	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
	if (ptCommand && !ptCommand->dwArg1 && !ptCommand->dwArg2)
	{
		ptCommand->dwArg1 = UnitGetX(hUnit);
		ptCommand->dwArg2 = UnitGetY(hUnit);
		AiStand(ptGame, hUnit, 20);
		return;
	}
	switch ((int)hUnit->dwClassId)
	{
	case 265:
		if (A1Q4GetCainWalkSpot(ptGame, hUnit, &tCoord))
		{
			if ((DWORD)AiThinkPointDistance(hUnit, (int)tCoord.dwX, (int)tCoord.dwY) > 2)
				AiWalkToPoint(ptGame, hUnit, (int)tCoord.dwX, (int)tCoord.dwY);
			else
				A1Q4SetCainArrived(ptGame, hUnit);
		}
		break;
	case 201:
		if (!A2Q4NotWaiting(ptGame))
		{
			AiStand(ptGame, hUnit, 40);
			return;
		}
		A2Q4MonsterThink(ptGame, hUnit, &dwIdle, &dwBusy);
		if (dwBusy)
			AiStand(ptGame, hUnit, 20);
		if (!dwIdle)
			return;
		if (A2Q4TakeArrived(ptGame, hUnit))
		{
			ptCommand = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
			if (ptCommand)
			{
				ptCommand->dwArg1 = UnitGetX(hUnit) + 9;
				ptCommand->dwArg2 = UnitGetY(hUnit);
				AiStand(ptGame, hUnit, 50);
				return;
			}
		}
		break;
	case 254:
		if (A3Q4TestFlag(ptGame))
		{
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_SKILL1, 0, 0);
			A3Q4ClearFlag(ptGame);
			return;
		}
		break;
	case 255:
		if (A3Q3GetSpot(ptGame, &tCoord))
		{
			if ((DWORD)AiThinkPointDistance(hUnit, (int)tCoord.dwX, (int)tCoord.dwY) > 3)
			{
				AiWalkToPoint(ptGame, hUnit, (int)tCoord.dwX, (int)tCoord.dwY);
				return;
			}
			AiSetModeAtPoint(ptGame, hUnit, MONMODE_SKILL1, 0, 0);
			A3Q3OpenGate(ptGame);
			return;
		}
		break;
	case 512:
		A5Q4OpenPortal(ptGame, hUnit);
		break;
	}
	if (!AiThinkNpcPlayer(ptGame, hUnit, ptParms) && !AiThinkNpcCommand(ptGame, hUnit, ptParms) && !AiThinkNpcPath(ptGame, hUnit, ptParms))
		AiStand(ptGame, hUnit, 8);
}

BYTE __fastcall AiThinkNpcPlayer(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bClose;
	UNIT *hPlayer;
	int nDist;
	THREATNODE **pptThreats;
	BOOL bThreat;
	BOOL bHasThreats;
	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	AICOMMAND *ptWalk;

	bClose = FALSE;
	hPlayer = AiFindNearPlayer(ptGame, hUnit, &bClose);
	nDist = AiThinkDistance(hUnit, hPlayer);
	pptThreats = MONDATA(hUnit)->pptThreats;
	bThreat = MonsterAIIsThreat(pptThreats, hPlayer);
	if (hPlayer->eType == UNIT_PLAYER && PlayerIsBusy(hPlayer) == TRUE)
		bThreat = TRUE;
	bHasThreats = MonsterAIHasThreats(pptThreats);
	ptAi = ptParms->ptAi;
	if ((BOOL)(bHasThreats || bThreat || (int)ptAi->adwParam[0] > 0))
	{
		if ((DWORD)AiThinkPointDistance(hUnit, (int)ptAi->adwParam[1], (int)ptAi->adwParam[2]) > 2 && (int)ptAi->adwParam[0] > 36)
			AiWalkToPoint(ptGame, hUnit, (int)ptAi->adwParam[1], (int)ptAi->adwParam[2]);
		else if ((int)ptAi->adwParam[0] > 0)
		{
			if (hUnit->ptPath)
				PathClearSteps(hUnit->ptPath);
			AiStand(ptGame, hUnit, 8);
		}
		if ((int)ptAi->adwParam[0] < 0)
			ptAi->adwParam[0] = 0;
		else
			ptAi->adwParam[0]--;
		return TRUE;
	}
	if (!hPlayer || hPlayer == hUnit)
		return FALSE;
	if (nDist > 2 && nDist < 24)
	{
		ptCommand = AiFindCommand(hUnit, 10, FALSE);
		if (ptCommand)
		{
			if ((DWORD)AiThinkPointDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) > 16)
			{
				ptWalk = AiFindOrAddCommand(ptGame, hUnit, 4, FALSE);
				if (ptWalk)
				{
					ptWalk->dwArg1 = ptCommand->dwArg1;
					ptWalk->dwArg2 = ptCommand->dwArg2;
					ptWalk->dwArg3 = 12;
					ptWalk->dwArg4 = 10;
					AiStand(ptGame, hUnit, 10);
					return TRUE;
				}
				AiStand(ptGame, hUnit, 10);
				return TRUE;
			}
		}
		else
		{
			ptCommand = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
			if (ptCommand && !ptCommand->dwArg1 && !ptCommand->dwArg2)
			{
				ptCommand->dwArg1 = UnitGetX(hUnit);
				ptCommand->dwArg2 = UnitGetY(hUnit);
				AiStand(ptGame, hUnit, 20);
				return TRUE;
			}
		}
		AiSetVelocity(hUnit, 1, 0, 0);
		if (nDist >= 5)
			AiWalkToDistance(ptGame, hUnit, hPlayer, 3, 2);
		else
			AiWalkToDistance(ptGame, hUnit, hPlayer, nDist - 2, 2);
		return TRUE;
	}
	PathClearSteps(hUnit->ptPath);
	if (!ptAi->adwParam[1])
	{
		ptAi->adwParam[1] = 60;
		if (hPlayer->eType == UNIT_PLAYER)
		{
			SUnitSetEvent(hUnit, 17, hPlayer);
			AiStand(ptGame, hUnit, 20);
			return TRUE;
		}
		AiStand(ptGame, hUnit, 20);
		return TRUE;
	}
	if ((int)ptAi->adwParam[1] < 0)
		ptAi->adwParam[1] = 0;
	if ((int)ptAi->adwParam[1] > 0)
		ptAi->adwParam[1]--;
	AiStand(ptGame, hUnit, 20);
	return TRUE;
}

BYTE __fastcall AiThinkNpcCommand(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BYTE bDone;
	AICOMMAND *ptCommand;
	int nDist;

	bDone = FALSE;
	ptCommand = AiFindCommand(hUnit, 4, FALSE);
	if (ptCommand && (int)ptCommand->dwArg3 > 0)
	{
		if (ptCommand->dwArg1 && ptCommand->dwArg2 && (DWORD)AiThinkPointDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) > 3)
		{
			if (gnAiThinkNpcWalks % 4 == 0)
			{
				AiSetVelocity(hUnit, 5, 0, 0);
				AiWalkToPointZeroStop(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2);
				bDone = TRUE;
				gnAiThinkNpcWalks++;
			}
			else
			{
				AiSetVelocity(hUnit, 1, 0, 0);
				AiWalkToPointZeroStop(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2);
				bDone = TRUE;
				gnAiThinkNpcWalks++;
			}
			ptCommand->dwArg3--;
		}
		else
		{
			AiStand(ptGame, hUnit, (int)ptCommand->dwArg4);
			ptCommand->dwArg3--;
			bDone = TRUE;
		}
	}
	else
	{
	ptCommand = AiFindCommand(hUnit, 5, FALSE);
	if (ptCommand)
	{
		if ((int)ptCommand->dwArg1 > 0)
		{
			if ((int)ptCommand->dwArg1 % 2)
			{
				AiStepAside(ptGame, hUnit, (BYTE)ptCommand->dwArg2);
				bDone = TRUE;
			}
			else if ((int)ptCommand->dwArg3 > 0)
			{
				AiStand(ptGame, hUnit, (int)ptCommand->dwArg4);
				ptCommand->dwArg3--;
				bDone = TRUE;
			}
			ptCommand->dwArg1--;
		}
		else if ((int)ptCommand->dwArg3 > 0)
		{
			AiStand(ptGame, hUnit, (int)ptCommand->dwArg4);
			bDone = TRUE;
			ptCommand->dwArg3--;
		}
	}
	if (!bDone)
	{
	ptCommand = AiFindCommand(hUnit, 7, FALSE);
	if (ptCommand && ptCommand->dwArg1)
	{
	if (ptCommand->dwArg1 != MONMODE_SKILL1 && ptCommand->dwArg1 != MONMODE_SKILL2 && ptCommand->dwArg1 != 10 && ptCommand->dwArg1 != 11)
	{
		ptCommand->dwArg1 = 0;
		AiStand(ptGame, hUnit, 50);
		bDone = TRUE;
	}
	nDist = AiThinkPointDistance(hUnit, (int)ptCommand->dwArg2, (int)ptCommand->dwArg3);
	if (!(bDone))
	{
		if (nDist > 0)
		{
			if ((int)ptCommand->dwArg4 > 0)
			{
				AiSetVelocity(hUnit, 7, 0, 0);
				AiWalkToPointZeroStop(ptGame, hUnit, (int)ptCommand->dwArg2, (int)ptCommand->dwArg3);
				bDone = TRUE;
				ptCommand->dwArg4--;
				goto lDone;
			}
			if (nDist > 1)
				ptCommand->dwArg1 = 0;
		}
		if (hUnit->dwClassId == 154)
			PathSetFacingSmoothed(hUnit->ptPath, 56);
		if (hUnit->dwClassId == 155)
			PathSetFacingSmoothed(hUnit->ptPath, 52);
		if (hUnit->dwClassId == 178)
			PathSetFacingSmoothed(hUnit->ptPath, 4);
		if (hUnit->dwClassId == 405)
		{
			if (ptCommand->dwArg1 == MONMODE_SKILL1)
				PathSetFacingSmoothed(hUnit->ptPath, 52);
			if (ptCommand->dwArg1 == MONMODE_SKILL2)
				PathSetFacingSmoothed(hUnit->ptPath, 48);
		}
		if (hUnit->dwClassId == 511 && SeedRand(&hUnit->tSeed, 100) > 4)
		{
			ptCommand->dwArg1 = 0;
			AiStand(ptGame, hUnit, 50);
			bDone = TRUE;
		}
		if (ptCommand->dwArg1)
		{
			if (hUnit->dwMode == ptCommand->dwArg1)
				AiStand(ptGame, hUnit, 50);
			else
			{
				AiSetModeOnTarget(ptGame, hUnit, (int)ptCommand->dwArg1, hUnit);
				ptCommand->dwArg1 = 0;
			}
			bDone = TRUE; }
		if (hUnit->dwClassId == 178 && SeedRand(&hUnit->tSeed, 100) < 66)
			ptCommand->dwArg1 = MONMODE_SKILL1;
	}
	}
	}
	}
lDone:
	return bDone;
}

static PFNAINPCNODE sgapfnAiThinkNpcNode[7] = {
	NULL, AiThinkNpcOnWalkPoint, AiThinkNpcOnHoldPoint, AiThinkNpcOnWalkPoint, AiThinkNpcOnFirstSkillPoint,
		AiThinkNpcOnSecondSkillPoint, NULL,
};
static int PLACEHOLDER_UnreferencedData_100b93b0 = sizeof(sgapfnAiThinkNpcNode) / sizeof(sgapfnAiThinkNpcNode[0]);

static __inline DWORD AiThinkRandom(D2SEED *ptSeed, DWORD dwMax)
{
	if (dwMax)
		return SeedRand(ptSeed, dwMax);
	else
		return 0;
}

BYTE __fastcall AiThinkNpcPath(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BYTE bDone;
	PRESETFILELIST *ptPresetPath = NULL;
	PRESETPATHNODE *ptNode = NULL;
	PFNAINPCNODE pfnNode = NULL;

	bDone = FALSE;
	ptPresetPath = (PRESETFILELIST *)ptParms->ptAi->pCell;
	if (ptPresetPath)
	{
		if (SeedRand(&hUnit->tSeed, 100) < 66)
		{
#line 9258
			D2ASSERT(ptPresetPath->nNodes);
			ptNode = &ptPresetPath->pArray[AiThinkRandom(&hUnit->tSeed, ptPresetPath->nNodes)];
			pfnNode = sgapfnAiThinkNpcNode[ptNode->nAction];
			if (pfnNode)
			{
				bDone = pfnNode(ptGame, hUnit, ptParms, ptNode);
			}
		}
	}
	return bDone;
}

void __fastcall AiThinkTyrael(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bClose;
	UNIT *hPlayer;
	int nDist;
	THREATNODE **pptThreats;
	AIGENERAL *ptAi;
	DWORD dwCount;

	bClose = FALSE;
	hPlayer = AiFindNearPlayer(ptGame, hUnit, &bClose);
	if (hPlayer && hPlayer != hUnit)
	{
		nDist = AiThinkDistance(hUnit, hPlayer);
		pptThreats = MONDATA(hUnit)->pptThreats;
		if (hPlayer->eType == UNIT_PLAYER && PlayerIsBusy(hPlayer) == TRUE)
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
		if (MonsterAIHasThreats(pptThreats))
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
		ptAi = ptParms->ptAi;
		dwCount = ptAi->adwParam[1];
		if (nDist < 24)
		{
			if (!dwCount)
			{
				ptAi->adwParam[1] = 60;
				if (hPlayer->eType == UNIT_PLAYER)
					SUnitSetEvent(hUnit, 17, hPlayer);
			}
			else
				ptAi->adwParam[1] = dwCount - 1;
		}
		else
		{
			if ((int)dwCount <= 0)
				ptAi->adwParam[1] = 60;
			ptAi->adwParam[1]--;
		}
	}
	else if (hUnit->dwClassId == 251)
	{
		if (A2Q6MonsterTest(ptGame, hUnit) && !MonsterAIHasThreats(MONDATA(hUnit)->pptThreats))
		{
			AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
			AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
			A2Q6EventAll(ptGame);
			return;
		}
	}
	else if (hUnit->dwClassId == 406)
	{
		if (A4Q1NoPlayerNear(ptGame, hUnit) && !MonsterAIHasThreats(MONDATA(hUnit)->pptThreats))
		{
			AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
			AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
			A4Q1UnitEvents(ptGame);
			return;
		}
	}
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiThinkNpcCommandOrPath(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;

	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
	if (ptCommand && !ptCommand->dwArg1 && !ptCommand->dwArg2)
	{
		ptCommand->dwArg1 = UnitGetX(hUnit);
		ptCommand->dwArg2 = UnitGetY(hUnit);
		AiStand(ptGame, hUnit, 20);
		return;
	}
	if (!AiThinkNpcCommand(ptGame, hUnit, ptParms) && !AiThinkNpcPath(ptGame, hUnit, ptParms))
		AiStand(ptGame, hUnit, 12);
}

void __fastcall AiThinkHellMeteor(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	int nOffX;
	int nOffY;
	int nRange;
	int nX;
	int nY;

	ptMonStats = ptParms->ptMonStats;
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
	{
		if (ptMonStats->AIParam[2] * 2 != 0)
			nOffX = (int)SeedRand(&hUnit->tSeed, ptMonStats->AIParam[2] * 2);
		else
			nOffX = 0;
		nRange = ptMonStats->AIParam[2];
		nX = (int)UnitGetX(hUnit) + nOffX - nRange;
		if (nRange * 2 != 0)
			nOffY = (int)SeedRand(&hUnit->tSeed, nRange * 2);
		else
			nOffY = 0;
		nY = (int)UnitGetY(hUnit) + nOffY - ptMonStats->AIParam[2];
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_HELLMETEOR, NULL, nX, nY);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
}

void __fastcall AiThinkKaelan(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;

	BOOL bOwnSpot;

	UNIT *hPlayer;
	int nDist;

	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 10, FALSE);
	if (ptCommand && !ptCommand->dwArg1 && !ptCommand->dwArg2)
	{
		ptCommand->dwArg1 = UnitGetX(hUnit);
		ptCommand->dwArg2 = UnitGetY(hUnit);
		AiStand(ptGame, hUnit, 20);
		return;
	}
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (!A2Q4ObjectIdle(ptGame))
	{ GAMECOORD tCoord;
		tCoord.dwX = ptCommand->dwArg1;
		tCoord.dwY = ptCommand->dwArg2;
		bOwnSpot = TRUE;
		if (A2Q4GetSpot(ptGame, &tCoord))
			bOwnSpot = FALSE;
		if ((int)ptCommand->dwArg4 < ptGame->nFrame && ptGame->nFrame - (int)ptCommand->dwArg4 < 200)
		{
			AiStand(ptGame, hUnit, 20);
			return;
		}
		if ((DWORD)AiThinkPointDistance(hUnit, (int)tCoord.dwX, (int)tCoord.dwY) > 1)
		{
			AiWalkToPoint(ptGame, hUnit, (int)tCoord.dwX, (int)tCoord.dwY);
			ptCommand->dwArg4 = (DWORD)ptGame->nFrame;
			return;
		}
		if ((BOOL)(bOwnSpot && AiThinkNpcPlayer(ptGame, hUnit, ptParms)) == FALSE)
		{
			AiStand(ptGame, hUnit, 20);
			return;
		}
		ptCommand->dwArg4 = (DWORD)ptGame->nFrame;
		return;
	}
	if (ptCommand)
	{ BOOL bClose;
		hPlayer = AiFindNearPlayer(ptGame, hUnit, &bClose);
		nDist = AiThinkDistance(hUnit, hPlayer);
		if (A2Q4ObjectOpen(ptGame) && (DWORD)AiThinkPointDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2 - 3) > 2)
		{
			AiWalkToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2 - 3);
			return;
		}
		if ((DWORD)AiThinkPointDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2 - 3) > 7)
		{
			AiWalkToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2 - 3);
			return;
		}
		if (!AiThinkNpcPlayer(ptGame, hUnit, ptParms) && hPlayer && hPlayer != hUnit)
		{
			if (hPlayer->eType == UNIT_PLAYER)
			{
				if (nDist < 12)
				{
					if (SeedRand(&hUnit->tSeed, 1000) < 100)
						AiWalkAround(ptGame, hUnit, hPlayer, 2);
					AiStand(ptGame, hUnit, 200);
					return;
				}
				AiStand(ptGame, hUnit, 20);
			}
			if (SeedRand(&hUnit->tSeed, 1000) < 50)
				AiStepAside(ptGame, hUnit, 3);
		}
	}
	AiStand(ptGame, hUnit, 120);
}

typedef BOOL (__fastcall *PFNAIQUESTSPOT)(GAME *ptGame, UNIT *hUnit);
typedef void (__fastcall *PFNAIQUESTARRIVED)(GAME *ptGame, UNIT *hUnit);
typedef BOOL (__fastcall *PFNAIQUESTGETSPOT)(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord);

void __fastcall AiThinkDeckardCain(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	GAMECOORD tCoord;
	BYTE bAnya;
	PFNAIQUESTGETSPOT pfnGetSpot;
	PFNAIQUESTARRIVED pfnArrived;
	PFNAIQUESTSPOT pfnCreate;

	bAnya = FALSE;
	if (hUnit->dwClassId == 527)
		bAnya = TRUE;
	if (AiThinkWalkToQuestSpotStart(ptGame, hUnit, ptParms))
		return;
	if (bAnya)
		A5Q3NpcSeen(ptGame);
	if (MonsterAIHasThreats(MONDATA(hUnit)->pptThreats))
		goto lStand;
	ptCommand = AiFindCommand(hUnit, 3, FALSE);
	if (hUnit->dwMode == 12)
		return;
	AiThinkNpcPlayer(ptGame, hUnit, ptParms);
	if (ptCommand)
	{
	if ((int)ptCommand->dwArg3 >= 2)
	{
		ptCommand->dwArg3++;
		pfnGetSpot = A1Q4GetObjectSpot;
		pfnArrived = A1Q4UnitArrived;
		if (bAnya)
		{
			pfnGetSpot = A5Q3GetObjectSpot;
			pfnArrived = A5Q3UnitArrived;
		}
		if (pfnGetSpot(ptGame, hUnit, &tCoord))
		{
			if ((int)ptCommand->dwArg3 < 8 && (DWORD)AiThinkPointDistance(hUnit, (int)tCoord.dwX, (int)tCoord.dwY) > 0)
			{
				AiWalkToPoint(ptGame, hUnit, (int)tCoord.dwX, (int)tCoord.dwY);
				return;
			}
			pfnArrived(ptGame, hUnit);
			StatsUnitSetValue(hUnit, 6, 0);
			AiSetModeAtPoint(ptGame, hUnit, 12, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit));
			return;
		}
	}
	else
	{
		if (AiThinkPointDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) > 1 && (int)ptCommand->dwArg4 <= 5)
		{
			ptCommand->dwArg4++;
			if (bAnya && A5Q3TestWaiting(ptGame))
			{
				AiStand(ptGame, hUnit, 20);
				ptCommand->dwArg4 = 0;
				return;
			}
			AiWalkToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2);
			return;
		}
		if (ptCommand->dwArg3 == 1)
		{
			pfnCreate = A1Q4CreateObject;
			if (bAnya)
				pfnCreate = A5Q3CreateObject;
			if (!pfnCreate(ptGame, hUnit))
			{
				ptCommand->dwArg3 = 1;
				ptCommand->dwArg4 = 1;
				AiStand(ptGame, hUnit, 20);
				return;
			}
			ptCommand->dwArg3 = 2;
		}
	}
	AiStand(ptGame, hUnit, 20);
	}
	else
	{
		AiThinkWalkToQuestSpotStart(ptGame, hUnit, ptParms);
lStand:
		AiStand(ptGame, hUnit, 40);
	}
}

BOOL __fastcall AiThinkWalkToQuestSpotStart(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	BOOL bStarted;
	PFNAIQUESTSPOT pfnSetSpot;
	PFNAIQUESTARRIVED pfnArrived;

	bStarted = FALSE;
	ptCommand = AiFindOrAddCommand(ptGame, hUnit, 3, FALSE);
	if (ptCommand && !ptCommand->dwArg1 && !ptCommand->dwArg2)
	{
		ptCommand->dwArg1 = UnitGetX(hUnit) + 3;
		ptCommand->dwArg2 = UnitGetY(hUnit) + 3;
		pfnSetSpot = A1Q4SetSpot;
		pfnArrived = A1Q4UnitArrived;
		if (hUnit->dwClassId == 527)
		{
			pfnSetSpot = A5Q3SetSpot;
			pfnArrived = A5Q3UnitArrived;
		}
		if (!pfnSetSpot(ptGame, hUnit))
		{
			pfnArrived(ptGame, hUnit);
			StatsUnitSetValue(hUnit, 6, 0);
			AiSetModeAtPoint(ptGame, hUnit, 12, UnitGetX(hUnit), UnitGetY(hUnit));
		}
		ptCommand->dwArg3 = 1;
		ptCommand->dwArg4 = 0;
		AiStand(ptGame, hUnit, 1);
		bStarted = TRUE;
	}
	return bStarted;
}

void __fastcall AiThinkRogueScout(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	DWORD dwDir;
	UNIT *hTarget;
	D2SEED *ptSeed;

	if (hUnit->dwMode != 1)
	{
		AiStand(ptGame, hUnit, 5);
		return;
	}
	ptSeed = &hUnit->tSeed;
	if (!DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
	{
		hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
		if (hTarget && nDist < 20)
		{
			if (SeedRand(ptSeed, 100) < 30)
			{
				if (hUnit->dwClassId == 271)
				{
					SkillsSetLevel(hUnit, SKILL_HIREABLEMISSILE, 120, 0);
					AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_HIREABLEMISSILE, hTarget, 0, 0);
					return;
				}
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				return;
			}
			if (SeedRand(ptSeed, 100) < 30)
			{
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, 0);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
	}
	if (SeedRand(ptSeed, 100) < 20)
	{
		AiStepAside(ptGame, hUnit, 5);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkFightOutOfTown(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{

	UNIT *hTarget;
	D2SEED *ptSeed;

	if (hUnit->dwMode != 1)
	{
		AiStand(ptGame, hUnit, 5);
		return;
	}
	ptSeed = &hUnit->tSeed;
	if (!DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
	{ int nDist; DWORD dwReach;
		hTarget = AiFindTarget(ptGame, hUnit, ptParms->ptAi, &nDist, &dwReach);
		if (hTarget)
		{
			if (dwReach)
			{
				if (SeedRand(ptSeed, 100) < 80)
				{
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
					return;
				}
			}
			else if (SeedRand(ptSeed, 100) < 30)
			{
				AiWalkToTarget(ptGame, hUnit, hTarget, 7);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
	}
	if (SeedRand(ptSeed, 100) < 20)
	{
		AiStepAside(ptGame, hUnit, 5);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkAttackInSight(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	DWORD dwDir;
	UNIT *hTarget;

	nDist = ptParms->nDist;
	dwDir = (DWORD)ptParms->fTargetInReach;
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
	if (hTarget && nDist < 25)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 50);
}

void __fastcall AiThinkNavi(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	BOOL bClose;
	UNIT *hPlayer;
	AIGENERAL *ptAi;
	int nDist;
	DWORD dwDir;
	UNIT *hTarget;

	if (MonsterAIHasThreats(MONDATA(hUnit)->pptThreats))
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	hPlayer = AiFindNearPlayer(ptGame, hUnit, &bClose);
	if (hPlayer && hPlayer->eType == UNIT_PLAYER && !PlayerIsBusy(hPlayer) && SeedRand(&hUnit->tSeed, 3) && bClose)
	{
		ptAi = ptParms->ptAi;
		if (!ptAi->adwParam[1])
		{
			ptAi->adwParam[1] = 60;
			if (hPlayer->eType == UNIT_PLAYER)
			{
				SUnitSetEvent(hUnit, 17, hPlayer);
				AiStand(ptGame, hUnit, 20);
				return;
			}
		}
		else
		{
			if ((int)ptAi->adwParam[1] < 0)
				ptAi->adwParam[1] = 0;
			if ((int)ptAi->adwParam[1] > 0)
				ptAi->adwParam[1]--;
		}
		AiStand(ptGame, hUnit, 20);
		return;
	}
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
	if (hTarget && nDist < 25)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 50);
}

void __fastcall AiThinkWait(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if (UnitGetPathRoom(hUnit))
		AiStand(ptGame, hUnit, 200);
}

void __fastcall AiThinkGroupMember(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	AICOMMAND *ptCommand;
	BOOL bBroken;
	AICOMMAND tCommand;

	nDist = ptParms->nDist;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand && ptCommand->nCommand == 8)
	{
		AiRemoveFromOwner(hUnit);
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
		AiStand(ptGame, hUnit, 10);
		return;
	}
	{
		bBroken = FALSE;
		AiForEachMinion(hUnit, (DWORD)&bBroken, 0, (PFNAIMINIONFN)AiThinkPatrolOnMinion);
		if (!MonsterTestPrevModeGetHit(hUnit) && !bBroken && nDist >= 20)
		{
			AiStand(ptGame, hUnit, 10);
			return;
		}
		tCommand.nCommand = 8;
		AiCommandMinions(ptGame, hUnit, &tCommand);
	}
	AiRemoveFromOwner(hUnit);
	AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkAttackOrStepAside(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	D2SEED *ptSeed;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach && !ptParms->ptMonStats->bInteract && ptParms->ptMonStats->bModeA1)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, ptParms->hTarget);
		return;
	}
	if (SeedRand(ptSeed, 100) < 20)
	{
		AiStepAside(ptGame, hUnit, 3);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkFleeInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nCmd;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return;
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		nCmd = 1;
		break;
	case UNIT_MONSTER:
		nCmd = 2;
		break;
	case 3:
		nCmd = 4;
		break;
	default:
		return;
	}
	MonsterAISetTargetCmd(hUnit, nCmd, hTarget->dwId);
}

void __fastcall AiThinkFlee(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;
	BOOL bReach;
	int nLimit;
	MONSTATSTXT *ptMonStats;
	int nVel;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	if (!StatsGetState(hUnit, 56))
	{
		AiThinkSet(ptGame, hUnit, ptParms->ptAi, 0);
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1);
		return;
	}
	nLimit = (int)ptAi->adwParam[0];
	if (!nLimit)
		nLimit = 30;
	if (nDist > nLimit)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptMonStats = ptParms->ptMonStats;
	if ((DWORD)ptMonStats->nVelocity > 0)
		nVel = (int)(ptMonStats->Run * 100 / (DWORD)ptMonStats->nVelocity);
	else
		nVel = 0;
	if (nVel < 100)
		nVel = 0;
	else
	{
		nVel -= 100;
		if (nVel > 120)
			nVel = 120;
	}

	if (!ptAi->adwParam[2])
	{
		ptAi->adwParam[2] = 1;
		MonsterAIClearTargetCmd(hUnit);
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		AiSetVelocity(hUnit, 2, nVel, 0);
		if (ptMonStats->bModeRN)
			AiRunAway(ptGame, hUnit, hTarget, 30, FALSE);
		else
			AiWalkAway(ptGame, hUnit, hTarget, 30, FALSE);
		return;
	}
	if (bReach && !ptMonStats->bInteract && ptMonStats->bModeA1)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiSetVelocity(hUnit, 2, nVel, 0);
	if (ptMonStats->bModeRN)
	{
		if (AiRunAway(ptGame, hUnit, hTarget, 30, TRUE))
			return;
	}
	else if (AiWalkAway(ptGame, hUnit, hTarget, 30, TRUE))
		return;
	AiStepAside(ptGame, hUnit, 6);
}

void __fastcall AiThinkChargeUnit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	DWORD dwReach;
	int nParam;
	UNIT *hOther;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hTarget)))
	{
		AiThinkSet(ptGame, hUnit, MONDATA(hUnit)->ptAi, 0);
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1);
		return;
	}
	ptAi = ptParms->ptAi;
	if (!ptAi->adwParam[0])
	{
		ptAi->adwParam[0] = 1;
		AiChargeTarget(ptGame, hUnit, hTarget, 7);
		return;
	}
	dwReach = UnitTestPositionClear(hUnit, hTarget, 0);
	if (dwReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	hOther = AiIdleByParam(ptGame, hUnit, ptParms->ptAi, &nParam, &dwReach);
	if (hOther && dwReach)
	{
		ptAi->adwParam[0] = 0;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hOther);
		return;
	}
	ptAi->adwParam[0] = 1;
	UnitSetTarget(hUnit, hTarget);
	AiChargeTarget(ptGame, hUnit, hTarget, 7);
}

void __fastcall AiThinkSpawnBatchInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi = ptParms->ptAi;

	ptAi->adwParam[0] = (DWORD)ptGame->nFrame;
	ptAi->adwParam[1] = 10;
}

void __fastcall AiThinkSpawnBatch(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int eMode;
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	int nFrame;
	int nClass;
	int nX;
	int nY;
	int nMode;
	GAMEROOM *hRoom;
	UNIT *hSpawn;

	eMode = (int)hUnit->dwMode;
	if (ptParms->nDist > 10)
	{
		if (eMode == 1)
		{
			AiStand(ptGame, hUnit, 5);
			return;
		}
	}
	else if (eMode == 1)
	{
		AiSetModeAtPoint(ptGame, hUnit, 10, 0, 0);
		AiThinkIn(ptGame, hUnit, 20);
		return;
	}
	if (eMode == 10)
	{
		AiSetModeAtPoint(ptGame, hUnit, 11, 0, 0);
		AiThinkIn(ptGame, hUnit, 20);
		return;
	}
	if (eMode != 11)
	{
		AiThinkIn(ptGame, hUnit, 1);
		return;
	}
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (!ptAi->adwParam[1])
	{
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	nFrame = ptGame->nFrame;
	if (ABS(nFrame - (int)ptAi->adwParam[0]) >= ptMonStats->AIParam[1])
	{
		ptAi->adwParam[0] = (DWORD)nFrame;
		MonsterGetSpecialPosition(hUnit, &nClass, &nX, &nY, &nMode, 0, 0);
		hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
		if (hRoom)
		{
			hSpawn = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, (DWORD)nMode, 2, 66);
			if (hSpawn)
			{
				ptAi->adwParam[1]--;
				hSpawn->dwFlags0 |= 67239936;
			}
		}
	}
	AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[1]);
}

void __fastcall AiThinkGroper(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	int nDist;
	BOOL bReach;
	AIGENERAL *ptAi;
	int nLife;
	BOOL bKind3;
	int nVel;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	bReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	nLife = UnitCalcLifePercent(hUnit);
	bKind3 = MonsterTestPrevModeGetHit(hUnit);
	if ((DWORD)ptMonStats->nVelocity > 0)
		nVel = (int)(ptMonStats->Run * 100 / (DWORD)ptMonStats->nVelocity);
	else
		nVel = 0;
	if (nVel < 100)
		nVel = 0;
	else
	{
		nVel -= 100;
		if (nVel > 120)
			nVel = 120;
	}

	if (bKind3)
	{
		ptAi->adwParam[0] = 0;
		if (bReach)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (nDist < 6)
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_FINGERMAGESPIDER, hTarget, 0, 0);
			return;
		}
	}
	if (ptAi->adwParam[0] == 1)
	{
		if (nLife <= ptMonStats->AIParam[2] && SeedRand(&hUnit->tSeed, 100) >= 25 && (int)ptAi->adwParam[1] <= 4)
		{
			if (nDist < 14)
			{
				AiSetVelocity(hUnit, 0, nVel, 0);
				AiWalkAway(ptGame, hUnit, hTarget, 14, FALSE);
				ptAi->adwParam[1]++;
				return;
			}
		}
		else
			ptAi->adwParam[0] = 0;
		AiStand(ptGame, hUnit, 15);
		return;
	}
	if (!AiGetOwner(hUnit) && nLife < ptMonStats->AIParam[3])
	{
		ptAi->adwParam[0] = 1;
		AiWalkAway(ptGame, hUnit, hTarget, 9, FALSE);
		return;
	}
	if (bReach)
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		else
			AiWalkToTargetFast(ptGame, hUnit, hTarget, 5, 0);
		return;
	}
	if (nDist < 6)
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_FINGERMAGESPIDER, hTarget, 0, 0);
			return;
		}
		if (StatsGetState(hTarget, 84))
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		AiStand(ptGame, hUnit, 12);
		return;
	}
	AiWalkToTarget(ptGame, hUnit, hTarget, 7);
}

void __fastcall AiThinkCorpulent(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	BOOL bReach;
	UNIT *hTarget;
	GAMEROOM *hRoom;
	int nX;
	int nY;
	UNITFINDDATA tFind;
	UNITFINDARGS tArgs;
	int nPick;
	UNIT *hFound;
	int i;
	D2SEED *ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	bReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	UnitCalcLifePercent(hUnit);
	MonsterTestPrevModeGetHit(hUnit);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	if (!ptAi->adwParam[0])
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.nY = nY;
		tArgs.nX = nX;
		tArgs.dwFlags = 1411;
		tArgs.nDistance = 2;
		UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, 2, (DWORD)AiThinkTestSoft, &tArgs);
		UnitFindsFindUnits(&tFind);
		if (tFind.nNumUnits)
			nPick = (int)SeedRand(ptSeed, tFind.nNumUnits);
		else
			nPick = 0;
		hFound = tFind.phUnitsArray[nPick];
		UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
		if (hFound && SeedRand(ptSeed, 100) < 20)
		{
			AiWalkToTargetStep(ptGame, hUnit, hFound, 1);
			ptAi->adwParam[0] = 2;
			ptAi->adwParam[1] = hFound->dwId;
			return;
		}
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[4] && (!ptAi->adwParam[0] || ptAi->adwParam[0] == 1))
	{
		ptAi->adwParam[0] = 1;
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.nX = nX;
		tArgs.nY = nY;
		tArgs.dwFlags = 1411;
		tArgs.nDistance = 24;
		UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, 24, (DWORD)AiThinkTestSoft, &tArgs);
		UnitFindsFindUnits(&tFind);
		if (tFind.nNumUnits)
			nPick = (int)SeedRand(ptSeed, tFind.nNumUnits);
		else
			nPick = 0;
		hFound = tFind.phUnitsArray[nPick];
		if (hFound)
		{
			AiWalkToTargetStep(ptGame, hUnit, hFound, 1);
			ptAi->adwParam[0] = 2;
			ptAi->adwParam[1] = hFound->dwId;
		}
		else
		{
			ptAi->adwParam[0] = 0;
			AiStepAside(ptGame, hUnit, 8);
		}
		UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
		return;
	}
	if (ptAi->adwParam[0] == 2)
	{
		hFound = SUnitFind(ptGame, UNIT_MONSTER, ptAi->adwParam[1]);
		if (hFound)
		{
			if ((DWORD)AiThinkDistance(hUnit, hFound) > 2)
			{
				if ((int)ptAi->adwParam[1] < 6)
				{
					AiWalkToTargetStep(ptGame, hUnit, hFound, 1);
					ptAi->adwParam[1]++;
					return;
				}
				ptAi->adwParam[1] = 0;
				ptAi->adwParam[0] = 0;
				AiStepAside(ptGame, hUnit, 8);
				return;
			}
			ptAi->adwParam[0] = 3;
			AiStand(ptGame, hUnit, 8);
			return;
		}
		ptAi->adwParam[0] = 0;
		AiStepAside(ptGame, hUnit, 8);
		return;
	}
	if (ptAi->adwParam[0] == 3)
	{
		hFound = SUnitFind(ptGame, UNIT_MONSTER, ptAi->adwParam[1]);
		if (hFound && hFound->dwMode == MONMODE_DEAD)
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_REGURGITATOREAT, hFound, 0, 0);
			ptAi->adwParam[0] = 4;
			return;
		}
		ptAi->adwParam[0] = 0;
		AiStepAside(ptGame, hUnit, 8);
		return;
	}
	if (!ptAi->adwParam[0] && bReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (ptAi->adwParam[0] == 4)
	{
		if (!bReach)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			ptAi->adwParam[0] = 5;
			return;
		}
		AiWalkAway(ptGame, hUnit, hTarget, 8, TRUE);
		return;
	}
	if (ptAi->adwParam[0] == 5)
	{
		AiWalkAway(ptGame, hUnit, hTarget, 16, TRUE);
		ptAi->adwParam[0] = 0;
		return;
	}
	if (!bReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	ptAi->adwParam[0] = 0;
	AiStand(ptGame, hUnit, 8);
}

BOOL __fastcall AiThinkTestSoft(UNIT *hUnit, DWORD dwArgs)
{
	if (hUnit->eType == UNIT_MONSTER && MonsterUnitTestFieldC(hUnit) && ((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->bSoft)
		return TRUE;
	return FALSE;
}

void __fastcall AiThinkMephisto(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	BOOL bReach;
	UNIT *hTarget;
	int nLife;
	int nHurt;
	AIGENERAL *ptAi;
	DWORD eTurn;
	int nDraw;
	BOOL bFlee;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	bReach = ptParms->fTargetInReach;
	hTarget = ptParms->hTarget;
	nLife = UnitCalcLifePercent(hUnit);
	nHurt = (100 - nLife) / 5;
	if (nHurt < 0)
		nHurt = 0;
	ptAi = ptParms->ptAi;
	eTurn = ptAi->adwParam[2];
	if (bReach)
	{
		if (SeedRand(ptSeed, 100) > 10)
			eTurn = 3;
		else
		{
			eTurn = 2;
			ptAi->adwParam[0] = SeedRand(ptSeed, 3) + 3;
		}
	}
	else if (nDist > 20)
		eTurn = 4;
	else if (!eTurn)
	{
		bFlee = nLife <= 20 && nDist < 5 && SeedRand(ptSeed, 100) < 40;
		if (!bFlee && SeedRand(ptSeed, 100) >= (DWORD)(nHurt + 50))
			eTurn = 5;
		else if (bFlee)
			eTurn = 1;
		else
		{
			eTurn = 2;
			ptAi->adwParam[0] = SeedRand(ptSeed, 3) + 3;
		}
	}
	switch (eTurn)
	{
	case 0:
		eTurn = 4;
		AiStand(ptGame, hUnit, 5);
		break;
	case 1:
		eTurn = 0;
		AiSetVelocity(hUnit, 0, 50, 0);
		if (AiWalkAway(ptGame, hUnit, hTarget, 8, TRUE))
			break;
		if (bReach)
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, SKILL_PRIMEPOISONNOVA, hTarget, 0, 0);
			break;
		}
	case 2:
		if (!--ptAi->adwParam[0])
			eTurn = 0;
		if (ptAi->adwParam[1])
		{
			ptAi->adwParam[1]++;
			nDraw = (int)SeedRand(ptSeed, 100);
			if (nDraw < 33)
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, SKILL_PRIMEBOLT, hTarget, 0, 0);
			else if (nDraw < 66)
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, SKILL_PRIMELIGHTNING, hTarget, 0, 0);
			else
			{
				SkillsSetLevel(hUnit, SKILL_MISSILESKILL1, 276, 0);
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, SKILL_MISSILESKILL1, hTarget, 0, 0);
			}
			if (SeedRand(ptSeed, 100) < (DWORD)(50 - nHurt))
			{
				ptAi->adwParam[2] = eTurn;
				ptAi->adwParam[1] = 0;
				return;
			}
			break;
		}
		ptAi->adwParam[1] = 2;
		if (!AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, TRUE))
			AiStepAside(ptGame, hUnit, 12);
		break;
	case 3:
		eTurn = 0;
		if (SeedRand(ptSeed, 100) < (DWORD)(nHurt + 80))
		{
			if (SeedRand(ptSeed, 100) < (DWORD)(80 - nHurt))
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				break;
			}
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, SKILL_PRIMEPOISONNOVA, hTarget, 0, 0);
			break;
		}
		AiSetVelocity(hUnit, 0, 50, 0);
		if (!AiWalkToTargetFast(ptGame, hUnit, hTarget, 3, TRUE))
			AiStepAside(ptGame, hUnit, 12);
		break;
	case 4:
		eTurn = 0;
		AiSetVelocity(hUnit, 0, 50, 0);
		if (!AiWalkAround(ptGame, hUnit, hTarget, 6))
		{
			EventRemoveByType(ptGame, hUnit, 2);
			if (!AiWalkToDistance(ptGame, hUnit, hTarget, 12, 6))
				AiStepAside(ptGame, hUnit, 12);
		}
		break;
	default:
		eTurn = 0;
		if (SeedRand(ptSeed, 100) < 65)
		{
			if (SeedRand(ptSeed, 100) >= 65 && nDist <= 5)
			{
				AiSetVelocity(hUnit, 0, 0, 4);
				AiWalkToTarget(ptGame, hUnit, hTarget, 7);
			}
			else
				AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, 0);
		}
		else
			AiStand(ptGame, hUnit, 10);
		break;
	}
	ptAi->adwParam[2] = eTurn;
}

void __fastcall AiThinkDiabloOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{

	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	DWORD dwY;
	DWORD dwX;
	AICOMMAND tCommand;

	ptAi = ptParms->ptAi;
	dwY = 0;
	dwX = 0;
	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (ptCommand)
	{
		dwX = ptCommand->dwArg1;
		dwY = ptCommand->dwArg2;
	}
	if (StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, 0);
	AiThinkSet(ptGame, hUnit, ptParms->ptAi, ptAi->nThinkKind);
	if (!AiFindCommand(hUnit, 10, FALSE) && dwX && dwY)
	{
		tCommand.nCommand = 10;
		tCommand.dwArg1 = dwX;
		tCommand.dwArg2 = dwY;
		AiPushCommand(ptGame, hUnit, &tCommand); }
	AiStand(ptGame, hUnit, 1);
}

typedef BOOL(__fastcall *PFNAICULL)(UNIT *hUnit, UNIT *hTarget);
BOOL __fastcall AiThinkFoeInRange(UNIT *hUnit, UNIT *hTarget);
UNIT *__fastcall AiThinkFindFoe(GAME *ptGame, UNIT *hUnit, int *pnBest, int *pnCount, AICOMMAND *ptCommand, PFNAICULL pfnCull);

void __fastcall AiThinkDiablo(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	UNIT *hBest;
	int nBest;
	int nCount;
	AIGENERAL *ptAi;
	int eCmd;
	BOOL bDone;
	int nWalkX;
	int nWalkY;
	int nCmdX;
	int nCmdY;
	int nPointDist;
	int nSignX;
	int nSignY;
	DWORD dwPortal;
	int nDelay;

	ptCommand = AiFindCommand(hUnit, 10, FALSE);
	if (!ptCommand)
	{
		tCommand.nCommand = 10;
		tCommand.dwArg1 = UnitGetX(hUnit);
		tCommand.dwArg2 = UnitGetY(hUnit);
		AiPushCommand(ptGame, hUnit, &tCommand);
		ptCommand = AiFindCommand(hUnit, 10, FALSE);
	}
	hBest = AiThinkFindFoe(ptGame, hUnit, &nBest, &nCount, ptCommand, AiThinkFoeInRange);
	ptAi = ptParms->ptAi;
	eCmd = AiThinkRollCommand(ptAi, hUnit, hBest, nBest, nCount, ptCommand);
	bDone = TRUE;
	switch (eCmd)
	{
	case 1:
		AiSetVelocity(hUnit, 0, 20, 0);
		nWalkY = (int)UnitGetY(hBest);
		AiWalkToPoint(ptGame, hUnit, (int)UnitGetX(hBest), nWalkY);
		break;
	case 2:
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hBest);
		break;
	case 3:
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hBest);
		break;
	case 4:
		AiSetModeOnTarget(ptGame, hUnit, 11, hBest);
		break;
	case 5:
		if (StatsGetState(hUnit, 12))
		{
			StatsUnitSetActiveStateBit(hUnit, 12, 0);
			AiStand(ptGame, hUnit, 2);
			break;
		}
		bDone = FALSE;
		AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_DIABLIGHT, hBest, 0, 0);
		break;
	case 6:
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_DIABFIRE, hBest, 0, 0);
		break;
	case 7:
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL2, SKILL_DIABCOLD, hBest, 0, 0);
		break;
	case 8:
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_DIABWALL, hBest, 0, 0);
		break;
	case 13:
		AiUseSkillInMode(ptGame, hUnit, 10, SKILL_PRIMEFIREWALL, hBest, 0, 0);
		break;
	case 9:
		AiUseSkillInMode(ptGame, hUnit, 10, SKILL_DIABPRISON, hBest, 0, 0);
		break;
	case 10:
		AiUseSkill(ptGame, hUnit, SKILL_DIABRUN, hBest, 0, 0);
		break;
	case 12:
		AiWalkToTargetFast(ptGame, hUnit, hBest, 4, 0);
		break;
	case 14:
		AiSetVelocity(hUnit, 0, 50, 100);
		if (AiWalkToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2))
			break;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		nWalkX = (int)UnitGetX(hUnit);
		nWalkY = (int)UnitGetY(hUnit);
		nCmdX = (int)ptCommand->dwArg1;
		nCmdY = (int)ptCommand->dwArg2;
		nPointDist = AiThinkPointDistance(hUnit, nCmdX, nCmdY);
		nSignY = 0;
		nSignX = 0;
		if (nWalkX < nCmdX)
			nSignX = -1;
		if (nWalkX > nCmdX)
			nSignX = 1;
		if (nWalkY < nCmdY)
			nSignY = -1;
		if (nWalkY > nCmdY)
			nSignY = 1;
		AiSetVelocity(hUnit, 0, 50, 100);
		if (AiWalkToPoint(ptGame, hUnit, (nPointDist >> 1) * nSignX + nCmdX, (nPointDist >> 1) * nSignY + nCmdY))
			break;
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		AiUseSkillInMode(ptGame, hUnit, 10, SKILL_PRIMEFIREWALL, hBest, 0, 0);
		break;
	case 15:
		if (hBest->eType != UNIT_PLAYER)
		{
			AiStand(ptGame, hUnit, 3);
			break;
		}
		dwPortal = PlayerGetPortalId(hBest);
		SUnitFind(ptGame, 2, dwPortal);
		AiUseSkillInMode(ptGame, hUnit, 10, SKILL_DIABPRISON, NULL, (int)dwPortal, 2);
		break;
	case 16:
		AiSetVelocity(hUnit, 0, 20, 0);
		AiStepAside(ptGame, hUnit, 5);
		break;
	default:
		nDelay = 12;
		switch (ptGame->bDifficultyLevel)
		{
		case 1:
			nDelay = 8;
			break;
		case 2:
			nDelay = 4;
			break;
		}
		AiStand(ptGame, hUnit, nDelay);
		break;
	}
	if (bDone)
		ptAi->adwParam[0] = 0;
	else
		ptAi->adwParam[0] = (DWORD)eCmd;
}

static __inline int AiThinkOffsetDistance(UNIT *hUnit, int nX, int nY)
{
	int nDX;
	int nDY;

	nDX = (int)UnitGetX(hUnit) - nX;
	nDY = (int)UnitGetY(hUnit) - nY;
	nDX = ABS(nDX);
	nDY = ABS(nDY);
	if (nDX > nDY)
		return (nDY + nDX * 2) >> 1;
	else
		return (nDX + nDY * 2) >> 1;
}

BOOL __fastcall AiThinkFoeInRange(UNIT *hUnit, UNIT *hTarget)
{
#line 11362
	D2ASSERT(hUnit);
	D2ASSERT(hTarget);
	if (hUnit->bAct != hTarget->bAct)
		return FALSE;
	return (DWORD)AiThinkOffsetDistance(hTarget, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit)) < 55;
}

UNIT *__fastcall AiThinkFindFoe(GAME *ptGame, UNIT *hUnit, int *pnBest, int *pnCount, AICOMMAND *ptCommand, PFNAICULL pfnCull)
{
	TARGET *ptTargetNode;
	TARGET **pptList;
	UNIT *hOther;
	UNIT *hBest;
	int nBest;
	int nCount;
	UNIT *hBest2;
	int nBest2;
	int nX;
	int nY;
	int nScore;
	int i;
	BYTE bAct;
	PATH *ptPath;

#line 11376
	D2ASSERT(pfnCull);
	UnitGetPathRoom(hUnit);
	hBest = NULL;
	nCount = 0;
	nBest = 0;
	pptList = ptGame->aptTargetList;
	ptTargetNode = *pptList;
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	bAct = hUnit->bAct;
	for (i = 0; i < 8; ptTargetNode = *++pptList, i++)
	{
		if (!ptTargetNode)
			continue;
		hOther = ptTargetNode->hUnit;
#line 11403
		D2ASSERT(UnitGetType (ptTargetNode->hUnit) == UNIT_PLAYER);
		if (!pfnCull(hUnit, hOther))
			continue;
		if (hOther->dwMode == 17 || !hOther->dwMode)
			nScore = 0;
		else
			nScore = AiThinkCalcFoeScore(hUnit, hOther, ptCommand);
		for (;;)
		{
			if (nBest < nScore)
			{
				nBest = nScore;
				hBest = hOther;
			}
			nCount++;
			ptTargetNode = ptTargetNode->ptNext;
			if (!ptTargetNode)
				break;
			hOther = ptTargetNode->hUnit;
			nScore = AiThinkCalcFoeScore(hUnit, hOther, ptCommand);
		}
	}
	for (; ptTargetNode; ptTargetNode = ptTargetNode->ptNext)
	{
		hOther = ptTargetNode->hUnit;
		if (bAct != hOther->bAct)
			continue;
		nScore = AiThinkCalcFoeScore(hUnit, hOther, ptCommand);
		if (nBest < nScore)
		{
			nBest = nScore;
			hBest = hOther;
		}
		nCount++;
	}
	ptTargetNode = pptList[1];
	hBest2 = NULL;
	nBest2 = 0;
	for (; ptTargetNode; ptTargetNode = ptTargetNode->ptNext)
	{
		hOther = ptTargetNode->hUnit;
		if (bAct != hOther->bAct)
			continue;
		nScore = AiThinkCalcFoeScore(hUnit, hOther, ptCommand);
		if (nBest2 < nScore)
		{
			nBest2 = nScore;
			hBest2 = hOther;
		}
	}
	if (hBest2)
	{
		if (AiThinkOffsetDistance(hBest2, nX, nY) < 5 && !UnitTestPositionClear(hUnit, hBest, 0))
		{
			ptPath = (PATH *)hUnit->ptPath;
			PathSetTarget(ptPath, hBest);
			PathSetType(ptPath, 2);
			PathCompute(ptPath, hUnit, 0);
			if (!PathGetStepCount(ptPath))
			{
				hBest = hBest2;
				nBest = nBest2;
			}
		}
	}
	*pnCount = nCount;
	*pnBest = nBest;
	return hBest;
}

int __fastcall AiThinkCalcFoeScore(UNIT *hUnit, UNIT *hOther, AICOMMAND *ptCommand)
{
	BOOL bReach;
	int nPlace;
	int nStat24;
	int nStat27;
	int nStat29;
	int nStat25;
	int nStat2b;
	int nAttack;
	int nStat16;
	int nStat31;
	int nStat33;
	int nStat35;
	int nStat37;
	int nDefence;
	int nState;
	int nLow;
	SKILL *hSkill;
	int nLevelL;
	int nLevelR;
	BYTE bRankL;
	BYTE bRankR;
	int nSkills;
	int nLine;
	int nClass;
	int nScore;

	bReach = UnitTestPositionClear(hUnit, hOther, 0);
	nPlace = 0;
	if (ptCommand && AiThinkEdgeDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) > 85 && AiThinkEdgeDistance(hOther, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) < 85)
		nPlace = 100;
	nStat24 = StatsUnitGetValue(hOther, 36);
	nStat27 = StatsUnitGetValue(hOther, 39);
	nStat29 = StatsUnitGetValue(hOther, 41);
	nStat25 = StatsUnitGetValue(hOther, 37);
	if (!bReach)
		nStat2b = 0;
	else
		nStat2b = StatsUnitGetValue(hOther, 43);
	nAttack = (nStat2b + (nStat24 + nStat25 * 2) * 4 + nStat29 + nStat27) / 15;
	nStat16 = StatsUnitGetValue(hOther, 22);
	nStat31 = StatsUnitGetValue(hOther, 49);
	nStat33 = StatsUnitGetValue(hOther, 51);
	nStat35 = StatsUnitGetValue(hOther, 53);
	nStat37 = StatsUnitGetValue(hOther, 55);
	nDefence = ((StatsUnitGetValue(hOther, 58) >> 8) + nStat37 + nStat35 + nStat33 + nStat31 + nStat16) / 2;
	if (StatsGetState(hOther, 11))
		nState = 100;
	else
		nState = 0;
	if ((int)UnitCalcLifePercent(hOther) < 20)
		nLow = 100;
	else
		nLow = 0;
	nLevelL = nLevelR = 0;
	bRankL = bRankR = 0;
	hSkill = (SKILL *)UnitGetLeftSkill(hOther);
	if (hSkill)
	{
		nLevelL = (int)SkillsCalcNodeLevel(hOther, hSkill, 1);
		bRankL = ((SKILLSTXT *)DataTblsGetSkill(SkillsGetNodeType(hSkill)))->AttackRank;
	}
	hSkill = (SKILL *)UnitGetRightSkill(hOther);
	if (hSkill)
	{
		nLevelR = (int)SkillsCalcNodeLevel(hOther, hSkill, 1);
		bRankR = ((SKILLSTXT *)DataTblsGetSkill(SkillsGetNodeType(hSkill)))->AttackRank;
	}
	nSkills = (bRankR * nLevelR + bRankL * nLevelL) / 4;
	nLine = 0;
	if (bReach)
		nLine = 100;
	else if (UnitLineClear(hUnit, hOther))
		nLine = 75;
	if (StatsUnitGetAlignment(hOther) == 1 && hOther->eType == UNIT_MONSTER)
	{
		nClass = (int)MonsterUnitGetTypeLocalIndex(hOther);
		if (nClass >= 340 && nClass <= 343)
			return 0;
	}
	nScore = ((nPlace + nLine) * 5 + nAttack + (nSkills + nState * 2 + nDefence) * 2 + nLow * 3) / 22;
	if (!nScore)
		nScore = 1;
	return nScore;
}

__inline int __fastcall AiThinkRollCommand(AIGENERAL *ptAi, UNIT *hUnit, UNIT *hBest, int nBest, int nCount, AICOMMAND *ptCommand)
{
	GAME *ptGame;
	UNIT *hPortal;
	BOOL bPortalNear;
	BOOL bSkill;
	SKILL *hSkill;
	DWORD dwNodeType;
	BOOL bFar;
	BOOL bVeryFar;
	int nDist;
	BOOL bReach;
	BOOL bLine;
	int nStat27;
	int nStat29;
	D2SEED *ptSeed;
	BOOL bDone;
	int anWeight[17];
	MONSTERSCALE tScale;
	int nTotal;
	int nPick;
	int *pnWeight;
	int i;

	if (ptAi->adwParam[0])
		return (int)ptAi->adwParam[0];
	if (!hBest)
	{
		if (CollisnTestPatternAny((GAMEROOM *)UnitGetPathRoom(hUnit), UnitGetX(hUnit), UnitGetY(hUnit), 2, 64))
			return 16;
		return SeedRand(&hUnit->tSeed, 1000) < 1 ? 4 : 11;
	}
	ptGame = SUnitGetGame(hBest);
	if (!ptGame)
		ptGame = SUnitGetGame(hUnit);
	hPortal = NULL;
	bPortalNear = FALSE;
	if (hBest->eType == UNIT_PLAYER)
	{
		hPortal = SUnitFind(ptGame, 2, PlayerGetPortalId(hBest));
		if (hPortal && DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPortal)) == 108 && (DWORD)UnitUtilGetDistance(hPortal, ptCommand->dwArg1, ptCommand->dwArg2) < 85)
			bPortalNear = TRUE;
	}
	bSkill = FALSE;
	hSkill = (SKILL *)UnitGetLeftSkill(hBest);
	if (hSkill)
	{
		dwNodeType = SkillsGetNodeType(hSkill);
		if (dwNodeType == 59 || dwNodeType == 56)
			bSkill = TRUE;
		if (dwNodeType == 51)
		{
			if ((int)SkillsCalcNodeLevel(hBest, hSkill, 1) > 3)
				bSkill = TRUE;
		}
		else if (dwNodeType == 27 && (int)SkillsCalcNodeLevel(hBest, hSkill, 1) > 7)
			bSkill = TRUE;
	}
	hSkill = (SKILL *)UnitGetRightSkill(hBest);
	if (hSkill)
	{
		dwNodeType = SkillsGetNodeType(hSkill);
		if (dwNodeType == 59 || dwNodeType == 56)
			bSkill = TRUE;
		if (dwNodeType == 51)
		{
			if ((int)SkillsCalcNodeLevel(hBest, hSkill, 1) > 3)
				bSkill = TRUE;
		}
		else if (dwNodeType == 27 && (int)SkillsCalcNodeLevel(hBest, hSkill, 1) > 7)
			bSkill = TRUE;
	}
	bVeryFar = FALSE;
	bFar = FALSE;
	if (ptCommand)
	{
		nDist = AiThinkEdgeDistance(hBest, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2);
		if (nDist > 85)
			bFar = TRUE;
		if (nDist > 105)
			bVeryFar = TRUE;
	}
	bReach = UnitTestPositionClear(hUnit, hBest, 0);
	bLine = UnitLineClear(hUnit, hBest);
	nStat27 = StatsUnitGetValue(hBest, 39);
	nStat29 = StatsUnitGetValue(hBest, 41);
	ptSeed = &hUnit->tSeed;
	bDone = FALSE;
	if (bReach)
	{
		int anSet[17] = { 0, 0, 40, 70, 0, 40, 24, 40, 15, 0, 0, 0, 0, 0, 0, 0, 0 };

		memcpy(anWeight, anSet, sizeof(anWeight));
		if ((int)UnitCalcLifePercent(hBest) < 20)
			anWeight[2] = 50;
		if (StatsGetState(hBest, 11))
		{
			anWeight[7] = 0;
			anWeight[8] = 0;
		}
		if (nStat27 > nStat29)
			anWeight[6] -= 10;
		if (nStat27 < nStat29)
			anWeight[6] += 10;
		if (!bLine)
		{
			anWeight[5] = 0;
			anWeight[6] = 0;
		}
		if (bPortalNear)
			anWeight[15] = 10;
		bDone = TRUE;
	}
	if (!bLine)
	{
		if (!bDone)
		{
			int anSet[17] = { 0, 0, 0, 0, 5, 0, 25, 0, 25, 40, 0, 0, 25, 0, 0, 0, 0 };

			memcpy(anWeight, anSet, sizeof(anWeight));
			if (nCount < 2)
			{
				anWeight[6] = 0;
				anWeight[1] = 25;
				anWeight[8] -= 5;
				anWeight[9] = 0;
			}
			if (bSkill && !bFar)
				anWeight[13] = 15;
			else if (bSkill || bFar)
			{
				anWeight[13] = 25;
				anWeight[1] = 0;
				anWeight[12] = 15;
				if (!anWeight[9])
					anWeight[9] = 20;
				if (nCount < 2)
					anWeight[9] -= 5;
			}
			if (bVeryFar)
				anWeight[14] = 60;
			if (bPortalNear)
				anWeight[15] = 20;
		}
	}
	else if (!bDone)
	{
		int anSet[17] = { 0, 0, 0, 0, 0, 25, 25, 0, 15, 20, 10, 0, 20, 0, 0, 0, 0 };

		memcpy(anWeight, anSet, sizeof(anWeight));
		if ((DWORD)AiThinkDistance(hUnit, hBest) > 25)
		{
			anWeight[10] = 20;
			anWeight[5] = 0;
			anWeight[8] -= 5;
		}
		if (nStat27 > nStat29)
		{
			anWeight[6] -= 10;
			anWeight[8] -= 10;
		}
		if (nStat27 < nStat29)
		{
			anWeight[6] += 10;
			anWeight[8] += 10;
		}
		if (nCount < 2)
			anWeight[6] -= 10;
		if (nCount > 3)
			anWeight[6] += 5;
		if ((DWORD)nBest > 60)
			anWeight[9] += 10;
		MonsterGetScale(&tScale, ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), hUnit);
		if (nCount < 2 && tScale.nDifficulty < 2)
			anWeight[9] = 0;
		if (bSkill && !bFar)
		{
			anWeight[10] = 30;
			anWeight[13] = 15;
			anWeight[6] += 10;
		}
		else if (bSkill || bFar)
		{
			anWeight[1] = 0;
			anWeight[12] = 10;
			anWeight[10] = 0;
			anWeight[13] = 15;
			if (!anWeight[9])
				anWeight[9] = 10;
		}
		if (bVeryFar)
		{
			anWeight[9] = 20;
			anWeight[14] = 60;
		}
		if (bPortalNear)
			anWeight[15] = 15;
	}
	if (MonsterCanUseSkill(ptGame, hUnit, 199, hBest, 0, 0))
		anWeight[9] = 0;
	if (anWeight[15] && hPortal && !MonsterCanUseSkill(ptGame, hUnit, 199, hPortal, 0, 0))
		anWeight[15] = 0;
	pnWeight = anWeight;
	nTotal = 0;
	for (i = 0; i < 17; i++)
		nTotal += *pnWeight++;
	if (nTotal)
		nPick = (int)SeedRand(ptSeed, nTotal);
	else
		nPick = 0;
	nTotal = 0;
	for (pnWeight = anWeight, i = 0; i < 17; pnWeight++, i++)
	{
		nTotal += *pnWeight;
		if (nPick < nTotal)
			return i;
	}
	return 11;
}

void __fastcall AiThinkStandUntilExpiredInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;

	ptAi = ptParms->ptAi;
	ptAi->adwParam[0] = SkillsGetTypeParamTwo(SKILL_BONE_WALL) + ptGame->nFrame;
}

void __fastcall AiThinkStandUntilExpired(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if ((int)ptParms->ptAi->adwParam[0] < ptGame->nFrame)
	{
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkStandOrSkillMode(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if (SeedRand(&hUnit->tSeed, 100) < 20)
	{
		AiSetModeAtPoint(ptGame, hUnit, MONMODE_SKILL1, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, 30);
}

void __fastcall AiThinkSucker(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2] || !ptAi->adwParam[1])
		{
			ptAi->adwParam[1]++;
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
			{
				AiUseSkill(ptGame, hUnit, SKILL_MOSQUITO, hTarget, 0, 0);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		if (SeedRand(ptSeed, 100) > 20)
		{
			AiStand(ptGame, hUnit, 15);
			return;
		}
		ptAi->adwParam[0] = 2;
		ptAi->adwParam[1] = 0;
	}
	if (ptAi->adwParam[0] == 0)
	{
		AiSetVelocity(hUnit, 13, 100, 0);
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	if (ptAi->adwParam[0] == 1)
	{
		AiSetVelocity(hUnit, 0, 50, 0);
		AiStepAside(ptGame, hUnit, 4);
		if ((int)++ptAi->adwParam[1] > 5)
		{
			ptAi->adwParam[0] = 0;
			ptAi->adwParam[1] = 0;
		}
		return;
	}
	if (ptAi->adwParam[0] == 2)
	{
		AiSetVelocity(hUnit, 2, 100, 0);
		AiWalkAway(ptGame, hUnit, hTarget, 10, TRUE);
		ptAi->adwParam[0] = 1;
		ptAi->adwParam[1] = 0;
		return;
	}
	ptAi->adwParam[0] = 0;
	ptAi->adwParam[1] = 0;
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkHydra(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;

	if ((int)ptParms->ptAi->adwParam[0] < ptGame->nFrame)
	{
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	hTarget = ptParms->hTarget;
	if (hTarget && ptParms->nDist < 25 && SeedRand(&hUnit->tSeed, 100) < 60)
	{
		SkillsSetLevel(hUnit, SKILL_HIREABLEMISSILE, 247, 0);
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_HIREABLEMISSILE, hTarget, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkTrapFireBolt(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget = ptParms->hTarget;
	int nDist = ptParms->nDist;
	AIGENERAL *ptAi;
	if (!hTarget) {
		hUnit->dwFlags0 |= 131072;
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	ptAi = ptParms->ptAi;
	if (nDist < 20 && ptAi->adwParam[1] != 1) {
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		ptAi->adwParam[1]++;
		return;
	}
	hUnit->dwFlags0 |= 131072;
	AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
}

void __fastcall AiThinkTrapPoison(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	if (!hTarget)
	{
		hUnit->dwFlags0 |= 131072;
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	if (nDist < 20)
	{
		ptAi = ptParms->ptAi;
		if (ptAi->adwParam[1] == 1)
		{
			hUnit->dwFlags0 |= 131072;
			AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
			return;
		}
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_PRIMEPOISONNOVA, hTarget, 0, 0);
		ptAi->adwParam[1]++;
		return;
	}
	hUnit->dwFlags0 |= 131072;
	AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
	AiStand(ptGame, hUnit, 40);
}

void __fastcall AiThinkTrapNova(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	if (!hTarget)
	{
		hUnit->dwFlags0 |= 131072;
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	if (nDist < 20)
	{
		ptAi = ptParms->ptAi;
		if (ptAi->adwParam[1] == 1)
		{
			hUnit->dwFlags0 |= 131072;
			AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
			return;
		}
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_NOVA, hTarget, 0, 0);
		ptAi->adwParam[1]++;
		return;
	}
	hUnit->dwFlags0 |= 131072;
	AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
	AiStand(ptGame, hUnit, 40);
}

void __fastcall AiThinkTrapAlignedX(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	GAMECOORD tPos;
	GAMECOORD tTargetPos;
	int nLevel;
	MONREGION *ptRegion;

	hTarget = ptParms->hTarget;
	if (ptParms->nDist >= 15 || ptParms->nDist <= 5)
	{
		AiStand(ptGame, hUnit, 40);
		return;
	}
	UnitGetPosition(hUnit, &tPos);
	UnitGetPosition(hTarget, &tTargetPos);
	if (ABS((int)tPos.dwX - (int)tTargetPos.dwX) > 2 || ptGame->nFrame - (int)ptParms->ptAi->adwParam[2] <= 0)
	{
		AiStand(ptGame, hUnit, 30);
		return;
	}
	ptParms->ptAi->adwParam[2] = ptGame->nFrame + 30;
	nLevel = (int)DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hUnit));
	ptRegion = (MONREGION *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, nLevel);
	if (ptRegion->nTrapRoll < 0)
	{
		if (nLevel < 40)
			ptRegion->nTrapRoll = 0;
		else
			ptRegion->nTrapRoll = SeedBetween(&hUnit->tSeed, 0, 3);
	}
	switch (ptRegion->nTrapRoll)
	{
	case 1:
		ptParms->ptAi->adwParam[2] = ptGame->nFrame + 200;
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_POISONBALLTRAP, hTarget, 0, 0);
		return;
	}
	AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
}

void __fastcall AiThinkTrapAlignedY(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	GAMECOORD tPos;
	GAMECOORD tTargetPos;
	int nLevel;
	MONREGION *ptRegion;

	hTarget = ptParms->hTarget;
	if (ptParms->nDist >= 15 || ptParms->nDist <= 5)
	{
		AiStand(ptGame, hUnit, 40);
		return;
	}
	UnitGetPosition(hUnit, &tPos);
	UnitGetPosition(hTarget, &tTargetPos);
	if (ABS((int)tPos.dwY - (int)tTargetPos.dwY) > 2 || ptGame->nFrame - (int)ptParms->ptAi->adwParam[2] <= 0)
	{
		AiStand(ptGame, hUnit, 30);
		return;
	}
	ptParms->ptAi->adwParam[2] = ptGame->nFrame + 30;
	nLevel = (int)DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hUnit));
	ptRegion = (MONREGION *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, nLevel);
	if (ptRegion->nTrapRoll < 0)
	{
		if (nLevel < 40)
			ptRegion->nTrapRoll = 0;
		else
			ptRegion->nTrapRoll = SeedBetween(&hUnit->tSeed, 0, 3);
	}
	switch (ptRegion->nTrapRoll)
	{
	case 1:
		ptParms->ptAi->adwParam[2] = ptGame->nFrame + 200;
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, SKILL_POISONBALLTRAP, hTarget, 0, 0);
		return;
	}
	AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
}

void __fastcall AiThinkPillar(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;

	hTarget = ptParms->hTarget;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(&hUnit->tSeed, 100) < 70)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 20);
		return;
	}
	AiStand(ptGame, hUnit, 40);
}

void __fastcall AiThinkTrappedSoul(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;
	BOOL bReach;
	GAMECOORD tPos;
	GAMECOORD tTargetPos;

	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	nDist = ptParms->nDist;
	bReach = ptParms->fTargetInReach;
	hUnit->dwFlags0 |= 131072;
	UnitGetPosition(hUnit, &tPos);
	if (!hTarget || nDist >= 5)
	{
		if (ptAi->adwParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 15);
		return;
	}
	if (!ptAi->adwParam[0])
	{
		ptAi->adwParam[0] = 1;
		ptAi->adwParam[1] = (DWORD)ptGame->nFrame;
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, hTarget);
		return;
	}
	if (!bReach || ptGame->nFrame <= (int)ptAi->adwParam[1])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
		return;
	}
	UnitGetPosition(hTarget, &tTargetPos);
	if (tPos.dwX >= tTargetPos.dwX && tPos.dwY <= tTargetPos.dwY)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		ptAi->adwParam[1] = (DWORD)(ptGame->nFrame + 35);
		return;
	}
	if (tPos.dwX <= tTargetPos.dwX && tPos.dwY >= tTargetPos.dwY)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		ptAi->adwParam[1] = (DWORD)(ptGame->nFrame + 35);
		return;
	}
	AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
	ptAi->adwParam[1] = (DWORD)(ptGame->nFrame + 5);
}

void __fastcall AiThinkIzual(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;
	BOOL bReach;
	MONSTATSTXT *ptMonStats;
	int nX;
	int nY;
	D2SEED *ptSeed;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	bReach = ptParms->fTargetInReach;
	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	if (!ptAi->adwParam[0])
	{
		ptAi->adwParam[0] = 1;
		A4Q1MonsterSeen(ptGame);
	}
	if (bReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 16);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 7);
		return;
	}
	nX = (int)UnitGetX(hTarget);
	nY = (int)UnitGetY(hTarget);
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2] && nDist < 10)
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_CAST, SKILL_FROST_NOVA, hTarget, nX, nY);
		AiThinkIn(ptGame, hUnit, 48);
		return;
	}
	if (nDist > 10)
	{
		AiWalkToDistance(ptGame, hUnit, hTarget, 6, 9);
		return;
	}
	AiStand(ptGame, hUnit, 16);
}

void __fastcall AiThinkSpawnWhenNearInit(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi = ptParms->ptAi;

	ptAi->adwParam[0] = (DWORD)ptGame->nFrame;
	ptAi->adwParam[1] = 4;
}

void __fastcall AiThinkSpawnWhenNear(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	GAMEROOM *hRoom;
	int nClass;
	int nX;
	int nY;

	if (ptParms->nDist > 5)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi = ptParms->ptAi;
	if (!ptAi->adwParam[1])
	{
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	if (ABS(ptGame->nFrame - (int)ptAi->adwParam[0]) >= 125)
	{
		hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
		nClass = (int)MonsterResolvePopulationIndex(hRoom, 96);
		if (MonsterFindSpawnPoint(ptGame, hRoom, NULL, nClass, &nX, &nY, FALSE) && MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, 2, 66))
			ptAi->adwParam[1]--;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkAttackOnceThenDie(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	int nX;
	int nY;

	ptAi = ptParms->ptAi;
	if (ptAi->adwParam[1] == 1)
	{
		hUnit->dwFlags0 |= 131072;
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	AiSetModeAtPoint(ptGame, hUnit, MONMODE_ATTACK1, (int)UnitGetX(hUnit) - 10, (int)UnitGetY(hUnit));
	ptAi->adwParam[1] = 1;
}

void __fastcall AiThinkYoungdiablo(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	int nDist;
	GAMECOORD tSpot;

	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	if (!A3Q7GetSpot(ptGame, hUnit, &tSpot))
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (!ptAi->adwParam[0])
	{
		ptAi->adwParam[0] = 1;
		ptAi->adwParam[1] = 0;
		ptAi->adwParam[2] = 0;
	}
	if (!hTarget)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (nDist < 20)
	{
		if (ptAi->adwParam[0] == 1)
		{
			AiWalkToPoint(ptGame, hUnit, (int)tSpot.dwX, (int)tSpot.dwY);
			ptAi->adwParam[0] = 2;
			return;
		}
		if (ptAi->adwParam[0] == 2)
		{
			if ((DWORD)AiThinkPointDistance(hUnit, (int)tSpot.dwX, (int)tSpot.dwY) < 2)
			{
				hUnit->dwFlags0 |= 131072;
				AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
				A3Q7StartTimer(ptGame, hUnit);
				return;
			}
			if ((int)ptAi->adwParam[1] < 3)
			{
				ptAi->adwParam[1]++;
				AiSetVelocity(hUnit, 1, 0, 0);
				AiWalkToPoint(ptGame, hUnit, (int)tSpot.dwX, (int)tSpot.dwY);
				return;
			}
			hUnit->dwFlags0 |= 131072;
			AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
			A3Q7StartTimer(ptGame, hUnit);
			return;
		}
	}
	AiStand(ptGame, hUnit, 40);
}

void __fastcall AiThinkFleshSpawner(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;
	BOOL bReach;
	int nRunCount;
	int nRunIndex;
	AIFINDRECORD tFind;
	BYTE abRange[8];
	BYTE bDir;
	BYTE bRange;
	int nOffsetX;
	int nOffsetY;
	int nX;
	int nY;
	int i;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	bReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	MonsterTblsGetRun(hUnit->dwClassId, &nRunCount, &nRunIndex);
	tFind.tClass.dwClassId = (DWORD)(nRunIndex + 301);
	tFind.tClass.nMax = 25;
	tFind.tClass.nCount = 0;
	AiFind(ptGame, hUnit, &tFind, NULL, 12);
	if ((int)ptAi->adwParam[0] < 16 && tFind.tClass.nCount < 5 && SeedRand(ptSeed, 100) < 35 && StatsUnitGetAlignment(hUnit) == 2)
	{
		bDir = (BYTE)UnitSetPositionExtra(hUnit, UnitGetX(hTarget), UnitGetY(hTarget));
		bDir = MonsterRegionLookupTableB(bDir);
		abRange[0] = 6;
		abRange[1] = 4;
		abRange[2] = 2;
		abRange[3] = 2;
		abRange[4] = 2;
		abRange[5] = 0;
		abRange[6] = 6;
		abRange[7] = 6;
		for (i = 0; i < 8; i++)
		{
			if (bDir > 8)
				bDir = 0;

			MonsterRegionGetOffsetPair(abRange[bDir], &nOffsetX, &nOffsetY);
			nX = (int)UnitGetX(hUnit) + nOffsetX * 3;
			nY = (int)UnitGetY(hUnit) + nOffsetY * 3;
			if (MonsterHasRoom(298, (GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY, FALSE))
			{
				AiUseSkill(ptGame, hUnit, SKILL_NEST, NULL, nX, nY);
				ptAi->adwParam[0]++;
				return;
			}
			bDir++;
		}
	}
	if (bReach)
	{
		if (SeedRand(ptSeed, 100) < 80)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (SeedRand(ptSeed, 100) < 70)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 7);
		return;
	}
	AiWalkToTargetFast(ptGame, hUnit, hTarget, 4, FALSE);
}

void __fastcall AiThinkFleshBeast(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	AIGENERAL *ptAi;

	DWORD fReach, dwState;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	ptAi = ptParms->ptAi;
	dwState = ptAi->adwParam[0];
	ptSeed = &hUnit->tSeed;
	if (!dwState)
	{
		ptAi->adwParam[0] = 1;
		AiStand(ptGame, hUnit, 5);
		return;
	}
	if (fReach)
	{
		if ((SeedNext(ptSeed) & 255) < 205)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if ((SeedNext(ptSeed) & 255) < 205)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 7);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkRow194Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	int nSkill;
	SKILLSTXT *pctSkillData;

	ptAi = ptParms->ptAi;
	nSkill = 0;
	switch (hUnit->dwClassId)
	{
	case 411:
		nSkill = 261;
		break;
	case 412:
		nSkill = 271;
		break;
	case 410:
		nSkill = 262;
		break;
	case 415:
		nSkill = 272;
		break;
	case 416:
		nSkill = 276;
		break;
	}
	pctSkillData = (SKILLSTXT *)DataTblsGetSkill(nSkill);
#line 12643
	D2ASSERT(pctSkillData);
	ptAi->adwParam[0] = ptGame->nFrame;
	ptAi->adwParam[1] = pctSkillData->Param[0];
}

static __inline BOOL AiThinkTrapSpent(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, BOOL fUse)
{
#line 12654
	D2ASSERTMSG((int)ptAi->adwParam[1] >= 0, "ptAi->nParam2 >= 0");
	if (!ptAi->adwParam[1])
	{
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return TRUE;
	}
	if (fUse)
		ptAi->adwParam[1]--;
	return FALSE;
}

void __fastcall AiThinkRow194(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	int nRange;
	int nSkill;
	SKILL *hSkill;
	int eMode;
	UNIT *hTarget;
	int nDist;
	DWORD dwDir;

	ptMonStats = ptParms->ptMonStats;
	nRange = ptMonStats->AIParam[3];
	switch (hUnit->dwClassId)
	{
	case 411:
		nSkill = 306;
		break;
	case 412:
		nSkill = 313;
		break;
	case 410:
		nSkill = 281;
		break;
	case 415:
		nSkill = 311;
		break;
	default:
#line 12721
		D2ASSERTMSG(0, "Wrong monster class trying to use sentry AI");
	}
	if (AiThinkTrapSpent(ptGame, hUnit, ptParms->ptAi, FALSE))
		return;
	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1);
#line 12731
	D2ASSERTMSG(hSkill, "sentry trying to use a skill that it does not have");
	eMode = (int)SkillsGetNodeMode(hSkill);
	if (hUnit->dwClassId == 415 && StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, FALSE);
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
	if (hTarget && nDist < nRange)
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
		{
			if (AiThinkTrapSpent(ptGame, hUnit, ptParms->ptAi, TRUE))
				return;
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			AiUseSkillInMode(ptGame, hUnit, eMode, nSkill, hTarget, 0, 0);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkRow197Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	int nLevel;

	ptAi = ptParms->ptAi;
	hOwner = SUnitGetOwner(ptGame, hUnit);
	nLevel = 1;
	if (hOwner)
		nLevel = (int)SkillsSumNodeBonus(hOwner, 257);
	ptAi->adwParam[0] = SkillsCalcParamOneByLevel(257, nLevel) + ptGame->nFrame;
	ptAi->adwParam[1] = 1;
	ptAi->adwParam[2] = 0;
	StatsUnitSetValue(hUnit, 12, nLevel);
}

void __fastcall AiThinkRow197(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	UNIT *hOwner;

	ptAi = ptParms->ptAi;
	if ((int)ptAi->adwParam[0] < ptGame->nFrame)
	{
		AiSetModeAtPoint(ptGame, hUnit, 0, 0, 0);
		return;
	}
	if (!ptAi->adwParam[2])
	{
		SkillsCreateMissileAt(ptGame, hUnit, StatsUnitGetValue(hUnit, 12), 392, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit));
		ptAi->adwParam[2] = 1;
	}
	ptCommand = AiGetCommand(hUnit);
	if (!ptCommand)
	{
		AiStand(ptGame, hUnit, 3);
		return;
	}
	AiSetVelocity(hUnit, 15, 0, 20);
	if (ptAi->adwParam[1])
	{
		if (AiWalkToPoint(ptGame, hUnit, (int)ptCommand->dwArg3, (int)ptCommand->dwArg4))
			return;
		ptAi->adwParam[1] = !ptAi->adwParam[1];
		if (AiWalkToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2))
			return;
	}
	else
	{
		if (AiWalkToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2))
			return;
		ptAi->adwParam[1] = !ptAi->adwParam[1];
		if (AiWalkToPoint(ptGame, hUnit, (int)ptCommand->dwArg3, (int)ptCommand->dwArg4))
			return;
	}
	hOwner = AiGetOwner(hUnit);
	if (AiWalkAround(ptGame, hUnit, hOwner, 5))
		return;
	AiStand(ptGame, hUnit, 5);
}

void __fastcall AiThinkRow198(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	AIGENERAL *ptAi;
	UNIT *hOwner;
	int nRange;
	BOOL fRun;
	D2SEED *ptSeed;
	int nX;
	int nY;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	nRange = ptMonStats->AIParam[0];
	fRun = hOwner->dwMode == PLRMODE_RUN;
	if (fRun)
		nRange /= 2;
	if ((int)ptAi->adwParam[0] >= ptGame->nFrame && !fRun && !MonsterTestPrevModeGetHit(hUnit))
	{
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
		return;
	}
	ptSeed = &hUnit->tSeed;
	nX = (int)UnitGetX(hOwner) + ((int)AiThinkRandom(ptSeed, nRange * 2) - nRange);
	nY = (int)UnitGetY(hOwner) + ((int)AiThinkRandom(ptSeed, nRange * 2) - nRange);
	AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL2, 292, NULL, nX, nY);
	ptAi->adwParam[0] = ptMonStats->AIParam[1] + ptGame->nFrame;
}

void __fastcall AiThinkRow200(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	int nLevel;
	UNIT *hCorpse;
	DWORD dwLastId;
	int nRange;
	UNIT *hTarget;
	int nDist;
	DWORD dwDir;

	if (AiThinkTrapSpent(ptGame, hUnit, ptParms->ptAi, FALSE))
		return;
	ptMonStats = ptParms->ptMonStats;
	nLevel = (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 312, -1), 1);
	hCorpse = SkillsFindCorpseNear(hUnit, ptParms->hTarget, 312, nLevel);
	dwLastId = ptParms->ptAi->adwParam[0];
	nRange = SkillsCalcParamThreeByLevel(312, nLevel) / 2;
	if (hCorpse && hCorpse->dwId != dwLastId && UnitGetProximityMetric(ptParms->hTarget, hCorpse) < (DWORD)nRange)
	{
		if (AiThinkTrapSpent(ptGame, hUnit, ptParms->ptAi, TRUE))
			return;
		ptParms->ptAi->adwParam[0] = hCorpse->dwId;
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL2, 312, hCorpse, 0, 0);
		return;
	}
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwDir);
	if (hTarget && nDist < ptMonStats->AIParam[3] && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[2])
	{
		if (AiThinkTrapSpent(ptGame, hUnit, ptParms->ptAi, TRUE))
			return;
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SEQUENCE, 313, hTarget, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
}

BOOL __fastcall AiThinkShadowFollow(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, UNIT *hOwner, DWORD dwInReach, AIPARMS *ptParms, BOOL fStay, int nRange);
BOOL __fastcall AiThinkShadowMove(GAME *ptGame, UNIT *hOwner, UNIT *hUnit, int nAction, BOOL fRun, int nVel, BYTE bRange);
BOOL __fastcall AiThinkShadowCanCast(GAME *ptGame, UNIT *hUnit, UNIT *hOwner, SKILL *hSkill, BOOL fReach, AIPARMS *ptParms);

static __inline int AiThinkShadowLevel(UNIT *hOwner, SKILL *hSkill)
{
	int nLevel;
	SKILL *hMastery;

	nLevel = (int)SkillsCalcNodeLevel(hOwner, hSkill, 1);
	hMastery = (SKILL *)SkillsFindByKey(hOwner, 268, -1);
	nLevel = nLevel / 2 + (int)SkillsCalcNodeLevel(hOwner, hMastery, 1) / 3;
	return nLevel > 1 ? nLevel : 1;
}

void __fastcall AiThinkRow201(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL fReach;
	int nDist;
	MONSTATSTXT *ptMonStats;
	UNIT *hOwner;
	int nOwnerDist;
	SKILL *hRight;
	SKILL *hLeft;
	int nRight;
	int nLeft;
	SKILL *hSkill;
	int nRightLevel;
	int nLeftLevel;
	SKILL *hUnitRight;
	SKILL *hUnitLeft;
	SKILL *hMastery;
	DWORD dwChance;
	int eMode;
	int nRange;

	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	hOwner = AiGetOwner(hUnit);
	ptParms->ptAi->adwParam[1]--;
	if ((int)ptParms->ptAi->adwParam[1] < 0 || (int)ptParms->ptAi->adwParam[1] > 8192)
		ptParms->ptAi->adwParam[1] = 0;
	if (!hOwner)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	nOwnerDist = (int)UnitGetProximityMetric(hUnit, hOwner);
	if (nDist > ptMonStats->AIParam[0] || nOwnerDist > ptMonStats->AIParam[1])
		hTarget = NULL;
	if (AiThinkShadowFollow(ptGame, hUnit, hTarget, hOwner, fReach, ptParms, FALSE, 6))
		return;
	hRight = (SKILL *)UnitGetRightSkill(hOwner);
	hLeft = (SKILL *)UnitGetLeftSkill(hOwner);
	if (hRight && hLeft)
	{
		nRight = (int)SkillsGetNodeType(hRight);
		nLeft = (int)SkillsGetNodeType(hLeft);
		hSkill = NULL;
		if (!hTarget)
		{
			if (nRight == 277)
			{
				if (!StatsGetState(hUnit, 158))
					hSkill = hRight;
			}
			else if (nRight == 267)
			{
				if (!StatsGetState(hUnit, 159))
					hSkill = hRight;
			}
			else if (nRight == 258)
			{
				if (!StatsGetState(hUnit, 157))
					hSkill = hRight;
			}
			else if (nRight == 278)
			{
				if (!StatsGetState(hUnit, 31))
					hSkill = hRight;
			}
			if (nLeft == 277)
			{
				if (!StatsGetState(hUnit, 158))
					hSkill = hLeft;
			}
			else if (nLeft == 267)
			{
				if (!StatsGetState(hUnit, 159))
					hSkill = hLeft;
			}
			else if (nLeft == 258)
			{
				if (!StatsGetState(hUnit, 157))
					hSkill = hLeft;
			}
			else if (nLeft == 278)
			{
				if (!StatsGetState(hUnit, 31))
					hSkill = hLeft;
			}
			if (hSkill && AiThinkShadowCanCast(ptGame, hUnit, hOwner, hSkill, fReach, ptParms))
			{
				eMode = (int)SkillsGetNodeMode(hSkill);
				AiUseSkillInMode(ptGame, hUnit, eMode, (int)SkillsGetNodeType(hSkill), NULL, 0, 0);
				return;
			}
			AiStand(ptGame, hUnit, 25);
			return;
		}
		nRightLevel = AiThinkShadowLevel(hOwner, hRight);
		nLeftLevel = AiThinkShadowLevel(hOwner, hLeft);
		SkillsSetSkillLevel(hUnit, nRight, nRightLevel, 0);
		SkillsSetSkillLevel(hUnit, nLeft, nLeftLevel, 0);
		hUnitRight = (SKILL *)SkillsFindByKey(hUnit, nRight, -1);
		hSkill = (SKILL *)SkillsFindByKey(hUnit, nLeft, -1);
		hUnitLeft = hSkill;
		if (!SeedRand(&hUnit->tSeed, 2))
			hSkill = hUnitRight;
		hMastery = (SKILL *)SkillsFindByKey(hOwner, 268, -1);
		dwChance = 60 - ptGame->bDifficultyLevel * 8 - (int)SkillsCalcNodeLevel(hOwner, hMastery, 1);
		if (dwChance > 100 || dwChance < 10)
			dwChance = 10;
		if (fReach && SeedRand(&hUnit->tSeed, 100) < dwChance)
			hSkill = (SKILL *)SkillsFindByKey(hUnit, 0, -1);
		if (!AiThinkShadowCanCast(ptGame, hUnit, hOwner, hSkill, fReach, ptParms))
		{
			if (hSkill == hUnitLeft)
				hSkill = hUnitRight;
			else
				hSkill = hUnitLeft;
			if (!AiThinkShadowCanCast(ptGame, hUnit, hOwner, hSkill, fReach, ptParms))
			{
				hSkill = (SKILL *)SkillsFindByKey(hUnit, 0, -1);
				if (!hSkill)
				{
					SkillsSetSkillLevel(hUnit, 0, 1, 0);
					hSkill = (SKILL *)SkillsFindByKey(hUnit, 0, -1);
				}
			}
		}
		if (!hSkill)
		{
			AiStand(ptGame, hUnit, 25);
			return;
		}
		nRange = (int)SkillsGetNodeRangeForUnit(hUnit, hSkill);
		eMode = (int)SkillsGetNodeMode(hSkill);
		if (nRange == 1)
		{
			if (fReach)
			{
				AiUseSkillInMode(ptGame, hUnit, eMode, (int)SkillsGetNodeType(hSkill), hTarget, 0, 0);
				ptParms->ptAi->adwParam[0] = ((SKILLSTXT *)DataTblsGetSkill(SkillsGetNodeType(hSkill)))->Delay / 3 + ptGame->nFrame + 18;
				return;
			}
			AiRunToTarget(ptGame, hUnit, hTarget);
			return;
		}
		AiUseSkillInMode(ptGame, hUnit, eMode, (int)SkillsGetNodeType(hSkill), hTarget, 0, 0);
		ptParms->ptAi->adwParam[0] = ((SKILLSTXT *)DataTblsGetSkill(SkillsGetNodeType(hSkill)))->Delay / 3 + ptGame->nFrame + 18;
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

BOOL __fastcall AiThinkShadowCanCast(GAME *ptGame, UNIT *hUnit, UNIT *hOwner, SKILL *hSkill, BOOL fReach, AIPARMS *ptParms)
{
	int nSkill;
	int nMana;
	SKILL *hMastery;
	int nLevel;

	if (!hSkill)
		return FALSE;
	nSkill = (int)SkillsGetNodeType(hSkill);
	switch (nSkill)
	{
	case 2:
	case 268:
	case 279:
		return FALSE;
	}
	if (SkillsGetTypeCharClass(nSkill) != 6)
		return FALSE;
	if (SkillsGetNodeRangeForUnit(hUnit, (SKILL *)hSkill) != 1 && fReach)
		return FALSE;
	if (nSkill == 277)
	{
		if (StatsGetState(hUnit, 158))
			return FALSE;
	}
	else if (nSkill == 267)
	{
		if (StatsGetState(hUnit, 159))
			return FALSE;
	}
	else if (nSkill == 258)
	{
		if (StatsGetState(hUnit, 157))
			return FALSE;
	}
	else if (nSkill == 278)
	{
		if (StatsGetState(hUnit, 31))
			return FALSE;
	}
	else if (!nSkill)
		goto done;
	nMana = SkillsCalcManaPoints(nSkill, SkillsCalcNodeLevel(hUnit, (SKILL *)hSkill, 1));
	if ((int)SeedRand(&hUnit->tSeed, 100) > 100 - nMana * 160 / 100)
		return FALSE;
	if ((int)ptParms->ptAi->adwParam[0] > ptGame->nFrame)
		return FALSE;
	if ((int)ptParms->ptAi->adwParam[1] < 5 || (int)ptParms->ptAi->adwParam[1] > 8192)
		ptParms->ptAi->adwParam[1] = 5;
	if (SeedRand(&hUnit->tSeed, ptParms->ptAi->adwParam[1]) > SeedRand(&hUnit->tSeed, 100))
		return FALSE;
	hMastery = (SKILL *)SkillsFindByKey(hOwner, 268, -1);
	nLevel = (int)SkillsCalcNodeLevel(hOwner, hMastery, 1);
	ptParms->ptAi->adwParam[1] += (320 - nLevel) * nMana / (nLevel + 100);
done:
	return TRUE;
}

BOOL __fastcall AiThinkShadowCast(UNIT *hUnit, UNIT *hOwner, int nSkill, BOOL fReach, GAME *ptGame, UNIT *hTarget, int nX, int nY, AIPARMS *ptParms);
BOOL __fastcall AiThinkIsLeader(UNIT *hUnit, UNIT *hLeader);
UNIT *__fastcall AiFindCountFoes(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindCountTraps(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindLeader(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);

static __inline void AiThinkShadowSetSkill(GAME *ptGame, UNIT *hUnit, UNIT *hOwner, int nSkill)
{
	SKILL *hSkill;
	int nLevel;
	int nMaster;
	int nNew;

	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1);
	nLevel = (int)SkillsCalcNodeLevel(hOwner, hSkill, 1);
	hSkill = (SKILL *)SkillsFindByKey(hOwner, 279, -1);
	nMaster = (int)SkillsCalcNodeLevel(hOwner, hSkill, 1);
	nNew = (nLevel / 2 + nMaster / 2 + ptGame->bDifficultyLevel) <= 3 ? 3 : (nLevel / 2 + nMaster / 2 + ptGame->bDifficultyLevel) >= 24 ? 24 : (nLevel / 2 + nMaster / 2 + ptGame->bDifficultyLevel);
	SkillsSetSkillLevel(hUnit, nSkill, nNew, 0);
}

void __fastcall AiThinkRow202(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL fReach;
	int nDist;
	MONSTATSTXT *ptMonStats;
	UNIT *hOwner;
	int nOwnerDist;
	void *hMaster;
	int nLevel;
	int nSkill;
	int nLife;
	AIFINDRECORD tFind;
	int nX;
	int nY;
	DWORD dwChance;
	UNIT *hOther;
	UNIT *hOwnerTarget;
	int nRoll;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	fReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	hOwner = AiGetOwner(hUnit);
	ptParms->ptAi->adwParam[1] -= 4;
	if ((int)ptParms->ptAi->adwParam[1] < 0 || (int)ptParms->ptAi->adwParam[1] > 8192)
		ptParms->ptAi->adwParam[1] = 0;
	if (hOwner)
	{
		nOwnerDist = (int)UnitGetProximityMetric(hUnit, hOwner);
		if (nDist > ptMonStats->AIParam[0] || nOwnerDist > ptMonStats->AIParam[1])
			hTarget = NULL;
		if (!ptParms->ptAi->adwParam[2])
		{
			ptParms->ptAi->adwParam[2] = 1;
			hMaster = (void *)SkillsFindByKey(hOwner, 279, -1);
			nLevel = (int)SkillsCalcNodeLevel(hOwner, hMaster, 1) * 10;
			StatsUnitSetValue(hUnit, 0, nLevel);
			StatsUnitSetValue(hUnit, 2, nLevel);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 273);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 264);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 277);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 271);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 272);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 266);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 274);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 265);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 275);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 270);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 252);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 263);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 258);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 267);
			AiThinkShadowSetSkill(ptGame, hUnit, hOwner, 278);
			if (!SkillsFindByKey(hUnit, 0, -1))
				SkillsSetSkillLevel(hUnit, 0, 1, 0);
			SkillsCacheLeftSkill(hUnit, 0, (DWORD)-1);
			SkillsCacheRightSkill(hUnit, 0, (DWORD)-1);
		}
		nSkill = 0;
		nLife = (int)UnitCalcLifePercent(hUnit);
		if (!hTarget)
		{
			nSkill = SeedRand(ptSeed, 2) ? 272 : 271;
			if (SeedRand(ptSeed, 100) < 8)
			{
				tFind.tDead.hUnit = NULL;
				tFind.tDead.nCount = 0;
				AiFind(ptGame, hUnit, &tFind, AiFindCountTraps, 1);
				if (tFind.tDead.nCount < 4)
				{
					nX = 10 - (int)SeedRand(ptSeed, 20) + (int)UnitGetX(hOwner);
					nY = 10 - (int)SeedRand(ptSeed, 20) + (int)UnitGetY(hOwner);
					if ((DWORD)AiThinkPointDistance(hUnit, nX, nY) >= 5 && (DWORD)AiThinkPointDistance(hOwner, nX, nY) >= 5 && AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, NULL, nX, nY, ptParms))
						return;
				}
			}
			if (SeedRand(ptSeed, 100) < 5 && !StatsGetState(hUnit, 158))
			{
				nSkill = 277;
				if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, NULL, 0, 0, ptParms))
					return;
			}
			if (SeedRand(ptSeed, 100) < 6 && !StatsGetState(hUnit, 159))
			{
				nSkill = 267;
				if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, NULL, 0, 0, ptParms))
					return;
			}
			if (SeedRand(ptSeed, 100) < 7 && !StatsGetState(hUnit, 157))
			{
				nSkill = 258;
				if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, NULL, 0, 0, ptParms))
					return;
			}
			if (SeedRand(ptSeed, 100) < 8 && !StatsGetState(hUnit, 31))
			{
				nSkill = 278;
				if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, NULL, 0, 0, ptParms))
					return;
			}
			hOwnerTarget = (UNIT *)PathGetTarget(hOwner->ptPath);
			if (!hOwnerTarget || hOwnerTarget->eType != UNIT_MONSTER || SUnitIsDead(hOwnerTarget))
			{
				AiThinkShadowFollow(ptGame, hUnit, NULL, hOwner, fReach, ptParms, FALSE, 6);
				return;
			}
			hTarget = hOwnerTarget;
		}
		if (AiThinkShadowFollow(ptGame, hUnit, hTarget, hOwner, fReach, ptParms, FALSE, 6))
			return;
		hMaster = (void *)SkillsFindByKey(hOwner, 279, -1);
		dwChance = 50 - ptGame->bDifficultyLevel * 10 - (int)SkillsCalcNodeLevel(hOwner, hMaster, 1);
		if (dwChance > 100 || dwChance < 10)
			dwChance = 10;
		if (fReach && SeedRand(ptSeed, 100) < dwChance)
		{
			nSkill = 0;
			if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, hTarget, 0, 0, ptParms))
				return;
		}
		if (!StatsUnitTestLastSix(hUnit))
		{
			if (AiThinkIsLeader(hUnit, hTarget))
				hOther = hTarget;
			else
				hOther = AiGetOwner(hTarget);
			if (!hOther)
			{
				tFind.tDead.hUnit = NULL;
				tFind.tDead.nCount = 0;
				AiFind(ptGame, hUnit, &tFind, AiFindLeader, 1);
				if (tFind.tDead.nCount)
					hOther = tFind.tDead.hUnit;
			}
			if (hOther)
			{
				nDist = AiThinkDistance(hUnit, hOther);
				if (nDist > 32 && !StatsGetState(hUnit, 158))
				{
					if (AiThinkShadowCast(hUnit, hOwner, 277, fReach, ptGame, NULL, 0, 0, ptParms))
						return;
				}
				else if (nDist < 48)
				{
					tFind.tDead.hUnit = NULL;
					tFind.tDead.nCount = 0;
					AiFind(ptGame, hUnit, &tFind, AiFindCountFoes, 1);
					if (tFind.tDead.nCount > 6)
					{
						nRoll = (int)SeedRand(ptSeed, 100);
						nSkill = nRoll < 25 ? 266 : nRoll < 80 ? 273 : 264;
						if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, hOther, 0, 0, ptParms))
							return;
					}
					else
					{
						nSkill = SeedRand(ptSeed, 2) ? 274 : 265;
						if (nLife < 66)
							nSkill = 265;
						if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, hOther, 0, 0, ptParms))
							return;
					}
				}
			}
			else
			{
				tFind.tDead.hUnit = NULL;
				tFind.tDead.nCount = 0;
				AiFind(ptGame, hUnit, &tFind, AiFindCountFoes, 1);
				if (tFind.tDead.nCount > 6)
				{
					if (SeedRand(ptSeed, 100) < 5)
					{
						tFind.tDead.hUnit = NULL;
						tFind.tDead.nCount = 0;
						AiFind(ptGame, hUnit, &tFind, AiFindCountTraps, 1);
						if (tFind.tDead.nCount < 3)
						{
							nX = 10 - (int)SeedRand(ptSeed, 20) + (int)UnitGetX(hOwner);
							nY = 10 - (int)SeedRand(ptSeed, 20) + (int)UnitGetY(hOwner);
							nSkill = SeedRand(ptSeed, 2) ? 272 : 271;
							if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, NULL, nX, nY, ptParms))
								return;
						}
					}
					else if (SeedRand(ptSeed, 100) < 25)
					{
						nRoll = (int)SeedRand(ptSeed, 100);
						nSkill = nRoll < 65 ? 266 : nRoll < 90 ? 273 : 264;
						if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, hTarget, 0, 0, ptParms))
							return;
					}
				}
			}
			nSkill = SeedRand(ptSeed, 2) ? 274 : 265;
			if (nLife < 40)
				nSkill = 265;
		}
		else
		{
			if (AiThinkIsLeader(hUnit, hTarget))
				hOther = hTarget;
			else
				hOther = AiGetOwner(hTarget);
			if (!hOther)
			{
				tFind.tDead.hUnit = NULL;
				tFind.tDead.nCount = 0;
				AiFind(ptGame, hUnit, &tFind, AiFindLeader, 1);
				if (tFind.tDead.nCount)
					hOther = tFind.tDead.hUnit;
			}
			if (hOther)
			{
				nDist = AiThinkDistance(hUnit, hOther);
				if (nDist < 48)
					nSkill = nDist < 8 ? 270 : 275;
				if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, hOther, 0, 0, ptParms))
					return;
				goto lX;
			}
			else
			{
				nRoll = (int)SeedRand(ptSeed, 100);
				if (nRoll < 20)
				{
					tFind.tDead.hUnit = NULL;
					tFind.tDead.nCount = 0;
					AiFind(ptGame, hUnit, &tFind, AiFindCountFoes, 1);
					if (tFind.tDead.nCount > 4)
					{
						tFind.tDead.hUnit = NULL;
						tFind.tDead.nCount = 0;
						AiFind(ptGame, hUnit, &tFind, AiFindCountTraps, 1);
						if (tFind.tDead.nCount < 2 && SeedRand(ptSeed, 100) < 7)
						{
							nSkill = SeedRand(ptSeed, 2) ? 272 : 271;
							nX = 10 - (int)SeedRand(ptSeed, 20) + (int)UnitGetX(hTarget);
							nY = 10 - (int)SeedRand(ptSeed, 20) + (int)UnitGetY(hTarget);
							if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, NULL, nX, nY, ptParms))
								return;
						}
						else
						{
							nRoll = (int)SeedRand(ptSeed, 100);
							nSkill = nRoll < 33 ? 266 : nRoll < 66 ? 273 : 264;
						}
					}

lX:
					;
				}
				else if (nRoll < 80)
				{
					nSkill = SeedRand(ptSeed, 2) ? 274 : 265;
					if (nLife < 66)
						nSkill = 265;
				}
				else
					nSkill = fReach ? 270 : 275;
			}
		}
		if (AiThinkShadowCast(hUnit, hOwner, nSkill, fReach, ptGame, hTarget, 0, 0, ptParms))
			return;
	}
	AiStand(ptGame, hUnit, 20);
}

static __inline struct MONSTERUNIQUE *AiThinkGetUnique(MONSTERDATA *ptMonData)
{
	if (!ptMonData)
		return NULL;
	return ptMonData->ptUnique;
}

BOOL __fastcall AiThinkIsLeader(UNIT *hUnit, UNIT *hLeader)
{
	MONSTATSTXT *ptMonStats;
	MONSTERDATA *ptMonData;

	if (!hLeader)
		return FALSE;
	if (hUnit == hLeader)
		return FALSE;
	if (hLeader->eType == UNIT_PLAYER)
		return TRUE;
	if (hLeader->eType != UNIT_MONSTER)
		return FALSE;
	if (SUnitIsDead(hLeader))
		return FALSE;
	if (StatsUnitGetAlignment(hLeader) != 2)
		return FALSE;
	ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hLeader->dwClassId);
	if (MonsterRegionUnitIsBoss(ptMonStats, hLeader))
		return TRUE;
	if (MonsterUnitTestBoss(hLeader))
		return TRUE;
	if (ptMonStats->bIsNPC)
		return FALSE;
	ptMonData = MONDATA(hLeader);
	if (!ptMonData)
		return FALSE;
	return AiThinkGetUnique(ptMonData) != NULL;
}

UNIT *__fastcall AiFindCountFoes(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (hUnit != hCandidate && hCandidate->eType == UNIT_MONSTER && !StatsUnitsTestSameAlignment(hUnit, hCandidate) && StatsUnitGetAlignment(hCandidate) && hCandidate->dwMode != MONMODE_DEATH && hCandidate->dwMode != 12 && (DWORD)AiThinkDistance(hUnit, hCandidate) <= 64)
		ptFind->tDead.nCount++;
	return NULL;
}

UNIT *__fastcall AiFindCountTraps(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nType;

	if (hUnit != hCandidate && hCandidate->eType == UNIT_MONSTER && hCandidate->dwMode != MONMODE_DEATH && hCandidate->dwMode != 12 && (DWORD)AiThinkDistance(hUnit, hCandidate) <= 128)
	{
		nType = MonsterUnitGetTypeLocalIndex(hCandidate);
		if (nType == 415 || nType == 412)
			ptFind->tDead.nCount++;
	}
	return NULL;
}

UNIT *__fastcall AiFindLeader(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (hUnit != hCandidate && hCandidate->eType == UNIT_MONSTER && hCandidate->dwMode != MONMODE_DEATH && hCandidate->dwMode != 12 && AiThinkIsLeader(hUnit, hCandidate) && StatsUnitGetAlignment(hCandidate) == 2 && (DWORD)AiThinkDistance(hUnit, hCandidate) <= 64)
	{
		ptFind->tDead.hUnit = hCandidate;
		ptFind->tDead.nCount++;
	}
	return NULL;
}

BOOL __fastcall AiThinkShadowCast(UNIT *hUnit, UNIT *hOwner, int nSkill, BOOL fReach, GAME *ptGame, UNIT *hTarget, int nX, int nY, AIPARMS *ptParms)
{
	void *hSkill;
	int eMode;
	int nType;
	D2SEED *ptSeed;
	int nMana;
	void *hMaster;
	int nLevel;
	SKILLSTXT *ptSkillsTxt;

	if (hTarget && (hTarget == hOwner || hTarget == hUnit))
		return FALSE;
	hSkill = (void *)SkillsFindByKey(hUnit, nSkill, -1);
#line 13423
	D2ASSERT(hSkill);
	eMode = (int)SkillsGetNodeMode(hSkill);
	nType = (int)SkillsGetNodeType(hSkill);
	if (SkillsGetNodeRangeForUnit(hUnit, hSkill) == 1 || !fReach)
	{
		if (nType)
		{
			nMana = SkillsCalcManaPoints(nType, SkillsCalcNodeLevel(hUnit, hSkill, 1));
		ptSeed = &hUnit->tSeed;
			if ((int)SeedRand(ptSeed, 100) > 100 - nMana * 140 / 100 || (int)ptParms->ptAi->adwParam[0] > ptGame->nFrame)
				goto attack;
			if ((int)ptParms->ptAi->adwParam[1] < 5 || (int)ptParms->ptAi->adwParam[1] > 8192)
				ptParms->ptAi->adwParam[1] = 5;
			if (SeedRand(ptSeed, ptParms->ptAi->adwParam[1]) > SeedRand(ptSeed, 100))
				goto attack;
			hMaster = (void *)SkillsFindByKey(hOwner, 279, -1);
			nLevel = (int)SkillsCalcNodeLevel(hOwner, hMaster, 1);
			ptParms->ptAi->adwParam[1] += (280 - nLevel) * nMana / (nLevel + 100);
		}
		if (SkillsGetNodeRangeForUnit(hUnit, hSkill) == 1)
		{
			if (fReach)
			{
				ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(nSkill);
				ptParms->ptAi->adwParam[0] = ptSkillsTxt->Delay / 3 + ptGame->nFrame + 16;
				return AiUseSkillInMode(ptGame, hUnit, eMode, nSkill, hTarget, nX, nY);
			}
			return AiRunToTarget(ptGame, hUnit, hTarget);
		}
		ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(nSkill);
		ptParms->ptAi->adwParam[0] = ptSkillsTxt->Delay / 3 + ptGame->nFrame + 16;
		return AiUseSkillInMode(ptGame, hUnit, eMode, nSkill, hTarget, nX, nY);
	}
attack:
	if (fReach)
		return AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 0, hTarget, nX, nY);
	return FALSE;
}

void __fastcall AiThinkRow206Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	ptParms->ptAi->adwParam[0] = 0;
}

void __fastcall AiThinkRow206(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	UNIT *hOwner;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	dwReach = 0;
	nDist = 0;
	if (!hOwner)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	if (UnitGetProximityMetric(hUnit, hOwner) >= ptMonStats->AIParam[4] && AiThinkShadowMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 6))
		return;
	if (DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
	{
		if (AiThinkShadowFollow(ptGame, hUnit, NULL, hOwner, 0, ptParms, FALSE, 6))
			return;
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
		return;
	}
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwReach);
	if (nDist >= ptMonStats->AIParam[1])
		hTarget = NULL;
	if (AiThinkShadowFollow(ptGame, hUnit, hTarget, hOwner, dwReach, ptParms, FALSE, 6))
		return;
	if (hTarget)
	{
		if (StatsGetState(hTarget, 2) || StatsUnitGetValue(hTarget, 45) == 100)
		{
			AiWalkAway(ptGame, hUnit, hTarget, ptMonStats->AIParam[3], FALSE);
			return;
		}
		if (dwReach)
		{
			if ((int)(ptMonStats->AIParam[0] + ptAi->adwParam[1]) < ptGame->nFrame)
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, 294, hTarget, 0, 0);
				ptAi->adwParam[1] = ptGame->nFrame;
				return;
			}
		}
		else
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, AIMOVE_ALL);
			return;
		}
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

UNIT *__fastcall SkillsEMonstFindCorpse(GAME *ptGame, UNIT *hUnit, int nUnused);
void __fastcall AiThinkRow207(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	UNIT *hOwner;
	UNIT *hTarget;
	BOOL fReach;
	UNIT *hCorpse;
	int nDist;
	BOOL fClear;
	BOOL fNeeded;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
		return;
	fClear = FALSE;
	nDist = 0;
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	fNeeded = TRUE;
	if (UnitGetProximityMetric(hUnit, hOwner) >= ptMonStats->AIParam[4] && AiThinkShadowMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 6))
		return;
	if (hTarget && SUnitIsDead(hTarget))
	{
		hTarget = NULL;
		fReach = FALSE;
	}
	hCorpse = SkillsEMonstFindCorpse(ptGame, hUnit, (int)hOwner);
	if (hCorpse)
		nDist = (int)UnitGetProximityMetric(hUnit, hCorpse);
	if (nDist >= ptMonStats->AIParam[1])
		hCorpse = NULL;
	else if (hCorpse)
		fClear = UnitTestPositionClear(hUnit, hCorpse, 0);
	if (AiThinkShadowFollow(ptGame, hUnit, hCorpse, hOwner, fClear, ptParms, FALSE, 6))
		return;
	switch (hUnit->dwClassId)
	{
	case 427:
	{
		int nValue;

		nValue = StatsUnitGetValue(hOwner, 8);
		if (nValue >= (int)StatsUnitCalcMaxMana(hOwner))
			fNeeded = FALSE;
		break;
	}
	case 426:
	{
		int nValue;

		nValue = StatsUnitGetValue(hOwner, 6);
		if (nValue >= (int)StatsUnitCalcMaxHp(hOwner))
			fNeeded = FALSE;
		break;
	}
	}
	if (hCorpse && fClear && fNeeded && (int)(ptMonStats->AIParam[0] + ptAi->adwParam[1]) < ptGame->nFrame)
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, 307, hCorpse, 0, 0);
		ptAi->adwParam[1] = ptGame->nFrame;
		return;
	}
	if (fReach && hTarget && SeedRand(&hUnit->tSeed, 100) < 25)
	{
		AiWalkAway(ptGame, hUnit, hTarget, ptMonStats->AIParam[3], FALSE);
		return;
	}
	if (hCorpse)
	{
		AiWalkToTarget(ptGame, hUnit, hCorpse, AIMOVE_ALL);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
}

void __fastcall AiThinkRow203Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;

	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	ptAi->adwParam[0] = (DWORD)-1;
	ptAi->adwParam[1] = ptMonStats->AIParam[2] + 1;
	ptAi->adwParam[2] = SeedRand(&hUnit->tSeed, 2);
}

static __inline int AiThinkRunBonus(MONSTATSTXT *ptMonStats)
{
	int nVel;

	if ((DWORD)ptMonStats->nVelocity > 0)
	{
		nVel = (int)(ptMonStats->Run * 100 / (DWORD)ptMonStats->nVelocity) - 100;
		if (nVel < 100)
			return nVel;
	}
	return 100;
}

static __inline BOOL AiThinkCircle(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nMode)
{
	MONMODECHANGE tReq;

	AiSetVelocity(hUnit, nMode, 0, 4);
	MonsterModeInit(hUnit, MONMODE_WALK, &tReq);
	PathSetStopDistance(hUnit->ptPath, 1);
	tReq.hTarget = hTarget;
	return MonsterModeSet(ptGame, &tReq, TRUE);
}

BOOL __fastcall AiWalkToTargetPart(GAME *ptGame, UNIT *hUnit, void *hArg, UNIT *hTarget, int nDist);
void __fastcall AiThinkRow203(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	MONSTATSTXT *ptMonStats;
	int nOwnerDist;
	int nVel;
	UNIT *hFound;
	int nFoundDist;
	DWORD dwDir;
	UNIT *hTarget;
	BOOL fReach;
	int nDist;
	int nMiddle;
	BOOL fFailed;

	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	if (ptAi->adwParam[0] == (DWORD)-1)
		ptAi->adwParam[0] = SkillsCalcParamFiveByLevel(221, SkillsCalcNodeLevel(hOwner, (SKILL *)SkillsFindByKey(hOwner, 221, -1), 1));
	else if (!ptAi->adwParam[0])
	{
		SUnitDmgKill(ptGame, hUnit, hUnit, TRUE);
		return;
	}
	ptMonStats = ptParms->ptMonStats;
	nOwnerDist = AiThinkDistance(hUnit, hOwner);
	if (nOwnerDist > 50)
	{
		AiThinkShadowMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
		return;
	}
	nVel = AiThinkRunBonus(ptMonStats);
	if (nOwnerDist > 28)
	{
		AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, nVel, 0);
		return;
	}
	hFound = AiFindTarget(ptGame, hOwner, ptParms->ptAi, &nFoundDist, &dwDir);
	if (hFound)
		nFoundDist = (int)UnitGetProximityMetric(hUnit, hFound);
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	nMiddle = (ptMonStats->AIParam[1] + ptMonStats->AIParam[0]) / 2;
	if (hTarget && (int)ptAi->adwParam[1] < ptGame->nFrame)
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[3] && nDist < ptMonStats->AIParam[4])
		{
			if (fReach)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				ptAi->adwParam[1] = ptMonStats->AIParam[2] * 10 + ptGame->nFrame;
				ptAi->adwParam[0]--;
				return;
			}
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
	}
	if (nOwnerDist > ptMonStats->AIParam[0])
		fFailed = !AiWalkToTargetPart(ptGame, hUnit, ptParms->ptAi, hOwner, nMiddle);
	else if (nOwnerDist < ptMonStats->AIParam[1])
		fFailed = !AiWalkToTargetPart(ptGame, hUnit, ptParms->ptAi, hOwner, nMiddle);
	else
	{
		if (ptAi->adwParam[2] ? AiThinkCircle(ptGame, hUnit, hOwner, 5) : AiThinkCircle(ptGame, hUnit, hOwner, 6))
			return;
		ptAi->adwParam[2] = !ptAi->adwParam[2];
		if (ptAi->adwParam[2] ? AiThinkCircle(ptGame, hUnit, hOwner, 5) : AiThinkCircle(ptGame, hUnit, hOwner, 6))
			return;
		fFailed = !AiWalkToTargetPart(ptGame, hUnit, ptParms->ptAi, hOwner, nMiddle);
	}
	if (fFailed)
		AiThinkShadowMove(ptGame, hOwner, hUnit, 1, FALSE, 0, 0);
}

static __inline void AiThinkJumpToOwner(GAME *ptGame, UNIT *hUnit, UNIT *hOwner, int nEventDelay, int nThinkDelay)
{
	AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, 292, NULL, (int)UnitGetX(hOwner), (int)UnitGetY(hOwner));
	EventAdd(ptGame, hUnit, 0, ptGame->nFrame + nEventDelay);
	AiThinkIn(ptGame, hUnit, nThinkDelay);
}

void __fastcall AiThinkDireWolf(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow204(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	MONSTATSTXT *ptMonStats;
	int nRange;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;
	UNIT *hOwnerTarget;
	int nOwnerTargetDist;
	DWORD dwDir;
	int nVel;
	int nOwnerDist;
	int eOwnerMode;
	DWORD dwOwnerId;

	if (hUnit->dwClassId == 420)
	{
		ptAi = ptParms->ptAi;
		hOwner = AiGetOwner(hUnit);
		if (!hOwner)
		{
			dwOwnerId = ptAi->adwParam[2];
			if (dwOwnerId)
			{
				hOwner = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
				if (hOwner)
				{
					AiThinkJumpToOwner(ptGame, hUnit, hOwner, 6, 8);
					return;
				}
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
		ptAi->adwParam[2] = hOwner->dwId;
		if (DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
		{
			if (AiThinkShadowFollow(ptGame, hUnit, NULL, hOwner, 0, ptParms, FALSE, 6))
				return;
			AiStand(ptGame, hUnit, 33);
			return;
		}
		ptMonStats = ptParms->ptMonStats;
		nRange = ptMonStats->AIParam[3];
		hTarget = AiTryWithin(ptGame, hUnit, ptAi, &nDist, &dwReach, nRange);
		hOwnerTarget = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerTargetDist, &dwDir);
		if (hTarget && !AiThinkSees(hUnit, hTarget))
			hTarget = NULL;
		if (!hTarget && hOwnerTarget)
		{
			nDist = AiThinkDistance(hUnit, hOwnerTarget);
			if (nDist < nRange && !AiThinkSees(hUnit, hOwnerTarget))
				hTarget = hOwnerTarget;
		}
		if ((DWORD)ptMonStats->nVelocity <= 0 || (nVel = (int)(ptMonStats->Run * 100 / (DWORD)ptMonStats->nVelocity) - 100) >= 100)
			nVel = 100;
		nOwnerDist = (int)UnitGetProximityMetric(hOwner, hUnit);
		if (nOwnerDist > 50)
		{
			AiThinkJumpToOwner(ptGame, hUnit, hOwner, 4, 10);
			return;
		}
		if (nOwnerDist > ptMonStats->AIParam[4] && AiThinkShadowMove(ptGame, hOwner, hUnit, 0, TRUE, 100, 0))
			return;
		eOwnerMode = (int)hOwner->dwMode;
		if (nOwnerDist > ptMonStats->AIParam[2])
		{
			if ((eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK) && AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0))
				return;
			if (eOwnerMode == PLRMODE_RUN && AiThinkShadowMove(ptGame, hOwner, hUnit, 0, TRUE, 100, 0))
				return;
		}
		if (AiThinkShadowFollow(ptGame, hUnit, hTarget, hOwner, dwReach, ptParms, TRUE, 6))
			return;
		if (hTarget)
		{
			if (dwReach)
			{
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
				AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[0]);
				return;
			}
			if ((int)UnitGetProximityMetric(hOwner, hTarget) < nRange)
			{
				AiSetVelocity(hUnit, 0, nVel, 0);
				AiRunToTarget(ptGame, hUnit, hTarget);
				return;
			}
			if (nOwnerDist > 10)
			{
				AiWalkToDistance(ptGame, hUnit, hOwner, 8, 6);
				return;
			}
			AiStand(ptGame, hUnit, 15);
			return;
		}
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
		{
			AiStepAside(ptGame, hUnit, 10);
			return;
		}
		AiStand(ptGame, hUnit, 15);
	}
	else
		AiThinkDireWolf(ptGame, hUnit, ptParms);
}

void __fastcall AiThinkDireWolf(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	MONSTATSTXT *ptMonStats;
	int nRange;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;
	UNIT *hOwnerTarget;
	int nOwnerTargetDist;
	DWORD dwDir;
	int nVel;
	int nOwnerDist;
	int eOwnerMode;
	DWORD dwOwnerId;
	UNIT *hCorpse;

	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
	{
		dwOwnerId = ptAi->adwParam[2];
		if (dwOwnerId)
		{
			hOwner = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
			if (hOwner)
			{
				AiThinkJumpToOwner(ptGame, hUnit, hOwner, 6, 8);
				return;
			}
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi->adwParam[2] = hOwner->dwId;
	if (DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
	{
		if (AiThinkShadowFollow(ptGame, hUnit, NULL, hOwner, 0, ptParms, FALSE, 6))
			return;
		AiStand(ptGame, hUnit, 33);
		return;
	}
	nRange = ptMonStats->AIParam[3];
	hTarget = AiTryWithin(ptGame, hUnit, ptAi, &nDist, &dwReach, nRange);
	hOwnerTarget = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerTargetDist, &dwDir);
	if (hTarget && !AiThinkSees(hUnit, hTarget))
		hTarget = NULL;
	if (!hTarget && hOwnerTarget && nOwnerTargetDist < nRange && AiThinkSees(hUnit, hOwnerTarget))
	{
		hTarget = hOwnerTarget;
		nDist = nOwnerTargetDist;
	}
	nOwnerDist = (int)UnitGetProximityMetric(hOwner, hUnit);
	if (hTarget && nOwnerDist > nRange && (int)UnitGetProximityMetric(hOwner, hTarget) > nRange)
		hTarget = NULL;
	nVel = AiThinkRunBonus(ptMonStats);
	if (nOwnerDist > 50)
	{
		AiThinkJumpToOwner(ptGame, hUnit, hOwner, 2, 10);
		return;
	}
	if (nOwnerDist > ptMonStats->AIParam[4])
	{
		AiThinkShadowMove(ptGame, hOwner, hUnit, 0, TRUE, 100, 0);
		return;
	}
	eOwnerMode = (int)hOwner->dwMode;
	if (nOwnerDist > nRange)
	{
		if (eOwnerMode == PLRMODE_RUN)
		{
			AiThinkShadowMove(ptGame, hOwner, hUnit, 0, TRUE, 100, 0);
			return;
		}
		if (eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK)
		{
			AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0);
			return;
		}
	}
	if (AiThinkShadowFollow(ptGame, hUnit, hTarget, hOwner, dwReach, ptParms, TRUE, 6))
		return;
	if (!StatsGetState(hUnit, 138) && (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[2] || !hTarget || ptParms->ptAi->adwParam[0]))
	{
		hCorpse = SkillsEMonstFindCorpse(ptGame, hUnit, (int)hOwner);
		if (hCorpse && (int)UnitGetProximityMetric(hCorpse, hUnit) < nRange / 2)
		{
			if (UnitTestPositionClear(hUnit, hCorpse, 0))
			{
				ptParms->ptAi->adwParam[0] = 0;
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 314, hCorpse, 0, 0);
				return;
			}
			if (!dwReach)
			{
				AiRunToTarget(ptGame, hUnit, hCorpse);
				ptParms->ptAi->adwParam[0] = 1;
				ptParms->ptAi->adwParam[1] = hCorpse->dwId;
				return;
			}
		}
	}
	else
		ptParms->ptAi->adwParam[0] = 0;
	if (dwReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[0]);
		return;
	}
	if (hTarget)
	{
		AiSetVelocity(hUnit, 0, nVel, 0);
		AiRunToTarget(ptGame, hUnit, hTarget);
		return;
	}
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
	{
		AiStepAside(ptGame, hUnit, 10);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkRow209(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hOwner;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;
	UNIT *hOwnerTarget;
	int nOwnerTargetDist;
	DWORD dwDir;
	int nVel;
	int nOwnerDist;
	int eOwnerMode;
	UNIT *hPlayer;

	ptAi = ptParms->ptAi;
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
	{
		if (ptAi->adwParam[2])
		{
			hPlayer = SUnitFind(ptGame, UNIT_PLAYER, ptAi->adwParam[2]);
			if (hPlayer)
			{
				AiThinkShadowMove(ptGame, hPlayer, hUnit, 3, FALSE, 0, 0);
				return;
			}
		}
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi->adwParam[2] = hOwner->dwId;
	nOwnerDist = AiThinkDistance(hUnit, hOwner);
	eOwnerMode = (int)hOwner->dwMode;
	ptMonStats = ptParms->ptMonStats;
	if (nOwnerDist > 50)
	{
		AiThinkShadowMove(ptGame, hOwner, hUnit, 3, FALSE, 0, 0);
		return;
	}
	if ((DWORD)ptMonStats->nVelocity <= 0 || (nVel = (int)(ptMonStats->Run * 100 / (DWORD)ptMonStats->nVelocity) - 100) >= 100)
		nVel = 100;
	if (nOwnerDist > 28)
	{
		AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, 100, 0);
		return;
	}
	if (nOwnerDist > 18)
	{
		if ((eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK) && AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0))
			return;
		if (eOwnerMode == PLRMODE_RUN && AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, 100, 0))
			return;
	}
	hOwnerTarget = AiFindTarget(ptGame, hOwner, ptAi, &nOwnerTargetDist, &dwDir);
	hTarget = AiTryWithin(ptGame, hUnit, ptAi, &nDist, &dwReach, 28);
	if (hTarget && !AiThinkSees(hUnit, hTarget))
		hTarget = NULL;
	if (!hTarget && hOwnerTarget)
	{
		nDist = AiThinkDistance(hUnit, hOwnerTarget);
		if (nDist < 28 && AiThinkSees(hUnit, hOwnerTarget))
			hTarget = hOwnerTarget;
	}
	if (dwReach)
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[2])
		{
			AiUseSkill(ptGame, hUnit, 97, hTarget, 0, 0);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[0]);
		return;
	}
	if (hTarget)
	{
		if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
			AiSetVelocity(hUnit, 0, nVel, 40);
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
		return;
	}
	if (nOwnerDist > 10)
	{
		AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkRow205(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hOwner;
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;
	int nOwnerDist;
	int eOwnerMode;

	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
	{
		AiStand(ptGame, hUnit, 10);
		return;
	}
	ptAi = ptParms->ptAi;
	ptMonStats = ptParms->ptMonStats;
	hTarget = AiTryWithin(ptGame, hUnit, ptAi, &nDist, &dwReach, 24);
	if (dwReach && hTarget && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0] && AiWalkAway(ptGame, hUnit, hTarget, 6, TRUE))
		return;
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[1])
	{
		hTarget = NULL;
		dwReach = 0;
	}
	nOwnerDist = (int)UnitGetProximityMetric(hUnit, hOwner);
	if (nOwnerDist > ptMonStats->AIParam[2] && SUnitMoveToRoom(ptGame, hUnit, (GAMEROOM *)UnitGetPathRoom(hOwner), (int)UnitGetX(hOwner), (int)UnitGetY(hOwner), FALSE, FALSE))
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	eOwnerMode = (int)hOwner->dwMode;
	if (nOwnerDist > ptMonStats->AIParam[3])
	{
		if ((eOwnerMode == PLRMODE_WALK || eOwnerMode == PLRMODE_TOWN_WALK) && AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, 0, 0))
			return;
		if (eOwnerMode == PLRMODE_RUN && AiThinkShadowMove(ptGame, hOwner, hUnit, 0, FALSE, 60, 0))
			return;
	}
	if (AiThinkShadowFollow(ptGame, hUnit, hTarget, hOwner, dwReach, ptParms, FALSE, 6))
		return;
	AiStand(ptGame, hUnit, 25);
}

static __inline void AiThinkCallRider(UNIT *hMonster, UNIT *hBeast)
{
	AIGENERAL *ptAi;
	UNIT *hOld;

	ptAi = MONDATA(hMonster)->ptAi;
	if (hBeast)
	{
		hOld = SUnitFind(SUnitGetGame(hMonster), UNIT_MONSTER, ptAi->adwParam[0]);
		if (hOld)
		{
			if (UnitGetProximityMetric(hMonster, hBeast) > UnitGetProximityMetric(hMonster, hOld))
				return;
		}
		ptAi->adwParam[0] = hBeast->dwId;
	}
	else
		ptAi->adwParam[0] = (DWORD)-1;
}

static UNIT *__fastcall AiFindRider(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);

static UNIT *__fastcall AiFindRider(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (hCandidate->eType != UNIT_MONSTER)
		return NULL;
	if (MonsterUnitGetTypeLocalIndex(hCandidate) != 492)
		return NULL;
	if (SUnitIsDead(hUnit))
		return NULL;
	if (SUnitGetOwner(ptGame, hUnit))
		return NULL;
	if (MONDATA(hCandidate)->ptAi->adwParam[0] != (DWORD)-1)
		return NULL;
#line 14993
	D2ASSERTMSG(ptFind->tUnit.hUnit, "hTarget");
	return (DWORD)AiThinkDistance(hUnit, hCandidate) > 25 ? NULL : hCandidate;
}

void __fastcall AiThinkRow217(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	BOOL fReach;
	int nDist;
	UNIT *hOwner;
	AIFINDRECORD tFind;
	UNIT *hFound;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	fReach = ptParms->fTargetInReach;
	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (!hTarget)
	{
		AiStand(ptGame, hUnit, ptMonStats->AIParam[0]);
		return;
	}
	if (!hOwner && StatsUnitGetAlignment(hUnit) == 2)
	{
		tFind.tUnit.hUnit = hTarget;
		tFind.tUnit.nDist = 0;
		hFound = AiFind(ptGame, hUnit, &tFind, AiFindRider, 1);
		if (hFound)
		{
#line 15050
			D2ASSERTMSG(hUnit->eType == UNIT_MONSTER, "UnitGetType (hUnit) == UNIT_MONSTER");
			AiThinkCallRider(hFound, hUnit);
		}
	}
	if (fReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2] && nDist < (int)SkillsGetTypeParamFive(301))
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, 301, NULL, 0, 0);
		return;
	}
	if (AiThinkSees(hUnit, hTarget) && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
	{
		AiSetVelocity(hUnit, 0, 100, 0);
		AiWalkToDistance(ptGame, hUnit, hTarget, 12, 0);
		return;
	}
	AiWalkToDistance(ptGame, hUnit, hTarget, 12, 0);
}

void __fastcall AiThinkRow215(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	UNIT *hOwner;
	AIFINDRECORD tFind;
	UNIT *hFound;

	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	hOwner = SUnitGetOwner(ptGame, hUnit);
	if ((!hOwner || SUnitIsDead(hOwner)) && hTarget)
	{
		tFind.tUnit.hUnit = hTarget;
		tFind.tUnit.nDist = 0;
		hFound = AiFind(ptGame, hUnit, &tFind, AiFindRider, 1);
		if (hFound && (DWORD)ptParms->nDist < 20)
		{
#line 15115
			D2ASSERTMSG(hUnit->eType == UNIT_MONSTER, "UnitGetType (hUnit) == UNIT_MONSTER");
			AiThinkCallRider(hFound, hUnit);
			AiStand(ptGame, hUnit, ptMonStats->AIParam[0]);
		}
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[0]);
}

void __fastcall AiThinkRow238(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL fReach;
	int nDist;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;
	int nX;
	int nY;
	int nSide;
	int nNewX;
	int nNewY;

	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (hUnit->nTargetListNo == 11)
		TargetsAddToFurtherList(ptGame, hUnit, 0, 8);
	if (hTarget)
	{
		if (fReach)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[0]);
			return;
		}
		if (nDist < ptMonStats->AIParam[2] && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiSetVelocity(hUnit, 0, 100, 0);
			AiRunToTarget(ptGame, hUnit, hTarget);
			return;
		}
	}
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	nNewX = (int)SeedRand(ptSeed, 20) + nX - 30 - 10;
	nNewY = (int)SeedRand(ptSeed, 20) + nY - 10;
	if (AiWalkToPoint(ptGame, hUnit, nNewX, nNewY))
		return;
	nSide = (int)SeedRand(ptSeed, 2);
	nNewX = (int)SeedRand(ptSeed, 20) + nX - 10;
	nNewY = (int)SeedRand(ptSeed, 20) + nY - (nSide ? 1 : -1) * 30 - 10;
	if (AiWalkToPoint(ptGame, hUnit, nNewX, nNewY))
		return;
	nNewX = (int)SeedRand(ptSeed, 20) + nX - 10;
	nNewY = (int)SeedRand(ptSeed, 20) + nY - (nSide ? -1 : 1) * 30 - 10;
	if (AiWalkToPoint(ptGame, hUnit, nNewX, nNewY))
		return;
	AiStand(ptGame, hUnit, 15);
}

struct AISIEGESKILL
{
	int			nSkill;
	int			nArg;
};
static const struct AISIEGESKILL sgatImpSiegeSkills[2] = { { 282, 0 }, { 283, 0 } }; extern const int sgnImpSiegeSkills = sizeof(sgatImpSiegeSkills) / sizeof(sgatImpSiegeSkills[0]);
void __fastcall AiThinkKind16Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nIndex;
	int i;

	nIndex = (int)SeedRand(&hUnit->tSeed, 2);
	for (i = 0; i < 2; i++, nIndex = (nIndex + 1) % 2)
	{
		if (SkillsFindByKey(hUnit, sgatImpSiegeSkills[nIndex].nSkill, -1))
			break;
	}
#line 15248
	D2ASSERTMSG(i < 2, "Imp must have at least one Siege skill");
	ptParms->ptAi->adwParam[1] = sgatImpSiegeSkills[nIndex].nSkill;
	ptParms->ptAi->adwParam[2] = sgatImpSiegeSkills[nIndex].nArg;
}

void __fastcall AiUseSkillNearby(UNIT *hUnit, int nRange, int nSkill, int eMode);
void __fastcall AiThinkKind16(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nDist;
	UNIT *hTarget;
	MONSTATSTXT *aptStats[2];
	UNIT *hOwner;
	int nSkill;
	int nSpread;
	int nX;
	int nY;
	D2SEED *ptSeed;

	if (!StatsGetState(hUnit, 143) || !SUnitGetOwner(ptGame, hUnit))
	{
		AiThinkSet(ptGame, hUnit, MONDATA(hUnit)->ptAi, 0);
		AiStand(ptGame, hUnit, 1);
		return;
	}
	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	hTarget = ptParms->hTarget;
	aptStats[0] = (MONSTATSTXT *)MonsterTblsGetStats(492);
	aptStats[1] = (MONSTATSTXT *)MonsterTblsGetStats(493);
	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (nDist > 24 || (hOwner && (SUnitIsDead(hOwner) || StatsUnitGetAlignment(hOwner) != 2)))
	{
		AiUseSkillNearby(hUnit, aptStats[0]->AIParam[1], 292, MONMODE_SKILL1);
		AiThinkCallRider(hUnit, NULL);
		return;
	}
	if (hTarget)
	{
		if (nDist < aptStats[1]->AIParam[1] && SeedRand(ptSeed, 100) < aptStats[1]->AIParam[2])
		{
			nSkill = (int)ptParms->ptAi->adwParam[1];
			nSpread = (int)ptParms->ptAi->adwParam[2];
			nX = (int)UnitGetX(hTarget);
			nY = (int)UnitGetY(hTarget);
			if (nSpread)
			{
				nX += (int)SeedRand(ptSeed, aptStats[1]->AIParam[3] * 2) - aptStats[1]->AIParam[3];
				nY += (int)SeedRand(ptSeed, aptStats[1]->AIParam[3] * 2) - aptStats[1]->AIParam[3];
			}
			if (nSkill == 282)
			{
				AiUseSkillInMode(ptGame, hUnit, 7, nSkill, hTarget, 0, 0);
				return;
			}
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL2, nSkill, NULL, nX, nY);
			return;
		}
		if (SeedRand(ptSeed, 100) < 50)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL1, hTarget);
			return;
		}
	}
	AiStand(ptGame, hUnit, 20);
}

void __fastcall AiThinkRow226Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	ptParms->ptAi->adwParam[0] = (DWORD)-1;
}

static __inline UNIT *AiThinkGetMount(GAME *ptGame, DWORD dwId)
{
	return SUnitFind(ptGame, UNIT_MONSTER, dwId);
}

void __fastcall AiThinkRow226(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	DWORD dwReach;
	MONSTATSTXT *aptStats[4];
	int i;
	BOOL fWeak;
	UNIT *hMount;
	D2SEED *ptSeed;

	ptSeed = &hUnit->tSeed;
	hTarget = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwReach);
	for (i = 0; i < 4; i++)
		aptStats[i] = (MONSTATSTXT *)MonsterTblsGetStats(i + 492);
	fWeak = (DWORD)MonsterGetLifePercent(hUnit) < aptStats[0]->AIParam[0];
	if (ptParms->ptAi->adwParam[0] != (DWORD)-1 && StatsUnitGetAlignment(hUnit) == 2)
	{
		hMount = AiThinkGetMount(ptGame, ptParms->ptAi->adwParam[0]);
		if (hMount)
		{
			if (!SUnitIsDead(hMount) && !SUnitGetOwner(ptGame, hMount) && StatsUnitGetAlignment(hMount) == 2)
			{
				if (UnitGetProximityMetric(hUnit, hMount) > aptStats[1]->AIParam[0])
					AiWalkToTarget(ptGame, hUnit, hMount, 0);
				else
					AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, 292, hMount, 0, 0);
				return;
			}
			AiThinkCallRider(hUnit, NULL);
		}
	}
	ptParms->ptAi->adwParam[2]--;
	if ((int)ptParms->ptAi->adwParam[2] < 0)
		ptParms->ptAi->adwParam[2] = 0;
	if (hTarget)
	{
		if ((dwReach && fWeak) || (!dwReach && !fWeak && SeedRand(ptSeed, 100) < aptStats[0]->AIParam[2]))
		{
			AiUseSkillNearby(hUnit, aptStats[0]->AIParam[1], 292, MONMODE_SKILL1);
			return;
		}
		if (nDist < aptStats[2]->AIParam[0] && SeedRand(ptSeed, 100) < aptStats[2]->AIParam[1])
		{
			AiWalkAway(ptGame, hUnit, hTarget, 5, FALSE);
			return;
		}
		if ((nDist < aptStats[2]->AIParam[2] && SeedRand(ptSeed, 100) < aptStats[2]->AIParam[3]) || (nDist < aptStats[3]->AIParam[2] && SeedRand(ptSeed, 100) < aptStats[3]->AIParam[3]))
		{
			UNIT *hNear;
			DWORD dwNearReach;

			hNear = AiFindTargetInSight(ptGame, hUnit, &nDist, &dwNearReach);
			if (hNear && (DWORD)AiThinkDistance(hUnit, hNear) < aptStats[2]->AIParam[2])
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 299, hNear, 0, 0);
				return;
			}
			if (SeedRand(ptSeed, 100) < 33)
			{
				AiWalkToTargetStep(ptGame, hUnit, hTarget, 4);
				return;
			}
			AiStepAside(ptGame, hUnit, 12);
			return;
		}
		if (SeedRand(ptSeed, 100) < aptStats[0]->AIParam[3])
		{
			AiStepAside(ptGame, hUnit, 8);
			return;
		}
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkRow216(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	D2SEED *ptSeed;
	int nChance;
	BOOL fReach;

	ptMonStats = ptParms->ptMonStats;
	hUnit->dwFlags0 |= 14;
	ptSeed = &hUnit->tSeed;
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	if (fReach)
	{
		nChance = ptMonStats->AIParam[1];
		if (SeedRand(ptSeed, 100) < (DWORD)nChance)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else
	{
		if (AiThinkSees(hUnit, hTarget) && SeedRand(ptSeed, 100) < ptMonStats->AIParam[3] && (DWORD)AiThinkDistance(hUnit, hTarget) < 10 && (DWORD)AiThinkDistance(hUnit, hTarget) > 2)
		{
			AiUseSkill(ptGame, hUnit, 107, hTarget, 0, 0);
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		else
			AiWalkToDistance(ptGame, hUnit, hTarget, 4, 0);
	}
	if (fReach)
		AiStand(ptGame, hUnit, nChance);
}

void __fastcall AiThinkRow220(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL fReach;
	BOOL fCommand;
	AICOMMAND *ptCommand;
	UNIT *hFound;
	MONSTATSTXT *ptMonStats;
	int nDist;

	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	fCommand = FALSE;
	ptCommand = AiGetCommand(hUnit);
	if (ptCommand)
	{
		if ((int)ptCommand->dwArg3 < ptGame->nFrame)
			AiPopCommand(ptGame, hUnit);
		else if (ptCommand->nCommand == 1)
		{
			hFound = SUnitFind(ptGame, ptCommand->dwArg1, ptCommand->dwArg2);
			if (hFound && !SUnitIsDead(hFound))
			{
				hTarget = hFound;
				nDist = (int)UnitGetProximityMetric(hUnit, hFound);
				fReach = UnitTestPositionClear(hUnit, hFound, 0);
				fCommand = TRUE;
			}
		}
	}
	ptMonStats = ptParms->ptMonStats;
	if (fReach)
	{
		if (!fCommand && SeedRand(&hUnit->tSeed, 100) >= ptMonStats->AIParam[0])
		{
			AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
			return;
		}
		if (SeedRand(&hUnit->tSeed, 1))
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	if (!fCommand && SeedRand(&hUnit->tSeed, 100) >= ptMonStats->AIParam[2])
	{
		AiStand(ptGame, hUnit, ptMonStats->AIParam[3]);
		return;
	}
	AiWalkToTarget(ptGame, hUnit, hTarget, 0);
}

void __fastcall AiThinkRow221(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	BOOL fReach;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nFrame;
	D2SEED *ptSeed;

	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	nFrame = (int)ptAi->adwParam[0];
	ptSeed = &hUnit->tSeed;
	ptMonStats = ptParms->ptMonStats;
	if (nFrame && ptGame->nFrame >= nFrame)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_DEATH, hTarget);
		return;
	}
	if (fReach)
	{
		if (!nFrame)
			ptAi->adwParam[0] = ptMonStats->AIParam[4] + ptGame->nFrame;
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
}

UNIT *__fastcall AiGetHostileAttacker(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall MonsterHasSkill(UNIT *hUnit, int nSkill);
void __fastcall A5Q1MonsterSeen(GAME *ptGame, UNIT *hUnit);
UNIT *__fastcall AiFindHurtMinion(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
UNIT *__fastcall AiFindCalmMinion(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiThinkRow224(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nDist;
	BOOL fReach;
	UNIT *hAttacker;
	AIFINDRECORD tFind;
	UNIT *hFound;
	D2SEED *ptSeed;

	ptAi = ptParms->ptAi;
	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	fReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	hAttacker = AiGetHostileAttacker(ptGame, hUnit);
	if (MonsterTestPrevModeGetHit(hUnit) && ptGame->nFrame > (int)ptAi->adwParam[0] && hAttacker && MonsterHasSkill(hUnit, 290))
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, 290, hAttacker, 0, 0);
		ptAi->adwParam[0] = ptMonStats->AIParam[0] + ptGame->nFrame;
		return;
	}
	if (fReach)
	{
		if (SeedRand(&hUnit->tSeed, 100) < 50)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	}
	A5Q1MonsterSeen(ptGame, hUnit);
	ptSeed = &hUnit->tSeed;
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[4])
	{
		if (nDist < ptMonStats->AIParam[3] - 10)
		{
			AiWalkAway(ptGame, hUnit, hTarget, (BYTE)(ptMonStats->AIParam[3] - nDist), FALSE);
			return;
		}
		if (nDist > ptMonStats->AIParam[3] + 10)
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 5, FALSE);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1] && MonsterHasSkill(hUnit, 291))
	{
		tFind.tDead.hUnit = NULL;
		tFind.tDead.nCount = 0;
		AiFind(ptGame, hUnit, &tFind, AiFindHurtMinion, 1);
		if (tFind.tDead.hUnit && tFind.tDead.nCount)
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL2, 291, tFind.tDead.hUnit, 0, 0);
			return;
		}
	}
	if (SeedRand(ptSeed, 100) > ptMonStats->AIParam[2] && StatsUnitGetAlignment(hUnit) && MonsterHasSkill(hUnit, 295))
	{
		tFind.tUnit.hUnit = NULL;
		tFind.tUnit.nDist = 20;
		hFound = AiFind(ptGame, hUnit, &tFind, AiFindCalmMinion, 1);
		if (hFound)
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, 295, hFound, 0, 0);
			return;
		}
		if (hTarget && SeedRand(ptSeed, 100) > 20)
		{
			AiWalkToTargetPlain(ptGame, hUnit, hTarget);
			return;
		}
	}
	AiStand(ptGame, hUnit, 10);
}

UNIT *__fastcall AiFindHurtMinion(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nLife;

	ptFind->tDead.hUnit = NULL;
	if (hCandidate->eType == UNIT_MONSTER && MonsterUnitGetTypeLocalIndex(hCandidate) == 453 && !SUnitIsDead(hCandidate) && (DWORD)AiThinkDistance(hUnit, hCandidate) <= 24)
	{
		nLife = StatsUnitGetValue(hCandidate, 6);
		if ((int)StatsUnitCalcMaxHp(hCandidate) != nLife)
		{
			ptFind->tDead.hUnit = hCandidate;
			ptFind->tDead.nCount++;
			return hCandidate;
		}
	}
	return NULL;
}

UNIT *__fastcall AiFindCalmMinion(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (SUnitIsHostile(ptGame, hUnit, hCandidate))
		return NULL;
	switch (hCandidate->eType)
	{
	case UNIT_MONSTER:
		if (!SUnitIsDead(hCandidate) && !StatsGetState(hCandidate, 141) && hCandidate->eType == UNIT_MONSTER && MonsterUnitGetTypeLocalIndex(hCandidate) == 453 && hUnit != hCandidate)
			return MonsterUniqueIsCounted(MONDATA(hCandidate)->ptUnique) ? NULL : hCandidate;
		break;
	}
	return NULL;
}

UNIT *__fastcall AiFindCountNestlings(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiThinkRow225(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATSTXT *ptMonStats;
	AIFINDRECORD tFind;
	AIGENERAL *ptAi;
	int nFrame;
	int nElapsed;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	if (nDist > 20)
	{
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
		return;
	}
	tFind.nCount = 0;
	AiFind(ptGame, hUnit, &tFind, AiFindCountNestlings, 1);
	ptAi = ptParms->ptAi;
	nFrame = ptGame->nFrame;
	nElapsed = nFrame - (int)ptAi->adwParam[0];
	if (nElapsed < 0)
		nElapsed = -nElapsed;
	if (tFind.nCount < 25 && nElapsed >= ptMonStats->AIParam[1] && (int)ptAi->adwParam[2] < ptMonStats->AIParam[2])
	{
		ptAi->adwParam[0] = nFrame;
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 302, hTarget, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
}

UNIT *__fastcall AiFindCountNestlings(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (hCandidate->eType == UNIT_MONSTER && MonsterUnitGetTypeLocalIndex(hCandidate) == 453 && MonsterUnitGetTypeLocalIndex(hCandidate) == 461 && !MonsterUnitTestFieldC(hCandidate))
		ptFind->nCount++;
	return NULL;
}

void __fastcall AiThinkKind14(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < 95)
		{
			if (SeedRand(ptSeed, 1))
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
			return;
		}
	}
	else if (SeedRand(ptSeed, 100) < 89)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

static __inline int AiThinkManaCurse(UNIT *hTarget)
{
	if ((int)StatsUnitCalcMaxHp(hTarget) <= (int)StatsUnitCalcMaxMana(hTarget))
		return 7;
	return 6;
}

void __fastcall AiThinkRow222(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL fReach;
	BOOL fCursed;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	fReach = ptParms->fTargetInReach;
	fCursed = FALSE;
	if (hTarget && StatsFindListByMask(hTarget, 32))
		fCursed = TRUE;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (!fCursed && hTarget && SeedRand(ptSeed, 100) < ptMonStats->AIParam[2] && nDist < ptMonStats->AIParam[3])
	{
		AiUseMonCurseCast(ptGame, hUnit, MONMODE_SKILL2, hTarget, 3, AiThinkManaCurse(hTarget));
		return;
	}
	if (fReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}

static __inline int AiThinkPickCurse(UNIT *hUnit, UNIT *hTarget)
{
	if ((int)UnitCalcLifePercent(hTarget) > 80)
		return 0;
	if ((int)UnitCalcLifePercent(hUnit) < 66)
		return 1;
	return AiThinkManaCurse(hTarget);
}

void __fastcall AiThinkRow223(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	BOOL fReach;
	BOOL fCursed;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	fReach = ptParms->fTargetInReach;
	fCursed = FALSE;
	if (hTarget && StatsFindListByMask(hTarget, 32))
		fCursed = TRUE;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (!fCursed && hTarget && SeedRand(ptSeed, 100) < ptMonStats->AIParam[2] && nDist < ptMonStats->AIParam[3])
	{
		AiUseMonCurseCast(ptGame, hUnit, MONMODE_SKILL2, hTarget, 3, AiThinkPickCurse(hUnit, hTarget));
		return;
	}
	if (fReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_SKILL2, hTarget);
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiStepAside(ptGame, hUnit, 12);
			return;
		}
	}
	AiStand(ptGame, hUnit, 15);
}

void __fastcall AiThinkRow227(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;

	ptMonStats = ptParms->ptMonStats;
	if (SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, NULL);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

void __fastcall AiThinkRow228(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL fReach;
	int nDist;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;
	int nLevel;

	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	nDist = ptParms->nDist;
	if (fReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	nLevel = (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 230, -1), 1);
	if (nLevel <= 0)
		nLevel = 1;
	if (nDist < nLevel && SeedRand(ptSeed, 100) < ptMonStats->AIParam[2] && !StatsGetState(hUnit, 12))
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SEQUENCE, 230, hTarget, 0, 0);
		return;
	}
	if (StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, FALSE);
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
	{
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[3]);
}

void __fastcall AiThinkRow229(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (hTarget && ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
			{
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, 215, hTarget, 0, 0);
				return;
			}
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
		AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
	{
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[3]);
}

static const int sganCatapultSkills[5] = { 287, 288, 303, 304, 305 };	  extern const int sgnCatapultSkills = sizeof(sganCatapultSkills) / sizeof(sganCatapultSkills[0]);
BOOL __fastcall SUnitInactiveFindDeadMonster(GAME *ptGame, GAMEROOM *hRoomNear, int nGameX, int nGameY, DWORD dwClassId);
void __fastcall AiThinkRow235(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	ptAi = ptParms->ptAi;
	if (!ptAi->adwParam[2] || SeedRand(ptSeed, 100) < 3)
	{
		GAMERECT atRect[2];
		int nX;
		int nY;
		int nDX;
		int nDY;
		int i;
		GAMEROOM *hRoom;
		BOOL fDead;
		DWORD dwClassId;

		hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 16296
		D2ASSERT(hRoom);
		DungeonRoomCopyRects(hRoom, atRect);
		nX = atRect[0].nX;
		nY = atRect[0].nY;
		nDX = 0;
		nDY = 0;
		MonsterGetTypeDirection(hUnit, &nDX, &nDY);
		dwClassId = hUnit->dwClassId - 19;
		nDX = -nDX;
		nDY = -nDY;
		fDead = FALSE;
		for (i = 0; !fDead && i < 3; i++)
		{
			nX += atRect[0].nWidth * nDX;
			nY += atRect[0].nHeight * nDY;
			fDead = SUnitInactiveFindDeadMonster(ptGame, hRoom, nX, nY, dwClassId);
		}
		if (fDead)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_DEATH, hTarget);
			return;
		}
	}
	if (!ptAi->adwParam[2])
		ptAi->adwParam[2] = 1;
	if ((int)(ptMonStats->AIParam[1] - ptGame->nFrame + ptAi->adwParam[2]) > 0)
	{
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
		return;
	}
	if (hTarget && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		GAMECOORD tSpot;
		int nIndex;

		if ((int)ptAi->adwParam[1] <= 0)
		{
			nIndex = (int)SeedRand(ptSeed, 5);
			ptAi->adwParam[0] = nIndex;
			ptAi->adwParam[1] = ptMonStats->AIParam[4];
		}
		else
		{
			nIndex = (int)ptAi->adwParam[0];
			ptAi->adwParam[1]--;
		}
		tSpot.dwX = (int)UnitGetX(hTarget) + ((int)SeedRand(ptSeed, ptMonStats->AIParam[3] * 2) - ptMonStats->AIParam[3]);
		tSpot.dwY = (int)UnitGetY(hTarget) + ((int)SeedRand(ptSeed, ptMonStats->AIParam[3] * 2) - ptMonStats->AIParam[3]);
		if (CollisnFindSpawnPointStep((GAMEROOM *)UnitGetPathRoom(hUnit), (COLPOINT *)&tSpot, 2, 2053, 3))
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, sganCatapultSkills[nIndex], NULL, (int)tSpot.dwX, (int)tSpot.dwY);
			ptAi->adwParam[2] = ptGame->nFrame;
			return;
		}
		AiStand(ptGame, hUnit, 15);
	}
	else
		AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
}

void __fastcall AiThinkRow244(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	BOOL fReach;
	MONSTATSTXT *ptMonStats;
	int nDist;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	nDist = ptParms->nDist;
	ptSeed = &hUnit->tSeed;
	if (fReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else
	{
		if (nDist < ptMonStats->AIParam[2] && SeedRand(ptSeed, 100) < ptMonStats->AIParam[3])
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SEQUENCE, 308, hTarget, 0, 0);
			return;
		}
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		{
			AiWalkToTarget(ptGame, hUnit, hTarget, 0);
			return;
		}
	}
	AiStand(ptGame, hUnit, 15);
}

BOOL __fastcall A5Q2GetPortal(GAME *ptGame, UNIT *hUnit, UNIT **phPortal);
BOOL __fastcall A5Q2RowStarted(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q2PrisonerSaved(GAME *ptGame, UNIT *hUnused, UNIT *hUnit);
void __fastcall A5Q2OpenPortal(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit);
void __fastcall A5Q2PrisonersSeen(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit);
BOOL __fastcall A5Q2PrisonDoorDead(GAME *ptGame, UNIT *hPlayer, UNIT *hUnit);
#pragma pack(push, 1)
struct AINPCACTIVEMSG
{
	BYTE		bCmd;
	BYTE		bActive;
	DWORD		dwUnitId;
};
#pragma pack(pop)
void __fastcall AiThinkRow245(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hPortal;
	UNIT *hPlayer;
	BOOL fClose;
	struct AINPCACTIVEMSG tMsg;
	D2SEED *ptSeed;

	hPortal = NULL;
	ptSeed = &hUnit->tSeed;
	if (A5Q2GetPortal(ptGame, hUnit, &hPortal))
	{
		if (hPortal && (A5Q2RowStarted(ptGame, hUnit) || (DWORD)AiThinkPointDistance(hUnit, (int)UnitGetX(hPortal), (int)UnitGetY(hPortal)) < 4))
		{
			A5Q2PrisonerSaved(ptGame, NULL, hUnit);
			PathClearSteps(hUnit->ptPath);
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hUnit), hUnit->eType, hUnit->dwId);
			UnitClearCollision(hUnit);
			UnitRoomRemoveUnit(hUnit);
			SUnitFree(ptGame, hUnit);
			return;
		}
		if (hPortal)
		{
			if (SeedRand(ptSeed, 100) < 70)
			{
				AiWalkToTarget(ptGame, hUnit, hPortal, AIMOVE_ALL);
				return;
			}
			if (SeedRand(ptSeed, 100) < 10)
			{
				AiStepAside(ptGame, hUnit, 4);
				return;
			}
			AiStand(ptGame, hUnit, 10);
			return;
		}
	}
	else
	{
		fClose = FALSE;
		hPlayer = AiFindNearPlayer(ptGame, hUnit, &fClose);
		if (hPlayer && hPlayer->eType == UNIT_PLAYER)
		{
			if (A5Q2PrisonDoorDead(ptGame, hPlayer, hUnit))
			{
				A5Q2OpenPortal(ptGame, hPlayer, hUnit);
				if (hUnit->nTargetListNo == 11)
					TargetsAddToFurtherList(ptGame, hUnit, 0, 8);
			}
			else
			{
				A5Q2PrisonersSeen(ptGame, hPlayer, hUnit);
				if (SeedRand(ptSeed, 1000) < 100)
				{
					tMsg.bCmd = 138;
					tMsg.bActive = 1;
					tMsg.dwUnitId = hUnit->dwId;
					SCmdSendNpcActive(SUnitGetClient(hPlayer), (const struct SCMDCOPY6 *)&tMsg);
				}
			}
		}
	}
	AiStand(ptGame, hUnit, 25);
}

void __fastcall A5Q4NpcSeen(GAME *ptGame, UNIT *hUnit);
void __fastcall AiThinkRow241(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nDist;
	BOOL fReach;
	void *hJump;
	void *hSkill;
	UNIT *hCorpse;
	AIFINDRECORD tFind;
	UNIT *hFound;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	fReach = ptParms->fTargetInReach;
	nDist = ptParms->nDist;
	ptSeed = &hUnit->tSeed;
	A5Q4NpcSeen(ptGame, hUnit);
	if (StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, FALSE);
	if (!hTarget)
	{
		hJump = (void *)SkillsFindByKey(hUnit, 292, -1);
		if (hJump && MonsterTestPrevModeGetHit(hUnit))
		{
			AiUseSkillNearby(hUnit, ptMonStats->AIParam[1], (int)SkillsGetNodeType(hJump), (int)SkillsGetNodeMode(hJump));
			return;
		}
		AiStand(ptGame, hUnit, 25);
		return;
	}
	hSkill = (void *)SkillsFindByKey(hUnit, 292, -1);
	if (hSkill && fReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiUseSkillNearby(hUnit, ptMonStats->AIParam[1], (int)SkillsGetNodeType(hSkill), (int)SkillsGetNodeMode(hSkill));
		return;
	}
	if (nDist < ptMonStats->AIParam[4] && SeedRand(ptSeed, 100) < 40 && AiWalkAway(ptGame, hUnit, hTarget, 5, TRUE))
		return;
	hSkill = (void *)SkillsFindByKey(hUnit, 74, -1);
	if (hSkill && SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
	{
		hCorpse = SkillsFindCorpseNear(hUnit, hTarget, 74, (int)SkillsCalcNodeLevel(hUnit, hSkill, 1));
		if (hCorpse && AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 74, hCorpse, 0, 0))
			return;
	}
	if ((SKILL *)SkillsFindByKey(hUnit, 230, -1) && SeedRand(ptSeed, 100) < 60 && nDist < 14)
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SEQUENCE, 230, hTarget, 0, 0);
		return;
	}
	if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[3] && MonsterHasSkill(hUnit, 295))
	{
		tFind.tUnit.hUnit = NULL;
		tFind.tUnit.nDist = 25;
		hFound = AiFind(ptGame, hUnit, &tFind, AiFindCalmMinion, 1);
		if (hFound)
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, 295, hFound, 0, 0);
			return;
		}
		if (MonsterHasRoom(528, (GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), FALSE))
		{
			AISPAWNCLASS(ptParms->ptAi) = (int)MonsterResolvePopulationIndex(UnitGetPathRoom(hUnit), 453);
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 302, hTarget, 0, 0);
			return;
		}
		AiStepAside(ptGame, hUnit, 6);
		return;
	}
	if ((SKILL *)SkillsFindByKey(hUnit, 230, -1) && nDist < 14)
	{
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SEQUENCE, 230, hTarget, 0, 0);
		return;
	}
	if (SeedRand(ptSeed, 100) < 60)
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
	AiStand(ptGame, hUnit, 5);
}

BOOL __fastcall A5Q5IsActivatable(GAME *ptGame);
int __fastcall A5Q5GetPortals(GAME *ptGame);
void __fastcall AiThinkRow247(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	if (A5Q5IsActivatable(ptGame) && !A5Q5GetPortals(ptGame) && !StatsGetState(hUnit, 146))
	{
		DungeonRoomSetHold((GAMEROOM *)UnitGetPathRoom(hUnit), 0);
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 302, NULL, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit));
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

BOOL __fastcall A5Q5NotActivatable(GAME *ptGame);
BOOL __fastcall AiThinkSameLevel(UNIT *hUnit, UNIT *hTarget);
static __inline void __fastcall AiThinkKorlic(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static __inline void __fastcall AiThinkMadawc(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
static void __fastcall AiThinkTalic(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);

void __fastcall AiThinkRow248(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	switch (hUnit->dwClassId)
	{
	case 540:
		AiThinkKorlic(ptGame, hUnit, ptParms);
		break;
	case 541:
		AiThinkMadawc(ptGame, hUnit, ptParms);
		break;
	case 542:
		AiThinkTalic(ptGame, hUnit, ptParms);
		break;
	}
}

BOOL __fastcall AiThinkSameLevel(UNIT *hUnit, UNIT *hTarget)
{
#line 16696
	D2ASSERT(hUnit);
	D2ASSERT(hTarget);
	return DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hUnit)) == DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hTarget));
}

static __inline void __fastcall AiThinkKorlic(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nBest;
	int nCount;
	BOOL fReach;
	D2SEED *ptSeed;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nLength;
	int nDistance;
	MONMODECHANGE tReq;

	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (!A5Q5NotActivatable(ptGame) && !StatsGetState(hUnit, 54))
	{
		hTarget = ptParms->hTarget;
		if (!hTarget)
			hTarget = AiThinkFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiThinkSameLevel);
		if (hTarget)
		{
			fReach = UnitTestPositionClear(hUnit, hTarget, 0);
			if ((int)UnitGetProximityMetric(hUnit, hTarget) < ptMonStats->AIParam[0] && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
			{
#line 16735
				D2ASSERTMSG(MonsterHasSkill(hUnit, 151), "AiHasSkill(hUnit, SKILL_WHIRLWIND)");
				nX = (int)UnitGetX(hTarget);
				nY = (int)UnitGetY(hTarget);
				nDX = nX - (int)UnitGetX(hUnit);
				nDY = nY - (int)UnitGetY(hUnit);
				nDistance = (int)UnitUtilGetDistance(hUnit, nX, nY);
				nLength = nDistance ? nDistance : 1;
				nDX = ptMonStats->AIParam[3] * nDX / nLength;
				nDY = ptMonStats->AIParam[3] * nDY / nLength;
				MonsterModeInit(hUnit, MONMODE_SEQUENCE, &tReq);
				UnitSetSkillThirdCached(hUnit, (SKILL *)SkillsFindByKey(hUnit, 151, -1));
				PathSetStopDistance(hUnit->ptPath, 1);
				tReq.bPathType = 100;
				tReq.nX = nDX + nX;
				tReq.nY = nDY + nY;
				MonsterModeSet(ptGame, &tReq, FALSE);
				return;
			}
			if (fReach)
			{
				if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
				{
					if (SeedRand(ptSeed, 2))
					{
						AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
						return;
					}
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
					return;
				}
			}
			else
			{
				AiWalkToTargetPlain(ptGame, hUnit, hTarget);
				AiThinkIn(ptGame, hUnit, 10);
				return;
			}
		}
	}
	AiStand(ptGame, hUnit, 25);
}

static __inline void __fastcall AiThinkMadawc(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nBest;
	int nCount;
	BOOL fReach;
	D2SEED *ptSeed;
	int nDist;

	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (!A5Q5NotActivatable(ptGame))
	{
		hTarget = AiThinkFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiThinkSameLevel);
		if (hTarget)
		{
			fReach = UnitTestPositionClear(hUnit, hTarget, 0);
			nDist = (int)UnitGetProximityMetric(hUnit, hTarget);
			if (fReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[3] && AiWalkAway(ptGame, hUnit, hTarget, ptMonStats->AIParam[4], TRUE))
			{
				AiThinkIn(ptGame, hUnit, 25);
				return;
			}
			if (!StatsGetState(hUnit, 26) && SeedRand(ptSeed, 100) < ptMonStats->AIParam[2] && AiUseSkillInMode(ptGame, hUnit, 7, 138, NULL, 0, 0))
				return;
			if (nDist < ptMonStats->AIParam[0] && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1] && AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget))
				return;
			if (nDist >= ptMonStats->AIParam[0] && AiWalkToTargetStep(ptGame, hUnit, hTarget, (BYTE)(nDist - ptMonStats->AIParam[0])))
				return;
			AiStand(ptGame, hUnit, 10);
			return;
		}
	}
	AiStand(ptGame, hUnit, 25);
}

static void __fastcall AiThinkTalic(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	int nBest;
	int nCount;
	BOOL fReach;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (!A5Q5NotActivatable(ptGame))
	{
		hTarget = AiThinkFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiThinkSameLevel);
		if (hTarget)
		{
			fReach = UnitTestPositionClear(hUnit, hTarget, 0);
			if ((int)UnitGetProximityMetric(hUnit, hTarget) < ptMonStats->AIParam[0] && SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
			{
#line 16881
				D2ASSERTMSG(MonsterHasSkill(hUnit, 143), "AiHasSkill(hUnit, SKILL_LEAPATTACK)");
				AiUseSkill(ptGame, hUnit, 143, hTarget, 0, 0);
				return;
			}
			if (fReach)
			{
				if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
				{
					if (SeedRand(ptSeed, 2))
					{
						AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
						return;
					}
					AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
					return;
				}
			}
			else
			{
				AiWalkToTargetPlain(ptGame, hUnit, hTarget);
				AiThinkIn(ptGame, hUnit, 10);
				return;
			}
		}
	}
	AiStand(ptGame, hUnit, 25);
}

static const int sganThroneWaves[5] = { 673, 674, 675, 676, 677 };	  extern const int sgnThroneWaves = sizeof(sganThroneWaves) / sizeof(sganThroneWaves[0]);
struct AISUPERUNIQUE
{
	BYTE		unobserved_00[180];
	DWORD		dwClass;
};

static __inline void AiThinkSpawnWave(UNIT *hUnit, AIPARMS *ptParms, int nUnique)
{
	void *hSkill;
	GAME *ptGame;

	SkillsSetSkillLevel(hUnit, 286, 1, 0);
	hSkill = (void *)SkillsFindByKey(hUnit, 286, -1);
#line 16956
	D2ASSERT(hSkill);
	SkillsSetNodeScratchC(hSkill, nUnique);
	ptGame = SUnitGetGame(hUnit);
	AiUseSkillInMode(ptGame, hUnit, 10, 286, NULL, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit) + 13);
	ptParms->ptAi->adwParam[0]++;
	ptParms->ptAi->adwParam[2] = ptGame->nFrame + 100;
	ptParms->ptAi->adwParam[1] |= 2;
	ptParms->ptAi->adwParam[1] &= ~1;
}

void __fastcall SUnitMsgCmdA4(UNIT *hUnit, int nValue);
void __fastcall AiThinkRow249(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nWave;
	AIFINDRECORD tFind;
	int nUnique;
	DWORD dwClass;
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;

	if (ptGame->nFrame < (int)ptParms->ptAi->adwParam[2])
	{
		AiStand(ptGame, hUnit, ptGame->nFrame - (int)ptParms->ptAi->adwParam[2]);
		return;
	}
	nWave = (int)ptParms->ptAi->adwParam[0];
	tFind.tNearest.hUnit = NULL;
	tFind.tNearest.nMax = 64;
	tFind.tNearest.nCount = 0;
	tFind.tNearest.nDist = 64;
	AiFind(ptGame, hUnit, &tFind, NULL, 3);
	if (!tFind.tNearest.nCount)
	{
		if (!(ptParms->ptAi->adwParam[1] & 1))
		{
			if (nWave >= 0 && nWave < 5)
			{
				nUnique = sganThroneWaves[nWave] - 612;
				dwClass = ((struct AISUPERUNIQUE *)MonsterTblsGetSuperUnique(nUnique))->dwClass;
				SUnitMsgCmdA4(hUnit, dwClass);
				switch (dwClass)
				{
				case 62:
					SUnitMsgCmdA4(hUnit, 23);
					break;
				case 105:
					SUnitMsgCmdA4(hUnit, 381);
					break;
				}
			}
			AiUseSkillInMode(ptGame, hUnit, 10, 285, hUnit, 0, 0);
			ptParms->ptAi->adwParam[1] |= 1;
			ptParms->ptAi->adwParam[2] = ptGame->nFrame + 250;
			SUnitSetEvent(hUnit, 15, NULL);
			return;
		}
		if (nWave >= 5)
		{
			MonsterChangeClass(ptGame, hUnit, 559, 1);
			AiThinkSet(ptGame, hUnit, MONDATA(hUnit)->ptAi, 0);
			StatsUnitSetActiveStateBit(hUnit, 142, TRUE);
			AiStand(ptGame, hUnit, 5);
			return;
		}
		AiThinkSpawnWave(hUnit, ptParms, sganThroneWaves[nWave]);
		if (nWave == 4)
			SUnitMsgCmdA4(hUnit, 559);
		return;
	}
	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	if (hTarget && !StatsGetState(hTarget, 60) && SeedRand(&hUnit->tSeed, 100) < ptMonStats->AIParam[0])
	{
		AiUseSkillInMode(ptGame, hUnit, 10, 87, hTarget, 0, 0);
		return;
	}
	AiStand(ptGame, hUnit, 10);
}

UNIT *__fastcall AiFindChamberPortal(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall A5Q6OpenChamber(GAME *ptGame);
void __fastcall AiThinkRow257(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	AIFINDRECORD tFind;
	UNIT *hFound;

	ptMonStats = ptParms->ptMonStats;
	tFind.tUnit.hUnit = NULL;
	tFind.tUnit.nDist = 25;
	hFound = AiFind(ptGame, hUnit, &tFind, AiFindChamberPortal, 1);
	if (hFound)
	{
		if (UnitGetProximityMetric(hUnit, hFound) < ptMonStats->AIParam[0])
		{
			A5Q6OpenChamber(ptGame);
			StatsUnitSetActiveStateBit(hUnit, 146, TRUE);
			PathClearSteps(hUnit->ptPath);
			EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
			DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hUnit), hUnit->eType, hUnit->dwId);
			UnitClearCollision(hUnit);
			UnitRoomRemoveUnit(hUnit);
			SUnitFree(ptGame, hUnit);
			return;
		}
		AiSetVelocity(hUnit, 1, 0, 0);
		AiWalkToTargetPlain(ptGame, hUnit, hFound);
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

UNIT *__fastcall AiFindChamberPortal(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	if (hCandidate->eType != 2 || hCandidate->dwClassId != 563)
		return NULL;
	if ((int)UnitGetProximityMetric(hCandidate, hUnit) > ptFind->tUnit.nDist)
		return NULL;
	return hCandidate;
}

void __fastcall AiThinkRow251(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	int nDist;
	MONSTATSTXT *ptMonStats;
	BOOL fNeutral;
	DWORD dwMode;
	BOOL fCast;

	hTarget = ptParms->hTarget;
	nDist = ptParms->nDist;
	ptMonStats = ptParms->ptMonStats;
	if (!hTarget)
	{
		AiStand(ptGame, hUnit, 25);
		return;
	}
	dwMode = hTarget->dwMode;
	fNeutral = FALSE;
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		fNeutral = dwMode == PLRMODE_NEUTRAL;
		break;
	case UNIT_MONSTER:
		fNeutral = dwMode == MONMODE_NEUTRAL;
		break;
	}
	fCast = FALSE;
	if (fNeutral)
	{
		ptParms->ptAi->adwParam[0]++;
		fCast = (int)ptParms->ptAi->adwParam[0] > ptMonStats->AIParam[1];
	}
	if (!fNeutral || fCast)
	{
		ptParms->ptAi->adwParam[0] = 0;
		if (fCast)
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 284, hTarget, 0, 0);
			return;
		}
	}
	if ((nDist <= ptMonStats->AIParam[2] || !SUnitMoveToRoom(ptGame, hUnit, (GAMEROOM *)UnitGetPathRoom(hTarget), (int)UnitGetX(hTarget), (int)UnitGetY(hTarget), FALSE, FALSE)) && nDist > ptMonStats->AIParam[0])
	{
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

void __fastcall AiThinkRow259(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hOwner;
	UNIT *hTarget;
	AIGENERAL *ptAi;
	BOOL fReach;
	MONSTATSTXT *ptMonStats;
	int nRange;
	D2SEED *ptSeed;
	int nFrames;

	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (!hOwner || SUnitIsDead(hOwner))
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	hTarget = ptParms->hTarget;
	ptAi = ptParms->ptAi;
	fReach = ptParms->fTargetInReach;
	ptMonStats = ptParms->ptMonStats;
	ptSeed = &hUnit->tSeed;
	if (!ptAi->adwParam[2])
	{
		nRange = ptMonStats->AIParam[2];
		nFrames = 25 * ((int)SeedRand(ptSeed, nRange) + nRange);
		ptParms->ptAi->adwParam[2] = ptGame->nFrame + nFrames;
	}
	if (ptGame->nFrame > (int)ptParms->ptAi->adwParam[2])
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	if (fReach && SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	AiStand(ptGame, hUnit, ptMonStats->AIParam[1]);
}

void __fastcall AiThinkRow264(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	UNIT *hTarget;
	D2SEED *ptSeed;

	ptMonStats = ptParms->ptMonStats;
	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (hTarget && ptParms->fTargetInReach)
	{
		if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[0])
		{
			if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[2])
				AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK2, 97, hTarget, 0, 0);
			else
				AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		}
		else
			AiStand(ptGame, hUnit, ptMonStats->AIParam[2]);
	}
	else if (SeedRand(ptSeed, 100) < ptMonStats->AIParam[1])
		AiWalkToTargetPlain(ptGame, hUnit, hTarget);
	AiThinkIn(ptGame, hUnit, ptMonStats->AIParam[3]);
}

UNIT *__fastcall AiFindEMonstTarget(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind);
void __fastcall AiThinkRow252(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	MONSTATSTXT *ptMonStats;
	int nDist;
	AIFINDRECORD tFind;
	UNIT *hFound;

	hTarget = ptParms->hTarget;
	ptMonStats = ptParms->ptMonStats;
	nDist = ptParms->nDist;
	if (hTarget && ptParms->fTargetInReach)
	{
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
		return;
	}
	tFind.tUnit.hUnit = NULL;
	tFind.tUnit.nDist = 25;
	hFound = AiFind(ptGame, hUnit, &tFind, AiFindEMonstTarget, 1);
	if (hFound)
	{
		if (UnitTestPositionClear(hUnit, hFound, 0))
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, 300, hFound, 0, 0);
			return;
		}
		AiWalkToTargetPlain(ptGame, hUnit, hFound);
		return;
	}
	if (nDist < ptMonStats->AIParam[0])
	{
		AiWalkAway(ptGame, hUnit, hTarget, ptMonStats->AIParam[1], FALSE);
		return;
	}
	AiStand(ptGame, hUnit, 25);
}

BOOL __fastcall SkillsEMonstValidTarget(void *pUnused, UNIT *hUnit);
UNIT *__fastcall AiFindEMonstTarget(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	DWORD dwDist;

	if (!SkillsEMonstValidTarget(hUnit, hCandidate))
		return NULL;
	dwDist = AiThinkDistance(hUnit, hCandidate);
	if (dwDist > 25)
		return NULL;
	return hCandidate;
}

void __fastcall AiSetParams(AIGENERAL *ptAi, int nParam0, int nParam1, int nParam2)
{
	if (!ptAi)
		return;
	if (nParam0 != AIPARAM_KEEP)
		ptAi->adwParam[0] = (DWORD)nParam0;
	if (nParam1 != AIPARAM_KEEP)
		ptAi->adwParam[1] = (DWORD)nParam1;
	if (nParam2 != AIPARAM_KEEP)
		ptAi->adwParam[2] = (DWORD)nParam2;
}

BOOL __fastcall AiThinkKindApplies(UNIT *hUnit, MONSTATSTXT *ptMonStats, int nKind, BOOL bUnique)
{
	if (!nKind)
		return TRUE;
	if (nKind != 10 && nKind != 11 && nKind != 12)
		return TRUE;
	if (bUnique && MonsterUniqueIsSuperUnique(MONDATA(hUnit)->ptUnique))
		return FALSE;
	return (BOOL)UnitTestMonsterCombinedFlag((UNIT *)hUnit->dwClassId);
}
struct AITHINKROW
{
 	int			nIdle;
 	PFNAITHINK	pfnThinkInit;
 	PFNAITHINK	pfnThink;
 	PFNAITHINK	pfnThinkOut;
};
typedef struct AITHINKROW AITHINKROW;

void __fastcall AiThinkBaal(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkBaalOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkKind14(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkKind16(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkKind16Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow194(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow194Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow197(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow197Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow198(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow200(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow201(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow202(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow203(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow203Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow204(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow205(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow206(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow206Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow207(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow209(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow215(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow216(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow217(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow220(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow221(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow222(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow223(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow224(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow225(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow226(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow226Init(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow227(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow228(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow229(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow235(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow238(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow241(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow244(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow245(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow247(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow248(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow249(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow251(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow252(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow257(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow259(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow263(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);
void __fastcall AiThinkRow264(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms);

static AITHINKROW sgatAiThinks[AITHINK_ROWS + AITHINK_SPECIALS] =
{
	{ 0, NULL, NULL, NULL },
	{ 1, NULL, AiThinkSkeleton, NULL },
	{ 1, NULL, AiThinkZombie, NULL },
	{ 1, NULL, AiThinkAfflicted, NULL },
	{ 1, NULL, AiThinkFoulCrow, NULL },
	{ 1, NULL, AiThinkFallen, NULL },
	{ 1, NULL, AiThinkBrute, NULL },
	{ 1, NULL, AiThinkSandRaider, NULL },
	{ 1, NULL, NULL, NULL },
	{ 1, NULL, AiThinkGhost, NULL },
	{ 1, NULL, AiThinkDarkHunter, NULL },
	{ 1, NULL, AiThinkDuneBeast, NULL },
	{ 1, NULL, AiThinkMoonClan, NULL },
	{ 1, NULL, AiThinkFallenShaman, NULL },
	{ 1, NULL, AiThinkQuillRat, NULL },
	{ 4, NULL, AiThinkSandMaggot, AiThinkSandMaggotOut },
	{ 1, NULL, AiThinkTombViper, NULL },
	{ 1, NULL, AiThinkSandLeaper, NULL },
	{ 1, NULL, AiThinkHuntress, NULL },
	{ 1, NULL, AiThinkItchies, NULL },
	{ 1, NULL, AiThinkDungSoldier, NULL },
	{ 1, NULL, AiThinkDriedCorpse, NULL },
	{ 1, NULL, AiThinkHollowOne, NULL },
	{ 1, NULL, NULL, NULL },
	{ 1, NULL, AiThinkCarrionBird, NULL },
	{ 1, NULL, AiThinkSucker, NULL },
	{ 1, NULL, AiThinkGloam, NULL },
	{ 1, NULL, AiThinkArach, NULL },
	{ 1, NULL, AiThinkThornedHulk, NULL },
	{ 2, NULL, AiThinkGhoulLord, NULL },
	{ 1, NULL, AiThinkDesertWing, AiThinkDesertWingOut },
	{ 2, NULL, AiThinkRatManHitAndBackOff, NULL },
	{ 0, NULL, AiThinkDeckardCain, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNone, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkHellMeteor, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 1, NULL, AiThinkAndariel, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkDarkRanger, NULL },
	{ 1, NULL, AiThinkDarkSpearwoman, NULL },
	{ 1, NULL, AiThinkSkeletonArcher, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNone, NULL },
	{ 1, NULL, AiThinkSandMaggotYoung, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkBlunderbore, NULL },
	{ 1, NULL, AiThinkSandMaggotEgg, NULL },
	{ 0, NULL, AiThinkNpcCommandOrPath, NULL },
	{ 0, NULL, AiThinkNpcCommandOrPath, NULL },
	{ 0, NULL, AiThinkNpcCommandOrPath, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpcCommandOrPath, NULL },
	{ 0, NULL, AiThinkStandOrSkillMode, NULL },
	{ 0, NULL, AiThinkStandOrSkillMode, NULL },
	{ 1, AiThinkSuckerNestInit, AiThinkFoulCrowNest, NULL },   /* FIT: names AiThinkSuckerNestInit, the right function is AiThinkFoulCrowNestInit */
	{ 0, NULL, AiThinkNpc, NULL },
	{ 1, NULL, AiThinkDuriel, NULL },
	{ 2, NULL, AiThinkRatManHitAndBackOff, NULL },
	{ 1, NULL, NULL, NULL },
	{ 1, NULL, NULL, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, AiThinkSuckerNestInit, AiThinkMummyGenerator, NULL },
	{ 1, NULL, AiThinkHollowOne, NULL },
	{ 1, NULL, AiThinkAttackThenDie, NULL },
	{ 1, NULL, AiThinkAttackThenDie, NULL },
	{ 1, NULL, AiThinkAttackThenDie, NULL },
	{ 1, NULL, AiThinkAttackThenDie, NULL },
	{ 1, NULL, AiThinkFlyingScimitar, NULL },
	{ 1, NULL, AiThinkZakarumite, NULL },
	{ 1, NULL, AiThinkSexton, NULL },
	{ 1, NULL, AiThinkMephisto, NULL },
	{ 0, NULL, AiThinkDiablo, AiThinkDiabloOut },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 5, NULL, AiThinkSwampDweller, AiThinkSwampDwellerOut },
	{ 1, NULL, AiThinkSummoner, NULL },
	{ 0, NULL, AiThinkTyrael, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 1, NULL, AiThinkIzual, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 1, NULL, AiThinkWaterWatcherLimb, NULL },
	{ 1, NULL, AiThinkWaterWatcherHead, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNavi, NULL },
	{ 1, AiThinkBloodravenInit, AiThinkBloodraven, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkRogueScout, NULL },
	{ 0, NULL, AiThinkHireling, AiThinkResetThinkOut },
	{ 1, NULL, AiThinkAttackInSight, NULL },
	{ 1, NULL, AiThinkGargoyleTrap, NULL },
	{ 1, NULL, AiThinkReturnedMage, NULL },
	{ 1, NULL, AiThinkRatManShaman, AiThinkResetThinkOut },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkSandMaggotQueen, NULL },
	{ 0, NULL, AiThinkFollowOwner, NULL },
	{ 0, NULL, AiThinkFollowOwner, NULL },
	{ 0, NULL, AiThinkFollowOwner, NULL },
	{ 0, NULL, AiThinkFollowOwner, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkNpcCommandOrPath, NULL },
	{ 1, NULL, AiThinkDuneBeast, NULL },
	{ 0, NULL, AiThinkNpcCommandOrPath, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 1, NULL, AiThinkFleshSpawner, NULL },
	{ 1, NULL, AiThinkFleshBeast, NULL },
	{ 1, NULL, AiThinkGroper, NULL },
	{ 1, NULL, AiThinkCorpulent, NULL },
	{ 1, NULL, AiThinkDoomKnight, NULL },
	{ 1, NULL, AiThinkAbyssKnight, NULL },
	{ 1, NULL, AiThinkOblivionKnight, NULL },
	{ 1, NULL, AiThinkQuillBear, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, AiThinkSpawnBatchInit, AiThinkSpawnBatch, NULL },
	{ 2, NULL, AiThinkTrapFireBolt, NULL },
	{ 1, NULL, AiThinkTrapAlignedX, NULL },
	{ 1, NULL, AiThinkTrapAlignedY, NULL },
	{ 2, NULL, AiThinkTrapPoison, NULL },
	{ 2, NULL, AiThinkTrapFireBolt, NULL },
	{ 0, NULL, AiThinkKaelan, NULL },
	{ 1, AiThinkSpawnWhenNearInit, AiThinkSpawnWhenNear, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, AiThinkSuckerNestInit, AiThinkSuckerNest, NULL },
	{ 0, NULL, AiThinkHireling, AiThinkResetThinkOut },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, AiThinkStandUntilExpiredInit, AiThinkStandUntilExpired, NULL },
	{ 1, NULL, AiThinkCouncilMember, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 2, NULL, AiThinkHydra, NULL },
	{ 2, NULL, AiThinkHydra, NULL },
	{ 2, NULL, AiThinkHydra, NULL },
	{ 1, NULL, AiThinkPillar, NULL },
	{ 1, NULL, AiThinkAttackOnceThenDie, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkFollowOwner, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkHireling, AiThinkResetThinkOut },
	{ 1, NULL, AiThinkBalrog, NULL },
	{ 1, NULL, AiThinkSkeleton, NULL },
	{ 1, NULL, AiThinkReturnedMage, NULL },
	{ 1, NULL, AiThinkGriswold, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkTyrael, NULL },
	{ 1, NULL, AiThinkYoungdiablo, NULL },
	{ 1, NULL, AiThinkTrapNova, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkLightningSpire, NULL },
	{ 1, NULL, AiThinkFireTower, NULL },
	{ 1, NULL, AiThinkSlinger, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkReturnedMage, NULL },
	{ 1, NULL, AiThinkReturnedMage, NULL },
	{ 1, NULL, AiThinkReturnedMage, NULL },
	{ 1, NULL, AiThinkSkeleton, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkSlinger, NULL },
	{ 2, NULL, AiThinkRatManBackOffInSight, NULL },
	{ 1, NULL, AiThinkAttackOnce, NULL },
	{ 1, NULL, AiThinkTheSmith, NULL },
	{ 1, NULL, AiThinkTrappedSoul, NULL },
	{ 1, NULL, AiThinkTrappedSoul, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkTyrael, NULL },
	{ 1, NULL, AiThinkRatManHitAndBackOff, NULL },
	{ 0, NULL, AiThinkWait, NULL },   /* FIT: names AiThinkWait, the right function is AiThinkBuffy */
	{ 1, NULL, AiThinkTheSmith, NULL },
	{ 0, AiThinkRow194Init, AiThinkRow194, NULL },
	{ 1, AiThinkRow194Init, AiThinkRow194, NULL },
	{ 1, AiThinkRow194Init, AiThinkRow194, NULL },
	{ 0, AiThinkRow197Init, AiThinkRow197, NULL },
	{ 0, NULL, AiThinkRow198, NULL },
	{ 1, AiThinkRow194Init, AiThinkRow194, NULL },
	{ 1, AiThinkRow194Init, AiThinkRow200, NULL },
	{ 2, NULL, AiThinkRow201, NULL },
	{ 2, NULL, AiThinkRow202, NULL },
	{ 2, AiThinkRow203Init, AiThinkRow203, NULL },
	{ 0, NULL, AiThinkRow204, NULL },
	{ 0, NULL, AiThinkRow205, NULL },
	{ 2, AiThinkRow206Init, AiThinkRow206, NULL },
	{ 2, AiThinkRow206Init, AiThinkRow207, NULL },
	{ 2, AiThinkRow206Init, AiThinkRow207, NULL },
	{ 0, NULL, AiThinkRow209, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkFollowOwner, NULL },
	{ 0, NULL, AiThinkFollowOwner, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkRow215, NULL },
	{ 1, NULL, AiThinkRow216, NULL },
	{ 1, NULL, AiThinkRow217, NULL },
	{ 1, NULL, AiThinkBrute, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkRow220, NULL },
	{ 1, AiThinkNone, AiThinkRow221, NULL },   /* FIT: names AiThinkNone, the right function is AiThinkRow221Init */
	{ 1, NULL, AiThinkRow222, NULL },
	{ 1, NULL, AiThinkRow223, NULL },
	{ 1, NULL, AiThinkRow224, NULL },
	{ 1, AiThinkSuckerNestInit, AiThinkRow225, NULL },
	{ 1, AiThinkRow226Init, AiThinkRow226, NULL },
	{ 1, NULL, AiThinkRow227, NULL },
	{ 1, NULL, AiThinkRow228, NULL },
	{ 1, NULL, AiThinkRow229, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 1, NULL, AiThinkRow235, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkTyrael, NULL },
	{ 2, AiThinkNone, AiThinkRow238, NULL },   /* FIT: names AiThinkNone, the right function is AiThinkNpcBarbInit */
	{ 2, AiThinkNone, AiThinkRow238, NULL },   /* FIT: names AiThinkNone, the right function is AiThinkNpcBarbInit */
	{ 0, NULL, AiThinkWait, NULL },
	{ 2, AiThinkNone, AiThinkRow241, AiThinkResetThinkOut },   /* FIT: names AiThinkNone, the right function is AiThinkNihlathakInit */
	{ 0, NULL, AiThinkDeckardCain, NULL },
	{ 1, AiThinkMinionNestInit, AiThinkMinionNest, NULL },
	{ 1, NULL, AiThinkRow244, NULL },
	{ 2, NULL, AiThinkRow245, NULL },
	{ 0, NULL, AiThinkNpc, NULL },
	{ 0, NULL, AiThinkRow247, NULL },
	{ 2, NULL, AiThinkRow248, NULL },
	{ 2, AiThinkNone, AiThinkRow249, NULL },   /* FIT: names AiThinkNone, the right function is AiThinkBaalThroneInit */
	{ 0, NULL, AiThinkBaal, AiThinkBaalOut },
	{ 1, NULL, AiThinkRow251, NULL },
	{ 1, NULL, AiThinkRow252, NULL },
	{ 1, NULL, AiThinkFleshBeast, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkCouncilMember, NULL },
	{ 1, NULL, AiThinkBalrog, NULL },
	{ 1, NULL, AiThinkRow257, NULL },
	{ 0, NULL, AiThinkHireling, AiThinkResetThinkOut },
	{ 1, NULL, AiThinkRow259, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, AiThinkRow263, AiThinkBaalOut },
	{ 1, NULL, AiThinkRow264, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 0, NULL, NULL, NULL },
	{ 0, NULL, AiThinkWait, NULL },
	{ 1, NULL, AiThinkCircleTarget, NULL },
	{ 1, AiThinkPatrolInit, AiThinkPatrol, NULL },
	{ 0, NULL, AiThinkHireling, AiThinkResetThinkOut },
	{ 0, NULL, AiThinkRogueScout, NULL },
	{ 0, NULL, AiThinkFightOutOfTown, NULL },
	{ 0, NULL, AiThinkFollowOwner, NULL },
	{ 1, NULL, AiThinkAttackInSight, NULL },
	{ 1, NULL, AiThinkGroupMember, NULL },
	{ 1, NULL, AiThinkAttackOrStepAside, NULL },
	{ 1, AiThinkFleeInit, AiThinkFlee, NULL },
	{ 0, NULL, AiThinkChargeUnit, NULL },
	{ 1, NULL, AiThinkGuardPlace, NULL },
	{ 1, NULL, AiThinkKind14, NULL },
	{ 1, NULL, AiThinkRow221, NULL },
	{ 1, AiThinkKind16Init, AiThinkKind16, NULL },
	{ 2, NULL, AiThinkAttackOrStepAside, NULL },
};

#define sgptAiThinkSpecials (&sgatAiThinks[AITHINK_ROWS])

void __fastcall AiThinkSet(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, int nKind)
{
	const AITHINKROW *ptAiThink;
	const AITHINKROW *ptCurrent;
	MONSTATSTXT *ptMonStats;
	DWORD dwClass;

	PFNAITHINK pfnFunction;
	int i;

#line 17758
	D2WARN(! StatsGetState (hUnit, UNIT_STATE_UNINTERRUPTABLE));
	if (!ptGame || !hUnit || !ptAi || nKind >= AITHINK_SPECIALS || hUnit->eType != UNIT_MONSTER)
		return;
	dwClass = hUnit->dwClassId;
	if ((int)dwClass >= 575)
		nKind = 1;
	if (ptAi->pfnAi)
	{
		int nThink = ptAi->nThinkKind;
		ptMonStats = MONDATA(hUnit)->ptMonStats;
		if (nThink && AiThinkKindApplies(hUnit, ptMonStats, nThink, FALSE))
			ptCurrent = &sgptAiThinkSpecials[nThink];
		else
			ptCurrent = &sgatAiThinks[ptMonStats->nBaseId];
		if (ptAi->pfnAi == ptCurrent->pfnThink && ptCurrent->pfnThinkOut)
		{
			ptAi->nThinkKind = nKind;
			ptAi->pfnAi = ptCurrent->pfnThinkOut;
			return;
		}
	}
	memset(ptAi->adwParam, 0, sizeof(ptAi->adwParam));
	AiClearCommands(ptGame, hUnit);
	ptMonStats = MONDATA(hUnit)->ptMonStats;
	if (nKind && AiThinkKindApplies(hUnit, ptMonStats, nKind, FALSE))
		ptAiThink = &sgptAiThinkSpecials[nKind];
	else
		ptAiThink = &sgatAiThinks[ptMonStats->nBaseId];
	if (!ptAiThink)
		return;
	if (ptAiThink->pfnThinkInit)
	{ AIPARMS tAiParms;
		memset(&tAiParms, 0, sizeof(tAiParms));
		tAiParms.ptAi = ptAi;
		tAiParms.ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(dwClass);
#line 17813
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptAiThink->pfnThinkInit), "ptAiThink->pfnThinkInit");
		ptAiThink->pfnThinkInit(ptGame, hUnit, &tAiParms);
	}
	pfnFunction = ptAiThink->pfnThink;
	if (!pfnFunction)
	{
		if (!nKind)
			pfnFunction = AiThinkDefault;
		else
			pfnFunction = AiThinkWait;
	}
	ptAi->nThinkKind = nKind;
	ptAi->pfnAi = pfnFunction;
#line 17830
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnFunction), "pfnFunction");
}

void __fastcall AiThinkDefault(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hTarget;
	D2SEED *ptSeed;

	hTarget = ptParms->hTarget;
	ptSeed = &hUnit->tSeed;
	if (ptParms->fTargetInReach)
	{
		if ((SeedNext(ptSeed) & 255) < 128)
		{
			AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK1, hTarget);
			return;
		}
	}
	else if ((SeedNext(ptSeed) & 255) < 153)
	{
		AiWalkToTarget(ptGame, hUnit, hTarget, 0);
		return;
	}
	AiStand(ptGame, hUnit, 20);
}

static __inline DWORD AiThinkUnitClass(UNIT *hUnit)
{
	return hUnit->dwClassId;
}

static __inline DWORD AiThinkUnitId(UNIT *hUnit)
{
	return hUnit->dwId;
}

static void __fastcall AiThinkReact(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	AIGENERAL *ptAi;
	DWORD dwUnique;
	int nX;
	int nY;
	BOOL bMelee;
	int nClass;
	GAMEROOM *hRoom;
	void *ptArea;
	int nSpawnX;
	int nSpawnY;
	void *dwRoom;
	int nWalk;
	MISSLEVELDATA *ptLevel;
	UNIT *hTarget;
	AIFINDRECORD tFind;
	int nLife;
	int nHeal;

	if (!ptParms->hTarget)
		return;
	ptMonStats = ptParms->ptMonStats;
	ptAi = ptParms->ptAi;
	dwUnique = MonsterUniqueIsCounted(MONDATA(hUnit)->ptUnique);
	if ((hUnit->dwClassId == 250 || dwUnique) && (DWORD)ptParms->nDist < 20 && ptParms->hTarget->eType == UNIT_PLAYER && !AiRecordTestFlags((AIRECORDHEAD *)ptAi, 16))
	{
		SUnitSetEvent(hUnit, 15, NULL);
		ptParms->wFlags |= 4;
		AiRecordSetFlags((AIRECORDHEAD *)ptAi, 16, TRUE);
		AiStand(ptGame, hUnit, 20);
		return;
	}
	if (AiRecordTestFlags((AIRECORDHEAD *)ptAi, AIFLAG_20))
	{
		if (SUnitIsDead(hUnit))
			return;
#line 18046
		D2ASSERT(UnitIsDead (hUnit) == FALSE);
		if (SeedRand(&hUnit->tSeed, 100) < 40)
		{
			nX = (int)UnitGetX(hUnit);
			nY = (int)UnitGetY(hUnit);
			UnitGetX(ptParms->hTarget);
			UnitGetY(ptParms->hTarget);
			bMelee = ptMonStats->bIsMelee;
			nClass = (int)MonsterUnitGetTypeLocalIndex(hUnit);
			if (nClass == 10 || nClass == 345 || nClass == 557)
				bMelee = TRUE;
			nLife = UnitCalcLifePercent(hUnit);
			if (nLife < 30 || (!bMelee && (DWORD)ptParms->nDist < 5))
			{
				if (nLife < 30)
				{
					if (SeedRand(&hUnit->tSeed, 100) < 30 && !StatsGetState(hUnit, 52))
					{
						nHeal = 3 * StatsUnitGetValue(hUnit, 12);
						StatsUnitAddValue(hUnit, 6, nHeal);
					}
				}
			hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
			ptArea = (void *)DungeonRoomGetLogicNode(hRoom, nX, nY);
			if (MonsterFindSpawnPoint(ptGame, hRoom, (DRLGLOGICNODE *)ptArea, nClass, &nSpawnX, &nSpawnY, FALSE))
			{
				dwRoom = (void *)(GAMEROOM *)DungeonFindRoomGame(hRoom, nSpawnX, nSpawnY);
				if (dwRoom && !DungeonRoomIsTown(dwRoom))
				{
					AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, SKILL_MONTELEPORT, NULL, nSpawnX, nSpawnY);
					ptParms->wFlags |= 4;
					return;
				}
			}
			}
		}
	}
walk:
	dwRoom = UnitGetPathRoom(hUnit);
	if (!dwRoom || !ptMonStats->bIsMelee || !ptMonStats->bModeW)
		return;
	ptLevel = (MISSLEVELDATA *)LvlTblsGetLevelData(DungeonRoomGetLevelId(dwRoom));
	nWalk = ptLevel->MonSpcWalk;
	if (nWalk <= 0 || (DWORD)ptParms->nDist <= (DWORD)nWalk)
		return;
	hTarget = ptParms->hTarget;
	if (AiThinkSees(hUnit, hTarget))
		return;
	tFind.tExcl.hUnit = NULL;
	tFind.tExcl.nDist = 2147483647;
	tFind.tExcl.hExclude = hTarget;
	AiFind(ptGame, hUnit, &tFind, NULL, 11);
	if (!tFind.tExcl.hUnit)
	{
		ptParms->wFlags |= 4;
		AiStepAside(ptGame, hUnit, 4);
		return;
	}
	ptParms->hTarget = tFind.tExcl.hUnit;
	ptParms->nDist = tFind.tExcl.nDist;
}

static void __fastcall AiThinkPreempt(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	MONSTATSTXT *ptMonStats;
	AIFINDRECORD tFind;
	AIGENERAL *ptAi;
	UNIT *hRef;
	int nDist;

	if (StatsGetState(hUnit, 21))
	{
		ptParms->wFlags |= 7;
		AiStand(ptGame, hUnit, 3);
		return;
	}
	ptMonStats = MONDATA(hUnit)->ptMonStats;
	ptParms->ptMonStats = ptMonStats;
	if (ptMonStats->bOpenDoors && (PathGetLineOfSight(hUnit->ptPath) & 2048))
	{
		tFind.tUnit.hUnit = NULL;
		tFind.tUnit.nDist = 2147483647;
		AiFind(ptGame, hUnit, &tFind, NULL, 8);
		if (tFind.tUnit.hUnit && tFind.tUnit.nDist < 3 && ((MISSOBJECTSTXT *)ObjTblsGetObject(AiThinkUnitClass(tFind.tUnit.hUnit)))->MonsterOK)
		{
			ObjectModeOperateInRange(ptGame, hUnit, 2, AiThinkUnitId(tFind.tUnit.hUnit));
			ptParms->wFlags |= 7;
			AiStand(ptGame, hUnit, 5);
			return;
		}
	}
	ptAi = ptParms->ptAi;
	hRef = SUnitFind(ptGame, ptAi->dwRefUnitType, ptAi->dwRefUnitId);
	if (hRef && ptMonStats->bModeW)
	{
		if (SUnitIsDead(hRef))
		{
			ptAi->dwRefUnitId = (DWORD)-1;
			ptAi->dwRefUnitType = 1;
		}
		else
		{
			nDist = AiThinkDistance(hUnit, hRef);
			if (nDist <= 1 && ptAi->dwRefUnitType == UNIT_PLAYER)
			{
				ptParms->wFlags |= 7;
				if (!AiWalkAway(ptGame, hUnit, hRef, 19, TRUE))
					AiWalkAround(ptGame, hUnit, hRef, 19);
			}
			else if (nDist > 20)
			{
				ptParms->wFlags |= 7;
				AiSetVelocity(hUnit, 7, 0, 40);
				AiWalkAround(ptGame, hUnit, hRef, 19);
			}
		}
	}
}

extern const AITHINKROW *__fastcall AiThinkRowFor(UNIT *hUnit, int nKind);
__inline const AITHINKROW *__fastcall AiThinkRowFor(UNIT *hUnit, int nKind)
{
	MONSTATSTXT *ptMonStats;
	const AITHINKROW *ptAiThink;

	ptMonStats = MONDATA(hUnit)->ptMonStats;
	if (AiThinkKindApplies(hUnit, ptMonStats, nKind, FALSE) && nKind)
		ptAiThink = &sgptAiThinkSpecials[nKind];
	else
		ptAiThink = &sgatAiThinks[ptMonStats->nBaseId];
	return ptAiThink;
}

static void __fastcall AiThinkLookForTarget(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	const AITHINKROW *ptAiThink;

	ptAi = ptParms->ptAi;
	ptAiThink = AiThinkRowFor(hUnit, ptAi->nThinkKind);
	switch ((DWORD)ptAiThink->nIdle)
	{
	case 0:
		break;
	case 1:
		ptParms->hTarget = AiIdleByParam(ptGame, hUnit, ptParms->ptAi, &ptParms->nDist, (DWORD *)&ptParms->fTargetInReach);
		if (!ptParms->hTarget)
			ptParms->wFlags |= 6;
		break;
	case 2:
		ptParms->hTarget = AiFindTarget(ptGame, hUnit, ptParms->ptAi, &ptParms->nDist, (DWORD *)&ptParms->fTargetInReach);
		break;
	case 4:
		ptParms->hTarget = AiIdle(ptGame, hUnit, ptParms->ptAi, &ptParms->nDist, (DWORD *)&ptParms->fTargetInReach);
		if (!ptParms->hTarget)
			ptParms->wFlags |= 6;
		break;
	case 5:
		ptParms->hTarget = AiIdle(ptGame, hUnit, ptParms->ptAi, &ptParms->nDist, (DWORD *)&ptParms->fTargetInReach);
		break;
	default:
		ptParms->wFlags |= 6;
		break;
	}
}

void __fastcall AiThinkProcess(GAME *ptGame, UNIT *hUnit)
{
	AIPARMS tAiParms;
	int i;

#line 18188
	D2ASSERT(ptGame);
#line 18189
	D2ASSERT(hUnit);
	memset(&tAiParms, 0, sizeof(tAiParms));
	tAiParms.ptAi = MONDATA(hUnit)->ptAi;
	AiThinkPreempt(ptGame, hUnit, &tAiParms);
	if (!(tAiParms.wFlags & 1))
		AiThinkLookForTarget(ptGame, hUnit, &tAiParms);
	if (!(tAiParms.wFlags & 2))
		AiThinkReact(ptGame, hUnit, &tAiParms);
	if (!(tAiParms.wFlags & 4))
	{
#line 18230
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)tAiParms.ptAi->pfnAi), "tAiParms.ptAi->pfnAi");
		tAiParms.ptAi->pfnAi(ptGame, hUnit, &tAiParms);
	}
}
