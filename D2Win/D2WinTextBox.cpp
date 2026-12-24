#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Win\\Src\\D2WinTextBox.cpp"
#include "D2Win.h"
#include "Macros.h"

void __fastcall D2WinFontDrawTextWindow(const Unicode *pwszText, int nX, int nY, DWORD dwColor, int nOffset, int nWidth);
void __fastcall D2WinFontDrawTextInBox(const Unicode *pwszText, int nX, int nY, int nWidth, DWORD dwRectColor, DWORD dwRectMode, DWORD dwColor);

BOOL __fastcall D2WinClearTextBox(void *hChild);
BOOL __fastcall D2WinTextBoxAddColorLineUnicode(D2WINTEXTBOX *hChild, const Unicode *pwszText, DWORD dwColor, BYTE bBroken);
BOOL __fastcall D2WinTextBoxSetColumnText(void *hChild, const Unicode *pwszText, int nLine, int nColumn);
BOOL __fastcall D2WinTextBoxDraw(D2WINTEXTBOX *ptChild);
static BOOL __stdcall D2WinTextBoxMouseDown(_PARAMS *pParams);
static BOOL __stdcall D2WinTextBoxOnKey(_PARAMS *pParams);
void __fastcall D2WinChildSetVisible(void *hChild, BOOL fVisible);

int __fastcall D2WinTextBoxGetVisibleLines(void *hChild);

static int sgnTextBoxLineGap = 4;

static void __fastcall sTextBoxSetLineGap(DWORD dwFont)
{
	if (StrGetUseLanguage() == 7)
	{
		DWORD dwOldFont = D2WinFontSet(dwFont);
		if ((int)D2WinFontGetHeight() > 13)
			sgnTextBoxLineGap = 8;
		else
			sgnTextBoxLineGap = (int)D2WinFontGetHeight() > 7 ? 7 : 6;
		D2WinFontSet(dwOldFont);
	}
	else if (StrGetUseLanguage() == 9)
	{
		DWORD dwOldFont = D2WinFontSet(dwFont);
		if ((int)D2WinFontGetHeight() > 13)
			sgnTextBoxLineGap = 8;
		else
			sgnTextBoxLineGap = (int)D2WinFontGetHeight() > 7 ? 7 : 6;
		D2WinFontSet(dwOldFont);
	}
}

D2WINTEXTBOX * __fastcall D2WinTextBoxCreate(int nX, int nY, int nWidth, int nHeight, int nMarginX, int nMarginY, HCELFILE hCelFile, PFNWINMSG pfnCallback, DWORD dwTextFlags, D2WINFONTDESC *ptFont, D2WINTEXTBOXBAR *ptBar)
{
	D2WINTEXTBOX *ptTextData;
	int nPage;

#line 76
	ptTextData = (D2WINTEXTBOX *)D2ALLOC2(sizeof(D2WINTEXTBOX));
	memset(ptTextData, 0, sizeof(D2WINTEXTBOX));
	if ((dwTextFlags & TEXTBOX_SCROLLBAR) && !ptBar)
		nWidth -= 26;
	if (dwTextFlags & TEXTBOX_SELECT)
		dwTextFlags |= TEXTBOX_NOWRAP;
	ptTextData->eType = D2WIN_TEXTBOX;
	ptTextData->dwFlags |= gdwBitMasks[0];
	ptTextData->dwFlags |= gdwBitMasks[2];
	ptTextData->dwTextBoxFlags = dwTextFlags;
	ptTextData->hCelFile = hCelFile;
	ptTextData->nX = nX;
	ptTextData->nY = nY;
	ptTextData->nWidth = nWidth;
	ptTextData->nHeight = nHeight;
	ptTextData->nTextMarginX = nMarginX;
	ptTextData->nTextMarginY = nMarginY;
	ptTextData->pfnDraw = (PFNWINCONTROL)D2WinTextBoxDraw;
	ptTextData->pfnMouseDown = D2WinTextBoxMouseDown;
	ptTextData->pfnMouseUp = NULL;
	ptTextData->pfnChar = NULL;
	if (dwTextFlags & TEXTBOX_SELECT)
		ptTextData->pfnKey = D2WinTextBoxOnKey;
	else
		ptTextData->pfnKey = NULL;
	ptTextData->nSelectedNum = -1;
	ptTextData->pfnCallback = pfnCallback;
	ptTextData->ptNextChild = NULL;
	ptTextData->ptTopLine = NULL;
	ptTextData->ptFirstLine = NULL;
	ptTextData->ptLastLine = NULL;
	ptTextData->nNumLines = 0;
	ptTextData->nTopLine = 0;
	ptTextData->nNumColumns = 1;
	if (ptFont)
	{
		ptTextData->tFont.dwFont = ptFont->dwFont;
		ptTextData->tFont.dwColor = ptFont->dwColor;
	}
	else
	{
		ptTextData->tFont.dwFont = 1;
		ptTextData->tFont.dwColor = 0;
	}
	sTextBoxSetLineGap(ptTextData->tFont.dwFont);
	if (dwTextFlags & TEXTBOX_SCROLLBAR)
	{
		ptTextData->hCelFile = NULL;
		if (ptBar)
		{
			nX = ptBar->nX;
			nY = ptBar->nY;
			nHeight = ptBar->nHeight;
		}
		else
		{
			nX += nWidth + 8;
			nY -= 2;
			nHeight -= 16;
		}
		ptTextData->ptScrollbar = D2WinScrollbarCreate(nX, nY, 10, nHeight, hCelFile, NULL);
		D2WinScrollbarSetTextBox(ptTextData->ptScrollbar, ptTextData);
		nPage = D2WinTextBoxGetVisibleLines(ptTextData) - 1;
		if (nPage <= 0)
			nPage = 1;
		D2WinScrollbarSetPageStep(ptTextData->ptScrollbar, nPage);
		D2WinMainAddChild(ptTextData);
		return ptTextData;
	}
	ptTextData->ptScrollbar = NULL;
	D2WinMainAddChild(ptTextData);
	return ptTextData;
}

DWORD __fastcall D2WinTextBoxDestroy(void *hChild)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 179
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	if (ptTextData->ptScrollbar)
		D2WinScrollbarDestroy(ptTextData->ptScrollbar);
	D2WinClearTextBox(hChild);
	return D2WinMainFreeChild(ptTextData);
}

BOOL __fastcall D2WinClearTextBox(void *hChild)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	D2WINTEXTLINE *ptNext;
	int nColumn;

	ptTextData = (D2WINTEXTBOX *)hChild;
	if (!hChild)
		return FALSE;
#line 198
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	ptLine = ptTextData->ptFirstLine;
	while (ptLine)
	{
		ptNext = ptLine->ptNext;
		for (nColumn = 0; nColumn < MAX_TEXTBOX_COLUMNS; nColumn++)
		{
			if (ptLine->szText[nColumn])
#line 207
				D2FREE2(ptLine->szText[nColumn]);
		}
#line 209
		D2FREE2(ptLine);
		ptLine = ptNext;
	}
	ptTextData->ptTopLine = NULL;
	ptTextData->ptFirstLine = NULL;
	ptTextData->ptLastLine = NULL;
	ptTextData->nNumLines = 0;
	ptTextData->nTopLine = 0;
	return TRUE;
}

BOOL __fastcall D2WinTextBoxSetLineSpacing(void *hChild, int nBrokenSpacing, int nSpacing)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 226
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	ptTextData->nBrokenLineSpacing = nBrokenSpacing;
	ptTextData->nLineSpacing = nSpacing;
	return TRUE;
}

BOOL __fastcall D2WinTextBoxAddLineUTF(D2WINTEXTBOX *hChild, const char *pszText)
{

#line 241
	D2ASSERT(hChild);
	Unicode wszText[256];
	Unicode::win2Unicode(wszText, pszText, 256);
	return D2WinTextBoxAddColorLineUnicode(hChild, wszText, 4, 0);
}

BOOL __fastcall D2WinTextBoxAddColorLineUTF(D2WINTEXTBOX *hChild, const char *pszText, DWORD dwColor)
{

	Unicode wszText[256];
#line 256
	D2ASSERT(hChild);
	Unicode::win2Unicode(wszText, pszText, 256);
	return D2WinTextBoxAddColorLineUnicode(hChild, wszText, dwColor, 0);
}

BOOL __fastcall D2WinTextBoxAddLineUnicode(D2WINTEXTBOX *hChild, const Unicode *pwszText)
{
	return D2WinTextBoxAddColorLineUnicode(hChild, pwszText, 4, 0);
}

static inline int sTextBoxGetVisibleLines(D2WINTEXTBOX *ptTextData)
{
	int nHeight;
	int nLineHeight;

#line 603
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	D2WinFontSet(ptTextData->tFont.dwFont);
	nHeight = ptTextData->nHeight - ptTextData->nTextMarginY * 2;
	nLineHeight = (int)D2WinFontGetHeight();
	sTextBoxSetLineGap(ptTextData->tFont.dwFont);
	return (nHeight - nLineHeight) / ((int)D2WinFontGetHeight() + sgnTextBoxLineGap) + 1;
}

static inline BOOL D2WinTextBoxIsFull(D2WINTEXTBOX *ptTextData)
{
	D2WINTEXTLINE *ptLine;
	int nLines;
	int nHeight;
	int nLineHeight;
	int nValue;

#line 861
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	nLines = 0;
	for (ptLine = ptTextData->ptTopLine; ptLine; ptLine = ptLine->ptNext)
		nLines++;
	D2WinFontSet(ptTextData->tFont.dwFont);
	nHeight = ptTextData->nHeight - ptTextData->nTextMarginY * 2;
	nLineHeight = (int)D2WinFontGetHeight();
	sTextBoxSetLineGap(ptTextData->tFont.dwFont);
	if (nLines <= (nHeight - nLineHeight) / ((int)D2WinFontGetHeight() + sgnTextBoxLineGap) + 1)
		return FALSE;
	if (ptTextData->ptScrollbar)
	{
		nValue = D2WinScrollbarGetValue(ptTextData->ptScrollbar);
		if (nValue != D2WinScrollbarGetMaxValue(ptTextData->ptScrollbar))
			return FALSE;
	}
	return TRUE;
}

static inline BOOL D2WinTextBoxAddBrokenLine(D2WINTEXTBOX *ptTextData, const Unicode *pwszText, DWORD dwColor)
{
	Unicode *pwszBuffer;
	Unicode *pwszHead;
	Unicode *pwszTail;
	Unicode *pwszChar;
	Unicode *pwszSpace;
	int nWidth;
	int nLength;
	int nHead;

#line 1100
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	nWidth = ptTextData->nWidth - ptTextData->nTextMarginX * 2;
#line 1108
	pwszBuffer = (Unicode *)SMemAlloc(1024 * sizeof(Unicode), D2_THIS_FILE, __LINE__, 0);
	Unicode::strcpy(pwszBuffer, (const Unicode *)pwszText);
	nHead = 0;
	nLength = Unicode::strlen(pwszBuffer);
	pwszChar = pwszBuffer;
	pwszSpace = NULL;
	while (nHead < nLength)
	{
		if (*pwszChar == ' ')
			pwszSpace = pwszChar;
		if (D2WinFontGetTextWidthN(pwszText, nHead + 1) >= nWidth)
		{
			if (pwszSpace)
			{
				nHead = pwszSpace - pwszBuffer;
				pwszChar = pwszSpace;
			}
			break;
		}
		nHead++;
		pwszChar++;
	}
#line 1140
	pwszHead = (Unicode *)SMemAlloc(1024 * sizeof(Unicode), D2_THIS_FILE, __LINE__, 0);
	pwszTail = (Unicode *)SMemAlloc(1024 * sizeof(Unicode), D2_THIS_FILE, __LINE__, 0);
	Unicode::strncpy(pwszHead, pwszBuffer, nHead);
	pwszHead[nHead] = 0;
	Unicode::strncpy(pwszTail, pwszChar, nLength - nHead);
	pwszTail[nLength - nHead] = 0;
#line 1148
	SMemFree(pwszBuffer, D2_THIS_FILE, __LINE__, 0);
	D2WinTextBoxAddColorLineUnicode(ptTextData, pwszHead, dwColor, 1);
	D2WinTextBoxAddColorLineUnicode(ptTextData, pwszTail, dwColor, 0);
#line 1153
	SMemFree(pwszHead, D2_THIS_FILE, __LINE__, 0);
	SMemFree(pwszTail, D2_THIS_FILE, __LINE__, 0);
	return TRUE;
}

BOOL __fastcall D2WinTextBoxAddColorLineUnicode(D2WINTEXTBOX *hChild, const Unicode *pwszText, DWORD dwColor, BYTE bBroken)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	Unicode *pwszStart;
	BOOL fMoved;
	int nWidth;
	int nValue;
	int nColumn;

	ptTextData = hChild;
#line 277
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	Unicode wszText[1024];
	Unicode::strcpy(wszText, pwszText);
	pwszStart = wszText;
	while (*pwszStart && pwszStart->isWhitespace())   /* FIT: isWhitespace() for the inline size */
		pwszStart++;
	nWidth = ptTextData->nWidth - ptTextData->nTextMarginX * 2;
	D2WinFontSet(ptTextData->tFont.dwFont);
	if (!(ptTextData->dwTextBoxFlags & TEXTBOX_NOWRAP) && D2WinFontGetTextWidthN(pwszStart, 255) >= nWidth)
		return D2WinTextBoxAddBrokenLine(ptTextData, pwszStart, dwColor);
#line 305
	ptLine = (D2WINTEXTLINE *)D2ALLOC2(sizeof(D2WINTEXTLINE));
	ptLine->szText[0] = (Unicode *)D2ALLOC2(Unicode::strlen(pwszStart) * 2 + 2);
	Unicode::strcpy(ptLine->szText[0], pwszStart);
	for (nColumn = 1; nColumn < MAX_TEXTBOX_COLUMNS; nColumn++)
		ptLine->szText[nColumn] = NULL;
	ptLine->dwColor = dwColor;
	ptLine->bBroken = bBroken;
	ptLine->ptNext = NULL;
	fMoved = FALSE;
	if (!ptTextData->ptFirstLine)
	{
		ptTextData->ptFirstLine = ptLine;
		ptTextData->ptLastLine = ptLine;
		ptTextData->ptTopLine = ptLine;
		ptTextData->nNumLines++;
	}
	else
	{
		ptTextData->ptLastLine->ptNext = ptLine;
		ptTextData->ptLastLine = ptLine;
		ptTextData->nNumLines++;
		if (D2WinTextBoxIsFull(ptTextData))
		{
			fMoved = TRUE;
			ptTextData->ptTopLine = ptTextData->ptTopLine->ptNext;
			ptTextData->nTopLine++;
		}
	}
	if (ptTextData->ptScrollbar)
	{
		nValue = D2WinScrollbarGetValue(ptTextData->ptScrollbar);
		D2WinScrollbarSetMaxValue(ptTextData->ptScrollbar, ptTextData->nNumLines - sTextBoxGetVisibleLines(ptTextData));
		D2WinScrollbarSetValue(ptTextData->ptScrollbar, fMoved ? ptTextData->nTopLine : nValue);
	}
	return TRUE;
}

BOOL __fastcall D2WinTextBoxAddLines(void *hChild, const Unicode *pwszText, int nCount, DWORD dwColor, BYTE bBroken)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	DWORD dwBytes;
	int nColumn;
	int i;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 369
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	dwBytes = Unicode::strlen(pwszText) * 2 + 2;
	for (i = 0; i < nCount; i++)
	{
#line 377
		ptLine = (D2WINTEXTLINE *)D2ALLOC2(sizeof(D2WINTEXTLINE));
		ptLine->szText[0] = (Unicode *)D2ALLOC2(dwBytes);
		Unicode::strcpy(ptLine->szText[0], pwszText);
		for (nColumn = 1; nColumn < MAX_TEXTBOX_COLUMNS; nColumn++)
			ptLine->szText[nColumn] = NULL;
		ptLine->dwColor = dwColor;
		ptLine->bBroken = bBroken;
		ptLine->ptNext = NULL;
		if (!ptTextData->ptFirstLine)
			ptTextData->ptFirstLine = ptLine;
		else
			ptTextData->ptLastLine->ptNext = ptLine;
		ptTextData->ptLastLine = ptLine;
		ptTextData->nNumLines++;
	}
	if (ptTextData->ptScrollbar)
		D2WinScrollbarSetMaxValue(ptTextData->ptScrollbar, ptTextData->nNumLines - sTextBoxGetVisibleLines(ptTextData));
	return TRUE;
}

BOOL __fastcall D2WinTextBoxAddColumnTextUTF(void *hChild, const char *pszText, int nLine, int nColumn)
{
	Unicode wszText[1024];

	Unicode::win2Unicode(wszText, pszText, 1024);
	return D2WinTextBoxSetColumnText(hChild, wszText, nLine, nColumn);
}

BOOL __fastcall D2WinTextBoxAddColumnTextUnicode(void *hChild, const Unicode *pwszText, int nLine, int nColumn)
{
	return D2WinTextBoxSetColumnText(hChild, pwszText, nLine, nColumn);
}

BOOL __fastcall D2WinTextBoxSetColumnText(void *hChild, const Unicode *pwszText, int nLine, int nColumn)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	int n;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 451
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	D2ASSERT(ptTextData->nNumColumns > nColumn);
	Unicode wszText[1024];
	Unicode::strcpy(wszText, pwszText);
	ptLine = ptTextData->ptFirstLine;
	for (n = 0; n < nLine; n++)
	{
		if (!ptLine)
			return TRUE;
		ptLine = ptLine->ptNext;
	}
	if (!ptLine)
		return TRUE;
#line 473
	D2ASSERT(ptLine->szText[ nColumn ] == NULL);
	ptLine->szText[nColumn] = (Unicode *)D2ALLOC2(Unicode::strlen(wszText) * 2 + 2);
	Unicode::strcpy(ptLine->szText[nColumn], wszText);
	return TRUE;
}

void __fastcall D2WinTextBoxClearLine(void *hChild, int nLineNum)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	int i;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 487
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	D2ASSERT(nLineNum <= ptTextData->nNumLines);
	ptLine = ptTextData->ptFirstLine;
	for (i = 0; i < nLineNum; i++)
	{
		if (!ptLine->ptNext)
			break;
		ptLine = ptLine->ptNext;
	}
#line 499
	D2ASSERT(ptLine);
	D2ASSERT(i == nLineNum);
	for (i = 0; i < MAX_TEXTBOX_COLUMNS; i++)
	{
		if (ptLine->szText[i])
		{
#line 507
			D2FREE2(ptLine->szText[i]);
			ptLine->szText[i] = NULL;
		}
	}
}

int __fastcall D2WinTextBoxGetNumLines(void *hChild)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 520
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return ptTextData->nNumLines;
}

int __fastcall D2WinTextBoxGetTop(void *hChild)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 532
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return ptTextData->nTopLine;
}

int __fastcall D2WinTextBoxGetSelectedNum(void *hChild)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 544
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return ptTextData->nSelectedNum;
}

int __fastcall D2WinTextBoxSetSelectedNum(void *hChild, int nLine)
{
	D2WINTEXTBOX *ptTextData;
	int nLast;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 556
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	nLast = ptTextData->nNumLines - 1;
	if (nLine <= -1)
		nLine = -1;
	if (nLine < nLast)
		nLast = nLine;
	ptTextData->nSelectedNum = nLast;
	return nLast;
}

BOOL __fastcall D2WinTextBoxSetTop(void *hChild, int nLine)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	int n;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 571
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	if (nLine >= ptTextData->nNumLines)
		nLine = ptTextData->nNumLines;
	ptLine = ptTextData->ptFirstLine;
	for (n = 0; n < nLine; n++)
	{
		if (!ptLine->ptNext)
			break;
		ptLine = ptLine->ptNext;
	}
	if (ptLine)
	{
		ptTextData->ptTopLine = ptLine;
		ptTextData->nTopLine = nLine;
	}
	if (ptTextData->ptScrollbar)
		D2WinScrollbarSetValue(ptTextData->ptScrollbar, nLine);
	return TRUE;
}

int __fastcall D2WinTextBoxGetVisibleLines(void *hChild)
{
#line 602
	D2ASSERT(hChild);
	return sTextBoxGetVisibleLines((D2WINTEXTBOX *)hChild);
}

const Unicode *__fastcall D2WinTextBoxGetSelectedLine(void *hChild)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	int n;
	int nSel;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 623
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	nSel = ptTextData->nSelectedNum;
	if (nSel == -1 || !(ptTextData->dwTextBoxFlags & TEXTBOX_SELECT))
		return NULL;
	for (ptLine = ptTextData->ptFirstLine, n = 0; ptLine; ptLine = ptLine->ptNext)
	{
		if (nSel == n)
			return ptLine->szText[0];
		n++;
	}
	return NULL;
}

const Unicode *__fastcall D2WinTextBoxGetColumnText(void *hChild, int nLineNum, int nColumnNum)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	int i;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 651
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	D2ASSERT(nLineNum <= ptTextData->nNumLines);
	D2ASSERT(nColumnNum < MAX_TEXTBOX_COLUMNS);
	ptLine = ptTextData->ptFirstLine;
	for (i = 0; i < nLineNum; i++)
	{
		if (!ptLine->ptNext)
			break;
		ptLine = ptLine->ptNext;
	}
#line 664
	D2ASSERT(ptLine);
	D2ASSERT(i == nLineNum);
	return ptLine->szText[nColumnNum];
}

void __fastcall D2WinTextBoxSetNumColumns(void *hChild, int nNumColumns)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 678
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
#line 681
	D2ASSERT(( nNumColumns > 0 ) && ( nNumColumns <= MAX_TEXTBOX_COLUMNS ));
#line 683
	D2ASSERT(ptTextData->nNumColumns <= nNumColumns);
	ptTextData->nNumColumns = nNumColumns;
	if (nNumColumns > 1)
		ptTextData->dwTextBoxFlags |= TEXTBOX_NOWRAP;
}

void __fastcall D2WinTextBoxSetColumnX(void *hChild, int nColumn, int nX)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 696
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
#line 699
	D2ASSERT(( nColumn >= 0 ) && ( nColumn < ptTextData->nNumColumns ));
	ptTextData->anColumnX[nColumn] = nX;
}

void __fastcall D2WinTextBoxSetColumnAlign(void *hChild, int nColumn, DWORD dwAlign)
{
	D2WINTEXTBOX *ptTextData;
	DWORD *pdwAlign;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 709
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
#line 712
	D2ASSERT(nColumn >= 0);
	pdwAlign = ptTextData->adwColumnAlign;
	pdwAlign[nColumn] = dwAlign;
}

int __fastcall D2WinTextBoxGetLastLineNum(void *hChild)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	D2WINTEXTLINE *ptNext;
	int n;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 722
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	n = 0;
	ptLine = ptTextData->ptFirstLine;
	for (; ptLine; ptLine = ptNext)
	{
		ptNext = ptLine->ptNext;
		if (ptNext)
			n++;
	}
	return n;
}

void __fastcall D2WinTextBoxSetVisible(void *hChild, BOOL fVisible)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
	D2WinChildSetVisible((D2WINCONTROL *)hChild, fVisible);
#line 745
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	if (ptTextData->ptScrollbar)
		D2WinChildSetVisible((D2WINCONTROL *)ptTextData->ptScrollbar, fVisible);
}

BOOL __fastcall D2WinTextBoxSetLineColor(void *hChild, int nLineNum, DWORD dwColor)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	int i;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 817
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	if (nLineNum == -1)
	{
		for (ptLine = ptTextData->ptFirstLine; ptLine; ptLine = ptLine->ptNext)
			ptLine->dwColor = dwColor;
		return TRUE;
	}
#line 833
	D2ASSERT(nLineNum <= ptTextData->nNumLines);
	ptLine = ptTextData->ptFirstLine;
	for (i = 0; i < nLineNum; i++)
	{
		if (!ptLine->ptNext)
			break;
		ptLine = ptLine->ptNext;
	}
#line 843
	D2ASSERT(ptLine);
	D2ASSERT(i == nLineNum);
	ptLine->dwColor = dwColor;
	return TRUE;
}

BOOL __fastcall D2WinTextBoxDraw(D2WINTEXTBOX *ptChild)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTLINE *ptLine;
	D2CELCONTEXT tCelContext;
	BYTE bColor;
	int nLeft;
	int nY;
	int nLineHeight;
	int nInnerWidth;
	int nRemain;
	int nStep;
	int nRow;
	int nColumn;
	int nColumnWidth;
	int nX;
	int nTextWidth;
	int nLength;
	int nFit;
	int n;
	DWORD dwColor;

	ptTextData = ptChild;
#line 901
	D2ASSERT(ptChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	if (!(gdwBitMasks[2] & ptTextData->dwFlags) || !(gdwBitMasks[0] & ptTextData->dwFlags))
		return FALSE;
	bColor = (BYTE)D2WinPaletteGetColor(64, 64, 64);
	if (ptTextData->hCelFile)
	{
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = ptTextData->hCelFile;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, ptTextData->nX, ptTextData->nY - 1, -1, 5, 0);
	}
	sTextBoxSetLineGap(ptTextData->tFont.dwFont);
	D2WinFontSet(ptTextData->tFont.dwFont);
	nLeft = ptTextData->nTextMarginX + ptTextData->nX;
	nY = (int)D2WinFontGetHeight() + (ptTextData->nY - ptTextData->nHeight);
	nY += ptTextData->nTextMarginY;
	sTextBoxSetLineGap(ptTextData->tFont.dwFont);
	nLineHeight = (int)D2WinFontGetHeight() + sgnTextBoxLineGap;
	nRemain = ptTextData->nHeight - ptTextData->nTextMarginY * 2;
	nInnerWidth = ptTextData->nWidth - ptTextData->nTextMarginX * 2;
	if ((ptTextData->dwTextBoxFlags & TEXTBOX_MARQUEE) && ptTextData->ptTopLine)
	{
		ptTextData->nScrollOffset += -2;
		if (ptTextData->nScrollOffset < -D2WinFontGetTextWidth(ptTextData->ptTopLine->szText[0]))
			ptTextData->nScrollOffset = nInnerWidth;
	}
	if ((ptTextData->dwTextBoxFlags & TEXTBOX_ROLL) && ptTextData->ptTopLine)
	{
		ptTextData->nScrollOffset += -2;
		if (ptTextData->nScrollOffset < -nLineHeight)
		{
			ptTextData->nScrollOffset = 0;
			ptTextData->ptTopLine = ptTextData->ptTopLine->ptNext;
		}
	}
	ptLine = ptTextData->ptTopLine;
	nRow = 0;
	while (ptLine)
	{
		for (nColumn = 0; nColumn < ptTextData->nNumColumns; nColumn++)
		{
			if (!ptLine->szText[nColumn])
				break;
			nColumnWidth = ptTextData->nWidth;
			if (nColumn < ptTextData->nNumColumns - 1)
				nColumnWidth = ptTextData->anColumnX[nColumn + 1];
			if (ptTextData->anColumnX[nColumn])
			{
				nX = nLeft + ptTextData->anColumnX[nColumn];
				if (nColumn + 1 < ptTextData->nNumColumns)
					nColumnWidth = ptTextData->anColumnX[nColumn + 1] - ptTextData->anColumnX[nColumn];
				else
					nColumnWidth = ptTextData->nWidth - ptTextData->anColumnX[nColumn];
				if (ptTextData->adwColumnAlign[nColumn] & TEXTBOX_CENTER)
				{
					n = (nColumnWidth - D2WinFontGetTextWidth(ptLine->szText[nColumn])) / 2;
					if (n < 0)
						n = 0;
					nX += n;
				}
				else if (ptTextData->adwColumnAlign[nColumn] & TEXTBOX_RIGHT)
				{
					nTextWidth = D2WinFontGetTextWidth(ptLine->szText[nColumn]);
					if (nTextWidth < 0)
						nTextWidth = 0;
					nX = nX + (nColumnWidth - nTextWidth);
				}
			}
			else if (ptTextData->dwTextBoxFlags & TEXTBOX_CENTER)
			{
				n = (ptTextData->nWidth - D2WinFontGetTextWidth(ptLine->szText[0])) / 2;
				if (n < 0)
					n = 0;
				nX = n + ptTextData->nX;
			}
			else if (ptTextData->dwTextBoxFlags & TEXTBOX_RIGHT)
			{
				nTextWidth = D2WinFontGetTextWidth(ptLine->szText[0]);
				if (nTextWidth < 0)
					nTextWidth = 0;
				nX = ptTextData->nX - nTextWidth;
			}
			else
			{
				nX = nLeft;
			}
			Unicode wszText[1024];
			Unicode::strcpy(wszText, ptLine->szText[nColumn]);
			nFit = 0;
			nLength = Unicode::strlen(wszText);
			while (nFit < nLength)
			{
				if (D2WinFontGetTextWidthN(wszText, nFit + 1) >= nColumnWidth)
					break;
				nFit++;
			}
			wszText[nFit] = 0;
			if (ptTextData->nSelectedNum == ptTextData->nTopLine + nRow && (ptTextData->dwTextBoxFlags & TEXTBOX_SELECT))
			{
				dwColor = ptLine->dwColor == 4 ? 0 : ptLine->dwColor;
				if (nColumn == 0)
					D2WinFontDrawTextInBox(wszText, nX, nY, nInnerWidth, bColor, 5, dwColor);
				else
					D2WinFontDrawText(wszText, nX, nY, dwColor, FALSE);
			}
			else if (ptTextData->dwTextBoxFlags & TEXTBOX_MARQUEE)
			{
				D2WinFontDrawTextWindow(ptLine->szText[nColumn], nX, nY, ptLine->dwColor, ptTextData->nScrollOffset, nInnerWidth);
			}
			else if (ptTextData->dwTextBoxFlags & TEXTBOX_ROLL)
			{
				D2WinFontDrawText(wszText, nX, ptTextData->nScrollOffset + nY, ptLine->dwColor, FALSE);
			}
			else
			{
				D2WinFontDrawText(wszText, nX, nY, ptLine->dwColor, FALSE);
			}
		}
		nStep = (!ptLine->bBroken ? ptTextData->nLineSpacing : ptTextData->nBrokenLineSpacing) + nLineHeight;
		nY += nStep;
		nRemain -= nStep;
		ptLine = ptLine->ptNext;
		nRow++;
		if (ptLine && nRemain < (!ptLine->bBroken ? ptTextData->nLineSpacing : ptTextData->nBrokenLineSpacing) + nLineHeight)
			break;
	}
	D2WinFontSet(1);
	return TRUE;
}

static BOOL __stdcall D2WinTextBoxMouseDown(_PARAMS *pParams)
{
	D2WINTEXTBOX *ptTextData;
	int nY;
	int nLine;
	int nLast;

	ptTextData = (D2WINTEXTBOX *)pParams->window;
#line 1165
	D2ASSERT(pParams->window);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	if (!(gdwBitMasks[2] & ptTextData->dwFlags) || !(gdwBitMasks[0] & ptTextData->dwFlags))
		return FALSE;
	if (ptTextData->nNumLines < 1)
		return FALSE;
	if (ptTextData->dwTextBoxFlags & TEXTBOX_SELECT)
	{
		nY = ptTextData->nHeight - ptTextData->nY + sgtWindowData.tMouse.y;
		D2WinFontSet(ptTextData->tFont.dwFont);
		sTextBoxSetLineGap(ptTextData->tFont.dwFont);
		ptTextData->nSelectedNum = (nY - ptTextData->nTextMarginY) / ((int)D2WinFontGetHeight() + sgnTextBoxLineGap) + ptTextData->nTopLine;
		if (ptTextData->dwTextBoxFlags & TEXTBOX_KEEPSELECTED)
		{
			nLast = ptTextData->nNumLines - 1;
			nLine = (ptTextData->nSelectedNum <= 0) ? 0 : ptTextData->nSelectedNum;
			if (nLine < nLast)
				nLast = nLine;
			ptTextData->nSelectedNum = nLast;
		}
		else if (ptTextData->nSelectedNum < 0 || ptTextData->nSelectedNum >= ptTextData->nNumLines)
		{
			ptTextData->nSelectedNum = -1;
		}
	}
	if (!ptTextData->pfnCallback)
		return FALSE;
	return ptTextData->pfnCallback(pParams);
}

static BOOL __stdcall D2WinTextBoxOnKey(_PARAMS *pParams)
{
	D2WINTEXTBOX *ptTextData;
	D2WINTEXTBOX *hChild;
	int nTop;
	int nSel;
	int nLines;
	int nVisible;
	int nLast;
	BOOL fChanged;

	ptTextData = (D2WINTEXTBOX *)pParams->window;
#line 1214
	D2ASSERT(pParams->window);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	if (!(gdwBitMasks[2] & ptTextData->dwFlags) || !(gdwBitMasks[0] & ptTextData->dwFlags))
		return FALSE;
	if (ptTextData->nNumLines < 1)
		return FALSE;
	if (ptTextData->nSelectedNum == -1)
		return FALSE;
	if (D2WinGetKeyFocus())
		return FALSE;
	nTop = ptTextData->nTopLine;
	nSel = ptTextData->nSelectedNum;
	nLines = ptTextData->nNumLines;
	hChild = (D2WINTEXTBOX *)pParams->window;
	nVisible = D2WinTextBoxGetVisibleLines(hChild);
	switch (pParams->dwWParam)
	{
	case VK_PRIOR:
		if (nSel > nTop)
			nSel = nTop;
		else if (nTop > 0)
		{
			nTop = nTop - nVisible;
			nTop = nTop + 1 <= 0 ? 0 : nTop + 1;
			nSel = nTop;
		}
		break;
	case VK_NEXT:
		nLast = nTop + nVisible - 1;
		if (nSel < nLast)
		{
			nSel = nLast < nLines - 1 ? nLast : nLines - 1;
		}
		else if (nTop < nLines - nVisible)
		{
			nTop = nLast < nLines - nVisible ? nLast : nLines - nVisible;
			nSel = nTop + nVisible - 1;
			if (nSel >= nLines - 1)
				nSel = nLines - 1;
		}
		break;
	case VK_UP:
		if (nSel > 0)
		{
			nSel--;
			if (nSel < nTop)
				nTop = nSel;
			else if (nSel > nTop + nVisible - 1)
				nTop = nSel - nVisible + 1;
		}
		break;
	case VK_DOWN:
		if (nSel < nLines - 1)
		{
			nSel++;
			if (nSel < nTop)
				nTop = nSel;
			else if (nSel > nTop + nVisible - 1)
				nTop = nSel - nVisible + 1;
		}
		break;
	case VK_HOME:
		nSel = 0;
		nTop = 0;
		break;
	case VK_END:
		nSel = nLines - 1;
		nTop = nLines - nVisible;
		break;
	}
	fChanged = nSel != ptTextData->nSelectedNum;
	ptTextData->nSelectedNum = nSel;
	if (nLines > nVisible && nTop != ptTextData->nTopLine)
		D2WinTextBoxSetTop((D2WINTEXTBOX *)pParams->window, nTop);
	if (fChanged && ptTextData->pfnCallback)
		ptTextData->pfnCallback(pParams);
	return FALSE;
}

int __fastcall D2WinTextBoxScrollbarGetMaxValue(void *hChild)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 1333
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return D2WinScrollbarGetMaxValue(ptTextData->ptScrollbar);
}

BOOL __fastcall D2WinTextBoxScrollbarSetMaxValue(void *hChild, int nMaxValue)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 1343
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return D2WinScrollbarSetMaxValue(ptTextData->ptScrollbar, nMaxValue);
}

int __fastcall D2WinTextBoxScrollbarGetValue(void *hChild)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 1353
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return D2WinScrollbarGetValue(ptTextData->ptScrollbar);
}

BOOL __fastcall D2WinTextBoxScrollbarSetValue(void *hChild, int nValue)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 1363
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return D2WinScrollbarSetValue(ptTextData->ptScrollbar, nValue);
}

BOOL __fastcall D2WinTextBoxScrollbarSetTextBox(void *hChild, void *ptTextBox)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 1373
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return D2WinScrollbarSetTextBox(ptTextData->ptScrollbar, ptTextBox);
}

BOOL __fastcall D2WinTextBoxScrollbarSetScrollProc(void *hChild, PFNWINMSG pfnScroll)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 1383
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return D2WinScrollbarSetScrollProc(ptTextData->ptScrollbar, pfnScroll);
}

void __fastcall D2WinTextBoxScrollbarSetPageStep(void *hChild, int nPageStep)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 1393
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	D2WinScrollbarSetPageStep(ptTextData->ptScrollbar, nPageStep);
}

int __fastcall D2WinTextBoxScrollbarGetPageStep(void *hChild)
{
	D2WINTEXTBOX *ptTextData;

	ptTextData = (D2WINTEXTBOX *)hChild;
#line 1401
	D2ASSERT(hChild);
	D2ASSERT(ptTextData->eType == D2WIN_TEXTBOX);
	return D2WinScrollbarGetPageStep(ptTextData->ptScrollbar);
}
