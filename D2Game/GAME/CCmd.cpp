#define D2_THIS_FILE "C:\\D2\\Source\\D2Game\\GAME\\CCmd.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "CCmd.h"
#include "Event.h"
#include "Clients.h"
#include "Game.h"
#include "../PLAYER/PlrMsg.h"
#include "Arena.h"
#include "SCmd.h"
#include "D2Net.imports.h"

void __stdcall GameKickClient(DWORD dwClientId);

void __fastcall ProcessCltSysMessage(SRVMSG *ptMsg, DWORD dwLength)
{
	DWORD dwClientId;
	GAME *ptGame;
	DWORD dwGame;
	DWORD dwError;
	DWORD dwFull;
	DWORD dwResult;
	char szName[16];

	dwClientId = ptMsg->dwClientId;
	ptMsg = (SRVMSG *)&ptMsg->uPacket;
	switch (*(BYTE *)ptMsg)
	{
	case 96:
	{
		SRVPACKET *ptPacket = (SRVPACKET *)ptMsg;
		if (GameCheckCreatePacket(dwClientId, ptPacket))
		{
			GameCreateFromPacket(dwClientId, ptPacket->tCreate.szGameName, ptPacket->tCreate.bGameType, ptPacket->tCreate.bClass, ptPacket->tCreate.szPlrName, ptPacket->tCreate.wArena, ptPacket->tCreate.dwFlags, ptPacket->tCreate.bArenaType, ptPacket->tCreate.bField2b, ptPacket->tCreate.bField2c, ptPacket->tCreate.bDifficulty);
			return;
		}
#line 117
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	}
	case 102:
	{
		SRVPACKET *ptPacket = (SRVPACKET *)ptMsg;
		GameReceivePing(dwClientId, ptPacket->t6.dwTick, ptPacket->t6.dwDelay);
		return;
	}
	case 97:
	{
		SRVPACKET *ptPacket = (SRVPACKET *)ptMsg;
		if (!ptEventCallbackTable)
		{
			DWORD dwField08 = ptPacket->tJoin.dwField08;
			DWORD dwGameId = ptPacket->tJoin.wGameId;

			dwFull = 0;
			if (dwGameId != 1)
				dwError = 6;
			else if (!(dwGame = GameFindById(dwGameId)))
				dwError = 6;
			else if (!(ptGame = GameLockByHandle(dwGame)))
				dwError = 6;
			else if (dwField08 != 3)
				dwError = 16;
			else
			{
				if (ptGame->nNumClients >= 8)
					dwFull = 15;
				GameUnlock(ptGame);
				dwError = dwFull;
			}
			if (dwError)
			{
				SCmdSendJoinError(dwClientId, dwError);
#line 139
				ServerHackList(dwClientId, D2_THIS_FILE, __LINE__);
			}
		}
		szName[0] = 0;
		if (GameJoin(dwClientId, ptPacket->tJoin.wGameId, ptPacket->tJoin.bClass, ptPacket->tJoin.abData, ptPacket->tJoin.dwToken, szName, &dwResult))
		{
			GameJoinDone(dwClientId, ptPacket->tJoin.wGameId, ptPacket->tJoin.bClass, ptPacket->tJoin.abData, szName, dwResult);
			return;
		}
#line 147
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	}
	case 98:
		if (GameValidateEndGame(dwClientId))
			GameOnEndGame(dwClientId, 1);
		return;
	case 99:
		if (GameReturnTrue(dwClientId))
		{
			GameSendGameList(dwClientId);
			return;
		}
#line 161
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	case 100:
		if (GameValidateJoinAct(dwClientId))
		{
			GameOnJoinAct(dwClientId);
			return;
		}
#line 168
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	case 101:
	{
		SRVPACKET *ptPacket = (SRVPACKET *)ptMsg;
		if (GameReturnTrue(dwClientId))
		{
			GameReceiveDataChunk(dwClientId, ptPacket);
			return;
		}
#line 177
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	}
	case 103:
		if (GameValidateDisconnect(dwClientId))
		{
			GameOnDisconnect(dwClientId, 0);
			return;
		}
#line 184
		GameDropClient(dwClientId, D2_THIS_FILE, __LINE__);
		return;
	case 105:
		GameKickClient(dwClientId);
		return;
	}
}

void __fastcall ProcessClientMessage(SRVMSG *ptMsg, DWORD dwLength)
{
	DWORD dwClientId;
	BYTE *pbCommand;
	GAME *ptGame;
	CLIENT *ptClient;
	UNIT *hUnit;

	dwClientId = ptMsg->dwClientId;
	pbCommand = &ptMsg->uPacket.bCmd;
	ptGame = GameLockByClient(dwClientId);
	if (!ptGame)
		return;
	ptClient = ClientsFindInGame(ptGame, dwClientId);
#line 217
	D2ASSERT(ptClient);
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit && hUnit->eType == UNIT_PLAYER && PlrMsgHandleCommand(ptGame, hUnit, pbCommand, (int)dwLength) >= 3)
	{
		GameLog(1, "[HACKLIST]  Client '%s' believed to be cheating.  Command was:%d", ptClient->szName, (DWORD)*pbCommand);
#line 231
		GameRemoveClient(ptGame, dwClientId, D2_THIS_FILE, __LINE__);
	}
	GameUnlock(ptGame);
}
