#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Skills\\SkillsNec.cpp"
#include "D2Client.h"
#include "D2Macros.h"

#define SKILL_RAISESKELETON			70
#define SKILL_RAISESKELETONMAGE		80
#define SkillsGetType(hSkill)		SkillsGetNodeTypeRaw((DWORD)(hSkill))

#define NUM_NECROMANCER_SKILLS		30
#define SKILL_NECROMANCER_FIRST		66

static BOOL __fastcall SkillsNecSpawnBoneCast(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnTeethUse(UNIT *ptUnit, int nLevel);
BOOL __fastcall SkillsNecOnCorpseExplosionStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnCorpseExplosionUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnPoisonNovaUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecSpawnCorpseExplosion(UNIT *ptUnit, int nLevel, int nX, int nY, DWORD dwClassId);
void __fastcall SkillsNecSpawnPoisonExplosion(UNIT *ptUnit, int nLevel, int nX, int nY, DWORD dwClassId);
static BOOL __fastcall SkillsNecOnRaiseSkeletonStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnRaiseSkeletonUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecSpawnCurseCast(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnBonePrisonStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnIronGolemStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnAmplifyDamageUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecSpawnCurseCenter(UNIT *ptUnit, int nLevel, DWORD dwSpawnMissile, DWORD dwSkill);
void __fastcall SkillsNecOnWeakenUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnDimVisionUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnIronMaidenUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnTerrorUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnAttractStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnLifeTapUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnPoisonExplosionStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsNecOnPoisonExplosionUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnConfuseUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnDecrepifyUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnLowerResistUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnBoneSpiritUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsNecOnReviveStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsNecOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);
static const SKILLCLASS sgatNecromancerSkills[NUM_NECROMANCER_SKILLS] =
{
	{ 2464, -1, SkillsNecSpawnCurseCast, 65535, SkillsNecOnAmplifyDamageUse },
	{ 2447, -1, SkillsNecSpawnBoneCast, 65535, SkillsNecOnTeethUse },
	{ 2448, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2470, -1, SkillsNecOnRaiseSkeletonStart, 65535, SkillsNecOnRaiseSkeletonUse },
	{ 2464, -1, SkillsNecSpawnCurseCast, 65535, SkillsNecOnDimVisionUse },
	{ 2464, -1, SkillsNecSpawnCurseCast, 65535, SkillsNecOnWeakenUse },
	{ 0, -1, NULL, 65535, NULL },
	{ 2457, -1, SkillsNecOnCorpseExplosionStart, 65535, SkillsNecOnCorpseExplosionUse },
	{ 2470, -1, NULL, 65535, NULL },
	{ 2464, -1, SkillsNecSpawnCurseCast, 65535, SkillsNecOnIronMaidenUse },
	{ 2464, -1, SkillsNecSpawnCurseCast, 65535, SkillsNecOnTerrorUse },
	{ 2447, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2470, -1, SkillsNecOnRaiseSkeletonStart, 65535, SkillsNecOnRaiseSkeletonUse },
	{ 2464, -1, SkillsNecSpawnCurseCast, 65535, SkillsNecOnConfuseUse },
	{ 2464, -1, SkillsNecSpawnCurseCast, 65535, SkillsNecOnLifeTapUse },
	{ 2457, -1, SkillsNecOnPoisonExplosionStart, 65535, SkillsNecOnPoisonExplosionUse },
	{ 2447, -1, SkillsNecSpawnBoneCast, 192, NULL },
	{ 2470, -1, NULL, 65535, NULL },
	{ 2464, -1, SkillsNecOnAttractStart, 65535, NULL },
	{ 2464, -1, SkillsNecSpawnCurseCast, 65535, SkillsNecOnDecrepifyUse },
	{ 2447, -1, SkillsNecOnBonePrisonStart, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2470, -1, SkillsNecOnIronGolemStart, 65535, NULL },
	{ 2464, -1, SkillsNecSpawnCurseCast, 65535, SkillsNecOnLowerResistUse },
	{ 2472, -1, NULL, 65535, SkillsNecOnPoisonNovaUse },
	{ 2447, -1, NULL, 65535, SkillsNecOnBoneSpiritUse },
	{ 2470, -1, NULL, 65535, NULL },
	{ 2475, -1, SkillsNecOnReviveStart, 65535, NULL },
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
	nDX = nX - (int)D2CommonUnitGetX(ptUnit);
	nDY = nY - (int)D2CommonUnitGetY(ptUnit);
	nDist = UnitUtilGetDistance(ptUnit, nX, nY);
	if (!nDist)
		nDist = 1;
	nFromX = (int)D2CommonUnitGetX(ptUnit) + nDX * 2 / nDist;
	nFromY = (int)D2CommonUnitGetY(ptUnit) + nDY * 2 / nDist;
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
	PathSetFacingSmoothed(ptMissile->ptPath, UnitSetPositionExtra(ptUnit, nX, nY));
	return TRUE;
}

void __fastcall SkillsNecOnTeethUse(UNIT *ptUnit, int nLevel)
{
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nCount;

	nCount = SkillsCalcParamOneByLevel(SKILL_TEETH, nLevel);
	ptUnit->dwFlags0 |= 64;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nDX = nX - (int)D2CommonUnitGetX(ptUnit);
	nDY = nY - (int)D2CommonUnitGetY(ptUnit);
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

	hSkill = UnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget) {
		if (!SkillsUnitTestGuardB(ptTarget) && ptUnit == UnitGetPlayer())
			return FALSE;
		SkillsSetNodeScratchC(hSkill, D2CommonUnitGetX(ptTarget));
		SkillsSetNodeScratchD(hSkill, D2CommonUnitGetY(ptTarget));
		SkillsSetNodeScratchE(hSkill, ptTarget->dwClassId);
		return TRUE; }
	return FALSE;
}

void __fastcall SkillsNecSpawnCorpseExplosion(UNIT *ptUnit, int nLevel, int nX, int nY, DWORD dwClassId)
{
	CMISSILEARGS tCreate;
	DWORD *pdwSeed;
	MONSTATS *ptStats;
	UNIT *ptMissile;

	memset(&tCreate, 0, sizeof(tCreate));
	pdwSeed = &ptUnit->tSeed;
	ptUnit->dwFlags0 |= 64;
	tCreate.dwFlags = 8225;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nDX = nX + (int)SeedRand(pdwSeed, 3) - 1;
	tCreate.nDY = nY + (int)SeedRand(pdwSeed, 3) - 1;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	ptStats = (MONSTATS *)MonsterTblsGetStats(dwClassId);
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
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.dwMissile = 42;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	tCreate.nLevel = 2;
	tCreate.dwMissile = 151;
	MissileSpawnFromArgs(&tCreate);
	SoundInstCreateOrReuse(2458, ptMissile, 0, 0, 0);
}

void __fastcall SkillsNecOnCorpseExplosionUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
#line 184
	D2ASSERT(hSkill);
	SkillsNecSpawnCorpseExplosion(ptUnit, nLevel, (int)SkillsGetNodeScratchC(hSkill), (int)SkillsGetNodeScratchD(hSkill), SkillsGetNodeScratchE(hSkill));
}

void __fastcall SkillsNecOnPoisonNovaUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_POISONNOVA, 65535, (DWORD)nLevel, MissileTblsGetVel(MISSILE_POISONNOVA));
}

static BOOL __fastcall SkillsNecOnRaiseSkeletonStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
#line 215
	D2ASSERT(hSkill);
#line 216
	D2ASSERT(SkillsGetType (hSkill) == SKILL_RAISESKELETON ||
		SkillsGetType (hSkill) == SKILL_RAISESKELETONMAGE);
	if (!SkillsUnitTestGuardF(ptTarget, 0) || ptTarget->dwMode != 12)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, D2CommonUnitGetX(ptTarget));
	SkillsSetNodeScratchD(hSkill, D2CommonUnitGetY(ptTarget));
	return TRUE;
}

static void __fastcall SkillsNecOnRaiseSkeletonUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
#line 242
	D2ASSERT(hSkill);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 8193;
	tCreate.hSource = ptUnit;
	tCreate.nLevel = 1;
	tCreate.dwMissile = 115;
	tCreate.nX = (int)SkillsGetNodeScratchC(hSkill);
	tCreate.nY = (int)SkillsGetNodeScratchD(hSkill);
	MissileSpawnFromArgs(&tCreate);
	SkillsSetNodeScratchC(hSkill, 0);
	SkillsSetNodeScratchD(hSkill, 0);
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
	return !DungeonRoomIsTown(UnitGetPathRoom(ptTarget));
}

static BOOL __fastcall SkillsNecOnIronGolemStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	if (ptTarget->eType != UNIT_ITEM)
		return FALSE;
	return ITEMSTestTypeBitfieldSecondBit(ptTarget->dwClassId) != 0;
}
void __fastcall SkillsNecOnAmplifyDamageUse(UNIT *ptUnit, int nLevel)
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

	ptUnit->dwFlags0 |= 64;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nRadius = (int)SkillsGetTypeParamTwo(dwSkill) * (nLevel - 1) / 2;
	nRadius += (int)SkillsGetTypeParamOne(dwSkill);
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
	MissileSetSpawnClass(ptMissile, dwSpawnMissile);
	MissileSetSpawnRadius(ptMissile, nRadius);
}

void __fastcall SkillsNecOnWeakenUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 183, SKILL_WEAKEN);
}

void __fastcall SkillsNecOnDimVisionUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 182, SKILL_DIM_VISION);
}

static void __fastcall SkillsNecOnIronMaidenUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 184, SKILL_IRON_MAIDEN);
}

void __fastcall SkillsNecOnTerrorUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 185, SKILL_TERROR);
}

static BOOL __fastcall SkillsNecOnAttractStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, 86);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, ptTarget->eType);
	SkillsSetNodeScratchD(hSkill, ptTarget->dwId);
	SkillsSpawnMissileTowardAim(ptUnit, MISSILE_CURSECAST, (DWORD)nLevel);
	return TRUE;
}

void __fastcall SkillsNecOnLifeTapUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 187, SKILL_LIFE_TAP);
}

static BOOL __fastcall SkillsNecOnPoisonExplosionStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget || !SkillsUnitTestGuardB(ptTarget))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, D2CommonUnitGetX(ptTarget));
	SkillsSetNodeScratchD(hSkill, D2CommonUnitGetY(ptTarget));
	SkillsSetNodeScratchE(hSkill, ptTarget->dwClassId);
	return TRUE;
}

static void __fastcall SkillsNecOnPoisonExplosionUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
#line 502
	D2ASSERT(hSkill);
	SkillsNecSpawnPoisonExplosion(ptUnit, nLevel, (int)SkillsGetNodeScratchC(hSkill), (int)SkillsGetNodeScratchD(hSkill), SkillsGetNodeScratchE(hSkill));
}

void __fastcall SkillsNecSpawnPoisonExplosion(UNIT *ptUnit, int nLevel, int nX, int nY, DWORD dwClassId)
{
	CMISSILEARGS tCreate;
	UNIT *ptMissile;

	if (!MonsterTblsGetStats(dwClassId))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 8193;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 116;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	tCreate.nLevel = 2;
	tCreate.dwMissile = 152;
	MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	MissileSpawnRing(ptMissile, MISSILE_POISONEXPLOSIONCLOUD, 0);
	SoundInstCreateOrReuse(2458, ptMissile, 0, 0, 0);
}

void __fastcall SkillsNecOnConfuseUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 188, SKILL_CONFUSE);
}
void __fastcall SkillsNecOnDecrepifyUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 189, SKILL_DECREPIFY);
}

void __fastcall SkillsNecOnLowerResistUse(UNIT *ptUnit, int nLevel)
{
	SkillsNecSpawnCurseCenter(ptUnit, nLevel, 190, SKILL_LOWER_RESIST);
}

void __fastcall SkillsNecOnBoneSpiritUse(UNIT *ptUnit, int nLevel)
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
		MissileSetScratchFirst(ptMissile, 1);
		return;
	}
	MissileSetScratchFirst(ptMissile, 2);
	nDX = nX - (int)D2CommonUnitGetX(ptUnit);
	nDY = nY - (int)D2CommonUnitGetY(ptUnit);
	MissileSetScratchSecond(ptMissile, ((DWORD)(int)(short)nDY << 16) + (DWORD)(int)(short)nDX);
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
	if (MonsterUnitGetTypeLocalIndex(ptTarget) == 78)
		return FALSE;
	if (!SkillsUnitTestGuardF(ptTarget, 0))
		return FALSE;
	if (!MonsterTestNotUniqueNorSuper(ptTarget))
		return FALSE;
	switch (((MONSTATS *)MonsterTblsGetStats(ptTarget->dwClassId))->OverlayHeight)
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
		SoundInstCreateOrReuse(2476, ptMissile, 0, 0, 0);
	return TRUE;
}

void __fastcall SkillsNecOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_NECROMANCER_FIRST;
#line 818
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_NECROMANCER_SKILLS);
	if (!hSkill)
		return;
	if (sgatNecromancerSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatNecromancerSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	if (sgatNecromancerSkills[nSkillId].pfnDo)
		sgatNecromancerSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsNecOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	nSkillId -= SKILL_NECROMANCER_FIRST;
#line 846
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_NECROMANCER_SKILLS);
	if (sgatNecromancerSkills[nSkillId].pfnStart && !sgatNecromancerSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached(ptUnit, 0);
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
