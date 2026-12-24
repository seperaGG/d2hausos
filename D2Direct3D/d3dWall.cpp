#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Direct3D\\Src\\d3dWall.cpp"
#include "d3dCaches.h"
#include "Storm.h"
#include "D2Direct3DImports.h"
#include "Macros.h"

#define NUMBER_OF_SUPPORTED_TILE_TYPES	10

static D3DTLVERTEX sgatWallGrid[15] = { 0 };
static D3DTLVERTEX sgatWallQuad[4] = { 0 };
static WORD sgawWallStrip[22] = { 0, 1, 3, 4, 6, 7, 9, 10, 12, 13, 13, 1, 1, 2, 4, 5, 7, 8, 10, 11, 13, 14 };
struct D3DWALLCORNER
{
 	int			nX;
 	int			nY;
 	int			nHeight;
};
static D3DWALLCORNER sgatWallCorner[NUMBER_OF_SUPPORTED_TILE_TYPES][6] =
{
	{ { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
	{ { 0, 5, -40 }, { 0, 3, -56 }, { 0, 1, -72 }, { 0, -1, -88 }, { 0, -3, -104 }, { 0, -5, -120 } },
	{ { -5, 0, -120 }, { -3, 0, -104 }, { -1, 0, -88 }, { 1, 0, -72 }, { 3, 0, -56 }, { 5, 0, -40 } },
	{ { 0, 5, -40 }, { 0, 3, -56 }, { 0, 1, -72 }, { 1, 0, -72 }, { 3, 0, -56 }, { 5, 0, -40 } },
	{ { -5, 0, -120 }, { -3, 0, -104 }, { -1, 0, -88 }, { 0, -1, -88 }, { 0, -3, -104 }, { 0, -5, -120 } },
	{ { 0, 5, -40 }, { 0, 3, -56 }, { 0, 1, -72 }, { 1, 0, -72 }, { 3, 0, -56 }, { 5, 0, -40 } },
	{ { 5, 10, 40 }, { 5, 8, 24 }, { 5, 6, 8 }, { 5, 4, -8 }, { 5, 2, -24 }, { 5, 0, -40 } },
	{ { 0, 5, -40 }, { 2, 5, -24 }, { 4, 5, -8 }, { 6, 5, 8 }, { 8, 5, 24 }, { 10, 5, 40 } },
	{ { 0, 5, -40 }, { 2, 5, -24 }, { 4, 5, -8 }, { 5, 4, -8 }, { 5, 2, -24 }, { 5, 0, -40 } },
	{ { 0, 5, -40 }, { 2, 5, -24 }, { 4, 5, -8 }, { 5, 4, -8 }, { 5, 2, -24 }, { 5, 0, -40 } },
};

void WINAPI D3DWallStartup(void)
{
	D3DWALLCORNER *ptCorner;
	int nType;
	int nColumn;
	int i;
	int j;

	sgatWallQuad[0].flX = 0.0f;
	sgatWallQuad[0].flY = 0.0f;
	sgatWallQuad[0].field_08 = 0.5f;
	sgatWallQuad[0].field_0c = 1.0f;
	sgatWallQuad[0].flU = 0.0f;
	sgatWallQuad[0].flV = 0.0f;
	sgatWallQuad[1].flX = 0.0f;
	sgatWallQuad[1].flY = 0.0f;
	sgatWallQuad[1].field_08 = 0.5f;
	sgatWallQuad[1].field_0c = 1.0f;
	sgatWallQuad[1].flU = 0.0f;
	sgatWallQuad[1].flV = 1.0f;
	sgatWallQuad[2].flX = 0.0f;
	sgatWallQuad[2].flY = 0.0f;
	sgatWallQuad[2].field_08 = 0.5f;
	sgatWallQuad[2].field_0c = 1.0f;
	sgatWallQuad[2].flU = 1.0f;
	sgatWallQuad[2].flV = 1.0f;
	sgatWallQuad[3].flX = 0.0f;
	sgatWallQuad[3].flY = 0.0f;
	sgatWallQuad[3].field_08 = 0.5f;
	sgatWallQuad[3].field_0c = 1.0f;
	sgatWallQuad[3].flU = 1.0f;
	sgatWallQuad[3].flV = 0.0f;
	for (i = 0; i < 5; i++)
	{
		for (j = 0; j < 3; j++)
		{
			sgatWallGrid[i * 3 + j].field_08 = 0.5f;
			sgatWallGrid[i * 3 + j].field_0c = 1.0f;
			sgatWallGrid[i * 3 + j].flU = (j * 0.984375f) * 0.5f + 0.015625f;
			sgatWallGrid[i * 3 + j].flV = (i * 0.984375f) * 0.25f + 0.015625f;
		}
	}
	for (nType = 0; nType < NUMBER_OF_SUPPORTED_TILE_TYPES; nType++)
	{
		for (nColumn = 0; nColumn < 6; nColumn++)
		{
			ptCorner = &sgatWallCorner[nType][nColumn];
			ptCorner->nX <<= 16;
			ptCorner->nY <<= 16;
		}
	}
}

static inline void D3DWallPlaceQuad(int nLeft, int nTop, int nRight, int nBottom)
{
	sgatWallQuad[0].flX = (float)nLeft;
	sgatWallQuad[0].flY = (float)nTop;
	sgatWallQuad[1].flX = (float)nLeft;
	sgatWallQuad[1].flY = (float)nBottom;
	sgatWallQuad[2].flX = (float)nRight;
	sgatWallQuad[2].flY = (float)nBottom;
	sgatWallQuad[3].flX = (float)nRight;
	sgatWallQuad[3].flY = (float)nTop;
}

static inline BOOL D3DWallOnScreen(const D3DTLVERTEX *ptVertex, const RECT *prClip)
{
	if (ptVertex->flX >= (float)prClip->left && ptVertex->flX < (float)prClip->right && ptVertex->flY >= (float)prClip->top && ptVertex->flY < (float)prClip->bottom)
		return TRUE;
	return FALSE;
}

static void __fastcall D3DWallGetClip(int nBoundary, BOOL fPerspective, RECT *prClip, int *pnXScrollOffset);

BOOL __fastcall D3DWallDrawFlat(D2TILE *pTile, int nX, int nY, BYTE bLight, BYTE bAlpha, int nBoundary)
{
	BOOL fDrawn;
	RECT tClip;
	int nPartX;
	int nPartY;
	int nPartRight;
	int nPartTop;
	int i;

	fDrawn = FALSE;
	D3DWallGetClip(nBoundary, FALSE, &tClip, NULL);
	nY += 32;
	for (i = 0; i < pTile->nCompCount; i++)
	{
		nPartX = pTile->ptCompArray[i].sOffsetX + nX;
		nPartY = pTile->ptCompArray[i].sOffsetY + nY;
		if (nPartX < tClip.left || nPartX >= tClip.right || nPartY < tClip.top || nPartY >= tClip.bottom)
			continue;
		fDrawn = TRUE;
		nPartRight = nPartX + 32;
		nPartTop = nPartY - 32;
		D3DBindTileComp(&pTile->ptCompArray[i]);
		D3DWallPlaceQuad(nPartX, nPartTop, nPartRight, nPartY);
		D3DSetVertexLightRGB(&sgatWallQuad[0], bLight, bAlpha);
		sgatWallQuad[1].dwColor = sgatWallQuad[0].dwColor;
		sgatWallQuad[2].dwColor = sgatWallQuad[0].dwColor;
		sgatWallQuad[3].dwColor = sgatWallQuad[0].dwColor;
		glpDevice->lpVtbl->field_70(glpDevice, 6, 452, sgatWallQuad, 4, 28);
	}
	return fDrawn;
}

static void __fastcall D3DWallGetClip(int nBoundary, BOOL fPerspective, RECT *prClip, int *pnXScrollOffset)
{
	int nOffset;

#line 83
	D2ASSERT(prClip);
	prClip->left = 0;
	prClip->right = gnScreenWidth;
	prClip->top = 0;
	prClip->bottom = gnScreenHeight - 47;
	if (!fPerspective)
	{
		prClip->left = -32;
		prClip->bottom += 32;
		switch (nBoundary)
		{
		case 1:
			prClip->right -= gnScreenWidth / 2;
			break;
		case 2:
			prClip->left = gnScreenWidth / 2 - 32;
			break;
		}
	}
	else
	{
#line 105
		D2ASSERT(pnXScrollOffset);
		nOffset = gnScreenWidth / 4;
		switch (nBoundary)
		{
		case 1:
			*pnXScrollOffset = -nOffset;
			prClip->right -= nOffset;
			prClip->left += nOffset;
			break;
		case 2:
			*pnXScrollOffset = nOffset;
			prClip->right -= nOffset;
			prClip->left += nOffset;
			break;
		}
	}
}

BOOL __fastcall D3DWallDrawFlatPerspective(D2TILE *pTile, int nX, int nY, BYTE bLight, BYTE bAlpha, int nBoundary)
{
	BOOL fDrawn;
	RECT tClip;
	int nShift;
	int nColumn;
	int nRow;
	int nWorldX;
	int nWorldY;
	int nPointX;
	int nPointY;
	int nScreenX;
	int nScreenY;
	int nLine;
	int i;
	int j;

	fDrawn = FALSE;
	nShift = 0;
	D3DWallGetClip(nBoundary, TRUE, &tClip, &nShift);
	nX <<= 13;
	nY <<= 13;
	for (i = 0; i < pTile->nCompCount; i++)
	{
		nColumn = pTile->ptCompArray[i].sOffsetX >> 5;
		nRow = (pTile->ptCompArray[i].sOffsetY + 96) >> 5;
		nWorldY = nRow;
		nWorldX = ((nColumn + nWorldY * 2) << 16) - 229376;
		nWorldY = ((nWorldY + nRow - nColumn) << 16) + 98304;
		D3DPerspectiveProject(nWorldX + nX, nWorldY + nY, 0, &nScreenX, &nScreenY);
		sgatWallGrid[0].flX = (float)nScreenX;
		sgatWallGrid[0].flY = (float)nScreenY;
		D3DPerspectiveProject(nWorldX + nX + 131072, nWorldY + nY + 131072, 0, &nScreenX, &nScreenY);
		sgatWallGrid[12].flX = (float)nScreenX;
		sgatWallGrid[12].flY = (float)nScreenY;
		D3DPerspectiveProject(nWorldX + nX + 196608, nWorldY + nY + 65536, 0, &nScreenX, &nScreenY);
		sgatWallGrid[14].flX = (float)nScreenX;
		sgatWallGrid[14].flY = (float)nScreenY;
		D3DPerspectiveProject(nWorldX + nX + 65536, nWorldY + nY - 65536, 0, &nScreenX, &nScreenY);
		sgatWallGrid[2].flX = (float)nScreenX;
		sgatWallGrid[2].flY = (float)nScreenY;
		if (!D3DWallOnScreen(&sgatWallGrid[0], &tClip) && !D3DWallOnScreen(&sgatWallGrid[12], &tClip) && !D3DWallOnScreen(&sgatWallGrid[14], &tClip) && !D3DWallOnScreen(&sgatWallGrid[2], &tClip))
			continue;
		D3DBindTileComp(&pTile->ptCompArray[i]);
		for (nLine = 0; nLine < 5; nLine++)
		{
			nPointX = nWorldX + nX + nLine * 32768;
			nPointY = nWorldY + nY + nLine * 32768;
			for (j = 0; j < 3; j++, nPointX += 32768, nPointY -= 32768)
			{
				D3DPerspectiveProject(nPointX, nPointY, 0, &nScreenX, &nScreenY);
				sgatWallGrid[nLine * 3 + j].flY = (float)nScreenY;
				sgatWallGrid[nLine * 3 + j].flX = (float)nScreenX + (float)nShift;
				D3DSetVertexLightRGB(&sgatWallGrid[nLine * 3 + j], bLight, bAlpha);
			}
		}
		glpDevice->lpVtbl->field_74(glpDevice, 5, 452, sgatWallGrid, 15, sgawWallStrip, 22, 28);
		fDrawn = TRUE;
	}
	return fDrawn;
}

static inline BOOL D3DWallLoadTile(D2TILE *pTile)
{
	if (D2CMPTileCacheLoadTile(pTile, 1, 0))
		return TRUE;
	return FALSE;
}

BOOL __fastcall D3DDrawWallLight(D2TILE *pTile, int nX, int nY, BYTE bLight, int nBoundary)
{
	BYTE bAlpha;
	BOOL fDrawn;

	fDrawn = FALSE;
	if (!(!D2CMPTileCacheLoadTile(pTile, 1, 0)))
	{
		bAlpha = 255;
		D3DSetBlendMode(1);
		if (D3DGetDrawCtxFlag())
		{
			D3DSetAlphaMode(4);
			bAlpha = 192;
		} else
			D3DSetAlphaMode(1);
		D3DSetFilterMode(1);
		if (D3DGetPerspective())
			fDrawn = D3DWallDrawFlatPerspective(pTile, nX, nY, bLight, bAlpha, nBoundary);
		else
			fDrawn = D3DWallDrawFlat(pTile, nX, nY, bLight, bAlpha, nBoundary); }
	return fDrawn;
}

static inline BOOL D3DWallDrawLit(D2TILE *pTile, int nX, int nY, const DWORD *pdwLight, BYTE bAlpha, int nBoundary)
{
	BOOL fDrawn;
	DWORD dwLeft;
	DWORD dwRight;
	RECT tClip;
	int nPartX;
	int nPartY;
	int nPartRight;
	int nPartTop;
	int i;

	fDrawn = FALSE;
	D3DWallGetClip(nBoundary, FALSE, &tClip, NULL);
	nY += 32;
	for (i = 0; i < pTile->nCompCount; i++)
	{
		nPartX = pTile->ptCompArray[i].sOffsetX + nX;
		nPartY = pTile->ptCompArray[i].sOffsetY + nY;
		if (nPartX < tClip.left || nPartX >= tClip.right || nPartY < tClip.top || nPartY >= tClip.bottom)
			continue;
		dwLeft = pdwLight[pTile->ptCompArray[i].sOffsetX >> 5];
		dwRight = pdwLight[(pTile->ptCompArray[i].sOffsetX >> 5) + 1];
		nPartRight = nPartX + 32;
		nPartTop = nPartY - 32;
		fDrawn = TRUE;
		D3DBindTileComp(&pTile->ptCompArray[i]);
		D3DWallPlaceQuad(nPartX, nPartTop, nPartRight, nPartY);
		D3DSetVertexLight(&sgatWallQuad[0], dwLeft, bAlpha);
		D3DSetVertexLight(&sgatWallQuad[1], dwLeft, bAlpha);
		D3DSetVertexLight(&sgatWallQuad[2], dwRight, bAlpha);
		D3DSetVertexLight(&sgatWallQuad[3], dwRight, bAlpha);
		glpDevice->lpVtbl->field_70(glpDevice, 6, 452, sgatWallQuad, 4, 28);
	}
	return fDrawn;
}

static BOOL __fastcall D3DWallDrawLitPerspective(D2TILE *pTile, int nX, int nY, const DWORD *pdwLight, BYTE bAlpha, int nBoundary);

BOOL __fastcall D3DDrawWallLit(D2TILE *pTile, int nX, int nY, const DWORD *pdwLight, int nBoundary, BYTE bAlpha)
{
	BOOL fDrawn;

	fDrawn = FALSE;
	if (D3DWallLoadTile(pTile))
	{
		D3DSetBlendMode(1);
		if (bAlpha == 255) D3DSetAlphaMode(1); else D3DSetAlphaMode(4);
		D3DSetFilterMode(1);
		if (D3DGetPerspective())
			fDrawn = D3DWallDrawLitPerspective(pTile, nX, nY, pdwLight, bAlpha, nBoundary);
		else
			fDrawn = D3DWallDrawLit(pTile, nX, nY, pdwLight, bAlpha, nBoundary);
	}
	return fDrawn;
}

extern int PLACEHOLDER_WallCounterPad00; extern int PLACEHOLDER_WallCounterPad01; extern int PLACEHOLDER_WallCounterPad02; extern int PLACEHOLDER_WallCounterPad03; extern int PLACEHOLDER_WallCounterPad04; extern int PLACEHOLDER_WallCounterPad05; extern int PLACEHOLDER_WallCounterPad06; extern int PLACEHOLDER_WallCounterPad07; extern int PLACEHOLDER_WallCounterPad08; extern int PLACEHOLDER_WallCounterPad09; extern int PLACEHOLDER_WallCounterPad10; extern int PLACEHOLDER_WallCounterPad11; extern int PLACEHOLDER_WallCounterPad12; extern int PLACEHOLDER_WallCounterPad13; extern int PLACEHOLDER_WallCounterPad14; extern int PLACEHOLDER_WallCounterPad15; extern int PLACEHOLDER_WallCounterPad16; extern int PLACEHOLDER_WallCounterPad17; extern int PLACEHOLDER_WallCounterPad18; extern int PLACEHOLDER_WallCounterPad19; extern int PLACEHOLDER_WallCounterPad20; extern int PLACEHOLDER_WallCounterPad21; extern int PLACEHOLDER_WallCounterPad22; extern int PLACEHOLDER_WallCounterPad23; extern int PLACEHOLDER_WallCounterPad24; extern int PLACEHOLDER_WallCounterPad25; extern int PLACEHOLDER_WallCounterPad26; extern int PLACEHOLDER_WallCounterPad27; extern int PLACEHOLDER_WallCounterPad28; extern int PLACEHOLDER_WallCounterPad29; extern int PLACEHOLDER_WallCounterPad30; extern int PLACEHOLDER_WallCounterPad31; extern int PLACEHOLDER_WallCounterPad32; extern int PLACEHOLDER_WallCounterPad33;

static BOOL __fastcall D3DWallDrawLitPerspective(D2TILE *pTile, int nX, int nY, const DWORD *pdwLight, BYTE bAlpha, int nBoundary)
{
	DWORD adwColor[3];
	DWORD dwLeft;
	DWORD dwRight;
	BOOL fDrawn;
	int nType;
	int nOffsetX;
	RECT tClip;
	int nShift;
	D2TILECOMP *ptComp;
	int nPartY;
	const D3DWALLCORNER *ptLeft;
	const D3DWALLCORNER *ptRight;
	int nLeftX;
	int nLeftY;
	int nLeftZ;
	int nRightX;
	int nRightY;
	int nRightZ;
	int nMidX;
	int nMidY;
	int nMidZ;
	int nScreenX;
	int nScreenY;
	int nStep;
	int nDrop;
	int i;
	int j;

	fDrawn = FALSE;
	nShift = 0;
	D3DWallGetClip(nBoundary, TRUE, &tClip, &nShift);
	nX <<= 13;
	nY <<= 13;
	nType = pTile->nType;
#line 531
	D2ASSERT(nType >= 0 && nType <NUMBER_OF_SUPPORTED_TILE_TYPES);
	for (i = 0; i < pTile->nCompCount; i++)
	{
		nOffsetX = pTile->ptCompArray[i].sOffsetX >> 5;
		ptComp = &pTile->ptCompArray[i];
		nPartY = ptComp->sOffsetY;
#line 539
		D2ASSERT(nOffsetX >= 0 && nOffsetX < 5);
		ptLeft = &sgatWallCorner[nType][nOffsetX];
		ptRight = &sgatWallCorner[nType][nOffsetX + 1];
		nLeftX = ptLeft->nX + nX;
		nLeftY = ptLeft->nY + nY;
		nLeftZ = ptLeft->nHeight - nPartY;
		nRightX = ptRight->nX + nX;
		nRightY = ptRight->nY + nY;
		nRightZ = ptRight->nHeight - nPartY;
		D3DPerspectiveProject(nLeftX, nLeftY, nLeftZ, &nScreenX, &nScreenY);
		sgatWallGrid[0].flX = (float)nScreenX;
		sgatWallGrid[0].flY = (float)nScreenY;
		D3DPerspectiveProject(nLeftX, nLeftY, nLeftZ - 32, &nScreenX, &nScreenY);
		sgatWallGrid[12].flX = (float)nScreenX;
		sgatWallGrid[12].flY = (float)nScreenY;
		D3DPerspectiveProject(nRightX, nRightY, nRightZ - 32, &nScreenX, &nScreenY);
		sgatWallGrid[14].flX = (float)nScreenX;
		sgatWallGrid[14].flY = (float)nScreenY;
		D3DPerspectiveProject(nRightX, nRightY, nRightZ, &nScreenX, &nScreenY);
		sgatWallGrid[2].flX = (float)nScreenX;
		sgatWallGrid[2].flY = (float)nScreenY;
		if (!D3DWallOnScreen(&sgatWallGrid[0], &tClip) && !D3DWallOnScreen(&sgatWallGrid[12], &tClip) && !D3DWallOnScreen(&sgatWallGrid[14], &tClip) && !D3DWallOnScreen(&sgatWallGrid[2], &tClip))
			continue;
		nMidY = (nRightY + nLeftY) >> 1;
		nMidZ = (nLeftZ + nRightZ) >> 1;
		nMidX = (nRightX + nLeftX) >> 1;
		adwColor[0] = pdwLight[nOffsetX];
		adwColor[2] = pdwLight[nOffsetX + 1];
		dwLeft = adwColor[0];
		dwRight = adwColor[2];
		adwColor[1] = (BYTE)(((BYTE)(dwRight >> 24) + (BYTE)(dwLeft >> 24)) >> 1);
		adwColor[1] = (adwColor[1] << 8) + (BYTE)(((BYTE)(dwRight >> 16) + (BYTE)(dwLeft >> 16)) >> 1);
		adwColor[1] = (adwColor[1] << 8) + (BYTE)(((BYTE)(dwRight >> 8) + (BYTE)(dwLeft >> 8)) >> 1);
		adwColor[1] = (adwColor[1] << 8) + (BYTE)(((BYTE)dwRight + (BYTE)dwLeft) >> 1);
		D3DBindTileComp(&pTile->ptCompArray[i]);
		for (nStep = 0; nStep < 5; nStep++)
		{
			nDrop = nStep << 3;
			if (nStep != 0 && nStep != 4)
			{
				D3DPerspectiveProject(nLeftX, nLeftY, nLeftZ - nDrop, &nScreenX, &nScreenY);
				sgatWallGrid[nStep * 3].flX = (float)nScreenX;
				sgatWallGrid[nStep * 3].flY = (float)nScreenY;
				D3DPerspectiveProject(nRightX, nRightY, nRightZ - nDrop, &nScreenX, &nScreenY);
				sgatWallGrid[nStep * 3 + 2].flX = (float)nScreenX;
				sgatWallGrid[nStep * 3 + 2].flY = (float)nScreenY;
			}
			D3DPerspectiveProject(nMidX, nMidY, nMidZ - nDrop, &nScreenX, &nScreenY);
			sgatWallGrid[nStep * 3 + 1].flX = (float)nScreenX;
			sgatWallGrid[nStep * 3 + 1].flY = (float)nScreenY;
			for (j = 0; j < 3; j++)
			{
				sgatWallGrid[nStep * 3 + j].flX = (float)nShift + sgatWallGrid[nStep * 3 + j].flX;
				D3DSetVertexLight(&sgatWallGrid[nStep * 3 + j], adwColor[j], bAlpha);
			}
		}
		glpDevice->lpVtbl->field_74(glpDevice, 5, 452, sgatWallGrid, 15, sgawWallStrip, 22, 28);
		fDrawn = TRUE;
	}
	return fDrawn;
}

BOOL __fastcall D3DDrawWallOpaque(D2TILE *pTile, int nX, int nY, const DWORD *pdwLight, int nBoundary)
{
	BOOL fDrawn;

	fDrawn = FALSE;
	if (D3DWallLoadTile(pTile))
	{
		D3DSetBlendMode(1);
		D3DSetAlphaMode(1);
		D3DSetFilterMode(1);
		if (D3DGetPerspective())
			fDrawn = D3DWallDrawLitPerspective(pTile, nX, nY, pdwLight, 255, nBoundary);
		else
			fDrawn = D3DWallDrawLit(pTile, nX, nY, pdwLight, 255, nBoundary);
	}
	return fDrawn;
}
