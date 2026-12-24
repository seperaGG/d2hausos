#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\UNIT\\SUnitDmg.cpp"
#include "D2Macros.h"
#include "../DEBUG/Debug.h"
#include "../GAME/Event.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterEval.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../MISSILES/MissMode.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrModes.h"
#include "../QUESTS/QUESTS.h"
#include "../SKILLS/SkillItem.h"
#include "../SKILLS/SkillNec.h"
#include "../SKILLS/SkilPal.h"
#include "SUnit.h"
#include "SUnitDmg.h"
#include "Party.h"
#include "../AI/AiGeneral.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillSor.h"
#include "../SKILLS/SkillDruid.h"
#include "../SKILLS/SkillAss.h"

#define UNIT_PLAYER			0
#define UNIT_OBJECT			2
#define UNIT_ITEM			4
#define PARTY_NONE			65535
#define STATS_NONE			-1
#define STATS_STRENGTH		0
#define STATS_LEVEL			12
#define STATS_EXPERIENCE	13
#define STATS_TOHIT			19
#define STATS_TOBLOCK		20
#define STATS_MINDAMAGE		21
#define STATS_MAXDAMAGE		22
#define STATS_SECONDARY_MINDAMAGE	23
#define STATS_SECONDARY_MAXDAMAGE	24
#define STATS_ITEM_MAXDAMAGE_PERCENT	17
#define STATS_ITEM_MINDAMAGE_PERCENT	18
#define STATS_LASTEXP		29
#define STATS_ARMORCLASS	31
#define STATS_ARMORCLASS_VS_MISSILE	32
#define STATS_ARMORCLASS_VS_HTH		33
#define STATS_FIREMINDAM	48
#define STATS_FIREMAXDAM	49
#define STATS_LIGHTMINDAM	50
#define STATS_LIGHTMAXDAM	51
#define STATS_MAGICMINDAM	52
#define STATS_MAGICMAXDAM	53
#define STATS_COLDMINDAM	54
#define STATS_COLDMAXDAM	55
#define STATS_COLDLENGTH	56
#define STATS_POISONMINDAM	57
#define STATS_POISONMAXDAM	58
#define STATS_POISONLENGTH	59
#define STATS_LIFEDRAINMINDAM	60
#define STATS_LIFEDRAINMAXDAM	61
#define STATS_MANADRAINMINDAM	62
#define STATS_MANADRAINMAXDAM	63
#define STATS_STAMDRAINMINDAM	64
#define STATS_STAMDRAINMAXDAM	65
#define STATS_STUNLENGTH	66
#define STATS_DEXTERITY		2
#define STATS_HITPOINTS		6
#define STATS_MANA			8
#define STATS_STAMINA		10
#define STATS_DAMAGEPERCENT	25
#define STATS_NORMAL_DAMAGE_REDUCTION	34
#define STATS_MAGIC_DAMAGE_REDUCTION	35
#define STATS_DAMAGERESIST	36
#define STATS_COLDRESIST	43
#define STATS_HPREGEN		74
#define STATS_ITEM_NORMALDAMAGE			111
#define STATS_ITEM_IGNORETARGETAC		115
#define STATS_ITEM_FRACTIONALTARGETAC	116
#define STATS_ITEM_PREVENTHEAL			117
#define STATS_ITEM_HALFFREEZEDURATION	118
#define STATS_ITEM_TOHIT_PERCENT		119
#define STATS_ITEM_DAMAGETARGETAC		120
#define STATS_ITEM_DEMONDAMAGE_PERCENT	121
#define STATS_ITEM_UNDEADDAMAGE_PERCENT	122
#define STATS_ITEM_DEMON_TOHIT			123
#define STATS_ITEM_UNDEAD_TOHIT			124
#define STATS_ITEM_DEADLYSTRIKE			141
#define STATS_ITEM_ABSORBFIRE_PERCENT	142
#define STATS_ITEM_ABSORBFIRE			143
#define STATS_ITEM_ABSORBLIGHT_PERCENT	144
#define STATS_ITEM_ABSORBLIGHT			145
#define STATS_ITEM_ABSORBMAGIC_PERCENT	146
#define STATS_ITEM_ABSORBMAGIC			147
#define STATS_ITEM_ABSORBCOLD_PERCENT	148
#define STATS_ITEM_ABSORBCOLD			149
#define STATS_ITEM_CANNOTBEFROZEN		153
#define UNIT_STATE_UNINTERRUPTABLE	54
#define STATE_1				1
#define STATE_2				2
#define STATE_A				10
#define STATE_B				11
#define STATE_E				14
#define STATE_10			16
#define STATE_15			21
#define STATE_1E			30
#define STATE_24			36
#define STATE_37			55
#define STATE_3A			58
#define STATE_40			64
#define STATE_41			65
#define STATE_42			66
#define STATE_44			68
#define STATE_49			73
#define STATE_58			88
#define STATE_5C			92
#define STATE_6B			107
#define STATE_73			115
#define STATE_83			131
#define STATE_85			133
#define STATE_93			147
#define STATE_97			151
#define EVENT_5A			90
#define PETTYPE_HIRELING	7
#define STATE_9B			155
#define SKILL_107			263
#define WEAPONCLASS_D		13
#define STATE_89			137
#define STAT_4A				74
#define STAT_43				67
#define STAT_44				68
#define STAT_45				69
#define OVERLAY_94			148
#define OVERLAY_97			151
#define OVERLAY_98			152
#define EVENT_C				12
#define EVENT_RUN_AI		2
#define EVENT_3				3
#define SKILL_41			65
#define SKILL_D				13
#define SKILL_12			18
#define SKILL_9				9
#define SKILL_1D			29
#define MONSTER_122			290
#define MONSTER_9C			156
#define MONSTER_D3			211
#define MONSTER_F2			242
#define MONSTER_F3			243
#define MONSTER_LAST		575
#define MONSTER_1B0			432
#define MONSTER_1B1			433
#define OBJECT_23B			571
#define OBJECT_23C			572
#define MONSTER_220			544
#define MONSTER_23A			570
#define MONTYPE_57			87
#define MONREGION_13		19
#define UNIT_MASK_PET		0x80000000
#define UNITFLAG0_8000		32768
#define UNITFLAG0_200		512
#define DAMAGE0_NOROLL		1
#define DAMAGE0_HELD		2
#define DAMAGE0_ANY			4096
#define DAMAGE0_20			32
#define DAMAGE0_NOLIFEDRAIN	4
#define DAMAGE0_NOMANADRAIN	8
#define DAMAGE0_NOSTAMDRAIN	16
#define DAMAGE0_TOMAGIC		64
#define STATS_BURNLENGTH	315
#define STATS_BURNMINDAM	316
#define STATS_BURNMAXDAM	317
#define ITEMTYPE_BLUNT		57
#define DAMAGE_HIT			1
#define DAMAGE_KILL			2
#define DAMAGE_GETHIT		4
#define DAMAGE_KNOCKBACK	8
#define DAMAGE_BLOCK		16
#define DAMAGE_40			64
#define DAMAGE_SKILLD		128
#define DAMAGE_SKILL12		256
#define DAMAGE_SKILL1D		512
#define DAMAGE_400			1024
#define DAMAGE_800			2048
#define DAMAGE_DOUBLED		8192
#define DAMAGE_NOINTERRUPT	16384
#define DAMAGE_DODGED		33664
#define DAMAGE_8000			32768
#define SKILLHIT_STOP		2

void __fastcall PlrEvalLevelUp(UNIT *hPlayer, GAME *ptGame);
void __fastcall SUnitDmgBurn(UNIT *hAttacker, UNIT *hTarget, int nDamage, int nLength);
static BOOL SUnitDmgNoGetHit(UNIT *hUnit, DAMAGE *ptDamage, DWORD dwHitClass);
int __fastcall SUnitDmgGetColdEffect(UNIT *hUnit);
void __fastcall PlayerPetsRemoveUnit(GAME *ptGame, UNIT *hPlayer, UNIT *hPet);
void __fastcall ArenaUnitKilled(GAME *ptGame, UNIT *hKiller, UNIT *hUnit);
void __fastcall SCmdSendUnitStatDelta(CLIENT *ptClient, UNIT *hUnit, WORD wStat, DWORD dwOld, DWORD dwNew);
void __fastcall MonsterAIHirelingLevelUp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel);
void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused);
void __fastcall SUnitDmgAddExp(GAME *ptGame, UNIT *hPlayer, int nLevel, int nMonLevel, int nExp);
void __fastcall SUnitDmgAwardHirelingExp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nMonLevel, int nExp);
int PartyCountLivingInLevel(GAME *ptGame, UNIT *hUnit);

static BYTE sgbDamagePick;

struct DAMAGERESISTCHART
{
 	int			nOffset;
 	int			nResistStat;
 	int			nMaxResistStat;
 	int			nReductionIndex;
 	int			nMin;
 	BOOL		bMonsterOnly;
 	char		szName[8];
 	DWORD		field_20;
};
typedef struct DAMAGERESISTCHART DAMAGERESISTCHART;

static const DAMAGERESISTCHART sgatResistChart[12] =
{
	{ 8, 36, -1,   1, 0, 0, "Dam",  1 },
	{ 16, 39, 40, 2, 0, 0, "Fire", 1 },
	{ 28, 41, 42, 2, 0, 0, "Ligt", 1 },
	{ 36, 43, 44, 2, 0, 0, "Cold", 1 },
	{ 32, 37, 38, 2, 0, 0, "Magc", 1 },
	{ 40, 45, 46, 0, 0, 0, "Pois", 0 },
	{ 56, -1,   -1,   2, 0, 1, "Life", 1 },
	{ 60, -1,   -1,   2, 0, 1, "Mana", 1 },
	{ 64, -1,   -1,   2, 0, 1, "Stam", 1 },
	{ 48, 43, 44, 0, 0, 0, "CLen", 0 },
	{ 52, 43, 44, 0, 0, 0, "FLen", 0 },
	{ 44, 110, -1,   0, 0, 0, "PLen", 0 },
}; extern const int PLACEHOLDER_UnreferencedData_6fd59a40[2] = { 12, 4 };

struct DURBODY
{
 	int			nLoc;
 	int			nChance;
};
typedef struct DURBODY DURBODY;

static DURBODY sgatDurBodyTbl[7] =
{
	{ 1, 3 }, { 3, 2 }, { 4, 2 }, { 5, 2 }, { 8, 4 }, { 9, 4 }, { 10, 3 },
};
static DWORD snDurBodyTblSize = 7;
static int sganNoWearSkills[4] = { 97, 1, 255, 270 };
static DWORD sgnNoWearSkills = 4;

struct DAMAGEPICK
{
 	int			nDamage;
 	DWORD		dwFlag;
};
typedef struct DAMAGEPICK DAMAGEPICK;

struct PARTYEXP
{
 	DWORD		dwLevelId;
 	UNIT		*hPlayer;
 	int			nExp;
 	int			nLevelSum;
 	int			nMonLevel;
};
typedef struct PARTYEXP PARTYEXP;

BOOL __fastcall SUnitDmgSetFlag(DAMAGE *ptDamage, DWORD dwFlag)
{
	if (ptDamage->dwHitClass & 240)
		return FALSE;
	ptDamage->dwHitClass |= dwFlag;
	return TRUE;
}

static int SUnitDmgRollAdd(UNIT *hUnit, int nMin, int nMax, int nMinPercent, int nMaxPercent, int nAdd)
{
	int nTemp;
	int nRange;
	int nRoll;
	int nDamage;

	if (!nMax)
		return nAdd;
	if (nMax < nMin)
	{
		nTemp = nMin;
		nMin = nMax;
		nMax = nTemp;
	}
	nMin += nMin * nMinPercent / 100;
	nMax += nMax * nMaxPercent / 100;
	nRange = nMax - nMin;
	if (nRange)
		nRoll = (int)SeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	nDamage = nMin + nRoll + nAdd;
	if (nDamage < 0)
		nDamage = 0;
	return nDamage;
}

int __fastcall SUnitDmgRollDamage(UNIT *hUnit, BOOL fOwnDamage, int nMin, int nMax, int nPercent, int nAdd)
{
	UNIT *hWeapon;
	int nMinPercent;
	int nMaxPercent;
	int nBonus;
	int nDamage;

	hWeapon = (UNIT *)UnitGetActiveWeapon(hUnit, 0);
	if (fOwnDamage)
	{
		if (hWeapon)
		{
			if (INVENTORYTestCanEquipSlot(hUnit, hUnit->ptInventory) == 2)
			{
				nMin = StatsUnitGetValue(hUnit, STATS_SECONDARY_MINDAMAGE);
				nMax = StatsUnitGetValue(hUnit, STATS_SECONDARY_MAXDAMAGE);
			}
			else
			{
				nMin = StatsUnitGetValue(hUnit, STATS_MINDAMAGE);
				nMax = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE);
			}
		}
		else
		{
			nMin = StatsUnitGetValue(hUnit, STATS_MINDAMAGE);
			if (nMin <= 0)
				nMin = 1;
			nMax = StatsUnitGetValue(hUnit, STATS_MAXDAMAGE);
			if (nMax <= 1)
				nMax = 2;
		}
		nMin <<= 8;
		nMax <<= 8;
	}
	if (nMin < 1)
		nMin = 256;
	if (nMax <= nMin)
		nMax = nMin + 256;
	nPercent += StatsUnitGetValue(hUnit, STATS_DAMAGEPERCENT);
	nMinPercent = StatsUnitGetValue(hUnit, STATS_ITEM_MINDAMAGE_PERCENT);
	nMaxPercent = StatsUnitGetValue(hUnit, STATS_ITEM_MAXDAMAGE_PERCENT);
	if (hWeapon)
	{
		int nSkill;

		nBonus = ITEMSGetTypeStrBonus(hWeapon);
		if (nBonus)
			nPercent += StatsUnitGetValue(hUnit, STATS_STRENGTH) * nBonus / 100;
		nBonus = ITEMSGetTypeDexBonus(hWeapon);
		if (nBonus)
			nPercent += StatsUnitGetValue(hUnit, STATS_DEXTERITY) * nBonus / 100;
		nSkill = 0;
		nPercent += SkillsGetItemSkillValueAny(hUnit, 0, hWeapon, &nSkill, 0, 0);
	}
	else
		nPercent += StatsUnitGetValue(hUnit, STATS_STRENGTH);
	nMinPercent += nPercent;
	nMaxPercent += nPercent;
	nDamage = SUnitDmgRollAdd(hUnit, nMin, nMax, nMinPercent, nMaxPercent, nAdd);
	return (int)(StatsGetTotalValue(hUnit, STATS_ITEM_NORMALDAMAGE) << 8) + nDamage;
}

static int SUnitDmgRollStat(UNIT *hUnit, int nAdd, int nMaxStat, int nMinStat)
{
	int nMin;
	int nMax;

	nMax = (int)((DWORD)StatsUnitGetValue(hUnit, nMaxStat) << 8);
	nMin = (int)((DWORD)StatsUnitGetValue(hUnit, nMinStat) << 8);
	return SUnitDmgRollAdd(hUnit, nMin, nMax, 0, 0, nAdd);
}

static __inline int SUnitDmgColdResist(UNIT *hAttacker, int nResist)
{
	int nPercent;
	DWORD eType = hAttacker->eType;

	if (nResist > 0 && (eType == UNIT_PLAYER || eType == UNIT_MONSTER) && StatsGetState(hAttacker, STATE_49) && nResist < 100)
	{
		nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(hAttacker, (SKILL *)SkillsFindByKey(hAttacker, SKILL_41, -1), 1), SKILL_41);
		nResist -= nPercent * nResist / 100;
	}
	return nResist;
}

static __inline void SUnitDmgAbsorb(UNIT *hTarget, int nPercentStat, int nFlatStat, DAMAGE *ptDamage, int *pnDamage)
{
	int nPercent;
	int nFlat;

	nPercent = StatsGetTotalValue(hTarget, nPercentStat);
	if (nPercent)
	{
		nPercent = *pnDamage * nPercent / 100;
		ptDamage->nAbsorbLife += nPercent;
		*pnDamage -= nPercent;
	}
	nFlat = StatsGetTotalValue(hTarget, nFlatStat);
	if (nFlat)
	{
		nFlat <<= 8;
		if (nFlat >= *pnDamage)
			nFlat = *pnDamage;
		ptDamage->nAbsorbLife += nFlat;
		*pnDamage -= nFlat;
	}
}

static __inline BOOL SUnitDmgHasResistPenalty(UNIT *hTarget)
{
	return hTarget->eType == UNIT_PLAYER || MonsterGetDexDamageKind(hTarget);
}

void __fastcall SUnitDmgResist(UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	const DAMAGERESISTCHART *pctChart;
	int nReductionSize;
	int anReduction[3];
	int nNormalReduction;
	int nMagicReduction;
	BOOL bMonster;
	int *pnValue;
	int nReduce;
	int nResist;
	int nOld;
	int nNew;
	int nPrev;
	int i;
	GAME *ptGame;
	MONDIFFICULTYTXT *ptDifficulty;

	nNormalReduction = (DWORD)StatsUnitGetValue(hTarget, STATS_NORMAL_DAMAGE_REDUCTION) << 8;
	nMagicReduction = (DWORD)StatsUnitGetValue(hTarget, STATS_MAGIC_DAMAGE_REDUCTION) << 8;
	if (StatsGetTotalValue(hTarget, STATS_ITEM_CANNOTBEFROZEN))
	{
		ptDamage->nColdLength = 0;
		ptDamage->nFreezeLength = 0;
	}
	else if (StatsGetTotalValue(hTarget, STATS_ITEM_HALFFREEZEDURATION))
	{
		ptDamage->nColdLength /= 2;
		ptDamage->nFreezeLength /= 2;
	}
	if (StatsGetState(hTarget, STATE_85))
		ptDamage->nPoisonLength = 0;
	if (StatsGetState(hTarget, STATE_83))
		ptDamage->nBurnLength = 0;

	nReductionSize = 3;
	anReduction[0] = 0;
	anReduction[1] = nNormalReduction;
	anReduction[2] = nMagicReduction;
	bMonster = hAttacker->eType == UNIT_MONSTER;
	for (i = 0, pctChart = sgatResistChart; i < 12; i++, pctChart++)
	{
		if (!bMonster && pctChart->bMonsterOnly)
			continue;
		{
		int nResistStat;
		int nMaxResistStat;

		pnValue = (int *)((BYTE *)ptDamage + pctChart->nOffset);
		if (!*pnValue)
			continue;
#line 1027
		D2ASSERT(pctChart->nReductionIndex < nReductionSize && pctChart->nReductionIndex >= 0);
		nReduce = anReduction[pctChart->nReductionIndex];
		nMaxResistStat = pctChart->nMaxResistStat;
		nResistStat = pctChart->nResistStat;
		if (nResistStat == STATS_NONE)
			nResist = 0;
		else
		{
			nResist = StatsUnitGetValue(hTarget, nResistStat);
			if (nResistStat == STATS_COLDRESIST)
				nResist = SUnitDmgColdResist(hAttacker, nResist);
		}
		if (nResistStat != STATS_DAMAGERESIST && SUnitDmgHasResistPenalty(hTarget))
		{
			ptGame = SUnitGetGame(hTarget);
			ptDifficulty = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
			if (ptGame->fExpansion)
				nResist += ptDifficulty->ResistPenalty;
			else
			{
				switch (ptGame->bDifficultyLevel)
				{
				case 1:
					nResist -= 20;
					break;
				case 2:
					nResist -= 50;
					break;
				}
			}
		}
		if (nResist && (hTarget->eType != UNIT_MONSTER || MonsterGetDexDamageKind(hTarget)))
		{
			if (nMaxResistStat == STATS_NONE)
				nMaxResistStat = 75;
			else
				nMaxResistStat = StatsUnitGetValue(hTarget, nMaxResistStat);
			nMaxResistStat += 75;
			if (nMaxResistStat >= 95)
				nMaxResistStat = 95;
			if (nResist > nMaxResistStat)
				nResist = nMaxResistStat;
		}
		nOld = *pnValue;
		nNew = *pnValue;
		if (nNew)
		{
			do
			{
				nNew = *pnValue;
				if (nResist)
					nNew = (100 - nResist) * nNew / 100;
				if (nNew > 0)
				{
					nNew -= nReduce;
					if (nNew < pctChart->nMin)
						nNew = pctChart->nMin;
				}
			} while (0);
		}
		DebugResist(SUnitGetGame(hAttacker), hAttacker, hTarget, nOld, nResist, nReduce, nNew, pctChart->szName, pctChart->field_20);
		*pnValue = nNew;
		}
	}

	nPrev = ptDamage->nFireDamage;
	SUnitDmgAbsorb(hTarget, STATS_ITEM_ABSORBFIRE_PERCENT, STATS_ITEM_ABSORBFIRE, ptDamage, &ptDamage->nFireDamage);
	DebugUnitValue(SUnitGetGame(hAttacker), hAttacker, hTarget, nPrev - ptDamage->nFireDamage, (DWORD)"fire");
	nPrev = ptDamage->nLightningDamage;
	SUnitDmgAbsorb(hTarget, STATS_ITEM_ABSORBLIGHT_PERCENT, STATS_ITEM_ABSORBLIGHT, ptDamage, &ptDamage->nLightningDamage);
	DebugUnitValue(SUnitGetGame(hAttacker), hAttacker, hTarget, nPrev - ptDamage->nLightningDamage, (DWORD)"ltng");
	nPrev = ptDamage->nColdDamage;
	SUnitDmgAbsorb(hTarget, STATS_ITEM_ABSORBCOLD_PERCENT, STATS_ITEM_ABSORBCOLD, ptDamage, &ptDamage->nColdDamage);
	DebugUnitValue(SUnitGetGame(hAttacker), hAttacker, hTarget, nPrev - ptDamage->nColdDamage, (DWORD)"cold");
	nPrev = ptDamage->nMagicDamage;
	SUnitDmgAbsorb(hTarget, STATS_ITEM_ABSORBMAGIC_PERCENT, STATS_ITEM_ABSORBMAGIC, ptDamage, &ptDamage->nMagicDamage);
	DebugUnitValue(SUnitGetGame(hAttacker), hAttacker, hTarget, nPrev - ptDamage->nMagicDamage, (DWORD)"magic");

	if (StatsGetState(hTarget, STATE_E))
		SkillsBoneArmorAbsorb(hTarget, ptDamage);
	if (StatsGetState(hTarget, STATE_97))
		SkillsCycloneArmorAbsorb(hTarget, ptDamage);
	ptDamage->nTotalDamage = ptDamage->nPhysicalDamage + ptDamage->nFireDamage + ptDamage->nPoisonDamage
		+ ptDamage->nColdDamage
		+ ptDamage->nMagicDamage + ptDamage->nLightningDamage;
	if (hAttacker->eType == UNIT_MONSTER)
		ptDamage->nTotalDamage += ptDamage->nLifeDrain;
	if (hAttacker && hTarget && hAttacker != hTarget)
	{
		if (hTarget->eType == UNIT_PLAYER && (hAttacker->eType == UNIT_PLAYER || (hAttacker->dwFlags0 & UNIT_MASK_PET)))
		{
			ptDamage->nTotalDamage /= 2;
			ptDamage->nPoisonDamage /= 2;
			ptDamage->nBurnDamage /= 2;
		}
		if (hTarget->eType == UNIT_MONSTER && hAttacker->eType == UNIT_MONSTER && (hAttacker->dwFlags0 & UNITFLAG0_200) && MonsterRegionUnitIsBoss(0, hTarget))
		{
			ptGame = SUnitGetGame(hTarget);
			if (ptGame)
			{
				ptDifficulty = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
				if (ptDifficulty)
					ptDamage->nTotalDamage = ptDifficulty->HireableBossDamagePercent * ptDamage->nTotalDamage / 100;
			}
		}
		if (hAttacker->eType == UNIT_MONSTER && (hTarget->dwFlags0 & UNIT_MASK_PET))
		{
			switch (hAttacker->dwClassId)
			{
			case MONSTER_9C:
			case MONSTER_D3:
			case MONSTER_F2:
			case MONSTER_F3:
				if (hTarget->dwFlags0 & UNITFLAG0_200)
				{
					ptDamage->nTotalDamage *= 2;
					ptDamage->nPoisonDamage *= 2;
				}
				else
				{
					ptDamage->nTotalDamage *= 7;
					ptDamage->nPoisonDamage *= 7;
				}
				break;
			case MONSTER_220:
				if (hTarget->dwFlags0 & UNITFLAG0_200)
				{
					ptDamage->nTotalDamage *= 2;
					ptDamage->nPoisonDamage *= 2;
				}
				else
				{
					ptDamage->nTotalDamage *= 4;
					ptDamage->nPoisonDamage *= 4;
				}
				break;
			}
		}
	}
	if (StatsGetState(hTarget, STATE_1E))
		SkillsEnergyShieldAbsorb(hAttacker, hTarget, ptDamage);
}

static __inline void SUnitDmgStartPoison(UNIT *hAttacker, UNIT *hTarget, int nDamage, int nLength)
{
	if (nLength > 0)
		SUnitDmgPoison(hAttacker, hTarget, nDamage, nLength);
}

static __inline void SUnitDmgStartBurn(UNIT *hAttacker, UNIT *hTarget, int nDamage, int nLength)
{
	if (nLength > 0)
		SUnitDmgBurn(hAttacker, hTarget, nDamage, nLength);
}

static __inline void SUnitDmgAddLife(UNIT *hTarget, int nAmount)
{
	int nMax;
	int nValue;

	if (nAmount > 0 && !SUnitIsDead(hTarget) && !StatsGetState(hTarget, 92))
	{
		nMax = StatsUnitCalcMaxHp(hTarget);
		nValue = (DWORD)StatsUnitGetValue(hTarget, STATS_HITPOINTS) + nAmount;
		if (nValue >= nMax)
			nValue = nMax;
		StatsUnitSetValue(hTarget, STATS_HITPOINTS, nValue);
	}
}

static __inline void SUnitDmgDrainLife(UNIT *hTarget, int nDamage)
{
	int nValue;

	if (hTarget->eType == UNIT_MONSTER && hTarget->dwClassId == MONSTER_122)
		nDamage = SkillsBloodGolemShare(hTarget, nDamage);
	if (nDamage > 0)
	{
		nValue = (DWORD)StatsUnitGetValue(hTarget, STATS_HITPOINTS) - nDamage;
		if (nValue < 256)
			nValue = 0;
		StatsUnitSetValue(hTarget, STATS_HITPOINTS, nValue);
	}
}

static __inline void SUnitDmgDrainMana(UNIT *hTarget, int nAmount)
{
	int nValue;

	if (nAmount > 0)
	{
		nValue = (DWORD)StatsUnitGetValue(hTarget, STATS_MANA) - nAmount;
		if (nValue < 256)
			nValue = 0;
		StatsUnitSetValue(hTarget, STATS_MANA, nValue);
	}
}

static __inline void SUnitDmgDrainStamina(UNIT *hTarget, int nAmount)
{
	int nValue;

	if (nAmount > 0)
	{
		nValue = (DWORD)StatsUnitGetValue(hTarget, STATS_STAMINA) - nAmount;
		if (nValue < 0 || nValue < 256)
			nValue = 0;
		StatsUnitSetValue(hTarget, STATS_STAMINA, nValue);
	}
}

static __inline void SUnitDmgStun(UNIT *hAttacker, UNIT *hTarget, int nLength)
{
	GAME *ptUnitGame;
	int nEnd;

	if (hTarget->eType == UNIT_MONSTER)
	{
		if (MonsterUniqueIsCounted(((MONSTERDATA *)hTarget->uTypeData)->ptUnique) && SeedRand(&hAttacker->tSeed, 100) < 90)
			return;
		switch (hTarget->dwClassId)
		{
		case MONSTER_9C:
		case MONSTER_D3:
		case MONSTER_F2:
		case MONSTER_F3:
		case MONSTER_220:
		case MONSTER_23A:
			return;
		}
		if (!((MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId))->nVelocity)
			return;
	}
	if (nLength > 0)
	{
		void *ptStunList;
		if (nLength > 250)
			nLength = 250;
		ptStunList = (void *)StatsFindListByState(hTarget, STATE_15);
		ptUnitGame = SUnitGetGame(hAttacker);
		nEnd = ptUnitGame->nFrame + nLength;
		if (!(ptStunList))
		{
			ptStunList = (void *)StatsAllocList(ptUnitGame->pMemPool, 2, nEnd, hAttacker->eType, hAttacker->dwId);
			EventAdd(ptUnitGame, hTarget, EVENT_C, nEnd);
			StatsSetListState(ptStunList, STATE_15);
			StatsSetListRemoveCallback(ptStunList, SkillsStateRemove);
			StatsUnitLinkList(hTarget, ptStunList);
			StatsUnitSetActiveStateBit(hTarget, STATE_15, 1);
		}
		else
		{
			StatsSetListEndFrameSecond(ptStunList, nEnd);
			EventAdd(ptUnitGame, hTarget, EVENT_C, nEnd);
		}
	}
}

static __inline void SUnitDmgFreeze(UNIT *hAttacker, UNIT *hTarget, int nFreeze)
{
	MONDIFFICULTYTXT *ptDifficultyLevel;
	void *ptStatList;
	GAME *ptUnitGame;
	int nValue;
	int nEnd;

	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		SUnitDmgChill(hAttacker, hTarget, nFreeze);
		return;
	case UNIT_MONSTER:
		if (StatsGetState(hTarget, UNIT_STATE_UNINTERRUPTABLE))
			return;
		if (MonsterRegionUnitIsBoss((MONSTATS *)MonsterTblsGetStats(hTarget->dwClassId), hTarget) || MonsterUniqueIsCounted(((MONSTERDATA *)hTarget->uTypeData)->ptUnique))
		{
			SUnitDmgChill(hAttacker, hTarget, nFreeze);
			return;
		}
		if (MonsterGetDexDamageKind(hTarget))
		{
			SUnitDmgChill(hAttacker, hTarget, nFreeze);
			return;
		}
		break;
	}
	ptStatList = (void *)StatsFindListByState(hTarget, STATE_1);
	ptUnitGame = SUnitGetGame(hAttacker);
	if (!SUnitDmgGetColdEffect(hTarget))
		return;
	if (hTarget->eType == UNIT_MONSTER)
	{
		ptDifficultyLevel = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptUnitGame->bDifficultyLevel);
#line 568
		D2ASSERT(ptDifficultyLevel->nMonsterFreezeDivisor);
		nFreeze /= ptDifficultyLevel->nMonsterFreezeDivisor;
	}
	nEnd = nFreeze + ptUnitGame->nFrame;
	if (!ptStatList)
	{
		StatsUnitSetActiveStateBit(hTarget, STATE_1, 1);
		ptStatList = (void *)StatsAllocList(ptUnitGame->pMemPool, 2, nEnd, hAttacker->eType, hAttacker->dwId);
		StatsSetListState(ptStatList, STATE_1);
		StatsSetListRemoveCallback(ptStatList, SkillsStateRemove);
		StatsUnitLinkList(hTarget, ptStatList);
	}
	else
	{
		nValue = StatsGetGlobalListEndFrame(ptStatList);
		if (nValue < nEnd)
			StatsSetListEndFrameSecond(ptStatList, nEnd);
		else
			nEnd = nValue;
	}
	EventAdd(ptUnitGame, hTarget, EVENT_C, nEnd);
#line 599
	D2WARN(UnitGetType (hTarget) == UNIT_MONSTER);
	EventRemoveByType(ptUnitGame, hTarget, EVENT_RUN_AI);
	EventAdd(ptUnitGame, hTarget, EVENT_RUN_AI, nFreeze + ptUnitGame->nFrame + 1);
}

void __fastcall SUnitDmgApply(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget  , BOOL bResist, DAMAGE *ptDamage)
{
	DWORD eTargetType;
	DWORD eAttackerType;
	int nLifeBefore;

	if (!SUnitIsHostile(ptGame, hAttacker, hTarget) && !(ptDamage->dwFlags0 & DAMAGE0_ANY))
	{
		ptDamage->wFlags &= ~(DAMAGE_HIT | DAMAGE_KILL);
		return;
	}
	eAttackerType = hAttacker->eType;
	eTargetType = hTarget->eType;
	if (eTargetType == UNIT_MONSTER && !((MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId))->bKillable)
		return;
	if (DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hTarget)))
	{
		DAMAGE *ptTownDamage = ptDamage;
		ptTownDamage->wFlags &= ~DAMAGE_KILL;
		return;
	}
	if (SUnitIsDead(hTarget))
		return;
	nLifeBefore = StatsUnitGetValue(hTarget, STATS_HITPOINTS);
	UnitSetSecondLinkedUnit(hTarget, hAttacker);
	if (eAttackerType == UNIT_MONSTER && (ptDamage->wFlags & DAMAGE_HIT))
		MonsterUniqueOnHit(ptGame, hAttacker);
	if (bResist)
		SUnitDmgResist(hAttacker, hTarget, ptDamage);

	SUnitDmgAddLife(hTarget, ptDamage->nAbsorbLife);
	SUnitDmgDrainLife(hTarget, ptDamage->nTotalDamage);
	SUnitDmgDrainMana(hTarget, ptDamage->nManaDrain);
	SUnitDmgDrainStamina(hTarget, ptDamage->nStaminaDrain);

	if (ptDamage->nStunLength > 0)
		SUnitDmgStun(hAttacker, hTarget, ptDamage->nStunLength);
	if (ptDamage->nColdLength > 0)
		SUnitDmgChill(hAttacker, hTarget, ptDamage->nColdLength);

	if (ptDamage->nFreezeLength > 0)
		SUnitDmgFreeze(hAttacker, hTarget, ptDamage->nFreezeLength);
	SUnitDmgStartPoison(hAttacker, hTarget, ptDamage->nPoisonDamage, ptDamage->nPoisonLength);
	SUnitDmgStartBurn(hAttacker, hTarget, ptDamage->nBurnDamage, ptDamage->nBurnLength);

	if (StatsUnitGetValue(hTarget, STATS_HITPOINTS) > 0)
	{
		ptDamage->wFlags &= ~DAMAGE_KILL;
		if (ptDamage->nTotalDamage && eTargetType == UNIT_MONSTER)
		{
			if (StatsUnitGetValue(hTarget, STATS_HPREGEN))
			{
				EventRemoveByType(ptGame, hTarget, EVENT_3);
				EventAdd(ptGame, hTarget, EVENT_3, ptGame->nFrame + 1);
			}
			SkillsAssRemoveHitState(hTarget);
		}
	}
	else
		ptDamage->wFlags |= DAMAGE_KILL;
	SUnitDmgLeech(hAttacker, hTarget, nLifeBefore, ptDamage);
	if (eAttackerType == UNIT_OBJECT)
		return;
	if (ptDamage->wFlags & DAMAGE_HIT)
		SkillsItemApplyPassiveMods(ptGame, hAttacker, hTarget, 3, ptDamage, 0, !bResist);
	if (ptDamage->wFlags & DAMAGE_KILL)
		SkillsItemApplyPassiveMods(ptGame, hAttacker, hTarget, 5, NULL, 0, !bResist);
}

void __fastcall SUnitDmgPoison(UNIT *hAttacker, UNIT *hTarget, int nDamage, int nLength)
{
	STATLIST *ptStatList;
	GAME *ptGame;
	int nEnd;

	if (!nLength || !nDamage)
		return;
	ptStatList = (STATLIST *)StatsFindListByState(hTarget, STATE_2);
	ptGame = SUnitGetGame(hAttacker);
	if (hTarget->eType == UNIT_MONSTER)
	{
		EventRemoveByType(ptGame, hTarget, EVENT_3);
		EventAdd(ptGame, hTarget, EVENT_3, ptGame->nFrame + 1);
	}
	nEnd = ptGame->nFrame + nLength;
	if (!ptStatList)
	{
		StatsUnitSetActiveStateBit(hTarget, STATE_2, 1);
		ptStatList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hAttacker->eType, hAttacker->dwId);
		EventAdd(ptGame, hTarget, EVENT_C, nEnd);
		StatsListSetValueA(ptStatList, STAT_4A, -nDamage);
		StatsSetListState(ptStatList, STATE_2);
		StatsSetListRemoveCallback(ptStatList, SkillsStateRemove);
		StatsUnitLinkList(hTarget, ptStatList);
		return;
	}
	if (-(int)StatsListGetValueA(ptStatList, STAT_4A) > nDamage)
		return;
	StatsSetListEndFrame(ptStatList, nEnd);
	EventAdd(ptGame, hTarget, EVENT_C, nEnd);
	StatsListSetValueB(ptStatList, STAT_4A, -nDamage);
}

void __fastcall SUnitDmgBurn(UNIT *hAttacker, UNIT *hTarget, int nDamage, int nLength)
{
	STATLIST *ptStatList;
	GAME *ptGame;
	int nEnd;

	if (!nLength)
		return;
	ptStatList = (STATLIST *)StatsFindListByState(hTarget, STATE_73);
	ptGame = SUnitGetGame(hAttacker);
	if (hTarget->eType == UNIT_MONSTER)
	{
		EventRemoveByType(ptGame, hTarget, EVENT_3);
		EventAdd(ptGame, hTarget, EVENT_3, ptGame->nFrame + 1);
	}
	nEnd = ptGame->nFrame + nLength;
	if (!ptStatList)
	{
		StatsUnitSetActiveStateBit(hTarget, STATE_73, 1);
		ptStatList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hAttacker->eType, hAttacker->dwId);
		EventAdd(ptGame, hTarget, EVENT_C, nEnd);
		StatsListSetValueA(ptStatList, STAT_4A, -nDamage);
		StatsSetListState(ptStatList, STATE_73);
		StatsSetListRemoveCallback(ptStatList, SkillsStateRemove);
		StatsUnitLinkList(hTarget, ptStatList);
		return;
	}
	if (-(int)StatsListGetValueA(ptStatList, STAT_4A) > nDamage)
		return;
	StatsSetListEndFrame(ptStatList, nEnd);
	EventAdd(ptGame, hTarget, EVENT_C, nEnd);
	StatsListSetValueB(ptStatList, STAT_4A, -nDamage);
}

int __fastcall SUnitDmgGetColdEffect(UNIT *hUnit)
{
	if (hUnit->eType == UNIT_MONSTER)
		return ((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->ColdEffect;
	return 50;
}

void __fastcall SUnitDmgChill(UNIT *hAttacker, UNIT *hTarget, int nLength)
{
	MONDIFFICULTYTXT *ptDifficultyLevel;
	STATLIST *ptStatList;
	GAME *ptGame;
	int nEnd;
	int nEffect;

	ptStatList = (STATLIST *)StatsFindListByState(hTarget, STATE_B);
	ptGame = SUnitGetGame(hAttacker);
	nEffect = SUnitDmgGetColdEffect(hTarget);
	if (!nEffect)
		return;
	if (hTarget->eType == UNIT_MONSTER)
	{
		ptDifficultyLevel = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
#line 479
		D2ASSERT(ptDifficultyLevel->nMonsterColdDivisor);
		nLength /= ptDifficultyLevel->nMonsterColdDivisor;
	}
	if (nLength <= 1)
		nLength = 1;
	nEnd = ptGame->nFrame + nLength;
	if (!ptStatList)
	{
		StatsUnitSetActiveStateBit(hTarget, STATE_B, 1);
		ptStatList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hAttacker->eType, hAttacker->dwId);
		EventAdd(ptGame, hTarget, EVENT_C, nEnd);
		StatsSetListState(ptStatList, STATE_B);
		StatsSetListRemoveCallback(ptStatList, SkillsHolyFreezeEnd);   /* FIT: names SkillsHolyFreezeEnd, the right function is SUnitDmgChillEnd */
		StatsUnitLinkList(hTarget, ptStatList);
		StatsListSetValueA(ptStatList, STAT_43, -nEffect);
		StatsListSetValueA(ptStatList, STAT_44, -nEffect);
		StatsListSetValueA(ptStatList, STAT_45, -nEffect);
		UnitUpdateAnimRate(hTarget);
	}
	else if ((int)StatsGetGlobalListEndFrame((STATS_STRUCT *)ptStatList) < nEnd)
	{
		StatsSetListEndFrameSecond(ptStatList, nEnd);
		EventAdd(ptGame, hTarget, EVENT_C, nEnd);
	}
	if (SeedRand(&hTarget->tSeed, 100) < 20 && hTarget->eType == UNIT_MONSTER && !((MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId))->bDeadCollision)
		StatsUnitSetActiveStateBit(hTarget, STATE_6B, 1);
	else
		StatsUnitSetActiveStateBit(hTarget, STATE_6B, 0);
}

static BOOL SUnitDmgCanStealFrom(UNIT *hUnit)
{
	if (hUnit->eType == UNIT_MONSTER)
		return ((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->CanStealFrom;
	return TRUE;
}

void __fastcall SUnitDmgLeech(UNIT *hAttacker, UNIT *hTarget, int nLife, DAMAGE *ptDamage)
{
	MONDIFFICULTYTXT *ptDifficultyLevel;
	GAME *ptGame;
	int nMana;
	int nStamina;
	int nLeech;
	int nMax;
	int nValue;
	int nDamage;

	if (!SUnitDmgCanStealFrom(hTarget))
		return;
	if (hTarget->eType == UNIT_MONSTER)
	{
		ptGame = SUnitGetGame(hAttacker);
		ptDifficultyLevel = (MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel);
#line 1171
		D2ASSERT(ptDifficultyLevel->nMonsterColdDivisor);
		ptDamage->nLifeDrain /= ptDifficultyLevel->LifeStealDivisor;
		ptDamage->nManaDrain /= ptDifficultyLevel->ManaStealDivisor;
	}
	switch (hAttacker->eType)
	{
	case UNIT_PLAYER:
		nDamage = ptDamage->nPhysicalDamage < nLife ? ptDamage->nPhysicalDamage : nLife;
		if (nDamage <= 0)
			return;
		if (ptDamage->nManaDrain)
		{
			nLeech = ptDamage->nManaDrain * nDamage / 100;
			if (nLeech > 0)
			{
				nMax = StatsUnitCalcMaxMana(hAttacker);
				nValue = (DWORD)StatsUnitGetValue(hAttacker, STATS_MANA) + nLeech;
				if (nValue >= nMax)
					nValue = nMax;
				StatsUnitSetValue(hAttacker, STATS_MANA, nValue);
			}
			UnitAddAnimOverlay(hAttacker, OVERLAY_98, 0);
		}
		if (ptDamage->nLifeDrain)
		{
			nLeech = ptDamage->nLifeDrain * nDamage / 100;
			if (nLeech > 0 && !SUnitIsDead(hAttacker) && !StatsGetState(hAttacker, 92))
			{
				nMax = StatsUnitCalcMaxHp(hAttacker);
				nValue = (DWORD)StatsUnitGetValue(hAttacker, STATS_HITPOINTS) + nLeech;
				if (nValue >= nMax)
					nValue = nMax;
				StatsUnitSetValue(hAttacker, STATS_HITPOINTS, nValue);
			}
			UnitAddAnimOverlay(hAttacker, OVERLAY_97, 0);
		}
		break;
	case UNIT_MONSTER:
		if (hAttacker->dwClassId == MONSTER_122)
		{
			nValue = ptDamage->nPhysicalDamage < nLife ? ptDamage->nPhysicalDamage : nLife;
			SkillsBloodGolemLife(hAttacker, hTarget, nValue);
		}
		nMana = StatsUnitGetValue(hTarget, STATS_MANA);
		nStamina = StatsUnitGetValue(hTarget, STATS_STAMINA);
		nLeech = 0;
		nLeech += ptDamage->nLifeDrain < nLife ? ptDamage->nLifeDrain : nLife;
		nLeech += ptDamage->nManaDrain < nMana ? ptDamage->nManaDrain : nMana;
		nLeech += ptDamage->nStaminaDrain < nStamina ? ptDamage->nStaminaDrain : nStamina;
		if (!nLeech)
			return;
		nMax = StatsUnitCalcMaxHp(hAttacker);
		nMax -= (DWORD)StatsUnitGetValue(hAttacker, STATS_HITPOINTS);
		if (nLeech >= nMax)
			nLeech = nMax;
		if (nLeech <= 0)
			return;
		StatsUnitAddValue(hAttacker, STATS_HITPOINTS, nLeech);
		UnitAddAnimOverlay(hAttacker, OVERLAY_97, 0);
		break;
	}
}

void __fastcall SUnitDmgFreeHeld(GAME *ptGame, UNIT *hUnit)
{
	DAMAGEHOLD *ptHold;
	DAMAGEHOLD *ptNext;
	DAMAGEHOLD *ptPrev;

	ptHold = hUnit->ptDamageHold;
	if (!ptHold)
		return;
	ptPrev = NULL;
	do
	{
		ptNext = ptHold->ptNext;
		if (ptHold->eType == hUnit->eType && ptHold->dwUnitId == hUnit->dwId)
		{
			if (!ptPrev)
				hUnit->ptDamageHold = ptHold->ptNext;
			else
				ptPrev->ptNext = ptHold->ptNext;
#line 1399
			D2FREEPOOL(ptGame->pMemPool, ptHold);
		}
		else
			ptPrev = ptHold;
		ptHold = ptNext;
	} while (ptHold);
}

void __fastcall SUnitDmgFreeHold(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	DAMAGEHOLD *ptHold;
	DAMAGEHOLD *ptNext;
	DAMAGEHOLD *ptPrev;

	ptHold = hUnit->ptDamageHold;
	if (!ptHold)
		return;
	ptPrev = NULL;
	do
	{
		ptNext = ptHold->ptNext;
		if (ptHold->eType == hUnit->eType && ptHold->dwUnitId == hUnit->dwId && ptHold->eTargetType == hTarget->eType && ptHold->dwTargetId == hTarget->dwId)
		{
			if (!ptPrev)
				hUnit->ptDamageHold = ptHold->ptNext;
			else
				ptPrev->ptNext = ptHold->ptNext;
#line 1444
			D2FREEPOOL(ptGame->pMemPool, ptHold);
		}
		else
			ptPrev = ptHold;
		ptHold = ptNext;
	} while (ptHold);
}

extern BOOL __fastcall SUnitDmgTestStateKept(UNIT *hUnit, int nShift);
__inline BOOL __fastcall SUnitDmgTestStateKept(UNIT *hUnit, int nShift)
{
	return StatsUnitTestStateKept(hUnit, nShift);
}

static void SUnitDmgOpenObjectAt(UNIT *hUnit, DWORD dwObjectClass)
{
	GAMEROOM *hRoom;
	UNIT *hObject;
	UNIT *hNext;
	GAMECOORD tObjectPos;
	GAMECOORD tUnitPos;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	hObject = hRoom->ptUnitFirst;
	while (hObject)
	{
		hNext = hObject->ptRoomNext;
		if (hObject && hObject->eType == UNIT_OBJECT && hObject->dwClassId == dwObjectClass)
		{
			UnitGetPosition(hObject, &tObjectPos);
			UnitGetPosition(hUnit, &tUnitPos);
			if (tObjectPos.dwX == tUnitPos.dwX && tObjectPos.dwY == tUnitPos.dwY)
			{
				UnitSetMode(hObject, 2);
				UnitClearCollision(hObject);
				return;
			}
		}
		hObject = hNext;
	}
}

void __fastcall SUnitDmgKill(GAME *ptGame, UNIT *hUnit, UNIT *hKiller, BOOL bRemovePet)
{
	MONMODECHANGE tModeChange;
	UNIT *hOwner;
	DWORD eKillerType;
	DWORD bDirection;

	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		if (!hUnit->dwMode || hUnit->dwMode == PLRMODE_DEAD)
			return;
		break;
	case UNIT_MONSTER:
		if (!hUnit->dwMode || hUnit->dwMode == MONMODE_DEAD)
			return;
		hOwner = AiGetOwner(hUnit);
		if (bRemovePet && hOwner && hOwner->eType == UNIT_PLAYER)
			PlayerPetsRemoveUnit(ptGame, hOwner, hUnit);
		if (!((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->bKillable)
			return;
		break;
	default:
		return;
	}
	if (hKiller)
		bDirection = UnitSetPositionExtra(hUnit, UnitGetX(hKiller), UnitGetY(hKiller));
	else
		bDirection = PathGetFacing(hUnit->ptPath);
	if (hKiller)
	{
		eKillerType = hKiller->eType;
		MonsterEvalKilled(hKiller, hUnit, ptGame);
		ArenaUnitKilled(ptGame, hKiller, hUnit);
		if ((int)hUnit->dwClassId < MONSTER_LAST && eKillerType == UNIT_PLAYER)
		{
			MonsterKillsLogIncrement(hKiller, hUnit->dwClassId);
			hOwner = AiGetOwner(hUnit);
			if (hOwner && hOwner->eType == UNIT_PLAYER)
				PlayerPetsRemoveUnit(ptGame, hOwner, hUnit);
		}
	}
	if (hUnit->eType != UNIT_MONSTER)
		return;
	MonsterModeInit(hUnit, MONMODE_DEATH, &tModeChange);
	tModeChange.bDirection = bDirection;
	tModeChange.hTarget = hKiller;
	MonsterModeSet(ptGame, &tModeChange, TRUE);
	if (!(hUnit->dwFlags0 & UNIT_MASK_PET))
		QuestsUnitKilled(ptGame, hUnit, hKiller);
	if (!((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->bOpensObject)
		return;
	if (hUnit->dwClassId == MONSTER_1B0)
		SUnitDmgOpenObjectAt(hUnit, OBJECT_23B);
	else if (hUnit->dwClassId == MONSTER_1B1)
		SUnitDmgOpenObjectAt(hUnit, OBJECT_23C);
}

void __fastcall SUnitDmgReact(GAME *ptGame, UNIT *hAttacker, UNIT *hEnemy  , DAMAGE *ptDamage)
{
	void *hSkill;
	WORD wFlags;

	if (UnitGetPathRoom(hEnemy) && DungeonRoomIsTown(UnitGetPathRoom(hEnemy)))
		return;
	if (ptDamage->wFlags & DAMAGE_HIT)
	{
		if (!ptDamage->dwFixedHitClass && !(ptDamage->dwHitClass & 240))
		{
			DAMAGEPICK atPick[8];
			DWORD dwFlag;
			int nStart;
			int i;

			atPick[0].nDamage = ptDamage->nColdDamage;
			atPick[0].dwFlag = 48;
			atPick[1].nDamage = ptDamage->nFireDamage;
			atPick[1].dwFlag = 32;
			atPick[2].nDamage = ptDamage->nLightningDamage;
			atPick[2].dwFlag = 64;
			atPick[3].nDamage = ptDamage->nPoisonDamage;
			atPick[3].dwFlag = 80;
			atPick[4].nDamage = ptDamage->nColdDamage;
			atPick[4].dwFlag = 48;
			atPick[5].nDamage = ptDamage->nFireDamage;
			atPick[5].dwFlag = 32;
			atPick[6].nDamage = ptDamage->nLightningDamage;
			atPick[6].dwFlag = 64;
			atPick[7].nDamage = ptDamage->nPoisonDamage;
			atPick[7].dwFlag = 80;
			nStart = sgbDamagePick % 4;
			sgbDamagePick++;
			for (i = 0; i < 4; i++)
			{
				if (atPick[nStart + i].nDamage > 0)
				{
					dwFlag = atPick[nStart + i].dwFlag;
					goto lPicked;
				}
			}
			dwFlag = (ptDamage->wFlags >> 9) & 16;
lPicked:
			ptDamage->dwHitClass |= dwFlag;
		}
		hEnemy->dwHitClass = ptDamage->dwHitClass;
	}
	if (StatsGetState(hEnemy, UNIT_STATE_UNINTERRUPTABLE))
	{
		if (ptDamage->wFlags & DAMAGE_KILL)
			StatsUnitSetActiveStateBit(hEnemy, STATE_5C, 1);
		return;
	}
	switch (hEnemy->eType)
	{
	case UNIT_MONSTER:
	{
		MONMODECHANGE tModeChange;

		if (!hEnemy->dwMode || hEnemy->dwMode == MONMODE_DEAD)
			return;
		if ((ptDamage->wFlags & DAMAGE_KNOCKBACK) && !((MONSTATSTXT *)MonsterTblsGetStats(hEnemy->dwClassId))->bModeKB)
			ptDamage->wFlags = (ptDamage->wFlags & ~DAMAGE_KNOCKBACK) | DAMAGE_GETHIT;
		MonsterEvalDamageFlags(ptGame, hAttacker, hEnemy, ptDamage);
		wFlags = ptDamage->wFlags;
		if (wFlags & DAMAGE_KILL)
		{
			SUnitDmgKill(ptGame, hEnemy, hAttacker, TRUE);
			return;
		}
		if (wFlags & DAMAGE_KNOCKBACK)
		{
			MonsterModeInit(hEnemy, MONMODE_KNOCKBACK, &tModeChange);
			tModeChange.hTarget = hAttacker;
			MonsterModeSet(ptGame, &tModeChange, TRUE);
			return;
		}
		if (wFlags & DAMAGE_BLOCK)
		{
			if (wFlags & DAMAGE_NOINTERRUPT)
			{
				MonsterRegionRefSetPrevMode((MONSTERREGIONREF *)((MONSTERDATA *)hEnemy->uTypeData)->pRegionRef, MONREGION_13);
				return;
			}
			if (hEnemy->dwClassId == MONSTER_F3)
			{
				MonsterRegionRefSetPrevMode((MONSTERREGIONREF *)((MONSTERDATA *)hEnemy->uTypeData)->pRegionRef, MONREGION_13);
				return;
			}
			MonsterModeInit(hEnemy, MONMODE_BLOCK, &tModeChange);
			MonsterModeSet(ptGame, &tModeChange, TRUE);
			return;
		}
		if (wFlags & DAMAGE_GETHIT)
		{
			if (!StatsFindListByState(hEnemy, STATE_15) && SUnitDmgNoGetHit(hEnemy, ptDamage, ptDamage->dwHitClass))
			{
				UnitRoomAddToChangedList(hEnemy);
				hEnemy->dwFlags0 |= UNITFLAG0_8000;
				MonsterRegionRefSetPrevMode((MONSTERREGIONREF *)((MONSTERDATA *)hEnemy->uTypeData)->pRegionRef, MONREGION_13);
				MonsterUniqueOnGetHit(ptGame, hEnemy);
				break;
			}
			MonsterModeInit(hEnemy, MONMODE_GET_HIT, &tModeChange);
			MonsterModeSet(ptGame, &tModeChange, TRUE);
			MonsterUniqueOnGetHit(ptGame, hEnemy);
			return;
		}
		if (wFlags & DAMAGE_NOINTERRUPT)
		{
			UnitRoomAddToChangedList(hEnemy);
			hEnemy->dwFlags0 |= UNITFLAG0_8000;
			MonsterRegionRefSetPrevMode((MONSTERREGIONREF *)((MONSTERDATA *)hEnemy->uTypeData)->pRegionRef, MONREGION_13);
			MonsterUniqueOnGetHit(ptGame, hEnemy);
			return;
		}
		return;
	}
	case UNIT_PLAYER:
		wFlags = ptDamage->wFlags;
		if (wFlags & DAMAGE_SKILLD)
		{
			hSkill = (void *)SkillsFindByKey(hEnemy, SKILL_D, -1);
#line 1861
			D2WARN(hSkill);
			SkillsSetNodeFlags(hSkill, SkillsGetNodeFlags(hSkill) | 4);
			PlrModeStartID(ptGame, hEnemy, (SKILL *)SkillsFindByKey(hEnemy, SKILL_D, -1), PLRMODE_SKILL1, hAttacker->eType, hAttacker->dwId, FALSE);
			break;
		}
		if (wFlags & DAMAGE_SKILL12)
		{
			hSkill = (void *)SkillsFindByKey(hEnemy, SKILL_12, -1);
#line 1869
			D2WARN(hSkill);
			SkillsSetNodeFlags(hSkill, SkillsGetNodeFlags(hSkill) | 4);
			PlrModeStartID(ptGame, hEnemy, (SKILL *)SkillsFindByKey(hEnemy, SKILL_12, -1), PLRMODE_SKILL1, hAttacker->eType, hAttacker->dwId, FALSE);
			return;
		}
		if (wFlags & DAMAGE_SKILL1D)
		{
			hSkill = (void *)SkillsFindByKey(hEnemy, SKILL_1D, -1);
#line 1877
			D2WARN(hSkill);
			SkillsSetNodeFlags(hSkill, SkillsGetNodeFlags(hSkill) | 4);
			PlrModeStartID(ptGame, hEnemy, (SKILL *)SkillsFindByKey(hEnemy, SKILL_1D, -1), PLRMODE_SKILL1, hAttacker->eType, hAttacker->dwId, FALSE);
			return;
		}
		if (wFlags & DAMAGE_8000)
		{
			if (ptDamage->wFlags & DAMAGE_NOINTERRUPT)
				return;
			PlrModeStartXY(ptGame, hEnemy, NULL, PLRMODE_BLOCK, 0, 0, FALSE);
			break;
		}
		if (wFlags & DAMAGE_KILL)
		{
			if (!hEnemy->dwMode || hEnemy->dwMode == PLRMODE_DEAD)
				return;
			PlrModeStartID(ptGame, hEnemy, NULL, 0, hAttacker->eType, hAttacker->dwId, FALSE);
			return;
		}
		if (wFlags & DAMAGE_KNOCKBACK)
		{
			PlrModeStartID(ptGame, hEnemy, NULL, PLRMODE_KNOCK_BACK, hAttacker->eType, hAttacker->dwId, FALSE);
			return;
		}
		if (wFlags & DAMAGE_BLOCK)
		{
			if (ptDamage->wFlags & DAMAGE_NOINTERRUPT)
				return;
			PlrModeStartXY(ptGame, hEnemy, NULL, PLRMODE_BLOCK, 0, 0, FALSE);
			break;
		}
		if (wFlags & DAMAGE_GETHIT)
		{
			if (!StatsFindListByState(hEnemy, STATE_15) && SUnitDmgNoGetHit(hEnemy, ptDamage, ptDamage->dwHitClass))
				goto interrupt_player;
			PlrModeStartXY(ptGame, hEnemy, NULL, PLRMODE_GET_HIT, ptDamage->nTotalDamage, 0, FALSE);
			break;
		}
		if (!(wFlags & DAMAGE_NOINTERRUPT))
			return;
interrupt_player:
		UnitRoomAddToChangedList(hEnemy);
		hEnemy->dwFlags0 |= UNITFLAG0_8000;
		return;
	}
}

static BOOL SUnitDmgNoGetHit(UNIT *hUnit, DAMAGE *ptDamage, DWORD dwHitClass)
{
	int nMax;
	int nDivisor;

	if (StatsGetState(hUnit, STATE_1))
		return TRUE;
	if (ptDamage->nPoisonDamage && ptDamage->nPoisonDamage == ptDamage->nTotalDamage)
		return TRUE;
	if (ptDamage->nTotalDamage < 256)
		return TRUE;
	nMax = StatsUnitCalcMaxHp(hUnit);
	switch (dwHitClass)
	{
	case 2:
	case 6:
	case 10:
	case 11:
		nDivisor = 8;
		break;
	case 5:
		nDivisor = 64;
		break;
	case 4:
	case 8:
		nDivisor = 32;
		break;
	case 1:
	case 3:
	case 7:
	case 9:
	case 12:
		nDivisor = 16;
		break;
	default:
		nDivisor = 16;
		break;
	}
	if (ptDamage->nTotalDamage < nMax / nDivisor)
		return TRUE;
	if (ptDamage->nTotalDamage < nMax / (nDivisor / 2) && !(SeedNext(&hUnit->tSeed) & 1))
		return TRUE;
	if (ptDamage->nTotalDamage < nMax / (nDivisor / 4) && !(SeedNext(&hUnit->tSeed) & 3))
		return TRUE;
	if (hUnit->eType == UNIT_MONSTER && !((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->bModeGH)
		return TRUE;
	return FALSE;
}

typedef DWORD (__fastcall *SUNITDMGHITFN)(GAME *, UNIT *, UNIT *, DAMAGE *);
typedef DWORD (__fastcall *SUNITDMGSTATEFN)(GAME *, UNIT *, UNIT *);

void __fastcall SUnitDmgDeliver(GAME *ptGame, UNIT *hAttacker, UNIT *hTarget)
{
	DAMAGE tDamage;
	UNIT *ahItems[7];
	DAMAGEHOLD *ptHold;
	void *ptInventory;
	void *hSkill;
	UNIT *hItem;
	DWORD dwSkill;
	DWORD dwResult;
	BYTE bCount;
	int nAdjust;
	DWORD i;

	if (!hAttacker || !hTarget)
		return;
	for (ptHold = hAttacker->ptDamageHold; ptHold; ptHold = ptHold->ptNext)
	{
		if (ptHold->eType == hAttacker->eType && ptHold->dwUnitId == hAttacker->dwId && ptHold->eTargetType == hTarget->eType && ptHold->dwTargetId == hTarget->dwId)
			break;
	}
	if (!ptHold)
		return;
	tDamage = ptHold->tDamage;
	if (UnitTestModeGroup(hTarget))
		nAdjust = -1;
	else
		nAdjust = 0;
	if (!UnitTestPositionClear(hAttacker, hTarget, nAdjust))
		goto free_hold;
	if (tDamage.wFlags & DAMAGE_HIT)
	{
		if (hAttacker->eType != UNIT_OBJECT)
		{
			SkillsItemApplyPassiveMods(ptGame, hAttacker, hTarget, 2, &tDamage, 0, TRUE);
			switch (hAttacker->eType)
			{
			case UNIT_PLAYER:
				if (!hAttacker->dwMode)
					return;
				break;
			case UNIT_MONSTER:
				if (!hAttacker->dwMode)
					return;
				break;
			}
		}
		tDamage.dwFlags0 = DAMAGE0_20;
		SUnitDmgApply(ptGame, hAttacker, hTarget, FALSE, &tDamage);
		if (tDamage.nOverlayId > 0)
			UnitAddAnimOverlay(hTarget, tDamage.nOverlayId, 0);
		if (StatsGetState(hTarget, STATE_A) && tDamage.nTotalDamage)
			SkillsFrozenArmorHit(ptGame, hTarget, hAttacker);
		if (!tDamage.dwFixedHitClass && !(tDamage.dwHitClass & 15))
			tDamage.dwHitClass |= UnitGetStateByte(hAttacker);
		if (hAttacker->eType == UNIT_PLAYER)
		{
			hSkill = (void *)UnitGetSkillThirdCached(hAttacker);
			if (hSkill)
			{
				dwSkill = SkillsGetNodeType(hSkill);
				for (i = 0; i < sgnNoWearSkills; i++)
				{
					if (dwSkill == (DWORD)sganNoWearSkills[i])
						goto states;
				}
			}
			ptInventory = hAttacker->ptInventory;
			if (ptInventory)
			{
				hItem = (UNIT *)INVENTORYGetLocSlot(ptInventory, 5);
				if (hItem && ITEMSIsA(hItem, 45))
					ITEMSWear(ptGame, hAttacker, hItem);
				hItem = (UNIT *)INVENTORYGetLocSlot(ptInventory, 4);
				if (hItem && ITEMSIsA(hItem, 45))
					ITEMSWear(ptGame, hAttacker, hItem);
			}
		}
		if (hTarget->eType == UNIT_PLAYER && (ptInventory = hTarget->ptInventory) != NULL)
		{
#line 2027
			D2ASSERT(snDurBodyTblSize == 7);
			for (i = 0; i < 7; i++)
				ahItems[i] = NULL;
			bCount = 0;
			for (i = 0; i < snDurBodyTblSize; i++)
			{
				hItem = (UNIT *)INVENTORYGetLocSlot(ptInventory, sgatDurBodyTbl[i].nLoc);
				if (hItem && ITEMSIsA(hItem, 50))
				{
					ahItems[i] = hItem;
					bCount++;
				}
			}
			if (bCount > 0)
			{
				do
				{
					if (snDurBodyTblSize)
						i = SeedRand(&hTarget->tSeed, snDurBodyTblSize);
					else
						i = 0;
				} while (!ahItems[i] || (sgatDurBodyTbl[i].nChance && SeedRand(&hTarget->tSeed, sgatDurBodyTbl[i].nChance)));
				ITEMSWear(ptGame, hTarget, ahItems[i]);
			}
		}
	}
states:
	dwResult = 0;
	if (StatsGetState(hTarget, STATE_58))
		dwResult = ((SUNITDMGSTATEFN)SkillsShiverArmorHit)(ptGame, hTarget, hAttacker);
	if (tDamage.wFlags & DAMAGE_HIT)
	{
		if (hAttacker->eType != UNIT_OBJECT)
		{
			switch (hAttacker->eType)
			{
			case UNIT_PLAYER:
				if (!hAttacker->dwMode)
					return;
				break;
			case UNIT_MONSTER:
				if (!hAttacker->dwMode)
					return;
				break;
			}
		}
		if (tDamage.wFlags & DAMAGE_40)
			dwResult |= ((SUNITDMGHITFN)SkillsThornsHit)(ptGame, hAttacker, hTarget, &tDamage);
		if (dwResult & SKILLHIT_STOP)
			return;
		if (tDamage.wFlags & DAMAGE_400)
			dwResult |= ((SUNITDMGHITFN)SkillsIronMaidenHit)(ptGame, hAttacker, hTarget, &tDamage);
		if (dwResult & SKILLHIT_STOP)
			return;
		if (tDamage.wFlags & DAMAGE_800)
			dwResult |= ((SUNITDMGHITFN)SkillsLifeTapHit)(ptGame, hAttacker, hTarget, &tDamage);
		if (dwResult & SKILLHIT_STOP)
			return;
	}
	SUnitDmgReact(ptGame, hAttacker, hTarget, &tDamage);
free_hold:
	SUnitDmgFreeHold(ptGame, hAttacker, hTarget);
}

DAMAGE *__fastcall SUnitDmgFindHeld(UNIT *hUnit, UNIT *hTarget)
{
	DAMAGEHOLD *ptHold;

	if (!hUnit || !hTarget)
		return NULL;
	for (ptHold = hUnit->ptDamageHold; ptHold; ptHold = ptHold->ptNext)
	{
		if (ptHold->eType == hUnit->eType && ptHold->dwUnitId == hUnit->dwId && ptHold->eTargetType == hTarget->eType && ptHold->dwTargetId == hTarget->dwId)
			return &ptHold->tDamage;
	}
	return NULL;
}

__inline WORD __fastcall SUnitDmgGetHeldFlags(UNIT *hUnit, UNIT *hTarget)
{
	DAMAGEHOLD *ptHold;

	if (hTarget)
	{
		for (ptHold = hUnit->ptDamageHold; ptHold; ptHold = ptHold->ptNext)
		{
			if (ptHold->eType == hUnit->eType && ptHold->dwUnitId == hUnit->dwId && ptHold->eTargetType == hTarget->eType && ptHold->dwTargetId == hTarget->dwId)
				return (BYTE)ptHold->tDamage.wFlags;
		}
	}
	return 0;
}

BOOL __stdcall SUnitDmgRollRange(UNIT *hUnit, int *pnFirst, int *pnSecond)
{
	*pnFirst = *pnFirst ? (int)SeedRand(&hUnit->tSeed, *pnFirst) : 0;
	*pnSecond = *pnSecond ? (int)SeedRand(&hUnit->tSeed, *pnSecond) : 0;
	return *pnFirst >= *pnSecond;
}

BOOL __fastcall SUnitDmgRollHit(UNIT *hAttacker, UNIT *hTarget, int nToHit, BOOL bMissile)
{
	SKILLSTATE tState;
	UNIT *hWeapon;
	int nChance;
	int nWeapon;
	int nTargetLevel;
	int nLevel;
	int nDefense;
	int nRating;
	int nPercent;
	int nBonus;
	int nRoll;
	int i;

	nChance = 100;
	nWeapon = 0;
	if (!hTarget || !hAttacker)
		return FALSE;
	nTargetLevel = StatsUnitGetValue(hTarget, STATS_LEVEL);
	nDefense = UnitCalcArmorClassWithBonus(hTarget);
	if (bMissile)
		nDefense += StatsUnitGetValue(hTarget, STATS_ARMORCLASS_VS_MISSILE);
	else
		nDefense += StatsUnitGetValue(hTarget, STATS_ARMORCLASS_VS_HTH);
	nLevel = StatsUnitGetValue(hAttacker, STATS_LEVEL);
	nPercent = 0;
	if (hAttacker->eType == UNIT_PLAYER)
	{
		nRating = (int)UnitGetAttackerIndexedValue(hAttacker);
		if (StatsGetTotalValue(hAttacker, STATS_ITEM_IGNORETARGETAC) && hTarget->eType == UNIT_MONSTER && !MonsterUniqueIsCounted(((MONSTERDATA *)hTarget->uTypeData)->ptUnique))
			nDefense = 0;
		nPercent = (int)StatsGetTotalValue(hAttacker, STATS_ITEM_FRACTIONALTARGETAC);
		if (nPercent)
			nDefense = nPercent * nDefense / 100;
		nBonus = (int)StatsGetTotalValue(hAttacker, STATS_ITEM_DEMON_TOHIT);
		if (nBonus && MonsterRegionUnitIsDemon(hTarget))
			nRating += nBonus;
		nBonus = (int)StatsGetTotalValue(hAttacker, STATS_ITEM_UNDEAD_TOHIT);
		if (nBonus && MonsterRegionUnitIsUndead(hTarget))
			nRating += nBonus;
		if (!bMissile)
		{
			hWeapon = (UNIT *)UnitGetActiveWeapon(hAttacker, 0);
			if (hWeapon)
				nWeapon = SkillsGetItemSkillValueAny(hAttacker, 0, hWeapon, 0, 0, 1);
		}
		nPercent = (int)StatsGetTotalValue(hAttacker, STATS_ITEM_TOHIT_PERCENT) + nWeapon + nToHit;
	}
	else
	{
		nRating = nToHit + StatsUnitGetValue(hAttacker, STATS_TOHIT) * 4;
		nPercent = (int)StatsGetTotalValue(hAttacker, STATS_ITEM_TOHIT_PERCENT);
	}
	nRating += nRating * nPercent / 100;
	if (nDefense < 0)
	{
		nRating -= nDefense;
		nDefense = 0;
	}
	if (nRating < 0)
	{
		nDefense -= nRating;
		nRating = 0;
	}
	if (nDefense < 0)
		nDefense = 0;
	if (nRating || nDefense)
		nChance = nRating * 100 / (nRating + nDefense);
	nChance = nLevel * nChance * 2 / (nLevel + nTargetLevel);
	if (nChance < 5)
		nChance = 5;
	else if (nChance > 95)
		nChance = 95;
	nRoll = (int)SeedRand(&hAttacker->tSeed, 100);
	DebugUnitValue(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, (DWORD)nRoll);   /* FIT: names DebugUnitValue, the right function is DebugHitRoll */
	if (nRoll >= nChance)
		return FALSE;
	if (hAttacker->eType == UNIT_PLAYER && hTarget->eType == UNIT_MONSTER && StatsGetTotalValue(hAttacker, STATS_ITEM_PREVENTHEAL))
	{
		memset(&tState, 0, sizeof(tState));
		tState.hSource = hAttacker;
		tState.hTarget = hTarget;
		tState.nSkill = 0;
		tState.nLevel = 1;
		tState.nDuration = 25000;
		tState.dwStatId = 31;
		tState.nStatValue = 0;
		tState.dwState = 52;
		SkillsSetState(&tState);
	}
	return TRUE;
}

WORD __fastcall SUnitDmgHit(GAME *ptGame, UNIT *hAttacker  , UNIT *hTarget  , int nToHit)
{
	DWORD dwFlags;
	DWORD dwAvoid;

	dwFlags = 0;
	if (!hAttacker || !hTarget)
		return 0;
	if (UnitGetType (hAttacker) != UNIT_PLAYER && UnitGetType (hAttacker) != UNIT_MONSTER)
		return 0;
	if (UnitGetType (hTarget) != UNIT_PLAYER && UnitGetType (hTarget) != UNIT_MONSTER)
		return 0;
	if (!SUnitIsHostile(ptGame, hAttacker, hTarget))
		return 0;
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
		if (hTarget->dwMode == PLRMODE_RUN)
			dwFlags = DAMAGE_HIT;
		break;
	case UNIT_MONSTER:
		if (!MonsterEvalIsAlive(hTarget))
			return 0;
		break;
	}
	if (!UnitTestPositionClear(hAttacker, hTarget, 0))
		return 0;
	if (!(dwFlags & DAMAGE_HIT))
	{
		if (SUnitDmgRollHit(hAttacker, hTarget, nToHit, FALSE))
			dwFlags |= DAMAGE_HIT;
	}
	if (dwFlags & DAMAGE_HIT)
	{
		dwAvoid = SUnitDmgBlock(hAttacker, hTarget, FALSE, TRUE);
		if (dwAvoid & 2)
			dwFlags |= DAMAGE_SKILL12;
		if (dwAvoid & 4)
			dwFlags |= DAMAGE_SKILLD;
		if (dwAvoid & 16)
			dwFlags |= DAMAGE_8000;
		if (dwAvoid & 1)
			dwFlags |= DAMAGE_BLOCK;
		if (dwAvoid)
			dwFlags &= 65534;
	}
	if (StatsGetState(hTarget, STATE_24))
		dwFlags |= DAMAGE_40;
	if (StatsGetState(hTarget, STATE_93))
		dwFlags |= DAMAGE_40;
	if (StatsGetState(hAttacker, STATE_37))
		dwFlags |= DAMAGE_400;
	if (StatsGetState(hTarget, STATE_3A))
		dwFlags |= DAMAGE_800;
	if (dwFlags & DAMAGE_BLOCK)
		dwFlags &= 65534;
	if ((dwFlags & DAMAGE_HIT) && !StatsGetState(hTarget, UNIT_STATE_UNINTERRUPTABLE))
		dwFlags |= DAMAGE_GETHIT;
	return (WORD)dwFlags;
}

void __fastcall SUnitDmgHold(GAME *ptGame, UNIT *hUnit, UNIT *ptDestUnit  , DAMAGE *ptDamage)
{
	DAMAGEHOLD *ptHold;
	DWORD eType;
	int nDamage;

	eType = hUnit->eType;
	if (!(ptDamage->wFlags & DAMAGE_DODGED) && (ptDamage->wFlags & DAMAGE_HIT))
	{
		if (!(ptDamage->dwFlags0 & DAMAGE0_HELD))
			SUnitDmgRoll(hUnit, ptDestUnit, ptDamage);
		SUnitDmgResist(hUnit, ptDestUnit, ptDamage);
		nDamage = ptDamage->nPoisonDamage + ptDamage->nColdDamage + ptDamage->nMagicDamage
			+ ptDamage->nLightningDamage
			+ ptDamage->nFireDamage + ptDamage->nPhysicalDamage;
		if (eType == UNIT_MONSTER)
			nDamage += ptDamage->nLifeDrain;
		if ((int)(nDamage & 0xFFFFFF00) > (int)((DWORD)StatsUnitGetValue(ptDestUnit, STATS_HITPOINTS) & 0xFFFFFF00))
			ptDamage->wFlags |= DAMAGE_KILL;
	}
	if (ptDestUnit->eType != UNIT_MONSTER && ptDestUnit->eType != UNIT_PLAYER)
	{
		ErrorManagerLog(" ----- JBS NOTE: Would have crashed, see code at sUnitAddFutureDamage. TOU: %d", ptDestUnit->eType);
		return;
	}
#line 1473
	ptHold = (DAMAGEHOLD *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(DAMAGEHOLD));
	ptHold->ptGame = ptGame;
	ptHold->eType = hUnit->eType;
	ptHold->dwUnitId = hUnit->dwId;
	ptHold->eTargetType = ptDestUnit->eType;
	ptHold->dwTargetId = ptDestUnit->dwId;
	ptHold->tDamage = *ptDamage;
	ptHold->ptNext = hUnit->ptDamageHold;
	hUnit->ptDamageHold = ptHold;
}

static __inline void SUnitDmgDemonBonus(UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	int nPercent;

	nPercent = (int)StatsGetTotalValue(hAttacker, STATS_ITEM_DEMONDAMAGE_PERCENT) + 100;
	if (nPercent && MonsterRegionUnitIsDemon(hTarget))
		ptDamage->nPhysicalDamage = ptDamage->nPhysicalDamage * nPercent / 100;
}

void __fastcall SUnitDmgRoll(UNIT *hAttacker, UNIT *hTarget, DAMAGE *ptDamage)
{
	GAME *ptGame;
	UNIT *hWeapon;
	UNIT *hItem;
	DWORD eType;
	DWORD eTargetType;
	BOOL bSpecial;
	int nMin;
	int nMax;
	int nChance;
	int nValue;

	UnitApplyPrimaryWeaponSwap(hAttacker, 0);
	eType = hAttacker->eType;
	eTargetType = hTarget->eType;
	ptGame = SUnitGetGame(hAttacker);
	ptDamage->dwFlags0 |= DAMAGE0_20;
	if (!(ptDamage->dwFlags0 & DAMAGE0_NOROLL))
	{
		ptDamage->nPhysicalDamage = SUnitDmgRollDamage(hAttacker, TRUE, 0, 0, (int)ptDamage->dwDamagePercent, ptDamage->nPhysicalDamage);
		if (StatsGetState(hAttacker, STATE_40))
		{
			nChance = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(hAttacker, (SKILL *)SkillsFindByKey(hAttacker, SKILL_9, -1), 1), SKILL_9);
			if ((int)SeedRand(&hAttacker->tSeed, 100) < nChance)
			{
				ptDamage->nPhysicalDamage *= 2;
				ptDamage->wFlags |= DAMAGE_DOUBLED;
			}
		}
		nChance = (int)StatsGetTotalValue(hAttacker, STATS_ITEM_DEADLYSTRIKE);
		if (nChance && (int)SeedRand(&hAttacker->tSeed, 100) < nChance)
		{
			ptDamage->nPhysicalDamage *= 2;
			ptDamage->wFlags |= DAMAGE_DOUBLED;
		}
	}
	ptDamage->nFireDamage = SUnitDmgRollStat(hAttacker, ptDamage->nFireDamage, STATS_FIREMAXDAM, STATS_FIREMINDAM);
	ptDamage->nLightningDamage = SUnitDmgRollStat(hAttacker, ptDamage->nLightningDamage, STATS_LIGHTMAXDAM, STATS_LIGHTMINDAM);
	ptDamage->nColdDamage = SUnitDmgRollStat(hAttacker, ptDamage->nColdDamage, STATS_COLDMAXDAM, STATS_COLDMINDAM);
	ptDamage->nMagicDamage = SUnitDmgRollStat(hAttacker, ptDamage->nMagicDamage, STATS_MAGICMAXDAM, STATS_MAGICMINDAM);
	bSpecial = MonsterGetDexDamageKind(hAttacker);
	if (eType == UNIT_MONSTER && !bSpecial)
	{
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOLIFEDRAIN))
			ptDamage->nLifeDrain += SUnitDmgRollStat(hAttacker, ptDamage->nLifeDrain, STATS_LIFEDRAINMAXDAM, STATS_LIFEDRAINMINDAM);
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOMANADRAIN))
			ptDamage->nManaDrain += SUnitDmgRollStat(hAttacker, ptDamage->nManaDrain, STATS_MANADRAINMAXDAM, STATS_MANADRAINMINDAM);
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOSTAMDRAIN))
			ptDamage->nStaminaDrain += SUnitDmgRollStat(hAttacker, ptDamage->nStaminaDrain, STATS_STAMDRAINMAXDAM, STATS_STAMDRAINMINDAM);
	}
	else if (eType == UNIT_PLAYER || bSpecial)
	{
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOLIFEDRAIN))
			ptDamage->nLifeDrain += StatsUnitGetValue(hAttacker, STATS_LIFEDRAINMINDAM);
		if (!(ptDamage->dwFlags0 & DAMAGE0_NOMANADRAIN))
			ptDamage->nManaDrain += StatsUnitGetValue(hAttacker, STATS_MANADRAINMINDAM);
	}
	nMin = StatsUnitGetValue(hAttacker, STATS_POISONMINDAM);
	nMax = StatsUnitGetValue(hAttacker, STATS_POISONMAXDAM);
	ptDamage->nPoisonDamage = SUnitDmgRollAdd(hAttacker, nMin, nMax, 0, 0, ptDamage->nPoisonDamage);
	if (ptDamage->nPoisonDamage)
		ptDamage->nPoisonLength += StatsUnitGetValue(hAttacker, STATS_POISONLENGTH);
	if (ptDamage->nColdDamage)
		ptDamage->nColdLength += StatsUnitGetValue(hAttacker, STATS_COLDLENGTH);
	if (!ptDamage->nStunLength)
		ptDamage->nStunLength += StatsUnitGetValue(hAttacker, STATS_STUNLENGTH);
	ptDamage->nBurnDamage += SUnitDmgRollStat(hAttacker, ptDamage->nBurnDamage, STATS_BURNMAXDAM, STATS_BURNMINDAM);
	if (ptDamage->nBurnLength)
		ptDamage->nBurnLength += StatsUnitGetValue(hAttacker, STATS_BURNLENGTH);
	SkillsFireMasteryDamage(hAttacker, ptDamage);
	SkillsLightningMasteryDamage(hAttacker, ptDamage);
	if (StatsGetState(hAttacker, STATE_10))
	{
		int nMin;
		int nMax;

		nMin = 0;
		nMax = 0;
		SkillsAddListRange(hAttacker, &nMin, &nMax, 0);
		nMin <<= 8;
		nMax <<= 8;
		ptDamage->nFireDamage += SUnitDmgRollAdd(hAttacker, nMin, nMax, 0, 0, 0);
	}
	if (eType == UNIT_PLAYER)
	{
		if (eTargetType == UNIT_MONSTER)
		{
			nValue = (int)StatsGetTotalValue(hAttacker, STATS_ITEM_DAMAGETARGETAC);
			if (nValue)
			{
				int nArmor;

				nArmor = nValue + StatsUnitGetValue(hTarget, STATS_ARMORCLASS);
				if (nArmor < 0)
					nArmor = 0;
				StatsUnitSetValue(hTarget, STATS_ARMORCLASS, nArmor);
			}
			SUnitDmgDemonBonus(hAttacker, hTarget, ptDamage);
			nValue = 0;
			if (MonsterRegionUnitIsUndead(hTarget))
			{
				if (hAttacker->eType == UNIT_PLAYER)
				{
					hWeapon = (UNIT *)UnitGetActiveWeapon(hAttacker, 0);
					if (hWeapon && ITEMSIsA(hWeapon, ITEMTYPE_BLUNT))
						nValue = 50;
				}
				nValue += (int)StatsGetTotalValue(hAttacker, STATS_ITEM_UNDEADDAMAGE_PERCENT);
				if (nValue)
					ptDamage->nPhysicalDamage += ptDamage->nPhysicalDamage * nValue / 100;
			}
		}
	}
	else if (!MonsterGetDexDamageKind(hAttacker))
		goto convert;
	if (ptDamage->dwWeaponId)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, ptDamage->dwWeaponId);
		if (hItem)
		{
			int nCrush;

			nCrush = 0;
			if (SkillsGetItemSkillValueAny(hAttacker, 0, hItem, &nCrush, 0, 0))
			{
				nChance = SkillsCalcCurveValue(nCrush, 0, 25);
				if ((int)SeedRand(&hAttacker->tSeed, 100) < nChance)
				{
					ptDamage->nPhysicalDamage *= 2;
					ptDamage->wFlags |= DAMAGE_DOUBLED;
				}
			}
		}
	}
	ptDamage->wFlags |= (WORD)SkillsItemApplyPassiveMods(ptGame, hAttacker, hTarget, 1, ptDamage, 0, TRUE);
convert:
	if (ptDamage->dwFlags0 & DAMAGE0_TOMAGIC)
	{
		ptDamage->nMagicDamage += ptDamage->nPhysicalDamage;
		ptDamage->nPhysicalDamage = 0;
	}
	UnitApplyEquipStatSwap(hAttacker, 0);
	MonsterModeCriticalHit(hAttacker, hTarget, ptDamage);
}

void __fastcall SUnitDmgAddExpNoScale(GAME *ptGame, UNIT *hPlayer, int nExp)
{
	SUnitDmgAddExp(ptGame, hPlayer, 0, 0, nExp);
}

void __fastcall SUnitDmgAddExp(GAME *ptGame, UNIT *hPlayer, int nLevel, int nMonLevel, int nExp)
{
	int nOld;
	DWORD dwTotal;
	DWORD dwMax;
	int nClass;

	if (nLevel)
	{
		SUnitDmgScaleExp(hPlayer, &nExp, nLevel, nMonLevel);
		if (StatsGetState(hPlayer, STATE_89))
			nExp += nExp >> 1;
	}
	else
		nLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL);
	nOld = StatsUnitGetBaseValue(hPlayer, STATS_EXPERIENCE);
	dwTotal = nExp + nOld;
	nClass = hPlayer->dwClassId;
	dwMax = DataTblsGetExperience(nClass, DataTblsGetMaxLevel(nClass) - 1);
	if (dwTotal > dwMax)
		dwTotal = dwMax;
	StatsUnitSetValue(hPlayer, STATS_LASTEXP, dwTotal - nOld);
	StatsUnitSetValue(hPlayer, STATS_EXPERIENCE, dwTotal);
	if (nLevel != DataTblsGetLevelFromExperience(hPlayer->dwClassId, dwTotal))
		PlrEvalLevelUp(hPlayer, ptGame);
}

#define NUM_EXP_LEVELS 4
struct EXPLEVEL
{
	int nLevel;
	int nDivisor;
};
static const EXPLEVEL sgatExpLevels[NUM_EXP_LEVELS] =
{
	{ 90, 5 }, { 85, 4 }, { 80, 3 }, { 75, 2 },
}; extern const int PLACEHOLDER_UnreferencedData_6fd59a68 = 4;

void __fastcall SUnitDmgScaleExp(UNIT *hPlayer, int *pnExp, int nLevel, int nMonLevel)
{
	int nPercent;
	int i;

	if (nLevel >= DataTblsGetMaxLevel(hPlayer->dwClassId))
	{
		*pnExp = 0;
		return;
	}
	if (nLevel >= 25 && nLevel < nMonLevel)
		*pnExp = *pnExp * nLevel / nMonLevel;
	else if (nMonLevel >= nLevel + 5)
	{
		switch (nMonLevel - nLevel - 5)
		{
		case 0:
			nPercent = 100;
			break;
		case 1:
			nPercent = 88;
			break;
		case 2:
			nPercent = 68;
			break;
		case 3:
			nPercent = 36;
			break;
		case 4:
			nPercent = 15;
			break;
		default:
			nPercent = 5;
			break;
		}
		*pnExp = *pnExp * nPercent / 100;
	}
	else if (nMonLevel <= nLevel - 5)
	{
		switch (nLevel - nMonLevel - 5)
		{
		case 0:
			nPercent = 100;
			break;
		case 1:
			nPercent = 81;
			break;
		case 2:
			nPercent = 62;
			break;
		case 3:
			nPercent = 43;
			break;
		case 4:
			nPercent = 24;
			break;
		default:
			nPercent = 5;
			break;
		}
		*pnExp = *pnExp * nPercent / 100;
	}
	for (i = 0; i < NUM_EXP_LEVELS; i++)
	{
		if (nLevel > sgatExpLevels[i].nLevel)
		{
			*pnExp /= sgatExpLevels[i].nDivisor;
			break;
		}
	}
	if (!*pnExp)
		*pnExp = 1;
}

static void SUnitDmgAwardPartyExp(GAME *ptGame, UNIT *hPlayer, int nMonLevel, int nExp)
{
	PARTYEXP tShare;
	WORD wParty;
	int nLevelSum;
	int nLiving;
	int nLevel;
	int nBase;

	nBase = nExp;
	wParty = SUnitGetParty(hPlayer);
	nLevelSum = PartyGetLevelSum(ptGame, hPlayer);
	nLiving = PartyCountLivingInLevel(ptGame, hPlayer);
	nLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL);
	if (!nLevelSum)
		return;
	if (nLiving > 1)
		nBase += (nLiving - 1) * nBase * 35 / 100;
	memset(&tShare, 0, sizeof(tShare));
	tShare.hPlayer = hPlayer;
	tShare.nExp = nBase;
	tShare.nMonLevel = nMonLevel;
	tShare.dwLevelId = DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPlayer));
	tShare.nLevelSum = nLevelSum;
	if (wParty != PARTY_NONE && nLevelSum != nLevel)
	{
		tShare.nExp /= nLevelSum;
		if (!tShare.nExp)
			tShare.nExp = 1;
		PartyForEach(ptGame, wParty, SUnitDmgShareExp, &tShare);
		nBase = nLevel * tShare.nExp;
	}
	SUnitDmgAddExp(ptGame, hPlayer, nLevel, nMonLevel, nBase);
}

void __fastcall SUnitDmgAwardExp(GAME *ptGame, UNIT *hKiller, UNIT *hUnit, int nMonLevel, int nExp)
{
	UNIT *hPlayer;
	UNIT *hPet;
	STATLIST *hList;
	DWORD eType;
	DWORD dwUnitId;
	int nLevel;
	int nBase;

	hPlayer = hKiller;
	if (hKiller->eType != UNIT_PLAYER && hKiller->eType != UNIT_MONSTER)
		return;
	switch (hKiller->eType)
	{
	case UNIT_PLAYER:
		if (hKiller->dwMode == PLRMODE_DEATH || hKiller->dwMode == PLRMODE_DEAD)
			return;
		break;
	case UNIT_MONSTER:
		if (hKiller->dwMode == MONMODE_DEATH || hKiller->dwMode == MONMODE_DEAD)
			return;
		break;
	}
	if (hKiller->eType == UNIT_MONSTER)
	{
		hPlayer = AiGetOwner(hKiller);
		hList = NULL;
		if (StatsUnitTestOwnedState(hKiller))
			hList = (STATLIST *)StatsFindListByMask(hKiller, 2048);
		if (hUnit && StatsUnitTestOwnedState(hUnit))
			hList = (STATLIST *)StatsFindListByMask(hUnit, 2048);
		if (hList)
		{
			eType = StatsGetListSourceType(hList);
			dwUnitId = StatsGetListSourceId(hList);
			hPlayer = SUnitFind(ptGame, eType, dwUnitId);
		}
		if (!hPlayer || hPlayer->eType != UNIT_PLAYER)
			return;
		if (hKiller->dwMode == PLRMODE_DEATH || hKiller->dwMode == PLRMODE_DEAD)
			return;
		if (hKiller == PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 0))
			SUnitDmgAwardHirelingExp(ptGame, hPlayer, hKiller, nMonLevel, nExp);
	}
	else if (hKiller->eType == UNIT_PLAYER)
	{
		hPet = PlayerPetsFind(ptGame, hKiller, PETTYPE_HIRELING, 0);
		if (hPet)
			SUnitDmgAwardHirelingExp(ptGame, hKiller, hPet, nMonLevel, nExp / 3);
	}
	if (SUnitGetParty(hPlayer) != PARTY_NONE)
		SUnitDmgAwardPartyExp(ptGame, hPlayer, nMonLevel, nExp);
	else
	{
		nLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL);
		nBase = nExp;
		SUnitDmgAddExp(ptGame, hPlayer, nLevel, nMonLevel, nBase);
	}

}

static float sgfHireExpScale = 41.0f;
static float sgfHireExpMax = 8.0f;
static float sgfHireExpOne = 1.0f;
static float sgfHireExpMin = 0.005f;

void __fastcall SUnitDmgAwardHirelingExp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nMonLevel, int nExp)
{
	void *ptHireling;
	PETDATA *ptPet;
	int nLevel;
	int nNextLevel;
	int nPlayerLevel;
	int nOld;
	DWORD dwTotal;
	DWORD dwMax;
	float fLevel;
	float fGap;
	float fMonLevel;
	float fDelta;
	float fDifficulty;
	float fScale;
	float fFactor;

#line 2635
	D2ASSERT(hPlayer);
	nLevel = StatsUnitGetValue(hHireling, STATS_LEVEL);
	ptPet = PlayerPetsGetData(hPlayer, hHireling->dwId);
	if (!ptPet)
		return;
	ptHireling = (void *)MonsterTblsGetHireling(ptPet->dwField08New, nLevel);
	if (!ptHireling)
		return;
	SUnitDmgScaleExp(hHireling, &nExp, nLevel, nMonLevel);
	nPlayerLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL);
	if (nPlayerLevel <= nLevel)
		return;
	nOld = StatsUnitGetBaseValue(hHireling, STATS_EXPERIENCE);
	if (nLevel >= DataTblsGetMaxLevel(0) - 1)
		return;
	fLevel = (float)nLevel;
	if (fLevel < sgfHireExpOne)
		fLevel = sgfHireExpOne;
	fGap = nPlayerLevel - fLevel;
	if (fGap < sgfHireExpOne)
		fGap = sgfHireExpOne;
	fMonLevel = (float)nMonLevel;
	if (fMonLevel < sgfHireExpOne)
		fMonLevel = sgfHireExpOne;
	fDelta = fMonLevel - fLevel;
	if (fDelta < 0.0f)
		fDelta = -fDelta;
	if (fDelta < sgfHireExpOne)
		fDelta = sgfHireExpOne;
	fDifficulty = (float)(ptGame->bDifficultyLevel + 1);
	if (fDifficulty < sgfHireExpOne)
		fDifficulty = sgfHireExpOne;
	fScale = sgfHireExpScale * fGap * fGap * fGap;
	if (fScale < sgfHireExpOne)
		fScale = sgfHireExpOne;
	fFactor = fScale / (fDifficulty * fDifficulty * fDelta * fDelta * fMonLevel * fLevel);
	if (fFactor > sgfHireExpMax)
		fFactor = sgfHireExpMax;
	if (fFactor < sgfHireExpMin)
		fFactor = sgfHireExpMin;
	nExp = (int)(nExp * fFactor);
	if (nExp <= 0)
		return;
	if (nExp > 500)
		nExp = 500;
	dwTotal = nOld + nExp;
	nNextLevel = nLevel + 1;
	dwMax = MonsterKillsLogCalcExperience(nNextLevel, ((DWORD *)ptHireling)[7]);
	if (dwTotal > dwMax)
		dwTotal = dwMax;
	StatsUnitSetValue(hHireling, STATS_EXPERIENCE, dwTotal);
	SCmdSendUnitStatDelta(SUnitGetClient(hPlayer), hHireling, STATS_EXPERIENCE, nOld, dwTotal);
	if (dwTotal >= dwMax)
	{
		MonsterAIHirelingLevelUp(ptGame, hPlayer, hHireling, nNextLevel);
		MonsterAIHirelingSendStats(ptGame, hPlayer, 0);
		SUnitSetEvent(hHireling, EVENT_5A, hPlayer);
	}
}

void __fastcall SUnitDmgShareExp(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	PARTYEXP *ptShare;
	int nMonLevel;
	int nLevel;
	int nExp;

	ptShare = (PARTYEXP *)pArg;
	nMonLevel = ptShare->nMonLevel;
	if (SUnitIsDead(hPlayer))
		return;
	if (hPlayer == ptShare->hPlayer)
		return;
	if (DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPlayer)) != ptShare->dwLevelId)
		return;
	if (hPlayer->dwMode == PLRMODE_DEATH || hPlayer->dwMode == PLRMODE_DEAD)
		return;
	nLevel = StatsUnitGetValue(hPlayer, STATS_LEVEL);
	nExp = ptShare->nExp * nLevel;
	SUnitDmgAddExp(ptGame, hPlayer, nLevel, nMonLevel, nExp);
}

DWORD __fastcall SUnitDmgEvade(UNIT *hAttacker, UNIT *hTarget, BOOL bMissile)
{
	DWORD dwResult;
	int nChance;
	int nRoll;

	dwResult = 0;
	if (hTarget->eType != UNIT_PLAYER)
		return 0;
	if (hTarget->dwMode == PLRMODE_RUN || hTarget->dwMode == PLRMODE_WALK)
	{
		if (StatsGetState(hTarget, STATE_44))
		{
			nChance = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(hTarget, (SKILL *)SkillsFindByKey(hTarget, SKILL_1D, -1), 1), SKILL_1D);
			nRoll = (int)SeedRand(&hTarget->tSeed, 100);
			DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "evades");
			if (nRoll < nChance)
				dwResult = 8;
		}
	}
	else if (StatsGetState(hTarget, STATE_9B))
	{
		DWORD nClass;

		COMPOSITGetUnitWeaponClass(hTarget, hTarget->ptInventory, &nClass, -1, TRUE);
		if (nClass == WEAPONCLASS_D)
		{
			nChance = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(hTarget, (SKILL *)SkillsFindByKey(hTarget, SKILL_107, -1), 1), SKILL_107);
			if ((int)SeedRand(&hTarget->tSeed, 100) < nChance)
				dwResult = 16;
		}
	}
	else if (!bMissile)
	{
		if (StatsGetState(hTarget, STATE_41))
		{
			nChance = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(hTarget, (SKILL *)SkillsFindByKey(hTarget, SKILL_D, -1), 1), SKILL_D);
			nRoll = (int)SeedRand(&hTarget->tSeed, 100);
			DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "dodges");
			if (nRoll < nChance)
				dwResult = 4;
		}
	}
	else
	{
		if (StatsGetState(hTarget, STATE_42))
		{
			nChance = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(hTarget, (SKILL *)SkillsFindByKey(hTarget, SKILL_12, -1), 1), SKILL_12);
			nRoll = (int)SeedRand(&hTarget->tSeed, 100);
			DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nChance, nRoll, "avoids");
			if (nRoll < nChance)
				dwResult = 2;
		}
	}
	return dwResult;
}

DWORD __fastcall SUnitDmgBlock(UNIT *hAttacker, UNIT *hTarget, BOOL bMissile, BOOL bBlock)
{
	int nBlock;
	int nRoll;

	nBlock = UnitCalcBlockChance(hTarget);
	if (nBlock && bBlock)
	{
		if (hTarget->eType == UNIT_PLAYER && UnitTestModeGroup(hTarget) && hTarget->dwMode != PLRMODE_WALK)
			nBlock /= 3;
		nRoll = (int)SeedRand(&hTarget->tSeed, 100);
		DebugRoll(SUnitGetGame(hAttacker), hAttacker, hTarget, nBlock, nRoll, "blocks");
		if (nRoll < nBlock)
			return 1;
		else
			return SUnitDmgEvade(hAttacker, hTarget, bMissile);
	}
	else
		return SUnitDmgEvade(hAttacker, hTarget, bMissile);
}

BOOL __fastcall SUnitDmgSplash(GAME *ptGame, UNIT *hSource, int nX, int nY, int nRadius, DAMAGE *ptDamage, BOOL bOwner, BOOL bOwnerOwner, PFNSPLASHTEST pfnCallBack  , DWORD dwFlags)
{
	UNITFINDDATA tFind;
	UNITFINDARGS tArgs;
	DAMAGE tDamage;
	GAMEROOM *hRoom;
	UNIT *hOwner;
	UNIT *hOwnerOwner;
	BOOL bResult;
	int i;

	bResult = FALSE;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hSource);
	hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nY);
	if (!dwFlags)
		dwFlags = 1411;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = dwFlags;
	tArgs.nDistance = nRadius;
	tArgs.nX = nX;
	tArgs.nY = nY;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRadius, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	hOwner = SUnitGetOwner(ptGame, hSource);
	hOwnerOwner = hOwner ? SUnitGetOwner(ptGame, hOwner) : NULL;
	if (!hOwner)
	{
		UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
		return FALSE;
	}
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (hOwnerOwner == tFind.phUnitsArray[i] && !bOwnerOwner)
			continue;
		if (hOwner == tFind.phUnitsArray[i] && !bOwner)
			continue;
		if (!SUnitIsHostile(ptGame, hOwner, tFind.phUnitsArray[i]))
			continue;
		if (!SkillsAddFieldB(nX, nY, tFind.phUnitsArray[i], 2053))
			continue;
		tDamage = *ptDamage;
		if (pfnCallBack)
		{
#line 3149
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnCallBack), "pfnCallBack");
			if (pfnCallBack(ptGame, hSource, tFind.phUnitsArray[i]))
			{
				MissModeApplyDamage(ptGame, hSource, tFind.phUnitsArray[i], &tDamage);
				bResult = TRUE;
			}
		}
		else
		{
			MissModeApplyDamage(ptGame, hSource, tFind.phUnitsArray[i], &tDamage);
			bResult = TRUE;
		}
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	return bResult;
}

void __fastcall SUnitDmgSkillDamage(UNIT *hUnit, int nSkill, int nLevel, DAMAGE *ptDamage, int nPercent, int nAdd)
{
	SKILLSTXT *ptSkill;
	int nBonus;
	int nMin;
	int nMax;
	int nRoll;
	int nLength;

	ptSkill = (SKILLSTXT *)DataTblsGetSkill(nSkill);
	nBonus = SkillsCalcLevDamage(ptSkill->nSkillId, nLevel);
	nMin = (ptSkill->MinDam + nBonus) << ptSkill->HitShift;
	nMax = (ptSkill->MaxDam + nBonus) << ptSkill->HitShift;
	ptDamage->nPhysicalDamage = SUnitDmgRollDamage(hUnit, FALSE, nMin, nMax, nPercent, nAdd);
	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = (ptSkill->EMin + nBonus) << ptSkill->HitShift;
	nMax = (ptSkill->EMax + nBonus) << ptSkill->HitShift;
	if (nMax - nMin)
		nRoll = (int)SeedRand(&hUnit->tSeed, nMax - nMin);
	else
		nRoll = 0;
	nMin += nRoll;
	nLength = SkillsGetELevLen(nSkill, nLevel) * nLevel + ptSkill->ELen;
	if (!nMin && !nLength)
		return;
	switch (ptSkill->EType)
	{
	case 1:
		ptDamage->nFireDamage = nMin;
		break;
	case 2:
		ptDamage->nLightningDamage = nMin;
		break;
	case 3:
		ptDamage->nMagicDamage = nMin;
		break;
	case 4:
		ptDamage->nColdDamage = nMin;
		ptDamage->nColdLength = nLength;
		break;
	case 5:
		ptDamage->nPoisonDamage = nMin;
		ptDamage->nPoisonLength = nLength;
		break;
	case 11:
		ptDamage->nBurnDamage = nMin;
		ptDamage->nBurnLength = nLength;
		break;
	}
}
