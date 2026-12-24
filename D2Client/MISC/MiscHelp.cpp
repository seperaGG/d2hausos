#include "D2Client.h"

static HCELFILE sghHelpBorder = { 0 };
static HCELFILE sghHelpWhiteBullet = { 0 };
static HCELFILE sghHelpYellowBullet = { 0 };
static BYTE sgbHelp1013d8f4 = 0;
static BOOL sgfHelpClose = 0;
static BOOL sgfHelpMenuWasOpen = 0;
static BOOL sgfHelpHintHeld = 0;
static BOOL sgfHelpHintOff = 0;
void __stdcall HelpOnLButtonDown(_PARAMS *ptMsg);
void __stdcall HelpOnLButtonUp(_PARAMS *ptMsg);
void __stdcall HelpOnKeyClose(_PARAMS *ptMsg);
void __stdcall HelpOnChar(_PARAMS *ptMsg);
void __stdcall HelpHintOnLButtonDown(_PARAMS *ptMsg);
void __stdcall HelpHintOnLButtonUp(_PARAMS *ptMsg);

#define HelpMsgX(ptMsg)	((int)(WORD)(ptMsg)->dwLParam)
#define HelpMsgY(ptMsg)	((int)((ptMsg)->dwLParam >> 16))

void __fastcall HelpLoadPictures(void)
{
	if (D2GfxGetResolution() == 2)
	{
		if (!sghHelpBorder)
			sghHelpBorder = UILoadCel("Menu\\800helpborder");
		else
		{
			ArchiveFreeCel(sghHelpBorder);
			sghHelpBorder = NULL;
			sghHelpBorder = UILoadCel("Menu\\800helpborder");
		}
	}
	else
	{
		if (sghHelpBorder)
		{
			ArchiveFreeCel(sghHelpBorder);
			sghHelpBorder = NULL;
		}
		sghHelpBorder = UILoadCel("Menu\\helpborder");
	}
	if (!sghHelpWhiteBullet)
		sghHelpWhiteBullet = UILoadCel("Menu\\helpwhitebullet");
	if (!sghHelpYellowBullet)
		sghHelpYellowBullet = UILoadCel("Menu\\helpyellowbullet");
}

int __fastcall HelpCalcCenteredX(DWORD dwString, int nX)
{

	Unicode wszText[100];

	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	nX -= D2WinFontGetTextWidth(wszText) / 2;
	return nX;
}

void __fastcall HelpDrawBackground(void)
{
	BYTE bColor;

	bColor = UIPartySetHintFrameColorBlack();
	bColor = sgbHelp1013d8f4;
	GfxDrawRect(0, 0, gnScreenWidth, gnScreenHeight - 49, bColor, 1);
}

#define HELP_TEXT(dwString, nX, nY) \
	D2WinFontDrawText(D2LangStrGetStringByIndex(dwString), nX, nY, 0, 0)

#define HELP_LINE(nX, nY1, nY2) \
	{ \
		D2GfxScaleDrawLine(nX, nY1, nX, nY2, 255, 255); \
		D2GfxScaleDrawLine((nX) + 1, nY1, (nX) + 1, nY2, 255, 255); \
	}

void __fastcall HelpDrawBorder(void);
void __fastcall HelpDrawYellowBullets(void);
void __fastcall HelpDrawWhiteBullets(void);
void __fastcall HelpDrawTexts800(void);
static void __fastcall HelpDrawTexts(void);
void __fastcall HelpDrawCloseButton(void);

static void __fastcall HelpDrawBorder800(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpBorder;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 0, 256, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 0, 512, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 66, 20, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 322, 20, -1, 5, 0);
	tCelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tCelContext, 535, 256, -1, 5, 0);
	tCelContext.dwFrame = 5;
	D2GfxScaleDrawCel(&tCelContext, 780, 256, -1, 5, 0);
	tCelContext.dwFrame = 6;
	D2GfxScaleDrawCel(&tCelContext, 780, 512, -1, 5, 0);
}

static void __fastcall HelpDrawWhiteBullets800(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpWhiteBullet;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 55, 535, -1, 5, 0);
	HELP_LINE(58, 486, 532);
	D2GfxScaleDrawCel(&tCelContext, 130, 564, -1, 5, 0);
	HELP_LINE(133, 445, 561);
	D2GfxScaleDrawCel(&tCelContext, 217, 575, -1, 5, 0);
	HELP_LINE(220, 375, 572);
	D2GfxScaleDrawCel(&tCelContext, 260, 585, -1, 5, 0);
	HELP_LINE(263, 526, 582);
	D2GfxScaleDrawCel(&tCelContext, 310, 585, -1, 5, 0);
	HELP_LINE(313, 486, 582);
	D2GfxScaleDrawCel(&tCelContext, 365, 565, -1, 5, 0);
	HELP_LINE(368, 525, 562);
	D2GfxScaleDrawCel(&tCelContext, 445, 540, -1, 5, 0);
	HELP_LINE(448, 451, 537);
	D2GfxScaleDrawCel(&tCelContext, 530, 569, -1, 5, 0);
	HELP_LINE(533, 525, 566);
	D2GfxScaleDrawCel(&tCelContext, 572, 575, -1, 5, 0);
	HELP_LINE(575, 375, 572);
	D2GfxScaleDrawCel(&tCelContext, 670, 564, -1, 5, 0);
	HELP_LINE(673, 445, 561);
	D2GfxScaleDrawCel(&tCelContext, 740, 535, -1, 5, 0);
	HELP_LINE(743, 486, 532);
}

void __fastcall HelpDrawScreen(void)
{
	if (!UIGetState(21))
	{
		UIChangeState(21, 0, 0);
		sgfHelpMenuWasOpen = TRUE;
	}
	if (D2GfxGetResolution() == 2)
	{
		HelpDrawBorder800();
		HelpDrawCloseButton();
		HelpDrawYellowBullets();
		HelpDrawWhiteBullets800();
		HelpDrawTexts800();
	}
	else
	{
		HelpDrawBorder();
		HelpDrawCloseButton();
		HelpDrawYellowBullets();
		HelpDrawWhiteBullets();
		HelpDrawTexts();
	}
}

void __fastcall HelpDrawBorder(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpBorder;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 0, 256, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 256, 256, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 0, gnScreenHeight - 48, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 256, gnScreenHeight - 48, -1, 5, 0);
	tCelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tCelContext, 320, 256, -1, 5, 0);
	tCelContext.dwFrame = 5;
	D2GfxScaleDrawCel(&tCelContext, 576, 256, -1, 5, 0);
	tCelContext.dwFrame = 6;
	D2GfxScaleDrawCel(&tCelContext, 320, gnScreenHeight - 48, -1, 5, 0);
	tCelContext.dwFrame = 7;
	D2GfxScaleDrawCel(&tCelContext, 576, gnScreenHeight - 48, -1, 5, 0);
}

void __fastcall HelpDrawYellowBullets(void)
{
	D2CELCONTEXT tCelContext;
	int nY;
	int i;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpYellowBullet;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	nY = 73;
	for (i = 8; i; i--)
	{
		D2GfxScaleDrawCel(&tCelContext, 104, nY, -1, 5, 0);
		nY += 20;
	}
}

void __fastcall HelpDrawWhiteBullets(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghHelpWhiteBullet;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 51, 414, -1, 5, 0);
	HELP_LINE(54, 365, 411);
	D2GfxScaleDrawCel(&tCelContext, 127, 444, -1, 5, 0);
	HELP_LINE(130, 325, 441);
	D2GfxScaleDrawCel(&tCelContext, 178, 464, -1, 5, 0);
	HELP_LINE(181, 405, 461);
	D2GfxScaleDrawCel(&tCelContext, 227, 464, -1, 5, 0);
	HELP_LINE(230, 365, 461);
	D2GfxScaleDrawCel(&tCelContext, 284, 445, -1, 5, 0);
	HELP_LINE(287, 405, 442);
	D2GfxScaleDrawCel(&tCelContext, 350, 415, -1, 5, 0);
	HELP_LINE(353, 325, 411);
	D2GfxScaleDrawCel(&tCelContext, 445, 450, -1, 5, 0);
	HELP_LINE(448, 405, 446);
	D2GfxScaleDrawCel(&tCelContext, 503, 445, -1, 5, 0);
	HELP_LINE(506, 325, 441);
	D2GfxScaleDrawCel(&tCelContext, 582, 415, -1, 5, 0);
	HELP_LINE(585, 365, 411);
}

void __fastcall HelpDrawTexts800(void)
{
	DWORD dwFont;
	int nX;

	D2WinFontDrawText(D2LangStrGetStringByIndex(4198), HelpCalcCenteredX(4198, 380), 17, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4144), HelpCalcCenteredX(4144, 701), 73, 0, 0);
	dwFont = D2WinFontSet(5);
	Unicode wszKey1[100];
	D2LangUnicodesprintf(100, wszKey1, D2LangStrGetStringByIndex(4199), UICmdTblFormatKeyName(34, 1));
	D2WinFontDrawText(wszKey1, 117, 78, 0, 0);
	Unicode wszKey2[100];
	D2LangUnicodesprintf(100, wszKey2, D2LangStrGetStringByIndex(4200), UICmdTblFormatKeyName(37, 1));
	D2WinFontDrawText(wszKey2, 117, 98, 0, 0);
	Unicode wszKey3[100];
	D2LangUnicodesprintf(100, wszKey3, D2LangStrGetStringByIndex(4201), UICmdTblFormatKeyName(36, 1));
	D2WinFontDrawText(wszKey3, 117, 118, 0, 0);
	Unicode wszKey4[100];
	D2LangUnicodesprintf(100, wszKey4, D2LangStrGetStringByIndex(4202), UICmdTblFormatKeyName(7, 1));
	D2WinFontDrawText(wszKey4, 117, 138, 0, 0);
	HELP_TEXT(4203, 117, 158);
	HELP_TEXT(4204, 117, 178);
	HELP_TEXT(4205, 117, 198);
	Unicode wszKey5[100];
	D2LangUnicodesprintf(100, wszKey5, D2LangStrGetStringByIndex(4206), UICmdTblFormatKeyName(6, 1));
	D2WinFontDrawText(wszKey5, 117, 218, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4207), HelpCalcCenteredX(4207, 59), 481, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4208), HelpCalcCenteredX(4208, 134), 410, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4209), HelpCalcCenteredX(4209, 134), 425, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4210), HelpCalcCenteredX(4210, 134), 440, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(3986), HelpCalcCenteredX(3986, 222), 375, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4212), HelpCalcCenteredX(4212, 264), 506, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4213), HelpCalcCenteredX(4213, 264), 521, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4214), HelpCalcCenteredX(4214, 314), 481, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4215), HelpCalcCenteredX(4215, 369), 505, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4216), HelpCalcCenteredX(4216, 369), 520, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4217), HelpCalcCenteredX(4217, 449), 401, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4218), HelpCalcCenteredX(4218, 449), 416, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4219), HelpCalcCenteredX(4219, 449), 431, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4220), HelpCalcCenteredX(4220, 449), 446, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4221), HelpCalcCenteredX(4221, 534), 520, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(3987), HelpCalcCenteredX(3987, 572), 375, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4211), HelpCalcCenteredX(4211, 674), 410, 0, 0);
	nX = HelpCalcCenteredX(4209, 674);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4209), nX, 425, 0, 0);
	nX = HelpCalcCenteredX(4210, 674);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4210), nX, 440, 0, 0);
	nX = HelpCalcCenteredX(4222, 744);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4222), nX, 481, 0, 0);
	D2WinFontSet(dwFont);
}

static void __fastcall HelpDrawTexts(void)
{
	DWORD dwFont;
	int nX;

	D2WinFontDrawText(D2LangStrGetStringByIndex(4198), HelpCalcCenteredX(4198, 305), 17, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4144), HelpCalcCenteredX(4144, 541), 73, 0, 0);
	dwFont = D2WinFontSet(5);
	Unicode wszKey1[100];
	D2LangUnicodesprintf(100, wszKey1, D2LangStrGetStringByIndex(4199), UICmdTblFormatKeyName(34, 1));
	D2WinFontDrawText(wszKey1, 117, 78, 0, 0);
	Unicode wszKey2[100];
	D2LangUnicodesprintf(100, wszKey2, D2LangStrGetStringByIndex(4200), UICmdTblFormatKeyName(37, 1));
	D2WinFontDrawText(wszKey2, 117, 98, 0, 0);
	Unicode wszKey3[100];
	D2LangUnicodesprintf(100, wszKey3, D2LangStrGetStringByIndex(4201), UICmdTblFormatKeyName(36, 1));
	D2WinFontDrawText(wszKey3, 117, 118, 0, 0);
	Unicode wszKey4[100];
	D2LangUnicodesprintf(100, wszKey4, D2LangStrGetStringByIndex(4202), UICmdTblFormatKeyName(7, 1));
	D2WinFontDrawText(wszKey4, 117, 138, 0, 0);
	HELP_TEXT(4203, 117, 158);
	HELP_TEXT(4204, 117, 178);
	HELP_TEXT(4205, 117, 198);
	Unicode wszKey5[100];
	D2LangUnicodesprintf(100, wszKey5, D2LangStrGetStringByIndex(4206), UICmdTblFormatKeyName(6, 1));
	D2WinFontDrawText(wszKey5, 117, 218, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4207), HelpCalcCenteredX(4207, 55), 360, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4208), HelpCalcCenteredX(4208, 131), 290, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4209), HelpCalcCenteredX(4209, 131), 305, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4210), HelpCalcCenteredX(4210, 131), 320, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4212), HelpCalcCenteredX(4212, 182), 385, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4213), HelpCalcCenteredX(4213, 182), 400, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4214), HelpCalcCenteredX(4214, 231), 360, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4215), HelpCalcCenteredX(4215, 288), 385, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4216), HelpCalcCenteredX(4216, 288), 400, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4217), HelpCalcCenteredX(4217, 354), 275, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4218), HelpCalcCenteredX(4218, 354), 290, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4219), HelpCalcCenteredX(4219, 354), 305, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4220), HelpCalcCenteredX(4220, 354), 320, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4221), HelpCalcCenteredX(4221, 449), 400, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4211), HelpCalcCenteredX(4211, 507), 290, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4209), HelpCalcCenteredX(4209, 507), 305, 0, 0);
	nX = HelpCalcCenteredX(4210, 507);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4210), nX, 320, 0, 0);
	nX = HelpCalcCenteredX(4222, 586);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4222), nX, 360, 0, 0);
	D2WinFontSet(dwFont);
}

void __fastcall HelpDrawCloseButton(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = (sgfHelpClose != 0) + 10;
	if (D2GfxGetResolution() == 2)
		D2GfxScaleDrawCel(&tCelContext, 685, 56, -1, 5, 0);
	else
		D2GfxScaleDrawCel(&tCelContext, 525, 56, -1, 5, 0);
}

void __fastcall HelpFreePictures(void)
{
	if (sghHelpBorder)
	{
		ArchiveFreeCel(sghHelpBorder);
		sghHelpBorder = NULL;
	}
	if (sghHelpWhiteBullet)
	{
		ArchiveFreeCel(sghHelpWhiteBullet);
		sghHelpWhiteBullet = NULL;
	}
	if (sghHelpYellowBullet)
	{
		ArchiveFreeCel(sghHelpYellowBullet);
		sghHelpYellowBullet = NULL;
	}
}

void __stdcall HelpOnLButtonDown(_PARAMS *ptMsg)
{
	int nX = HelpMsgX(ptMsg);
	int nY = HelpMsgY(ptMsg);

	if (D2GfxGetResolution() == 2)
	{
		if (nX >= 685 && nX <= 717 && nY >= 24 && nY <= 56)
		{
			sgfHelpClose = TRUE;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	else if (nX >= 525 && nX <= 557 && nY >= 24 && nY <= 56)
	{
		sgfHelpClose = TRUE;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall HelpOnLButtonUp(_PARAMS *ptMsg)
{
	int nX = HelpMsgX(ptMsg);
	int nY = HelpMsgY(ptMsg);

	if (sgfHelpClose)
	{
		if (D2GfxGetResolution() == 2)
		{
			if (nX >= 685 && nX <= 717 && nY >= 24 && nY <= 56)
			{
				UIChangeState(33, 2, 0);
				HelpCloseMenu();
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
		}
		else if (nX >= 525 && nX <= 557 && nY >= 24 && nY <= 56)
		{
			UIChangeState(33, 2, 0);
			HelpCloseMenu();
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	sgfHelpClose = FALSE;
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall HelpOnKeyClose(_PARAMS *ptMsg)
{
	UIChangeState(33, 1, 0);
	HelpCloseMenu();
}

void __stdcall HelpOnChar(_PARAMS *ptMsg)
{
}

void __fastcall HelpCloseMenu(void)
{
	if (sgfHelpMenuWasOpen)
	{
		UIChangeState(21, 1, 0);
		sgfHelpMenuWasOpen = FALSE;
	}
}

void __fastcall HelpDrawHint(void)
{
	DWORD dwHelp;
	D2CELCONTEXT tCelContext;
	int nWidth;
	int i;

	if (UIGetState(4) || UIGetState(3) || UIGetState(1) || UIGetState(12) || UIGetState(23) || UIGetState(25))
	{
		sgfHelpHintOff = TRUE;
		return;
	}
	sgfHelpHintOff = FALSE;
	if (SRegLoadValue("Diablo II", "Help Menu", 1, &dwHelp) && dwHelp)
	{
		UIChangeState(34, 1, 0);
		return;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	Unicode wszText[200];
	Unicode wszKey[30];
	Unicode::strcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4177));
	if (UICmdTblFindKey(6, 1) != 65535)
	{
		for (i = 0; i < 15; i++)
			((DWORD *)wszKey)[i] = 0;
		D2LangUnicodesprintf(30, wszKey, (const WORD *)D2LangStrGetStringByIndex(4178), UICmdTblFormatKeyShortName(6, 1));
		Unicode::strcat(wszText, wszKey);
	}
	if (UICmdTblFindKey(6, 0) != 65535)
	{
		for (i = 0; i < 15; i++)
			((DWORD *)wszKey)[i] = 0;
		D2LangUnicodesprintf(30, wszKey, (const WORD *)D2LangStrGetStringByIndex(4178), UICmdTblFormatKeyShortName(6, 0));
		Unicode::strcat(wszText, wszKey);
	}
	nWidth = D2WinFontGetTextWidth(wszText);
	D2WinFontDrawText(wszText, gnScreenWidth - 58 - nWidth / 2, gnScreenHeight - 197, 0, 0);
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelSocket;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 75, gnScreenHeight - 160, -1, 5, 0);
	tCelContext.hCelFile = sghLevelButton;
	tCelContext.dwFrame = sgfHelpHintHeld != 0;
	D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 72, gnScreenHeight - 164, -1, 5, 0);
}

static __inline BOOL HelpCursorOnHint(int nLeft, int nBottom)
{
	int nX = (int)CursorGetX();
	int nY = (int)CursorGetY();

	return nX >= nLeft && nX <= nLeft + 35 && nY >= nBottom - 36 && nY <= nBottom;
}

void __stdcall HelpHintOnLButtonDown(_PARAMS *ptMsg)
{
	if (!sgfHelpHintOff && HelpCursorOnHint(gnScreenWidth - 75, gnScreenHeight - 160))
	{
		sgfHelpHintHeld = TRUE;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}

void __stdcall HelpHintOnLButtonUp(_PARAMS *ptMsg)
{
	if (!sgfHelpHintOff && HelpCursorOnHint(gnScreenWidth - 75, gnScreenHeight - 160))
	{
		UIChangeState(34, 1, 0);
		UIChangeState(33, 2, 0);
		SRegSaveValue("Diablo II", "Help Menu", 1, 1);
		sgfHelpHintHeld = FALSE;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}
