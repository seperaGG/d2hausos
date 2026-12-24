#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Ai\\AiBaal.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterSpawn.h"
#include "../GUILDS/Guilds.h"
#include "../PLAYER/Player.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "AiGeneral.h"
#include "AiTatics.h"
#include "AiThink.h"
#include "AiUtil.h"

#define UNIT_PLAYER				0
#define UNIT_MONSTER			1
typedef BOOL(__fastcall *PFNAICULL)(UNIT *hUnit, UNIT *hTarget);
UNIT *__fastcall AiBaalFindFoe(GAME *ptGame, UNIT *hUnit, int *pnBest, int *pnCount, AICOMMAND *ptCommand, PFNAICULL pfnCull);
int __fastcall AiBaalCalcFoeScore(UNIT *hUnit, UNIT *hOther, AICOMMAND *ptCommand);
BOOL __fastcall AiBaalFoeInRange(UNIT *hBaal, UNIT *hTarget);
int __fastcall AiBaalRollCommand(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, UNIT *hTarget, int nBest, int nCount, AICOMMAND *ptCommand);
BOOL __fastcall AiBaalIsSlowSkill(UNIT *hUnit, SKILL *hSkill);
int __fastcall AiBaalPickWeight(int *pnWeights, int nWeights, UNIT *hUnit);
static int __fastcall AiBaalRollReach(GAME *ptGame, AIGENERAL *ptAi, UNIT *hUnit, UNIT *hTarget, BOOL fLine);
static int __fastcall AiBaalRollLine(GAME *ptGame, AIGENERAL *ptAi, UNIT *hUnit, UNIT *hTarget, int nBest, int nCount, BOOL fFar, BOOL fVeryFar, BOOL fPortalNear);
static int __fastcall AiBaalRollHidden(GAME *ptGame, AIGENERAL *ptAi, UNIT *hUnit, UNIT *hTarget, int nCount, BOOL fFar, BOOL fVeryFar, BOOL fPortalNear);
void __fastcall AiBaalCommand(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, UNIT *hTarget, int nCommand, AICOMMAND *ptCommand);

static inline int AiBaalAbs(int nValue)
{
	if (nValue < 0)
		nValue = -nValue;
	return nValue;
}
#define ABS(nValue)				AiBaalAbs(nValue)

static __inline int AiBaalOffsetDistance(UNIT *hUnit, int nX, int nY)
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

void __fastcall AiBaalCountMinion(UNIT *hMinion, DWORD dwSkip, DWORD dwCount)
{
	if (hMinion == *(UNIT **)dwSkip)
		return;
	if (hMinion->dwMode && hMinion->dwMode != 12)
		++*(int *)dwCount;
}

void __fastcall AiThinkBaalOut(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	AIGENERAL *ptAi;
	AICOMMAND *ptCommand;
	DWORD dwX;
	DWORD dwY;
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
		AiPushCommand(ptGame, hUnit, &tCommand);
	}
	AiStand(ptGame, hUnit, 1);
}

void __fastcall AiThinkBaal(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	int nBest;
	int nCount;
	UNIT *hTarget;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	AIGENERAL *ptAi;
	int nCommand;

	nBest = 0;
	nCount = 0;
	hTarget = AiBaalFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiBaalFoeInRange);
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
	nCommand = AiBaalRollCommand(ptGame, hUnit, ptAi, hTarget, nBest, nCount, ptCommand);
	AiBaalCommand(ptGame, hUnit, ptAi, hTarget, nCommand, ptCommand);
	AiThinkIn(ptGame, hUnit, 25);
}

UNIT *__fastcall AiBaalFindFoe(GAME *ptGame, UNIT *hUnit, int *pnBest, int *pnCount, AICOMMAND *ptCommand, PFNAICULL pfnCull)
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

#line 149
	D2ASSERT(pfnCull);
	hBest = NULL;
	nBest = 0;
	nCount = 0;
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
#line 170
		D2ASSERT(UnitGetType (ptTargetNode->hUnit) == UNIT_PLAYER);
		if (!pfnCull(hUnit, hOther))
			continue;
		if (hOther->dwMode == 17 || !hOther->dwMode)
			nScore = 0;
		else
			nScore = AiBaalCalcFoeScore(hUnit, hOther, ptCommand);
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
			nScore = AiBaalCalcFoeScore(hUnit, hOther, ptCommand);
		}
	}
	for (; ptTargetNode; ptTargetNode = ptTargetNode->ptNext)
	{
		hOther = ptTargetNode->hUnit;
		if (bAct != hOther->bAct)
			continue;
		nScore = AiBaalCalcFoeScore(hUnit, hOther, ptCommand);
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
		nScore = AiBaalCalcFoeScore(hUnit, hOther, ptCommand);
		if (nBest2 < nScore)
		{
			nBest2 = nScore;
			hBest2 = hOther;
		}
	}
	if (hBest2)
	{
		if (AiBaalOffsetDistance(hBest2, nX, nY) < 5 && !UnitTestPositionClear(hUnit, hBest, 0))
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

int __fastcall AiBaalCalcFoeScore(UNIT *hUnit, UNIT *hOther, AICOMMAND *ptCommand)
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
	int nRankL;
	int nRankR;
	int nSkills;
	int nLine;
	int nClass;
	int nScore;

	bReach = UnitTestPositionClear(hUnit, hOther, 0);
	nPlace = 0;
	if (ptCommand && AiThinkEdgeDistance(hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) > 75 && AiThinkEdgeDistance(hOther, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2) < 75)
		nPlace = 100;
	nStat24 = StatsUnitGetValue(hOther, 36);
	nStat27 = StatsUnitGetValue(hOther, 39);
	nStat29 = StatsUnitGetValue(hOther, 41);
	nStat25 = StatsUnitGetValue(hOther, 37);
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
	nLevelL = 0;
	nLevelR = 0;
	nRankL = 0;
	nRankR = 0;
	hSkill = (SKILL *)UnitGetLeftSkill(hOther);
	if (hSkill)
	{
		nLevelL = (int)SkillsCalcNodeLevel(hOther, hSkill, 1);
		nRankL = ((SKILLSTXT *)DataTblsGetSkill(SkillsGetNodeType(hSkill)))->AttackRank;
	}
	hSkill = (SKILL *)UnitGetRightSkill(hOther);
	if (hSkill)
	{
		nLevelR = (int)SkillsCalcNodeLevel(hOther, hSkill, 1);
		nRankR = ((SKILLSTXT *)DataTblsGetSkill(SkillsGetNodeType(hSkill)))->AttackRank;
	}
	nSkills = (nRankR * nLevelR + nRankL * nLevelL) / 4;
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

BOOL __fastcall AiBaalFoeInRange(UNIT *hBaal, UNIT *hTarget)
{
#line 276
	D2ASSERT(hBaal);
	D2ASSERT(hTarget);
	if (hBaal->bAct != hTarget->bAct)
		return FALSE;
	return (DWORD)AiBaalOffsetDistance(hTarget, (int)UnitGetX(hBaal), (int)UnitGetY(hBaal)) < 55;
}

int __fastcall AiBaalRollCommand(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, UNIT *hTarget, int nBest, int nCount, AICOMMAND *ptCommand)
{
	UNIT *hPortal;
	BOOL fPortalNear;
	BOOL fFar;
	BOOL fVeryFar;
	int nDist;
	BOOL fReach;
	BOOL fLine;

	if (ptAi->adwParam[0])
		return (int)ptAi->adwParam[0];
	if (!hTarget)
	{
		if (CollisnTestPatternAny((GAMEROOM *)UnitGetPathRoom(hUnit), UnitGetX(hUnit), UnitGetY(hUnit), 2, 64))
			return 4;
		return SeedRand(&hUnit->tSeed, 100) < 8 ? 9 : 1;
	}
	if (!ptGame)
		ptGame = SUnitGetGame(hUnit);
	fPortalNear = FALSE;
	if (hTarget->eType == UNIT_PLAYER)
	{
		hPortal = SUnitFind(ptGame, 2, PlayerGetPortalId(hTarget));
		if (hPortal && DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPortal)) == 132 && (!ptCommand || (DWORD)UnitUtilGetDistance(hPortal, ptCommand->dwArg1, ptCommand->dwArg2) < 75))
			fPortalNear = TRUE;
	}
	fFar = FALSE;
	fVeryFar = FALSE;
	if (ptCommand)
	{
		nDist = AiThinkEdgeDistance(hTarget, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2);
		if (nDist > 75)
			fFar = TRUE;
		if (nDist > 100)
			fVeryFar = TRUE;
	}
	fReach = UnitTestPositionClear(hUnit, hTarget, 0);
	fLine = UnitLineClear(hUnit, hTarget);
	if (fReach)
		return AiBaalRollReach(ptGame, ptAi, hUnit, hTarget, fLine);
	if (fLine)
		return AiBaalRollLine(ptGame, ptAi, hUnit, hTarget, nBest, nCount, fFar, fVeryFar, fPortalNear);
	return AiBaalRollHidden(ptGame, ptAi, hUnit, hTarget, nCount, fFar, fVeryFar, fPortalNear);
}

BOOL __fastcall AiBaalIsSlowSkill(UNIT *hUnit, SKILL *hSkill)
{
	DWORD dwSkill;

	if (!hSkill)
		return FALSE;
	dwSkill = SkillsGetNodeType(hSkill);
	if (dwSkill == 59 || dwSkill == 56)
		return TRUE;
	if (dwSkill == 51 && (int)SkillsCalcNodeLevel(hUnit, (SKILL *)hSkill, 1) > 3)
		return TRUE;
	if (dwSkill == 27 && (int)SkillsCalcNodeLevel(hUnit, (SKILL *)hSkill, 1) > 7)
		return TRUE;
	return FALSE;
}

int __fastcall AiBaalPickWeight(int *pnWeights, int nWeights, UNIT *hUnit)
{
	int nTotal;
	int nPick;
	int *pnWeight;
	int i;

	pnWeight = pnWeights;
	nTotal = 0;
	for (i = 0; i < nWeights; i++)
		nTotal += *pnWeight++;
	if (nTotal)
		nPick = (int)SeedRand(&hUnit->tSeed, nTotal);
	else
		nPick = 0;
	nTotal = 0;
	for (pnWeight = pnWeights, i = 0; i < nWeights; pnWeight++, i++)
	{
		nTotal += *pnWeight;
		if (nPick < nTotal)
			return i;
	}
	return 1;
}

static int __fastcall AiBaalRollReach(GAME *ptGame, AIGENERAL *ptAi, UNIT *hUnit, UNIT *hTarget, BOOL fLine)
{
	int anWeight[16] = { 0, 50, 0, 0, 0, 0, 0, 0, 20, 30, 150, 10, 10, 70, 40, 0 };

	if (!ptGame->bDifficultyLevel)
	{
		anWeight[1] = 75;
		anWeight[13] = 45;
	}
	if ((int)UnitCalcLifePercent(hTarget) < 33)
		anWeight[10] = 200;
	anWeight[1] += 100 - (int)UnitCalcLifePercent(hUnit);
	if (StatsGetState(hTarget, 11))
	{
		anWeight[8] = 0;
		anWeight[13] = 0;
		anWeight[11] = 0;
	}
	if (!fLine)
	{
		anWeight[11] = 0;
		anWeight[13] = 0;
		anWeight[12] = 0;
	}
	return AiBaalPickWeight(anWeight, 16, hUnit);
}

static __inline BOOL AiBaalHasSlowSkill(UNIT *hUnit)
{
	BOOL fSlow;

	fSlow = AiBaalIsSlowSkill(hUnit, (SKILL *)UnitGetRightSkill(hUnit));
	if (!fSlow)
		fSlow = AiBaalIsSlowSkill(hUnit, (SKILL *)UnitGetLeftSkill(hUnit));
	return fSlow;
}

static int __fastcall AiBaalRollLine(GAME *ptGame, AIGENERAL *ptAi, UNIT *hUnit, UNIT *hTarget, int nBest, int nCount, BOOL fFar, BOOL fVeryFar, BOOL fPortalNear)
{
	int anWeight[16] = { 0, 100, 5, 5, 5, 0, 5, 0, 40, 40, 0, 70, 80, 60, 20, 0 };
	int nDist;
	BOOL fSlow;
	MONSTERSCALE tScale;

	if (!ptGame->bDifficultyLevel)
	{
		anWeight[1] = 125;
		anWeight[13] = 40;
	}
	anWeight[15] = (2 - (int)ptAi->adwParam[1]) * 10;
	if (anWeight[15] < 0)
		anWeight[15] = 0;
	nDist = AiThinkDistance(hUnit, hTarget);
	if (nDist > 35)
	{
		anWeight[13] = 0;
		anWeight[6] += 10;
	}
	anWeight[1] += 100 - (int)UnitCalcLifePercent(hUnit);
	if (nDist > 25)
	{
		anWeight[11] = 0;
		anWeight[14] += 10;
	}
	if (nCount < 2)
		anWeight[11] -= 10;
	if (nCount > 3)
		anWeight[13] += 25;
	if (nBest > 60)
		anWeight[8] += 30;
	MonsterGetScale(&tScale, ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), hUnit);
	if (nCount < 2 && tScale.nDifficulty < 2)
		anWeight[8] = 0;
	fSlow = AiBaalHasSlowSkill(hTarget);
	if (fSlow && !fFar)
	{
		anWeight[6] += 30;
		anWeight[11] += 10;
		anWeight[14] += 15;
	}
	else if (fSlow || fFar)
	{
		anWeight[2] = 0;
		anWeight[3] += 20;
		anWeight[6] += 25;
		anWeight[14] += 35;
	}
	if (fVeryFar)
		anWeight[5] = 60;
	if (fPortalNear)
		anWeight[7] = 0;
	return AiBaalPickWeight(anWeight, 16, hUnit);
}

static int __fastcall AiBaalRollHidden(GAME *ptGame, AIGENERAL *ptAi, UNIT *hUnit, UNIT *hTarget, int nCount, BOOL fFar, BOOL fVeryFar, BOOL fPortalNear)
{
	int anWeight[16] = { 0, 100, 20, 20, 20, 0, 20, 0, 80, 70, 0, 0, 0, 0, 0, 0 };
	BOOL fSlow;

	if (!ptGame->bDifficultyLevel)
		anWeight[1] = 125;
	if (nCount < 2)
	{
		anWeight[2] = 45;
		anWeight[10] = 25;
	}
	anWeight[1] += 100 - (int)UnitCalcLifePercent(hUnit);
	fSlow = AiBaalHasSlowSkill(hTarget);
	if (fSlow && !fFar)
	{
		anWeight[13] = 50;
		anWeight[14] = 50;
	}
	else if (fSlow || fFar)
	{
		anWeight[2] = 0;
		anWeight[6] = 0;
		anWeight[3] = 35;
		anWeight[13] = 25;
		anWeight[11] = 25;
	}
	if (fVeryFar)
		anWeight[5] = 60;
	return AiBaalPickWeight(anWeight, 16, hUnit);
}

void __fastcall AiBaalCommand(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, UNIT *hTarget, int nCommand, AICOMMAND *ptCommand)
{
	int nMana;
	int nCurse;
	int nDelay;

	switch (nCommand)
	{
	case 5:
		if (!ptCommand)
			break;
		AiWalkToPoint(ptGame, hUnit, (int)ptCommand->dwArg1, (int)ptCommand->dwArg2);
		return;
	case 4:
		AiStepAside(ptGame, hUnit, 16);
		return;
	case 3:
		AiWalkToTargetFast(ptGame, hUnit, hTarget, 6, TRUE);
		return;
	case 2:
	case 6:
		AiWalkToDistance(ptGame, hUnit, hTarget, 12, 0);
		return;
	case 9:
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL2, 315, hTarget, 0, 0);
		return;
	case 11:
		SkillsSetSkillLevel(hUnit, 316, 1, 0);
		AiUseSkillInMode(ptGame, hUnit, 10, 316, hTarget, 0, 0);
		return;
	case 13:
		AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 318, hTarget, 0, 0);
		return;
	case 10:
		AiSetModeOnTarget(ptGame, hUnit, MONMODE_ATTACK2, hTarget);
		return;
	case 12:
		AiUseSkillInMode(ptGame, hUnit, MONMODE_SKILL1, 317, hTarget, 0, 0);
		return;
	case 8:
		if (!hTarget)
		{
			AiBaalCommand(ptGame, hUnit, ptAi, hTarget, 0, ptCommand);
			return;
		}
		nMana = (int)StatsUnitCalcMaxMana(hTarget);
		nCurse = (int)StatsUnitCalcMaxHp(hTarget) > nMana ? 4 : 7;
		AiUseMonCurseCast(ptGame, hUnit, 10, hTarget, 3, nCurse);
		return;
	case 14:
	{
		int nX;
		int nY;
		int nTargetX;
		int nTargetY;
		int nDist;
		int nNewX;
		int nNewY;

		if (!hTarget)
		{
			AiBaalCommand(ptGame, hUnit, ptAi, NULL, 0, ptCommand);
			return;
		}
		nX = (int)UnitGetX(hUnit);
		nY = (int)UnitGetY(hUnit);
		nTargetX = (int)UnitGetX(hTarget);
		nTargetY = (int)UnitGetY(hTarget);
		nDist = (int)UnitGetProximityMetric(hUnit, hTarget);
		if (!nDist)
			nDist = 1;
		nNewX = (nX - nTargetX) * 25 / nDist + nX;
		nNewY = (nY - nTargetY) * 25 / nDist + nY;
		if (MonsterFindSpawnPoint(ptGame, (GAMEROOM *)UnitGetPathRoom(hUnit), NULL, hUnit->dwClassId, &nNewX, &nNewY, FALSE))
		{
			AiUseSkillInMode(ptGame, hUnit, MONMODE_ATTACK1, 292, NULL, nNewX, nNewY);
			return;
		}
		AiBaalCommand(ptGame, hUnit, ptAi, hTarget, 0, ptCommand);
		return;
	}
	case 15:
	{
		int nX;
		int nY;
		int nNewX;
		int nNewY;
		UNIT *hSkip;
		int nMinions;
		UNIT *hOwner;
		int nClass;
		int nMode;
		UNIT *hFoe;
		D2SEED *ptSeed;
		GAMEROOM *hRoom;
		UNIT *hCopy;

		nMinions = 0;
		hSkip = hUnit;
		AiForEachMinion(hUnit, (DWORD)&hSkip, (DWORD)&nMinions, AiBaalCountMinion);
		if (nMinions)
			break;
		hOwner = SUnitGetOwner(ptGame, hUnit);
		if (hOwner && !SUnitIsDead(hOwner))
			break;
		nClass = 570;
		nMode = 1;
		MonsterGetSpecialPosition(hUnit, &nClass, &nNewX, &nNewY, &nMode, ptGame->bDifficultyLevel, NULL);
		hFoe = SUnitGetTarget(ptGame, hUnit);
		nX = hFoe ? (int)UnitGetX(hFoe) : (int)UnitGetX(hUnit);
		if (hFoe)
			nY = (int)UnitGetY(hFoe);
		else
			nY = (int)UnitGetY(hUnit);
		ptSeed = &hUnit->tSeed;
		nNewX = (int)SeedRand(ptSeed, 24) + nX - 12;
		nNewY = (int)SeedRand(ptSeed, 24) + nY - 12;
		hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nNewX, nNewY);
		if (!hRoom)
			break;
		DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nNewX, nNewY);
		hCopy = MonsterSpawn(ptGame, hRoom, nNewX, nNewY, nClass, nMode, -1, 0);
		if (!hCopy)
			break;
		hCopy->dwFlags0 |= 67239936;
		AiThinkIn(ptGame, hCopy, 15);
		AiSetOwner(ptGame, hUnit, hUnit->dwId, hUnit->eType, TRUE, FALSE);
		AiAddMinion(ptGame, hUnit, hCopy);
		AiSetOwner(ptGame, hCopy, hUnit->dwId, hUnit->eType, TRUE, FALSE);
		StatsUnitSetValue(hCopy, 7, (int)StatsUnitCalcMaxHp(hUnit) / 3);
		StatsUnitSetValue(hCopy, 6, StatsUnitGetValue(hUnit, 6) / 3);
		StatsUnitSetValue(hCopy, 74, 0);
		UnitSetLinkedUnit(hCopy, (DWORD *)hUnit);
		UnitSetLinkedUnit(hUnit, (DWORD *)hCopy);
		SUnitSetEvent(hUnit, 15, NULL);
		ptAi->adwParam[1]++;
		break;
	}
	case 1:
		nDelay = 35;
		switch (ptGame->bDifficultyLevel)
		{
		case 1:
			nDelay = 15;
			break;
		case 2:
			nDelay = 5;
			break;
		}
		AiStand(ptGame, hUnit, nDelay);
		return;
	}
	AiStand(ptGame, hUnit, 5);
}

void __fastcall AiThinkRow263(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
	UNIT *hOwner;
	int nBest;
	int nCount;
	UNIT *hTarget;
	AICOMMAND *ptCommand;
	AICOMMAND tCommand;
	AIGENERAL *ptAi;
	int nCommand;

	hOwner = AiGetOwner(hUnit);
	if (hOwner && SUnitIsDead(hOwner))
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (!hOwner || SUnitIsDead(hOwner))
	{
		SUnitDmgKill(ptGame, hUnit, NULL, TRUE);
		return;
	}
	nBest = 0;
	nCount = 0;
	hTarget = AiBaalFindFoe(ptGame, hUnit, &nBest, &nCount, NULL, AiBaalFoeInRange);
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
	nCommand = AiBaalRollCommand(ptGame, hUnit, ptAi, hTarget, nBest, nCount, ptCommand);
	if (nCommand == 7 || nCommand == 9 || nCommand == 14 || nCommand == 15)
		nCommand = 2;
	if (hTarget)
	{
		AiBaalCommand(ptGame, hUnit, ptAi, hTarget, nCommand, ptCommand);
		AiThinkIn(ptGame, hUnit, 25);
		return;
	}
	AiStand(ptGame, hUnit, 15);
}
