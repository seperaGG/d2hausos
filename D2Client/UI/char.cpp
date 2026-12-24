#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\UI\\char.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"

#define NUM_DIFFICULTY_LEVELS	3

#include "UI/char.h"

#pragma pack(push, 1)

struct CHARHITHINT
{
 	int			nBoxX;
 	int			nBoxY;
 	int			nTitleX;
 	int			nTitleY;
 	int			nTextX;
 	int			nTextY;
};

#pragma pack(pop)

CHARBLOCK sgtCharBlock =
{
	{
		{ 11, 44, 52, 4057, 6 },
		{ 65, 44, 180, 4058, 11 },
		{ 193, 44, 308, 4059, 11 },
		{ 10, 97, 73, 4060, 9 },
		{ 10, 160, 73, 4062, 10 },
		{ 174, 207, 268, 4064, 8 },
		{ 10, 245, 73, 4066, 9 },
		{ 174, 245, 228, 4067, 8 },
		{ 174, 269, 228, 4068, 5 },
		{ 10, 307, 73, 4069, 7 },
		{ 174, 307, 228, 4070, 5 },
		{ 190, 346, 268, 4071, 5 },
		{ 190, 370, 268, 4072, 5 },
		{ 190, 395, 268, 4073, 10 },
		{ 190, 419, 268, 4074, 7 },
	},
	{ 0 },
	{
		{ 13, 59, 53, 1, 12 },
		{ 67, 59, 180, 1, 13 },
		{ 195, 59, 308, 1, 30 },
		{ 77, 99, 112, 1 },
		{ 77, 161, 112, 1, 2 },
		{ 273, 209, 307, 1, 31 },
		{ 77, 247, 112, 1, 3 },
		{ 232, 246, 267, 0, 11 },
		{ 273, 246, 308, 1, 10 },
		{ 232, 270, 267, 0, 7 },
		{ 273, 270, 308, 1, 6 },
		{ 77, 308, 112, 1, 1 },
		{ 232, 308, 267, 0, 9 },
		{ 273, 308, 308, 1, 8 },
		{ 273, 348, 307, 1, 39 },
		{ 273, 372, 307, 1, 43 },
		{ 273, 396, 307, 1, 41 },
		{ 273, 420, 307, 1, 45 },
	},
	{ 0 },
	{ { 117, 105 }, { 117, 167, 0, 2 }, { 117, 253, 0, 3 }, { 117, 315, 0, 1 } },
};
typedef CHARLABEL T_sgatCharLabels[15];
#define sgatCharLabels (*(T_sgatCharLabels *)((BYTE *)&sgtCharBlock + 0))
typedef CHARSTAT T_sgatCharStats[27];
#define sgatCharStats (*(T_sgatCharStats *)((BYTE *)&sgtCharBlock + 272))
typedef CHARSTATBUTTON T_sgatCharStatButtons[4];
#define sgatCharStatButtons (*(T_sgatCharStatButtons *)((BYTE *)&sgtCharBlock + 816))
static DWORD sgdwChar1013bb60 = 0;
static DWORD sgdwCharUnused1013bb64 = 0;
static DWORD sgdwChar1013bb68 = 0;
static BYTE sgbChar1013bb6c = 0;

static const CHARHITHINT sgatCharHitHints[2] =
{
	{ 154, 115, 159, 128, 159, 140 },
	{ 154, 130, 159, 143, 159, 155 },
};

void __fastcall UICharDrawTextCentered(int nLeft, int nY, int nRight, const WORD *pwszText, DWORD dwColor)
{
	int nSpan;
	int nWidth;

	nSpan = nRight - nLeft + 1;
	nWidth = D2WinFontGetTextWidth(pwszText);
	if (nWidth < nSpan)
		nLeft += (nSpan - nWidth) >> 1;
	D2WinFontDrawText(pwszText, nLeft, nY, dwColor, 0);
}

BOOL __fastcall UICharSplitText(WORD *pwszText, WORD **ppwszSecond)
{
	WORD *pwsz;
	int nLength;
	int i;

	pwsz = pwszText;
	*ppwszSecond = NULL;
	nLength = Unicode::strlen(pwszText);
	for (i = 0; *pwsz; pwsz++, i++)
	{
		if (*pwsz == '\n')
		{
			pwszText[i] = 0;
			if (i >= nLength)
				return FALSE;
			*ppwszSecond = pwsz + 1;
			return TRUE;
		}
	}
	return FALSE;
}

static int __fastcall UICharCalcChanceToHit(int nToHit);

static __inline void UICharDrawStat(UNIT *ptPlayer, const CHARSTAT *ptStat, DWORD *pdwColor, char *szNumber, Unicode *wszNumber, int *pnWidth, int *pnHeight)
{
	const WORD *pwszText;
	UNIT *ptUnit;
	DWORD dwValue;
	DWORD dwBase;
	DWORD dwLevel;
	DWORD dwClass;
	DWORD dwInventory;
	int *pnPenalty;
	int nResist;
	BOOL fSmall;
	DWORD dwFont;

	fSmall = FALSE;
	dwValue = (ptStat->dwUseTotalValue == 1 ? D2CommonOrdinal10497 : D2CommonOrdinal10499)((DWORD)ptPlayer, (DWORD)ptStat->dwStat);
	dwBase = StatsUnitGetBaseValue(ptPlayer, ptStat->dwStat);
	switch (ptStat->dwStat)
	{
	case 7:
		dwValue = StatsUnitCalcMaxHp(ptPlayer);
	case 6:
		if (dwValue != dwBase)
			*pdwColor = 3;
		dwValue >>= 8;
		if (ptStat->dwStat == 6)
		{
			ptUnit = UnitGetPlayer();
			if (ptUnit->eType == 0 && ptUnit->dwMode != 17 && dwValue <= 1)
				dwValue = 1;
		}
		wsprintfA(szNumber, "%ld", dwValue);
		fSmall = TRUE;
		break;
	case 9:
		dwValue = StatsUnitCalcMaxMana(ptPlayer);
	case 8:
		if (dwValue != dwBase)
			*pdwColor = 3;
		dwValue >>= 8;
		wsprintfA(szNumber, "%ld", dwValue);
		fSmall = TRUE;
		break;
	case 11:
		dwValue = StatsUnitCalcMaxStamina(ptPlayer);
		if (StatsUnitGetBonusValue(ptPlayer, 162) || StatsUnitGetBonusValue(ptPlayer, 11))
			*pdwColor = 3;
		dwValue >>= 8;
		wsprintfA(szNumber, "%ld", dwValue);
		fSmall = TRUE;
		break;
	case 10:
		dwValue >>= 8;
		wsprintfA(szNumber, "%ld", dwValue);
		fSmall = TRUE;
		break;
	case 37:
	case 39:
	case 41:
	case 43:
	case 45:
		pnPenalty = (int *)DataTblsGetDifficultyLevel(GameGetDifficulty());
		switch (ptStat->dwStat)
		{
		case 39:
			if (StatsUnitTestFireResistRaised(ptPlayer))
				*pdwColor = 3;
			if (StatsUnitTestFireResistLowered(ptPlayer))
				*pdwColor = 1;
			break;
		case 41:
			if (StatsUnitTestLightResistRaised(ptPlayer))
				*pdwColor = 3;
			if (StatsUnitTestLightResistLowered(ptPlayer))
				*pdwColor = 1;
			break;
		case 43:
			if (StatsUnitTestColdResistRaised(ptPlayer))
				*pdwColor = 3;
			if (StatsUnitTestColdResistLowered(ptPlayer))
				*pdwColor = 1;
			break;
		case 45:
			if (StatsUnitTestPoisonResistRaised(ptPlayer))
				*pdwColor = 3;
			if (StatsUnitTestPoisonResistLowered(ptPlayer))
				*pdwColor = 1;
			break;
		}
		nResist = *pnPenalty + (int)dwValue;
		if (nResist >= 75)
		{
			pwszText = (const WORD *)D2LangStrGetStringByIndex(3992);
			UICharDrawTextCentered(ptStat->nLeft, ptStat->nY, ptStat->nRight, pwszText, *pdwColor);
			*pdwColor = 0;
			return;
		}
		wsprintfA(szNumber, "%ld", nResist);
		break;
	default:
		if (dwValue != dwBase)
			*pdwColor = 3;
		wsprintfA(szNumber, "%ld", dwValue);
		break;
	case 31:
		dwValue = UnitCalcArmorClassWithBonus(ptPlayer);
		if (StatsUnitTestArmorClassRaised(ptPlayer))
			*pdwColor = 3;
		dwInventory = ptPlayer->ptInventory;
		if (INVENTORYFindShieldInHands(dwInventory, 0) && StatsGetState(ptPlayer, 101))
			*pdwColor = 3;
		if (StatsUnitTestArmorClassLowered(ptPlayer))
			*pdwColor = 1;
		wsprintfA(szNumber, "%ld", dwValue);
		if (StrGetUseLanguage() == 6)
			fSmall = TRUE;
		break;
	case 30:
		dwLevel = StatsUnitGetBaseValue(ptPlayer, 12);
		dwClass = ptPlayer->dwClassId;
		if (dwLevel != (DWORD)DataTblsGetMaxLevel(dwClass))
			dwValue = DataTblsGetExperience(dwClass, dwLevel);
	case 13:
		StrFormatUnsigned(wszNumber, dwValue, 128);
		UICharDrawTextCentered(ptStat->nLeft, ptStat->nY, ptStat->nRight, (WORD *)wszNumber, 0);
		*pdwColor = 0;
		return;
	}
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 128);
	wszNumber[127].wChar = 0;
	dwFont = 14;
	if (fSmall)
	{
		if (dwValue >= 1000)
			dwFont = D2WinFontSet(0);
		else
		{
			D2WinFontGetTextSize((WORD *)wszNumber, pnWidth, pnHeight);
			if (*pnWidth >= ptStat->nRight - ptStat->nLeft)
				dwFont = D2WinFontSet(0);
		}
	}
	UICharDrawTextCentered(ptStat->nLeft, ptStat->nY, ptStat->nRight, (WORD *)wszNumber, *pdwColor);
	*pdwColor = 0;
	if (dwFont != 14)
		D2WinFontSet(dwFont);
}

void __fastcall UICharDraw(void)
{
	D2CELCONTEXT tCelContext;
	char szNumber[128];

	int anFactor[NUM_DIFFICULTY_LEVELS];
	UNIT *ptPlayer;
	UNIT *ptUnit;
	DWORD dwColor;
	int nCursorX, nCursorY;
	const WORD *pwszText;
	WORD *pwszSecond;
	const CHARSTATBUTTON *ptButton;
	const CHARLABEL *ptLabel;
	const CHARSTAT *ptStat;
	int nHint;
	int nHitLeft, nHitRight;
	int nHit;
	int nBeHit;
	int nDefence;
	int nToHit;
	int nDifficultyLevel;
	BOOL fOverLeft, fOverRight;
	const char *pszName;
	DWORD dwColumns;
	DWORD dwLevel;
	int nWidth;
	int nHeight;
	int i;

	ptPlayer = UnitGetPlayer();
	memset(&tCelContext, 0, sizeof(tCelContext));
	dwColor = 0;
	tCelContext.hCelFile = sghPanelInvChar;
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
	Unicode wszUnused[50];
	if (nCursorX >= 128 && nCursorX <= 160 && nCursorY >= 388 && nCursorY <= 420)
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), 143, 385, 0, 1);
	if (StatsUnitGetBaseValue(ptPlayer, 4))
	{ char szPoints[12];
		tCelContext.hCelFile = sghPanelSkillPoints;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 3, 364, -1, 5, 0);
		Unicode wszPoints[10];

		D2WinFontSet(6);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4075);
		UICharDrawTextCentered(11, 355, 88, pwszText, 1);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4076);
		UICharDrawTextCentered(11, 363, 88, pwszText, 1);
		wsprintfA(szPoints, "%i", StatsUnitGetBaseValue(ptPlayer, 4));
		D2WinFontSet(1);
		D2LangUnicodewin2Unicode(wszPoints, szPoints, 9);
		UICharDrawTextCentered(92, 360, 127, (WORD *)wszPoints, 0);
	}
	if (StatsUnitGetBaseValue(ptPlayer, 4))
	{
		for (i = 0; i < 4; i++)
		{
			tCelContext.hCelFile = sghLevelSocket;
			tCelContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tCelContext, sgatCharStatButtons[i].nX + 5, sgatCharStatButtons[i].nY + 5, -1, 5, 0);
			tCelContext.hCelFile = sghLevelButton;
			tCelContext.dwFrame = sgatCharStatButtons[i].fPressed != 0;
			D2GfxScaleDrawCel(&tCelContext, sgatCharStatButtons[i].nX + 8, sgatCharStatButtons[i].nY + 1, -1, 5, 0);
		}
	}
	D2WinFontSet(6);
	for (i = 0; i < sizeof(sgatCharLabels) / sizeof(sgatCharLabels[0]); i++)
	{
		Unicode wszLabel[100];

		D2LangUnicodestrncpy((WORD *)wszLabel, (const WORD *)D2LangStrGetStringByIndex(sgatCharLabels[i].wString), 99);
		wszLabel[99].wChar = 0;
		if (UICharSplitText((WORD *)wszLabel, &pwszSecond))
		{
			UICharDrawTextCentered(sgatCharLabels[i].nLeft, sgatCharLabels[i].nY - 4, sgatCharLabels[i].nRight, (WORD *)wszLabel, 0);
			UICharDrawTextCentered(sgatCharLabels[i].nLeft, sgatCharLabels[i].nY + 4, sgatCharLabels[i].nRight, pwszSecond, 0);
		}
		else
			UICharDrawTextCentered(sgatCharLabels[i].nLeft, sgatCharLabels[i].nY, sgatCharLabels[i].nRight, (WORD *)wszLabel, 0);
	}
	UISkillDescDrawSheetSkills();
	D2WinFontSet(0);
	nHitLeft = UICharCalcChanceToHit(UISkillDescCalcSheetRating(TRUE));
	nHitRight = UICharCalcChanceToHit(UISkillDescCalcSheetRating(FALSE));
	ptUnit = UnitGetPlayer();
	nBeHit = 100;
	nDefence = UnitCalcArmorClassWithBonus(ptUnit);
	nDefence += StatsUnitGetValue(ptUnit, 33);
	anFactor[0] = 8;
	anFactor[1] = 14;
	anFactor[2] = 20;
	nDifficultyLevel = GameGetDifficulty();
#line 345
	D2ASSERT(nDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	nToHit = (StatsUnitGetValue(ptUnit, 12) * anFactor[nDifficultyLevel] + 4) * 37 / 160 * 4;
	if (nDefence < 0)
	{
		nToHit -= nDefence;
		nDefence = 0;
	}
	if (nToHit < 0)
	{
		nDefence -= nToHit;
		nToHit = 0;
	}
	if (nToHit || nDefence)
		nBeHit = nToHit * 100 / (nToHit + nDefence);
	{ Unicode wszHint[128];
	UIPartySetHintFrameColorBlack();
	fOverLeft = FALSE;
	fOverRight = FALSE;
	if (nCursorX >= 162 && nCursorX <= 320 && nCursorY >= 146 && nCursorY <= 165)
		fOverLeft = TRUE;
	else if (nCursorX >= 162 && nCursorX <= 320 && nCursorY >= 172 && nCursorY <= 191)
		fOverRight = TRUE;
	if (!nHitLeft)
		fOverLeft = FALSE;
	if (!nHitRight)
		fOverRight = FALSE;
	if (fOverLeft)
	{
		nHit = nHitLeft;
		nHint = 0;
	}
	else if (fOverRight)
	{
		nHit = nHitRight;
		nHint = 1;
	}
	if (fOverLeft || fOverRight)
	{
		if (nHit < 5)
			nHit = 5;
		else if (nHit > 95)
			nHit = 95;
		GfxDrawRect(sgatCharHitHints[nHint].nBoxX, sgatCharHitHints[nHint].nBoxY, 155, 30, sgbChar1013bb6c, 2);
		D2WinFontDrawText((const WORD *)D2LangStrGetStringByIndex(4159), sgatCharHitHints[nHint].nTitleX, sgatCharHitHints[nHint].nTitleY, 0, 0);
		ptUnit = UnitGetPlayer();
		dwLevel = StatsUnitGetValue(ptUnit, 12);
		D2LangUnicodesprintf(128, (WORD *)wszHint, (DWORD)D2LangStrGetStringByIndex(4160), dwLevel, nHit);
		D2WinFontDrawText((WORD *)wszHint, sgatCharHitHints[nHint].nTextX, sgatCharHitHints[nHint].nTextY, 0, 0);
	}
	}
	nHit = nBeHit;
	if (nBeHit < 5)
		nHit = 5;
	else if (nBeHit > 95)
		nHit = 95;
	{ Unicode wszHint[128];
	if (nCursorX >= 173 && nCursorX <= 311 && nCursorY >= 194 && nCursorY <= 213)
	{
		GfxDrawRect(139, 165, 165, 15, sgbChar1013bb6c, 2);
		GfxDrawRect(139, 180, 165, 15, sgbChar1013bb6c, 2);
		ptUnit = UnitGetPlayer();
		dwLevel = StatsUnitGetValue(ptUnit, 12);
		D2LangUnicodesprintf(128, (WORD *)wszHint, (DWORD)D2LangStrGetStringByIndex(4161), dwLevel);
		D2WinFontDrawText((WORD *)wszHint, 144, 177, 0, 0);
		D2LangUnicodesprintf(128, (WORD *)wszHint, (DWORD)D2LangStrGetStringByIndex(4162), nHit);
		D2WinFontDrawText((WORD *)wszHint, 144, 190, 0, 0);
	}
	}
	D2WinFontSet(1);
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = (sgdwChar1013bb68 != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, 128, 420, -1, 5, 0);
	Unicode wszNumber[128];

	if (ptPlayer->eType == 0)
	{
		pwszText = (const WORD *)DataTblsGetCharStats(ptPlayer->dwClassId);
		UICharDrawTextCentered(193, 25, 310, pwszText, 0);
		pszName = RosterGetPlayerName(ptPlayer);
		dwColumns = (DWORD)D2LangUnicodeunicodenwidth(pszName, strlen(pszName)) + 1;
		if (dwColumns > 11)
		{
			if (dwColumns >= 14)
				D2WinFontSet(6);
			else
				D2WinFontSet(0);
		}
		D2LangUnicodewin2Unicode(wszNumber, pszName, 128);
		UICharDrawTextCentered(13, 25, 160, (WORD *)wszNumber, 0);
		D2WinFontSet(1);
	}
	for (i = 0; i < 27; i++)
	{
		ptStat = &sgatCharStats[i];
		UICharDrawStat(ptPlayer, ptStat, &dwColor, szNumber, wszNumber, &nWidth, &nHeight);
	}
}

static inline int UICharClassToHit(UNIT *ptPlayer, int nToHit)
{
	CHARSTATSTXT *ptStats;

	if (ptPlayer->eType == 0)
	{
		ptStats = (CHARSTATSTXT *)DataTblsGetCharStats(ptPlayer->dwClassId);
#line 276
		D2ASSERT(ptStats);
		nToHit = ptStats->ToHitFactor * nToHit / 100;
	}
	return nToHit;
}

static int __fastcall UICharCalcChanceToHit(int nToHit)
{
	int anFactor[NUM_DIFFICULTY_LEVELS];
	UNIT *ptPlayer;
	int nDifficultyLevel;
	int nDefence;
	int nChance;

	if (!nToHit)
		return 0;
	ptPlayer = UnitGetPlayer();
	anFactor[0] = 12;
	anFactor[1] = 13;
	anFactor[2] = 14;
	nDifficultyLevel = GameGetDifficulty();
#line 300
	D2ASSERT(nDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	nDefence = StatsUnitGetValue(ptPlayer, 12) * anFactor[nDifficultyLevel] * 67 / 160;
	nToHit = UICharClassToHit(ptPlayer, nToHit);
	if (nDefence < 0)
	{
		nToHit -= nDefence;
		nDefence = 0;
	}
	if (nToHit < 0)
	{
		nDefence -= nToHit;
		nToHit = 0;
	}
	if (nToHit || nDefence)
	{
		nDefence += nToHit;
		nToHit *= 100;
		nChance = nToHit / nDefence;
		if (nChance < 5)
			return 5;
		if (nChance <= 95)
			return nChance;
	}
	return 95;
}

#define CHAR_OVER_CLOSE(nX, nY) \
	((nX) >= 128 && (nX) <= 160 && (nY) >= 388 && (nY) <= 420)
#define CHAR_OVER_SHEET(nX, nY) \
	((nX) >= 0 && (nX) <= 320 && (nY) >= 0 && (nY) <= 430)
#define CHAR_OVER_BUTTON(ptButton, nX, nY) \
	((nY) > (ptButton)->nY - 22 && (nY) < (ptButton)->nY && (nX) > (ptButton)->nX \
	&& (nX) < (ptButton)->nX + 40)

void __stdcall UICharOnLButtonDown(_PARAMS *ptMsg)
{
	int nX;
	int i;
	int nY;
	UNIT *t60;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (CHAR_OVER_CLOSE(nX, nY))
	{
		sgdwChar1013bb68 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (!CHAR_OVER_SHEET(nX, nY))
	{
		ptMsg->dwHandled = 0;
		return;
	}
	t60 = UnitGetPlayer();
	if (StatsUnitGetBaseValue(t60, 4))
	{
		i = 0; while (i < 4)
		{
			if (CHAR_OVER_BUTTON(&sgatCharStatButtons[i], nX, nY)) {
				sgatCharStatButtons[i].fPressed = 1;
				CursorOnButtonDown(ptMsg);
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SoundInstCreateOrReuse(5, NULL, 0, 0, 0);
				SMsgBreakHandlerChain(ptMsg);
				return; }
			i++;
		} }
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UICharOnLButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nX;
	int nY;
	int nPoints;
	int nCount;
	int i;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	CursorOnButtonUp(ptMsg);
	sgdwChar1013bb68 = 0;
	if (CHAR_OVER_CLOSE(nX, nY))
	{
		UIChangeState(2, 1, 0);
		return;
	}
	if (!CHAR_OVER_SHEET(nX, nY))
	{
		ptMsg->dwHandled = 0;
		return;
	}
	ptPlayer = UnitGetPlayer();
	if (StatsUnitGetBaseValue(ptPlayer, 4))
	{
		for (i = 0; i < 4; i++)
		{
			sgatCharStatButtons[i].fPressed = 0;
			if (CHAR_OVER_BUTTON(&sgatCharStatButtons[i], nX, nY))
			{

				nPoints = StatsUnitGetValue(ptPlayer, 4);
				nCount = GetKeyState(VK_SHIFT) >= 0 ? 1 : nPoints;
				for (nPoints = nCount; nPoints > 0; nPoints--)
					MsgSendCommandWord(58, sgatCharStatButtons[i].wStat);
				GameButtonsClear();
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
		}
	}
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UICharClearNumberBoxUp(void)
{
	sgdwChar1013bb60 = 0;
}

void __fastcall UICharSetNumberBoxUp(void)
{
	sgdwChar1013bb60 = 1;
}

void __fastcall UICharInit(void)
{
	DWORD nLabel;

	for (nLabel = 0; nLabel < 15; nLabel++)
		sgatCharLabels[nLabel].nLength = Unicode::strlen((const WORD *)D2LangStrGetStringByIndex(sgatCharLabels[nLabel].wString));
}

void __fastcall UICharShutdown(void)
{
}
