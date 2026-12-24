#ifndef MATCH_D2GDI_IMPORTS_H
#define MATCH_D2GDI_IMPORTS_H

#include <windows.h>
#include "D2CMP.h"
#include "Storm.h"

struct D2TILE;

BYTE WINAPI D2CMPPaletteFindNearest(const BYTE *pbPalette, DWORD dwEntries, int nColor0, int nColor1, int nColor2);
void WINAPI D2CMPCelContextDraw(D2CELCONTEXT *pCelContext, int nX, int nY, int nClipLeft, int nClipRight, BYTE *pDestSurface, int nSurfaceHeight, DWORD dwStride, const BYTE *pbColorMap, const BYTE *pbBlend, const BYTE *pbPreMap);
void WINAPI D2CMPCelContextDrawRows(D2CELCONTEXT *pCelContext, int nX, int nY, int nClipLeft, int nClipRight, BYTE *pDestSurface, int nSurfaceHeight, DWORD dwStride, const BYTE *pbColorMap, const BYTE *pbBlend, int nFromBottom, int nRows, const BYTE *pbPreMap);
void WINAPI D2CMPCelContextDrawShadow(D2CELCONTEXT *pCelContext, int nX, int nY, int nClipLeft, int nClipRight, BYTE *pDestSurface, int nSurfaceHeight, DWORD dwStride, const BYTE *pbTable, DWORD dwColor);
DWORD WINAPI D2CMPCelGetWidth(D2CEL *pCel);
DWORD WINAPI D2CMPCelGetHeight(D2CEL *pCel);
int WINAPI D2CMPCelGetOffsetX(D2CEL *pCel);
int WINAPI D2CMPCelGetOffsetY(D2CEL *pCel);
void WINAPI D2CMPFastCmpWarp(BYTE *pbSurface, int nPitch);
BOOL WINAPI D2CMPSpriteCacheGetContextCel(D2CELCONTEXT *ptCelContext, BOOL fPoll, BOOL fAsyncAhead);
BOOL WINAPI D2CMPTileCacheLoadTile(D2TILE *ptTile, DWORD dwUnused);

extern "C"
{
	__declspec(dllimport) DWORD __stdcall SmackClose(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackDoFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackNextFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackOpen(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackToBuffer(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackWait(DWORD);
}

#endif
