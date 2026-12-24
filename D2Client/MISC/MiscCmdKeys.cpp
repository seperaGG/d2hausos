#include "D2Client.h"

#define HelpMsgX(ptMsg)	((int)(WORD)(ptMsg)->dwLParam)
#define HelpMsgY(ptMsg)	((int)((ptMsg)->dwLParam >> 16))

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

static void __fastcall CmdOnCancel(void);
static void __fastcall CmdOnAccept(void);
static void __fastcall CmdOnDefault(void);
static void __stdcall CmdAssignOnMouseDown(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnKeyDown(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnKeyUp(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnMButtonDown(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnXButtonDown(_PARAMS *ptMsg);
static void __stdcall CmdAssignOnWheel(_PARAMS *ptMsg);

static CMDROW sgatCmdRows[50] =
{
	{ 0, 3924 },
	{ 1, 3925 },
	{ 2, 3926 },
	{ 3, 3927 },
	{ 4, 3928 },
	{ 6, 3933 },
	{ 45 },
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
	{ 45 },
	{ 22, 3946 },
	{ 23, 3947 },
	{ 24, 3948 },
	{ 25, 3949 },
	{ 26, 3950 },
	{ 45 },
	{ 5, 3929 },
	{ 34, 3966 },
	{ 35, 3967 },
	{ 36, 3968 },
	{ 37, 3969 },
	{ 43, 3982 },
	{ 45 },
	{ 7, 3930 },
	{ 8, 3931 },
	{ 9, 3983 },
	{ 10, 3985 },
	{ 11, 3984 },
	{ 45 },
	{ 27, 3959 },
	{ 28, 3960 },
	{ 29, 3961 },
	{ 30, 3962 },
	{ 31, 3963 },
	{ 32, 3964 },
	{ 33, 3965 },
	{ 45 },
	{ 42, 3971 },
	{ 38, 3970 },
	{ 41, 3981 },
};
static CMDBUTTON sgatCmdButtons[3] =
{
	{ 3974, CmdOnCancel, 1, 0, 0, 0, 0 },
	{ 3972, CmdOnDefault, 3, 0, 0, 0, 0 },
	{ 3973, CmdOnAccept, 2, 0, 0, 0, 0 },
};
static int sgnCmdThumb = 57;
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

static __inline void CmdTopSet(int nTop)
{
	sgnCmdTop = nTop;
	if (sgnCmdTop < 0)
		sgnCmdTop = 0;
	else if (sgnCmdTop > 35)
		sgnCmdTop = 35;
	sgnCmdThumb = sgnCmdTop * 174 / 35 + 57;
}

static __inline void CmdRowSet(int nRow)
{
	int nOver;

	sgnCmdRow = nRow;
	if (sgnCmdRow < 0)
		sgnCmdRow = 0;
	else if (sgnCmdRow > 49)
		sgnCmdRow = 49;
	nOver = sgnCmdRow - sgnCmdTop;
	if (nOver < 0)
		CmdTopSet(sgnCmdTop + nOver);
	if (nOver > 14)
		CmdTopSet(sgnCmdTop + nOver - 14);
}

static __inline int CmdRowAt(int nY)
{
	int nRow = (nY - 50) / 18;

	return nRow >= 0 && nRow > 14 ? 14 : nRow < 0 ? 0 : nRow;
}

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

static __inline void CmdAssignEnd(void)
{
	WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdAssignHandlers, 6);
	if (GameHasWheel())
		WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdAssignWheel, 1);
	if (GameHasXButton())
		WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdAssignXButton, 1);
	if (GameHasMButton())
		WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdAssignMButton, 1);
	UIInitPanel(11);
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

static void __fastcall CmdOnDefault(void)
{
	UICmdTblOnDefaultButton();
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

DWORD __fastcall CmdInit(void)
{
	DWORD dwFont;
	char szPath[MAX_PATH];
	int nHalf = 0;
	int i;
	int nX;

	sprintf(szPath, "%s\\UI\\Menu\\TextSlid", "DATA\\GLOBAL");
	sghCmdSlider = ArchiveLoadCel(szPath, 0);
	dwFont = D2WinFontSet(13);
	i = 0;
	for (nX = 103; nX < 721; nX += 206)
	{
		nHalf = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(sgatCmdButtons[i].wString)) / 2;
		sgatCmdButtons[i].nLeft = nX - nHalf;
		sgatCmdButtons[i].nRight = nX + nHalf + 20;
		sgatCmdButtons[i].nTop = 339;
		sgatCmdButtons[i].nBottom = 377;
		i++;
	}
	return D2WinFontSet(dwFont);
}

void __fastcall CmdShutdown(void)
{
	ArchiveFreeCel(sghCmdSlider);
	sghCmdSlider = NULL;
}

void __fastcall CmdOnPanelOpenClose(DWORD dwOpening)
{
	if (dwOpening)
	{
		if (sgfCmdAssign)
			return;
		UICmdTblSetKeptKeys();
		UICmdTblRegisterKeyHandlers(0, 1);
		GameInputUnregister();
		SelectSetUnitHeld(NULL);
		return;
	}
	if (sgfCmdAssign)
		return;
	UICmdTblRegisterKeyHandlers(1, 1);
	GameInputRegister();
	SelectClear();
}

static __inline DWORD CmdKeyColour(int nRow, int nKey)
{
	if (nRow == sgnCmdRow && (sgfCmdAssign || nKey == sgnCmdBinding))
		return 3;
	if (!UICmdTblHasKey(sgatCmdRows[nRow].dwCommand, 1) && !UICmdTblHasKey(sgatCmdRows[nRow].dwCommand, 0))
		return 1;
	return UICmdTblHasKey(sgatCmdRows[nRow].dwCommand, nKey) ? 4 : 5;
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

	nMouseX = (int)CursorGetX();
	nMouseY = (int)CursorGetY();
	if (sgnCmdMouseX != nMouseX || sgnCmdMouseY != nMouseY || sgfCmdDown)
	{
		sgnCmdMouseX = nMouseX;
		sgnCmdMouseY = nMouseY;
		CmdUpdatePointer(nMouseX, nMouseY);
	}
	dwFont = D2WinFontSet(13);
	GfxDrawRect(10, 10, 620, 369, 0, 1);
	tFrame.left = 10;
	tFrame.top = 13;
	tFrame.right = 627;
	tFrame.bottom = 378;
	UIDrawBoxFrame(&tFrame);
	tFrame.top = 333;
	UIDrawBoxFrame(&tFrame);
	D2WinFontDrawText(D2LangStrGetStringByIndex(3921), 28, 40, 4, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(3922), 218, 40, 4, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(3923), 408, 40, 4, 0);
	for (i = 0, nY = 62; nY < 332; i++, nY += 18)
	{
		nRow = sgnCmdTop + i;
		if (sgfCmdAssign && nRow == sgnCmdRow && (sgdwCmdFrames & 15) <= 4)
			fShown = FALSE;
		else
			fShown = TRUE;
		if (sgatCmdRows[nRow].dwCommand == 45)
			continue;
		if (nRow == sgnCmdRow)
		{
			GfxDrawRect(28, nY - 17, 570, 18, 0, 1);
			D2WinFontDrawText(D2LangStrGetStringByIndex(sgatCmdRows[nRow].wString), 40, nY, sgfCmdAssign ? 3 : 0, 0);
		}
		else
			D2WinFontDrawText(D2LangStrGetStringByIndex(sgatCmdRows[nRow].wString), 40, nY, 0, 0);
		if (fShown || sgnCmdBinding == 0)
		{
			dwColour = CmdKeyColour(nRow, 1);
			D2WinFontDrawText(UICmdTblFormatKeyName(sgatCmdRows[nRow].dwCommand, 1), 230, nY, dwColour, 0);
			if (!fShown && sgnCmdBinding == 0)
				continue;
		}
		dwColour = CmdKeyColour(nRow, 0);
		D2WinFontDrawText(UICmdTblFormatKeyName(sgatCmdRows[nRow].dwCommand, 0), 420, nY, dwColour, 0);
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwFrame = 13;
	tCelContext.hCelFile = sghCmdSlider;
	for (nY = 69; nY < 321; nY += 12)
		D2GfxScaleDrawCel(&tCelContext, 599, nY, -1, 5, 0);
	tCelContext.dwFrame = 14;
	for (i = 0; i < 6; i++)
		D2GfxScaleDrawCel(&tCelContext, 598, sgnCmdThumb + 12 + i * 12, -1, 5, 0);
	if (sgafCmdHeld[1] && nMouseX >= 599 && nMouseX <= 612 && nMouseY >= 45 && nMouseY <= 57)
		tCelContext.dwFrame = 9;
	else
		tCelContext.dwFrame = 11;
	D2GfxScaleDrawCel(&tCelContext, 599, 57, -1, 5, 0);
	if (sgafCmdHeld[2] && nMouseX >= 599 && nMouseX <= 612 && nMouseY >= 303 && nMouseY <= 315)
		tCelContext.dwFrame = 8;
	else
		tCelContext.dwFrame = 10;
	D2GfxScaleDrawCel(&tCelContext, 599, 315, -1, 5, 0);
	for (i = 0; i < 3; i++)
	{
		dwColour = i == sgnCmdButton ? sgatCmdButtons[i].dwColour : 4;
		D2WinFontDrawText(D2LangStrGetStringByIndex(sgatCmdButtons[i].wString), sgatCmdButtons[i].nLeft + 10, 361, dwColour, 0);
	}
	if (GetTickCount() < sgdwCmdMessageTick + 2000)
	{
		nY = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(sgdwCmdMessage));
		D2WinFontDrawText(D2LangStrGetStringByIndex(sgdwCmdMessage), 320 - nY / 2, 409, 1, 1);
	}
	D2WinFontSet(dwFont);
	sgdwCmdFrames++;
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
	int nOver;
	int nRowBefore;
	int nBindingBefore;
	int i;

	sgnCmdButton = 3;
	if (sgfCmdMissed)
		return;
	fRows = nX >= 28 && nX <= 598 && nY >= 50 && nY <= 320;
	fUp = nX >= 599 && nX <= 612 && nY >= 45 && nY <= 57;
	fDown = nX >= 599 && nX <= 612 && nY >= 303 && nY <= 315;
	fAbove = nX >= 599 && nX <= 612 && nY > 57 && nY < sgnCmdThumb;
	fThumb = nX >= 599 && nX <= 612 && nY >= sgnCmdThumb && nY <= sgnCmdThumb + 72;
	fBelow = nX >= 599 && nX <= 612 && nY < 303 && nY > sgnCmdThumb + 72;
	fButton = CmdFindButtonAt(nX, nY) != 3;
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
			if (nY < 50)
			{
				sgnCmdRow--;
				if (sgnCmdRow < 0)
					sgnCmdRow = 0;
				else if (sgnCmdRow > 49)
					sgnCmdRow = 49;
				nOver = sgnCmdRow - sgnCmdTop;
				if (nOver < 0)
					CmdTopSet(sgnCmdTop + nOver);
				if (nOver > 14)
					CmdScrollRows(nOver - 14);
			}
			if (nY > 320)
			{
				sgnCmdRow++;
				if (sgnCmdRow < 0)
					sgnCmdRow = 0;
				else if (sgnCmdRow > 49)
					sgnCmdRow = 49;
				nOver = sgnCmdRow - sgnCmdTop;
				if (nOver < 0)
					CmdTopSet(sgnCmdTop + nOver);
				if (nOver > 14)
					CmdScrollRows(nOver - 14);
			}
			nRowBefore = sgnCmdRow;
			nBindingBefore = sgnCmdBinding;
			sgnCmdRow = CmdRowAt(nY) + sgnCmdTop;
			sgnCmdBinding = nX < 408;
			if (sgatCmdRows[sgnCmdRow].dwCommand == 45)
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
			CmdTopSet(sgnCmdTop - 1);
		}
	}
	if (!CmdHeldOther(2) && fDown)
	{
		sgafCmdHeld[2] = sgfCmdDown;
		if (sgfCmdDown && GetTickCount() > sgdwCmdScrollTick + 50)
		{
			sgdwCmdScrollTick = GetTickCount();
			CmdTopSet(sgnCmdTop + 1);
		}
	}
	if (!CmdHeldOther(3) && fAbove)
	{
		sgafCmdHeld[3] = sgfCmdDown;
		if (sgfCmdDown && GetTickCount() > sgdwCmdScrollTick + 50)
		{
			sgdwCmdScrollTick = GetTickCount();
			CmdTopSet(sgnCmdTop - 14);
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
			CmdTopSet((sgnCmdThumbAt - sgnCmdGrabY + nY - 57) * 36 / 174);
	}
	if (!CmdHeldOther(5) && fBelow)
	{
		sgafCmdHeld[5] = sgfCmdDown;
		if (sgfCmdDown && GetTickCount() > sgdwCmdScrollTick + 50)
		{
			sgdwCmdScrollTick = GetTickCount();
			CmdTopSet(sgnCmdTop + 14);
		}
	}
	if (!CmdHeldOther(6) && fButton)
	{
		sgafCmdHeld[6] = sgfCmdDown;
		for (i = 0; i < 3; i++)
		{
			if (nX >= sgatCmdButtons[i].nLeft && nX <= sgatCmdButtons[i].nRight && nY >= sgatCmdButtons[i].nTop && nY <= sgatCmdButtons[i].nBottom)
				break;
		}
		sgnCmdButton = i;
	}
}

static void __fastcall CmdScrollRows(int nRows)
{
	CmdTopSet(sgnCmdTop + nRows);
}

static int __fastcall CmdFindButtonAt(int nX, int nY)
{
	int i;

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
	int i;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = HelpMsgX(ptMsg);
	nY = HelpMsgY(ptMsg);
	if (sgafCmdHeld[0] && nX >= 28 && nX <= 598 && nY >= 50 && nY <= 320 && CmdRowAt(nY) + sgnCmdTop == sgnCmdRow && (nX < 408) == sgnCmdBinding && sgatCmdRows[sgnCmdRow].dwCommand != 45)
		CmdAssignBegin();
	if (sgafCmdHeld[6] && sgnCmdButton != 3)
	{
		for (i = 0; i < 3; i++)
		{
			if (nX >= sgatCmdButtons[i].nLeft && nX <= sgatCmdButtons[i].nRight && nY >= sgatCmdButtons[i].nTop && nY <= sgatCmdButtons[i].nBottom)
				break;
		}
		if (i == sgnCmdButton)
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
		CmdTopSet(sgnCmdTop + -nTurn * 2);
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
		CmdRowSet(sgnCmdRow - 1);
	while (sgatCmdRows[sgnCmdRow].dwCommand == 45);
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
		CmdRowSet(sgnCmdRow + 1);
	while (sgatCmdRows[sgnCmdRow].dwCommand == 45);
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

void __stdcall CmdOnPageUp(_PARAMS *ptMsg)
{
	int nRowBefore;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nRowBefore = sgnCmdRow;
	CmdRowSet(sgnCmdRow - 14);
	while (sgatCmdRows[sgnCmdRow].dwCommand == 45)
		CmdRowSet(sgnCmdRow - 1);
	if (nRowBefore != sgnCmdRow)
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall CmdOnPageDown(_PARAMS *ptMsg)
{
	int nRowBefore;

	if (GameGetLeave())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nRowBefore = sgnCmdRow;
	CmdRowSet(sgnCmdRow + 14);
	while (sgatCmdRows[sgnCmdRow].dwCommand == 45)
		CmdRowSet(sgnCmdRow + 1);
	if (nRowBefore != sgnCmdRow)
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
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
		if (!(ptMsg->dwLParam & 1073741824) && sgatCmdRows[sgnCmdRow].dwCommand != 45)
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
			UICmdTblRemoveKey(sgatCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding);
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
			if (UICmdTblSetKey(sgatCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, (WORD)ptMsg->dwWParam, (WORD *)&dwMessage))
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
		if (UICmdTblSetKey(sgatCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, (WORD)ptMsg->dwWParam, (WORD *)&dwMessage))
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
	if (UICmdTblSetKey(sgatCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, 256, (WORD *)&dwMessage))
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
		if (UICmdTblSetKey(sgatCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, 257, (WORD *)&dwMessage))
			CmdAssignEnd();
		else
			CmdMessageSet(dwMessage);
		break;
	}
	case 2:
	{
		DWORD dwMessage;

		dwMessage = 0;
		if (UICmdTblSetKey(sgatCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, 258, (WORD *)&dwMessage))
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
		if (UICmdTblSetKey(sgatCmdRows[sgnCmdRow].dwCommand, (DWORD)sgnCmdBinding, (WORD)((nTurn < 0) + 259), (WORD *)&dwMessage))
			CmdAssignEnd();
		else
			CmdMessageSet(dwMessage);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}
