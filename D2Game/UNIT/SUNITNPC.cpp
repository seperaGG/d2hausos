#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\UNIT\\SUNITNPC.CPP"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlayerPets.h"
#include "../PLAYER/PlrMsg.h"
#include "../PLAYER/Player.h"
#include "../UNIT/Party.h"
#include "../GAME/Targets.h"
#include "../AI/AiGeneral.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q3.h"
#include "SUnit.h"
#include "sunitproxy.h"
#include "SUNITNPC.h"
#include "../SKILLS/Skills.h"
#include "Fog.imports.h"
#include "UnitStat.h"

#define UNIT_MONSTER			1
#define UNIT_ITEM				4

#define STAT_LIFE				6
#define STAT_MANA				8
#define STAT_STAMINA			10
#define STAT_LEVEL				12
#define STAT_GOLD				14
#define STAT_GOLDBANK			15
#define STAT_QUANTITY			70
#define STAT_DURABILITY			72

#define NPC_STATES				160
#define NPC_MAXFAILED			32
#define NPC_GAMBLEITEMS			14
#define NPC_GAMBLETRIES			100

#define SCMD_NPCRESULT			42
#define SCMD_HIRE				78
#define SCMD_HIRELIST			79
#define SCMD_HIREGIVEN			80
#define SCMD_NPCREWARD			88

#define NPCRESULT_BOUGHT		0
#define NPCRESULT_SOLD			1
#define NPCRESULT_REPAIRED		2
#define NPCRESULT_REPAIREDALL	3
#define NPCRESULT_HIRED			5
#define NPCRESULT_HEALED		6
#define NPCRESULT_NOITEM		7
#define NPCRESULT_REFUSED		9
#define NPCRESULT_NOROOM		10
#define NPCRESULT_NOSALE		11
#define NPCRESULT_NOGOLD		12
#define NPCRESULT_NOHEAL		14
#define NPCRESULT_NOHIRE		15

#define NPCCLASS_HIRE1			150
#define NPCCLASS_HIRE2			198
#define NPCCLASS_HIRE3			252
#define NPCCLASS_HIRE4			367
#define NPCCLASS_HIRE5			515
#define NPCHIRE_MAX				69
#define PETTYPE_HIRELING		7
#define NUM_ITEM_TYPES			91
#define ITEMCODE_NONE			538976304
#define HIRE_OFFERS				10

#define ITEMTYPE_7				7
#define ITEMTYPE_12				18
#define ITEMTYPE_16				22

#pragma pack(push, 1)
struct NPCEVENTPACKET
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwUnitId;
 	WORD		wEvent;
};
struct NPCHIREPACKET
{
 	BYTE		bCmd;
 	WORD		wId;
 	DWORD		dwSeed;
};
struct NPCHIREGIVENPACKET
{
 	BYTE		bCmd;
 	WORD		wKind;
 	WORD		wId;
 	BYTE		unobserved_05[10];
};
struct NPCREWARDPACKET
{
 	BYTE		bCmd;
 	DWORD		dwNpcId;
 	BYTE		bResult;
 	BYTE		unobserved_06;
};
#pragma pack(pop)
typedef struct NPCHIREPACKET NPCHIREPACKET;
typedef struct NPCHIREGIVENPACKET NPCHIREGIVENPACKET;
typedef struct NPCREWARDPACKET NPCREWARDPACKET;

struct NPCGAMBLELIST
{
 	int			nCount;
 	DWORD		*pdwRows;
 	int			anLevelCount[100];
};
typedef struct NPCGAMBLELIST NPCGAMBLELIST;

static DWORD sgdwItemRin = 0;
static DWORD sgdwItemAmu = 0;
DWORD gdwNpcHealerId;

#define NPCSENDRESULT(hPlayer, bResult, dwId, bField01) \
	SCmdSendNpcResult(SUnitGetClient(hPlayer), SCMD_NPCRESULT, (bResult), \
		(DWORD)StatsUnitGetValue(hPlayer, STAT_GOLD), (dwId), (bField01)); \

#define NPC_ACTS				5

struct HIREOFFER
{
	int nId;
	int nLevel;
	int nLife;
	int nStrength;
	int nDexterity;
	int nCost;
	int nExperience;
	int nDefense;
	int nDamageMin;
	int nDamageMax;
	int nShare;
	int nResist;
	int nDescription;
	BOOL fValid;
	WORD wFlags;
};
typedef struct HIREOFFER HIREOFFER;

struct HIRELINGTXT
{
	int id;
	int Class;
	int act;
	int difficulty;
	int seller;
	int gold;
	int level;
	int exp_lvl;
	int hp;
	int hp_lvl;
	int defense;
	int def_lvl;
	int str;
	int str_lvl;
	int dex;
	int dex_lvl;
	int ar;
	int ar_lvl;
	int share;
	int dmg_min;
	int dmg_max;
	int dmg_lvl;
	int resist;
	int resist_lvl;
	int defaultchance;
	int head;
	int torso;
	int weapon;
	int shield;
	int nSkill[6];
	int chance[6];
	int chanceperlvl[6];
	BYTE bSkillMode[6];
	BYTE skilllevel[6];
	BYTE lvlperlvl[6];
	BYTE hiredesc;
	BYTE unobserved_cf[328 - 207];
	WORD wNameFirst;
	WORD wNameLast;
};
typedef struct HIRELINGTXT HIRELINGTXT;

struct NPCGOLDSHARE
{
	int nPlayers;
	int nLevels;
	int nGold;
	int nGiven;
};
typedef struct NPCGOLDSHARE NPCGOLDSHARE;

struct ITEMSTXTUPGRADE
{
	BYTE unobserved_000[72];
	DWORD ultracode;
	BYTE unobserved_04c[136 - 76];
	DWORD ubercode;
};
#define ITEMSTXTUP(ptItemsTxt)	((struct ITEMSTXTUPGRADE *)(ptItemsTxt))

static BYTE sgabStorePages[NUM_ITEM_TYPES] =
{
	255, 255, 0, 0, 255, 3, 3, 3, 3, 3, 3, 3, 3, 3, 255, 0,
	0, 255, 3, 0, 3, 3, 3, 255, 1, 1, 1, 1, 1, 1, 1, 1,
	1, 1, 1, 1, 1, 0, 3, 255, 3, 3, 1, 1, 1, 1, 1, 1,
	1, 1, 0, 0, 3, 3, 3, 1, 1, 1, 3, 3, 3, 3, 3, 3,
	3, 3, 3, 1, 1, 0, 0, 0, 0, 0, 3, 0, 3, 3, 3, 3,
	3, 3, 3, 3, 3, 1, 1, 1, 1, 0, 0
};

void __fastcall SUnitNpcRestoreItem(GAME *ptGame, UNIT *hItem, UNIT *hOwner);
void __fastcall SUnitNpcCountShare(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall SUnitNpcGiveShare(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall SUnitNpcReviveHireling(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId);
BOOL __fastcall SUnitNpcCureStates(UNIT *hUnit);
void __fastcall SUnitNpcRepairEach(GAME *ptGame, UNIT *hItem, UNIT *hOwner);

static __inline int __fastcall SUnitNpcGetHireRange(int nNpcClass, int *pnFirst, int *pnLast, int *pnHireClass)
{
	HIRELINGTXT *ptHireStats;

	ptHireStats = (HIRELINGTXT *)MonsterTblsFindHirelingBySeller(nNpcClass, 0, NULL);
#line 56
	D2ASSERT(ptHireStats);
	*pnFirst = ptHireStats->wNameFirst;
	*pnLast = ptHireStats->wNameLast;
	if (pnHireClass)
		*pnHireClass = ptHireStats->Class;
	return *pnLast - *pnFirst + 1;
}

void __fastcall SCmdSendHirelingHeld(CLIENT *ptClient, WORD wHireId, DWORD dwCost);
void __fastcall ITEMSModeFillTome(GAME *ptGame, UNIT *hUnit, UNIT *hTome, int nCount);
void __fastcall ITEMSModeIdentifyItem(GAME *ptGame, UNIT *hItem, UNIT *hUnit);
void __fastcall A5Q1SetDone(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q4RewardTaken(GAME *ptGame, UNIT *hPlayer);
BOOL __fastcall PlayerPetsReleaseHeld(GAME *ptGame, UNIT *hPlayer, UNIT *hPet);
void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused);

static __inline BYTE SUnitNpcGetStorePage(UNIT *hItem)
{
	DWORD dwType;

	dwType = ITEMSGetType(hItem);
	if (dwType < NUM_ITEM_TYPES)
		return sgabStorePages[dwType];
	return 3;
}

static __inline void SUnitNpcShowItem(UNIT *hNpc, UNIT *hItem)
{
	hItem->dwFlags |= 4;
	if (ITEMSModeHasContents(hItem))
		ITEMSDataSetFlags(hItem, 1, 1);
	UnitSetChanged(hNpc, 1);
	INVENTORYAddDeltaNode(hNpc->ptInventory, hItem);
}

void __fastcall SUnitNpcTakeGamble(UNIT *hPlayer, UNIT *hNpc, UNIT *hItem, GAME *ptGame, BOOL fToNpc)
{
	INVENTORY *hInventory;
	int nResult;

	if (hItem == NULL || hNpc == NULL)
	{
		return;
	}
	hInventory = (INVENTORY *)SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNpc);
	if (hInventory != NULL)
	{
		ITEMSModeTakeToCursor(ptGame, hNpc, hItem->dwId, &nResult, 0, FALSE, hInventory, FALSE);
		if (fToNpc != FALSE)
		{
			hItem->dwFlags |= 16;
			UnitSetChanged(hNpc, 1);
			INVENTORYAddDeltaNode(hInventory, hItem);
			ITEMSDataSetCmdFlags(hItem, 1, 1);
		}
		else
		{
			ITEMSFree(ptGame, hItem);
		}
	}
	else
	{
#line 514
		ErrorManagerLog("Error at line %d of file %s", __LINE__, D2_THIS_FILE);
	}
}

void __fastcall SUnitNpcReleaseItem(UNIT *hNPC  , UNIT *hItem , GAME *ptGame  , BOOL fToNpc)
{
	int nResult;

#line 523
	D2ASSERT(ptGame);
#line 524
	D2ASSERT(hNPC);
#line 525
	D2ASSERT(hItem);
	ITEMSModeTakeToCursor(ptGame, hNPC, hItem->dwId, &nResult, 0, FALSE, NULL, FALSE);
	if (fToNpc)
	{
		hItem->dwFlags |= 16;
		UnitSetChanged(hNPC, 1);
		INVENTORYAddDeltaNode(hNPC->ptInventory, hItem);
		ITEMSDataSetCmdFlags(hItem, 1, 1);
		return;
	}
	ITEMSFree(ptGame, hItem);
}

static __inline void SUnitNpcSendHireI(CLIENT *ptClient, WORD wId, DWORD dwSeed)
{
	NPCHIREPACKET tPacket;

	tPacket.wId = wId;
	tPacket.dwSeed = dwSeed;
	tPacket.bCmd = SCMD_HIRE;
	SCmdSendHire(ptClient, (const struct SCMDCOPY7 *)&tPacket);
}

void __fastcall SUnitNpcSendHires(GAME *ptGame, CLIENT *ptClient, UNIT *hNpc, BOOL bFirst)
{
	NPCPROXY *pInv;
	MONPETDESC *ptHires;
	DWORD dwClassId;
	int nIndex;
	int nFirst;
	int nLast;
	int nCount;
	int i;

	(void)ptGame;
	(void)bFirst;
	if (hNpc->dwClassId != NPCCLASS_HIRE1 && hNpc->dwClassId != NPCCLASS_HIRE2 && hNpc->dwClassId != NPCCLASS_HIRE5 && hNpc->dwClassId != NPCCLASS_HIRE3)
		return;
	SCmdSendCmd(ptClient, SCMD_HIRELIST);
	pInv = SUnitProxyFindNpcOf(ClientGetGame(ptClient), hNpc, &nIndex);
	if (!pInv)
		return;
	dwClassId = hNpc->dwClassId;
	if (!pInv->ItemList.bHiresDrawn)
		SUnitNpcInitHires(ClientGetGame(ptClient), dwClassId, pInv);
	ptHires = pInv->ptHires;
	nCount = SUnitNpcGetHireRange(dwClassId, &nFirst, &nLast, NULL);
	for (i = 0; i < nCount; i++)
	{
		if (ptHires[i].dwOffered && !ptHires[i].dwHired)
			SUnitNpcSendHireI(ptClient, ptHires[i].wHireId, ptHires[i].dwSeed);
	}
}

void __fastcall SUnitNpcInitHires(GAME *ptGame, DWORD dwClassId, NPCPROXY *pInv )
{
	MONPETDESC *ptHires;
	D2SEED *ptSeed;
	int nFirst;
	int nLast;
	int nCount;
	int nId;
	int nOffer;
	int nStart;
	int i;

	if (pInv->ItemList.bHiresDrawn)
		return;
	pInv->ItemList.bHiresDrawn = 1;
	ptSeed;
	if (pInv->ptHires)
		return;
#line 76
	ptHires = (MONPETDESC *)D2ALLOCPOOL(ptGame->pMemPool, NPCHIRE_MAX * sizeof(MONPETDESC));
	pInv->ptHires = ptHires;
	for (nCount = 0; nCount < (int)(NPCHIRE_MAX * sizeof(MONPETDESC) / sizeof(DWORD)); nCount++)
		((DWORD *)ptHires)[nCount] = 0;
	ptSeed = SUnitProxyGetSeed(ptGame);
	ptHires = pInv->ptHires;
	nCount = SUnitNpcGetHireRange(dwClassId, &nFirst, &nLast, NULL);
	for (nId = nFirst; nId <= nLast; nId++)
	{
		i = nId - nFirst;
		if (i >= nCount)
			break;
		ptHires[i].wHireId = (WORD)(i + nFirst);
		ptHires[i].dwSeed = SeedNext(ptSeed);
		ptHires[i].dwHired = 0;
		ptHires[i].dwOffered = 0;
	}
	for (nOffer = 0; nOffer < HIRE_OFFERS; nOffer++)
	{
		i = (int)SeedRand(ptSeed, nCount);
		nStart = i;
		for (;;)
		{
			if (!ptHires[i].dwOffered && !ptHires[i].dwHired)
			{
				ptHires[i].dwOffered = 1;
				break;
			}
			i++;
			if (i >= nCount)
				i = 0;
			if (i == nStart)
				return;
		}
	}
}

static __inline int SUnitNpcStockLevelI(GAME *ptGame, int nPlrLevel, UNIT *hNpc)
{
	NPCPROXY *pInv;
	int nLevel;
	int nIndex;

	if (!ptGame->bDifficultyLevel)
	{
		pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
		if (pInv)
		{
			int anLevelCap[NPC_ACTS] = { 12, 20, 28, 36, 45 };

			if (pInv->ItemList.bAct < NPC_ACTS)
			{
				if (anLevelCap[pInv->ItemList.bAct] < nPlrLevel)
					nLevel = anLevelCap[pInv->ItemList.bAct];
				else
					nLevel = nPlrLevel;
			}
			else
				nLevel = nPlrLevel;
		}
		else
			nLevel = nPlrLevel;
	}
	else
		nLevel = nPlrLevel;
	return nLevel;
}

void __fastcall SUnitNpcFillStock(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, NPCSTATE *pList)
{
	NPCPROXY *pNPCNode;
	D2SEED *ptSeed;
	int nLevel;
	int nFailed;
	int nIndex;
	int nBonus;
	int i;
	DWORD dwCount;
	DWORD j;
	DWORD dwRoll;
	int nQuality;
	UNIT *hItem;
	ITEMSTXT *ptItemsTxt;

	ptSeed = SUnitProxyGetSeed(ptGame);
	pList->dwTick = GetTickCount();
	nFailed = 0;
	pNPCNode = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pNPCNode)
	{
		nLevel = SUnitNpcStockLevelI(ptGame, StatsUnitGetValue(hPlayer, STAT_LEVEL) + 5, hNpc);
		for (i = 0; i < pNPCNode->ItemList.nItemStats; i++)
		{
			int nRow;
			int nMagicRow;

			ptItemsTxt = (ITEMSTXT *)ItemTblsFindItemByCode(pList->pItemStats[i].dwClassId, &nRow);
			if (ptItemsTxt->level > nLevel)
				continue;
			if (nLevel >= 25)
				dwCount = 0;
			else
				dwCount = SeedBetween(ptSeed, pNPCNode->ItemList.pItemStats[i].Min, pNPCNode->ItemList.pItemStats[i].Max + 1);
			if (ptItemsTxt->wVersion > ptGame->wField50New)
				continue;
			for (j = 0; j < dwCount; j++)
			{
				nQuality = 2;
				dwRoll = SeedRand(ptSeed, 100);
				if (nLevel < 5)
				{
					if (dwRoll > 90)
						nQuality = 1;
				}
				else if (nLevel < 10)
				{
					if (dwRoll > 85)
						nQuality = 3;
				}
				else if (dwRoll >= 75)
					nQuality = 3;
				if (!SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.pItemStats[i].dwClassId, ptGame, TRUE, nQuality, nLevel))
					nFailed++;
				if (nFailed > NPC_MAXFAILED)
					return;
			}
			ItemTblsFindItemByCode(pList->pItemStats[i].dwClassId, &nMagicRow);
			if (ITEMSTestTypeBitfieldFirstBit(nMagicRow) == 1 && pList->pItemStats[i].MagicLvl <= nLevel)
			{
				nBonus = 1;
				if (nLevel >= 25)
					nBonus = SeedBetween(ptSeed, 1, 3) + 1;
				dwCount = SeedBetween(ptSeed, pNPCNode->ItemList.pItemStats[i].MagicMin, pNPCNode->ItemList.pItemStats[i].MagicMax + nBonus);
				for (; dwCount > 0; dwCount--)
				{
					if (!SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.pItemStats[i].dwClassId, ptGame, TRUE, 4, nLevel))
						nFailed++;
				}
			}
		}
		for (i = 0; i < pNPCNode->ItemList.nPermItems; i++)
		{
			int nRow;

			hItem = SUnitNpcCreateStockItem(hNpc, pNPCNode->ItemList.pnPermItems[i], ptGame, TRUE, 2, nLevel);
			if (hItem)
			{
				ptItemsTxt = (ITEMSTXT *)ItemTblsFindItemByCode(pList->pnPermItems[i], &nRow);
				if (ptItemsTxt->code == ' vqc' || ptItemsTxt->code == ' vqa')
					StatsUnitSetValue(hItem, 70, ITEMSGetTypeMaxStack(hItem));
			}
			else
				nFailed++;
			if (nFailed > NPC_MAXFAILED)
				return;
		}
		return;
	}
#line 809
	D2ASSERT(pNPCNode != NULL);
}

UNIT *__fastcall SUnitNpcCreateStockItem(UNIT *hNPC, DWORD dwCode, GAME *ptGame, BOOL fAdd, int nQuality, int nLevel)
{
	ITEMSTXT *ptItemsTxt;
	UNIT *hItem;
	BOOL fOk;
	BYTE bPage;
	DWORD dwRow;
	DWORD dwRoll;
	DWORD dwNewCode;
	D2SEED *ptSeed;
	const char *pszName;
	int i;
	int j;

#line 360
	D2ASSERT(ptGame);
#line 361
	D2ASSERT(hNPC);
	ptItemsTxt = (ITEMSTXT *)ItemTblsFindItemByCode(dwCode, (int *)&dwRow);
	dwNewCode = dwCode;
	if (ptGame->bDifficultyLevel > 0)
	{
		if (ptGame->bDifficultyLevel == 1)
		{
			ptSeed = SUnitProxyGetSeed(ptGame);
			dwRoll = SeedRand(ptSeed, 100000);
			if (dwRoll < (DWORD)(nLevel * 64 + 4000) && ITEMSTXTUP(ptItemsTxt)->ubercode && ITEMSTXTUP(ptItemsTxt)->ubercode != ITEMCODE_NONE)
			{
				ItemTblsFindItemByCode(ITEMSTXTUP(ptItemsTxt)->ubercode, (int *)&dwRow);
				dwNewCode = ITEMSTXTUP(ptItemsTxt)->ubercode;
			}
			else if (ptItemsTxt->NightmareUpgrade != 544766072)
			{
				ItemTblsFindItemByCode(ptItemsTxt->NightmareUpgrade, (int *)&dwRow);
				dwNewCode = ptItemsTxt->NightmareUpgrade;
			}
		}
		else
		{
			ptSeed = SUnitProxyGetSeed(ptGame);
			dwRoll = SeedRand(ptSeed, 100000);
			if (ptGame->fExpansion && dwRoll < (DWORD)(nLevel * 16 + 1000) && ITEMSTXTUP(ptItemsTxt)->ultracode && ITEMSTXTUP(ptItemsTxt)->ultracode != ITEMCODE_NONE)
			{
				ItemTblsFindItemByCode(ITEMSTXTUP(ptItemsTxt)->ultracode, (int *)&dwRow);
				dwNewCode = ITEMSTXTUP(ptItemsTxt)->ultracode;
			}
			else if (dwRoll < (DWORD)(nLevel * 128 + 5000) && ITEMSTXTUP(ptItemsTxt)->ubercode != ITEMCODE_NONE && ITEMSTXTUP(ptItemsTxt)->ubercode)
			{
				ItemTblsFindItemByCode(ITEMSTXTUP(ptItemsTxt)->ubercode, (int *)&dwRow);
				dwNewCode = ITEMSTXTUP(ptItemsTxt)->ubercode;
			}
			if (ptItemsTxt->HellUpgrade != 544766072)
			{
				ItemTblsFindItemByCode(ptItemsTxt->HellUpgrade, (int *)&dwRow);
				dwNewCode = ptItemsTxt->HellUpgrade;
			}
		}
	}
	hItem = NULL;
	for (i = 0; i < 2; i++)
	{
		for (j = 0; ; )
		{
			fOk = TRUE;
			hItem = ITEMSCreate(hNPC, dwRow, ptGame, 4, nQuality, 0, 1, nLevel, FALSE, 0, 0);
			if (ITEMSDataGetModType(hItem) == 1)
			{
				pszName = (const char *)ItemTblsGetLowQualityItem(ITEMSDataGetUniqueOrSetRow(hItem));
				if (!_stricmp(pszName, "Cracked"))
				{
					ITEMSFree(ptGame, hItem);
					hItem = NULL;
					fOk = FALSE;
				}
			}
			j++;
			if (fOk)
				break;
			if (j >= 5)
				return NULL;
		}
		if (dwNewCode != ITEMSGetTypeCode(hItem))
		{
			ITEMSFree(ptGame, hItem);
			nQuality = 2;
			hItem = NULL;
		}
		else
			i = 2;
	}
	if (hItem)
	{
		bPage = SUnitNpcGetStorePage(hItem);
		if (bPage == 255)
		{
			ITEMSFree(ptGame, hItem);
			return NULL;
		}
		ITEMSDataSetPage(hItem, bPage);
		SUnitNpcRestoreItem(ptGame, hItem, NULL);
		if (!ITEMSModePlaceCursorItem(ptGame, hNPC, hItem->dwId, (int)UnitGetX(hItem), (int)UnitGetY(hItem), TRUE, TRUE, NULL))
		{
			if (bPage == 1)
			{
				ITEMSDataSetPage(hItem, 2);
				if (ITEMSModePlaceCursorItem(ptGame, hNPC, hItem->dwId, (int)UnitGetX(hItem), (int)UnitGetY(hItem), TRUE, TRUE, NULL))
				{
					ITEMSDataSetFlags(hItem, 16, 1);
					if (fAdd)
						SUnitNpcShowItem(hNPC, hItem);
					return hItem;
				}
			}
			SUnitProxyGiveItem(hNPC, ptGame, hItem, 0);
			return NULL;
		}
		ITEMSDataSetFlags(hItem, 16, 1);
		if (fAdd)
			SUnitNpcShowItem(hNPC, hItem);
	}
	return hItem;
}

void __fastcall SUnitNpcRestoreItem(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	int nQuantity;
	int nDurability;
	int nStat;
	int nPacked;

	if (ITEMSGetTypeThrowable(hItem) && ITEMSGetTypeStackable(hItem) && !ITEMSTestEthereal(hItem))
	{
		nQuantity = ITEMSGetTypeMaxStack(hItem);
		StatsUnitSetValue(hItem, STAT_QUANTITY, nQuantity);
		if (hOwner)
			SCmdSendItemStat(SUnitGetClient(hOwner), hItem, 1, STAT_QUANTITY, nQuantity);
	}
	for (nStat = 204; nStat <= 213; nStat++)
	{
		int nSkill;
		int nLevel;
		int nCharges;
		int nMaxCharges;

		nPacked = StatsUnitGetValue(hItem, nStat);
		if (!nPacked)
			break;
		ITEMSUnpackCharges(nPacked, &nSkill, &nLevel, &nCharges, &nMaxCharges);
		if (nCharges < nMaxCharges)
		{
			ITEMSSetCharges(hItem, nStat, nPacked, nMaxCharges, 0, 64);
			if (hOwner && hOwner->ptInventory)
			{
				void *ptNode;

				ptNode = (void *)INVENTORYListFindNode(hOwner->ptInventory, hItem);
				if (ptNode && INVENTORYNodeGetCategory(ptNode) == 3 && hItem->dwMode == 1)
					SkillsUpdateItemSkills(hOwner, hItem, 0);
				SCmdSendItemStat(SUnitGetClient(hOwner), hItem, 1, nStat, StatsUnitGetValue(hItem, nStat));
			}
			break;
		}
	}
#line 189
	if (ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
	{
		ITEMSModeRepairItem(ptGame, hOwner, hItem);
		return;
	}
	nDurability = StatsUnitCalcMaxDurability(hItem);
	if (nDurability > 0)
	{
		StatsUnitSetValue(hItem, STAT_DURABILITY, nDurability);
		if (hOwner)
			SCmdSendItemStat(SUnitGetClient(hOwner), hItem, 1, STAT_DURABILITY, nDurability);
	}
}

static __inline BOOL SUnitNpcIsPermItem(GAME *ptGame, UNIT *hNpc, UNIT *hItem)
{
	NPCPROXY *pInv;
	DWORD dwCode;
	int nIndex;
	int i;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (!pInv)
		return FALSE;
	dwCode = ITEMSGetTypeCode(hItem);
	if (ptGame->bDifficultyLevel > 0)
	{
		if (dwCode == ' 4ph' || dwCode == ' 5ph')
			return TRUE;
	}
	for (i = 0; i < pInv->ItemList.nPermItems; i++)
	{
		if (dwCode == pInv->ItemList.pnPermItems[i])
			return TRUE;
	}
	return FALSE;
}

void __fastcall SUnitNpcSell(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, WORD wItemMode, DWORD dwUnused4)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hItem;
	UNIT *hCopy;
	NPCVISIT *ptVisit;
	void *ptSkill;
	BOOL fSellable;
	int nPrice;
	int nLevel;
	int nCharges;
	int nIndex;
	int nType;
	BYTE bPage;
	DWORD bDifficulty;
	CLIENT *ptClient;
	void *ptQuest;
	const char *pszLowQuality;
	NPCPROXY *ptProxy;
	WORD wParty;
	NPCGOLDSHARE tShare;

	(void)dwUnused4;
#line 1265
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hNpc || hInteract != hNpc)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (!ITEMSIsInInventory(hPlayer, hItem, NULL))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, (DWORD)-1, 0);
		return;
	}
	if (!hItem || hItem->dwMode != wItemMode || !ITEMSTestSellable(hItem))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nLevel = StatsUnitGetValue(hPlayer, STAT_LEVEL);
	bDifficulty = ptGame->bDifficultyLevel;
	ptQuest = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[bDifficulty];
	nPrice = ITEMSGetPrice(hItem, bDifficulty, (DWORD)ptQuest, hNpc->dwClassId, 1, nLevel);
	fSellable = TRUE;
	if (ITEMSDataGetModType(hItem) == 1)
	{
		pszLowQuality = (const char *)ItemTblsGetLowQualityItem(ITEMSDataGetUniqueOrSetRow(hItem));
		if (!_stricmp(pszLowQuality, "Cracked"))
			fSellable = FALSE;
	}
#line 1325
	if (ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
		fSellable = FALSE;
	if (ITEMSGetType(hItem) == ITEMTYPE_7)
		fSellable = FALSE;
#line 1334
	if (ITEMSDataTestFlagsDebug(hItem, 16777216, __LINE__, D2_THIS_FILE))
		fSellable = FALSE;
#line 1338
	if (ITEMSDataTestFlagsDebug(hItem, 4194304, __LINE__, D2_THIS_FILE))
		fSellable = FALSE;
	if (ITEMSModeHasContents(hItem))
		fSellable = FALSE;
	ptProxy = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	ptVisit = SUnitProxyAddVisit(ptGame, ptProxy, hPlayer);
	if (ptVisit->bOwnStock)
		fSellable = FALSE;
	hCopy = NULL;
	if (fSellable && !SUnitNpcIsPermItem(ptGame, hNpc, hItem))
	{
		hCopy = ITEMSDuplicate(ptGame, hItem, hNpc, TRUE);
		UnitSetMode(hCopy, 4);
	}
	if (fSellable && hCopy)
	{
		bPage = SUnitNpcGetStorePage(hCopy);
		if (bPage == 255)
			ITEMSFree(ptGame, hCopy);
		else
		{
			ITEMSDataSetPage(hCopy, bPage);
			if (!ITEMSModePlaceCursorItem(ptGame, hNpc, hCopy->dwId, (int)UnitGetX(hCopy), (int)UnitGetY(hCopy), TRUE, TRUE, NULL))
			{
				if (bPage == 1)
				{
					ITEMSDataSetPage(hCopy, 2);
					if (!ITEMSModePlaceCursorItem(ptGame, hNpc, hCopy->dwId, (int)UnitGetX(hCopy), (int)UnitGetY(hCopy), TRUE, TRUE, NULL))
						ITEMSFree(ptGame, hCopy);
					else
					{
						ITEMSDataSetFlags(hCopy, 16, 1);
						SUnitNpcShowItem(hNpc, hCopy);
					}
				}
				else
					ITEMSFree(ptGame, hCopy);
			}
			else
			{
				ITEMSDataSetFlags(hCopy, 16, 1);
				SUnitNpcShowItem(hNpc, hCopy);
			}
		}
	}
	if (wItemMode == 0)
	{
		DWORD dwFlags;

		nType = (int)ITEMSGetType(hItem);
		if (nType == ITEMTYPE_16)
		{
			int nSkill;

			nSkill = ((BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0)))->skillscrolloffset;
			if (nSkill >= 0)
			{
				ptSkill = (void *)SkillsFindByKey(hPlayer, nSkill, -1);
				if (ptSkill)
				{
					nCharges = (int)SkillsGetNodeCount(ptSkill) - 1;
					if (nCharges <= 0)
					{
						if ((void *)UnitGetRightSkill(hPlayer) == ptSkill)
							SkillsSetCurrent(hPlayer, FALSE, SKILL_ATTACK, -1);
						nCharges = 0;
					}
					SkillsSetNodeCount(ptSkill, nCharges);
					SCmdSendSkillState(SUnitGetClient(hPlayer), (BYTE)hPlayer->eType, hPlayer->dwId, (WORD)nSkill, (BYTE)nCharges);
				}
			}
		}
		else if (nType == ITEMTYPE_12)
		{
			int Count;
			int nSkill;

			Count = StatsUnitGetValue(hItem, STAT_QUANTITY);
#line 1422
			D2ASSERT(Count >= 0);
			if (Count)
			{
				nSkill = ((BOOKSTXT *)ItemTblsGetBook(ITEMSDataGetMagicSuffixAt(hItem, 0)))->skillbookoffset;
				if (nSkill >= 0)
				{
					ptSkill = (void *)SkillsFindByKey(hPlayer, nSkill, -1);
					if (ptSkill)
					{
						nCharges = (int)SkillsGetNodeCount(ptSkill) - Count;
						if (nCharges <= 0)
						{
							if ((void *)UnitGetRightSkill(hPlayer) == ptSkill)
								SkillsSetCurrent(hPlayer, FALSE, SKILL_ATTACK, -1);
							nCharges = 0;
						}
						SkillsSetNodeCount(ptSkill, nCharges);
						SCmdSendSkillState(SUnitGetClient(hPlayer), (BYTE)hPlayer->eType, hPlayer->dwId, (WORD)nSkill, (BYTE)nCharges);
					}
				}
			}
		}
		ptClient = SUnitGetClient(hPlayer);
		dwFlags = 0;
		ITEMSSetOrClearFlags(&dwFlags, 32, 1);
		ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
		SCmdSendItemFromGrid(ptClient, hPlayer, hItem, dwFlags);
		ITEMSModeRemoveGridItem(ptGame, hPlayer, hItem, FALSE);
	}
	else if (wItemMode == 4)
	{
		if (!ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
			return;
		}
	}
	else
	{
		int nLoc;

		ITEMSModeUnequipToCursor(ptGame, hPlayer, ITEMSGetCategory(hItem), TRUE, &nLoc);
	}
	wParty = SUnitGetParty(hPlayer);
	if (wParty != 65535)
	{
		memset(&tShare, 0, sizeof(tShare));
		tShare.nGold = nPrice;
		PartyForEach(ptGame, wParty, SUnitNpcCountShare, &tShare);
		if (tShare.nPlayers >= 2 && nPrice >= tShare.nPlayers && tShare.nLevels)
		{
			PartyForEach(ptGame, wParty, SUnitNpcGiveShare, &tShare);
			if (tShare.nGiven < nPrice && tShare.nGiven > 0)
			{
				if (nPrice - tShare.nGiven > 0)
					ITEMSAddGold(ptGame, hPlayer, nPrice - tShare.nGiven);
			}
		}
		else
			ITEMSAddGold(ptGame, hPlayer, nPrice);
	}
	else
		ITEMSAddGold(ptGame, hPlayer, nPrice);
	NPCSENDRESULT(hPlayer, NPCRESULT_SOLD, dwItemId, 3);
}

void __fastcall SUnitNpcCountShare(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	NPCGOLDSHARE *ptShare = (NPCGOLDSHARE *)pArg;

	if (!hUnit || SUnitIsDead(hUnit))
		return;
	ptShare->nPlayers++;
	ptShare->nLevels += StatsUnitGetValue(hUnit, STAT_LEVEL);
}

void __fastcall SUnitNpcGiveShare(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	NPCGOLDSHARE *ptShare = (NPCGOLDSHARE *)pArg;
	UNIT *hInteract;
	int nGold;

	if (!hUnit || SUnitIsDead(hUnit) || !ptShare->nLevels)
		return;
	if (PlayerIsBusy(hUnit))
	{
		hInteract = SUnitGetInteractUnit(ptGame, hUnit);
		if (!hInteract || hInteract->eType != UNIT_MONSTER)
			return;
	}
	if (!StatsUnitGetValue(hUnit, STAT_LEVEL))
		return;
	nGold = StatsUnitGetValue(hUnit, STAT_LEVEL) * ptShare->nGold / ptShare->nLevels;
	if (UnitCalcGoldLimit(hUnit) > (DWORD)(StatsUnitGetValue(hUnit, STAT_GOLD) + nGold))
	{
		ITEMSAddGold(ptGame, hUnit, nGold);
		ptShare->nGiven += nGold;
	}
}

void __fastcall SUnitNpcFetchHireling(GAME *ptGame, UNIT *hPlayer)
{
	if (PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 0))
		PlayerPetsWarp(ptGame, hPlayer, UnitGetX(hPlayer), UnitGetY(hPlayer));
}

void __fastcall SUnitNpcWakeHireling(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling)
{
	UNIT *hOld;

	if (!hHireling || !hPlayer)
		return;
	hOld = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 0);
	if (hOld)
	{
		AiSetOwner(ptGame, hOld, (DWORD)-1, 1, 0, 0);
		PlayerPetsRemove(ptGame, hPlayer, hOld->dwId, FALSE);
		DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hOld), 1, hOld->dwId);
		SUnitFree(ptGame, hOld);
	}
	UnitSetMode(hHireling, 1);
	StatsUnitSetValue(hHireling, STAT_LIFE, StatsUnitCalcMaxHp(hHireling));
	PlayerPetsReleaseHeld(ptGame, hPlayer, hHireling);
	TargetsAddToList(ptGame, hHireling, 0, hPlayer->nTargetListNo);
	StatsUnitSetActiveStateBit(hHireling, 1, 0);
	StatsUnitSetActiveStateBit(hHireling, 107, 0);
	StatsUnitSetActiveStateBit(hHireling, 154, 0);
	hHireling->dwFlags0 |= 67239950;
	hHireling->dwFlags &= ~262144;
	PlayerPetsWarp(ptGame, hPlayer, UnitGetX(hPlayer), UnitGetY(hPlayer));
	MonsterAIHirelingSendStats(ptGame, hPlayer, 0);
}

UNIT *__fastcall SUnitNpcRestoreHire(GAME *ptGame, UNIT *hPlayer, WORD wHire, DWORD dwSeed, DWORD dwHireClass, BOOL fDead)
{
	HIRELINGTXT *ptHireStats;
	MONPETDESC *ptHire;
	MONPETDESC tDesc;
	NPCPROXY *ptProxy;
	UNIT *hHire;
	int nAct;
	int nSeller;
	int nFirst;
	int nIndex;

	nAct = MonsterKillsLogClassify(0, wHire);
	ptHireStats = (HIRELINGTXT *)MonsterTblsFindNextHireling(nAct, ptGame->bDifficultyLevel, NULL);
#line 1746
	D2ASSERT(ptHireStats);
	nFirst = ptHireStats->wNameFirst;
	nSeller = ptHireStats->seller;
	if (!dwHireClass)
		dwHireClass = ptHireStats->Class;
	if (wHire < ptHireStats->wNameFirst || wHire > ptHireStats->wNameLast)
		wHire = ptHireStats->wNameFirst;
	ptProxy = SUnitProxyFindNpc(ptGame, nSeller, &nIndex);
	ptHire = ptProxy->ptHires;
	if (ptHire)
	{
		ptHire += wHire - nFirst;
		if (!ptHire->dwOffered)
			ptHire->dwHired = 1;
	}
	hHire = SUnitCreate(UNIT_MONSTER, dwHireClass, 0, 0, ptGame, NULL, 1, fDead ? 12 : 1, 0);
	if (!hHire)
		return NULL;
	tDesc.dwSeed = dwSeed;
	tDesc.wHireId = wHire;
	MonsterAIPetInit(ptGame, hPlayer, hHire, &tDesc, fDead);
	return hHire;
}

void __fastcall SUnitNpcBuy(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, DWORD dwUnused3, DWORD dwItemMode, DWORD dwUnused5, BOOL fFill)
{
	UNIT *hInteract;
	UNIT *hNpc;

#line 2174
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc && hInteract == hNpc)
	{
		SUnitNpcBuyItem(ptGame, hPlayer, hNpc, dwItemId, dwUnused3, dwItemMode, dwUnused5, fFill);
		return;
	}
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

static __inline void *SUnitNpcQuestRecordI(GAME *ptGame, UNIT *hPlayer)
{
	return ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
}

static __inline BOOL __fastcall SUnitNpcPayGoldI(GAME *ptGame, UNIT *hPlayer, int nPrice)
{
	int nGold;

	nGold = StatsUnitGetValue(hPlayer, STAT_GOLD);
	if (StatsUnitGetValue(hPlayer, STAT_GOLDBANK) + nGold < nPrice)
		return FALSE;
	if (nPrice <= nGold)
	{
		UnitStatAdd(hPlayer, STAT_GOLD, -nPrice);
		return TRUE;
	}
	UnitStatAdd(hPlayer, STAT_GOLD, -nGold);
	UnitStatAdd(hPlayer, STAT_GOLDBANK, nGold - nPrice);
	return TRUE;
}

void __fastcall SUnitNpcBuyItem(GAME *ptGame  , UNIT *hPlayer, UNIT *hNpc, DWORD dwItemId, DWORD dwUnused3, DWORD dwItemMode, DWORD dwUnused5, BOOL fFill)
{
	UNIT *hItem;
	UNIT *hNew;
	UNIT *hWeapon;
	void *hInventory;
	INVENTORY *hOwnInventory;
	int nPrice;
	int nTotal;
	int nLevel;
	int nGold;
	int nGoldBank;
	DWORD dwClassId;
	DWORD dwWeaponType;
	int nResult;
	DWORD bDifficulty;
	void *pRecord;
	BYTE fEquip;
	int nMode;
	BOOL fPlaced;
	BOOL fBought;
	PLRINFO *ptInfo;

	(void)dwUnused3;
	(void)dwUnused5;
#line 1880
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem != NULL)
	{
		nMode = (WORD)dwItemMode;
		if (nMode == 0)
		{
			if (!ITEMSIsInInventory(hNpc, hItem, NULL))
			{
				NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
				return;
			}
		}
		else if (nMode == 2)
		{
			hOwnInventory = (INVENTORY *)SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNpc);
			if (hOwnInventory)
			{
				if (ITEMSIsInInventory(hNpc, hItem, hOwnInventory) != 1)
				{
					NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
					return;
				}
			}
			else
			{
				NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
				return;
			}
		}
		nLevel = StatsUnitGetValue(hPlayer, STAT_LEVEL);
		bDifficulty = ptGame->bDifficultyLevel;
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[bDifficulty];
		nPrice = (int)ITEMSGetPrice(hItem, bDifficulty, (DWORD)pRecord, hNpc->dwClassId, nMode, nLevel);
		nTotal = StatsUnitGetValue(hPlayer, STAT_GOLD);
		nTotal += StatsUnitGetValue(hPlayer, STAT_GOLDBANK);
		if (nPrice > nTotal)
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
			return;
		}
		hInventory = hPlayer->ptInventory;
		if (INVENTORYGetCursorItem(hInventory))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, (DWORD)-1, 0);
			return;
		}
		if (ITEMSIsA(hItem, ITEMTYPE_16))
		{
			UNIT *hTome;
			int nFree;
			int nCount;

			hTome = ITEMSModeFindTomeFor(ptGame, hPlayer, hItem, &nFree);
			if (hTome)
			{
				nCount = 1;
				if (fFill)
				{
					nCount = (DWORD)nTotal / (DWORD)nPrice;
					if (nCount > nFree)
						nCount = nFree;
				}
				if (!SUnitNpcPayGoldI(ptGame, hPlayer, nCount * nPrice))
				{
					NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
					return;
				}
				ITEMSModeFillTome(ptGame, hPlayer, hTome, nCount);
				SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, nMode);
				NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, hTome->dwId, 5);
				return;
			}
		}
		fPlaced = FALSE;
		fBought = FALSE;
		if (!ITEMSTestAutobeltOrFits(hInventory, hItem))
			fFill = FALSE;
		if (!SUnitNpcIsPermItem(ptGame, hNpc, hItem))
			fFill = FALSE;
		while (!fBought || fFill)
		{
			nGold = StatsUnitGetValue(hPlayer, STAT_GOLD);
			nGoldBank = StatsUnitGetValue(hPlayer, STAT_GOLDBANK);
			hNew = ITEMSDuplicate(ptGame, hItem, hNpc, TRUE);
			if (hNew == NULL)
			{
				NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
				return;
			}
			if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
			{
				NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
				return;
			}
			ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
			ptInfo->dwBoughtItemId = hNew->dwId;
			UnitSetMode(hNew, 4);
			dwClassId = hNew->dwClassId;
			if (ITEMSTestAutobeltOrFits(hInventory, hNew))
			{
				fPlaced = ITEMSModePutInBelt(ptGame, hPlayer, hNew->dwId, 0, TRUE, &nResult);
				if (!fPlaced)
					fFill = FALSE;
			}
			if (!fPlaced)
			{
				fEquip = TRUE;
				hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
				dwWeaponType = UnitGetItemFlagsWord(hPlayer);
				if (dwClassId == gdwItemCqv && hWeapon && dwWeaponType != 7)
					fEquip = FALSE;
				if (dwClassId == gdwItemAqv && hWeapon && dwWeaponType != 1)
					fEquip = FALSE;
				if (hWeapon && ITEMSIsA(hNew, 45))
					fEquip = FALSE;
				if (!hWeapon && (dwClassId == gdwItemCqv || dwClassId == gdwItemAqv))
					fEquip = FALSE;
				if (fEquip)
					fPlaced = ITEMSModeEquipFromGround(ptGame, hPlayer, hNew, FALSE);
				if (!fPlaced && !fBought)
				{
					ITEMSDataSetPage(hNew, 0);
					fPlaced = ITEMSModePlaceCursorItem(ptGame, hPlayer, hNew->dwId, 0, 0, TRUE, TRUE, NULL);
				}
			}
			if (!fPlaced)
			{
				if (nGold - StatsUnitGetValue(hPlayer, STAT_GOLD))
					UnitStatAdd(hPlayer, STAT_GOLD, nGold - StatsUnitGetValue(hPlayer, STAT_GOLD));
				if (nGoldBank - StatsUnitGetValue(hPlayer, STAT_GOLDBANK))
					UnitStatAdd(hPlayer, STAT_GOLDBANK, nGoldBank - StatsUnitGetValue(hPlayer, STAT_GOLDBANK));
				ITEMSFree(ptGame, hNew);
				if (!fBought)
				{
					NPCSENDRESULT(hPlayer, NPCRESULT_NOROOM, (DWORD)-1, 0);
				}
				return;
			}
			SUnitNpcReplaceStock(ptGame, hNpc, hItem, hPlayer, nMode);
			ITEMSDataSetFlags(hNew, 2, 1);
			NPCSENDRESULT(hPlayer, NPCRESULT_BOUGHT, hNew->dwId, 4);
			fBought = TRUE;
		}
		return;
	}
	NPCSENDRESULT(hPlayer, NPCRESULT_NOITEM, dwItemId, 0);
}

void __fastcall SUnitNpcReplaceStock(GAME *ptGame, UNIT *hNpc, UNIT *hItem, UNIT *hPlayer, DWORD dwItemMode )
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptOwn;
	INVLISTNODE *hNode;
	UNIT *hFound;
	INVLISTNODE *hNext;
	DWORD dwPlayerId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv->dwGambler && dwItemMode == 2)
	{
		ptOwn = pInv->ptPlayerInvs;
		dwPlayerId = hPlayer->dwId;
		for (; ptOwn; ptOwn = ptOwn->ptNext)
		{
			if (ptOwn->dwUnitId != dwPlayerId)
				continue;
			if (!ptOwn->ptInventory)
				break;
			for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(ptOwn->ptInventory); hNode; hNode = hNext)
			{
				hFound = (UNIT *)INVENTORYNodeGetKeyA(hNode);
				hNext = (INVLISTNODE *)INVENTORYNodeGetNext(hNode);
				if (hFound == hItem)
				{
					SUnitNpcTakeGamble(hPlayer, hNpc, hItem, ptGame, TRUE);
					return;
				}
			}
			break;
		}
	}
	if (!SUnitNpcIsPermItem(ptGame, hNpc, hItem))
		SUnitNpcReleaseItem(hNpc, hItem, ptGame, TRUE);
}

void __fastcall SUnitNpcReviveHireling(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hHireling;

	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || hInteract != hNpc)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	switch (hNpc->dwClassId)
	{
	case NPCCLASS_HIRE1:
	case NPCCLASS_HIRE2:
	case NPCCLASS_HIRE3:
	case NPCCLASS_HIRE4:
	case NPCCLASS_HIRE5:
		break;
	default:
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	hHireling = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 1);
	if (!hHireling)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (!SUnitNpcPayGoldI(ptGame, hPlayer, MonsterKillsLogCalcReviveCost(hHireling)))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
		return;
	}
	hHireling->dwFlags0 &= ~65536;
	UnitSetMode(hHireling, 1);
	StatsUnitSetValue(hHireling, STAT_LIFE, StatsUnitCalcMaxHp(hHireling));
	SUnitNpcWakeHireling(ptGame, hPlayer, hHireling);
	SCmdSendHirelingHeld(SUnitGetClient(hPlayer), 65535, 0);
	NPCSENDRESULT(hPlayer, NPCRESULT_HIRED, hHireling->dwId, 0);
}

static void SUnitNpcHireOffer(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, WORD wHire)
{
	HIREOFFER tOffer;
	NPCPROXY *pInv;
	MONPETDESC *ptHire;
	UNIT *hHire;
	int nHireClass;
	DWORD dwHireClass;
	DWORD dwClassId;
	int nLevel;
	int nIndex;
	int nFirst;
	int nLast;
	int nAct;
	int nDifficulty;
	QUESTBITARRAY *pQuest;
	int nThreats;
	THREATNODE **pptThreats;

	nLevel = SUnitNpcStockLevelI(ptGame, StatsUnitGetValue(hPlayer, STAT_LEVEL), hNpc);
	UnitGetPlrInfo(hPlayer);
	if (hNpc->dwClassId == NPCCLASS_HIRE5)
	{
		pQuest = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!StepTestGridBit(pQuest, 36, 0))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, (DWORD)-1, 0);
			return;
		}
	}
	if (hNpc->dwClassId == NPCCLASS_HIRE1 && nLevel < 8)
	{
		pQuest = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!StepTestGridBit(pQuest, 2, 0))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOSALE, (DWORD)-1, 0);
			return;
		}
	}
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (!pInv)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	dwClassId = hNpc->dwClassId;
	SUnitNpcGetHireRange(dwClassId, &nFirst, &nLast, &nHireClass);
	dwHireClass = nHireClass;
	if ((int)wHire < nFirst || (int)wHire > nLast)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	ptHire = &pInv->ptHires[wHire - nFirst];
	if (ptHire->wHireId != wHire || ptHire->dwHired)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nAct = MonsterKillsLogClassify(0, ptHire->wHireId);
	nDifficulty = ptGame->bDifficultyLevel;
	if (!MonsterKillsLogRollHireling(ptHire->dwSeed, nAct, nDifficulty, &tOffer))
		return;
	if (!SUnitNpcPayGoldI(ptGame, hPlayer, tOffer.nCost))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
		return;
	}
	hHire = MonsterSpawnNear(ptGame, hNpc, dwHireClass, 1, 4, 0);
	if (!hHire)
	{
		hHire = MonsterSpawnNear(ptGame, hPlayer, dwHireClass, 1, 4, 0);
		if (!hHire)
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOHIRE, (DWORD)-1, 0);
			return;
		}
	}
	ptHire->dwHired = 1;
	MonsterAIPetInit(ptGame, hPlayer, hHire, ptHire, FALSE);

	pptThreats = ((MONSTERDATA *)hNpc->uTypeData)->pptThreats;
	nThreats = MonsterAICountThreats(pptThreats);
	SUnitNpcSendHires(ptGame, SUnitGetClient(hPlayer), hNpc, (nThreats <= 1));
	NPCSENDRESULT(hPlayer, NPCRESULT_HIRED, hHire->dwId, 0);
	SUnitNpcRenewHires(ptGame, dwClassId, pInv);
}

void __fastcall SUnitNpcHire(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId, WORD wHire)
{
	UNIT *hInteract;
	UNIT *hNpc;

	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (hNpc && hInteract == hNpc)
	{
		SUnitNpcHireOffer(ptGame, hPlayer, hNpc, wHire);
		return;
	}
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

void __fastcall SUnitNpcRenewHires(GAME *ptGame, DWORD dwClassId, NPCPROXY *pInv )
{
	MONPETDESC *ptHires;
	int nFirst;
	int nLast;
	int nCount;
	int nLeft;
	int i;

	ptHires = pInv->ptHires;
	nLeft = 0;
	nCount = SUnitNpcGetHireRange(dwClassId, &nFirst, &nLast, NULL);
	for (i = 0; i < nCount; i++)
	{
		if (ptHires[i].dwOffered && !ptHires[i].dwHired)
			nLeft++;
	}
	if (nLeft)
		return;
#line 1536
	D2FREEPOOL(ptGame->pMemPool, pInv->ptHires);
	pInv->ptHires = NULL;
	pInv->ItemList.bHiresDrawn = 0;
	SUnitNpcInitHires(ptGame, dwClassId, pInv);
}

static __inline BOOL SUnitNpcItemNeedsRepairI(UNIT *hItem, int nMax, int nDurability)
{
	int nQuantity;
	int fFull;

	if (ITEMSGetTypeStackable(hItem) && ITEMSGetTypeThrowable(hItem) && !ITEMSTestEthereal(hItem))
	{
		nQuantity = StatsUnitGetValue(hItem, STAT_QUANTITY);
		if (nQuantity < (int)ITEMSGetTypeMaxStack(hItem))
			return TRUE;
	}
	if (ITEMSTestHasCharges(hItem, &fFull) && !fFull)
		return TRUE;
	if (nMax && nDurability < nMax)
		return TRUE;
	return FALSE;
}

void __fastcall SUnitNpcRepairItem(GAME *ptGame  , UNIT *hPlayer, DWORD dwNpcId, DWORD dwItemId, WORD wItemMode, DWORD dwFlags)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hItem;
	int nDurability;
	int nPrice;
	DWORD dwDifficulty;
	void *pQuest;
	int nMax;
	int nGold;
	int nLevel;
	DWORD dwPerPoint;
	int nPoints;
	int nNew;

#line 2274
	D2ASSERT(ptGame);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || hInteract != hNpc)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (hNpc->dwClassId != 257 && hNpc->dwClassId != 154 && hNpc->dwClassId != 178 && hNpc->dwClassId != 511 && hNpc->dwClassId != 253)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (dwFlags & 0x80000000)
	{
		dwDifficulty = ptGame->bDifficultyLevel;
		pQuest = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[dwDifficulty];
		nPrice = ITEMSGetAllRepairCosts(ptGame, hPlayer, hNpc->dwClassId, dwDifficulty, (DWORD)pQuest, NULL);
		if (!nPrice)
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
			return;
		}
		if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
			return;
		}
		(int)ITEMSGetAllRepairCosts(ptGame, hPlayer, hNpc->dwClassId, ptGame->bDifficultyLevel, (DWORD)SUnitNpcQuestRecordI(ptGame, hPlayer), (void (__fastcall *)(void *,UNIT *,UNIT *))SUnitNpcRepairEach);
		NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
		return;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || !ITEMSIsInInventory(hPlayer, hItem, NULL))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nMax = StatsUnitCalcMaxDurability(hItem);
	nDurability = StatsUnitGetValue(hItem, STAT_DURABILITY);
	if (!ITEMSTestRepairable(hItem))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	if (!SUnitNpcItemNeedsRepairI(hItem, nMax, nDurability))
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
		return;
	}
	nLevel = StatsUnitGetValue(hPlayer, STAT_LEVEL);
	dwDifficulty = ptGame->bDifficultyLevel;
	pQuest = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[dwDifficulty];
	nPrice = (int)ITEMSGetPrice(hItem, dwDifficulty, (DWORD)pQuest, hNpc->dwClassId, 3, nLevel);
	if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
	{
		nGold = StatsUnitGetValue(hPlayer, STAT_GOLD);
		if (nMax > nDurability)
		{
			dwPerPoint = ((DWORD)nPrice << 10) / (DWORD)(nMax - nDurability);
			if (nGold > 0 && (int)dwPerPoint < nGold << 10 && (int)dwPerPoint > 0)
			{
				nPoints = (nGold << 10) / (int)dwPerPoint;
#line 2406
				if (!ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
				{
					if (SUnitNpcPayGoldI(ptGame, hPlayer, nGold))
					{
						nNew = nMax < nPoints + nDurability ? nMax : nPoints + nDurability;
						StatsUnitSetValue(hItem, STAT_DURABILITY, nNew);
						SCmdSendItemStat(SUnitGetClient(hPlayer), hItem, 1, STAT_DURABILITY, nNew);
						NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
						return;
					}
				}
			}
		}
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
		return;
	}
	SUnitNpcRestoreItem(ptGame, hItem, hPlayer);
	NPCSENDRESULT(hPlayer, NPCRESULT_REPAIRED, (DWORD)-1, 1);
}

void __fastcall SUnitNpcRepairEach(GAME *ptGame, UNIT *hItem, UNIT *hOwner)
{
	SUnitNpcRestoreItem(ptGame, hItem, hOwner);
}

static void * SUnitNpcInventory(UNIT *h)
{
	return h->ptInventory;
}

void __fastcall SUnitNpcRepairAll(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId)
{
	UNIT *hInteract;
	UNIT *hNpc;
	UNIT *hItem;
	INVLISTNODE *hNode;
	INVLISTNODE *hNext;
	DWORD dwLoc;
	int nCost;
	int nGold;
	QUESTBITARRAY *pRec;

	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || hInteract != hNpc)
		goto refused;
	nCost = (int)ITEMSCountUnidentified(hPlayer);
	if (!nCost)
		goto refused;
	pRec = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRec, 4, 0) != 1)
	{
		pRec = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (StepTestGridBit(pRec, 4, 1) != 1)
		{
			nCost *= 100;
			if (!SUnitNpcPayGoldI(ptGame, hPlayer, nCost))
			{
				NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
				return;
			}
		}
	}
	for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hPlayer->ptInventory); hNode; hNode = hNext)
	{
		hNext = (INVLISTNODE *)INVENTORYNodeGetNext(hNode);
		dwLoc = INVENTORYNodeGetCategory(hNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(hNode);
		if ((dwLoc == 1 && (!ITEMSDataGetPage(hItem) || ITEMSDataGetPage(hItem) == 3)) || dwLoc == 3)
		{
#line 2490
			if (!ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE))
				ITEMSModeMarkHandItem(ptGame, hPlayer, hItem);
		}
	}
	NPCSENDRESULT(hPlayer, NPCRESULT_REPAIREDALL, (DWORD)-1, 0);
	return;

refused:
	NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
}

static void SUnitNpcRefuseReward(GAME *ptGame, UNIT *hPlayer, CLIENT *ptClient, NPCREWARDPACKET *ptPacket, DWORD dwItemId)
{
	ptPacket->bResult = 7;
	SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)ptPacket);
	ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
}

void __fastcall SUnitNpcInteract(GAME *ptGame, UNIT *hPlayer, DWORD dwAction, DWORD dwNpcId, DWORD dwItemId)
{
	UNIT *hNpc;
	DWORD dwClassId;
	DWORD dwWaypoint;
	BOOL fFirst;
	void *pRecord;

	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	if (!hNpc || !hPlayer)
		return;
	dwClassId = hNpc->dwClassId;
	if (!((MONSTATSTXT *)MonsterTblsGetStats(dwClassId))->bInteract)
		return;
	fFirst = FALSE;
	if (MonsterAICountThreats(((MONSTERDATA *)hNpc->uTypeData)->pptThreats) == 1)
		fFirst = TRUE;
	if (dwAction == 1)
	{
		MonsterAIAckThreat(hNpc, hPlayer);
		SUnitNpcOpenTrade(ptGame, hPlayer, hNpc, fFirst, FALSE);
		return;
	}
	if (dwAction == 2)
	{
		MonsterAIAckThreat(hNpc, hPlayer);
		SUnitNpcOpenTrade(ptGame, hPlayer, hNpc, fFirst, TRUE);
		return;
	}
	if (dwAction == 3)
	{

		SUnitNpcSendHires(ptGame, SUnitGetClient(hPlayer), hNpc, (MonsterAICountThreats(((MONSTERDATA *)hNpc->uTypeData)->pptThreats) <= 1));
		return;
	}
	if (dwClassId == 154)
	{
		ITEMCREATE tCreate;
		int nLevel;
		NPCREWARDPACKET tPacket;
		CLIENT *ptClient;
		UNIT *hItem;
		UNIT *hReward;
		GAMEROOM *hRoom;
		int nGold;
		BYTE fPersonalized;
		char szName[100];

		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwNpcId = dwNpcId;
		ptClient = SUnitGetClient(hPlayer);
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!StepTestGridBit(pRecord, 3, 1))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		if (!hItem)
			return;
		if (!ITEMSTestModifiable(hItem))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		ITEMSFillCreate(ptGame, &tCreate, hItem, 0);
		tCreate.dwRollFlags |= (ITEMSTestEthereal(hItem) ? 4 : 2) | 32;
		fPersonalized = FALSE;
		if (ITEMSMaskFlags(ITEMSDataGetFlags(hItem), 16777216))
		{
			fPersonalized = TRUE;
			strcpy(szName, ITEMSGetNameBuffer(hItem));
		}
		if (!ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		tCreate.dwQuality = 6;
		nLevel = ITEMSGetUnitLevel(hPlayer, LEVEL_ID_NONE);
		if (nLevel > 5)
			nLevel += 4;
		tCreate.nLevel = nLevel;
		hReward = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (!hReward)
			tPacket.bResult = 7;
		else
		{
			SUnitNpcRestoreItem(ptGame, hReward, NULL);
			ITEMSModeIdentifyItem(ptGame, hReward, hPlayer);
			ITEMSDataSetPage(hReward, 0);
			if (fPersonalized)
			{
				ITEMSDataSetFlags(hReward, 16777216, 1);
				ITEMSSetNameBuffer(hReward, szName);
			}
			if (!ITEMSModePlaceCursorItem(ptGame, hPlayer, hReward->dwId, 0, 0, TRUE, TRUE, NULL))
			{
				COLPOINT tCoord;
				COLPOINT tSpawn;

				UnitSetMode(hReward, 3);
				UnitGetPosition(hPlayer, &tCoord);
				hRoom = (GAMEROOM *)UnitGetPathRoom(hPlayer);
				hRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
				if (hRoom)
				{
					UnitInitPosition(hReward, hRoom, tSpawn.nX, tSpawn.nY);
					UnitSetCollision(hReward, hRoom, tSpawn.nX, tSpawn.nY);
					AddUnitToRoom(hReward, hRoom);
				}
				else
				{
					nGold = StatsUnitGetValue(hPlayer, STAT_LEVEL) * 1000;
					UnitStatAdd(hPlayer, STAT_GOLD, nGold);
				}
			}
			A1Q3Deactivate(ptGame, hPlayer);
			tPacket.bResult = 6;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			return;
		}
		SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
		return;
	}
	if (dwClassId == 511)
	{
		NPCREWARDPACKET tPacket;
		CLIENT *ptClient;
		UNIT *hItem;
		UNIT *hReward;
		GAMEROOM *hRoom;
		int nGold;
		D2SEED *ptSeed;
		int nSockets;
		int nQuality;

		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwNpcId = dwNpcId;
		ptClient = SUnitGetClient(hPlayer);
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!StepTestGridBit(pRecord, 35, 1))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		if (!hItem)
			return;
		if (!ITEMSTestSocketable(hItem))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		hReward = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
		if (!hReward)
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		if (ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			ITEMSDataSetFlags(hReward, 2048, 1);
			nSockets = ITEMSGetTypeGemSockets(hReward);
			nQuality = ITEMSDataGetModType(hReward);
			switch (nQuality)
			{
			case 4:
				if (nSockets >= 2)
					nSockets = 2;
				ptSeed = (D2SEED *)ITEMSGetItemSeed(hReward);
				nSockets = (nSockets ? SeedRand(ptSeed, nSockets) : 0) + 1;
				break;
			case 5:
			case 6:
			case 7:
			case 8:
				if (nSockets >= 1)
					nSockets = 1;
				break;
			}
			ITEMSAddGemSockets(hReward, nSockets);
			SUnitNpcRestoreItem(ptGame, hReward, NULL);
			ITEMSModeIdentifyItem(ptGame, hReward, hPlayer);
			ITEMSDataSetPage(hReward, 0);
			if (!ITEMSModePlaceCursorItem(ptGame, hPlayer, hReward->dwId, 0, 0, TRUE, TRUE, NULL))
			{
				COLPOINT tCoord;
				COLPOINT tSpawn;

				UnitSetMode(hReward, 3);
				UnitGetPosition(hPlayer, &tCoord);
				hRoom = (GAMEROOM *)UnitGetPathRoom(hPlayer);
				hRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
				if (hRoom)
				{
					UnitInitPosition(hReward, hRoom, tSpawn.nX, tSpawn.nY);
					UnitSetCollision(hReward, hRoom, tSpawn.nX, tSpawn.nY);
					AddUnitToRoom(hReward, hRoom);
				}
				else
				{
					nGold = StatsUnitGetValue(hPlayer, STAT_LEVEL) * 1000;
					UnitStatAdd(hPlayer, STAT_GOLD, nGold);
				}
			}
			A5Q1SetDone(ptGame, hPlayer);
			tPacket.bResult = 6;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			return;
		}
		SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
		return;
	}
	if (dwClassId == 512)
	{
		NPCREWARDPACKET tPacket;
		CLIENT *ptClient;
		UNIT *hItem;
		UNIT *hReward;
		GAMEROOM *hRoom;
		int nGold;

		tPacket.bCmd = SCMD_NPCREWARD;
		tPacket.dwNpcId = dwNpcId;
		ptClient = SUnitGetClient(hPlayer);
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!StepTestGridBit(pRecord, 38, 1))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		if (!hItem)
			return;
		if (!ITEMSTestNameable(hItem))
		{
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
			return;
		}
		hReward = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
		if (!hReward)
			SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
		if (ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem))
		{
			SUnitNpcRestoreItem(ptGame, hReward, NULL);
			ITEMSModeIdentifyItem(ptGame, hReward, hPlayer);
			ITEMSDataSetPage(hReward, 0);
			if (!ITEMSModePlaceCursorItem(ptGame, hPlayer, hReward->dwId, 0, 0, TRUE, TRUE, NULL))
			{
				COLPOINT tCoord;
				COLPOINT tSpawn;

				UnitSetMode(hReward, 3);
				UnitGetPosition(hPlayer, &tCoord);
				hRoom = (GAMEROOM *)UnitGetPathRoom(hPlayer);
				hRoom = ITEMSFindDropSpot(hRoom, &tCoord, &tSpawn, 1);
				if (hRoom)
				{
					UnitInitPosition(hReward, hRoom, tSpawn.nX, tSpawn.nY);
					UnitSetCollision(hReward, hRoom, tSpawn.nX, tSpawn.nY);
					AddUnitToRoom(hReward, hRoom);
				}
				else
				{
					nGold = StatsUnitGetValue(hPlayer, STAT_LEVEL) * 1000;
					UnitStatAdd(hPlayer, STAT_GOLD, nGold);
				}
			}
			ITEMSDataSetFlags(hReward, 16777216, 1);
			ITEMSSetNameBuffer(hReward, (const char *)((PLRINFO *)UnitGetPlrInfo(hPlayer)));
			A5Q4RewardTaken(ptGame, hPlayer);
			tPacket.bResult = 6;
			SCmdSendUseItemState(ptClient, (const struct SCMDCOPY7 *)&tPacket);
			return;
		}
		SUnitNpcRefuseReward(ptGame, hPlayer, ptClient, &tPacket, dwItemId);
		return;
	}
	if (dwClassId == 155)
	{
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!StepTestGridBit(pRecord, 6, 0))
			return;
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_2_TOWN, 0);
		QuestsChangedLevel(ptGame, hPlayer, (QUESTLEVELMSG *)hNpc, 40, 1);
		if (WaypointGetLevelIndex(LEVEL_ACT_2_TOWN, (WORD *)&dwWaypoint))
		{
			WORD *pwWaypoints = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];

			WaypointSetField(pwWaypoints, dwWaypoint);
		}
		return;
	}
	if (dwClassId == 175)
	{
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_1_TOWN, 5);
		return;
	}
	if (dwClassId == 210)
	{
		if (dwAction)
			return;
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!StepTestGridBit(pRecord, 14, 0))
			return;
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_3_TOWN, 0);
		QuestsChangedLevel(ptGame, hPlayer, (QUESTLEVELMSG *)hNpc, 75, 40);
		if (WaypointGetLevelIndex(LEVEL_ACT_3_TOWN, (WORD *)&dwWaypoint))
		{
			WORD *pwWaypoints = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];

			WaypointSetField(pwWaypoints, dwWaypoint);
		}
		return;
	}
	if (dwClassId == 264)
	{
		if (dwAction)
			return;
		PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ACT_2_TOWN, 5);
		return;
	}
	if (dwClassId == NPCCLASS_HIRE4)
	{
		if (dwAction)
			return;
		if (!ptGame->fExpansion)
			return;
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!StepTestGridBit(pRecord, 26, 0))
			return;
		PlrMsgWarpToLevel(ptGame, hPlayer, 109, 0);
		QuestsChangedLevel(ptGame, hPlayer, (QUESTLEVELMSG *)hNpc, 109, 103);
		if (WaypointGetLevelIndex(109, (WORD *)&dwWaypoint))
		{
			WORD *pwWaypoints = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];

			WaypointSetField(pwWaypoints, dwWaypoint);
		}
		return;
	}
	if (dwClassId == 520 && !dwAction)
		PlrMsgWarpToLevel(ptGame, hPlayer, 103, 5);
}

void __fastcall SUnitNpcOpenTrade(GAME *ptGame, UNIT *hPlayer, UNIT *hNPC  , BOOL fFirst, BOOL fOwn)
{
	NPCPROXY *pInv;
	NPCPROXY *pNpc;
	NPCSTATE *ptState;
	NPCPLAYERINV *ptOwn;
	void *hNode;
	void *hNext;
	void *hInventory;
	UNIT *hItem;
	DWORD dwClassId;
	BOOL fFound;
	DWORD dwPlayerId;
	int nIndex;
	int nIndex2;

#line 841
	D2ASSERT(hNPC);
	pInv = SUnitProxyFindNpcOf(ptGame, hNPC, &nIndex);
	pInv->dwTradeOpened = 1;
	pInv->dwUnitId = hNPC->dwId;
	dwClassId = hNPC->dwClassId;
	pNpc = SUnitProxyFindNpcOf(ptGame, hNPC, &nIndex2);
	if (pNpc)
	{
		if (fOwn)
		{
			if (pNpc->dwGambler)
			{
				SUnitProxyAddVisit(ptGame, pNpc, hPlayer)->bOwnStock = 1;
				ptOwn = pNpc->ptPlayerInvs;
				dwPlayerId = hPlayer->dwId;
				fFound = FALSE;
				for (; ptOwn; ptOwn = ptOwn->ptNext)
				{
					if (ptOwn->dwUnitId == dwPlayerId)
						fFound = TRUE;
				}
				if (!fFound)
					SUnitNpcFillGamble(ptGame, hNPC, hPlayer, pNpc);
			}
		}
		else
		{
			ptState = &pNpc->ItemList;
			if (ptState && ptState->bVendor)
			{
				SUnitProxyAddVisit(ptGame, pNpc, hPlayer)->bOwnStock = 0;
				if (!ptState->bStockFilled)
				{
					SUnitNpcFillStock(ptGame, hPlayer, hNPC, ptState);
					ptState->bStockFilled = 1;
				}
				if (!ptState->bHiresDrawn)
				{
					if (dwClassId == NPCCLASS_HIRE1 || dwClassId == NPCCLASS_HIRE5 || dwClassId == NPCCLASS_HIRE2 || dwClassId == NPCCLASS_HIRE3)
						SUnitNpcInitHires(ptGame, dwClassId, pNpc);
					ptState->bHiresDrawn = 1;
				}
			}
		}
	}
	if (hNPC->dwClassId == NPCCLASS_HIRE1 || hNPC->dwClassId == NPCCLASS_HIRE5 || hNPC->dwClassId == NPCCLASS_HIRE2)
		return;
	if (fFirst && !fOwn && pInv)
	{
		ptState = &pInv->ItemList;
		if (ptState->bRenewPending)
		{
			ptState->bRenewPending = 0;
			SUnitProxyResetNpc(ptGame, pInv, hNPC);
			SUnitNpcFillStock(ptGame, hPlayer, hNPC, ptState);
			ptState->bStockFilled = 1;
		}
	}

	UnitSetChanged(hNPC, 1);
	if (!fOwn)
	{
		for (hNode = INVENTORYGetCategoryListHead(SUnitNpcInventory(hNPC)); hNode; hNode = hNext)
		{
			hItem = (UNIT *)INVENTORYNodeGetKeyA(hNode);
			hNext = (void *)INVENTORYNodeGetNext(hNode);
			hItem->dwFlags |= 4;
			if (ITEMSModeHasContents(hItem))
				ITEMSDataSetFlags(hItem, 1, 1);
			INVENTORYAddDeltaNode(hNPC->ptInventory, hItem);
		}
	}
	else
	{
		hInventory = SUnitProxyGetPlayerInventory(ptGame, hPlayer, hNPC);
		if (hInventory)
		{
			for (hNode = INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
			{
				hItem = (UNIT *)INVENTORYNodeGetKeyA(hNode);
				hNext = (void *)INVENTORYNodeGetNext(hNode);
				hItem->dwFlags |= 4;
				if (ITEMSModeHasContents(hItem))
					ITEMSDataSetFlags(hItem, 1, 1);
				INVENTORYAddDeltaNode(hNPC->ptInventory, hItem);
			}
		}
	}
}

void __fastcall SUnitNpcMarkBought(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;
	PLRINFO *pInfo;

	pInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
	if (pInfo->dwBoughtItemId == dwItemId)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
#line 2980
		if (hItem && !ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE))
			ITEMSModeMarkHandItem(ptGame, hPlayer, hItem);
	}
}

static __inline DWORD SUnitNpcUpgradeGamble(GAME *ptGame, DWORD dwRow, int nItemLevel)
{
	ITEMSTXT *ptItemsTxt;
	ITEMSTXT *ptUpgrade;
	D2SEED *ptSeed;
	DWORD dwUltraCode;
	DWORD dwUberRow;
	DWORD dwUltraRow;
	int nChance;

	ptItemsTxt = (ITEMSTXT *)ItemTblsGetItemStats(dwRow);
	if (!ptItemsTxt)
		return dwRow;
	dwUltraCode = ITEMSTXTUP(ptItemsTxt)->ultracode;
	if (ITEMSTXTUP(ptItemsTxt)->ubercode == ITEMCODE_NONE || !ITEMSTXTUP(ptItemsTxt)->ubercode)
		return dwRow;
	ptUpgrade = (ITEMSTXT *)ItemTblsFindItemByCode(ITEMSTXTUP(ptItemsTxt)->ubercode, (int *)&dwUberRow);
	if (!ptUpgrade)
		return dwRow;
	nChance = (nItemLevel - ptUpgrade->level) * 100 / 2 + 1;
	if (nChance <= 0)
		return dwRow;
	ptSeed = SUnitProxyGetSeed(ptGame);
	if ((int)SeedRand(ptSeed, 10000) < nChance)
		return dwUberRow;
	if (ITEMSTXTUP(ptItemsTxt)->ultracode == ITEMCODE_NONE || !ITEMSTXTUP(ptItemsTxt)->ultracode)
		return dwRow;
	ptUpgrade = (ITEMSTXT *)ItemTblsFindItemByCode(dwUltraCode, (int *)&dwUltraRow);
	if (!ptUpgrade)
		return dwRow;
	nChance = (nItemLevel - ptUpgrade->level) * 100 / 4 + 1;
	if (nChance > 0 && (int)SeedRand(ptSeed, 10000) < nChance)
		return dwUltraRow;
	return dwRow;
}

void __fastcall SUnitNpcFillGamble(GAME *ptGame, UNIT *hNpc, UNIT *hPlayer, NPCPROXY *pInv )
{
	NPCGAMBLELIST *ptGamble;
	NPCPLAYERINV *ptOwn;
	D2SEED *ptSeed;
	ITEMSTXT *ptItemStats;
	UNIT *hItem;
	DWORD dwRow;
	int nItems;
	int nLevel;
	int nItemLevel;
	int nQuality;
	int nRoll;

	if (!sgdwItemRin)
		ItemTblsFindItemByCode(544106866, (int *)&sgdwItemRin);
	if (!sgdwItemAmu)
		ItemTblsFindItemByCode(544566625, (int *)&sgdwItemAmu);
	ptGamble = (NPCGAMBLELIST *)ItemTblsGetGambleItems();
	if (!ptGamble)
		return;
	nItems = 0;
#line 3062
	ptOwn = (NPCPLAYERINV *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(NPCPLAYERINV));
	ptOwn->ptInventory = (INVENTORY *)INVENTORYCreate(ptGame->pMemPool, 0, 6, 0, 0);
	ptOwn->dwUnitId = hPlayer->dwId;
	ptOwn->ptNext = pInv->ptPlayerInvs;
	pInv->ptPlayerInvs = ptOwn;
	nLevel = StatsUnitGetValue(hPlayer, STAT_LEVEL);
	ptSeed = SUnitProxyGetSeed(ptGame);
	while (nItems < NPC_GAMBLEITEMS)
	{
		nRoll = (int)SeedRand(ptSeed, 10) + nLevel - 5;
		if (nRoll < 5)
			nItemLevel = 5;
		else
		{
			nItemLevel = nRoll;
			if (nRoll >= 99)
				nItemLevel = 99;
		}
		dwRow = ptGamble->pdwRows[ptGamble->anLevelCount[nItemLevel] ? SeedRand(ptSeed, ptGamble->anLevelCount[nItemLevel]) : 0];
		if (!ptGame->fExpansion)
		{
			ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(dwRow);
#line 3088
			D2ASSERT(ptItemStats);
			if (ptItemStats->wVersion >= 100)
				continue;
		}
		nQuality = 4;
		if (nItems < 2)
		{
			if (nItems == 0)
				dwRow = sgdwItemRin;
			else
				dwRow = sgdwItemAmu;
		}
		if (ptGame->fExpansion)
			dwRow = SUnitNpcUpgradeGamble(ptGame, dwRow, nItemLevel);
		nRoll = (int)SeedRand(ptSeed, 10000);
		if (nRoll > 8500 && nRoll < 9200)
			nQuality = 6;
		hItem = ITEMSCreate(hNpc, dwRow, ptGame, 4, nQuality, 0, 1, nItemLevel, FALSE, 0, 0);
		if (!hItem)
			continue;
		nItems++;
		ITEMSDataSetPage(hItem, 0);
		SUnitNpcRestoreItem(ptGame, hItem, NULL);
		ITEMSDataSetFlags(hItem, 16, 0);
		if (!ITEMSModePlaceCursorItem(ptGame, hNpc, hItem->dwId, (int)UnitGetX(hItem), (int)UnitGetY(hItem), TRUE, FALSE, ptOwn->ptInventory))
		{
			ITEMSFree(ptGame, hItem);
			return;
		}
	}
}

BOOL __fastcall SUnitNpcCureStates(UNIT *hUnit)
{
	STATLIST *ptState;
	BOOL fCured;
	int i;

	fCured = FALSE;
	for (i = 0; i < NPC_STATES; i++)
	{
		if (StatsGetState(hUnit, i) && StatsTestStateSharedListBase(i))
		{
			ptState = (STATLIST *)StatsFindListByState(hUnit, i);
			if (ptState)
			{
				StatsUnitUnlinkList(hUnit, ptState);
				StatsListFree(ptState);
				fCured = TRUE;
			}
		}
	}
	return fCured;
}

void __fastcall SUnitNpcTellThreat(GAME *ptGame, UNIT *hUnit, UNIT *hNpc)
{
	gdwNpcHealerId = hNpc->dwId;
	if (hNpc->dwClassId == 148 || hNpc->dwClassId == 513 || hNpc->dwClassId == 178 || hNpc->dwClassId == 405 || hNpc->dwClassId == 255)
		SUnitNpcHeal(ptGame, hUnit, hNpc);
}

void __fastcall SUnitNpcHeal(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc)
{
	STATLIST *ptState;
	DWORD dwMax;
	BOOL fChanged;

	if (SUnitGetInteractUnit(ptGame, hPlayer) != hNpc)
		return;
	fChanged = FALSE;
	dwMax = StatsUnitCalcMaxHp(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STAT_LIFE) < dwMax)
	{
		StatsUnitSetValue(hPlayer, STAT_LIFE, dwMax);
		PlrMsgStatChanged(hPlayer, STAT_LIFE, (int)dwMax, hPlayer);
		fChanged = TRUE;
	}
	dwMax = StatsUnitCalcMaxMana(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STAT_MANA) < dwMax)
	{
		StatsUnitSetValue(hPlayer, STAT_MANA, dwMax);
		PlrMsgStatChanged(hPlayer, STAT_MANA, (int)dwMax, hPlayer);
		fChanged = TRUE;
	}
	dwMax = StatsUnitCalcMaxStamina(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STAT_STAMINA) < dwMax)
	{
		StatsUnitSetValue(hPlayer, STAT_STAMINA, dwMax);
		PlrMsgStatChanged(hPlayer, STAT_STAMINA, (int)dwMax, hPlayer);
		fChanged = TRUE;
	}
	ptState = (STATLIST *)StatsFindListByState(hPlayer, 2);
	if (ptState)
	{
		StatsUnitUnlinkList(hPlayer, ptState);
		StatsListFree(ptState);
		fChanged = TRUE;
	}
	ptState = (STATLIST *)StatsFindListByState(hPlayer, 1);
	if (ptState)
	{
		StatsUnitUnlinkList(hPlayer, ptState);
		StatsListFree(ptState);
		fChanged = TRUE;
	}
	if (SUnitNpcCureStates(hPlayer))
		fChanged = TRUE;
	PlayerPetsForEach(ptGame, hPlayer, SUnitNpcHealPet, &fChanged);
	if (fChanged == TRUE)
		SUnitSetEvent(hNpc, 10, NULL);
}

void __fastcall SUnitNpcHealPet(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, void *pArg)
{
	STATLIST *ptState;
	int nLife;
	int nMax;

	(void)ptGame;
	(void)hPlayer;
	nLife = StatsUnitGetValue(hPet, STAT_LIFE);
	nMax = StatsUnitCalcMaxHp(hPet);
	if (nLife < nMax)
	{
		StatsUnitSetValue(hPet, STAT_LIFE, nMax);
		*(BYTE *)pArg = 1;
	}
	if (SUnitNpcCureStates(hPet))
		*(BYTE *)pArg = 1;
	ptState = (STATLIST *)StatsFindListByState(hPet, 2);
	if (ptState)
	{
		StatsUnitUnlinkList(hPet, ptState);
		StatsListFree(ptState);
		*(BYTE *)pArg = 1;
	}
	ptState = (STATLIST *)StatsFindListByState(hPet, 1);
	if (ptState)
	{
		StatsUnitUnlinkList(hPet, ptState);
		StatsListFree(ptState);
		*(BYTE *)pArg = 1;
	}
}

void __fastcall SUnitNpcBuyHeal(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId)
{
	UNIT *hNpc;
	UNIT *hInteract;
	BOOL fHurt;
	DWORD dwMax;
	int nPrice;
	int nGold;

	hNpc = SUnitFind(ptGame, UNIT_MONSTER, dwNpcId);
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	if (!hNpc || hInteract != hNpc)
		return;
	fHurt = FALSE;
	dwMax = StatsUnitCalcMaxHp(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STAT_LIFE) != dwMax)
		fHurt = TRUE;
	nPrice = (int)UnitGetCombinedStatDelta(hPlayer);
	if (!nPrice)
		nPrice = 1;
	dwMax = StatsUnitCalcMaxMana(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STAT_MANA) != dwMax)
		fHurt = TRUE;
	dwMax = StatsUnitCalcMaxStamina(hPlayer);
	if ((DWORD)StatsUnitGetValue(hPlayer, STAT_STAMINA) == dwMax && !fHurt)
	{
		NPCSENDRESULT(hPlayer, NPCRESULT_NOHEAL, (DWORD)-1, 0);
		return;
	}
	if (StatsUnitGetValue(hPlayer, STAT_GOLDBANK) + (DWORD)StatsUnitGetValue(hPlayer, STAT_GOLD) >= (DWORD)nPrice)
	{
		if (!SUnitNpcPayGoldI(ptGame, hPlayer, nPrice))
		{
			NPCSENDRESULT(hPlayer, NPCRESULT_REFUSED, (DWORD)-1, 0);
			return;
		}
		SUnitNpcHeal(ptGame, hPlayer, hNpc);
		NPCSENDRESULT(hPlayer, NPCRESULT_HEALED, (DWORD)-1, 0);
	}
	else
		NPCSENDRESULT(hPlayer, NPCRESULT_NOGOLD, (DWORD)-1, 0);
}

void __fastcall SUnitNpcLeave(GAME *ptGame, UNIT *hUnit, UNIT *hNpc)
{
	SUnitResetInteract(hUnit);
	MonsterAIRemoveThreat(ptGame, hUnit, ((MONSTERDATA *)hNpc->uTypeData)->pptThreats);
}

void __fastcall SUnitNpcGiveHire(GAME *ptGame, UNIT *hUnit, DWORD dwNpcClass)
{
	NPCHIREGIVENPACKET tPacket;
	HIRELINGTXT *ptHireStats;
	NPCPROXY *pInv;
	MONPETDESC *ptHires;
	UNIT *hHire;
	int nFirst;
	int nLast;
	int nCount;
	int nHireClass;
	int nId;
	int nIndex;
	int i;

	pInv = SUnitProxyFindNpc(ptGame, dwNpcClass, &nIndex);
	if (!pInv)
		return;
	ptHires = pInv->ptHires;
	if (!ptHires)
		return;
	if (ptGame->fExpansion && PlayerPetsFind(ptGame, hUnit, PETTYPE_HIRELING, 1))
	{
		SUnitNpcRenewHires(ptGame, dwNpcClass, pInv);
		return;
	}
	if (!ptGame->fExpansion && PlayerPetsFind(ptGame, hUnit, PETTYPE_HIRELING, 0))
		return;
	ptHireStats = (HIRELINGTXT *)MonsterTblsFindHirelingBySeller(dwNpcClass, ptGame->bDifficultyLevel, NULL);
#line 3583
	D2ASSERT(ptHireStats);
	nFirst = ptHireStats->wNameFirst;
	nLast = ptHireStats->wNameLast;
	nHireClass = ptHireStats->Class;
	nCount = nLast - nFirst + 1;
	nId = nFirst;
	while (nId <= nLast)
	{
		i = nId - nFirst;
		if (i >= nCount)
			break;
		if (ptHires[i].dwHired == 1)
		{
			nId++;
			continue;
		}
		if (ptHires[i].dwOffered == 1)
		{
			tPacket.bCmd = SCMD_HIREGIVEN;
			tPacket.wKind = 2;
			tPacket.wId = ptHires[i].wHireId;
			ptHires[i].dwHired = 1;
			SCmdSendQuestCommand(SUnitGetClient(hUnit), (const struct SCMDCOPY15 *)&tPacket);
			hHire = MonsterSpawnNear(ptGame, hUnit, nHireClass, 1, 4, 0);
			if (!hHire)
			{
				hHire = MonsterSpawnNear(ptGame, hUnit, nHireClass, 1, 6, 0);
				if (!hHire)
				{
					hHire = MonsterSpawnNear(ptGame, hUnit, nHireClass, 1, 12, 0);
					if (!hHire)
						return;
				}
			}
			MonsterAIPetInit(ptGame, hUnit, hHire, &ptHires[i], FALSE);
			break;
		}
		nId++;
	}
	SUnitNpcRenewHires(ptGame, dwNpcClass, pInv);
}

BOOL __fastcall SUnitNpcCanTakeItem(GAME *ptGame, UNIT *hPlayer, UNIT *hNpc, UNIT *hItem, BOOL fOwn )
{
	NPCPROXY *pInv;
	NPCVISIT *ptVisit;
	NPCPLAYERINV *ptOwn;
	INVLISTNODE *hNode;
	DWORD dwUnitId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv)
	{
		ptVisit = SUnitProxyAddVisit(ptGame, pInv, hPlayer);
		dwUnitId = hPlayer->dwId;
		if (ptVisit && ptVisit->bOwnStock)
		{
			if (fOwn)
				return TRUE;
			for (ptOwn = SUnitProxyFindNpcOf(ptGame, hNpc, (int *)&fOwn)->ptPlayerInvs; ptOwn; ptOwn = ptOwn->ptNext)
			{
				if (ptOwn->dwUnitId == dwUnitId)
				{
					for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(ptOwn->ptInventory); hNode; hNode = (INVLISTNODE *)INVENTORYNodeGetNext(hNode))
					{
						if ((UNIT *)INVENTORYNodeGetKeyA(hNode) == hItem)
							return TRUE;
					}
					return FALSE;
				}
			}
		}
#line 3690
		else if (ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE))
			return TRUE;
		return FALSE;
	}
	return TRUE;
}

