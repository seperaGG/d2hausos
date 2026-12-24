#ifndef MATCHC_D2GFX_IMPORTS_WRAPPERS_H
#define MATCHC_D2GFX_IMPORTS_WRAPPERS_H

#include "D2gfx.imports.h"

#ifndef D2GfxGetDisplayType
#define D2GfxGetDisplayType() \
	((int)((DWORD(__fastcall *)(void))D2gfxOrdinal10003)())
#endif

#ifndef D2GfxGetResolution
#define D2GfxGetResolution() \
	((DWORD(__fastcall *)(void))D2gfxOrdinal10005)()
#endif

#ifndef D2GfxSetPerspectiveAllowed
#define D2GfxSetPerspectiveAllowed(fValue) \
	D2gfxOrdinal10010((DWORD)(fValue))
#endif

#ifndef D2GfxGetPerspective
#define D2GfxGetPerspective() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10012)())
#endif

#ifndef D2GfxGetFlatLighting
#define D2GfxGetFlatLighting() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10018)())
#endif

#ifndef D2GfxWindowUpdateMinimized
#define D2GfxWindowUpdateMinimized() \
	((BOOL)D2gfxOrdinal10028())
#endif

#ifndef D2GfxWindowGetHandle
#define D2GfxWindowGetHandle() \
	((HWND)D2gfxOrdinal10029())
#endif

#ifndef D2GfxWindowPlayCutscene
#define D2GfxWindowPlayCutscene(dwFileName, dwMode, dwTickProc) \
	D2gfxOrdinal10033((DWORD)(dwFileName), (DWORD)(dwMode), (DWORD)(dwTickProc))
#endif

#ifndef D2gfxWindowOpenSmack
#define D2gfxWindowOpenSmack(dwFileName, dwVideo) \
	WindowOpenSmack((DWORD)(dwFileName), (DWORD)(dwVideo))
#endif

#ifndef D2GfxBeginFrame
#define D2GfxBeginFrame() \
	D2gfxOrdinal10048()
#endif

#ifndef D2GfxEndFrameAndPresent
#define D2GfxEndFrameAndPresent() \
	((BOOL)((DWORD(__fastcall *)(void))D2gfxOrdinal10049)())
#endif

#ifndef D2GfxScaleDrawDiamond
#define D2GfxScaleDrawDiamond(dwRect, bColor) \
	D2gfxOrdinal10055((DWORD)(dwRect), (DWORD)(bColor))
#endif

#ifndef D2GfxScaleFillSpan
#define D2GfxScaleFillSpan(dwX1, dwY1, dwX2, dwY2, dwColor, dwMode)                                \
	D2gfxOrdinal10059((DWORD)(dwX1), (DWORD)(dwY1), (DWORD)(dwX2), (DWORD)(dwY2), (BYTE)(dwColor), \
		(DWORD)(dwMode))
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

#ifndef D2GfxWindowDrawCelOutline
#define D2GfxWindowDrawCelOutline(dwCelContext, dwX, dwY, dwColor) \
	D2gfxOrdinal10080((DWORD)(dwCelContext), (DWORD)(dwX), (DWORD)(dwY), (BYTE)(dwColor))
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

#ifndef D2GfxGetDisplayTypeRaw
#define D2GfxGetDisplayTypeRaw D2gfxOrdinal10003
#endif
#ifndef D2GfxGetResolutionRaw
#define D2GfxGetResolutionRaw D2gfxOrdinal10005
#endif
#ifndef D2GfxSetPerspectiveAllowedRaw
#define D2GfxSetPerspectiveAllowedRaw D2gfxOrdinal10010
#endif
#ifndef D2GfxGetPerspectiveRaw
#define D2GfxGetPerspectiveRaw D2gfxOrdinal10012
#endif
#ifndef D2GfxGetFlatLightingRaw
#define D2GfxGetFlatLightingRaw D2gfxOrdinal10018
#endif
#ifndef D2GfxWindowUpdateMinimizedRaw
#define D2GfxWindowUpdateMinimizedRaw D2gfxOrdinal10028
#endif
#ifndef D2GfxWindowGetHandleRaw
#define D2GfxWindowGetHandleRaw D2gfxOrdinal10029
#endif
#ifndef D2GfxWindowPlayCutsceneRaw
#define D2GfxWindowPlayCutsceneRaw D2gfxOrdinal10033
#endif
#ifndef D2GfxBeginFrameRaw
#define D2GfxBeginFrameRaw D2gfxOrdinal10048
#endif
#ifndef D2GfxEndFrameAndPresentRaw
#define D2GfxEndFrameAndPresentRaw D2gfxOrdinal10049
#endif
#ifndef D2GfxScaleDrawDiamondRaw
#define D2GfxScaleDrawDiamondRaw D2gfxOrdinal10055
#endif
#ifndef D2GfxScaleFillSpanRaw
#define D2GfxScaleFillSpanRaw D2gfxOrdinal10059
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
#ifndef D2GfxWindowDrawCelOutlineRaw
#define D2GfxWindowDrawCelOutlineRaw D2gfxOrdinal10080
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
