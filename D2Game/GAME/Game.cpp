#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\GAME\\Game.cpp"

#include <stdio.h>
#include "../D2game.h"
#include "../StormTableMembers.h"
#include "D2Macros.h"
#include "Arena.h"
#include "CCmd.h"
#include "Clients.h"
#include "Event.h"
#include "Game.h"
#include "Level.h"
#include "SCmd.h"
#include "Task.h"
#include "../MONSTER/MonsterMsg.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../OBJECTS/Objects.h"
#include "../OBJECTS/objrgn.h"
#include "../PLAYER/PlrSave.h"
#include "../PLAYER/PlrMsg.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/Party.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitInactive.h"
#include "../UNIT/sunitproxy.h"
#include "../GUILDS/Guilds.h"
#include "D2Net.imports.h"
#include "Fog.imports.h"

#define GAME_MAXNAMETRIES	100
#define GAME_NUMCLASSES		7
#define GAME_UNITTYPES		5
#define GAME_UNITBUCKETS	128
#define GAME_HEARTBEAT		45000
#define GAME_MAXRESPAWNS	2000
#define MAX_UPDATES			55u

static GAMEHANDLES hGameArray;
#define RESERVED_SLOT ((DWORD)-1)
static GAME *sgptFirstGame;
static BOOL sgbHeartbeat = TRUE;
static WORD sgwNextGameId = 1;
static DWORD sgdwGameSeed = 0xFFFFFFFF;
static BOOL sgbFixedRate = TRUE;
static DWORD sgdwMeasuredFps = 25;
static int sgnFps = 25;
static CRITICAL_SECTION sgtGameListLock = { 0 };
static GAMEDATATBL *sgptGameDataTbl = NULL;
EVENTCALLBACKTABLE *ptEventCallbackTable = NULL;
static DWORD sgdwExportValue = 0;
static DWORD sgdwExportValueReset = 0;
static DWORD sgdwStartAct = 0;
static DWORD sgdwMaxPoolSize = 0;
static BOOL sgbSendUpdates = FALSE; static DWORD PLACEHOLDER_UnreferencedData_6fd7476c = 0;
static DWORD sgdwPoolTick = 0;
static DWORD sgdwLastFrameTime = 0;
static DWORD sgdwLastSendTime = 0;

typedef void (__fastcall *PFNGETDESCRIPTION)(char *szOut, DWORD dwClassId);

extern WORD GameNextId(void);
static BOOL GameNameInUse(const char *szName);
static void __fastcall GameSetUniqueName(GAME *ptGame, char *szName, DWORD dwUnused);
void __stdcall GameDropClient(DWORD dwClientId, const char *pszFile, int nLine);
void __fastcall GameReportPlayers(GAME *ptGame);
int __fastcall ClientLoadCharacter(CLIENT *ptClient, GAME *ptGame, DWORD dwArg, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);
CLIENT *__fastcall ClientsNew(GAME *ptGame, DWORD dwClientId, BYTE bClass, const char *szName, const char *szAccount, DWORD dwTokenResult, BYTE bArg);
void __fastcall GameLeaveClient(CLIENT *ptClient, DWORD bReason);
void __fastcall GameSendClientData(CLIENT *ptClient);
void __fastcall GameOnEndGame(DWORD dwClientId, BOOL bNotify);
extern void GameCountFrame(GAME *ptGame);
void __fastcall GameCheckHeartbeats(GAME *ptGame, BOOL *pbDropped);
static void __fastcall GameFreeIdleLevels(GAME *ptGame);
static void __fastcall GameUpdateClients(GAME *ptGame);
extern void __fastcall GameReleaseRooms(GAME *ptGame);
static void __fastcall GameReleaseRoomUnits(GAME *ptGame, GAMEROOM *hRoom);
void __fastcall GameSendClientUpdates(GAME *ptGame, CLIENT *ptClient, BOOL bUpdate, DWORD dwUnused);
void __fastcall GameClose(DWORD dwGame);
void __fastcall GameFree(DWORD dwGame, GAME *ptGame);
void __fastcall GameForEachClient(GAME *ptsGame, void (__fastcall *pfn)(CLIENT *, void *), void *pArg);
void __fastcall GameDescribePlayer(char *szOut, DWORD dwClassId);
void __fastcall GameDescribeMonster(char *szOut, DWORD dwClassId);
void __fastcall GameDescribeObject(char *szOut, DWORD dwClassId);
void __fastcall GameDescribeItem(char *szOut, DWORD dwClassId);
void __fastcall GameDescribeMissile(char *szOut, DWORD dwClassId);
static void __fastcall GameClientUnitGone(CLIENT *ptClient, UNIT *hUnit);
void __fastcall GameFindHostClient(CLIENT *ptClient, CLIENT **pptFound);
void __fastcall GameFindFirstClient(CLIENT *ptClient, CLIENT **pptFound);

static PFNGETDESCRIPTION sgpfnGetDescription[GAME_UNITTYPES] =
{
	GameDescribePlayer,
	GameDescribeMonster,
	GameDescribeObject,
	GameDescribeItem,
	GameDescribeMissile,
};

void __cdecl GameLog(int nLevel, const char *pszFormat, ...)
{
	char szMessage[4096];
	va_list pArgs;

	va_start(pArgs, pszFormat);
	vsprintf(szMessage, pszFormat, pArgs);
	va_end(pArgs);
	if (ptEventCallbackTable && ptEventCallbackTable->fpServerLogMessage)
	{
		ptEventCallbackTable->fpServerLogMessage(nLevel, "%s", szMessage);
		return;
	}
	switch (nLevel)
	{
	case 1:
		ErrorManagerLog("%s", szMessage);
		break;
	}
}

BOOL __cdecl GameServerInit(void)
{
	int i;

	SRegLoadValue("Diablo II", "PlayerPos", 0, (DWORD *)&sgbSendUpdates);
	for (i = 0; i < GAME_MAXGAMES; i++)
		hGameArray[i] = 0;
	InitializeCriticalSection(&sgtGameListLock);
	ClientsInitLists();
	D2NetServerSetUnusedHook((QSADDRESSHOOK)GameDropClient);
	SUnitProxyInit();
	return TRUE;
}

BOOL __cdecl GameListFree(void)
{
	ClientsTermLists();
	DeleteCriticalSection(&sgtGameListLock);
	SUnitProxyFreeVendors();
	sgwNextGameId = 1;
	sgptGameDataTbl = NULL;
	sgdwStartAct = 0;
	return TRUE;
}

#line 161
DWORD __fastcall GameFindById(WORD wGameId)
{
	DWORD dwGame;
	DWORD dwFound;

	dwFound = 0;
	FogEnterCriticalSection(&sgtGameListLock, __LINE__);
	dwGame = hGameArray[wGameId - 1];
	if (dwGame && dwGame != (DWORD)-1)
		dwFound = dwGame;
	LeaveCriticalSection(&sgtGameListLock);
	return dwFound;
}

void __stdcall GameSetDataTable(GAMEDATATBL *ptGameDataTbl  , void *phGameList  )
{
#line 211
	D2ASSERT(ptGameDataTbl);
	sgptGameDataTbl = ptGameDataTbl;
#line 213
	D2ASSERT(phGameList);
}

void __stdcall GameSetEventCallbacks(EVENTCALLBACKTABLE *ptTable)
{
	ptEventCallbackTable = ptTable;
}

DWORD __stdcall GameSetSeed(DWORD dwSeed)
{
	sgdwGameSeed = dwSeed;
	return dwSeed;
}

extern void GameEnterAct(GAME *ptGame, CLIENT *ptClient); __inline void GameEnterAct(GAME *ptGame, CLIENT *ptClient)
{
#line 301
	D2ASSERT(ptClient);
	LevelLoadAct(ptGame, ptClient->bAct);
	LevelSendActInit(ptGame, ptClient);
	GuildsSendSave(ptGame, ptClient);
	ClientSetState(ptClient, 2);
	GameLog(5, "[SERVER]  SrvSendActInit:        Sent act init to client %d '%s' for game %d '%s'", ptClient->dwClientId, ptClient->szName, (int)ptGame->wGameId, ptGame->szGameName);
	ClientPlacePlayer(ptClient, ClientGetPlayerUnit(ptClient, TRUE), ptGame, NULL, 0, 0);
	ClientSetState(ptClient, 3);
}
DWORD __cdecl GameGetFirstSeed(void)
{
	GAME *ptGame;
	DWORD dwSeed;

	ptGame = GameLockFirst();
	if (!ptGame)
		return 0;
	dwSeed = ptGame->dwSeed;
	GameUnlockFirst();
	return dwSeed;
}

BOOL __fastcall GameCheckCreatePacket(DWORD dwClientId, SRVPACKET *ptPacket)
{
	BYTE bClass;
	DWORD dwFlags;
	char *szGameName;
	char *szPlayer;
	char szInGame[16];

	bClass = ptPacket->tCreate.bClass;
	szGameName = ptPacket->tCreate.szGameName;
	szPlayer = ptPacket->tCreate.szPlrName;
	dwFlags = ptPacket->tCreate.dwFlags;
	if (ptEventCallbackTable && ptPacket->tCreate.bGameType)
		goto lFalse;
	if (!ArenaStringIsTerminated(szPlayer, 16))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  CLIENTID:%d  ERROR: Invalid player name", dwClientId);
		GameLog(5, "[SERVER]  SrvVerifyCreateNewGame: *** Invalid player name for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (ptPacket->tCreate.bLocale > 13)
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  CLIENTID:%d  ERROR: Invalid locale code", dwClientId);
		GameLog(5, "[SERVER]  SrvVerifyCreateNewGame: *** Invalid locale code for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (!ArenaStringIsTerminated(szGameName, 16))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  ERROR: Invalid game name", szGameName);
		GameLog(5, "[SERVER]  SrvVerifyCreateNewGame: *** Invalid game name '%s' for client %d '%s' ***", szGameName, dwClientId, szPlayer);
		return FALSE;
	}
	if (!(dwFlags & 6))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  GAME:%s  FLAGS:%x  " "ERROR: Invalid Game Flags", szPlayer, szGameName, dwFlags);
		return FALSE;
	}
	if (!ClientsIdIsFree(dwClientId, szInGame))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  GAME:%s  ERROR: Client already in a game", szPlayer, szGameName);
		GameLog(5, "[SERVER]  SrvVerifyCreateNewGame: *** Client %d '%s' already in game '%s' ***", dwClientId, szPlayer, szInGame);
		return FALSE;
	}
	if (!ClientsNameIsFree(szPlayer, szInGame))
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  GAME:%s  ERROR: Client already in a game", szPlayer, szGameName);
		GameLog(5, "[SERVER]  SrvVerifyCreateNewGame: *** Client %d '%s' already in game '%s' ***", dwClientId, szPlayer, szInGame);
lFalse:
		return FALSE;
	}
	if (bClass >= GAME_NUMCLASSES)
	{
		GameLog(3, "[HACKLIST]  <D2CLTSYS_CREATEGAME>  PLAYER:%s  GAME:%s  CLASS:%d  " "ERROR: Invalid player class", szPlayer, szGameName, (int)bClass);
		GameLog(5, "[SERVER]  SrvVerifyCreateNewGame: *** Invalid player class %d for client %d '%s' ***", (int)bClass, dwClientId, szPlayer);
		return FALSE;
	}
	return TRUE;
}

static BOOL GameNameInUse(const char *szName)
{
	GAME *ptGame;
	int i;

	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		if (!hGameArray[i])
			continue;
		ptGame = GameLockByHandle(hGameArray[i]);
		if (!ptGame)
			continue;
		if (!SStrCmpI(szName, ptGame->szGameName, 16))
		{
			GameUnlock(ptGame);
			return TRUE;
		}
		else
			GameUnlock(ptGame);
	}
	return FALSE;
}

static void __fastcall GameSetUniqueName(GAME *ptGame, char *szName, DWORD dwUnused)
{
	char szNewName[16];
	int nGame;

	if (!GameNameInUse(szName))
	{
		SStrCopy(ptGame->szGameName, szName, 2147483647);
		return;
	}
	if (15 - strlen(szName) < 3)
		szName[11] = '\0';
	nGame = 0;
	sprintf(szNewName, "%s~%d", szName, nGame++);
	while (GameNameInUse(szNewName) && nGame < GAME_MAXNAMETRIES)
		sprintf(szNewName, "%s~%d", szName, nGame++);
#line 428
	D2ASSERT(nGame < 100);
	SStrCopy(ptGame->szGameName, szNewName, 2147483647);
}

#line 235
__inline void GameSetHandle(WORD wGameId, DWORD dwGame)
{
	FogEnterCriticalSection(&sgtGameListLock, __LINE__);
	if (hGameArray[wGameId - 1] == RESERVED_SLOT)
		hGameArray[wGameId - 1] = dwGame;
	else
	{
#line 243
		D2ASSERT(hGameArray[wGameId-1] == RESERVED_SLOT);
	}
	LeaveCriticalSection(&sgtGameListLock);
}

__inline GAME *GameNewEntry(DWORD *pdwGame)
{
	GAME *ptGame;
	int nLock;

	ptGame = sgptGameDataTbl->CreateLocked(pdwGame, &nLock);
	sgptGameDataTbl->ReleaseLock(nLock);
	return ptGame;
}

__inline void GameInitSeed(GAME *ptGame)
{
	if (sgdwGameSeed == (DWORD)-1)
	{
		ptGame->dwSeedFixed = 0;
		ptGame->dwSeed = SeedInvent(0);
	}
	else
	{
		ptGame->dwSeedFixed = 1;
		ptGame->dwSeed = sgdwGameSeed;
	}
}

void __stdcall GameSetExportValue(DWORD dwValue)
{
	sgdwExportValueReset = 0;
	sgdwExportValue = dwValue;
}

__inline WORD GameNextId(void);
BOOL __stdcall GameCreate(char *szGameName, char *szField36, DWORD dwArenaArg, DWORD dwFlags, BYTE bField47, BYTE bField48, BYTE bField4a, WORD *pwGameId)
{
	GAME *ptGame;
	DWORD dwGame;
	WORD wGameId;

#line 550
	D2ASSERT(sgptGameDataTbl);
	wGameId = GameNextId();
	if (!wGameId)
	{
		GameLog(5, "[SERVER]  SrvCreateNewEmptyGame: *** Out of game slots! ***");
		return FALSE;
	}
	ptGame = GameNewEntry(&dwGame);
#line 572
	D2ASSERT(ptGame);
#line 575
	ptGame->ptLock = (CRITICAL_SECTION *)D2ALLOCPOOL(NULL, sizeof(CRITICAL_SECTION));
	InitializeCriticalSection(ptGame->ptLock);
	MemPoolSystemInit(&ptGame->pMemPool, szGameName, 32768, 4096);
	memset(ptGame->pUnitList[0], 0, sizeof(ptGame->pUnitList[0]));
	memset(ptGame->pUnitList[1], 0, sizeof(ptGame->pUnitList[1]));
	memset(ptGame->pUnitList[2], 0, sizeof(ptGame->pUnitList[2]));
	memset(ptGame->pUnitList[3], 0, sizeof(ptGame->pUnitList[3]));
	memset(ptGame->pUnitList[4], 0, sizeof(ptGame->pUnitList[4]));
	ptGame->field_20 = 1;
	ptGame->wGameId = wGameId;
	GameSetUniqueName(ptGame, szGameName, 0);
	SStrCopy(ptGame->szField36, szField36, 16);
	ptGame->bField47 = bField47;
	ptGame->bField48 = bField48;
	ptGame->bField4a = bField4a;
	if (dwFlags & 1048576)
		ptGame->fExpansion = TRUE;
	else
		ptGame->fExpansion = FALSE;
	ptGame->wField50New = ptGame->fExpansion ? 100 : 1;
	ptGame->field_60 = 0;
	ptGame->field_260 = 0;
	ptGame->bDifficultyLevel = (BYTE)((dwFlags >> 12) & 7);
	GameInitSeed(ptGame);
	EventListCreate(ptGame);
	ArenaNew(ptGame, dwArenaArg, dwFlags, 0);
	ClientsInitGame(ptGame);
	PartySystemCreate(ptGame);
	MonsterRegionsInit(ptGame);
	ptGame->dwObjRegionSeed = ObjectRgnCreate(ptGame);
	SUnitProxyAlloc(ptGame);
	QuestsInit(ptGame);
	GuildsInit(ptGame);
	GameSetHandle(wGameId, dwGame);
	ptGame->dwMessageTick = AsyncDataGetTime();
	TaskQueueGame(&ptGame->tTask, TASK_PROCESSGAME, dwGame);
	ptGame->dwRate = GetTickCount();
	*pwGameId = ptGame->wGameId;
	GameLog(5, "[SERVER]  SrvCreateNewEmptyGame: Created game %d '%s'", (int)ptGame->wGameId, szGameName);
	return TRUE;
}

#line 260
__inline WORD GameNextId(void)
{
	WORD wStart;
	WORD wGameId;

	FogEnterCriticalSection(&sgtGameListLock, __LINE__);
	wStart = sgwNextGameId;
	wGameId = sgwNextGameId++;
	if (sgwNextGameId > GAME_MAXGAMES)
		sgwNextGameId = 1;
	while (hGameArray[wGameId - 1])
	{
		wGameId = sgwNextGameId++;
		if (sgwNextGameId > GAME_MAXGAMES)
			sgwNextGameId = 1;
		if (wGameId == wStart)
		{
			LeaveCriticalSection(&sgtGameListLock);
			return 0;
		}
	}
	hGameArray[wGameId - 1] = RESERVED_SLOT;
	LeaveCriticalSection(&sgtGameListLock);
	return wGameId;
}

DWORD __stdcall GameReceiveData(DWORD dwClientId, BYTE *pbData, WORD wLength, WORD wTotal, DWORD dwResult, DWORD dwUnused6, DWORD *pdwField158)
{
	char szName[16];
	GAME *ptGame;
	CLIENT *ptClient;

	if (wTotal)
	{
		if (!ClientsAppendData(dwClientId, pbData, wLength, wTotal, dwResult == 0))
			return TRUE;
	}
	if (dwResult)
	{
		ClientsGetNameById(dwClientId, szName);
#line 731
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	if (!wTotal)
	{
		ErrorManagerLog("Character size was zero");
#line 742
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	ptGame = GameLockByClient(dwClientId);
	if (!ptGame)
	{
		GameLog(5, "[SERVER]  SrvRecvDatabaseCharacter: *** Failed SrvLockGame for client %d ***", dwClientId);
		return FALSE;
	}
	ptClient = ClientsFindInGame(ptGame, dwClientId);
	if (!ptClient)
	{
		GameLog(5, "[SERVER]  SrvRecvDatabaseCharacter: *** Failed ClientGetFromId for client %d in game %d '%s' ***", dwClientId, (int)ptGame->wGameId, ptGame->szGameName);
		GameUnlock(ptGame);
		return FALSE;
	}
	ptClient->adwField158New[0] = pdwField158[0];
	ptClient->adwField158New[1] = pdwField158[1];
	GameUnlock(ptGame);
	SCmdSendCmd(ptClient, S2C_PING_CHALLENGE);
	GameLog(5, "[SERVER]  SrvRecvDatabaseCharacter: Sent ACTINITDONE for client %d '%s'", dwClientId, ptClient->szName);
	return wTotal;
}

void __fastcall GameReceivePing(DWORD dwClientId, DWORD dwTick, DWORD dwDelay)
{
	ClientsUpdatePing(dwClientId, dwTick, dwDelay);
}

void __fastcall GameCreateFromPacket(DWORD dwClientId, char *szGameName, BYTE bGameType, BYTE bClass, char *szPlrName, WORD wArena, DWORD dwFlags, BYTE bArenaType, BYTE bUnused1, BYTE bUnused2, BYTE bDifficulty, BYTE bLocale)
{
	GAME *ptGame;
	CLIENT *ptClient;
	DWORD dwGame;
	int nLock;
	int i;
	int j;
	WORD wGameId;

#line 808
	D2ASSERT(sgptGameDataTbl);
	ptGame = sgptGameDataTbl->CreateLocked(&dwGame, &nLock);
	sgptGameDataTbl->ReleaseLock(nLock);
#line 814
	D2ASSERT(ptGame);
#line 817
	ptGame->ptLock = (CRITICAL_SECTION *)D2ALLOCPOOL(NULL, sizeof(CRITICAL_SECTION));
	InitializeCriticalSection(ptGame->ptLock);
	ptGame->pMemPool = NULL;
	memset(ptGame->pUnitList[0], 0, sizeof(ptGame->pUnitList[0]));
	memset(ptGame->pUnitList[1], 0, sizeof(ptGame->pUnitList[1]));
	memset(ptGame->pUnitList[2], 0, sizeof(ptGame->pUnitList[2]));
	memset(ptGame->pUnitList[3], 0, sizeof(ptGame->pUnitList[3]));
	memset(ptGame->pUnitList[4], 0, sizeof(ptGame->pUnitList[4]));
	ptGame->field_20 = 1;
	ptGame->wGameId = GameNextId();
	GameSetUniqueName(ptGame, szGameName, dwClientId);
	ptGame->bGameType = bGameType;
	ptGame->field_60 = 0;
	ptGame->field_260 = 0;
	ptGame->field_268 = 1;
	ptGame->bDifficultyLevel = bDifficulty;
	ptGame->bField47 = bArenaType;
	if (dwFlags & 1048576)
		ptGame->fExpansion = TRUE;
	else
		ptGame->fExpansion = FALSE;
	ptGame->wField50New = ptGame->fExpansion ? 100 : 1;
	GameInitSeed(ptGame);
	EventListCreate(ptGame);
	ArenaNew(ptGame, wArena, dwFlags, bArenaType);
	ClientsInitGame(ptGame);
	ptClient = ClientsNew(ptGame, dwClientId, bClass, szPlrName, "", 0, bLocale);
	D2NetServerSetValue(dwClientId, dwGame);
	if (ptGame->bGameType == 1)
		ClientSetHost(ptClient);
	PartySystemCreate(ptGame);
	MonsterRegionsInit(ptGame);
	ptGame->dwObjRegionSeed = ObjectRgnCreate(ptGame);
	SUnitProxyAlloc(ptGame);
	QuestsInit(ptGame);
	wGameId = ptGame->wGameId;
	GameSetHandle(wGameId, dwGame);
	SCmdSendGameFlags(ptClient, S2C_SET_ENVIRONMENT_STATE, ptGame);
	SCmdSendCmd(ptClient, S2C_IGNORED_00);
	ClientSetState(ptClient, 1);
	GameLog(5, "[SERVER]  sSrvSendGameInit:      Sent game init to client %d '%s' for game %d '%s'", ptClient->dwClientId, ptClient->szName, (int)ptGame->wGameId, ptGame->szGameName);
	ClientSetAct(ptClient, (BYTE)sgdwStartAct);
	ptGame->dwMessageTick = AsyncDataGetTime();
	TaskQueueGame(&ptGame->tTask, TASK_PROCESSGAME, dwGame);
	if (ptEventCallbackTable && ptEventCallbackTable->fpGetDatabaseCharacter)
	{
#line 914
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpGetDatabaseCharacter), "ptEventCallbackTable->fpGetDatabaseCharacter");
		((PFNGETDATABASECHARACTER)ptEventCallbackTable->fpGetDatabaseCharacter)(&ptGame->dwDatabase, szPlrName, dwClientId);
		ClientSetDataRequested(ptClient);
	}
	else
		SCmdSendCmd(ptClient, S2C_PING_CHALLENGE);
	GameLog(5, "[SERVER]  SrvCreateNewGame:      Client %d '%s' created game %d '%s'", dwClientId, szPlrName, (int)ptGame->wGameId, szGameName);
}

void __fastcall GameExchangePlayers(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hNewUnit;
	CLIENT *ptOther;
	UNIT *hUnit;
	INVLISTNODE *pNode;
	DWORD dwItem;

	hNewUnit = ClientGetPlayerUnit(ptClient, FALSE);
#line 944
	D2ASSERT(hNewUnit);
	for (ptOther = ptGame->ptClientList; ptOther; ptOther = ptOther->ptNextInGame)
	{
		if (ptOther == ptClient)
			continue;
		hUnit = ClientGetPlayerUnit(ptOther, FALSE);
		if (!hUnit)
			continue;
		SCmdSendPlayer(ptClient, hUnit, ptOther);
		SCmdSendPlayer(ptOther, hNewUnit, ptClient);
		if (!hUnit->ptInventory)
			continue;
		for (pNode = (INVLISTNODE *)INVENTORYGetTrackedListHead(hUnit->ptInventory); pNode; pNode = (INVLISTNODE *)INVENTORYNodeGetTrackedNext(pNode))
		{
			dwItem = (DWORD)(UNIT *)INVENTORYNodeGetTrackedKey(pNode);
			if (dwItem != (DWORD)-1)
				SCmdSendCorpse(ptClient, hUnit->dwId, dwItem, 1);
		}
	}
	SCmdSendPlayer(ptClient, hNewUnit, ptClient);
	ArenaSendTagsOnJoin(ptGame, ptClient);
}

void __fastcall GameSendRosterRemoveToAll(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hUnit;
	CLIENT *ptOther;

	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (!hUnit)
		return;
	for (ptOther = ptGame->ptClientList; ptOther; ptOther = ptOther->ptNextInGame)
		if (ptOther->dwState == 4)
			SCmdSendRosterRemove(ptOther, hUnit->dwId);
}

BOOL __fastcall GameValidateJoinAct(DWORD dwClientId)
{
	if (!ClientsIsInState(dwClientId, 1))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINACT>  CLIENT:%d  ERROR: Invalid state to join act.", dwClientId);
		GameLog(5, "[SERVER]  SrvVerifyJoinAct:      *** Client %d in invalid state ***", dwClientId);
		return FALSE;
	}
	return TRUE;
}

void __stdcall GameDropClient(DWORD dwClientId, const char *pszFile, int nLine)
{
	GAME *ptGame;

	ptGame = GameLockByClient(dwClientId);
	if (ptGame)
	{
		if (ClientsIsInGame(ptGame, dwClientId))
			ClientsRemove(ptGame, dwClientId, TRUE);
		GameUnlock(ptGame);
	}
	D2NetServerHackList(dwClientId, pszFile, nLine);
}

void __fastcall GameRemoveClient(GAME *ptGame, DWORD dwClientId, const char *pszFile, int nLine)
{
	if (ptGame && ClientsIsInGame(ptGame, dwClientId))
		ClientsRemove(ptGame, dwClientId, TRUE);
	D2NetServerHackList(dwClientId, pszFile, nLine);
}

void __fastcall GameOnJoinAct(DWORD dwClientId)
{
	GAME *ptGame;
	CLIENT *ptClient;
	int nError;

	ptGame = GameLockByClient(dwClientId);
	if (!ptGame)
		return;
	ptClient = ClientsFindInGame(ptGame, dwClientId);
	nError = ClientLoadCharacter(ptClient, ptGame, 1, 0, 0, 0);
	if (nError)
	{
		SCmdSendJoinError(dwClientId, nError);
		ClientsRemove(ptGame, dwClientId, TRUE);
#line 1098
		D2NetServerHackList(dwClientId, D2_THIS_FILE, __LINE__);
		GameUnlock(ptGame);
		return;
	}
	GameEnterAct(ptGame, ptClient);
	GameUnlock(ptGame);
}

extern BOOL GameIsValidPlayerName(const char *psz);
__inline BOOL GameIsValidPlayerName(const char *psz)
{
	int nLength;
	BOOL bSeparator;
	BOOL bValid;

	bSeparator = FALSE;
	nLength = 0;
	bValid = FALSE;
	while (nLength < 16)
	{
		switch (*psz++)
		{
		case '\0':
			bValid = nLength != 0;
			goto lChecked;
		case '\'':
		case '-':
		case '_':
			if (bSeparator || !nLength || !*psz)
				goto lChecked;
			bSeparator = TRUE;
		case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G': case 'H': case 'I': case 'J':
		case 'K': case 'L': case 'M': case 'N': case 'O': case 'P': case 'Q': case 'R': case 'S': case 'T':
		case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z':
		case 'a': case 'b': case 'c': case 'd': case 'e': case 'f': case 'g': case 'h': case 'i': case 'j':
		case 'k': case 'l': case 'm': case 'n': case 'o': case 'p': case 'q': case 'r': case 's': case 't':
		case 'u': case 'v': case 'w': case 'x': case 'y': case 'z':
			break;
		default:
			goto lChecked;
		}
		nLength++;
	}
lChecked:
	return bValid;
}

BOOL __fastcall GameJoin(DWORD dwClientId, WORD wGameId, BYTE bClass, BYTE *pbData, DWORD dwToken, char *szName, DWORD *pdwResult, BYTE bLocale)
{
	char *szPlayer;
	char szInGame[16];

	szPlayer = (char *)pbData;
	if (!ArenaStringIsTerminated(szPlayer, 16))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  CLIENT:%d  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Player Name", dwClientId, (int)wGameId, dwToken);
		GameLog(5, "[SERVER]  SrvVerifyJoinGame:     *** Invalid player name for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (bLocale >= 13)
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  CLIENT:%d  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Locale Enum", dwClientId, (int)wGameId, dwToken);
		GameLog(5, "[SERVER]  SrvVerifyJoinGame:     *** Invalid locale enum for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (!ClientsIdIsFree(dwClientId, szInGame))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Already in a Game", szName, szPlayer, (int)wGameId, dwToken);
		GameLog(5, "[SERVER]  SrvVerifyJoinGame:     *** Client %d '%s' already in game '%s' ***", dwClientId, szPlayer, szInGame);
		return FALSE;
	}
	if (!ClientsNameIsFree(szPlayer, szInGame))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Already in a Game", szName, szPlayer, (int)wGameId, dwToken);
		GameLog(5, "[SERVER]  SrvVerifyJoinGame:     *** Client %d '%s' already in game '%s' ***", dwClientId, szPlayer, szInGame);
		return FALSE;
	}
	if (!GameFindById(wGameId))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Game ID", szName, szPlayer, (int)wGameId, dwToken);
		GameLog(5, "[SERVER]  SrvVerifyJoinGame:     *** Invalid gameId %d given to client %d '%s' ***", (int)wGameId, dwClientId, szPlayer);
		return FALSE;
	}
	if (bClass >= GAME_NUMCLASSES)
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Player Class", szName, szPlayer, (int)wGameId, dwToken);
		GameLog(5, "[SERVER]  SrvVerifyJoinGame:     *** Invalid player class %d for client %d '%s' ***", (int)bClass, dwClientId, szPlayer);
		return FALSE;
	}
	if (!GameIsValidPlayerName((char *)pbData))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Player Name", szName, (char *)pbData, (int)wGameId, dwToken);
		GameLog(5, "[SERVER]  SrvVerifyJoinGame:     *** Invalid player name for client %d '%s' ***", dwClientId, szPlayer);
		return FALSE;
	}
	if (!(ptEventCallbackTable))
		return TRUE;
#line 1322
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpFindPlayerToken), "ptEventCallbackTable->fpFindPlayerToken");
	if (!((BOOL (__fastcall *)(char *, DWORD, int, char *, DWORD *))ptEventCallbackTable->fpFindPlayerToken)((char *)pbData, dwToken, wGameId, szName, pdwResult))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_JOINGAME>  ACCT:%s  CLIENT:%s  GAMEID:%d  TOKEN:%x  " "ERROR: Invalid Token", szName, (char *)pbData, (int)wGameId, dwToken);
		GameLog(5, "[SERVER]  SrvVerifyJoinGame:     *** Invalid player token %d for client %d '%s' ***", dwToken, dwClientId, szPlayer);
		return FALSE;

	}
	return TRUE;
}

static __inline void GameEndClient(DWORD dwClientId)
{
	SCmdSendSysGameEnd(dwClientId);
	D2NetServerClose(dwClientId);
}

void __fastcall GameJoinDone(DWORD dwClientId, WORD wGameId, BYTE bClass, BYTE *pbData, char *szName, DWORD dwResult, BYTE bLocale)
{
	GAME *ptGame;
	CLIENT *ptClient;
	DWORD dwGame;
	GAMEPLAYERMSG tMsg;

#line 1351
	D2ASSERT(sgptGameDataTbl);
	dwGame = GameFindById(wGameId);
	if (!dwGame)
	{
		GameLog(5, "[SERVER]  SrvJoinGame:           *** Game %d does not exist (client %d '%s') ***", (int)wGameId, dwClientId, (char *)pbData);
		return;
	}
	ptGame = GameLockByHandle(dwGame);
	if (!ptGame)
	{
		GameLog(5, "[SERVER]  SrvJoinGame:           *** Failed to lock game %d (client %d '%s') ***", (int)wGameId, dwClientId, (char *)pbData);
		return;
	}
	D2NetServerSetValue(dwClientId, dwGame);
	ptClient = ClientsNew(ptGame, dwClientId, bClass, (char *)pbData, szName, dwResult, bLocale);
	if (!ptClient)
	{
		if (ptEventCallbackTable && ptEventCallbackTable->fpUnlockDatabaseCharacter)
		{
			GameLog(5, "[SERVER]  SrvJoinGame:           *** Unable to add client %d '%s' to game %d (unlocking character)", dwClientId, (char *)pbData, (int)wGameId);
#line 1381
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpUnlockDatabaseCharacter), "ptEventCallbackTable->fpUnlockDatabaseCharacter");
			((PFNUNLOCKDATABASECHARACTER)ptEventCallbackTable->fpUnlockDatabaseCharacter)(&ptGame->dwDatabase, (char *)pbData);
		}
		GameUnlock(ptGame);
		GameEndClient(dwClientId);
		return;
	}
	SCmdSendGameFlags(ptClient, S2C_SET_ENVIRONMENT_STATE, ptGame);
	SCmdSendCmd(ptClient, S2C_IGNORED_00);
	ClientSetState(ptClient, 1);
	GameLog(5, "[SERVER]  sSrvSendGameInit:      Sent game init to client %d '%s' for game %d '%s'", ptClient->dwClientId, ptClient->szName, (int)ptGame->wGameId, ptGame->szGameName);
	ptClient->bAct = (BYTE)sgdwStartAct;
	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = 2;
	tMsg.bColor = 4;
	tMsg.dwArg = 0;
	tMsg.szAccount[0] = '\0';
	if (szName && strlen(szName))
	{
		SStrCopy(tMsg.szAccount, szName, 16);
		tMsg.szAccount[15] = '\0';
	}
	SStrCopy(tMsg.szName, ptClient->szName, 16);
	PlrMsgSendSystemMsgAll(ptGame, &tMsg);
	GameLog(5, "[SERVER]  SrvJoinGame:           client %d '%s' joined game %d '%s'", dwClientId, (char *)pbData, (int)wGameId, ptGame->szGameName);
	GameUnlock(ptGame);
	if (ptEventCallbackTable && ptEventCallbackTable->fpGetDatabaseCharacter)
	{
#line 1416
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpGetDatabaseCharacter), "ptEventCallbackTable->fpGetDatabaseCharacter");
		((PFNGETDATABASECHARACTER)ptEventCallbackTable->fpGetDatabaseCharacter)(&ptGame->dwDatabase, (char *)pbData, dwClientId);
		ClientSetDataRequested(ptClient);
	}
	else
		SCmdSendCmd(ptClient, S2C_PING_CHALLENGE);
}

#line 1429
void __fastcall GameFree(DWORD dwGame, GAME *ptGame)
{
	CRITICAL_SECTION *ptLock;
	int i;

	if (ptGame)
		GameLog(5, "[SERVER]  SrvFreeGame:           freeing game %d '%s'", (int)ptGame->wGameId, ptGame->szGameName);
	FogEnterCriticalSection(&sgtGameListLock, __LINE__);
	for (i = 0; i < GAME_MAXGAMES; i++)
		if (hGameArray[i] == dwGame)
			hGameArray[i] = 0;
	LeaveCriticalSection(&sgtGameListLock);
	MonsterRegionFreeLevelPopulation(ptGame->pMemPool, (MONPOPRECORD **)&ptGame->pMonRegions);
	ObjectRgnFree(ptGame);
	GuildsFree(ptGame);
	QuestsFree(ptGame);
	SUnitProxyFree(ptGame);
	ClientsFreeAll(ptGame);
	LevelFreeGameUnits(ptGame);
	SUnitInactiveFreeAll(ptGame);
	ITEMSFreeUniqueLists(ptGame);
	EventListFree(ptGame);
	PartySystemFree(ptGame);
	ArenaFree(ptGame);
	for (i = 0; i < NUM_ACTS; i++)
	{
		if (ptGame->ptAct[i])
		{
			DungeonFreeAct(ptGame->ptAct[i]);
			ptGame->ptAct[i] = NULL;
		}
	}
	if (ptGame->pMemPool)
		MemPoolSystemDestroy(ptGame->pMemPool);
	LeaveCriticalSection(ptGame->ptLock);
	ptLock = ptGame->ptLock;
	ptGame->ptLock = NULL;
	DeleteCriticalSection(ptLock);
#line 1504
	D2FREEPOOL(NULL, ptLock);
}

BOOL __fastcall GameValidateEndGame(DWORD dwClientId)
{
	if (!ClientsIsInState(dwClientId, 4))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_ENDGAME>  CLTID:%d  REASON:Tried to end game they weren't in.", dwClientId);
		GameLog(5, "[SERVER]  SrvVerifyEndGame:      *** Client %d not in a game? ***", dwClientId);
		return FALSE;
	}
	return TRUE;
}

void __fastcall GameSaveClientAndReport(CLIENT *ptLeaving, GAME *ptGame)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	UNIT *hUnit;
	void **ppfnReport;

	hUnit = ClientGetPlayerUnit(ptLeaving, FALSE);
	if (!hUnit)
		return;
	if (!PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptLeaving)))
		return;
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		hUnit = ClientGetPlayerUnit(ptClient, FALSE);
		if (!hUnit)
			continue;
		if (ptClient != ptLeaving)
			PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptClient));
		if (!ptEventCallbackTable)
			continue;
		ppfnReport = &ptEventCallbackTable->pfnReportPlayer;
		if (!*ppfnReport)
			continue;
		((PFNCALLBACK28)*ppfnReport)(ClientGetName(ptClient), (WORD)hUnit->dwClassId, StatsUnitGetBaseValue(hUnit, 12), (DWORD)StatsUnitGetBaseValue(hUnit, 13), ClientGetFlags(ptClient), ptClient->adwField158New);
	}
	GuildsSave(ptGame);
}

void __fastcall GameReportPlayers(GAME *ptGame)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	UNIT *hUnit;
	void **ppfnReport;

	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		hUnit = ClientGetPlayerUnit(ptClient, FALSE);
		if (!hUnit)
			continue;
		PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptClient));
		if (!ptEventCallbackTable)
			continue;
		ppfnReport = &ptEventCallbackTable->pfnReportPlayer;
		if (!*ppfnReport)
			continue;
		((PFNCALLBACK28)*ppfnReport)(ClientGetName(ptClient), (WORD)hUnit->dwClassId, StatsUnitGetBaseValue(hUnit, 12), (DWORD)StatsUnitGetBaseValue(hUnit, 13), ClientGetFlags(ptClient), ptClient->adwField158New);
	}
	GuildsSave(ptGame);
}

void __fastcall GameLeaveClient(CLIENT *ptClient, DWORD bReason)
{
	GAME *ptGame;
	DWORD dwClientId;
	GAMEPLAYERMSG tMsg; (void)((int)ptClient + (int)ptClient);

	if (!ptClient)
		return;
	ptGame = ClientGetGame(ptClient);
	dwClientId = ClientGetId(ptClient);
	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = bReason;
	tMsg.bColor = 4;
	tMsg.dwArg = 0;
	ClientGetAccount(ptClient, tMsg.szAccount);
	tMsg.szAccount[15] = '\0';
	SStrCopy(tMsg.szName, ClientGetName(ptClient), 16);
	PlrMsgSendSystemMsgAll(ptGame, &tMsg);
	GameLog(5, "[SERVER]  SrvDisconnectClient:   disconnect client %d '%s' from game %d '%s'", dwClientId, tMsg.szName, (int)ptGame->wGameId, ptGame->szGameName);
	ClientsRemove(ptGame, ClientGetId(ptClient), TRUE);
	GameEndClient(dwClientId);
}

void __fastcall GameOnDisconnect(DWORD dwClientId, DWORD bReason)
{
	GAME *ptGame;
	CLIENT *ptClient;

	if (!dwClientId)
		return;
	ptGame = GameLockByClient(dwClientId);
	if (ptGame)
	{
		ptClient = ClientsFindInGame(ptGame, dwClientId);
		GameLeaveClient(ptClient, bReason);
		GameUnlock(ptGame);
	}
	else
		GameLog(5, "[SERVER]  SrvDisconnectClientById: *** failed to disconnect client %d ***", dwClientId);
}

BOOL __stdcall GameDisconnectByName(const char *szName, DWORD bReason)
{
	DWORD dwClientId;

	dwClientId = ClientsGetIdByName(szName);
	if (!dwClientId)
		return FALSE;
	GameOnDisconnect(dwClientId, bReason);
	return TRUE;
}

void __stdcall GameKickClient(DWORD dwClientId)
{
	GAME *ptGame;
	CLIENT *ptClient;
	GAMEPLAYERMSG tMsg;

	if (!dwClientId)
		return;
	ptGame = GameLockByClient(dwClientId);
	if (!ptGame)
		return;
	ptClient = ClientsFindInGame(ptGame, dwClientId);
	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = 0;
	tMsg.bColor = 4;
	tMsg.dwArg = 0;
	tMsg.szAccount[0] = '\0';
	SStrCopy(tMsg.szName, ClientGetName(ptClient), 16);
	PlrMsgSendSystemMsgAll(ptGame, &tMsg);
	ClientsRemove(ptGame, ClientGetId(ptClient), TRUE);
	GameUnlock(ptGame);
}

static __inline void GameFlushClientData(GAME *ptGame, CLIENT *ptClient)
{
	if (ptGame->bGameType == 1 || ptGame->bGameType == 2)
		while (ClientTestDataSending(ptClient))
			GameSendClientData(ptClient);
}

void __fastcall GameFlushClients(GAME *ptGame)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	UNIT *hUnit;

	if (ptGame->bGameType != 1 && ptGame->bGameType != 2)
		return;
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		hUnit = ClientGetPlayerUnit(ptClient, FALSE);
		if (!hUnit)
			continue;
		PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptClient));
		GameFlushClientData(ptGame, ptClient);
	}
}

void __fastcall GameSendClientData(CLIENT *ptClient)
{
	GAMEDATAPIECE *ptPiece;
	BYTE *pbFrom;
	BYTE *pbTo;
	int nLength;
	int i;

	if (!ClientTestDataSending(ptClient))
		return;
	if (ptClient->dwSendDelay)
	{
		ptClient->dwSendDelay--;
		return;
	}
	pbFrom = ptClient->pbBuffer + ptClient->dwBufferSent;
	nLength = ptClient->nBufferUsed - ptClient->dwBufferSent;
	ptClient->dwSendDelay = 5;
	if (nLength > 255)
		nLength = 255;
#line 1531
	ptPiece = (GAMEDATAPIECE *)D2ALLOCPOOL(ptClient->ptGame->pMemPool, sizeof(GAMEDATAPIECE));
	ptPiece->bCmd = 171;
	ptPiece->bLength = (BYTE)nLength;
	if (!ptClient->dwBufferSent)
		ptPiece->bFirst = 1;
	else
		ptPiece->bFirst = 0;
	ptPiece->dwTotal = ptClient->nBufferUsed;
	pbTo = ptPiece->abData;
	for (i = 0; i < nLength; i++)
		*pbTo++ = *pbFrom++;
	if (D2NetServerSend(0, ptClient->dwClientId, (const BYTE *)ptPiece, nLength + 7))
	{
		ptClient->dwBufferSent += nLength;
		if (ptClient->dwBufferSent == (DWORD)ptClient->nBufferUsed)
			ClientFreeBuffer(ptClient);
		ptClient->nSendErrors = 0;
	}
	else
		ptClient->nSendErrors++;
#line 1560
	D2FREEPOOL(ptClient->ptGame->pMemPool, ptPiece);
}

void __fastcall GameOnEndGame(DWORD dwClientId, BOOL bNotify)
{
	GAME *ptGame;
	CLIENT *ptClient;
	DWORD dwAll;
	GAMEPLAYERMSG tMsg;

	ptGame = GameLockByClient(dwClientId);
	if (!ptGame)
	{
		GameLog(5, "[SERVER]  SrvEndGame: Client %d was not in any game", dwClientId);
		return;
	}
	ptClient = ClientsFindInGame(ptGame, dwClientId);
	dwAll = ClientIsHost(ptClient);
	if (dwAll || ptGame->bGameType)
		GameReportPlayers(ptGame);
	while (ptClient)
	{
		SCmdSendCmd(ptClient, S2C_ACT_LEAVE);
		GameFlushClientData(ptGame, ptClient);
		SCmdSendCmd(ptClient, S2C_UI_STATE_GATE);
		SCmdSendSysGameEnd(dwClientId);
		GameSendClientUpdates(ptGame, ptClient, FALSE, 0);
		tMsg.bCmd = S2C_ROSTER_EVENT;
		tMsg.bEvent = 3;
		tMsg.bColor = 4;
		tMsg.dwArg = 0;
		ClientGetAccount(ptClient, tMsg.szAccount);
		tMsg.szAccount[15] = '\0';
		SStrCopy(tMsg.szName, ClientGetName(ptClient), 16);
		ClientsRemove(ptGame, dwClientId, !dwAll);
		if (bNotify)
			PlrMsgSendSystemMsgAll(ptGame, &tMsg);
		GameLog(5, "[SERVER]  SrvEndGame: Disconnect %d '%s' from game %d '%s'", dwClientId, tMsg.szName, (int)ptGame->wGameId, ptGame->szGameName);
		if (dwAll)
		{
			ptClient = ClientsGetFirst(ptGame);
			if (ptClient)
				dwClientId = ClientGetId(ptClient);
		}
		else
			ptClient = NULL;
	}
	GuildsSave(ptGame);
	GameUnlock(ptGame);
	if (ptGame->bGameType == 1 || ptGame->bGameType == 2)
		Sleep(100);
	D2NetServerClose(dwClientId);
}

void __fastcall GameDropHost(GAME *ptsGame, CLIENT *ptClient)
{
	CLIENT *ptFound;

	ptFound = NULL;
	GameForEachClient(ptsGame, (void (__fastcall *)(CLIENT *, void *))GameFindHostClient, &ptFound);
	if (ptFound)
	{
		GameOnEndGame(ClientGetId(ptFound), 0);
		return;
	}
	if (!ptClient)
	{
		ptFound = NULL;
		GameForEachClient(ptsGame, (void (__fastcall *)(CLIENT *, void *))GameFindFirstClient, &ptFound);
		if (ptFound)
			GameOnEndGame(ClientGetId(ptFound), 0);
		return;
	}
	GameOnEndGame(ClientGetId(ptClient), 0);
}

void __fastcall GameFindHostClient(CLIENT *ptClient, CLIENT **pptFound)
{
	if (ClientIsHost(ptClient))
		*pptFound = ptClient;
}

void __fastcall GameFindFirstClient(CLIENT *ptClient, CLIENT **pptFound)
{
	if (!*pptFound)
		*pptFound = ptClient;
}

BOOL __fastcall GameValidateDisconnect(DWORD dwClientId)
{
	char szName[16];

	if (!ClientsIdIsFree(dwClientId, szName))
	{
		GameLog(3, "[HACKLIST] <D2CLTSYS_DISCONNECT>  CLTID:%d  REASON:Not in game", dwClientId);
		return FALSE;
	}
	return TRUE;
}

#pragma pack(push, 1)
struct WATCHDOGMSG
{
	DWORD		hSocket;
	BYTE		bCmd;
	BYTE		bType;
};

struct WATCHERINFOMSG
{
	BYTE		bType;
	DWORD		adwStats[10];
	char		szDescription[128];
	DWORD		adwCounts[6];
	DWORD		adwField0C0New[8];
	DWORD		dwField0E0New;
	DWORD		adwField0BCNew[4];
	WORD		wField0CCNew;
	BYTE		abField0CENew[20];
	BYTE		abUnused[90];
};
#pragma pack(pop)

void __fastcall GameWatchdogMessage(WATCHDOGMSG *ptMsg, int nLength)
{
	DWORD hSocket;
	BYTE abReply[16];
	char szAddress[16];
	WATCHERINFOMSG tPacket;
	WATCHERINFO tInfo;
	int nSize;

	if (!ptEventCallbackTable)
		return;
	hSocket = ptMsg->hSocket;
	switch (ptMsg->bType)
	{
	case 250:
		D2NetServerGetAddress(hSocket, szAddress, sizeof(szAddress));
		abReply[0] = 250;
		D2NetServerSend(2, hSocket, abReply, sizeof(abReply));
		return;
	case 251:
		D2NetServerGetAddress(hSocket, szAddress, sizeof(szAddress));
		abReply[0] = 251;
		D2NetServerSend(2, hSocket, abReply, sizeof(abReply));
		D2NetServerClose(hSocket);
		return;
	case 252:
		D2NetServerGetAddress(hSocket, szAddress, sizeof(szAddress));
		abReply[0] = 252;
		D2NetServerSend(2, hSocket, abReply, sizeof(abReply));
		return;
	case 1:
	case 253:
		if (!ptEventCallbackTable->pfnGetWatcherInfo || !ptEventCallbackTable->fpServerLogMessage)
			return;
		ptEventCallbackTable->pfnGetWatcherInfo(&tInfo);
		tPacket.bType = ptMsg->bType;
		tPacket.adwStats[0] = tInfo.adwStats[0];
		tPacket.adwStats[1] = tInfo.adwStats[1];
		tPacket.adwStats[2] = tInfo.adwStats[2];
		tPacket.adwStats[3] = tInfo.adwStats[3];
		tPacket.adwStats[4] = tInfo.adwStats[4];
		tPacket.adwStats[5] = tInfo.adwStats[5];
		tPacket.adwStats[6] = tInfo.adwStats[6];
		tPacket.adwStats[7] = tInfo.adwStats[7];
		tPacket.adwStats[8] = tInfo.adwStats[8];
		tPacket.adwStats[9] = tInfo.adwStats[9];
		SStrCopy(tPacket.szDescription, tInfo.szDescription, sizeof(tPacket.szDescription));
		tPacket.adwCounts[0] = tInfo.adwCounts[0];
		tPacket.adwCounts[1] = tInfo.adwCounts[1];
		tPacket.adwCounts[2] = tInfo.adwCounts[2];
		tPacket.adwCounts[3] = tInfo.adwCounts[3];
		tPacket.adwCounts[4] = tInfo.adwCounts[4];
		tPacket.adwCounts[5] = tInfo.dwCount5;
		memcpy(tPacket.adwField0C0New, tInfo.adwField0C0New, sizeof(tPacket.adwField0C0New));
		tPacket.dwField0E0New = tInfo.dwField0E0New;
		tPacket.adwField0BCNew[0] = tInfo.dwInfo0BC;
		tPacket.adwField0BCNew[1] = tInfo.dwInfo0C0;
		tPacket.adwField0BCNew[2] = tInfo.dwInfo0C4;
		tPacket.adwField0BCNew[3] = tInfo.dwInfo0C8;
		tPacket.wField0CCNew = tInfo.wInfo0CC;
		memcpy(tPacket.abField0CENew, tInfo.abInfo0CE, sizeof(tPacket.abField0CENew));
		memset(tPacket.abUnused, 0, sizeof(tPacket.abUnused));
		switch (tPacket.bType)
		{
		case 1:
			nSize = sizeof(tPacket);
			break;
		default:
			nSize = 189;
			break;
		}
		D2NetServerSend(2, hSocket, (const BYTE *)&tPacket, nSize);
		return;
	}
}

DWORD __stdcall GameProcessMessages(void)
{
	LARGE_INTEGER liEnd;
	LARGE_INTEGER liStart;
	BYTE abMessage[512];
	int nLength;
	BOOL bAny;

	bAny = FALSE;
	QueryPerformanceCounter(&liStart);
	while (1)
	{
		nLength = D2NetServerReceiveSystemMessage(abMessage, sizeof(abMessage));
		if (nLength == -1)
			break;
		bAny = TRUE;
		ProcessCltSysMessage((SRVMSG *)abMessage, nLength);
	}
	while (1)
	{
		nLength = D2NetServerReceiveClientCommand(abMessage, sizeof(abMessage));
		if (nLength == -1)
			break;
		bAny = TRUE;
		ProcessClientMessage((SRVMSG *)abMessage, nLength);
	}
	while (1)
	{
		nLength = D2NetServerReceiveOtherMessage(abMessage, sizeof(abMessage));
		if (nLength == -1)
			break;
		bAny = TRUE;
		GameWatchdogMessage((WATCHDOGMSG *)abMessage, nLength);
	}
	if (bAny)
	{
		QueryPerformanceCounter(&liEnd);
		liStart.QuadPart = liEnd.QuadPart - liStart.QuadPart;
	}
	else
		liStart.QuadPart = 0;
	return liStart.LowPart;
}

void __fastcall GameRespawnRoom(GAME *ptGame, GAMEROOM *hRoom)
{
	BOOL bManual;
	DWORD i;

	MonsterSpawnCritter(ptGame, hRoom);
	if (!(hRoom->dwFlags & 1))
	{
		bManual = FALSE;
		if (ptGame->nRespawnRooms < GAME_MAXRESPAWNS)
		{
			for (i = 0; i < ptGame->nRespawnRooms; i++)
			{
				if (ptGame->ahRespawnRooms[i] == hRoom)
				{
					OutputDebugStringA("Oh yeah, we got some o'that respawing action. " "Going to manual override.\n");
#line 2225
					D2WARN("Respawn: Get Kemmer");
					ptGame->ahRespawnRooms[ptGame->nRespawnRooms] = hRoom;
					ptGame->nRespawnRooms++;
					bManual = TRUE;
					break;
				}
			}
		}
		if (!bManual)
		{
			SUnitSpawnRoomPresets(ptGame, hRoom);
			SUnitInactiveRestoreRoom(ptGame, hRoom);
			ObjectPopulateRoom(ptGame, hRoom);
			MonsterPopulateRoom(ptGame, hRoom);
		}
		hRoom->dwFlags |= 1;
		DungeonRoomSetPopulated(hRoom, 1);
		return;
	}
	if (!DungeonRoomTestPopulated(hRoom))
	{
		SUnitInactiveRestoreRoom(ptGame, hRoom);
		DungeonRoomSetPopulated(hRoom, 1);
	}
}

void __fastcall ITEMSModeUpdateCharms(GAME *ptGame, UNIT *hUnit, BOOL fChanged);

void __fastcall GameUpdateEnvironment(GAME *ptGame)
{
	SCMDENVPACKET tPacket;
	CLIENT *ptClient;
	UNIT *hUnit;
	int nCycle;
	int nAngle;
	BOOL fAlt;
	int i;

	for (i = 0; i < NUM_ACTS; i++)
	{
		if (!ptGame->ptAct[i] || !EnvTickCycle(ptGame->ptAct[i], i))
			continue;
		EnvGetState(ptGame->ptAct[i], &nCycle, &nAngle, &fAlt);
		tPacket.bCmd = S2C_ROOM_OP;
		tPacket.dwCycle = nCycle;
		tPacket.dwAngle = nAngle;
		tPacket.bAlt = (BYTE)fAlt;
		for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptClient->ptNextInGame)
		{
			hUnit = ClientGetPlayerUnit(ptClient, FALSE);
			if (!hUnit)
				continue;
			ITEMSModeUpdateCharms(ptGame, hUnit, TRUE);
			if (ptClient->dwState == 4 && ptClient->bAct == i)
				SCmdSendEnv(ptClient, &tPacket);
		}
	}
}

void __fastcall GameUpdate(GAME *ptGame)
{
	GAMEROOM *hRoom;
	int i;

	GameCountFrame(ptGame);
#line 2259
	D2WARN(ptGame);
	for (i = 0; i < NUM_ACTS; i++)
	{
		if (!ptGame->ptAct[i] || !ptGame->ptAct[i]->dwRoomsAdded)
		{
			continue;
		}
		for (hRoom = (GAMEROOM *)DungeonActGetFirstRoom(ptGame->ptAct[i]); hRoom; hRoom = hRoom->ptActNext)
		{
			GameRespawnRoom(ptGame, hRoom);
		}
		ptGame->ptAct[i]->dwRoomsAdded = 0;
	}
	EventListRun(ptGame);
	GameUpdateClients(ptGame);
	LevelUpdateChangedUnits(ptGame);
	LevelFreeRoomNodes(ptGame);
	if (!(ptGame->nFrame % 20))
		QuestsUpdateTimers(ptGame);
	if (!(ptGame->nFrame % 12))
		GameReleaseRooms(ptGame);
	if (!(ptGame->nFrame % 11))
		GameFreeIdleLevels(ptGame);
}

__inline void GameCountFrame(GAME *ptGame)
{
	DWORD dwTick;
	DWORD dwElapsed;
	DWORD dwPoolSize;

	ptGame->nFrame++;
	if (ptGame->dwAbendTest == 1)
		*(BYTE *)0 = 0;
	else if (ptGame->dwAbendTest == 2)
		*(BYTE *)0xC0000001 = 0;
	else if (ptGame->dwAbendTest == 3)
	{
#line 2672
		D2ASSERT(0);
	}
	else if (ptGame->dwAbendTest == 4)
	{
#line 2676
		ErrorManagerAlloc(1879048192, D2_THIS_FILE, __LINE__, 0);
	}
	GameUpdateEnvironment(ptGame);
	dwTick = GetTickCount();
	dwElapsed = dwTick - ptGame->dwSecondTick;
	if (dwElapsed >= 1000)
	{
		ptGame->dwFramesPerSecond = ptGame->dwFrames * 1000 / dwElapsed;
		ptGame->dwFrames = 0;
		ptGame->dwSecondTick = dwTick;
		sgdwMeasuredFps = ptGame->dwFramesPerSecond;
		dwPoolSize = MemPoolSystemGetSize(ptGame->pMemPool);
		if (dwTick - sgdwPoolTick > 10000)
		{
			sgdwPoolTick = dwTick;
			sgdwMaxPoolSize = dwPoolSize;
		}
		else if (dwPoolSize > sgdwMaxPoolSize)
			sgdwMaxPoolSize = dwPoolSize;
	}
	ptGame->dwFrames++;
}

__inline void __fastcall GameReleaseRooms(GAME *ptGame)
{
	GAMEROOM *hRoom;
	GAMEROOM *hNext;
	int i;

	for (i = 0; i < NUM_ACTS; i++)
	{
		if (!ptGame->ptAct[i])
			continue;
		for (hRoom = (GAMEROOM *)DungeonActGetFirstRoom(ptGame->ptAct[i]); hRoom; hRoom = hNext)
		{
			hNext = hRoom->ptActNext;
			if ((int)DungeonRoomTickEmptyCounter(hRoom) <= 10)
				continue;
			if (!DungeonRoomCanRelease(ptGame->ptAct[i], hRoom))
				continue;
			GameReleaseRoomUnits(ptGame, hRoom);
			DungeonActRemoveRoom(ptGame->ptAct[i], hRoom);
		}
	}
}

static void __fastcall GameReleaseRoomUnits(GAME *ptGame, GAMEROOM *hRoom)
{
	UNIT *hUnit;
	UNIT *hNext;

	for (hUnit = hRoom->ptUnitFirst; hUnit; hUnit = hNext)
	{
		hNext = hUnit->ptRoomNext;
		SUnitInactiveRemoveUnit(ptGame, hUnit);
	}
}

static void __fastcall GameFreeIdleLevels(GAME *ptGame)
{
	int i;

	for (i = 0; i < NUM_ACTS; i++)
		if (ptGame->ptAct[i])
			DungeonActFreeIdleLevels(ptGame->ptAct[i]);
}

void __fastcall GameCheckHeartbeats(GAME *ptGame, BOOL *pbDropped)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	char *szName;
	DWORD dwNow;

	*pbDropped = FALSE;
	dwNow = GetTickCount();
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		if (!sgbHeartbeat || dwNow <= ptClient->dwTick)
			continue;
		if (!(ClientTestFlags(ptClient, 4) && dwNow - ptClient->dwTick > 10000 && ptClient->nPings > 10) && dwNow - ptClient->dwTick <= GAME_HEARTBEAT)
			continue;
		if (!ptEventCallbackTable)
			continue;
		szName = ClientGetName(ptClient);
		PlrSaveCharacter(ptGame, ClientGetPlayerUnit(ptClient, FALSE), szName);
		*pbDropped = TRUE;
		GameLog(5, "[DISCONNECT]  PLAYER:%s  REASON:Heartbeat Timeout", ClientGetName(ptClient));
		GameLeaveClient(ptClient, 0);
	}
	if (*pbDropped)
		GameReportPlayers(ptGame);
}

static int sgnFrameMs_nw80 = 1000 / sgnFps;

extern void GameStartFrame(DWORD dwNow, int nDelta, BOOL bLimit);
__inline void GameStartFrame(DWORD dwNow, int nDelta, BOOL bLimit)
{
	nDelta -= sgnFrameMs_nw80;
	if (bLimit && (DWORD)nDelta >= (DWORD)sgnFrameMs_nw80)
		nDelta = sgnFrameMs_nw80;
	sgdwLastFrameTime = dwNow - nDelta;
}

DWORD __stdcall GameUpdateAll(BOOL bLimit)
{
	LARGE_INTEGER aliTime[2];
	GAME *ptGame;
	DWORD dwGame;
	DWORD dwNow;
	int nDelta;
	BOOL bAny;
	int i;

	bAny = FALSE;
	QueryPerformanceCounter(&aliTime[1]);
	dwNow = timeGetTime() & 2147483647;
	if (!sgdwLastFrameTime)
		sgdwLastFrameTime = dwNow;
	nDelta = (int)(dwNow - sgdwLastFrameTime);
	if (nDelta < sgnFrameMs_nw80)
		return 0;
	GameStartFrame(dwNow, nDelta, bLimit);
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		bAny = TRUE;
		if (!sgbFixedRate)
		{
			if (ptGame->dwRateTick)
			{
				ptGame->dwRate = ((dwNow - ptGame->dwRateTick) << 10) / (DWORD)sgnFrameMs_nw80;
				if (ptGame->dwRate < 10)
					ptGame->dwRate = 10;
				else if (ptGame->dwRate > 2048)
					ptGame->dwRate = 2048;
			}
			ptGame->dwRateTick = dwNow;
		}
		else
			ptGame->dwRate = 1024;
		GameUpdate(ptGame);
		GameUnlock(ptGame);
	}
	if (bAny)
	{
		QueryPerformanceCounter(&aliTime[0]);
		aliTime[1].QuadPart = aliTime[0].QuadPart - aliTime[1].QuadPart;
	}
	else
		aliTime[1].QuadPart = 0;
	return aliTime[1].LowPart;
}

static void __fastcall GameUpdateClients(GAME *ptGame)
{
	CLIENT *ptClient;
	CLIENT *ptNext;
	CLIENT *ptFirst;
	UNIT *hUnit;
	BOOL bReport;
	BOOL bDropped;

	bReport = FALSE;
	bDropped = FALSE;
	if (!(ptGame->nFrame % 8192))
	{
		bReport = TRUE;
	}
	if (!ArenaTestRequiredFlag(ptGame))
	{
#line 2470
		D2FATAL("This should never happen! [sUpdateClients]");
	}
	GameCheckHeartbeats(ptGame, &bDropped);
	if (bReport && !bDropped)
	{
		GameReportPlayers(ptGame);
	}
	ptFirst = ptGame->ptClientList;
	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		switch (ptClient->dwState)
		{
		case 3:
			ClientUpdateRoom(ptGame, ptClient);
			if (!DungeonRoomNearAllFlagged(ptClient->hRoom))
			{
				break;
			}
			if (!ClientGetPlayerUnit(ptFirst, FALSE))
			{
				break;
			}
			SCmdSendCmd(ptClient, S2C_ACT_ENTER);
			ClientSetState(ptClient, 4);
			{
				UNIT *hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
				if (hPlayer)
				{
					ITEMSModeCheckEquipment(ptGame, hPlayer, FALSE, TRUE);
				}
			}
			GameExchangePlayers(ptGame, ptClient);
			PlayerListAddPlayer(ptGame, ClientGetPlayerUnit(ptClient, TRUE));
			if (!ptEventCallbackTable)
			{
				break;
			}
			hUnit = ClientGetPlayerUnit(ptFirst, FALSE);
			if (!hUnit || !ptEventCallbackTable->fpEnterGame)
			{
				break;
			}
#line 2539
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpEnterGame), "ptEventCallbackTable->fpEnterGame");
			((PFNENTERGAME)ptEventCallbackTable->fpEnterGame)(ptGame->wGameId, ptClient->szName, (WORD)hUnit->dwClassId, (DWORD)StatsUnitGetValue(hUnit, 12), 0);
			break;
		case 4:
			ClientUpdateRoom(ptGame, ptClient);
			break;
		case 5:
			ClientUpdateRoom(ptGame, ptClient);
			if (DungeonRoomNearAllFlagged(ptClient->hRoom))
			{
				SCmdSendCmd(ptClient, S2C_ACT_ENTER);
				ClientSetState(ptClient, 4);
				UNIT *hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
				if (hPlayer)
				{
					ITEMSModeCheckEquipment(ptGame, hPlayer, FALSE, TRUE);
				}
			}
			break;
		}
	}
}

static void GameSendClientState(CLIENT *ptClient)
{
	UNIT *hControl;
	DWORD *pdwUsed;
	BOOL fRoom;

	pdwUsed = (DWORD *)ClientGetQueueHead(ptClient);
	fRoom = FALSE;
	hControl = ClientGetPlayerUnit(ptClient, FALSE);
	if (!hControl)
		return;
	if (pdwUsed && (int)ptClient->dwUpdateFrames >= 10)
		fRoom = TRUE;
	if ((int)ptClient->dwUpdateFrames >= 20)
		fRoom = TRUE;
#line 2850
	D2ASSERT(UnitGetType ( hControl ) == UNIT_PLAYER);
	if (PlrMsgSendLifeMana(hControl, hControl, fRoom))
		ptClient->dwUpdateFrames = 0;
}

static void GameSendClientNear(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hControl;
	DWORD *pdwUsed;
	int nUpdateSize;

	pdwUsed = (DWORD *)ClientGetQueueHead(ptClient);
	if (!pdwUsed)
		return;
	hControl = ClientGetPlayerUnit(ptClient, FALSE);
	if (!hControl || (int)ptClient->dwUpdateFrames < 10)
		return;
#line 2870
	D2ASSERT(UnitGetType ( hControl ) == UNIT_PLAYER);
	nUpdateSize = (499 - (int)*pdwUsed) / 9;
	if (nUpdateSize > 0)
	{
#line 2880
		D2ASSERT(nUpdateSize <= MAX_UPDATES);
		ClientUpdateNearPlayers(ptClient, nUpdateSize);
		SCmdSendNearList(ptClient);
	}
}

void __fastcall GameSendClientUpdates(GAME *ptGame, CLIENT *ptClient, BOOL bUpdate, DWORD dwUnused)
{
	CLIENTNODE178 *ptNode;
	int nSent;
	BOOL bError;

#line 2902
	D2ASSERT(ptGame);
#line 2903
	D2ASSERT(ptClient);
	if (bUpdate && ptClient->dwState == 4)
	{
		if (sgbSendUpdates)
			GameSendClientNear(ptGame, ptClient);
		GameSendClientState(ptClient);
	}
	if (ptGame->bGameType == 1 || ptGame->bGameType == 2)
		GameSendClientData(ptClient);
	bError = FALSE;
	nSent = 0;
	while (!bError)
	{
		ptNode = ClientQueuePop(ptClient);
		if (!ptNode || !ptNode->nUsed)
			return;
		if (D2NetServerSend(1, ptClient->dwClientId, ptNode->abData, ptNode->nUsed))
		{
			ptNode->nUsed = 0;
			ptNode->ptNext = ptClient->ptFreeNodes;
			ptClient->ptFreeNodes = ptNode;
			ptClient->nSendErrors = 0;
			nSent++;
		}
		else
		{
			D2NetGetLastError();
			ptClient->nSendErrors++;
			bError = TRUE;
			ClientQueuePushFront(ptClient, ptNode);
			if (ptClient->nSendErrors >= 3)
			{
				GameLeaveClient(ptClient, 0);
				return;
			}
		}
		if ((ptGame->bGameType == 1 || ptGame->bGameType == 2) && nSent >= 3)
			return;
	}
}

void __fastcall GameSendAllClientUpdates(GAME *ptGame, DWORD dwArg)
{
	CLIENT *ptClient;
	CLIENT *ptNext;

	for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
	{
		ptNext = ptClient->ptNextInGame;
		GameSendClientUpdates(ptGame, ptClient, TRUE, dwArg);
	}
}

DWORD __stdcall GameSendAll(BOOL fUpdated, BOOL fFinal)
{
	LARGE_INTEGER aliTime[2];
	GAME *ptGame;
	DWORD dwGame;
	DWORD dwNow;
	BOOL bAny;
	int i;

	bAny = FALSE;
	QueryPerformanceCounter(&aliTime[1]);
	dwNow = GetTickCount();
	if (!fUpdated && !fFinal)
	{
		if (dwNow - sgdwLastSendTime < 40)
			return 0;
		sgdwLastSendTime = dwNow;
	}
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		bAny = TRUE;
		GameSendAllClientUpdates(ptGame, fUpdated);
		if (!ptGame->nNumClients)
		{
			if (!ptGame->dwEmptyTick)
				ptGame->dwEmptyTick = dwNow;
			if (dwNow - ptGame->dwEmptyTick > 300000 || (ptGame->nFrame > 1500 && ptGame->nFrame < 7500))
			{
				GameLog(5, "[SERVER]  Deleting game from SrvSendAllMsgs()");
				GameUnlock(ptGame);
				GameClose(dwGame);
				continue;
			}
		}
		else
			ptGame->dwEmptyTick = 0;
		GameUnlock(ptGame);
	}
	if (bAny)
	{
		QueryPerformanceCounter(&aliTime[0]);
		aliTime[1].QuadPart = aliTime[0].QuadPart - aliTime[1].QuadPart;
	}
	else
		aliTime[1].QuadPart = 0;
	return aliTime[1].LowPart;
}

GAME * __fastcall GameLockByClient(DWORD dwClientId)
{
	GAME *ptGame;

	ptGame = GameLockByHandle(D2NetServerGetValue(dwClientId));
	if (ptGame)
	{
		if (ClientsIsInGame(ptGame, dwClientId))
			return ptGame;
		GameUnlock(ptGame);
		return NULL;
	}
	return NULL;
}

void __fastcall GameUnlock(GAME *ptGame)
{
#line 3181
	D2ASSERT(ptGame);
#line 3182
	D2ASSERT(ptGame->ptLock != NULL);
	LeaveCriticalSection(ptGame->ptLock);
}

void __fastcall GameClose(DWORD dwGame)
{
	GAME *ptGame;
	int nLock;

	ptGame = sgptGameDataTbl->Lock(dwGame, &nLock, TRUE);
	if (!ptGame)
		return;
	if (ptEventCallbackTable)
	{
		if (ptEventCallbackTable->fpCloseGame)
		{
#line 3199
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpCloseGame), "ptEventCallbackTable->fpCloseGame");
			((void (__fastcall *)(DWORD))ptEventCallbackTable->fpCloseGame)(ptGame->wGameId);
		}
		GameLog(5, "[SERVER]  Close Game: %s", ptGame->szGameName);
	}
#line 3209
	D2ASSERT(ptGame->ptLock != NULL);
	FogEnterCriticalSection(ptGame->ptLock, __LINE__);
	GameFree(dwGame, ptGame);
	sgptGameDataTbl->DeleteLocked(ptGame, nLock);
}

GAME * __fastcall GameLockByHandle(DWORD dwGame)
{
	GAME *ptGame;
	int nLock;

	ptGame = sgptGameDataTbl->Lock(dwGame, &nLock, FALSE);
	if (ptGame != NULL)
	{
#line 3240
		D2ASSERT(ptGame != NULL);
		D2ASSERT(ptGame->ptLock != NULL);
		FogEnterCriticalSection(ptGame->ptLock, __LINE__);
		sgptGameDataTbl->ReleaseLock(nLock);
	}
	return ptGame;
}

BOOL __fastcall GameReturnTrue(DWORD dwClientId)
{
	return TRUE;
}

void __fastcall GameSendGameList(DWORD dwClientId)
{
	GAME *ptGame;
	DWORD dwGame;
	WORD wGameId;
	WORD wNumClients;
	char szName[16];
	int i;

	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		wNumClients = (WORD)ptGame->nNumClients;
		wGameId = ptGame->wGameId;
		SStrCopy(szName, ptGame->szGameName, 2147483647);
		GameUnlock(ptGame);
		LevelSendSysPlayer(dwClientId, wGameId, wNumClients, szName);
	}
	LevelSendSysPlayer(dwClientId, 65535, 0, "");
}

BOOL __fastcall GameReceiveDataChunk(DWORD dwClientId, SRVPACKET *ptPacket)
{
	return ClientsAppendData(dwClientId, ptPacket->t5.abData, ptPacket->t5.bLength, ptPacket->t5.dwTotal, FALSE);
}

void __cdecl GameCloseAll(void)
{
	GAME *ptGame;
	CLIENT *ptClient;
	CLIENT *ptNext;
	UNIT *hUnit;
	DWORD dwGame;
	int i;

	TaskFreeQueues();
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame)
			continue;
		ptGame = GameLockByHandle(dwGame);
#line 3348
		D2ASSERT(ptGame);
		for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
		{
			SCmdSendSysGameEnd(ptClient->dwClientId);
			ptNext = ptClient->ptNextInGame;
			hUnit = ClientGetPlayerUnit(ptClient, FALSE);
			PlrSaveCharacter(ptGame, hUnit, ClientGetName(ptClient));
			GameFlushClientData(ptGame, ptClient);
			SCmdSendPumpEndNow(ptClient->dwClientId);
			ClientsRemove(ptGame, ptClient->dwClientId, FALSE);
		}
		GuildsSave(ptGame);
		GameLog(5, "[SERVER]  Deleting game from SrvEndAllGames()");
		GameUnlock(ptGame);
		GameClose(dwGame);
	}
}

int __cdecl GameGetCount(void)
{
	int nGames;
	int i;

	nGames = 0;
	for (i = 0; i < GAME_MAXGAMES; i++)
		if (hGameArray[i])
			nGames++;
	return nGames;
}

void __stdcall GameGetClientCounts(WORD *pwCounts, int nMax)
{
	int i;
	GAME *ptGame;
	int nClients;

	memset(pwCounts, 0, (nMax + 1) * sizeof(WORD));
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		if (!hGameArray[i])
			continue;
		ptGame = GameLockByHandle(hGameArray[i]);
		if (!ptGame)
			continue;
		nClients = ptGame->nNumClients;
		GameUnlock(ptGame);
		if (nClients > nMax)
			nClients = nMax;
		pwCounts[nClients]++;
	}
}

void __stdcall GameGetAgeCounts(WORD *pwCounts, int nMax)
{
	int i;
	GAME *ptGame;
	int nSeconds;
	int nSlot;

	memset(pwCounts, 0, nMax * sizeof(WORD));
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		if (!hGameArray[i])
			continue;
		ptGame = GameLockByHandle(hGameArray[i]);
		if (!ptGame)
			continue;
		nSeconds = ptGame->nFrame / 25;
		GameUnlock(ptGame);
		nSlot = nSeconds / 300;
		if (nSlot >= nMax)
			nSlot = nMax - 1;
		pwCounts[nSlot]++;
	}
}

DWORD __cdecl GameGetFps(void)
{
	return sgdwMeasuredFps;
}

void __stdcall GameGetMemoryInfo(DWORD *pdwPoolSize, DWORD *pdwMaxPoolSize)
{
	*pdwPoolSize = MemPoolSystemGetSize(NULL);
	*pdwMaxPoolSize = sgdwMaxPoolSize;
}

int __stdcall GameGetNumClients(WORD wGameId)
{
	GAME *ptGame;
	int nNumClients;

	ptGame = GameLockByHandle(GameFindById(wGameId));
#line 3486
	D2ASSERT(ptGame);
	nNumClients = ptGame->nNumClients;
	GameUnlock(ptGame);
	return nNumClients;
}

static __inline int GameCountListUnitsI(UNIT **ppList)
{
	UNIT *hUnit;
	int nUnits;
	int j;

	nUnits = 0;
	for (j = 0; j < GAME_UNITBUCKETS; j++)
	{
		hUnit = ppList[j];
		if (hUnit)
		{
			nUnits++;
			for (hUnit = SUnitGetNextInList(hUnit); hUnit; hUnit = SUnitGetNextInList(hUnit))
				nUnits++;
		}
	}
	return nUnits;
}

BOOL __stdcall GameGetInfo(WORD wGameId, GAMEINFO *ptInfo)
{
	GAME *ptGame;
	UNIT **ppList;

	{
		DWORD dwGame = GameFindById(wGameId);
		ptGame = GameLockByHandle(dwGame);
	}
	if (!ptGame)
		return FALSE;
	ptInfo->dwGameId = ptGame->wGameId;
	ptInfo->dwSeed = ptGame->dwSeed;
	ptInfo->nNumClients = ptGame->nNumClients;
	ptInfo->dwNextPlayerId = ptGame->field_60;
	ptInfo->adwField2c[0] = ptGame->field_260;
	ptInfo->adwField2c[1] = ptGame->field_264;
	ptInfo->adwField2c[2] = ptGame->field_268;
	ptInfo->adwField2c[3] = ptGame->field_26c;
	ptInfo->adwField2c[4] = ptGame->field_270;
	ppList = ptGame->pUnitList[0];
	ptInfo->anUnits[0] = GameCountListUnitsI(ppList);
	ppList = ptGame->pUnitList[1];
	ptInfo->anUnits[1] = GameCountListUnitsI(ppList);
	ppList = ptGame->pUnitList[2];
	ptInfo->anUnits[2] = GameCountListUnitsI(ppList);
	ppList = ptGame->pUnitList[3];
	ptInfo->anUnits[3] = GameCountListUnitsI(ppList);
	ppList = ptGame->pUnitList[4];
	ptInfo->anUnits[4] = GameCountListUnitsI(ppList);
	if (ptGame->adwStats[17])
	{
		ptInfo->adwPercent[0] = ptGame->adwStats[2] * 100 / ptGame->adwStats[17];
		ptInfo->adwPercent[1] = ptGame->adwStats[5] * 100 / ptGame->adwStats[17];
		ptInfo->adwPercent[2] = ptGame->adwStats[6] * 100 / ptGame->adwStats[17];
		ptInfo->adwPercent[3] = ptGame->adwStats[1] * 100 / ptGame->adwStats[17];
		ptInfo->adwPercent[4] = ptGame->adwStats[15] * 100 / ptGame->adwStats[17];
		ptInfo->dwStatBase = ptGame->adwStats[17];
		if (ptGame->adwStats[17] > 200 && ptInfo->dwStatBase)
			memset(ptGame->adwStats, 0, sizeof(ptGame->adwStats));
	}
	SStrCopy(ptInfo->szGameName, ptGame->szGameName, 16);
	ptInfo->dwMinutes = (GetTickCount() - ptGame->dwRate) / 1000 / 60;
	ptInfo->nFrames100 = ptGame->nFrame / 100;
	ptInfo->dwFramesPerSecond = ptGame->dwFramesPerSecond;
	ptInfo->bField47 = ptGame->bField47;
	ptInfo->bField48 = ptGame->bField48;
	ptInfo->bField4a = ptGame->bField4a;
	SStrCopy(ptInfo->szField36, ptGame->szField36, 16);
	ptInfo->dwArenaFlags = ArenaGetFlags(ptGame);
	ptInfo->pMemPool = ptGame->pMemPool;
	GameUnlock(ptGame);
	return TRUE;
}

int __stdcall GameGetIds(WORD *pwIds, int nMax)
{
	GAME *ptGame;
	DWORD dwGame;
	int nIds;
	int i;
	WORD *pwId;

	nIds = 0;
	pwId = pwIds;
	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		if (nIds >= nMax)
			break;
		dwGame = hGameArray[i];
		if (!dwGame)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		*pwId = ptGame->wGameId;
		nIds++;
		pwId++;
		GameUnlock(ptGame);
	}
	return nIds;
}

int __stdcall GameCountPlayers(WORD wGameId)
{
	GAME *ptGame;
	UNIT **ppList;
	int nPlayers;

	{
		DWORD dwGame = GameFindById(wGameId);
		ptGame = GameLockByHandle(dwGame);
	}
	nPlayers = 0;
	if (ptGame)
	{
		ppList = ptGame->pUnitList[UNIT_PLAYER];
		nPlayers = GameCountListUnitsI(ppList);
		GameUnlock(ptGame);
	}
	return nPlayers;
}

int __stdcall GameGetPlayerInfo(WORD wGameId, GAMEUNITINFO *ptInfo, int nMax)
{
	GAME *ptGame;
	UNIT *hUnit;
	int nPlayers;

	{
		DWORD dwGame;

		dwGame = GameFindById(wGameId);
		ptGame = GameLockByHandle(dwGame);
	}
	nPlayers = 0;
	if (ptGame)
	{
		int i;

		for (i = 0; i < GAME_UNITBUCKETS; i++)
		{
			if (nPlayers >= nMax)
				break;
			for (hUnit = ptGame->pUnitList[UNIT_PLAYER][i]; hUnit && nPlayers < nMax; hUnit = SUnitGetNextInList(hUnit))
			{
				SUnitGetInfo(hUnit, &ptInfo[nPlayers++]);
			} }
		GameUnlock(ptGame); }
	return nPlayers;
}

void __fastcall GameDescribePlayer(char *szOut, DWORD dwClassId)
{
	switch (dwClassId)
	{
	case 0:
		strcpy(szOut, "Amazon");
		return;
	case 1:
		strcpy(szOut, "Sorceress");
		return;
	case 2:
		strcpy(szOut, "Necromancer");
		return;
	case 3:
		strcpy(szOut, "Paladin");
		return;
	case 4:
		strcpy(szOut, "Barbarian");
		return;
	case 5:
		strcpy(szOut, "Druid");
		return;
	case 6:
		strcpy(szOut, "Assassin");
		return;
	default:
		strcpy(szOut, "Invalid Class");
		return;
	}
}

void __fastcall GameDescribeMonster(char *szOut, DWORD dwClassId)
{
	const char *szText;

	szText = (const char *)MonsterTblsGetStats(dwClassId);
	if (szText)
		strcpy(szOut, szText);
	else
		sprintf(szOut, "Monster %d", dwClassId);
}

void __fastcall GameDescribeObject(char *szOut, DWORD dwClassId)
{
	const char *szText;

	szText = (const char *)ObjTblsGetObject(dwClassId);
	if (szText)
		strcpy(szOut, szText);
	else
		sprintf(szOut, "Object %d", dwClassId);
}

void __fastcall GameDescribeItem(char *szOut, DWORD dwClassId)
{
	GAMEITEMSTXT *ptItemsTxt;

	ptItemsTxt = (GAMEITEMSTXT *)ItemTblsGetItemStats(dwClassId);
	if (ptItemsTxt)
		strcpy(szOut, ptItemsTxt->szName);
	else
		sprintf(szOut, "Item %d", dwClassId);
}

void __fastcall GameDescribeMissile(char *szOut, DWORD dwClassId)
{
	sprintf(szOut, "Missile %d", dwClassId);
}

static void GameCountUnitClass(GAMEUNITCLASS *ptHead, DWORD dwClassId)
{
	GAMEUNITCLASS *ptList;
	GAMEUNITCLASS *ptClass;
	int j;

	ptList = ptHead;
#line 3668
	D2ASSERT(ptList);
	for (; ptList; ptList = ptList->ptNext)
		if (ptList->dwClassId == dwClassId)
		{
			ptList->nCount++;
			return;
		}
#line 3685
	ptClass = (GAMEUNITCLASS *)D2ALLOCPOOL(NULL, sizeof(GAMEUNITCLASS));
	if (ptClass)
	{
		for (j = 0; j < (int)(sizeof(GAMEUNITCLASS) / sizeof(DWORD)); j++)
			((DWORD *)ptClass)[j] = 0;
		ptClass->dwClassId = dwClassId;
		ptClass->field_08 = 0;
		ptClass->nCount = 1;
		ptClass->ptNext = ptHead->ptNext;
		ptHead->ptNext = ptClass;
	}
}

void __stdcall GameCountUnitClasses(WORD wGameId, GAMEUNITCLASS *ptHead, int eType  )
{
	GAME *ptGame;
	GAMEUNITCLASS *ptClass;
	UNIT **phUnits;
	UNIT *hUnit;
	int i;

	{
		DWORD dwGame;

		dwGame = GameFindById(wGameId);
		ptGame = GameLockByHandle(dwGame);
	}
	phUnits = NULL;
	if (!ptGame)
		return;
	switch (eType)
	{
	case 0:
		phUnits = ptGame->pUnitList[0];
		break;
	case 1:
		phUnits = ptGame->pUnitList[1];
		break;
	case 2:
		phUnits = ptGame->pUnitList[2];
		break;
	case 3:
		phUnits = ptGame->pUnitList[3];
		break;
	case 4:
		phUnits = ptGame->pUnitList[4];
		break;
	}
	for (i = 0; i < GAME_UNITBUCKETS; i++)
	{
		for (hUnit = phUnits[i]; hUnit; hUnit = SUnitGetNextInList(hUnit))
			GameCountUnitClass(ptHead, hUnit->dwClassId);
	}
	GameUnlock(ptGame);
#line 3826
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnGetDescription[eType]), "sgpfnGetDescription[eType]");
	for (ptClass = ptHead->ptNext; ptClass; ptClass = ptClass->ptNext)
		sgpfnGetDescription[eType](ptClass->szDesc, ptClass->dwClassId);
}

int __stdcall GameGetUnitInfo(WORD wGameId, int nCount, GAMEUNITINFO *ptInfo, DWORD *peTOUs  , DWORD *pdwIds)
{
	GAME *ptGame;
	UNIT *hUnit;
	int nFound;
	int i;

	{
		DWORD dwGame;

		dwGame = GameFindById(wGameId);
		ptGame = GameLockByHandle(dwGame);
	}
	nFound = 0;
	if (!ptGame)
		return 0;
	for (i = 0; i < nCount; i++)
	{
		hUnit = SUnitFind(ptGame, peTOUs[i], pdwIds[i]);
		if (!hUnit)
			continue;
		SUnitGetInfo(hUnit, &ptInfo[nFound]);
		if (peTOUs[i])
		{
#line 3858
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnGetDescription[peTOUs[i]]), "sgpfnGetDescription[peTOUs[i]]");
			sgpfnGetDescription[peTOUs[i]](ptInfo[nFound].szDesc, hUnit->dwClassId);
		}
		nFound++;
	}
	GameUnlock(ptGame);
	return nFound;
}

void __stdcall GameCountAllUnits(GAMECENSUS *ptCensus)
{
	GAME *ptGame;
	UNIT *hUnit;
	DWORD dwGame;
	int i;
	int j;

	for (i = 0; i < (int)(sizeof(GAMECENSUS) / sizeof(DWORD)); i++)
		((DWORD *)ptCensus)[i] = 0;

	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame)
			continue;
		ptGame = GameLockByHandle(dwGame);
		if (!ptGame)
			continue;
		for (j = 0; j < GAME_UNITBUCKETS; j++)
		{
			for (hUnit = ptGame->pUnitList[1][j]; hUnit; hUnit = SUnitGetNextInList(hUnit))
				ptCensus->nMonsters++;
			for (hUnit = ptGame->pUnitList[UNIT_PLAYER][j]; hUnit; hUnit = SUnitGetNextInList(hUnit))
				ptCensus->nPlayers++;
		}
		GameUnlock(ptGame);
		ptCensus->nGames++;
	}
}

void __stdcall GameBroadcast(BOOL bEvent, DWORD dwArg, char *szText)
{
	GAME *ptGame;
	GAMEPLAYERMSG tMsg;
	char szBuffer[256];
	DWORD dwGame;
	int i;

	for (i = 0; i < GAME_MAXGAMES; i++)
	{
		dwGame = hGameArray[i];
		if (!dwGame)
			continue;
		ptGame = GameLockByHandle(dwGame);
#line 3932
		D2ASSERT(ptGame);
		if (bEvent)
		{
			tMsg.dwArg = dwArg;
			tMsg.bCmd = S2C_ROSTER_EVENT;
			tMsg.bEvent = 15;
			tMsg.bColor = 4;
			tMsg.szAccount[0] = '\0';
			PlrMsgSendSystemMsgAll(ptGame, &tMsg);
		}
		else if (strlen(szText) > 255)
		{
			strncpy(szBuffer, szText, 255);
			szBuffer[255] = '\0';
			PlrMsgSendTextAll(ptGame, szBuffer, 1);
		}
		else
			PlrMsgSendTextAll(ptGame, szText, 1);
		GameUnlock(ptGame);
	}
}

void __stdcall GameSendText(WORD wGameId, char *szText)
{
	GAME *ptGame;

	ptGame = GameLockByHandle(GameFindById(wGameId));
#line 3972
	D2ASSERT(ptGame);
	szText[255] = '\0';
	if (!strncmp("<ABEND> ", szText, 8))
		ptGame->dwAbendTest = szText[8] & 15;
	PlrMsgSendTextAll(ptGame, szText, 1);
	GameUnlock(ptGame);
}

void __fastcall GameForEachClient(GAME *ptsGame  , void (__fastcall *pfn)(CLIENT *, void *)  , void *pArg)
{
	CLIENT *ptClient;

#line 3991
	D2ASSERT(ptsGame);
#line 3992
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfn), "pfn");
	for (ptClient = ptsGame->ptClientList; ptClient; ptClient = ptClient->ptNextInGame)
		if (ptClient->dwState == 4)
			pfn(ptClient, pArg);
}

GAME * __fastcall GameLockFirst(void)
{
	GAME *ptGame;

	{
		DWORD dwGame = GameFindById(1);
		ptGame = GameLockByHandle(dwGame);
	}
	sgptFirstGame = ptGame;
	return ptGame;
}

void __fastcall GameUnlockFirst(void)
{
	GameUnlock(sgptFirstGame);
}

int __stdcall GameSetFps(int nFps)
{
	int nFrameMs;

	nFrameMs = 1000 / nFps;
	sgnFps = nFps;
	sgnFrameMs_nw80 = nFrameMs;
	return nFrameMs;
}

DWORD __stdcall GameSetStartAct(DWORD dwAct)
{
	sgdwStartAct = dwAct;
	return dwAct;
}

void __fastcall GameUnitGone(UNIT *hUnit, GAME *ptsGame)
{
	GameForEachClient(ptsGame, (void (__fastcall *)(CLIENT *, void *))GameClientUnitGone, hUnit);
	SUnitFree(ptsGame, hUnit);
}

void __fastcall GameClientUnitGone(CLIENT *ptClient, UNIT *hUnit)
{
	GAMEROOM *hRoom;
	GAMEROOM **phClientRooms;
	DWORD nRooms;
	DWORD i;

	if (!hUnit)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 4061
	D2ASSERT(ptClient->hRoom);
	DungeonRoomGetNear(ptClient->hRoom, &phClientRooms, &nRooms);
	for (i = 0; i < nRooms; i++)
	{
#line 4066
		D2ASSERT(phClientRooms[i]);
		if (hRoom == phClientRooms[i])
		{
			SCmdSendUnitRemove(ptClient, S2C_UNIT_DESPAWN, (BYTE)hUnit->eType, hUnit->dwId);
			return;
		}
	}
}
