#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\useitem.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../D2Macros.h"
#include "D2Lang.imports.h"
#include "CelList.h"   /* FIT: 6 to 25 more declarations in front give the original stack slots of nX, nY (UIUseItemDrawContents); which header does it is not known */
#pragma pack(push, 1)

struct USEITEMBUTTON
{
 	WORD		wString;
 	int			nHintX;
 	int			nHintY;
 	int			nX;
 	int			nY;
 	int			nLeft;
 	int			nRight;
 	int			nTop;
 	int			nBottom;
 	DWORD		dwFrame;
 	BYTE		fPressed;
 	BYTE		fHeld;
};

#pragma pack(pop)

static USEITEMBUTTON sgatUseItemButtons[2] =
{
	{ 4017, 122, 256, 122, 256, 122, 154, 224, 256, 16 },
	{ 4143, 177, 256, 177, 256, 177, 209, 224, 256, 10 },
};
static int sgnUseItemRecords = 2;
static DWORD sgdwUseItemMode = 0;
static DWORD sgdwUseItem1014391c = 0;
static DWORD sgdwUseItem10143920 = 0;
static DWORD sgdwUseItem10143924 = 0;
static DWORD sgdwUseItemItem = 0;
static DIALOG *sghUseItemDialog = 0;
static DWORD sgdwUseItem10143930 = 0;
static DWORD sgadwUseItemUnused10143934[2] = { 0 };
static HCELFILE sghUseItemUpgrade = { 0 };
static HCELFILE sghUseItemHoradric = { 0 };
static BYTE sgbUseItemUnused10143944 = 0;

void __stdcall UIUseItemOnMouseUp(_PARAMS *ptMsg);
void __stdcall UIUseItemOnMouseDown(_PARAMS *ptMsg);
void __stdcall UIUseItemOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIUseItemOnKeyClose(_PARAMS *ptMsg);
void __stdcall UIUseItemOnChar(_PARAMS *ptMsg);

static CLIENTMSGHANDLER sgatUseItemHandlers[8] =
{
	{ 0, WM_LBUTTONUP, UIUseItemOnMouseUp },
	{ 0, WM_LBUTTONDOWN, UIUseItemOnMouseDown },
	{ 0, WM_RBUTTONDOWN, UIUseItemOnMouseDown },
	{ 0, WM_RBUTTONUP, UIUseItemOnMouseUp },
	{ 0, WM_MOUSEMOVE, UIUseItemOnMouseMove },
	{ 3, VK_ESCAPE, UIUseItemOnKeyClose },
	{ 3, VK_SPACE, UIUseItemOnKeyClose },
	{ 0, WM_CHAR, UIUseItemOnChar },
};

static BOOL __fastcall UIUseItemReleaseButtons(int nX, int nY);
static BOOL __fastcall UIUseItemOnDialogAnswer(void);
void __fastcall UIUseItemPressButtons(int nX, int nY);
static void __fastcall UIUseItemToggleItem(UNIT *hItem);
static void __fastcall UIUseItemDrawContents(void);
static void __fastcall UIUseItemOpenPanel(void);
DWORD __fastcall UINPCMenuGetNpcClass(void);

void __fastcall UIUseItemInit(void)
{
	USEITEMBUTTON *ptButton;
	int nCount;

	sgdwUseItem1014391c = 0;
	sgdwUseItem10143924 = 0;
	sgdwUseItem10143920 = 0;
	sgdwUseItem10143930 = 0;
	sghUseItemUpgrade = UILoadCel("menu\\upgrade");
	sghUseItemHoradric = UILoadCel("menu\\horadricback");
	nCount = sgnUseItemRecords;
	if (nCount <= 0)
		return;
	ptButton = sgatUseItemButtons;
	do
	{
		ptButton->fHeld = 0;
		ptButton->fPressed = 0;
		ptButton++;
	} while (--nCount);
}

static __inline UNIT *UIUseItemGetCursorItem(void)
{
	UNIT *ptPlayer;

	DWORD dwInv;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		dwInv = ptPlayer->ptInventory;
		return (UNIT *)INVENTORYGetCursorItem(dwInv);
	}
	return NULL;
}

void __fastcall UIUseItemShutdown(void)
{
	UNIT *hItem;
	DWORD dwInv;

	if (sgdwUseItem1014391c)
	{
		sgdwUseItem1014391c = 0;
		hItem = UIUseItemGetCursorItem();
		UIUseItemToggleItem(hItem);
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
		if (sghUseItemDialog)
		{
			UIDialogDestroy(sghUseItemDialog);
			sghUseItemDialog = NULL;
		}
		UIChangeState(14, 1, 0);
		SelectSetNoSelectRect(NULL);
	}
	if (sghUseItemUpgrade)
	{
		ArchiveFreeCel(sghUseItemUpgrade);
		sghUseItemUpgrade = NULL;
	}
	if (sghUseItemHoradric)
	{
		ArchiveFreeCel(sghUseItemHoradric);
		sghUseItemHoradric = NULL;
	}
}

void __stdcall UIUseItemOnMouseMove(_PARAMS *ptMsg)
{
	D2WinFontSetHoverText(0, -1, -1, 0, 0);
	UIPanelTestPointOnBelt(ptMsg);
	if (sgdwUseItem1014391c == 1)
		UIInvPassMouseMove(ptMsg);
}

void __fastcall UIUseItemCancel(void)
{
	DWORD dwInv;

	if (sgdwUseItem1014391c == 3)
		return;
	if (sgdwUseItem1014391c == 2)
	{
		CursorSetHeldItem(UIUseItemGetCursorItem());
	}
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	if (!sgdwUseItemMode)
		MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, 0, 2);
	else
		UINPCMenuEndInteractionCopy();
	sgdwUseItem1014391c = 0;
	UIUseItemToggleItem(UIUseItemGetCursorItem());
	WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
	UIChangeState(14, 1, 0);
	SelectSetNoSelectRect(NULL);
}

void __stdcall UIUseItemOnMouseUp(_PARAMS *ptMsg)
{
	int nX, nY;
	WORD wX;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	wX = (WORD)ptMsg->dwLParam;
	nX = wX;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (sgdwUseItem1014391c == 2)
	{
		if (UIUseItemReleaseButtons(nX, nY))
			return;
		if (!UIInvPressCloseButton(ptMsg))
			return;
		UIUseItemCancel();
		return;
	}
	if (UIInvPassLButtonUp(ptMsg))
		return;
	UIUseItemReleaseButtons(nX, nY);
}

static BOOL __fastcall UIUseItemReleaseButtons(int nX, int nY)
{
	BOOL fActed;
	DWORD dwMode;
	int i;

	fActed = FALSE;
	for (i = 0; i < sgnUseItemRecords; i++)
	{
		if (sgatUseItemButtons[i].fHeld && nX >= sgatUseItemButtons[i].nLeft && nX <= sgatUseItemButtons[i].nRight && nY >= sgatUseItemButtons[i].nTop && nY <= sgatUseItemButtons[i].nBottom)
		{
			SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			if (i == 0)
			{
				if (sgdwUseItem1014391c == 2)
				{
					SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
					sghUseItemDialog = UIDialogCreateWithFrame(150, 130, UIUseItemOnDialogAnswer, 0, 1, 0, 1, 0, 0, 0, 1);
					UIDialogSetHighlightMode(sghUseItemDialog, 0);
					UIDialogAddLine(sghUseItemDialog, (const WCHAR *)D2LangStrGetStringByIndex(3353), 15, 0, 0, 1, NULL, 0);
					dwMode = sgdwUseItemMode;
					sgdwUseItem1014391c = 3;
					if (dwMode == 0)
						MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, sgdwUseItemItem, 3);
					else
						UINPCMenuSendImbueItem(sgdwUseItemItem);
				}
				fActed = TRUE;
			}
			else
			{
				UIUseItemCancel();
				fActed = TRUE;
			}
		}
	}
	for (i = 0; i < sgnUseItemRecords; i++)
	{
		sgatUseItemButtons[i].fHeld = 0;
		sgatUseItemButtons[i].fPressed = 0;
	}
	return fActed;
}

static BOOL __fastcall UIUseItemOnDialogAnswer(void)
{
	return FALSE;
}

void __fastcall UIUseItemPressButtons(int nX, int nY)
{
	int nCount;
	int i;

	nCount = sgnUseItemRecords;
	for (i = 0; i < nCount; i++)
	{
		sgatUseItemButtons[i].fHeld = 0;
		sgatUseItemButtons[i].fPressed = 0;
	}
	for (i = 0; i < sgnUseItemRecords; i++)
	{
		if (nX >= sgatUseItemButtons[i].nLeft && nX <= sgatUseItemButtons[i].nRight && nY >= sgatUseItemButtons[i].nTop && nY <= sgatUseItemButtons[i].nBottom)
		{
			SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			sgatUseItemButtons[i].fHeld = 1;
			sgatUseItemButtons[i].fPressed = 1;
		}
	}
}

void __stdcall UIUseItemOnMouseDown(_PARAMS *ptMsg)
{
	DWORD dwInv;
	UNIT *hItem;
	const ITEMSTXT *ptItemTxt;
	int nX, nY;
	WORD wX;

	nY = (int)(ptMsg->dwLParam >> 16);
	wX = (WORD)ptMsg->dwLParam;
	nX = wX;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (GetTickCount() - sgdwUseItem10143930 < 400)
		return;
	sgdwUseItem10143930 = GetTickCount();
	if (sgdwUseItem1014391c == 1)
	{
		if (UIInvPassLButtonDown(ptMsg))
			return;
		UIUseItemPressButtons(nX, nY);
	}
	else if (sgdwUseItem1014391c == 2)
	{
		if (UIInvPressCloseButton(ptMsg))
			return;
		UIUseItemPressButtons(nX, nY);
	}
	hItem = UIUseItemGetCursorItem();
	if (!hItem)
		return;
	ptItemTxt = (const ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!(sgdwUseItemMode == 1 && ITEMSTestModifiable(hItem) == 1 && UINPCMenuGetNpcClass() == 154) && !(sgdwUseItemMode == 1 && ITEMSTestSocketable(hItem) == 1 && UINPCMenuGetNpcClass() == 511) && !(sgdwUseItemMode == 1 && ITEMSTestNameable(hItem) == 1 && UINPCMenuGetNpcClass() == 512))
	{
		if (sgdwUseItemMode != 0 || ptItemTxt->code != 544502632)
		{
			SoundInstCreateOrReuse(3, NULL, 0, 0, 0);
			return;
		}
	}
	if (nX < 123 || nX > 211 || nY < 106 || nY > 220)
		return;
	UIUseItemToggleItem(hItem);
}

void __stdcall UIUseItemOnKeyClose(_PARAMS *ptMsg)
{
	DWORD dwInv;
	UNIT *hItem;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (sgdwUseItem1014391c != 1)
	{
		if (sgdwUseItem1014391c != 2)
			return;
		CursorSetHeldItem(UIUseItemGetCursorItem());
	}
	if (sgdwUseItemMode == 0)
		MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, 0, 2);
	else
		UINPCMenuEndInteractionCopy();
	sgdwUseItem1014391c = 0;
	hItem = UIUseItemGetCursorItem();
	UIUseItemToggleItem(hItem);
	WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
	UIChangeState(14, 1, 0);
	SelectSetNoSelectRect(NULL);
}

void __stdcall UIUseItemOnChar(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __fastcall UIUseItemDrawContents(void)
{
	D2CELCONTEXT tCelContext;
	D2WINFONTLINE *ptLine;
	D2WINFONTLINE *ptNext;
	const WCHAR *pwszText;
	WORD wString;
	DWORD dwFont;
	int nWidth, nLineY;
	int i;
	int nX, nY;

	dwFont = D2WinFontSet(1);
	if (sgdwUseItemMode == 1 || sgdwUseItemMode == 0)
	{
		for (i = 0; i < (int)(sizeof tCelContext / sizeof(DWORD)); i++)
			((DWORD *)&tCelContext)[i] = 0;
		tCelContext.dwDirection = 0;
		if (sgdwUseItemMode == 0)
			tCelContext.hCelFile = sghUseItemHoradric;
		else
			tCelContext.hCelFile = sghUseItemUpgrade;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 105, 270, -1, 5, 0);
		tCelContext.hCelFile = UILoadBuySellFile();
		for (i = 0; i < sgnUseItemRecords; i++)
		{
			int nTopY = sgatUseItemButtons[i].nY;
			int nLeftX = sgatUseItemButtons[i].nX;

			tCelContext.dwFrame = sgatUseItemButtons[i].dwFrame + (sgatUseItemButtons[i].fPressed != 0);
			D2GfxScaleDrawCel(&tCelContext, nLeftX, nTopY, -1, 5, 0);
		}
		nX = CursorGetX();
		nY = CursorGetY();
		if (nX < 320 && nY < gnScreenHeight - 48)
		{
			for (i = 0; i < sgnUseItemRecords; i++)
			{
				if (nX < sgatUseItemButtons[i].nLeft || nX > sgatUseItemButtons[i].nRight || nY < sgatUseItemButtons[i].nTop || nY > sgatUseItemButtons[i].nBottom)
					continue;
				wString = sgatUseItemButtons[i].wString;
				if (wString == 4017)
				{
					if (sgdwUseItemMode == 0)
						wString = 3401;
					if (UINPCMenuGetNpcClass() == 511)
						wString = 22748;
					else if (UINPCMenuGetNpcClass() == 512)
						wString = 22749;
				}
				pwszText = (const WCHAR *)D2LangStrGetStringByIndex(wString);
				nWidth = D2WinFontGetTextWidth(pwszText);
				GfxDrawRect(sgatUseItemButtons[i].nHintX - nWidth / 2 + 10, sgatUseItemButtons[i].nHintY - (int)D2WinFontGetHeight() - 42, nWidth + 12, (int)D2WinFontGetHeight() + 6, 0, 2);
				D2WinFontDrawText(pwszText, sgatUseItemButtons[i].nHintX - nWidth / 2 + 16, sgatUseItemButtons[i].nHintY - 38, 0, 0);
			}
		}
		if (sgdwUseItemMode == 1)
		{
			DWORD dwLines;
			WORD wText;

			wText = 10076;
			if (UINPCMenuGetNpcClass() == 511)
				wText = 22750;
			else if (UINPCMenuGetNpcClass() == 512)
				wText = 22747;
			pwszText = (const WCHAR *)D2LangStrGetStringByIndex(wText);
			ptLine = D2WinFontBreakText(pwszText, &dwLines, 300);
			if (ptLine)
			{
				nLineY = 30;
				do
				{
					nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
					D2WinFontDrawText(ptLine->pwszText, 160 - nWidth / 2, nLineY, 4, 0);
					ptNext = ptLine->ptNext;
#line 705
					D2FREE2(ptLine->pwszText);
					D2FREE2(ptLine);
					nLineY += 20;
					ptLine = ptNext;
				} while (ptLine);
			}
		}
	}
	if (sghUseItemDialog)
		UIDialogDraw(sghUseItemDialog);
	D2WinFontSet(dwFont);
}

static void UIUseItemClosePanel(void);

void __fastcall UIUseItemDrawPanel(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *hItem;
	int nTop;

	if (sgdwUseItem1014391c)
	{
		if (UnitTestNoControlUnitOrDead())
		{
			UIUseItemClosePanel();
			return;
		}
		UIUseItemDrawContents();
		if (sgdwUseItem1014391c != 2)
			return;
		{
			DWORD dwCel, dwWidth, dwHeight;

			hItem = UnitGetFromId(sgdwUseItemItem, 4);
			if (!hItem)
				return;
			memset(&tCelContext, 0, sizeof(tCelContext));
			if (!GFXUTILUnitGetCelContext(&tCelContext, hItem, 0, 0, 0, &dwCel, 1, (DWORD)-1))
				return;
			if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
				return;
#line 763
			D2ASSERT(tCelContext.hCel);
			GFXUTILUnitGetCelSize(hItem, 0, 0, &dwWidth, &dwHeight);
			UnitSetMode(hItem, 0);
			nTop = 0;
			if (dwHeight < 112)
				nTop = (int)((114 - dwHeight) >> 1);
			GfxItemDrawInPanel(hItem, (int)(167 - (dwWidth >> 1)), nTop + 106);
			UnitSetMode(hItem, 4);
			return;
		}
	}
#line 792
	D2ASSERT(0);
}

static void UIUseItemDropDialog(void)
{
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
}

static void UIUseItemClosePanel(void)
{
	DWORD dwInv;
	UNIT *hItem;

	sgdwUseItem1014391c = 0;
	hItem = UIUseItemGetCursorItem();
	UIUseItemToggleItem(hItem);
	WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
	UIChangeState(14, 1, 0);
	SelectSetNoSelectRect(NULL);
}

void __fastcall UIUseItemOnServerState(SCMD_51 *ptCmd)
{
	DWORD dwInv;

	switch (ptCmd->bKind)
	{
	case 0:
		sgdwUseItemMode = 0;
		sgdwUseItem10143924 = ptCmd->dwObjectId;
		UIUseItemOpenPanel();
		return;
	case 1:
		UIUseItemClosePanel();
		return;
	case 4:
		sgdwUseItem1014391c = 2;
		UIUseItemDropDialog();
		return;
	case 5:
		dwInv = UnitGetPlayer()->ptInventory;
		INVENTORYSetCursorItem(dwInv, 0);
		if (ptCmd->bResult)
			SoundInstCreateOrReuse(5, NULL, 0, 0, 0);
		else
			SoundInstCreateOrReuse(3, NULL, 0, 0, 0);
		UIUseItemClosePanel();
		return;
	case 6:
	case 7:
		UIUseItemClosePanel();
		UINPCMenuEndInteraction();
		return;
	default:
#line 847
		D2ASSERT(0);
	}
}

static void __fastcall UIUseItemToggleItem(UNIT *hItem)
{
	if (sgdwUseItem1014391c == 1)
	{
		sgdwUseItem1014391c = 2;
		CursorSetHeldItem(NULL);
		if (hItem)
		{
			sgdwUseItemItem = hItem->dwId;
			SoundInstCreateOrReuse(ItemGetSound(hItem), NULL, 0, 0, 0);
		}
		return;
	}
	if (sgdwUseItem1014391c == 2)
	{
		sgdwUseItem1014391c = 1;
		sgdwUseItemItem = 0;
		if (hItem)
			CursorSetHeldItem(hItem);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
}

static void __fastcall UIUseItemOpenPanel(void)
{
	RECT tRect;
	UNIT *hItem;

	UICloseOpenPanels(0, 0);
	sgdwUseItem1014391c = 1;
	sgdwUseItem10143930 = GetTickCount();
	WndProcRegister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
	UIInvSetUseItemMode();
	if (!UIChangeState(14, 0, 0))
	{
		if (sgdwUseItemMode == 0)
			MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, 0, 2);
		else
			UINPCMenuEndInteractionCopy();
		sgdwUseItem1014391c = 0;
		hItem = UIUseItemGetCursorItem();
		UIUseItemToggleItem(hItem);
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
		if (sghUseItemDialog)
		{
			UIDialogDestroy(sghUseItemDialog);
			sghUseItemDialog = NULL;
		}
		UIChangeState(14, 1, 0);
		SelectSetNoSelectRect(NULL);
		return;
	}
	GameButtonsRelease();
	tRect.top = 91;
	tRect.left = 107;
	tRect.bottom = 278;
	tRect.right = 222;
	SelectSetNoSelectRect(&tRect);
}

void __fastcall UIUseItemOpenFromNpcMenu(DWORD dwArg)
{
	sgdwUseItemMode = 1;
	sgdwUseItem10143920 = dwArg;
	UIUseItemOpenPanel();
}

void __fastcall UIUseItemNothing(void)
{
}
