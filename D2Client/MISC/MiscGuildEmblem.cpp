#include "D2Client.h"

static DWORD sgdwGuildEmblemColor2 = 10;
#pragma pack(push, 1)
static GUILDEMBLEMICON sgatGuildEmblemIcons[33] = { 0 };
static GUILDEMBLEMSWATCH sgatGuildEmblemSwatches[20] = { 0 };
static BYTE sgabGuildEmblemColors1[256] = { 0 };
static BYTE sgabGuildEmblemColors2[256] = { 0 };
static HCELFILE sghGuildEmblemBckg = NULL;
static HCELFILE sghGuildEmblemHilite = NULL;
static HCELFILE sgahGuildEmblems[32] = { 0 };
static BOOL sgfGuildEmblemSet = 0;
static DWORD sgdwGuildEmblemColor1 = 0;
static DWORD sgdwGuildEmblemButton1 = 0;
static DWORD sgdwGuildEmblemButton2 = 0;
static DWORD sgdwGuildEmblem1013d6cc = 0;
static BOOL sgfGuildEmblemColors2 = 0;
static BYTE sgbGuildEmblem1013d6d4 = 0;
static BYTE sgbGuildEmblem1013d6d5 = 0;
#pragma pack(pop)
#define GUILDEMBLEM_LOAD(hCel, pszName) \
	{ if (!(hCel)) (hCel) = UILoadCel(pszName); }

void __cdecl GuildEmblemLoadPictures(void)
{
	GUILDEMBLEM_LOAD(sghGuildEmblemBckg, "Panel\\guildiconbckg");
	GUILDEMBLEM_LOAD(sghGuildEmblemHilite, "Panel\\hilitink");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[0], "Emblems\\icon00a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[1], "Emblems\\icon01a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[2], "Emblems\\icon02a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[3], "Emblems\\icon03a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[4], "Emblems\\icon04a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[5], "Emblems\\icon05a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[6], "Emblems\\icon06a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[7], "Emblems\\icon07a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[8], "Emblems\\icon08a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[9], "Emblems\\icon09a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[10], "Emblems\\icon10a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[11], "Emblems\\icon11a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[12], "Emblems\\icon12a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[13], "Emblems\\icon13a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[14], "Emblems\\icon14a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[15], "Emblems\\icon15a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[16], "Emblems\\icon16a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[17], "Emblems\\icon17a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[18], "Emblems\\icon18a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[19], "Emblems\\icon19a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[20], "Emblems\\icon20a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[21], "Emblems\\icon21a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[22], "Emblems\\icon22a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[23], "Emblems\\icon23a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[24], "Emblems\\icon24a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[25], "Emblems\\icon25a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[26], "Emblems\\icon26a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[27], "Emblems\\icon27a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[28], "Emblems\\icon28a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[29], "Emblems\\icon29a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[30], "Emblems\\icon30a");
	GUILDEMBLEM_LOAD(sgahGuildEmblems[31], "Emblems\\icon31a");
}

HCELFILE __fastcall GuildEmblemGetPicture(BYTE nIcon)
{
	if (nIcon < 1 || nIcon >= 33)
		return sgatGuildEmblemIcons[1].hCelFile;
	return sgatGuildEmblemIcons[nIcon].hCelFile;
}

static void __cdecl GuildEmblemDrawButtons(void);
static void __cdecl GuildEmblemSetHoverTexts(void);
static void __fastcall GuildEmblemDrawHighlight(int nSwatch);
static void __fastcall GuildEmblemSetPlace(int nX, int nY, DWORD dwIcon, BYTE bColor1, BYTE bColor2, DWORD dwDrawn);
static void __cdecl GuildEmblemDrawEmblems(void);

void __fastcall GuildEmblemDrawPicker(void)
{
	D2CELCONTEXT tCelContext;
	int nX, nY;
	int i;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghGuildEmblemBckg;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 0, 256, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 256, 256, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 512, 256, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 0, 480, -1, 5, 0);
	tCelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tCelContext, 256, 480, -1, 5, 0);
	tCelContext.dwFrame = 5;
	D2GfxScaleDrawCel(&tCelContext, 512, 480, -1, 5, 0);
	if (!sgfGuildEmblemSet)
	{
		nX = 214;
		nY = 372;
		for (i = 0; i < 20; i++)
		{
			sgatGuildEmblemSwatches[i].nX = nX;
			sgatGuildEmblemSwatches[i].nY = nY;
			sgatGuildEmblemSwatches[i].dwIndex = (DWORD)i;
			nX += 32;
			sgatGuildEmblemSwatches[i].dwChosenColor2 = 0;
			sgatGuildEmblemSwatches[i].dwChosenColor1 = 0;
			if (i == 9)
			{
				nX = 214;
				nY = 406;
			}
		}
		sgatGuildEmblemSwatches[0].dwChosenColor1 = 1;
		sgatGuildEmblemSwatches[10].dwChosenColor2 = 1;
		sgatGuildEmblemSwatches[0].bColor = 10;
		sgatGuildEmblemSwatches[1].bColor = 96;
		sgatGuildEmblemSwatches[2].bColor = 111;
		sgatGuildEmblemSwatches[3].bColor = 170;
		sgatGuildEmblemSwatches[4].bColor = 32;
		sgatGuildEmblemSwatches[5].bColor = 220;
		sgatGuildEmblemSwatches[6].bColor = 209;
		sgatGuildEmblemSwatches[7].bColor = 149;
		sgatGuildEmblemSwatches[8].bColor = 128;
		sgatGuildEmblemSwatches[9].bColor = 93;
		sgatGuildEmblemSwatches[10].bColor = 5;
		sgatGuildEmblemSwatches[11].bColor = 8;
		sgatGuildEmblemSwatches[12].bColor = 45;
		sgatGuildEmblemSwatches[13].bColor = 59;
		sgatGuildEmblemSwatches[14].bColor = 113;
		sgatGuildEmblemSwatches[15].bColor = 119;
		sgatGuildEmblemSwatches[16].bColor = 138;
		sgatGuildEmblemSwatches[17].bColor = 142;
		sgatGuildEmblemSwatches[18].bColor = 21;
		sgatGuildEmblemSwatches[19].bColor = 172;
		nX = 32;
		nY = 76;
		for (i = 1; i < 33; i++)
		{
			GuildEmblemSetPlace(nX, nY, (DWORD)i, 32, 172, 0);
			nX += 75;
			if (i == 8 || i == 16 || i == 24)
			{
				nX = 32;
				nY += 85;
			}
		}
		sgatGuildEmblemIcons[1].hCelFile = sgahGuildEmblems[0];
		sgatGuildEmblemIcons[2].hCelFile = sgahGuildEmblems[1];
		sgatGuildEmblemIcons[3].hCelFile = sgahGuildEmblems[2];
		sgatGuildEmblemIcons[4].hCelFile = sgahGuildEmblems[3];
		sgatGuildEmblemIcons[5].hCelFile = sgahGuildEmblems[4];
		sgatGuildEmblemIcons[6].hCelFile = sgahGuildEmblems[5];
		sgatGuildEmblemIcons[7].hCelFile = sgahGuildEmblems[6];
		sgatGuildEmblemIcons[8].hCelFile = sgahGuildEmblems[7];
		sgatGuildEmblemIcons[9].hCelFile = sgahGuildEmblems[8];
		sgatGuildEmblemIcons[10].hCelFile = sgahGuildEmblems[9];
		sgatGuildEmblemIcons[11].hCelFile = sgahGuildEmblems[10];
		sgatGuildEmblemIcons[12].hCelFile = sgahGuildEmblems[11];
		sgatGuildEmblemIcons[13].hCelFile = sgahGuildEmblems[12];
		sgatGuildEmblemIcons[14].hCelFile = sgahGuildEmblems[13];
		sgatGuildEmblemIcons[15].hCelFile = sgahGuildEmblems[14];
		sgatGuildEmblemIcons[16].hCelFile = sgahGuildEmblems[15];
		sgatGuildEmblemIcons[17].hCelFile = sgahGuildEmblems[16];
		sgatGuildEmblemIcons[18].hCelFile = sgahGuildEmblems[17];
		sgatGuildEmblemIcons[19].hCelFile = sgahGuildEmblems[18];
		sgatGuildEmblemIcons[20].hCelFile = sgahGuildEmblems[19];
		sgatGuildEmblemIcons[21].hCelFile = sgahGuildEmblems[20];
		sgatGuildEmblemIcons[22].hCelFile = sgahGuildEmblems[21];
		sgatGuildEmblemIcons[23].hCelFile = sgahGuildEmblems[22];
		sgatGuildEmblemIcons[24].hCelFile = sgahGuildEmblems[23];
		sgatGuildEmblemIcons[25].hCelFile = sgahGuildEmblems[24];
		sgatGuildEmblemIcons[26].hCelFile = sgahGuildEmblems[25];
		sgatGuildEmblemIcons[27].hCelFile = sgahGuildEmblems[26];
		sgatGuildEmblemIcons[28].hCelFile = sgahGuildEmblems[27];
		sgatGuildEmblemIcons[29].hCelFile = sgahGuildEmblems[28];
		sgatGuildEmblemIcons[30].hCelFile = sgahGuildEmblems[29];
		sgatGuildEmblemIcons[31].hCelFile = sgahGuildEmblems[30];
		sgatGuildEmblemIcons[32].hCelFile = sgahGuildEmblems[31];
		sgatGuildEmblemIcons[1].bColor1 = sgatGuildEmblemSwatches[0].bColor;
		sgatGuildEmblemIcons[1].bColor2 = sgatGuildEmblemSwatches[10].bColor;
		sgatGuildEmblemIcons[1].dwChosen = 1;
		sgfGuildEmblemSet = TRUE;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghGuildEmblemHilite;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, sgatGuildEmblemSwatches[sgdwGuildEmblemColor1].nX, sgatGuildEmblemSwatches[sgdwGuildEmblemColor1].nY, -1, 5, 0);
	GuildEmblemDrawHighlight((int)sgdwGuildEmblemColor2);
	GuildEmblemDrawEmblems();
	GuildEmblemDrawButtons();
	GuildEmblemSetHoverTexts();
}

static void __cdecl GuildEmblemDrawButtons(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = (sgdwGuildEmblemButton1 != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, 23, 375, -1, 5, 0);
	tCelContext.dwFrame = (sgdwGuildEmblemButton2 != 0) + 16;
	D2GfxScaleDrawCel(&tCelContext, 580, 375, -1, 5, 0);
}

static void __cdecl GuildEmblemSetHoverTexts(void)
{
	int nX, nY;

	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nX >= 23 && nX <= 55 && nY >= 343 && nY <= 375)
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(3402), 38, 340, 0, 1);
	if (nX >= 580 && nX <= 612 && nY >= 343 && nY <= 375)
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(1707), 595, 340, 0, 1);
}

static void __fastcall GuildEmblemDrawHighlight(int nSwatch)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghGuildEmblemHilite;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, sgatGuildEmblemSwatches[nSwatch].nX, sgatGuildEmblemSwatches[nSwatch].nY, -1, 5, 0);
}

static void __fastcall GuildEmblemSetPlace(int nX, int nY, DWORD dwIcon, BYTE bColor1, BYTE bColor2, DWORD dwDrawn)
{
	sgatGuildEmblemIcons[dwIcon].nX = nX;
	sgatGuildEmblemIcons[dwIcon].nY = nY;
	sgatGuildEmblemIcons[dwIcon].dwIcon = dwIcon;
	sgatGuildEmblemIcons[dwIcon].bColor1 = bColor1;
	sgatGuildEmblemIcons[dwIcon].bColor2 = bColor2;
	sgatGuildEmblemIcons[dwIcon].dwChosen = dwDrawn;
	sgatGuildEmblemIcons[dwIcon].field_12 = dwDrawn;
}

static void __cdecl GuildEmblemDrawEmblems(void)
{
	D2CELCONTEXT tCelContext;
	BYTE *pbColors;
	BYTE bColor1, bColor2;
	int nX, nY;
	int i;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	for (i = 1; i < 33; i++)
	{
		if (!sgatGuildEmblemIcons[i].dwChosen)
			continue;
		tCelContext.hCelFile = sgatGuildEmblemIcons[i].hCelFile;
		bColor1 = sgatGuildEmblemIcons[i].bColor1;
		bColor2 = sgatGuildEmblemIcons[i].bColor2;
		nY = sgatGuildEmblemIcons[i].nY;
		nX = sgatGuildEmblemIcons[i].nX;
		if (bColor1 != sgbGuildEmblem1013d6d4 || bColor2 != sgbGuildEmblem1013d6d5)
			sgfGuildEmblemColors2 = sgfGuildEmblemColors2 == 0;
		pbColors = sgfGuildEmblemColors2 ? sgabGuildEmblemColors2 : sgabGuildEmblemColors1;
		pbColors[1] = bColor1;
		pbColors[2] = bColor2;
		D2GfxScaleDrawCel(&tCelContext, nX, nY, -1, 1, pbColors);
	}
}

void __fastcall GuildEmblemDrawChosen(void)
{
	int i;

	for (i = 1; i < 33; i++)
	{
		if (sgatGuildEmblemIcons[i].dwChosen && sgatGuildEmblemIcons[i].bColor1 != 32 && sgatGuildEmblemIcons[i].bColor2 != 172)
			UIGuildStoneDrawEmblem((BYTE)sgatGuildEmblemIcons[i].dwIcon, sgatGuildEmblemIcons[i].bColor1, sgatGuildEmblemIcons[i].bColor2);
	}
}

BOOL __fastcall GuildEmblemIsChosen(void)
{
	return sgdwGuildEmblem1013d6cc != 0;
}

void __stdcall GuildEmblemOnLButtonDown(_PARAMS *ptMsg)
{
	DWORD dwIndex;
	int nX, nY;
	int i, j;

	nX = (WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	for (i = 0; i < 20; i++)
	{
		if (nX <= sgatGuildEmblemSwatches[i].nX || nX >= sgatGuildEmblemSwatches[i].nX + 26 || nY <= sgatGuildEmblemSwatches[i].nY - 26 || nY >= sgatGuildEmblemSwatches[i].nY)
			continue;
		if (i <= 9)
		{
			sgatGuildEmblemSwatches[i].dwChosenColor1 = 1;
			dwIndex = sgatGuildEmblemSwatches[i].dwIndex;
			for (j = 0; j < 20; j++)
			{
				if (sgatGuildEmblemSwatches[j].dwChosenColor1 && dwIndex != sgatGuildEmblemSwatches[j].dwIndex)
					sgatGuildEmblemSwatches[j].dwChosenColor1 = 0;
			}
		}
		else
		{
			sgatGuildEmblemSwatches[i].dwChosenColor2 = 1;
			dwIndex = sgatGuildEmblemSwatches[i].dwIndex;
			for (j = 0; j < 20; j++)
			{
				if (sgatGuildEmblemSwatches[j].dwChosenColor2 && dwIndex != sgatGuildEmblemSwatches[j].dwIndex)
					sgatGuildEmblemSwatches[j].dwChosenColor2 = 0;
			}
		}
	}
	for (i = 1; i < 33; i++)
	{
		if (nX <= sgatGuildEmblemIcons[i].nX || nX >= sgatGuildEmblemIcons[i].nX + 48 || nY <= sgatGuildEmblemIcons[i].nY - 64 || nY >= sgatGuildEmblemIcons[i].nY)
			continue;
		for (j = 1; j < 33; j++)
		{
			if (sgatGuildEmblemIcons[j].field_12)
				sgatGuildEmblemIcons[j].field_12 = 0;
		}
		sgatGuildEmblemIcons[i].dwChosen = 1;
		dwIndex = sgatGuildEmblemIcons[i].dwIcon;
		for (j = 1; j < 33; j++)
		{
			if (sgatGuildEmblemIcons[j].dwChosen && dwIndex != sgatGuildEmblemIcons[j].dwIcon)
			{
				sgatGuildEmblemIcons[j].field_12 = 1;
				sgatGuildEmblemIcons[j].dwChosen = 0;
			}
		}
	}
	if (nX > 23 && nX < 55 && nY > 343 && nY < 375)
		sgdwGuildEmblemButton1 = 1;
	if (nX > 580 && nX < 612 && nY > 343 && nY < 375)
		sgdwGuildEmblemButton2 = 1;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static __inline int GuildEmblemFindPressed(int nRow)
{
	int j;

	if (nRow == 0)
	{
		for (j = 0; j < 10; j++)
		{
			if (sgatGuildEmblemSwatches[j].dwChosenColor1)
				return (int)sgatGuildEmblemSwatches[j].dwIndex;
		}
	}
	else
	{
		for (j = 10; j < 20; j++)
		{
			if (sgatGuildEmblemSwatches[j].dwChosenColor2)
				return (int)sgatGuildEmblemSwatches[j].dwIndex;
		}
	}
	return -1;
}

static __inline DWORD GuildEmblemFindFinished(void)
{
	int i;

	for (i = 1; i < 33; i++)
	{
		if (sgatGuildEmblemIcons[i].dwChosen && sgatGuildEmblemIcons[i].bColor1 != 32 && sgatGuildEmblemIcons[i].bColor2 != 172)
			return sgatGuildEmblemIcons[i].dwIcon;
	}
	return sgatGuildEmblemIcons[1].dwIcon;
}

void __stdcall GuildEmblemOnLButtonUp(_PARAMS *ptMsg)
{
	BYTE bColor;
	DWORD dwIcon;
	int nColor1, nColor2;
	int nX, nY;
	int i, j;

	sgdwGuildEmblemButton1 = 0;
	sgdwGuildEmblemButton2 = 0;
	nX = (WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	for (i = 0; i < 20; i++)
	{
		if (nX <= sgatGuildEmblemSwatches[i].nX || nX >= sgatGuildEmblemSwatches[i].nX + 26 || nY <= sgatGuildEmblemSwatches[i].nY - 26 || nY >= sgatGuildEmblemSwatches[i].nY)
			continue;
		if (i <= 9)
		{
			bColor = sgatGuildEmblemSwatches[i].bColor;
			sgdwGuildEmblemColor1 = sgatGuildEmblemSwatches[i].dwIndex;
			for (j = 1; j < 33; j++)
			{
				if (sgatGuildEmblemIcons[j].dwChosen)
					sgatGuildEmblemIcons[j].bColor1 = bColor;
			}
		}
		else
		{
			sgdwGuildEmblemColor2 = sgatGuildEmblemSwatches[i].dwIndex;
			bColor = sgatGuildEmblemSwatches[i].bColor;
			for (j = 1; j < 33; j++)
			{
				if (sgatGuildEmblemIcons[j].dwChosen)
					sgatGuildEmblemIcons[j].bColor2 = bColor;
			}
		}
	}
	for (i = 1; i < 33; i++)
	{
		if (nX <= sgatGuildEmblemIcons[i].nX || nX >= sgatGuildEmblemIcons[i].nX + 48 || nY <= sgatGuildEmblemIcons[i].nY - 64 || nY >= sgatGuildEmblemIcons[i].nY)
			continue;
		nColor1 = GuildEmblemFindPressed(0);
		nColor2 = GuildEmblemFindPressed(1);
		if (nColor1 != -1)
		{
			bColor = sgatGuildEmblemSwatches[nColor1].bColor;
			for (j = 1; j < 33; j++)
			{
				if (sgatGuildEmblemIcons[j].bColor1 != 32)
					sgatGuildEmblemIcons[j].bColor1 = 32;
			}
			if (sgatGuildEmblemIcons[i].dwChosen)
				sgatGuildEmblemIcons[i].bColor1 = bColor;
		}
		if (nColor2 != -1)
		{
			bColor = sgatGuildEmblemSwatches[nColor2].bColor;
			for (j = 1; j < 33; j++)
			{
				if (sgatGuildEmblemIcons[j].bColor2 != 172)
					sgatGuildEmblemIcons[j].bColor2 = 172;
			}
			if (sgatGuildEmblemIcons[i].dwChosen)
				sgatGuildEmblemIcons[i].bColor2 = bColor;
		}
	}
	if (nX > 23 && nX < 55 && nY > 343 && nY < 375)
	{
		UIChangeState(32, 2, 0);
		UIChangeState(27, 0, 0);
	}
	if (nX > 580 && nX < 612 && nY > 343 && nY < 375)
	{
		dwIcon = GuildEmblemFindFinished();
		UIChangeState(32, 2, 0);
		MsgSendGuildEmblem((BYTE)dwIcon, (BYTE)((BYTE)sgdwGuildEmblemColor1 + 1), (BYTE)((BYTE)sgdwGuildEmblemColor2 - 9));
		sgdwGuildEmblem1013d6cc = 1;
		UIChangeState(27, 0, 0);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall GuildEmblemOnMouseMove(_PARAMS *ptMsg)
{
}

void __stdcall GuildEmblemOnKeyClose(_PARAMS *ptMsg)
{
	UIChangeState(32, 2, 0);
	UIChangeState(27, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall GuildEmblemOnChar(_PARAMS *ptMsg)
{
}

void __cdecl GuildEmblemFreePictures(void)
{
	ArchiveFreeCel(sghGuildEmblemBckg);
	ArchiveFreeCel(sghGuildEmblemHilite);
	ArchiveFreeCel(sgahGuildEmblems[0]);
	ArchiveFreeCel(sgahGuildEmblems[1]);
	ArchiveFreeCel(sgahGuildEmblems[2]);
	ArchiveFreeCel(sgahGuildEmblems[3]);
	ArchiveFreeCel(sgahGuildEmblems[4]);
	ArchiveFreeCel(sgahGuildEmblems[5]);
	ArchiveFreeCel(sgahGuildEmblems[6]);
	ArchiveFreeCel(sgahGuildEmblems[7]);
	ArchiveFreeCel(sgahGuildEmblems[8]);
	ArchiveFreeCel(sgahGuildEmblems[9]);
	ArchiveFreeCel(sgahGuildEmblems[10]);
	ArchiveFreeCel(sgahGuildEmblems[11]);
	ArchiveFreeCel(sgahGuildEmblems[12]);
	ArchiveFreeCel(sgahGuildEmblems[13]);
	ArchiveFreeCel(sgahGuildEmblems[14]);
	ArchiveFreeCel(sgahGuildEmblems[15]);
	ArchiveFreeCel(sgahGuildEmblems[16]);
	ArchiveFreeCel(sgahGuildEmblems[17]);
	ArchiveFreeCel(sgahGuildEmblems[18]);
	ArchiveFreeCel(sgahGuildEmblems[19]);
	ArchiveFreeCel(sgahGuildEmblems[20]);
	ArchiveFreeCel(sgahGuildEmblems[21]);
	ArchiveFreeCel(sgahGuildEmblems[22]);
	ArchiveFreeCel(sgahGuildEmblems[23]);
	ArchiveFreeCel(sgahGuildEmblems[24]);
	ArchiveFreeCel(sgahGuildEmblems[25]);
	ArchiveFreeCel(sgahGuildEmblems[26]);
	ArchiveFreeCel(sgahGuildEmblems[27]);
	ArchiveFreeCel(sgahGuildEmblems[28]);
	ArchiveFreeCel(sgahGuildEmblems[29]);
	ArchiveFreeCel(sgahGuildEmblems[30]);
	ArchiveFreeCel(sgahGuildEmblems[31]);
	sghGuildEmblemBckg = NULL;
	sghGuildEmblemHilite = NULL;
	sgahGuildEmblems[0] = NULL;
	sgahGuildEmblems[1] = NULL;
	sgahGuildEmblems[2] = NULL;
	sgahGuildEmblems[3] = NULL;
	sgahGuildEmblems[4] = NULL;
	sgahGuildEmblems[5] = NULL;
	sgahGuildEmblems[6] = NULL;
	sgahGuildEmblems[7] = NULL;
	sgahGuildEmblems[8] = NULL;
	sgahGuildEmblems[9] = NULL;
	sgahGuildEmblems[10] = NULL;
	sgahGuildEmblems[11] = NULL;
	sgahGuildEmblems[12] = NULL;
	sgahGuildEmblems[13] = NULL;
	sgahGuildEmblems[14] = NULL;
	sgahGuildEmblems[15] = NULL;
	sgahGuildEmblems[16] = NULL;
	sgahGuildEmblems[17] = NULL;
	sgahGuildEmblems[18] = NULL;
	sgahGuildEmblems[19] = NULL;
	sgahGuildEmblems[20] = NULL;
	sgahGuildEmblems[21] = NULL;
	sgahGuildEmblems[22] = NULL;
	sgahGuildEmblems[23] = NULL;
	sgahGuildEmblems[24] = NULL;
	sgahGuildEmblems[25] = NULL;
	sgahGuildEmblems[26] = NULL;
	sgahGuildEmblems[27] = NULL;
	sgahGuildEmblems[28] = NULL;
	sgahGuildEmblems[29] = NULL;
	sgahGuildEmblems[30] = NULL;
	sgahGuildEmblems[31] = NULL;
}
