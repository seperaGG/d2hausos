#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\useitem.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../D2Macros.h"
#include "D2Lang.imports.h"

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

void __fastcall UIUseItemShutdown(void)
{
	UNIT *hItem;
	DWORD dwInv;

	if (sgdwUseItem1014391c)
	{
		sgdwUseItem1014391c = 0;
		dwInv = UnitGetPlayer()->ptInventory;
		hItem = (UNIT *)INVENTORYGetCursorItem_nkc(dwInv);
		UIUseItemToggleItem(hItem);
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
		if (sghUseItemDialog)
		{
			UIDialogDestroy(sghUseItemDialog);
			sghUseItemDialog = NULL;
		}
		UIChangeState(14, 1, 0);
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
		dwInv = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkcRaw(dwInv));
	}
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	if (!sgdwUseItemMode)
		MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, 0, 2);
	else
		UINPCMenuEndInteractionCopy();
	sgdwUseItem1014391c = 0;
	UIUseItemToggleItem((UNIT *)INVENTORYGetCursorItem_nkcRaw(dwInv = UnitGetPlayer()->ptInventory));
	WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
	UIChangeState(14, 1, 0);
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
					fActed = TRUE;
				}
				else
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
	dwInv = UnitGetPlayer()->ptInventory;
	hItem = (UNIT *)INVENTORYGetCursorItem_nkc(dwInv);
	if (!hItem)
		return;
	ptItemTxt = (const ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
	if (!(sgdwUseItemMode == 1 && ITEMSTestModifiable_e(hItem) == 1))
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
		dwInv = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(dwInv));
	}
	if (sgdwUseItemMode == 0)
		MsgSendCommandFourDwords(68, UnitGetPlayer()->dwId, sgdwUseItem10143924, 0, 2);
	else
		UINPCMenuEndInteractionCopy();
	sgdwUseItem1014391c = 0;
	dwInv = UnitGetPlayer()->ptInventory;
	hItem = (UNIT *)INVENTORYGetCursorItem_nkc(dwInv);
	UIUseItemToggleItem(hItem);
	WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
	UIChangeState(14, 1, 0);
}

void __stdcall UIUseItemOnChar(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UIUseItemDrawPanel(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwInv;
	USEITEMBUTTON *ptButton;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	const WCHAR *pwszText;
	UNIT *hItem;
	WORD wString;
	DWORD dwFont;
	int nWidth, nLineY;
	int nTop;
	int i;
	int nX, nY = 0;

	if (sgdwUseItem1014391c)
	{
		if (UnitTestNoControlUnitOrDead())
		{
			sgdwUseItem1014391c = 0;
			dwInv = UnitGetPlayer()->ptInventory;
			hItem = (UNIT *)INVENTORYGetCursorItem_nkc(dwInv);
			UIUseItemToggleItem(hItem);
			WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
			if (sghUseItemDialog)
			{
				UIDialogDestroy(sghUseItemDialog);
				sghUseItemDialog = NULL;
			}
			UIChangeState(14, 1, 0);
			return;
		}
		dwFont = D2WinFontSet(1);
		if (sgdwUseItemMode == 1 || sgdwUseItemMode == 0)
		{
			memset(&tCelContext, 0, sizeof(tCelContext));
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
				ptButton = &sgatUseItemButtons[i];
				tCelContext.dwFrame = (ptButton->fPressed != 0) + ptButton->dwFrame;
				D2GfxScaleDrawCel(&tCelContext, ptButton->nX, ptButton->nY, -1, 5, 0);
			}
			nX = CursorGetX();
			nY = CursorGetY();
			if (nX < 320 && nY < 432)
			{
				for (i = 0; i < sgnUseItemRecords; i++)
				{
					ptButton = &sgatUseItemButtons[i];
					if (nX < ptButton->nLeft || nX > ptButton->nRight || nY < ptButton->nTop || nY > ptButton->nBottom)
						continue;
					wString = ptButton->wString;
					if (wString == 4017 && sgdwUseItemMode == 0)
						wString = 3401;
					pwszText = (const WCHAR *)D2LangStrGetStringByIndex(wString);
					nWidth = D2WinFontGetTextWidth(pwszText);
					GfxDrawRect(ptButton->nHintX - nWidth / 2 + 10, ptButton->nHintY - (int)D2WinFontGetHeight() - 42, nWidth + 12, (int)D2WinFontGetHeight() + 6, 0, 2);
					D2WinFontDrawText(pwszText, ptButton->nHintX - nWidth / 2 + 16, ptButton->nHintY - 38, 0, 0);
				}
			}
			if (sgdwUseItemMode == 1)
			{
				DWORD dwLines;
				void *t07 = D2LangStrGetStringByIndex(4018);
				ptLine = UITextCreateLines((const WCHAR *)t07, &dwLines, 300);
				if (ptLine)
				{
					nLineY = 30;
					do
					{
						nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
						D2WinFontDrawText(ptLine->pwszText, 160 - nWidth / 2, nLineY, 4, 0);
						ptNext = ptLine->ptNext;
#line 663
						D2FREE2(ptLine->pwszText);
#line 664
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
#line 721
			D2ASSERT(tCelContext.hCel);
			GFXUTILUnitGetCelSize(hItem, 0, 0, &dwWidth, &dwHeight);
			UnitSetMode_hny(hItem, 0);
			nTop = 0;
			if (dwHeight < 112)
				nTop = (int)((114 - dwHeight) >> 1);
			GfxItemDrawInPanel(hItem, (int)(167 - (dwWidth >> 1)), nTop + 106);
			UnitSetMode_hny(hItem, 4);
			return;
		}
	}
#line 750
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
	dwInv = UnitGetPlayer()->ptInventory;
	hItem = (UNIT *)INVENTORYGetCursorItem_nkc(dwInv);
	UIUseItemToggleItem(hItem);
	WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
	if (sghUseItemDialog)
	{
		UIDialogDestroy(sghUseItemDialog);
		sghUseItemDialog = NULL;
	}
	UIChangeState(14, 1, 0);
}

static void UIUseItemOpenPanel(void)
{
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
		UIUseItemClosePanel();
		return;
	}
	GameButtonsRelease();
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
		INVENTORYSetCursorItem_jxd(dwInv, 0);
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
#line 805
		D2ASSERT(0);
	}
}

static void __fastcall UIUseItemToggleItem(UNIT *hItem)
{
	if (sgdwUseItem1014391c == 1)
	{
		sgdwUseItem1014391c = 2;
		sgdwUseItemItem = hItem->dwId;
		CursorSetHeldItem(NULL);
		SoundInstCreateOrReuse(ItemGetSound(hItem), NULL, 0, 0, 0);
		return;
	}
	if (sgdwUseItem1014391c == 2)
	{
		sgdwUseItem1014391c = 1;
		sgdwUseItemItem = 0;
		CursorSetHeldItem(hItem);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
}

void __fastcall UIUseItemOpenFromNpcMenu(DWORD dwArg)
{
	DWORD dwInv;
	UNIT *hItem;

	sgdwUseItem10143920 = dwArg;
	sgdwUseItemMode = 1;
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
		dwInv = UnitGetPlayer()->ptInventory;
		hItem = (UNIT *)INVENTORYGetCursorItem_nkc(dwInv);
		UIUseItemToggleItem(hItem);
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUseItemHandlers, 8);
		if (sghUseItemDialog)
		{
			UIDialogDestroy(sghUseItemDialog);
			sghUseItemDialog = NULL;
		}
		UIChangeState(14, 1, 0);
		return;
	}
	GameButtonsRelease();
}

void __fastcall UIUseItemNothing(void)
{
}
