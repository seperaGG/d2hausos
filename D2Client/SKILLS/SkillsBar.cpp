#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Skills\\SkillsBar.cpp"
#include "../D2Client.h"
#include "D2Macros.h"
#include "../DataTbls.h"
typedef int SkillsBarPad01; typedef int SkillsBarPad02; typedef int SkillsBarPad03; typedef int SkillsBarPad04; typedef int SkillsBarPad05; typedef int SkillsBarPad06; typedef int SkillsBarPad07; typedef int SkillsBarPad08; typedef int SkillsBarPad09; typedef int SkillsBarPad10; typedef int SkillsBarPad11; typedef int SkillsBarPad12; typedef int SkillsBarPad13; typedef int SkillsBarPad14; typedef int SkillsBarPad15; typedef int SkillsBarPad16; typedef int SkillsBarPad17; typedef int SkillsBarPad18; typedef int SkillsBarPad19; typedef int SkillsBarPad20; typedef int SkillsBarPad21; typedef int SkillsBarPad22;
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
static BOOL __fastcall SkillsBarOnWhirlwindStart(UNIT *hUnit, int nLevel);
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
extern const int gaiSkillsBarUnused[2] = { 2, 0 };
static const SKILLCLASS sgatBarbarianSkills[NUM_BARBARIAN_SKILLS] =
{
	{ 0, -1, SkillsBarOnBashStart, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2511, -1, NULL, 65535, SkillsBarOnHowlUse },
	{ 0, -1, SkillsBarOnFindPotionStart, 65535, SkillsBarOnFindPotionUse },
	{ 0, -1, SkillsBarOnLeapStart, 65535, SkillsBarOnLeapUse },
	{ 0, -1, SkillsBarOnDoubleSwingStart, 65535, SkillsBarOnDoubleSwingUse },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2524, -1, NULL, 65535, NULL },
	{ 2521, -1, NULL, 65535, SkillsBarOnShoutUse },
	{ 0, -1, SkillsBarOnStunStart, 65535, NULL },
	{ 0, -1, SkillsBarOnDoubleThrowStart, 65535, SkillsBarOnDoubleThrowUse },
	{ 0, -1, NULL, 65535, NULL },
	{ 0, -1, SkillsBarOnFindItemStart, 65535, SkillsBarOnFindItemUse },
	{ 0, -1, SkillsBarOnLeapAttackStart, 65535, SkillsBarOnLeapAttackUse },
	{ 0, -1, SkillsBarOnConcentrateStart, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2483, -1, NULL, 65535, SkillsBarOnBattleCryUse },
	{ 0, -1, SkillsBarOnFrenzyStart, 65535, SkillsBarOnFrenzyUse },
	{ 0, -1, NULL, 65535, NULL },
	{ 2487, -1, NULL, 65535, SkillsBarOnBattleOrdersUse },
	{ 0, -1, SkillsBarOnGrimWardStart, 65535, SkillsBarOnGrimWardUse },
	{ 0, -1, SkillsBarOnWhirlwindStart, 65535, SkillsBarOnWhirlwindUse },
	{ 0, -1, SkillsBarOnBerserkStart, 65535, NULL },
	{ 0, -1, NULL, 65535, NULL },
	{ 2527, -1, NULL, 65535, SkillsBarOnWarCryUse },
	{ 2493, -1, NULL, 65535, SkillsBarOnBattleCommandUse },
};

static BOOL __fastcall SkillsBarOnBashStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 1);
	SoundInstCreateOrReuse(2505, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnHowlUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwValue;

	dwValue = SkillsGetTypeParamOne(SKILL_HOWL) * (DWORD)(nLevel - 1) + (DWORD)MissileTblsGetVel(MISSILE_HOWL);
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_HOWL, 65535, (DWORD)nLevel, dwValue);
}

static BOOL __fastcall SkillsBarOnFindPotionStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (!ptTarget || !SkillsUnitTestGuardD(ptTarget))
		return FALSE;
	SoundInstCreateOrReuse(2496, ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnFindPotionUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	ptUnit->dwFlags0 |= 64;
	if (!ptTarget)
		return;
	MonsterSpawnBleedMissiles(ptTarget, FALSE);
	SoundInstCreateOrReuse(2499, ptTarget, 0, 0, 0);
}

static void __fastcall SkillsBarOnShoutUse(UNIT *ptUnit, int nLevel)
{
	MISSILESTXT *ptMissileTxt;

	ptMissileTxt = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_SHOUT);
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_SHOUT, 65535, (DWORD)nLevel, (DWORD)MissileTblsGetVel(MISSILE_SHOUT) + (DWORD)(ptMissileTxt->Param1 * (nLevel - 1)));
}

static BOOL __fastcall SkillsBarOnStunStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 1);
	SoundInstCreateOrReuse(2505, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsBarOnConcentrateStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 1);
	SoundInstCreateOrReuse(2505, ptUnit, (DWORD)nDelay, 0, 0);
	return TRUE;
}

static BOOL __fastcall SkillsBarOnFrenzyStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte(ptUnit)), ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnFrenzyUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptNext;

	if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) >= 1536)
		return;
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte(ptUnit)), ptUnit, 4, 0, 0);
	ptNext = SkillsBarFindNextUnitNear(ptUnit);
	if (ptNext)
		PathTurnToSquare(ptUnit->ptPath, D2CommonUnitGetX(ptNext), D2CommonUnitGetY(ptNext), 0);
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
	hRoom = UnitGetPathRoom(ptUnit);
	dwLeastId = 0xFFFFFFFF;
	dwGreatestId = 0;
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.dwFlags = 1411;
	tArgs.hExcluded = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = 5;
	tArgs.pFieldPair = (void *)D2CommonFieldTblsAllocPair();
	D2CommonFieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	UnitFindsInit(0, &tFind, hRoom, nX, nY, 3, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		ptFound = tFind.phUnitsArray[i];
		if (!UnitTestSelectEnemy(ptUnit, ptFound) || !UnitTestPositionClear(ptUnit, ptFound, 0))
			continue;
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
		ptCompared = ptFound;
	}
	ptNext = ptLeast;
	if (ptCompared == ptNext)
		ptNext = ptGreatest;
	if (!ptNext)
		ptNext = UnitFindPathTarget(ptUnit);
	UnitFindsFreeArray(&tFind);
	D2CommonFieldTblsFreePair(tArgs.pFieldPair);
	return ptNext;
}

static BOOL __fastcall SkillsBarOnBerserkStart(UNIT *ptUnit, int nLevel)
{
	int nDelay;

	nDelay = UnitSndGetHitDelay(ptUnit, 3);
	SoundInstCreateOrReuse(2508, ptUnit, (DWORD)nDelay, 0, 0);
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

	hItem = UnitGetActiveWeapon(ptUnit, TRUE);
	if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) >= 2304)
		ptUnit->dwFlags0 |= 64;
	if (!hItem)
		return;
	if (!ITEMSGetTypeThrowable(hItem) && !StatsGetTotalValue(hItem, 125))
		return;
	dwMissile = ITEMSGetTypeMissileType(hItem);
	if (dwMissile == 65535)
		return;
	if (D2CommonITEMSGetType(hItem) == 38)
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
	if (!ptTarget || !SkillsUnitTestGuardA(ptTarget))
		return FALSE;
	SoundInstCreateOrReuse(2496, ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnFindItemUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	ptUnit->dwFlags0 |= 64;
	if (!ptTarget || !UnitTestMonsterSoft(ptTarget))
		return;
	MonsterSpawnBleedMissiles(ptTarget, FALSE);
	SoundInstCreateOrReuse(2499, ptUnit, 0, 0, 0);
}

static BOOL __fastcall SkillsBarOnDoubleSwingStart(UNIT *ptUnit, int nLevel)
{
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte(ptUnit)), ptUnit, 0, 0, 0);
	return TRUE;
}

static void __fastcall SkillsBarOnDoubleSwingUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptNext;

	if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) >= 1536)
		return;
	SoundInstCreateOrReuse(UnitSndGetHitClassSound(ptUnit, UnitGetStateByte(ptUnit)), ptUnit, 4, 0, 0);
	ptNext = SkillsBarFindNextUnitNear(ptUnit);
	if (ptNext)
		PathTurnToSquare(ptUnit->ptPath, D2CommonUnitGetX(ptNext), D2CommonUnitGetY(ptNext), 0);
}

static BOOL SkillsBarTestPointInTown(UNIT *ptUnit, int nX, int nY)
{
	DWORD hRoom;

	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return TRUE;
	hRoom = (DWORD)D2CommonDungeonFindRoomGame(hRoom, nX, nY);
	if (!hRoom)
		return TRUE;
	return DungeonRoomIsTown(hRoom);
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

	hSkill = UnitGetSkillThirdCached(ptUnit);
	fMonster = ptUnit->eType == UNIT_MONSTER;
#line 488
	D2ASSERT(hSkill);
	if (fMonster)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (!ptTarget)
		{
			if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
				return FALSE;
			SkillsSetNodeScratchF(hSkill, 0xFFFFFFFF);
		}
		else
		{
			nX = (int)D2CommonUnitGetX(ptTarget);
			nY = (int)D2CommonUnitGetY(ptTarget);
			nX = 2 * nX - (int)D2CommonUnitGetX(ptUnit);
			nY = 2 * nY - (int)D2CommonUnitGetY(ptUnit);
		}
		tPoint.dwX = (DWORD)nX;
		tPoint.dwY = (DWORD)nY;
		if (!CollisnFindSpawnPointNear(UnitGetPathRoom(ptUnit), &tPoint, UnitGetSizeX(ptUnit), 15361, 0))
			return FALSE;
		nX = (int)tPoint.dwX;
		nY = (int)tPoint.dwY;
	}
	else
	{
		if (!SkillsGetAimPosition(ptUnit, (DWORD *)&nX, (DWORD *)&nY))
			return FALSE;
		if (SkillsBarTestPointInTown(ptUnit, nX, nY))
			return FALSE;
		nRange = SkillsCalcCurveParamOne(nLevel, D2CommonSkillsGetNodeType(hSkill));
		nDist = UnitUtilGetDistance(ptUnit, nX, nY);
		if (!nDist)
			nDist = 1;
		nUnitX = (int)D2CommonUnitGetX(ptUnit);
		nUnitY = (int)D2CommonUnitGetY(ptUnit);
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
			hRoom = (DWORD)D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptUnit), tPoint.dwX, tPoint.dwY);
			hRoom = (DWORD)CollisnFindSpawnPointNear(hRoom, &tPoint, UnitGetSizeX(ptUnit), 7177, 1);
			nFoundX = (int)tPoint.dwX;
			nFoundY = (int)tPoint.dwY;
			if (hRoom && !CollisnTestPatternAnyRaw(hRoom, nFoundX, nFoundY, PathGetCollisionPatternByUnit(ptUnit), 7177) && SkillsAddFieldA(nUnitX, nUnitY, nFoundX, nFoundY, hRoom, 2052) && UnitUtilGetDistance(ptUnit, nFoundX, nFoundY) <= nRange)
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
	hRoom = (DWORD)D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptUnit), nX, nY);
	CollisnSetPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(ptUnit), 128);
	D2CommonStatsUnitSetActiveStateBit(ptUnit, 54, 1);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	if (fMonster)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			SkillsSetNodeScratchE(hSkill, ptTarget->eType);
			SkillsSetNodeScratchF(hSkill, ptTarget->dwId);
		}
	}
	else
		SoundInstCreateOrReuse(2514, ptUnit, 0, 0, 0);
	SkillsSetNodeFlags(hSkill, 4224);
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
	nX = (int)SkillsGetNodeScratchC(hSkill);
	nY = (int)SkillsGetNodeScratchD(hSkill);
	fMonster = ptUnit->eType == UNIT_MONSTER;
	SkillsSetNodeFlags(hSkill, 4353);
	PathSetCollisionTestMask(hPath, 0);
	PathSetCollisionMask(hPath, 0);
	PathSetTargetCoord(hPath, nX, nY);
	PathSetType(hPath, 9);
	if (fMonster)
	{ dwSpeed = (DWORD)((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->Run << 8; PathSetVelocity(hPath, dwSpeed); }
	else
	{ dwSpeed = (DWORD)((CHARSTATSTXT *)DataTblsGetCharStats(ptUnit->dwClassId))->RunVelocity << 8; PathSetVelocity(hPath, dwSpeed); }

	PathCompute(hPath, ptUnit);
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
	nX = (int)SkillsGetNodeScratchC(hSkill);
	nY = (int)SkillsGetNodeScratchD(hSkill);
	nPathVel = (int)PathGetVelocity(hPath) >> 8;
#line 648
	D2ASSERT(nPathVel);
	nDist = UnitUtilGetDistance(ptUnit, nX, nY);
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

	nX = (int)SkillsGetNodeScratchC(hSkill);
	nY = (int)SkillsGetNodeScratchD(hSkill);
	nParticles = ParticleGetUpWhole(ptUnit);
	fMonster = ptUnit->eType == UNIT_MONSTER;
	if (fMonster)
		nClass = (int)MonsterUnitGetTypeLocalIndex(ptUnit);
	else
		nClass = 575;
	if ((int)D2CommonUnitGetX(ptUnit) == nX && (int)D2CommonUnitGetY(ptUnit) == nY || !nParticles)
	{
		D2CommonStatsUnitSetActiveStateBit(ptUnit, 54, 0);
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
				ptTarget = UnitGetFromId(SkillsGetNodeScratchF(hSkill), SkillsGetNodeScratchE(hSkill));
				if (ptTarget)
				{
					SkillsSetNodeFlags(hSkill, 1);
					UnitSetAnimSequencePos(ptUnit, 12);
					ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
					PathUnitSetPeriodicRecalc(ptUnit, 0);
					StepSnapToSquare(hPath);
					PathSetDistMax(hPath, 5);
					PathSetStopDistance(hPath, 1);
					PathSetTarget(hPath, 0);
					nX = 3 * nX - 2 * (int)D2CommonUnitGetX(ptTarget);
					nY = 3 * nY - 2 * (int)D2CommonUnitGetY(ptTarget);
					hRoom = (DWORD)D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptUnit), nX, nY);
					if (!hRoom || !DungeonRoomIsTown(hRoom))
					{
						PathSetTargetCoord(hPath, nX, nY);
						PathSetType(hPath, 11);
						PathSetSquareCountdown(hPath, 5);
						PathCompute(hPath, ptUnit);
					}
				}
			}
		}
		else
		{
			SoundInstCreateOrReuse(UnitSndGetFootstepSound(ptUnit, TRUE), ptUnit, 0, 0, 0);
			SoundInstCreateOrReuse(2517, ptUnit, 0, 0, 0);
		}
		return TRUE;
	}
	if (fMonster)
	{
		int nSequence = 0;

		if (nClass == 78)
			nSequence = 8;
		else if (nClass == 540)
			nSequence = (DWORD)UnitUtilGetDistance(ptUnit, nX, nY) < 2 ? 12 : 10;
		UnitSetAnimSequencePos(ptUnit, nSequence);
		ptUnit->nAnimLength = (ptUnit->nAnimLength & 0xFFFFFF00) + 256;
		return FALSE;
	}
	UnitSetAnimSequencePos(ptUnit, 10);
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
	hRoom = UnitGetPathRoom(ptUnit);
	if (fMonster)
	{
		if (nX && nY)
			CollisnClearPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(ptUnit), 256);
		PathSetCollisionMask(hPath, 256);
		PathSetCollisionTestMask(hPath, 15361);
		PathSetType(hPath, 2);
	}
	else
	{
		if (nX && nY)
			CollisnClearPattern(hRoom, nX, nY, PathGetCollisionPatternByUnit(ptUnit), 128);
		PathSetCollisionMask(hPath, 128);
		PathSetCollisionTestMask(hPath, 7177);
		PathSetType(hPath, 7);
	}
	if (UnitIsDead(ptUnit))
		PathReplaceCollisionMask(ptUnit, 0);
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
	dwMask = PathGetCollisionMask(hPath);
	dwWalk = ptUnit->eType != UNIT_MONSTER ? 128 : 256;
	if (dwMask == dwWalk)
		return;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	nX = hSkill ? (int)SkillsGetNodeScratchC(hSkill) : 0;
	nY = hSkill ? (int)SkillsGetNodeScratchD(hSkill) : 0;
	CollisnClearPattern(UnitGetPathRoom(ptUnit), nX, nY, PathGetCollisionPatternByUnit(ptUnit), dwWalk);
	UnitWarpToPoint(ptUnit, nX, nY, 0);
	SkillsBarSetPathWalking(ptUnit, nX, nY);
	D2CommonStatsUnitSetActiveStateBit(ptUnit, 54, FALSE);
}

static void __fastcall SkillsBarOnLeapUse(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	DWORD dwFlags;
	BOOL fMonster;

	hSkill = SkillsFindByKey(ptUnit, SKILL_LEAP);
	dwFlags = SkillsGetNodeFlags(hSkill);
	fMonster = ptUnit->eType == UNIT_MONSTER;
	if (!hSkill)
		return;
	if ((dwFlags & 256) && !SkillsBarUpdateLeap(ptUnit, hSkill, 1))
		return;
	if ((BYTE)dwFlags & 128)
	{
		SkillsBarSetLeapPath(ptUnit, hSkill);
		SkillsBarSetLeapParticles(ptUnit, hSkill);
		return;
	}
	if (!fMonster)
		SkillsSetNodeFlags(hSkill, 4096);
}

static BOOL __fastcall SkillsBarOnLeapAttackStart(UNIT *ptUnit, int nLevel)
{
	int nX;
	int nY;
	DWORD hSkill;
	UNIT *ptTarget;
	DWORD hRoom;

	hSkill = SkillsFindByKey(ptUnit, SKILL_LEAP_ATTACK);
	if (!hSkill)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	nX = 0;
	nY = 0;
	if (!SkillsGetFieldPastTarget(ptUnit, ptTarget, &nX, &nY))
	{
		if (ptTarget && UnitTestPositionClear(ptUnit, ptTarget, 0))
			return SkillsSetModeAtTarget(ptUnit, ptTarget);
		if (ptUnit->eType != UNIT_MONSTER)
			UnitSndPlayPlayerEvent(ptUnit, 18);
		return FALSE;
	}
	SoundInstCreateOrReuse(2518, ptUnit, 0, 0, 0);
	hRoom = UnitGetPathRoom(ptUnit);
	DWORD dwPattern = PathGetCollisionPatternByUnit(ptUnit);
	CollisnSetPattern(hRoom, nX, nY, dwPattern, 128);
	D2CommonStatsUnitSetActiveStateBit(ptUnit, 54, 1);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	if (ptTarget)
	{
		SkillsSetNodeScratchE(hSkill, ptTarget->eType);
		SkillsSetNodeScratchF(hSkill, ptTarget->dwId);
	}
	else
		SkillsSetNodeScratchE(hSkill, 6);
	SkillsSetNodeFlags(hSkill, 4224);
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

	hSkill = SkillsFindByKeyAnyItem(ptUnit, SKILL_LEAP_ATTACK);
	dwFlags = SkillsGetNodeFlags(hSkill);
	if (!hSkill)
		return;
	if (dwFlags & 256)
	{
		if (!SkillsBarUpdateLeap(ptUnit, hSkill, 1))
			return;
		dwType = SkillsGetNodeScratchE(hSkill);
		dwId = SkillsGetNodeScratchF(hSkill);
		ptTarget = NULL;
		if (dwType != 6)
			ptTarget = UnitGetFromId(dwId, dwType);
		if (!ptTarget)
			ptTarget = SkillsBarFindNextUnitNear(ptUnit);
		if (ptTarget)
		{
			UnitSetTarget(ptUnit, ptTarget);
			UnitTurnToFollowed(ptUnit, 0);
			dwState = UnitGetStateByte(ptUnit);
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
	SkillsSetNodeFlags(hSkill, 4096);
}

static void __fastcall SkillsBarOnBattleCryUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_BATTLECRY, 65535, (DWORD)nLevel, 0);
}

static void __fastcall SkillsBarOnWarCryUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_WARCRY, 65535, (DWORD)nLevel, 0);
	UnitAddOverlay(ptUnit, 170, 0);
}

static void __fastcall SkillsBarOnBattleCommandUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_BATTLECOMMAND, 65535, (DWORD)nLevel, 0);
}

static void __fastcall SkillsBarOnBattleOrdersUse(UNIT *ptUnit, int nLevel)
{
	ptUnit->dwFlags0 |= 64;
	SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_BATTLEORDERS, 65535, (DWORD)nLevel, 0);
}

static BOOL __fastcall SkillsBarOnGrimWardStart(UNIT *ptUnit, int nLevel)
{
	DWORD hSkill;
	UNIT *ptTarget;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (!hSkill || !ptTarget || !SkillsUnitTestGuardE(ptTarget))
		return FALSE;
	SkillsSetNodeScratchC(hSkill, D2CommonUnitGetX(ptTarget));
	SkillsSetNodeScratchD(hSkill, D2CommonUnitGetY(ptTarget));
	switch (((MONSTATS *)MonsterTblsGetStats(ptTarget->dwClassId))->OverlayHeight)
	{
	case 2:
		SkillsSetNodeScratchE(hSkill, 252);
		return TRUE;
	case 3:
		SkillsSetNodeScratchE(hSkill, 255);
		return TRUE;
	}
	SkillsSetNodeScratchE(hSkill, 249);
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

	hSkill = UnitGetSkillThirdCached(ptUnit);
	ptUnit->dwFlags0 |= 64;
	if (!hSkill)
		return;
	dwType = SkillsGetNodeScratchE(hSkill);
	switch (dwType)
	{
	case 249:
	case 252:
	case 255:
		break;
	default:
		return;
	}
	tPoint.dwX = SkillsGetNodeScratchC(hSkill);
	tPoint.dwY = SkillsGetNodeScratchD(hSkill);
	hRoom = D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptUnit), tPoint.dwX, tPoint.dwY);
	(void)CollisnFindSpawnPointNear(hRoom, &tPoint, 2, 4096, 1);
	memset(&tCreate, 0, sizeof(CMISSILEARGS));
	tCreate.dwFlags = 8193;
	tCreate.hSource = ptUnit;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = SkillsGetNodeScratchE(hSkill);
	tCreate.nX = (int)tPoint.dwX;
	tCreate.nY = (int)tPoint.dwY;
	MissileSpawnFromArgs(&tCreate);
	tCreate.dwMissile = 115;
	ptMissile = MissileSpawnFromArgs(&tCreate);
	if (ptMissile)
		SoundInstCreateOrReuse(2502, ptMissile, 0, 0, 0);
}

static BOOL __fastcall SkillsBarOnWhirlwindStart(UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;
	PATHPOINT *ptPoints;
	DWORD hSkill;
	PATH *hPath;
	UNIT *ptTarget;
	CHARSTATSTXT *ptStats;
	int nLength;
	BOOL fPlayer;
	DWORD dwTestMask;
	DWORD dwMask;

	hSkill = SkillsFindByKeyAnyItem(hUnit, SKILL_WHIRLWIND);
	fPlayer = hUnit->eType == UNIT_PLAYER;
	hPath = hUnit->ptPath;
	dwTestMask = fPlayer ? 7177 : 15361;
	dwMask = fPlayer ? 128 : 256;
	if (!hSkill)
		return FALSE;
	if (!SkillsGetAimPosition(hUnit, (DWORD *)&nX, (DWORD *)&nY))
		return FALSE;
	ptTarget = UnitFindPathTarget(hUnit);
	if (ptTarget && UnitTestPositionClear(hUnit, ptTarget, 0))
		return SkillsSetModeAtTarget(hUnit, ptTarget);
	PathSetCollisionTestMask(hPath, 3073);
	PathSetType(hPath, 7);
	if (!PathCompute(hPath, hUnit))
	{
		PathSetCollisionTestMask(hPath, dwTestMask);
		return FALSE;
	}
	if (fPlayer)
	{
		ptStats = (CHARSTATSTXT *)DataTblsGetCharStats(hUnit->dwClassId);
#line 1225
		D2ASSERT(ptStats);
		PathSetVelocity(hPath, (DWORD)ptStats->WalkVelocity << 8);
	}
	else
	{
#line 1228
		D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
		PathSetVelocity(hPath, (DWORD)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId))->nVelocity << 8);
	}
	PathSetCollisionTestMask(hPath, 1025);
	nLength = (int)PathGetSteps(hPath, &ptPoints);
#line 1240
	D2ASSERT(nLength);
	nX = ptPoints[nLength - 1].wX;
	nY = ptPoints[nLength - 1].wY;
	CollisnSetPattern(UnitGetPathRoom(hUnit), nX, nY, PathGetCollisionPatternByUnit(hUnit), dwMask);
	D2CommonStatsUnitSetActiveStateBit(hUnit, 54, 1);
	SkillsSetNodeFlags(hSkill, 1);
	SkillsSetNodeScratchC(hSkill, nX);
	SkillsSetNodeScratchD(hSkill, nY);
	SoundInstCreateOrReuse(2531, hUnit, 0, 0, 0);
	SkillsCreateDelayEvent(hUnit);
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
	dwDirection = PathGetFacingRaw((DWORD)hPath) & 255;
	if (dwPreDraw)
		nTurned = (int)(dwDirection + 21) % 64;
	else
		nTurned = (int)(dwDirection + 42) % 64;
	PathSetFacingImmediate(hPath, nTurned);
	if (D2GfxGetPerspective())
	{
		D2GfxScaleProjectPointDepth(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), 96, &nScreenX, &nScreenY, 0);
		nScreenX += ScrollGetOffsetX();
		nScreenY += ScrollGetOffsetY();
	}
	else
	{
		nScreenX = UnitGetScreenX(ptUnit);
		nScreenY = UnitGetScreenY(ptUnit);
	}
	GfxUnitDraw(ptUnit, dwLight, (int)nScreenX, (int)nScreenY, ptUnit->eType == UNIT_PLAYER, 0);
	PathSetFacingImmediate(hPath, dwDirection);
}

static void __fastcall SkillsBarOnWhirlwindUse(UNIT *ptUnit, int nLevel)
{
	int nY;
	DWORD hSkill;
	PATH *hPath;
	int nX;
	DWORD dwFlags;
	BOOL fPlayer;
	DWORD dwMask;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, SKILL_WHIRLWIND);
	hPath = ptUnit->ptPath;
	fPlayer = ptUnit->eType == UNIT_PLAYER;
	dwMask = fPlayer ? 128 : 256;
	if (!hSkill)
		return;
	nX = (int)SkillsGetNodeScratchC(hSkill);
	nY = (int)SkillsGetNodeScratchD(hSkill);
	dwFlags = SkillsGetNodeFlags(hSkill);
	if ((dwFlags & 3) == 3)
	{
		D2CommonStatsUnitSetActiveStateBit(ptUnit, 54, 0);
		CollisnClearPattern(UnitGetPathRoom(ptUnit), nX, nY, PathGetCollisionPatternByUnit(ptUnit), dwMask);
		PathSetCollisionMask(hPath, dwMask);
		PathSetCollisionTestMask(hPath, fPlayer ? 7177 : 15361);
		SkillsSetNodeFlags(hSkill, 0);
		SoundInstStopByHandle(UnitSndFindInstanceInGroup(ptUnit, 2531));
		return;
	}
	if ((BYTE)dwFlags & 1)
	{
		UnitSetAnimSequencePos(ptUnit, 3);
		ptUnit->nAnimLength = 1280;
	}
}

void __fastcall SkillsBarOnWhirlwindEnd(UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD dwFlags;

	hSkill = SkillsFindByKeyAnyItem(ptUnit, SKILL_WHIRLWIND);
	if (!hSkill)
		return;
	dwFlags = SkillsGetNodeFlags(hSkill);
	if ((BYTE)dwFlags & 1)
		SkillsSetNodeFlags(hSkill, dwFlags | 2);
	SoundInstStopByHandle(UnitSndFindInstanceInGroup(ptUnit, 2531));
	D2CommonStatsUnitSetActiveStateBit(ptUnit, 54, 0);
}

void __fastcall SkillsBarOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
	const SKILLCLASS *ptSkill;
	DWORD hSkill;
	DWORD dwLight;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	nSkillId -= SKILL_BARBARIAN_FIRST;
#line 1507
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_BARBARIAN_SKILLS);
	if (!hSkill)
		return;
	if (sgatBarbarianSkills[nSkillId].dwMissile != 65535)
	{
		SkillsSpawnMissileTowardAim(ptUnit, sgatBarbarianSkills[nSkillId].dwMissile, (DWORD)nLevel);
		ptUnit->dwFlags0 |= 64;
	}
	if (sgatBarbarianSkills[nSkillId].pfnDo)
		sgatBarbarianSkills[nSkillId].pfnDo(ptUnit, nLevel);
	else
		ptUnit->dwFlags0 |= 64;
	dwLight = SkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
}

void __fastcall SkillsBarOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
	const SKILLCLASS *ptSkill;

	nSkillId -= SKILL_BARBARIAN_FIRST;
#line 1535
	D2ASSERT(nSkillId >= 0 && nSkillId < NUM_BARBARIAN_SKILLS);
	if (sgatBarbarianSkills[nSkillId].pfnStart && !sgatBarbarianSkills[nSkillId].pfnStart(ptUnit, nLevel))
	{
		UnitSetSkillThirdCached(ptUnit, 0);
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
