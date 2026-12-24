#ifndef D2GFX_IMPORTS_H
#define D2GFX_IMPORTS_H

/* The functions D2gfx.dll exports, in the order of its ordinals; the types are the exporter's (D2gfx/), the names mostly ours */
#include <windows.h>

struct D2CELCONTEXT;
struct D2CLIPRECT;
struct D2GFXENVINFO;
struct D2GFXTILEPOINT;
struct D2SMACKVIDEO;
struct D2TILE;

DWORD __stdcall D2GfxInit(HINSTANCE hInstance, WNDPROC pfnWndProc, int nDisplayType, DWORD dwWindowed);
BOOL __fastcall D2GfxRelease(void);
BOOL __stdcall D2GfxReturnFalse(DWORD dwUnused1, DWORD dwUnused2, DWORD dwUnused3);
int __fastcall D2GfxGetDisplayType(void);
DWORD __fastcall D2GfxGetWindowed(void);
DWORD __fastcall D2GfxGetResolution(void);
BOOL __fastcall D2GfxTestDisplayType3D(void);
BOOL __fastcall D2GfxGetPerspectiveAllowed(void);
void __stdcall D2GfxSetPerspectiveAllowed(BOOL fValue);
void __fastcall D2GfxTogglePerspective(void);
BOOL __fastcall D2GfxGetPerspective(void);
void __stdcall D2GfxSetPerspective(BOOL fPerspective);
void __fastcall D2GfxToggleBlendShadow(void);
BOOL __fastcall D2GfxGetBlendShadow(void);
void __stdcall D2GfxSetBlendShadow(BOOL fValue);
void __fastcall D2GfxToggleFlatLighting(void);
BOOL __fastcall D2GfxGetFlatLighting(void);
void __stdcall D2GfxSetFlatLighting(BOOL fValue);
void __stdcall D2GfxSetGamma(DWORD dwGamma);
DWORD __fastcall D2GfxHasGammaControl(void);
void __fastcall D2GfxEnableVSync(void);
DWORD __fastcall D2GfxGetMemoryBudget(void);
void __fastcall D2GfxSetBlitParam(DWORD dwValue);
BOOL __stdcall D2GfxWindowCreate(DWORD dwWindowed, int nResolution);
BOOL __fastcall D2GfxWindowDestroy(void);
void __stdcall D2GfxWindowRequestMinimize(BOOL fMinimize);
BOOL __cdecl D2GfxWindowUpdateMinimized(void);
HWND __fastcall D2GfxWindowGetHandle(void);
BOOL __fastcall D2GfxWindowTestFullScreen(void);
void __stdcall D2GfxWindowHideCursor(BOOL fHide);
DWORD __stdcall D2GfxWindowSetResolution(int nResolution, BOOL fForce);
DWORD __fastcall D2GfxNukeCaches(void);
DWORD __fastcall D2GfxCutsceneCreateWindow(void);
DWORD __stdcall D2GfxCutsceneCloseWindow(int nResolution);
DWORD __stdcall D2GfxWindowPlayCutscene(const char *pszFileName, DWORD dwMode, void (__fastcall *pfnTick)(void));
DWORD __fastcall D2GfxWindowIsCutscenePlaying(void);
DWORD __stdcall D2GfxWindowOpenSmack(const char *pszFileName, D2SMACKVIDEO *ptVideo, BYTE bFlag);
DWORD __stdcall D2GfxWindowDrawSmackFrame(D2SMACKVIDEO *ptVideo);
DWORD __stdcall D2GfxWindowCloseSmack(D2SMACKVIDEO *ptVideo);
void __fastcall D2GfxWindowHideAppBars(void);
void __fastcall D2GfxWindowShowAppBars(void);
DWORD __stdcall D2GfxWindowGetScreenSize(int *pnWidth, int *pnHeight);
BOOL __fastcall D2GfxQueryRenderer(int nOption, int nValue);
DWORD __stdcall D2GfxWindowSetFullScreen(BOOL fFullScreen);
DWORD __stdcall D2GfxBeginFrame(BOOL fClear, BYTE bRed, BYTE bGreen, BYTE bBlue);
BOOL __fastcall D2GfxEndFrameAndPresent(void);
DWORD __stdcall D2GfxReadScreenRgb(BYTE *pbDest);
BOOL __fastcall D2GfxTestDisplayTypeGlideOrUp(void);
DWORD __stdcall D2GfxScaleSetPalette(PALETTEENTRY *ptEntries);
void __stdcall D2GfxScaleSetEnvInfo(D2GFXENVINFO *ptEnvInfo);
void __stdcall D2GfxScaleSetVertexColor(DWORD dwRed, DWORD dwGreen, DWORD dwBlue);
void __stdcall D2GfxScaleDrawDiamond(const RECT *prc, BYTE bColor);
void __stdcall D2GfxScaleDrawFrame(const RECT *prc, BYTE bColor);
void __stdcall D2GfxScaleFillRect(RECT *prc, BYTE bColor);
void __stdcall D2GfxScaleFillSquare(const POINT *ptCenter, BYTE bSize, BYTE bColor);
void __stdcall D2GfxScaleFillSpan(int nX1, int nY1, int nX2, int nY2, BYTE bColor, int nMode);
void __stdcall D2GfxScaleFillSpanSelect(int nX1, int nY1, int nX2, int nY2, BYTE bColor, BYTE bAlpha);
void __stdcall D2GfxScaleDrawLine(DWORD dwX1, DWORD dwY1, DWORD dwX2, DWORD dwY2, BYTE bColor, BYTE bAlpha);
void __stdcall D2GfxScaleClearBackBuffer(BOOL fAbovePanel);
void __fastcall D2GfxScaleApply(void);
int __fastcall D2GfxScaleGet(void);
void __fastcall D2GfxScaleReset(void);
void __fastcall D2GfxScaleStepUp(void);
void __fastcall D2GfxScaleStepDown(void);
void __stdcall D2GfxScaleSetPerspectiveCenter(int nX, int nY);
BOOL __stdcall D2GfxScaleTestPerspectiveRange(int nX, int nY);
void __stdcall D2GfxScaleProjectPoint(int nX, int nY, int nZ, int *pnScreenX, int *pnScreenY);
void __stdcall D2GfxScaleProjectPointDepth(int nX, int nY, int nZ, int *pnScreenX, int *pnScreenY, BOOL fFar);
DWORD __fastcall D2GfxScaleResetPerspectiveDepth(void);
void __cdecl D2GfxScaleDrawText(int nX, int nY, const char *pszFormat, ...);
DWORD __stdcall D2GfxScaleSetDebugLightGrid(const void *pPalette, const void *pGrid, DWORD dwLightX, DWORD dwLightY);
void __stdcall D2GfxScaleDrawCelPerspective(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, int nBoundary, const BYTE *pbPreMap);
DWORD __stdcall D2GfxScaleDrawCel(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, const BYTE *pbPreMap);
void __stdcall D2GfxScaleDrawCelPalette(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, int nPreMap);
void __stdcall D2GfxScaleDrawSpriteRows(D2CELCONTEXT *ptCelContext, int nX, int nY, int nFromBottom, int nRows, int nMode);
void __stdcall D2GfxScaleDrawSpriteShadow(D2CELCONTEXT *ptCelContext, int nX, int nY);
DWORD __stdcall D2GfxWindowDrawCelOutline(D2CELCONTEXT *ptCelContext, int nX, int nY, BYTE bColor);
void __stdcall D2GfxScaleDrawSpriteClipped(D2CELCONTEXT *ptCelContext, int nX, int nY, const D2CLIPRECT *ptClipRect, int nMode);
DWORD __stdcall D2GfxWindowWarpBlock(int nX, int nY);
void __stdcall D2GfxScaleDrawTile(D2TILE *ptTile, D2GFXTILEPOINT *ptPoints, DWORD dwX, DWORD dwY, DWORD dwTileX, DWORD dwTileY, BYTE bAlpha, DWORD dwBoundaryMode, DWORD dwFilter);
DWORD __stdcall D2GfxWindowDrawWallOpaque(D2TILE *ptTile, int nX, int nY, DWORD *pdwLight, int nBoundaryMode);
DWORD __stdcall D2GfxWindowDrawWallAlpha(D2TILE *ptTile, int nX, int nY, DWORD *pdwLight, int nBoundaryMode, BYTE bAlpha);
DWORD __stdcall D2GfxWindowDrawWallOneLight(D2TILE *ptTile, int nX, int nY, DWORD dwLight, int nBoundaryMode);

#endif
