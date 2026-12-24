#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Skills\\SkillsPal.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"
#include "../DataTbls.h"

static int sgnPal10139478;

#define NUM_PALADIN_SKILLS 30
#define SKILL_PALADIN_FIRST 96
#define SKILL_CHARGE 107
#define SkillsGetType(hSkill) SkillsGetNodeTypeRaw((DWORD)(hSkill))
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
void __fastcall SkillsPalOnBlessedHammerUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnFistOfTheHeavensUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsPalOnSmiteStart(UNIT *ptUnit, int nLevel);
BOOL __fastcall SkillsPalOnZealStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnZealUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalUpdateSanctuary(UNIT *ptUnit);
void __fastcall SkillsPalAssertPlayerOnCount(UNIT *hUnit);
void __fastcall SkillsPalOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsPalOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

static const SKILLCLASS sgatPaladinSkills[NUM_PALADIN_SKILLS] =
	{
		{0, -1, SkillsPalOnSacrificeStart, 65535, SkillsPalOnSacrificeUse},
		{0, -1, SkillsPalOnSmiteStart, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2380, 28, NULL, 55, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{2392, -1, SkillsPalOnZealStart, 65535, SkillsPalOnZealUse},
		{0, -1, SkillsPalOnChargeStart, 65535, SkillsPalOnChargeUse},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, SkillsPalOnVengeanceStart, 65535, NULL},
		{2380, -1, NULL, 65535, SkillsPalOnBlessedHammerUse},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, SkillsPalOnConversionStart, 65535, NULL},
		{2387, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, 28, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, SkillsPalOnFistOfTheHeavensUse},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
		{0, -1, NULL, 65535, NULL},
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
	nUnitX = (int)UnitGetScreenX(ptUnit);
	nUnitY = (int)UnitGetScreenY(ptUnit);
	nDX = 0;
	nDY = 0;
	PathGetWaypointSquare(ptUnit, &nDX, &nDY);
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
	hSkill = UnitGetSkillThirdCached(ptUnit);
#line 61
	D2ASSERT(hSkill);
#line 62
	D2ASSERT(SkillsGetType (hSkill) == SKILL_CHARGE);
	nCount = (int)SkillsGetNodeScratchE(hSkill);
	for (i = 0; i < nCount; i++)
	{
		nScreenX = 0;
		nScreenY = 0;
		if (--nFrameNow < 0)
			nFrameNow += 8;
		ptUnit->nAnimPos = (DWORD)(nFrameNow << 8);
		if (fPerspective)
		{
			D2GfxScaleProjectPointDepth(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), 96, &nScreenX, &nScreenY, 0);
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

	hSkill = UnitGetSkillThirdCached(ptUnit);
	hPath = ptUnit->ptPath;
#line 105
	D2ASSERT(hSkill);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptUnit->eType == UNIT_PLAYER && ptTarget && UnitTestPositionClear(ptUnit, ptTarget, 0))
		return SkillsSetModeAtTarget(ptUnit, ptTarget);
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(2376, ptUnit, 0, 0, 0);
	else if (ptUnit->eType == UNIT_MONSTER)
	{
		switch ((int)MonsterUnitGetTypeLocalIndex(ptUnit))
		{
		case 436:
			SoundInstCreateOrReuse(2220, ptUnit, 0, 0, 0);
			break;
		case 441:
			SoundInstCreateOrReuse(1749, ptUnit, 0, 0, 0);
			break;
		}
	}
	if (ptTarget && !StatsGetState(ptTarget, 54))
	{
		SkillsSetNodeScratchC(hSkill, ptTarget->eType);
		SkillsSetNodeScratchD(hSkill, ptTarget->dwId);
	}
	else
	{
		SkillsSetNodeScratchC(hSkill, 6);
		SkillsSetNodeScratchD(hSkill, 0);
	}
	SkillsSetNodeScratchF(hSkill, 7);
	if (ptUnit->eType == UNIT_PLAYER)
	{
		ptPlayerStats = (CHARSTATSTXT *)DataTblsGetCharStats(ptUnit->dwClassId);
#line 153
		D2ASSERT(ptPlayerStats);
		nSpeed = (int)ptPlayerStats->RunVelocity << 8;
	}
	else
	{
		dwClass = ptUnit->dwClassId;
		ptStats = (MONSTATS *)MonsterTblsGetStats(dwClass);
#line 160
		D2ASSERT(ptStats);
		nSpeed = ptStats->Run << 8;
		if (dwClass == 211)
			SkillsSetNodeScratchF(hSkill, 15);
		PathSetDistMax(hPath, 30);
	}
	nSpeed = StatsUnitGetValue(ptUnit, 67) * nSpeed / 100;
	nSpeed = (int)SkillsGetTypeParamOne(SKILL_CHARGE) * nSpeed / 100;
	PathSetVelocity(hPath, nSpeed);
	PathCompute(hPath, ptUnit);
	if (ptTarget)
		UnitTurnToFollowed(ptUnit, 1);
	SkillsSetNodeFlags(hSkill, 4097);
	SkillsSetNodeScratchE(hSkill, 0);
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

	hSkill = UnitGetSkillThirdCached(ptUnit);
	dwFlags = SkillsGetNodeFlags(hSkill);
	ptTarget = NULL;
	nTurns = (int)SkillsGetNodeScratchF(hSkill);
	nFrames = 15;
	if (ptUnit->eType == UNIT_PLAYER && ptUnit->bAnimEvent == 3)
	{
		UnitSndPlayHitSounds(ptUnit, ptUnit->dwMode, 0);
		return;
	}
	if (ptUnit->eType == UNIT_MONSTER)
	{
		switch ((int)MonsterUnitGetTypeLocalIndex(ptUnit))
		{
		case 211:
			if ((ptUnit->nSeqPos & 0xFFFFFF00) == 1280)
				UnitSndPlayHitSounds(ptUnit, ptUnit->dwMode, 1);
			break;
		case 441:
			if ((ptUnit->nSeqPos & 0xFFFFFF00) == 4096)
				SoundInstCreateOrReuse(2220, ptUnit, 0, 0, 0);
			break;
		}
	}
	if (ptUnit->eType == UNIT_MONSTER)
	{
		switch ((int)MonsterUnitGetTypeLocalIndex(ptUnit))
		{
		case 211:
			nFrames = 31;
			nTurns = 14;
			break;
		case 73:
			nFrames = 14;
			nTurns = 7;
			break;
		case 436:
			nFrames = 29;
			nTurns = 10;
			break;
		case 441:
			nFrames = 22;
			nTurns = 14;
			break;
		}
	}
	dwType = SkillsGetNodeScratchC(hSkill);
	dwId = SkillsGetNodeScratchD(hSkill);
	if (dwType != 6)
		ptTarget = UnitGetFromId(dwId, dwType);
	if (dwFlags & 1)
	{
		if (ptTarget && UnitTestPositionClear(ptUnit, ptTarget, 0))
		{
			SkillsSetNodeFlags(hSkill, 0);
			UnitSetAnimSequencePos(ptUnit, nTurns + 1);
			ptUnit->nAnimLength = nFrames << 8;
			return;
		}
		if (dwFlags & 2)
		{
			memset(&tFind, 0, sizeof(tFind));
			tFind.dwFlags = 3;
			tFind.hUnit = ptUnit;
			tFind.dwUnitId = dwId;
			tFind.nX = (int)D2CommonUnitGetX(ptUnit);
			tFind.nY = (int)D2CommonUnitGetY(ptUnit);
			tFind.nRange = 3;
			ptFound = SkillsFindNextTarget(&tFind);
			if (ptFound && UnitTestPositionClear(ptUnit, ptFound, 0))
			{
				SkillsSetNodeFlags(hSkill, 0);
				SkillsSetNodeScratchC(hSkill, ptFound->eType);
				SkillsSetNodeScratchD(hSkill, ptFound->dwId);
				return;
			}
			SkillsSetNodeFlags(hSkill, 0);
			if (ptUnit->eType != UNIT_MONSTER || MonsterUnitGetTypeLocalIndex(ptUnit) != 436 || MonsterUnitGetTypeLocalIndex(ptUnit) != 441)
				ptUnit->nAnimLength = 256;
			return;
		}
		if ((int)ptUnit->nSeqPos >> 8 >= nTurns)
		{
			UnitSetAnimSequencePos(ptUnit, 0);
			ptUnit->nAnimLength = nFrames << 8;
			SkillsSetNodeFlags(hSkill, 1);
		}
		ptUnit->dwFlags0 &= ~64u;
		nCount = (int)SkillsGetNodeScratchE(hSkill);
		if (nCount < 2)
			nCount++;
		SkillsSetNodeScratchE(hSkill, nCount);
		return;
	}
	SkillsSetNodeFlags(hSkill, 0);
	SkillsSetNodeScratchC(hSkill, 0);
	SkillsSetNodeScratchD(hSkill, 0);
	ptUnit->nAnimLength = (nFrames - ((int)ptUnit->nSeqPos >> 8)) << 8;
	if (!ptTarget)
	{
		memset(&tFind, 0, sizeof(tFind));
		tFind.hUnit = ptUnit;
		tFind.dwFlags = 3;
		tFind.dwUnitId = 0xFFFFFFFF;
		tFind.nX = (int)D2CommonUnitGetX(ptUnit);
		tFind.nY = (int)D2CommonUnitGetY(ptUnit);
		tFind.nRange = 3;
		ptTarget = SkillsFindNextTarget(&tFind);
		if (!ptTarget)
			return;
	}
	PathTurnToSquare(ptUnit->ptPath, (int)D2CommonUnitGetX(ptTarget), (int)D2CommonUnitGetY(ptTarget), 0);

	if (ptUnit->eType == UNIT_MONSTER && MonsterUnitGetTypeLocalIndex(ptUnit) == 73 && ptTarget)
	{
		MissileSpawnAtPosition(ptUnit, MISSILE_ICEEXPLODE, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 0);
	}
}

void __fastcall SkillsPalOnChargeEnd(UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD dwFlags;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, SKILL_CHARGE);
	dwFlags = SkillsGetNodeFlags(hSkill);
	if ((BYTE)dwFlags & 1)
		SkillsSetNodeFlags(hSkill, (dwFlags & ~1u) | 2);
	D2CommonStatsUnitSetActiveStateBit(ptUnit, 54, 0);
}

static BOOL __fastcall SkillsPalOnSacrificeStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(2389, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static void __fastcall SkillsPalOnSacrificeUse(UNIT *ptUnit, int nLevel)
{
	int nDir;
	int nDraw;
	int nX;
	int nY;

	ptUnit->dwFlags0 |= 64;
	if (!UnitFindPathTarget(ptUnit))
		return;
	if (PathGetVelocity(ptUnit->ptPath))
		nDir = UnitGetPathFlagByte(ptUnit) >> 3;
	else
		nDir = (int)SeedRand(&ptUnit->tSeed, 8);
	nDraw = (int)SeedRand(&ptUnit->tSeed, 3);
	nDir = ((nDir + 4) % 8 + nDraw - 1) & 7;
	{
		int anAroundX[8] = SKILLSPAL_AROUND_X;
		int anAroundY[8] = SKILLSPAL_AROUND_Y;
		nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
		nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
	}
	nDraw = (int)SeedRand(&ptUnit->tSeed, 3) + 18;
	MissileSpawnTowardsPosition(ptUnit, nDraw, nX, nY, 1);
}

static BOOL __fastcall SkillsPalOnVengeanceStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(2391, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsPalOnConversionStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(2391, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

void __fastcall SkillsPalOnBlessedHammerUse(UNIT *ptUnit, int nLevel)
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
#line 479
	D2ASSERT(hMissile);
	hPath = hMissile->ptPath;
	PathSetType(hPath, 14);
	PathCompute(hPath, hMissile);
}

void __fastcall SkillsPalOnFistOfTheHeavensUse(UNIT *ptUnit, int nLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptTarget;
	UNIT *ptMissile;

	SoundInstCreateOrReuse(2378, ptUnit, 0, 0, 0);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget)
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nX = (int)D2CommonUnitGetX(ptTarget);
	tCreate.nY = (int)D2CommonUnitGetY(ptTarget);
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 233;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (!ptMissile)
		return;
	MissileSetScratchFirst(ptMissile, ptTarget->eType);
	MissileSetScratchSecond(ptMissile, ptTarget->dwId);
}

static BOOL __fastcall SkillsPalOnSmiteStart(UNIT *ptUnit, int nLevel)
{
	if (ptUnit->eType == UNIT_PLAYER)
		SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, 5), ptUnit, 4, 0, 0);
	if (ptUnit->eType == UNIT_MONSTER)
	{
		if (ptUnit->dwClassId == 211)
			SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, 5), ptUnit, 6, 0, 0);
		if (ptUnit->dwClassId == 428)
			SoundInstCreateOrReuse(768, ptUnit, 0, 0, 0);
	}
	return TRUE;
}

BOOL __fastcall SkillsPalOnZealStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;
	DWORD dwSkill;
	int nMax;
	int nCount;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!hSkill)
		return FALSE;
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, 4, 4);
		if (!ptTarget)
		{
			SkillsSetNodeScratchC(hSkill, 0);
			return TRUE;
		}
	}

	PathTurnToSquare(ptUnit->ptPath, ((int)D2CommonUnitGetX(ptTarget)), ((int)D2CommonUnitGetY(ptTarget)), 0);
	dwSkill = D2CommonSkillsGetNodeType(hSkill);
	nMax = (int)SkillsGetTypeParamSix(dwSkill);
	nCount = (int)SkillsGetTypeParamFive(dwSkill) + nLevel - 1;
	if (nCount >= nMax)
		nCount = nMax;
	SkillsSetNodeScratchC(hSkill, nCount);
	SkillsSetNodeScratchD(hSkill, ptTarget->eType);
	SkillsSetNodeScratchE(hSkill, ptTarget->dwId);
	return TRUE;
}

void __fastcall SkillsPalOnZealUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	int nCount;
	DWORD dwType;
	UNIT *ptTarget;
	int nX;
	int nY;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	nCount = (int)SkillsGetNodeScratchC(hSkill);
	if (nCount <= 0)
		return;
	dwType = SkillsGetNodeScratchD(hSkill);
	ptTarget = UnitGetFromId(SkillsGetNodeScratchE(hSkill), dwType);
	if (!ptTarget)
	{
		ptTarget = SkillsFindNextUnitInRange(ptUnit, 0xFFFFFFFF, 4, 4);
		if (!ptTarget)
			return;
	}
	nCount--;
	SkillsSetNodeScratchC(hSkill, nCount);
	if (nCount <= 0)
		return;
	ptTarget = SkillsFindNextUnitInRange(ptUnit, ptTarget->dwId, 4, 4);
	if (!ptTarget)
		return;

	PathTurnToSquare(ptUnit->ptPath, ((int)D2CommonUnitGetX(ptTarget)), ((int)D2CommonUnitGetY(ptTarget)), 0);
	SkillsSetNodeScratchD(hSkill, ptTarget->eType);
	SkillsSetNodeScratchE(hSkill, ptTarget->dwId);
	SkillsSetMissileSlowerByPercent(ptUnit, (int)SkillsGetTypeParamTwo(SkillsGetType(hSkill)));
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
	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom || DungeonRoomIsTown(hRoom))
		return;
	nLevel = (int)SkillsCalcNodeLevel(ptUnit, SkillsFindByKeyAnyItem(ptUnit, 119), 1);
	nRadius = SkillsCalcParamOneByLevel(SKILL_SANCTUARY, nLevel);
	nSquare = nRadius * nRadius;
	nParam = (int)SkillsGetTypeParamOne(SKILL_SANCTUARY);
	dwDraw = SeedRand(&ptUnit->tSeed, 18) + 1;
	dwCount = (DWORD)(nSquare / (nParam * nParam)) / dwDraw;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 8193;
	tCreate.hSource = ptUnit;
	tCreate.dwMissile = 57;
	tCreate.nLevel = nLevel;
	for (i = 0; i < (int)dwCount; i++)
	{
		nDX = (nRadius * 2 ? (int)SeedRand(&ptUnit->tSeed, nRadius * 2) : 0) - nRadius;
		nDY = (nRadius * 2 ? (int)SeedRand(&ptUnit->tSeed, nRadius * 2) : 0) - nRadius;
		if (nDY * nDY + nDX * nDX < nSquare)
		{
			tCreate.nX = (int)D2CommonUnitGetX(ptUnit) + nDX + 2;
			tCreate.nY = (int)D2CommonUnitGetY(ptUnit) + nDY + 2;
			ptMissile = MissileSpawnFromArgs(&tCreate);
			if (ptMissile)
				PathSetFacingImmediate(ptMissile->ptPath, SeedRand(&ptUnit->tSeed, 64));
		}
	}
}
void __fastcall SkillsPalAssertPlayerOnCount(UNIT *hUnit)
{
	if (++sgnPal10139478 < 25)
		return;
	sgnPal10139478 = 0;
#line 725
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
}

void __fastcall SkillsPalOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_PALADIN_FIRST;
#line 831
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_PALADIN_SKILLS);
	if (!hSkill)
		return;
	if (sgatPaladinSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatPaladinSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	if (sgatPaladinSkills[nSkillId].pfnDo)
		sgatPaladinSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsPalOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{

	nSkillId -= SKILL_PALADIN_FIRST;
#line 859
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_PALADIN_SKILLS);
	if (sgatPaladinSkills[nSkillId].pfnStart && !sgatPaladinSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached(ptUnit, 0);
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
