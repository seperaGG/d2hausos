#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\spellsel.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"

#define SPELLSEL_KEYS		16
#define SPELLSEL_SLOTS		60

#pragma pack(push, 1)
struct SPELLSELICONS
{
 	HCELFILE	hCel;
 	char		szName[30];
};

struct SPELLSELLIST
{
 	int			anX[SPELLSEL_SLOTS];
 	int			anY[SPELLSEL_SLOTS];
 	int			anSkill[SPELLSEL_SLOTS];
 	int			anOwner[SPELLSEL_SLOTS];
 	BYTE		bCount;
 	DWORD		dwMode;
};

#pragma pack(pop)

static SPELLSELICONS sgatSpellSelIcons[7] =
{
	{ NULL, "Spells\\AmSkillicon" },
	{ NULL, "Spells\\SoSkillicon" },
	{ NULL, "Spells\\NeSkillicon" },
	{ NULL, "Spells\\PaSkillicon" },
	{ NULL, "Spells\\BaSkillicon" },
	{ NULL, "Spells\\DrSkillicon" },
	{ NULL, "Spells\\AsSkillicon" },
};
static int sganSpellSelKeyHand[SPELLSEL_KEYS] = { 0 };
static SPELLSELLIST sgtSpellSelList = { 0 };
static int sganSpellSelRowY[4] = { 0 };
static DWORD sgadwSpellSelUnused6fbfccf8[2] = { 0 };
static int sganSpellSel10143074[SPELLSEL_KEYS] = { 0 };
static DWORD sgadwSpellSel10143098[4] = { 0 };
static int sgnSpellSelKey = 0;
static int sganSpellSelKeySkill[SPELLSEL_KEYS] = { 0 };
static DWORD sgadwSpellSelUnused6fbfcd94[SPELLSEL_KEYS] = { 0 };
static int sganSpellSelKeyOwner[SPELLSEL_KEYS] = { 0 };
HCELFILE sghSpellSelIcons = 0;
static DWORD sgfSpellSelLeft = 0;
static void __fastcall UISpellselDrawLeftKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY);
static void __fastcall UISpellselDrawRightKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY);
BOOL __fastcall UISpellselTestPointerInBox(int nX, int nY, int nWidth, int nHeight);
static void __fastcall UISpellselDrawScrollHint(const SKILLSTXT *ptSkillTxt, DWORD dwMode, int nCount, int nX, int nY);
void __fastcall UISpellselUseKey(int nKey);

void __fastcall UISpellselInit(void)
{
	int i;

	sghSpellSelIcons = UILoadCel("Spells\\Skillicon");
	sgatSpellSelIcons[gbPlayerType].hCel = UILoadCel(sgatSpellSelIcons[gbPlayerType].szName);
	for (i = 0; i < SPELLSEL_KEYS; i++)
		sganSpellSel10143074[i] = -1;
	for (i = 0; i < SPELLSEL_KEYS; i++)
		sganSpellSelKeyOwner[i] = -1;
	for (i = 0; i < SPELLSEL_KEYS; i++)
		sganSpellSelKeyHand[i] = -1;
	for (i = 0; i < SPELLSEL_KEYS; i++)
		sganSpellSelKeySkill[i] = -1;
	memset(&sgtSpellSelList, 0, sizeof(sgtSpellSelList));
	for (i = 0; i < SPELLSEL_SLOTS; i++)
		sgtSpellSelList.anOwner[i] = -1;
	sgadwSpellSel10143098[0] = 0;
	sgadwSpellSel10143098[1] = 0;
	sgadwSpellSel10143098[2] = 0;
	sgadwSpellSel10143098[3] = 0;
}

void __fastcall UISpellselShutdown(void)
{
	int i;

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
	for (i = 0; i < 7; i++)
	{
		if (sgatSpellSelIcons[i].hCel)
		{
			ArchiveFreeCel(sgatSpellSelIcons[i].hCel);
			sgatSpellSelIcons[i].hCel = NULL;
		}
	}
}

static __inline HCELFILE UISpellselGetSkillIconCel(const SKILLSTXT *ptSkillTxt)
{
	int nClass;

	nClass = (int)SkillsGetTypeCharClassRaw(ptSkillTxt->dwSkillId);
	if (nClass >= 0 && nClass < 7)
	{
		if (!sgatSpellSelIcons[nClass].hCel)
			sgatSpellSelIcons[nClass].hCel = UILoadCel(sgatSpellSelIcons[nClass].szName);
		return sgatSpellSelIcons[nClass].hCel;
	}
	return sghSpellSelIcons;
}

HCELFILE __fastcall UISpellselGetClassIconCel(const SKILLSTXT *ptSkillTxt)
{
	if (!ptSkillTxt)
		return sgatSpellSelIcons[gbPlayerType].hCel;
	return UISpellselGetSkillIconCel(ptSkillTxt);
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

void __fastcall UISpellselDrawSkillHint(SKILLSTXT *ptSkill, DWORD dwIconMode, DWORD dwLevel, int nCharges, int nX, int nY)
{
	DWORD dwColor;

	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
	{
		if (dwIconMode == 1)
		{
			dwColor = 1;
		}
		else
		{
			dwColor = 0;
		}
	}
	else
	{
		dwColor = 1;
	}
	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
	{
		UISkillDescDrawButtonHint((int)ptSkill->dwSkillId, dwColor, (int)dwLevel, nCharges, nX, nY);
	}
}

void __fastcall UISpellselWriteKeyLabel(DWORD dwCommand, int nX, int nY, DWORD dwColor)
{
	int nLength;
	int nWidth;

	if (UICmdTblFindKey(dwCommand, 1) == 65535)
		return;
	Unicode wszKey[100];
	Unicode::strcpy(wszKey, (const Unicode *)UICmdTblFormatKeyShortName(dwCommand, 1));
	nLength = Unicode::strlen(wszKey);
	if (D2WinFontGetTextWidth(wszKey) > 40)
	{
		do
			wszKey[nLength--].wChar = 0;
		while (D2WinFontGetTextWidth(wszKey) > 40);
	}
	nWidth = D2WinFontGetTextWidth(wszKey);
	if (nWidth > 13)
		nX += 13 - nWidth;
	D2WinFontDrawText(wszKey, nX, nY, dwColor, 0);
}

void UISpellselDrawChargesText(Unicode *pwszText, int nX, int nY)
{
	int nLength;
	int nWidth;
	int nTextX;
	int nTextY;

	nLength = Unicode::strlen(pwszText);
	if (D2WinFontGetTextWidth(pwszText) > 40)
	{
		do
			pwszText[nLength--].wChar = 0;
		while (D2WinFontGetTextWidth(pwszText) > 40);
	}
	nTextX = nX + 6;
	nTextY = nY - 1;
	nWidth = D2WinFontGetTextWidth(pwszText);
	if (nWidth > 13)
		nTextX += 13 - nWidth;
	D2WinFontDrawText(pwszText, nTextX, nTextY, 3, 0);
}

BOOL __fastcall UISpellselTestPointerInBox(int nX, int nY, int nWidth, int nHeight)
{
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (nCursorX >= nX && nCursorX <= nX + nWidth && nCursorY >= nY - nHeight && nCursorY <= nY)
		return TRUE;
	return FALSE;
}

void __fastcall UISpellselDrawSkillIcon(HCELFILE hCelFile, SKILLSTXT *ptSkill, int nOwner, int nCharges, DWORD dwIconMode, int nX, int nY, DWORD dwLeftSkill)
{
	D2CELCONTEXT tCelContext;
	char szCharges[100];
	DWORD dwFrame;
	DWORD dwMode;
	UNIT *ptPlayer;
	DWORD dwInventory;
	UNIT *ptItem;
	UNIT *ptOther;
	UNIT *ptSecond;

	dwFrame = ptSkill->iconcel;
	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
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
		UISpellselDrawLeftKeyNames(ptSkill, nOwner, nX, nY);
	else
		UISpellselDrawRightKeyNames(ptSkill, nOwner, nX, nY);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer && (dwInventory = ptPlayer->ptInventory) != 0)
	{
		switch (ptSkill->dwSkillId)
		{
		case 2:
			ptItem = (UNIT *)D2CommonOrdinal10258(dwInventory);
			if (ptItem && D2CommonOrdinal10759((DWORD)ptItem) && D2CommonOrdinal10767((DWORD)ptItem))
				nCharges = StatsUnitGetValue(ptItem, 70);
			break;
		case 4:
			ptItem = (UNIT *)D2CommonOrdinal10258(dwInventory);
			ptOther = (UNIT *)D2CommonOrdinal10257(dwInventory, 4);
			ptSecond = (UNIT *)D2CommonOrdinal10257(dwInventory, 5);
			if (ptItem == ptOther)
				ptOther = ptSecond;
			if (ptOther && D2CommonOrdinal10731((DWORD)ptOther, 45) && D2CommonOrdinal10759((DWORD)ptOther) && D2CommonOrdinal10767((DWORD)ptOther))
				nCharges = StatsUnitGetValue(ptOther, 70);
			break;
		}
	}
	Unicode wszCharges[100];
	if (nCharges > 0)
	{
		D2LangUnicodetoUnicode(wszCharges, itoa(nCharges, szCharges, 10), 100);
		UISpellselDrawChargesText(wszCharges, nX, nY);
	}
}

static void __fastcall UISpellselDrawLeftKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY)
{
	if (sganSpellSelKeySkill[0] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[0] == nOwner && sganSpellSelKeySkill[0] != -1 && sganSpellSelKeyHand[0] == 1)
	{
		UISpellselWriteKeyLabel(14, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[1] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[1] == nOwner && sganSpellSelKeySkill[1] != -1 && sganSpellSelKeyHand[1] == 1)
	{
		UISpellselWriteKeyLabel(15, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[2] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[2] == nOwner && sganSpellSelKeySkill[2] != -1 && sganSpellSelKeyHand[2] == 1)
	{
		UISpellselWriteKeyLabel(16, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[3] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[3] == nOwner && sganSpellSelKeySkill[3] != -1 && sganSpellSelKeyHand[3] == 1)
	{
		UISpellselWriteKeyLabel(17, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[4] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[4] == nOwner && sganSpellSelKeySkill[4] != -1 && sganSpellSelKeyHand[4] == 1)
	{
		UISpellselWriteKeyLabel(18, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[5] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[5] == nOwner && sganSpellSelKeySkill[5] != -1 && sganSpellSelKeyHand[5] == 1)
	{
		UISpellselWriteKeyLabel(19, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[6] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[6] == nOwner && sganSpellSelKeySkill[6] != -1 && sganSpellSelKeyHand[6] == 1)
	{
		UISpellselWriteKeyLabel(20, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[7] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[7] == nOwner && sganSpellSelKeySkill[7] != -1 && sganSpellSelKeyHand[7] == 1)
	{
		UISpellselWriteKeyLabel(21, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[8] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[8] == nOwner && sganSpellSelKeySkill[8] != -1 && sganSpellSelKeyHand[8] == 1)
	{
		UISpellselWriteKeyLabel(46, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[9] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[9] == nOwner && sganSpellSelKeySkill[9] != -1 && sganSpellSelKeyHand[9] == 1)
	{
		UISpellselWriteKeyLabel(47, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[10] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[10] == nOwner && sganSpellSelKeySkill[10] != -1 && sganSpellSelKeyHand[10] == 1)
	{
		UISpellselWriteKeyLabel(48, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[11] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[11] == nOwner && sganSpellSelKeySkill[11] != -1 && sganSpellSelKeyHand[11] == 1)
	{
		UISpellselWriteKeyLabel(49, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[12] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[12] == nOwner && sganSpellSelKeySkill[12] != -1 && sganSpellSelKeyHand[12] == 1)
	{
		UISpellselWriteKeyLabel(50, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[13] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[13] == nOwner && sganSpellSelKeySkill[13] != -1 && sganSpellSelKeyHand[13] == 1)
	{
		UISpellselWriteKeyLabel(51, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[14] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[14] == nOwner && sganSpellSelKeySkill[14] != -1 && sganSpellSelKeyHand[14] == 1)
	{
		UISpellselWriteKeyLabel(52, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[15] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[15] == nOwner && sganSpellSelKeySkill[15] != -1 && sganSpellSelKeyHand[15] == 1)
	{
		UISpellselWriteKeyLabel(53, nX + 34, nY - 35, 4);
	}
}

static void __fastcall UISpellselDrawRightKeyNames(const SKILLSTXT *ptSkillTxt, int nOwner, int nX, int nY)
{
	if (sganSpellSelKeySkill[0] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[0] == nOwner && sganSpellSelKeySkill[0] != -1 && sganSpellSelKeyHand[0] == 0)
	{
		UISpellselWriteKeyLabel(14, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[1] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[1] == nOwner && sganSpellSelKeySkill[1] != -1 && sganSpellSelKeyHand[1] == 0)
	{
		UISpellselWriteKeyLabel(15, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[2] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[2] == nOwner && sganSpellSelKeySkill[2] != -1 && sganSpellSelKeyHand[2] == 0)
	{
		UISpellselWriteKeyLabel(16, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[3] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[3] == nOwner && sganSpellSelKeySkill[3] != -1 && sganSpellSelKeyHand[3] == 0)
	{
		UISpellselWriteKeyLabel(17, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[4] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[4] == nOwner && sganSpellSelKeySkill[4] != -1 && sganSpellSelKeyHand[4] == 0)
	{
		UISpellselWriteKeyLabel(18, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[5] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[5] == nOwner && sganSpellSelKeySkill[5] != -1 && sganSpellSelKeyHand[5] == 0)
	{
		UISpellselWriteKeyLabel(19, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[6] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[6] == nOwner && sganSpellSelKeySkill[6] != -1 && sganSpellSelKeyHand[6] == 0)
	{
		UISpellselWriteKeyLabel(20, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[7] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[7] == nOwner && sganSpellSelKeySkill[7] != -1 && sganSpellSelKeyHand[7] == 0)
	{
		UISpellselWriteKeyLabel(21, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[8] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[8] == nOwner && sganSpellSelKeySkill[8] != -1 && sganSpellSelKeyHand[8] == 0)
	{
		UISpellselWriteKeyLabel(46, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[9] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[9] == nOwner && sganSpellSelKeySkill[9] != -1 && sganSpellSelKeyHand[9] == 0)
	{
		UISpellselWriteKeyLabel(47, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[10] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[10] == nOwner && sganSpellSelKeySkill[10] != -1 && sganSpellSelKeyHand[10] == 0)
	{
		UISpellselWriteKeyLabel(48, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[11] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[11] == nOwner && sganSpellSelKeySkill[11] != -1 && sganSpellSelKeyHand[11] == 0)
	{
		UISpellselWriteKeyLabel(49, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[12] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[12] == nOwner && sganSpellSelKeySkill[12] != -1 && sganSpellSelKeyHand[12] == 0)
	{
		UISpellselWriteKeyLabel(50, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[13] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[13] == nOwner && sganSpellSelKeySkill[13] != -1 && sganSpellSelKeyHand[13] == 0)
	{
		UISpellselWriteKeyLabel(51, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[14] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[14] == nOwner && sganSpellSelKeySkill[14] != -1 && sganSpellSelKeyHand[14] == 0)
	{
		UISpellselWriteKeyLabel(52, nX + 34, nY - 35, 4);
	}
	if (sganSpellSelKeySkill[15] == (int)ptSkillTxt->dwSkillId && sganSpellSelKeyOwner[15] == nOwner && sganSpellSelKeySkill[15] != -1 && sganSpellSelKeyHand[15] == 0)
	{
		UISpellselWriteKeyLabel(53, nX + 34, nY - 35, 4);
	}
}

void __fastcall UISpellselDrawListSkillIcon(const SKILLSTXT *ptSkillTxt, int nOwner, int nCharges, DWORD dwMode, int nX, int nY, DWORD fLeft)
{
	D2CELCONTEXT tCelContext;
	char szCharges[100];
	HCELFILE hCelFile;
	DWORD dwFrame;
	DWORD dwDrawMode;

	hCelFile = UISpellselGetSkillIconCel(ptSkillTxt);
	dwFrame = ptSkillTxt->iconcel;
	if (UISpellselTestPointerInBox(nX, nY, 48, 48))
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
		UISpellselDrawLeftKeyNames(ptSkillTxt, nOwner, nX, nY);
	else
		UISpellselDrawRightKeyNames(ptSkillTxt, nOwner, nX, nY);
	Unicode wszCharges[100];
	if (nCharges > 0)
	{
		D2LangUnicodetoUnicode(wszCharges, itoa(nCharges, szCharges, 10), 100);
		UISpellselDrawChargesText(wszCharges, nX, nY);
	}
}

void __fastcall UISpellselDrawLeftHand(void);
void __fastcall UISpellselDrawRightHand(BOOL fNoDraw);
void __fastcall UISpellselDrawLeftHints(void);
void __fastcall UISpellselDrawRightHints(void);

void __fastcall UISpellselDraw(void)
{
	int i;

	memset(&sgtSpellSelList, 0, sizeof(sgtSpellSelList));
	for (i = 0; i < SPELLSEL_SLOTS; i++)
		sgtSpellSelList.anOwner[i] = -1;
	UISpellselDrawLeftHand();
	UISpellselDrawRightHand(FALSE);
	UISpellselDrawLeftHints();
	UISpellselDrawRightHints();
}

void __fastcall UISpellselDrawLeftHand(void)
{
	int nX0, nX1, nX2, nX3, nX4;
	UNIT *ptPlayer;
	DWORD hSkill;
	DWORD hNext;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwMode;
	int nY;
	int nRow;
	int nPass;
	int nOwner;
	int nCharges;
	BOOL fItem;

	if (!sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	nRow = 0;
	sgtSpellSelList.bCount = 0;
	nY = gnScreenHeight - 86;
	nX0 = 80;
	nX1 = 80;
	nX2 = 80;
	nX3 = 80;
	nX4 = 80;
	for (nPass = 0; nPass < 5; nPass++)
	{
		for (hSkill = UnitGetFirstSkill(ptPlayer); hSkill; hSkill = hNext)
		{
			hNext = SkillsNodeGetNext(hSkill);
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			if (ptSkillTxt->leftskl)
				continue;
			if (ptSkillTxt->Passive)
				continue;
			if ((int)ptSkillTxt->dwSkillId == 1 || (int)ptSkillTxt->dwSkillId == 5)
				continue;
			nCharges = 0;
			nOwner = -1;
			fItem = D2CommonOrdinal10955(hSkill, (DWORD)&nOwner, 0, 0, (DWORD)&nCharges);
			if (nPass < 4)
			{
				if (fItem)
					continue;
				if (nPass != ptSkillTxt->skillpage)
					continue;
			}
			else if (!fItem)
				continue;
			dwMode = UISpellselCalcIconMode(ptPlayer, hSkill);
			if (nRow < nPass)
			{
				nY -= 48;
				nRow = nPass;
			}
			switch (nPass)
			{
			case 0:
				if ((int)ptSkillTxt->dwSkillId == 5 || (int)ptSkillTxt->dwSkillId >= 6)
					break;
				UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX0, nY, 1);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX0;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX0 += 48;
				break;
			case 1:
				UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX1, nY, 1);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX1;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX1 += 48;
				sganSpellSelRowY[0] = nY;
				break;
			case 2:
				UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX2, nY, 1);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX2;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX2 += 48;
				sganSpellSelRowY[1] = nY;
				break;
			case 3:
				UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX3, nY, 1);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX3;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX3 += 48;
				sganSpellSelRowY[2] = nY;
				break;
			case 4:
				UISpellselDrawListSkillIcon(ptSkillTxt, nOwner, nCharges, dwMode, nX4, nY, 1);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX4;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX4 += 48;
				sganSpellSelRowY[3] = nY;
				break;
			}
		}
	}
}

void __fastcall UISpellselDrawRightHand(BOOL fNoDraw)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	DWORD hNext;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwMode;
	int nX0, nX1, nX2, nX3, nX4;
	int nY;
	int nRow;
	int nPass;
	int nOwner;
	int nCharges;
	BOOL fItem;
	BOOL fScroll217, fScroll219;

	if (sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	nRow = 0;
	fScroll217 = FALSE;
	fScroll219 = FALSE;
	nY = gnScreenHeight - 86;
	nX0 = gnScreenWidth - 128;
	nX1 = gnScreenWidth - 128;
	nX2 = gnScreenWidth - 128;
	nX3 = gnScreenWidth - 128;
	nX4 = gnScreenWidth - 128;
	sgtSpellSelList.bCount = 0;
	for (nPass = 0; nPass < 5; nPass++)
	{
		for (hSkill = UnitGetFirstSkill(ptPlayer); hSkill; hSkill = hNext)
		{
			hNext = SkillsNodeGetNext(hSkill);
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			if (ptSkillTxt->Passive)
				continue;
			if ((int)ptSkillTxt->dwSkillId == 1 || (int)ptSkillTxt->dwSkillId == 5)
				continue;
			nCharges = 0;
			nOwner = -1;
			fItem = D2CommonOrdinal10955(hSkill, (DWORD)&nOwner, 0, 0, (DWORD)&nCharges);
			if (!fItem && (int)SkillsGetNodeCount(hSkill) > 0 && (int)ptSkillTxt->dwSkillId >= 217 && (int)ptSkillTxt->dwSkillId <= 220)
				fItem = TRUE;
			if (nPass < 4)
			{
				if (fItem)
					continue;
				if (nPass != ptSkillTxt->skillpage)
					continue;
			}
			else if (!fItem)
				continue;
			dwMode = UISpellselCalcIconMode(ptPlayer, hSkill);
			if (nRow < nPass)
			{
				nY -= 48;
				nRow = nPass;
			}
			switch (nPass)
			{
			case 0:
				if ((int)ptSkillTxt->dwSkillId >= 6)
					break;
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX0, nY, 0);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX0;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX0 -= 48;
				break;
			case 1:
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX1, nY, 0);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX1;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX1 -= 48;
				sganSpellSelRowY[0] = nY;
				break;
			case 2:
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX2, nY, 0);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX2;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX2 -= 48;
				sganSpellSelRowY[1] = nY;
				break;
			case 3:
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, -1, 0, dwMode, nX3, nY, 0);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX3;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX3 -= 48;
				sganSpellSelRowY[2] = nY;
				break;
			case 4:
				switch (ptSkillTxt->dwSkillId)
				{
				case 217:
					if (fScroll217)
						continue;
					fScroll217 = TRUE;
					break;
				case 219:
					if (fScroll219)
						continue;
					fScroll219 = TRUE;
					break;
				}
				if (!fNoDraw)
					UISpellselDrawListSkillIcon(ptSkillTxt, nOwner, nCharges, dwMode, nX4, nY, 0);
				sgtSpellSelList.anX[sgtSpellSelList.bCount] = nX4;
				sgtSpellSelList.anY[sgtSpellSelList.bCount] = nY;
				sgtSpellSelList.anSkill[sgtSpellSelList.bCount] = (int)SkillsGetNodeTypeRaw(hSkill);
				D2CommonOrdinal10955(hSkill, (DWORD)&sgtSpellSelList.anOwner[sgtSpellSelList.bCount], 0, 0, 0);
				sgtSpellSelList.dwMode = dwMode;
				sgtSpellSelList.bCount++;
				nX4 -= 48;
				sganSpellSelRowY[3] = nY;
				break;
			}
		}
	}
}

void __fastcall UISpellselDrawLeftHints(void)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	DWORD hNext;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwMode;
	int nX0, nX1, nX2, nX3, nX4;
	int nY0, nY1, nY2, nY3, nY4;
	int nPass;
	int nLevel;
	int nCharges;
	BOOL fItem;

	if (!sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	nX0 = 80;
	nX1 = 80;
	nX2 = 80;
	nX3 = 80;
	nY0 = gnScreenHeight - 86;
	nY1 = sganSpellSelRowY[0];
	nY2 = sganSpellSelRowY[1];
	nX4 = 80;
	nY3 = sganSpellSelRowY[2];
	nY4 = sganSpellSelRowY[3];
	for (nPass = 0; nPass < 5; nPass++)
	{
		for (hSkill = UnitGetFirstSkill(ptPlayer); hSkill; hSkill = hNext)
		{
			hNext = SkillsNodeGetNext(hSkill);
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			if (ptSkillTxt->leftskl)
			{
				continue;
			}
			if (ptSkillTxt->Passive)
			{
				continue;
			}
			if ((int)ptSkillTxt->dwSkillId == 1 || (int)ptSkillTxt->dwSkillId == 5)
			{
				continue;
			}
			nLevel = 0;
			nCharges = 0;
			fItem = D2CommonOrdinal10955(hSkill, 0, 0, (DWORD)&nLevel, (DWORD)&nCharges);
			if (nPass < 4)
			{
				if (fItem)
				{
					continue;
				}
				if (nPass != ptSkillTxt->skillpage)
				{
					continue;
				}
			}
			else if (!fItem)
			{
				continue;
			}
			dwMode = UISpellselCalcIconMode(ptPlayer, hSkill);
			switch (nPass)
			{
			case 0:
				if ((int)ptSkillTxt->dwSkillId >= 6)
					break;
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, 0, 0, nX0, nY0);
				nX0 += 48;
				break;
			case 1:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, SkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX1, nY1);
				nX1 += 48;
				break;
			case 2:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, SkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX2, nY2);
				nX2 += 48;
				break;
			case 3:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, SkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX3, nY3);
				nX3 += 48;
				break;
			case 4:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, nLevel, nCharges, nX4, nY4);
				nX4 += 48;
				break;
			}
		}
	}
}

void __fastcall UISpellselDrawRightHints(void)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	DWORD hNext;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwMode;
	int nX0, nX1, nX2, nX3, nX4;
	int nY0, nY1, nY2, nY3, nY4;
	int nPass;
	int nLevel;
	int nCharges;
	int nCount;
	BOOL fItem;
	BOOL fScroll217, fScroll219;

	if (sgfSpellSelLeft)
		return;
	ptPlayer = UnitGetPlayer();
	nX0 = gnScreenWidth - 128;
	nX1 = gnScreenWidth - 128;
	nX2 = gnScreenWidth - 128;
	nX3 = gnScreenWidth - 128;
	nX4 = gnScreenWidth - 128;
	nY0 = gnScreenHeight - 86;
	nY1 = sganSpellSelRowY[0];
	nY2 = sganSpellSelRowY[1];
	nY3 = sganSpellSelRowY[2];
	nY4 = sganSpellSelRowY[3];
	nLevel = 0;
	fScroll217 = FALSE;
	fScroll219 = FALSE;
	for (nPass = 0; nPass < 5; nPass++)
	{
		for (hSkill = UnitGetFirstSkill(ptPlayer); hSkill; hSkill = hNext)
		{
			hNext = SkillsNodeGetNext(hSkill);
			ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
			nCount = 0;
			if (ptSkillTxt->Passive)
			{
				continue;
			}
			if ((int)ptSkillTxt->dwSkillId == 1 || (int)ptSkillTxt->dwSkillId == 5)
			{
				continue;
			}
			nLevel = 0;
			nCharges = 0;
			fItem = D2CommonOrdinal10955(hSkill, 0, 0, (DWORD)&nLevel, (DWORD)&nCharges);
			if (!fItem && (nCount = (int)SkillsGetNodeCount(hSkill)) > 0 && (int)ptSkillTxt->dwSkillId >= 217 && (int)ptSkillTxt->dwSkillId <= 220)
				fItem = TRUE;
			if (nPass < 4)
			{
				if (fItem)
				{
					continue;
				}
				if (nPass != ptSkillTxt->skillpage)
				{
					continue;
				}
			}
			else if (!fItem)
			{
				continue;
			}
			dwMode = UISpellselCalcIconMode(ptPlayer, hSkill);
			switch (nPass)
			{
			case 0:
				if ((int)ptSkillTxt->dwSkillId >= 6)
					break;
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, nLevel, 0, nX0, nY0);
				nX0 -= 48;
				break;
			case 1:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, SkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX1, nY1);
				nX1 -= 48;
				break;
			case 2:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, SkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX2, nY2);
				nX2 -= 48;
				break;
			case 3:
				UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, SkillsCalcNodeLevel(ptPlayer, hSkill, 1), 0, nX3, nY3);
				nX3 -= 48;
				break;
			case 4:
				switch (ptSkillTxt->dwSkillId)
				{
				case 217:
					if (fScroll217)
					{
						continue;
					}
					fScroll217 = TRUE;
					break;
				case 219:
					if (fScroll219)
					{
						continue;
					}
					fScroll219 = TRUE;
					break;
				}
				if (!nCount)
					UISpellselDrawSkillHint((SKILLSTXT *)ptSkillTxt, dwMode, nLevel, nCharges, nX4, nY4);
				else
					UISpellselDrawScrollHint(ptSkillTxt, dwMode, nCount, nX4, nY4);
				nX4 -= 48;
				break;
			}
		}
	}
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

DWORD __fastcall UISpellselGetNumScrollIdentify(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = UnitGetFirstSkill(UnitGetPlayer());
#line 1029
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
#line 1055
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
#line 1081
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
#line 1107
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

void __stdcall UISpellselOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *hUnit;
	DWORD hSkill;
	int nY;
	BOOL fChosen;
	int nCharges;
	int i;

	hUnit = UnitGetPlayer();
#line 1134
	D2ASSERT(hUnit);
	nY = (int)CursorGetY();
	fChosen = FALSE;
	for (i = 0; i < SPELLSEL_SLOTS; i++)
	{
		if (!UISpellselTestPointerInBox(sgtSpellSelList.anX[i], sgtSpellSelList.anY[i], 48, 48))
			continue;
		hSkill = D2CommonOrdinal10949((DWORD)UnitGetPlayer(), (DWORD)sgtSpellSelList.anSkill[i], (DWORD)sgtSpellSelList.anOwner[i]);
		if (D2CommonOrdinal10957(hSkill) != -1 && D2CommonOrdinal10955(hSkill, 0, 0, 0, (DWORD)&nCharges) && nCharges <= 0)
		{
			if (UIGetState(3))
				UIChangeState(3, 1, 0);
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		MsgSendCommandTwoDwords(60, sgtSpellSelList.anSkill[i] + (sgfSpellSelLeft ? 0x80000000 : 0), sgtSpellSelList.anOwner[i]);
		UIChangeState(3, 1, 0);
		sgfSpellSelLeft = 0;
		fChosen = TRUE;
		GameButtonsRelease();
	}
	if (nY <= gnScreenHeight - 49 && !fChosen && UIGetState(3))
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
	for (i = 0; i < SPELLSEL_KEYS; i++)
	{
		if (nKey < 0)
			nKey = SPELLSEL_KEYS - 1;
		else if (nKey >= SPELLSEL_KEYS)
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

void __fastcall UISpellselUnbindSkillKeys(const SKILLSTXT *ptSkillTxt, int nCount);

void __fastcall UISpellselUnbindEmptyScrollKeys(void)
{
	DWORD hSkill;
	const SKILLSTXT *ptSkillTxt;
	int nCount;

	hSkill = UnitGetFirstSkill(UnitGetPlayer());
#line 1318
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
				UISpellselUnbindSkillKeys(ptSkillTxt, nCount);
				break;
			case 219:
				UISpellselUnbindSkillKeys(ptSkillTxt, nCount);
				break;
			}
		}
		hSkill = SkillsNodeGetNext(hSkill);
	}
	while (hSkill);
}

void __fastcall UISpellselUnbindSkillKeys(const SKILLSTXT *ptSkillTxt, int nCount)
{
	int nKey;

	for (int i = 0; i < SPELLSEL_SLOTS; i++)
	{
		if (sgtSpellSelList.anSkill[i] != (int)ptSkillTxt->dwSkillId)
		{
			continue;
		}
		for (int j = 0; j < SPELLSEL_KEYS; j++)
		{
			if (sganSpellSelKeySkill[j] != sgtSpellSelList.anSkill[i])
			{
				continue;
			}
			if (nCount <= 0)
			{
				sganSpellSelKeySkill[j] = -1;
				sganSpellSelKeyHand[j] = -1;
				sganSpellSelKeyOwner[j] = -1;
				nKey = (j << 16) + 65535;
				MsgSendCommandTwoDwords(81, nKey, (DWORD)-1);
			}
		}
	}
}

void __fastcall UISpellselBindKeyAtPointer(int nKey)
{
	int i, j;

	for (i = 0; i < SPELLSEL_SLOTS; i++)
	{
		if (!UISpellselTestPointerInBox(sgtSpellSelList.anX[i], sgtSpellSelList.anY[i], 48, 48))
			continue;
		if (sganSpellSelKeySkill[nKey] != -1)
			MsgSendCommandTwoDwords(81, (nKey << 16) + 65535, (DWORD)-1);
		sganSpellSelKeySkill[nKey] = sgtSpellSelList.anSkill[i];
		if (!sgfSpellSelLeft)
			sganSpellSelKeyHand[nKey] = 0;
		else
			sganSpellSelKeyHand[nKey] = 1;
		sganSpellSelKeyOwner[nKey] = sgtSpellSelList.anOwner[i];
		MsgSendCommandTwoDwords(81, (nKey << 16) + sganSpellSelKeySkill[nKey] + (sganSpellSelKeyHand[nKey] ? 32768 : 0), sganSpellSelKeyOwner[nKey]);
		for (j = 0; j < SPELLSEL_KEYS; j++)
		{
			if (sganSpellSelKeySkill[nKey] == sganSpellSelKeySkill[j] && sganSpellSelKeyOwner[nKey] == sganSpellSelKeyOwner[j] && nKey != j)
			{
				sganSpellSelKeySkill[j] = -1;
				sganSpellSelKeyHand[j] = -1;
				sganSpellSelKeyOwner[j] = -1;
				MsgSendCommandTwoDwords(81, (j << 16) + 65535, (DWORD)-1);
			}
		}
	}
}

void __fastcall UISpellselUseKey(int nKey)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	int nCharges;

	if (sganSpellSelKeySkill[nKey] == -1)
		return;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hSkill = D2CommonOrdinal10949((DWORD)ptPlayer, (DWORD)sganSpellSelKeySkill[nKey], (DWORD)sganSpellSelKeyOwner[nKey]);
	if (!hSkill)
		return;
	if (D2CommonOrdinal10957(hSkill) != -1 && D2CommonOrdinal10955(hSkill, 0, 0, 0, (DWORD)&nCharges) && nCharges <= 0)
		return;
	sgnSpellSelKey = nKey;
	MsgSendCommandTwoDwords(60, sganSpellSelKeySkill[nKey] + (sganSpellSelKeyHand[nKey] ? 0x80000000 : 0), sganSpellSelKeyOwner[nKey]);
	if (sganSpellSelKeyHand[nKey])
		SkillsCacheLeftSkillRaw((DWORD)ptPlayer, (DWORD)sganSpellSelKeySkill[nKey], (DWORD)sganSpellSelKeyOwner[nKey]);
	else
		SkillsCacheRightSkillRaw((DWORD)ptPlayer, (DWORD)sganSpellSelKeySkill[nKey], (DWORD)sganSpellSelKeyOwner[nKey]);
}

void __fastcall UISpellselSetKeyBinding(DWORD dwKey, int nSkill, DWORD dwHand, int nOwner)
{
	sganSpellSelKeySkill[dwKey] = nSkill;
	sganSpellSelKeyHand[dwKey] = (int)dwHand;
	sganSpellSelKeyOwner[dwKey] = nOwner;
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
