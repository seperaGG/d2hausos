#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Net\\SRC\\D2Net.cpp"
#include "D2Net.h"
#include "Fog.h"
#include "Storm.h"
#include "Macros.h"

extern const char *const gpszD2NetDllName = "D2NET.DLL";

int gnD2NetMode;
QSERVER *gpD2NetServer;
DWORD gdwD2NetLocalResult;

BOOL __cdecl D2NetIsLocal(void)
{
	if (gnD2NetMode == 1)
		return TRUE;
	return gnD2NetMode == 2;
}

BOOL __cdecl D2NetIsLocalHost(void)
{
	return gnD2NetMode == 2;
}

void __fastcall D2NetSetMode(int nMode)
{
	gnD2NetMode = nMode;
}

int __fastcall D2NetDequeue(CRITICAL_SECTION *ptLock, D2NETMSG **pptQueue, BYTE *pbBuffer, DWORD dwSize)
{
	D2NETMSG *ptMsg;
	int nSize;

#line 52
	FogEnterCriticalSection(ptLock, __LINE__);
	ptMsg = *pptQueue;
	if (!ptMsg || (gnD2NetMode == 2 && GetTickCount() - ptMsg->dwQueuedTick < 500))
	{
		nSize = -1;
	}
	else
	{
		if (dwSize >= MAX_MSG_SIZE)
			dwSize = MAX_MSG_SIZE;
		memcpy(pbBuffer, ptMsg, dwSize);
		nSize = ptMsg->nSize;
		*pptQueue = ptMsg->ptNext;
#line 70
		D2FREE2(ptMsg);
	}
	LeaveCriticalSection(ptLock);
	return nSize;
}

BOOL __fastcall D2NetFlush(CRITICAL_SECTION *ptLock, D2NETMSG **pptQueue)
{
	D2NETMSG *ptMsg;

#line 87
	FogEnterCriticalSection(ptLock, __LINE__);
	while ((ptMsg = *pptQueue) != NULL)
	{
		*pptQueue = ptMsg->ptNext;
#line 93
		D2FREE2(ptMsg);
	}
	LeaveCriticalSection(ptLock);
	return TRUE;
}

static int sgnServerMessageSizes[] =
{
	1, 7, 1, 12, 1, 1, 1, 6, 6, 11, 6, 6, 9, 13, 12, 16,
	16, 9, 26, 14, 18, 11, -1, 0, 15, 2, 2, 3, 5, 3, 4, 6,
	10, 12, 12, 13, 90, 90, -1, 40, 103, 97, 15, 0, 8, 68, 68, 68,
	68, 68, 68, 68, 68, 68, 68, 68, 45, 45, 68, 68, 68, 68, 11, 8,
	13, 68, 6, 68, 68, 13, 68, 11, 11, 68, 68, 0, 16, 15, 7, 1,
	15, 14, 42, 10, 3, 13, 46, 14, 7, 26, 40, -1, 5, 5, 38, 5,
	7, 2, 7, 21, 0, 7, 7, 15, 20, 12, 12, 16, 16, 10, 1, 1,
	1, 1, 1, 33, 10, 13, 6, 2, 21, 6, 13, 8, 6, 18, 5, 10,
	0, 20, 29, 0, 0, 8, 0, 0, 0, 2, 6, 6, 11, 7, 10, 33,
	13, 26, 6, 8, -1, 13, 9, 1, 7, 16, 15, 7, -1, -1, 7, 8,
	10, 7, 8, 24, 3, 8, -1, -1, 1, 0, 53, -1, 5,
};

static int sgnClientMessageSizes[] =
{
	0, 5, 9, 5, 9, 5, 9, 9, 5, 9, 9, 1, 5, 9, 9, 5,
	9, 9, 1, 9, -1, -1, 13, 5, 17, 5, 9, 9, 3, 9, 9, 17,
	13, 9, 5, 9, 5, 9, 13, 9, 9, 9, 9, 5, 0, 1, 3, 9,
	9, 9, 17, 17, 5, 17, 9, 5, 13, 5, 3, 3, 9, 5, 5, 3,
	1, 1, 1, 1, 17, 9, 13, 13, 1, 9, 0, 9, 5, 3, 0, 7,
	9, 9, 5, 1, 1, 8, 12, 0, 3, 17, 260, 4, 0, 7, 6, 5,
	1, 3, 5, 5, 46, 29, 1, 1, 1, -1, 9, 1, 0, 1,
};

int WINAPI D2NetGetLastError(void)
{
	return WSAGetLastError();
}

extern "C" BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	switch (dwReason)
	{
	case DLL_PROCESS_ATTACH:
		gnD2NetMode = 0;
		break;
	}
	return TRUE;
}

int __fastcall D2NetGetServerMessageSize(const BYTE *pbData, int nBytes, int *nMsgSize)
{
	BYTE bCmd;
	const char *pszText;
	const char *pszNext;
	int nLen;

	if ((DWORD)nBytes < sizeof(BYTE))
		return 0;
	bCmd = pbData[0];
	if (bCmd >= 173)
		return 0;
	*nMsgSize = sgnServerMessageSizes[bCmd];
	if (!*nMsgSize)
		return 0;
	if (*nMsgSize < 0)
	{
		switch (bCmd)
		{
		case 22:
			if ((DWORD)nBytes < 13)
				return 0;
			*nMsgSize = *(const WORD *)&pbData[1];
			break;
		case 38:
			if (nBytes < 10)
				return 0;
			pszText = (const char *)&pbData[10];
			nLen = SStrLen(pszText) + 11;
			if (nBytes < nLen)
				return 0;
			pszNext = pszText + SStrLen(pszText) + 1;
			nLen += SStrLen(pszNext) + 1;
			if (nBytes < nLen)
				return 0;
			*nMsgSize = nLen;
			break;
		case 91:
			if ((DWORD)nBytes < 34)
				return 0;
			*nMsgSize = *(const WORD *)&pbData[1];
			break;
		case 148:
			if ((DWORD)nBytes < 9)
				return 0;
			*nMsgSize = (pbData[1] + 2) * 3;
			break;
		case 156:
			if ((DWORD)nBytes < 3)
				return 0;
			*nMsgSize = pbData[2];
			break;
		case 157:
			if ((DWORD)nBytes < 3)
				return 0;
			*nMsgSize = pbData[2];
			break;
		case 166:
			if ((DWORD)nBytes < 4)
				return 0;
			*nMsgSize = *(const WORD *)&pbData[2];
			break;
		case 167:
			if ((DWORD)nBytes < 2)
				return 0;
			if (!pbData[1])
			{
				*nMsgSize = 2;
				break;
			}
			*nMsgSize = pbData[1] + 1;
			break;
		case 171:
			if ((DWORD)nBytes < 8)
				return 0;
			*nMsgSize = pbData[1] + 7;
			break;
		default:
			*nMsgSize = 0;
			break;
		}
	}
	return *nMsgSize;
}

int __fastcall D2NetGetClientMessageSize(const BYTE *pbData, int nBytes, int *nMsgSize)
{
	BYTE bCmd;
	const char *pszText;
	const char *pszNext;
	int nLen;

	if ((DWORD)nBytes < sizeof(BYTE))
		return 0;
	bCmd = pbData[0];
	if (bCmd == 255)
	{
		*nMsgSize = 16;
		return 1;
	}
	if (bCmd >= 110)
		return 0;
	*nMsgSize = sgnClientMessageSizes[bCmd];
	if (!*nMsgSize)
		return 0;
	if (*nMsgSize < 0)
	{
		switch (bCmd)
		{
		case 20:
		case 21:
			if (nBytes < 3)
				return 0;
			pszText = (const char *)&pbData[3];
			nLen = SStrLen(pszText) + 4;
			if (nBytes < nLen)
				return 0;
			pszNext = pszText + SStrLen(pszText) + 1;
			nLen += SStrLen(pszNext) + 1;
			if (nBytes < nLen)
				return 0;
			pszText = pszNext + SStrLen(pszNext) + 1;
			nLen += *pszText + 1;
			if (nBytes < nLen)
				return 0;
			*nMsgSize = nLen;
			return nLen;
		case 105:
			if ((DWORD)nBytes < 6)
				return 0;
			*nMsgSize = pbData[1] + 7;
			break;
		default:
			*nMsgSize = 0;
			break;
		}
	}
	return *nMsgSize;
}

BOOL __fastcall D2NetServerLocalSend(QSERVER *ptServer, const BYTE *pbData, int nSize)
{
	ClientLocalReceive(pbData, nSize);
	return TRUE;
}

int __fastcall D2NetServerParse(BYTE *pbData, int nBytes, int *pnPacket, int *pnHeader, int *pnType, int *pnFlood, int hSocket, DWORD dwOwner)
{
	BYTE bCmd;
	int nMsgSize;
	WORD wSize;

	if ((DWORD)nBytes >= sizeof(BYTE))
	{
		bCmd = pbData[0];
		if (D2NetGetClientMessageSize(pbData, nBytes, &nMsgSize))
		{
			if (bCmd >= 110 && bCmd != 255)
				return 4;
			wSize = (WORD)nMsgSize;
			if (wSize > MAX_MSG_SIZE)
				return 4;
			if ((int)wSize <= nBytes)
			{
				*pnHeader = 0;
				*pnPacket = wSize;
				if (bCmd < 100)
					*pnType = 1;
				else if (bCmd < 110)
					*pnType = 0;
				else
					*pnType = 2;
				*pnFlood = 100;
				if (*pnType == 0)
					return 2;
				if (*pnType == 1)
					return 1;
				if (*pnType == 2)
					return 1;
				return 2;
			}
		}
	}
	return 3;
}

BOOL __fastcall D2NetServerAccept(QSERVER *ptServer, int hSocket, const char *pszFile, int nLine)
{
	BYTE abCmd[2];

	abCmd[0] = 167;
	abCmd[1] = 1;
	D2NetServerSend(0, hSocket, abCmd, 2);
	return TRUE;
}

BOOL __fastcall D2NetServerClose(QSERVER *ptServer, int hSocket, const char *pszFile, int nLine)
{
	BYTE bCmd;

	bCmd = 109;
	QServerInject(gpD2NetServer, &bCmd, 1, hSocket);
	return TRUE;
}

void __cdecl D2NetLocalAck(void)
{
	BYTE abCmd[2];

	abCmd[0] = 167;
	abCmd[1] = 0;
	D2NetServerSend(0, 0, abCmd, 2);
}
