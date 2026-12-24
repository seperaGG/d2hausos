#include "D2MCPClient.h"

#define D2MCP_SOCKET_NAME "clt->mcp"

BOOL __fastcall D2MCPDispatchPoll(BYTE *pbMsg, DWORD dwLength);
BOOL __fastcall D2MCPDispatchSocket(BYTE *pbMsg, DWORD dwLength, void *pContext);

static DWORD D2MCPConnectThread(void);

HANDLE __cdecl D2MCPGetThread(void)
{
	return gtMCP.hThread;
}

HANDLE __stdcall D2MCPConnect(D2MCPCONNECT *ptConnect)
{
	DWORD dwThreadId;

	if (!gtMCP.hThread)
	{
		gtMCP.tConnect = *ptConnect;
		gtMCP.hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)D2MCPConnectThread, NULL, 0, &dwThreadId);
	}
	return gtMCP.hThread;
}

static DWORD D2MCPWaitForReply(void)
{
	DWORD dwEnd;
	DWORD dwWait;

	if (!ToMCPSendHandshake(&gtMCP.tConnect))
	{
		gtMCP.dwStatus = D2MCP_STATUS_SENDFAILED;
		return 1;
	}
	dwEnd = GetTickCount() + D2MCP_CONNECT_WAIT;
	while (D2MCPIsConnected() && GetTickCount() < dwEnd)
	{
		dwWait = WaitForSingleObject(gtMCP.hReplyEvent, 0);
		if (dwWait == WAIT_OBJECT_0)
			return 1;
		if (dwWait != WAIT_TIMEOUT)
			break;
		Sleep(10);
	}
	gtMCP.dwStatus = D2MCP_STATUS_FAILED;
	return 1;
}

static DWORD D2MCPConnectThread(void)
{
	D2QSSOCKET *ptSocket;
	const char *pszAddress;
	SAFESOCK *ptConnection;
	DWORD dwStep;
	DWORD dwError;
	BYTE bSelector;

	pszAddress = SafesockAddressToString(gtMCP.tConnect.dwAddress);
	gtMCP.dwStatus = 0;
	ptSocket = D2QSSocketCreate(pszAddress, gtMCP.tConnect.dwPort, D2MCP_SOCKET_NAME);
	gtMCP.ptSocket = ptSocket;
	D2QSSocketSetDispatcher(ptSocket, D2MCPDispatchSocket, 0);
	D2QSSocketStart(ptSocket);
	dwStep = 0;
	ptConnection = D2QSSocketGetConnection(ptSocket);
	if (ptConnection)
	{
		SafesockGetError(ptConnection, &dwStep, &dwError);
		if (!dwStep)
		{
			if (ptSocket != gtMCP.ptSocket)
			{
				D2QSSocketStop(ptSocket);
				return 0;
			}
			bSelector = 1;
			D2QSSocketSendRaw(ptSocket, &bSelector, 1);
			if (!gtMCP.hReplyEvent)
				gtMCP.hReplyEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
			return D2MCPWaitForReply();
		}
	}
	gtMCP.dwStatus = D2MCP_STATUS_FAILED;
	return 0;
}

void __stdcall D2MCPClose(void)
{
	if (gtMCP.ptSocket)
	{
		D2QSSocketDestroy(gtMCP.ptSocket);
		gtMCP.ptSocket = NULL;
	}
	if (gtMCP.hThread)
	{
		WaitForSingleObject(gtMCP.hThread, INFINITE);
		CloseHandle(gtMCP.hThread);
		gtMCP.hThread = NULL;
	}
	if (gtMCP.hReplyEvent)
	{
		CloseHandle(gtMCP.hReplyEvent);
		gtMCP.hReplyEvent = NULL;
	}
}

BOOL __cdecl D2MCPIsConnected(void)
{
	SOCKADDR tAddress;
	int nLength;
	SAFESOCK *ptConnection;

	ptConnection = D2QSSocketGetConnection(gtMCP.ptSocket);
	if (!ptConnection)
		return FALSE;
	nLength = sizeof(tAddress);
	return SafesockGetPeerName(ptConnection, &tAddress, &nLength);
}

BOOL __cdecl D2MCPPoll(void)
{
	BYTE abMsg[1024];
	WORD wLength;

	if (!gtMCP.ptSocket)
		return FALSE;
	wLength = (WORD)D2QSSocketReceive(gtMCP.ptSocket, abMsg, sizeof(abMsg));
	if (wLength)
		D2MCPDispatchPoll(abMsg, wLength);
	return TRUE;
}
