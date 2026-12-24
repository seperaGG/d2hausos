#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\LISTBOX.CPP"
#include "D2Client.h"
#include "D2Macros.h"

#define LISTBOX_MAX_ENTRIES		32

#pragma pack(push, 2)

struct LISTBOXLINE
{
 	Unicode		wszText1[200];
 	Unicode		wszText2[200];
 	Unicode		wszText3[200];
 	Unicode		wszText4[200];
 	Unicode		wszText5[200];
 	Unicode		wszText6[200];
 	WORD		field_960;
 	DWORD		dwValue;
 	DWORD		dwColour;
 	DWORD		dwFont;
};

struct ListBoxImplementation : UIWIDGET
{
	ListBoxImplementation(int nX, int nY, int nWidth, int nHeight, int nGap, DWORD dwColour, DWORD dwFont, PFNUIWIDGET pfnAnswer, BYTE bScaled);
	int LinesShown(void);
	BOOL OnUpArrow(_PARAMS *ptMsg);
	BOOL OnDownArrow(_PARAMS *ptMsg);
	BOOL OnTrack(_PARAMS *ptMsg);
	BOOL Page(_PARAMS *ptMsg);
	BOOL InBox(_PARAMS *ptMsg);
	void KeepInView(void);
	int LineAt(_PARAMS *ptMsg);
	DWORD GetEntryValue(int Selection);
	int DrawTrack(D2CELCONTEXT *ptCelContext);
	virtual ~ListBoxImplementation();
	virtual void Draw(void);
	virtual DWORD OnMouseWheel(_PARAMS *ptMsg);
	virtual int OnMouseDown(_PARAMS *ptMsg);
	virtual int OnMouseUp(_PARAMS *ptMsg);
	virtual DWORD OnMouseMove(_PARAMS *ptMsg);
	virtual DWORD OnChar(_PARAMS *ptMsg);
	virtual int OnArrowUp(_PARAMS *ptMsg);
	virtual int OnArrowDown(_PARAMS *ptMsg);
	virtual int OnArrowRight(_PARAMS *ptMsg);
	virtual int OnArrowLeft(_PARAMS *ptMsg);
	virtual int GetSelection(void);
	virtual void DrawThumb(void);
	virtual DWORD GetNumEntries(void);
	virtual void RemoveAllEntries(void);
	virtual void AddEntry(const WORD *pwszText1, const WORD *pwszText2, const WORD *pwszText3, const WORD *pwszText4, const WORD *pwszText5, const WORD *pwszText6, DWORD dwValue, DWORD dwColour, BOOL fListColour, DWORD dwFont);
 	DWORD		field_04;
 	LISTBOXLINE	atLines[LISTBOX_MAX_ENTRIES];
 	int			nBoxX;
 	int			nBoxY;
 	int			nBoxWidth;
 	int			nBoxHeight;
 	int			nThumbRange;
 	DWORD		dwMouseDown;
 	DWORD		dwUpHeld;
 	DWORD		dwDownHeld;
 	DWORD		dwTrackHeld;
 	int			field_12de8;
 	int			nTopIndex;
 	int			nPressedLine;
 	int			nSelectedIndex;
 	DWORD		field_12df8;
 	DWORD		dwListColour;
 	DWORD		dwListFont;
 	WORD		mNumEntries;
 	PFNUIWIDGET	pfnCallback;
 	int			nLinesShown;
 	int			nThumbFirst;
 	int			nThumbLast;
 	int			nSliderX;
 	int			nSliderY;
 	int			nTrackPieces;
 	int			nTextHeight;
 	int			nLineSpacing;
 	DWORD		dwArrowHeldFrames;
 	DWORD		dwFramesDrawn;
};

#pragma pack(pop)

static HCELFILE sghListboxSlider;

int ListBoxWrapper::GetSelection(void)
{
	return ptInner->GetSelection();
}

void __fastcall UILISTBOXLoadSlider(void)
{
	char szPath[260];

	sprintf(szPath, "%s\\ui\\menu\\textslid", "DATA\\GLOBAL");
	sghListboxSlider = ArchiveLoadCel(szPath, 0);
}

void __fastcall UILISTBOXUnloadSlider(void)
{
	if (sghListboxSlider)
	{
		ArchiveFreeCel(sghListboxSlider);
		sghListboxSlider = NULL;
	}
}

int ListBoxImplementation::OnArrowRight(_PARAMS *ptMsg)
{
	return 0;
}

UIWIDGET::~UIWIDGET()
{
}

ListBoxImplementation::ListBoxImplementation(int nX, int nY, int nWidth, int nHeight, int nGap, DWORD dwColour, DWORD dwFont, PFNUIWIDGET pfnAnswer, BYTE bScaled)
{
	int i;

	nBoxX = nX;
	nBoxY = nY;
	nBoxWidth = nWidth;
	nBoxHeight = nHeight;
	nPressedLine = -1;
	nSelectedIndex = -1;
	dwMouseDown = 0;
	dwTrackHeld = 0;
	dwUpHeld = 0;
	dwDownHeld = 0;
	dwFramesDrawn = 0;
	nTopIndex = 0;
	dwListColour = dwColour;
	dwListFont = dwFont;
	mNumEntries = 0;
	for (i = 0; i < LISTBOX_MAX_ENTRIES; i++)
	{
		atLines[i].wszText1[0] = 0;
		atLines[i].wszText2[0] = 0;
		atLines[i].wszText3[0] = 0;
		atLines[i].wszText4[0] = 0;
		atLines[i].wszText5[0] = 0;
		atLines[i].wszText6[0] = 0;
		atLines[i].field_960 = 0;
		atLines[i].dwColour = 0;
		atLines[i].dwFont = 1;
		atLines[i].dwValue = 0;
	}
	pfnCallback = pfnAnswer;
	nLineSpacing = nGap;
	nTextHeight = 14;
	nSliderX = nBoxWidth + nBoxX - 18;
	nSliderY = nBoxY + 16;
	if (nBoxHeight < 32)
		nTrackPieces = 1;
	else
		nTrackPieces = (nBoxHeight - 16) / 12 - 1;
	nLinesShown = 1;
	if (D2GfxGetResolution() == 2 && bScaled)
		nThumbRange = 28;
	else
		nThumbRange = 18;
}

ListBoxImplementation::~ListBoxImplementation()
{
}
DWORD ListBoxImplementation::GetNumEntries(void)
{
	return mNumEntries;
}

void ListBoxImplementation::RemoveAllEntries(void)
{
	int i;

	for (i = 0; i < (int)mNumEntries; i++)
	{
		atLines[i].wszText1[0] = 0;
		atLines[i].wszText2[0] = 0;
		atLines[i].wszText3[0] = 0;
		atLines[i].wszText4[0] = 0;
		atLines[i].wszText5[0] = 0;
		atLines[i].wszText6[0] = 0;
	}
	mNumEntries = 0;
}

void ListBoxImplementation::DrawThumb(void)
{
	D2CELCONTEXT tCelContext;
	int nHeight;
	int nTop;
	int nCount;
	int nShare;
	int nFrom;
	int nTo;
	int nLength;
	int nX;
	int nY;
	int i;

	nHeight = 0;
	nTop = nTopIndex;
	nCount = mNumEntries;
	nThumbFirst = 0;
	nThumbLast = 0;
	nLinesShown = 0;
	if (nTop < nCount)
	{
		for (i = nTop; i < nCount; i++)
		{
			if (atLines[i].wszText1[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText2[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText3[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText4[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText5[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText6[0].wChar)
				nHeight += nTextHeight;
			nHeight += nLineSpacing;
			if (nHeight < nBoxHeight - 20)
				nLinesShown++;
		}
	}
	if (nCount <= nLinesShown)
		return;
	nShare = (nLinesShown << 7) / nCount;
	if (nTop == 0)
	{
		nFrom = 0;
		nTo = (int)((DWORD)(nShare * nThumbRange) >> 7);
	}
	else if (nTop >= nCount - nLinesShown)
	{
		nFrom = nThumbRange < nThumbRange - (int)((DWORD)(nShare * nThumbRange) >> 7) ? nThumbRange : nThumbRange - (int)((DWORD)(nShare * nThumbRange) >> 7);
		nTo = nThumbRange;
	}
	else
	{
		nLength = (int)((DWORD)(nShare * nThumbRange) >> 7);
		nFrom = nTop * nThumbRange / nCount;
		nFrom = nFrom < 0 ? 0 : nFrom;
		nTo = nThumbRange < nFrom + nLength ? nThumbRange : nFrom + nLength;
	}
	nY = nSliderY + 13;
	nX = nSliderX - 1;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghListboxSlider;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 16;
	D2GfxScaleDrawCel(&tCelContext, nX, nY + nFrom * 12, -1, 5, 0);
	tCelContext.dwFrame = 14;
	for (i = nFrom; i < nTo; i++)
		D2GfxScaleDrawCel(&tCelContext, nX, nY + (i + 1) * 12, -1, 5, 0);
	tCelContext.dwFrame = 15;
	D2GfxScaleDrawCel(&tCelContext, nX, nY + (i + 1) * 12, -1, 5, 0);
	nThumbFirst = nFrom;
	nThumbLast = nTo;
}

int ListBoxImplementation::LinesShown(void)
{
	int nCount;
	int nHeight;
	int i;

	nCount = mNumEntries;
	nHeight = 0;
	for (i = 0; i < nCount; i++)
	{
		if (i >= nTopIndex && i < nCount)
		{
			if (atLines[i].wszText1[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText2[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText3[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText4[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText5[0].wChar)
				nHeight += nTextHeight;
			if (atLines[i].wszText6[0].wChar)
				nHeight += nTextHeight;
			nHeight += nLineSpacing;
		}
		if (nHeight > nBoxHeight - 20)
		{
			i -= nTopIndex;
			if (i >= 1)
				return i;
			return 1;
		}
	}
	return nCount;
}

inline int ListBoxImplementation::DrawTrack(D2CELCONTEXT *ptCelContext)
{
	int i;

	for (i = 0; i < nTrackPieces; i++)
	{
		ptCelContext->dwFrame = 13;
		D2GfxScaleDrawCel(ptCelContext, nSliderX, nSliderY + (i + 1) * 12, -1, 5, 0);
	}
	return i;
}

#define LISTBOX_DRAWTEXT(pwszLine) \
	{ \
		int nY = nLineSpacing * nLinesDrawn + nTextHeight * nTexts + nBoxY + 25; \
		int nX = nBoxX + 32; \
		Unicode wszText[200]; \
 \
		Unicode::strcpy(wszText, pwszLine); \
		if (D2WinFontGetTextWidth(wszText) < nBoxWidth - 50) \
			D2WinFontDrawText(wszText, nX, nY, dwColour, 0); \
		else \
		{ \
			while (D2WinFontGetTextWidth(wszText) > nBoxWidth - 50) \
				wszText[Unicode::strlen(wszText) - 1] = 0; \
			D2WinFontDrawText(wszText, nX, nY, dwColour, 0); \
		} \
	}

void ListBoxImplementation::Draw(void)
{
	RECT tRect;
	D2CELCONTEXT tCelContext;
	_PARAMS tMsg;
	int nShown;
	int nLine;
	int nLinesDrawn;
	int nTexts;
	DWORD dwColour;
	DWORD dwOldFont;
	int i;

	tRect.top = nBoxY;
	tRect.left = nBoxX;
	tRect.right = nBoxWidth + nBoxX - 1;
	tRect.bottom = nBoxHeight + nBoxY - 1;
	UIDrawBoxFrame(&tRect);
	dwOldFont = D2WinFontSet(dwListFont);
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghListboxSlider;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwUpHeld ? 11 : 9;
	D2GfxScaleDrawCel(&tCelContext, nSliderX, nSliderY, -1, 5, 0);
	i = DrawTrack(&tCelContext);
	tCelContext.dwFrame = dwDownHeld ? 10 : 8;
	D2GfxScaleDrawCel(&tCelContext, nSliderX, nSliderY + i * 12, -1, 5, 0);
	nTexts = 0;
	nShown = LinesShown();
	nLinesDrawn = 0;
	for (nLine = nTopIndex; nLine < nTopIndex + nShown; nLine++)
	{
		if (nLine >= LISTBOX_MAX_ENTRIES)
			break;
		if (nSelectedIndex == nLine && pfnCallback)
			dwColour = 3;
		else
			dwColour = atLines[nLine].dwColour;
		D2WinFontSet(atLines[nLine].dwFont != 14 ? atLines[nLine].dwFont : dwListFont);
		if (atLines[nLine].wszText1[0].wChar)
		{
			LISTBOX_DRAWTEXT(atLines[nLine].wszText1);
			nTexts++;
		}
		if (atLines[nLine].wszText2[0].wChar)
		{
			LISTBOX_DRAWTEXT(atLines[nLine].wszText2);
			nTexts++;
		}
		if (atLines[nLine].wszText3[0].wChar)
		{
			LISTBOX_DRAWTEXT(atLines[nLine].wszText3);
			nTexts++;
		}
		if (atLines[nLine].wszText4[0].wChar)
		{
			LISTBOX_DRAWTEXT(atLines[nLine].wszText4);
			nTexts++;
		}
		if (atLines[nLine].wszText5[0].wChar)
		{
			LISTBOX_DRAWTEXT(atLines[nLine].wszText5);
			nTexts++;
		}
		if (atLines[nLine].wszText6[0].wChar)
		{
			LISTBOX_DRAWTEXT(atLines[nLine].wszText6);
			nTexts++;
		}
		nLinesDrawn++;
	}
	DrawThumb();
	dwFramesDrawn++;
	tMsg.dwLParam = (WORD)CursorGetY() << 16 | (WORD)CursorGetX();
	if (OnUpArrow(&tMsg) && dwUpHeld == 1)
	{
		if (++dwArrowHeldFrames && dwArrowHeldFrames % 10)
			OnArrowUp(&tMsg);
	}
	else if (OnDownArrow(&tMsg) && dwDownHeld == 1)
	{
		if (++dwArrowHeldFrames && dwArrowHeldFrames % 10)
			OnArrowDown(&tMsg);
	}
	D2WinFontSet(dwOldFont);
}

void ListBoxImplementation::AddEntry(const WORD *pwszText1, const WORD *pwszText2, const WORD *pwszText3, const WORD *pwszText4, const WORD *pwszText5, const WORD *pwszText6, DWORD dwValue, DWORD dwColour, BOOL fListColour, DWORD dwFont)
{
	if (mNumEntries >= LISTBOX_MAX_ENTRIES)
		return;
	atLines[mNumEntries].dwValue = dwValue;
	if (nSelectedIndex == -1)
		nSelectedIndex = 0;
	if (pwszText1)
	{
		Unicode::strncpy(atLines[mNumEntries].wszText1, pwszText1, 199);
		atLines[mNumEntries].wszText1[199] = 0;
		field_12df8++;
	}
	if (pwszText2)
	{
		Unicode::strncpy(atLines[mNumEntries].wszText2, pwszText2, 199);
		atLines[mNumEntries].wszText2[199] = 0;
		field_12df8++;
	}
	if (pwszText3)
	{
		Unicode::strncpy(atLines[mNumEntries].wszText3, pwszText3, 199);
		atLines[mNumEntries].wszText3[199] = 0;
		field_12df8++;
	}
	if (pwszText4)
	{
		Unicode::strncpy(atLines[mNumEntries].wszText4, pwszText4, 199);
		atLines[mNumEntries].wszText4[199] = 0;
		field_12df8++;
	}
	if (pwszText5)
	{
		Unicode::strncpy(atLines[mNumEntries].wszText5, pwszText5, 199);
		atLines[mNumEntries].wszText5[199] = 0;
		field_12df8++;
	}
	if (pwszText6)
	{
		Unicode::strncpy(atLines[mNumEntries].wszText6, pwszText6, 199);
		atLines[mNumEntries].wszText6[199] = 0;
		field_12df8++;
	}
	if (fListColour)
		atLines[mNumEntries].dwColour = dwListColour;
	else
		atLines[mNumEntries].dwColour = dwColour;
	atLines[mNumEntries].dwFont = dwFont;
	mNumEntries++;
}

BOOL ListBoxImplementation::OnDownArrow(_PARAMS *ptMsg)
{
	int nX = (WORD)ptMsg->dwLParam;
	int nY = (int)(ptMsg->dwLParam >> 16);

	if (nX > nSliderX && nX < nSliderX + 16 && nY > nSliderY + nTrackPieces * 12 - 12 && nY < nSliderY + nTrackPieces * 12)
		return TRUE;
	return FALSE;
}

BOOL ListBoxImplementation::OnTrack(_PARAMS *ptMsg)
{
	int nX = (WORD)ptMsg->dwLParam;
	int nY = (int)(ptMsg->dwLParam >> 16);

	if (nX > nSliderX && nX < nSliderX + 16 && nY < nSliderY + nTrackPieces * 12 - 12 && nY > nSliderY)
		return TRUE;
	return FALSE;
}

BOOL ListBoxImplementation::Page(_PARAMS *ptMsg)
{
	int nY;
	WORD nCount;
	int nBarY;
	int nLine;

	nY = (int)(ptMsg->dwLParam >> 16);
	nCount = mNumEntries;
	nBarY = nSliderY;
	if (nCount)
	{
		if (nLinesShown <= nCount && nY - nBarY > 0 && nThumbFirst != nThumbLast)
		{
			if (nY < nBarY + nThumbFirst * 12 + 13)
			{
				nLine = nSelectedIndex - nLinesShown;
				nSelectedIndex = nLine <= 0 ? 0 : nLine;
			}
			else
			{
				if (nY <= nBarY + nThumbLast * 12 + 13)
					return FALSE;
				nLine = nSelectedIndex + nLinesShown;
				if (nLine >= nCount)
					nSelectedIndex = nCount - 1;
				else
					nSelectedIndex = nLine;
				if (nCount - nSelectedIndex < nLinesShown)
				{
					if (nCount >= nLinesShown)
						nSelectedIndex = nCount - nLinesShown;
					else
						nSelectedIndex = 0;
				}
			}
			if (nSelectedIndex >= LISTBOX_MAX_ENTRIES)
			{
				nSelectedIndex = nCount - 1;
				nSelectedIndex = nSelectedIndex < 0 ? 0 : nSelectedIndex;
			}
			nTopIndex = nSelectedIndex;
			SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			KeepInView();
			return TRUE;
		}
	}
	return FALSE;
}

BOOL ListBoxImplementation::InBox(_PARAMS *ptMsg)
{
	int nX = (WORD)ptMsg->dwLParam;
	int nY = (int)(ptMsg->dwLParam >> 16);

	if (nX > nBoxX && nX < nBoxX + nBoxWidth && nY > nBoxY && nY < nBoxY + nBoxHeight)
		return TRUE;
	return FALSE;
}

DWORD ListBoxImplementation::OnMouseWheel(_PARAMS *ptMsg)
{
	short nDelta = (short)(ptMsg->dwWParam >> 16);

	if (nDelta > 0)
	{
		nSelectedIndex = nTopIndex;
		OnArrowUp(ptMsg);
	}
	else if (nDelta < 0)
	{
		nSelectedIndex = nLinesShown + nTopIndex - 1;
		OnArrowDown(ptMsg);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	return 1;
}

int ListBoxImplementation::OnMouseDown(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	if (!InBox(ptMsg))
		return 0;
	dwMouseDown = 1;
	nX = (WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX > nSliderX && nX < nSliderX + 16 && nY > nSliderY - 12 && nY < nSliderY)
	{
		dwUpHeld = 1;
		dwArrowHeldFrames = 0;
	}
	else if (nX > nSliderX && nX < nSliderX + 16 && nY > nSliderY + nTrackPieces * 12 - 12 && nY < nSliderY + nTrackPieces * 12)
	{
		dwDownHeld = 1;
		dwArrowHeldFrames = 0;
	}
	else if (nX > nSliderX && nX < nSliderX + 16 && nY < nSliderY + nTrackPieces * 12 - 12 && nY > nSliderY)
	{
		field_12de8 = nY;
		dwTrackHeld = 1;
	}
	else if (pfnCallback)
		nPressedLine = LineAt(ptMsg);
	return 1;
}

int ListBoxImplementation::OnMouseUp(_PARAMS *ptMsg)
{
	int nLine;

	if (!dwMouseDown)
	{
		nPressedLine = -1;
		return 1;
	}
	dwMouseDown = 0;
	if (dwUpHeld == 1)
	{
		dwUpHeld = 0;
		if (OnUpArrow(ptMsg))
			OnArrowUp(ptMsg);
		nPressedLine = -1;
		return 0;
	}
	if (dwDownHeld == 1)
	{
		dwDownHeld = 0;
		if (OnDownArrow(ptMsg))
			OnArrowDown(ptMsg);
		nPressedLine = -1;
		return 0;
	}
	if (dwTrackHeld == 1)
	{
		dwTrackHeld = 0;
		if (OnTrack(ptMsg))
			Page(ptMsg);
		nPressedLine = -1;
		return 0;
	}
	if (!pfnCallback)
		return 0;
	nLine = LineAt(ptMsg);
	if (nPressedLine != nLine || nPressedLine == -1)
		return 0;
	nPressedLine = -1;
	pfnCallback();
	return 1;
}

void ListBoxImplementation::KeepInView(void)
{
	int nLine = nSelectedIndex;

	if (nLine < nTopIndex)
		nTopIndex = nLine;
	if (nLine >= nLinesShown + nTopIndex)
		nTopIndex++;
}

int ListBoxImplementation::OnArrowUp(_PARAMS *ptMsg)
{
	if (nSelectedIndex > 0)
	{
		nSelectedIndex--;
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
		KeepInView();
	}
	return 1;
}

int ListBoxImplementation::OnArrowDown(_PARAMS *ptMsg)
{
	if (nSelectedIndex < (int)mNumEntries - 1)
	{
		nSelectedIndex++;
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
		KeepInView();
	}
	return 1;
}

int ListBoxImplementation::OnArrowLeft(_PARAMS *ptMsg)
{
	return 0;
}

int ListBoxImplementation::LineAt(_PARAMS *ptMsg)
{
	int nX;
	int nY;
	int nCount;
	int nHeight;
	int nAbove;
	int nLine;

	nX = (WORD)ptMsg->dwLParam;
	if (nX <= nSliderX - 15 && pfnCallback)
	{
		nY = (int)(ptMsg->dwLParam >> 16);
		nCount = mNumEntries;
		nHeight = 0;
		for (nLine = nTopIndex; nLine < nCount; nLine++)
		{
			nAbove = nHeight;
			if (atLines[nLine].wszText1[0].wChar)
				nHeight += nTextHeight;
			if (atLines[nLine].wszText2[0].wChar)
				nHeight += nTextHeight;
			if (atLines[nLine].wszText3[0].wChar)
				nHeight += nTextHeight;
			if (atLines[nLine].wszText4[0].wChar)
				nHeight += nTextHeight;
			if (atLines[nLine].wszText5[0].wChar)
				nHeight += nTextHeight;
			if (atLines[nLine].wszText6[0].wChar)
				nHeight += nTextHeight;
			if (nY > nBoxY + nAbove + 12 && nY < nBoxY + nHeight + 12)
			{
				nSelectedIndex = nLine;
				return nLine;
			}
			nHeight += nLineSpacing;
		}
		return nSelectedIndex = -1;
	}
	return -1;
}

DWORD ListBoxImplementation::OnMouseMove(_PARAMS *ptMsg)
{
	if (InBox(ptMsg))
		LineAt(ptMsg);
	return 0;
}

DWORD ListBoxImplementation::OnChar(_PARAMS *ptMsg)
{
	if (pfnCallback)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		if (dwFramesDrawn >= 2)
		{
			if (nSelectedIndex != -1 && ptMsg->dwWParam == 13)
				pfnCallback();
			return 1;
		}
	}
	return 0;
}

int ListBoxImplementation::GetSelection(void)
{
	return (DWORD)nSelectedIndex;
}

DWORD ListBoxImplementation::GetEntryValue(int Selection)
{
	if (Selection >= 0 && Selection < (int)mNumEntries && Selection < LISTBOX_MAX_ENTRIES)
		return atLines[Selection].dwValue;
#line 1117
	D2ASSERT(mNumEntries < LISTBOX_MAX_ENTRIES);
	D2ASSERT(mNumEntries < Selection);
	D2ASSERT(Selection >= 0);
	return 0;
}

ListBoxWrapper::~ListBoxWrapper()
{
	if (ptInner)
		delete ptInner;
}

ListBoxWrapper::ListBoxWrapper(int nX, int nY, int nWidth, int nHeight, int nGap, DWORD dwColour, DWORD dwFont, PFNUIWIDGET pfnAnswer, BYTE bScaled)
{
	ptInner = new ListBoxImplementation(nX, nY, nWidth, nHeight, nGap, dwColour, dwFont, pfnAnswer, bScaled);
}

int ListBoxWrapper::OnArrowDown(_PARAMS *ptMsg)
{
	return ptInner->OnArrowDown(ptMsg);
}

int ListBoxWrapper::OnArrowUp(_PARAMS *ptMsg)
{
	return ptInner->OnArrowUp(ptMsg);
}

int ListBoxWrapper::OnArrowRight(_PARAMS *ptMsg)
{
	return ptInner->OnArrowRight(ptMsg);
}

int ListBoxWrapper::OnArrowLeft(_PARAMS *ptMsg)
{
	return ptInner->OnArrowLeft(ptMsg);
}

int ListBoxWrapper::OnMouseDown(_PARAMS *ptMsg)
{
	return ptInner->OnMouseDown(ptMsg);
}

void __fastcall UILISTBOXNothing(void) { }

int ListBoxWrapper::OnMouseUp(_PARAMS *ptMsg)
{
	return ptInner->OnMouseUp(ptMsg);
}

DWORD ListBoxWrapper::OnMouseMove(_PARAMS *ptMsg)
{
	return ptInner->OnMouseMove(ptMsg);
}

DWORD ListBoxWrapper::OnChar(_PARAMS *ptMsg)
{
	return ptInner->OnChar(ptMsg);
}

void ListBoxWrapper::Draw(void)
{
	ptInner->Draw();
}

BOOL ListBoxImplementation::OnUpArrow(_PARAMS *ptMsg)
{
	int nX = (WORD)ptMsg->dwLParam;
	int nY = (int)(ptMsg->dwLParam >> 16);

	if (nX > nSliderX && nX < nSliderX + 16 && nY > nSliderY - 12 && nY < nSliderY)
		return TRUE;
	return FALSE;
}

void ListBoxWrapper::AddEntry(const WORD *pwszText1, const WORD *pwszText2, const WORD *pwszText3, const WORD *pwszText4, const WORD *pwszText5, const WORD *pwszText6, DWORD dwValue, DWORD dwColour, BOOL fListColour, DWORD dwFont)
{
	ptInner->AddEntry(pwszText1, pwszText2, pwszText3, pwszText4, pwszText5, pwszText6, dwValue, dwColour, fListColour, dwFont);
}

DWORD ListBoxWrapper::GetEntryValue(DWORD dwLine)
{
	return ptInner->GetEntryValue((int)dwLine);
}

DWORD ListBoxWrapper::GetNumEntries(void)
{
	return ptInner->GetNumEntries();
}

void ListBoxWrapper::RemoveAllEntries(void)
{
	ptInner->RemoveAllEntries();
}

DWORD ListBoxWrapper::OnMouseWheel(_PARAMS *ptMsg)
{
	return ptInner->OnMouseWheel(ptMsg);
}
