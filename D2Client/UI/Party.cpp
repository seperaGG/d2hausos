#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\Party.cpp"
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
 	int			nTextY;
 	PARTYREC	*ptNext;
};
#pragma pack(pop)

extern int gnUiPanelX;
extern int gnUiPanelY;

static WORD sgawPartyHostileHints[2][4] = { { 10115, 10111, 10113, 10110 }, { 10115, 10112, 10114, 10110 } };
static WORD sgawPartyLootHints[2][4] = { { 10121, 10119, 10117, 10116 }, { 10121, 10120, 10118, 10116 } };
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
static BOOL __fastcall UIPartyCursorInBox(int nX, int nY, int nWidth, int nHeight);
static void __fastcall UIPartyDrawHint(WORD wStr1, WORD wStr2, int nX, int nUnused, int nY1, int nY2, DWORD dwColor);
BOOL __fastcall RosterTestOwnHostileToEntry(ROSTERINFO *ptRoster);
BOOL __fastcall RosterTestEntryLootToOwn(ROSTERINFO *ptRoster);
BOOL __fastcall RosterTestOwnLootToEntry(ROSTERINFO *ptRoster);
BOOL __fastcall RosterTestEntryMale(ROSTERINFO *ptRoster);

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
#line 263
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
#line 332
		ptRec = (PARTYREC *)D2ALLOC2(sizeof(PARTYREC));
		memset(ptRec, 0, 209);
		ptRec->nTextY = nY + 13;
		UIPartySetButton(&ptRec->atButtons[0], 1, 190, nY, sghPartyButtons, 0, 0, RosterGetButton(ptRoster));
		UIPartySetButton(&ptRec->atButtons[1], 0, 14, nY + 7, sghPartyBoxes, RosterTestHostileToEntry(ptRoster) ? 6 : 4, 1, 0);
		UIPartySetButton(&ptRec->atButtons[2], 0, 245, nY, sghPartyBoxes, RosterTestLootAllowed(ptRoster) ? 14 : 12, 2, 0);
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

static void UIPartyDrawBackground(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghParty;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 256, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 256, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0);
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
#line 528
	pwszName = (WORD *)D2ALLOC2(2 * nLength);
	D2LangUnicodetoUnicode(pwszName, pszName, (int)nLength);
	UICharDrawTextCentered(gnUiPanelX + 20, 31 - gnUiPanelY, gnUiPanelX + 190, pwszName, 0);
	D2WinFontSet(0);
#line 537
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
	while (ptRec && ptRoster && nRows < 8)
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
		UIPartyDrawCelFrame(sghPartyButtons, 227, 35, 0);
		UICharDrawTextCentered(gnUiPanelX + 227, 33 - gnUiPanelY, gnUiPanelX + 280, (const WORD *)D2LangStrGetStringByIndex(4152), 2);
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
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 278, 421 - gnUiPanelY, -1, 5, 0);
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
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(4143), gnUiPanelX + 293, 386 - gnUiPanelY, 0, 1);
}

static void __fastcall UIPartyDrawCelFrame(HCELFILE hCel, int nX, int nY, DWORD dwFrame)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = hCel;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCel(&tCelContext, nX + gnUiPanelX, nY - gnUiPanelY, -1, 5, 0);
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
	D2WinFontDrawText(wszText, gnUiPanelX + 266, nY - gnUiPanelY, dwColor, 0);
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
	D2WinFontDrawText(wszName, gnUiPanelX + 36, nY - gnUiPanelY - 2, dwColor, 0);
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
	case 5:
		wStr = 10097;
		break;
	case 6:
		wStr = 10098;
		break;
	default:
		return;
	}
	D2WinFontDrawText(D2LangStrGetStringByIndex(wStr), gnUiPanelX + 36, nY - gnUiPanelY, dwColor, 0);
}

static void __fastcall UIPartyDrawRowButtonText(ROSTERINFO *ptRoster, DWORD dwState, int nY, BOOL fSameParty, WORD wParty)
{
	DWORD dwColor;
	int nLeft;
	WORD wStr;

	dwColor = 0;
	nLeft = 190;
	switch (dwState)
	{
	case 1:
		if (wParty == 65535)
			return;
		if (fSameParty)
		{
			wStr = 4148;
			dwColor = 2;
			nLeft = 155;
		}
		else
		{
			wStr = 4149;
			dwColor = 8;
			nLeft = 175;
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
	nLeft += gnUiPanelX;
	UICharDrawTextCentered(nLeft, nY - gnUiPanelY - 2, nLeft + 53, (const WORD *)D2LangStrGetStringByIndex(wStr), dwColor);
}

static void __fastcall UIPartyDrawRowButtonAndBoxes(PARTYREC *ptRec, int nY)
{
	D2CELCONTEXT tCelContext;
	PARTYBUTTON *ptButton;
	UNIT *ptPlayer;
	DWORD dwRoom;
	DWORD dwColor;
	DWORD dwFrame;
	BOOL fRed;
	int i;

	ptPlayer = UnitGetPlayer();
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	for (i = 0, ptButton = ptRec->atButtons; i < 5; i++, ptButton++)
	{
		if (ptButton->dwButtonIndex != 0 || ptButton->dwButtonState != 1)
		{
			tCelContext.hCelFile = ptButton->hCelFile;
			dwFrame = ptButton->dwFrame;
			tCelContext.dwFrame = dwFrame;
			switch (ptButton->dwButtonIndex)
			{
			case 1:
				if (dwFrame < 4 || dwFrame > 7)
					tCelContext.dwFrame = 4;
				D2GfxScaleDrawCel(&tCelContext, ptButton->nX + gnUiPanelX, ptButton->nY - gnUiPanelY, -1, 5, 0);
				break;
			case 2:
				if (dwFrame < 12 || dwFrame > 15)
					tCelContext.dwFrame = 12;
				if (ClientTestHardcore())
					D2GfxScaleDrawCel(&tCelContext, ptButton->nX + gnUiPanelX, ptButton->nY - gnUiPanelY, -1, 5, 0);
				break;
			case 3:
				if (dwFrame > 3)
					tCelContext.dwFrame = 0;
				D2GfxScaleDrawCel(&tCelContext, ptButton->nX + gnUiPanelX, ptButton->nY - gnUiPanelY, -1, 5, 0);
				break;
			case 4:
				if (dwFrame < 8 || dwFrame > 11)
					tCelContext.dwFrame = 8;
				D2GfxScaleDrawCel(&tCelContext, ptButton->nX + gnUiPanelX, ptButton->nY - gnUiPanelY, -1, 5, 0);
				break;
			default:
				D2GfxScaleDrawCel(&tCelContext, ptButton->nX + gnUiPanelX, ptButton->nY - gnUiPanelY, -1, 5, 0);
				break;
			}
		}
		if (ptButton->dwButtonIndex != 1)
			continue;
		fRed = FALSE;
		dwRoom = UnitGetPathRoom(ptPlayer);
		if (!dwRoom || !DungeonRoomIsTown(dwRoom))
			fRed = TRUE;
		if (ptRec->nLevel < 9 && !PlayerListGetFlagsMasked(ptPlayer->dwId, ptRec->dwUnitId, 8))
			fRed = TRUE;
		if ((int)RosterGetLevel(RosterGetNext(NULL)) < 9 || fRed)
		{
			dwColor = D2WinPaletteGetColor(255, 0, 0);
			sgbHintFrameColor = (BYTE)dwColor;
			GfxDrawRect(ptButton->nX + gnUiPanelX, ptButton->nY - gnUiPanelY - 19, 20, 20, dwColor, 1);
		}
	}
}

static void __fastcall UIPartyDrawRowLevelName(PARTYREC *ptRec, int nY, DWORD dwColor)
{
	Unicode wszText[255];
	WORD *pwszEnd;
	Unicode wLast;
	int nMaxWidth;

	D2LangUnicodestrcpy(wszText, UIGetLevelName(ptRec->dwLevelId));
	pwszEnd = (WORD *)&wszText[254];
	if (D2WinFontGetTextWidth(wszText) > 140)
	{
		wLast = wszText[D2LangUnicodestrlen(wszText) - 1];
		char szDots[5] = "....";
		Unicode wszDots[5];
		D2LangUnicodetoUnicode(wszDots, szDots, 5);
		wszDots[3] = wLast;
		nMaxWidth = 139 - D2WinFontGetTextWidth(wszDots);
		while (D2WinFontGetTextWidth(wszText) > nMaxWidth)
			*--pwszEnd = 0;
		D2LangUnicodestrcat(wszText, wszDots);
	}
	D2WinFontDrawText(wszText, gnUiPanelX + 126, nY - gnUiPanelY + 12, dwColor, 0);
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
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 12, nY - gnUiPanelY, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 267, nY - gnUiPanelY, -1, 5, 0);
	}
}

static BOOL __fastcall UIPartyCursorInBox(int nX, int nY, int nWidth, int nHeight)
{
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= gnUiPanelX + nX && nCursorX <= gnUiPanelX + nX + nWidth && nCursorY >= nY - gnUiPanelY - nHeight && nCursorY <= nY - gnUiPanelY)
		return TRUE;
	return FALSE;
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
		if (nCursorX >= gnUiPanelX + 227 && nCursorX <= gnUiPanelX + 280 && nCursorY >= 24 - gnUiPanelY && nCursorY <= 35 - gnUiPanelY)
		{
			UIPartyDrawHintFrame(4120, 0, 213, FALSE);
			{
				int nLeft_ = UIPartyCalcCenteredTextX(4120, 213);
				D2WinFontDrawText(D2LangStrGetStringByIndex(4120), gnUiPanelX + nLeft_, 55 - gnUiPanelY, 0, 0);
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
		if (nCursorX >= gnUiPanelX + nLeft && nCursorX <= gnUiPanelX + nLeft + 53 && nCursorY >= nBottom - gnUiPanelY - 20 && nCursorY <= nBottom - gnUiPanelY && !ptRec->atButtons[0].dwButtonIndex)
		{
			if (ptRec->atButtons[0].dwButtonState == 0)
			{
				UIPartyDrawHintFrame(4100, 4101, 218, TRUE);
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4100, 218);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4100), gnUiPanelX + nLeft_, 50 - gnUiPanelY, 0, 0);
				}
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4101, 218);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4101), gnUiPanelX + nLeft_, 65 - gnUiPanelY, 0, 0);
				}
			}
			else if (ptRec->atButtons[0].dwButtonState == 2)
			{
				UIPartyDrawHintFrame(4102, 4103, 218, TRUE);
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4102, 218);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4102), gnUiPanelX + nLeft_, 50 - gnUiPanelY, 0, 0);
				}
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4103, 218);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4103), gnUiPanelX + nLeft_, 65 - gnUiPanelY, 0, 0);
				}
			}
			else if (ptRec->atButtons[0].dwButtonState == 4)
			{
				UIPartyDrawHintFrame(4104, 4105, 218, TRUE);
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4104, 218);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4104), gnUiPanelX + nLeft_, 50 - gnUiPanelY, 0, 0);
				}
				{
					int nLeft_ = UIPartyCalcCenteredTextX(4105, 218);
					D2WinFontDrawText(D2LangStrGetStringByIndex(4105), gnUiPanelX + nLeft_, 65 - gnUiPanelY, 0, 0);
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
		GfxDrawRect(gnUiPanelX - nWidth1 / 2 + nX - 5, nY - gnUiPanelY, nWidth1 + 10, nHeight, sgbHintFrameColor, 2);
	else
		GfxDrawRect(gnUiPanelX - nWidth2 / 2 + nX - 5, nY - gnUiPanelY, nWidth2 + 10, nHeight, sgbHintFrameColor, 2);
}

static void __fastcall UIPartyDrawBoxHints(void)
{
	PARTYREC *ptRec;
	UNIT *ptPlayer;
	ROSTERINFO *ptRoster;
	PARTYBUTTON *ptButton;
	DWORD dwRoom;
	const char *pszName;
	BOOL fInTown;
	BOOL fOwnHostile, fOwnLoot, fEntryHostile, fEntryLoot;
	DWORD dwColor1, dwColor2;
	int nHeight, nWidth1, nWidth2;
	int nLeft, nBottom, nTextY;
	int nCursorX, nCursorY;
	int i;

	ptRec = sgptPartyRows;
	ptRoster = RosterGetNext(NULL);
	ptPlayer = UnitGetPlayer();
	dwRoom = UnitGetPathRoom(ptPlayer);
	fInTown = FALSE;
	ptRoster = RosterGetNext(ptRoster);
	sgbHintFrameColor = (BYTE)D2WinPaletteGetColor(0, 0, 0);
	if (dwRoom && DungeonRoomIsTown(dwRoom))
		fInTown = TRUE;
	while (ptRec)
	{
		nTextY = ptRec->nTextY;
		nCursorX = (int)CursorGetX();
		nCursorY = (int)CursorGetY();
		if (nCursorX >= gnUiPanelX + 36 && nCursorX <= gnUiPanelX + 140 && nCursorY >= nTextY - gnUiPanelY - 26 && nCursorY <= nTextY - gnUiPanelY)
		{
			dwColor1 = 0;
			dwColor2 = 0;
			Unicode wszLine1[128];
			Unicode wszLine2[128];
			Unicode wszName[128];
			nHeight = 16;
			pszName = RosterGetName(ptRoster);
			if (!pszName)
			{
				char szName[128];

				strcpy(szName, "ERROR PLAYER NAME");
				pszName = szName;
			}
			D2LangUnicodetoUnicode(wszName, pszName, 128);
			fOwnHostile = RosterTestOwnHostileToEntry(ptRoster);
			fOwnLoot = RosterTestOwnLootToEntry(ptRoster);
			fEntryHostile = RosterTestEntryHostileToOwn(ptRoster);
			fEntryLoot = RosterTestEntryLootToOwn(ptRoster);
			if (fOwnHostile == fEntryHostile)
			{
				if (RosterTestEntryMale(ptRoster))
					D2LangUnicodestrcpy(wszLine1, (const WORD *)D2LangStrGetStringByIndex(sgawPartyHostileHints[0][fOwnHostile * 2 + fEntryHostile]));
				else
					D2LangUnicodestrcpy(wszLine1, (const WORD *)D2LangStrGetStringByIndex(sgawPartyHostileHints[1][fOwnHostile * 2 + fEntryHostile]));
			}
			else
			{
				if (RosterTestEntryMale(ptRoster))
					D2LangUnicodesprintf(128, wszLine1, D2LangStrGetStringByIndex(sgawPartyHostileHints[0][fOwnHostile * 2 + fEntryHostile]), wszName);
				else
					D2LangUnicodesprintf(128, wszLine1, D2LangStrGetStringByIndex(sgawPartyHostileHints[1][fOwnHostile * 2 + fEntryHostile]), wszName);
			}
			if (ClientTestHardcore())
			{
				nHeight = 30;
				if (fOwnLoot == fEntryLoot)
				{
					if (RosterTestEntryMale(ptRoster))
						D2LangUnicodestrcpy(wszLine2, (const WORD *)D2LangStrGetStringByIndex(sgawPartyLootHints[0][fOwnLoot * 2 + fEntryLoot]));
					else
						D2LangUnicodestrcpy(wszLine2, (const WORD *)D2LangStrGetStringByIndex(sgawPartyLootHints[1][fOwnLoot * 2 + fEntryLoot]));
				}
				else
				{
					if (RosterTestEntryMale(ptRoster))
						D2LangUnicodesprintf(128, wszLine2, D2LangStrGetStringByIndex(sgawPartyLootHints[0][fOwnLoot * 2 + fEntryLoot]), wszName);
					else
						D2LangUnicodesprintf(128, wszLine2, D2LangStrGetStringByIndex(sgawPartyLootHints[1][fOwnLoot * 2 + fEntryLoot]), wszName);
				}
			}
			if (fOwnHostile)
				dwColor1 = 8;
			if (fEntryHostile)
				dwColor1 = 1;
			if (fOwnLoot)
				dwColor2 = 9;
			if (fEntryLoot)
				dwColor2 = 4;
			nWidth1 = D2WinFontGetTextWidth(wszLine1) + 10;
			nWidth2 = D2WinFontGetTextWidth(wszLine2) + 10;
			GfxDrawRect(gnUiPanelX + 36, 35 - gnUiPanelY, nWidth1 > nWidth2 ? nWidth1 : nWidth2, nHeight, sgbHintFrameColor, 2);
			D2WinFontDrawText(wszLine1, gnUiPanelX + 41, 50 - gnUiPanelY, dwColor1, 0);
			D2WinFontDrawText(wszLine2, gnUiPanelX + 41, 65 - gnUiPanelY, dwColor2, 0);
		}
		else
		{
			for (i = 1, ptButton = &ptRec->atButtons[1]; i < 5; i++, ptButton++)
			{
				nBottom = ptButton->nY;
				nLeft = ptButton->nX;
				nCursorX = (int)CursorGetX();
				nCursorY = (int)CursorGetY();
				if (nCursorX < gnUiPanelX + nLeft || nCursorX > gnUiPanelX + nLeft + 20 || nCursorY < nBottom - gnUiPanelY - 20 || nCursorY > nBottom - gnUiPanelY)
					continue;
				if (ptButton->dwButtonIndex == 1)
				{
					if ((int)RosterGetLevel(RosterGetNext(NULL)) >= 9 && ptRec->nLevel >= 9)
					{
						if (!fInTown)
						{
							UIPartyDrawHint(4121, 0, 110, 0, 55, 0, 1);
							return;
						}
						if (RosterTestHostileToEntry(ptRoster))
							UIPartyDrawHint(4108, 4109, 110, 0, 50, 65, 0);
						else
							UIPartyDrawHint(4106, 4107, 110, 0, 50, 65, 0);
						return;
					}
					UIPartyDrawHint(4122, 4123, 160, 0, 50, 65, 0);
					return;
				}
				else if (ptButton->dwButtonIndex == 2)
				{
					if (ClientTestHardcore())
					{
						if (RosterTestLootAllowed(ptRoster))
							UIPartyDrawHint(4112, 4113, 255, 0, 50, 65, 0);
						else
							UIPartyDrawHint(4110, 4111, 255, 0, 50, 65, 0);
						return;
					}
				}
				else if (ptButton->dwButtonIndex == 3)
				{
					if (RosterTestHearOff(ptRoster))
						UIPartyDrawHint(4114, 4115, 276, 0, 50, 65, 0);
					else
						UIPartyDrawHint(4116, 4117, 276, 0, 50, 65, 0);
					return;
				}
				else if (ptButton->dwButtonIndex == 4)
				{
					if (RosterTestSquelched(ptRoster))
						UIPartyDrawHint(4119, 0, 296, 0, 55, 0, 0);
					else
						UIPartyDrawHint(4118, 0, 296, 0, 55, 0, 0);
					return;
				}
			}
		}
		ptRec = ptRec->ptNext;
		if (ptRoster)
			ptRoster = RosterGetNext(ptRoster);
	}
}

static void __fastcall UIPartyDrawHint(WORD wStr1, WORD wStr2, int nX, int nUnused, int nY1, int nY2, DWORD dwColor)
{
	if (!wStr2)
	{
		UIPartyDrawHintFrame(wStr1, 0, nX, FALSE);
		D2WinFontDrawText(D2LangStrGetStringByIndex(wStr1), gnUiPanelX + UIPartyCalcCenteredTextX(wStr1, nX), nY1 - gnUiPanelY, dwColor, 0);
		return;
	}
	UIPartyDrawHintFrame(wStr1, wStr2, nX, TRUE);
	D2WinFontDrawText(D2LangStrGetStringByIndex(wStr1), gnUiPanelX + UIPartyCalcCenteredTextX(wStr1, nX), nY1 - gnUiPanelY, dwColor, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(wStr2), gnUiPanelX + UIPartyCalcCenteredTextX(wStr2, nX), nY2 - gnUiPanelY, dwColor, 0);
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
	if (nX >= gnUiPanelX + 278 && nX <= gnUiPanelX + 310 && nY >= 389 - gnUiPanelY && nY <= 421 - gnUiPanelY)
	{
		sgdwCloseButtonHeld = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nCursorX < gnScreenWidth / 2)
	{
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
					if (nX < gnUiPanelX + nLeft || nX > gnUiPanelX + nLeft + 20 || nY < nBottom - gnUiPanelY - 20 || nY > nBottom - gnUiPanelY)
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
							dwRoom = UnitGetPathRoom(ptPlayer);
							if (!dwRoom || !DungeonRoomIsTown(dwRoom))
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
				nBottom = ptRec->atButtons[i].nY;
				nLeft = ptRec->atButtons[i].nX;
				nX = (int)CursorGetX();
				nY = (int)CursorGetY();
				if (nX < gnUiPanelX + nLeft || nX > gnUiPanelX + nLeft + 53 || nY < nBottom - gnUiPanelY - 20 || nY > nBottom - gnUiPanelY)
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
	char szCommand[512];
	CLIENTCOMINT *ptComInt;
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
	if (nCursorX < gnScreenWidth / 2)
	{
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= gnUiPanelX + 278 && nX <= gnUiPanelX + 310 && nY >= 389 - gnUiPanelY && nY <= 421 - gnUiPanelY)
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
		if (nX >= gnUiPanelX + 227 && nX <= gnUiPanelX + 280 && nY >= 24 - gnUiPanelY && nY <= 35 - gnUiPanelY && RosterGetSharedParty(ptFirst) != 65535)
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
			if (ptRoster)
			{
				while (1)
				{
					if (!ptRec)
						break;
					for (i = 0; i < 5; i++)
					{
						if (ptRec->atButtons[i].dwKind == 0)
						{
							nBottom = ptRec->atButtons[i].nY;
							nLeft = ptRec->atButtons[i].nX;
							nX = (int)CursorGetX();
							nY = (int)CursorGetY();
							if (nX < gnUiPanelX + nLeft || nX > gnUiPanelX + nLeft + 20 || nY < nBottom - gnUiPanelY - 20 || nY > nBottom - gnUiPanelY)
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
									dwRoom = UnitGetPathRoom(ptPlayer);
									if (!dwRoom || !DungeonRoomIsTown(dwRoom))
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
								if (ClientTestHardcore())
								{
									RosterToggleLootAllowed(ptRoster);
									dwSet = RosterTestLootAllowed(ptRoster);
								}
								break;
							case 3:
								RosterToggleHearOff(ptRoster);
								dwSet = RosterTestHearOff(ptRoster);
								break;
							case 4:
								RosterToggleSquelched(ptRoster);
								dwSet = RosterTestSquelched(ptRoster);
								ptComInt = (CLIENTCOMINT *)ClientGetComInt();
								if (ptComInt)
								{
									if (dwSet)
										strcpy(szCommand, "/squelch ");
									else
										strcpy(szCommand, "/unsquelch ");
									strcat(szCommand, RosterGetName(ptRoster));
									ptComInt->field_10(szCommand);
								}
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
						if (nX < gnUiPanelX + nLeft || nX > gnUiPanelX + nLeft + 53 || nY < nBottom - gnUiPanelY - 20 || nY > nBottom - gnUiPanelY)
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
#line 1250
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
					ptRoster = RosterGetNext(ptRoster);
					if (!ptRoster)
						break;
				}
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
	if (sghParty)
	{
		ArchiveFreeCel(sghParty);
		sghParty = NULL;
	}
	if (sghPartyButtons)
	{
		ArchiveFreeCel(sghPartyButtons);
		sghPartyButtons = NULL;
	}
	if (sghPartyBoxes)
	{
		ArchiveFreeCel(sghPartyBoxes);
		sghPartyBoxes = NULL;
	}
	if (sghGoldButton)
	{
		ArchiveFreeCel(sghGoldButton);
		sghGoldButton = NULL;
	}
	if (sghPartyBar)
	{
		ArchiveFreeCel(sghPartyBar);
		sghPartyBar = NULL;
	}
}

HCELFILE __fastcall UIPartyGetGoldButtonCel(void)
{
	return sghGoldButton;
}