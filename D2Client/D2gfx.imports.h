#ifndef MATCHC_D2GFX_IMPORTS_H
#define MATCHC_D2GFX_IMPORTS_H

#include <windows.h>

struct D2GFXENVINFO;

DWORD __stdcall D2GfxInit(HINSTANCE, WNDPROC, int, DWORD);
void __fastcall D2GfxRelease(void);
BOOL __stdcall D2GfxReturnFalse(DWORD, DWORD, DWORD);
int __fastcall D2GfxGetDisplayType(void);
DWORD __fastcall D2GfxGetWindowed(void);
DWORD __stdcall D2GfxCutsceneCloseWindow(int);
DWORD __fastcall D2GfxCutsceneCreateWindow(void);
BOOL __fastcall D2GfxTestDisplayType3D(void);
BOOL __fastcall D2GfxGetPerspectiveAllowed(void);
void __fastcall D2GfxTogglePerspective(void);
void __stdcall D2GfxSetPerspective(BOOL);
void __fastcall D2GfxToggleBlendShadow(void);
void __stdcall D2GfxSetBlendShadow(BOOL);
void __fastcall D2GfxToggleFlatLighting(void);
void __stdcall D2GfxSetFlatLighting(BOOL);
void __stdcall D2GfxSetGamma(DWORD);
DWORD __fastcall D2GfxHasGammaControl(void);
void __fastcall D2GfxEnableVSync(void);
DWORD __fastcall D2GfxGetMemoryBudget(void);
void __fastcall D2GfxSetBlitParam(DWORD);
BOOL __stdcall WindowCreate(DWORD, int);
BOOL __fastcall D2GfxWindowDestroy(void);
void __stdcall WindowRequestMinimize(BOOL);
BOOL __fastcall D2GfxWindowTestFullScreen(void);
void __stdcall D2GfxWindowHideCursor(BOOL);
DWORD __stdcall WindowSetResolution(int, BOOL);
DWORD __fastcall WindowIsCutscenePlaying(void);
DWORD __stdcall WindowOpenSmack(DWORD, DWORD, DWORD);
DWORD __stdcall WindowDrawSmackFrame(DWORD);
DWORD __stdcall WindowCloseSmack(DWORD);
void __fastcall WindowHideAppBars(void);
void __fastcall D2GfxWindowShowAppBars(void);
DWORD __stdcall WindowGetScreenSize(int *, int *);
BOOL __fastcall D2GfxQueryRenderer(int, int);
DWORD __fastcall D2GfxNukeCaches(void);
DWORD __stdcall WindowSetFullScreen(BOOL);
DWORD __stdcall D2GfxReadScreenRgb(DWORD);
BOOL __fastcall D2GfxTestDisplayTypeGlideOrUp(void);
DWORD __stdcall ScaleSetPalette(PALETTEENTRY *);
void __stdcall ScaleSetEnvInfo(D2GFXENVINFO *);
void __stdcall D2GfxScaleSetVertexColor(DWORD, DWORD, DWORD);
void __stdcall ScaleDrawFrame(RECT *, BYTE);
void __stdcall ScaleFillRect(DWORD, BYTE);
void __stdcall ScaleFillSquare(DWORD, BYTE, DWORD);
void __stdcall D2GfxScaleFillSpanSelect(int, int, int, int, DWORD, DWORD);
void __fastcall ScaleStepUp(void);
void __fastcall ScaleStepDown(void);
DWORD __fastcall D2GfxScaleResetPerspectiveDepth(void);
void __cdecl D2GfxScaleDrawText(int, int, const char *, ...);
void __stdcall D2GfxScaleDrawSpriteRows(D2CELCONTEXT *, int, int, DWORD, DWORD, DWORD);
void __stdcall D2GfxScaleDrawSpriteShadow(D2CELCONTEXT *, int, DWORD);
DWORD __stdcall WindowWarpBlock(int, int);

extern "C"
{
	DWORD __fastcall D2gfxOrdinal10005(void);
	void __stdcall D2gfxOrdinal10008(DWORD);
	DWORD __fastcall D2gfxOrdinal10010(void);
	DWORD __fastcall D2gfxOrdinal10015Old106(void);
	DWORD __fastcall D2gfxOrdinal10016(void);
	DWORD __cdecl D2gfxOrdinal10026(...);
	DWORD __fastcall D2gfxOrdinal10027(void);
	DWORD __stdcall D2gfxOrdinal10034(DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10044(DWORD, DWORD, DWORD, DWORD);
	DWORD __fastcall D2gfxOrdinal10045(void);
	void __stdcall D2gfxOrdinal10051(DWORD, BYTE);
	void __stdcall D2gfxOrdinal10055(DWORD, DWORD, DWORD, DWORD, BYTE, DWORD);
	void __stdcall D2gfxOrdinal10057(DWORD, DWORD, DWORD, DWORD, BYTE, BYTE);
	void __stdcall D2gfxOrdinal10058(DWORD);
	void __fastcall D2gfxOrdinal10059(void);
	DWORD __fastcall D2gfxOrdinal10060(void);
	void __fastcall D2gfxOrdinal10061(void);
	void __stdcall D2gfxOrdinal10064(DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10065(DWORD, DWORD);
	void __stdcall D2gfxOrdinal10066(DWORD, DWORD, DWORD, DWORD, DWORD);
	void __stdcall D2gfxOrdinal10067(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10070(DWORD, DWORD, DWORD, DWORD);
	void __stdcall D2gfxOrdinal10071(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10072(DWORD, int, int, DWORD, DWORD, DWORD);
	void __stdcall D2gfxOrdinal10073(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10076(DWORD, DWORD, DWORD, BYTE);
	void __stdcall D2gfxOrdinal10079(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, BYTE, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10080(DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2gfxOrdinal10081(DWORD, DWORD, DWORD, DWORD, DWORD, BYTE);
	DWORD __stdcall D2gfxOrdinal10082(DWORD, DWORD, DWORD, DWORD, DWORD);
}

#endif
