#include "D2gfx.h"

DWORD __stdcall D2GfxWindowDrawWallOpaque(DWORD dwTile, DWORD dwX, DWORD dwY, DWORD dwLight, DWORD dwBoundaryMode)
{
	return gpfnGraphics->field_98(dwTile, dwX, dwY, dwLight, dwBoundaryMode);
}

DWORD __stdcall D2GfxWindowDrawWallAlpha(DWORD dwTile, DWORD dwX, DWORD dwY, DWORD dwLight, DWORD dwBoundaryMode, DWORD dwAlpha)
{
	return gpfnGraphics->field_9c(dwTile, dwX, dwY, dwLight, dwBoundaryMode, dwAlpha);
}

DWORD __stdcall D2GfxWindowDrawWallOneLight(DWORD dwTile, DWORD dwX, DWORD dwY, DWORD dwLight, DWORD dwBoundaryMode)
{
	return gpfnGraphics->field_a0(dwTile, dwX, dwY, dwLight, dwBoundaryMode);
}
