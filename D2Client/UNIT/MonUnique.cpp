#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\MonUnique.cpp"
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
static void __fastcall MonUniqueAddResistances(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSlowDown(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnMissileAtFrame4(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueSpawnMissilesAtFrame4(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
static void __fastcall MonUniqueOnModTeleportFx(UNIT *ptUnit, DWORD eMod, BOOL fUnique);

struct CHAMPIONNAME
{
	DWORD eMod;
	WORD wName;
};

static const CHAMPIONNAME sgatChampionNames[5] =
{
	{ 16, 3220 },
	{ 36, 10882 },
	{ 37, 10883 },
	{ 38, 10884 },
	{ 39, 10885 },
};
extern const int scnChampionNames = arrsize(sgatChampionNames);

static PFNUNIQUEMOD sgapfnUniqueMod[NUM_UNIQUEMODS] =
{
	{ NULL },
	{ MonUniqueRollName },
	{ NULL },
	{ MonUniqueCreateLight },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ MonUniqueAddResistances },
	{ MonUniqueAddResistances },
	{ NULL },
	{ MonUniqueClearCounter },
	{ MonUniqueRollName },
	{ NULL },
	{ NULL },
	{ NULL },
	{ MonUniqueRollName },
	{ MonUniqueAddResistances },
	{ MonUniqueAddResistances },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ MonUniqueAddResistances },
	{ NULL },
	{ MonUniqueAddResistances },
	{ MonUniqueAddTeleportSkill },
	{ MonUniqueAddResistances },
	{ MonUniqueAddResistances },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ NULL },
	{ MonUniqueRollName },
	{ MonUniqueRollName },
	{ MonUniqueRollName },
	{ MonUniqueRollName },
	{ NULL },
	{ NULL },
	{ NULL },
};
static PFNUNIQUEMOD spfnUniqueModMode[NUM_UNIQUEMODS][5] =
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
	{ NULL, NULL, MonUniqueSpawnMissileAtFrame4, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnMissilesAtFrame4, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, MonUniqueSlowDown, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonUniqueOnModTeleportFx, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonUniqueSpawnDeathMissiles, NULL, NULL },
};
static WORD sgawUniqueModName[NUM_UNIQUEMODS] =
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
	0, 0,
	0, 0,
	0, 0,
	0, 0,
	0, 0,
	0,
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
	SUPERUNIQUESTXT *ptStats;
	int i;

	if (!fUnique)
		return;
	Unicode wszText[300];
	strcpy(szSeparator, " ");
	D2LangUnicodetoUnicode(sgwszSeparator, szSeparator, 2);
	ptMonData = CMonsterData(ptUnit);
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	pwNameNumber = MonUniqueGetNameNumber(MonsterGetUnique(ptMonData));
	if (*pwNameNumber >= 65469)
	{
		ptStats = (SUPERUNIQUESTXT *)MonsterTblsGetSuperUnique(*pwNameNumber - 65469);
#line 110
		D2ASSERT(ptStats);
		MonsterSetName(ptMonData, ptStats->wszName);
		return;
	}
	dwClass = ptUnit->dwClassId;
	if (MonsterIsChampion(ptUnit))
	{
		for (i = 0; i < scnChampionNames - 1; i++)
		{
			if (sgatChampionNames[i].eMod == eMod)
				break;
		}
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(dwClass);
		UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(10870), (const WORD *)D2LangStrGetStringByIndex(sgatChampionNames[i].wName), ptMonStats->awName, 0);
		MonsterSetName(ptMonData, (const WORD *)wszText);
	}
	else
	{
		SeedSet(ptSeed, *pwNameNumber);
		if (eMod == 12)
		{
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3111));
			return;
		}
		switch ((int)dwClass)
		{
		case 242:
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3062));
			return;
		case 211:
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3054));
			return;
		case 156:
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3021));
			return;
		case 243:
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3060));
			return;
		case 544:
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(3061));
			return;
		case 256:
			MonsterSetName(ptMonData, (const WORD *)D2LangStrGetStringByIndex(1014));
			return;
		}
		UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1721), MonsterTblsGetRandomUniquePrefix(ptUnit), MonsterTblsRollUniqueSuffix(ptUnit), 0);
		if (SeedRand(ptSeed, 100) < 50)
		{
			UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1722), MonsterTblsGetRandomUniquePrefix(ptUnit), MonsterTblsRollUniqueSuffix(ptUnit), MonsterTblsRollUniqueAppellation(ptUnit), 0);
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
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
	if (MonsterTestDataFlag(CMonsterData(ptUnit), 4))
	{
		ptSeed = (D2SEED *)&ptUnit->tSeed;
		dwLight = (DWORD)DLightMapCreateLight(ptUnit, 0, 7, 255, (BYTE)SeedRand(ptSeed, 256), (BYTE)SeedRand(ptSeed, 256), (BYTE)SeedRand(ptSeed, 256));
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
	SkillsSetSkillLevel(ptUnit, SKILL_MONTELEPORT, 1, 1);
	SkillsSetNodeMode(SkillsFindByKey(ptUnit, 184), 4);
}

static void __fastcall MonUniqueAddResistances(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	int nFire;
	int nLight;
	int nCold;
	int nPoison;
	int nDamage;
	int nMagic;
	int nHigh;
	int nResist;

	if (!fUnique)
		return;
	if (eMod == 28)
		StatsUnitSetValue(ptUnit, 31, StatsUnitGetValue(ptUnit, 31) * 2);
	nHigh = 0;
	nFire = StatsUnitGetValue(ptUnit, 39);
	nLight = StatsUnitGetValue(ptUnit, 41);
	nCold = StatsUnitGetValue(ptUnit, 43);
	nPoison = StatsUnitGetValue(ptUnit, 45);
	nDamage = StatsUnitGetValue(ptUnit, 36);
	nMagic = StatsUnitGetValue(ptUnit, 37);
	if (nFire >= 100)
		nHigh++;
	if (nLight >= 100)
		nHigh++;
	if (nCold >= 100)
		nHigh++;
	if (nPoison >= 100)
		nHigh++;
	if (nDamage >= 100)
		nHigh++;
	if (nMagic >= 100)
		nHigh++;
	if (nHigh >= 2)
		return;
	if (eMod == 8)
	{
		if (nCold < 100)
		{
			nCold += 75;
			StatsUnitSetValue(ptUnit, 43, nCold);
			if (nCold >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
		if (nFire < 100)
		{
			nFire += 75;
			StatsUnitSetValue(ptUnit, 39, nFire);
			if (nFire >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
		if (nLight < 100)
		{
			nResist = nLight + 75;
			StatsUnitSetValue(ptUnit, 41, nResist);
			if (nResist >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
	}
	else if (eMod == 9)
		StatsUnitSetValue(ptUnit, 39, nFire + 75);
	else if (eMod == 18)
		StatsUnitSetValue(ptUnit, 43, nCold + 75);
	else if (eMod == 17)
		StatsUnitSetValue(ptUnit, 41, nLight + 75);
	else if (eMod == 23)
		StatsUnitSetValue(ptUnit, 45, nPoison + 75);
	else if (eMod == 25)
		StatsUnitSetValue(ptUnit, 37, nMagic + 20);
	else if (eMod == 27)
	{
		if (nCold < 75)
		{
			nCold += 20;
			StatsUnitSetValue(ptUnit, 43, nCold);
			if (nCold >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
		if (nFire < 75)
		{
			nFire += 20;
			StatsUnitSetValue(ptUnit, 39, nFire);
			if (nFire >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
		if (nLight < 75)
		{
			nResist = nLight + 20;
			StatsUnitSetValue(ptUnit, 41, nResist);
			if (nResist >= 100)
				nHigh++;
		}
		if (nHigh >= 2)
			return;
		return;
	}
	else if (eMod == 28)
		StatsUnitSetValue(ptUnit, 36, nDamage + 50);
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
			pfnMod = sgapfnUniqueMod[adwFirst[i]];
			if (pfnMod)
				pfnMod(ptUnit, adwFirst[i], fUnique);
		}
		for (i = 0; i < 9; i++)
		{
			pfnMod = sgapfnUniqueMod[ptUnique->adwMods[i]];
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
	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 0)
		return;
	if (dwEvent != 4)
		return;
	nX = D2CommonUnitGetX(ptUnit);
	nY = D2CommonUnitGetY(ptUnit);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX, nY, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY + 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX + 1, nY - 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY + 1, 1);
	MissileSpawnAtPosition(ptUnit, MISSILE_FIREEXPLOSION, nX - 1, nY - 1, 1);
	SoundInstCreateOrReuse(2458, ptUnit, 0, 0, 0);
}

static void __fastcall MonUniqueSpawnCorpseExplodeFire(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;
	int nX;
	int nY;

	if (!fUnique)
		return;
	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 0)
		return;
	if (dwEvent != 4)
		return;
	nX = D2CommonUnitGetX(ptUnit);
	nY = D2CommonUnitGetY(ptUnit);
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
	SoundInstCreateOrReuse(2458, ptUnit, 0, 0, 0);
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
	case 479:
		if (ptUnit->dwMode == 0)
			QuestsFXOnMonster479Death(ptUnit);
		break;
	case 544:
		if (ptUnit->dwMode == 0)
			QuestsFXOnMonster544Death();
		break;
	case 540:
	case 541:
	case 542:
		if (ptUnit->dwMode == 0)
			QuestsFXOnMonster540To542Death(ptUnit);
		break;
	}
}

static void __fastcall MonUniqueSpawnDeathMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;

	if (!fUnique && eMod == 18)
		return;
	if (eMod == 42 && ptUnit->dwMode == 0)
		SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, 90, 65535, StatsUnitGetValue(ptUnit, 12), MissileTblsGetVel(90));
	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 0)
		return;
	if (dwEvent != 4)
		return;
	if (eMod == 10)
	{
		MissileSpawnTowardsPosition(ptUnit, MISSILE_CORPSEPOISONCLOUD, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), StatsUnitGetValue(ptUnit, 12));
		return;
	}
	if (eMod == 18)
	{
		SkillsSpawnMissileCircleAtUnit(ptUnit, ptUnit, MISSILE_COLDUNIQUE, 65535, StatsUnitGetValue(ptUnit, 12), MissileTblsGetVel(MISSILE_FROSTNOVA));
	}
}

static void __fastcall MonUniqueUpdateDeathAndDead(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;
	CMONUNIQUE *ptUnique;

	if (ptUnit->dwMode == 0)
	{
		UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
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
	if (SeedRand(&ptUnit->tSeed, 100) != 0)
		return;
	if (ptUnique->nCrittersAsked >= 100)
		return;
	D2CommonUnitGetX(ptUnit);
	D2CommonUnitGetY(ptUnit);
	CritterSpawnNear(ptUnit, MISSILE_PANTHERJAV2, 4);
	ptUnique->nCrittersAsked += 4;
}

static void __fastcall MonUniqueCreateRatesForUnique(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD hList;

	if (eMod != 6)
		return;
	StatsUnitFreeStateLists(ptUnit);
	hList = StatsAllocList(0, 4, 0, 1, ptUnit->dwId);
	StatsListSetValueA(hList, 67, 100);
	StatsUnitLinkList(ptUnit, hList);
	if (fUnique)
	{
		hList = StatsAllocList(0, 4, 0, 1, ptUnit->dwId);
		StatsListSetValueA(hList, 68, 100);
		StatsUnitLinkList(ptUnit, hList);
	}
	UnitUpdateAnimRate(ptUnit);
}

static void __fastcall MonUniqueSlowDown(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD hList;

	if (eMod != 36)
		return;
	StatsUnitFreeStateLists(ptUnit);
	hList = StatsAllocList(0, 4, 0, 1, ptUnit->dwId);
	StatsListSetValueA(hList, 67, -50);
	StatsUnitLinkList(ptUnit, hList);
	UnitUpdateAnimRate(ptUnit);
}

static void __fastcall MonUniqueCreateFixedRates(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD hList;

	StatsUnitFreeStateLists(ptUnit);
	hList = StatsAllocList(0, 4, 0, 1, ptUnit->dwId);
	StatsListSetValueA(hList, 67, 20);
	StatsUnitLinkList(ptUnit, hList);
	hList = StatsAllocList(0, 4, 0, 1, ptUnit->dwId);
	StatsListSetValueA(hList, 68, 120);
	StatsUnitLinkList(ptUnit, hList);
	UnitUpdateAnimRate(ptUnit);
}

static void __fastcall MonUniqueSpawnLightMissiles(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;

	if (!fUnique)
		return;
	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 3)
		return;
	if (dwEvent != 2)
		return;
	MonUniqueSpawnRingMissiles(ptUnit, MISSILE_LIGHTUNIQUE, StatsUnitGetValue(ptUnit, 12) >> 1);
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
	tMissile.nX = D2CommonUnitGetX(ptUnit);
	tMissile.nY = D2CommonUnitGetY(ptUnit);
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
		nX = D2CommonUnitGetX(ptUnit) + anX[i];
		nY = D2CommonUnitGetY(ptUnit) + anY[i];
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
	MonUniqueSpawnRingMissiles(ptUnit, MISSILE_LIGHTUNIQUE, StatsUnitGetValue(ptUnit, 12) >> 1);
}

static void __fastcall MonUniqueSpawnBugLightning(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwEvent;
	DWORD dwFrameCount;

	UnitGetAnimFrameAndCount(ptUnit, &dwEvent, &dwFrameCount);
	if (ptUnit->dwMode != 3 && ptUnit->dwMode != 0)
		return;
	if (dwEvent != 2)
		return;
	MonUniqueSpawnRingMissiles(ptUnit, MISSILE_BUGLIGHTNING, StatsUnitGetValue(ptUnit, 12));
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
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwClass);
	if (!ptStats || dwClass == 327 || ptStats->Explosion)
		return;
	ptUnique = MonsterGetUnique(CMonsterData(ptOwner));
	if ((BYTE)ptUnique->wFlags & 1)
		return;
	hPath = ptMissile->ptPath;
	ptTarget = UnitFindPathTarget(ptOwner);
	if (!ptTarget)
	{
		nX = PathGetTargetXRaw((DWORD)hPath);
		nY = PathGetTargetYRaw((DWORD)hPath);
	}
	else
	{
		nX = D2CommonUnitGetX(ptTarget);
		nY = D2CommonUnitGetY(ptTarget);
	}
	SeedInit(&tSeed);
	SeedSet(&tSeed, 1397049683);
	tSeed.dwHigh = ptOwner->dwId;
	nStepX = (int)D2CommonUnitGetX(ptOwner) - nX;
	nStepY = (int)D2CommonUnitGetY(ptOwner) - nY;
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
	ptUnique->wFlags |= 1;
	dwMissileLevel = MissileGetLevel(ptMissile);
	MissileSpawnTowardsPosition(ptOwner, dwClass, nX - nStepY, nY + nStepX, dwMissileLevel);
	dwMissileLevel = MissileGetLevel(ptMissile);
	MissileSpawnTowardsPosition(ptOwner, dwClass, nX + nStepY, nY - nStepX, dwMissileLevel);
	ptUnique->wFlags &= 65534;
}

static void __fastcall MonUniqueSpawnMissileAtFrame4(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwFrame;
	DWORD dwCount;

	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	if (!ptUnit->dwMode && dwFrame == 4)
		MissileSpawnTowardsPosition(ptUnit, 42, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 1);
}

static void __fastcall MonUniqueSpawnMissilesAtFrame4(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	DWORD dwFrame;
	DWORD dwCount;
	int nKind;

	nKind = ((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->AIParam[0];
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	if (!ptUnit->dwMode && dwFrame == 4)
	{
		if (nKind == 1)
			MissileSpawnTowardsPosition(ptUnit, 427, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), nKind);
		else if (nKind >= 2)
			MissileSpawnTowardsPosition(ptUnit, 428, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 1);
		MissileSpawnTowardsPosition(ptUnit, 426, (int)D2CommonUnitGetX(ptUnit), (int)D2CommonUnitGetY(ptUnit), 1);
	}
}

void __fastcall MonUniqueSpawnTeleportFx(UNIT *ptUnit)
{
	int nX;
	int nY;

	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	MissileSpawnAtPosition(ptUnit, 117, nX, nY, 1);
	MissileSpawnAtPosition(ptUnit, 545, nX, nY, 1);
	SoundInstCreateOrReuse(2458, ptUnit, 0, 0, 0);
}

static void __fastcall MonUniqueOnModTeleportFx(UNIT *ptUnit, DWORD eMod, BOOL fUnique)
{
	MonUniqueSpawnTeleportFx(ptUnit);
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
			pfnMod = spfnUniqueModMode[eMod][dwColumn];
			if (pfnMod)
				pfnMod(ptUnit, eMod, fUnique);
		}
		return;
	}
	for (i = 0; i < 9; i++)
	{
		eMod = ptUnique->adwMods[i];
		pfnMod = spfnUniqueModMode[eMod][MODE_MISSILEFIRE];
		if (pfnMod)
		{
#line 1019
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnMod), "spfnUniqueModMode[eMod][MODE_MISSILEFIRE]");
			spfnUniqueModMode[eMod][MODE_MISSILEFIRE](ptMissile, eMod, fUnique);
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

void __fastcall MonUniqueWriteModsText(UNIT *ptUnit, WORD *pwszText, int nMax, WORD wKind)
{
	CMONSTERDATA *ptMonData;
	CMONUNIQUE *ptUnique;
	DWORD eMod;
	DWORD eFont;
	const WORD *pwszName;
	int nLength;
	int nWidth;
	int nWritten;
	int i;

	pwszText[0] = 0;
	ptMonData = CMonsterData(ptUnit);
	if (MonsterIsMinion(ptUnit))
	{
		if (wKind)
		{
			D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(wKind));
			D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3995));
			D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3221));
			return;
		}
		D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3221));
		return;
	}
	MonsterGetUnique(ptMonData);
	ptUnique = MonsterGetUnique(ptMonData);
	eFont = D2WinFontSet(6);
	nLength = 0;
	nWidth = 0;
	nWritten = 0;
	if (wKind)
	{
		nWritten = 1;
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(wKind));
		nLength = D2LangUnicodestrlen((const WORD *)D2LangStrGetStringByIndex(wKind));
		nWidth = D2WinFontGetTextWidth((const WORD *)D2LangStrGetStringByIndex(wKind));
	}
	for (i = 0; i < 9; i++)
	{
		eMod = ptUnique->adwMods[i];
		if (sgawUniqueModName[eMod])
		{
			if (nWritten && nLength + 1 < nMax - 1)
			{
				D2LangUnicodestrcat(pwszText, sgwszSeparator);
				nLength++;
				nWidth += D2WinFontGetTextWidth(sgwszSeparator);
			}
			if (nLength < nMax - 1)
			{
				pwszName = (const WORD *)D2LangStrGetStringByIndex(sgawUniqueModName[eMod]);
				if (D2LangUnicodestrlen(pwszName) + nLength < nMax - 1)
				{
					nLength += D2LangUnicodestrlen(pwszName);
					nWidth += D2WinFontGetTextWidth(pwszName);
					D2LangUnicodestrcat(pwszText, pwszName);
					nWritten++;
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
