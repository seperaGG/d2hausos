#include "D2Client.h"

static void __stdcall ScreenOnClickCloseWindow(_PARAMS *ptMsg);
BOOL __stdcall ScreenDrawEmptyFrame(DWORD dwCount);
BOOL __cdecl ScreenRunBlank(void);
static void __stdcall ScreenOnClickIgnoredFirst(_PARAMS *ptMsg);
static void __stdcall ScreenOnClickIgnoredSecond(_PARAMS *ptMsg);
static void __stdcall ScreenOnClickIgnoredThird(_PARAMS *ptMsg);

static CLIENTMSGHANDLER sgatScreenHandlers[1] =
	{
		{0, WM_LBUTTONDOWN, ScreenOnClickCloseWindow},
};

static void __stdcall ScreenOnClickCloseWindow(_PARAMS *ptMsg)
{
	SendMessageA((HWND)ptMsg->window, WM_CLOSE, 0, 0);
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}

BOOL __stdcall ScreenDrawEmptyFrame(DWORD dwCount)
{
	if (D2GfxBeginFrame(TRUE, 0, 0, 0))
	{
		D2GfxScaleClearBackBuffer(0);
		CursorDraw();
		D2GfxEndFrameAndPresent();
	}
	return FALSE;
}

BOOL __cdecl ScreenRunBlank(void)
{
	CreateInit();
	WndProcRegister(D2GfxWindowGetHandle(), sgatScreenHandlers, 1);
	WndProcRegisterOne(D2GfxWindowGetHandle(), 0, WM_LBUTTONDOWN, ScreenOnClickIgnoredFirst);
	WndProcRegisterOne(D2GfxWindowGetHandle(), 0, WM_LBUTTONDOWN, ScreenOnClickIgnoredSecond);
	WndProcRegisterOne(D2GfxWindowGetHandle(), 0, WM_LBUTTONDOWN, ScreenOnClickIgnoredThird);
	ClientPump(ScreenDrawEmptyFrame);
	CreateFree();
	return TRUE;
}

static void __stdcall ScreenOnClickIgnoredFirst(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}
void __fastcall ScreenUnusedSortRow(int nA, int nB) { UnitSndChangeMode((UNIT *)(nA * nB + nA / 3 - nB * 5), nA ^ nB); }
static void __stdcall ScreenOnClickIgnoredSecond(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}

static void __stdcall ScreenOnClickIgnoredThird(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}
