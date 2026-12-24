#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\MsgConn.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

extern char sgszServer[260];
extern char sgszServerType4[260];
extern DWORD sgdwGameList;
DWORD sgdwConnectFailed = 0;
DWORD sgdwConnectTick = 0;
DWORD sgdwLeaveTick = 0;
BOOL sgfLocalServer = 0;

BOOL __stdcall MsgUpdateJoinedGame(DWORD dwCount);
BOOL __stdcall MsgUpdateConnect(DWORD dwCount);
BOOL __stdcall MsgConnLeaveIdle(DWORD dwCount);

BOOL __stdcall MsgUpdateJoinedGame(DWORD dwCount)
{
	BYTE abBuffer[512];
	if ((gnGameType != 0 && gnGameType != 1) || !D2GfxWindowUpdateMinimized())
	{
		if (GetTickCount() - sgdwConnectTick > 10000)
		{
			GameLeaveWithReason(6);
			sgdwConnectFailed = 1;
			sgfServerSessionOpen = FALSE;
			return TRUE;
		}
		if (!D2NetGetRemoteConnection())
			return TRUE;
	}
	SCmdDispatchSysMsg(abBuffer, D2NetGetCltSysMsg(abBuffer, 512));
	return sgfServerSessionOpen != 0;
}

DWORD __fastcall MsgInitLocalServer(void)
{
	sgfLocalServer = TRUE;
	return GameServerInit();
}

DWORD __fastcall MsgShutdownLocalServer(void)
{
	if (!sgfLocalServer)
		return 0;
	sgfLocalServer = FALSE;
	return GameListFree();
}

DWORD __fastcall MsgTestConnectFailed(void)
{
	return sgdwConnectFailed;
}

BOOL __stdcall MsgUpdateConnect(DWORD dwCount)
{
	DWORD dwState;

	if ((gnGameType != 0 && gnGameType != 1) || !D2GfxWindowUpdateMinimized())
	{
		dwState = D2NetClientPollConnect();
		if (!dwState)
		{
			GameLeaveWithReason(6);
			sgdwConnectFailed = 1;
			sgfServerSessionOpen = FALSE;
			return TRUE; }
		return dwState == 2; }
	return FALSE;
}

BOOL __fastcall MsgConnConnect(DWORD dwType, const char *pszAddress)
{
	D2NetClientInit(dwType, pszAddress);
	ClientPump(MsgUpdateConnect);
	return TRUE;
}

int __fastcall ClientJoinMode(void)
{
	sgfServerSessionOpen = FALSE;
	if (gnGameType == 0)
	{
		(void)D2NetServerInit(1, 1);
		D2NetClientInit(1, 0);
		ClientPump(MsgUpdateConnect);
		D2NetServerSetBlocking(0);
		D2gameGameSetDataTable(&sgtDatTbl, &sgdwGameList);
		sgfLocalServer = TRUE;
		GameServerInit();
	}
	else if (gnGameType == 1)
	{
		(void)D2NetServerInit(2, 1);
		D2NetClientInit(2, 0);
		ClientPump(MsgUpdateConnect);
		D2NetServerSetBlocking(0);
		D2gameGameSetDataTable(&sgtDatTbl, &sgdwGameList);
		sgfLocalServer = TRUE;
		GameServerInit();
	}
	else if (gnGameType == 4)
	{
		D2NetClientInit(0, sgszServerType4);
		ClientPump(MsgUpdateConnect);
	}
	else if (gnGameType != 6 && gnGameType != 8)
	{
		D2NetClientInit(0, sgszServer);
		ClientPump(MsgUpdateConnect);
	}
	else
	{
		(void)D2NetServerInit(0, 1);
		D2NetServerSetMaxConnections(8);
		D2NetServerSetBlocking(0);
		D2NetClientInit(0, sgszServer);
		ClientPump(MsgUpdateConnect);
		D2gameGameSetDataTable(&sgtDatTbl, &sgdwGameList);
		sgfLocalServer = TRUE;
		GameServerInit();
	}
	sgdwConnectTick = GetTickCount();
	sgdwConnectFailed = 0;
	ClientPump(MsgUpdateJoinedGame);
	return ClientAppModePop();
}

BOOL __stdcall MsgConnLeaveIdle(DWORD dwCount)
{
	BYTE abBuffer[512];

	D2GfxWindowUpdateMinimized();
	if (gnGameType == 0 || gnGameType == 1)
		GameProcessMessages();
	SCmdDispatchSysMsg(abBuffer, D2NetGetCltSysMsg(abBuffer, sizeof(abBuffer)));
	if (GetTickCount() - sgdwLeaveTick > 10000)
		return TRUE;
	return sgfServerSessionOpen == 0;
}

int __fastcall ClientLeaveMode(void)
{
	sgdwLeaveTick = GetTickCount();
	ClientPump(MsgConnLeaveIdle);
	D2NetClientClose();
	if (gnGameType == 0 || gnGameType == 1 || gnGameType == 6 || gnGameType == 8)
		D2NetServerShutdown();
	return ClientAppModePop();
}
