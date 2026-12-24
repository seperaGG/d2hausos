#include "D2Client.h"

extern int gnUiPanelX;
extern int gnUiPanelY;

static BOOL sgfDiscExpansion;

struct DISCPOPUPBLOCK
{
	HCELFILE hPopupOk;
	HCELFILE hPopupButtons;
	HCELFILE hPopupOkCancel;
	BOOL fPopupPressed;
	int nPopupOkFrame;
	int nPopupNoFrame;
	BOOL fPopupOk;
	BOOL fPopupYes;
	BOOL fPopupNo;
}; static HCELFILE sghPopupOk = NULL;
static HCELFILE sghPopupButtons = NULL;
static HCELFILE sghPopupOkCancel = NULL;
static BOOL sgfPopupPressed = 0;
static int sgnPopupOkFrame = 0;
static int sgnPopupNoFrame = 0;
static BOOL sgfPopupOk = 0;
static BOOL sgfPopupYes = 0;
static BOOL sgfPopupNo = 0;
DWORD __cdecl DiscLoadPictures(void);
BOOL __cdecl DiscIsOk(void);
BOOL __stdcall DiscPlayOnIdle(DWORD dwCount);
void __stdcall DiscPlayOnLButtonDown(_PARAMS *ptMsg);
void __stdcall DiscPlayOnLButtonUp(_PARAMS *ptMsg);
void __stdcall DiscPlayOnReturn(_PARAMS *ptMsg);
void __stdcall DiscPlayOnEscape(_PARAMS *ptMsg);
BOOL __cdecl DiscIsOkOrCancel(void);
BOOL __stdcall DiscCinematicsOnIdle(DWORD dwCount);
void __stdcall DiscCinematicsOnLButtonDown(_PARAMS *ptMsg);
void __stdcall DiscCinematicsOnLButtonUp(_PARAMS *ptMsg);
void __stdcall DiscCinematicsOnReturn(_PARAMS *ptMsg);
void __stdcall DiscCinematicsOnEscape(_PARAMS *ptMsg);
void __cdecl DiscFreePictures(void);

BOOL __stdcall DiscPlayOnIdle(DWORD dwCount);
BOOL __stdcall DiscCinematicsOnIdle(DWORD dwCount);
void __stdcall DiscPlayOnLButtonDown(_PARAMS *ptMsg);
void __stdcall DiscPlayOnLButtonUp(_PARAMS *ptMsg);
void __stdcall DiscPlayOnReturn(_PARAMS *ptMsg);
void __stdcall DiscPlayOnEscape(_PARAMS *ptMsg);
void __stdcall DiscCinematicsOnLButtonDown(_PARAMS *ptMsg);
void __stdcall DiscCinematicsOnLButtonUp(_PARAMS *ptMsg);
void __stdcall DiscCinematicsOnReturn(_PARAMS *ptMsg);
void __stdcall DiscCinematicsOnEscape(_PARAMS *ptMsg);

static CLIENTMSGHANDLER sgatPopupOkHandlers[4] =
	{
		{0, WM_LBUTTONDOWN, DiscPlayOnLButtonDown},
		{0, WM_LBUTTONUP, DiscPlayOnLButtonUp},
		{3, VK_ESCAPE, DiscPlayOnEscape},
		{3, VK_RETURN, DiscPlayOnReturn},
};

static CLIENTMSGHANDLER sgatPopupOkCancelHandlers[4] =
	{
		{0, WM_LBUTTONDOWN, DiscCinematicsOnLButtonDown},
		{0, WM_LBUTTONUP, DiscCinematicsOnLButtonUp},
		{3, VK_ESCAPE, DiscCinematicsOnEscape},
		{3, VK_RETURN, DiscCinematicsOnReturn},
};

DWORD __cdecl DiscLoadPictures(void)
{
	sghPopupOk = ArchiveLoadCel("Data\\Global\\UI\\Bigmenu\\popupok", 0);
	sghPopupOkCancel = ArchiveLoadCel("Data\\Global\\UI\\Bigmenu\\popupok", 0);
	sghPopupButtons = ArchiveLoadCel("Data\\Global\\UI\\Menu\\okcancelbtn", 0);
	return D2WinPaletteSetAct(0);
}

BOOL __cdecl DiscIsOk(void)
{
	return sgfPopupOk != 0;
}

BOOL __stdcall DiscPlayOnIdle(DWORD dwCount)
{
	D2CELCONTEXT tCelContext;
	int nOkFrame;
	DWORD dwFont;

	MsgSendPing();
	if (!D2GfxWindowUpdateMinimized() && D2GfxBeginFrame(TRUE, 0, 0, 0))
	{
		D2GfxScaleClearBackBuffer(0);
		D2WinPaletteUpdate();
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupOk;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 188, 328 - gnUiPanelY, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 444, 328 - gnUiPanelY, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(gnScreenWidth / 2 - 132, 190 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(5168), 0);
		if (FogIsExpansion())
			UICharDrawTextCentered(gnScreenWidth / 2 - 132, 205 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(21880), 0);
		else
			UICharDrawTextCentered(gnScreenWidth / 2 - 132, 205 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(5169), 0);
		D2WinFontSet(dwFont);
		nOkFrame = sgnPopupOkFrame;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupButtons;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = nOkFrame;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 272, 318 - gnUiPanelY, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(gnUiPanelX + 272, 310 - gnUiPanelY, gnUiPanelX + 368, (const WORD *)D2LangStrGetStringByIndex(5102), 0);
		D2WinFontSet(dwFont);
		CursorDraw();
		D2GfxEndFrameAndPresent();
	}
	SoundHdrUpdateFrame();
	return sgfPopupOk != 0;
}

void __fastcall DiscPlayDraw(DWORD dwArg)
{
	D2CELCONTEXT tCelContext;
	int nOkFrame;
	DWORD dwFont;

	if (!D2GfxWindowUpdateMinimized() && D2GfxBeginFrame(TRUE, 0, 0, 0))
	{
		D2GfxScaleClearBackBuffer(0);
		D2WinPaletteUpdate();
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupOk;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 188, 328 - gnUiPanelY, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 444, 328 - gnUiPanelY, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(gnScreenWidth / 2 - 132, 190 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(5168), 0);
		if (FogIsExpansion())
			UICharDrawTextCentered(gnScreenWidth / 2 - 132, 205 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(21880), 0);
		else
			UICharDrawTextCentered(gnScreenWidth / 2 - 132, 205 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(5169), 0);
		D2WinFontSet(dwFont);
		nOkFrame = sgnPopupOkFrame;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupButtons;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = nOkFrame;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 272, 318 - gnUiPanelY, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(gnUiPanelX + 272, 310 - gnUiPanelY, gnUiPanelX + 368, (const WORD *)D2LangStrGetStringByIndex(5102), 0);
		D2WinFontSet(dwFont);
		CursorDraw();
		D2GfxEndFrameAndPresent();
	}
}

BOOL __fastcall DiscAskPlay(void)
{
	sgfPopupOk = FALSE;
	D2WinPaletteRefresh(0);
	sghPopupOk = ArchiveLoadCel("Data\\Global\\UI\\Bigmenu\\popupok", 0);
	sghPopupOkCancel = ArchiveLoadCel("Data\\Global\\UI\\Bigmenu\\popupok", 0);
	sghPopupButtons = ArchiveLoadCel("Data\\Global\\UI\\Menu\\okcancelbtn", 0);
	D2WinPaletteSetAct(0);
	GameSetDrawMode(1);
	WndProcRegister(D2GfxWindowGetHandle(), sgatPopupOkHandlers, 4);
	ClientPump(DiscPlayOnIdle);
	WndProcUnregister(D2GfxWindowGetHandle(), sgatPopupOkHandlers, 4);
	GameSetDrawMode(0);
	if (sghPopupOk)
	{
		ArchiveFreeCel(sghPopupOk);
		sghPopupOk = NULL;
	}
	if (sghPopupOkCancel)
	{
		ArchiveFreeCel(sghPopupOkCancel);
		sghPopupOkCancel = NULL;
	}
	if (sghPopupButtons)
	{
		ArchiveFreeCel(sghPopupButtons);
		sghPopupButtons = NULL;
	}
	UISetLoadingPalette();
	return TRUE;
}

BOOL __fastcall DiscAskPlayAgain(void)
{
	sgfPopupOk = FALSE;
	D2WinPaletteRefresh(0);
	sghPopupOk = ArchiveLoadCel("Data\\Global\\UI\\Bigmenu\\popupok", 0);
	sghPopupOkCancel = ArchiveLoadCel("Data\\Global\\UI\\Bigmenu\\popupok", 0);
	sghPopupButtons = ArchiveLoadCel("Data\\Global\\UI\\Menu\\okcancelbtn", 0);
	D2WinPaletteSetAct(0);
	GameSetDrawMode(1);
	WndProcRegister(D2GfxWindowGetHandle(), sgatPopupOkHandlers, 4);
	ClientPump(DiscPlayOnIdle);
	WndProcUnregister(D2GfxWindowGetHandle(), sgatPopupOkHandlers, 4);
	GameSetDrawMode(0);
	if (sghPopupOk)
	{
		ArchiveFreeCel(sghPopupOk);
		sghPopupOk = NULL;
	}
	if (sghPopupOkCancel)
	{
		ArchiveFreeCel(sghPopupOkCancel);
		sghPopupOkCancel = NULL;
	}
	if (sghPopupButtons)
	{
		ArchiveFreeCel(sghPopupButtons);
		sghPopupButtons = NULL;
	}
	UISetLoadingPalette();
	return TRUE;
}

static __inline BOOL DiscCursorOnButton(int nLeft, int nBottom)
{
	int nX = (int)CursorGetX();
	int nY = (int)CursorGetY();

	return nX >= nLeft && nX <= nLeft + 96 && nY >= nBottom - 32 && nY <= nBottom;
}

void __stdcall DiscPlayOnLButtonDown(_PARAMS *ptMsg)
{
	if (DiscCursorOnButton(gnUiPanelX + 272, 310 - gnUiPanelY))
	{
		sgnPopupOkFrame = 1;
		sgfPopupPressed = TRUE;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall DiscPlayOnLButtonUp(_PARAMS *ptMsg)
{
	sgnPopupOkFrame = 0;
	if (sgfPopupPressed)
	{
		if (DiscCursorOnButton(gnUiPanelX + 272, 310 - gnUiPanelY))
		{
			sgfPopupOk = TRUE;
			sgfPopupPressed = FALSE;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall DiscPlayOnReturn(_PARAMS *ptMsg)
{
	sgfPopupOk = TRUE;
	sgfPopupPressed = FALSE;
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall DiscPlayOnEscape(_PARAMS *ptMsg)
{
	sgfPopupOk = FALSE;
}

BOOL __cdecl DiscIsOkOrCancel(void)
{
	if (sgfPopupYes || sgfPopupNo)
		return TRUE;
	return FALSE;
}

BOOL __stdcall DiscCinematicsOnIdle(DWORD dwCount)
{
	D2CELCONTEXT tCelContext;
	int nString;
	int nNoFrame;
	DWORD dwFont;

	MsgSendPing();
	if (!D2GfxWindowUpdateMinimized() && D2GfxBeginFrame(TRUE, 0, 0, 0))
	{
		D2GfxScaleClearBackBuffer(0);
		D2WinPaletteUpdate();
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupOkCancel;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 188, 328 - gnUiPanelY, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 444, 328 - gnUiPanelY, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(gnScreenWidth / 2 - 132, 190 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(5168), 0);
		nString = 5170;
		if (sgfDiscExpansion)
			nString = 21880;
		UICharDrawTextCentered(gnScreenWidth / 2 - 132, 205 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(nString), 0);
		D2WinFontSet(dwFont);
		nNoFrame = sgnPopupNoFrame;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupButtons;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = sgnPopupOkFrame;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 206, 318 - gnUiPanelY, -1, 5, 0);
		tCelContext.dwFrame = nNoFrame;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 338, 318 - gnUiPanelY, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(gnUiPanelX + 206, 310 - gnUiPanelY, gnUiPanelX + 302, (const WORD *)D2LangStrGetStringByIndex(5102), 0);
		UICharDrawTextCentered(gnUiPanelX + 338, 310 - gnUiPanelY, gnUiPanelX + 434, (const WORD *)D2LangStrGetStringByIndex(5103), 0);
		D2WinFontSet(dwFont);
		CursorDraw();
		D2GfxEndFrameAndPresent();
	}
	SoundHdrUpdateFrame();
	if (sgfPopupYes || sgfPopupNo)
		return TRUE;
	return FALSE;
}

void __fastcall DiscCinematicsDraw(DWORD dwArg)
{
	D2CELCONTEXT tCelContext;
	int nString;
	int nNoFrame;
	DWORD dwFont;

	if (!D2GfxWindowUpdateMinimized() && D2GfxBeginFrame(TRUE, 0, 0, 0))
	{
		D2GfxScaleClearBackBuffer(0);
		D2WinPaletteUpdate();
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupOkCancel;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 188, 328 - gnUiPanelY, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 444, 328 - gnUiPanelY, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(gnScreenWidth / 2 - 132, 190 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(5168), 0);
		nString = 5170;
		if (sgfDiscExpansion)
			nString = 21880;
		UICharDrawTextCentered(gnScreenWidth / 2 - 132, 205 - gnUiPanelY, gnUiPanelX + 452, (const WORD *)D2LangStrGetStringByIndex(nString), 0);
		D2WinFontSet(dwFont);
		nNoFrame = sgnPopupNoFrame;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupButtons;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = sgnPopupOkFrame;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 206, 318 - gnUiPanelY, -1, 5, 0);
		tCelContext.dwFrame = nNoFrame;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 338, 318 - gnUiPanelY, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(gnUiPanelX + 206, 310 - gnUiPanelY, gnUiPanelX + 302, (const WORD *)D2LangStrGetStringByIndex(5102), 0);
		UICharDrawTextCentered(gnUiPanelX + 338, 310 - gnUiPanelY, gnUiPanelX + 434, (const WORD *)D2LangStrGetStringByIndex(5103), 0);
		D2WinFontSet(dwFont);
		CursorDraw();
		D2GfxEndFrameAndPresent();
	}
}

BOOL __fastcall DiscAskCinematics(void)
{
	BOOL fOk = TRUE;

	sgfPopupNo = FALSE;
	sgfPopupYes = FALSE;
	D2WinPaletteRefresh(0);
	sghPopupOk = ArchiveLoadCel("Data\\Global\\UI\\Bigmenu\\popupok", 0);
	sghPopupOkCancel = ArchiveLoadCel("Data\\Global\\UI\\Bigmenu\\popupok", 0);
	sghPopupButtons = ArchiveLoadCel("Data\\Global\\UI\\Menu\\okcancelbtn", 0);
	D2WinPaletteSetAct(0);
	GameSetDrawMode(2);
	WndProcRegister(D2GfxWindowGetHandle(), sgatPopupOkCancelHandlers, 4);
	ClientPump(DiscCinematicsOnIdle);
	if (sgfPopupNo)
		fOk = FALSE;
	WndProcUnregister(D2GfxWindowGetHandle(), sgatPopupOkCancelHandlers, 4);
	GameSetDrawMode(0);
	if (sghPopupOk)
	{
		ArchiveFreeCel(sghPopupOk);
		sghPopupOk = NULL;
	}
	if (sghPopupOkCancel)
	{
		ArchiveFreeCel(sghPopupOkCancel);
		sghPopupOkCancel = NULL;
	}
	if (sghPopupButtons)
	{
		ArchiveFreeCel(sghPopupButtons);
		sghPopupButtons = NULL;
	}
	UISetLoadingPalette();
	return fOk;
}

void __stdcall DiscCinematicsOnLButtonDown(_PARAMS *ptMsg)
{
	if (DiscCursorOnButton(gnUiPanelX + 206, 310 - gnUiPanelY))
		sgnPopupOkFrame = 1;
	else if (DiscCursorOnButton(gnUiPanelX + 338, 310 - gnUiPanelY))
		sgnPopupNoFrame = 1;
	else
	{
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgfPopupPressed = TRUE;
	SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall DiscCinematicsOnLButtonUp(_PARAMS *ptMsg)
{
	sgnPopupOkFrame = 0;
	sgnPopupNoFrame = 0;
	if (sgfPopupPressed)
	{
		if (DiscCursorOnButton(gnUiPanelX + 206, 310 - gnUiPanelY))
		{
			sgfPopupYes = TRUE;
			sgfPopupPressed = FALSE;
		}
		if (DiscCursorOnButton(gnUiPanelX + 338, 310 - gnUiPanelY))
		{
			sgfPopupNo = TRUE;
			sgfPopupPressed = FALSE;
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else
	{
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}

void __stdcall DiscCinematicsOnReturn(_PARAMS *ptMsg)
{
	sgfPopupYes = TRUE;
	sgfPopupPressed = FALSE;
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall DiscCinematicsOnEscape(_PARAMS *ptMsg)
{
	sgfPopupNo = TRUE;
}

void __cdecl DiscFreePictures(void)
{
	if (sghPopupOk)
	{
		ArchiveFreeCel(sghPopupOk);
		sghPopupOk = NULL;
	}
	if (sghPopupOkCancel)
	{
		ArchiveFreeCel(sghPopupOkCancel);
		sghPopupOkCancel = NULL;
	}
	if (sghPopupButtons)
	{
		ArchiveFreeCel(sghPopupButtons);
		sghPopupButtons = NULL;
	}
	UISetLoadingPalette();
}

void __fastcall DiscSetExpansion(BOOL fExpansion)
{
	sgfDiscExpansion = fExpansion;
}
