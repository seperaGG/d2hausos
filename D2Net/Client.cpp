#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Net\\SRC\\Client.cpp"
#include <string.h>
#include "D2Net.h"
#include "Fog.h"
#include "Storm.h"
#include "Macros.h"

struct D2NETCLIENT
{
	BYTE abBuffer[1976];
	DWORD dwBufferedBytes;
};

static CRITICAL_SECTION sgtPacketSection;
static D2NETMSG *sgptQueue0;
static SOCKADDR_IN sgtServer;
static D2NETMSG *sgptSystem;
static D2NETCLIENT *sgptClient;
static HANDLE sghClientThread;
static SOCKET sghClientSocket;
static HANDLE sghConnectThread;
static WSADATA sgtWsaInfo;
static DWORD sgdwThreadId;
static BOOL sgfCltStop;
static DWORD sgdwClientPhase;

DWORD WINAPI ClientReceiveThread(void *pParam);

void __fastcall ClientSetState(DWORD dwState)
{
	if (!D2NetIsLocal())
	{
#line 65
		FogEnterCriticalSection(&sgtPacketSection, __LINE__);
		sgdwClientPhase = dwState;
		LeaveCriticalSection(&sgtPacketSection);
	}
}

DWORD WINAPI D2NetGetRemoteConnection(void)
{
	DWORD dwState;

	if (D2NetIsLocal())
		return 1;
	if (!sgptClient)
		return 0;
#line 81
	FogEnterCriticalSection(&sgtPacketSection, __LINE__);
	dwState = sgdwClientPhase;
	LeaveCriticalSection(&sgtPacketSection);
	return dwState;
}

DWORD WINAPI ClientConnectThread(void *pParam)
{
	sgfCltStop = FALSE;
	if (WSAStartup(257, &sgtWsaInfo))
	{
#line 102
		D2FATAL("WSAStartup");
	}
	sghClientSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (sghClientSocket == INVALID_SOCKET)
	{
		WSAGetLastError();
#line 108
		D2FATAL("Socket");
	}
	memset(&sgtServer, 0, sizeof(sgtServer));
	sgtServer.sin_family = AF_INET;
	sgtServer.sin_port = htons(4000);
	sgtServer.sin_addr.s_addr = inet_addr(SafesockResolve((const char *)pParam));
	if (connect(sghClientSocket, (SOCKADDR *)&sgtServer, sizeof(sgtServer)) == SOCKET_ERROR)
		sghClientSocket = 0;
	return 1;
}

int WINAPI D2NetClientPollConnect(void)
{
	if (D2NetIsLocal())
		return 2;
	if (!WaitForSingleObject(sghConnectThread, 100))
	{
		if (sghClientSocket)
		{
			ClientSetState(1);
			sghClientThread = CreateThread(NULL, 0, ClientReceiveThread, NULL, 0, &sgdwThreadId);
			SetThreadPriority(sghClientThread, THREAD_PRIORITY_ABOVE_NORMAL);
			return 2;
		}
		return 0;
	}
	return 1;
}

DWORD WINAPI D2NetClientInit(int nMode, const char *pszHost)
{
	sgptSystem = NULL;
	sgptQueue0 = NULL;
	InitializeCriticalSection(&sgtPacketSection);
#line 194
	sgptClient = (D2NETCLIENT *)D2ALLOC2(sizeof(D2NETCLIENT));
	memset(sgptClient, 0, sizeof(D2NETCLIENT));
	D2NetSetMode(nMode);
	if (D2NetIsLocal())
	{
		D2NetLocalAck();
		return TRUE;
	}
	sghConnectThread = CreateThread(NULL, 0, ClientConnectThread, (void *)pszHost, 0, &sgdwThreadId);
	return (DWORD)(INT_PTR)sghConnectThread;
}

int WINAPI D2NetClientClose(void)
{
	int nResult;

#line 214
	FogEnterCriticalSection(&sgtPacketSection, __LINE__);
	if (sgptClient)
	{
#line 215
		D2FREE2(sgptClient);
	}
	sgptClient = NULL;
	sgfCltStop = TRUE;
	LeaveCriticalSection(&sgtPacketSection);
	WaitForSingleObject(sghClientThread, 6000);
	D2NetFlush(&sgtPacketSection, &sgptQueue0);
	D2NetFlush(&sgtPacketSection, &sgptSystem);
#line 231
	FogEnterCriticalSection(&sgtPacketSection, __LINE__);
	DeleteCriticalSection(&sgtPacketSection);
	nResult = D2NetIsLocal();
	if (!nResult)
	{
		nResult = SafesockCloseSocket(sghClientSocket);
		sghClientSocket = 0;
		if (nResult == SOCKET_ERROR)
			return WSAGetLastError();
	}
	return nResult;
}

int WINAPI D2NetClientReceiveGameMessage(BYTE *pbBuffer, DWORD dwSize)
{
	return D2NetDequeue(&sgtPacketSection, &sgptSystem, pbBuffer, dwSize);
}

int WINAPI D2NetGetCltSysMsg(BYTE *pbBuffer, DWORD dwSize)
{
	return D2NetDequeue(&sgtPacketSection, &sgptQueue0, pbBuffer, dwSize);
}

void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}

void *__cdecl operator new(unsigned int nSize)
{
	return SMemAlloc(nSize, "new", -1, 0);
}

static BOOL ClientQueueMessages(void)
{
	BYTE abLengths[256];
	D2NETMSG *ptMsg;
	D2NETMSG **pptTail;
	BYTE *pbData;
	DWORD dwLeft;
	int msgSize;
	BOOL fCompressed;
	int i;
	BYTE bLow;
	BYTE bCode;

	pbData = sgptClient->abBuffer;
	dwLeft = sgptClient->dwBufferedBytes;
	fCompressed = FALSE;
	while (dwLeft >= 1)
	{
		if (!D2NetGetServerMessageSize(pbData, dwLeft, &msgSize))
			break;
#line 295
		D2ASSERT(msgSize <= MAX_MSG_SIZE);
		if (msgSize > (int)dwLeft)
			break;
#line 298
		ptMsg = (D2NETMSG *)D2ALLOC2(sizeof(D2NETMSG));
		ptMsg->nSize = msgSize;
		ptMsg->dwQueuedTick = 0;
		ptMsg->ptNext = NULL;
		memcpy(ptMsg->abData, pbData, msgSize);
		if (pbData[0] == 167 && pbData[1])
		{
			fCompressed = TRUE;
			if (pbData[1] == 129)
			{
				for (i = 0; i < 128; i++)
				{
					bLow = pbData[i + 1] & 15;
					bCode = pbData[i + 1];
					abLengths[i * 2] = bLow + 1;
					abLengths[i * 2 + 1] = (bCode >> 4) + 1;
				}
				FogHuffmanSetLengths(abLengths);
			}
		}
		else if (pbData[0] == 143)
			*(DWORD *)&ptMsg->abData[13] = GetTickCount();
		pptTail = pbData[0] < 167 ? &sgptSystem : &sgptQueue0;
		while (*pptTail)
			pptTail = &(*pptTail)->ptNext;
		*pptTail = ptMsg;
		dwLeft -= msgSize;
		pbData += msgSize;
	}
	sgptClient->dwBufferedBytes = dwLeft;
	if (dwLeft && pbData != sgptClient->abBuffer)
		memmove(sgptClient->abBuffer, pbData, dwLeft);
	return fCompressed;
}

DWORD WINAPI ClientReceiveThread(void *pParam)
{
	BYTE abBuffer[2496];
	fd_set tRead;
	struct timeval tTimeout;
	BOOL fCompressed;
	int nResult;
	int nReceived;
	DWORD dwBuffered;
	DWORD dwOffset;
	DWORD dwSize;
	DWORD dwHeader;

	fCompressed = FALSE;
	dwBuffered = 0;
	while (!sgfCltStop)
	{
		FD_ZERO(&tRead);
		FD_SET(sghClientSocket, &tRead);
		tTimeout.tv_sec = 0;
		tTimeout.tv_usec = 100000;
		nResult = select(0, &tRead, NULL, NULL, &tTimeout);
		if (nResult == 0)
			continue;
		if (nResult == SOCKET_ERROR)
		{
			WSAGetLastError();
			ClientSetState(0);
			continue;
		}
		if (!FD_ISSET(sghClientSocket, &tRead))
			continue;
		if (sgfCltStop)
		{
			OutputDebugStringA("Client thread close #3\n");
			ExitThread(0);
		}
#line 396
		FogEnterCriticalSection(&sgtPacketSection, __LINE__);
		if (fCompressed)
		{
			nResult = recv(sghClientSocket, (char *)abBuffer + dwBuffered, 1460, 0);
			if (nResult > 0)
			{
				dwBuffered += nResult;
				dwOffset = 0;
				while (dwBuffered >= 2)
				{
					if (abBuffer[dwOffset] < 240)
						dwSize = abBuffer[dwOffset];
					else
						dwSize = ((abBuffer[dwOffset] & 15) << 8) + abBuffer[dwOffset + 1];
					if (dwBuffered < dwSize)
						break;
					dwHeader = dwSize < 240 ? 1 : 2;
					nResult = FogHuffmanDecode(sgptClient->abBuffer + sgptClient->dwBufferedBytes, sizeof(sgptClient->abBuffer) - sgptClient->dwBufferedBytes, &abBuffer[dwOffset + dwHeader], dwSize - dwHeader);
					dwBuffered -= dwSize;
					dwOffset += dwSize;
					if (nResult > 0)
					{
						sgptClient->dwBufferedBytes += nResult;
						ClientQueueMessages();
					}
				}
				if (dwBuffered && dwOffset)
					memmove(abBuffer, &abBuffer[dwOffset], dwBuffered);
			}
		}
		else
		{
			nReceived = recv(sghClientSocket, (char *)sgptClient->abBuffer + sgptClient->dwBufferedBytes, 1460, 0);
			if (nReceived > 0)
			{
				sgptClient->dwBufferedBytes += nReceived;
				fCompressed = ClientQueueMessages();
			}
		}
		LeaveCriticalSection(&sgtPacketSection);
		if (nResult == SOCKET_ERROR)
		{
			WSAGetLastError();
			ClientSetState(0);
			OutputDebugStringA("Client thread close #5\n");
			ExitThread(0);
		}
		if (nResult == 0)
		{
			ClientSetState(0);
			OutputDebugStringA("Client thread close #6\n");
			ExitThread(0);
		}
	}
	OutputDebugStringA("Client thread close #2\n");
	ExitThread(0);
}

int WINAPI D2NetSendToServer(BYTE bQueue, const BYTE *pbData, int nSize)
{
	WORD wSize;
	int nResult;

	if (!sgptClient)
		return 0;
	if (D2NetIsLocal())
	{
		wSize = (WORD)nSize;
#line 453
		D2ASSERT(wSize <= MAX_MSG_SIZE);
		return ServerInject(pbData, wSize);
	}
	nResult = send(sghClientSocket, (const char *)pbData, nSize, 0);
	if (nResult == SOCKET_ERROR)
	{
		WSAGetLastError();
		ClientSetState(0);
		return 0;
	}
	return nResult;
}

void __fastcall ClientLocalReceive(const BYTE *pbData, int nBytes)
{
	D2NETMSG *ptMsg;
	D2NETMSG *ptTail;
	int nSize;

	while (nBytes > 0)
	{
#line 507
		ptMsg = (D2NETMSG *)D2ALLOC2(sizeof(D2NETMSG));
		if (!D2NetGetServerMessageSize(pbData, nBytes, &nSize))
			return;
#line 513
		D2ASSERT(nSize <= MAX_MSG_SIZE);
#line 514
		D2ASSERT(nSize > 0);
		memcpy(ptMsg, pbData, nSize);
		ptMsg->nSize = nSize;
		ptMsg->dwQueuedTick = GetTickCount();
		ptMsg->ptNext = NULL;
		if (pbData[0] < 167)
			ptTail = sgptSystem;
		else if (pbData[0] < 173)
			ptTail = sgptQueue0;
		else
		{
#line 533
			D2FATAL("Bad message type");
		}
		if (!ptTail)
		{
			if (pbData[0] < 167)
				sgptSystem = ptMsg;
			else if (pbData[0] < 173)
				sgptQueue0 = ptMsg;
			else
			{
#line 540
				D2FATAL("Bad message type");
			}
		}
		else
		{
			while (ptTail->ptNext)
				ptTail = ptTail->ptNext;
			ptTail->ptNext = ptMsg;
		}
		nBytes -= nSize;
		pbData += nSize;
	}
}

void WINAPI D2NetClientGetLocalAddress(char *pszAddress)
{
	SOCKADDR_IN tAddr;
	int nLength;
	char *pszText;

	memset(&tAddr, 0, sizeof(tAddr));
	nLength = sizeof(tAddr);
	getsockname(sghClientSocket, (SOCKADDR *)&tAddr, &nLength);
	pszText = inet_ntoa(tAddr.sin_addr);
	SStrCopy(pszAddress, pszText, 2147483647);
}
