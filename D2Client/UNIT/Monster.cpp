#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\Monster.cpp"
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
void __fastcall MonsterSpawnBleedMissiles(UNIT *ptUnit, BOOL fChance);

#define NUM_SKILLS		319
#define NUM_MONSTERMODES	16

struct HIREOFFER
{
	int nId;
	int nLevel;
	int nLife;
	int nStrength;
	int nDexterity;
	int nCost;
	int nExperience;
	int nDefense;
	int nDamageMin;
	int nDamageMax;
	int nShare;
	int nResist;
	int nDescription;
	BOOL fValid;
	WORD wFlags;
};

struct HIRELINGTXT
{
	int id;
	int Class;
	int act;
	int difficulty;
	int seller;
	int gold;
	int level;
	int exp_lvl;
	int hp;
	int hp_lvl;
	int defense;
	int def_lvl;
	int str;
	int str_lvl;
	int dex;
	int dex_lvl;
	int ar;
	int ar_lvl;
	int share;
	int dmg_min;
	int dmg_max;
	int dmg_lvl;
	int resist;
	int resist_lvl;
	int defaultchance;
	int head;
	int torso;
	int weapon;
	int shield;
	int nSkill[6];
	int chance[6];
	int chanceperlvl[6];
	BYTE bSkillMode[6];
	BYTE skilllevel[6];
	BYTE lvlperlvl[6];
};

void __fastcall ParticleSetFlag16(UNIT *ptUnit, BOOL fSet);
UNIT * __fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, BOOL fExplode);
static void __fastcall MonsterSpawnCatapultMissile(UNIT *ptUnit);
static void __fastcall MonsterOnFlyMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptParams);

static const DWORD sgadwCatapultMissiles[5] = { 406, 410, 415, 418, 421 };
extern const int scnCatapultMissiles = arrsize(sgadwCatapultMissiles);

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
	{ 7, 676 },
	{ 7, 676 },
	{ 3, 0 },
	{ 1, 0 },
	{ 0, 0 },
	{ 12, 0 },
	{ 4, 552 },
	{ 4, 552 },
	{ 8, 632 },
	{ 8, 632 },
	{ 9, 672 },
	{ 9, 672 },
	{ 5, 592 },
	{ 5, 592 },
	{ 6, 0 },
	{ 16, 0 },
	{ 13, 0 },
	{ 14, 0 },
	{ 14, 0 },
	{ 15, 0 },
	{ 15, 0 },
	{ 8, 0 },
	{ 10, 673 },
	{ 10, 673 },
	{ 11, 674 },
	{ 11, 674 },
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
	MonsterUnitGetTypeLocalIndex(ptUnit);
	if (dwClass == 183 && dwLevel == 170)
		return 2398;
	return dwDefault;
}

DWORD __fastcall MonsterSelectSkillOverlay(UNIT *ptUnit, DWORD dwClass, DWORD dwDefault, DWORD dwLevel)
{
	DWORD dwResult = dwDefault;

	if (MonsterUnitGetTypeLocalIndex(ptUnit) == 267 && dwClass == 167)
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

#line 173
	ptAi = (CMONAI *)D2ALLOC2(sizeof(CMONAI));
	memset(ptAi, 0, sizeof(CMONAI));
	return ptAi;
}

void __fastcall MonsterDestroyAi(CMONAI *ptAi)
{
#line 181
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

DWORD __fastcall MonsterAiGetField10(CMONAI *ptAi)
{
	return ptAi->field_10;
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

	ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
	bLight = MonsterUnitGetBestSlotRank(ptUnit);
	if (bLight < ptMonStats->Light)
		bLight = ptMonStats->Light;
	if (D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(ptUnit)) == 8 && QuestsGetState(0, 1) && !(ptUnit->dwFlags0 & CUNITFLAG_CLIENTID) && ptMonStats->bAlign != 1 && ptMonStats->bAlign != 2)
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

BOOL __fastcall MonsterTestDataFlag4(UNIT *ptUnit)
{
	CMONSTERDATA *ptMonData;

	ptMonData = CMonsterData(ptUnit);
	if (!ptMonData)
		return FALSE;
	return (MonsterGetLowFlags(ptMonData) >> 4) & 1;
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
		if (pwName && *pwName >= 65469)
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

	ptMonStats = (MONSTATS *)MonsterTblsGetStats(dwClass);
	nDifficultyLevel = GameGetDifficulty();
#line 535
	D2ASSERT(nDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	StatsUnitAllocStats(ptUnit, 0);
	StatsUnitSetValue(ptUnit, 12, ptMonStats->Level[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 68, 100);
	StatsUnitSetValue(ptUnit, 67, 75);
	StatsUnitSetValue(ptUnit, 69, 100);
	StatsUnitSetValue(ptUnit, 36, ptMonStats->DamageResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 37, ptMonStats->MagicResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 39, ptMonStats->FireResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 41, ptMonStats->LightResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 43, ptMonStats->ColdResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 45, ptMonStats->PoisonResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 7, 25600);
	StatsUnitSetValue(ptUnit, 6, 25600);
	PathCreate(0, hRoom, nX, nY, ptUnit, 1);
	hPath = ptUnit->ptPath;
	PathSetVelocity(hPath, ptMonStats->nVelocity << 8);
	if (!ptUnit->ptInventory)
	{
		if (ptMonStats->bInteract || dwClass == 291 || dwClass == 357 || dwClass == 417 || dwClass == 418)
			ptUnit->ptInventory = INVENTORYCreate(0, ptUnit->dwId, ptUnit->eType, ptUnit->dwClassId, 0);
	}
	UnitSetMode(ptUnit, dwMode);
	if (MonsterUnitTestFieldC(ptUnit) && !ptMonStats->bDeadCollision)
	{
		PathClearCollisionByType(ptUnit, 1);
		PathSetCollisionPatternByUnit(ptUnit, 5);
		PathSetCollisionMask(ptUnit->ptPath, 32768);
	}
	ptUnit->nAnimPos = ptUnit->nAnimLength ? SeedRand(&ptUnit->tSeed, ptUnit->nAnimLength) : 0;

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
	ptUnit->field_c8 = (SKILLHEAD *)SkillsAllocNode(0);
	MonUniqueApplyMods(ptUnit);
	nSkillBonus = ((DIFFICULTYLEVELSTXT *)DataTblsGetDifficultyLevel(nDifficultyLevel))->MonsterSkillBonus;
	for (i = 0; i < 5; i++)
	{
		if ((&ptMonStats->Skill1)[i])
			SkillsSetSkillLevel(ptUnit, (&ptMonStats->Skill1)[i], (&ptMonStats->Skill1Lvl)[i] + nSkillBonus, 1);
	}
	MonsterUnitApplyChartEffects(ptUnit, nSkillBonus);
	if (ptMonStats->bIsNPC)
		return;
	bDir = 0;
	dwBase = MonsterUnitGetTypeLocalIndex(ptUnit);
	if (ptMonStats->bModeW)
		bDir = (BYTE)SeedRand(&ptUnit->tSeed, 64);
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
	PathSetFacingImmediate(hPath, bDir);
}

static void MonsterKillCarriedMissile(UNIT *ptUnit)
{
	UNIT *hMissile;

	hMissile = UnitFindReferenced(ptUnit);
	if (hMissile)
	{
#line 394
		D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
		ClientKillMissile(hMissile, NULL, FALSE);
	}
}

static void __fastcall MonsterCreateByClass(UNIT *ptUnit, DWORD dwClass)
{
	UNIT *ptPlayer;
	BYTE bDir;
	PATH *hPath;
	UNIT *ptMissile;

	switch ((int)dwClass)
	{
	case 331:
		ptPlayer = UnitGetPlayer();
		if (ptPlayer)
		{
			UnitSetTarget(ptUnit, ptPlayer);
			UnitTurnToFollowed(ptUnit, 0);
		}
		break;
	case 157:
	case 158:
	case 319:
		PathSetCollisionPatternByUnit(ptUnit, 5);
		PathSetCollisionTestMask(ptUnit->ptPath, 0);
		break;
	case 150:
		sghMonster96 = ptUnit;
		break;
	case 344:
		bDir = (BYTE)SeedRand(&UnitGetPlayer()->tSeed, 64);
		hPath = ptUnit->ptPath;
		PathSetFacingFree(hPath, 1);
		PathSetFacingImmediate(hPath, bDir);
		PathSetFacingFree(hPath, 0);
		break;
	case 363:
		StatsUnitSetValue(ptUnit, 67, 200);
		break;
	case 497:
	case 498:
	case 499:
	case 500:
		MonsterSpawnCatapultMissile(ptUnit);
		break;
	case 413:
		ptMissile = MissileSpawnAtPosition(ptUnit, 392, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1);
		if (ptMissile)
			UnitSetLinkedUnit(ptMissile, ptUnit);
		break;
	case 570:
		MissileSpawnAtPosition(ptUnit, 613, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1);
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
		if (MonsterUnitGetTypeLocalIndex(ptOther) != 298)
			return 0;
		if ((int)UnitGetProximityMetric(ptUnit, ptOther) > 1)
			return 0;
		bDir = PathGetFacing(ptOther->ptPath);
		abTurn[0] = 6;
		abTurn[1] = 7;
		abTurn[2] = 0;
		abTurn[3] = 1;
		abTurn[4] = 2;
		abTurn[5] = 3;
		abTurn[6] = 4;
		abTurn[7] = 5;
		bTurned = abTurn[MonsterRegionLookupTableB(bDir)];
		MonsterRegionGetOffsetPair(bTurned, &nDX, &nDY);
		dwX = D2CommonUnitGetX(ptOther) + nDX * 3;
		dwY = D2CommonUnitGetY(ptOther) + nDY * 3;
		if (dwX == D2CommonUnitGetX(ptUnit) && dwY == D2CommonUnitGetY(ptUnit))
			return bDir; }
	return 0;
}

void __fastcall MonsterDestroy(UNIT *ptUnit)
{
	GfxDestroyUnitInfo(ptUnit);
	UnitDestroyInventoryItems(ptUnit, TRUE);
	INVENTORYDestroy(ptUnit->ptInventory);
	ptUnit->ptInventory = 0;
	if (ghAct)
	{
		PathClearIfExists(ptUnit);
		UnitRoomRemoveUnit(ptUnit);
		UnitDestroyLight(ptUnit);
	}
	PathFreePool(0, ptUnit->ptPath);
	StatsUnitFreeStats(ptUnit);
	SkillsFreeList(ptUnit);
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
	int nDifficultyLevel;

	GfxDestroyUnitInfo(ptUnit);
	UnitDestroyInventoryItems(ptUnit, FALSE);
	INVENTORYDestroy(ptUnit->ptInventory);
	ptUnit->ptInventory = 0;
	UnitDestroyLight(ptUnit);
	StatsUnitFreeStats(ptUnit);
	SkillsFreeList(ptUnit);
	MonsterDestroyData(CMonsterData(ptUnit));
	ptUnit->field_8c = 0;
	ptUnit->dwClassId = dwClass;
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(dwClass);
	hPath = ptUnit->ptPath;
	PathSetVelocity(hPath, ptMonStats->nVelocity << 8);
	PathRestoreCollisionMask(ptUnit, 0);
	if (ptMonStats->bInteract && !ptUnit->ptInventory)
		ptUnit->ptInventory = INVENTORYCreate(0, ptUnit->dwId, ptUnit->eType, ptUnit->dwClassId, 0);
	StatsUnitAllocStats(ptUnit, 0);
	StatsUnitSetValue(ptUnit, 68, 100);
	StatsUnitSetValue(ptUnit, 67, 100);
	StatsUnitSetValue(ptUnit, 69, 100);
	nDifficultyLevel = GameGetDifficulty();
	StatsUnitSetValue(ptUnit, 36, ptMonStats->DamageResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 37, ptMonStats->MagicResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 39, ptMonStats->FireResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 41, ptMonStats->LightResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 43, ptMonStats->ColdResist[nDifficultyLevel]);
	StatsUnitSetValue(ptUnit, 45, ptMonStats->PoisonResist[nDifficultyLevel]);
	UnitSetMode(ptUnit, 1);
	ptUnit->nAnimPos = ptUnit->nAnimLength ? SeedRand(&ptUnit->tSeed, ptUnit->nAnimLength) : 0;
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
	ptUnit->field_c8 = (SKILLHEAD *)SkillsAllocNode(0);
	for (i = 0; i < 5; i++)
	{
		if ((&ptMonStats->Skill1)[i])
			SkillsSetSkillLevel(ptUnit, (&ptMonStats->Skill1)[i], (&ptMonStats->Skill1Lvl)[i], 1);
	}
	if (dwClass == 243)
		SkillsSetSkillLevel(ptUnit, SKILL_DIABPRISON, 1, 1);
	if (!ptMonStats->bIsNPC)
	{
		bDir = (BYTE)SeedRand(&ptUnit->tSeed, 64);
		PathSetFacingImmediate(hPath, bDir);
	}
	UnitInitGFX(ptUnit);
	i = MonsterTblsGetRun(ptUnit->dwClassId, &dwRunCount, &dwRunIndex);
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
	case 527:
		GfxUnitAddOverlay(ptUnit, 227, 5, 0, 0, 0, 0, 0);
		break;
	}
	UnitSetFirstShift(ptUnit, dwValue);
	UnitSetShift(ptUnit, dwValue);
}

DWORD __fastcall MonsterUpdateFrameCounter(UNIT *hUnit, const MONMODEINFO *ptInfo)
{
	UNITMODEARGS tArgs;
	DWORD dwResult;

#line 1111
	D2ASSERT(hUnit);
	if (MonsterUnitGetTypeLocalIndex(hUnit) == 278 && hUnit->dwMode == 0 && UnitTestAnimComplete(hUnit))
	{
		MONSTER_CLEAR(tArgs);
		MonsterOnMode(9, hUnit, &tArgs);
	}
	dwResult = 0;
	switch (ptInfo->dwAnimType)
	{
	case 1:
		dwResult = UnitTestAnimComplete(hUnit);
		if (!dwResult)
			UnitStepAnimState(hUnit);
		break;
	case 2:
		if (UnitTestAnimComplete(hUnit))
		{
			hUnit->nAnimRate = 0;
			hUnit->nAnimPos = hUnit->nAnimLength - 256;
			if (hUnit->dwMode == 0)
				hUnit->dwFlags0 |= CUNITFLAG_20;
		}
		else
			UnitStepAnimState(hUnit);
		break;
	case 0:
		UnitStepAnimState(hUnit);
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
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
	if (!ptMonStats)
		return NULL;
	if ((int)ptUnit->dwMode >= 16)
		return NULL;
	if (ptUnit->dwClassId == 243 && ptUnit->dwMode == 11)
		return &sgatModeInfo[MONMODEINFO_F3S4];
	else if (ptUnit->dwClassId == 543 && ptUnit->dwMode == 10)
		return &sgatModeInfo[MONMODEINFO_CMOVE];
	else if (ptUnit->dwClassId == 544 && ptUnit->dwMode == 10)
		return &sgatModeInfo[MONMODEINFO_CMOVE];
	else if (ptUnit->dwClassId == 570 && ptUnit->dwMode == 10)
		return &sgatModeInfo[MONMODEINFO_CMOVE];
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
		if (MonsterUtilTestModeMove(0, ptUnit, 0))
			return &sgatModeInfo[MONMODEINFO_DEAD];
	}
	return &sgatModeInfo[ptUnit->dwMode];
}

static void MonsterFireMissile(UNIT *ptUnit)
{
	CMISSILEARGS tMissile;
	UNIT *ptTarget;
	PATH *hPath;
	BOOL fAimed;
	DWORD dwMissile;

	if (ptUnit->eType == UNIT_MONSTER)
	{
		dwMissile = MonsterRegionGetMissileField(ptUnit, 1);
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
					tMissile.nDX = PathGetTargetXRaw((DWORD)hPath);
					tMissile.nDY = PathGetTargetYRaw((DWORD)hPath);
				}
			}
			else
			{
				tMissile.nDX = D2CommonUnitGetX(ptTarget);
				tMissile.nDY = D2CommonUnitGetY(ptTarget);
			}
			if (fAimed)
			{
				if (dwMissile != 238 && dwMissile != 239)
				{
					if (dwMissile == 406)
					{
						MonsterKillCarriedMissile(ptUnit);
						MonsterSpawnCatapultMissile(ptUnit);
					}
					else
						MissileSpawnFromArgs(&tMissile);
				}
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

static void MonsterUpdateSkill(UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD dwFlags;
	BOOL fMore;
	DWORD dwFrame;
	DWORD dwSkill;
	int nFrame;

	if (ptUnit->eType == UNIT_MONSTER)
	{
		hSkill = UnitGetSkillThirdCached(ptUnit);
		if (hSkill)
		{
			dwFlags = SkillsGetNodeFlags(hSkill);
			fMore = TRUE;
			if ((dwFlags & 1) && UnitModeUpdateWalkStep(ptUnit))
			{
				SkillsSetNodeFlags(hSkill, dwFlags | 2);
				SkillsOnSelectedSkillUse(ptUnit);
				fMore = FALSE;
			}
			dwFrame = ptUnit->bAnimEvent;
			if (dwFrame == 4 || (fMore && !(ptUnit->dwFlags0 & 64) && (dwFrame == 1 || dwFrame == 2 || dwFrame == 3)))
				SkillsOnSelectedSkillUse(ptUnit);
			else
			{
				dwSkill = D2CommonSkillsGetNodeType(hSkill);
				if (dwSkill == 178)
				{
					SkillsOnSelectedSkillUse(ptUnit);
					if ((int)(ptUnit->nAnimPos & 0xFFFFFF00) >= 3072)
						ptUnit->nAnimPos = 1536;
				}
				else if (dwSkill == 282)
				{
					SkillsOnSelectedSkillUse(ptUnit);
					if ((int)(ptUnit->nAnimPos & 0xFFFFFF00) >= 3072)
						ptUnit->nAnimPos = 2048;
				}
				else if (dwSkill == 193)
				{
					nFrame = ptUnit->nAnimPos >> 8;
					if (StatsGetState(ptUnit, 12))
					{
						if (nFrame > 9)
							SkillsOnSelectedSkillUse(ptUnit);
						if (nFrame >= 15)
							ptUnit->nAnimPos = (SeedRand(&ptUnit->tSeed, 4) + 11) << 8;
					}
				}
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
	DWORD dwCounted;
	BOOL fEnd;
	D2SEED *ptSeed;

	if (!ptUnit || ptUnit->eType != UNIT_MONSTER)
		return;
	if (StatsGetState(ptUnit, 1) && !UnitIsDead(ptUnit))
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
			if (hPath && PathGetTarget(hPath))
			{ DWORD eTOU; DWORD dwId;
				PathGetTargetSnapshot(hPath, &eTOU, &dwId);
				ptTarget = UnitGetFromId(dwId, eTOU);
				PathSetTarget(hPath, ptTarget);
				if (ptTarget)
					PathUnitPeriodicRecalc(ptUnit);
			}
			else
				PathUnitPeriodicRecalc(ptUnit);
		}
	}
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
	if (!ptMonStats)
		return;
	if (ptMonStats->bInteract && !ptMonStats->bIsCritter && ptUnit->dwMode == 1 && !(ptUnit->dwFlags0 & 512) && ptUnit->dwClassId != 537 && ptUnit->dwClassId != 538 && ptUnit->dwClassId != 539)
	{
		ptPlayer = UnitGetPlayer();
		ptSeed = NULL;
		if (ptPlayer && UnitCalcEdgeDistance(ptUnit, ptPlayer) < 7)
		{
			ptSeed = (D2SEED *)&ptUnit->tSeed;
		}
		if (ptSeed && SeedRand(ptSeed, 100) < 10)
		{
			hPath = ptUnit->ptPath;
			if (hPath)
			{

				PathTurnToSquare(hPath, D2CommonUnitGetX(ptPlayer), D2CommonUnitGetY(ptPlayer), 0);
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
		if (fDone && UnitTestAnimComplete(ptUnit))
			fEnd = TRUE;
		break;
	}
	MonsterFireMissile(ptUnit);
	MonUniqueRunModsAtFrame(ptUnit);
	if (ptUnit->ptPath)
		PathStepFacing(ptUnit->ptPath);
	if (fEnd)
		MonsterUpdateModeEnd(ptUnit);
	if (ptUnit->dwMode == 0 && ptUnit->dwClassId == 528 && (ptUnit->dwFlags0 & 1))
	{
		ptUnit->dwFlags0 &= ~1;
		UnitCreateWithClientId(478, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), UNIT_OBJECT, 0);
	}
	if (StatsUnitTestHasAction(ptUnit))
		SkillsUpdateActiveStates(ptUnit);
	UnitSndUpdateModeSounds(ptUnit);
	UnitSndUpdateFootsteps(ptUnit);
}

static void __fastcall MonsterSpawnCatapultMissile(UNIT *ptUnit)
{
	int nMissileIndex;
	DWORD dwMissile;
	UNIT *ptMissile;

	nMissileIndex = (int)SeedRand(&ptUnit->tSeed, 5);
#line 413
	D2ASSERT(nMissileIndex < scnCatapultMissiles);
	dwMissile = sgadwCatapultMissiles[nMissileIndex];
	ptMissile = MissileSpawnAtPosition(ptUnit, dwMissile, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1);
	if (ptMissile)
	{
		UnitSetLinkedUnit(ptMissile, ptUnit);
		UnitSetLinkedUnit(ptUnit, ptMissile);
		ParticleCreateOnUnit(ptMissile);
		ParticleSetFlag16(ptMissile, TRUE);
		ptMissile->dwFlags |= 262144;
	}
}

static int MonsterModeTestMove(MONSTATS *ptMonStats, DWORD dwMode)
{
	DWORD dwOffset = sgatModeCmd[dwMode].dwMoveOffset;

	if (!dwOffset)
		return 0;
	return ((BYTE *)ptMonStats)[dwOffset];
}

static void __fastcall MonsterSpawnExtraMissiles(UNIT *ptUnit, DWORD dwMissile, int nX, int nY)
{
	D2SEED tSeed;
	MONSTATS *ptMonStats;
	int nStepX;
	int nStepY;
	int nCount;

	if (MonsterUnitGetTypeLocalIndex(ptUnit) != 63)
		return;
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
	if (!ptMonStats)
		return;
	nStepX = 5;
	nStepY = 5;
	SeedInit(&tSeed);
	SeedSet(&tSeed, 1397049683);
	tSeed.dwHigh = ptUnit->dwId;
	for (nCount = ptMonStats->AIParam[2]; nCount > 0; nCount--)
	{
		if (D2CommonSeedNext(&tSeed) & 1)
			nStepX = -nStepX;
		if (D2CommonSeedNext(&tSeed) & 1)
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
		dwBase = MonsterUnitGetTypeLocalIndex(ptUnit);
		if (ptUnit->dwMode == 13 && dwBase != 78)
		{
			hPath = ptUnit->ptPath;
			if (!hPath)
				return;
			StepSnapToSquare(hPath);
			PathSetMoving(hPath, 0);
			PathRestoreType(hPath);
			UnitSndChangeMode(ptUnit, 3);
			return;
		}
		if (UnitFindPathTarget(ptUnit))
			UnitTurnToFollowed(ptUnit, 0);
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(dwBase);
		if (!ptMonStats)
			return;
		if (ptMonStats->SplClientEnd)
		{
			switch (ptUnit->dwMode)
			{
			case 8:
				if (dwBase == 110)
					return;
			case 9:
				if (dwBase == 403 || dwBase == 404)
				{
					UnitSndChangeMode(ptUnit, 8);
					UnitInitModeAnim(ptUnit);
					return;
				}
				break;
			case 10:
				if (dwBase == 136)
				{
					UnitSndChangeMode(ptUnit, 11);
					UnitInitModeAnim(ptUnit);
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
			case 4:
				if (dwBase == 403 || dwBase == 404)
				{
					UnitSndChangeMode(ptUnit, 8);
					UnitInitModeAnim(ptUnit);
					return;
				}
				if (dwBase == 497)
				{
					MonsterKillCarriedMissile(ptUnit);
					MonsterSpawnCatapultMissile(ptUnit);
				}
				break;
			case 5:
				if (dwBase == 403 || dwBase == 404)
				{
					UnitSndChangeMode(ptUnit, 8);
					UnitInitModeAnim(ptUnit);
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

void __fastcall MonsterSpawnBleedMissiles(UNIT *ptUnit, BOOL fChance)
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

	if (fChance && SeedRand(&ptUnit->tSeed, 25))
		return;
	if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwMode == 3 && SeedRand(&ptUnit->tSeed, 3))
		return;
	ptSeed = &ptUnit->tSeed;
	nCount = 1;
	nValue = (int)StatsGetTotalValue(ptUnit, 140);
	if (nValue)
		nCount = nValue;
	for (i = 0; i < nCount; i++)
	{
		dwClass = ptUnit->dwClassId;
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(dwClass);
		if (!ptMonStats->Bleed)
			continue;
		if (PathGetVelocity(ptUnit->ptPath))
		{
			dwFacing = UnitGetPathFlagByte(ptUnit) >> 3;
			dwStart = SeedRand(ptSeed, 7) + dwFacing - 3;
		}
		else
			dwStart = D2CommonSeedNext(ptSeed);
		dwStart &= 7;
		hRoom = UnitGetPathRoom(ptUnit);
		dwDir = dwStart;
		dwLast = (dwStart - 1) & 7;
		if (dwDir == dwLast)
			return;
		while (1)
		{
			nX = D2CommonUnitGetX(ptUnit) + sganDirX[dwDir];
			nY = D2CommonUnitGetY(ptUnit) + sganDirY[dwDir];
			if (!CollisnTestPoint(hRoom, nX, nY, 1))
				break;
			dwDir = (dwDir + 1) & 7;
			if (dwDir == dwLast)
				return;
		}
		dwRange = ptMonStats->Bleed * 2;
		if (dwRange)
			dwDrawn = SeedRand(ptSeed, dwRange);
		else
			dwDrawn = 0;
		MissileSpawnTowardsPosition(ptUnit, dwDrawn + 18, nX, nY, 1);
	}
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
		SkillsSetSkillLevel(ptUnit, dwSkill, (ptParams)->field_10, 0); \
		hSkill = SkillsFindByKey(ptUnit, dwSkill); \
		UnitSetSkillThirdCached(ptUnit, hSkill); \
		dwSkillMode = SkillsGetNodeModeIfAny(ptUnit, hSkill); \
		if (dwSkillMode == 14) \
		{ \
			DWORD dwSequence, dwFrameMode, dwOut2, dwOut3, dwOut4; \
			int nFrames, i; \
			dwSequence = OverlayTblsGetAnimSequence(ptUnit); \
			nFrames = (int)SequenceGetLengthFixed(ptUnit) >> 8; \
			for (i = 0; i < nFrames; i++) \
			{ \
				TokTblsGetFrameData(dwSequence, i << 8, i << 8, &dwFrameMode, &dwOut2, \
					&dwOut3, \
					&dwOut4); \
				(ptUnit)->dwMode = dwFrameMode; \
				GfxUnitLoadSet((ptUnit), 0); \
			} \
		} \
		(ptParams)->field_04 = 0xFFFFFFFF; \
		UnitSndChangeMode((ptUnit), dwSkillMode); \
	}

void __fastcall MonsterOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptParams)
{
	UNITMODEARGS tArgs;
	PATH *hPath;
	BOOL fParams;
	MONSTATS *ptMonStats;
	int nBase;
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
	BYTE bDir;
	int nFacing;

	hPath = ptUnit->ptPath;
	if (ptUnit->dwMode == 13)
	{
		StepSnapToSquare(hPath);
		PathRestoreType(hPath);
	}
	if (!UnitIsDead(ptUnit))
		PathFreeIfSet(ptUnit);
	else if (dwMode != 8 && dwMode != 9)
		PathRestoreCollisionMask(ptUnit, 0);
	fParams = FALSE;
	if (dwMode != 19 && dwMode != 22 && dwMode != 21 && ptParams)
	{
		fParams = TRUE;
		if ((int)ptParams->field_0c > 0)
		{
			PathSetType(hPath, ptParams->field_0c);
			if (dwMode != 20)
			{
				PathSetDistMax(hPath, (BYTE)ptParams->field_14);
				PathSetStopDistance(hPath, (BYTE)ptParams->field_08);
			}
		}
		UnitSetSkillThirdCached(ptUnit, 0);
		MonUniqueRunModsAtModeStart(ptUnit);
	}
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
	nBase = MonsterUnitGetTypeLocalIndex(ptUnit);
	ptMonData = CMonsterData(ptUnit);
	switch (dwMode)
	{
	case 1:
	case 23:
#line 1653
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 1);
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
#line 1673
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 1);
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
#line 1696
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		dwTarget = ptParams->field_00;
		if (nBase == 231)
			break;
		UnitSetTargetFromId(ptUnit, dwTarget, (WORD)ptParams->field_04);
		if (nBase == 304 && dwMode == 10)
		{
			UNIT *ptTarget = UnitFindPathTarget(ptUnit);
			UnitAddOverlay(ptTarget, 169, 0);
		}
		UnitTurnToFollowed(ptUnit, 0);
		if (nBase == 110)
			MonsterOnFlyMode(dwMode, ptUnit, ptParams);
		else if (nBase == 154 && dwMode == 13)
			PathSetFacingSmoothed(ptUnit->ptPath, 56);
		if (ptUnit->dwClassId == 405)
		{
			if (dwMode == 13)
				PathSetFacingSmoothed(ptUnit->ptPath, 52);
			if (ptUnit->dwClassId == 405 && dwMode == 15)
				PathSetFacingSmoothed(ptUnit->ptPath, 48);
		}
		if (nBase == 155)
		{
			if (dwMode == 13)
				PathSetFacingSmoothed(ptUnit->ptPath, 52);
		}
		else if (nBase == 178 && dwMode == 13)
			PathSetFacingSmoothed(ptUnit->ptPath, 4);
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
#line 1749
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		UnitSetTarget(ptUnit, 0);
		if (ptParams->field_00 != 0 || ptParams->field_04 != 0)
		{
			nX = D2CommonUnitGetX(ptUnit);
			if (ptParams->field_00 != nX || ptParams->field_04 != D2CommonUnitGetY(ptUnit))
				UnitPathSetExtra(ptUnit, ptParams->field_00, ptParams->field_04);
		}
		UnitSndChangeMode(ptUnit, sgatModeCmd[dwMode].dwMode);
		if (MonsterModeTestMove(ptMonStats, dwMode))
			UnitModeFindPathToPoint(ptUnit, ptParams->field_00, ptParams->field_04);
		if (nBase == 110)
			MonsterOnFlyMode(dwMode, ptUnit, ptParams);
		break;
	case 6:
#line 1769
		D2ASSERT(ptParams);
		MonUniqueSetHitFlag(ptMonData->ptUnique, ptParams->field_08 & 128);
		ptParams->field_08 &= 127;
		if ((int)ptParams->field_08 > 1)
			ptParams->field_08++;
		if (ptParams->field_08)
			StatsUnitSetValue(ptUnit, 6, ptParams->field_08 << 8);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		ptUnit->dwHitClass = ptParams->field_10;
		if (StatsGetState(ptUnit, 1))
			ptUnit->dwHitClass = (ptUnit->dwHitClass & 15) | 160;
		StepSnapToSquare(hPath);
		UnitSndChangeMode(ptUnit, 3);
		MonsterSpawnBleedMissiles(ptUnit, FALSE);
		UnitSetDrawColorCount(ptUnit);
		MonUniqueRunModsAtHit(ptUnit);
		break;
	case 19:
#line 1801
		D2ASSERT(ptParams);
		MonUniqueSetHitFlag(ptMonData->ptUnique, ptParams->field_04 & 128);
		ptParams->field_04 &= 127;
		if ((int)ptParams->field_04 > 1)
			ptParams->field_04++;
		if (ptParams->field_04)
			StatsUnitSetValue(ptUnit, 6, ptParams->field_04 << 8);
		ptUnit->dwHitClass = ptParams->field_00;
		if (StatsGetState(ptUnit, 1))
			ptUnit->dwHitClass = (ptUnit->dwHitClass & 15) | 160;
		MonsterSpawnBleedMissiles(ptUnit, TRUE);
		UnitSetDrawColorCount(ptUnit);
		UnitSndAddHitOverlay(ptUnit, 13);
		UnitSndPlayModeSounds(ptUnit, 13, TRUE);
		MonUniqueRunModsAtHit(ptUnit);
		break;
	case 20:
#line 1832
		D2ASSERT(ptParams);
		if (ptParams->field_14)
			StatsUnitSetValue(ptUnit, 6, ptParams->field_14 << 8);
		ptUnit->dwHitClass = ptParams->dwHitClass;
		if (StatsGetState(ptUnit, 1))
			ptUnit->dwHitClass = (ptUnit->dwHitClass & 15) | 160;
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		StepSnapToSquare(hPath);
		PathSetType(hPath, 11);
		PathSetSquareCountdown(hPath, (BYTE)ptParams->field_08);
		PathSetTargetCoord(hPath, (WORD)ptParams->field_00, (WORD)ptParams->field_04);
		PathCompute(hPath, ptUnit);
		UnitSndChangeMode(ptUnit, 13);
		break;
	case 18:
#line 1860
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		StepSnapToSquare(hPath);
		UnitSetTargetFromId(ptUnit, ptParams->field_00, (WORD)ptParams->field_04);
		UnitTurnToFollowed(ptUnit, 0);
		UnitSndChangeMode(ptUnit, 6);
		break;
	case 8:
#line 1869
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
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
		StatsUnitSetValue(ptUnit, 6, 0);
		if (StatsUnitTestStateGroupB(ptUnit))
		{
			ptUnit->dwFlags |= 262144;
			ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_02) | CUNITFLAG_20;
		}
		if (StatsUnitTestStateGroupA(ptUnit))
		{
			MonsterSpawnIceBreak(ptUnit, ptMonStats);
			ptUnit->dwHitClass = (ptUnit->dwHitClass & 15) | 160;
		}
		if (!ptMonStats->bDeadCollision)
			PathReplaceCollisionMask(ptUnit, 0);
		fSound = TRUE;
		switch (nBase)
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
				ParticleSetEnd(ptUnit, 0, 0, 0, 0);
			}
			fSound = FALSE;
			break;
		case 278:
			dwClass = ptUnit->dwClassId;
			ptNew = UnitCreateWithClientId(dwClass, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), UNIT_MONSTER, 0);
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
		case 558:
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
		case 453:
			bDir = UnitGetPathFlagByte(ptUnit);
			switch (MonsterRegionLookupTableB(bDir) % 4)
			{
			case 0:
				SoundInstCreateOrReuse(1308, ptUnit, 0, 0, 0);
				break;
			case 1:
				SoundInstCreateOrReuse(1311, ptUnit, 0, 0, 0);
				break;
			case 2:
				SoundInstCreateOrReuse(1314, ptUnit, 0, 0, 0);
				break;
			case 3:
				SoundInstCreateOrReuse(1317, ptUnit, 0, 0, 0);
				break;
			}
			UnitSndChangeMode(ptUnit, 0);
			fSound = FALSE;
			break;
		case 461:
			UnitAddOverlay(ptUnit, 204, 0);
			SoundInstCreateOrReuse(2419, ptUnit, 0, 0, 0);
			break;
		case 425:
		case 426:
		case 427:
			MissileSpawnAtPosition(ptUnit, 470, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1);
			UnitSndChangeMode(ptUnit, 0);
			SoundInstCreateOrReuse(790, ptUnit, 0, 0, 0);
			fSound = FALSE;
			break;
		case 497:
			switch (ptUnit->dwClassId)
			{
			case 498:
				UnitAddOverlay(ptUnit, 226, 0);
				break;
			case 497:
			case 499:
				UnitAddOverlay(ptUnit, 225, 0);
				break;
			}
			break;
		case 469:
		case 474:
			UnitAddOverlay(ptUnit, 229, 0);
			break;
		case 441:
			nFacing = (PathGetFacing(hPath) + 32) % 64;
			PathSetFacingSmoothed(hPath, nFacing);
			break;
		case 570:
			MissileSpawnAtPosition(ptUnit, 614, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1);
		case 559:
			ptUnit->dwFlags |= 262144;
			ptUnit->dwFlags0 |= CUNITFLAG_20;
			UnitSndChangeMode(ptUnit, 12);
			fSound = FALSE;
			break;
		case 417:
		case 418:
			UnitAddOverlay(ptUnit, 271, 0);
			break;
		}
		if (fSound)
			UnitSndChangeMode(ptUnit, 0);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		UnitDestroyLight(ptUnit);
		break;
	case 9:
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		ptPlayer = UnitGetPlayer();
		if (!ptMonStats->bDeadCollision)
			PathReplaceCollisionMask(ptUnit, 0);
		StatsUnitSetValue(ptUnit, 6, 0);
		if (UnitFindPathTarget(ptPlayer) == ptUnit)
			UnitSetTarget(ptPlayer, 0);
		if (nBase == 284 && ptUnit->dwMode == 14)
		{
			hSkill = SkillsFindByKey(ptUnit, 216);
			UnitSetSkillThirdCached(ptUnit, hSkill);
		}
		else
		{
			UnitSndChangeMode(ptUnit, 12);
			UnitSetDead(ptUnit);
		}
		if (ptUnit->dwClassId != 211 && nBase != 497 && nBase != 417 && nBase != 418)
			GfxUnitRemoveAllOverlays(ptUnit);
		if (nBase == 435)
		{
			ptNew = MissileSpawnAtPosition(ptUnit, 424, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1);
			UnitSetDead(ptNew);
		}
		switch (nBase)
		{
		case 344:
		case 559:
		case 570:
			ptUnit->dwFlags |= 262144;
			break;
		}
		ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_02) | CUNITFLAG_20;
		if (StatsUnitTestStateGroupB(ptUnit))
		{
			ptUnit->dwFlags |= 262144;
			ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_04) | CUNITFLAG_20;
		}
		UnitDestroyLight(ptUnit);
		break;
	case 7:
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		if (ptParams && ptParams->field_08)
			StatsUnitSetValue(ptUnit, 6, ptParams->field_08 << 8);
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
			nX = D2CommonUnitGetX(ptUnit);
			nDelta = (int)(nX - ptParams->field_00);
			if (nDelta < 0)
				nDelta = -nDelta;
			if (nDelta <= 1)
			{
				nY = D2CommonUnitGetY(ptUnit);
				nDelta = (int)(nY - ptParams->field_04);
				if (nDelta < 0)
					nDelta = -nDelta;
				if (nDelta <= 1)
					fMove = FALSE;
			}
			if (fMove && !((BYTE)ptMonData->wFlags & 8) && UnitModeFindPathToPoint(ptUnit, ptParams->field_00, ptParams->field_04) && !StatsGetState(ptUnit, 143) && ptMonStats->bModeW)
			{
				UnitSndChangeMode(ptUnit, 2);
				break;
			}
		}
		if (ptUnit)
			MONSTER_STAND(ptUnit);
		break;
	case 22:
#line 2191
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		MONSTER_SKILL(ptUnit, ptParams);
		SkillsOnModeStartAtUnit(ptUnit, ptParams);
		break;
	case 21:
#line 2213
		D2ASSERT(ptParams);
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		UnitSetTarget(ptUnit, 0);
		MONSTER_SKILL(ptUnit, ptParams);
		SkillsOnModeStartAtPlace(ptUnit, ptParams);
		break;
	default:
		PathUnitSetPeriodicRecalc(ptUnit, 0);
		if (ptUnit)
			MONSTER_STAND(ptUnit);
		break;
	}
	if (fParams && ptParams && ptParams->field_10)
	{
		StatsUnitFreeStateLists(ptUnit);
		hList = StatsAllocList(0, 4, 0, 1, ptUnit->dwId);
		StatsListSetValueA(hList, 67, (int)(signed char)ptParams->field_10);
		StatsUnitLinkList(ptUnit, hList);
		UnitUpdateAnimRate(ptUnit);
	}
	MonUniqueRunModsAtModeEnd(ptUnit);
	if ((BYTE)ptMonData->wFlags & 8)
	{
		if (ptUnit->dwMode != 1 && ptUnit)
			MONSTER_STAND(ptUnit);
		if (hPath)
			PathClearSteps(hPath);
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

static void __fastcall MonsterOnFlyMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptParams)
{
	if (dwMode == 12)
	{
		ptUnit->dwFlags0 &= 0xFFFFFFF1;
		CollisnClearPoint(UnitGetPathRoom(ptUnit), D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 4096);
		CollisnClearPoint(UnitGetPathRoom(ptUnit), D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 256);
		PathSetCollisionPatternByUnit(ptUnit, 5);
		PathSetCollisionTestMask(ptUnit->ptPath, 0);
		if (!ParticleGetScreenHeight(ptUnit))
		{
			ParticleCreateOnUnit(ptUnit);
			ParticleSetResumed(ptUnit);
			ParticleSetEndFromBelow(ptUnit, 1);
			ParticleSetSpeed(ptUnit, 0, 0, 2, 1);
			ParticleSetEnd(ptUnit, 0, 0, 160, 0);
		}
	}
	else if (dwMode == 14 || dwMode == 10)
	{
		ptUnit->dwFlags0 |= 14;
		CollisnSetPoint(UnitGetPathRoom(ptUnit), D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 4096);
		CollisnSetPoint(UnitGetPathRoom(ptUnit), D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 256);
		PathSetCollisionPatternByUnit(ptUnit, 1);
		PathSetCollisionTestMask(ptUnit->ptPath, 15361);
		if (ParticleGetScreenHeight(ptUnit))
		{
			ParticleSetResumed(ptUnit);
			ParticleSetEndFromBelow(ptUnit, 0);
			ParticleSetSpeed(ptUnit, 0, 0, (DWORD)-8, 1);
			ParticleSetEnd(ptUnit, 0, 0, 0, 0);
		}
	}
}

void __fastcall MonsterApplyPetRecord(UNIT *ptUnit, MONUNIQUE100B4080 *ptArg)
{
	HIREOFFER tOffer;
	HIRELINGTXT *ptHireStats;
	CMONSTERDATA *ptMonData;
	int nAct;
	int nDifficulty;
	int nLevel;
	int nLevels;
	int nSkill;
	DWORD dwMode;
	int nSkillLevel;
	int i;

	if (!ptUnit || !ptArg)
		return;
	ptUnit->dwFlags0 |= 514;
	ptHireStats;
	nAct = MonsterKillsLogClassify(0, ptArg->wNameString);
	nDifficulty = GameGetDifficulty();
	if (!MonsterKillsLogRollHireling(ptArg->dwSeed, nAct, nDifficulty, &tOffer))
		return;
	nLevel = tOffer.nLevel;
	ptHireStats = (HIRELINGTXT *)MonsterTblsGetHireling(tOffer.nId, nLevel);
	if (!ptHireStats)
		return;
	nLevels = nLevel - ptHireStats->level;
	if (nLevels < 0)
		nLevels = 0;
	for (i = 0; i < 6; i++)
	{
		nSkill = ptHireStats->nSkill[i];
		if (nSkill <= 0)
			break;
#line 2351
		D2ASSERT(ptHireStats->nSkill[i] < NUM_SKILLS);
		D2ASSERT(ptHireStats->bSkillMode[i] < NUM_MONSTERMODES);
		nSkillLevel = ptHireStats->skilllevel[i] + (ptHireStats->lvlperlvl[i] * nLevels >> 5);
		if (nSkillLevel >= 32)
			nSkillLevel = 32;
		dwMode = ptHireStats->bSkillMode[i];
		SkillsSetSkillLevel(ptUnit, nSkill, nSkillLevel, 0);
		SkillsSetNodeMode(SkillsFindByKey(ptUnit, nSkill), dwMode);
	}
	ptMonData = CMonsterData(ptUnit);
	if (ptArg->wNameString != 1057)
		MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(ptArg->wNameString));
	else
		MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(10819));
}

BOOL __fastcall MonsterTestNotUniqueNorSuper(UNIT *ptUnit)
{
	CMONSTERDATA *ptMonData;

	if (!ptUnit)
		return FALSE;
	if (ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (!UnitTestMonsterCombinedFlag(ptUnit->dwClassId))
		return FALSE;
	ptMonData = CMonsterData(ptUnit);
	if (ptMonData && (BYTE)ptMonData->wFlags & 1)
		return FALSE;
	if (MonsterIsSuperUnique(ptUnit))
		return FALSE;
	return TRUE;
}

#pragma pack(push, 1)
struct SCMD107_MONAI
{
	BYTE bCmd;
	DWORD dwId;
	WORD wValue;
};
#pragma pack(pop)

void __fastcall MonsterOnAiWord(SCMD107_MONAI *ptCmd)
{
	UNIT *ptUnit;

	ptUnit = UnitGetFromId(ptCmd->dwId, UNIT_MONSTER);
	if (ptUnit)
		CMonsterData(ptUnit)->ptAi->field_10 = ptCmd->wValue;
}
