#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Skills\\Skills.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "D2Macros.h"

#define NUM_COMMON_SKILLS			6
#define NUM_SKILL_CLASSES			7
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
static void __fastcall SkillsOnSkillStart(UNIT *ptUnit, int nSkillId, DWORD dwUnused3, int nLevel);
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

static const SKILLSTATEDO scptActiveStateChart[4] =
{
	{ 62, SkillsItemOnActiveState },
	{ 47, SkillsPalUpdateSanctuary },
	{ 88, SkillsSorUpdateShiverArmor },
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
		*pnX = (int)UnitGetX_ypi(ptTarget);
		*pnY = (int)UnitGetY_a1(ptTarget);
	}
	else
	{
		PATH *ptPath = ptUnit->ptPath;

		*pnX = (int)PathGetTargetX_lcRaw((DWORD)ptPath);
		*pnY = (int)PathGetTargetY_ojRaw((DWORD)ptPath);
	}
	if (!*pnX || !*pnY)
	{
		nDir = UnitGetPathFlagByte_l1(ptUnit) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			*pnX = (int)UnitGetX_ypi(ptUnit) + anAroundX[nDir];
			*pnY = (int)UnitGetY_a1(ptUnit) + anAroundY[nDir];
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
		nX = (int)UnitGetX_ypi(ptTarget);
		nY = (int)UnitGetY_a1(ptTarget);
	}
	else
	{
		PATH *ptPath = ptUnit->ptPath;

		nX = (int)PathGetTargetX_lcRaw((DWORD)ptPath);
		nY = (int)PathGetTargetY_ojRaw((DWORD)ptPath);
	}
	if (!nX || !nY)
	{
		nDir = UnitGetPathFlagByte_l1(ptUnit) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			nX = (int)UnitGetX_ypi(ptUnit) + anAroundX[nDir];
			nY = (int)UnitGetY_a1(ptUnit) + anAroundY[nDir];
		}
	}
	if (!nX || !nY)
	{
#line 122
		D2WARNMSG((const char *)DataArraysSprintf(szMessage, "Missile %d fired with zero target", dwMissile));
	}
	if (!nX && !nY)
		return NULL;
	return MissileSpawnAtPosition(ptUnit, dwMissile, nX, nY, dwLevel);
}

BOOL __fastcall SkillsTestWeaponUsable(UNIT *ptUnit)
{
	UNIT *ptWeapon;
	UNIT *ptItem;
	DWORD hInventory;
	BOOL fWeaponOnly;
	DWORD dwKind;

	if (ptUnit->eType != UNIT_PLAYER)
		return FALSE;
	ptWeapon = (UNIT *)UnitGetActiveWeapon_krv(ptUnit);
	fWeaponOnly = TRUE;
	if (!ptWeapon)
		return fWeaponOnly;
	dwKind = ITEMSGetType_4qv(ptWeapon);
	if (dwKind == 27 || dwKind == 35)
	{
		fWeaponOnly = FALSE;
		if (!SkillsGetNodeType_6k(UnitGetSkillThirdCached_ej(ptUnit)) && StatsGetTotalValue_xbn(ptWeapon, 157))
			return TRUE;
	}
	hInventory = ptUnit->ptInventory;
	ptItem = (UNIT *)INVENTORYGetLocSlot_gb(hInventory, 4);
	if (ptItem && (!fWeaponOnly || ptItem == ptWeapon) && (ITEMSGetTypeStackable_e3m(ptItem) || ITEMSGetTypeThrowable_q70(ptItem) || StatsGetTotalValue_xbn(ptItem, 125)))
		return ITEMSValidateQuantity_9(ptItem);
	ptItem = (UNIT *)INVENTORYGetLocSlot_gb(hInventory, 5);
	if (ptItem && (!fWeaponOnly || ptItem == ptWeapon) && (ITEMSGetTypeStackable_e3m(ptItem) || ITEMSGetTypeThrowable_q70(ptItem) || StatsGetTotalValue_xbn(ptItem, 125)))
		return ITEMSValidateQuantity_9(ptItem);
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
		nX = (int)UnitGetX_ypi(ptTarget);
		nY = (int)UnitGetY_a1(ptTarget);
	}
	else
	{
		PATH *ptPath = ptOwner->ptPath;

		nX = (int)PathGetTargetX_lcRaw((DWORD)ptPath);
		nY = (int)PathGetTargetY_ojRaw((DWORD)ptPath);
	}
	if (!nX || !nY)
	{
		nDir = UnitGetPathFlagByte_l1(ptOwner) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			nX = (int)UnitGetX_ypi(ptOwner) + anAroundX[nDir];
			nY = (int)UnitGetY_a1(ptOwner) + anAroundY[nDir];
		}
	}
	nDistance = UnitUtilGetDistance_73(ptOwner, nX, nY);
	if (nDistance < 1)
		nDistance = 1;
	UnitSetMissileAnimRate_6i(ptMissile, 2560 / nDistance);
	MissileSetRangeLeft_3i(ptMissile, nDistance + 2);
	ptMissile->nAnimPos = 512;
}

void __fastcall SkillsSetUnitMissileLight(UNIT *ptUnit, DWORD dwMissile)
{
	MISSILESTXT *ptMissileTxt;
	LIGHT *ptLight;
	LIGHT *ptOld;

	ptMissileTxt = (MISSILESTXT *)MissileTblsGetMissile_ga(dwMissile);
	if (!ptMissileTxt->Light)
		return;
	ptLight = DLightMapCreateLight(ptUnit, 1, 1, 255, ptMissileTxt->Red, ptMissileTxt->Green, ptMissileTxt->Blue);
	DLightMapSetRadius(ptLight, ptMissileTxt->Light);
	ptOld = (LIGHT *)SkillsExchangeSelected_tv(ptUnit, ptLight);
	if (ptOld)
		DLightMapDestroyLight(ptOld);
}

static BOOL __fastcall SkillsChartOnAttackStart(UNIT *ptUnit, int nLevel)
{
	UNIT *ptWeapon;

	if (COMPOSITIsRangedAttack_n4(ptUnit))
	{
		(void)SkillsGetNodeType_6k(UnitGetSkillThirdCached_ej(ptUnit));
		if (!SkillsTestWeaponUsable(ptUnit))
			return FALSE;
	}
	else
	{
		ptWeapon = (UNIT *)UnitGetActiveWeapon_krv(ptUnit);
		if (ptWeapon && ITEMSGetType_4qv(ptWeapon) == 38)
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
	if (COMPOSITIsRangedAttack_n4(ptUnit))
	{
		if (!SkillsTestWeaponUsable(ptUnit))
			return;
		dwMissile = SkillsGetRangedAttackCost_4mm(ptUnit);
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
	return UnitGetActiveWeapon_krv(ptUnit) != 0;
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
	ptWeapon = (UNIT *)UnitGetActiveWeapon_krv(ptUnit);
	if (!ptWeapon)
		return;
	dwMissile = ITEMSGetTypeMissileType_q9s(ptWeapon);
	if (ITEMSGetType_4qv(ptWeapon) == 38)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			nX = (int)UnitGetX_ypi(ptTarget);
			nY = (int)UnitGetY_a1(ptTarget);
		}
		else
		{
			PATH *ptPath = ptUnit->ptPath;

			nX = (int)PathGetTargetX_lcRaw((DWORD)ptPath);
			nY = (int)PathGetTargetY_ojRaw((DWORD)ptPath);
		}
		if (!nX || !nY)
		{
			nDir = UnitGetPathFlagByte_l1(ptUnit) >> 3;
			{
				int anAroundX[8] = SKILLS_AROUND_X;
				int anAroundY[8] = SKILLS_AROUND_Y;
				nX = (int)UnitGetX_ypi(ptUnit) + anAroundX[nDir];
				nY = (int)UnitGetY_a1(ptUnit) + anAroundY[nDir];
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
	int nKind;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && ptTarget->eType == UNIT_MONSTER && RosterPetsGetOwnerId(ptTarget->dwId) == ptUnit->dwId)
	{
		nKind = (int)RosterPetsGetKind(ptTarget->dwId);
		if (nKind >= 3 && nKind <= 6)
			return TRUE;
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

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	if (!hSkill)
		return;
	nSkillId = (int)SkillsGetNodeType_6k(hSkill);
	nLevel = (int)SkillsCalcNodeLevel_yz8(ptUnit, hSkill, 1);
	if (nSkillId < NUM_COMMON_SKILLS)
	{
		pfnDo = sgatSkillChart[nSkillId].pfnDo;
		if (pfnDo)
			pfnDo(ptUnit, nLevel);
		else
			ptUnit->dwFlags0 |= 64;
		ptLight = (LIGHT *)SkillsExchangeSelected_tv(ptUnit, 0);
		if (ptLight)
			DLightMapDestroyLight(ptLight);
		return;
	}
	for (i = 0; i < NUM_SKILL_CLASSES; i++)
	{
		if (nSkillId < sgatSkillRanges[i].nFirst + sgatSkillRanges[i].nCount)
		{
#line 526
			D2ASSERT(sgpfnSkillPassOn[i][1]);
			sgpfnSkillPassOn[i][1](ptUnit, nSkillId, nLevel);
			return;
		}
	}
}

void __fastcall SkillsOnModeStartAtUnit(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	UNIT *ptTarget;

	if (ptUnit->dwClassId == 4)
		SkillsSetAttackOrLeftHandSwing(ptUnit, ptArgs);
	ptTarget = UnitGetFromId(ptArgs->field_0c, ptArgs->field_08);
	if (ptTarget)
	{
		UnitSetTarget_xc(ptUnit, ptTarget);
		UnitTurnToFollowed(ptUnit, 0);
		SkillsOnSkillStart(ptUnit, (int)ptArgs->field_00, ptArgs->field_04, ptArgs->field_10);
		return;
	}
	UnitModeDispatchByType(7, ptUnit, NULL, 0);
#line 839
	LoggingWrite_eeo(1, 2, 4, 64, D2_THIS_FILE, __LINE__, "StartsStartSkillID - Invalid Target");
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
		ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptTarget->dwClassId);
		if (ptMonStats->Height == 2)
		{
			dwMode = 8;
			fDraw = FALSE;
		}
		if (ptMonStats->Height == 1)
			fDraw = FALSE;
	}
	if (COMPOSITIsRangedAttack_n4(ptUnit))
	{
		dwMode = 7;
		fDraw = FALSE;
	}
	if (!INVENTORYGetWeapon_2e(ptUnit->ptInventory, &dwWeapon, &dwLocation, &dwPrimary))
		dwMode = 7;
	else if (fDraw && SeedRand_0fv(&ptUnit->tSeed, 64) < 32)
		dwMode = 8;
	return dwMode;
}

static void __fastcall SkillsOnSkillStart(UNIT *ptUnit, int nSkillId, DWORD dwUnused3, int nLevel)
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

	ptSkillData = (SKILLSTXT *)DataTblsGetSkill_1br(nSkillId);
#line 635
	D2ASSERT(ptSkillData);
	if (ptSkillData->LineOfSight)
	{
		ptTarget = UnitFindPathTarget(ptUnit);
		if (ptTarget)
		{
			nX = (int)UnitGetX_ypi(ptTarget);
			nY = (int)UnitGetY_a1(ptTarget);
		}
		else
		{
			PATH *ptPath = ptUnit->ptPath;

			nX = (int)PathGetTargetX_lcRaw((DWORD)ptPath);
			nY = (int)PathGetTargetY_ojRaw((DWORD)ptPath);
		}
		if (!nX || !nY)
		{
			nDir = UnitGetPathFlagByte_l1(ptUnit) >> 3;
			{
				int anAroundX[8] = SKILLS_AROUND_X;
				int anAroundY[8] = SKILLS_AROUND_Y;
				nX = (int)UnitGetX_ypi(ptUnit) + anAroundX[nDir];
				nY = (int)UnitGetY_a1(ptUnit) + anAroundY[nDir];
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
#line 649
			D2ASSERTMSG(FALSE, "Bad Line of Sight Check(Server)\nTell Ted Bisson");
		}
		if (!SkillsAddFieldB_vrq(nX, nY, ptUnit, dwMask))
			return;
	}
	if (!StatsGetState_yq(ptUnit, 12) || nSkillId != 41)
		UnitSndChangeMode(ptUnit, 1);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && ((SKILLSTXT *)DataTblsGetSkill_1br(nSkillId))->SearchEnemyXY && ptTarget->eType == UNIT_MONSTER && ptTarget->dwMode == 12)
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
			break;
		case 181:
			if (ptUnit->eType != UNIT_MONSTER)
				return;
			break;
		default:
			return;
		}
	}
	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	if (!hSkill || (int)SkillsGetNodeType_6k(hSkill) != nSkillId)
	{
		hSkill = SkillsFindByKey_ij(ptUnit, nSkillId);
		if (!hSkill)
		{
			SkillsAddSkill_37y(ptUnit, nSkillId);
			hSkill = SkillsFindByKey_ij(ptUnit, nSkillId);
			if (nLevel > 20)
			{
				SkillsSetSkillLevel_4dz(ptUnit, nSkillId, 20, 0);
				SkillsSetSkillBonus_l7(ptUnit, nSkillId, nLevel - 20);
			}
			else
				SkillsSetSkillLevel_4dz(ptUnit, nSkillId, nLevel, 0);
#line 688
			D2ASSERT(hSkill);
		}
		UnitSetSkillThirdCached_zz(ptUnit, hSkill);
	}
	if (ptUnit != UnitGetPlayer())
	{
		if (nLevel > 20)
		{
			SkillsSetSkillLevel_4dz(ptUnit, nSkillId, 20, 0);
			SkillsSetSkillBonus_l7(ptUnit, nSkillId, nLevel - 20);
		}
		else
			SkillsSetSkillLevel_4dz(ptUnit, nSkillId, nLevel, 0);
	}
	else
		nLevel = (int)SkillsCalcNodeLevel_yz8(ptUnit, hSkill, 1);
	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget && !ptSkillData->TargetAlly && UnitTestSelectAlly(ptUnit, ptTarget))
		return;
	if (!ptSkillData->InTown && DungeonRoomIsTown_5b(UnitGetPathRoom_018(ptUnit)))
	{
		UnitSetSkillThirdCached_zz(ptUnit, 0);
		memset(&tArgs, 0, sizeof(UNITMODEARGS));
		UnitModeDispatchByType(7, ptUnit, &tArgs, 0);
		if (ptUnit->eType == UNIT_PLAYER)
			UnitSndPlayPlayerEvent(ptUnit, 23);
		return;
	}
	if (ptUnit->eType == UNIT_PLAYER && nSkillId == 0)
		dwMode = SkillsPickPlayerAttackMode(ptUnit);
	else
		dwMode = SkillsGetNodeModeIfAny_gyl(ptUnit, hSkill);
	if (dwMode)
		UnitSndChangeMode(ptUnit, dwMode);
	if (nSkillId >= NUM_COMMON_SKILLS)
	{
		for (i = 0; i < NUM_SKILL_CLASSES; i++)
		{
			if (nSkillId < sgatSkillRanges[i].nFirst + sgatSkillRanges[i].nCount)
			{
#line 759
				D2ASSERT(sgpfnSkillPassOn[i][0]);
				sgpfnSkillPassOn[i][0](ptUnit, nSkillId, nLevel);
				return;
			}
		}
#line 764
		D2ASSERT(0);
	}
	else
	{
		pfnStart = sgatSkillChart[nSkillId].pfnStart;
		if (pfnStart && !pfnStart(ptUnit, nLevel))
		{
			UnitSetSkillThirdCached_zz(ptUnit, 0);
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
	hInventory = ptUnit->ptInventory;
	ptLeft = (UNIT *)INVENTORYGetLocSlot_gb(hInventory, 4);
	if (ptLeft && (!ITEMSTestEffectsActive_00l(ptLeft) || ITEMSGetType_4qv(ptLeft) == 38))
		ptLeft = NULL;
	ptRight = (UNIT *)INVENTORYGetLocSlot_gb(hInventory, 5);
	if (ptRight && (!ITEMSTestEffectsActive_00l(ptRight) || ITEMSGetType_4qv(ptRight) == 38))
		ptRight = NULL;
	if (!ptLeft || !ptRight)
		return;
	if (!ITEMSIsWeapon_5(ptLeft) || !ITEMSIsWeapon_5(ptRight))
		return;
	hSkill = SkillsFindByKey_ij(ptUnit, 0);
	if (!SkillsGetNodeScratchF_sch(hSkill))
	{
		ptArgs->field_00 = 5;
		SkillsSetNodeScratchF_1c(hSkill, 5);
		hSkill = SkillsFindByKey_ij(ptUnit, 5);
	}
	else
		SkillsSetNodeScratchF_1c(hSkill, 0);
	UnitSetSkillThirdCached_zz(ptUnit, hSkill);
}

void __fastcall SkillsOnModeStartAtPlace(UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	DWORD dwX;
	DWORD dwY;

	dwX = ptArgs->field_08;
	dwY = ptArgs->field_0c;
	if (ptUnit->dwClassId == 4)
		SkillsSetAttackOrLeftHandSwing(ptUnit, ptArgs);
	PathSetTargetCoord_gx(ptUnit->ptPath, dwX, dwY);
	UnitPathSetExtra_0ak(ptUnit, dwX, dwY);
	UnitSetTarget_xc(ptUnit, 0);
	SkillsOnSkillStart(ptUnit, (int)ptArgs->field_00, ptArgs->field_04, ptArgs->field_10);
}

void __fastcall SkillsSpawnMissileCircleAtUnit(UNIT *ptUnit, UNIT *ptCenter, DWORD dwMissile, DWORD dwMissile2, DWORD dwLevel, DWORD dwVelocity)
{
	CMISSILEARGS tCreate;
	CMISSILEARGS tCreate2;
	int i;
	memset(&tCreate, 0, sizeof(CMISSILEARGS));
	tCreate.dwFlags = 3;
	tCreate.nX = (int)UnitGetX_ypi(ptCenter);
	tCreate.nY = (int)UnitGetY_a1(ptCenter);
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
			if (SeedRand_0fv(&ptCreate->hSource->tSeed, 6))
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

#line 951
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

	if (!StatsUnitTestHasAction_x0(ptUnit))
		return;
	for (i = 0; scptActiveStateChart[i].nState; i++)
	{
		if (StatsGetState_yq(ptUnit, scptActiveStateChart[i].nState))
		{
#line 1027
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
	tCreate.nX = nX ? nX : (int)PathGetTargetX_lcRaw(hPath);
	tCreate.nY = nY ? nY : (int)PathGetTargetY_ojRaw(hPath);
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
	nTurn = (int)SeedRand_0fv(dwSeed, 4);
	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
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
			nDraw = (int)SeedRand_0fv(dwSeed, nSpread * 2);
		else
			nDraw = 0;
		ptCreate->nX = (int)SkillsGetNodeScratchC_4(hSkill) + (nDraw - nSpread);
		if (nSpread * 2 != 0)
			nDraw = (int)SeedRand_0fv(dwSeed, nSpread * 2);
		else
			nDraw = 0;
		ptCreate->nY = (int)SkillsGetNodeScratchD_rxu(hSkill) + (nDraw - nSpread);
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
	PathSetFacingImmediate_xt(ptMissile->ptPath, (dwTurn & 0xFFFFFF00u) | (BYTE)(dwTurn << 4));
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
#line 1184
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
		if ((ptTarget->dwFlags & 4) && !UnitTestPositionClear_la(ptTarget->hUnit, ptUnit, 0))
			continue;
		if ((ptTarget->dwFlags & 8) && !SkillsAddFieldB_vrq(UnitGetX_ypi(ptTarget->hUnit), UnitGetY_a1(ptTarget->hUnit), ptUnit, ptTarget->dwCollisionMask))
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
	UnitFindsFreeArray_88d(&tFind);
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

#line 1108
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
	tArgs.pFieldPair = (void *)FieldTblsAllocPair_q08i();
	FieldTblsSetPair_2oo6(tArgs.pFieldPair, ptTarget->nX, ptTarget->nY);
	hRoom = (DWORD)DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptTarget->hUnit), ptTarget->nX, ptTarget->nY);
	if (!hRoom)
	{
		FieldTblsFreePair_01v0(tArgs.pFieldPair);
		ptFind->nNumUnits = 0;
		return;
	}
	UnitFindsInit_vq0(0, ptFind, hRoom, ptTarget->nX, ptTarget->nY, ptTarget->nRange, 0, &tArgs);
	ptFind->dwFlags = dwFlags;
	UnitFindsFindUnits_wj(ptFind);
	FieldTblsFreePair_01v0(tArgs.pFieldPair);
}

int __fastcall SkillsCountUnitsNearPoint(SKILLFINDTARGET *ptTarget)
{
	UNITFINDDATA tFind;
	int nFound;

#line 1226
	D2ASSERT(ptTarget);
	SkillsFindUnitsNearPoint(ptTarget, &tFind);
	nFound = (int)tFind.nNumUnits;
	UnitFindsFreeArray_88d(&tFind);
	return nFound;
}

BOOL __fastcall SkillsSetModeAtTarget(UNIT *ptUnit, UNIT *ptTarget)
{
	UNITMODEARGS tArgs;

	memset(&tArgs, 0, sizeof(UNITMODEARGS));
	tArgs.field_00 = 0;
	tArgs.field_04 = 0;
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
	tTarget.nX = (int)UnitGetX_ypi(ptUnit);
	tTarget.nY = (int)UnitGetY_a1(ptUnit);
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
	tTarget.nX = (int)UnitGetX_ypi(ptUnit);
	tTarget.nY = (int)UnitGetY_a1(ptUnit);
	tTarget.nRange = nRange;
	return SkillsCountUnitsNearPoint(&tTarget);
}

DWORD __fastcall SkillsGetMaskForWeaponClass(UNIT *ptUnit)
{
	DWORD dwKind;

	dwKind = 0;
	COMPOSITGetUnitWeaponClass_yme(ptUnit, ptUnit->ptInventory, &dwKind, 0xFFFFFFFF, 1);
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
		nX = (int)UnitGetX_ypi(ptTarget);
		nY = (int)UnitGetY_a1(ptTarget);
	}
	else
	{
		PATH *ptPath = ptUnit->ptPath;

		nX = (int)PathGetTargetX_lcRaw((DWORD)ptPath);
		nY = (int)PathGetTargetY_ojRaw((DWORD)ptPath);
	}
	if (!nX || !nY)
	{
		nDir = UnitGetPathFlagByte_l1(ptUnit) >> 3;
		{
			int anAroundX[8] = SKILLS_AROUND_X;
			int anAroundY[8] = SKILLS_AROUND_Y;
			nX = (int)UnitGetX_ypi(ptUnit) + anAroundX[nDir];
			nY = (int)UnitGetY_a1(ptUnit) + anAroundY[nDir];
		}
	}
	SeedSet_zey(&ptUnit->tSeed, nX);
	for (i = 0; i < nCount; i++)
	{
		if (nSpread * 2 != 0)
			nDraw = (int)SeedRand_0fv(&ptUnit->tSeed, nSpread * 2);
		else
			nDraw = 0;
		nPointX = nDraw - nSpread + nX;
		if (nSpread * 2 != 0)
			nDraw = (int)SeedRand_0fv(&ptUnit->tSeed, nSpread * 2);
		else
			nDraw = 0;
		nPointY = nDraw - nSpread + nY;
		if ((DWORD)UnitUtilGetDistance_73(ptUnit, nPointX, nPointY) < 2)
			i--;
		else
			MissileSpawnWithParticles(ptUnit, dwMissile, (DWORD)nPointX, (DWORD)nPointY, dwLevel, 0);
	}
}

void __fastcall SkillsCreateDelayEvent(UNIT *ptUnit)
{
	DWORD hList;

	hList = StatsAllocList_67n(0, 6, 50, ptUnit->eType, ptUnit->dwId);
	if (!hList)
		return;
	StatsSetListRemoveCallback_9o7(hList, SkillsOnDelayEnd);
	StatsUnitLinkList_bw(ptUnit, hList);
}

static void __fastcall SkillsOnDelayEnd(UNIT *ptUnit, DWORD dwUnused2)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	if (!hSkill)
		return;
	if (StatsGetState_yq(ptUnit, 18))
		return;
	if ((BYTE)SkillsGetNodeFlags_65h(hSkill) & 2)
		return;
	switch (SkillsGetNodeType_6k(hSkill))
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
	BOOL fApply;

#line 1405
	D2ASSERT(hUnit);
#line 1406
	D2ASSERT(nDelta != 0);
	hSkillInfo = hUnit->field_c8;
#line 1408
	D2ASSERT(hSkillInfo);
	for (hSkill = SkillsHeadGetFirst_oqr(hSkillInfo); hSkill; hSkill = hNext)
	{
		hNext = SkillsNodeGetNext_3gz(hSkill);
		nSkillId = SkillsGetNodeType_6k(hSkill);
		fApply = TRUE;
		if ((int)SkillsCalcNodeLevel_yz8(hUnit, hSkill, 1) <= 0)
			fApply = FALSE;
		if (!SkillsTestIdFlag_3xjv(nSkillId))
			fApply = FALSE;
		ptSkill = (SKILLSTXT *)DataTblsGetSkill_1br(nSkillId);
#line 1425
		D2ASSERT(ptSkill);
		if (dwElemType && ptSkill->EType != dwElemType)
			fApply = FALSE;
		if ((bSkillPage == 4 || ptSkill->skillpage == bSkillPage) && fApply)
			SkillsAdjustBonusByKey_oku(hUnit, nSkillId, nDelta);
	}
}
