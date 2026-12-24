#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Net\\SRC\\Server.cpp"
#include "D2Net.h"
#include "Fog.h"
#include "Macros.h"

extern QSERVER *gpD2NetServer;
extern DWORD gdwD2NetLocalResult;

BOOL __fastcall D2NetServerLocalSend(QSERVER *ptServer, const BYTE *pbData, int nSize);
int __fastcall D2NetServerParse(BYTE *pbData, int nBytes, int *pnPacket, int *pnHeader, int *pnType, int *pnFlood, int hSocket, DWORD dwOwner);
BOOL __fastcall D2NetServerAccept(QSERVER *ptServer, int hSocket, const char *pszFile, int nLine);
BOOL __fastcall D2NetServerClose(QSERVER *ptServer, int hSocket, const char *pszFile, int nLine);

DWORD WINAPI D2NetServerWait(DWORD dwValue)
{
	return QServerWait(gpD2NetServer, dwValue);
}

QSERVER *WINAPI D2NetServerInit(int nMode, BOOL fForceSelect)
{
	gpD2NetServer = QSInit(nMode, 3, 4000, fForceSelect, D2NetServerParse, D2NetServerAccept, D2NetServerClose, D2NetServerLocalSend);
	return gpD2NetServer;
}

DWORD WINAPI D2NetServerSetHook(int nHook, DWORD dwHook)
{
	return QServerSetConnectionValue(gpD2NetServer, nHook, dwHook);
}

void WINAPI D2NetServerAddFilter(DWORD dwValue, int nFilter)
{
	QServerAddFilter(gpD2NetServer, nFilter, dwValue);
}

void WINAPI D2NetServerSetMaxConnections(DWORD dwCount)
{
	QServerSetAddressLimit(gpD2NetServer, dwCount);
}

DWORD __cdecl D2NetServerGetNumClients(void)
{
	return QServerGetNumClients(gpD2NetServer);
}

DWORD WINAPI D2NetServerSetBlocking(DWORD dwValue)
{
	return QServerSetBlocking(gpD2NetServer, dwValue);
}

void __cdecl D2NetServerShutdown(void)
{
	BYTE bCmd;

	bCmd = 168;
	QServerDestroy(gpD2NetServer, &bCmd, 1);
	gpD2NetServer = NULL;
}

int WINAPI D2NetServerReceiveClientCommand(BYTE *pbBuffer, DWORD dwSize)
{
	return QServerGetMessage(gpD2NetServer, 1, pbBuffer, dwSize);
}

int WINAPI D2NetServerReceiveSystemMessage(BYTE *pbBuffer, DWORD dwSize)
{
	return QServerGetMessage(gpD2NetServer, 0, pbBuffer, dwSize);
}

int WINAPI D2NetServerReceiveOtherMessage(BYTE *pbBuffer, DWORD dwSize)
{
	return QServerGetMessage(gpD2NetServer, 2, pbBuffer, dwSize);
}

DWORD WINAPI D2NetServerSend(BYTE bQueue, SOCKET hSocket, const BYTE *pbData, int nLen)
{
	BYTE abPacket[2 * MAX_MSG_SIZE + 2];
	DWORD size;

#line 330
	D2ASSERT(nLen <= MAX_MSG_SIZE);
	if (D2NetIsLocal())
	{
		ClientLocalReceive(pbData, nLen);
		return TRUE;
	}
	if (bQueue || pbData[0] != 167)
	{
		FogHuffmanTally(pbData, nLen);
		if (bQueue != 2)
		{
			size = FogHuffmanEncode(&abPacket[2], 2 * MAX_MSG_SIZE, pbData, nLen);
#line 358
			D2ASSERT(size != 0);
			size++;
			if (size < 240)
			{
				abPacket[1] = (BYTE)size;
				return QServerSend(gpD2NetServer, hSocket, &abPacket[1], size);
			}
			size++;
			abPacket[1] = (BYTE)size;
			abPacket[0] = (BYTE)(size >> 8) | 240;
			return QServerSend(gpD2NetServer, hSocket, abPacket, size);
		}
	}
	return QServerSend(gpD2NetServer, hSocket, pbData, nLen);
}

void WINAPI D2NetServerGetAddress(SOCKET hSocket, char *pszAddress, int nSize)
{
	QServerGetAddressString(gpD2NetServer, hSocket, pszAddress, nSize);
}

void WINAPI D2NetServerHackList(SOCKET hSocket, const char *pszFile, int nLine)
{
	QSHackList(gpD2NetServer, hSocket, pszFile, nLine);
}

void WINAPI D2NetServerHackListIP(struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSHackListIP(gpD2NetServer, tAddress, pszFile, nLine);
}

void WINAPI D2NetServerHackUnlistIP(struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSHackUnlistIP(gpD2NetServer, tAddress, pszFile, nLine);
}

void WINAPI D2NetServerDisconnectIP(struct in_addr tAddress, const char *pszFile, int nLine)
{
	QSDisconnectIP(gpD2NetServer, tAddress, pszFile, nLine);
}

void WINAPI D2NetServerClose(DWORD dwValue)
{
#line 429
	QServerClose(gpD2NetServer, dwValue, D2_THIS_FILE, __LINE__);
}

void WINAPI D2NetServerSetBlockCallback(QSADDRESSHOOK pfnCallback)
{
	if (gpD2NetServer)
		QServerSetBlockHook(gpD2NetServer, pfnCallback);
}

QSADDRESSHOOK WINAPI D2NetServerSetUnusedHook(QSADDRESSHOOK pfnHook)
{
	return QServerSetUnusedHook(gpD2NetServer, pfnHook);
}

void WINAPI D2NetServerSetValue(SOCKET hSocket, DWORD dwValue)
{
	if (hSocket)
		QServerSetClientValue(gpD2NetServer, hSocket, dwValue);
	else
		gdwD2NetLocalResult = dwValue;
}

DWORD WINAPI D2NetServerGetValue(SOCKET hSocket)
{
	if (hSocket)
		return QServerGetClientValue(gpD2NetServer, hSocket);
	return gdwD2NetLocalResult;
}

BOOL __fastcall ServerInject(const BYTE *pbData, WORD wSize)
{
#line 496
	D2ASSERT(wSize <= MAX_MSG_SIZE);
	return QServerInject(gpD2NetServer, (BYTE *)pbData, wSize, 0) != 0;
}

BOOL __fastcall ServerLocalSend(const BYTE *pbData, WORD wSize)
{
#line 510
	D2ASSERT(wSize <= MAX_MSG_SIZE);
	return QServerInject(gpD2NetServer, (BYTE *)pbData, wSize, 0) != 0;
}

DWORD WINAPI D2NetServerService(DWORD dwTimeout)
{
	return QServerPump(gpD2NetServer, dwTimeout);
}

void __cdecl D2NetServerNothing(void)
{
	QServerNothing(gpD2NetServer);
}

void WINAPI D2NetServerNothing2(DWORD dwValue)
{
	QServerNothing2(gpD2NetServer, dwValue);
}
