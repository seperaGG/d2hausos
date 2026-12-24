#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\Fog\\Src\\QServer\\QServerNT.cpp"
#include "FogLocal.h"
#include <winsock.h>
#include "QServer.h"
#include "Storm.h"
#include "D2Macros.h"

static DWORD __stdcall QServerNTAcceptThread(void *pContext);
static DWORD __stdcall QServerNTReadThread(void *pContext);
static BOOL __fastcall QServerNTProcess(QSERVER *ptServer, int nConnection, DWORD dwMilliseconds);
static BOOL __fastcall QServerNTRead(QSERVER *ptServer, QSCLIENT *ptClient, BOOL fLog);
static BOOL __fastcall QServerNTWrite(QSERVER *ptServer, QSCLIENT *ptClient);
static __inline void QServerNTQueue(QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes);
static __inline SOCKET QServerNTAccept(QSERVER *ptServer, int nConnection);
void QServerNTRemoveFromQueue(QSCLIENT *ptClient);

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

#line 198
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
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
	LARGE_INTEGER tNext;
	DWORD dwNow;
	int nConnection;
	int nResult;
	int nPriority;
	int i;
	__int64 *pqwStamps;
	__int64 *pqwStepTime;

	ptArg = (QSTHREADARG *)pContext;
	ptServer = ptArg->ptServer;
	nConnection = ptArg->nConnection;
#line 254
	D2FREE2(ptArg);
	ErrorManagerLog("Started sAcceptThread:conn=%d socket=%d", nConnection, ptServer->ahListenSockets[nConnection]);
	tNext.HighPart = GetTickCount();
	while (1)
	{
		if (ptServer->afStopThread[nConnection])
		{
#line 271
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
			ptServer->afStopThread[nConnection] = FALSE;
			LeaveCriticalSection(&ptServer->tLock);
			QServerEndThread(0);
			return TRUE;
		}
		dwNow = GetTickCount();
		if (abs((int)(tNext.HighPart - dwNow)) > 2000)
			tNext.HighPart = dwNow;
		if ((int)(tNext.HighPart - dwNow) > 0)
		{
			Sleep(10);
			continue;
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
			nPriority = GetThreadPriority(ptServer->ahThreads[nConnection]);
			if (nPriority != THREAD_PRIORITY_ERROR_RETURN)
				SetThreadPriority(ptServer->ahThreads[nConnection], nPriority);
			QServerNTAccept(ptServer, nConnection);
			QueryPerformanceCounter(&qwEnd);
#line 336
			FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
			*(__int64 *)ptServer->atStats[nConnection].adwAcceptTime += qwEnd.QuadPart - qwStart.QuadPart;
			pqwStamps = (__int64 *)ptServer->atStats[nConnection].adwStamps;
			pqwStepTime = (__int64 *)ptServer->atStats[nConnection].adwStepTime;
			for (i = 1; i < QSSTATS_STAMPS; i++)
			{
				if (!pqwStamps[i])
					pqwStamps[i] = pqwStamps[i - 1];
			}
			for (i = QSSTATS_STAMPS - 1; i > 0; i--)
				pqwStepTime[i] += pqwStamps[i] - pqwStamps[i - 1];
			LeaveCriticalSection(&ptServer->tStatsLock);
			tNext.QuadPart += ((__int64)1000 << 32) / 115;
			Sleep(0);
		}
		else
			Sleep(20);
	}
}

BOOL __fastcall QServerNTSend(QSERVER *ptServer, QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes)
{
	int nClientId;
	int nSent;

#line 493
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
	ptClient->dwWriteTime = AsyncDataGetTime();
	if (ptClient->ptSendQueue)
		QServerNTQueue(ptClient, pbData, dwBytes);
	else
	{
		if (ptClient->hSocket == INVALID_SOCKET)
		{
			nClientId = ptClient->clientID;
#line 524
			FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 525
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
#line 541
				FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
#line 545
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
#line 596
	FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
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
#line 667
	D2FREE2(ptArg);
#line 668
	D2ASSERT(ptServer->readInThread);
	ErrorManagerLog("Started sReadThread:conn=%d", nConnection);
	while (1)
	{
		if (ptServer->afStopReadThread[nConnection])
			break;
		QServerNTProcess(ptServer, nConnection, 50);
	}
#line 675
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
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
#line 840
					QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
				}
				if (ptClient->lRefCount != 1)
					QServerTrace("REF", "GQCS2b client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
				QServerClientRelease(ptServer, ptClient);
			}
			else if (fWrite)
			{
				QServerNTRemoveFromQueue(ptClient);
#line 865
				FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
				if (!ptClient->fClosing)
					QServerNTWrite(ptServer, ptClient);
#line 871
				FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
				QServerClientRelease(ptServer, ptClient);
			}
			else if (fRead)
			{
#line 884
				FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
				ptClient->readOverlappedTag &= ~4;
				ptClient->nMsgBuffSize += dwBytes;
				ptClient->dwReadTime = AsyncDataGetTime();
#line 891
				FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
				QServerParse(ptServer, ptClient);
				fResult = TRUE;
				if (!ptClient->fClosing)
					QServerNTRead(ptServer, ptClient, FALSE);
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
#line 934
			QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
			if (ptClient->lRefCount != 1)
				QServerTrace("REF", "GQCS4 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
			QServerClientRelease(ptServer, ptClient);
		}
		else
		{
			if (dwError == WAIT_TIMEOUT)
				break;
#line 945
			D2ASSERT(0);
		}
		dwMilliseconds = 0;
	}
	return fResult;
}

static BOOL __fastcall QServerNTRead(QSERVER *ptServer, QSCLIENT *ptClient, BOOL fLog)
{
	BYTE *pbBuffer;
	DWORD dwBuffLeft;
	DWORD dwError;
	int nClientId;
	BOOL fResult;

#line 966
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
	pbBuffer = ptClient->abMsgBuff + ptClient->nMsgBuffSize;
	dwBuffLeft = READ_BUFFER_SIZE - ptClient->nMsgBuffSize;
	if (dwBuffLeft <= 0)
	{
		if (fLog)
			ErrorManagerLogTo("READ", "[sQSNTRead] dwBuffLeft <= 0");
		if (ptClient->lRefCount != 1)
			QServerTrace("REF", "QR1 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 980
		QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
#line 982
		FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
		return FALSE;
	}
#line 988
	D2ASSERT((ptClient->readOverlappedTag & 4) == 0);
	ptClient->readOverlappedTag |= 4;
#line 991
	D2ASSERT(!ptClient->tReadOverlapped.hEvent);
	if (ptClient->hSocket == INVALID_SOCKET)
	{
		if (fLog)
			ErrorManagerLogTo("READ", "[sQSNTRead] client %d: ptClient->hSocket == INVALID_SOCKET", ptClient->clientID);
		nClientId = ptClient->clientID;
#line 1004
		FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
		QServerCloseClient(ptServer, nClientId, D2_THIS_FILE, __LINE__);
		QServerClientRelease(ptServer, ptClient);
		return FALSE;
	}
	QServerClientAddRef(ptServer, ptClient);
	fResult = ReadFile((HANDLE)ptClient->hSocket, pbBuffer, dwBuffLeft, &ptClient->dwBytesRead, &ptClient->tReadOverlapped);
	if (!fResult)
	{
		dwError = GetLastError();
		if (dwError == ERROR_IO_PENDING)
			fResult = TRUE;
	}
	if (fResult)
	{
#line 1047
		FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
		return fResult;
	}
	if (fLog)
		ErrorManagerLogTo("READ", "[sQSNTRead] client %d (%s): ReadFile() err = %d", ptClient->clientID, inet_ntoa(*(struct in_addr *)&ptClient->dwAddress), dwError);
	if (ptClient->lRefCount <= 1)
		QServerTrace("REF", "QR2 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
	QServerClientRelease(ptServer, ptClient);
	if (ptClient->lRefCount != 1)
		QServerTrace("REF", "QR3 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 1041
	QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
	return FALSE;
}

static __inline void QServerNTQueue(QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes)
{
	QSSENDBUF *ptBuffer;
	QSSENDBUF *ptTail;

#line 1057
	ptBuffer = (QSSENDBUF *)D2ALLOC2(dwBytes + sizeof(QSSENDBUF));
	memcpy(ptBuffer + 1, pbData, dwBytes);
	ptBuffer->dwDataSize = dwBytes;
	ptBuffer->ptNext = NULL;
	if (!ptClient->ptSendQueue)
		ptClient->ptSendQueue = ptBuffer;
	else
	{
		for (ptTail = ptClient->ptSendQueue; ptTail->ptNext; ptTail = ptTail->ptNext)
			;
		ptTail->ptNext = ptBuffer;
	}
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

	memset(ptServer->atStats[nConnection].adwStamps, 0, sizeof(ptServer->atStats[nConnection].adwStamps));
	QueryPerformanceCounter((LARGE_INTEGER *)ptServer->atStats[nConnection].adwStamps[0]);
	memset(&tAddress, 0, sizeof(tAddress));
	nLength = sizeof(tAddress);
#line 1115
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
	ptServer->atStats[nConnection].dwAccepts++;
	LeaveCriticalSection(&ptServer->tStatsLock);
	hNewSocket = accept(ptServer->ahListenSockets[nConnection], (SOCKADDR *)&tAddress, &nLength);
	QueryPerformanceCounter((LARGE_INTEGER *)ptServer->atStats[nConnection].adwStamps[1]);
	if (hNewSocket == INVALID_SOCKET)
	{
#line 1127
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
		ptServer->atStats[nConnection].dwAcceptErrors++;
		LeaveCriticalSection(&ptServer->tStatsLock);
		if (WSAGetLastError() == WSAEWOULDBLOCK)
			return INVALID_SOCKET;
		return INVALID_SOCKET;
	}
	nReason = 0;
	if (QServerIsBlocked(ptServer, tAddress.sin_addr))
		nReason = 1;
	QueryPerformanceCounter((LARGE_INTEGER *)ptServer->atStats[nConnection].adwStamps[2]);
	if (!nReason && QServerAddressFull(ptServer, &tAddress.sin_addr.s_addr))
	{
#line 1162
		QSBanByAddr(ptServer, &tAddress.sin_addr.s_addr, D2_THIS_FILE, __LINE__);
		nReason = 2;
	}
	QueryPerformanceCounter((LARGE_INTEGER *)ptServer->atStats[nConnection].adwStamps[3]);
	if (!nReason && !QServerAllowConnect(ptServer, &tAddress.sin_addr.s_addr) && !QServerIsFiltered(ptServer, tAddress.sin_addr))
	{
#line 1171
		QServerBlockAddress(ptServer, tAddress.sin_addr, D2_THIS_FILE, __LINE__);
		nReason = 3;
	}
	QueryPerformanceCounter((LARGE_INTEGER *)ptServer->atStats[nConnection].adwStamps[4]);
	if (nReason)
	{
#line 1178
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
		ptServer->atStats[nConnection].dwRejects++;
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
	QueryPerformanceCounter((LARGE_INTEGER *)ptServer->atStats[nConnection].adwStamps[5]);
	dwNonBlocking = 1;
	ioctlsocket(hNewSocket, FIONBIO, &dwNonBlocking);
#line 1209
	D2ASSERT(ptClient->hSocket == hNewSocket);
	CreateIoCompletionPort((HANDLE)hNewSocket, ptServer->ahPorts[nConnection], ptClient->clientID, 0);
	QueryPerformanceCounter((LARGE_INTEGER *)ptServer->atStats[nConnection].adwStamps[6]);
	if (!QServerNTRead(ptServer, ptClient, TRUE))
	{
#line 1218
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
		ptServer->atStats[nConnection].dwReadFails++;
		LeaveCriticalSection(&ptServer->tStatsLock);
		return INVALID_SOCKET;
	}
	QueryPerformanceCounter((LARGE_INTEGER *)ptServer->atStats[nConnection].adwStamps[7]);
	if (ptServer->pfnAccept)
	{
#line 1230
		ptServer->pfnAccept(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
	}
	QueryPerformanceCounter((LARGE_INTEGER *)ptServer->atStats[nConnection].adwStamps[8]);
#line 1233
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tStatsLock);
	ptServer->atStats[nConnection].dwAccepted++;
	LeaveCriticalSection(&ptServer->tStatsLock);
	return hNewSocket;
}

static BOOL __fastcall QServerNTWrite(QSERVER *ptServer, QSCLIENT *ptClient)
{
	DWORD dwWritten;
	DWORD dwError;
	BOOL fResult;
	QSSENDBUF *ptBuffer;

	if (!ptClient->ptSendQueue)
		return TRUE;
	QServerClientAddRef(ptServer, ptClient);
	ptBuffer = ptClient->ptSendQueue;
#line 1261
	D2ASSERT(ptClient->hSocket != INVALID_SOCKET);
	fResult = WriteFile((HANDLE)ptClient->hSocket, ptBuffer + 1, ptBuffer->dwDataSize, &dwWritten, &ptClient->tWriteOverlapped);
	dwError = GetLastError();
	if (!fResult && dwError != ERROR_IO_PENDING)
	{
		if (ptClient->lRefCount <= 1)
			QServerTrace("REF", "QW1 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
		QServerClientRelease(ptServer, ptClient);
		if (ptClient->lRefCount != 1)
			QServerTrace("REF", "QW2 client %d refcount=%d", ptClient->clientID, ptClient->lRefCount);
#line 1276
		QServerCloseClient(ptServer, ptClient->clientID, D2_THIS_FILE, __LINE__);
		return FALSE;
	}
	if (dwError == ERROR_IO_PENDING)
	{
		if (ptClient->writeOverlappedTag & 4)
			ErrorManagerLogTo("", "[sQSNTWriteFromQueue] Two writes in progress at the same time");
		ptClient->writeOverlappedTag |= 4;
	}
	return TRUE;
}

void QServerNTRemoveFromQueue(QSCLIENT *ptClient)
{
	QSSENDBUF *ptBuffer;

#line 1305
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
	ptBuffer = ptClient->ptSendQueue;
	if (!ptBuffer)
		ErrorManagerLogTo("", "[sQSNTRemoveFromQueue] ptClient->ptWriteHead is NULL!");
	else
		ptClient->ptSendQueue = ptBuffer->ptNext;
	ptClient->writeOverlappedTag &= ~4;
#line 1322
	FOG_LEAVE_CRITICAL_SECTION(&ptClient->tLock);
	if (ptBuffer)
#line 1353
		D2FREE2(ptBuffer);
}
