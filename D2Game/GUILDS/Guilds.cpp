#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Game\\Guilds\\Guilds.cpp"
#include <stdio.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../PLAYER/PlrMsg.h"
#include "../UNIT/SUnit.h"
#include "Guilds.h"
#include "D2Common.imports.h"
#include "Fog.imports.h"

#define UNIT_OBJECT				2
#define COMPACTED_ITEM_SIZE		25
#define GUILDS_SAVE_SIZE		6114
#define GUILDS_ROSTER_SIZE		2048
#define GUILDS_POSTS_SIZE		1024
#define GUILDS_PIECE_SIZE		400
#define GUILDS_HALL_CLASS		377

void __fastcall GuildsInit(GAME *ptGame)
{
	if (ArenaHasGuild(ptGame))
		ptGame->pGuildData = (void *)GuildsDataNew(ptGame->pMemPool);
}

void __fastcall GuildsFree(GAME *ptGame)
{
	if (!ptGame->pGuildData)
		return;
	GuildsDataFree(ptGame->pGuildData);
	ptGame->pGuildData = NULL;
}

void __fastcall GuildsSendSave(GAME *ptGame, CLIENT *ptClient)
{
	BYTE abBuffer[GUILDS_SAVE_SIZE];
	const char *pszTag;
	int nTotal;
	int nLeft;
	WORD wOffset;
	WORD wLength;

	if (!ptGame->pGuildData)
		return;
	nLeft = GuildsWriteSave(ptGame->pGuildData, abBuffer, GUILDS_SAVE_SIZE, FALSE);
	wOffset = 0;
	nTotal = nLeft;
	pszTag = (const char *)GuildGetTag(ptGame->pGuildData);
	while (nLeft)
	{
		if (nLeft > GUILDS_PIECE_SIZE)
			wLength = GUILDS_PIECE_SIZE;
		else
			wLength = (WORD)nLeft;
		SCmdSendGuildSaveChunk(ptClient, pszTag, wLength, wOffset, (WORD)nTotal, &abBuffer[wOffset]);
		nLeft -= wLength;
		wOffset += wLength;
	}
}

void __fastcall GuildsSendRoster(GAME *ptGame, CLIENT *ptClient)
{
	BYTE abBuffer[GUILDS_ROSTER_SIZE];
	int nTotal;
	int nLeft;
	WORD wOffset;
	WORD wLength;

	if (!ptGame->pGuildData)
		return;
	nLeft = GuildsWriteRoster(ptGame->pGuildData, abBuffer, GUILDS_ROSTER_SIZE);
	nTotal = nLeft;
	wOffset = 0;
	while (nLeft)
	{
		if (nLeft > GUILDS_PIECE_SIZE)
			wLength = GUILDS_PIECE_SIZE;
		else
			wLength = (WORD)nLeft;
		SCmdSendGuildRosterChunk(ptClient, (const char *)GuildGetTag(ptGame->pGuildData), wLength, wOffset, (WORD)nTotal, &abBuffer[wOffset]);
		nLeft -= wLength;
		wOffset += wLength;
	}
}

void __fastcall GuildsSendPosts(GAME *ptGame, CLIENT *ptClient)
{
	BYTE abBuffer[GUILDS_POSTS_SIZE];
	void *hGuild;
	int nLength;

	hGuild = GuildsGetData(ptGame);
	if (!hGuild)
		return;
	nLength = (int)GuildsCopyPostBuffer(hGuild, abBuffer);
	SCmdSendBuffer(ptClient, (WORD)nLength, abBuffer);
}

void __fastcall GuildsPost(GAME *ptGame, CLIENT *ptClient, char *pszText)
{
	void *hGuild;

	hGuild = GuildsGetData(ptGame);
	if (hGuild)
		GuildsPostAppend(hGuild, ClientGetName(ptClient), pszText);
}

UNIT * __fastcall GuildsGetHall(GAME *ptGame)
{
	void *hGuild;

	hGuild = GuildsGetData(ptGame);
	if (!hGuild)
		return NULL;
	return SUnitFind(ptGame, UNIT_OBJECT, GuildsGetMessageBoardUnitId(hGuild));
}

void * __fastcall GuildsGetData(GAME *ptGame)
{
	if (!ptGame->pGuildData)
		return NULL;
	if (!GuildsGetActive(ptGame->pGuildData))
		return NULL;
	return ptGame->pGuildData;
}

void __fastcall GuildsSpawnRankObject(GAME *ptGame, int nLevelId, BYTE bRank)
{
}

extern void __fastcall GuildsSaveToDatabase(const char *pszTag, BYTE *pbBuffer, int nLength);
__inline void __fastcall GuildsSaveToDatabase(const char *pszTag, BYTE *pbBuffer, int nLength)
{
	if (!nLength || !ptEventCallbackTable->fpSaveDatabaseGuild)
		return;
#line 237
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpSaveDatabaseGuild),
		"ptEventCallbackTable->fpSaveDatabaseGuild");
	ptEventCallbackTable->fpSaveDatabaseGuild(pszTag, pbBuffer, nLength);
}

void __fastcall GuildsSave(GAME *ptGame)
{
	char szFile[1024];
	char szPath[1024];
	BYTE abBuffer[GUILDS_SAVE_SIZE];
	const char *pszTag;
	int nLength;
	FILE *pFile;

	if (!ptGame->pGuildData)
		return;
	if (!GuildGetChanged(ptGame->pGuildData))
		return;
	GuildSetChanged(ptGame->pGuildData, FALSE);
	pszTag = (const char *)GuildGetTag(ptGame->pGuildData);
	if (!*pszTag)
		return;
	nLength = GuildsWriteSave(ptGame->pGuildData, abBuffer, GUILDS_SAVE_SIZE, TRUE);
	if (ptEventCallbackTable)
	{
		GuildsSaveToDatabase(pszTag, abBuffer, nLength);
		return;
	}
	if (!nLength)
		return;
	SafesockGetSavePath(szPath, sizeof(szPath));
	sprintf(szFile, "%s%s.d2g", szPath, pszTag);
	pFile = fopen(szFile, "wb");
	if (!pFile)
		return;
	fwrite(abBuffer, nLength, 1, pFile);
	fclose(pFile);
}

void __fastcall GuildsLoadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, WORD wLength  )
{

	ITEMSAVE tItemSave;
	UNIT *hParent;
	int nUnused;
	int nAttached;
	int nItemSaveSize;
	WORD dwCount;
	DWORD i;
	int j;

	dwCount = *(WORD *)pbData;
	pbData += 2;
	wLength -= 2;
#line 321
	D2WARNMSG("The new item save method is not working for guilds");
	if (!((int)wLength < (int)(dwCount * COMPACTED_ITEM_SIZE)))
	{
		for (i = 0; i < dwCount; i++)
		{
			memset(&tItemSave, 0, sizeof(ITEMSAVE));
			nItemSaveSize = ItemSaveUnpack(&tItemSave, pbData);
#line 335
			D2ASSERT(nItemSaveSize > 0);
			pbData += nItemSaveSize;
#line 338
			D2ASSERT(wLength >= nItemSaveSize);
			wLength -= nItemSaveSize;
			hParent = NULL;
			PlrMsgLoadItem(ptGame, NULL, hUnit, &tItemSave, &hParent, &nAttached);
			for (j = 0; j < nAttached; j++)
			{
				memset(&tItemSave, 0, sizeof(ITEMSAVE));
				nItemSaveSize = ItemSaveUnpack(&tItemSave, pbData);
#line 351
				D2ASSERT(nItemSaveSize > 0);
				pbData += nItemSaveSize;
#line 353
				D2ASSERT(wLength >= nItemSaveSize);
				wLength -= nItemSaveSize;
				PlrMsgLoadItem(ptGame, NULL, hUnit, &tItemSave, &hParent, &nUnused); }
		} }
}

void __fastcall GuildsLoadVaultItems(GAME *ptGame, UNIT *hUnit)
{
	BYTE *pbData;
	WORD wLength;

	if (!ptGame->pGuildData)
		return;
	GuildsGetVaultItemData(ptGame->pGuildData, (void **)&pbData, &wLength);
	if (pbData && wLength > 2)
		GuildsLoadItems(ptGame, hUnit, pbData, wLength);
}

void __fastcall GuildsLoadTrophyCaseItems(GAME *ptGame, UNIT *hUnit)
{
	BYTE *pbData;
	WORD wLength;

	if (!ptGame->pGuildData)
		return;
	GuildsGetTrophyCaseItemData(ptGame->pGuildData, (void **)&pbData, &wLength);
	if (pbData && wLength > 2)
		GuildsLoadItems(ptGame, hUnit, pbData, wLength);
}

BOOL __stdcall GuildsReceiveSave(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk)
{
	DWORD dwGame;
	GAME *ptGame;

	if (!wTotal || !wChunk)
		return FALSE;
	dwGame = GameFindById(wGameId);
	if (!dwGame)
		return FALSE;
	ptGame = GameLockByHandle(dwGame);
	if (!ptGame->pGuildData)
		return FALSE;
	GuildsReceiveSave(ptGame->pGuildData, dwUnused, wChunk, wOffset, wTotal, pbChunk);
	GameUnlock(ptGame);
	return TRUE;
}

BOOL __stdcall GuildsReceiveRoster(WORD wGameId, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk)
{
	DWORD dwGame;
	GAME *ptGame;

	if (!wTotal || !wChunk)
		return FALSE;
	dwGame = GameFindById(wGameId);
	if (!dwGame)
		return FALSE;
	ptGame = GameLockByHandle(dwGame);
	if (!ptGame->pGuildData)
		return FALSE;
	GuildsReceiveRoster(ptGame->pGuildData, dwUnused, wChunk, wOffset, wTotal, pbChunk);
	GameUnlock(ptGame);
	return TRUE;
}
