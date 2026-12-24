#ifndef D2NET_IMPORTS_H
#define D2NET_IMPORTS_H

/* The functions D2Net.dll exports, in the order of its ordinals; the types are the exporter's (D2Net/), the names mostly ours */
#include <windows.h>



typedef DWORD(WINAPI *D2NETGETVALUE)(SOCKET hSocket);
typedef int(WINAPI *D2NETSENDTOSERVER)(BYTE bQueue, const BYTE *pbData, int nSize);

DWORD __stdcall D2NetClientInit(int nMode, const char *pszHost);
int __stdcall D2NetClientClose(void);
DWORD __stdcall D2NetServerWait(DWORD dwValue);
QSERVER *__stdcall D2NetServerInit(int nMode, BOOL fForceSelect);
void __cdecl D2NetServerShutdown(void);
int __stdcall D2NetSendToServer(BYTE bQueue, const void *pData, int nSize);
DWORD __stdcall D2NetServerSend(BYTE bQueue, SOCKET hSocket, const BYTE *pbData, int nLen);
int __stdcall D2NetClientReceiveGameMessage(BYTE *pbBuffer, DWORD dwSize);
int __stdcall D2NetGetCltSysMsg(BYTE *pbBuffer, DWORD dwSize);
int __stdcall D2NetServerReceiveClientCommand(BYTE *pbBuffer, DWORD dwSize);
int __stdcall D2NetServerReceiveSystemMessage(BYTE *pbBuffer, DWORD dwSize);
int __stdcall D2NetServerReceiveOtherMessage(BYTE *pbBuffer, DWORD dwSize);
void __stdcall D2NetClientGetLocalAddress(char *pszAddress);
void __stdcall D2NetServerGetAddress(SOCKET hSocket, char *pszAddress, int nSize);
void __stdcall D2NetServerHackList(SOCKET hSocket, const char *pszFile, int nLine);
void __stdcall D2NetServerClose(DWORD dwValue);
DWORD __stdcall D2NetGetRemoteConnection(void);
void __stdcall D2NetServerSetBlockCallback(QSADDRESSHOOK pfnCallback);
QSADDRESSHOOK __stdcall D2NetServerSetUnusedHook(QSADDRESSHOOK pfnHook);
void __stdcall D2NetServerSetValue(SOCKET hSocket, DWORD dwValue);
DWORD __stdcall D2NetServerGetValue(SOCKET hSocket);
DWORD __stdcall D2NetServerService(DWORD dwTimeout);
DWORD __stdcall D2NetServerSetBlocking(DWORD dwValue);
int __stdcall D2NetGetLastError(void);
int __stdcall D2NetClientPollConnect(void);
void __stdcall D2NetServerSetMaxConnections(DWORD dwCount);
DWORD __cdecl D2NetServerGetNumClients(void);
void __cdecl D2NetServerNothing(void);
void __stdcall D2NetServerNothing2(DWORD dwValue);
int __fastcall D2NetGetServerMessageSize(const BYTE *pbData, int nBytes, int *nMsgSize);
int __fastcall D2NetGetClientMessageSize(const BYTE *pbData, int nBytes, int *nMsgSize);
void __stdcall D2NetServerHackListIP(in_addr tAddress, const char *pszFile, int nLine);
void __stdcall D2NetServerHackUnlistIP(in_addr tAddress, const char *pszFile, int nLine);
void __stdcall D2NetServerDisconnectIP(in_addr tAddress, const char *pszFile, int nLine);
DWORD __stdcall D2NetServerSetHook(int nHook, DWORD dwHook);
void __stdcall D2NetServerAddFilter(DWORD dwValue, int nFilter);

#endif
