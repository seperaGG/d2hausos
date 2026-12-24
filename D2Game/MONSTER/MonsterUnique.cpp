#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterUnique.cpp"

#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "MonsterUnique.h"
#include "MonsterMode.h"
#include "MonsterMsg.h"
#include "../GAME/Event.h"
#include "../ITEMS/Items.h"
#include "../ITEMS/ItemMode.h"
#include "../MISSILES/Missiles.h"
#include "../OBJECTS/objrgn.h"
#include "../PLAYER/PlayerPets.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a3q5.h"
#include "../QUESTS/a5q5.h"
#include "../QUESTS/QuestsFX.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GUILDS/Guilds.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillSor.h"
#include "Fog.imports.h"

#define UNIT_MONSTER		1
#define UNIT_OBJECT			2
#define UNIT_MISSILE		3

#define MODE_MISSILEFIRE	5
#define UNIQUE_MAX_MODS		9
#define NUM_DIFFICULTY_LEVELS	3
#define NUM_UNIQUE_MODS		43
#define NUM_UNIQUE_MODTYPES	14
#define NUM_MODE_CALLS		6

struct MONSTERUNIQUE
{
 	WORD		wUniqueId;
 	BYTE		unobserved_02[2];
 	DWORD		dwUnique;
 	DWORD		dwSuperUnique;
 	DWORD		dwChampion;
 	DWORD		dwRegionCounted;
 	DWORD		dwMinion;
 	DWORD		adwField18New[3];
 	int			nBurstFrame;
 	WORD		wFlags;
 	BYTE		unobserved_1e[2];
 	int			aeMods[UNIQUE_MAX_MODS];
};

#define MONSTERDATA7(hUnit)	((MONSTERDATA *)(hUnit)->uTypeData)

struct MONREGIOND2GAME7
{
 	BYTE		unobserved_000[296];
 	int			nUniques;
};

struct SUPERUNIQUED2GAME7
{
 	BYTE		unobserved_00[180];
 	DWORD		dwClass;
 	int			aeMods[3];
 	int			nMinGrp;
 	int			nMaxGrp;
 	DWORD		dwAutoPos;
 	DWORD		dwEClass;
 	DWORD		dwStacks;
};

struct MONSTATSD2GAME7
{
 	BYTE		unobserved_000[484];
 	BYTE		abAIParam[5];
 	BYTE		unobserved_1e9[508 - 489];
 	int			nElMinD;
 	int			nElMaxD;
 	BYTE		unobserved_204[556 - 516];
 	int			anA1MinD[3];
 	int			anA1MaxD[3];
};

BOOL __fastcall AiUseSkillInMode(GAME *ptGame, UNIT *hUnit, int eMode, int nSkill, UNIT *hTarget, int nX, int nY);

#define MONSTERCLASS_ROTWALKER		436
#define MonsterGetClassBase(hUnit)	MonsterUnitGetTypeLocalIndex(hUnit)

typedef void (__fastcall *PFNUNIQUEMODMODE)(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
typedef void (__fastcall *PFNUNIQUEMODINIT)(UNIT *hUnit, int eMod, BOOL fCount);
typedef BOOL (__fastcall *PFNUNIQUEMODTYPESETUP)(UNIT *hUnit, int *peMod);

static const int sganChampionMods[5] = { 16, 36, 37, 38, 39 };
extern const int sgnChampionMods = sizeof(sganChampionMods) / sizeof(sganChampionMods[0]);
static const int sganUniqueDamageStats[5][3] =
{
	{ 48, 49, -1 }, { 50, 51, -1 }, { 52, 53, -1 }, { 54, 55, 56 }, { 57, 58, 59 },
};
static DWORD sgadwUniqueModInherit[NUM_UNIQUE_MODS] =
{
	1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0,
	0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0,
};
struct UNIQUEMODSKILL
{
	int			nLevel;
	int			nShift;
	int			nSkill;
};
static struct UNIQUEMODSKILL sgatUniqueMod30Skills[8] =
{
	{ 0, 2, 98 }, { 0, 1, 102 }, { 0, 0, 108 }, { 0, 1, 114 }, { 0, 2, 123 }, { 0, 2, 122 }, { 20, 2, 118 },
	{ 999, 2, 103 },
};

static inline DWORD MonsterUniqueRandom(D2SEED *ptSeed, DWORD dwMax)
{
	if (dwMax)
		return SeedRand(ptSeed, dwMax);
	else
		return 0;
}

struct MONSTERUNIQUE *__fastcall MonsterUniqueAlloc(GAME *ptGame)
{
	struct MONSTERUNIQUE *ptUnique;
	DWORD i;

#line 88
	ptUnique = (struct MONSTERUNIQUE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(struct MONSTERUNIQUE));
	for (i = 0; i < sizeof(struct MONSTERUNIQUE) / sizeof(DWORD); i++)
		((DWORD *)ptUnique)[i] = 0;
	return ptUnique;
}

void __fastcall MonsterUniqueFree(GAME *ptGame, struct MONSTERUNIQUE *ptUnique)
{
	if (ptUnique)
	{
#line 97
		D2FREEPOOL(ptGame->pMemPool, ptUnique);
	}
}

int *__fastcall MonsterUniqueGetMods(struct MONSTERUNIQUE *ptUnique)
{
	return ptUnique->aeMods;
}

WORD __fastcall MonsterUniqueGetId(struct MONSTERUNIQUE *ptUnique)
{
	return ptUnique->wUniqueId;
}

DWORD __fastcall MonsterUniqueIsChampion(struct MONSTERUNIQUE *ptUnique)
{
	return ptUnique->dwChampion;
}

DWORD __fastcall MonsterUniqueGetField18(struct MONSTERUNIQUE *ptUnique)
{
	return ptUnique->adwField18New[0];
}

DWORD __fastcall MonsterUniqueGetField1C(struct MONSTERUNIQUE *ptUnique)
{
	return ptUnique->adwField18New[1];
}

DWORD __fastcall MonsterUniqueIsSuperUnique(struct MONSTERUNIQUE *ptUnique)
{
	return ptUnique->dwSuperUnique;
}

DWORD __fastcall MonsterUniqueIsCounted(struct MONSTERUNIQUE *ptUnique)
{
	if (!ptUnique)
		return 0;
	return ptUnique->dwRegionCounted;
}

DWORD __fastcall MonsterUniqueIsMinion(struct MONSTERUNIQUE *ptUnique)
{
	return ptUnique->dwMinion;
}

BOOL __fastcall MonsterUniqueHasMods(struct MONSTERUNIQUE *ptUnique)
{
	return ptUnique->aeMods[0] != 0;
}

DWORD __fastcall MonsterUniqueGetBurstFlag(struct MONSTERUNIQUE *ptUnique)
{
	return ptUnique->wFlags & 2;
}

void __fastcall MonsterUniqueModInitId(UNIT *hUnit, int eMod, BOOL fCount)
{
	GAMERECT atRects[2];
	GAME *ptGame;

	if (!fCount)
		return;
	ptGame = SUnitGetGame(hUnit);
	DWORD tNest = (DWORD)UnitGetPathRoom(hUnit);
	DungeonRoomCopyRects((GAMEROOM *)tNest, atRects);
	MONSTERDATA7(hUnit)->ptUnique->wUniqueId =
		(WORD)((ptGame->nFrame + ((int)UnitGetY(hUnit) + (int)UnitGetX(hUnit))) % 65469);
}

void __fastcall MonsterUniqueModInitLife(UNIT *hUnit, int eMod, BOOL fCount)
{
	int nLife;

	nLife = StatsUnitGetValue(hUnit, 6);
	if (!fCount)
		nLife <<= 1;
	else
	{
		if (MONSTERDATA7(hUnit)->ptUnique->dwChampion)
			nLife <<= 2;
		else
			nLife <<= 3;
		StatsUnitSetValue(hUnit, 74, 0);
	}
	StatsUnitSetValue(hUnit, 7, nLife);
	StatsUnitSetValue(hUnit, 6, nLife);
}

void __fastcall MonsterUniqueModInitLevel(UNIT *hUnit, int eMod, BOOL fCount)
{
	if (!fCount)
		return;
	StatsUnitSetValue(hUnit, 12, StatsUnitGetValue(hUnit, 12) + 3);
	StatsUnitSetValue(hUnit, 13, StatsUnitGetBaseValue(hUnit, 13) * 5);
}

void __fastcall MonsterUniqueModInitChampion(UNIT *hUnit, int eMod, BOOL fCount)
{
	DWORD dwExperience;

	if (fCount)
	{
		StatsUnitSetValue(hUnit, 12, StatsUnitGetValue(hUnit, 12) - 1);
		dwExperience = StatsUnitGetBaseValue(hUnit, 13);
		StatsUnitSetValue(hUnit, 13, dwExperience - dwExperience / 5 * 2);
	}
}

void __fastcall MonsterUniqueModInitGhostly(UNIT *hUnit, int eMod, BOOL fCount)
{
	DWORD dwExperience;

	if (fCount)
	{
		MONSTERDATA7(hUnit)->ptUnique->adwField18New[1] = 1;
		StatsUnitSetValue(hUnit, 36, 80);
		StatsUnitSetValue(hUnit, 12, StatsUnitGetValue(hUnit, 12) - 1);
		dwExperience = StatsUnitGetBaseValue(hUnit, 13);
		StatsUnitSetValue(hUnit, 13, dwExperience - dwExperience / 5 * 2);
	}
}

void __fastcall MonsterUniqueModInitFanatic(UNIT *hUnit, int eMod, BOOL fCount)
{
	DWORD dwExperience;

	if (fCount)
	{
		StatsUnitSetValue(hUnit, 16, -70);
		StatsUnitSetValue(hUnit, 12, StatsUnitGetValue(hUnit, 12) - 1);
		dwExperience = StatsUnitGetBaseValue(hUnit, 13);
		StatsUnitSetValue(hUnit, 13, dwExperience - dwExperience / 5 * 2);
	}
}

void __fastcall MonsterUniqueModInitPossessed(UNIT *hUnit, int eMod, BOOL fCount)
{
	DWORD dwExperience;
	int nLife;

	if (fCount)
	{
		MONSTERDATA7(hUnit)->ptUnique->adwField18New[0] = 1;
		nLife = StatsUnitCalcMaxHp(hUnit);
		nLife += nLife * 100 / 100;
		StatsUnitSetValue(hUnit, 7, nLife);
		StatsUnitSetValue(hUnit, 6, nLife);
		StatsUnitSetValue(hUnit, 12, StatsUnitGetValue(hUnit, 12) - 1);
		dwExperience = StatsUnitGetBaseValue(hUnit, 13);
		StatsUnitSetValue(hUnit, 13, dwExperience - dwExperience / 5 * 2);
	}
}

void __fastcall MonsterUniqueModInitBerserk(UNIT *hUnit, int eMod, BOOL fCount)
{
	int nLife;

	if (fCount)
	{
		nLife = StatsUnitCalcMaxHp(hUnit);
		nLife += nLife * -75 / 100;
		StatsUnitSetValue(hUnit, 7, nLife);
		StatsUnitSetValue(hUnit, 6, nLife);
	}
}

void __fastcall MonsterUniqueModInitAlwaysRun(UNIT *hUnit, int eMod, BOOL fCount)
{
	GAME *ptGame;

	ptGame = SUnitGetGame(hUnit);
	EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 75);
}

void __fastcall MonsterUniqueModInitResist(UNIT *hUnit, int eMod, BOOL fCount)
{
	int nFire, nLight, nCold, nPoison, nDamage, nMagic, nCount;
	int nResist;

	if (!fCount)
		return;
	if (eMod == 28)
		StatsUnitSetValue(hUnit, 31, StatsUnitGetValue(hUnit, 31) * 2);
	nCount = 0;
	nFire = StatsUnitGetValue(hUnit, 39);
	nLight = StatsUnitGetValue(hUnit, 41);
	nCold = StatsUnitGetValue(hUnit, 43);
	nPoison = StatsUnitGetValue(hUnit, 45);
	nDamage = StatsUnitGetValue(hUnit, 36);
	nMagic = StatsUnitGetValue(hUnit, 37);
	if (nFire >= 100)
		nCount++;
	if (nLight >= 100)
		nCount++;
	if (nCold >= 100)
		nCount++;
	if (nPoison >= 100)
		nCount++;
	if (nDamage >= 100)
		nCount++;
	if (nMagic >= 100)
		nCount++;
	if (nCount >= 2)
		return;
	if (eMod == 8)
	{
		if (nCold < 100)
		{
			nCold += 75;
			StatsUnitSetValue(hUnit, 43, nCold);
			if (nCold >= 100)
				nCount++;
		}
		if (nCount >= 2)
			return;
		if (nFire < 100)
		{
			nFire += 75;
			StatsUnitSetValue(hUnit, 39, nFire);
			if (nFire >= 100)
				nCount++;
		}
		if (nCount >= 2)
			return;
		if (nLight < 100)
		{
			nResist = nLight + 75;
			StatsUnitSetValue(hUnit, 41, nResist);
			if (nResist >= 100)
				nCount++;
		}
		if (nCount >= 2)
			return;
	}
	else if (eMod == 9)
		StatsUnitSetValue(hUnit, 39, nFire + 75);
	else if (eMod == 18)
		StatsUnitSetValue(hUnit, 43, nCold + 75);
	else if (eMod == 17)
		StatsUnitSetValue(hUnit, 41, nLight + 75);
	else if (eMod == 23)
		StatsUnitSetValue(hUnit, 45, nPoison + 75);
	else if (eMod == 25)
		StatsUnitSetValue(hUnit, 37, nMagic + 20);
	else if (eMod == 27)
	{
		if (nCold < 75)
		{
			nCold += 20;
			StatsUnitSetValue(hUnit, 43, nCold);
			if (nCold >= 100)
				nCount++;
		}
		if (nCount >= 2)
			return;
		if (nFire < 75)
		{
			nFire += 20;
			StatsUnitSetValue(hUnit, 39, nFire);
			if (nFire >= 100)
				nCount++;
		}
		if (nCount >= 2)
			return;
		if (nLight < 75)
		{
			nResist = nLight + 20;
			StatsUnitSetValue(hUnit, 41, nResist);
			if (nResist >= 100)
				nCount++;
		}
		if (nCount >= 2)
			return;
		return;
	}
	else if (eMod == 28)
		StatsUnitSetValue(hUnit, 36, nDamage + 50);
}

void __fastcall MonsterUniqueModInitSkill(UNIT *hUnit, int eMod, BOOL fCount)
{
	if (!fCount)
		return;
	SkillsSetLevel(hUnit, SKILL_MONTELEPORT, 1, 1);
	SkillsSetNodeMode((SKILL *)SkillsFindByKey(hUnit, 184, -1), 4);
	AiSetMonTeleportFlag(hUnit, TRUE);
}

void __fastcall AiThinkNone(GAME *ptGame, UNIT *hUnit, AIPARMS *ptParms)
{
}

void __fastcall MonsterUniqueModInitAura(UNIT *hUnit, int eMod, BOOL fCount)
{
	D2SEED tSeed;
	WORD dwUniqueId;
	int nLevel, nCount, nIndex, i;

	if (!fCount)
		return;
	nLevel = StatsUnitGetValue(hUnit, 12);
	if (!nLevel)
		nLevel = 1;
	nCount = 0;
	for (i = 0; i < 8; i++)
		if (sgatUniqueMod30Skills[i].nLevel <= nLevel)
			nCount++;
	if (!nCount)
		nCount = 1;
	dwUniqueId = MONSTERDATA7(hUnit)->ptUnique->wUniqueId;
	SeedInit(&tSeed);
	SeedSet(&tSeed, dwUniqueId);
	nIndex = (int)SeedRand(&tSeed, nCount);
	if ((int)dwUniqueId - 65469 == 37)
		nIndex = 5;
	SkillsSetLevel(hUnit, sgatUniqueMod30Skills[nIndex].nSkill, nLevel >> sgatUniqueMod30Skills[nIndex].nShift, 1);
	SkillsSetCurrent(hUnit, FALSE, sgatUniqueMod30Skills[nIndex].nSkill, -1);
}

BOOL __fastcall MonsterUniqueTypeSetupStrong(UNIT *hUnit, int *peMod)
{
	*peMod = 5;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupFast(UNIT *hUnit, int *peMod)
{
	*peMod = 6;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupCursed(UNIT *hUnit, int *peMod)
{
	*peMod = 7;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupResistant(UNIT *hUnit, int *peMod)
{
	if (!DrlgGetActNum(DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hUnit))))
		return FALSE;
	*peMod = 8;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupFire(UNIT *hUnit, int *peMod)
{
	*peMod = 9;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupLightning(UNIT *hUnit, int *peMod)
{
	if (MonsterUnitGetTypeLocalIndex(hUnit) == 78)
		return FALSE;
	*peMod = 17;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupCold(UNIT *hUnit, int *peMod)
{
	*peMod = 18;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupManaBurn(UNIT *hUnit, int *peMod)
{
	*peMod = 25;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupSpectral(UNIT *hUnit, int *peMod)
{
	*peMod = 27;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupTeleport(UNIT *hUnit, int *peMod)
{
	if (!((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->bModeA1)
		return FALSE;
	*peMod = 26;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupStoneSkin(UNIT *hUnit, int *peMod)
{
	*peMod = 28;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupShots(UNIT *hUnit, int *peMod)
{
	DWORD dwClass;
	int nType;

	dwClass = hUnit->dwClassId;
	nType = (int)MonsterUnitGetTypeLocalIndex(hUnit);
	if (dwClass == 395)
		return FALSE;
	if (nType == 131)
		return FALSE;
	if (nType == 110)
		return FALSE;
	if (nType == 492)
		return FALSE;
	if (((MONSTATSTXT *)MonsterTblsGetStats(dwClass))->bIsMelee)
		return FALSE;
	*peMod = 29;
	return TRUE;
}

BOOL __fastcall MonsterUniqueTypeSetupAura(UNIT *hUnit, int *peMod)
{
	*peMod = 30;
	return TRUE;
}

void __fastcall MonsterUniqueStrongOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg)
		MonsterUniqueAddDamage(ptGame, hUnit, 21, 22, -1, 1);
}

void __fastcall MonsterUniqueAddDamage(GAME *ptGame, UNIT *hUnit, int nMinStat, int nMaxStat, int nLengthStat, int nMultiply)
{
	MONDIFFICULTYTXT *ptDifficulty;
	STATLIST *ptStatList;
	int nMin, nMax, nToHit, nNewMin, nNewMax;

	nMin = StatsUnitGetValue(hUnit, 21);
	nMax = StatsUnitGetValue(hUnit, 22);
	nToHit = StatsUnitGetValue(hUnit, 19);
	if (nMax <= 0)
		return;
	if (nMax < 1)
		nMax = 1;
	if (nMinStat == 57)
	{
		nNewMin = (DWORD)StatsUnitGetValue(hUnit, nMinStat) + (nMin >> 4);
		nNewMax = StatsUnitGetValue(hUnit, nMaxStat);
		nMax >>= 4;
		nNewMax += nMax;
	}
	else
	{
		nNewMin = (DWORD)StatsUnitGetValue(hUnit, nMinStat) + nMin * nMultiply;
		nNewMax = StatsUnitGetValue(hUnit, nMaxStat);
		nMax *= nMultiply;
		nNewMax += nMax;
	}
	nToHit *= 2;
	ptDifficulty = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptDifficulty)
	{
		nNewMin = ptDifficulty->ChampionDamageBonus * nNewMin / 100;
		nNewMax = ptDifficulty->ChampionDamageBonus * nNewMax / 100;
		nToHit = ptDifficulty->ChampionDamageBonus * nToHit / 100;
	}
	ptStatList = NULL;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		ptStatList = (STATLIST *)StatsFindListByMask(hUnit, 1);
		StatsListSetValueB(ptStatList, nMinStat, nNewMin);
		StatsListSetValueB(ptStatList, nMaxStat, nNewMax);
		StatsListSetValueB(ptStatList, 19, nToHit);
	}
	else
	{
		StatsUnitSetValue(hUnit, nMinStat, nNewMin);
		StatsUnitSetValue(hUnit, nMaxStat, nNewMax);
		StatsUnitSetValue(hUnit, 19, nToHit);
	}
	if (nLengthStat == -1)
		return;
	nNewMin = (DWORD)StatsUnitGetValue(hUnit, nLengthStat) + 40;
	if (UnitGetType(hUnit) == UNIT_MONSTER)
		StatsListSetValueB(ptStatList, nLengthStat, nNewMin);
	else
		StatsUnitSetValue(hUnit, nLengthStat, nNewMin);
}

void __fastcall MonsterUniqueStrongOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	if (dwArg && UnitGetType(hMissile) == UNIT_MISSILE)
		MonsterUniqueAddDamage(ptGame, hMissile, 21, 22, -1, 1);
}

void __fastcall MonsterUniqueFastOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTATSTXT *ptStats;
	STATLIST *ptStatList;
	int nVelocity;

	nVelocity = 0;
	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	if (ptStats->nVelocity)
	{
		nVelocity = (int)(2048 / (DWORD)ptStats->nVelocity) - 128;
		if (nVelocity < 0)
			nVelocity = 10;
		else if (nVelocity > 60)
			nVelocity = 60;
	}
	StatsUnitFreeStateLists(hUnit);
	ptStatList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 4, 0, 1, hUnit->dwId);
	StatsListSetValueA(ptStatList, 67, nVelocity);
	StatsUnitLinkList(hUnit, ptStatList);
	if (dwArg)
	{
		ptStatList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 4, 0, 1, hUnit->dwId);
		StatsListSetValueA(ptStatList, 68, 100);
		StatsUnitLinkList(hUnit, ptStatList);
	}
	UnitUpdateAnimRate(hUnit);
}

void __fastcall MonsterUniqueCursedOnHit(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	int nLevel;

	if (!dwArg)
		return;
	if (SeedRand(&hUnit->tSeed, 100) < 50)
		return;
	nLevel = (int)StatsUnitGetValue(hUnit, 12) >> 2;
	if (!nLevel)
		nLevel = 1;
	SkillsCurseArea(ptGame, 3, hUnit, nLevel, SkillsCalcParamOneByLevel(SKILL_NECROMANCER_START, nLevel), MonsterUniqueCursedOnTarget);
}

void __fastcall MonsterUniqueCursedOnTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTATE tHit;
	DWORD i;

	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return;
	memset(&tHit, 0, sizeof(tHit));
	tHit.hSource = hUnit;
	tHit.hTarget = hTarget;
	tHit.nSkill = 66;
	tHit.nLevel = nLevel;
	tHit.nDuration = SkillsCalcParamThreeByLevel(SKILL_NECROMANCER_START, nLevel);
	tHit.dwStatId = 36;
	tHit.nStatValue = -(int)SkillsGetTypeParamFive(SKILL_NECROMANCER_START);
	tHit.dwState = 9;
	tHit.pfnRemove = 0;
	SkillsSetState(&tHit);
}

void __fastcall MonsterUniqueFireOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg)
		MonsterUniqueAddDamage(ptGame, hUnit, 48, 49, -1, 1);
}

void __fastcall MonsterUniqueFireOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg && !hUnit->dwMode)
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 4);
}

void __fastcall MonsterUniqueFireOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	DAMAGE tDamage;
	UNIT *hMissile;
	DWORD i;
	int nX, nY, nLife, nMin, nDamage;

	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	hMissile = SkillsCreateMissile(ptGame, MISSILE_MONSTERCORPSEEXPLODE, hUnit, 1, 0, 0, nX, nY, 1);
	if (!hMissile)
		return;
	nLife = (MONSTERDATA7(hUnit)->ptMonStats->MaxHP[0] << 11) >> 1;
	nMin = nLife * 60 / 100;
	nDamage = (int)MonsterUniqueRandom(&hUnit->tSeed, nLife - nMin) + nMin;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = nDamage >> 3;
	tDamage.nFireDamage = nDamage >> 3;
	SUnitDmgSplash(ptGame, hMissile, nX, nY, ptGame->bDifficultyLevel + 4, &tDamage, FALSE, FALSE, NULL, 1409);
}

void __fastcall MonsterUniqueFireOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	if (dwArg && UnitGetType(hMissile) == UNIT_MISSILE)
		MonsterUniqueAddDamage(ptGame, hMissile, 48, 49, -1, 1);
}

void __fastcall MonsterUniqueExplodeOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	DAMAGE tDamage;
	UNIT *hMissile;
	DWORD i;
	int nX, nY;

	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	hMissile = SkillsCreateMissile(ptGame, MISSILE_MONSTERCORPSEEXPLODE, hUnit, 1, 0, 0, nX, nY, 1);
	if (!hMissile)
		return;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = 25600;
	tDamage.nFireDamage = 25600;
	SUnitDmgSplash(ptGame, hMissile, nX, nY, 6, &tDamage, FALSE, FALSE, NULL, 1411);
}

void __fastcall MonsterUniqueNovaOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	UNIT *hOwner;
	void *hSkill;
	int nLevel;

	if (!dwArg)
		return;
	nLevel = 0;
	hOwner = AiGetOwner(hUnit);
	if (hOwner)
	{
		hSkill = (void *)SkillsFindByKey(hOwner, 268, -1);
		if (hSkill)
			nLevel = (int)SkillsCalcNodeLevel(hOwner, hSkill, 1) / 2;
	}
	nLevel++;
	if (nLevel < 1)
		nLevel = 1;
	else if (nLevel > 15)
		nLevel = 15;
	if (UnitCalcLifePercent(hUnit) > 10)
		nLevel = 1;
	SkillsNova(ptGame, hUnit, hUnit, 90, nLevel, MissileTblsGetVel(90));
}

void __fastcall MonsterUniqueChampionOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONDIFFICULTYTXT *ptDifficulty;
	STATLIST *ptStatList;
	int nMin, nMax, nToHit;
	int nNewMin;

	if (!dwArg)
		return;
	nMin = StatsUnitGetValue(hUnit, 21);
	nMax = StatsUnitGetValue(hUnit, 22);
	nToHit = StatsUnitGetValue(hUnit, 19);
	if (nMax <= 0)
		return;
	if (nMax < 1)
		nMax = 1;
	nToHit *= 2;
	nMax *= 2;
	nNewMin = nMin;
	ptDifficulty = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptDifficulty)
	{
		nNewMin = ptDifficulty->UniqueDamageBonus * nMin / 100;
		nMax = ptDifficulty->UniqueDamageBonus * nMax / 100;
		nToHit = ptDifficulty->UniqueDamageBonus * nToHit / 100;
	}
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		ptStatList = (STATLIST *)StatsFindListByMask(hUnit, 1);
		StatsListSetValueB(ptStatList, 21, nNewMin);
		StatsListSetValueB(ptStatList, 22, nMax);
		StatsListSetValueB(ptStatList, 19, nToHit);
	}
	else
	{
		StatsUnitSetValue(hUnit, 21, nNewMin);
		StatsUnitSetValue(hUnit, 22, nMax);
		StatsUnitSetValue(hUnit, 19, nToHit);
	}
}

void __fastcall MonsterUniqueChampionOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	STATLIST *ptStatList;

	if (!dwArg)
		return;
	StatsUnitFreeStateLists(hUnit);
	ptStatList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 4, 0, 1, hUnit->dwId);
	StatsListSetValueA(ptStatList, 67, 20);
	StatsUnitLinkList(hUnit, ptStatList);
	UnitUpdateAnimRate(hUnit);
}

void __fastcall MonsterUniqueChampionOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	if (dwArg && UnitGetType(hMissile) == UNIT_MISSILE)
		MonsterUniqueChampionOnMode(ptGame, hMissile, eMod, dwArg);
}

void __fastcall MonsterUniqueGhostlyOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg && SeedRand(&hUnit->tSeed, 100) < 20)
		MonsterUniqueAddDamage(ptGame, hUnit, 54, 55, 56, 1);
}

void __fastcall MonsterUniqueGhostlyOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	STATLIST *ptStatList;

	if (!dwArg)
		return;
	StatsUnitFreeStateLists(hUnit);
	ptStatList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 4, 0, 1, hUnit->dwId);
	StatsListSetValueA(ptStatList, 67, -50);
	StatsUnitLinkList(hUnit, ptStatList);
	UnitUpdateAnimRate(hUnit);
}

void __fastcall MonsterUniqueFanaticOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	STATLIST *ptStatList;

	if (!dwArg)
		return;
	StatsUnitFreeStateLists(hUnit);
	ptStatList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 4, 0, 1, hUnit->dwId);
	StatsListSetValueA(ptStatList, 67, 150);
	StatsUnitLinkList(hUnit, ptStatList);
	UnitUpdateAnimRate(hUnit);
}

void __fastcall MonsterUniqueBerserkOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONDIFFICULTYTXT *ptDifficulty;
	STATLIST *ptStatList;
	int nMin, nMax, nToHit;

	if (!dwArg)
		return;
	nMin = StatsUnitGetValue(hUnit, 21);
	nMax = StatsUnitGetValue(hUnit, 22);
	nToHit = StatsUnitGetValue(hUnit, 19);
	if (nMax <= 0)
		return;
	if (nMax < 1)
		nMax = 1;
	nMin *= 4;
	nMax *= 4;
	nToHit *= 4;
	ptDifficulty = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
	if (ptDifficulty)
	{
		nMin = ptDifficulty->UniqueDamageBonus * nMin / 100;
		nMax = ptDifficulty->UniqueDamageBonus * nMax / 100;
		nToHit = ptDifficulty->UniqueDamageBonus * nToHit / 100;
	}
	if (UnitGetType(hUnit) == UNIT_MONSTER)
	{
		ptStatList = (STATLIST *)StatsFindListByMask(hUnit, 1);
		StatsListSetValueB(ptStatList, 21, nMin);
		StatsListSetValueB(ptStatList, 22, nMax);
		StatsListSetValueB(ptStatList, 19, nToHit);
	}
	else
	{
		StatsUnitSetValue(hUnit, 21, nMin);
		StatsUnitSetValue(hUnit, 22, nMax);
		StatsUnitSetValue(hUnit, 19, nToHit);
	}
}

void __fastcall MonsterUniqueLightningOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg)
		MonsterUniqueAddDamage(ptGame, hUnit, 50, 51, -1, 1);
}

void __fastcall MonsterUniqueLightningOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	struct MONSTERUNIQUE *ptUnique;
	MISSILECREATE tCreate;
	int anDX[4], anDY[4];
	int nFrames, nLevel, nX, nY, i, j;
	DWORD k;
	int nNow;

	if (!dwArg)
		return;
	ptUnique = MONSTERDATA7(hUnit)->ptUnique;
	nNow = ptGame->nFrame;
	nFrames = nNow - ptUnique->nBurstFrame;
	if (nFrames < 0)
		nFrames = -nFrames;
	if (nFrames < 10)
	{
		ptUnique->wFlags &= ~2;
		return;
	}
	ptUnique->wFlags |= 2;
	ptUnique->nBurstFrame = nNow;
	nLevel = (int)StatsUnitGetValue(hUnit, 12) >> 1;
	if (!nLevel)
		nLevel = 1;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = hUnit;
	tCreate.nX = (int)UnitGetX(hUnit);
	tCreate.nY = (int)UnitGetY(hUnit);
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 195;
	tCreate.pfnModify = SkillsChargedBoltModify;
	anDX[0] = 0;
	anDX[1] = 1;
	anDX[2] = 0;
	anDX[3] = -1;
	anDY[0] = -1;
	anDY[1] = 0;
	anDY[2] = 1;
	anDY[3] = 0;
	for (i = 0; i < 4; i++)
	{
		nX = (int)UnitGetX(hUnit) + anDX[i];
		nY = (int)UnitGetY(hUnit) + anDY[i];
		for (j = 0; j < 2; j++)
		{
			tCreate.dwModifyArg = j;
			tCreate.nDX = nX;
			tCreate.nDY = nY;
			MissilesCreate(ptGame, &tCreate);
		}
	}
}

void __fastcall MonsterUniqueLightningOnGetHit(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg && hUnit->dwMode != 3)
		MonsterUniqueLightningOnEvent(ptGame, hUnit, eMod, dwArg);
}

void __fastcall MonsterUniqueLightningOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	if (dwArg && UnitGetType(hMissile) == UNIT_MISSILE)
		MonsterUniqueAddDamage(ptGame, hMissile, 50, 51, -1, 1);
}

void __fastcall MonsterUniqueColdOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg)
		MonsterUniqueAddDamage(ptGame, hUnit, 54, 55, 56, 1);
}

void __fastcall MonsterUniqueColdOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	DWORD dwVelocity;

	if (!dwArg)
		return;
	dwVelocity = MissileTblsGetVel(MISSILE_FROSTNOVA);
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_COLDUNIQUE, (int)StatsUnitGetValue(hUnit, 12) >> 1, dwVelocity);
}

void __fastcall MonsterUniqueColdOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	if (dwArg && UnitGetType(hMissile) == UNIT_MISSILE)
		MonsterUniqueAddDamage(ptGame, hMissile, 54, 55, -1, 1);
}

void __fastcall MonsterUniquePoisonCloudOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	int nX, nY, nLevel;

	SkillsCreateMissile(ptGame, MISSILE_CORPSEPOISONCLOUD, hUnit, StatsUnitGetValue(hUnit, 12), 0, 0, ((int)UnitGetX(hUnit)), ((int)UnitGetY(hUnit)), 1);
}

void __fastcall MonsterUniqueGroupDeathOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONMODECHANGE tArgs;
	UNIT *hOwner;

	if (hUnit->dwMode)
		return;
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
		return;
	AiForEachMinion(hUnit, (DWORD)ptGame, 0, (PFNAIMINIONFN)MonsterUniqueGroupDeathOnMinion);
	AiSetOwner(ptGame, hOwner, (DWORD)-1, 1, 0, 0);
	if (hOwner == hUnit)
		return;
	MonsterModeInit(hOwner, 0, &tArgs);
	MonsterModeSet(ptGame, &tArgs, 1);
}

void __fastcall MonsterUniqueGroupDeathOnMinion(UNIT *hMinion, GAME *ptGame, DWORD dwArg)
{
	MONMODECHANGE tArgs;

	AiRemoveFromOwner(hMinion);
	AiSetOwner(ptGame, hMinion, (DWORD)-1, 1, 0, 0);
	if (!hMinion->dwMode)
		return;
	MonsterModeInit(hMinion, 0, &tArgs);
	MonsterModeSet(ptGame, &tArgs, 1);
}

void __fastcall MonsterUniqueHirelingOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTATSTXT *ptStats;
	STATLIST *ptStatList;
	int nMin, nMax;

	nMin = StatsUnitGetValue(hUnit, 21);
	nMax = StatsUnitGetValue(hUnit, 22);
	if (nMax <= 0 || UnitGetClass(hUnit) == MONSTERCLASS_ROGUEHIREABLE)
		return;
	ptStats = MONSTERDATA7(hUnit)->ptMonStats;
#line 1769
	D2ASSERT(ptStats->pnAttack1MinDamage[0] == 1);
#line 1770
	D2ASSERT(ptStats->pnAttack1MaxDamage[0] == 1);
	nMin = nMin + (DWORD)StatsUnitGetValue(hUnit, 23) - 1;
	nMax = nMax + (DWORD)StatsUnitGetValue(hUnit, 24) - 1;
	if (nMin < 0)
		nMin = 0;
	if (nMax < 0)
		nMax = 0;
	ptStatList = (STATLIST *)StatsFindListByMask(hUnit, 1);
	StatsListSetValueB(ptStatList, 21, nMin);
	StatsListSetValueB(ptStatList, 22, nMax);
}

void __fastcall MonsterUniqueHirelingOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	MONSTATSTXT *ptMonStats;
	MISSILESTXT *ptMisStats;
	UNIT *hOwner;
	int nMin, nMax;

	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	nMin = StatsUnitGetValue(hMissile, 21);
	nMax = StatsUnitGetValue(hMissile, 22);
	if (nMax <= 0)
		return;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return;
	if (UnitGetClass(hOwner) != MONSTERCLASS_ROGUEHIREABLE)
		return;
	ptMonStats = MONSTERDATA7(hOwner)->ptMonStats;
#line 1805
	D2ASSERT(ptMonStats->pnAttack1MinDamage[0] == 0);
#line 1806
	D2ASSERT(ptMonStats->pnAttack1MaxDamage[0] == 0);
	ptMisStats = (MISSILESTXT *)MissileTblsGetMissile(MissileGetClassId(hMissile));
	nMin = nMin + ((DWORD)StatsUnitGetValue(hOwner, 23) << 8) - 256;
	nMax = ((DWORD)StatsUnitGetValue(hOwner, 24) << 8) + nMax - 256;
	if (nMin < 0)
		nMin = 0;
	if (nMax < 0)
		nMax = 0;
	StatsUnitSetValue(hMissile, 21, nMin);
	StatsUnitSetValue(hMissile, 22, nMax);
}

void __fastcall MonsterUniqueBugLightningOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (hUnit->dwMode == 3 || !hUnit->dwMode)
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 2);
}

void __fastcall MonsterUniqueBugLightningOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MISSILECREATE tCreate;
	int anDX[4], anDY[4];
	int nX, nY, i, j;
	DWORD k;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = hUnit;
	tCreate.nX = (int)UnitGetX(hUnit);
	tCreate.nY = (int)UnitGetY(hUnit);
	tCreate.nLevel = StatsUnitGetValue(hUnit, 12);
	tCreate.eMissile = 225;
	tCreate.pfnModify = SkillsChargedBoltModify;
	anDX[0] = 0;
	anDX[1] = 1;
	anDX[2] = 0;
	anDX[3] = -1;
	anDY[0] = -1;
	anDY[1] = 0;
	anDY[2] = 1;
	anDY[3] = 0;
	for (i = 0; i < 4; i++)
	{
		nX = (int)UnitGetX(hUnit) + anDX[i];
		nY = (int)UnitGetY(hUnit) + anDY[i];
		for (j = 0; j < 2; j++)
		{
			tCreate.dwModifyArg = j;
			tCreate.nDX = nX;
			tCreate.nDY = nY;
			MissilesCreate(ptGame, &tCreate);
		}
	}
}

void __fastcall MonsterUniqueManaBurnOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg)
		MonsterUniqueAddDamage(ptGame, hUnit, 62, 63, -1, 4);
}

void __fastcall MonsterUniqueManaBurnOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	if (dwArg && UnitGetType(hMissile) == UNIT_MISSILE)
		MonsterUniqueAddDamage(ptGame, hMissile, 62, 63, -1, 4);
}

void __fastcall MonsterUniqueSpectralOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	const int *pnStats;
	DWORD nRow;

	if (!dwArg)
		return;
	nRow = SeedRand(&hUnit->tSeed, 5);
	MonsterUniqueAddDamage(ptGame, hUnit, sganUniqueDamageStats[nRow][0], sganUniqueDamageStats[nRow][1], sganUniqueDamageStats[nRow][2], 1);
}

void __fastcall MonsterUniqueSpectralOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	DWORD nRow;

	if (!dwArg || UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	nRow = SeedRand(&hMissile->tSeed, 5);
	MonsterUniqueAddDamage(ptGame, hMissile, sganUniqueDamageStats[nRow][0], sganUniqueDamageStats[nRow][1], sganUniqueDamageStats[nRow][2], 1);
}

void __fastcall MonsterUniqueThiefOnHit(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	COLPOINT tCoord, tSpawn;
	GAMEROOM *hRoom;
	UNIT *hTarget, *hItem, *hCopy;
	int nSlot, i;
	INVENTORY *pInv;

	if (!dwArg)
		return;
	if (SeedRand(&hUnit->tSeed, 100) < 30)
		return;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || UnitGetType(hTarget) != UNIT_PLAYER)
		return;
	pInv = hTarget->ptInventory;
	for (i = 0; i < 16; i++)
	{
		hItem = (UNIT *)INVENTORYGetBeltSlot(pInv, i);
		if (hItem)
			break;
	}
	if (!hItem)
		return;
	if (hItem->eType != 4 || hItem->dwMode != 2)
		return;
	if (INVENTORYGetCursorItem(pInv))
		return;
	hCopy = ITEMSDuplicate(ptGame, hItem, hTarget, TRUE);
	UnitGetPosition(hTarget, (GAMECOORD *)&tCoord);
	hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hTarget), &tCoord, &tSpawn, 1);
	if (!hRoom)
	{
#line 1983
		D2ASSERT(0);
	}
	UnitInitPosition(hCopy, hRoom, tSpawn.nX, tSpawn.nY);
	UnitSetCollision(hCopy, hRoom, tSpawn.nX, tSpawn.nY);
	AddUnitToRoom(hCopy, (DUNGEONROOM *)hRoom);
	hCopy->dwFlags0 |= 2;
	UnitSetMode(hCopy, 3);
	ITEMSDataSetFlags(hCopy, 8192, 1);
	hCopy->dwFlags0 |= 33554432;
	QuestsItemDropped(ptGame, hTarget, hCopy);
	nSlot = (int)UnitGetX(hItem);
	ITEMSModeUseUpBeltItem(ptGame, hTarget, hItem);
	ITEMSModeBeltShiftDown(ptGame, hTarget, nSlot);
}

void __fastcall FriendlyAffectNear(GAME *ptGame, UNIT *hUnit);
void __fastcall QuestsMonsterSpawned(GAME *ptGame, UNIT *hUnit);

void __fastcall MonsterUniqueQuestOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	switch (hUnit->dwClassId)
	{
	case 156:
		if (!hUnit->dwMode)
			QuestsFXOnAndarielDeath(ptGame, hUnit);
		break;
	case 267:
		if (!hUnit->dwMode)
			QuestsFXOnBloodravenDeath(ptGame, hUnit);
		break;
	case 229:
		if (!hUnit->dwMode)
			QuestsFXOnRadamentDeath(ptGame, hUnit);
		break;
	case 242:
		if (!hUnit->dwMode)
			QuestsFXOnMephistoDeath(ptGame, hUnit);
		break;
	case 256:
		if (!hUnit->dwMode)
			QuestsFXOnIzualDeath(ptGame, hUnit);
		break;
	case 479:
		if (!hUnit->dwMode)
			FriendlyAffectNear(ptGame, hUnit);
		break;
	case 540:
	case 541:
	case 542:
		if (!hUnit->dwMode)
			QuestsFXOnAncientDeath(ptGame, hUnit);
		break;
	}
}

void __fastcall MonsterUniqueQueenOnMode(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MISSILECREATE tCreate;
	int anDX[4], anDY[4];
	int nX, nY, i, j;
	DWORD k;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 33;
	tCreate.hSource = hUnit;
	tCreate.nX = (int)UnitGetX(hUnit);
	tCreate.nY = (int)UnitGetY(hUnit);
	tCreate.nLevel = StatsUnitGetValue(hUnit, 12);
	tCreate.eMissile = 321;
	tCreate.pfnModify = SkillsChargedBoltModify;
	anDX[0] = 0;
	anDX[1] = 1;
	anDX[2] = 0;
	anDX[3] = -1;
	anDY[0] = -1;
	anDY[1] = 0;
	anDY[2] = 1;
	anDY[3] = 0;
	for (i = 0; i < 4; i++)
	{
		nX = (int)UnitGetX(hUnit) + anDX[i];
		nY = (int)UnitGetY(hUnit) + anDY[i];
		for (j = 0; j < 2; j++)
		{
			tCreate.dwModifyArg = j;
			tCreate.nDX = nX;
			tCreate.nDY = nY;
			MissilesCreate(ptGame, &tCreate);
		}
	}
}

void __fastcall MonsterUniqueQueenOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	if (UnitGetType(hMissile) == UNIT_MISSILE)
		MonsterUniqueAddDamage(ptGame, hMissile, 57, 58, 59, 1);
}

void __fastcall MonsterUniqueShotsOnMissile(GAME *ptGame, UNIT *hMissile, int eMod, DWORD dwArg)
{
	struct MONSTERUNIQUE *ptUnique;
	MISSILESTXT *ptMisStats;
	D2SEED tSeed;
	UNIT *hOwner, *hTarget;
	PATH *ptPath;
	int nMissile, nTargetX, nTargetY, nDX, nDY;

	if (!dwArg)
		return;
	if (UnitGetType(hMissile) != UNIT_MISSILE)
		return;
	nMissile = hMissile->dwClassId;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return;
	ptMisStats = (MISSILESTXT *)MissileTblsGetMissile(nMissile);
	if (!ptMisStats || nMissile == 327 || ptMisStats->Explosion)
		return;
	ptUnique = MONSTERDATA7(hOwner)->ptUnique;
	if (ptUnique->wFlags & 1)
		return;
	ptPath = hMissile->ptPath;
	hTarget = SUnitGetTarget(ptGame, hOwner);
	if (!hTarget)
	{
		nTargetX = (int)PathGetTargetX(ptPath);
		nTargetY = (int)PathGetTargetY(ptPath);
	}
	else
	{
		nTargetX = (int)UnitGetX(hTarget);
		nTargetY = (int)UnitGetY(hTarget);
	}
	SeedInit(&tSeed);
	SeedSet(&tSeed, 1397049683);
	tSeed.dwHigh = hOwner->dwId;
	nDX = (int)UnitGetX(hOwner) - nTargetX;
	nDY = (int)UnitGetY(hOwner) - nTargetY;
	if (nDX < 0)
		nDX = -1;
	else if (nDX > 0)
		nDX = 1;
	if (nDY < 0)
		nDY = -1;
	else if (nDY > 0)
		nDY = 1;
	if (nMissile >= 63 && nMissile <= 66)
	{
		nDY = 0;
		nDX = 0;
	}
	ptUnique->wFlags |= 1;
	SkillsCreateMissile(ptGame, nMissile, hOwner, MissileGetLevel(hMissile), 0, 0, nTargetX - nDY, nTargetY + nDX, 0);
	SkillsCreateMissile(ptGame, nMissile, hOwner, MissileGetLevel(hMissile), 0, 0, nTargetX + nDY, nTargetY - nDX, 0);
	ptUnique->wFlags &= ~1;
}

void __fastcall MonsterUniqueLightningOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (dwArg && hUnit->dwMode == 3)
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 2);
}

void __fastcall MonsterUniqueRotWalkerOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueRotWalkerOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueShatterOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueFireExplodeOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueSuicideOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueSuicideOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueWormsOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);
void __fastcall MonsterUniqueAlwaysRunOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg);

static PFNUNIQUEMODINIT sgpfnUniqueModInit[NUM_UNIQUE_MODS] =
{
	NULL, MonsterUniqueModInitId, MonsterUniqueModInitLife, NULL, MonsterUniqueModInitLevel, NULL, NULL, NULL,
	MonsterUniqueModInitResist, MonsterUniqueModInitResist, NULL, NULL, (PFNUNIQUEMODINIT)AiThinkNone, NULL,
		NULL, NULL,
	MonsterUniqueModInitChampion, MonsterUniqueModInitResist, MonsterUniqueModInitResist, NULL, NULL, NULL,
		NULL,
	MonsterUniqueModInitResist, NULL, MonsterUniqueModInitResist, MonsterUniqueModInitSkill,
	MonsterUniqueModInitResist, MonsterUniqueModInitResist, NULL, MonsterUniqueModInitAura, NULL,
	NULL, NULL, NULL, NULL, MonsterUniqueModInitGhostly, MonsterUniqueModInitFanatic, MonsterUniqueModInitPossessed,
	MonsterUniqueModInitBerserk, NULL, MonsterUniqueModInitAlwaysRun, NULL,
};

static PFNUNIQUEMODTYPESETUP spfnUniqueModTypeSetup[NUM_UNIQUE_MODTYPES] =
{
	NULL, MonsterUniqueTypeSetupStrong, MonsterUniqueTypeSetupFast, MonsterUniqueTypeSetupCursed,
		MonsterUniqueTypeSetupResistant,
	MonsterUniqueTypeSetupFire, MonsterUniqueTypeSetupLightning, MonsterUniqueTypeSetupCold,
		MonsterUniqueTypeSetupManaBurn,
	MonsterUniqueTypeSetupSpectral, MonsterUniqueTypeSetupTeleport, MonsterUniqueTypeSetupStoneSkin,
		MonsterUniqueTypeSetupShots,
	MonsterUniqueTypeSetupAura,
};
static PFNUNIQUEMODMODE spfnUniqueModMode[NUM_UNIQUE_MODS][NUM_MODE_CALLS] =
{
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ MonsterUniqueStrongOnMode, NULL, NULL, NULL, NULL, MonsterUniqueStrongOnMissile },
	{ NULL, MonsterUniqueFastOnStart, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, MonsterUniqueCursedOnHit, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ MonsterUniqueFireOnMode, MonsterUniqueFireOnStart, MonsterUniqueFireOnEvent, NULL, NULL,
		MonsterUniqueFireOnMissile },
	{ NULL, MonsterUniqueModQueueEvent, MonsterUniquePoisonCloudOnEvent, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ MonsterUniqueModInitStats, NULL, NULL, NULL, NULL, NULL },
	{ NULL, MonsterUniqueGroupDeathOnStart, NULL, NULL, NULL, NULL },
	{ MonsterUniqueChampionOnMode, MonsterUniqueChampionOnStart, NULL, NULL, NULL,
		MonsterUniqueChampionOnMissile },
	{ MonsterUniqueLightningOnMode, MonsterUniqueLightningOnStart, MonsterUniqueLightningOnEvent, NULL,
		MonsterUniqueLightningOnGetHit,
		MonsterUniqueLightningOnMissile },
	{ MonsterUniqueColdOnMode, MonsterUniqueModQueueEvent, MonsterUniqueColdOnEvent, NULL, NULL,
		MonsterUniqueColdOnMissile },
	{ MonsterUniqueHirelingOnMode, NULL, NULL, NULL, NULL, MonsterUniqueHirelingOnMissile },
	{ NULL, MonsterUniqueBugLightningOnStart, MonsterUniqueBugLightningOnEvent, NULL, NULL, NULL },
	{ NULL, NULL, MonsterUniqueKillOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueQuestOnStart, NULL, NULL, NULL, NULL },
	{ MonsterUniqueQueenOnMode, NULL, NULL, NULL, NULL, MonsterUniqueQueenOnMissile },
	{ NULL, NULL, NULL, MonsterUniqueThiefOnHit, NULL, NULL },
	{ MonsterUniqueManaBurnOnMode, NULL, NULL, NULL, NULL, MonsterUniqueManaBurnOnMissile },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ MonsterUniqueSpectralOnMode, NULL, NULL, NULL, NULL, MonsterUniqueSpectralOnMissile },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, MonsterUniqueShotsOnMissile },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, MonsterUniqueModQueueEvent, MonsterUniqueExplodeOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueModQueueEvent, MonsterUniqueFireExplodeOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueSuicideOnStart, MonsterUniqueSuicideOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueRotWalkerOnStart, MonsterUniqueRotWalkerOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueShatterOnStart, NULL, NULL, NULL, NULL },
	{ MonsterUniqueGhostlyOnMode, MonsterUniqueGhostlyOnStart, NULL, NULL, NULL, MonsterUniqueGhostlyOnMode },
	{ NULL, MonsterUniqueFanaticOnStart, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, NULL },
	{ MonsterUniqueBerserkOnMode, NULL, NULL, NULL, NULL, MonsterUniqueBerserkOnMode },
	{ NULL, MonsterUniqueWormsOnStart, NULL, NULL, NULL, NULL },
	{ NULL, NULL, MonsterUniqueAlwaysRunOnEvent, NULL, NULL, NULL },
	{ NULL, MonsterUniqueModQueueEvent, MonsterUniqueNovaOnEvent, NULL, NULL, NULL },
};
static int sganUniqueSuperKind0[2] = { 67, 67 };
static int sganUniqueSuperKind1[2] = { 67, 67 };
static int sganUniqueModUsedIndex[NUM_UNIQUE_MODS] =
{
	0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 0, 0, 0, 0, 0, 0, 0, 6, 7, 0, 0, 0, 0, 0, 0, 8, 10, 9, 11, 12, 13, 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void __fastcall MonsterUniqueModQueueEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if ((dwArg || eMod != 18) && !hUnit->dwMode)
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 4);
}

void __fastcall MonsterUniqueRotWalkerOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTATSTXT *ptStats;

	if (hUnit->dwMode || StatsUnitGetAlignment(hUnit) != 2)
		return;
#line 2209
	D2ASSERT(MonsterGetClassBase (hUnit) == MONSTERCLASS_ROTWALKER);
	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	EventRemoveByType(ptGame, hUnit, 7);
	if (SeedRand(&hUnit->tSeed, 100) < ptStats->AIParam[2])
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + ptStats->AIParam[0] * 10 + 1);
}

void __fastcall MonsterUniqueRotWalkerOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONSTATSTXT *ptStats;

#line 2218
	D2ASSERT(MonsterGetClassBase (hUnit) == MONSTERCLASS_ROTWALKER);
	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	EventRemoveByType(ptGame, hUnit, 2);
	if (!SUnitIsDead(hUnit) || StatsUnitTestStateGroupC(hUnit) || (MONSTERDATA7(hUnit)->ptUnique && MONSTERDATA7(hUnit)->ptUnique->dwRegionCounted) || !StatsUnitGetAlignment(hUnit))
		return;
	if (CollisnTestPattern((GAMEROOM *)UnitGetPathRoom(hUnit), UnitGetX(hUnit), UnitGetY(hUnit), 1, 15361))
	{
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + ptStats->AIParam[0] * 10 + 1);
		return;
	}
	if ((int)AiGetParam(hUnit, 1) >= 2 || !SkillsUnitTestGuardF(hUnit, 0) || StatsUnitGetAlignment(hUnit) != 2)
		return;
	AiUseSkillInMode(ptGame, hUnit, 8, 293, NULL, 0, 0);
	hUnit->dwFlags0 &= ~67239936;
	AiSetParam(hUnit, 1, AiGetParam(hUnit, 1) + 1);
	EventRemoveByType(ptGame, hUnit, 2);
	EventAdd(ptGame, hUnit, 2, ptGame->nFrame + ptStats->AIParam[0] * 10 + 1);
}

void __fastcall MonsterUniqueShatterOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (!hUnit->dwMode)
		StatsUnitSetActiveStateBit(hUnit, 107, 1);
}

void __fastcall MonsterUniqueKillOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONMODECHANGE tArgs;
	UNIT *hOwner;

	if (SUnitIsDead(hUnit))
		return;
	if (StatsGetState(hUnit, 54))
	{
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 3);
		return;
	}
	hOwner = AiGetOwner(hUnit);
	if (hOwner && UnitGetType(hOwner) == UNIT_PLAYER)
	{
		PlayerPetsRemove(ptGame, hOwner, hUnit->dwId, 1);
		return;
	}
	MonsterModeInit(hUnit, 0, &tArgs);
	MonsterModeSet(ptGame, &tArgs, 1);
}

void __fastcall MonsterUniqueModInitStats(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	ITEMLEVELDATA *ptLevelData;
	void *ptStatList;
	int eLevelId, nLevel, nValue;

	nLevel = 2;
	eLevelId = DungeonRoomGetLevelId(UnitGetPathRoom(hUnit));
	if (eLevelId)
	{
		ptLevelData = (ITEMLEVELDATA *)LvlTblsGetLevelData(eLevelId);
		if (!ptLevelData->abLevel[ptGame->bDifficultyLevel])
			nLevel = 1;
		else
			nLevel = ptLevelData->abLevel[ptGame->bDifficultyLevel];
	}
	nValue = nLevel + 50;
	if (nValue >= 90)
		nValue = 90;
	StatsUnitSetValue(hUnit, 12, nLevel);
	StatsUnitSetValue(hUnit, 19, nValue);
#line 2326
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	ptStatList = (void *)StatsFindListByMask(hUnit, 1);
	switch (hUnit->dwClassId)
	{
	case 326:
		StatsListSetValueB(ptStatList, 21, 0);
		StatsListSetValueB(ptStatList, 22, 0);
		StatsListSetValueB(ptStatList, 48, nLevel >> 1);
		StatsListSetValueB(ptStatList, 49, (nLevel * 3) >> 1);
		return;
	case 327:
	case 328:
		if (nLevel < (nLevel >> 1) + 1)
			nValue = nLevel;
		else
			nValue = (nLevel >> 1) + 1;
		StatsListSetValueB(ptStatList, 21, nValue);
		StatsListSetValueB(ptStatList, 22, nLevel);
		return;
	case 329:
		StatsListSetValueB(ptStatList, 21, 0);
		StatsListSetValueB(ptStatList, 22, 0);
		StatsListSetValueB(ptStatList, 57, nLevel);
		nLevel += nLevel;
		StatsListSetValueB(ptStatList, 58, nLevel);
		StatsListSetValueB(ptStatList, 59, nLevel);
		return;
	case 330:
	case 369:
		StatsListSetValueB(ptStatList, 21, 0);
		StatsListSetValueB(ptStatList, 22, 0);
		StatsListSetValueB(ptStatList, 50, nLevel >> 1);
		StatsListSetValueB(ptStatList, 51, (nLevel * 3) >> 1);
		return;
	}
}

void __fastcall MonsterUniqueFireExplodeOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	struct MONSTATSD2GAME7 *ptStats;
	DAMAGE tDamage;
	DWORD i;
	int nDamage, nRadius, nX, nY;
	DWORD dwClassId;

	dwClassId = hUnit->dwClassId;
	ptStats = (struct MONSTATSD2GAME7 *)MonsterTblsGetStats(dwClassId);
	nDamage = (MonsterUniqueRandom(&hUnit->tSeed, ptStats->nElMaxD - ptStats->nElMinD) + ptStats->nElMinD) << 8;
	nRadius = StatsUnitGetValue(hUnit, 12) * ptStats->abAIParam[2];
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nFireDamage = nDamage;
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	SUnitDmgSplash(ptGame, hUnit, nX, nY, nRadius, &tDamage, FALSE, FALSE, NULL, 0);
}

void __fastcall MonsterUniqueSuicideOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	MONMODECHANGE tArgs;

	if (hUnit->dwMode == 3)
	{
		MonsterModeInit(hUnit, 0, &tArgs);
		MonsterModeSet(ptGame, &tArgs, 1);
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 4);
		return;
	}
	if (!hUnit->dwMode || hUnit->dwMode == 12)
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 4);
}

void __fastcall MonsterUniqueSuicideOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	struct MONSTATSD2GAME7 *ptStats;
	DAMAGE tDamage;
	UNIT *hMissile;
	DWORD i;
	int nKind, nMin, nDamage, nX, nY;

	ptStats = (struct MONSTATSD2GAME7 *)MonsterTblsGetStats(hUnit->dwClassId);
	nKind = ptStats->abAIParam[0];
	nMin = ptStats->anA1MinD[ptGame->bDifficultyLevel];
	nDamage = (MonsterUniqueRandom(&hUnit->tSeed, ptStats->anA1MaxD[ptGame->bDifficultyLevel] - nMin) + nMin) << 8;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags |= 8;
	tDamage.nPhysicalDamage = nDamage;
	if (nKind == 1)
	{
		tDamage.nFireDamage = nDamage;
		hMissile = SkillsCreateMissile(ptGame, 427, hUnit, 1, 0, 0, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 1);
	}
	else if (nKind >= 2)
	{
		tDamage.nColdDamage = nDamage;
		tDamage.nColdLength = nKind;
		hMissile = SkillsCreateMissile(ptGame, 428, hUnit, 1, 0, 0, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 1);
	}
	else
		hMissile = SkillsCreateMissile(ptGame, 426, hUnit, 1, 0, 0, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), 1);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	if (hMissile)
		SUnitDmgSplash(ptGame, hMissile, nX, nY, ptStats->abAIParam[3], &tDamage, FALSE, FALSE, NULL, 1409);
}

void __fastcall MonsterUniqueWormsOnStart(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (!hUnit->dwMode)
	{
		MonsterSpawnFromPopulation(ptGame, hUnit, 551, 1, 1, 0);
		StatsUnitSetActiveStateBit(hUnit, 104, 1);
	}
}

void __fastcall MonsterUniqueAlwaysRunOnEvent(GAME *ptGame, UNIT *hUnit, int eMod, DWORD dwArg)
{
	if (!SUnitIsDead(hUnit))
	{
		MonsterRestartAi(ptGame, hUnit);
		EventAdd(ptGame, hUnit, 7, ptGame->nFrame + 75);
	}
}

void __fastcall MonsterUniqueOnMode(GAME *ptGame, UNIT *hUnit)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 0);
}

void __fastcall MonsterUniqueCallMode(GAME *ptGame, UNIT *hUnit, UNIT *hMissile, int eCall)
{
	struct MONSTERUNIQUE *ptUnique;
	int *peMod;
	int eMod;
	int i;

	ptUnique = MONSTERDATA7(hUnit)->ptUnique;
	if (!ptUnique->aeMods[0])
		return;
	if (eCall != MODE_MISSILEFIRE)
	{
		for (i = 0, peMod = ptUnique->aeMods; i < UNIQUE_MAX_MODS; i++, peMod++)
		{
			eMod = *peMod;
			if (spfnUniqueModMode[eMod][eCall])
			{
#line 2556
				D2ASSERTMSG(!IsBadCodePtr((FARPROC)spfnUniqueModMode[eMod][eCall]), "spfnUniqueModMode[eMod][eCall]");
				spfnUniqueModMode[eMod][eCall](ptGame, hUnit, eMod, ptUnique->dwRegionCounted);
			}
		}
		return;
	}
	for (i = 0, peMod = ptUnique->aeMods; i < UNIQUE_MAX_MODS; i++, peMod++)
	{
		eMod = *peMod;
		if (spfnUniqueModMode[eMod][MODE_MISSILEFIRE])
		{
#line 2569
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)spfnUniqueModMode[eMod][MODE_MISSILEFIRE]), "spfnUniqueModMode[eMod][MODE_MISSILEFIRE]");
			spfnUniqueModMode[eMod][MODE_MISSILEFIRE](ptGame, hMissile, eMod, ptUnique->dwRegionCounted);
		}
	}
}

void __fastcall MonsterUniqueOnStart(GAME *ptGame, UNIT *hUnit)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 1);
}

void __fastcall MonsterUniqueOnEvent(GAME *ptGame, UNIT *hUnit)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 2);
}

void __fastcall MonsterUniqueOnHit(GAME *ptGame, UNIT *hUnit)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 3);
}

void __fastcall MonsterUniqueOnGetHit(GAME *ptGame, UNIT *hUnit)
{
	MonsterUniqueCallMode(ptGame, hUnit, NULL, 4);
}

void __fastcall MonsterUniqueMissileMods(GAME *ptGame, UNIT *hSource, UNIT *hMissile)
{
	if (hSource && hMissile && UnitGetType(hSource) == UNIT_MONSTER)
		MonsterUniqueCallMode(ptGame, hSource, hMissile, MODE_MISSILEFIRE);
}

UNIT *__fastcall MonsterUniqueSpawnBoss(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nClass, BOOL fChampion)
{
	UNIT *hMonster;

	hMonster = MonsterUniqueSpawn(ptGame, hRoom, ptArea, 0, 0, -1, nClass, 1);
	if (!hMonster)
		return NULL;
	MonsterUniqueAddRandomMods(hMonster, fChampion);
	MonsterUniqueSpawnMinions(ptGame, hRoom, ptArea, hMonster, TRUE, 3, 6);
	return hMonster;
}

UNIT *__fastcall MonsterUniqueSpawn(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nX, int nY, int nGroup, int nClass, BOOL bAwayFromWarps)
{
	struct MONSTERUNIQUE *ptUnique;
	struct MONREGIOND2GAME7 *ptRegion;
	COLPOINT tPoint;
	GAMEROOM *hFreeRoom;
	UNIT *hMonster;

	if (!nX && !nY && !MonsterFindSpawnPoint(ptGame, hRoom, ptArea, nClass, &nX, &nY, bAwayFromWarps))
		return NULL;
	if (ptArea)
		hMonster = MonsterSpawnInArea(ptGame, hRoom, ptArea, nX, nY, nClass, 1, -1, 64);
	else if (nGroup == -1)
	{
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, nGroup, 64);
		if (!hMonster)
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, 5, 64);
	}
	else
	{
		hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, -1, 98);
		if (!hMonster)
		{
			hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, 5, 98);
			if (!hMonster)
			{
				if (MonsterFindSpawnPoint(ptGame, hRoom, NULL, nClass, &nX, &nY, 0))
					hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, -1, 98);
				if (!hMonster)
				{
					tPoint.nX = nX;
					tPoint.nY = nY;
					CollisnFindFreeArea(hRoom, &tPoint, 1, 15361, &hFreeRoom);
					if (hFreeRoom)
						hMonster = MonsterSpawnWithArg(ptGame, hFreeRoom, tPoint.nX, tPoint.nY, nClass, 1, nGroup, -1, 98);
				}
			}
		}
	}
	if (!hMonster)
		return NULL;
	ptUnique = MONSTERDATA7(hMonster)->ptUnique;
	ptRegion = (struct MONREGIOND2GAME7 *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, MonsterRegionRefGetLevel(MONSTERDATA7(hMonster)->pRegionRef));
	if (ptRegion && !ptUnique->dwRegionCounted)
		ptRegion->nUniques++;
	ptUnique->dwRegionCounted = 1;
	ptUnique->dwUnique = 1;
	QuestsOfferFigurineMonster(ptGame, hMonster);
	AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 0);
	return hMonster;
}

void __fastcall MonsterUniqueSpawnMinions(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, UNIT *hBoss, BOOL fMinions, int nMin, int nMax)
{
	struct MONSTERUNIQUE *ptUnique, *ptMinionUnique;
	int aeBaseMods[4];
	int *peBossMods, *peMods, *peDst, *peScan;
	UNIT *hMinion;
	int nCount, nClass, nLeft, eMod, i, j;

	if (fMinions)
	{
		nCount = MonsterUniqueRandom(&hBoss->tSeed, nMax - nMin + 1) + nMin;
		ptUnique = MONSTERDATA7(hBoss)->ptUnique;
		peBossMods = ptUnique->aeMods;
		for (i = UNIQUE_MAX_MODS, peMods = ptUnique->aeMods; i; i--, peMods++)
			if (*peMods == 16 || *peMods > 35 && *peMods <= 39)
				nCount = 0;
		nClass = hBoss->dwClassId;
		switch (nClass)
		{
		case 229:
			nClass = 3;
			break;
		case 365:
			nClass = 6;
			break;
		}
		if (nClass >= 575)
			nCount = 0;
		for (nLeft = 0; nLeft < nCount; nLeft++)
		{
			if (ptArea)
				hMinion = MonsterSpawnMinion(ptGame, ptArea, hBoss, nClass, 1, 3, 64);
			else
				hMinion = MonsterSpawnNear(ptGame, hBoss, nClass, 1, 3, 64);
			if (!hMinion)
				continue;
			ptMinionUnique = MONSTERDATA7(hMinion)->ptUnique;
			peMods = peBossMods;
			peDst = ptMinionUnique->aeMods;
			for (i = 0, peScan = peDst; i < UNIQUE_MAX_MODS; peScan++, i++)
				if (!*peScan)
					break;
			j = i;
			peDst += i;
			for (; j < UNIQUE_MAX_MODS; peMods++, j++)
			{
				if (!*peMods)
					break;
				if (sgadwUniqueModInherit[*peMods])
					*peDst++ = *peMods;
			}
			AiSetOwner(ptGame, hMinion, hBoss->dwId, 1, 0, 0);
			AiAddMinion(ptGame, hBoss, hMinion);
			AiSetUnitRef(hMinion, hBoss);
			ptMinionUnique->dwMinion = 1;
		}
	}
	ptUnique = MONSTERDATA7(hBoss)->ptUnique;
	aeBaseMods[0] = 1;
	aeBaseMods[1] = 2;
	aeBaseMods[2] = 3;
	aeBaseMods[3] = 4;
	for (i = 0; i < 4; i++)
	{
		eMod = aeBaseMods[i];
		if (sgpfnUniqueModInit[eMod])
		{
			sgpfnUniqueModInit[eMod](hBoss, eMod, TRUE);
#line 861
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnUniqueModInit[eMod]), "sgpfnUniqueModInit[eMod]");
		}
		AiForEachMinion(hBoss, (DWORD)eMod, 0, (PFNAIMINIONFN)MonsterUniqueModInitCallback);
	}
	for (i = 0, peMods = ptUnique->aeMods; i < UNIQUE_MAX_MODS; i++, peMods++)
	{
		eMod = *peMods;
		if (sgpfnUniqueModInit[eMod])
		{
			sgpfnUniqueModInit[eMod](hBoss, eMod, TRUE);
#line 872
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnUniqueModInit[eMod]), "sgpfnUniqueModInit[eMod]");
		}
		AiForEachMinion(hBoss, (DWORD)eMod, 0, (PFNAIMINIONFN)MonsterUniqueModInitCallback);
	}
}

void __fastcall MonsterUniqueModInitCallback(UNIT *hUnit, int eMod, BOOL fCount)
{
	if (sgpfnUniqueModInit[eMod])
	{
#line 836
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnUniqueModInit[eMod]), "sgpfnUniqueModInit[eMod]");
		sgpfnUniqueModInit[eMod](hUnit, eMod, fCount);
	}
}

void __fastcall MonsterUniqueAddRandomMods(UNIT *hMonster, BOOL fChampion)
{
	struct MONSTERUNIQUE *ptUnique;
	GAME *ptGame;
	BYTE abUsed[NUM_UNIQUE_MODTYPES];
	int *peSlot;
	D2SEED *ptSeed;
	int i, nAdd, nMod, nStart;
	BOOL fMakeChampion;

	nAdd = 0;
	ptSeed = &hMonster->tSeed;
	ptUnique = MONSTERDATA7(hMonster)->ptUnique;
	for (i = 0, peSlot = ptUnique->aeMods; i < UNIQUE_MAX_MODS; peSlot++, i++)
		if (!*peSlot)
			break;
	if (i >= UNIQUE_MAX_MODS)
		return;
	peSlot = &ptUnique->aeMods[i];
	fMakeChampion = fChampion && SeedRand(ptSeed, 100) < 20;
	if (!fMakeChampion)
	{
		memset(abUsed, 0, sizeof(abUsed));
		nAdd = SeedRand(ptSeed, 1) + 1;
		if (i + nAdd >= UNIQUE_MAX_MODS)
			nAdd = UNIQUE_MAX_MODS - i;
		ptGame = SUnitGetGame(hMonster);
#line 1122
		D2ASSERT(ptGame);
#line 1123
		D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
		nAdd += ptGame->bDifficultyLevel;
		if (!nAdd)
			return;
		do
		{
			nMod = SeedRand(ptSeed, 13) + 1;
			nStart = nMod;
			while (abUsed[nMod])
			{
				nMod++;
				if (nMod >= NUM_UNIQUE_MODTYPES)
					nMod = 1;
				if (nMod == nStart)
					return;
			}
			abUsed[nMod] = 1;
			if (!nMod)
				return;
#line 1134
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)spfnUniqueModTypeSetup[nMod]), "spfnUniqueModTypeSetup[nMod]");
			if (spfnUniqueModTypeSetup[nMod](hMonster, peSlot))
			{
				nAdd--;
				peSlot++;
			}
		} while (nAdd);
	}
	else
	{
		ptUnique->dwChampion = 1;
		if (!SUnitGetGame(hMonster)->fExpansion)
			nMod = 16;
		else
			nMod = sganChampionMods[SeedRand(ptSeed, sgnChampionMods)];
		*peSlot = nMod;
		ptUnique->adwField18New[2] = nMod;
	}
}

extern void MonsterUniqueGiveMod(GAME *ptGame, UNIT *hMonster, int eMod, BOOL fCount);

UNIT *__fastcall MonsterUniqueSpawnSuper(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nKind, int nSuper)
{
	struct MONSTERUNIQUE *ptUnique;
	struct SUPERUNIQUED2GAME7 *ptStats;
	const int *pnTable;
	D2SEED *ptSeed;
	UNIT *hMonster;
	BYTE abUsed[NUM_UNIQUE_MODTYPES];
	int *peSlot;
	int nIndex, nStart, nMod, nMinGrp, nMaxGrp, i, nUniqueId, nMonX, nMonY;
	int nK, nTries, nClass;
	BOOL fMod30;
	AIGENERAL *ptAi;

	if (hRoom)
		ptSeed = &ROOM7(hRoom)->tSeed;
	else
		ptSeed = NULL;
	ptStats = (struct SUPERUNIQUED2GAME7 *)MonsterTblsGetSuperUnique(nSuper);
#line 2707
	D2ASSERT(ptStats);
	switch (nKind)
	{
	case 0:
		nIndex = SeedRand(ptSeed, 2);
		nSuper = sganUniqueSuperKind0[nIndex];
		pnTable = sganUniqueSuperKind0;
		goto lFind;
	case 1:
		nIndex = SeedRand(ptSeed, 2);
		nSuper = sganUniqueSuperKind1[nIndex];
		pnTable = sganUniqueSuperKind1;
	lFind:
		nStart = nIndex;
		while (ptGame->abSuperUniques[nSuper >> 3] & gdwBitMasks[nSuper & 7])
		{
			nIndex++;
			if (nIndex >= 2)
				nIndex = 0;
			if (nIndex == nStart)
				return NULL;
			nSuper = pnTable[nIndex];
		}
		break;
	case 3:
		if (nSuper >= 66)
			return NULL;
		if (!ptStats->dwStacks && ptGame->abSuperUniques[nSuper >> 3] & gdwBitMasks[nSuper & 7])
			return NULL;
		break;
	default:
		return NULL;
	}
	if (ptStats->dwAutoPos)
	{
		nMonX = 0;
		nMonY = 0;
	}
	else
	{
		nMonY = nY;
		nMonX = nX;
	}
	hMonster = MonsterUniqueSpawn(ptGame, hRoom, NULL, nMonX, nMonY, -1, ptStats->dwClass, 0);
	if (!hMonster)
		return NULL;
	ptGame->abSuperUniques[nSuper >> 3] |= (BYTE)gdwBitMasks[nSuper & 7];
	ptUnique = MONSTERDATA7(hMonster)->ptUnique;
	memset(abUsed, 0, sizeof(abUsed));
	fMod30 = FALSE;
	ptUnique->dwSuperUnique = 1;
	for (peSlot = ptUnique->aeMods, nK = 0; nK < UNIQUE_MAX_MODS; peSlot++, nK++)
		if (!*peSlot)
			break;
#line 2779
	D2ASSERT(nK < (UNIQUE_MAX_MODS - 3));
	peSlot = &ptUnique->aeMods[nK];
	for (i = 0; i < 3; i++)
	{
		nMod = ptStats->aeMods[i];
		if (!nMod)
			break;
		if (nMod == 30)
			fMod30 = TRUE;
		else if (nMod == 24)
			continue;
		*peSlot++ = nMod;
		abUsed[sganUniqueModUsedIndex[nMod]] = 1;
	}
#line 2801
	D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
#line 2802
	D2ASSERT(nK < (UNIQUE_MAX_MODS - (3 + ptGame->bDifficultyLevel)));
	nTries = 0;
	i = 0;
	if (i < ptGame->bDifficultyLevel) while (1)
	{
		nMod = SeedRand(&hMonster->tSeed, 13) + 1;
		nStart = nMod;
		while (abUsed[nMod])
		{
			nMod++;
			if (nMod >= NUM_UNIQUE_MODTYPES)
				nMod = 1;
			if (nMod == nStart)
				goto mods_done;
		}
		abUsed[nMod] = 1;
		if (!nMod)
			break;
#line 2811
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)spfnUniqueModTypeSetup[nMod]), "spfnUniqueModTypeSetup[nMod]");
		if (spfnUniqueModTypeSetup[nMod](hMonster, peSlot))
			peSlot++;
		else
		{
			if (nTries > 10)
				break;
			i--;
			nTries++;
		}
		i++;
		if (i >= ptGame->bDifficultyLevel)
			break;
	}
mods_done:
	nMinGrp = ptStats->nMinGrp;
	nMaxGrp = ptStats->nMaxGrp;
	if (nMinGrp && nMaxGrp)
	{
		nMinGrp += ptGame->bDifficultyLevel;
		nMaxGrp += ptGame->bDifficultyLevel;
	}
	MonsterUniqueSpawnMinions(ptGame, hRoom, NULL, hMonster, TRUE, nMinGrp, nMaxGrp);
	nUniqueId = nSuper - 67;
	ptUnique->wUniqueId = (WORD)nUniqueId;
	if (fMod30)
		MonsterUniqueModInitAura(hMonster, 30, 1);
	ptAi = MONSTERDATA7(hMonster)->ptAi;
	switch (nSuper)
	{
	case 6:
		StatsUnitSetActiveStateBit(hMonster, 118, 1);
		QuestsAttachUnit(ptGame, hMonster, 5);
		AiThinkSet(ptGame, hMonster, ptAi, 13);
		break;
	case 26:
	case 27:
	case 29:
		QuestsAttachUnit(ptGame, hMonster, 19);
		QuestsMonsterSpawned(ptGame, hMonster);
		break;
	case 36:
	case 37:
	case 38:
		QuestsAttachUnit(ptGame, hMonster, 23);
		break;
	case 39:
		QuestsAttachUnit(ptGame, hMonster, 4);
		break;
	case 10:
		for (i = SeedRand(&hMonster->tSeed, 5) + 2; i; i--)
			MonsterSpawnNear(ptGame, hMonster, 4, 1, 4, 64);
		MonsterSpawnNear(ptGame, hMonster, 276, 1, 4, 64);
		MonsterSpawnNear(ptGame, hMonster, 382, 1, 4, 64);
		MonsterSpawnNear(ptGame, hMonster, 385, 1, 4, 64);
		MonsterSpawnNear(ptGame, hMonster, 389, 1, 4, 64);
		break;
	case 42:
		MonsterSpawnMinions(ptGame, hMonster, 453, 1, 20, 20, 0);
		QuestsAttachUnit(ptGame, hMonster, 31);
		QuestsMonsterSpawned(ptGame, hMonster);
		StatsUnitSetActiveStateBit(hMonster, 118, 1);
		break;
	case 43:
	case 44:
	case 45:
		QuestsAttachUnit(ptGame, hMonster, 35);
		QuestsMonsterSpawned(ptGame, hMonster);
		break;
	case 60:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 0);
		nClass = MonsterResolvePopulationIndex(UnitGetPathRoom(hMonster), 453);
		MonsterSpawnMinions(ptGame, hMonster, nClass, 1, 10, 20, 64);
		QuestsAttachUnit(ptGame, hMonster, 34);
		break;
	case 62:
		MonsterSpawnMinions(ptGame, hMonster, 381, 1, 20, 10, 64);
		break;
	}
	MonsterUniqueGiveMod(ptGame, hMonster, 22, TRUE);
	return hMonster;
}

UNIT *__fastcall MonsterUniqueRecreate(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, int nGroup, WORD nUniqueId, DWORD dwChampion, const int *peMods)
{
	struct MONSTERUNIQUE *ptUnique;
	UNIT *hMonster;
	int nSuper, i;
	int *peDst;
	BOOL fMod30;

	hMonster = MonsterUniqueSpawn(ptGame, hRoom, NULL, nX, nY, nGroup, nClass, 1);
	if (!hMonster)
		return NULL;
	ptUnique = MONSTERDATA7(hMonster)->ptUnique;
	fMod30 = FALSE;
	ptUnique->dwChampion = dwChampion;
	for (i = UNIQUE_MAX_MODS, peDst = ptUnique->aeMods; i; i--, peMods++, peDst++)
	{
		*peDst = *peMods;
		if (*peMods == 30)
			fMod30 = TRUE;
	}
	MonsterUniqueSpawnMinions(ptGame, hRoom, NULL, hMonster, FALSE, 0, 0);
	ptUnique->wUniqueId = (WORD)nUniqueId;
	if (fMod30)
		MonsterUniqueModInitAura(hMonster, 30, 1);
	nSuper = (nUniqueId & 65535) - 65469;
	if (nSuper >= 0 && nSuper < 66)
		ptUnique->dwSuperUnique = 1;
	switch (nSuper)
	{
	case 6:
		StatsUnitSetActiveStateBit(hMonster, 118, 1);
		QuestsAttachUnit(ptGame, hMonster, 5);
		break;
	case 60:
		QuestsAttachUnit(ptGame, hMonster, 34);
		break;
	case 42:
		StatsUnitSetActiveStateBit(hMonster, 118, 1);
		QuestsAttachUnit(ptGame, hMonster, 31);
		break;
	case 43:
	case 44:
	case 45:
		QuestsAttachUnit(ptGame, hMonster, 35);
		break;
	case 26:
	case 27:
	case 29:
		QuestsAttachUnit(ptGame, hMonster, 19);
		break;
	case 39:
		QuestsAttachUnit(ptGame, hMonster, 4);
		break;
	case 36:
	case 37:
	case 38:
		QuestsAttachUnit(ptGame, hMonster, 23);
		break;
	}
	return hMonster;
}

UNIT *__fastcall MonsterUniqueSpawnWithMods(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, int nGroup, const int *peMods)
{
	struct MONSTERUNIQUE *ptUnique;
	int aeBaseMods[4];
	int *peDst;
	UNIT *hMonster;
	int eMod;
	int i;

	hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, -1, 98);
	if (!hMonster)
	{
		hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, 4, 98);
		if (!hMonster)
		{
			if (MonsterFindSpawnPoint(ptGame, hRoom, NULL, nClass, &nX, &nY, 1))
				hMonster = MonsterSpawnWithArg(ptGame, hRoom, nX, nY, nClass, 1, nGroup, -1, 98);
			if (!hMonster)
				return NULL;
		}
	}
	ptUnique = MONSTERDATA7(hMonster)->ptUnique;
	for (i = UNIQUE_MAX_MODS, peDst = ptUnique->aeMods; i; i--)
		*peDst++ = *peMods++;
	aeBaseMods[1] = 2;
	ptUnique->dwMinion = 1;
	aeBaseMods[0] = 1;
	aeBaseMods[2] = 3;
	aeBaseMods[3] = 4;
	for (i = 0; i < 4; i++)
	{
		eMod = aeBaseMods[i];
		if (sgpfnUniqueModInit[eMod])
		{
#line 3040
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnUniqueModInit[eMod]), "sgpfnUniqueModInit[eMod]");
			sgpfnUniqueModInit[eMod](hMonster, eMod, FALSE);
		}
	}
	for (i = 0, peDst = ptUnique->aeMods; i < UNIQUE_MAX_MODS; i++, peDst++)
	{
		eMod = *peDst;
		if (sgpfnUniqueModInit[eMod])
		{
#line 3050
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnUniqueModInit[eMod]), "sgpfnUniqueModInit[eMod]");
			sgpfnUniqueModInit[eMod](hMonster, eMod, FALSE);
		}
	}
	return hMonster;
}

__inline void MonsterUniqueGiveMod(GAME *ptGame, UNIT *hMonster, int eMod, BOOL fCount)
{
	struct MONSTERUNIQUE *ptUnique;
	struct MONREGIOND2GAME7 *ptRegion;
	int i;
	int *peMod;

	ptUnique = MONSTERDATA7(hMonster)->ptUnique;
	if (fCount)
	{
		ptRegion = (struct MONREGIOND2GAME7 *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, MonsterRegionRefGetLevel(MONSTERDATA7(hMonster)->pRegionRef));
		if (ptRegion && !ptUnique->dwRegionCounted)
			ptRegion->nUniques++;
		ptUnique->dwRegionCounted = 1;
	}
	peMod = ptUnique->aeMods;
	for (i = 0; i < UNIQUE_MAX_MODS; peMod++, i++)
		if (!*peMod)
			break;
	ptUnique->aeMods[i] = eMod;
	if (sgpfnUniqueModInit[eMod])
	{
#line 3071
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnUniqueModInit[eMod]), "sgpfnUniqueModInit[eMod]");
		sgpfnUniqueModInit[eMod](hMonster, eMod, fCount);
	}
}

void __fastcall MonsterUniqueAddMod(GAME *ptGame, UNIT *hMonster, int eMod, BOOL fCount)
{
	MonsterUniqueGiveMod(ptGame, hMonster, eMod, fCount);
}

void __fastcall MonsterUniqueMakeChampion(GAME *ptGame, UNIT *hMonster, int eMod)
{
	struct MONSTERUNIQUE *ptUnique;
	struct MONREGIOND2GAME7 *ptRegion;
	int i;
	int *peMod;

	ptUnique = MONSTERDATA7(hMonster)->ptUnique;
	if (ptUnique->dwChampion)
		return;
	ptRegion = (struct MONREGIOND2GAME7 *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, MonsterRegionRefGetLevel(MONSTERDATA7(hMonster)->pRegionRef));
	if (ptRegion && !ptUnique->dwRegionCounted)
		ptRegion->nUniques++;
	ptUnique->dwRegionCounted = 1;
	ptUnique->dwChampion = 1;
	ptUnique->dwUnique = 1;
	peMod = ptUnique->aeMods;
	for (i = 0; i < UNIQUE_MAX_MODS; peMod++, i++)
		if (!*peMod)
			break;
	ptUnique->aeMods[i] = eMod;
	MonsterUniqueSpawnMinions(ptGame, (GAMEROOM *)UnitGetPathRoom(hMonster), NULL, hMonster, TRUE, 0, 0);
}

void __fastcall MonsterUniqueMakeUnique(GAME *ptGame, UNIT *hMonster)
{
	MONSTERDATA *ptMonsterData;
	struct MONSTERUNIQUE *ptUnique;
	struct MONREGIOND2GAME7 *ptRegion;

	ptMonsterData = MONSTERDATA7(hMonster);
	ptUnique = ptMonsterData->ptUnique;
	ptUnique->dwUnique = 1;
	ptRegion = (struct MONREGIOND2GAME7 *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, MonsterRegionRefGetLevel(MONSTERDATA7(hMonster)->pRegionRef));
	if (ptRegion && !ptUnique->dwRegionCounted)
		ptRegion->nUniques++;
	ptUnique->dwRegionCounted = 1;
	MonsterUniqueAddRandomMods(hMonster, TRUE);
	MonsterUniqueSpawnMinions(ptGame, (GAMEROOM *)UnitGetPathRoom(hMonster), NULL, hMonster, FALSE, 0, 0);
	hMonster->dwFlags0 |= 2048;
	AiRecordSetFlags((AIRECORDHEAD *)ptMonsterData->pRegionRef, AIFLAG_01, TRUE);   /* FIT: names AiRecordSetFlags, the right function is MonsterRegionRefSetFlags */
}
