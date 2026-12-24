#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Skills\\SkillsMon.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

#define NUM_MONSTER_SKILLS			61
#define SKILL_MONSTER_FIRST			156
#define NUM_MON_WIDEN				3

static BOOL __fastcall SkillsMonOnMaggotEggStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMaggotEggUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMagottUpStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMagottDownStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnAndrialSprayStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnSwarmMoveStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnFireHitUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMagottDownUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnAndrialSprayUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnSwarmMoveUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnFirewallUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnVampireMeteorUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnGargoyleTrapUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDesertTurretUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnArcaneTowerUse(UNIT *ptUnit, int nLevel);
UNIT * __fastcall SkillsMonUpdateSpiderLay(UNIT *ptUnit);
static void __fastcall SkillsMonOnFetishAuraUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnFetishInfernoUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonSpawnMissileSpeedSpread(UNIT *ptUnit, DWORD dwMissile, const int *pnSpread, int nLevel);
static BOOL __fastcall SkillsMonOnDiabLightStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDiabLightUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnZakarumHealStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnSubmergeStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnSubmergeUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnEmergeStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnResurrectStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnPrimeBoltUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnNovaUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnPrimePoisonballUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnPrimePoisonNovaUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnFingerMageSpiderUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnRegurgitatorEatUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDiabWallUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDiabWallMissileMade(UNIT *ptMissile, DWORD dwNumber);
static BOOL __fastcall SkillsMonOnDiabRunStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnDiabRunUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonSpawnMissileByLevel(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnNestStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnNestUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMonBlizzardUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMosquitoStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMosquitoUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMonFrozenArmorStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMonBoneSpiritUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnMonCurseCastUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMonCurseCastStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnHellMeteorStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsMonOnMonFrenzyStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsMonOnQueenDeathUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsMonOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsMonOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

static const SKILLCLASS sgatMonsterSkills[NUM_MONSTER_SKILLS] =
{
	{ 0, -1, NULL, 65535, 0, SkillsMonOnFireHitUse },
	{ 0, -1, NULL, 77, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1218, -1, SkillsMonOnMaggotEggStart, 65535, 0, SkillsMonOnMaggotEggUse },
	{ 0, -1, NULL, 22, 0, NULL },
	{ 1184, -1, SkillsMonOnMagottUpStart, 65535, 0, NULL },
	{ 1183, -1, SkillsMonOnMagottDownStart, 65535, 0, SkillsMonOnMagottDownUse },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, SkillsMonOnAndrialSprayStart, 65535, 0, SkillsMonOnAndrialSprayUse },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, SkillsMonOnSwarmMoveStart, 65535, 0, SkillsMonOnSwarmMoveUse },
	{ 0, -1, SkillsMonOnNestStart, 65535, 0, SkillsMonOnNestUse },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 129, 0, NULL },
	{ 0, -1, NULL, 65535, 0, SkillsMonOnFirewallUse },
	{ 0, 30, NULL, 65535, 0, SkillsMonOnVampireMeteorUse },
	{ 0, -1, NULL, 65535, 0, SkillsMonOnGargoyleTrapUse },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, SkillsMonOnSubmergeStart, 65535, 0, SkillsMonOnSubmergeUse },
	{ 1888, -1, NULL, 65535, 0, SkillsMonOnFetishAuraUse },
	{ 0, -1, NULL, 65535, 0, SkillsMonOnFetishInfernoUse },
	{ 0, 26, SkillsMonOnZakarumHealStart, 65535, 0, NULL },
	{ 0, -1, SkillsMonOnEmergeStart, 65535, 0, NULL },
	{ 0, 26, SkillsMonOnResurrectStart, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, SkillsMonSpawnMissileByLevel },
	{ 1864, 45, NULL, 65535, 0, NULL },
	{ 975, -1, NULL, 170, 0, NULL },
	{ 974, -1, NULL, 65535, 0, SkillsMonOnPrimeBoltUse },
	{ 409, -1, NULL, 67, 0, NULL },
	{ 409, -1, NULL, 65535, 0, SkillsMonOnFirewallUse },
	{ 407, -1, NULL, 271, 0, NULL },
	{ 407, -1, NULL, 65535, 0, SkillsMonOnNovaUse },
	{ 976, -1, NULL, 65535, 0, SkillsMonOnPrimePoisonballUse },
	{ 0, -1, NULL, 65535, 0, SkillsMonOnPrimePoisonNovaUse },
	{ 628, -1, SkillsMonOnDiabLightStart, 65535, 0, SkillsMonOnDiabLightUse },
	{ 624, -1, NULL, 65535, 0, NULL },
	{ 625, -1, NULL, 65535, 0, SkillsMonOnNovaUse },
	{ 710, -1, NULL, 65535, 0, SkillsMonOnFingerMageSpiderUse },
	{ 625, -1, NULL, 65535, 0, SkillsMonOnDiabWallUse },
	{ 630, -1, SkillsMonOnDiabRunStart, 65535, 0, SkillsMonOnDiabRunUse },
	{ 620, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 246, 0, NULL },
	{ 0, -1, NULL, 203, 0, NULL },
	{ 0, -1, NULL, 65535, 0, SkillsMonSpawnMissileByLevel },
	{ 0, -1, NULL, 65535, 0, SkillsMonOnDesertTurretUse },
	{ 933, -1, NULL, 65535, 0, SkillsMonOnArcaneTowerUse },
	{ 407, 32, NULL, 65535, 0, SkillsMonOnMonBlizzardUse },
	{ 0, -1, SkillsMonOnMosquitoStart, 65535, 0, SkillsMonOnMosquitoUse },
	{ 0, -1, NULL, 243, 0, NULL },
	{ 0, -1, NULL, 244, 0, NULL },
	{ 407, 33, SkillsMonOnMonFrozenArmorStart, 65535, 0, NULL },
	{ 1871, -1, NULL, 65535, 0, NULL },
	{ 409, -1, NULL, 65535, 0, SkillsMonOnMonBoneSpiritUse },
	{ 0, -1, SkillsMonOnMonCurseCastStart, 65535, 0, SkillsMonOnMonCurseCastUse },
	{ 0, -1, SkillsMonOnHellMeteorStart, 65535, 0, NULL },
	{ 1148, -1, NULL, 65535, 0, SkillsMonOnRegurgitatorEatUse },
	{ 0, -1, SkillsMonOnMonFrenzyStart, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, SkillsMonOnQueenDeathUse },
};

BYTE sgabMonTurnQuarters[64] =
{
	0, 0, 0, 0,
	0, 0, 0, 0,
	0, 1, 1, 1,
	1, 1, 1, 1,
	1, 1, 1, 1,
	1, 1, 1, 1,
	1, 2, 2, 2,
	2, 2, 2, 2,
	2, 2, 2, 2,
	2, 2, 2, 2,
	2, 3, 3, 3,
	3, 3, 3, 3,
	3, 3, 3, 3,
	3, 3, 3, 3,
	3, 0, 0, 0,
	0, 0, 0, 0,
};

BYTE sgabMonTurnDirs[4] =
{
	49, 31, 17, 0,
};

int sganMonWiden[NUM_MON_WIDEN] =
{
	0,
	1,
	2,
};

static BOOL __fastcall SkillsMonOnMaggotEggStart(UNIT *ptUnit, int nLevel)
{
	return TRUE;
}

static void __fastcall SkillsMonOnMaggotEggUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->nSeqRate = 0;
}

static BOOL __fastcall SkillsMonOnMagottUpStart(UNIT *ptUnit, int nLevel)
{
	int anPoint[2];
	struct PATH *ptPath;
	DWORD hRoom;
	BOOL fRet;
	DWORD dwSize;
	int nY;

	UnitInitModeAnim_lpr(ptUnit);
	ptUnit->dwFlags0 |= 14;
	if (DrlgGetActNum_8(0, DungeonRoomGetLevelId_r3(UnitGetPathRoom_018(ptUnit))) != 1)
	{
		MissileSpawnTowardsPosition(ptUnit, MISSILE_DIRT_PILE, (int)UnitGetX_ypi(ptUnit), (int)UnitGetY_a1(ptUnit), 1);
	}
	else
	{
		MissileSpawnTowardsPosition(ptUnit, MISSILE_SAND_PILE, (int)UnitGetX_ypi(ptUnit), (int)UnitGetY_a1(ptUnit), 1);
	}
	ptPath = ptUnit->ptPath;
	anPoint[0] = (int)UnitGetX_ypi(ptUnit);
	anPoint[1] = (int)UnitGetY_a1(ptUnit);

	hRoom = (DWORD)CollisnFindSpawnPointNear_l(UnitGetPathRoom_018(ptUnit), anPoint, UnitGetSizeX_eg7(ptUnit), 7177, 1);
#line 61
	D2WARN(hRoom);
	fRet = StepPlaceUnit_g4h(ptPath, ptUnit, hRoom, anPoint[0], anPoint[1]);
#line 64
	D2WARN(fRet);
	CollisnSetPattern_bff(UnitGetPathRoom_018(ptUnit), UnitGetX_ypi(ptUnit), UnitGetY_a1(ptUnit), 1, 4096);
	return TRUE;
}

static BOOL __fastcall SkillsMonOnMagottDownStart(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 &= 0xFFFFFFF1;
	CollisnClearPattern_8v1(UnitGetPathRoom_018(ptUnit), UnitGetX_ypi(ptUnit), UnitGetY_a1(ptUnit), 3, 4096);
	return TRUE;
}

static BOOL __fastcall SkillsMonOnAndrialSprayStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;
	DWORD hSkill;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		hSkill = UnitGetSkillThirdCached_ej(ptUnit);
		SkillsSetNodeScratchC_feq(hSkill, UnitGetX_ypi(ptTarget));
		SkillsSetNodeScratchD_85(hSkill, UnitGetY_a1(ptTarget));
	}
	return TRUE;
}

static BOOL __fastcall SkillsMonOnSwarmMoveStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	struct PATH *ptPath;

	if (!UnitFindPathTarget(ptUnit))
		return FALSE;
	ptPath = ptUnit->ptPath;
	PathSetDistMax_0q(ptPath, 5);
	PathSetType_cnt(ptPath, 2);
	PathCompute_34d(ptPath, ptUnit);
	if (!PathGetStepCount_4q(ptPath))
	{
		PathSetType_cnt(ptPath, 1);
		PathCompute_34d(ptPath, ptUnit);
		if (!PathGetStepCount_4q(ptPath))
			return FALSE;
	}
	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	SkillsSetNodeFlags_w1(hSkill, 1);
	return TRUE;
}
static void __fastcall SkillsMonOnFireHitUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;
	DWORD dwClass;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	dwClass = ptUnit->dwClassId;
	if (dwClass == 30 || dwClass == 32)
	{
		GfxUnitAddOverlay(ptTarget, 36, 2, 0, 0, 0, 0, 0);
		return;
	}
	GfxUnitAddOverlay(ptTarget, 35, 2, 0, 0, 0, 0, 0);
}
static void __fastcall SkillsMonOnMagottDownUse(UNIT *ptUnit, int nLevel)
{
	int nFrame;
	int nCount;

	UnitGetAnimFrameAndCount_34k(ptUnit, &nFrame, &nCount);
	if (nFrame <= 0)
		ptUnit->nSeqRate = 0;
	ptUnit->bAnimEvent = 0;
}

#define SKILLSMON_DIRS \
	{ 29, 28, 27, 26, 25, 24, 31, 30 }
#define SKILLSMON_STEPS \
	{ { 27, 14, 15, 3, 99, 7, 21, 22, 31 }, \
	  { 26, 12, 13, 2, 99, 6, 19, 20, 30 }, \
	  { 25, 10, 11, 1, 99, 5, 17, 18, 29 }, \
	  { 24, 8, 9, 0, 99, 4, 15, 16, 28 }, \
	  { 31, 22, 23, 7, 99, 3, 13, 14, 27 }, \
	  { 30, 20, 7, 6, 99, 2, 1, 12, 26 }, \
	  { 29, 18, 19, 5, 99, 1, 9, 10, 25 }, \
	  { 28, 16, 17, 4, 99, 0, 23, 8, 24 } }

static void __fastcall SkillsMonOnAndrialSprayUse(UNIT *ptUnit, int nLevel)
{
	int nFrame;
	int nCount;
	DWORD hSkill;
	DWORD dwSkillX;
	DWORD dwSkillY;
	BYTE bDir;
	BYTE bStep;
	int nX;
	int nY;
	int nDX;
	int nDY;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	dwSkillX = SkillsGetNodeScratchC_4(hSkill);
	dwSkillY = SkillsGetNodeScratchD_rxu(hSkill);
	BYTE aabSteps[8][9] = SKILLSMON_STEPS;
	bDir = (BYTE)UnitSetPositionExtra_02(ptUnit, dwSkillX, dwSkillY);
	bDir = MonsterRegionLookupTableB_fkx1(bDir);
	BYTE abDirs[8] = SKILLSMON_DIRS;
	nX = (int)UnitGetX_ypi(ptUnit);
	nY = (int)UnitGetY_a1(ptUnit);
	MonsterRegionGetOffsetPair_76(abDirs[bDir], &nDX, &nDY);
	nX += nDX;
	nY += nDY;
	UnitGetAnimFrameAndCount_34k(ptUnit, &nFrame, &nCount);
	bStep = (&aabSteps[bDir][0])[nFrame - 4];
	if (bStep != 99)
	{
		MonsterRegionGetOffsetPair_76(bStep, &nDX, &nDY);
		nX += nDX;
		nY += nDY;
	}
	MissileSpawnTowardsPosition(ptUnit, MISSILE_ANDRIAL, nX, nY, 1);
}

static void __fastcall SkillsMonOnSwarmMoveUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	if (SkillsGetNodeFlags_65h(hSkill) & 2)
	{
		SkillsSetNodeFlags_w1(hSkill, 0);
		UnitSetAnimSequencePos_nkh(ptUnit, 19);
		return;
	}
	UnitSetAnimSequencePos_nkh(ptUnit, 11);
}

static void __fastcall SkillsMonOnFirewallUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nDX;
	int nDY;
	DWORD hRoom;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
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
	tCreate.dwMissile = 130;
	nDX = (int)UnitGetX_ypi(ptUnit) - nX;
	nDY = (int)UnitGetY_a1(ptUnit) - nY;
	tCreate.nDX = nX - nDY;
	tCreate.nDY = nDX + nY;
	MissileSpawnFromArgs(&tCreate);
	tCreate.nDX = nX + nDY;
	tCreate.nDY = nY - nDX;
	MissileSpawnFromArgs(&tCreate);
	tCreate.dwFlags = 1;
	tCreate.dwMissile = ptUnit->dwClassId != 45 ? 131 : 331;
	tCreate.nDX = 0;
	tCreate.nDY = 0;
	MissileSpawnFromArgs(&tCreate);
}
static void __fastcall SkillsMonOnVampireMeteorUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptMissile;

	ptMissile = SkillsSpawnMissileAtAim(ptUnit, MISSILE_VAMPIREMETEORCENTER, (DWORD)nLevel);
	if (!ptMissile)
		return;
	if (ptMissile->field_84)
		DLightMapSetRadiusNow((LIGHT *)ptMissile->field_84, 4);
	SoundInstCreateOrReuse(1860, ptMissile, 0, 0, 0);
}

static __inline int SkillsMonAbs(int n)
{
	return n < 0 ? -n : n;
}

static void __fastcall SkillsMonOnGargoyleTrapUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	int nTargetX;
	int nTargetY;
	int nUnitX;
	int nUnitY;
	int nX;
	int nY;
	BYTE bDir;
	int nLeft;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	nTargetX = (int)UnitGetX_ypi(ptTarget);
	nTargetY = (int)UnitGetY_a1(ptTarget);
	nUnitX = (int)UnitGetX_ypi(ptUnit);
	nUnitY = (int)UnitGetY_a1(ptUnit);
	nX = nTargetX;
	nY = nTargetY;
	nLeft = 4;
	if (SkillsMonAbs(nTargetX - nUnitX) < SkillsMonAbs(nTargetY - nUnitY))
	{
		nX = nUnitX;
		do
		{
			if (nX > nTargetX)
				nX--;
			else if (nX < nTargetX)
				nX++;
		}
		while (--nLeft > 0);
	}
	else
	{
		nY = nUnitY;
		do
		{
			if (nY > nTargetY)
				nY--;
			else if (nY < nTargetY)
				nY++;
		}
		while (--nLeft > 0);
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 3;
	tCreate.hSource = ptUnit;
	tCreate.nDX = nX - nUnitX;
	tCreate.nDY = nY - nUnitY;
	tCreate.nX = nUnitX + tCreate.nDX / 6 - 1;
	tCreate.nY = nUnitY + tCreate.nDY / 6 - 1;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 24;
	bDir = (BYTE)UnitSetPositionExtra_02(ptUnit, nX, nY);
	PathSetFacingImmediate_xt(ptUnit->ptPath, sgabMonTurnDirs[sgabMonTurnQuarters[bDir]]);
	MissileSpawnFromArgs(&tCreate);
}

static void __fastcall SkillsMonOnDesertTurretUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;
	int nEighth;
	int i;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nUnitX = (int)UnitGetX_ypi(ptUnit);
	nUnitY = (int)UnitGetY_a1(ptUnit);
	nDX = nX - nUnitX;
	nDY = nY - nUnitY;
	if (nDX < 0 && nDY < 0)
		nDX = 0;
	else if (nDX == 0 && nDY < 0)
		nDX = -nDY;
	else if (nDX > 0 && nDY < 0)
		nDY = 0;
	else if (nDX > 0 && nDY == 0)
		nDY = nDX;
	else if (nDX > 0 && nDY > 0)
		nDX = 0;
	else if (nDX == 0 && nDY > 0)
		nDX = -nDY;
	else if (nDX < 0 && nDY > 0)
		nDY = 0;
	else if (nDX < 0 && nDY == 0)
		nDY = nDX;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 3;
	for (i = 0; i < NUM_MON_WIDEN; i++)
	{
		if (nDY)
			nDX += sganMonWiden[i];
		else
		{
			nDY = sganMonWiden[i];
			nDX += nDY;
		}
		nEighth = nDX / 8;
		tCreate.hSource = ptUnit;
		tCreate.nDX = nDX;
		tCreate.nDY = nDY;
		tCreate.dwMissile = 283;
		tCreate.nX = nEighth + nUnitX;
		tCreate.nY = nEighth + nUnitY;
		tCreate.nLevel = nLevel;
		MissileSpawnFromArgs(&tCreate);
	}
}

static void __fastcall SkillsMonOnArcaneTowerUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	UNIT *ptMissile;
	int nTargetX;
	int nTargetY;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	ptUnit->dwFlags0 |= 64;
	nTargetX = (int)UnitGetX_ypi(ptTarget);
	nTargetY = (int)UnitGetY_a1(ptTarget);
	nUnitX = (int)UnitGetX_ypi(ptUnit);
	nUnitY = (int)UnitGetY_a1(ptUnit);
	nDX = nTargetX - nUnitX;
	nDY = nTargetY - nUnitY;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nDX = nDX;
	tCreate.nDY = nDY;
	tCreate.nLevel = nLevel;
	tCreate.dwFlags = 3;
	tCreate.hSource = ptUnit;
	tCreate.nX = nUnitX - nDX / 8;
	tCreate.nY = nUnitY - nDY / 8;
	tCreate.dwMissile = 90;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	ParticleSetResumed(ptMissile);
	ParticleSetEndFromBelow(ptMissile, 0);
	ParticleSetSpeed(ptMissile, 0, 0, (DWORD)-6, 1);
	ParticleSetEnd(ptMissile, 0, 0, 0);
	ParticleSetPlace(ptMissile, 0, 0, 120);
}

UNIT * __fastcall SkillsMonUpdateSpiderLay(UNIT *ptUnit)
{
	CMISSILEARGS tCreate;
	struct PATH *ptPath;
	UNIT *ptMissile;
	DWORD hRoom;
	int nLevel;
	int nX;
	int nY;
	int nDX;
	int nDY;
	BYTE bStep;

	ptMissile = NULL;
	ptPath = ptUnit->ptPath;
	if (ptPath && StepTestSquareCrossed_wau(ptPath))
	{
		nLevel = (int)SkillsCalcNodeLevel_yz8(ptUnit, SkillsFindByKey_ij(ptUnit, 173), 1);
		hRoom = UnitGetPathRoom_018(ptUnit);
		nX = (int)UnitGetX_ypi(ptUnit);
		nY = (int)UnitGetY_a1(ptUnit);
		BYTE abSteps[8] = { 10, 8, 22, 20, 18, 16, 14, 12 };
		bStep = abSteps[MonsterRegionLookupTableB_fkx1(PathGetTargetFacing_diRaw((DWORD)ptPath))];
		MonsterRegionGetOffsetPair_76(bStep, &nDX, &nDY);
		nX += nDX;
		nY += nDY;
		if (!DungeonRoomIsTown_5b(DungeonFindRoomGame_pr(hRoom, nX, nY)))
		{
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.nDX = nX + nDX * 2;
			tCreate.dwFlags = 37;
			tCreate.hSource = ptUnit;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nDY = nY + nDY * 2;
			tCreate.nVelocity = 3;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = 143;
			ptMissile = MissileSpawnFromArgs(&tCreate);
			SoundInstCreateOrReuse(1354, ptUnit, 0, 0, 0);
		}
	}
	return ptMissile;
}

static void __fastcall SkillsMonOnFetishAuraUse(UNIT *ptUnit, int nLevel)
{
	int nY;
	int nX;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	MissileSpawnOnDisc(ptUnit, nX, nY, (nLevel >> 1) + 3, MISSILE_CURSEEFFECTRED, 3);
}

static void __fastcall SkillsMonOnFetishInfernoUse(UNIT *ptUnit, int nLevel)
{
	int anSpread[5] = { -2, -1, 0, 1, 2 };
	DWORD dwMissile;
	int i;

	for (i = 2; i; i--)
	{
		dwMissile = 144;
		if (SeedRand_0fv(&ptUnit->tSeed, 2))
			dwMissile = 145;
		SkillsMonSpawnMissileSpeedSpread(ptUnit, dwMissile, anSpread, nLevel);
	}
}

static void __fastcall SkillsMonSpawnMissileSpeedSpread(UNIT *ptUnit, DWORD dwMissile, const int *pnSpread, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD *pdwSeed;
	MISSILESTXT *ptRow;
	UNIT *ptTarget;
	UNIT *ptMissile;
	UNIT *ptOwner;
	int nSpeed;

	memset(&tCreate, 0, sizeof(tCreate));
	pdwSeed = &ptUnit->tSeed;
	tCreate.dwFlags = 37;
	tCreate.hSource = ptUnit;
	if (SeedRand_0fv(pdwSeed, 4))
		tCreate.dwFlags |= 16384;
	tCreate.dwMissile = dwMissile;
	tCreate.nX = (int)UnitGetX_ypi(ptUnit);
	tCreate.nY = (int)UnitGetY_a1(ptUnit);
	tCreate.nLevel = nLevel;
	ptRow = (MISSILESTXT *)MissileTblsGetMissile_ga(dwMissile);
	tCreate.nVelocity = pnSpread[SeedRand_0fv(pdwSeed, 5)] + ptRow->Vel;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{

		PathTurnToSquare_rsj(ptUnit->ptPath, UnitGetX_ypi(ptTarget), ((int)UnitGetY_a1(ptTarget)), 0);
		tCreate.nDX = (int)UnitGetX_ypi(ptTarget);
		tCreate.nDY = (int)UnitGetY_a1(ptTarget);
	}
	else
	{
		tCreate.nDX = (int)PathGetTargetX_lcRaw((DWORD)ptUnit->ptPath);
		tCreate.nDY = (int)PathGetTargetY_ojRaw((DWORD)ptUnit->ptPath);
	}
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	ptOwner = UnitFindReferenced(ptMissile);
	ptRow = (MISSILESTXT *)MissileTblsGetMissile_ga(ptMissile->dwClassId);
	nSpeed = ptRow->Param2 + nLevel - 1;
	if (ptOwner->dwClassId == 359)
		nSpeed += 3;
	PathSetDistMax_0q(ptMissile->ptPath, nSpeed);
	UnitSetMissileAnimRate_6i(ptMissile, ((int)ptRow->AnimLen << 8) / nSpeed);
	MissileSetRange_5bx(ptMissile, nSpeed);
	MissileSetRangeLeft_3i(ptMissile, nSpeed);
}

static BOOL __fastcall SkillsMonOnDiabLightStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	SkillsSetNodeScratchC_feq(hSkill, 0);
	return TRUE;
}

static void __fastcall SkillsMonOnDiabLightUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	int nCount;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	nCount = (int)SkillsGetNodeScratchC_4(hSkill) + 1;
	if (nCount < 0)
	{
		SkillsSetNodeScratchC_feq(hSkill, nCount);
		return;
	}
	SkillsSetNodeScratchC_feq(hSkill, 0);
	{
		int anSpread[5] = { -1, -3, -2, -1, 0 };
		SkillsMonSpawnMissileSpeedSpread(ptUnit, MISSILE_DIABLIGHT, anSpread, nLevel);
	}
}

static BOOL __fastcall SkillsMonOnZakarumHealStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	UnitAddOverlay(ptTarget, 27, 0);
	return TRUE;
}

static BOOL __fastcall SkillsMonOnSubmergeStart(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 &= 0xFFFFFFF1;
	return TRUE;
}

static void __fastcall SkillsMonOnSubmergeUse(UNIT *ptUnit, int nLevel)
{
	int nFrame;
	int nCount;

	UnitGetAnimFrameAndCount_34k(ptUnit, &nFrame, &nCount);
	if (nFrame <= 0)
		ptUnit->nSeqRate = 0;
	ptUnit->bAnimEvent = 0;
}

static BOOL __fastcall SkillsMonOnEmergeStart(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 14;
	return TRUE;
}

static BOOL __fastcall SkillsMonOnResurrectStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	if (ptUnit->eType == UNIT_PLAYER)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	MonsterCreateLight(ptTarget);
	return TRUE;
}

static void __fastcall SkillsMonOnPrimeBoltUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreateMissile;
	int nCount;
	int i;

	nCount = nLevel + 2;
	ptUnit->dwFlags0 |= 64;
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
#line 917
	D2ASSERT(tCreateMissile.nDX && tCreateMissile.nDY);
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreateMissile);
	}
}
static void __fastcall SkillsMonOnNovaUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwMissile;

	dwMissile = ptUnit->dwClassId != 243 ? 119 : 176;
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, dwMissile, 65535, (DWORD)nLevel, MissileTblsGetVel_fq(dwMissile));
}

static void __fastcall SkillsMonOnPrimePoisonballUse(UNIT *ptUnit, int nLevel)
{
	struct PATH *ptPath;
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileTowardAim(ptUnit, MISSILE_POISONBALL, (DWORD)nLevel);
	ptPath = ptUnit->ptPath;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
	{
		nX = (int)PathGetTargetX_lcRaw((DWORD)ptPath);
		nY = (int)PathGetTargetY_ojRaw((DWORD)ptPath);
	}
	else
	{
		nX = (int)UnitGetX_ypi(ptTarget);
		nY = (int)UnitGetY_a1(ptTarget);
	}
	nDY = 5;
	nDX = 5;
	PathSetTarget_ec(ptPath, 0);
	for (i = 3; i; i--)
	{
		if (SeedRand_0fv(&ptUnit->tSeed, 2))
			nDX = -nDX;
		if (SeedRand_0fv(&ptUnit->tSeed, 2))
			nDY = -nDY;
		PathSetTargetCoord_gx(ptPath, nX + nDX, nY + nDY);
		SkillsSpawnMissileTowardAim(ptUnit, MISSILE_POISONBALL, (DWORD)nLevel);
	}
	PathSetTarget_ec(ptPath, ptTarget);
}

#define SKILLSMON_RING_X \
	{ 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 }
#define SKILLSMON_RING_Y \
	{ 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 }

static void __fastcall SkillsMonOnPrimePoisonNovaUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptRow;
	int i;

	ptUnit->dwFlags0 |= 64;
	ptRow = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_PRIMEPOISONCLOUD);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 31;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = 220;
	tCreate.nX = (int)UnitGetX_ypi(ptUnit);
	tCreate.nY = (int)UnitGetY_a1(ptUnit);
	tCreate.nVelocity = ptRow->Param1 << 6;
	tCreate.nLevel = nLevel;
	tCreate.nSubLoops = nLevel - 1;
	{
	int anRingX[16] = SKILLSMON_RING_X;
	int anRingY[16] = SKILLSMON_RING_Y;
	for (i = 0; i < 16; i += 2)
	{
		tCreate.nDX = anRingX[i];
		tCreate.nDY = anRingY[i];
		MissileSpawnFromArgs(&tCreate);
	}
	tCreate.nVelocity = ptRow->Param2 << 6;
	for (i = 0; i < 15; i += 2)
	{
		tCreate.nDX = anRingX[i + 1];
		tCreate.nDY = anRingY[i + 1];
		MissileSpawnFromArgs(&tCreate);
	}
	}
}

static void __fastcall SkillsMonOnFingerMageSpiderUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	int nY;
	int nX;

	ptUnit->dwFlags0 |= 64;
	MissileTblsGetMissile_ga(MISSILE_FINGERMAGESPIDER);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 3;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = 177;
	tCreate.nX = (int)UnitGetX_ypi(ptUnit);
	tCreate.nY = (int)UnitGetY_a1(ptUnit);
	tCreate.nLevel = nLevel;
	tCreate.nSubLoops = nLevel - 1;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		PathTurnToSquare_rsj(ptUnit->ptPath, UnitGetX_ypi(ptTarget), UnitGetY_a1(ptTarget), 0);
		nX = (int)UnitGetX_ypi(ptTarget);
		tCreate.nDX = nX - (int)UnitGetX_ypi(ptUnit);
		nY = (int)UnitGetY_a1(ptTarget);
		tCreate.nDY = nY - (int)UnitGetY_a1(ptUnit);
		MissileSpawnFromArgs(&tCreate);
		return;
	}
	nX = (int)UnitGetX_ypi(ptUnit);
	tCreate.nDX = (int)PathGetTargetX_lcRaw((DWORD)ptUnit->ptPath) - nX;
	nY = (int)UnitGetY_a1(ptUnit);
	tCreate.nDY = (int)PathGetTargetY_ojRaw((DWORD)ptUnit->ptPath) - nY;
	MissileSpawnFromArgs(&tCreate);
}

static void __fastcall SkillsMonOnRegurgitatorEatUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	DWORD hSkill;
	DWORD *pdwSeed;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	memset(&tCreate, 0, sizeof(tCreate));
	pdwSeed = &ptUnit->tSeed;
	tCreate.dwFlags = 8225;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;

	tCreate.nDX = (int)UnitGetX_ypi(ptUnit) + ((int)SeedRand_0fv(pdwSeed, 5)) - 3;

	tCreate.nDY = ((int)SeedRand_0fv(pdwSeed, 5)) + (int)UnitGetY_a1(ptUnit) - 3;
	tCreate.nX = (int)UnitGetX_ypi(ptUnit);
	tCreate.nY = (int)UnitGetY_a1(ptUnit);
	tCreate.nLevel = nLevel;
	SkillsSetNodeScratchC_feq(hSkill, tCreate.nX);
	SkillsSetNodeScratchD_85(hSkill, tCreate.nY);
	tCreate.dwMissile = 115;
	SkillsSpawnMissileSpread(ptUnit, &tCreate, 2, 1);
	tCreate.dwMissile = 20;
	SkillsSpawnMissileSpread(ptUnit, &tCreate, 4, 5);
}

static void __fastcall SkillsMonOnDiabWallUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int i;

	ptUnit->dwFlags0 |= 64;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = ptUnit;
	tCreate.nX = (int)UnitGetX_ypi(ptUnit);
	tCreate.nY = (int)UnitGetY_a1(ptUnit);
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 179;
	tCreate.pfnModify = SkillsMonOnDiabWallMissileMade;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&tCreate.nDX, (DWORD *)&tCreate.nDY))
		return;
	for (i = 0; i < nLevel; i++)
	{
		tCreate.dwModifyArg = (DWORD)i;
		MissileSpawnFromArgs(&tCreate);
	}
}

static void __fastcall SkillsMonOnDiabWallMissileMade(UNIT *ptMissile, DWORD dwNumber)
{
	struct PATH *ptPath;
	DWORD *pdwSeed;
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
	pdwSeed = &ptMissile->tSeed;
	SeedSet_zey(pdwSeed, PathGetTargetX_lcRaw((DWORD)ptPath) + dwNumber);
	if (SeedRand_0fv(pdwSeed, 100) < 20)
		return;
	PathSetType_cnt(ptPath, 10);
	PathSetDistMax_0q(ptPath, nRange);
	PathCompute_34d(ptPath, ptMissile);
}

static BOOL __fastcall SkillsMonOnDiabRunStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	SkillsSetNodeFlags_w1(hSkill, 0);
	return TRUE;
}

static void __fastcall SkillsMonOnDiabRunUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	struct PATH *ptPath;
	DWORD dwTarget;
	int nFrame;
	int nCount;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	UnitGetAnimFrameAndCount_34k(ptUnit, &nFrame, &nCount);
	if (nFrame > 13)
		return;
	ptPath = ptUnit->ptPath;
	dwTarget = PathGetTarget_kx6(ptPath);
	if ((dwTarget && (int)UnitCalcEdgeDistance_hwn(dwTarget, ptUnit) <= 1) || (SkillsGetNodeFlags_65h(hSkill) & 2))
	{
		SkillsSetNodeFlags_w1(hSkill, 0);
		ptUnit->nAnimLength = 2048;
		UnitSetAnimSequencePos_nkh(ptUnit, 14);
		return;
	}
	if (nFrame == 5)
	{
		PathSetVelocity_t8(ptPath, StatsUnitGetValue_8t(ptUnit, 67) * 5120 / 100);
		ptPath = ptUnit->ptPath;
		PathSetType_cnt(ptPath, 1);
		PathCompute_34d(ptPath, ptUnit);
		SkillsSetNodeFlags_w1(hSkill, 1);
	}
	else if (nFrame == 13)
	{
		ptUnit->nAnimLength = 4096;
		UnitSetAnimSequencePos_nkh(ptUnit, 6);
	}
}

static void __fastcall SkillsMonSpawnMissileByLevel(UNIT *ptUnit, int nLevel)
{
	DWORD dwStat;
	DWORD dwClass;
	int nMissile;

	nMissile = nLevel;
	ptUnit->dwFlags0 |= 64;
	dwStat = StatsUnitGetValue_8t(ptUnit, 12);
	dwClass = MonsterUnitGetTypeLocalIndex_82(ptUnit);
	if (dwClass == 242)
	{
		if (nMissile == 20)
			nMissile = 276;
	}
	else if (dwClass == 131)
	{
		if (nMissile == 21)
			nMissile = 277;
	}
	else if ((dwClass == 311 || dwClass == 312) && nMissile >= 67 && nMissile <= 70)
		nMissile += 256;
	SkillsSpawnMissileTowardAim(ptUnit, (DWORD)nMissile, dwStat);
}

static BOOL __fastcall SkillsMonOnNestStart(UNIT *ptUnit, int nLevel)
{
	int nClass;
	int nX;
	int nY;
	int nMode;
	DWORD hSkill;
	DWORD hRoom;

	MonsterGetSpecialPosition_66h(ptUnit, &nClass, &nX, &nY, &nMode, 0);
	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	SkillsSetNodeScratchD_85(hSkill, nX);
	SkillsSetNodeScratchE_zgk(hSkill, nY);
	hRoom = (DWORD)DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptUnit), nX, nY);
	CollisnSetPattern_bff(hRoom, nX, nY, 1, 256);
	return TRUE;
}

static void __fastcall SkillsMonOnNestUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwX;
	DWORD dwY;
	DWORD hRoom;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	dwX = SkillsGetNodeScratchD_rxu(hSkill);
	dwY = SkillsGetNodeScratchE_5iq(hSkill);
	if (!dwX && !dwY)
		return;
	SkillsSetNodeScratchD_85(hSkill, 0);
	SkillsSetNodeScratchE_zgk(hSkill, 0);
	if (!DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptUnit), dwX, dwY))
		return;
	hRoom = (DWORD)DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptUnit), dwX, dwY);
	CollisnClearPattern_8v1(hRoom, dwX, dwY, 1, 256);
}

static void __fastcall SkillsMonOnMonBlizzardUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileAtAim(ptUnit, MISSILE_MONBLIZCENTER, (DWORD)nLevel);
}

static BOOL __fastcall SkillsMonOnMosquitoStart(UNIT *ptUnit, int nLevel)
{
	D2SEED tSeed;
	UNIT *ptTarget;
	MONSTATS *ptStats;
	DWORD hSkill;
	int nRange;
	int nDraw;
	int nCount;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return FALSE;
	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	ptStats = (MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId);
	SeedInit_99f(&tSeed);
	SeedSet_zey(&tSeed, 1397049683);
	tSeed.dwHigh = ptTarget->dwId;
	nRange = (int)ptStats->AIParam[1] - (int)ptStats->AIParam[0];
	if (nRange)
		nDraw = (int)SeedRand_0fv(&tSeed, nRange);
	else
		nDraw = 0;
	nCount = (int)ptStats->AIParam[0] + nDraw;
	if (nCount < 1)
		nCount = 1;
	SkillsSetNodeScratchC_feq(hSkill, nCount);
	SkillsSetNodeScratchD_85(hSkill, ptTarget->dwId);
	SkillsSetNodeScratchE_zgk(hSkill, ptTarget->eType);
	return TRUE;
}

static void __fastcall SkillsMonOnMosquitoUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwCount;
	DWORD dwType;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	dwCount = SkillsGetNodeScratchC_4(hSkill);

	ptTarget = UnitGetFromId(SkillsGetNodeScratchD_rxu(hSkill), SkillsGetNodeScratchE_5iq(hSkill));
	if (!ptTarget)
		dwCount = 1;
	if (!UnitTestPositionClear_la(ptUnit, ptTarget, 0))
		return;
	if (!--dwCount)
		return;
	UnitSetAnimSequencePos_nkh(ptUnit, 12);
	ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
	SkillsSetNodeScratchC_feq(hSkill, dwCount);
}

static BOOL __fastcall SkillsMonOnMonFrozenArmorStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(1846, ptUnit, 8, 0, 0);
	return TRUE;
}

static void __fastcall SkillsMonOnMonBoneSpiritUse(UNIT *ptUnit, int nLevel)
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
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 329;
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

static void __fastcall SkillsMonOnMonCurseCastUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	int nValue;
	UNIT *ptMissile;

	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	nValue = (int)SkillsGetTypeParamTwo_cmog(SKILL_MONCURSECAST) * (nLevel - 1) / 2;
	nValue += (int)SkillsGetTypeParamOne_9t8(SKILL_MONCURSECAST);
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
	MissileSetSpawnClass_svt(ptMissile, 142);
	MissileSetSpawnRadius_6s(ptMissile, nValue);
}
static BOOL __fastcall SkillsMonOnMonCurseCastStart(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileTowardAim(ptUnit, MISSILE_CURSECAST, (DWORD)nLevel);
	return TRUE;
}

static BOOL __fastcall SkillsMonOnHellMeteorStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptFirst;
	UNIT *ptSecond;
	UNIT *ptThird;
	UNIT *ptFourth;
	UNIT *ptFifth;
	UNIT *ptSixth;
	int nY;

	ptFirst = SkillsSpawnMissileAtAim(ptUnit, MISSILE_HELLMETEORDOWN, (DWORD)nLevel);
	ptSecond = SkillsSpawnMissileAtAim(ptUnit, MISSILE_HELLMETEORBALL, (DWORD)nLevel);
	ptThird = MissileSpawnAtPosition(ptUnit, MISSILE_HELLMETEORUP, (int)UnitGetX_ypi(ptUnit), (int)UnitGetY_a1(ptUnit), (DWORD)nLevel);
	ptFourth = MissileSpawnAtPosition(ptUnit, MISSILE_HELLMETEORBALL, (int)UnitGetX_ypi(ptUnit), (int)UnitGetY_a1(ptUnit), (DWORD)nLevel);
	ptFifth = MissileSpawnAtPosition(ptUnit, MISSILE_HELLMETEORLAUNCH2, (int)UnitGetX_ypi(ptUnit), (int)UnitGetY_a1(ptUnit), (DWORD)nLevel);
	ptSixth = MissileSpawnAtPosition(ptUnit, MISSILE_HELLMETEORLAUNCH1, (int)UnitGetX_ypi(ptUnit), (int)UnitGetY_a1(ptUnit), (DWORD)nLevel);
	if (ptThird)
		ParticleSetSpeed(ptThird, 0, 0, 15, 1);
	if (ptFourth)
		ParticleSetSpeed(ptFourth, 0, 0, 15, 1);
	if (ptFirst)
	{
		ParticleSetPlace(ptFirst, 0, 0, 5625);
		ParticleSetSpeed(ptFirst, 0, 0, (DWORD)-25, 1);
	}
	if (ptSecond)
	{
		ParticleSetPlace(ptSecond, 0, 0, 5625);
		ParticleSetSpeed(ptSecond, 0, 0, (DWORD)-25, 1);
	}
	if (ptFifth)
	{
		UnitSetMissileAnimRate_6i(ptSixth, 128);
		UnitSetMissileAnimRate_6i(ptFifth, 128);
	}
	return TRUE;
}
static BOOL __fastcall SkillsMonOnMonFrenzyStart(UNIT *ptUnit, int nLevel)
{
	return TRUE;
}

static void __fastcall SkillsMonOnQueenDeathUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	int nFrame;
	int nCount;
	hSkill = SkillsFindByKey_ij(ptUnit, 216);
	nFrame = ptUnit->nAnimPos >> 8;
	nCount = (int)SkillsGetNodeScratchC_4(hSkill);
	switch (nFrame)
	{
	case 6:
		UnitSetAnimSequencePos_nkh(ptUnit, 7);
		ptUnit->nAnimLength = 12800;
		return;
	case 22:
		if (nCount >= 4)
		{
			UnitSetAnimSequencePos_nkh(ptUnit, 40);
			ptUnit->nAnimLength = 4352;
			return;
		}
		SkillsSetNodeScratchC_feq(hSkill, nCount + 1);
		return;
	case 30:
		UnitSndChangeMode(ptUnit, 12);
		UnitSetDead(ptUnit);
		return;
	}
}

void __fastcall SkillsMonOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	nSkillId -= SKILL_MONSTER_FIRST;
#line 1612
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_MONSTER_SKILLS);
	if (!hSkill)
		return;
	if (sgatMonsterSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatMonsterSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
		if (sgatMonsterSkills[nSkillId].dwUseSound)
			SoundInstCreateOrReuse(sgatMonsterSkills[nSkillId].dwUseSound, ptUnit, 0, 0, 0);
	}
	if (sgatMonsterSkills[nSkillId].pfnDo)
		sgatMonsterSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected_tv(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsMonOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	int nRow;
	DWORD dwSound;
	DWORD dwOverlay;

	nSkillId -= SKILL_MONSTER_FIRST;
#line 1648
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_MONSTER_SKILLS);
	nRow = nSkillId;
	if (sgatMonsterSkills[nRow].pfnStart && !sgatMonsterSkills[nRow].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached_zz(ptUnit, 0);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
		return;
	}
	dwSound = MonsterGetSkillStartSound(ptUnit, (DWORD)(nSkillId + SKILL_MONSTER_FIRST), sgatMonsterSkills[nRow].dwStartSound, (DWORD)nLevel);
	if (dwSound)
		SoundInstCreateOrReuse(dwSound, ptUnit, 0, 0, 0);
	dwOverlay = (DWORD)sgatMonsterSkills[nRow].nOverlay;
	dwOverlay = MonsterSelectSkillOverlay(ptUnit, (DWORD)(nSkillId + SKILL_MONSTER_FIRST), dwOverlay, (DWORD)nLevel);
	if (dwOverlay != 0xFFFFFFFF)
		GfxUnitAddOverlay(ptUnit, dwOverlay, 2, 0, 0, 0, 0, 0);
	if (sgatMonsterSkills[nRow].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgatMonsterSkills[nRow].dwMissile);
}
