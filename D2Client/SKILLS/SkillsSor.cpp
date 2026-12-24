#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Skills\\SkillsSor.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

#define NUM_SORCERESS_SKILLS		30
#define SKILL_SORCERESS_FIRST		36

BOOL __fastcall SkillsSorInfernoStartUnused(UNIT *ptUnit, int nSkillId, int nLevel);
static void __fastcall SkillsSorOnStateListEnd(UNIT *ptUnit, DWORD dwState);
static BOOL __fastcall SkillsSorOnInfernoStart(UNIT *ptUnit, int nLevel);
UNIT * __fastcall SkillsSorSpawnInfernoFlame(UNIT *ptUnit, int nSkillId, int nLevel, DWORD dwMissile, DWORD dwMissile2);
void __fastcall SkillsSorSetFlameAnimRate(UNIT *ptMissile, int nRange);
static void __fastcall SkillsSorOnInfernoUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnMissileMadeSetPath(UNIT *ptMissile, DWORD dwMissileIndex);
void __fastcall SkillsSorOnChargedBoltUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnFrozenArmorStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnShiverArmorStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnChillingArmorStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnHydraStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnTelekinesisStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnEnergyShieldStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnNovaUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnFireWallUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnChainLightningUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnMeteorUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnBlizzardUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnFrozenOrbUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnEnchantUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnFrostNovaUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorUpdateShiverArmor(UNIT *ptUnit);
void __fastcall SkillsSorUpdateBlaze(UNIT *ptUnit);
void __fastcall SkillsSorOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsSorOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsSorSpawnReturnFire(UNIT *ptMissile, UNIT *ptTarget);
BOOL __fastcall SkillsTestMissileAimFree(UNIT *ptUnit, int eMissile);

static const SKILLCLASS sgatSorceressSkills[NUM_SORCERESS_SKILLS] =
{
	{ 2399, 29, NULL, 58, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2398, 34, NULL, 65535, SkillsSorOnChargedBoltUse },
	{ 2397, 31, NULL, 59, NULL },
	{ 2397, 31, SkillsSorOnFrozenArmorStart, 65535, NULL },
	{ 0, -1, SkillsSorOnInfernoStart, 65535, SkillsSorOnInfernoUse },
	{ 2398, 34, NULL, 65535, NULL },
	{ 2398, 186, SkillsSorOnTelekinesisStart, 65535, NULL },
	{ 2397, 32, NULL, 65535, SkillsSorOnFrostNovaUse },
	{ 2397, 31, NULL, 91, NULL },
	{ 2399, 30, NULL, 67, NULL },
	{ 2399, 30, NULL, 62, NULL },
	{ 2398, 34, NULL, 65535, SkillsSorOnNovaUse },
	{ 2398, 34, NULL, 98, NULL },
	{ 2397, 32, SkillsSorOnShiverArmorStart, 65535, NULL },
	{ 2399, 30, NULL, 65535, SkillsSorOnFireWallUse },
	{ 2403, -1, NULL, 65535, SkillsSorOnEnchantUse },
	{ 2398, 34, NULL, 65535, SkillsSorOnChainLightningUse },
	{ 2441, 45, NULL, 65535, NULL },
	{ 2397, 32, NULL, 96, NULL },
	{ 2399, 30, NULL, 65535, SkillsSorOnMeteorUse },
	{ 2443, 186, NULL, 65535, NULL },
	{ 2398, 186, SkillsSorOnEnergyShieldStart, 65535, NULL },
	{ 2397, 33, NULL, 65535, SkillsSorOnBlizzardUse },
	{ 2397, 33, SkillsSorOnChillingArmorStart, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2399, 30, SkillsSorOnHydraStart, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2397, 33, NULL, 65535, SkillsSorOnFrozenOrbUse },
	{ 0, -1, NULL, 65535, NULL },
};

BOOL __fastcall SkillsSorInfernoStartUnused(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hList;

	hList = StatsFindListByState(ptUnit, 12);
	if (!hList)
	{
		hList = StatsAllocList(0, 2, 20, ptUnit->eType, ptUnit->dwId);
		if (!hList)
			return FALSE;
		StatsUnitLinkList(ptUnit, hList);
		StatsSetListRemoveCallback(hList, SkillsSorOnStateListEnd);
		StatsSetListState(hList, 12);
		D2CommonStatsUnitSetActiveStateBit(ptUnit, 12, 1);
		return TRUE;
	}
	UnitSetAnimSequencePos(ptUnit, 8);
	ptUnit->nAnimLength = 1280;
	StatsSetListEndFrame(hList, 6);
	return TRUE;
}

static void __fastcall SkillsSorOnStateListEnd(UNIT *ptUnit, DWORD dwState)
{
	D2CommonStatsUnitSetActiveStateBit(ptUnit, dwState, 0);
}

static BOOL __fastcall SkillsSorOnInfernoStart(UNIT *ptUnit, int nLevel)
{
	DWORD hList;

	hList = StatsFindListByState(ptUnit, 12);
	if (!hList)
	{
		hList = StatsAllocList(0, 2, 20, ptUnit->eType, ptUnit->dwId);
		if (!hList)
			return FALSE;
		StatsUnitLinkList(ptUnit, hList);
		StatsSetListRemoveCallback(hList, SkillsSorOnStateListEnd);
		StatsSetListState(hList, 12);
		D2CommonStatsUnitSetActiveStateBit(ptUnit, 12, 1);
		return TRUE;
	}
	UnitSetAnimSequencePos(ptUnit, 8);
	ptUnit->nAnimLength = 1280;
	StatsSetListEndFrame(hList, 6);
	return TRUE;
}

void __fastcall SkillsSorSetFlameAnimRate(UNIT *ptMissile, int nRange)
{
	MISSILESTXT *ptStats;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptMissile->dwClassId);
#line 86
	D2ASSERT(ptStats);
	D2ASSERT(nRange);
	UnitSetMissileAnimRate(ptMissile, ((int)ptStats->AnimLen << 8) / nRange);
}

static __inline BOOL SkillsSorTestMonster359(UNIT *ptUnit)
{
	if (ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (MonsterUnitGetTypeLocalIndex(ptUnit) != 359)
		return FALSE;
	return TRUE;
}

UNIT * __fastcall SkillsSorSpawnInfernoFlame(UNIT *ptUnit, int nSkillId, int nLevel, DWORD dwMissile, DWORD dwMissile2)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nRange;
	UNIT *ptMissile;
	DWORD dwMissileId;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return NULL;
	dwMissileId = SeedRand(&ptUnit->tSeed, 2) ? dwMissile : dwMissile2;
	nRange = SkillsCalcParamOneByLevel(nSkillId, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	nRange >>= 1;
	tCreate.dwFlags = 32800;
	tCreate.dwMissile = dwMissileId;
	tCreate.nDX = nX;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nLevel = nLevel;
	tCreate.nDY = nY;
	tCreate.nRange = nRange;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (ptMissile)
		SkillsSorSetFlameAnimRate(ptMissile, nRange);
	if (StatsGetState(ptUnit, 12))
	{
		if (!SkillsSorTestMonster359(ptUnit))
		{
			UnitSetAnimSequencePos(ptUnit, 8);
			ptUnit->nAnimLength = 1280;
		}
		else
			ptUnit->nAnimPos = (ptUnit->nAnimPos & ~255) - 512;
	}
	return ptMissile;
}

static void __fastcall SkillsSorOnInfernoUse(UNIT *ptUnit, int nLevel)
{
	SkillsSorSpawnInfernoFlame(ptUnit, SKILL_INFERNO, nLevel, MISSILE_INFERNOFLAME1, 61);
}

void __fastcall SkillsSorOnMissileMadeSetPath(UNIT *ptMissile, DWORD dwMissileIndex)
{
	struct PATH *ptPath;
	int nRange;

	if (!ptMissile)
		return;
	nRange = (int)MissileGetRange(ptMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		MissileSetRange(ptMissile, nRange);
		MissileSetRangeLeft(ptMissile, nRange);
	}
	ptPath = ptMissile->ptPath;
	SeedSet(&ptMissile->tSeed, PathGetTargetXRaw((DWORD)ptPath) + dwMissileIndex);
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, ptMissile);
}

void __fastcall SkillsSorOnChargedBoltUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreateMissile;
	int nCount;
	int i;

	ptUnit->dwFlags0 |= 64;
	nCount = SkillsCalcParamOneByLevel(SKILL_CHARGED_BOLT, nLevel);
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = ptUnit;
	tCreateMissile.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreateMissile.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.dwMissile = 56;
	tCreateMissile.pfnModify = SkillsSorOnMissileMadeSetPath;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&tCreateMissile.nDX, (DWORD *)&tCreateMissile.nDY))
		return;
#line 229
	D2ASSERT(tCreateMissile.nDX && tCreateMissile.nDY);
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreateMissile);
	}
}

static BOOL __fastcall SkillsSorOnFrozenArmorStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(2423, ptUnit, 8, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsSorOnShiverArmorStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(2440, ptUnit, 8, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsSorOnChillingArmorStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(2440, ptUnit, 8, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsSorOnHydraStart(UNIT *ptUnit, int nLevel)
{
	int nY;
	int nX;
	DWORD hRoom;

	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return FALSE;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return FALSE;
	hRoom = (DWORD)D2CommonDungeonFindRoomGame(hRoom, nX, nY);
	if (!hRoom)
		return FALSE;
	return !DungeonRoomIsTown(hRoom);
}

static BOOL __fastcall SkillsSorOnTelekinesisStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if ((int)UnitGetProximityMetric(ptUnit, ptTarget) > (int)SkillsGetTypeParamOne(SKILL_TELEKINESIS))
		return FALSE;
	if ((int)ptTarget->eType >= 0 && (int)ptTarget->eType <= 1)
	{
		if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
			return FALSE;
		if (DungeonRoomIsTown(UnitGetPathRoom(ptTarget)))
			return FALSE;
		if (!UnitTestSelectEnemy(ptUnit, ptTarget))
			return FALSE;
	}
	SoundInstCreateOrReuse(2442, ptUnit, 8, 0, 0);
	return TRUE;
}
static BOOL __fastcall SkillsSorOnEnergyShieldStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(2404, ptUnit, 8, 0, 0);
	return TRUE;
}

void __fastcall SkillsSorOnNovaUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_NOVA, 65535, (DWORD)nLevel, MissileTblsGetVel(MISSILE_NOVA));
}

void __fastcall SkillsSorOnFireWallUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	DWORD hRoom;
	int nDX;
	int nDY;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	if (!SkillsTestMissileAimFree(ptUnit, 68))
		return;
	hRoom = UnitGetPathRoom(ptUnit);
	if (DungeonRoomIsTown(D2CommonDungeonFindRoomGame(hRoom, nX, nY)))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 68;
	nDX = (int)D2CommonUnitGetX(ptUnit) - nX;
	nDY = (int)D2CommonUnitGetY(ptUnit) - nY;
	tCreate.nDX = nX - nDY;
	tCreate.nDY = nDX + nY;
	MissileSpawnFromArgs(&tCreate);
	tCreate.nDX = nDY + nX;
	tCreate.nDY = nY - nDX;
	MissileSpawnFromArgs(&tCreate);
	tCreate.nDX = 0;
	tCreate.nDY = 0;
	tCreate.dwFlags = 1;
	tCreate.dwMissile = 69;
	MissileSpawnFromArgs(&tCreate);
}

void __fastcall SkillsSorOnChainLightningUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwValue;
	UNIT *ptMissile;

	dwValue = (DWORD)((int)SkillsCalcParamThreeByLevel(SKILL_CHAIN_LIGHTNING, nLevel) / 5);
	ptUnit->dwFlags0 |= 64;
	ptMissile = SkillsSpawnMissileTowardAim(ptUnit, MISSILE_CHAINLIGHTNING, (DWORD)nLevel);
	if (ptMissile)
		MissileSetScratchFirst(ptMissile, dwValue);
}

void __fastcall SkillsSorOnMeteorUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;

	ptUnit->dwFlags0 |= 64;
	if (!SkillsTestMissileAimFree(ptUnit, MISSILE_METEORCENTER))
		return;
	ptMissile = SkillsSpawnMissileAtAim(ptUnit, MISSILE_METEORCENTER, (DWORD)nLevel);
	if (!ptMissile)
		return;
	if (ptMissile->field_84)
		DLightMapSetRadiusNow((LIGHT *)ptMissile->field_84, 4);
	SoundInstCreateOrReuse(2437, ptMissile, 0, 0, 0);
}

void __fastcall SkillsSorOnBlizzardUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 64;
	if (SkillsTestMissileAimFree(ptUnit, MISSILE_BLIZZARDCENTER))
		SkillsSpawnMissileAtAim(ptUnit, MISSILE_BLIZZARDCENTER, (DWORD)nLevel);
}

void __fastcall SkillsSorOnFrozenOrbUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;

	ptUnit->dwFlags0 |= 64;
	ptMissile = SkillsSpawnMissileTowardAim(ptUnit, MISSILE_FROZENORB, (DWORD)nLevel);
	if (ptMissile)
		MissileSetScratchFirst(ptMissile, 0);
}

static void __fastcall SkillsSorOnEnchantUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
		UnitTestSelectEnemy(ptUnit, ptTarget);
}

void __fastcall SkillsSorOnFrostNovaUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_FROSTNOVA, 65535, (DWORD)nLevel, MissileTblsGetVel(MISSILE_FROSTNOVA));
}

void __fastcall SkillsSorUpdateShiverArmor(UNIT *ptUnit)
{
	DWORD hSkill;
	int nCount;
	int nX;
	int nY;
	DWORD *ptSeed;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, 50);
	if (!hSkill)
		return;
	nCount = (int)SkillsGetNodeScratchC(hSkill);
	SkillsSetNodeScratchC(hSkill, nCount + 1);
	if (nCount % 10)
		return;
	ptSeed = &ptUnit->tSeed;
	nX = (int)D2CommonUnitGetX(ptUnit);
	nX += (int)SeedRand(ptSeed, 10) - 5;
	nY = (int)D2CommonUnitGetY(ptUnit);
	nY += (int)SeedRand(ptSeed, 10) - 5;
	MissileSpawnWithParticles(ptUnit, MISSILE_SPARKLE, (DWORD)nX, (DWORD)nY, 1, SeedRand(ptSeed, 3));
}
void __fastcall SkillsSorUpdateBlaze(UNIT *ptUnit)
{
	CMISSILEARGS tCreate;
	int nLevel;
	int nX;
	int nY;
	PATH *ptPath;

	ptPath = ptUnit->ptPath;
	if (!StepTestSquareCrossed(ptPath))
		return;
	if (ptUnit->eType == UNIT_MONSTER)
		nLevel = (int)SkillsCalcNodeLevel(ptUnit, SkillsFindByKeyAnyItem(ptUnit, 187), 1);
	else
		nLevel = (int)SkillsCalcNodeLevel(ptUnit, SkillsFindByKeyAnyItem(ptUnit, 46), 1);
	UnitGetPathRoom(ptUnit);
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	switch (SeedRand(&ptUnit->tSeed, 3))
	{
	case 0:
		tCreate.dwMissile = 104;
		break;
	case 1:
		tCreate.dwMissile = 105;
		break;
	case 2:
		tCreate.dwMissile = 69;
		break;
	}
	MissileSpawnFromArgs(&tCreate);
}

void __fastcall SkillsSorOnThunderStormHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges)
{
	CMISSILEARGS tCreate;
	UNIT *ptMissile;

	if (!ptUnit || !ptTarget)
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nX = D2CommonUnitGetX(ptTarget);
	tCreate.nY = D2CommonUnitGetY(ptTarget);
	tCreate.dwMissile = 166;
	tCreate.nLevel = nLevel;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (ptMissile)
	{
		ParticleSetPlace(ptMissile, 0, 0, 280);
		ParticleSetSpeed(ptMissile, 0, 0, (DWORD)-40, 1);
	}
	EnvStartLightning(0);
	GfxUnitAddOverlay(ptTarget, 1, 2, 0, 0, 0, 0, 0);
}

void __fastcall SkillsSorOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_SORCERESS_FIRST;
#line 730
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_SORCERESS_SKILLS);
	if (!hSkill)
		return;
	if (sgatSorceressSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatSorceressSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	if (sgatSorceressSkills[nSkillId].pfnDo)
		sgatSorceressSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsSorOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	nSkillId -= SKILL_SORCERESS_FIRST;
#line 758
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_SORCERESS_SKILLS);
	if (sgatSorceressSkills[nSkillId].pfnStart && !sgatSorceressSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached(ptUnit, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndChangeMode(ptUnit, 1);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
		return;
	}
	if (sgatSorceressSkills[nSkillId].dwStartSound)
		SoundInstCreateOrReuse(sgatSorceressSkills[nSkillId].dwStartSound, ptUnit, 0, 0, 0);
	if (sgatSorceressSkills[nSkillId].nOverlay != -1)
		GfxUnitAddOverlay(ptUnit, (DWORD)sgatSorceressSkills[nSkillId].nOverlay, 2, 0, 0, 0, 0, 0);
	if (sgatSorceressSkills[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgatSorceressSkills[nSkillId].dwMissile);
}

void __fastcall SkillsSorSpawnReturnFire(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	DWORD hList;

	ptOwner = UnitFindReferenced(ptMissile);
	hList = StatsFindListByState(ptTarget, 20);
	if (!ptOwner || !hList)
		return;
	if (!UnitTestSelectEnemy(ptTarget, ptOwner))
		return;
	if (!((MISSILESTXT *)MissileTblsGetMissile(ptMissile->dwClassId))->ReturnFire)
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = ptTarget;
	tCreate.hSpawnLocation = ptTarget;
	tCreate.nLevel = (int)StatsListGetValueA(hList, 168);
	tCreate.dwMissile = 264;
	tCreate.nDX = (int)D2CommonUnitGetX(ptOwner);
	tCreate.nDY = (int)D2CommonUnitGetY(ptOwner);
	MissileSpawnFromArgs(&tCreate);
	GfxUnitAddOverlay(ptTarget, 44, 2, 0, 0, 0, 0, 0);
}
