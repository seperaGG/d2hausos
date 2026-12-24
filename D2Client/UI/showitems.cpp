#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\showitems.cpp"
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

static SHOWITEM sgatShowItem[32];
static int sgnNumShowItems;

int __fastcall UIShowItemsPlaceBox(int *pnLeft, int *pnTop, int *pnRight, int *pnBottom, int nTry, int nMaxX, int nMinX);

int __fastcall UIShowItemsPlaceBox(int *pnLeft, int *pnTop, int *pnRight, int *pnBottom, int nTry, int nMaxX, int nMinX)
{
	int nLeft, nTop;
	int nMove;
	BOOL fAcross, fDown;
	int i;
	int nMaxY;

	nMaxY = gnScreenHeight - 48;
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
	if (*pnBottom >= nMaxY)
	{
		nMove = *pnBottom - nMaxY;
		*pnBottom -= nMove;
		*pnTop -= nMove;
	}
#line 71
	D2ASSERT(sgnNumShowItems < MAX_SHOW_ITEMS);
	for (i = 0; i < sgnNumShowItems; i++)
	{
		nLeft = *pnLeft;
		nTop = *pnTop;
		fAcross = nLeft <= sgatShowItem[i].nRight && *pnRight >= sgatShowItem[i].nLeft;
		fDown = nTop <= sgatShowItem[i].nBottom && *pnBottom >= sgatShowItem[i].nTop;
		if (fAcross && fDown)
		{
			if (nTry > 6)
			{
				if ((*pnRight - nLeft) / 2 && nLeft >= nMaxX)
					nMove = sgatShowItem[i].nLeft - *pnRight - 1;
				else
					nMove = sgatShowItem[i].nRight - nLeft + 1;
				*pnLeft = nLeft + nMove;
				*pnRight += nMove;
				return 0;
			}
			if ((*pnBottom - nTop) / 2 && nTop <= nMaxY)
				nMove = sgatShowItem[i].nTop - *pnBottom - 3;
			else
				nMove = sgatShowItem[i].nBottom - nTop + 5;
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
	int nTry;
	int i;
	BOOL fFree;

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
			ptShow = &sgatShowItem[sgnNumShowItems];
			ptShow->ptItem = ptItem;
			if (dwPerspective)
			{
				dwX = UnitGetXFixed(ptItem);
				dwY = UnitGetYFixed(ptItem);
				if (!D2GfxScaleTestPerspectiveRange(dwX, dwY))
					continue;
				D2GfxScaleProjectPoint(dwX, dwY, 0, &nScreenX, &nScreenY);
				switch (ScrollGetSplit())
				{
				case 1:
					nScreenX -= gnScreenWidth / 4;
					break;
				case 2:
					nScreenX += gnScreenWidth / 4;
					break;
				}
				nLeft = nScreenX;
				nBottom = nScreenY;
			}
			else
			{
				nLeft = (int)UnitGetScreenX(ptItem) - ScrollGetOffsetX();
				nBottom = -16 - ScrollGetOffsetY() + (int)UnitGetScreenY(ptItem);
			}
			nMinX = 0;
			nMaxX = gnScreenWidth;
			switch (ScrollGetSplit())
			{
			case 2:
				nMinX = gnScreenWidth / 2;
				break;
			case 1:
				nMaxX = gnScreenWidth / 2 - 32;
				break;
			}
			if (nLeft < nMinX || nLeft > nMaxX || nBottom < -8 || nBottom > gnScreenHeight - 16)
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
				sgnNumShowItems++;
			}
			else
			{
				if (!fOver && ptItem == ptSelected)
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
					case 8:
						dwColor = 8;
						break;
					case 7:
						dwColor = 4;
						break;
					case 5:
						dwColor = 2;
						break;
					default:
#line 261
						if (ITEMSDataTestFlagsDebug(ptItem, 2048) && ITEMSGetTypeHasInv(ptItem) && ITEMSGetTypeGemSockets(ptItem) > 0)
							dwColor = 5;
#line 269
						else if (ITEMSDataTestFlagsDebug(ptItem, 4194304))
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
	}
	for (i = 0; i < sgnNumShowItems; i++)
		D2WinFontDrawBoxedText((WORD *)sgatShowItem[i].wszName, sgatShowItem[i].nLeft, sgatShowItem[i].nBottom, sgatShowItem[i].dwRectColor, sgatShowItem[i].dwRectMode, sgatShowItem[i].dwColor);
	if (!fOver)
	{
		SelectClear();
		D2WinFontSetHoverText(0, 0, 0, 0, 0);
	}
}

static Unicode sgwszSkillLabel[256];
static Unicode sgwszSkillDescSpace[8];

WORD __fastcall UISkillDescGetNameStringIndex(int nSkill, int nKind)
{
	WORD nIndex;
	WORD nString;

	nString = 4373;
	if (nSkill < 156)
	{
		nIndex = (WORD)(nSkill * 4);
		nString = (WORD)(nKind + nIndex + 10183);
		D2LangUnicodetoUnicode(sgwszSkillDescSpace, " ", 8);
		D2LangUnicodestrcpy(sgwszSkillLabel, (const WORD *)D2LangStrGetStringByIndex(nString));
		if (!Unicode::strcmp((const Unicode *)sgwszSkillLabel, sgwszSkillDescSpace))
			nString = (WORD)(nKind + nIndex + 4373);
		return nString;
	}
	if (nSkill >= 221 && nSkill < 281)
		return (WORD)(nSkill * 4 + nKind + 21154);
	if (nSkill >= 217 && nSkill <= 220)
		return (WORD)(nSkill * 4 + nKind + 4129);
	return nString;
}
