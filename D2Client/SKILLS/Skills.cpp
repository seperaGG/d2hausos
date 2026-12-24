#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Skills\\Skills.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "D2Macros.h"

#define NUM_COMMON_SKILLS			6
#define NUM_SKILL_CLASSES			10
#define MISSILEARRAY_TABLE_LENGTH	7

#define SKILLS_AROUND_X			{ 0, -1, -2, -1, 0, 1, 2, 1 }
#define SKILLS_AROUND_Y			{ 2, 1, 0, -1, -2, -1, 0, 1 }

#define SKILLS_CIRCLE_X \
	{ 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, \
	  -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, \
	  -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29 }
#define SKILLS_CIRCLE_Y \
	{ 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, \
	  16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, \
	  -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2 }

void __fastcall SkillsCalcStepLonger(int *pnX, int *pnY);
void __fastcall SkillsCalcStepTurnShort(int *pnX, int *pnY);
UNIT * __fastcall SkillsSpawnMissileTowardAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel);
UNIT * __fastcall SkillsSpawnMissileAtAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel);
BOOL __fastcall SkillsTestWeaponUsable(UNIT *ptUnit);
void __stdcall SkillsSetMissilePaceToAim(UNIT *ptMissile, UNIT *ptOwner);
void __fastcall SkillsSetUnitMissileLight(UNIT *ptUnit, DWORD dwMissile);
static BOOL __fastcall SkillsChartOnAttackStart(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsChartOnLeftHandSwingStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsChartOnWeaponAttackUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsChartOnThrowStart(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsChartOnThrowUse(UNIT *ptUnit, int nLevel);
static BOOL __fastcall SkillsChartOnUnsummonStart(UNIT *ptUnit, int nLevel);
void __fastcall SkillsOnSelectedSkillUse(UNIT *ptUnit);
void __fastcall SkillsOnModeStartAtUnit(UNIT *ptUnit, UNITMODEARGS *ptArgs);
static void __fastcall SkillsOnSkillStart(UNIT *ptUnit, int nSkillId, int nItemId, int nLevel);
static void __fastcall SkillsSetAttackOrLeftHandSwing(UNIT *ptUnit, UNITMODEARGS *ptArgs);
void __fastcall SkillsOnModeStartAtPlace(UNIT *ptUnit, UNITMODEARGS *ptArgs);
void __fastcall SkillsSpawnMissileCircleAtUnit(UNIT *ptUnit, UNIT *ptCenter, DWORD dwMissile, DWORD dwMissile2, DWORD dwLevel, DWORD dwVelocity);
static void __fastcall SkillsSpawnMissileCircle(CMISSILEARGS *ptCreate, CMISSILEARGS *ptCreate2);
void __fastcall SkillsSpawnMissileRings(int nMissiles, CMISSILEARGS *ptCreate);
void __fastcall SkillsUpdateActiveStates(UNIT *ptUnit);
UNIT * __fastcall SkillsSpawnMissileTeleport(UNIT *ptUnit, int nLevel, int nX, int nY);
void __fastcall SkillsSpawnMissileSpread(UNIT *ptUnit, CMISSILEARGS *ptCreate, int nSpread, int nCount);
static void __fastcall SkillsSetMissileFacing(UNIT *ptMissile, DWORD dwTurn);
UNIT * __fastcall SkillsFindNextTarget(SKILLFINDTARGET *ptTarget);
static void __fastcall SkillsFindUnitsNearPoint(SKILLFINDTARGET *ptTarget, UNITFINDDATA *ptFind);
int __fastcall SkillsCountUnitsNearPoint(SKILLFINDTARGET *ptTarget);
BOOL __fastcall SkillsSetModeAtTarget(UNIT *ptUnit, UNIT *ptTarget);
UNIT * __fastcall SkillsFindNextUnitInRange(UNIT *ptUnit, DWORD dwUnitId, int nRange, DWORD dwFlags);
int __fastcall SkillsCountUnitsInRange(UNIT *ptUnit, int nRange);
DWORD __fastcall SkillsGetMaskForWeaponClass(UNIT *ptUnit);
void __fastcall SkillsSetMissileSlowerByPercent(UNIT *ptMissile, int nPercent);
void __fastcall SkillsSpawnMissilesAroundAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwCount, DWORD dwSpread, DWORD dwLevel);
void __fastcall SkillsCreateDelayEvent(UNIT *ptUnit);
static void __fastcall SkillsOnDelayEnd(UNIT *ptUnit, DWORD dwUnused2);
static const SKILLCHART sgatSkillChart[NUM_COMMON_SKILLS] =
{
	{ SkillsChartOnAttackStart, SkillsChartOnWeaponAttackUse },
	{ NULL, NULL },
	{ SkillsChartOnThrowStart, SkillsChartOnThrowUse },
	{ SkillsChartOnUnsummonStart, NULL },
	{ SkillsChartOnThrowStart, SkillsChartOnThrowUse },
	{ SkillsChartOnLeftHandSwingStart, SkillsChartOnWeaponAttackUse },
};

static const SKILLRANGE sgatSkillRanges[NUM_SKILL_CLASSES] =
{
	{ 6, 30 },
	{ 36, 30 },
	{ 66, 30 },
	{ 96, 30 },
	{ 126, 30 },
	{ 156, 61 },
	{ 217, 4 },
	{ 221, 30 },
	{ 251, 30 },
	{ 281, 38 },
};

static const int sganSignX[4] =
{
	-1,
	1,
	1,
	-1,
};

static const int sganSignY[4] =
{
	-1,
	-1,
	1,
	1,
};

static const int sganRingA[MISSILEARRAY_TABLE_LENGTH] =
{
	18,
	20,
	17,
	20,
	15,
	19,
	18,
};

static const int sganRingB[MISSILEARRAY_TABLE_LENGTH] =
{
	8,
	2,
	11,
	4,
	13,
	6,
	9,
};

static const int sganRingX[MISSILEARRAY_TABLE_LENGTH + 1] =
{
	20,
	-20,
	0,
	0,
	14,
	-14,
	-14,
	14,
};

static const int sganRingY[MISSILEARRAY_TABLE_LENGTH + 1] =
{
	0,
	0,
	20,
	-20,
	14,
	14,
	-14,
	-14,
};

void __fastcall SkillsEMonUpdateRiding(UNIT *ptUnit);
void __fastcall SkillsEMonUpdateTrail(UNIT *hUnit);
void __fastcall SkillsDruidUpdateHurricane(UNIT *ptUnit);
void __fastcall SkillsDruidUpdateArmageddon(UNIT *ptUnit);

static const SKILLSTATEDO scptActiveStateChart[8] =
{
	{ 62, SkillsItemOnActiveState },
	{ 47, SkillsPalUpdateSanctuary },
	{ 88, SkillsSorUpdateShiverArmor },
	{ 143, SkillsEMonUpdateRiding },
	{ 150, SkillsEMonUpdateTrail },
	{ 144, SkillsDruidUpdateHurricane },
	{ 145, SkillsDruidUpdateArmageddon },
	{ 0, NULL },
};

PFNSKILLPASSON sgpfnSkillPassOn[NUM_SKILL_CLASSES][2] =
{
	{ SkillsAmaOnSkillStart, SkillsAmaOnSkillUse },
	{ SkillsSorOnSkillStart, SkillsSorOnSkillUse },
	{ SkillsNecOnSkillStart, SkillsNecOnSkillUse },
	{ SkillsPalOnSkillStart, SkillsPalOnSkillUse },
	{ SkillsBarOnSkillStart, SkillsBarOnSkillUse },
	{ SkillsMonOnSkillStart, SkillsMonOnSkillUse },
	{ SkillsItemOnStart, SkillsItemOnUse },
	{ SkillsDruidOnSkillStart, SkillsDruidOnSkillUse },
	{ SkillsAssOnSkillStart, SkillsAssOnSkillUse },
	{ SkillsEMonOnSkillStart, SkillsEMonOnSkillUse },
};

void __fastcall SkillsCalcStepLonger(int *pnX, int *pnY)
{
	int nSquare;

	nSquare = *pnY * *pnY + *pnX * *pnX;
	if (nSquare < 4)
	{
		*pnX = *pnX * 4;
		*pnY = *pnY << 2;
		nSquare = *pnY * *pnY + *pnX * *pnX;
	}
	if (nSquare < 16)
	{
		*pnX = *pnX * 2;
		*pnY = *pnY << 1;
	}
}

void __fastcall SkillsCalcStepTurnShort(int *pnX, int *pnY)
{
	int nX;
	int nY;

	nY = *pnY;
	nX = -*pnX;
	while (nX * nX + nY * nY > 3)
	{
		nY = nY / 2;
		nX = nX / 2;
	}
	*pnX = nY;
	*pnY = nX;
}

static inline void SkillsFindAim(UNIT *ptUnit, int *pnX, int *pnY)
{
	UNIT *ptTarget;
	int nDir;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		*pnX = (int)D2CommonUnitGetX(ptTarget);
		*pnY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		PATH *ptPath = ptUnit->ptPath;

		*pnX = (int)PathGetTargetXRaw((DWORD)ptPath);
		*pnY = (int)PathGetTargetYRaw((DWORD)ptPath);
	}
	if (!*pnX || !*pnY)
	{
		nDir = UnitGetPathFlagByte(ptUnit) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			*pnX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
			*pnY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
		}
	}
}

UNIT * __fastcall SkillsSpawnMissileTowardAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel)
{
	int nX;
	int nY;
	char szMessage[52];

	SkillsFindAim(ptUnit, &nX, &nY);
	if (!nX || !nY)
	{
#line 109
		D2WARNMSG((const char *)DataArraysSprintf(szMessage, "Missile %d fired with zero target", dwMissile));
	}
	if (!nX && !nY)
		return NULL;
	return MissileSpawnTowardsPosition(ptUnit, dwMissile, nX, nY, dwLevel);
}

UNIT * __fastcall SkillsSpawnMissileAtAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel)
{

	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;
	char szMessage[52];
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		PATH *ptPath = ptUnit->ptPath;

		nX = (int)PathGetTargetXRaw((DWORD)ptPath);
		nY = (int)PathGetTargetYRaw((DWORD)ptPath);
	}
	if (!nX || !nY)
	{
		nDir = UnitGetPathFlagByte(ptUnit) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
			nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
		}
	}
	if (!nX || !nY)
	{
#line 122
		D2WARNMSG((const char *)DataArraysSprintf(szMessage, "Missile %d fired with zero target", dwMissile));
	}
	if (!nX && !nY)
		return NULL;
	if (UnitUtilGetDistanceRaw((DWORD)ptUnit, (DWORD)nX, (DWORD)nY) > 100)
		return NULL;
	return MissileSpawnAtPosition(ptUnit, dwMissile, nX, nY, dwLevel);
}

BOOL __fastcall SkillsTestWeaponUsable(UNIT *ptUnit)
{
	UNIT *ptWeapon;
	UNIT *ptItem;
	DWORD hInventory;
	BOOL fWeaponOnly;

	if (ptUnit->eType != UNIT_PLAYER)
		return TRUE;
	ptWeapon = (UNIT *)UnitGetActiveWeapon(ptUnit, FALSE);
	fWeaponOnly = TRUE;
	if (!ptWeapon)
		return fWeaponOnly;
	if (ITEMSGetShoots(ptWeapon))
	{
		fWeaponOnly = FALSE;
		if (!D2CommonSkillsGetNodeType(UnitGetSkillThirdCached(ptUnit)) && StatsGetTotalValue(ptWeapon, 157))
			return TRUE;
	}
	hInventory = ptUnit->ptInventory;
	ptItem = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
	if (ptItem && (!fWeaponOnly || ptItem == ptWeapon) && (ITEMSGetTypeStackable(ptItem) || ITEMSGetTypeThrowable(ptItem) || StatsGetTotalValue(ptItem, 125)))
		return ITEMSValidateQuantity(ptItem);
	ptItem = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
	if (ptItem && (!fWeaponOnly || ptItem == ptWeapon) && (ITEMSGetTypeStackable(ptItem) || ITEMSGetTypeThrowable(ptItem) || StatsGetTotalValue(ptItem, 125)))
		return ITEMSValidateQuantity(ptItem);
	return FALSE;
}

void __stdcall SkillsSetMissilePaceToAim(UNIT *ptMissile, UNIT *ptOwner)
{
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;
	int nDistance;

	ptTarget = UnitFindPathTarget(ptOwner);
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		PATH *ptPath = ptOwner->ptPath;

		nX = (int)PathGetTargetXRaw((DWORD)ptPath);
		nY = (int)PathGetTargetYRaw((DWORD)ptPath);
	}
	if (!nX || !nY)
	{
		nDir = UnitGetPathFlagByte(ptOwner) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			nX = (int)D2CommonUnitGetX(ptOwner) + anAroundX[nDir];
			nY = (int)D2CommonUnitGetY(ptOwner) + anAroundY[nDir];
		}
	}
	nDistance = UnitUtilGetDistance(ptOwner, nX, nY);
	if (nDistance < 1)
		nDistance = 1;
	UnitSetMissileAnimRate(ptMissile, 2560 / nDistance);
	MissileSetRangeLeft(ptMissile, nDistance + 2);
	ptMissile->nAnimPos = 512;
}

void __fastcall SkillsSetUnitMissileLight(UNIT *ptUnit, DWORD dwMissile)
{
	MISSILESTXT *ptMissileTxt;
	LIGHT *ptLight;
	LIGHT *ptOld;

	ptMissileTxt = (MISSILESTXT *)MissileTblsGetMissile(dwMissile);
	if (!ptMissileTxt->Light)
		return;
	ptLight = DLightMapCreateLight(ptUnit, 1, 1, 255, ptMissileTxt->Red, ptMissileTxt->Green, ptMissileTxt->Blue);
	DLightMapSetRadius(ptLight, ptMissileTxt->Light);
	ptOld = (LIGHT *)SkillsExchangeSelected(ptUnit, ptLight);
	if (ptOld)
		DLightMapDestroyLight(ptOld);
}

static BOOL __fastcall SkillsChartOnAttackStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptWeapon;

	if (COMPOSITIsRangedAttack(ptUnit))
	{
		(void)D2CommonSkillsGetNodeType(UnitGetSkillThirdCached(ptUnit));
		if (!SkillsTestWeaponUsable(ptUnit))
			return FALSE;
	}
	else
	{
		ptWeapon = (UNIT *)UnitGetActiveWeapon(ptUnit, FALSE);
		if (ptWeapon && D2CommonITEMSGetType(ptWeapon) == 38)
			return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall SkillsChartOnLeftHandSwingStart(UNIT *ptUnit, int nLevel)
{
	return TRUE;
}

static void __fastcall SkillsChartOnWeaponAttackUse(UNIT *ptUnit, int nLevel)
{
	DWORD dwMissile;

	ptUnit->dwFlags0 |= 64;
	if (COMPOSITIsRangedAttack(ptUnit))
	{
		if (!SkillsTestWeaponUsable(ptUnit))
			return;
		dwMissile = SkillsGetRangedAttackCost(ptUnit);
		if (dwMissile == 65535)
			return;
		SkillsSpawnMissileTowardAim(ptUnit, dwMissile, 1);
	}
	else
		FriendlyNothingFourth((DWORD)ptUnit, (DWORD)UnitFindPathTarget(ptUnit));
}

static BOOL __fastcall SkillsChartOnThrowStart(UNIT *ptUnit, int nLevel)
{
	if (!SkillsTestWeaponUsable(ptUnit))
		return FALSE;
	return UnitGetActiveWeapon(ptUnit, FALSE) != 0;
}

static void __fastcall SkillsChartOnThrowUse(UNIT *ptUnit, int nLevel)
{
	UNIT *ptWeapon;
	DWORD dwMissile;
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;

	if (!SkillsTestWeaponUsable(ptUnit))
		return;
	ptUnit->dwFlags0 |= 64;
	ptWeapon = (UNIT *)UnitGetActiveWeapon(ptUnit, FALSE);
	if (!ptWeapon)
		return;
	dwMissile = ITEMSGetTypeMissileType(ptWeapon);
	if (D2CommonITEMSGetType(ptWeapon) == 38)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			nX = (int)D2CommonUnitGetX(ptTarget);
			nY = (int)D2CommonUnitGetY(ptTarget);
		}
		else
		{
			PATH *ptPath = ptUnit->ptPath;

			nX = (int)PathGetTargetXRaw((DWORD)ptPath);
			nY = (int)PathGetTargetYRaw((DWORD)ptPath);
		}
		if (!nX || !nY)
		{
			nDir = UnitGetPathFlagByte(ptUnit) >> 3;
			{
				int anAroundX[8] = SKILLS_AROUND_X;
				int anAroundY[8] = SKILLS_AROUND_Y;
				nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
				nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
			}
		}
		MissileSpawnWithParticles(ptUnit, dwMissile, (DWORD)nX, (DWORD)nY, 1, 0);
	}
	else
		SkillsSpawnMissileTowardAim(ptUnit, dwMissile, 1);
}

static BOOL __fastcall SkillsChartOnUnsummonStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && ptTarget->eType == UNIT_MONSTER && RosterPetsGetOwnerId(ptTarget->dwId) == ptUnit->dwId)
	{
		switch (RosterPetsGetKind(ptTarget->dwId))
		{
		case 3:
		case 4:
		case 5:
		case 6:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
			return TRUE;
		}
	}
	return FALSE;
}

void __fastcall SkillsOnSelectedSkillUse(UNIT *ptUnit)
{
	DWORD hSkill;
	int nSkillId;
	int nLevel;
	PFNSKILLDO pfnDo;
	LIGHT *ptLight;
	int i;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
	nSkillId = (int)D2CommonSkillsGetNodeType(hSkill);
	nLevel = (int)SkillsCalcNodeLevel(ptUnit, hSkill, 1);
	if (nSkillId < NUM_COMMON_SKILLS)
	{
		pfnDo = sgatSkillChart[nSkillId].pfnDo;
		if (pfnDo)
			pfnDo(ptUnit, nLevel);
		else
			ptUnit->dwFlags0 |= 64;
		ptLight = (LIGHT *)SkillsExchangeSelected(ptUnit, 0);
		if (ptLight)
			DLightMapDestroyLight(ptLight);
		return;
	}
	for (i = 0; i < NUM_SKILL_CLASSES; i++)
	{
		if (nSkillId < sgatSkillRanges[i].nFirst + sgatSkillRanges[i].nCount)
		{
#line 540
			D2ASSERT(sgpfnSkillPassOn[i][1]);
			sgpfnSkillPassOn[i][1](ptUnit, nSkillId, nLevel);
			return;
		}
	}
}

void __fastcall SkillsOnModeStartAtUnit(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	UNIT *ptTarget;
	DWORD eTOU;

	if (UnitIsBarbarian(ptUnit) && ptUnit->eType != UNIT_MONSTER)
		SkillsSetAttackOrLeftHandSwing(ptUnit, ptArgs);
	eTOU = ptArgs->field_08;
	ptTarget = UnitGetFromId(ptArgs->field_0c, eTOU);
	if (ptTarget)
	{
		UnitSetTarget(ptUnit, ptTarget);
		UnitTurnToFollowed(ptUnit, 0);
		SkillsOnSkillStart(ptUnit, (int)ptArgs->field_00, ptArgs->field_04, ptArgs->field_10);
		return;
	}
	UnitModeDispatchByType(7, ptUnit, NULL, 0);
#line 868
	D2CommonLoggingWrite(1, 2, 4, 64, D2_THIS_FILE, __LINE__, "StartsStartSkillID - Invalid Target");
}

static DWORD SkillsPickPlayerAttackMode(UNIT *ptUnit)
{
	UNIT *ptTarget;
	DWORD dwMode;
	BOOL fDraw;
	MONSTATS *ptMonStats;
	DWORD dwWeapon;
	DWORD dwLocation;
	DWORD dwPrimary;

	dwMode = 7;
	ptTarget = UnitFindPathTarget(ptUnit);
	fDraw = TRUE;
	if (ptTarget && ptTarget->eType == UNIT_MONSTER)
	{
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptTarget->dwClassId);
		if (ptMonStats->Height == 2)
		{
			dwMode = 8;
			fDraw = FALSE;
		}
		if (ptMonStats->Height == 1)
			fDraw = FALSE;
	}
	if (COMPOSITIsRangedAttack(ptUnit))
	{
		dwMode = 7;
		fDraw = FALSE;
	}
	if (!INVENTORYGetWeapon(ptUnit->ptInventory, &dwWeapon, &dwLocation, &dwPrimary))
		dwMode = 7;
	else if (fDraw && SeedRand(&ptUnit->tSeed, 64) < 32)
		dwMode = 8;
	return dwMode;
}

static void __fastcall SkillsOnSkillStart(UNIT *ptUnit, int nSkillId, int nItemId, int nLevel)
{
	SKILLSTXT *ptSkillData;
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;
	DWORD dwMask;
	DWORD hSkill;
	DWORD dwMode;
	UNITMODEARGS tArgs;
	PFNSKILLSTART pfnStart;
	int i;

	ptSkillData = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
#line 649
	D2ASSERT(ptSkillData);
	if (ptSkillData->LineOfSight)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			nX = (int)D2CommonUnitGetX(ptTarget);
			nY = (int)D2CommonUnitGetY(ptTarget);
		}
		else
		{
			PATH *ptPath = ptUnit->ptPath;

			nX = (int)PathGetTargetXRaw((DWORD)ptPath);
			nY = (int)PathGetTargetYRaw((DWORD)ptPath);
		}
		if (!nX || !nY)
		{
			nDir = UnitGetPathFlagByte(ptUnit) >> 3;
			{
				int anAroundX[8] = SKILLS_AROUND_X;
				int anAroundY[8] = SKILLS_AROUND_Y;
				nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
				nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
			}
		}
		switch (ptSkillData->LineOfSight)
		{
		case 1:
			dwMask = 4;
			break;
		case 2:
			dwMask = 7177;
			break;
		case 3:
			dwMask = 384;
			break;
		case 4:
			dwMask = 2052;
			break;
		case 5:
			dwMask = 2053;
			break;
		default:
			return;
		}
		if (!SkillsAddFieldB(nX, nY, ptUnit, dwMask))
			return;
	}
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && ((SKILLSTXT *)DataTblsGetSkill(nSkillId))->SearchEnemyXY && ptTarget->eType == UNIT_MONSTER && ptTarget->dwMode == 12)
	{
		switch (nSkillId)
		{
		case 70:
		case 74:
		case 80:
		case 83:
		case 95:
		case 131:
		case 142:
		case 150:
		case 285:
			break;
		case 181:
			if (ptUnit->eType != UNIT_MONSTER)
				return;
			break;
		default:
			return;
		}
	}
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill || (int)D2CommonSkillsGetNodeType(hSkill) != nSkillId)
	{
		hSkill = D2CommonOrdinal10949((DWORD)ptUnit, nSkillId, nItemId);
		if (!hSkill)
		{
			SkillsAddSkill(ptUnit, nSkillId);
			hSkill = D2CommonOrdinal10949((DWORD)ptUnit, nSkillId, nItemId);
			if (nLevel > 20)
			{
				SkillsSetSkillLevel(ptUnit, nSkillId, 20, 0);
				SkillsSetSkillBonus(ptUnit, nSkillId, nLevel - 20);
			}
			else
				SkillsSetSkillLevel(ptUnit, nSkillId, nLevel, 0);
#line 693
			D2ASSERT(hSkill);
		}
		UnitSetSkillThirdCached(ptUnit, hSkill);
	}
	if (nItemId != -1)
	{
		int nChargedItem;
		int nChargedSkill;
		int nCharges;

		if (!SkillsGetNodeItemData(hSkill, &nChargedItem, &nChargedSkill, &nLevel, &nCharges) || !nCharges)
			return;
	}
	if (ptUnit != UnitGetPlayer())
	{
		if (nLevel > 20)
		{
			SkillsSetSkillLevel(ptUnit, nSkillId, 20, 0);
			SkillsSetSkillBonus(ptUnit, nSkillId, nLevel - 20);
		}
		else
			SkillsSetSkillLevel(ptUnit, nSkillId, nLevel, 0);
	}
	else
		nLevel = (int)SkillsCalcNodeLevel(ptUnit, hSkill, 1);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && !ptSkillData->TargetAlly && UnitTestSelectAlly(ptUnit, ptTarget))
		return;
	if (!ptSkillData->InTown && DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
	{
		UnitSetSkillThirdCached(ptUnit, 0);
		memset(&tArgs, 0, sizeof(UNITMODEARGS));
		UnitModeDispatchByType(7, ptUnit, &tArgs, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndPlayPlayerEvent(ptUnit, 23);
		return;
	}
	if (ptUnit->eType == UNIT_PLAYER && nSkillId == 0)
		dwMode = SkillsPickPlayerAttackMode(ptUnit);
	else
		dwMode = SkillsGetNodeModeIfAny(ptUnit, hSkill);
	if (dwMode)
		UnitSndChangeMode(ptUnit, dwMode);
	else if (!StatsGetState(ptUnit, 12) || (nSkillId != 41 && nSkillId != 230 && nSkillId != 266))
	{
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndChangeMode(ptUnit, 1);
		if (ptUnit->eType == UNIT_MONSTER)
			UnitSndChangeMode(ptUnit, 1);
	}
	if (nSkillId >= NUM_COMMON_SKILLS)
	{
		for (i = 0; i < NUM_SKILL_CLASSES; i++)
		{
			if (nSkillId < sgatSkillRanges[i].nFirst + sgatSkillRanges[i].nCount)
			{
#line 790
				D2ASSERT(sgpfnSkillPassOn[i][0]);
				sgpfnSkillPassOn[i][0](ptUnit, nSkillId, nLevel);
				return;
			}
		}
#line 795
		D2ASSERT(0);
	}
	else
	{
		pfnStart = sgatSkillChart[nSkillId].pfnStart;
		if (pfnStart && !pfnStart(ptUnit, nLevel))
		{
			UnitSetSkillThirdCached(ptUnit, 0);
			if (ptUnit->eType == UNIT_PLAYER)
				UnitSndChangeMode(ptUnit, 1);
			if (ptUnit->eType == UNIT_MONSTER)
				UnitSndChangeMode(ptUnit, 1);
		}
	}
}

static void __fastcall SkillsSetAttackOrLeftHandSwing(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	DWORD hInventory;
	UNIT *ptLeft;
	UNIT *ptRight;
	DWORD hSkill;

	if (ptArgs->field_00)
		return;
	hInventory = (DWORD)ptUnit->ptInventory;
	ptLeft = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
	if (ptLeft && (!D2CommonITEMSTestEffectsActive(ptLeft) || D2CommonITEMSGetType(ptLeft) == 38))
		ptLeft = NULL;
	ptRight = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
	if (ptRight && (!D2CommonITEMSTestEffectsActive(ptRight) || D2CommonITEMSGetType(ptRight) == 38))
		ptRight = NULL;
	if (!D2CommonITEMSIsWeapon(ptLeft) || !D2CommonITEMSIsWeapon(ptRight))
		return;
	hSkill = SkillsFindByKey(ptUnit, 0);
	if (!SkillsGetNodeScratchF(hSkill))
	{
		ptArgs->field_00 = 5;
		SkillsSetNodeScratchF(hSkill, 5);
		hSkill = SkillsFindByKey(ptUnit, 5);
	}
	else
		SkillsSetNodeScratchF(hSkill, 0);
	UnitSetSkillThirdCached(ptUnit, hSkill);
}

void __fastcall SkillsOnModeStartAtPlace(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	DWORD dwX;
	DWORD dwY;

	dwX = ptArgs->field_08;
	dwY = ptArgs->field_0c;
	if (UnitIsBarbarian(ptUnit))
		SkillsSetAttackOrLeftHandSwing(ptUnit, ptArgs);
	PathSetTargetCoord(ptUnit->ptPath, dwX, dwY);
	UnitPathSetExtra(ptUnit, dwX, dwY);
	UnitSetTarget(ptUnit, 0);
	SkillsOnSkillStart(ptUnit, (int)ptArgs->field_00, ptArgs->field_04, ptArgs->field_10);
}

void __fastcall SkillsSpawnMissileCircleAtUnit(UNIT *ptUnit, UNIT *ptCenter, DWORD dwMissile, DWORD dwMissile2, DWORD dwLevel, DWORD dwVelocity)
{
	CMISSILEARGS tCreate;
	CMISSILEARGS tCreate2;
	int i;
	memset(&tCreate, 0, sizeof(CMISSILEARGS));
	tCreate.dwFlags = 3;
	tCreate.nX = (int)D2CommonUnitGetX(ptCenter);
	tCreate.nY = (int)D2CommonUnitGetY(ptCenter);
	tCreate.hSource = ptUnit;
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = (int)dwLevel;
	if (dwVelocity)
	{
		tCreate.dwFlags |= 4;
		tCreate.nVelocity = (int)dwVelocity;
	}
	if (dwMissile2 == 65535)
	{
		SkillsSpawnMissileCircle(&tCreate, NULL);
		return;
	}
	for (i = 0; i < (int)(sizeof(CMISSILEARGS) / sizeof(DWORD)); i++)
		((DWORD *)&tCreate2)[i] = ((DWORD *)&tCreate)[i];
	tCreate2.dwMissile = dwMissile2;
	SkillsSpawnMissileCircle(&tCreate, &tCreate2);
}

static void __fastcall SkillsSpawnMissileCircle(CMISSILEARGS *ptCreate, CMISSILEARGS *ptCreate2)
{
	int anX[64] = SKILLS_CIRCLE_X;
	int anY[64] = SKILLS_CIRCLE_Y;
	int i;

	if (ptCreate2)
	{
		for (i = 0; i < 64; i++)
		{
			if (SeedRand(&ptCreate->hSource->tSeed, 6))
			{
				ptCreate->nDX = anX[i];
				ptCreate->nDY = anY[i];
				MissileSpawnFromArgs(ptCreate);
			}
			else
			{
				ptCreate2->nDX = anX[i];
				ptCreate2->nDY = anY[i];
				MissileSpawnFromArgs(ptCreate2);
			}
		}
		return;
	}
	for (i = 0; i < 64; i++)
	{
		ptCreate->nDX = anX[i];
		ptCreate->nDY = anY[i];
		if (ptCreate->dwMissile == 176)
			ptCreate->dwFlags ^= 16384;
		MissileSpawnFromArgs(ptCreate);
	}
}

void __fastcall SkillsSpawnMissileRings(int nMissiles, CMISSILEARGS *ptCreate)
{
	int nRing;
	int nSign;

#line 980
	D2ASSERT((nMissiles - 1) / 5 <= MISSILEARRAY_TABLE_LENGTH);
	ptCreate->nDX = sganRingX[MISSILEARRAY_TABLE_LENGTH];
	ptCreate->nDY = sganRingY[MISSILEARRAY_TABLE_LENGTH];
	MissileSpawnFromArgs(ptCreate);
	nMissiles--;
	for (nRing = 0; nRing < MISSILEARRAY_TABLE_LENGTH; nRing++)
	{
		if (!nMissiles)
			break;
		for (nSign = 0; nSign < 4; nSign++)
		{
			if (nMissiles <= 0)
				break;
			ptCreate->nDX = sganRingA[nRing] * sganSignX[nSign];
			ptCreate->nDY = sganRingB[nRing] * sganSignY[nSign];
			MissileSpawnFromArgs(ptCreate);
			ptCreate->nDX = sganRingB[nRing] * sganSignX[nSign];
			ptCreate->nDY = sganRingA[nRing] * sganSignY[nSign];
			MissileSpawnFromArgs(ptCreate);
			nMissiles -= 2;
		}
		ptCreate->nDX = sganRingX[nRing];
		ptCreate->nDY = sganRingY[nRing];
		MissileSpawnFromArgs(ptCreate);
		nMissiles--;
	}
}

void __fastcall SkillsUpdateActiveStates(UNIT *ptUnit)
{
	int i;

	if (!StatsUnitTestHasAction(ptUnit))
		return;
	for (i = 0; scptActiveStateChart[i].nState; i++)
	{
		if (StatsGetState(ptUnit, scptActiveStateChart[i].nState))
		{
#line 1059
			D2ASSERT(scptActiveStateChart[i].pfnDo);
			scptActiveStateChart[i].pfnDo(ptUnit);
		}
	}
}

UNIT * __fastcall SkillsSpawnMissileTeleport(UNIT *ptUnit, int nLevel, int nX, int nY)
{
	CMISSILEARGS tCreate;
	DWORD hPath;

	hPath = (DWORD)ptUnit->ptPath;
	memset(&tCreate, 0, sizeof(CMISSILEARGS));
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nX = nX ? nX : (int)PathGetTargetXRaw(hPath);
	tCreate.nY = nY ? nY : (int)PathGetTargetYRaw(hPath);
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 97;
	return MissileSpawnFromArgs(&tCreate);
}

void __fastcall SkillsSpawnMissileSpread(UNIT *ptUnit, CMISSILEARGS *ptCreate, int nSpread, int nCount)
{
	DWORD dwSeed;
	DWORD hSkill;
	int nLeft;
	int nTurn;
	int nDX;
	int nDY;
	int nDraw;

	dwSeed = (DWORD)&ptUnit->tSeed;
	nTurn = (int)SeedRand(dwSeed, 4);
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
	if (nCount <= 0)
		return;
	nLeft = nCount;
	do
	{
		switch (nTurn)
		{
		case 0:
			nDX = -16;
			nDY = -16;
			break;
		case 2:
			nDX = 16;
			nDY = 16;
			break;
		case 1:
		case 3:
			nDX = -16;
			nDY = 16;
			break;
		default:
			nDX = 0;
			nDY = 0;
			break;
		}
		nTurn = (nTurn + 1) % 4;
		if (nSpread * 2 != 0)
			nDraw = (int)SeedRand(dwSeed, nSpread * 2);
		else
			nDraw = 0;
		ptCreate->nX = (int)SkillsGetNodeScratchC(hSkill) + (nDraw - nSpread);
		if (nSpread * 2 != 0)
			nDraw = (int)SeedRand(dwSeed, nSpread * 2);
		else
			nDraw = 0;
		ptCreate->nY = (int)SkillsGetNodeScratchD(hSkill) + (nDraw - nSpread);
		ptCreate->pfnModify = SkillsSetMissileFacing;
		ptCreate->nDX = ptCreate->nX + nDX;
		ptCreate->nDY = ptCreate->nY + nDY;
		ptCreate->dwModifyArg = (DWORD)nTurn;
		MissileSpawnFromArgs(ptCreate);
	}
	while (--nLeft);
}

static void __fastcall SkillsSetMissileFacing(UNIT *ptMissile, DWORD dwTurn)
{
	PathSetFacingImmediate(ptMissile->ptPath, (dwTurn & 0xFFFFFF00u) | (BYTE)(dwTurn << 4));
}

UNIT * __fastcall SkillsFindNextTarget(SKILLFINDTARGET *ptTarget)
{
	DWORD dwNextId;
	UNIT *ptNext;
	DWORD dwLeastId;
	UNIT *ptLeast;
	UNITFINDDATA tFind;
	UNIT *ptUnit;
	DWORD dwId;
	int i;

	ptNext = NULL;
	ptLeast = NULL;
#line 1220
	D2ASSERT(ptTarget);
	SkillsFindUnitsNearPoint(ptTarget, &tFind);
	dwLeastId = ptTarget->dwUnitId;
	dwNextId = 0xFFFFFFFF;
	for (i = 0; i < (int)tFind.nNumUnits; i++)
	{
		ptUnit = tFind.phUnitsArray[i];
		dwId = ptUnit->dwId;
		if (!UnitTestSelectEnemy(ptTarget->hUnit, ptUnit))
			continue;
		if ((ptTarget->dwFlags & 4) && !UnitTestPositionClear(ptTarget->hUnit, ptUnit, 0))
			continue;
		if ((ptTarget->dwFlags & 8) && !SkillsAddFieldB(D2CommonUnitGetX(ptTarget->hUnit), D2CommonUnitGetY(ptTarget->hUnit), ptUnit, ptTarget->dwCollisionMask))
			continue;
		if (dwId > ptTarget->dwUnitId && dwId < dwNextId)
		{
			dwNextId = dwId;
			ptNext = tFind.phUnitsArray[i];
		}
		if (dwId <= dwLeastId)
		{
			dwLeastId = dwId;
			ptLeast = tFind.phUnitsArray[i];
		}
	}
	UnitFindsFreeArray(&tFind);
	if (dwNextId == ptTarget->dwUnitId || dwNextId == 0xFFFFFFFF)
		ptNext = ptLeast;
	return ptNext;
}

static void __fastcall SkillsFindUnitsNearPoint(SKILLFINDTARGET *ptTarget, UNITFINDDATA *ptFind)
{
	UNITFINDARGS tArgs;
	DWORD dwFlags;
	DWORD hRoom;
	int i;

#line 1144
	D2ASSERT(ptTarget);
	for (i = 0; i < 11; i++)
		((DWORD *)ptFind)[i] = 0;
	dwFlags = 8832;
	if (ptTarget->dwFlags & 1)
		dwFlags = 8833;
	if (ptTarget->dwFlags & 2)
		dwFlags |= 2;
	memset(&tArgs, 0, sizeof(UNITFINDARGS));
	tArgs.hExcluded = ptTarget->hUnit;
	tArgs.dwFlags = dwFlags;
	tArgs.nX = ptTarget->nX;
	tArgs.nY = ptTarget->nY;
	tArgs.nDistance = ptTarget->nRange;
	tArgs.pFieldPair = (void *)D2CommonFieldTblsAllocPair();
	D2CommonFieldTblsSetPair(tArgs.pFieldPair, ptTarget->nX, ptTarget->nY);
	hRoom = (DWORD)D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptTarget->hUnit), ptTarget->nX, ptTarget->nY);
	if (!hRoom)
	{
		D2CommonFieldTblsFreePair(tArgs.pFieldPair);
		ptFind->nNumUnits = 0;
		return;
	}
	UnitFindsInit(0, ptFind, hRoom, ptTarget->nX, ptTarget->nY, ptTarget->nRange, 0, &tArgs);
	ptFind->dwFlags = dwFlags;
	UnitFindsFindUnits(ptFind);
	D2CommonFieldTblsFreePair(tArgs.pFieldPair);
}

int __fastcall SkillsCountUnitsNearPoint(SKILLFINDTARGET *ptTarget)
{
	UNITFINDDATA tFind;
	int nFound;

#line 1262
	D2ASSERT(ptTarget);
	SkillsFindUnitsNearPoint(ptTarget, &tFind);
	nFound = (int)tFind.nNumUnits;
	UnitFindsFreeArray(&tFind);
	return nFound;
}

BOOL __fastcall SkillsSetModeAtTarget(UNIT *ptUnit, UNIT *ptTarget)
{
	UNITMODEARGS tArgs;

	memset(&tArgs, 0, sizeof(UNITMODEARGS));
	tArgs.field_00 = 0;
	tArgs.field_04 = -1;
	tArgs.field_08 = ptTarget->eType;
	tArgs.field_0c = ptTarget->dwId;
	tArgs.field_10 = 1;
	UnitModeDispatchByType(22, ptUnit, &tArgs, 1);
	return TRUE;
}

UNIT * __fastcall SkillsFindNextUnitInRange(UNIT *ptUnit, DWORD dwUnitId, int nRange, DWORD dwFlags)
{
	SKILLFINDTARGET tTarget;

	memset(&tTarget, 0, sizeof(SKILLFINDTARGET));
	tTarget.hUnit = ptUnit;
	tTarget.dwFlags = dwFlags | 3;
	tTarget.dwUnitId = dwUnitId;
	tTarget.nX = (int)D2CommonUnitGetX(ptUnit);
	tTarget.nY = (int)D2CommonUnitGetY(ptUnit);
	tTarget.nRange = nRange;
	if ((BYTE)dwFlags & 8)
		tTarget.dwCollisionMask = 2053;
	return SkillsFindNextTarget(&tTarget);
}

int __fastcall SkillsCountUnitsInRange(UNIT *ptUnit, int nRange)
{
	SKILLFINDTARGET tTarget;

	memset(&tTarget, 0, sizeof(SKILLFINDTARGET));
	tTarget.dwFlags = 3;
	tTarget.hUnit = ptUnit;
	tTarget.nX = (int)D2CommonUnitGetX(ptUnit);
	tTarget.nY = (int)D2CommonUnitGetY(ptUnit);
	tTarget.nRange = nRange;
	return SkillsCountUnitsNearPoint(&tTarget);
}

DWORD __fastcall SkillsGetMaskForWeaponClass(UNIT *ptUnit)
{
	DWORD dwKind;

	dwKind = 0;
	D2CommonCOMPOSITGetUnitWeaponClass(ptUnit, ptUnit->ptInventory, &dwKind, 0xFFFFFFFF, 1);
	return dwKind == 7 ? 31 : 0;
}

void __fastcall SkillsSetMissileSlowerByPercent(UNIT *ptMissile, int nPercent)
{
	ptMissile->nAnimPos = (DWORD)(((100 - nPercent) * (ptMissile->nAnimPos >> 8) / 100) << 8);
}

void __fastcall SkillsSpawnMissilesAroundAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwCount, DWORD dwSpread, DWORD dwLevel)
{
	UNIT *ptTarget;
	int nX;
	int nY;
	int nDir;
	int nCount;
	int nSpread;
	int nPointX;
	int nPointY;
	int nDraw;
	int i;

	nCount = (int)dwCount;
	nSpread = (int)dwSpread;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		PATH *ptPath = ptUnit->ptPath;

		nX = (int)PathGetTargetXRaw((DWORD)ptPath);
		nY = (int)PathGetTargetYRaw((DWORD)ptPath);
	}
	if (!nX || !nY)
	{
		nDir = UnitGetPathFlagByte(ptUnit) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			nX = (int)D2CommonUnitGetX(ptUnit) + anAroundX[nDir];
			nY = (int)D2CommonUnitGetY(ptUnit) + anAroundY[nDir];
		}
	}
	SeedSet(&ptUnit->tSeed, nX);
	for (i = 0; i < nCount; i++)
	{
		if (nSpread * 2 != 0)
			nDraw = (int)SeedRand(&ptUnit->tSeed, nSpread * 2);
		else
			nDraw = 0;
		nPointX = nDraw - nSpread + nX;
		if (nSpread * 2 != 0)
			nDraw = (int)SeedRand(&ptUnit->tSeed, nSpread * 2);
		else
			nDraw = 0;
		nPointY = nDraw - nSpread + nY;
		if ((DWORD)UnitUtilGetDistance(ptUnit, nPointX, nPointY) < 2)
			i--;
		else
			MissileSpawnWithParticles(ptUnit, dwMissile, (DWORD)nPointX, (DWORD)nPointY, dwLevel, 0);
	}
}

void __fastcall SkillsCreateDelayEvent(UNIT *ptUnit)
{
	DWORD hList;

	hList = StatsAllocList(0, 6, 50, ptUnit->eType, ptUnit->dwId);
	if (!hList)
		return;
	StatsSetListRemoveCallback(hList, SkillsOnDelayEnd);
	StatsUnitLinkList(ptUnit, hList);
}

static void __fastcall SkillsOnDelayEnd(UNIT *ptUnit, DWORD dwUnused2)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
	if (StatsGetState(ptUnit, 18))
		return;
	if ((BYTE)SkillsGetNodeFlags(hSkill) & 2)
		return;
	switch (D2CommonSkillsGetNodeType(hSkill))
	{
	case 132:
	case 143:
		SkillsBarOnLeapEnd(ptUnit);
		return;
	case 107:
		SkillsPalOnChargeEnd(ptUnit);
		return;
	case 151:
		SkillsBarOnWhirlwindEnd(ptUnit);
		return;
	}
}

void __fastcall SkillsAdjustBonusByPage(UNIT *hUnit, int nDelta, DWORD dwElemType, BYTE bSkillPage)
{
	SKILLHEAD *hSkillInfo;
	DWORD hSkill;
	DWORD hNext;
	DWORD nSkillId;
	SKILLSTXT *ptSkill;
	int nHas;
	DWORD hOwn;

#line 1447
	D2ASSERT(hUnit);
#line 1448
	D2ASSERT(nDelta != 0);
	hSkillInfo = hUnit->field_c8;
#line 1450
	D2ASSERT(hSkillInfo);
	for (hSkill = SkillsHeadGetFirst(hSkillInfo); hSkill; hSkill = hNext)
	{
		hNext = SkillsNodeGetNext(hSkill);
		nSkillId = D2CommonSkillsGetNodeType(hSkill);
		nHas = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1);
		ptSkill = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
#line 1458
		D2ASSERT(ptSkill);
		if (nHas > 0 && SkillsTestIdFlag(nSkillId) && (!dwElemType || ptSkill->EType == dwElemType) && (bSkillPage == 4 || ptSkill->skillpage == bSkillPage + 1) && SkillsGetNodeItemId(hSkill) == -1)
		{
			SkillsAdjustBonusByKey(hUnit, nSkillId, nDelta);
			hOwn = SkillsFindByKey(hUnit, nSkillId);
			if (hOwn && !SkillsCalcNodeLevel(hUnit, hOwn, 1))
				SkillsDecrementSkill(hUnit, nSkillId);
		}
	}
	SkillsRefreshPassives(hUnit);
}

BOOL __fastcall SkillsTestMissileAimFree(UNIT *ptUnit, int eMissile)
{
	MISSILESTXT *ptStats;
	DWORD hRoom;
	UNIT *ptTarget;
	PATH *hPath;
	int nX;
	int nY;
	int nDir;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(eMissile);
	hRoom = UnitGetPathRoom(ptUnit);
#line 1512
	D2ASSERT(ptStats);
	if (!hRoom)
		return FALSE;
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		hPath = ptUnit->ptPath;
		nX = (int)PathGetTargetXRaw((DWORD)hPath);
		nY = (int)PathGetTargetYRaw((DWORD)hPath);
	}
	if (!nX || !nY)
	{
		nDir = UnitGetPathFlagByte(ptUnit) >> 3;
		{
			int anAround[16] = { 0, -1, -2, -1, 0, 1, 2, 1, 2, 1, 0, -1, -2, -1, 0, 1 };

			nX = (int)D2CommonUnitGetX(ptUnit) + anAround[nDir];
			nY = (int)D2CommonUnitGetY(ptUnit) + anAround[8 + nDir];
		}
	}
	if (!nX || !nY)
		return FALSE;
	return !CollisnTestArea(hRoom, nX, nY, ptStats->Size, ptStats->Size, 5);
}
