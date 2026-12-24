#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Skills\\SkillsPal.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"
#include "../DataTbls.h"

static int sgnPal10139478;

#define NUM_PALADIN_SKILLS 30
#define SKILL_PALADIN_FIRST 96
#define SKILL_CHARGE 107
#define SkillsGetType(hSkill) SkillsGetNodeType_6kRaw(hSkill)
#define SKILLSPAL_AROUND_X {0, -1, -2, -1, 0, 1, 2, 1}
#define SKILLSPAL_AROUND_Y {2, 1, 0, -1, -2, -1, 0, 1}

void __fastcall SkillsPalDrawChargeTrail(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw);
static BOOL __fastcall SkillsPalOnChargeStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsPalOnChargeUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnChargeEnd(UNIT *ptUnit);
static BOOL __fastcall SkillsPalOnSacrificeStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsPalOnSacrificeUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsPalOnVengeanceStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsPalOnConversionStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsPalOnBlessedHammerUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsPalOnFistOfTheHeavensUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsPalOnSmiteStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsPalOnZealStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsPalOnZealUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalUpdateSanctuary(UNIT *ptUnit);
void __fastcall SkillsPalAssertPlayerOnCount(UNIT *hUnit);
void __fastcall SkillsPalOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsPalOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

static const SKILLCLASS sgatPaladinSkills[NUM_PALADIN_SKILLS] =
	{
		{0, -1, SkillsPalOnSacrificeStart, 65535, 0, SkillsPalOnSacrificeUse},
		{0, -1, SkillsPalOnSmiteStart, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{1803, 28, NULL, 55, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{1815, -1, SkillsPalOnZealStart, 65535, 0, SkillsPalOnZealUse},
		{0, -1, SkillsPalOnChargeStart, 65535, 0, SkillsPalOnChargeUse},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, SkillsPalOnVengeanceStart, 65535, 0, NULL},
		{1803, -1, NULL, 65535, 0, SkillsPalOnBlessedHammerUse},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, SkillsPalOnConversionStart, 65535, 0, NULL},
		{1810, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, 28, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, SkillsPalOnFistOfTheHeavensUse},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
		{0, -1, NULL, 65535, 0, NULL},
};

void __fastcall SkillsPalDrawChargeTrail(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw)
{
	int nScreenX;
	int nFrameNow;
	int nScreenY;
	int nDY;
	int nDX;
	DWORD hSkill;
	int nCount;
	DWORD fPerspective;
	int nUnitX;
	int nUnitY;
	int nStepX;
	int nStepY;
	int nFrame;
	int nAbsX;
	int nAbsY;
	int nDiv;
	int i;
	nUnitX = (int)UnitGetScreenX_yb5(ptUnit);
	nUnitY = (int)UnitGetScreenY_lew(ptUnit);
	nDX = 0;
	nDY = 0;
	PathGetWaypointSquare_pei(ptUnit, &nDX, &nDY);
	if (dwPreDraw)
	{
		if (nDY < 0)
			return;
	}
	else if (nDY >= 0)
		return;
	nAbsX = nDX < 0 ? -nDX : nDX;
	nAbsY = nDY < 0 ? -nDY : nDY;
	if (nAbsX > nAbsY)
		nDiv = (nAbsY + nAbsX * 2) / 2;
	else
		nDiv = (nAbsX + nAbsY * 2) / 2;
	if (!nDiv)
		nDiv = 1;
	nStepX = nDX * 15 / nDiv;
	nStepY = nDY * 15 / nDiv;
	fPerspective = D2GfxGetPerspective();
	nFrame = ptUnit->nAnimPos >> 8;
	nFrameNow = nFrame;
	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
#line 61
	D2ASSERT(hSkill);
#line 62
	D2ASSERT(SkillsGetType (hSkill) == SKILL_CHARGE);
	nCount = (int)SkillsGetNodeScratchE_5iq(hSkill);
	for (i = 0; i < nCount; i++)
	{
		nScreenX = 0;
		nScreenY = 0;
		if (--nFrameNow < 0)
			nFrameNow += 8;
		ptUnit->nAnimPos = (DWORD)(nFrameNow << 8);
		if (fPerspective)
		{
			D2GfxScaleProjectPointDepth(UnitGetXFixed_71h(ptUnit), UnitGetYFixed_qdz(ptUnit), 96, &nScreenX, &nScreenY, 0);
			nScreenX += ScrollGetOffsetX();
			nScreenY += ScrollGetOffsetY();
		}
		else
		{
			nScreenX = nUnitX;
			nScreenY = nUnitY;
		}
		if (dwPreDraw)
		{
			nScreenX -= (nCount - i) * nStepX;
			nScreenY -= (nCount - i) * nStepY;
		}
		else
		{
			nScreenX -= (i + 1) * nStepX;
			nScreenY -= (i + 1) * nStepY;
		}
		GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, 1, 0);
	}
	ptUnit->nAnimPos = (DWORD)(nFrame << 8);
}

static BOOL __fastcall SkillsPalOnChargeStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	struct PATH *hPath;
	UNIT *ptTarget;
	CHARSTATSTXT *ptPlayerStats;
	MONSTATS *ptStats;
	DWORD dwClass;
	int nSpeed;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	hPath = ptUnit->ptPath;
#line 105
	D2ASSERT(hSkill);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptUnit->eType == UNIT_PLAYER && ptTarget && UnitTestPositionClear_la(ptUnit, ptTarget, 0))
		return SkillsSetModeAtTarget(ptUnit, ptTarget);
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(1799, ptUnit, 0, 0, 0);
	if (ptTarget && !StatsGetState_yq(ptTarget, 54))
	{
		SkillsSetNodeScratchC_feq(hSkill, ptTarget->eType);
		SkillsSetNodeScratchD_85(hSkill, ptTarget->dwId);
	}
	else
	{
		SkillsSetNodeScratchC_feq(hSkill, 6);
		SkillsSetNodeScratchD_85(hSkill, 0);
	}
	SkillsSetNodeScratchF_1c(hSkill, 7);
	if (ptUnit->eType == UNIT_PLAYER)
	{
		ptPlayerStats = (CHARSTATSTXT *)DataTblsGetCharStats_2e(ptUnit->dwClassId);
#line 148
		D2ASSERT(ptPlayerStats);
		nSpeed = (int)ptPlayerStats->RunVelocity << 8;
	}
	else
	{
		dwClass = ptUnit->dwClassId;
		ptStats = (MONSTATS *)MonsterTblsGetStats_e3(dwClass);
#line 155
		D2ASSERT(ptStats);
		nSpeed = ptStats->Run << 8;
		if (dwClass == 211)
			SkillsSetNodeScratchF_1c(hSkill, 15);
		PathSetDistMax_0q(hPath, 30);
	}
	nSpeed = StatsUnitGetValue_8t(ptUnit, 67) * nSpeed / 100;
	PathSetVelocity_t8(hPath, (int)SkillsGetTypeParamOne_9t8(SKILL_CHARGE) * nSpeed / 100);
	PathCompute_34d(hPath, ptUnit);
	if (ptTarget)
		UnitTurnToFollowed(ptUnit, 1);
	SkillsSetNodeFlags_w1(hSkill, 1);
	SkillsSetNodeScratchE_zgk(hSkill, 0);
	SkillsCreateDelayEvent(ptUnit);
	return TRUE;
}

static void __fastcall SkillsPalOnChargeUse(UNIT *ptUnit, int nLevel)
{
	SKILLFINDTARGET tFind;
	DWORD hSkill;
	DWORD dwFlags;
	int nTurns;
	int nFrames;
	DWORD dwType;
	DWORD dwId;
	UNIT *ptTarget;
	UNIT *ptFound;
	int nCount;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	dwFlags = SkillsGetNodeFlags_65h(hSkill);
	ptTarget = NULL;
	nTurns = (int)SkillsGetNodeScratchF_sch(hSkill);
	nFrames = 15;
	if (ptUnit->eType == UNIT_PLAYER && ptUnit->bAnimEvent == 3)
	{
		UnitSndPlayHitSounds(ptUnit, ptUnit->dwMode, 0);
		return;
	}
	if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwClassId == 211 && (ptUnit->nSeqPos & 0xFFFFFF00) == 1280)
		UnitSndPlayHitSounds(ptUnit, ptUnit->dwMode, 1);
	if (ptUnit->eType == UNIT_MONSTER)
	{
		switch (MonsterUnitGetTypeLocalIndex_82(ptUnit))
		{
		case 211:
			nFrames = 31;
			nTurns = 14;
			break;
		case 73:
			nFrames = 14;
			nTurns = 7;
			break;
		}
	}
	dwType = SkillsGetNodeScratchC_4(hSkill);
	dwId = SkillsGetNodeScratchD_rxu(hSkill);
	if (dwType != 6)
		ptTarget = UnitGetFromId(dwId, dwType);
	if (dwFlags & 1)
	{
		if (ptTarget && UnitTestPositionClear_la(ptUnit, ptTarget, 0))
		{
			SkillsSetNodeFlags_w1(hSkill, 0);
			UnitSetAnimSequencePos_nkh(ptUnit, nTurns + 1);
			ptUnit->nAnimLength = nFrames << 8;
			return;
		}
		if (dwFlags & 2)
		{
			memset(&tFind, 0, sizeof(tFind));
			tFind.dwFlags = 3;
			tFind.hUnit = ptUnit;
			tFind.dwUnitId = dwId;
			tFind.nX = (int)UnitGetX_ypi(ptUnit);
			tFind.nY = (int)UnitGetY_a1(ptUnit);
			tFind.nRange = 3;
			ptFound = SkillsFindNextTarget(&tFind);
			if (ptFound && UnitTestPositionClear_la(ptUnit, ptFound, 0))
			{
				SkillsSetNodeFlags_w1(hSkill, 0);
				SkillsSetNodeScratchC_feq(hSkill, ptFound->eType);
				SkillsSetNodeScratchD_85(hSkill, ptFound->dwId);
				return;
			}
			SkillsSetNodeFlags_w1(hSkill, 0);
			ptUnit->nAnimLength = 256;
			return;
		}
		if ((int)ptUnit->nSeqPos >> 8 >= nTurns)
		{
			UnitSetAnimSequencePos_nkh(ptUnit, 0);
			ptUnit->nAnimLength = nFrames << 8;
			SkillsSetNodeFlags_w1(hSkill, 1);
		}
		ptUnit->dwFlags0 &= ~64u;
		nCount = (int)SkillsGetNodeScratchE_5iq(hSkill);
		if (nCount < 2)
			nCount++;
		SkillsSetNodeScratchE_zgk(hSkill, nCount);
		return;
	}
	SkillsSetNodeFlags_w1(hSkill, 0);
	SkillsSetNodeScratchC_feq(hSkill, 0);
	SkillsSetNodeScratchD_85(hSkill, 0);
	ptUnit->nAnimLength = (nFrames - ((int)ptUnit->nSeqPos >> 8)) << 8;
	if (!ptTarget)
	{
		memset(&tFind, 0, sizeof(tFind));
		tFind.hUnit = ptUnit;
		tFind.dwFlags = 3;
		tFind.dwUnitId = 0xFFFFFFFF;
		tFind.nX = (int)UnitGetX_ypi(ptUnit);
		tFind.nY = (int)UnitGetY_a1(ptUnit);
		tFind.nRange = 3;
		ptTarget = SkillsFindNextTarget(&tFind);
		if (!ptTarget)
			return;
	}
	PathTurnToSquare_rsj(ptUnit->ptPath, (int)UnitGetX_ypi(ptTarget), (int)UnitGetY_a1(ptTarget), 0);

	if (ptUnit->eType == UNIT_MONSTER && MonsterUnitGetTypeLocalIndex_82(ptUnit) == 73 && ptTarget)
	{
		MissileSpawnAtPosition(ptUnit, MISSILE_ICEEXPLODE, (int)UnitGetX_ypi(ptTarget), (int)UnitGetY_a1(ptTarget), 0);
	}
}

void __fastcall SkillsPalOnChargeEnd(UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD dwFlags;

	hSkill = SkillsFindByKey_ij(ptUnit, SKILL_CHARGE);
#line 341
	D2ASSERT(hSkill);
	dwFlags = SkillsGetNodeFlags_65h(hSkill);
	if ((BYTE)dwFlags & 1)
		SkillsSetNodeFlags_w1(hSkill, (dwFlags & ~1u) | 2);
}

static BOOL __fastcall SkillsPalOnSacrificeStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(1812, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static void __fastcall SkillsPalOnSacrificeUse(UNIT *ptUnit, int nLevel)
{
	int nDir;
	int nDraw;
	int nX;
	int nY;

	if (!UnitFindPathTarget(ptUnit))
		return;
	if (PathGetVelocity_kho(ptUnit->ptPath))
		nDir = UnitGetPathFlagByte_l1(ptUnit) >> 3;
	else
		nDir = (int)SeedRand_0fv(&ptUnit->tSeed, 8);
	nDraw = (int)SeedRand_0fv(&ptUnit->tSeed, 3);
	nDir = ((nDir + 4) % 8 + nDraw - 1) & 7;
	{
		int anAroundX[8] = SKILLSPAL_AROUND_X;
		int anAroundY[8] = SKILLSPAL_AROUND_Y;
		nX = (int)UnitGetX_ypi(ptUnit) + anAroundX[nDir];
		nY = (int)UnitGetY_a1(ptUnit) + anAroundY[nDir];
	}
	nDraw = (int)SeedRand_0fv(&ptUnit->tSeed, 3) + 18;
	MissileSpawnTowardsPosition(ptUnit, nDraw, nX, nY, 1);
}

static BOOL __fastcall SkillsPalOnVengeanceStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(1814, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsPalOnConversionStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(1814, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static void __fastcall SkillsPalOnBlessedHammerUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	int nX;
	int nY;
	UNIT *hMissile;
	struct PATH *hPath;

	ptUnit->dwFlags0 |= 64;
	if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.nDX = nX;
	tCreate.hSource = ptUnit;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nDY = nY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 92;
	hMissile = MissileSpawnFromArgs(&tCreate);
#line 457
	D2ASSERT(hMissile);
	hPath = hMissile->ptPath;
	PathSetType_cnt(hPath, 14);
	PathCompute_34d(hPath, hMissile);
}

static void __fastcall SkillsPalOnFistOfTheHeavensUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	UNIT *ptMissile;

	SoundInstCreateOrReuse(1801, ptUnit, 0, 0, 0);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nX = (int)UnitGetX_ypi(ptTarget);
	tCreate.nY = (int)UnitGetY_a1(ptTarget);
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 233;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	MissileSetScratchFirst_4s(ptMissile, ptTarget->eType);
	MissileSetScratchSecond_hj5(ptMissile, ptTarget->dwId);
}

static BOOL __fastcall SkillsPalOnSmiteStart(UNIT *ptUnit, int nLevel)
{
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, 5), ptUnit, 4, 0, 0);
	if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwClassId == 211)
		SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, 5), ptUnit, 6, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsPalOnZealStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;
	int nX;
	int nY;
	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!hSkill)
		return FALSE;
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, 4, 4);
		if (!ptTarget)
		{
			SkillsSetNodeScratchC_feq(hSkill, 0);
			return TRUE;
		}
	}

	PathTurnToSquare_rsj(ptUnit->ptPath, ((int)UnitGetX_ypi(ptTarget)), ((int)UnitGetY_a1(ptTarget)), 0);
	SkillsSetNodeScratchC_feq(hSkill, SkillsCalcParamFiveByLevel_8xs2(SKILL_ZEAL, nLevel));
	SkillsSetNodeScratchD_85(hSkill, ptTarget->eType);
	SkillsSetNodeScratchE_zgk(hSkill, ptTarget->dwId);
	return TRUE;
}

static void __fastcall SkillsPalOnZealUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	int nCount;
	DWORD dwType;
	UNIT *ptTarget;
	int nX;
	int nY;
	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	nCount = (int)SkillsGetNodeScratchC_4(hSkill);
	dwType = SkillsGetNodeScratchD_rxu(hSkill);
	ptTarget = UnitGetFromId(SkillsGetNodeScratchE_5iq(hSkill), dwType);
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, 4, 4);
		if (!ptTarget)
			return;
	}
	if (--nCount <= 0)
		return;
	SkillsSetNodeScratchC_feq(hSkill, nCount);
	ptTarget = SkillsFindNextUnitInRange(ptUnit, ptTarget->dwId, 4, 4);
	if (!ptTarget)
		return;

	PathTurnToSquare_rsj(ptUnit->ptPath, ((int)UnitGetX_ypi(ptTarget)), ((int)UnitGetY_a1(ptTarget)), 0);
	SkillsSetNodeScratchD_85(hSkill, ptTarget->eType);
	SkillsSetNodeScratchE_zgk(hSkill, ptTarget->dwId);
	SkillsSetMissileSlowerByPercent(ptUnit, (int)SkillsGetTypeParamTwo_cmog(SkillsGetType(hSkill)));
	UnitSndPlayHitSounds(ptUnit, ptUnit->dwMode, 1);
}

void __fastcall SkillsPalUpdateSanctuary(UNIT *ptUnit)
{
	CMISSILEARGS tCreate;
	DWORD hRoom;
	int nLevel;
	int nRadius;
	int nSquare;
	int nParam;
	DWORD dwCount;
	DWORD dwDraw;
	int nDX;
	int nDY;
	UNIT *ptMissile;
	int i;
	hRoom = UnitGetPathRoom_018(ptUnit);
	if (!hRoom || DungeonRoomIsTown_5b(hRoom))
		return;
	nLevel = (int)SkillsCalcNodeLevel_yz8(ptUnit, SkillsFindByKey_ij(ptUnit, 119), 1);
	nRadius = SkillsCalcParamOneByLevel_001(SKILL_SANCTUARY, nLevel);
	nSquare = nRadius * nRadius;
	nParam = (int)SkillsGetTypeParamOne_9t8(SKILL_SANCTUARY);
	dwDraw = SeedRand_0fv(&ptUnit->tSeed, 18) + 1;
	dwCount = (DWORD)(nSquare / (nParam * nParam)) / dwDraw;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 8193;
	tCreate.hSource = ptUnit;
	tCreate.dwMissile = 57;
	tCreate.nLevel = nLevel;
	for (i = 0; i < (int)dwCount; i++)
	{
		nDX = (nRadius * 2 ? (int)SeedRand_0fv(&ptUnit->tSeed, nRadius * 2) : 0) - nRadius;
		nDY = (nRadius * 2 ? (int)SeedRand_0fv(&ptUnit->tSeed, nRadius * 2) : 0) - nRadius;
		if (nDY * nDY + nDX * nDX < nSquare)
		{
			tCreate.nX = (int)UnitGetX_ypi(ptUnit) + nDX + 2;
			tCreate.nY = (int)UnitGetY_a1(ptUnit) + nDY + 2;
			ptMissile = MissileSpawnFromArgs(&tCreate);
			if (ptMissile)
				PathSetFacingImmediate_xt(ptMissile->ptPath, SeedRand_0fv(&ptUnit->tSeed, 64));
		}
	}
}
void __fastcall SkillsPalAssertPlayerOnCount(UNIT *hUnit)
{
	if (++sgnPal10139478 < 25)
		return;
	sgnPal10139478 = 0;
#line 697
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
}

void __fastcall SkillsPalOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	nSkillId -= SKILL_PALADIN_FIRST;
#line 799
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_PALADIN_SKILLS);
	if (!hSkill)
		return;
	if (sgatPaladinSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatPaladinSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
		if (sgatPaladinSkills[nSkillId].dwUseSound)
			SoundInstCreateOrReuse(sgatPaladinSkills[nSkillId].dwUseSound, ptUnit, 0, 0, 0);
	}
	if (sgatPaladinSkills[nSkillId].pfnDo)
		sgatPaladinSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected_tv(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsPalOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{

	nSkillId -= SKILL_PALADIN_FIRST;
#line 830
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_PALADIN_SKILLS);
	if (sgatPaladinSkills[nSkillId].pfnStart && !sgatPaladinSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached_zz(ptUnit, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndChangeMode(ptUnit, 1);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
		return;
	}
	if (sgatPaladinSkills[nSkillId].dwStartSound)
		SoundInstCreateOrReuse(sgatPaladinSkills[nSkillId].dwStartSound, ptUnit, 0, 0, 0);
	if (sgatPaladinSkills[nSkillId].nOverlay != -1)
		GfxUnitAddOverlay(ptUnit, (DWORD)sgatPaladinSkills[nSkillId].nOverlay, 2, 0, 0, 0, 0, 0);
	if (sgatPaladinSkills[nSkillId].dwMissile != 65535)
		SkillsSetUnitMissileLight(ptUnit, sgatPaladinSkills[nSkillId].dwMissile);
}
