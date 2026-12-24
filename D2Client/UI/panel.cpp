#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\panel.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
#include "D2Common.imports.h"

#define NUM_PANELBELTS		1

typedef long double PANELX87;

typedef float (__stdcall *PFNPANELANGLE)(int nAngle);
#define PanelFogCosine	((PFNPANELANGLE)D2QSSocketCosineRaw)
#define PanelFogSine	((PFNPANELANGLE)D2QSSocketSineRaw)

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

typedef HCELFILE T_sghSpellSelIcons;
#define sghSpellSelIcons (*(T_sghSpellSelIcons *)((BYTE *)&sgtSpellSelBlock + 628))
static int sgnPanelBelt = 2;
static BOOL sgfPanel100fe4d4 = 1;
static int sgnPanelBeltBox = -1;
static int sgnPanelBeltTextX = -1;
static int sgnPanelBeltTextY = -1;
static WORD sgawPanel100fe4e4[5] = { 3925, 3924, 3930, 3934, 3928 };
static DWORD sgadwPanelBeltKeys[4] = { 23, 24, 25, 26 };
static int sgaanPanelBeltRows[3][2] = { { 341, 439 }, { 341, 407 }, { 341, 375 } };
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
static HCELFILE sghPanelHostilePic = { 0 };
static HCELFILE sghPanelCtrlPnl = { 0 };
static HCELFILE sghPanelRunButton = { 0 };
static HCELFILE sghPanelMenuPanel = { 0 };
HCELFILE sghPanelSkillPoints = { 0 };
static HCELFILE sghPanelInvWarn = { 0 };
static PANELGLOBES sgtPanelGlobes = { 0 };
static HCELFILE sghPanelOverlap = NULL;
static BOOL sgfPanel1013eae4 = 0;
static BOOL sgfPanel1013eae8 = 0;
static DWORD sgadwPanelUnused2572[2] = { 0 };
static BOOL sgfPanelBeltHover = 0;
static BOOL sgfPanelBeltOpen = 0;
static BOOL sgfPanel1013eafc = 0;
static BOOL sgfPanel1013eb00 = 0;
static BOOL sgfPanelPressed = 0;
static UNIT *sgptPanelBeltItem = NULL;
static UNIT *sgptPanel1013eb0c = NULL;
static BYTE sgabPanel1013eb10[4] = { 0 };
static BYTE sgabPanelWarnSlots[6] = { 0 };
static DWORD sgadwPanelUnused2620[5] = { 0 };
static BOOL sgfPanelMenuPressed = 0;
static BOOL sgfPanel1013eb34 = 0;
static BOOL sgfPanelRunPressed = 0;
static BYTE sgbPanelColorRed = 0;
static BYTE sgbPanelColorGold = 0;
static BYTE sgbPanelColorBlue = 0;
static DWORD sgdwPanelUnused2656 = 0;
static DWORD sgdwPanelLevel = 0;
static int sgnPanel1013eb48 = 0;
void __fastcall UIPanelInitGlobeShapes(void);
void __fastcall UIPanelFreeGlobeShapes(void);
void __fastcall UIPanelDrawSkillButtons(void);
void __fastcall UIPanelInitColorRed(void);
void __fastcall UIPanelInitColorGold(void);
void __fastcall UIPanelInitColorBlue(void);
void __fastcall UIPanelInitBeltBoxColors(void);
static void __fastcall UIPanelDrawExperience(void);
static void __fastcall UIPanelDrawRunButtonText(void);
static void __fastcall UIPanelDrawStamina(void);
static void __fastcall UIPanelDrawMiniPanelButton(void);
static void __fastcall UIPanelDrawBelt(void);
static void __fastcall UIPanelDrawBeltItemText(void);
static void __fastcall UIPanelDrawMiniPanelButtonText(void);
static void __fastcall UIPanelPlaceOrTakeBeltItem(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY);
static void __fastcall UIPanelSetBeltHoverAt(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY);
static void __fastcall UIPanelUseBeltBox(UNIT *ptPlayer, DWORD dwInventory, int nBox);
void __fastcall UIPanelSetBeltRow(int nFrame);
BOOL __fastcall UIPanelTestPointOnBelt(_PARAMS *ptMsg);

#define PanelMsgX(ptMsg)	((int)(WORD)(ptMsg)->dwLParam)
#define PanelMsgY(ptMsg)	((int)((ptMsg)->dwLParam >> 16))

void __fastcall UIPanelInitGlobeShapes(void)
{
	char szName[260];
	int nRow;
	int nBest;
	int nDist;
	int nWidth;
	int i;
	int j;

	if (sgtPanelGlobes.field_000)
		return;
	for (i = 0; i < 640; i++)
		((DWORD *)&sgtPanelGlobes)[i] = 0;
	for (i = 0; i < 5; i++)
		SStrPrintf(szName, 260, "Panel\\HealthBubble%02d", i + 1);
	SeedInit_99f(&sgtPanelGlobes.tSeed);
	SeedSet_zey(&sgtPanelGlobes.tSeed, SeedInvent_reufe(0));
	sgtPanelGlobes.field_38c = 53;
	sgtPanelGlobes.field_390 = 427;
	sgtPanelGlobes.field_71c = 553;
	sgtPanelGlobes.field_720 = 427;
	for (nRow = 40; nRow < 80; nRow++)
	{
		nWidth = 80;
		nBest = nWidth;
		for (i = 0; i <= 128; i++)
		{
			nDist = 40 - (int)(__int64)(PanelFogCosine(i) * -40.0f) - nRow;
			if (nDist < 0)
				nDist = -nDist;
			if (nDist < nBest)
			{
				nBest = nDist;
				nWidth = -4 - (int)(__int64)(PanelFogSine(i) * -40.0f);
				nWidth = nWidth < 0 ? 0 : nWidth;
			}
		}
		sgtPanelGlobes.anLeft[nRow] = -nWidth;
		sgtPanelGlobes.anRight[nRow] = nWidth;
	}
	for (j = 0; j < 80; j++)
	{
		sgtPanelGlobes.anLeft[j] = sgtPanelGlobes.anLeft[79 - j];
		sgtPanelGlobes.anRight[j] = sgtPanelGlobes.anRight[79 - j];
	}
	for (j = 0; j < 16; j++)
	{
		sgtPanelGlobes.anSteps[j] = 0;
		if (j > 5)
			sgtPanelGlobes.anSteps[j] = 1;
		if (j > 9)
			sgtPanelGlobes.anSteps[j] = 2;
		if (j > 12)
			sgtPanelGlobes.anSteps[j] = 3;
		if (j > 14)
			sgtPanelGlobes.anSteps[j] = 4;
	}
}

void __fastcall UIPanelInit(void)
{
	char szPath[260];
	HCELFILE hCelFile;
	int nLanguage;

	sghPanelBtn = UILoadCel("Panel\\btn");
	nLanguage = StrGetUseLanguage();
	if (nLanguage >= 6 && nLanguage <= 9)
	{
		sprintf(szPath, "%s\\UI\\InvChar", "DATA\\LOCAL");
		hCelFile = ArchiveLoadCel(szPath, 0);
	}
	else
		hCelFile = UILoadCel("Panel\\InvChar");
	sghPanelInvChar = hCelFile;
	sghPanelArrow = UILoadCel("Panel\\Arrow");
	sghPanelInvWarn = UILoadCel("Panel\\Invwarn");
	sghPanelDuroIcon = UILoadCel("Panel\\DuroIcon");
	sghPanelGemSocket = UILoadCel("Panel\\GemSocket");
	sghPanelPopBelt = UILoadCel("Panel\\ctrlpnl_popbelt");
	sghPanelCtrlPnl = UILoadCel("Panel\\CtrlPnl7");
	sghPanelHlthMana = UILoadCel("Panel\\Hlthmana");
	sghPanelOverlap = UILoadCel("Panel\\overlap");
	sghPanelMenuButton = UILoadCel("Panel\\menubutton");
	sghPanelMenuPanel = UILoadCel("Panel\\menupanel");
	sghPanelSkillPoints = UILoadCel("Panel\\skillpoints");
	sghPanelRunButton = UILoadCel("Panel\\runbutton");
	sghPanelHostilePic = UILoadCel("Panel\\hostilepic");
	UIPanelInitGlobeShapes();
}

void __fastcall UIPanelFreeGlobeShapes(void)
{
	int i;

	if (!sgtPanelGlobes.field_000)
		return;
	for (i = 0; i < 5; i++)
	{
		if (sgtPanelGlobes.ahCelFiles[i])
			ArchiveFreeCel(sgtPanelGlobes.ahCelFiles[i]);
	}
	memset(&sgtPanelGlobes, 0, sizeof(sgtPanelGlobes));
}

void __fastcall UIPanelShutdown(void)
{
	ArchiveFreeCel(sghPanelBtn);
	ArchiveFreeCel(sghPanelInvChar);
	ArchiveFreeCel(sghPanelArrow);
	ArchiveFreeCel(sghPanelInvWarn);
	ArchiveFreeCel(sghPanelDuroIcon);
	ArchiveFreeCel(sghPanelGemSocket);
	ArchiveFreeCel(sghPanelPopBelt);
	ArchiveFreeCel(sghPanelCtrlPnl);
	ArchiveFreeCel(sghPanelHlthMana);
	ArchiveFreeCel(sghPanelOverlap);
	ArchiveFreeCel(sghPanelMenuButton);
	ArchiveFreeCel(sghPanelMenuPanel);
	ArchiveFreeCel(sghPanelSkillPoints);
	ArchiveFreeCel(sghPanelRunButton);
	ArchiveFreeCel(sghPanelHostilePic);
	sghPanelBtn = NULL;
	sghPanelInvChar = NULL;
	sghPanelArrow = NULL;
	sghPanelInvWarn = NULL;
	sghPanelDuroIcon = NULL;
	sghPanelGemSocket = NULL;
	sghPanelPopBelt = NULL;
	sghPanelCtrlPnl = NULL;
	sghPanelHlthMana = NULL;
	sghPanelOverlap = NULL;
	sghPanelMenuButton = NULL;
	sghPanelMenuPanel = NULL;
	sghPanelSkillPoints = NULL;
	sghPanelRunButton = NULL;
	sghPanelHostilePic = NULL;
	UIPanelFreeGlobeShapes();
}

void __fastcall UIPanelDrawHostilePic(void)
{
	D2CELCONTEXT tCelContext;
	int nY;

	memset(&tCelContext, 0, sizeof(tCelContext));
	nY = 0;
	if (!RosterTestAnyHostileToOwn())
		return;
	if (UIGetState(23) || UIGetState(25) || UIGetState(12) || UIGetState(24) || UIGetState(3) || UIGetState(1) || UIGetState(4))
		return;
	tCelContext.hCelFile = sghPanelHostilePic;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	if (UIGetState(10))
		nY = 70;
	D2GfxScaleDrawCel(&tCelContext, 582, nY + 45, -1, 1, 0);
}

void __fastcall UIPanelDrawSkillButtons(void)
{
	UNIT *ptPlayer;
	DWORD dwSkill;
	SKILLSTXT *ptSkillTxt;
	DWORD dwFlag;
	HCELFILE hClassIcons;
	DWORD dwRoom;
	DWORD dwValue;

	ptPlayer = UnitGetPlayer();
	dwSkill = UnitGetLeftSkill_y5(ptPlayer);
	ptSkillTxt = (SKILLSTXT *)SkillsGetNodeTypeRecord_xx3(dwSkill);
	dwFlag = 0;
	hClassIcons = UISpellselGetClassIconCel();
	dwRoom = UnitGetPathRoom_018(UnitGetPlayer());
	if (dwSkill)
		dwFlag = UISpellselCalcIconMode(ptPlayer, dwSkill);
	if ((int)ptSkillTxt->dwSkillId < 6)
	{
		if (!ptSkillTxt->InTown && DungeonRoomIsTown_5b(dwRoom))
			dwFlag = 1;
		UISpellselDrawSkillIcon(sghSpellSelIcons, ptSkillTxt, dwFlag, 117, 480, 1);
		UISpellselDrawSkillHint(ptSkillTxt, dwFlag, 0, 117, 480);
	}
	else
	{
		if (DungeonRoomIsTown_5b(dwRoom) && !ptSkillTxt->InTown)
			dwFlag = 1;
		UISpellselDrawSkillIcon(hClassIcons, ptSkillTxt, dwFlag, 117, 480, 1);
		UISpellselDrawSkillHint(ptSkillTxt, dwFlag, SkillsCalcNodeLevel_yz8(ptPlayer, dwSkill, 1), 117, 480);
	}
	dwSkill = UnitGetRightSkill_djr(ptPlayer);
	ptSkillTxt = (SKILLSTXT *)SkillsGetNodeTypeRecord_xx3(dwSkill);
	if (dwSkill)
		dwFlag = UISpellselCalcIconMode(ptPlayer, dwSkill);
	if ((int)ptSkillTxt->dwSkillId >= 6 && ((int)ptSkillTxt->dwSkillId < 217 || (int)ptSkillTxt->dwSkillId > 220))
	{
		if (DungeonRoomIsTown_5b(dwRoom) && !ptSkillTxt->InTown)
			dwFlag = 1;
		UISpellselDrawSkillIcon(hClassIcons, ptSkillTxt, dwFlag, 475, 480, 0);
		UISpellselDrawSkillHint(ptSkillTxt, dwFlag, SkillsCalcNodeLevel_yz8(ptPlayer, dwSkill, 1), 475, 480);
		return;
	}
	if (!ptSkillTxt->InTown && DungeonRoomIsTown_5b(dwRoom))
		dwFlag = 1;
	UISpellselDrawSkillIcon(sghSpellSelIcons, ptSkillTxt, dwFlag, 475, 480, 0);
	UISpellselDrawSkillHint(ptSkillTxt, dwFlag, 0, 475, 480);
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

static inline void UIPanelDrawWarnPicture(DWORD dwFrame)
{
	D2CELCONTEXT tCelContext;
	int nX;
	int nY;
	DWORD j;

	nX = 585;
	nY = 155;
	for (j = 0; j < 6; j++)
	{
		if (!sgabPanelWarnSlots[j])
		{
			sgabPanelWarnSlots[j] = 1;
			nX = 585 - j * 40;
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
	BOOL fType5;
	BOOL fType6;
	BOOL fType1b;
	BOOL fType23;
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
	fType1b = FALSE;
	fType23 = FALSE;
	fType5 = FALSE;
	fType6 = FALSE;
	for (i = 0; i < sgdwPanelHandLocs; i++)
	{
		ptItem = (UNIT *)INVENTORYGetLocSlot_gb(dwInventory, sgadwPanelHandLocs[i]);
		if (!ptItem)
			continue;
		switch (ITEMSGetType_4qv(ptItem))
		{
		case 27:
			fType1b = TRUE;
			break;
		case 5:
			fType5 = TRUE;
			break;
		case 35:
			fType23 = TRUE;
			break;
		case 6:
			fType6 = TRUE;
			break;
		}
	}
	if ((fType1b && !fType5) || (fType23 && !fType6))
	{
		UIPanelDrawWarnPicture(2);
	}
	for (i = 0; i < sgdwPanelHandLocs; i++)
	{
		ptItem = (UNIT *)INVENTORYGetLocSlot_gb(dwInventory, sgadwPanelHandLocs[i]);
		if (!ptItem)
			continue;
		bKind = ITEMSGetTypeQntWarning_yb(ptItem);
		if (!bKind)
			continue;
		for (k = 0; k < sgdwPanelStackWarns; k++)
		{
			if (bKind != sgatPanelStackWarns[k].dwKind)
				continue;
			ptItemTxt = (ITEMSTXT *)ItemTblsGetItemStats_wb2(ptItem->dwClassId);
			dwCount = StatsUnitGetValue_8t(ptItem, 70);
			for (dwNode = (DWORD)INVENTORYGetCategoryListHead_3rh(dwInventory); dwNode; dwNode = INVENTORYNodeGetNext_0t(dwNode))
			{
				ptOther = (UNIT *)INVENTORYNodeGetKeyA_omb(dwNode);
				if (ptOther == ptItem || ITEMSDataGetPage_7vn(ptOther))
					continue;
				ptOtherTxt = (ITEMSTXT *)ItemTblsGetItemStats_wb2(ptOther->dwClassId);
				if (ptOtherTxt->code != ptItemTxt->code)
					continue;
				dwCount += (DWORD)StatsUnitGetValue_8t(ptOther, 70);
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
		ptItem = (UNIT *)INVENTORYGetLocSlot_gb(dwInventory, dwLoc);
		if (!ptItem)
			continue;
		nMax = StatsUnitCalcMaxDurability_0a(ptItem);
		if (!nMax)
			continue;
		if (StatsUnitGetValue_8t(ptItem, 72) * 100 / nMax <= 20)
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
	nY = 0;
	tCelContext.hCelFile = sghPanelDuroIcon;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = (DWORD)nFrame;
	if (UIGetState(10))
	{
		if (RosterTestAnyHostileToOwn())
			nY = 43;
		D2GfxScaleDrawCel(&tCelContext, 580, nY + 140, -1, 1, 0);
	}
	else
		D2GfxScaleDrawCel(&tCelContext, 580, 110, -1, 1, 0);
}

void __fastcall UIPanelDrawDurability(void)
{
	DWORD dwInventory;
	int nLoc;
	DWORD dwLoc;
	UNIT *ptItem;
	int nMax;
	int nType;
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
		ptItem = (UNIT *)INVENTORYGetLocSlot_gb(dwInventory, dwLoc);
		nState = 0;
		fType2 = FALSE;
		fType56 = FALSE;
		if (ptItem)
		{
			nMax = StatsUnitCalcMaxDurability_0a(ptItem);
			nType = (int)ITEMSGetType_4qv(ptItem);
			fType2 = nType == 2;
			if (nType == 5 || nType == 6)
				fType56 = TRUE;
			else
				fType56 = FALSE;
			if (nMax)
			{
				nPercent = StatsUnitGetValue_8t(ptItem, 72) * 100 / nMax;
				if (nPercent <= 0)
					nState = 2;
				else if (nPercent <= 20)
					nState = 1;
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
	if (nX >= 30 && nX <= 110 && nY >= 405 && nY <= 465)
	{
		nValue = StatsUnitGetValue_8t(ptPlayer, 6) >> 8;
		nMax = StatsUnitCalcMaxHp_kb(ptPlayer) >> 8;
		ptUnit = UnitGetPlayer();
		if (ptUnit->eType == 0 && ptUnit->dwMode != 17 && nValue >= 0 && nValue <= 1)
			nValue = 1;
		Unicode wszLine[100];
		D2LangUnicodesprintf(100, wszLine, (DWORD)D2LangStrGetStringByIndex(4165), nValue, nMax);
		D2LangUnicodestrcat(wszText, wszLine);
		nWidth = (140 - D2WinFontGetTextWidth(wszText)) / 2;
		D2WinFontDrawText(wszText, nWidth, 385, 0, 0);
	}
	else if (nX >= 529 && nX <= 609 && nY >= 405 && nY <= 465)
	{
		nValue = StatsUnitGetValue_8t(ptPlayer, 8) >> 8;
		nMax = StatsUnitCalcMaxMana_if8(ptPlayer) >> 8;
		Unicode wszLine[100];
		D2LangUnicodesprintf(100, wszLine, (DWORD)D2LangStrGetStringByIndex(4166), nValue, nMax);
		D2LangUnicodestrcat(wszText, wszLine);
		nWidth = (100 - D2WinFontGetTextWidth(wszText)) / 2;
		D2WinFontDrawText(wszText, nWidth + 519, 385, 0, 0);
	}
}

static void UIPanelDrawLifeGlobe(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptPlayer;
	int nValue;
	int nMax;
	int nRows;
	int nPart;

	ptPlayer = UnitGetPlayer();
	nValue = StatsUnitGetValue_8t(ptPlayer, 6);
	nMax = StatsUnitCalcMaxHp_kb(ptPlayer);
	if (nMax)
	{
		if (nValue > nMax)
			nValue = nMax;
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
		if (StatsGetState_yq(UnitGetPlayer(), 100))
		{
			nPart = StatsUnitGetValue_8t(UnitGetPlayer(), 74) * 80 / 100;
			if (nPart > 80)
				nPart = 80;
			if (nPart > nRows)
			{
				if (D2GfxGetDisplayType() == 6)
					D2GfxScaleDrawSpriteRows(&tCelContext, 28, 467, nRows, nPart - nRows, 0);
				else
					D2GfxScaleDrawSpriteRows(&tCelContext, 29, 467, nRows, nPart - nRows, 0);
			}
		}
		tCelContext.dwFrame = StatsGetState_yq(UnitGetPlayer(), 2) ? 2 : 0;
		if (nRows)
		{
			switch (D2GfxGetDisplayType())
			{
			case 1:
			case 3:
				D2GfxScaleDrawSpriteRows(&tCelContext, 29, 467, 0, nRows, 5);
				break;
			default:
				D2GfxScaleDrawSpriteRows(&tCelContext, 29, 467, 0, nRows, 5);
			}
		}
		tCelContext.hCelFile = sghPanelOverlap;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, 28, 475, -1, 5, 0);
	}
}

static void UIPanelDrawManaGlobe(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptPlayer;
	int nValue;
	int nMax;
	int nRows;
	int nPart;

	ptPlayer = UnitGetPlayer();
	nValue = StatsUnitGetValue_8t(ptPlayer, 8);
	nMax = StatsUnitCalcMaxMana_if8(ptPlayer);
	if (nMax)
	{
		if (nValue > nMax)
			nValue = nMax;
		nRows = nValue * 80 / nMax;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.dwDirection = 0;
		tCelContext.hCelFile = sghPanelHlthMana;
		tCelContext.dwFrame = 1;
		if (StatsGetState_yq(UnitGetPlayer(), 106))
		{
			nPart = StatsUnitGetValue_8t(UnitGetPlayer(), 26) * 80 / 100;
			if (nPart > 80)
				nPart = 80;
			if (nPart > nRows)
			{
				if (D2GfxGetDisplayType() == 6)
					D2GfxScaleDrawSpriteRows(&tCelContext, 528, 467, nRows, nPart - nRows, 0);
				else
					D2GfxScaleDrawSpriteRows(&tCelContext, 529, 467, nRows, nPart - nRows, 0);
			}
		}
		switch (D2GfxGetDisplayType())
		{
		case 1:
		case 3:
			D2GfxScaleDrawSpriteRows(&tCelContext, 529, 467, 0, nRows, 5);
			break;
		default:
			D2GfxScaleDrawSpriteRows(&tCelContext, 529, 467, 0, nRows, 5);
		}
		tCelContext.hCelFile = sghPanelOverlap;
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, 530, 471, -1, 5, 0);
	}
}

static void UIPanelDrawRunButton(int nX, int nY)
{
	Unicode wszUnused[100];
	D2CELCONTEXT tCelContext;
	int i;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghPanelRunButton;
	if (GameGetAlwaysRun())
	{
		if (sgfPanelRunPressed && nX >= 175 && nX <= 192 && nY >= 452 && nY <= 472)
			tCelContext.dwFrame = 3;
		else
			tCelContext.dwFrame = 2;
	}
	else
	{
		if (sgfPanelRunPressed && nX >= 175 && nX <= 192 && nY >= 452 && nY <= 472)
			tCelContext.dwFrame = 1;
		else
			tCelContext.dwFrame = 0;
	}
	D2GfxScaleDrawCel(&tCelContext, 175, 470, -1, 5, 0);}

void __fastcall UIPanelDraw(void)
{
	D2CELCONTEXT tPanelContext;
	int nRenderer;
	int nY;
	int nX;
	DWORD dwLevel;
	DWORD dwRoom;
	int i;

	nRenderer = 0;
	if (D2GfxGetDisplayType() == 3)
		nRenderer = 1;
	memset(&tPanelContext, 0, sizeof(tPanelContext));
	nY = 480 - nRenderer;
	tPanelContext.hCelFile = sghPanelCtrlPnl;
	tPanelContext.dwDirection = 0;
	tPanelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tPanelContext, 0, nY, -1, 5, 0);
	tPanelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tPanelContext, 165, 480, -1, 5, 0);
	tPanelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tPanelContext, 293, 480, -1, 5, 0);
	tPanelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tPanelContext, 421, 480, -1, 5, 0);
	tPanelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tPanelContext, 523, nY, -1, 5, 0);

	UIPanelDrawLifeGlobe();
	UIPanelDrawManaGlobe();
	UIPanelDrawExperience();
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	UIPanelDrawRunButton(nX, nY);
	if (nX >= 175 && nX <= 192 && nY >= 452 && nY <= 472)
		UIPanelDrawRunButtonText();
	UIPanelDrawStamina();
	UIPanelDrawMiniPanelButton();
	UIPanelDrawBelt();
	UIPanelDrawSkillButtons();
	UIPanelDrawBeltItemText();
	dwRoom = UnitGetControlRoom();
	if (dwRoom)
	{
		dwLevel = DungeonRoomGetLevelId_r3(dwRoom);
		if (sgdwPanelLevel != dwLevel)
		{
			sgdwPanelLevel = dwLevel;
			sgnPanel1013eb48 = 60;
		}
	}
	UIPanelDrawMiniPanelButtonText();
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
	dwLevel = StatsUnitGetValue_8t(ptPlayer, 12);
	dwExperience = StatsUnitGetValue_8t(ptPlayer, 13);
	dwNext = DataTblsGetExperience_b8e(dwClass, StatsUnitGetBaseValue_ebl(ptPlayer, 12));
	dwLast = DataTblsGetExperience_b8e(dwClass, dwLevel - 1);
	dwRange = dwNext - dwLast;
	dwProgress = dwExperience - dwLast;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	Unicode wszText[100];
	if (nX >= 174 && nX <= 297 && nY >= 437 && nY <= 446)
	{
		D2LangUnicodesprintf(100, wszText, (const WORD *)D2LangStrGetStringByIndex(4163), dwExperience, dwNext);
		D2WinFontSetHoverText(wszText, 174, 429, 0, 1);
	}
	if (dwRange)
	{
		dwWidth = dwProgress * 119 / dwRange;
		dwMaxLevel = DataTblsGetMaxLevel_nxgd(dwClass);
		if (dwLevel < dwMaxLevel && dwWidth > 0)
		{
			D2GfxScaleDrawLine(176, 442, dwWidth + 176, 442, 255, 255);
			D2GfxScaleDrawLine(176, 443, dwWidth + 176, 443, 255, 255);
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
	D2WinFontSetHoverText(wszText, 175, 457, 0, 1);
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
	nStamina = StatsUnitGetValue_8t(ptPlayer, 10);
	nMax = StatsUnitCalcMaxStamina_61y(ptPlayer);
	if (!sgbPanelColorRed)
	{
		UIPanelInitColorRed();
		UIPanelInitColorGold();
		UIPanelInitColorBlue();
	}
	dwColor = sgbPanelColorGold;
	if (nMax + 5 < nStamina || StatsGetState_yq(ptPlayer, 136))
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
	GfxDrawRect(193, 452, nWidth, 18, dwColor, 2);
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	nStamina = StatsUnitGetValue_8t(ptPlayer, 10) / 256;
	nMax = StatsUnitCalcMaxStamina_61y(ptPlayer) / 256;
	dwTextColor = 0;
	if (nStamina > nMax || StatsGetState_yq(ptPlayer, 136))
	{
		nStamina = nMax;
		dwTextColor = 3;
	}
	Unicode wszText[100];
	if (nX >= 193 && nX <= 295 && nY >= 452 && nY <= 470)
	{
		D2LangUnicodesprintf(100, wszText, (const WORD *)D2LangStrGetStringByIndex(4164) , nStamina, nMax);
		D2WinFontSetHoverText(wszText, 244, 427, dwTextColor, 1);
	}
}

static void __fastcall UIPanelDrawMiniPanelButton(void)
{
	D2CELCONTEXT tCelContext;
	int nX;
	int nY;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghPanelMenuButton;
	tCelContext.dwDirection = 0;
	if (UIGetState(21))
	{
		if (sgfPanelMenuPressed)
		{
			nY = (int)CursorGetY();
			nX = (int)CursorGetX();
			if (nX >= 312 && nX <= 325 && nY >= 441 && nY <= 467)
				tCelContext.dwFrame = 3;
			else
				tCelContext.dwFrame = 2;
		}
		else
			tCelContext.dwFrame = 2;
	}
	else
	{
		if (sgfPanelMenuPressed)
		{
			nY = (int)CursorGetY();
			nX = (int)CursorGetX();
			if (nX >= 312 && nX <= 325 && nY >= 441 && nY <= 467)
				tCelContext.dwFrame = 1;
			else
				tCelContext.dwFrame = 0;
		}
		else
			tCelContext.dwFrame = 0;
	}
	D2GfxScaleDrawCel(&tCelContext, 312, 464, -1, 5, 0);
}

static inline void UIPanelDrawBeltBoxSquare(int nBox, int nColor)
{
	BELTBOXTXT tBox;

	UIPanelInitBeltBoxColors();
	if (nColor == 2)
		return;
	BeltTblsGetBox_6t(sgnPanelBelt, &tBox, nBox);
	GfxDrawRect(tBox.left, tBox.top, 29, 29, sgabPanelColors[nColor], 0);
}

static inline void UIPanelDrawCursorBeltBox(DWORD dwInventory)
{
	UNIT *ptCursor;
	DWORD dwItemAtBox;

	ptCursor = (UNIT *)INVENTORYGetCursorItem_nkc(dwInventory);
	if (!ptCursor || !sgfPanelBeltHover || sgnPanelBeltBox < 0)
		return;
	if (!INVENTORYGetBeltSlot_yq(dwInventory, sgnPanelBeltBox) && ITEMSGetTypeBelt_1r(ptCursor))
	{
		UIPanelDrawBeltBoxSquare(sgnPanelBeltBox, 1);
		return;
	}
	if (INVENTORYGetBeltSlotFor_zlp(dwInventory, ptCursor, sgnPanelBeltBox, &dwItemAtBox))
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
	BYTE *pbRow;
	int *pnRow;
	DWORD dwInventory;
	UNIT *ptItem;
	DWORD dwPlace;
	WORD *pwszEnd;
	int nLength;
	int nBox;
	int i;
	int nWidth;
	BOOL fFlag;

	D2WinFontSet(1);
	dwInventory = UnitGetPlayer()->ptInventory;
	ptItem = (UNIT *)INVENTORYGetLocSlot_gb(dwInventory, 8);
	if (ptItem)
	{
		if (ITEMSGetType_4qv(ptItem) == 19)
			UIPanelSetBeltRow((int)UnitGetItemCodeValue_tc(ptItem));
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
		for (pnRow = sgaanPanelBeltRows[0], pbRow = abRows, i = 3; i; pbRow++, pnRow += 2, i--)
		{
			if (*pbRow)
				D2GfxScaleDrawCel(&tCelContext, pnRow[0], pnRow[1], -1, 5, 0);
		}
	}
	BeltTblsGetBelt_r85(sgnPanelBelt, &tBelt);
	nBox = 0;
	while (nBox < tBelt.numboxes)
	{
		if (nBox > 3 && !sgfPanel1013eb00)
			break;
		ptItem = (UNIT *)INVENTORYGetBeltSlot_yq(dwInventory, nBox);
		if (!ptItem)
		{
			nBox++;
			continue;
		}
		dwPlace = UnitGetX_ypi(ptItem);
		fFlag = ITEMSDataTestFlags_z4(ptItem, 4);
		if (fFlag || !ITEMSGetTypeUseable_cu(ptItem) || ItemTestStatListOrPlayerState(ptItem))
			UIPanelDrawBeltBoxSquare(dwPlace, 0);
		else if (ptItem == sgptPanelBeltItem && sgfPanelBeltHover)
			UIPanelDrawBeltBoxSquare(dwPlace, 1);
		else
			UIPanelDrawBeltBoxSquare(dwPlace, 2);
		BeltTblsGetBox_6t(sgnPanelBelt, &tPlace, dwPlace);
		GfxItemDrawInPanel(ptItem, tPlace.left, tPlace.top);
		if (nBox >= arrsize(sgadwPanelBeltKeys) || !ITEMSGetTypeUseable_cu(ptItem))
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
	if (INVENTORYGetCursorItem_nkc(ptPlayer->ptInventory))
		return;
	if (sgnPanelBeltBox > 3 && !sgfPanelBeltOpen && !sgfPanel1013eafc)
		return;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(sgptPanelBeltItem->dwClassId);
#line 1251
	D2ASSERT(ptItemStats);
	UIInvWriteItemName(sgptPanelBeltItem, (WORD *)wszName, 256);
	if (ITEMSDataGetModType_wcb(sgptPanelBeltItem) != 3)
		UIModsWriteItemStatLines(sgptPanelBeltItem, (WORD *)wszProps, 512);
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

static void __fastcall UIPanelDrawMiniPanelButtonText(void)
{
	int nX;
	int nY;

	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nX < 312 || nX > 325 || nY < 441 || nY > 467)
		return;
	if (UIGetState(21))
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(4168), 319, 441, 0, 1);
	else
		D2WinFontSetHoverText(D2LangStrGetStringByIndex(4167), 319, 441, 0, 1);
}

void __stdcall UIPanelOnLButtonDown(_PARAMS *ptMsg)
{
	BELTSTXT tBelt;
	int nX;
	int nY;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nY = PanelMsgY(ptMsg);
	nX = PanelMsgX(ptMsg);
	BeltTblsGetBelt_r85(sgnPanelBelt, &tBelt);
	if (UIPanelTestPointOnBelt(ptMsg))
		sgfPanelPressed = TRUE;
	else if (nY > 432)
	{
		if (nX >= 117 && nX <= 165 && nY <= 480)
		{
			sgfPanelPressed = TRUE;
			sgfPanel1013eae4 = TRUE;
		}
		else if (nX >= 475 && nX <= 523 && nY <= 480)
		{
			sgfPanelPressed = TRUE;
			sgfPanel1013eae8 = TRUE;
		}
		else if (nX >= 312 && nX <= 325 && nY >= 441 && nY <= 467)
		{
			sgfPanelPressed = TRUE;
			sgfPanelMenuPressed = TRUE;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		else if (nX >= 175 && nX <= 192 && nY >= 452 && nY <= 472)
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
	BELTSTXT tBelt;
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
	BeltTblsGetBelt_r85(sgnPanelBelt, &tBelt);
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
			else if (nX >= 312 && nX <= 325 && nY >= 441 && nY <= 467)
			{
				if (UIGetState(21))
					UIChangeState(21, 1, 0);
				else
					UIChangeState(21, 2, 0);
			}
			else if (nX >= 117 && nX <= 165 && nY >= 432 && nY <= 480)
			{
				UIChangeState(3, 2, 0);
				UISpellselSetLeftShown(1);
			}
			else if (nX >= 475 && nX <= 523 && nY >= 432 && nY <= 480)
			{
				UIChangeState(3, 2, 0);
				UISpellselSetLeftShown(0);
			}
			else if (nX >= 175 && nX <= 192 && nY >= 452 && nY <= 472)
				GameSetAlwaysRun(!GameGetAlwaysRun());
			sgfPanelPressed = FALSE;
		}
		else if (nY > 432)
		{
			if (nX >= 343 && nX <= 465 && nY >= 441 && nY <= 470)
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
			else if (nX >= 117 && nX <= 165 && nY <= 480)
			{
				if (CursorGetState() == 6)
					UISendCursorItemBack();
				else if (CursorGetState() == 8)
					MsgSendCommandDword(76, (DWORD)-1);
				if (UIGetState(3)) UIChangeState(3, 1, 0); else UIChangeState(3, 0, 0);
				UISpellselSetLeftShown(1);
			}
			else if (nX >= 475 && nX <= 523 && nY <= 480)
			{
				if (CursorGetState() == 6)
					UISendCursorItemBack();
				else if (CursorGetState() == 8)
					MsgSendCommandDword(76, (DWORD)-1);
				if (UIGetState(3)) UIChangeState(3, 1, 0); else UIChangeState(3, 0, 0);
				UISpellselSetLeftShown(0);
			}
			else if (nX >= 175 && nX <= 192 && nY >= 452 && nY <= 472)
				GameSetAlwaysRun(!GameGetAlwaysRun());
			else if (nX >= 312 && nX <= 325 && nY >= 441 && nY <= 467)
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
		if (nX >= 117 && nX <= 165 && nY >= 432 && nY <= 480)
		{
			if (UIGetState(3))
				UIChangeState(3, 1, 0);
		}
		else if (nX >= 475 && nX <= 523 && nY >= 432 && nY <= 480)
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

	BeltTblsGetBelt_r85(sgnPanelBelt, &tBelt);
	int nFound = -1;
	for (nBox = 0; nBox < tBelt.numboxes; nBox++)
	{
		BeltTblsGetBox_6t(sgnPanelBelt, &tBox, nBox);
		if (nX >= tBox.left && nX <= tBox.right && nY >= tBox.top && nY <= tBox.bottom)
		{
			nFound = nBox;
			break;
		}
	}
	nBox = nFound;
	if (nBox == -1)
		return;
	ptCursor = (UNIT *)INVENTORYGetCursorItem_nkc(dwInventory);
	ptItem = (UNIT *)INVENTORYGetBeltSlot_yq(dwInventory, nBox);
	if (CursorGetState() == 6)
		return;
	if (ptCursor && ITEMSGetTypeBelt_1r(ptCursor))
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
	BELTSTXT tBelt;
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
	BeltTblsGetBelt_r85(sgnPanelBelt, &tBelt);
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
	if (nX >= 343 && nX <= 465 && nY >= 441 && nY <= 470)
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

	BeltTblsGetBelt_r85(sgnPanelBelt, &tBelt);
	int nFound = -1;
	for (nBox = 0; nBox < tBelt.numboxes; nBox++)
	{
		BeltTblsGetBox_6t(sgnPanelBelt, &tBox, nBox);
		if (nX >= tBox.left && nX <= tBox.right && nY >= tBox.top && nY <= tBox.bottom)
		{
			nFound = nBox;
			break;
		}
	}
	nBox = nFound;
	if (nBox == -1)
		return;
	ptItem = (UNIT *)INVENTORYGetCursorItem_nkc(dwInventory);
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
		ptItem = (UNIT *)INVENTORYGetBeltSlot_yq(dwInventory, nBox);
		sgnPanelBeltBox = nBox;
		if (ptItem)
		{
			sgfPanelBeltHover = TRUE;
			if (ptItem == sgptPanel1013eb0c)
				return;
			dwPlace = UnitGetX_ypi(ptItem);
			BeltTblsGetBox_6t(sgnPanelBelt, &tBox, dwPlace);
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
		BeltTblsGetBelt_r85(sgnPanelBelt, &tBelt);
		for (i = 0; i < tBelt.numboxes; i++)
		{
			BeltTblsGetBox_6t(sgnPanelBelt, &tBox, i);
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

	if (INVENTORYGetCursorItem_nkc(dwInventory))
		return;
	dwRecord = UnitGetInvRecordIndex_ki(ptPlayer, 0);
	InvTblsGetGrid_wc(dwRecord, &tGrid);
	ptItem = (UNIT *)INVENTORYGetBeltSlot_yq(dwInventory, nBox);
	if (!ptItem)
		return;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(ptItem->dwClassId);
#line 2235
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
	dwY = UnitGetY_a1(ptPlayer);

	MsgSendCommandThreeDwords(38, ptItem->dwId, UnitGetX_ypi(ptPlayer), dwY);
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
#line 2363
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
	BeltTblsGetBelt_r85(sgnPanelBelt, &tBelt);
	if (sgfPanelBeltOpen)
	{
		ptTop = &tBelt.box[tBelt.numboxes - 4];
		if (nX >= ptTop->left && nX <= tBelt.box[3].right && nY >= ptTop->top && nY <= tBelt.box[3].bottom)
			bOn = TRUE;
		else
			bOn = FALSE;
	}
	else if (nY > 432 && nX >= 343 && nX <= 465 && nY >= 441 && nY <= 470)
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
