#ifndef D2RE_D2NET_H
#define D2RE_D2NET_H

#include <winsock.h>
#include <windows.h>

#define MAX_MSG_SIZE 516U

struct D2NETMSG
{
	BYTE abData[MAX_MSG_SIZE];
	int nSize;
	DWORD dwQueuedTick;
	D2NETMSG *ptNext;
};

extern int gnD2NetMode;
BOOL __cdecl D2NetIsLocal(void);
void __fastcall D2NetSetMode(int nMode);
int __fastcall D2NetDequeue(CRITICAL_SECTION *ptLock, D2NETMSG **pptQueue, BYTE *pbBuffer, DWORD dwSize);
BOOL __fastcall D2NetFlush(CRITICAL_SECTION *ptLock, D2NETMSG **pptQueue);
void __cdecl D2NetLocalAck(void);
int __fastcall D2NetGetServerMessageSize(const BYTE *pbData, int nBytes, int *nMsgSize);
int __fastcall D2NetGetClientMessageSize(const BYTE *pbData, int nBytes, int *nMsgSize);

void __fastcall ClientLocalReceive(const BYTE *pbData, int nBytes);

BOOL __fastcall ServerLocalSend(const BYTE *pbData, WORD wSize);
BOOL __fastcall ServerInject(const BYTE *pbData, WORD wSize);
DWORD WINAPI D2NetServerSend(BYTE bQueue, SOCKET hSocket, const BYTE *pbData, int nLen);

#endif
