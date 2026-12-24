#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\Skills.cpp"

#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../GUILDS/Guilds.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrModes.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillAma.h"
#include "SkillAss.h"
#include "SkillBar.h"
#include "SkillDruid.h"
#include "SkillEMonst.h"
#include "SkillItem.h"
#include "SkillMonst.h"
#include "SkillNec.h"
#include "SkilPal.h"
#include "Skills.h"
#include "SkillSor.h"
enum { NUM_COMMON_SKILLS = 6 };
enum { NUM_SKILL_CLASSES = 10 };
enum { MISSILEARRAY_TABLE_LENGTH = 7 };
#define NUM_SKILLS				319
#define PLRCLASS_DRUID			5
#define PLRCLASS_ASSASSIN		6
#define STAT_DURABILITY			72
#define STAT_CHARGEDSKILL_FIRST	204
#define STAT_CHARGEDSKILL_LAST	213
#define STAT_PROGRESSIVE_TOHIT	325
#define STATE_LIFEFORMANA		114
#define UNIT_STATE_SKILLDELAY	121
#define STATE_WEREWOLF			139
#define STATE_WEREBEAR			140
#define STATE_BLADESHIELD		158
#define STATE_FADE				159
#define MAX_MISSILE_DISTANCE	100
#define UNIT_ITEM				4
#define SKILLPAGE_LIGHTNING		2
#define STAT_NEWSKILLS			5
#define STAT_MANA				8
#define STAT_TOHIT				19
#define STAT_MINDAMAGE			21
#define STAT_MAXDAMAGE			22
#define STAT_FIRERESIST			39
#define STAT_LIGHTRESIST		41
#define STAT_COLDRESIST			43
#define STAT_43					67
#define STAT_QUANTITY			70
#define STAT_7D					125
#define STAT_ITEMAURA_BLESSEDAIM	151
#define STAT_ITEMAURA_DEFIANCE	152
#define STAT_9D					157
#define STATE_LIGHTNINGMASTERY	72
#define STATE_THUNDERSTORM		38
#define EVENT_AITHINK			2
#define EVENT_PERIODIC			8
#define EVENT_AURA				9
#define EVENT_STATEEND			12
#define BODYLOC_RARM			4
#define BODYLOC_LARM			5
#define ITEMTYPE_THROWING		38
#define ITEMTYPE_1B				27
#define ITEMTYPE_23				35
#define MISSFLAG_POSITION		1
#define MISSFLAG_TARGETABS		32
#define MISSFLAG_ARRIVE			1024
#define MISSFLAG_STAT13			4096
#define MISSFLAG_TARGETREL		2
#define MISSFLAG_VELOCITY		4
#define LEVEL_27				39
#define STATE_55				85
#define STATE_STUNNED			21
#define UNIT_STATE_UNINTERRUPTABLE	54
#define EVENT_SKILLCHANGE		23
#define UNIT_OBJECT				2
#define NUM_NOVA_MISSILES		64
#define MAX_SKILL_LEVEL			20

typedef BOOL (__fastcall *PFNSKILLCLASSFN)(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel);

typedef void (__fastcall *PFNSKILLPASSON)(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);

struct SKILLRANGE
{
 	int			nStart;
 	int			nCount;
};
typedef struct SKILLRANGE SKILLRANGE;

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

static const int sganMissileArraySignX[4] = { -1, 1, 1, -1 };
static const int sganMissileArraySignY[4] = { -1, -1, 1, 1 };
static const int sganMissileArrayA[MISSILEARRAY_TABLE_LENGTH] = { 18, 20, 17, 20, 15, 19, 18 };
static const int sganMissileArrayB[MISSILEARRAY_TABLE_LENGTH] = { 8, 2, 11, 4, 13, 6, 9 };
static const int sganMissileArrayAxisX[MISSILEARRAY_TABLE_LENGTH + 1] = { 20, -20, 0, 0, 14, -14, -14, 14 };
static const int sganMissileArrayAxisY[MISSILEARRAY_TABLE_LENGTH + 1] = { 0, 0, 20, -20, 14, 14, -14, -14 };

static PFNSKILLFN sgppfnCommonSkillChart[NUM_COMMON_SKILLS][2] =
{
	{ SkillsAttackStart, SkillsAttack },
	{ SkillsKickStart, SkillsUseHit },
	{ NULL, SkillsThrow },
	{ SkillsUnsummonStart, SkillsUnsummon },
	{ NULL, SkillsLeftHandThrow },
	{ SkillsAttackStart, SkillsLeftHandSwing },
};

static PFNSKILLCLASSFN sgpfnSkillPassOn[NUM_SKILL_CLASSES][2] =
{
	{ SkillsAmaStart, SkillsAmaUse },
	{ SkillsSorStart, SkillsSorUse },
	{ SkillsNecStart, SkillsNecUse },
	{ SkillsPalStart, SkillsPalUse },
	{ SkillsBarStart, SkillsBarUse },
	{ SkillsMonstStart, SkillsMonstUse },
	{ SkillsItemStart, SkillsItemUse },
	{ SkillsDruidStart, SkillsDruidUse },
	{ SkillsAssStart, SkillsAssUse },
	{ SkillsEMonstStart, SkillsEMonstUse },
};

struct SKILLSTATEROW
{
 	int			nSkill;
 	int			nState;
 	PFNSKILLPASSON	pfnPassOn;
};
typedef struct SKILLSTATEROW SKILLSTATEROW;

static SKILLSTATEROW sgtSkillStates[] =
{
	{ 98, 33, SkillsMightAffect },
	{ 99, 34, NULL },
	{ 100, 3, SkillsResistFireAffect },
	{ 102, 35, NULL },
	{ 103, 36, NULL },
	{ 104, 37, SkillsDefianceAffect },
	{ 105, 4, SkillsResistColdAffect },
	{ 108, 40, SkillsBlessedAimAffect },
	{ 115, 41, SkillsVigorAffect },
	{ 110, 5, SkillsResistLightningAffect },
	{ 113, 42, SkillsConcentrationAffect },
	{ 114, 43, NULL },
	{ 109, 45, NULL },
	{ 118, 46, NULL },
	{ 119, 47, NULL },
	{ 120, 48, SkillsMeditationAffect },
	{ 122, 49, NULL },
	{ 124, 50, NULL },
	{ 123, 28, NULL },
	{ 125, 8, SkillsSalvationAffect },
	{ 296, 147, NULL },
	{ 297, 148, NULL },
	{ 298, 149, NULL },
};
static int sgnSkillStates = sizeof(sgtSkillStates) / sizeof(sgtSkillStates[0]);

UNIT * __fastcall SkillsFindNearest(GAME *ptGame, UNIT *hUnit, int nRange, PFNSKILLUNITTEST pfnTest)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	GAMEROOM *hRoom;
	UNIT *hNearest;
	int nX;
	int nY;
	int nBest;
	int nDX;
	int nDY;
	int nDistance;
	int i;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	hNearest = NULL;
	nBest = nRange * nRange * 4;
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1923;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	tArgs.pFieldPair = (DWORD *)FieldTblsAllocPair();
	FieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (!pfnTest(ptGame, tFind.phUnitsArray[i]))
			continue;
		if (!SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
			continue;
		nDX = (int)UnitGetX(tFind.phUnitsArray[i]) - nX;
		nDY = (int)UnitGetY(tFind.phUnitsArray[i]) - nY;
		nDistance = nDY * nDY + nDX * nDX;
		if (nDistance < nBest)
		{
			nBest = nDistance;
			hNearest = tFind.phUnitsArray[i];
		}
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	FieldTblsFreePair(tArgs.pFieldPair);
	return hNearest;
}

BOOL __fastcall SkillsUseMana(GAME *ptGame, UNIT *hUnit)
{
	SKILLSTXT *ptData;
	UNIT *hItem;
	SKILL *hSkill;
	int nItemId;
	int nSkillId;
	int nStatId;
	int nPacked;
	int nSkill;
	int nSkillLevel;
	int nCharges;
	int nMaxCharges;
	int nLevel;
	int nMana;

	if (hUnit->eType != UNIT_PLAYER)
		return TRUE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill)
		return FALSE;
	nItemId = SkillsGetNodeItemId(hSkill);
	if (nItemId != -1)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, nItemId);
		if (!hItem)
			return FALSE;
		nSkillId = (int)SkillsGetNodeType(hSkill);
		for (nStatId = STAT_CHARGEDSKILL_FIRST; nStatId <= STAT_CHARGEDSKILL_LAST; nStatId++)
		{
			nPacked = StatsUnitGetValue(hItem, nStatId);
			if (!nPacked)
				return FALSE;
			ITEMSUnpackCharges(nPacked, &nSkill, &nSkillLevel, &nCharges, &nMaxCharges);
			if (nSkill == nSkillId)
			{
				if (!nCharges)
					return FALSE;
				nCharges--;
				if (nCharges < 0)
					nCharges = 0;
				if (!ITEMSSetCharges(hItem, nStatId, nPacked, nCharges, 0, 64))
					return FALSE;
				SkillsUpdateItemSkills(hUnit, hItem, FALSE);
				SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, nStatId, StatsUnitGetValue(hItem, nStatId));
				if (nCharges <= 0)
					SkillsSetCurrent(hUnit, (SKILL *)UnitGetLeftSkill(hUnit) == hSkill, SKILL_ATTACK, -1);
				return TRUE;
			}
		}
		return FALSE;
	}
	ptData = (SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1) - 1;
	if (!ptData->mana && !ptData->lvlmana)
		return FALSE;
#line 159
	D2ASSERT(ptData);
	if (nLevel < 0)
		nLevel = 0;
	nMana = (ptData->lvlmana * nLevel + ptData->mana) << ptData->manashift;
	switch ((int)SkillsGetNodeType(hSkill))
	{
	default:
		if (nMana < 256)
			nMana = 256;
		break;
	case SKILL_AMAZON_START:
	case SKILL_INFERNO:
	case SKILL_ARCTIC_BLAST:
	case SKILL_BLADE_FURY:
		if (nMana < 0)
			nMana = 0;
		break;
	}
	if (StatsGetState(hUnit, STATE_LIFEFORMANA))
		return SkillsSpendLife(hUnit, nMana);
	if (StatsUnitGetValue(hUnit, STAT_MANA) >= nMana)
	{
		StatsUnitAddValue(hUnit, STAT_MANA, -nMana);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsSpendMana(UNIT *hUnit, int nMana)
{
	if (hUnit->eType != UNIT_PLAYER)
		return TRUE;
	if (StatsGetState(hUnit, STATE_LIFEFORMANA))
		return SkillsSpendLife(hUnit, nMana);
	if (StatsUnitGetValue(hUnit, STAT_MANA) >= nMana)
	{
		StatsUnitAddValue(hUnit, STAT_MANA, -nMana);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsHasMana(UNIT *hUnit)
{
	SKILLSTXT *ptData;
	SKILL *hSkill;
	int nLevel;
	int nMana;

	if (hUnit->eType != UNIT_PLAYER)
		return TRUE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill)
		return FALSE;
	if (SkillsGetNodeItemId(hSkill) != -1)
		return ((SKILLNODE *)hSkill)->nCharges > 0;
	ptData = (SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1) - 1;
#line 263
	D2ASSERT(ptData);
	if (nLevel < 0)
		nLevel = 0;
	nMana = (ptData->lvlmana * nLevel + ptData->mana) << ptData->manashift;
	switch ((int)SkillsGetNodeType(hSkill))
	{
	case SKILL_WEREWOLF:
	case SKILL_WEREBEAR:
		if (StatsGetState(hUnit, STATE_WEREWOLF) || StatsGetState(hUnit, STATE_WEREBEAR))
			return TRUE;
		break;
	}
	return StatsUnitGetValue(hUnit, STAT_MANA) >= nMana;
}

UNITFINDDATA * __fastcall SkillsFindUnits(GAME *ptGame, UNIT *hUnit, int nRange, int nX, int nY)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA *ptFind;
	GAMEROOM *hRoom;
	int i;

#line 293
	ptFind = (UNITFINDDATA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(UNITFINDDATA));
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1411;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	UnitFindsInit(ptGame->pMemPool, ptFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(ptFind);
	return ptFind;
}

void __fastcall SkillsFreeUnits(GAME *ptGame, UNITFINDDATA *ptFind)
{
	UnitFindsFreeArray((UNITFINDSRECORD *)ptFind);
#line 319
	D2FREEPOOL(ptGame->pMemPool, ptFind);
}

BOOL __fastcall SkillsUseHit(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	return TRUE;
}

void __fastcall SkillsStateRemove(UNIT *hUnit, DWORD dwState)
{
	if (SUnitIsDead(hUnit) && StatsUnitTestStateKept(hUnit, dwState))
		return;
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
}

void * __fastcall SkillsSetState(SKILLSTATE *ptData)
{
	MONSTATSTXT *ptMonStats;
	GAME *ptGame;
	STATLIST *hList;
	DWORD dwFlags;
	DWORD dwListFlags;
	int nPercent;
	BOOL bFound;
	BOOL bStat;
	BOOL bFade;
	int nOld;
	int nEnd;
	int nValue;
	int nLevel;
	DWORD dwState;

	dwState = ptData->dwState;
	dwFlags = 0;
	if (StatsTestStateSharedList(dwState))
		dwFlags = 32;
	if (StatsTestStateOwned(dwState))
		dwFlags |= 2048;
	dwListFlags = dwFlags;
	ptGame = SUnitGetGame(ptData->hTarget);
	if (ptData->hTarget->eType == UNIT_MONSTER)
	{
		ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(ptData->hTarget->dwClassId);
		if (ptMonStats)
		{
			if (ptMonStats->bIsNPC)
				return NULL;
			if (!ptMonStats->bIsAtt)
				return NULL;
		}
	}
	bFade = StatsGetState(ptData->hTarget, STATE_FADE) && (dwFlags & 32);
	if (bFade)
	{
		nLevel = (int)SkillsCalcNodeLevel(ptData->hTarget, (SKILL *)SkillsFindByKey(ptData->hTarget, SKILL_FADE, -1), 0);
		nPercent = SkillsCalcCurveParamThree(nLevel, SKILL_FADE);
		ptData->nDuration = nPercent * ptData->nDuration / 100;
	}
	UnitRoomAddToChangedList(ptData->hTarget);
	if (dwFlags)
		hList = (STATLIST *)StatsFindListByMask(ptData->hTarget, dwFlags);
	else
		hList = (STATLIST *)StatsFindListByState(ptData->hTarget, ptData->dwState);
	bFound = FALSE;
	bStat = StatsTestStateStoresStat(ptData->dwState);
	nOld = 0;
	if (hList)
	{
		if (StatsGetListState(hList) == ptData->dwState)
		{
			bFound = TRUE;
			if (bStat)
				nOld = (int)StatsListGetValueA(hList, ptData->dwStatId);
		}
		StatsUnitUnlinkList(ptData->hTarget, hList);
		StatsListFree(hList);
	}
	StatsUnitSetActiveStateBit(ptData->hTarget, ptData->dwState, 1);
	if (bFound && (!bStat || ptData->nStatValue == nOld))
		StatsUnitSetActiveStateValue(ptData->hTarget, ptData->dwState, 0);
	nEnd = 0;
	if (ptData->nDuration)
	{
		dwListFlags |= 2;
		nEnd = ptGame->nFrame + ptData->nDuration;
		EventAdd(ptGame, ptData->hTarget, EVENT_STATEEND, nEnd);
	}
	hList = (STATLIST *)StatsAllocList(ptData->hTarget->pMemPool, dwListFlags, nEnd, ptData->hSource->eType, ptData->hSource->dwId);
	StatsSetListState(hList, ptData->dwState);
	if (bStat)
	{
		nValue = ptData->nStatValue;
		switch (ptData->nSkill)
		{
		case SKILL_SALVATION:
			StatsListSetValueB(hList, STAT_FIRERESIST, nValue);
			StatsListSetValueB(hList, STAT_COLDRESIST, nValue);
			StatsListSetValueB(hList, STAT_LIGHTRESIST, nValue);
			break;
		case SKILL_FETISHAURA:
			StatsListSetValueB(hList, STAT_43, nValue);
			break;
		default:
			StatsListSetValueB(hList, ptData->dwStatId, nValue);
			break;
		}
	}
	StatsUnitLinkList(ptData->hTarget, hList);
	if (!ptData->pfnRemove)
	{
		StatsSetListRemoveCallback(hList, SkillsStateRemove);
		return (void *)hList;
	}
#line 455
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptData->pfnRemove), "ptData->pfnRemove");
	StatsSetListRemoveCallback(hList, (void (__fastcall *)(UNIT *,unsigned long))ptData->pfnRemove);
	return (void *)hList;
}

void * __fastcall SkillsSetSkillState(UNIT *hSource, UNIT *hTarget, int nSkill, int nLevel, int nStat, int nState, PFNSTATEREMOVE pfnRemove)
{
	SKILLSTATE tData;
	SKILLSTXT *ptSkillsTxt;
	int i;

	ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(nSkill);
	memset(&tData, 0, sizeof(tData));
	tData.hSource = hSource;
	tData.hTarget = hTarget;
	tData.nSkill = nSkill;
	tData.nLevel = nLevel;
	tData.nDuration = ptSkillsTxt->Param[1] * nLevel;
	tData.dwStatId = (DWORD)nStat;
	tData.nStatValue = ptSkillsTxt->Param[2] * (nLevel - 1) + ptSkillsTxt->Param[0];
	tData.dwState = (DWORD)nState;
	tData.pfnRemove = (DWORD)pfnRemove;
	if (pfnRemove)
	{
#line 485
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnRemove), "pfnRemove");
	}
	return SkillsSetState(&tData);
}

__inline int __fastcall SkillsUseQuantity(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	int nQuantity;
	int nMaxDurability;

	if (!hItem)
		return 0;
	nQuantity = StatsUnitGetValue(hItem, STAT_QUANTITY) - 1;
	if (nQuantity < 0)
		nQuantity = 0;
	StatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
	ITEMSStartReplenish(ptGame, hItem);
	SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, STAT_QUANTITY, (DWORD)nQuantity);
	nMaxDurability = StatsUnitCalcMaxDurability(hItem);
	if (StatsUnitGetValue(hItem, STAT_DURABILITY) != nMaxDurability)
	{
		StatsUnitSetValue(hItem, STAT_DURABILITY, nMaxDurability);
		SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, STAT_DURABILITY, (DWORD)nMaxDurability);
	}
	return nQuantity + 1;
}

UNIT * __fastcall SkillsCreateMissile(GAME *ptGame, int nMissile, UNIT *hUnit, int nLevel, int nOffsetX, int nOffsetY, int nTargetX, int nTargetY, BOOL bUseQuantity)
{
	MISSILECREATE tCreateMissile;
	UNIT *hTarget;
	PATH *ptPath;
	int nValue;
	int i;

	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = MISSFLAG_TARGETABS | MISSFLAG_POSITION;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.nX = (int)UnitGetX(hUnit) + nOffsetX;
	tCreateMissile.nY = (int)UnitGetY(hUnit) + nOffsetY;
	tCreateMissile.eMissile = nMissile;
	tCreateMissile.nLevel = nLevel;
	if (nTargetX && nTargetY)
	{
		tCreateMissile.nDX = nTargetX;
		tCreateMissile.nDY = nTargetY;
	}
	else
	{
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			tCreateMissile.nDX = (int)UnitGetX(hTarget);
			tCreateMissile.nDY = (int)UnitGetY(hTarget);
		}
		else
		{
			ptPath = hUnit->ptPath;
			tCreateMissile.nDX = (int)PathGetTargetX(ptPath);
			tCreateMissile.nDY = (int)PathGetTargetY(ptPath);
		}
		if (!tCreateMissile.nDX || !tCreateMissile.nDY)
			return NULL;
	}
#line 567
	D2ASSERT(tCreateMissile.nDX && tCreateMissile.nDY);
	if (hUnit->eType == UNIT_MONSTER)
	{
		nValue = StatsUnitGetValue(hUnit, STAT_TOHIT);
		if (nValue)
		{
			tCreateMissile.nToHit = nValue;
			tCreateMissile.dwFlags |= MISSFLAG_STAT13;
		}
	}
	if (hUnit && bUseQuantity && hUnit->eType == UNIT_PLAYER && SkillsUseThrowQuantity(ptGame, hUnit) <= 0)
		return NULL;
	return MissilesCreate(ptGame, &tCreateMissile);
}

UNIT * __fastcall SkillsCreateMissileAt(GAME *ptGame, UNIT *hUnit, int nLevel, int nMissile, int nX, int nY)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	int i;

	void		* cX_ptPath;
	if (!hUnit)
		return NULL;
	if (!nX && !nY)
	{
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			nX = (int)UnitGetX(hTarget);
			nY = (int)UnitGetY(hTarget);
		}
		else
		{
			cX_ptPath = hUnit->ptPath;
			nX = (int)PathGetTargetX((PATH *)cX_ptPath);
			nY = (int)PathGetTargetY((PATH *)cX_ptPath);
		}
		if (!nX && !nY)
			return NULL;
	}
	if (UnitUtilGetDistance(hUnit, nX, nY) > MAX_MISSILE_DISTANCE)
		return NULL;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	return MissilesCreate(ptGame, &tCreate);
}

UNIT * __fastcall SkillsThrowMissile(GAME *ptGame, int nMissile, UNIT *hUnit, int nLevel, BOOL bUseQuantity)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	int i;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_ARRIVE | MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = nMissile;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		tCreate.nDX = (int)UnitGetX(hTarget);
		tCreate.nDY = (int)UnitGetY(hTarget);
	}
	else
	{
		tCreate.nDX = (int)PathGetTargetX(hUnit->ptPath);
		tCreate.nDY = (int)PathGetTargetY(hUnit->ptPath);
	}
	if (hUnit && bUseQuantity && hUnit->eType == UNIT_PLAYER && SkillsUseThrowQuantity(ptGame, hUnit) <= 0)
		return NULL;
	return MissilesCreate(ptGame, &tCreate);
}

int __fastcall SkillsUseThrowQuantity(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hWeapon;
	INVENTORY *pInventory;
	UNIT *hItem;
	BOOL bSameHand;

	if (hUnit->eType != UNIT_PLAYER)
		return 0;
	hWeapon = (UNIT *)UnitGetActiveWeapon(hUnit, 1);
	bSameHand = TRUE;
	if (ITEMSIsA(hWeapon, ITEMTYPE_1B) || ITEMSIsA(hWeapon, ITEMTYPE_23))
		bSameHand = FALSE;
	pInventory = (INVENTORY *)hUnit->ptInventory;
	hItem = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_RARM);
	if (hItem && (!bSameHand || hItem == hWeapon) && (ITEMSGetTypeStackable(hItem) || ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, STAT_7D)))
		return SkillsUseQuantity(ptGame, hUnit, (UNIT *)hItem);
	hItem = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_LARM);
	if (hItem && (!bSameHand || hItem == hWeapon) && (ITEMSGetTypeStackable(hItem) || ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, STAT_7D)))
		return SkillsUseQuantity(ptGame, hUnit, (UNIT *)hItem);
	return 0;
}

BOOL __fastcall SkillsHasThrowQuantity(UNIT *hUnit)
{
	UNIT *hWeapon;
	INVENTORY *pInventory;
	UNIT *hItem;
	UNIT *hOther;
	BOOL bSameHand;

	if (hUnit->eType != UNIT_PLAYER)
		return TRUE;
	hWeapon = (UNIT *)UnitGetActiveWeapon(hUnit, 1);
	bSameHand = TRUE;
	if (ITEMSGetShoots(hWeapon))
	{
		bSameHand = FALSE;
		if (!SkillsGetNodeType((SKILL *)UnitGetSkillThirdCached(hUnit)) && StatsGetTotalValue(hWeapon, STAT_9D))
			return TRUE;
	}
	pInventory = (INVENTORY *)hUnit->ptInventory;
	hItem = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_RARM);
	if (hItem && (!bSameHand || hItem == hWeapon) && (ITEMSGetTypeStackable(hItem) || ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, STAT_7D)))
		return ITEMSValidateQuantity(hItem);
	hOther = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_LARM);
	if (hOther && (!bSameHand || hOther == hWeapon) && (ITEMSGetTypeStackable(hOther) || ITEMSGetTypeThrowable(hOther) || StatsGetTotalValue(hOther, STAT_7D)))
		return ITEMSValidateQuantity(hOther);
	return FALSE;
}

BOOL __fastcall SkillsAttackStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	UNIT *hWeapon;
	int i;

	hUnit->nAnimPos = (int)(UnitGetWClassModeValue(hUnit) << 8);
	if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == PLRCLASS_DRUID)
	{
		if (StatsGetState(hUnit, STATE_WEREWOLF))
			return SkillsWerewolfAttackStart(ptGame, hUnit, nLevel);
		if (StatsGetState(hUnit, STATE_WEREBEAR))
			return SkillsWerebearAttackStart(ptGame, hUnit, nLevel);
	}
	if (COMPOSITIsRangedAttack(hUnit))
	{
		if (!SkillsHasThrowQuantity(hUnit)) { PlrModeWearWeapons(ptGame, hUnit); PlrModeBreakItems(ptGame, hUnit); return FALSE; }
		return TRUE;

	}
	hWeapon = (UNIT *)UnitGetActiveWeapon(hUnit, 1);
	if (hWeapon && ITEMSGetType(hWeapon) == ITEMTYPE_THROWING)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
	{
		SkillsItemApplyPassiveMods(ptGame, hUnit, NULL, 1, NULL, 0, TRUE);
		return FALSE;
	}
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, StatsUnitGetValue(hUnit, STAT_PROGRESSIVE_TOHIT));
	SkillsAssChargeDamage(hUnit, &tDamage);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsAttack(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	DAMAGE *ptDamage;
	int nMissile;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == PLRCLASS_DRUID && (StatsGetState(hUnit, STATE_WEREWOLF) || StatsGetState(hUnit, STATE_WEREBEAR)))
		return SkillsUseHit(ptGame, hUnit, nLevel);
	ptDamage = SUnitDmgFindHeld(hUnit, hTarget);
	if (ptDamage)
		SkillsAssChargeRelease(ptGame, hUnit, ptDamage);
	if (COMPOSITIsRangedAttack(hUnit))
	{
		nMissile = (int)SkillsGetRangedAttackCost(hUnit);
		switch (nMissile)
		{
		case MISSILE_ARROW:
		case MISSILE_BOLT:
		case MISSILE_EXPLODINGARROW:
			SkillsCreateMissile(ptGame, nMissile, hUnit, nLevel, 0, 0, 0, 0, TRUE);
			return TRUE;
		case MISSILE_MAGICARROW:
			SkillsCreateMissile(ptGame, MISSILE_MAGICARROW, hUnit, nLevel, 0, 0, 0, 0, FALSE);
			return TRUE;
		}
	}
	else if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	return TRUE;
}

void __fastcall SkillsThrowDamage(UNIT *hUnit, UNIT *hMissile, UNIT *hItem)
{
	int nMin;
	int nMax;
	int nToHit;
	int nValue;

	if (!hMissile)
		return;
	nMin = StatsUnitGetValue(hMissile, STAT_MINDAMAGE);
	nMax = StatsUnitGetValue(hMissile, STAT_MAXDAMAGE);
	nToHit = StatsUnitGetValue(hMissile, STAT_TOHIT);
	nValue = SkillsGetItemSkillValue(hUnit, 0, hItem, 0, 0);
	nMin += nValue * nMin / 100;
	nMax += nValue * nMax / 100;
	nValue = SkillsGetItemSkillValue(hUnit, 0, hItem, 0, 1);
	StatsUnitSetValue(hMissile, STAT_MINDAMAGE, nMin);
	StatsUnitSetValue(hMissile, STAT_MAXDAMAGE, nMax);
	StatsUnitSetValue(hMissile, STAT_TOHIT, nValue + nToHit);
}

BOOL __fastcall SkillsThrow(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	INVENTORY *pInventory;
	UNIT *hItem;
	int nBodyLoc;
	int nFound;
	int nMissile;
	UNIT *hMissile;

	pInventory = (INVENTORY *)hUnit->ptInventory;
	hItem = 0;
	if (INVENTORYGetWeapon(pInventory, &hItem, &nBodyLoc, &nFound))
	{
		if (!nFound)
		{
			if (nBodyLoc == BODYLOC_LARM)
				hItem = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_RARM);
			else
				hItem = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_LARM);
		}
		if (!ITEMSGetTypeThrowable(hItem) && !StatsGetTotalValue(hItem, STAT_7D))
			return FALSE;
	}
	if (!hItem)
		return FALSE;
	hUnit->dwFlags0 |= 64;
	nMissile = (int)ITEMSGetTypeMissileType(hItem);
	if (ITEMSGetType(hItem) == ITEMTYPE_THROWING)
		hMissile = SkillsThrowMissile(ptGame, nMissile, hUnit, nLevel, TRUE);
	else
		hMissile = SkillsCreateMissile(ptGame, nMissile, hUnit, nLevel, 0, 0, 0, 0, TRUE);
	SkillsThrowDamage(hUnit, hMissile, (UNIT *)hItem);
	return TRUE;
}

BOOL __fastcall SkillsKickStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	SKILLSTXT *ptSkillsTxt;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(SKILL_KICK);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = 9;
	tDamage.dwFlags0 = 2;
	tDamage.nPhysicalDamage = ptSkillsTxt->MinDam << ptSkillsTxt->HitShift;
	tDamage.dwHitClass = 1;
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsUnsummonStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	SKILL *hSkill;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || hTarget->eType != UNIT_MONSTER || AiGetOwner(hTarget) != hUnit)
		return FALSE;
	switch (PlayerPetsGetType(hUnit, hTarget->dwId))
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
		hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
		if (!hSkill)
			return FALSE;
		SkillsSetNodeScratchC(hSkill, hTarget->dwId);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsUnsummon(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill)
		return FALSE;
	PlayerPetsRemove(ptGame, hUnit, SkillsGetNodeScratchC(hSkill), TRUE);
	return TRUE;
}

BOOL __fastcall SkillsLeftHandSwing(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (COMPOSITIsRangedAttack(hUnit))
	{
		SkillsCreateMissile(ptGame, MISSILE_ARROW, hUnit, nLevel, 0, 0, 0, 0, TRUE);
		return TRUE;
	}
	if (hTarget)
	{
		SkillsAssChargeRelease(ptGame, hUnit, SUnitDmgFindHeld(hUnit, hTarget));
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	}
	return TRUE;
}

BOOL __fastcall SkillsLeftHandThrow(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	INVENTORY *pInventory;
	UNIT *hItem;
	int nBodyLoc;
	int nFound;
	int nMissile;
	UNIT *hMissile;

	pInventory = (INVENTORY *)hUnit->ptInventory;
	hItem = 0;
	if (INVENTORYGetWeapon(pInventory, &hItem, &nBodyLoc, &nFound))
	{
		if (nFound)
		{
			if (nBodyLoc == BODYLOC_LARM)
				hItem = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_RARM);
			else
				hItem = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_LARM);
		}
		if (!ITEMSGetTypeThrowable(hItem) && !StatsGetTotalValue(hItem, STAT_7D))
			return FALSE;
	}
	if (!hItem)
		return FALSE;
	nMissile = (int)ITEMSGetTypeMissileType(hItem);
	if (ITEMSGetType(hItem) == ITEMTYPE_THROWING)
		hMissile = SkillsThrowMissile(ptGame, nMissile, hUnit, nLevel, TRUE);
	else
		hMissile = SkillsCreateMissile(ptGame, nMissile, hUnit, nLevel, 0, 0, 0, 0, TRUE);
	SkillsThrowDamage(hUnit, hMissile, (UNIT *)hItem);
	return TRUE;
}

void __fastcall SkillsTransmogrify(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	hUnit->dwFlags &= ~64;
	if (hItem && ITEMSModeTransmogrify(ptGame, hUnit, hItem))
		SUnitSetEvent(hUnit, 4, hUnit);
	SCmdSendSpellIcon(SUnitGetClient(hUnit), NULL, 255, 1, 0, 65535);
}

BOOL __fastcall SkillsIsClassSkill(UNIT *hUnit, int nSkillId)
{
	int nClass = hUnit->dwClassId;

	if (nClass >= PLRCLASS_DRUID && nClass <= PLRCLASS_ASSASSIN)
		nClass += 2;
	if (nSkillId < sgatSkillRanges[nClass].nStart)
		return FALSE;
	return nSkillId < sgatSkillRanges[nClass].nCount + sgatSkillRanges[nClass].nStart;
}

void __fastcall SkillsStartSkillDelay(GAME *ptGame, UNIT *hUnit, int nSkillId)
{
	SkillsStartDelay(ptGame, hUnit, ((SKILLSTXT *)DataTblsGetSkill(nSkillId))->Delay);
}

void __fastcall SkillsStartDelay(GAME *ptGame, UNIT *hUnit, int nDelay)
{
	STATLIST *hList;
	int nEnd;

	nEnd = ptGame->nFrame + nDelay;
	if (hUnit->eType != UNIT_PLAYER)
		return;
#line 1278
	D2ASSERT(!StatsGetState (hUnit, UNIT_STATE_SKILLDELAY));
	hList = (STATLIST *)StatsFindListByState(hUnit, UNIT_STATE_SKILLDELAY);
#line 1280
	D2ASSERT(!hList);
#line 1281
	D2ASSERT(nDelay);
	hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
	if (hList)
	{
		StatsSetListState((void *)hList, UNIT_STATE_SKILLDELAY);
		StatsSetListRemoveCallback((void *)hList, SkillsStateRemove);
		StatsUnitLinkList(hUnit, (void *)hList);
		StatsUnitSetActiveStateBit(hUnit, UNIT_STATE_SKILLDELAY, 1);
		EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd);
	}
}

static BOOL __fastcall SkillsCheckTarget(GAME *ptGame, UNIT *hUnit, int nSkillId)
{
	SKILLSTXT *pctSkillData;
	UNIT *hTarget;

	pctSkillData = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return TRUE;
	if (pctSkillData->TargetableOnly && !SUnitIsHostile(ptGame, hUnit, hTarget) && !SUnitIsTargetPet(ptGame, hUnit, hTarget, nSkillId) && !SUnitIsTargetAlly(ptGame, hUnit, hTarget, nSkillId))
		return FALSE;
	if (!(hTarget->dwFlags0 & 2))
		UnitSetTarget(hUnit, 0);
	else if (hTarget->eType == UNIT_MONSTER && hTarget->dwMode == MONMODE_DEAD)
	{
		if (!pctSkillData->SelectDead)
			UnitSetTarget(hUnit, 0);
	}
	else if (pctSkillData->SelectDead)
		UnitSetTarget(hUnit, 0);
	return TRUE;
}

BOOL __fastcall SkillsStart(GAME *ptGame, UNIT *hUnit)
{
	SKILLSTXT *pctSkillData;
	SKILL *hSkill;
	UNIT *hTarget;
	int nSkillId;
	int nLevel;
	int nItemId;
	int nItemSkill;
	int nCharges;
	BOOL bResult;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill)
		return FALSE;
	nSkillId = (int)SkillsGetNodeType(hSkill);
	if (!SkillsCheckTarget(ptGame, hUnit, nSkillId))
	{
		if (hUnit->eType == UNIT_PLAYER)
			PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
		return FALSE;
	}
	nLevel = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1);
	if (SkillsGetNodeItemData(hSkill, &nItemId, (DWORD *)&nItemSkill, (DWORD *)&nLevel, &nCharges) && !nCharges)
		return FALSE;
	pctSkillData = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
#line 1460
	D2ASSERT(pctSkillData);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && !pctSkillData->TargetAlly && SUnitIsTargetAlly(ptGame, hUnit, hTarget, nSkillId))
		return FALSE;
	if (!pctSkillData->InTown && DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)))
	{
		UnitSetSkillThirdCached(hUnit, 0);
		switch (hUnit->eType)
		{
		case UNIT_PLAYER:
			PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
			break;
		case UNIT_MONSTER:
			return FALSE;
		}
		return FALSE;
	}
	bResult = SkillsDispatch(ptGame, hUnit, nSkillId, nLevel, 0);
	if (hUnit->eType == UNIT_PLAYER && !bResult)
		PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
	return bResult;
}

extern BOOL sVerifyPlayerCanDoSkill(UNIT *hUnit, int eSkillId, SKILLSTXT *pctSkillData);
__inline BOOL sVerifyPlayerCanDoSkill(UNIT *hUnit, int eSkillId, SKILLSTXT *pctSkillData)
{
	int nClass = hUnit->dwClassId;

	if (nClass >= PLRCLASS_DRUID && nClass <= PLRCLASS_ASSASSIN)
		nClass += 2;
	return eSkillId >= sgatSkillRanges[nClass].nStart && eSkillId < sgatSkillRanges[nClass].nCount + sgatSkillRanges[nClass].nStart;
}

BOOL __fastcall SkillsDispatch(GAME *ptGame, UNIT *hUnit, int eSkillId, int nLevel, int nTableColumn)
{
	void		* cX_ptPath;
	SKILLSTXT *pctSkillData;
	UNIT *hTarget;
	DWORD dwMask;
	BOOL bResult;
	int nFrames;
	int nFrame;
	int nX;
	int nY;
	int i;

	pctSkillData = (SKILLSTXT *)DataTblsGetSkill(eSkillId);
	if (!nTableColumn && pctSkillData->LineOfSight)
	{
		hTarget = SUnitGetTarget(ptGame, hUnit);
		if (hTarget)
		{
			nX = (int)UnitGetX(hTarget);
			nY = (int)UnitGetY(hTarget);
		}
		else
		{
			cX_ptPath = hUnit->ptPath;
			nX = (int)PathGetTargetX(cX_ptPath);
			nY = (int)PathGetTargetY(cX_ptPath);
		}
		if (nX && nY)
		{
			switch (pctSkillData->LineOfSight)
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
				return FALSE;
			}
			if (!SkillsAddFieldB(nX, nY, hUnit, dwMask))
				return FALSE;
		}
	}
	if (eSkillId < NUM_COMMON_SKILLS)
	{
		if (sgppfnCommonSkillChart[eSkillId][nTableColumn])
		{
#line 1349
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgppfnCommonSkillChart[eSkillId][nTableColumn]), "sgppfnCommonSkillChart[eSkillId][nTableColumn]");
		return sgppfnCommonSkillChart[eSkillId][nTableColumn](ptGame, hUnit, nLevel);
		}
		return TRUE;
	}
	if (pctSkillData->ClassReq && hUnit->eType == UNIT_PLAYER)
	{
#line 1355
		D2ASSERTMSG(sVerifyPlayerCanDoSkill(hUnit, eSkillId, pctSkillData), "sVerifyPlayerCanDoSkill( hUnit, eSkillId, pctSkillData )");
	}
	for (i = 0; i < NUM_SKILL_CLASSES; i++)
	{
		if (eSkillId < sgatSkillRanges[i].nStart + sgatSkillRanges[i].nCount && eSkillId >= sgatSkillRanges[i].nStart)
			break;
	}
#line 1362
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnSkillPassOn[i][nTableColumn]), "sgpfnSkillPassOn[i][nTableColumn]");
	bResult = sgpfnSkillPassOn[i][nTableColumn](ptGame, hUnit, eSkillId, nLevel);
	if (bResult && nTableColumn == 1 && pctSkillData->Delay && hUnit->eType == UNIT_PLAYER)
	{
		if (pctSkillData->nAnimMode == PLRMODE_SEQUENCE)
		{
			void *hSequence;
			DWORD dwEvent;

			hSequence = OverlayTblsGetAnimSequence(hUnit);
			nFrames = (int)SequenceGetLengthFixed(hUnit) >> 8;
			nFrame = hUnit->nSeqPos >> 8;
			for (i = 0; i < nFrames; i++)
			{
				TokTblsGetFrameClass((BYTE *)hSequence, i << 8, &dwEvent);
				if (dwEvent)
				{
					if (i == nFrame)
						SkillsStartDelay(ptGame, hUnit, pctSkillData->Delay);
					break;
				}
			}
		}
		else
			SkillsStartDelay(ptGame, hUnit, pctSkillData->Delay);
	}
	return bResult;
}

void __fastcall SkillsUse(GAME *ptGame, UNIT *hUnit)
{
	SKILL *hSkill;
	int nSkillId;
	int nLevel;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill)
		return;
	nSkillId = (int)SkillsGetNodeType(hSkill);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1);
	SkillsDispatch(ptGame, hUnit, nSkillId, nLevel, 1);
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (hSkill && !((BYTE)SkillsGetNodeFlags(hSkill) & 64))
		SkillsResetNode(hSkill);
}

void __fastcall SkillsEventPeriodic(GAME *ptGame, UNIT *hUnit)
{
	SKILL *hSkill;
	int nSkillId;

	if (StatsGetState(hUnit, STATE_THUNDERSTORM))
	{
		SkillsDispatch(ptGame, hUnit, SKILL_THUNDER_STORM, (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_THUNDER_STORM, -1), 1), 1);
		return;
	}
	if (StatsGetState(hUnit, STATE_BLADESHIELD))
	{
		SkillsDispatch(ptGame, hUnit, SKILL_BLADE_SHIELD, (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_BLADE_SHIELD, -1), 1), 1);
		return;
	}
	hSkill = (SKILL *)UnitGetRightSkill(hUnit);
	if (!hSkill)
		return;
	nSkillId = (int)SkillsGetNodeType((void *)hSkill);
	if (((SKILLSTXT *)DataTblsGetSkill(nSkillId))->Periodic && !SUnitIsDead(hUnit))
	{
		EventAdd(ptGame, hUnit, EVENT_PERIODIC, ptGame->nFrame + 75);
		SkillsDispatch(ptGame, hUnit, nSkillId, (int)SkillsCalcNodeLevel(hUnit, (void *)hSkill, 1), 1);
		return;
	}
	EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC);
}

void __fastcall SkillsEventAura(GAME *ptGame, UNIT *hUnit)
{
	int nLevel;
	int nSkillId;

	nLevel = (int)StatsGetTotalValue(hUnit, STAT_ITEMAURA_DEFIANCE);
	if (nLevel)
		nSkillId = SKILL_DEFIANCE;
	else
	{
		nLevel = (int)StatsGetTotalValue(hUnit, STAT_ITEMAURA_BLESSEDAIM);
		if (!nLevel)
			return;
		nSkillId = SKILL_BLESSED_AIM;
	}
	if (hUnit->dwMode != 0 && hUnit->dwMode != 17)
	{
		EventAdd(ptGame, hUnit, EVENT_AURA, ptGame->nFrame + 199);
		SkillsDispatch(ptGame, hUnit, nSkillId, nLevel, 1);
		return;
	}
	EventRemoveByType(ptGame, hUnit, EVENT_AURA);
}

BOOL __fastcall SkillsAdd(UNIT *hUnit, int nSkill)
{
	SKILL *hSkill;
	DWORD dwState;
	DWORD nLevel;

	if (StatsUnitGetBaseValue(hUnit, STAT_NEWSKILLS))
	{
		StatsUnitAddValue(hUnit, STAT_NEWSKILLS, -1);
		hSkill = (SKILL *)SkillsAddSkill(hUnit, nSkill);
		SkillsRefreshUnit(hUnit);
		nLevel = SkillsCalcNodeLevel(hUnit, hSkill, 0);
		SCmdSendSkill(hUnit, (WORD)nSkill, (BYTE)nLevel, 0);
		dwState = SkillsLookupKeyAFromKeyB(nSkill);
		if (dwState)
			StatsUnitSetActiveStateBit(hUnit, dwState, 1);
		SkillsUpdatePassive(hUnit, nSkill);
		return TRUE;
	}
	return FALSE;
}

static __inline void SkillsRemoveStates(UNIT *hUnit, int nSkill)
{
	STATLIST *hState;
	int i;

	for (i = 0; i < sgnSkillStates; i++)
	{
		if (sgtSkillStates[i].nSkill != nSkill)
			continue;
		hState = (STATLIST *)StatsFindListByState(hUnit, sgtSkillStates[i].nState);
		if (hState)
		{
			StatsUnitUnlinkList(hUnit, hState);
			StatsListFree(hState);
		}
		else
			StatsUnitSetActiveStateBit(hUnit, sgtSkillStates[i].nState, 0);
	}
}

void __fastcall SkillsSetCurrent(UNIT *hUnit, BOOL fLeft, int nSkill, int nItemId)
{
	GAME *ptGame;
	SKILLSTXT *ptSkillsTxt;
	SKILL *hSkill;
	SKILL *hOldSkill;
	int nOldSkill;
	int i;
	int nOwnerItem;

	if (nSkill == SKILL_LEFT_HAND_SWING)
		return;
	if (!fLeft && StatsGetState(hUnit, STATE_55))
		StatsUnitSetActiveStateBit(hUnit, STATE_55, 0);
	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, nItemId);
	if (!hSkill)
		return;
	hOldSkill = 0;
	if (fLeft)
		SkillsCacheLeftSkill(hUnit, nSkill, nItemId);
	else
	{
		hOldSkill = (SKILL *)UnitGetRightSkill(hUnit);
		SkillsCacheRightSkill(hUnit, nSkill, nItemId);
	}
	nOwnerItem = -1;
	SkillsGetNodeItemData((void *)hSkill, &nOwnerItem, 0, 0, 0);
	if (hUnit->eType == UNIT_PLAYER)
		SCmdSendCurrentSkill(SUnitGetClient(hUnit), (BYTE)hUnit->eType, hUnit->dwId, fLeft, (WORD)nSkill, nOwnerItem);
	if (fLeft)
		return;
	if (hOldSkill)
	{
		nOldSkill = (int)SkillsGetNodeType((void *)hOldSkill);
		SkillsRemoveStates(hUnit, nOldSkill);
	}
	ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(nSkill);
	if (!ptSkillsTxt->Periodic)
		return;
	ptGame = SUnitGetGame(hUnit);
	EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC);
	EventAdd(ptGame, hUnit, EVENT_PERIODIC, ptGame->nFrame + 75);
	for (i = 0; i < sgnSkillStates; i++)
	{
		if (sgtSkillStates[i].nSkill != nSkill)
			continue;
			if (StatsTestStatePassesOn(sgtSkillStates[i].nState)) {

		if (sgtSkillStates[i].pfnPassOn)
		{
#line 1682
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtSkillStates[i].pfnPassOn), "sgtSkillStates[i].pfnPassOn");
			sgtSkillStates[i].pfnPassOn(ptGame, hUnit, hUnit, (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, nSkill, -1), 1), 0);
		}
		else
			SkillsDispatch(ptGame, hUnit, nSkill, (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, nSkill, -1), 1), 1);
		} else StatsUnitSetActiveStateBit(hUnit, sgtSkillStates[i].nState, 1); }
}

UNIT * __fastcall SkillsOpenPortalEnd(GAME *ptGame, UNIT *hPortal, int nLevelId, int nLevelFrom)
{
	GAMECOORD tCoord;
	GAMEROOM *hStart;
	GAMEROOM *hRoomDest;
	UNIT *hOther;
	int nX;
	int nY;
	int eLevelIdLocal;
	BYTE bAct;
	BYTE bFlags;

	bAct = DrlgGetActNum(nLevelId);
	hRoomDest = (GAMEROOM *)DungeonGetActStartRoom(ptGame->ptAct[bAct], nLevelId, 11, &nX, &nY, 3);
	hStart = hRoomDest;
	GameRespawnRoom(ptGame, hRoomDest);
	if (!hRoomDest)
	{
		DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hPortal), 2, hPortal->dwId);
		SUnitFree(ptGame, hPortal);
		return NULL;
	}
	tCoord.dwX = (DWORD)nX;
	tCoord.dwY = (DWORD)nY;
	if (QuestsPortalSpot(ptGame, &tCoord, nLevelFrom, &hRoomDest))
		hRoomDest = (GAMEROOM *)DungeonFindRoomGame(hRoomDest, tCoord.dwX, tCoord.dwY);
	if (!hRoomDest)
	{
		hRoomDest = hStart;
		tCoord.dwX = (DWORD)nX;
		tCoord.dwY = (DWORD)nY;
	}
	hRoomDest = (GAMEROOM *)CollisnFindSpawnPointStep(hRoomDest, (COLPOINT *)&tCoord, 3, 48657, 5);
	if (!hRoomDest)
	{
		hRoomDest = (GAMEROOM *)DungeonGetActStartRoom(ptGame->ptAct[bAct], nLevelId, 11, &nX, &nY, 3);
		if (!hRoomDest)
			hRoomDest = hStart;
	}
#line 1842
	D2ASSERT(hRoomDest);
	nX = (int)tCoord.dwX;
	nY = (int)tCoord.dwY;
	hOther = SUnitCreate(UNIT_OBJECT, hPortal->dwClassId, nX, nY, ptGame, hRoomDest, 1, 2, 0);
	if (!hOther)
	{
		DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hPortal), 2, hPortal->dwId);
		SUnitFree(ptGame, hPortal);
		return NULL;
	}
	eLevelIdLocal = (int)DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPortal));
#line 1865
	D2ASSERT(eLevelIdLocal <= 255);
	((OBJECTDATA *)hOther->uTypeData)->field_04 = (BYTE)eLevelIdLocal;
	bFlags = (BYTE)(UnitGetObjectFlags(hOther) | 3);
	UnitSetObjectFlags(hOther, bFlags);
	UnitSetMode(hOther, 2);
	SUnitLinkPortals(hPortal, hOther);
	UnitSetLinkedUnit(hPortal, (DWORD *)hOther);
	UnitSetLinkedUnit(hOther, (DWORD *)hPortal);
	return hOther;
}

BOOL __fastcall SkillsOpenPortal(GAME *ptGame, UNIT *hOwner, GAMEROOM *hRoom, int nX, int nY, int nLevelId, UNIT **phPortal, int nClassId, BOOL fExact)
{
	COLPOINT tPoint;
	UNIT *hPortal;
	UNIT *hOther;
	int eLevelIdLocal;
	BYTE bAct;
	BYTE bFlags;

#line 1888
	D2ASSERT(hRoom);
	if (phPortal)
		*phPortal = NULL;
	if (hOwner && DungeonRoomIsTown((DUNGEONROOM *)hRoom) && (nLevelId != LEVEL_27 || nClassId != OBJECT_PERMANENT_TOWN_PORTAL))
	{
		SUnitSetEvent(hOwner, EVENT_SKILLCHANGE, hOwner);
		return FALSE;
	}
	bAct = DrlgGetActNum(nLevelId);
	eLevelIdLocal = (int)DungeonRoomGetLevelId(hRoom);
#line 1907
	D2ASSERT(bAct == DrlgGetActNum ( eLevelIdLocal ));
	tPoint.nX = nX;
	tPoint.nY = nY;
	if (!fExact)
	{
		if (!CollisnFindSpawnPointField(hRoom, &tPoint, &tPoint, 3, 15873, 3073, 0))
			return FALSE;
	}
	nX = tPoint.nX;
	nY = tPoint.nY;
	hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nY);
	if (!hRoom)
		return FALSE;
	hPortal = SUnitCreate(UNIT_OBJECT, (DWORD)nClassId, nX, nY, ptGame, hRoom, 1, 1, 0);
	if (phPortal)
		*phPortal = hPortal;
	UnitSetMode(hPortal, 1);
	hOther = SkillsOpenPortalEnd(ptGame, hPortal, nLevelId, eLevelIdLocal);
	if (!hOther)
		return FALSE;
	bFlags = (BYTE)(UnitGetObjectFlags(hOther) | 3);
	UnitSetObjectFlags(hOther, bFlags);
	DungeonRoomSetHold(hRoom, 0);
	DungeonRoomSetHold((GAMEROOM *)UnitGetPathRoom(hOther), 0);
	return TRUE;
}

BOOL __fastcall SkillsGetTargetSpot(GAME *ptGame, UNIT *hUnit, int *pnX, int *pnY)
{
	UNIT *hTarget;
	PATH *ptPath;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		*pnX = (int)UnitGetX(hTarget);
		*pnY = (int)UnitGetY(hTarget);
	}
	else
	{
		ptPath = hUnit->ptPath;
		*pnX = (int)PathGetTargetX(ptPath);
		*pnY = (int)PathGetTargetY(ptPath);
	}
	if (*pnX && *pnY)
		return TRUE;
	return FALSE;
}

void __fastcall SkillsStepLengthen(int *pnX, int *pnY)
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

void __fastcall SkillsStepTurn(int *pnX, int *pnY)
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

void __fastcall SkillsNova(GAME *ptGame, UNIT *hUnit, UNIT *hCentre, int nMissile, int nLevel, int nVelocity)
{
	int anDX[NUM_NOVA_MISSILES] =
	{
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
	};
	int anDY[NUM_NOVA_MISSILES] =
	{
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
	};
	MISSILECREATE tCreate;
	int i;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETREL;
	tCreate.nX = (int)UnitGetX(hCentre);
	tCreate.nY = (int)UnitGetY(hCentre);
	tCreate.hSource = hUnit;
	tCreate.eMissile = nMissile;
	tCreate.nLevel = nLevel;
	if (nVelocity)
	{
		tCreate.dwFlags |= MISSFLAG_VELOCITY;
		tCreate.nVelocity = nVelocity;
	}
	for (i = 0; i < NUM_NOVA_MISSILES; i++)
	{
		tCreate.nDX = anDX[i];
		tCreate.nDY = anDY[i];
		MissilesCreate(ptGame, &tCreate);
	}
}

void __fastcall SkillsMissileArray(GAME *ptGame, int nMissiles, MISSILECREATE *ptCreate)
{
	int i;
	int j;

#line 2109
	D2ASSERT((nMissiles - 1) / 5 <= MISSILEARRAY_TABLE_LENGTH);
	ptCreate->nDX = sganMissileArrayAxisX[MISSILEARRAY_TABLE_LENGTH];
	ptCreate->nDY = sganMissileArrayAxisY[MISSILEARRAY_TABLE_LENGTH];
	MissilesCreate(ptGame, ptCreate);
	nMissiles--;
	for (i = 0; i < MISSILEARRAY_TABLE_LENGTH; i++)
	{
		if (!nMissiles)
			break;
		for (j = 0; j < 4; j++)
		{
			if (nMissiles <= 0)
				break;
			ptCreate->nDX = sganMissileArrayA[i] * sganMissileArraySignX[j];
			ptCreate->nDY = sganMissileArrayB[i] * sganMissileArraySignY[j];
			MissilesCreate(ptGame, ptCreate);
			ptCreate->nDX = sganMissileArrayB[i] * sganMissileArraySignX[j];
			ptCreate->nDY = sganMissileArrayA[i] * sganMissileArraySignY[j];
			MissilesCreate(ptGame, ptCreate);
			nMissiles -= 2;
		}
		ptCreate->nDX = sganMissileArrayAxisX[i];
		ptCreate->nDY = sganMissileArrayAxisY[i];
		MissilesCreate(ptGame, ptCreate);
		nMissiles--;
	}
}

typedef void (__fastcall *PFNSTATEDO)(GAME *ptGame, UNIT *hUnit);
struct ACTIVESTATEROW
{
 	int			nState;
 	PFNSTATEDO	pfnDo;
};
typedef struct ACTIVESTATEROW ACTIVESTATEROW;

static const ACTIVESTATEROW scptActiveStateChart[] =
{
	{ 143, SkillsFollowOwnerStep },
	{ 144, SkillsHurricaneStep },
	{ 145, SkillsArmageddonStep },
	{ 0, NULL },
};

void __fastcall SkillsActiveStates(GAME *ptGame, UNIT *hUnit)
{
	int i;

	if (!StatsUnitTestHasAction(hUnit))
		return;
	for (i = 0; scptActiveStateChart[i].nState; i++)
	{
		if (!StatsGetState(hUnit, scptActiveStateChart[i].nState))
			continue;
#line 2224
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)scptActiveStateChart[i].pfnDo), "scptActiveStateChart[i].pfnDo");
		scptActiveStateChart[i].pfnDo(ptGame, hUnit);
	}
}

static __inline void SkillsRemovePet(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hOld;

#line 2240
	D2ASSERT(hUnit);
	hOld = SUnitFind(ptGame, UNIT_MONSTER, SUnitGetPetId(hUnit));
	if (hOld)
	{
		if (hOld->dwFlags & 256)
			SUnitFree(ptGame, hOld);
		else
		{
			hOld->dwFlags0 |= 67108864;
			SUnitDmgKill(ptGame, hOld, hUnit, TRUE);
		}
	}
	SUnitSetPetId(hUnit, (DWORD)-1);
}

UNIT * __fastcall SkillsSummon(GAME *ptGame, SKILLSUMMON *ptSummon)
{
	GAMEROOM *hRoom;
	UNIT *hOwner;
	GAMEROOM *hPathRoom;
	UNIT *hTarget;
	UNIT *hPet;
	PATH *ptPath;
	int nX;
	int nY;

	if (ptSummon->dwFlags & 1)
	{
		nX = ptSummon->nX;
		nY = ptSummon->nY;
	}
	else
	{
		hOwner = ptSummon->hOwner;
		hTarget = SUnitGetTarget(ptGame, hOwner);
		if (hTarget)
		{
			nX = (int)UnitGetX(hTarget);
			nY = (int)UnitGetY(hTarget);
		}
		else
		{
			ptPath = hOwner->ptPath;
			nX = (int)PathGetTargetX(ptPath);
			nY = (int)PathGetTargetY(ptPath);
		}
	}
	hPathRoom = (GAMEROOM *)UnitGetPathRoom(ptSummon->hOwner);
	hRoom = (GAMEROOM *)DungeonFindRoomGame(hPathRoom, nX, nY);
	if (!hRoom)
		return NULL;
	hPet = MonsterSpawn(ptGame, hRoom, nX, nY, (int)ptSummon->dwClassId, ptSummon->dwMode, -1, 66);
	if (!hPet)
	{
		if (ptSummon->dwFlags & 4)
			goto lbFail;
		hPet = MonsterSpawn(ptGame, hRoom, nX, nY, (int)ptSummon->dwClassId, ptSummon->dwMode, 4, 66);
		if (!hPet)
		{
lbFail:
			return NULL;
		}
	}
	if (!(ptSummon->dwFlags & 8))
		hPet->dwFlags0 |= 0x80000000;
	if (ptSummon->dwFlags & 2)
	{
		SkillsRemovePet(ptGame, ptSummon->hOwner);
		SUnitSetPetId(ptSummon->hOwner, hPet->dwId);
	}
	if (ptSummon->dwPetType)
		PlayerPetsAdd(ptGame, ptSummon->hOwner, hPet, (int)ptSummon->dwPetType);
	hPet->dwFlags0 |= 131072;
	AiSetOwner(ptGame, hPet, ptSummon->hOwner->dwId, ptSummon->hOwner->eType, FALSE, FALSE);
#line 2340
	D2ASSERT(!StatsGetState (hPet, UNIT_STATE_UNINTERRUPTABLE));
	AiThinkSet(ptGame, hPet, ((MONSTERDATA *)hPet->uTypeData)->ptAi, (int)ptSummon->dwAiKind);
	MonsterRestartAi(ptGame, hPet);
	EventRemoveByType(ptGame, hPet, EVENT_AITHINK);
	EventAdd(ptGame, hPet, EVENT_AITHINK, ptGame->nFrame + 25);
	return hPet;
}

UNIT * __fastcall SkillsDropItem(GAME *ptGame, UNIT *hUnit, DWORD dwCode, DWORD dwQuality)
{
	ITEMCREATE tCreate;
	COLPOINT tCoord;
	COLPOINT tSpawn;
	GAMEROOM *hRoom;
	int nIndex;
	int i;

	nIndex = ItemTblsFindItemIndexByCode(dwCode);
	if (!(nIndex == -1)) {
		UnitGetPosition(hUnit, (GAMECOORD *)&tCoord);
		hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tCoord, &tSpawn, 1);
		if (!hRoom)
			return NULL;
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.hSpawner = hUnit;
		tCreate.ptSeed = NULL;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = (DWORD)nIndex;
		tCreate.dwMode = 3;
		tCreate.nX = tSpawn.nX;
		tCreate.nY = tSpawn.nY;
		tCreate.hRoom = hRoom;
		tCreate.dwQuality = dwQuality;
		tCreate.wCreateFlags = 1;
		tCreate.nLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE); }
	return NULL;
}

void __fastcall SkillsCurseArea(GAME *ptGame, DWORD dwFlags, UNIT *hUnit, int nLevel, int nRange, PFNSKILLCURSE pfnCurse)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	GAMEROOM *hRoom;
	UNIT *hTarget;
	PATH *ptPath;
	int nX;
	int nY;
	int i;

#line 2468
	D2ASSERT(pfnCurse);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		nX = (int)UnitGetX(hTarget);
		nY = (int)UnitGetY(hTarget);
	}
	else
	{
		ptPath = hUnit->ptPath;
		nX = (int)PathGetTargetX(ptPath);
		nY = (int)PathGetTargetY(ptPath);
	}
	if (!nX || !nY)
		return;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = dwFlags;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
	if (!hRoom)
		return;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
#line 2494
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnCurse), "pfnCurse");
	for (i = 0; i < tFind.nNumUnits; i++)
		pfnCurse(ptGame, hUnit, tFind.phUnitsArray[i], nLevel);
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
}

void __fastcall SkillsAreaEffect(GAME *ptGame, SKILLEFFECT *ptEffect)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	GAMEROOM *hRoom;
	int nRange;
	int i;

#line 2606
	D2ASSERT(ptEffect);
#line 2607
	D2ASSERT(ptEffect->pfnAreaAffect);
	nRange = ptEffect->nRange;
	if (!nRange)
		nRange = SkillsCalcParamOneByLevel(ptEffect->nSkill, ptEffect->nLevel);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = ptEffect->dwFlags;
	tArgs.hExcluded = ptEffect->hUnit;
	tArgs.nX = ptEffect->nX;
	tArgs.nY = ptEffect->nY;
	tArgs.nDistance = nRange;
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(ptEffect->hUnit), ptEffect->nX, ptEffect->nY);
	if (!hRoom)
		return;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, ptEffect->nX, ptEffect->nY, nRange, 0, &tArgs);
	tFind.dwFlags = ptEffect->dwFlags;
	UnitFindsFindUnits(&tFind);
#line 2641
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEffect->pfnAreaAffect), "ptEffect->pfnAreaAffect");
	for (i = 0; i < tFind.nNumUnits; i++)
		ptEffect->pfnAreaAffect(ptGame, ptEffect->hUnit, tFind.phUnitsArray[i], ptEffect->nLevel, ptEffect->dwAffectArg);
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
}

void __fastcall SkillsAreaEffectAt(GAME *ptGame, DWORD dwFlags, int nX, int nY, UNIT *hUnit, int nSkill, int nLevel, PFNAREAAFFECT pfnAreaAffect)
{
	SKILLEFFECT tEffect;
	int i;

	memset(&tEffect, 0, sizeof(tEffect));
	tEffect.nX = nX;
	tEffect.nY = nY;
	tEffect.dwFlags = dwFlags;
	tEffect.hUnit = hUnit;
	tEffect.nSkill = nSkill;
	tEffect.nLevel = nLevel;
	tEffect.pfnAreaAffect = pfnAreaAffect;
	SkillsAreaEffect(ptGame, &tEffect);
}

void __fastcall SkillsRefreshUnit(UNIT *hUnit)
{
	SkillsRefreshPassives(hUnit);
	if (hUnit->eType == UNIT_PLAYER)
		PlayerPetsUpdateMax(hUnit);
}

void __fastcall SkillsSetLevel(UNIT *hUnit, int nSkillId, int nLevel, DWORD dwArg)
{
#line 2711
	D2ASSERT(nSkillId < NUM_SKILLS);
	if (hUnit->eType != UNIT_MONSTER)
	{
#line 2714
		D2ASSERTMSG(nLevel <= MAX_SKILL_LEVEL, "Attempt to set skill level beyond max level!");
	}
	SkillsSetSkillLevel(hUnit, nSkillId, nLevel, dwArg);
	SkillsRefreshUnit(hUnit);
}

extern void __fastcall SkillsUnlearn(UNIT *hUnit, int nSkill);
__inline void __fastcall SkillsUnlearn(UNIT *hUnit, int nSkill)
{
	SkillsDecrementSkill(hUnit, nSkill);
	SkillsUpdatePassive(hUnit, nSkill);
	if (hUnit->eType == UNIT_PLAYER)
		PlayerPetsUpdateMax(hUnit);
}

void __fastcall SkillsRestorePassives(UNIT *hUnit)
{
	SKILLHEAD *hSkillInfo;
	SKILL *hSkill;
	int nSkillId;
	DWORD dwState;

	hSkillInfo = (SKILLHEAD *)hUnit->field_c8;
#line 2750
	D2WARN(hSkillInfo);
	for (hSkill = (SKILL *)SkillsHeadGetFirst(hSkillInfo); hSkill; hSkill = (SKILL *)SkillsNodeGetNext(hSkill))
	{
		nSkillId = (int)SkillsGetNodeType(hSkill);
		dwState = SkillsLookupKeyAFromKeyB(nSkillId);
		StatsUnitSetActiveStateBit(hUnit, dwState, 1);
		SkillsUpdatePassive(hUnit, nSkillId);
	}
}

void __fastcall SkillsGetDamage(UNIT *hUnit, int eMode, int *pnDamage)
{
	MONSTATSTXT *ptMonStats;
	SKILLSTXT *ptSkill;
	UNIT *hOwner;
	int nLevel;
	int nValue;

	switch (hUnit->dwClassId)
	{
	case MONSTER_FIREGOLEM:
	case MONSTER_NECROSKELETON:
	case MONSTER_RAVEN:
	case MONSTER_SPIRITWOLF:
	case MONSTER_FENRIS:
	case MONSTER_GRIZZLY:
		break;
	default:
		return;
	}
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
		return;
	switch (hUnit->dwClassId)
	{
	case MONSTER_NECROSKELETON:
		nLevel = (int)SkillsSumNodeBonus(hOwner, SKILL_SKELETON_MASTERY);
		if (!nLevel)
			break;
		ptSkill = (SKILLSTXT *)DataTblsGetSkill(SKILL_SKELETON_MASTERY);
		pnDamage[0] = ptSkill->Param[1] * nLevel;
		pnDamage[1] = ptSkill->Param[1] * nLevel;
		break;
	case MONSTER_FIREGOLEM:
		nLevel = (int)SkillsSumNodeBonus(hOwner, SKILL_FIREGOLEM);
		ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
		nValue = SkillsCalcParamThreeByLevel(SKILL_FIREGOLEM, nLevel);
		pnDamage[0] = ptMonStats->pnAttack1MinDamage[0] * nValue / 100;
		pnDamage[1] = ptMonStats->pnAttack1MaxDamage[0] * nValue / 100;
		break;
	case MONSTER_RAVEN:
		nLevel = (int)SkillsSumNodeBonus(hOwner, SKILL_RAVEN);
		pnDamage[0] = SkillsCalcValueA(SKILL_RAVEN, hOwner, nLevel);
		pnDamage[1] = SkillsCalcValueB(SKILL_RAVEN, hOwner, nLevel);
		pnDamage[2] = SkillsCalcToHitByLevel(SKILL_RAVEN, nLevel);
		break;
	case MONSTER_SPIRITWOLF:
		nLevel = (int)SkillsSumNodeBonus(hOwner, SKILL_SUMMON_SPIRIT_WOLF);
		pnDamage[0] = SkillsCalcValueA(SKILL_SUMMON_SPIRIT_WOLF, hOwner, nLevel);
		pnDamage[1] = SkillsCalcValueB(SKILL_SUMMON_SPIRIT_WOLF, hOwner, nLevel);
		pnDamage[2] = SkillsCalcToHitByLevel(SKILL_SUMMON_SPIRIT_WOLF, nLevel);
		break;
	case MONSTER_FENRIS:
		nLevel = (int)SkillsSumNodeBonus(hOwner, SKILL_SUMMON_FENRIS);
		pnDamage[0] = SkillsCalcValueA(SKILL_SUMMON_FENRIS, hOwner, nLevel);
		pnDamage[1] = SkillsCalcValueB(SKILL_SUMMON_FENRIS, hOwner, nLevel);
		pnDamage[2] = SkillsCalcToHitByLevel(SKILL_SUMMON_FENRIS, nLevel);
		break;
	case MONSTER_GRIZZLY:
		nLevel = (int)SkillsSumNodeBonus(hOwner, SKILL_SUMMON_GRIZZLY);
		pnDamage[0] = SkillsCalcValueA(SKILL_SUMMON_GRIZZLY, hOwner, nLevel);
		pnDamage[1] = SkillsCalcValueB(SKILL_SUMMON_GRIZZLY, hOwner, nLevel);
		pnDamage[2] = SkillsCalcToHitByLevel(SKILL_SUMMON_GRIZZLY, nLevel);
		break;
	}
}

void __fastcall SkillsElemDamage(UNIT *hUnit, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nRoll;
	int nLength;
	int nBonus;
	int nMin;
	int nMax;
	int nDamage;

	ptSkill = (SKILLSTXT *)DataTblsGetSkill(nSkill);
	nLength = SkillsGetELevLen(nSkill, nLevel) * nLevel + ptSkill->ELen;
	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = (ptSkill->EMin + nBonus) << ptSkill->HitShift;
	nMax = (ptSkill->EMax + nBonus) << ptSkill->HitShift;
	if (nMax - nMin)
		nRoll = (int)SeedRand(&hUnit->tSeed, nMax - nMin);
	else
		nRoll = 0;
	nDamage = nRoll + nMin;
	switch (ptSkill->EType)
	{
	case 1:
		ptDamage->nFireDamage += nDamage;
		break;
	case 2:
		ptDamage->nLightningDamage += nDamage;
		break;
	case 4:
		ptDamage->nColdDamage += nDamage;
		ptDamage->nColdLength += nLength;
		break;
	case 3:
		ptDamage->nMagicDamage += nDamage;
		break;
	case 5:
		ptDamage->nPoisonDamage += nDamage;
		ptDamage->nPoisonLength += nLength;
		break;
	case 11:
		ptDamage->nBurnDamage += nDamage;
		ptDamage->nBurnLength += nLength;
		break;
	}
}

void __fastcall SkillsPhysDamage(UNIT *hUnit, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nBonus;
	int nMin;
	int nMax;
	int nDamage;

	ptSkill = (SKILLSTXT *)DataTblsGetSkill(nSkill);
	if (!ptSkill)
		return;
	nBonus = SkillsCalcLevDamage(nSkill, nLevel);
	nMin = (ptSkill->MinDam + nBonus) << ptSkill->HitShift;
	nMax = (ptSkill->MaxDam + nBonus) << ptSkill->HitShift;
	if (nMax - nMin)
		nDamage = (int)SeedRand(&hUnit->tSeed, nMax - nMin);
	else
		nDamage = 0;
	nDamage += nMin;
	ptDamage->nPhysicalDamage += nDamage;
}

void __fastcall SkillsFindTargets(GAME *ptGame, SKILLFINDTARGET *ptTarget, UNITFINDDATA *ptFind)
{
	UNITFINDARGS tArgs;
	GAMEROOM *hRoom;
	DWORD dwFlags;
	int i;

#line 2965
	D2ASSERT(ptTarget);
	for (i = 0; i < (int)(sizeof(UNITFINDDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptFind)[i] = 0;
	dwFlags = 8832;
	if (ptTarget->dwFlags & 1)
		dwFlags |= 1;
	if (ptTarget->dwFlags & 2)
		dwFlags |= 2;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.hExcluded = ptTarget->hUnit;
	tArgs.dwFlags = dwFlags;
	tArgs.nX = ptTarget->nX;
	tArgs.nY = ptTarget->nY;
	tArgs.nDistance = ptTarget->nRange;
	tArgs.pFieldPair = (DWORD *)FieldTblsAllocPair();
	FieldTblsSetPair(tArgs.pFieldPair, ptTarget->nX, ptTarget->nY);
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(ptTarget->hUnit), ptTarget->nX, ptTarget->nY);
	if (!hRoom)
	{
		FieldTblsFreePair(tArgs.pFieldPair);
		ptFind->nNumUnits = 0;
		return;
	}
	UnitFindsInit(ptGame->pMemPool, ptFind, hRoom, ptTarget->nX, ptTarget->nY, ptTarget->nRange, 0, &tArgs);
	ptFind->dwFlags = dwFlags;
	UnitFindsFindUnits(ptFind);
	FieldTblsFreePair(tArgs.pFieldPair);
}

extern int SkillsCountFound(GAME *ptGame, SKILLFINDTARGET *ptTarget);
__inline int SkillsCountFound(GAME *ptGame, SKILLFINDTARGET *ptTarget)
{
	UNITFINDDATA tFind;
	int nCount;

#line 3015
	D2ASSERT(ptTarget);
	SkillsFindTargets(ptGame, ptTarget, &tFind);
	nCount = tFind.nNumUnits;
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	return nCount;
}

UNIT * __fastcall SkillsFindTarget(GAME *ptGame, SKILLFINDTARGET *ptTarget)
{
	UNITFINDDATA tFind;
	UNIT *hNext;
	UNIT *hFirst;
	UNIT *hOther;
	DWORD dwNextId;
	DWORD dwFirstId;
	DWORD dwId;
	int nX;
	int nY;
	int i;

	hNext = NULL;
	hFirst = NULL;
#line 3061
	D2ASSERT(ptTarget);
	SkillsFindTargets(ptGame, ptTarget, &tFind);
	dwFirstId = ptTarget->dwUnitId;
	dwNextId = (DWORD)-1;
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		hOther = tFind.phUnitsArray[i];
		dwId = hOther->dwId;
		if (!SUnitIsHostile(ptGame, ptTarget->hUnit, hOther))
			continue;
		if ((ptTarget->dwFlags & 4) && !UnitTestPositionClear(ptTarget->hUnit, hOther, 0))
			continue;
		if (ptTarget->dwFlags & 8)
		{

			if (!SkillsAddFieldB(((int)UnitGetX(ptTarget->hUnit)), ((int)UnitGetY(ptTarget->hUnit)), hOther, ptTarget->dwCollisionMask))
				continue;
		}
		if (dwId > ptTarget->dwUnitId && dwId < dwNextId)
		{
			dwNextId = dwId;
			hNext = tFind.phUnitsArray[i];
		}
		if (dwId <= dwFirstId)
		{
			dwFirstId = dwId;
			hFirst = tFind.phUnitsArray[i];
		}
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	if (dwNextId == ptTarget->dwUnitId || dwNextId == (DWORD)-1)
		hNext = hFirst;
	return hNext;
}

void __fastcall SkillsLeapHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLength)
{
	MONMODECHANGE tReq;
	STATLIST *hState;
	int nEnd;

	if (StatsGetState(hTarget, UNIT_STATE_UNINTERRUPTABLE))
		return;
	if (hTarget->eType != UNIT_MONSTER)
		return;
	if (MonsterUniqueIsCounted(((MONSTERDATA *)hTarget->uTypeData)->ptUnique))
		return;
	switch (hTarget->dwClassId)
	{
	case MONSTER_ANDARIEL:
	case MONSTER_DURIEL:
	case MONSTER_MEPHISTO:
	case MONSTER_DIABLO:
		return;
	}
	hState = (STATLIST *)StatsFindListByState(hTarget, nLength);
	if (!hState)
	{
		nEnd = ptGame->nFrame + 100;
		hState = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hTarget->eType, hTarget->dwId);
		if (hState)
		{
			EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd);
			StatsSetListState(hState, STATE_STUNNED);
			StatsSetListRemoveCallback(hState, SkillsStateRemove);
			StatsUnitLinkList(hTarget, hState);
			StatsUnitSetActiveStateBit(hTarget, STATE_STUNNED, 1);
		}
	}
	else
	{
		nEnd = ptGame->nFrame + nLength;
		StatsSetListEndFrame(hState, nEnd);
		EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd);
	}
	MonsterModeInit(hTarget, 1, &tReq);
	MonsterModeSet(ptGame, &tReq, TRUE);
	hTarget->dwFlags0 &= ~1;
}

UNIT * __fastcall SkillsFindNext(GAME *ptGame, UNIT *hUnit, DWORD dwUnitId, int nRange, DWORD dwFlags)
{
	SKILLFINDTARGET tTarget;
	int i;

	memset(&tTarget, 0, sizeof(tTarget));
	tTarget.dwFlags = dwFlags | 3;
	tTarget.hUnit = hUnit;
	tTarget.dwUnitId = dwUnitId;
	tTarget.nX = (int)UnitGetX(hUnit);
	tTarget.nY = (int)UnitGetY(hUnit);
	tTarget.nRange = nRange;
	if ((BYTE)dwFlags & 8)
		tTarget.dwCollisionMask = 2053;
	return SkillsFindTarget(ptGame, &tTarget);
}

int __fastcall SkillsCountTargets(GAME *ptGame, UNIT *hUnit, int nRange)
{
	SKILLFINDTARGET tTarget;
	int i;

	memset(&tTarget, 0, sizeof(tTarget));
	tTarget.dwFlags = 3;
	tTarget.hUnit = hUnit;
	tTarget.nX = (int)UnitGetX(hUnit);
	tTarget.nY = (int)UnitGetY(hUnit);
	tTarget.nRange = nRange;
	return SkillsCountFound(ptGame, &tTarget);
}

void __fastcall SkillsSlowAnim(UNIT *hUnit, int nPercent)
{
	hUnit->nAnimPos = (100 - nPercent) * (hUnit->nAnimPos >> 8) / 100 << 8;
}

BOOL __fastcall SkillsWhirlAt(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	MONMODECHANGE tReq;
	SKILL *hSkill;

#line 3227
	D2ASSERT(hUnit);
#line 3228
	D2ASSERT(hTarget);
#line 3229
	D2ASSERT(ptGame);
	SUnitSetMode(ptGame, hUnit, 1);
	UnitSetSkillThirdCached(hUnit, 0);
	hSkill = (SKILL *)SkillsFindByKey(hUnit, 0, -1);
	switch (hUnit->eType)
	{
	case UNIT_MONSTER:
		MonsterModeInit(hUnit, 4, &tReq);
		tReq.hTarget = hTarget;
		MonsterModeSet(ptGame, &tReq, TRUE);
		break;
	case UNIT_PLAYER:
		PlrModeStartID(ptGame, hUnit, (SKILL *)hSkill, 7, hTarget->eType, hTarget->dwId, TRUE);
		break;
	}
	return TRUE;
}

BOOL __fastcall SkillsCanBeAffected(UNIT *hUnit, int nKind)
{
	if (MonsterUnitGetTypeLocalIndex(hUnit) == 492 && StatsGetState(hUnit, 143))
		return FALSE;
	if (MonsterCanBeAffected(hUnit, nKind))
		return TRUE;
	else
		return FALSE;
}

UNIT * __fastcall SkillsFindCorpseNear(UNIT *hUnit, UNIT *hTarget, int nSkillId, int nSkillLevel)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	GAME *ptGame;
	UNIT *hFound;
	int nRange;
	int nX;
	int nY;
	int i;

#line 3285
	D2ASSERT(hUnit);
#line 3286
	D2ASSERT(hTarget);
#line 3287
	D2ASSERT(nSkillLevel > 0);
	nRange = SkillsCalcParamThreeByLevel(nSkillId, nSkillLevel) / 2;
	nX = (int)UnitGetX(hTarget);
	nY = (int)UnitGetY(hTarget);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 4098;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	ptGame = SUnitGetGame(hUnit);
	UnitFindsInit(ptGame->pMemPool, &tFind, UnitGetPathRoom(hTarget), nX, nY, nRange, (DWORD)SkillsTestCorpse, &tArgs);
	UnitFindsFindUnits(&tFind);
	hFound = NULL;
	if (tFind.nNumUnits)
		hFound = tFind.phUnitsArray[0];
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	return hFound;
}

BOOL __fastcall SkillsTestCorpse(UNIT *hUnit, UNITFINDARGS *ptArgs)
{
	if (SkillsUnitTestGuardB(hUnit))
		return UnitFindsTestUnit(hUnit, ptArgs);
	return FALSE;
}

BOOL __fastcall SkillsTargetSpotIsFree(GAME *ptGame, UNIT *hUnit, int nMissile)
{
	MISSILESTXT *ptStats;
	GAMEROOM *hRoom;
	UNIT *hTarget;
	PATH *ptPath;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(nMissile);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 3330
	D2ASSERT(ptStats);
	if (!hRoom)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		nX = (int)UnitGetX(hTarget);
		nY = (int)UnitGetY(hTarget);
	}
	else
	{
		ptPath = hUnit->ptPath;
		nX = (int)PathGetTargetX(ptPath);
		nY = (int)PathGetTargetY(ptPath);
	}
	if (!nX || !nY)
		return FALSE;
	return !CollisnTestArea(hRoom, nX, nY, ptStats->Size, ptStats->Size, 5);
}

extern int __fastcall SkillsGetManaPoints(UNIT *hUnit, int nSkill);
__inline int __fastcall SkillsGetManaPoints(UNIT *hUnit, int nSkill)
{
	SKILL *hSkill;

	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill, -1);
	if (!hSkill)
		return 0;
	return (int)SkillsCalcManaPoints(nSkill, SkillsCalcNodeLevel(hUnit, (void *)hSkill, 1));
}
