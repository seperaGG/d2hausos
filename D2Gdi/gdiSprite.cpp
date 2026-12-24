#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Gdi\\Src\\gdiSprite.cpp"
#include "gdiCore.h"
#include "D2GdiImports.h"
#include "Macros.h"
#include "gdiCel.h"

struct GDIBLENDPAIR
{
 	DWORD		dwLightTopLeft;
 	DWORD		dwLightTopRight;
 	DWORD		dwLightBottomRight;
 	DWORD		dwLightBottomLeft;
};

void __fastcall GdiSpriteDrawRows(D2CELCONTEXT *ptCelContext, int nX, int nY, int nFromBottom, int nRows, int nMode)
{
	BYTE *pbBlend;

	if (!D2CMPSpriteCacheGetContextCel(ptCelContext, 0, 1))
		return;
	if (!GdiCelIsVisible(ptCelContext->hCel, nX, nY, FALSE))
		return;
	switch (nMode)
	{
	case 0: pbBlend = gptEnvInfo->pbBlendMode0; break;
	case 1: pbBlend = gptEnvInfo->pbBlendMode1; break;
	case 2: pbBlend = gptEnvInfo->pbBlendMode2; break;
	case 3: pbBlend = gptEnvInfo->pbBlendMode3; break;
	case 4: pbBlend = gptEnvInfo->pbBlendMode4; break;
	case 6: pbBlend = gptEnvInfo->pbBlendMode6; break;
	default: pbBlend = NULL; break;
	}
	D2CMPCelContextDrawRows(ptCelContext, nX, nY, gnGdiClipLeft, gnGdiClipRight, gpbOffscreenBuffer, gnBufferHeight, gnBufferWidth, NULL, pbBlend, nFromBottom, nRows, NULL);
}

static BOOL __fastcall GdiCelClipRows(D2CEL *ptCel, int nX, int nY, const D2CLIPRECT *ptSourceRect, D2CLIPRECT *ptClipRect)
{
	int nWidth;
	int nHeight;
	int nTop;
	int nBottom;
	int nLeft;
	int nRight;

	nWidth = D2CMPCelGetWidth(ptCel);
	nHeight = D2CMPCelGetHeight(ptCel);
	nLeft = max(ptSourceRect->left, 0);
	nRight = min(ptSourceRect->right, gnBufferWidth);
	if (nLeft > nRight)
		return FALSE;
	nX += D2CMPCelGetOffsetX(ptCel);
	if (nX >= nRight)
		return FALSE;
	nWidth += nX;
	if (nWidth < nLeft)
		return FALSE;
	nTop = max(ptSourceRect->top, 0);
	nBottom = min(ptSourceRect->bottom, gnBufferHeight);
	if (nTop > nBottom)
		return FALSE;
	nY += D2CMPCelGetOffsetY(ptCel);
	if (nY < nTop)
		return FALSE;
	if (nY - nHeight > nBottom)
		return FALSE;
	if (nY <= nBottom)
		ptClipRect->top = 0;
	else
		ptClipRect->top = nY - nBottom - 1;
	if (nY - nHeight >= nTop)
		ptClipRect->bottom = nHeight - ptClipRect->top;
	else
		ptClipRect->bottom = nY - nTop - ptClipRect->top + 1;
#line 206
	D2ASSERT(ptClipRect->bottom > 0);
	ptClipRect->left = nLeft;
	ptClipRect->right = nRight;
	return TRUE;
}

void __fastcall GdiSpriteDrawClipped(D2CELCONTEXT *ptCelContext, int nX, int nY, const D2CLIPRECT *ptSourceRect, int nMode)
{
	D2CLIPRECT tClip;
	BYTE *pbBlend;

	if (!D2CMPSpriteCacheGetContextCel(ptCelContext, 0, 1))
		return;
	if (!GdiCelClipRows(ptCelContext->hCel, nX, nY, ptSourceRect, &tClip))
		return;
	switch (nMode)
	{
	case 0: pbBlend = gptEnvInfo->pbBlendMode0; break;
	case 1: pbBlend = gptEnvInfo->pbBlendMode1; break;
	case 2: pbBlend = gptEnvInfo->pbBlendMode2; break;
	case 3: pbBlend = gptEnvInfo->pbBlendMode3; break;
	case 4: pbBlend = gptEnvInfo->pbBlendMode4; break;
	case 6: pbBlend = gptEnvInfo->pbBlendMode6; break;
	default: pbBlend = NULL; break;
	}
	D2CMPCelContextDrawRows(ptCelContext, nX, nY, tClip.left, tClip.right, gpbOffscreenBuffer, gnBufferHeight, gnBufferWidth, NULL, pbBlend, tClip.top, tClip.bottom, NULL);
}

void __fastcall GdiSpriteDrawShadow(D2CELCONTEXT *ptCelContext, int nX, int nY)
{
	BYTE *pbTable;

	if (!D2CMPSpriteCacheGetContextCel(ptCelContext, 0, 1))
		return;
	if (!GdiCelIsVisible(ptCelContext->hCel, nX, nY, TRUE))
		return;
	pbTable = NULL;
	if (GdiGetDrawCtxFlag())
		pbTable = gptEnvInfo->pbBlendMode2;
	D2CMPCelContextDrawShadow(ptCelContext, nX, nY, gnGdiClipLeft, gnGdiClipRight, gpbOffscreenBuffer, gnBufferHeight, gnBufferWidth, pbTable, 0);
}

void __stdcall GdiSpriteStub(DWORD dwY, DWORD dwColor)
{
}

void __fastcall GdiSpriteWarp(int nX, int nY)
{
#line 424
	D2ASSERT(nX > 0 && nX < gnBufferWidth - 80);
#line 425
	D2ASSERT(nY > 0 && nY < gnBufferHeight - 80);
	D2CMPFastCmpWarp(gpbOffscreenBuffer + nY * gnBufferWidth + nX, gnBufferWidth);
}

BOOL __fastcall GdiSpriteDrawUnitBlocks(D2TILE *ptTile, int nX, int nY, DWORD dwUnused, int nBoundaryMode)
{
	int nRightBound;
	int nLeftBound;
	int nBottomBound;
	int i;
	int nPartX;
	int nPartY;
	BOOL fFound;

	fFound = FALSE;
	if (D2CMPTileCacheLoadTile(ptTile, 1, 0))
	{
		nLeftBound = -32;
		nRightBound = gnBufferWidth;
		nBottomBound = gnBufferHeight + 32;
		switch (nBoundaryMode)
		{
		case 1:
			nRightBound -= gnBufferWidth / 2;
			break;
		case 2:
			nLeftBound = gnBufferWidth / 2 - 32;
			break;
		}
		for (i = 0; i < ptTile->nCompCount; i++)
		{
			nPartX = nX;
			nPartX += ptTile->ptCompArray[i].sOffsetX;
			nPartY = ptTile->ptCompArray[i].sOffsetY + nY;
			if (nPartX >= nLeftBound && nPartX < nRightBound && nPartY >= -32 && nPartY < nBottomBound)
			{
				fFound = TRUE;
				if (GdiGetDrawCtxFlag())
					gptBlitTable->pfnDrawBlockFlags(ptTile->ptCompArray[i].ptData, nPartX, nPartY, 192);
				else
					gptBlitTable->pfnDrawBlock(ptTile->ptCompArray[i].ptData, nPartX, nPartY);
			}
		}
	}
	return fFound;
}

BOOL __fastcall GdiSpriteDrawWallShaded(D2TILE *ptTile, int nX, int nY, const BYTE *pbShadeTable, int nBoundaryMode, DWORD dwAlpha)
{
	int nRightBound;
	int nLeftBound;
	int nBottomBound;
	int i;
	int nPartX;
	int nPartY;
	int nColumn;
	BOOL fFound;
	D2TILECOMP *ptPart;
	GDIBLENDPAIR tBlend;

	fFound = FALSE;
	if (D2CMPTileCacheLoadTile(ptTile, 1, 0))
	{
		nLeftBound = -32;
		nRightBound = gnBufferWidth;
		nBottomBound = gnBufferHeight + 32;
		switch (nBoundaryMode)
		{
		case 1:
			nRightBound -= gnBufferWidth / 2;
			break;
		case 2:
			nLeftBound = gnBufferWidth / 2 - 32;
			break;
		}
		for (i = 0; i < ptTile->nCompCount; i++)
		{
			nPartX = nX;
			nPartX += ptTile->ptCompArray[i].sOffsetX;
			nPartY = ptTile->ptCompArray[i].sOffsetY + nY;
			if (nPartX >= nLeftBound && nPartX < nRightBound && nPartY >= -32 && nPartY < nBottomBound)
			{
				fFound = TRUE;
				ptPart = &ptTile->ptCompArray[i];
				nColumn = ptPart->sOffsetX >> 5;
				tBlend.dwLightTopLeft = pbShadeTable[nColumn * 4];
				tBlend.dwLightBottomLeft = tBlend.dwLightTopLeft;
				tBlend.dwLightTopRight = pbShadeTable[nColumn * 4 + 4];
				tBlend.dwLightBottomRight = tBlend.dwLightTopRight;
				gptBlitTable->pfnDrawBlockShadedArg(ptPart->ptData, nPartX, nPartY, &tBlend, dwAlpha);
			}
		}
	}
	return fFound;
}

BOOL __fastcall GdiSpriteDrawWallLow(D2TILE *ptTile, int nX, int nY, const BYTE *pbShadeTable, int nBoundaryMode)
{
	int nRightBound;
	int nLeftBound;
	int nBottomBound;
	int i;
	int nPartX;
	int nPartY;
	int nColumn;
	BOOL fFound;
	D2TILECOMP *ptPart;
	GDIBLENDPAIR tBlend;

	fFound = FALSE;
	if (D2CMPTileCacheLoadTile(ptTile, 1, 0))
	{
		nLeftBound = -32;
		nRightBound = gnBufferWidth;
		nBottomBound = gnBufferHeight + 32;
		switch (nBoundaryMode)
		{
		case 1:
			nRightBound -= gnBufferWidth / 2;
			break;
		case 2:
			nLeftBound = gnBufferWidth / 2 - 32;
			break;
		}
		for (i = 0; i < ptTile->nCompCount; i++)
		{
			nPartX = nX;
			nPartX += ptTile->ptCompArray[i].sOffsetX;
			nPartY = ptTile->ptCompArray[i].sOffsetY + nY;
			if (nPartX >= nLeftBound && nPartX < nRightBound && nPartY >= -32 && nPartY < nBottomBound)
			{
				fFound = TRUE;
				ptPart = &ptTile->ptCompArray[i];
				nColumn = ptPart->sOffsetX >> 5;
				tBlend.dwLightTopLeft = pbShadeTable[nColumn * 4];
				tBlend.dwLightBottomLeft = tBlend.dwLightTopLeft;
				tBlend.dwLightTopRight = pbShadeTable[nColumn * 4 + 4];
				tBlend.dwLightBottomRight = tBlend.dwLightTopRight;
				gptBlitTable->pfnDrawBlockShaded(ptPart->ptData, nPartX, nPartY, &tBlend);
			}
		}
	}
	return fFound;
}
