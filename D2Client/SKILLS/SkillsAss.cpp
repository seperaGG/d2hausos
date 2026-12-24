#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\SKILLS\\SkillsAss.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

#define D2ASSERTEXPR(expr) ((expr) ? (void)0 : (FogAssert(#expr, D2_THIS_FILE, __LINE__), exit(-1)))

#define NUM_ASSASSIN_SKILLS 30
#define SKILL_ASSASSIN_FIRST 251

BOOL __fastcall SkillsSorInfernoStartUnused(UNIT *ptUnit, int nSkillId, int nLevel);
static void __fastcall SkillsAssOnFireBlastUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAssOnShockWebUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAssOnBladeFuryStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAssOnBladeFuryUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAssOnPsychicHammerStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAssOnPsychicHammerUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAssOnDragonTailStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAssOnDragonTailUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAssOnCloakOfShadowsStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAssOnDragonTalonStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAssOnDragonTalonUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAssOnDragonFlightStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAssOnMindBlastUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsAssOnFistsOfFireHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnClawsOfThunderHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnBladesOfIceHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnTigerStrikeHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnCobraStrikeHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnRoyalStrikeHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);

static const SKILLCLASS sgpctSkillChartAssassin[NUM_ASSASSIN_SKILLS] =
	{
		{0, -1, NULL, 65535, SkillsAssOnFireBlastUse},
		{0, -1, NULL, 65535, NULL},
		{2307, 191, SkillsAssOnPsychicHammerStart, 65535, SkillsAssOnPsychicHammerUse},
		{0, -1, NULL, 65535, NULL},
		{2302, -1, SkillsAssOnDragonTalonStart, 65535, SkillsAssOnDragonTalonUse},
		{0, -1, NULL, 65535, SkillsAssOnShockWebUse},
		{2324, -1, NULL, 65535, NULL},
		{2322, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2302, -1, NULL, 65535, NULL},
		{2324, -1, NULL, 65535, NULL},
		{2324, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, SkillsAssOnCloakOfShadowsStart, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, SkillsAssOnBladeFuryStart, 65535, SkillsAssOnBladeFuryUse},
		{2301, -1, NULL, 65535, NULL},
		{2324, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2302, -1, SkillsAssOnDragonTailStart, 65535, SkillsAssOnDragonTailUse},
		{2324, -1, NULL, 65535, NULL},
		{2324, -1, NULL, 65535, NULL},
		{2307, 192, NULL, 65535, SkillsAssOnMindBlastUse},
		{0, -1, NULL, 65535, NULL},
		{2441, 259, SkillsAssOnDragonFlightStart, 65535, NULL},
		{2324, -1, NULL, 65535, NULL},
		{2281, -1, NULL, 65535, NULL},
		{2325, -1, NULL, 65535, NULL},
		{2324, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
};

static void __fastcall SkillsAssOnFireBlastUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwY;
	DWORD dwX;
	UNIT *ptMissile;

	ptUnit->dwFlags0 |= 64;
	SkillsGetAimPosition(ptUnit, &dwX, &dwY);
	ptMissile = MissileSpawnWithParticles(ptUnit, 385, dwX, dwY, (DWORD)nLevel, 0);
	if (ptMissile)
		MissileSetScratchFirst(ptMissile, 0);
	SoundInstCreateOrReuse(259, ptUnit, 0, 0, 0);
}

static void __fastcall SkillsAssOnShockWebUse(UNIT *ptUnit, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nCount;

	ptUnit->dwFlags0 |= 64;
	ptSkill = (SKILLSTXT *)DataTblsGetSkill(256);
#line 46
	D2ASSERT(ptSkill);
#line 47
	D2ASSERTMSG(ptSkill->Param[1], "ptSkill->nParam2");
	nCount = ptSkill->Param[0] + (nLevel - 1) / ptSkill->Param[1];
	SkillsSpawnMissilesAroundAim(ptUnit, 388, (DWORD)nCount, (DWORD)(nCount / 3), (DWORD)nLevel);
	SoundInstCreateOrReuse(259, ptUnit, 0, 0, 0);
}

static BOOL __fastcall SkillsAssOnBladeFuryStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;

	hSkill = SkillsFindByKey(ptUnit, 266);
#line 63
	D2ASSERT(hSkill);
	SkillsSetNodeScratchC(hSkill, 0);
	return SkillsSorInfernoStartUnused(ptUnit, 266, nLevel);
}

static void __fastcall SkillsAssOnBladeFuryUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD dwX;
	DWORD dwY;
	DWORD hSkill;
	UNIT *ptMissile;
	int nCount;

	hSkill = SkillsFindByKey(ptUnit, 266);
	ptUnit->dwFlags0 &= ~64u;
	if (!SkillsGetAimPosition(ptUnit, &dwX, &dwY))
		return;
	nCount = (int)SkillsGetNodeScratchC(hSkill);
	if (!nCount)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 32;
		tCreate.nDX = (int)dwX;
		tCreate.dwMissile = 508;
		tCreate.hSource = ptUnit;
		tCreate.hSpawnLocation = ptUnit;
		tCreate.nLevel = nLevel;
		tCreate.nDY = (int)dwY;
		ptMissile = MissileSpawnFromArgs(&tCreate);
		if (ptMissile)
			ParticleSetPlace(ptMissile, 0, 0, 15);
		nCount = (int)SkillsGetTypeParamFour(266);
	}
	SkillsSetNodeScratchC(hSkill, nCount - 1);
	if (StatsGetState(ptUnit, 12))
	{
		UnitSetAnimSequencePos(ptUnit, 11);
		ptUnit->nAnimLength = 2048;
	}
}

static BOOL __fastcall SkillsAssOnPsychicHammerStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && !DungeonRoomIsTown(UnitGetPathRoom(ptUnit)) && !DungeonRoomIsTown(UnitGetPathRoom(ptTarget)))
	{
		switch (ptTarget->eType)
		{
		case UNIT_PLAYER:
			return TRUE;
		case UNIT_MONSTER:
			return TRUE;
		}
	}
	return FALSE;
}

static void __fastcall SkillsAssOnPsychicHammerUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!SkillsAssOnPsychicHammerStart(ptUnit, nLevel) || !ptTarget)
		return;
	GfxUnitAddOverlay(ptTarget, 190, 2, 0, 0, 0, 0, 0);
	SoundInstCreateOrReuse(2384, ptTarget, 0, 0, 0);
}

static BOOL __fastcall SkillsAssOnDragonTailStart(UNIT *ptUnit, int nLevel)
{
	DWORD hList;

	hList = StatsAllocList(0, 4, 0, ptUnit->eType, ptUnit->dwId);
	if (hList)
	{
		StatsUnitLinkList(ptUnit, hList);
		StatsListSetValueB(hList, 68, SkillsGetTypeParamFour(270));
		UnitUpdateAnimRate(ptUnit);
	}
	return TRUE;
}

static void __fastcall SkillsAssOnDragonTailUse(UNIT *ptUnit, int nLevel)
{
	if (!UnitFindPathTarget(ptUnit))
		return;
	SkillsSpawnMissileAtAim(ptUnit, 533, (DWORD)nLevel);
	ptUnit->dwFlags0 |= 64;
}

static BOOL __fastcall SkillsAssOnCloakOfShadowsStart(UNIT *ptUnit, int nLevel)
{
	return !StatsGetState(ptUnit, 153);
}

static int SkillsAssGetKicks(int nLevel)
{
	int nKicks = 1;

	if (nLevel >= 6)
		nKicks = nLevel >= 12 ? 3 : 2;
	return nKicks;
}

static BOOL __fastcall SkillsAssOnDragonTalonStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;
	DWORD hSkill;
	int nKicks;

	ptTarget = UnitFindPathTarget(ptUnit);
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!ptTarget)
	{
		SkillsSetNodeScratchC(hSkill, 0);
		return TRUE;
	}
	SkillsSetNodeScratchC(hSkill, SkillsAssGetKicks(nLevel));
	return TRUE;
}

static void __fastcall SkillsAssOnDragonTalonUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;
	DWORD hSkill;
	int nKicks;

	ptTarget = UnitFindPathTarget(ptUnit);
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!ptTarget)
		return;
	nKicks = (int)SkillsGetNodeScratchC(hSkill) - 1;
	if (nKicks > 0)
	{
		SkillsSetNodeScratchC(hSkill, nKicks);
		SkillsSetMissileSlowerByPercent(ptUnit, 100);
	}
}

static BOOL __fastcall SkillsAssOnDragonFlightStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (ptTarget->eType == UNIT_MONSTER || ptTarget->eType == UNIT_PLAYER)
		return TRUE;
	return FALSE;
}

static void __fastcall SkillsAssOnMindBlastUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD dwX;
	DWORD dwY;
	UNIT *ptMissile;

	if (!SkillsGetAimPosition(ptUnit, &dwX, &dwY))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.nX = (int)dwX;
	tCreate.hSource = ptUnit;
	tCreate.nY = (int)dwY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 576;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	MissileSetSpawnClass(ptMissile, 551);
	MissileSetSpawnRadius(ptMissile, 4);
}

static void __fastcall SkillsAssSpawnMissilesInDisc(UNIT *ptUnit, DWORD dwSeed, DWORD dwMissile, int nX, int nY, int nRadius, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD *ptSeed;
	DWORD hRoom;
	int nSquare;
	int nWidth;
	int nDX;
	int nDY;
	int i;

	ptSeed = &ptUnit->tSeed;
	hRoom = UnitGetPathRoom(ptUnit);
	SeedSet(ptSeed, dwSeed);
	nSquare = nRadius * nRadius;
	nWidth = nRadius * 2;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = dwMissile;
	for (i = 0; i < nSquare; i++)
	{
		nDX = nRadius - (int)SeedRand(ptSeed, nWidth);
		nDY = nRadius - (int)SeedRand(ptSeed, nWidth);
		if (nDX * nDX + nDY * nDY <= nSquare)
		{
			tCreate.nX = nDX + nX;
			tCreate.nY = nDY + nY;
			if (D2CommonDungeonFindRoomGame(hRoom, tCreate.nX, tCreate.nY))
				MissileSpawnFromArgs(&tCreate);
		}
	}
}

void __fastcall SkillsAssOnFistsOfFireHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges)
{
	int nRadius;
	int nRadius2;
	int nX;
	int nY;

	nRadius = (int)SkillsGetTypeParamOne(259);
	nRadius2 = (int)SkillsGetTypeParamTwo(259);
	if (nCharges != 2 && nCharges != 3)
		return;
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		nX = (int)dwSeed;
		nY = (int)dwY;
	}
	SkillsAssSpawnMissilesInDisc(ptUnit, dwSeed, 556, nX, nY, nRadius, nLevel);
	if (nCharges == 3)
		SkillsAssSpawnMissilesInDisc(ptUnit, dwSeed, 557, nX, nY, nRadius2, nLevel);
}

static void __fastcall SkillsAssSpawnMissileRing(UNIT *ptUnit, DWORD dwSeed, DWORD dwMissile, int nX, int nY, int nLevel, int nStep);

void __fastcall SkillsAssOnClawsOfThunderHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges)
{
	int nX;
	int nY;

	if (nCharges != 2 && nCharges != 3)
		return;
	if (!ptTarget)
		return;
	if (nCharges == 2)
	{
		SkillsSpawnMissileCircleAtUnit(ptUnit, ptTarget, 559, 65535, (DWORD)nLevel, MissileTblsGetVel(559));
		return;
	}
	if (nCharges == 3)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
		SkillsAssSpawnMissileRing(ptUnit, dwSeed, 558, nX, nY, nLevel, 4);
	}
}

static void __fastcall SkillsAssOnRingMissileMade(UNIT *ptMissile, DWORD dwSeed);

static void __fastcall SkillsAssSpawnMissileRing(UNIT *ptUnit, DWORD dwSeed, DWORD dwMissile, int nX, int nY, int nLevel, int nStep)
{
	int anCircleX[64] = {30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29};
	int anCircleY[64] = {0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2};
	CMISSILEARGS tCreate;
	UNIT *ptMissile;
	int i;

	SeedSet(&ptUnit->tSeed, dwSeed);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 3;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = nLevel;
	if (dwMissile != 568)
		tCreate.pfnModify = SkillsAssOnRingMissileMade;
	for (i = 0; i < 64; i += nStep)
	{
		tCreate.nDX = anCircleX[i];
		tCreate.nDY = anCircleY[i];
		tCreate.dwModifyArg = SeedRand(&ptUnit->tSeed, 1000000);
		ptMissile = MissileSpawnFromArgs(&tCreate);
		if (ptMissile && dwMissile == 568)
			MissileSetScratchFirst(ptMissile, SkillsGetTypeParamTwo(280) + 1);
	}
}

static void __fastcall SkillsAssOnRingMissileMade(UNIT *ptMissile, DWORD dwSeed)
{
	struct PATH *ptPath;
	int nRange;

	if (!ptMissile)
		return;
	nRange = (int)MissileGetRange(ptMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		MissileSetRange(ptMissile, 77);
		MissileSetRangeLeft(ptMissile, 77);
	}
	ptPath = ptMissile->ptPath;
	SeedSet(&ptMissile->tSeed, dwSeed);
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, ptMissile);
}

void __fastcall SkillsAssOnBladesOfIceHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges)
{
	int nRadius;
	int nRadius2;
	int nX;
	int nY;

	nRadius = (int)SkillsGetTypeParamOne(274);
	nRadius2 = (int)SkillsGetTypeParamTwo(274);
	if (nCharges != 2 && nCharges != 3)
		return;
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		nX = (int)dwSeed;
		nY = (int)dwY;
	}
	SkillsAssSpawnMissilesInDisc(ptUnit, dwSeed, 560, nX, nY, nRadius, nLevel);
	if (nCharges == 3)
		SkillsAssSpawnMissilesInDisc(ptUnit, dwSeed, 561, nX, nY, nRadius2, nLevel);
}

void __fastcall SkillsAssOnTigerStrikeHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges)
{
	if (!ptTarget)
		return;
	switch (nCharges)
	{
	case 1:
		GfxUnitAddOverlay(ptTarget, 287, 2, 0, 0, 0, 0, 0);
		SoundInstCreateOrReuse(2297, ptUnit, 0, 0, 0);
		break;
	case 2:
		GfxUnitAddOverlay(ptTarget, 288, 2, 0, 0, 0, 0, 0);
		SoundInstCreateOrReuse(2298, ptUnit, 0, 0, 0);
		break;
	case 3:
		GfxUnitAddOverlay(ptTarget, 289, 2, 0, 0, 0, 0, 0);
		SoundInstCreateOrReuse(2299, ptUnit, 0, 0, 0);
		break;
	}
}

void __fastcall SkillsAssOnCobraStrikeHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges)
{
	if (!ptTarget)
		return;
	switch (nCharges)
	{
	case 1:
		GfxUnitAddOverlay(ptUnit, 290, 2, 0, 0, 0, 0, 0);
		SoundInstCreateOrReuse(2282, ptUnit, 0, 0, 0);
		break;
	case 2:
		GfxUnitAddOverlay(ptUnit, 291, 2, 0, 0, 0, 0, 0);
		SoundInstCreateOrReuse(2283, ptUnit, 0, 0, 0);
		break;
	case 3:
		GfxUnitAddOverlay(ptUnit, 292, 2, 0, 0, 0, 0, 0);
		SoundInstCreateOrReuse(2284, ptUnit, 0, 0, 0);
		break;
	}
}

void __fastcall SkillsAssOnRoyalStrikeHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges)
{
	CMISSILEARGS tCreate;
	UNIT *ptMissile;
	DWORD *ptSeed;
	int nX;
	int nY;
	int nCount;

	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		nX = (int)dwSeed;
		nY = (int)dwY;
	}
	switch (nCharges)
	{
	case 1:
		ptMissile = SkillsSpawnMissileAtAim(ptUnit, 564, (DWORD)nLevel);
		if (!ptMissile)
			break;
		if (ptMissile->field_84)
			DLightMapSetRadiusNow((LIGHT *)ptMissile->field_84, 4);
		SoundInstCreateOrReuse(2437, ptMissile, 0, 0, 0);
		break;
	case 2:
		SkillsAssSpawnMissileRing(ptUnit, dwSeed, 568, nX, nY, nLevel, 16);
		break;
	case 3:
		nCount = (int)SkillsGetTypeParamFive(280);
		ptSeed = &ptUnit->tSeed;
		SeedSet(ptSeed, dwSeed);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 3;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.hSource = ptUnit;
		tCreate.dwMissile = 569;
		tCreate.nLevel = nLevel;
		for (; nCount > 0; nCount--)
		{
			tCreate.nDX = (int)SeedRand(ptSeed, 40) - 20;
			tCreate.nDY = (int)SeedRand(ptSeed, 40) - 20;
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = 20;
			ptMissile = MissileSpawnFromArgs(&tCreate);
			if (ptMissile)
			{
				MissileSetScratchFirst(ptMissile, SeedGetLow(ptSeed));
				MissileSetScratchSecond(ptMissile, ((tCreate.nDY & 65535) << 16) + (tCreate.nDX & 65535));
			}
		}
		break;
	}
}

void __fastcall SkillsAssOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_ASSASSIN_FIRST;
#line 829
	D2ASSERTEXPR(nSkillId >= 0 && nSkillId < NUM_ASSASSIN_SKILLS);
	if (!hSkill)
		return;
	if (sgpctSkillChartAssassin[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgpctSkillChartAssassin[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	if (sgpctSkillChartAssassin[nSkillId].pfnDo)
	{
#line 840
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpctSkillChartAssassin[nSkillId].pfnDo), "sgpctSkillChartAssassin[nSkillId].pfnDoSkill");
		sgpctSkillChartAssassin[nSkillId].pfnDo(ptUnit, nLevel);
	}
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsAssOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	nSkillId -= SKILL_ASSASSIN_FIRST;
#line 858
	D2ASSERTEXPR(nSkillId >= 0 && nSkillId < NUM_ASSASSIN_SKILLS);
	if (sgpctSkillChartAssassin[nSkillId].pfnStart)
	{
#line 863
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpctSkillChartAssassin[nSkillId].pfnStart), "sgpctSkillChartAssassin[nSkillId].pfnStartSkill");
		if (!sgpctSkillChartAssassin[nSkillId].pfnStart(ptUnit, nLevel))
		{
			UnitSetSkillThirdCached(ptUnit, 0);
			if (ptUnit->eType == UNIT_PLAYER)
				UnitSndChangeMode(ptUnit, 1);
			if (ptUnit->eType == UNIT_MONSTER)
				UnitSndChangeMode(ptUnit, 1);
			return;
		}
	}
	if (sgpctSkillChartAssassin[nSkillId].dwStartSound)
		SoundInstCreateOrReuse(sgpctSkillChartAssassin[nSkillId].dwStartSound, ptUnit, 0, 0, 0);
	if (sgpctSkillChartAssassin[nSkillId].nOverlay != -1)
		GfxUnitAddOverlay(ptUnit, (DWORD)sgpctSkillChartAssassin[nSkillId].nOverlay, 2, 0, 0, 0, 0, 0);
	if (sgpctSkillChartAssassin[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgpctSkillChartAssassin[nSkillId].dwMissile);
}
