#include "D2Client.h"

static struct
{
	WPTAB atWpTab[4];
	int nWpTabs;
	WPSLOT atWpSlot[9];
	int anWpTabX[4];
} sgtWpDataBlock =
{
	{ { 0, 1, 38, 255 }, { 0, 40, 74, 255 }, { 0, 75, 102, 255 }, { 0, 103, 107, 255 } },
	4,
	{
		{ 17, 89, 80, 84, 17, 60 },
		{ 17, 125, 80, 119, 17, 96 },
		{ 17, 161, 80, 154, 17, 132 },
		{ 17, 197, 80, 189, 17, 168 },
		{ 17, 234, 80, 224, 17, 205 },
		{ 17, 270, 80, 259, 17, 241 },
		{ 17, 306, 80, 294, 17, 277 },
		{ 17, 342, 80, 329, 17, 313 },
		{ 17, 378, 80, 364, 17, 349 },
	},
	{ 3, 81, 159, 237 },
};
typedef WPTAB T_sgatWpTab[4];
#define sgatWpTab (*(T_sgatWpTab *)((BYTE *)&sgtWpDataBlock + 0))
typedef int T_sgnWpTabs;
#define sgnWpTabs (*(T_sgnWpTabs *)((BYTE *)&sgtWpDataBlock + 44))
typedef WPSLOT T_sgatWpSlot[9];
#define sgatWpSlot (*(T_sgatWpSlot *)((BYTE *)&sgtWpDataBlock + 48))
typedef int T_sganWpTabX[4];
#define sganWpTabX (*(T_sganWpTabX *)((BYTE *)&sgtWpDataBlock + 264))
#pragma pack(push, 1)
static struct WPBSS
{
	BYTE fWpClose;
	int nWpPressed;
	HCELFILE hWpBackground;
	HCELFILE hWpTabs;
	HCELFILE hWpIcons;
	DWORD dwWpUnitId;
	DWORD dwWpHistory;
	BYTE fWpSent;
	int nWpTab;
	int nWpEntries;
	int nWpActive;
	DWORD dw10143976;
} sgtWpBss = { 0 };
#pragma pack(pop)
typedef BYTE T_sgfWpClose;
#define sgfWpClose (sgtWpBss.fWpClose)
typedef int T_sgnWpPressed;
#define sgnWpPressed (sgtWpBss.nWpPressed)
typedef HCELFILE T_sghWpBackground;
#define sghWpBackground (sgtWpBss.hWpBackground)
typedef HCELFILE T_sghWpTabs;
#define sghWpTabs (sgtWpBss.hWpTabs)
typedef HCELFILE T_sghWpIcons;
#define sghWpIcons (sgtWpBss.hWpIcons)
typedef DWORD T_sgdwWpUnitId;
#define sgdwWpUnitId (sgtWpBss.dwWpUnitId)
typedef DWORD T_sgdwWpHistory;
#define sgdwWpHistory (sgtWpBss.dwWpHistory)
typedef BYTE T_sgfWpSent;
#define sgfWpSent (sgtWpBss.fWpSent)
typedef int T_sgnWpTab;
#define sgnWpTab (sgtWpBss.nWpTab)
typedef int T_sgnWpEntries;
#define sgnWpEntries (sgtWpBss.nWpEntries)
typedef int T_sgnWpActive;
#define sgnWpActive (sgtWpBss.nWpActive)
static WPENTRY sgatWpEntry[9] = { 0 };
void __fastcall WpSendClose(void);
static void __fastcall WpSetTab(int nTab);
static void __cdecl WpFill(void);

void __fastcall WpInit(void)
{
	char szPath[260];

	sgdwWpHistory = (DWORD)WaypointNewHistory(0);
	sgfWpSent = 0;
	if (!sghWpBackground)
	{
		wsprintfA(szPath, "%s\\ui\\menu\\waygatebackground", "DATA\\GLOBAL");
		sghWpBackground = ArchiveLoadCel(szPath, 0);
	}
	if (!sghWpTabs)
	{
		wsprintfA(szPath, "%s\\ui\\menu\\waygatetabs", "DATA\\GLOBAL");
		sghWpTabs = ArchiveLoadCel(szPath, 0);
	}
	if (!sghWpIcons)
	{
		wsprintfA(szPath, "%s\\ui\\menu\\waygateicons", "DATA\\GLOBAL");
		sghWpIcons = ArchiveLoadCel(szPath, 0);
	}
}

void __fastcall WpShutdown(void)
{
	if (!sgfWpSent && UnitGetPlayer() && UnitGetPathRoom(UnitGetPlayer()))
	{
		MsgSendCommandTwoDwords(73, sgdwWpUnitId, 0);
		sgfWpSent = 1;
	}
	if (sgdwWpHistory)
		WaypointFreeHistory(0, sgdwWpHistory);
	sgdwWpHistory = 0;
	if (sghWpBackground)
	{
		ArchiveFreeCel(sghWpBackground);
		sghWpBackground = NULL;
	}
	if (sghWpTabs)
	{
		ArchiveFreeCel(sghWpTabs);
		sghWpTabs = NULL;
	}
	if (sghWpIcons)
	{
		ArchiveFreeCel(sghWpIcons);
		sghWpIcons = NULL;
	}
}

void __fastcall WpDraw(void)
{
	D2CELCONTEXT tCelContext;
	int nCursorY, nCursorX;
	DWORD dwLevel;
	const WORD *pwszText;
	DWORD dwColor;
	int nHalf;
	int nWidth;
	int i;

	if (UnitTestNoControlUnitOrDead())
	{
		UIChangeState(20, 1, 0);
		if (!sgfWpSent && UnitGetPlayer() && UnitGetPathRoom(UnitGetPlayer()))
		{
			MsgSendCommandTwoDwords(73, sgdwWpUnitId, 0);
			sgfWpSent = 1;
		}
	}
	D2WinFontSet(1);
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = sghWpBackground;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 0, 256, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 256, 256, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 0, 432, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 256, 432, -1, 5, 0);
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	tCelContext.hCelFile = sghWpTabs;
	for (i = 0; i < sizeof(sganWpTabX) / sizeof(sganWpTabX[0]); i++)
	{
		if (i == sgnWpTab)
		{
			tCelContext.dwFrame = i + i;
			D2GfxScaleDrawCel(&tCelContext, sganWpTabX[i], 33, -1, 5, 0);
		}
		else
		{
			switch (i)
			{
			case 3:
				if (StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 23, 0))
					break;
				continue;
			case 2:
				if (StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 15, 0))
					break;
				continue;
			case 1:
				if (StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 7, 0))
					break;
				continue;
			}
			tCelContext.dwFrame = i + i + 1;
			D2GfxScaleDrawCel(&tCelContext, sganWpTabX[i], 33, -1, 5, 0);
		}
	}
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = (sgfWpClose != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, 273, 417, -1, 5, 0);
	dwLevel = D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(UnitGetPlayer()));
	tCelContext.hCelFile = sghWpIcons;
	for (i = 0; i < sgnWpEntries; i++)
	{
		if (sgatWpEntry[i].fActive)
		{
			if (sgatWpEntry[i].dwLevel == dwLevel)
				tCelContext.dwFrame = sgnWpPressed == i;
			else
				tCelContext.dwFrame = (sgnWpPressed == i) + 3;
			D2GfxScaleDrawCel(&tCelContext, sgatWpSlot[i].nIconX, sgatWpSlot[i].nIconY, -1, 5, 0);
			dwColor = 0;
		}
		else
			dwColor = 5;
		if (!sgfWpClose && sgnWpPressed != -1 && i == sgnWpPressed)
			dwColor = 3;
		if (sgatWpEntry[i].dwLevel == dwLevel)
		{
			dwColor = 3;
			tCelContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tCelContext, sgatWpSlot[i].nIconX, sgatWpSlot[i].nIconY, -1, 5, 0);
		}
		D2WinFontDrawText(UIGetLevelName(sgatWpEntry[i].dwLevel), sgatWpSlot[i].nTextX, sgatWpSlot[i].nTextY, dwColor, 0);
	}
	if (nCursorX >= 273 && nCursorX <= 308 && nCursorY >= 387 && nCursorY <= 420)
	{
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4130);
		nHalf = D2WinFontGetTextWidth(pwszText) / 2;
		D2GfxScaleFillSpan(287 - nHalf, 370, nHalf + 294, 387, 0, 2);
		D2WinFontDrawText(pwszText, 292 - nHalf, 385, 0, 0);
	}
	if (!sgnWpActive)
		pwszText = (const WORD *)D2LangStrGetStringByIndex(3991);
	else
		pwszText = (const WORD *)D2LangStrGetStringByIndex(3990);
	nWidth = D2WinFontGetTextWidth(pwszText);
	D2WinFontDrawText(pwszText, 160 - nWidth / 2, 48, 0, 0);
}

void __stdcall WpCancel(_PARAMS *ptMsg)
{
	if (ptMsg->dwMessage == WM_CHAR && ptMsg->dwWParam == VK_TAB || ptMsg->dwMessage == WM_SYSKEYDOWN && ptMsg->dwWParam == VK_F4)
		return;
	WpSendClose();
	UIChangeState(20, 1, 1);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall WpSendClose(void)
{
	if (!sgfWpSent && UnitGetPlayer() && UnitGetPathRoom(UnitGetPlayer()))
	{
		MsgSendCommandTwoDwords(73, sgdwWpUnitId, 0);
		sgfWpSent = TRUE;
	}
}

void __fastcall WpOpenPanel(SCMD_5C *ptCmd)
{
	UNIT *ptPlayer;
	DWORD hRoom;
	DWORD dwLevel;

	if (UIChangeState(20, 0, 1) != 1)
		return;
	GameButtonsRelease();
	ptPlayer = UnitGetPlayer();
	if (ptPlayer && (hRoom = UnitGetPathRoom(ptPlayer)) != 0 && (dwLevel = D2CommonDungeonRoomGetLevelId(hRoom)) != 0)
		WpSetTab(DrlgGetActNum(0, dwLevel));
	else
		WpSetTab(0);
	WpFill();
	sgdwWpUnitId = ptCmd->dwObjectId;
	(void)WaypointCopyAndResetHistory(sgdwWpHistory, ptCmd->abWaypointHistory);
	sgfWpSent = FALSE;
	WpFill();
}

static void __fastcall WpSetTab(int nTab)
{
	if (nTab >= sgnWpTabs)
		nTab = 0;
	switch (nTab)
	{
	case 1:
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 7, 0))
			nTab = 0;
		break;
	case 2:
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 15, 0))
			nTab = 1;
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 7, 0))
			nTab = 0;
		break;
	case 3:
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 23, 0))
			nTab = 2;
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 15, 0))
			nTab = 1;
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 7, 0))
			nTab = 0;
		break;
	}
	sgnWpTab = nTab;
}

static void __cdecl WpFill(void)
{
	DWORD dwWp;
	DWORD dwLevel;
	DWORD dwPlayerLevel;
	int nLevel;
	int nWp;
	int nEntry;
	int i;
	BYTE bWp;
	BYTE bMax;

	sgnWpEntries = 0;
	sgnWpActive = 0;
	dwPlayerLevel = D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(UnitGetPlayer()));
	for (i = 0; i < 9; i++)
	{
		sgatWpEntry[i].dwLevel = 0;
		sgatWpEntry[i].fActive = FALSE;
	}
	if ((DWORD)sgnWpTab > 4)
	{
		sgfWpSent = FALSE;
		return;
	}
	if (!sgatWpTab[sgnWpTab].fInit)
	{
		sgatWpTab[sgnWpTab].fInit = TRUE;
		for (nLevel = sgatWpTab[sgnWpTab].nFirst; nLevel <= sgatWpTab[sgnWpTab].nLast; nLevel++)
		{
			if (WaypointGetLevelIndex(nLevel, &dwWp))
			{
				bWp = (BYTE)dwWp;
				if (sgatWpTab[sgnWpTab].bMin == 255)
					sgatWpTab[sgnWpTab].bMin = bWp;
				bMax = sgatWpTab[sgnWpTab].bMax;
				if (bWp > bMax)
					bMax = bWp;
				sgatWpTab[sgnWpTab].bMax = bMax;
			}
		}
	}
	for (nWp = sgatWpTab[sgnWpTab].bMin; nWp <= (int)sgatWpTab[sgnWpTab].bMax; nWp++)
	{
		if (WaypointTestField(sgdwWpHistory, nWp))
		{
			if (!WaypointFindLevelByIndex(nWp, &dwWp))
				continue;
			nEntry = sgnWpEntries;
			sgatWpEntry[nEntry].dwLevel = dwWp;
			if (dwPlayerLevel == dwWp)
				sgatWpEntry[nEntry].fActive = FALSE;
			else
			{
				sgatWpEntry[nEntry].fActive = TRUE;
				sgnWpActive++;
			}
			sgnWpEntries = nEntry + 1;
		}
		else
		{
			if (!WaypointFindLevelByIndex(nWp, &dwLevel))
				continue;
			nEntry = sgnWpEntries;
			sgatWpEntry[nEntry].dwLevel = dwLevel;
			sgatWpEntry[nEntry].fActive = FALSE;
			sgnWpEntries = nEntry + 1;
		}
	}
}

static __inline int WpEntryAt(int nX, int nY)
{
	int i;

	for (i = 0; i < 9; i++)
	{
		if (sgatWpEntry[i].fActive && nX > sgatWpSlot[i].nX && nX < sgatWpSlot[i].nX + 280 && nY > sgatWpSlot[i].nY && nY < sgatWpSlot[i].nY + 30)
			return i;
	}
	return -1;
}

void __stdcall WpMouseUp(_PARAMS *ptMsg)
{
	int nX = (WORD)ptMsg->dwLParam;
	int nY = ptMsg->dwLParam >> 16;

	if (nX > 320 || nY > 432)
	{
		sgfWpClose = FALSE;
		sgnWpPressed = -1;
		return;
	}
	if (sgfWpClose)
	{
		if (nX >= 273 && nX <= 308 && nY >= 387 && nY <= 420)
		{
			UIChangeState(20, 1, 0);
			WpSendClose();
		}
	}
	else if (sgnWpPressed != -1 && sgnWpPressed == WpEntryAt(nX, nY))
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		MsgSendCommandTwoDwords(73, sgdwWpUnitId, sgatWpEntry[sgnWpPressed].dwLevel);
		sgfWpSent = TRUE;
		sgfWpClose = FALSE;
		sgnWpPressed = -1;
		UIChangeState(20, 1, 0);
		SoundInstCreateOrReuse(1730, NULL, 0, 0, 0);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgfWpClose = FALSE;
	sgnWpPressed = -1;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall WpMouseDown(_PARAMS *ptMsg)
{
	int nX = (WORD)ptMsg->dwLParam;
	int nY = ptMsg->dwLParam >> 16;
	int nTab;
	int nEntry;

	if (nX > 320 || nY > 432)
	{
		WpSendClose();
		UIChangeState(20, 1, 1);
		return;
	}
	if (nY <= 30)
	{
		if (nX < 80)
			nTab = 0;
		else if (nX < 160)
			nTab = 1;
		else
			nTab = (nX >= 240) + 2;
		if (nTab != sgnWpTab)
			SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
		WpSetTab(nTab);
		WpFill();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	sgnWpPressed = -1;
	if (nX >= 273 && nX <= 308 && nY >= 387 && nY <= 420)
	{
		sgfWpClose = TRUE;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
	}
	else
	{
		nEntry = WpEntryAt(nX, nY);
		sgnWpPressed = nEntry;
		if (nEntry != -1)
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}
