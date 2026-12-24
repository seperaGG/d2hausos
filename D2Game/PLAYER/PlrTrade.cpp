#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Game\\Player\\PlrTrade.cpp"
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
#include "../GUILDS/Guilds.h"
#include "UnitStat.h"

#define UNIT_PLAYER			0
#define UNIT_OBJECT			2
#define UNIT_ITEM			4
#define STAT_GOLD			14
#define STAT_GOLDBANK		15
#define STAT_QUANTITY		70
#define INVPAGE_TRADE		2
#define INVPAGE_CUBE		3
#define OBJECT_GUILDSTONE	337
#define OBJECT_GUILDVAULT	338
#define OBJECT_GUILD153		339
#define OBJECT_GUILD154		340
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
void __fastcall SCmdSendGuildCounter(CLIENT *ptClient, BYTE bCounter, WORD wLength, const BYTE *pbData);

typedef unsigned __int64 (__stdcall *PFNGUILDSGETCOUNTER)(DWORD hGuildData);
typedef void (__fastcall *PFNGUILDEVENT)(BYTE *pbTag, BYTE bEvent, const char *pszName, DWORD dwValue);

struct TRANSMUTERECIPE
{
	int nQuality;
	DWORD dwCode;
	int nPrefix;
	int nSuffix;
};
enum { NUM_TRANSMUTERECIPES = 8 };
static TRANSMUTERECIPE gaTransmuteRecipes[NUM_TRANSMUTERECIPES] =
{
	{ 4, 544566625, 63, -1 },
	{ 4, 544106866, 68, -1 },
	{ 4, 544106866, 77, -1 },
	{ 4, 544106866, 86, -1 },
	{ 4, 544106866, 95, -1 },
	{ 4, 544366946, 17, -1 },
	{ 4, 543454060, -1, 93 },
	{ 4, 543976819, -1, 14 },
};
#line 62

int __fastcall PlrSaveOperateStash(OBJOPERATE *pObjectParam)
{
	void *hRoom;

	if (!PlayerIsBusy(pObjectParam->hPlayer) && pObjectParam->dwClassId == 267)
	{
		hRoom = (void *)UnitGetPathRoom(pObjectParam->hPlayer);
		if (hRoom && DungeonRoomIsTown(hRoom))
		{
			hRoom = (void *)UnitGetPathRoom(pObjectParam->hObject);
			if (hRoom && DungeonRoomIsTown(hRoom))
			{
				SUnitSetInteract(pObjectParam->hPlayer, 2, pObjectParam->hObject->dwId);
				SCmdSendTradeEvent(SUnitGetClient(pObjectParam->hPlayer), 16);
				ITEMSModeResetBookSkills(pObjectParam->ptGame, pObjectParam->hPlayer);
			}
		}
	}
	return 0;
}

static __inline void PlrSaveSendEventMsg(UNIT *hUnit, BYTE bEvent, char *szName)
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
	else if (!ptPlrInfo->dwTradeState && !ptOtherInfo->dwTradeState)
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
#line 2482
	hTrade = (PLRTRADE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLRTRADE));
#line 2483
	hTrade->pbData = (BYTE *)D2ALLOCPOOL(ptGame->pMemPool, TRADE_DATA_SIZE);
	hTrade->nSize = PlrSaveWriteItems(hUnit, hTrade->pbData, TRADE_DATA_SIZE, FALSE);
	hTrade->ptItems = NULL;
	hTrade->dwGoldOffered = 0;
	hTrade->dwChangeTick = 0;
	hTrade->dwStartGold = StatsUnitGetValue(hUnit, STAT_GOLD);
	ptPlayerInfo->hTrade = hTrade;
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
#line 2511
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

static void __fastcall PlrTradeSendGuildCounter(GAME *ptGame, UNIT *hObject, BYTE bCounter, WORD wLength, const BYTE *pbData);

static __inline void PlrTradeEndInteract(GAME *ptGame, UNIT *hUnit, DWORD eType)
{
	DWORD dwType, dwId;

	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == eType)
		SUnitResetInteract(hUnit);
	ITEMSModeResetBookSkills(ptGame, hUnit);
}

static __inline void PlrTradeBankI(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwId, DWORD dwArg)
{
	void *hRoom;
	DWORD dwMax;
	UNIT *hObject;
	DWORD dwBank;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwId);
	if (!hObject || hObject->dwClassId != OBJECT_BANK)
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
		PlrTradeEndInteract(ptGame, hUnit, UNIT_OBJECT);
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

static __inline void PlrTradeGuildStoneI(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwId, DWORD dwArg)
{
	DWORD dwGold;
	UNIT *hObject;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwId);
	if (!hObject)
		return;
	if (hObject->dwClassId != OBJECT_GUILDSTONE)
		return;
	switch (wCmd)
	{
	case 27:
		SUnitResetInteract(hUnit);
		ITEMSModeResetBookSkills(ptGame, hUnit);
		ObjectModeGuildStoneRelease(ptGame, hUnit, hObject);
		return;
	case 28:
	{
		void *hGuild;
		unsigned __int64 qwCounter;
		DWORD dwBank, dwResult, dwRank, dwRankNew;

		dwGold = StatsUnitGetValue(hUnit, STAT_GOLD);
		dwBank = StatsUnitGetValue(hUnit, STAT_GOLDBANK);
		hGuild = GuildsGetData(ptGame);
		if (!hGuild)
			return;
		if (dwArg > dwBank + dwGold)
			return;
		dwBank = 0;
		if (dwArg > dwGold)
			dwBank = dwArg - dwGold;
		if ((int)dwArg < (int)dwGold)
			dwGold = dwArg;
		UnitStatAdd(hUnit, STAT_GOLD, -dwGold);
		if (dwBank)
			UnitStatAdd(hUnit, STAT_GOLDBANK, -dwBank);
		dwRank = GuildsGetRankLevelId(hGuild);
		dwResult = GuildsDonateGold(hGuild, UnitGetPlayerName(hUnit), dwArg);
		dwRankNew = GuildsGetRankLevelId(hGuild);
		qwCounter = GuildsGetCounterB(hGuild);
		PlrTradeSendGuildCounter(ptGame, hObject, 1, sizeof(qwCounter), (const BYTE *)&qwCounter);
		if (dwRank != dwRankNew)
			GuildsSpawnRankObject(ptGame, (int)dwRank, (BYTE)dwRankNew);
		if (!ptEventCallbackTable->pfnGuildEvent)
			return;
		((PFNGUILDEVENT)ptEventCallbackTable->pfnGuildEvent)(GuildGetTag(hGuild), 4, UnitGetPlayerName(hUnit), dwResult);
		return;
	}
	}
	return;
}

static __inline void PlrTradeGuildVaultI(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwId, DWORD dwArg)
{
	UNIT *hObject, *hPlayer;
	CLIENT *ptClient;
	DWORD dwGold, dwMax, dwAmount;
	void *hGuild;
	DWORD dwRest;

	dwAmount = dwArg;
	hGuild = GuildsGetData(ptGame);
	if (!hGuild)
		return;
	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwId);
	if (!hObject)
		return;
	if (hObject->dwClassId != OBJECT_GUILDVAULT)
		return;
	switch (wCmd)
	{
	case 31:
		SUnitResetInteract(hUnit);
		ITEMSModeResetBookSkills(ptGame, hUnit);
		return;
	case 32:
	{
		unsigned __int64 qwCounter, qwAvail;

		dwMax = UnitCalcGoldLimit(hUnit);
		dwGold = StatsUnitGetValue(hUnit, STAT_GOLD);
		qwAvail = GuildsGetCounterA(hGuild);
		if ((unsigned __int64)dwArg > qwAvail)
			dwAmount = (DWORD)qwAvail;
		if (dwGold >= dwMax)
			return;
		if (dwAmount > dwMax - dwGold)
			dwAmount = dwMax - dwGold;
		GuildsSubtractCounterA(hGuild, dwAmount);
		qwCounter = GuildsGetCounterA(hGuild);
		PlrTradeSendGuildCounter(ptGame, hObject, 0, sizeof(qwCounter), (const BYTE *)&qwCounter);
		ITEMSAddGold(ptGame, hUnit, dwAmount);
		return;
	}
	case 33:
	{
		unsigned __int64 qwCounter;

		dwGold = StatsUnitGetValue(hUnit, STAT_GOLD);
		if (dwArg > dwGold + (DWORD)StatsUnitGetValue(hUnit, STAT_GOLDBANK))
			return;
		dwRest = 0;
		if (dwArg > dwGold)
			dwRest = dwArg - dwGold;
		if ((int)dwArg < (int)dwGold)
			dwGold = dwArg;
		UnitStatAdd(hUnit, STAT_GOLD, -dwGold);
		if (dwRest)
			UnitStatAdd(hUnit, STAT_GOLDBANK, -dwRest);
		GuildsAddCounterA(hGuild, dwArg);
		qwCounter = GuildsGetCounterA(hGuild);
		PlrTradeSendGuildCounter(ptGame, hObject, 0, sizeof(qwCounter), (const BYTE *)&qwCounter);
		return;
	}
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

static __inline BOOL PlrTradeIsInTown(UNIT *hUnit)
{
	return DungeonLevelIsTown(DungeonRoomGetLevelId(UnitGetPathRoom(hUnit)));
}

static __inline void PlrTradeCubeI(GAME *ptGame, UNIT *hUnit, WORD wCmd);
void __fastcall PlrTradeCommand(GAME *ptGame, UNIT *hUnit, WORD wCmd, DWORD dwArg)
{
	DWORD dwType, dwId;
	UNIT *hOther, *hPlayer;
	PLRINFO *ptPlayerInfo1, *ptPlayerInfo2;
	CLIENT *ptClient;
	DWORD dwGold, dwMax, dwAmount, dwTick;

	if (!SUnitGetInteract(hUnit, &dwType, &dwId))
	{
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
		return;
	}
	if (wCmd >= 18 && wCmd <= 20)
	{
		if (dwType != UNIT_OBJECT)
			return;
		PlrTradeBankI(ptGame, hUnit, wCmd, dwId, dwArg);
		return;
	}
	if (wCmd >= 23 && wCmd <= 24)
	{
		if (dwType != UNIT_ITEM)
			return;
		PlrTradeCubeI(ptGame, hUnit, wCmd);
		return;
	}
	if (wCmd >= 27 && wCmd <= 28)
	{
		if (dwType != UNIT_OBJECT)
			return;
		PlrTradeGuildStoneI(ptGame, hUnit, wCmd, dwId, dwArg);
		return;
	}
	if (wCmd >= 31 && wCmd <= 33)
	{
		if (dwType != UNIT_OBJECT)
			return;
		PlrTradeGuildVaultI(ptGame, hUnit, wCmd, dwId, dwArg);
		return;
	}
	if (wCmd >= 36 && wCmd <= 36)
	{
		if (dwType != UNIT_OBJECT)
			return;
		if (SUnitFind(ptGame, UNIT_OBJECT, dwId)->dwClassId != OBJECT_GUILD153)
			return;
		switch (wCmd)
		{
		case 36:
			SUnitResetInteract(hUnit);
			ITEMSModeResetBookSkills(ptGame, hUnit);
			return;
		}
		return;
	}
	if (wCmd >= 39 && wCmd <= 39)
	{
		if (dwType != UNIT_OBJECT)
			return;
		if (SUnitFind(ptGame, UNIT_OBJECT, dwId)->dwClassId != OBJECT_GUILD154)
			return;
		switch (wCmd)
		{
		case 39:
			SUnitResetInteract(hUnit);
			ITEMSModeResetBookSkills(ptGame, hUnit);
			return;
		}
		return;
	}

	if (dwType != UNIT_PLAYER)
	{
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 13);
		return;
	}
	hOther = SUnitFind(ptGame, UNIT_PLAYER, dwId);
	if (hOther)
	{
		ptPlayerInfo1 = (PLRINFO *)UnitGetPlrInfo(hUnit);
		ptPlayerInfo2 = (PLRINFO *)UnitGetPlrInfo(hOther);
		if (!PlrTradeIsInTown(hUnit) || !PlrTradeIsInTown(hOther))
			goto cancel;
		switch (wCmd)
		{
		case 3:
			if (!INVENTORYModeHasItems(ptGame, hUnit) && !INVENTORYModeHasItems(ptGame, hOther))
			{
				PLRTRADEOPENPACKET tPacket;

				if (A4Q3MonsterKilled(ptGame))
				{
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
					return;
				}
				if (ptPlayerInfo1->dwTradeState != 2 || ptPlayerInfo2->dwTradeState != 1)
				{
					PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
					return;
				}
				SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
				SCmdSendTradeEvent(SUnitGetClient(hOther), 6);
				ptPlayerInfo1->dwTradeState = 3;
				ptPlayerInfo2->dwTradeState = 3;
				if (!PlrTradeCreate(ptGame, hUnit))
				{
					SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
					SCmdSendTradeEvent(SUnitGetClient(hOther), 12);
					return;
				}
				if (!PlrTradeCreate(ptGame, hOther))
				{
					PlrTradeFree(ptGame, hUnit);
					SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
					SCmdSendTradeEvent(SUnitGetClient(hOther), 12);
					return;
				}
				tPacket.bCmd = 120;
				PlrTradeSendName(hUnit, hOther, &tPacket);
				PlrTradeSendName(hOther, hUnit, &tPacket);
				return;
			}
			PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			return;
		case 8:
			if (dwArg > (DWORD)StatsUnitGetValue(hUnit, STAT_GOLD))
			{
				if (INVENTORYModeHasItems(ptGame, hUnit))
					return;
				if (INVENTORYModeHasItems(ptGame, hOther))
					return;
				PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return;
			}
			dwMax = UnitCalcGoldLimit(hOther);
			dwGold = StatsUnitGetValue(hOther, STAT_GOLD);
			dwAmount = dwArg;
			if (dwGold + dwArg > dwMax)
				dwAmount = dwMax - dwGold;
			if (!ptPlayerInfo1->hTrade)
				return;
			ptPlayerInfo1->hTrade->dwGoldOffered = dwAmount;
			SCmdSendTradeGold(SUnitGetClient(hOther), dwAmount, 0);
			SCmdSendTradeGold(SUnitGetClient(hUnit), dwAmount, 1);
			return;
		case 4:
			if (INVENTORYModeHasItems(ptGame, hUnit) || INVENTORYModeHasItems(ptGame, hOther))
			{
				SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
				return;
			}
			if (A4Q3MonsterKilled(ptGame))
			{
				PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				return;
			}
			if (ptPlayerInfo1->dwTradeState != 3)
			{
				SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
				return;
			}
			if (INVENTORYGetCursorItem(hUnit->ptInventory))
			{
				SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
				return;
			}
			SCmdSendTradeEvent(SUnitGetClient(hOther), 5);
			if (ptPlayerInfo1->dwTradeState != 3)
				return;
			ptPlayerInfo1->dwTradeState = 4;
			if (ptPlayerInfo2->dwTradeState != 4)
				return;
			PlrTradeCommit(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			dwTick = GetTickCount();
			ptPlayerInfo2->dwTradeEndTick = dwTick;
			ptPlayerInfo1->dwTradeEndTick = dwTick;
			return;
		case 7:
			if (ptPlayerInfo1->dwTradeState == 4)
				ptPlayerInfo1->dwTradeState = 3;
			if (ptPlayerInfo2->dwTradeState == 4)
				ptPlayerInfo2->dwTradeState = 3;
			SCmdSendTradeEvent(SUnitGetClient(hUnit), 6);
			SCmdSendTradeEvent(SUnitGetClient(hOther), 6);
			return;
		case 2:
		cancel:
			if ((ptPlayerInfo1->dwTradeState == 2 || ptPlayerInfo1->dwTradeState == 1) && (ptPlayerInfo2->dwTradeState == 2 || ptPlayerInfo2->dwTradeState == 1))
			{
				PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
				break;
			}
			if (INVENTORYModeHasItems(ptGame, hUnit))
				return;
			if (INVENTORYModeHasItems(ptGame, hOther))
				return;
			PlrTradeCancel(ptGame, hUnit, hOther, ptPlayerInfo1, ptPlayerInfo2);
			dwTick = GetTickCount();
			ptPlayerInfo2->dwTradeEndTick = dwTick;
			ptPlayerInfo1->dwTradeEndTick = dwTick;
			return;
		default:
			return;
		}
		dwTick = GetTickCount();
		ptPlayerInfo2->dwTradeEndTick = dwTick;
		ptPlayerInfo1->dwTradeEndTick = dwTick;
		return;
	}
	if (!INVENTORYModeHasItems(ptGame, hUnit))
		SCmdSendTradeEvent(SUnitGetClient(hUnit), 12);
}

struct TRANSMUTECOUNT
{
	int nMagicClassId;
	int nMagic;
	int nRareClassId;
	int nRare;
	int nType28;
	int nType33;
	int nType30;
	int nType30Magic;
	int nType26;
	int nType32;
	int nSml;
	int nSpc;
	int nKri;
	int nGems;
	int nAmethyst, nGcv, nGfv, nGsv, nGzv, nGpv;
	int nRuby, nGcr, nGfr, nGsr, nGlr, nGpr;
	int nSapphire, nGcb, nGfb, nGsb, nGlb, nGpb;
	int nTopaz, nGcy, nGfy, nGsy, nGly, nGpy;
	int nEmerald, nGcg, nGfg, nGsg, nGlg, nGpg;
	int nDiamond, nGcw, nGfw, nGsw, nGlw, nGpw;
	int nSkull, nSkc, nSkf, nSku, nSkl, nSkz;
	int nGpsQuantity;
	int nOpmQuantity;
	int nHp;
	int nMp;
	int nYps;
	int nWm;
	int nRin;
	int nAmu;
	int nAqv;
	int nCqv;
	int nLeg;
	int nTbk;
	int nType19;
	int nVip;
	int nMsf;
	int nQuestItems;
	int nQf1;
	int nQhr;
	int nQey;
	int nQbr;
};

static __inline int PlrTradeRemoveCubeItems(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	void *ptNode, *ptNext;
	UNIT *hItem;
	DWORD dwFlags;
	int nRemoved;

	nRemoved = 0;
	for (ptNode = INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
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

void __fastcall PlrTradeTransmuteCreate(GAME *ptGame, UNIT *hUnit, DWORD dwCode, int nClassId, int nItemLevel, int nQuality, BOOL fNoItem, BOOL fFlag800, int nRecipe)
{
	CLIENT *ptClient;
	UNIT *hItem, *hNew;
	ITEMSTXT *ptItem;
	TRANSMUTERECIPE *ptRecipe;
	MAGICITEMMODSDATATBLDESC *ptDesc;
	BOOL bAdded;
	int nPrefix, nSuffix, nRemoved; DWORD nTries; int nClass;

	ptClient = SUnitGetClient(hUnit);
	if (nClassId == -1 && !dwCode && !fNoItem && nRecipe == NUM_TRANSMUTERECIPES)
		return;
	if (!fNoItem)
	{
		if (nRecipe != NUM_TRANSMUTERECIPES)
		{
			if (nClassId == -1)
			{
				ptItem = (ITEMSTXT *)ItemTblsFindItemByCode(gaTransmuteRecipes[nRecipe].dwCode, &nClassId);
#line 445
				D2ASSERT(ptItem != NULL);
			}
			ptRecipe = &gaTransmuteRecipes[nRecipe]; nClass = nClassId;
			nPrefix = ptRecipe->nPrefix;
			nSuffix = ptRecipe->nSuffix;
			ptDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
			if (nPrefix != -1)
				nPrefix += ptDesc->ptPrefixes - ptDesc->ptItemMods;
			if (nSuffix != -1)
				nSuffix += ptDesc->ptSuffixes - ptDesc->ptItemMods;
			for (nTries = 0; nTries < 10000; nTries++)
			{
				hNew = ITEMSCreate(hUnit, nClass, ptGame, 4, ptRecipe->nQuality, 1, nItemLevel, FALSE, 0, 0);
				if ((int)ITEMSDataGetMagicPrefixAt(hNew, 0) == nPrefix && (int)ITEMSDataGetMagicSuffixAt(hNew, 0) == nSuffix)
					break;
				ITEMSFree(ptGame, hNew);
				hNew = NULL;
			}
			hItem = hNew;
		}
		else
		{
			if (nClassId == -1)
			{
				ptItem = (ITEMSTXT *)ItemTblsFindItemByCode(dwCode, &nClassId);
#line 455
				D2ASSERT(ptItem != NULL);
			}
			hItem = ITEMSCreate(hUnit, nClassId, ptGame, 4, nQuality, 0, nItemLevel, FALSE, 0, 0);
		}
		if (!hItem)
			return;
		nRemoved = PlrTradeRemoveCubeItems(ptGame, hUnit, ptClient);
		ITEMSDataSetPage(hItem, INVPAGE_CUBE);
		bAdded = ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL);
#line 467
		D2ASSERT(bAdded);
		ITEMSDataSetFlags(hItem, 16, TRUE);
		if (fFlag800)
			ITEMSDataSetFlags(hItem, 2048, TRUE);
	}
	else
		nRemoved = PlrTradeRemoveCubeItems(ptGame, hUnit, ptClient);
	if (nRemoved)
		SUnitSetEvent(hUnit, 4, hUnit);
}

BOOL __fastcall PlrTradeTransmuteChoose(GAME *ptGame, UNIT *hUnit, TRANSMUTECOUNT *ptCount, DWORD *pdwCode, int *pnQuality, int *pnClassId, int *pnItemLevel, BOOL *pfNoItem, BOOL *pfFlag800, int *pnRecipe)
{
	*pnRecipe = NUM_TRANSMUTERECIPES;
	if (ptCount->nMsf >= 1 && ptCount->nVip >= 1)
	{
		if (A2Q3NoStaff(ptGame, hUnit))
		{
			*pdwCode = 544502632;
			A2Q4StaffMade(ptGame, hUnit);
			*pnQuality = 7;
			return TRUE;
		}
		else
		{
			SUnitSetEvent(hUnit, 19, hUnit);
			goto lFail;
		}
	}
	if (ptCount->nQf1 == 1 && ptCount->nQhr == 1 && ptCount->nQey == 1 && ptCount->nQbr == 1)
	{
		if (A3Q2NoFlail(ptGame, hUnit))
		{
			*pdwCode = 540173937;
			A3Q2FlailMade(ptGame, hUnit);
			*pnQuality = 7;
			return TRUE;
		}
		else
		{
			SUnitSetEvent(hUnit, 19, hUnit);
			goto lFail;
		}
	}
	if (ptCount->nLeg >= 1 && ptCount->nTbk >= 1)
	{
		if (!A1Q4CastAtSpot(ptGame, hUnit))
			return FALSE;
		*pfNoItem = TRUE;
		return TRUE;
	}
	if (ptCount->nHp >= 3 && ptCount->nMp >= 3 && ptCount->nGems >= 1)
	{
		*pdwCode = 543979122;
		return TRUE;
	}
	if (ptCount->nHp >= 3 && ptCount->nMp >= 3)
	{
		*pdwCode = 544437874;
		return TRUE;
	}
	if (ptCount->nGpv >= 1 && ptCount->nGpr >= 1 && ptCount->nGpb >= 1 && ptCount->nGpy >= 1 && ptCount->nGpg >= 1 && ptCount->nGpw >= 1 && ptCount->nAmu >= 1)
	{
		*pnRecipe = 0;
		*pnItemLevel = 100;
		return TRUE;
	}
	if (ptCount->nSkz + ptCount->nGpw + ptCount->nGpg + ptCount->nGpy + ptCount->nGpb + ptCount->nGpr + ptCount->nGpv >= 3 && ptCount->nMagic == 1)
	{
		*pnItemLevel = 100;
		*pnClassId = ptCount->nMagicClassId;
		*pnQuality = 4;
		return TRUE;
	}
	if (ptCount->nRin >= 1 && ptCount->nRuby >= 1 && ptCount->nOpmQuantity >= 4)
	{
		*pnRecipe = 2;
		*pnItemLevel = 100;
		return TRUE;
	}
	if (ptCount->nRin >= 1 && ptCount->nSapphire >= 1 && ptCount->nWm >= 4)
	{
		*pnRecipe = 1;
		*pnItemLevel = 100;
		return TRUE;
	}
	if (ptCount->nRin >= 1 && ptCount->nTopaz >= 2)
	{
		*pnRecipe = 3;
		*pnItemLevel = 100;
		return TRUE;
	}
	if (ptCount->nRin >= 1 && ptCount->nEmerald >= 1 && ptCount->nYps >= 4)
	{
		*pnRecipe = 4;
		*pnItemLevel = 100;
		return TRUE;
	}
	if (ptCount->nType28 >= 1 && ptCount->nType32 >= 1)
	{
		*pdwCode = 544760180;
		return TRUE;
	}
	if (ptCount->nType33 >= 1 && ptCount->nAqv >= 1)
	{
		*pdwCode = 544629098;
		return TRUE;
	}
	if (ptCount->nRin >= 3)
	{
		*pdwCode = 544566625;
		*pnQuality = 4;
		*pnItemLevel = *pnItemLevel * 3 / 4;
		return TRUE;
	}
	if (ptCount->nAmu >= 3)
	{
		*pdwCode = 544106866;
		*pnQuality = 4;
		*pnItemLevel = *pnItemLevel * 3 / 4;
		return TRUE;
	}
	if (ptCount->nGems >= 6 && ptCount->nType30 >= 1)
	{
		*pdwCode = 543454060;
		*pfFlag800 = TRUE;
		return TRUE;
	}
	if (ptCount->nSml >= 1 && ptCount->nSpc >= 1 && ptCount->nSkull >= 2)
	{
		*pnRecipe = 7;
		*pnItemLevel = 100;
		return TRUE;
	}
	if (ptCount->nHp >= 4 && ptCount->nRuby >= 1 && ptCount->nType30Magic >= 1)
	{
		*pnRecipe = 6;
		*pnItemLevel = 100;
		return TRUE;
	}
	if (ptCount->nDiamond >= 1 && ptCount->nKri >= 1 && ptCount->nType26 >= 1 && ptCount->nType19 >= 1)
	{
		*pnRecipe = 5;
		*pnItemLevel = 100;
		return TRUE;
	}
	if (ptCount->nGpsQuantity >= 1 && ptCount->nHp >= 1)
	{
		*pdwCode = 544436345;
		return TRUE;
	}
	if (ptCount->nAqv >= 2)
	{
		*pdwCode = 544633187;
		return TRUE;
	}
	if (ptCount->nCqv >= 2)
	{
		*pdwCode = 544633185;
		return TRUE;
	}
	if (ptCount->nGcv >= 3)
	{
		*pdwCode = 544630375;
		return TRUE;
	}
	if (ptCount->nGfv >= 3)
	{
		*pdwCode = 544633703;
		return TRUE;
	}
	if (ptCount->nGsv >= 3)
	{
		*pdwCode = 544635495;
		return TRUE;
	}
	if (ptCount->nGzv >= 3)
	{
		*pdwCode = 544632935;
		return TRUE;
	}
	if (ptCount->nGcr >= 3)
	{
		*pdwCode = 544368231;
		return TRUE;
	}
	if (ptCount->nGfr >= 3)
	{
		*pdwCode = 544371559;
		return TRUE;
	}
	if (ptCount->nGsr >= 3)
	{
		*pdwCode = 544369767;
		return TRUE;
	}
	if (ptCount->nGlr >= 3)
	{
		*pdwCode = 544370791;
		return TRUE;
	}
	if (ptCount->nGcb >= 3)
	{
		*pdwCode = 543319655;
		return TRUE;
	}
	if (ptCount->nGfb >= 3)
	{
		*pdwCode = 543322983;
		return TRUE;
	}
	if (ptCount->nGsb >= 3)
	{
		*pdwCode = 543321191;
		return TRUE;
	}
	if (ptCount->nGlb >= 3)
	{
		*pdwCode = 543322215;
		return TRUE;
	}
	if (ptCount->nGcy >= 3)
	{
		*pdwCode = 544826983;
		return TRUE;
	}
	if (ptCount->nGfy >= 3)
	{
		*pdwCode = 544830311;
		return TRUE;
	}
	if (ptCount->nGsy >= 3)
	{
		*pdwCode = 544828519;
		return TRUE;
	}
	if (ptCount->nGly >= 3)
	{
		*pdwCode = 544829543;
		return TRUE;
	}
	if (ptCount->nGcg >= 3)
	{
		*pdwCode = 543647335;
		return TRUE;
	}
	if (ptCount->nGfg >= 3)
	{
		*pdwCode = 543650663;
		return TRUE;
	}
	if (ptCount->nGsg >= 3)
	{
		*pdwCode = 543648871;
		return TRUE;
	}
	if (ptCount->nGlg >= 3)
	{
		*pdwCode = 543649895;
		return TRUE;
	}
	if (ptCount->nGcw >= 3)
	{
		*pdwCode = 544695911;
		return TRUE;
	}
	if (ptCount->nGfw >= 3)
	{
		*pdwCode = 544699239;
		return TRUE;
	}
	if (ptCount->nGsw >= 3)
	{
		*pdwCode = 544697447;
		return TRUE;
	}
	if (ptCount->nGlw >= 3)
	{
		*pdwCode = 544698471;
		return TRUE;
	}
	if (ptCount->nSkc >= 3)
	{
		*pdwCode = 543583091;
		return TRUE;
	}
	if (ptCount->nSkf >= 3)
	{
		*pdwCode = 544566131;
		return TRUE;
	}
	if (ptCount->nSku >= 3)
	{
		*pdwCode = 543976307;
		return TRUE;
	}
	if (ptCount->nSkl >= 3)
	{
		*pdwCode = 544893811;
		return TRUE;
	}
	if (ptCount->nSkz >= 6 && ptCount->nRare == 1)
	{
		*pnItemLevel = 100;
		*pnClassId = ptCount->nRareClassId;
		*pnQuality = 6;
		return TRUE;
	}
lFail:
	return FALSE;
}

void __fastcall PlrTradeTransmuteCount(void *ptInventory, TRANSMUTECOUNT *ptCount)
{
	void *ptNode;
	UNIT *hItem;
	ITEMSTXT *ptItemStats;

	memset(ptCount, 0, sizeof(TRANSMUTECOUNT));
	ptCount->nMagicClassId = -1;
	ptCount->nRareClassId = -1;
	for (ptNode = INVENTORYGetCategoryListHead(ptInventory); ptNode; ptNode = (void *)INVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		if (ITEMSDataGetPage(hItem) != INVPAGE_CUBE)
			continue;
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 917
		D2ASSERT(ptItemStats);
		switch (ITEMSDataGetModType(hItem))
		{
		case 4:
			ptCount->nMagic++;
			ptCount->nMagicClassId = hItem->dwClassId;
			break;
		case 6:
			ptCount->nRare++;
			ptCount->nRareClassId = hItem->dwClassId;
			break;
		}
		if (ITEMSIsA(hItem, 32))
			ptCount->nType32++;
		else if (ITEMSIsA(hItem, 28))
			ptCount->nType28++;
		else if (ITEMSIsA(hItem, 33))
			ptCount->nType33++;
		else if (ITEMSIsA(hItem, 26))
			ptCount->nType26++;
		else if (ITEMSIsA(hItem, 30))
		{
			ptCount->nType30++;
			if (ITEMSTestModTypeMagicOrAbove(hItem))
				ptCount->nType30Magic++;
		}
		switch (ptItemStats->code)
		{
		case 540108401:
			ptCount->nQf1++;
			break;
		case 540110957:
		case 540176493:
		case 540242029:
		case 540307565:
		case 540373101:
			ptCount->nMp++;
			break;
		case 540110952:
		case 540176488:
		case 540242024:
		case 540307560:
		case 540373096:
			ptCount->nHp++;
			break;
		case 543585133:
			ptCount->nMsf++;
			break;
		case 543387763:
			ptCount->nSpc++;
			break;
		case 543647084:
			ptCount->nLeg++;
			break;
		case 543908468:
			ptCount->nTbk++;
			break;
		case 543781483:
			ptCount->nKri++;
			break;
		case 544436327:
			ptCount->nGpsQuantity += (DWORD)StatsUnitGetValue(hItem, STAT_QUANTITY);
			break;
		case 543976819:
			if (ITEMSTestModTypeMagicOrAbove(hItem))
				ptCount->nSml++;
			break;
		case 544043119:
			ptCount->nOpmQuantity += (DWORD)StatsUnitGetValue(hItem, STAT_QUANTITY);
			break;
		case 544237942:
			ptCount->nVip++;
			break;
		case 544106866:
			ptCount->nRin++;
			break;
		case 544367217:
			ptCount->nQbr++;
			break;
		case 544368753:
			ptCount->nQhr++;
			break;
		case 544629607:
			ptCount->nAmethyst++; ptCount->nGems++; ptCount->nGcv++;
			break;
		case 544630375:
			ptCount->nAmethyst++; ptCount->nGems++; ptCount->nGfv++;
			break;
		case 544633703:
			ptCount->nAmethyst++; ptCount->nGems++; ptCount->nGsv++;
			break;
		case 544635495:
			ptCount->nAmethyst++; ptCount->nGems++; ptCount->nGzv++;
			break;
		case 544632935:
			ptCount->nAmethyst++; ptCount->nGems++; ptCount->nGpv++;
			break;
		case 544367463:
			ptCount->nRuby++; ptCount->nGems++; ptCount->nGcr++;
			break;
		case 544368231:
			ptCount->nRuby++; ptCount->nGems++; ptCount->nGfr++;
			break;
		case 544371559:
			ptCount->nRuby++; ptCount->nGems++; ptCount->nGsr++;
			break;
		case 544369767:
			ptCount->nRuby++; ptCount->nGems++; ptCount->nGlr++;
			break;
		case 544370791:
			ptCount->nRuby++; ptCount->nGems++; ptCount->nGpr++;
			break;
		case 543318887:
			ptCount->nSapphire++; ptCount->nGems++; ptCount->nGcb++;
			break;
		case 543319655:
			ptCount->nSapphire++; ptCount->nGems++; ptCount->nGfb++;
			break;
		case 543322983:
			ptCount->nSapphire++; ptCount->nGems++; ptCount->nGsb++;
			break;
		case 543321191:
			ptCount->nSapphire++; ptCount->nGems++; ptCount->nGlb++;
			break;
		case 543322215:
			ptCount->nSapphire++; ptCount->nGems++; ptCount->nGpb++;
			break;
		case 544826215:
			ptCount->nTopaz++; ptCount->nGems++; ptCount->nGcy++;
			break;
		case 544826983:
			ptCount->nTopaz++; ptCount->nGems++; ptCount->nGfy++;
			break;
		case 544830311:
			ptCount->nTopaz++; ptCount->nGems++; ptCount->nGsy++;
			break;
		case 544828519:
			ptCount->nTopaz++; ptCount->nGems++; ptCount->nGly++;
			break;
		case 544829543:
			ptCount->nTopaz++; ptCount->nGems++; ptCount->nGpy++;
			break;
		case 543646567:
			ptCount->nEmerald++; ptCount->nGems++; ptCount->nGcg++;
			break;
		case 543647335:
			ptCount->nEmerald++; ptCount->nGems++; ptCount->nGfg++;
			break;
		case 543650663:
			ptCount->nEmerald++; ptCount->nGems++; ptCount->nGsg++;
			break;
		case 543648871:
			ptCount->nEmerald++; ptCount->nGems++; ptCount->nGlg++;
			break;
		case 543649895:
			ptCount->nEmerald++; ptCount->nGems++; ptCount->nGpg++;
			break;
		case 544695143:
			ptCount->nDiamond++; ptCount->nGems++; ptCount->nGcw++;
			break;
		case 544695911:
			ptCount->nDiamond++; ptCount->nGems++; ptCount->nGfw++;
			break;
		case 544699239:
			ptCount->nDiamond++; ptCount->nGems++; ptCount->nGsw++;
			break;
		case 544697447:
			ptCount->nDiamond++; ptCount->nGems++; ptCount->nGlw++;
			break;
		case 544698471:
			ptCount->nDiamond++; ptCount->nGems++; ptCount->nGpw++;
			break;
		case 543386483:
			ptCount->nSkull++; ptCount->nGems++; ptCount->nSkc++;
			break;
		case 543583091:
			ptCount->nSkull++; ptCount->nGems++; ptCount->nSkf++;
			break;
		case 544566131:
			ptCount->nSkull++; ptCount->nGems++; ptCount->nSku++;
			break;
		case 543976307:
			ptCount->nSkull++; ptCount->nGems++; ptCount->nSkl++;
			break;
		case 544893811:
			ptCount->nSkull++; ptCount->nGems++; ptCount->nSkz++;
			break;
		case 544436345:
			ptCount->nYps++;
			break;
		case 543976823:
		case 544435575:
			ptCount->nWm++;
			break;
		case 544566625:
			ptCount->nAmu++;
			break;
		case 544633185:
			ptCount->nAqv++;
			break;
		case 544633187:
			ptCount->nCqv++;
			break;
		case 544826737:
			ptCount->nQey++;
			break;
		default:
			if (ptItemStats->quest)
				ptCount->nQuestItems++;
		}
#line 1268
		if (ITEMSGetType(hItem) == 19)
			ptCount->nType19++;
	}
}

static __inline void PlrTradeCubeI(GAME *ptGame, UNIT *hUnit, WORD wCmd)
{
	TRANSMUTECOUNT tCount;
	DWORD dwCode;
	int nClassId, nQuality, nItemLevel, nRecipe, nQuestParts;
	BOOL fNoItem, fFlag800;

	switch (wCmd)
	{
	case 23:
		PlrTradeEndInteract(ptGame, hUnit, UNIT_ITEM);
		return;
	case 24:
		dwCode = 0;
		nClassId = -1;
		nQuality = 2;
		nItemLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE) + 4;
		fFlag800 = FALSE;
		fNoItem = FALSE;
		PlrTradeTransmuteCount(hUnit->ptInventory, &tCount);
		if (tCount.nMsf + tCount.nVip == 1)
			return;
		nQuestParts = tCount.nQf1 + tCount.nQhr + tCount.nQey + tCount.nQbr;
		if (nQuestParts != 0 && nQuestParts < 4)
			return;
		if (tCount.nQuestItems > 0)
			return;
		if (!PlrTradeTransmuteChoose(ptGame, hUnit, &tCount, &dwCode, &nQuality, &nClassId, &nItemLevel, &fNoItem, &fFlag800, &nRecipe))
			return;
		PlrTradeTransmuteCreate(ptGame, hUnit, dwCode, nClassId, nItemLevel, nQuality, fNoItem, fFlag800, nRecipe);
		return;
	}
	return;
}
#line 1091

static void __fastcall PlrTradeSendGuildCounter(GAME *ptGame, UNIT *hObject, BYTE bCounter, WORD wLength, const BYTE *pbData)
{
	CLIENT *ptClient;
	UNIT *hPlayer;

	for (ptClient = ClientsGetFirst(ptGame); ptClient; ptClient = ClientGetNext(ptClient))
	{
		hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		if (hPlayer && hObject == SUnitGetInteractUnit(ptGame, hPlayer))
			SCmdSendGuildCounter(ptClient, bCounter, wLength, pbData);
	}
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
	int nErrorPos;
	int i;
	int nGold;
	DWORD dwMode;
	void *ptNode;
	void *ptNext;
	UNIT *hItem;

	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (!ptPlayerInfo->hTrade)
		return;
	SCmdSendUnitTypeId(SUnitGetClient(hUnit), 146, 0, hUnit->dwId);
	SUnitForEachPlayer(ptGame, PlrTradeSendUnitGone, hUnit);
	for (ptNode = (void *)INVENTORYGetCategoryListHead(hUnit->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		INVENTORYAddDeltaNode(hUnit->ptInventory, hItem);
		ITEMSDataSetCmdFlags(hItem, 1, 1);
	}
	ITEMSModeUnequipAll(ptGame, hUnit);
	for (i = 1; i < 11; i++)
		INVENTORYClearLocSlot(hUnit->ptInventory, i);
	hTrade = ptPlayerInfo->hTrade;
	nErrorPos = 0;
	PlrSaveReadItems(ptGame, NULL, hUnit, hTrade->pbData, 72, TRADE_DATA_SIZE, FALSE, &nRead, NULL, NULL, &nErrorPos);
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

static __inline BOOL PlrTradeCanTakeItems(GAME *ptGame, UNIT *hFrom, UNIT *hTo)
{
	INVLISTNODE *ptNext; INVLISTNODE *ptNode;
	UNIT *hItem;

	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) == INVPAGE_TRADE && !ITEMSModeCanTakeQuestItem(ptGame, hTo, hItem))
			return FALSE;
	}
	return TRUE;
}

void __fastcall PlrTradeCommit(GAME *ptGame, UNIT *hUnit, UNIT *hOther, PLRINFO *ptPlayerInfo1, PLRINFO *ptPlayerInfo2)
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
	ITEMCREATE tCreate;
	CLIENT *ptClient;
	void *ptNode, *ptNext;
	UNIT *hItem, *hNewItem;
	DWORD dwClientFlag;

	dwClientFlag = ClientTestFlags(SUnitGetClient(hFrom), 4);
	for (ptNode = INVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode; ptNode = ptNext)
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) != INVPAGE_TRADE)
			continue;
		ITEMSFillCreate(ptGame, &tCreate, hItem, 1);
		hNewItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
		if (!hNewItem)
			continue;
#line 2850
		if (ITEMSGetType(hNewItem) == 7)
#line 2442
		{
			ITEMSSetNameBuffer(hNewItem, ITEMSGetNameBuffer(hItem));
			ITEMSDataSetEarLevel(hNewItem, ITEMSDataGetEarLevel(hItem));
			ITEMSDataSetFlags(hNewItem, 32768, dwClientFlag);
		}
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
	for (ptNode = INVENTORYGetCategoryListHead(hFrom->ptInventory); ptNode; ptNode = ptNext)
	{
		ptNext = (void *)INVENTORYNodeGetNext(ptNode);
		BYTE bPage;
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		bPage = ITEMSDataGetPage(hItem);
		if (bPage == 1 || bPage == INVPAGE_TRADE)
		{
			DWORD dwFlags = 0;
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
	ITEMCREATE tCreate;
	DWORD dwType, dwId;
	UNIT *hOther, *hNewItem;
	DWORD dwClientFlag, dwItemId, dwNewItemId;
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
	ITEMSFillCreate(ptGame, &tCreate, hItem, 1);
	hNewItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	dwClientFlag = ClientTestFlags(SUnitGetClient(hUnit), 4);
#line 2850
	if (ITEMSGetType(hNewItem) == 7)
	{
		ITEMSSetNameBuffer(hNewItem, ITEMSGetNameBuffer(hItem));
		ITEMSDataSetEarLevel(hNewItem, ITEMSDataGetEarLevel(hItem));
		ITEMSDataSetFlags(hNewItem, 32768, dwClientFlag);
	}
	nX = tCreate.nX;
	nY = tCreate.nY;
	UnitSetX(hNewItem, nX);
	UnitSetY(hNewItem, nY);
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
#line 3420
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
		#line 3656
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
#line 3684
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
