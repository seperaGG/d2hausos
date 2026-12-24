#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Draw\\dWall.cpp"
#include "D2Client.h"
#define D2UNITINFO		D2CMPUNITINFO_
#define D2CELCONTEXT	D2CMPCELCONTEXT_
#include "D2Cmp.h"
#undef D2UNITINFO
#undef D2CELCONTEXT
#include "D2Macros.h"

static struct
{
	WALLPLACE aatWallPlace[10][6];
	WALLPLACE aatWallPlaceAlt[10][6];
} sgtWallPlaceBlock =
{
	{
		{ 0 },
		{ { 2, 5 }, { 2, 3 }, { 2, 1 }, { 2, -1 }, { 2, -3 }, { 2, -5 } },
		{ { -5, 2 }, { -3, 2 }, { -1, 2 }, { 1, 2 }, { 3, 2 }, { 5, 2 } },
		{ { 2, 5 }, { 2, 3 }, { 2, 2 }, { 2, 2 }, { 3, 2 }, { 5, 2 } },
		{ { -5, 2 }, { -3, 2 }, { -1, 2 }, { 2, -1 }, { 2, -3 }, { 2, -5 } },
		{ 0 },
		{ { 2, 5 }, { 2, 3 }, { 2, 1 }, { 2, -1 }, { 2, -3 }, { 2, -5 } },
		{ { -5, 2 }, { -3, 2 }, { -1, 2 }, { 1, 2 }, { 3, 2 }, { 5, 2 } },
		{ { 2, 5 }, { 2, 3 }, { 2, 2 }, { 2, 2 }, { 3, 2 }, { 5, 2 } },
		{ { -5, 2 }, { -3, 2 }, { -1, 2 }, { 2, -1 }, { 2, -3 }, { 2, -5 } },
	},
	{
		{ 0 },
		{ { -2, 5 }, { -2, 3 }, { -2, 1 }, { -2, -1 }, { -2, -3 }, { -2, -5 } },
		{ { -5, -2 }, { -3, -2 }, { -1, -2 }, { 1, -2 }, { 3, -2 }, { 5, -2 } },
		{ { -2, 5 }, { -2, 3 }, { -2, -2 }, { -2, -2 }, { 3, -2 }, { 5, -2 } },
		{ { -5, -2 }, { -3, -2 }, { -1, -2 }, { -2, -1 }, { -2, -3 }, { -2, -5 } },
		{ 0 },
		{ { -2, 5 }, { -2, 3 }, { -2, 1 }, { -2, -1 }, { -2, -3 }, { -2, -5 } },
		{ { -5, -2 }, { -3, -2 }, { -1, -2 }, { 1, -2 }, { 3, -2 }, { 5, -2 } },
		{ { -2, 5 }, { -2, 3 }, { -2, -2 }, { -2, -2 }, { 3, -2 }, { 5, -2 } },
		{ { -5, -2 }, { -3, -2 }, { -1, -2 }, { -2, -1 }, { -2, -3 }, { -2, -5 } },
	},
};
#define sgaatWallPlace	sgtWallPlaceBlock.aatWallPlace
#define sgaatWallPlaceAlt	sgtWallPlaceBlock.aatWallPlaceAlt
DWORD sgdwCoverEndTick = 0;
static struct
{
	BYTE b1012eaa0;
	BYTE b1012eaa1;
	BYTE b1012eaa2;
	BYTE b1012eaa3;
} sgtWallLightBlock = { 0 };
#define sgbFrameLightGreen	sgtWallLightBlock.b1012eaa0
#define sgbFrameLightBlue	sgtWallLightBlock.b1012eaa1
#define sgbFrameLightRed	sgtWallLightBlock.b1012eaa2
#define sgbFrameLightIntensity	sgtWallLightBlock.b1012eaa3

static void __fastcall DWallDrawCellWalls(VIEWCELL *ptCell, BOOL fOnlyDrawShadowLayer, DWORD hView);

#define BASE_ROOF		15
#define eTileType		nOrientation

#define WALL_LIGHT(bLight, bRed, bGreen, bBlue) \
	(((DWORD)(bBlue) << 24) | ((DWORD)(bGreen) << 16) | ((DWORD)(bRed) << 8) \
	| (DWORD)(bLight))

static const DWORD sgadwWallLights[10] =
{
	0,
	6,
	6,
	6,
	6,
	6,
	6,
	6,
	6,
	6,
};

static const WALLPLACE *DWallGetLightPlaces(D2TILE *ptLib, DWORD *pdwCount, BOOL fSeeThrough)
{
	*pdwCount = sgadwWallLights[ptLib->field_00];
	if (fSeeThrough)
		return sgaatWallPlaceAlt[ptLib->field_00];
	return sgaatWallPlace[ptLib->field_00];
}

void __fastcall DWallStartCover(void)
{
	sgdwCoverEndTick = GetTickCount() + 500;
}

void __fastcall DWallDrawCover(void)
{
	DWORD dwTick;
	DWORD dwLeft;
	int nLeft, nRight, nBottom;

	if (!sgdwCoverEndTick)
		return;
	dwTick = GetTickCount();
	if (dwTick > sgdwCoverEndTick)
	{
		sgdwCoverEndTick = 0;
		return;
	}
	dwLeft = sgdwCoverEndTick - dwTick;
	nLeft = 0;
	nRight = gnScreenWidth;
	nBottom = gnScreenHeight - 47;
	switch (ScrollGetSplit())
	{
	case 1:
		nRight -= gnScreenWidth / 2;
		break;
	case 2:
		nLeft = gnScreenWidth / 2;
		break;
	}
	D2GfxScaleFillSpanSelect(nLeft, 0, nRight, nBottom, 0, (int)((dwLeft << 8) - dwLeft) / 500);
}

void __fastcall DWallStopCover(void)
{
	sgdwCoverEndTick = 0;
}

void __fastcall DWallUpdateFrameLight(void)
{
	UNIT *ptPlayer;
	DWORD hRoom;
	BYTE bLight;
	BYTE bRed, bGreen, bBlue;

	EnvGetColor(ghAct, &sgbFrameLightRed, &sgbFrameLightGreen, &sgbFrameLightBlue);
	sgbFrameLightIntensity = (BYTE)EnvGetIntensity(ghAct);
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	DungeonRoomGetLight(hRoom, &bLight, &bRed, &bGreen, &bBlue);
	if (bRed || bGreen || bBlue)
	{
		sgbFrameLightIntensity = bLight;
		sgbFrameLightRed = bRed;
		sgbFrameLightGreen = bGreen;
		sgbFrameLightBlue = bBlue;
	}
}

static void __fastcall DWallDrawCellWalls(VIEWCELL *ptCell, BOOL fOnlyDrawShadowLayer, DWORD dwView);

void __fastcall DWallDrawWallsAndUnits(DWORD dwView)
{
	CLIENTVIEW *hView = (CLIENTVIEW *)dwView;
	VIEWCELL *ptCell;
	VIEWNODE *ptNode;
	BYTE bLight;
	BYTE bRed, bGreen, bBlue;
	int nLeft;

	ptCell = hView->tFrame.pSquares;
	nLeft = hView->tFrame.dwSquareSide * hView->tFrame.dwSquareSide;
	for (; nLeft--; ptCell++)
	{
		if (ptCell->ptWallNodes)
			DWallDrawCellWalls(ptCell, FALSE, dwView);
		for (ptNode = ptCell->ptUnitNodes; ptNode; ptNode = ptNode->ptNext)
		{
			DLightMapGetLightAt(ptNode->nX, ptNode->nY, &bLight, &bRed, &bGreen, &bBlue);
			UnitGfxDraw((UNIT *)ptNode->pTileOrUnit, WALL_LIGHT(bLight, bRed, bGreen, bBlue), 0);
		}
	}
}

static void __fastcall DWallDrawCellWalls(VIEWCELL *ptCell, BOOL fOnlyDrawShadowLayer, DWORD dwView)
{
	CLIENTVIEW *hView = (CLIENTVIEW *)dwView;
	DWORD adwLight[8];
	VIEWNODE *ptNode;
	DRLGTILE *ptTile;
	const WALLPLACE *ptPlace;
	DWORD dwTick;
	DWORD fPerspective;
	DWORD dwCount;
	DWORD dwResult;
	BOOL fFade;
	int nDisplay;
	BYTE bLight;
	BYTE bRed, bGreen, bBlue;
	BYTE bAlpha;
	int nSplit;
	int nLight;
	int nX, nY;
	DWORD i;

	nSplit = ScrollGetSplit();
	fPerspective = D2GfxGetPerspective();
	nDisplay = ClientDisplayGetType();
	dwTick = GetTickCount();
	fFade = nDisplay >= 4;
#line 243
	D2ASSERT(fOnlyDrawShadowLayer == 0 || fOnlyDrawShadowLayer == 1);
	for (ptNode = ptCell->ptWallNodes; ptNode; ptNode = ptNode->ptNext)
	{
		ptTile = (DRLGTILE *)ptNode->pTileOrUnit;
#line 249
		D2ASSERT(ptTile->eTileType!= BASE_ROOF);
		if (ptTile->dwFadeFlags & 2)
		{
			if (!fFade)
			{
				ptTile->dwFadeFlags &= ~2;
				ptTile->bAlpha = ptTile->bFadeToAlpha;
			}
			else if (dwTick < ptTile->dwFadeEndTick)
				ptTile->bAlpha = (BYTE)((int)(ptTile->bFadeToAlpha - ptTile->bFadeFromAlpha) * (int)(dwTick - ptTile->dwFadeEndTick + 500) / 500 + ptTile->bFadeFromAlpha);
			else
			{
				ptTile->dwFadeFlags &= ~2;
				ptTile->bAlpha = ptTile->bFadeToAlpha;
			}
			if (!ptTile->bAlpha)
				ptTile->dwFlags |= 1024;
			else
				ptTile->dwFlags &= ~1024;
		}
		if ((ptTile->dwFadeFlags & 4) && dwTick >= ptTile->dwFadeEndTick)
		{
			ptTile->dwFadeFlags &= ~4;
			ptTile->dwFlags |= 8;
		}
		if (ptTile->dwFlags & 1032)
			continue;
		if (fOnlyDrawShadowLayer == ((ptTile->dwFlags & 114688) != 0))
			continue;
		ptPlace = DWallGetLightPlaces((D2TILE *)ptTile->pTile, &dwCount, ptTile->dwFadeFlags & 1);
		for (i = 0; i < dwCount; i++)
		{
			DLightMapGetLightAt(ptNode->nX + ptPlace->nX * 8, ptNode->nY + ptPlace->nY * 8, &bLight, &bRed, &bGreen, &bBlue);
			nLight = bLight;
			bLight = nLight > 0 ? nLight : 0;
			adwLight[i] = WALL_LIGHT(bLight, bRed, bGreen, bBlue);
			ptPlace++;
		}
		bAlpha = ptTile->bAlpha;
		if (fPerspective)
		{
			nX = ptNode->nX;
			nY = ptNode->nY;
		}
		else
		{
			nX = hView->tRect.left - hView->nX + ptTile->nScreenX;
			nY = ptTile->nScreenY - hView->nY + hView->tRect.top;
		}
		if (bAlpha != 255)
			dwResult = D2GfxWindowDrawWallAlpha(ptTile->pTile, nX, nY, adwLight, nSplit, bAlpha);
		else
			dwResult = D2GfxWindowDrawWallOpaque(ptTile->pTile, nX, nY, adwLight, nSplit);
		if (dwResult)
			ptTile->dwFlags |= 131072;
	}
}

void __fastcall DWallDrawBeforeFloor(DWORD dwView)
{
	CLIENTVIEW *hView = (CLIENTVIEW *)dwView;
	DWORD adwLight[8];
	VIEWCELL *ptCell;
	VIEWNODE *ptNode;
	DRLGTILE *ptTile;
	const WALLPLACE *ptPlace;
	DWORD dwTick;
	DWORD fPerspective;
	DWORD dwCount;
	DWORD dwResult;
	BYTE bLight;
	BYTE bRed, bGreen, bBlue;
	BYTE bAlpha;
	int nSplit;
	int nLight;
	int nLeft;
	int nX, nY;
	DWORD i;

	ptCell = hView->tFrame.pSquares;
	for (nLeft = hView->tFrame.dwSquareSide * hView->tFrame.dwSquareSide; nLeft--; ptCell++)
	{
		if (!ptCell->ptBeforeFloorNodes)
			continue;
		nSplit = ScrollGetSplit();
		fPerspective = D2GfxGetPerspective();
		dwTick = GetTickCount();
		for (ptNode = ptCell->ptBeforeFloorNodes; ptNode; ptNode = ptNode->ptNext)
		{
			ptTile = (DRLGTILE *)ptNode->pTileOrUnit;
			if ((ptTile->dwFadeFlags & 4) && dwTick >= ptTile->dwFadeEndTick)
			{
				ptTile->dwFadeFlags &= ~4;
				ptTile->dwFlags |= 8;
			}
			if ((ptTile->dwFlags & 1032) || !(ptTile->dwFlags & 114688))
				continue;
			ptPlace = DWallGetLightPlaces((D2TILE *)ptTile->pTile, &dwCount, ptTile->dwFadeFlags & 1);
			for (i = 0; i < dwCount; i++)
			{
				DLightMapGetLightAt(ptNode->nX + ptPlace[i].nX * 8, ptNode->nY + ptPlace[i].nY * 8, &bLight, &bRed, &bGreen, &bBlue);
				nLight = bLight;
				bLight = nLight > 0 ? nLight : 0;
				adwLight[i] = WALL_LIGHT(bLight, bRed, bGreen, bBlue);
			}
			bAlpha = ptTile->bAlpha;
			if (fPerspective)
			{
				nX = ptNode->nX;
				nY = ptNode->nY;
			}
			else
			{
				nX = hView->tRect.left - hView->nX + ptTile->nScreenX;
				nY = ptTile->nScreenY - hView->nY + hView->tRect.top;
			}
			if (bAlpha != 255)
				dwResult = D2GfxWindowDrawWallAlpha(ptTile->pTile, nX, nY, adwLight, nSplit, bAlpha);
			else
				dwResult = D2GfxWindowDrawWallOpaque(ptTile->pTile, nX, nY, adwLight, nSplit);
			if (dwResult)
				ptTile->dwFlags |= 131072;
		}
	}
}

void __fastcall DWallDrawUnitsAndShadows(DWORD dwView)
{
	CLIENTVIEW *hView = (CLIENTVIEW *)dwView;
	VIEWCELL *ptCell;
	VIEWNODE *ptNode;
	DRLGTILE *ptTile;
	DWORD fPerspective;
	BYTE bLight;
	BYTE bRed, bGreen, bBlue;
	int nSplit;
	int nLeft;

	nLeft = hView->tFrame.dwSquareSide * hView->tFrame.dwSquareSide;
	ptCell = hView->tFrame.pSquares;
	nSplit = ScrollGetSplit();
	for (; nLeft--; ptCell++)
	{
		for (ptNode = ptCell->field_10; ptNode; ptNode = ptNode->ptNext)
		{
			if (!(ptNode->dwFlags & 3))
			{
				DLightMapGetLightAt(ptNode->nX, ptNode->nY, &bLight, &bRed, &bGreen, &bBlue);
				UnitGfxDraw((UNIT *)ptNode->pTileOrUnit, WALL_LIGHT(bLight, bRed, bGreen, bBlue), 0);
				continue;
			}
			fPerspective = D2GfxGetPerspective();
			if (ptNode->dwFlags & 1)
			{
				if (fPerspective)
				{
					ptTile = (DRLGTILE *)ptNode->pTileOrUnit;
					D2GfxWindowDrawWallOneLight(ptTile->pTile, ptNode->nX, ptNode->nY, 4, nSplit);
				}
				else
				{
					ptTile = (DRLGTILE *)ptNode->pTileOrUnit;
					D2GfxWindowDrawWallOneLight(ptTile->pTile, hView->tRect.left - hView->nX + ptTile->nScreenX, ptTile->nScreenY - hView->nY + hView->tRect.top, 4, nSplit);
				}
			}
			else if (ptNode->dwFlags & 2)
				GfxUnitDrawShadow((UNIT *)ptNode->pTileOrUnit);
		}
		if (ptCell->ptWallNodes)
			DWallDrawCellWalls(ptCell, TRUE, dwView);
	}
}
