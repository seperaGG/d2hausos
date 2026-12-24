#include "D2Client.h"

HCELFILE sghLevelButton = {0};
HCELFILE sghLevelSocket = {0};
static DWORD sgdwListbox1013ddf4 = 0;
static DWORD sgdwListbox1013ddf8 = 0;

void __fastcall LevelUpLoadPictures(void)
{
	sghLevelButton = UILoadCel("Panel\\Level");
	sghLevelSocket = UILoadCel("Panel\\Levelsocket");
}

void __fastcall LevelUpFreePictures(void)
{
	if (sghLevelButton)
	{
		ArchiveFreeCel(sghLevelButton);
		sghLevelButton = NULL;
	}
	if (sghLevelSocket)
	{
		ArchiveFreeCel(sghLevelSocket);
		sghLevelSocket = NULL;
	}
}

void __fastcall LevelUpUpdateButtons(void)
{
	UNIT *ptPlayer;

	if (UIGetState(11))
		return;
	ptPlayer = UnitGetPlayer();
	if (UIGetState(6))
	{
		if (!StatsUnitGetBaseValue(ptPlayer, 4))
			UIChangeState(6, 1, 0);
	}
	else if (StatsUnitGetBaseValue(ptPlayer, 4) && !UIGetState(2))
		UIChangeState(6, 0, 0);
	if (UIGetState(7))
	{
		if (!StatsUnitGetBaseValue(ptPlayer, 5))
			UIChangeState(7, 1, 0);
	}
	else if (StatsUnitGetBaseValue(ptPlayer, 5) && !UIGetState(4))
		UIChangeState(7, 0, 0);
}

BOOL __fastcall LevelUpTestStatsButton(int nScroll, int nX, int nY)
{
	if (nScroll == 2)
		return nX > gnScreenWidth / 2 + 40 && nX < gnScreenWidth / 2 + 74 && nY > gnScreenHeight - 139 && nY < gnScreenHeight - 102;
	return nX > 40 && nX < 74 && nY > gnScreenHeight - 139 && nY < gnScreenHeight - 102;
}

BOOL __fastcall LevelUpTestSkillsButton(int nScroll, int nX, int nY)
{
	switch (nScroll)
	{
	case 1:
		return nX > gnScreenWidth - gnScreenWidth / 2 - 73 && nX < gnScreenWidth - gnScreenWidth / 2 - 40 && nY > gnScreenHeight - 138 && nY < gnScreenHeight - 102;
	}
	return nX > gnScreenWidth - 73 && nX < gnScreenWidth - 40 && nY > gnScreenHeight - 138 && nY < gnScreenHeight - 102;
}

static __inline BOOL LevelUpTestStatsButtonBar(void)
{
	int nX;
	int nY;

	nX = CursorGetX();
	nY = CursorGetY();
	return nX > 206 && nX < 240 && nY > gnScreenHeight - 42 && nY < gnScreenHeight - 8;
}

static __inline BOOL LevelUpTestSkillsButtonBar(void)
{
	int nX;
	int nY;

	nX = CursorGetX();
	nY = CursorGetY();
	return nX > 563 && nX < 597 && nY > gnScreenHeight - 42 && nY < gnScreenHeight - 8;
}

static __inline void LevelUpDrawStatsButtonBar(D2CELCONTEXT *ptCelContext)
{
	if (LevelUpTestStatsButtonBar() && !UIGetState(9))
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(3986), 221, 550, 0, 1);
	D2GfxScaleDrawCel(ptCelContext, 206, gnScreenHeight - 8, -1, 5, 0);
}

static __inline void LevelUpDrawSkillsButtonBar(D2CELCONTEXT *ptCelContext)
{
	if (LevelUpTestSkillsButtonBar() && !UIGetState(9))
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(3987), 578, 550, 0, 1);
	D2GfxScaleDrawCel(ptCelContext, 563, gnScreenHeight - 8, -1, 5, 0);
}

void __stdcall LevelUpOnStatsLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;
	int nScroll;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (D2GfxGetResolution() == 2 && UIGetState(9))
		return;
	nScroll = ScrollGetSplit();
	if (D2GfxGetResolution() != 2)
	{
		if (LevelUpTestStatsButton(nScroll, nX, nY))
		{
			sgdwListbox1013ddf4 = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			CursorOnButtonDown(ptMsg);
			if (nScroll == 2 && UINPCMenuTestMainMenuUp())
				return;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	else if (LevelUpTestStatsButtonBar())
	{
		sgdwListbox1013ddf4 = 1;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		CursorOnButtonDown(ptMsg);
		if (nScroll == 2 && UINPCMenuTestMainMenuUp())
			return;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
}

void __stdcall LevelUpOnSkillsLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;
	int nScroll;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (D2GfxGetResolution() == 2 && UIGetState(9))
		return;
	nScroll = ScrollGetSplit();
	if (D2GfxGetResolution() != 2)
	{
		if (LevelUpTestSkillsButton(nScroll, nX, nY))
		{
			sgdwListbox1013ddf8 = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			CursorOnButtonDown(ptMsg);
			if (nScroll == 1 && UINPCMenuTestMainMenuUp())
				return;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	else if (LevelUpTestSkillsButtonBar())
	{
		sgdwListbox1013ddf8 = 1;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		CursorOnButtonDown(ptMsg);
		if (nScroll == 1 && UINPCMenuTestMainMenuUp())
			return;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
}

void __stdcall LevelUpOnStatsLButtonUp(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (D2GfxGetResolution() == 2 && UIGetState(9))
		return;
	CursorOnButtonUp(ptMsg);
	if (D2GfxGetResolution() != 2)
	{
		if (sgdwListbox1013ddf4 && LevelUpTestStatsButton(ScrollGetSplit(), nX, nY))
		{
			sgdwListbox1013ddf4 = 0;
			UIChangeState(6, 1, 0);
			UIChangeState(2, 0, 0);
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	else if (sgdwListbox1013ddf4 && LevelUpTestStatsButtonBar())
	{
		sgdwListbox1013ddf4 = 0;
		UIChangeState(2, 0, 0);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgdwListbox1013ddf4 = 0;
	ptMsg->dwHandled = 0;
}

void __stdcall LevelUpOnSkillsLButtonUp(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (D2GfxGetResolution() == 2 && UIGetState(9))
		return;
	CursorOnButtonUp(ptMsg);
	if (D2GfxGetResolution() != 2)
	{
		if (sgdwListbox1013ddf8 && LevelUpTestSkillsButton(ScrollGetSplit(), nX, nY))
		{
			sgdwListbox1013ddf8 = 0;
			UIChangeState(7, 1, 0);
			UIChangeState(4, 0, 0);
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	else if (sgdwListbox1013ddf8 && LevelUpTestSkillsButtonBar())
	{
		sgdwListbox1013ddf8 = 0;
		UIChangeState(4, 0, 0);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgdwListbox1013ddf8 = 0;
	ptMsg->dwHandled = 0;
}

void __fastcall LevelUpDrawStatsButtonOff(void)
{
	D2CELCONTEXT tCelContext;

	if (D2GfxGetResolution() != 2)
		return;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelButton;
	tCelContext.dwFrame = 2;
	LevelUpDrawStatsButtonBar(&tCelContext);
}

void __fastcall LevelUpDrawStatsButton(void)
{
	D2CELCONTEXT tCelContext;
	int nScroll;
	int nX;
	int nWidth, nTextWidth;

	nScroll = ScrollGetSplit();
	if (D2GfxGetResolution() != 2)
	{
		if (nScroll == 3 || UIGetState(2) || UIGetState(22) && UIGetState(1) || UIGetState(22) && UIGetState(4) || UIGetState(12))
		{
			sgdwListbox1013ddf4 = 0;
			return;
		}
	}
	nX = nScroll == 2 ? gnScreenWidth / 2 + 40 : 40;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelSocket;
	tCelContext.dwFrame = 0;
	nWidth = (int)D2CMPCelGetWidth(D2CMPCelContextGetCel(&tCelContext));
	nTextWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(3986));
	if (D2GfxGetResolution() != 2)
	{
		D2WinFontDrawText(D2LangStrGetStringByIndex(3986), nWidth / 2 - nTextWidth / 2 + nX + 1, gnScreenHeight - 142, 0, 0);
		D2GfxScaleDrawCel(&tCelContext, nX, gnScreenHeight - 105, -1, 5, 0);
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelButton;
	if (D2GfxGetResolution() != 2)
	{
		if (sgdwListbox1013ddf4 && LevelUpTestStatsButton(nScroll, CursorGetX(), CursorGetY()))
			tCelContext.dwFrame = 1;
		else
			tCelContext.dwFrame = 0;
	}
	else if (sgdwListbox1013ddf4 && LevelUpTestStatsButtonBar())
		tCelContext.dwFrame = 1;
	else
		tCelContext.dwFrame = 0;
	nWidth = (int)D2CMPCelGetWidth(D2CMPCelContextGetCel(&tCelContext));
	nTextWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(3986));
	if (D2GfxGetResolution() != 2)
		D2GfxScaleDrawCel(&tCelContext, nX + 3, gnScreenHeight - 109, -1, 5, 0);
	else
		LevelUpDrawStatsButtonBar(&tCelContext);
}

void __fastcall LevelUpDrawSkillsButtonOff(void)
{
	D2CELCONTEXT tCelContext;

	if (D2GfxGetResolution() != 2)
		return;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelButton;
	tCelContext.dwFrame = 2;
	LevelUpDrawSkillsButtonBar(&tCelContext);
}

void __fastcall LevelUpDrawSkillsButton(void)
{
	D2CELCONTEXT tCelContext;
	int nScroll;
	int nX;
	int nWidth, nTextWidth;

	nScroll = ScrollGetSplit();
	if (D2GfxGetResolution() != 2)
	{
		if (nScroll == 3 || UIGetState(4) || UIGetState(12) || UIGetState(22) && UIGetState(1))
		{
			sgdwListbox1013ddf8 = 0;
			return;
		}
	}
	nX = nScroll == 1 ? gnScreenWidth - gnScreenWidth / 2 - 73 : gnScreenWidth - 73;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelSocket;
	tCelContext.dwFrame = 0;
	nWidth = (int)D2CMPCelGetWidth(D2CMPCelContextGetCel(&tCelContext));
	nTextWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(3987));
	if (D2GfxGetResolution() != 2)
	{
		D2WinFontDrawText(D2LangStrGetStringByIndex(3987), nWidth / 2 - nTextWidth / 2 + nX + 1, gnScreenHeight - 142, 0, 0);
		D2GfxScaleDrawCel(&tCelContext, nX, gnScreenHeight - 105, -1, 5, 0);
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelButton;
	if (D2GfxGetResolution() != 2)
	{
		if (sgdwListbox1013ddf8 && LevelUpTestSkillsButton(nScroll, CursorGetX(), CursorGetY()))
			tCelContext.dwFrame = 1;
		else
			tCelContext.dwFrame = 0;
	}
	else if (sgdwListbox1013ddf8 && LevelUpTestSkillsButtonBar())
		tCelContext.dwFrame = 1;
	else
		tCelContext.dwFrame = 0;
	nWidth = (int)D2CMPCelGetWidth(D2CMPCelContextGetCel(&tCelContext));
	nTextWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(3987));
	if (D2GfxGetResolution() != 2)
		D2GfxScaleDrawCel(&tCelContext, nX + 3, gnScreenHeight - 109, -1, 5, 0);
	else
		LevelUpDrawSkillsButtonBar(&tCelContext);
}
