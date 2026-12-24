#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\dialog.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#ifndef WM_MOUSEWHEEL
#define WM_MOUSEWHEEL 522
#endif

static int sgnDialog1013cf18 = 0;
static int sgnDialog1013cf1c = 0;
static DIALOG *sgptDialogs = 0;
static BOOL sgfDialog1013cf24 = 0;
static int sgnDialogs = 0;

static void __stdcall UIDialogOnSpaceKey(_PARAMS *ptMsg);
static void __stdcall UIDialogOnButtonUp(_PARAMS *ptMsg);
static void __stdcall UIDialogOnButtonDown(_PARAMS *ptMsg);
static void __stdcall UIDialogOnUpKey(_PARAMS *ptMsg);
static void __stdcall UIDialogOnDownKey(_PARAMS *ptMsg);
static void __stdcall UIDialogOnRightKey(_PARAMS *ptMsg);
static void __stdcall UIDialogOnLeftKey(_PARAMS *ptMsg);
static void __stdcall UIDialogOnEnterKey(_PARAMS *ptMsg);
static void __stdcall UIDialogOnEscapeKey(_PARAMS *ptMsg);
static void __stdcall UIDialogOnChar(_PARAMS *ptMsg);
static void __stdcall UIDialogOnMouseMove(_PARAMS *ptMsg);
static void __stdcall UIDialogOnMouseWheel(_PARAMS *ptMsg);

static CLIENTMSGHANDLER sgatDialogHandlers[14] =
	{
		{3, VK_ESCAPE, UIDialogOnSpaceKey},
		{3, VK_ESCAPE, UIDialogOnSpaceKey},
		{0, WM_LBUTTONUP, UIDialogOnButtonUp},
		{0, WM_LBUTTONDOWN, UIDialogOnButtonDown},
		{0, WM_RBUTTONUP, UIDialogOnButtonUp},
		{0, WM_RBUTTONDOWN, UIDialogOnButtonDown},
		{3, VK_UP, UIDialogOnUpKey},
		{3, VK_DOWN, UIDialogOnDownKey},
		{3, VK_RIGHT, UIDialogOnRightKey},
		{3, VK_LEFT, UIDialogOnLeftKey},
		{3, VK_RETURN, UIDialogOnEnterKey},
		{3, VK_ESCAPE, UIDialogOnEscapeKey},
		{0, WM_CHAR, UIDialogOnChar},
		{0, WM_MOUSEMOVE, UIDialogOnMouseMove},
};

static CLIENTMSGHANDLER sgatDialogWheel[1] =
	{
		{0, WM_MOUSEWHEEL, UIDialogOnMouseWheel},
};

static char sgszDialogBackground[] = "dialogbackground";
static const char *sgapszDialog100fa318[1] = {sgszDialogBackground};

static int __fastcall UIDialogFindLineAt(DIALOG *pDialog, _PARAMS *ptMsg);
static void __stdcall UIDialogOnEscapeKey(_PARAMS *ptMsg);
static void __stdcall UIDialogOnEnterKey(_PARAMS *ptMsg);
void __fastcall UIDialogSetHighlightLine(DIALOG *pDialog, int index);
void __fastcall UIDialogSetBoxFromLines(DIALOG *pDialog);

#define DIALOG_STEP(pDialog, nLine, nStep)     \
	do                                         \
	{                                          \
		(nLine) += (nStep);                    \
		if ((nLine) >= (pDialog)->NumLines)    \
			(nLine) = 0;                       \
		else if ((nLine) < 0)                  \
			(nLine) = (pDialog)->NumLines - 1; \
	} while (!(pDialog)->Line[nLine].bSelectable)

#define DIALOG_CLEAR(p)                                                               \
	{                                                                                 \
		int iClear_;                                                                  \
		for (iClear_ = 0; iClear_ < (int)(sizeof(DIALOG) / sizeof(DWORD)); iClear_++) \
			((DWORD *)(p))[iClear_] = 0;                                              \
	}

void __fastcall UIDialogGetBox(DIALOG *pDialog, RECT *ptRect)
{
	if (pDialog && ptRect)
	{
		ptRect->top = pDialog->nTop;
		ptRect->left = pDialog->nLeft;
		ptRect->bottom = pDialog->nHeight + pDialog->nTop;
		ptRect->right = pDialog->nWidth + pDialog->nLeft;
	}
}

static void __stdcall UIDialogOnMouseMove(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	DIALOGWIDGET *ptNode;
	DWORD dwNow;
	int nOld, nLine;

	pDialog = sgptDialogs;
	dwNow = GetTickCount();
	if (pDialog->dwTick + 80 > dwNow)
		return;
	for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
	{
		if (ptNode->ptWidget && ptNode->ptWidget->OnMouseMove(ptMsg) == 1)
		{
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
#line 223
	D2ASSERT(pDialog != NULL);
	nOld = pDialog->nHighlightLine;
	nLine = UIDialogFindLineAt(pDialog, ptMsg);
	pDialog->nHighlightLine = nLine;
	pDialog->nPointerLine = nLine;
	if (nLine != nOld && nLine != -1)
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
}

static int __fastcall UIDialogFindLineAt(DIALOG *pDialog, _PARAMS *ptMsg)
{
	int nX, nY, nTop;
	int i;

	if (!pDialog)
		return -1;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	nTop = 0;
	for (i = 0; i < pDialog->NumLines; i++)
	{
		if (pDialog->Line[i].bSelectable == 1 && nX > pDialog->nLeft + 15 && nX < pDialog->nWidth + pDialog->nLeft - 15)
		{
			if (nY > pDialog->Line[i].nHeight + pDialog->nTop + nTop - 11 && nY < pDialog->Line[i].nHeight + pDialog->nTop + nTop + 4)
				return i;
		}
		nTop += pDialog->Line[i].nHeight;
	}
	return -1;
}

static void __stdcall UIDialogOnButtonUp(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	DIALOGWIDGET *ptNode;
	PFNUIWIDGET pfnAnswer;
	int nX, nY, nLine;
	BOOL fKeep;

	pDialog = sgptDialogs;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (UIGetState(21) && UIRestartTestPointOnMiniPanel(nX, nY))
	{
		if (pDialog && pDialog->dwButtonDown == 1)
			pDialog->dwButtonDown = 0;
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
#line 289
	D2ASSERT(pDialog != NULL);
	if (pDialog->dwButtonDown != 1)
	{
		for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
		{
			if (ptNode->ptWidget && ptNode->ptWidget->OnMouseUp(ptMsg) == 1)
				return;
		}
		return;
	}
	if (pDialog->dwTick + 80 > GetTickCount())
		return;
	nLine = UIDialogFindLineAt(pDialog, ptMsg);
	if (pDialog->nPointerLine == nLine && nLine >= 0 && nLine < pDialog->NumLines)
	{
		pfnAnswer = pDialog->Line[pDialog->nHighlightLine].pfnAnswer;
		fKeep = FALSE;
		if (pfnAnswer)
			fKeep = pfnAnswer();
		if (fKeep)
			return;
	}
	pDialog->dwButtonDown = 0;
}

static void __stdcall UIDialogOnButtonDown(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	DIALOGWIDGET *ptNode;
	int nOld, nLine, nX, nY;

	pDialog = sgptDialogs;
#line 345
	D2ASSERT(pDialog != NULL);
	if (pDialog->dwTick + 80 > GetTickCount())
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
	{
		if (ptNode->ptWidget && ptNode->ptWidget->OnMouseDown(ptMsg) == 1)
		{
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	nOld = pDialog->nHighlightLine;
	pDialog->dwButtonDown = 1;
	nLine = UIDialogFindLineAt(pDialog, ptMsg);
	pDialog->nHighlightLine = nLine;
	pDialog->nPointerLine = nLine;
	if (nLine != nOld && nLine != -1)
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	else
	{
		nX = (int)(WORD)ptMsg->dwLParam;
		nY = (int)(ptMsg->dwLParam >> 16);
		if (!(nX >= pDialog->nLeft - 4 && nX <= pDialog->nWidth + pDialog->nLeft + 4 && nY >= pDialog->nTop - 4 && nY <= pDialog->nHeight + pDialog->nTop + 4))
		{
			if (UIGetState(21) && UIRestartTestPointOnMiniPanel(nX, nY))
				return;
			if (pDialog->pfnOutside)
			{
				if (!pDialog->pfnOutside())
					return;
				if (UIGetState(6) && LevelUpTestStatsButton(ScrollGetSplit(), nX, nY))
				{
					ptMsg->dwHandled = 1;
					ptMsg->dwResult = 0;
					SMsgBreakHandlerChain(ptMsg);
				}
				if (UIGetState(7) && LevelUpTestSkillsButton(ScrollGetSplit(), nX, nY))
				{
					ptMsg->dwHandled = 1;
					ptMsg->dwResult = 0;
					SMsgBreakHandlerChain(ptMsg);
				}
				return;
			}
			if (pDialog->pfnCancel)
			{
				pDialog->pfnCancel();
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
#line 424
			D2ASSERT(0);
		}
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static inline void UIDialogCancel(void)
{
	DIALOG *pDialog;

	pDialog = sgptDialogs;
#line 448
	D2ASSERT(pDialog != NULL);
	if (pDialog->dwDrawCount >= 5 && pDialog->pfnCancel)
	{
		pDialog->pfnCancel();
		UISetOpenDelay();
	}
}

static void __stdcall UIDialogOnSpaceKey(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	BOOL fCancel;

	pDialog = sgptDialogs;
	if (!pDialog->dwTakeGameKeys && UIGetState(5))
		return;
	fCancel = pDialog->dwNoCancelKey == 0;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (fCancel)
		UIDialogCancel();
}

static void __stdcall UIDialogOnMouseWheel(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	DIALOGWIDGET *ptNode;
	WORD wTurn;
	int nTurn, nLine;

	wTurn = (WORD)(ptMsg->dwWParam >> 16);
	if (wTurn)
	{
		nTurn = (short)wTurn / 120;
		if (nTurn)
		{
			pDialog = sgptDialogs;
#line 503
			D2ASSERT(pDialog != NULL);
			for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
			{
				if (ptNode->ptWidget && ptNode->ptWidget->OnMouseWheel(ptMsg) == 1)
					return;
			}
			if (nTurn > 0)
			{
				if (pDialog->nSelectableLines > 1)
				{
					nLine = pDialog->nHighlightLine;
					DIALOG_STEP(pDialog, nLine, -1);
					SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
					pDialog->nHighlightLine = nLine;
				}
			}
			else if (pDialog->nSelectableLines > 1)
			{
				nLine = pDialog->nHighlightLine;
				DIALOG_STEP(pDialog, nLine, 1);
				SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
				pDialog->nHighlightLine = nLine;
			}
		}
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall UIDialogOnEscapeKey(_PARAMS *ptMsg)
{
	DIALOG *pDialog;

	pDialog = sgptDialogs;
	if (pDialog && pDialog->dwTick + 80 > GetTickCount())
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	UIDialogCancel();
}

static void __stdcall UIDialogOnRightKey(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	DIALOGWIDGET *ptNode;
	int nLine;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	pDialog = sgptDialogs;
#line 563
	D2ASSERT(pDialog != NULL);
	for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
	{
		if (ptNode->ptWidget && ptNode->ptWidget->OnArrowRight(ptMsg) == 1)
			return;
	}
	if (pDialog->nSelectableLines <= 1)
		return;
	nLine = pDialog->nHighlightLine;
	DIALOG_STEP(pDialog, nLine, -1);
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	pDialog->nHighlightLine = nLine;
}

static void __stdcall UIDialogOnLeftKey(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	DIALOGWIDGET *ptNode;
	int nLine;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	pDialog = sgptDialogs;
#line 595
	D2ASSERT(pDialog != NULL);
	for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
	{
		if (ptNode->ptWidget && ptNode->ptWidget->OnArrowLeft(ptMsg) == 1)
			return;
	}
	if (pDialog->nSelectableLines <= 1)
		return;
	nLine = pDialog->nHighlightLine;
	DIALOG_STEP(pDialog, nLine, 1);
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	pDialog->nHighlightLine = nLine;
}

static void __stdcall UIDialogOnUpKey(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	DIALOGWIDGET *ptNode;
	int nLine;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	pDialog = sgptDialogs;
#line 624
	D2ASSERT(pDialog != NULL);
	for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
	{
		if (ptNode->ptWidget && ptNode->ptWidget->OnArrowUp(ptMsg) == 1)
			return;
	}
	if (pDialog->nSelectableLines <= 1)
		return;
	nLine = pDialog->nHighlightLine;
	DIALOG_STEP(pDialog, nLine, -1);
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	pDialog->nHighlightLine = nLine;
}

static void __stdcall UIDialogOnDownKey(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	DIALOGWIDGET *ptNode;
	int nLine;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	pDialog = sgptDialogs;
#line 654
	D2ASSERT(pDialog != NULL);
	for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
	{
		if (ptNode->ptWidget && ptNode->ptWidget->OnArrowDown(ptMsg) == 1)
			return;
	}
	if (pDialog->nSelectableLines <= 1)
		return;
	nLine = pDialog->nHighlightLine;
	DIALOG_STEP(pDialog, nLine, 1);
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	pDialog->nHighlightLine = nLine;
}

static void __stdcall UIDialogOnEnterKey(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	PFNUIWIDGET pfnAnswer;
	int i;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	pDialog = sgptDialogs;
#line 710
	D2ASSERT(pDialog != NULL);
	if (pDialog->dwDrawCount < 5)
		return;
	if (!pDialog->dwTakeGameKeys)
	{
		if (UICmdTblHasKey(5, 1) && UICmdTblFindKey(5, 1) == 13)
			return;
		if (UICmdTblHasKey(5, 0) && UICmdTblFindKey(5, 0) == 13)
			return;
	}
	if (pDialog->nHighlightLine >= 0 && pDialog->nHighlightLine < pDialog->NumLines)
	{
		pfnAnswer = pDialog->Line[pDialog->nHighlightLine].pfnAnswer;
		if (pfnAnswer && pfnAnswer() == 1)
			UISetOpenDelay();
		return;
	}
	for (i = 0; i < pDialog->NumLines; i++)
	{
		if (pDialog->Line[i].bSelectable)
		{
			pDialog->nHighlightLine = i;
			return;
		}
	}
}

static void __stdcall UIDialogOnChar(_PARAMS *ptMsg)
{
	DIALOG *pDialog;
	DIALOGWIDGET *ptNode;
	DWORD dwKey;

	pDialog = sgptDialogs;
#line 748
	D2ASSERT(pDialog != NULL);
	for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
	{
		if (ptNode->ptWidget && ptNode->ptWidget->OnChar(ptMsg))
			return;
	}
	dwKey = ptMsg->dwWParam;
	if (!pDialog->dwTakeGameKeys)
	{
		if (UICmdTblHasKey(5, 1) && (DWORD)UICmdTblFindKey(5, 1) == dwKey)
			return;
		if (UICmdTblHasKey(5, 0) && (DWORD)UICmdTblFindKey(5, 0) == dwKey)
			return;
	}
	if (ptMsg->dwWParam == 13)
	{
		UIDialogOnEnterKey(ptMsg);
		return;
	}
	if (ptMsg->dwWParam == 27)
	{
		UIDialogOnEscapeKey(ptMsg);
		return;
	}
	if (pDialog->dwTakeChars == 1)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}

void __fastcall UIDialogInit(void)
{
	sgfDialog1013cf24 = 0;
}

void __fastcall UIDialogShutdown(void)
{
	DIALOG *pDialog, *pNext;

	if (sgfDialog1013cf24)
	{
		WndProcUnregister(D2GfxWindowGetHandle(), sgatDialogHandlers, 14);
		if (GameHasWheel())
			WndProcUnregister(D2GfxWindowGetHandle(), sgatDialogWheel, 1);
		sgnDialog1013cf18--;
	}
	for (pDialog = sgptDialogs; pDialog; pDialog = pNext)
	{
		pNext = pDialog->ptNext;
#line 820
		D2FREE2(pDialog);
	}
	sgptDialogs = NULL;
}

void __fastcall UIDialogAddWidget(DIALOG *pDialog, UIWIDGET *ptWidget, DWORD dwUnused3, DWORD dwUnused4)
{
	DIALOGWIDGET *ptNext;

#line 854
	D2ASSERT(pDialog != NULL);
	ptNext = pDialog->ptWidgets;
#line 858
	pDialog->ptWidgets = (DIALOGWIDGET *)D2ALLOC2(sizeof(DIALOGWIDGET));
	pDialog->ptWidgets->pNext = ptNext;
	pDialog->ptWidgets->ptWidget = ptWidget;
}

DIALOG *__fastcall UIDialogCreateWithBackground(int nX, int nY, PFNUIWIDGET pfnAnswer, DWORD dwOutside, int nMenu, DWORD dwTakeChars)
{
	D2CELCONTEXT tCelContext;
	char szPath[260];
	DIALOG *pDialog;
	D2CEL *hCel;
	WORD wKey;

	UIRegisterAutoMapHandlers(FALSE);
	UIInvSetMouseMoveActive(0);
	GameButtonsRelease();
	if (!pfnAnswer)
		return NULL;
	if (nMenu >= 1)
		return NULL;
	sgnDialogs++;
#line 919
	pDialog = (DIALOG *)D2ALLOC2(sizeof(DIALOG));
	DIALOG_CLEAR(pDialog);
	pDialog->ptNext = sgptDialogs;
	sgptDialogs = pDialog;
	DIALOG_CLEAR(pDialog);
	pDialog->nWidth = 0;
	pDialog->nHeight = 0;
	pDialog->NumLines = 0;
	pDialog->nSelectableLines = 0;
	pDialog->nHighlightLine = -1;
	pDialog->eHighlight = 2;
	pDialog->nLeft = 0;
	pDialog->nTop = 0;
	pDialog->ptWidgets = NULL;
	pDialog->pfnCancel = pfnAnswer;
	pDialog->pfnOutside = (PFNUIWIDGET)dwOutside;
	pDialog->bAutoSize = FALSE;
	pDialog->dwTopByUnselectable = 0;
	pDialog->dwTick = GetTickCount();
	pDialog->nPointerLine = -1;
	pDialog->dwButtonDown = 0;
	pDialog->dwTakeChars = dwTakeChars;
	pDialog->dwDrawCount = 0;
	pDialog->fHasBackground = TRUE;
	sprintf(szPath, "%s\\ui\\menu\\%s", "DATA\\GLOBAL", sgapszDialog100fa318[nMenu]);
	pDialog->hBackground = ArchiveLoadCel(szPath, 0);
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = pDialog->hBackground;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	hCel = D2CMPCelContextGetCel(&tCelContext);
#line 948
	D2ASSERT(hCel);
	pDialog->nWidth = (int)D2CMPCelGetWidth(hCel);
	pDialog->nHeight = (int)D2CMPCelGetHeight(hCel);
	pDialog->nAnchorY = nY;
	pDialog->nAnchorX = nX;
	pDialog->nLeft = nX;
	pDialog->nTop = nY;
	sgfDialog1013cf24 = TRUE;
	if (UICmdTblHasKey(38, 1))
	{
		wKey = UICmdTblFindKey(38, 1);
		if (wKey != 65535 && wKey <= 223)
			sgatDialogHandlers[0].dwId = wKey;
	}
	if (UICmdTblHasKey(38, 0))
	{
		wKey = UICmdTblFindKey(38, 0);
		if (wKey != 65535 && wKey <= 223)
			sgatDialogHandlers[1].dwId = wKey;
	}
	WndProcRegister(D2GfxWindowGetHandle(), sgatDialogHandlers, 14);
	if (GameHasWheel())
		WndProcRegister(D2GfxWindowGetHandle(), sgatDialogWheel, 1);
	sgnDialog1013cf18++;
	if (sgnDialogs != 1)
	{
#line 972
		D2ASSERT(0);
	}
	return pDialog;
}

DIALOG *__fastcall UIDialogCreateWithFrame(int nX, int nY, PFNUIWIDGET pfnAnswer, PFNUIWIDGET pfnOutside, DWORD dwTakeChars, DWORD dwTopByUnselectable, BOOL bAutoSize, int nWidth, int nHeight, DWORD dwNoCancelKey, DWORD dwTakeGameKeys)
{
	DIALOG *pDialog;
	WORD wKey;
	UIRegisterAutoMapHandlers(FALSE);
	UIInvSetMouseMoveActive(0);
	GameButtonsRelease();
	if (!pfnAnswer)
		return NULL;
	sgnDialogs++;
#line 1003
	pDialog = (DIALOG *)D2ALLOC2(sizeof(DIALOG));
	DIALOG_CLEAR(pDialog);
	pDialog->ptNext = sgptDialogs;
	sgptDialogs = pDialog;
	DIALOG_CLEAR(pDialog);
	pDialog->nAnchorX = nX;
	pDialog->nLeft = nX;
	pDialog->pfnCancel = pfnAnswer;
	pDialog->pfnOutside = pfnOutside;
	pDialog->bAutoSize = bAutoSize;
	pDialog->nHeight = 0;
	pDialog->NumLines = 0;
	pDialog->nSelectableLines = 0;
	pDialog->nHighlightLine = -1;
	pDialog->eHighlight = 2;
	pDialog->ptWidgets = NULL;
	pDialog->nAnchorY = nY;
	pDialog->nTop = nY;
	pDialog->dwTopByUnselectable = dwTopByUnselectable;
	pDialog->dwNoCancelKey = dwNoCancelKey;
	pDialog->nWidth = nWidth;
	pDialog->dwTick = GetTickCount();
	pDialog->dwButtonDown = 0;
	pDialog->dwDrawCount = 0;
	pDialog->fHasBackground = FALSE;
	pDialog->hBackground = NULL;
	pDialog->nHeight = nHeight;
	pDialog->dwTakeChars = dwTakeChars;
	pDialog->nPointerLine = -1;
	pDialog->dwTakeGameKeys = dwTakeGameKeys;
	sgfDialog1013cf24 = TRUE;
	if (UICmdTblHasKey(38, 1))
	{
		wKey = UICmdTblFindKey(38, 1);
		if (wKey != 65535 && wKey <= 223)
			sgatDialogHandlers[0].dwId = wKey;
	}
	if (UICmdTblHasKey(38, 0))
	{
		wKey = UICmdTblFindKey(38, 0);
		if (wKey != 65535 && wKey <= 223)
			sgatDialogHandlers[1].dwId = wKey;
	}
	WndProcRegister(D2GfxWindowGetHandle(), sgatDialogHandlers, 14);
	if (GameHasWheel())
		WndProcRegister(D2GfxWindowGetHandle(), sgatDialogWheel, 1);
	sgnDialog1013cf18++;
	if (sgnDialogs != 1)
	{
#line 1038
		D2ASSERT(0);
	}
	return pDialog;
}

void __fastcall UIDialogDestroy(DIALOG *hDialog)
{
	DIALOG *pDialog, *pNext;
	DIALOGWIDGET *ptNode, *ptNext;

	sgnDialogs--;
	if (sgnDialogs == 0)
	{
		UIRegisterAutoMapHandlers(TRUE);
		WndProcUnregister(D2GfxWindowGetHandle(), sgatDialogHandlers, 14);
		if (GameHasWheel())
			WndProcUnregister(D2GfxWindowGetHandle(), sgatDialogWheel, 1);
		UIInvSetMouseMoveActive(1);
		SelectSetNoSelectRect(NULL);
		pDialog = sgptDialogs;
		sgfDialog1013cf24 = FALSE;
		for (ptNode = pDialog->ptWidgets; ptNode; ptNode = ptNext)
		{
			ptNext = ptNode->pNext;
#line 1070
			D2FREE2(ptNode);
		}
		if (pDialog->fHasBackground && pDialog->hBackground)
			ArchiveFreeCel(pDialog->hBackground);
		pNext = pDialog->ptNext;
#line 1081
		D2FREE2(pDialog);
		sgptDialogs = pNext;
		return;
	}
#line 1087
	D2ASSERT(0);
}

DWORD __fastcall UIDialogDraw(DIALOG *pDialog)
{
	D2CELCONTEXT tCelContext;
	RECT tRect;
	DIALOGWIDGET *ptNode;
	DIALOGLINE *pLine;
	DWORD dwFont, dwColor;
	int nTop, nX, nY;
	int i;
	DIALOG *ptDialog;

#line 1175
	D2ASSERT(pDialog != NULL);
	ptDialog = pDialog;
	memset(&tCelContext, 0, (18) * sizeof(DWORD));
	tCelContext.dwDirection = 0;
	ptDialog->dwDrawCount++;
	tRect.top = ptDialog->nTop;
	tRect.left = ptDialog->nLeft;
	tRect.right = ptDialog->nWidth + ptDialog->nLeft - 1;
	tRect.bottom = ptDialog->nHeight + ptDialog->nTop - 1;
	if (ptDialog->fHasBackground)
	{
		if (ptDialog->hBackground)
		{
			tCelContext.hCelFile = ptDialog->hBackground;
			tCelContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tCelContext, ptDialog->nLeft, ptDialog->nHeight + ptDialog->nTop, -1, 5, 0);
		}
	}
	else
	{
		GfxDrawRect(tRect.left, tRect.top, tRect.right - tRect.left + 1, tRect.bottom - tRect.top + 1, 0, 1);
		UIDrawBoxFrame(&tRect);
	}
	for (ptNode = ptDialog->ptWidgets; ptNode; ptNode = ptNode->pNext)
	{
		if (ptNode->ptWidget)
			ptNode->ptWidget->Draw();
	}
	dwFont = D2WinFontSet(1);
	nTop = 0;
	for (i = 0; i < ptDialog->NumLines; i++)
	{
		pLine = &ptDialog->Line[i];
		dwColor = pLine->dwColor;
		D2WinFontSet(pLine->dwFont);
		nX = pLine->nX + ptDialog->nLeft;
		nY = pLine->nHeight + nTop + ptDialog->nTop;
		if (ptDialog->nHighlightLine == i)
		{
			if (ptDialog->eHighlight == DIALOG_HIGHLIGHT_COLOR)
				dwColor = FONTCOLOR_BLUE;
			if (ptDialog->eHighlight == 2)
			{
				tCelContext.hCelFile = UIGetFocusFile();
				tCelContext.dwFrame = (DWORD)(sgnDialog1013cf1c % 7);
				D2GfxScaleDrawCel(&tCelContext, nX - 24, nY + 4, -1, 5, 0);
				D2GfxScaleDrawCel(&tCelContext, pLine->nWidth + nX + 2, nY + 4, -1, 5, 0);
				sgnDialog1013cf1c++;
			}
		}
		D2WinFontDrawText(pLine->wszText, nX, nY, dwColor, 0);
		nTop += pLine->nHeight;
	}
	return D2WinFontSet(dwFont);
}

void __fastcall UIDialogSetHighlightLine(DIALOG *pDialog, int index)
{
	int idx, nTop;

#line 1264
	D2ASSERT(pDialog != NULL);
#line 1270
	D2ASSERT(index < pDialog->NumLines);
	if (index == -1)
	{
		pDialog->nHighlightLine = index;
		return;
	}
	for (idx = 0; idx < pDialog->NumLines; idx++)
	{
		if (index == idx)
		{
			if (pDialog->Line[idx].bSelectable)
			{
				pDialog->nHighlightLine = index;
				nTop = 0;
				for (idx = 0; idx < index; idx++)
					nTop += pDialog->Line[idx].nHeight;
				return;
			}
#line 1304
			D2ASSERT(pDialog->Line[idx].bSelectable);
		}
	}
#line 1308
	D2ASSERT(0);
}

void __fastcall UIDialogSetHighlightMode(DIALOG *pDialog, DWORD dwHighlight)
{
#line 1319
	D2ASSERT(pDialog != NULL);
	pDialog->eHighlight = dwHighlight;
}

static void UIDialogCentreLine(DIALOG *pDialog, int nLine)
{
	DWORD dwFont;
	int nWidth;

	dwFont = D2WinFontSet(1);
	D2WinFontSet(pDialog->Line[nLine].dwFont);
	nWidth = D2WinFontGetTextWidth(pDialog->Line[nLine].wszText);
	if (nWidth >= pDialog->nWidth)
		pDialog->Line[nLine].nX = 0;
	else
		pDialog->Line[nLine].nX = (pDialog->nWidth - nWidth + 1) / 2 + 1;
	pDialog->Line[nLine].nWidth = nWidth;
	D2WinFontSet(dwFont);
}

void __fastcall UIDialogAddLine(DIALOG *pDialog, const WCHAR *pwszText, int nHeight, DWORD dwArg4, DWORD BaseColor, DWORD dwFont, PFNUIWIDGET pfnAnswer, BOOL bSelectable)
{
	RECT tRect;
	int nLine, nLength, nTop, i;

	nLine = pDialog->NumLines;
#line 1371
	D2ASSERT(pDialog->NumLines < MAX_DIALOG_LINES);
	pDialog->NumLines = nLine + 1;
	pDialog->Line[nLine].nX = 0;
	pDialog->Line[nLine].nHeight = nHeight;
	pDialog->Line[nLine].field_fc = dwArg4;
	pDialog->Line[nLine].dwFont = dwFont;
#line 1383
	D2ASSERT(BaseColor != FONTCOLOR_BLUE || pDialog->eHighlight != DIALOG_HIGHLIGHT_COLOR);
	pDialog->Line[nLine].dwColor = BaseColor;
	pDialog->Line[nLine].pfnAnswer = pfnAnswer;
	pDialog->Line[nLine].bSelectable = bSelectable;
	nLength = Unicode::strlen((const WORD *)pwszText) + 1;
	if (nLength > 119)
		nLength = 119;
	Unicode::strncpy((WORD *)pDialog->Line[nLine].wszText, (const WORD *)pwszText, nLength);
	pDialog->Line[nLine].wszText[nLength] = 0;
	if (bSelectable)
		pDialog->nSelectableLines++;
	if (pDialog->bAutoSize)
		UIDialogSetBoxFromLines(pDialog);
	else
		UIDialogCentreLine(pDialog, nLine);
	tRect.top = pDialog->nTop;
	tRect.left = pDialog->nLeft;
	tRect.bottom = pDialog->nHeight + pDialog->nTop;
	tRect.right = pDialog->nWidth + pDialog->nLeft;
	SelectSetNoSelectRect(&tRect);
	if (pDialog->nHighlightLine == -1 && bSelectable)
		UIDialogSetHighlightLine(pDialog, nLine);
	else if (pDialog->nHighlightLine != -1)
	{
		for (nTop = 0, i = 0; i < pDialog->nHighlightLine; i++)
			nTop += pDialog->Line[i].nHeight;
	}
}

static __inline BOOL UIDialogIsAutoSize(DIALOG *pDialog)
{
	if (pDialog->bAutoSize)
		return TRUE;
	return FALSE;
}

static __inline BOOL UIDialogLineIsSelectable(DIALOG *pDialog, int nLine)
{
	if (pDialog->Line[nLine].bSelectable)
		return TRUE;
	return FALSE;
}

static __inline BOOL UIDialogIsTopByUnselectable(DIALOG *pDialog)
{
	if (pDialog->dwTopByUnselectable)
		return TRUE;
	return FALSE;
}

void __fastcall UIDialogSetBoxFromLines(DIALOG *pDialog)
{
	DWORD dwOldFont;
	int MaxWidth, MaxHeight;
	int nUnselectable, nWidth;
	int i;

	MaxWidth = 0;
	MaxHeight = 0;
#line 1448
	D2ASSERTMSG(UIDialogIsAutoSize(pDialog), "pDialog->bAutoSize == TRUE");
	dwOldFont = D2WinFontSet(1);
	nUnselectable = 0;
	for (i = 0; i < pDialog->NumLines; i++)
	{
		nWidth = D2WinFontGetTextWidth(pDialog->Line[i].wszText);
		if (nWidth > MaxWidth)
			MaxWidth = nWidth;
		if (!UIDialogLineIsSelectable(pDialog, i))
			nUnselectable++;
		MaxHeight += pDialog->Line[i].nHeight;
	}
	MaxWidth += 20;
	MaxHeight += 15;
	D2WinFontSet(dwOldFont);
	pDialog->nLeft = pDialog->nAnchorX - MaxWidth / 2;
	if (UIDialogIsTopByUnselectable(pDialog))
		pDialog->nTop = pDialog->nAnchorY - nUnselectable * 21;
	else
		pDialog->nTop = pDialog->nAnchorY - MaxHeight / 3;
#line 1499
	D2ASSERT(MaxWidth <= DIALOG_MAX_WIDTH);
#line 1504
	D2ASSERT(MaxHeight <= DIALOG_MAX_HEIGHT);
	if (pDialog->nLeft + MaxWidth > gnScreenWidth - 10)
		pDialog->nLeft = gnScreenWidth - MaxWidth;
	if (pDialog->nTop + MaxHeight > gnScreenHeight - 58)
		pDialog->nTop = gnScreenHeight - MaxHeight - 48;
	if (pDialog->nLeft <= 10)
		pDialog->nLeft = 10;
	if (pDialog->nTop <= 10)
		pDialog->nTop = 10;
	pDialog->nWidth = MaxWidth;
	pDialog->nHeight = MaxHeight;
	for (i = 0; i < pDialog->NumLines; i++)
		UIDialogCentreLine(pDialog, i);
}

int __fastcall UIDialogGetHighlightLine(DIALOG *pDialog)
{
	if (pDialog)
		return pDialog->nHighlightLine;
	return -1;
}

DIALOGLINE *__fastcall UIDialogGetLine(DIALOG *pDialog, int nLine)
{
	if (pDialog && nLine >= 0 && nLine < pDialog->NumLines)
		return &pDialog->Line[nLine];
	return NULL;
}

BOOL __fastcall UIDialogGetCount(void)
{
	return sgnDialogs;
}
