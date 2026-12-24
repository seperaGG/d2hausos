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
	ArchiveFreeCel(sghLevelButton);
	ArchiveFreeCel(sghLevelSocket);
}

void __fastcall LevelUpUpdateButtons(void)
{
	UNIT *ptPlayer;

	if (UIGetState(9) || UIGetState(11))
		return;
	ptPlayer = UnitGetPlayer();
	if (UIGetState(6))
	{
		if (!StatsUnitGetBaseValue_ebl(ptPlayer, 4))
			UIChangeState(6, 1, 0);
	}
	else if (StatsUnitGetBaseValue_ebl(ptPlayer, 4) && !UIGetState(2))
		UIChangeState(6, 0, 0);
	if (UIGetState(7))
	{
		if (!StatsUnitGetBaseValue_ebl(ptPlayer, 5))
			UIChangeState(7, 1, 0);
	}
	else if (StatsUnitGetBaseValue_ebl(ptPlayer, 5) && !UIGetState(4))
		UIChangeState(7, 0, 0);
}

BOOL __fastcall LevelUpTestStatsButton(int nScroll, int nX, int nY)
{
	if (nScroll == -160 || nScroll == 0)
		return nX > 40 && nX < 75 && nY > 340 && nY < 375;
	if (nScroll == 160)
		return nX > 360 && nX < 395 && nY > 340 && nY < 375;
	return FALSE;
}

BOOL __fastcall LevelUpTestSkillsButton(int nScroll, int nX, int nY)
{
	switch (nScroll)
	{
	case 0:
	case 160:
		return nX > 565 && nX < 600 && nY > 340 && nY < 375;
	case -160:
		return nX > 245 && nX < 280 && nY > 340 && nY < 375;
	}
	return FALSE;
}

void __stdcall LevelUpOnStatsLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;
	int nScroll;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	nScroll = ScrollGetSplit();
	if (LevelUpTestStatsButton(nScroll, nX, nY))
	{
		sgdwListbox1013ddf4 = 1;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		CursorOnButtonDown(ptMsg);
		if (nScroll == 160 && UINPCMenuTestMainMenuUp())
			return;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else
		ptMsg->dwHandled = 0;
}

void __stdcall LevelUpOnSkillsLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;
	int nScroll;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	nScroll = ScrollGetSplit();
	if (LevelUpTestSkillsButton(nScroll, nX, nY))
	{
		sgdwListbox1013ddf8 = 1;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		CursorOnButtonDown(ptMsg);
		if (nScroll == -160 && UINPCMenuTestMainMenuUp())
			return;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else
		ptMsg->dwHandled = 0;
}

void __stdcall LevelUpOnStatsLButtonUp(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	CursorOnButtonUp(ptMsg);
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
	sgdwListbox1013ddf4 = 0;
	ptMsg->dwHandled = 0;
}

void __stdcall LevelUpOnSkillsLButtonUp(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	CursorOnButtonUp(ptMsg);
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
	sgdwListbox1013ddf8 = 0;
	ptMsg->dwHandled = 0;
}

void __fastcall LevelUpDrawStatsButton(void)
{
	D2CELCONTEXT tCelContext;
	int nScroll;
	int nX;
	int nWidth, nTextWidth;

	nScroll = ScrollGetSplit();
	if (nScroll == 1 || UIGetState(2))
		return;
	if (UIGetState(22) && UIGetState(1))
		return;
	if (UIGetState(22) && UIGetState(4))
		return;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelSocket;
	tCelContext.dwFrame = 0;
	nX = nScroll == 160 ? 360 : 40;
	nWidth = (int)D2CMPCelGetWidth(D2CMPCelContextGetCel(&tCelContext));
	nTextWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(3986));
	D2WinFontDrawText(D2LangStrGetStringByIndex(3986), nWidth / 2 - nTextWidth / 2 + nX + 1, 337, 0, 0);
	D2GfxScaleDrawCel(&tCelContext, nX, 375, -1, 5, 0);
	tCelContext.hCelFile = sghLevelButton;
	if (sgdwListbox1013ddf4 && LevelUpTestStatsButton(nScroll, CursorGetX(), CursorGetY()))
		tCelContext.dwFrame = 1;
	else
		tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, nX + 3, 371, -1, 5, 0);
}

void __fastcall LevelUpDrawSkillsButton(void)
{
	D2CELCONTEXT tCelContext;
	int nScroll;
	int nX;
	int nWidth, nTextWidth;

	nScroll = ScrollGetSplit();
	if (nScroll == 1 || UIGetState(4))
		return;
	if (UIGetState(22) && UIGetState(1))
		return;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelSocket;
	tCelContext.dwFrame = 0;
	nX = nScroll == -160 ? 245 : 565;
	nWidth = (int)D2CMPCelGetWidth(D2CMPCelContextGetCel(&tCelContext));
	nTextWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(3987));
	D2WinFontDrawText(D2LangStrGetStringByIndex(3987), nWidth / 2 - nTextWidth / 2 + nX + 1, 337, 0, 0);
	D2GfxScaleDrawCel(&tCelContext, nX, 375, -1, 5, 0);
	tCelContext.hCelFile = sghLevelButton;
	if (sgdwListbox1013ddf8 && LevelUpTestSkillsButton(nScroll, CursorGetX(), CursorGetY()))
		tCelContext.dwFrame = 1;
	else
		tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, nX + 3, 371, -1, 5, 0);
}
