#ifndef MATCHC_D2WIN_IMPORTS_WRAPPERS_H
#define MATCHC_D2WIN_IMPORTS_WRAPPERS_H

#include "D2Win.imports.h"

#ifndef D2WinCreateWindow
#define D2WinCreateWindow(dwInstance, dwDisplayType, dwWindowed, dwAllowCompressed)     \
	D2WinOrdinal10000((DWORD)(dwInstance), (DWORD)(dwDisplayType), (DWORD)(dwWindowed), \
		(DWORD)(dwAllowCompressed))
#endif

#ifndef D2WinInitGraphics
#define D2WinInitGraphics(dwWindowed, nResolution) \
	((BOOL)D2WinOrdinal10001((DWORD)(dwWindowed), (DWORD)(nResolution)))
#endif

#ifndef D2WinCloseGraphics
#define D2WinCloseGraphics() \
	((BOOL)D2WinOrdinal10002())
#endif

#ifndef D2WinResizeWindow
#define D2WinResizeWindow(nResolution) \
	((BOOL)D2WinOrdinal10003((DWORD)(nResolution)))
#endif

#ifndef D2WinSetBackground
#define D2WinSetBackground(hCelFile) \
	((BOOL)D2WinOrdinal10004((DWORD)(hCelFile)))
#endif

#ifndef D2WinLoop
#define D2WinLoop(pfnPass) \
	D2WinOrdinal10005((DWORD)(pfnPass))
#endif

#ifndef D2WinQuitLoop
#define D2WinQuitLoop() \
	((BOOL)D2WinOrdinal10006())
#endif

#ifndef D2WinSetCursor
#define D2WinSetCursor(hCelFile) \
	((BOOL)D2WinOrdinal10007((DWORD)(hCelFile)))
#endif

#ifndef D2WinSetKeyFocus
#define D2WinSetKeyFocus(ptChild) \
	((BOOL)D2WinOrdinal10008((DWORD)(ptChild)))
#endif

#ifndef D2WinChildSetCelFile
#define D2WinChildSetCelFile(ptChild, hCelFile) \
	((BOOL)D2WinOrdinal10009((DWORD)(ptChild), (DWORD)(hCelFile)))
#endif

#ifndef D2WinSetWindowProc
#define D2WinSetWindowProc(pfnWindowProc) \
	((BOOL)D2WinOrdinal10010((DWORD)(pfnWindowProc)))
#endif

#ifndef D2WinCreateParent
#define D2WinCreateParent() \
	((BOOL)D2WinOrdinal10011())
#endif

#ifndef D2WinCloseParent
#define D2WinCloseParent() \
	((BOOL)D2WinOrdinal10012())
#endif

#ifndef D2WinCreateChild
#define D2WinCreateChild(ptWindow) \
	((void *)D2WinOrdinal10013((DWORD)(ptWindow)))
#endif

#ifndef D2WinDestroyChild
#define D2WinDestroyChild(pptChild) \
	D2WinOrdinal10014((DWORD)(pptChild))
#endif

#ifndef D2WinMainDraw
#define D2WinMainDraw() \
	D2WinOrdinal10015()
#endif

#ifndef D2WinRegisterMessage
#define D2WinRegisterMessage(hWnd, eType, id, pfnCallback) \
	D2WinOrdinal10016((DWORD)(hWnd), (DWORD)(eType), (DWORD)(id), (DWORD)(pfnCallback))
#endif

#ifndef D2WinUnregisterMessage
#define D2WinUnregisterMessage(hWnd, eType, id, pfnCallback) \
	D2WinOrdinal10017((DWORD)(hWnd), (DWORD)(eType), (DWORD)(id), (DWORD)(pfnCallback))
#endif

#ifndef D2WinRegisterMessages
#define D2WinRegisterMessages(hWnd, ptTable, dwCount) \
	D2WinOrdinal10018((DWORD)(hWnd), (DWORD)(ptTable), (DWORD)(dwCount))
#endif

#ifndef D2WinGetKeyFocus
#define D2WinGetKeyFocus() \
	((void *)D2WinOrdinal10019())
#endif

#ifndef D2WinChildGetEnabled
#define D2WinChildGetEnabled(ptChild) \
	D2WinOrdinal10020((DWORD)(ptChild))
#endif

#ifndef D2WinChildSetEnabled
#define D2WinChildSetEnabled(ptChild, fEnabled) \
	D2WinOrdinal10021((DWORD)(ptChild), (DWORD)(fEnabled))
#endif

#ifndef D2WinChildGetVisible
#define D2WinChildGetVisible(ptChild) \
	D2WinOrdinal10022((DWORD)(ptChild))
#endif

#ifndef D2WinChildSetVisible
#define D2WinChildSetVisible(ptChild, fVisible) \
	D2WinOrdinal10023((DWORD)(ptChild), (DWORD)(fVisible))
#endif

#ifndef D2WinPaletteLoad
#define D2WinPaletteLoad(pszDat, pszPl2) \
	((BOOL)D2WinOrdinal10024((DWORD)(pszDat), (DWORD)(pszPl2)))
#endif

#ifndef D2WinShowCursor
#define D2WinShowCursor(fShow) \
	D2WinOrdinal10025((DWORD)(fShow))
#endif

#ifndef D2WinChildSetOnTop
#define D2WinChildSetOnTop(ptChild, fOnTop) \
	D2WinOrdinal10026((DWORD)(ptChild), (DWORD)(fOnTop))
#endif

#ifndef D2WinSetEscapeButton
#define D2WinSetEscapeButton(ptChild) \
	D2WinOrdinal10027((DWORD)(ptChild))
#endif

#ifndef D2WinIsMouseDown
#define D2WinIsMouseDown() \
	((BOOL)D2WinOrdinal10028())
#endif

#ifndef D2WinSetInputChild
#define D2WinSetInputChild(ptChild) \
	((BOOL)D2WinOrdinal10029((DWORD)(ptChild)))
#endif

#ifndef D2WinPaletteGetColor
#define D2WinPaletteGetColor(dwRed, dwGreen, dwBlue) \
	D2WinOrdinal10030((DWORD)(dwRed), (DWORD)(dwGreen), (DWORD)(dwBlue))
#endif

#ifndef D2WinDereference
#define D2WinDereference(ppValue) \
	((void *)D2WinOrdinal10031((DWORD)(ppValue)))
#endif

#ifndef D2WinArchiveCloseAll
#define D2WinArchiveCloseAll() \
	D2WinOrdinal10032()
#endif

#ifndef D2WinArchiveOpenInstalled
#define D2WinArchiveOpenInstalled() \
	((BOOL)D2WinOrdinal10033())
#endif

#ifndef D2WinArchiveGetArchive
#define D2WinArchiveGetArchive() \
	D2WinOrdinal10034()
#endif

#ifndef D2WinArchiveLoadCel
#define D2WinArchiveLoadCel(pszName, eType) \
	D2WinOrdinal10035((DWORD)(pszName), (DWORD)(eType))
#endif

#ifndef D2WinArchiveLoadCelWithSize
#define D2WinArchiveLoadCelWithSize(pszName, pdwSize, eType) \
	D2WinOrdinal10036((DWORD)(pszName), (DWORD)(pdwSize), (DWORD)(eType))
#endif

#ifndef D2WinArchiveFreeCel
#define D2WinArchiveFreeCel(hCelFile) \
	D2WinOrdinal10037((DWORD)(hCelFile))
#endif

#ifndef D2WinTextBoxCreate
#define D2WinTextBoxCreate(nX, nY, nWidth, nHeight, nMarginX, nMarginY, hCelFile, pfnCallback, dwTextFlags,  \
	ptFont, ptBar)                                                                                           \
	((void *)D2WinOrdinal10038((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight),                  \
		(DWORD)(nMarginX), (DWORD)(nMarginY), (DWORD)(hCelFile), (DWORD)(pfnCallback), (DWORD)(dwTextFlags), \
		(DWORD)(ptFont), (DWORD)(ptBar)))
#endif

#ifndef D2WinTextBoxDestroy
#define D2WinTextBoxDestroy(hChild) \
	D2WinOrdinal10039((DWORD)(hChild))
#endif

#ifndef D2WinTextBoxAddLineUnicode
#define D2WinTextBoxAddLineUnicode(hChild, pwszText) \
	((BOOL)((DWORD(__fastcall *)(DWORD, DWORD))D2WinOrdinal10040)((DWORD)(hChild), (DWORD)(pwszText)))
#endif

#ifndef D2WinTextBoxAddLineUTF
#define D2WinTextBoxAddLineUTF(hChild, pszText) \
	((BOOL)D2WinOrdinal10041((DWORD)(hChild), (DWORD)(pszText)))
#endif

#ifndef D2WinTextBoxAddColorLineUTF
#define D2WinTextBoxAddColorLineUTF(hChild, pszText, dwColor) \
	((BOOL)D2WinOrdinal10042((DWORD)(hChild), (DWORD)(pszText), (DWORD)(dwColor)))
#endif

#ifndef D2WinClearTextBox
#define D2WinClearTextBox(hChild) \
	((BOOL)D2WinOrdinal10043((DWORD)(hChild)))
#endif

#ifndef D2WinTextBoxGetSelectedLine
#define D2WinTextBoxGetSelectedLine(hChild) \
	((const WORD *)D2WinOrdinal10044((DWORD)(hChild)))
#endif

#ifndef D2WinTextBoxGetSelectedNum
#define D2WinTextBoxGetSelectedNum(hChild) \
	((int)D2WinOrdinal10045((DWORD)(hChild)))
#endif

#ifndef D2WinTextBoxSetSelectedNum
#define D2WinTextBoxSetSelectedNum(hChild, nLine) \
	((int)D2WinOrdinal10046((DWORD)(hChild), (DWORD)(nLine)))
#endif

#ifndef D2WinTextBoxAddColorLineUnicode
#define D2WinTextBoxAddColorLineUnicode(hChild, pwszText, dwColor, bBroken) \
	((BOOL)D2WinOrdinal10047((DWORD)(hChild), (DWORD)(pwszText), (DWORD)(dwColor), (DWORD)(bBroken)))
#endif

#ifndef D2WinTextBoxGetNumLines
#define D2WinTextBoxGetNumLines(hChild) \
	((int)D2WinOrdinal10048((DWORD)(hChild)))
#endif

#ifndef D2WinTextBoxSetTop
#define D2WinTextBoxSetTop(hChild, nLine) \
	((BOOL)D2WinOrdinal10049((DWORD)(hChild), (DWORD)(nLine)))
#endif

#ifndef D2WinTextBoxGetTop
#define D2WinTextBoxGetTop(hChild) \
	((int)D2WinOrdinal10050((DWORD)(hChild)))
#endif

#ifndef D2WinTextBoxGetVisibleLines
#define D2WinTextBoxGetVisibleLines(hChild) \
	((int)D2WinOrdinal10051((DWORD)(hChild)))
#endif

#ifndef D2WinTextBoxSetNumColumns
#define D2WinTextBoxSetNumColumns(hChild, nNumColumns) \
	D2WinOrdinal10052((DWORD)(hChild), (DWORD)(nNumColumns))
#endif

#ifndef D2WinTextBoxAddColumnTextUTF
#define D2WinTextBoxAddColumnTextUTF(hChild, pszText, nLine, nColumn) \
	((BOOL)D2WinOrdinal10053((DWORD)(hChild), (DWORD)(pszText), (DWORD)(nLine), (DWORD)(nColumn)))
#endif

#ifndef D2WinTextBoxAddColumnTextUnicode
#define D2WinTextBoxAddColumnTextUnicode(hChild, pwszText, nLine, nColumn)                       \
	((BOOL)((DWORD(__fastcall *)(DWORD, DWORD, DWORD, DWORD))D2WinOrdinal10054)((DWORD)(hChild), \
		(DWORD)(pwszText), (DWORD)(nLine), (DWORD)(nColumn)))
#endif

#ifndef D2WinTextBoxSetColumnX
#define D2WinTextBoxSetColumnX(hChild, nColumn, nX) \
	D2WinOrdinal10055((DWORD)(hChild), (DWORD)(nColumn), (DWORD)(nX))
#endif

#ifndef D2WinTextBoxSetColumnAlign
#define D2WinTextBoxSetColumnAlign(hChild, nColumn, dwAlign) \
	D2WinOrdinal10056((DWORD)(hChild), (DWORD)(nColumn), (DWORD)(dwAlign))
#endif

#ifndef D2WinTextBoxGetLastLineNum
#define D2WinTextBoxGetLastLineNum(hChild) \
	((int)D2WinOrdinal10057((DWORD)(hChild)))
#endif

#ifndef D2WinTextBoxSetLineSpacing
#define D2WinTextBoxSetLineSpacing(hChild, nBrokenSpacing, nSpacing) \
	((BOOL)D2WinOrdinal10058((DWORD)(hChild), (DWORD)(nBrokenSpacing), (DWORD)(nSpacing)))
#endif

#ifndef D2WinScrollbarCreate
#define D2WinScrollbarCreate(nX, nY, nWidth, nHeight, hCelFile, pfnCallback)                \
	((void *)D2WinOrdinal10059((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(hCelFile), (DWORD)(pfnCallback)))
#endif

#ifndef D2WinScrollbarDestroy
#define D2WinScrollbarDestroy(ptScrollbarData) \
	D2WinOrdinal10060((DWORD)(ptScrollbarData))
#endif

#ifndef D2WinScrollbarSetMaxValue
#define D2WinScrollbarSetMaxValue(ptScrollbarData, nMaxValue) \
	((BOOL)D2WinOrdinal10061((DWORD)(ptScrollbarData), (DWORD)(nMaxValue)))
#endif

#ifndef D2WinScrollbarGetValue
#define D2WinScrollbarGetValue(ptScrollbarData) \
	((int)D2WinOrdinal10062((DWORD)(ptScrollbarData)))
#endif

#ifndef D2WinScrollbarSetValue
#define D2WinScrollbarSetValue(ptScrollbarData, nValue) \
	((BOOL)D2WinOrdinal10063((DWORD)(ptScrollbarData), (DWORD)(nValue)))
#endif

#ifndef D2WinScrollbarSetTextBox
#define D2WinScrollbarSetTextBox(ptScrollbarData, ptTextBox) \
	((BOOL)D2WinOrdinal10064((DWORD)(ptScrollbarData), (DWORD)(ptTextBox)))
#endif

#ifndef D2WinEditBoxCreate
#define D2WinEditBoxCreate(nX, nY, nWidth, nHeight, nMarginX, nMarginY, hCelFile, pfnReturn, pfnCallback,  \
	dwEditFlags, ptFont)                                                                                   \
	((void *)D2WinOrdinal10065((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight),                \
		(DWORD)(nMarginX), (DWORD)(nMarginY), (DWORD)(hCelFile), (DWORD)(pfnReturn), (DWORD)(pfnCallback), \
		(DWORD)(dwEditFlags), (DWORD)(ptFont)))
#endif

#ifndef D2WinEditBoxDestroy
#define D2WinEditBoxDestroy(hChild) \
	D2WinOrdinal10066((DWORD)(hChild))
#endif

#ifndef D2WinEditBoxSetKeyProc
#define D2WinEditBoxSetKeyProc(hChild, pfnKeyProc) \
	D2WinOrdinal10067((DWORD)(hChild), (DWORD)(pfnKeyProc))
#endif

#ifndef D2WinEditBoxSetKeyPostProc
#define D2WinEditBoxSetKeyPostProc(hChild, pfnKeyPostProc) \
	D2WinOrdinal10068((DWORD)(hChild), (DWORD)(pfnKeyPostProc))
#endif

#ifndef D2WinEditBoxOnChar
#define D2WinEditBoxOnChar(hChild, chKey) \
	((BOOL)D2WinOrdinal10069((DWORD)(hChild), (DWORD)(chKey)))
#endif

#ifndef D2WinEditBoxSetStringUnicode
#define D2WinEditBoxSetStringUnicode(hChild, pwszText) \
	((BOOL)D2WinOrdinal10070((DWORD)(hChild), (DWORD)(pwszText)))
#endif

#ifndef D2WinEditBoxSetStringUTF
#define D2WinEditBoxSetStringUTF(hChild, pszText) \
	((BOOL)D2WinOrdinal10071((DWORD)(hChild), (DWORD)(pszText)))
#endif

#ifndef D2WinEditBoxGetString
#define D2WinEditBoxGetString(hChild) \
	((WORD *)D2WinOrdinal10072((DWORD)(hChild)))
#endif

#ifndef D2WinEditBoxNumericCallback
#define D2WinEditBoxNumericCallback(ptEditData, nPos, pchKey) \
	((BOOL)D2WinOrdinal10073((DWORD)(ptEditData), (DWORD)(nPos), (DWORD)(pchKey)))
#endif

#ifndef D2WinEditBoxAlphaCallback
#define D2WinEditBoxAlphaCallback(ptEditData, nPos, pchKey) \
	((BOOL)D2WinOrdinal10074((DWORD)(ptEditData), (DWORD)(nPos), (DWORD)(pchKey)))
#endif

#ifndef D2WinEditBoxSetTabNext
#define D2WinEditBoxSetTabNext(hChild, hNext) \
	D2WinOrdinal10075((DWORD)(hChild), (DWORD)(hNext))
#endif

#ifndef D2WinEditBoxSetMaxLength
#define D2WinEditBoxSetMaxLength(hChild, nMaxLength) \
	D2WinOrdinal10076((DWORD)(hChild), (DWORD)(nMaxLength))
#endif

#ifndef D2WinImageCreate
#define D2WinImageCreate(nX, nY, nWidth, nHeight, hCelFile, pfnCallback, ptHotSpots, pfnKey) \
	((void *)D2WinOrdinal10077((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight),  \
		(DWORD)(hCelFile), (DWORD)(pfnCallback), (DWORD)(ptHotSpots), (DWORD)(pfnKey)))
#endif

#ifndef D2WinImageDestroy
#define D2WinImageDestroy(ptImageData) \
	D2WinOrdinal10078((DWORD)(ptImageData))
#endif

#ifndef D2WinImageSetCelFile
#define D2WinImageSetCelFile(ptImageData, hCelFile, ptHotSpots) \
	((BOOL)D2WinOrdinal10079((DWORD)(ptImageData), (DWORD)(hCelFile), (DWORD)(ptHotSpots)))
#endif

#ifndef D2WinImageSetPosition
#define D2WinImageSetPosition(ptImageData, nX, nY) \
	((BOOL)D2WinOrdinal10080((DWORD)(ptImageData), (DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef D2WinImageSetCel
#define D2WinImageSetCel(ptImageData, nCel) \
	((BOOL)D2WinOrdinal10081((DWORD)(ptImageData), (DWORD)(nCel)))
#endif

#ifndef D2WinImageSetDrawMode
#define D2WinImageSetDrawMode(ptImageData, dwDrawMode) \
	((BOOL)D2WinOrdinal10082((DWORD)(ptImageData), (DWORD)(dwDrawMode)))
#endif

#ifndef D2WinImageGetCels
#define D2WinImageGetCels(ptImageData) \
	((int)D2WinOrdinal10083((DWORD)(ptImageData)))
#endif

#ifndef D2WinProgressBarCreate
#define D2WinProgressBarCreate(nX, nY, nWidth, nHeight) \
	((void *)D2WinOrdinal10084((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight)))
#endif

#ifndef D2WinProgressBarDestroy
#define D2WinProgressBarDestroy(ptData) \
	D2WinOrdinal10085((DWORD)(ptData))
#endif

#ifndef D2WinPopupCreate
#define D2WinPopupCreate() \
	D2WinOrdinal10087()
#endif

#ifndef D2WinPopupDestroy
#define D2WinPopupDestroy() \
	D2WinOrdinal10088()
#endif

#ifndef D2WinPopupAddEntry
#define D2WinPopupAddEntry(ptEntry) \
	((BOOL)D2WinOrdinal10089((DWORD)(ptEntry)))
#endif

#ifndef D2WinSmackCreate
#define D2WinSmackCreate(nX, nY, nWidth, nHeight, pfnCallback)                              \
	((void *)D2WinOrdinal10090((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(pfnCallback)))
#endif

#ifndef D2WinSmackDestroy
#define D2WinSmackDestroy(ptData) \
	D2WinOrdinal10091((DWORD)(ptData))
#endif

#ifndef D2WinSmackOpen
#define D2WinSmackOpen(ptData, pszFile) \
	((BOOL)D2WinOrdinal10092((DWORD)(ptData), (DWORD)(pszFile)))
#endif

#ifndef D2WinSmackSetPos
#define D2WinSmackSetPos(ptData, nX, nY) \
	((BOOL)D2WinOrdinal10093((DWORD)(ptData), (DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef D2WinSmackClose
#define D2WinSmackClose(ptData) \
	((BOOL)D2WinOrdinal10094((DWORD)(ptData)))
#endif

#ifndef D2WinAnimImageCreate
#define D2WinAnimImageCreate(nX, nY, nWidth, nHeight, hCelFile, nSpeed, pfnCallback, ptStates, dwDrawMode, \
	pfnHover)                                                                                              \
	((void *)D2WinOrdinal10095((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight),                \
		(DWORD)(hCelFile), (DWORD)(nSpeed), (DWORD)(pfnCallback), (DWORD)(ptStates), (DWORD)(dwDrawMode),  \
		(DWORD)(pfnHover)))
#endif

#ifndef D2WinAnimImageDestroy
#define D2WinAnimImageDestroy(ptAnim) \
	D2WinOrdinal10096((DWORD)(ptAnim))
#endif

#ifndef D2WinAnimImageDeselect
#define D2WinAnimImageDeselect(ptAnim) \
	((BOOL)D2WinOrdinal10097((DWORD)(ptAnim)))
#endif

#ifndef D2WinAnimImageSetAnimate
#define D2WinAnimImageSetAnimate(ptAnim, fAnimate) \
	((BOOL)D2WinOrdinal10098((DWORD)(ptAnim), (DWORD)(fAnimate)))
#endif

#ifndef D2WinAnimImageGetState
#define D2WinAnimImageGetState(ptAnim) \
	((int)D2WinOrdinal10099((DWORD)(ptAnim)))
#endif

#ifndef D2WinButtonCreate
#define D2WinButtonCreate(nX, nY, nWidth, nHeight, hCelFile, pfnCallback, dwKey, nFirstCel, dwButtonFlags,   \
	dwStringId, pfnHover)                                                                                    \
	((void *)D2WinOrdinal10100((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight),                  \
		(DWORD)(hCelFile), (DWORD)(pfnCallback), (DWORD)(dwKey), (DWORD)(nFirstCel), (DWORD)(dwButtonFlags), \
		(DWORD)(dwStringId), (DWORD)(pfnHover)))
#endif

#ifndef D2WinButtonDestroy
#define D2WinButtonDestroy(ptBtnData) \
	D2WinOrdinal10101((DWORD)(ptBtnData))
#endif

#ifndef D2WinButtonIsPressed
#define D2WinButtonIsPressed(ptBtnData) \
	((BOOL)D2WinOrdinal10102((DWORD)(ptBtnData)))
#endif

#ifndef D2WinButtonSetPressed
#define D2WinButtonSetPressed(ptBtnData, fPressed) \
	D2WinOrdinal10103((DWORD)(ptBtnData), (DWORD)(fPressed))
#endif

#ifndef D2WinButtonSetText
#define D2WinButtonSetText(ptBtnData, dwFont, dwStringId, dwColor) \
	D2WinOrdinal10104((DWORD)(ptBtnData), (DWORD)(dwFont), (DWORD)(dwStringId), (DWORD)(dwColor))
#endif

#ifndef D2WinButtonSetRect
#define D2WinButtonSetRect(ptBtnData, nX, nY, nWidth, nHeight) \
	D2WinOrdinal10105((DWORD)(ptBtnData), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight))
#endif

#ifndef D2WinButtonClick
#define D2WinButtonClick(ptMsg) \
	((void(__fastcall *)(void *))D2WinOrdinal10106)((void *)(ptMsg))
#endif

#ifndef D2WinButtonSetFirstCel
#define D2WinButtonSetFirstCel(ptBtnData, nFirstCel) \
	D2WinOrdinal10107((DWORD)(ptBtnData), (DWORD)(nFirstCel))
#endif

#ifndef D2WinFontInit
#define D2WinFontInit() \
	D2WinOrdinal10108()
#endif

#ifndef D2WinFontDestroy
#define D2WinFontDestroy() \
	D2WinOrdinal10109()
#endif

#ifndef D2WinFontDrawText
#define D2WinFontDrawText(pwszText, nX, nY, dwColor, fCenter) \
	D2WinOrdinal10110((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(fCenter))
#endif

#ifndef D2WinFontDrawTextWithMode
#define D2WinFontDrawTextWithMode(pwszText, nX, nY, dwColor, fCenter, dwDrawMode)                             \
	D2WinOrdinal10111((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(fCenter), \
		(DWORD)(dwDrawMode))
#endif

#ifndef D2WinFontDrawTextRows
#define D2WinFontDrawTextRows(pwszText, nX, nY, dwUnused4, nFirstRow, nRows)                                      \
	D2WinOrdinal10112((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwUnused4), (DWORD)(nFirstRow), \
		(DWORD)(nRows))
#endif

#ifndef D2WinFontDrawHoverTextAt
#define D2WinFontDrawHoverTextAt(pwszText, nX, nY, dwColor, nAlign, nPercent)                                \
	D2WinOrdinal10113((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(nAlign), \
		(DWORD)(nPercent))
#endif

#ifndef D2WinFontGetTextWidth
#define D2WinFontGetTextWidth(pwszText) \
	((int)D2WinOrdinal10114((const WORD *)(pwszText)))
#endif

#ifndef D2WinFontGetTextWidthN
#define D2WinFontGetTextWidthN(pwszText, nCount) \
	((int)D2WinOrdinal10115((const WORD *)(pwszText), (DWORD)(nCount)))
#endif

#ifndef D2WinFontGetTextWidthNoCodes
#define D2WinFontGetTextWidthNoCodes(pwszText, nCount) \
	((int)D2WinOrdinal10116((const WORD *)(pwszText), (DWORD)(nCount)))
#endif

#ifndef D2WinFontDrawHoverText
#define D2WinFontDrawHoverText() \
	D2WinOrdinal10117()
#endif

#ifndef D2WinFontGetHeight
#define D2WinFontGetHeight() \
	D2WinOrdinal10118()
#endif

#ifndef D2WinFontDrawTextPlain
#define D2WinFontDrawTextPlain(pwszText, nX, nY) \
	D2WinOrdinal10119((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY))
#endif

#ifndef D2WinFontSet
#define D2WinFontSet(eFont) \
	D2WinOrdinal10120((DWORD)(eFont))
#endif

#ifndef D2WinFontIsValidChar
#define D2WinFontIsValidChar(bChar) \
	((BOOL)D2WinOrdinal10121((DWORD)(bChar)))
#endif

#ifndef D2WinFontSetHoverText
#define D2WinFontSetHoverText(pwszText, nX, nY, dwColor, nAlign) \
	D2WinOrdinal10122((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(nAlign))
#endif

#ifndef D2WinFontSetHoverTextBar
#define D2WinFontSetHoverTextBar(pwszText, nX, nY, dwColor, nAlign, nPercent)                                \
	D2WinOrdinal10123((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwColor), (DWORD)(nAlign), \
		(DWORD)(nPercent))
#endif

#ifndef D2WinFontGetTextSize
#define D2WinFontGetTextSize(pwszText, pnWidth, pnHeight) \
	D2WinOrdinal10124((const WORD *)(pwszText), (DWORD)(pnWidth), (DWORD)(pnHeight))
#endif

#ifndef D2WinFontDrawBoxedText
#define D2WinFontDrawBoxedText(pwszText, nX, nY, dwRectColor, dwRectMode, dwColor)              \
	D2WinOrdinal10125((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwRectColor), \
		(DWORD)(dwRectMode), (DWORD)(dwColor))
#endif

#ifndef D2WinFontDrawFramedText
#define D2WinFontDrawFramedText(pwszText, nX, nY, dwRectColor, dwRectMode, dwColor)             \
	D2WinOrdinal10126((const WORD *)(pwszText), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwRectColor), \
		(DWORD)(dwRectMode), (DWORD)(dwColor))
#endif

#ifndef D2WinFontDrawCelFile
#define D2WinFontDrawCelFile(hCelFile, nX, nY, eAlign, dwDrawMode, dwColor)                              \
	D2WinOrdinal10127((DWORD)(hCelFile), (DWORD)(nX), (DWORD)(nY), (DWORD)(eAlign), (DWORD)(dwDrawMode), \
		(DWORD)(dwColor))
#endif

#ifndef D2WinListCreate
#define D2WinListCreate(nX, nY, nWidth, nHeight, ptEntries, ptFont)                         \
	((void *)D2WinOrdinal10128((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(ptEntries), (DWORD)(ptFont)))
#endif

#ifndef D2WinListDestroy
#define D2WinListDestroy(ptListData) \
	D2WinOrdinal10129((DWORD)(ptListData))
#endif

#ifndef D2WinListAddItemUnicode
#define D2WinListAddItemUnicode(ptListData, pszStr, pfnCallback, bChar, dwKey, fFirst, fSelect)   \
	D2WinOrdinal10130((DWORD)(ptListData), (DWORD)(pszStr), (DWORD)(pfnCallback), (DWORD)(bChar), \
		(DWORD)(dwKey), (DWORD)(fFirst), (DWORD)(fSelect))
#endif

#ifndef D2WinListAddItemUTF
#define D2WinListAddItemUTF(ptListData, pszStr, pfnCallback, bChar, dwKey, fFirst, fSelect)       \
	D2WinOrdinal10131((DWORD)(ptListData), (DWORD)(pszStr), (DWORD)(pfnCallback), (DWORD)(bChar), \
		(DWORD)(dwKey), (DWORD)(fFirst), (DWORD)(fSelect))
#endif

#ifndef D2WinListGetSelected
#define D2WinListGetSelected(ptListData) \
	((int)D2WinOrdinal10132((DWORD)(ptListData)))
#endif

#ifndef D2WinListGetItem
#define D2WinListGetItem(ptListData, nItem) \
	((void *)D2WinOrdinal10133((DWORD)(ptListData), (DWORD)(nItem)))
#endif

#ifndef D2WinListGetCount
#define D2WinListGetCount(ptListData) \
	((int)D2WinOrdinal10134((DWORD)(ptListData)))
#endif

#ifndef D2CompFree
#define D2CompFree(hCompositeUnit, fFreeUnit) \
	D2WinOrdinal10135((DWORD)(hCompositeUnit), (DWORD)(fFreeUnit))
#endif

#ifndef D2CompSetMode
#define D2CompSetMode(hCompositeUnit, eMode) \
	((BOOL)D2WinOrdinal10136((DWORD)(hCompositeUnit), (DWORD)(eMode)))
#endif

#ifndef D2CompCreate
#define D2CompCreate(eClass, eMode, pbCodes, pbColors) \
	((void *)D2WinOrdinal10137((DWORD)(eClass), (DWORD)(eMode), (DWORD)(pbCodes), (DWORD)(pbColors)))
#endif

#ifndef D2CompReset
#define D2CompReset(ptUnit, eClass, eMode, pbCodes, pbColors)                               \
	((BOOL)D2WinOrdinal10138((DWORD)(ptUnit), (DWORD)(eClass), (DWORD)(eMode), (DWORD)(pbCodes), \
		(DWORD)(pbColors)))
#endif

#ifndef D2CompFreeAll
#define D2CompFreeAll() \
	D2WinOrdinal10139()
#endif

#ifndef D2CompGetFirst
#define D2CompGetFirst() \
	((void *)D2WinOrdinal10140())
#endif

#ifndef D2CompGetNext
#define D2CompGetNext(ptUnit) \
	((void *)D2WinOrdinal10141((DWORD)(ptUnit)))
#endif

#ifndef D2CompSetDirection
#define D2CompSetDirection(ptUnit, bDirection) \
	D2WinOrdinal10142((DWORD)(ptUnit), (DWORD)(bDirection))
#endif

#ifndef D2CompGetDirections
#define D2CompGetDirections(ptUnit) \
	((BYTE)D2WinOrdinal10143((DWORD)(ptUnit)))
#endif

#ifndef D2CompSetFrame
#define D2CompSetFrame(ptUnit, nFrame) \
	D2WinOrdinal10144((DWORD)(ptUnit), (DWORD)(nFrame))
#endif

#ifndef D2CompSetX
#define D2CompSetX(ptUnit, nX) \
	D2WinOrdinal10145((DWORD)(ptUnit), (DWORD)(nX))
#endif

#ifndef D2CompSetY
#define D2CompSetY(ptUnit, nY) \
	D2WinOrdinal10146((DWORD)(ptUnit), (DWORD)(nY))
#endif

#ifndef D2CompSetUserData
#define D2CompSetUserData(hCompositeUnit, pwszAccount, pwszCharacter, pwszBraced, pwszRealm, nLevel, \
	dwProduct)                                                                                            \
	D2WinOrdinal10147((DWORD)(hCompositeUnit), (DWORD)(pwszAccount), (DWORD)(pwszCharacter),              \
		(DWORD)(pwszBraced), (DWORD)(pwszRealm), (DWORD)(nLevel), (DWORD)(dwProduct))
#endif

#ifndef D2CompGetFlags
#define D2CompGetFlags(hCompositeUnit) \
	D2WinOrdinal10148((DWORD)(hCompositeUnit))
#endif

#ifndef D2CompSetFlags
#define D2CompSetFlags(hCompositeUnit, dwFlags) \
	D2WinOrdinal10149((DWORD)(hCompositeUnit), (DWORD)(dwFlags))
#endif

#ifndef D2CompLoadPalettes
#define D2CompLoadPalettes() \
	D2WinOrdinal10150()
#endif

#ifndef D2CompSetEmblem
#define D2CompSetEmblem(hCompositeUnit, bIcon, bColorA, bColorB) \
	D2WinOrdinal10151((DWORD)(hCompositeUnit), (DWORD)(bIcon), (DWORD)(bColorA), (DWORD)(bColorB))
#endif

#ifndef D2CompSetMarkerCels
#define D2CompSetMarkerCels(hSquelchCelFile, hSelectedCelFile) \
	((int)D2WinOrdinal10152((DWORD)(hSquelchCelFile), (DWORD)(hSelectedCelFile)))
#endif

#ifndef D2CompGetTitle
#define D2CompGetTitle(eClass, nRank) \
	((const char *)((DWORD(__stdcall *)(DWORD, DWORD))D2WinOrdinal10153)((DWORD)(eClass), (DWORD)(nRank)))
#endif

#ifndef D2CompGetTitleOf
#define D2CompGetTitleOf(eClass, nNumber, fHigher) \
	((const char *)D2WinOrdinal10154((DWORD)(eClass), (DWORD)(nNumber), (DWORD)(fHigher)))
#endif

#ifndef D2WinAccountListCreate
#define D2WinAccountListCreate(nX, nY, nWidth, nHeight, dwControlFlags, ptFont)             \
	((void *)D2WinOrdinal10155((DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwControlFlags), (DWORD)(ptFont)))
#endif

#ifndef D2WinAccountListDestroy
#define D2WinAccountListDestroy(ptListData) \
	D2WinOrdinal10156((DWORD)(ptListData))
#endif

#ifndef D2WinAccountListClear
#define D2WinAccountListClear(ptListData) \
	D2WinOrdinal10157((DWORD)(ptListData))
#endif

#ifndef D2WinAccountListAdd
#define D2WinAccountListAdd(ptListData, pszName) \
	D2WinOrdinal10158((DWORD)(ptListData), (DWORD)(pszName))
#endif

#ifndef D2WinAccountListRemove
#define D2WinAccountListRemove(ptListData, pszName) \
	((BOOL)D2WinOrdinal10159((DWORD)(ptListData), (DWORD)(pszName)))
#endif

#ifndef D2WinAccountListGetSelected
#define D2WinAccountListGetSelected(ptListData, pszName) \
	((BOOL)D2WinOrdinal10160((DWORD)(ptListData), (DWORD)(pszName)))
#endif

#ifndef D2WinScreenshot
#define D2WinScreenshot() \
	D2WinOrdinal10161()
#endif

#ifndef D2CompGetFrames
#define D2CompGetFrames(ptUnit) \
	((int)D2WinOrdinal10162((DWORD)(ptUnit)))
#endif

#ifndef D2WinMouseInRect
#define D2WinMouseInRect(ptRect) \
	((BOOL)D2WinOrdinal10163((DWORD)(ptRect)))
#endif

#ifndef D2WinArchiveOpenPlayDisc
#define D2WinArchiveOpenPlayDisc(pfnRetry) \
	((BOOL)D2WinOrdinal10164((DWORD)(pfnRetry)))
#endif

#ifndef D2WinArchiveOpenCinematicsDisc
#define D2WinArchiveOpenCinematicsDisc(pfnRetry) \
	((BOOL)D2WinOrdinal10165((DWORD)(pfnRetry)))
#endif

#ifndef D2WinArchiveCloseDiscs
#define D2WinArchiveCloseDiscs() \
	D2WinOrdinal10166()
#endif

#ifndef D2WinArchiveAskPlayDisc
#define D2WinArchiveAskPlayDisc() \
	((BOOL)D2WinOrdinal10167())
#endif

#ifndef D2WinPaletteGetHueRamp
#define D2WinPaletteGetHueRamp(dwRow) \
	((BYTE *)D2WinOrdinal10168((DWORD)(dwRow)))
#endif

#ifndef D2WinPaletteRefresh
#define D2WinPaletteRefresh(fTimed) \
	D2WinOrdinal10169((DWORD)(fTimed))
#endif

#ifndef D2WinPaletteSetAct
#define D2WinPaletteSetAct(bAct) \
	((BOOL)((DWORD(__fastcall *)(BYTE))D2WinOrdinal10170)((BYTE)(bAct)))
#endif

#ifndef D2WinPaletteCopyPL2Tables
#define D2WinPaletteCopyPL2Tables(pbBuffer) \
	D2WinOrdinal10171((DWORD)(pbBuffer))
#endif

#ifndef D2WinPaletteUpdate
#define D2WinPaletteUpdate() \
	D2WinOrdinal10172()
#endif

#ifndef D2WinTimerDisableKey
#define D2WinTimerDisableKey(ptTimerData) \
	D2WinOrdinal10173((DWORD)(ptTimerData))
#endif

#ifndef D2WinTimerDestroy
#define D2WinTimerDestroy(ptTimerData) \
	D2WinOrdinal10174((DWORD)(ptTimerData))
#endif

#ifndef D2WinTimerSetPeriodic
#define D2WinTimerSetPeriodic(ptTimerData) \
	D2WinOrdinal10175((DWORD)(ptTimerData))
#endif

#ifndef D2WinArchiveAskCinematicsDisc
#define D2WinArchiveAskCinematicsDisc() \
	((BOOL)D2WinOrdinal10176())
#endif

#ifndef D2WinSmackRequestReopen
#define D2WinSmackRequestReopen() \
	D2WinOrdinal10177()
#endif

#ifndef D2WinArchiveNeedPlayDisc
#define D2WinArchiveNeedPlayDisc() \
	((BOOL)D2WinOrdinal10178())
#endif

#ifndef D2WinEditBoxDeselect
#define D2WinEditBoxDeselect(hChild) \
	D2WinOrdinal10179((DWORD)(hChild))
#endif

#ifndef D2WinEditBoxSelectAll
#define D2WinEditBoxSelectAll(hChild) \
	D2WinOrdinal10180((DWORD)(hChild))
#endif

#ifndef D2WinScrollbarGetMaxValue
#define D2WinScrollbarGetMaxValue(ptScrollbarData) \
	((int)D2WinOrdinal10181((DWORD)(ptScrollbarData)))
#endif

#ifndef D2WinCutsceneCloseWindow
#define D2WinCutsceneCloseWindow(nResolution) \
	(D2WinCutsceneCloseWindow)((DWORD)(nResolution))
#endif

#ifndef D2WinCutsceneCreateWindow
#define D2WinCutsceneCreateWindow() \
	(D2WinCutsceneCreateWindow)()
#endif

#ifndef D2WinNukeCaches
#define D2WinNukeCaches() \
	(D2WinNukeCaches)()
#endif

#ifndef D2WinSetQuitCallback
#define D2WinSetQuitCallback(pfnQuit) \
	D2WinOrdinal10185((DWORD)(pfnQuit))
#endif

#ifndef D2WinCreateWindowRaw
#define D2WinCreateWindowRaw D2WinOrdinal10000
#endif
#ifndef D2WinInitGraphicsRaw
#define D2WinInitGraphicsRaw D2WinOrdinal10001
#endif
#ifndef D2WinCloseGraphicsRaw
#define D2WinCloseGraphicsRaw D2WinOrdinal10002
#endif
#ifndef D2WinResizeWindowRaw
#define D2WinResizeWindowRaw D2WinOrdinal10003
#endif
#ifndef D2WinSetBackgroundRaw
#define D2WinSetBackgroundRaw D2WinOrdinal10004
#endif
#ifndef D2WinLoopRaw
#define D2WinLoopRaw D2WinOrdinal10005
#endif
#ifndef D2WinQuitLoopRaw
#define D2WinQuitLoopRaw D2WinOrdinal10006
#endif
#ifndef D2WinSetCursorRaw
#define D2WinSetCursorRaw D2WinOrdinal10007
#endif
#ifndef D2WinSetKeyFocusRaw
#define D2WinSetKeyFocusRaw D2WinOrdinal10008
#endif
#ifndef D2WinChildSetCelFileRaw
#define D2WinChildSetCelFileRaw D2WinOrdinal10009
#endif
#ifndef D2WinSetWindowProcRaw
#define D2WinSetWindowProcRaw D2WinOrdinal10010
#endif
#ifndef D2WinCreateParentRaw
#define D2WinCreateParentRaw D2WinOrdinal10011
#endif
#ifndef D2WinCloseParentRaw
#define D2WinCloseParentRaw D2WinOrdinal10012
#endif
#ifndef D2WinCreateChildRaw
#define D2WinCreateChildRaw D2WinOrdinal10013
#endif
#ifndef D2WinDestroyChildRaw
#define D2WinDestroyChildRaw D2WinOrdinal10014
#endif
#ifndef D2WinMainDrawRaw
#define D2WinMainDrawRaw D2WinOrdinal10015
#endif
#ifndef D2WinRegisterMessageRaw
#define D2WinRegisterMessageRaw D2WinOrdinal10016
#endif
#ifndef D2WinUnregisterMessageRaw
#define D2WinUnregisterMessageRaw D2WinOrdinal10017
#endif
#ifndef D2WinRegisterMessagesRaw
#define D2WinRegisterMessagesRaw D2WinOrdinal10018
#endif
#ifndef D2WinGetKeyFocusRaw
#define D2WinGetKeyFocusRaw D2WinOrdinal10019
#endif
#ifndef D2WinChildGetEnabledRaw
#define D2WinChildGetEnabledRaw D2WinOrdinal10020
#endif
#ifndef D2WinChildSetEnabledRaw
#define D2WinChildSetEnabledRaw D2WinOrdinal10021
#endif
#ifndef D2WinChildGetVisibleRaw
#define D2WinChildGetVisibleRaw D2WinOrdinal10022
#endif
#ifndef D2WinChildSetVisibleRaw
#define D2WinChildSetVisibleRaw D2WinOrdinal10023
#endif
#ifndef D2WinPaletteLoadRaw
#define D2WinPaletteLoadRaw D2WinOrdinal10024
#endif
#ifndef D2WinShowCursorRaw
#define D2WinShowCursorRaw D2WinOrdinal10025
#endif
#ifndef D2WinChildSetOnTopRaw
#define D2WinChildSetOnTopRaw D2WinOrdinal10026
#endif
#ifndef D2WinSetEscapeButtonRaw
#define D2WinSetEscapeButtonRaw D2WinOrdinal10027
#endif
#ifndef D2WinIsMouseDownRaw
#define D2WinIsMouseDownRaw D2WinOrdinal10028
#endif
#ifndef D2WinSetInputChildRaw
#define D2WinSetInputChildRaw D2WinOrdinal10029
#endif
#ifndef D2WinPaletteGetColorRaw
#define D2WinPaletteGetColorRaw D2WinOrdinal10030
#endif
#ifndef D2WinDereferenceRaw
#define D2WinDereferenceRaw D2WinOrdinal10031
#endif
#ifndef D2WinArchiveCloseAllRaw
#define D2WinArchiveCloseAllRaw D2WinOrdinal10032
#endif
#ifndef D2WinArchiveOpenInstalledRaw
#define D2WinArchiveOpenInstalledRaw D2WinOrdinal10033
#endif
#ifndef D2WinArchiveGetArchiveRaw
#define D2WinArchiveGetArchiveRaw D2WinOrdinal10034
#endif
#ifndef D2WinArchiveLoadCelRaw
#define D2WinArchiveLoadCelRaw D2WinOrdinal10035
#endif
#ifndef D2WinArchiveLoadCelWithSizeRaw
#define D2WinArchiveLoadCelWithSizeRaw D2WinOrdinal10036
#endif
#ifndef D2WinArchiveFreeCelRaw
#define D2WinArchiveFreeCelRaw D2WinOrdinal10037
#endif
#ifndef D2WinTextBoxCreateRaw
#define D2WinTextBoxCreateRaw D2WinOrdinal10038
#endif
#ifndef D2WinTextBoxDestroyRaw
#define D2WinTextBoxDestroyRaw D2WinOrdinal10039
#endif
#ifndef D2WinTextBoxAddLineUnicodeRaw
#define D2WinTextBoxAddLineUnicodeRaw D2WinOrdinal10040
#endif
#ifndef D2WinTextBoxAddLineUTFRaw
#define D2WinTextBoxAddLineUTFRaw D2WinOrdinal10041
#endif
#ifndef D2WinTextBoxAddColorLineUTFRaw
#define D2WinTextBoxAddColorLineUTFRaw D2WinOrdinal10042
#endif
#ifndef D2WinClearTextBoxRaw
#define D2WinClearTextBoxRaw D2WinOrdinal10043
#endif
#ifndef D2WinTextBoxGetSelectedLineRaw
#define D2WinTextBoxGetSelectedLineRaw D2WinOrdinal10044
#endif
#ifndef D2WinTextBoxGetSelectedNumRaw
#define D2WinTextBoxGetSelectedNumRaw D2WinOrdinal10045
#endif
#ifndef D2WinTextBoxSetSelectedNumRaw
#define D2WinTextBoxSetSelectedNumRaw D2WinOrdinal10046
#endif
#ifndef D2WinTextBoxAddColorLineUnicodeRaw
#define D2WinTextBoxAddColorLineUnicodeRaw D2WinOrdinal10047
#endif
#ifndef D2WinTextBoxGetNumLinesRaw
#define D2WinTextBoxGetNumLinesRaw D2WinOrdinal10048
#endif
#ifndef D2WinTextBoxSetTopRaw
#define D2WinTextBoxSetTopRaw D2WinOrdinal10049
#endif
#ifndef D2WinTextBoxGetTopRaw
#define D2WinTextBoxGetTopRaw D2WinOrdinal10050
#endif
#ifndef D2WinTextBoxGetVisibleLinesRaw
#define D2WinTextBoxGetVisibleLinesRaw D2WinOrdinal10051
#endif
#ifndef D2WinTextBoxSetNumColumnsRaw
#define D2WinTextBoxSetNumColumnsRaw D2WinOrdinal10052
#endif
#ifndef D2WinTextBoxAddColumnTextUTFRaw
#define D2WinTextBoxAddColumnTextUTFRaw D2WinOrdinal10053
#endif
#ifndef D2WinTextBoxAddColumnTextUnicodeRaw
#define D2WinTextBoxAddColumnTextUnicodeRaw D2WinOrdinal10054
#endif
#ifndef D2WinTextBoxSetColumnXRaw
#define D2WinTextBoxSetColumnXRaw D2WinOrdinal10055
#endif
#ifndef D2WinTextBoxSetColumnAlignRaw
#define D2WinTextBoxSetColumnAlignRaw D2WinOrdinal10056
#endif
#ifndef D2WinTextBoxGetLastLineNumRaw
#define D2WinTextBoxGetLastLineNumRaw D2WinOrdinal10057
#endif
#ifndef D2WinTextBoxSetLineSpacingRaw
#define D2WinTextBoxSetLineSpacingRaw D2WinOrdinal10058
#endif
#ifndef D2WinScrollbarCreateRaw
#define D2WinScrollbarCreateRaw D2WinOrdinal10059
#endif
#ifndef D2WinScrollbarDestroyRaw
#define D2WinScrollbarDestroyRaw D2WinOrdinal10060
#endif
#ifndef D2WinScrollbarSetMaxValueRaw
#define D2WinScrollbarSetMaxValueRaw D2WinOrdinal10061
#endif
#ifndef D2WinScrollbarGetValueRaw
#define D2WinScrollbarGetValueRaw D2WinOrdinal10062
#endif
#ifndef D2WinScrollbarSetValueRaw
#define D2WinScrollbarSetValueRaw D2WinOrdinal10063
#endif
#ifndef D2WinScrollbarSetTextBoxRaw
#define D2WinScrollbarSetTextBoxRaw D2WinOrdinal10064
#endif
#ifndef D2WinEditBoxCreateRaw
#define D2WinEditBoxCreateRaw D2WinOrdinal10065
#endif
#ifndef D2WinEditBoxDestroyRaw
#define D2WinEditBoxDestroyRaw D2WinOrdinal10066
#endif
#ifndef D2WinEditBoxSetKeyProcRaw
#define D2WinEditBoxSetKeyProcRaw D2WinOrdinal10067
#endif
#ifndef D2WinEditBoxSetKeyPostProcRaw
#define D2WinEditBoxSetKeyPostProcRaw D2WinOrdinal10068
#endif
#ifndef D2WinEditBoxOnCharRaw
#define D2WinEditBoxOnCharRaw D2WinOrdinal10069
#endif
#ifndef D2WinEditBoxSetStringUnicodeRaw
#define D2WinEditBoxSetStringUnicodeRaw D2WinOrdinal10070
#endif
#ifndef D2WinEditBoxSetStringUTFRaw
#define D2WinEditBoxSetStringUTFRaw D2WinOrdinal10071
#endif
#ifndef D2WinEditBoxGetStringRaw
#define D2WinEditBoxGetStringRaw D2WinOrdinal10072
#endif
#ifndef D2WinEditBoxNumericCallbackRaw
#define D2WinEditBoxNumericCallbackRaw D2WinOrdinal10073
#endif
#ifndef D2WinEditBoxAlphaCallbackRaw
#define D2WinEditBoxAlphaCallbackRaw D2WinOrdinal10074
#endif
#ifndef D2WinEditBoxSetTabNextRaw
#define D2WinEditBoxSetTabNextRaw D2WinOrdinal10075
#endif
#ifndef D2WinEditBoxSetMaxLengthRaw
#define D2WinEditBoxSetMaxLengthRaw D2WinOrdinal10076
#endif
#ifndef D2WinImageCreateRaw
#define D2WinImageCreateRaw D2WinOrdinal10077
#endif
#ifndef D2WinImageDestroyRaw
#define D2WinImageDestroyRaw D2WinOrdinal10078
#endif
#ifndef D2WinImageSetCelFileRaw
#define D2WinImageSetCelFileRaw D2WinOrdinal10079
#endif
#ifndef D2WinImageSetPositionRaw
#define D2WinImageSetPositionRaw D2WinOrdinal10080
#endif
#ifndef D2WinImageSetCelRaw
#define D2WinImageSetCelRaw D2WinOrdinal10081
#endif
#ifndef D2WinImageSetDrawModeRaw
#define D2WinImageSetDrawModeRaw D2WinOrdinal10082
#endif
#ifndef D2WinImageGetCelsRaw
#define D2WinImageGetCelsRaw D2WinOrdinal10083
#endif
#ifndef D2WinProgressBarCreateRaw
#define D2WinProgressBarCreateRaw D2WinOrdinal10084
#endif
#ifndef D2WinProgressBarDestroyRaw
#define D2WinProgressBarDestroyRaw D2WinOrdinal10085
#endif
#ifndef D2WinProgressBarSetRaw
#define D2WinProgressBarSetRaw D2WinOrdinal10086
#endif
#ifndef D2WinPopupCreateRaw
#define D2WinPopupCreateRaw D2WinOrdinal10087
#endif
#ifndef D2WinPopupDestroyRaw
#define D2WinPopupDestroyRaw D2WinOrdinal10088
#endif
#ifndef D2WinPopupAddEntryRaw
#define D2WinPopupAddEntryRaw D2WinOrdinal10089
#endif
#ifndef D2WinSmackCreateRaw
#define D2WinSmackCreateRaw D2WinOrdinal10090
#endif
#ifndef D2WinSmackDestroyRaw
#define D2WinSmackDestroyRaw D2WinOrdinal10091
#endif
#ifndef D2WinSmackOpenRaw
#define D2WinSmackOpenRaw D2WinOrdinal10092
#endif
#ifndef D2WinSmackSetPosRaw
#define D2WinSmackSetPosRaw D2WinOrdinal10093
#endif
#ifndef D2WinSmackCloseRaw
#define D2WinSmackCloseRaw D2WinOrdinal10094
#endif
#ifndef D2WinAnimImageCreateRaw
#define D2WinAnimImageCreateRaw D2WinOrdinal10095
#endif
#ifndef D2WinAnimImageDestroyRaw
#define D2WinAnimImageDestroyRaw D2WinOrdinal10096
#endif
#ifndef D2WinAnimImageDeselectRaw
#define D2WinAnimImageDeselectRaw D2WinOrdinal10097
#endif
#ifndef D2WinAnimImageSetAnimateRaw
#define D2WinAnimImageSetAnimateRaw D2WinOrdinal10098
#endif
#ifndef D2WinAnimImageGetStateRaw
#define D2WinAnimImageGetStateRaw D2WinOrdinal10099
#endif
#ifndef D2WinButtonCreateRaw
#define D2WinButtonCreateRaw D2WinOrdinal10100
#endif
#ifndef D2WinButtonDestroyRaw
#define D2WinButtonDestroyRaw D2WinOrdinal10101
#endif
#ifndef D2WinButtonIsPressedRaw
#define D2WinButtonIsPressedRaw D2WinOrdinal10102
#endif
#ifndef D2WinButtonSetPressedRaw
#define D2WinButtonSetPressedRaw D2WinOrdinal10103
#endif
#ifndef D2WinButtonSetTextRaw
#define D2WinButtonSetTextRaw D2WinOrdinal10104
#endif
#ifndef D2WinButtonSetRectRaw
#define D2WinButtonSetRectRaw D2WinOrdinal10105
#endif
#ifndef D2WinButtonClickRaw
#define D2WinButtonClickRaw D2WinOrdinal10106
#endif
#ifndef D2WinButtonSetFirstCelRaw
#define D2WinButtonSetFirstCelRaw D2WinOrdinal10107
#endif
#ifndef D2WinFontInitRaw
#define D2WinFontInitRaw D2WinOrdinal10108
#endif
#ifndef D2WinFontDestroyRaw
#define D2WinFontDestroyRaw D2WinOrdinal10109
#endif
#ifndef D2WinFontDrawTextRaw
#define D2WinFontDrawTextRaw D2WinOrdinal10110
#endif
#ifndef D2WinFontDrawTextWithModeRaw
#define D2WinFontDrawTextWithModeRaw D2WinOrdinal10111
#endif
#ifndef D2WinFontDrawTextRowsRaw
#define D2WinFontDrawTextRowsRaw D2WinOrdinal10112
#endif
#ifndef D2WinFontDrawHoverTextAtRaw
#define D2WinFontDrawHoverTextAtRaw D2WinOrdinal10113
#endif
#ifndef D2WinFontGetTextWidthRaw
#define D2WinFontGetTextWidthRaw D2WinOrdinal10114
#endif
#ifndef D2WinFontGetTextWidthNRaw
#define D2WinFontGetTextWidthNRaw D2WinOrdinal10115
#endif
#ifndef D2WinFontGetTextWidthNoCodesRaw
#define D2WinFontGetTextWidthNoCodesRaw D2WinOrdinal10116
#endif
#ifndef D2WinFontDrawHoverTextRaw
#define D2WinFontDrawHoverTextRaw D2WinOrdinal10117
#endif
#ifndef D2WinFontGetHeightRaw
#define D2WinFontGetHeightRaw D2WinOrdinal10118
#endif
#ifndef D2WinFontDrawTextPlainRaw
#define D2WinFontDrawTextPlainRaw D2WinOrdinal10119
#endif
#ifndef D2WinFontSetRaw
#define D2WinFontSetRaw D2WinOrdinal10120
#endif
#ifndef D2WinFontIsValidCharRaw
#define D2WinFontIsValidCharRaw D2WinOrdinal10121
#endif
#ifndef D2WinFontSetHoverTextRaw
#define D2WinFontSetHoverTextRaw D2WinOrdinal10122
#endif
#ifndef D2WinFontSetHoverTextBarRaw
#define D2WinFontSetHoverTextBarRaw D2WinOrdinal10123
#endif
#ifndef D2WinFontGetTextSizeRaw
#define D2WinFontGetTextSizeRaw D2WinOrdinal10124
#endif
#ifndef D2WinFontDrawBoxedTextRaw
#define D2WinFontDrawBoxedTextRaw D2WinOrdinal10125
#endif
#ifndef D2WinFontDrawFramedTextRaw
#define D2WinFontDrawFramedTextRaw D2WinOrdinal10126
#endif
#ifndef D2WinFontDrawCelFileRaw
#define D2WinFontDrawCelFileRaw D2WinOrdinal10127
#endif
#ifndef D2WinListCreateRaw
#define D2WinListCreateRaw D2WinOrdinal10128
#endif
#ifndef D2WinListDestroyRaw
#define D2WinListDestroyRaw D2WinOrdinal10129
#endif
#ifndef D2WinListAddItemUnicodeRaw
#define D2WinListAddItemUnicodeRaw D2WinOrdinal10130
#endif
#ifndef D2WinListAddItemUTFRaw
#define D2WinListAddItemUTFRaw D2WinOrdinal10131
#endif
#ifndef D2WinListGetSelectedRaw
#define D2WinListGetSelectedRaw D2WinOrdinal10132
#endif
#ifndef D2WinListGetItemRaw
#define D2WinListGetItemRaw D2WinOrdinal10133
#endif
#ifndef D2WinListGetCountRaw
#define D2WinListGetCountRaw D2WinOrdinal10134
#endif
#ifndef D2CompFreeRaw
#define D2CompFreeRaw D2WinOrdinal10135
#endif
#ifndef D2CompSetModeRaw
#define D2CompSetModeRaw D2WinOrdinal10136
#endif
#ifndef D2CompCreateRaw
#define D2CompCreateRaw D2WinOrdinal10137
#endif
#ifndef D2CompResetRaw
#define D2CompResetRaw D2WinOrdinal10138
#endif
#ifndef D2CompFreeAllRaw
#define D2CompFreeAllRaw D2WinOrdinal10139
#endif
#ifndef D2CompGetFirstRaw
#define D2CompGetFirstRaw D2WinOrdinal10140
#endif
#ifndef D2CompGetNextRaw
#define D2CompGetNextRaw D2WinOrdinal10141
#endif
#ifndef D2CompSetDirectionRaw
#define D2CompSetDirectionRaw D2WinOrdinal10142
#endif
#ifndef D2CompGetDirectionsRaw
#define D2CompGetDirectionsRaw D2WinOrdinal10143
#endif
#ifndef D2CompSetFrameRaw
#define D2CompSetFrameRaw D2WinOrdinal10144
#endif
#ifndef D2CompSetXRaw
#define D2CompSetXRaw D2WinOrdinal10145
#endif
#ifndef D2CompSetYRaw
#define D2CompSetYRaw D2WinOrdinal10146
#endif
#ifndef D2CompSetUserDataRaw
#define D2CompSetUserDataRaw D2WinOrdinal10147
#endif
#ifndef D2CompGetFlagsRaw
#define D2CompGetFlagsRaw D2WinOrdinal10148
#endif
#ifndef D2CompSetFlagsRaw
#define D2CompSetFlagsRaw D2WinOrdinal10149
#endif
#ifndef D2CompLoadPalettesRaw
#define D2CompLoadPalettesRaw D2WinOrdinal10150
#endif
#ifndef D2CompSetEmblemRaw
#define D2CompSetEmblemRaw D2WinOrdinal10151
#endif
#ifndef D2CompSetMarkerCelsRaw
#define D2CompSetMarkerCelsRaw D2WinOrdinal10152
#endif
#ifndef D2CompGetTitleRaw
#define D2CompGetTitleRaw D2WinOrdinal10153
#endif
#ifndef D2CompGetTitleOfRaw
#define D2CompGetTitleOfRaw D2WinOrdinal10154
#endif
#ifndef D2WinAccountListCreateRaw
#define D2WinAccountListCreateRaw D2WinOrdinal10155
#endif
#ifndef D2WinAccountListDestroyRaw
#define D2WinAccountListDestroyRaw D2WinOrdinal10156
#endif
#ifndef D2WinAccountListClearRaw
#define D2WinAccountListClearRaw D2WinOrdinal10157
#endif
#ifndef D2WinAccountListAddRaw
#define D2WinAccountListAddRaw D2WinOrdinal10158
#endif
#ifndef D2WinAccountListRemoveRaw
#define D2WinAccountListRemoveRaw D2WinOrdinal10159
#endif
#ifndef D2WinAccountListGetSelectedRaw
#define D2WinAccountListGetSelectedRaw D2WinOrdinal10160
#endif
#ifndef D2WinScreenshotRaw
#define D2WinScreenshotRaw D2WinOrdinal10161
#endif
#ifndef D2CompGetFramesRaw
#define D2CompGetFramesRaw D2WinOrdinal10162
#endif
#ifndef D2WinMouseInRectRaw
#define D2WinMouseInRectRaw D2WinOrdinal10163
#endif
#ifndef D2WinArchiveOpenPlayDiscRaw
#define D2WinArchiveOpenPlayDiscRaw D2WinOrdinal10164
#endif
#ifndef D2WinArchiveOpenCinematicsDiscRaw
#define D2WinArchiveOpenCinematicsDiscRaw D2WinOrdinal10165
#endif
#ifndef D2WinArchiveCloseDiscsRaw
#define D2WinArchiveCloseDiscsRaw D2WinOrdinal10166
#endif
#ifndef D2WinArchiveAskPlayDiscRaw
#define D2WinArchiveAskPlayDiscRaw D2WinOrdinal10167
#endif
#ifndef D2WinPaletteGetHueRampRaw
#define D2WinPaletteGetHueRampRaw D2WinOrdinal10168
#endif
#ifndef D2WinPaletteRefreshRaw
#define D2WinPaletteRefreshRaw D2WinOrdinal10169
#endif
#ifndef D2WinPaletteSetActRaw
#define D2WinPaletteSetActRaw D2WinOrdinal10170
#endif
#ifndef D2WinPaletteCopyPL2TablesRaw
#define D2WinPaletteCopyPL2TablesRaw D2WinOrdinal10171
#endif
#ifndef D2WinPaletteUpdateRaw
#define D2WinPaletteUpdateRaw D2WinOrdinal10172
#endif
#ifndef D2WinTimerDisableKeyRaw
#define D2WinTimerDisableKeyRaw D2WinOrdinal10173
#endif
#ifndef D2WinTimerDestroyRaw
#define D2WinTimerDestroyRaw D2WinOrdinal10174
#endif
#ifndef D2WinTimerSetPeriodicRaw
#define D2WinTimerSetPeriodicRaw D2WinOrdinal10175
#endif
#ifndef D2WinArchiveAskCinematicsDiscRaw
#define D2WinArchiveAskCinematicsDiscRaw D2WinOrdinal10176
#endif
#ifndef D2WinSmackRequestReopenRaw
#define D2WinSmackRequestReopenRaw D2WinOrdinal10177
#endif
#ifndef D2WinArchiveNeedPlayDiscRaw
#define D2WinArchiveNeedPlayDiscRaw D2WinOrdinal10178
#endif
#ifndef D2WinEditBoxDeselectRaw
#define D2WinEditBoxDeselectRaw D2WinOrdinal10179
#endif
#ifndef D2WinEditBoxSelectAllRaw
#define D2WinEditBoxSelectAllRaw D2WinOrdinal10180
#endif
#ifndef D2WinScrollbarGetMaxValueRaw
#define D2WinScrollbarGetMaxValueRaw D2WinOrdinal10181
#endif
#ifndef D2WinCutsceneCloseWindowRaw
#define D2WinCutsceneCloseWindowRaw (D2WinCutsceneCloseWindow)
#endif
#ifndef D2WinCutsceneCreateWindowRaw
#define D2WinCutsceneCreateWindowRaw (D2WinCutsceneCreateWindow)
#endif
#ifndef D2WinNukeCachesRaw
#define D2WinNukeCachesRaw (D2WinNukeCaches)
#endif
#ifndef D2WinSetQuitCallbackRaw
#define D2WinSetQuitCallbackRaw D2WinOrdinal10185
#endif

#endif
