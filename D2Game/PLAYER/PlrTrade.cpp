#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Player\\PlrTrade.cpp"
#include <windows.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../OBJECTS/ObjMode.h"
#include "../QUESTS/a1q4.h"
#include "../QUESTS/a2q3.h"
#include "../QUESTS/a2q4.h"
#include "../QUESTS/a3q3.h"
#include "Player.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../QUESTS/a4q3.h"
#include "../UNIT/SUnit.h"
#include "UnitStat.h"

#define UNIT_PLAYER			0
#define UNIT_OBJECT			2
#define UNIT_ITEM			4
#define STAT_GOLD			14
#define STAT_GOLDBANK		15
#define STAT_QUANTITY		70
#define INVPAGE_TRADE		2
#define INVPAGE_CUBE		3
#define TRADE_DATA_SIZE		8192

#pragma pack(push, 1)
struct PLRTRADEOPENPACKET
{
 	BYTE		bCmd;
 	char		szName[16];
 	DWORD		dwUnitId;
};
#pragma pack(pop)

CLIENT * __fastcall ClientGetNext(CLIENT *ptClient);
void __fastcall SCmdSendSystemMsg(CLIENT *ptClient, const SCMDSYSTEMMSG *pSystemMsg);
void __fastcall SCmdSendTradeEvent(CLIENT *ptClient, BYTE bValue);
void __fastcall SCmdSendTradeName(CLIENT *ptClient, const void *pPacket);
void __fastcall SCmdSendTradeGold(CLIENT *ptClient, DWORD dwGold, BYTE bOwnOffer);
int __fastcall PlrSaveReadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead);
void __fastcall ITEMSModeResetScrollSkill(UNIT *hUnit, UNIT *hItem);

struct CUBEMAINTXT
{
 	BYTE		enabled;
 	BYTE		min_difficulty;
 	BYTE		start_day;
 	BYTE		stop_day;
 	BYTE		day_of_week;
 	BYTE		playerclass;
 	BYTE		numinputs;
 	BYTE		expansion;
 	BYTE		require[6];
 	BYTE		unobserved_0e[2];
 	DWORD		code[6];
 	BYTE		number_of[6];
 	BYTE		modifier[6];
 	BYTE		param1[6];
 	BYTE		param2[6];
 	BYTE		sockets[6];
 	BYTE		gem[6][6];
 	BYTE		function;
 	BYTE		product[2];
 	BYTE		unobserved_6d[3];
 	DWORD		product_code[2];
 	BYTE		uses[2];
 	BYTE		mods[2];
 	UNIT		*ahItem[2];
 	BYTE		fixedlevel[2];
 	BYTE		playerlevel_pct[2];
 	BYTE		itemlevel_pct[2];
 	BYTE		pmod1[2];
 	BYTE		pmod2[2];
 	BYTE		psockets[2];
 	int			anItemLevel[2];
 	int			mod[2][5];
 	int			modchance[2][5];
 	int			modparam[2][5];
 	int			modmin[2][5];
 	int			modmax[2][5];
};
typedef struct CUBEMAINTXT CUBEMAINTXT;

struct CUBEPROPERTY
{
 	int			nMod;
 	int			nParam;
 	int			nMin;
 	int			nMax;
};
typedef struct CUBEPROPERTY CUBEPROPERTY;

struct CUBEDATE
{
 	int			nDayOfWeek;
 	int			nMonth;
 	int			nDay;
 	int			nYear;
};
typedef struct CUBEDATE CUBEDATE;

typedef BOOL (__fastcall *PFNCUBEFUNCTION)(GAME *ptGame, UNIT *hUnit);

BOOL __fastcall PlrTradeCubeCowPortal(GAME *ptGame, UNIT *hUnit);

static PFNCUBEFUNCTION sgapfnCubeFunctions[2] = { NULL, PlrTradeCubeCowPortal };
static int sganCubeMonthDays[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
static int sganCubeTimes[4] = { 365, 60, 3600, 86400 };
static BOOL sgfCubeAllRecipes = FALSE;

int __fastcall PlrSaveOperateStash(OBJOPERATE *pObjectParam)
{
	DUNGEONROOM *hRoom;

	if (pObjectParam->dwClassId == 267)
	{
		hRoom = (DUNGEONROOM *)UnitGetPathRoom(pObjectParam->hPlayer);
		if (hRoom)
			if (DungeonRoomIsTown(hRoom))
			{
				hRoom = (DUNGEONROOM *)UnitGetPathRoom(pObjectParam->hObject);
				if (hRoom)
					if (DungeonRoomIsTown(hRoom))
					{
						SUnitSetInteract(pObjectParam->hPlayer, 2, pObjectParam->hObject->dwId);
						SCmdSendTradeEvent(SUnitGetClient(pObjectParam->hPlayer), 16);
						ITEMSModeResetBookSkills(pObjectParam->ptGame, pObjectParam->hPlayer);
					}
			}
	}
	return 0;
}

BOOL __fastcall PlrTradeCubeCowPortal(GAME *ptGame, UNIT *hUnit)
{
	return A1Q4CastAtSpot(ptGame, hUnit);
}

static __inline int PlrTradeRemoveCubeItems(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	void *ptInventory;
	void *ptNode, *ptNext;
	UNIT *hItem;
	DWORD dwFlags;
	int nRemoved;

	nRemoved = 0;
	ptInventory = hUnit->ptInventory;
	for (ptNode = INVENTORYGetCategoryListHead(ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) == INVPAGE_CUBE)
		{
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, TRUE);
			ITEMSDataSetPreviousPage(hItem, INVPAGE_CUBE);
			SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
			ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
			nRemoved++;
		}
	}
	return nRemoved;
}

UNIT *__stdcall PlrTradeCubeCreate(GAME *ptGame, UNIT *hUnit, CUBEMAINTXT *ptRecipe)
{
	CUBEPROPERTY tProperty;
	UNIT *ahItem[2];
	CLIENT *ptClient;
	ITEMSTXT *ptItem;
	ITEMSTXT *ptItemStats;
	UNIT *hItem;
	BOOL fDone, bAdded;
	int nClassId, nQuality, nLevel;
	int nSockets;
	int i, j;

	fDone = FALSE;
	if (ptRecipe->function && sgapfnCubeFunctions[ptRecipe->function])
		fDone = sgapfnCubeFunctions[ptRecipe->function](ptGame, hUnit);
	for (i = 0; i < 2; i++)
	{
		ahItem[i] = NULL;
		nClassId = -1;
		if (ptRecipe->product[i] && ptRecipe->product_code[i] && ptRecipe->product_code[i] != 544108398 && ptRecipe->product_code[i] != 538976288)
		{
			ptItem = (ITEMSTXT *)ItemTblsFindItemByCode(ptRecipe->product_code[i], &nClassId);
#line 2134
			D2ASSERT(ptItem != NULL);
			nQuality = 0;
			switch (ptRecipe->pmod1[i])
			{
			case 8:
				nQuality = 4;
				break;
			case 9:
				nQuality = 6;
				break;
			case 10:
				nQuality = 7;
				break;
			case 11:
				nQuality = 8;
				break;
			}
			nLevel = 0;
			if (ptRecipe->playerlevel_pct[i])
				nLevel = StatsUnitGetValue(hUnit, 12) * ptRecipe->playerlevel_pct[i] / 100;
			if (ptRecipe->itemlevel_pct[i])
				nLevel += ptRecipe->anItemLevel[i] * ptRecipe->itemlevel_pct[i] / 100;
			if (nLevel > 133)
				nLevel = 133;
			else if (nLevel < 1)
				nLevel = 1;
			if (ptRecipe->fixedlevel[i])
				nLevel = ptRecipe->fixedlevel[i];
			ahItem[i] = ITEMSCreate(hUnit, nClassId, ptGame, 4, nQuality, 1, 1, nLevel, FALSE, 0, 0);
		}
		else if (ptRecipe->ahItem[i])
		{
			ITEMSDataSetPage(ptRecipe->ahItem[i], 255);
			UnitSetMode(ptRecipe->ahItem[i], 4);
			ahItem[i] = ITEMSDuplicate(ptGame, ptRecipe->ahItem[i], NULL, TRUE);
			UnitSetMode(ahItem[i], 4);
			ITEMSDataSetPage(ptRecipe->ahItem[i], INVPAGE_CUBE);
			ptRecipe->ahItem[i] = NULL;
		}
		if (ahItem[i])
		{
			for (j = 0; j < 5; j++)
			{
				if (ptRecipe->mod[i][j] < 0)
					continue;
				if (ptRecipe->modchance[i][j] > 0 && ptRecipe->modchance[i][j] < 100 && (int)SeedRand(&ahItem[i]->tSeed, 100) > ptRecipe->modchance[i][j])
					continue;
				tProperty.nMod = ptRecipe->mod[i][j];
				tProperty.nMin = ptRecipe->modmin[i][j];
				tProperty.nMax = ptRecipe->modmax[i][j];
				tProperty.nParam = ptRecipe->modparam[i][j];
				ITEMSModsApplyAffixProperty(ahItem[i], &tProperty, ptGame->fExpansion);
			}
			fDone = TRUE;
		}
	}
	if (fDone == TRUE)
	{
		ptClient = SUnitGetClient(hUnit);
		PlrTradeRemoveCubeItems(ptGame, hUnit, ptClient);
		SUnitSetEvent(hUnit, 4, hUnit);
		for (i = 0; i < 2; i++)
		{
			hItem = ahItem[i];
			if (!hItem)
				continue;
			ITEMSDataSetPage(hItem, INVPAGE_CUBE);
			bAdded = ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL);
#line 2263
			D2ASSERT(bAdded);
			ITEMSDataSetFlags(hItem, 16, TRUE);
			ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
			if (ptItemStats->quest)
			{
				if (ptItemStats->code == 544502632)
					A2Q4StaffMade(ptGame, hUnit);
				else if (ptItemStats->code == 540173937)
					A3Q2FlailMade(ptGame, hUnit);
			}
			nSockets = 0;
			if (ptRecipe->psockets[i] && !StatsUnitGetValue(hItem, 194) && !(ITEMSDataGetFlags(hItem) & 2048))
			{
				nSockets = ITEMSGetTypeGemSockets(hItem);
				nSockets = min(nSockets, ptRecipe->psockets[i]);
				switch ((int)ITEMSDataGetModType(hItem))
				{
				case 4:
					if (nSockets > 3)
						nSockets = 3;
					break;
				case 5:
				case 6:
				case 7:
				case 8:
					if (nSockets > 1)
						nSockets = 1;
					break;
				}
			}
			if (nSockets > 0)
			{
				ITEMSDataSetFlags(hItem, 2048, TRUE);
				ITEMSAddGemSockets(hItem, nSockets);
			}
			else
			{
				StatsUnitSetValue(hItem, 194, 0);
				ITEMSDataSetFlags(hItem, 2048, FALSE);
			}
			if ((int)StatsUnitGetValue(hItem, 194) <= 0)
			{
				StatsUnitSetValue(hItem, 194, 0);
				ITEMSDataSetFlags(hItem, 2048, FALSE);
			}
		}
	}
	if (fDone)
		return ahItem[0];
	return NULL;
}

void __stdcall PlrTradeCubeGetDate(CUBEDATE *ptDate)
{
	SYSTEMTIME tTime;

	GetLocalTime(&tTime);
	ptDate->nDayOfWeek = tTime.wDayOfWeek + 1;
	ptDate->nMonth = tTime.wMonth;
	ptDate->nDay = tTime.wDay;
	ptDate->nYear = tTime.wYear;
}

void __fastcall PlrSaveSendEventMsg(UNIT *hUnit, BYTE bEvent, char *szName)
{
	SCMDSYSTEMMSG tMsg;

	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = bEvent;
	tMsg.bColor = 0;
	tMsg.dwArg = 0;
	if (szName)
	{
		SStrCopy((char *)tMsg.bPlayerName, szName, 2147483647);
		tMsg.bPlayerName[sizeof(tMsg.bPlayerName) - 1] = 0;
	}
	else
		tMsg.bPlayerName[0] = 0;
	SCmdSendSystemMsg(SUnitGetClient(hUnit), &tMsg);
}

void __fastcall PlrSaveRequestTrade(GAME *ptGame, UNIT *hUnit, UNIT *hOther)
{
	PLRINFO *ptOtherInfo, *ptPlrInfo;
	DWORD dwTick;

	if (PlayerIsBusy(hUnit))
		return;
	if (A4Q3MonsterKilled(ptGame))
		return;
	dwTick = GetTickCount();
	ptOtherInfo = (PLRINFO *)UnitGetPlrInfo(hOther);
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (PlayerIsBusy(hOther))
	{
		if (dwTick - ptPlrInfo->dwTradeMsgTick > 1000)
		{
			PlrSaveSendEventMsg(hUnit, 8, ptOtherInfo->szName);
			ptPlrInfo->dwTradeMsgTick = dwTick;
			return;
		}
	}
	else if (dwTick - ptOtherInfo->dwTradeEndTick < 5000)
	{
		if (ptPlrInfo->dwTradeMsgTick + 1000 < dwTick)
		{
			ptPlrInfo->dwTradeMsgTick = dwTick;
			PlrSaveSendEventMsg(hUnit, 9, ptOtherInfo->szName);
			return;
		}
	}
	else if (!ptPlrInfo->dwTradeState)
		if (!ptOtherInfo->dwTradeState)
		{
			if (dwTick - ptPlrInfo->dwTradeEndTick < 5000)
			{
				if (dwTick > ptPlrInfo->dwTradeMsgTick + 1000)
				{
					PlrSaveSendEventMsg(hUnit, 9, NULL);
					ptPlrInfo->dwTradeMsgTick = dwTick;
					return;
				}
			}
			else
			{
				SUnitSetInteract(hUnit, 0, hOther->dwId);
				SUnitSetInteract(hOther, 0, hUnit->dwId);
				SCmdSendTradeEvent(SUnitGetClient(hUnit), 0);
				SCmdSendTradeEvent(SUnitGetClient(hOther), 1);
				ptPlrInfo->dwTradeState = 1;
				ptOtherInfo->dwTradeState = 2;
				return;
			}
		}
}

static BOOL __fastcall PlrTradeCreate(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *hTrade;

	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (ptPlayerInfo->hTrade)
		return FALSE;
#line 2834
	hTrade = (PLRTRADE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLRTRADE));
#line 2835
	hTrade->pbData = (BYTE *)D2ALLOCPOOL(ptGame->pMemPool, TRADE_DATA_SIZE);
	hTrade->nSize = PlrSaveWriteItems(ptGame, hUnit, hTrade->pbData, TRADE_DATA_SIZE, FALSE, FALSE);
	hTrade->ptItems = NULL;
	hTrade->dwGoldOffered = 0;
	hTrade->dwChangeTick = 0;
	hTrade->dwStartGold = StatsUnitGetValue(hUnit, STAT_GOLD);
	ptPlayerInfo->hTrade = hTrade;
	return TRUE;
}

static void __fastcall PlrTradeFree(GAME *ptGame, UNIT *hUnit);

static __inline void PlrTradeBankI(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwId, DWORD dwArg)
{
	void *hRoom;
	DWORD dwMax;
	UNIT *hObject;
	DWORD dwBank;
	DWORD dwInteractType, dwInteractId;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwId);
	if (hObject->dwClassId != OBJECT_BANK)
		return;
	hRoom = (void *)UnitGetPathRoom(hUnit);
	if (!hRoom || !DungeonRoomIsTown(hRoom))
		return;
	hRoom = (void *)UnitGetPathRoom(hObject);
	if (!hRoom || !DungeonRoomIsTown(hRoom))
		return;
	switch (wCmd)
	{
	case 18:
		if (SUnitGetInteract(hUnit, &dwInteractType, &dwInteractId))
			if (dwInteractType == UNIT_OBJECT)
				SUnitResetInteract(hUnit);
		ITEMSModeResetBookSkills(ptGame, hUnit);
		return;
	case 19:
		if ((int)dwArg <= 0 || (int)dwArg > StatsUnitGetValue(hUnit, STAT_GOLDBANK))
			return;
		ITEMSAddGold(ptGame, hUnit, dwArg);
		UnitStatAdd(hUnit, STAT_GOLDBANK, -dwArg);
		return;
	case 20:
		if ((int)dwArg <= 0 || (int)dwArg > StatsUnitGetValue(hUnit, STAT_GOLD))
			return;
		dwBank = StatsUnitGetValue(hUnit, STAT_GOLDBANK);
		dwMax = UnitCalcGoldBankLimit(hUnit);
		if (dwBank + dwArg > dwMax)
		{
			if (dwBank >= dwMax)
				return;
			UnitStatAdd(hUnit, STAT_GOLDBANK, dwMax - dwBank);
			UnitStatAdd(hUnit, STAT_GOLD, dwBank - dwMax);
			return;
		}
		UnitStatAdd(hUnit, STAT_GOLD, -dwArg);
		UnitStatAdd(hUnit, STAT_GOLDBANK, dwArg);
		return;
	}
	return;
}

static __inline void PlrTradeSendName(UNIT *hTo, UNIT *hFrom, PLRTRADEOPENPACKET *pPacket)
{
	memcpy(pPacket->szName, ClientGetName(SUnitGetClient(hFrom)), sizeof(pPacket->szName));
	pPacket->szName[15] = '\0';
	pPacket->dwUnitId = hFrom->dwId;
	SCmdSendTradeName(SUnitGetClient(hTo), pPacket);
}

#define PlrTradeIsInTown(hUnit)	DungeonLevelIsTown(DungeonRoomGetLevelId(UnitGetPathRoom(hUnit)))

static __inline BOOL PlrTradeCanTakeItems(GAME *ptGame, UNIT *hFrom, UNIT *hTo)
{
	INVLISTNODE *ptNext; INVLISTNODE *ptNode;
	UNIT *hItem;

	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) == INVPAGE_TRADE)
			if (!ITEMSModeCanTakeQuestItem(ptGame, hTo, hItem))
				return FALSE;
	}
	return TRUE;
}

static void __fastcall PlrTradeCommit(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
	PLRTRADE *hTrade;
	DWORD dwSum;
	BOOL fFirstFits;

	hTrade = ptPlayerInfo1->hTrade;
	if (hTrade->dwGoldOffered)
	{
		if (StatsUnitGetValue(hUnit, STAT_GOLD) < (int)hTrade->dwGoldOffered)
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			return;
		}

		if (((DWORD)StatsUnitGetValue(hOther, STAT_GOLD) + hTrade->dwGoldOffered) > UnitCalcGoldLimit(hOther))
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 10);
			SCmdSendTradeEvent(SUnitGetClient(hOther), 9);
			return;
		}
	}
	hTrade = ptPlayerInfo2->hTrade;
	if (hTrade->dwGoldOffered)
	{
		if (StatsUnitGetValue(hOther, STAT_GOLD) < (int)hTrade->dwGoldOffered)
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			return;
		}

		if (((DWORD)StatsUnitGetValue(hUnit, STAT_GOLD) + hTrade->dwGoldOffered) > UnitCalcGoldLimit(hUnit))
		{
			PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 9);
			SCmdSendTradeEvent(SUnitGetClient(hOther), 10);
			return;
		}
	}
	fFirstFits = FALSE;
	if (!INVENTORYTestTradeSpace(ptGame->pMemPool, hUnit, hOther, &fFirstFits))
	{
		ptPlayerInfo1->hTrade->dwGoldOffered = 0;
		ptPlayerInfo2->hTrade->dwGoldOffered = 0;
		if (fFirstFits)
		{
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 9);
			SCmdSendTradeEvent(SUnitGetClient(hOther), 10);
		}
		else
		{
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 10);
			SCmdSendTradeEvent(SUnitGetClient(hOther), 9);
		}
		PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
		return;
	}
	if (PlrTradeCanTakeItems(ptGame, hUnit, hOther))
	{
		if (PlrTradeCanTakeItems(ptGame, hOther, hUnit))
		{
			hUnit->dwFlags |= 8388608;
			hOther->dwFlags |= 8388608;
			ptPlayerInfo1->dwTradeState = 9;
			ptPlayerInfo2->dwTradeState = 9;
			EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
			EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
			if (!PlrTradeMoveItems(ptGame, hUnit, hOther))
			{
				PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return;
			}
			if (!PlrTradeMoveItems(ptGame, hOther, hUnit))
			{
				PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return;
			}
			hTrade = ptPlayerInfo1->hTrade;
			if (hTrade->dwGoldOffered)
			{
				if (StatsUnitGetValue(hUnit, STAT_GOLD) >= (int)hTrade->dwGoldOffered)
					UnitStatAdd(hUnit, STAT_GOLD, -(int)hTrade->dwGoldOffered);
				ITEMSAddGold(ptGame, hOther, hTrade->dwGoldOffered);
			}
			hTrade = ptPlayerInfo2->hTrade;
			if (hTrade->dwGoldOffered)
			{
				if (StatsUnitGetValue(hOther, STAT_GOLD) >= (int)hTrade->dwGoldOffered)
					UnitStatAdd(hOther, STAT_GOLD, -(int)hTrade->dwGoldOffered);
				ITEMSAddGold(ptGame, hUnit, hTrade->dwGoldOffered);
			}
			SUnitResetInteract(hUnit);
			SUnitResetInteract(hOther);
			PlrTradeFree(ptGame, hUnit);
			PlrTradeFree(ptGame, hOther);
			ITEMSModeResetBookSkills(ptGame, hUnit);
			ITEMSModeResetBookSkills(ptGame, hOther);
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 13);
			SCmdSendTradeEvent(SUnitGetClient(hOther), 13);
			return;
		}
	}
	PlrTradeReset(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
}

int __fastcall PlrTradeCubeCountItems(INVENTORY *hInventory);
BOOL __fastcall PlrTradeCubeCheckInputs(INVENTORY *hInventory, CUBEMAINTXT *ptRecipe);
UNIT *__stdcall PlrTradeCubeCreate(GAME *ptGame, UNIT *hUnit, CUBEMAINTXT *ptRecipe);

static __inline void PlrTradeCubeI(GAME *ptGame, UNIT *hUnit, WORD wCmd)
{
	DWORD dwInteractType, dwInteractId;
	CUBEMAINTXT *ptRecipe;
	int nItems, i;
	CUBEDATE tDate;

	switch (wCmd)
	{
	case 23:
		if (SUnitGetInteract(hUnit, &dwInteractType, &dwInteractId) && dwInteractType == UNIT_ITEM)
			SUnitResetInteract(hUnit);
		ITEMSModeResetBookSkills(ptGame, hUnit);
		return;
	case 24:
	{
		static int snNumRecipes = HoradricCubeGetRecipeCount();

		nItems = PlrTradeCubeCountItems(hUnit->ptInventory);
		if (!nItems)
			return;
		for (i = 0; i < snNumRecipes; i++)
		{
			ptRecipe = (CUBEMAINTXT *)HoradricCubeGetRecipe(i);
			if (!ptRecipe->enabled)
				if (!sgfCubeAllRecipes)
					continue;
			if (ptRecipe->expansion)
				if (!ptGame->fExpansion)
					continue;
			if (ptRecipe->numinputs != nItems)
				continue;
			if (ptRecipe->min_difficulty > ptGame->bDifficultyLevel)
				continue;
			if (ptRecipe->playerclass != 255)
				if (ptRecipe->playerclass != hUnit->dwClassId)
					continue;
			if (ptRecipe->start_day || ptRecipe->day_of_week)
			{
				PlrTradeCubeGetDate(&tDate);
				if (ptRecipe->start_day)
					if ((ptRecipe->start_day > tDate.nDay || ptRecipe->stop_day < tDate.nDay))
						continue;
				if (ptRecipe->day_of_week)
					if (ptRecipe->day_of_week != tDate.nDayOfWeek)
						continue;
			}
			if (PlrTradeCubeCheckInputs(hUnit->ptInventory, ptRecipe))
			{
				PlrTradeCubeCreate(ptGame, hUnit, ptRecipe);
				return;
			}
		}
		return;
	}
	}
}

int __fastcall PlrTradeCommand(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwArg)
{
	DWORD dwType, dwId;
	UNIT *hOther, *hPlayer;
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;
	CLIENT *ptClient;
	DWORD dwGold, dwMax, dwAmount, dwTick;

	if (!SUnitGetInteract(hUnit, &dwType, &dwId))
	{
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
		return 0;
	}
	(void)dwArg;
	if (wCmd >= 18)
		if (wCmd <= 20)
		{
			if (dwType != UNIT_OBJECT)
				return 1;
			PlrTradeBankI(ptGame, hUnit, wCmd, dwId, dwArg);
			return 0;
		}
	if (wCmd < 23 || wCmd > 24)
	{
		if (dwType != UNIT_PLAYER)
		{
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 13);
			return 3;
		}
		hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
		if (hOther)
		{
			ptPlayerInfo1 = (PLRINFO *)UnitGetPlrInfo(hUnit);
			ptPlayerInfo2 = (PLRINFO *)UnitGetPlrInfo(hOther);
			if (!PlrTradeIsInTown(hUnit))
				return 3;
			if (!PlrTradeIsInTown(hOther))
				return 3;
			switch (wCmd)
			{
			case 2:
				if ((ptPlayerInfo1->dwTradeState == 2 || ptPlayerInfo1->dwTradeState == 1))
					if ((ptPlayerInfo2->dwTradeState == 2 || ptPlayerInfo2->dwTradeState == 1))
					{
						PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
						break;
					}
				if (INVENTORYModeHasItems(ptGame, hUnit))
					return 0;
				if (INVENTORYModeHasItems(ptGame, hOther))
					return 0;
				PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				dwTick = GetTickCount();
				ptPlayerInfo2->dwTradeEndTick = dwTick;
				ptPlayerInfo1->dwTradeEndTick = dwTick;
				return 0;
			case 3:
				if (!INVENTORYModeHasItems(ptGame, hUnit))
					if (!INVENTORYModeHasItems(ptGame, hOther))
					{
						PLRTRADEOPENPACKET tPacket;

						if (A4Q3MonsterKilled(ptGame))
						{
							PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
							return 0;
						}
						if (ptPlayerInfo1->dwTradeState != 2 || ptPlayerInfo2->dwTradeState != 1)
						{
							PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
							return 0;
						}
						SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
						SCmdSendTradeEvent(SUnitGetClient(hOther), 6);
						ptPlayerInfo1->dwTradeState = 3;
						ptPlayerInfo2->dwTradeState = 3;
						if (!PlrTradeCreate(ptGame, hUnit))
						{
							SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
							SCmdSendTradeEvent(SUnitGetClient(hOther), 12);
							return 0;
						}
						if (!PlrTradeCreate(ptGame, hOther))
						{
							PlrTradeFree(ptGame, hUnit);
							SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
							SCmdSendTradeEvent(SUnitGetClient(hOther), 12);
							return 0;
						}
						tPacket.bCmd = 120;
						PlrTradeSendName(hUnit, hOther, &tPacket);
						PlrTradeSendName(hOther, hUnit, &tPacket);
						return 0;
					}
				PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return 0;
			case 8:
				if (dwArg > (DWORD)StatsUnitGetValue(hUnit, STAT_GOLD))
				{
					if (INVENTORYModeHasItems(ptGame, hUnit))
						return 0;
					if (INVENTORYModeHasItems(ptGame, hOther))
						return 0;
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
					return 0;
				}
				dwMax = UnitCalcGoldLimit(hOther);
				dwGold = StatsUnitGetValue(hOther, STAT_GOLD);
				dwAmount = dwArg;
				if (dwGold + dwArg > dwMax)
					dwAmount = dwMax - dwGold;
				if (!ptPlayerInfo1->hTrade)
					return 0;
				ptPlayerInfo1->hTrade->dwGoldOffered = dwAmount;
				SCmdSendTradeGold(SUnitGetClient(hOther), dwAmount, 0);
				SCmdSendTradeGold(SUnitGetClient(hUnit), dwAmount, 1);
				return 0;
			case 4:
				if (INVENTORYModeHasItems(ptGame, hUnit) || INVENTORYModeHasItems(ptGame, hOther))
				{
					SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
					return 0;
				}
				if (A4Q3MonsterKilled(ptGame))
				{
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
					return 0;
				}
				if (ptPlayerInfo1->dwTradeState != 3)
				{
					SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
					return 0;
				}
				if (INVENTORYGetCursorItem(hUnit->ptInventory))
					SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
				else
				{
					SCmdSendTradeEvent(SUnitGetClient(hOther), 5);
					if (ptPlayerInfo1->dwTradeState != 3)
						return 0;
					ptPlayerInfo1->dwTradeState = 4;
					if (ptPlayerInfo2->dwTradeState != 4)
						return 0;
					PlrTradeCommit(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
					dwTick = GetTickCount();
					ptPlayerInfo2->dwTradeEndTick = dwTick;
					ptPlayerInfo1->dwTradeEndTick = dwTick;
				}
				return 0;
			case 7:
				if (ptPlayerInfo1->dwTradeState == 4)
					ptPlayerInfo1->dwTradeState = 3;
				if (ptPlayerInfo2->dwTradeState == 4)
					ptPlayerInfo2->dwTradeState = 3;
				SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
				SCmdSendTradeEvent(SUnitGetClient(hOther), 6);
				return 0;
			default:
				return 0;
			}
			dwTick = GetTickCount();
			ptPlayerInfo2->dwTradeEndTick = dwTick;
			ptPlayerInfo1->dwTradeEndTick = dwTick;
			return 0;
		}
		if (!INVENTORYModeHasItems(ptGame, hUnit))
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
	}
	else
	{
		if (dwType != UNIT_ITEM)
			return 3;
		PlrTradeCubeI(ptGame, hUnit, wCmd);
	}
	return 0;
}

int __fastcall PlrTradeCubeCountItems(INVENTORY *hInventory)
{
	void *ptNode;
	int nCount;

	nCount = 0;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (void *)INVENTORYNodeGetNext(ptNode))
	{
		if (ITEMSDataGetPage((UNIT *)INVENTORYNodeGetKeyA(ptNode)) == INVPAGE_CUBE)
			nCount++;
	}
	return nCount;
}

static __inline BOOL PlrTradeCubeCheckItem(void *hInventory, CUBEMAINTXT *ptRecipe, int nInput)
{
	void *ptNode;
	UNIT *hItem;
	ITEMSTXT *ptItemStats;
	BOOL fFits;
	int nNumber, nCount, nQuantity, i;

	nNumber = ptRecipe->number_of[nInput];
	nCount = 0;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (void *)INVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (ITEMSDataGetPage(hItem) != INVPAGE_CUBE)
			continue;
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1353
		D2ASSERT(ptItemStats);
		fFits = FALSE;
		if (ptRecipe->code[nInput] == ptItemStats->code || ptRecipe->code[nInput] == 538976288)
		{
			switch (ptRecipe->modifier[nInput])
			{
			case 8:
				if (ITEMSDataGetModType(hItem) == 4)
					fFits = TRUE;
				break;
			case 9:
				if (ITEMSDataGetModType(hItem) == 6)
					fFits = TRUE;
				break;
			case 10:
				if (ITEMSDataGetModType(hItem) == 7)
				{
					if (!ptRecipe->param2[nInput])
						fFits = TRUE;
					else if (ptRecipe->param2[nInput] == (int)ITEMSDataGetUniqueOrSetRow(hItem))
						fFits = TRUE;
				}
				break;
			case 11:
				if (ITEMSDataGetModType(hItem) == 8)
					fFits = TRUE;
				break;
			default:
				fFits = TRUE;
				break;
			}
		}
		if (ptRecipe->sockets[nInput] <= (int)StatsUnitGetBaseValue(hItem, 194))
			if (fFits == TRUE)
			{
				for (i = 0; i < 2; i++)
				{
					ptRecipe->anItemLevel[i] = 0;
					if (ptRecipe->uses[i] == nInput + 1)
					{
						ptRecipe->product_code[i] = ptItemStats->code;
						ptRecipe->anItemLevel[i] = ITEMSGetLevelId(hItem);
					}
					else
						ptRecipe->anItemLevel[i] += ITEMSGetLevelId(hItem);
					if (ptRecipe->mods[i] == nInput + 1)
						ptRecipe->ahItem[i] = hItem;
				}
				nQuantity = StatsUnitGetValue(hItem, STAT_QUANTITY);
				if (nQuantity && ptItemStats->code != 543908468 && ptItemStats->code != 544633185 && ptItemStats->code != 544633187)
					nCount += min(nQuantity, nNumber);
				else
					nCount++;
			}
	}
	if (nCount == nNumber)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall PlrTradeCubeCheckGems(void *hInventory, CUBEMAINTXT *ptRecipe, int nInput);
static BOOL __fastcall PlrTradeCubeCheckType(void *hInventory, CUBEMAINTXT *ptRecipe, int nInput, int nType);

static BOOL __fastcall PlrTradeCubeCheckType(void *hInventory, CUBEMAINTXT *ptRecipe, int nInput, int nType)
{
	void *ptNode;
	UNIT *hItem;
	ITEMSTXT *ptItemStats;
	int nNumber, nCount, i;

	nNumber = ptRecipe->number_of[nInput];
	nCount = 0;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (void *)INVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (ITEMSDataGetPage(hItem) == INVPAGE_CUBE)
			if (ITEMSIsA(hItem, nType))
			{
				ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
				for (i = 0; i < 2; i++)
				{
					ptRecipe->anItemLevel[i] = 0;
					if (ptRecipe->uses[i] == nInput + 1)
					{
						ptRecipe->product_code[i] = ptItemStats->code;
						ptRecipe->anItemLevel[i] = ITEMSGetLevelId(hItem);
					}
					else
						ptRecipe->anItemLevel[i] += ITEMSGetLevelId(hItem);
					if (ptRecipe->mods[i] == nInput + 1)
						ptRecipe->ahItem[i] = hItem;
				}
				nCount++;
			}
	}
	return nCount == nNumber;
}

static BOOL __fastcall PlrTradeCubeCheckGems(void *hInventory, CUBEMAINTXT *ptRecipe, int nInput)
{
	void *ptNode;
	UNIT *hItem;
	ITEMSTXT *ptItemStats;
	int nAmethyst, nGcv, nGfv, nGsv, nGzv, nGpv;
	int nRuby, nGcr, nGfr, nGsr, nGlr, nGpr;
	int nSapphire, nGcb, nGfb, nGsb, nGlb, nGpb;
	int nTopaz, nGcy, nGfy, nGsy, nGly, nGpy;
	int nEmerald, nGcg, nGfg, nGsg, nGlg, nGpg;
	int nDiamond, nGcw, nGfw, nGsw, nGlw, nGpw;
	int nSkull, nSkc, nSkf, nSku, nSkl, nSkz;
	int nChipped, nFlawed, nStandard, nFlawless, nPerfect, nGems;
	int nNumber, nGrade, nCount;

	nNumber = ptRecipe->number_of[nInput];
	nAmethyst = 0;
	nGcv = 0;
	nGfv = 0;
	nGsv = 0;
	nGzv = 0;
	nGpv = 0;
	nRuby = 0;
	nGcr = 0;
	nGfr = 0;
	nGsr = 0;
	nGlr = 0;
	nGpr = 0;
	nSapphire = 0;
	nGcb = 0;
	nGfb = 0;
	nGsb = 0;
	nGlb = 0;
	nGpb = 0;
	nTopaz = 0;
	nGcy = 0;
	nGfy = 0;
	nGsy = 0;
	nGly = 0;
	nGpy = 0;
	nEmerald = 0;
	nGcg = 0;
	nGfg = 0;
	nGsg = 0;
	nGlg = 0;
	nGpg = 0;
	nDiamond = 0;
	nGcw = 0;
	nGfw = 0;
	nGsw = 0;
	nGlw = 0;
	nGpw = 0;
	nSkull = 0;
	nSkc = 0;
	nSkf = 0;
	nSku = 0;
	nSkl = 0;
	nSkz = 0;
	nChipped = 0;
	nFlawed = 0;
	nStandard = 0;
	nFlawless = 0;
	nPerfect = 0;
	nGems = 0;
	nGrade = ptRecipe->param1[nInput];
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (void *)INVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (ITEMSDataGetPage(hItem) != INVPAGE_CUBE || !ITEMSIsA(hItem, 20))
			continue;
		nGems++;
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1575
		D2ASSERT(ptItemStats);
		switch (ptItemStats->code)
		{
		case 544629607:
			nAmethyst++;
			nGcv++;
			nChipped++;
			break;
		case 544630375:
			nAmethyst++;
			nGfv++;
			nFlawed++;
			break;
		case 544633703:
			nAmethyst++;
			nGsv++;
			nStandard++;
			break;
		case 544635495:
			nAmethyst++;
			nGzv++;
			nFlawless++;
			break;
		case 544632935:
			nAmethyst++;
			nGpv++;
			nPerfect++;
			break;
		case 544367463:
			nRuby++;
			nGcr++;
			nChipped++;
			break;
		case 544368231:
			nRuby++;
			nGfr++;
			nFlawed++;
			break;
		case 544371559:
			nRuby++;
			nGsr++;
			nStandard++;
			break;
		case 544369767:
			nRuby++;
			nGlr++;
			nFlawless++;
			break;
		case 544370791:
			nRuby++;
			nGpr++;
			nPerfect++;
			break;
		case 543318887:
			nSapphire++;
			nGcb++;
			nChipped++;
			break;
		case 543319655:
			nSapphire++;
			nGfb++;
			nFlawed++;
			break;
		case 543322983:
			nSapphire++;
			nGsb++;
			nStandard++;
			break;
		case 543321191:
			nSapphire++;
			nGlb++;
			nFlawless++;
			break;
		case 543322215:
			nSapphire++;
			nGpb++;
			nPerfect++;
			break;
		case 544826215:
			nTopaz++;
			nGcy++;
			nChipped++;
			break;
		case 544826983:
			nTopaz++;
			nGfy++;
			nFlawed++;
			break;
		case 544830311:
			nTopaz++;
			nGsy++;
			nStandard++;
			break;
		case 544828519:
			nTopaz++;
			nGly++;
			nFlawless++;
			break;
		case 544829543:
			nTopaz++;
			nGpy++;
			nPerfect++;
			break;
		case 543646567:
			nEmerald++;
			nGcg++;
			nChipped++;
			break;
		case 543647335:
			nEmerald++;
			nGfg++;
			nFlawed++;
			break;
		case 543650663:
			nEmerald++;
			nGsg++;
			nStandard++;
			break;
		case 543648871:
			nEmerald++;
			nGlg++;
			nFlawless++;
			break;
		case 543649895:
			nEmerald++;
			nGpg++;
			nPerfect++;
			break;
		case 544695143:
			nDiamond++;
			nGcw++;
			nChipped++;
			break;
		case 544695911:
			nDiamond++;
			nGfw++;
			nFlawed++;
			break;
		case 544699239:
			nDiamond++;
			nGsw++;
			nStandard++;
			break;
		case 544697447:
			nDiamond++;
			nGlw++;
			nFlawless++;
			break;
		case 544698471:
			nDiamond++;
			nGpw++;
			nPerfect++;
			break;
		case 543386483:
			nSkull++;
			nSkc++;
			nChipped++;
			break;
		case 543583091:
			nSkull++;
			nSkf++;
			nFlawed++;
			break;
		case 544566131:
			nSkull++;
			nSku++;
			nStandard++;
			break;
		case 543976307:
			nSkull++;
			nSkl++;
			nFlawless++;
			break;
		case 544893811:
			nSkull++;
			nSkz++;
			nPerfect++;
			break;
		}
	}
	switch (ptRecipe->modifier[nInput])
	{
	case 1:
		switch (nGrade)
		{
		case 5:
			nCount = nGpv;
			break;
		case 4:
			nCount = nGzv;
			break;
		case 3:
			nCount = nGsv;
			break;
		case 2:
			nCount = nGfv;
			break;
		case 1:
			nCount = nGcv;
			break;
		default:
			nCount = nAmethyst;
			break;
		}
		break;
	case 2:
		switch (nGrade)
		{
		case 5:
			nCount = nGpr;
			break;
		case 4:
			nCount = nGlr;
			break;
		case 3:
			nCount = nGsr;
			break;
		case 2:
			nCount = nGfr;
			break;
		case 1:
			nCount = nGcr;
			break;
		default:
			nCount = nRuby;
			break;
		}
		break;
	case 3:
		switch (nGrade)
		{
		case 5:
			nCount = nGpb;
			break;
		case 4:
			nCount = nGlb;
			break;
		case 3:
			nCount = nGsb;
			break;
		case 2:
			nCount = nGfb;
			break;
		case 1:
			nCount = nGcb;
			break;
		default:
			nCount = nSapphire;
			break;
		}
		break;
	case 4:
		switch (nGrade)
		{
		case 5:
			nCount = nGpy;
			break;
		case 4:
			nCount = nGly;
			break;
		case 3:
			nCount = nGsy;
			break;
		case 2:
			nCount = nGfy;
			break;
		case 1:
			nCount = nGcy;
			break;
		default:
			nCount = nTopaz;
			break;
		}
		break;
	case 5:
		switch (nGrade)
		{
		case 5:
			nCount = nGpg;
			break;
		case 4:
			nCount = nGlg;
			break;
		case 3:
			nCount = nGsg;
			break;
		case 2:
			nCount = nGfg;
			break;
		case 1:
			nCount = nGcg;
			break;
		default:
			nCount = nEmerald;
			break;
		}
		break;
	case 6:
		switch (nGrade)
		{
		case 5:
			nCount = nGpw;
			break;
		case 4:
			nCount = nGlw;
			break;
		case 3:
			nCount = nGsw;
			break;
		case 2:
			nCount = nGfw;
			break;
		case 1:
			nCount = nGcw;
			break;
		default:
			nCount = nDiamond;
			break;
		}
		break;
	case 7:
		switch (nGrade)
		{
		case 5:
			nCount = nSkz;
			break;
		case 4:
			nCount = nSkl;
			break;
		case 3:
			nCount = nSku;
			break;
		case 2:
			nCount = nSkf;
			break;
		case 1:
			nCount = nSkc;
			break;
		default:
			nCount = nSkull;
			break;
		}
		break;
	default:
		switch (nGrade)
		{
		case 5:
			nCount = nPerfect;
			break;
		case 4:
			nCount = nFlawless;
			break;
		case 3:
			nCount = nStandard;
			break;
		case 2:
			nCount = nFlawed;
			break;
		case 1:
			nCount = nChipped;
			break;
		default:
			nCount = nGems;
			break;
		}
		break;
	}
	return nCount == nNumber;
}

BOOL __fastcall PlrTradeCubeCheckInputs(INVENTORY *hInventory, CUBEMAINTXT *ptRecipe)
{
	int i;

	for (i = 0; i < 6; i++)
	{
		switch (ptRecipe->require[i])
		{
		case 1:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 76))
				return FALSE;
			break;
		case 2:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 77))
				return FALSE;
			break;
		case 3:
			if (!PlrTradeCubeCheckItem(hInventory, ptRecipe, i))
				return FALSE;
			break;
		case 4:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 28))
				return FALSE;
			break;
		case 5:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 30))
				return FALSE;
			break;
		case 6:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 33))
				return FALSE;
			break;
		case 8:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 26))
				return FALSE;
			break;
		case 10:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 32))
				return FALSE;
			break;
		case 9:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 19))
				return FALSE;
			break;
		case 11:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 45))
				return FALSE;
			break;
		case 12:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 50))
				return FALSE;
			break;
		case 13:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 10))
				return FALSE;
			break;
		case 14:
			if (!PlrTradeCubeCheckType(hInventory, ptRecipe, i, 12))
				return FALSE;
			break;
		case 7:
			if (!PlrTradeCubeCheckGems(hInventory, ptRecipe, i))
				return FALSE;
			break;
		}
	}
	return TRUE;
}

static void __fastcall PlrTradeFree(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *hTrade;
	PLRTRADEITEM *ptEntry, *ptNext;

	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	hTrade = ptPlayerInfo->hTrade;
	if (!hTrade)
		return;
#line 2863
	D2FREEPOOL(ptGame->pMemPool, hTrade->pbData);
	ptEntry = hTrade->ptItems;
	while (ptEntry)
	{
		ptNext = ptEntry->pNext;
		D2FREEPOOL(ptGame->pMemPool, ptEntry);
		ptEntry = ptNext;
	}
	hTrade->ptItems = NULL;
	D2FREEPOOL(ptGame->pMemPool, hTrade);
	ptPlayerInfo->hTrade = NULL;
}

void __fastcall PlrTradeCancel(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
	DWORD dwState;

	UnitSetChanged(hUnit, TRUE);
	UnitSetChanged(hOther, TRUE);
	hUnit->dwFlags |= 8388608;
	hOther->dwFlags |= 8388608;
	SUnitResetInteract(hUnit);
	SUnitResetInteract(hOther);
	PlrTradeRestoreItems(ptGame, hUnit, TRUE);
	PlrTradeRestoreItems(ptGame, hOther, TRUE);
	PlrTradeFree(ptGame, hUnit);
	PlrTradeFree(ptGame, hOther);
	dwState = 9;
	ptPlayerInfo1->dwTradeState = dwState;
	ptPlayerInfo2->dwTradeState = dwState;
	ITEMSModeResetBookSkills(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hOther);
	SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
	SCmdSendTradeEvent(SUnitGetClient(hOther), 12);
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
	EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
}

void __fastcall PlrTradeRestoreItems(GAME *ptGame, UNIT *hUnit, BOOL fUnused)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *hTrade;
	int nRead;
	int i;
	int nGold;
	DWORD dwMode;
	INVLISTNODE *ptNode;
	INVLISTNODE *ptNext;
	UNIT *hItem;

	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (!ptPlayerInfo->hTrade)
		return;
	SCmdSendUnitTypeId(SUnitGetClient(hUnit), 146, 0, hUnit->dwId);
	SUnitForEachPlayer(ptGame, PlrTradeSendUnitGone, hUnit);
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		if (!hItem->dwMode)
			ITEMSModeResetScrollSkill(hUnit, hItem);
		INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
		ITEMSDataSetCmdFlags(hItem, 1, 1);
	}
	ITEMSModeUnequipAll(ptGame, hUnit);
	for (i = 1; i < 13; i++)
		INVENTORYClearLocSlot(hUnit->ptInventory, i);
	hTrade = ptPlayerInfo->hTrade;
	PlrSaveReadItems(ptGame, hUnit, hTrade->pbData, 89, TRADE_DATA_SIZE, FALSE, &nRead);
	nGold = StatsUnitGetValue(hUnit, STAT_GOLD);
	dwMode = hUnit->dwMode;
	if (nGold <= 0 || !dwMode || dwMode == 17)
		return;
	UnitStatAdd(hUnit, STAT_GOLD, -nGold);
	UnitStatAdd(hUnit, STAT_GOLD, hTrade->dwStartGold);
}

void __fastcall PlrTradeSendUnitGone(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	if (hPlayer == (UNIT *)pArg)
		return;
	SCmdSendUnitTypeId(SUnitGetClient(hPlayer), 146, 0, ((UNIT *)pArg)->dwId);
}

void __fastcall PlrTradeReset(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
{
	ITEMSModeResetBookSkills(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hOther);
	UnitSetChanged(hUnit, TRUE);
	UnitSetChanged(hOther, TRUE);
	hUnit->dwFlags |= 8388608;
	hOther->dwFlags |= 8388608;
	ptPlayerInfo1->hTrade->dwGoldOffered = 0;
	ptPlayerInfo2->hTrade->dwGoldOffered = 0;
	PlrTradeRestoreItems(ptGame, hUnit, TRUE);
	PlrTradeRestoreItems(ptGame, hOther, TRUE);
	SCmdSendTradeGold(SUnitGetClient(hUnit), 0, 0);
	SCmdSendTradeGold(SUnitGetClient(hUnit), 0, 1);
	SCmdSendTradeGold(SUnitGetClient(hOther), 0, 0);
	SCmdSendTradeGold(SUnitGetClient(hOther), 0, 1);
	SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
	SCmdSendTradeEvent(SUnitGetClient(hOther), 6);
	ptPlayerInfo1->dwTradeState = 5;
	ptPlayerInfo2->dwTradeState = 5;
	ITEMSModeResetBookSkills(ptGame, hUnit);
	ITEMSModeResetBookSkills(ptGame, hOther);
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
	EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
}

BYTE __fastcall PlrTradeMoveItems(GAME *ptGame, UNIT *hFrom, UNIT *hTo)
{
	CLIENT *ptClient;
	INVLISTNODE *ptNext; INVLISTNODE *ptNode;
	UNIT *hItem, *hNewItem;
	DWORD dwClientFlag;

	dwClientFlag = ClientTestFlags(SUnitGetClient(hFrom), 4);
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) != INVPAGE_TRADE)
			continue;
		hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, FALSE);
		if (!hNewItem)
			continue;
		if (ITEMSGetType(hNewItem) == 7)
		{
			ITEMSSetNameBuffer(hNewItem, ITEMSGetNameBuffer(hItem));
			ITEMSDataSetEarLevel(hNewItem, ITEMSDataGetEarLevel(hItem));
			ITEMSDataSetFlags(hNewItem, 32768, dwClientFlag);
		}
#line 3204
		else if (ITEMSDataTestFlagsDebug(hNewItem, 16777216, __LINE__, D2_THIS_FILE))
			ITEMSSetNameBuffer(hNewItem, ITEMSGetNameBuffer(hItem));
		UnitSetMode(hNewItem, 4);
		ITEMSDataSetPage(hNewItem, 0);
		if (!ITEMSModePlaceCursorItem(ptGame, hTo, hNewItem->dwId, 0, 0, TRUE, TRUE, NULL))
		{
			SCmdSendTradeEvent(SUnitGetClient(hFrom), 10);
			SCmdSendTradeEvent(SUnitGetClient(hTo), 9);
			return FALSE;
		}
		if (ITEMSModeHasContents(hItem) && !ITEMSModeCopySockets(ptGame, hTo, hItem, hNewItem, TRUE))
		{
			SCmdSendTradeEvent(SUnitGetClient(hFrom), 10);
			SCmdSendTradeEvent(SUnitGetClient(hTo), 9);
			return FALSE;
		}
	}
	ptClient = SUnitGetClient(hFrom);
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		BYTE bPage;
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		bPage = ITEMSDataGetPage(hItem);
		if (bPage == 1 || bPage == INVPAGE_TRADE)
		{
			DWORD dwFlags;

			if (bPage == INVPAGE_TRADE)
				ITEMSModeResetScrollSkill(hFrom, hItem);
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, TRUE);
			ITEMSDataSetPreviousPage(hItem, bPage);
			SCmdSendItemFromGrid(ptClient, hFrom, hItem, dwFlags);
			ITEMSModeRemoveGridItem(ptGame, hFrom, hItem, FALSE);
		}
	}
	return TRUE;
}

void __fastcall PlrTradeLeave(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwType, dwId;
	UNIT *hOther;

	if (!SUnitGetInteract(hUnit, &dwType, &dwId) || dwType != UNIT_PLAYER)
		return;
	hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
	if (!hOther)
		return;
	SUnitResetInteract(hUnit);
	if (!SUnitGetInteract(hOther, &dwType, &dwId) || dwType != UNIT_PLAYER || dwId != hUnit->dwId)
		return;
	((PLRINFO *)UnitGetPlrInfo(hUnit))->dwTradeState = 9;
	EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
	PlrTradeRestoreItems(ptGame, hUnit, FALSE);
	PlrTradeRestoreItems(ptGame, hOther, TRUE);
	PlrTradeFree(ptGame, hUnit);
	PlrTradeFree(ptGame, hOther);
	SCmdSendTradeEvent(SUnitGetClient(hOther), 12);
	SUnitResetInteract(hOther);
	((PLRINFO *)UnitGetPlrInfo(hOther))->dwTradeState = 9;
	EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
}

void __fastcall PlrTradeInteractEnd(GAME *ptGame, UNIT *hUnit)
{
	PlrTradeLeave(ptGame, hUnit);
}

void __fastcall PlrTradeEndInteract(GAME *ptGame, UNIT *hUnit)
{
	SUnitResetInteract(hUnit);
	ITEMSModeResetBookSkills(ptGame, hUnit);
}

void __fastcall PlrTradeAddItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	DWORD dwType, dwId;
	UNIT *hOther, *hNewItem;
	DWORD dwItemId, dwNewItemId;
	int nX, nY;
	PLRTRADE *hTrade;
	PLRTRADEITEM *ptEntry;
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType != UNIT_PLAYER)
	{
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
		return;
	}
	hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
	if (!hOther)
	{
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
		return;
	}
	hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, FALSE);
	nX = UnitGetX(hItem);
	nY = UnitGetY(hItem);
	UnitSetMode(hNewItem, 4);
	ITEMSDataSetPage(hNewItem, 1);
	if (!ITEMSModePlaceCursorItem(ptGame, hOther, hNewItem->dwId, nX, nY, FALSE, TRUE, NULL))
	{
		ITEMSFree(ptGame, hNewItem);
		ptPlayerInfo1 = (PLRINFO *)UnitGetPlrInfo(hUnit);
		ptPlayerInfo2 = (PLRINFO *)UnitGetPlrInfo(hOther);
		PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
		return;
	}
	if (ITEMSModeHasContents(hItem))
		ITEMSModeCopySockets(ptGame, hOther, hItem, hNewItem, TRUE);
	dwNewItemId = hNewItem->dwId;
	dwItemId = hItem->dwId;
	ptPlayerInfo1 = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (ptPlayerInfo1 && ptPlayerInfo1->hTrade)
	{
		hTrade = ptPlayerInfo1->hTrade;
#line 3833
		ptEntry = (PLRTRADEITEM *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLRTRADEITEM));
		ptEntry->dwItemId = dwItemId;
		ptEntry->dwCopyId = dwNewItemId;
		ptEntry->pNext = hTrade->ptItems;
		hTrade->ptItems = ptEntry;
	}
	ptPlayerInfo1 = (PLRINFO *)UnitGetPlrInfo(hUnit);
	ptPlayerInfo2 = (PLRINFO *)UnitGetPlrInfo(hOther);
	if (ptPlayerInfo1->dwTradeState == 4 || ptPlayerInfo2->dwTradeState == 4)
	{
		SCmdSendTradeGold(SUnitGetClient(hUnit), 0, 0);
		SCmdSendTradeGold(SUnitGetClient(hUnit), 0, 1);
		SCmdSendTradeGold(SUnitGetClient(hOther), 0, 0);
		SCmdSendTradeGold(SUnitGetClient(hOther), 0, 1);
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
		SCmdSendTradeEvent(SUnitGetClient(hOther), 6);
		ptPlayerInfo1->dwTradeState = 3;
		ptPlayerInfo2->dwTradeState = 3;
	}
}

static __inline PLRTRADEITEM *PlrTradeGetItemsI(UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;

	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (!ptPlayerInfo || !ptPlayerInfo->hTrade)
		return NULL;
	return ptPlayerInfo->hTrade->ptItems;
}

void __fastcall PlrTradeRemoveItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	DWORD dwType, dwId;
	UNIT *hOther;
	DWORD dwItemId;
	PLRTRADEITEM *ptEntry;
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;
	PLRTRADE *hTrade1, *hTrade2;
	DWORD dwTick;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType != UNIT_PLAYER)
	{
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
		return;
	}
	hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
	if (!hOther)
	{
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
		return;
	}
	dwItemId = hItem->dwId;
	for (ptEntry = PlrTradeGetItemsI(hUnit); ptEntry; ptEntry = ptEntry->pNext)
	{
		if (ptEntry->dwItemId == dwItemId)
		{
			int nResult;
			dwId = ptEntry->dwCopyId;
			if (ITEMSModeTakeToCursor(ptGame, hOther, dwId, &nResult, 1, TRUE, NULL, TRUE))
			{
				ptEntry = PlrTradeGetItemsI(hUnit);
				while (ptEntry)
					ptEntry = ptEntry->pNext;
			}
			break;
		}
	}
	ptPlayerInfo1 = (PLRINFO *)UnitGetPlrInfo(hUnit);
	ptPlayerInfo2 = (PLRINFO *)UnitGetPlrInfo(hOther);
	hTrade1 = ptPlayerInfo1->hTrade;
	hTrade2 = ptPlayerInfo2->hTrade;
	dwTick = GetTickCount() + 10000;
	hTrade1->dwChangeTick = dwTick;
	hTrade2->dwChangeTick = dwTick;
	SCmdSendTradeEvent(SUnitGetClient(hUnit), 14);
	SCmdSendTradeEvent(SUnitGetClient(hOther), 14);
	if (ptPlayerInfo1->dwTradeState == 4 || ptPlayerInfo2->dwTradeState == 4)
	{
		SCmdSendTradeGold(SUnitGetClient(hUnit), 0, 0);
		SCmdSendTradeGold(SUnitGetClient(hUnit), 0, 1);
		SCmdSendTradeGold(SUnitGetClient(hOther), 0, 0);
		SCmdSendTradeGold(SUnitGetClient(hOther), 0, 1);
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
		SCmdSendTradeEvent(SUnitGetClient(hOther), 6);
		ptPlayerInfo1->dwTradeState = 3;
		ptPlayerInfo2->dwTradeState = 3;
	}
}

int __fastcall PlrTradeCopyItems(UNIT *hUnit, BYTE *pbBuffer, int nSize)
{
	PLRTRADE *hTrade;

	hTrade = ((PLRINFO *)UnitGetPlrInfo(hUnit))->hTrade;
	if (!hTrade)
		return 0;
	if (nSize < hTrade->nSize)
		return 0;
	memcpy(pbBuffer, hTrade->pbData, hTrade->nSize);
	return hTrade->nSize;
}

int __fastcall PlrTradeCanAddItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;
	DWORD dwType, dwId;
	UNIT *hOther;
	ITEMSTXT *ptItemStats;
	INVLISTNODE *ptNext; INVLISTNODE *ptNode;
	SCMDSYSTEMMSG tSystemMsg;
	int nResult;
	UNIT *hNodeItem;

	ptPlayerInfo1 = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (SUnitGetInteract(hUnit, &dwType, &dwId))
	{
		if (dwType != UNIT_PLAYER)
			return 1;
		hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
		if (hOther)
		{
			ptPlayerInfo2 = (PLRINFO *)UnitGetPlrInfo(hOther);
			if (!ptPlayerInfo2->hTrade)
				return 0;
			if (A4Q3MonsterKilled(ptGame))
				return 0;
			if ((hUnit->dwFlags & 8388608) || (hOther->dwFlags & 8388608))
				return 0;
		#line 4076
			D2ASSERT(ptPlayerInfo1->hTrade != NULL);
			nResult = 1;
			if (ptPlayerInfo1->dwTradeState == 4)
				nResult = 0;
			if (hItem)
			{
				ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
				if (ptItemStats->quest)
				{
					if (ptItemStats->code == 544763746)
					{
						for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
						{
							ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
							hNodeItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
							if (ITEMSDataGetPage(hNodeItem) == INVPAGE_CUBE)
							{
								nResult = 0;
								tSystemMsg.bCmd = S2C_ROSTER_EVENT;
								tSystemMsg.bEvent = 10;
								tSystemMsg.bColor = 0;
								tSystemMsg.dwArg = 0;
								tSystemMsg.bPlayerName[0] = 0;
								SCmdSendSystemMsg(SUnitGetClient(hUnit), &tSystemMsg);
								break;
							}
						}
					}
					if (ITEMSFindByType(hOther, ptItemStats->code))
						nResult = 0;
				}
#line 4104
				else if (ITEMSDataTestFlagsDebug(hItem, 4096, __LINE__, D2_THIS_FILE))
					nResult = 0; }
			hUnit->dwFlags |= 4194304;
			ptPlayerInfo1->dwTradeState = 7;
			ptPlayerInfo2->dwTradeState = 7;
			EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
			EventAdd(ptGame, hOther, 13, ptGame->nFrame + 1);
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
			SCmdSendTradeEvent(SUnitGetClient(hOther), 6);
			return nResult;
		}
	}
	if ((int)ptPlayerInfo1->dwTradeState <= 4)
		return 1;
	return 0;
}

BOOL __fastcall PlrTradeIsFree(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwType, dwId;
	INVLISTNODE *hNode;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == UNIT_PLAYER)
	{
		for (hNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hUnit->ptInventory); hNode; hNode = (INVLISTNODE *)INVENTORYNodeGetNext(hNode))
		{
			if (INVENTORYNodeGetCategory(hNode) == 2)
				return FALSE;
		}
	}
	return TRUE;
}

BOOL __fastcall PlrTradeIsTrading(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwType, dwId;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == UNIT_PLAYER && SUnitFind(ptGame, UNIT_PLAYER, dwId))
		return TRUE;
	return FALSE;
}

void __fastcall PlrTradeUpdate(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;
	PLRTRADE *hTrade;

	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if ((int)ptPlayerInfo->dwTradeState <= 4)
		return;
	if (ptPlayerInfo->dwTradeState == 7)
	{
		ptPlayerInfo->dwTradeState = 8;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
		return;
	}
	hTrade = ptPlayerInfo->hTrade;
	if (ptPlayerInfo->dwTradeState == 8)
	{
		hUnit->dwFlags &= ~4194304;
		if (hTrade->dwChangeTick)
		{
			ptPlayerInfo->dwTradeState = 11;
			EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 125);
			return;
		}
		ptPlayerInfo->dwTradeState = 3;
		return;
	}
	switch (ptPlayerInfo->dwTradeState)
	{
	case 11:
		if (hTrade->dwChangeTick < GetTickCount())
		{
			ptPlayerInfo->dwTradeState = 3;
			hUnit->dwFlags &= ~12582912;
			hTrade->dwChangeTick = 0;
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 15);
			return;
		}
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 25);
		break;
	case 9:
		ptPlayerInfo->dwTradeState = 10;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
		break;
	case 10:
		ptPlayerInfo->dwTradeState = 0;
		hUnit->dwFlags &= ~12582912;
		break;
	case 5:
		ptPlayerInfo->dwTradeState = 6;
		EventAdd(ptGame, hUnit, 13, ptGame->nFrame + 1);
		break;
	case 6:
		ptPlayerInfo->dwTradeState = 3;
		hUnit->dwFlags &= ~12582912;
		break;
	}
}
