#define D2_THIS_FILE "C:\\D2\\Source\\D2Game\\SKILLS\\Skills.cpp"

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
#include "SkillBar.h"
#include "SkillItem.h"
#include "SkillMonst.h"
#include "SkillNec.h"
#include "SkilPal.h"
#include "Skills.h"
#include "SkillSor.h"
#include "D2Lang.imports.h"
#include "../QUESTS/a3q7.h"
#include "SkillCurse.h"

enum { NUM_COMMON_SKILLS = 6 };
enum { NUM_SKILL_CLASSES = 7 };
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
};

extern const int PLACEHOLDER_UnreferencedData_100a6a48[8] = { -1, 1, 1, -1, -1, -1, 1, 1 };
extern const int PLACEHOLDER_UnreferencedData_100a6a68[14] = { 18, 20, 17, 20, 15, 19, 18, 8, 2, 11, 4, 13, 6, 9 };
extern const int PLACEHOLDER_UnreferencedData_100a6aa0[16] = { 20, -20, 0, 0, 14, -14, -14, 14, 0, 0, 20, -20, 14, 14, -14, -14 };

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

BOOL __fastcall SkillsUseMana(UNIT *hUnit)
{
	SKILLSTXT *ptData;
	SKILL *hSkill;
	int nLevel;
	int nMana;
	int nBonus;
	int nSkillId;

	if (hUnit->eType != UNIT_PLAYER)
		return TRUE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill)
		return FALSE;
	ptData = (SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1) - 1;
	if (!ptData->mana && !ptData->lvlmana)
		return FALSE;
#line 98
	D2ASSERT(ptData);
	if (nLevel < 0)
		nLevel = 0;
	nMana = ptData->lvlmana * nLevel + ptData->mana;
	if (StatsGetState(hUnit, STATE_LIGHTNINGMASTERY) && ptData->skillpage == SKILLPAGE_LIGHTNING)
	{
		nBonus = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_LIGHTNING_MASTERY), 1), SKILL_LIGHTNING_MASTERY);
		nMana += nBonus * nMana / -100;
	}
	nMana <<= ptData->manashift;
	nSkillId = (int)SkillsGetNodeType(hSkill);
	if (nSkillId == SKILL_AMAZON_START || nSkillId == SKILL_INFERNO)
	{
		if (nMana < 0)
			nMana = 0;
	}
	else if (nMana < 256)
		nMana = 256;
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
	ptData = (SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	nLevel = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1) - 1;
#line 173
	D2ASSERT(ptData);
	if (nLevel < 0)
		nLevel = 0;
	nMana = (ptData->lvlmana * nLevel + ptData->mana) << ptData->manashift;
	return StatsUnitGetValue(hUnit, STAT_MANA) >= nMana;
}

UNITFINDDATA * __fastcall SkillsFindUnits(GAME *ptGame, UNIT *hUnit, int nRange, int nX, int nY)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA *ptFind;
	GAMEROOM *hRoom;
	int i;

#line 191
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
#line 217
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
	BOOL bFound;
	BOOL bStat;
	int nOld;
	int nEnd;
	int nValue;
	DWORD dwState;

	dwState = ptData->dwState;
	dwFlags = 0;
	if (StatsTestStateSharedList(dwState))
		dwFlags = 32;
	if (StatsTestStateOwned(dwState))
		dwFlags |= 2048;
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
	dwFlags |= 2;
	nEnd = ptGame->nFrame + ptData->nDuration;
	hList = (STATLIST *)StatsAllocList(ptData->hTarget->pMemPool, dwFlags, nEnd, ptData->hSource->eType, ptData->hSource->dwId);
	EventAdd(ptGame, ptData->hTarget, EVENT_STATEEND, nEnd);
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
		StatsSetListRemoveCallback(hList, (DWORD)SkillsStateRemove);
		return (void *)hList;
	}
#line 338
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptData->pfnRemove), "ptData->pfnRemove");
	StatsSetListRemoveCallback(hList, ptData->pfnRemove);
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
	return SkillsSetState(&tData);
}

int __fastcall SkillsUseQuantity(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	int nQuantity;
	int nType;
	int nResult;

	if (hItem)
	{
		nQuantity = StatsUnitGetValue(hItem, STAT_QUANTITY) - 1;
		if (nQuantity < 0)
		{
			nQuantity = 0;
		}
		StatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
		nType = (int)ITEMSDataGetModType(hItem);
		if ((nType == 4 || nType == 6 || nType == 7) && nQuantity <= 0)
		{
			StatsUnitAddValue(hItem, STAT_QUANTITY, 1);
			SkillsSetCurrent(hUnit, TRUE, (int)UnitGetPlayerLeftSkill(hUnit));
		}
		SCmdSendItemStat(SUnitGetClient(hUnit), hItem, 1, STAT_QUANTITY, (DWORD)nQuantity);
		nResult = nQuantity + 1;
	}
	else
	{
		nResult = 0;
	}
	return nResult;
}

UNIT * __fastcall SkillsCreateMissile(GAME *ptGame, int nMissile, UNIT *hUnit, int nLevel, int nOffsetX, int nOffsetY, int nTargetX, int nTargetY, BOOL bUseQuantity)
{
	MISSILECREATE tCreateMissile;
	UNIT *hTarget;
	void *ptPath;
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
#line 429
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
			nX = (int)PathGetTargetX(cX_ptPath);
			nY = (int)PathGetTargetY(cX_ptPath);
		}
		if (!nX && !nY)
			return NULL;
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.nY = nY;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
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
	void *pInventory;
	void *hItem;
	BOOL bSameHand;
	int nType;

	if (hUnit->eType != UNIT_PLAYER)
		return 0;
	hWeapon = (UNIT *)UnitGetActiveWeapon(hUnit);
	bSameHand = TRUE;
	nType = (int)ITEMSGetType(hWeapon);
	if (nType == ITEMTYPE_1B || nType == ITEMTYPE_23)
		bSameHand = FALSE;
	pInventory = (void *)hUnit->ptInventory;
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
	void *pInventory;
	void *hItem;
	void *hOther;
	BOOL bSameHand;
	int nType;

	if (hUnit->eType != UNIT_PLAYER)
		return FALSE;
	hWeapon = (UNIT *)UnitGetActiveWeapon(hUnit);
	bSameHand = TRUE;
	nType = (int)ITEMSGetType(hWeapon);
	if (nType == ITEMTYPE_1B || nType == ITEMTYPE_23)
	{
		bSameHand = FALSE;
		if (!SkillsGetNodeType((SKILL *)UnitGetSkillThirdCached(hUnit)) && StatsGetTotalValue(hWeapon, STAT_9D))
			return TRUE;
	}
	pInventory = (void *)hUnit->ptInventory;
	hItem = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_RARM);
	if (hItem && (!bSameHand || hItem == hWeapon) && (ITEMSGetTypeStackable(hItem) || ITEMSGetTypeThrowable(hItem) || StatsGetTotalValue(hItem, STAT_7D)))
		return ITEMSValidateQuantity(hItem);
	hOther = (UNIT *)INVENTORYGetLocSlot(pInventory, BODYLOC_LARM);
	if (hOther && (!bSameHand || hItem == hWeapon) && (ITEMSGetTypeStackable(hOther) || ITEMSGetTypeThrowable(hOther) || StatsGetTotalValue(hOther, STAT_7D)))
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
	if (COMPOSITIsRangedAttack(hUnit))
	{
		if (!SkillsHasThrowQuantity(hUnit)) { PlrModeWearWeapons(ptGame, hUnit); PlrModeBreakItems(ptGame, hUnit); return FALSE; }
		return TRUE;

	}
	hWeapon = (UNIT *)UnitGetActiveWeapon(hUnit);
	if (hWeapon && ITEMSGetType(hWeapon) == ITEMTYPE_THROWING)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsAttack(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	int nMissile;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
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
	void *pInventory;
	void *hItem;
	int nBodyLoc;
	int nFound;
	int nMissile;
	UNIT *hMissile;

	pInventory = (void *)hUnit->ptInventory;
	hItem = 0;
	if (INVENTORYGetWeapon(pInventory, (UNIT **)&hItem, &nBodyLoc, &nFound))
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
	int nType;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget || hTarget->eType != UNIT_MONSTER || AiGetOwner(hTarget) != hUnit)
		return FALSE;
	nType = PlayerPetsGetType(hUnit, hTarget->dwId);
	if (nType < 3 || nType > 6)
		return FALSE;
	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill)
		return FALSE;
	SkillsSetNodeScratchC(hSkill, hTarget->dwId);
	return TRUE;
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
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	return TRUE;
}

BOOL __fastcall SkillsLeftHandThrow(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *pInventory;
	void *hItem;
	int nBodyLoc;
	int nFound;
	int nMissile;
	UNIT *hMissile;

	pInventory = (void *)hUnit->ptInventory;
	hItem = 0;
	if (INVENTORYGetWeapon(pInventory, (UNIT **)&hItem, &nBodyLoc, &nFound))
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
#line 766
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
	DWORD dwClass = hUnit->dwClassId;

	if (nSkillId < sgatSkillRanges[dwClass].nStart)
		return FALSE;
	return nSkillId < sgatSkillRanges[dwClass].nCount + sgatSkillRanges[dwClass].nStart;
}

BOOL __fastcall SkillsStart(GAME *ptGame, UNIT *hUnit)
{
	SKILLSTXT *pctSkillData;
	SKILL *hSkill;
	UNIT *hTarget;
	int nSkillId;
	int nLevel;
	BOOL bResult;
	BOOL fOk = TRUE;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!hSkill)
		return FALSE;
	nSkillId = (int)SkillsGetNodeType(hSkill);
	pctSkillData = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		if (pctSkillData->TargetableOnly && !SUnitIsHostile(ptGame, hUnit, hTarget) && !SUnitIsTargetPet(ptGame, hUnit, hTarget, nSkillId) && !SUnitIsTargetAlly(ptGame, hUnit, hTarget, nSkillId))
			fOk = FALSE;
		else if (!(hTarget->dwFlags0 & 2))
			UnitSetTarget(hUnit, 0);
		else if (hTarget->eType == UNIT_MONSTER && hTarget->dwMode == MONMODE_DEAD)
		{
			if (!pctSkillData->SelectDead)
				UnitSetTarget(hUnit, 0);
		}
		else if (pctSkillData->SelectDead)
			UnitSetTarget(hUnit, 0);
	}
	if (!fOk)
	{
		if (hUnit->eType == UNIT_PLAYER)
		{
lTown:
			PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
		}
lFalse:
		return FALSE;
	}
	nLevel = (int)SkillsCalcNodeLevel(hUnit, hSkill, 1);
	pctSkillData = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
#line 1176
	D2ASSERT(pctSkillData);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!(hTarget && !pctSkillData->TargetAlly && SUnitIsTargetAlly(ptGame, hUnit, hTarget, nSkillId)))
	{
		if (!pctSkillData->InTown && DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
		{
			UnitSetSkillThirdCached(hUnit, 0);
			switch (hUnit->eType)
			{
			case UNIT_PLAYER:
				goto lTown;
			case UNIT_MONSTER:
				return FALSE;
			}
			goto lFalse; }
		bResult = SkillsDispatch(ptGame, hUnit, nSkillId, nLevel, 0);
		if (hUnit->eType == UNIT_PLAYER && !bResult)
			PlrModeStartXY(ptGame, hUnit, NULL, PLRMODE_TOWN_NEUTRAL, 0, 0, TRUE);
		return bResult; }
	return FALSE;
}

extern BOOL sVerifyPlayerCanDoSkill(UNIT *hUnit, int eSkillId, SKILLSTXT *pctSkillData);
__inline BOOL sVerifyPlayerCanDoSkill(UNIT *hUnit, int eSkillId, SKILLSTXT *pctSkillData)
{
	DWORD dwClass = hUnit->dwClassId;

	return eSkillId >= sgatSkillRanges[dwClass].nStart && eSkillId < sgatSkillRanges[dwClass].nCount + sgatSkillRanges[dwClass].nStart;
}

static BOOL __fastcall SkillsDispatch(GAME *ptGame, UNIT *hUnit, int eSkillId, int nLevel, int nTableColumn)
{
	void		* cX_ptPath;
	SKILLSTXT *pctSkillData;
	UNIT *hTarget;
	DWORD dwMask;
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
#line 1082
				D2ASSERTMSG(FALSE, "Bad Line of Sight Check(Server)\nTell Ted Bisson");
				break;
			}
			if (!SkillsAddFieldB(nX, nY, hUnit, dwMask))
				return FALSE;
		}
	}
	if (eSkillId < NUM_COMMON_SKILLS)
	{
		if (sgppfnCommonSkillChart[eSkillId][nTableColumn])
		{
#line 1093
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgppfnCommonSkillChart[eSkillId][nTableColumn]), "sgppfnCommonSkillChart[eSkillId][nTableColumn]");
		return sgppfnCommonSkillChart[eSkillId][nTableColumn](ptGame, hUnit, nLevel);
		}
		return TRUE;
	}
	if (pctSkillData->ClassReq && hUnit->eType == UNIT_PLAYER)
	{
#line 1099
		D2ASSERTMSG(sVerifyPlayerCanDoSkill(hUnit, eSkillId, pctSkillData), "sVerifyPlayerCanDoSkill( hUnit, eSkillId, pctSkillData )");
	}
	for (i = 0; i < NUM_SKILL_CLASSES; i++)
	{
		if (eSkillId < sgatSkillRanges[i].nStart + sgatSkillRanges[i].nCount && eSkillId >= sgatSkillRanges[i].nStart)
			break;
	}
#line 1106
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnSkillPassOn[i][nTableColumn]), "sgpfnSkillPassOn[i][nTableColumn]");
	return sgpfnSkillPassOn[i][nTableColumn](ptGame, hUnit, eSkillId, nLevel);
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
	if (!((BYTE)SkillsGetNodeFlags(hSkill) & 64))
		SkillsResetNode(hSkill);
}

void __fastcall SkillsEventPeriodic(GAME *ptGame, UNIT *hUnit)
{
	SKILL *hSkill;
	int nSkillId;

	if (StatsGetState(hUnit, STATE_THUNDERSTORM))
	{
		SkillsDispatch(ptGame, hUnit, SKILL_THUNDER_STORM, (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_THUNDER_STORM), 1), 1);
		return;
	}
	hSkill = (SKILL *)UnitGetRightSkill(hUnit);
#line 1265
	D2ASSERT(hSkill);
	nSkillId = (int)SkillsGetNodeType(hSkill);
	if (((SKILLSTXT *)DataTblsGetSkill(nSkillId))->Periodic && !SUnitIsDead(hUnit))
	{
		EventAdd(ptGame, hUnit, EVENT_PERIODIC, ptGame->nFrame + 75);
		SkillsDispatch(ptGame, hUnit, nSkillId, (int)SkillsCalcNodeLevel(hUnit, hSkill, 1), 1);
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
		if (hUnit->eType == UNIT_PLAYER)
			PlayerPetsUpdateMax(hUnit);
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

void __fastcall SkillsSetCurrent(UNIT *hUnit, BOOL fLeft, int nSkill)
{
	GAME *ptGame;
	SKILLSTXT *ptSkillsTxt;
	SKILL *hOldSkill;
	STATLIST *hState;
	int nOldSkill;
	int i;

	if (nSkill == SKILL_LEFT_HAND_SWING)
		return;
	if (!fLeft)
		StatsUnitSetActiveStateBit(hUnit, STATE_55, 0);
	if (!SkillsFindByKey(hUnit, nSkill))
		return;
	hOldSkill = 0;
	if (fLeft)
		SkillsCacheLeftSkill(hUnit, nSkill);
	else
	{
		hOldSkill = (SKILL *)UnitGetRightSkill(hUnit);
		SkillsCacheRightSkill(hUnit, nSkill);
	}
	if (hUnit->eType == UNIT_PLAYER)
		SCmdSendCurrentSkill(SUnitGetClient(hUnit), (BYTE)hUnit->eType, hUnit->dwId, (BYTE)fLeft, (WORD)nSkill);
	if (fLeft)
		return;
	if (hOldSkill)
	{
		nOldSkill = (int)SkillsGetNodeType(hOldSkill);
		for (i = 0; i < sgnSkillStates; i++)
		{
			if (sgtSkillStates[i].nSkill != nOldSkill)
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
#line 1394
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgtSkillStates[i].pfnPassOn), "sgtSkillStates[i].pfnPassOn");
			sgtSkillStates[i].pfnPassOn(ptGame, hUnit, hUnit, (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, nSkill), 1), 0);
		}
		else
			SkillsDispatch(ptGame, hUnit, nSkill, (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, nSkill), 1), 1);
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
	hRoomDest = (GAMEROOM *)CollisnFindSpawnPointStep(hRoomDest, (COLPOINT *)&tCoord, 3, 40465, 5);
	if (!hRoomDest)
	{
		hRoomDest = (GAMEROOM *)DungeonGetActStartRoom(ptGame->ptAct[bAct], nLevelId, 11, &nX, &nY, 3);
		if (!hRoomDest)
			hRoomDest = hStart;
	}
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
#line 1571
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

#line 1594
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
#line 1613
	D2ASSERT(bAct == DrlgGetActNum ( eLevelIdLocal ));
	tPoint.nX = nX;
	tPoint.nY = nY;
	if (!fExact)
	{
		if (!CollisnFindSpawnPointField(hRoom, &tPoint, &tPoint, 3, 7681, 3073, 0))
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

typedef void (__fastcall *PFNSTATEDO)(GAME *ptGame, UNIT *hUnit);
struct ACTIVESTATEROW
{
 	int			nState;
 	PFNSTATEDO	pfnDo;
};
typedef struct ACTIVESTATEROW ACTIVESTATEROW;

static const ACTIVESTATEROW scptActiveStateChart[] =
{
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
#line 1922
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)scptActiveStateChart[i].pfnDo), "scptActiveStateChart[i].pfnDo");
		scptActiveStateChart[i].pfnDo(ptGame, hUnit);
	}
}

static __inline void SkillsRemovePet(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hOld;

#line 1936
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
#line 2036
	D2ASSERT(!StatsGetState (hPet, UNIT_STATE_UNINTERRUPTABLE));
	AiThinkSet(ptGame, hPet, ((MONSTERDATA *)hPet->uTypeData)->ptAi, (int)ptSummon->dwAiKind);
	MonsterRestartAi(ptGame, hPet);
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

void __fastcall SkillsCurseArea(GAME *ptGame, DWORD dwFlags, UNIT *hUnit, int nLevel, int nSkill, PFNSKILLCURSE pfnCurse)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	GAMEROOM *hRoom;
	UNIT *hTarget;
	void *ptPath;
	int nX;
	int nY;
	int nRange;
	int i;

#line 2152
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
	nRange = SkillsCalcParamOneByLevel(nSkill, nLevel);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = dwFlags;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	hRoom = (GAMEROOM *)DungeonFindRoomGame(UnitGetPathRoom(hUnit), nX, nY);
	if (!hRoom)
		return;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
#line 2180
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnCurse), "pfnCurse");
	for (i = 0; i < tFind.nNumUnits; i++)
		pfnCurse(ptGame, hUnit, tFind.phUnitsArray[i], nLevel);
	UnitFindsFreeArray(&tFind);
}

void __fastcall SkillsAreaEffect(GAME *ptGame, SKILLEFFECT *ptEffect)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	GAMEROOM *hRoom;
	int nRange;
	int i;

#line 2250
	D2ASSERT(ptEffect);
#line 2251
	D2ASSERT(ptEffect->pfnAreaAffect);
	nRange = SkillsCalcParamOneByLevel(ptEffect->nSkill, ptEffect->nLevel);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = ptEffect->dwFlags;
	tArgs.hExcluded = ptEffect->hUnit;
	tArgs.nX = ptEffect->nX;
	tArgs.nY = ptEffect->nY;
	tArgs.nDistance = nRange;
	hRoom = (GAMEROOM *)DungeonFindRoomGame(UnitGetPathRoom(ptEffect->hUnit), ptEffect->nX, ptEffect->nY);
	if (!hRoom)
		return;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, ptEffect->nX, ptEffect->nY, nRange, 0, &tArgs);
	tFind.dwFlags = ptEffect->dwFlags;
	UnitFindsFindUnits(&tFind);
#line 2280
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEffect->pfnAreaAffect), "ptEffect->pfnAreaAffect");
	for (i = 0; i < tFind.nNumUnits; i++)
		ptEffect->pfnAreaAffect(ptGame, ptEffect->hUnit, tFind.phUnitsArray[i], ptEffect->nLevel, ptEffect->dwAffectArg);
	UnitFindsFreeArray(&tFind);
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

void __fastcall SkillsSetLevel(UNIT *hUnit, int nSkill, int nLevel, DWORD dwArg)
{
	if (hUnit->eType != UNIT_MONSTER)
	{
#line 2341
		D2ASSERTMSG(nLevel <= MAX_SKILL_LEVEL, "Attempt to set skill level beyond max level!\nPlease tell Ted Bisson!");
	}
	SkillsSetSkillLevel(hUnit, nSkill, nLevel, dwArg);
	if (hUnit->eType == UNIT_PLAYER)
		PlayerPetsUpdateMax(hUnit);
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
#line 2379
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
		break;
	default:
		return;
	}
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
		return;
	switch (hUnit->dwClassId)
	{
	case MONSTER_FIREGOLEM:
		nLevel = (int)SkillsSumNodeBonus(hOwner, SKILL_FIREGOLEM);
		ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
		nValue = SkillsCalcParamThreeByLevel(SKILL_FIREGOLEM, nLevel);
		pnDamage[0] = ptMonStats->pnAttack1MinDamage[0] * nValue / 100;
		pnDamage[1] = ptMonStats->pnAttack1MaxDamage[0] * nValue / 100;
		break;
	case MONSTER_NECROSKELETON:
		nLevel = (int)SkillsSumNodeBonus(hOwner, SKILL_SKELETON_MASTERY);
		if (!nLevel)
			break;
		ptSkill = (SKILLSTXT *)DataTblsGetSkill(SKILL_SKELETON_MASTERY);
		pnDamage[0] = ptSkill->Param[1] * nLevel;
		pnDamage[1] = ptSkill->Param[1] * nLevel;
		break;
	}
}

void __fastcall SkillsElemDamage(UNIT *hUnit, DAMAGE *ptDamage, int nSkill, int nLevel)
{
	SKILLSTXT *ptSkill;
	int nLength;
	int nBonus;
	int nMin;
	int nMax;
	int nDamage;

	ptSkill = (SKILLSTXT *)DataTblsGetSkill(nSkill);
	nLevel--;
	nLength = ptSkill->ELevLen * nLevel + ptSkill->ELen;
	nBonus = ptSkill->ELev * nLevel;
	nMin = (ptSkill->EMin + nBonus) << ptSkill->HitShift;
	nMax = (ptSkill->EMax + nBonus) << ptSkill->HitShift;
	if (nMax - nMin)
		nDamage = (int)SeedRand(&hUnit->tSeed, nMax - nMin);
	else
		nDamage = 0;
	nDamage += nMin;
	switch (ptSkill->EType)
	{
	case 1:
		ptDamage->nFireDamage = nDamage;
		break;
	case 2:
		ptDamage->nLightningDamage = nDamage;
		break;
	case 4:
		ptDamage->nColdDamage = nDamage;
		ptDamage->nColdLength = nLength;
		break;
	case 3:
		ptDamage->nMagicDamage = nDamage;
		break;
	case 5:
		ptDamage->nPoisonDamage = nDamage;
		ptDamage->nPoisonLength = nLength;
		break;
	}
}

void __fastcall SkillsFindTargets(GAME *ptGame, SKILLFINDTARGET *ptTarget, UNITFINDDATA *ptFind)
{
	UNITFINDARGS tArgs;
	GAMEROOM *hRoom;
	DWORD dwFlags;
	int i;

#line 2558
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

#line 2608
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
#line 2654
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

void __fastcall SkillsLeapHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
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
	hState = (STATLIST *)StatsFindListByState(hTarget, STATE_STUNNED);
	if (!hState)
	{
		nEnd = ptGame->nFrame + 100;
		hState = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hTarget->eType, hTarget->dwId);
		if (hState)
		{
			EventAdd(ptGame, hTarget, EVENT_STATEEND, nEnd);
			StatsSetListState(hState, STATE_STUNNED);
			StatsSetListRemoveCallback(hState, (DWORD)SkillsStateRemove);
			StatsUnitLinkList(hTarget, hState);
			StatsUnitSetActiveStateBit(hTarget, STATE_STUNNED, 1);
		}
	}
	else
	{
		nEnd = ptGame->nFrame + 100;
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

BOOL __fastcall SkillsWhirlAt(GAME *ptGame, UNIT *hPlayer, UNIT *hTarget)
{
	SKILL *hSkill;

#line 2820
	D2ASSERT(hPlayer);
#line 2821
	D2ASSERT(hTarget);
#line 2822
	D2ASSERT(ptGame);
	SUnitSetMode(ptGame, hPlayer, 1);
	UnitSetSkillThirdCached(hPlayer, 0);
	hSkill = (SKILL *)SkillsFindByKey(hPlayer, 0);
	PlrModeStartID(ptGame, hPlayer, (SKILL *)hSkill, 7, hTarget->eType, hTarget->dwId, TRUE);
	return TRUE;
}

BOOL __fastcall SkillsCanBeAffected(UNIT *hUnit, int nKind)
{
	if (MonsterCanBeAffected(hUnit, nKind))
		return TRUE;
	else
		return FALSE;
}

extern int __fastcall SkillsGetManaPoints(UNIT *hUnit, int nSkill);
__inline int __fastcall SkillsGetManaPoints(UNIT *hUnit, int nSkill)
{
	SKILL *hSkill;

	hSkill = (SKILL *)SkillsFindByKey(hUnit, nSkill);
	if (!hSkill)
		return 0;
	return (int)SkillsCalcManaPoints(nSkill, SkillsCalcNodeLevel(hUnit, hSkill, 1));
}

extern void * __fastcall SkillsGetString(WORD wStringId);
__inline void * __fastcall SkillsGetString(WORD wStringId)
{
	return StrGetStringByIndex(wStringId);
}
