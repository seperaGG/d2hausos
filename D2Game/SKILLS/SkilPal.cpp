#define D2_THIS_FILE "C:\\D2\\Source\\D2Game\\SKILLS\\SkilPal.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../MISSILES/Missiles.h"
#include "../MISSILES/MissMode.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterMode.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillAma.h"
#include "Skills.h"
#include "SkilPal.h"

#define SKILL_PALADIN_START		96
#define NUM_PALADIN_SKILLS		30
#define MONSTER_49				73
#define MONSTER_D3				211
#define MONSTER_123				291
#define STATE_RESISTFIRE		3
#define STATE_RESISTCOLD		4
#define STATE_RESISTLIGHTNING	5
#define STATE_SALVATION			8
#define STATE_CHARGE			18
#define STATE_HOLYFIRE			35
#define STATE_THORNS			36
#define STATE_DEFIANCE			37
#define STATE_HOLYFREEZE		43
#define STATE_HOLYFROZEN		44
#define STATE_CLEANSING			45
#define STATE_HOLYSHOCK			46
#define STATE_SANCTUARY			47
#define STATE_REDEMPTION		50
#define STATE_CONVERSION		53
#define STATE_CONVERSION_LEVEL	109
#define STAT_CONVERSION_LEVEL	176
#define STAT_CONVERSION_MAXHP	177
#define STATE_36				54
#define STATE_REDEEMED			99
#define STATE_6B				107
#define STAT_THORNS				131
#define AURA_SIGHTFLAGS			2053
#define EVENT_STATEEND			12
#define MISSFLAG_POSITION		1
#define MISSFLAG_TARGETABS		32
#define UNIT_NONE				6
#define STATE_CONVICTION		28
#define STATE_CONVICTED			29
#define STATE_MIGHT				33
#define STATE_PRAYER			34
#define STATE_BLESSEDAIM		40
#define STATE_VIGOR				41
#define STATE_CONCENTRATION		42
#define STATE_MEDITATION		48
#define STATE_FANATICISM		49
#define STATE_55				85
#define STATE_HOLYSHIELD		101
#define AURA_FRAMES				200
#define AURA_FINDFLAGS			8195
#define UNIT_PLAYER				0
#define UNIT_MONSTER			1

static __inline void *SkillsAuraSetState(UNIT *hSource, UNIT *hTarget, int nSkill, int nLevel, DWORD dwStatId, int nStatValue, DWORD dwState, DWORD pfnRemove)
{
	SKILLSTATE tData;

	memset(&tData, 0, sizeof(tData));
	tData.hSource = hSource;
	tData.hTarget = hTarget;
	tData.nSkill = nSkill;
	tData.nLevel = nLevel;
	tData.nDuration = AURA_FRAMES;
	tData.dwStatId = dwStatId;
	tData.nStatValue = nStatValue;
	tData.dwState = dwState;
	tData.pfnRemove = pfnRemove;
	return SkillsSetState(&tData);
}

static __inline void SkillsDamageAuraPulse(GAME *ptGame, UNIT *hUnit, int nLevel, int nSkill, DWORD dwState, DWORD dwFindFlags, PFNAREAAFFECT pfnAffect)
{
	SkillsAuraSetState(hUnit, hUnit, nSkill, nLevel, 0xFFFFFFFF, 0, dwState, 0);
	if (!DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
		SkillsAreaEffectAt(ptGame, dwFindFlags, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, nSkill, nLevel, pfnAffect);
}

BOOL __fastcall SkillsSacrificeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *hSkill;
	int nPercent;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	SkillsSetNodeFlags(hSkill, 8);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_PALADIN_START, nLevel));
	if (tDamage.wFlags & 1)
	{
		nPercent = SkillsCalcParamOneByLevel(SKILL_PALADIN_START, nLevel);
		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, StatsUnitGetValue(hUnit, 21) << 8, StatsUnitGetValue(hUnit, 22) << 8, nPercent, 0);
		tDamage.dwFlags0 = 1;
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsSacrifice(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	DAMAGE *ptHeld;
	UNIT *hTarget;
	int nDamage;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (!ptHeld)
		return TRUE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.dwFlags0 |= 4096;
	nDamage = (int)SkillsGetTypeParamThree(SKILL_PALADIN_START) * ptHeld->nPhysicalDamage / 100;
	tDamage.nPhysicalDamage = nDamage;
	tDamage.nTotalDamage = nDamage;
	SUnitDmgApply(ptGame, hUnit, hUnit, FALSE, &tDamage);
	SUnitDmgReact(ptGame, hUnit, hUnit, &tDamage);
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	return TRUE;
}

BOOL __fastcall SkillsSmiteStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	ITEMSTXT *ptItemsTxt;
	UNIT *hTarget;
	UNIT *hShield;
	DWORD eType;
	SKILL *dwSkill;
	SKILL *ptHolyShield;
	WORD wFlags;
	int nHolyShield;
	int nMin;
	int nMax;
	int nPercent;
	int i;

	eType = hUnit->eType;
	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	if (!UnitTestPositionClear(hUnit, hTarget, 0))
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	if (eType == UNIT_PLAYER)
	{
		if (!INVENTORYFindShieldInHands(hUnit->ptInventory, &hShield))
			return FALSE;
		ptItemsTxt = (ITEMSTXT *)ItemTblsGetItemStats(hShield->dwClassId);
		nMin = ptItemsTxt->mindam;
		nMax = ptItemsTxt->maxdam;
		ptHolyShield = (SKILL *)SkillsFindByKey(hUnit, SKILL_HOLY_SHIELD);
		if (ptHolyShield && StatsGetState(hUnit, STATE_HOLYSHIELD))
		{
			nHolyShield = (int)SkillsCalcNodeLevel(hUnit, ptHolyShield, 1);
			nMin += SkillsCalcValueA(SKILL_HOLY_SHIELD, hUnit, nHolyShield);
			nMax += SkillsCalcValueB(SKILL_HOLY_SHIELD, hUnit, nHolyShield);
		}

		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, nMin << 8, nMax << 8, SkillsCalcParamThreeByLevel(SKILL_SMITE, nLevel), 0);
		tDamage.nStunLength = SkillsCalcParamOneByLevel(SKILL_SMITE, nLevel);
	}
	else
	{
		tDamage.nPhysicalDamage = (((int)SeedRand(&hUnit->tSeed, 4) + 1) * nLevel) << 8;
		tDamage.nStunLength = 25;
	}
	wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0) | 9;
	tDamage.dwFlags0 = 2;
	tDamage.wFlags = wFlags;
	tDamage.dwHitClass = 101;
	SkillsSetNodeFlags((void *)dwSkill, 8);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsPrayer(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLEFFECT tEffect;
	int nHealed;
	int nCost;
	int nMana;
	int nMaxLife;
	int nLife;
	int i;

	nHealed = 0;
	nCost = SkillsCalcManaCost(SKILL_PRAYER, nLevel);
	nMana = StatsUnitGetValue(hUnit, 8);
	SkillsAuraSetState(hUnit, hUnit, SKILL_PRAYER, nLevel, 0xFFFFFFFF, 0, STATE_PRAYER, (DWORD)SkillsPrayerEnd);
	if (nCost > nMana)
	{
		StatsUnitSetActiveStateBit(hUnit, STATE_55, 0);
		return FALSE;
	}
	if (SUnitIsAlly(ptGame, hUnit, hUnit))
	{
		nMaxLife = StatsUnitCalcMaxHp(hUnit);
		nLife = StatsUnitGetValue(hUnit, 6);
		if (nLife < nMaxLife)
		{
			nLife += SkillsCalcParamThreeByLevel(SKILL_PRAYER, nLevel) << 8;
			if (nLife > nMaxLife)
				nLife = nMaxLife;
			StatsUnitSetValue(hUnit, 6, nLife);
			nHealed++;
		}
	}
	memset(&tEffect, 0, sizeof(tEffect));
	tEffect.dwFlags = AURA_FINDFLAGS;
	tEffect.nX = (int)UnitGetX(hUnit);
	tEffect.nY = (int)UnitGetY(hUnit);
	tEffect.hUnit = hUnit;
	tEffect.nSkill = SKILL_PRAYER;
	tEffect.nLevel = nLevel;
	tEffect.pfnAreaAffect = SkillsPrayerAffect;
	tEffect.dwAffectArg = (DWORD)&nHealed;
	SkillsAreaEffect(ptGame, &tEffect);
	if (nHealed)
	{
		StatsUnitSetActiveStateBit(hUnit, STATE_55, 1);
		SkillsSpendMana(hUnit, nCost);
		return TRUE;
	}
	StatsUnitSetActiveStateBit(hUnit, STATE_55, 0);
	return TRUE;
}

void __fastcall SkillsPrayerEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	StatsUnitSetActiveStateBit(hUnit, STATE_55, 0);
}

void __fastcall SkillsPrayerAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	int nMaxLife;
	int nLife;

	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	nMaxLife = StatsUnitCalcMaxHp(hTarget);
	nLife = StatsUnitGetValue(hTarget, 6);
	if (nLife < nMaxLife)
	{
		nLife += SkillsCalcParamThreeByLevel(SKILL_PRAYER, nLevel) << 8;
		if (nLife > nMaxLife)
			nLife = nMaxLife;
		StatsUnitSetValue(hTarget, 6, nLife);
		(*(int *)dwArg)++;
	}
	if (hUnit == hTarget)
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_PRAYER, nLevel, 0xFFFFFFFF, 0, STATE_PRAYER, 0);
}

void __fastcall SkillsVigorAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	STATLIST *hList;

	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	hList = (STATLIST *)StatsFindListByState(hTarget, STATE_VIGOR);
	if (hList)
	{
		StatsListSetValueB(hList, 28, SkillsCalcParamThreeByLevel(SKILL_VIGOR, nLevel));
		StatsListSetValueB(hList, 162, SkillsCalcParamThreeByLevel(SKILL_VIGOR, nLevel));
		StatsListSetValueB(hList, 67, SkillsCalcCurveParamFive(nLevel, SKILL_VIGOR));
		StatsSetListEndFrame(hList, ptGame->nFrame + AURA_FRAMES);
	}
	else
	{
		hList = (STATLIST *)SkillsAuraSetState(hUnit, hTarget, SKILL_VIGOR, nLevel, 28, SkillsCalcParamThreeByLevel(SKILL_VIGOR, nLevel), STATE_VIGOR, (DWORD)SkillsVigorEnd);
		if (hList)
		{
			StatsListSetValueB(hList, 162, SkillsCalcParamThreeByLevel(SKILL_VIGOR, nLevel));
			StatsListSetValueB(hList, 67, SkillsCalcCurveParamFive(nLevel, SKILL_VIGOR));
		}
	}
	UnitUpdateAnimRate(hTarget);
}

void __fastcall SkillsVigorEnd(UNIT *hUnit, DWORD dwState)
{
	int nStamina;
	int nMaxStamina;

	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	UnitUpdateAnimRate(hUnit);
	nStamina = StatsUnitGetValue(hUnit, 10);
	nMaxStamina = StatsUnitCalcMaxStamina(hUnit);
	if (nStamina > nMaxStamina)
		StatsUnitSetValue(hUnit, 10, nMaxStamina);
}

BOOL __fastcall SkillsVigor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_VIGOR, nLevel, SkillsVigorAffect);
	SkillsVigorAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

void __fastcall SkillsMeditationAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_MEDITATION, nLevel, 27, SkillsCalcParamThreeByLevel(SKILL_MEDITATION, nLevel), STATE_MEDITATION, 0);
}

BOOL __fastcall SkillsMeditation(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_MEDITATION, nLevel, SkillsMeditationAffect);
	SkillsMeditationAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

void __fastcall SkillsMightAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_MIGHT, nLevel, 25, SkillsCalcParamThreeByLevel(SKILL_MIGHT, nLevel), STATE_MIGHT, 0);
}

BOOL __fastcall SkillsMight(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsMightAffect(ptGame, hUnit, hUnit, nLevel, 0);
	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_MIGHT, nLevel, SkillsMightAffect);
	return TRUE;
}

void __fastcall SkillsBlessedAimAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_BLESSED_AIM, nLevel, 119, SkillsCalcParamThreeByLevel(SKILL_BLESSED_AIM, nLevel), STATE_BLESSEDAIM, 0);
}

BOOL __fastcall SkillsBlessedAim(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_BLESSED_AIM, nLevel, SkillsBlessedAimAffect);
	SkillsBlessedAimAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

void __fastcall SkillsConcentrationAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	STATLIST *hList;

	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	hList = (STATLIST *)SkillsAuraSetState(hUnit, hTarget, SKILL_CONCENTRATION, nLevel, 25, SkillsCalcParamThreeByLevel(SKILL_CONCENTRATION, nLevel), STATE_CONCENTRATION, 0);
	if (hList)
		StatsListSetValueB(hList, 164, SkillsGetTypeParamFive(SKILL_CONCENTRATION));
}

BOOL __fastcall SkillsConcentration(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_CONCENTRATION, nLevel, SkillsConcentrationAffect);
	SkillsConcentrationAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

void __fastcall SkillsFanaticismAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	void *hList;
	int nPercent;

	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	nPercent = SkillsCalcCurveParamThree(nLevel, SKILL_FANATICISM);
	hList = SkillsAuraSetState(hUnit, hTarget, SKILL_FANATICISM, nLevel, 68, StatsUnitGetBaseValue(hTarget, 68) * nPercent / 100, STATE_FANATICISM, 0);
	if (hList)
		StatsListSetValueB(hList, 119, SkillsCalcToHitByLevel(SKILL_FANATICISM, nLevel));
}

BOOL __fastcall SkillsFanaticism(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_FANATICISM, nLevel, SkillsFanaticismAffect);
	SkillsFanaticismAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

BOOL __fastcall SkillsConviction(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_CONVICTION, nLevel, SkillsConvictionAffect);
	SkillsAuraSetState(hUnit, hUnit, SKILL_CONVICTION, nLevel, 0xFFFFFFFF, 0, STATE_CONVICTION, 0);
	return TRUE;
}

void __fastcall SkillsConvictionAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	void *hList;
	int nPercent;
	int nDefence;
	int nValue;

	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return;
	nPercent = SkillsCalcCurveParamThree(nLevel, SKILL_CONVICTION);
	nDefence = SkillsCalcCurveParamFive(nLevel, SKILL_CONVICTION);
	hList = (void *)SkillsAuraSetState(hUnit, hTarget, SKILL_CONVICTION, nLevel, 167, nLevel, STATE_CONVICTED, 0);
	if (!hList)
		return;
	StatsListSetValueB(hList, 171, -nDefence);
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		nValue = StatsUnitGetValue(hTarget, 40);
		StatsListSetValueB(hList, 40, nValue * nPercent / -100);
		break;
	case UNIT_MONSTER:
		nValue = StatsUnitGetValue(hTarget, 39);
		StatsListSetValueB(hList, 39, nValue * nPercent / -100);
		break;
	}
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		nValue = StatsUnitGetValue(hTarget, 42);
		StatsListSetValueB(hList, 42, nValue * nPercent / -100);
		break;
	case UNIT_MONSTER:
		nValue = StatsUnitGetValue(hTarget, 41);
		StatsListSetValueB(hList, 41, nValue * nPercent / -100);
		break;
	}
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		nValue = StatsUnitGetValue(hTarget, 44);
		StatsListSetValueB(hList, 44, nValue * nPercent / -100);
		break;
	case UNIT_MONSTER:
		nValue = StatsUnitGetValue(hTarget, 43);
		StatsListSetValueB(hList, 43, nValue * nPercent / -100);
		break;
	}
}

void __fastcall SkillsResistFireAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_RESIST_FIRE, nLevel, 39, SkillsCalcCurveParamThree(nLevel, SKILL_RESIST_FIRE), STATE_RESISTFIRE, 0);
}

BOOL __fastcall SkillsResistFire(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_RESIST_FIRE, nLevel, SkillsResistFireAffect);
	SkillsResistFireAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

void __fastcall SkillsResistColdAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_RESIST_COLD, nLevel, 43, SkillsCalcCurveParamThree(nLevel, SKILL_RESIST_COLD), STATE_RESISTCOLD, 0);
}

BOOL __fastcall SkillsResistCold(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_RESIST_COLD, nLevel, SkillsResistColdAffect);
	SkillsResistColdAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

void __fastcall SkillsResistLightningAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_RESIST_LIGHTNING, nLevel, 41, SkillsCalcCurveParamThree(nLevel, SKILL_RESIST_LIGHTNING), STATE_RESISTLIGHTNING, 0);
}

BOOL __fastcall SkillsResistLightning(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_RESIST_LIGHTNING, nLevel, SkillsResistLightningAffect);
	SkillsResistLightningAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

void __fastcall SkillsSalvationAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_SALVATION, nLevel, 41, SkillsCalcCurveParamThree(nLevel, SKILL_SALVATION), STATE_SALVATION, 0);
}

BOOL __fastcall SkillsSalvation(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_SALVATION, nLevel, SkillsSalvationAffect);
	SkillsSalvationAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

BOOL __fastcall SkillsHolyFire(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsDamageAuraPulse(ptGame, hUnit, nLevel, SKILL_HOLY_FIRE, STATE_HOLYFIRE, AURA_FINDFLAGS, SkillsHolyFireAffect);
	return TRUE;
}

void __fastcall SkillsHolyFireAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	DAMAGE tDamage;
	int nX;
	int nY;
	int i;

	if (!(hTarget->dwFlags0 & 4))
		return;
	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return;
	if (!SkillsAddFieldB((int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hTarget, AURA_SIGHTFLAGS))
		return;
	UnitAddAnimOverlay(hTarget, 81, 0);
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsElemDamage(hUnit, &tDamage, SKILL_HOLY_FIRE, nLevel);
	tDamage.dwHitClass = 45;
	tDamage.wFlags = 16385;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	if (!StatsUnitGetValue(hTarget, 6))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
}

BOOL __fastcall SkillsHolyFreeze(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsDamageAuraPulse(ptGame, hUnit, nLevel, SKILL_HOLY_FREEZE, STATE_HOLYFREEZE, AURA_FINDFLAGS, SkillsHolyFreezeAffect);
	return TRUE;
}

void __fastcall SkillsHolyFreezeAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	void *hList;
	int nSlow;
	int nX;
	int nY;

	if (!(hTarget->dwFlags0 & 4))
		return;
	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return;
	if (!SkillsAddFieldB((int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hTarget, AURA_SIGHTFLAGS))
		return;
	nSlow = -SkillsCalcCurveParamThree(nLevel, SKILL_HOLY_FREEZE);
	hList = (void *)SkillsAuraSetState(hUnit, hTarget, SKILL_HOLY_FREEZE, nLevel, 67, nSlow, STATE_HOLYFROZEN, (DWORD)SkillsHolyFreezeEnd);
	if (hList)
	{
		StatsListSetValueA(hList, 68, nSlow);
		StatsListSetValueA(hList, 69, nSlow);
	}
	UnitUpdateAnimRate(hTarget);
	if (SeedRand(&hTarget->tSeed, 100) < 20)
		StatsUnitSetActiveStateBit(hTarget, STATE_6B, 1);
	else
		StatsUnitSetActiveStateBit(hTarget, STATE_6B, 0);
}

void __fastcall SkillsHolyFreezeEnd(UNIT *hUnit, DWORD dwState)
{
	if (SUnitIsDead(hUnit) && StatsUnitTestStateKept(hUnit, dwState))
		return;
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	if (!SUnitIsDead(hUnit))
		StatsUnitSetActiveStateBit(hUnit, STATE_6B, 0);
	UnitUpdateAnimRate(hUnit);
}

BOOL __fastcall SkillsHolyShock(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsDamageAuraPulse(ptGame, hUnit, nLevel, SKILL_HOLY_SHOCK, STATE_HOLYSHOCK, AURA_FINDFLAGS, SkillsHolyShockAffect);
	return TRUE;
}

void __fastcall SkillsHolyShockAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	DAMAGE tDamage;
	int nX;
	int nY;
	int i;

	if (!(hTarget->dwFlags0 & 4))
		return;
	if (!SUnitIsHostile(ptGame, hUnit, hTarget))
		return;
	if (!SkillsAddFieldB((int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hTarget, AURA_SIGHTFLAGS))
		return;
	UnitAddAnimOverlay(hTarget, 110, 0);
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsElemDamage(hUnit, &tDamage, SKILL_HOLY_SHOCK, nLevel);
	tDamage.dwHitClass = 77;
	tDamage.wFlags = 16385;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	if (!StatsUnitGetValue(hTarget, 6))
		tDamage.wFlags |= 2;
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
}

BOOL __fastcall SkillsThorns(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_THORNS, nLevel, SkillsThornsAffect);
	SkillsThornsAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

void __fastcall SkillsThornsAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{

	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_THORNS, nLevel, STAT_THORNS, nLevel, STATE_THORNS, 0);
}

BOOL __fastcall SkillsSanctuary(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsDamageAuraPulse(ptGame, hUnit, nLevel, SKILL_SANCTUARY, STATE_SANCTUARY, 8194, SkillsSanctuaryAffect);
	return TRUE;
}

void __fastcall SkillsSanctuaryAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	DAMAGE tDamage;
	MONSTATSTXT *ptStats;
	UNIT *hOwner;
	int i;

	if (hTarget->eType != UNIT_MONSTER)
		return;
	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId);
	if (!ptStats->bLUndead && !ptStats->bHUndead)
		return;
	hOwner = AiGetOwner(hTarget);
	if (hOwner && hOwner->eType == UNIT_PLAYER && !PlayerListTestFlag(hUnit, hOwner, 8))
		return;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = 9;
	tDamage.dwFlags0 = 2;
	tDamage.dwHitClass = 157;
	SkillsElemDamage(hUnit, &tDamage, SKILL_SANCTUARY, nLevel);
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
}

void __fastcall SkillsRedemptionAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	int nChance;
	int nAdd;
	int nMax;
	int nNow;

	if (!hTarget)
		return;
	if (!SkillsUnitTestGuardC(hTarget))
		return;
	nChance = SkillsCalcCurveParamThree(nLevel, SKILL_REDEMPTION);
	if (!dwArg && (int)SeedRand(&hUnit->tSeed, 100) >= nChance)
		return;
	if (hUnit && hUnit->eType == UNIT_PLAYER)
	{
		nAdd = SkillsCalcParamFiveByLevel(SKILL_REDEMPTION, nLevel) << 8;
		nMax = StatsUnitCalcMaxHp(hUnit);
		nNow = StatsUnitGetValue(hUnit, 6);
		if (nNow + nAdd > nMax)
			nAdd = nMax - nNow;
		StatsUnitAddValue(hUnit, 6, nAdd);
		nAdd = SkillsCalcParamFiveByLevel(SKILL_REDEMPTION, nLevel) << 8;
		nMax = StatsUnitCalcMaxMana(hUnit);
		nNow = StatsUnitGetValue(hUnit, 8);
		if (nNow + nAdd > nMax)
			nAdd = nMax - nNow;
		StatsUnitAddValue(hUnit, 8, nAdd);
	}
	StatsUnitSetActiveStateBit(hTarget, STATE_REDEEMED, 1);
	hTarget->dwFlags0 &= ~6;
}

BOOL __fastcall SkillsRedemption(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, 12290, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_REDEMPTION, nLevel, (PFNAREAAFFECT)MissModeRadamentDeathFirst);
	SkillsAuraSetState(hUnit, hUnit, SKILL_REDEMPTION, nLevel, 0xFFFFFFFF, 0, STATE_REDEMPTION, 0);
	return TRUE;
}

BOOL __fastcall SkillsBlessedHammer(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hMissile;
	void *ptPath;
	int nX;
	int nY;
	int i;

	hUnit->dwFlags0 |= 64;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nDX = nX;
	tCreate.dwFlags = MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nDY = nY;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = MISSILE_BLESSEDHAMMER;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (!hMissile)
		return FALSE;
	ptPath = hMissile->ptPath;
	PathSetType(ptPath, 14);
	PathCompute(ptPath, hMissile);
	return TRUE;
}

void __fastcall SkillsDefianceAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_DEFIANCE, nLevel, 171, SkillsCalcParamThreeByLevel(SKILL_DEFIANCE, nLevel), STATE_DEFIANCE, 0);
}

BOOL __fastcall SkillsDefiance(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_DEFIANCE, nLevel, SkillsDefianceAffect);
	SkillsDefianceAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

BOOL __fastcall SkillsCleansing(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nX;
	int nY;

	SkillsAreaEffectAt(ptGame, AURA_FINDFLAGS, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit), hUnit, SKILL_CLEANSING, nLevel, SkillsCleansingAffect);
	SkillsCleansingAffect(ptGame, hUnit, hUnit, nLevel, 0);
	return TRUE;
}

void __fastcall SkillsCleansingAffect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	STATLIST *hList;
	int nPercent;
	int nFrame;
	int nEnd;

	if (!SUnitIsAlly(ptGame, hUnit, hTarget))
		return;
	SkillsAuraSetState(hUnit, hTarget, SKILL_CLEANSING, nLevel, 31, 0, STATE_CLEANSING, 0);
	nPercent = 100 - SkillsCalcCurveParamThree(nLevel, SKILL_CLEANSING);
	hList = (STATLIST *)StatsFindListByState(hTarget, 2);
	if (hList)
	{
		nFrame = ptGame->nFrame;
		nEnd = ((int)StatsGetListEndFrame(hList) - nFrame) * nPercent / 100 + nFrame;
		StatsSetListEndFrame(hList, nEnd);
		EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd);
	}
	hList = (STATLIST *)StatsFindListByMask(hTarget, 32);
	if (!hList)
		return;
	if (!StatsTestStateSharedListBase(StatsGetListState(hList)))
		return;
	nFrame = ptGame->nFrame;
	nEnd = ((int)StatsGetListEndFrame(hList) - nFrame) * nPercent / 100 + nFrame;
	StatsSetListEndFrame(hList, nEnd);
	EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd);
}

BOOL __fastcall SkillsChargeStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MONMODECHANGE tReq;
	CHARSTATSTXT *ptPlayerStats;
	MONSTATSTXT *ptStats;
	UNIT *hTarget;
	void *ptPath;
	SKILL *hSkill;
	DWORD dwClassId;
	BOOL bAimed;
	int nVelocity;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	ptPath = hUnit->ptPath;
#line 1519
	D2ASSERT(hSkill);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	bAimed = FALSE;
	if (hUnit->eType == UNIT_PLAYER)
	{
		if (hTarget && UnitTestPositionClear(hUnit, hTarget, 0))
			return SkillsWhirlAt(ptGame, hUnit, hTarget);
	}
	else if (hTarget && UnitTestPositionClear(hUnit, hTarget, 0))
	{
		SUnitSetMode(ptGame, hUnit, 1);
		UnitSetSkillThirdCached(hUnit, 0);
		MonsterModeInit(hUnit, 5, &tReq);
		tReq.hTarget = hTarget;
		return MonsterModeSet(ptGame, &tReq, TRUE);
	}
	if (hTarget)
	{
		if (!StatsGetState(hTarget, STATE_36))
		{
			SkillsSetNodeScratchC(hSkill, hTarget->eType);
			SkillsSetNodeScratchD(hSkill, hTarget->dwId);
			SkillsLeapHit(ptGame, hUnit, hTarget);
			bAimed = TRUE;
		}
	}
	if (!bAimed)
	{
		SkillsSetNodeScratchC(hSkill, UNIT_NONE);
		SkillsSetNodeScratchD(hSkill, 0);
	}
	SkillsSetNodeScratchF(hSkill, 7);
	if (hUnit->eType == UNIT_PLAYER)
	{
		ptPlayerStats = (CHARSTATSTXT *)DataTblsGetCharStats(hUnit->dwClassId);
#line 1563
		D2ASSERT(ptPlayerStats);
		nVelocity = ptPlayerStats->RunVelocity << 8;
	}
	else
	{
		dwClassId = hUnit->dwClassId;
		ptStats = (MONSTATSTXT *)MonsterTblsGetStats(dwClassId);
#line 1572
		D2ASSERT(ptStats);
		nVelocity = (int)(ptStats->Run << 8);
		if (dwClassId == MONSTER_D3)
			SkillsSetNodeScratchF(hSkill, 15);
		PathClearKeptTarget(ptPath);
		PathSetDistMax(ptPath, 20);
	}
	nVelocity = StatsUnitGetValue(hUnit, 67) * nVelocity / 100;
	nVelocity = (int)SkillsGetTypeParamOne(SKILL_CHARGE) * nVelocity / 100;
	PathSetVelocity(ptPath, nVelocity);
	PathCompute(ptPath, hUnit);
	SkillsSetNodeFlags(hSkill, 1);
	StatsUnitSetActiveStateBit(hUnit, STATE_CHARGE, 1);
	return TRUE;
}

BOOL __fastcall SkillsCharge(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILLFINDTARGET tFind;
	UNIT *hTarget;
	UNIT *hFound;
	SKILL *hSkill;
	DWORD dwSkillFlags;
	DWORD dwClass;
	DWORD eTargetType;
	DWORD dwTargetId;
	int nHitFrame;
	int nLength;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	dwSkillFlags = SkillsGetNodeFlags(hSkill);
	hTarget = NULL;
	nHitFrame = (int)SkillsGetNodeScratchF(hSkill);
	nLength = 15;
	if (hUnit->eType == UNIT_MONSTER)
	{
		dwClass = MonsterUnitGetTypeLocalIndex(hUnit);
		if (dwClass != MONSTER_49)
		{
			if (dwClass == MONSTER_D3)
			{
				nLength = 31;
				nHitFrame = 14;
			}
		}
		else
		{
			nLength = 14;
			nHitFrame = 7;
		}
	}
	eTargetType = SkillsGetNodeScratchC(hSkill);
	dwTargetId = SkillsGetNodeScratchD(hSkill);
	if (eTargetType != UNIT_NONE)
		hTarget = SUnitFind(ptGame, eTargetType, dwTargetId);
	if (dwSkillFlags & 1)
	{
		if (hTarget && UnitTestPositionClear(hUnit, hTarget, 0))
		{
			SkillsSetNodeFlags(hSkill, 0);
			UnitSetAnimSequencePos(hUnit, nHitFrame + 1);
			hUnit->nAnimLength = nLength << 8;
			StatsUnitSetActiveStateBit(hUnit, STATE_CHARGE, 0);
			return TRUE;
		}
		if (dwSkillFlags & 2)
		{
			SkillsSetNodeFlags(hSkill, 0);
			StatsUnitSetActiveStateBit(hUnit, STATE_CHARGE, 0);
			memset(&tFind, 0, sizeof(tFind));
			tFind.dwFlags = 3;
			tFind.hUnit = hUnit;
			tFind.dwUnitId = dwTargetId;
			tFind.nX = (int)UnitGetX(hUnit);
			tFind.nY = (int)UnitGetY(hUnit);
			tFind.nRange = 3;
			hFound = SkillsFindTarget(ptGame, &tFind);
			if (hFound && UnitTestPositionClear(hUnit, hFound, 0))
			{
				SkillsSetNodeScratchC(hSkill, hFound->eType);
				SkillsSetNodeScratchD(hSkill, hFound->dwId);
				return TRUE;
			}
			hUnit->nAnimLength = 256;
			return FALSE;
		}
		if ((hUnit->nSeqPos >> 8) >= nHitFrame)
		{
			UnitSetAnimSequencePos(hUnit, 0);
			hUnit->nAnimLength = nLength << 8;
			SkillsSetNodeFlags(hSkill, 1);
		}
		hUnit->dwFlags0 &= ~64;
		return TRUE;
	}
	SkillsSetNodeFlags(hSkill, 0);
	SkillsSetNodeScratchC(hSkill, 0);
	SkillsSetNodeScratchD(hSkill, 0);
	StatsUnitSetActiveStateBit(hUnit, STATE_CHARGE, 0);
	hUnit->nAnimLength = (nLength - (hUnit->nSeqPos >> 8)) << 8;
	hUnit->dwFlags0 |= 64;
	if (!hTarget)
	{
		memset(&tFind, 0, sizeof(tFind));
		tFind.hUnit = hUnit;
		tFind.dwFlags = 3;
		tFind.dwUnitId = 0xFFFFFFFF;
		tFind.nX = (int)UnitGetX(hUnit);
		tFind.nY = (int)UnitGetY(hUnit);
		tFind.nRange = 3;
		hTarget = SkillsFindTarget(ptGame, &tFind);
		if (!hTarget)
			goto lbDone;
	}
	if (!UnitTestPositionClear(hUnit, hTarget, 0))
		goto lbDone;
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		if (!hTarget->dwMode || hTarget->dwMode == 17)
			goto lbDone;
		break;
	case UNIT_MONSTER:
		if (!hTarget->dwMode)
			goto lbDone;
		if (hTarget->dwMode == 12)
			return TRUE;
		break;
	default:
		goto lbDone;
	}
	memset(&tDamage, 0, sizeof(tDamage));
	if (hUnit->eType == UNIT_PLAYER)
		tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(SKILL_CHARGE, nLevel)) | 8;
	else
		tDamage.wFlags = 9;
	tDamage.dwDamagePercent = SkillsCalcParamThreeByLevel(SKILL_CHARGE, nLevel);
	if (hUnit->eType == UNIT_MONSTER && hUnit->dwClassId == MONSTER_D3)
		MonsterEvalSetDamage(hUnit, 5);
	tDamage.dwHitClass = 112;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	UnitAddAnimOverlay(hTarget, 147, 0);
lbDone:
	return TRUE;
}

BOOL __fastcall SkillsVengeanceStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *hSkill;
	int nToHit;
	int nPercent;
	int nMin;
	int nMax;
	int nElement;
	int nWhich;
	int i;

	hSkill = (SKILL *)SkillsFindByKey(hUnit, SKILL_VENGEANCE);
	SkillsSetNodeFlags(hSkill, 8);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	nToHit = SkillsCalcToHitByLevel(SKILL_VENGEANCE, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, nToHit);
	if (tDamage.wFlags & 1)
	{

		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, StatsUnitGetValue(hUnit, 21) << 8, StatsUnitGetValue(hUnit, 22) << 8, 0, 0);
		tDamage.dwFlags0 = 1;
		nPercent = SkillsCalcParamOneByLevel(SKILL_VENGEANCE, nLevel);
		nMin = StatsUnitGetValue(hUnit, 21);
		nMax = StatsUnitGetValue(hUnit, 22);
		if (nMax - nMin > 0)
			nMin += (int)SeedRand(&hUnit->tSeed, nMax - nMin);
		nElement = (nMin * nPercent / 100) << 8;
		tDamage.nFireDamage = nElement;
		tDamage.nColdDamage = nElement;
		tDamage.nLightningDamage = nElement;
		tDamage.nColdLength = SkillsCalcELenByLevel(SKILL_VENGEANCE, nLevel);
		nWhich = (int)SkillsGetNodeScratchC(hSkill);
		switch (nWhich)
		{
		case 0:
			tDamage.dwHitClass = 32;
			break;
		case 1:
			tDamage.dwHitClass = 48;
			break;
		case 2:
			tDamage.dwHitClass = 64;
			break;
		}
		SkillsSetNodeScratchC(hSkill, (nWhich + 1) % 3);
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

void __fastcall SkillsConversionEnd(UNIT *hUnit, DWORD dwState)
{
	STATLIST *hList;
	int nLevel;
	int nMaxLife;
	int nCurMax;
	int nLife;
	int nNewLife;

	SUnitSetAlignment(hUnit, 2, TRUE);
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	TargetsRemove(SUnitGetGame(hUnit), hUnit);
	hList = (STATLIST *)StatsFindListByState(hUnit, STATE_CONVERSION_LEVEL);
	if (!hList)
		return;
	nLevel = StatsListGetValueA(hList, STAT_CONVERSION_LEVEL);
	nMaxLife = StatsListGetValueA(hList, STAT_CONVERSION_MAXHP);
	nCurMax = StatsUnitCalcMaxHp(hUnit);
	nLife = StatsUnitGetValue(hUnit, 6);
	nNewLife = 1;
	if (nCurMax)
		nNewLife = nLife * nMaxLife / nCurMax;
	StatsUnitSetValue(hUnit, 12, nLevel);
	StatsUnitSetValue(hUnit, 6, nNewLife);
	StatsUnitSetValue(hUnit, 7, nMaxLife);
	StatsUnitUnlinkList(hUnit, hList);
	StatsListFree(hList);
}

BOOL __fastcall SkillsConversionStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsConversion(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	UNIT *hOwner;
	STATLIST *hList;
	BOOL bCanConvert;
	int nChance;
	int nEnd;
	int nTargetLevel;
	int nUnitLevel;
	STATLIST *hLevelList;
	int nLife;
	int nMaxLife;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	if (SUnitDmgFindHeld(hUnit, hTarget))
	{
		bCanConvert = TRUE;
		if (hTarget->eType != UNIT_MONSTER || StatsUnitGetAlignment(hTarget) != 2)
			bCanConvert = FALSE;
		else if (!SkillsCanBeAffected(hTarget, 11))
			bCanConvert = FALSE;
		nChance = SkillsCalcCurveParamThree(nLevel, SKILL_CONVERSION);
		if ((int)SeedRand(&hUnit->tSeed, 100) <= nChance && bCanConvert)
		{
			nEnd = SkillsCalcParamOneByLevel(SKILL_CONVERSION, nLevel) + ptGame->nFrame;
			hList = (STATLIST *)StatsFindListByState(hTarget, STATE_CONVERSION);
			if (!hList)
			{
				hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2050, nEnd, hUnit->eType, hUnit->dwId);
				if (!hList)
					return FALSE;
				StatsSetListState(hList, STATE_CONVERSION);
				StatsSetListRemoveCallback(hList, (DWORD)SkillsConversionEnd);
				StatsUnitLinkList(hTarget, hList);
				StatsUnitSetActiveStateBit(hTarget, STATE_CONVERSION, 1);
			}
			StatsSetListEndFrame(hList, nEnd);
			EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd);
			hOwner = AiGetOwner(hTarget);
			if (hOwner && hOwner->eType == UNIT_MONSTER)
			{
				if (hOwner == hTarget)
					AiFreeMinions(hTarget);
				else
					AiRemoveFromOwner(hTarget);
			}
			SUnitSetAlignment(hTarget, 0, TRUE);
			TargetsAddToList(ptGame, hTarget, 0, hUnit->nTargetListNo);
			UnitSetTarget(hUnit, 0);
			nTargetLevel = StatsUnitGetValue(hTarget, 12);
			nUnitLevel = StatsUnitGetValue(hUnit, 12);
			if (!nTargetLevel || nUnitLevel >= nTargetLevel || StatsFindListByState(hTarget, STATE_CONVERSION_LEVEL))
				return TRUE;
			hLevelList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hTarget->eType, hTarget->dwId);
			if (!hLevelList)
				return TRUE;
			StatsSetListState(hLevelList, STATE_CONVERSION_LEVEL);
			StatsUnitLinkList(hTarget, hLevelList);
			nLife = StatsUnitGetValue(hTarget, 6);
			nMaxLife = StatsUnitCalcMaxHp(hTarget);
			StatsListSetValueB(hLevelList, STAT_CONVERSION_LEVEL, nTargetLevel);
			StatsListSetValueB(hLevelList, STAT_CONVERSION_MAXHP, nMaxLife);
			nLife = nLife * nUnitLevel / nTargetLevel;
			nMaxLife = nMaxLife * nUnitLevel / nTargetLevel;
			if (nLife <= 0)
				nLife = 1;
			if (nMaxLife <= 0)
				nMaxLife = 1;
			if (nLife > nMaxLife)
				nLife = nMaxLife;
			StatsUnitSetValue(hTarget, 12, nUnitLevel);
			StatsUnitSetValue(hTarget, 6, nLife);
			StatsUnitSetValue(hTarget, 7, nMaxLife);
			return TRUE;
		}
	}
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	return FALSE;
}

BOOL __fastcall SkillsHolyShieldStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	if (!hUnit->ptInventory)
		return FALSE;
	return INVENTORYFindShieldInHands(hUnit->ptInventory, 0) != 0;
}

BOOL __fastcall SkillsHolyShield(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tData;
	int i;

	memset(&tData, 0, sizeof(tData));
	tData.hSource = hUnit;
	tData.hTarget = hUnit;
	tData.nSkill = SKILL_HOLY_SHIELD;
	tData.nLevel = nLevel;
	tData.nDuration = SkillsCalcParamOneByLevel(SKILL_HOLY_SHIELD, nLevel);
	tData.dwStatId = 20;
	tData.nStatValue = SkillsCalcCurveParamFive(nLevel, SKILL_HOLY_SHIELD);
	tData.dwState = STATE_HOLYSHIELD;
	tData.pfnRemove = 0;
	SkillsSetState(&tData);
	return TRUE;
}

BOOL __fastcall SkillsZealStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *hSkill;
	int nSkillId;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hSkill)
		return FALSE;
#line 2098
	nSkillId = SkillsGetNodeType((void *)hSkill);
	if (!hTarget)
	{
		hTarget = SkillsFindNext(ptGame, hUnit, 0xFFFFFFFF, 4, 4);
		if (!hTarget)
		{
			SkillsSetNodeScratchC(hSkill, 0);
			return FALSE;
		}
	}
	SkillsSetNodeScratchC(hSkill, SkillsCalcParamFiveByLevel(nSkillId, nLevel));
	SkillsSetNodeScratchD(hSkill, hTarget->eType);
	SkillsSetNodeScratchE(hSkill, hTarget->dwId);
	return TRUE;
}

BOOL __fastcall SkillsZeal(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	SKILL *hSkill;
	DWORD dwTargetId;
	DWORD eTargetType;
	int nBlows;
	int nSkillId;
	int i;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
#line 2139
	nSkillId = SkillsGetNodeType((void *)hSkill);
	nBlows = (int)SkillsGetNodeScratchC(hSkill);
	hTarget = SUnitFind(ptGame, SkillsGetNodeScratchD(hSkill), SkillsGetNodeScratchE(hSkill));
	if (!hTarget)
	{
		hTarget = SkillsFindNext(ptGame, hUnit, 0xFFFFFFFF, 4, 4);
		if (!hTarget)
			return FALSE;
	}
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, SkillsCalcToHitByLevel(nSkillId, nLevel));
	tDamage.dwDamagePercent = SkillsCalcParamThreeByLevel(nSkillId, nLevel);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	nBlows--;
	if (nBlows <= 0)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, nBlows);
	hTarget = SkillsFindNext(ptGame, hUnit, hTarget->dwId, 4, 4);
	if (!hTarget)
		return FALSE;
	SkillsSetNodeScratchD(hSkill, hTarget->eType);
	SkillsSetNodeScratchE(hSkill, hTarget->dwId);
#line 2196
	SkillsSlowAnim(hUnit, (int)SkillsGetTypeParamTwo(SkillsGetNodeType((void *)hSkill)));
	return FALSE;
}

BOOL __fastcall SkillsFistOfTheHeavens(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	UNIT *hMissile;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	UnitAddAnimOverlay(hTarget, 158, 0);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = hUnit;
	tCreate.nX = (int)UnitGetX(hTarget);
	tCreate.nY = (int)UnitGetY(hTarget);
	tCreate.nLevel = nLevel;
	tCreate.eMissile = MISSILE_FISTOFTHEHEAVENSDELAY;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		MissileSetScratchFirst(hMissile, hTarget->eType);
		MissileSetScratchSecond(hMissile, hTarget->dwId);
	}
	return TRUE;
}

static SKILLCHART sgptSkillChart[NUM_PALADIN_SKILLS] =
{
	{ SkillsSacrificeStart, SkillsSacrifice, SKILLCHART_NOMISSILE },
	{ SkillsSmiteStart, SkillsUseHit, SKILLCHART_NOMISSILE },
	{ NULL, SkillsMight, SKILLCHART_NOMISSILE },
	{ NULL, SkillsPrayer, SKILLCHART_NOMISSILE },
	{ NULL, SkillsResistFire, SKILLCHART_NOMISSILE },
	{ NULL, NULL, MISSILE_HOLYBOLT },
	{ NULL, SkillsHolyFire, SKILLCHART_NOMISSILE },
	{ NULL, SkillsThorns, SKILLCHART_NOMISSILE },
	{ NULL, SkillsDefiance, SKILLCHART_NOMISSILE },
	{ NULL, SkillsResistCold, SKILLCHART_NOMISSILE },
	{ SkillsZealStart, SkillsZeal, SKILLCHART_NOMISSILE },
	{ SkillsChargeStart, SkillsCharge, SKILLCHART_NOMISSILE },
	{ NULL, SkillsBlessedAim, SKILLCHART_NOMISSILE },
	{ NULL, SkillsCleansing, SKILLCHART_NOMISSILE },
	{ NULL, SkillsResistLightning, SKILLCHART_NOMISSILE },
	{ SkillsVengeanceStart, SkillsUseHit, SKILLCHART_NOMISSILE },
	{ NULL, SkillsBlessedHammer, SKILLCHART_NOMISSILE },
	{ NULL, SkillsConcentration, SKILLCHART_NOMISSILE },
	{ NULL, SkillsHolyFreeze, SKILLCHART_NOMISSILE },
	{ NULL, SkillsVigor, SKILLCHART_NOMISSILE },
	{ SkillsConversionStart, SkillsConversion, SKILLCHART_NOMISSILE },
	{ SkillsHolyShieldStart, SkillsHolyShield, SKILLCHART_NOMISSILE },
	{ NULL, SkillsHolyShock, SKILLCHART_NOMISSILE },
	{ NULL, SkillsSanctuary, SKILLCHART_NOMISSILE },
	{ NULL, SkillsMeditation, SKILLCHART_NOMISSILE },
	{ NULL, SkillsFistOfTheHeavens, SKILLCHART_NOMISSILE },
	{ NULL, SkillsFanaticism, SKILLCHART_NOMISSILE },
	{ NULL, SkillsConviction, SKILLCHART_NOMISSILE },
	{ NULL, SkillsRedemption, SKILLCHART_NOMISSILE },
	{ NULL, SkillsSalvation, SKILLCHART_NOMISSILE },
};

BOOL __fastcall SkillsPalStart(GAME *ptGame, UNIT *hUnit, int nSkillId  , int nLevel)
{
#line 2326
	D2ASSERT(nSkillId >= SKILL_PALADIN_START);
#line 2327
	D2ASSERT(nSkillId - SKILL_PALADIN_START < NUM_PALADIN_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_PALADIN_START].pfnStart) {
#line 2334
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nSkillId - SKILL_PALADIN_START].pfnStart), "sgptSkillChart[ nSkillId - SKILL_PALADIN_START ].pfnStart");
		if (sgptSkillChart[nSkillId - SKILL_PALADIN_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(hUnit);
		else
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsPalUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	SKILLSTXT *ptSkillsTxt;
	MISSILESTXT *ptMissilesTxt;
	int nPalSkillId;

	nPalSkillId = nSkillId - SKILL_PALADIN_START;
#line 2354
	D2ASSERT(nPalSkillId >= 0);
#line 2355
	D2ASSERT(nPalSkillId < NUM_PALADIN_SKILLS);
	ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
	if (sgptSkillChart[nPalSkillId].pfnUse)
	{
#line 2360
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nPalSkillId].pfnUse), "sgptSkillChart[nPalSkillId].pfnUse");
		if (sgptSkillChart[nPalSkillId].pfnUse(ptGame, hUnit, nLevel)) {
			if (!sgptSkillChart[nPalSkillId].pfnStart && !ptSkillsTxt->Periodic)
				SkillsUseMana(hUnit);
		} else
			return FALSE;
	}
	if (sgptSkillChart[nPalSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptMissilesTxt = (MISSILESTXT *)MissileTblsGetMissile(sgptSkillChart[nPalSkillId].nMissile);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nPalSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptMissilesTxt->Qty);
		if (!sgptSkillChart[nPalSkillId].pfnStart)
			SkillsUseMana(hUnit);
	}
	return TRUE;
}

WORD __fastcall SkillsThornsHit(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	DAMAGE tDamage;
	DWORD dwValue;
	DWORD dwLevel;
	int nPercent;
	int i;

	dwValue = StatsGetTotalValue(hTarget, STAT_THORNS);
	dwLevel = dwValue & 65535;
	nPercent = 0;
	if (dwValue && dwLevel)
	{
		if (hTarget->eType == UNIT_MONSTER && hTarget->dwClassId == MONSTER_123)
		{
			if (hAttacker->eType != UNIT_PLAYER)
				nPercent = SkillsCalcParamOneByLevel(SKILL_IRONGOLEM, dwLevel);
			else
				nPercent = SkillsCalcParamThreeByLevel(SKILL_IRONGOLEM, dwLevel);
		}
		else
		{
			if (hAttacker->eType == UNIT_PLAYER)
				nPercent = SkillsCalcParamFiveByLevel(SKILL_THORNS, dwLevel);
			else
				nPercent = SkillsCalcParamThreeByLevel(SKILL_THORNS, dwLevel);
		}
	}
	if (!nPercent)
		return 0;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.dwHitClass = 141;
	tDamage.wFlags = 16385;
	tDamage.nPhysicalDamage = ptDamage->nPhysicalDamage * nPercent / 100;
	SUnitDmgApply(ptGame, hTarget, hAttacker, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hTarget, hAttacker, &tDamage);
	return tDamage.wFlags;
}
