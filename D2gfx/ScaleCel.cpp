#include "D2gfx.h"

void __stdcall D2GfxScaleDrawCelPerspective(DWORD dwCelContext, DWORD dwX, DWORD dwY, DWORD dwColor, DWORD dwMode, DWORD dwBoundary, DWORD dwPreMap)
{
	gpfnGraphics->field_80(dwCelContext, dwX, dwY, dwColor, dwMode, dwBoundary, dwPreMap);
}

DWORD __stdcall D2GfxScaleDrawCel(DWORD dwCelContext, DWORD dwX, DWORD dwY, DWORD dwColor, DWORD dwMode, DWORD dwPreMap)
{
	return gpfnGraphics->field_84(dwCelContext, dwX, dwY, dwColor, dwMode, dwPreMap);
}

void __stdcall D2GfxScaleDrawCelPalette(DWORD dwCelContext, DWORD dwX, DWORD dwY, DWORD dwColor, DWORD dwMode, DWORD dwPaletteIndex)
{
	gpfnGraphics->field_88(dwCelContext, dwX, dwY, dwColor, dwMode, dwPaletteIndex);
}

void __stdcall D2GfxScaleDrawSpriteRows(DWORD dwCelContext, DWORD dwX, DWORD dwY, DWORD dwFromBottom, DWORD dwRows, DWORD dwMode)
{
	if (dwRows)
		gpfnGraphics->field_8c(dwCelContext, dwX, dwY, dwFromBottom, dwRows, dwMode);
}

void __stdcall D2GfxScaleDrawSpriteClipped(DWORD dwCelContext, DWORD dwX, DWORD dwY, DWORD dwClipRect, DWORD dwMode)
{
	gpfnGraphics->field_98(dwCelContext, dwX, dwY, dwClipRect, dwMode);
}

void __stdcall D2GfxScaleDrawSpriteShadow(DWORD dwCelContext, int nX, DWORD dwY)
{
	gpfnGraphics->field_90(dwCelContext, nX + 2, dwY);
}

DWORD __stdcall D2GfxWindowDrawCelOutline(DWORD dwCelContext, DWORD dwX, DWORD dwY, DWORD dwColor)
{
	return gpfnGraphics->field_94(dwCelContext, dwX, dwY, dwColor);
}

DWORD __stdcall D2GfxWindowWarpBlock(DWORD dwX, DWORD dwY)
{
	return gpfnGraphics->field_d0(dwX, dwY);
}
