#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UNIT\\Monster.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "D2Macros.h"

static UNIT *sghMonster96;

CMONAI * __fastcall MonsterCreateAi(void);
void __fastcall MonsterDestroyAi(CMONAI *ptAi);
void __fastcall MonsterCreateLight(UNIT *ptUnit);

static void __fastcall MonsterCreateByClass(UNIT *ptUnit, DWORD dwClass);
static DWORD __fastcall MonsterFindNeighbourFacing(UNIT *ptUnit, UNIT *ptOther, DWORD dwUnused3, DWORD dwUnused4);
void __fastcall MonsterChangeClass(UNIT *ptUnit, DWORD dwClass);
static void __fastcall MonsterSpawnExtraMissiles(UNIT *ptUnit, DWORD dwMissile, int nX, int nY);
static void __fastcall MonsterUpdateModeEnd(UNIT *ptUnit);
void __fastcall MonsterSpawnBleedMissiles(UNIT *ptUnit);
void __fastcall MonsterOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptParams);

static const int sganDirX[8] =
{
	0,
	-1,
	-2,
	-1,
	0,
	1,
	2,
	1,
};

static const int sganDirY[8] =
{
	2,
	1,
	0,
	-1,
	-2,
	-1,
	0,
	1,
};

static const MONMODECMD sgatModeCmd[30] =
{
	{ 2, 0 },
	{ 2, 0 },
	{ 16, 0 },
	{ 16, 0 },
	{ 7, 660 },
	{ 7, 660 },
	{ 3, 0 },
	{ 1, 0 },
	{ 0, 0 },
	{ 12, 0 },
	{ 4, 536 },
	{ 4, 536 },
	{ 8, 616 },
	{ 8, 616 },
	{ 9, 656 },
	{ 9, 656 },
	{ 5, 576 },
	{ 5, 576 },
	{ 6, 0 },
	{ 16, 0 },
	{ 13, 0 },
	{ 14, 0 },
	{ 14, 0 },
	{ 15, 0 },
	{ 15, 0 },
	{ 8, 0 },
	{ 10, 657 },
	{ 10, 657 },
	{ 11, 658 },
	{ 11, 658 },
};

MONMODEINFO sgatModeInfo[32] =
{
	{ 0, 2, 0 },
	{ 0, 0, 0 },
	{ 1, 0, 1 },
	{ 0, 1, 2 },
	{ 2, 1, 3 },
	{ 2, 1, 3 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 2, 0 },
	{ 0, 0, 0 },
	{ 0, 2, 0 },
	{ 1, 2, 2 },
	{ 2, 1, 2 },
	{ 1, 0, 1 },
	{ 1, 2, 0 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 1, 0, 4 },
	{ 1, 0, 4 },
	{ 2, 1, 3 },
	{ 1, 0, 4 },
	{ 1, 0, 4 },
	{ 1, 0, 4 },
	{ 0, 2, 0 },
	{ 1, 2, 0 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
	{ 0, 1, 2 },
};

#define MONMODEINFO_DEAD		16
#define MONMODEINFO_A1MOVE		20
#define MONMODEINFO_A2MOVE		21
#define MONMODEINFO_F3S4		22
#define MONMODEINFO_CMOVE		23
#define MONMODEINFO_S1MOVE		24
#define MONMODEINFO_S2MOVE		25
#define MONMODEINFO_S3MOVE		26
#define MONMODEINFO_S4MOVE		27

#define MONSTER_CLEAR(t) \
	memset(&(t), 0, sizeof(t))

#define MONSTER_STAND(ptUnit) \
	if ((ptUnit)->eType == UNIT_MONSTER && (ptUnit)->dwMode < 16 && (ptUnit)->dwMode != 0 \
		&& (ptUnit)->dwMode != 12) \
	{ \
		UnitTurnToFollowed((ptUnit), 0); \
		UnitModeSnapToSquare(ptUnit); \
		UnitSndChangeMode((ptUnit), 1); \
	}

DWORD __fastcall MonsterGetSkillStartSound(UNIT *ptUnit, DWORD dwClass, DWORD dwDefault, DWORD dwLevel)
{
	MonsterUnitGetTypeLocalIndex_82(ptUnit);
	if (dwClass == 183 && dwLevel == 170)
		return 1821;
	return dwDefault;
}

DWORD __fastcall MonsterSelectSkillOverlay(UNIT *ptUnit, DWORD dwClass, DWORD dwDefault, DWORD dwLevel)
{
	DWORD dwResult = dwDefault;

	if (MonsterUnitGetTypeLocalIndex_82(ptUnit) == 267 && dwClass == 167)
	{
		GfxUnitAddOverlay(ptUnit, 85, 2, 0, 0, 0, 0, 0);
		dwResult = 84;
	}
	else if (dwClass == 183 && dwLevel == 170)
		dwResult = 34;
	return dwResult;
}

CMONSTERDATA * __fastcall MonsterCreateData(WORD wFlags)
{
	CMONSTERDATA *ptMonData;

#line 80
	ptMonData = (CMONSTERDATA *)D2ALLOC2(sizeof(CMONSTERDATA));
	memset(ptMonData, 0, sizeof(CMONSTERDATA));
	ptMonData->wFlags = wFlags;
	ptMonData->ptUnique = MonUniqueCreateRecord();
	ptMonData->ptAi = MonsterCreateAi();
	return ptMonData;
}

void __fastcall MonsterDestroyData(CMONSTERDATA *ptMonData)
{
	MonUniqueDestroyRecord(ptMonData->ptUnique);
	MonsterDestroyAi(ptMonData->ptAi);
#line 99
	D2FREE2(ptMonData);
}

const WORD * __fastcall MonsterGetName(CMONSTERDATA *ptMonData)
{
	return ptMonData->wszName;
}

void __fastcall MonsterSetName(CMONSTERDATA *ptMonData, const WORD *pwszName)
{
	int nLength;
	WORD *pwszDest;

	pwszDest = ptMonData->wszName;
	nLength = Unicode::strlen(pwszName);
	if (nLength >= 100)
		nLength = 99;
	Unicode::strncpy(pwszDest, pwszName, nLength);
	pwszDest[nLength] = 0;
}

CMONUNIQUE * __fastcall MonsterGetUnique(CMONSTERDATA *ptMonData)
{
	return ptMonData->ptUnique;
}

CMONAI * __fastcall MonsterGetAi(CMONSTERDATA *ptMonData)
{
	return ptMonData->ptAi;
}

BOOL __fastcall MonsterTestDataFlag(CMONSTERDATA *ptMonData, WORD wMask)
{
	if ((WORD)(ptMonData->wFlags & wMask))
		return 1;
	return 0;
}

void __fastcall MonsterSetDataFlag(CMONSTERDATA *ptMonData, DWORD dwMask, BOOL fSet)
{
	if (fSet)
		ptMonData->wFlags |= (WORD)dwMask;
	else
		ptMonData->wFlags &= (WORD)~dwMask;
}

CMONAI * __fastcall MonsterCreateAi(void)
{
	CMONAI *ptAi;

#line 170
	ptAi = (CMONAI *)D2ALLOC2(sizeof(CMONAI));
	memset(ptAi, 0, sizeof(CMONAI));
	return ptAi;
}

void __fastcall MonsterDestroyAi(CMONAI *ptAi)
{
#line 178
	D2FREE2(ptAi);
}

int * __fastcall MonsterGetAiWaitCounter(CMONAI *ptAi)
{
	return &ptAi->nWaitCounter;
}

DWORD __fastcall MonsterReturnArgument(DWORD dwArg1)
{
	return dwArg1;
}

DWORD * __fastcall MonsterGetAiIdSlot(CMONAI *ptAi)
{
	return &ptAi->dwPlayerId;
}

DWORD * __fastcall MonsterGetAiDoneFlag(CMONAI *ptAi)
{
	return &ptAi->field_04;
}

void __fastcall MonsterCreateLight(UNIT *ptUnit)
{
	MONSTATS *ptMonStats;
	BYTE bLight;
	DWORD dwLight;

	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId);
	bLight = MonsterUnitGetBestSlotRank_95y(ptUnit);
	if (bLight < ptMonStats->Light)
		bLight = ptMonStats->Light;
	if (DungeonRoomGetLevelId_r3(UnitGetPathRoom_018(ptUnit)) == 8 && QuestsGetState(0, 1) && !(ptUnit->dwFlags0 & CUNITFLAG_CLIENTID) && ptMonStats->bAlign != 1 && ptMonStats->bAlign != 2)
		bLight = 3;
	else if (!bLight)
		return;
	dwLight = (DWORD)DLightMapCreateLight(ptUnit, 0, bLight, 255, ptMonStats->LightR, ptMonStats->LightG, ptMonStats->LightB);
	if (ptUnit->field_84)
		UnitDestroyLight(ptUnit);
	ptUnit->field_84 = dwLight;
	UnitSetLightRadius(ptUnit, bLight);
}

static DWORD MonsterGetLowFlags(CMONSTERDATA *ptMonData)
{
	if (!ptMonData)
		return 0;
	return (BYTE)ptMonData->wFlags;
}

BOOL __fastcall MonsterIsChampion(UNIT *ptUnit)
{
	CMONSTERDATA *ptMonData;

	ptMonData = CMonsterData(ptUnit);
	if (!ptMonData)
		return FALSE;
	return (MonsterGetLowFlags(ptMonData) >> 2) & 1;
}

BOOL __fastcall MonsterIsUnique(UNIT *ptUnit)
{
	CMONSTERDATA *ptMonData;

	ptMonData = CMonsterData(ptUnit);
	if (!ptMonData)
		return FALSE;
	return MonsterGetLowFlags(ptMonData) & 1;
}

BOOL __fastcall MonsterIsMinion(UNIT *ptUnit)
{
	CMONSTERDATA *ptMonData;

	ptMonData = CMonsterData(ptUnit);
	if (!ptMonData)
		return FALSE;
	return (MonsterGetLowFlags(ptMonData) >> 1) & 1;
}

BOOL __fastcall MonsterIsSuperUnique(UNIT *ptUnit)
{
	CMONSTERDATA *ptMonData;
	WORD *pwName;

	ptMonData = CMonsterData(ptUnit);
	if (ptMonData && ptMonData->ptUnique)
	{
		pwName = MonUniqueGetNameNumber(ptMonData->ptUnique);
		if (pwName && *pwName >= 65493)
			return TRUE;
	}
	return FALSE;
}

void __fastcall MonsterCreate(UNIT *ptUnit, DWORD hRoom, int nX, int nY, DWORD dwClass, DWORD dwMode)
{
	MONSTATS *ptMonStats;
	int nDifficultyLevel;
	PATH *hPath;
	int nSkillBonus;
	int i;
	BYTE bDir;
	DWORD dwBase;

	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(dwClass);
	nDifficultyLevel = GameGetDifficulty();
#line 474
	D2ASSERT(nDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	StatsUnitAllocStats_6bb(ptUnit, 0);
	StatsUnitSetValue_wz(ptUnit, 12, ptMonStats->Level[nDifficultyLevel]);
	StatsUnitSetValue_wz(ptUnit, 68, 100);
	StatsUnitSetValue_wz(ptUnit, 67, 75);
	StatsUnitSetValue_wz(ptUnit, 69, 100);
	StatsUnitSetValue_wz(ptUnit, 7, 25600);
	StatsUnitSetValue_wz(ptUnit, 6, 25600);
	PathCreate_2f(0, hRoom, nX, nY, ptUnit, 1);
	hPath = ptUnit->ptPath;
	PathSetVelocity_t8(hPath, ptMonStats->nVelocity << 8);
	if (!ptUnit->ptInventory)
	{
		if (ptMonStats->bInteract || dwClass == 291 || dwClass == 357)
			ptUnit->ptInventory = INVENTORYCreate_89c(0, ptUnit->dwId, ptUnit->eType, ptUnit->dwClassId, 0);
	}
	UnitSetMode_00z(ptUnit, dwMode);
	ptUnit->nAnimPos = ptUnit->nAnimLength ? SeedRand_0fv(&ptUnit->tSeed, ptUnit->nAnimLength) : 0;

	if (ptMonStats->IsSel)
		ptUnit->dwFlags0 |= CUNITFLAG_02;
	else
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
	if (!ptMonStats->Shadow)
		ptUnit->dwFlags0 |= CUNITFLAG_20;
	else
		ptUnit->dwFlags0 &= ~CUNITFLAG_20;
	ptUnit->dwFlags0 |= 8;
	if (!ptMonStats->bIsAtt)
		ptUnit->dwFlags0 &= ~CUNITFLAG_04;
	else
		ptUnit->dwFlags0 |= CUNITFLAG_04;
	if (!ptUnit->uTypeData)
		ptUnit->uTypeData = (DWORD)MonsterCreateData(0);
	MonsterCreateByClass(ptUnit, dwClass);
	MonsterCreateLight(ptUnit);
	ptUnit->field_c8 = (SKILLHEAD *)SkillsAllocNode_baz(0);
	MonUniqueApplyMods(ptUnit);
	nSkillBonus = ((DIFFICULTYLEVELSTXT *)DataTblsGetDifficultyLevel_u0n(nDifficultyLevel))->MonsterSkillBonus;
	for (i = 0; i < 5; i++)
	{
		if ((&ptMonStats->Skill1)[i])
			SkillsSetSkillLevel_4dz(ptUnit, (&ptMonStats->Skill1)[i], (&ptMonStats->Skill1Lvl)[i] + nSkillBonus, 1);
	}
	if (dwClass == 243)
	{
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_DIABPRISON, 1, 1);
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_PRIMEFIREWALL, nSkillBonus + 8, 1);
	}
	MonsterUnitApplyChartEffects_ud(ptUnit);
	if (ptMonStats->bIsNPC)
		return;
	bDir = 0;
	dwBase = MonsterUnitGetTypeLocalIndex_82(ptUnit);
	if (ptMonStats->bModeW)
		bDir = (BYTE)SeedRand_0fv(&ptUnit->tSeed, 64);
	if (dwBase == 96)
		bDir = 7;
	else if (dwBase == 301)
		bDir = (BYTE)CritterFindInNearRooms(ptUnit, 0, 0, MonsterFindNeighbourFacing);
	if (dwClass == 351)
		bDir = 24;
	else if (dwClass == 352)
		bDir = 0;
	else if (dwClass == 353)
		bDir = 40;
	else if (dwClass == 357 || dwClass == 344)
		bDir = 0;
	PathSetFacingImmediate_xt(hPath, bDir);
}

static void __fastcall MonsterCreateByClass(UNIT *ptUnit, DWORD dwClass)
{
	UNIT *ptPlayer;
	BYTE bDir;
	PATH *hPath;

	switch (dwClass)
	{
	case 331:
		ptPlayer = UnitGetPlayer();
		if (ptPlayer)
		{
			UnitSetTarget_xc(ptUnit, ptPlayer);
			UnitTurnToFollowed(ptUnit, 0);
		}
		break;
	case 157:
	case 158:
	case 319:
		PathSetCollisionPatternByUnit_aka(ptUnit, 3);
		PathSetCollisionTestMask_4rx(ptUnit->ptPath, 0);
		break;
	case 150:
		sghMonster96 = ptUnit;
		break;
	case 344:
		bDir = (BYTE)SeedRand_0fv(&UnitGetPlayer()->tSeed, 64);
		hPath = ptUnit->ptPath;
		PathSetFacingFree_279(hPath, 1);
		PathSetFacingImmediate_xt(hPath, bDir);
		PathSetFacingFree_279(hPath, 0);
		break;
	case 363:
		StatsUnitSetValue_wz(ptUnit, 67, 200);
		break;
	}
}

static DWORD __fastcall MonsterFindNeighbourFacing(UNIT *ptUnit, UNIT *ptOther, DWORD dwUnused3, DWORD dwUnused4)
{
	BYTE abTurn[8];
	BYTE bDir;
	BYTE bTurned;
	int nDX;
	int nDY;
	DWORD dwX;
	DWORD dwY;

	if (!(ptOther->eType != UNIT_MONSTER)) {
		if (MonsterUnitGetTypeLocalIndex_82(ptOther) != 298)
			return 0;
		if ((int)UnitGetProximityMetric_1g1(ptUnit, ptOther) > 1)
			return 0;
		bDir = PathGetFacing_hcb(ptOther->ptPath);
		abTurn[0] = 6;
		abTurn[1] = 7;
		abTurn[2] = 0;
		abTurn[3] = 1;
		abTurn[4] = 2;
		abTurn[5] = 3;
		abTurn[6] = 4;
		abTurn[7] = 5;
		bTurned = abTurn[MonsterRegionLookupTableB_fkx1(bDir)];
		MonsterRegionGetOffsetPair_76(bTurned, &nDX, &nDY);
		dwX = UnitGetX_ypi(ptOther) + nDX * 3;
		dwY = UnitGetY_a1(ptOther) + nDY * 3;
		if (dwX == UnitGetX_ypi(ptUnit) && dwY == UnitGetY_a1(ptUnit))
			return bDir; }
	return 0;
}

void __fastcall MonsterDestroy(UNIT *ptUnit)
{
	GfxDestroyUnitInfo(ptUnit);
	UnitDestroyInventoryItems(ptUnit, TRUE);
	INVENTORYDestroy_25i(ptUnit->ptInventory);
	ptUnit->ptInventory = 0;
	if (ghAct)
	{
		PathClearIfExists_8s6(ptUnit);
		UnitRoomRemoveUnit_8ei(ptUnit);
		UnitDestroyLight(ptUnit);
	}
	PathFreePool_rg(0, ptUnit->ptPath);
	StatsUnitFreeStats_fyl(ptUnit);
	SkillsFreeList_1le(ptUnit);
	MonsterDestroyData(CMonsterData(ptUnit));
}

void __fastcall MonsterChangeClass(UNIT *ptUnit, DWORD dwClass)
{
	MONSTATS *ptMonStats;
	PATH *hPath;
	int i;
	BYTE bDir;
	DWORD dwRunCount;
	DWORD dwRunIndex;
	DWORD dwValue;

	GfxDestroyUnitInfo(ptUnit);
	UnitDestroyInventoryItems(ptUnit, FALSE);
	INVENTORYDestroy_25i(ptUnit->ptInventory);
	ptUnit->ptInventory = 0;
	UnitDestroyLight(ptUnit);
	StatsUnitFreeStats_fyl(ptUnit);
	SkillsFreeList_1le(ptUnit);
	MonsterDestroyData(CMonsterData(ptUnit));
	ptUnit->field_8c = 0;
	ptUnit->dwClassId = dwClass;
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(dwClass);
	hPath = ptUnit->ptPath;
	PathSetVelocity_t8(hPath, ptMonStats->nVelocity << 8);
	PathRestoreCollisionMask_gve(ptUnit, 0);
	if (ptMonStats->bInteract && !ptUnit->ptInventory)
		ptUnit->ptInventory = INVENTORYCreate_89c(0, ptUnit->dwId, ptUnit->eType, ptUnit->dwClassId, 0);
	StatsUnitAllocStats_6bb(ptUnit, 0);
	StatsUnitSetValue_wz(ptUnit, 68, 100);
	StatsUnitSetValue_wz(ptUnit, 67, 100);
	StatsUnitSetValue_wz(ptUnit, 69, 100);
	UnitSetMode_00z(ptUnit, 1);
	ptUnit->nAnimPos = ptUnit->nAnimLength ? SeedRand_0fv(&ptUnit->tSeed, ptUnit->nAnimLength) : 0;
	if (ptMonStats->IsSel)
		ptUnit->dwFlags0 |= CUNITFLAG_02;
	else
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
	ptUnit->dwFlags &= 0xFFFBFFFF;
	if (!ptMonStats->Shadow)
		ptUnit->dwFlags0 |= CUNITFLAG_20;
	else
		ptUnit->dwFlags0 &= ~CUNITFLAG_20;
	ptUnit->dwFlags0 |= 8;
	if (!ptMonStats->bIsAtt)
		ptUnit->dwFlags0 &= ~CUNITFLAG_04;
	else
		ptUnit->dwFlags0 |= CUNITFLAG_04;
	ptUnit->uTypeData = (DWORD)MonsterCreateData(0);
	MonsterCreateByClass(ptUnit, dwClass);
	MonsterCreateLight(ptUnit);
	MonUniqueApplyMods(ptUnit);
	ptUnit->field_c8 = (SKILLHEAD *)SkillsAllocNode_baz(0);
	for (i = 0; i < 5; i++)
	{
		if ((&ptMonStats->Skill1)[i])
			SkillsSetSkillLevel_4dz(ptUnit, (&ptMonStats->Skill1)[i], (&ptMonStats->Skill1Lvl)[i], 1);
	}
	if (dwClass == 243)
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_DIABPRISON, 1, 1);
	if (!ptMonStats->bIsNPC)
	{
		bDir = (BYTE)SeedRand_0fv(&ptUnit->tSeed, 64);
		PathSetFacingImmediate_xt(hPath, bDir);
	}
	UnitInitGFX(ptUnit);
	i = MonsterTblsGetRun_iy(ptUnit->dwClassId, &dwRunCount, &dwRunIndex);
	dwValue = i + dwRunIndex + 2;
	switch (ptUnit->dwClassId)
	{
	case 156:
	case 211:
	case 242:
	case 243:
		switch (GameGetDifficulty())
		{
		case 0:
			dwValue = 2;
			break;
		case 1:
			dwValue = 3;
			break;
		case 2:
			dwValue = 4;
			break;
		}
		break;
	}
	UnitSetFirstShift(ptUnit, dwValue);
	UnitSetShift(ptUnit, dwValue);
}

DWORD __fastcall MonsterUpdateFrameCounter(UNIT *hUnit, const MONMODEINFO *ptInfo)
{
	UNITMODEARGS tArgs;
	DWORD dwResult;

#line 997
	D2ASSERT(hUnit);
	if (MonsterUnitGetTypeLocalIndex_82(hUnit) == 278 && hUnit->dwMode == 0 && UnitTestAnimComplete_msu(hUnit))
	{
		MONSTER_CLEAR(tArgs);
		MonsterOnMode(9, hUnit, &tArgs);
	}
	dwResult = 0;
	switch (ptInfo->dwAnimType)
	{
	case 1:
		dwResult = UnitTestAnimComplete_msu(hUnit);
		if (!dwResult)
			UnitStepAnimState_cki(hUnit);
		break;
	case 2:
		if (UnitTestAnimComplete_msu(hUnit))
		{
			hUnit->nAnimRate = 0;
			hUnit->nAnimPos = hUnit->nAnimLength - 256;
			if (hUnit->dwMode == 0)
				hUnit->dwFlags0 |= CUNITFLAG_20;
		}
		else
			UnitStepAnimState_cki(hUnit);
		break;
	case 0:
		UnitStepAnimState_cki(hUnit);
		break;
	case 3:
		hUnit->nAnimPos = 256;
		hUnit->nAnimRate = 0;
		break;
	}
	return dwResult;
}

static const MONMODEINFO *MonsterGetModeInfo(UNIT *ptUnit)
{
	MONSTATS *ptMonStats;

	if (ptUnit->eType != UNIT_MONSTER)
		return NULL;
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId);
	if (!ptMonStats)
		return NULL;
	if ((int)ptUnit->dwMode >= 16)
		return NULL;
	if (ptUnit->dwClassId == 243 && ptUnit->dwMode == 11)
		return &sgatModeInfo[MONMODEINFO_F3S4];
	else if (ptUnit->dwMode == 4)
	{
		if (ptMonStats->A1Move)
			return &sgatModeInfo[MONMODEINFO_A1MOVE];
	}
	else if (ptUnit->dwMode == 5)
	{
		if (ptMonStats->A2Move)
			return &sgatModeInfo[MONMODEINFO_A2MOVE];
	}
	else if (ptUnit->dwMode == 8)
	{
		if (ptMonStats->S1Move)
			return &sgatModeInfo[MONMODEINFO_S1MOVE];
	}
	else if (ptUnit->dwMode == 9)
	{
		if (ptMonStats->S2Move)
			return &sgatModeInfo[MONMODEINFO_S2MOVE];
	}
	else if (ptUnit->dwMode == 10)
	{
		if (ptMonStats->S3Move)
			return &sgatModeInfo[MONMODEINFO_S3MOVE];
	}
	else if (ptUnit->dwMode == 11)
	{
		if (ptMonStats->S4Move)
			return &sgatModeInfo[MONMODEINFO_S4MOVE];
	}
	else if (ptUnit->dwMode == 7)
	{
		if (ptMonStats->bCMove)
			return &sgatModeInfo[MONMODEINFO_CMOVE];
	}
	else if (ptUnit->dwMode == 0)
	{
		if (MonsterUtilTestModeMove_b2f(0, ptUnit, 0))
			return &sgatModeInfo[MONMODEINFO_DEAD];
	}
	return &sgatModeInfo[ptUnit->dwMode];
}

static inline void MonsterUpdateSkill(UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD dwFlags;
	BOOL fMore;
	DWORD dwFrame;
	DWORD dwSkill;
	int nFrame;

	if (ptUnit->eType == UNIT_MONSTER)
	{
		hSkill = UnitGetSkillThirdCached_ej(ptUnit);
		if (hSkill)
		{
			dwFlags = SkillsGetNodeFlags_65h(hSkill);
			fMore = TRUE;
			if ((dwFlags & 1) && UnitModeUpdateWalkStep(ptUnit))
			{
				SkillsSetNodeFlags_w1(hSkill, dwFlags | 2);
				SkillsOnSelectedSkillUse(ptUnit);
				fMore = FALSE;
			}
			dwFrame = ptUnit->bAnimEvent;
			if (dwFrame == 4 || (fMore && !(ptUnit->dwFlags0 & 64) && (dwFrame == 1 || dwFrame == 2 || dwFrame == 3)))
				SkillsOnSelectedSkillUse(ptUnit);
			else
			{
				dwSkill = SkillsGetNodeType_6k(hSkill);
				if (dwSkill == 178)
				{
					SkillsOnSelectedSkillUse(ptUnit);
					if ((int)(ptUnit->nAnimPos & 0xFFFFFF00) >= 3072)
						ptUnit->nAnimPos = 2048;
				}
				else if (dwSkill == 193)
				{
					nFrame = ptUnit->nAnimPos >> 8;
					if (StatsGetState_yq(ptUnit, 12))
					{
						if (nFrame > 9)
							SkillsOnSelectedSkillUse(ptUnit);
						if (nFrame >= 15)
							ptUnit->nAnimPos = (SeedRand_0fv(&ptUnit->tSeed, 4) + 11) << 8;
					}
				}
			}
		}
	}
}

static inline void MonsterFireMissile(UNIT *ptUnit)
{
	CMISSILEARGS tMissile;
	UNIT *ptTarget;
	PATH *hPath;
	BOOL fAimed;
	DWORD dwMissile;

	if (ptUnit->eType == UNIT_MONSTER)
	{
		dwMissile = MonsterRegionGetMissileField_do(ptUnit, 1);
		if (dwMissile != 65535)
		{
			MONSTER_CLEAR(tMissile);
			tMissile.dwFlags = 32;
			if ((int)dwMissile >= 63 && (int)dwMissile <= 66)
			{
				tMissile.dwFlags = 52;
				tMissile.nVelocity = 2;
			}
			tMissile.hSource = ptUnit;
			tMissile.hSpawnLocation = ptUnit;
			tMissile.dwMissile = dwMissile;
			tMissile.nLevel = 1;
			fAimed = TRUE;
			ptTarget = UnitFindPathTarget(ptUnit);
			if (!ptTarget)
			{
				hPath = ptUnit->ptPath;
				if (!hPath)
					fAimed = FALSE;
				else
				{
					tMissile.nDX = PathGetTargetX_lcRaw((DWORD)hPath);
					tMissile.nDY = PathGetTargetY_ojRaw((DWORD)hPath);
				}
			}
			else
			{
				tMissile.nDX = UnitGetX_ypi(ptTarget);
				tMissile.nDY = UnitGetY_a1(ptTarget);
			}
			if (fAimed)
			{
				if (dwMissile != 238 && dwMissile != 239)
					MissileSpawnFromArgs(&tMissile);
				else if (ptTarget)
				{ DWORD dwAimY; DWORD dwAimX;
					SkillsGetAimPosition(ptUnit, &dwAimX, &dwAimY);
					MissileSpawnWithParticles(ptUnit, dwMissile, dwAimX, dwAimY, 1, 0);
				}
				MonsterSpawnExtraMissiles(ptUnit, dwMissile, tMissile.nDX, tMissile.nDY);
			}
		}
	}
}

void __fastcall MonsterUpdate(UNIT *ptUnit)
{
	MONSTATS *ptMonStats;
	const MONMODEINFO *ptInfo;
	DWORD dwMode;
	BOOL fDone;
	CMONSTERDATA *ptMonData;
	PATH *hPath;

	UNIT *ptTarget;
	UNIT *ptPlayer;
	DWORD dwX;
	DWORD dwY;
	DWORD dwCounted;
	BOOL fEnd;

	D2SEED *ptSeed;

	if (!ptUnit || ptUnit->eType != UNIT_MONSTER)
		return;
	if (StatsGetState_yq(ptUnit, 1) && !UnitIsDead(ptUnit))
		return;
	dwMode = ptUnit->dwMode;
	if ((int)dwMode >= 16)
		return;
	ptInfo = MonsterGetModeInfo(ptUnit);
	if (!ptInfo)
		return;
	MonsterUpdateSkill(ptUnit);
	fDone = FALSE;
	switch (ptInfo->dwMoveType)
	{
	case 1:
		fDone = UnitModeUpdateWalkStep(ptUnit);
		break;
	}
	if (dwMode == 1)
	{
		ptMonData = CMonsterData(ptUnit);
		if (ptMonData && !((BYTE)ptMonData->wFlags & 8))
		{
			hPath = ptUnit->ptPath;
			if (hPath && PathGetTarget_kx6(hPath))
			{ DWORD eTOU; DWORD dwId;
				PathGetTargetSnapshot_87(hPath, &eTOU, &dwId);
				ptTarget = UnitGetFromId(dwId, eTOU);
				PathSetTarget_ec(hPath, ptTarget);
				if (ptTarget)
					PathUnitPeriodicRecalc_o9r(ptUnit);
			}
			else
				PathUnitPeriodicRecalc_o9r(ptUnit);
		}
	}
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId);
	if (!ptMonStats)
		return;
	if (ptMonStats->bInteract && !ptMonStats->bIsCritter && ptUnit->dwMode == 1 && !(ptUnit->dwFlags0 & 512))
	{
		ptPlayer = UnitGetPlayer();
		ptSeed = NULL;
		if (ptPlayer && UnitCalcEdgeDistance_hwn(ptUnit, ptPlayer) < 7)
		{
			ptSeed = (D2SEED *)&ptUnit->tSeed;
		}
		if (ptSeed && SeedRand_0fv(ptSeed, 100) < 10)
		{
			hPath = ptUnit->ptPath;
			if (hPath)
			{

				PathTurnToSquare_rsj(hPath, UnitGetX_ypi(ptPlayer), UnitGetY_a1(ptPlayer), 0);
			}
		}
	}
	dwCounted = MonsterUpdateFrameCounter(ptUnit, ptInfo);
	fEnd = FALSE;
	switch (ptInfo->dwEndType)
	{
	case 1:
		fEnd = fDone;
		break;
	case 2:
	case 3:
		fEnd = dwCounted;
		break;
	case 4:
		if (fDone && UnitTestAnimComplete_msu(ptUnit))
			fEnd = TRUE;
		break;
	}
	MonsterFireMissile(ptUnit);
	MonUniqueRunModsAtFrame(ptUnit);
	if (ptUnit->ptPath)
		PathStepFacing_89(ptUnit->ptPath);
	if (fEnd)
		MonsterUpdateModeEnd(ptUnit);
	if (StatsUnitTestHasAction_x0(ptUnit))
		SkillsUpdateActiveStates(ptUnit);
	UnitSndUpdateModeSounds(ptUnit);
	UnitSndUpdateFootsteps(ptUnit);
}

static void __fastcall MonsterSpawnExtraMissiles(UNIT *ptUnit, DWORD dwMissile, int nX, int nY)
{
	D2SEED tSeed;
	MONSTATS *ptMonStats;
	int nStepX;
	int nStepY;
	int nCount;

	if (MonsterUnitGetTypeLocalIndex_82(ptUnit) != 63)
		return;
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId);
	if (!ptMonStats)
		return;
	nStepX = 5;
	nStepY = 5;
	SeedInit_99f(&tSeed);
	SeedSet_zey(&tSeed, 1397049683);
	tSeed.dwHigh = ptUnit->dwId;
	for (nCount = ptMonStats->AIParam[2]; nCount > 0; nCount--)
	{
		if (SeedNext_c45(&tSeed) & 1)
			nStepX = -nStepX;
		if (SeedNext_c45(&tSeed) & 1)
			nStepY = -nStepY;
		MissileSpawnTowardsPosition(ptUnit, dwMissile, nX + nStepX, nY + nStepY, 1);
	}
}

static void __fastcall MonsterUpdateModeEnd(UNIT *ptUnit)
{
	DWORD dwBase;
	PATH *hPath;
	MONSTATS *ptMonStats;

	if (ptUnit && ptUnit->eType == UNIT_MONSTER && ptUnit->dwMode < 16)
	{
		dwBase = MonsterUnitGetTypeLocalIndex_82(ptUnit);
		if (ptUnit->dwMode == 13 && dwBase != 78)
		{
			hPath = ptUnit->ptPath;
			if (!hPath)
				return;
			StepSnapToSquare_hkk(hPath);
			PathSetMoving_cdc(hPath, 0);
			PathRestoreType_0yu(hPath);
			UnitSndChangeMode(ptUnit, 3);
			return;
		}
		if (UnitFindPathTarget(ptUnit))
			UnitTurnToFollowed(ptUnit, 0);
		ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(dwBase);
		if (!ptMonStats)
			return;
		if (ptMonStats->SplClientEnd)
		{
			switch (ptUnit->dwMode)
			{
			case 8:
				if (dwBase == 110)
					return;
			case 4:
			case 9:
				if (dwBase == 403 || dwBase == 404)
				{
					UnitSndChangeMode(ptUnit, 8);
					UnitInitModeAnim_4tz(ptUnit);
					return;
				}
				break;
			case 10:
				if (dwBase == 136)
				{
					UnitSndChangeMode(ptUnit, 11);
					UnitInitModeAnim_4tz(ptUnit);
					return;
				}
				break;
			case 11:
				if (dwBase == 136)
					return;
				break;
			case 2:
				if (dwBase != 231 && dwBase != 118)
					break;
				return;
			case 5:
				if (dwBase == 403 || dwBase == 404)
				{
					UnitSndChangeMode(ptUnit, 8);
					UnitInitModeAnim_4tz(ptUnit);
					return;
				}
				break;
			case 14:
				if (dwBase == 247)
					return;
				break;
			case 12:
				if (dwBase == 284)
					return;
				break;
			}
		}
		if (ptUnit->nKeptCmd)
			return;
		MONSTER_STAND(ptUnit);
	}
}

void __fastcall MonsterSpawnBleedMissiles(UNIT *ptUnit)
{
	int i;
	int nCount;
	int nValue;
	MONSTATS *ptMonStats;
	DWORD dwStart;
	DWORD dwDir;
	DWORD dwLast;
	DWORD hRoom;
	int nX;
	int nY;
	DWORD dwRange;
	DWORD dwDrawn;
	DWORD dwFacing;
	DWORD dwClass;
	DWORD *ptSeed;

	ptSeed = &ptUnit->tSeed;
	nCount = 1;
	nValue = (int)StatsGetTotalValue_1vv(ptUnit, 140);
	if (nValue)
		nCount = nValue;
	for (i = 0; i < nCount; i++)
	{
		dwClass = ptUnit->dwClassId;
		ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(dwClass);
		if (!ptMonStats->Bleed)
			continue;
		if (PathGetVelocity_kho(ptUnit->ptPath))
		{
			dwFacing = UnitGetPathFlagByte_an(ptUnit) >> 3;
			dwStart = SeedRand_0fv(ptSeed, 7) + dwFacing - 3;
		}
		else
			dwStart = SeedNext_c45(ptSeed);
		dwStart &= 7;
		hRoom = UnitGetPathRoom_018(ptUnit);
		dwDir = dwStart;
		dwLast = (dwStart - 1) & 7;
		if (dwDir == dwLast)
			return;
		while (1)
		{
			nX = UnitGetX_ypi(ptUnit) + sganDirX[dwDir];
			nY = UnitGetY_a1(ptUnit) + sganDirY[dwDir];
			if (!CollisnTestPoint_gu6(hRoom, nX, nY, 1))
				break;
			dwDir = (dwDir + 1) & 7;
			if (dwDir == dwLast)
				return;
		}
		dwRange = ptMonStats->Bleed * 2;
		if (dwRange)
			dwDrawn = SeedRand_0fv(ptSeed, dwRange);
		else
			dwDrawn = 0;
		MissileSpawnTowardsPosition(ptUnit, dwDrawn + 18, nX, nY, 1);
	}
}

static int MonsterModeTestMove(MONSTATS *ptMonStats, DWORD dwMode)
{
	DWORD dwOffset = sgatModeCmd[dwMode].dwMoveOffset;

	if (!dwOffset)
		return 0;
	return ((BYTE *)ptMonStats)[dwOffset];
}

static __inline void MonsterSpawnIceBreak(UNIT *ptUnit, MONSTATS *ptMonStats)
{
	CMISSILEARGS tMissile;

	MONSTER_CLEAR(tMissile);
	tMissile.dwFlags = 8224;
	tMissile.hSource = ptUnit;
	tMissile.dwMissile = ptMonStats->Height + 271;
	tMissile.hSpawnLocation = ptUnit;
	tMissile.nLevel = 1;
	MissileSpawnFromArgs(&tMissile);
	tMissile.dwMissile = 275;
	MissileSpawnFromArgs(&tMissile);
}

#define MONSTER_SKILL(ptUnit, ptParams) \
	{ \
		dwSkill = (ptParams)->field_00; \
		hSkill = SkillsFindByKey_ij(ptUnit, dwSkill); \
		UnitSetSkillThirdCached_zz(ptUnit, hSkill); \
		dwSkillMode = SkillsGetNodeModeIfAny_gyl(ptUnit, hSkill); \
		if (dwSkillMode == 14) \
		{ \
			DWORD dwSequence, dwFrameMode, dwOut2, dwOut3, dwOut4; \
			int nFrames, i; \
			dwSequence = OverlayTblsGetAnimSequence_bt0(ptUnit); \
			nFrames = (int)SequenceGetLengthFixed_x7(ptUnit) >> 8; \
			for (i = 0; i < nFrames; i++) \
			{ \
				TokTblsGetFrameData_eu(dwSequence, i << 8, &dwFrameMode, &dwOut2, \
					&dwOut3, \
					&dwOut4); \
				(ptUnit)->dwMode = dwFrameMode; \
				GfxUnitLoadSet((ptUnit), 0); \
			} \
		} \
		UnitSndChangeMode((ptUnit), dwSkillMode); \
		SkillsSetSkillLevel_4dz(ptUnit, dwSkill, (ptParams)->field_10, 0); \
	}

void __fastcall MonsterOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptParams)
{
	UNITMODEARGS tArgs;
	PATH *hPath;
	BOOL fParams;
	MONSTATS *ptMonStats;
	DWORD dwBase;
	CMONSTERDATA *ptMonData;
	DWORD dwTarget;
	UNIT *ptPlayer;
	UNIT *ptNew;
	DWORD dwClass;
	BOOL fSound;
	BOOL fMove;
	DWORD dwSkill;
	DWORD hSkill;
	DWORD dwSkillMode;
	DWORD hList;
	int nDelta;
	DWORD nX;
	DWORD nY;

	hPath = ptUnit->ptPath;
	if (ptUnit->dwMode == 13)
	{
		StepSnapToSquare_hkk(hPath);
		PathRestoreType_0yu(hPath);
	}
	if (!UnitIsDead(ptUnit))
		PathFreeIfSet_ab(ptUnit);
	else if (dwMode != 8 && dwMode != 9)
		PathRestoreCollisionMask_gve(ptUnit, 0);
	fParams = FALSE;
	if (dwMode != 19 && dwMode != 22 && dwMode != 21 && ptParams)
	{
		fParams = TRUE;
		if ((int)ptParams->field_0c > 0)
		{
			PathSetType_aho(hPath, ptParams->field_0c);
			if (dwMode != 20)
			{
				PathSetDistMax_0q(hPath, (BYTE)ptParams->field_14);
				PathSetStopDistance_z7(hPath, (BYTE)ptParams->field_08);
			}
		}
		UnitSetSkillThirdCached_zz(ptUnit, 0);
		MonUniqueRunModsAtModeStart(ptUnit);
	}
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId);
	dwBase = MonsterUnitGetTypeLocalIndex_82(ptUnit);
	ptMonData = CMonsterData(ptUnit);
	switch (dwMode)
	{
	case 1:
	case 23:
#line 1504
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 1);
		if (((BYTE)ptMonData->wFlags & 8) || !UnitModeFindPathToPoint(ptUnit, ptParams->field_00, ptParams->field_04))
		{
			if (ptUnit)
				MONSTER_STAND(ptUnit);
			break;
		}
		if (dwMode == 1) UnitSndChangeMode(ptUnit, 2); else UnitSndChangeMode(ptUnit, 15);
		break;
	case 0:
	case 24:
#line 1524
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 1);
		dwTarget = ptParams->field_00;
		UnitSetTargetFromId(ptUnit, dwTarget, (WORD)ptParams->field_04);
		if (((BYTE)ptMonData->wFlags & 8) || !UnitModeFindPathToUnit(ptUnit, dwTarget, (WORD)ptParams->field_04))
		{
			if (ptUnit)
				MONSTER_STAND(ptUnit);
			break;
		}
		if (dwMode == 0) UnitSndChangeMode(ptUnit, 2); else UnitSndChangeMode(ptUnit, 15);
		break;
	case 5:
	case 10:
	case 13:
	case 15:
	case 16:
	case 27:
	case 29:
#line 1547
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		dwTarget = ptParams->field_00;
		if (dwBase == 231)
			break;
		UnitSetTargetFromId(ptUnit, dwTarget, (WORD)ptParams->field_04);
		if (dwBase == 304 && dwMode == 10)
		{
			UNIT *ptTarget = UnitFindPathTarget(ptUnit);
			UnitAddOverlay(ptTarget, 169, 0);
		}
		UnitTurnToFollowed(ptUnit, 0);
		if (dwBase == 154 && dwMode == 13)
			PathSetFacingSmoothed_3d(ptUnit->ptPath, 56);
		if (ptUnit->dwClassId == 405)
		{
			if (dwMode == 13)
				PathSetFacingSmoothed_3d(ptUnit->ptPath, 52);
			if (ptUnit->dwClassId == 405 && dwMode == 15)
				PathSetFacingSmoothed_3d(ptUnit->ptPath, 48);
		}
		if (dwBase == 155)
		{
			if (dwMode == 13)
			{
				if (EnvGetCycleValue_k5m(ghAct) != 2)
					break;
				PathSetFacingSmoothed_3d(ptUnit->ptPath, 52);
			}
		}
		else if (dwBase == 178 && dwMode == 13)
			PathSetFacingSmoothed_3d(ptUnit->ptPath, 4);
		UnitSndChangeMode(ptUnit, sgatModeCmd[dwMode].dwMode);
		if (MonsterModeTestMove(ptMonStats, dwMode))
			UnitModeFindPathToUnit(ptUnit, dwTarget, (WORD)ptParams->field_04);
		break;
	case 4:
	case 11:
	case 12:
	case 14:
	case 17:
	case 26:
	case 28:
#line 1595
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		UnitSetTarget_xc(ptUnit, 0);
		if (ptParams->field_00 != 0 || ptParams->field_04 != 0)
		{
			nX = UnitGetX_ypi(ptUnit);
			if (ptParams->field_00 != nX || ptParams->field_04 != UnitGetY_a1(ptUnit))
				UnitPathSetExtra_0ak(ptUnit, ptParams->field_00, ptParams->field_04);
		}
		UnitSndChangeMode(ptUnit, sgatModeCmd[dwMode].dwMode);
		if (MonsterModeTestMove(ptMonStats, dwMode))
			UnitModeFindPathToPoint(ptUnit, ptParams->field_00, ptParams->field_04);
		if (dwBase != 110)
			break;
		if (dwMode == 12)
		{
			ptUnit->dwFlags0 &= 0xFFFFFFF1;
			CollisnClearPoint_za(UnitGetPathRoom_018(ptUnit), UnitGetX_ypi(ptUnit), UnitGetY_a1(ptUnit), 4096);
			CollisnClearPoint_za(UnitGetPathRoom_018(ptUnit), UnitGetX_ypi(ptUnit), UnitGetY_a1(ptUnit), 256);
			PathSetCollisionPatternByUnit_aka(ptUnit, 3);
			PathSetCollisionTestMask_4rx(ptUnit->ptPath, 0);
			if (ParticleGetScreenHeight(ptUnit))
				break;
			ParticleCreateOnUnit(ptUnit);
			ParticleSetResumed(ptUnit);
			ParticleSetEndFromBelow(ptUnit, 1);
			ParticleSetSpeed(ptUnit, 0, 0, 2, 1);
			ParticleSetEnd(ptUnit, 0, 0, 160);
		}
		else if (dwMode == 14)
		{
			ptUnit->dwFlags0 |= 14;
			CollisnSetPoint_yo(UnitGetPathRoom_018(ptUnit), UnitGetX_ypi(ptUnit), UnitGetY_a1(ptUnit), 4096);
			CollisnSetPoint_yo(UnitGetPathRoom_018(ptUnit), UnitGetX_ypi(ptUnit), UnitGetY_a1(ptUnit), 256);
			PathSetCollisionPatternByUnit_aka(ptUnit, 1);
			PathSetCollisionTestMask_4rx(ptUnit->ptPath, 7169);
			if (!ParticleGetScreenHeight(ptUnit))
				break;
			ParticleSetResumed(ptUnit);
			ParticleSetEndFromBelow(ptUnit, 0);
			ParticleSetSpeed(ptUnit, 0, 0, (DWORD)-8, 1);
			ParticleSetEnd(ptUnit, 0, 0, 0);
		}
		break;
	case 6:
#line 1613
		D2ASSERT(ptParams);
		MonUniqueSetHitFlag(ptMonData->ptUnique, ptParams->field_08 & 128);
		ptParams->field_08 &= 127;
		if ((int)ptParams->field_08 > 1)
			ptParams->field_08++;
		StatsUnitSetValue_wz(ptUnit, 7, 32768);
		StatsUnitSetValue_wz(ptUnit, 6, ptParams->field_08 << 8);
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		ptUnit->dwHitClass = ptParams->field_10;
		if (StatsGetState_yq(ptUnit, 1))
			ptUnit->dwHitClass = (ptUnit->dwHitClass & 15) | 160;
		StepSnapToSquare_hkk(hPath);
		UnitSndChangeMode(ptUnit, 3);
		MonsterSpawnBleedMissiles(ptUnit);
		UnitSetDrawColorCount(ptUnit);
		MonUniqueRunModsAtHit(ptUnit);
		break;
	case 19:
#line 1642
		D2ASSERT(ptParams);
		MonUniqueSetHitFlag(ptMonData->ptUnique, ptParams->field_04 & 128);
		ptParams->field_04 &= 127;
		if ((int)ptParams->field_04 > 1)
			ptParams->field_04++;
		StatsUnitSetValue_wz(ptUnit, 7, 32768);
		StatsUnitSetValue_wz(ptUnit, 6, ptParams->field_04 << 8);
		ptUnit->dwHitClass = ptParams->field_00;
		if (StatsGetState_yq(ptUnit, 1))
			ptUnit->dwHitClass = (ptUnit->dwHitClass & 15) | 160;
		MonsterSpawnBleedMissiles(ptUnit);
		UnitSetDrawColorCount(ptUnit);
		UnitSndAddHitOverlay(ptUnit, 13);
		UnitSndPlayModeSounds(ptUnit, 13);
		MonUniqueRunModsAtHit(ptUnit);
		break;
	case 20:
#line 1670
		D2ASSERT(ptParams);
		StatsUnitSetValue_wz(ptUnit, 7, 32768);
		StatsUnitSetValue_wz(ptUnit, 6, ptParams->field_14 << 8);
		ptUnit->dwHitClass = ptParams->dwHitClass;
		if (StatsGetState_yq(ptUnit, 1))
			ptUnit->dwHitClass = (ptUnit->dwHitClass & 15) | 160;
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		StepSnapToSquare_hkk(hPath);
		PathSetType_aho(hPath, 11);
		PathSetSquareCountdown_wv9(hPath, (BYTE)ptParams->field_08);
		PathSetTargetCoord_gx(hPath, (WORD)ptParams->field_00, (WORD)ptParams->field_04);
		PathCompute_34d(hPath, ptUnit);
		UnitSndChangeMode(ptUnit, 13);
		break;
	case 18:
#line 1693
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		StepSnapToSquare_hkk(hPath);
		UnitSetTargetFromId(ptUnit, ptParams->field_00, (WORD)ptParams->field_04);
		UnitTurnToFollowed(ptUnit, 0);
		UnitSndChangeMode(ptUnit, 6);
		break;
	case 8:
#line 1702
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		ptUnit->dwHitClass = ptParams->field_10;
		if (SelectFindSelectedUnit() == ptUnit)
		{
			if ((GameGetLeftButtonState() & 8) || (GameGetRightButtonState() & 8))
			{
				GameButtonsRelease();
				SelectSetUnitHeld(0);
			}
			else
				SelectClear();
		}
		StatsUnitSetValue_wz(ptUnit, 6, 0);
		if (StatsUnitTestStateGroupB_y7p(ptUnit))
		{
			ptUnit->dwFlags |= 262144;
			ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_02) | CUNITFLAG_20;
		}
		if (StatsUnitTestStateGroupA_sys(ptUnit))
		{
			MonsterSpawnIceBreak(ptUnit, ptMonStats);
			ptUnit->dwHitClass = (ptUnit->dwHitClass & 15) | 160;
		}
		if (!ptMonStats->bDeadCollision)
			PathReplaceCollisionMask_om(ptUnit, 0);
		fSound = TRUE;
		switch (dwBase)
		{
		case 127:
			UnitAddOverlay(ptUnit, 79, 0);
			break;
		case 190:
			if (ptUnit->dwMode != 14)
				break;
			UnitSndChangeModeQuiet(ptUnit, 0);
			ptUnit->nAnimPos = 3584;
			fSound = FALSE;
			break;
		case 238:
			UnitAddOverlay(ptUnit, 78, 0);
			break;
		case 247:
			UnitAddOverlay(ptUnit, 82, 0);
			break;
		case 110:
			UnitAddOverlay(ptUnit, 146, 0);
			UnitSndChangeMode(ptUnit, 0);
			if (ParticleGetScreenHeight(ptUnit))
			{
				ParticleSetResumed(ptUnit);
				ParticleSetEndFromBelow(ptUnit, 0);
				ParticleSetSpeed(ptUnit, 0, 0, (DWORD)-16, 1);
				ParticleSetEnd(ptUnit, 0, 0, 0);
			}
			fSound = FALSE;
			break;
		case 278:
			dwClass = ptUnit->dwClassId;
			ptNew = UnitCreateWithClientId(dwClass, UnitGetX_ypi(ptUnit), UnitGetY_a1(ptUnit), UNIT_MONSTER, 0);
			ptNew->dwFlags0 &= ~CUNITFLAG_02;
			ptNew->dwHitClass = ptUnit->dwHitClass;
			UnitSndChangeMode(ptNew, 0);
			MonsterChangeClass(ptUnit, dwClass - 137);
			fSound = FALSE;
			break;
		case 258:
		case 261:
			UnitAddOverlay(ptUnit, 157, 0);
			break;
		case 356:
			SkillsSpawnMissileTowardAim(ptUnit, MISSILE_DOPPLEZONEXPLODE, 1);
			break;
		case 351:
		case 352:
		case 353:
			GfxUnitRemoveAllOverlays(ptUnit);
			UnitAddOverlay(ptUnit, ptUnit->dwClassId - 173, 0);
			break;
		case 284:
			MONSTER_CLEAR(tArgs);
			tArgs.field_00 = 216;
			tArgs.field_10 = 1;
			MonsterOnMode(21, ptUnit, &tArgs);
			fSound = FALSE;
			break;
		case 118:
			UnitAddOverlay(ptUnit, 184, 0);
			break;
		case 360:
			UnitAddOverlay(ptUnit, 185, 0);
			break;
		case 310:
		case 311:
		case 312:
			UnitAddOverlay(ptUnit, 187, 0);
			break;
		case 212:
			UnitAddOverlay(ptUnit, 188, 0);
			UnitAddOverlay(ptUnit, 189, 0);
			break;
		}
		if (fSound)
			UnitSndChangeMode(ptUnit, 0);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		UnitDestroyLight(ptUnit);
		break;
	case 9:
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		ptPlayer = UnitGetPlayer();
		if (!ptMonStats->bDeadCollision)
			PathReplaceCollisionMask_om(ptUnit, 0);
		StatsUnitSetValue_wz(ptUnit, 6, 0);
		if (UnitFindPathTarget(ptPlayer) == ptUnit)
			UnitSetTarget_xc(ptPlayer, 0);
		if (dwBase == 284 && ptUnit->dwMode == 14)
		{
			hSkill = SkillsFindByKey_ij(ptUnit, 216);
			UnitSetSkillThirdCached_zz(ptUnit, hSkill);
		}
		else
		{
			UnitSndChangeMode(ptUnit, 12);
			UnitSetDead(ptUnit);
		}
		if (ptUnit->dwClassId != 211)
			GfxUnitRemoveAllOverlays(ptUnit);
		ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_02) | CUNITFLAG_20;
		if (StatsUnitTestStateGroupB_y7p(ptUnit))
		{
			ptUnit->dwFlags |= 262144;
			ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_04) | CUNITFLAG_20;
		}
		UnitDestroyLight(ptUnit);
		break;
	case 7:
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		StatsUnitSetValue_wz(ptUnit, 7, 32768);
		if (ptParams)
			StatsUnitSetValue_wz(ptUnit, 6, ptParams->field_08 << 8);
		if (ptUnit->dwFlags0 & 512)
			ptUnit->dwFlags0 |= CUNITFLAG_02;
		else if (ptMonStats->IsSel)
			ptUnit->dwFlags0 |= CUNITFLAG_02;
		else
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		if (!ptMonStats->Shadow)
			ptUnit->dwFlags0 |= CUNITFLAG_20;
		else
			ptUnit->dwFlags0 &= ~CUNITFLAG_20;
		UnitSetAlive(ptUnit);
		if (ptParams)
		{
			UnitModeApplyServerPosition(ptUnit, ptParams->field_00, ptParams->field_04, 0, 0, 0);
			fMove = TRUE;
			nX = UnitGetX_ypi(ptUnit);
			nDelta = (int)(nX - ptParams->field_00);
			if (nDelta < 0)
				nDelta = -nDelta;
			if (nDelta <= 1)
			{
				nY = UnitGetY_a1(ptUnit);
				nDelta = (int)(nY - ptParams->field_04);
				if (nDelta < 0)
					nDelta = -nDelta;
				if (nDelta <= 1)
					fMove = FALSE;
			}
			if (fMove && !((BYTE)ptMonData->wFlags & 8) && UnitModeFindPathToPoint(ptUnit, ptParams->field_00, ptParams->field_04))
			{
				UnitSndChangeMode(ptUnit, 2);
				break;
			}
		}
		if (ptUnit)
			MONSTER_STAND(ptUnit);
		break;
	case 22:
#line 1943
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		MONSTER_SKILL(ptUnit, ptParams);
		SkillsOnModeStartAtUnit(ptUnit, ptParams);
		break;
	case 21:
#line 1963
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		UnitSetTarget_xc(ptUnit, 0);
		MONSTER_SKILL(ptUnit, ptParams);
		SkillsOnModeStartAtPlace(ptUnit, ptParams);
		break;
	default:
		PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
		if (ptUnit)
			MONSTER_STAND(ptUnit);
		break;
	}
	if (fParams && ptParams && ptParams->field_10)
	{
		StatsUnitFreeStateLists_m78(ptUnit);
		hList = StatsAllocList_67n(0, 4, 0, 1, ptUnit->dwId);
		StatsListSetValueA_clo(hList, 67, (int)(signed char)ptParams->field_10);
		StatsUnitLinkList_bw(ptUnit, hList);
		UnitUpdateAnimRate_jz(ptUnit);
	}
	MonUniqueRunModsAtModeEnd(ptUnit);
	if ((BYTE)ptMonData->wFlags & 8)
	{
		if (ptUnit->dwMode != 1 && ptUnit)
			MONSTER_STAND(ptUnit);
		if (hPath)
			PathClearSteps_1l(hPath);
	}
}

UNIT * __fastcall MonsterGetLastKashya(void)
{
	return sghMonster96;
}

UNIT * __fastcall MonsterFindAiPlayer(UNIT *ptUnit)
{
	DWORD *pdwId;

	if (ptUnit->eType == UNIT_MONSTER)
	{
		pdwId = MonsterGetAiIdSlot(MonsterGetAi(CMonsterData(ptUnit)));
		if (*pdwId != 0xFFFFFFFF)
			return UnitGetFromId(*pdwId, UNIT_PLAYER);
	}
	return NULL;
}

BOOL __fastcall MonsterGetAiPlayerId(UNIT *ptUnit, BYTE *pbNone, DWORD *pdwId)
{
	DWORD *pdwSrc;

	*pbNone = 1;
	*pdwId = 0xFFFFFFFF;
	if (ptUnit->eType == UNIT_MONSTER)
	{
		pdwSrc = &CMonsterData(ptUnit)->ptAi->dwPlayerId;
		if (*pdwSrc != 0xFFFFFFFF)
		{
			*pdwId = *pdwSrc;
			*pbNone = 0;
			return TRUE;
		}
	}
	return FALSE;
}

void __fastcall MonsterApplyPetRecord(UNIT *ptUnit, MONUNIQUE100B4080 *ptArg)
{
	CMONUNIQUEROLL tRoll;
	BYTE bDifficulty;
	CMONSTERDATA *ptMonData;

	if (!ptUnit || !ptArg)
		return;
	ptUnit->dwFlags0 |= 514;
	tRoll.nKind = MonsterKillsLogClassify_zdh(0, ptArg->wNameString);

	MonsterKillsLogRollRecord_xzd(ptArg->dwSeed, &tRoll, GameGetDifficulty());
	StatsUnitSetValue_wz(ptUnit, 12, tRoll.nLevel);
	ptMonData = CMonsterData(ptUnit);
	if (ptArg->wNameString != 1057)
		MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(ptArg->wNameString));
	else
		MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(10010));
	if (tRoll.nHireSpecial == 4)
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_JAB, tRoll.nSkillLevel, 1);
	if (tRoll.nHireSpecial < 6 || tRoll.nHireSpecial > 11)
		return;
	if (tRoll.nHireSpecial == 6 || tRoll.nHireSpecial == 9)
	{
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_PRIMEBOLT, tRoll.nSkillLevel + 1, 1);
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_PRIMELIGHTNING, tRoll.nSkillLevel, 1);
		SkillsSetNodeMode_5i(SkillsFindByKey_ij(ptUnit, 186), 7);
		SkillsSetNodeMode_5i(SkillsFindByKey_ij(ptUnit, 185), 7);
	}
	if (tRoll.nHireSpecial == 7 || tRoll.nHireSpecial == 10)
	{
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_PRIMESPIKE, tRoll.nSkillLevel, 1);
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_MONFROZENARMOR, tRoll.nSkillLevel, 1);
		SkillsSetNodeMode_5i(SkillsFindByKey_ij(ptUnit, 189), 7);
		SkillsSetNodeMode_5i(SkillsFindByKey_ij(ptUnit, 209), 7);
	}
	if (tRoll.nHireSpecial == 8 || tRoll.nHireSpecial == 11)
	{
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_VAMPIREFIREBALL, tRoll.nSkillLevel, 1);
		SkillsSetSkillLevel_4dz(ptUnit, SKILL_FETISHINFERNO, tRoll.nSkillLevel, 1);
		SkillsSetNodeMode_5i(SkillsFindByKey_ij(ptUnit, 169), 7);
		SkillsSetNodeMode_5i(SkillsFindByKey_ij(ptUnit, 178), 7);
	}
}

BOOL __fastcall MonsterTestNotUniqueNorSuper(UNIT *ptUnit)
{
	CMONSTERDATA *ptMonData;

	if (!ptUnit)
		return FALSE;
	if (ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (!UnitTestMonsterCombinedFlag_ti7(ptUnit->dwClassId))
		return FALSE;
	ptMonData = CMonsterData(ptUnit);
	if (ptMonData && (BYTE)ptMonData->wFlags & 1)
		return FALSE;
	if (MonsterIsSuperUnique(ptUnit))
		return FALSE;
	return TRUE;
}

