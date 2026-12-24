#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Skills\\SkillsNec.cpp"
#include "D2Client.h"
#include "D2Macros.h"

#define SKILL_RAISESKELETON			70
#define SKILL_RAISESKELETONMAGE		80
#define SkillsGetType(hSkill)		SkillsGetNodeType_6kRaw(hSkill)

#define NUM_NECROMANCER_SKILLS		30
#define SKILL_NECROMANCER_FIRST		66

static BOOL __fastcall SkillsNecSpawnBoneCast(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnTeethUse(UNIT *ptUnit, int nLevel);
BOOL __fastcall SkillsNecOnCorpseExplosionStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnCorpseExplosionUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnPoisonNovaUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnRaiseSkeletonStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnRaiseSkeletonUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecSpawnCurseCast(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnBonePrisonStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnIronGolemStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnAmplifyDamageUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecSpawnCurseCenter(UNIT *ptUnit, int nLevel, DWORD dwSpawnMissile, DWORD dwSkill);
static void __fastcall SkillsNecOnWeakenUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnDimVisionUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnIronMaidenUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnTerrorUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnAttractStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnLifeTapUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnPoisonExplosionStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnPoisonExplosionUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnConfuseUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnDecrepifyUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnLowerResistUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnBoneSpiritUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnReviveStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsNecOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);
static const SKILLCLASS sgatNecromancerSkills[NUM_NECROMANCER_SKILLS] =
{
	{ 1887, -1, SkillsNecSpawnCurseCast, 65535, 0, SkillsNecOnAmplifyDamageUse },
	{ 1870, -1, SkillsNecSpawnBoneCast, 65535, 0, SkillsNecOnTeethUse },
	{ 1871, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1893, -1, SkillsNecOnRaiseSkeletonStart, 65535, 0, SkillsNecOnRaiseSkeletonUse },
	{ 1887, -1, SkillsNecSpawnCurseCast, 65535, 0, SkillsNecOnDimVisionUse },
	{ 1887, -1, SkillsNecSpawnCurseCast, 65535, 0, SkillsNecOnWeakenUse },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1880, -1, SkillsNecOnCorpseExplosionStart, 65535, 0, SkillsNecOnCorpseExplosionUse },
	{ 1893, -1, NULL, 65535, 0, NULL },
	{ 1887, -1, SkillsNecSpawnCurseCast, 65535, 0, SkillsNecOnIronMaidenUse },
	{ 1887, -1, SkillsNecSpawnCurseCast, 65535, 0, SkillsNecOnTerrorUse },
	{ 1870, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1893, -1, SkillsNecOnRaiseSkeletonStart, 65535, 0, SkillsNecOnRaiseSkeletonUse },
	{ 1887, -1, SkillsNecSpawnCurseCast, 65535, 0, SkillsNecOnConfuseUse },
	{ 1887, -1, SkillsNecSpawnCurseCast, 65535, 0, SkillsNecOnLifeTapUse },
	{ 1880, -1, SkillsNecOnPoisonExplosionStart, 65535, 0, SkillsNecOnPoisonExplosionUse },
	{ 1870, -1, SkillsNecSpawnBoneCast, 192, 0, NULL },
	{ 1893, -1, NULL, 65535, 0, NULL },
	{ 1887, -1, SkillsNecOnAttractStart, 65535, 0, NULL },
	{ 1887, -1, SkillsNecSpawnCurseCast, 65535, 0, SkillsNecOnDecrepifyUse },
	{ 1870, -1, SkillsNecOnBonePrisonStart, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1893, -1, SkillsNecOnIronGolemStart, 65535, 0, NULL },
	{ 1887, -1, SkillsNecSpawnCurseCast, 65535, 0, SkillsNecOnLowerResistUse },
	{ 1895, -1, NULL, 65535, 0, SkillsNecOnPoisonNovaUse },
	{ 1870, -1, NULL, 65535, 0, SkillsNecOnBoneSpiritUse },
	{ 1893, -1, NULL, 65535, 0, NULL },
	{ 1898, -1, SkillsNecOnReviveStart, 65535, 0, NULL },
};

static BOOL __fastcall SkillsNecSpawnBoneCast(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nDist;
	int nFromX;
	int nFromY;
	UNIT *ptMissile;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return TRUE;
	nDX = nX - (int)UnitGetX_ypi(ptUnit);
	nDY = nY - (int)UnitGetY_a1(ptUnit);
	nDist = UnitUtilGetDistance_73(ptUnit, nX, nY);
	if (!nDist)
		nDist = 1;
	nFromX = (int)UnitGetX_ypi(ptUnit) + nDX * 2 / nDist;
	nFromY = (int)UnitGetY_a1(ptUnit) + nDY * 2 / nDist;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nLevel = nLevel;
	tCreate.nX = nFromX;
	tCreate.nY = nFromY;
	tCreate.dwFlags = 3;
	tCreate.dwMissile = 218;
	tCreate.hSource = ptUnit;
	tCreate.nDX = nDX * 5;
	tCreate.nDY = nDY * 5;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return TRUE;
	PathSetFacingSmoothed_3d(ptMissile->ptPath, UnitSetPositionExtra_02(ptUnit, nX, nY));
	return TRUE;
}

static void __fastcall SkillsNecOnTeethUse(UNIT *ptUnit, int nLevel)
{
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nCount;

	nCount = SkillsCalcParamOneByLevel_001(SKILL_TEETH, nLevel);
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nDX = nX - (int)UnitGetX_ypi(ptUnit);
	nDY = nY - (int)UnitGetY_a1(ptUnit);
	SkillsCalcStepLonger(&nDX, &nDY);
	SkillsCalcStepTurnShort(&nDX, &nDY);
	nX -= nDX * nCount / 2;
	nY -= nDY * nCount / 2;
	for (; nCount > 0; nCount--)
	{
		MissileSpawnTowardsPosition(ptUnit, MISSILE_TEETH, nX, nY, (DWORD)nLevel);
		nX += nDX;
		nY += nDY;
	}
}

BOOL __fastcall SkillsNecOnCorpseExplosionStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget) {
		if (!SkillsUnitTestGuardB_2y6(ptTarget) && ptUnit == UnitGetPlayer())
			return FALSE;
		SkillsSetNodeScratchC_feq(hSkill, UnitGetX_ypi(ptTarget));
		SkillsSetNodeScratchD_85(hSkill, UnitGetY_a1(ptTarget));
		SkillsSetNodeScratchE_zgk(hSkill, ptTarget->dwClassId);
		return TRUE; }
	return FALSE;
}

void __fastcall SkillsNecOnCorpseExplosionUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD hSkill;
	DWORD *pdwSeed;
	MONSTATS *ptStats;
	UNIT *ptMissile;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	memset(&tCreate, 0, sizeof(tCreate));
	pdwSeed = &ptUnit->tSeed;
	tCreate.dwFlags = 8225;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;

	tCreate.nDX = (int)SkillsGetNodeScratchC_4(hSkill) + ((int)SeedRand_0fv(pdwSeed, 3)) - 1;

	tCreate.nDY = ((int)SeedRand_0fv(pdwSeed, 3)) + (int)SkillsGetNodeScratchD_rxu(hSkill) - 1;
	tCreate.nX = (int)SkillsGetNodeScratchC_4(hSkill);
	tCreate.nY = (int)SkillsGetNodeScratchD_rxu(hSkill);
	tCreate.nLevel = nLevel;
	ptStats = (MONSTATS *)MonsterTblsGetStats_e3(SkillsGetNodeScratchE_5iq(hSkill));
	tCreate.dwMissile = 115;
	if (ptStats->eSmall)
		SkillsSpawnMissileSpread(ptUnit, &tCreate, 0, 1);
	else if (ptStats->eLarge)
	{
		SkillsSpawnMissileSpread(ptUnit, &tCreate, 3, 3);
		tCreate.dwMissile = 20;
		SkillsSpawnMissileSpread(ptUnit, &tCreate, 2, 4);
	}
	else
	{
		SkillsSpawnMissileSpread(ptUnit, &tCreate, 2, 2);
		tCreate.dwMissile = 21;
		SkillsSpawnMissileSpread(ptUnit, &tCreate, 1, 3);
	}
	tCreate.nX = (int)SkillsGetNodeScratchC_4(hSkill);
	tCreate.nY = (int)SkillsGetNodeScratchD_rxu(hSkill);
	tCreate.dwMissile = 42;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	tCreate.nLevel = 2;
	tCreate.dwMissile = 151;
	MissileSpawnFromArgs(&tCreate);
	SoundInstCreateOrReuse(1881, ptMissile, 0, 0, 0);
}

static void __fastcall SkillsNecOnPoisonNovaUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_POISONNOVA, 65535, (DWORD)nLevel, MissileTblsGetVel_fq(MISSILE_POISONNOVA));
}

static BOOL __fastcall SkillsNecOnRaiseSkeletonStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
#line 207
	D2ASSERT(hSkill);
#line 208
	D2ASSERT(SkillsGetType (hSkill) == SKILL_RAISESKELETON ||
		SkillsGetType (hSkill) == SKILL_RAISESKELETONMAGE);
	if (!SkillsUnitTestGuardF_x9n(ptTarget, 0) || ptTarget->dwMode != 12)
		return FALSE;
	SkillsSetNodeScratchC_feq(hSkill, UnitGetX_ypi(ptTarget));
	SkillsSetNodeScratchD_85(hSkill, UnitGetY_a1(ptTarget));
	return TRUE;
}

static void __fastcall SkillsNecOnRaiseSkeletonUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
#line 234
	D2ASSERT(hSkill);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 8193;
	tCreate.hSource = ptUnit;
	tCreate.nLevel = 1;
	tCreate.dwMissile = 115;
	tCreate.nX = (int)SkillsGetNodeScratchC_4(hSkill);
	tCreate.nY = (int)SkillsGetNodeScratchD_rxu(hSkill);
	MissileSpawnFromArgs(&tCreate);
	SkillsSetNodeScratchC_feq(hSkill, 0);
	SkillsSetNodeScratchD_85(hSkill, 0);
}
static BOOL __fastcall SkillsNecSpawnCurseCast(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileTowardAim(ptUnit, MISSILE_CURSECAST, (DWORD)nLevel);
	return TRUE;
}

static BOOL __fastcall SkillsNecOnBonePrisonStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	return !DungeonRoomIsTown_5b(UnitGetPathRoom_018(ptTarget));
}

static BOOL __fastcall SkillsNecOnIronGolemStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (ptTarget->eType != UNIT_ITEM)
		return FALSE;
	return ITEMSTestTypeBitfieldSecondBit_qff(ptTarget->dwClassId) != 0;
}
static void __fastcall SkillsNecOnAmplifyDamageUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 181, SKILL_NECROMANCER_START);
}

static void __fastcall SkillsNecSpawnCurseCenter(UNIT *ptUnit, int nLevel, DWORD dwSpawnMissile, DWORD dwSkill)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nRadius;
	UNIT *ptMissile;
	LIGHT *ptLight;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nRadius = (int)SkillsGetTypeParamTwo_cmog(dwSkill) * (nLevel - 1) / 2;
	nRadius += (int)SkillsGetTypeParamOne_9t8(dwSkill);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 191;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	UnitDestroyLight(ptMissile);
	ptLight = DLightMapCreateLight(ptMissile, 1, 1, 255, 255, 0, 0);
	if (ptLight)
	{
		DLightMapSetRadius(ptLight, nRadius);
		ptMissile->field_84 = (DWORD)ptLight;
	}
	MissileSetSpawnClass_svt(ptMissile, dwSpawnMissile);
	MissileSetSpawnRadius_6s(ptMissile, nRadius);
}

static void __fastcall SkillsNecOnWeakenUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 183, SKILL_WEAKEN);
}

static void __fastcall SkillsNecOnDimVisionUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 182, SKILL_DIM_VISION);
}

static void __fastcall SkillsNecOnIronMaidenUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 184, SKILL_IRON_MAIDEN);
}

static void __fastcall SkillsNecOnTerrorUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 185, SKILL_TERROR);
}

static BOOL __fastcall SkillsNecOnAttractStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = SkillsFindByKey_ij(ptUnit, 86);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	SkillsSetNodeScratchC_feq(hSkill, ptTarget->eType);
	SkillsSetNodeScratchD_85(hSkill, ptTarget->dwId);
	SkillsSpawnMissileTowardAim(ptUnit, MISSILE_CURSECAST, (DWORD)nLevel);
	return TRUE;
}

static void __fastcall SkillsNecOnLifeTapUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 187, SKILL_LIFE_TAP);
}

static BOOL __fastcall SkillsNecOnPoisonExplosionStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget || !SkillsUnitTestGuardB_2y6(ptTarget))
		return FALSE;
	SkillsSetNodeScratchC_feq(hSkill, UnitGetX_ypi(ptTarget));
	SkillsSetNodeScratchD_85(hSkill, UnitGetY_a1(ptTarget));
	SkillsSetNodeScratchE_zgk(hSkill, ptTarget->dwClassId);
	return TRUE;
}

static void __fastcall SkillsNecOnPoisonExplosionUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD hSkill;
	UNIT *ptMissile;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	if (!MonsterTblsGetStats_e3(SkillsGetNodeScratchE_5iq(hSkill)))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 8193;
	tCreate.hSource = ptUnit;
	tCreate.nX = (int)SkillsGetNodeScratchC_4(hSkill);
	tCreate.nY = (int)SkillsGetNodeScratchD_rxu(hSkill);
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 116;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	tCreate.nLevel = 2;
	tCreate.dwMissile = 152;
	MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	MissileSpawnRing(ptMissile, MISSILE_POISONEXPLOSIONCLOUD, 0);
	SoundInstCreateOrReuse(1881, ptMissile, 0, 0, 0);
}

static void __fastcall SkillsNecOnConfuseUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 188, SKILL_CONFUSE);
}
static void __fastcall SkillsNecOnDecrepifyUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 189, SKILL_DECREPIFY);
}

static void __fastcall SkillsNecOnLowerResistUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 190, SKILL_LOWER_RESIST);
}

static void __fastcall SkillsNecOnBoneSpiritUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	UNIT *ptTarget;
	UNIT *ptMissile;
	int nDX;
	int nDY;

	ptUnit->dwFlags0 |= 64;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.hTarget = ptTarget;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.dwMissile = 193;
	if (!ptTarget)
		tCreate.dwFlags = 1056;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	if (ptTarget)
	{
		MissileSetScratchFirst_4s(ptMissile, 1);
		return;
	}
	MissileSetScratchFirst_4s(ptMissile, 2);
	nDX = nX - (int)UnitGetX_ypi(ptUnit);
	nDY = nY - (int)UnitGetY_a1(ptUnit);
	MissileSetScratchSecond_hj5(ptMissile, ((DWORD)(int)(short)nDY << 16) + (DWORD)(int)(short)nDX);
}

static BOOL __fastcall SkillsNecOnReviveStart(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	UNIT *ptMissile;
	DWORD dwMissile;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget || ptTarget->eType != UNIT_MONSTER)
		return FALSE;
	if (MonsterUnitGetTypeLocalIndex_82(ptTarget) == 78)
		return FALSE;
	if (!SkillsUnitTestGuardF_x9n(ptTarget, 0))
		return FALSE;
	if (!MonsterTestNotUniqueNorSuper(ptTarget))
		return FALSE;
	switch (((MONSTATS *)MonsterTblsGetStats_e3(ptTarget->dwClassId))->OverlayHeight)
	{
	case 1:
		dwMissile = 268;
		break;
	case 2:
		dwMissile = 269;
		break;
	case 3:
		dwMissile = 270;
		break;
	default:
		dwMissile = 269;
		break;
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 8192;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptTarget;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = dwMissile;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (ptMissile)
		SoundInstCreateOrReuse(1899, ptMissile, 0, 0, 0);
	return TRUE;
}

void __fastcall SkillsNecOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	nSkillId -= SKILL_NECROMANCER_FIRST;
#line 799
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_NECROMANCER_SKILLS);
	if (!hSkill)
		return;
	if (sgatNecromancerSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatNecromancerSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
		if (sgatNecromancerSkills[nSkillId].dwUseSound)
			SoundInstCreateOrReuse(sgatNecromancerSkills[nSkillId].dwUseSound, ptUnit, 0, 0, 0);
	}
	if (sgatNecromancerSkills[nSkillId].pfnDo)
		sgatNecromancerSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected_tv(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsNecOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	nSkillId -= SKILL_NECROMANCER_FIRST;
#line 830
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_NECROMANCER_SKILLS);
	if (sgatNecromancerSkills[nSkillId].pfnStart && !sgatNecromancerSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached_zz(ptUnit, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndChangeMode(ptUnit, 1);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
		return;
	}
	if (sgatNecromancerSkills[nSkillId].dwStartSound)
		SoundInstCreateOrReuse(sgatNecromancerSkills[nSkillId].dwStartSound, ptUnit, 0, 0, 0);
	if (sgatNecromancerSkills[nSkillId].nOverlay != -1)
		GfxUnitAddOverlay(ptUnit, (DWORD)sgatNecromancerSkills[nSkillId].nOverlay, 2, 0, 0, 0, 0, 0);
	if (sgatNecromancerSkills[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgatNecromancerSkills[nSkillId].dwMissile);
}
