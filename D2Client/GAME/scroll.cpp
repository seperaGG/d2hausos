#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\scroll.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../D2Macros.h"

DWORD sgdw100f836c = 64;
DWORD sgdw100f8370 = 1;
int sgnScrollY = 0;
int sgnScrollX = 0;
int sgn101348a8 = 0;
int sgnScrollMode = 0;
int sgnScrollSplit = 0;

struct SCROLLTILENODE
{
	int nX;
	int nY;
	BYTE unobserved_08[24];
	struct SCROLLTILENODE *ptNext;
};

void __fastcall ScrollDrawSquare(int nX, int nY, DWORD dwArg);
void __fastcall ScrollDrawLogicValues(GAMEROOM *hRoom, int nLogic);
void __fastcall ScrollDrawWallsAndLogic(GAMEROOM *hRoom, int nLogic);

void __fastcall SCmdSetUnusedDword(DWORD dwValue)
{
	sgdw100f836c = dwValue;
}

DWORD __fastcall SCmdGetUnusedDword(void)
{
	return sgdw100f836c;
}

void __fastcall ScrollSetUnusedValue(DWORD dwValue)
{
	sgdw100f8370 = dwValue;
}

DWORD __fastcall ScrollGetUnusedValue(void)
{
	return sgdw100f8370;
}

int __fastcall ScrollGetSplit(void)
{
	return sgnScrollMode;
}

void __fastcall ScrollSetSplit(int nMode)
{
	int nSplit;
	int nShift;

	switch (nMode)
	{
	case 1:
		nSplit = -(gnScreenWidth / 4);
		break;
	case 2:
		nSplit = gnScreenWidth / 4;
		break;
	case 0:
	case 3:
		nSplit = 0;
		break;
	default:
#line 93
		D2FATAL("Setting scroll window mode");
	}
	sgnScrollSplit = nSplit;
	sgnScrollMode = nMode;
	D2GfxSetBlitParam(nSplit);
	nShift = gnViewWidth / 4;
	switch (nMode)
	{
	case 0:
		ViewSetRect(sgdwView, 0, 0, gnViewWidth, gnVisibleHeight);
		break;
	case 1:
		ViewSetRect(sgdwView, -nShift, 0, gnViewWidth - nShift, gnVisibleHeight);
		break;
	case 2:
		ViewSetRect(sgdwView, nShift, 0, gnViewWidth + nShift, gnVisibleHeight);
		break;
	case 3:
		ViewSetRect(sgdwView, 0, 0, gnViewWidth, gnVisibleHeight);
		GameButtonsClear();
		break;
	}
}

int __fastcall ScrollGetX(void)
{
	return sgnScrollX;
}

int __fastcall ScrollGetY(void)
{
	return sgnScrollY;
}

int __fastcall ScrollGetOffsetX(void)
{
	return sgnScrollX - sgnScrollSplit;
}

int __fastcall ScrollGetOffsetY(void)
{
	return sgnScrollY - 8;
}

void __fastcall ScrollSetPosition(int nX, int nY)
{
	sgnScrollX = nX;
	sgnScrollY = nY;
}

void __fastcall ScrollCalcGamePosition(int *pnX, int *pnY)
{
	int nX, nY;

	nX = *pnX;
	nY = *pnY;
	if (D2GfxGetPerspective())
	{
		nY += nY / -40;
		nX += (40 - nY / 4) * (nX - gnScreenWidth / 2) / (gnScreenWidth / 2);
	}
	nX += sgnScrollX - sgnScrollSplit;
	nY += sgnScrollY;
	EnvScreenToTilePair(&nX, &nY);
	*pnX = nX;
	*pnY = nY;
}

void __fastcall ScrollStubFirst(void)
{
}

void __fastcall ScrollStubSecond(void)
{
}

void __fastcall ScrollDrawRoomUnits(GAMEROOM *hRoom)
{
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	UNIT *ptUnit;
	SCROLLTILENODE *ptNode;
	int nX, nY, nToX, nToY;
	DWORD i;

	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		for (ptUnit = hRoom->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			nX = (int)UnitGetScreenX(ptUnit) - sgnScrollX;
			nY = (int)UnitGetScreenY(ptUnit) - sgnScrollY;
			D2GfxScaleFillSpan(nX, nY, nX + 4, nY + 4, 255, 5);
			if (ptUnit->eType != 5)
				continue;
			for (ptNode = (SCROLLTILENODE *)ptUnit->uGfx.hGFX; ptNode; ptNode = ptNode->ptNext)
			{
				D2GfxScaleDrawLine(((int)UnitGetScreenX(ptUnit) - sgnScrollX), ((int)UnitGetScreenY(ptUnit) - sgnScrollY), ptNode->nX - sgnScrollX, ptNode->nY - sgnScrollY, 255, 255);
			}
		}
	}
}

void __fastcall ScrollDrawSquare(int nX, int nY, DWORD dwArg)
{
	RECT tRect;

	tRect.left = nX - sgnScrollX - 16;
	tRect.right = nX - sgnScrollX + 16;
	tRect.top = nY - sgnScrollY;
	tRect.bottom = nY - sgnScrollY + 16;
	D2GfxScaleDrawDiamond(&tRect, dwArg);
}

static void ScrollDrawWarp(UNIT *ptUnit)
{
	DWORD hPathRoom;
	LVLWARPTXT *ptWarp;
	int nX, nY;
	int nLeft, nTop, nRight, nBottom;

	hPathRoom = UnitGetPathRoom(ptUnit);
	ptWarp = (LVLWARPTXT *)DungeonRoomGetUnitWarpDef(hPathRoom, ptUnit);
	if (!ptWarp)
		return;
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	DungeonCalcSubtileToScreen(&nX, &nY);
	nLeft = ptWarp->SelectX - sgnScrollX + nX;
	nTop = ptWarp->SelectY - sgnScrollY + nY;
	nRight = ptWarp->SelectDX + nLeft;
	nBottom = ptWarp->SelectDY + nTop;
	D2GfxScaleDrawLine(nLeft, nTop, nLeft, nBottom, 255, 255);
	D2GfxScaleDrawLine(nLeft, nTop, nRight, nTop, 255, 255);
	D2GfxScaleDrawLine(nLeft, nBottom, nRight, nBottom, 255, 255);
	D2GfxScaleDrawLine(nRight, nTop, nRight, nBottom, 255, 255);
	nX++;
	ScrollDrawSquare(nX, nY, 255);
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	nX += ptWarp->ExitWalkX;
	nY += ptWarp->ExitWalkY;
	DungeonCalcSubtileToScreen(&nX, &nY);
	nX++;
	ScrollDrawSquare(nX, nY, 45);
}

void __fastcall ScrollDrawWarps(void)
{
	GAMEROOM *hRoom;
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	UNIT *ptUnit;
	DWORD i;

	hRoom = (GAMEROOM *)UnitGetControlRoom();
	if (!hRoom)
		return;
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		for (ptUnit = hRoom->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			if (ptUnit->eType == 5)
				ScrollDrawWarp(ptUnit);
		}
	}
}

void __fastcall ScrollUpdatePosition(void)
{
	UNIT *ptUnit;
	int nX, nY;
	int nShakeX, nShakeY;

	sgn101348a8 = -160;
	if (sgnScrollMode == 2)
		sgn101348a8 = gnScreenWidth / 2 - 160;
	else if (sgnScrollMode == 3)
		sgn101348a8 = 0;
	ptUnit = UnitGetPlayer();
	nX = UnitGetScreenX(ptUnit);
	nY = UnitGetScreenY(ptUnit);
	sgnScrollX = nX - gnScreenWidth / 2;
	sgnScrollY = nY - gnScreenHeight / 2 + 16;
	if (ViewGetShake(&nShakeX, &nShakeY))
	{
		sgnScrollX += nShakeX;
		sgnScrollY += nShakeY;
	}
}

void __fastcall ScrollDrawRoomLogic(void)
{
	UNIT *ptUnit;
	GAMEROOM *hRoom;
	int nX, nY;
	int nLogic;

	if (D2GfxGetDisplayType() == 3)
		return;
	ptUnit = UnitGetControlUnit();
	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
	hRoom = (GAMEROOM *)UnitGetPathRoom(ptUnit);
	nLogic = DungeonGetLogicValue(hRoom, nX, nY);
	D2GfxScaleDrawText(10, 55, "Logical Room->%d", nLogic);
	ScrollDrawLogicValues(hRoom, nLogic);
	ScrollDrawWallsAndLogic(hRoom, nLogic);
}

void __fastcall ScrollDrawLogicValues(GAMEROOM *hRoom, int nLogic)
{
	GAMERECT atCoords[2];
	int nX, nY;
	int nAtX, nAtY;
	int nValue;

	D2CommonDungeonRoomCopyRects(hRoom, atCoords);
	for (nY = atCoords[0].nY + 2; nY < atCoords[0].nHeight + atCoords[0].nY + 5; nY += 5)
	{
		for (nX = atCoords[0].nX + 3; nX < atCoords[0].nWidth + atCoords[0].nX + 5; nX += 5)
		{
			nValue = DungeonGetLogicValue(hRoom, nX, nY);
			nAtX = nX;
			nAtY = nY;
			DungeonCalcSubtileToScreen(&nAtX, &nAtY);
			ScrollDrawSquare(nAtX, nAtY, 70);
			nAtX += -7 - sgnScrollX;
			nAtY -= sgnScrollY;
			D2GfxScaleDrawText(nAtX, nAtY, "%d", nValue);
		}
	}
}

void __fastcall ScrollDrawWallsAndLogic(GAMEROOM *hRoom, int nLogic)
{
	GAMERECT atCoords[2];
	DRLGTILE *ptWallTiles;
	DWORD nWallTiles;
	DRLGLOGICNODE *ptNode;
	DWORD i;

	ptWallTiles = (DRLGTILE *)D2CommonDungeonRoomGetFirstTileArray(hRoom, &nWallTiles);
#line 706
	D2ASSERT(ptWallTiles || ! nWallTiles);
	D2CommonDungeonRoomCopyRects(hRoom, atCoords);
	for (i = 0; i < nWallTiles; i++, ptWallTiles++)
	{
		int nX, nY;

		if (!ptWallTiles->ptLogicNode)
			continue;
		nX = (ptWallTiles->nX + atCoords[1].nX) * 5 + 3;
		nY = (ptWallTiles->nY + atCoords[1].nY) * 5 + 3;
		DungeonCalcSubtileToScreen(&nX, &nY);
		if (ptWallTiles->nOrientation == 15)
			continue;
		if ((ptWallTiles->dwFlags & 114688) != 16384)
			continue;
		if (D2CMPTileGetFlags(ptWallTiles->pTile) & 4)
			ScrollDrawSquare(nX + 32, nY, 120);
		else if (ptWallTiles->dwFlags & 2048)
			ScrollDrawSquare(nX + 16, nY + 8, 120);
		else
			ScrollDrawSquare(nX, nY, 255);
		nX += -7 - sgnScrollX;
		nY -= sgnScrollY;
		D2GfxScaleDrawText(nX, nY, "%d", ptWallTiles->ptLogicNode->nLogic);
	}
	if (hRoom != (GAMEROOM *)UnitGetControlRoom())
		return;
	for (ptNode = (DRLGLOGICNODE *)DungeonRoomGetLogicList(hRoom); ptNode; ptNode = ptNode->ptNext)
	{
		int anX[4], anY[4];

		anX[0] = anX[1] = ptNode->nLeft;
		anX[2] = anX[3] = ptNode->nRight;
		anY[0] = anY[2] = ptNode->nTop;
		anY[1] = anY[3] = ptNode->nBottom;
		for (i = 0; i < 4; i++)
		{
			DungeonCalcTileToScreen(&anX[i], &anY[i]);
			anX[i] -= sgnScrollX;
			anY[i] -= sgnScrollY;
		}
		if (hRoom == (GAMEROOM *)UnitGetControlRoom())
		{
			D2GfxScaleDrawLine(anX[0], anY[0], anX[0], anY[0] + 16, 120, 255);
			D2GfxScaleDrawLine(anX[1], anY[1], anX[1] + 16, anY[1], 120, 255);
			D2GfxScaleDrawLine(anX[2], anY[2], anX[2] - 16, anY[2], 120, 255);
			D2GfxScaleDrawLine(anX[3], anY[3], anX[3], anY[3] - 16, 120, 255);
		}
		D2GfxScaleDrawLine(anX[0], anY[0], anX[1], anY[1], 120, 255);
		D2GfxScaleDrawLine(anX[0], anY[0], anX[2], anY[2], 120, 255);
		D2GfxScaleDrawLine(anX[1], anY[1], anX[3], anY[3], 120, 255);
		D2GfxScaleDrawLine(anX[2], anY[2], anX[3], anY[3], 120, 255);
	}
}

