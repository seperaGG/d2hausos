#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Win\\Src\\D2WinButton.cpp"
#include "D2Win.h"
#include "D2sound.h"
#include "Macros.h"

BOOL __fastcall D2WinButtonDraw(D2WINBUTTON *ptBtnData);
static BOOL __stdcall D2WinButtonMouseDown(_PARAMS *ptMsg);
static BOOL __stdcall D2WinButtonMouseUp(_PARAMS *ptMsg);
static BOOL __stdcall D2WinButtonKey(_PARAMS *ptMsg);

D2WINBUTTON * __fastcall D2WinButtonCreate(int nX, int nY, int nWidth, int nHeight, HCELFILE hCelFile, PFNWINMSG pfnCallback, DWORD dwKey, int nFirstCel, DWORD dwButtonFlags, DWORD dwStringId, PFNWINMSG pfnHover)
{
	D2WINBUTTON *ptBtnData;
	int nCelsX, nCelsY;

#line 36
	ptBtnData = (D2WINBUTTON *)D2ALLOC2(sizeof(D2WINBUTTON));
	memset(ptBtnData, 0, sizeof(D2WINBUTTON));
	ptBtnData->eType = D2WIN_BUTTON;
	ptBtnData->dwFlags |= gdwBitMasks[0];
	ptBtnData->dwFlags |= gdwBitMasks[2];
	ptBtnData->nX = nX;
	ptBtnData->nY = nY;
	ptBtnData->hCelFile = hCelFile;
	ptBtnData->nWidth = nWidth;
	ptBtnData->nHeight = nHeight;
	ptBtnData->pfnDraw = (PFNWINCONTROL)D2WinButtonDraw;
	ptBtnData->pfnMouseDown = D2WinButtonMouseDown;
	ptBtnData->pfnMouseUp = D2WinButtonMouseUp;
	ptBtnData->pfnChar = 0;
	if (dwKey)
		ptBtnData->pfnKey = D2WinButtonKey;
	else
		ptBtnData->pfnKey = NULL;
	ptBtnData->pfnCallback = pfnCallback;
	ptBtnData->dwKey = dwKey;
	ptBtnData->ptNextChild = 0;
	ptBtnData->fPressed = FALSE;
	ptBtnData->fMouseInside = FALSE;
	ptBtnData->dwButtonFlags = dwButtonFlags;
	ptBtnData->nFirstCel = nFirstCel;
	if (dwStringId)
	{
		Unicode::strcpy(ptBtnData->wszText, StrGetStringByIndex(dwStringId));
	}
	nCelsX = (nWidth + 255) >> 8;
	nCelsY = (nHeight + 255) >> 8;
	ptBtnData->nCelsPerState = nCelsX * nCelsY;
	ptBtnData->nDisabledCel = (ptBtnData->dwButtonFlags & 32) ? nCelsX * nCelsY * 2 : 0;
	ptBtnData->pfnHover = pfnHover;
	ptBtnData->fLastHover = FALSE;
	ptBtnData->dwSecondStringId = 0;
	D2WinMainAddChild(ptBtnData);
	return ptBtnData;
}

DWORD __fastcall D2WinButtonDestroy(void *hChild)
{
	D2WINBUTTON *ptBtnData;

	ptBtnData = (D2WINBUTTON *)hChild;
#line 89
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	return D2WinMainFreeChild(ptBtnData);
}

BOOL __fastcall D2WinButtonIsPressed(void *hChild)
{
	D2WINBUTTON *ptBtnData;

	ptBtnData = (D2WINBUTTON *)hChild;
#line 101
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	if (ptBtnData->fPressed && ptBtnData->fMouseInside)
		return TRUE;
	return FALSE;
}

void __fastcall D2WinButtonSetPressed(void *hChild, BOOL fPressed)
{
	D2WINBUTTON *ptBtnData;

	ptBtnData = (D2WINBUTTON *)hChild;
#line 114
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	ptBtnData->fPressed = fPressed;
	ptBtnData->fMouseInside = fPressed;
}

void __fastcall D2WinButtonSetTextUnicode(void *hChild, DWORD dwFont, const Unicode *pwszText, DWORD dwColor)
{
	D2WINBUTTON *ptBtnData;

	ptBtnData = (D2WINBUTTON *)hChild;
#line 132
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	ptBtnData->dwFont = dwFont;
	ptBtnData->dwColor = dwColor;
	Unicode::strcpy(ptBtnData->wszText, pwszText);
}

void __fastcall D2WinButtonSetText(void *hChild, DWORD dwFont, DWORD dwStringId, DWORD dwColor)
{
	D2WINBUTTON *ptBtnData;

	ptBtnData = (D2WINBUTTON *)hChild;
#line 150
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	ptBtnData->dwFont = dwFont;
	ptBtnData->dwColor = dwColor;
	Unicode::strcpy(ptBtnData->wszText, StrGetStringByIndex(dwStringId));
}

void __fastcall D2WinButtonSetRect(void *hChild, int nX, int nY, int nWidth, int nHeight)
{
	D2WINBUTTON *ptBtnData;

	ptBtnData = (D2WINBUTTON *)hChild;
#line 171
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	ptBtnData->nX = nX;
	ptBtnData->nY = nY;
	ptBtnData->nWidth = nWidth;
	ptBtnData->nHeight = nHeight;
}

void __fastcall D2WinButtonClick(_PARAMS *ptMsg)
{
	D2WINBUTTON *ptBtnData;
	_PARAMS tMsg;

	ptBtnData = (D2WINBUTTON *)ptMsg->window;
#line 188
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	if (ptBtnData->pfnMouseDown)
	{
		ptBtnData->nClickFrames = 1;
		ptBtnData->pfnMouseDown(ptMsg);
		if (ptBtnData->pfnMouseUp)
		{
			tMsg.window = ptMsg->window;
			sgtWindowData.deadChildrenLocked++;
			ptBtnData->pfnMouseUp(&tMsg);
			sgtWindowData.deadChildrenLocked--;
		}
	}
}

void __fastcall D2WinButtonSetFirstCel(void *hChild, int nFirstCel)
{
	D2WINBUTTON *ptBtnData;

	ptBtnData = (D2WINBUTTON *)hChild;
#line 214
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	ptBtnData->nFirstCel = nFirstCel;
}

BOOL __fastcall D2WinButtonOnWheel(D2WINBUTTON *ptBtnData, int nDelta)
{
#line 226
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	if ((ptBtnData->dwFlags & gdwBitMasks[0]) && (ptBtnData->dwFlags & gdwBitMasks[2]) && !ptBtnData->fPressed && !ptBtnData->fMouseInside)
	{
		if ((nDelta > 0 && (ptBtnData->dwButtonFlags & 8)) || (nDelta < 0 && (ptBtnData->dwButtonFlags & 16)))
		{
			_PARAMS tMsg = { 0 };

			tMsg.window = (D2WINCONTROL *)ptBtnData;
			if (ptBtnData->pfnCallback)
			{
				sgtWindowData.deadChildrenLocked++;
				ptBtnData->pfnCallback(&tMsg);
				sgtWindowData.deadChildrenLocked--;
			}
			return FALSE;
		}
	}
	return FALSE;
}

static inline BOOL D2WinButtonTestFlag(D2WINBUTTON *ptBtnData, int nBit)
{
	if (ptBtnData->dwFlags & gdwBitMasks[nBit])
		return TRUE;
	return FALSE;
}

static inline BOOL D2WinButtonHitTest(D2WINBUTTON *ptBtnData, int nX, int nY)
{
	int nBottom = ptBtnData->nY;

	if (nX >= ptBtnData->nX && nY >= nBottom - ptBtnData->nHeight && nX < ptBtnData->nWidth + ptBtnData->nX && nY < nBottom)
		return TRUE;
	return FALSE;
}

void __fastcall D2WinButtonSetSecondText(void *hChild, DWORD dwStringId)
{
	D2WINBUTTON *ptBtnData;

	ptBtnData = (D2WINBUTTON *)hChild;
#line 256
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	ptBtnData->dwSecondStringId = dwStringId;
}

BOOL __fastcall D2WinButtonDraw(D2WINBUTTON *ptBtnData)
{
	D2CELCONTEXT tCelContext;
	_PARAMS tMsg;
	DWORD dwDrawMode;
	int nCel;
	int nRows, nCols;
	int nRow, nCol;
	int nY;
	int nLeft;
	int nTextOffset;
	int nFontHeight;
	int nTextX, nTextY;
	int nSecondX, nSecondY;
	int nHalf;

#line 333
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	nCel = ptBtnData->nFirstCel;
	if (D2WinButtonTestFlag(ptBtnData, 2) && D2WinButtonTestFlag(ptBtnData, 0))
	{
		if (ptBtnData->fPressed)
		{
			if (ptBtnData->dwButtonFlags & 3)
			{
				ptBtnData->fMouseInside = TRUE;
			}
			else
			{
				ptBtnData->fMouseInside = D2WinButtonHitTest(ptBtnData, sgtWindowData.tMouse.x, sgtWindowData.tMouse.y);
			}
		}
		if ((ptBtnData->fPressed && ptBtnData->fMouseInside) || ptBtnData->nClickFrames)
			nCel += ptBtnData->nCelsPerState;
	}
	else
		nCel += ptBtnData->nDisabledCel;
	if (ptBtnData->hCelFile && D2WinButtonTestFlag(ptBtnData, 2))
	{
		dwDrawMode = (D2WinButtonTestFlag(ptBtnData, 0) || (ptBtnData->dwButtonFlags & 32)) ? 5 : 1;
		nY = ptBtnData->nY - ptBtnData->nHeight + 1;
		nLeft = ptBtnData->nX;
		nCols = (ptBtnData->nWidth + 255) >> 8;
		nRows = ((ptBtnData->nHeight + 255) >> 8) - 1;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = ptBtnData->hCelFile;
		tCelContext.dwDirection = 0;
		for (nRow = 0; nRow < nRows; nRow++)
		{
			for (nCol = 0; nCol < nCols; nCol++)
			{
				tCelContext.dwFrame = nCel + nRow * 4 + nCol;
				D2GfxScaleDrawCel(&tCelContext, nLeft + nCol * 256, nY + (nRow + 1) * 256, -1, dwDrawMode, 0);
			}
		}
		if (nRows >= 0)
		{
			for (nCol = 0; nCol < nCols; nCol++)
			{
				tCelContext.dwFrame = nCel + nRows * 4 + nCol;
				D2GfxScaleDrawCel(&tCelContext, nLeft + nCol * 256, ptBtnData->nY, -1, dwDrawMode, 0);
			}
		}
		if (ptBtnData->nHeight >= 35)
		{
			ptBtnData->dwFont = 9;
			nTextOffset = 4;
		}
		else if (ptBtnData->nHeight == 25)
		{
			ptBtnData->dwFont = 10;
			nTextOffset = 2;
		}
		else if (ptBtnData->nHeight > 20)
		{
			ptBtnData->dwFont = 10;
			nTextOffset = 2;
		}
		else
		{
			ptBtnData->dwFont = 10;
			nTextOffset = 1;
		}
		ptBtnData->dwColor = 0;
		if (ptBtnData->wszText[0])
		{
			D2WinFontSet(ptBtnData->dwFont);
			nFontHeight = (int)D2WinFontGetHeight();
			nHalf = (ptBtnData->nWidth - D2WinFontGetTextWidth(ptBtnData->wszText)) / 2;
			if (nHalf < 0)
				nHalf = 0;
			nTextX = ptBtnData->nX + nHalf;
			nTextY = ptBtnData->nY - (ptBtnData->nHeight - nFontHeight) / 2 + nTextOffset;
			if ((ptBtnData->fPressed && ptBtnData->fMouseInside) || ptBtnData->nClickFrames)
			{
				nTextX -= 2;
				nTextY += 2;
			}
			if (ptBtnData->dwButtonFlags & 64)
			{
				nHalf = (ptBtnData->nWidth - D2WinFontGetTextWidth(ptBtnData->wszText)) / 2;
				if (nHalf < 0)
					nHalf = 0;
				nTextX = ptBtnData->nX + nHalf;
				nTextY = ptBtnData->nY - (ptBtnData->nHeight - nFontHeight) / 3 * 2;
				nHalf = (ptBtnData->nWidth - D2WinFontGetTextWidth(StrGetStringByIndex(ptBtnData->dwSecondStringId))) / 2;
				if (nHalf < 0)
					nHalf = 0;
				nSecondX = ptBtnData->nX + nHalf;
				nTextY += nTextOffset;
				nSecondY = ptBtnData->nY - (ptBtnData->nHeight - nFontHeight) / 3 + nTextOffset;
				if ((ptBtnData->fPressed && ptBtnData->fMouseInside) || ptBtnData->nClickFrames)
				{
					nTextX -= 2;
					nTextY += 2;
					nSecondX -= 2;
					nSecondY += 2;
				}
				D2WinFontDrawTextWithMode(StrGetStringByIndex(ptBtnData->dwSecondStringId), nSecondX, nSecondY, ptBtnData->dwColor, 0, 4);
			}
			D2WinFontDrawTextWithMode(ptBtnData->wszText, nTextX, nTextY, ptBtnData->dwColor, 0, 4);
		}
	}
	if (ptBtnData->nClickFrames == 2)
	{
		ptBtnData->nClickFrames = 0;
		ptBtnData->fMouseInside = TRUE;
	}
	else if (ptBtnData->nClickFrames)
	{
		ptBtnData->nClickFrames++;
	}
	if (ptBtnData->pfnHover)
	{
		if (D2WinMainGetInputChild())
		{
			ptBtnData->fLastHover = FALSE;
		}
		else
		{
			ptBtnData->fLastHover = D2WinButtonHitTest(ptBtnData, sgtWindowData.tMouse.x, sgtWindowData.tMouse.y);
		}
		tMsg.window = ptBtnData;
		tMsg.dwLParam = ptBtnData->fLastHover;
		sgtWindowData.deadChildrenLocked++;
		ptBtnData->pfnHover(&tMsg);
		sgtWindowData.deadChildrenLocked--;
	}
	return TRUE;
}

static BOOL __stdcall D2WinButtonMouseDown(_PARAMS *ptMsg)
{
	D2WINBUTTON *ptBtnData;
	DWORD dwButtonFlags;
	BOOL fPress = TRUE;

	ptBtnData = (D2WINBUTTON *)ptMsg->window;
#line 508
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	if (!D2WinButtonTestFlag(ptBtnData, 2) || !D2WinButtonTestFlag(ptBtnData, 0))
		return FALSE;
	dwButtonFlags = ptBtnData->dwButtonFlags;
	if (dwButtonFlags & 2)
	{
		ptBtnData->fPressed = !ptBtnData->fPressed;
		ptBtnData->fMouseInside = !ptBtnData->fMouseInside;
	}
	else if (ptBtnData->fPressed && ptBtnData->fMouseInside)
		fPress = FALSE;
	else
	{
		ptBtnData->fPressed = TRUE;
		ptBtnData->fMouseInside = TRUE;
	}
	if (fPress)
	{
		if (!(dwButtonFlags & 4))
			D2SoundFastPlay("data\\global\\sfx\\cursor\\button.wav");
		if ((ptBtnData->dwButtonFlags & 3) && ptBtnData->pfnCallback)
		{
#line 544
			D2ASSERT(sgtWindowData.deadChildrenLocked > 0);
			ptBtnData->pfnCallback(ptMsg);
		}
	}
	return TRUE;
}

static BOOL __stdcall D2WinButtonMouseUp(_PARAMS *ptMsg)
{
	D2WINBUTTON *ptBtnData;
	BOOL fResult;

	ptBtnData = (D2WINBUTTON *)ptMsg->window;
#line 561
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	fResult = FALSE;
	ptBtnData->dwFlags |= gdwBitMasks[1];
	if (!D2WinButtonTestFlag(ptBtnData, 2) || !D2WinButtonTestFlag(ptBtnData, 0))
	{
		ptBtnData->dwFlags &= gdwInvBitMasks[1];
		return FALSE;
	}
	if (!(ptBtnData->dwButtonFlags & 3))
	{
		ptBtnData->fPressed = FALSE;
		if (ptBtnData->fMouseInside && ptBtnData->pfnCallback)
		{
#line 578
			D2ASSERT(sgtWindowData.deadChildrenLocked > 0);
			fResult = ptBtnData->pfnCallback(ptMsg);
		}
		ptBtnData->fMouseInside = FALSE;
	}
	ptBtnData->dwFlags &= gdwInvBitMasks[1];
	return fResult;
}

static BOOL __stdcall D2WinButtonKey(_PARAMS *ptMsg)
{
	D2WINBUTTON *ptBtnData;
	BOOL fResult;
	_PARAMS tMsg;

	ptBtnData = (D2WINBUTTON *)ptMsg->window;
#line 600
	D2ASSERT(ptBtnData->eType == D2WIN_BUTTON);
	fResult = FALSE;
	if (ptMsg->dwMessage != WM_CHAR) {
		if (ptBtnData->dwKey == ptMsg->dwWParam && ptBtnData->pfnMouseDown)
		{
			ptBtnData->nClickFrames = 1;
#line 610
			D2ASSERT(sgtWindowData.deadChildrenLocked > 0);
			fResult = ptBtnData->pfnMouseDown(ptMsg);
			if (ptBtnData->pfnMouseUp)
			{
				tMsg.window = ptMsg->window;
				sgtWindowData.deadChildrenLocked++;
				ptBtnData->pfnMouseUp(&tMsg);
				sgtWindowData.deadChildrenLocked--;
			}
		}
	}
	return fResult;
}
