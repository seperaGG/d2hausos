#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\CORE\\WNDPROC.CPP"
#include "D2Client.h"
#include "D2Macros.h"

BOOL sgfNoSleep = 1;

static void __stdcall ClientOnQuit(_PARAMS *ptMsg)
{
	PostQuitMessage(0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
}

static void __stdcall ClientOnActivate(_PARAMS *ptMsg)
{
	sgfNoSleep = ptMsg->dwWParam != 0;
	ptMsg->dwHandled = 0;
}

static void __stdcall ClientOnDefault(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = DefWindowProcA((HWND)ptMsg->window, ptMsg->dwMessage, ptMsg->dwWParam, ptMsg->dwLParam);
}

static void __stdcall WndProcOnClose(_PARAMS *ptMsg)
{
	SendMessageA((HWND)ptMsg->window, WM_CLOSE, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
}

static void __stdcall WndProcOnIgnore(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
}

static void __stdcall WndProcOnUser(_PARAMS *ptMsg)
{
	SendMessageA((HWND)ptMsg->window, WM_USER, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
}

LRESULT __stdcall ClientWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL fUsed;
	LRESULT lResult;

	fUsed = FALSE;
	lResult = 0;
	RecordOnWindowMessage(uMsg, wParam, lParam);
	if (!RecordTestReplay() || uMsg == WM_CLOSE)
	{
		if (SMsgDispatchMessage(hWnd, uMsg, wParam, lParam, &fUsed, &lResult) && fUsed)
			return lResult;
	}
	return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

int __fastcall ClientPump(PFNCLIENTIDLE pfnIdle)
{
	MSG tMsg;
	DWORD dwCount;
	int nGot;
	int nIdle;

	dwCount = 0;
	nGot = 1;
	while (nGot)
	{
		if (PeekMessageA(&tMsg, NULL, 0, 0, PM_NOREMOVE))
		{
			nGot = GetMessageA(&tMsg, NULL, 0, 0);
			if (nGot)
			{
				if (!sghLngAccel || !TranslateAcceleratorA(D2GfxWindowGetHandle(), sghLngAccel, &tMsg))
				{
					if (sghAccelTable)
						TranslateAcceleratorA(D2GfxWindowGetHandle(), sghAccelTable, &tMsg);
				}
			}
			TranslateMessage(&tMsg);
			DispatchMessageA(&tMsg);
		}
		else
		{
			if (pfnIdle)
			{
				nIdle = pfnIdle(dwCount++);
				if (nIdle)
				{
					if (!nGot)
						return 1;
					return nIdle;
				}
			}
			if (!sgfNoSleep)
				Sleep(0);
		}
	}
	return 1;
}

void __fastcall WndProcRegisterOne(HWND hWnd, DWORD dwType, DWORD id, PFNCLIENTMSG pfnHandler)
{
#line 304
	D2ASSERT(hWnd);
	switch (dwType)
	{
	case CLIENTMSG_MESSAGE:
#line 308
		D2ASSERT(id != WM_COMMAND);
		SMsgRegisterMessage(hWnd, id, pfnHandler);
		break;
	case CLIENTMSG_COMMAND:
		SMsgRegisterCommand(hWnd, id, pfnHandler);
		break;
	case CLIENTMSG_KEYUP:
		SMsgRegisterKeyUp(hWnd, id, pfnHandler);
		break;
	case CLIENTMSG_KEYDOWN:
		SMsgRegisterKeyDown(hWnd, id, pfnHandler);
		break;
	}
}

void __fastcall WndProcUnregisterOne(HWND hWnd, DWORD dwType, DWORD id, PFNCLIENTMSG pfnHandler)
{
#line 337
	D2ASSERT(hWnd);
	switch (dwType)
	{
	case CLIENTMSG_MESSAGE:
#line 341
		D2ASSERT(id != WM_COMMAND);
		SMsgUnregisterMessage(hWnd, id, pfnHandler);
		break;
	case CLIENTMSG_COMMAND:
		SMsgUnregisterCommand(hWnd, id, pfnHandler);
		break;
	case CLIENTMSG_KEYUP:
		SMsgUnregisterKeyUp(hWnd, id, pfnHandler);
		break;
	case CLIENTMSG_KEYDOWN:
		SMsgUnregisterKeyDown(hWnd, id, pfnHandler);
		break;
	}
}

void __fastcall WndProcRegister(HWND hWnd, CLIENTMSGHANDLER *ptTable, DWORD dwCount)
{
	DWORD i;

#line 371
	D2ASSERT(hWnd);
	for (i = 0; i < dwCount; i++)
		WndProcRegisterOne(hWnd, ptTable[i].dwType, ptTable[i].dwId, ptTable[i].pfnHandler);
}
void __fastcall WndProcUnregister(HWND hWnd, CLIENTMSGHANDLER *ptTable, DWORD dwCount)
{
	DWORD i;

#line 390
	D2ASSERT(hWnd);
	for (i = 0; i < dwCount; i++)
		WndProcUnregisterOne(hWnd, ptTable[i].dwType, ptTable[i].dwId, ptTable[i].pfnHandler);
}

CLIENTMSGHANDLER sgatWndProcHandlers[6] =
	{
		{0, 2, ClientOnQuit},
		{0, 28, ClientOnActivate},
		{0, 132, ClientOnDefault},
		{1, 40100, WndProcOnClose},
		{1, 4001, WndProcOnUser},
		{0, 1024, WndProcOnIgnore},
};

BOOL __fastcall WndProcInit(HWND hWnd)
{
#line 408
	D2ASSERT(hWnd);
	WndProcRegister(hWnd, sgatWndProcHandlers, 6);
	SMsgPushRegisterState(hWnd);
	return TRUE;
}

DWORD __fastcall WndProcFree(HWND hWnd)
{
	WndProcUnregister(hWnd, sgatWndProcHandlers, 6);
	return SMsgPopRegisterState(hWnd);
}
