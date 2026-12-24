#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\SKILLS\\SkillsEMon.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

#define D2ASSERTEXPR(expr) ((expr) ? (void)0 : (FogAssert(#expr, D2_THIS_FILE, __LINE__), exit(-1)))

#define CATAPULT_FRAMES 25
#define NUM_EXPANSION_MONSTER_SKILLS 38
#define SKILL_EMON_FIRST 281

BOOL __fastcall SkillsSorInfernoStartUnused(UNIT *ptUnit, int nSkillId, int nLevel);
UNIT *__fastcall SkillsSorSpawnInfernoFlame(UNIT *ptUnit, int nSkillId, int nLevel, DWORD dwMissile, DWORD dwMissile2);
void __fastcall SkillsSorSetFlameAnimRate(UNIT *ptMissile, int nRange);
void __fastcall SkillsSorOnMissileMadeSetPath(UNIT *ptMissile, DWORD dwMissileIndex);
BOOL __fastcall SkillsMonOnEmergeStart(UNIT *ptUnit, int nLevel);
BOOL __fastcall SkillsMonOnMonCurseCastStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsMonOnMonCurseCastUse(UNIT *ptUnit, int nLevel);
BOOL __fastcall SkillsMonTestTrailMissile(UNIT *ptUnit);
UNIT *__fastcall MissileSpawnFromOwnerAtTarget(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel);
UNIT *__fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, BOOL fExplode);
static BOOL __fastcall SkillsEMonSkill281Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill284Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill285Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill287Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill288Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill292Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill294Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill303Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill304Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill305Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill307Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill312Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill314Start(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsEMonSkill317Start(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill282Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill283Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill286Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill292Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill294Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill301Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill306Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill308Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill311Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill312Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill314Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill316Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill317Use(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsEMonSkill318Use(UNIT *ptUnit, int nLevel);
void __fastcall SkillsEMonUpdateRiding(UNIT *ptUnit);
void __fastcall SkillsEMonUpdateTrail(UNIT *hUnit);

static const int sganEMonSpreadX[8] = {0, 0, 1, -1, 1, -1, -1, 1};
static const int sganEMonSpreadY[8] = {1, -1, 0, 0, 1, -1, 1, -1};
static const int sganEMonVelocityStep[5] = {-2, -1, 0, 1, 2};

static const SKILLCLASS sgpctSkillChartMonster[61] =
	{
		{0, -1, SkillsEMonSkill281Start, 65535, NULL},
		{0, -1, NULL, 65535, SkillsEMonSkill282Use},
		{2399, 30, NULL, 65535, SkillsEMonSkill283Use},
		{0, -1, SkillsEMonSkill284Start, 65535, NULL},
		{0, -1, SkillsEMonSkill285Start, 65535, NULL},
		{477, -1, NULL, 65535, SkillsEMonSkill286Use},
		{0, -1, SkillsEMonSkill287Start, 65535, NULL},
		{0, -1, SkillsEMonSkill288Start, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 425, NULL},
		{0, -1, SkillsEMonSkill292Start, 65535, SkillsEMonSkill292Use},
		{0, -1, SkillsMonOnEmergeStart, 65535, NULL},
		{0, -1, SkillsEMonSkill294Start, 65535, SkillsEMonSkill294Use},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2399, 192, NULL, 592, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, SkillsEMonSkill301Use},
		{0, -1, NULL, 65535, NULL},
		{0, -1, SkillsEMonSkill303Start, 65535, NULL},
		{0, -1, SkillsEMonSkill304Start, 65535, NULL},
		{0, -1, SkillsEMonSkill305Start, 65535, NULL},
		{0, -1, NULL, 65535, SkillsEMonSkill306Use},
		{0, -1, SkillsEMonSkill307Start, 65535, NULL},
		{0, -1, NULL, 65535, SkillsEMonSkill308Use},
		{0, -1, SkillsMonOnMonCurseCastStart, 65535, SkillsMonOnMonCurseCastUse},
		{0, -1, SkillsMonOnMonCurseCastStart, 65535, SkillsMonOnMonCurseCastUse},
		{0, -1, NULL, 65535, SkillsEMonSkill311Use},
		{0, 276, SkillsEMonSkill312Start, 65535, SkillsEMonSkill312Use},
		{0, -1, NULL, 526, NULL},
		{0, -1, SkillsEMonSkill314Start, 65535, SkillsEMonSkill314Use},
		{0, -1, NULL, 65535, NULL},
		{476, 30, NULL, 65535, SkillsEMonSkill316Use},
		{475, -1, SkillsEMonSkill317Start, 65535, SkillsEMonSkill317Use},
		{462, -1, NULL, 65535, SkillsEMonSkill318Use},
};

static BOOL __fastcall SkillsEMonSkill281Start(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	UNIT *ptMissile;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 2;
	tCreate.dwMissile = 517;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nLevel = nLevel;
	tCreate.nDX = (int)D2CommonUnitGetX(ptTarget) - (int)D2CommonUnitGetX(ptUnit);
	tCreate.nDY = (int)D2CommonUnitGetY(ptTarget) - (int)D2CommonUnitGetY(ptUnit);
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (ptMissile)
	{
		MissileSetScratchFirst(ptMissile, (DWORD)-tCreate.nDY);
		MissileSetScratchSecond(ptMissile, (DWORD)tCreate.nDX);
	}
	return TRUE;
}

static void __fastcall SkillsEMonSkill282Use(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	PATH *hPath;
	MISSILESTXT *ptStats;
	UNIT *ptMissile;
	int nUp;
	int nFrames;
	int nRate;
	int nSpeed;
	int i;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 37;
	tCreate.hSource = ptUnit;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		hPath = ptUnit->ptPath;
#line 189
		D2ASSERT(hPath);
		PathSetTargetCoord(hPath, D2CommonUnitGetX(ptTarget), D2CommonUnitGetY(ptTarget));
		UnitTurnToFollowed(ptUnit, 1);
	}
	UnitPathSetExtra(ptUnit, PathGetTargetXRaw((DWORD)ptUnit->ptPath), PathGetTargetYRaw((DWORD)ptUnit->ptPath));
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(398);
	nUp = ParticleGetUpWhole(ptUnit) + 8;
	nFrames = ptStats->Param2 + nLevel - 1;
	nRate = ((int)ptStats->AnimLen << 8) / nFrames;
	nSpeed = -nUp * 2 / nFrames;
	for (i = 0; i < 2; i++)
	{
		tCreate.dwMissile = 398;
		if (SeedRand(&ptUnit->tSeed, 2))
			tCreate.dwMissile = 399;
		tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
		tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
		tCreate.nLevel = nLevel;
		tCreate.nVelocity = sganEMonVelocityStep[SeedRand(&ptUnit->tSeed, 5)] + ptStats->Vel;
		tCreate.nDX = (int)PathGetTargetXRaw((DWORD)ptUnit->ptPath);
		tCreate.nDY = (int)PathGetTargetYRaw((DWORD)ptUnit->ptPath);
		ptMissile = MissileSpawnFromArgs(&tCreate);
		if (!ptMissile)
			continue;
		hPath = ptMissile->ptPath;
#line 222
		D2ASSERTEXPR(hPath);
		PathSetDistMax(hPath, nFrames);
		UnitSetMissileAnimRate(ptMissile, nRate);
		MissileSetRange(ptMissile, nFrames);
		MissileSetRangeLeft(ptMissile, nFrames);
		ParticleSetPlace(ptMissile, 0, 0, nUp);
		ParticleUpdate(ptMissile);
		ParticleSetSpeed(ptMissile, 0, 0, (DWORD)nSpeed, 1);
	}
}

static void __fastcall SkillsEMonSkill283Use(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;
	int nUp;
	int nRange;
	int nSpeed;

	ptMissile = MissileSpawnFromOwnerAtTarget(ptUnit, 404, (DWORD)nLevel);
	nUp = ParticleGetUpWhole(ptUnit) + 40;
	nRange = (int)MissileGetRange(ptMissile);
	if (nRange)
		nSpeed = -(nUp / nRange);
	else
		nSpeed = -(nUp / 2);
	ParticleSetPlace(ptMissile, 0, 0, nUp);
	ParticleSetSpeed(ptMissile, 0, 0, (DWORD)nSpeed, 1);
	ParticleUpdate(ptMissile);
}

static BOOL __fastcall SkillsEMonSkill284Start(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(4631, NULL, 0, 0, 0);
	SkillsSpawnMissileAtAim(ptUnit, 546, (DWORD)nLevel);
	return TRUE;
}

static BOOL __fastcall SkillsEMonSkill285Start(UNIT *ptUnit, int nLevel)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	UNIT *ptMissile;
	int nRadius;
	int nX;
	int nY;
	int nRange;
	int i;

	nRadius = (int)SkillsCalcParamFiveByLevel(285, nLevel);
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.dwFlags = 12290;
	tArgs.hExcluded = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRadius;
	UnitFindsInit(0, &tFind, UnitGetPathRoom(ptUnit), nX, nY, nRadius, 0, &tArgs);
	tFind.dwFlags = tArgs.dwFlags;
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		ptMissile = MissileSpawnAtPosition(ptUnit, 587, (int)D2CommonUnitGetX(tFind.phUnitsArray[i]), (int)D2CommonUnitGetY(tFind.phUnitsArray[i]), 1);
		if (ptMissile)
		{
			nRange = (int)MissileGetRange(ptMissile);
			nRange = (int)SeedRand(&ptUnit->tSeed, 20) + nRange - 10;
			MissileSetRange(ptMissile, nRange);
			MissileSetRangeLeft(ptMissile, nRange);
		}
	}
	UnitFindsFreeArray(&tFind);
	return TRUE;
}

static void __fastcall SkillsEMonSpawnCatapultMissile(UNIT *ptUnit, DWORD dwMissile, int nLevel);

static BOOL __fastcall SkillsEMonSkill287Start(UNIT *ptUnit, int nLevel)
{
	SkillsEMonSpawnCatapultMissile(ptUnit, 407, nLevel);
	return TRUE;
}

static void __fastcall SkillsEMonSpawnCatapultMissile(UNIT *ptUnit, DWORD dwMissile, int nLevel)
{
	UNIT *ptMissile;
	MISSILESTXT *ptStats;
	int nDX;
	int nDY;

	nDX = 0;
	nDY = 0;
	MonsterGetTypeDirection(ptUnit, &nDX, &nDY);
#line 101
	D2ASSERT(nDX || nDY);
	ptMissile = SkillsSpawnMissileAtAim(ptUnit, dwMissile, (DWORD)nLevel);
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwMissile);
#line 117
	D2ASSERTMSG(CATAPULT_FRAMES == ptStats->Range, "CATAPULT_FRAMES == ptStats->nRange");
	if (ptMissile)
	{
		int nPlaceX;
		int nPlaceY;
		int nSpeedX;
		int nSpeedY;

		nPlaceX = -nDX * 25;
		nPlaceY = -nDY * 25;
		DungeonCalcSubtileToScreen(&nPlaceX, &nPlaceY);
		nSpeedX = nDX;
		nSpeedY = nDY;
		DungeonCalcSubtileToScreen(&nSpeedX, &nSpeedY);
		ParticleSetPlace(ptMissile, nPlaceX, nPlaceY, 400);
		ParticleSetSpeed(ptMissile, (DWORD)nSpeedX, (DWORD)nSpeedY, (DWORD)-16, 1);
		ParticleUpdate(ptMissile);
	}
}

static void __fastcall SkillsEMonSkill286Use(UNIT *ptUnit, int nLevel)
{
	DWORD dwY;
	DWORD dwX;

	if (SkillsGetAimPosition(ptUnit, &dwX, &dwY))
		MissileSpawnWithParticles(ptUnit, 550, dwX, dwY, (DWORD)nLevel, 0);
}

static BOOL __fastcall SkillsEMonSkill288Start(UNIT *ptUnit, int nLevel)
{
	SkillsEMonSpawnCatapultMissile(ptUnit, 411, nLevel);
	return TRUE;
}

static BOOL __fastcall SkillsEMonSkill303Start(UNIT *ptUnit, int nLevel)
{
	SkillsEMonSpawnCatapultMissile(ptUnit, 416, nLevel);
	return TRUE;
}

static BOOL __fastcall SkillsEMonSkill304Start(UNIT *ptUnit, int nLevel)
{
	SkillsEMonSpawnCatapultMissile(ptUnit, 419, nLevel);
	return TRUE;
}

static BOOL __fastcall SkillsEMonSkill305Start(UNIT *ptUnit, int nLevel)
{
	SkillsEMonSpawnCatapultMissile(ptUnit, 422, nLevel);
	return TRUE;
}

static BOOL __fastcall SkillsEMonSkill292Start(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;

	if (ptUnit->eType == UNIT_MONSTER && MonsterUnitGetTypeLocalIndex(ptUnit) == 492)
	{
		SoundInstCreateOrReuse(2441, ptUnit, 0, 0, 0);
		ptMissile = MissileSpawnAtPosition(ptUnit, 451, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 1);
		if (ptMissile)
			UnitSetMissileAnimRate(ptMissile, 192);
	}
	if (ptUnit->dwClassId == 544)
		MissileSpawnAtPosition(ptUnit, 614, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 1);
	return TRUE;
}

static void __fastcall SkillsEMonSkill292Use(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;
	UNIT *ptTarget;
	int nX;
	int nY;

	if (ptUnit->eType == UNIT_MONSTER && (MonsterUnitGetTypeLocalIndex(ptUnit) == 492 || MonsterUnitGetTypeLocalIndex(ptUnit) == 526))
	{
		ptMissile = SkillsSpawnMissileAtAim(ptUnit, 451, 1);
		if (ptMissile)
		{
			UnitSetMissileAnimRate(ptMissile, 192);
			ptTarget = UnitFindPathTarget(ptUnit);
			if (ptTarget)
			{
				ParticleCreateOnUnit(ptMissile);
				GfxUnitLoadCelOffsets(ptTarget, 14, &nX, &nY);
				ParticleSetPlace(ptMissile, nX, 0, -nY);
			}
		}
	}
	if (ptUnit->eType == UNIT_MONSTER && (MonsterUnitGetTypeLocalIndex(ptUnit) == 544 || MonsterUnitGetTypeLocalIndex(ptUnit) == 570))
		MissileSpawnAtPosition(ptUnit, 613, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 1);
}

static void __fastcall SkillsEMonSpawnMissileAtSelf(UNIT *hUnit, DWORD dwMissile, DWORD dwAnimRate);

static BOOL __fastcall SkillsEMonSkill294Start(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nCount;
	int i;

	SkillsEMonSpawnMissileAtSelf(ptUnit, 469, 192);
	nCount = SkillsCalcParamOneByLevel(241, nLevel);
	ptUnit->dwFlags0 |= 64;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 3;
	tCreate.hSource = ptUnit;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 471;
	tCreate.pfnModify = SkillsSorOnMissileMadeSetPath;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&tCreate.nX, (DWORD *)&tCreate.nY))
		return TRUE;
	for (i = 0; i < nCount; i++)
	{
		tCreate.nDX = sganEMonSpreadX[i % 8];
		tCreate.nDY = sganEMonSpreadY[i % 8];
		tCreate.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreate);
	}
	return TRUE;
}

static void __fastcall SkillsEMonSpawnMissileAtSelf(UNIT *hUnit, DWORD dwMissile, DWORD dwAnimRate)
{
	UNIT *ptMissile;
	PATH *hPath;
	BYTE bDir;
	int eSound;
	DWORD dwDelay;

#line 478
	D2ASSERT(hUnit);
	ptMissile = MissileSpawnAtPosition(hUnit, dwMissile, (int)D2CommonUnitGetX(hUnit), (int)D2CommonUnitGetY(hUnit), 1);
	if (!ptMissile)
		return;
	bDir = UnitGetPathFlagByte(hUnit);
	hPath = ptMissile->ptPath;
	PathSetFacingImmediate(hPath, bDir);
	PathSetFacingFree(hPath, 0);
	UnitSetMissileAnimRate(ptMissile, dwAnimRate);
	if (dwMissile != 469)
		UnitSetDead(ptMissile);
	eSound = 0;
	dwDelay = 0;
	switch (dwMissile)
	{
	case 468:
		eSound = 795;
		dwDelay = 0;
		break;
	case 469:
		eSound = 786;
		dwDelay = 6;
		break;
	case 466:
		eSound = 799;
		dwDelay = 0;
		break;
	case 467:
		eSound = 804;
		dwDelay = 0;
		break;
	}
	SoundInstCreateOrReuse(eSound, hUnit, dwDelay, 0, 0);
}

static BOOL __fastcall SkillsEMonSkill307Start(UNIT *ptUnit, int nLevel)
{
	SkillsEMonSpawnMissileAtSelf(ptUnit, 469, 192);
	return TRUE;
}

static void __fastcall SkillsEMonSkill301Use(UNIT *ptUnit, int nLevel)
{
	int nShake;
	int nRise;
	int nLast;

	nShake = (int)SkillsGetTypeParamOne(301);
	nRise = (int)SkillsGetTypeParamTwo(301) * 1000 / 25;
	nLast = (int)SkillsGetTypeParamThree(301) * 1000 / 25;
	ViewStartShake(nShake, (DWORD)nRise, (DWORD)nLast, (DWORD)((int)SkillsGetTypeParamFour(301) * 1000 / 25));
	GfxUnitAddOverlay(ptUnit, 197, 2, 0, 0, 0, 0, 0);
}

static void __fastcall SkillsEMonSkill306Use(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreateMissile;
	int nCount;
	int i;

	ptUnit->dwFlags0 |= 64;
	nCount = SkillsCalcParamThreeByLevel(261, nLevel);
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = ptUnit;
	tCreateMissile.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreateMissile.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.dwMissile = 495;
	tCreateMissile.pfnModify = SkillsSorOnMissileMadeSetPath;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&tCreateMissile.nDX, (DWORD *)&tCreateMissile.nDY))
		return;
#line 575
	D2ASSERTEXPR(tCreateMissile.nDX && tCreateMissile.nDY);
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreateMissile);
	}
}

static void __fastcall SkillsEMonSkill308Use(UNIT *ptUnit, int nLevel)
{
	MISSILESTXT *ptStats;
	UNIT *ptMissile;
	int nTargetX;
	int nTargetY;
	int nDist;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nStep;
	int nRange;
	PATH *hPath;
	int i;

	nTargetX = (int)PathGetTargetXRaw((DWORD)ptUnit->ptPath);
	nTargetY = (int)PathGetTargetYRaw((DWORD)ptUnit->ptPath);
	if (!nTargetX && !nTargetY)
		return;
	nDist = UnitUtilGetDistance(ptUnit, nTargetX, nTargetY);
	if (!nDist)
		nDist = 1;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(503);
#line 605
	D2ASSERT(ptStats);
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	nDX = (nTargetX - nX) * 100 / nDist;
	nDY = (nTargetY - nY) * 100 / nDist;
#line 611
	D2ASSERTMSG(ptStats->Param1 > 0, "Death Mauler Trail missile needs a possitive first parameter");
#line 612
	D2ASSERTMSG(ptStats->Param2 > 0, "Death Mauler Trail missile needs a possitive second parameter");
	for (nStep = ptStats->Param1, i = 0; nStep < nDist; nStep += ptStats->Param1, i++)
	{
		ptMissile = MissileSpawnAtPosition(ptUnit, 503, nStep * nDX / 100 + nX, nStep * nDY / 100 + nY, 1);
		if (!ptMissile)
			continue;
		hPath = ptMissile->ptPath;
		PathSetFacingSmoothed(hPath, UnitGetPathFlagByte(ptUnit));
		nRange = (int)MissileGetRange(ptMissile) - ptStats->Param2 * i;
		MissileSetRange(ptMissile, nRange);
		MissileSetRangeLeft(ptMissile, nRange);
		nRange -= ptStats->Param2 * i;
		MissileSetActivateAt(ptMissile, nRange);
		UnitSetMissileAnimRate(ptMissile, 1024);
	}
	ptMissile = SkillsSpawnMissileAtAim(ptUnit, 502, 1);
	if (ptMissile)
		UnitSetMissileAnimRate(ptMissile, 96);
}

static BOOL __fastcall SkillsEMonSkill312Start(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && SkillsUnitTestGuardB(ptTarget))
	{
		SkillsSetNodeScratchC(hSkill, D2CommonUnitGetX(ptTarget));
		SkillsSetNodeScratchD(hSkill, D2CommonUnitGetY(ptTarget));
		return TRUE;
	}
	return FALSE;
}

static void __fastcall SkillsEMonSkill312Use(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	int nX;
	int nY;
	UNIT *ptMissile;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
	nX = (int)SkillsGetNodeScratchC(hSkill);
	nY = (int)SkillsGetNodeScratchD(hSkill);
	ptMissile = MissileSpawnAtPosition(ptUnit, 115, nX, nY, (DWORD)nLevel);
	if (ptMissile)
		SoundInstCreateOrReuse(2458, ptMissile, 0, 0, 0);
	MissileSpawnAtPosition(ptUnit, 519, nX, nY, (DWORD)nLevel);
}

static void __fastcall SkillsEMonSkill311Use(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;

	ptMissile = SkillsSorSpawnInfernoFlame(ptUnit, 311, nLevel, 523, 524);
	if (ptMissile)
	{
		ParticleCreateOnUnit(ptMissile);
		ParticleSetPlace(ptMissile, 0, 0, -37);
		ParticleSetEndFromBelow(ptMissile, 1);
	}
	ptUnit->dwFlags0 &= ~64u;
}

static BOOL __fastcall SkillsEMonSkill314Start(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && SkillsUnitTestGuardD(ptTarget))
	{
		SkillsSetNodeScratchC(hSkill, D2CommonUnitGetX(ptTarget));
		SkillsSetNodeScratchD(hSkill, D2CommonUnitGetY(ptTarget));
		SkillsSetNodeScratchE(hSkill, ptTarget->dwClassId);
		return TRUE;
	}
	return FALSE;
}

static void __fastcall SkillsEMonSkill314Use(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwX;
	DWORD dwY;

	hSkill = UnitGetSkillThirdCached(ptUnit);
#line 709
	D2ASSERT(hSkill);
	dwX = SkillsGetNodeScratchC(hSkill);
	dwY = SkillsGetNodeScratchD(hSkill);
	PathSetTargetCoord(ptUnit->ptPath, dwX, dwY);
	SkillsSpawnMissileAtAim(ptUnit, 115, (DWORD)nLevel);
	SoundInstCreateOrReuse(2458, ptUnit, 0, 0, 0);
}

static void __fastcall SkillsEMonSkill316Use(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, 555, 65535, (DWORD)nLevel, MissileTblsGetVel(555));
}

static BOOL __fastcall SkillsEMonSkill317Start(UNIT *ptUnit, int nLevel)
{
	return SkillsSorInfernoStartUnused(ptUnit, 317, nLevel);
}

static void __fastcall SkillsEMonSkill317Use(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptMissile;
	int nCount;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nRange;

	nCount = (int)SkillsGetTypeParamThree(317);
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nDX = nX - (int)D2CommonUnitGetX(ptUnit);
	nDY = nY - (int)D2CommonUnitGetY(ptUnit);
	SkillsCalcStepLonger(&nDX, &nDY);
	SkillsCalcStepTurnShort(&nDX, &nDY);
	nX -= nDX * nCount / 2;
	nY -= nDY * nCount / 2;
	nRange = SkillsCalcParamOneByLevel(317, nLevel) >> 1;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 554;
	tCreate.nRange = nRange;
	for (; nCount > 0; nCount--)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		ptMissile = MissileSpawnFromArgs(&tCreate);
		if (ptMissile)
			SkillsSorSetFlameAnimRate(ptMissile, (int)MissileGetRange(ptMissile));
		nX += nDX;
		nY += nDY;
	}
	if (StatsGetState(ptUnit, 12))
	{
		UnitSetAnimSequencePos(ptUnit, 8);
		ptUnit->nAnimLength = 1536;
	}
}

static void __fastcall SkillsEMonSkill318Use(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;
	DWORD dwX;
	DWORD dwY;
	int nDX;
	int nDY;

	ptMissile = SkillsSpawnMissileTowardAim(ptUnit, 589, (DWORD)nLevel);
	if (!ptMissile)
		return;
	if (!SkillsGetAimPosition(ptUnit, &dwX, &dwY))
		return;
	nDX = (int)dwX - (int)D2CommonUnitGetX(ptUnit);
	nDY = (int)dwY - (int)D2CommonUnitGetY(ptUnit);
	MissileSetScratchFirst(ptMissile, (DWORD)-nDY);
	MissileSetScratchSecond(ptMissile, (DWORD)nDX);
}

static void __fastcall SkillsEMonSkill294Use(UNIT *ptUnit, int nLevel)
{
}

void __fastcall SkillsEMonOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_EMON_FIRST;
#line 869
	D2ASSERTEXPR(nSkillId >= 0 && nSkillId < NUM_EXPANSION_MONSTER_SKILLS);
	if (!hSkill)
		return;
	if (sgpctSkillChartMonster[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgpctSkillChartMonster[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	ptUnit->dwFlags0 |= 64;
	if (sgpctSkillChartMonster[nSkillId].pfnDo)
	{
#line 881
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpctSkillChartMonster[nSkillId].pfnDo), "sgpctSkillChartMonster[nSkillId].pfnDoSkill");
		sgpctSkillChartMonster[nSkillId].pfnDo(ptUnit, nLevel);
	}
	dwLight = SkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsEMonOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD dwSound;
	DWORD dwOverlay;

	nSkillId -= SKILL_EMON_FIRST;
#line 903
	D2ASSERTEXPR(nSkillId >= 0 && nSkillId < NUM_EXPANSION_MONSTER_SKILLS);
	if (sgpctSkillChartMonster[nSkillId].pfnStart)
	{
#line 908
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpctSkillChartMonster[nSkillId].pfnStart), "sgpctSkillChartMonster[nSkillId].pfnStartSkill");
		if (!sgpctSkillChartMonster[nSkillId].pfnStart(ptUnit, nLevel))
		{
			UnitSetSkillThirdCached(ptUnit, 0);
			if (ptUnit->eType == UNIT_MONSTER)
				UnitSndChangeMode(ptUnit, 1);
			return;
		}
	}
	dwSound = MonsterGetSkillStartSound(ptUnit, (DWORD)(nSkillId + SKILL_EMON_FIRST), sgpctSkillChartMonster[nSkillId].dwStartSound, (DWORD)nLevel);
	if (dwSound)
		SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
	dwOverlay = (DWORD)sgpctSkillChartMonster[nSkillId].nOverlay;
	dwOverlay = MonsterSelectSkillOverlay(ptUnit, (DWORD)(nSkillId + SKILL_EMON_FIRST), dwOverlay, (DWORD)nLevel);
	if (dwOverlay != 0xFFFFFFFF)
		GfxUnitAddOverlay(ptUnit, dwOverlay, 2, 0, 0, 0, 0, 0);
	if (sgpctSkillChartMonster[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgpctSkillChartMonster[nSkillId].dwMissile);
}

void __fastcall SkillsEMonUpdateRiding(UNIT *ptUnit)
{
	UNIT *ptHorse;

	ptHorse = UnitFindReferenced(ptUnit);
	if (ptHorse)
		StepRideHorse(ptUnit, ptHorse);
}

void __fastcall SkillsEMonUpdateTrail(UNIT *hUnit)
{
	DWORD hSkill;
	int nCount;
	int nX;
	int nY;
	BOOL fMove;
	DWORD dwMissile;
	UNIT *ptMissile;

#line 966
	D2ASSERTMSG(hUnit->eType == UNIT_MONSTER, "UnitGetType (hUnit) == UNIT_MONSTER");
	hSkill = SkillsFindByKey(hUnit, 294);
	if (!hSkill)
	{
		SkillsSetSkillLevel(hUnit, 294, 1, 0);
		hSkill = SkillsFindByKey(hUnit, 294);
#line 973
		D2ASSERT(hSkill);
	}
	nCount = (int)SkillsGetNodeScratchC(hSkill);
	SkillsSetNodeScratchC(hSkill, nCount + 1);
	nX = (int)SkillsGetNodeScratchD(hSkill);
	nY = (int)SkillsGetNodeScratchE(hSkill);
	fMove = FALSE;
	if (nCount >= 35)
		fMove = TRUE;
	if ((DWORD)UnitUtilGetDistance(hUnit, nX, nY) >= 6)
		fMove = TRUE;
	switch (hUnit->dwMode)
	{
	case 1:
		if (fMove)
		{
			ptMissile = (UNIT *)UnitUtilFindUnitAtPoint(UnitGetPathRoom(hUnit), D2CommonUnitGetX(hUnit), D2CommonUnitGetY(hUnit), SkillsMonTestTrailMissile, 1);
			if (ptMissile)
				ClientKillMissile(ptMissile, NULL, FALSE);
		}
		dwMissile = 468;
		break;
	case 2:
		dwMissile = SeedRand(&hUnit->tSeed, 2) + 466;
		break;
	default:
		return;
	}
	if (!fMove)
		return;
	SkillsSetNodeScratchC(hSkill, 0);
	SkillsSetNodeScratchD(hSkill, D2CommonUnitGetX(hUnit));
	SkillsSetNodeScratchE(hSkill, D2CommonUnitGetY(hUnit));
	SkillsEMonSpawnMissileAtSelf(hUnit, dwMissile, 256);
}
