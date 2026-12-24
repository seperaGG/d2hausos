#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Draw\\dFloor.cpp"
#include "D2Client.h"
#define D2UNITINFO		D2CMPUNITINFO_
#define D2CELCONTEXT	D2CMPCELCONTEXT_
#include "D2Cmp.h"
#undef D2UNITINFO
#undef D2CELCONTEXT
#include "D2Macros.h"

struct TILEVERTEX107
{
	BYTE bLight;
	BYTE bRed;
	BYTE bGreen;
	BYTE bBlue;
	int nScreenX;
	int nScreenY;
};

class CFloorDraw
{
public:
	CFloorDraw(void);
	~CFloorDraw(void);
	void DrawRooms(CLIENTVIEW *hView);

private:
	void DrawTile(DRLGTILE *ptTile, BOOL fFilter, int nX, int nY, int nTileX, int nTileY);
	void DrawEdgeTile(int nTileX, int nTileY);
	void DrawEdgeTiles(int nTileX, int nTileY, int nStepX, int nStepY);

	DWORD fFlat;
	DWORD fPerspective;
	BOOL fSplash;
	BOOL fBubble;
	int nRain;
	DWORD dwSplashFrame;
	DWORD dwBubbleFrame;
	D2SEED *ptSeed;
	int nSplit;
	CLIENTVIEW *hView;
	BOOL fEdges;
	int nMinX;
	int nMaxX;
	int nMinY;
	int nMaxY;
	int nOffsetX;
	int nOffsetY;
};

static CFloorDraw sgtFloorDraw;

static void __fastcall DFloorSetCornerLight(TILEVERTEX107 *ptVertex, int nTileX, int nTileY, DWORD dwHeight);
static void __fastcall DFloorSetCorners(TILEVERTEX107 *ptVertex, int nX, int nY, int nTileX, int nTileY, DWORD dwHeight, int nSplit, DWORD fFlat);
static void __fastcall DFloorSetCornersPerspective(TILEVERTEX107 *ptVertex, int nTileX, int nTileY, DWORD dwHeight, int nSplit, DWORD fFlat);

void __fastcall DFloorResetEnvFrames(void)
{
}

CFloorDraw::CFloorDraw(void)
{
	dwSplashFrame = 0;
	dwBubbleFrame = 0;
}

CFloorDraw::~CFloorDraw(void)
{
}

void __fastcall DFloorDrawRooms(DWORD dwView)
{
	sgtFloorDraw.DrawRooms((CLIENTVIEW *)dwView);
}

static __inline BOOL DFloorTestPointInRect(RECT *ptRect, int nX, int nY)
{
#line 119
	D2ASSERT(ptRect);
	return nX >= ptRect->left && nX < ptRect->right && nY >= ptRect->top && nY < ptRect->bottom;
}

static __inline void DFloorFillLight(TILEVERTEX107 *ptVertex)
{
	int i, j;

	for (j = 8; j; j--)
	{
		for (i = 8; i; i--)
		{
			ptVertex->bLight = 255;
			ptVertex->bRed = 255;
			ptVertex->bBlue = 255;
			ptVertex->bGreen = 255;
			ptVertex++;
		}
	}
}

static __inline void DFloorFillCorners(TILEVERTEX107 *ptVertex, int nX, int nY, int nSplit, DWORD fFlat)
{
	int i, j;

	switch (nSplit)
	{
	case 1:
		nX -= gnScreenWidth / 4;
		break;
	case 2:
		nX += gnScreenWidth / 4;
		break;
	}
	for (j = 0; j < 6; j++)
	{
		for (i = 0; i < 6; i++)
		{
			if (!fFlat || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
			{
				ptVertex->bLight = 255;
				ptVertex->bRed = 255;
				ptVertex->bBlue = 255;
				ptVertex->bGreen = 255;
				ptVertex->nScreenX = ((i - j) << 4) + nX;
				ptVertex->nScreenY = nY + (i + j) * 8;
			}
			ptVertex++;
		}
	}
}

static __inline void DFloorFillCornersPerspective(TILEVERTEX107 *ptVertex, int nTileX, int nTileY, int nSplit, DWORD fFlat)
{
	int nAdd;
	int nSubY;
	int i, j;

	nAdd = 0;
	switch (nSplit)
	{
	case 1:
		nAdd = -(gnScreenWidth / 4);
		break;
	case 2:
		nAdd = gnScreenWidth / 4;
		break;
	}
	for (j = 0; j < 6; j++)
	{
		nSubY = j + nTileY;
		for (i = 0; i < 6; i++)
		{
			if (!fFlat || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
			{
				D2GfxScaleProjectPoint((i + nTileX) << 16, nSubY << 16, 0, &ptVertex->nScreenX, &ptVertex->nScreenY);
				ptVertex->nScreenX += nAdd;
				ptVertex->bLight = 255;
				ptVertex->bRed = 255;
				ptVertex->bBlue = 255;
				ptVertex->bGreen = 255;
			}
			ptVertex++;
		}
	}
}

void CFloorDraw::DrawTile(DRLGTILE *ptTile, BOOL fFilter, int nX, int nY, int nTileX, int nTileY)
{
	TILEVERTEX107 atVertex8[64];
	TILEVERTEX107 atVertex6[36];
	D2TILE *ptLibTile;
	int nDraw;

	if (ptTile->dwFlags & 1032)
		return;
	if (!DFloorTestPointInRect(&hView->tRect2New, nX, nY))
		return;
	ptLibTile = (D2TILE *)ptTile->pTile;
	if (ptLibTile->dwOrientation)
		return;
	if (ClientDisplayGetType() < 4)
	{
		if (ptLibTile->wFlags & 256)
			DFloorFillLight(atVertex8);
		else
			DFloorSetCornerLight(atVertex8, nTileX, nTileY, 0);
		D2GfxScaleDrawTile(ptTile->pTile, atVertex8, nX, nY, nTileX, nTileY, 255, nSplit, fFilter);
	}
	else
	{
		if (fPerspective)
		{
			if (ptLibTile->wFlags & 256)
				DFloorFillCornersPerspective(atVertex6, nTileX, nTileY, nSplit, fFlat);
			else
				DFloorSetCornersPerspective(atVertex6, nTileX, nTileY, 0, nSplit, fFlat);
		}
		else
		{
			if (ptLibTile->wFlags & 256)
				DFloorFillCorners(atVertex6, nX, nY, nSplit, fFlat);
			else
				DFloorSetCorners(atVertex6, nX, nY, nTileX, nTileY, 0, nSplit, fFlat);
		}
		D2GfxScaleDrawTile(ptTile->pTile, atVertex6, nX, nY, nTileX, nTileY, 255, nSplit, fFilter);
	}
	if (ptLibTile->wFlags & 2)
	{
		int nPosX, nPosY;

		nDraw = (int)SeedRand(ptSeed, 1000);
		nPosX = nTileX << 16;
		nPosY = nTileY << 16;
		if (fSplash && nDraw < nRain)
			EnvAddSplash(nX, nY, nPosX, nPosY);
		if (fBubble && nDraw < 100)
			EnvAddBubble(nX, nY, nPosX, nPosY);
	}
	ptTile->dwFlags |= 131072;
	if (fEdges)
	{
		if (nTileX < nMinX)
			nMinX = nTileX;
		if (nTileX > nMaxX)
			nMaxX = nTileX;
		if (nTileY < nMinY)
			nMinY = nTileY;
		if (nTileY > nMaxY)
			nMaxY = nTileY;
	}
}

void CFloorDraw::DrawEdgeTile(int nTileX, int nTileY)
{
	DRLGTILE *ptTile;
	int nX, nY;

	nX = nTileX;
	nY = nTileY + 5;
	DungeonCalcSubtileToScreen(&nX, &nY);
	nY += 40;
#line 224
	D2ASSERT(ghAct);
	nX += nOffsetX;
	nY += nOffsetY;
	ptTile = (DRLGTILE *)DungeonActGetTile(ghAct);
	if (ptTile)
		DrawTile(ptTile, TRUE, nX, nY, nTileX, nTileY);
}

__inline void CFloorDraw::DrawEdgeTiles(int nTileX, int nTileY, int nStepX, int nStepY)
{
	DrawEdgeTile(nTileX, nTileY);
	DrawEdgeTile(nTileX + nStepX, nTileY + nStepY);
	DrawEdgeTile(nTileX + nStepX * 2, nTileY + nStepY * 2);
}

static __inline BOOL DFloorTestEdges(int nSplit)
{
	LEVELDATAREC *ptLvlData;
	DWORD hRoom;

	hRoom = UnitGetControlRoom();
	if (hRoom)
	{
		ptLvlData = (LEVELDATAREC *)LvlTblsGetLevelData(D2CommonDungeonRoomGetLevelId(hRoom));
		if (ptLvlData->DrawEdges && nSplit == 0 && D2GfxGetResolution() == 2)
			return TRUE;
	}
	return FALSE;
}

void CFloorDraw::DrawRooms(CLIENTVIEW *hNewView)
{
	GAMERECT atCoords[2];
	UNIT *ptPlayer;
	LEVELDATAREC *ptLvlData;
	GAMEROOM **pptNear;
	DRLGTILE *ptTile;
	DWORD hRoom;
	DWORD dwFrame;
	DWORD dwPass;
	BOOL fNoFilter;
	BOOL fFilter;
	int nNear, nTiles;
	int nRoom;
	int nLow, nHigh;
	int nPlayerX, nPlayerY;
	int nTileX, nTileY;

	fFlat = D2GfxGetFlatLighting();
	fPerspective = D2GfxGetPerspective();
	dwFrame = GameGetFrame();
	fSplash = FALSE;
	fBubble = FALSE;
	nRain = (int)(EnvGetRainStrength() * 1000.0f);
	nSplit = ScrollGetSplit();
	hView = hNewView;
	fEdges = DFloorTestEdges(nSplit);
	nMinX = 2147483647;
	nMaxX = -2147483647 - 1;
	nMinY = 2147483647;
	nMaxY = -2147483647 - 1;
	nOffsetX = 80 - hView->nX;
	nOffsetY = -80 - hView->nY;
	if (dwFrame > dwSplashFrame + 3)
	{
		dwSplashFrame = dwFrame;
		if (nRain)
			fSplash = TRUE;
	}
	if (EnvTestLevelHasBubbles() && dwFrame > dwBubbleFrame + 25)
	{
		dwBubbleFrame = dwFrame;
		fBubble = TRUE;
	}
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
	{
#line 287
		D2ASSERT(0);
	}
	ptSeed = (D2SEED *)&ptPlayer->tSeed;
	hRoom = UnitGetControlRoom();
	if (!hRoom)
		return;
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &nNear);
	ptLvlData = (LEVELDATAREC *)LvlTblsGetLevelData(D2CommonDungeonRoomGetLevelId(hRoom));
#line 305
	D2ASSERT(ptLvlData);
	fNoFilter = ptLvlData->FloorFilter == 0;
	for (nRoom = 0; nRoom < nNear; nRoom++)
	{
		D2CommonDungeonRoomCopyRects(pptNear[nRoom], atCoords);
		for (dwPass = 1; dwPass < 3; dwPass++)
		{
			fFilter = !fNoFilter && dwPass == 1;
			ptTile = (DRLGTILE *)D2CommonDungeonRoomGetSecondTileArray(pptNear[nRoom], &nTiles);
			while (nTiles)
			{
				if (((ptTile->dwFlags >> 14) & 7) == dwPass)
					DrawTile(ptTile, fFilter, ptTile->nScreenX + nOffsetX, ptTile->nScreenY + nOffsetY, atCoords[0].nX + ptTile->nX * 5, atCoords[0].nY + ptTile->nY * 5);
				nTiles--;
				ptTile++;
			}
		}
	}
	if (!fEdges)
		return;
	nLow = fPerspective ? 33 : 30;
	nHigh = fPerspective ? 23 : 25;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	nPlayerX = (int)D2CommonUnitGetX(ptPlayer);
	nPlayerY = (int)D2CommonUnitGetY(ptPlayer);
	if (nPlayerX - nMinX < nLow)
	{
		nTileX = (nMinX - 5) / 5 * 5;
		DrawEdgeTiles(nTileX, nPlayerY / 5 * 5, 0, -5);
	}
	if (nMaxX - nPlayerX < nHigh)
	{
		nTileX = (nMaxX + 5) / 5 * 5;
		DrawEdgeTiles(nTileX, nPlayerY / 5 * 5, 0, 5);
	}
	if (nPlayerY - nMinY < nLow)
	{
		nTileX = nPlayerX / 5 * 5;
		DrawEdgeTiles(nTileX, (nMinY - 5) / 5 * 5, -5, 0);
	}
	if (nMaxY - nPlayerY < nHigh)
	{
		nTileX = nPlayerX / 5 * 5;
		DrawEdgeTiles(nTileX, (nMaxY + 5) / 5 * 5, 5, 0);
	}
}

void __fastcall DFloorDrawTilesAbove(DWORD dwView)
{
	CLIENTVIEW *hView = (CLIENTVIEW *)dwView;
	TILEVERTEX107 atVertex8[64];
	TILEVERTEX107 atVertex6[36];
	VIEWCELL *ptCell;
	VIEWNODE *ptNode;
	DRLGTILE *ptTile;
	D2TILE *ptLibTile;
	DWORD dwTick, fPerspective, fFlat, dwPass, dwBits, dwFlags;
	int nKind, nOffsetX, nOffsetY, nSplit;
	int nCells, nLeft, nX, nY, nTileX, nTileY;

	dwTick = GetTickCount();
	nKind = ClientDisplayGetType();
	fPerspective = D2GfxGetPerspective();
	fFlat = D2GfxGetFlatLighting();
	nOffsetX = 80 - hView->nX;
	nOffsetY = -80 - hView->nY;
	nCells = hView->tFrame.dwSquareSide * hView->tFrame.dwSquareSide;
	nSplit = ScrollGetSplit();
	for (dwPass = 1; dwPass <= 4; dwPass++)
	{
		ptCell = hView->tFrame.pSquares;
		dwBits = dwPass << 14;
		for (nLeft = nCells; nLeft--; ptCell++)
		{
			for (ptNode = ptCell->ptAboveFloorNodes; ptNode; ptNode = ptNode->ptNext)
			{
				dwFlags = ((DRLGTILE *)ptNode->pTileOrUnit)->dwFlags;
				ptTile = (DRLGTILE *)ptNode->pTileOrUnit;
				if ((dwFlags & dwBits) != dwBits)
					continue;
				if (ptTile->dwFadeFlags & 2)
				{
					if (nKind >= 4)
					{
						if (dwTick >= ptTile->dwFadeEndTick)
						{
							ptTile->dwFadeFlags &= ~2;
							ptTile->bAlpha = ptTile->bFadeToAlpha;
						}
						else
							ptTile->bAlpha = (BYTE)((int)(ptTile->bFadeToAlpha - ptTile->bFadeFromAlpha) * (int)(dwTick - ptTile->dwFadeEndTick + 500) / 500 + ptTile->bFadeFromAlpha);
					}
					else
					{
						ptTile->dwFadeFlags &= ~2;
						ptTile->bAlpha = ptTile->bFadeToAlpha;
					}
					if (!ptTile->bAlpha)
						dwFlags |= 1024;
					else
						dwFlags &= ~1024;
					ptTile->dwFlags = dwFlags;
				}
				if (ptTile->dwFlags & 1032)
					continue;
				ptLibTile = (D2TILE *)ptTile->pTile;
				nX = ptTile->nScreenX + nOffsetX;
				nY = ptTile->nScreenY - ptLibTile->wYOffset + nOffsetY;
				if (!DFloorTestPointInRect(&hView->tRect2New, nX, nY))
					continue;
				nTileX = ptNode->nX >> 3;
				nTileY = ptNode->nY >> 3;
				if (ClientDisplayGetType() < 4)
				{
					DFloorSetCornerLight(atVertex8, nTileX, nTileY, ptLibTile->wYOffset);
					D2GfxScaleDrawTile(ptTile->pTile, atVertex8, nX, nY, nTileX, nTileY, ptTile->bAlpha, nSplit, 0);
				}
				else
				{
					if (fPerspective)
						DFloorSetCornersPerspective(atVertex6, nTileX, nTileY, ptLibTile->wYOffset, nSplit, fFlat);
					else
						DFloorSetCorners(atVertex6, nX, nY, nTileX, nTileY, ptLibTile->wYOffset, nSplit, fFlat);
					D2GfxScaleDrawTile(ptTile->pTile, atVertex6, nX, nY, nTileX, nTileY, ptTile->bAlpha, nSplit, 0);
				}
				ptTile->dwFlags |= 131072;
			}
		}
	}
}

static void __fastcall DFloorSetCornerLight(TILEVERTEX107 *ptVertex, int nTileX, int nTileY, DWORD dwHeight)
{
	int i, j;

	if (dwHeight)
	{
		BYTE bLight;
		BYTE bRed, bGreen, bBlue;

		bLight = (BYTE)EnvGetIntensity(ghAct);
		EnvGetColor(ghAct, &bRed, &bGreen, &bBlue);
		for (j = 8; j; j--)
		{
			for (i = 8; i; i--)
			{
				ptVertex->bLight = bLight;
				ptVertex->bRed = bRed;
				ptVertex->bBlue = bBlue;
				ptVertex->bGreen = bGreen;
				ptVertex++;
			}
		}
	}
	else
	{
		for (j = -1; j < 7; j++)
		{
			for (i = -1; i < 7; i++)
			{
				DLightMapGetLightAt((nTileX + i) * 8, (nTileY + j) * 8, &ptVertex->bLight, &ptVertex->bRed, &ptVertex->bGreen, &ptVertex->bBlue);
				ptVertex++;
			}
		}
	}
}

static void __fastcall DFloorSetCorners(TILEVERTEX107 *ptVertex, int nX, int nY, int nTileX, int nTileY, DWORD dwHeight, int nSplit, DWORD fFlat)
{
	BYTE bAct;
	BYTE bRed, bGreen, bBlue;
	int i, j;

	bAct = (BYTE)EnvGetIntensity(ghAct);
	switch (nSplit)
	{
	case 1:
		nX -= gnScreenWidth / 4;
		break;
	case 2:
		nX += gnScreenWidth / 4;
		break;
	}
	EnvGetColor(ghAct, &bRed, &bGreen, &bBlue);
	for (j = 0; j < 6; j++)
	{
		for (i = 0; i < 6; i++)
		{
			if (!fFlat || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
			{
				ptVertex->nScreenX = ((i - j) << 4) + nX;
				ptVertex->nScreenY = nY + (i + j) * 8;
				if (dwHeight)
				{
					ptVertex->bLight = bAct;
					ptVertex->bRed = bRed;
					ptVertex->bBlue = bBlue;
					ptVertex->bGreen = bGreen;
				}
				else
					DLightMapGetLightAt((i + nTileX) << 3, (nTileY + j) * 8, &ptVertex->bLight, &ptVertex->bRed, &ptVertex->bGreen, &ptVertex->bBlue);
			}
			ptVertex++;
		}
	}
}

static void __fastcall DFloorSetCornersPerspective(TILEVERTEX107 *ptVertex, int nTileX, int nTileY, DWORD dwHeight, int nSplit, DWORD fFlat)
{
	BYTE bAct;
	BYTE bRed, bGreen, bBlue;
	int nAdd;
	int nSubX, nSubY;
	int i, j;

	bAct = (BYTE)EnvGetIntensity(ghAct);
	nAdd = 0;
	switch (nSplit)
	{
	case 1:
		nAdd = -(gnScreenWidth / 4);
		break;
	case 2:
		nAdd = gnScreenWidth / 4;
		break;
	}
	EnvGetColor(ghAct, &bRed, &bGreen, &bBlue);
	if (dwHeight)
	{
		for (j = 0; j < 6; j++)
		{
			nSubY = j + nTileY;
			for (i = 0; i < 6; i++)
			{
				if (!fFlat || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
				{
					D2GfxScaleProjectPoint((i + nTileX) << 16, nSubY << 16, dwHeight, &ptVertex->nScreenX, &ptVertex->nScreenY);
					ptVertex->nScreenX += nAdd;
					ptVertex->bLight = bAct;
					ptVertex->bRed = bRed;
					ptVertex->bBlue = bBlue;
					ptVertex->bGreen = bGreen;
				}
				ptVertex++;
			}
		}
	}
	else
	{
		for (j = 0; j < 6; j++)
		{
			nSubY = j + nTileY;
			for (i = 0; i < 6; i++)
			{
				if (!fFlat || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
				{
					nSubX = i + nTileX;
					D2GfxScaleProjectPoint(nSubX << 16, nSubY << 16, 0, &ptVertex->nScreenX, &ptVertex->nScreenY);
					ptVertex->nScreenX += nAdd;
					DLightMapGetLightAt(nSubX << 3, nSubY << 3, &ptVertex->bLight, &ptVertex->bRed, &ptVertex->bGreen, &ptVertex->bBlue);
				}
				ptVertex++;
			}
		}
	}
}
