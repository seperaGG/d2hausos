#ifndef MATCH_D2MULTI_IMPORTS_H
#define MATCH_D2MULTI_IMPORTS_H

#include <windows.h>
#include "FogImports.h"
#include "StormImports.h"

extern "C" __declspec(dllimport) DWORD gdwInvBitMasks[];

extern "C" DWORD __stdcall D2CMPOrdinal10024(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
#define D2CMPCelFileLoadSerialized(pFile, ppFile, dwUnused3, dwUnused4, nSpecVersion, dwUnused6) \
	D2CMPOrdinal10024((DWORD)(pFile), (DWORD)(ppFile), (DWORD)(dwUnused3), (DWORD)(dwUnused4), (DWORD)(nSpecVersion), (DWORD)(dwUnused6))

extern "C" DWORD __fastcall D2LangOrdinal10001(void);
extern "C" DWORD __stdcall D2LangOrdinal10012(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall D2LangOrdinal10004(WORD);
extern "C" DWORD __fastcall D2LangOrdinal10000(DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10017(DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10033(DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10037(DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10039(DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10042(DWORD, DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10043(DWORD, DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10044(DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10049(DWORD, DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10051(DWORD, DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10053(DWORD, DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10055(DWORD, DWORD);
extern "C" __declspec(dllimport) DWORD __fastcall D2LangOrdinal10059(DWORD, DWORD, DWORD);
extern "C" DWORD __cdecl D2MCPClientOrdinal10020(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10015(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10017(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10019(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10018(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10016(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10046(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10002(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10003(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10050(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10052(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10054(...);
extern "C" void __stdcall D2MCPClientOrdinal10053(BOOL);
extern "C" DWORD __stdcall D2MCPClientOrdinal10000(DWORD);
extern "C" DWORD __cdecl D2MCPClientOrdinal10001(...);
extern "C" DWORD __stdcall D2MCPClientOrdinal10009(DWORD);
extern "C" void __stdcall D2MCPClientOrdinal10030(DWORD);
extern "C" DWORD __cdecl D2MCPClientOrdinal10031(...);
extern "C" DWORD __cdecl D2MCPClientOrdinal10055(...);
extern "C" DWORD __fastcall D2MCPClientOrdinal10012(DWORD, DWORD);
extern "C" DWORD __fastcall D2MCPClientOrdinal10048(DWORD);
extern "C" DWORD __fastcall D2MCPClientOrdinal10004(DWORD, WORD);
extern "C" DWORD __fastcall D2MCPClientOrdinal10007(DWORD, WORD);
extern "C" DWORD __fastcall D2MCPClientOrdinal10006(DWORD, WORD);
extern "C" DWORD __fastcall D2MCPClientOrdinal10005(DWORD, DWORD, WORD);
extern "C" DWORD __fastcall D2MCPClientOrdinal10027(BYTE, WORD);
extern "C" DWORD __fastcall D2MCPClientOrdinal10059(const char *, DWORD);
extern "C" DWORD __fastcall D2MCPClientOrdinal10049(DWORD);
extern "C" DWORD __fastcall D2soundOrdinal10036(void);
extern "C" DWORD __fastcall D2soundOrdinal10038(DWORD);
extern "C" DWORD __fastcall D2soundOrdinal10037(void);
extern "C" DWORD __fastcall D2soundOrdinal10069(void);
extern "C" DWORD __fastcall D2soundOrdinal10034(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10037(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10034(void);
extern "C" DWORD __fastcall D2WinOrdinal10035(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10100(int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10102(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10107(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10103(struct D2WINCONTROL *, BOOL);
extern "C" DWORD __fastcall D2WinOrdinal10179(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10173(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10175(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10020(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10009(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10021(DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10026(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10023(struct D2WINCONTROL *, BOOL);
extern "C" DWORD __fastcall D2WinOrdinal10043(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10012(void);
extern "C" struct D2WINCONTROL *__stdcall D2WinOrdinal10013(struct D2WIN_STRUCT *);
extern "C" DWORD __cdecl D2WinOrdinal10011(...);
extern "C" DWORD __stdcall D2WinOrdinal10137(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10135(DWORD, DWORD);
extern "C" DWORD __cdecl D2WinOrdinal10139(...);
extern "C" DWORD __stdcall D2WinOrdinal10148(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10162(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10153(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10154(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10138(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10142(DWORD, BYTE);
extern "C" DWORD __stdcall D2WinOrdinal10151(DWORD, BYTE, BYTE, BYTE);
extern "C" DWORD __stdcall D2WinOrdinal10149(DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10144(DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10152(DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10147(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10145(DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10146(DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10014(void *);
extern "C" DWORD __fastcall D2WinOrdinal10072(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10073(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10068(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10067(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10076(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10071(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10070(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10075(DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10079(DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10005(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10163(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10006(void);
extern "C" DWORD __stdcall D2WinOrdinal10003(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10004(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10007(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10027(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10029(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10008(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10094(DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10092(DWORD, DWORD, BYTE);
extern "C" DWORD __fastcall D2WinOrdinal10042(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10047(DWORD, DWORD, DWORD, BYTE);
extern "C" DWORD __fastcall D2WinOrdinal10053(DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall D2WinOrdinal10054(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10041(DWORD, DWORD);
extern "C" BOOL __fastcall D2WinOrdinal10040(struct D2WINCONTROL *, const WORD *);
extern "C" DWORD __fastcall D2WinOrdinal10057(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10048(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10051(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10044(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10045(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10050(DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10056(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10055(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10058(DWORD, DWORD, DWORD);
extern "C" BYTE __fastcall D2WinOrdinal10052(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10046(DWORD, DWORD);
extern "C" DWORD __fastcall D2WinOrdinal10049(DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10063(DWORD);
extern "C" DWORD __fastcall FogOrdinal10013(DWORD);
extern "C" DWORD __fastcall FogOrdinal10082(DWORD);
extern "C" DWORD __fastcall FogOrdinal10080(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10081(DWORD);
extern "C" DWORD __fastcall FogOrdinal10012(void);
extern "C" DWORD __fastcall FogOrdinal10084(DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __stdcall FogOrdinal10108(DWORD);
extern "C" DWORD __stdcall StormOrdinal494(DWORD, DWORD);
extern "C" DWORD __stdcall StormOrdinal426(DWORD, DWORD, DWORD, DWORD);

#define StrDeleteTable() \
	D2LangOrdinal10001()
#define StrGetUseLanguage() \
	((int)D2LangOrdinal10007())
#define StrFormatUInt64SuffixRaw D2LangOrdinal10012
#define StrGetStringByIndex(wStringId) \
	((void *)D2LangOrdinal10004((WORD)(wStringId)))
#define StrNewTable(hArchive, pszLanguage) \
	((BOOL)D2LangOrdinal10000((DWORD)(hArchive), (DWORD)(pszLanguage)))
#define StrNewTableRaw D2LangOrdinal10000
#define D2LangUnicodeDefaultConstructorClosure(ptThis) \
	D2LangOrdinal10017((DWORD)(ptThis))
#define D2LangUnicodeDefaultConstructorClosureRaw D2LangOrdinal10017
#define D2LangUnicodestrcat(pszDst, pszSrc) \
	((void *)Unicode::strcat((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc)))
#define D2LangUnicodestrcpy(pszDst, pszSrc) \
	((void *)Unicode::strcpy((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc)))
#define D2LangUnicodestrlen(pszStr) \
	((int)Unicode::strlen((const Unicode *)(DWORD)(pszStr)))
#define D2LangUnicodestrncpy(pszDst, pszSrc, nCount) \
	((void *)Unicode::strncpy((Unicode *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc), (int)(nCount)))
#define D2LangUnicodestrnicmp(pszStr1, pszStr2, nCount) \
	((int)D2LangOrdinal10043((DWORD)(pszStr1), (DWORD)(pszStr2), (DWORD)(nCount)))
#define D2LangUnicodestrstr(pszStr, pszSub) \
	((void *)D2LangOrdinal10044((DWORD)(pszStr), (DWORD)(pszSub)))
#define D2LangUnicodetoUnicode(pszDst, pszSrc, nCount) \
	((void *)Unicode::toUnicode((Unicode *)(DWORD)(pszDst), (const char *)(DWORD)(pszSrc), (int)(nCount)))
#define D2LangUnicodetoUtf(pszDst, pszSrc, nCount) \
	((char *)Unicode::toUtf((char *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc), (int)(nCount)))
#define D2LangUnicodeunicode2Win(pszDst, pszSrc, nCount) \
	((char *)Unicode::unicode2Win((char *)(DWORD)(pszDst), (const Unicode *)(DWORD)(pszSrc), (int)(nCount)))
#define D2LangUnicodeunicodenwidth(pszSrc, nBytes) \
	((unsigned int)D2LangOrdinal10055((DWORD)(pszSrc), (DWORD)(nBytes)))
#define D2LangUnicodewin2Unicode(pszDst, pszSrc, nCount) \
	((void *)Unicode::win2Unicode((Unicode *)(DWORD)(pszDst), (const char *)(DWORD)(pszSrc), (int)(nCount)))
#define D2MCPClearGameInfo() \
	D2MCPClientOrdinal10020()
#define D2MCPGetGameAddress() \
	((char *)D2MCPClientOrdinal10015())
#define D2MCPGetGameId() \
	D2MCPClientOrdinal10017()
#define D2MCPGetGameInfo() \
	((void *)D2MCPClientOrdinal10019())
#define D2MCPGetGameToken() \
	D2MCPClientOrdinal10018()
#define D2MCPGetReplyToken() \
	((WORD)D2MCPClientOrdinal10016())
#define D2MCPGetStatus() \
	D2MCPClientOrdinal10046()
#define D2MCPIsConnected() \
	((BOOL)D2MCPClientOrdinal10002())
#define D2MCPPoll() \
	((BOOL)D2MCPClientOrdinal10003())
#define D2MCPGetQueuePosition() \
	D2MCPClientOrdinal10050()
#define D2MCPGetQueueReply() \
	((BOOL)D2MCPClientOrdinal10052())
#define D2MCPSetQueueReply(fReply) \
	D2MCPClientOrdinal10053((BOOL)(fReply))
#define ToMCPSendQueueCancel() \
	((BOOL)D2MCPClientOrdinal10054())
#define D2MCPConnect(ptConnect) \
	((HANDLE)D2MCPClientOrdinal10000((DWORD)(ptConnect)))
#define D2MCPClose() \
	D2MCPClientOrdinal10001()
#define ToMCPSelectCharacter(pszName) \
	((BOOL)D2MCPClientOrdinal10009((DWORD)(pszName)))
#define D2MCPSetSelectCharacterReply(f) \
	D2MCPClientOrdinal10030((DWORD)(f))
#define D2MCPGetSelectCharacterReply() \
	((BOOL)D2MCPClientOrdinal10031())
#define D2MCPGetThread() \
	((HANDLE)D2MCPClientOrdinal10055())
#define D2MCPSetLadderCallback(pfn, pfnDone) \
	D2MCPClientOrdinal10012((DWORD)(pfn), (DWORD)(pfnDone))
#define D2MCPSetNewsCallback(pfn) \
	D2MCPClientOrdinal10048((DWORD)(pfn))
#define ToMCPSendCreateGame(ptGame, wToken) \
	((BOOL)D2MCPClientOrdinal10004((DWORD)(ptGame), (WORD)(wToken)))
#define ToMCPSendGameDetailsQuery(pszText, wToken) \
	((BOOL)D2MCPClientOrdinal10007((DWORD)(pszText), (DWORD)(wToken)))
#define ToMCPSendGameListQuery(ptQuery, wToken) \
	((BOOL)D2MCPClientOrdinal10006((DWORD)(ptQuery), (WORD)(wToken)))
#define ToMCPSendJoinGame(pszText1, pszText2, wToken) \
	((BOOL)D2MCPClientOrdinal10005((DWORD)(pszText1), (DWORD)(pszText2), (WORD)(wToken)))
#define ToMCPSendLadder(bValue, wStart) \
	((BOOL)D2MCPClientOrdinal10027((BYTE)(bValue), (WORD)(wStart)))
#define ToMCPSendTextAndDword(pszText, dwValue) \
	((BOOL)D2MCPClientOrdinal10059((pszText), (DWORD)(dwValue)))
#define ToMCPSendNewsRequestRaw D2MCPClientOrdinal10049
#define D2SoundFastInit() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10036)()
#define D2SoundFastLoad(pszFile) \
	D2soundOrdinal10038((DWORD)(pszFile))
#define D2SoundFastShutdown() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10037)()
#define D2SoundGetOptionsMusic() \
	((DWORD(__fastcall *)(void))D2soundOrdinal10069)()
#define D2SoundSmpMusicSetState(dwState) \
	D2soundOrdinal10034((DWORD)(dwState))
#define D2WinArchiveFreeCel(hCelFile) \
	D2WinOrdinal10037((DWORD)(hCelFile))
#define D2WinArchiveGetArchive() \
	D2WinOrdinal10034()
#define D2WinArchiveLoadCel(pszName, eType) \
	D2WinOrdinal10035((DWORD)(pszName), (DWORD)(eType))
#define D2WinButtonCreate(nX, nY, nWidth, nHeight, hCelFile, pfnCallback, dwKey, nFirstCel, dwButtonFlags,   \
	dwStringId, pfnHover)                                                                                    \
	((void *)D2WinOrdinal10100((int)(nX), (int)(nY), (int)(nWidth), (int)(nHeight),                          \
		(DWORD)(hCelFile), (DWORD)(pfnCallback), (DWORD)(dwKey), (DWORD)(nFirstCel), (DWORD)(dwButtonFlags), \
		(DWORD)(dwStringId), (DWORD)(pfnHover)))
#define D2WinButtonIsPressed(ptBtnData) \
	((BOOL)D2WinOrdinal10102((DWORD)(ptBtnData)))
#define D2WinButtonSetFirstCel(ptBtnData, nFirstCel) \
	D2WinOrdinal10107((DWORD)(ptBtnData), (DWORD)(nFirstCel))
#define D2WinButtonSetPressed(ptBtnData, fPressed) \
	D2WinOrdinal10103(ptBtnData, fPressed)
#define D2WinChildGetEnabled(ptChild) \
	D2WinOrdinal10020((DWORD)(ptChild))
#define D2WinChildSetCelFile(ptChild, hCelFile) \
	((BOOL)D2WinOrdinal10009((DWORD)(ptChild), (DWORD)(hCelFile)))
#define D2WinChildSetEnabled(ptChild, fEnabled) \
	D2WinOrdinal10021((DWORD)(ptChild), (DWORD)(fEnabled))
#define D2WinChildSetOnTop(ptChild, fOnTop) \
	D2WinOrdinal10026((DWORD)(ptChild), (DWORD)(fOnTop))
#define D2WinChildSetVisible(ptChild, fVisible) \
	D2WinOrdinal10023(ptChild, fVisible)
#define D2WinClearTextBox(hChild) \
	((BOOL)D2WinOrdinal10043((DWORD)(hChild)))
#define D2WinCloseParent() \
	((BOOL)D2WinOrdinal10012())
#define D2WinCreateChild(ptWindow) \
	D2WinOrdinal10013(ptWindow)
#define D2WinCreateParent() \
	((BOOL)D2WinOrdinal10011())
#define D2CompCreate(eClass, eMode, pbCodes, pbColors) \
	((void *)D2WinOrdinal10137((DWORD)(eClass), (DWORD)(eMode), (DWORD)(pbCodes), (DWORD)(pbColors)))
#define D2CompFree(hCompositeUnit, fFreeUnit) \
	D2WinOrdinal10135((DWORD)(hCompositeUnit), (DWORD)(fFreeUnit))
#define D2CompFreeAll() \
	D2WinOrdinal10139()
#define D2CompGetFlags(hCompositeUnit) \
	D2WinOrdinal10148((DWORD)(hCompositeUnit))
#define D2CompGetFrames(ptUnit) \
	((int)D2WinOrdinal10162((DWORD)(ptUnit)))
#define D2CompGetTitle(eClass, nRank) \
	((const char *)((DWORD(__stdcall *)(DWORD, DWORD))D2WinOrdinal10153)((DWORD)(eClass), (DWORD)(nRank)))
#define D2CompGetTitleOf(eClass, nNumber, fHigher) \
	((const char *)D2WinOrdinal10154((DWORD)(eClass), (DWORD)(nNumber), (DWORD)(fHigher)))
#define D2CompReset(ptUnit, eClass, eMode, pbCodes, pbColors)                               \
	((BOOL)D2WinOrdinal10138((DWORD)(ptUnit), (DWORD)(eClass), (DWORD)(eMode), (DWORD)(pbCodes), \
		(DWORD)(pbColors)))
#define D2CompSetDirection(ptUnit, bDirection) \
	D2WinOrdinal10142((DWORD)(ptUnit), (DWORD)(bDirection))
#define D2CompSetEmblem(hCompositeUnit, bIcon, bColorA, bColorB) \
	D2WinOrdinal10151((DWORD)(hCompositeUnit), (DWORD)(bIcon), (DWORD)(bColorA), (DWORD)(bColorB))
#define D2CompSetFlags(hCompositeUnit, dwFlags) \
	D2WinOrdinal10149((DWORD)(hCompositeUnit), (DWORD)(dwFlags))
#define D2CompSetFrame(ptUnit, nFrame) \
	D2WinOrdinal10144((DWORD)(ptUnit), (DWORD)(nFrame))
#define D2CompSetMarkerCels(hSquelchCelFile, hSelectedCelFile) \
	((int)D2WinOrdinal10152((DWORD)(hSquelchCelFile), (DWORD)(hSelectedCelFile)))
#define D2CompSetUserData(hCompositeUnit, pwszAccount, pwszCharacter, pwszBraced, pwszRealm, nLevel, \
	dwProduct)                                                                                            \
	D2WinOrdinal10147((DWORD)(hCompositeUnit), (DWORD)(pwszAccount), (DWORD)(pwszCharacter),              \
		(DWORD)(pwszBraced), (DWORD)(pwszRealm), (DWORD)(nLevel), (DWORD)(dwProduct))
#define D2CompSetX(ptUnit, nX) \
	D2WinOrdinal10145((DWORD)(ptUnit), (DWORD)(nX))
#define D2CompSetY(ptUnit, nY) \
	D2WinOrdinal10146((DWORD)(ptUnit), (DWORD)(nY))
#define D2WinDestroyChild(pptChild) \
	D2WinOrdinal10014(pptChild)
#define D2WinEditBoxGetString(hChild) \
	((WORD *)D2WinOrdinal10072((DWORD)(hChild)))
#define D2WinEditBoxNumericCallbackRaw D2WinOrdinal10073
#define D2WinEditBoxSetKeyPostProc(hChild, pfnKeyPostProc) \
	D2WinOrdinal10068((DWORD)(hChild), (DWORD)(pfnKeyPostProc))
#define D2WinEditBoxSetKeyProc(hChild, pfnKeyProc) \
	D2WinOrdinal10067((DWORD)(hChild), (DWORD)(pfnKeyProc))
#define D2WinEditBoxSetMaxLength(hChild, nMaxLength) \
	D2WinOrdinal10076((DWORD)(hChild), (DWORD)(nMaxLength))
#define D2WinEditBoxSetStringUTF(hChild, pszText) \
	((BOOL)D2WinOrdinal10071((DWORD)(hChild), (DWORD)(pszText)))
#define D2WinEditBoxSetStringUnicode(hChild, pwszText) \
	((BOOL)D2WinOrdinal10070((DWORD)(hChild), (DWORD)(pwszText)))
#define D2WinEditBoxSetTabNext(hChild, hNext) \
	D2WinOrdinal10075((DWORD)(hChild), (DWORD)(hNext))
#define D2WinImageSetCelFile(ptImageData, hCelFile, ptHotSpots) \
	((BOOL)D2WinOrdinal10079((DWORD)(ptImageData), (DWORD)(hCelFile), (DWORD)(ptHotSpots)))
#define D2WinLoop(pfnPass) \
	D2WinOrdinal10005((DWORD)(pfnPass))
#define D2WinMouseInRect(ptRect) \
	((BOOL)D2WinOrdinal10163((DWORD)(ptRect)))
#define D2WinQuitLoop() \
	((BOOL)D2WinOrdinal10006())
#define D2WinResizeWindow(nResolution) \
	((BOOL)D2WinOrdinal10003((DWORD)(nResolution)))
#define D2WinSetBackground(hCelFile) \
	((BOOL)D2WinOrdinal10004((DWORD)(hCelFile)))
#define D2WinSetCursor(hCelFile) \
	((BOOL)D2WinOrdinal10007((DWORD)(hCelFile)))
#define D2WinButtonSetTextUnicode(hButton, eFont, pwszText, dwColor) \
	D2WinOrdinal10179((DWORD)(hButton), (DWORD)(eFont), (DWORD)(pwszText), (DWORD)(dwColor))
#define D2WinTimerDisableKey(ptTimerData) \
	D2WinOrdinal10173((DWORD)(ptTimerData))
#define D2WinTimerSetPeriodic(ptTimerData) \
	D2WinOrdinal10175((DWORD)(ptTimerData))
extern "C" void __cdecl D2WinEditBoxSelectAll(void);
#define D2WinEditBoxSelectAll(hChild) \
	((void(__fastcall *)(DWORD))D2WinEditBoxSelectAll)((DWORD)(hChild))
#define D2WinSetEscapeButton(ptChild) \
	D2WinOrdinal10027((DWORD)(ptChild))
#define D2WinSetInputChild(ptChild) \
	((BOOL)D2WinOrdinal10029((DWORD)(ptChild)))
#define D2WinSetKeyFocus(ptChild) \
	((BOOL)D2WinOrdinal10008((DWORD)(ptChild)))
#define D2WinSmackClose(ptData) \
	((BOOL)D2WinOrdinal10094((DWORD)(ptData)))
#define D2WinSmackOpen(ptData, pszFile, bFlag) \
	((BOOL)D2WinOrdinal10092((DWORD)(ptData), (DWORD)(pszFile), (BYTE)(bFlag)))
#define D2WinTextBoxAddColorLineUTF(hChild, pszText, dwColor) \
	((BOOL)D2WinOrdinal10042((DWORD)(hChild), (DWORD)(pszText), (DWORD)(dwColor)))
#define D2WinTextBoxAddColorLineUnicode(hChild, pwszText, dwColor, bBroken) \
	((BOOL)D2WinOrdinal10047((DWORD)(hChild), (DWORD)(pwszText), (DWORD)(dwColor), (DWORD)(bBroken)))
#define D2WinTextBoxAddColumnTextUTF(hChild, pszText, nLine, nColumn) \
	((BOOL)D2WinOrdinal10053((DWORD)(hChild), (DWORD)(pszText), (DWORD)(nLine), (DWORD)(nColumn)))
#define D2WinTextBoxAddColumnTextUnicode(hChild, pwszText, nLine, nColumn)                       \
	((BOOL)((DWORD(__fastcall *)(DWORD, DWORD, DWORD, DWORD))D2WinOrdinal10054)((DWORD)(hChild), \
		(DWORD)(pwszText), (DWORD)(nLine), (DWORD)(nColumn)))
#define D2WinTextBoxAddLineUTF(hChild, pszText) \
	((BOOL)D2WinOrdinal10041((DWORD)(hChild), (DWORD)(pszText)))
#define D2WinTextBoxAddLineUnicode(hChild, pwszText) \
	D2WinOrdinal10040(hChild, pwszText)
#define D2WinTextBoxGetLastLineNum(hChild) \
	((int)D2WinOrdinal10057((DWORD)(hChild)))
#define D2WinTextBoxGetVisibleLines(hChild) \
	((int)D2WinOrdinal10051((DWORD)(hChild)))
#define D2WinTextBoxGetNumLines(hChild) \
	((int)D2WinOrdinal10048((DWORD)(hChild)))
#define D2WinTextBoxGetSelectedLine(hChild) \
	((const WORD *)D2WinOrdinal10044((DWORD)(hChild)))
#define D2WinTextBoxGetSelectedNum(hChild) \
	((int)D2WinOrdinal10045((DWORD)(hChild)))
#define D2WinTextBoxGetTop(hChild) \
	((int)D2WinOrdinal10050((DWORD)(hChild)))
#define D2WinTextBoxSetColumnAlign(hChild, nColumn, dwAlign) \
	D2WinOrdinal10056((DWORD)(hChild), (DWORD)(nColumn), (DWORD)(dwAlign))
#define D2WinTextBoxSetColumnX(hChild, nColumn, nX) \
	D2WinOrdinal10055((DWORD)(hChild), (DWORD)(nColumn), (DWORD)(nX))
#define D2WinTextBoxSetLineSpacing(hChild, nBrokenSpacing, nSpacing) \
	((BOOL)D2WinOrdinal10058((DWORD)(hChild), (DWORD)(nBrokenSpacing), (DWORD)(nSpacing)))
#define D2WinTextBoxSetNumColumns(hChild, nNumColumns) \
	D2WinOrdinal10052((DWORD)(hChild), (DWORD)(nNumColumns))
#define D2WinTextBoxSetSelectedNum(hChild, nLine) \
	((int)D2WinOrdinal10046((DWORD)(hChild), (DWORD)(nLine)))
#define D2WinTextBoxSetTop(hChild, nLine) \
	((BOOL)D2WinOrdinal10049((DWORD)(hChild), (DWORD)(nLine)))
#define D2QSSocketReadSevenBitPair(pbData) \
	((int)FogOrdinal10063((DWORD)(pbData)))
#define SafesockAddressToString(dwAddress) \
	((const char *)FogOrdinal10013((DWORD)(dwAddress)))
#define SafesockCloseHandle(hObject) \
	((BOOL)FogOrdinal10082((DWORD)(hObject)))
#define SafesockCreateFile(pszFileName, dwDesiredAccess, dwShareMode, lpSecurityAttributes,        \
	dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile)                                       \
	((HANDLE)FogOrdinal10080((DWORD)(pszFileName), (DWORD)(dwDesiredAccess), (DWORD)(dwShareMode),    \
		(DWORD)(lpSecurityAttributes), (DWORD)(dwCreationDisposition), (DWORD)(dwFlagsAndAttributes), \
		(DWORD)(hTemplateFile)))
#define SafesockDeleteFile(pszFileName) \
	((BOOL)FogOrdinal10081((DWORD)(pszFileName)))
#define SafesockGetLocalAddress() \
	((const char *)FogOrdinal10012())
#define SafesockWriteFile(hFile, lpBuffer, dwToWrite, lpdwWritten, lpOverlapped)                     \
	((BOOL)FogOrdinal10084((DWORD)(hFile), (DWORD)(lpBuffer), (DWORD)(dwToWrite), (DWORD)(lpdwWritten), \
		(DWORD)(lpOverlapped)))
#define FogStringCapitalize(pszString) \
	FogOrdinal10108((DWORD)(pszString))
extern "C" char *__stdcall StormOrdinal571(const char *, char);
#define SStrChr(pszString, chFind) \
	StormOrdinal571((pszString), (chFind))
#define SRegSaveValue(pszKey, pszValue, dwFlags, dwValue) \
	((BOOL)StormOrdinal426((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(dwValue)))
#define SMemZero(pDest, dwBytes) \
	StormOrdinal494((DWORD)(pDest), (DWORD)(dwBytes))

#endif
