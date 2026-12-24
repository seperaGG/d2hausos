#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\UNIT\\sunitproxy.cpp"
#include "D2Macros.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q4.h"
#include "SUnit.h"
#include "sunitproxy.h"
static void __fastcall SUnitProxyFreeNpc(GAME *ptGame, NPCPROXY *pInv);

#define SUNITPROXY_NUMMONSTERS	575
#define SUNITPROXY_NUMVENDORS	17
#define MAX_NPC_INVENTORY		SUNITPROXY_NUMVENDORS
#define SUNITPROXY_RENEWTICKS	240000
#define MONSTER_MAGIC			4
#define LEVEL_ACT1_TOWN			1
#define LEVEL_ACT2_TOWN			40
#define LEVEL_ACT3_TOWN			75
#define LEVEL_ACT4_TOWN			103
#define LEVEL_ACT5_TOWN			109
#define GAMETYPE_3				3
#define NPCINV_MODE				6

struct NPCTABLEROW
{
	DWORD		dwClassId;
	BYTE		bVendor;
	BYTE		bAct;
	BYTE		field_06;
	BYTE		field_07;
};
typedef struct NPCTABLEROW NPCTABLEROW;

struct NPCLEVELCOUNT
{
	DWORD		dwLevelId;
	int			nCount;
};
typedef struct NPCLEVELCOUNT NPCLEVELCOUNT;

typedef NPCITEMLIST NPCVENDORLISTS[SUNITPROXY_NUMVENDORS];
typedef BYTE NPCVENDORBUILT[SUNITPROXY_NUMVENDORS];

static NPCVENDORBUILT sgabVendorBuilt = { 0 };
static NPCVENDORLISTS sgatVendorLists = { 0 };
DWORD gdwItemCqv = 0;
DWORD gdwItemAqv = 0;

static NPCTABLEROW sgatNpcTable[] =
{
	{ 148, 1, 0, 1, 0 }, { 146, 0, 0, 0, 0 }, { 154, 1, 0, 0, 0 }, { 150, 0, 0, 0, 0 },
	{ 147, 1, 0, 0, 0 }, { 155, 0, 0, 0, 0 }, { 266, 0, 0, 0, 0 }, { 175, 0, 1, 0, 0 },
	{ 176, 0, 1, 0, 0 }, { 177, 1, 1, 1, 0 }, { 178, 1, 1, 0, 0 }, { 202, 1, 1, 0, 0 },
	{ 200, 0, 1, 0, 0 }, { 210, 0, 1, 0, 0 }, { 201, 0, 1, 0, 0 }, { 198, 0, 1, 0, 0 },
	{ 199, 1, 1, 0, 0 }, { 377, 0, 1, 0, 0 }, { 378, 0, 1, 0, 0 }, { 265, 0, 0, 0, 0 },
	{ 244, 0, 1, 0, 0 }, { 245, 0, 2, 0, 0 }, { 251, 0, 2, 0, 0 }, { 252, 1, 2, 0, 0 },
	{ 253, 1, 2, 0, 0 }, { 254, 1, 2, 0, 0 }, { 255, 1, 2, 1, 0 }, { 264, 0, 2, 0, 0 },
	{ 246, 0, 3, 0, 0 }, { 406, 0, 3, 0, 0 }, { 367, 0, 3, 0, 0 }, { 408, 0, 3, 0, 0 },
	{ 257, 1, 3, 1, 0 }, { 405, 1, 3, 1, 0 }, { 297, 0, 2, 0, 0 }, { 331, 0, 1, 0, 0 },
	{ 513, 1, 4, 1, 0 }, { 512, 1, 4, 0, 0 }, { 511, 1, 4, 0, 0 }, { 514, 1, 4, 0, 0 },
	{ 515, 0, 4, 0, 0 }, { 521, 0, 4, 0, 0 }, { 520, 0, 4, 0, 0 },
};
static int sgnNpcTable = sizeof(sgatNpcTable) / sizeof(sgatNpcTable[0]);

static void SUnitProxyFreeItems(GAME *ptGame, INVENTORY *hInventory)
{
	INVLISTNODE *hNode;
	INVLISTNODE *hNext;
	UNIT *hItem;

	for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(hNode);
		hNext = (INVLISTNODE *)INVENTORYNodeGetNext(hNode);
#line 455
		D2ASSERT(hItem);
		INVENTORYNodeGetCategory(hNode);
		SUnitFree(ptGame, hItem);
	}
}

NPCPROXY *__fastcall SUnitProxyFindNpc(GAME *ptGame, DWORD mc  , int *pnIndex )
{
	NPCPROXY *ptNpcs;

	ptNpcs = ptGame->ptProxy->ptNpcs;
	for (*pnIndex = 0; *pnIndex < MAX_NPC; (*pnIndex)++)
	{
		if (ptNpcs[*pnIndex].dwClassId == mc)
			return &ptNpcs[*pnIndex];
	}
#line 114
	D2ASSERT(mc != 0);
	return NULL;
}

NPCPROXY *__fastcall SUnitProxyFindNpcOf(GAME *ptGame, UNIT *hNpc, int *pnIndex )
{
	return SUnitProxyFindNpc(ptGame, hNpc->dwClassId, pnIndex);
}

void __fastcall SUnitProxyGiveItem(UNIT *hNpc, GAME *ptGame  , UNIT *hItem, DWORD dwArg)
{
	NPCORDER *ptOrder;
	NPCPROXY *pInv;
	int nIndex;

#line 133
	ptOrder = (NPCORDER *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(NPCORDER));
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (pInv)
	{
		ptOrder->ptNext = pInv->ptOrders;
		pInv->ptOrders = ptOrder;
		ptOrder->dwHoldsItem = 1;
		ptOrder->field_00 = (DWORD)hItem;
		ptOrder->field_08 = dwArg;
	}
	else
		ITEMSFree(ptGame, hItem);
}

static void __fastcall SUnitProxyCopyItemList(GAME *ptGame, NPCITEMLIST *ptList, ITEMSTATSDATATBLDESC *ptDesc, int Offset);

#define SUNITPROXY_STOCK(n) ((NPCITEMLIST *)&ptNpcs[n].ItemList.pItemStats)

static void __fastcall SUnitProxyCopyItemList(GAME *ptGame, NPCITEMLIST *ptList, ITEMSTATSDATATBLDESC *ptDesc, int Offset)
{
#line 164
	D2ASSERT(Offset < MAX_NPC_INVENTORY);
	ptList->nItemStats = sgatVendorLists[Offset].nItemStats;
#line 168
	ptList->pItemStats = (NPCITEMSTAT *)D2ALLOCPOOL(ptGame->pMemPool, sgatVendorLists[Offset].nItemStats * sizeof(NPCITEMSTAT));
	memcpy(ptList->pItemStats, sgatVendorLists[Offset].pItemStats, sgatVendorLists[Offset].nItemStats * sizeof(NPCITEMSTAT));
	ptList->nPermItems = sgatVendorLists[Offset].nPermItems;
#line 171
	ptList->pnPermItems = (int *)D2ALLOCPOOL(ptGame->pMemPool, sgatVendorLists[Offset].nPermItems * sizeof(int));
	memcpy(ptList->pnPermItems, sgatVendorLists[Offset].pnPermItems, sgatVendorLists[Offset].nPermItems * sizeof(int));
}

void __fastcall SUnitProxyAlloc(GAME *ptGame  )
{
	SUNITPROXY *ptProxy;
	NPCPROXY *ptNpcs;
	ITEMSTATSDATATBLDESC *ptDesc;
	DWORD *pdw;
	int nIndex;
	int mc;
	BOOL bFound;
	int i;

#line 183
	ptNpcs = (NPCPROXY *)D2ALLOCPOOL(ptGame->pMemPool, MAX_NPC * sizeof(NPCPROXY));
	pdw = (DWORD *)ptNpcs;
	for (i = 0; i < MAX_NPC * (int)sizeof(NPCPROXY) / 4; i++)
		pdw[i] = 0;
#line 185
	ptProxy = (SUNITPROXY *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(SUNITPROXY));
	ptProxy->ptNpcs = NULL;
	ptProxy->nNpcs = 0;
	ptProxy->field_10 = 0;
	SeedInit(&ptProxy->tSeed);
	SeedSet(&ptProxy->tSeed, SeedInvent(0));
	if (!gdwItemCqv)
		ItemTblsFindItemByCode(544633187, (int *)&gdwItemCqv);
	if (!gdwItemAqv)
		ItemTblsFindItemByCode(544633185, (int *)&gdwItemAqv);
	ptDesc = (ITEMSTATSDATATBLDESC *)ItemTblsGetItemStatsDesc();
	nIndex = 0;
	for (mc = 0; mc < SUNITPROXY_NUMMONSTERS; mc++)
	{
		if (!((MONSTATSTXT *)MonsterTblsGetStats(mc))->bInteract)
			continue;
		ptNpcs[nIndex].dwClassId = (DWORD)mc;
		ptNpcs[nIndex].dwTradeOpened = 0;
		ptProxy->field_10++;
		ptNpcs[nIndex].ptOrders = NULL;
		ptNpcs[nIndex].ItemList.bStockFilled = 0;
		ptNpcs[nIndex].ItemList.bHiresDrawn = 0;
		ptNpcs[nIndex].ItemList.dwTick = 0;
		ptNpcs[nIndex].ItemList.bVendor = 0;
		ptNpcs[nIndex].ptInventory = (INVENTORY *)INVENTORYCreate(ptGame->pMemPool, 0, NPCINV_MODE, 0, 0);
		ptNpcs[nIndex].ptVisits = NULL;
		ptNpcs[nIndex].ptPlayerInvs = NULL;
		ptNpcs[nIndex].dwGambler = 0;
#line 231
		D2ASSERT(nIndex < MAX_NPC);
		ptProxy->nNpcs++;
		bFound = FALSE;
		for (i = 0; i < sgnNpcTable && !bFound; )
		{
			if (sgatNpcTable[i].dwClassId == (DWORD)mc)
				bFound = TRUE;
			else
				i++;
		}
		if (bFound == TRUE)
		{
			ptNpcs[nIndex].ItemList.bAct = sgatNpcTable[i].bAct;
			ptNpcs[nIndex].ItemList.bVendor = sgatNpcTable[i].bVendor;
			ptNpcs[nIndex].ItemList.field_04 = 0;
			ptNpcs[nIndex].ItemList.field_05 = 0;
			ptNpcs[nIndex].ItemList.field_06 = sgatNpcTable[i].field_06;
			ptNpcs[nIndex].ItemList.bRenewPending = 0;
			if (ptNpcs[nIndex].ItemList.bVendor == 1)
			{
				switch ((int)ptNpcs[nIndex].dwClassId)
				{
				case 257:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 12);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 405:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 13);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 254:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 7);
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 253:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 6);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 255:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 8);
					break;
				case 154:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 2);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 178:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 3);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 252:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 10);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 148:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 0);
					break;
				case 177:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 5);
					break;
				case 202:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 4);
					break;
				case 147:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 1);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 199:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 9);
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 511:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 15);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					break;
				case 512:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 16);
					ptNpcs[nIndex].ItemList.field_04 = 1;
					ptNpcs[nIndex].ItemList.field_05 = 1;
					ptNpcs[nIndex].dwGambler = 1;
					break;
				case 513:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 14);
					break;
				case 514:
					SUnitProxyCopyItemList(ptGame, SUNITPROXY_STOCK(nIndex), ptDesc, 15);
					ptNpcs[nIndex].dwGambler = 1;
					break;
				}
			}
			else
			{
				ptNpcs[nIndex].ItemList.pItemStats = NULL;
				ptNpcs[nIndex].ItemList.pnPermItems = NULL;
			}
		}
		nIndex++;
	}
	ptProxy->ptNpcs = ptNpcs;
	ptGame->ptProxy = ptProxy;
}

static void __fastcall SUnitProxyFreeNpc(GAME *ptGame  , NPCPROXY *pInv )
{
	NPCPLAYERINV *ptPlayerInv;
	NPCPLAYERINV *ptPlayerNext;
	NPCORDER *ptOrder;
	NPCORDER *ptOrderNext;

	if (pInv->dwGambler)
	{
		for (ptPlayerInv = pInv->ptPlayerInvs; ptPlayerInv; ptPlayerInv = ptPlayerNext)
		{
			ptPlayerNext = ptPlayerInv->ptNext;
			if (ptPlayerInv->ptInventory)
			{
				SUnitProxyFreeItems(ptGame, ptPlayerInv->ptInventory);
				INVENTORYDestroy(ptPlayerInv->ptInventory);
				ptPlayerInv->ptInventory = NULL;
			}
#line 487
			D2FREEPOOL(ptGame->pMemPool, ptPlayerInv);
		}
		pInv->ptPlayerInvs = NULL;
	}
	if (pInv->ptInventory)
		SUnitProxyFreeItems(ptGame, pInv->ptInventory);
	INVENTORYDestroy(pInv->ptInventory);
	pInv->ptInventory = NULL;
	for (ptOrder = pInv->ptOrders; ptOrder; ptOrder = ptOrderNext)
	{
		ptOrderNext = ptOrder->ptNext;
		if (ptOrder->dwHoldsItem == 1 && ptOrder->field_00)
			ITEMSFree(ptGame, (UNIT *)ptOrder->field_00);
#line 517
		D2FREEPOOL(ptGame->pMemPool, ptOrder);
	}
	pInv->ptOrders = NULL;
}

void __fastcall SUnitProxyFree(GAME *ptGame  )
{
	SUNITPROXY *ptProxy;
	NPCPROXY *pInv;
	NPCVISIT *ptVisit;
	NPCVISIT *ptNext;
	int i;

	ptProxy = ptGame->ptProxy;
	pInv = ptProxy->ptNpcs;
	for (i = 0; i < ptProxy->nNpcs; i++)
	{
		if (pInv[i].ptVisits)
		{
			for (ptVisit = pInv[i].ptVisits; ptVisit; ptVisit = ptNext)
			{
				ptNext = ptVisit->ptNext;
#line 543
				D2FREEPOOL(ptGame->pMemPool, ptVisit);
			}
			pInv[i].ptVisits = NULL;
		}
		SUnitProxyFreeNpc(ptGame, &pInv[i]);
		if (pInv[i].ItemList.pItemStats)
		{
#line 552
			D2FREEPOOL(ptGame->pMemPool, pInv[i].ItemList.pItemStats);
			pInv[i].ItemList.pItemStats = NULL;
		}
		if (pInv[i].ItemList.pnPermItems)
		{
#line 557
			D2FREEPOOL(ptGame->pMemPool, pInv[i].ItemList.pnPermItems);
			pInv[i].ItemList.pnPermItems = NULL;
		}
		if (pInv[i].ptHires)
		{
#line 568
			D2FREEPOOL(ptGame->pMemPool, pInv[i].ptHires);
			pInv[i].ptHires = NULL;
		}
		pInv[i].ptOrders = NULL;
	}
#line 579
	D2FREEPOOL(ptGame->pMemPool, ptProxy->ptNpcs);
#line 580
	D2FREEPOOL(ptGame->pMemPool, ptProxy);
	ptGame->ptProxy = NULL;
}

extern void SUnitProxyQueueOrder(GAME *ptGame, NPCPROXY *pInv, DWORD dwValue, DWORD dwArg8, DWORD dwArg4);
__inline void SUnitProxyQueueOrder(GAME *ptGame, NPCPROXY *pInv, DWORD dwValue, DWORD dwArg8, DWORD dwArg4)
{
	NPCORDER *ptOrder;

#line 612
	ptOrder = (NPCORDER *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(NPCORDER));
	ptOrder->ptNext = pInv->ptOrders;
	ptOrder->dwHoldsItem = 0;
	ptOrder->field_00 = dwValue;
	ptOrder->field_08 = dwArg8;
	ptOrder->field_04 = dwArg4;
	pInv->ptOrders = ptOrder;
}

void __fastcall SUnitProxyChangeLevel(GAME *ptGame  , UNIT *hUnit, DWORD dwLevelOld, DWORD dwLevelNew)
{
	NPCLEVELCOUNT tCount;

	tCount.dwLevelId = dwLevelOld;
	tCount.nCount = 0;
	switch (dwLevelOld)
	{
	case LEVEL_ACT1_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 0, tCount.nCount == 0);
		break;
	case LEVEL_ACT2_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 1, tCount.nCount == 0);
		break;
	case LEVEL_ACT3_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 2, tCount.nCount == 0);
		break;
	case LEVEL_ACT4_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 3, tCount.nCount == 0);
		break;
	case LEVEL_ACT5_TOWN:
		SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
		SUnitProxyRenew(ptGame, hUnit, 4, tCount.nCount == 0);
		break;
	}
	switch (dwLevelNew)
	{
	case LEVEL_ACT1_TOWN:
		QuestsSendIntroduced(ptGame, hUnit, 0);
		break;
	case LEVEL_ACT2_TOWN:
		QuestsSendIntroduced(ptGame, hUnit, 1);
		A1Q4EnteredLevel(ptGame, hUnit);
		break;
	case LEVEL_ACT3_TOWN:
		QuestsSendIntroduced(ptGame, hUnit, 2);
		break;
	case LEVEL_ACT5_TOWN:
		QuestsSendIntroduced(ptGame, hUnit, 4);
		break;
	}
}

static __inline void *SUnitProxyResetI(GAME *ptGame, NPCPROXY *pInv)
{
	SUnitProxyFreeNpc(ptGame, pInv);
	pInv->ItemList.bStockFilled = 0;
	pInv->ItemList.dwTick = 0;
	pInv->ptInventory = (INVENTORY *)INVENTORYCreate(ptGame->pMemPool, 0, NPCINV_MODE, 0, 0);
	return pInv->ptInventory;
}

void __fastcall SUnitProxyRenew(GAME *ptGame  , UNIT *hUnit, BYTE bAct, BOOL bEmpty)
{
	SUNITPROXY *ptProxy;
	NPCPROXY *pInv;
	NPCSTATE *ptState;
	UNIT *hNpc;
	DWORD dwTick;
	int i;

	ptProxy = ptGame->ptProxy;
	pInv = ptProxy->ptNpcs;
	i = 0;
	dwTick = GetTickCount();
	for (; i < ptProxy->nNpcs; i++)
	{
		ptState = &pInv[i].ItemList;
		if (!ptState || ptState->bAct != bAct || ptState->bVendor != 1 || pInv[i].dwTradeOpened != 1)
			continue;
		if (ptState->bStockFilled != 1)
			continue;
		if (bEmpty)
		{
			hNpc = SUnitFind(ptGame, UNIT_MONSTER, pInv[i].dwUnitId);
			if (hNpc && hNpc->dwClassId == pInv[i].dwClassId)
			{
				if (!MonsterAICountThreats(((MONSTERDATA *)hNpc->uTypeData)->pptThreats))
				{
					hNpc->ptInventory = (INVENTORY *)SUnitProxyResetI(ptGame, &pInv[i]);
				}
				else
					ptState->bRenewPending = 1;
			}
			else
			{
				SUnitProxyResetI(ptGame, &pInv[i]);
			}
		}
		else if (dwTick > ptState->dwTick + SUNITPROXY_RENEWTICKS)
		{
			ptState->bRenewPending = 1;
			ptState->dwTick = dwTick;
		}
	}
}

void __fastcall SUnitProxyCountInLevel(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (hRoom && ((NPCLEVELCOUNT *)pArg)->dwLevelId == DungeonRoomGetLevelId(hRoom))
		((NPCLEVELCOUNT *)pArg)->nCount++;
}

void __fastcall SUnitProxyPlayerLeft(GAME *ptGame  , UNIT *hUnit)
{
	NPCLEVELCOUNT tCount;
	GAMEROOM *hRoom;
	BYTE bAct;

	if (ptGame->bGameType == GAMETYPE_3)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	tCount.dwLevelId = DungeonRoomGetLevelId(hRoom);
	tCount.nCount = 0;
	switch (tCount.dwLevelId)
	{
	case LEVEL_ACT1_TOWN:
		bAct = 0;
		break;
	case LEVEL_ACT2_TOWN:
		bAct = 1;
		break;
	case LEVEL_ACT3_TOWN:
		bAct = 2;
		break;
	case LEVEL_ACT4_TOWN:
		bAct = 3;
		break;
	default:
		return;
	}
	SUnitForEachPlayer(ptGame, SUnitProxyCountInLevel, &tCount);
	SUnitProxyRenew(ptGame, hUnit, bAct, --tCount.nCount == 0);
}

void __fastcall SUnitProxyLevelUp(GAME *ptGame  , UNIT *hUnit, int nLevel)
{
	SUNITPROXY *ptProxy;
	NPCPROXY *pInv;
	NPCSTATE *ptState;
	int i;

	i = 0;
	ptProxy = ptGame->ptProxy;
	pInv = ptProxy->ptNpcs;
	GetTickCount();
	for (; i < ptProxy->nNpcs; i++)
	{
		ptState = &pInv[i].ItemList;
		if (ptState->bVendor == 1 && ptState->bStockFilled == 1 && pInv[i].dwTradeOpened == 1)
		{
			SUnitProxyQueueOrder(ptGame, &pInv[i], (DWORD)nLevel, 1, 4);
		}
	}
}

void *__fastcall SUnitProxyGetInventory(GAME *ptGame  , DWORD dwClassId )
{
	int nIndex;

	return SUnitProxyFindNpc(ptGame, dwClassId, &nIndex)->ptInventory;
}

D2SEED *__fastcall SUnitProxyGetSeed(GAME *ptGame  )
{
	return &ptGame->ptProxy->tSeed;
}

void __fastcall SUnitProxyRemovePlayer(GAME *ptGame  , UNIT *hPlayer , UNIT *hNpc)
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptPlayerInv;
	NPCPLAYERINV *ptPrevInv;
	NPCVISIT *ptVisit;
	NPCVISIT *ptPrevVisit;
	DWORD dwUnitId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (!pInv)
		return;
	dwUnitId = hPlayer->dwId;
	if (pInv->dwGambler)
	{
		ptPrevInv = NULL;
		for (ptPlayerInv = pInv->ptPlayerInvs; ptPlayerInv; ptPrevInv = ptPlayerInv, ptPlayerInv = ptPlayerInv->ptNext)
		{
			if (ptPlayerInv->dwUnitId == dwUnitId)
			{
				if (ptPrevInv)
					ptPrevInv->ptNext = ptPlayerInv->ptNext;
				else
					pInv->ptPlayerInvs = ptPlayerInv->ptNext;
				if (ptPlayerInv->ptInventory)
				{
					SUnitProxyFreeItems(ptGame, ptPlayerInv->ptInventory);
					INVENTORYDestroy(ptPlayerInv->ptInventory);
					ptPlayerInv->ptInventory = NULL;
				}
#line 1168
				D2FREEPOOL(ptGame->pMemPool, ptPlayerInv);
				break;
			}
		}
	}
	if (!pInv->ptVisits)
		return;
	ptPrevVisit = NULL;
	for (ptVisit = pInv->ptVisits; ptVisit; ptPrevVisit = ptVisit, ptVisit = ptVisit->ptNext)
	{
		if (ptVisit->dwUnitId == dwUnitId)
		{
			if (ptPrevVisit)
				ptPrevVisit->ptNext = ptVisit->ptNext;
			else
				pInv->ptVisits = ptVisit->ptNext;
#line 1192
			D2FREEPOOL(ptGame->pMemPool, ptVisit);
			return;
		}
	}
}

void __fastcall SUnitProxySendItems(GAME *ptGame  , UNIT *hNpc, UNIT *hPlayer, CLIENT *ptClient)
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptPlayerInv;
	DWORD dwUnitId;
	int nIndex;

	INVENTORYModeSendItems(ptGame, hNpc, ptClient, NULL);
	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (!pInv || !pInv->dwGambler)
		return;
	dwUnitId = hPlayer->dwId;
	ptPlayerInv = pInv->ptPlayerInvs;
	for (; ptPlayerInv; ptPlayerInv = ptPlayerInv->ptNext)
	{
		if (ptPlayerInv->dwUnitId == dwUnitId)
		{
			if (ptPlayerInv->ptInventory)
				INVENTORYModeSendItems(ptGame, hNpc, ptClient, ptPlayerInv->ptInventory);
			return;
		}
	}
}

void *__fastcall SUnitProxyGetPlayerInventory(GAME *ptGame  , UNIT *hPlayer , UNIT *hNpc)
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptPlayerInv;
	DWORD dwUnitId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	if (!pInv || !pInv->dwGambler)
		return NULL;
	ptPlayerInv = pInv->ptPlayerInvs;
	dwUnitId = hPlayer->dwId;
	for (; ptPlayerInv; ptPlayerInv = ptPlayerInv->ptNext)
	{
		if (ptPlayerInv->dwUnitId == dwUnitId)
			return ptPlayerInv->ptInventory;
	}
	return NULL;
}

NPCVISIT *__fastcall SUnitProxyAddVisit(GAME *ptGame  , NPCPROXY *pInv , UNIT *hPlayer)
{
	NPCVISIT *ptVisit;
	DWORD dwUnitId;

	dwUnitId = hPlayer->dwId;
	for (ptVisit = pInv->ptVisits; ptVisit; ptVisit = ptVisit->ptNext)
	{
		if (ptVisit->dwUnitId == dwUnitId)
			return ptVisit;
	}
#line 1262
	ptVisit = (NPCVISIT *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(NPCVISIT));
	ptVisit->dwUnitId = dwUnitId;
	ptVisit->ptNext = pInv->ptVisits;
	pInv->ptVisits = ptVisit;
	return ptVisit;
}

void __fastcall SUnitProxyResetNpc(GAME *ptGame  , NPCPROXY *pInv , UNIT *hNpc)
{
	SUnitProxyFreeNpc(ptGame, pInv);
	pInv->ItemList.bStockFilled = 0;
	pInv->ItemList.dwTick = 0;
	pInv->ptInventory = (INVENTORY *)INVENTORYCreate(ptGame->pMemPool, 0, NPCINV_MODE, 0, 0);
	if (hNpc)
		hNpc->ptInventory = pInv->ptInventory;
}

void __fastcall SUnitProxyInit(void)
{
	int mc;

	for (mc = 0; mc < SUNITPROXY_NUMMONSTERS; mc++)
	{
		if (!((MONSTATSTXT *)MonsterTblsGetStats(mc))->bInteract)
			continue;
		switch (mc)
		{
		case 154:	SUnitProxyBuildVendor(2);	break;
		case 178:	SUnitProxyBuildVendor(3);	break;
		case 252:	SUnitProxyBuildVendor(10);	break;
		case 148:	SUnitProxyBuildVendor(0);	break;
		case 177:	SUnitProxyBuildVendor(5);	break;
		case 202:	SUnitProxyBuildVendor(4);	break;
		case 147:	SUnitProxyBuildVendor(1);	break;
		case 199:	SUnitProxyBuildVendor(9);	break;
		case 253:	SUnitProxyBuildVendor(6);	break;
		case 257:	SUnitProxyBuildVendor(12);	break;
		case 405:	SUnitProxyBuildVendor(13);	break;
		case 254:	SUnitProxyBuildVendor(7);	break;
		case 255:	SUnitProxyBuildVendor(8);	break;
		case 511:	SUnitProxyBuildVendor(15);	break;
		case 514:	SUnitProxyBuildVendor(16);	break;
		case 513:	SUnitProxyBuildVendor(14);	break;
		case 512:	SUnitProxyBuildVendor(16);	break;
		}
	}
}

void __fastcall SUnitProxyBuildVendor(int nVendor)
{
	ITEMSTATSDATATBLDESC *ptDesc;
	int nCount;
	int nPerm;
	int i;

	ptDesc = (ITEMSTATSDATATBLDESC *)ItemTblsGetItemStatsDesc();
	if (sgabVendorBuilt[nVendor])
		return;
	sgabVendorBuilt[nVendor] = 1;
	nCount = 0;
	nPerm = 0;
	for (i = 0; i < ptDesc->nSize; i++)
	{
		if (!ptDesc->ptItemStats[i].spawnable || (!ptDesc->ptItemStats[i].Max[nVendor] && !ptDesc->ptItemStats[i].MagicMax[nVendor]))
			continue;
		if (!ptDesc->ptItemStats[i].PermStoreItem)
			nCount++;
		else
			nPerm++;
	}
#line 1316
	sgatVendorLists[nVendor].pItemStats = (NPCITEMSTAT *)D2ALLOCPOOL(NULL, nCount * sizeof(NPCITEMSTAT));
	memset(sgatVendorLists[nVendor].pItemStats, 0, nCount * sizeof(NPCITEMSTAT));
	sgatVendorLists[nVendor].nItemStats = nCount;
#line 1321
	sgatVendorLists[nVendor].pnPermItems = (int *)D2ALLOCPOOL(NULL, nPerm * sizeof(int));
	memset(sgatVendorLists[nVendor].pnPermItems, 0, nPerm * sizeof(int));
	sgatVendorLists[nVendor].nPermItems = nPerm;
	nCount = 0;
	nPerm = 0;
	for (i = 0; i < ptDesc->nSize; i++)
	{
		if (!ptDesc->ptItemStats[i].spawnable || (!ptDesc->ptItemStats[i].Max[nVendor] && !ptDesc->ptItemStats[i].MagicMax[nVendor]))
			continue;
		if (!ptDesc->ptItemStats[i].PermStoreItem)
		{
			sgatVendorLists[nVendor].pItemStats[nCount].Min = ptDesc->ptItemStats[i].Min[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].Max = ptDesc->ptItemStats[i].Max[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].MagicMin = ptDesc->ptItemStats[i].MagicMin[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].MagicMax = ptDesc->ptItemStats[i].MagicMax[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].MagicLvl = ptDesc->ptItemStats[i].MagicLvl[nVendor];
			sgatVendorLists[nVendor].pItemStats[nCount].dwClassId = ptDesc->ptItemStats[i].code;
			nCount++;
		}
		else
			sgatVendorLists[nVendor].pnPermItems[nPerm++] = ptDesc->ptItemStats[i].code;
	}
}

void __fastcall SUnitProxyFreeVendors(void)
{
	int i;

	for (i = 0; i < SUNITPROXY_NUMVENDORS; i++)
	{
		if (sgabVendorBuilt[i] == 1)
		{
			sgabVendorBuilt[i] = 0;
			if (sgatVendorLists[i].pItemStats)
			{
#line 1439
				D2FREEPOOL(NULL, sgatVendorLists[i].pItemStats);
				sgatVendorLists[i].pItemStats = NULL;
			}
			if (sgatVendorLists[i].pnPermItems)
			{
#line 1444
				D2FREEPOOL(NULL, sgatVendorLists[i].pnPermItems);
				sgatVendorLists[i].pnPermItems = NULL;
			}
		}
	}
}

void __fastcall SUnitProxyRemovePlayerInv(GAME *ptGame, UNIT *hNpc, UNIT *hPlayer)
{
	NPCPROXY *pInv;
	NPCPLAYERINV *ptPlayerInv;
	NPCPLAYERINV *ptPrevInv;
	DWORD dwUnitId;
	int nIndex;

	pInv = SUnitProxyFindNpcOf(ptGame, hNpc, &nIndex);
	dwUnitId = hPlayer->dwId;
	if (!pInv || !pInv->dwGambler)
		return;
	ptPrevInv = NULL;
	for (ptPlayerInv = pInv->ptPlayerInvs; ptPlayerInv; ptPrevInv = ptPlayerInv, ptPlayerInv = ptPlayerInv->ptNext)
	{
		if (ptPlayerInv->dwUnitId == dwUnitId)
		{
			if (ptPrevInv)
				ptPrevInv->ptNext = ptPlayerInv->ptNext;
			else
				pInv->ptPlayerInvs = ptPlayerInv->ptNext;
			if (ptPlayerInv->ptInventory)
			{
				SUnitProxyFreeItems(ptGame, ptPlayerInv->ptInventory);
				INVENTORYDestroy(ptPlayerInv->ptInventory);
				ptPlayerInv->ptInventory = NULL;
			}
#line 1490
			D2FREEPOOL(ptGame->pMemPool, ptPlayerInv);
			break;
		}
	}
}
