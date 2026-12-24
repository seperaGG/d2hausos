#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\PLAYER\\PlrEval.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../MONSTER/MonsterAI.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/sunitproxy.h"

#define STATS_STRENGTH			0
#define STATS_ENERGY			1
#define STATS_DEXTERITY			2
#define STATS_VITALITY			3
#define STATS_STATPTS			4
#define STATS_NEWSKILLS			5
#define STATS_HITPOINTS			6
#define STATS_MAXHP				7
#define STATS_MANA				8
#define STATS_MAXMANA			9
#define STATS_STAMINA			10
#define STATS_MAXSTAMINA		11
#define STATS_LEVEL				12
#define STATS_EXPERIENCE		13
#define STATS_TOHIT				19
#define STATS_TOBLOCK			20
#define STATS_NEXTEXP			30
#define STATS_VELOCITYPERCENT	67
#define STATS_ATTACKRATE		68
#define STATS_OTHER_ANIMRATE	69

static const int sganActLevel[NUM_ACTS] = { 1, 15, 20, 26, 32 };

extern const int PLACEHOLDER_UnreferencedData_100a652c[7][2] = { { 30, 6 }, { 30, 36 }, { 30, 66 }, { 30, 96 }, { 30, 126 }, { 30, 221 }, { 30, 251 } };

typedef void (__fastcall *PFNEVENTLEVELUP)(DWORD wGameId, DWORD dwArg, WORD wClass, int nLevel);

typedef void (__fastcall *PFNGAMEUNITCALLBACK)(GAME *ptGame, UNIT *hUnit, void *pArg);

void __fastcall PlrEvalLevelUpEach(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall ITEMSModeUpdateCharms(GAME *ptGame, UNIT *hUnit, BOOL fChanged);

void __fastcall PlrEvalInit(GAME *ptGame, UNIT *hPlayer, BYTE bAct  )
{
	CHARSTATSTXT *ptCharStats;
	DWORD dwClass;
	int nLife;
	int nMana;
	int nStamina;
	int nLevels;
	int nExp;
	int nLevel;

	dwClass = hPlayer->dwClassId;
	ptCharStats = (CHARSTATSTXT *)DataTblsGetCharStats(dwClass);
	StatsUnitSetValue(hPlayer, STATS_STRENGTH, ptCharStats->str);
	StatsUnitSetValue(hPlayer, STATS_ENERGY, ptCharStats->Int);
	StatsUnitSetValue(hPlayer, STATS_DEXTERITY, ptCharStats->dex);
	StatsUnitSetValue(hPlayer, STATS_VITALITY, ptCharStats->vit);
	StatsUnitSetValue(hPlayer, STATS_TOHIT, 0);
	StatsUnitSetValue(hPlayer, STATS_TOBLOCK, 0);
	nLife = (ptCharStats->hpadd + ptCharStats->vit) << 8;
	StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nLife);
	StatsUnitSetValue(hPlayer, STATS_MAXHP, nLife);
	nMana = ptCharStats->Int << 8;
	StatsUnitSetValue(hPlayer, STATS_MANA, nMana);
	StatsUnitSetValue(hPlayer, STATS_MAXMANA, nMana);
	nStamina = ptCharStats->unobserved_034 << 8;
	StatsUnitSetValue(hPlayer, STATS_STAMINA, nStamina);
	StatsUnitSetValue(hPlayer, STATS_MAXSTAMINA, nStamina);
	StatsUnitSetValue(hPlayer, STATS_LEVEL, 1);
	StatsUnitSetValue(hPlayer, STATS_NEXTEXP, DataTblsGetExperience(dwClass, 1));
	StatsUnitSetValue(hPlayer, STATS_ATTACKRATE, 100);
	StatsUnitSetValue(hPlayer, STATS_VELOCITYPERCENT, 75);
	StatsUnitSetValue(hPlayer, STATS_OTHER_ANIMRATE, 100);
	if (bAct <= 0)
		return;
#line 88
	D2ASSERT(bAct < NUM_ACTS);
	nLevel = sganActLevel[bAct];
	if (nLevel <= 1)
		return;
	nLevels = nLevel - 1;
	do
	{
		nExp = StatsUnitGetBaseValue(hPlayer, STATS_NEXTEXP);
		nExp -= StatsUnitGetBaseValue(hPlayer, STATS_EXPERIENCE);

		SUnitDmgAwardExp(ptGame, hPlayer, NULL, StatsUnitGetBaseValue(hPlayer, STATS_LEVEL), nExp);
	} while (--nLevels);
}

extern BOOL __fastcall PlrEvalCanLearnSkill(UNIT *hPlayer, SKILLTYPEINFO *ptType, int nSkillId);
__inline BOOL __fastcall PlrEvalCanLearnSkill(UNIT *hPlayer, SKILLTYPEINFO *ptType, int nSkillId)
{
	if (!SkillsTestPrerequisites(hPlayer, ptType, nSkillId))
		return FALSE;
	return SkillsTestStatRequirements(hPlayer, (SKILLTYPEINFO *)ptType, nSkillId);
}

void __fastcall PlrEvalLevelUp(UNIT *hPlayer, GAME *ptGame)
{
	CHARSTATSTXT *ptCharStats;
	EVENTCALLBACKTABLE *ptTable;
	void **ppfnLevelUp;
	DWORD dwClass;
	int nOldLevel;
	int nNewLevel;
	int nLevelDiff;
	int nLife;
	int nStamina;
	int nMana;
	int nHitpoints;
	int nCurMana;
	int nCurStamina;

	dwClass = hPlayer->dwClassId;
	nOldLevel = StatsUnitGetBaseValue(hPlayer, STATS_LEVEL);
	nNewLevel = DataTblsGetLevelFromExperience(dwClass, StatsUnitGetValue(hPlayer, STATS_EXPERIENCE));
	StatsUnitSetValue(hPlayer, STATS_LEVEL, nNewLevel);
	StatsUnitSetValue(hPlayer, STATS_NEXTEXP, DataTblsGetExperience(dwClass, nNewLevel));
	nLevelDiff = nNewLevel - nOldLevel;
#line 196
	D2ASSERT(nLevelDiff > 0);
	ptCharStats = (CHARSTATSTXT *)DataTblsGetCharStats(dwClass);
	nLife = StatsUnitGetBaseValue(hPlayer, STATS_MAXHP) + (ptCharStats->LifePerLevel << 6);
	nStamina = StatsUnitGetBaseValue(hPlayer, STATS_MAXSTAMINA)
		+ (ptCharStats->StaminaPerLevel << 6);
	nMana = StatsUnitGetBaseValue(hPlayer, STATS_MAXMANA) + (ptCharStats->ManaPerLevel << 6);
	StatsUnitSetValue(hPlayer, STATS_MAXHP, nLife);
	StatsUnitSetValue(hPlayer, STATS_MAXSTAMINA, nStamina);
	StatsUnitSetValue(hPlayer, STATS_MAXMANA, nMana);
	nHitpoints = StatsUnitCalcMaxHp(hPlayer);
	nCurMana = StatsUnitCalcMaxMana(hPlayer);
	nCurStamina = StatsUnitCalcMaxStamina(hPlayer);
	StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nHitpoints);
	StatsUnitSetValue(hPlayer, STATS_MANA, nCurMana);
	StatsUnitSetValue(hPlayer, STATS_STAMINA, nCurStamina);
	StatsUnitAddValue(hPlayer, STATS_STATPTS, nLevelDiff * 5);
	StatsUnitAddValue(hPlayer, STATS_NEWSKILLS, nLevelDiff);
	SUnitProxyLevelUp(ptGame, hPlayer, nNewLevel);
	SUnitSetEvent(hPlayer, 2, hPlayer);
	SUnitForEachPlayer(ptGame, PlrEvalLevelUpEach, hPlayer);
	ITEMSModeUpdateCharms(ptGame, hPlayer, TRUE);
	if (ptEventCallbackTable && ptEventCallbackTable->pfnLevelUp)
		((PFNEVENTLEVELUP)ptEventCallbackTable->pfnLevelUp)(ptGame->wGameId, (DWORD)UnitGetPlayerName(hPlayer), (WORD)hPlayer->dwClassId, nNewLevel);
}

void __fastcall PlrEvalLevelUpEach(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	SCmdSendPlayerInfo(hUnit, (UNIT *)pArg);
}

BOOL __fastcall PlrEvalAddStatPoint(UNIT *hPlayer, int nStat)
{
	CHARSTATSTXT *ptCharStats;

	if (!StatsUnitGetValue(hPlayer, STATS_STATPTS))
		return TRUE;
	switch (nStat)
	{
	case STATS_STRENGTH:
		if (StatsUnitGetValue(hPlayer, STATS_STATPTS))
		{
			StatsUnitAddValue(hPlayer, STATS_STATPTS, -1);
			StatsUnitAddValue(hPlayer, STATS_STRENGTH, 1);
		}
		break;
	case STATS_ENERGY:
		if (StatsUnitGetValue(hPlayer, STATS_STATPTS))
		{
			ptCharStats = (CHARSTATSTXT *)DataTblsGetCharStats(hPlayer->dwClassId);
			StatsUnitAddValue(hPlayer, STATS_STATPTS, -1);
			StatsUnitAddValue(hPlayer, STATS_ENERGY, 1);
			StatsUnitAddValue(hPlayer, STATS_MANA, ptCharStats->ManaPerMagic << 6);
			StatsUnitAddValue(hPlayer, STATS_MAXMANA, ptCharStats->ManaPerMagic << 6);
		}
		break;
	case STATS_DEXTERITY:
		if (StatsUnitGetValue(hPlayer, STATS_STATPTS))
		{
			StatsUnitAddValue(hPlayer, STATS_STATPTS, -1);
			StatsUnitAddValue(hPlayer, STATS_DEXTERITY, 1);
		}
		break;
	case STATS_VITALITY:
		if (StatsUnitGetValue(hPlayer, STATS_STATPTS))
		{
			ptCharStats = (CHARSTATSTXT *)DataTblsGetCharStats(hPlayer->dwClassId);
			StatsUnitAddValue(hPlayer, STATS_STATPTS, -1);
			StatsUnitAddValue(hPlayer, STATS_VITALITY, 1);
			StatsUnitAddValue(hPlayer, STATS_MAXHP, ptCharStats->LifePerVitality << 6);
			StatsUnitAddValue(hPlayer, STATS_HITPOINTS, ptCharStats->LifePerVitality << 6);
			StatsUnitAddValue(hPlayer, STATS_MAXSTAMINA, ptCharStats->StaminaPerVitality << 6);
			StatsUnitAddValue(hPlayer, STATS_STAMINA, ptCharStats->StaminaPerVitality << 6);
		}
		break;
	default:
		return FALSE;
	}
	return TRUE;
}
