#ifndef D2GAME_D2NET_IMPORTS_H
#define D2GAME_D2NET_IMPORTS_H

#include <windows.h>

int __stdcall D2NetGetLastError(void);
DWORD __stdcall ServerSend(BYTE bQueue, SOCKET hSocket, const BYTE *pbData, int nSize);
int __stdcall ServerReceiveClientCommand(BYTE *pbBuffer, DWORD dwSize);
int __stdcall ServerReceiveSystemMessage(BYTE *pbBuffer, DWORD dwSize);
int __stdcall ServerReceiveOtherMessage(BYTE *pbBuffer, DWORD dwSize);
void __stdcall ServerGetAddress(SOCKET hSocket, char *pszAddress);
void __stdcall ServerHackList(SOCKET hSocket, const char *pszFile, int nLine);
void __stdcall ServerClose(DWORD dwValue);
DWORD __stdcall ServerSetUnusedHook(DWORD dwValue);
void __stdcall ServerSetValue(SOCKET hSocket, DWORD dwValue);
DWORD __stdcall ServerGetValue(SOCKET hSocket);

#endif
