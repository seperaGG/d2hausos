#ifndef MATCH_D2MCPCLIENT_IMPORTS_H
#define MATCH_D2MCPCLIENT_IMPORTS_H

#include <windows.h>
#include "Fog.h"

struct D2QSSOCKET;
struct SAFESOCK;
struct sockaddr;

typedef BOOL (__fastcall *D2QSDISPATCH)(BYTE *pbPacket, DWORD dwBytes, void *pContext);

BOOL __fastcall SafesockGetPeerName(SAFESOCK *ptSock, sockaddr *ptAddress, int *pnLength);
const char *__fastcall SafesockAddressToString(DWORD dwAddress);
BOOL __fastcall SafesockGetError(SAFESOCK *ptSock, DWORD *pdwStep, DWORD *pdwError);
D2QSSOCKET *__stdcall D2QSSocketCreate(const char *szIpAddr, DWORD nPort, const char *pszName);
void __stdcall D2QSSocketDestroy(D2QSSOCKET *pSocket);
BOOL __stdcall D2QSSocketSend(D2QSSOCKET *pSocket, const BYTE *pbData, WORD wBytes);
BOOL __stdcall D2QSSocketSendRaw(D2QSSOCKET *pSocket, const BYTE *pbData, WORD wBytes);
DWORD __stdcall D2QSSocketReceive(D2QSSOCKET *pSocket, BYTE *pbBuffer, WORD wMax);
void __stdcall D2QSSocketStart(D2QSSOCKET *pSocket);
void __stdcall D2QSSocketStop(D2QSSOCKET *pSocket);
void __stdcall D2QSSocketSetDispatcher(D2QSSOCKET *pSocket, D2QSDISPATCH fpDispatcher, void *pContext);
SAFESOCK *__stdcall D2QSSocketGetConnection(D2QSSOCKET *pSocket);

#endif
