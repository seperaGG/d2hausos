#ifndef D2GAME_D2NET_IMPORTS_H
#define D2GAME_D2NET_IMPORTS_H

#include <windows.h>

typedef void(__fastcall *QSADDRESSHOOK)(DWORD dwAddress, const char *pszFile, int nLine);

int __stdcall D2NetGetLastError(void);
DWORD __stdcall D2NetServerSend(BYTE bQueue, SOCKET hSocket, const BYTE *pbData, int nLen);
int __stdcall D2NetServerReceiveClientCommand(BYTE *pbBuffer, DWORD dwSize);
int __stdcall D2NetServerReceiveSystemMessage(BYTE *pbBuffer, DWORD dwSize);
int __stdcall D2NetServerReceiveOtherMessage(BYTE *pbBuffer, DWORD dwSize);
void __stdcall D2NetServerGetAddress(SOCKET hSocket, char *pszAddress, int nSize);
void __stdcall D2NetServerHackList(SOCKET hSocket, const char *pszFile, int nLine);
void __stdcall D2NetServerClose(DWORD dwValue);
QSADDRESSHOOK __stdcall D2NetServerSetUnusedHook(QSADDRESSHOOK pfnHook);
void __stdcall D2NetServerSetValue(SOCKET hSocket, DWORD dwValue);
DWORD __stdcall D2NetServerGetValue(SOCKET hSocket);

#endif
