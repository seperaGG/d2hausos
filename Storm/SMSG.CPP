#include "Storm.h"
#include "StormTpl.h"

#define MSG_TYPE_MESSAGE 1397576519
#define MSG_TYPE_COMMAND 1397576520
#define MSG_TYPE_KEYDOWN 1397576521
#define MSG_TYPE_KEYUP 1397576522

struct WNDREC : TSLinkedNode<WNDREC>
{
	HWND hWnd;
};

static TSList<WNDREC, TSGetLink<WNDREC> > sgtMsgWindows;
static HWND sghMsgMainWindow = NULL;

static void __fastcall SMsgDestroyWindow(HWND hWnd);
static WNDREC *__fastcall SMsgFindWindow(HWND hWnd);
static BOOL __fastcall SMsgRegister(DWORD dwType, HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler);
static void __fastcall SMsgCreateWindow(HWND hWnd);
static BOOL __fastcall SMsgUnregister(DWORD dwType, HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler);

BOOL __stdcall SMsgBreakHandlerChain(MSGPARAMS *ptParams)
{
	return SEvtBreakHandlerChain(ptParams);
}

BOOL __fastcall SMsgDestroyWindows(void)
{
	WNDREC *ptWindow;

	while ((ptWindow = sgtMsgWindows.Head()) != NULL)
		SMsgDestroyWindow(ptWindow->hWnd);
	return TRUE;
}

static void __fastcall SMsgDestroyWindow(HWND hWnd)
{
	WNDREC *ptWindow;

	if (hWnd == sghMsgMainWindow)
		sghMsgMainWindow = NULL;
	ptWindow = SMsgFindWindow(hWnd);
	if (!ptWindow)
		return;
	SEvtUnregisterType(MSG_TYPE_MESSAGE, (DWORD)hWnd);
	SEvtUnregisterType(MSG_TYPE_COMMAND, (DWORD)hWnd);
	SEvtUnregisterType(MSG_TYPE_KEYUP, (DWORD)hWnd);
	SEvtUnregisterType(MSG_TYPE_KEYDOWN, (DWORD)hWnd);
	sgtMsgWindows.DeleteElement(ptWindow);
}

static WNDREC *__fastcall SMsgFindWindow(HWND hWnd)
{
	STORM_ITERATE(WNDREC, sgtMsgWindows, ptWindow)
	{
		if (ptWindow->hWnd == hWnd)
			return ptWindow;
	}
	return NULL;
}

BOOL __stdcall SMsgDispatchMessage(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL *pfHandled, LRESULT *plResult)
{
	MSGPARAMS tParams;
	HWND hTarget;

	if (pfHandled)
		*pfHandled = FALSE;
	if (plResult)
		*plResult = 0;
	tParams.window = hWnd;
	tParams.dwMessage = uMsg;
	tParams.dwWParam = wParam;
	tParams.dwLParam = lParam;
	if (uMsg == WM_COMMAND)
		tParams.field_10 = wParam >> 16;
	else
		tParams.field_10 = 0;
	tParams.fHandled = FALSE;
	tParams.dwResult = 0;
	hTarget = hWnd;
	for (;;)
	{
		SEvtDispatch(MSG_TYPE_MESSAGE, (DWORD)hTarget, uMsg, &tParams);
		if (uMsg == WM_COMMAND)
			SEvtDispatch(MSG_TYPE_COMMAND, (DWORD)hTarget, wParam & 65535, &tParams);
		else if (uMsg == WM_KEYDOWN)
			SEvtDispatch(MSG_TYPE_KEYDOWN, (DWORD)hTarget, wParam, &tParams);
		else if (uMsg == WM_KEYUP)
			SEvtDispatch(MSG_TYPE_KEYUP, (DWORD)hTarget, wParam, &tParams);
		if (!hTarget || hTarget != sghMsgMainWindow)
			break;
		hTarget = NULL;
	}
	if (uMsg == WM_NCDESTROY)
		SMsgDestroyWindow(hWnd);
	if (pfHandled)
		*pfHandled = tParams.fHandled;
	if (plResult)
		*plResult = tParams.dwResult;
	return TRUE;
}

int __stdcall SMsgRunMessageLoop(PFNMSGIDLE pfnIdle, BOOL fCleanup)
{
	MSG tMsg;
	DWORD dwCount;

	dwCount = 0;
	for (;;)
	{
		if (!PeekMessageA(&tMsg, NULL, 0, 0, PM_NOREMOVE) && pfnIdle && pfnIdle(dwCount++))
			continue;
		dwCount = 0;
		if (!GetMessageA(&tMsg, NULL, 0, 0))
			break;
		TranslateMessage(&tMsg);
		DispatchMessageA(&tMsg);
	}
	if (fCleanup)
		StormDestroy();
	return (int)tMsg.wParam;
}

HWND __stdcall SDrawGetWindow(void)
{
	return sghMsgMainWindow;
}

static LRESULT __stdcall SMsgDefWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

WNDPROC __stdcall SMsgGetDefWindowProc(DWORD dwReserved)
{
	VALIDATEBEGIN;
	VALIDATE(!dwReserved);
	VALIDATEENDVAL(NULL);
	return SMsgDefWindowProc;
}

static LRESULT __stdcall SMsgDefWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL fHandled;
	LRESULT lResult;

	fHandled = FALSE;
	lResult = 0;
	if (SMsgDispatchMessage(hWnd, uMsg, wParam, lParam, &fHandled, &lResult) && fHandled)
		return lResult;
	return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

BOOL __stdcall SMsgPopRegisterState(HWND hWnd)
{
	SEvtPopState(MSG_TYPE_COMMAND, (DWORD)hWnd);
	SEvtPopState(MSG_TYPE_KEYDOWN, (DWORD)hWnd);
	SEvtPopState(MSG_TYPE_KEYUP, (DWORD)hWnd);
	SEvtPopState(MSG_TYPE_MESSAGE, (DWORD)hWnd);
	return TRUE;
}

BOOL __stdcall SMsgPushRegisterState(HWND hWnd)
{
	SEvtPushState(MSG_TYPE_COMMAND, (DWORD)hWnd);
	SEvtPushState(MSG_TYPE_KEYDOWN, (DWORD)hWnd);
	SEvtPushState(MSG_TYPE_KEYUP, (DWORD)hWnd);
	SEvtPushState(MSG_TYPE_MESSAGE, (DWORD)hWnd);
	return TRUE;
}

BOOL __stdcall SMsgRegisterCommand(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	return SMsgRegister(MSG_TYPE_COMMAND, hWnd, dwId, pfnHandler);
}

static BOOL __fastcall SMsgRegister(DWORD dwType, HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	VALIDATEBEGIN;
	VALIDATE(pfnHandler);
	VALIDATEEND;
	if (!SMsgFindWindow(hWnd))
		SMsgCreateWindow(hWnd);
	return SEvtRegisterHandler(dwType, (DWORD)hWnd, dwId, 0, pfnHandler);
}

static void __fastcall SMsgCreateWindow(HWND hWnd)
{
	sgtMsgWindows.NewNode(LINK_BEFORE, 0, 0)->hWnd = hWnd;
}

BOOL __stdcall SMsgRegisterKeyDown(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	return SMsgRegister(MSG_TYPE_KEYDOWN, hWnd, dwId, pfnHandler);
}

BOOL __stdcall SMsgRegisterKeyUp(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	return SMsgRegister(MSG_TYPE_KEYUP, hWnd, dwId, pfnHandler);
}

BOOL __stdcall SMsgRegisterMessage(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	return SMsgRegister(MSG_TYPE_MESSAGE, hWnd, dwId, pfnHandler);
}

BOOL __stdcall SDrawSetWindow(HWND hWnd)
{
	sghMsgMainWindow = hWnd;
	return TRUE;
}

BOOL __stdcall SMsgUnregisterCommand(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	return SMsgUnregister(MSG_TYPE_COMMAND, hWnd, dwId, pfnHandler);
}

static BOOL __fastcall SMsgUnregister(DWORD dwType, HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	if (!SMsgFindWindow(hWnd))
		SMsgCreateWindow(hWnd);
	return SEvtUnregisterHandler(dwType, (DWORD)hWnd, dwId, pfnHandler);
}

BOOL __stdcall SMsgUnregisterKeyDown(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	return SMsgUnregister(MSG_TYPE_KEYDOWN, hWnd, dwId, pfnHandler);
}

BOOL __stdcall SMsgUnregisterKeyUp(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	return SMsgUnregister(MSG_TYPE_KEYUP, hWnd, dwId, pfnHandler);
}

BOOL __stdcall SMsgUnregisterMessage(HWND hWnd, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	return SMsgUnregister(MSG_TYPE_MESSAGE, hWnd, dwId, pfnHandler);
}
