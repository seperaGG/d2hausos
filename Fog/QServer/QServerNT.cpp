#define D2_THIS_FILE "C:\\D2\\Source\\Fog\\Src\\QServer\\QServerNT.cpp"
#include "FogLocal.h"
#include <winsock.h>
#include "QServer.h"
#include "Storm.h"
#include "D2Macros.h"

static DWORD __stdcall QServerNTAcceptThread(void *pContext);
static DWORD __stdcall QServerNTReadThread(void *pContext);
static BOOL __fastcall QServerNTProcess(QSERVER *ptServer, int nConnection, DWORD dwMilliseconds);
static BOOL __fastcall QServerNTRead(QSERVER *ptServer, QSCLIENT *ptClient);
static BOOL __fastcall QServerNTWrite(QSERVER *ptServer, QSCLIENT *ptClient);
static __inline void QServerNTQueue(QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes);
static __inline SOCKET QServerNTAccept(QSERVER *ptServer, int nConnection);
static __inline void QServerNTWriteDone(QSERVER *ptServer, QSCLIENT *ptClient);

BOOL __fastcall QServerNTStart(QSERVER *ptServer, u_short nPort)
{
	WSADATA tWsaData;

	ptServer->nAddressLimit = 1;
	if (WSAStartup(257, &tWsaData))
		return FALSE;
	return QServerNTAddPort(ptServer, nPort);
}

SOCKET __fastcall QServerNTAddPort(QSERVER *ptServer, u_short nPort)
{
	HANDLE hPort;
	SOCKET hSocket;
	SOCKADDR_IN tAddress;
	BOOL fNoDelay;
	BOOL fKeepAlive;
	u_long dwNonBlocking;
	QSTHREADARG *ptArg;
	int nConnection;

	hPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 0);
#line 76
	D2ASSERT(hPort);
	hSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (hSocket == INVALID_SOCKET)
	{
		ErrorManagerLog("[SERVER]  QSNTInit failed on socket() - err=%d", WSAGetLastError());
		return 0;
	}
	fNoDelay = TRUE;
	setsockopt(hSocket, IPPROTO_TCP, TCP_NODELAY, (const char *)&fNoDelay, sizeof(fNoDelay));
	fKeepAlive = TRUE;
	setsockopt(hSocket, SOL_SOCKET, SO_KEEPALIVE, (const char *)&fKeepAlive, sizeof(fKeepAlive));
	dwNonBlocking = 1;
	ioctlsocket(hSocket, FIONBIO, &dwNonBlocking);
	memset(&tAddress, 0, sizeof(tAddress));
	tAddress.sin_family = AF_INET;
	tAddress.sin_port = htons(nPort);
	if (bind(hSocket, (SOCKADDR *)&tAddress, sizeof(tAddress)) == SOCKET_ERROR)
	{
		ErrorManagerLog("[SERVER]  QSNTInit failed on bind() - err=%d", WSAGetLastError());
		SafesockCloseSocket(hSocket);
		return 0;
	}
	if (listen(hSocket, 250) == SOCKET_ERROR)
	{
		ErrorManagerLog("[SERVER]  QSNTInit failed on listen() - err=%d", WSAGetLastError());
		SafesockCloseSocket(hSocket);
		return 0;
	}
	nConnection = ptServer->nNumConnections++;
	ptServer->ahPorts[nConnection] = hPort;
	ptServer->anPorts[nConnection] = nPort;
	ptServer->ahListenSockets[nConnection] = hSocket;
	ptServer->adwConnectionValues[nConnection] = 1;
#line 151
	ptArg = (QSTHREADARG *)D2ALLOC2(sizeof(QSTHREADARG));
	ptArg->ptServer = ptServer;
	ptArg->nConnection = nConnection;
	ptServer->ahThreads[nConnection] = CreateThread(NULL, 0, QServerNTAcceptThread, ptArg, 0, &ptServer->adwThreadIds[nConnection]);
	QServerNoteThread(ptServer->adwThreadIds[nConnection], ptServer->ahThreads[nConnection]);
	ErrorManagerLog("Created Thread ID: %04x for NetServer", ptServer->adwThreadIds[nConnection]);
	if (ptServer->readInThread)
	{
#line 168
		ptArg = (QSTHREADARG *)D2ALLOC2(sizeof(QSTHREADARG));
		ptArg->ptServer = ptServer;
		ptArg->nConnection = nConnection;
		ptServer->ahReadThreads[nConnection] = CreateThread(NULL, 0, QServerNTReadThread, ptArg, 0, &ptServer->adwReadThreadIds[nConnection]);
		QServerNoteThread(ptServer->adwReadThreadIds[nConnection], ptServer->ahReadThreads[nConnection]);
		ErrorManagerLog("Created Thread ID: %04x for Read", ptServer->adwReadThreadIds[nConnection]);
	}
	return hSocket;
}

void __fastcall QServerNTStop(QSERVER *ptServer)
{
	HANDLE ahHandles[2 * QSERVER_CONNECTIONS];
	int nHandles;
	int i;

	EnterCriticalSection(&ptServer->tLock);
	nHandles = 0;
	for (i = 0; i < QSERVER_CONNECTIONS; i++)
	{
		if (ptServer->ahThreads[i])
			ahHandles[nHandles++] = ptServer->ahThreads[i];
		ptServer->afStopThread[i] = TRUE;
		if (ptServer->readInThread && ptServer->ahReadThreads[i])
			ahHandles[nHandles++] = ptServer->ahReadThreads[i];
		ptServer->afStopReadThread[i] = TRUE;
	}
	LeaveCriticalSection(&ptServer->tLock);
	if (nHandles > 0)
		WaitForMultipleObjects(nHandles, ahHandles, TRUE, 1000);
	for (i = 0; i < QSERVER_CONNECTIONS; i++)
	{
		if (ptServer->ahThreads[i])
		{
			CloseHandle(ptServer->ahThreads[i]);
			ptServer->ahThreads[i] = NULL;
			ptServer->adwThreadIds[i] = 0;
		}
		if (ptServer->readInThread && ptServer->ahReadThreads[i])
		{
			CloseHandle(ptServer->ahReadThreads[i]);
			ptServer->ahReadThreads[i] = NULL;
			ptServer->adwReadThreadIds[i] = 0;
		}
	}
}

static DWORD __stdcall QServerNTAcceptThread(void *pContext)
{
	QSTHREADARG *ptArg;
	QSERVER *ptServer;
	fd_set tRead;
	struct timeval tTimeout;
	LARGE_INTEGER qwStart;
	LARGE_INTEGER qwEnd;
	DWORD dwCount;
	DWORD dwValue;
	DWORD dwSleep;
	int nConnection;
	int nResult;

	ptArg = (QSTHREADARG *)pContext;
	ptServer = ptArg->ptServer;
	nConnection = ptArg->nConnection;
#line 254
	D2FREE2(ptArg);
	ErrorManagerLog("Started sAcceptThread:conn=%d socket=%d", nConnection, ptServer->ahListenSockets[nConnection]);
	dwCount = 0;
	while (1)
	{
		if (ptServer->afStopThread[nConnection])
		{
			EnterCriticalSection(&ptServer->tLock);
			ptServer->afStopThread[nConnection] = FALSE;
			LeaveCriticalSection(&ptServer->tLock);
			QServerEndThread(0);
			return TRUE;
		}
		QServerAgeBlocks(ptServer);
		if (nConnection == 0)
			CriticalSectionTimerDump();
		tRead.fd_array[0] = ptServer->ahListenSockets[nConnection];
		tRead.fd_count = 1;
		tTimeout.tv_sec = 0;
		tTimeout.tv_usec = 0;
		nResult = select(0, &tRead, NULL, NULL, &tTimeout);
		if (nResult == SOCKET_ERROR)
		{
			QServerEndThread(0);
			return TRUE;
		}
		if (nResult)
		{
			QueryPerformanceCounter(&qwStart);
			SetThreadPriority(ptServer->ahThreads[nConnection], THREAD_PRIORITY_NORMAL);
			QServerNTAccept(ptServer, nConnection);
			QueryPerformanceCounter(&qwEnd);
			EnterCriticalSection(&ptServer->tStatsLock);
			*(__int64 *)ptServer->tStats.adwAcceptTime[nConnection] += qwEnd.QuadPart - qwStart.QuadPart;
			LeaveCriticalSection(&ptServer->tStatsLock);
			dwCount++;
		}
		else
			Sleep(20);
		if (nResult && dwCount >= ptServer->adwConnectionValues[nConnection])
		{
			dwValue = ptServer->adwConnectionValues[nConnection];
			dwCount = 0;
			dwSleep = 100;
			if (dwValue > 24)
				dwSleep = 10;
			else if (dwValue > 16)
				dwSleep = 20;
			else if (dwValue > 8)
				dwSleep = 50;
			Sleep(dwSleep);
		}
	}
}

BOOL __fastcall QServerNTSend(QSERVER *ptServer, QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes)
{
	int nClientId;
	int nSent;

	EnterCriticalSection(&ptClient->tLock);
	ptClient->dwWriteTime = AsyncDataGetTime();
	if (ptClient->ptSendQueue)
		QServerNTQueue(ptClient, pbData, dwBytes);
	else
	{
		if (ptClient->hSocket == INVALID_SOCKET)
		{
			nClientId = ptClient->clientID;
			LeaveCriticalSection(&ptClient->tLock);
#line 469
			QServerCloseClient(ptServer, nClientId, D2_THIS_FILE, __LINE__);
			QServerClientRelease(ptServer, ptClient);
			return FALSE;
		}
		nSent = send(ptClient->hSocket, (const char *)pbData, dwBytes, 0);
		if (nSent == SOCKET_ERROR)
		{
			if (WSAGetLastError() != WSAEWOULDBLOCK)
			{
				nClientId = ptClient->clientID;
				LeaveCriticalSection(&ptClient->tLock);
#line 489
				QServerCloseClient(ptServer, nClientId, D2_THIS_FILE, __LINE__);
				return FALSE;
			}
			nSent = 0;
		}
		if ((DWORD)nSent < dwBytes)
		{
			QServerNTQueue(ptClient, pbData + nSent, dwBytes - nSent);
			QServerNTWrite(ptServer, ptClient);
		}
	}
	LeaveCriticalSection(&ptClient->tLock);
	return TRUE;
}

static DWORD __stdcall QServerNTReadThread(void *pContext)
{
	QSTHREADARG *ptArg;
	QSERVER *ptServer;
	int nConnection;

	ptArg = (QSTHREADARG *)pContext;
	ptServer = ptArg->ptServer;
	nConnection = ptArg->nConnection;
#line 609
	D2FREE2(ptArg);
#line 610
	D2ASSERT(ptServer->readInThread);
	ErrorManagerLog("Started sReadThread:conn=%d", nConnection);
	while (1)
	{
		if (ptServer->afStopReadThread[nConnection])
			break;
		QServerNTProcess(ptServer, nConnection, 50);
	}
	EnterCriticalSection(&ptServer->tLock);
	ptServer->afStopReadThread[nConnection] = FALSE;
	LeaveCriticalSection(&ptServer->tLock);
	QServerEndThread(0);
	return TRUE;
}

BOOL __fastcall QServerNTPump(QSERVER *ptServer, DWORD dwMilliseconds)
{
	int i;

	if (ptServer->readInThread)
		return TRUE;
	for (i = 0; i < QSERVER_CONNECTIONS; i++)
	{
		if (ptServer->ahListenSockets[i] != INVALID_SOCKET)
			QServerNTProcess(ptServer, i, dwMilliseconds);
	}
	return TRUE;
}

static BOOL __fastcall QServerNTProcess(QSERVER *ptServer, int nConnection, DWORD dwMilliseconds)
{
	QSCLIENT *ptClient;
	QSCLIENT *ptOwner;
	const char *pszType;
	DWORD dwStart;
	DWORD dwBytes;
	DWORD dwKey;
	DWORD dwTag;
	DWORD dwError;
	BOOL fResult;
	BOOL fOk;
	BOOL fRead;
	BOOL fWrite;

	fResult = FALSE;
	dwStart = GetTickCount();
	while (TRUE)
	{
		OVERLAPPED *ptOverlapped;

		if (dwStart - GetTickCount() > 100)
			break;
		ptClient = NULL;
		fOk = GetQueuedCompletionStatus(ptServer->ahPorts[nConnection], &dwBytes, &dwKey, &ptOverlapped, dwMilliseconds);
		fRead = FALSE;
		fWrite = FALSE;
		if (fOk || ptOverlapped)
		{
			ptClient = QServerFindClient(ptServer, dwKey);
			if (!ptClient)
			{
				QServerTrace("REF", "GQCS0 NULL ptClient  nClientId=%d", dwKey);
				dwMilliseconds = 0;
				continue;
			}
			if (ptClient->lRefCount < 1 || ptClient->lRefCount >= 3)
				QServerTrace("REF", "GQCS1 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
			ptOwner = NULL;
			dwTag = *(DWORD *)(ptOverlapped + 1);
			fRead = (dwTag & 1) == 1;
			fWrite = (dwTag & 3) == 2;
			if (fRead)
				ptOwner = CONTAINING_RECORD(ptOverlapped, QSCLIENT, tReadOverlapped);
			else if (fWrite)
				ptOwner = CONTAINING_RECORD(ptOverlapped, QSCLIENT, tWriteOverlapped);
			if (ptClient != ptOwner)
				QServerTrace("", "GQCS1b nClientId %d does not match overlapped ptClient 0x%08X %d", dwKey, ptClient, dwTag);
		}
		dwError = GetLastError();
		if (fOk)
		{
			if (!dwBytes)
			{
				if (fRead)
					pszType = "READ";
				else if (fWrite)
					pszType = "WRITE";
				else
					pszType = "*UNKNOWN*";
				QServerTrace("QSRV", "[NTRdQ]          0 bytes on client %d refcount=%d %s", ptClient->clientID, ptClient->lRefCount, pszType);
				if (ptClient->hSocket != INVALID_SOCKET)
				{
#line 782
					QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
				}
				if (ptClient->lRefCount != 1)
					QServerTrace("REF", "GQCS2b client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
				QServerClientRelease(ptServer, ptClient);
			}
			else if (fWrite)
			{
				QServerNTWriteDone(ptServer, ptClient);
				QServerClientRelease(ptServer, ptClient);
			}
			else if (fRead)
			{
				EnterCriticalSection(&ptClient->tLock);
				ptClient->readOverlappedTag &= ~4;
				ptClient->nMsgBuffSize += dwBytes;
				ptClient->dwReadTime = AsyncDataGetTime();
				LeaveCriticalSection(&ptClient->tLock);
				QServerParse(ptServer, ptClient);
				fResult = TRUE;
				if (!ptClient->fClosing)
					QServerNTRead(ptServer, ptClient);
				QServerClientRelease(ptServer, ptClient);
			}
			else
			{
				QServerNothing(ptServer);
				ErrorManagerLog("WARNING: IO Completion on unknown overlapped structure.");
				ErrorManagerLog("  IOCP = 0x%08X/0x%08X, ptClient = 0x%08X/0x%08X.", CONTAINING_RECORD(ptOverlapped, QSCLIENT, tReadOverlapped), ptOverlapped, ptClient, &ptClient->tReadOverlapped);
				QServerTrace("QSRV", "WARNING: IO Completion on unknown overlapped structure.");
				QServerTrace("QSRV", "  IOCP = 0x%08X/0x%08X, ptClient = 0x%08X/0x%08X.", CONTAINING_RECORD(ptOverlapped, QSCLIENT, tReadOverlapped), ptOverlapped, ptClient, &ptClient->tReadOverlapped);
			}
		}
		else if (ptOverlapped && ptClient)
		{
			QServerTrace("QSRV", "[NTRdQ]          I/O err %d on client %d refcount=%d", dwError, ptClient->clientID, ptClient->lRefCount);
			if (ptClient->lRefCount <= 1)
				QServerTrace("REF", "GQCS3 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 883
			QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
			if (ptClient->lRefCount != 1)
				QServerTrace("REF", "GQCS4 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
			QServerClientRelease(ptServer, ptClient);
		}
		else
		{
			if (dwError == WAIT_TIMEOUT)
				break;
#line 894
			D2ASSERT(0);
		}
		dwMilliseconds = 0;
	}
	return fResult;
}

static BOOL __fastcall QServerNTRead(QSERVER *ptServer, QSCLIENT *ptClient)
{
	BYTE *pbBuffer;
	DWORD dwBuffLeft;
	int nClientId;
	BOOL fResult;

	EnterCriticalSection(&ptClient->tLock);
	pbBuffer = ptClient->abMsgBuff + ptClient->nMsgBuffSize;
	dwBuffLeft = READ_BUFFER_SIZE - ptClient->nMsgBuffSize;
	if (dwBuffLeft <= 0)
	{
		ErrorManagerLog("sQSNTRead: dwBuffLeft <= 0");
		if (ptClient->lRefCount != 1)
			QServerTrace("REF", "QR1 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 929
		QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
		LeaveCriticalSection(&ptClient->tLock);
		return FALSE;
	}
#line 937
	D2ASSERT((ptClient->readOverlappedTag & 4) == 0);
	ptClient->readOverlappedTag |= 4;
#line 940
	D2ASSERT(!ptClient->tReadOverlapped.hEvent);
	if (ptClient->hSocket == INVALID_SOCKET)
	{
		nClientId = ptClient->clientID;
		LeaveCriticalSection(&ptClient->tLock);
#line 952
		QServerCloseClient(ptServer, nClientId, D2_THIS_FILE, __LINE__);
		QServerClientRelease(ptServer, ptClient);
		return FALSE;
	}
	QServerClientAddRef(ptServer, ptClient);
	fResult = ReadFile((HANDLE)ptClient->hSocket, pbBuffer, dwBuffLeft, &ptClient->dwBytesRead, &ptClient->tReadOverlapped);
	if (!fResult && GetLastError() == ERROR_IO_PENDING)
		fResult = TRUE;
	if (fResult)
	{
		LeaveCriticalSection(&ptClient->tLock);
		return fResult;
	}
	if (ptClient->lRefCount <= 1)
		QServerTrace("REF", "QR2 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
	QServerClientRelease(ptServer, ptClient);
	if (ptClient->lRefCount != 1)
		QServerTrace("REF", "QR3 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 985
	QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
	return FALSE;
}

static __inline void QServerNTQueue(QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes)
{
	QSSENDBUF *ptBuffer;
	QSSENDBUF *ptTail;

#line 1001
	ptBuffer = (QSSENDBUF *)D2ALLOC2(dwBytes + sizeof(QSSENDBUF));
	memcpy(ptBuffer + 1, pbData, dwBytes);
	ptBuffer->dwDataSize = dwBytes;
	ptBuffer->ptNext = NULL;
	EnterCriticalSection(&ptClient->tLock);
	if (!ptClient->ptSendQueue)
		ptClient->ptSendQueue = ptBuffer;
	else
	{
		for (ptTail = ptClient->ptSendQueue; ptTail->ptNext; ptTail = ptTail->ptNext)
			;
		ptTail->ptNext = ptBuffer;
	}
	LeaveCriticalSection(&ptClient->tLock);
}

static __inline SOCKET QServerNTAccept(QSERVER *ptServer, int nConnection)
{
	QSCLIENT *ptClient;
	SOCKADDR_IN tAddress;
	SOCKET hNewSocket;
	u_long dwNonBlocking;
	const char *pszReason;
	int nLength;
	int nReason;

	memset(&tAddress, 0, sizeof(tAddress));
	nLength = sizeof(tAddress);
	EnterCriticalSection(&ptServer->tStatsLock);
	ptServer->tStats.adwAccepts[nConnection]++;
	LeaveCriticalSection(&ptServer->tStatsLock);
	hNewSocket = accept(ptServer->ahListenSockets[nConnection], (SOCKADDR *)&tAddress, &nLength);
	if (hNewSocket == INVALID_SOCKET)
	{
		EnterCriticalSection(&ptServer->tStatsLock);
		ptServer->tStats.adwAcceptErrors[nConnection]++;
		LeaveCriticalSection(&ptServer->tStatsLock);
		if (WSAGetLastError() == WSAEWOULDBLOCK)
			return INVALID_SOCKET;
		return INVALID_SOCKET;
	}
	if (QServerIsBlocked(ptServer, tAddress.sin_addr))
		nReason = 1;
	else if (QServerAddressFull(ptServer, &tAddress.sin_addr.s_addr))
	{
#line 1086
		QSBanByAddr(ptServer, &tAddress.sin_addr.s_addr, D2_THIS_FILE, __LINE__);
		nReason = 2;
	}
	else if (!QServerAllowConnect(ptServer, &tAddress.sin_addr.s_addr) && !QServerIsFiltered(ptServer, tAddress.sin_addr))
	{
#line 1094
		QServerBlockAddress(ptServer, tAddress.sin_addr, D2_THIS_FILE, __LINE__);
		nReason = 3;
	}
	else
		nReason = 0;
	if (nReason)
	{
		EnterCriticalSection(&ptServer->tStatsLock);
		ptServer->tStats.adwRejects[nConnection]++;
		LeaveCriticalSection(&ptServer->tStatsLock);
		if (nReason == 1)
			pszReason = "user on hack list";
		else if (nReason == 2)
			pszReason = "user logged on twice";
		else
			pszReason = "user spamming with reconnects";
		QServerTrace("HACK", "[sQSNTAccept]               *** Deleted socket %d (%s) - %s ***", hNewSocket, inet_ntoa(tAddress.sin_addr), pszReason);
		SafesockCloseSocket(hNewSocket);
		return INVALID_SOCKET;
	}
	ptClient = QSrvAddClient(ptServer, hNewSocket, tAddress.sin_addr.s_addr);
	ptClient->nConnection = nConnection;
	dwNonBlocking = 1;
	ioctlsocket(hNewSocket, FIONBIO, &dwNonBlocking);
#line 1130
	D2ASSERT(ptClient->hSocket == hNewSocket);
	CreateIoCompletionPort((HANDLE)hNewSocket, ptServer->ahPorts[nConnection], ptClient->clientID, 0);
	if (!QServerNTRead(ptServer, ptClient))
	{
		EnterCriticalSection(&ptServer->tStatsLock);
		ptServer->tStats.adwReadFails[nConnection]++;
		LeaveCriticalSection(&ptServer->tStatsLock);
		return INVALID_SOCKET;
	}
	if (ptServer->pfnAccept)
	{
#line 1149
		ptServer->pfnAccept(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
	}
	EnterCriticalSection(&ptServer->tStatsLock);
	ptServer->tStats.adwAccepted[nConnection]++;
	LeaveCriticalSection(&ptServer->tStatsLock);
	return hNewSocket;
}

static BOOL __fastcall QServerNTWrite(QSERVER *ptServer, QSCLIENT *ptClient)
{
	DWORD dwWritten;
	BOOL fResult;
	QSSENDBUF *ptBuffer;

	if (!ptClient->ptSendQueue)
		return TRUE;
	QServerClientAddRef(ptServer, ptClient);
	ptBuffer = ptClient->ptSendQueue;
#line 1179
	D2ASSERT(ptClient->hSocket != INVALID_SOCKET);
	fResult = WriteFile((HANDLE)ptClient->hSocket, ptBuffer + 1, ptBuffer->dwDataSize, &dwWritten, &ptClient->tWriteOverlapped);
#line 1186
	D2ASSERT((ptClient->writeOverlappedTag & 4) == 0);
	ptClient->writeOverlappedTag |= 4;
	if (!fResult && GetLastError() != ERROR_IO_PENDING)
	{
		if (ptClient->lRefCount <= 1)
			QServerTrace("REF", "QW1 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
		QServerClientRelease(ptServer, ptClient);
		if (ptClient->lRefCount != 1)
			QServerTrace("REF", "QW2 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 1199
		QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	return TRUE;
}

static __inline void QServerNTWriteDone(QSERVER *ptServer, QSCLIENT *ptClient)
{
	QSSENDBUF *ptBuffer;

	EnterCriticalSection(&ptClient->tLock);
	ptClient->writeOverlappedTag &= ~4;
	LeaveCriticalSection(&ptClient->tLock);
	EnterCriticalSection(&ptClient->tLock);
	ptBuffer = ptClient->ptSendQueue;
	ptClient->ptSendQueue = ptBuffer->ptNext;
	LeaveCriticalSection(&ptClient->tLock);
#line 1259
	D2FREE2(ptBuffer);
	EnterCriticalSection(&ptClient->tLock);
	if (!ptClient->fClosing)
		QServerNTWrite(ptServer, ptClient);
	LeaveCriticalSection(&ptClient->tLock);
}
