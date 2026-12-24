#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UNIT\\MonUnique.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"

WORD * __fastcall MonUniqueGetNameNumber(CMONUNIQUE *ptUnique);
static void __fastcall MonUniqueRollName(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueCreateLight(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueClearCounter(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueAddTeleportSkill(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnFireExplosion(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnCorpseExplodeFire(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueStartQuestDeathFx(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnDeathMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueUpdateDeathAndDead(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueCreateRatesForUnique(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueCreateFixedRates(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnLightMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnRingMissiles(UNIT *ptUnit, DWORD dwMissile, DWORD dwCount);
static void __fastcall MonUniqueSpawnLightOnHit(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnBugLightning(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnSideMissiles(UNIT *ptMissile, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueRunModColumn(UNIT *ptUnit, UNIT *ptMissile, DWORD dwColumn);

static struct
{
	PFNUNIQUEMOD sgapfnUniqueMod[NUM_UNIQUEMODS];
	PFNUNIQUEMOD spfnUniqueModMode[NUM_UNIQUEMODS][5];
	WORD sgawUniqueModName[NUM_UNIQUEMODS];
} sgtUniqueMods =
{
	{
		NULL,
		MonUniqueRollName,
		NULL,
		MonUniqueCreateLight,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		MonUniqueClearCounter,
		MonUniqueRollName,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		MonUniqueAddTeleportSkill,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
	},
	{
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, MonUniqueCreateRatesForUnique, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, MonUniqueSpawnCorpseExplodeFire, NULL, NULL },
		{ NULL, NULL, MonUniqueSpawnDeathMissiles, NULL, NULL },
		{ NULL, NULL, MonUniqueUpdateDeathAndDead, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, MonUniqueCreateFixedRates, NULL, NULL, NULL },
		{ NULL, NULL, MonUniqueSpawnLightMissiles, MonUniqueSpawnLightOnHit, NULL },
		{ NULL, NULL, MonUniqueSpawnDeathMissiles, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, MonUniqueSpawnBugLightning, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, MonUniqueStartQuestDeathFx, NULL, NULL, NULL },
		{ MonUniqueSpawnLightMissiles, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL, MonUniqueSpawnSideMissiles },
		{ NULL, NULL, NULL, NULL, NULL },
		{ NULL, NULL, MonUniqueSpawnFireExplosion, NULL, NULL },
	},
	{
		0, 0,
		0, 0,
		0, 3205,
		3206, 3207,
		3208, 3209,
		0, 0,
		0, 0,
		0, 0,
		0, 3211,
		3210, 0,
		0, 0,
		0, 0,
		3217, 3212,
		3214, 3213,
		3215, 3216,
		3218, 0,
	},
};

CMONUNIQUE * __fastcall MonUniqueCreateRecord(void)
{
	CMONUNIQUE *ptUnique;
	int i;

#line 39
	ptUnique = (CMONUNIQUE *)D2ALLOC2(sizeof(CMONUNIQUE));
	for (i = 0; i < (int)(sizeof(CMONUNIQUE) / sizeof(DWORD)); i++)
		((DWORD *)ptUnique)[i] = 0;
	return ptUnique;
}

void __fastcall MonUniqueDestroyRecord(CMONUNIQUE *ptUnique)
{
#line 47
	D2FREE2(ptUnique);
}

DWORD * __fastcall MonUniqueGetMods(CMONUNIQUE *ptUnique)
{
	return ptUnique->adwMods;
}

WORD * __fastcall MonUniqueGetNameNumber(CMONUNIQUE *ptUnique)
{
	return &ptUnique->wUniqueId;
}

void __fastcall MonUniqueSetHitFlag(CMONUNIQUE *ptUnique, BOOL fSet)
{
	if (fSet)
		ptUnique->wFlags |= 2;
	else
		ptUnique->wFlags &= 65533;
}

static Unicode sgwszSeparator[2];

static void __fastcall MonUniqueRollName(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	char szSeparator[8];
	CMONSTERDATA *ptMonData;
	WORD *pwNameNumber;
	DWORD dwClass;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;
	SUPERUNIQUESTXT *ptSuperUnique;
	int i;

	if (!fUnique)
		return;
	Unicode wszText[300];
	strcpy(szSeparator, " ");
	D2LangUnicodetoUnicode(sgwszSeparator, szSeparator, 2);
	ptMonData = CMonsterData(ptUnit);
	pwNameNumber = MonUniqueGetNameNumber(MonsterGetUnique(ptMonData));
	if (*pwNameNumber >= 65493)
	{
		ptSuperUnique = (SUPERUNIQUESTXT *)MonsterTblsGetSuperUnique_l5c(*pwNameNumber - 65493);
		MonsterSetName(ptMonData, ptSuperUnique->wszName);
		return;
	}
	dwClass = ptUnit->dwClassId;
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	if (MonsterIsChampion(ptUnit))
	{
		ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(dwClass);
		Unicode wszCopy[10];
		for (i = 0; i < 5; i++)
			wszCopy[i].wChar = 0;
		D2LangUnicodestrncpy(wszCopy, (const WORD *)D2LangStrGetStringByIndex(3220), 10);
		UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1720), ptMonStats->awName, (const WORD *)D2LangStrGetStringByIndex(3220), 0);
		MonsterSetName(ptMonData, (const WORD *)wszText);
	}
	else
	{
		SeedSet_zey(ptSeed, *pwNameNumber);
		if (eMod == 12)
		{
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3111));
			return;
		}
		if (dwClass == 156)
		{
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3021));
			return;
		}
		if (dwClass == 211)
		{
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3054));
			return;
		}
		if (dwClass == 242)
		{
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3062));
			return;
		}
		if (dwClass == 256)
		{
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(1014));
			return;
		}
		if (dwClass == 243)
		{
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3060));
			return;
		}
		UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1721), MonsterTblsGetRandomUniquePrefix_h1(ptUnit), MonsterTblsRollUniqueSuffix_e(ptUnit), 0);
		if (SeedRand_0fv(ptSeed, 100) < 50)
		{
			UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1722), MonsterTblsGetRandomUniquePrefix_h1(ptUnit), MonsterTblsRollUniqueSuffix_e(ptUnit), MonsterTblsRollUniqueAppellation_e0(ptUnit), 0);
		}
		MonsterSetName(ptMonData, (const WORD *)wszText);
	}
}

static void __fastcall MonUniqueCreateLight(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;
	DWORD dwLight;

	if (!fUnique)
		return;
	UnitDestroyLight(ptUnit);
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId);
	if (MonsterTestDataFlag(CMonsterData(ptUnit), 4))
	{
		ptSeed = (D2SEED *)&ptUnit->tSeed;
		dwLight = (DWORD)DLightMapCreateLight(ptUnit, 0, 7, 255, (BYTE)SeedRand_0fv(ptSeed, 256), (BYTE)SeedRand_0fv(ptSeed, 256), (BYTE)SeedRand_0fv(ptSeed, 256));
	}
	else
	{
		dwLight = (DWORD)DLightMapCreateLight(ptUnit, 0, 7, 255, ptMonStats->LightR, ptMonStats->LightG, ptMonStats->LightB);
	}
	ptUnit->field_84 = dwLight;
	UnitSetLightRadius(ptUnit, DLightMapGetRadius((LIGHT *)dwLight));
}

static void __fastcall MonUniqueClearCounter(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	MonsterGetUnique(CMonsterData(ptUnit))->nCrittersAsked = 0;
}

static void __fastcall MonUniqueAddTeleportSkill(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	if (!fUnique)
		return;
	SkillsSetSkillLevel_4dz(ptUnit, SKILL_MONTELEPORT, 1, 1);
	SkillsSetNodeMode_5i(SkillsFindByKey_ij(ptUnit, 184), 4);
}

void __fastcall MonUniqueApplyMods(UNIT *ptUnit)
{
	DWORD adwFirst[4];
	CMONSTERDATA *ptMonData;
	CMONUNIQUE *ptUnique;
	int i;

	ptMonData = CMonsterData(ptUnit);
	ptUnique = MonsterGetUnique(ptMonData);
	if (ptUnique->adwMods[0])
	{
		PFNUNIQUEMOD pfnMod;
		BOOL fUnique;

		adwFirst[0] = 1;
		adwFirst[1] = 2;
		adwFirst[2] = 3;
		adwFirst[3] = 4;
		fUnique = MonsterTestDataFlag(ptMonData, 1) != 0;
		for (i = 0; i < 4; i++)
		{
			pfnMod = sgtUniqueMods.sgapfnUniqueMod[adwFirst[i]];
			if (pfnMod)
				pfnMod(ptUnit, adwFirst[i], fUnique);
		}
		for (i = 0; i < 9; i++)
		{
			pfnMod = sgtUniqueMods.sgapfnUniqueMod[ptUnique->adwMods[i]];
			if (pfnMod)
				pfnMod(ptUnit, ptUnique->adwMods[i], fUnique);
		}
	}
}

static void __fastcall MonUniqueSpawnFireExplosion(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;
	int nX;
	int nY;

	if (!fUnique)
		return;
	UnitGetAnimFrameAndCount_34k(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 0)
		return;
	if (dwEvent != 4)
		return;
	nX = UnitGetX_ypi(ptUnit);
	nY = UnitGetY_a1(ptUnit);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX, nY, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY + 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY - 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY + 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY - 1, 1);
	SoundInstCreateOrReuse(1881, ptUnit, 0, 0, 0);
}

static void __fastcall MonUniqueSpawnCorpseExplodeFire(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;
	int nX;
	int nY;

	if (!fUnique)
		return;
	UnitGetAnimFrameAndCount_34k(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 0)
		return;
	if (dwEvent != 4)
		return;
	nX = UnitGetX_ypi(ptUnit);
	nY = UnitGetY_a1(ptUnit);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX, nY, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX + 1, nY + 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX + 1, nY - 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX - 1, nY + 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_MONSTERCORPSEEXPLODE, nX - 1, nY - 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX, nY, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY + 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY - 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY + 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY - 1, 1);
	SoundInstCreateOrReuse(1881, ptUnit, 0, 0, 0);
}

static void __fastcall MonUniqueStartQuestDeathFx(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	switch (ptUnit->dwClassId)
	{
	case 156:
		if (ptUnit->dwMode == 0)
			QuestsFXOnAndarielDeath(ptUnit);
		break;
	case 45:
		if (ptUnit->dwMode == 0)
			QuestsFXOnCountessDeath(ptUnit);
		break;
	case 229:
		if (ptUnit->dwMode == 0)
			QuestsFXOnRadamentDeath(ptUnit);
		break;
	case 211:
		if (ptUnit->dwMode == 0)
			QuestsFXOnDurielDeath(ptUnit);
		break;
	case 242:
		if (ptUnit->dwMode == 0)
			QuestsFXOnMephistoDeath(ptUnit);
		break;
	case 243:
		if (ptUnit->dwMode == 0)
			QuestsFXOnDiabloDeath(ptUnit);
		break;
	case 267:
		if (ptUnit->dwMode == 0)
			QuestsFXOnBloodravenDeath(ptUnit);
		break;
	case 284:
		if (ptUnit->dwMode == 14)
			QuestsFXOnMaggotQueenSequence(ptUnit);
		break;
	case 366:
		if (ptUnit->dwMode == 0)
			QuestsFXOnCompellingOrbDeath(ptUnit);
		break;
	case 256:
		if (ptUnit->dwMode == 0)
			QuestsFXOnIzualDeath(ptUnit);
		break;
	}
}

static void __fastcall MonUniqueSpawnDeathMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;

	if (!fUnique && eMod == 18)
		return;
	UnitGetAnimFrameAndCount_34k(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 0)
		return;
	if (dwEvent != 4)
		return;
	if (eMod == 10)
	{
		MissileSpawnTowardsPosition(ptUnit, MISSILE_CORPSEPOISONCLOUD, UnitGetX_ypi(ptUnit), UnitGetY_a1(ptUnit), StatsUnitGetValue_8t(ptUnit, 12));
		return;
	}
	if (eMod == 18)
	{
		SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_COLDUNIQUE, 65535, StatsUnitGetValue_8t(ptUnit, 12), MissileTblsGetVel_fq(MISSILE_FROSTNOVA));
	}
}

static void __fastcall MonUniqueUpdateDeathAndDead(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;
	CMONUNIQUE *ptUnique;

	if (ptUnit->dwMode == 0)
	{
		UnitGetAnimFrameAndCount_34k(ptUnit, &dwEvent, &dwFrameCount);
		if (dwEvent != 13)
			return;
		GfxUnitRemoveAllOverlays(ptUnit);
		GfxUnitAddOverlay(ptUnit, 52, 5, 0, 0, 0, 0, 0);
		GfxUnitAddOverlay(ptUnit, 156, 5, 0, 0, 0, 0, 0);
		ptUnit->bAnimEvent = 0;
		return;
	}
	if (ptUnit->dwMode != 12)
		return;
	ptUnique = MonsterGetUnique(CMonsterData(ptUnit));
	if (SeedRand_0fv(&ptUnit->tSeed, 100) != 0)
		return;
	if (ptUnique->nCrittersAsked >= 100)
		return;
	UnitGetX_ypi(ptUnit);
	UnitGetY_a1(ptUnit);
	CritterSpawnNear(ptUnit, MISSILE_PANTHERJAV2, 4);
	ptUnique->nCrittersAsked += 4;
}

static void __fastcall MonUniqueCreateRatesForUnique(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD hList;

	if (eMod != 6)
		return;
	StatsUnitFreeStateLists_m78(ptUnit);
	hList = StatsAllocList_67n(0, 4, 0, 1, ptUnit->dwId);
	StatsListSetValueA_clo(hList, 67, 100);
	StatsUnitLinkList_bw(ptUnit, hList);
	if (fUnique)
	{
		hList = StatsAllocList_67n(0, 4, 0, 1, ptUnit->dwId);
		StatsListSetValueA_clo(hList, 68, 100);
		StatsUnitLinkList_bw(ptUnit, hList);
	}
	UnitUpdateAnimRate_jz(ptUnit);
}

static void __fastcall MonUniqueCreateFixedRates(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD hList;

	StatsUnitFreeStateLists_m78(ptUnit);
	hList = StatsAllocList_67n(0, 4, 0, 1, ptUnit->dwId);
	StatsListSetValueA_clo(hList, 67, 20);
	StatsUnitLinkList_bw(ptUnit, hList);
	hList = StatsAllocList_67n(0, 4, 0, 1, ptUnit->dwId);
	StatsListSetValueA_clo(hList, 68, 120);
	StatsUnitLinkList_bw(ptUnit, hList);
	UnitUpdateAnimRate_jz(ptUnit);
}

static void __fastcall MonUniqueSpawnLightMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;

	if (!fUnique)
		return;
	UnitGetAnimFrameAndCount_34k(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 3)
		return;
	if (dwEvent != 2)
		return;
	MonUniqueSpawnRingMissiles(ptUnit, MISSILE_LIGHTUNIQUE, StatsUnitGetValue_8t(ptUnit, 12) >> 1);
}

static void __fastcall MonUniqueSpawnRingMissiles(UNIT *ptUnit, DWORD dwMissile, DWORD dwCount)
{
	CMISSILEARGS tMissile;
	int anX[4];
	int anY[4];
	int i;
	int j;
	int nX;
	int nY;

	if (!dwCount)
		dwCount = 1;
	if (dwMissile == 195 && !((BYTE)MonsterGetUnique(CMonsterData(ptUnit))->wFlags & 2))
		return;
	memset(&tMissile, 0, sizeof(tMissile));
	tMissile.dwFlags = 33;
	tMissile.hSource = ptUnit;
	tMissile.nX = UnitGetX_ypi(ptUnit);
	tMissile.nY = UnitGetY_a1(ptUnit);
	tMissile.nLevel = dwCount;
	tMissile.dwMissile = dwMissile;
	if (dwMissile != 321)
		tMissile.pfnModify = SkillsSorOnMissileMadeSetPath;
	anX[0] = 0;
	anX[1] = 1;
	anX[2] = 0;
	anX[3] = -1;
	anY[0] = -1;
	anY[1] = 0;
	anY[2] = 1;
	anY[3] = 0;
	for (i = 0; i < 4; i++)
	{
		nX = UnitGetX_ypi(ptUnit) + anX[i];
		nY = UnitGetY_a1(ptUnit) + anY[i];
		for (j = 0; j < 2; j++)
		{
			tMissile.dwModifyArg = j;
			tMissile.nDX = nX;
			tMissile.nDY = nY;
			MissileSpawnFromArgs(&tMissile);
		}
	}
}

static void __fastcall MonUniqueSpawnLightOnHit(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	if (!fUnique)
		return;
	if (ptUnit->dwMode == 3)
		return;
	MonUniqueSpawnRingMissiles(ptUnit, MISSILE_LIGHTUNIQUE, StatsUnitGetValue_8t(ptUnit, 12) >> 1);
}

static void __fastcall MonUniqueSpawnBugLightning(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;

	UnitGetAnimFrameAndCount_34k(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 3 && ptUnit->dwMode != 0)
		return;
	if (dwEvent != 2)
		return;
	MonUniqueSpawnRingMissiles(ptUnit, MISSILE_BUGLIGHTNING, StatsUnitGetValue_8t(ptUnit, 12));
}

static void __fastcall MonUniqueSpawnSideMissiles(UNIT *ptMissile, DWORD eMod, BOOL fUnique)
{
	D2SEED tSeed;
	DWORD dwClass;
	UNIT *ptOwner;
	CMONUNIQUE *ptUnique;
	PATH *hPath;
	UNIT *ptTarget;
	int nX;
	int nY;
	int nStepX;
	int nStepY;
	int nCount;
	DWORD dwMissileLevel;
	MISSILESTXT *ptStats;

	if (!fUnique)
		return;
	if (ptMissile->eType != UNIT_MISSILE)
		return;
	dwClass = ptMissile->dwClassId;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(dwClass);
	if (!ptStats || dwClass == 327 || ptStats->Explosion)
		return;
	ptUnique = MonsterGetUnique(CMonsterData(ptOwner));
	if ((BYTE)ptUnique->wFlags & 1)
		return;
	hPath = ptMissile->ptPath;
	ptTarget = UnitFindPathTarget(ptOwner);
	if (!ptTarget)
	{
		nX = PathGetTargetX_lcRaw((DWORD)hPath);
		nY = PathGetTargetY_ojRaw((DWORD)hPath);
	}
	else
	{
		nX = UnitGetX_ypi(ptTarget);
		nY = UnitGetY_a1(ptTarget);
	}
	SeedInit_99f(&tSeed);
	SeedSet_zey(&tSeed, 1397049683);
	tSeed.dwHigh = ptOwner->dwId;
	nStepX = (int)UnitGetX_ypi(ptOwner) - nX;
	nStepY = (int)UnitGetY_a1(ptOwner) - nY;
	if (nStepX < 0)
		nStepX = -1;
	else if (nStepX > 0)
		nStepX = 1;
	if (nStepY < 0)
		nStepY = -1;
	else if (nStepY > 0)
		nStepY = 1;
	if ((int)dwClass >= 63 && (int)dwClass <= 66)
	{
		nStepY = 0;
		nStepX = 0;
	}
	nCount = (int)SeedRand_0fv(&tSeed, 2) + 1;
	ptUnique->wFlags |= 1;
	for (; nCount > 0; nCount--)
	{
		dwMissileLevel = MissileGetLevel_a07(ptMissile);
		MissileSpawnTowardsPosition(ptOwner, dwClass, nX - nStepY, nY + nStepX, dwMissileLevel);
		dwMissileLevel = MissileGetLevel_a07(ptMissile);
		MissileSpawnTowardsPosition(ptOwner, dwClass, nX + nStepY, nY - nStepX, dwMissileLevel);
		nStepX += nStepX;
		nStepY += nStepY;
	}
	ptUnique->wFlags &= 65534;
}

void __fastcall MonUniqueRunModsAtModeStart(UNIT *ptUnit)
{
	MonUniqueRunModColumn(ptUnit, NULL, 0);
}

static void __fastcall MonUniqueRunModColumn(UNIT *ptUnit, UNIT *ptMissile, DWORD dwColumn)
{
	CMONSTERDATA *ptMonData;
	CMONUNIQUE *ptUnique;
	BOOL fUnique;
	DWORD eMod;
	PFNUNIQUEMOD pfnMod;
	int i;

	ptMonData = CMonsterData(ptUnit);
	ptUnique = MonsterGetUnique(ptMonData);
	fUnique = MonsterTestDataFlag(ptMonData, 1) != 0;
	if (dwColumn != MODE_MISSILEFIRE)
	{
		for (i = 0; i < 9; i++)
		{
			eMod = ptUnique->adwMods[i];
			pfnMod = sgtUniqueMods.spfnUniqueModMode[eMod][dwColumn];
			if (pfnMod)
				pfnMod(ptUnit, eMod, fUnique);
		}
		return;
	}
	for (i = 0; i < 9; i++)
	{
		eMod = ptUnique->adwMods[i];
		pfnMod = sgtUniqueMods.spfnUniqueModMode[eMod][MODE_MISSILEFIRE];
		if (pfnMod)
		{
#line 796
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnMod), "spfnUniqueModMode[eMod][MODE_MISSILEFIRE]");
			sgtUniqueMods.spfnUniqueModMode[eMod][MODE_MISSILEFIRE](ptMissile, eMod, fUnique);
		}
	}
}

void __fastcall MonUniqueRunModsAtModeEnd(UNIT *ptUnit)
{
	MonUniqueRunModColumn(ptUnit, NULL, 1);
}

void __fastcall MonUniqueRunModsAtFrame(UNIT *ptUnit)
{
	MonUniqueRunModColumn(ptUnit, NULL, 2);
}

void __fastcall MonUniqueRunModsAtHit(UNIT *ptUnit)
{
	MonUniqueRunModColumn(ptUnit, NULL, 3);
}

void __fastcall MonUniqueRunModsAtMissile(UNIT *ptUnit, UNIT *ptMissile)
{
	if (ptUnit && ptMissile && ptUnit->eType == UNIT_MONSTER)
		MonUniqueRunModColumn(ptUnit, ptMissile, MODE_MISSILEFIRE);
}

void __fastcall MonUniqueWriteModsText(UNIT *ptUnit, WORD *pwszText, int nMax)
{
	CMONSTERDATA *ptMonData;
	CMONUNIQUE *ptUnique;
	DWORD eMod;
	DWORD eFont;
	const WORD *pwszName;
	int nLength;
	int nWidth;
	int i;

	pwszText[0] = 0;
	ptMonData = CMonsterData(ptUnit);
	if (MonsterIsMinion(ptUnit))
	{
		D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3221));
		return;
	}
	MonsterGetUnique(ptMonData);
	ptUnique = MonsterGetUnique(ptMonData);
	eFont = D2WinFontSet(6);
	nLength = 0;
	nWidth = 0;
	for (i = 0; i < 9; i++)
	{
		eMod = ptUnique->adwMods[i];
		if (sgtUniqueMods.sgawUniqueModName[eMod])
		{
			if (i && nLength + 1 < nMax - 1)
			{
				D2LangUnicodestrcat(pwszText, sgwszSeparator);
				nLength++;
				nWidth += D2WinFontGetTextWidth(sgwszSeparator);
			}
			if (nLength < nMax - 1)
			{
				pwszName = (const WORD *)D2LangStrGetStringByIndex(sgtUniqueMods.sgawUniqueModName[eMod]);
				if (D2LangUnicodestrlen(pwszName) + nLength < nMax - 1)
				{
					nLength += D2LangUnicodestrlen(pwszName);
					nWidth += D2WinFontGetTextWidth(pwszName);
					D2LangUnicodestrcat(pwszText, pwszName);
				}
			}
			if (nWidth > 480)
			{
				D2WinFontSet(eFont);
				return;
			}
		}
	}
	D2WinFontSet(eFont);
}
