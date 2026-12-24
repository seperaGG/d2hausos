#ifndef MATCHC_STORM_IMPORTS_WRAPPERS_H
#define MATCHC_STORM_IMPORTS_WRAPPERS_H

#include "StormImports.h"
#include "StormAll.imports.h"

#ifndef SNetCreateGame
#define SNetCreateGame(pszGameName, pszGamePassword, pszGameDescription, dwGameCategory, pGameData, \
	dwGameDataBytes, dwMaxPlayers, pszPlayerName, pszPlayerDescription, pdwPlayerId)                     \
	((BOOL)StormOrdinal101((DWORD)(pszGameName), (DWORD)(pszGamePassword), (DWORD)(pszGameDescription),  \
		(DWORD)(dwGameCategory), (DWORD)(pGameData), (DWORD)(dwGameDataBytes), (DWORD)(dwMaxPlayers),    \
		(DWORD)(pszPlayerName), (DWORD)(pszPlayerDescription), (DWORD)(pdwPlayerId)))
#endif

#ifndef SNetDestroy
#define SNetDestroy() \
	((BOOL)StormOrdinal102())
#endif

#ifndef SNetEnumDevices
#define SNetEnumDevices(pfnCallback) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal103)((DWORD)(pfnCallback)))
#endif

#ifndef SNetEnumGames
#define SNetEnumGames(dwCategoryBits, dwCategoryMask, pfnCallback, pdwHintNextCall)               \
	((BOOL)((DWORD(__stdcall *)(DWORD, DWORD, DWORD, void *))StormOrdinal104)((DWORD)(dwCategoryBits), \
		(DWORD)(dwCategoryMask), (DWORD)(pfnCallback), (void *)(pdwHintNextCall)))
#endif

#ifndef SNetEnumProviders
#define SNetEnumProviders(ptMinCaps, pfnCallback) \
	((BOOL)StormOrdinal105((DWORD)(ptMinCaps), (DWORD)(pfnCallback)))
#endif

#ifndef SNetDropPlayer
#define SNetDropPlayer(dwPlayer, dwFlags) \
	((BOOL)StormOrdinal106((DWORD)(dwPlayer), (DWORD)(dwFlags)))
#endif

#ifndef SNetGetGameInfo
#define SNetGetGameInfo(dwType, pBuffer, dwBufferBytes, pdwBytesWritten)         \
	((BOOL)StormOrdinal107((DWORD)(dwType), (DWORD)(pBuffer), (DWORD)(dwBufferBytes), \
		(DWORD)(pdwBytesWritten)))
#endif

#ifndef SNetGetNetworkLatency
#define SNetGetNetworkLatency(dwType, pdwResult) \
	((BOOL)StormOrdinal108((DWORD)(dwType), (DWORD)(pdwResult)))
#endif

#ifndef SNetGetNumPlayers
#define SNetGetNumPlayers(pdwFirstPlayer, pdwLastPlayer, pdwActivePlayers) \
	((BOOL)StormOrdinal109((DWORD)(pdwFirstPlayer), (DWORD)(pdwLastPlayer), (DWORD)(pdwActivePlayers)))
#endif

#ifndef SNetGetOwnerTurnsWaiting
#define SNetGetOwnerTurnsWaiting(pdwTurns) \
	((BOOL)StormOrdinal110((DWORD)(pdwTurns)))
#endif

#ifndef SNetGetPerformanceData
#define SNetGetPerformanceData(dwCounter, pdwValue, pdwType, pdwScale, ptTime, ptFrequency)       \
	((BOOL)StormOrdinal111((DWORD)(dwCounter), (DWORD)(pdwValue), (DWORD)(pdwType), (DWORD)(pdwScale), \
		(DWORD)(ptTime), (DWORD)(ptFrequency)))
#endif

#ifndef SNetGetPlayerCaps
#define SNetGetPlayerCaps(dwPlayer, ptCaps) \
	((BOOL)StormOrdinal112((DWORD)(dwPlayer), (DWORD)(ptCaps)))
#endif

#ifndef SNetGetPlayerName
#define SNetGetPlayerName(dwPlayer, pszName, dwNameChars) \
	((BOOL)StormOrdinal113((DWORD)(dwPlayer), (DWORD)(pszName), (DWORD)(dwNameChars)))
#endif

#ifndef SNetGetProviderCaps
#define SNetGetProviderCaps(ptCaps) \
	((BOOL)StormOrdinal114((DWORD)(ptCaps)))
#endif

#ifndef SNetGetTurnsInTransit
#define SNetGetTurnsInTransit(pdwTurns) \
	((BOOL)StormOrdinal115((DWORD)(pdwTurns)))
#endif

#ifndef SNetInitializeDevice
#define SNetInitializeDevice(dwDeviceId, ptApp, ptUser, ptUi, ptVer)                       \
	((BOOL)StormOrdinal116((DWORD)(dwDeviceId), (DWORD)(ptApp), (DWORD)(ptUser), (DWORD)(ptUi), \
		(DWORD)(ptVer)))
#endif

#ifndef SNetInitializeProvider
#define SNetInitializeProvider(dwProviderId, ptApp, ptUser, ptUi, ptVer)                     \
	((BOOL)StormOrdinal117((DWORD)(dwProviderId), (DWORD)(ptApp), (DWORD)(ptUser), (DWORD)(ptUi), \
		(DWORD)(ptVer)))
#endif

#ifndef SNetJoinGame
#define SNetJoinGame(dwGameId, pszGameName, pszGamePassword, pszPlayerName, pszPlayerDescription, \
	pdwPlayerId)                                                                                       \
	((BOOL)StormOrdinal118((DWORD)(dwGameId), (DWORD)(pszGameName), (DWORD)(pszGamePassword),          \
		(DWORD)(pszPlayerName), (DWORD)(pszPlayerDescription), (DWORD)(pdwPlayerId)))
#endif

#ifndef SNetLeaveGame
#define SNetLeaveGame(dwExitCode) \
	((BOOL)StormOrdinal119((DWORD)(dwExitCode)))
#endif

#ifndef SNetPerformUpgrade
#define SNetPerformUpgrade(pdwStatus) \
	((BOOL)StormOrdinal120((DWORD)(pdwStatus)))
#endif

#ifndef SNetReceiveMessage
#define SNetReceiveMessage(pdwPlayer, ppData, pdwBytes) \
	((BOOL)StormOrdinal121((DWORD)(pdwPlayer), (DWORD)(ppData), (DWORD)(pdwBytes)))
#endif

#ifndef SNetReceiveTurns
#define SNetReceiveTurns(dwFirstPlayer, dwNumPlayers, ppData, pdwBytes, pdwStatus)    \
	((BOOL)StormOrdinal122((DWORD)(dwFirstPlayer), (DWORD)(dwNumPlayers), (DWORD)(ppData), \
		(DWORD)(pdwBytes), (DWORD)(pdwStatus)))
#endif

#ifndef SNetRegisterEventHandler
#define SNetRegisterEventHandler(dwEvent, pfnHandler) \
	((BOOL)StormOrdinal123((DWORD)(dwEvent), (DWORD)(pfnHandler)))
#endif

#ifndef SNetResetLatencyMeasurements
#define SNetResetLatencyMeasurements() \
	((BOOL)StormOrdinal124())
#endif

#ifndef SNetSelectGame
#define SNetSelectGame(dwFlags, ptApp, ptUser, ptUi, ptVer, pdwPlayerId)                                \
	((BOOL)StormOrdinal125((DWORD)(dwFlags), (DWORD)(ptApp), (DWORD)(ptUser), (DWORD)(ptUi), (DWORD)(ptVer), \
		(DWORD)(pdwPlayerId)))
#endif

#ifndef SNetSelectProvider
#define SNetSelectProvider(ptMinCaps, ptApp, ptUser, ptUi, ptVer, pdwProviderId)          \
	((BOOL)StormOrdinal126((DWORD)(ptMinCaps), (DWORD)(ptApp), (DWORD)(ptUser), (DWORD)(ptUi), \
		(DWORD)(ptVer), (DWORD)(pdwProviderId)))
#endif

#ifndef SNetSendMessage
#define SNetSendMessage(dwPlayer, pData, dwBytes) \
	((BOOL)StormOrdinal127((DWORD)(dwPlayer), (DWORD)(pData), (DWORD)(dwBytes)))
#endif

#ifndef SNetSendTurn
#define SNetSendTurn(pData, dwBytes) \
	((BOOL)StormOrdinal128((DWORD)(pData), (DWORD)(dwBytes)))
#endif

#ifndef SNetSetBasePlayer
#define SNetSetBasePlayer(dwBasePlayer) \
	((BOOL)StormOrdinal129((DWORD)(dwBasePlayer)))
#endif

#ifndef SNetSetGameMode
#define SNetSetGameMode(dwGameMode) \
	((BOOL)StormOrdinal130((DWORD)(dwGameMode)))
#endif

#ifndef SNetUnregisterEventHandler
#define SNetUnregisterEventHandler(dwEvent, pfnHandler) \
	((BOOL)StormOrdinal131((DWORD)(dwEvent), (DWORD)(pfnHandler)))
#endif

#ifndef SNetEnumGamesEx
#define SNetEnumGamesEx(dwCategoryBits, dwCategoryMask, pfnCallback, pdwHintNextCall)         \
	((BOOL)StormOrdinal133((DWORD)(dwCategoryBits), (DWORD)(dwCategoryMask), (DWORD)(pfnCallback), \
		(DWORD)(pdwHintNextCall)))
#endif

#ifndef SNetSetServerChatCommand
#define SNetSetServerChatCommand(pszCommand) \
	((BOOL)StormOrdinal134((DWORD)(pszCommand)))
#endif

#ifndef SNetSendDatagram
#define SNetSendDatagram(dwPlayer, pData, dwBytes) \
	((BOOL)StormOrdinal135((DWORD)(dwPlayer), (DWORD)(pData), (DWORD)(dwBytes)))
#endif

#ifndef SNetReceiveDatagram
#define SNetReceiveDatagram(pdwPlayer, ppData, pdwBytes) \
	((BOOL)StormOrdinal136((DWORD)(pdwPlayer), (DWORD)(ppData), (DWORD)(pdwBytes)))
#endif

#ifndef SNetDisconnectAll
#define SNetDisconnectAll(dwFlags) \
	((BOOL)StormOrdinal137((DWORD)(dwFlags)))
#endif

#ifndef SNetCreateLadderGame
#define SNetCreateLadderGame(pszGameName, pszGamePassword, pszGameDescription, dwGameCategory,     \
	dwGameLadder, dwGameFlags, pGameData, dwGameDataBytes, dwMaxPlayers, pszPlayerName,                 \
	pszPlayerDescription, pdwPlayerId)                                                                  \
	((BOOL)StormOrdinal138((DWORD)(pszGameName), (DWORD)(pszGamePassword), (DWORD)(pszGameDescription), \
		(DWORD)(dwGameCategory), (DWORD)(dwGameLadder), (DWORD)(dwGameFlags), (DWORD)(pGameData),       \
		(DWORD)(dwGameDataBytes), (DWORD)(dwMaxPlayers), (DWORD)(pszPlayerName),                        \
		(DWORD)(pszPlayerDescription), (DWORD)(pdwPlayerId)))
#endif

#ifndef SNetReportGameResult
#define SNetReportGameResult(dwFirstPlayer, dwNumPlayers, pdwResults, pszText1, pszText2) \
	((BOOL)StormOrdinal139((DWORD)(dwFirstPlayer), (DWORD)(dwNumPlayers), (DWORD)(pdwResults), \
		(DWORD)(pszText1), (DWORD)(pszText2)))
#endif

#ifndef SNetCheckDataFile
#define SNetCheckDataFile(pszFile, pbData, dwDataBytes, pdwResult) \
	((BOOL)StormOrdinal140((DWORD)(pszFile), (DWORD)(pbData), (DWORD)(dwDataBytes), (DWORD)(pdwResult)))
#endif

#ifndef SDlgBeginPaint
#define SDlgBeginPaint(hWnd, ptPaint) \
	((HDC)StormOrdinal201((DWORD)(hWnd), (DWORD)(ptPaint)))
#endif

#ifndef SDlgBltToWindowInclusive
#define SDlgBltToWindowInclusive(hWnd, hRgn, nX, nY, pbBits, prc, ptSize, nReserved, dwPattern, dwRop) \
	((BOOL)StormOrdinal202((DWORD)(hWnd), (DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY), (DWORD)(pbBits),         \
		(DWORD)(prc), (DWORD)(ptSize), (DWORD)(nReserved), (DWORD)(dwPattern), (DWORD)(dwRop)))
#endif

#ifndef SDlgCheckTimers
#define SDlgCheckTimers() \
	((BOOL)StormOrdinal203())
#endif

#ifndef SDlgCreateDialogIndirectParam
#define SDlgCreateDialogIndirectParam(hInstance, ptTemplate, hParent, pfnDialog, lParam)             \
	((HWND)StormOrdinal204((DWORD)(hInstance), (DWORD)(ptTemplate), (DWORD)(hParent), (DWORD)(pfnDialog), \
		(DWORD)(lParam)))
#endif

#ifndef SDlgCreateDialogParam
#define SDlgCreateDialogParam(hInstance, pszName, hParent, pfnDialog, lParam)                     \
	((HWND)StormOrdinal205((DWORD)(hInstance), (DWORD)(pszName), (DWORD)(hParent), (DWORD)(pfnDialog), \
		(DWORD)(lParam)))
#endif

#ifndef SDlgDefDialogProc
#define SDlgDefDialogProc(hDlg, uMsg, wParam, lParam) \
	((INT_PTR)StormOrdinal206((DWORD)(hDlg), (DWORD)(uMsg), (DWORD)(wParam), (DWORD)(lParam)))
#endif

#ifndef SDlgDialogBoxIndirectParam
#define SDlgDialogBoxIndirectParam(hInstance, ptTemplate, hParent, pfnDialog, lParam)                   \
	((INT_PTR)StormOrdinal208((DWORD)(hInstance), (DWORD)(ptTemplate), (DWORD)(hParent), (DWORD)(pfnDialog), \
		(DWORD)(lParam)))
#endif

#ifndef SDlgDialogBoxParam
#define SDlgDialogBoxParam(hInstance, pszName, hParent, pfnDialog, lParam)                           \
	((INT_PTR)StormOrdinal209((DWORD)(hInstance), (DWORD)(pszName), (DWORD)(hParent), (DWORD)(pfnDialog), \
		(DWORD)(lParam)))
#endif

#ifndef SDlgDrawBitmap
#define SDlgDrawBitmap(hWnd, dwMask, hRgn, nX, nY, prcInset, dwFlags)                          \
	((BOOL)StormOrdinal210((DWORD)(hWnd), (DWORD)(dwMask), (DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY), \
		(DWORD)(prcInset), (DWORD)(dwFlags)))
#endif

#ifndef SDlgEndDialog
#define SDlgEndDialog(hDlg, nResult) \
	((BOOL)StormOrdinal211((DWORD)(hDlg), (DWORD)(nResult)))
#endif

#ifndef SDlgEndPaint
#define SDlgEndPaint(hWnd, ptPaint) \
	((BOOL)StormOrdinal212((DWORD)(hWnd), (DWORD)(ptPaint)))
#endif

#ifndef SDlgSetBaseFont
#define SDlgSetBaseFont(nValue0, nValue1, nValue2, nValue3, pszFace)                          \
	((BOOL)StormOrdinal214((DWORD)(nValue0), (DWORD)(nValue1), (DWORD)(nValue2), (DWORD)(nValue3), \
		(DWORD)(pszFace)))
#endif

#ifndef SDlgSetBitmapInclusive
#define SDlgSetBitmapInclusive(hWnd, hParent, pszClass, dwStyle, dwMask, pbBits, prc, nWidth, nHeight, \
	nReserved)                                                                                              \
	((BOOL)StormOrdinal215((DWORD)(hWnd), (DWORD)(hParent), (DWORD)(pszClass), (DWORD)(dwStyle),            \
		(DWORD)(dwMask), (DWORD)(pbBits), (DWORD)(prc), (DWORD)(nWidth), (DWORD)(nHeight),                  \
		(DWORD)(nReserved)))
#endif

#ifndef SDlgSetControlBitmaps
#define SDlgSetControlBitmaps(hDlg, pnIds, pdwStates, pbBits, ptSize, nLayout, nReserved) \
	((BOOL)StormOrdinal216((DWORD)(hDlg), (DWORD)(pnIds), (DWORD)(pdwStates), (DWORD)(pbBits), \
		(DWORD)(ptSize), (DWORD)(nLayout), (DWORD)(nReserved)))
#endif

#ifndef SDlgSetSystemCursor
#define SDlgSetSystemCursor(hDlg, hCursor, dwId, pdwOld) \
	((BOOL)StormOrdinal217((DWORD)(hDlg), (DWORD)(hCursor), (DWORD)(dwId), (DWORD)(pdwOld)))
#endif

#ifndef SDlgSetCursor
#define SDlgSetCursor(pbMask, pbImage, ptSize, dwId) \
	((BOOL)StormOrdinal218((DWORD)(pbMask), (DWORD)(pbImage), (DWORD)(ptSize), (DWORD)(dwId)))
#endif

#ifndef SDlgSetTimer
#define SDlgSetTimer(hWnd, uId, uPeriod, pfnTimer) \
	((UINT)StormOrdinal219((DWORD)(hWnd), (DWORD)(uId), (DWORD)(uPeriod), (DWORD)(pfnTimer)))
#endif

#ifndef SDlgUpdateCursor
#define SDlgUpdateCursor() \
	((BOOL)StormOrdinal220())
#endif

#ifndef SDlgBltToWindow
#define SDlgBltToWindow(hWnd, hRgn, nX, nY, pbBits, prc, ptSize, nReserved, dwPattern, dwRop)  \
	((BOOL)StormOrdinal221((DWORD)(hWnd), (DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY), (DWORD)(pbBits), \
		(DWORD)(prc), (DWORD)(ptSize), (DWORD)(nReserved), (DWORD)(dwPattern), (DWORD)(dwRop)))
#endif

#ifndef SDlgSetBitmap
#define SDlgSetBitmap(hWnd, hParent, pszClass, dwStyle, dwMask, pbBits, prc, nWidth, nHeight, \
	nReserved)                                                                                     \
	((BOOL)StormOrdinal222((DWORD)(hWnd), (DWORD)(hParent), (DWORD)(pszClass), (DWORD)(dwStyle),   \
		(DWORD)(dwMask), (DWORD)(pbBits), (DWORD)(prc), (DWORD)(nWidth), (DWORD)(nHeight),         \
		(DWORD)(nReserved)))
#endif

#ifndef SDlgSetLocale
#define SDlgSetLocale(nCategory, pszLocale) \
	((char *)StormOrdinal223((DWORD)(nCategory), (DWORD)(pszLocale)))
#endif

#ifndef SFileAuthenticateArchive
#define SFileAuthenticateArchive(hArchive, pdwResult) \
	((BOOL)StormOrdinal251((DWORD)(hArchive), (DWORD)(pdwResult)))
#endif

#ifndef SFileCloseArchive
#define SFileCloseArchive(hArchive) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal252)((DWORD)(hArchive)))
#endif

#ifndef SFileCloseFile
#define SFileCloseFile(hFile) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal253)((DWORD)(hFile)))
#endif

#ifndef SFileDdaBegin
#define SFileDdaBegin(hFile, dwBufferSize, dwFlags) \
	((BOOL)StormOrdinal254((DWORD)(hFile), (DWORD)(dwBufferSize), (DWORD)(dwFlags)))
#endif

#ifndef SFileDdaBeginEx
#define SFileDdaBeginEx(hFile, dwBufferSize, dwFlags, dwOffset, lVolume, lPan, pBuffer)           \
	((BOOL)StormOrdinal255((DWORD)(hFile), (DWORD)(dwBufferSize), (DWORD)(dwFlags), (DWORD)(dwOffset), \
		(DWORD)(lVolume), (DWORD)(lPan), (DWORD)(pBuffer)))
#endif

#ifndef SFileDdaDestroy
#define SFileDdaDestroy() \
	((BOOL)((DWORD(__stdcall *)(void))StormOrdinal256)())
#endif

#ifndef SFileDdaEnd
#define SFileDdaEnd(hFile) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal257)((DWORD)(hFile)))
#endif

#ifndef SFileDdaGetPos
#define SFileDdaGetPos(hFile, pdwPosition, pdwMaxPosition) \
	((BOOL)StormOrdinal258((DWORD)(hFile), (DWORD)(pdwPosition), (DWORD)(pdwMaxPosition)))
#endif

#ifndef SFileDdaGetVolume
#define SFileDdaGetVolume(hFile, plVolume, plPan) \
	((BOOL)StormOrdinal259((DWORD)(hFile), (DWORD)(plVolume), (DWORD)(plPan)))
#endif

#ifndef SFileDdaInitialize
#define SFileDdaInitialize(pDirectSound) \
	((BOOL)StormOrdinal260((DWORD)(pDirectSound)))
#endif

#ifndef SFileDdaSetVolume
#define SFileDdaSetVolume(hFile, lVolume, lPan)                                                    \
	((BOOL)((DWORD(__stdcall *)(DWORD, DWORD, DWORD))StormOrdinal261)((DWORD)(hFile), (DWORD)(lVolume), \
		(DWORD)(lPan)))
#endif

#ifndef SFileEnableDirectAccess
#define SFileEnableDirectAccess(dwFlags) \
	((BOOL)StormOrdinal263((DWORD)(dwFlags)))
#endif

#ifndef SFileGetFileArchive
#define SFileGetFileArchive(hFile, phArchive) \
	((BOOL)StormOrdinal264((DWORD)(hFile), (DWORD)(phArchive)))
#endif

#ifndef SFileGetFileSize
#define SFileGetFileSize(hFile, pdwFileSizeHigh) \
	StormOrdinal265((DWORD)(hFile), (DWORD)(pdwFileSizeHigh))
#endif

#ifndef SFileOpenArchive
#define SFileOpenArchive(pszName, nPriority, dwFlags, phArchive) \
	((BOOL)StormOrdinal266((DWORD)(pszName), (DWORD)(nPriority), (DWORD)(dwFlags), (DWORD)(phArchive)))
#endif

#ifndef SFileOpenFile
#define SFileOpenFile(pszName, phFile) \
	((BOOL)StormOrdinal267((DWORD)(pszName), (DWORD)(phFile)))
#endif

#ifndef SFileOpenFileEx
#define SFileOpenFileEx(hArchive, pszName, dwFlags, phFile) \
	((BOOL)StormOrdinal268((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(dwFlags), (DWORD)(phFile)))
#endif

#ifndef SFileReadFile
#define SFileReadFile(hFile, pBuffer, dwBytes, pdwRead, ptOverlapped)                       \
	((BOOL)StormOrdinal269((DWORD)(hFile), (DWORD)(pBuffer), (DWORD)(dwBytes), (DWORD)(pdwRead), \
		(DWORD)(ptOverlapped)))
#endif

#ifndef SFileSetBasePath
#define SFileSetBasePath(pszPath) \
	((BOOL)StormOrdinal270((DWORD)(pszPath)))
#endif

#ifndef SFileSetFilePointer
#define SFileSetFilePointer(hFile, lDistance, plDistanceHigh, dwMethod) \
	StormOrdinal271((DWORD)(hFile), (DWORD)(lDistance), (DWORD)(plDistanceHigh), (DWORD)(dwMethod))
#endif

#ifndef SFileSetLocale
#define SFileSetLocale(wLocale) \
	StormOrdinal272((DWORD)(wLocale))
#endif

#ifndef SFileGetBasePath
#define SFileGetBasePath(pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal273((DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef SFileSetIoErrorMode
#define SFileSetIoErrorMode(dwMode, pfnCallback) \
	((BOOL)StormOrdinal274((DWORD)(dwMode), (DWORD)(pfnCallback)))
#endif

#ifndef SFileGetArchiveName
#define SFileGetArchiveName(hArchive, pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal275((DWORD)(hArchive), (DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef SFileGetFileName
#define SFileGetFileName(hFile, pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal276((DWORD)(hFile), (DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef SFileGetArchiveInfo
#define SFileGetArchiveInfo(hArchive, pnPriority, pfCdRom) \
	((BOOL)StormOrdinal277((DWORD)(hArchive), (DWORD)(pnPriority), (DWORD)(pfCdRom)))
#endif

#ifndef SFileSetPlatform
#define SFileSetPlatform(bPlatform) \
	StormOrdinal278((DWORD)(bPlatform))
#endif

#ifndef SFileLoadFile
#define SFileLoadFile(pszName, ppBuffer, pdwSize, dwExtra, ptOverlapped)                       \
	((BOOL)StormOrdinal279((DWORD)(pszName), (DWORD)(ppBuffer), (DWORD)(pdwSize), (DWORD)(dwExtra), \
		(DWORD)(ptOverlapped)))
#endif

#ifndef SFileUnloadFile
#define SFileUnloadFile(pBuffer) \
	((BOOL)StormOrdinal280((DWORD)(pBuffer)))
#endif

#ifndef SFileLoadFileFrom
#define SFileLoadFileFrom(hArchive, pszName, ppBuffer, pdwSize, dwExtra, dwFlags, ptOverlapped) \
	((BOOL)StormOrdinal281((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(ppBuffer), (DWORD)(pdwSize), \
		(DWORD)(dwExtra), (DWORD)(dwFlags), (DWORD)(ptOverlapped)))
#endif

#ifndef SFilePrioritizeRequest
#define SFilePrioritizeRequest(pKey, fUrgent) \
	StormOrdinal282((DWORD)(pKey), (DWORD)(fUrgent))
#endif

#ifndef SFileCancelRequest
#define SFileCancelRequest(pKey) \
	((BOOL)StormOrdinal283((DWORD)(pKey)))
#endif

#ifndef SFileSetAsyncRate
#define SFileSetAsyncRate(dwRate) \
	StormOrdinal284((DWORD)(dwRate))
#endif

#ifndef SFileSetDataChunkSize
#define SFileSetDataChunkSize(dwSize) \
	StormOrdinal285((DWORD)(dwSize))
#endif

#ifndef SFileEnableSeekOptimization
#define SFileEnableSeekOptimization(fEnable) \
	StormOrdinal286((DWORD)(fEnable))
#endif

#ifndef SFileReadFileEx
#define SFileReadFileEx(hFile, pBuffer, dwBytes, pdwRead, ptOverlapped, ptCallback)         \
	((BOOL)StormOrdinal287((DWORD)(hFile), (DWORD)(pBuffer), (DWORD)(dwBytes), (DWORD)(pdwRead), \
		(DWORD)(ptOverlapped), (DWORD)(ptCallback)))
#endif

#ifndef SFileCancelRequestEx
#define SFileCancelRequestEx(pKey) \
	((BOOL)StormOrdinal288((DWORD)(pKey)))
#endif

#ifndef StormDestroy
#define StormDestroy() \
	((BOOL)StormOrdinal301())
#endif

#ifndef StormGetInstance
#define StormGetInstance() \
	((HINSTANCE)StormOrdinal302())
#endif

#ifndef StormGetOption
#define StormGetOption(dwOption, pValue, pdwSize) \
	((BOOL)StormOrdinal303((DWORD)(dwOption), (DWORD)(pValue), (DWORD)(pdwSize)))
#endif

#ifndef StormSetOption
#define StormSetOption(dwOption, pValue, dwSize) \
	((BOOL)StormOrdinal304((DWORD)(dwOption), (DWORD)(pValue), (DWORD)(dwSize)))
#endif

#ifndef SBltROP3Pattern
#define SBltROP3Pattern(dwRop, pszBuffer, dwBufferSize, fSolid) \
	((BOOL)StormOrdinal312((DWORD)(dwRop), (DWORD)(pszBuffer), (DWORD)(dwBufferSize), (DWORD)(fSolid)))
#endif

#ifndef SBltROP3Block
#define SBltROP3Block(pbDest, pbSource, nWidth, nHeight, nDestPitch, nSourcePitch, dwPattern, dwRop) \
	((BOOL)StormOrdinal313((DWORD)(pbDest), (DWORD)(pbSource), (DWORD)(nWidth), (DWORD)(nHeight),         \
		(DWORD)(nDestPitch), (DWORD)(nSourcePitch), (DWORD)(dwPattern), (DWORD)(dwRop)))
#endif

#ifndef SBltROP3Clipped
#define SBltROP3Clipped(pbDest, prcDest, ptDestSize, nDestPitch, pbSource, prcSource, ptSourceSize, \
	nSourcePitch, dwPattern, dwRop)                                                                      \
	((BOOL)StormOrdinal314((DWORD)(pbDest), (DWORD)(prcDest), (DWORD)(ptDestSize), (DWORD)(nDestPitch),  \
		(DWORD)(pbSource), (DWORD)(prcSource), (DWORD)(ptSourceSize), (DWORD)(nSourcePitch),             \
		(DWORD)(dwPattern), (DWORD)(dwRop)))
#endif

#ifndef SBltROP3Tiled
#define SBltROP3Tiled(pbDest, prcDest, nDestPitch, pbSource, prcSource, nSourcePitch, nX, nY,    \
	dwPattern, dwRop)                                                                                 \
	((BOOL)StormOrdinal315((DWORD)(pbDest), (DWORD)(prcDest), (DWORD)(nDestPitch), (DWORD)(pbSource), \
		(DWORD)(prcSource), (DWORD)(nSourcePitch), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern),      \
		(DWORD)(dwRop)))
#endif

#ifndef SBmpDecodeImage
#define SBmpDecodeImage(dwType, pbData, dwSize, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, \
	pdwBitDepth)                                                                                        \
	((BOOL)StormOrdinal321((DWORD)(dwType), (DWORD)(pbData), (DWORD)(dwSize), (DWORD)(pPalette),        \
		(DWORD)(pbDest), (DWORD)(dwDestSize), (DWORD)(pdwWidth), (DWORD)(pdwHeight), (DWORD)(pdwBitDepth)))
#endif

#ifndef SBmpLoadImage
#define SBmpLoadImage(pszName, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth)   \
	((BOOL)StormOrdinal323((DWORD)(pszName), (DWORD)(pPalette), (DWORD)(pbDest), (DWORD)(dwDestSize), \
		(DWORD)(pdwWidth), (DWORD)(pdwHeight), (DWORD)(pdwBitDepth)))
#endif

#ifndef SBmpSaveImage
#define SBmpSaveImage(pszName, pPalette, pbBuffer, nWidth, nHeight, dwBitDepth)                \
	((BOOL)StormOrdinal324((DWORD)(pszName), (DWORD)(pPalette), (DWORD)(pbBuffer), (DWORD)(nWidth), \
		(DWORD)(nHeight), (DWORD)(dwBitDepth)))
#endif

#ifndef SBmpAllocLoadImage
#define SBmpAllocLoadImage(pszName, pPalette, ppbBuffer, pdwWidth, pdwHeight, pdwBitDepth,        \
	dwRequestedDepth, pfnAlloc)                                                                        \
	((BOOL)StormOrdinal325((DWORD)(pszName), (DWORD)(pPalette), (DWORD)(ppbBuffer), (DWORD)(pdwWidth), \
		(DWORD)(pdwHeight), (DWORD)(pdwBitDepth), (DWORD)(dwRequestedDepth), (DWORD)(pfnAlloc)))
#endif

#ifndef SBmpSaveImageStride
#define SBmpSaveImageStride(pszName, pPalette, pbBuffer, nWidth, nHeight, dwBitDepth, dwStride) \
	((BOOL)StormOrdinal326((DWORD)(pszName), (DWORD)(pPalette), (DWORD)(pbBuffer), (DWORD)(nWidth),  \
		(DWORD)(nHeight), (DWORD)(dwBitDepth), (DWORD)(dwStride)))
#endif

#ifndef SCodeDelete
#define SCodeDelete(hCode) \
	((BOOL)StormOrdinal332((DWORD)(hCode)))
#endif

#ifndef SCodeGetListing
#define SCodeGetListing(pszCode, pszBuffer, dwBufferSize) \
	((BOOL)StormOrdinal335((DWORD)(pszCode), (DWORD)(pszBuffer), (DWORD)(dwBufferSize)))
#endif

#ifndef SDrawInitialize
#define SDrawInitialize(hInstance, pszClass, pszTitle, pfnWndProc, nScheme, nWidth, nHeight, nBitDepth) \
	((BOOL)StormOrdinal341((DWORD)(hInstance), (DWORD)(pszClass), (DWORD)(pszTitle), (DWORD)(pfnWndProc),    \
		(DWORD)(nScheme), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(nBitDepth)))
#endif

#ifndef SDrawCaptureScreen
#define SDrawCaptureScreen(pszName) \
	((BOOL)StormOrdinal342((DWORD)(pszName)))
#endif

#ifndef SDrawClearSurface
#define SDrawClearSurface(nSurface) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal343)((DWORD)(nSurface)))
#endif

#ifndef SDrawDestroy
#define SDrawDestroy() \
	((BOOL)StormOrdinal344())
#endif

#ifndef SDrawFlipPage
#define SDrawFlipPage() \
	((BOOL)StormOrdinal345())
#endif

#ifndef SDrawGetFrameWindow
#define SDrawGetFrameWindow(phWnd) \
	((HWND)StormOrdinal346((DWORD)(phWnd)))
#endif

#ifndef SDrawGetObjects
#define SDrawGetObjects(pptDraw, pptPrimary, pptBack, pptSystem, pptAlternate, pptPalette, phPalette) \
	((BOOL)StormOrdinal347((DWORD)(pptDraw), (DWORD)(pptPrimary), (DWORD)(pptBack), (DWORD)(pptSystem),    \
		(DWORD)(pptAlternate), (DWORD)(pptPalette), (DWORD)(phPalette)))
#endif

#ifndef SDrawGetScreenSize
#define SDrawGetScreenSize(pnWidth, pnHeight, pnBitDepth) \
	((BOOL)StormOrdinal348((DWORD)(pnWidth), (DWORD)(pnHeight), (DWORD)(pnBitDepth)))
#endif

#ifndef SDrawGetServiceLevel
#define SDrawGetServiceLevel(pdwLevel) \
	((BOOL)StormOrdinal349((DWORD)(pdwLevel)))
#endif

#ifndef SDrawLockSurface
#define SDrawLockSurface(nSurface, prc, ppbBits, pnPitch, dwFlags)                         \
	((BOOL)StormOrdinal350((DWORD)(nSurface), (DWORD)(prc), (DWORD)(ppbBits), (DWORD)(pnPitch), \
		(DWORD)(dwFlags)))
#endif

#ifndef SDrawManualInitialize
#define SDrawManualInitialize(hWnd, ptDraw, ptPrimary, ptBack, ptSystem, ptAlternate, ptPalette, \
	hPalette)                                                                                         \
	((BOOL)StormOrdinal351((DWORD)(hWnd), (DWORD)(ptDraw), (DWORD)(ptPrimary), (DWORD)(ptBack),       \
		(DWORD)(ptSystem), (DWORD)(ptAlternate), (DWORD)(ptPalette), (DWORD)(hPalette)))
#endif

#ifndef SDrawMessageBox
#define SDrawMessageBox(pszText, pszCaption, uType) \
	((int)StormOrdinal352((DWORD)(pszText), (DWORD)(pszCaption), (DWORD)(uType)))
#endif

#ifndef SDrawPostClose
#define SDrawPostClose() \
	((BOOL)StormOrdinal353())
#endif

#ifndef SDrawRealizePalette
#define SDrawRealizePalette() \
	((BOOL)StormOrdinal354())
#endif

#ifndef SDrawSelectGdiSurface
#define SDrawSelectGdiSurface(fGdi, fCopy) \
	((BOOL)((DWORD(__stdcall *)(DWORD, DWORD))StormOrdinal355)((DWORD)(fGdi), (DWORD)(fCopy)))
#endif

#ifndef SDrawUnlockSurface
#define SDrawUnlockSurface(nSurface, pbBits, dwRects, prcRects) \
	((BOOL)StormOrdinal356((DWORD)(nSurface), (DWORD)(pbBits), (DWORD)(dwRects), (DWORD)(prcRects)))
#endif

#ifndef SDrawUpdatePalette
#define SDrawUpdatePalette(dwFirst, dwCount, ptEntries, fAll) \
	((BOOL)StormOrdinal357((DWORD)(dwFirst), (DWORD)(dwCount), (DWORD)(ptEntries), (DWORD)(fAll)))
#endif

#ifndef SDrawUpdateScreen
#define SDrawUpdateScreen(prc) \
	((BOOL)StormOrdinal358((DWORD)(prc)))
#endif

#ifndef SDrawWaitVerticalBlank
#define SDrawWaitVerticalBlank() \
	((BOOL)((DWORD(__cdecl *)(void))StormOrdinal359)())
#endif

#ifndef SEvtDispatch
#define SEvtDispatch(dwType, dwSubtype, dwId, pData)                                      \
	((BOOL)((DWORD(__stdcall *)(DWORD, DWORD, DWORD, void *))StormOrdinal372)((DWORD)(dwType), \
		(DWORD)(dwSubtype), (DWORD)(dwId), (void *)(pData)))
#endif

#ifndef SEvtRegisterHandler
#define SEvtRegisterHandler(dwType, dwSubtype, dwId, dwFlags, pfnHandler)                   \
	((BOOL)StormOrdinal373((DWORD)(dwType), (DWORD)(dwSubtype), (DWORD)(dwId), (DWORD)(dwFlags), \
		(DWORD)(pfnHandler)))
#endif

#ifndef SEvtUnregisterHandler
#define SEvtUnregisterHandler(dwType, dwSubtype, dwId, pfnHandler) \
	((BOOL)StormOrdinal374((DWORD)(dwType), (DWORD)(dwSubtype), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef SEvtUnregisterType
#define SEvtUnregisterType(dwType, dwSubtype) \
	((BOOL)StormOrdinal375((DWORD)(dwType), (DWORD)(dwSubtype)))
#endif

#ifndef SEvtPopState
#define SEvtPopState(dwType, dwSubtype) \
	((BOOL)StormOrdinal376((DWORD)(dwType), (DWORD)(dwSubtype)))
#endif

#ifndef SEvtPushState
#define SEvtPushState(dwType, dwSubtype) \
	((BOOL)StormOrdinal377((DWORD)(dwType), (DWORD)(dwSubtype)))
#endif

#ifndef SEvtBreakHandlerChain
#define SEvtBreakHandlerChain(pData) \
	((BOOL)StormOrdinal378((DWORD)(pData)))
#endif

#ifndef SGdiBitBlt
#define SGdiBitBlt(pbDest, nX, nY, pbSource, prcSource, nSourceWidth, nSourceHeight, dwColor, dwRop)    \
	((BOOL)StormOrdinal381((DWORD)(pbDest), (DWORD)(nX), (DWORD)(nY), (DWORD)(pbSource), (DWORD)(prcSource), \
		(DWORD)(nSourceWidth), (DWORD)(nSourceHeight), (DWORD)(dwColor), (DWORD)(dwRop)))
#endif

#ifndef SGdiCreateFont
#define SGdiCreateFont(pbBits, nWidth, nHeight, nBitDepth, nCellWidth, nCellHeight, ptChars, pptFont) \
	((BOOL)StormOrdinal382((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(nBitDepth),         \
		(DWORD)(nCellWidth), (DWORD)(nCellHeight), (DWORD)(ptChars), (DWORD)(pptFont)))
#endif

#ifndef SGdiDeleteObject
#define SGdiDeleteObject(ptObj) \
	((BOOL)StormOrdinal383((DWORD)(ptObj)))
#endif

#ifndef SGdiExtTextOut
#define SGdiExtTextOut(pbDest, nX, nY, prcClip, dwColor, nForeground, nBackground, pszText, nLength) \
	((BOOL)StormOrdinal385((DWORD)(pbDest), (DWORD)(nX), (DWORD)(nY), (DWORD)(prcClip), (DWORD)(dwColor), \
		(DWORD)(nForeground), (DWORD)(nBackground), (DWORD)(pszText), (DWORD)(nLength)))
#endif

#ifndef SGdiImportFont
#define SGdiImportFont(hFont, pptFont) \
	((BOOL)StormOrdinal386((DWORD)(hFont), (DWORD)(pptFont)))
#endif

#ifndef SGdiLoadFont
#define SGdiLoadFont(pszName, nCellWidth, nCellHeight, nFixed, ptChars, pptFont)                    \
	((BOOL)StormOrdinal387((DWORD)(pszName), (DWORD)(nCellWidth), (DWORD)(nCellHeight), (DWORD)(nFixed), \
		(DWORD)(ptChars), (DWORD)(pptFont)))
#endif

#ifndef SGdiRectangle
#define SGdiRectangle(pbDest, nLeft, nTop, nRight, nBottom, dwColor)                   \
	((BOOL)StormOrdinal388((DWORD)(pbDest), (DWORD)(nLeft), (DWORD)(nTop), (DWORD)(nRight), \
		(DWORD)(nBottom), (DWORD)(dwColor)))
#endif

#ifndef SGdiSelectObject
#define SGdiSelectObject(ptObj) \
	((BOOL)StormOrdinal389((DWORD)(ptObj)))
#endif

#ifndef SGdiSetPitch
#define SGdiSetPitch(nPitch) \
	((BOOL)StormOrdinal390((DWORD)(nPitch)))
#endif

#ifndef SGdiTextOut
#define SGdiTextOut(pbDest, nX, nY, dwColor, pszText, nLength)                                       \
	((BOOL)StormOrdinal391((DWORD)(pbDest), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(pszText), \
		(DWORD)(nLength)))
#endif

#ifndef SGdiGetTextExtent
#define SGdiGetTextExtent(pszText, nLength, ptSize) \
	((BOOL)StormOrdinal393((DWORD)(pszText), (DWORD)(nLength), (DWORD)(ptSize)))
#endif

#ifndef SMemAlloc
#define SMemAlloc(dwBytes, pszFile, nLine, dwFlags) \
	((void *)StormOrdinal401((DWORD)(dwBytes), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(dwFlags)))
#endif

#ifndef SMemFree
#define SMemFree(pMemory, pszFile, nLine, dwFlags) \
	((BOOL)StormOrdinal403((DWORD)(pMemory), (DWORD)(pszFile), (DWORD)(nLine), (DWORD)(dwFlags)))
#endif

#ifndef SMemGetSize
#define SMemGetSize(pMemory, pszFile, nLine) \
	StormOrdinal404((DWORD)(pMemory), (DWORD)(pszFile), (DWORD)(nLine))
#endif

#ifndef SMemReAlloc
#define SMemReAlloc(pMemory, dwBytes, pszFile, nLine, dwFlags)                                \
	((void *)StormOrdinal405((DWORD)(pMemory), (DWORD)(dwBytes), (DWORD)(pszFile), (DWORD)(nLine), \
		(DWORD)(dwFlags)))
#endif

#ifndef SMsgDispatchMessage
#define SMsgDispatchMessage(hWnd, uMsg, wParam, lParam, pfHandled, plResult)          \
	((BOOL)StormOrdinal412((DWORD)(hWnd), (DWORD)(uMsg), (DWORD)(wParam), (DWORD)(lParam), \
		(DWORD)(pfHandled), (DWORD)(plResult)))
#endif

#ifndef SMsgRunMessageLoop
#define SMsgRunMessageLoop(pfnIdle, fCleanup) \
	((int)StormOrdinal413((DWORD)(pfnIdle), (DWORD)(fCleanup)))
#endif

#ifndef SMsgRegisterCommand
#define SMsgRegisterCommand(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal414((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef SMsgRegisterKeyDown
#define SMsgRegisterKeyDown(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal415((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef SMsgRegisterKeyUp
#define SMsgRegisterKeyUp(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal416((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef SMsgRegisterMessage
#define SMsgRegisterMessage(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal417((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef SMsgPopRegisterState
#define SMsgPopRegisterState(hWnd) \
	((BOOL)StormOrdinal418((DWORD)(hWnd)))
#endif

#ifndef SMsgPushRegisterState
#define SMsgPushRegisterState(hWnd) \
	((BOOL)StormOrdinal419((DWORD)(hWnd)))
#endif

#ifndef SRegLoadData
#define SRegLoadData(pszKey, pszValue, dwFlags, pData, dwBufferSize, pdwDataSize)           \
	((BOOL)StormOrdinal421((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pData), \
		(DWORD)(dwBufferSize), (DWORD)(pdwDataSize)))
#endif

#ifndef SRegLoadString
#define SRegLoadString(pszKey, pszValue, dwFlags, pszBuffer, dwBufferChars)                     \
	((BOOL)StormOrdinal422((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszBuffer), \
		(DWORD)(dwBufferChars)))
#endif

#ifndef SRegLoadValue
#define SRegLoadValue(pszKey, pszValue, dwFlags, pdwValue) \
	((BOOL)StormOrdinal423((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pdwValue)))
#endif

#ifndef SRegSaveData
#define SRegSaveData(pszKey, pszValue, dwFlags, pData, dwDataSize)                          \
	((BOOL)StormOrdinal424((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pData), \
		(DWORD)(dwDataSize)))
#endif

#ifndef SRegSaveString
#define SRegSaveString(pszKey, pszValue, dwFlags, pszString) \
	((BOOL)StormOrdinal425((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(pszString)))
#endif

#ifndef SRegSaveValue
#define SRegSaveValue(pszKey, pszValue, dwFlags, dwValue) \
	((BOOL)StormOrdinal426((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags), (DWORD)(dwValue)))
#endif

#ifndef SRegGetBaseKey
#define SRegGetBaseKey(dwFlags, pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal427((DWORD)(dwFlags), (DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef SRegDeleteValue
#define SRegDeleteValue(pszKey, pszValue, dwFlags) \
	((BOOL)StormOrdinal428((DWORD)(pszKey), (DWORD)(pszValue), (DWORD)(dwFlags)))
#endif

#ifndef STransBlt
#define STransBlt(pbSurface, nX, nY, nPitch, ptTrans) \
	((BOOL)StormOrdinal431((DWORD)(pbSurface), (DWORD)(nX), (DWORD)(nY), (DWORD)(nPitch), (DWORD)(ptTrans)))
#endif

#ifndef STransBltUsingRuns
#define STransBltUsingRuns(pbDest, pbSource, nDestPitch, nSourcePitch, ptTrans)                       \
	((BOOL)StormOrdinal432((DWORD)(pbDest), (DWORD)(pbSource), (DWORD)(nDestPitch), (DWORD)(nSourcePitch), \
		(DWORD)(ptTrans)))
#endif

#ifndef STransCreateInclusive
#define STransCreateInclusive(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans) \
	((BOOL)StormOrdinal433((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(dwBitDepth),    \
		(DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef STransDelete
#define STransDelete(ptTrans) \
	((BOOL)StormOrdinal434((DWORD)(ptTrans)))
#endif

#ifndef STransDuplicate
#define STransDuplicate(ptSource, pptTrans) \
	((BOOL)StormOrdinal436((DWORD)(ptSource), (DWORD)(pptTrans)))
#endif

#ifndef STransIntersectDirtyArray
#define STransIntersectDirtyArray(ptTrans, pbDirty, bMask, pptTrans) \
	((BOOL)StormOrdinal437((DWORD)(ptTrans), (DWORD)(pbDirty), (DWORD)(bMask), (DWORD)(pptTrans)))
#endif

#ifndef STransInvertMask
#define STransInvertMask(ptSource, pptTrans) \
	((BOOL)StormOrdinal438((DWORD)(ptSource), (DWORD)(pptTrans)))
#endif

#ifndef STransLoadInclusive
#define STransLoadInclusive(pszName, prcArea, dwColorKey, pptTrans) \
	((BOOL)StormOrdinal439((DWORD)(pszName), (DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef STransSetDirtyArrayInfo
#define STransSetDirtyArrayInfo(nScreenWidth, nScreenHeight, nCellWidth, nCellHeight)     \
	((BOOL)StormOrdinal440((DWORD)(nScreenWidth), (DWORD)(nScreenHeight), (DWORD)(nCellWidth), \
		(DWORD)(nCellHeight)))
#endif

#ifndef STransUpdateDirtyArray
#define STransUpdateDirtyArray(pbDirty, bMask, nX, nY, ptTrans, dwReserved)                         \
	((BOOL)StormOrdinal441((DWORD)(pbDirty), (DWORD)(bMask), (DWORD)(nX), (DWORD)(nY), (DWORD)(ptTrans), \
		(DWORD)(dwReserved)))
#endif

#ifndef STransIsPixelInMask
#define STransIsPixelInMask(ptTrans, nX, nY) \
	((BOOL)StormOrdinal442((DWORD)(ptTrans), (DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef STransCombineMasks
#define STransCombineMasks(ptTrans1, ptTrans2, nX, nY, dwFlags, pptTrans)                               \
	((BOOL)StormOrdinal443((DWORD)(ptTrans1), (DWORD)(ptTrans2), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwFlags), \
		(DWORD)(pptTrans)))
#endif

#ifndef STransCreateMaskInclusive
#define STransCreateMaskInclusive(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans) \
	((BOOL)StormOrdinal444((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(dwBitDepth),        \
		(DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef STransCreate
#define STransCreate(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans)       \
	((BOOL)StormOrdinal445((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(dwBitDepth), \
		(DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef STransCreateMask
#define STransCreateMask(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans)   \
	((BOOL)StormOrdinal446((DWORD)(pbBits), (DWORD)(nWidth), (DWORD)(nHeight), (DWORD)(dwBitDepth), \
		(DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef STransLoad
#define STransLoad(pszName, prcArea, dwColorKey, pptTrans) \
	((BOOL)StormOrdinal447((DWORD)(pszName), (DWORD)(prcArea), (DWORD)(dwColorKey), (DWORD)(pptTrans)))
#endif

#ifndef SVidDestroy
#define SVidDestroy() \
	((BOOL)StormOrdinal451())
#endif

#ifndef SVidGetSize
#define SVidGetSize(ptVideo, pdwWidth, pdwHeight, pdwBitDepth) \
	((BOOL)StormOrdinal452((DWORD)(ptVideo), (DWORD)(pdwWidth), (DWORD)(pdwHeight), (DWORD)(pdwBitDepth)))
#endif

#ifndef SVidInitialize
#define SVidInitialize(pDirectSound) \
	((BOOL)StormOrdinal453((DWORD)(pDirectSound)))
#endif

#ifndef SVidPlayBegin
#define SVidPlayBegin(pszName, pvBuffer, prc, ptSize, ptPal, dwFlags, phVideo)            \
	((BOOL)StormOrdinal454((DWORD)(pszName), (DWORD)(pvBuffer), (DWORD)(prc), (DWORD)(ptSize), \
		(DWORD)(ptPal), (DWORD)(dwFlags), (DWORD)(phVideo)))
#endif

#ifndef SVidPlayBeginFromMemory
#define SVidPlayBeginFromMemory(pbData, dwSize, pvBuffer, prc, ptSize, ptPal, dwFlags, phVideo) \
	((BOOL)StormOrdinal455((DWORD)(pbData), (DWORD)(dwSize), (DWORD)(pvBuffer), (DWORD)(prc),        \
		(DWORD)(ptSize), (DWORD)(ptPal), (DWORD)(dwFlags), (DWORD)(phVideo)))
#endif

#ifndef SVidPlayContinueSingle
#define SVidPlayContinueSingle(ptVideo, fForce, pfEnd) \
	((BOOL)StormOrdinal457((DWORD)(ptVideo), (DWORD)(fForce), (DWORD)(pfEnd)))
#endif

#ifndef SVidPlayEnd
#define SVidPlayEnd(ptVideo) \
	((BOOL)StormOrdinal458((DWORD)(ptVideo)))
#endif

#ifndef SVidSetVolume
#define SVidSetVolume(ptVideo, nVolume, nPan, dwTrack) \
	((BOOL)StormOrdinal459((DWORD)(ptVideo), (DWORD)(nVolume), (DWORD)(nPan), (DWORD)(dwTrack)))
#endif

#ifndef SErrDisplayError
#define SErrDisplayError(dwErrCode, pszName, nLine, pszText, fAllowContinue, dwExitCode)      \
	((BOOL)StormOrdinal461((DWORD)(dwErrCode), (DWORD)(pszName), (DWORD)(nLine), (DWORD)(pszText), \
		(DWORD)(fAllowContinue), (DWORD)(dwExitCode)))
#endif

#ifndef SErrGetErrorStr
#define SErrGetErrorStr(dwErrCode, pszBuffer, dwBufferChars) \
	((BOOL)StormOrdinal462((DWORD)(dwErrCode), (DWORD)(pszBuffer), (DWORD)(dwBufferChars)))
#endif

#ifndef SErrGetLastError
#define SErrGetLastError() \
	((DWORD(__stdcall *)(void))StormOrdinal463)()
#endif

#ifndef SErrAddMessageSource
#define SErrAddMessageSource(wFacility, hModule, dwUnused) \
	((BOOL)StormOrdinal464((DWORD)(wFacility), (DWORD)(hModule), (DWORD)(dwUnused)))
#endif

#ifndef SErrSetLastError
#define SErrSetLastError(dwError) \
	StormOrdinal465((DWORD)(dwError))
#endif

#ifndef SErrReportUnreleasedHandle
#define SErrReportUnreleasedHandle(pszName) \
	StormOrdinal467((DWORD)(pszName))
#endif

#ifndef SErrSetFatalGuard
#define SErrSetFatalGuard(fGuard) \
	StormOrdinal468((DWORD)(fGuard))
#endif

#ifndef SErrRegisterHandler
#define SErrRegisterHandler(pfnHandler) \
	StormOrdinal469((DWORD)(pfnHandler))
#endif

#ifndef SErrUnregisterHandler
#define SErrUnregisterHandler(pfnHandler) \
	((DWORD(__stdcall *)(DWORD))StormOrdinal470)((DWORD)(pfnHandler))
#endif

#ifndef SCmdGetBool
#define SCmdGetBool(dwId) \
	((BOOL)StormOrdinal472((DWORD)(dwId)))
#endif

#ifndef SCmdGetNum
#define SCmdGetNum(dwId) \
	((DWORD(__stdcall *)(DWORD))StormOrdinal473)((DWORD)(dwId))
#endif

#ifndef SCmdProcess
#define SCmdProcess(pszCommandLine, fSkipFirst, pfnExtra, pfnError)                    \
	((BOOL)StormOrdinal475((DWORD)(pszCommandLine), (DWORD)(fSkipFirst), (DWORD)(pfnExtra), \
		(DWORD)(pfnError)))
#endif

#ifndef SCmdRegisterArgList
#define SCmdRegisterArgList(ptArgs, dwCount) \
	((BOOL)StormOrdinal476((DWORD)(ptArgs), (DWORD)(dwCount)))
#endif

#ifndef SCmdRegisterArgument
#define SCmdRegisterArgument(dwFlags, dwId, pszName, pVariable, dwVariableSize, dwBits, dwMask, \
	pfnCallback)                                                                                     \
	((BOOL)StormOrdinal477((DWORD)(dwFlags), (DWORD)(dwId), (DWORD)(pszName), (DWORD)(pVariable),    \
		(DWORD)(dwVariableSize), (DWORD)(dwBits), (DWORD)(dwMask), (DWORD)(pfnCallback)))
#endif

#ifndef SCmdIsArgumentSet
#define SCmdIsArgumentSet(dwId) \
	((BOOL)((DWORD(__stdcall *)(DWORD))StormOrdinal478)((DWORD)(dwId)))
#endif

#ifndef SCmdProcessCommandLine
#define SCmdProcessCommandLine(pfnExtra, pfnError) \
	((BOOL)StormOrdinal479((DWORD)(pfnExtra), (DWORD)(pfnError)))
#endif

#ifndef SMemFindNextBlock
#define SMemFindNextBlock(dwHeap, pPrev, ppNext, ptInfo) \
	((BOOL)StormOrdinal481((DWORD)(dwHeap), (DWORD)(pPrev), (DWORD)(ppNext), (DWORD)(ptInfo)))
#endif

#ifndef SMemFindNextHeap
#define SMemFindNextHeap(dwPrev, pdwNext, ptInfo) \
	((BOOL)StormOrdinal482((DWORD)(dwPrev), (DWORD)(pdwNext), (DWORD)(ptInfo)))
#endif

#ifndef SMemGetHeapByCaller
#define SMemGetHeapByCaller(pszFile, nLine) \
	StormOrdinal483((DWORD)(pszFile), (DWORD)(nLine))
#endif

#ifndef SMemGetHeapByPtr
#define SMemGetHeapByPtr(pMemory) \
	StormOrdinal484((DWORD)(pMemory))
#endif

#ifndef SMemHeapAlloc
#define SMemHeapAlloc(dwHeap, dwFlags, dwBytes) \
	((void *)StormOrdinal485((DWORD)(dwHeap), (DWORD)(dwFlags), (DWORD)(dwBytes)))
#endif

#ifndef SMemHeapCreate
#define SMemHeapCreate(dwOptions, dwInitialSize, dwMaximumSize) \
	StormOrdinal486((DWORD)(dwOptions), (DWORD)(dwInitialSize), (DWORD)(dwMaximumSize))
#endif

#ifndef SMemHeapDestroy
#define SMemHeapDestroy(dwHeap) \
	((BOOL)StormOrdinal487((DWORD)(dwHeap)))
#endif

#ifndef SMemHeapFree
#define SMemHeapFree(dwHeap, dwFlags, pMemory) \
	((BOOL)StormOrdinal488((DWORD)(dwHeap), (DWORD)(dwFlags), (DWORD)(pMemory)))
#endif

#ifndef SMemHeapReAlloc
#define SMemHeapReAlloc(dwHeap, dwFlags, pMemory, dwBytes) \
	((void *)StormOrdinal489((DWORD)(dwHeap), (DWORD)(dwFlags), (DWORD)(pMemory), (DWORD)(dwBytes)))
#endif

#ifndef SMemHeapSize
#define SMemHeapSize(dwHeap, dwFlags, pMemory)                                                \
	((DWORD(__stdcall *)(DWORD, DWORD, void *))StormOrdinal490)((DWORD)(dwHeap), (DWORD)(dwFlags), \
		(void *)(pMemory))
#endif

#ifndef SMemCopy
#define SMemCopy(pDest, pSource, dwBytes) \
	StormOrdinal491((DWORD)(pDest), (DWORD)(pSource), (DWORD)(dwBytes))
#endif

#ifndef SMemFill
#define SMemFill(pDest, dwBytes, bValue) \
	StormOrdinal492((DWORD)(pDest), (DWORD)(dwBytes), (DWORD)(bValue))
#endif

#ifndef SMemMove
#define SMemMove(pDest, pSource, dwBytes) \
	((void *)StormOrdinal493((DWORD)(pDest), (DWORD)(pSource), (DWORD)(dwBytes)))
#endif

#ifndef SMemZero
#define SMemZero(pDest, dwBytes) \
	StormOrdinal494((DWORD)(pDest), (DWORD)(dwBytes))
#endif

#ifndef SMemCmp
#define SMemCmp(p1, p2, dwBytes) \
	((int)StormOrdinal495((DWORD)(p1), (DWORD)(p2), (DWORD)(dwBytes)))
#endif

#ifndef SMemSetDebugFlags
#define SMemSetDebugFlags(dwFlags, bMask) \
	StormOrdinal496((DWORD)(dwFlags), (DWORD)(bMask))
#endif

#ifndef SMemDumpState
#define SMemDumpState(pfnCallback, pParam) \
	((BOOL)StormOrdinal497((DWORD)(pfnCallback), (DWORD)(pParam)))
#endif

#ifndef SStrCopy
#define SStrCopy(pszDest, pszSource, dwMaxLength) \
	StormOrdinal501((DWORD)(pszDest), (DWORD)(pszSource), (DWORD)(dwMaxLength))
#endif

#ifndef SStrHash
#define SStrHash(pszString, dwFlags, dwSeed) \
	StormOrdinal502((DWORD)(pszString), (DWORD)(dwFlags), (DWORD)(dwSeed))
#endif

#ifndef SStrAppend
#define SStrAppend(pszDest, pszSource, dwMaxLength) \
	StormOrdinal503((DWORD)(pszDest), (DWORD)(pszSource), (DWORD)(dwMaxLength))
#endif

#ifndef SStrTokenize
#define SStrTokenize(ppszString, pszBuffer, dwBufferChars, pszWhitespace, pfQuoted)                     \
	StormOrdinal504((DWORD)(ppszString), (DWORD)(pszBuffer), (DWORD)(dwBufferChars), (DWORD)(pszWhitespace), \
		(DWORD)(pfQuoted))
#endif

#ifndef SStrChrAnyDirection
#define SStrChrAnyDirection(pszString, chFind, fReverse) \
	((char *)StormOrdinal505((DWORD)(pszString), (DWORD)(chFind), (DWORD)(fReverse)))
#endif

#ifndef SStrLen
#define SStrLen(pszString) \
	StormOrdinal506((DWORD)(pszString))
#endif

#ifndef SStrDup
#define SStrDup(pszString) \
	((char *)StormOrdinal507((DWORD)(pszString)))
#endif

#ifndef SStrCmp
#define SStrCmp(pszString1, pszString2, dwMaxLength) \
	((int)StormOrdinal508((DWORD)(pszString1), (DWORD)(pszString2), (DWORD)(dwMaxLength)))
#endif

#ifndef SStrCmpI
#define SStrCmpI(pszString1, pszString2, dwMaxLength) \
	((int)StormOrdinal509((DWORD)(pszString1), (DWORD)(pszString2), (DWORD)(dwMaxLength)))
#endif

#ifndef SMsgBreakHandlerChain
#define SMsgBreakHandlerChain(ptParams) \
	((BOOL)StormOrdinal511((DWORD)(ptParams)))
#endif

#ifndef SMsgUnregisterCommand
#define SMsgUnregisterCommand(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal512((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef SMsgUnregisterKeyDown
#define SMsgUnregisterKeyDown(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal513((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef SMsgUnregisterKeyUp
#define SMsgUnregisterKeyUp(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal514((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef SMsgUnregisterMessage
#define SMsgUnregisterMessage(hWnd, dwId, pfnHandler) \
	((BOOL)StormOrdinal515((DWORD)(hWnd), (DWORD)(dwId), (DWORD)(pfnHandler)))
#endif

#ifndef SMsgGetDefWindowProc
#define SMsgGetDefWindowProc(dwReserved) \
	StormOrdinal516((DWORD)(dwReserved))
#endif

#ifndef SDrawSetWindow
#define SDrawSetWindow(hWnd) \
	((BOOL)StormOrdinal517((DWORD)(hWnd)))
#endif

#ifndef SDrawGetWindow
#define SDrawGetWindow() \
	((HWND)((DWORD(__stdcall *)(void))StormOrdinal518)())
#endif

#ifndef SRgnClear
#define SRgnClear(hRgn) \
	StormOrdinal521((DWORD)(hRgn))
#endif

#ifndef SRgnCombineRect
#define SRgnCombineRect(hRgn, prc, dwParam, nMode) \
	StormOrdinal523((DWORD)(hRgn), (DWORD)(prc), (DWORD)(dwParam), (DWORD)(nMode))
#endif

#ifndef SRgnCreate
#define SRgnCreate(phRgn, dwReserved) \
	StormOrdinal524((DWORD)(phRgn), (DWORD)(dwReserved))
#endif

#ifndef SRgnDelete
#define SRgnDelete(hRgn) \
	StormOrdinal525((DWORD)(hRgn))
#endif

#ifndef SRgnDuplicate
#define SRgnDuplicate(hRgn, phNew, dwReserved) \
	StormOrdinal527((DWORD)(hRgn), (DWORD)(phNew), (DWORD)(dwReserved))
#endif

#ifndef SRgnGetRectParams
#define SRgnGetRectParams(hRgn, prc, pdwCount, pdwParams) \
	StormOrdinal528((DWORD)(hRgn), (DWORD)(prc), (DWORD)(pdwCount), (DWORD)(pdwParams))
#endif

#ifndef SRgnGetRects
#define SRgnGetRects(hRgn, pdwCount, prcRects) \
	StormOrdinal529((DWORD)(hRgn), (DWORD)(pdwCount), (DWORD)(prcRects))
#endif

#ifndef SRgnGetBoundingRect
#define SRgnGetBoundingRect(hRgn, prc) \
	StormOrdinal530((DWORD)(hRgn), (DWORD)(prc))
#endif

#ifndef SRgnIsPointInRegion
#define SRgnIsPointInRegion(hRgn, nX, nY) \
	((BOOL)StormOrdinal531((DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef SRgnIsRectInRegion
#define SRgnIsRectInRegion(hRgn, prc) \
	((BOOL)StormOrdinal532((DWORD)(hRgn), (DWORD)(prc)))
#endif

#ifndef SRgnOffset
#define SRgnOffset(hRgn, nX, nY) \
	StormOrdinal533((DWORD)(hRgn), (DWORD)(nX), (DWORD)(nY))
#endif

#ifndef SRgnGetRectParamsf
#define SRgnGetRectParamsf(hRgn, prc, pdwCount, pdwParams) \
	StormOrdinal535((DWORD)(hRgn), (DWORD)(prc), (DWORD)(pdwCount), (DWORD)(pdwParams))
#endif

#ifndef SRgnGetRectsf
#define SRgnGetRectsf(hRgn, pdwCount, prcRects) \
	StormOrdinal536((DWORD)(hRgn), (DWORD)(pdwCount), (DWORD)(prcRects))
#endif

#ifndef SRgnGetBoundingRectf
#define SRgnGetBoundingRectf(hRgn, prc) \
	StormOrdinal537((DWORD)(hRgn), (DWORD)(prc))
#endif

#ifndef SRgnIsRectInRegionf
#define SRgnIsRectInRegionf(hRgn, prc) \
	((BOOL)StormOrdinal539((DWORD)(hRgn), (DWORD)(prc)))
#endif

#ifndef SLogClose
#define SLogClose(dwLog) \
	StormOrdinal541((DWORD)(dwLog))
#endif

#ifndef SLogCreate
#define SLogCreate(pszFile, dwUnused, pdwLog) \
	((BOOL)StormOrdinal542((DWORD)(pszFile), (DWORD)(dwUnused), (DWORD)(pdwLog)))
#endif

#ifndef SLogSetTimeStamps
#define SLogSetTimeStamps(dwLog, fTime) \
	StormOrdinal543((DWORD)(dwLog), (DWORD)(fTime))
#endif

#ifndef SLogDump
#define SLogDump(dwLog, pbBuffer, dwBytes) \
	StormOrdinal544((DWORD)(dwLog), (DWORD)(pbBuffer), (DWORD)(dwBytes))
#endif

#ifndef SLogFlush
#define SLogFlush(dwLog) \
	StormOrdinal545((DWORD)(dwLog))
#endif

#ifndef SLogFlushAll
#define SLogFlushAll() \
	((DWORD(__stdcall *)(void))StormOrdinal546)()
#endif

#ifndef SLogPend
#define SLogPend \
	StormOrdinal547
#endif

#ifndef SLogSetIndent
#define SLogSetIndent(dwLog, nIndent) \
	((int)StormOrdinal549((DWORD)(dwLog), (DWORD)(nIndent)))
#endif

#ifndef SLogAddIndent
#define SLogAddIndent(dwLog, nDelta) \
	((int)StormOrdinal550((DWORD)(dwLog), (DWORD)(nDelta)))
#endif

#ifndef SCompCompress
#define SCompCompress(pbDest, pdwDestSize, pbSource, dwSize, dwMethods, nType, nLevel)           \
	((BOOL)StormOrdinal551((DWORD)(pbDest), (DWORD)(pdwDestSize), (DWORD)(pbSource), (DWORD)(dwSize), \
		(DWORD)(dwMethods), (DWORD)(nType), (DWORD)(nLevel)))
#endif

#ifndef SCompDecompress
#define SCompDecompress(pbDest, pdwDestSize, pbSource, dwSize) \
	((BOOL)StormOrdinal552((DWORD)(pbDest), (DWORD)(pdwDestSize), (DWORD)(pbSource), (DWORD)(dwSize)))
#endif

#ifndef SErrDisplayErrorFmt
#define SErrDisplayErrorFmt \
	StormOrdinal562
#endif

#ifndef SErrIsDisplayingError
#define SErrIsDisplayingError() \
	((BOOL)((DWORD(__stdcall *)(void))StormOrdinal563)())
#endif

#ifndef SErrSetAssertLocation
#define SErrSetAssertLocation(pszFile, nLine) \
	StormOrdinal564((DWORD)(pszFile), (DWORD)(nLine))
#endif

#ifndef SStrChr
#define SStrChr(pszString, chFind) \
	((char *)StormOrdinal571((DWORD)(pszString), (DWORD)(chFind)))
#endif

#ifndef SStrChrR
#define SStrChrR(pszString, chFind) \
	((char *)StormOrdinal572((DWORD)(pszString), (DWORD)(chFind)))
#endif

#ifndef SStrToInt
#define SStrToInt(pszString) \
	StormOrdinal575((DWORD)(pszString))
#endif

#ifndef SStrToUnsigned
#define SStrToUnsigned(pszString) \
	StormOrdinal576((DWORD)(pszString))
#endif

#ifndef SStrPrintf
#define SStrPrintf \
	StormOrdinal578
#endif

#ifndef SBigAdd
#define SBigAdd(ptDest, ptA, ptB) \
	StormOrdinal601((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef SBigAnd
#define SBigAnd(ptDest, ptA, ptB) \
	StormOrdinal602((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef SBigCompare
#define SBigCompare(ptA, ptB) \
	((int)StormOrdinal603((DWORD)(ptA), (DWORD)(ptB)))
#endif

#ifndef SBigCopy
#define SBigCopy(ptDest, ptSource) \
	StormOrdinal604((DWORD)(ptDest), (DWORD)(ptSource))
#endif

#ifndef SBigDec
#define SBigDec(ptDest, ptSource) \
	StormOrdinal605((DWORD)(ptDest), (DWORD)(ptSource))
#endif

#ifndef SBigDel
#define SBigDel(ptBig) \
	StormOrdinal606((DWORD)(ptBig))
#endif

#ifndef SBigDiv
#define SBigDiv(ptQuot, ptA, ptB) \
	StormOrdinal607((DWORD)(ptQuot), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef SBigFindPrime
#define SBigFindPrime(ptDest, dwBits, ptSeed, ptExponent) \
	StormOrdinal608((DWORD)(ptDest), (DWORD)(dwBits), (DWORD)(ptSeed), (DWORD)(ptExponent))
#endif

#ifndef SBigFromBinary
#define SBigFromBinary(ptBig, pbData, dwBytes) \
	StormOrdinal609((DWORD)(ptBig), (DWORD)(pbData), (DWORD)(dwBytes))
#endif

#ifndef SBigFromStr
#define SBigFromStr(ptBig, pszString) \
	StormOrdinal610((DWORD)(ptBig), (DWORD)(pszString))
#endif

#ifndef SBigFromStuffed
#define SBigFromStuffed(ptBig, pbData, dwBytes, pdwUsed) \
	StormOrdinal611((DWORD)(ptBig), (DWORD)(pbData), (DWORD)(dwBytes), (DWORD)(pdwUsed))
#endif

#ifndef SBigFromUnsigned
#define SBigFromUnsigned(ptBig, dwValue) \
	StormOrdinal612((DWORD)(ptBig), (DWORD)(dwValue))
#endif

#ifndef SBigGcd
#define SBigGcd(ptDest, ptA, ptB) \
	StormOrdinal613((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef SBigInc
#define SBigInc(ptDest, ptSource) \
	StormOrdinal614((DWORD)(ptDest), (DWORD)(ptSource))
#endif

#ifndef SBigInvMod
#define SBigInvMod(ptDest, ptA, ptMod) \
	StormOrdinal615((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptMod))
#endif

#ifndef SBigIsEven
#define SBigIsEven(ptBig) \
	((BOOL)StormOrdinal616((DWORD)(ptBig)))
#endif

#ifndef SBigIsOdd
#define SBigIsOdd(ptBig) \
	((BOOL)StormOrdinal617((DWORD)(ptBig)))
#endif

#ifndef SBigIsOne
#define SBigIsOne(ptBig) \
	((BOOL)StormOrdinal618((DWORD)(ptBig)))
#endif

#ifndef SBigIsPrime
#define SBigIsPrime(ptBig) \
	((BOOL)StormOrdinal619((DWORD)(ptBig)))
#endif

#ifndef SBigIsZero
#define SBigIsZero(ptBig) \
	((BOOL)StormOrdinal620((DWORD)(ptBig)))
#endif

#ifndef SBigMod
#define SBigMod(ptRem, ptA, ptB) \
	StormOrdinal621((DWORD)(ptRem), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef SBigMul
#define SBigMul(ptDest, ptA, ptB) \
	StormOrdinal622((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef SBigMulMod
#define SBigMulMod(ptDest, ptA, ptB, ptMod) \
	StormOrdinal623((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB), (DWORD)(ptMod))
#endif

#ifndef SBigNew
#define SBigNew(pptBig) \
	StormOrdinal624((DWORD)(pptBig))
#endif

#ifndef SBigNot
#define SBigNot(ptDest, ptSource) \
	StormOrdinal625((DWORD)(ptDest), (DWORD)(ptSource))
#endif

#ifndef SBigOr
#define SBigOr(ptDest, ptA, ptB) \
	StormOrdinal626((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef SBigPow
#define SBigPow(ptDest, ptBase, dwExponent) \
	StormOrdinal627((DWORD)(ptDest), (DWORD)(ptBase), (DWORD)(dwExponent))
#endif

#ifndef SBigPowMod
#define SBigPowMod(ptDest, ptBase, ptExponent, ptMod) \
	StormOrdinal628((DWORD)(ptDest), (DWORD)(ptBase), (DWORD)(ptExponent), (DWORD)(ptMod))
#endif

#ifndef SBigRand
#define SBigRand(ptDest, ptMod, ptState) \
	StormOrdinal629((DWORD)(ptDest), (DWORD)(ptMod), (DWORD)(ptState))
#endif

#ifndef SBigSetPowerOfTwo
#define SBigSetPowerOfTwo(ptBig, dwBit) \
	StormOrdinal630((DWORD)(ptBig), (DWORD)(dwBit))
#endif

#ifndef SBigSetOne
#define SBigSetOne(ptBig) \
	StormOrdinal631((DWORD)(ptBig))
#endif

#ifndef SBigSetZero
#define SBigSetZero(ptBig) \
	StormOrdinal632((DWORD)(ptBig))
#endif

#ifndef SBigShl
#define SBigShl(ptDest, ptSource, dwBits) \
	StormOrdinal633((DWORD)(ptDest), (DWORD)(ptSource), (DWORD)(dwBits))
#endif

#ifndef SBigShr
#define SBigShr(ptDest, ptSource, dwBits) \
	StormOrdinal634((DWORD)(ptDest), (DWORD)(ptSource), (DWORD)(dwBits))
#endif

#ifndef SBigSquare
#define SBigSquare(ptDest, ptA) \
	StormOrdinal635((DWORD)(ptDest), (DWORD)(ptA))
#endif

#ifndef SBigSubtract
#define SBigSubtract(ptDest, ptA, ptB) \
	StormOrdinal636((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef SBigToBinaryArray
#define SBigToBinaryArray(ptBig, ptOut, fAppend) \
	StormOrdinal637((DWORD)(ptBig), (DWORD)(ptOut), (DWORD)(fAppend))
#endif

#ifndef SBigToBinaryBuffer
#define SBigToBinaryBuffer(ptBig, pbOut, dwMax, pdwBytes) \
	StormOrdinal638((DWORD)(ptBig), (DWORD)(pbOut), (DWORD)(dwMax), (DWORD)(pdwBytes))
#endif

#ifndef SBigToBinaryPtr
#define SBigToBinaryPtr(ptBig, ppbData, pdwBytes) \
	StormOrdinal639((DWORD)(ptBig), (DWORD)(ppbData), (DWORD)(pdwBytes))
#endif

#ifndef SBigToStrArray
#define SBigToStrArray(ptBig, ptOut, fAppend) \
	StormOrdinal640((DWORD)(ptBig), (DWORD)(ptOut), (DWORD)(fAppend))
#endif

#ifndef SBigToStrBuffer
#define SBigToStrBuffer(ptBig, pszOut, dwMax) \
	StormOrdinal641((DWORD)(ptBig), (DWORD)(pszOut), (DWORD)(dwMax))
#endif

#ifndef SBigToStrPtr
#define SBigToStrPtr(ptBig, ppszOut) \
	StormOrdinal642((DWORD)(ptBig), (DWORD)(ppszOut))
#endif

#ifndef SBigToStuffedArray
#define SBigToStuffedArray(ptBig, ptOut, fAppend) \
	StormOrdinal643((DWORD)(ptBig), (DWORD)(ptOut), (DWORD)(fAppend))
#endif

#ifndef SBigToStuffedBuffer
#define SBigToStuffedBuffer(ptBig, pbOut, dwMax, pdwBytes) \
	StormOrdinal644((DWORD)(ptBig), (DWORD)(pbOut), (DWORD)(dwMax), (DWORD)(pdwBytes))
#endif

#ifndef SBigToStuffedPtr
#define SBigToStuffedPtr(ptBig, ppbData, pdwBytes) \
	StormOrdinal645((DWORD)(ptBig), (DWORD)(ppbData), (DWORD)(pdwBytes))
#endif

#ifndef SBigToUnsigned
#define SBigToUnsigned(ptBig, pdwValue) \
	StormOrdinal646((DWORD)(ptBig), (DWORD)(pdwValue))
#endif

#ifndef SBigXor
#define SBigXor(ptDest, ptA, ptB) \
	StormOrdinal647((DWORD)(ptDest), (DWORD)(ptA), (DWORD)(ptB))
#endif

#ifndef SNetCreateGameRaw
#define SNetCreateGameRaw StormOrdinal101
#endif
#ifndef SNetDestroyRaw
#define SNetDestroyRaw StormOrdinal102
#endif
#ifndef StormSNetEnumDevicesRaw
#define StormSNetEnumDevicesRaw StormOrdinal103_ThisCall
#endif
#ifndef StormSNetEnumGamesRaw
#define StormSNetEnumGamesRaw StormOrdinal104_ThisCall
#endif
#ifndef SNetEnumProvidersRaw
#define SNetEnumProvidersRaw StormOrdinal105
#endif
#ifndef SNetDropPlayerRaw
#define SNetDropPlayerRaw StormOrdinal106
#endif
#ifndef SNetGetGameInfoRaw
#define SNetGetGameInfoRaw StormOrdinal107
#endif
#ifndef SNetGetNetworkLatencyRaw
#define SNetGetNetworkLatencyRaw StormOrdinal108
#endif
#ifndef SNetGetNumPlayersRaw
#define SNetGetNumPlayersRaw StormOrdinal109
#endif
#ifndef SNetGetOwnerTurnsWaitingRaw
#define SNetGetOwnerTurnsWaitingRaw StormOrdinal110
#endif
#ifndef SNetGetPerformanceDataRaw
#define SNetGetPerformanceDataRaw StormOrdinal111
#endif
#ifndef SNetGetPlayerCapsRaw
#define SNetGetPlayerCapsRaw StormOrdinal112
#endif
#ifndef SNetGetPlayerNameRaw
#define SNetGetPlayerNameRaw StormOrdinal113
#endif
#ifndef SNetGetProviderCapsRaw
#define SNetGetProviderCapsRaw StormOrdinal114
#endif
#ifndef SNetGetTurnsInTransitRaw
#define SNetGetTurnsInTransitRaw StormOrdinal115
#endif
#ifndef SNetInitializeDeviceRaw
#define SNetInitializeDeviceRaw StormOrdinal116
#endif
#ifndef SNetInitializeProviderRaw
#define SNetInitializeProviderRaw StormOrdinal117
#endif
#ifndef SNetJoinGameRaw
#define SNetJoinGameRaw StormOrdinal118
#endif
#ifndef SNetLeaveGameRaw
#define SNetLeaveGameRaw StormOrdinal119
#endif
#ifndef SNetPerformUpgradeRaw
#define SNetPerformUpgradeRaw StormOrdinal120
#endif
#ifndef SNetReceiveMessageRaw
#define SNetReceiveMessageRaw StormOrdinal121
#endif
#ifndef SNetReceiveTurnsRaw
#define SNetReceiveTurnsRaw StormOrdinal122
#endif
#ifndef SNetRegisterEventHandlerRaw
#define SNetRegisterEventHandlerRaw StormOrdinal123
#endif
#ifndef SNetResetLatencyMeasurementsRaw
#define SNetResetLatencyMeasurementsRaw StormOrdinal124
#endif
#ifndef SNetSelectGameRaw
#define SNetSelectGameRaw StormOrdinal125
#endif
#ifndef SNetSelectProviderRaw
#define SNetSelectProviderRaw StormOrdinal126
#endif
#ifndef SNetSendMessageRaw
#define SNetSendMessageRaw StormOrdinal127
#endif
#ifndef SNetSendTurnRaw
#define SNetSendTurnRaw StormOrdinal128
#endif
#ifndef SNetSetBasePlayerRaw
#define SNetSetBasePlayerRaw StormOrdinal129
#endif
#ifndef SNetSetGameModeRaw
#define SNetSetGameModeRaw StormOrdinal130
#endif
#ifndef SNetUnregisterEventHandlerRaw
#define SNetUnregisterEventHandlerRaw StormOrdinal131
#endif
#ifndef SNetEnumGamesExRaw
#define SNetEnumGamesExRaw StormOrdinal133
#endif
#ifndef SNetSetServerChatCommandRaw
#define SNetSetServerChatCommandRaw StormOrdinal134
#endif
#ifndef SNetSendDatagramRaw
#define SNetSendDatagramRaw StormOrdinal135
#endif
#ifndef SNetReceiveDatagramRaw
#define SNetReceiveDatagramRaw StormOrdinal136
#endif
#ifndef SNetDisconnectAllRaw
#define SNetDisconnectAllRaw StormOrdinal137
#endif
#ifndef SNetCreateLadderGameRaw
#define SNetCreateLadderGameRaw StormOrdinal138
#endif
#ifndef SNetReportGameResultRaw
#define SNetReportGameResultRaw StormOrdinal139
#endif
#ifndef SNetCheckDataFileRaw
#define SNetCheckDataFileRaw StormOrdinal140
#endif
#ifndef SDlgBeginPaintRaw
#define SDlgBeginPaintRaw StormOrdinal201
#endif
#ifndef SDlgBltToWindowInclusiveRaw
#define SDlgBltToWindowInclusiveRaw StormOrdinal202
#endif
#ifndef SDlgCheckTimersRaw
#define SDlgCheckTimersRaw StormOrdinal203
#endif
#ifndef SDlgCreateDialogIndirectParamRaw
#define SDlgCreateDialogIndirectParamRaw StormOrdinal204
#endif
#ifndef SDlgCreateDialogParamRaw
#define SDlgCreateDialogParamRaw StormOrdinal205
#endif
#ifndef SDlgDefDialogProcRaw
#define SDlgDefDialogProcRaw StormOrdinal206
#endif
#ifndef SDlgDialogBoxIndirectParamRaw
#define SDlgDialogBoxIndirectParamRaw StormOrdinal208
#endif
#ifndef SDlgDialogBoxParamRaw
#define SDlgDialogBoxParamRaw StormOrdinal209
#endif
#ifndef SDlgDrawBitmapRaw
#define SDlgDrawBitmapRaw StormOrdinal210
#endif
#ifndef SDlgEndDialogRaw
#define SDlgEndDialogRaw StormOrdinal211
#endif
#ifndef SDlgEndPaintRaw
#define SDlgEndPaintRaw StormOrdinal212
#endif
#ifndef SDlgKillTimerRaw
#define SDlgKillTimerRaw StormOrdinal213
#endif
#ifndef SDlgSetBaseFontRaw
#define SDlgSetBaseFontRaw StormOrdinal214
#endif
#ifndef SDlgSetBitmapInclusiveRaw
#define SDlgSetBitmapInclusiveRaw StormOrdinal215
#endif
#ifndef SDlgSetControlBitmapsRaw
#define SDlgSetControlBitmapsRaw StormOrdinal216
#endif
#ifndef SDlgSetSystemCursorRaw
#define SDlgSetSystemCursorRaw StormOrdinal217
#endif
#ifndef SDlgSetCursorRaw
#define SDlgSetCursorRaw StormOrdinal218
#endif
#ifndef SDlgSetTimerRaw
#define SDlgSetTimerRaw StormOrdinal219
#endif
#ifndef SDlgUpdateCursorRaw
#define SDlgUpdateCursorRaw StormOrdinal220
#endif
#ifndef SDlgBltToWindowRaw
#define SDlgBltToWindowRaw StormOrdinal221
#endif
#ifndef SDlgSetBitmapRaw
#define SDlgSetBitmapRaw StormOrdinal222
#endif
#ifndef SDlgSetLocaleRaw
#define SDlgSetLocaleRaw StormOrdinal223
#endif
#ifndef SFileAuthenticateArchiveRaw
#define SFileAuthenticateArchiveRaw StormOrdinal251
#endif
#ifndef SFileCloseArchiveRaw
#define SFileCloseArchiveRaw StormOrdinal252_ThisCall
#endif
#ifndef StormSFileCloseFileRaw
#define StormSFileCloseFileRaw StormOrdinal253_ThisCall
#endif
#ifndef SFileDdaBeginRaw
#define SFileDdaBeginRaw StormOrdinal254
#endif
#ifndef SFileDdaBeginExRaw
#define SFileDdaBeginExRaw StormOrdinal255
#endif
#ifndef SFileDdaDestroyRaw
#define SFileDdaDestroyRaw StormOrdinal256
#endif
#ifndef StormSFileDdaEndRaw
#define StormSFileDdaEndRaw StormOrdinal257_ThisCall
#endif
#ifndef SFileDdaGetPosRaw
#define SFileDdaGetPosRaw StormOrdinal258
#endif
#ifndef SFileDdaGetVolumeRaw
#define SFileDdaGetVolumeRaw StormOrdinal259
#endif
#ifndef SFileDdaInitializeRaw
#define SFileDdaInitializeRaw StormOrdinal260
#endif
#ifndef StormSFileDdaSetVolumeRaw
#define StormSFileDdaSetVolumeRaw StormOrdinal261_ThisCall
#endif
#ifndef SFileDestroyRaw
#define SFileDestroyRaw StormOrdinal262
#endif
#ifndef SFileEnableDirectAccessRaw
#define SFileEnableDirectAccessRaw StormOrdinal263
#endif
#ifndef SFileGetFileArchiveRaw
#define SFileGetFileArchiveRaw StormOrdinal264
#endif
#ifndef SFileGetFileSizeRaw
#define SFileGetFileSizeRaw StormOrdinal265
#endif
#ifndef SFileOpenArchiveRaw
#define SFileOpenArchiveRaw StormOrdinal266
#endif
#ifndef SFileOpenFileRaw
#define SFileOpenFileRaw StormOrdinal267
#endif
#ifndef SFileOpenFileExRaw
#define SFileOpenFileExRaw StormOrdinal268
#endif
#ifndef SFileReadFileRaw
#define SFileReadFileRaw StormOrdinal269
#endif
#ifndef SFileSetBasePathRaw
#define SFileSetBasePathRaw StormOrdinal270
#endif
#ifndef SFileSetFilePointerRaw
#define SFileSetFilePointerRaw StormOrdinal271
#endif
#ifndef SFileSetLocaleRaw
#define SFileSetLocaleRaw StormOrdinal272
#endif
#ifndef SFileGetBasePathRaw
#define SFileGetBasePathRaw StormOrdinal273
#endif
#ifndef SFileSetIoErrorModeRaw
#define SFileSetIoErrorModeRaw StormOrdinal274
#endif
#ifndef SFileGetArchiveNameRaw
#define SFileGetArchiveNameRaw StormOrdinal275
#endif
#ifndef SFileGetFileNameRaw
#define SFileGetFileNameRaw StormOrdinal276
#endif
#ifndef SFileGetArchiveInfoRaw
#define SFileGetArchiveInfoRaw StormOrdinal277
#endif
#ifndef SFileSetPlatformRaw
#define SFileSetPlatformRaw StormOrdinal278
#endif
#ifndef SFileLoadFileRaw
#define SFileLoadFileRaw StormOrdinal279
#endif
#ifndef SFileUnloadFileRaw
#define SFileUnloadFileRaw StormOrdinal280
#endif
#ifndef SFileLoadFileFromRaw
#define SFileLoadFileFromRaw StormOrdinal281
#endif
#ifndef SFilePrioritizeRequestRaw
#define SFilePrioritizeRequestRaw StormOrdinal282
#endif
#ifndef SFileCancelRequestRaw
#define SFileCancelRequestRaw StormOrdinal283
#endif
#ifndef SFileSetAsyncRateRaw
#define SFileSetAsyncRateRaw StormOrdinal284
#endif
#ifndef SFileSetDataChunkSizeRaw
#define SFileSetDataChunkSizeRaw StormOrdinal285
#endif
#ifndef SFileEnableSeekOptimizationRaw
#define SFileEnableSeekOptimizationRaw StormOrdinal286
#endif
#ifndef SFileReadFileExRaw
#define SFileReadFileExRaw StormOrdinal287
#endif
#ifndef SFileCancelRequestExRaw
#define SFileCancelRequestExRaw StormOrdinal288
#endif
#ifndef StormDestroyRaw
#define StormDestroyRaw StormOrdinal301
#endif
#ifndef StormGetInstanceRaw
#define StormGetInstanceRaw StormOrdinal302
#endif
#ifndef StormGetOptionRaw
#define StormGetOptionRaw StormOrdinal303
#endif
#ifndef StormSetOptionRaw
#define StormSetOptionRaw StormOrdinal304
#endif
#ifndef SBltROP3PatternRaw
#define SBltROP3PatternRaw StormOrdinal312
#endif
#ifndef SBltROP3BlockRaw
#define SBltROP3BlockRaw StormOrdinal313
#endif
#ifndef SBltROP3ClippedRaw
#define SBltROP3ClippedRaw StormOrdinal314
#endif
#ifndef SBltROP3TiledRaw
#define SBltROP3TiledRaw StormOrdinal315
#endif
#ifndef SBmpDecodeImageRaw
#define SBmpDecodeImageRaw StormOrdinal321
#endif
#ifndef SBmpLoadImageRaw
#define SBmpLoadImageRaw StormOrdinal323
#endif
#ifndef SBmpSaveImageRaw
#define SBmpSaveImageRaw StormOrdinal324
#endif
#ifndef SBmpAllocLoadImageRaw
#define SBmpAllocLoadImageRaw StormOrdinal325
#endif
#ifndef SBmpSaveImageStrideRaw
#define SBmpSaveImageStrideRaw StormOrdinal326
#endif
#ifndef SCodeCompileRaw
#define SCodeCompileRaw StormOrdinal331
#endif
#ifndef SCodeDeleteRaw
#define SCodeDeleteRaw StormOrdinal332
#endif
#ifndef SCodeExecuteRaw
#define SCodeExecuteRaw StormOrdinal334
#endif
#ifndef SCodeGetListingRaw
#define SCodeGetListingRaw StormOrdinal335
#endif
#ifndef SDrawInitializeRaw
#define SDrawInitializeRaw StormOrdinal341
#endif
#ifndef SDrawCaptureScreenRaw
#define SDrawCaptureScreenRaw StormOrdinal342
#endif
#ifndef SDrawClearSurfaceRaw
#define SDrawClearSurfaceRaw StormOrdinal343
#endif
#ifndef SDrawDestroyRaw
#define SDrawDestroyRaw StormOrdinal344
#endif
#ifndef SDrawFlipPageRaw
#define SDrawFlipPageRaw StormOrdinal345
#endif
#ifndef SDrawGetFrameWindowRaw
#define SDrawGetFrameWindowRaw StormOrdinal346
#endif
#ifndef SDrawGetObjectsRaw
#define SDrawGetObjectsRaw StormOrdinal347
#endif
#ifndef SDrawGetScreenSizeRaw
#define SDrawGetScreenSizeRaw StormOrdinal348
#endif
#ifndef SDrawGetServiceLevelRaw
#define SDrawGetServiceLevelRaw StormOrdinal349
#endif
#ifndef SDrawLockSurfaceRaw
#define SDrawLockSurfaceRaw StormOrdinal350
#endif
#ifndef SDrawManualInitializeRaw
#define SDrawManualInitializeRaw StormOrdinal351
#endif
#ifndef SDrawMessageBoxRaw
#define SDrawMessageBoxRaw StormOrdinal352
#endif
#ifndef SDrawPostCloseRaw
#define SDrawPostCloseRaw StormOrdinal353
#endif
#ifndef SDrawRealizePaletteRaw
#define SDrawRealizePaletteRaw StormOrdinal354
#endif
#ifndef StormSDrawSelectGdiSurfaceRaw
#define StormSDrawSelectGdiSurfaceRaw StormOrdinal355_ThisCall
#endif
#ifndef SDrawUnlockSurfaceRaw
#define SDrawUnlockSurfaceRaw StormOrdinal356
#endif
#ifndef SDrawUpdatePaletteRaw
#define SDrawUpdatePaletteRaw StormOrdinal357
#endif
#ifndef SDrawUpdateScreenRaw
#define SDrawUpdateScreenRaw StormOrdinal358
#endif
#ifndef SDrawWaitVerticalBlankRaw
#define SDrawWaitVerticalBlankRaw StormOrdinal359
#endif
#ifndef SEvtDispatchRaw
#define SEvtDispatchRaw StormOrdinal372
#endif
#ifndef SEvtRegisterHandlerRaw
#define SEvtRegisterHandlerRaw StormOrdinal373
#endif
#ifndef SEvtUnregisterHandlerRaw
#define SEvtUnregisterHandlerRaw StormOrdinal374
#endif
#ifndef SEvtUnregisterTypeRaw
#define SEvtUnregisterTypeRaw StormOrdinal375
#endif
#ifndef SEvtPopStateRaw
#define SEvtPopStateRaw StormOrdinal376
#endif
#ifndef SEvtPushStateRaw
#define SEvtPushStateRaw StormOrdinal377
#endif
#ifndef SEvtBreakHandlerChainRaw
#define SEvtBreakHandlerChainRaw StormOrdinal378
#endif
#ifndef SGdiBitBltRaw
#define SGdiBitBltRaw StormOrdinal381
#endif
#ifndef SGdiCreateFontRaw
#define SGdiCreateFontRaw StormOrdinal382
#endif
#ifndef SGdiDeleteObjectRaw
#define SGdiDeleteObjectRaw StormOrdinal383
#endif
#ifndef SGdiExtTextOutRaw
#define SGdiExtTextOutRaw StormOrdinal385
#endif
#ifndef SGdiImportFontRaw
#define SGdiImportFontRaw StormOrdinal386
#endif
#ifndef SGdiLoadFontRaw
#define SGdiLoadFontRaw StormOrdinal387
#endif
#ifndef SGdiRectangleRaw
#define SGdiRectangleRaw StormOrdinal388
#endif
#ifndef SGdiSelectObjectRaw
#define SGdiSelectObjectRaw StormOrdinal389
#endif
#ifndef SGdiSetPitchRaw
#define SGdiSetPitchRaw StormOrdinal390
#endif
#ifndef SGdiTextOutRaw
#define SGdiTextOutRaw StormOrdinal391
#endif
#ifndef SGdiSetTargetDimensionsRaw
#define SGdiSetTargetDimensionsRaw StormOrdinal392
#endif
#ifndef SGdiGetTextExtentRaw
#define SGdiGetTextExtentRaw StormOrdinal393
#endif
#ifndef SMemAllocRaw
#define SMemAllocRaw StormOrdinal401
#endif
#ifndef SMemFreeRaw
#define SMemFreeRaw StormOrdinal403
#endif
#ifndef SMemGetSizeRaw
#define SMemGetSizeRaw StormOrdinal404
#endif
#ifndef SMemReAllocRaw
#define SMemReAllocRaw StormOrdinal405
#endif
#ifndef SMsgDispatchMessageRaw
#define SMsgDispatchMessageRaw StormOrdinal412
#endif
#ifndef SMsgRunMessageLoopRaw
#define SMsgRunMessageLoopRaw StormOrdinal413
#endif
#ifndef SMsgRegisterCommandRaw
#define SMsgRegisterCommandRaw StormOrdinal414
#endif
#ifndef SMsgRegisterKeyDownRaw
#define SMsgRegisterKeyDownRaw StormOrdinal415
#endif
#ifndef SMsgRegisterKeyUpRaw
#define SMsgRegisterKeyUpRaw StormOrdinal416
#endif
#ifndef SMsgRegisterMessageRaw
#define SMsgRegisterMessageRaw StormOrdinal417
#endif
#ifndef SMsgPopRegisterStateRaw
#define SMsgPopRegisterStateRaw StormOrdinal418
#endif
#ifndef SMsgPushRegisterStateRaw
#define SMsgPushRegisterStateRaw StormOrdinal419
#endif
#ifndef SRegLoadDataRaw
#define SRegLoadDataRaw StormOrdinal421
#endif
#ifndef SRegLoadStringRaw
#define SRegLoadStringRaw StormOrdinal422
#endif
#ifndef SRegLoadValueRaw
#define SRegLoadValueRaw StormOrdinal423
#endif
#ifndef SRegSaveDataRaw
#define SRegSaveDataRaw StormOrdinal424
#endif
#ifndef SRegSaveStringRaw
#define SRegSaveStringRaw StormOrdinal425
#endif
#ifndef SRegSaveValueRaw
#define SRegSaveValueRaw StormOrdinal426
#endif
#ifndef SRegGetBaseKeyRaw
#define SRegGetBaseKeyRaw StormOrdinal427
#endif
#ifndef SRegDeleteValueRaw
#define SRegDeleteValueRaw StormOrdinal428
#endif
#ifndef STransBltRaw
#define STransBltRaw StormOrdinal431
#endif
#ifndef STransBltUsingRunsRaw
#define STransBltUsingRunsRaw StormOrdinal432
#endif
#ifndef STransCreateInclusiveRaw
#define STransCreateInclusiveRaw StormOrdinal433
#endif
#ifndef STransDeleteRaw
#define STransDeleteRaw StormOrdinal434
#endif
#ifndef STransDuplicateRaw
#define STransDuplicateRaw StormOrdinal436
#endif
#ifndef STransIntersectDirtyArrayRaw
#define STransIntersectDirtyArrayRaw StormOrdinal437
#endif
#ifndef STransInvertMaskRaw
#define STransInvertMaskRaw StormOrdinal438
#endif
#ifndef STransLoadInclusiveRaw
#define STransLoadInclusiveRaw StormOrdinal439
#endif
#ifndef STransSetDirtyArrayInfoRaw
#define STransSetDirtyArrayInfoRaw StormOrdinal440
#endif
#ifndef STransUpdateDirtyArrayRaw
#define STransUpdateDirtyArrayRaw StormOrdinal441
#endif
#ifndef STransIsPixelInMaskRaw
#define STransIsPixelInMaskRaw StormOrdinal442
#endif
#ifndef STransCombineMasksRaw
#define STransCombineMasksRaw StormOrdinal443
#endif
#ifndef STransCreateMaskInclusiveRaw
#define STransCreateMaskInclusiveRaw StormOrdinal444
#endif
#ifndef STransCreateRaw
#define STransCreateRaw StormOrdinal445
#endif
#ifndef STransCreateMaskRaw
#define STransCreateMaskRaw StormOrdinal446
#endif
#ifndef STransLoadRaw
#define STransLoadRaw StormOrdinal447
#endif
#ifndef SVidDestroyRaw
#define SVidDestroyRaw StormOrdinal451
#endif
#ifndef SVidGetSizeRaw
#define SVidGetSizeRaw StormOrdinal452
#endif
#ifndef SVidInitializeRaw
#define SVidInitializeRaw StormOrdinal453
#endif
#ifndef SVidPlayBeginRaw
#define SVidPlayBeginRaw StormOrdinal454
#endif
#ifndef SVidPlayBeginFromMemoryRaw
#define SVidPlayBeginFromMemoryRaw StormOrdinal455
#endif
#ifndef SVidPlayContinueRaw
#define SVidPlayContinueRaw StormOrdinal456
#endif
#ifndef SVidPlayContinueSingleRaw
#define SVidPlayContinueSingleRaw StormOrdinal457
#endif
#ifndef SVidPlayEndRaw
#define SVidPlayEndRaw StormOrdinal458
#endif
#ifndef SVidSetVolumeRaw
#define SVidSetVolumeRaw StormOrdinal459
#endif
#ifndef SErrDisplayErrorRaw
#define SErrDisplayErrorRaw StormOrdinal461
#endif
#ifndef SErrGetErrorStrRaw
#define SErrGetErrorStrRaw StormOrdinal462
#endif
#ifndef SErrGetLastErrorRaw
#define SErrGetLastErrorRaw StormOrdinal463
#endif
#ifndef SErrAddMessageSourceRaw
#define SErrAddMessageSourceRaw StormOrdinal464
#endif
#ifndef SErrSetLastErrorRaw
#define SErrSetLastErrorRaw StormOrdinal465
#endif
#ifndef SErrReportUnreleasedHandleRaw
#define SErrReportUnreleasedHandleRaw StormOrdinal467
#endif
#ifndef SErrSetFatalGuardRaw
#define SErrSetFatalGuardRaw StormOrdinal468
#endif
#ifndef SErrRegisterHandlerRaw
#define SErrRegisterHandlerRaw StormOrdinal469
#endif
#ifndef SErrUnregisterHandlerRaw
#define SErrUnregisterHandlerRaw StormOrdinal470
#endif
#ifndef SCmdGetBoolRaw
#define SCmdGetBoolRaw StormOrdinal472
#endif
#ifndef SCmdGetNumRaw
#define SCmdGetNumRaw StormOrdinal473
#endif
#ifndef SCmdGetStringRaw
#define SCmdGetStringRaw StormOrdinal474
#endif
#ifndef SCmdProcessRaw
#define SCmdProcessRaw StormOrdinal475
#endif
#ifndef SCmdRegisterArgListRaw
#define SCmdRegisterArgListRaw StormOrdinal476
#endif
#ifndef SCmdRegisterArgumentRaw
#define SCmdRegisterArgumentRaw StormOrdinal477
#endif
#ifndef SCmdIsArgumentSetRaw
#define SCmdIsArgumentSetRaw StormOrdinal478
#endif
#ifndef SCmdProcessCommandLineRaw
#define SCmdProcessCommandLineRaw StormOrdinal479
#endif
#ifndef SMemFindNextBlockRaw
#define SMemFindNextBlockRaw StormOrdinal481
#endif
#ifndef SMemFindNextHeapRaw
#define SMemFindNextHeapRaw StormOrdinal482
#endif
#ifndef SMemGetHeapByCallerRaw
#define SMemGetHeapByCallerRaw StormOrdinal483
#endif
#ifndef SMemGetHeapByPtrRaw
#define SMemGetHeapByPtrRaw StormOrdinal484
#endif
#ifndef SMemHeapAllocRaw
#define SMemHeapAllocRaw StormOrdinal485
#endif
#ifndef SMemHeapCreateRaw
#define SMemHeapCreateRaw StormOrdinal486
#endif
#ifndef SMemHeapDestroyRaw
#define SMemHeapDestroyRaw StormOrdinal487
#endif
#ifndef SMemHeapFreeRaw
#define SMemHeapFreeRaw StormOrdinal488
#endif
#ifndef SMemHeapReAllocRaw
#define SMemHeapReAllocRaw StormOrdinal489
#endif
#ifndef StormSMemHeapSizeRaw
#define StormSMemHeapSizeRaw StormOrdinal490_ThisCall
#endif
#ifndef SMemCopyRaw
#define SMemCopyRaw StormOrdinal491
#endif
#ifndef SMemFillRaw
#define SMemFillRaw StormOrdinal492
#endif
#ifndef SMemMoveRaw
#define SMemMoveRaw StormOrdinal493
#endif
#ifndef SMemZeroRaw
#define SMemZeroRaw StormOrdinal494
#endif
#ifndef SMemCmpRaw
#define SMemCmpRaw StormOrdinal495
#endif
#ifndef SMemSetDebugFlagsRaw
#define SMemSetDebugFlagsRaw StormOrdinal496
#endif
#ifndef SMemDumpStateRaw
#define SMemDumpStateRaw StormOrdinal497
#endif
#ifndef SStrCopyRaw
#define SStrCopyRaw StormOrdinal501
#endif
#ifndef SStrHashRaw
#define SStrHashRaw StormOrdinal502
#endif
#ifndef SStrAppendRaw
#define SStrAppendRaw StormOrdinal503
#endif
#ifndef SStrTokenizeRaw
#define SStrTokenizeRaw StormOrdinal504
#endif
#ifndef SStrChrAnyDirectionRaw
#define SStrChrAnyDirectionRaw StormOrdinal505
#endif
#ifndef SStrLenRaw
#define SStrLenRaw StormOrdinal506
#endif
#ifndef SStrDupRaw
#define SStrDupRaw StormOrdinal507
#endif
#ifndef SStrCmpRaw
#define SStrCmpRaw StormOrdinal508
#endif
#ifndef SStrCmpIRaw
#define SStrCmpIRaw StormOrdinal509
#endif
#ifndef SMsgBreakHandlerChainRaw
#define SMsgBreakHandlerChainRaw StormOrdinal511
#endif
#ifndef SMsgUnregisterCommandRaw
#define SMsgUnregisterCommandRaw StormOrdinal512
#endif
#ifndef SMsgUnregisterKeyDownRaw
#define SMsgUnregisterKeyDownRaw StormOrdinal513
#endif
#ifndef SMsgUnregisterKeyUpRaw
#define SMsgUnregisterKeyUpRaw StormOrdinal514
#endif
#ifndef SMsgUnregisterMessageRaw
#define SMsgUnregisterMessageRaw StormOrdinal515
#endif
#ifndef SMsgGetDefWindowProcRaw
#define SMsgGetDefWindowProcRaw StormOrdinal516
#endif
#ifndef SDrawSetWindowRaw
#define SDrawSetWindowRaw StormOrdinal517
#endif
#ifndef SDrawGetWindowRaw
#define SDrawGetWindowRaw StormOrdinal518
#endif
#ifndef SRgnClearRaw
#define SRgnClearRaw StormOrdinal521
#endif
#ifndef SRgnCombineRectRaw
#define SRgnCombineRectRaw StormOrdinal523
#endif
#ifndef SRgnCreateRaw
#define SRgnCreateRaw StormOrdinal524
#endif
#ifndef SRgnDeleteRaw
#define SRgnDeleteRaw StormOrdinal525
#endif
#ifndef SRgnDuplicateRaw
#define SRgnDuplicateRaw StormOrdinal527
#endif
#ifndef SRgnGetRectParamsRaw
#define SRgnGetRectParamsRaw StormOrdinal528
#endif
#ifndef SRgnGetRectsRaw
#define SRgnGetRectsRaw StormOrdinal529
#endif
#ifndef SRgnGetBoundingRectRaw
#define SRgnGetBoundingRectRaw StormOrdinal530
#endif
#ifndef SRgnIsPointInRegionRaw
#define SRgnIsPointInRegionRaw StormOrdinal531
#endif
#ifndef SRgnIsRectInRegionRaw
#define SRgnIsRectInRegionRaw StormOrdinal532
#endif
#ifndef SRgnOffsetRaw
#define SRgnOffsetRaw StormOrdinal533
#endif
#ifndef SRgnCombineRectfRaw
#define SRgnCombineRectfRaw StormOrdinal534
#endif
#ifndef SRgnGetRectParamsfRaw
#define SRgnGetRectParamsfRaw StormOrdinal535
#endif
#ifndef SRgnGetRectsfRaw
#define SRgnGetRectsfRaw StormOrdinal536
#endif
#ifndef SRgnGetBoundingRectfRaw
#define SRgnGetBoundingRectfRaw StormOrdinal537
#endif
#ifndef SRgnIsPointInRegionfRaw
#define SRgnIsPointInRegionfRaw StormOrdinal538
#endif
#ifndef SRgnIsRectInRegionfRaw
#define SRgnIsRectInRegionfRaw StormOrdinal539
#endif
#ifndef SRgnOffsetfRaw
#define SRgnOffsetfRaw StormOrdinal540
#endif
#ifndef SLogCloseRaw
#define SLogCloseRaw StormOrdinal541
#endif
#ifndef SLogCreateRaw
#define SLogCreateRaw StormOrdinal542
#endif
#ifndef SLogSetTimeStampsRaw
#define SLogSetTimeStampsRaw StormOrdinal543
#endif
#ifndef SLogDumpRaw
#define SLogDumpRaw StormOrdinal544
#endif
#ifndef SLogFlushRaw
#define SLogFlushRaw StormOrdinal545
#endif
#ifndef SLogFlushAllRaw
#define SLogFlushAllRaw StormOrdinal546
#endif
#ifndef SLogPendRaw
#define SLogPendRaw StormOrdinal547
#endif
#ifndef SLogWriteRaw
#define SLogWriteRaw StormOrdinal548
#endif
#ifndef SLogSetIndentRaw
#define SLogSetIndentRaw StormOrdinal549
#endif
#ifndef SLogAddIndentRaw
#define SLogAddIndentRaw StormOrdinal550
#endif
#ifndef SCompCompressRaw
#define SCompCompressRaw StormOrdinal551
#endif
#ifndef SCompDecompressRaw
#define SCompDecompressRaw StormOrdinal552
#endif
#ifndef SErrFatalFmtRaw
#define SErrFatalFmtRaw StormOrdinal561
#endif
#ifndef SErrDisplayErrorFmtRaw
#define SErrDisplayErrorFmtRaw StormOrdinal562
#endif
#ifndef SErrIsDisplayingErrorRaw
#define SErrIsDisplayingErrorRaw StormOrdinal563
#endif
#ifndef SErrSetAssertLocationRaw
#define SErrSetAssertLocationRaw StormOrdinal564
#endif
#ifndef SStrChrRaw
#define SStrChrRaw StormOrdinal571
#endif
#ifndef SStrChrRRaw
#define SStrChrRRaw StormOrdinal572
#endif
#ifndef SStrToDoubleRaw
#define SStrToDoubleRaw StormOrdinal573
#endif
#ifndef SStrToDoubleCopyRaw
#define SStrToDoubleCopyRaw StormOrdinal574
#endif
#ifndef SStrToIntRaw
#define SStrToIntRaw StormOrdinal575
#endif
#ifndef SStrToUnsignedRaw
#define SStrToUnsignedRaw StormOrdinal576
#endif
#ifndef SStrToInt64Raw
#define SStrToInt64Raw StormOrdinal577
#endif
#ifndef SStrPrintfRaw
#define SStrPrintfRaw StormOrdinal578
#endif
#ifndef SBigAddRaw
#define SBigAddRaw StormOrdinal601
#endif
#ifndef SBigAndRaw
#define SBigAndRaw StormOrdinal602
#endif
#ifndef SBigCompareRaw
#define SBigCompareRaw StormOrdinal603
#endif
#ifndef SBigCopyRaw
#define SBigCopyRaw StormOrdinal604
#endif
#ifndef SBigDecRaw
#define SBigDecRaw StormOrdinal605
#endif
#ifndef SBigDelRaw
#define SBigDelRaw StormOrdinal606
#endif
#ifndef SBigDivRaw
#define SBigDivRaw StormOrdinal607
#endif
#ifndef SBigFindPrimeRaw
#define SBigFindPrimeRaw StormOrdinal608
#endif
#ifndef SBigFromBinaryRaw
#define SBigFromBinaryRaw StormOrdinal609
#endif
#ifndef SBigFromStrRaw
#define SBigFromStrRaw StormOrdinal610
#endif
#ifndef SBigFromStuffedRaw
#define SBigFromStuffedRaw StormOrdinal611
#endif
#ifndef SBigFromUnsignedRaw
#define SBigFromUnsignedRaw StormOrdinal612
#endif
#ifndef SBigGcdRaw
#define SBigGcdRaw StormOrdinal613
#endif
#ifndef SBigIncRaw
#define SBigIncRaw StormOrdinal614
#endif
#ifndef SBigInvModRaw
#define SBigInvModRaw StormOrdinal615
#endif
#ifndef SBigIsEvenRaw
#define SBigIsEvenRaw StormOrdinal616
#endif
#ifndef SBigIsOddRaw
#define SBigIsOddRaw StormOrdinal617
#endif
#ifndef SBigIsOneRaw
#define SBigIsOneRaw StormOrdinal618
#endif
#ifndef SBigIsPrimeRaw
#define SBigIsPrimeRaw StormOrdinal619
#endif
#ifndef SBigIsZeroRaw
#define SBigIsZeroRaw StormOrdinal620
#endif
#ifndef SBigModRaw
#define SBigModRaw StormOrdinal621
#endif
#ifndef SBigMulRaw
#define SBigMulRaw StormOrdinal622
#endif
#ifndef SBigMulModRaw
#define SBigMulModRaw StormOrdinal623
#endif
#ifndef SBigNewRaw
#define SBigNewRaw StormOrdinal624
#endif
#ifndef SBigNotRaw
#define SBigNotRaw StormOrdinal625
#endif
#ifndef SBigOrRaw
#define SBigOrRaw StormOrdinal626
#endif
#ifndef SBigPowRaw
#define SBigPowRaw StormOrdinal627
#endif
#ifndef SBigPowModRaw
#define SBigPowModRaw StormOrdinal628
#endif
#ifndef SBigRandRaw
#define SBigRandRaw StormOrdinal629
#endif
#ifndef SBigSetPowerOfTwoRaw
#define SBigSetPowerOfTwoRaw StormOrdinal630
#endif
#ifndef SBigSetOneRaw
#define SBigSetOneRaw StormOrdinal631
#endif
#ifndef SBigSetZeroRaw
#define SBigSetZeroRaw StormOrdinal632
#endif
#ifndef SBigShlRaw
#define SBigShlRaw StormOrdinal633
#endif
#ifndef SBigShrRaw
#define SBigShrRaw StormOrdinal634
#endif
#ifndef SBigSquareRaw
#define SBigSquareRaw StormOrdinal635
#endif
#ifndef SBigSubtractRaw
#define SBigSubtractRaw StormOrdinal636
#endif
#ifndef SBigToBinaryArrayRaw
#define SBigToBinaryArrayRaw StormOrdinal637
#endif
#ifndef SBigToBinaryBufferRaw
#define SBigToBinaryBufferRaw StormOrdinal638
#endif
#ifndef SBigToBinaryPtrRaw
#define SBigToBinaryPtrRaw StormOrdinal639
#endif
#ifndef SBigToStrArrayRaw
#define SBigToStrArrayRaw StormOrdinal640
#endif
#ifndef SBigToStrBufferRaw
#define SBigToStrBufferRaw StormOrdinal641
#endif
#ifndef SBigToStrPtrRaw
#define SBigToStrPtrRaw StormOrdinal642
#endif
#ifndef SBigToStuffedArrayRaw
#define SBigToStuffedArrayRaw StormOrdinal643
#endif
#ifndef SBigToStuffedBufferRaw
#define SBigToStuffedBufferRaw StormOrdinal644
#endif
#ifndef SBigToStuffedPtrRaw
#define SBigToStuffedPtrRaw StormOrdinal645
#endif
#ifndef SBigToUnsignedRaw
#define SBigToUnsignedRaw StormOrdinal646
#endif
#ifndef SBigXorRaw
#define SBigXorRaw StormOrdinal647
#endif

#endif
