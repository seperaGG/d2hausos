#ifndef MATCHC_D2NET_IMPORTS_WRAPPERS_H
#define MATCHC_D2NET_IMPORTS_WRAPPERS_H

#include "D2Net.imports.h"

#ifndef D2NetClientInit
#define D2NetClientInit(nMode, pszHost) \
	D2NetOrdinal10000((DWORD)(nMode), (DWORD)(pszHost))
#endif

#ifndef D2NetClientClose
#define D2NetClientClose() \
	((int)D2NetOrdinal10001())
#endif

#ifndef D2NetServerWait
#define D2NetServerWait(dwValue) \
	D2NetOrdinal10002((DWORD)(dwValue))
#endif

#ifndef D2NetServerInit
#define D2NetServerInit(nMode, fForceSelect) \
	((BYTE *)D2NetOrdinal10003((DWORD)(nMode), (DWORD)(fForceSelect)))
#endif

#ifndef D2NetServerShutdown
#define D2NetServerShutdown() \
	D2NetOrdinal10004()
#endif

#ifndef D2NetSendToServer
#define D2NetSendToServer(bQueue, pbData, nSize) \
	((int)D2NetOrdinal10005((DWORD)(bQueue), (DWORD)(pbData), (DWORD)(nSize)))
#endif

#ifndef D2NetServerSend
#define D2NetServerSend(bQueue, hSocket, pbData, nSize) \
	D2NetOrdinal10006((DWORD)(bQueue), (DWORD)(hSocket), (DWORD)(pbData), (DWORD)(nSize))
#endif

#ifndef D2NetClientReceiveGameMessage
#define D2NetClientReceiveGameMessage(pbBuffer, dwSize) \
	((int)D2NetOrdinal10007((DWORD)(pbBuffer), (DWORD)(dwSize)))
#endif

#ifndef D2NetGetCltSysMsg
#define D2NetGetCltSysMsg(pbBuffer, dwSize) \
	((int)D2NetOrdinal10008((DWORD)(pbBuffer), (DWORD)(dwSize)))
#endif

#ifndef D2NetClientReceiveOtherQueue
#define D2NetClientReceiveOtherQueue(pbBuffer, dwSize) \
	((int)D2NetOrdinal10009((DWORD)(pbBuffer), (DWORD)(dwSize)))
#endif

#ifndef D2NetServerReceiveClientCommand
#define D2NetServerReceiveClientCommand(pbBuffer, dwSize) \
	((int)D2NetOrdinal10010((DWORD)(pbBuffer), (DWORD)(dwSize)))
#endif

#ifndef D2NetServerReceiveSystemMessage
#define D2NetServerReceiveSystemMessage(pbBuffer, dwSize) \
	((int)D2NetOrdinal10011((DWORD)(pbBuffer), (DWORD)(dwSize)))
#endif

#ifndef D2NetServerReceiveOtherMessage
#define D2NetServerReceiveOtherMessage(dwUnused1, dwUnused2) \
	((int)D2NetOrdinal10012((DWORD)(dwUnused1), (DWORD)(dwUnused2)))
#endif

#ifndef D2NetClientGetLocalAddress
#define D2NetClientGetLocalAddress(pszAddress) \
	D2NetOrdinal10013((DWORD)(pszAddress))
#endif

#ifndef D2NetServerGetAddress
#define D2NetServerGetAddress(hSocket, pszAddress) \
	D2NetOrdinal10014((DWORD)(hSocket), (DWORD)(pszAddress))
#endif

#ifndef D2NetServerHackList
#define D2NetServerHackList(dwValue) \
	D2NetOrdinal10015((DWORD)(dwValue))
#endif

#ifndef D2NetServerClose
#define D2NetServerClose(dwValue) \
	D2NetOrdinal10016((DWORD)(dwValue))
#endif

#ifndef D2NetGetRemoteConnection
#define D2NetGetRemoteConnection() \
	D2NetOrdinal10017()
#endif

#ifndef D2NetServerSetBlockCallback
#define D2NetServerSetBlockCallback(dwCallback) \
	D2NetOrdinal10018((DWORD)(dwCallback))
#endif

#ifndef D2NetServerSetUnusedHook
#define D2NetServerSetUnusedHook(dwValue) \
	D2NetOrdinal10019((DWORD)(dwValue))
#endif

#ifndef D2NetServerSetValue
#define D2NetServerSetValue(hSocket, dwValue) \
	D2NetOrdinal10020((DWORD)(hSocket), (DWORD)(dwValue))
#endif

#ifndef D2NetServerGetValue
#define D2NetServerGetValue(hSocket) \
	D2NetOrdinal10021((DWORD)(hSocket))
#endif

#ifndef D2NetServerService
#define D2NetServerService(dwTimeout) \
	D2NetOrdinal10022((DWORD)(dwTimeout))
#endif

#ifndef D2NetServerSetBlocking
#define D2NetServerSetBlocking(dwValue) \
	D2NetOrdinal10023((DWORD)(dwValue))
#endif

#ifndef D2NetGetLastError
#define D2NetGetLastError() \
	((int)D2NetOrdinal10024())
#endif

#ifndef D2NetClientPollConnect
#define D2NetClientPollConnect() \
	((int)D2NetOrdinal10025())
#endif

#ifndef D2NetServerSetMaxConnections
#define D2NetServerSetMaxConnections(dwCount) \
	D2NetOrdinal10026((DWORD)(dwCount))
#endif

#ifndef D2NetClientInitRaw
#define D2NetClientInitRaw D2NetOrdinal10000
#endif
#ifndef D2NetClientCloseRaw
#define D2NetClientCloseRaw D2NetOrdinal10001
#endif
#ifndef D2NetServerWaitRaw
#define D2NetServerWaitRaw D2NetOrdinal10002
#endif
#ifndef D2NetServerInitRaw
#define D2NetServerInitRaw D2NetOrdinal10003
#endif
#ifndef D2NetServerShutdownRaw
#define D2NetServerShutdownRaw D2NetOrdinal10004
#endif
#ifndef D2NetSendToServerRaw
#define D2NetSendToServerRaw D2NetOrdinal10005
#endif
#ifndef D2NetServerSendRaw
#define D2NetServerSendRaw D2NetOrdinal10006
#endif
#ifndef D2NetClientReceiveGameMessageRaw
#define D2NetClientReceiveGameMessageRaw D2NetOrdinal10007
#endif
#ifndef D2NetGetCltSysMsgRaw
#define D2NetGetCltSysMsgRaw D2NetOrdinal10008
#endif
#ifndef D2NetClientReceiveOtherQueueRaw
#define D2NetClientReceiveOtherQueueRaw D2NetOrdinal10009
#endif
#ifndef D2NetServerReceiveClientCommandRaw
#define D2NetServerReceiveClientCommandRaw D2NetOrdinal10010
#endif
#ifndef D2NetServerReceiveSystemMessageRaw
#define D2NetServerReceiveSystemMessageRaw D2NetOrdinal10011
#endif
#ifndef D2NetServerReceiveOtherMessageRaw
#define D2NetServerReceiveOtherMessageRaw D2NetOrdinal10012
#endif
#ifndef D2NetClientGetLocalAddressRaw
#define D2NetClientGetLocalAddressRaw D2NetOrdinal10013
#endif
#ifndef D2NetServerGetAddressRaw
#define D2NetServerGetAddressRaw D2NetOrdinal10014
#endif
#ifndef D2NetServerHackListRaw
#define D2NetServerHackListRaw D2NetOrdinal10015
#endif
#ifndef D2NetServerCloseRaw
#define D2NetServerCloseRaw D2NetOrdinal10016
#endif
#ifndef D2NetGetRemoteConnectionRaw
#define D2NetGetRemoteConnectionRaw D2NetOrdinal10017
#endif
#ifndef D2NetServerSetBlockCallbackRaw
#define D2NetServerSetBlockCallbackRaw D2NetOrdinal10018
#endif
#ifndef D2NetServerSetUnusedHookRaw
#define D2NetServerSetUnusedHookRaw D2NetOrdinal10019
#endif
#ifndef D2NetServerSetValueRaw
#define D2NetServerSetValueRaw D2NetOrdinal10020
#endif
#ifndef D2NetServerGetValueRaw
#define D2NetServerGetValueRaw D2NetOrdinal10021
#endif
#ifndef D2NetServerServiceRaw
#define D2NetServerServiceRaw D2NetOrdinal10022
#endif
#ifndef D2NetServerSetBlockingRaw
#define D2NetServerSetBlockingRaw D2NetOrdinal10023
#endif
#ifndef D2NetGetLastErrorRaw
#define D2NetGetLastErrorRaw D2NetOrdinal10024
#endif
#ifndef D2NetClientPollConnectRaw
#define D2NetClientPollConnectRaw D2NetOrdinal10025
#endif
#ifndef D2NetServerSetMaxConnectionsRaw
#define D2NetServerSetMaxConnectionsRaw D2NetOrdinal10026
#endif

#endif
