#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\Fog\\Src\\Safesock.cpp"
#include "FogLocal.h"
#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Storm.h"
#include "FogLocalSafesock.h"
#include "Safesock.h"
#include "D2Macros.h"

void __cdecl ErrorManagerLog(const char *pszFormat, ...);

static char sgszLocalAddress[256] = {0};
static char sgszAddress[32] = {0};

int __fastcall SafesockCloseSocket(SOCKET hSocket)
{
	return closesocket(hSocket);
}

BOOL __fastcall SafesockStartup(void)
{
	WSADATA tWsaData;

	return WSAStartup(257, &tWsaData) == 0;
}

int __fastcall SafesockCleanup(void)
{
	return WSACleanup();
}

SAFESOCK *__fastcall SafesockConnect(const char *pszHost, DWORD nPort, LPTHREAD_START_ROUTINE pfnThread, LPVOID pThreadArg, const char *pszName)
{
	return SafesockConnectWithFlags(pszHost, nPort, pfnThread, pThreadArg, pszName, 0);
}

SAFESOCK *__fastcall SafesockConnectWithFlags(const char *pszHost, u_short nPort, LPTHREAD_START_ROUTINE pfnThread, LPVOID pThreadArg, const char *pszName, DWORD dwFlags)
{
	SAFESOCK *ptSock;
	WSADATA tWsaData;
	SOCKADDR_IN tAddress;
	SOCKADDR_IN tLocal;

	BOOL fNoDelay;
	BOOL fKeepAlive;
	int nTimeout;
	u_long dwNonBlocking;
	DWORD dwError;
	BOOL fAsync;
	int i;
	SOCKET hSocket;

#line 196
	ptSock = (SAFESOCK *)D2ALLOC2(sizeof(SAFESOCK));
	for (i = 0; i < (int)(sizeof(SAFESOCK) / sizeof(DWORD)); i++)
		((DWORD *)ptSock)[i] = 0;
	if (pszName)
		SStrCopy(ptSock->szName, pszName, sizeof(ptSock->szName));
	else
		SStrCopy(ptSock->szName, "UNKNOWN", sizeof(ptSock->szName));
	InitializeCriticalSection(&ptSock->tLock);
	dwError = WSAStartup(257, &tWsaData);
	if (dwError)
	{
		ptSock->dwError = dwError;
		ptSock->dwFailedStep = 1;
		DeleteCriticalSection(&ptSock->tLock);
#line 214
		D2FREE2(ptSock);
		return NULL;
	}
	hSocket = socket(AF_INET, SOCK_STREAM, 0);
	ptSock->hSocket = hSocket;
	if (hSocket == INVALID_SOCKET)
	{
		ptSock->dwError = WSAGetLastError();
		ptSock->dwFailedStep = 2;
		DeleteCriticalSection(&ptSock->tLock);
#line 233
		D2FREE2(ptSock);
		return NULL;
	}
	fNoDelay = TRUE;
	setsockopt(hSocket, IPPROTO_TCP, TCP_NODELAY, (const char *)&fNoDelay, sizeof(fNoDelay));
	fKeepAlive = TRUE;
	setsockopt(hSocket, SOL_SOCKET, SO_KEEPALIVE, (const char *)&fKeepAlive, sizeof(fKeepAlive));
	nTimeout = 3000;
	setsockopt(hSocket, SOL_SOCKET, SO_SNDTIMEO, (const char *)&nTimeout, sizeof(nTimeout));
	fAsync = dwFlags & 1;
	if (fAsync)
	{
		dwNonBlocking = 1;
		ioctlsocket(hSocket, FIONBIO, &dwNonBlocking);
	}
	ptSock->fConnecting = TRUE;
	memset(&tAddress, 0, sizeof(tAddress));
	tAddress.sin_family = AF_INET;
	tAddress.sin_port = htons(nPort);
	tAddress.sin_addr.s_addr = inet_addr(pszHost);
	if (connect(hSocket, (SOCKADDR *)&tAddress, sizeof(tAddress)) == SOCKET_ERROR)
	{
		dwError = WSAGetLastError();
		if (!(dwFlags & 1) || dwError != WSAEWOULDBLOCK)
		{
			ptSock->dwError = dwError;
			ptSock->dwFailedStep = 3;
			DeleteCriticalSection(&ptSock->tLock);
#line 276
			D2FREE2(ptSock);
			return NULL;
		}
	}
	if (!fAsync)
	{
		ptSock->fConnected = TRUE;
		ptSock->fConnecting = FALSE;
	}
	if (!sgszLocalAddress[0] || !inet_addr(sgszLocalAddress))
	{
		int nLength;
		nLength = sizeof(tLocal);
		if (getsockname(hSocket, (SOCKADDR *)&tLocal, &nLength) != SOCKET_ERROR)
			strcpy(sgszLocalAddress, inet_ntoa(tLocal.sin_addr));
	}
	if (pfnThread)
		ptSock->hThread = CreateThread(NULL, 0, pfnThread, pThreadArg, 0, &ptSock->dwThreadId);
	return ptSock;
}

void __fastcall SafesockClose(SAFESOCK *ptSock)
{
	SOCKET hSocket;

#line 335
	FOG_ENTER_CRITICAL_SECTION(&ptSock->tLock);
	ptSock->fClosing = TRUE;
	LeaveCriticalSection(&ptSock->tLock);
	if (ptSock->hThread)
		WaitForSingleObject(ptSock->hThread, 5000);
#line 346
	FOG_ENTER_CRITICAL_SECTION(&ptSock->tLock);
	if (ptSock->hThread)
	{
		CloseHandle(ptSock->hThread);
		ptSock->hThread = NULL;
	}
	hSocket = ptSock->hSocket;
	ptSock->hSocket = 0;
	ptSock->fConnected = FALSE;
	if (closesocket(hSocket) == SOCKET_ERROR)
	{
		ptSock->dwError = WSAGetLastError();
		ptSock->dwFailedStep = 5;
	}
	DeleteCriticalSection(&ptSock->tLock);
#line 371
	D2FREE2(ptSock);
}

int __fastcall SafesockRecv(SAFESOCK *ptSock, char *pBuffer, int nLength)
{
	int nResult;

	if (!ptSock || ptSock->fClosing)
		return 0;
#line 387
	FOG_ENTER_CRITICAL_SECTION(&ptSock->tLock);
	nResult = recv(ptSock->hSocket, pBuffer, nLength, 0);
	LeaveCriticalSection(&ptSock->tLock);
	if (nResult <= 0)
	{
		ptSock->dwError = WSAGetLastError();
		ptSock->dwFailedStep = 4;
	}
	return nResult;
}

int __fastcall SafesockSend(SAFESOCK *ptSock, const char *pBuffer, int nLength)
{
	int nResult;

	if (!ptSock || ptSock->fClosing)
		return 0;
#line 412
	FOG_ENTER_CRITICAL_SECTION(&ptSock->tLock);
	nResult = send(ptSock->hSocket, pBuffer, nLength, 0);
	if (nResult != nLength)
	{
		ptSock->dwError = WSAGetLastError();
		ptSock->dwFailedStep = 4;
		nResult = 0;
	}
	LeaveCriticalSection(&ptSock->tLock);
	return nResult;
}

int __fastcall SafesockSendUnlocked(SAFESOCK *ptSock, const char *pBuffer, int nLength)
{
	int nResult;

	nResult = send(ptSock->hSocket, pBuffer, nLength, 0);
	if (WSAGetLastError() == WSAETIMEDOUT)
	{
		nResult = 0;
		ErrorManagerLog("ERROR: Disconnecting socket due to WSAETIMEDOUT\n");
		closesocket(ptSock->hSocket);
	}
	return nResult;
}

void __fastcall SafesockLock(SAFESOCK *ptSock)
{
#line 457
	FOG_ENTER_CRITICAL_SECTION(&ptSock->tLock);
}

void __fastcall SafesockUnlock(SAFESOCK *ptSock)
{
	LeaveCriticalSection(&ptSock->tLock);
}

BOOL __fastcall SafesockCanRead(SAFESOCK *ptSock)
{
	fd_set tExcept;
	fd_set tRead;
	struct timeval tTimeout;
	int nResult;

	if (!ptSock || ptSock->fClosing || !ptSock->fConnected)
		return FALSE;
	tRead.fd_count = 1;
	tRead.fd_array[0] = ptSock->hSocket;
	tExcept.fd_count = 1;
	tExcept.fd_array[0] = ptSock->hSocket;
	tTimeout.tv_sec = 0;
	tTimeout.tv_usec = 100000;
	nResult = select(0, &tRead, NULL, &tExcept, &tTimeout);
	if (ptSock->fClosing || !ptSock->fConnected || !nResult)
		return FALSE;
	if (nResult != SOCKET_ERROR)
	{
		if (!FD_ISSET(ptSock->hSocket, &tExcept))
		{
			if (FD_ISSET(ptSock->hSocket, &tRead))
				return TRUE;
		}
		return FALSE;
	}
	ptSock->dwError = WSAGetLastError();
	ptSock->dwFailedStep = 4;
	return TRUE;
}

BOOL __fastcall SafesockGetPeerName(SAFESOCK *ptSock, SOCKADDR *ptAddress, int *pnLength)
{
	int nResult;

#line 538
	FOG_ENTER_CRITICAL_SECTION(&ptSock->tLock);
	nResult = getpeername(ptSock->hSocket, ptAddress, pnLength);
	LeaveCriticalSection(&ptSock->tLock);
	return nResult != SOCKET_ERROR;
}

const char *__fastcall SafesockGetLocalAddress(void)
{
	SOCKADDR_IN tLocal;
	SOCKADDR_IN tAddress;
	WSADATA tWsaData;
	char szHostName[256];
	HOSTENT *ptHost;
	SOCKET hSocket;
	int nLength;

	tLocal.sin_addr.s_addr = 0;
	WSAStartup(257, &tWsaData);
	if (gethostname(szHostName, sizeof(szHostName)) != SOCKET_ERROR)
	{
		ptHost = gethostbyname(szHostName);
		if (ptHost)
			tLocal.sin_addr.s_addr = *(u_long *)ptHost->h_addr_list[0];
	}
	if (!tLocal.sin_addr.s_addr)
	{
		hSocket = socket(AF_INET, SOCK_DGRAM, 0);
		if (hSocket != INVALID_SOCKET)
		{
			tAddress.sin_family = AF_INET;
			tAddress.sin_port = htons(7);
			tAddress.sin_addr.s_addr = inet_addr("209.67.136.168");
			if (connect(hSocket, (SOCKADDR *)&tAddress, sizeof(tAddress)) != SOCKET_ERROR)
			{
				nLength = sizeof(tLocal);
				getsockname(hSocket, (SOCKADDR *)&tLocal, &nLength);
			}
			closesocket(hSocket);
		}
	}
	sprintf(sgszLocalAddress, "%d.%d.%d.%d", tLocal.sin_addr.S_un.S_un_b.s_b1, tLocal.sin_addr.S_un.S_un_b.s_b2, tLocal.sin_addr.S_un.S_un_b.s_b3, tLocal.sin_addr.S_un.S_un_b.s_b4);
	WSACleanup();
	return sgszLocalAddress;
}

const char *__fastcall SafesockAddressToString(u_long dwAddress)
{
	struct in_addr tAddress;

	tAddress.s_addr = dwAddress;
	strcpy(sgszAddress, inet_ntoa(tAddress));
	return sgszAddress;
}

BOOL __fastcall SafesockGetError(SAFESOCK *ptSock, DWORD *pdwStep, DWORD *pdwError)
{
	*pdwStep = ptSock->dwFailedStep;
	*pdwError = ptSock->dwError;
	return TRUE;
}

const char *__fastcall SafesockResolve(const char *pszHost)
{
	WSADATA tWsaData;
	HOSTENT *ptHost;
	int nField1, nField2, nField3, nField4;

	if (sscanf(pszHost, "%d.%d.%d.%d", &nField1, &nField2, &nField3, &nField4) == 4)
		return pszHost;
	ptHost = gethostbyname(pszHost);
	if (!ptHost)
	{
		if (WSAGetLastError() == WSANOTINITIALISED)
		{
			if (WSAStartup(257, &tWsaData))
				return NULL;
		}
		else
			return NULL;
		ptHost = gethostbyname(pszHost);
		if (!ptHost)
		{
			WSACleanup();
			return NULL;
		}
		WSACleanup();
	}
	strcpy(sgszLocalAddress, inet_ntoa(*(struct in_addr *)ptHost->h_addr_list[0]));
	return sgszLocalAddress;
}

BOOL __fastcall SafesockSetNonBlocking(SAFESOCK *ptSock, u_long dwNonBlocking)
{
	ioctlsocket(ptSock->hSocket, FIONBIO, &dwNonBlocking);
	return TRUE;
}

#define SAFESOCK_ROTL(x, n) (((x) << ((n) & 31)) | ((x) >> (32 - ((n) & 31))))

typedef struct
{
	DWORD adwState[5];
	BYTE abBlock[64];
} SAFESOCKDIGESTCTX;

void __fastcall SafesockDigestFirstBlock(DWORD *pdwDigest, const BYTE *pbData, DWORD dwLength)
{
	SAFESOCKDIGESTCTX tCtx;
	DWORD adwW[80];
	DWORD dwA, dwB, dwC, dwD, dwE, dwTemp;
	DWORD dwDone, dwChunk;
	DWORD i;

	tCtx.adwState[0] = 1732584193;
	tCtx.adwState[1] = 0xEFCDAB89;
	tCtx.adwState[2] = 0x98BADCFE;
	tCtx.adwState[3] = 271733878;
	tCtx.adwState[4] = 0xC3D2E1F0;
	for (dwDone = 0; dwDone < dwLength; dwDone += 64)
	{
		dwChunk = dwLength - dwDone > 64 ? 64 : dwLength - dwDone;
		memcpy(tCtx.abBlock, pbData, dwChunk);
		if (dwChunk < 64)
			memset(tCtx.abBlock + dwChunk, 0, 64 - dwChunk);
		memcpy(adwW, tCtx.abBlock, 64);
		for (i = 16; 80 > i; i++)
			adwW[i] = SAFESOCK_ROTL(1, adwW[i - 3] ^ adwW[i - 8] ^ adwW[i - 14] ^ adwW[i - 16]);
		dwA = tCtx.adwState[0];
		dwB = tCtx.adwState[1];
		dwC = tCtx.adwState[2];
		dwD = tCtx.adwState[3];
		dwE = tCtx.adwState[4];
		for (i = 0; i < 20; i++)
		{
			dwTemp = SAFESOCK_ROTL(dwA, 5) + ((dwB & dwC) | (~dwB & dwD)) + adwW[i] + dwE + 1518500249;
			dwE = dwD;
			dwD = dwC;
			dwC = SAFESOCK_ROTL(dwB, 30);
			dwB = dwA;
			dwA = dwTemp;
		}
		for (; i < 40; i++)
		{
			dwTemp = SAFESOCK_ROTL(dwA, 5) + (dwB ^ dwC ^ dwD) + adwW[i] + dwE + 1859775393;
			dwE = dwD;
			dwD = dwC;
			dwC = SAFESOCK_ROTL(dwB, 30);
			dwB = dwA;
			dwA = dwTemp;
		}
		for (; i < 60; i++)
		{
			dwTemp = SAFESOCK_ROTL(dwA, 5) + (((dwB | dwC) & dwD) | (dwB & dwC)) + adwW[i] + dwE + 0x8F1BBCDC;
			dwE = dwD;
			dwD = dwC;
			dwC = SAFESOCK_ROTL(dwB, 30);
			dwB = dwA;
			dwA = dwTemp;
		}
		for (; i < 80; i++)
		{
			dwTemp = SAFESOCK_ROTL(dwA, 5) + (dwB ^ dwC ^ dwD) + adwW[i] + dwE + 0xCA62C1D6;
			dwE = dwD;
			dwD = dwC;
			dwC = SAFESOCK_ROTL(dwB, 30);
			dwB = dwA;
			dwA = dwTemp;
		}
		tCtx.adwState[0] += dwA;
		tCtx.adwState[1] += dwB;
		tCtx.adwState[2] += dwC;
		tCtx.adwState[3] += dwD;
		tCtx.adwState[4] += dwE;
		for (i = 0; i < 80; i++)
			adwW[i] = 0;
	}
	memcpy(pdwDigest, tCtx.adwState, sizeof(tCtx.adwState));
}

void __fastcall SafesockDigest(DWORD *pdwDigest, const BYTE *pbData, DWORD dwLength)
{
	SAFESOCKDIGESTCTX tCtx;
	DWORD adwW[80];
	DWORD dwA, dwB, dwC, dwD, dwE, dwTemp;
	DWORD dwDone, dwChunk;
	DWORD i;
	const BYTE *pbBlock;

	pbBlock = pbData;
	tCtx.adwState[0] = 1732584193;
	tCtx.adwState[1] = 0xEFCDAB89;
	tCtx.adwState[2] = 0x98BADCFE;
	tCtx.adwState[3] = 271733878;
	tCtx.adwState[4] = 0xC3D2E1F0;
	for (dwDone = 0; dwDone < dwLength; dwDone += 64)
	{
		dwChunk = dwLength - dwDone > 64 ? 64 : dwLength - dwDone;
		memcpy(tCtx.abBlock, pbBlock, dwChunk);
		pbBlock += 64;
		if (dwChunk < 64)
			memset(tCtx.abBlock + dwChunk, 0, 64 - dwChunk);
		memcpy(adwW, tCtx.abBlock, 64);
		for (i = 16; i < 80; i++)
		{
			dwTemp = adwW[i - 3] ^ adwW[i - 8] ^ adwW[i - 14] ^ adwW[i - 16];
			adwW[i] = SAFESOCK_ROTL(1, dwTemp);
		}
		dwA = tCtx.adwState[0];
		dwB = tCtx.adwState[1];
		dwC = tCtx.adwState[2];
		dwD = tCtx.adwState[3];
		dwE = tCtx.adwState[4];
		for (i = 0; 20 > i; i++)
		{
			dwTemp = SAFESOCK_ROTL(dwA, 5) + ((dwB & dwC) | (~dwB & dwD)) + adwW[i] + dwE + 1518500249;
			dwE = dwD;
			dwD = dwC;
			dwC = SAFESOCK_ROTL(dwB, 30);
			dwB = dwA;
			dwA = dwTemp;
		}
		for (; 40 > i; i++)
		{
			dwTemp = SAFESOCK_ROTL(dwA, 5) + (dwB ^ dwC ^ dwD) + adwW[i] + dwE + 1859775393;
			dwE = dwD;
			dwD = dwC;
			dwC = SAFESOCK_ROTL(dwB, 30);
			dwB = dwA;
			dwA = dwTemp;
		}
		for (; 60 > i; i++)
		{
			dwTemp = SAFESOCK_ROTL(dwA, 5) + (((dwB | dwC) & dwD) | (dwB & dwC)) + adwW[i] + dwE + 0x8F1BBCDC;
			dwE = dwD;
			dwD = dwC;
			dwC = SAFESOCK_ROTL(dwB, 30);
			dwB = dwA;
			dwA = dwTemp;
		}
		for (; i < 80; i++)
		{
			dwTemp = SAFESOCK_ROTL(dwA, 5) + (dwB ^ dwC ^ dwD) + adwW[i] + dwE + 0xCA62C1D6;
			dwE = dwD;
			dwD = dwC;
			dwC = SAFESOCK_ROTL(dwB, 30);
			dwB = dwA;
			dwA = dwTemp;
		}
		tCtx.adwState[0] += dwA;
		tCtx.adwState[1] += dwB;
		tCtx.adwState[2] += dwC;
		tCtx.adwState[3] += dwD;
		tCtx.adwState[4] += dwE;
		for (i = 0; i < 80; i++)
			adwW[i] = 0;
	}
	memcpy(pdwDigest, tCtx.adwState, sizeof(tCtx.adwState));
}
