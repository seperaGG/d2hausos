#define D2_THIS_FILE "C:\\D2\\Source\\Fog\\Src\\QServer\\QServer.cpp"
#include "FogLocal.h"
#include <winsock.h>
#include <stdlib.h>
#include <string.h>
#include "StormImports.h"
#include "QServer.h"
#include "D2Macros.h"

void __cdecl ErrorManagerLog(const char *pszFormat, ...);
static __inline void QServerFreeBlocks(QSERVER *ptServer);
static __inline void QServerAddAddress(QSERVER *ptServer, DWORD dwAddress);
static __inline BOOL __fastcall QServerReleaseAddress(QSERVER *ptServer, DWORD *pdwAddress);
static __inline void QServerExpireRates(QSERVER *ptServer, DWORD dwNow);
static __inline void QServerFreeRates(QSERVER *ptServer);
BOOL __stdcall QServerFlushMessages(QSERVER *ptServer);
BOOL __stdcall QServerBroadcast(QSERVER *ptServer, const BYTE *pbData, int nBytes);
DWORD __stdcall QServerGetAddress(QSERVER *ptServer, SOCKET hSocket);

int __stdcall QServerGetNumClients(QSERVER *ptServer)
{
	int nNumClients;

	if (!ptServer)
		return 0;
#line 86
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	nNumClients = ptServer->nNumClients;
	LeaveCriticalSection(&ptServer->tLock);
	return nNumClients;
}

BOOL __stdcall QServerIsLocal(QSERVER *ptServer)
{
	if (!ptServer)
		return FALSE;
	return ptServer->nMode == 1 || ptServer->nMode == 2;
}

QSERVER *__stdcall QServerCreate(int nMode, int nNumMsgLists, u_short nPort, BOOL fForce98, QSPARSE pfnParse, QSSOCKETHOOK pfnAccept, QSCLOSEHOOK pfnClose, QSLOCALSEND pfnLocalSend)
{
	QSERVER *ptServer;
	WSADATA tWsaData;
	OSVERSIONINFOA tVersion;
	int i;

#line 124
	ptServer = (QSERVER *)D2ALLOC2(sizeof(QSERVER));
	for (i = 0; i < (int)(sizeof(QSERVER) / sizeof(DWORD)); i++)
		((DWORD *)ptServer)[i] = 0;
	ptServer->pfnParse = pfnParse;
	ptServer->pfnAccept = pfnAccept;
	ptServer->pfnClose = pfnClose;
	ptServer->nNumClients = 0;
	ptServer->ptRateHead = NULL;
	ptServer->ptRateTail = NULL;
	ptServer->pfnLocalSend = pfnLocalSend;
	ptServer->dwLastAgeTick = (DWORD)-1;
	ptServer->ptBlocks = NULL;
	ptServer->dwLastAcceptTick = 0;
	ptServer->fBlockAddresses = TRUE;
#line 148
	ptServer->pptMsgHeads = (QSMSG **)D2ALLOC2(nNumMsgLists * sizeof(QSMSG *));
	for (i = 0; i < nNumMsgLists; i++)
		ptServer->pptMsgHeads[i] = NULL;
#line 152
	ptServer->pptMsgTails = (QSMSG **)D2ALLOC2(nNumMsgLists * sizeof(QSMSG *));
	for (i = 0; i < nNumMsgLists; i++)
		ptServer->pptMsgTails[i] = NULL;
	ptServer->nNumMsgLists = nNumMsgLists;
	ptServer->ptFreeMsgs = NULL;
	InitializeCriticalSection(&ptServer->tLock);
	ptServer->nMode = nMode;
	if (QServerIsLocal(ptServer))
		return ptServer;
	if (WSAStartup(257, &tWsaData))
		return ptServer;
	for (i = 0; i < (int)(sizeof(tVersion) / sizeof(DWORD)); i++)
		((DWORD *)&tVersion)[i] = 0;
	tVersion.dwOSVersionInfoSize = sizeof(tVersion);
	if (GetVersionExA(&tVersion) && tVersion.dwPlatformId == VER_PLATFORM_WIN32_NT && !fForce98)
		ptServer->fCompletionPort = TRUE;
	else
		ptServer->fCompletionPort = FALSE;
	if (ptServer->fCompletionPort)
		QServerNTStart(ptServer, nPort);
	else
		QServer98Start(ptServer, nPort);
	return ptServer;
}

void __stdcall QServerSetAddressLimit(QSERVER *ptServer, DWORD dwLimit)
{
	if (!ptServer)
		return;
	if (dwLimit <= 0)
		dwLimit = 1;
#line 188
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	ptServer->nAddressLimit = dwLimit;
	LeaveCriticalSection(&ptServer->tLock);
}

static BOOL __fastcall QServerSendToClient(QSERVER *ptServer, SOCKET hSocket, const BYTE *pbData, int nBytes);

BOOL __stdcall QServerBroadcast(QSERVER *ptServer, const BYTE *pbData, int nBytes)
{
	QSCLIENT *ptEntry;
	int i;

#line 205
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (i = 0; i < QSERVER_CLIENT_HASH; i++)
	{
		for (ptEntry = ptServer->aptClients[i]; ptEntry; ptEntry = ptEntry->ptNext)
		{
			QServerSendToClient(ptServer, ptEntry->hSocket, pbData, nBytes);
		}
	}
	LeaveCriticalSection(&ptServer->tLock);
	return TRUE;
}

BOOL __stdcall QServerDestroy(QSERVER *ptServer, const BYTE *pbData, int nBytes)
{
	QSMSG *ptNext;

	if (!ptServer)
		return TRUE;
	if (pbData)
		QServerBroadcast(ptServer, pbData, nBytes);
	if (!QServerIsLocal(ptServer))
	{
		if (ptServer->fCompletionPort)
			QServerNTStop(ptServer);
		else
			QServer98Stop(ptServer);
	}
	QServerFreeRates(ptServer);
	QServerFreeBlocks(ptServer);
	QServerFlushMessages(ptServer);
	closesocket(ptServer->hListenSocket);
	WSACleanup();
#line 252
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	DeleteCriticalSection(&ptServer->tLock);
	while (ptServer->ptFreeMsgs)
	{
		ptNext = ptServer->ptFreeMsgs->ptNext;
#line 257
		D2FREE2(ptServer->ptFreeMsgs);
		ptServer->ptFreeMsgs = ptNext;
	}
#line 260
	D2FREE2(ptServer->pptMsgHeads);
#line 261
	D2FREE2(ptServer->pptMsgTails);
#line 265
	D2FREE2(ptServer);
	return TRUE;
}

DWORD __stdcall QServerWait(QSERVER *ptServer, DWORD dwMilliseconds)
{
	if (ptServer->fCompletionPort)
		return 0;
	return WaitForSingleObject(ptServer->hMsgEvent, dwMilliseconds);
}

BOOL __stdcall QServerFlushMessages(QSERVER *ptServer)
{
	QSMSG *ptMsg;
	QSMSG *ptNext;
	int i;

	for (i = 0; i < ptServer->nNumMsgLists; i++)
	{
#line 293
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
		ptMsg = ptServer->pptMsgHeads[i];
		ptServer->pptMsgHeads[i] = NULL;
		ptServer->pptMsgTails[i] = NULL;
		LeaveCriticalSection(&ptServer->tLock);
		while (ptMsg)
		{
			ptNext = ptMsg;
			ptMsg = ptMsg->ptNext;
#line 306
			D2FREE2(ptNext);
		}
	}
	return TRUE;
}

void __fastcall QServerAgeBlocks(QSERVER *ptServer)
{
	QSBLOCK *ptBlock;
	QSBLOCK *ptPrev;
	QSBLOCK *ptNext;
	DWORD dwNow;
	DWORD dwElapsed;
	DWORD dwSeconds;

	if (ptServer->dwLastAgeTick == (DWORD)-1)
		ptServer->dwLastAgeTick = GetTickCount();
	dwNow = GetTickCount();
	dwElapsed = dwNow - ptServer->dwLastAgeTick;
	if (dwElapsed < 1000)
		return;
	dwSeconds = dwElapsed / 1000;
#line 328
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	ptServer->dwLastAgeTick = dwNow;
	ptPrev = NULL;
	for (ptBlock = ptServer->ptBlocks; ptBlock; ptBlock = ptNext)
	{
		ptNext = ptBlock->ptNext;
		if (ptBlock->dwBlockSeconds)
		{
			if (ptBlock->dwBlockSeconds > dwSeconds)
				ptBlock->dwBlockSeconds -= dwSeconds;
			else
			{
				ptBlock->dwBlockSeconds = 0;
				if (dwSeconds < QSERVER_BLOCK_TICKS)
					ptBlock->dwLifeSeconds = QSERVER_BLOCK_TICKS - dwSeconds;
				else
					ptBlock->dwLifeSeconds = 0;
				ptBlock->dwLifeSeconds += dwSeconds;
			}
		}
		if (ptBlock->dwLifeSeconds)
		{
			if (ptBlock->dwLifeSeconds > dwSeconds)
				ptBlock->dwLifeSeconds -= dwSeconds;
			else if (ptPrev)
			{
				ptPrev->ptNext = ptBlock->ptNext;
#line 366
				D2FREE2(ptBlock);
				ptBlock = ptPrev;
			}
			else
			{
				ptServer->ptBlocks = ptServer->ptBlocks->ptNext;
#line 372
				D2FREE2(ptBlock);
				ptBlock = NULL;
			}
		}
		ptPrev = ptBlock;
	}
	LeaveCriticalSection(&ptServer->tLock);
}

QSCLIENT *__fastcall QServerFindClient(QSERVER *ptServer, SOCKET hSocket)
{
	QSCLIENT *ptClient;
	DWORD dwBucket;

	dwBucket = hSocket & (QSERVER_CLIENT_HASH - 1);
#line 393
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (ptClient = ptServer->aptClients[dwBucket]; ptClient; ptClient = ptClient->ptNext)
	{
		if (ptClient->hSocket == hSocket)
		{
			LeaveCriticalSection(&ptServer->tLock);
			return ptClient;
		}
	}
	LeaveCriticalSection(&ptServer->tLock);
	return NULL;
}

QSCLIENT *__fastcall QServerAddClient(QSERVER *ptServer, SOCKET hSocket, DWORD dwAddress)
{
	QSCLIENT *ptClient;
	struct linger tLinger;
	int nBucket;
	int i;

#line 416
	ptClient = (QSCLIENT *)D2ALLOC2(sizeof(QSCLIENT));
	for (i = 0; i < (int)(sizeof(QSCLIENT) / sizeof(DWORD)); i++)
		((DWORD *)ptClient)[i] = 0;
	nBucket = hSocket & (QSERVER_CLIENT_HASH - 1);
	ptClient->hSocket = hSocket;
	ptClient->dwAddress = dwAddress;
	ptClient->dwFloodTick = 0;
	ptClient->dwFloodCount = 0;
	ptClient->ptSendQueue = NULL;
	InitializeCriticalSection(&ptClient->tLock);
	tLinger.l_onoff = 0;
	tLinger.l_linger = 0;
	setsockopt(hSocket, SOL_SOCKET, SO_LINGER, (const char *)&tLinger, sizeof(tLinger));
#line 431
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	ptClient->ptNext = ptServer->aptClients[nBucket];
	ptServer->aptClients[nBucket] = ptClient;
	LeaveCriticalSection(&ptServer->tLock);
	QServerAddAddress(ptServer, dwAddress);
	InterlockedIncrement(&ptClient->lRefCount);
	ptServer->nNumClients++;
	return ptClient;
}

static __inline void __fastcall QServerUnlinkClient(QSERVER *ptServer, SOCKET hSocket);

void __fastcall QServerRemoveClient(QSERVER *ptServer, SOCKET hSocket, const char *pszFile, int nLine)
{
	int nResult;

	if (ptServer->pfnClose)
		ptServer->pfnClose(ptServer, hSocket, pszFile, nLine);
	nResult = closesocket(hSocket);
	if (nResult)
		WSAGetLastError();
	QServerUnlinkClient(ptServer, hSocket);
	if (nResult == SOCKET_ERROR)
		WSAGetLastError();
}

void __fastcall QServerBlockAddress(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSBLOCK *ptBlock;

	ptBlock = ptServer->ptBlocks;
	if (!ptServer->fBlockAddresses)
		return;
	if (ptServer->pfnBlockHook)
		ptServer->pfnBlockHook(tAddress.s_addr, pszFile, nLine);
#line 514
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (; ptBlock; ptBlock = ptBlock->ptNext)
	{
		if (ptBlock->dwAddress == tAddress.s_addr)
		{
			ptBlock->dwBlockSeconds = QSERVER_BLOCK_TICKS;
			LeaveCriticalSection(&ptServer->tLock);
			return;
		}
	}
#line 523
	ptBlock = (QSBLOCK *)D2ALLOC2(sizeof(QSBLOCK));
	ptBlock->dwAddress = tAddress.s_addr;
	ptBlock->dwLifeSeconds = QSERVER_BLOCK_TICKS;
	ptBlock->dwBlockSeconds = 0;
	ptBlock->ptNext = ptServer->ptBlocks;
	ptServer->ptBlocks = ptBlock;
	LeaveCriticalSection(&ptServer->tLock);
}

BOOL __fastcall QServerIsBlocked(QSERVER *ptServer, struct in_addr tAddress)
{
	QSBLOCK *ptBlock;

#line 538
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (ptBlock = ptServer->ptBlocks; ptBlock; ptBlock = ptBlock->ptNext)
	{
		if (ptBlock->dwAddress == tAddress.s_addr)
		{
			if (!ptBlock->dwBlockSeconds)
			{
				LeaveCriticalSection(&ptServer->tLock);
				return FALSE;
			}
			ptBlock->dwBlockSeconds = QSERVER_BLOCK_TICKS;
			LeaveCriticalSection(&ptServer->tLock);
			return TRUE;
		}
	}
	LeaveCriticalSection(&ptServer->tLock);
	return FALSE;
}

BOOL __fastcall QServerAddressFull(QSERVER *ptServer, DWORD *pdwAddress)
{
	QSADDRESS *ptEntry;
	DWORD dwAddress;
	DWORD dwBucket;
	int nNumConnections;

	if (ptServer->nAddressLimit < 0)
		return FALSE;
	dwAddress = *pdwAddress;
	dwBucket = dwAddress % QSERVER_IP_HASH;
#line 567
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (ptEntry = ptServer->aptAddresses[dwBucket]; ptEntry; ptEntry = ptEntry->ptNext)
	{
		if (ptEntry->dwAddress == dwAddress)
		{
			nNumConnections = ptEntry->nNumConnections;
			LeaveCriticalSection(&ptServer->tLock);
			return nNumConnections >= ptServer->nAddressLimit;
		}
	}
	LeaveCriticalSection(&ptServer->tLock);
	return FALSE;
}

BOOL __fastcall QServerAllowConnect(QSERVER *ptServer, DWORD *pdwAddress)
{
	QSRATE *ptRate;
	DWORD dwAddress;
	DWORD dwTick;
	DWORD dwLimit;

	if (ptServer->nAddressLimit < 1)
		return TRUE;
	dwAddress = *pdwAddress;
	dwTick = GetTickCount();
	dwLimit = ptServer->nAddressLimit * 2 + 3;
	QServerExpireRates(ptServer, GetTickCount());
#line 603
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (ptRate = ptServer->ptRateHead; ptRate; ptRate = ptRate->ptNext)
	{
		if (ptRate->dwAddress != dwAddress)
			continue;
		if (dwTick - ptRate->dwWindowTick < 15000)
		{
			if (++ptRate->dwNumConnects > dwLimit)
			{
				LeaveCriticalSection(&ptServer->tLock);
				return FALSE;
			}
		}
		else
		{
			ptRate->dwWindowTick = dwTick;
			ptRate->dwNumConnects = 1;
		}
	}
#line 630
	ptRate = (QSRATE *)D2ALLOC2(sizeof(QSRATE));
	ptRate->dwNumConnects = 1;
	ptRate->ptNext = NULL;
	ptRate->dwAddress = dwAddress;
	ptRate->dwWindowTick = dwTick;
	if (!ptServer->ptRateHead)
	{
		ptServer->ptRateHead = ptRate;
		ptServer->ptRateTail = ptRate;
	}
	else
	{
		ptServer->ptRateTail->ptNext = ptRate;
		ptServer->ptRateTail = ptRate;
	}
	LeaveCriticalSection(&ptServer->tLock);
	return TRUE;
}

static __inline void QServerKickClient(QSERVER *ptServer, SOCKET hSocket, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	struct in_addr tAddress;
	DWORD dwAddress;
	DWORD dwBucket;

	if (!ptServer->fBlockAddresses)
		return;
	dwBucket = hSocket & (QSERVER_CLIENT_HASH - 1);
#line 1289
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	ptClient = ptServer->aptClients[dwBucket];
	tAddress.s_addr = 0;
	if (ptClient)
		while (1)
		{
			if (ptClient->hSocket == hSocket)
			{
				dwAddress = ptClient->dwAddress;
				tAddress.s_addr = dwAddress;
				break;
			}
			if (!(ptClient = ptClient->ptNext))
				break;
		}
	LeaveCriticalSection(&ptServer->tLock);
	QServerRemoveClient(ptServer, hSocket, pszFile, nLine);
	if (tAddress.s_addr)
		QServerBlockAddress(ptServer, tAddress, pszFile, nLine);
}

#define QSKickClient(ptServer, hSocket) QServerKickClient((ptServer), (hSocket), D2_THIS_FILE, __LINE__)

BOOL __fastcall QServerDropAddress(QSERVER *ptServer, DWORD *pdwAddress, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	SOCKET hSocket;
	DWORD dwAddress;
	int i;

	hSocket = 0;
	dwAddress = *pdwAddress;
#line 660
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (i = 0; i < QSERVER_CLIENT_HASH; i++)
	{
		for (ptClient = ptServer->aptClients[i]; ptClient; ptClient = ptClient->ptNext)
		{
			if (ptClient->dwAddress == dwAddress)
			{
				hSocket = ptClient->hSocket;
				break;
			}
		}
		if (hSocket)
			break;
	}
	LeaveCriticalSection(&ptServer->tLock);
	if (hSocket)
	{
		ErrorManagerLog("[HACKLIST]  User at %s banned via QSBanByAddr()", inet_ntoa(*(struct in_addr *)pdwAddress));
#line 685
		QSKickClient(ptServer, hSocket);
	}
	return TRUE;
}

int __stdcall QServerGetMessage(QSERVER *ptServer, int nMsgType, BYTE *pbBuffer, DWORD dwBuffSize)
{
	QSMSG *ptMsg;
	QSMSG *ptFree;
	int nCopy;
	int nBytes;
	int i;

	if (nMsgType >= ptServer->nNumMsgLists)
		return -1;
#line 701
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	ptMsg = ptServer->pptMsgHeads[nMsgType];
	if (ptMsg)
	{
#line 705
		D2ASSERT(dwBuffSize <= MAX_MSG_SIZE);
		nCopy = ptMsg->nDataSize + sizeof(ptMsg->hSocket);
		if (nCopy > (int)dwBuffSize)
			nCopy = dwBuffSize;
		memcpy(pbBuffer, ptMsg, nCopy);
		nBytes = ptMsg->nDataSize;
		ptServer->pptMsgHeads[nMsgType] = ptMsg->ptNext;
		if (ptServer->pptMsgTails[nMsgType] == ptMsg)
			ptServer->pptMsgTails[nMsgType] = NULL;
		ptFree = ptServer->ptFreeMsgs;
		for (i = 0; i < (int)(sizeof(QSMSG) / sizeof(DWORD)); i++)
			((DWORD *)ptMsg)[i] = 0;
		ptMsg->ptNext = ptFree;
		ptServer->ptFreeMsgs = ptMsg;
	}
	else
		nBytes = -1;
	LeaveCriticalSection(&ptServer->tLock);
	return nBytes;
}

static BOOL QServerChargeFlood(QSCLIENT *ptClient, int nFlood)
{
	DWORD dwTick;

	dwTick = GetTickCount();
#line 1504
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
	ptClient->dwFloodCount += nFlood;
	LeaveCriticalSection(&ptClient->tLock);
	if (ptClient->dwFloodCount > 1000)
		return FALSE;
	if (dwTick - ptClient->dwFloodTick > 1000)
	{
#line 1518
		FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
		ptClient->dwFloodTick = dwTick;
		if (ptClient->dwFloodCount >= 200)
			ptClient->dwFloodCount -= 200;
		LeaveCriticalSection(&ptClient->tLock);
	}
	return TRUE;
}

static SOCKET QServerGetClientSocket(QSERVER *ptServer, SOCKET hSocket)
{
	QSCLIENT *ptClient;

	ptClient = QServerFindClient(ptServer, hSocket);
	return ptClient ? ptClient->hSocket : 65535;
}

void __fastcall QServerParse(QSERVER *ptServer, QSCLIENT *ptClient)
{
	QSMSG *ptMsg;
	SOCKET hSocket;
	int nPacketSize;
	int nHeaderSize;
	int nMsgType;
	int nFlood;
	int nBytes;
	int nResult;

	while (1)
	{
		nHeaderSize = 0;
		nPacketSize = 0;
		nMsgType = 0;
		nFlood = 0;
		if (!ptServer->pfnParse)
			return;
		nBytes = ptClient->nMsgBuffSize;
		nResult = ptServer->pfnParse(ptClient->abMsgBuff, nBytes, &nPacketSize, &nHeaderSize, &nMsgType, &nFlood, ptClient->hSocket, ptClient->dwOwner);
		switch (nResult)
		{
		case 3:
			return;
		case 4:
			ErrorManagerLog("[HACKLIST]  User at %s banned due to PACKET_INVALID in QSProcessMsg", inet_ntoa(*(struct in_addr *)&ptClient->dwAddress));
#line 813
			QSKickClient(ptServer, ptClient->hSocket);
			return;
		case 2:
			if (!QServerChargeFlood(ptClient, nFlood))
			{
				ErrorManagerLog("[HACKLIST]  User at %s banned due to sQSSpamCheck in QSProcessMsg", inet_ntoa(*(struct in_addr *)&ptClient->dwAddress));
#line 820
				QSKickClient(ptServer, ptClient->hSocket);
				return;
			}
			break;
		}
		if (nResult != 5)
		{
			memcpy(ptClient->abLastPacket, ptClient->abMsgBuff, nPacketSize);
			if (ptServer->ptFreeMsgs)
			{
#line 838
				FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
				ptMsg = ptServer->ptFreeMsgs;
				if (ptMsg)
					ptServer->ptFreeMsgs = ptMsg->ptNext;
				else
				{
#line 844
					ptMsg = (QSMSG *)D2ALLOC2(sizeof(QSMSG));
				}
				LeaveCriticalSection(&ptServer->tLock);
			}
			else
			{
#line 853
				ptMsg = (QSMSG *)D2ALLOC2(sizeof(QSMSG));
			}
			nBytes = nPacketSize - nHeaderSize;
			if (nBytes > 0)
			{
#line 865
				FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
				memcpy(ptMsg->abData, ptClient->abMsgBuff + nHeaderSize, nBytes);
				LeaveCriticalSection(&ptClient->tLock);
			}
			else
				*(BYTE *)&ptMsg->hSocket = 0;
			ptMsg->nDataSize = nBytes;
			ptMsg->dwArrivalTick = GetTickCount();
			ptMsg->ptNext = NULL;
			hSocket = QServerGetClientSocket(ptServer, ptClient->hSocket);
			ptMsg->hSocket = hSocket;
			if (hSocket == 65535)
			{
#line 881
				D2FREE2(ptMsg);
				ErrorManagerLog("[HACKLIST]  User at %s banned due to INVALID_CLIENT in QSProcessMsg", inet_ntoa(*(struct in_addr *)&ptClient->dwAddress));
#line 883
				QSKickClient(ptServer, ptClient->hSocket);
				return;
			}
			else
			{
#line 908
				D2ASSERT(nMsgType < ptServer->nNumMsgLists);
#line 891
				FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
				if (!ptServer->pptMsgTails[nMsgType])
					ptServer->pptMsgHeads[nMsgType] = ptMsg;
				else
					ptServer->pptMsgTails[nMsgType]->ptNext = ptMsg;
				ptServer->pptMsgTails[nMsgType] = ptMsg;
				LeaveCriticalSection(&ptServer->tLock);
			}
		}
#line 917
		FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
		ptClient->nMsgBuffSize -= nPacketSize;
#line 919
		D2ASSERT(nPacketSize + ptClient->nMsgBuffSize <= READ_BUFFER_SIZE);
		memmove(ptClient->abMsgBuff, ptClient->abMsgBuff + nPacketSize, ptClient->nMsgBuffSize);
		LeaveCriticalSection(&ptClient->tLock);
	}
}

BOOL __stdcall QServerPump(QSERVER *ptServer, DWORD dwMilliseconds)
{
	if (ptServer->fCompletionPort)
		return QServerNTPump(ptServer, dwMilliseconds);
	return QServerWait(ptServer, dwMilliseconds) == WAIT_OBJECT_0;
}

int __stdcall QServerSend(QSERVER *ptServer, SOCKET hSocket, const BYTE *pbData, int nBytes)
{
	QSCLIENT *ptClient;

	if (QServerIsLocal(ptServer) && ptServer->pfnLocalSend)
		return ptServer->pfnLocalSend(ptServer, pbData, nBytes);
	ptClient = QServerFindClient(ptServer, hSocket);
	if (!ptClient)
		return FALSE;
	if (ptServer->fCompletionPort)
		return QServerNTSend(ptServer, ptClient, pbData, nBytes);
	return QServer98Send(ptServer, hSocket, pbData, nBytes);
}

void __stdcall QServerGetAddressString(QSERVER *ptServer, SOCKET hSocket, char *pszAddress)
{
	QSCLIENT *ptClient;
	char *pszText;
	DWORD dwBucket;

	dwBucket = hSocket & (QSERVER_CLIENT_HASH - 1);
#line 972
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	ptClient = ptServer->aptClients[dwBucket];
	*pszAddress = 0;
	for (; ptClient; ptClient = ptClient->ptNext)
	{
		if (ptClient->hSocket == hSocket)
		{
			pszText = inet_ntoa(*(struct in_addr *)&ptClient->dwAddress);
			SStrCopy(pszAddress, pszText, 2147483647);
			LeaveCriticalSection(&ptServer->tLock);
			return;
		}
	}
	LeaveCriticalSection(&ptServer->tLock);
}

DWORD __stdcall QServerGetAddress(QSERVER *ptServer, SOCKET hSocket)
{
	QSCLIENT *ptClient;
	DWORD dwAddress;
	DWORD dwBucket;

	dwBucket = hSocket & (QSERVER_CLIENT_HASH - 1);
#line 996
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (ptClient = ptServer->aptClients[dwBucket]; ptClient; ptClient = ptClient->ptNext)
	{
		if (ptClient->hSocket == hSocket)
		{
			dwAddress = ptClient->dwAddress;
			LeaveCriticalSection(&ptServer->tLock);
			return dwAddress;
		}
	}
	LeaveCriticalSection(&ptServer->tLock);
	return 0;
}

void __stdcall QServerDisconnect(QSERVER *ptServer, SOCKET hSocket, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	struct in_addr tAddress;
	DWORD dwBucket;

	if (!ptServer->fBlockAddresses)
		return;
	dwBucket = hSocket & (QSERVER_CLIENT_HASH - 1);
#line 1024
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
#line 984
	tAddress.s_addr = 0;
	ptClient = ptServer->aptClients[dwBucket];
	if (ptClient)
		while (1)
		{
			if (ptClient->hSocket == hSocket)
			{
				tAddress.s_addr = ptClient->dwAddress;
				break;
			}
			if (!(ptClient = ptClient->ptNext))
				break;
		}
	LeaveCriticalSection(&ptServer->tLock);
	ErrorManagerLog("[HACKLIST]  IP:%s  QSHackList() from FILE:%s  LINE:%d", inet_ntoa(tAddress), pszFile, nLine);
	QServerRemoveClient(ptServer, hSocket, pszFile, nLine);
	QServerBlockAddress(ptServer, tAddress, pszFile, nLine);
}

void __stdcall QServerDisconnectAddress(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSCLIENT *ptClient;
	SOCKET hSocket;
	int i;

	hSocket = 0;
	if (!ptServer->fBlockAddresses)
		return;
#line 1062
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (i = 0; i < QSERVER_CLIENT_HASH; i++)
	{
		for (ptClient = ptServer->aptClients[i]; ptClient; ptClient = ptClient->ptNext)
		{
			if (ptClient->dwAddress == tAddress.s_addr)
			{
				hSocket = ptClient->hSocket;
				goto Found;
			}
		}
	}
Found:
	LeaveCriticalSection(&ptServer->tLock);
	if (hSocket)
		QServerRemoveClient(ptServer, hSocket, pszFile, nLine);
	ErrorManagerLog("[HACKLIST]  IP:%s  QSHackListIP() from FILE:%s  LINE:%d", inet_ntoa(tAddress), pszFile, nLine);
	QServerBlockAddress(ptServer, tAddress, pszFile, nLine);
}

void __stdcall QServerClose(QSERVER *ptServer, SOCKET hSocket, const char *pszFile, int nLine)
{
	QServerRemoveClient(ptServer, hSocket, pszFile, nLine);
}

QSADDRESSHOOK __stdcall QServerSetBlockHook(QSERVER *ptServer, QSADDRESSHOOK pfnHook)
{
	ptServer->pfnBlockHook = pfnHook;
	return pfnHook;
}

QSADDRESSHOOK __stdcall QServerSetUnusedHook(QSERVER *ptServer, QSADDRESSHOOK pfnHook)
{
	ptServer->field_302c = pfnHook;
	return pfnHook;
}

void __stdcall QServerSetClientValue(QSERVER *ptServer, SOCKET hSocket, DWORD dwValue)
{
	QSCLIENT *ptClient;

	if (!hSocket)
		return;
	ptClient = QServerFindClient(ptServer, hSocket);
	if (ptClient)
		ptClient->dwOwner = dwValue;
}

DWORD __stdcall QServerGetClientValue(QSERVER *ptServer, SOCKET hSocket)
{
	QSCLIENT *ptClient;

	if (!hSocket)
		return 0;
	ptClient = QServerFindClient(ptServer, hSocket);
	if (!ptClient)
		return 0;
	return ptClient->dwOwner;
}

static __inline void QServerFreeBlocks(QSERVER *ptServer)
{
	QSBLOCK *ptBlock;
	QSBLOCK *ptFree;

#line 1170
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	ptBlock = ptServer->ptBlocks;
	while (ptBlock)
	{
		ptFree = ptBlock;
		ptBlock = ptBlock->ptNext;
#line 1177
		D2FREE2(ptFree);
	}
	LeaveCriticalSection(&ptServer->tLock);
}

void __fastcall QServerClientAddRef(QSCLIENT *ptClient)
{
	InterlockedIncrement(&ptClient->lRefCount);
}

static void __fastcall QServerClientFree(QSCLIENT *ptClient);

void __fastcall QServerClientRelease(QSCLIENT *ptClient)
{
#line 1195
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
	if (InterlockedDecrement(&ptClient->lRefCount) <= 0)
	{
		QServerClientFree(ptClient);
		return;
	}
	LeaveCriticalSection(&ptClient->tLock);
}

static void __fastcall QServerClientFree(QSCLIENT *ptClient)
{
	QSSENDBUF *ptBuffer;
	QSSENDBUF *ptFree;

#line 1208
	FOG_ENTER_CRITICAL_SECTION(&ptClient->tLock);
	ptBuffer = ptClient->ptSendQueue;
	while (ptBuffer)
	{
		ptFree = ptBuffer;
		ptBuffer = ptBuffer->ptNext;
#line 1219
		D2FREE2(ptFree);
	}
	DeleteCriticalSection(&ptClient->tLock);
#line 1223
	D2FREE2(ptClient);
}

static __inline void QServerAddAddress(QSERVER *ptServer, DWORD dwAddress)
{
	QSADDRESS *ptEntry;
	DWORD dwBucket;

	dwBucket = dwAddress % QSERVER_IP_HASH;
#line 1327
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (ptEntry = ptServer->aptAddresses[dwBucket]; ptEntry; ptEntry = ptEntry->ptNext)
	{
		if (ptEntry->dwAddress == dwAddress)
		{
			ptEntry->nNumConnections++;
			LeaveCriticalSection(&ptServer->tLock);
			return;
		}
	}
#line 1340
	ptEntry = (QSADDRESS *)D2ALLOC2(sizeof(QSADDRESS));
	ptEntry->dwAddress = dwAddress;
	ptEntry->nNumConnections = 1;
	ptEntry->ptNext = ptServer->aptAddresses[dwBucket];
	ptServer->aptAddresses[dwBucket] = ptEntry;
	LeaveCriticalSection(&ptServer->tLock);
}

static __inline void __fastcall QServerUnlinkClient(QSERVER *ptServer, SOCKET hSocket)
{
	QSCLIENT *ptClient;
	QSCLIENT *ptPrev;
	DWORD dwBucket;

	dwBucket = hSocket & (QSERVER_CLIENT_HASH - 1);
#line 1232
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	ptClient = ptServer->aptClients[dwBucket];
	ptPrev = NULL;
	for (; ptClient; ptClient = ptClient->ptNext)
	{
		if (ptClient->hSocket == hSocket)
		{
			if (ptClient != ptServer->aptClients[dwBucket])
				ptPrev->ptNext = ptClient->ptNext;
			else
				ptServer->aptClients[dwBucket] = ptClient->ptNext;
			QServerReleaseAddress(ptServer, &ptClient->dwAddress);
			QServerClientRelease(ptClient);
			ptServer->nNumClients--;
			LeaveCriticalSection(&ptServer->tLock);
			return;
		}
		ptPrev = ptClient;
	}
	LeaveCriticalSection(&ptServer->tLock);
}

static __inline BOOL __fastcall QServerReleaseAddress(QSERVER *ptServer, DWORD *pdwAddress)
{
	QSADDRESS *ptEntry;
	QSADDRESS *ptPrev;
	DWORD dwAddress;
	DWORD dwBucket;

	dwAddress = *pdwAddress;
	ptPrev = NULL;
	dwBucket = dwAddress % QSERVER_IP_HASH;
#line 1362
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (ptEntry = ptServer->aptAddresses[dwBucket]; ptEntry; ptEntry = ptEntry->ptNext)
	{
		if (ptEntry->dwAddress == dwAddress)
		{
			if (--ptEntry->nNumConnections <= 0)
			{
				if (ptPrev)
					ptPrev->ptNext = ptEntry->ptNext;
				else
					ptServer->aptAddresses[dwBucket] = ptEntry->ptNext;
#line 1376
				D2FREE2(ptEntry);
			}
			LeaveCriticalSection(&ptServer->tLock);
			return TRUE;
		}
		ptPrev = ptEntry;
	}
	LeaveCriticalSection(&ptServer->tLock);
	return FALSE;
}

static __inline void QServerExpireRates(QSERVER *ptServer, DWORD dwNow)
{
	QSRATE *ptRate;
	QSRATE *ptPrev;

#line 1433
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	while (ptServer->ptRateHead && dwNow - ptServer->ptRateHead->dwWindowTick > 15000)
	{
		ptRate = ptServer->ptRateHead;
		ptServer->ptRateHead = ptRate->ptNext;
#line 1439
		D2FREE2(ptRate);
	}
	ptPrev = ptServer->ptRateHead;
	if (!ptPrev)
	{
		LeaveCriticalSection(&ptServer->tLock);
		return;
	}
	ptRate = ptPrev->ptNext;
	while (ptRate)
	{
		if (dwNow - ptRate->dwWindowTick > 15000)
		{
			ptPrev->ptNext = ptRate->ptNext;
#line 1458
			D2FREE2(ptRate);
			ptRate = ptPrev->ptNext;
		}
		else
		{
			ptPrev = ptRate;
			ptRate = ptRate->ptNext;
		}
	}
	LeaveCriticalSection(&ptServer->tLock);
}

static __inline void QServerFreeRates(QSERVER *ptServer)
{
	QSRATE *ptRate;
	QSRATE *ptFree;

#line 1480
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	ptRate = ptServer->ptRateHead;
	while (ptRate)
	{
		ptFree = ptRate;
		ptRate = ptRate->ptNext;
#line 1486
		D2FREE2(ptFree);
	}
	ptServer->ptRateHead = NULL;
	LeaveCriticalSection(&ptServer->tLock);
}

void __stdcall QServerValidate(QSERVER *ptServer, const char *pszFile, int nLine)
{
}

BOOL __stdcall QServerInject(QSERVER *ptServer, BYTE *pbData, int nBytes, SOCKET hSocket)
{
	QSMSG *ptMsg;
	int nPacketSize;
	int nHeaderSize;
	int nMsgType;
	int nFlood;
	int nResult;

	nHeaderSize = 0;
	nPacketSize = 0;
	nMsgType = 0;
	nFlood = 0;
	nResult = ptServer->pfnParse(pbData, nBytes, &nPacketSize, &nHeaderSize, &nMsgType, &nFlood, 0, 0);
	if (nResult != 2 && nResult != 1)
		return FALSE;
	if (ptServer->ptFreeMsgs)
	{
#line 1555
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
		ptMsg = ptServer->ptFreeMsgs;
		if (ptMsg)
		{
			ptServer->ptFreeMsgs = ptMsg->ptNext;
		}
		else
		{
#line 1561
			ptMsg = (QSMSG *)D2ALLOC2(sizeof(QSMSG));
		}
		LeaveCriticalSection(&ptServer->tLock);
	}
	else
	{
#line 1570
		ptMsg = (QSMSG *)D2ALLOC2(sizeof(QSMSG));
	}
	memcpy(ptMsg->abData, pbData + nHeaderSize, nBytes - nHeaderSize);
	ptMsg->nDataSize = nBytes - nHeaderSize;
	ptMsg->dwArrivalTick = GetTickCount();
	ptMsg->ptNext = NULL;
	ptMsg->hSocket = hSocket;
	if (nMsgType < ptServer->nNumMsgLists)
	{
#line 1589
		FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
		if (!ptServer->pptMsgTails[nMsgType])
			ptServer->pptMsgHeads[nMsgType] = ptMsg;
		else
			ptServer->pptMsgTails[nMsgType]->ptNext = ptMsg;
		ptServer->pptMsgTails[nMsgType] = ptMsg;
		LeaveCriticalSection(&ptServer->tLock);
	}
	return TRUE;
}

BOOL __stdcall QServerSetBlocking(QSERVER *ptServer, BOOL fBlocking)
{
	ptServer->fBlockAddresses = fBlocking;
	return fBlocking;
}

static BOOL __fastcall QServerSendToClient(QSERVER *ptServer, SOCKET hSocket, const BYTE *pbData, int nBytes)
{
	QSCLIENT *ptClient;

	ptClient = QServerFindClient(ptServer, hSocket);
	if (!ptClient)
		return FALSE;
	if (ptServer->fCompletionPort)
		return QServerNTSend(ptServer, ptClient, pbData, nBytes);
	return QServer98Send(ptServer, hSocket, pbData, nBytes);
}

int __stdcall QServerGetNumMessages(QSERVER *ptServer)
{
	QSMSG *ptMsg;
	int nCount;
	int i;

	nCount = 0;
	if (!ptServer)
		return 0;
#line 1712
	FOG_ENTER_CRITICAL_SECTION(&ptServer->tLock);
	for (i = 0; i < ptServer->nNumMsgLists; i++)
	{
		for (ptMsg = ptServer->pptMsgHeads[i]; ptMsg; ptMsg = ptMsg->ptNext)
			nCount++;
	}
	LeaveCriticalSection(&ptServer->tLock);
	return nCount;
}

void __stdcall QServerNothing(struct QSERVER *ptServer)
{
}

void __stdcall QServerNothing2(struct QSERVER *ptServer, DWORD dwValue)
{
}
