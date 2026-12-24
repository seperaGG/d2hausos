#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Skills\\SkillsSor.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

#define NUM_SORCERESS_SKILLS		30
#define SKILL_SORCERESS_FIRST		36

BOOL __fastcall SkillsSorInfernoStartUnused(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnStateListEnd(UNIT *ptUnit, DWORD dwState);
static BOOL __fastcall SkillsSorOnInfernoStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorSpawnInfernoFlame(UNIT *ptUnit, int nLevel, DWORD dwMissile, DWORD dwMissile2);
static void __fastcall SkillsSorOnInfernoUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnMissileMadeSetPath(UNIT *ptMissile, DWORD dwMissileIndex);
static void __fastcall SkillsSorOnChargedBoltUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnFrozenArmorStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnShiverArmorStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnChillingArmorStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnHydraStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnTelekinesisStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsSorOnEnergyShieldStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnNovaUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnFireWallUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnChainLightningUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnMeteorUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnBlizzardUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnFrozenOrbUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnEnchantUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsSorOnFrostNovaUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorUpdateShiverArmor(UNIT *ptUnit);
void __fastcall SkillsSorUpdateBlaze(UNIT *ptUnit);
void __fastcall SkillsSorOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsSorOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsSorSpawnReturnFire(UNIT *ptMissile, UNIT *ptTarget);

static const SKILLCLASS sgatSorceressSkills[NUM_SORCERESS_SKILLS] =
{
	{ 1822, 29, NULL, 58, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1821, 34, NULL, 65535, 0, SkillsSorOnChargedBoltUse },
	{ 1820, 31, NULL, 59, 0, NULL },
	{ 1820, 31, SkillsSorOnFrozenArmorStart, 65535, 0, NULL },
	{ 0, -1, SkillsSorOnInfernoStart, 65535, 0, SkillsSorOnInfernoUse },
	{ 1821, 34, NULL, 65535, 0, NULL },
	{ 1821, 186, SkillsSorOnTelekinesisStart, 65535, 0, NULL },
	{ 1820, 32, NULL, 65535, 0, SkillsSorOnFrostNovaUse },
	{ 1820, 31, NULL, 91, 0, NULL },
	{ 1822, 30, NULL, 67, 0, NULL },
	{ 1822, 30, NULL, 62, 0, NULL },
	{ 1821, 34, NULL, 65535, 0, SkillsSorOnNovaUse },
	{ 1821, 34, NULL, 98, 0, NULL },
	{ 1820, 32, SkillsSorOnShiverArmorStart, 65535, 0, NULL },
	{ 1822, 30, NULL, 65535, 0, SkillsSorOnFireWallUse },
	{ 1826, -1, NULL, 65535, 0, SkillsSorOnEnchantUse },
	{ 1821, 34, NULL, 65535, 0, SkillsSorOnChainLightningUse },
	{ 1864, 45, NULL, 65535, 0, NULL },
	{ 1820, 32, NULL, 96, 0, NULL },
	{ 1822, 30, NULL, 65535, 0, SkillsSorOnMeteorUse },
	{ 1866, 186, NULL, 65535, 0, NULL },
	{ 1821, 186, SkillsSorOnEnergyShieldStart, 65535, 0, NULL },
	{ 1820, 33, NULL, 65535, 0, SkillsSorOnBlizzardUse },
	{ 1820, 33, SkillsSorOnChillingArmorStart, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1822, 30, SkillsSorOnHydraStart, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1820, 33, NULL, 65535, 0, SkillsSorOnFrozenOrbUse },
	{ 0, -1, NULL, 65535, 0, NULL },
};

BOOL __fastcall SkillsSorInfernoStartUnused(UNIT *ptUnit, int nLevel)
{
	DWORD hList;

	hList = StatsFindListByState_0j(ptUnit, 12);
	if (!hList)
	{
		hList = StatsAllocList_67n(0, 2, 20, ptUnit->eType, ptUnit->dwId);
		if (!hList)
			return FALSE;
		StatsUnitLinkList_bw(ptUnit, hList);
		StatsSetListRemoveCallback_9o7(hList, SkillsSorOnStateListEnd);
		StatsSetListState_lxp(hList, 12);
		StatsUnitSetActiveStateBit_7p8(ptUnit, 12, 1);
		return TRUE;
	}
	UnitSetAnimSequencePos_nkh(ptUnit, 8);
	ptUnit->nAnimLength = 1280;
	StatsSetListEndFrame_7r(hList, 6);
	return TRUE;
}

static void __fastcall SkillsSorOnStateListEnd(UNIT *ptUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit_7p8(ptUnit, dwState, 0);
}

static BOOL __fastcall SkillsSorOnInfernoStart(UNIT *ptUnit, int nLevel)
{
	DWORD hList;

	hList = StatsFindListByState_0j(ptUnit, 12);
	if (!hList)
	{
		hList = StatsAllocList_67n(0, 2, 20, ptUnit->eType, ptUnit->dwId);
		if (!hList)
			return FALSE;
		StatsUnitLinkList_bw(ptUnit, hList);
		StatsSetListRemoveCallback_9o7(hList, SkillsSorOnStateListEnd);
		StatsSetListState_lxp(hList, 12);
		StatsUnitSetActiveStateBit_7p8(ptUnit, 12, 1);
		return TRUE;
	}
	UnitSetAnimSequencePos_nkh(ptUnit, 8);
	ptUnit->nAnimLength = 1280;
	StatsSetListEndFrame_7r(hList, 6);
	return TRUE;
}

void __fastcall SkillsSorSpawnInfernoFlame(UNIT *ptUnit, int nLevel, DWORD dwMissile, DWORD dwMissile2)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nRange;
	UNIT *ptMissile;
	MISSILESTXT *ptStats;
	DWORD dwMissileId;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	dwMissileId = SeedRand_0fv(&ptUnit->tSeed, 2) ? dwMissile : dwMissile2;
	nRange = SkillsCalcParamOneByLevel_001(SKILL_INFERNO, nLevel);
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
	{
		ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(ptMissile->dwClassId);
#line 86
		D2ASSERT(ptStats);
#line 87
		D2ASSERT(nRange);
		UnitSetMissileAnimRate_6i(ptMissile, ((int)ptStats->AnimLen << 8) / nRange);
	}
	if (StatsGetState_yq(ptUnit, 12))
	{
		UnitSetAnimSequencePos_nkh(ptUnit, 8);
		ptUnit->nAnimLength = 1280;
	}
}

static void __fastcall SkillsSorOnInfernoUse(UNIT *ptUnit, int nLevel)
{
	SkillsSorSpawnInfernoFlame(ptUnit, nLevel, MISSILE_INFERNOFLAME1, 61);
}

void __fastcall SkillsSorOnMissileMadeSetPath(UNIT *ptMissile, DWORD dwMissileIndex)
{
	struct PATH *ptPath;
	int nRange;

	if (!ptMissile)
		return;
	nRange = (int)MissileGetRange_l40(ptMissile);
	if (nRange >= 100)
	{
		nRange = 99;
		MissileSetRange_5bx(ptMissile, 99);
	}
	ptPath = ptMissile->ptPath;
	SeedSet_zey(&ptMissile->tSeed, PathGetTargetX_lcRaw((DWORD)ptPath) + dwMissileIndex);
	PathSetType_cnt(ptPath, 10);
	PathSetDistMax_0q(ptPath, nRange);
	PathCompute_34d(ptPath, ptMissile);
}

static void __fastcall SkillsSorOnChargedBoltUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreateMissile;
	int nCount;
	int i;

	ptUnit->dwFlags0 |= 64;
	nCount = SkillsCalcParamOneByLevel_001(SKILL_CHARGED_BOLT, nLevel);
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = ptUnit;
	tCreateMissile.nX = (int)UnitGetX_ypi(ptUnit);
	tCreateMissile.nY = (int)UnitGetY_a1(ptUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.dwMissile = 56;
	tCreateMissile.pfnModify = SkillsSorOnMissileMadeSetPath;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&tCreateMissile.nDX, (DWORD *)&tCreateMissile.nDY))
		return;
#line 228
	D2ASSERT(tCreateMissile.nDX && tCreateMissile.nDY);
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreateMissile);
	}
}

static BOOL __fastcall SkillsSorOnFrozenArmorStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(1846, ptUnit, 8, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsSorOnShiverArmorStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(1863, ptUnit, 8, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsSorOnChillingArmorStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(1863, ptUnit, 8, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsSorOnHydraStart(UNIT *ptUnit, int nLevel)
{
	int nY;
	int nX;
	DWORD hRoom;

	hRoom = UnitGetPathRoom_018(ptUnit);
	if (!hRoom)
		return FALSE;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return FALSE;
	hRoom = (DWORD)DungeonFindRoomGame_pr(hRoom, nX, nY);
	if (!hRoom)
		return FALSE;
	return !DungeonRoomIsTown_5b(hRoom);
}

static BOOL __fastcall SkillsSorOnTelekinesisStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if ((int)UnitGetProximityMetric_1g1(ptUnit, ptTarget) > (int)SkillsGetTypeParamOne_9t8(SKILL_TELEKINESIS))
		return FALSE;
	if ((int)ptTarget->eType >= 0 && (int)ptTarget->eType <= 1)
	{
		if (DungeonRoomIsTown_5b(UnitGetPathRoom_018(ptUnit)))
			return FALSE;
		if (DungeonRoomIsTown_5b(UnitGetPathRoom_018(ptTarget)))
			return FALSE;
		if (!UnitTestSelectEnemy(ptUnit, ptTarget))
			return FALSE;
	}
	SoundInstCreateOrReuse(1865, ptUnit, 8, 0, 0);
	return TRUE;
}
static BOOL __fastcall SkillsSorOnEnergyShieldStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(1827, ptUnit, 8, 0, 0);
	return TRUE;
}

static void __fastcall SkillsSorOnNovaUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_NOVA, 65535, (DWORD)nLevel, MissileTblsGetVel_fq(MISSILE_NOVA));
}

static void __fastcall SkillsSorOnFireWallUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int anPos[2];
	DWORD hRoom;
	int nDX;
	int nDY;
	int i;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	SkillsGetAimPosition(ptUnit, (DWORD *)&anPos[1], (DWORD *)&anPos[0]);
	hRoom = UnitGetPathRoom_018(ptUnit);
	if (!hRoom)
		return;
	anPos[1] = !CollisnTestPoint_gu6(hRoom, anPos[1], anPos[0], 1);
	if (!anPos[1])
		return;
	hRoom = UnitGetPathRoom_018(ptUnit);
	if (DungeonRoomIsTown_5b(DungeonFindRoomGame_pr(hRoom, nX, nY)))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 68;
	nDX = (int)UnitGetX_ypi(ptUnit) - nX;
	nDY = (int)UnitGetY_a1(ptUnit) - nY;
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

static void __fastcall SkillsSorOnChainLightningUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwValue;
	UNIT *ptMissile;

	dwValue = SkillsGetTypeParamTwo_cmog(SKILL_CHAIN_LIGHTNING);
	ptUnit->dwFlags0 |= 64;
	ptMissile = SkillsSpawnMissileTowardAim(ptUnit, MISSILE_CHAINLIGHTNING, (DWORD)nLevel);
	if (ptMissile)
		MissileSetScratchFirst_4s(ptMissile, dwValue);
}

static void __fastcall SkillsSorOnMeteorUse(UNIT *ptUnit, int nLevel)
{
	int anPos[2];
	DWORD hRoom;
	UNIT *ptMissile;

	SkillsGetAimPosition(ptUnit, (DWORD *)&anPos[1], (DWORD *)&anPos[0]);
	hRoom = UnitGetPathRoom_018(ptUnit);
	if (!hRoom)
		return;
	anPos[1] = !CollisnTestPoint_gu6(hRoom, anPos[1], anPos[0], 1);
	if (!anPos[1])
		return;
	ptMissile = SkillsSpawnMissileAtAim(ptUnit, MISSILE_METEORCENTER, (DWORD)nLevel);
	if (!ptMissile)
		return;
	if (ptMissile->field_84)
		DLightMapSetRadiusNow((LIGHT *)ptMissile->field_84, 4);
	SoundInstCreateOrReuse(1860, ptMissile, 0, 0, 0);
}

static void __fastcall SkillsSorOnBlizzardUse(UNIT *ptUnit, int nLevel)
{
	int anPos[2];
	DWORD hRoom;

	SkillsGetAimPosition(ptUnit, (DWORD *)&anPos[1], (DWORD *)&anPos[0]);
	hRoom = UnitGetPathRoom_018(ptUnit);
	if (!hRoom)
		return;
	anPos[1] = !CollisnTestPoint_gu6(hRoom, anPos[1], anPos[0], 1);
	if (!anPos[1])
		return;
	SkillsSpawnMissileAtAim(ptUnit, MISSILE_BLIZZARDCENTER, (DWORD)nLevel);
}

static void __fastcall SkillsSorOnFrozenOrbUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;

	ptMissile = SkillsSpawnMissileTowardAim(ptUnit, MISSILE_FROZENORB, (DWORD)nLevel);
	if (ptMissile)
		MissileSetScratchFirst_4s(ptMissile, 0);
}

static void __fastcall SkillsSorOnEnchantUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
		UnitTestSelectEnemy(ptUnit, ptTarget);
}

static void __fastcall SkillsSorOnFrostNovaUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_FROSTNOVA, 65535, (DWORD)nLevel, MissileTblsGetVel_fq(MISSILE_FROSTNOVA));
}

void __fastcall SkillsSorUpdateShiverArmor(UNIT *ptUnit)
{
	DWORD hSkill;
	int nCount;
	int nX;
	int nY;
	DWORD *ptSeed;

	hSkill = SkillsFindByKey_ij(ptUnit, 50);
	if (!hSkill)
		return;
	nCount = (int)SkillsGetNodeScratchC_4(hSkill);
	SkillsSetNodeScratchC_feq(hSkill, nCount + 1);
	if (nCount % 10)
		return;
	ptSeed = &ptUnit->tSeed;
	nX = (int)UnitGetX_ypi(ptUnit);
	nX += (int)SeedRand_0fv(ptSeed, 10) - 5;
	nY = (int)UnitGetY_a1(ptUnit);
	nY += (int)SeedRand_0fv(ptSeed, 10) - 5;
	MissileSpawnWithParticles(ptUnit, MISSILE_SPARKLE, (DWORD)nX, (DWORD)nY, 1, SeedRand_0fv(ptSeed, 3));
}
void __fastcall SkillsSorUpdateBlaze(UNIT *ptUnit)
{
	CMISSILEARGS tCreate;
	int nLevel;
	int nX;
	int nY;
	PATH *ptPath;

	ptPath = ptUnit->ptPath;
	if (!StepTestSquareCrossed_wau(ptPath))
		return;
	if (ptUnit->eType == UNIT_MONSTER)
		nLevel = (int)SkillsCalcNodeLevel_yz8(ptUnit, SkillsFindByKey_ij(ptUnit, 187), 1);
	else
		nLevel = (int)SkillsCalcNodeLevel_yz8(ptUnit, SkillsFindByKey_ij(ptUnit, 46), 1);
	UnitGetPathRoom_018(ptUnit);
	nX = (int)UnitGetX_ypi(ptUnit);
	nY = (int)UnitGetY_a1(ptUnit);
	if (DungeonRoomIsTown_5b(UnitGetPathRoom_018(ptUnit)))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	switch (SeedRand_0fv(&ptUnit->tSeed, 3))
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

void __fastcall SkillsSorOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	nSkillId -= SKILL_SORCERESS_FIRST;
#line 676
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_SORCERESS_SKILLS);
	if (!hSkill)
		return;
	if (sgatSorceressSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatSorceressSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
		if (sgatSorceressSkills[nSkillId].dwUseSound)
			SoundInstCreateOrReuse(sgatSorceressSkills[nSkillId].dwUseSound, ptUnit, 0, 0, 0);
	}
	if (sgatSorceressSkills[nSkillId].pfnDo)
		sgatSorceressSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected_tv(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsSorOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	nSkillId -= SKILL_SORCERESS_FIRST;
#line 707
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_SORCERESS_SKILLS);
	if (sgatSorceressSkills[nSkillId].pfnStart && !sgatSorceressSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached_zz(ptUnit, 0);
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
	hList = StatsFindListByState_0j(ptTarget, 20);
	if (!ptOwner || !hList)
		return;
	if (!UnitTestSelectEnemy(ptTarget, ptOwner))
		return;
	if (!((MISSILESTXT *)MissileTblsGetMissile_ga(ptMissile->dwClassId))->ReturnFire)
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = ptTarget;
	tCreate.hSpawnLocation = ptTarget;
	tCreate.nLevel = (int)StatsListGetValueA_ax(hList, 168);
	tCreate.dwMissile = 264;
	tCreate.nDX = (int)UnitGetX_ypi(ptOwner);
	tCreate.nDY = (int)UnitGetY_a1(ptOwner);
	MissileSpawnFromArgs(&tCreate);
	GfxUnitAddOverlay(ptTarget, 44, 2, 0, 0, 0, 0, 0);
}
