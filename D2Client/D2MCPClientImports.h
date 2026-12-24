#ifndef MATCHC_D2MCPCLIENT_IMPORTS_WRAPPERS_H
#define MATCHC_D2MCPCLIENT_IMPORTS_WRAPPERS_H

#include "D2MCPClient.imports.h"

#ifndef D2MCPConnect
#define D2MCPConnect(ptConnect) \
	((HANDLE)D2MCPClientOrdinal10000((DWORD)(ptConnect)))
#endif

#ifndef D2MCPClose
#define D2MCPClose() \
	D2MCPClientOrdinal10001()
#endif

#ifndef D2MCPIsConnected
#define D2MCPIsConnected() \
	((BOOL)D2MCPClientOrdinal10002())
#endif

#ifndef D2MCPPoll
#define D2MCPPoll() \
	((BOOL)D2MCPClientOrdinal10003())
#endif

#ifndef ToMCPSendCreateGame
#define ToMCPSendCreateGame(ptGame, wToken) \
	((BOOL)D2MCPClientOrdinal10004((DWORD)(ptGame), (DWORD)(wToken)))
#endif

#ifndef ToMCPSendJoinGame
#define ToMCPSendJoinGame(pszText1, pszText2, wToken) \
	((BOOL)D2MCPClientOrdinal10005((DWORD)(pszText1), (DWORD)(pszText2), (DWORD)(wToken)))
#endif

#ifndef ToMCPSendGameListQuery
#define ToMCPSendGameListQuery(ptQuery, wToken) \
	((BOOL)D2MCPClientOrdinal10006((DWORD)(ptQuery), (DWORD)(wToken)))
#endif

#ifndef ToMCPSendGameDetailsQuery
#define ToMCPSendGameDetailsQuery(pszText, wToken) \
	((BOOL)D2MCPClientOrdinal10007((DWORD)(pszText), (DWORD)(wToken)))
#endif

#ifndef ToMCPCreateCharacter
#define ToMCPCreateCharacter(pszName, dwClass, dwFlags) \
	((BOOL)D2MCPClientOrdinal10008((DWORD)(pszName), (DWORD)(dwClass), (DWORD)(dwFlags)))
#endif

#ifndef ToMCPSelectCharacter
#define ToMCPSelectCharacter(pszName) \
	((BOOL)D2MCPClientOrdinal10009((DWORD)(pszName)))
#endif

#ifndef D2MCPSetCallbackSecond
#define D2MCPSetCallbackSecond(pfn) \
	D2MCPClientOrdinal10010((DWORD)(pfn))
#endif

#ifndef D2MCPSetCallbackFirst
#define D2MCPSetCallbackFirst(pfn) \
	D2MCPClientOrdinal10011((DWORD)(pfn))
#endif

#ifndef D2MCPSetLadderCallback
#define D2MCPSetLadderCallback(pfn) \
	D2MCPClientOrdinal10012((DWORD)(pfn))
#endif

#ifndef ToMCPSendTextAndWordFirst
#define ToMCPSendTextAndWordFirst(pszText, wToken) \
	((BOOL)D2MCPClientOrdinal10013((DWORD)(pszText), (DWORD)(wToken)))
#endif

#ifndef ToMCPSendTextAndWordSecond
#define ToMCPSendTextAndWordSecond(pszText, wToken) \
	((BOOL)D2MCPClientOrdinal10014((DWORD)(pszText), (DWORD)(wToken)))
#endif

#ifndef D2MCPGetGameAddress
#define D2MCPGetGameAddress() \
	((char *)D2MCPClientOrdinal10015())
#endif

#ifndef D2MCPGetReplyToken
#define D2MCPGetReplyToken() \
	((WORD)D2MCPClientOrdinal10016())
#endif

#ifndef D2MCPGetGameId
#define D2MCPGetGameId() \
	D2MCPClientOrdinal10017()
#endif

#ifndef D2MCPGetGameToken
#define D2MCPGetGameToken() \
	D2MCPClientOrdinal10018()
#endif

#ifndef D2MCPGetGameInfo
#define D2MCPGetGameInfo() \
	((void *)D2MCPClientOrdinal10019())
#endif

#ifndef D2MCPClearGameInfo
#define D2MCPClearGameInfo() \
	D2MCPClientOrdinal10020()
#endif

#ifndef ToMCPSendDeleteCharacter
#define ToMCPSendDeleteCharacter(wToken) \
	((BOOL)D2MCPClientOrdinal10021((DWORD)(wToken)))
#endif

#ifndef ToMCPSendTwoTexts
#define ToMCPSendTwoTexts(pszText1, pszText2) \
	((BOOL)D2MCPClientOrdinal10022((DWORD)(pszText1), (DWORD)(pszText2)))
#endif

#ifndef ToMCPSendText
#define ToMCPSendText(pszText) \
	((BOOL)D2MCPClientOrdinal10023((DWORD)(pszText)))
#endif

#ifndef ToMCPSendBareFirst
#define ToMCPSendBareFirst() \
	((BOOL)((DWORD(__cdecl *)(void))D2MCPClientOrdinal10024)())
#endif

#ifndef ToMCPSendBareSecond
#define ToMCPSendBareSecond() \
	((BOOL)((DWORD(__cdecl *)(void))D2MCPClientOrdinal10025)())
#endif

#ifndef ToMCPSendBareThird
#define ToMCPSendBareThird() \
	((BOOL)((DWORD(__cdecl *)(void))D2MCPClientOrdinal10026)())
#endif

#ifndef ToMCPSendLadder
#define ToMCPSendLadder(bValue) \
	((BOOL)D2MCPClientOrdinal10027((DWORD)(bValue)))
#endif

#ifndef D2MCPSetCreateCharacterReply
#define D2MCPSetCreateCharacterReply(f) \
	D2MCPClientOrdinal10028((DWORD)(f))
#endif

#ifndef D2MCPGetCreateCharacterReply
#define D2MCPGetCreateCharacterReply() \
	((BOOL)D2MCPClientOrdinal10029())
#endif

#ifndef D2MCPSetSelectCharacterReply
#define D2MCPSetSelectCharacterReply(f) \
	D2MCPClientOrdinal10030((DWORD)(f))
#endif

#ifndef D2MCPGetSelectCharacterReply
#define D2MCPGetSelectCharacterReply() \
	((BOOL)D2MCPClientOrdinal10031())
#endif

#ifndef D2MCPSetDeleteCharacterReply
#define D2MCPSetDeleteCharacterReply(f) \
	D2MCPClientOrdinal10032((DWORD)(f))
#endif

#ifndef D2MCPGetDeleteCharacterReply
#define D2MCPGetDeleteCharacterReply() \
	((BOOL)D2MCPClientOrdinal10033())
#endif

#ifndef D2MCPSetStatusReplyFirst
#define D2MCPSetStatusReplyFirst(f) \
	D2MCPClientOrdinal10034((DWORD)(f))
#endif

#ifndef D2MCPGetStatusReplyFirst
#define D2MCPGetStatusReplyFirst() \
	((BOOL)D2MCPClientOrdinal10035())
#endif

#ifndef D2MCPSetStatusReplySecond
#define D2MCPSetStatusReplySecond(f) \
	D2MCPClientOrdinal10036((DWORD)(f))
#endif

#ifndef D2MCPGetStatusReplySecond
#define D2MCPGetStatusReplySecond() \
	((BOOL)D2MCPClientOrdinal10037())
#endif

#ifndef D2MCPGetTextPair
#define D2MCPGetTextPair(pszText1, pszText2) \
	D2MCPClientOrdinal10038((DWORD)(pszText1), (DWORD)(pszText2))
#endif

#ifndef D2MCPSetTextPair
#define D2MCPSetTextPair(dwValue, pszText1, pszText2) \
	D2MCPClientOrdinal10039((DWORD)(dwValue), (DWORD)(pszText1), (DWORD)(pszText2))
#endif

#ifndef D2MCPGetStatusReplyThird
#define D2MCPGetStatusReplyThird() \
	((BOOL)D2MCPClientOrdinal10040())
#endif

#ifndef D2MCPSetStatusReplyThird
#define D2MCPSetStatusReplyThird(f) \
	D2MCPClientOrdinal10041((DWORD)(f))
#endif

#ifndef D2MCPGetStatusReplyFourth
#define D2MCPGetStatusReplyFourth() \
	((BOOL)D2MCPClientOrdinal10042())
#endif

#ifndef D2MCPSetStatusReplyFourth
#define D2MCPSetStatusReplyFourth(f) \
	D2MCPClientOrdinal10043((DWORD)(f))
#endif

#ifndef D2MCPGetAddressReply
#define D2MCPGetAddressReply() \
	((BOOL)D2MCPClientOrdinal10044())
#endif

#ifndef D2MCPSetAddressReply
#define D2MCPSetAddressReply(f) \
	D2MCPClientOrdinal10045((DWORD)(f))
#endif

#ifndef D2MCPGetStatus
#define D2MCPGetStatus() \
	D2MCPClientOrdinal10046()
#endif

#ifndef D2MCPSetStatus
#define D2MCPSetStatus(dwStatus) \
	D2MCPClientOrdinal10047((DWORD)(dwStatus))
#endif

#ifndef D2MCPSetNewsCallback
#define D2MCPSetNewsCallback(pfn) \
	D2MCPClientOrdinal10048((DWORD)(pfn))
#endif

#ifndef ToMCPSendNewsRequest
#define ToMCPSendNewsRequest() \
	((BOOL)((DWORD(__cdecl *)(void))D2MCPClientOrdinal10049)())
#endif

#ifndef D2MCPConnectRaw
#define D2MCPConnectRaw D2MCPClientOrdinal10000
#endif
#ifndef D2MCPCloseRaw
#define D2MCPCloseRaw D2MCPClientOrdinal10001
#endif
#ifndef D2MCPIsConnectedRaw
#define D2MCPIsConnectedRaw D2MCPClientOrdinal10002
#endif
#ifndef D2MCPPollRaw
#define D2MCPPollRaw D2MCPClientOrdinal10003
#endif
#ifndef ToMCPSendCreateGameRaw
#define ToMCPSendCreateGameRaw D2MCPClientOrdinal10004
#endif
#ifndef ToMCPSendJoinGameRaw
#define ToMCPSendJoinGameRaw D2MCPClientOrdinal10005
#endif
#ifndef ToMCPSendGameListQueryRaw
#define ToMCPSendGameListQueryRaw D2MCPClientOrdinal10006
#endif
#ifndef ToMCPSendGameDetailsQueryRaw
#define ToMCPSendGameDetailsQueryRaw D2MCPClientOrdinal10007
#endif
#ifndef ToMCPCreateCharacterRaw
#define ToMCPCreateCharacterRaw D2MCPClientOrdinal10008
#endif
#ifndef ToMCPSelectCharacterRaw
#define ToMCPSelectCharacterRaw D2MCPClientOrdinal10009
#endif
#ifndef D2MCPSetCallbackSecondRaw
#define D2MCPSetCallbackSecondRaw D2MCPClientOrdinal10010
#endif
#ifndef D2MCPSetCallbackFirstRaw
#define D2MCPSetCallbackFirstRaw D2MCPClientOrdinal10011
#endif
#ifndef D2MCPSetLadderCallbackRaw
#define D2MCPSetLadderCallbackRaw D2MCPClientOrdinal10012
#endif
#ifndef ToMCPSendTextAndWordFirstRaw
#define ToMCPSendTextAndWordFirstRaw D2MCPClientOrdinal10013
#endif
#ifndef ToMCPSendTextAndWordSecondRaw
#define ToMCPSendTextAndWordSecondRaw D2MCPClientOrdinal10014
#endif
#ifndef D2MCPGetGameAddressRaw
#define D2MCPGetGameAddressRaw D2MCPClientOrdinal10015
#endif
#ifndef D2MCPGetReplyTokenRaw
#define D2MCPGetReplyTokenRaw D2MCPClientOrdinal10016
#endif
#ifndef D2MCPGetGameIdRaw
#define D2MCPGetGameIdRaw D2MCPClientOrdinal10017
#endif
#ifndef D2MCPGetGameTokenRaw
#define D2MCPGetGameTokenRaw D2MCPClientOrdinal10018
#endif
#ifndef D2MCPGetGameInfoRaw
#define D2MCPGetGameInfoRaw D2MCPClientOrdinal10019
#endif
#ifndef D2MCPClearGameInfoRaw
#define D2MCPClearGameInfoRaw D2MCPClientOrdinal10020
#endif
#ifndef ToMCPSendDeleteCharacterRaw
#define ToMCPSendDeleteCharacterRaw D2MCPClientOrdinal10021
#endif
#ifndef ToMCPSendTwoTextsRaw
#define ToMCPSendTwoTextsRaw D2MCPClientOrdinal10022
#endif
#ifndef ToMCPSendTextRaw
#define ToMCPSendTextRaw D2MCPClientOrdinal10023
#endif
#ifndef ToMCPSendBareFirstRaw
#define ToMCPSendBareFirstRaw D2MCPClientOrdinal10024
#endif
#ifndef ToMCPSendBareSecondRaw
#define ToMCPSendBareSecondRaw D2MCPClientOrdinal10025
#endif
#ifndef ToMCPSendBareThirdRaw
#define ToMCPSendBareThirdRaw D2MCPClientOrdinal10026
#endif
#ifndef ToMCPSendLadderRaw
#define ToMCPSendLadderRaw D2MCPClientOrdinal10027
#endif
#ifndef D2MCPSetCreateCharacterReplyRaw
#define D2MCPSetCreateCharacterReplyRaw D2MCPClientOrdinal10028
#endif
#ifndef D2MCPGetCreateCharacterReplyRaw
#define D2MCPGetCreateCharacterReplyRaw D2MCPClientOrdinal10029
#endif
#ifndef D2MCPSetSelectCharacterReplyRaw
#define D2MCPSetSelectCharacterReplyRaw D2MCPClientOrdinal10030
#endif
#ifndef D2MCPGetSelectCharacterReplyRaw
#define D2MCPGetSelectCharacterReplyRaw D2MCPClientOrdinal10031
#endif
#ifndef D2MCPSetDeleteCharacterReplyRaw
#define D2MCPSetDeleteCharacterReplyRaw D2MCPClientOrdinal10032
#endif
#ifndef D2MCPGetDeleteCharacterReplyRaw
#define D2MCPGetDeleteCharacterReplyRaw D2MCPClientOrdinal10033
#endif
#ifndef D2MCPSetStatusReplyFirstRaw
#define D2MCPSetStatusReplyFirstRaw D2MCPClientOrdinal10034
#endif
#ifndef D2MCPGetStatusReplyFirstRaw
#define D2MCPGetStatusReplyFirstRaw D2MCPClientOrdinal10035
#endif
#ifndef D2MCPSetStatusReplySecondRaw
#define D2MCPSetStatusReplySecondRaw D2MCPClientOrdinal10036
#endif
#ifndef D2MCPGetStatusReplySecondRaw
#define D2MCPGetStatusReplySecondRaw D2MCPClientOrdinal10037
#endif
#ifndef D2MCPGetTextPairRaw
#define D2MCPGetTextPairRaw D2MCPClientOrdinal10038
#endif
#ifndef D2MCPSetTextPairRaw
#define D2MCPSetTextPairRaw D2MCPClientOrdinal10039
#endif
#ifndef D2MCPGetStatusReplyThirdRaw
#define D2MCPGetStatusReplyThirdRaw D2MCPClientOrdinal10040
#endif
#ifndef D2MCPSetStatusReplyThirdRaw
#define D2MCPSetStatusReplyThirdRaw D2MCPClientOrdinal10041
#endif
#ifndef D2MCPGetStatusReplyFourthRaw
#define D2MCPGetStatusReplyFourthRaw D2MCPClientOrdinal10042
#endif
#ifndef D2MCPSetStatusReplyFourthRaw
#define D2MCPSetStatusReplyFourthRaw D2MCPClientOrdinal10043
#endif
#ifndef D2MCPGetAddressReplyRaw
#define D2MCPGetAddressReplyRaw D2MCPClientOrdinal10044
#endif
#ifndef D2MCPSetAddressReplyRaw
#define D2MCPSetAddressReplyRaw D2MCPClientOrdinal10045
#endif
#ifndef D2MCPGetStatusRaw
#define D2MCPGetStatusRaw D2MCPClientOrdinal10046
#endif
#ifndef D2MCPSetStatusRaw
#define D2MCPSetStatusRaw D2MCPClientOrdinal10047
#endif
#ifndef D2MCPSetNewsCallbackRaw
#define D2MCPSetNewsCallbackRaw D2MCPClientOrdinal10048
#endif
#ifndef ToMCPSendNewsRequestRaw
#define ToMCPSendNewsRequestRaw D2MCPClientOrdinal10049
#endif

#endif
