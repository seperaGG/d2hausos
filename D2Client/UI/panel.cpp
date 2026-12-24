#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\panel.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
#include "D2Common.imports.h"

#define NUM_PANELBELTS		1

typedef long double PANELX87;

typedef float (__stdcall *PFNPANELANGLE)(int nAngle);
#define PanelFogCosine	((PFNPANELANGLE)D2QSSocketCosine)
#define PanelFogSine	((PFNPANELANGLE)D2QSSocketSine)

struct PANELGLOBES
{
 	DWORD		field_000;
 	BYTE		unobserved_004[904];
 	int			field_38c;
 	int			field_390;
 	BYTE		unobserved_394[904];
 	int			field_71c;
 	int			field_720;
 	D2SEED		tSeed;
 	HCELFILE	ahCelFiles[5];
 	int			anLeft[80];
 	int			anRight[80];
 	int			anSteps[16];
};

struct PANELSTACKWARN
{
 	DWORD		dwKind;
 	DWORD		dwFrame;
 	DWORD		dwLow3;
 	DWORD		dwLow2;
 	DWORD		dwLow1;
};

extern HCELFILE sghSpellSelIcons;
void __fastcall UIModsWriteItemStatLines(UNIT *ptItem, WORD *pwszOut, DWORD dwMax, BOOL fNewLines, const WORD *pwszInsert);
BOOL __fastcall UITradeTestWaiting(void);
static int sgnPanelBelt = 2;
static BOOL sgfPanel100fe4d4 = 1;
static int sgnPanelBeltBox = -1;
static int sgnPanelBeltTextX = -1;
static int sgnPanelBeltTextY = -1;
static WORD sgawPanel100fe4e4[5] = { 3925, 3924, 3930, 3934, 3928 };
static DWORD sgadwPanelBeltKeys[4] = { 23, 24, 25, 26 };
static DWORD sgadwPanelHandLocs[2] = { 4, 5 };
static DWORD sgdwPanelHandLocs = 2;
static PANELSTACKWARN sgatPanelStackWarns[5] =
{
	{ 1, 0, 50, 25, 10 },
	{ 2, 3, 15, 10, 5 },
	{ 3, 6, 5, 4, 2 },
	{ 4, 9, 15, 10, 5 },
	{ 5, 12, 5, 4, 2 },
};
static DWORD sgdwPanelStackWarns = 5;
static DWORD sgadwPanelDuraLocs[7] = { 1, 3, 8, 9, 10, 4, 5 };
static HCELFILE sghPanelMenuButton = { 0 };
static HCELFILE sghPanelPopBelt = { 0 };
static HCELFILE sghPanelArrow = { 0 };
HCELFILE sghPanelInvChar = { 0 };
static HCELFILE sghPanelDuroIcon = { 0 };
static HCELFILE sghPanelBtn = { 0 };
static HCELFILE sghPanelHlthMana = { 0 };
HCELFILE sghPanelGemSocket = { 0 };
static BYTE sgabPanelColors[4] = { 0 };
static HCELFILE sghPanelBorderFrame = { 0 };
static HCELFILE sghPanelHostilePic = { 0 };
static HCELFILE sghPanelCtrlPnl = { 0 };
static HCELFILE sghPanelRunButton = { 0 };
static HCELFILE sghPanelMenuPanel = { 0 };
HCELFILE sghPanelSkillPoints = { 0 };
static HCELFILE sghPanelCtrlPnl800 = { 0 };
static HCELFILE sghPanelInvWarn = { 0 };

struct PANELGLOBE
{
	int nTarget;
	int nFrame;
	int nStart;
	int nPrevFrame;
};

static PANELGLOBE sgatPanelGlobes[3] = { 0 };
static HCELFILE sghPanelOverlap = NULL;
static BOOL sgfPanel1013eae4 = 0;
static BOOL sgfPanel1013eae8 = 0;
static DWORD sgadwPanelUnused12[2] = { 0 };
static BOOL sgfPanelBeltHover = 0;
static BOOL sgfPanelBeltOpen = 0;
static BOOL sgfPanel1013eafc = 0;
static BOOL sgfPanel1013eb00 = 0;
static BOOL sgfPanelPressed = 0;
static UNIT *sgptPanelBeltItem = NULL;
static UNIT *sgptPanel1013eb0c = NULL;
static BYTE sgabPanel1013eb10[4] = { 0 };
static BYTE sgabPanelWarnSlots[6] = { 0 };
static DWORD sgadwPanelUnused60[5] = { 0 };
static BOOL sgfPanelMenuPressed = 0;
static BOOL sgfPanel1013eb34 = 0;
static BOOL sgfPanelRunPressed = 0;
static BYTE sgbPanelColorRed = 0;
static BYTE sgbPanelColorGold = 0;
static BYTE sgbPanelColorBlue = 0;
static DWORD sgdwPanelUnused96 = 0;
static DWORD sgdwPanelLevel = 0;
static int sgnPanel1013eb48 = 0;
void __fastcall UIPanelDrawSkillButtons(void);
void __fastcall UIPanelInitColorRed(void);
void __fastcall UIPanelInitColorGold(void);
void __fastcall UIPanelInitColorBlue(void);
void __fastcall UIPanelInitBeltBoxColors(void);
static void __fastcall UIPanelDrawLifeGlobe(void);
static void __fastcall UIPanelDrawManaGlobe(void);
static void __fastcall UIPanelDrawExperience(void);
static void __fastcall UIPanelDrawRunButtonText(void);
static void __fastcall UIPanelDrawStamina(void);
static void __fastcall UIPanelDrawMiniPanelButton(void);
static void __fastcall UIPanelDrawBelt(void);
static void __fastcall UIPanelDrawBeltItemText(void);
static void __fastcall UIPanelDrawMiniPanelButtonText(void);
static void __fastcall UIPanelUpdateLevel(void);
static int __fastcall UIPanelGetSmoothedStat(int nStat);
BOOL __fastcall UIPanelTestPointOnRunButton(int nX, int nY);
static void __fastcall UIPanelPlaceOrTakeBeltItem(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY);
static void __fastcall UIPanelSetBeltHoverAt(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY);
static void __fastcall UIPanelUseBeltBox(UNIT *ptPlayer, DWORD dwInventory, int nBox);
void __fastcall UIPanelSetBeltRow(int nFrame);
BOOL __fastcall UIPanelTestPointOnBelt(_PARAMS *ptMsg);

#define PanelMsgX(ptMsg)	((int)(WORD)(ptMsg)->dwLParam)
#define PanelMsgY(ptMsg)	((int)((ptMsg)->dwLParam >> 16))

void __fastcall UIPanelInitGlobeShapes(void)
{
}

void __fastcall UIPanelInit(void)
{
	char szPath[260];
	HCELFILE hCelFile;
	int nLanguage;
	BOOL fExpansion;

	sghPanelBtn = UILoadCel("Panel\\btn");
	nLanguage = StrGetUseLanguage();
	fExpansion = FALSE;
	if (FogIsExpansion() && GameIsExpansion())
		fExpansion = TRUE;
	if (nLanguage >= 6 && nLanguage <= 9)
	{
		if (fExpansion)
			sprintf(szPath, "%s\\UI\\InvChar6", "DATA\\LOCAL");
		else
			sprintf(szPath, "%s\\UI\\InvChar", "DATA\\LOCAL");
		hCelFile = ArchiveLoadCel(szPath, 0);
	}
	else if (fExpansion)
		hCelFile = UILoadCel("Panel\\InvChar6");
	else
		hCelFile = UILoadCel("Panel\\InvChar");
	sghPanelInvChar = hCelFile;
	sghPanelArrow = UILoadCel("Panel\\Arrow");
	sghPanelInvWarn = UILoadCel("Panel\\Invwarn");
	sghPanelDuroIcon = UILoadCel("Panel\\DuroIcon");
	sghPanelGemSocket = UILoadCel("Panel\\GemSocket");
	sghPanelPopBelt = UILoadCel("Panel\\ctrlpnl_popbelt");
	sghPanelHlthMana = UILoadCel("Panel\\Hlthmana");
	sghPanelOverlap = UILoadCel("Panel\\overlap");
	sghPanelMenuButton = UILoadCel("Panel\\menubutton");
	sghPanelMenuPanel = UILoadCel("Panel\\menupanel");
	sghPanelSkillPoints = UILoadCel("Panel\\skillpoints");
	sghPanelRunButton = UILoadCel("Panel\\runbutton");
	sghPanelHostilePic = UILoadCel("Panel\\hostilepic");
	memset(sgatPanelGlobes, 0, sizeof(sgatPanelGlobes));
}

#define PANEL_FREE_CEL(hCelFile) \
	if (hCelFile) \
	{ \
		ArchiveFreeCel(hCelFile); \
		hCelFile = NULL; \
	}

void __fastcall UIPanelFreeGlobeShapes(void)
{
}

void __fastcall UIPanelShutdown(void)
{
	PANEL_FREE_CEL(sghPanelBtn)
	PANEL_FREE_CEL(sghPanelInvChar)
	PANEL_FREE_CEL(sghPanelArrow)
	PANEL_FREE_CEL(sghPanelInvWarn)
	PANEL_FREE_CEL(sghPanelDuroIcon)
	PANEL_FREE_CEL(sghPanelGemSocket)
	PANEL_FREE_CEL(sghPanelPopBelt)
	PANEL_FREE_CEL(sghPanelCtrlPnl800)
	PANEL_FREE_CEL(sghPanelBorderFrame)
	PANEL_FREE_CEL(sghPanelCtrlPnl)
	PANEL_FREE_CEL(sghPanelHlthMana)
	PANEL_FREE_CEL(sghPanelOverlap)
	PANEL_FREE_CEL(sghPanelMenuButton)
	PANEL_FREE_CEL(sghPanelMenuPanel)
	PANEL_FREE_CEL(sghPanelSkillPoints)
	PANEL_FREE_CEL(sghPanelRunButton)
	PANEL_FREE_CEL(sghPanelHostilePic)
	memset(sgatPanelGlobes, 0, sizeof(sgatPanelGlobes));
}

void __fastcall UIPanelDrawHostilePic(void)
{
	D2CELCONTEXT tCelContext;
	BOOL fPanelOpen;
	int nY;

	memset(&tCelContext, 0, sizeof(tCelContext));
	fPanelOpen = FALSE;
	nY = 0;
	if (!RosterTestAnyHostileToOwn())
		return;
	if (UIGetState(25) || UIGetState(12) || UIGetState(24) || UIGetState(1) || UIGetState(4))
		fPanelOpen = TRUE;
	if (UIGetState(23) && !UITradeTestWaiting())
		return;
	if (fPanelOpen)
		return;
	tCelContext.hCelFile = sghPanelHostilePic;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	if (UIGetState(10))
		nY = 70;
	D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 58, nY + 45, -1, 1, 0);
}

void __fastcall UIPanelDrawSkillButtons(void)
{
	UNIT *ptPlayer;
	DWORD dwSkill;
	SKILLSTXT *ptSkillTxt;
	DWORD dwFlag;
	HCELFILE hClassIcons;
	DWORD dwRoom;
	int nLeftX, nLeftY;
	int nRightX, nRightY;
	int nLevel;
	int nCharges;
	int nOwner;

	ptPlayer = UnitGetPlayer();
	dwSkill = UnitGetLeftSkill(ptPlayer);
	ptSkillTxt = (SKILLSTXT *)SkillsGetNodeTypeRecord(dwSkill);
	nLeftX = 117;
	nLeftY = gnScreenHeight;
	nRightX = gnScreenWidth - 165;
	nRightY = gnScreenHeight;
	dwFlag = 0;
	nLevel = 0;
	nCharges = 0;
	nOwner = -1;
	hClassIcons = UISpellselGetClassIconCel(ptSkillTxt);
	dwRoom = UnitGetPathRoom(UnitGetPlayer());
	if (dwSkill)
		dwFlag = UISpellselCalcIconMode(ptPlayer, dwSkill);
	if ((int)ptSkillTxt->dwSkillId < 6)
	{
		if (!ptSkillTxt->InTown && DungeonRoomIsTown(dwRoom))
			dwFlag = 1;
		D2CommonOrdinal10955(dwSkill, (DWORD)&nOwner, 0, 0, (DWORD)&nCharges);
		UISpellselDrawSkillIcon(sghSpellSelIcons, ptSkillTxt, nOwner, nCharges, dwFlag, nLeftX, nLeftY, 1);
		UISpellselDrawSkillHint(ptSkillTxt, dwFlag, nLevel, 0, nLeftX, nLeftY);
	}
	else
	{
		BOOL fItem;

		if (DungeonRoomIsTown(dwRoom) && !ptSkillTxt->InTown)
			dwFlag = 1;
		fItem = D2CommonOrdinal10955(dwSkill, (DWORD)&nOwner, 0, (DWORD)&nLevel, (DWORD)&nCharges);
		UISpellselDrawSkillIcon(hClassIcons, ptSkillTxt, nOwner, nCharges, dwFlag, nLeftX, nLeftY, 1);
		if (fItem)
			UISpellselDrawSkillHint(ptSkillTxt, dwFlag, nLevel, nCharges, nLeftX, nLeftY);
		else
			UISpellselDrawSkillHint(ptSkillTxt, dwFlag, SkillsCalcNodeLevel(ptPlayer, dwSkill, 1), 0, nLeftX, nLeftY);
	}
	dwSkill = UnitGetRightSkill(ptPlayer);
	ptSkillTxt = (SKILLSTXT *)SkillsGetNodeTypeRecord(dwSkill);
	nCharges = 0;
	nOwner = -1;
	hClassIcons = UISpellselGetClassIconCel(ptSkillTxt);
	if (dwSkill)
		dwFlag = UISpellselCalcIconMode(ptPlayer, dwSkill);
	if ((int)ptSkillTxt->dwSkillId >= 6 && ((int)ptSkillTxt->dwSkillId < 217 || (int)ptSkillTxt->dwSkillId > 220))
	{
		BOOL fItem;

		if (DungeonRoomIsTown(dwRoom) && !ptSkillTxt->InTown)
			dwFlag = 1;
		fItem = D2CommonOrdinal10955(dwSkill, (DWORD)&nOwner, 0, (DWORD)&nLevel, (DWORD)&nCharges);
		UISpellselDrawSkillIcon(hClassIcons, ptSkillTxt, nOwner, nCharges, dwFlag, nRightX, nRightY, 0);
		if (fItem)
			UISpellselDrawSkillHint(ptSkillTxt, dwFlag, nLevel, nCharges, nRightX, nRightY);
		else
			UISpellselDrawSkillHint(ptSkillTxt, dwFlag, SkillsCalcNodeLevel(ptPlayer, dwSkill, 1), 0, nRightX, nRightY);
		return;
	}
	if (!ptSkillTxt->InTown && DungeonRoomIsTown(dwRoom))
		dwFlag = 1;
	D2CommonOrdinal10955(dwSkill, (DWORD)&nOwner, 0, 0, (DWORD)&nCharges);
	UISpellselDrawSkillIcon(sghSpellSelIcons, ptSkillTxt, nOwner, nCharges, dwFlag, nRightX, nRightY, 0);
	UISpellselDrawSkillHint(ptSkillTxt, dwFlag, nLevel, nCharges, nRightX, nRightY);
}

void __fastcall UIPanelInitColorRed(void)
{
	sgbPanelColorRed = D2WinPaletteGetColor(255, 0, 0);
}

void __fastcall UIPanelInitColorGold(void)
{
	sgbPanelColorGold = D2WinPaletteGetColor(244, 192, 76);
}

void __fastcall UIPanelInitColorBlue(void)
{
	sgbPanelColorBlue = D2WinPaletteGetColor(0, 0, 255);
}

void __fastcall UIPanelInitBeltBoxColors(void)
{
	sgabPanelColors[0] = D2WinPaletteGetColor(128, 0, 0);
	sgabPanelColors[1] = D2WinPaletteGetColor(0, 128, 0);
	sgabPanelColors[2] = D2WinPaletteGetColor(0, 0, 128);
	sgabPanelColors[3] = D2WinPaletteGetColor(128, 128, 0);
}

BOOL __fastcall UIPanelTestBeltHasUpperRows(void)
{
	return sgfPanel1013eb00 != 0;
}

int __fastcall UIPanelGetBeltRowCount(void)
{
	switch ((DWORD)sgnPanelBelt)
	{
	case 2:
		return 1;
	case 1:
	case 4:
		return 2;
	case 0:
	case 5:
		return 3;
	default:
		return 4;
	}
}

static __inline void UIPanelDrawWarnPicture(DWORD dwFrame)
{
	D2CELCONTEXT tCelContext;
	int nX;
	int nY;
	DWORD j;

	nX = gnScreenWidth - 55;
	nY = 155;
	for (j = 0; j < 6; j++)
	{
		if (!sgabPanelWarnSlots[j])
		{
			sgabPanelWarnSlots[j] = 1;
			nX -= j * 40;
			break;
		}
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghPanelInvWarn;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = dwFrame;
	if (UIGetState(10))
	{
		if (RosterTestAnyHostileToOwn())
			nY = 198;
		nY += 30;
	}
	D2GfxScaleDrawCel(&tCelContext, nX, nY, -1, 5, 0);
}

void __fastcall UIPanelDrawHandWarnings(void)
{
	UNIT *ptPlayer;
	DWORD dwInventory;
	UNIT *ptRight;
	UNIT *ptLeft;
	UNIT *ptItem;
	UNIT *ptOther;
	DWORD dwNode;
	ITEMSTXT *ptItemTxt;
	ITEMSTXT *ptOtherTxt;
	BYTE bKind;
	DWORD dwCount;
	DWORD i;
	DWORD k;
	DWORD j;

	for (i = 0; i < 6; i++)
		sgabPanelWarnSlots[i] = 0;
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	ptRight = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
	ptLeft = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
	if (ptRight)
	{
		if ((ITEMSGetShoots(ptRight) && (!ptLeft || !D2CommonITEMSIsA(ptLeft, ITEMSGetShoots(ptRight)))) || (ITEMSGetShoots(ptLeft) && !D2CommonITEMSIsA(ptRight, ITEMSGetShoots(ptLeft))))
			UIPanelDrawWarnPicture(2);
	}
	for (i = 0; i < sgdwPanelHandLocs; i++)
	{
		ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, sgadwPanelHandLocs[i]);
		if (!ptItem)
			continue;
		bKind = ITEMSGetTypeQntWarning(ptItem);
		if (!bKind)
			continue;
		for (k = 0; k < sgdwPanelStackWarns; k++)
		{
			if (bKind != sgatPanelStackWarns[k].dwKind)
				continue;
			ptItemTxt = (ITEMSTXT *)ItemTblsGetItemStats(ptItem->dwClassId);
			dwCount = StatsUnitGetValue(ptItem, 70);
			for (dwNode = (DWORD)INVENTORYGetCategoryListHead(dwInventory); dwNode; dwNode = D2CommonINVENTORYNodeGetNext(dwNode))
			{
				ptOther = (UNIT *)D2CommonINVENTORYNodeGetKeyA(dwNode);
				if (ptOther == ptItem || D2CommonITEMSDataGetPage(ptOther))
					continue;
				ptOtherTxt = (ITEMSTXT *)ItemTblsGetItemStats(ptOther->dwClassId);
				if (ptOtherTxt->code != ptItemTxt->code)
					continue;
				dwCount += (DWORD)StatsUnitGetValue(ptOther, 70);
			}
			if (dwCount <= sgatPanelStackWarns[k].dwLow1)
			{
				UIPanelDrawWarnPicture(sgatPanelStackWarns[k].dwFrame + 2);
			}
			else if (dwCount <= sgatPanelStackWarns[k].dwLow2)
			{
				UIPanelDrawWarnPicture(sgatPanelStackWarns[k].dwFrame + 1);
			}
			else if (dwCount <= sgatPanelStackWarns[k].dwLow3)
			{
				UIPanelDrawWarnPicture(sgatPanelStackWarns[k].dwFrame);
			}
		}
	}
}

static inline BOOL UIPanelTestLowDurability(DWORD dwInventory)
{
	DWORD dwLoc;
	UNIT *ptItem;
	int nMax;
	int i;

	for (i = 0; i < 7; i++)
	{
		dwLoc = sgadwPanelDuraLocs[i];
		ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, dwLoc);
		if (!ptItem)
			continue;
		if (!ITEMSTestTypeHasDurability(ptItem) || ITEMSGetTypeStackable(ptItem))
			continue;
		nMax = StatsUnitCalcMaxDurability(ptItem);
		if (!nMax)
			continue;
		if (StatsUnitGetValue(ptItem, 72) * 100 / nMax <= 20)
			return TRUE;
	}
	return FALSE;
}

static inline void UIPanelDrawDurabilityIcon(int nState, BOOL fType2, BOOL fType56, DWORD dwLoc)
{
	D2CELCONTEXT tCelContext;
	int nFrame;
	int nY;

	nFrame = nState * 11;
	switch (dwLoc)
	{
	case 1:
		nFrame += 1;
		break;
	case 3:
		nFrame += 4;
		break;
	case 4:
		if (fType56)
			nFrame += 10;
		else if (fType2)
			nFrame += 7;
		else
			nFrame += 6;
		break;
	case 5:
		if (fType56)
			nFrame += 9;
		else if (fType2)
			nFrame += 5;
		else
			nFrame += 8;
		break;
	case 8:
		nFrame += 2;
		break;
	case 9:
		nFrame += 3;
		break;
	case 10:
		nFrame += 0;
		break;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghPanelDuroIcon;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = (DWORD)nFrame;
	nY = 0;
	if (UIGetState(10))
	{
		if (RosterTestAnyHostileToOwn())
			nY = 43;
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 60, nY + 140, -1, 1, 0);
	}
	else
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 60, 110, -1, 1, 0);
}

void __fastcall UIPanelDrawDurability(void)
{
	DWORD dwInventory;
	int nLoc;
	DWORD dwLoc;
	UNIT *ptItem;
	int nMax;
	BOOL fType2;
	BOOL fType56;
	int nState;
	int nPercent;

	dwInventory = UnitGetPlayer()->ptInventory;
	if (!UIPanelTestLowDurability(dwInventory))
		return;
	for (nLoc = 0; nLoc < 7; nLoc++)
	{
		dwLoc = sgadwPanelDuraLocs[nLoc];
		ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, dwLoc);
		nState = 0;
		fType2 = FALSE;
		fType56 = FALSE;
		if (ptItem)
		{
			if (ITEMSTestTypeHasDurability(ptItem) && !ITEMSGetTypeStackable(ptItem))
			{
				nMax = StatsUnitCalcMaxDurability(ptItem);
				fType2 = D2CommonITEMSIsA(ptItem, 51);
				fType56 = D2CommonITEMSGetTypeQuivered(ptItem);
				if (nMax)
				{
					nPercent = StatsUnitGetValue(ptItem, 72) * 100 / nMax;
					if (nPercent <= 0)
						nState = 2;
					else if (nPercent <= 20)
						nState = 1;
				}
			}
		}
		else if (dwLoc == 4 || dwLoc == 5)
			continue;
		UIPanelDrawDurabilityIcon(nState, fType2, fType56, dwLoc);
	}
}

void __fastcall UIPanelDrawGlobeText(void)
{

	UNIT *ptPlayer;
	UNIT *ptUnit;
	int nX;
	int nY;
	int nValue;
	int nMax;
	int nWidth;

	ptPlayer = UnitGetPlayer();
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	Unicode wszText[100];
	Unicode wszUnused[100];
	if (nX >= 30 && nX <= 110 && nY >= gnScreenHeight - 75 && nY <= gnScreenHeight - 15)
	{
		nValue = UIPanelGetSmoothedStat(6) >> 8;
		nMax = StatsUnitCalcMaxHp(ptPlayer) >> 8;
		ptUnit = UnitGetPlayer();
		if (ptUnit->eType == 0 && ptUnit->dwMode != 17 && nValue >= 0 && nValue <= 1)
			nValue = 1;
		Unicode wszLine[100];
		D2LangUnicodesprintf(100, wszLine, (DWORD)D2LangStrGetStringByIndex(4165), nValue, nMax);
		D2LangUnicodestrcat(wszText, wszLine);
		nWidth = D2WinFontGetTextWidth(wszText) / 2;
		D2WinFontDrawText(wszText, 65 - nWidth, gnScreenHeight - 95, 0, 0);
	}
	else if (nX >= gnScreenWidth - 111 && nX <= gnScreenWidth - 31 && nY >= gnScreenHeight - 75 && nY <= gnScreenHeight - 15)
	{
		nValue = UIPanelGetSmoothedStat(8) >> 8;
		nMax = StatsUnitCalcMaxMana(ptPlayer) >> 8;
		Unicode wszLine[100];
		D2LangUnicodesprintf(100, wszLine, (DWORD)D2LangStrGetStringByIndex(4166), nValue, nMax);
		D2LangUnicodestrcat(wszText, wszLine);
		nWidth = D2WinFontGetTextWidth(wszText);
		D2WinFontDrawText(wszText, gnScreenWidth - nWidth / 2 - 65, gnScreenHeight - 95, 0, 0);
	}
}

static inline void UIPanelDrawRunButton(int nX, int nY)
{
	Unicode wszUnused[100];
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghPanelRunButton;
	if (GameGetAlwaysRun())
	{
		tCelContext.dwFrame = sgfPanelRunPressed && UIPanelTestPointOnRunButton(nX, nY) ? 3 : 2;
	}
	else
	{
		tCelContext.dwFrame = sgfPanelRunPressed && UIPanelTestPointOnRunButton(nX, nY) ? 1 : 0;
	}
	D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 - 145, gnScreenHeight - 10, -1, 5, 0);
}

static int __fastcall UIPanelGetSmoothedStat(int nStat)
{
	UNIT *ptPlayer;
	int nValue;
	int nMax;
	int nIndex;
	int nElapsed;
	int nSteps;
	int nStart;
	int nDelta;
	BOOL fNotLife;

	fNotLife = TRUE;
	ptPlayer = UnitGetPlayer();
	nValue = StatsUnitGetValue(ptPlayer, nStat);
	nMax = 0;
	switch (nStat)
	{
	case 6:
		nMax = StatsUnitCalcMaxHp(ptPlayer);
		nIndex = 0;
		fNotLife = FALSE;
		break;
	case 8:
		nMax = StatsUnitCalcMaxMana(ptPlayer);
		nIndex = 1;
		break;
	case 10:
		nMax = StatsUnitCalcMaxStamina(ptPlayer);
		nIndex = 2;
		break;
	}
	if (!nMax)
		return 0;
	if (GameGetFrame() <= 1)
	{
		sgatPanelGlobes[nIndex].nStart = nValue;
		sgatPanelGlobes[nIndex].nTarget = nValue;
	}
	if (!fNotLife && nValue < sgatPanelGlobes[nIndex].nTarget)
	{
		sgatPanelGlobes[nIndex].nStart = nValue;
		sgatPanelGlobes[nIndex].nTarget = nValue;
		sgatPanelGlobes[nIndex].nPrevFrame = sgatPanelGlobes[nIndex].nFrame = GameGetFrame();
	}
	if (sgatPanelGlobes[nIndex].nTarget != nValue)
	{
		nDelta = sgatPanelGlobes[nIndex].nTarget - nValue;
		if ((nDelta < 0 ? -nDelta : nDelta) >= nMax / 8)
		{
			sgatPanelGlobes[nIndex].nStart = nValue;
			sgatPanelGlobes[nIndex].nPrevFrame = GameGetFrame();
		}
		else
		{
			sgatPanelGlobes[nIndex].nPrevFrame = sgatPanelGlobes[nIndex].nFrame;
			if (nValue == nMax)
				sgatPanelGlobes[nIndex].nStart = nValue;
			else
				sgatPanelGlobes[nIndex].nStart = sgatPanelGlobes[nIndex].nTarget;
		}
		sgatPanelGlobes[nIndex].nTarget = nValue;
		sgatPanelGlobes[nIndex].nFrame = GameGetFrame();
	}
	nElapsed = GameGetFrame() - sgatPanelGlobes[nIndex].nFrame;
	nSteps = sgatPanelGlobes[nIndex].nFrame - sgatPanelGlobes[nIndex].nPrevFrame;
	if (nSteps < 7)
		nSteps = 7;
	else if (nSteps > 15)
		nSteps = 15;
	if (nValue > 0 && nElapsed < nSteps)
	{
		nStart = sgatPanelGlobes[nIndex].nStart;
		nDelta = sgatPanelGlobes[nIndex].nTarget - nStart;
		if (nDelta)
			nValue = (int)((float)(nElapsed + 1) / nSteps * nDelta) + nStart;
	}
	if (nValue < 0)
		nValue = 0;
	else if (nValue > nMax)
		nValue = nMax;
	return nValue;
}

static inline void UIPanelDrawBorder(void)
{
	if (ScrollGetSplit() == 2 || ScrollGetSplit() == 3)
	{
		D2CELCONTEXT tCelContext;

		memset(&tCelContext, 0, sizeof(tCelContext));
		if (!sghPanelBorderFrame)
			sghPanelBorderFrame = UILoadCel("Panel\\800BorderFrame");
		tCelContext.hCelFile = sghPanelBorderFrame;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 0, 253, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, 256, 63, -1, 5, 0);
		tCelContext.dwFrame = 2;
		D2GfxScaleDrawCel(&tCelContext, 0, 484, -1, 5, 0);
		tCelContext.dwFrame = 3;
		D2GfxScaleDrawCel(&tCelContext, 0, 553, -1, 5, 0);
		tCelContext.dwFrame = 4;
		D2GfxScaleDrawCel(&tCelContext, 256, 553, -1, 5, 0);
	}
	if (ScrollGetSplit() == 1 || ScrollGetSplit() == 3)
	{
		D2CELCONTEXT tCelContext;

		if (!sghPanelBorderFrame)
			sghPanelBorderFrame = UILoadCel("Panel\\800BorderFrame");
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPanelBorderFrame;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 5;
		D2GfxScaleDrawCel(&tCelContext, 400, 63, -1, 5, 0);
		tCelContext.dwFrame = 6;
		D2GfxScaleDrawCel(&tCelContext, 544, 253, -1, 5, 0);
		tCelContext.dwFrame = 7;
		D2GfxScaleDrawCel(&tCelContext, 713, 484, -1, 5, 0);
		tCelContext.dwFrame = 8;
		D2GfxScaleDrawCel(&tCelContext, 544, 553, -1, 5, 0);
		tCelContext.dwFrame = 9;
		D2GfxScaleDrawCel(&tCelContext, 400, 553, -1, 5, 0);
	}
}

static inline void UIPanelDrawControlPanel(int nRenderer)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	switch (D2GfxGetResolution())
	{
	default:
		if (!sghPanelCtrlPnl)
			sghPanelCtrlPnl = UILoadCel("Panel\\CtrlPnl7");
		PANEL_FREE_CEL(sghPanelCtrlPnl800)
		PANEL_FREE_CEL(sghPanelBorderFrame)
		tCelContext.hCelFile = sghPanelCtrlPnl;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 0, gnScreenHeight - nRenderer, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 - 155, gnScreenHeight, -1, 5, 0);
		tCelContext.dwFrame = 2;
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 - 27, gnScreenHeight, -1, 5, 0);
		tCelContext.dwFrame = 3;
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 + 101, gnScreenHeight, -1, 5, 0);
		tCelContext.dwFrame = 4;
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 117, gnScreenHeight - nRenderer, -1, 5, 0);
		break;
	case 2:
		PANEL_FREE_CEL(sghPanelCtrlPnl)
		if (!sghPanelCtrlPnl800)
			sghPanelCtrlPnl800 = UILoadCel("Panel\\800CtrlPnl7");
		tCelContext.hCelFile = sghPanelCtrlPnl800;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 0, gnScreenHeight - nRenderer, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, 165, gnScreenHeight, -1, 5, 0);
		tCelContext.dwFrame = 2;
		D2GfxScaleDrawCel(&tCelContext, 293, gnScreenHeight, -1, 5, 0);
		tCelContext.dwFrame = 3;
		D2GfxScaleDrawCel(&tCelContext, 421, gnScreenHeight, -1, 5, 0);
		tCelContext.dwFrame = 4;
		D2GfxScaleDrawCel(&tCelContext, 549, gnScreenHeight, -1, 5, 0);
		tCelContext.dwFrame = 5;
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 117, gnScreenHeight - nRenderer, -1, 5, 0);
		break;
	}
}

void __fastcall UIPanelDraw(void)
{
	int nRenderer;
	int nY;
	int nX;

	nRenderer = 0;
	if (D2GfxGetDisplayType() == 3)
		nRenderer = 1;
	if (D2GfxGetResolution() == 2)
		UIPanelDrawBorder();
	UIPanelDrawControlPanel(nRenderer);
	UIPanelDrawLifeGlobe();
	UIPanelDrawManaGlobe();
	UIPanelDrawExperience();
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	UIPanelDrawRunButton(nX, nY);
	if (nX >= gnScreenWidth / 2 - 145 && nX <= gnScreenWidth / 2 - 128 && nY >= gnScreenHeight - 28 && nY <= gnScreenHeight - 8)
		UIPanelDrawRunButtonText();
	UIPanelDrawStamina();
	UIPanelDrawMiniPanelButton();
	UIPanelDrawBelt();
	UIPanelDrawSkillButtons();
	UIPanelDrawBeltItemText();
	UIPanelUpdateLevel();
	UIPanelDrawMiniPanelButtonText();
}

static void __fastcall UIPanelDrawLifeGlobe(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptPlayer;
	int nValue;
	int nMax;
	int nRows;
	int nPart;

	ptPlayer = UnitGetPlayer();
	nValue = UIPanelGetSmoothedStat(6);
	nMax = StatsUnitCalcMaxHp(ptPlayer);
	if (nMax)
	{
		nRows = nValue * 80 / nMax;
		if (nRows > 0 && nRows <= 2)
		{
			ptPlayer = UnitGetPlayer();
			if (ptPlayer->eType == 0 && ptPlayer->dwMode != 17)
				nRows = 2;
		}
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.dwDirection = 0;
		tCelContext.hCelFile = sghPanelHlthMana;
		tCelContext.dwFrame = 0;
		if (StatsGetState(UnitGetPlayer(), 100))
		{
			nPart = StatsUnitGetValue(UnitGetPlayer(), 74) * 80 / 100;
			if (nPart > 80)
				nPart = 80;
			if (nPart > nRows)
			{
				if (D2GfxGetDisplayType() == 6)
					D2GfxScaleDrawSpriteRows(&tCelContext, 28, gnScreenHeight - 13, nRows, nPart - nRows, 0);
				else
					D2GfxScaleDrawSpriteRows(&tCelContext, 29, gnScreenHeight - 13, nRows, nPart - nRows, 0);
			}
		}
		tCelContext.dwFrame = StatsGetState(UnitGetPlayer(), 2) ? 2 : 0;
		if (nRows)
		{
			switch (D2GfxGetDisplayType())
			{
			case 1:
			case 3:
				D2GfxScaleDrawSpriteRows(&tCelContext, 29, gnScreenHeight - 13, 0, nRows, 5);
				break;
			default:
				D2GfxScaleDrawSpriteRows(&tCelContext, 29, gnScreenHeight - 13, 0, nRows, 5);
			}
		}
		tCelContext.hCelFile = sghPanelOverlap;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 28, gnScreenHeight - 5, -1, 5, 0);
	}
}
static void __fastcall UIPanelDrawManaGlobe(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptPlayer;
	int nValue;
	int nMax;
	int nRows;
	int nPart;

	ptPlayer = UnitGetPlayer();
	nValue = UIPanelGetSmoothedStat(8);
	nMax = StatsUnitCalcMaxMana(ptPlayer);
	if (nMax)
	{
		if (nValue > nMax)
			nValue = nMax;
		nRows = nValue * 80 / nMax;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.dwDirection = 0;
		tCelContext.hCelFile = sghPanelHlthMana;
		tCelContext.dwFrame = 1;
		if (StatsGetState(UnitGetPlayer(), 106))
		{
			nPart = StatsUnitGetValue(UnitGetPlayer(), 26) * 80 / 100;
			if (nPart > 80)
				nPart = 80;
			if (nPart > nRows)
			{
				if (D2GfxGetDisplayType() == 6)
					D2GfxScaleDrawSpriteRows(&tCelContext, gnScreenWidth - 112, gnScreenHeight - 13, nRows, nPart - nRows, 0);
				else
					D2GfxScaleDrawSpriteRows(&tCelContext, gnScreenWidth - 111, gnScreenHeight - 13, nRows, nPart - nRows, 0);
			}
		}
		switch (D2GfxGetDisplayType())
		{
		case 1:
		case 3:
			D2GfxScaleDrawSpriteRows(&tCelContext, gnScreenWidth - 111, gnScreenHeight - 13, 0, nRows, 5);
			break;
		default:
			D2GfxScaleDrawSpriteRows(&tCelContext, gnScreenWidth - 111, gnScreenHeight - 13, 0, nRows, 5);
		}
		tCelContext.hCelFile = sghPanelOverlap;
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth - 110, gnScreenHeight - 9, -1, 5, 0);
	}
}
static void __fastcall UIPanelDrawExperience(void)
{

	UNIT *ptPlayer;
	DWORD dwClass;
	DWORD dwLevel;
	DWORD dwExperience;
	DWORD dwNext;
	DWORD dwLast;
	DWORD dwRange;
	DWORD dwProgress;
	DWORD dwWidth;
	DWORD dwMaxLevel;
	int nX;
	int nY;

	ptPlayer = UnitGetPlayer();
	dwClass = ptPlayer->dwClassId;
	dwLevel = StatsUnitGetValue(ptPlayer, 12);
	dwExperience = StatsUnitGetValue(ptPlayer, 13);
	dwNext = DataTblsGetExperience(dwClass, StatsUnitGetBaseValue(ptPlayer, 12));
	dwLast = DataTblsGetExperience(dwClass, dwLevel - 1);
	dwRange = dwNext - dwLast;
	if (dwExperience > dwLast)
		dwProgress = dwExperience - dwLast;
	else
		dwProgress = 0;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	Unicode wszText[100];
	if (nX >= gnScreenWidth / 2 - 146 && nX <= gnScreenWidth / 2 - 23 && nY >= gnScreenHeight - 43 && nY <= gnScreenHeight - 34)
	{
		D2LangUnicodesprintf(100, wszText, (const WORD *)D2LangStrGetStringByIndex(4163), dwExperience, dwNext);
		D2WinFontSetHoverText(wszText, gnScreenWidth / 2 - 146, gnScreenHeight - 51, 0, 1);
	}
	if (dwRange)
	{
		if (dwProgress < 36092162)
			dwWidth = dwProgress * 119 / dwRange;
		else
			dwWidth = (dwProgress >> 7) * 119 / (dwRange >> 7);
		if (dwWidth > 119)
			dwWidth = 0;
		dwMaxLevel = DataTblsGetMaxLevel(dwClass);
		if (dwLevel < dwMaxLevel && dwWidth > 0)
		{
			nX = gnScreenWidth / 2 - 144;
			nY = gnScreenHeight - 38;
			D2GfxScaleDrawLine(nX, nY, dwWidth + nX, nY, 255, 255);
			D2GfxScaleDrawLine(nX, nY + 1, dwWidth + nX, nY + 1, 255, 255);
		}
	}
}

static void __fastcall UIPanelDrawRunButtonText(void)
{

	int i;

	Unicode wszText[200];
	Unicode wszKey[30];
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4179));
	if (UICmdTblFindKey(35, 1) != 65535)
	{
		for (i = 0; i < 15; i++)
			((DWORD *)wszKey)[i] = 0;
		D2LangUnicodesprintf(30, wszKey, (const WORD *)D2LangStrGetStringByIndex(4178), UICmdTblFormatKeyShortName(35, 1));

		D2LangUnicodestrcat(wszText, wszKey);
	}
	if (UICmdTblFindKey(35, 0) != 65535)
	{
		for (i = 0; i < 15; i++)
			((DWORD *)wszKey)[i] = 0;
		D2LangUnicodesprintf(30, wszKey, (const WORD *)D2LangStrGetStringByIndex(4178), UICmdTblFormatKeyShortName(35, 0));

		D2LangUnicodestrcat(wszText, wszKey);
	}
	D2WinFontSetHoverText(wszText, gnScreenWidth / 2 - 145, gnScreenHeight - 23, 0, 1);
}

BOOL __fastcall UIPanelTestPointOnRunButton(int nX, int nY)
{
	if (nX >= gnScreenWidth / 2 - 145 && nX <= gnScreenWidth / 2 - 128 && nY >= gnScreenHeight - 28 && nY <= gnScreenHeight - 8)
		return TRUE;
	return FALSE;
}

static void __fastcall UIPanelDrawStamina(void)
{

	UNIT *ptPlayer;
	int nStamina;
	int nMax;
	int nWidth;
	DWORD dwColor;
	DWORD dwTextColor;
	const WORD *pwszFormat;
	int nX;
	int nY;

	ptPlayer = UnitGetPlayer();
	nStamina = UIPanelGetSmoothedStat(10);
	nMax = StatsUnitCalcMaxStamina(ptPlayer);
	if (!sgbPanelColorRed)
	{
		UIPanelInitColorRed();
		UIPanelInitColorGold();
		UIPanelInitColorBlue();
	}
	dwColor = sgbPanelColorGold;
	if (nMax + 5 < nStamina || StatsGetState(ptPlayer, 136))
	{
		nMax = nStamina;
		dwColor = sgbPanelColorBlue;
	}
	if (nMax <= 0)
	{
		nWidth = 0;
		dwColor = sgbPanelColorRed;
	}
	else
	{
		nWidth = nStamina * 102 / nMax;
		if (nWidth < 25)
			dwColor = sgbPanelColorRed;
	}
	GfxDrawRect(gnScreenWidth / 2 - 127, gnScreenHeight - 27, nWidth, 18, dwColor, 2);
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	nStamina = UIPanelGetSmoothedStat(10) / 256;
	nMax = StatsUnitCalcMaxStamina(ptPlayer) / 256;
	dwTextColor = 0;
	if (nStamina > nMax || StatsGetState(ptPlayer, 136))
	{
		nStamina = nMax;
		dwTextColor = 3;
	}
	Unicode wszText[100];
	if (nX >= gnScreenWidth / 2 - 127 && nX <= gnScreenWidth / 2 - 25 && nY >= gnScreenHeight - 27 && nY <= gnScreenHeight - 9)
	{
		D2LangUnicodesprintf(100, wszText, (const WORD *)D2LangStrGetStringByIndex(4164) , nStamina, nMax);
		D2WinFontSetHoverText(wszText, gnScreenWidth / 2 - 76, gnScreenHeight - 52, dwTextColor, 1);
	}
}

static inline BOOL UIPanelTestCursorOnMiniPanelButton(void)
{
	int nX;
	int nY;

	nY = (int)CursorGetY();
	nX = (int)CursorGetX();
	if (nX >= gnScreenWidth / 2 - 8 && nX <= gnScreenWidth / 2 + 5 && nY >= gnScreenHeight - 39 && nY <= gnScreenHeight - 13)
		return TRUE;
	return FALSE;
}

static void __fastcall UIPanelDrawMiniPanelButton(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghPanelMenuButton;
	tCelContext.dwDirection = 0;
	if (UIGetState(21))
	{
		if (sgfPanelMenuPressed && UIPanelTestCursorOnMiniPanelButton())
			tCelContext.dwFrame = 3;
		else
			tCelContext.dwFrame = 2;
	}
	else
	{
		if (sgfPanelMenuPressed && UIPanelTestCursorOnMiniPanelButton())
			tCelContext.dwFrame = 1;
		else
			tCelContext.dwFrame = 0;
	}
	D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 - 8, gnScreenHeight - 16, -1, 5, 0);
}

static inline void UIPanelDrawBeltBoxSquare(int nBox, int nColor)
{
	BELTBOXTXT tBox;

	UIPanelInitBeltBoxColors();
	if (nColor == 2)
		return;
	BeltTblsGetBox(sgnPanelBelt, &tBox, nBox);
	GfxDrawRect(tBox.left, tBox.top, 29, 29, sgabPanelColors[nColor], 0);
}

static inline void UIPanelDrawCursorBeltBox(DWORD dwInventory)
{
	UNIT *ptCursor;
	DWORD dwItemAtBox;

	ptCursor = (UNIT *)INVENTORYGetCursorItem(dwInventory);
	if (!ptCursor || !sgfPanelBeltHover || sgnPanelBeltBox < 0)
		return;
	if (!INVENTORYGetBeltSlot(dwInventory, sgnPanelBeltBox) && D2CommonITEMSGetTypeBelt(ptCursor))
	{
		UIPanelDrawBeltBoxSquare(sgnPanelBeltBox, 1);
		return;
	}
	if (INVENTORYGetBeltSlotFor(dwInventory, ptCursor, sgnPanelBeltBox, &dwItemAtBox))
	{
		UIPanelDrawBeltBoxSquare(sgnPanelBeltBox, 3);
		return;
	}
	UIPanelDrawBeltBoxSquare(sgnPanelBeltBox, 0);
}

static void __fastcall UIPanelDrawBelt(void)
{
	D2CELCONTEXT tCelContext;
	BELTSTXT tBelt;
	BELTBOXTXT tPlace;

	BYTE abRows[3];
	DWORD dwInventory;
	UNIT *ptItem;
	DWORD dwPlace;
	WORD *pwszEnd;
	int nLength;
	int nBox;
	int i;
	int nWidth;
	BOOL fFlag;
	BYTE *pbRow;
	int nRow;

	D2WinFontSet(1);
	dwInventory = UnitGetPlayer()->ptInventory;
	ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, 8);
	if (ptItem)
	{
		if (D2CommonITEMSGetType(ptItem) == 19)
			UIPanelSetBeltRow((int)D2CommonUnitGetItemCodeValue(ptItem));
	}
	else
		sgnPanelBelt = 2;
	if (!UIGetState(31) && !sgfPanel1013eafc)
		sgfPanelBeltOpen = FALSE;
	if (UIGetState(9))
		sgfPanelBeltOpen = FALSE;
	sgfPanel1013eb00 = FALSE;
	if (sgfPanelBeltOpen)
	{
		abRows[0] = 1;
		abRows[1] = 1;
		abRows[2] = 1;
		switch ((DWORD)sgnPanelBelt)
		{
		case 2:
			abRows[0] = 0;
			abRows[1] = 0;
			abRows[2] = 0;
			sgfPanel1013eb00 = FALSE;
			break;
		case 1:
		case 4:
			abRows[1] = 0;
			abRows[2] = 0;
			sgfPanel1013eb00 = TRUE;
			break;
		case 0:
		case 5:
			abRows[2] = 0;
			sgfPanel1013eb00 = TRUE;
			break;
		default:
			sgfPanel1013eb00 = TRUE;
			break;
		}
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.dwDirection = 0;
		tCelContext.hCelFile = sghPanelPopBelt;
		tCelContext.dwFrame = 0;
		for (nRow = 0, pbRow = abRows, i = 3; i; pbRow++, nRow += 32, i--)
		{
			if (*pbRow)
				D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 + 21, gnScreenHeight - nRow - 41, -1, 5, 0);
		}
	}
	BeltTblsGetBelt(sgnPanelBelt, &tBelt);
	nBox = 0;
	while (nBox < tBelt.numboxes)
	{
		if (nBox > 3 && !sgfPanel1013eb00)
			break;
		ptItem = (UNIT *)INVENTORYGetBeltSlot(dwInventory, nBox);
		if (!ptItem)
		{
			nBox++;
			continue;
		}
		dwPlace = D2CommonUnitGetX(ptItem);
#line 1471
		fFlag = ITEMSDataTestFlagsDebug(ptItem, 4);
		if (fFlag || !ITEMSGetTypeUseable(ptItem) || ItemTestStatListOrPlayerState(ptItem))
			UIPanelDrawBeltBoxSquare(dwPlace, 0);
		else if (ptItem == sgptPanelBeltItem && sgfPanelBeltHover)
			UIPanelDrawBeltBoxSquare(dwPlace, 1);
		else
			UIPanelDrawBeltBoxSquare(dwPlace, 2);
		BeltTblsGetBox(sgnPanelBelt, &tPlace, dwPlace);
		GfxItemDrawInPanel(ptItem, tPlace.left, tPlace.top);
		if (nBox >= arrsize(sgadwPanelBeltKeys) || !ITEMSGetTypeUseable(ptItem))
		{
			nBox++;
			continue;
		}
		Unicode wszKey[100];
		if (UICmdTblFindKey(sgadwPanelBeltKeys[nBox], 1) == 65535 && UICmdTblFindKey(sgadwPanelBeltKeys[nBox], 0) == 65535)
		{
			nBox++;
			continue;
		}
		D2LangUnicodestrcpy(wszKey, UICmdTblFormatKeyShortName(sgadwPanelBeltKeys[nBox], 1));
		nLength = D2LangUnicodestrlen(wszKey);
		if (D2WinFontGetTextWidth(wszKey) > 28)
		{
			pwszEnd = (WORD *)&wszKey[nLength];
			do
			{
				*pwszEnd = 0;
				pwszEnd--;
				nWidth = D2WinFontGetTextWidth(wszKey);
			}
			while (nWidth > 28);
		}
		D2WinFontDrawText(wszKey, tPlace.left + 2, tPlace.bottom - 2, 4, 0);
		nBox++;
	}
	if (sgnPanelBelt == 2 || UIGetState(31) || sgfPanelBeltOpen)
		UIPanelDrawCursorBeltBox(dwInventory);
}

static void __fastcall UIPanelDrawBeltItemText(void)
{
	DWORD dwPrice;
	Unicode wszProps[256] = { 0 };
	Unicode wszName[128] = { 0 };
	Unicode wszText[384] = { 0 };
	UNIT *ptPlayer;
	ITEMSTXT *ptItemStats;

	ptPlayer = UnitGetPlayer();
	if (!sgfPanelBeltHover || !sgptPanelBeltItem)
		return;
	if (INVENTORYGetCursorItem(ptPlayer->ptInventory))
		return;
	if (sgnPanelBeltBox > 3 && !sgfPanelBeltOpen && !sgfPanel1013eafc)
		return;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(sgptPanelBeltItem->dwClassId);
#line 1543
	D2ASSERT(ptItemStats);
	UIInvWriteItemName(sgptPanelBeltItem, (WORD *)wszName, 256);
	if (D2CommonITEMSDataGetModType(sgptPanelBeltItem) != 3)
		UIModsWriteItemStatLines(sgptPanelBeltItem, (WORD *)wszProps, 512, TRUE, NULL);
	D2LangUnicodestrcpy(wszText, UIPrependColorCode((WORD *)wszProps, 3));
	D2LangUnicodestrcat(wszText, UIPrependColorCode((WORD *)wszName, 0));
	if (sgnPanelBeltTextX < 0 || sgnPanelBeltTextY < 0)
		return;
	UIIdentity((DWORD)wszText);
	if (UIInvTestNPCTradeMode())
	{
		Unicode wszPrice[64] = { 0 };

		if (UINPCMenuFormatItemPrice(sgptPanelBeltItem, 1, &dwPrice, (WORD *)wszPrice, 64) && ((WORD *)wszPrice)[0])
		{
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
			D2LangUnicodestrcat(wszText, wszPrice);
		}
	}
	D2WinFontSetHoverText(wszText, sgnPanelBeltTextX, sgnPanelBeltTextY, 0, 1);
}

static void __fastcall UIPanelUpdateLevel(void)
{
	DWORD dwRoom;
	DWORD dwLevel;

	dwRoom = UnitGetControlRoom();
	if (dwRoom)
	{
		dwLevel = D2CommonDungeonRoomGetLevelId(dwRoom);
		if (sgdwPanelLevel != dwLevel)
		{
			sgdwPanelLevel = dwLevel;
			sgnPanel1013eb48 = 60;
		}
	}
}

static void __fastcall UIPanelDrawMiniPanelButtonText(void)
{
	int nX;
	int nY;

	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nX < gnScreenWidth / 2 - 8 || nX > gnScreenWidth / 2 + 5 || nY < gnScreenHeight - 39 || nY > gnScreenHeight - 13)
		return;
	if (UIGetState(21))
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(4168), gnScreenWidth / 2 - 1, gnScreenHeight - 39, 0, 1);
	else
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(4167), gnScreenWidth / 2 - 1, gnScreenHeight - 39, 0, 1);
}

void __stdcall UIPanelOnLButtonDown(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nY = PanelMsgY(ptMsg);
	nX = PanelMsgX(ptMsg);
	if (UIPanelTestPointOnBelt(ptMsg))
		sgfPanelPressed = TRUE;
	else if (nY > gnScreenHeight - 48)
	{
		if (nX >= 117 && nX <= 165 && nY <= gnScreenHeight)
		{
			sgfPanelPressed = TRUE;
			sgfPanel1013eae4 = TRUE;
		}
		else if (nX >= gnScreenWidth - 165 && nX <= gnScreenWidth - 117 && nY <= gnScreenHeight)
		{
			sgfPanelPressed = TRUE;
			sgfPanel1013eae8 = TRUE;
		}
		else if (nX >= gnScreenWidth / 2 - 8 && nX <= gnScreenWidth / 2 + 5 && nY >= gnScreenHeight - 39 && nY <= gnScreenHeight - 13)
		{
			sgfPanelPressed = TRUE;
			sgfPanelMenuPressed = TRUE;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		else if (nX >= gnScreenWidth / 2 - 145 && nX <= gnScreenWidth / 2 - 128 && nY >= gnScreenHeight - 28 && nY <= gnScreenHeight - 8)
		{
			sgfPanelPressed = TRUE;
			sgfPanelRunPressed = TRUE;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		sgfPanel100fe4d4 = TRUE;
	}
	else
	{
		ptMsg->dwHandled = 0;
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIPanelOnLButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nX;
	int nY;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	ptPlayer = UnitGetPlayer();
	nX = PanelMsgX(ptMsg);
	nY = PanelMsgY(ptMsg);
	sgfPanel1013eae8 = FALSE;
	sgfPanel1013eae4 = FALSE;
	if (sgfPanelPressed)
	{
		if (sgfPanelBeltOpen)
		{
			if (UIPanelTestPointOnBelt(ptMsg))
			{
				if (CursorGetState() == 6)
					UISendCursorItemBack();
				else if (CursorGetState() == 8)
					MsgSendCommandDword(76, (DWORD)-1);
				UIPanelPlaceOrTakeBeltItem(ptPlayer, ptPlayer->ptInventory, nX, nY);
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
			}
			else if (nX >= gnScreenWidth / 2 - 8 && nX <= gnScreenWidth / 2 + 5 && nY >= gnScreenHeight - 39 && nY <= gnScreenHeight - 13)
			{
				if (UIGetState(21))
					UIChangeState(21, 1, 0);
				else
					UIChangeState(21, 2, 0);
			}
			else if (nX >= 117 && nX <= 165 && nY >= gnScreenHeight - 48 && nY <= gnScreenHeight)
			{
				UIChangeState(3, 2, 0);
				UISpellselSetLeftShown(1);
			}
			else if (nX >= gnScreenWidth - 165 && nX <= gnScreenWidth - 117 && nY >= gnScreenHeight - 48 && nY <= gnScreenHeight)
			{
				UIChangeState(3, 2, 0);
				UISpellselSetLeftShown(0);
			}
			else if (nX >= gnScreenWidth / 2 - 145 && nX <= gnScreenWidth / 2 - 128 && nY >= gnScreenHeight - 28 && nY <= gnScreenHeight - 8)
				GameSetAlwaysRun(!GameGetAlwaysRun());
			sgfPanelPressed = FALSE;
		}
		else if (nY > gnScreenHeight - 48)
		{
			if (nX >= gnScreenWidth / 2 + 23 && nX <= gnScreenWidth / 2 + 145 && nY >= gnScreenHeight - 39 && nY <= gnScreenHeight - 10)
			{
				if (CursorGetState() == 6)
				{
					UISendCursorItemBack();
					UIPanelPlaceOrTakeBeltItem(ptPlayer, ptPlayer->ptInventory, nX, nY);
				}
				else
				{
					if (CursorGetState() == 8)
						MsgSendCommandDword(76, (DWORD)-1);
					UIPanelPlaceOrTakeBeltItem(ptPlayer, ptPlayer->ptInventory, nX, nY);
				}
			}
			else if (nX >= 117 && nX <= 165 && nY <= gnScreenHeight)
			{
				if (CursorGetState() == 6)
					UISendCursorItemBack();
				else if (CursorGetState() == 8)
					MsgSendCommandDword(76, (DWORD)-1);
				if (UIGetState(3)) UIChangeState(3, 1, 0); else UIChangeState(3, 0, 0);
				UISpellselSetLeftShown(1);
			}
			else if (nX >= gnScreenWidth - 165 && nX <= gnScreenWidth - 117 && nY <= gnScreenHeight)
			{
				if (CursorGetState() == 6)
					UISendCursorItemBack();
				else if (CursorGetState() == 8)
					MsgSendCommandDword(76, (DWORD)-1);
				if (UIGetState(3)) UIChangeState(3, 1, 0); else UIChangeState(3, 0, 0);
				UISpellselSetLeftShown(0);
			}
			else if (nX >= gnScreenWidth / 2 - 145 && nX <= gnScreenWidth / 2 - 128 && nY >= gnScreenHeight - 28 && nY <= gnScreenHeight - 8)
				GameSetAlwaysRun(!GameGetAlwaysRun());
			else if (nX >= gnScreenWidth / 2 - 8 && nX <= gnScreenWidth / 2 + 5 && nY >= gnScreenHeight - 39 && nY <= gnScreenHeight - 13)
			{
				if (UIGetState(21)) UIChangeState(21, 1, 0); else UIChangeState(21, 2, 0);
				if (sgfPanelMenuPressed)
					sgfPanel1013eb34 = sgfPanel1013eb34 == 0;
			}
			sgfPanelPressed = FALSE;
			sgfPanel100fe4d4 = FALSE;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
		}
		else
			ptMsg->dwHandled = 0;
	}
	else
	{
		if (nX >= 117 && nX <= 165 && nY >= gnScreenHeight - 48 && nY <= gnScreenHeight)
		{
			if (UIGetState(3))
				UIChangeState(3, 1, 0);
		}
		else if (nX >= gnScreenWidth - 165 && nX <= gnScreenWidth - 117 && nY >= gnScreenHeight - 48 && nY <= gnScreenHeight)
		{
			if (UIGetState(3))
				UIChangeState(3, 1, 0);
		}
		sgfPanelPressed = FALSE;
		ptMsg->dwHandled = 0;
	}
	sgfPanelMenuPressed = FALSE;
	sgfPanelRunPressed = FALSE;
}

static void __fastcall UIPanelPlaceOrTakeBeltItem(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY)
{
	BELTBOXTXT tBox;
	BELTSTXT tBelt;
	UNIT *ptCursor;
	UNIT *ptItem;
	int nBox;

	BeltTblsGetBelt(sgnPanelBelt, &tBelt);
	int nFound = -1;
	for (nBox = 0; nBox < tBelt.numboxes; nBox++)
	{
		BeltTblsGetBox(sgnPanelBelt, &tBox, nBox);
		if (nX >= tBox.left && nX <= tBox.right && nY >= tBox.top && nY <= tBox.bottom)
		{
			nFound = nBox;
			break;
		}
	}
	nBox = nFound;
	if (nBox == -1)
		return;
	ptCursor = (UNIT *)INVENTORYGetCursorItem(dwInventory);
	ptItem = (UNIT *)INVENTORYGetBeltSlot(dwInventory, nBox);
	if (CursorGetState() == 6)
		return;
	if (ptCursor && D2CommonITEMSGetTypeBelt(ptCursor))
	{
		if (ptItem)
		{
			if (!ItemTestStatListOrPlayerState(ptCursor))
			{
				MsgSendCommandTwoDwords(37, ptCursor->dwId, ptItem->dwId);
				ItemCreateStatList(ptCursor);
			}
		}
		else
		{
			if (!ItemTestStatListOrPlayerState(ptCursor))
			{
				MsgSendCommandTwoDwords(35, ptCursor->dwId, (DWORD)(nBox & 65535));
				ItemCreateStatList(ptCursor);
			}
		}
		SoundInstCreateOrReuse(ItemGetSound(ptCursor), NULL, 0, 0, 0);
		return;
	}
	if (ptItem && !ptCursor && !ItemTestStatListOrPlayerState(ptItem))
	{
		MsgSendCommandDword(36, ptItem->dwId);
		ItemCreateStatList(ptItem);
	}
}

void __stdcall UIPanelOnMouseMove(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nX;
	int nY;

	if (!sgfInGame || GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = PanelMsgX(ptMsg);
	nY = PanelMsgY(ptMsg);
	ptPlayer = UnitGetPlayer();
	if (GameTestLeftButtonRepeat())
		return;
	if (sgfPanelBeltOpen)
	{
		if (UIPanelTestPointOnBelt(ptMsg))
		{
			if (UIGetState(31))
			{
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
			}
			UIPanelSetBeltHoverAt(ptPlayer, ptPlayer->ptInventory, nX, nY);
			return;
		}
		if (!UIGetState(31))
		{
			sgfPanelBeltOpen = FALSE;
			sgfPanel1013eafc = FALSE;
			ptMsg->dwHandled = 0;
			sgfPanelBeltHover = FALSE;
			return;
		}
		sgfPanel1013eafc = FALSE;
		ptMsg->dwHandled = 0;
		sgfPanelBeltHover = FALSE;
		return;
	}
	if (nX >= gnScreenWidth / 2 + 23 && nX <= gnScreenWidth / 2 + 145 && nY >= gnScreenHeight - 39 && nY <= gnScreenHeight - 10)
	{
		if (!UIGetStateUnchecked(9))
		{
			sgfPanelBeltOpen = TRUE;
			sgfPanel1013eafc = TRUE;
			UIPanelSetBeltHoverAt(ptPlayer, ptPlayer->ptInventory, nX, nY);
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		return;
	}
	ptMsg->dwHandled = 0;
	sgfPanelBeltHover = FALSE;
}

static void __fastcall UIPanelSetBeltHoverAt(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY)
{
	BELTBOXTXT tBox;
	BELTSTXT tBelt;
	UNIT *ptItem;
	DWORD dwPlace;
	int nBox;

	BeltTblsGetBelt(sgnPanelBelt, &tBelt);
	int nFound = -1;
	for (nBox = 0; nBox < tBelt.numboxes; nBox++)
	{
		BeltTblsGetBox(sgnPanelBelt, &tBox, nBox);
		if (nX >= tBox.left && nX <= tBox.right && nY >= tBox.top && nY <= tBox.bottom)
		{
			nFound = nBox;
			break;
		}
	}
	nBox = nFound;
	if (nBox == -1)
		return;
	ptItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
	if (CursorGetState() == 6)
		return;
	if (CursorGetState() == 8)
		return;
	if (ptItem)
	{
		sgfPanelBeltHover = TRUE;
		sgnPanelBeltBox = nBox;
	}
	else
	{
		ptItem = (UNIT *)INVENTORYGetBeltSlot(dwInventory, nBox);
		sgnPanelBeltBox = nBox;
		if (ptItem)
		{
			sgfPanelBeltHover = TRUE;
			if (ptItem == sgptPanel1013eb0c)
				return;
			dwPlace = D2CommonUnitGetX(ptItem);
			BeltTblsGetBox(sgnPanelBelt, &tBox, dwPlace);
			sgptPanelBeltItem = ptItem;
			sgptPanel1013eb0c = ptItem;
			sgnPanelBeltTextX = tBox.left + 14;
			sgnPanelBeltTextY = tBox.top;
			return;
		}
		sgfPanelBeltHover = FALSE;
	}
	sgptPanelBeltItem = NULL;
	sgptPanel1013eb0c = NULL;
}

void __stdcall UIPanelOnRButtonDown(_PARAMS *ptMsg)
{
	int nBox;
	UNIT *ptPlayer;
	BELTBOXTXT tBox;
	BELTSTXT tBelt;
	int nX;
	int nY;
	int i;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nY = PanelMsgY(ptMsg);
	nX = PanelMsgX(ptMsg);
	ptPlayer = UnitGetPlayer();
	if (UIPanelTestPointOnBelt(ptMsg))
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		if (CursorGetState() == 6)
			UISendCursorItemBack();
		else if (CursorGetState() == 8)
			MsgSendCommandDword(76, (DWORD)-1);
		nBox = -1;
		BeltTblsGetBelt(sgnPanelBelt, &tBelt);
		for (i = 0; i < tBelt.numboxes; i++)
		{
			BeltTblsGetBox(sgnPanelBelt, &tBox, i);
			if (nX >= tBox.left && nX <= tBox.right && nY >= tBox.top && nY <= tBox.bottom)
			{
				nBox = i;
				break;
			}
		}
		UIPanelUseBeltBox(ptPlayer, ptPlayer->ptInventory, nBox);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
	sgfPanelBeltHover = FALSE;
}

static void __fastcall UIPanelUseBeltBox(UNIT *ptPlayer, DWORD dwInventory, int nBox)
{
	INVGRIDTXT tGrid;
	UNIT *ptItem;
	ITEMSTXT *ptItemStats;
	DWORD dwRecord;
	DWORD dwX;
	DWORD dwY;
	BOOL fScroll;

	if (INVENTORYGetCursorItem(dwInventory) || UIGetState(9))
		return;
	dwRecord = D2CommonUnitGetInvRecordIndex(ptPlayer, 0);
	InvTblsGetGrid(dwRecord, &tGrid);
	ptItem = (UNIT *)INVENTORYGetBeltSlot(dwInventory, nBox);
	if (!ptItem)
		return;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(ptItem->dwClassId);
#line 2609
	D2ASSERT(ptItemStats);
	fScroll = ptItemStats->unique == 1 || ptItemStats->quest == 1;
	if (!fScroll && ptItemStats->useable != 1)
	{
		UnitSndPlayPlayerEvent(ptPlayer, 19);
		return;
	}
	if (fScroll)
	{
		UITextOpenScroll(ptItem, ptItemStats);
		return;
	}
	if (ItemTestStatListOrPlayerState(ptItem))
		return;
	dwY = D2CommonUnitGetY(ptPlayer);

	MsgSendCommandThreeDwords(38, ptItem->dwId, D2CommonUnitGetX(ptPlayer), dwY);
	ItemCreateStatList(ptItem);
	SoundInstCreateOrReuse(ItemGetSoundRemapped(ptItem), NULL, 0, 0, 0);
	sgfPanelBeltHover = FALSE;
}

void __stdcall UIPanelOnKeyClose(_PARAMS *ptMsg)
{
	UICloseOpenPanels(1, 0);
}

void __cdecl UIPanelOnUseBeltBoxOne(void)
{
	UNIT *ptPlayer;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (sgabPanel1013eb10[0] != 1)
		return;
	ptPlayer = UnitGetPlayer();
	UIPanelUseBeltBox(ptPlayer, ptPlayer->ptInventory, 0);
}

void __cdecl UIPanelOnUseBeltBoxTwo(void)
{
	UNIT *ptPlayer;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (sgabPanel1013eb10[1] != 1)
		return;
	ptPlayer = UnitGetPlayer();
	UIPanelUseBeltBox(ptPlayer, ptPlayer->ptInventory, 1);
}

void __cdecl UIPanelOnUseBeltBoxThree(void)
{
	UNIT *ptPlayer;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (sgabPanel1013eb10[2] != 1)
		return;
	ptPlayer = UnitGetPlayer();
	UIPanelUseBeltBox(ptPlayer, ptPlayer->ptInventory, 2);
}

void __cdecl UIPanelOnUseBeltBoxFour(void)
{
	UNIT *ptPlayer;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (sgabPanel1013eb10[3] != 1)
		return;
	ptPlayer = UnitGetPlayer();
	UIPanelUseBeltBox(ptPlayer, ptPlayer->ptInventory, 3);
}

void __fastcall UIPanelSetBeltBoxHasItem(DWORD dwColumn, DWORD bValue)
{
	if (dwColumn < 4)
		sgabPanel1013eb10[dwColumn] = (BYTE)bValue;
}

void __fastcall UIPanelResetBeltHover(void)
{
	sgnPanelBeltBox = -1;
	sgnPanelBeltTextX = -1;
	sgnPanelBeltTextY = -1;
	sgfPanelBeltHover = FALSE;
	sgptPanelBeltItem = NULL;
	sgptPanel1013eb0c = NULL;
}

void __fastcall UIPanelSetBeltRow(int nFrame)
{
#line 2737
	D2ASSERT(nFrame >= 0 && NUM_PANELBELTS);
	sgnPanelBelt = nFrame;
}

BOOL __fastcall UIPanelTestPointOnBelt(_PARAMS *ptMsg)
{
	BELTSTXT tBelt;
	BELTBOXTXT *ptTop;
	int nX;
	int nY;
	BOOL bOn;

	nX = PanelMsgX(ptMsg);
	nY = PanelMsgY(ptMsg);
	BeltTblsGetBelt(sgnPanelBelt, &tBelt);
	if (sgfPanelBeltOpen)
	{
		ptTop = &tBelt.box[tBelt.numboxes - 4];
		if (nX >= ptTop->left && nX <= tBelt.box[3].right && nY >= ptTop->top && nY <= tBelt.box[3].bottom)
			bOn = TRUE;
		else
			bOn = FALSE;
	}
	else if (nY > gnScreenHeight - 48 && nX >= gnScreenWidth / 2 + 23 && nX <= gnScreenWidth / 2 + 145 && nY >= gnScreenHeight - 39 && nY <= gnScreenHeight - 10)
		bOn = TRUE;
	else
		bOn = FALSE;
	return bOn;
}

void __fastcall UIPanelClearBeltItem(void)
{
	sgptPanelBeltItem = NULL;
	sgptPanel1013eb0c = NULL;
}

void __fastcall UIPanelSetBeltRowsOpen(void)
{
	sgfPanelBeltOpen = TRUE;
}
