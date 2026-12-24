#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\UI\\spellsel.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"

#pragma pack(push, 1)
struct SPELLSELICONS
{
 	HCELFILE	hCel;
 	char		szName[30];
};

struct SPELLSELLIST
{
 	int			anX[40];
 	int			anY[40];
 	int			anSkill[40];
 	BYTE		bCount;
 	DWORD		dwMode;
};

#pragma pack(pop)

static SPELLSELICONS sgatSpellSelIcons[5] =
{
	{ NULL, "Spells\\AmSkillicon" },
	{ NULL, "Spells\\SoSkillicon" },
	{ NULL, "Spells\\NeSkillicon" },
	{ NULL, "Spells\\PaSkillicon" },
	{ NULL, "Spells\\BaSkillicon" },
};
struct SPELLSELBLOCK
{
	SPELLSELLIST tSpellSelList;
	BYTE field_205[3];
	int anSpellSelRowY[3];
	int nSpellSel1014306c;
	int nSpellSel10143070;
	int anSpellSel10143074[8];
	BYTE field_23c[4];
	DWORD adwSpellSel10143098[4];
};
struct SPELLSELSCROLLBLOCK
{
	DWORD fSpellSelLeft;
	int anSpellSelScrolls[4];
};
typedef int T_sganSpellSelKeyHand[8];
struct SPELLSELKEYHANDBLOCK { int anSpellSelKeyHand[8]; } sgtSpellSelKeyHandBlock = { 0 };
SPELLSELBLOCK sgtSpellSelBlock = { 0 };
int sgnSpellSelKey = 0;
int sgaSpellSelKeySkillArr[8] = { 0 };
typedef int T_sganSpellSelKeySkill[8];
#define sganSpellSelKeySkill (*(T_sganSpellSelKeySkill *)((BYTE *)&sgaSpellSelKeySkillArr + 0))
static BYTE sgabSpellSel101430cc[32] = { 0 };
static HCELFILE sghSpellSelIcons = 0;
#define sgfSpellSelLeft (*(DWORD *)((BYTE *)&sgtSpellSelScrollBlock + 0))
SPELLSELSCROLLBLOCK sgtSpellSelScrollBlock = { 0 };
#define sganSpellSelKeyHand (*(T_sganSpellSelKeyHand *)((BYTE *)&sgtSpellSelKeyHandBlock + 0))
typedef SPELLSELLIST T_sgtSpellSelList;
#define sgtSpellSelList (*(T_sgtSpellSelList *)((BYTE *)&sgtSpellSelBlock + 0))
typedef int T_sganSpellSelRowY[3];
#define sganSpellSelRowY (*(T_sganSpellSelRowY *)((BYTE *)&sgtSpellSelBlock + 488))
typedef int T_sgnSpellSel1014306c;
#define sgnSpellSel1014306c (*(T_sgnSpellSel1014306c *)((BYTE *)&sgtSpellSelBlock + 500))
typedef int T_sgnSpellSel10143070;
#define sgnSpellSel10143070 (*(T_sgnSpellSel10143070 *)((BYTE *)&sgtSpellSelBlock + 504))
typedef int T_sganSpellSel10143074[8];
#define sganSpellSel10143074 (*(T_sganSpellSel10143074 *)((BYTE *)&sgtSpellSelBlock + 508))
typedef DWORD T_sgadwSpellSel10143098[4];
#define sgadwSpellSel10143098 (*(T_sgadwSpellSel10143098 *)((BYTE *)&sgtSpellSelBlock + 544))
typedef int T_sganSpellSelScrolls[4];
#define sganSpellSelScrolls (*(T_sganSpellSelScrolls *)((BYTE *)&sgtSpellSelScrollBlock + 4))

#define SPELLSEL_X(n)		(((int *)&sgtSpellSelList)[(n)])
#define SPELLSEL_Y(n)		(((int *)&sgtSpellSelList)[40 + (n)])
#define SPELLSEL_SKILL(n)	(((int *)&sgtSpellSelList)[80 + (n)])

void __fastcall UISpellselWriteKeyLabel(DWORD dwCommand, int nX, int nY, DWORD dwColor);
static void __fastcall UISpellselDrawLeftKeyNames(const SKILLSTXT *ptSkillTxt, int nX, int nY);
static void __fastcall UISpellselDrawRightKeyNames(const SKILLSTXT *ptSkillTxt, int nX, int nY);
void __fastcall UISpellselDrawListSkillIcon(HCELFILE hCelFile, const SKILLSTXT *ptSkillTxt, DWORD dwMode, int nX, int nY, DWORD fLeft);
void __fastcall UISpellselDrawLeftHand(void);
void __fastcall UISpellselDrawRightHand(BOOL fNoDraw);
void __fastcall UISpellselDrawLeftHints(void);
static BOOL __fastcall UISpellselTestPointerInBox(int nX, int nY, int nWidth, int nHeight);
void __fastcall UISpellselDrawRightHints(void);
void __fastcall UISpellselDrawScrollsAndBooks(BOOL fNoDraw);
void __fastcall UISpellselDrawScrollHints(void);
static void __fastcall UISpellselDrawScrollHint(const SKILLSTXT *ptSkillTxt, DWORD dwMode, int nCount, int nX, int nY);
void __fastcall UISpellselUseKey(int nKey);

void __fastcall UISpellselInit(void)
{
	int i;

	sghSpellSelIcons = UILoadCel("Spells\\Skillicon");
	sgatSpellSelIcons[gbPlayerType].hCel = UILoadCel(sgatSpellSelIcons[gbPlayerType].szName);
	for (i = 0; i < 8; i++)
		sganSpellSel10143074[i] = -1;
	for (i = 0; i < 8; i++)
		sganSpellSelKeyHand[i] = -1;
	for (i = 0; i < 8; i++)
		sganSpellSelKeySkill[i] = -1;
	memset(&sgtSpellSelList, 0, sizeof(sgtSpellSelList));
	sgadwSpellSel10143098[0] = 0;
	sgadwSpellSel10143098[1] = 0;
	sgadwSpellSel10143098[2] = 0;
	sgadwSpellSel10143098[3] = 0;
}

void __fastcall UISpellselShutdown(void)
{
	if (sghSpellSelIcons)
	{
		ArchiveFreeCel(sghSpellSelIcons);
		sghSpellSelIcons = NULL;
	}
	if (sgatSpellSelIcons[gbPlayerType].hCel)
	{
		ArchiveFreeCel(sgatSpellSelIcons[gbPlayerType].hCel);
		sgatSpellSelIcons[gbPlayerType].hCel = NULL;
	}
}

HCELFILE __fastcall UISpellselGetClassIconCel(void)
{
	return sgatSpellSelIcons[gbPlayerType].hCel;
}

void __fastcall UISpellselSetLeftShown(DWORD dwValue)
{
	sgfSpellSelLeft = dwValue;
}

DWORD __fastcall UISpellselCalcIconMode(UNIT *ptUnit, DWORD dwSkill)
{
	DWORD dwState;

	dwState = SkillsTestUsable(ptUnit, dwSkill);
	if (dwState)
		return (dwState == 6) ? 4 : 1;
	return 0;
}

void __fastcall UISpellselDrawSkillHint(SKILLSTXT *ptSkill, DWORD dwIconMode, DWORD dwLevel, int nX, int nY)
{
	int nCursorX, nCursorY;
	DWORD dwColor;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + 48 && nCursorY >= nY - 48 && nCursorY <= nY)
		dwColor = (dwIconMode == 1);
	else
		dwColor = 1;
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + 48 && nCursorY >= nY - 48 && nCursorY <= nY)
		UISkillDescDrawButtonHint((int)ptSkill->dwSkillId, dwColor, (int)dwLevel, nX, nY);
}

void __fastcall UISpellselWriteKeyLabel(DWORD dwCommand, int nX, int nY, DWORD dwColor)
{
	Unicode wszKey[100];
	WORD *pwszEnd;
	int nLength;
	int nWidth;

	Unicode::strcpy(wszKey, UICmdTblFormatKeyShortName(dwCommand, 1));
	nLength = Unicode::strlen(wszKey);
	if (D2WinFontGetTextWidth(wszKey) > 40)
	{
		pwszEnd = &wszKey[nLength].wChar;
		do
		{
			*pwszEnd-- = 0;
		}
		while (D2WinFontGetTextWidth(wszKey) > 40);
	}
	nWidth = D2WinFontGetTextWidth(wszKey);
	if (nWidth > 13)
		nX += 13 - nWidth;
	D2WinFontDrawText(wszKey, nX, nY, dwColor, 0);
}

void __fastcall UISpellselDrawSkillIcon(HCELFILE hCelFile, SKILLSTXT *ptSkill, DWORD dwIconMode, int nX, int nY, DWORD dwLeftSkill)
{
	D2CELCONTEXT tCelContext;
	DWORD dwFrame;
	int nCursorX, nCursorY;
	DWORD dwMode;
	dwFrame = ptSkill->iconcel;
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + 48 && nCursorY >= nY - 48 && nCursorY <= nY)
	{
		if (dwIconMode == 0)
			dwMode = 0;
		else if (dwIconMode == 1)
			dwMode = 1;
		else
			dwMode = (dwIconMode == 4) ? 4 : 1;
	}
	else
		dwMode = dwIconMode;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = hCelFile;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCelPalette(&tCelContext, nX, nY, -1, 5, dwMode);
	if (dwLeftSkill)
		UISpellselDrawLeftKeyNames(ptSkill, nX, nY);
	else
		UISpellselDrawRightKeyNames(ptSkill, nX, nY);
}

static void __fastcall UISpellselDrawLeftKeyNames(const SKILLSTXT *ptSkillTxt, int nX, int nY)
{
	if (sganSpellSelKeySkill[0] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[0] != -1 && sganSpellSelKeyHand[0] == 1)
	{
		UISpellselWriteKeyLabel(14, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[1] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[1] != -1 && sganSpellSelKeyHand[1] == 1)
	{
		UISpellselWriteKeyLabel(15, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[2] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[2] != -1 && sganSpellSelKeyHand[2] == 1)
	{
		UISpellselWriteKeyLabel(16, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[3] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[3] != -1 && sganSpellSelKeyHand[3] == 1)
	{
		UISpellselWriteKeyLabel(17, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[4] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[4] != -1 && sganSpellSelKeyHand[4] == 1)
	{
		UISpellselWriteKeyLabel(18, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[5] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[5] != -1 && sganSpellSelKeyHand[5] == 1)
	{
		UISpellselWriteKeyLabel(19, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[6] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[6] != -1 && sganSpellSelKeyHand[6] == 1)
	{
		UISpellselWriteKeyLabel(20, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[7] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[7] != -1 && sganSpellSelKeyHand[7] == 1)
	{
		UISpellselWriteKeyLabel(21, nX + 34, nY - 35, 4);
	}
}

static void __fastcall UISpellselDrawRightKeyNames(const SKILLSTXT *ptSkillTxt, int nX, int nY)
{
	if (sganSpellSelKeySkill[0] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[0] != -1 && sganSpellSelKeyHand[0] == 0)
	{
		UISpellselWriteKeyLabel(14, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[1] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[1] != -1 && sganSpellSelKeyHand[1] == 0)
	{
		UISpellselWriteKeyLabel(15, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[2] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[2] != -1 && sganSpellSelKeyHand[2] == 0)
	{
		UISpellselWriteKeyLabel(16, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[3] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[3] != -1 && sganSpellSelKeyHand[3] == 0)
	{
		UISpellselWriteKeyLabel(17, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[4] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[4] != -1 && sganSpellSelKeyHand[4] == 0)
	{
		UISpellselWriteKeyLabel(18, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[5] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[5] != -1 && sganSpellSelKeyHand[5] == 0)
	{
		UISpellselWriteKeyLabel(19, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[6] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[6] != -1 && sganSpellSelKeyHand[6] == 0)
	{
		UISpellselWriteKeyLabel(20, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[7] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeySkill[7] != -1 && sganSpellSelKeyHand[7] == 0)
	{
		UISpellselWriteKeyLabel(21, nX + 34, nY - 35, 4);
	}
}

void __fastcall UISpellselDrawListSkillIcon(HCELFILE hCelFile, const SKILLSTXT *ptSkillTxt, DWORD dwMode, int nX, int nY, DWORD fLeft)
{
	D2CELCONTEXT tCelContext;
	DWORD dwFrame;
	int nCursorX, nCursorY;
	DWORD dwDrawMode;

	dwFrame = ptSkillTxt->iconcel;
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + 48 && nCursorY >= nY - 48 && nCursorY <= nY)
	{
		if (dwMode == 0)
			dwDrawMode = 0;
		else if (dwMode == 1)
			dwDrawMode = 1;
		else
			dwDrawMode = (dwMode == 4) ? 4 : 1;
	}
	else
		dwDrawMode = dwMode;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = hCelFile;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCelPalette(&tCelContext, nX, nY, -1, 5, dwDrawMode);
	if (fLeft)
		UISpellselDrawLeftKeyNames(ptSkillTxt, nX, nY);
	else
		UISpellselDrawRightKeyNames(ptSkillTxt, nX, nY);
}

void __fastcall UISpellselDraw(void)
{
	int i;

	memset(&sgtSpellSelList, 0, sizeof(sgtSpellSelList));
	UISpellselDrawLeftHand();
	UISpellselDrawRightHand(FALSE);
	UISpellselDrawLeftHints();
	UISpellselDrawRightHints();
	UISpellselDrawScrollsAndBooks(FALSE);
	UISpellselDrawScrollHints();
}

static __inline int UISpellselGetSkillId(DWORD hSkill)
{
#line 372
	return (int)SkillsGetNodeTypeRaw(hSkill, (DWORD)D2_THIS_FILE, __LINE__);
}

void __fastcall UISpellselDrawLeftHand(void)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	HCELFILE hCel;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwState;
	DWORD dwMode;
	int nX0, nX1, nX2, nX3;
	int nY;
	BOOL fRow, fRow2, fRow3;
	int nPass;
	int nSkill;

	if (!sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	hSkill = UnitGetFirstSkill(ptPlayer);
#line 393
	D2ASSERT(hSkill);
	hCel = sgatSpellSelIcons[gbPlayerType].hCel;
#line 395
	D2ASSERT(hCel);
	nY = 394;
	nX0 = 80;
	nX1 = 80;
	nX2 = 80;
	nX3 = 80;
	fRow = FALSE;
	fRow2 = FALSE;
	fRow3 = FALSE;
	sgtSpellSelList.bCount = 0;
	for (nPass = 0; nPass < 4; nPass++)
	{
		for (hSkill = UnitGetFirstSkill(ptPlayer); hSkill; hSkill = SkillsNodeGetNext(hSkill))
		{
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			dwState = SkillsTestUsable(ptPlayer, hSkill);
			if (dwState)
				dwMode = (dwState == 6) ? 4 : 1;
			else
				dwMode = 0;
			if (ptSkillTxt->Passive)
				continue;
			if (!sgfSpellSelLeft)
				continue;
			if (ptSkillTxt->leftskl)
				continue;
			if (nPass == 0)
			{
				if ((int)ptSkillTxt->dwSkillId == 1)
					continue;
				if (UnitIsBarbarian(ptPlayer))
				{
					if ((int)ptSkillTxt->dwSkillId >= 6)
						continue;
					if ((int)ptSkillTxt->dwSkillId == 5)
						continue;
					UISpellselDrawListSkillIcon(sghSpellSelIcons, ptSkillTxt, dwMode, nX0, nY, 1);
					SPELLSEL_X(sgtSpellSelList.bCount) = nX0;
					SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
					SPELLSEL_SKILL(sgtSpellSelList.bCount) = UISpellselGetSkillId(hSkill);
					sgtSpellSelList.dwMode = dwMode;
					sgtSpellSelList.bCount++;
					nX0 += 48;
				}
				else
				{
					if ((int)ptSkillTxt->dwSkillId >= 6)
						continue;
					UISpellselDrawListSkillIcon(sghSpellSelIcons, ptSkillTxt, dwMode, nX0, nY, 1);
					SPELLSEL_X(sgtSpellSelList.bCount) = nX0;
					SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
					SPELLSEL_SKILL(sgtSpellSelList.bCount) = UISpellselGetSkillId(hSkill);
					sgtSpellSelList.dwMode = dwMode;
					sgtSpellSelList.bCount++;
					nX0 += 48;
				}
			}
			else if (nPass == 1)
			{
				if (ptSkillTxt->skillpage != 1)
					continue;
				if (!fRow)
				{
					nY -= 48;
					UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX1, nY, 1);
					fRow = TRUE;
				}
				else
					UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX1, nY, 1);
				SPELLSEL_X(sgtSpellSelList.bCount) = nX1;

				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				nSkill = UISpellselGetSkillId(hSkill);
				sganSpellSelRowY[0] = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = nSkill;
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX1 += 48;
			}
			else if (nPass == 2)
			{
				if (ptSkillTxt->skillpage != 2)
					continue;
				if (!fRow)
				{
					nY -= 48;
					UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX2, nY, 1);
					fRow = TRUE;
					fRow2 = TRUE;
				}
				else if (fRow2)
					UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX2, nY, 1);
				else
				{
					nY -= 48;
					UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX2, nY, 1);
					fRow2 = TRUE;
				}
				SPELLSEL_X(sgtSpellSelList.bCount) = nX2;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				nSkill = UISpellselGetSkillId(hSkill);
				sganSpellSelRowY[1] = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = nSkill;
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX2 += 48;
			}
			else if (nPass == 3)
			{
				if (ptSkillTxt->skillpage != 3)
					continue;
				if (!fRow)
				{
					nY -= 48;
					UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX3, nY, 1);
					fRow = TRUE;
					fRow3 = TRUE;
				}
				else if (fRow3)
					UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX3, nY, 1);
				else
				{
					nY -= 48;
					UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX3, nY, 1);
					fRow3 = TRUE;
				}
				SPELLSEL_X(sgtSpellSelList.bCount) = nX3;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				nSkill = UISpellselGetSkillId(hSkill);
				sganSpellSelRowY[2] = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = nSkill;
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX3 += 48;
			}
		}
	}
}

void __fastcall UISpellselDrawRightHand(BOOL fNoDraw)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	HCELFILE hCel;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwState;
	DWORD dwMode;
	int nX0, nX1, nX2, nX3;
	int nY;
	BOOL fRow, fRow2, fRow3;
	int nPass;
	int nId;
	int nSkill;

	if (sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	hSkill = UnitGetFirstSkill(ptPlayer);
#line 515
	D2ASSERT(hSkill);
	hCel = sgatSpellSelIcons[gbPlayerType].hCel;
#line 517
	D2ASSERT(hCel);
	nY = 394;
	nX0 = 512;
	nX1 = 512;
	nX2 = 512;
	nX3 = 512;
	fRow = FALSE;
	fRow2 = FALSE;
	fRow3 = FALSE;
	sgtSpellSelList.bCount = 0;
	for (nPass = 0; nPass < 4; nPass++)
	{
		for (hSkill = UnitGetFirstSkill(ptPlayer); hSkill; hSkill = SkillsNodeGetNext(hSkill))
		{
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			dwState = SkillsTestUsable(ptPlayer, hSkill);
			if (dwState)
				dwMode = (dwState == 6) ? 4 : 1;
			else
				dwMode = 0;
			if (ptSkillTxt->Passive)
				continue;
			if (sgfSpellSelLeft)
				continue;
			if (nPass == 0)
			{
				nId = (int)ptSkillTxt->dwSkillId;
				if (nId == 1)
					continue;
				if (nId >= 6)
					continue;
				if (nId == 5)
					continue;
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(sghSpellSelIcons, ptSkillTxt, dwMode, nX0, nY, 0);
				SPELLSEL_X(sgtSpellSelList.bCount) = nX0;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = UISpellselGetSkillId(hSkill);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX0 -= 48;
			}
			else if (nPass == 1)
			{
				if (ptSkillTxt->skillpage != 1)
					continue;
				if (!fRow)
				{
					nY -= 48;
					if (!fNoDraw)
						UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX1, nY, 0);
					fRow = TRUE;
				}
				else if (!fNoDraw)
					UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX1, nY, 0);
				SPELLSEL_X(sgtSpellSelList.bCount) = nX1;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				nSkill = UISpellselGetSkillId(hSkill);
				sganSpellSelRowY[0] = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = nSkill;
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX1 -= 48;
			}
			else if (nPass == 2)
			{
				if (ptSkillTxt->skillpage != 2)
					continue;
				if (!fRow)
				{
					nY -= 48;
					if (!fNoDraw)
						UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX2, nY, 0);
					fRow = TRUE;
					fRow2 = TRUE;
				}
				else if (fRow2)
				{
					if (!fNoDraw)
						UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX2, nY, 0);
				}
				else
				{
					nY -= 48;
					if (!fNoDraw)
						UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX2, nY, 0);
					fRow2 = TRUE;
				}
				SPELLSEL_X(sgtSpellSelList.bCount) = nX2;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				nSkill = UISpellselGetSkillId(hSkill);
				sganSpellSelRowY[1] = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = nSkill;
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX2 -= 48;
			}
			else if (nPass == 3)
			{
				if (ptSkillTxt->skillpage != 3)
					continue;
				if (!fRow)
				{
					nY -= 48;
					if (!fNoDraw)
						UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX3, nY, 0);
					fRow = TRUE;
					fRow3 = TRUE;
				}
				else if (fRow3)
				{
					if (!fNoDraw)
						UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX3, nY, 0);
				}
				else
				{
					nY -= 48;
					if (!fNoDraw)
						UISpellselDrawListSkillIcon(hCel, ptSkillTxt, dwMode, nX3, nY, 0);
					fRow3 = TRUE;
				}
				SPELLSEL_X(sgtSpellSelList.bCount) = nX3;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				nSkill = UISpellselGetSkillId(hSkill);
				sganSpellSelRowY[2] = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = nSkill;
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX3 -= 48;
			}
		}
	}
}

void __fastcall UISpellselDrawLeftHints(void)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwState;
	DWORD dwMode;
	DWORD dwColor;
	int nX0, nX1, nX2, nX3;
	int nY1, nY2, nY3;
	int nLevel;
	int nCursorX, nCursorY;
	int nPass;

	ptPlayer = UnitGetPlayer();
	hSkill = UnitGetFirstSkill(ptPlayer);
#line 622
	D2ASSERT(hSkill);
	nX0 = 80;
	nX1 = 80;
	nX2 = 80;
	nX3 = 80;
	nY1 = sganSpellSelRowY[0];
	nY2 = sganSpellSelRowY[1];
	nY3 = sganSpellSelRowY[2];
	for (nPass = 0; nPass < 4; nPass++)
	{
		for (hSkill = UnitGetFirstSkill(ptPlayer); hSkill; hSkill = SkillsNodeGetNext(hSkill))
		{
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			dwState = SkillsTestUsable(ptPlayer, hSkill);
			if (dwState)
				dwMode = (dwState == 6) ? 4 : 1;
			else
				dwMode = 0;
			if (ptSkillTxt->Passive)
				continue;
			if (!sgfSpellSelLeft)
				continue;
			if (ptSkillTxt->leftskl)
				continue;
			if (nPass == 0)
			{
				if ((int)ptSkillTxt->dwSkillId == 1)
					continue;
				if (UnitIsBarbarian(ptPlayer))
				{
					if ((int)ptSkillTxt->dwSkillId >= 6)
						continue;
					nCursorX = (int)CursorGetX();
					nCursorY = (int)CursorGetY();
					if (nCursorX >= nX0 && nCursorX <= nX0 + 48 && nCursorY >= 346 && nCursorY <= 394)
						dwColor = (dwMode == 1);
					else
						dwColor = 1;
					nCursorX = (int)CursorGetX();
					nCursorY = (int)CursorGetY();
					if (nCursorX >= nX0 && nCursorX <= nX0 + 48 && nCursorY >= 346 && nCursorY <= 394)
						UISkillDescDrawButtonHint((int)ptSkillTxt->dwSkillId, dwColor, 0, nX0, 394);
					nX0 += 48;
				}
				else
				{
					if ((int)ptSkillTxt->dwSkillId >= 6)
						continue;
					nCursorX = (int)CursorGetX();
					nCursorY = (int)CursorGetY();
					if (nCursorX >= nX0 && nCursorX <= nX0 + 48 && nCursorY >= 346 && nCursorY <= 394)
						dwColor = (dwMode == 1);
					else
						dwColor = 1;
					nCursorX = (int)CursorGetX();
					nCursorY = (int)CursorGetY();
					if (nCursorX >= nX0 && nCursorX <= nX0 + 48 && nCursorY >= 346 && nCursorY <= 394)
						UISkillDescDrawButtonHint((int)ptSkillTxt->dwSkillId, dwColor, 0, nX0, 394);
					nX0 += 48;
				}
			}
			else if (nPass == 1)
			{
				if (ptSkillTxt->skillpage != 1)
					continue;
				nLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
				nCursorX = (int)CursorGetX();
				nCursorY = (int)CursorGetY();
				if (nCursorX >= nX1 && nCursorX <= nX1 + 48 && nCursorY >= nY1 - 48 && nCursorY <= nY1)
					dwColor = (dwMode == 1);
				else
					dwColor = 1;
				if (UISpellselTestPointerInBox(nX1, nY1, 48, 48))
					UISkillDescDrawButtonHint((int)ptSkillTxt->dwSkillId, dwColor, nLevel, nX1, nY1);
				nX1 += 48;
			}
			else if (nPass == 2)
			{
				if (ptSkillTxt->skillpage != 2)
					continue;
				nLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
				nCursorX = (int)CursorGetX();
				nCursorY = (int)CursorGetY();
				if (nCursorX >= nX2 && nCursorX <= nX2 + 48 && nCursorY >= nY2 - 48 && nCursorY <= nY2)
					dwColor = (dwMode == 1);
				else
					dwColor = 1;
				if (UISpellselTestPointerInBox(nX2, nY2, 48, 48))
					UISkillDescDrawButtonHint((int)ptSkillTxt->dwSkillId, dwColor, nLevel, nX2, nY2);
				nX2 += 48;
			}
			else if (nPass == 3)
			{
				if (ptSkillTxt->skillpage != 3)
					continue;
				nLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
				if (UISpellselTestPointerInBox(nX3, nY3, 48, 48))
					dwColor = (dwMode == 1);
				else
					dwColor = 1;
				if (UISpellselTestPointerInBox(nX3, nY3, 48, 48))
					UISkillDescDrawButtonHint((int)ptSkillTxt->dwSkillId, dwColor, nLevel, nX3, nY3);
				nX3 += 48;
			}
		}
	}
}

#pragma auto_inline(off)
static BOOL __fastcall UISpellselTestPointerInBox(int nX, int nY, int nWidth, int nHeight)
{
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + nWidth && nCursorY >= nY - nHeight && nCursorY <= nY)
		return TRUE;
	return FALSE;
}
#pragma auto_inline(on)

void __fastcall UISpellselDrawRightHints(void)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwState;
	DWORD dwMode;
	DWORD dwColor;
	int nX0, nX1, nX2, nX3;
	int nY1, nY2, nY3;
	int nLevel;
	int nCursorX, nCursorY;
	int nPass;
	int nId;

	ptPlayer = UnitGetPlayer();
	hSkill = UnitGetFirstSkill(ptPlayer);
#line 687
	D2ASSERT(hSkill);
	nX0 = 512;
	nX1 = 512;
	nX2 = 512;
	nX3 = 512;
	nY1 = sganSpellSelRowY[0];
	nY2 = sganSpellSelRowY[1];
	nY3 = sganSpellSelRowY[2];
	for (nPass = 0; nPass < 4; nPass++)
	{
		for (hSkill = UnitGetFirstSkill(ptPlayer); hSkill; hSkill = SkillsNodeGetNext(hSkill))
		{
			dwState = SkillsTestUsable(ptPlayer, hSkill);
			if (dwState)
				dwMode = (dwState == 6) ? 4 : 1;
			else
				dwMode = 0;
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			if (ptSkillTxt->Passive)
				continue;
			if (sgfSpellSelLeft)
				continue;
			if (nPass == 0)
			{
				nId = (int)ptSkillTxt->dwSkillId;
				if (nId == 1)
					continue;
				if (nId >= 6)
					continue;
				nCursorX = (int)CursorGetX();
				nCursorY = (int)CursorGetY();
				if (nCursorX >= nX0 && nCursorX <= nX0 + 48 && nCursorY >= 346 && nCursorY <= 394)
					dwColor = (dwMode == 1);
				else
					dwColor = 1;
				nCursorX = (int)CursorGetX();
				nCursorY = (int)CursorGetY();
				if (nCursorX >= nX0 && nCursorX <= nX0 + 48 && nCursorY >= 346 && nCursorY <= 394)
					UISkillDescDrawButtonHint((int)ptSkillTxt->dwSkillId, dwColor, 0, nX0, 394);
				nX0 -= 48;
			}
			else if (nPass == 1)
			{
				if (ptSkillTxt->skillpage != 1)
					continue;
				nLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
				nCursorX = (int)CursorGetX();
				nCursorY = (int)CursorGetY();
				if (nCursorX >= nX1 && nCursorX <= nX1 + 48 && nCursorY >= nY1 - 48 && nCursorY <= nY1)
					dwColor = (dwMode == 1);
				else
					dwColor = 1;
				nCursorX = (int)CursorGetX();
				nCursorY = (int)CursorGetY();
				if (nCursorX >= nX1 && nCursorX <= nX1 + 48 && nCursorY >= nY1 - 48 && nCursorY <= nY1)
					UISkillDescDrawButtonHint((int)ptSkillTxt->dwSkillId, dwColor, nLevel, nX1, nY1);
				nX1 -= 48;
			}
			else if (nPass == 2)
			{
				if (ptSkillTxt->skillpage != 2)
					continue;
				nLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
				nCursorX = (int)CursorGetX();
				nCursorY = (int)CursorGetY();
				if (nCursorX >= nX2 && nCursorX <= nX2 + 48 && nCursorY >= nY2 - 48 && nCursorY <= nY2)
					dwColor = (dwMode == 1);
				else
					dwColor = 1;
				nCursorX = (int)CursorGetX();
				nCursorY = (int)CursorGetY();
				if (nCursorX >= nX2 && nCursorX <= nX2 + 48 && nCursorY >= nY2 - 48 && nCursorY <= nY2)
					UISkillDescDrawButtonHint((int)ptSkillTxt->dwSkillId, dwColor, nLevel, nX2, nY2);
				nX2 -= 48;
			}
			else if (nPass == 3)
			{
				if (ptSkillTxt->skillpage != 3)
					continue;
				nLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
				if (UISpellselTestPointerInBox(nX3, nY3, 48, 48))
					dwColor = (dwMode == 1);
				else
					dwColor = 1;
				if (UISpellselTestPointerInBox(nX3, nY3, 48, 48))
					UISkillDescDrawButtonHint((int)ptSkillTxt->dwSkillId, dwColor, nLevel, nX3, nY3);
				nX3 -= 48;
			}
		}
	}
}

static __inline int UISpellselGetScrollSkillId(DWORD hSkill)
{
#line 747
	return (int)SkillsGetNodeTypeRaw(hSkill, (DWORD)D2_THIS_FILE, __LINE__);
}

void __fastcall UISpellselDrawScrollsAndBooks(BOOL fNoDraw)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nX, nY;
	BOOL fScroll1, fScroll2;

	if (sgfSpellSelLeft)
		return;
	hSkill = UnitGetFirstSkill(UnitGetPlayer());
#line 759
	D2ASSERT(hSkill);
	nX = 512;
	nY = ((int *)&sgtSpellSelList)[39 + sgtSpellSelList.bCount] - 48;
	sgnSpellSel1014306c = nY;
	fScroll1 = FALSE;
	fScroll2 = FALSE;
	do
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if ((int)SkillsGetNodeCount(hSkill) > 0)
		{
			switch (ptSkillTxt->dwSkillId)
			{
			case 217:
				if (fScroll1)
					break;
				SPELLSEL_X(sgtSpellSelList.bCount) = nX;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = UISpellselGetScrollSkillId(hSkill);
				sgtSpellSelList.dwMode = 0;
				sgtSpellSelList.bCount++;
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(sghSpellSelIcons, ptSkillTxt, 0, nX, nY, 0);
				nX -= 48;
				fScroll1 = TRUE;
				break;
			case 219:
				if (fScroll2)
					break;
				SPELLSEL_X(sgtSpellSelList.bCount) = nX;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = UISpellselGetScrollSkillId(hSkill);
				sgtSpellSelList.dwMode = 0;
				sgtSpellSelList.bCount++;
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(sghSpellSelIcons, ptSkillTxt, 0, nX, nY, 0);
				nX -= 48;
				fScroll2 = TRUE;
				break;
			case 218:
				SPELLSEL_X(sgtSpellSelList.bCount) = nX;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = UISpellselGetScrollSkillId(hSkill);
				sgtSpellSelList.dwMode = 0;
				sgtSpellSelList.bCount++;
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(sghSpellSelIcons, ptSkillTxt, 0, nX, nY, 0);
				nX -= 48;
				break;
			case 220:
				SPELLSEL_X(sgtSpellSelList.bCount) = nX;
				SPELLSEL_Y(sgtSpellSelList.bCount) = nY;
				SPELLSEL_SKILL(sgtSpellSelList.bCount) = UISpellselGetScrollSkillId(hSkill);
				sgtSpellSelList.dwMode = 0;
				sgtSpellSelList.bCount++;
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(sghSpellSelIcons, ptSkillTxt, 0, nX, nY, 0);
				nX -= 48;
				break;
			}
		}
		if (nX < 80)
		{
			nY -= 48;
			nX = 512;
			sgnSpellSel10143070 = nY;
		}
		hSkill = SkillsNodeGetNext(hSkill);
	}
	while (hSkill);
}

DWORD __fastcall UISpellselGetNumScrollIdentify(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = UnitGetFirstSkill(UnitGetPlayer());
#line 819
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		nCount = (int)SkillsGetNodeCount(hSkill);
		if (nCount > 0 && ptSkillTxt->dwSkillId == 217)
			return (DWORD)nCount;
		hSkill = SkillsNodeGetNext(hSkill);
	}
	while (hSkill);
	return 0;
}

DWORD __fastcall UISpellselGetNumScrollTownportal(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = UnitGetFirstSkill(UnitGetPlayer());
#line 845
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		nCount = (int)SkillsGetNodeCount(hSkill);
		if (nCount > 0 && ptSkillTxt->dwSkillId == 219)
			return (DWORD)nCount;
		hSkill = SkillsNodeGetNext(hSkill);
	}
	while (hSkill);
	return 0;
}

DWORD __fastcall UISpellselGetNumBookIdentify(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = UnitGetFirstSkill(UnitGetPlayer());
#line 871
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		nCount = (int)SkillsGetNodeCount(hSkill);
		if (nCount > 0 && ptSkillTxt->dwSkillId == 218)
			return (DWORD)nCount;
		hSkill = SkillsNodeGetNext(hSkill);
	}
	while (hSkill);
	return 0;
}

DWORD __fastcall UISpellselGetNumBookTownportal(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = UnitGetFirstSkill(UnitGetPlayer());
#line 897
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		nCount = (int)SkillsGetNodeCount(hSkill);
		if (nCount > 0 && ptSkillTxt->dwSkillId == 220)
			return (DWORD)nCount;
		hSkill = SkillsNodeGetNext(hSkill);
	}
	while (hSkill);
	return 0;
}

void __fastcall UISpellselDrawScrollHints(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nX, nY;
	int nCount;
	BOOL fScroll1, fScroll2;

	if (sgfSpellSelLeft)
		return;
	hSkill = UnitGetFirstSkill(UnitGetPlayer());
#line 924
	D2ASSERT(hSkill);
	nX = 512;
	fScroll1 = FALSE;
	fScroll2 = FALSE;
	nY = ((int *)&sgtSpellSelList)[39 + sgtSpellSelList.bCount];
	sgnSpellSel1014306c = nY;
	do
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if ((int)ptSkillTxt->dwSkillId >= 217 && (int)ptSkillTxt->dwSkillId <= 220)
		{
			nCount = (int)SkillsGetNodeCount(hSkill);
			if (nCount > 0)
			{
				switch (ptSkillTxt->dwSkillId)
				{
				case 217:
					sganSpellSelScrolls[0] = nCount;
					if (fScroll1)
						break;
					UISpellselDrawScrollHint(ptSkillTxt, 0, nCount, nX, nY);
					nX -= 48;
					fScroll1 = TRUE;
					break;
				case 219:
					sganSpellSelScrolls[1] = nCount;
					if (fScroll2)
						break;
					UISpellselDrawScrollHint(ptSkillTxt, 0, nCount, nX, nY);
					nX -= 48;
					fScroll2 = TRUE;
					break;
				case 218:
					sganSpellSelScrolls[2] = nCount;
					UISpellselDrawScrollHint(ptSkillTxt, 0, nCount, nX, nY);
					nX -= 48;
					break;
				case 220:
					sganSpellSelScrolls[3] = nCount;
					UISpellselDrawScrollHint(ptSkillTxt, 0, nCount, nX, nY);
					nX -= 48;
					break;
				}
			}
		}
		if (nX < 80)
		{
			nY -= 48;
			nX = 512;
		}
		hSkill = SkillsNodeGetNext(hSkill);
	}
	while (hSkill);
}

static void __fastcall UISpellselDrawScrollHint(const SKILLSTXT *ptSkillTxt, DWORD dwMode, int nCount, int nX, int nY)
{
	char szCount[12];
	const WORD *pwszBreak;
	DWORD dwColor;
	DWORD dwString;
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + 48 && nCursorY >= nY - 48 && nCursorY <= nY)
		dwColor = (dwMode == 1);
	else
		dwColor = 1;
	dwString = 0;
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (!(nCursorX >= nX && nCursorX <= nX + 48 && nCursorY >= nY - 48 && nCursorY <= nY))
		return;
	switch (ptSkillTxt->dwSkillId)
	{
	case 217:
		dwString = 4997;
		break;
	case 218:
		dwString = 5001;
		break;
	case 219:
		dwString = 5005;
		break;
	case 220:
		dwString = 5009;
		break;
	}
	pwszBreak = (const WORD *)D2LangStrGetStringByIndex(3998);
	Unicode wszText[256];
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString + 1));
	D2LangUnicodestrcat(wszText, pwszBreak);
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4188));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3997));
	Unicode wszCount[10];
	wsprintfA(szCount, "%i", nCount);
	D2LangUnicodetoUnicode(wszCount, szCount, 9);
	D2LangUnicodestrcat(wszText, wszCount);
	D2LangUnicodestrcat(wszText, pwszBreak);
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	D2WinFontSetHoverText(wszText, nX, nY - 50, dwColor, 1);
}

void __stdcall UISpellselOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *hUnit;
	int nY;
	BOOL fChosen;
	int nCursorX, nCursorY;
	int nSlotX, nSlotY;
	int i;

	hUnit = UnitGetPlayer();
#line 983
	D2ASSERT(hUnit);
	nY = (int)CursorGetY();
	fChosen = FALSE;
	for (i = 0; i < 40; i++)
	{
		nSlotY = sgtSpellSelList.anY[i];
		nSlotX = sgtSpellSelList.anX[i];
		nCursorX = (int)CursorGetX();
		nCursorY = (int)CursorGetY();
		if (nCursorX >= nSlotX && nCursorX <= nSlotX + 48 && nCursorY >= nSlotY - 48 && nCursorY <= nSlotY)
		{
			MsgSendCommandTwoWords(60, (WORD)sgfSpellSelLeft, (WORD)sgtSpellSelList.anSkill[i]);
			UIChangeState(3, 1, 0);
			sgfSpellSelLeft = 0;
			fChosen = TRUE;
			GameButtonsRelease();
		}
	}
	if (nY <= 431 && !fChosen && UIGetState(3))
		UIChangeState(3, 1, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UISpellselCycleKey(int nStep)
{
	int nDirection;
	int nKey;
	int nFound;
	int i;

	if (UnitTestNoControlUnitOrDead())
		return;
	nDirection = (nStep > 0) ? 1 : -1;
	if (nStep < 0)
		nStep = -nStep;
	if (nStep == 0)
		return;
	nFound = -1;
	nKey = sgnSpellSelKey + nDirection;
	for (i = 0; i < 8; i++)
	{
		if (nKey < 0)
			nKey = 7;
		else if (nKey >= 8)
			nKey = 0;
		if (sganSpellSelKeySkill[nKey] != -1 && sganSpellSelKeyHand[nKey] == 0)
		{
			nFound = nKey;
			if (--nStep == 0)
				break;
		}
		nKey += nDirection;
	}
	if (nFound != -1)
		UISpellselUseKey(nFound);
}

void __fastcall UISpellselUnbindEmptyScrollKeys(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;
	int i, j;

	hSkill = UnitGetFirstSkill(UnitGetPlayer());
#line 1138
	D2ASSERT(hSkill);
	do
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if ((int)ptSkillTxt->dwSkillId >= 217 && (int)ptSkillTxt->dwSkillId <= 220)
		{
			nCount = (int)SkillsGetNodeCount(hSkill);
			switch (ptSkillTxt->dwSkillId)
			{
			case 217:
				for (i = 0; i < 40; i++)
				{
					if (sgtSpellSelList.anSkill[i] != (int)ptSkillTxt->dwSkillId)
						continue;
					for (j = 0; j < 8; j++)
					{
						if (sganSpellSelKeySkill[j] == sgtSpellSelList.anSkill[i] && nCount <= 0)
						{
							sganSpellSelKeySkill[j] = -1;
							sganSpellSelKeyHand[j] = -1;
							MsgSendCommandThreeWords(81, (WORD)j, 65535, 0);
						}
					}
				}
				break;
			case 219:
				for (i = 0; i < 40; i++)
				{
					if (sgtSpellSelList.anSkill[i] != (int)ptSkillTxt->dwSkillId)
						continue;
					for (j = 0; j < 8; j++)
					{
						if (sganSpellSelKeySkill[j] == sgtSpellSelList.anSkill[i] && nCount <= 0)
						{
							sganSpellSelKeySkill[j] = -1;
							sganSpellSelKeyHand[j] = -1;
							MsgSendCommandThreeWords(81, (WORD)j, 65535, 0);
						}
					}
				}
				break;
			}
		}
		hSkill = SkillsNodeGetNext(hSkill);
	}
	while (hSkill);
}

void __fastcall UISpellselBindKeyAtPointer(int nKey)
{
	int nCursorX, nCursorY;
	int nSlotX, nSlotY;
	int i, j;

	for (i = 0; i < 40; i++)
	{
		nSlotY = sgtSpellSelList.anY[i];
		nSlotX = sgtSpellSelList.anX[i];
		nCursorX = (int)CursorGetX();
		nCursorY = (int)CursorGetY();
		if (!(nCursorX >= nSlotX && nCursorX <= nSlotX + 48 && nCursorY >= nSlotY - 48 && nCursorY <= nSlotY))
			continue;
		if (sganSpellSelKeySkill[nKey] != -1)
			MsgSendCommandThreeWords(81, (WORD)nKey, 65535, 0);
		sganSpellSelKeySkill[nKey] = sgtSpellSelList.anSkill[i];
		if (!sgfSpellSelLeft)
			sganSpellSelKeyHand[nKey] = 0;
		else
			sganSpellSelKeyHand[nKey] = 1;
		MsgSendCommandThreeWords(81, (WORD)nKey, (WORD)sganSpellSelKeySkill[nKey], (WORD)sganSpellSelKeyHand[nKey]);
		for (j = 0; j < 8; j++)
		{
			if (sganSpellSelKeySkill[nKey] == sganSpellSelKeySkill[j] && nKey != j)
			{
				sganSpellSelKeySkill[j] = -1;
				sganSpellSelKeyHand[j] = -1;
				MsgSendCommandThreeWords(81, (WORD)j, 65535, 0);
			}
		}
	}
}

void __fastcall UISpellselUseKey(int nKey)
{
	UNIT *ptPlayer;

	if (sganSpellSelKeySkill[nKey] == -1)
		return;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	if (SkillsFindByKey(ptPlayer, sganSpellSelKeySkill[nKey]))
	{
		sgnSpellSelKey = nKey;
		MsgSendCommandTwoWords(60, (WORD)sganSpellSelKeyHand[nKey], (WORD)sganSpellSelKeySkill[nKey]);
		if (sganSpellSelKeyHand[nKey])
			SkillsCacheLeftSkillRaw((DWORD)ptPlayer, (DWORD)sganSpellSelKeySkill[nKey]);
		else
			SkillsCacheRightSkillRaw((DWORD)ptPlayer, (DWORD)sganSpellSelKeySkill[nKey]);
	}
	else
	{
		sganSpellSelKeySkill[nKey] = -1;
		sganSpellSelKeyHand[nKey] = -1;
		MsgSendCommandThreeWords(81, (WORD)nKey, 65535, 0);
	}
}

void __fastcall UISpellselSetKeyBinding(DWORD dwKey, DWORD dwSkillId, DWORD dwHand)
{
	if (dwSkillId == 255)
		dwSkillId = (DWORD)-1;
	sganSpellSelKeySkill[dwKey] = (int)dwSkillId;
	sganSpellSelKeyHand[dwKey] = (int)dwHand;
}

void __fastcall UISpellselBindFreeKeys(void)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nKey;
	int i;

	ptPlayer = UnitGetPlayer();
	hSkill = UnitGetFirstSkill(ptPlayer);
#line 1245
	D2ASSERT(hSkill);
	nKey = 0;
	for (i = 0; i < 40; i++)
	{
		if (sgtSpellSelList.anSkill[i] < 6 || sgtSpellSelList.anSkill[i] >= 217)
			continue;
		for (hSkill = UnitGetFirstSkill(ptPlayer); hSkill; hSkill = SkillsNodeGetNext(hSkill))
		{
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			if (sgtSpellSelList.anSkill[i] != (int)ptSkillTxt->dwSkillId)
				continue;
			if (ptSkillTxt->Passive)
				continue;
			if (nKey > 7)
				continue;
			if (nKey < 8 && sganSpellSelKeySkill[nKey] == -1)
			{
				sganSpellSelKeySkill[nKey] = sgtSpellSelList.anSkill[i];
				if (!sgfSpellSelLeft)
					sganSpellSelKeyHand[nKey] = 0;
				else
					sganSpellSelKeyHand[nKey] = 1;
				MsgSendCommandThreeWords(81, (WORD)nKey, (WORD)sganSpellSelKeySkill[nKey], (WORD)sganSpellSelKeyHand[nKey]);
			}
			nKey++;
		}
	}
}
