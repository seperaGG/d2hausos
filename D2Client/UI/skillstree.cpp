#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\skillstree.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../D2Macros.h"
#include "D2Lang.imports.h"

#pragma pack(push, 1)

struct SKILLTREECHART
{
 	HCELFILE	hCel;
 	char		pszFileName[30];
 	DWORD		dwFirstSkill;
 	DWORD		dwSkills;
};

#pragma pack(pop)

static DWORD sgdwSkillstreePage = 1;
struct SKILLTREECHARTBLOCK
{
	SKILLTREECHART ptPlayerSkillTreeChart[5];
	BYTE field_d2[2];
	DWORD dwSkillstree1010a164;
};
SKILLTREECHARTBLOCK sgtSkillTreeChartBlock =
{
	{
		{ NULL, "Spells\\skltree_a_back", 6, 30 },
		{ NULL, "Spells\\skltree_s_back", 36, 30 },
		{ NULL, "Spells\\skltree_n_back", 66, 30 },
		{ NULL, "Spells\\skltree_p_back", 96, 30 },
		{ NULL, "Spells\\skltree_b_back", 126, 30 },
	},
	{ 0 },
	1,
};
#define sgptPlayerSkillTreeChart (sgtSkillTreeChartBlock.ptPlayerSkillTreeChart)
#define sgdwSkillstree1010a164 (sgtSkillTreeChartBlock.dwSkillstree1010a164)
static int sganSkillstree10142d08[30] = {0};
static int sganSkillstree10142d80[30] = {0};
static DWORD sgdwSkillstree10142df8 = 0;
static DWORD sgdwSkillstree10142dfc = 0;
static DWORD sgdwSkillstree10142e00 = 0;
static DWORD sgdwSkillstree10142e04 = 0;
static DWORD sgdwSkillstree10142e08 = 0;
static DWORD sgdwSkillstree10142e0c = 0;
static BYTE sgSkillTree108Unused[4] = {0};
static DWORD sgdwSkillstree10142e14 = 0;
static BYTE sgbSkillstree10142e18 = 0;
static DWORD sgdwSkillstree10142e1c = 0;

#define SKILLSTREE_SKILLS	30

#define SKILLSTREE_ROW_Y(bRow)	((bRow) == 1 ? 61 : (bRow) == 2 ? 129 : (bRow) == 3 ? 197 \
	: (bRow) == 4 ? 265 : (bRow) == 5 ? 333 : (bRow) == 6 ? 401 : 0)
#define SKILLSTREE_COLUMN_X(bColumn)	((bColumn) == 1 ? 335 : (bColumn) == 2 ? 404 \
	: (bColumn) == 3 ? 473 : 0)

static void __fastcall UISkillstreeDrawSkill(int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nState, int nMode);
static void __fastcall UISkillstreeDrawTabHover(DWORD dwPage);
static void __fastcall UISkillstreeDrawCloseButton(void);
static BOOL __fastcall UISkillstreeIsCursorInBox(int nX, int nY, int nWidth, int nHeight);

void __fastcall UISkillstreeSetRequestPending(void)
{
	sgdwSkillstree10142e04 = 1;
}

void __fastcall UISkillstreeSetRequestAnswered(void)
{
	sgdwSkillstree10142e04 = 0;
}

DWORD __fastcall UISkillstreeIsRequestPending(void)
{
	return sgdwSkillstree10142e04;
}

void __fastcall UISkillstreeLoadChart(void)
{
#line 115
	D2ASSERT(sgptPlayerSkillTreeChart[gbPlayerType].pszFileName);
	sgptPlayerSkillTreeChart[gbPlayerType].hCel = UILoadCel(sgptPlayerSkillTreeChart[gbPlayerType].pszFileName);
}

void __fastcall UISkillstreeUnloadChart(void)
{
	if (sgptPlayerSkillTreeChart[gbPlayerType].hCel)
	{
		ArchiveFreeCel(sgptPlayerSkillTreeChart[gbPlayerType].hCel);
		sgptPlayerSkillTreeChart[gbPlayerType].hCel = NULL;
	}
}

static __inline int UISkillstreeFindSkillLevel(UNIT *ptPlayer, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	DWORD dwSkill;

	for (dwSkill = UnitGetFirstSkill_5c(ptPlayer); dwSkill; dwSkill = SkillsNodeGetNext_3gz(dwSkill))
	{
		if (SkillsGetNodeTypeRecord_xx3(dwSkill) == (DWORD)ptSkillTxt)
			nLevel = (int)SkillsCalcNodeLevel_yz8(ptPlayer, dwSkill, 1);
	}
	return nLevel;
}

void __fastcall UISkillstreeDrawWithPoints(void)
{
	char szPoints[12];
	const SKILLSTXT *ptSkillTxt;
	UNIT *ptPlayer;
	DWORD dwSkill;
	int nLevel;
	int i;

	ptPlayer = UnitGetPlayer();
	{
		Unicode wszPoints[10];
		wsprintfA(szPoints, "%i", StatsUnitGetBaseValue_ebl(ptPlayer, 5));
		D2LangUnicodetoUnicode(wszPoints, szPoints, 9);
		if (sgdwSkillstree10142e04) D2WinFontDrawText(wszPoints, 588, 80, 1, 0); else D2WinFontDrawText(wszPoints, 588, 80, 0, 0);
	}
	for (i = 0; i < SKILLSTREE_SKILLS; i++)
	{
		nLevel = 0;
		ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill_1br(sgdwSkillstree10142dfc + i);
		if (sgdwSkillstreePage != ptSkillTxt->skillpage)
			continue;
		if (SkillsTestPrerequisites_do(ptPlayer, ptSkillTxt, sgdwSkillstree10142dfc + i))
		{
			dwSkill = SkillsFindByKey_ij(ptPlayer, sgdwSkillstree10142dfc + i);
			if ((dwSkill == 0 || (int)SkillsCalcNodeLevel_yz8(ptPlayer, dwSkill, 0) < 20) && SkillsTestStatRequirements_vrw(ptPlayer, ptSkillTxt, sgdwSkillstree10142dfc + i))
			{
				if (sganSkillstree10142d80[i] != 1)
				{
					sganSkillstree10142d80[i] = 0;
					sganSkillstree10142d08[i] = 0;
				}
			}
			else
			{
				sganSkillstree10142d80[i] = -1;
				sganSkillstree10142d08[i] = 5;
			}
			nLevel = UISkillstreeFindSkillLevel(ptPlayer, ptSkillTxt, nLevel);
			UISkillstreeDrawSkill((int)(sgdwSkillstree10142dfc + i), ptSkillTxt, nLevel, sganSkillstree10142d80[i], sganSkillstree10142d08[i]);
		}
		else
		{
			sganSkillstree10142d80[i] = -1;
			sganSkillstree10142d08[i] = 5;
			nLevel = UISkillstreeFindSkillLevel(ptPlayer, ptSkillTxt, nLevel);
			if (nLevel)
				UISkillstreeDrawSkill((int)(sgdwSkillstree10142dfc + i), ptSkillTxt, nLevel, sganSkillstree10142d80[i], sganSkillstree10142d08[i]);
			else
				UISkillstreeDrawSkill((int)(sgdwSkillstree10142dfc + i), ptSkillTxt, 0, sganSkillstree10142d80[i], sganSkillstree10142d08[i]);
		}
	}
}

static void __fastcall UISkillstreeDrawSkill(int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nState, int nMode)
{

	D2CELCONTEXT tCelContext;
	char szLevel[12];

	HCELFILE hCel;
	int nCursorX, nCursorY;
	DWORD dwFrame;
	int nX, nY;
	UNIT *ptPlayer;
	DWORD dwLevel;
	DWORD dwOther;
	DWORD dwColor;

	Unicode wszUnused[1024];
	nY = SKILLSTREE_ROW_Y(ptSkillTxt->skillrow);
	nX = SKILLSTREE_COLUMN_X(ptSkillTxt->skillcolumn);
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	hCel = UISpellselGetClassIconCel();
	dwFrame = ptSkillTxt->iconcel;
	if (nState == 1)
		dwFrame++;
	if (nCursorX > nX && nCursorX < nX + 48 && nCursorY > nY - 48 && nCursorY < nY)
		nMode = 3;
	if (!ptSkillTxt->InGame)
		nMode = 1;
	ptPlayer = UnitGetPlayer();
	dwLevel = SkillsCalcNodeLevel_yz8(ptPlayer, SkillsFindByKey_ij(ptPlayer, nSkill), 1);
	dwOther = SkillsGetBonusByKey_y6q(ptPlayer, nSkill);
	if (dwLevel && dwLevel == dwOther)
		nMode = 3;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = hCel;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCelPalette(&tCelContext, nX, nY, -1, 5, nMode);
	if (nCursorX > nX && nCursorX < nX + 48 && nCursorY > nY - 48 && nCursorY < nY)
	{
		if (nState != -1)
			UISkillDescDrawTreeHint(nSkill, nLevel, nX, nY);
		else
			UISkillDescDrawRequiredHint(nSkill, nLevel, nX, nY);
	}
	if (nLevel)
	{
		Unicode wszLevel[10];
		wsprintfA(szLevel, "%d", nLevel);
		D2LangUnicodetoUnicode(wszLevel, szLevel, 9);
		if (nLevel > 9)
		{
			D2WinFontSet(4);
			nX -= 4;
		}
		else
			D2WinFontSet(1);
		ptPlayer = UnitGetPlayer();
		if (!SkillsGetBonusByKey_y6q(ptPlayer, nSkill) && !SkillsGetComboFlags_7bm(ptPlayer))
		{ dwColor = 0; D2WinFontDrawText(wszLevel, nX + 48, nY + 12, dwColor, 0); }
		else
		{ dwColor = 3; D2WinFontDrawText(wszLevel, nX + 48, nY + 12, dwColor, 0); }

	}
}

void __fastcall UISkillstreeDrawNoPoints(void)
{
	char szPoints[12];
	const SKILLSTXT *ptSkillTxt;
	UNIT *ptPlayer;
	DWORD dwSkill;
	int nLevel;
	int i;

	ptPlayer = UnitGetPlayer();
	if (!sgdwSkillstree10142e0c)
	{
		Unicode wszPoints[10];
		wsprintfA(szPoints, "%d", 0);
		D2LangUnicodetoUnicode(wszPoints, szPoints, 9);
		UICharDrawTextCentered(575, 80, 615, (WORD *)wszPoints, 0);
	}
	for (i = 0; i < SKILLSTREE_SKILLS; i++)
	{
		ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill_1br(sgdwSkillstree10142dfc + i);
		if (sgdwSkillstreePage != ptSkillTxt->skillpage)
			continue;
		sganSkillstree10142d80[i] = -1;
		sganSkillstree10142d08[i] = 5;
		nLevel = 0;
		for (dwSkill = UnitGetFirstSkill_5c(ptPlayer); dwSkill; dwSkill = SkillsNodeGetNext_3gz(dwSkill))
		{
			if (SkillsGetNodeTypeRecord_xx3(dwSkill) == (DWORD)ptSkillTxt)
			{
				nLevel = (int)SkillsCalcNodeLevel_yz8(ptPlayer, dwSkill, 1);
				if (nLevel > 0)
				{
					sganSkillstree10142d80[i] = 0;
					sganSkillstree10142d08[i] = 0;
				}
			}
		}
		UISkillstreeDrawSkill((int)(sgdwSkillstree10142dfc + i), ptSkillTxt, nLevel, sganSkillstree10142d80[i], sganSkillstree10142d08[i]);
	}
}

void __fastcall UISkillstreeSetTabColor(void)
{
	sgbSkillstree10142e18 = D2WinPaletteGetColor(0, 0, 0);
}

BOOL __fastcall UISkillstreeUpdateSecondTimer(void)
{
	DWORD dwTick;

	dwTick = GetTickCount();
	if (dwTick - sgdwSkillstree10142e1c > 1000)
	{
		sgdwSkillstree10142e1c = dwTick;
		return TRUE;
	}
	return FALSE;
}

void __fastcall UISkillstreeDrawPanel(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptPlayer;
	DWORD dwFrame;
	const WORD *pwszText;

	ptPlayer = UnitGetPlayer();
	D2WinFontSet(1);
	memset(&tCelContext, 0, sizeof(tCelContext));
	dwFrame = sgdwSkillstreePage;
	sgdwSkillstree10142e14 = 1;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	tCelContext.hCelFile = sgptPlayerSkillTreeChart[gbPlayerType].hCel;
	D2GfxScaleDrawCel(&tCelContext, 320, 256, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 576, 256, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 320, 431, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 576, 431, -1, 5, 0);
	dwFrame <<= 2;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCel(&tCelContext, 320, 256, -1, 5, 0);
	tCelContext.dwFrame = dwFrame + 1;
	D2GfxScaleDrawCel(&tCelContext, 576, 256, -1, 5, 0);
	tCelContext.dwFrame = dwFrame + 2;
	D2GfxScaleDrawCel(&tCelContext, 320, 431, -1, 5, 0);
	tCelContext.dwFrame = dwFrame + 3;
	D2GfxScaleDrawCel(&tCelContext, 576, 431, -1, 5, 0);
	sgdwSkillstree10142dfc = sgptPlayerSkillTreeChart[gbPlayerType].dwFirstSkill;
	sgdwSkillstree10142e00 = sgptPlayerSkillTreeChart[gbPlayerType].dwSkills + sgdwSkillstree10142dfc;
	pwszText = (const WORD *)D2LangStrGetStringByIndex(4227);
	UICharDrawTextCentered(550, 25, 640, pwszText, 0);
	pwszText = (const WORD *)D2LangStrGetStringByIndex(4228);
	UICharDrawTextCentered(550, 37, 640, pwszText, 0);
	pwszText = (const WORD *)D2LangStrGetStringByIndex(4229);
	UICharDrawTextCentered(550, 49, 640, pwszText, 0);
	if (gbPlayerType == 0)
	{
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4232);
		UICharDrawTextCentered(550, 150, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4233);
		UICharDrawTextCentered(550, 162, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4230);
		UICharDrawTextCentered(550, 174, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4234);
		UICharDrawTextCentered(550, 258, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4235);
		UICharDrawTextCentered(550, 270, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4230);
		UICharDrawTextCentered(550, 282, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4236);
		UICharDrawTextCentered(550, 359, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4237);
		UICharDrawTextCentered(550, 371, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4230);
		UICharDrawTextCentered(550, 383, 640, pwszText, 0);
	}
	else if (gbPlayerType == 3)
	{
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4238);
		UICharDrawTextCentered(550, 156, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4239);
		UICharDrawTextCentered(550, 168, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4240);
		UICharDrawTextCentered(550, 264, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4239);
		UICharDrawTextCentered(550, 276, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4241);
		UICharDrawTextCentered(550, 370, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4230);
		UICharDrawTextCentered(550, 382, 640, pwszText, 0);
	}
	else if (gbPlayerType == 2)
	{
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4242);
		UICharDrawTextCentered(550, 156, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4231);
		UICharDrawTextCentered(550, 168, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4243);
		UICharDrawTextCentered(550, 258, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4244);
		UICharDrawTextCentered(550, 270, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4231);
		UICharDrawTextCentered(550, 282, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4245);
		UICharDrawTextCentered(550, 376, 640, pwszText, 0);
	}
	else if (gbPlayerType == 4)
	{
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4246);
		UICharDrawTextCentered(550, 162, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4247);
		UICharDrawTextCentered(550, 264, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4248);
		UICharDrawTextCentered(550, 276, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4247);
		UICharDrawTextCentered(550, 370, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4230);
		UICharDrawTextCentered(550, 382, 640, pwszText, 0);
	}
	else if (gbPlayerType == 1)
	{
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4249);
		UICharDrawTextCentered(550, 156, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4231);
		UICharDrawTextCentered(550, 168, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4250);
		UICharDrawTextCentered(550, 264, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4231);
		UICharDrawTextCentered(550, 276, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4251);
		UICharDrawTextCentered(550, 370, 640, pwszText, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4231);
		UICharDrawTextCentered(550, 382, 640, pwszText, 0);
	}
	if (StatsUnitGetBaseValue_ebl(ptPlayer, 5))
	{
		sgdwSkillstree10142e08 = 1;
		sgdwSkillstree10142e0c = 1;
		UISkillstreeDrawWithPoints();
	}
	else
	{
		sgdwSkillstree10142e08 = 0;
		sgdwSkillstree10142e0c = 0;
		UISkillstreeDrawNoPoints();
	}
	UISkillstreeDrawCloseButton();
	if (sgdwSkillstree1010a164 == 1)
	{
		if (UISkillstreeIsCursorInBox(491, 415, 34, 34))
			D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), 506, 380, 0, 1);
	}
	else if (sgdwSkillstree1010a164 == 2)
	{
		if (UISkillstreeIsCursorInBox(420, 415, 34, 34))
			D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), 435, 380, 0, 1);
	}
	else if (sgdwSkillstree1010a164 == 3)
	{
		if (UISkillstreeIsCursorInBox(335, 415, 34, 34))
			D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), 350, 380, 0, 1);
	}
	UISkillstreeDrawTabHover(sgdwSkillstreePage);
}

static void __fastcall UISkillstreeDrawTabHover(DWORD dwPage)
{

	int nCursorX, nCursorY;
	int nTabY;
	BOOL fOver;
	BOOL fLower, fMiddle, fUpper;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	Unicode wszUnused[50];
	nTabY = 0;
	fOver = FALSE;
	fLower = FALSE;
	fMiddle = FALSE;
	fUpper = FALSE;
	sgbSkillstree10142e18 = (BYTE)D2WinPaletteGetColor(0, 0, 0);
	if (nCursorX >= 551 && nCursorX <= 641)
	{
		if (dwPage == 1)
		{
			if (nCursorY <= 324 && nCursorY >= 216)
				fMiddle = TRUE;
			else if (nCursorY <= 216 && nCursorY >= 108)
				fUpper = TRUE;
		}
		else if (dwPage == 2)
		{
			if (nCursorY <= 216 && nCursorY >= 108)
				fUpper = TRUE;
			else if (nCursorY <= 432 && nCursorY >= 324)
				fLower = TRUE;
		}
		else if (dwPage == 3)
		{
			if (nCursorY <= 324 && nCursorY >= 216)
				fMiddle = TRUE;
			else if (nCursorY <= 432 && nCursorY >= 324)
				fLower = TRUE;
		}
		if (fLower)
		{
			nTabY = 324;
			fOver = TRUE;
		}
		else if (fMiddle)
		{
			nTabY = 216;
			fOver = TRUE;
		}
		else if (fUpper)
		{
			nTabY = 108;
			fOver = TRUE;
		}
	}
	D2WinFontSet(1);
	if (fOver)
	{
		GfxDrawRect(551, nTabY + 5, 90, 20, sgbSkillstree10142e18, 6);
		if (fLower)
			UICharDrawTextCentered(551, nTabY + 20, 90, (const WORD *)D2LangStrGetStringByIndex(4226), 0);
		if (fMiddle)
			UICharDrawTextCentered(551, nTabY + 20, 90, (const WORD *)D2LangStrGetStringByIndex(4225), 0);
		if (fUpper)
			UICharDrawTextCentered(551, nTabY + 20, 90, (const WORD *)D2LangStrGetStringByIndex(4224), 0);
	}
}

static void __fastcall UISkillstreeDrawCloseButton(void)
{
	D2CELCONTEXT tCelContext;
	int nX;

	nX = 491;
	if (gbPlayerType == 0)
	{
		if (sgdwSkillstreePage == 2)
			nX = 420;
		else if (sgdwSkillstreePage == 3)
			nX = 335;
	}
	else if (gbPlayerType == 4)
	{
		if (sgdwSkillstreePage == 2)
			nX = 335;
	}
	else if (gbPlayerType == 2)
	{
		if (sgdwSkillstreePage == 1 || sgdwSkillstreePage == 3)
			nX = 335;
	}
	else if (gbPlayerType == 3)
	{
		if (sgdwSkillstreePage == 1)
			nX = 335;
		else if (sgdwSkillstreePage == 2)
			nX = 420;
		else if (sgdwSkillstreePage == 3)
			nX = 335;
	}
	else if (gbPlayerType == 1)
	{
		if (sgdwSkillstreePage == 1 || sgdwSkillstreePage == 2)
			nX = 335;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = (sgdwSkillstree10142df8 != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, nX, 415, -1, 5, 0);
	if (nX == 491)
		sgdwSkillstree1010a164 = 1;
	else if (nX == 420)
		sgdwSkillstree1010a164 = 2;
	else if (nX == 335)
		sgdwSkillstree1010a164 = 3;
}

static BOOL __fastcall UISkillstreeIsCursorInBox(int nX, int nY, int nWidth, int nHeight)
{
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + nWidth && nCursorY >= nY - nHeight && nCursorY <= nY)
		return TRUE;
	return FALSE;
}

void __stdcall UISkillstreeOnMouseDown(_PARAMS *ptMsg)
{
	const SKILLSTXT *ptSkillTxt;
	UNIT *ptPlayer;
	int nX, nY;
	int nRowY, nColumnX;
	int nCursorX, nCursorY;
	DWORD dwPage;
	int i;

	nX = LOWORD(ptMsg->dwLParam);
	nY = (int)(ptMsg->dwLParam >> 16);
	if (UIPanelTestBeltHasUpperRows())
		return;
	ptPlayer = UnitGetPlayer();
	if (nY > 432)
		return;
	if (!sgdwSkillstree10142e14)
	{
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > 320 && nX < 552 && !StatsUnitGetBaseValue_ebl(ptPlayer, 5))
	{
		for (i = 0; i < SKILLSTREE_SKILLS; i++)
		{
			ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill_1br(sgdwSkillstree10142dfc + i);
			if (sgdwSkillstreePage == ptSkillTxt->skillpage)
			{
				nRowY = SKILLSTREE_ROW_Y(ptSkillTxt->skillrow);
				if (nY > nRowY - 48 && nY < nRowY)
				{
					nColumnX = SKILLSTREE_COLUMN_X(ptSkillTxt->skillcolumn);
					if (nX > nColumnX && nX < nColumnX + 48 && sganSkillstree10142d80[i] == 0 && !ptSkillTxt->Passive)
					{
						MsgSendCommandTwoWords(60, 0, (WORD)ptSkillTxt->dwSkillId);
						UIChangeState(4, 1, 0);
						continue;
					}
				}
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	if (nX >= 552)
	{
		dwPage = sgdwSkillstreePage;
		if (nY > 108 && nY < 215)
			sgdwSkillstreePage = 3;
		if (nY > 216 && nY < 323)
			sgdwSkillstreePage = 2;
		if (nY > 324 && nY < 431)
			sgdwSkillstreePage = 1;
		if (sgdwSkillstreePage != dwPage)
			SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	if (sgdwSkillstree1010a164 == 1)
	{
		nCursorX = (int)CursorGetX();
		nCursorY = (int)CursorGetY();
		if (nCursorX >= 491 && nCursorX <= 525 && nCursorY >= 381 && nCursorY <= 415)
		{
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			sgdwSkillstree10142df8 = 1;
		}
	}
	else if (sgdwSkillstree1010a164 == 2)
	{
		nCursorX = (int)CursorGetX();
		nCursorY = (int)CursorGetY();
		if (nCursorX >= 420 && nCursorX <= 454 && nCursorY >= 381 && nCursorY <= 415)
		{
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			sgdwSkillstree10142df8 = 1;
		}
	}
	else if (sgdwSkillstree1010a164 == 3)
	{
		nCursorX = (int)CursorGetX();
		nCursorY = (int)CursorGetY();
		if (nCursorX >= 335 && nCursorX <= 369 && nCursorY >= 381 && nCursorY <= 415)
		{
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			sgdwSkillstree10142df8 = 1;
		}
	}
	if (nX <= 320 || nX >= 552)
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (StatsUnitGetBaseValue_ebl(ptPlayer, 5))
	{
		for (i = 0; i < SKILLSTREE_SKILLS; i++)
		{
			ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill_1br(sgdwSkillstree10142dfc + i);
			if (sgdwSkillstreePage == ptSkillTxt->skillpage)
			{
				nRowY = SKILLSTREE_ROW_Y(ptSkillTxt->skillrow);
				if (nY > nRowY - 48 && nY < nRowY)
				{
					nColumnX = SKILLSTREE_COLUMN_X(ptSkillTxt->skillcolumn);
					if (nX > nColumnX && nX < nColumnX + 48 && sganSkillstree10142d80[i] == 0)
					{
						sganSkillstree10142d80[i] = 1;
						sganSkillstree10142d08[i] = 3;
						CursorOnButtonDown(ptMsg);
						ptMsg->dwHandled = 1;
						ptMsg->dwResult = 0;
						SoundInstCreateOrReuse(5, NULL, 0, 0, 0);
						SMsgBreakHandlerChain(ptMsg);
						return;
					}
				}
			}
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UISkillstreeOnMouseUp(_PARAMS *ptMsg)
{
	const SKILLSTXT *ptSkillTxt;
	UNIT *ptPlayer;
	int nX, nY;
	int nRowY, nColumnX;
	int nCursorX, nCursorY;
	DWORD hSkill;
	DWORD dwPlace;
	int i;

	nX = LOWORD(ptMsg->dwLParam);
	nY = (int)(ptMsg->dwLParam >> 16);
	ptPlayer = UnitGetPlayer();
	CursorOnButtonUp(ptMsg);
	if (UIPanelTestBeltHasUpperRows())
		return;
	if (!sgdwSkillstree10142e14)
	{
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (sgdwSkillstree10142df8)
	{
		dwPlace = sgdwSkillstree1010a164;
		sgdwSkillstree10142df8 = 0;
		if (dwPlace == 1)
		{
			nCursorX = (int)CursorGetX();
			nCursorY = (int)CursorGetY();
			if (nCursorX >= 491 && nCursorX <= 525 && nCursorY >= 381 && nCursorY <= 415)
				UIChangeState(4, 2, 0);
		}
		else if (dwPlace == 2)
		{
			nCursorX = (int)CursorGetX();
			nCursorY = (int)CursorGetY();
			if (nCursorX >= 420 && nCursorX <= 454 && nCursorY >= 381 && nCursorY <= 415)
				UIChangeState(4, 2, 0);
		}
		else if (dwPlace == 3)
		{
			nCursorX = (int)CursorGetX();
			nCursorY = (int)CursorGetY();
			if (nCursorX >= 335 && nCursorX <= 369 && nCursorY >= 381 && nCursorY <= 415)
				UIChangeState(4, 2, 0);
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > 320)
	{
		if (StatsUnitGetBaseValue_ebl(ptPlayer, 5))
		{
			for (i = 0; i < SKILLSTREE_SKILLS; i++)
			{
				ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill_1br(sgdwSkillstree10142dfc + i);
				if (sgdwSkillstreePage == ptSkillTxt->skillpage)
				{
					nRowY = SKILLSTREE_ROW_Y(ptSkillTxt->skillrow);
					if (nY > nRowY - 48 && nY < nRowY)
					{
						nColumnX = SKILLSTREE_COLUMN_X(ptSkillTxt->skillcolumn);
						if (nX > nColumnX && nX < nColumnX + 48 && sganSkillstree10142d80[i] == 1)
						{
							if (!sgdwSkillstree10142e04)
							{
								hSkill = SkillsFindByKey_ij(ptPlayer, sgdwSkillstree10142dfc + i);
								if (!hSkill || (int)SkillsCalcNodeLevel_yz8(ptPlayer, hSkill, 0) <= 20)
								{
									MsgSendCommandWord(59, (WORD)(sgdwSkillstree10142dfc + i));
									sgdwSkillstree10142e04 = 1;
									StatsUnitAddValue_isb(ptPlayer, 5, -1);
								}
							}
							sganSkillstree10142d80[i] = 0;
							sganSkillstree10142d08[i] = 0;
							ptMsg->dwHandled = 1;
							ptMsg->dwResult = 0;
							SMsgBreakHandlerChain(ptMsg);
							return;
						}
					}
				}
				if (sganSkillstree10142d80[i] != -1)
				{
					sganSkillstree10142d80[i] = 0;
					sganSkillstree10142d08[i] = 0;
				}
			}
		}
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
}
