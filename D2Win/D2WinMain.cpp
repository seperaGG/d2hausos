#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Win\\Src\\D2WinMain.cpp"
#include "D2Win.h"
#include "D2CMP.h"
#include "D2sound.h"
#include "Macros.h"
#include <stdio.h>
#include <time.h>

void __fastcall D2WinFontInit(void);
void __fastcall D2WinFontDestroy(void);
void __fastcall D2WinListLoadPentagram(void);
void __fastcall D2WinListFreePentagram(void);
void __fastcall D2CompLoadPalettes(void);
D2COMPOSITEUNIT * __fastcall D2CompGetFirst(void);
D2COMPOSITEUNIT * __stdcall D2CompGetNext(D2COMPOSITEUNIT *ptUnit);
void __fastcall D2CompUnitDrawUnder(D2COMPOSITEUNIT *hCompositeUnit);
BOOL __fastcall D2CompUnitDraw(D2COMPOSITEUNIT *hCompositeUnit, DWORD dwColor);
BOOL __fastcall D2CompUnitDrawName(D2COMPOSITEUNIT *hCompositeUnit);
BOOL __fastcall D2CompUnitDrawInfo(D2COMPOSITEUNIT *hCompositeUnit);
void __fastcall D2WinRegisterMessages(HWND hWnd, D2WINMSGENTRY *ptTable, DWORD dwCount);
void __fastcall D2WinUnregisterMessages(HWND hWnd, D2WINMSGENTRY *ptTable, DWORD dwCount);
extern "C" void __fastcall D2WinEditBoxDeselect(void *hChild);
BOOL __fastcall D2WinEditBoxOnChar(void *hChild, char chKey);
BOOL __fastcall D2WinEditBoxOnKeyDown(D2WINCONTROL *hChild, char chKey);
void __fastcall D2WinButtonClick(_PARAMS *ptMsg);

D2WINEDITBOX * __fastcall D2WinEditBoxCreate(int nX, int nY, int nWidth, int nHeight, int nMarginX, int nMarginY, HCELFILE hCelFile, PFNEDITRETURN pfnReturn, PFNWINMSG pfnCallback, DWORD dwEditFlags, D2WINFONTDESC *ptFont);
DWORD __fastcall D2WinEditBoxDestroy(void *hChild);
D2WINIMAGE * __fastcall D2WinImageCreate(int nX, int nY, int nWidth, int nHeight, HCELFILE hCelFile, PFNWINMSG pfnCallback, D2WINHOTSPOT *ptHotSpots, PFNWINMSG pfnKey);
D2WINFRAMEIMAGE * __fastcall D2WinFrameImageCreate(int nX, int nY, int nWidth, int nHeight, HCELFILE hCelFile, int nEdgeX, int nEdgeY);
DWORD __fastcall D2WinImageDestroy(void *hChild);
DWORD __fastcall D2WinFrameImageDestroy(D2WINFRAMEIMAGE *ptImageData);
D2WINANIMIMAGE * __fastcall D2WinAnimImageCreate(int nX, int nY, int nWidth, int nHeight, HCELFILE hCelFile, int nSpeed, PFNWINMSG pfnCallback, D2WINANIMSTATE *ptStates, DWORD dwDrawMode, PFNWINMSG pfnHover);
DWORD __fastcall D2WinAnimImageDestroy(void *hChild);
D2WINBUTTON * __fastcall D2WinButtonCreate(int nX, int nY, int nWidth, int nHeight, HCELFILE hCelFile, PFNWINMSG pfnCallback, DWORD dwKey, int nFirstCel, DWORD dwButtonFlags, DWORD dwStringId, PFNWINMSG pfnHover);
DWORD __fastcall D2WinButtonDestroy(void *hChild);
D2WINLIST * __fastcall D2WinListCreate(int nX, int nY, int nWidth, int nHeight, D2WINLISTENTRY *ptEntries, D2WINFONTDESC *ptFont);
DWORD __fastcall D2WinListDestroy(void *hChild);
D2WINACCOUNTLIST * __fastcall D2WinAccountListCreate(int nX, int nY, int nWidth, int nHeight, DWORD dwControlFlags, D2WINFONTDESC *ptFont);
DWORD __fastcall D2WinAccountListDestroy(void *hChild);
typedef BOOL (__stdcall *PFNWINLOOP)(DWORD dwPass);

struct D2WINJPEG
{
 	DWORD		unobserved_00;
 	BYTE		*pbImage;
 	int			nImageWidth;
 	int			nImageHeight;
 	int			nRowPadding;
 	DWORD		unobserved_14;
 	DWORD		field_18;
 	DWORD		unobserved_1c;
 	const char	*pszFileName;
 	DWORD		unobserved_24[2];
 	int			field_2c;
 	int			field_30;
 	DWORD		unobserved_34[7];
 	int			field_50;
 	BYTE		unobserved_54[19948];
};

static HCELFILE sghCursor = { 0 };
int sgnCursorDrawnX = 0;
int sgnCursorDrawnY = 0;
static DWORD sgdwCursorCel = 0;
D2WINDOWDATA sgtWindowData = { 0 };
static BOOL sgfQuitPosted = 0;
static DWORD sgdwLastScreenshot = 0;

static void __stdcall D2WinMainOnMouseMove(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnChar(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnEscape(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnKeyDown(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnControlDown(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnControlUp(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnSysCommand(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnActivateApp(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnPrintScreen(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnKeyM(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnMouseButton(_PARAMS *ptMsg);
static void __stdcall D2WinMainOnMouseWheel(_PARAMS *ptMsg);
LRESULT __stdcall D2WinMainWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL __fastcall D2WinMainFreeDeadChildren(void);
void __fastcall D2WinMainDraw(void);

static BOOL sgfCursor = TRUE;
static int sgnScreenshot = 1;

#ifndef WM_MOUSEWHEEL
#define WM_MOUSEWHEEL			522
#define WHEEL_DELTA				120
#endif
#define NUM_WINDOW_MESSAGES		28

static D2WINMSGENTRY sgatMessages[NUM_WINDOW_MESSAGES] =
{
	{ D2WINMSG_MESSAGE, WM_MOUSEMOVE, (PFNMSGHANDLER)D2WinMainOnMouseMove },
	{ D2WINMSG_MESSAGE, WM_LBUTTONDOWN, (PFNMSGHANDLER)D2WinMainOnMouseButton },
	{ D2WINMSG_MESSAGE, WM_LBUTTONUP, (PFNMSGHANDLER)D2WinMainOnMouseButton },
	{ D2WINMSG_MESSAGE, WM_RBUTTONDOWN, (PFNMSGHANDLER)D2WinMainOnMouseButton },
	{ D2WINMSG_MESSAGE, WM_RBUTTONUP, (PFNMSGHANDLER)D2WinMainOnMouseButton },
	{ D2WINMSG_MESSAGE, WM_CHAR, (PFNMSGHANDLER)D2WinMainOnChar },
	{ D2WINMSG_KEYDOWN, VK_BACK, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_LEFT, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_RIGHT, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_HOME, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_END, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_DELETE, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_UP, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_DOWN, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_PRIOR, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_NEXT, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_RETURN, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_ESCAPE, (PFNMSGHANDLER)D2WinMainOnEscape },
	{ D2WINMSG_KEYDOWN, VK_TAB, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_SPACE, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, VK_CONTROL, (PFNMSGHANDLER)D2WinMainOnControlDown },
	{ D2WINMSG_KEYDOWN, VK_F1, (PFNMSGHANDLER)D2WinMainOnKeyDown },
	{ D2WINMSG_KEYDOWN, 'M', (PFNMSGHANDLER)D2WinMainOnKeyM },
	{ D2WINMSG_MESSAGE, WM_ACTIVATEAPP, (PFNMSGHANDLER)D2WinMainOnActivateApp },
	{ D2WINMSG_MESSAGE, WM_SYSCOMMAND, (PFNMSGHANDLER)D2WinMainOnSysCommand },
	{ D2WINMSG_KEYUP, VK_SNAPSHOT, (PFNMSGHANDLER)D2WinMainOnPrintScreen },
	{ D2WINMSG_KEYUP, VK_CONTROL, (PFNMSGHANDLER)D2WinMainOnControlUp },
	{ D2WINMSG_MESSAGE, WM_MOUSEWHEEL, (PFNMSGHANDLER)D2WinMainOnMouseWheel }
};

static BOOL sgfLoop = TRUE;

DWORD __stdcall D2WinCreateWindow(HINSTANCE hInstance, int nDisplayType, DWORD dwWindowed, DWORD dwAllowCompressed)
{
	D2CMPSpriteCacheLoadSettings(dwAllowCompressed);
	return D2GfxInit(hInstance, D2WinMainWindowProc, nDisplayType, dwWindowed);
}

BOOL __stdcall D2WinInitGraphics(DWORD dwWindowed, int nResolution)
{
	HWND hWnd;

	sgtWindowData.field_38 = TRUE;
	if (!D2GfxWindowCreate(dwWindowed, nResolution))
		return FALSE;
	D2CMPSpriteCacheInit(0, 8388608, 512000, 0);
	hWnd = D2GfxWindowGetHandle();
	sgtWindowData.field_0c = NULL;
	sgtWindowData.field_18 = NULL;
	sgtWindowData.field_1c = NULL;
	sgtWindowData.deadChildrenLocked = 0;
	sgtWindowData.field_28 = NULL;
	sgtWindowData.field_2c = NULL;
	sgtWindowData.field_24 = NULL;
	sgtWindowData.field_34 = NULL;
	sgtWindowData.field_30 = NULL;
	sgtWindowData.fDarken = FALSE;
	sgdwCursorCel = 0;
	sgtWindowData.field_4c = NULL;
	sgtWindowData.field_14 = nResolution;
	sgtWindowData.field_08 = hWnd;
	sgtWindowData.field_10 = dwWindowed;
	return TRUE;
}

BOOL __stdcall D2WinSetWindowProc(PFNWINDOWPROC pfnWindowProc)
{
	sgtWindowData.field_34 = pfnWindowProc;
	return TRUE;
}

BOOL __cdecl D2WinCreateParent(void)
{
	D2WinFontInit();
	D2WinFontSet(1);
	D2WinListLoadPentagram();
	D2CompLoadPalettes();
	sgtWindowData.field_34 = NULL;
	D2WinRegisterMessages(D2GfxWindowGetHandle(), sgatMessages, NUM_WINDOW_MESSAGES);
	D2WinPaletteSetAct(0);
	sgtWindowData.field_4c = NULL;
	return TRUE;
}

BOOL __fastcall D2WinCloseGraphics(void)
{
	sgtWindowData.field_38 = FALSE;
	sgtWindowData.field_08 = NULL;
	D2CMPSpriteCacheShutdown(1);
	D2GfxWindowDestroy();
	return TRUE;
}

extern "C" DWORD __stdcall D2WinCutsceneCreateWindow(void)
{
	sgtWindowData.field_14 = 0;
	return D2GfxCutsceneCreateWindow();
}

extern "C" void __stdcall D2WinCutsceneCloseWindow(int nResolution)
{
	sgtWindowData.field_14 = nResolution;
	if (nResolution == 1)
		D2CMPSpriteCacheShutdown(nResolution);
	D2GfxCutsceneCloseWindow(nResolution);
	if (nResolution == 1)
		D2CMPSpriteCacheInit(0, 8388608, 512000, 0);
}

BOOL __fastcall D2WinCloseParent(void)
{
	sgtWindowData.deadChildrenLocked = 0;
	D2WinMainFreeDeadChildren();
	D2WinListFreePentagram();
	D2WinFontDestroy();
	D2WinUnregisterMessages(D2GfxWindowGetHandle(), sgatMessages, NUM_WINDOW_MESSAGES);
	return TRUE;
}

BOOL __stdcall D2WinResizeWindow(int nResolution)
{
	sgtWindowData.field_14 = nResolution;
	D2CMPSpriteCacheShutdown(1);
	if (!D2GfxWindowSetResolution(nResolution, 0))
	{
		ErrorManagerLog("Failed to resize window... this is fatal!");
		exit(-1);
	}
	D2WinPaletteRefresh(FALSE);
	D2CMPSpriteCacheInit(0, 8388608, 512000, 0);
	return TRUE;
}

extern "C" DWORD __stdcall D2WinNukeCaches(void)
{
	return D2GfxNukeCaches();
}

BOOL __stdcall D2WinSetBackground(HCELFILE hCelFile)
{
	sgtWindowData.field_0c = hCelFile;
	return TRUE;
}

BOOL __stdcall D2WinSetCursor(HCELFILE hCelFile)
{
	sghCursor = hCelFile;
	return TRUE;
}

extern "C" void __stdcall D2WinSetQuitCallback(PFNWINQUIT pfnQuit)
{
	sgtWindowData.field_4c = pfnQuit;
}

BOOL __fastcall D2WinQuitLoop(void)
{
	sgfLoop = FALSE;
	return TRUE;
}

DWORD __stdcall D2WinLoop(PFNWINLOOP pfnPass)
{
	MSG tMsg;
	LARGE_INTEGER liNow, liFrequency;
	LONGLONG llLast;
	int nPass;

	nPass = 0;
	llLast = 0;
	while (sgfLoop)
	{
		if (PeekMessageA(&tMsg, NULL, 0, 0, PM_NOREMOVE))
		{
			sgfLoop = GetMessageA(&tMsg, NULL, 0, 0);
			if (!sgfLoop && sgtWindowData.field_4c)
				sgtWindowData.field_4c();
			TranslateMessage(&tMsg);
			DispatchMessageA(&tMsg);
		}
		else
		{
			QueryPerformanceCounter(&liNow);
			QueryPerformanceFrequency(&liFrequency);
			if ((liNow.QuadPart - llLast) * 25 > liFrequency.QuadPart)
			{
				llLast = liNow.QuadPart;
				if (pfnPass)
					pfnPass(nPass++);
				D2WinMainDraw();
			}
			sgtWindowData.field_28 = sgtWindowData.field_24;
		}
	}
	D2WinMainDraw();
	if (!sgfQuitPosted)
		sgfLoop = TRUE;
	return 0;
}

BOOL __stdcall D2WinChildSetCelFile(void *hChild, HCELFILE hCelFile)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

	ptChild->hCelFile = hCelFile;
	return TRUE;
}

BOOL __stdcall D2WinSetKeyFocus(void *hChild)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

	D2WINCONTROL *ptOld = (D2WINCONTROL *)sgtWindowData.field_24;

	if (ptOld)
	{
		if (ptChild != ptOld)
			D2WinEditBoxDeselect((D2WINEDITBOX *)ptOld);
	}
	sgtWindowData.field_24 = ptChild;
	return TRUE;
}

D2WINCONTROL * __fastcall D2WinGetKeyFocus(void)
{
	return sgtWindowData.field_28;
}

BOOL __stdcall D2WinMainAddChild(D2WINCONTROL *ptChild)
{
	D2WINCONTROL *ptLast;

	if (!sgtWindowData.field_18)
	{
		sgtWindowData.field_18 = ptChild;
		return TRUE;
	}
	for (ptLast = sgtWindowData.field_18; ptLast->ptNextChild; ptLast = ptLast->ptNextChild)
		;
	ptLast->ptNextChild = ptChild;
	return TRUE;
}

BOOL __fastcall D2WinMainAddDeadChild(D2WINCONTROL *ptChild)
{
	D2WINCONTROL *ptLast;

	ptChild->ptNextChild = NULL;
	if (!sgtWindowData.field_1c)
	{
		sgtWindowData.field_1c = ptChild;
		return TRUE;
	}
	for (ptLast = sgtWindowData.field_1c; ptLast->ptNextChild; ptLast = ptLast->ptNextChild)
		;
	ptLast->ptNextChild = ptChild;
	return TRUE;
}

BOOL __fastcall D2WinMainFreeDeadChildren(void)
{
	D2WINCONTROL *ptChild;
	D2WINCONTROL *ptNext;

	if (sgtWindowData.deadChildrenLocked > 0)
		return TRUE;
	while (sgtWindowData.field_1c && !(sgtWindowData.field_1c->dwFlags & gdwBitMasks[0]))
	{
		ptChild = sgtWindowData.field_1c;
		ptNext = ptChild->ptNextChild;
#line 514
		D2FREE2(ptChild);
		sgtWindowData.field_1c = ptNext;
	}
	while (sgtWindowData.field_1c && !(sgtWindowData.field_1c->dwFlags & gdwBitMasks[1]))
	{
		ptChild = sgtWindowData.field_1c;
		ptNext = ptChild->ptNextChild;
#line 523
		D2FREE2(ptChild);
		sgtWindowData.field_1c = ptNext;
	}
	return TRUE;
}

DWORD __stdcall D2WinMainFreeChild(D2WINCONTROL *ptChild)
{
	D2WINCONTROL *ptPrevious;
	D2WINCONTROL *ptNext;

	if (sgtWindowData.field_28 == ptChild)
		sgtWindowData.field_28 = NULL;
	if (sgtWindowData.field_24 == ptChild)
		sgtWindowData.field_24 = NULL;
	if (sgtWindowData.field_30 == ptChild)
	{
		sgtWindowData.field_30 = NULL;
		sgtWindowData.fDarken = FALSE;
	}
	if (sgtWindowData.field_2c == ptChild)
		sgtWindowData.field_2c = NULL;
	ptPrevious = sgtWindowData.field_18;
	if (!ptPrevious)
		return FALSE;
	if (ptPrevious == ptChild)
	{
		sgtWindowData.field_18 = ptChild->ptNextChild;
		D2WinMainAddDeadChild(ptChild);
		return TRUE;
	}
	for (ptNext = ptPrevious->ptNextChild; ptNext; ptPrevious = ptNext, ptNext = ptNext->ptNextChild)
	{
		if (ptNext == ptChild)
		{
			ptPrevious->ptNextChild = ptNext->ptNextChild;
			D2WinMainAddDeadChild(ptChild);
			return TRUE;
		}
	}
	return TRUE;
}

void * __stdcall D2WinCreateChild(D2WIN_STRUCT *ptWindow)
{
	HCELFILE hCelFile;

	if (ptWindow->phCelFile)
		hCelFile = *ptWindow->phCelFile;
	else
		hCelFile = NULL;
	switch (ptWindow->eType)
	{
	case D2WIN_TEXTBOX:
		return D2WinTextBoxCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight, ptWindow->field_14, ptWindow->field_18, hCelFile, (PFNWINMSG)ptWindow->dwCallback, ptWindow->dwFlags, (D2WINFONTDESC *)ptWindow->field_28, (D2WINTEXTBOXBAR *)ptWindow->field_24);
	case D2WIN_EDITBOX:
		return D2WinEditBoxCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight, ptWindow->field_14, ptWindow->field_18, hCelFile, (PFNEDITRETURN)ptWindow->field_24, (PFNWINMSG)ptWindow->dwCallback, ptWindow->dwFlags, (D2WINFONTDESC *)ptWindow->field_28);
	case D2WIN_IMAGE:
		return D2WinImageCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight, hCelFile, (PFNWINMSG)ptWindow->dwCallback, (D2WINHOTSPOT *)ptWindow->field_24, (PFNWINMSG)ptWindow->field_28);
	case D2WIN_ANIMIMAGE:
		return D2WinAnimImageCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight, hCelFile, ptWindow->field_14, (PFNWINMSG)ptWindow->dwCallback, (D2WINANIMSTATE *)ptWindow->field_24, ptWindow->field_18, (PFNWINMSG)ptWindow->field_28);
	case D2WIN_SCROLLBAR:
		return D2WinScrollbarCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight, hCelFile, (PFNWINMSG)ptWindow->dwCallback);
	case D2WIN_BUTTON:
		return D2WinButtonCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight, hCelFile, (PFNWINMSG)ptWindow->dwCallback, ptWindow->field_14, ptWindow->field_24, ptWindow->dwFlags, ptWindow->field_18, (PFNWINMSG)ptWindow->field_28);
	case D2WIN_LIST:
		return D2WinListCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight, (D2WINLISTENTRY *)ptWindow->field_24, (D2WINFONTDESC *)ptWindow->field_28);
	case D2WIN_TIMER:
		return TimerCreate(ptWindow->nX, (PFNWINMSG)ptWindow->dwCallback);
	case D2WIN_SMACK:
		return D2WinSmackCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight, (PFNWINMSG)ptWindow->dwCallback);
	case D2WIN_PROGRESSBAR:
		return D2WinProgressBarCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight);
	case D2WIN_ACCOUNTLIST:
		return D2WinAccountListCreate(ptWindow->nX, ptWindow->nY, ptWindow->dwWidth, ptWindow->dwHeight, ptWindow->dwFlags, (D2WINFONTDESC *)ptWindow->field_28);
	default:
		return NULL;
	}
}

DWORD __stdcall D2WinDestroyChild(void **pptChild)
{
	D2WINCONTROL *ptChild;
	DWORD dwResult;

	if (!pptChild)
		return 0;
	ptChild = (D2WINCONTROL *)*pptChild;
	if (!ptChild)
		return 0;
	switch (ptChild->eType)
	{
	case D2WIN_TEXTBOX:
		dwResult = D2WinTextBoxDestroy(ptChild);
		break;
	case D2WIN_EDITBOX:
		dwResult = D2WinEditBoxDestroy(ptChild);
		break;
	case D2WIN_IMAGE:
		dwResult = D2WinImageDestroy(ptChild);
		break;
	case D2WIN_ANIMIMAGE:
		dwResult = D2WinAnimImageDestroy(ptChild);
		break;
	case D2WIN_SCROLLBAR:
		dwResult = D2WinScrollbarDestroy(ptChild);
		break;
	case D2WIN_BUTTON:
		dwResult = D2WinButtonDestroy(ptChild);
		break;
	case D2WIN_LIST:
		dwResult = D2WinListDestroy(ptChild);
		break;
	case D2WIN_TIMER:
		dwResult = D2WinTimerDestroy(ptChild);
		break;
	case D2WIN_SMACK:
		dwResult = D2WinSmackDestroy(ptChild);
		break;
	case D2WIN_PROGRESSBAR:
		dwResult = D2WinProgressBarDestroy(ptChild);
		break;
	case D2WIN_ACCOUNTLIST:
		dwResult = D2WinAccountListDestroy(ptChild);
		break;
	default:
		dwResult = 0;
		break;
	}
	*pptChild = NULL;
	return dwResult;
}

void __fastcall D2WinChildSetEnabled(void *hChild, BOOL fEnabled)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

	if (!ptChild)
		return;
	if (fEnabled)
		ptChild->dwFlags |= gdwBitMasks[0];
	else
		ptChild->dwFlags &= gdwInvBitMasks[0];
}

DWORD __fastcall D2WinChildGetEnabled(void *hChild)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

#line 736
	D2ASSERT(ptChild != NULL);
	return ptChild->dwFlags & gdwBitMasks[0];
}

void __fastcall D2WinChildSetVisible(void *hChild, BOOL fVisible)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

#line 749
	D2ASSERT(ptChild != NULL);
	if (fVisible)
		ptChild->dwFlags |= gdwBitMasks[2];
	else
		ptChild->dwFlags &= gdwInvBitMasks[2];
}

DWORD __fastcall D2WinChildGetVisible(void *hChild)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

#line 763
	D2ASSERT(ptChild != NULL);
	return gdwBitMasks[2] & ptChild->dwFlags;
}

BOOL __stdcall D2WinMouseInRect(const RECT *ptRect)
{
	return PtInRect(ptRect, sgtWindowData.tMouse);
}

BOOL __fastcall D2WinMainIsControlDown(void)
{
	return sgtWindowData.field_40;
}

extern void D2WinMainReadMouse(_PARAMS *ptMsg, int *pnX, int *pnY);
void D2WinMainReadMouse(_PARAMS *ptMsg, int *pnX, int *pnY)
{
	int nX, nY;
	int nWidth, nHeight;
	BOOL fMoved;

	nX = (WORD)ptMsg->dwLParam;
	nY = ptMsg->dwLParam >> 16;
	D2GfxWindowGetScreenSize(&nWidth, &nHeight);
	nWidth--;
	nHeight--;
	if (D2GfxTestDisplayTypeGlideOrUp())
	{
		fMoved = FALSE;
		if (nX > nWidth)
		{
			nX = nWidth;
			fMoved = TRUE;
		}
		if (nY > nHeight)
		{
			nY = nHeight;
			fMoved = TRUE;
		}
		if (fMoved)
			SetCursorPos(nX, nY);
	}
	*pnX = nX;
	*pnY = nY;
}

static void __stdcall D2WinMainOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;

	D2WinMainReadMouse(ptMsg, &nX, &nY);
	sgtWindowData.tMouse.y = nY;
	sgtWindowData.tMouse.x = nX;
}

void __fastcall D2WinMainDrawCursor(void)
{
	D2CELCONTEXT tCelContext;
	int nX, nY;

	if (sghCursor && sgfCursor)
	{
		nX = sgtWindowData.tMouse.x;
		nY = sgtWindowData.tMouse.y;
		sgnCursorDrawnX = nX;
		sgnCursorDrawnY = nY;
		if (nX <= 0)
			nX = 0;
		if (nY <= 0)
			nY = 0;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.dwDirection = 0;
		tCelContext.hCelFile = sghCursor;
		tCelContext.dwFrame = sgdwCursorCel;
		D2GfxScaleDrawCel(&tCelContext, nX, nY - 1, -1, 5, 0);
	}
}

void __fastcall D2WinMainDrawUnits(void)
{
	D2COMPOSITEUNIT *ptUnit;

	for (ptUnit = D2CompGetFirst(); ptUnit; ptUnit = D2CompGetNext(ptUnit))
		D2CompUnitDrawUnder(ptUnit);
	for (ptUnit = D2CompGetFirst(); ptUnit; ptUnit = D2CompGetNext(ptUnit))
		D2CompUnitDraw(ptUnit, (DWORD)-1);
	for (ptUnit = D2CompGetFirst(); ptUnit; ptUnit = D2CompGetNext(ptUnit))
	{
		D2CompUnitDrawName(ptUnit);
		D2CompUnitDrawInfo(ptUnit);
	}
}

void __fastcall D2WinMainDraw(void)
{
	D2WINCONTROL *ptChild;
	int nWidth;
	int nHeight;
	int nX, nY;

	if (D2GfxWindowUpdateMinimized())
		return;
	for (ptChild = sgtWindowData.field_18; ptChild; ptChild = ptChild->ptNextChild)
	{
		if (ptChild->pfnUpdate)
			ptChild->pfnUpdate(ptChild);
	}
	if (sgtWindowData.field_34)
		return;
	D2GfxWindowGetScreenSize(&nWidth, &nHeight);
	if (D2GfxBeginFrame(FALSE, 0, 0, 0))
	{
		D2GfxScaleClearBackBuffer(0);
		if (sgtWindowData.field_0c)
		{
			D2CELCONTEXT tCelContext;

			memset(&tCelContext, 0, sizeof(tCelContext));
			tCelContext.hCelFile = sgtWindowData.field_0c;
			tCelContext.dwDirection = 0;
			tCelContext.dwFrame = 0;
			for (nY = 256; nY < 768; nY += 256)
			{
				for (nX = 0; nX < 1024; nX += 256)
				{
					D2GfxScaleDrawCel(&tCelContext, nX, nY, -1, 5, 0);
					tCelContext.dwFrame++;
				}
			}
			for (nX = 0; nX < 1024; nX += 256)
			{
				D2GfxScaleDrawCel(&tCelContext, nX, nHeight - 1, -1, 5, 0);
				tCelContext.dwFrame++;
			}
		}
		for (ptChild = sgtWindowData.field_18; ptChild; ptChild = ptChild->ptNextChild)
		{
			if (ptChild->pfnDraw && !(ptChild->dwFlags & gdwBitMasks[3]))
				ptChild->pfnDraw(ptChild);
		}
		D2WinMainDrawUnits();
		if (sgtWindowData.fDarken)
			D2GfxScaleFillSpanSelect(0, 0, nWidth, nHeight, 0, 127);
		for (ptChild = sgtWindowData.field_18; ptChild; ptChild = ptChild->ptNextChild)
		{
			if (ptChild->pfnDraw && (ptChild->dwFlags & gdwBitMasks[3]))
				ptChild->pfnDraw(ptChild);
		}
		D2WinMainDrawCursor();
		D2GfxEndFrameAndPresent();
	}
	D2WinMainFreeDeadChildren();
}

LRESULT __stdcall D2WinMainWindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	BOOL fUseResult;
	LRESULT lResult;

	if (!sgtWindowData.field_38)
		return 0;
	if (sgtWindowData.field_34)
		return sgtWindowData.field_34(hWnd, uMsg, wParam, lParam);
	fUseResult = FALSE;
	lResult = 0;
	if (uMsg == WM_CLOSE)
	{
		sgfQuitPosted = TRUE;
		PostQuitMessage(0);
		return 0;
	}
	if (SMsgDispatchMessage(hWnd, uMsg, wParam, lParam, &fUseResult, &lResult) && fUseResult)
		return lResult;
	return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

extern BOOL D2WinMainTakesInput(D2WINCONTROL *ptChild);
BOOL D2WinMainTakesInput(D2WINCONTROL *ptChild)
{
	D2WINCONTROL *ptOther;

	if (!sgtWindowData.field_30)
		return TRUE;
	for (ptOther = sgtWindowData.field_30; ptOther; ptOther = ptOther->ptNextChild)
	{
		if (ptOther == ptChild)
			return TRUE;
	}
	return FALSE;
}

static void __stdcall D2WinMainOnChar(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;
	BOOL fHandled;
	DWORD dwKey;

	dwKey = ptMsg->dwWParam;
	if (sgtWindowData.field_28 && D2WinMainTakesInput(sgtWindowData.field_28) && D2WinEditBoxOnChar((D2WINEDITBOX *)sgtWindowData.field_28, dwKey))
	{
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (sgtWindowData.field_30)
		ptChild = sgtWindowData.field_30;
	else
		ptChild = sgtWindowData.field_18;
	for (; ptChild; ptChild = ptChild->ptNextChild)
	{
		if (ptChild->pfnChar)
		{
			ptMsg->window = ptChild;
			sgtWindowData.deadChildrenLocked++;
			fHandled = ptChild->pfnChar(ptMsg);
			sgtWindowData.deadChildrenLocked--;
			if (fHandled)
				break;
		}
	}
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall D2WinMainOnKeyDown(_PARAMS *ptMsg);

static void __stdcall D2WinMainOnEscape(_PARAMS *ptMsg)
{
	if (sgtWindowData.field_2c && D2WinMainTakesInput(sgtWindowData.field_2c))
	{
		ptMsg->window = sgtWindowData.field_2c;
		D2WinButtonClick(ptMsg);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	D2WinMainOnKeyDown(ptMsg);
}

static void __stdcall D2WinMainOnKeyDown(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;
	BOOL fHandled;
	DWORD dwKey;

	dwKey = ptMsg->dwWParam;
	if (sgtWindowData.field_28 && D2WinMainTakesInput(sgtWindowData.field_28) && D2WinEditBoxOnKeyDown((D2WINEDITBOX *)sgtWindowData.field_28, dwKey))
	{
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (sgtWindowData.field_30)
		ptChild = sgtWindowData.field_30;
	else
		ptChild = sgtWindowData.field_18;
	for (; ptChild; ptChild = ptChild->ptNextChild)
	{
		if (ptChild->pfnKey != NULL)
		{
			ptMsg->window = ptChild;
			sgtWindowData.deadChildrenLocked++;
			fHandled = ptChild->pfnKey(ptMsg);
			sgtWindowData.deadChildrenLocked--;
			if (fHandled)
				break;
		}
	}
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall D2WinMainOnControlDown(_PARAMS *ptMsg)
{
	sgtWindowData.field_40 = TRUE;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall D2WinMainOnControlUp(_PARAMS *ptMsg)
{
	sgtWindowData.field_40 = FALSE;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall D2WinMainOnSysCommand(_PARAMS *ptMsg)
{
	WORD wCommand;

	wCommand = (WORD)ptMsg->dwWParam & 65520;
	if (wCommand == SC_TASKLIST || wCommand == SC_KEYMENU || (wCommand == SC_MOVE && D2GfxWindowTestFullScreen()))
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
	}
}

static void __stdcall D2WinMainOnActivateApp(_PARAMS *ptMsg)
{
	if (ptMsg->dwWParam)
	{
		if (!ErrorManagerIsInError())
		{
			D2GfxWindowRequestMinimize(0);
			D2WinPaletteRefresh(TRUE);
		}
	}
	else
		D2GfxWindowRequestMinimize(1);
	if (D2GfxWindowIsCutscenePlaying())
		D2GfxWindowUpdateMinimized();
	ptMsg->dwHandled = 0;
}

static __inline void sScreenshotWrite(BYTE *pbPixels, int nWidth, int nHeight)
{
	D2WINJPEG tJpeg;
	char szName[256];
	HANDLE hFile;

	while (1)
	{
		sprintf(szName, "Screenshot%03d.jpg", sgnScreenshot);
		sgnScreenshot++;
		hFile = SafesockCreateFile(szName, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
		if (hFile == INVALID_HANDLE_VALUE)
			break;
		SafesockCloseHandle(hFile);
	}
	memset(&tJpeg, 0, sizeof(tJpeg));
	ijlInit(&tJpeg);
	tJpeg.nRowPadding = ((nWidth * 3 + 3) & ~3) - nWidth * 3;
	tJpeg.nImageWidth = nWidth;
	tJpeg.nImageHeight = nHeight;
	tJpeg.pbImage = pbPixels;
	tJpeg.field_18 = 1;
	tJpeg.pszFileName = szName;
	tJpeg.field_2c = nWidth;
	tJpeg.field_30 = nHeight;
	tJpeg.field_50 = 100;
	ijlWrite(&tJpeg, 8);
	ijlFree(&tJpeg);
}

void __fastcall D2WinScreenshot(void)
{
	DWORD dwNow;
	int nWidth, nHeight;
	BYTE *pbPixels;

	dwNow = GetTickCount();
	if (dwNow - sgdwLastScreenshot < 1000)
		return;
	nWidth = 0;
	nHeight = 0;
	D2GfxWindowGetScreenSize(&nWidth, &nHeight);
#line 1637
	pbPixels = (BYTE *)D2ALLOC2(nHeight * nWidth * 3);
	if (D2GfxReadScreenRgb(pbPixels))
		sScreenshotWrite(pbPixels, nWidth, nHeight);
	sgdwLastScreenshot = dwNow;
#line 1655
	D2FREE2(pbPixels);
}

static void __stdcall D2WinMainOnPrintScreen(_PARAMS *ptMsg)
{
	D2WinScreenshot();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
}

static void __stdcall D2WinMainOnKeyM(_PARAMS *ptMsg)
{
	if (sgtWindowData.field_40 && D2SoundFastIsActive())
	{
		if (D2SoundGetOptionsMusic())
		{
			D2SoundSmpMusicFade();
			D2SoundSetOptionsMusic(0);
		}
		else
		{
			D2SoundSmpMusicSetState(1);
			D2SoundSetOptionsMusic(1);
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
	}
}

BOOL D2WinMainChildHasPoint(D2WINCONTROL *ptChild, int nX, int nY)
{
	int nLeft = ptChild->nX;
	int nBottom = ptChild->nY;

	return nX >= nLeft && nY >= nBottom - ptChild->nHeight && nX < ptChild->nWidth + nLeft && nY < nBottom;
}

static void __stdcall D2WinMainOnMouseButton(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;
	int nX, nY;
	BOOL fHandled;

	D2WinMainReadMouse(ptMsg, &nX, &nY);
	sgtWindowData.tMouse.x = nX;
	sgtWindowData.tMouse.y = nY;
	if (PopupIsOpen())
	{
		fHandled = PopupOnClick(ptMsg);
		D2WinPopupDestroy();
		if (fHandled)
			return;
	}
	if (sgtWindowData.field_30)
		ptChild = sgtWindowData.field_30;
	else
		ptChild = sgtWindowData.field_18;
	switch (ptMsg->dwMessage)
	{
	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
		sgtWindowData.field_3c = TRUE;
		for (; ptChild; ptChild = ptChild->ptNextChild)
		{
			nY = sgtWindowData.tMouse.y;
			nX = sgtWindowData.tMouse.x;
			if (ptChild->pfnHitTest ? ptChild->pfnHitTest(ptChild) : D2WinMainChildHasPoint(ptChild, nX, nY))
			{
				ptMsg->window = ptChild;
				if (ptChild->pfnMouseDown)
				{
					sgtWindowData.deadChildrenLocked++;
					fHandled = ptChild->pfnMouseDown(ptMsg);
					sgtWindowData.deadChildrenLocked--;
					if (fHandled)
						break;
				}
			}
		}
		break;
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:
		sgtWindowData.field_3c = FALSE;
		for (; ptChild; ptChild = ptChild->ptNextChild)
		{
			ptMsg->window = ptChild;
			if (ptChild->pfnMouseUp)
			{
				sgtWindowData.deadChildrenLocked++;
				ptChild->pfnMouseUp(ptMsg);
				sgtWindowData.deadChildrenLocked--;
			}
		}
		break;
	default:
		break;
	}
	SMsgBreakHandlerChain(ptMsg);
}

static inline void D2WinMainGetDistance(D2WINCONTROL *ptChild, int nX, int nY, int *pnDY, int *pnDX)
{
	if (nX < ptChild->nX)
		*pnDX = nX - ptChild->nX;
	else if (nX > ptChild->nWidth + ptChild->nX)
		*pnDX = nX - ptChild->nWidth - ptChild->nX;
	else
		*pnDX = 0;
	if (nY < ptChild->nY - ptChild->nHeight)
		*pnDY = ptChild->nHeight - ptChild->nY + nY;
	else if (nY > ptChild->nY)
		*pnDY = nY - ptChild->nY;
	else
		*pnDY = 0;
}

int __fastcall D2WinMainDistSquare(int nDX, int nDY)
{
	return nDX * nDX + nDY * nDY;
}

static inline D2WINCONTROL *D2WinMainPickScrollbar(D2WINCONTROL *ptBest, D2WINCONTROL *ptChild)
{
	int nX, nY;
	int nBestDX, nBestDY, nDX, nDY;
	BOOL fBestIn, fIn;

	if (!ptBest)
		return ptChild;
	if (!ptChild)
		return ptBest;
	nX = sgtWindowData.tMouse.x;
	nY = sgtWindowData.tMouse.y;
	D2WinMainGetDistance(ptBest, nX, nY, &nBestDY, &nBestDX);
	D2WinMainGetDistance(ptChild, nX, nY, &nDY, &nDX);
	fBestIn = !nBestDY && nBestDX <= 0;
	fIn = !nDY && nDX <= 0;
	if (fBestIn)
	{
		if (fIn && nBestDX <= nDX)
			return ptChild;
		return ptBest;
	}
	if (fIn)
		return ptChild;
	if (D2WinMainDistSquare(nBestDX, nBestDY) >= D2WinMainDistSquare(nDX, nDY))
		return ptChild;
	return ptBest;
}

static void __stdcall D2WinMainOnMouseWheel(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptFirst;
	D2WINCONTROL *ptChild;
	D2WINCONTROL *ptBest;
	int nDelta;
	int nX, nY;

	nDelta = (short)(ptMsg->dwWParam >> 16) / WHEEL_DELTA;
	D2WinMainReadMouse(ptMsg, &nX, &nY);
	sgtWindowData.tMouse.x = nX;
	sgtWindowData.tMouse.y = nY;
	if (PopupIsOpen())
		return;
	ptBest = NULL;
	ptFirst = sgtWindowData.field_30 ? sgtWindowData.field_30 : sgtWindowData.field_18;
	for (ptChild = ptFirst; ptChild; ptChild = ptChild->ptNextChild)
	{
		if (ptChild->eType == D2WIN_SCROLLBAR && (ptChild->dwFlags & gdwBitMasks[2]) && (ptChild->dwFlags & gdwBitMasks[0]) && D2WinScrollbarGetMaxValue((D2WINSCROLLBAR *)ptChild) > 0)
			ptBest = D2WinMainPickScrollbar(ptBest, ptChild);
	}
	if (!ptBest || !D2WinScrollbarOnWheel(ptMsg, (D2WINSCROLLBAR *)ptBest, nDelta))
	{
		for (ptChild = ptFirst; ptChild; ptChild = ptChild->ptNextChild)
		{
			if (ptChild->eType == D2WIN_BUTTON && D2WinButtonOnWheel((D2WINBUTTON *)ptChild, nDelta))
				break;
		}
	}
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall D2WinShowCursor(BOOL fShow)
{
	sgfCursor = fShow;
}

void __stdcall D2WinChildSetOnTop(void *hChild, BOOL fOnTop)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

	if (fOnTop)
		ptChild->dwFlags |= gdwBitMasks[3];
	else
		ptChild->dwFlags &= gdwInvBitMasks[3];
}

void __stdcall D2WinSetEscapeButton(void *hChild)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

	sgtWindowData.field_2c = ptChild;
}

BOOL __fastcall D2WinIsMouseDown(void)
{
	return sgtWindowData.field_3c;
}

BOOL __stdcall D2WinSetInputChild(void *hChild, BOOL fDarken)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

	sgtWindowData.field_30 = ptChild;
	sgtWindowData.fDarken = fDarken;
	return TRUE;
}

int __stdcall D2WinChildGetType(void *hChild)
{
	D2WINCONTROL *ptChild = (D2WINCONTROL *)hChild;

	if (!ptChild)
		return 0;
	return ptChild->eType;
}

D2WINCONTROL * __fastcall D2WinMainGetInputChild(void)
{
	return sgtWindowData.field_30;
}
