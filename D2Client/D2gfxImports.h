#ifndef MATCHC_D2GFX_IMPORTS_WRAPPERS_H
#define MATCHC_D2GFX_IMPORTS_WRAPPERS_H

#include "D2gfx.imports.h"

#ifndef D2GfxInit
#define D2GfxInit(hInstance, pfnWndProc, nDisplayType, dwWindowed) \
	D2gfxOrdinal10000((DWORD)(hInstance), (DWORD)(pfnWndProc), (DWORD)(nDisplayType), (DWORD)(dwWindowed))
#endif

#ifndef D2GfxRelease
#define D2GfxRelease() \
	D2gfxOrdinal10001()
#endif

#ifndef D2GfxReturnFalse
#define D2GfxReturnFalse(dwUnused1, dwUnused2, dwUnused3) \
	((BOOL)D2gfxOrdinal10002((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3)))
#endif

#ifndef D2GfxGetDisplayType
#define D2GfxGetDisplayType() \
	((int)((DWORD(__fastcall *)(void))D2gfxOrdinal10003)())
#endif

#ifndef D2GfxGetWindowed
#define D2GfxGetWindowed() \
	((DWORD(__fastcall *)(void))D2gfxOrdinal10004)()
#endif

#ifndef D2GfxGetResolution
#define D2GfxGetResolution() \
	((DWORD(__fastcall *)(void))D2gfxOrdinal10005)()
#endif

#ifndef D2GfxCutsceneCloseWindow
#define D2GfxCutsceneCloseWindow(nResolution) \
	D2gfxOrdinal10006((DWORD)(nResolution))
#endif

#ifndef D2GfxCutsceneCreateWindow
#define D2GfxCutsceneCreateWindow() \
	D2gfxOrdinal10007()
#endif

#ifndef D2GfxTestDisplayType3D
#define D2GfxTestDisplayType3D() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10008)())
#endif

#ifndef D2GfxGetPerspectiveAllowed
#define D2GfxGetPerspectiveAllowed() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10009)())
#endif

#ifndef D2GfxSetPerspectiveAllowed
#define D2GfxSetPerspectiveAllowed(fValue) \
	D2gfxOrdinal10010((DWORD)(fValue))
#endif

#ifndef D2GfxTogglePerspective
#define D2GfxTogglePerspective() \
	((void(__fastcall *)(void))D2gfxOrdinal10011)()
#endif

#ifndef D2GfxGetPerspective
#define D2GfxGetPerspective() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10012)())
#endif

#ifndef D2GfxSetPerspective
#define D2GfxSetPerspective(fPerspective) \
	D2gfxOrdinal10013((DWORD)(fPerspective))
#endif

#ifndef D2GfxToggleBlendShadow
#define D2GfxToggleBlendShadow() \
	((void(__fastcall *)(void))D2gfxOrdinal10014)()
#endif

#ifndef D2GfxGetBlendShadow
#define D2GfxGetBlendShadow() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10015)())
#endif

#ifndef D2GfxSetBlendShadow
#define D2GfxSetBlendShadow(fValue) \
	D2gfxOrdinal10016((DWORD)(fValue))
#endif

#ifndef D2GfxToggleFlatLighting
#define D2GfxToggleFlatLighting() \
	((void(__fastcall *)(void))D2gfxOrdinal10017)()
#endif

#ifndef D2GfxGetFlatLighting
#define D2GfxGetFlatLighting() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10018)())
#endif

#ifndef D2GfxSetFlatLighting
#define D2GfxSetFlatLighting(fValue) \
	D2gfxOrdinal10019((DWORD)(fValue))
#endif

#ifndef D2GfxSetGamma
#define D2GfxSetGamma(dwGamma) \
	D2gfxOrdinal10020((DWORD)(dwGamma))
#endif

#ifndef D2GfxHasGammaControl
#define D2GfxHasGammaControl() \
	D2gfxOrdinal10021()
#endif

#ifndef D2GfxEnableVSync
#define D2GfxEnableVSync() \
	((void(__fastcall *)(void))D2gfxOrdinal10022)()
#endif

#ifndef D2GfxGetMemoryBudget
#define D2GfxGetMemoryBudget() \
	D2gfxOrdinal10023()
#endif

#ifndef D2GfxSetBlitParam
#define D2GfxSetBlitParam(dwValue) \
	D2gfxOrdinal10024((DWORD)(dwValue))
#endif

#ifndef D2GfxWindowCreate
#define D2GfxWindowCreate(dwWindowed, nResolution) \
	((BOOL)D2gfxOrdinal10025((DWORD)(dwWindowed), (DWORD)(nResolution)))
#endif

#ifndef D2GfxWindowDestroy
#define D2GfxWindowDestroy() \
	((BOOL)D2gfxOrdinal10026())
#endif

#ifndef D2GfxWindowRequestMinimize
#define D2GfxWindowRequestMinimize(fMinimize) \
	D2gfxOrdinal10027((DWORD)(fMinimize))
#endif

#ifndef D2GfxWindowUpdateMinimized
#define D2GfxWindowUpdateMinimized() \
	((BOOL)D2gfxOrdinal10028())
#endif

#ifndef D2GfxWindowGetHandle
#define D2GfxWindowGetHandle() \
	((HWND)D2gfxOrdinal10029())
#endif

#ifndef D2GfxWindowTestFullScreen
#define D2GfxWindowTestFullScreen() \
	((BOOL)D2gfxOrdinal10030())
#endif

#ifndef D2GfxWindowHideCursor
#define D2GfxWindowHideCursor(fHide) \
	D2gfxOrdinal10031((DWORD)(fHide))
#endif

#ifndef D2GfxWindowSetResolution
#define D2GfxWindowSetResolution(nResolution, fForce) \
	D2gfxOrdinal10032((DWORD)(nResolution), (DWORD)(fForce))
#endif

#ifndef D2GfxWindowPlayCutscene
#define D2GfxWindowPlayCutscene(dwFileName, dwMode, dwTickProc) \
	D2gfxOrdinal10033((DWORD)(dwFileName), (DWORD)(dwMode), (DWORD)(dwTickProc))
#endif

#ifndef D2GfxWindowIsCutscenePlaying
#define D2GfxWindowIsCutscenePlaying() \
	D2gfxOrdinal10034()
#endif

#ifndef D2GfxWindowOpenSmack
#define D2GfxWindowOpenSmack(dwFileName, dwVideo) \
	D2gfxOrdinal10035((DWORD)(dwFileName), (DWORD)(dwVideo))
#endif

#ifndef D2GfxWindowDrawSmackFrame
#define D2GfxWindowDrawSmackFrame(dwArg) \
	D2gfxOrdinal10036((DWORD)(dwArg))
#endif

#ifndef D2GfxWindowCloseSmack
#define D2GfxWindowCloseSmack(dwArg) \
	D2gfxOrdinal10037((DWORD)(dwArg))
#endif

#ifndef D2GfxWindowHideAppBars
#define D2GfxWindowHideAppBars() \
	D2gfxOrdinal10038()
#endif

#ifndef D2GfxWindowShowAppBars
#define D2GfxWindowShowAppBars() \
	D2gfxOrdinal10039()
#endif

#ifndef D2GfxWindowGetScreenSize
#define D2GfxWindowGetScreenSize(dwWidth, dwHeight) \
	D2gfxOrdinal10040((DWORD)(dwWidth), (DWORD)(dwHeight))
#endif

#ifndef D2GfxNukeCaches
#define D2GfxNukeCaches() \
	D2gfxOrdinal10042()
#endif

#ifndef D2GfxWindowSetFullScreen
#define D2GfxWindowSetFullScreen(fFullScreen) \
	D2gfxOrdinal10045((DWORD)(fFullScreen))
#endif

#ifndef D2GfxBeginFrame
#define D2GfxBeginFrame() \
	D2gfxOrdinal10048()
#endif

#ifndef D2GfxEndFrameAndPresent
#define D2GfxEndFrameAndPresent() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10049)())
#endif

#ifndef D2GfxReadScreenRgb
#define D2GfxReadScreenRgb(dwArg) \
	D2gfxOrdinal10050((DWORD)(dwArg))
#endif

#ifndef D2GfxTestDisplayTypeGlideOrUp
#define D2GfxTestDisplayTypeGlideOrUp() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10051)())
#endif

#ifndef D2GfxScaleSetPalette
#define D2GfxScaleSetPalette(ptEntries) \
	D2gfxOrdinal10052((DWORD)(ptEntries))
#endif

#ifndef D2GfxScaleSetEnvInfo
#define D2GfxScaleSetEnvInfo(ptEnvInfo) \
	D2gfxOrdinal10053((DWORD)(ptEnvInfo))
#endif

#ifndef D2GfxScaleSetVertexColor
#define D2GfxScaleSetVertexColor(dwRed, dwGreen, dwBlue) \
	D2gfxOrdinal10054((DWORD)(dwRed), (DWORD)(dwGreen), (DWORD)(dwBlue))
#endif

#ifndef D2GfxScaleDrawDiamond
#define D2GfxScaleDrawDiamond(dwRect, bColor) \
	D2gfxOrdinal10055((DWORD)(dwRect), (DWORD)(bColor))
#endif

#ifndef D2GfxScaleDrawFrame
#define D2GfxScaleDrawFrame(dwRect, bColor) \
	D2gfxOrdinal10056((DWORD)(dwRect), (DWORD)(bColor))
#endif

#ifndef D2GfxScaleFillRect
#define D2GfxScaleFillRect(dwRect, bColor) \
	D2gfxOrdinal10057((DWORD)(dwRect), (DWORD)(bColor))
#endif

#ifndef D2GfxScaleFillSquare
#define D2GfxScaleFillSquare(dwCenter, bSize, dwColor) \
	D2gfxOrdinal10058((DWORD)(dwCenter), (DWORD)(bSize), (DWORD)(dwColor))
#endif

#ifndef D2GfxScaleFillSpan
#define D2GfxScaleFillSpan(dwX1, dwY1, dwX2, dwY2, dwColor, dwMode)                                \
	D2gfxOrdinal10059((DWORD)(dwX1), (DWORD)(dwY1), (DWORD)(dwX2), (DWORD)(dwY2), (BYTE)(dwColor), \
		(DWORD)(dwMode))
#endif

#ifndef D2GfxScaleFillSpanSelect
#define D2GfxScaleFillSpanSelect(dwX1, dwY1, dwX2, dwY2, dwColor, dwAlpha)                          \
	D2gfxOrdinal10060((DWORD)(dwX1), (DWORD)(dwY1), (DWORD)(dwX2), (DWORD)(dwY2), (DWORD)(dwColor), \
		(DWORD)(dwAlpha))
#endif

#ifndef D2GfxScaleDrawLine
#define D2GfxScaleDrawLine(dwX1, dwY1, dwX2, dwY2, dwColor, dwAlpha)                               \
	D2gfxOrdinal10061((DWORD)(dwX1), (DWORD)(dwY1), (DWORD)(dwX2), (DWORD)(dwY2), (BYTE)(dwColor), \
		(BYTE)(dwAlpha))
#endif

#ifndef D2GfxScaleClearBackBuffer
#define D2GfxScaleClearBackBuffer(dwArg) \
	D2gfxOrdinal10062((DWORD)(dwArg))
#endif

#ifndef D2GfxScaleApply
#define D2GfxScaleApply() \
	D2gfxOrdinal10063()
#endif

#ifndef D2GfxScaleGet
#define D2GfxScaleGet() \
	((int)((DWORD(__fastcall *)(void))D2gfxOrdinal10064)())
#endif

#ifndef D2GfxScaleReset
#define D2GfxScaleReset() \
	D2gfxOrdinal10065()
#endif

#ifndef D2GfxScaleStepUp
#define D2GfxScaleStepUp() \
	((void(__fastcall *)(void))D2gfxOrdinal10066)()
#endif

#ifndef D2GfxScaleStepDown
#define D2GfxScaleStepDown() \
	((void(__fastcall *)(void))D2gfxOrdinal10067)()
#endif

#ifndef D2GfxScaleSetPerspectiveCenter
#define D2GfxScaleSetPerspectiveCenter(nX, nY) \
	D2gfxOrdinal10068((DWORD)(nX), (DWORD)(nY))
#endif

#ifndef D2GfxScaleTestPerspectiveRange
#define D2GfxScaleTestPerspectiveRange(nX, nY) \
	((BOOL)D2gfxOrdinal10069((DWORD)(nX), (DWORD)(nY)))
#endif

#ifndef D2GfxScaleProjectPoint
#define D2GfxScaleProjectPoint(dwX, dwY, dwZ, dwScreenX, dwScreenY) \
	D2gfxOrdinal10070((DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwZ), (DWORD)(dwScreenX), (DWORD)(dwScreenY))
#endif

#ifndef D2GfxScaleProjectPointDepth
#define D2GfxScaleProjectPointDepth(dwX, dwY, dwZ, dwScreenX, dwScreenY, dwFar)                         \
	D2gfxOrdinal10071((DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwZ), (DWORD)(dwScreenX), (DWORD)(dwScreenY), \
		(DWORD)(dwFar))
#endif

#ifndef D2GfxScaleResetPerspectiveDepth
#define D2GfxScaleResetPerspectiveDepth() \
	D2gfxOrdinal10072()
#endif

#ifndef D2GfxScaleDrawText
#define D2GfxScaleDrawText \
	D2gfxOrdinal10073
#endif

#ifndef D2GfxScaleSetDebugLightGrid
#define D2GfxScaleSetDebugLightGrid(dwPalette, dwGrid, dwLightX, dwLightY) \
	D2gfxOrdinal10074((DWORD)(dwPalette), (DWORD)(dwGrid), (DWORD)(dwLightX), (DWORD)(dwLightY))
#endif

#ifndef D2GfxScaleDrawCelPerspective
#define D2GfxScaleDrawCelPerspective(dwCelContext, dwX, dwY, dwColor, dwMode, dwBoundary, dwPreMap)         \
	D2gfxOrdinal10075((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwBoundary), (DWORD)(dwPreMap))
#endif

#ifndef D2GfxScaleDrawCel
#define D2GfxScaleDrawCel(dwCelContext, dwX, dwY, dwColor, dwMode, dwPreMap)                            \
	D2gfxOrdinal10076((DWORD)(dwCelContext), (int)(dwX), (int)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwPreMap))
#endif

#ifndef D2GfxScaleDrawCelPalette
#define D2GfxScaleDrawCelPalette(dwCelContext, dwX, dwY, dwColor, dwMode, dwPaletteIndex)                   \
	D2gfxOrdinal10077((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwColor), (DWORD)(dwMode), \
		(DWORD)(dwPaletteIndex))
#endif

#ifndef D2GfxScaleDrawSpriteRows
#define D2GfxScaleDrawSpriteRows(dwCelContext, dwX, dwY, dwFromBottom, dwRows, dwMode)          \
	D2gfxOrdinal10078((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwFromBottom), \
		(DWORD)(dwRows), (DWORD)(dwMode))
#endif

#ifndef D2GfxScaleDrawSpriteShadow
#define D2GfxScaleDrawSpriteShadow(dwCelContext, nX, dwY) \
	D2gfxOrdinal10079((DWORD)(dwCelContext), (DWORD)(nX), (DWORD)(dwY))
#endif

#ifndef D2GfxWindowDrawCelOutline
#define D2GfxWindowDrawCelOutline(dwCelContext, dwX, dwY, dwColor) \
	D2gfxOrdinal10080((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (BYTE)(dwColor))
#endif

#ifndef D2GfxWindowWarpBlock
#define D2GfxWindowWarpBlock(dwX, dwY) \
	D2gfxOrdinal10081((DWORD)(dwX), (DWORD)(dwY))
#endif

#ifndef D2GfxScaleDrawTile
#define D2GfxScaleDrawTile(dwTile, dwVertices, dwX, dwY, dwTileX, dwTileY, dwAlpha, dwBoundaryMode,       \
	dwFilter)                                                                                             \
	D2gfxOrdinal10082((DWORD)(dwTile), (DWORD)(dwVertices), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwTileX), \
		(DWORD)(dwTileY), (BYTE)(dwAlpha), (DWORD)(dwBoundaryMode), (DWORD)(dwFilter))
#endif

#ifndef D2GfxWindowDrawWallOpaque
#define D2GfxWindowDrawWallOpaque(dwTile, dwX, dwY, dwLight, dwBoundaryMode)         \
	D2gfxOrdinal10083((DWORD)(dwTile), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwLight), \
		(DWORD)(dwBoundaryMode))
#endif

#ifndef D2GfxWindowDrawWallAlpha
#define D2GfxWindowDrawWallAlpha(dwTile, dwX, dwY, dwLight, dwBoundaryMode, dwAlpha) \
	D2gfxOrdinal10084((DWORD)(dwTile), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwLight), \
		(DWORD)(dwBoundaryMode), (BYTE)(dwAlpha))
#endif

#ifndef D2GfxWindowDrawWallOneLight
#define D2GfxWindowDrawWallOneLight(dwTile, dwX, dwY, dwLight, dwBoundaryMode)       \
	D2gfxOrdinal10085((DWORD)(dwTile), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwLight), \
		(DWORD)(dwBoundaryMode))
#endif

#ifndef D2GfxInitRaw
#define D2GfxInitRaw D2gfxOrdinal10000
#endif
#ifndef D2GfxReleaseRaw
#define D2GfxReleaseRaw D2gfxOrdinal10001
#endif
#ifndef D2GfxReturnFalseRaw
#define D2GfxReturnFalseRaw D2gfxOrdinal10002
#endif
#ifndef D2GfxGetDisplayTypeRaw
#define D2GfxGetDisplayTypeRaw D2gfxOrdinal10003
#endif
#ifndef D2GfxGetWindowedRaw
#define D2GfxGetWindowedRaw D2gfxOrdinal10004
#endif
#ifndef D2GfxGetResolutionRaw
#define D2GfxGetResolutionRaw D2gfxOrdinal10005
#endif
#ifndef D2GfxCutsceneCloseWindowRaw
#define D2GfxCutsceneCloseWindowRaw D2gfxOrdinal10006
#endif
#ifndef D2GfxCutsceneCreateWindowRaw
#define D2GfxCutsceneCreateWindowRaw D2gfxOrdinal10007
#endif
#ifndef D2GfxTestDisplayType3DRaw
#define D2GfxTestDisplayType3DRaw D2gfxOrdinal10008
#endif
#ifndef D2GfxGetPerspectiveAllowedRaw
#define D2GfxGetPerspectiveAllowedRaw D2gfxOrdinal10009
#endif
#ifndef D2GfxSetPerspectiveAllowedRaw
#define D2GfxSetPerspectiveAllowedRaw D2gfxOrdinal10010
#endif
#ifndef D2GfxTogglePerspectiveRaw
#define D2GfxTogglePerspectiveRaw D2gfxOrdinal10011
#endif
#ifndef D2GfxGetPerspectiveRaw
#define D2GfxGetPerspectiveRaw D2gfxOrdinal10012
#endif
#ifndef D2GfxSetPerspectiveRaw
#define D2GfxSetPerspectiveRaw D2gfxOrdinal10013
#endif
#ifndef D2GfxToggleBlendShadowRaw
#define D2GfxToggleBlendShadowRaw D2gfxOrdinal10014
#endif
#ifndef D2GfxGetBlendShadowRaw
#define D2GfxGetBlendShadowRaw D2gfxOrdinal10015
#endif
#ifndef D2GfxSetBlendShadowRaw
#define D2GfxSetBlendShadowRaw D2gfxOrdinal10016
#endif
#ifndef D2GfxToggleFlatLightingRaw
#define D2GfxToggleFlatLightingRaw D2gfxOrdinal10017
#endif
#ifndef D2GfxGetFlatLightingRaw
#define D2GfxGetFlatLightingRaw D2gfxOrdinal10018
#endif
#ifndef D2GfxSetFlatLightingRaw
#define D2GfxSetFlatLightingRaw D2gfxOrdinal10019
#endif
#ifndef D2GfxSetGammaRaw
#define D2GfxSetGammaRaw D2gfxOrdinal10020
#endif
#ifndef D2GfxHasGammaControlRaw
#define D2GfxHasGammaControlRaw D2gfxOrdinal10021
#endif
#ifndef D2GfxEnableVSyncRaw
#define D2GfxEnableVSyncRaw D2gfxOrdinal10022
#endif
#ifndef D2GfxGetMemoryBudgetRaw
#define D2GfxGetMemoryBudgetRaw D2gfxOrdinal10023
#endif
#ifndef D2GfxSetBlitParamRaw
#define D2GfxSetBlitParamRaw D2gfxOrdinal10024
#endif
#ifndef D2GfxWindowCreateRaw
#define D2GfxWindowCreateRaw D2gfxOrdinal10025
#endif
#ifndef D2GfxWindowDestroyRaw
#define D2GfxWindowDestroyRaw D2gfxOrdinal10026
#endif
#ifndef D2GfxWindowRequestMinimizeRaw
#define D2GfxWindowRequestMinimizeRaw D2gfxOrdinal10027
#endif
#ifndef D2GfxWindowUpdateMinimizedRaw
#define D2GfxWindowUpdateMinimizedRaw D2gfxOrdinal10028
#endif
#ifndef D2GfxWindowGetHandleRaw
#define D2GfxWindowGetHandleRaw D2gfxOrdinal10029
#endif
#ifndef D2GfxWindowTestFullScreenRaw
#define D2GfxWindowTestFullScreenRaw D2gfxOrdinal10030
#endif
#ifndef D2GfxWindowHideCursorRaw
#define D2GfxWindowHideCursorRaw D2gfxOrdinal10031
#endif
#ifndef D2GfxWindowSetResolutionRaw
#define D2GfxWindowSetResolutionRaw D2gfxOrdinal10032
#endif
#ifndef D2GfxWindowPlayCutsceneRaw
#define D2GfxWindowPlayCutsceneRaw D2gfxOrdinal10033
#endif
#ifndef D2GfxWindowIsCutscenePlayingRaw
#define D2GfxWindowIsCutscenePlayingRaw D2gfxOrdinal10034
#endif
#ifndef D2GfxWindowOpenSmackRaw
#define D2GfxWindowOpenSmackRaw D2gfxOrdinal10035
#endif
#ifndef D2GfxWindowDrawSmackFrameRaw
#define D2GfxWindowDrawSmackFrameRaw D2gfxOrdinal10036
#endif
#ifndef D2GfxWindowCloseSmackRaw
#define D2GfxWindowCloseSmackRaw D2gfxOrdinal10037
#endif
#ifndef D2GfxWindowHideAppBarsRaw
#define D2GfxWindowHideAppBarsRaw D2gfxOrdinal10038
#endif
#ifndef D2GfxWindowShowAppBarsRaw
#define D2GfxWindowShowAppBarsRaw D2gfxOrdinal10039
#endif
#ifndef D2GfxWindowGetScreenSizeRaw
#define D2GfxWindowGetScreenSizeRaw D2gfxOrdinal10040
#endif
#ifndef D2GfxQueryRendererRaw
#define D2GfxQueryRendererRaw D2gfxOrdinal10041
#endif
#ifndef D2GfxNukeCachesRaw
#define D2GfxNukeCachesRaw D2gfxOrdinal10042
#endif
#ifndef D2GfxWindowSetFullScreenRaw
#define D2GfxWindowSetFullScreenRaw D2gfxOrdinal10045
#endif
#ifndef D2GfxBeginFrameRaw
#define D2GfxBeginFrameRaw D2gfxOrdinal10048
#endif
#ifndef D2GfxEndFrameAndPresentRaw
#define D2GfxEndFrameAndPresentRaw D2gfxOrdinal10049
#endif
#ifndef D2GfxReadScreenRgbRaw
#define D2GfxReadScreenRgbRaw D2gfxOrdinal10050
#endif
#ifndef D2GfxTestDisplayTypeGlideOrUpRaw
#define D2GfxTestDisplayTypeGlideOrUpRaw D2gfxOrdinal10051
#endif
#ifndef D2GfxScaleSetPaletteRaw
#define D2GfxScaleSetPaletteRaw D2gfxOrdinal10052
#endif
#ifndef D2GfxScaleSetEnvInfoRaw
#define D2GfxScaleSetEnvInfoRaw D2gfxOrdinal10053
#endif
#ifndef D2GfxScaleSetVertexColorRaw
#define D2GfxScaleSetVertexColorRaw D2gfxOrdinal10054
#endif
#ifndef D2GfxScaleDrawDiamondRaw
#define D2GfxScaleDrawDiamondRaw D2gfxOrdinal10055
#endif
#ifndef D2GfxScaleDrawFrameRaw
#define D2GfxScaleDrawFrameRaw D2gfxOrdinal10056
#endif
#ifndef D2GfxScaleFillRectRaw
#define D2GfxScaleFillRectRaw D2gfxOrdinal10057
#endif
#ifndef D2GfxScaleFillSquareRaw
#define D2GfxScaleFillSquareRaw D2gfxOrdinal10058
#endif
#ifndef D2GfxScaleFillSpanRaw
#define D2GfxScaleFillSpanRaw D2gfxOrdinal10059
#endif
#ifndef D2GfxScaleFillSpanSelectRaw
#define D2GfxScaleFillSpanSelectRaw D2gfxOrdinal10060
#endif
#ifndef D2GfxScaleDrawLineRaw
#define D2GfxScaleDrawLineRaw D2gfxOrdinal10061
#endif
#ifndef D2GfxScaleClearBackBufferRaw
#define D2GfxScaleClearBackBufferRaw D2gfxOrdinal10062
#endif
#ifndef D2GfxScaleApplyRaw
#define D2GfxScaleApplyRaw D2gfxOrdinal10063
#endif
#ifndef D2GfxScaleGetRaw
#define D2GfxScaleGetRaw D2gfxOrdinal10064
#endif
#ifndef D2GfxScaleResetRaw
#define D2GfxScaleResetRaw D2gfxOrdinal10065
#endif
#ifndef D2GfxScaleStepUpRaw
#define D2GfxScaleStepUpRaw D2gfxOrdinal10066
#endif
#ifndef D2GfxScaleStepDownRaw
#define D2GfxScaleStepDownRaw D2gfxOrdinal10067
#endif
#ifndef D2GfxScaleSetPerspectiveCenterRaw
#define D2GfxScaleSetPerspectiveCenterRaw D2gfxOrdinal10068
#endif
#ifndef D2GfxScaleTestPerspectiveRangeRaw
#define D2GfxScaleTestPerspectiveRangeRaw D2gfxOrdinal10069
#endif
#ifndef D2GfxScaleProjectPointRaw
#define D2GfxScaleProjectPointRaw D2gfxOrdinal10070
#endif
#ifndef D2GfxScaleProjectPointDepthRaw
#define D2GfxScaleProjectPointDepthRaw D2gfxOrdinal10071
#endif
#ifndef D2GfxScaleResetPerspectiveDepthRaw
#define D2GfxScaleResetPerspectiveDepthRaw D2gfxOrdinal10072
#endif
#ifndef D2GfxScaleDrawTextRaw
#define D2GfxScaleDrawTextRaw D2gfxOrdinal10073
#endif
#ifndef D2GfxScaleSetDebugLightGridRaw
#define D2GfxScaleSetDebugLightGridRaw D2gfxOrdinal10074
#endif
#ifndef D2GfxScaleDrawCelPerspectiveRaw
#define D2GfxScaleDrawCelPerspectiveRaw D2gfxOrdinal10075
#endif
#ifndef D2GfxScaleDrawCelRaw
#define D2GfxScaleDrawCelRaw D2gfxOrdinal10076
#endif
#ifndef D2GfxScaleDrawCelPaletteRaw
#define D2GfxScaleDrawCelPaletteRaw D2gfxOrdinal10077
#endif
#ifndef D2GfxScaleDrawSpriteRowsRaw
#define D2GfxScaleDrawSpriteRowsRaw D2gfxOrdinal10078
#endif
#ifndef D2GfxScaleDrawSpriteShadowRaw
#define D2GfxScaleDrawSpriteShadowRaw D2gfxOrdinal10079
#endif
#ifndef D2GfxWindowDrawCelOutlineRaw
#define D2GfxWindowDrawCelOutlineRaw D2gfxOrdinal10080
#endif
#ifndef D2GfxWindowWarpBlockRaw
#define D2GfxWindowWarpBlockRaw D2gfxOrdinal10081
#endif
#ifndef D2GfxScaleDrawTileRaw
#define D2GfxScaleDrawTileRaw D2gfxOrdinal10082
#endif
#ifndef D2GfxWindowDrawWallOpaqueRaw
#define D2GfxWindowDrawWallOpaqueRaw D2gfxOrdinal10083
#endif
#ifndef D2GfxWindowDrawWallAlphaRaw
#define D2GfxWindowDrawWallAlphaRaw D2gfxOrdinal10084
#endif
#ifndef D2GfxWindowDrawWallOneLightRaw
#define D2GfxWindowDrawWallOneLightRaw D2gfxOrdinal10085
#endif

#endif
