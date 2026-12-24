#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\SKILLS\\SkillsDruid.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

#define D2ASSERTEXPR(expr) ((expr) ? (void)0 : (FogAssert(#expr, D2_THIS_FILE, __LINE__), exit(-1)))

#define NUM_DRUID_SKILLS 30
#define SKILL_DRUID_FIRST 221

BOOL __fastcall SkillsSorInfernoStartUnused(UNIT *ptUnit, int nSkillId, int nLevel);
UNIT *__fastcall SkillsSorSpawnInfernoFlame(UNIT *ptUnit, int nSkillId, int nLevel, DWORD dwMissile, DWORD dwMissile2);
BOOL __fastcall SkillsPalOnZealStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnZealUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidSpawnMissileFan(UNIT *ptUnit, DWORD dwMissile, int nCount, int nLevel, BOOL fFreeFacing, DWORD dwAnimRate, BOOL fFirstAtAim);
void __fastcall SkillsDruidOnFirestormUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsDruidOnArcticBlastStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsDruidOnHungerStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsDruidOnHungerUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsDruidOnArcticBlastUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidOnFissureUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidOnTwisterUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsDruidOnShockWaveUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidOnTornadoUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidOnVolcanoHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwX, DWORD dwY, int nCharges);
void __fastcall SkillsDruidUpdateHurricane(UNIT *ptUnit);
void __fastcall SkillsDruidOnArmageddonHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsDruidUpdateArmageddon(UNIT *ptUnit);
static BOOL __fastcall SkillsDruidOnWerewolfStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsDruidOnWerebearStart(UNIT *ptUnit, int nLevel);

static const SKILLCLASS sgpctSkillChartDruid[NUM_DRUID_SKILLS] =
	{
		{2348, -1, NULL, 65535, NULL},
		{2348, -1, NULL, 65535, NULL},
		{2346, -1, SkillsDruidOnWerewolfStart, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2334, 194, NULL, 65535, SkillsDruidOnFirestormUse},
		{2348, -1, NULL, 65535, NULL},
		{2348, -1, NULL, 65535, NULL},
		{2346, -1, SkillsDruidOnWerebearStart, 65535, NULL},
		{2334, 194, NULL, 453, NULL},
		{0, -1, SkillsDruidOnArcticBlastStart, 65535, SkillsDruidOnArcticBlastUse},
		{2348, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2333, 195, NULL, 65535, SkillsDruidOnFissureUse},
		{2332, 196, NULL, 65535, NULL},
		{2348, -1, NULL, 65535, NULL},
		{2348, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2352, -1, NULL, 65535, SkillsDruidOnTwisterUse},
		{2348, -1, NULL, 65535, NULL},
		{0, -1, SkillsDruidOnHungerStart, 65535, SkillsDruidOnHungerUse},
		{0, -1, NULL, 65535, SkillsDruidOnShockWaveUse},
		{2333, 195, NULL, 65535, NULL},
		{2352, -1, NULL, 65535, SkillsDruidOnTornadoUse},
		{2348, -1, NULL, 65535, NULL},
		{2348, -1, NULL, 65535, NULL},
		{0, -1, SkillsPalOnZealStart, 65535, SkillsPalOnZealUse},
		{2333, 195, NULL, 65535, NULL},
		{2352, -1, NULL, 65535, NULL},
};

static void __fastcall SkillsDruidOnMissileMadeSetPath(UNIT *ptMissile, DWORD dwMissileIndex);

void __fastcall SkillsDruidOnFirestormUse(UNIT *ptUnit, int nLevel)
{
	int nCount;

	nCount = SkillsCalcParamOneByLevel(225, nLevel);
	SkillsDruidSpawnMissileFan(ptUnit, 458, nCount, nLevel, FALSE, 512, TRUE);
}

void __fastcall SkillsDruidSpawnMissileFan(UNIT *ptUnit, DWORD dwMissile, int nCount, int nLevel, BOOL fFreeFacing, DWORD dwAnimRate, BOOL fFirstAtAim)
{
	CMISSILEARGS tCreateMissile;
	UNIT *ptMissile;
	int i;

	ptUnit->dwFlags0 |= 64;
	if (fFirstAtAim)
	{
		nCount--;
		ptMissile = SkillsSpawnMissileTowardAim(ptUnit, dwMissile, (DWORD)nLevel);
		if (ptMissile)
		{
			if (fFreeFacing)
				PathSetFacingFree(ptMissile->ptPath, 0);
			UnitSetMissileAnimRate(ptMissile, dwAnimRate);
		}
	}
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = ptUnit;
	tCreateMissile.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreateMissile.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.dwMissile = dwMissile;
	tCreateMissile.pfnModify = SkillsDruidOnMissileMadeSetPath;
	if (fFreeFacing)
		tCreateMissile.dwFlags |= 8192;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&tCreateMissile.nDX, (DWORD *)&tCreateMissile.nDY))
		return;
#line 95
	(tCreateMissile.nDX && tCreateMissile.nDY) ? (void)0 : (FogAssert("tCreateMissile.nDX && tCreateMissile.nDY", D2_THIS_FILE, __LINE__), exit(-1));
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = (DWORD)i;
		ptMissile = MissileSpawnFromArgs(&tCreateMissile);
		if (ptMissile)
		{
			if (fFreeFacing)
				PathSetFacingFree(ptMissile->ptPath, 0);
			UnitSetMissileAnimRate(ptMissile, dwAnimRate);
		}
	}
}

static void __fastcall SkillsDruidOnMissileMadeSetPath(UNIT *ptMissile, DWORD dwMissileIndex)
{
	struct PATH *ptPath;
	DWORD *ptSeed;
	int nRange;
	int nDist;

	if (!ptMissile)
		return;
	ptPath = ptMissile->ptPath;
	ptSeed = &ptMissile->tSeed;
	SeedSet(ptSeed, PathGetTargetXRaw((DWORD)ptPath) + dwMissileIndex);
	nRange = (int)MissileGetRange(ptMissile);
	nRange += (int)SeedRand(ptSeed, nRange);
	nDist = nRange;
	if (nRange >= 78)
		nDist = 77;
	MissileSetRange(ptMissile, nRange);
	MissileSetRangeLeft(ptMissile, nRange);
	MissileSetActivateAt(ptMissile, nRange);
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nDist);
	PathCompute(ptPath, ptMissile);
}

static BOOL __fastcall SkillsDruidOnArcticBlastStart(UNIT *ptUnit, int nLevel)
{
	if (!StatsGetState(ptUnit, 12))
	{
		GfxUnitAddOverlay(ptUnit, 196, 2, 0, 0, 0, 0, 0);
		SoundInstCreateOrReuse(2352, NULL, 0, 0, 0);
	}
	return SkillsSorInfernoStartUnused(ptUnit, 230, nLevel);
}

static void __fastcall SkillsDruidOnHungerUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 64;
}

static void __fastcall SkillsDruidOnArcticBlastUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwMissile;

	if (ptUnit->eType == UNIT_PLAYER)
		dwMissile = 459;
	else if (ptUnit->eType == UNIT_MONSTER)
	{
		switch (MonsterUnitGetTypeLocalIndex(ptUnit))
		{
		case 501:
		case 526:
			dwMissile = 493;
			break;
		default:
			dwMissile = 459;
			break;
		}
	}
	else
		dwMissile = 459;
	SkillsSorSpawnInfernoFlame(ptUnit, 230, nLevel, dwMissile, dwMissile + 1);
}

void __fastcall SkillsDruidOnFissureUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileAtAim(ptUnit, 461, (DWORD)nLevel);
	ptUnit->dwFlags0 |= 64;
}

void __fastcall SkillsDruidOnTwisterUse(UNIT *ptUnit, int nLevel)
{
	int nCount;

	nCount = (int)SkillsGetTypeParamOne(240);
	SkillsDruidSpawnMissileFan(ptUnit, 477, nCount, nLevel, TRUE, 512, FALSE);
}

static void __fastcall SkillsDruidOnShockWaveUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	ptUnit->dwFlags0 |= 64;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nDX = nX - (int)D2CommonUnitGetX(ptUnit);
	nDY = nY - (int)D2CommonUnitGetY(ptUnit);
	SkillsCalcStepLonger(&nDX, &nDY);
	SkillsCalcStepTurnShort(&nDX, &nDY);
	nX -= nDX * 2;
	nY -= nDY * 2;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwFlags = 32;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 511;
	for (i = 5; i > 0; i--)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissileSpawnFromArgs(&tCreate);
		nX += nDX;
		nY += nDY;
	}
}

void __fastcall SkillsDruidOnVolcanoItemUse(UNIT *ptUnit, int nLevel)
{
}

void __fastcall SkillsDruidOnTornadoUse(UNIT *ptUnit, int nLevel)
{
	SkillsDruidSpawnMissileFan(ptUnit, 478, 1, nLevel, FALSE, 512, FALSE);
}

void __fastcall SkillsDruidOnVolcanoHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwX, DWORD dwY, int nCharges)
{
	CMISSILEARGS tCreate;
	UNIT *ptMissile;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = ptUnit;
	tCreate.dwFlags = 1;
	tCreate.nX = (int)dwX;
	tCreate.nY = (int)dwY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 480;
	MissileSpawnFromArgs(&tCreate);
	tCreate.dwMissile = 479;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (ptMissile)
		MissileSetScratchFirst(ptMissile, (DWORD)nCharges);
}

static BOOL __fastcall SkillsDruidOnHungerStart(UNIT *ptUnit, int nLevel)
{
	return TRUE;
}

static void __fastcall SkillsDruidSpawnHurricaneMissile(UNIT *ptUnit, int nLevel);

void __fastcall SkillsDruidUpdateHurricane(UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD hRoom;
	int nLevel;
	DWORD hSound;

	hSkill = SkillsFindByKey(ptUnit, 250);
	hRoom = UnitGetPathRoom(ptUnit);
	nLevel = (int)SkillsCalcNodeLevel(ptUnit, hSkill, 1);
	if (!ptUnit || !hSkill || !nLevel)
		return;
	hSound = UnitSndFindInstanceInGroup(ptUnit, 2335);
	if (hRoom && !DungeonRoomIsTown(hRoom))
	{
		if (!hSound)
			SoundInstCreateOrReuse(2335, ptUnit, 0, 0, 0);
		SkillsDruidSpawnHurricaneMissile(ptUnit, nLevel);
		SkillsDruidSpawnHurricaneMissile(ptUnit, nLevel);
		SkillsDruidSpawnHurricaneMissile(ptUnit, nLevel);
		return;
	}
	if (hSound)
		SoundInstRemoveUnitMaybeStop(hSound, ptUnit, TRUE);
}

static void __fastcall SkillsDruidSpawnHurricaneMissile(UNIT *ptUnit, int nLevel)
{
	int anAroundX[8] = {7, 5, 0, -5, -7, -5, 0, 5};
	int anAroundY[8] = {0, 5, 7, 5, 0, -5, -7, -5};
	CMISSILEARGS tCreate;
	UNIT *ptMissile;
	DWORD *ptSeed;
	int nHeight;
	int nDir;
	int nX;
	int nY;
	int nPosX;
	int nPosY;
	int nDX;
	int nDY;
	DWORD dwMissile;

	ptSeed = &ptUnit->tSeed;
	nHeight = (int)SeedRand(ptSeed, 75);
	nDir = (int)SeedRand(ptSeed, 8);
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	nPosX = anAroundX[nDir] + nX;
	nPosY = anAroundY[nDir] + nY;
	nDX = nPosX - nX;
	nDY = nPosY - nY;
	switch (SeedRand(ptSeed, 3))
	{
	case 1:
		dwMissile = 583;
		break;
	case 2:
		dwMissile = 585;
		break;
	default:
		dwMissile = 581;
		break;
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwMissile = dwMissile;
	tCreate.dwFlags = 3;
	tCreate.hSource = ptUnit;
	tCreate.nX = nPosX;
	tCreate.nY = nPosY;
	tCreate.nLevel = nLevel;
	tCreate.nDX = nDY;
	tCreate.nDY = -nDX;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	ParticleSetPlace(ptMissile, 0, 0, nHeight);
	MissileSetScratchFirst(ptMissile, D2CommonUnitGetX(ptUnit));
	MissileSetScratchSecond(ptMissile, D2CommonUnitGetY(ptUnit));
}

void __fastcall SkillsDruidOnArmageddonHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges)
{
	DWORD hSkill;

	hSkill = SkillsFindByKey(ptUnit, 249);
	if (hSkill)
		SkillsSetNodeScratchC(hSkill, dwSeed);
}

void __fastcall SkillsDruidUpdateArmageddon(UNIT *ptUnit)
{
	CMISSILEARGS tCreate;
	DWORD *ptSeed;
	DWORD hSkill;
	DWORD hRoom;
	int nRadius;
	int nLevel;
	int nX;
	int nY;
	UNIT *ptMissile;

	ptSeed = &ptUnit->tSeed;
	hSkill = SkillsFindByKey(ptUnit, 249);
	hRoom = UnitGetPathRoom(ptUnit);
	nRadius = (int)SkillsGetTypeParamThree(249);
	nLevel = (int)SkillsCalcNodeLevel(ptUnit, hSkill, 1);
	if (DungeonRoomIsTown(hRoom) || !hSkill || !ptSeed)
		return;
	if (GameGetFrame() % SkillsGetTypeParamFour(249))
		return;
	SeedSet(ptSeed, SkillsGetNodeScratchC(hSkill));
	SkillsSetNodeScratchC(hSkill, SeedRand(ptSeed, 1000000));
	nX = nRadius - (int)SeedRand(ptSeed, nRadius * 2) + (int)D2CommonUnitGetX(ptUnit);
	nY = nRadius - (int)SeedRand(ptSeed, nRadius * 2) + (int)D2CommonUnitGetY(ptUnit);
	hRoom = (DWORD)D2CommonDungeonFindRoomGame(hRoom, nX, nY);
	if (!hRoom)
		return;
	if (CollisnTestPoint(hRoom, nX, nY, 1))
		return;
	if (!SkillsAddFieldB(nX, nY, ptUnit, 2053))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.dwMissile = 579;
	tCreate.nLevel = nLevel;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (ptMissile)
	{
		ParticleSetPlace(ptMissile, 375, 0, 625);
		ParticleSetSpeed(ptMissile, (DWORD)-15, 0, (DWORD)-25, 1);
	}
	tCreate.dwMissile = 578;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	ParticleSetPlace(ptMissile, 375, 0, 625);
	ParticleSetSpeed(ptMissile, (DWORD)-15, 0, (DWORD)-25, 1);
}

static BOOL __fastcall SkillsDruidOnWerewolfStart(UNIT *ptUnit, int nLevel)
{
	DWORD dwOverlay;

	dwOverlay = StatsGetState(ptUnit, 139) ? 199 : 198;
	GfxUnitAddOverlay(ptUnit, dwOverlay, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsDruidOnWerebearStart(UNIT *ptUnit, int nLevel)
{
	DWORD dwOverlay;

	dwOverlay = StatsGetState(ptUnit, 140) ? 201 : 200;
	GfxUnitAddOverlay(ptUnit, dwOverlay, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

void __fastcall SkillsDruidOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_DRUID_FIRST;
#line 594
	D2ASSERTEXPR(nSkillId >= 0 && nSkillId < NUM_DRUID_SKILLS);
	if (!hSkill)
		return;
	if (sgpctSkillChartDruid[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgpctSkillChartDruid[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	if (sgpctSkillChartDruid[nSkillId].pfnDo)
	{
#line 605
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpctSkillChartDruid[nSkillId].pfnDo), "sgpctSkillChartDruid[nSkillId].pfnDoSkill");
		sgpctSkillChartDruid[nSkillId].pfnDo(ptUnit, nLevel);
	}
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsDruidOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	nSkillId -= SKILL_DRUID_FIRST;
#line 623
	D2ASSERTEXPR(nSkillId >= 0 && nSkillId < NUM_DRUID_SKILLS);
	if (sgpctSkillChartDruid[nSkillId].pfnStart)
	{
#line 628
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpctSkillChartDruid[nSkillId].pfnStart), "sgpctSkillChartDruid[nSkillId].pfnStartSkill");
		if (!sgpctSkillChartDruid[nSkillId].pfnStart(ptUnit, nLevel))
		{
			UnitSetSkillThirdCached(ptUnit, 0);
			if (ptUnit->eType == UNIT_PLAYER)
				UnitSndChangeMode(ptUnit, 1);
			if (ptUnit->eType == UNIT_MONSTER)
				UnitSndChangeMode(ptUnit, 1);
			return;
		}
	}
	if (sgpctSkillChartDruid[nSkillId].dwStartSound)
		SoundInstCreateOrReuse(sgpctSkillChartDruid[nSkillId].dwStartSound, ptUnit, 0, 0, 0);
	if (sgpctSkillChartDruid[nSkillId].nOverlay != -1)
		GfxUnitAddOverlay(ptUnit, (DWORD)sgpctSkillChartDruid[nSkillId].nOverlay, 2, 0, 0, 0, 0, 0);
	if (sgpctSkillChartDruid[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgpctSkillChartDruid[nSkillId].dwMissile);
}
