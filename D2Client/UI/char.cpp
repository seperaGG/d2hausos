#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\char.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"

#define NUM_DIFFICULTY_LEVELS	3

#include "UI/char.h"

extern int gnUiPanelX;
extern int gnUiPanelY;

int __fastcall SelectGetMonsterClass(void);
int __fastcall SelectGetLiveMonsterClass(void);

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

static CHARLABEL sgatCharLabels[15] =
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
};
static CHARSTAT sgatCharStats[18] =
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
};
static CHARSTATBUTTON sgatCharStatButtons[4] = { { 117, 105 }, { 117, 167, 0, 2 }, { 117, 253, 0, 3 }, { 117, 315, 0, 1 } };
static DWORD sgdwChar1013bb60 = 0;
static DWORD sgdwCharUnused1013bb64 = 0;
static DWORD sgdwChar1013bb68 = 0;
static BYTE sgbChar1013bb6c = 0;

#define CHAR_X(x)	((x) + gnUiPanelX)
#define CHAR_Y(y)	((y) + gnScreenHeight + gnUiPanelY - 480)

static const CHARHITHINT sgatCharHitHints[2] =
{
	{ 154, 115, 159, 128, 159, 140 },
	{ 154, 130, 159, 143, 159, 155 },
};

void __fastcall UICharShutdown(void)
{
}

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

static inline void UICharDrawHitHint(int nCursorX, int nCursorY, int nHitLeft, int nHitRight)
{
	Unicode wszHint[128];
	MONSTATS *ptStats;
	int nHint;
	int nClass;
	int nHit;
	BOOL fOverLeft, fOverRight;
	int nX, nY;

	UIPartySetHintFrameColorBlack();
	fOverLeft = FALSE;
	fOverRight = FALSE;
	if (nCursorX >= CHAR_X(162) && nCursorX <= CHAR_X(320) && nCursorY >= CHAR_Y(146) && nCursorY <= CHAR_Y(165))
		fOverLeft = TRUE;
	else if (nCursorX >= CHAR_X(162) && nCursorX <= CHAR_X(320) && nCursorY >= CHAR_Y(172) && nCursorY <= CHAR_Y(191))
		fOverRight = TRUE;
	if (!nHitLeft)
		fOverLeft = FALSE;
	if (!nHitRight)
		fOverRight = FALSE;
	if (fOverLeft)
	{
		nHint = 0;
		nHit = nHitLeft;
	}
	else if (fOverRight)
	{
		nHint = 1;
		nHit = nHitRight;
	}
	else
		return;
	{
		if (nHit < 5)
			nHit = 5;
		else if (nHit > 95)
			nHit = 95;
		GfxDrawRect(CHAR_X(sgatCharHitHints[nHint].nBoxX), CHAR_Y(sgatCharHitHints[nHint].nBoxY), 155, 30, sgbChar1013bb6c, 2);
		nX = CHAR_X(sgatCharHitHints[nHint].nTitleX);
		nY = CHAR_Y(sgatCharHitHints[nHint].nTitleY);
		D2WinFontDrawText((const WORD *)D2LangStrGetStringByIndex(4159), nX, nY, 0, 0);
		nClass = SelectGetMonsterClass();
		ptStats = (MONSTATS *)MonsterTblsGetStats(nClass);
#line 237
		D2ASSERT(ptStats);
		Unicode::sprintf(128, wszHint, (const Unicode *)D2LangStrGetStringByIndex(10102), ptStats->awName, nHit);
		D2WinFontDrawText((WORD *)wszHint, CHAR_X(sgatCharHitHints[nHint].nTextX), CHAR_Y(sgatCharHitHints[nHint].nTextY), 0, 0);
	}
}

static inline void UICharDrawBeHitHint(int nCursorX, int nCursorY, int nBeHit)
{
	UNIT *ptPlayer;
	MONSTATS *ptStats;
	int nHit;
	int nBlock;

	nHit = nBeHit;
	if (nBeHit < 5)
		nHit = 5;
	else if (nBeHit > 95)
		nHit = 95;
	Unicode wszHint[128];
	if (nCursorX >= CHAR_X(173) && nCursorX <= CHAR_X(311) && nCursorY >= CHAR_Y(194) && nCursorY <= CHAR_Y(213))
	{
		ptPlayer = UnitGetPlayer();
		nBlock = UnitCalcBlockChance(ptPlayer);
		ptStats = (MONSTATS *)MonsterTblsGetStats(SelectGetLiveMonsterClass());
#line 272
		D2ASSERT(ptStats);
		if (nBlock)
			Unicode::sprintf(128, wszHint, (const Unicode *)D2LangStrGetStringByIndex(10104), nBlock, nHit, ptStats->awName, nHit);
		else
			Unicode::sprintf(128, wszHint, (const Unicode *)D2LangStrGetStringByIndex(10103), ptStats->awName, nHit);
		D2WinFontDrawBoxedText((WORD *)wszHint, CHAR_X(139), CHAR_Y(165), sgbChar1013bb6c, 2, 0);
	}
}

static inline int UICharCalcChanceToBeHit(void)
{
	UNIT *ptUnit;
	MONSTATS *ptStats;
	int nBeHit;
	int nDefence;
	int nToHit;
	int nDifficultyLevel;
	int nMonsterLevel;

	ptUnit = UnitGetPlayer();
	nBeHit = 100;
	nDefence = UnitCalcArmorClassWithBonus(ptUnit);
	nDefence += StatsUnitGetValue(ptUnit, 33);
	nDifficultyLevel = GameGetDifficulty();
#line 373
	D2ASSERT(nDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	ptStats = (MONSTATS *)MonsterTblsGetStats(SelectGetLiveMonsterClass());
#line 378
	D2ASSERT(ptStats);
	nToHit = ptStats->A1ToHit[nDifficultyLevel];
	if (!nToHit)
		nToHit = ptStats->A2ToHit[nDifficultyLevel];
	if (!nToHit)
		nToHit = ptStats->S1ToHit[nDifficultyLevel];
	nToHit *= 4;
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
	nMonsterLevel = ptStats->Level[nDifficultyLevel];
	nBeHit = nBeHit * nMonsterLevel * 2 / (StatsUnitGetValue(ptUnit, 12) + nMonsterLevel);
	return nBeHit;
}

void __fastcall UICharDraw(void)
{
	D2CELCONTEXT tCelContext;
	char szNumber[128];

	UNIT *ptPlayer;
	DWORD dwColor;
	int nCursorX, nCursorY;
	const WORD *pwszText;
	WORD *pwszSecond;
	int nHitLeft, nHitRight;
	int nBeHit;
	const char *pszName;
	DWORD dwColumns;
	int nLength;
	int nWidth;
	int nHeight;
	int nX, nY;
	int nRight;
	UNIT *ptUnit;
	DWORD dwValue;
	DWORD dwBase;
	DWORD dwLevel;
	DWORD dwClass;
	DWORD dwInventory;
	int *pnPenalty;
	int nResist;
	int nMaxResist;
	int nCap;
	BOOL fSmall;
	BOOL fDrawn;
	DWORD dwFont;
	int i;

	ptPlayer = UnitGetPlayer();
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	dwColor = 0;
	tCelContext.hCelFile = sghPanelInvChar;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, CHAR_Y(256), -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, CHAR_X(256), CHAR_Y(256), -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, CHAR_Y(432), -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, CHAR_X(256), CHAR_Y(432), -1, 5, 0);
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	Unicode wszUnused[50];
	if (nCursorX >= CHAR_X(128) && nCursorX <= CHAR_X(160) && nCursorY >= CHAR_Y(388) && nCursorY <= CHAR_Y(420))
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), CHAR_X(143), CHAR_Y(385), 0, 1);
	if (StatsUnitGetBaseValue(ptPlayer, 4))
	{ char szPoints[10];
		tCelContext.hCelFile = sghPanelSkillPoints;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, CHAR_X(3), CHAR_Y(364), -1, 5, 0);
		Unicode wszPoints[10];

		D2WinFontSet(6);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4075);
		UICharDrawTextCentered(CHAR_X(11), CHAR_Y(355), CHAR_X(88), pwszText, 1);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4076);
		UICharDrawTextCentered(CHAR_X(11), CHAR_Y(363), CHAR_X(88), pwszText, 1);
		wsprintfA(szPoints, "%i", StatsUnitGetBaseValue(ptPlayer, 4));
		D2WinFontSet(1);
		D2LangUnicodewin2Unicode(wszPoints, szPoints, 9);
		UICharDrawTextCentered(CHAR_X(92), CHAR_Y(360), CHAR_X(127), (WORD *)wszPoints, 0);
	}
	if (StatsUnitGetBaseValue(ptPlayer, 4))
	{
		for (i = 0; i < 4; i++)
		{
			tCelContext.hCelFile = sghLevelSocket;
			nX = CHAR_X(sgatCharStatButtons[i].nX);
			nY = CHAR_Y(sgatCharStatButtons[i].nY);
			tCelContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tCelContext, nX + 5, nY + 5, -1, 5, 0);
			tCelContext.hCelFile = sghLevelButton;
			tCelContext.dwFrame = sgatCharStatButtons[i].fPressed != 0;
			D2GfxScaleDrawCel(&tCelContext, nX + 8, nY + 1, -1, 5, 0);
		}
	}
	D2WinFontSet(6);
	for (i = 0; i < sizeof(sgatCharLabels) / sizeof(sgatCharLabels[0]); i++)
	{
		Unicode wszLabel[100];

		D2LangUnicodestrncpy((WORD *)wszLabel, (const WORD *)D2LangStrGetStringByIndex(sgatCharLabels[i].wString), 99);
		wszLabel[99].wChar = 0;
		nX = CHAR_X(sgatCharLabels[i].nLeft);
		nRight = CHAR_X(sgatCharLabels[i].nRight);
		nY = CHAR_Y(sgatCharLabels[i].nY);
		if (UICharSplitText((WORD *)wszLabel, &pwszSecond))
		{
			UICharDrawTextCentered(nX, nY - 4, nRight, (WORD *)wszLabel, 0);
			UICharDrawTextCentered(nX, nY + 4, nRight, pwszSecond, 0);
		}
		else
			UICharDrawTextCentered(nX, nY, nRight, (WORD *)wszLabel, 0);
	}
	UISkillDescDrawSheetSkills();
	D2WinFontSet(0);
	nHitLeft = UICharCalcChanceToHit(UISkillDescCalcSheetRating(TRUE));
	nHitRight = UICharCalcChanceToHit(UISkillDescCalcSheetRating(FALSE));
	nBeHit = UICharCalcChanceToBeHit();
	UICharDrawHitHint(nCursorX, nCursorY, nHitLeft, nHitRight);
	UICharDrawBeHitHint(nCursorX, nCursorY, nBeHit);
	D2WinFontSet(1);
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = (sgdwChar1013bb68 != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, CHAR_X(128), CHAR_Y(420), -1, 5, 0);
	Unicode wszNumber[128];

	if (ptPlayer->eType == 0)
	{
		pwszText = (const WORD *)DataTblsGetCharStats(ptPlayer->dwClassId);
		UICharDrawTextCentered(CHAR_X(193), CHAR_Y(25), CHAR_X(310), pwszText, 0);
		pszName = RosterGetPlayerName(ptPlayer);
		nLength = strlen(pszName);
		dwColumns = (DWORD)D2LangUnicodeunicodenwidth(pszName, nLength) + 1;
		if (dwColumns > 11)
		{
			if (dwColumns >= 14)
				D2WinFontSet(6);
			else
				D2WinFontSet(0);
		}
		D2LangUnicodewin2Unicode(wszNumber, pszName, 128);
		UICharDrawTextCentered(CHAR_X(13), CHAR_Y(25), CHAR_X(160), (WORD *)wszNumber, 0);
		D2WinFontSet(1);
	}
	for (i = 0; i < sizeof(sgatCharStats) / sizeof(sgatCharStats[0]); i++)
	{
		fSmall = FALSE;
		fDrawn = FALSE;
		dwValue = (sgatCharStats[i].dwUseTotalValue == 1 ? D2CommonOrdinal10519 : D2CommonOrdinal10521)((DWORD)ptPlayer, (DWORD)sgatCharStats[i].dwStat);
		dwBase = StatsUnitGetBaseValue(ptPlayer, sgatCharStats[i].dwStat);
		switch (sgatCharStats[i].dwStat)
		{
		case 7:
			dwValue = StatsUnitCalcMaxHp(ptPlayer);
		case 6:
			if (dwValue != dwBase)
				dwColor = 3;
			dwValue >>= 8;
			if (sgatCharStats[i].dwStat == 6)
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
				dwColor = 3;
			dwValue >>= 8;
			wsprintfA(szNumber, "%ld", dwValue);
			fSmall = TRUE;
			break;
		case 11:
			dwValue = StatsUnitCalcMaxStamina(ptPlayer);
			if (StatsUnitGetBonusValue(ptPlayer, 162) || StatsUnitGetBonusValue(ptPlayer, 11))
				dwColor = 3;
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
			nMaxResist = 0;
			switch (sgatCharStats[i].dwStat)
			{
			case 37:
				nMaxResist = StatsUnitGetValue(ptPlayer, 38);
				break;
			case 39:
				if (StatsUnitTestFireResistRaised(ptPlayer))
					dwColor = 3;
				if (StatsUnitTestFireResistLowered(ptPlayer))
					dwColor = 1;
				nMaxResist = StatsUnitGetValue(ptPlayer, 40);
				break;
			case 41:
				if (StatsUnitTestLightResistRaised(ptPlayer))
					dwColor = 3;
				if (StatsUnitTestLightResistLowered(ptPlayer))
					dwColor = 1;
				nMaxResist = StatsUnitGetValue(ptPlayer, 42);
				break;
			case 43:
				if (StatsUnitTestColdResistRaised(ptPlayer))
					dwColor = 3;
				if (StatsUnitTestColdResistLowered(ptPlayer))
					dwColor = 1;
				nMaxResist = StatsUnitGetValue(ptPlayer, 44);
				break;
			case 45:
				if (StatsUnitTestPoisonResistRaised(ptPlayer))
					dwColor = 3;
				if (StatsUnitTestPoisonResistLowered(ptPlayer))
					dwColor = 1;
				nMaxResist = StatsUnitGetValue(ptPlayer, 46);
				break;
			}
			nResist = (int)dwValue;
			if (GameIsExpansion())
				nResist = *pnPenalty + (int)dwValue;
			else
			{
				switch (GameGetDifficulty())
				{
				case 1:
					nResist = (int)dwValue - 20;
					break;
				case 2:
					nResist = (int)dwValue - 50;
					break;
				}
			}
			nCap = min(nMaxResist + 75, 95);
			if (nResist >= nCap)
			{
				nResist = nCap;
				dwColor = 4;
			}
			wsprintfA(szNumber, "%ld", nResist);
			break;
		case 31:
			dwValue = UnitCalcArmorClassWithBonus(ptPlayer);
			if (StatsUnitTestArmorClassRaised(ptPlayer))
				dwColor = 3;
			dwInventory = ptPlayer->ptInventory;
			if (INVENTORYFindShieldInHands(dwInventory, 0) && StatsGetState(ptPlayer, 101))
				dwColor = 3;
			if (StatsUnitTestArmorClassLowered(ptPlayer))
				dwColor = 1;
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
			UICharDrawTextCentered(CHAR_X(sgatCharStats[i].nLeft), CHAR_Y(sgatCharStats[i].nY), CHAR_X(sgatCharStats[i].nRight), (WORD *)wszNumber, 0);
			dwColor = 0;
			fDrawn = TRUE;
			break;
		default:
			if (dwValue != dwBase)
				dwColor = 3;
			wsprintfA(szNumber, "%ld", dwValue);
			break;
		}
		if (fDrawn)
			continue;
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 128);
		wszNumber[127].wChar = 0;
		dwFont = 14;
		if (fSmall)
		{
			if (dwValue >= 1000)
				dwFont = D2WinFontSet(0);
			else
			{
				D2WinFontGetTextSize((WORD *)wszNumber, &nWidth, &nHeight);
				if (nWidth >= sgatCharStats[i].nRight - sgatCharStats[i].nLeft)
					dwFont = D2WinFontSet(0);
			}
		}
		UICharDrawTextCentered(CHAR_X(sgatCharStats[i].nLeft), CHAR_Y(sgatCharStats[i].nY), CHAR_X(sgatCharStats[i].nRight), (WORD *)wszNumber, dwColor);
		dwColor = 0;
		if (dwFont != 14)
			D2WinFontSet(dwFont);
	}
}

static inline int UICharClassToHit(UNIT *ptPlayer, int nToHit)
{
	CHARSTATSTXT *ptStats;

	if (ptPlayer->eType == 0)
	{
		ptStats = (CHARSTATSTXT *)DataTblsGetCharStats(ptPlayer->dwClassId);
#line 294
		D2ASSERT(ptStats);
		nToHit += ptStats->ToHitFactor;
	}
	return nToHit;
}

static int __fastcall UICharCalcChanceToHit(int nToHit)
{
	UNIT *ptPlayer;
	MONSTATS *ptStats;
	int nDifficultyLevel;
	int nDefence;
	int nChance;
	int nLevel;
	int nClass;

	if (!nToHit)
		return 0;
	ptPlayer = UnitGetPlayer();
	nChance = 100;
	nDifficultyLevel = GameGetDifficulty();
#line 318
	D2ASSERT(nDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	nClass = SelectGetMonsterClass();
	ptStats = (MONSTATS *)MonsterTblsGetStats(nClass);
#line 323
	D2ASSERT(ptStats);
	nDefence = ptStats->AC[nDifficultyLevel];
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
		nChance = nToHit * 100 / (nToHit + nDefence);
	nLevel = StatsUnitGetValue(ptPlayer, 12);
	nChance = nChance * nLevel * 2 / (nLevel + ptStats->Level[nDifficultyLevel]);
	if (nChance < 5)
		return 5;
	if (nChance > 95)
		nChance = 95;
	return nChance;
}

#define CHAR_OVER_CLOSE(nX, nY) \
	((nX) >= gnUiPanelX + 128 && (nX) <= gnUiPanelX + 160 && (nY) >= gnScreenHeight + gnUiPanelY - 92 && (nY) <= gnScreenHeight + gnUiPanelY - 60)
#define CHAR_OVER_SHEET(nX, nY) \
	((nX) >= gnUiPanelX && (nX) <= gnScreenWidth / 2 - 1 && (nY) >= gnUiPanelY && (nY) <= gnScreenHeight + gnUiPanelY - 49)
#define CHAR_OVER_BUTTON(ptButton, nX, nY) \
	((nY) > (ptButton)->nY + gnUiPanelY + gnScreenHeight - 502 && (nY) < (ptButton)->nY + gnUiPanelY + gnScreenHeight - 480 \
	&& (nX) > (ptButton)->nX + gnUiPanelX && (nX) < (ptButton)->nX + gnUiPanelX + 40)

static __inline void UICharOnClickOutside(_PARAMS *ptMsg)
{
	if (D2GfxGetResolution() == 2 && !UIPanelTestPointOnBelt(ptMsg) && (int)LOWORD(ptMsg->dwLParam) <= gnScreenWidth / 2 && (int)(ptMsg->dwLParam >> 16) < gnScreenHeight - 47)
	{
		if (CursorGetState() == 6)
			UISendCursorItemBack();
		ptMsg->dwHandled = 1;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
}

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
		UICharOnClickOutside(ptMsg);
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
		UICharOnClickOutside(ptMsg);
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
