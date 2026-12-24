#include "D2Client.h"

static HCELFILE sghPopupOk = NULL;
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
	DWORD dwFont;

	MsgSendPing();
	if (!D2GfxWindowUpdateMinimized() && D2GfxBeginFrame())
	{
		D2GfxScaleClearBackBuffer(0);
		D2WinPaletteUpdate();
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupOk;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 188, 328, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, 444, 328, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(188, 190, 452, (const WORD *)D2LangStrGetStringByIndex(5168), 0);
		UICharDrawTextCentered(188, 205, 452, (const WORD *)D2LangStrGetStringByIndex(5169), 0);
		D2WinFontSet(dwFont);
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupButtons;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = sgnPopupOkFrame;
		D2GfxScaleDrawCel(&tCelContext, 272, 318, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(272, 310, 368, (const WORD *)D2LangStrGetStringByIndex(5102), 0);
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
	DWORD dwFont;

	if (!D2GfxWindowUpdateMinimized() && D2GfxBeginFrame())
	{
		D2GfxScaleClearBackBuffer(0);
		D2WinPaletteUpdate();
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupOk;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 188, 328, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, 444, 328, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(188, 190, 452, (const WORD *)D2LangStrGetStringByIndex(5168), 0);
		UICharDrawTextCentered(188, 205, 452, (const WORD *)D2LangStrGetStringByIndex(5169), 0);
		D2WinFontSet(dwFont);
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupButtons;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = sgnPopupOkFrame;
		D2GfxScaleDrawCel(&tCelContext, 272, 318, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(272, 310, 368, (const WORD *)D2LangStrGetStringByIndex(5102), 0);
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

void __stdcall DiscPlayOnLButtonDown(_PARAMS *ptMsg)
{
	int nX = (int)CursorGetX();
	int nY = (int)CursorGetY();

	if (nX >= 272 && nX <= 368 && nY >= 278 && nY <= 310)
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
	int nX;
	int nY;

	sgnPopupOkFrame = 0;
	if (sgfPopupPressed)
	{
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 272 && nX <= 368 && nY >= 278 && nY <= 310)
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
	int nNoFrame;
	DWORD dwFont;

	MsgSendPing();
	if (!D2GfxWindowUpdateMinimized() && D2GfxBeginFrame())
	{
		D2GfxScaleClearBackBuffer(0);
		D2WinPaletteUpdate();
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupOkCancel;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 188, 328, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, 444, 328, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(188, 190, 452, (const WORD *)D2LangStrGetStringByIndex(5168), 0);
		UICharDrawTextCentered(188, 205, 452, (const WORD *)D2LangStrGetStringByIndex(5170), 0);
		D2WinFontSet(dwFont);
		nNoFrame = sgnPopupNoFrame;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupButtons;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = sgnPopupOkFrame;
		D2GfxScaleDrawCel(&tCelContext, 206, 318, -1, 5, 0);
		tCelContext.dwFrame = nNoFrame;
		D2GfxScaleDrawCel(&tCelContext, 338, 318, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(206, 310, 302, (const WORD *)D2LangStrGetStringByIndex(5102), 0);
		UICharDrawTextCentered(338, 310, 434, (const WORD *)D2LangStrGetStringByIndex(5103), 0);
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
	int nNoFrame;
	DWORD dwFont;

	if (!D2GfxWindowUpdateMinimized() && D2GfxBeginFrame())
	{
		D2GfxScaleClearBackBuffer(0);
		D2WinPaletteUpdate();
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupOkCancel;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 188, 328, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, 444, 328, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(188, 190, 452, (const WORD *)D2LangStrGetStringByIndex(5168), 0);
		UICharDrawTextCentered(188, 205, 452, (const WORD *)D2LangStrGetStringByIndex(5170), 0);
		D2WinFontSet(dwFont);
		nNoFrame = sgnPopupNoFrame;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPopupButtons;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = sgnPopupOkFrame;
		D2GfxScaleDrawCel(&tCelContext, 206, 318, -1, 5, 0);
		tCelContext.dwFrame = nNoFrame;
		D2GfxScaleDrawCel(&tCelContext, 338, 318, -1, 5, 0);
		dwFont = D2WinFontSet(1);
		UICharDrawTextCentered(206, 310, 302, (const WORD *)D2LangStrGetStringByIndex(5102), 0);
		UICharDrawTextCentered(338, 310, 434, (const WORD *)D2LangStrGetStringByIndex(5103), 0);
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
	int nX = (int)CursorGetX();
	int nY = (int)CursorGetY();

	if (nX >= 206 && nX <= 302 && nY >= 278 && nY <= 310)
		sgnPopupOkFrame = 1;
	else
	{
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX < 338 || nX > 434 || nY < 278 || nY > 310)
		{
			GameButtonsClear();
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		sgnPopupNoFrame = 1;
	}
	sgfPopupPressed = TRUE;
	SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall DiscCinematicsOnLButtonUp(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	sgnPopupOkFrame = 0;
	sgnPopupNoFrame = 0;
	if (sgfPopupPressed)
	{
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 206 && nX <= 302 && nY >= 278 && nY <= 310)
		{
			sgfPopupYes = TRUE;
			sgfPopupPressed = FALSE;
		}
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 338 && nX <= 434 && nY >= 278 && nY <= 310)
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
