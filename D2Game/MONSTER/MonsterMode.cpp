#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Game\\MONSTER\\MonsterMode.cpp"
#include <stddef.h>
#include "../D2game.h"
#include "../AI/AiThink.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "Monster.h"
#include "MonsterAI.h"
#include "MonsterEval.h"
#include "MonsterMsg.h"
#include "MonsterUnique.h"
#include "MonsterMode.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlrModes.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a2q2.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUnitMsg.h"
#include "../UNIT/sunitproxy.h"
#include "../UNIT/SUNITNPC.h"
#include "../AI/AiGeneral.h"
#include "../GUILDS/Guilds.h"
#include "../SKILLS/SkillMonst.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillSor.h"
#include "Fog.imports.h"
#include "UnitStat.h"

#define UNIT_MONSTER			1
#define NUM_MONSTERMODES		16
#define NUM_DIFFICULTY_LEVELS	3
#define MMODE_DEATH				0
#define MMODE_ATTACK2			5
#define MONSTERCLASS_IRONGOLEM	291
#define MONSTERCLASS_UNDEADHORROR3	312
#define UNIT_STATE_UNINTERRUPTABLE	54
#define EVENT_RUN_AI			2
#define MAX_CHOOSE_LIST			512
#define ITEM_QUALITY_RUNE		544106866
#define ITEMCODE_NONE			544766072
#define MonsterUtilTestModeMove(hUnit, eMode) \
	((MONSTERREGIONTHIS *)ptGame)->MonsterUtilTestModeMove((DWORD)(hUnit), eMode)
#define UnitGetClass(hUnit)		((hUnit)->dwClassId)

typedef BOOL (__fastcall *PFNMONMODESTART)(GAME *ptGame, MONMODECHANGE *ptReq);
typedef int (__fastcall *PFNMONMODEDO)(GAME *ptGame, UNIT *hUnit);
typedef void (__fastcall *PFNMONMODEEND)(GAME *ptGame, UNIT *hUnit);
struct MONMODEENTRY
{
 	PFNMONMODESTART	pfnStart;
 	PFNMONMODEDO	pfnDo;
 	PFNMONMODEEND	pfnEnd;
 	BOOL		fFrameEvents;
};
typedef struct MONMODEENTRY MONMODEENTRY;

struct MONMODECHART
{
 	BOOL		bAlways;
 	BOOL		bNever;
 	DWORD		dwColumn;
};
typedef struct MONMODECHART MONMODECHART;

struct MONBOSSDROP
{
 	int			nClass;
 	int			nTreasureClass;
 	int			nQuality;
 	int			nQuest;
 	int			nQuestFlag;
 	int			nQualityQuest;
};
typedef struct MONBOSSDROP MONBOSSDROP;

struct MONITEMPERCENTTXT
{
 	BYTE		HeartPercent;
 	BYTE		BodyPartPercent;
 	BYTE		TreasureClassPercent;
 	BYTE		ComponentPercent;
};
typedef struct MONITEMPERCENTTXT MONITEMPERCENTTXT;

struct MONCHOOSEITEM
{
 	int			nIndex;
 	DWORD		dwCode;
};
typedef struct MONCHOOSEITEM MONCHOOSEITEM;

typedef void (__fastcall *PFNGAMEUNIT)(GAME *ptGame, UNIT *hUnit);

static const MONMODECHART sgatMonModeChart[NUM_MONSTERMODES] =
{
	{ FALSE, TRUE, 0 },
	{ FALSE, TRUE, 0 },
	{ TRUE, FALSE, 0 },
	{ FALSE, TRUE, 0 },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, A1Move) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, A2Move) },
	{ FALSE, TRUE, 0 },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, bCMove) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, S1Move) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, S2Move) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, S3Move) },
	{ FALSE, FALSE, offsetof(MONSTATSTXT, S4Move) },
	{ FALSE, TRUE, 0 },
	{ TRUE, FALSE, 0 },
	{ TRUE, FALSE, 0 },
	{ TRUE, FALSE, 0 },
};

static int sganChampionTC[12] =
{
	36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
};
static int PLACEHOLDER_UnreferencedData_100aae80 = sizeof(sganChampionTC) / sizeof(sganChampionTC[0]);

static MONBOSSDROP sgatBossDrops[7] =
{
	{ 156, 58, 4, 6, 6, 4 },
	{ 267, 59, 3, 2, 2, 4 },
	{ 211, 61, 4, 13, 14, 4 },
	{ 250, 60, 4, 12, 13, 4 },
	{ 242, 62, 4, 20, 22, 4 },
	{ 256, 63, 4, 22, 25, 4 },
	{ 243, 64, 4, 23, 26, 4 },
};
static DWORD sgdwBossDrops = sizeof(sgatBossDrops) / sizeof(DWORD);

static int sganRareTC[5] =
{
	65, 66, 67, 68, 69,
};
static int PLACEHOLDER_UnreferencedData_100aaf48 = sizeof(sganRareTC) / sizeof(sganRareTC[0]);

static DWORD sgadwNoComponent[4] =
{
	544500076, 543450477, 544831080, 543712116,
};
static DWORD sgdwNoComponent = sizeof(sgadwNoComponent) / sizeof(DWORD);

static BYTE sgabEndToNeutral[NUM_MONSTERMODES] =
{
	0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
};

static BOOL sgbMonModesOff;

void __fastcall MonsterModeCriticalHit(UNIT *hUnit, UNIT *hTarget, DAMAGE *ptDamage)
{
	if (hUnit->eType != UNIT_MONSTER)
		return;
	if ((int)SeedRand(&hUnit->tSeed, 100) >= 5)
		return;
	ptDamage->nPhysicalDamage <<= 1;
	ptDamage->nFireDamage <<= 1;
	ptDamage->nLightningDamage <<= 1;
	ptDamage->nMagicDamage <<= 1;
	ptDamage->nColdDamage <<= 1;
	ptDamage->nPoisonDamage <<= 1;
	if (hTarget && !SUnitDmgSetFlag(ptDamage, 16))
		UnitAddAnimOverlay(hTarget, UNIT_STATE_UNINTERRUPTABLE, 0);
}

void __fastcall MonsterModeClearOverride(UNIT *hUnit)
{
	MONMODEDATA *ptModeData;

	ptModeData = ((MONSTERDATA *)(hUnit->uTypeData))->ptModeData;
	ptModeData->dwPathTypeNext = 0;
	ptModeData->nVelocityNext = 0;
	ptModeData->bDistMaxNext = 0;
}

DWORD __fastcall MonsterModeDataGetVelocity(MONMODEDATA *ptModeData)
{
	return ptModeData->nVelocity;
}

void __fastcall MonsterModeSetOverride(MONMODEDATA *ptModeData, DWORD dwPathType, DWORD dwVelocity, BYTE bDistMax)
{
	if (dwPathType)
		ptModeData->dwPathTypeNext = dwPathType;
	if (dwVelocity)
		ptModeData->nVelocityNext = dwVelocity;
	if (bDistMax)
	{
		if (bDistMax >= 78)
			bDistMax = 77;
		ptModeData->bDistMaxNext = bDistMax;
	}
}

MONMODEDATA * __fastcall MonsterModeCreate(GAME *ptGame)
{
	MONMODEDATA *ptModeData;
	int i;

#line 300
	ptModeData = (MONMODEDATA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(MONMODEDATA));
	for (i = 0; i < (int)(sizeof(MONMODEDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptModeData)[i] = 0;
	return ptModeData;
}

void __fastcall MonsterModeFree(GAME *ptGame, MONMODEDATA *ptModeData)
{
#line 308
	D2FREEPOOL(ptGame->pMemPool, ptModeData);
}

static inline void MonsterModeDropRare(GAME *ptGame, UNIT *hUnit, BOOL bChampion, MONMODECHANGE *ptReq, BOOL *pbDropped)
{
	GAMEROOM *hRoom;
	BYTE bAct;
	void *ptMonsterStats;
	void *ptTreasureClass;
	DWORD dwCode;
	int nQuality;
	int nTreasureClass;
	UNIT *hItem;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 739
	D2ASSERT(hRoom);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptMonsterStats = (void *)MonsterTblsGetStats(hUnit->dwClassId);
#line 743
	D2ASSERT(ptMonsterStats);
	if (ptGame->bDifficultyLevel)
		nTreasureClass = 69;
	else if (bAct < 4)
		nTreasureClass = sganRareTC[bAct];
	else
		nTreasureClass = sganRareTC[4];
	ptTreasureClass = (void *)MonsterTblsGetTreasureClass(nTreasureClass);
#line 754
	D2ASSERT(ptTreasureClass);
	dwCode = ITEMSModeDrawCode(ptGame, (struct ITEMCODELIST *)ptTreasureClass, hUnit, bChampion);
#line 758
	D2ASSERT(dwCode);
	nQuality = 0;
	if (bChampion)
	{
		if (bAct > 2 && !(SeedNext(&hUnit->tSeed) & 7))
			nQuality = 6;
		else
			nQuality = 4;
	}
	if (!dwCode)
		return;
	if (!bChampion)
	{
		ITEMSTXT *ptItemsTxt;
		DWORD dwIndex;

		ptItemsTxt = (ITEMSTXT *)ItemTblsFindItemByCode(dwCode, (int *)&dwIndex);
		if (StatsUnitGetValue(hUnit, 12) + 3 < ptItemsTxt->level)
			return;
	}
	MonsterModeAdjustQuality(ptReq, &nQuality, dwCode);
	hItem = MonsterModeCreateItem(ptGame, hUnit, dwCode, nQuality);
	if (!hItem)
		return;
	MonsterModeGoldFind(hItem, ptReq);
	if (!bChampion)
		return;
	if (!ITEMSTestModTypeMagicOrAbove(hItem))
		MonsterModeDropMagic(ptGame, hUnit, ptReq, nQuality);
	*pbDropped = TRUE;
}

extern BOOL MonsterModeIsNoComponent(DWORD dwCode);
__inline BOOL MonsterModeIsNoComponent(DWORD dwCode)
{
	DWORD j;

	for (j = 0; j < sgdwNoComponent; j++)
	{
		if (dwCode == sgadwNoComponent[j])
			return TRUE;
	}
	return FALSE;
}

static inline void MonsterModeDropComponents(GAME *ptGame, UNIT *hUnit, MONMODECHANGE *ptReq, BOOL *pbDropped)
{
	GAMEROOM *hRoom;
	MONSTATSTXT *ptMonsterStats;
	MONITEMPERCENTTXT *ptPercent;
	DWORD nPlayers;
	DWORD dwCode;
	DWORD dwChance;
	DWORD i;
	BYTE bComponent;
	int nQuality;
	UNIT *hItem;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 821
	D2ASSERT(hRoom);
	nPlayers = (DWORD)PlayerCountAlive(ptGame);
	ptMonsterStats = ((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)));
#line 825
	D2ASSERT(ptMonsterStats);
	ptPercent = (MONITEMPERCENTTXT *)MonsterTblsGetMonItemPercent(0);
	if (ptMonsterStats->bSpawnComponents != 1 || ptPercent->ComponentPercent <= 0)
		return;
	for (i = 0; i < 16; i++)
	{
		if (*pbDropped)
			return;
		bComponent = hUnit->abComponentVariations[(BYTE)i];
		dwCode = MonsterRandGetComponentCode(hUnit, i, bComponent);
		if (!dwCode)
			continue;
		if (MonsterModeIsNoComponent(dwCode))
			continue;
		dwChance = ptPercent->ComponentPercent * nPlayers;
		if (dwChance > 90)
			dwChance = 90;
		nQuality = 0;
		if (SeedRand(&hUnit->tSeed, 100) >= dwChance)
			continue;
		dwCode = MonsterModeChooseItem(hUnit, dwCode);
		if (!dwCode)
			continue;
		MonsterModeAdjustQuality(ptReq, &nQuality, dwCode);
		hItem = MonsterModeCreateItem(ptGame, hUnit, dwCode, nQuality);
		if (!hItem)
			continue;
		MonsterModeGoldFind(hItem, ptReq);
		if (ITEMSTestModTypeMagicOrAbove(hItem))
			*pbDropped = TRUE;
	}
}

static __inline DWORD MonsterModeGetBossIndex(int nClass)
{
	DWORD i;

	for (i = 0; i < sgdwBossDrops; i++)
	{
		if (nClass == sgatBossDrops[i].nClass)
			return i;
	}
#line 887
	D2FATAL("Boss is not in table!");
	return 0;
}

static void __fastcall MonsterModeDropUnique(GAME *ptGame, UNIT *hUnit);

void __fastcall MonsterModeDropItems(GAME *ptGame, MONMODECHANGE *ptReq, DWORD dwUnused)
{
	UNIT *hUnit;
	GAMEROOM *hRoom;
	MONSTATSTXT *ptMonsterStats;
	MONITEMPERCENTTXT *ptPercent;
	struct MONSTERUNIQUE *ptUnique;
	DWORD dwCode;
	int nPlayers;
	BOOL bChampion;
	BOOL bDropped;

	int nChance;
	DWORD dwChance;
	UNIT *hItem;

	hUnit = ptReq->hUnit;
#line 935
	D2ASSERT(hUnit);
	if (hUnit->dwFlags0 & 131072)
		return;
#line 946
	D2ASSERTMSG(hUnit->dwClassId != 344, "A bone wall died and didn't have the UNIT_MASK_SPAWNNOITEM bit set!");
	if (CollisnTestPoint((GAMEROOM *)UnitGetPathRoom(hUnit), UnitGetX(hUnit), UnitGetY(hUnit), 2049))
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 953
	D2ASSERT(hRoom);
	nPlayers = PlayerCountAlive(ptGame);
	bDropped = FALSE;
	ptMonsterStats = ((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)));
#line 960
	D2ASSERT(ptMonsterStats);
	bChampion = FALSE;
	ptUnique = ((MONSTERDATA *)(hUnit->uTypeData))->ptUnique;
	if (ptUnique)
	{
		if (((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)))->bIsNPC || MonsterUniqueIsCounted(ptUnique))
			bChampion = TRUE;
		if (MonsterUniqueIsChampion(ptUnique))
		{
			if (SeedRand(&hUnit->tSeed, 100) < 40)
				bChampion = TRUE;
			else
			{
				struct ITEMCODELIST *ptTreasureClass;

				bChampion = FALSE;
				ptTreasureClass = (struct ITEMCODELIST *)MonsterTblsGetTreasureClass(1);
				dwCode = ITEMSModeDrawCode(ptGame, ptTreasureClass, hUnit, FALSE);
				if (dwCode)
				{ int nQuality;
					nQuality = 0;
					MonsterModeAdjustQuality(ptReq, &nQuality, dwCode);
					hItem = MonsterModeCreateItem(ptGame, hUnit, dwCode, nQuality);
					if (hItem)
					{
						UnitStatSet(hItem, 14, (DWORD)StatsUnitGetValue(hItem, 14) * 5);
						MonsterModeGoldFind(hItem, ptReq);
					}
				}
			}
		}
	}
	if (ptMonsterStats->bSpawnComponents == 1)
		ptPercent = (MONITEMPERCENTTXT *)MonsterTblsGetMonItemPercent(0);
	else
		ptPercent = (MONITEMPERCENTTXT *)MonsterTblsGetMonItemPercent(1);
#line 1003
	D2ASSERT(ptPercent);
	MonsterModeDropComponents(ptGame, hUnit, ptReq, &bDropped);
	if (!bDropped)
	{
		nChance = ptPercent->TreasureClassPercent * nPlayers + ptMonsterStats->bSpawnPctBonus;
		if (nChance >= 90)
			nChance = 90;
		if (bChampion || SeedRand(&hUnit->tSeed, 100) < (DWORD)nChance)
		{
			if (SeedRand(&hUnit->tSeed, 100) < 5)
				MonsterModeDropRare(ptGame, hUnit, bChampion, ptReq, &bDropped);
			else
				MonsterModeDropTreasure(ptGame, hUnit, bChampion, ptReq, &bDropped);
		}
	}
	dwChance = ptPercent->HeartPercent * (DWORD)nPlayers;
	if (dwChance > 90)
		dwChance = 90;
	if (SeedRand(&hUnit->tSeed, 100) < dwChance && ptMonsterStats->Heart != ITEMCODE_NONE)
		MonsterModeCreateItem(ptGame, hUnit, ptMonsterStats->Heart, 2);
	if (SeedRand(&hUnit->tSeed, 100) < dwChance && ptMonsterStats->BodyPart != ITEMCODE_NONE)
		MonsterModeCreateItem(ptGame, hUnit, ptMonsterStats->BodyPart, 2);
	MonsterModeDropUnique(ptGame, hUnit);
	MonsterModeDropBoss(ptGame, hUnit, ptReq);
}

UNIT * __fastcall MonsterModeCreateItem(GAME *ptGame, UNIT *hUnit, DWORD dwCode, int nQuality)
{
	int nClass;
	COLPOINT tFrom;
	COLPOINT tTo;
	GAMEROOM *hRoom;
	ITEMCREATE tCreate;
	int i;

	nClass = ItemTblsFindItemIndexByCode(dwCode);
	if (!(nClass == -1)) {
		UnitGetPosition(hUnit, &tFrom);
		hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tFrom, &tTo, 1);
		if (!hRoom)
			return NULL;
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.hSpawner = hUnit;
		tCreate.ptGame = ptGame;
		tCreate.dwClassId = nClass;
		tCreate.ptSeed = NULL;
		tCreate.wVersion = ptGame->wField50New;
		tCreate.dwMode = 3;
		tCreate.nX = tTo.nX;
		tCreate.nY = tTo.nY;
		tCreate.wCreateFlags = 1;
		tCreate.hRoom = hRoom;
		tCreate.dwQuality = nQuality;
		tCreate.nLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
		return ITEMSCreateFromRecord(ptGame, &tCreate, FALSE); }
	return NULL;
}

void __fastcall MonsterModeAdjustQuality(MONMODECHANGE *ptReq, int *pnQuality, DWORD dwCode)
{
	int nClass;
	int nMagicFind;

	nClass = ItemTblsFindItemIndexByCode(dwCode);
	if (!ptReq->hTarget)
		return;
	if (*pnQuality == 4 || *pnQuality == 6 || *pnQuality == 7 || *pnQuality == 5)
		return;
	nMagicFind = (int)StatsGetTotalValue(ptReq->hTarget, 80);
	if (!nMagicFind)
		return;
	ITEMSRollMagicQuality(ptReq->hUnit, StatsUnitGetValue(ptReq->hUnit, 12), nMagicFind, nClass, (DWORD *)pnQuality);
}

void __fastcall MonsterModeGoldFind(UNIT *hItem, MONMODECHANGE *ptReq)
{
	int nPercent;
	int nGold;

#line 442
	if (!hItem || ITEMSGetType(hItem) != 4)
		return;
	nPercent = 100;
	if (ptReq->hTarget)
		nPercent = (int)StatsGetTotalValue(ptReq->hTarget, 79) + 100;
	nGold = StatsUnitGetValue(hItem, 14);
	UnitStatSet(hItem, 14, nGold * nPercent / 100);
}

static inline void MonsterModeChooseAdd(MONCHOOSEITEM *ptList, int *pnCount  , int nIndex, DWORD dwCode)
{
#line 467
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ptList[*pnCount].dwCode = dwCode;
	ptList[*pnCount].nIndex = nIndex;
	(*pnCount)++;
}

static inline DWORD MonsterModeChooseDraw(UNIT *hUnit, MONCHOOSEITEM *ptList, int nCount  )
{
	int nFindIndex;

	nFindIndex = (int)SeedRand(&hUnit->tSeed, nCount);
#line 483
	D2ASSERT(nFindIndex < nCount);
	return ptList[nFindIndex].dwCode;
}

DWORD __fastcall MonsterModeChooseItem(UNIT *hUnit, DWORD dwCode)
{
	DWORD dwIndex;
	ITEMSTXT *ptItemsTxt;
	DWORD dwLevel;
	DWORD dwType;
	ITEMSTATSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptFirst;
	ITEMSTXT *ptStat;
	int nFirst;
	int nRecords;
	int nCount;
	int i;
	MONCHOOSEITEM atList[MAX_CHOOSE_LIST];

	ptItemsTxt = (ITEMSTXT *)ItemTblsFindItemByCode(dwCode, (int *)&dwIndex);
	if (ptItemsTxt)
	{
		dwLevel = (DWORD)ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
		if (ptItemsTxt->level <= dwLevel + 2)
			return dwCode;
		dwType = ITEMSGetTypeNoCheck(dwIndex);
		ptDataTblDesc = (ITEMSTATSDATATBLDESC *)ItemTblsGetItemStatsDesc();
#line 506
		D2ASSERT(ptDataTblDesc);
		nRecords = 0;
		nFirst = 0;
		ptFirst = NULL;
		if (ITEMSIsAByIndex(dwIndex, 50))
		{
			nFirst = ptDataTblDesc->ptArmorStart - ptDataTblDesc->ptItemStats;
			nRecords = ptDataTblDesc->ptMiscStart - ptDataTblDesc->ptArmorStart;
			ptFirst = ptDataTblDesc->ptArmorStart;
		}
		else if (ITEMSIsAByIndex(dwIndex, 45))
		{
			nFirst = ptDataTblDesc->ptWeaponsStart - ptDataTblDesc->ptItemStats;
			nRecords = ptDataTblDesc->ptArmorStart - ptDataTblDesc->ptWeaponsStart;
			ptFirst = ptDataTblDesc->ptWeaponsStart;
		}
		else if (ITEMSIsAByIndex(dwIndex, 52))
		{
			nFirst = ptDataTblDesc->ptMiscStart - ptDataTblDesc->ptItemStats;
			nRecords = &ptDataTblDesc->ptItemStats[ptDataTblDesc->nSize] - ptDataTblDesc->ptMiscStart;
			ptFirst = ptDataTblDesc->ptMiscStart;
		}
		nCount = 0;
		for (i = 0; i < nRecords; i++)
		{
			ptStat = ptFirst + i;
#line 527
			D2ASSERT(ptStat);
			if (ptStat->type == (BYTE)dwType && ptStat->level <= dwLevel && ptStat->spawnable && !ptStat->quest)
				MonsterModeChooseAdd(atList, &nCount, nFirst + i, ptStat->code); }
		if (nCount <= 0)
			return 0;
		return MonsterModeChooseDraw(hUnit, atList, nCount); }
	return 0;
}

void __fastcall MonsterModeDropMagic(GAME *ptGame, UNIT *hUnit, MONMODECHANGE *ptReq, int nQuality)
{
	GAMEROOM *hRoom;
	BYTE bAct;
	void *ptMonsterStats;
	void *ptTreasureClass;
	DWORD dwCode;
	DWORD dwTries;
	BOOL bDone;
	int nIdx;
	UNIT *hItem;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 551
	D2ASSERT(hRoom);
	bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	ptMonsterStats = (void *)MonsterTblsGetStats(hUnit->dwClassId);
#line 555
	D2ASSERT(ptMonsterStats);
	dwTries = 0;
	bDone = FALSE;
	while (!bDone)
	{
		nIdx = (int)SeedRand(&hUnit->tSeed, 3);
		ptTreasureClass = (void *)MonsterTblsGetTreasureClass(sganChampionTC[bAct * 3 + nIdx]);
#line 563
		D2ASSERT(ptTreasureClass);
		dwCode = ITEMSModeDrawCode(ptGame, (struct ITEMCODELIST *)ptTreasureClass, hUnit, FALSE);
#line 568
		D2ASSERT(dwCode);
		MonsterModeAdjustQuality(ptReq, &nQuality, dwCode);
		hItem = MonsterModeCreateItem(ptGame, hUnit, dwCode, nQuality);
		if (hItem)
		{
			MonsterModeGoldFind(hItem, ptReq);
			if (ITEMSTestModTypeMagicOrAbove(hItem))
				bDone = TRUE;
			else
				ITEMSFree(ptGame, hItem);
		}
		dwTries++;
		if (dwTries > 250)
		{
#line 583
			D2WARN("We tried 250 times to create a magic item!\nPlease tell Jon Morin");
			return;
		}
	}
}

static void __fastcall MonsterModeDropTreasure(GAME *ptGame, UNIT *hUnit, BOOL bChampion, MONMODECHANGE *ptReq, BOOL *pbDropped)
{
	GAMEROOM *hRoom;
	BYTE bAct;
	MONSTATSTXT *ptMonsterStats;
	int nDifficulty;
	int nCount;
	int nIndex;
	int nTreasureClass;
	void *ptTreasureClass;
	DWORD dwCode;
	int nQuality;
	UNIT *hItem;
	DWORD dwTmp;
	int nLevelId;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 663
	D2ASSERT(hRoom);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	bAct = DrlgGetActNum(nLevelId);
	ptMonsterStats = ((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)));
#line 667
	D2ASSERT(ptMonsterStats);
	nDifficulty = ptGame->bDifficultyLevel;
#line 670
	D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	for (nCount = 0; nCount < 4; nCount++)
	{
		if (!ptMonsterStats->TreasureClass[nDifficulty][nCount])
			break;
	}
	if (!nCount)
		return;
	nIndex = (int)SeedRand(&hUnit->tSeed, nCount);
	nTreasureClass = ptMonsterStats->TreasureClass[nDifficulty][nIndex];
	if (bChampion)
	{
		nIndex = (int)SeedRand(&hUnit->tSeed, 3);
		nTreasureClass = sganChampionTC[bAct * 3 + nIndex];
	}
	ptTreasureClass = (void *)MonsterTblsGetTreasureClass(nTreasureClass);
#line 686
	D2ASSERT(ptTreasureClass);
	dwTmp = ITEMSModeDrawCode(ptGame, (struct ITEMCODELIST *)ptTreasureClass, hUnit, bChampion);
	if (!dwTmp)
	{
#line 693
		ErrorManagerLog("ITEMSGetItemInTreasureClass() call at line %d of file %s failed.\n", __LINE__, D2_THIS_FILE);
		dwTmp = ITEM_QUALITY_RUNE;
	}
	dwCode = dwTmp;
	nQuality = 0;
	if (bChampion)
	{
		if (bAct > 2 && !(SeedNext(&hUnit->tSeed) & 7))
			nQuality = 6;
		else
			nQuality = 4;
	}
	else
		dwCode = MonsterModeChooseItem(hUnit, dwCode);
	if (!dwCode)
		return;
	MonsterModeAdjustQuality(ptReq, &nQuality, dwCode);
	hItem = MonsterModeCreateItem(ptGame, hUnit, dwCode, nQuality);
	if (!hItem)
		return;
	MonsterModeGoldFind(hItem, ptReq);
	if (!bChampion)
		return;
	if (!ITEMSTestModTypeMagicOrAbove(hItem))
		MonsterModeDropMagic(ptGame, hUnit, ptReq, nQuality);
	*pbDropped = TRUE;
}

void __fastcall MonsterModeDropBoss(GAME *ptGame, UNIT *hUnit, MONMODECHANGE *ptReq)
{
	struct { DWORD dwTries; BOOL bDone; DWORD dwOwnerType; DWORD dwOwnerId; BOOL bQuest; } t;
	void *ptTreasureClass;
	DWORD dwCode;
	UNIT *hPlayer;
	UNIT *hTarget;
	void *ptQuest;
	UNIT *hItem;
	int nBoss;

	if (!MonsterRegionUnitIsBoss(0, hUnit))
		return;
	nBoss = (int)MonsterModeGetBossIndex(hUnit->dwClassId);
	t.bQuest = QuestsTestQuest(ptGame, sgatBossDrops[nBoss].nQuest);
	t.dwTries = 0;
	t.bDone = FALSE;
	while (!t.bDone)
	{
		int nQuality;

		ptTreasureClass = (void *)MonsterTblsGetTreasureClass(sgatBossDrops[nBoss].nTreasureClass);
#line 600
		D2ASSERT(ptTreasureClass);
		dwCode = ITEMSModeDrawCode(ptGame, (struct ITEMCODELIST *)ptTreasureClass, hUnit, TRUE);
#line 604
		D2ASSERT(dwCode);
		nQuality = sgatBossDrops[nBoss].nQuality;
		hPlayer = NULL;
		hTarget = ptReq->hTarget;
		if (hTarget)
		{
			if (hTarget->eType == UNIT_PLAYER)
				hPlayer = hTarget;
			else if (ptReq->hTarget && ptReq->hTarget->eType == UNIT_MONSTER)
			{
				AiGetOwnerId(hTarget, &t.dwOwnerId, &t.dwOwnerType);
				if (t.dwOwnerType == UNIT_PLAYER)
					hPlayer = SUnitFind(ptGame, UNIT_PLAYER, t.dwOwnerId);
			}
		}
		ptQuest = NULL;
		if (hPlayer)
			ptQuest = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (t.bQuest && ptQuest)
		{
			if (!StepTestGridBit(ptQuest, sgatBossDrops[nBoss].nQuestFlag, 0) && !StepTestGridBit(ptQuest, sgatBossDrops[nBoss].nQuestFlag, 1))
				nQuality = sgatBossDrops[nBoss].nQualityQuest;
		}
		MonsterModeAdjustQuality(ptReq, &nQuality, dwCode);
		hItem = MonsterModeCreateItem(ptGame, hUnit, dwCode, nQuality);
		if (hItem)
		{
			MonsterModeGoldFind(hItem, ptReq);
			if ((int)ITEMSDataGetModType(hItem) == nQuality)
				t.bDone = TRUE;
			else
				ITEMSFree(ptGame, hItem);
		}
		t.dwTries++;
		if (t.dwTries > 250)
		{
#line 652
			D2WARN("We tried 250 times to create a magic item!\nPlease tell Jon Morin");
			return;
		}
	}
}

static void __fastcall MonsterModeDropUnique(GAME *ptGame, UNIT *hUnit)
{
	struct MONSTERUNIQUE *ptUnique;
	DWORD dwExtra;
	DWORD dwCode;

	ptUnique = ((MONSTERDATA *)(hUnit->uTypeData))->ptUnique;
	dwExtra = 0;
	if (ptUnique && (MonsterRegionUnitIsBoss(0, hUnit) || MonsterUniqueIsChampion(ptUnique) || MonsterUniqueIsCounted(ptUnique)))
		dwExtra = 1;
	dwCode = ITEMSGetHealingPotion(hUnit);
#line 921
	D2ASSERT(dwCode);
	for (; dwExtra > 0; dwExtra--)
		MonsterModeCreateItem(ptGame, hUnit, dwCode, 2);
}

void __fastcall MonsterModeRegen(GAME *ptGame, UNIT *hUnit)
{
	int nRegen;
	int nLife;
	int nMaxLife;
	DWORD dwState;
	DWORD dwUnitId;
	UNIT *hKiller;
	int anStates[2];
	int i;

	if (StatsGetState(hUnit, 52))
		return;
	nRegen = StatsUnitGetValue(hUnit, 74);
	if (StatsUnitTestRegenBaseOnly(hUnit))
		nRegen -= StatsUnitGetBaseValue(hUnit, 74);
	if (!nRegen)
		return;
	nLife = StatsUnitGetValue(hUnit, 6);
	nMaxLife = StatsUnitCalcMaxHp(hUnit);
	nLife += nRegen;
	if (nLife > nMaxLife)
	{
		EventRemoveByType(ptGame, hUnit, 3);
		nLife = nMaxLife;
	}
	else if (nLife > 0)
	{
		EventRemoveByType(ptGame, hUnit, 3);
		EventAdd(ptGame, hUnit, 3, ptGame->nFrame + 1);
	}
	if (nLife < 1)
		nLife = 0;
	StatsUnitSetValue(hUnit, 6, nLife);
	if (nLife)
		return;
	if (!hUnit->dwMode || hUnit->dwMode == 12)
		return;
	anStates[0] = 2;
	anStates[1] = 62;
	dwState = 0;
	for (i = 0; i < 2 && !dwState; i++)
		dwState = (DWORD)StatsFindListByState(hUnit, anStates[i]);
	UNIT5(hUnit)->dwHitClass = 0;
	hKiller = NULL;
	if (dwState)
	{
		dwUnitId = StatsGetListSourceId((void *)dwState);
		hKiller = SUnitFind(ptGame, StatsGetListSourceType((void *)dwState), dwUnitId);
	}
	if (StatsGetState(hUnit, UNIT_STATE_UNINTERRUPTABLE))
	{
		StatsUnitSetActiveStateBit(hUnit, 92, 1);
		return;
	}
	SUnitDmgKill(ptGame, hUnit, hKiller, 1);
}

static __inline void MonsterModeFireQuills(GAME *ptGame, UNIT *hUnit, int nSkill)
{
	PATH *ptPath;
	UNIT *hTarget;
	int nTargetX;
	int nTargetY;
	int nStepX;
	int nStepY;
	int nCount;
	MONSTATSTXT *ptMonsterStats;
	D2SEED tSeed;

	ptPath = hUnit->ptPath;
	hTarget = SUnitGetTarget(ptGame, hUnit);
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
	nStepX = 5;
	nStepY = 5;
	PathSetTarget(ptPath, 0);
	SeedInit(&tSeed);
	SeedSet(&tSeed, 1397049683);
	tSeed.dwHigh = hUnit->dwId;
	ptMonsterStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	for (nCount = ptMonsterStats->AIParam[2]; nCount > 0; nCount--)
	{
		if (SeedNext(&tSeed) & 1)
			nStepX = -nStepX;
		if (SeedNext(&tSeed) & 1)
			nStepY = -nStepY;
		PathSetTargetCoord(ptPath, nTargetX + nStepX, nTargetY + nStepY);
		SkillsCreateMissile(ptGame, nSkill, hUnit, 1, 0, 0, 0, 0, 0);
	}
	PathSetTarget(ptPath, hTarget);
}

void __fastcall MonsterModeUseSkill(GAME *ptGame, UNIT *hUnit, int nSkillArg)
{
	int nSkill;
	int nLevel;

	if (!hUnit)
		return;
	nSkill = (int)MonsterRegionGetMissileField(hUnit, nSkillArg);
	if (nSkill == 65535)
		return;
	nLevel = ((MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel))->MonsterSkillBonus + 1;
	if (hUnit->dwFlags0 & 512)
		nLevel = StatsUnitGetValue(hUnit, 12);
	if (!SkillsCreateMissile(ptGame, nSkill, hUnit, nLevel, 0, 0, 0, 0, 1))
		return;
	if (MonsterUnitGetTypeLocalIndex(hUnit) != 63)
		return;
	MonsterModeFireQuills(ptGame, hUnit, nSkill);
}

static void MonsterModeSetAtTarget(GAME *ptGame, UNIT *hUnit, int eMode)
{
	MONMODECHANGE tReq;

	MonsterModeInit(hUnit, eMode, &tReq);
	tReq.hTarget = SUnitGetTarget(ptGame, hUnit);
	MonsterModeSet(ptGame, &tReq, TRUE);
}

void __fastcall MonsterModeEndAttack(GAME *ptGame, UNIT *hUnit)
{
	int nMode;
	int nIndex;

	nMode = hUnit->dwMode;
	nIndex = (int)MonsterUnitGetTypeLocalIndex(hUnit);
	if (((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(nIndex)))->SplEndGeneric)
	{
		if (nIndex == 110)
		{
			if (nMode == 8)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
				return;
			}
		}
		else if (nIndex == 247)
		{
			if (nMode == 14)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
				return;
			}
		}
		else if (nIndex == 136)
		{
			if (nMode == 10 || nMode == 11)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
				return;
			}
		}
		else if (nIndex == 230 || nIndex == 231)
		{
			MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
			return;
		}
		else if (nIndex == 118)
		{
			if (nMode == 2)
			{
				MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
				return;
			}
		}
		else if (nIndex == 403)
		{
			MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
			return;
		}
	}
	if (sgabEndToNeutral[nMode])
	{
		UnitSetMode(hUnit, 1);
		MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
		return;
	}
#line 1386
	D2ASSERT(! StatsGetState (hUnit, UNIT_STATE_UNINTERRUPTABLE));
	if (StatsGetState(hUnit, UNIT_STATE_UNINTERRUPTABLE))
	{
		SUnitSetStateEndLinked(hUnit, 0);
		if (SUnitIsDead(hUnit))
			return;
	}
	MonsterModeSetAtTarget(ptGame, hUnit, 1);
}

void __fastcall MonsterModeEndSpecialA(GAME *ptGame, UNIT *hUnit)
{
	MonsterModeSetAtTarget(ptGame, hUnit, 8);
	MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
}

void __fastcall MonsterModeEndSpecialB(GAME *ptGame, UNIT *hUnit)
{
	MonsterModeSetAtTarget(ptGame, hUnit, 8);
	MonsterModeProcessEvent(ptGame, hUnit, EVENT_RUN_AI);
}

int __fastcall MonsterModeUpdateWait(GAME *ptGame, UNIT *hUnit)
{
	EventRemoveByType(ptGame, hUnit, 0);
	return 1;
}

BOOL __fastcall MonsterModeStartDeath(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	int nIndex;
	int nX;
	int nY;
	DWORD dwSource;
	int nLife;
	int nBase;
	int nRand;
	DAMAGE tDamage;
	int i;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 0);
	MonsterModeKill(ptGame, hUnit, ptReq->bDirection);
	MonsterModeDropItems(ptGame, ptReq, 0);
	MonsterRegionAddAligned((DWORD *)&ptGame->pMonRegions, hUnit);
	DungeonRoomRingBufferPush(UnitGetPathRoom(hUnit), hUnit->dwId);
	if (!((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)))->bDeathDamage)
		return TRUE;
	nIndex = (int)MonsterUnitGetTypeLocalIndex(hUnit);
	if (nIndex == 212)
	{
		nX = (int)UnitGetX(hUnit);
		nY = (int)UnitGetY(hUnit);
		dwSource = (DWORD)SkillsCreateMissile(ptGame, MISSILE_MONSTERCORPSEEXPLODE, hUnit, 1, 0, 0, nX, nY, 1);
		if (!dwSource)
			return TRUE;
		nLife = StatsUnitGetBaseValue(hUnit, 7);
		nBase = nLife * 75 / 100;
		if (nLife - nBase)
			nRand = (int)SeedRand(&hUnit->tSeed, nLife - nBase);
		else
			nRand = 0;
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.nPhysicalDamage = (nRand + nBase) >> 3;
		SUnitDmgSplash(ptGame, (UNIT *)dwSource, nX, nY, 4, &tDamage, FALSE, FALSE, NULL, 1409);
		return TRUE;
	}
	if (nIndex == 392 || nIndex == 393)
		MonsterModeDeathBlast(ptGame, hUnit);
	return TRUE;
}

void __fastcall MonsterModeKill(GAME *ptGame, UNIT *hUnit, BYTE bDirection)
{
	MONSTATSTXT *ptMonsterStats;
	PATH *ptPath;

	if (UNIT5(hUnit)->ptChatNode)
	{
		ChatNodeFree(ptGame->pMemPool, UNIT5(hUnit)->ptChatNode);
		UNIT5(hUnit)->ptChatNode = NULL;
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 256;
	}
	AiPassLeadership(hUnit);
	ptMonsterStats = ((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)));
	TargetsRemove(ptGame, hUnit);
	hUnit->dwFlags0 &= 0xFFFF7FF3;
	StatsUnitFreeLists(hUnit);
	StatsUnitCommitPendingFlags(hUnit, MonsterRegionUnitIsBoss(ptMonsterStats, hUnit));
	if (StatsUnitTestStateGroupB(hUnit))
		hUnit->dwFlags0 &= ~2;
	ptPath = hUnit->ptPath;
	MonsterUnitGetTypeLocalIndex(hUnit);
	if (!ptMonsterStats->bDeadCollision)
		PathReplaceCollisionMask(hUnit, 1);
	PathSetFacingImmediate(ptPath, bDirection);
	MonsterRemoveEvents(ptGame, hUnit);
}

void __fastcall MonsterModeDeathBlast(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hOther;
	DAMAGE tDamage;
	int i;

	for (hOther = ((GAMEROOM *)UnitGetPathRoom(hUnit))->ptUnitFirst; hOther; hOther = hOther->ptRoomNext)
	{
		if (hOther->eType != UNIT_PLAYER || hOther->dwMode == 17)
			continue;
		if (UnitGetProximityMetric(hUnit, hOther) > 2)
			continue;
		if (UnitTestLineBlockedIgnoring(hOther, hUnit, 7169))
			continue;
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.nPhysicalDamage = StatsUnitGetValue(hOther, 6) >> 5;
		tDamage.wFlags = 1;
		if (!StatsGetState(hOther, UNIT_STATE_UNINTERRUPTABLE))
			tDamage.wFlags |= 4;
		SUnitDmgResist(hUnit, hOther, &tDamage);
		SUnitDmgApply(ptGame, hUnit, hOther, 1, &tDamage);
		SUnitDmgReact(ptGame, hUnit, hOther, &tDamage);
	}
}

void __fastcall MonsterModeEndDeath(GAME *ptGame, UNIT *hUnit)
{
	int nIndex;

#line 1541
	D2ASSERT(hUnit);
	SUnitSetMode(ptGame, hUnit, 12);
	nIndex = (int)MonsterUnitGetTypeLocalIndex(hUnit);
	if (((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(nIndex)))->SplEndDeath && nIndex == 278)
	{
		MonsterChangeClass(ptGame, hUnit, hUnit->dwClassId - 137, 1);
		MonsterRestartAi(ptGame, hUnit);
	}
}

int __fastcall MonsterModeUpdateDeath(GAME *ptGame, UNIT *hUnit)
{
#line 1579
	D2WARN(MonsterUtilTestModeMove (hUnit, MMODE_DEATH));
	SUnitStepAnim(ptGame, hUnit);
	UnitStepAnimState(hUnit);
	if (UnitTestAnimComplete(hUnit))
		SUnitSetMode(ptGame, hUnit, 12);
	return 1;
}

BOOL __fastcall MonsterModeStartDead(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	if (hUnit->dwMode)
		MonsterModeKill(ptGame, hUnit, ptReq->bDirection);
	SUnitSetMode(ptGame, hUnit, 12);
	return TRUE;
}

BOOL __fastcall MonsterModeStartNeutral(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 1);
	if (StatsGetState(hUnit, 21))
	{
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 45);
		return TRUE;
	}
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 15);
	return TRUE;
}

BOOL __fastcall MonsterModeStartSkillThree(GAME *ptGame, MONMODECHANGE *ptReq)
{
	SUnitSetMode(ptGame, ptReq->hUnit, 10);
	return TRUE;
}

int __fastcall MonsterModeUpdateSkillThree(GAME *ptGame, UNIT *hUnit)
{
	SUnitStepAnim(ptGame, hUnit);
	UnitStepAnimState(hUnit);
	if (UnitTestAnimComplete(hUnit))
		SUnitSetMode(ptGame, hUnit, 11);
	return 1;
}

BOOL __fastcall MonsterModeStartSkillFour(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 11);
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 15);
	return TRUE;
}

BOOL __fastcall MonsterModeStartWalk(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	BOOL bPath;

	hUnit = ptReq->hUnit;
	bPath = PathGetStepCount(hUnit->ptPath);
	if (!bPath)
		return bPath;
	SUnitSetMode(ptGame, hUnit, 2);
	return TRUE;
}

int __fastcall MonsterModeUpdateWalk(GAME *ptGame, UNIT *hUnit)
{
	if (StatsGetState(hUnit, 13))
		SkillsBlazeStep(ptGame, hUnit);
	if (StatsGetState(hUnit, 22))
		SkillsSpiderLayWalk(ptGame, hUnit);
	if (SUnitStepAnim(ptGame, hUnit) == 2)
	{
		MonsterModeEndAttack(ptGame, hUnit);
		return 2;
	}
	return 1;
}

BOOL __fastcall MonsterModeStartRun(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	BOOL bPath;

	hUnit = ptReq->hUnit;
	bPath = PathGetStepCount(hUnit->ptPath);
	if (!bPath)
		return bPath;
	SUnitSetMode(ptGame, hUnit, 15);
	return TRUE;
}

int __fastcall MonsterModeUpdateRun(GAME *ptGame, UNIT *hUnit)
{
	if (SUnitStepAnim(ptGame, hUnit) == 2)
	{
		MonsterModeEndAttack(ptGame, hUnit);
		return 2;
	}
	return 1;
}

BOOL __fastcall MonsterModeStartGetHit(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	if (!hUnit->dwMode || hUnit->dwMode == 12)
		return TRUE;
	if (!((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)))->bModeGH)
		return FALSE;
	SUnitSetMode(ptGame, hUnit, 3);
	return TRUE;
}

extern DWORD MonsterModeMoves(UNIT *hUnit, int eMode);
__inline DWORD MonsterModeMoves(UNIT *hUnit, int eMode)
{
	const MONMODECHART *ptChart;

	ptChart = &sgatMonModeChart[eMode];
	if (ptChart->bAlways)
		return 1;
	if (ptChart->bNever)
		return 0;
	BYTE *pbStats = (BYTE *)MonsterTblsGetStats(hUnit->dwClassId);
	return pbStats[ptChart->dwColumn];
}

BOOL __fastcall MonsterModeStartAttack(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	PATH *ptPath;

	hUnit = ptReq->hUnit;
	if (MonsterModeMoves(hUnit, ptReq->eMode))
	{
		ptPath = hUnit->ptPath;
		if (!PathGetStepCount(ptPath))
		{
			if (MonsterUnitGetTypeLocalIndex(hUnit) == 110)
			{
				PathCompute(ptPath, hUnit);
				SUnitSetMode(ptGame, hUnit, ptReq->eMode);
				return TRUE;
			}
			return FALSE;
		}
		PathCompute(ptPath, hUnit);
	}
	SUnitSetMode(ptGame, hUnit, ptReq->eMode);
	if (UnitGetSkillThirdCached(hUnit))
	{
		SkillsStart(ptGame, hUnit);
		return TRUE;
	}
	MonsterEvalAttack(hUnit, ptGame);
	return TRUE;
}

int __fastcall MonsterModeUpdateAttack(GAME *ptGame, UNIT *hUnit)
{
	SKILL *dwSkill;
	DWORD dwSkillFlags;
	DWORD dwMoves;
	UNIT *hTarget;
	BOOL fEvent;
	BOOL fUse;

	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (dwSkill)
	{
		dwSkillFlags = SkillsGetNodeFlags(dwSkill);
		fUse = TRUE;
		if (dwSkillFlags & 1)
		{
			SUnitUpdateTarget(ptGame, hUnit);
			if (SUnitStepAnim(ptGame, hUnit) == 2)
			{
				SkillsSetNodeFlags(dwSkill, dwSkillFlags | 2);
				SkillsUse(ptGame, hUnit);
				if (hUnit->dwMode == 14)
					fUse = (hUnit->dwFlags0 >> 6) & 1;
				else if (hUnit->bAnimEvent == 1)
					fUse = TRUE;
				else
					fUse = FALSE;
			}
		}
		if (fUse)
			SkillsUse(ptGame, hUnit);
		UnitStepAnimState(hUnit);
		return 1;
	}
	dwMoves = MonsterModeMoves(hUnit, hUnit->dwMode);
	if (dwMoves)
	{
		SUnitStepAnim(ptGame, hUnit);
		UnitStepAnimState(hUnit);
		if (UnitTestAnimComplete(hUnit))
			return 2;
		if (hUnit->dwMode == 14)
			fEvent = (hUnit->dwFlags0 >> 6) & 1;
		else if (hUnit->bAnimEvent == 1)
			fEvent = TRUE;
		else
			fEvent = FALSE;
		if (!fEvent)
			return 1;
	}
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
		SUnitDmgDeliver(ptGame, hUnit, hTarget);
	MonsterModeUseSkill(ptGame, hUnit, dwMoves);
	return 1;
}

BOOL __fastcall MonsterModeStartBlock(GAME *ptGame, MONMODECHANGE *ptReq)
{
	SUnitSetMode(ptGame, ptReq->hUnit, 6);
	return TRUE;
}

BOOL __fastcall MonsterModeStartKnockback(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;
	MONSTATSTXT *ptMonsterStats;
	PATH *ptPath;

	hUnit = ptReq->hUnit;
	ptMonsterStats = ((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)));
	if (!ptMonsterStats->bModeGH || !ptMonsterStats->bModeKB)
		return FALSE;
	if (!hUnit->dwMode)
		return TRUE;
	ptPath = hUnit->ptPath;
	PathSetType(ptPath, 8);
	if (MonsterUnitGetTypeLocalIndex(hUnit) != 78)
		PathSetSquareCountdown(ptPath, 5);
	else
		PathSetSquareCountdown(ptPath, 10);
	PathCompute(ptPath, hUnit);
	SUnitSetMode(ptGame, hUnit, 13);
	return TRUE;
}

void __fastcall MonsterModeEndKnockback(GAME *ptGame, UNIT *hUnit)
{
	MONMODECHANGE tReq;
	MONSTATSTXT *ptMonsterStats;
	DWORD nFrame;

	PathRestoreType(hUnit->ptPath);
	ptMonsterStats = ((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)));
	if (!ptMonsterStats->bModeGH)
	{
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 1);
		return;
	}
	if (MonsterUnitGetTypeLocalIndex(hUnit) != 78)
	{
		MonsterModeInit(hUnit, 3, &tReq);
		UNIT5(hUnit)->dwHitClass = 160;
		MonsterModeSet(ptGame, &tReq, TRUE);
		return;
	}
	if (StatsGetState(hUnit, 21))
		nFrame = ptGame->nFrame + 45;
	else
		nFrame = ptGame->nFrame + 15;
	EventAdd(ptGame, hUnit, EVENT_RUN_AI, nFrame);
}

int __fastcall MonsterModeUpdateKnockback(GAME *ptGame, UNIT *hUnit)
{
	SUnitStepAnim(ptGame, hUnit);
	UnitStepAnimState(hUnit);
	if (UnitTestAnimComplete(hUnit))
	{
		MonsterModeEndKnockback(ptGame, hUnit);
		return 2;
	}
	return 1;
}

BOOL __fastcall MonsterModeStartSequence(GAME *ptGame, MONMODECHANGE *ptReq)
{
	UNIT *hUnit;

	hUnit = ptReq->hUnit;
	SUnitSetMode(ptGame, hUnit, 14);
	hUnit->dwFlags0 &= ~64;
	return SkillsStart(ptGame, hUnit);
}

int __fastcall MonsterModeUpdateSequence(GAME *ptGame, UNIT *hUnit)
{
	SKILL *dwSkill;
	DWORD dwSkillFlags;
	BOOL bEnd;
	int nKind;

	if (UnitTestAnimComplete(hUnit))
	{
		MonsterModeEndAttack(ptGame, hUnit);
		return 2;
	}
	dwSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	dwSkillFlags = SkillsGetNodeFlags(dwSkill);
	bEnd = TRUE;
	if (dwSkillFlags & 1)
	{
		SUnitUpdateTarget(ptGame, hUnit);
		if (SUnitStepAnim(ptGame, hUnit) == 2)
		{
			SkillsSetNodeFlags(dwSkill, dwSkillFlags | 2);
			SkillsUse(ptGame, hUnit);
			bEnd = FALSE;
		}
	}
	nKind = hUnit->bAnimEvent;
	if (nKind == 4 || (bEnd && !(hUnit->dwFlags0 & 64) && (nKind == 1 || nKind == 2)))
		SkillsUse(ptGame, hUnit);
	UnitStepAnimState(hUnit);
	return 1;
}

static const MONMODEENTRY sgatMonModeTable[NUM_MONSTERMODES + 4] =
{
	{ MonsterModeStartDeath, MonsterModeUpdateDeath, MonsterModeEndDeath, TRUE },
	{ MonsterModeStartNeutral, MonsterModeUpdateWait, NULL, FALSE },
	{ MonsterModeStartWalk, MonsterModeUpdateWalk, NULL, TRUE },
	{ MonsterModeStartGetHit, MonsterModeUpdateWait, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartBlock, MonsterModeUpdateWait, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartSkillThree, MonsterModeUpdateSkillThree, (PFNGAMEUNIT)A2Q2UnitKilled, FALSE },
	{ MonsterModeStartSkillFour, MonsterModeUpdateWait, NULL, FALSE },
	{ MonsterModeStartDead, MonsterModeUpdateWait, NULL, FALSE },
	{ MonsterModeStartKnockback, MonsterModeUpdateKnockback, MonsterModeEndKnockback, TRUE },
	{ MonsterModeStartSequence, MonsterModeUpdateSequence, NULL, TRUE },
	{ MonsterModeStartRun, MonsterModeUpdateRun, NULL, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndAttack, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndSpecialA, TRUE },
	{ MonsterModeStartAttack, MonsterModeUpdateAttack, MonsterModeEndSpecialB, TRUE },
};

const MONMODEENTRY * __fastcall MonsterModeGetEntry(UNIT *hUnit, int eMode)
{
	int nClass;
	MONSTATSTXT *ptMonsterStats;

	nClass = hUnit->dwClassId;
	ptMonsterStats = (MONSTATSTXT *)MonsterTblsGetStats(nClass);
	if (!ptMonsterStats->SplGetModeChart)
		return &sgatMonModeTable[eMode];
	if (nClass == 243)
	{
		if (eMode == 11)
			return &sgatMonModeTable[16];
		if (eMode == 10)
			return &sgatMonModeTable[17];
	}
	else if (nClass == 403)
	{
		if (eMode == 4)
			return &sgatMonModeTable[18];
		if (eMode == 5)
			return &sgatMonModeTable[18];
		if (eMode == 9)
			return &sgatMonModeTable[19];
		if (eMode == 8)
			return &sgatMonModeTable[19];
	}
	return &sgatMonModeTable[eMode];
}

void __fastcall MonsterModeUpdate(GAME *ptGame, UNIT *hUnit)
{
	const MONMODEENTRY *cptModeEntry;

	if (sgbMonModesOff)
		return;
	cptModeEntry = MonsterModeGetEntry(hUnit, hUnit->dwMode);
#line 2106
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptModeEntry->pfnDo), "cptModeEntry->pfnDo");
	cptModeEntry->pfnDo(ptGame, hUnit);
}

void __fastcall MonsterModeEnd(GAME *ptGame, UNIT *hUnit)
{
	const MONMODEENTRY *cptModeEntry;

	if (sgbMonModesOff)
		return;
	cptModeEntry = MonsterModeGetEntry(hUnit, hUnit->dwMode);
#line 2122
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptModeEntry->pfnEnd), "cptModeEntry->pfnEnd");
	cptModeEntry->pfnEnd(ptGame, hUnit);
}

static __inline void MonsterModeCountPath(DWORD dwPathType, DWORD dwVelocity, BYTE bDistMax, GAME *ptGame, UNIT *hMonster, MONMODEDATA *ptModeData)
{
	PATH *ptPathNow;
	int nIndex;
	int nStat;

	if (ptModeData->dwPathTypeNext)
		dwPathType = ptModeData->dwPathTypeNext;
	if (ptModeData->nVelocityNext)
		dwVelocity = ptModeData->nVelocityNext;
	if (ptModeData->bDistMaxNext)
		bDistMax = ptModeData->bDistMaxNext;
	ptModeData->dwPathTypeNext = 0;
	ptModeData->nVelocityNext = 0;
	ptModeData->bDistMaxNext = 0;
	ptPathNow = hMonster->ptPath;
	nStat = -1;
	if (dwPathType == 100)
	{
		dwVelocity = 0;
		nIndex = 0;
	}
	else
	{
		if (!bDistMax)
			bDistMax = 5;
		if (dwPathType == 101)
			dwPathType = 13;
		nIndex = MonsterModeSetPath(hMonster, dwPathType, ptModeData, bDistMax);
		if (nIndex != 1 && PathGetTarget(ptPathNow))
			nStat = 10;
	}
	ptModeData->field_14 = nStat;
	ptModeData->nVelocity = dwVelocity;
	ptGame->adwStats[nIndex]++;
	if (nIndex)
		ptGame->adwStats[16]++;
}

static __inline void MonsterModeApplyVelocity(MONMODEDATA *ptModeData, UNIT *hMonster)
{
	DWORD dwVelocity;
	DWORD dwStatList;

	dwVelocity = ptModeData->nVelocity;
	if (!dwVelocity)
		return;
	dwStatList = (DWORD)StatsAllocList(hMonster->pMemPool, 4, 0, 1, hMonster->dwId);
	StatsListSetValueA((void *)dwStatList, 67, dwVelocity);
	StatsUnitLinkList(hMonster, (void *)dwStatList);
	UnitUpdateAnimRate(hMonster);
}

static __inline void MonsterModeNotePrev(int nAnimMode, UNIT *hMonster)
{
	void *ptRecord;
	int nRecordMode;

	ptRecord = ((MONSTERDATA *)(hMonster->uTypeData))->pRegionRef;
	nRecordMode = AiGetKind((AIRECORDHEAD *)ptRecord);
	if (nRecordMode >= 16)
		nAnimMode = nRecordMode - 16;
	else if (nRecordMode == 13 && nAnimMode == 3)
		nAnimMode = nRecordMode;
	MonsterRegionRefSetPrevMode((MONSTERREGIONREF *)ptRecord, nAnimMode);
}

BOOL __stdcall MonsterModeSet(GAME *ptGame, MONMODECHANGE *ptReq, BOOL bArg)
{
	UNIT *hMonster;
	int eMode;
	PATH *ptPath;
	MONMODEDATA *ptModeData;
	int nAnimMode;
	const MONMODEENTRY *cptModeEntry;
	BOOL bStarted;
	UNIT *hUnit;
	int nNewMode;
	DWORD dwStatList;

	hMonster = ptReq->hUnit;
	ptPath = hMonster->ptPath;
	eMode = ptReq->eMode;
	if (StatsGetState(hMonster, UNIT_STATE_UNINTERRUPTABLE))
	{
		SUnitSetStateEndLinked(hMonster, 0);
		if (SUnitIsDead(hMonster))
			return TRUE;
	}
#line 2147
	D2ASSERT(! ((UnitGetClass (hMonster) == MONSTERCLASS_UNDEADHORROR3) && (eMode == MMODE_ATTACK2)));
#line 2148
	D2ASSERT(! ((UnitGetClass (hMonster) == MONSTERCLASS_IRONGOLEM) && (eMode == MMODE_ATTACK2)));
	if (!SUnitIsDead(hMonster))
		PathSetCollisionByType(hMonster);
	nAnimMode = hMonster->dwMode;
	if (nAnimMode != 1)
		MonsterModeNotePrev(nAnimMode, hMonster);
	ptModeData = NULL;
	if (eMode != 3)
	{
		if (ptReq->hTarget)
			PathSetTarget(ptPath, ptReq->hTarget);
		else
			PathSetTargetCoord(ptPath, ptReq->nX, ptReq->nY);
		PathSetRecalcBudget(ptPath, 20);
		ptModeData = ((MONSTERDATA *)(hMonster->uTypeData))->ptModeData;
		MonsterModeCountPath(ptReq->bPathType, ptReq->nVelocity, ptReq->bDistMax, ptGame, hMonster, ptModeData);
		MonsterEvalSetDamage(hMonster, eMode);
		MonsterUniqueOnMode(ptGame, hMonster);
	}
	cptModeEntry = MonsterModeGetEntry(hMonster, eMode);
#line 2178
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)cptModeEntry->pfnStart), "cptModeEntry->pfnStart");
	bStarted = cptModeEntry->pfnStart(ptGame, ptReq);
	if (!bStarted)
	{
		UnitSetSkillThirdCached(hMonster, 0);
		if (eMode && eMode != 12 && SUnitIsDead(hMonster))
			return TRUE;
		hUnit = ptReq->hUnit;
		SUnitSetMode(ptGame, hUnit, 1);
		if (StatsGetState(hUnit, 21))
			EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 45);
		else
			EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 15);
	}
	hMonster->dwFlags0 |= 524288;
	SUnitResetAnim(hMonster);
	if (ptModeData)
		MonsterModeApplyVelocity(ptModeData, hMonster);
	MonsterUniqueOnStart(ptGame, hMonster);
	nNewMode = hMonster->dwMode;
	if (bArg && eMode == nNewMode)
		UnitSetSkillThirdCached(hMonster, 0);
	SUnitClearModeEvents(ptGame, hMonster);
	if (MonsterModeGetEntry(hMonster, nNewMode)->fFrameEvents)
	{
		if (MonsterModeMoves(hMonster, nNewMode))
			SUnitSetStandingEvent(ptGame, hMonster);
		else
			SUnitScheduleModeEvents(ptGame, hMonster);
	}
	if (!(nNewMode == 3))
		return bStarted;
	PathSetType(ptPath, 0);
	PathSetDistMax(ptPath, 0);

	return bStarted;
}

int __fastcall MonsterModeSetPath(UNIT *hUnit, int nPathType, MONMODEDATA *ptModeData, BYTE bDistMax)
{
	PATH *ptPath;
	DWORD dwPath;
	DWORD dwTargetX;
	DWORD dwTargetY;

	ptPath = hUnit->ptPath;
	PathSetDistMax(ptPath, bDistMax);
	dwPath = (DWORD)PathGetTarget(ptPath);
	dwTargetX = PathGetTargetX(ptPath);
	dwTargetY = PathGetTargetY(ptPath);
	if (dwPath != ptModeData->dwTargetUnit || dwTargetX != ptModeData->dwTargetX || dwTargetY != ptModeData->dwTargetY)
	{
		ptModeData->dwTargetUnit = dwPath;
		ptModeData->dwTargetX = dwTargetX;
		ptModeData->dwTargetY = dwTargetY;
		ptModeData->field_00 = 0;
		ptModeData->field_01 = 0;
	}
	PathSetType(ptPath, nPathType);
	PathCompute(ptPath, hUnit);
	if (PathGetStepCount(ptPath))
	{
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 1;
		ptModeData->field_00 = 0;
		ptModeData->field_01 = 0;
		return nPathType;
	}
	switch (nPathType)
	{
	case 2:
	case 7:
	case 9:
	case 13:
		UnitRoomAddToChangedList(hUnit);
		hUnit->dwFlags0 |= 1;
		PathSetType(ptPath, 15);
		PathCompute(ptPath, hUnit);
		return 15;
	}
	return nPathType;
}

void __stdcall MonsterModeInit(UNIT *hUnit, int eMode  , MONMODECHANGE *ptReq)
{
	DWORD bPathType;
	int i;

#line 2228
	D2ASSERT(eMode < NUM_MONSTERMODES);
	UnitSetSkillThirdCached(hUnit, 0);
	for (i = 0; i < (int)(sizeof(MONMODECHANGE) / sizeof(DWORD)); i++)
		((DWORD *)ptReq)[i] = 0;
	ptReq->eMode = eMode;
	ptReq->hUnit = hUnit;
	MonsterTblsGetStats(hUnit->dwClassId);
	bPathType = 100;
	if (MonsterModeMoves(hUnit, eMode))
		bPathType = 101;
	ptReq->bPathType = bPathType;
}

void __fastcall ITEMSModeEventExpire(GAME *ptGame, UNIT *hUnit)
{
	StatsUnitExpireLists(hUnit, ptGame->nFrame);
}

void __fastcall PlrModeEventChat(GAME *ptGame, UNIT *hPlayer)
{
	CHATNODE *ptChatNode;
	DWORD dwFrame;

	ptChatNode = hPlayer->ptChatNode;
	if (!ptChatNode)
		return;
	dwFrame = ChatNodeGetEndFrame(ptChatNode);
	if (dwFrame <= (DWORD)ptGame->nFrame)
	{
		ChatNodeFree(ptGame->pMemPool, ptChatNode);
		hPlayer->ptChatNode = NULL;
		UnitRoomAddToChangedList(hPlayer);
		hPlayer->dwFlags0 |= 256;
		return;
	}
	EventAdd(ptGame, hPlayer, 6, (int)dwFrame);
}

void __fastcall MonsterModeEventClearTarget(GAME *ptGame, UNIT *hUnit)
{
	MonsterAIClearTargetCmd(hUnit);
}

static const PFNMONMODEEND scpfnProcessFunctions[13] =
{
	MonsterModeUpdate, MonsterModeEnd, AiThinkProcess, MonsterModeRegen, (PFNGAMEUNIT)A2Q2UnitKilled,
	SkillsActiveStates, PlrModeEventChat, MonsterUniqueOnEvent, SkillsEventPeriodic, NULL,
	MonsterModeEventClearTarget, NULL, ITEMSModeEventExpire,
};

void __fastcall MonsterModeProcessEvent(GAME *ptGame, UNIT *hUnit, int eEvent  )
{
	if (eEvent < 3 || (eEvent > 5 && eEvent != 12))
	{
		if (StatsGetState(hUnit, 1) && !SUnitIsDead(hUnit))
			return;
	}
#line 2343
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)scpfnProcessFunctions[eEvent]), "scpfnProcessFunctions[eEvent]");
	scpfnProcessFunctions[eEvent](ptGame, hUnit);
}

UNIT * __fastcall MonsterModeDropTreasureItem(GAME *ptGame, UNIT *hUnit, int nQuality)
{
	MONSTATSTXT *ptMonsterStats;
	int nDifficulty;
	int nCount;
	int i;
	int nIdx;
	void *ptTreasureClass;
	DWORD dwCode;

	ptMonsterStats = ((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hUnit->dwClassId)));
	nDifficulty = ptGame->bDifficultyLevel;
#line 2359
	D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	nCount = 0;
	for (i = 0; i < 4; i++)
	{
		if (ptMonsterStats->TreasureClass[nDifficulty][i])
			nCount++;
	}
	if (!nCount)
		goto lbNull;
	nIdx = (int)SeedRand(&hUnit->tSeed, nCount);
	nCount = ptMonsterStats->TreasureClass[nDifficulty][nIdx];
	ptTreasureClass = (void *)MonsterTblsGetTreasureClass(nCount);
	if (!ptTreasureClass)
	{
	lbNull:
		return NULL;
	}
	dwCode = MonsterModeChooseItem(hUnit, ITEMSModeDrawCode(ptGame, (struct ITEMCODELIST *)ptTreasureClass, hUnit, FALSE));
	if (!dwCode)
	{
		ptTreasureClass = (void *)MonsterTblsGetTreasureClass(1);
		dwCode = ITEMSModeDrawCode(ptGame, (struct ITEMCODELIST *)ptTreasureClass, hUnit, FALSE);
		if (!dwCode)
			return NULL;
	}
	return MonsterModeCreateItem(ptGame, hUnit, dwCode, nQuality);
}

extern DWORD __fastcall MonsterModeGetChatEndFrame(CHATNODE *hNode);
__inline DWORD __fastcall MonsterModeGetChatEndFrame(CHATNODE *hNode)
{
	return ChatNodeGetEndFrame(hNode);
}

void __fastcall MonsterModeUpdateClient(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	UNIT *hPlayer;
	BYTE bField;
	int nLife;
	int nMaxLife;
	BYTE bLife;
	void *ptRecord;
	struct MONSTERUNIQUE *ptUnique;
	int *pnRecord;
	WORD wRecord;
	DWORD dwPacked;
	WORD wField;
	DWORD dwFlag;
	MONSTERDATA *ptData;

	if (hUnit->dwFlags & 65536)
	{
		SCmdSendUnit(ptClient, S2C_UNIT_WARP, (BYTE)hUnit->eType, hUnit->dwId, (WORD)UnitGetX(hUnit), (WORD)UnitGetY(hUnit), 1);
		SUnitUpdateClients(ptGame, hUnit, NULL);
	}
	if (hUnit->dwFlags0 & 1)
		MonsterSendMode(ptGame, hUnit, ptClient);
	hUnit->dwFlags0 &= ~524288;
	if (hUnit->dwFlags0 & 256)
		SUnitMsgSendChat(hUnit, ptClient);
	if (hUnit->dwFlags & 1)
	{
		hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		if (hPlayer && MonsterAIThreatAcked(hUnit, hPlayer))
			SUnitProxySendItems(ptGame, hUnit, hPlayer, ptClient);
	}
	if (hUnit->dwFlags0 & 1024)
		SUnitNpcSendUnitEvent(hUnit, ptClient);
	if (hUnit->dwFlags0 & 32768)
	{
		bField = (BYTE)UNIT5(hUnit)->dwHitClass;
		nLife = StatsUnitGetValue(hUnit, 6);
		nMaxLife = StatsUnitCalcMaxHp(hUnit);
		if (nMaxLife)
		{
			bLife = (BYTE)((nLife << 7) / nMaxLife);
			if (bLife > 1)
				bLife--;
		}
		else
			bLife = 0;
		if (MonsterUniqueGetBurstFlag(((MONSTERDATA *)(hUnit->uTypeData))->ptUnique))
			bLife |= 128;
		SCmdSendUnitMode(ptClient, 12, 1, hUnit->dwId, 19, bField, bLife);
	}
	if (StatsUnitTestAnyActiveState(hUnit))
		SUnitMsgSendStates(hUnit, ptClient, 0);
	if (StatsTestHasOverlay(hUnit))
		SUnitMsgSendOverlay(hUnit, ptClient);
	if (hUnit->dwFlags0 & 2048)
	{
		ptData = (MONSTERDATA *)hUnit->uTypeData;
		ptRecord = ptData->pRegionRef;
		if (AiRecordTestFlags((AIRECORDHEAD *)ptRecord, AIFLAG_01))
		{
			ptUnique = ptData->ptUnique;
			pnRecord = MonsterUniqueGetMods(ptUnique);
			wRecord = MonsterUniqueGetId(ptUnique);
			dwPacked = (BYTE)pnRecord[0] | ((BYTE)pnRecord[1] << 8);
			wField = (BYTE)pnRecord[2];
			dwFlag = MonsterUniqueIsChampion(ptUnique);
			AiRecordSetFlags((AIRECORDHEAD *)ptRecord, AIFLAG_01, FALSE);
			SCmdSendMonsterMods(ptClient, hUnit->dwId, 1, wRecord, (WORD)dwPacked, wField, (WORD)dwFlag);
		}
	}
}
