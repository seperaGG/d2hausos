#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\Draw\\dFloor.cpp"
#include "D2Client.h"
#define D2UNITINFO		D2CMPUNITINFO_
#define D2CELCONTEXT	D2CMPCELCONTEXT_
#include "D2Cmp.h"
#undef D2UNITINFO
#undef D2CELCONTEXT
#include "D2Macros.h"

TILEVERTEX sgatFloorVertex8[64];
TILEVERTEX sgatFloorVertex6[36] = {0};
DWORD sgdwSplashFrame = 0;
DWORD sgdwBubbleFrame = 0;

static void __fastcall DFloorSetCornerLight(TILEVERTEX *ptVertex, int nTileX, int nTileY, DWORD dwHeight);
static void __fastcall DFloorSetCorners(TILEVERTEX *ptVertex, int nX, int nY, int nTileX, int nTileY, DWORD dwHeight, int nSplit, DWORD fFlat);
static void __fastcall DFloorSetCornersPerspective(TILEVERTEX *ptVertex, int nTileX, int nTileY, DWORD dwHeight, int nSplit, DWORD fFlat);

typedef long double FLOORX87;

void __fastcall DFloorResetEnvFrames(void)
{
	sgdwSplashFrame = 0;
	sgdwBubbleFrame = 0;
}

static __inline BOOL DFloorTestPointInRect(RECT *ptRect, int nX, int nY)
{
#line 68
	D2ASSERT(ptRect);
	return nX >= ptRect->left && nX < ptRect->right && nY >= ptRect->top && nY < ptRect->bottom;
}

void __fastcall DFloorDrawRooms(DWORD dwView)
{
	CLIENTVIEW *hView = (CLIENTVIEW *)dwView;
	GAMERECT atCoords[2];
	UNIT *ptPlayer;
	D2SEED *ptSeed;
	GAMEROOM **pptNear;
	DRLGTILE *ptTile;
	D2TILE *ptLibTile;
	TILEVERTEX *ptVertex;
	DWORD hRoom;
	DWORD dwFrame;
	DWORD fFlat;
	DWORD fPerspective;
	DWORD dwPass;
	BOOL fSplash, fBubble;
	int nRain;
	int nNear, nTiles;
	int nOffsetX, nOffsetY;
	int nSplit;
	int nX, nY;
	int nTileX, nTileY;
	int nDraw;
	int nRoom;
	int i, j;

	fFlat = D2GfxGetFlatLighting();
	fPerspective = D2GfxGetPerspective();
	dwFrame = GameGetFrameNumber();
	fSplash = FALSE;
	fBubble = FALSE;
	nRain = (int)(EnvGetRainStrength() * 1000.0f);
	if (dwFrame > sgdwSplashFrame + 3)
	{
		sgdwSplashFrame = dwFrame;
		if (nRain)
			fSplash = TRUE;
	}
	if (EnvTestLevelHasBubbles() && dwFrame > sgdwBubbleFrame + 25)
	{
		sgdwBubbleFrame = dwFrame;
		fBubble = TRUE;
	}
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
	{
#line 107
		D2ASSERT(0);
	}
	ptSeed = (D2SEED *)&ptPlayer->tSeed;
	nOffsetX = 80 - hView->nX;
	nOffsetY = -80 - hView->nY;
	hRoom = UnitGetControlRoom();
	if (!hRoom)
		return;
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &nNear);
	nSplit = ScrollGetSplit();
	for (nRoom = 0; nRoom < nNear; nRoom++)
	{
		D2CommonDungeonRoomCopyRects(pptNear[nRoom], atCoords);
		for (dwPass = 1; dwPass < 3; dwPass++)
		{
			ptTile = (DRLGTILE *)D2CommonDungeonRoomGetSecondTileArray(pptNear[nRoom], &nTiles);
			while (nTiles)
			{
				if (((ptTile->dwFlags >> 14) & 7) != dwPass || (ptTile->dwFlags & 1032))
					goto next;
				nX = ptTile->nScreenX + nOffsetX;
				nY = ptTile->nScreenY + nOffsetY;
				if (!DFloorTestPointInRect(&hView->tRect2New, nX, nY))
					goto next;
				ptLibTile = (D2TILE *)ptTile->pTile;
				nTileX = atCoords[0].nX + ptTile->nX * 5;
				nTileY = atCoords[0].nY + ptTile->nY * 5;
				if (ClientDisplayGetType() < 4)
				{
					if (ptLibTile->wFlags & 256)
					{
						ptVertex = sgatFloorVertex8;
						for (j = 8; j; j--)
						{
							for (i = 8; i; i--)
							{
								ptVertex->nLight = 255;
								ptVertex->bRed = 255;
								ptVertex->bBlue = 255;
								ptVertex->bGreen = 255;
								ptVertex++;
							}
						}
					}
					else
						DFloorSetCornerLight(sgatFloorVertex8, nTileX, nTileY, 0);
					D2GfxScaleDrawTile(ptTile->pTile, sgatFloorVertex8, nX, nY, nTileX, nTileY, 255, nSplit, dwPass);
				}
				else
				{
					if (fPerspective)
					{
						if (ptLibTile->wFlags & 256)
						{
							int nAdd;

							ptVertex = sgatFloorVertex6;
							nAdd = 0;
							if (nSplit == -160)
								nAdd = nSplit;
							else if (nSplit == 160)
								nAdd = nSplit;
							for (j = 0; j < 6; j++)
							{
								const int nRowY = j + nTileY;

								for (i = 0; i < 6; i++)
								{
									if ((!fFlat || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5)))
									{
										D2GfxScaleProjectPoint((i + nTileX) << 16, nRowY << 16, 0, &ptVertex->nScreenX, &ptVertex->nScreenY);
										ptVertex->nLight = 255;
										ptVertex->bRed = 255;
										ptVertex->bBlue = 255;
										ptVertex->nScreenX += nAdd;
										ptVertex->bGreen = 255;
									}
									ptVertex++;
								}
							}
						}
						else
							DFloorSetCornersPerspective(sgatFloorVertex6, nTileX, nTileY, 0, nSplit, fFlat);
					}
					else
					{
						if (ptLibTile->wFlags & 256)
						{
							int nAdd;

							nAdd = nX;
							ptVertex = sgatFloorVertex6;
							if (nSplit == -160)
								nAdd = nX - 160;
							else if (nSplit == 160)
								nAdd = nX + 160;
							for (j = 0; j < 6; j++)
							{
								for (i = 0; i < 6; i++)
								{
									if ((!fFlat || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5)))
									{
										ptVertex->nLight = 255;
										ptVertex->bRed = 255;
										ptVertex->bBlue = 255;
										ptVertex->bGreen = 255;
										ptVertex->nScreenX = ((i - j) << 4) + nAdd;
										ptVertex->nScreenY = nY + (i + j) * 8;
									}
									ptVertex++;
								}
							}
						}
						else
							DFloorSetCorners(sgatFloorVertex6, nX, nY, nTileX, nTileY, 0, nSplit, fFlat);
					}
					D2GfxScaleDrawTile(ptTile->pTile, sgatFloorVertex6, nX, nY, nTileX, nTileY, 255, nSplit, dwPass);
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
			next:
				nTiles--;
				ptTile++;
			}
		}
	}
}

void __fastcall DFloorDrawTilesAbove(DWORD dwView)
{
	CLIENTVIEW *hView = (CLIENTVIEW *)dwView;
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
					DFloorSetCornerLight(sgatFloorVertex8, nTileX, nTileY, ptLibTile->wYOffset);
					D2GfxScaleDrawTile(ptTile->pTile, sgatFloorVertex8, nX, nY, nTileX, nTileY, ptTile->bAlpha, nSplit, 1);
				}
				else
				{
					if (fPerspective)
						DFloorSetCornersPerspective(sgatFloorVertex6, nTileX, nTileY, ptLibTile->wYOffset, nSplit, fFlat);
					else
						DFloorSetCorners(sgatFloorVertex6, nX, nY, nTileX, nTileY, ptLibTile->wYOffset, nSplit, fFlat);
					D2GfxScaleDrawTile(ptTile->pTile, sgatFloorVertex6, nX, nY, nTileX, nTileY, ptTile->bAlpha, nSplit, 1);
				}
				ptTile->dwFlags |= 131072;
			}
		}
	}
}

static void __fastcall DFloorSetCornerLight(TILEVERTEX *ptVertex, int nTileX, int nTileY, DWORD dwHeight)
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
				ptVertex->nLight = bLight;
				ptVertex->bRed = bRed;
				ptVertex->bBlue = bBlue;
				ptVertex->bGreen = bGreen;
				ptVertex++;
			}
		}
	}
	else
	{
		TILEVERTEX *ptTemp;
		BYTE bLight;

		ptTemp = ptVertex;
		for (j = -1; j < 7; j++)
		{
			for (i = -1; i < 7; i++)
			{
				DLightMapGetLightAt((nTileX + i) * 8, (nTileY + j) * 8, &bLight, &ptTemp->bRed, &ptTemp->bGreen, &ptTemp->bBlue);
				ptTemp->nLight = bLight;
#line 500
				D2ASSERT(ptTemp->nLight >= 0 && ptTemp->nLight <= 255);
				ptTemp++;
			}
		}
	}
}

static void __fastcall DFloorSetCorners(TILEVERTEX *ptVertex, int nX, int nY, int nTileX, int nTileY, DWORD dwHeight, int nSplit, DWORD fFlat)
{
	TILEVERTEX *ptTemp;
	BYTE bAct;
	BYTE bRed, bGreen, bBlue;
	int i, j;

	ptTemp = ptVertex;
	bAct = (BYTE)EnvGetIntensity(ghAct);
	if (nSplit == -160)
		nX -= 160;
	else if (nSplit == 160)
		nX += 160;
	EnvGetColor(ghAct, &bRed, &bGreen, &bBlue);
	for (j = 0; j < 6; j++)
	{
		for (i = 0; i < 6; i++)
		{
			if (!fFlat || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
			{
				ptTemp->nScreenX = ((i - j) << 4) + nX;
				ptTemp->nScreenY = nY + (i + j) * 8;
				if (dwHeight)
				{
					ptTemp->nLight = bAct;
					ptTemp->bRed = bRed;
					ptTemp->bBlue = bBlue;
					ptTemp->bGreen = bGreen;
				}
				else
				{
					BYTE bLight;

					DLightMapGetLightAt((i + nTileX) << 3, (nTileY + j) * 8, &bLight, &ptTemp->bRed, &ptTemp->bGreen, &ptTemp->bBlue);
					ptTemp->nLight = bLight;
				}
#line 612
				D2ASSERT(ptTemp->nLight >= 0 && ptTemp->nLight <= 255);
			}
			ptTemp++;
		}
	}
}

static void __fastcall DFloorSetCornersPerspective(TILEVERTEX *ptVertex, int nTileX, int nTileY, DWORD dwHeight, int nSplit, DWORD fFlat)
{
	TILEVERTEX *ptTemp;
	BYTE bAct;
	BYTE bLight;
	BYTE bRed, bGreen, bBlue;
	int nAdd;
	int nSubX, nSubY;
	int i, j;

	ptTemp = ptVertex;
	bAct = (BYTE)EnvGetIntensity(ghAct);
	nAdd = 0;
	if (nSplit == -160)
		nAdd = nSplit;
	else if (nSplit == 160)
		nAdd = nSplit;
	EnvGetColor(ghAct, &bRed, &bGreen, &bBlue);
	for (j = 0; j < 6; j++)
	{
		nSubY = j + nTileY;
		for (i = 0; i < 6; i++)
		{
			if (!fFlat || (i == 0 && j == 0) || (i == 5 && j == 0) || (i == 5 && j == 5) || (i == 0 && j == 5))
			{
				nSubX = i + nTileX;
				D2GfxScaleProjectPoint(nSubX << 16, nSubY << 16, dwHeight, &ptTemp->nScreenX, &ptTemp->nScreenY);
				ptTemp->nScreenX += nAdd;
				if (dwHeight)
				{
					ptTemp->nLight = bAct;
					ptTemp->bRed = bRed;
					ptTemp->bBlue = bBlue;
					ptTemp->bGreen = bGreen;
				}
				else
				{
					DLightMapGetLightAt(nSubX << 3, nSubY << 3, &bLight, &ptTemp->bRed, &ptTemp->bGreen, &ptTemp->bBlue);
					ptTemp->nLight = bLight;
				}
#line 731
				D2ASSERT(ptTemp->nLight >= 0 && ptTemp->nLight <= 255);
			}
			ptTemp++;
		}
	}
}
