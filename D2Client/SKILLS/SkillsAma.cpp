#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Skills\\SkillsAma.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"

#define NUM_AMAZON_SKILLS			30
#define SKILL_AMAZON_FIRST			6

static BOOL __fastcall SkillsAmaOnJabStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnJabUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnPoisonJavelinStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnPlagueJavelinStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnImpaleStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnMultipleShotStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnMultipleShotUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnStrafeStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnStrafeUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnGuidedArrowStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnGuidedArrowUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnChargedStrikeUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaOnFendStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnFendUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsAmaOnLightningStrikeUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsAmaTestWeaponUsable(UNIT *ptUnit, int nLevel);
void __fastcall SkillsAmaOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsAmaOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

static const SKILLCLASS sgatAmazonSkills[NUM_AMAZON_SKILLS] =
{
	{ 0, -1, NULL, 27, 0, NULL },
	{ 0, -1, SkillsAmaTestWeaponUsable, 12, 0, NULL },
	{ 1740, 47, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, SkillsAmaOnJabStart, 65535, 0, SkillsAmaOnJabUse },
	{ 0, -1, SkillsAmaTestWeaponUsable, 40, 0, NULL },
	{ 0, -1, SkillsAmaOnMultipleShotStart, 65535, 0, SkillsAmaOnMultipleShotUse },
	{ 1735, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, SkillsAmaOnPoisonJavelinStart, 38, 0, NULL },
	{ 0, -1, SkillsAmaTestWeaponUsable, 41, 0, NULL },
	{ 1745, 49, NULL, 65535, 0, NULL },
	{ 1735, -1, NULL, 65535, 0, NULL },
	{ 0, -1, SkillsAmaOnImpaleStart, 65535, 0, NULL },
	{ 0, -1, SkillsAmaTestWeaponUsable, 205, 0, NULL },
	{ 0, -1, SkillsAmaTestWeaponUsable, 28, 0, NULL },
	{ 0, -1, SkillsAmaOnGuidedArrowStart, 65535, 0, SkillsAmaOnGuidedArrowUse },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, SkillsAmaOnChargedStrikeUse },
	{ 0, -1, SkillsAmaOnPlagueJavelinStart, 43, 0, NULL },
	{ 1735, -1, SkillsAmaOnStrafeStart, 65535, 0, SkillsAmaOnStrafeUse },
	{ 0, -1, SkillsAmaTestWeaponUsable, 85, 0, NULL },
	{ 1774, -1, NULL, 65535, 0, NULL },
	{ 1735, -1, NULL, 65535, 0, NULL },
	{ 0, -1, SkillsAmaOnFendStart, 65535, 0, SkillsAmaOnFendUse },
	{ 0, -1, SkillsAmaTestWeaponUsable, 87, 0, NULL },
	{ 1774, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, SkillsAmaOnLightningStrikeUse },
	{ 0, -1, SkillsAmaTestWeaponUsable, 206, 0, NULL },
};

static BOOL __fastcall SkillsAmaOnJabStart(UNIT *ptUnit, int nLevel)
{
	DWORD ptSkill = UnitGetSkillThirdCached_ej(ptUnit);
	SkillsSetNodeScratchC_feq(ptSkill, 0);
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(1750, ptUnit, 1, 0, 0);
	return TRUE;
}

static void __fastcall SkillsAmaOnJabUse(UNIT *ptUnit, int nLevel)
{
	if (ptUnit->bAnimEvent != 3)
		return;
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(273, ptUnit, 0, 0, 0);
	if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwClassId == 211)
		SoundInstCreateOrReuse(279, ptUnit, 0, 0, 0);
}

static BOOL __fastcall SkillsAmaOnPoisonJavelinStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(1731, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsAmaOnPlagueJavelinStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(1731, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsAmaOnImpaleStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(1746, ptUnit, 3, 0, 0);
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, 6), ptUnit, 8, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsAmaOnMultipleShotStart(UNIT *ptUnit, int nLevel)
{
	DWORD dwArrows;

	dwArrows = COMPOSITIsRangedAttack_n4(ptUnit);
	if (!dwArrows)
		return dwArrows;
	return SkillsTestWeaponUsable(ptUnit) != 0;
}

static void __fastcall SkillsAmaOnMultipleShotUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nCount;
	DWORD dwMissile;

	ptUnit->dwFlags0 |= 64;
	nCount = SkillsCalcParamOneByLevel_001(SKILL_MULTIPLE_SHOT, nLevel);
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nDX = nX - (int)UnitGetX_ypi(ptUnit);
	nDY = nY - (int)UnitGetY_a1(ptUnit);
	SkillsCalcStepLonger(&nDX, &nDY);
	SkillsCalcStepTurnShort(&nDX, &nDY);
	nX -= nDX * nCount / 2;
	nY -= nDY * nCount / 2;
	dwMissile = UnitGetItemFlagsWord_1q9(ptUnit) != 1 ? 214 : 213;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 2080;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = dwMissile;
	tCreate.nActivate = (int)SkillsGetTypeParamThree_vn9(SKILL_MULTIPLE_SHOT);
	if (nCount <= 0)
		return;
	do
	{
		tCreate.nDY = nY;
		tCreate.nDX = nX;
		MissileSpawnFromArgs(&tCreate);
		nX += nDX;
		nY += nDY;
	}
	while (--nCount);
}

static BOOL __fastcall SkillsAmaTestMissileWeapon(UNIT *ptUnit)
{
	return COMPOSITIsRangedAttack_n4(ptUnit) && SkillsTestWeaponUsable(ptUnit);
}

static BOOL __fastcall SkillsAmaOnStrafeStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;
	DWORD dwId;
	int nCount;
	int nMax;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!SkillsAmaTestMissileWeapon(ptUnit))
		return FALSE;
	if (!hSkill)
		return FALSE;
	dwId = SkillsGetNodeType_6k(hSkill);
	if (!ptTarget)
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, (int)SkillsGetTypeParamFive_j47d(dwId), 0);
	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	nCount = SkillsCountUnitsInRange(ptUnit, (int)SkillsGetTypeParamFive_j47d(dwId));
	nMax = SkillsCalcParamThreeByLevel_h80r(dwId, nLevel);
	if (nCount >= nMax)
		nCount = nMax;
	if (!nCount)
		nCount = 1;
	SkillsSetNodeScratchC_feq(hSkill, nCount);
	if (ptTarget)
	{
		SkillsSetNodeScratchD_85(hSkill, ptTarget->eType);
		SkillsSetNodeScratchE_zgk(hSkill, ptTarget->dwId);
	}
	else
	{
		SkillsSetNodeScratchD_85(hSkill, 1);
		SkillsSetNodeScratchE_zgk(hSkill, 0xFFFFFFFF);
	}
	if (ptTarget)
		PathTurnToSquare_rsj(ptUnit->ptPath, UnitGetX_ypi(ptTarget), UnitGetY_a1(ptTarget), 0);
	return TRUE;
}

static void __fastcall SkillsAmaOnStrafeUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	DWORD dwId;
	int nX;
	int nY;
	int nLeft;
	DWORD hSkill;
	DWORD dwMissile;
	DWORD dwUnitX;
	UNIT *ptNext;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	if (!hSkill)
		return;
	dwId = SkillsGetNodeType_6k(hSkill);
	nLeft = (int)SkillsGetNodeScratchC_4(hSkill);
	if (!nLeft)
		return;
	ptTarget = UnitGetFromId(SkillsGetNodeScratchE_5iq(hSkill), SkillsGetNodeScratchD_rxu(hSkill));

	if (!ptTarget)
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, (int)SkillsGetTypeParamFive_j47d(dwId), 0);
	if (ptTarget)
		UnitSetTarget_xc(ptUnit, ptTarget);
	nX = 0;
	nY = 0;
	SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY);
	dwMissile = UnitGetItemFlagsWord_1q9(ptUnit) != 1 ? 214 : 213;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	dwUnitX = UnitGetX_ypi(ptUnit);
	tCreate.nX = (int)dwUnitX;
	tCreate.nY = (int)UnitGetY_a1(ptUnit);
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = nLevel;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	MissileSpawnFromArgs(&tCreate);
	nLeft--;
	SkillsSetNodeScratchC_feq(hSkill, nLeft);
	if (!nLeft)
		return;
	if (ptTarget)
		ptNext = SkillsFindNextUnitInRange(ptUnit, ptTarget->dwId, (int)SkillsGetTypeParamFive_j47d(dwId), 0);
	else
		ptNext = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, (int)SkillsGetTypeParamFive_j47d(dwId), 0);
	if (!ptNext)
		return;
	PathTurnToSquare_rsj(ptUnit->ptPath, UnitGetX_ypi(ptNext), UnitGetY_a1(ptNext), 0);

	SkillsSetNodeScratchD_85(hSkill, ptNext->eType);
	SkillsSetNodeScratchE_zgk(hSkill, ptNext->dwId);
	SkillsSetMissileSlowerByPercent(ptUnit, (int)SkillsGetTypeParamSix_skp3(dwId));
}

static BOOL __fastcall SkillsAmaOnGuidedArrowStart(UNIT *ptUnit, int nLevel)
{
	return SkillsTestWeaponUsable(ptUnit) != 0;
}

static void __fastcall SkillsAmaOnGuidedArrowUse(UNIT *ptUnit, int nLevel)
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
	tCreate.dwMissile = 86;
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

static void __fastcall SkillsAmaOnChargedStrikeUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nTargetY;
	int nCount;
	UNIT *ptTarget;
	int nTargetX;
	int nFromX;
	int nFromY;
	int i;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	nCount = SkillsCalcParamOneByLevel_001(SKILL_CHARGED_STRIKE, nLevel);
	nTargetX = (int)UnitGetX_ypi(ptTarget);
	nTargetY = (int)UnitGetY_a1(ptTarget);
	nFromX = nTargetX + nTargetX - (int)UnitGetX_ypi(ptUnit);
	nFromY = nTargetY + nTargetY - (int)UnitGetY_a1(ptUnit);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nDX = nFromX;
	tCreate.nX = nTargetX;
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	tCreate.nY = nTargetY;
	tCreate.nDY = nFromY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 215;
	tCreate.pfnModify = SkillsSorOnMissileMadeSetPath;
	i = 0;
	if (0 >= nCount)
		return;
	for (; i < nCount; i++)
	{
		tCreate.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreate);
	}
}

static BOOL __fastcall SkillsAmaOnFendStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;
	int nY;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!hSkill)
		return FALSE;
	SoundInstCreateOrReuse(1750, ptUnit, 3, 0, 0);
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, 4, 4);
		if (!ptTarget)
		{
			SkillsSetNodeScratchC_feq(hSkill, 0);
			return TRUE;
		}
	}

	PathTurnToSquare_rsj(ptUnit->ptPath, UnitGetX_ypi(ptTarget), ((int)UnitGetY_a1(ptTarget)), 0);
	SkillsSetNodeScratchC_feq(hSkill, SkillsCountUnitsInRange(ptUnit, 4));
	SkillsSetNodeScratchD_85(hSkill, ptTarget->eType);
	SkillsSetNodeScratchE_zgk(hSkill, ptTarget->dwId);
	return TRUE;
}

static void __fastcall SkillsAmaOnFendUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwType;
	UNIT *ptTarget;
	int nLeft;
	int nPercent;
	int nMode;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	dwType = SkillsGetNodeScratchD_rxu(hSkill);
	ptTarget = UnitGetFromId(SkillsGetNodeScratchE_5iq(hSkill), dwType);
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, SkillsGetNodeScratchE_5iq(hSkill), 4, 4);
		if (!ptTarget)
			return;
	}
	nLeft = (int)SkillsGetNodeScratchC_4(hSkill);
	if (nLeft <= 0)
		return;
	SkillsSetNodeScratchC_feq(hSkill, nLeft - 1);
	ptTarget = SkillsFindNextUnitInRange(ptUnit, ptTarget->dwId, 4, 4);
	if (!ptTarget)
		return;
	PathTurnToSquare_rsj(ptUnit->ptPath, UnitGetX_ypi(ptTarget), UnitGetY_a1(ptTarget), 0);
	SkillsSetNodeScratchD_85(hSkill, ptTarget->eType);
	SkillsSetNodeScratchE_zgk(hSkill, ptTarget->dwId);
	nPercent = (int)SkillsGetTypeParamTwo_cmog(SkillsGetNodeType_6k(hSkill));
	SkillsSetMissileSlowerByPercent(ptUnit, nPercent);
	nMode = UnitGetStateByte_m9(ptUnit);
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, nMode), ptUnit, 0, 0, 0);
}

static void __fastcall SkillsAmaOnLightningStrikeUse(UNIT *ptUnit, int nLevel)
{
	SKILLFINDTARGET tFind;
	CMISSILEARGS tCreate;
	DWORD dwValue;
	UNIT *ptTarget;
	UNIT *ptNext;
	UNIT *ptMissile;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	memset(&tFind, 0, sizeof(tFind));
	tFind.dwFlags = 3;
	tFind.hUnit = ptUnit;
	tFind.dwUnitId = ptTarget->dwId;
	tFind.nX = (int)UnitGetX_ypi(ptTarget);
	tFind.nY = (int)UnitGetY_a1(ptTarget);
	tFind.nRange = (int)SkillsGetTypeParamOne_9t8(SKILL_LIGHTNING_STRIKE);
	ptNext = SkillsFindNextTarget(&tFind);
	if (!ptNext)
		return;
	dwValue = SkillsCalcParamThreeByLevel_h80r(SKILL_LIGHTNING_STRIKE, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptTarget;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 232;
	tCreate.nDX = (int)UnitGetX_ypi(ptNext);
	tCreate.nDY = (int)UnitGetY_a1(ptNext);
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	MissileSetScratchFirst_4s(ptMissile, dwValue);
}

static BOOL __fastcall SkillsAmaTestWeaponUsable(UNIT *ptUnit, int nLevel)
{
	return SkillsTestWeaponUsable(ptUnit) != 0;
}

void __fastcall SkillsAmaOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	nSkillId -= SKILL_AMAZON_FIRST;
#line 657
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_AMAZON_SKILLS);
	if (!hSkill)
		return;
	if (sgatAmazonSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatAmazonSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
		if (sgatAmazonSkills[nSkillId].dwUseSound)
			SoundInstCreateOrReuse(sgatAmazonSkills[nSkillId].dwUseSound, ptUnit, 0, 0, 0);
	}
	if (sgatAmazonSkills[nSkillId].pfnDo)
		sgatAmazonSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected_tv(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsAmaOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{

	nSkillId -= SKILL_AMAZON_FIRST;
#line 687
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_AMAZON_SKILLS);
	if (sgatAmazonSkills[nSkillId].pfnStart && !sgatAmazonSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached_zz(ptUnit, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndChangeMode(ptUnit, 1);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
		return;
	}
	if (sgatAmazonSkills[nSkillId].dwStartSound)
		SoundInstCreateOrReuse(sgatAmazonSkills[nSkillId].dwStartSound, ptUnit, 0, 0, 0);
	if (sgatAmazonSkills[nSkillId].nOverlay != -1)
		GfxUnitAddOverlay(ptUnit, (DWORD)sgatAmazonSkills[nSkillId].nOverlay, 2, 0, 0, 0, 0, 0);
	if (sgatAmazonSkills[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgatAmazonSkills[nSkillId].dwMissile);
}
