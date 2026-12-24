#include "D2gfx.h"

DWORD __stdcall D2GfxBeginFrame(BOOL fClear, BYTE bRed, BYTE bGreen, BYTE bBlue)
{
	return gpfnGraphics->field_18(fClear, bRed, bGreen, bBlue);
}

BOOL __fastcall D2GfxEndFrameAndPresent(void)
{
	gpfnGraphics->field_1c();
	gpfnGraphics->field_20();
	return TRUE;
}

DWORD __stdcall D2GfxReadScreenRgb(DWORD dwArg)
{
	return gpfnGraphics->field_28(dwArg);
}

BOOL __fastcall D2GfxTestDisplayTypeGlideOrUp(void)
{
	return gtGfxSystem.eDispType >= DISPLAYTYPE_GLIDE;
}

void __stdcall D2GfxScaleDrawDiamond(DWORD dwRect, BYTE bColor)
{
	gpfnGraphics->field_a8(dwRect, bColor);
}

void __stdcall D2GfxScaleDrawFrame(DWORD dwRect, BYTE bColor)
{
	gpfnGraphics->field_ac(dwRect, bColor);
}

void __stdcall D2GfxScaleFillRect(DWORD dwRect, BYTE bColor)
{
	gpfnGraphics->field_b0(dwRect, bColor);
}

void __stdcall D2GfxScaleFillSquare(DWORD dwCenter, BYTE bSize, DWORD dwColor)
{
	gpfnGraphics->field_b4(dwCenter, bSize, dwColor);
}

void __stdcall D2GfxScaleFillSpan(int nX1, int nY1, int nX2, int nY2, DWORD dwColor, DWORD dwMode)
{
	if (nX2 < nX1 || nY2 < nY1)
		return;
	gpfnGraphics->field_b8(nX1, nY1, nX2, nY2, dwColor, dwMode);
}

void __stdcall D2GfxScaleFillSpanSelect(int nX1, int nY1, int nX2, int nY2, DWORD dwColor, DWORD dwAlpha)
{
	if (nX2 < nX1 || nY2 < nY1)
		return;
	gpfnGraphics->field_bc(nX1, nY1, nX2, nY2, dwColor, dwAlpha);
}

void __stdcall D2GfxScaleDrawLine(DWORD dwX1, DWORD dwY1, DWORD dwX2, DWORD dwY2, DWORD dwColor, DWORD dwAlpha)
{
	gpfnGraphics->field_c0(dwX1, dwY1, dwX2, dwY2, dwColor, dwAlpha);
}

void __stdcall D2GfxScaleClearBackBuffer(DWORD dwArg)
{
	gpfnGraphics->field_c4(dwArg);
}

void __stdcall D2GfxScaleDrawTile(DWORD dwTile, DWORD dwVertices, DWORD dwX, DWORD dwY, DWORD dwTileX, DWORD dwTileY, DWORD dwAlpha, DWORD dwBoundaryMode, DWORD dwFilter)
{
	gpfnGraphics->field_7c(dwTile, dwVertices, dwX, dwY, dwTileX, dwTileY, dwAlpha, dwBoundaryMode, dwFilter);
}
