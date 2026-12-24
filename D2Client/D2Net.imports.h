#ifndef MATCHC_D2NET_IMPORTS_H
#define MATCHC_D2NET_IMPORTS_H

#include <windows.h>

struct QSERVER;

typedef void(__fastcall *QSADDRESSHOOK)(DWORD, const char *, int);

DWORD WINAPI D2NetClientInit(int, const char *);
int WINAPI D2NetClientClose(void);
DWORD WINAPI ServerWait(DWORD);
QSERVER *WINAPI D2NetServerInit(int, BOOL);
DWORD __cdecl D2NetServerShutdown(void);
DWORD WINAPI ServerSend(BYTE, SOCKET, const BYTE *, int);
int WINAPI D2NetClientReceiveGameMessage(BYTE *, DWORD);
int WINAPI D2NetGetCltSysMsg(BYTE *, DWORD);
int WINAPI ServerReceiveClientCommand(BYTE *, DWORD);
int WINAPI ServerReceiveSystemMessage(BYTE *, DWORD);
int WINAPI ServerReceiveOtherMessage(BYTE *, DWORD);
void WINAPI ClientGetLocalAddress(char *);
void WINAPI ServerGetAddress(SOCKET, char *, int);
void WINAPI ServerHackList(SOCKET, const char *, int);
void WINAPI ServerClose(DWORD);
DWORD WINAPI D2NetGetRemoteConnection(void);
QSADDRESSHOOK WINAPI ServerSetBlockCallback(QSADDRESSHOOK);
QSADDRESSHOOK WINAPI ServerSetUnusedHook(QSADDRESSHOOK);
void WINAPI ServerSetValue(SOCKET, DWORD);
DWORD WINAPI ServerGetValue(SOCKET);
DWORD WINAPI ServerService(DWORD);
DWORD WINAPI D2NetServerSetBlocking(DWORD);
int WINAPI D2NetGetLastError(void);
int WINAPI D2NetClientPollConnect(void);
void WINAPI D2NetServerSetMaxConnections(DWORD);
int __fastcall D2NetGetServerMessageSize(const BYTE *, int, int *);

extern "C"
{
	DWORD __stdcall D2NetOrdinal10005(BYTE, DWORD, DWORD);
	DWORD __stdcall D2NetOrdinal10009(DWORD, DWORD);
}

#endif
