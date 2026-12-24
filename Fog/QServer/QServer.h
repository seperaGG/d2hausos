#ifndef D2RE_QSERVER_H
#define D2RE_QSERVER_H

#include <windows.h>
#include <winsock.h>
int __fastcall SafesockCloseSocket(SOCKET hSocket);

#define READ_BUFFER_SIZE 1460
#define MAX_MSG_SIZE 1460
#define QSERVER_CLIENT_HASH 1024
#define QSERVER_IP_HASH 2039
#define QSERVER_BLOCK_TICKS 120

struct QSERVER;
struct QSMSG
{
	int nClientId;
	BYTE abData[1456];
	int nDataSize;
	DWORD dwArrivalTick;
	QSMSG *ptNext;
};
struct QSSENDBUF
{
	DWORD dwDataSize;
	QSSENDBUF *ptNext;
};
struct QSCLIENT
{
	int clientID;
	QSCLIENT *ptNextClient;
	LONG lRefCount;
	BOOL fClosing;
	SOCKET hSocket;
	int nConnection;
	DWORD dwAddress;
	QSCLIENT *ptNextAddress;
	DWORD dwOwner;
	DWORD dwFloodTick;
	DWORD dwFloodCount;
	CRITICAL_SECTION tLock;
	OVERLAPPED tReadOverlapped;
	DWORD readOverlappedTag;
	OVERLAPPED tWriteOverlapped;
	DWORD writeOverlappedTag;
	QSSENDBUF *ptSendQueue;
	DWORD dwCreateTime;
	DWORD dwReadTime;
	DWORD dwWriteTime;
	DWORD dwSpareTime;
	int nMsgBuffSize;
	DWORD dwBytesRead;
	BYTE abMsgBuff[READ_BUFFER_SIZE];
};
struct QSADDRESS
{
	DWORD dwAddress;
	int nNumConnections;
	QSADDRESS *ptNext;
};
struct QSBLOCK
{
	DWORD dwAddress;
	DWORD dwLifeSeconds;
	DWORD dwBlockSeconds;
	QSBLOCK *ptNext;
};
struct QSRATE
{
	DWORD dwAddress;
	DWORD dwWindowTick;
	DWORD dwNumConnects;
	QSRATE *ptNext;
};
struct QSFILTER
{
	struct in_addr tNet;
	int nBits;
};
struct QSCONFIG
{
	DWORD dwClientHashSize;
	DWORD dwAddressHashSize;
	DWORD dwBlockHashSize;
	BOOL fReadInThread;
};
struct QSSTATS
{
	DWORD adwAcceptTime[4][2];
	DWORD adwAccepts[4];
	DWORD adwAcceptErrors[4];
	DWORD adwRejects[4];
	DWORD adwReadFails[4];
	DWORD adwAccepted[4];
	DWORD adwConnectionValue[4];
};
#define QSERVER_CONNECTIONS 4
#define QSERVER_FILTERS 256
typedef int(__fastcall *QSPARSE)(BYTE *pbBuffer, int nBytes, int *pnPacketSize, int *pnHeaderSize, int *pnMsgType, int *pnFlood, int nClientId, DWORD dwOwner);
typedef void(__fastcall *QSCLIENTHOOK)(QSERVER *ptServer, int nClientId, const char *pszFile, int nLine);
typedef void(__fastcall *QSADDRESSHOOK)(DWORD dwAddress, const char *pszFile, int nLine);
typedef int(__fastcall *QSLOCALSEND)(QSERVER *ptServer, const BYTE *pbData, int nBytes);
struct QSERVER
{
	BOOL fUseNT;
	int nLastClientId;
	DWORD dwClientHashSize;
	DWORD dwClientHashMask;
	DWORD dwAddressHashSize;
	QSCLIENT **pptClients;
	DWORD dwClientLists;
	CRITICAL_SECTION *ptClientLocks;
	QSCLIENT **pptAddressClients;
	DWORD dwAddressClientLists;
	CRITICAL_SECTION tAddressClientLock;
	QSADDRESS **pptAddresses;
	DWORD dwAddressLists;
	QSFILTER atFilters[QSERVER_FILTERS];
	int nNumFilters;
	QSRATE *ptRateHead;
	QSRATE *ptRateTail;
	CRITICAL_SECTION tLock;
	int nMode;
	QSMSG **pptMsgHeads;
	QSMSG **pptMsgTails;
	QSMSG *ptFreeMsgs;
	int nNumMsgLists;
	int nNumClients;
	int nAddressLimit;
	DWORD dwLastAgeTick;
	QSBLOCK *ptFreeBlocks;
	int nNumBlocks;
	CRITICAL_SECTION tBlockLock;
	QSBLOCK **pptBlocks;
	DWORD dwBlockLists;
	CRITICAL_SECTION tStatsLock;
	QSSTATS tStats;
	int nNumConnections;
	SOCKET ahListenSockets[QSERVER_CONNECTIONS];
	u_short anPorts[QSERVER_CONNECTIONS];
	DWORD adwConnectionValues[QSERVER_CONNECTIONS];
	QSADDRESSHOOK pfnBlockHook;
	QSADDRESSHOOK pfnUnusedHook;
	QSPARSE pfnParse;
	QSCLIENTHOOK pfnAccept;
	QSCLIENTHOOK pfnClose;
	QSLOCALSEND pfnLocalSend;
	BOOL fBlockAddresses;
	HANDLE hMsgEvent;
	HANDLE ahThreads[QSERVER_CONNECTIONS];
	DWORD adwThreadIds[QSERVER_CONNECTIONS];
	BOOL afStopThread[QSERVER_CONNECTIONS];
	HANDLE ahPorts[QSERVER_CONNECTIONS];
	BOOL readInThread;
	HANDLE ahReadThreads[QSERVER_CONNECTIONS];
	DWORD adwReadThreadIds[QSERVER_CONNECTIONS];
	BOOL afStopReadThread[QSERVER_CONNECTIONS];
};
struct QSTHREADARG
{
	QSERVER *ptServer;
	int nConnection;
};
extern "C" DWORD gadwQServerMasks[33];
void __fastcall QServerNoteThread(DWORD dwThreadId, HANDLE hThread);
void __fastcall QServerEndThread(DWORD dwThreadId);
void __fastcall CriticalSectionTimerDump(void);
void __stdcall QServerNothing(QSERVER *ptServer);
BOOL __fastcall FogStringIsWindowsNT(void);
#ifdef QSERVER_TRACE_LATE
void __cdecl QServerTrace(const char *pszTag, const char *pszFormat, ...);
#else
__inline void __cdecl QServerTrace(const char *pszTag, const char *pszFormat, ...)
{
}
#endif
void __cdecl ErrorManagerLogTo(const char *pszLog, const char *pszFormat, ...);
void __cdecl ErrorManagerLog(const char *pszFormat, ...);
DWORD __cdecl AsyncDataGetTime(void);
void __fastcall QServerAgeBlocks(QSERVER *ptServer);
QSCLIENT *__fastcall QServerFindClient(QSERVER *ptServer, int nClientId);
QSCLIENT *__fastcall QServerFindSocket(QSERVER *ptServer, SOCKET hSocket);
QSCLIENT *__fastcall QSrvAddClient(QSERVER *ptServer, SOCKET hSocket, DWORD dwAddress);
void __fastcall QServerCloseClient(QSERVER *ptServer, int nClientId, const char *pszFile, int nLine);
void __fastcall QServerClientAddRef(QSERVER *ptServer, QSCLIENT *ptClient);
void __fastcall QServerClientRelease(QSERVER *ptServer, QSCLIENT *ptClient);
void __fastcall QServerBlockAddress(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine);
void __fastcall QServerUnblockAddress(QSERVER *ptServer, struct in_addr tAddress, const char *pszFile, int nLine);
BOOL __fastcall QServerIsBlocked(QSERVER *ptServer, struct in_addr tAddress);
BOOL __fastcall QServerAddressFull(QSERVER *ptServer, DWORD *pdwAddress);
BOOL __fastcall QServerAllowConnect(QSERVER *ptServer, DWORD *pdwAddress);
BOOL __fastcall QSBanByAddr(QSERVER *ptServer, DWORD *pdwAddress, const char *pszFile, int nLine);
void __fastcall QServerParse(QSERVER *ptServer, QSCLIENT *ptClient);
BOOL __fastcall QServerIsFiltered(QSERVER *ptServer, struct in_addr tAddress);
BOOL __stdcall QServerIsLocal(QSERVER *ptServer);
void __stdcall QServerValidate(QSERVER *ptServer, const char *pszFile, int nLine);
BOOL __fastcall QServer98Start(QSERVER *ptServer, u_short nPort);
void __fastcall QServer98Stop(QSERVER *ptServer);
BOOL __fastcall QServer98Send(QSERVER *ptServer, QSCLIENT *ptClient, const BYTE *pbData, int nBytes);
BOOL __fastcall QServerNTStart(QSERVER *ptServer, u_short nPort);
SOCKET __fastcall QServerNTAddPort(QSERVER *ptServer, u_short nPort);
void __fastcall QServerNTStop(QSERVER *ptServer);
BOOL __fastcall QServerNTSend(QSERVER *ptServer, QSCLIENT *ptClient, const BYTE *pbData, DWORD dwBytes);
BOOL __fastcall QServerNTPump(QSERVER *ptServer, DWORD dwMilliseconds);
#endif
