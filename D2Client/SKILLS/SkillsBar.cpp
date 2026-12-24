#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Skills\\SkillsBar.cpp"
#include "../D2Client.h"
#include "D2Macros.h"
#include "../DataTbls.h"

#define NUM_BARBARIAN_SKILLS		30
#define SKILL_BARBARIAN_FIRST		126
#define NUM_LEAP_STEPS				2

static BOOL __fastcall SkillsBarOnBashStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnHowlUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnFindPotionStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnFindPotionUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnShoutUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnStunStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnConcentrateStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnFrenzyStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnFrenzyUse(UNIT *ptUnit, int nLevel);
static UNIT * __fastcall SkillsBarFindNextUnitNear(UNIT *ptUnit);
static BOOL __fastcall SkillsBarOnBerserkStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnDoubleThrowUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnFindItemStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnFindItemUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnDoubleSwingStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnDoubleSwingUse(UNIT *ptUnit, int nLevel);
BOOL __fastcall SkillsBarOnLeapStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsBarSetLeapPath(UNIT *ptUnit, DWORD hSkill);
void __fastcall SkillsBarSetLeapParticles(UNIT *ptUnit, DWORD hSkill);
BOOL __fastcall SkillsBarUpdateLeap(UNIT *ptUnit, DWORD hSkill, DWORD dwOverlay);
static void __fastcall SkillsBarSetPathWalking(UNIT *ptUnit, int nX, int nY);
void __fastcall SkillsBarOnLeapEnd(UNIT *ptUnit);
static void __fastcall SkillsBarOnLeapUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnLeapAttackStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnLeapAttackUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnBattleCryUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnWarCryUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnBattleCommandUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnBattleOrdersUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnGrimWardStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsBarOnGrimWardUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnWhirlwindStart(UNIT *hPlayer, int nLevel);
void __fastcall SkillsBarDrawWhirlingUnit(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw);
static void __fastcall SkillsBarOnWhirlwindUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsBarOnDoubleThrowStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsBarOnWhirlwindEnd(UNIT *ptUnit);
void __fastcall SkillsBarOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsBarOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

static const SKILLLEAPSTEP sgatLeapSteps[NUM_LEAP_STEPS] =
{
	{ 27, -270, 8462 },
	{ 36, -72, 1224 },
};

static const SKILLCLASS sgatBarbarianSkills[NUM_BARBARIAN_SKILLS] =
{
	{ 0, -1, SkillsBarOnBashStart, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1934, -1, NULL, 65535, 0, SkillsBarOnHowlUse },
	{ 0, -1, SkillsBarOnFindPotionStart, 65535, 0, SkillsBarOnFindPotionUse },
	{ 0, -1, SkillsBarOnLeapStart, 65535, 0, SkillsBarOnLeapUse },
	{ 0, -1, SkillsBarOnDoubleSwingStart, 65535, 0, SkillsBarOnDoubleSwingUse },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1947, -1, NULL, 65535, 0, NULL },
	{ 1944, -1, NULL, 65535, 0, SkillsBarOnShoutUse },
	{ 0, -1, SkillsBarOnStunStart, 65535, 0, NULL },
	{ 0, -1, SkillsBarOnDoubleThrowStart, 65535, 0, SkillsBarOnDoubleThrowUse },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 0, -1, SkillsBarOnFindItemStart, 65535, 0, SkillsBarOnFindItemUse },
	{ 0, -1, SkillsBarOnLeapAttackStart, 65535, 0, SkillsBarOnLeapAttackUse },
	{ 0, -1, SkillsBarOnConcentrateStart, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1906, -1, NULL, 65535, 0, SkillsBarOnBattleCryUse },
	{ 0, -1, SkillsBarOnFrenzyStart, 65535, 0, SkillsBarOnFrenzyUse },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1910, -1, NULL, 65535, 0, SkillsBarOnBattleOrdersUse },
	{ 0, -1, SkillsBarOnGrimWardStart, 65535, 0, SkillsBarOnGrimWardUse },
	{ 0, -1, SkillsBarOnWhirlwindStart, 65535, 0, SkillsBarOnWhirlwindUse },
	{ 0, -1, SkillsBarOnBerserkStart, 65535, 0, NULL },
	{ 0, -1, NULL, 65535, 0, NULL },
	{ 1950, -1, NULL, 65535, 0, SkillsBarOnWarCryUse },
	{ 1916, -1, NULL, 65535, 0, SkillsBarOnBattleCommandUse },
};

static BOOL __fastcall SkillsBarOnBashStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 1);
	SoundInstCreateOrReuse(1928, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnHowlUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwValue;

	dwValue = SkillsGetTypeParamOne_9t8(SKILL_HOWL) * (DWORD)(nLevel - 1);
	dwValue += (DWORD)MissileTblsGetVel_fq(MISSILE_HOWL);
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_HOWL, 65535, (DWORD)nLevel, dwValue);
}

static BOOL __fastcall SkillsBarOnFindPotionStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget || !SkillsUnitTestGuardD_y4(ptTarget))
		return FALSE;
	SoundInstCreateOrReuse(1919, ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnFindPotionUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	ptUnit->dwFlags0 |= 64;
	if (!ptTarget)
		return;
	MonsterSpawnBleedMissiles(ptTarget);
	SoundInstCreateOrReuse(1922, ptTarget, 0, 0, 0);
}

static void __fastcall SkillsBarOnShoutUse(UNIT *ptUnit, int nLevel)
{
	MISSILESTXT *ptMissileTxt;

	ptMissileTxt = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_SHOUT);
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_SHOUT, 65535, (DWORD)nLevel, (DWORD)MissileTblsGetVel_fq(MISSILE_SHOUT) + (DWORD)(ptMissileTxt->Param1 * (nLevel - 1)));
}

static BOOL __fastcall SkillsBarOnStunStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 1);
	SoundInstCreateOrReuse(1928, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsBarOnConcentrateStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 1);
	SoundInstCreateOrReuse(1928, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsBarOnFrenzyStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte_m9(ptUnit)), ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnFrenzyUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptNext;

	if ((int)(ptUnit->nAnimPos & 0xFFFFFF00) < 2304)
		return;
	ptUnit->dwFlags0 |= 64;
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte_m9(ptUnit)), ptUnit, 4, 0, 0);
	ptNext = SkillsBarFindNextUnitNear(ptUnit);
	if (ptNext)
		PathTurnToSquare_rsj(ptUnit->ptPath, UnitGetX_ypi(ptNext), UnitGetY_a1(ptNext), 0);
}

static UNIT * __fastcall SkillsBarFindNextUnitNear(UNIT *ptUnit)
{
	DWORD dwLeastId;
	DWORD dwGreatestId;
	UNIT *ptLeast;
	UNIT *ptCompared;
	UNIT *ptGreatest;
	DWORD hRoom;
	UNITFINDDATA tFind;
	UNITFINDARGS tArgs;
	UNIT *ptFound;
	UNIT *ptNext;
	int nX;
	int nY;
	int i;

	ptCompared = UnitFindPathTarget(ptUnit);
	ptLeast = NULL;
	ptGreatest = NULL;
	hRoom = UnitGetPathRoom_018(ptUnit);
	dwLeastId = 0xFFFFFFFF;
	dwGreatestId = 0;
	nX = (int)UnitGetX_ypi(ptUnit);
	nY = (int)UnitGetY_a1(ptUnit);
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.dwFlags = 1411;
	tArgs.hExcluded = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = 3;
	tArgs.pFieldPair = (void *)FieldTblsAllocPair_q08i();
	FieldTblsSetPair_2oo6(tArgs.pFieldPair, nX, nY);
	UnitFindsInit_vq0(0, &tFind, hRoom, nX, nY, 3, 0, &tArgs);
	UnitFindsFindUnits_wj(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (!UnitTestSelectEnemy(ptUnit, tFind.phUnitsArray[i]))
			continue;
		ptFound = tFind.phUnitsArray[i];
		if (ptFound->dwId < dwLeastId)
		{
			dwLeastId = ptFound->dwId;
			ptLeast = ptFound;
		}
		if (ptFound->dwId > dwGreatestId)
		{
			dwGreatestId = ptFound->dwId;
			ptGreatest = ptFound;
		}
		ptCompared = tFind.phUnitsArray[0];
	}
	ptNext = ptLeast;
	if (ptCompared == ptNext)
		ptNext = ptGreatest;
	if (!ptNext)
		ptNext = UnitFindPathTarget(ptUnit);
	UnitFindsFreeArray_88d(&tFind);
	FieldTblsFreePair_01v0(tArgs.pFieldPair);
	return ptNext;
}

static BOOL __fastcall SkillsBarOnBerserkStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(1931, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsBarOnDoubleThrowStart(UNIT *ptUnit, int nLevel)
{
	return SkillsTestWeaponUsable(ptUnit);
}

static void __fastcall SkillsBarOnDoubleThrowUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwY;
	DWORD dwX;
	DWORD hItem;
	DWORD dwMissile;

	hItem = UnitGetActiveWeapon_krv(ptUnit);
	if (!hItem)
		return;
	if (!ITEMSGetTypeThrowable_q70(hItem) && !StatsGetTotalValue_xbn(hItem, 125))
		return;
	dwMissile = ITEMSGetTypeMissileType_q9s(hItem);
	if (dwMissile == 65535)
		return;
	if (ITEMSGetType_4qv(hItem) == 38)
	{
		SkillsGetAimPosition(ptUnit, &dwX, &dwY);
		MissileSpawnWithParticles(ptUnit, dwMissile, dwX, dwY, (DWORD)nLevel, 0);
		return;
	}
	SkillsSpawnMissileTowardAim(ptUnit, dwMissile, (DWORD)nLevel);
}

static BOOL __fastcall SkillsBarOnFindItemStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget || !SkillsUnitTestGuardA_qhq(ptTarget))
		return FALSE;
	SoundInstCreateOrReuse(1919, ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnFindItemUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	ptUnit->dwFlags0 |= 64;
	if (!ptTarget || !UnitTestMonsterSoft_gh9(ptTarget))
		return;
	MonsterSpawnBleedMissiles(ptTarget);
	SoundInstCreateOrReuse(1922, ptUnit, 0, 0, 0);
}

static BOOL __fastcall SkillsBarOnDoubleSwingStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte_m9(ptUnit)), ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnDoubleSwingUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptNext;

	if ((ptUnit->nAnimPos & 0xFFFFFF00) != 2304)
		return;
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte_m9(ptUnit)), ptUnit, 4, 0, 0);
	ptNext = SkillsBarFindNextUnitNear(ptUnit);
	if (ptNext)
		PathTurnToSquare_rsj(ptUnit->ptPath, UnitGetX_ypi(ptNext), UnitGetY_a1(ptNext), 0);
}

BOOL __fastcall SkillsBarOnLeapStart(UNIT *ptUnit, int nLevel)
{
	int nX;
	int nY;
	int nStepX;
	int nStepY;
	int nUnitX;
	int nTries;
	int nUnitY;
	int nRange;
	DWORD hSkill;
	BOOL fMonster;
	GAMECOORD tPoint;
	UNIT *ptTarget;
	DWORD hRoom;
	int nDist;
	int nFoundX;
	int nFoundY;
	BOOL fFound;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	fMonster = ptUnit->eType == UNIT_MONSTER;
#line 453
	D2ASSERT(hSkill);
	if (fMonster)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (!ptTarget)
		{
			if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
				return FALSE;
			SkillsSetNodeScratchF_1c(hSkill, 0xFFFFFFFF);
		}
		else
		{
			nX = (int)UnitGetX_ypi(ptTarget);
			nY = (int)UnitGetY_a1(ptTarget);
			nX = 2 * nX - (int)UnitGetX_ypi(ptUnit);
			nY = 2 * nY - (int)UnitGetY_a1(ptUnit);
		}
		tPoint.dwX = (DWORD)nX;
		tPoint.dwY = (DWORD)nY;
		if (!CollisnFindSpawnPointNear_l(UnitGetPathRoom_018(ptUnit), &tPoint, UnitGetSizeX_eg7(ptUnit), 7169, 0))
			return FALSE;
		nX = (int)tPoint.dwX;
		nY = (int)tPoint.dwY;
	}
	else
	{
		if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
			return FALSE;
		nRange = SkillsCalcCurveParamOne_9vn(nLevel, SkillsGetNodeType_6k(hSkill));
		nDist = UnitUtilGetDistance_73(ptUnit, nX, nY);
		if (!nDist)
			nDist = 1;
		nUnitX = (int)UnitGetX_ypi(ptUnit);
		nUnitY = (int)UnitGetY_a1(ptUnit);
		if (nDist > nRange)
		{
			nX = (nX - nUnitX) * nRange / nDist + nUnitX;
			nY = (nY - nUnitY) * nRange / nDist + nUnitY;
		}
		nTries = 3;
		nStepX = nY - nUnitY;
		if (nStepX > 2)
			nStepX = 2;
		else if (nStepX < -2)
			nStepX = -2;
		nStepY = nUnitX - nX;
		if (nStepY > 2)
			nStepY = 2;
		else if (nStepY < -2)
			nStepY = -2;
		tPoint.dwX = (DWORD)nX;
		tPoint.dwY = (DWORD)nY;
		fFound = FALSE;
		while (nTries)
		{
			hRoom = (DWORD)DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptUnit), tPoint.dwX, tPoint.dwY);
			hRoom = (DWORD)CollisnFindSpawnPointNear_l(hRoom, &tPoint, UnitGetSizeX_eg7(ptUnit), 7177, 1);
			nFoundX = (int)tPoint.dwX;
			nFoundY = (int)tPoint.dwY;
			if (hRoom && !CollisnTestPatternAny_yxRaw(hRoom, nFoundX, nFoundY, PathGetCollisionPatternByUnit_ak(ptUnit), 7177) && SkillsAddFieldA_n5(nUnitX, nUnitY, nFoundX, nFoundY, hRoom, 2052) && UnitUtilGetDistance_73(ptUnit, nFoundX, nFoundY) <= nRange)
			{
				nX = nFoundX;
				nY = nFoundY;
				fFound = TRUE;
				break;
			}
			nTries--;
			if (nTries == 2)
			{
				tPoint.dwX = (DWORD)(nX + nStepX);
				tPoint.dwY = (DWORD)(nY + nStepY);
			}
			else if (nTries == 1)
			{
				tPoint.dwX = (DWORD)(nX - nStepX);
				tPoint.dwY = (DWORD)(nY - nStepY);
			}
		}
		if (!fFound)
		{
			if (ptUnit->eType == UNIT_PLAYER)
				UnitSndPlayPlayerEvent(ptUnit, 18);
			return FALSE;
		}
	}
	hRoom = (DWORD)DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptUnit), nX, nY);
	CollisnSetPattern_bff(hRoom, nX, nY, PathGetCollisionPatternByUnit_ak(ptUnit), 128);
	StatsUnitSetActiveStateBit_7p8(ptUnit, 54, 1);
	SkillsSetNodeScratchC_feq(hSkill, nX);
	SkillsSetNodeScratchD_85(hSkill, nY);
	if (fMonster)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			SkillsSetNodeScratchE_zgk(hSkill, ptTarget->eType);
			SkillsSetNodeScratchF_1c(hSkill, ptTarget->dwId);
		}
	}
	else
		SoundInstCreateOrReuse(1937, ptUnit, 0, 0, 0);
	SkillsSetNodeFlags_w1(hSkill, 4224);
	SkillsCreateDelayEvent(ptUnit);
	return TRUE;
}

void __fastcall SkillsBarSetLeapPath(UNIT *ptUnit, DWORD hSkill)
{
	PATH *hPath;
	int nX;
	int nY;
	BOOL fMonster;
	DWORD dwSpeed;

	hPath = ptUnit->ptPath;
	nX = (int)SkillsGetNodeScratchC_4(hSkill);
	nY = (int)SkillsGetNodeScratchD_rxu(hSkill);
	fMonster = ptUnit->eType == UNIT_MONSTER;
	SkillsSetNodeFlags_w1(hSkill, 4353);
	PathSetCollisionTestMask_4rx(hPath, 0);
	PathSetCollisionMask_pz(hPath, 0);
	PathSetTargetCoord_gx(hPath, nX, nY);
	PathSetType_cnt(hPath, 9);
	if (fMonster)
	{ dwSpeed = (DWORD)((MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId))->Run << 8; PathSetVelocity_t8(hPath, dwSpeed); }
	else
	{ dwSpeed = (DWORD)((CHARSTATSTXT *)DataTblsGetCharStats_2e(ptUnit->dwClassId))->RunVelocity << 8; PathSetVelocity_t8(hPath, dwSpeed); }

	PathCompute_34d(hPath, ptUnit);
}

void __fastcall SkillsBarSetLeapParticles(UNIT *ptUnit, DWORD hSkill)
{
	int nY;
	int nX;
	PATH *hPath;
	int nPathVel;
	int nDist;
	int nFrames;
	int nSpeed;
	int i;

	hPath = ptUnit->ptPath;
	nX = (int)SkillsGetNodeScratchC_4(hSkill);
	nY = (int)SkillsGetNodeScratchD_rxu(hSkill);
	nPathVel = (int)PathGetVelocity_kho(hPath) >> 8;
#line 611
	D2ASSERT(nPathVel);
	nDist = UnitUtilGetDistance_73(ptUnit, nX, nY);
	if (nDist < 1)
		nDist = 1;
	nFrames = (nDist << 16) / (nPathVel << 12);
	if (nFrames > 1)
		nFrames--;
	for (i = 0; i < NUM_LEAP_STEPS - 1; i++)
		if (nDist < sgatLeapSteps[i].nLimit)
			break;
	nSpeed = sgatLeapSteps[i].nSlope * nDist + sgatLeapSteps[i].nBase;
	if (nSpeed < 500)
		nSpeed = 500;
	ParticleCreateOnUnit(ptUnit);
	ParticleSetAcceleration(ptUnit, 0, 0, (DWORD)-nSpeed, 0);
	ParticleSetFall(ptUnit, 0, (DWORD)nFrames);
}

BOOL __fastcall SkillsBarUpdateLeap(UNIT *ptUnit, DWORD hSkill, DWORD dwOverlay)
{
	int nY;
	int nClass;
	int nParticles;
	int nX;
	BOOL fMonster;
	PATH *hPath;
	UNIT *ptTarget;
	DWORD hRoom;

	nX = (int)SkillsGetNodeScratchC_4(hSkill);
	nY = (int)SkillsGetNodeScratchD_rxu(hSkill);
	nParticles = ParticleGetUpWhole(ptUnit);
	fMonster = ptUnit->eType == UNIT_MONSTER;
	if (fMonster)
		nClass = (int)MonsterUnitGetTypeLocalIndex_82(ptUnit);
	else
		nClass = 410;
	if ((int)UnitGetX_ypi(ptUnit) == nX && (int)UnitGetY_a1(ptUnit) == nY || !nParticles)
	{
		StatsUnitSetActiveStateBit_7p8(ptUnit, 54, 0);
		SkillsBarSetPathWalking(ptUnit, nX, nY);
		ParticleSetPlace(ptUnit, 0, 0, 0);
		if (dwOverlay)
			GfxUnitAddOverlay(ptUnit, 80, 2, 0, 0, 0, 0, 0);
		if (fMonster)
		{
			if (nClass == 78)
			{
				SoundInstCreateOrReuse(UnitSndGetFootstepSound(ptUnit, TRUE), ptUnit, 0, 0, 0);
				hPath = ptUnit->ptPath;
				ptTarget = UnitGetFromId(SkillsGetNodeScratchF_sch(hSkill), SkillsGetNodeScratchE_5iq(hSkill));
				if (ptTarget)
				{
					SkillsSetNodeFlags_w1(hSkill, 1);
					UnitSetAnimSequencePos_nkh(ptUnit, 12);
					ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
					PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
					StepSnapToSquare_hkk(hPath);
					PathSetDistMax_0q(hPath, 5);
					PathSetStopDistance_z7(hPath, 1);
					PathSetTarget_ec(hPath, 0);
					nX = 3 * nX - 2 * (int)UnitGetX_ypi(ptTarget);
					nY = 3 * nY - 2 * (int)UnitGetY_a1(ptTarget);
					hRoom = (DWORD)DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptUnit), nX, nY);
					if (!hRoom || !DungeonRoomIsTown_5b(hRoom))
					{
						PathSetTargetCoord_gx(hPath, nX, nY);
						PathSetType_cnt(hPath, 11);
						PathSetSquareCountdown_wv9(hPath, 5);
						PathCompute_34d(hPath, ptUnit);
					}
				}
			}
		}
		else
		{
			SoundInstCreateOrReuse(UnitSndGetFootstepSound(ptUnit, TRUE), ptUnit, 0, 0, 0);
			SoundInstCreateOrReuse(1940, ptUnit, 0, 0, 0);
		}
		return TRUE;
	}
	if (fMonster)
	{
		int nSequence = 0;

		if (nClass == 78)
			nSequence = 8;
		UnitSetAnimSequencePos_nkh(ptUnit, nSequence);
		ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
		return FALSE;
	}
	UnitSetAnimSequencePos_nkh(ptUnit, 10);
	ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
	return FALSE;
}

static void __fastcall SkillsBarSetPathWalking(UNIT *ptUnit, int nX, int nY)
{
	PATH *hPath;
	DWORD hRoom;
	BOOL fMonster;

	fMonster = ptUnit->eType == UNIT_MONSTER;
	hPath = ptUnit->ptPath;
	hRoom = UnitGetPathRoom_018(ptUnit);
	if (fMonster)
	{
		if (nX && nY)
			CollisnClearPattern_8v1(hRoom, nX, nY, PathGetCollisionPatternByUnit_ak(ptUnit), 256);
		PathSetCollisionMask_pz(hPath, 256);
		PathSetCollisionTestMask_4rx(hPath, 7169);
		PathSetType_cnt(hPath, 2);
	}
	else
	{
		if (nX && nY)
			CollisnClearPattern_8v1(hRoom, nX, nY, PathGetCollisionPatternByUnit_ak(ptUnit), 128);
		PathSetCollisionMask_pz(hPath, 128);
		PathSetCollisionTestMask_4rx(hPath, 7177);
		PathSetType_cnt(hPath, 7);
	}
	if (UnitIsDead(ptUnit))
		PathReplaceCollisionMask_om(ptUnit, 0);
}

void __fastcall SkillsBarOnLeapEnd(UNIT *ptUnit)
{
	DWORD dwMask;
	DWORD dwWalk;
	DWORD hSkill;
	int nX;
	int nY;
	PATH *hPath;

	hPath = ptUnit->ptPath;
	dwMask = PathGetCollisionMask_pdq(hPath);
	dwWalk = ptUnit->eType != UNIT_MONSTER ? 128 : 256;
	if (dwMask == dwWalk)
		return;
	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	nX = hSkill ? (int)SkillsGetNodeScratchC_4(hSkill) : 0;
	nY = hSkill ? (int)SkillsGetNodeScratchD_rxu(hSkill) : 0;
	CollisnClearPattern_8v1(UnitGetPathRoom_018(ptUnit), nX, nY, PathGetCollisionPatternByUnit_ak(ptUnit), dwWalk);
	UnitWarpToPoint(ptUnit, nX, nY, 0);
	SkillsBarSetPathWalking(ptUnit, nX, nY);
}

static void __fastcall SkillsBarOnLeapUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwFlags;
	BOOL fMonster;

	hSkill = SkillsFindByKey_ij(ptUnit, SKILL_LEAP);
	dwFlags = SkillsGetNodeFlags_65h(hSkill);
	fMonster = ptUnit->eType == UNIT_MONSTER;
#line 853
	D2ASSERT(hSkill);
	if ((dwFlags & 256) && !SkillsBarUpdateLeap(ptUnit, hSkill, 1))
		return;
	if ((BYTE)dwFlags & 128)
	{
		SkillsBarSetLeapPath(ptUnit, hSkill);
		SkillsBarSetLeapParticles(ptUnit, hSkill);
		return;
	}
	if (!fMonster)
		SkillsSetNodeFlags_w1(hSkill, 4096);
}

static BOOL __fastcall SkillsBarOnLeapAttackStart(UNIT *ptUnit, int nLevel)
{
	int nX;
	int nY;
	DWORD hSkill;
	UNIT *ptTarget;
	DWORD hRoom;

	hSkill = SkillsFindByKey_ij(ptUnit, SKILL_LEAP_ATTACK);
#line 883
	D2ASSERT(hSkill);
	ptTarget = UnitFindPathTarget(ptUnit);
	nX = 0;
	nY = 0;
	if (!SkillsGetFieldPastTarget_pk(ptUnit, ptTarget, &nX, &nY))
	{
		if (ptTarget && UnitTestPositionClear_la(ptUnit, ptTarget, 0))
			return SkillsSetModeAtTarget(ptUnit, ptTarget);
		UnitSndPlayPlayerEvent(ptUnit, 18);
		return FALSE;
	}
	SoundInstCreateOrReuse(1941, ptUnit, 0, 0, 0);
	hRoom = UnitGetPathRoom_018(ptUnit);
	DWORD dwPattern = PathGetCollisionPatternByUnit_ak(ptUnit);
	CollisnSetPattern_bff(hRoom, nX, nY, dwPattern, 128);
	StatsUnitSetActiveStateBit_7p8(ptUnit, 54, 1);
	SkillsSetNodeScratchC_feq(hSkill, nX);
	SkillsSetNodeScratchD_85(hSkill, nY);
	if (ptTarget)
	{
		SkillsSetNodeScratchE_zgk(hSkill, ptTarget->eType);
		SkillsSetNodeScratchF_1c(hSkill, ptTarget->dwId);
	}
	else
		SkillsSetNodeScratchE_zgk(hSkill, 6);
	SkillsSetNodeFlags_w1(hSkill, 4224);
	SkillsCreateDelayEvent(ptUnit);
	return TRUE;
}

static void __fastcall SkillsBarOnLeapAttackUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwFlags;
	DWORD dwType;
	DWORD dwId;
	UNIT *ptTarget;
	DWORD dwState;

	hSkill = SkillsFindByKey_ij(ptUnit, SKILL_LEAP_ATTACK);
	dwFlags = SkillsGetNodeFlags_65h(hSkill);
#line 947
	D2ASSERT(hSkill);
	if (dwFlags & 256)
	{
		if (!SkillsBarUpdateLeap(ptUnit, hSkill, 1))
			return;
		dwType = SkillsGetNodeScratchE_5iq(hSkill);
		dwId = SkillsGetNodeScratchF_sch(hSkill);
		ptTarget = NULL;
		if (dwType != 6)
			ptTarget = UnitGetFromId(dwId, dwType);
		if (!ptTarget)
			ptTarget = SkillsBarFindNextUnitNear(ptUnit);
		if (ptTarget)
		{
			UnitSetTarget_xc(ptUnit, ptTarget);
			UnitTurnToFollowed(ptUnit, 0);
			dwState = UnitGetStateByte_m9(ptUnit);
			SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, dwState), ptUnit, 0, 0, 0);
		}
		else
			ptUnit->nAnimLength = 1024;
	}
	if ((BYTE)dwFlags & 128)
	{
		SkillsBarSetLeapPath(ptUnit, hSkill);
		SkillsBarSetLeapParticles(ptUnit, hSkill);
		return;
	}
	SkillsSetNodeFlags_w1(hSkill, 4096);
}

static void __fastcall SkillsBarOnBattleCryUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_BATTLECRY, 65535, (DWORD)nLevel, 0);
}

static void __fastcall SkillsBarOnWarCryUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_WARCRY, 65535, (DWORD)nLevel, 0);
	UnitAddOverlay(ptUnit, 170, 0);
}

static void __fastcall SkillsBarOnBattleCommandUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_BATTLECOMMAND, 65535, (DWORD)nLevel, 0);
}

static void __fastcall SkillsBarOnBattleOrdersUse(UNIT *ptUnit, int nLevel)
{
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_BATTLEORDERS, 65535, (DWORD)nLevel, 0);
}

static BOOL __fastcall SkillsBarOnGrimWardStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!hSkill || !ptTarget || !SkillsUnitTestGuardE_u3t(ptTarget))
		return FALSE;
	SkillsSetNodeScratchC_feq(hSkill, UnitGetX_ypi(ptTarget));
	SkillsSetNodeScratchD_85(hSkill, UnitGetY_a1(ptTarget));
	switch (((MONSTATS *)MonsterTblsGetStats_e3(ptTarget->dwClassId))->OverlayHeight)
	{
	case 2:
		SkillsSetNodeScratchE_zgk(hSkill, 252);
		return TRUE;
	case 3:
		SkillsSetNodeScratchE_zgk(hSkill, 255);
		return TRUE;
	}
	SkillsSetNodeScratchE_zgk(hSkill, 249);
	return TRUE;
}

static void __fastcall SkillsBarOnGrimWardUse(UNIT *ptUnit, int nLevel)
{
	GAMECOORD tPoint;
	CMISSILEARGS tCreate;
	DWORD hSkill;
	DWORD dwType;
	UNIT *ptMissile;
	void *hRoom;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	ptUnit->dwFlags0 |= 64;
	if (!hSkill)
		return;
	dwType = SkillsGetNodeScratchE_5iq(hSkill);
	switch (dwType)
	{
	case 249:
	case 252:
	case 255:
		break;
	default:
		return;
	}
	tPoint.dwX = SkillsGetNodeScratchC_4(hSkill);
	tPoint.dwY = SkillsGetNodeScratchD_rxu(hSkill);
	hRoom = DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptUnit), tPoint.dwX, tPoint.dwY);
	(void)CollisnFindSpawnPointNear_l(hRoom, &tPoint, 2, 4096, 1);
	memset(&tCreate, 0, sizeof(CMISSILEARGS));
	tCreate.dwFlags = 8193;
	tCreate.hSource = ptUnit;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = SkillsGetNodeScratchE_5iq(hSkill);
	tCreate.nX = (int)tPoint.dwX;
	tCreate.nY = (int)tPoint.dwY;
	MissileSpawnFromArgs(&tCreate);
	tCreate.dwMissile = 115;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (ptMissile)
		SoundInstCreateOrReuse(1925, ptMissile, 0, 0, 0);
}

static BOOL __fastcall SkillsBarOnWhirlwindStart(UNIT *hPlayer, int nLevel)
{
	int nX;
	int nY;
	PATHPOINT *ptPoints;
	DWORD hSkill;
	PATH *hPath;
	UNIT *ptTarget;
	CHARSTATSTXT *ptStats;
	int nLength;

	hSkill = SkillsFindByKey_ij(hPlayer, SKILL_WHIRLWIND);
	hPath = hPlayer->ptPath;
#line 1127
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
#line 1128
	D2ASSERT(hSkill);
	if (!SkillsGetAimPosition(hPlayer, (DWORD *)&nX, (DWORD *)&nY))
		return FALSE;
	ptTarget = UnitFindPathTarget(hPlayer);
	if (ptTarget && UnitTestPositionClear_la(hPlayer, ptTarget, 0))
		return SkillsSetModeAtTarget(hPlayer, ptTarget);
	PathSetCollisionTestMask_4rx(hPath, 3073);
	PathSetType_cnt(hPath, 7);
	if (!PathCompute_34d(hPath, hPlayer))
	{
		PathSetCollisionTestMask_4rx(hPath, 7177);
		return FALSE;
	}
	ptStats = (CHARSTATSTXT *)DataTblsGetCharStats_2e(hPlayer->dwClassId);
#line 1152
	D2ASSERT(ptStats);
	PathSetVelocity_t8(hPath, (DWORD)ptStats->WalkVelocity << 8);
	PathSetCollisionTestMask_4rx(hPath, 1025);
	nLength = (int)PathGetSteps_gj(hPath, &ptPoints);
#line 1161
	D2ASSERT(nLength);
	nX = ptPoints[nLength - 1].wX;
	nY = ptPoints[nLength - 1].wY;
	CollisnSetPattern_bff(UnitGetPathRoom_018(hPlayer), nX, nY, PathGetCollisionPatternByUnit_ak(hPlayer), 128);
	StatsUnitSetActiveStateBit_7p8(hPlayer, 54, 1);
	SkillsSetNodeFlags_w1(hSkill, 1);
	SkillsSetNodeScratchC_feq(hSkill, nX);
	SkillsSetNodeScratchD_85(hSkill, nY);
	SoundInstCreateOrReuse(1954, hPlayer, 0, 0, 0);
	SkillsCreateDelayEvent(hPlayer);
	return TRUE;
}

void __fastcall SkillsBarDrawWhirlingUnit(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw)
{
	DWORD nScreenY;
	DWORD nScreenX;
	PATH *hPath;
	DWORD dwDirection;
	int nTurned;

	hPath = ptUnit->ptPath;
	dwDirection = PathGetFacing_hcbRaw((DWORD)hPath) & 255;
	if (dwPreDraw)
		nTurned = (int)(dwDirection + 21) % 64;
	else
		nTurned = (int)(dwDirection + 42) % 64;
	PathSetFacingImmediate_xt(hPath, nTurned);
	if (D2GfxGetPerspective())
	{
		D2GfxScaleProjectPointDepth(UnitGetXFixed_71h(ptUnit), UnitGetYFixed_qdz(ptUnit), 96, &nScreenX, &nScreenY, 0);
		nScreenX += ScrollGetOffsetX();
		nScreenY += ScrollGetOffsetY();
	}
	else
	{
		nScreenX = UnitGetScreenX_yb5(ptUnit);
		nScreenY = UnitGetScreenY_lew(ptUnit);
	}
	GfxUnitDraw(ptUnit, dwLight, (int)nScreenX, (int)nScreenY, 1, 0);
	PathSetFacingImmediate_xt(hPath, dwDirection);
}

static void __fastcall SkillsBarOnWhirlwindUse(UNIT *ptUnit, int nLevel)
{
	int nY;
	DWORD hSkill;
	PATH *hPath;
	int nX;
	DWORD dwFlags;

	hSkill = SkillsFindByKey_ij(ptUnit, SKILL_WHIRLWIND);
	hPath = ptUnit->ptPath;
#line 1238
	D2ASSERT(hSkill);
	nX = (int)SkillsGetNodeScratchC_4(hSkill);
	nY = (int)SkillsGetNodeScratchD_rxu(hSkill);
	dwFlags = SkillsGetNodeFlags_65h(hSkill);
	if ((dwFlags & 3) == 3)
	{
		StatsUnitSetActiveStateBit_7p8(ptUnit, 54, 0);
		CollisnClearPattern_8v1(UnitGetPathRoom_018(ptUnit), nX, nY, PathGetCollisionPatternByUnit_ak(ptUnit), 128);
		PathSetCollisionMask_pz(hPath, 128);
		PathSetCollisionTestMask_4rx(hPath, 7177);
		SkillsSetNodeFlags_w1(hSkill, 0);
		SoundInstStopByHandle(UnitSndFindInstanceInGroup(ptUnit, 1954));
		return;
	}
	if ((BYTE)dwFlags & 1)
	{
		UnitSetAnimSequencePos_nkh(ptUnit, 3);
		ptUnit->nAnimLength = 1280;
	}
}

void __fastcall SkillsBarOnWhirlwindEnd(UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD dwFlags;

	hSkill = SkillsFindByKey_ij(ptUnit, SKILL_WHIRLWIND);
#line 1282
	D2ASSERT(hSkill);
	dwFlags = SkillsGetNodeFlags_65h(hSkill);
	if ((BYTE)dwFlags & 1)
		SkillsSetNodeFlags_w1(hSkill, dwFlags | 2);
	SoundInstStopByHandle(UnitSndFindInstanceInGroup(ptUnit, 1954));
}

void __fastcall SkillsBarOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	const SKILLCLASS *ptSkill;
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	nSkillId -= SKILL_BARBARIAN_FIRST;
#line 1410
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_BARBARIAN_SKILLS);
	if (!hSkill)
		return;
	if (sgatBarbarianSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatBarbarianSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
		if (sgatBarbarianSkills[nSkillId].dwUseSound)
			SoundInstCreateOrReuse(sgatBarbarianSkills[nSkillId].dwUseSound, ptUnit, 0, 0, 0);
	}
	if (sgatBarbarianSkills[nSkillId].pfnDo)
		sgatBarbarianSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected_tv(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsBarOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	const SKILLCLASS *ptSkill;

	nSkillId -= SKILL_BARBARIAN_FIRST;
#line 1441
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_BARBARIAN_SKILLS);
	if (sgatBarbarianSkills[nSkillId].pfnStart && !sgatBarbarianSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached_zz(ptUnit, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndChangeMode(ptUnit, 1);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
		return;
	}
	if (sgatBarbarianSkills[nSkillId].dwStartSound)
		SoundInstCreateOrReuse(sgatBarbarianSkills[nSkillId].dwStartSound, ptUnit, 0, 0, 0);
	if (sgatBarbarianSkills[nSkillId].nOverlay != -1)
		GfxUnitAddOverlay(ptUnit, (DWORD)sgatBarbarianSkills[nSkillId].nOverlay, 2, 0, 0, 0, 0, 0);
	if (sgatBarbarianSkills[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgatBarbarianSkills[nSkillId].dwMissile);
}
