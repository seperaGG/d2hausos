#ifndef MATCHC_D2WIN_IMPORTS_WRAPPERS_H
#define MATCHC_D2WIN_IMPORTS_WRAPPERS_H

#include "D2Win.imports.h"

#ifndef D2WinPaletteLoad
#define D2WinPaletteLoad(pszDat, pszPl2) \
	((BOOL)D2WinOrdinal10024((DWORD)(pszDat), (DWORD)(pszPl2)))
#endif

#ifndef D2WinPaletteGetColor
#define D2WinPaletteGetColor(dwRed, dwGreen, dwBlue) \
	D2WinOrdinal10030((DWORD)(dwRed), (DWORD)(dwGreen), (DWORD)(dwBlue))
#endif

#ifndef D2WinArchiveGetArchive
#define D2WinArchiveGetArchive() \
	D2WinOrdinal10034()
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

#ifndef D2WinFontGetTextWidth
#define D2WinFontGetTextWidth(pwszText) \
	((int)D2WinOrdinal10114((const WORD *)(pwszText)))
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

#ifndef D2WinFontSet
#define D2WinFontSet(eFont) \
	D2WinOrdinal10120((DWORD)(eFont))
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

#ifndef D2WinFontDrawCelFile
#define D2WinFontDrawCelFile(hCelFile, nX, nY, eAlign, dwDrawMode, dwColor)                              \
	D2WinOrdinal10127((DWORD)(hCelFile), (DWORD)(nX), (DWORD)(nY), (DWORD)(eAlign), (DWORD)(dwDrawMode), \
		(DWORD)(dwColor))
#endif

#ifndef D2CompGetTitleOf
#define D2CompGetTitleOf(eClass, nNumber, fHigher) \
	((const char *)D2WinOrdinal10154((DWORD)(eClass), (DWORD)(nNumber), (DWORD)(fHigher)))
#endif

#ifndef D2WinArchiveOpenPlayDisc
#define D2WinArchiveOpenPlayDisc(pfnRetry, fCdRom) \
	((BOOL)D2WinOrdinal10164((DWORD)(pfnRetry), (DWORD)(fCdRom)))
#endif

#ifndef D2WinPaletteGetHueRamp
#define D2WinPaletteGetHueRamp(dwRow) \
	((BYTE *)D2WinOrdinal10168((DWORD)(dwRow)))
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

#ifndef D2WinPaletteLoadRaw
#define D2WinPaletteLoadRaw D2WinOrdinal10024
#endif
#ifndef D2WinPaletteGetColorRaw
#define D2WinPaletteGetColorRaw D2WinOrdinal10030
#endif
#ifndef D2WinArchiveGetArchiveRaw
#define D2WinArchiveGetArchiveRaw D2WinOrdinal10034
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
#ifndef D2WinFontGetTextWidthRaw
#define D2WinFontGetTextWidthRaw D2WinOrdinal10114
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
#ifndef D2WinFontSetRaw
#define D2WinFontSetRaw D2WinOrdinal10120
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
#ifndef D2WinFontDrawCelFileRaw
#define D2WinFontDrawCelFileRaw D2WinOrdinal10127
#endif
#ifndef D2CompGetTitleOfRaw
#define D2CompGetTitleOfRaw D2WinOrdinal10154
#endif
#ifndef D2WinArchiveOpenPlayDiscRaw
#define D2WinArchiveOpenPlayDiscRaw D2WinOrdinal10164
#endif
#ifndef D2WinPaletteGetHueRampRaw
#define D2WinPaletteGetHueRampRaw D2WinOrdinal10168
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
#ifndef D2WinCutsceneCloseWindowRaw
#define D2WinCutsceneCloseWindowRaw (D2WinCutsceneCloseWindow)
#endif
#ifndef D2WinCutsceneCreateWindowRaw
#define D2WinCutsceneCreateWindowRaw (D2WinCutsceneCreateWindow)
#endif
#ifndef D2WinNukeCachesRaw
#define D2WinNukeCachesRaw (D2WinNukeCaches)
#endif
#endif
