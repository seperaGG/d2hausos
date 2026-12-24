#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\Party.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

#pragma pack(push, 1)
struct PARTYBUTTON
{
 	DWORD		dwKind;
 	int			nX;
 	int			nY;
 	HCELFILE	hCelFile;
 	DWORD		dwFrame;
 	DWORD		dwButtonIndex;
 	DWORD		dwButtonState;
 	DWORD		dwPressed;
};

struct PARTYREC
{
 	PARTYBUTTON	atButtons[5];
 	char		szDisplayName[25];
 	DWORD		dwClassId;
 	int			nLevel;
 	DWORD		dwLevelId;
 	DWORD		dwUnitId;
 	PARTYREC	*ptNext;
};
#pragma pack(pop)

static DWORD sgadwRosterPartyIds[8] = {0};
static PARTYREC *sgptPartyRows = 0;
static HCELFILE sghParty = 0;
static HCELFILE sghPartyButtons = 0;
static HCELFILE sghPartyBoxes = 0;
static HCELFILE sghGoldButton = 0;
static HCELFILE sghPartyBar = 0;
static BYTE sgParty38Unused[4] = {0};
static DWORD sgdwCloseButtonHeld = 0;
static BYTE sgbHintFrameColor = 0;
static DWORD sgdwRowBoxHeld = 0;

static void __fastcall UIPartyDrawCelFrame(HCELFILE hCel, int nX, int nY, DWORD dwFrame);
static void __fastcall UIPartyDrawRowLevel(int nLevel, int nY, DWORD dwColor);
static void __fastcall UIPartyDrawRowName(const char *pszName, int nY, DWORD dwColor, BOOL fInParty);
static void __fastcall UIPartyDrawRowClass(DWORD dwClass, int nY, DWORD dwColor);
static void __fastcall UIPartyDrawRowButtonText(ROSTERINFO *ptRoster, DWORD dwState, int nY, BOOL fSameParty, WORD wParty);
static void __fastcall UIPartyDrawRowButtonAndBoxes(PARTYREC *ptRec, int nY);
static void __fastcall UIPartyDrawRowLevelName(PARTYREC *ptRec, int nY, DWORD dwColor);
static void __fastcall UIPartyDrawPartyBars(void);
static void __fastcall UIPartyDrawButtonHints(void);
static void __fastcall UIPartyDrawHintFrame(WORD wStr1, WORD wStr2, int nX, BOOL fTwo);
static void __fastcall UIPartyDrawBoxHints(void);

PARTYREC * __fastcall UIPartyFindRow(DWORD dwUnitId)
{
	PARTYREC *ptRec;

	for (ptRec = sgptPartyRows; ptRec; ptRec = ptRec->ptNext)
		if (ptRec->dwUnitId == dwUnitId)
			return ptRec;
	return NULL;
}

void __fastcall UIPartySetHintFrameColorRed(void)
{
	sgbHintFrameColor = D2WinPaletteGetColor(255, 0, 0);
}

DWORD __fastcall UIPartySetHintFrameColorBlack(void)
{
	DWORD dwColor;

	dwColor = D2WinPaletteGetColor(0, 0, 0);
	sgbHintFrameColor = (BYTE)dwColor;
	return dwColor;
}

void __fastcall UIPartyFreeRows(void)
{
	PARTYREC *ptRec;
	PARTYREC *ptNext;

	for (ptRec = sgptPartyRows; ptRec; ptRec = ptNext)
	{
		ptNext = ptRec->ptNext;
#line 212
		D2FREE2(ptRec);
	}
	sgptPartyRows = NULL;
}

static void UIPartySetButton(PARTYBUTTON *ptButton, DWORD dwKind, int nX, int nY, HCELFILE hCelFile, DWORD dwFrame, DWORD dwIndex, DWORD dwState)
{
	ptButton->dwKind = dwKind;
	ptButton->nX = nX;
	ptButton->nY = nY;
	ptButton->hCelFile = hCelFile;
	ptButton->dwFrame = dwFrame;
	ptButton->dwButtonIndex = dwIndex;
	ptButton->dwButtonState = dwState;
}

void __fastcall UIPartyRebuildRows(void)
{
	PARTYREC *ptRec;
	PARTYREC *ptLast;
	ROSTERINFO *ptRoster;
	int nY;
	int nRows;
	const char *pszName;

	UIPartyFreeRows();
	nY = 90;
	ptRoster = RosterGetNext(RosterGetNext(NULL));
	for (nRows = 0; ptRoster || nRows > 8; nRows++)
	{
		ptLast = sgptPartyRows;
#line 276
		ptRec = (PARTYREC *)D2ALLOC2(sizeof(PARTYREC));
		memset(ptRec, 0, 205);
		UIPartySetButton(&ptRec->atButtons[0], 1, 160, nY, sghPartyButtons, 0, 0, RosterGetButton(ptRoster));
		UIPartySetButton(&ptRec->atButtons[1], 0, 216, nY, sghPartyBoxes, RosterTestHostileToEntry(ptRoster) ? 6 : 4, 1, 0);
		UIPartySetButton(&ptRec->atButtons[2], 0, 238, nY, sghPartyBoxes, RosterTestLootAllowed(ptRoster) ? 14 : 12, 2, 0);
		UIPartySetButton(&ptRec->atButtons[3], 0, 266, nY, sghPartyBoxes, RosterTestHearOff(ptRoster) ? 2 : 0, 3, 0);
		UIPartySetButton(&ptRec->atButtons[4], 0, 287, nY, sghPartyBoxes, RosterTestSquelched(ptRoster) ? 10 : 8, 4, 0);
		ptRec->dwUnitId = RosterGetUnitId(ptRoster);
		pszName = RosterGetName(ptRoster);
		strcpy(ptRec->szDisplayName, pszName);
		ptRec->dwClassId = RosterGetClass(ptRoster);
		ptRec->nLevel = (int)RosterGetLevel(ptRoster);
		ptRec->dwLevelId = RosterGetLevelId(ptRoster);
		if (ptLast)
		{
			while (ptLast->ptNext)
				ptLast = ptLast->ptNext;
			ptLast->ptNext = ptRec;
		}
		else
			sgptPartyRows = ptRec;
		nY += 38;
		ptRoster = RosterGetNext(ptRoster);
	}
	return;
}

int __fastcall UIPartyCalcCenteredTextX(DWORD wStr, int nX)
{
	Unicode wszText[100];

	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(wStr));
	return nX - D2WinFontGetTextWidth(wszText) / 2;
}

static BOOL UIPartyCursorInBox(int nX, int nY, int nWidth, int nHeight)
{
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + nWidth && nCursorY >= nY - nHeight && nCursorY <= nY)
		return TRUE;
	return FALSE;
}

static void UIPartyDrawBackground(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghParty;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 0, 255, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 255, 255, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 0, 431, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 255, 431, -1, 5, 0);
}

static void UIPartyDrawOwnName(void)
{
	UNIT *ptPlayer;
	const char *pszName;
	WORD *pwszName;
	unsigned int nLength;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	pszName = RosterGetPlayerName(ptPlayer);
	if (!pszName)
		return;
	nLength = D2LangUnicodeunicodenwidth(pszName, (int)strlen(pszName)) + 1;
	if (nLength > 11)
		if (nLength >= 14) D2WinFontSet(6); else D2WinFontSet(0);
#line 466
	pwszName = (WORD *)D2ALLOC2(2 * nLength);
	D2LangUnicodetoUnicode(pwszName, pszName, (int)nLength);
	UICharDrawTextCentered(13, 25, 160, pwszName, 0);
	D2WinFontSet(0);
#line 471
	D2FREE2(pwszName);
}

static void UIPartyDrawRows(void)
{
	PARTYREC *ptRec;
	ROSTERINFO *ptFirst;
	WORD wFirstParty;
	ROSTERINFO *ptRoster;
	WORD wParty;
	DWORD dwColor;
	BOOL fSameParty;
	int nY, nRows;

	ptRec = sgptPartyRows;
	nY = 90;
	Unicode wszUnused[10];
	ptFirst = RosterGetNext(NULL);
	wFirstParty = RosterGetSharedParty(ptFirst);
	ptRoster = RosterGetNext(ptFirst);
	nRows = 0;
	while ((ptRec && ptRoster) || nRows > 8)
	{
		fSameParty = FALSE;
		dwColor = 0;
		wParty = RosterGetSharedParty(ptRoster);
		if (RosterGetSharedParty(ptRoster) != 65535)
		{
			if (wFirstParty == wParty)
			{
				dwColor = 2;
				fSameParty = TRUE;
			}
			else
				dwColor = 8;
		}
		if (RosterTestEntryHostileToOwn(ptRoster))
			dwColor = 1;
		D2WinFontSet(0);
		if (wParty == 65535) UIPartyDrawRowName(ptRec->szDisplayName, nY, dwColor, FALSE);
		else UIPartyDrawRowName(ptRec->szDisplayName, nY, dwColor, TRUE);
		UIPartyDrawRowClass(ptRec->dwClassId, nY + 12, dwColor);
		UIPartyDrawRowLevel(ptRec->nLevel, nY + 12, dwColor);
		if (fSameParty && ptRec->dwLevelId)
			UIPartyDrawRowLevelName(ptRec, nY, dwColor);
		UIPartyDrawRowButtonAndBoxes(ptRec, nY);
		if (wFirstParty == wParty)
			UIPartyDrawRowButtonText(ptRoster, ptRec->atButtons[0].dwButtonState, nY, TRUE, wParty);
		else UIPartyDrawRowButtonText(ptRoster, ptRec->atButtons[0].dwButtonState, nY, FALSE, wParty);
		ptRec = ptRec->ptNext;
		nY += 38;
		nRows++;
		if (ptRoster)
			ptRoster = RosterGetNext(ptRoster);
		D2WinFontSet(1);
	}
}

static void UIPartyDrawLeaveButton(void)
{
	ROSTERINFO *ptFirst;

	ptFirst = RosterGetNext(NULL);
	D2WinFontSet(0);
	if (RosterGetSharedParty(ptFirst) != 65535)
	{
		UIPartyDrawCelFrame(sghPartyButtons, 187, 28, 0);
		UICharDrawTextCentered(187, 26, 240, (const WORD *)D2LangStrGetStringByIndex(4152), 2);
	}
	D2WinFontSet(1);
}

static void UIPartyDrawCloseButton(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = (sgdwCloseButtonHeld != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, 278, 421, -1, 5, 0);
}

void __fastcall UIPartyDraw(void)
{
	UIPartyDrawBackground();
	UIPartyDrawOwnName();
	UIPartyDrawRows();
	UIPartyDrawLeaveButton();
	UIPartyDrawCloseButton();
	UIPartyDrawButtonHints();
	UIPartyDrawBoxHints();
	UIPartyDrawPartyBars();
	if (UIPartyCursorInBox(278, 421, 32, 32))
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(4143), 293, 386, 0, 1);
}

static void __fastcall UIPartyDrawCelFrame(HCELFILE hCel, int nX, int nY, DWORD dwFrame)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = hCel;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCel(&tCelContext, nX, nY, -1, 5, 0);
}

static void __fastcall UIPartyDrawRowLevel(int nLevel, int nY, DWORD dwColor)
{
	Unicode wszText[100];
	Unicode wszNumber[10];
	char szNumber[100];
	WORD *pw;

	D2LangUnicodestrncpy(wszText, (const WORD *)D2LangStrGetStringByIndex(3368), 20);
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3997));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3995));
	wsprintfA(szNumber, "%2u", nLevel);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(wszText, wszNumber);
	D2WinFontDrawText(wszText, 266, nY, dwColor, 0);
}

static void __fastcall UIPartyDrawRowName(const char *pszName, int nY, DWORD dwColor, BOOL fInParty)
{
	Unicode wszName[100];
	WORD *pwszEnd;

	D2LangUnicodetoUnicode(wszName, pszName, 100);
	pwszEnd = (WORD *)&wszName[99];
	char szDots[5] = "...";
	Unicode wszDots[5];
	if (fInParty)
	{
		if (D2WinFontGetTextWidth(wszName) > 95)
		{
			while (D2WinFontGetTextWidth(wszName) > 95)
				*--pwszEnd = 0;
			D2LangUnicodetoUnicode(wszDots, szDots, 5);
			D2LangUnicodestrcat(wszName, wszDots);
		}
	}
	else if (D2WinFontGetTextWidth(wszName) > 135)
	{
		while (D2WinFontGetTextWidth(wszName) > 135)
			*--pwszEnd = 0;
		D2LangUnicodetoUnicode(wszDots, szDots, 5);
		D2LangUnicodestrcat(wszName, wszDots);
	}
	D2WinFontDrawText(wszName, 15, nY - 2, dwColor, 0);
}

static void __fastcall UIPartyDrawRowClass(DWORD dwClass, int nY, DWORD dwColor)
{
	WORD wStr;

	switch (dwClass)
	{
	case 0:
		wStr = 4154;
		break;
	case 1:
		wStr = 4155;
		break;
	case 2:
		wStr = 4157;
		break;
	case 3:
		wStr = 4158;
		break;
	case 4:
		wStr = 4156;
		break;
	default:
		return;
	}
	D2WinFontDrawText(D2LangStrGetStringByIndex(wStr), 15, nY, dwColor, 0);
}

static void __fastcall UIPartyDrawRowButtonText(ROSTERINFO *ptRoster, DWORD dwState, int nY, BOOL fSameParty, WORD wParty)
{
	DWORD dwColor;
	int nLeft;
	WORD wStr;

	dwColor = 0;
	nLeft = 160;
	switch (dwState)
	{
	case 1:
		if (wParty == 65535)
			return;
		if (fSameParty)
		{
			wStr = 4148;
			dwColor = 2;
			nLeft = 125;
		}
		else
		{
			wStr = 4149;
			dwColor = 8;
			nLeft = 145;
		}
		break;
	case 0:
		wStr = 4150;
		break;
	case 2:
		wStr = 4151;
		break;
	case 3:
		wStr = 4152;
		break;
	case 4:
		wStr = 5103;
		break;
	default:
		D2WinFontSet(0);
		return;
	}
	UICharDrawTextCentered(nLeft, nY - 2, nLeft + 53, (const WORD *)D2LangStrGetStringByIndex(wStr), dwColor);
}

static void __fastcall UIPartyDrawRowButtonAndBoxes(PARTYREC *ptRec, int nY)
{
	D2CELCONTEXT tCelContext;
	PARTYBUTTON *ptButton;
	UNIT *ptPlayer;
	DWORD dwRoom;
	DWORD dwColor;
	BOOL fRed;
	int i;

	ptPlayer = UnitGetPlayer();
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	for (i = 0, ptButton = ptRec->atButtons; i < 5; i++, ptButton++)
	{
		fRed = FALSE;
		if (ptButton->dwButtonIndex != 0 || ptButton->dwButtonState != 1)
		{
			tCelContext.hCelFile = ptButton->hCelFile;
			DWORD f07 = ptButton->dwFrame;
			tCelContext.dwFrame = f07;
			if (ptButton->dwButtonIndex == 1)
			{
				if (f07 < 4 || f07 > 7)
					tCelContext.dwFrame = 4;
			}
			else if (ptButton->dwButtonIndex == 2)
			{
				if (f07 < 12 || f07 > 15)
					tCelContext.dwFrame = 12;
			}
			else if (ptButton->dwButtonIndex == 3)
			{
				if (f07 > 3)
					tCelContext.dwFrame = 0;
			}
			else if (ptButton->dwButtonIndex == 4)
			{
				if (f07 < 8 || f07 > 11)
					tCelContext.dwFrame = 8;
			}
			D2GfxScaleDrawCel(&tCelContext, ptButton->nX, nY, -1, 5, 0);
		}
		if (ptButton->dwButtonIndex != 1)
			continue;
		dwRoom = UnitGetPathRoom_018(ptPlayer);
		if (!dwRoom || !DungeonRoomIsTown_5b(dwRoom))
			fRed = TRUE;
		if (ptRec->nLevel < 9 && !PlayerListGetFlagsMasked(ptPlayer->dwId, ptRec->dwUnitId, 8))
			fRed = TRUE;
		if ((int)RosterGetLevel(RosterGetNext(NULL)) < 9 || fRed)
		{
			dwColor = D2WinPaletteGetColor(255, 0, 0);
			sgbHintFrameColor = (BYTE)dwColor;
			GfxDrawRect(ptButton->nX, nY - 19, 20, 20, dwColor, 1);
		} }
}

static void __fastcall UIPartyDrawRowLevelName(PARTYREC *ptRec, int nY, DWORD dwColor)
{
	Unicode wszText[255];
	WORD *pwszEnd;
	WORD *pw;

	D2LangUnicodestrcpy(wszText, UIGetLevelName(ptRec->dwLevelId));
	pwszEnd = (WORD *)&wszText[254];
	char szDots[5] = "...";
	Unicode wszDots[5];
	if (D2WinFontGetTextWidth(wszText) > 150)
	{
		while (D2WinFontGetTextWidth(wszText) > 140)
			*--pwszEnd = 0;
		D2LangUnicodetoUnicode(wszDots, szDots, 5);
		D2LangUnicodestrcat(wszText, wszDots);
	}
	D2WinFontDrawText(wszText, 105, nY + 12, dwColor, 0);
}

static void __fastcall UIPartyDrawPartyBars(void)
{
	D2CELCONTEXT tCelContext;
	ROSTERINFO *ptRoster;
	DWORD *pdwParty;
	int nY;
	int i;

	ptRoster = RosterGetNext(NULL);
	for (i = 0; i < 8; i++)
		sgadwRosterPartyIds[i] = 65535;
	if (ptRoster)
	{
		pdwParty = sgadwRosterPartyIds;
		do
		{
			*pdwParty = RosterGetSharedParty(ptRoster);
			ptRoster = RosterGetNext(ptRoster);
			pdwParty++;
		} while (ptRoster);
	}
	nY = 67;
	for (i = 0; i < 7; i++, nY += 38)
	{
		if (sgadwRosterPartyIds[i + 1] == sgadwRosterPartyIds[i] || sgadwRosterPartyIds[i] == 65535)
			continue;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPartyBar;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 12, nY, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, 265, nY, -1, 5, 0);
	}
}

static void __fastcall UIPartyDrawButtonHints(void)
{
	PARTYREC *ptRec;
	ROSTERINFO *ptFirst;
	ROSTERINFO *ptRoster;
	int nLeft, nBottom;
	int nCursorX, nCursorY;

	ptRec = sgptPartyRows;
	ptFirst = RosterGetNext(NULL);
	sgbHintFrameColor = (BYTE)D2WinPaletteGetColor(0, 0, 0);
	if (RosterGetSharedParty(ptFirst) != 65535)
	{
		nCursorX = (int)CursorGetX();
		nCursorY = (int)CursorGetY();
		if (nCursorX >= 187 && nCursorX <= 240 && nCursorY >= 17 && nCursorY <= 28)
		{
			UIPartyDrawHintFrame(4120, 0, 213, FALSE);
			{
				int nLeft_ = UIPartyCalcCenteredTextX(4120, 213);
				D2WinFontDrawText(D2LangStrGetStringByIndex(4120), nLeft_, 55, 0, 0);
			}
		}
	}
	ptRoster = RosterGetNext(ptFirst);
	while (ptRec)
	{
		nBottom = ptRec->atButtons[0].nY;
		nLeft = ptRec->atButtons[0].nX;
		nCursorX = (int)CursorGetX();
		nCursorY = (int)CursorGetY();
		if (nCursorX >= nLeft && nCursorX <= nLeft + 53 && nCursorY >= nBottom - 20 && nCursorY <= nBottom && !ptRec->atButtons[0].dwButtonIndex)
		{
			if (ptRec->atButtons[0].dwButtonState == 0)
			{
				UIPartyDrawHintFrame(4100, 4101, 188, TRUE);
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4100, 188);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4100), nLeft_, 50, 0, 0);
				}
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4101, 188);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4101), nLeft_, 65, 0, 0);
				}
			}
			else if (ptRec->atButtons[0].dwButtonState == 2)
			{
				UIPartyDrawHintFrame(4102, 4103, 188, TRUE);
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4102, 188);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4102), nLeft_, 50, 0, 0);
				}
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4103, 188);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4103), nLeft_, 65, 0, 0);
				}
			}
			else if (ptRec->atButtons[0].dwButtonState == 4)
			{
				UIPartyDrawHintFrame(4104, 4105, 188, TRUE);
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4104, 188);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4104), nLeft_, 50, 0, 0);
				}
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4105, 188);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4105), nLeft_, 65, 0, 0);
				}
			}
		}
		ptRec = ptRec->ptNext;
		if (ptRoster)
			ptRoster = RosterGetNext(ptRoster);
	}
}

static void __fastcall UIPartyDrawHintFrame(WORD wStr1, WORD wStr2, int nX, BOOL fTwo)
{
	Unicode wszText1[100];
	int nWidth1, nWidth2;
	int nY, nHeight;

	D2LangUnicodestrcpy(wszText1, (const WORD *)D2LangStrGetStringByIndex(wStr1));
	nWidth1 = D2WinFontGetTextWidth(wszText1);
	nWidth2 = 0;
	if (wStr2)
	{
		Unicode wszText2[100];
		D2LangUnicodestrcpy(wszText2, (const WORD *)D2LangStrGetStringByIndex(wStr2));
		nWidth2 = D2WinFontGetTextWidth(wszText2);
	}
	nY = 35;
	nHeight = 30;
	if (!fTwo)
	{
		nY = 42;
		nHeight = 15;
	}
	if (nWidth1 > nWidth2)
		GfxDrawRect(nX - nWidth1 / 2 - 5, nY, nWidth1 + 10, nHeight, sgbHintFrameColor, 2);
	else
		GfxDrawRect(nX - nWidth2 / 2 - 5, nY, nWidth2 + 10, nHeight, sgbHintFrameColor, 2);
}

static void UIPartyDrawHint1(WORD wStr, int nX, int nY, DWORD dwColor)
{
	UIPartyDrawHintFrame(wStr, 0, nX, FALSE);
	{
		int nLeft_ = UIPartyCalcCenteredTextX(wStr, nX);
		D2WinFontDrawText(D2LangStrGetStringByIndex(wStr), nLeft_, nY, dwColor, 0);
	}
}

static void __fastcall UIPartyDrawBoxHints(void)
{
	PARTYREC *ptRec;
	UNIT *ptPlayer;
	ROSTERINFO *ptRoster;
	DWORD dwRoom;
	int nLeft, nBottom;
	int nCursorX, nCursorY;
	int i;

	ptRec = sgptPartyRows;
	ptRoster = RosterGetNext(RosterGetNext(NULL));
	ptPlayer = UnitGetPlayer();
	sgbHintFrameColor = (BYTE)D2WinPaletteGetColor(0, 0, 0);
	while (ptRec)
	{
		for (i = 1; i < 5; i++)
		{
			nBottom = ptRec->atButtons[i].nY;
			nLeft = ptRec->atButtons[i].nX;
			nCursorX = (int)CursorGetX();
			nCursorY = (int)CursorGetY();
			if (nCursorX < nLeft || nCursorX > nLeft + 20 || nCursorY < nBottom - 20 || nCursorY > nBottom)
				continue;
			if (ptRec->atButtons[i].dwButtonIndex == 1)
			{
				dwRoom = UnitGetPathRoom_018(ptPlayer);
				if ((int)RosterGetLevel(RosterGetNext(NULL)) >= 9)
				{
					if (ptRec->nLevel >= 9)
					{
						if (dwRoom && DungeonRoomIsTown_5b(dwRoom))
						{
							if (RosterTestHostileToEntry(ptRoster))
							{

								UIPartyDrawHintFrame(4108, 4109, 226, TRUE);
								{
									int nLeft_ = UIPartyCalcCenteredTextX(4108, 226);
									D2WinFontDrawText(D2LangStrGetStringByIndex(4108), nLeft_, 50, 0, 0);
								}
								{
									int nLeft_ = UIPartyCalcCenteredTextX(4109, 226);
									D2WinFontDrawText(D2LangStrGetStringByIndex(4109), nLeft_, 65, 0, 0);
								}
							}
							else
							{

								UIPartyDrawHintFrame(4106, 4107, 226, TRUE);
								{
									int nLeft_ = UIPartyCalcCenteredTextX(4106, 226);
									D2WinFontDrawText(D2LangStrGetStringByIndex(4106), nLeft_, 50, 0, 0);
								}
								{
									int nLeft_ = UIPartyCalcCenteredTextX(4107, 226);
									D2WinFontDrawText(D2LangStrGetStringByIndex(4107), nLeft_, 65, 0, 0);
								}
							}
						}
						else
						{

							UIPartyDrawHint1(4121, 226, 55, 1);
						}
					}
					else
					{

						UIPartyDrawHintFrame(4122, 4123, 226, TRUE);
						{
							int nLeft_ = UIPartyCalcCenteredTextX(4122, 226);
							D2WinFontDrawText(D2LangStrGetStringByIndex(4122), nLeft_, 50, 0, 0);
						}
						{
							int nLeft_ = UIPartyCalcCenteredTextX(4123, 226);
							D2WinFontDrawText(D2LangStrGetStringByIndex(4123), nLeft_, 65, 0, 0);
						}
					}
				}
				else
				{

					UIPartyDrawHintFrame(4122, 4123, 226, TRUE);
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4122, 226);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4122), nLeft_, 50, 0, 0);
					}
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4123, 226);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4123), nLeft_, 65, 0, 0);
					}
				}
			}
			else if (ptRec->atButtons[i].dwButtonIndex == 2)
			{

				if (RosterTestLootAllowed(ptRoster))
				{
					UIPartyDrawHintFrame(4112, 4113, 248, TRUE);
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4112, 248);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4112), nLeft_, 50, 0, 0);
					}
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4113, 248);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4113), nLeft_, 65, 0, 0);
					}
				}
				else
				{
					UIPartyDrawHintFrame(4110, 4111, 248, TRUE);
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4110, 248);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4110), nLeft_, 50, 0, 0);
					}
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4111, 248);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4111), nLeft_, 65, 0, 0);
					}
				}
			}
			else if (ptRec->atButtons[i].dwButtonIndex == 3)
			{

				if (RosterTestHearOff(ptRoster))
				{
					UIPartyDrawHintFrame(4114, 4115, 276, TRUE);
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4114, 276);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4114), nLeft_, 50, 0, 0);
					}
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4115, 276);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4115), nLeft_, 65, 0, 0);
					}
				}
				else
				{
					UIPartyDrawHintFrame(4116, 4117, 276, TRUE);
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4116, 276);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4116), nLeft_, 50, 0, 0);
					}
					{
						int nLeft_ = UIPartyCalcCenteredTextX(4117, 276);
						D2WinFontDrawText(D2LangStrGetStringByIndex(4117), nLeft_, 65, 0, 0);
					}
				}
			}
			else if (ptRec->atButtons[i].dwButtonIndex == 4)
			{
				if (RosterTestSquelched(ptRoster))
				{
					UIPartyDrawHint1(4119, 296, 55, 0);
				}
				else
				{
					UIPartyDrawHint1(4118, 296, 55, 0);
				}
			}
		}
		ptRec = ptRec->ptNext;
		if (ptRoster)
			ptRoster = RosterGetNext(ptRoster); }
}

void __stdcall UIPartyOnLButtonDown(_PARAMS *ptMsg)
{
	PARTYREC *ptRec;
	UNIT *ptPlayer;
	ROSTERINFO *ptRoster;
	DWORD dwRoom;
	int nCursorX, nX, nY, i;
	int nLeft, nBottom;
	DWORD dwFrame;

	nCursorX = (int)CursorGetX();
	ptRoster = RosterGetNext(RosterGetNext(NULL));
	ptRec = sgptPartyRows;
	ptPlayer = UnitGetPlayer();
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nX >= 278 && nX <= 310 && nY >= 389 && nY <= 421)
	{
		sgdwCloseButtonHeld = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nCursorX < 320)
	{
		if (ptRec)
		for (;;)
		{
			for (i = 0; i < 5; i++)
			{
				nBottom = ptRec->atButtons[i].nY;
				nLeft = ptRec->atButtons[i].nX;
				if (ptRec->atButtons[i].dwKind == 0)
				{
					nX = (int)CursorGetX();
					nY = (int)CursorGetY();
					if (nX < nLeft || nX > nLeft + 20 || nY < nBottom - 20 || nY > nBottom)
						continue;
					if (ptRec->atButtons[i].dwButtonIndex == 1)
					{
						if ((int)RosterGetLevel(RosterGetNext(NULL)) < 9)
						{
							ptMsg->dwHandled = 1;
							ptMsg->dwResult = 0;
							SMsgBreakHandlerChain(ptMsg);
							return;
						}
						if (ptRec->atButtons[i].dwButtonIndex == 1)
						{
							dwRoom = UnitGetPathRoom_018(ptPlayer);
							if (!dwRoom || !DungeonRoomIsTown_5b(dwRoom))
								continue;
						}
					}
					dwFrame = ptRec->atButtons[i].dwFrame;
					if (ptRec->atButtons[i].dwPressed)
						continue;
					ptRec->atButtons[i].dwFrame = dwFrame + 1;
					ptRec->atButtons[i].dwPressed = 1;
					sgdwRowBoxHeld = 1;
					ptMsg->dwHandled = 1;
					ptMsg->dwResult = 0;
					SMsgBreakHandlerChain(ptMsg);
					return;
				}
				nX = (int)CursorGetX();
				nY = (int)CursorGetY();
				if (nX < nLeft || nX > nLeft + 53 || nY < nBottom - 20 || nY > nBottom)
					continue;
				if (ptRec->atButtons[i].dwButtonState != 1)
					ptRec->atButtons[i].dwFrame = 1;
				ptRec->atButtons[i].dwPressed = 1;
				sgdwRowBoxHeld = 1;
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
			ptRec = ptRec->ptNext;
			if (ptRoster)
				ptRoster = RosterGetNext(ptRoster);
			if (!ptRec)
				break;
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
}

void __stdcall UIPartyOnLButtonUp(_PARAMS *ptMsg)
{
	PARTYREC *ptRec;
	UNIT *ptPlayer;
	ROSTERINFO *ptFirst;
	ROSTERINFO *ptRoster;
	DWORD dwRoom;
	DWORD dwSet;
	int nCursorX, nX, nY, i;
	int nLeft, nBottom;
	DWORD dwFrame;

	nCursorX = (int)CursorGetX();
	ptFirst = RosterGetNext(NULL);
	ptRec = sgptPartyRows;
	sgdwCloseButtonHeld = 0;
	ptPlayer = UnitGetPlayer();
	if (nCursorX < 320)
	{
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 278 && nX <= 310 && nY >= 389 && nY <= 421)
		{
			UIChangeState(22, 1, 0);
			GameButtonsClear();
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 187 && nX <= 240 && nY >= 17 && nY <= 28 && RosterGetSharedParty(ptFirst) != 65535)
		{
			RosterLeaveParty();
			GameButtonsClear();
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (sgdwRowBoxHeld)
		{
			ptRoster = RosterGetNext(ptFirst);
			if (ptRec)
			for (;;)
			{
				for (i = 0; i < 5; i++)
				{
					if (ptRec->atButtons[i].dwKind == 0)
					{
						nBottom = ptRec->atButtons[i].nY;
						nLeft = ptRec->atButtons[i].nX;
						nX = (int)CursorGetX();
						nY = (int)CursorGetY();
						if (nX < nLeft || nX > nLeft + 20 || nY < nBottom - 20 || nY > nBottom)
							continue;
						if (ptRec->atButtons[i].dwButtonIndex == 1)
						{
							if ((int)RosterGetLevel(RosterGetNext(NULL)) < 9)
							{
								ptMsg->dwHandled = 1;
								ptMsg->dwResult = 0;
								SMsgBreakHandlerChain(ptMsg);
								return;
							}
							if (ptRec->atButtons[i].dwButtonIndex == 1)
							{
								dwRoom = UnitGetPathRoom_018(ptPlayer);
								if (!dwRoom || !DungeonRoomIsTown_5b(dwRoom))
									continue;
							}
						}
						dwSet = 0;
						switch (ptRec->atButtons[i].dwButtonIndex)
						{
						case 1:
							RosterToggleHostile(ptRoster);
							dwSet = RosterTestHostileToEntry(ptRoster);
							break;
						case 2:
							RosterToggleLootAllowed(ptRoster);
							dwSet = RosterTestLootAllowed(ptRoster);
							break;
						case 3:
							RosterToggleHearOff(ptRoster);
							dwSet = RosterTestHearOff(ptRoster);
							break;
						case 4:
							RosterToggleSquelched(ptRoster);
							dwSet = RosterTestSquelched(ptRoster);
							break;
						}
						dwFrame = ptRec->atButtons[i].dwFrame;
						if (dwSet)
						{
							dwFrame += 2;
							ptRec->atButtons[i].dwFrame = dwFrame;
						}
						else
						{
							ptRec->atButtons[i].dwFrame = dwFrame;
						}
						continue;
					}
					nBottom = ptRec->atButtons[i].nY;
					nLeft = ptRec->atButtons[i].nX;
					nX = (int)CursorGetX();
					nY = (int)CursorGetY();
					if (nX < nLeft || nX > nLeft + 53 || nY < nBottom - 20 || nY > nBottom)
						continue;
					if (ptRec->atButtons[i].dwButtonState != 1)
					{
						DWORD dwUnitId;
						DWORD dwState;
						PARTYREC *ptEntry;

						dwUnitId = ptRec->dwUnitId;
						RosterOnButtonPressed(ptRoster);
						dwState = RosterGetButton(ptRoster);
						ptEntry = UIPartyFindRow(dwUnitId);
#line 1016
						D2ASSERT(ptEntry != NULL);
						ptEntry->atButtons[i].dwButtonState = dwState;
					}
					GameButtonsClear();
					ptMsg->dwHandled = 1;
					ptMsg->dwResult = 0;
					SMsgBreakHandlerChain(ptMsg);
					return;
				}
				ptRec = ptRec->ptNext;
				if (ptRoster)
					ptRoster = RosterGetNext(ptRoster);
				if (!ptRec)
					break;
			}
			sgdwRowBoxHeld = 0;
		}
		else
		{
			for (; ptRec; ptRec = ptRec->ptNext)
				for (i = 0; i < 5; i++)
					if (ptRec->atButtons[i].dwPressed)
					{
						ptRec->atButtons[i].dwFrame--;
						ptRec->atButtons[i].dwPressed = 0;
					}
		}
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
}

void __fastcall UIPartyLoadCels(void)
{
	sghParty = UILoadCel("Menu\\party");
	sghPartyButtons = UILoadCel("Menu\\partybuttons");
	sghPartyBoxes = UILoadCel("Menu\\partyboxes");
	sghGoldButton = UILoadCel("Panel\\inv_goldbtn");
	sghPartyBar = UILoadCel("Menu\\partybar");
}

void __fastcall UIPartyUnloadCels(void)
{
	ArchiveFreeCel(sghParty);
	ArchiveFreeCel(sghPartyButtons);
	ArchiveFreeCel(sghPartyBoxes);
	ArchiveFreeCel(sghGoldButton);
	ArchiveFreeCel(sghPartyBar);
	sghParty = NULL;
	sghPartyButtons = NULL;
	sghPartyBoxes = NULL;
	sghGoldButton = NULL;
	sghPartyBar = NULL;
}

HCELFILE __fastcall UIPartyGetGoldButtonCel(void)
{
	return sghGoldButton;
}
