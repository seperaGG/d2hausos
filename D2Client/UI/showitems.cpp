#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\UI\\showitems.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"

#define MAX_SHOW_ITEMS		32

#pragma pack(push, 1)

struct SHOWITEM
{
 	int			nLeft;
 	int			nTop;
 	int			nRight;
 	int			nBottom;
 	UNIT		*ptItem;
 	Unicode		wszName[128];
 	DWORD		dwRectColor;
 	DWORD		dwRectMode;
 	DWORD		dwColor;
};

#pragma pack(pop)

static SHOWITEM sgatShowItems[32];
static int sgnNumShowItems = 0;

int __fastcall UIShowItemsPlaceBox(int *pnLeft, int *pnTop, int *pnRight, int *pnBottom, int nTry, int nMaxX, int nMinX);

int __fastcall UIShowItemsPlaceBox(int *pnLeft, int *pnTop, int *pnRight, int *pnBottom, int nTry, int nMaxX, int nMinX)
{
	int nLeft, nTop;
	int nMove;
	BOOL fAcross, fDown;
	int i;

	if (*pnLeft < nMinX)
	{
		*pnRight += nMinX - *pnLeft;
		*pnLeft = 6;
	}
	if (*pnTop < 6)
	{
		*pnBottom += 6 - *pnTop;
		*pnTop = 6;
	}
	if (*pnRight >= nMaxX)
	{
		nMove = *pnRight - nMaxX + 1;
		*pnRight -= nMove;
		*pnLeft -= nMove;
	}
	if (*pnBottom >= 432)
	{
		nMove = *pnBottom - 432;
		*pnBottom -= nMove;
		*pnTop -= nMove;
	}
#line 71
	D2ASSERT(sgnNumShowItems < MAX_SHOW_ITEMS);
	for (i = 0; i < sgnNumShowItems; i++)
	{
		nLeft = *pnLeft;
		nTop = *pnTop;
		fAcross = nLeft <= sgatShowItems[i].nRight && *pnRight >= sgatShowItems[i].nLeft;
		fDown = nTop <= sgatShowItems[i].nBottom && *pnBottom >= sgatShowItems[i].nTop;
		if (fAcross && fDown)
		{
			if (nTry > 6)
			{
				if ((*pnRight - nLeft) / 2 && nLeft >= nMaxX)
					nMove = sgatShowItems[i].nLeft - *pnRight - 1;
				else
					nMove = sgatShowItems[i].nRight - nLeft + 1;
				*pnLeft = nLeft + nMove;
				*pnRight += nMove;
				return 0;
			}
			if ((*pnBottom - nTop) / 2 && nTop <= 432)
				nMove = sgatShowItems[i].nTop - *pnBottom - 3;
			else
				nMove = sgatShowItems[i].nBottom - nTop + 5;
			*pnTop = nTop + nMove;
			*pnBottom += nMove;
			return 0;
		}
	}
	return 1;
}

void __fastcall UIShowItemsDraw(void)
{
	UNIT *ptSelected;
	int nCursorY, nCursorX;
	int nScreenY;
	DWORD dwPerspective;
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	DWORD dwRoom;
	BYTE bAnswer;
	int nWidth;
	BOOL fOver;
	int nRight;
	int nMinX, nMaxX;
	int nTop;
	int nScreenX;
	int nBottom, nLeft;
	SHOWITEM *ptShow;
	UNIT *ptItem;
	const ITEMSTXT *ptItemStats;
	DWORD dwX, dwY;
	DWORD dwColor;
	BOOL fPlaced;
	DWORD hRoom;
	UNIT *ptPlayer;
	int nScroll;
	int nTry;
	BOOL fFree;
	int i;

	dwPerspective = D2GfxGetPerspective();
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	ptSelected = SelectFindSelectedUnit();
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	bAnswer = (BYTE)D2WinPaletteGetColor(0, 64, 128);
	sgnNumShowItems = 0;
	fOver = FALSE;
	for (dwRoom = 0; dwRoom < dwNumNear; dwRoom++)
	{
		for (ptItem = pptNear[dwRoom]->ptUnitFirst; ptItem; ptItem = ptItem->ptRoomNext)
		{
			if (!(ptItem->dwFlags & 128) || ptItem->eType != UNIT_ITEM || sgnNumShowItems >= MAX_SHOW_ITEMS)
				continue;
			ptShow = &sgatShowItems[sgnNumShowItems];
			ptShow->ptItem = ptItem;
			if (dwPerspective)
			{
				dwX = UnitGetXFixed(ptItem);
				dwY = UnitGetYFixed(ptItem);
				if (!D2GfxScaleTestPerspectiveRange(dwX, dwY))
					continue;
				D2GfxScaleProjectPoint(dwX, dwY, 0, &nScreenX, &nScreenY);
				nScroll = ScrollGetSplit();
				if (nScroll == -160)
					nScreenX -= 160;
				else if (nScroll == 160)
					nScreenX += 160;
				nLeft = nScreenX;
				nBottom = nScreenY;
			}
			else
			{
				nLeft = (int)UnitGetScreenX(ptItem) - ScrollGetOffsetX();
				nBottom = -16 - ScrollGetOffsetY() + (int)UnitGetScreenY(ptItem);
			}
			nMinX = 0;
			nMaxX = 640;
			switch (ScrollGetSplit())
			{
			case 160:
				nMinX = 320;
				break;
			case -160:
				nMaxX = 288;
				break;
			}
			if (nLeft < nMinX || nLeft > nMaxX || nBottom < -8 || nBottom > 464)
				continue;
			ptShow->wszName[0].wChar = 0;
			UIDrawOrFormatItemName(ptItem, (WORD *)ptShow->wszName, 256);
			D2WinFontGetTextSize((WORD *)ptShow->wszName, &nWidth, &nTop);
			fPlaced = TRUE;
			nWidth += 8;
			nLeft -= nWidth >> 1;
			nRight = nWidth + nLeft;
			nTop = nBottom - nTop + 4;
			for (nTry = 0; nTry < 12; nTry++)
			{
				fFree = UIShowItemsPlaceBox(&nLeft, &nTop, &nRight, &nBottom, nTry, nMaxX, nMinX);
				if (fFree)
					break;
			}
			if (!fFree)
				fPlaced = FALSE;
			if (nRight > nMaxX || nLeft < nMinX || !fPlaced)
				continue;
			ptShow->nLeft = nLeft;
			ptShow->nTop = nTop;
			ptShow->nRight = nRight;
			ptShow->nBottom = nBottom;
			if (!fOver && nCursorX >= nLeft && nCursorX <= nRight && nCursorY >= nTop && nCursorY <= nBottom + 4)
			{
				ptShow->dwRectMode = 5;
				ptShow->dwRectColor = bAnswer;
				ptShow->dwColor = 0;
				SelectSetUnitHeld(ptItem);
				fOver = TRUE;
			}
			else if (!fOver && ptItem == ptSelected)
			{
				ptShow->dwRectColor = bAnswer;
				ptShow->dwRectMode = 5;
				ptShow->dwColor = 0;
				D2WinFontSetHoverText(0, 0, 0, 0, 0);
				SelectClear();
				fOver = TRUE;
			}
			else
			{
				dwColor = 0;
				ptShow->dwRectColor = 0;
				ptShow->dwRectMode = 1;
				switch (D2CommonITEMSDataGetModType(ptItem))
				{
				case 4:
					dwColor = 3;
					break;
				case 6:
					dwColor = 9;
					break;
				case 7:
					dwColor = 4;
					break;
				case 5:
					dwColor = 2;
					break;
				default:
#line 248
					if (ITEMSDataTestFlagsDebug(ptItem, 2048) && ITEMSGetTypeHasInv(ptItem) && ITEMSGetTypeGemSockets(ptItem) > 0)
						dwColor = 5;
					break;
				}
				ptItemStats = (const ITEMSTXT *)ItemTblsGetItemStats(ptItem->dwClassId);
				if (ptItemStats->quest && ptItemStats->code != 543647084)
					dwColor = 4;
				ptShow->dwColor = dwColor;
			}
			sgnNumShowItems++;
		}
	}
	for (i = 0; i < sgnNumShowItems; i++)
		D2WinFontDrawBoxedText((WORD *)sgatShowItems[i].wszName, sgatShowItems[i].nLeft, sgatShowItems[i].nBottom, sgatShowItems[i].dwRectColor, sgatShowItems[i].dwRectMode, sgatShowItems[i].dwColor);
	if (!fOver)
	{
		SelectClear();
		D2WinFontSetHoverText(0, 0, 0, 0, 0);
	}
}

WORD __fastcall UISkillDescGetNameStringIndex(int nSkill)
{
	if (nSkill < 156)
		return (WORD)(nSkill * 4 + 4373);
	if (nSkill >= 217 && nSkill <= 220)
		return (WORD)(nSkill * 4 + 4129);
	return 4373;
}
