#ifndef D2MCPCLIENT_IMPORTS_H
#define D2MCPCLIENT_IMPORTS_H

/* The functions D2MCPClient.dll exports, in the order of its ordinals; the types are the exporter's (D2MCPClient/), the names mostly ours */
#include <windows.h>

struct D2MCPCONNECT;
struct D2MCPGAMECREATE;
struct D2MCPGAMEINFO;
struct D2MCPGAMEQUERY;

typedef void(__fastcall *D2MCPLADDERCALLBACK)(int nType, int nCount, int nSize, BYTE bId, BYTE *pbEntries);
typedef void(__fastcall *D2MCPLADDERDONECALLBACK)(void);
typedef void(__fastcall *D2MCPNEWSCALLBACK)(DWORD dwType, DWORD dwLength, BYTE *pbData);
typedef void(__fastcall *D2MCPWORDCALLBACK)(WORD wValue, BYTE *pbData);

HANDLE __stdcall D2MCPConnect(D2MCPCONNECT *ptConnect);
void __stdcall D2MCPClose(void);
BOOL __cdecl D2MCPIsConnected(void);
BOOL __cdecl D2MCPPoll(void);
BOOL __fastcall ToMCPSendCreateGame(D2MCPGAMECREATE *ptGame, WORD wToken);
BOOL __fastcall ToMCPSendJoinGame(const char *pszText1, const char *pszText2, WORD wToken);
BOOL __fastcall ToMCPSendGameListQuery(D2MCPGAMEQUERY *ptQuery, WORD wToken);
BOOL __fastcall ToMCPSendGameDetailsQuery(const char *pszText, WORD wToken);
BOOL __stdcall ToMCPCreateCharacter(const char *pszName, DWORD dwClass, WORD wFlags);
BOOL __stdcall ToMCPSelectCharacter(const char *pszName);
void __fastcall D2MCPSetCallbackSecond(D2MCPWORDCALLBACK pfn);
void __fastcall D2MCPSetCallbackFirst(D2MCPWORDCALLBACK pfn);
void __fastcall D2MCPSetLadderCallback(D2MCPLADDERCALLBACK pfn, D2MCPLADDERDONECALLBACK pfnDone);
BOOL __fastcall ToMCPSendTextAndWordFirst(const char *pszText, WORD wToken);
BOOL __fastcall ToMCPSendTextAndWordSecond(const char *pszText, WORD wToken);
char *__cdecl D2MCPGetGameAddress(void);
WORD __cdecl D2MCPGetReplyToken(void);
DWORD __cdecl D2MCPGetGameId(void);
DWORD __cdecl D2MCPGetGameToken(void);
D2MCPGAMEINFO *__cdecl D2MCPGetGameInfo(void);
void __cdecl D2MCPClearGameInfo(void);
BOOL __fastcall ToMCPSendDeleteCharacter(const char *pszName, WORD wToken);
BOOL __fastcall ToMCPSendTwoTexts(const char *pszText1, const char *pszText2);
BOOL __fastcall ToMCPSendText(const char *pszText);
BOOL __cdecl ToMCPSendBareFirst(void);
BOOL __cdecl ToMCPSendBareSecond(void);
BOOL __cdecl ToMCPSendBareThird(void);
BOOL __fastcall ToMCPSendLadder(BYTE bValue, WORD wValue);
void __stdcall D2MCPSetCreateCharacterReply(BOOL f);
BOOL __cdecl D2MCPGetCreateCharacterReply(void);
void __stdcall D2MCPSetSelectCharacterReply(BOOL f);
BOOL __cdecl D2MCPGetSelectCharacterReply(void);
void __stdcall D2MCPSetDeleteCharacterReply(BOOL f);
BOOL __cdecl D2MCPGetDeleteCharacterReply(void);
void __stdcall D2MCPSetStatusReplyFirst(BOOL f);
BOOL __cdecl D2MCPGetStatusReplyFirst(void);
void __stdcall D2MCPSetStatusReplySecond(BOOL f);
BOOL __cdecl D2MCPGetStatusReplySecond(void);
DWORD __stdcall D2MCPGetTextPair(char *pszText1, char *pszText2);
void __stdcall D2MCPSetTextPair(DWORD dwValue, const char *pszText1, const char *pszText2);
BOOL __cdecl D2MCPGetStatusReplyThird(void);
void __stdcall D2MCPSetStatusReplyThird(BOOL f);
BOOL __cdecl D2MCPGetStatusReplyFourth(void);
void __stdcall D2MCPSetStatusReplyFourth(BOOL f);
BOOL __cdecl D2MCPGetAddressReply(void);
void __stdcall D2MCPSetAddressReply(BOOL f);
DWORD __cdecl D2MCPGetStatus(void);
void __stdcall D2MCPSetStatus(DWORD dwStatus);
void __fastcall D2MCPSetNewsCallback(D2MCPNEWSCALLBACK pfn);
BOOL __cdecl ToMCPSendNewsRequest(void);
DWORD __cdecl D2MCPGetQueuePosition(void);
void __stdcall D2MCPSetQueuePosition(DWORD dwPosition);
BOOL __cdecl D2MCPGetQueueReply(void);
void __stdcall D2MCPSetQueueReply(BOOL f);
BOOL __cdecl ToMCPSendQueueCancel(void);
HANDLE __cdecl D2MCPGetThread(void);
BOOL __cdecl ToMCPSendCharacterDataRequest(void);
BYTE *__cdecl D2MCPGetLastCharacterData(void);
void __stdcall D2MCPSetLastCharacterData(BYTE *pbMsg, DWORD dwLength);
BOOL __fastcall ToMCPSendTextAndDword(const char *pszText, DWORD dwValue, DWORD dwValue2);
void __stdcall D2MCPSetUpgradeCharacterReply(BOOL f);
BOOL __cdecl D2MCPGetUpgradeCharacterReply(void);
BOOL __fastcall ToMCPSendUpgradeCharacter(const char *pszName);

#endif
