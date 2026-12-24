#include "D2Client.h"

#define HelpMsgX(ptMsg)	((int)(WORD)(ptMsg)->dwLParam)
#define HelpMsgY(ptMsg)	((int)((ptMsg)->dwLParam >> 16))

static void __fastcall CmdOnCancel(void);
static void __fastcall CmdOnAccept(void);
static void __fastcall CmdOnDefault(void);
static void __stdcall CmdAssignOnMouseDown(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnKeyDown(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnKeyUp(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnMButtonDown(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnXButtonDown(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnWheel(_PARAMS *ptMsg);

#define CmdPanelLeft() ((gnScreenWidth - 620) / 2)

#define CmdPanelTop() ((gnVisibleHeight - 420) / 2)

#define CmdPanelRight() (CmdPanelLeft() + (gnScreenWidth - CmdPanelLeft() * 2))

#define CmdPanelHeight() (CmdPanelTop() + 369 - CmdPanelTop())

#define CmdColumnWidth() ((gnScreenWidth - CmdPanelLeft() * 2 - 49) / 3)

#define CmdListRows() ((CmdPanelTop() + 364 - (CmdPanelTop() + 40)) / 18)

#define CmdVisibleRows() (CmdListRows() - 3)

#define CmdDrawnRows() ((CmdPanelTop() + 310 - (CmdPanelTop() + 40)) / 18)

#define CmdTrackCels() ((CmdPanelTop() + 305 - (CmdPanelTop() + 47)) / 12)

#define CmdRowTrackCels() ((CmdListRows() * 18 - 78) / 12 + 1)

static int sgnCmdThumb = (gnVisibleHeight - 420) / 2 + 47;
static int sgnCmdRows = 0;
static int sgnCmdThumbCels = 0;
static int sgnCmdTopMax = 0;
static BOOL sgfCmdDown = 0;
static BOOL sgfCmdMissed = 0;
static BOOL sgafCmdHeld[7] = { 0 };
static int sgnCmdThumbAt = 0;
static int sgnCmdGrabY = 0;
static int sgnCmdTop = 0;
static int sgnCmdRow = 0;
static int sgnCmdButton = 0;
static BOOL sgfCmdAssign = 0;
static HCELFILE sghCmdSlider = 0;
static DWORD sgdwCmdScrollTick = 0;
static DWORD sgdwCmdMessage = 0;
static DWORD sgdwCmdMessageTick = 0;
static DWORD sgdwCmdFrames = 0;
static int sgnCmdMouseX = 0;
static int sgnCmdMouseY = 0;

static CMDROW sgatCmdRowsClassic[51] =
{
	{ 0, 3924 },
	{ 1, 3925 },
	{ 2, 3926 },
	{ 3, 3927 },
	{ 4, 3928 },
	{ 6, 3933 },
	{ 57 },
	{ 12, 3934 },
	{ 13, 3935 },
	{ 14, 3936 },
	{ 15, 3937 },
	{ 16, 3938 },
	{ 17, 3939 },
	{ 18, 3940 },
	{ 19, 3941 },
	{ 20, 3942 },
	{ 21, 3943 },
	{ 39, 3944 },
	{ 40, 3945 },
	{ 57 },
	{ 22, 3946 },
	{ 23, 3947 },
	{ 24, 3948 },
	{ 25, 3949 },
	{ 26, 3950 },
	{ 57 },
	{ 5, 3929 },
	{ 34, 3966 },
	{ 35, 3967 },
	{ 36, 3968 },
	{ 37, 3969 },
	{ 43, 3982 },
	{ 57 },
	{ 7, 3930 },
	{ 8, 3931 },
	{ 9, 3983 },
	{ 10, 3985 },
	{ 11, 3984 },
	{ 57 },
	{ 27, 3959 },
	{ 28, 3960 },
	{ 29, 3961 },
	{ 30, 3962 },
	{ 31, 3963 },
	{ 32, 3964 },
	{ 33, 3965 },
	{ 55, 21804 },
	{ 57 },
	{ 42, 3971 },
	{ 38, 3970 },
	{ 41, 3981 },
};

static CMDROW sgatCmdRowsExpansion[62] =
{
	{ 0, 3924 },
	{ 1, 3925 },
	{ 2, 3926 },
	{ 54, 22727 },
	{ 3, 3927 },
	{ 4, 3928 },
	{ 6, 3933 },
	{ 57 },
	{ 12, 3934 },
	{ 13, 3935 },
	{ 14, 3936 },
	{ 15, 3937 },
	{ 16, 3938 },
	{ 17, 3939 },
	{ 18, 3940 },
	{ 19, 3941 },
	{ 20, 3942 },
	{ 21, 3943 },
	{ 46, 22717 },
	{ 47, 22718 },
	{ 48, 22719 },
	{ 49, 22720 },
	{ 50, 22721 },
	{ 51, 22722 },
	{ 52, 22723 },
	{ 53, 22724 },
	{ 39, 3944 },
	{ 40, 3945 },
	{ 57 },
	{ 22, 3946 },
	{ 23, 3947 },
	{ 24, 3948 },
	{ 25, 3949 },
	{ 26, 3950 },
	{ 44, 22726 },
	{ 57 },
	{ 5, 3929 },
	{ 34, 3966 },
	{ 35, 3967 },
	{ 36, 3968 },
	{ 37, 3969 },
	{ 43, 3982 },
	{ 57 },
	{ 7, 3930 },
	{ 8, 3931 },
	{ 9, 3983 },
	{ 10, 3985 },
	{ 11, 3984 },
	{ 45, 22725 },
	{ 57 },
	{ 27, 3959 },
	{ 28, 3960 },
	{ 29, 3961 },
	{ 30, 3962 },
	{ 31, 3963 },
	{ 32, 3964 },
	{ 33, 3965 },
	{ 55, 21804 },
	{ 57 },
	{ 42, 3971 },
	{ 38, 3970 },
	{ 41, 3981 },
};

static CMDROW *sgptCmdRows = sgatCmdRowsClassic;

static CMDBUTTON sgatCmdButtons[3] =
{
	{ 3974, CmdOnCancel, 1, 0, 0, 0, 0 },
	{ 3972, CmdOnDefault, 3, 0, 0, 0, 0 },
	{ 3973, CmdOnAccept, 2, 0, 0, 0, 0 },
};

static int sgnCmdBinding = 1;
static BOOL sgfCmdKeyArmed = 1;

static CLIENTMSGHANDLER sgatCmdAssignHandlers[6] =
{
	{ 0, WM_LBUTTONDOWN, CmdAssignOnMouseDown },
	{ 0, WM_RBUTTONDOWN, CmdAssignOnMouseDown },
	{ 0, WM_KEYDOWN, CmdAssignOnKeyDown },
	{ 0, WM_SYSKEYDOWN, CmdAssignOnKeyDown },
	{ 0, WM_KEYUP, CmdAssignOnKeyUp },
	{ 0, WM_SYSKEYUP, CmdAssignOnKeyUp },
};

static CLIENTMSGHANDLER sgatCmdAssignMButton[1] =
{
	{ 0, WM_MBUTTONDOWN, CmdAssignOnMButtonDown },
};

static CLIENTMSGHANDLER sgatCmdAssignXButton[1] =
{
	{ 0, WM_XBUTTONDOWN, CmdAssignOnXButtonDown },
};

static CLIENTMSGHANDLER sgatCmdAssignWheel[1] =
{
	{ 0, WM_MOUSEWHEEL, CmdAssignOnWheel },
};

static void __fastcall CmdUpdatePointer(int nX, int nY);
static void __fastcall CmdScrollRows(int nRows);
static int __fastcall CmdFindButtonAt(int nX, int nY);

static __inline BOOL CmdHeldOther(int nPart)
{
	int i;

	for (i = 0; i < 7; i++)
	{
		if (sgafCmdHeld[i] && i != nPart)
			return TRUE;
	}
	return FALSE;
}

static __inline void CmdAssignBegin(void)
{
	sgfCmdAssign = TRUE;
	UIShutdownPanel(11);
	WndProcRegister(D2GfxWindowGetHandle(), sgatCmdAssignHandlers, 6);
	if (GameHasMButton())
		WndProcRegister(D2GfxWindowGetHandle(), sgatCmdAssignMButton, 1);
	if (GameHasXButton())
		WndProcRegister(D2GfxWindowGetHandle(), sgatCmdAssignXButton, 1);
	if (GameHasWheel())
		WndProcRegister(D2GfxWindowGetHandle(), sgatCmdAssignWheel, 1);
	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
}

void __fastcall UIRegisterCmdHandlers(void);

static __inline void CmdAssignEnd(void)
{
	WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdAssignHandlers, 6);
	if (GameHasWheel())
		WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdAssignWheel, 1);
	if (GameHasXButton())
		WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdAssignXButton, 1);
	if (GameHasMButton())
		WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdAssignMButton, 1);
	UIRegisterCmdHandlers();
	sgfCmdAssign = FALSE;
}

static __inline void CmdMessageSet(DWORD dwMessage)
{
	if ((WORD)dwMessage != 0)
	{
		*(WORD *)&sgdwCmdMessage = (WORD)dwMessage;
		sgdwCmdMessageTick = GetTickCount();
	}
}

void __fastcall UICmdTblLoadDefaultKeys(BOOL fSaved);

static void __fastcall CmdOnDefault(void)
{
	UICmdTblLoadDefaultKeys(FALSE);
}

static void __fastcall CmdOnAccept(void)
{
	UICmdTblWriteKeyFileAndMouse();
	UIChangeState(11, 1, 0);
	UIRestartCloseMenu(1);
}

static void __fastcall CmdOnCancel(void)
{
	UICmdTblSetKeysFromKept();
	UIChangeState(11, 1, 0);
	UIRestartOpenMenu(0, 1);
}

static void __fastcall CmdInitRows(void);
static void __fastcall CmdLayoutButtons(void);

DWORD __fastcall CmdInit(void)
{
	char szPath[MAX_PATH];

	CmdInitRows();
	sprintf(szPath, "%s\\UI\\Menu\\TextSlid", "DATA\\GLOBAL");
	sghCmdSlider = ArchiveLoadCel(szPath, 0);
	CmdLayoutButtons();
	sgnCmdTop = 0;
	sgnCmdRow = 0;
	return 0;
}

static void __fastcall CmdInitRows(void)
{
	if (GameIsExpansion())
	{
		sgptCmdRows = sgatCmdRowsExpansion;
		sgnCmdRows = 62;
		sgnCmdThumbCels = CmdRowTrackCels() * CmdVisibleRows() / sgnCmdRows;
		sgnCmdTopMax = sgnCmdRows - CmdVisibleRows();
	}
	else
	{
		sgptCmdRows = sgatCmdRowsClassic;
		sgnCmdRows = 51;
		sgnCmdThumbCels = CmdRowTrackCels() * CmdVisibleRows() / sgnCmdRows;
		sgnCmdTopMax = sgnCmdRows - CmdVisibleRows();
	}
}

static __inline int CmdButtonCentre(DWORD i, int nThird)
{
	return nThird * i + CmdPanelLeft() + nThird / 2;
}

static void __fastcall CmdLayoutButtons(void)
{
	DWORD dwFont;
	DWORD i;
	int nWidth;
	int nThird;

	dwFont = D2WinFontSet(13);
	for (i = 0; i < 3; i++)
	{
		nWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(sgatCmdButtons[i].wString));
		nThird = (CmdPanelRight() - CmdPanelLeft()) / (sizeof(sgatCmdButtons) / sizeof(sgatCmdButtons[0]));
		sgatCmdButtons[i].nLeft = CmdButtonCentre(i, nThird) - nWidth / 2 - 10;
		sgatCmdButtons[i].nRight = CmdButtonCentre(i, nThird) + nWidth / 2 + 10;
		sgatCmdButtons[i].nTop = CmdPanelTop() + 329;
		sgatCmdButtons[i].nBottom = CmdPanelTop() + 367;
	}
	D2WinFontSet(dwFont);
	CmdScrollRows(0);
}

static __inline int CmdTopLimit(void)
{
	int nLimit;
	int i;

	nLimit = sgnCmdRows;
	for (i = 0; i < CmdVisibleRows(); i++)
	{
		if (--nLimit <= 0)
			return 0;
	}
	return nLimit;
}

static __inline int CmdThumbSpan(void)
{
	return CmdListRows() * 18 - sgnCmdThumbCels * 12 - 78;
}

static void __fastcall CmdScrollRows(int nRows)
{
	int nLimit;
	int nTop;
	int i;

	if (nRows < -1)
	{
		for (i = nRows; i < 0; i++)
			CmdScrollRows(-1);
		return;
	}
	if (nRows > 1)
	{
		for (i = 0; i < nRows; i++)
			CmdScrollRows(1);
		return;
	}
	nLimit = CmdTopLimit();
	if (nRows < 0)
	{
		nTop = sgnCmdTop;
		if (sgnCmdTop > 0)
			nTop = sgnCmdTop - 1;
		if (nTop >= 0)
			sgnCmdTop = nTop;
	}
	else if (nRows > 0)
	{
		nTop = sgnCmdTop;
		if (sgnCmdTop < nLimit)
			nTop = sgnCmdTop + 1;
		if (nTop <= nLimit)
			sgnCmdTop = nTop;
	}
	sgnCmdThumb = CmdThumbSpan() * sgnCmdTop / nLimit + CmdPanelTop() + 47;
}

void __fastcall CmdShutdown(void)
{
	if (sghCmdSlider)
	{
		ArchiveFreeCel(sghCmdSlider);
		sghCmdSlider = NULL;
	}
}

void __fastcall CmdOnPanelOpenClose(DWORD dwOpening)
{
	CmdInitRows();
	if (dwOpening)
	{
		if (!sgfCmdAssign)
		{
			UICmdTblSetKeptKeys();
			UICmdTblRegisterKeyHandlers(0, 0);
			GameInputUnregister();
			SelectSetUnitHeld(NULL);
		}
		sgnCmdTop = 0;
		sgnCmdRow = 0;
	}
	else if (!sgfCmdAssign)
	{
		UICmdTblRegisterKeyHandlers(1, 0);
		GameInputRegister();
		SelectClear();
	}
	CmdLayoutButtons();
}

static __inline DWORD CmdKeyColour(int nRow, int nKey)
{
	if (nRow == sgnCmdRow && (sgfCmdAssign || nKey == sgnCmdBinding))
		return 3;
	if (!UICmdTblHasKey(sgptCmdRows[nRow].dwCommand, 1) && !UICmdTblHasKey(sgptCmdRows[nRow].dwCommand, 0))
		return 1;
	return UICmdTblHasKey(sgptCmdRows[nRow].dwCommand, nKey) ? 4 : 5;
}

static __inline BOOL CmdOnUpArrow(int nX, int nY)
{
	if (nX >= CmdPanelRight() - 31 && nX <= CmdPanelRight() - 18)
	{
		if (nY >= CmdPanelTop() + 35 && nY <= CmdPanelTop() + 47)
			return TRUE;
	}
	return FALSE;
}

static __inline BOOL CmdOnDownArrow(int nX, int nY)
{
	if (nX >= CmdPanelRight() - 31 && nX <= CmdPanelRight() - 18)
	{
		if (nY >= CmdPanelTop() + 293 && nY <= CmdPanelTop() + 305)
			return TRUE;
	}
	return FALSE;
}

void __fastcall CmdDrawScreen(void)
{
	int i;
	int nMouseY;
	int nMouseX;
	DWORD dwFont;
	RECT tFrame;
	D2CELCONTEXT tCelContext;
	int nRow;
	int nY;
	DWORD dwColour;
	BOOL fShown;
	DWORD dwButton;
	int nCentre;
	int nWidth;

	nMouseX = (int)CursorGetX();
	nMouseY = (int)CursorGetY();
	CmdInitRows();
	if (sgnCmdMouseX != nMouseX || sgnCmdMouseY != nMouseY || sgfCmdDown)
	{
		sgnCmdMouseX = nMouseX;
		sgnCmdMouseY = nMouseY;
		CmdUpdatePointer(nMouseX, nMouseY);
	}
	dwFont = D2WinFontSet(13);
	GfxDrawRect(CmdPanelLeft(), CmdPanelTop(), gnScreenWidth - CmdPanelLeft() * 2, CmdPanelHeight(), 0, 1);
	tFrame.left = CmdPanelLeft();
	tFrame.top = CmdPanelTop() + 3;
	tFrame.right = gnScreenWidth - CmdPanelLeft() - 3;
	tFrame.bottom = CmdPanelTop() + 368;
	UIDrawBoxFrame(&tFrame);
	tFrame.top = CmdPanelTop() + 323;
	UIDrawBoxFrame(&tFrame);
	D2WinFontDrawText(D2LangStrGetStringByIndex(3921), CmdPanelLeft() + 18, CmdPanelTop() + 30, 4, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(3922), CmdPanelLeft() + 18 + CmdColumnWidth(), CmdPanelTop() + 30, 4, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(3923), CmdPanelLeft() + 18 + CmdColumnWidth() * 2, CmdPanelTop() + 30, 4, 0);
	i = 0;
	while (i < CmdDrawnRows() && i < sgnCmdRows)
	{
		nY = i * 18 + CmdPanelTop() + 34;
		nRow = sgnCmdTop + i;
		if (sgfCmdAssign && nRow == sgnCmdRow && (sgdwCmdFrames & 15) <= 4)
			fShown = FALSE;
		else
			fShown = TRUE;
		i++;
		if (sgptCmdRows[nRow].dwCommand == 57)
			continue;
		if (nRow == sgnCmdRow)
		{
			GfxDrawRect(CmdPanelLeft() + 18, nY + 1, CmdColumnWidth() * 3, 18, 0, 1);
			D2WinFontDrawText(D2LangStrGetStringByIndex(sgptCmdRows[nRow].wString), CmdPanelLeft() + 30, nY + 18, sgfCmdAssign ? 3 : 0, 0);
		}
		else
			D2WinFontDrawText(D2LangStrGetStringByIndex(sgptCmdRows[nRow].wString), CmdPanelLeft() + 30, nY + 18, 0, 0);
		if (fShown || sgnCmdBinding == 0)
		{
			dwColour = CmdKeyColour(nRow, 1);
			D2WinFontDrawText(UICmdTblFormatKeyName(sgptCmdRows[nRow].dwCommand, 1), CmdPanelLeft() + 30 + CmdColumnWidth(), nY + 18, dwColour, 0);
		}
		if (fShown || sgnCmdBinding != 0)
		{
			dwColour = CmdKeyColour(nRow, 0);
			D2WinFontDrawText(UICmdTblFormatKeyName(sgptCmdRows[nRow].dwCommand, 0), CmdPanelLeft() + 30 + CmdColumnWidth() * 2, nY + 18, dwColour, 0);
		}
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghCmdSlider;
	tCelContext.dwFrame = 13;
	for (i = 0; i < CmdTrackCels(); i++)
		D2GfxScaleDrawCel(&tCelContext, CmdPanelRight() - 31, CmdPanelTop() + i * 12 + 59, -1, 5, 0);
	tCelContext.dwFrame = 14;
	for (i = 0; i < sgnCmdThumbCels; i++)
		D2GfxScaleDrawCel(&tCelContext, CmdPanelRight() - 32, sgnCmdThumb + 12 + i * 12, -1, 5, 0);
	if (sgafCmdHeld[1] && CmdOnUpArrow(nMouseX, nMouseY))
		tCelContext.dwFrame = 9;
	else
		tCelContext.dwFrame = 11;
	D2GfxScaleDrawCel(&tCelContext, CmdPanelRight() - 31, CmdPanelTop() + 47, -1, 5, 0);
	if (sgafCmdHeld[2] && CmdOnDownArrow(nMouseX, nMouseY))
		tCelContext.dwFrame = 8;
	else
		tCelContext.dwFrame = 10;
	D2GfxScaleDrawCel(&tCelContext, CmdPanelRight() - 31, CmdPanelTop() + CmdPanelHeight() - 64, -1, 5, 0);
	for (dwButton = 0; dwButton < 3; dwButton++)
	{
		dwColour = dwButton == sgnCmdButton ? sgatCmdButtons[dwButton].dwColour : 4;
		D2WinFontDrawText(D2LangStrGetStringByIndex(sgatCmdButtons[dwButton].wString), sgatCmdButtons[dwButton].nLeft + 10, CmdPanelTop() + CmdPanelHeight() - 18, dwColour, 0);
	}
	if (GetTickCount() < sgdwCmdMessageTick + 2000)
	{
		nCentre = gnScreenWidth / 2;
		nY = CmdPanelTop() + CmdPanelHeight() + 30;
		nWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(sgdwCmdMessage));
		D2WinFontDrawText(D2LangStrGetStringByIndex(sgdwCmdMessage), nCentre - nWidth / 2, nY, 1, 1);
	}
	D2WinFontSet(dwFont);
	sgdwCmdFrames++;
}

static __inline BOOL CmdInRows(int nX, int nY)
{
	if (nX >= CmdPanelLeft() + 18 && nX <= CmdPanelLeft() + CmdColumnWidth() * 3 + 18 && nY >= CmdPanelTop() + 40 && nY <= CmdPanelTop() + 310)
		return TRUE;
	return FALSE;
}

static __inline BOOL CmdAboveThumb(int nX, int nY)
{
	if (nX >= CmdPanelRight() - 31 && nX <= CmdPanelRight() - 18 && nY > CmdPanelTop() + 47 && nY < sgnCmdThumb)
		return TRUE;
	return FALSE;
}

static __inline BOOL CmdOnThumb(int nX, int nY)
{
	if (nX >= CmdPanelRight() - 31 && nX <= CmdPanelRight() - 18)
	{
		if (nY >= sgnCmdThumb && nY <= sgnCmdThumb + sgnCmdThumbCels * 12)
			return TRUE;
	}
	return FALSE;
}

static __inline BOOL CmdBelowThumb(int nX, int nY)
{
	if (nX >= CmdPanelRight() - 31 && nX <= CmdPanelRight() - 18 && nY < CmdPanelTop() + 293 && nY > sgnCmdThumb + sgnCmdThumbCels * 12)
		return TRUE;
	return FALSE;
}

static __inline BOOL CmdBindingAt(int nX)
{
	return nX < CmdPanelLeft() + CmdColumnWidth() * 2 + 18;
}

static void __fastcall CmdMoveRow(int nRows);
static int __fastcall CmdRowAt(int nY);

static __inline BOOL CmdOnButton(int nX, int nY)
{
	return CmdFindButtonAt(nX, nY) != 3;
}

static __inline BOOL CmdOnRow(int nY)
{
	return CmdRowAt(nY) == sgnCmdRow;
}

static __inline BOOL CmdOnSelection(int nX, int nY)
{
	return CmdInRows(nX, nY) && CmdOnRow(nY) && CmdBindingAt(nX) == sgnCmdBinding;
}

static void __fastcall CmdUpdatePointer(int nX, int nY)
{
	BOOL fRows;
	BOOL fUp;
	BOOL fDown;
	BOOL fAbove;
	BOOL fThumb;
	BOOL fBelow;
	BOOL fButton;
	int nRowBefore;
	int nBindingBefore;

	sgnCmdButton = 3;
	if (sgfCmdMissed)
		return;
	fRows = CmdInRows(nX, nY);
	fUp = CmdOnUpArrow(nX, nY);
	fDown = CmdOnDownArrow(nX, nY);
	fAbove = CmdAboveThumb(nX, nY);
	fThumb = CmdOnThumb(nX, nY);
	fBelow = CmdBelowThumb(nX, nY);
	fButton = CmdOnButton(nX, nY);
	if (!CmdHeldOther(7) && !fRows && !fUp && !fDown && !fAbove && !fThumb && !fBelow && !fButton)
	{
		sgfCmdMissed = sgfCmdDown;
		return;
	}
	if (!CmdHeldOther(0) && (fRows || sgafCmdHeld[0]))
	{
		sgafCmdHeld[0] = sgfCmdDown;
		if (sgfCmdDown)
		{
			if (nY < CmdPanelTop() + 40)
				CmdMoveRow(-1);
			if (nY > CmdPanelTop() + 310)
				CmdMoveRow(1);
			nRowBefore = sgnCmdRow;
			nBindingBefore = sgnCmdBinding;
			sgnCmdRow = CmdRowAt(nY);
			sgnCmdBinding = CmdBindingAt(nX);
			if (sgptCmdRows[sgnCmdRow].dwCommand == 57)
			{
				sgnCmdRow = nRowBefore;
				sgnCmdBinding = nBindingBefore;
			}
		}
	}
	if (!CmdHeldOther(1) && fUp)
	{
		sgafCmdHeld[1] = sgfCmdDown;
		if (sgfCmdDown && GetTickCount() > sgdwCmdScrollTick + 50)
		{
			sgdwCmdScrollTick = GetTickCount();
			CmdScrollRows(-1);
		}
	}
	if (!CmdHeldOther(2) && fDown)
	{
		sgafCmdHeld[2] = sgfCmdDown;
		if (sgfCmdDown && GetTickCount() > sgdwCmdScrollTick + 50)
		{
			sgdwCmdScrollTick = GetTickCount();
			CmdScrollRows(1);
		}
	}
	if (!CmdHeldOther(3) && fAbove)
	{
		sgafCmdHeld[3] = sgfCmdDown;
		if (sgfCmdDown && GetTickCount() > sgdwCmdScrollTick + 50)
		{
			sgdwCmdScrollTick = GetTickCount();
			CmdScrollRows(1 - CmdVisibleRows());
		}
	}
	if (!CmdHeldOther(4) && (fThumb || sgafCmdHeld[4]))
	{
		if (fThumb && !sgafCmdHeld[4] && sgfCmdDown)
		{
			sgnCmdThumbAt = sgnCmdThumb;
			sgnCmdGrabY = nY;
		}
		sgafCmdHeld[4] = sgfCmdDown;
		if (sgfCmdDown)
			CmdScrollRows((sgnCmdThumbAt - CmdPanelTop() - sgnCmdGrabY + nY - 47) * (sgnCmdTopMax + 1) / CmdThumbSpan() - sgnCmdTop);
	}
	if (!CmdHeldOther(5) && fBelow)
	{
		sgafCmdHeld[5] = sgfCmdDown;
		if (sgfCmdDown && GetTickCount() > sgdwCmdScrollTick + 50)
		{
			sgdwCmdScrollTick = GetTickCount();
			CmdScrollRows(CmdVisibleRows() - 1);
		}
	}
	if (!CmdHeldOther(6) && fButton)
	{
		sgafCmdHeld[6] = sgfCmdDown;
		sgnCmdButton = CmdFindButtonAt(nX, nY);
	}
}

static void __fastcall CmdMoveRow(int nRows)
{
	int nRow;
	int nLast;
	int i;

	if (!nRows)
		return;
	if (nRows < -1)
	{
		for (i = nRows; i < 0; i++)
			CmdMoveRow(-1);
		return;
	}
	if (nRows > 1)
	{
		for (i = 0; i < nRows; i++)
			CmdMoveRow(1);
		return;
	}
	if (nRows < 0)
	{
		nRow = sgnCmdRow;
		if (sgnCmdRow > 0)
			nRow = sgnCmdRow - 1;
		if (nRow >= 0)
			sgnCmdRow = nRow;
	}
	else if (nRows > 0 && sgnCmdRow < sgnCmdRows)
	{
		nRow = sgnCmdRow + 1;
		if (nRow < sgnCmdRows)
			sgnCmdRow = nRow;
	}
	if (sgnCmdRow < sgnCmdTop)
	{
		sgnCmdTop = sgnCmdRow;
		CmdScrollRows(0);
		return;
	}
	while (1)
	{
		nLast = sgnCmdTop;
		for (i = 0; nLast < sgnCmdRows && i < 15; i++)
			nLast++;
		if (sgnCmdRow < nLast)
			return;
		CmdScrollRows(1);
	}
}

static int __fastcall CmdFindButtonAt(int nX, int nY)
{
	DWORD i;

	for (i = 0; i < 3; i++)
	{
		if (nX >= sgatCmdButtons[i].nLeft && nX <= sgatCmdButtons[i].nRight && nY >= sgatCmdButtons[i].nTop && nY <= sgatCmdButtons[i].nBottom)
			break;
	}
	return i;
}

void __stdcall CmdOnMouseDown(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = HelpMsgX(ptMsg);
	nY = HelpMsgY(ptMsg);
	sgfCmdDown = TRUE;
	CmdUpdatePointer(nX, nY);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall CmdOnMouseUp(_PARAMS *ptMsg)
{
	int nX;
	int nY;
	DWORD i;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = HelpMsgX(ptMsg);
	nY = HelpMsgY(ptMsg);
	if (sgafCmdHeld[0] && CmdOnSelection(nX, nY) && sgptCmdRows[sgnCmdRow].dwCommand != 57)
		CmdAssignBegin();
	if (sgafCmdHeld[6] && sgnCmdButton != 3)
	{
		if (CmdFindButtonAt(nX, nY) == sgnCmdButton)
		{
			sgatCmdButtons[sgnCmdButton].pfnPressed();
			SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
		}
	}
	sgfCmdMissed = FALSE;
	for (i = 0; i < 7; i++)
		sgafCmdHeld[i] = FALSE;
	sgfCmdDown = FALSE;
	CmdUpdatePointer(nX, nY);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static int __fastcall CmdRowAt(int nY)
{
	int nRow;
	int nRows;
	int nLine;
	int nLineY;

	nRow = sgnCmdTop;
	nRows = sgnCmdRows;
	nLine = 0;
	if (nRow < nRows)
	{
		nLineY = CmdPanelTop() + 58;
		while (nRow < nRows)
		{
			if (nLine >= 15)
				break;
			if (nY <= nLineY)
				return nRow;
			nLine++;
			nLineY += 18;
			nRow++;
			nRows = sgnCmdRows;
		}
		if (nRow < nRows)
			return nRow;
	}
	nRow = nRows < 0 ? nRows : nRows - 1;
	return nRow;
}

void __stdcall CmdOnWheel(_PARAMS *ptMsg)
{
	int nTurn;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nTurn = (short)(ptMsg->dwWParam >> 16) / 120;
	if (nTurn != 0)
	{
		CmdScrollRows(-nTurn * 2);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall CmdOnArrowUp(_PARAMS *ptMsg)
{
	int nRowBefore;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nRowBefore = sgnCmdRow;
	do
		CmdMoveRow(-1);
	while (sgptCmdRows[sgnCmdRow].dwCommand == 57);
	if (nRowBefore != sgnCmdRow)
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall CmdOnArrowDown(_PARAMS *ptMsg)
{
	int nRowBefore;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nRowBefore = sgnCmdRow;
	do
		CmdMoveRow(1);
	while (sgptCmdRows[sgnCmdRow].dwCommand == 57);
	if (nRowBefore != sgnCmdRow)
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall CmdOnArrowLeft(_PARAMS *ptMsg)
{
	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (sgnCmdBinding == 0)
	{
		sgnCmdBinding = 1;
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall CmdOnArrowRight(_PARAMS *ptMsg)
{
	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (sgnCmdBinding == 1)
	{
		sgnCmdBinding = 0;
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall CmdOnEnter(_PARAMS *ptMsg)
{
	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (sgfCmdKeyArmed)
	{
		if (!(ptMsg->dwLParam & 1073741824) && sgptCmdRows[sgnCmdRow].dwCommand != 57)
		{
			CmdAssignBegin();
			sgfCmdKeyArmed = FALSE;
		}
	}
	else
		sgfCmdKeyArmed = TRUE;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall CmdOnClearBinding(_PARAMS *ptMsg)
{
	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (sgfCmdKeyArmed)
	{
		if (!(ptMsg->dwLParam & 1073741824))
		{
			UICmdTblRemoveKey(sgptCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding);
			SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
		}
	}
	else
		sgfCmdKeyArmed = TRUE;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall CmdOnCancelKey(_PARAMS *ptMsg)
{
	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (sgfCmdKeyArmed)
	{
		if (!(ptMsg->dwLParam & 1073741824))
		{
			UICmdTblSetKeysFromKept();
			UIChangeState(11, 1, 0);
			UIRestartOpenMenu(0, 1);
			SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
		}
	}
	else
		sgfCmdKeyArmed = TRUE;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall CmdAssignOnMouseDown(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = HelpMsgX(ptMsg);
	nY = HelpMsgY(ptMsg);
	CmdAssignEnd();
	sgfCmdDown = TRUE;
	CmdUpdatePointer(nX, nY);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall CmdAssignOnKeyDown(_PARAMS *ptMsg)
{
	DWORD dwMessage;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	dwMessage = 0;
	if (!(ptMsg->dwLParam & 1073741824))
	{
		if (ptMsg->dwWParam == 27)
		{
			CmdAssignEnd();
			SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			sgfCmdKeyArmed = FALSE;
		}
		else
		{
			if (UICmdTblSetKey(sgptCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, (WORD)ptMsg->dwWParam, (WORD *)&dwMessage))
			{
				CmdAssignEnd();
				SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
				if (ptMsg->dwWParam == 13 || ptMsg->dwWParam == 46 || ptMsg->dwWParam == 8 || ptMsg->dwWParam == 32)
					sgfCmdKeyArmed = FALSE;
				else
					sgfCmdKeyArmed = TRUE;
			}
			else
				sgfCmdKeyArmed = TRUE;
		}
		CmdMessageSet(dwMessage);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall CmdAssignOnKeyUp(_PARAMS *ptMsg)
{
	DWORD dwMessage;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	dwMessage = 0;
	if (sgfCmdKeyArmed)
	{
		if (UICmdTblSetKey(sgptCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, (WORD)ptMsg->dwWParam, (WORD *)&dwMessage))
		{
			CmdAssignEnd();
			SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
		}
	}
	else
		sgfCmdKeyArmed = TRUE;
	CmdMessageSet(dwMessage);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall CmdAssignOnMButtonDown(_PARAMS *ptMsg)
{
	DWORD dwMessage;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	dwMessage = 0;
	if (UICmdTblSetKey(sgptCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, 256, (WORD *)&dwMessage))
		CmdAssignEnd();
	else
		CmdMessageSet(dwMessage);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall CmdAssignOnXButtonDown(_PARAMS *ptMsg)
{
	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	switch (HIWORD(ptMsg->dwWParam))
	{
	case 1:
	{
		DWORD dwMessage;

		dwMessage = 0;
		if (UICmdTblSetKey(sgptCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, 257, (WORD *)&dwMessage))
			CmdAssignEnd();
		else
			CmdMessageSet(dwMessage);
		break;
	}
	case 2:
	{
		DWORD dwMessage;

		dwMessage = 0;
		if (UICmdTblSetKey(sgptCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, 258, (WORD *)&dwMessage))
			CmdAssignEnd();
		else
			CmdMessageSet(dwMessage);
		break;
	}
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall CmdAssignOnWheel(_PARAMS *ptMsg)
{
	int nTurn;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nTurn = (short)(ptMsg->dwWParam >> 16) / 120;
	if (nTurn != 0)
	{
		DWORD dwMessage;

		dwMessage = 0;
		if (UICmdTblSetKey(sgptCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, (WORD)((nTurn < 0) + 259), (WORD *)&dwMessage))
			CmdAssignEnd();
		else
			CmdMessageSet(dwMessage);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}
