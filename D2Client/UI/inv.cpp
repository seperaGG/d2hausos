#include <stdarg.h>
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\inv.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
#include "CmnItems.h"
#include "char.h"

static DWORD sgdwInv100fabe0 = 1;
static DWORD sgdwInv100fabe4 = 1;
static int sgnInvTextX = -1;
static int sgnInvTextY = -1;
static int sgnInvTextLowX = -1;
static int sgnInvTextLowY = -1;
static int sgnInvPlaceX = -1;
static int sgnInvPlaceY = -1;
static BOOL __fastcall UIInvBodyLocOnRArm(UNIT *ptPlayer, DWORD dwInventory, int nLoc);
static BOOL __fastcall UIInvBodyLocOnLArm(UNIT *ptPlayer, DWORD dwInventory, int nLoc);
static BOOL __fastcall UIInvBodyLocOnOther(UNIT *ptPlayer, DWORD dwInventory, int nLoc);

typedef BOOL (__fastcall *PFNINVBODYLOC)(UNIT *ptPlayer, DWORD dwInventory, int nLoc);

static PFNINVBODYLOC sgapfnInvBodyLoc[11] =
{
	NULL,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnRArm,
	UIInvBodyLocOnLArm,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
	UIInvBodyLocOnOther,
};
static INVWEAPONCLASS sgatInvWeaponClass[14] =
{
	{ 57, 4077 },
	{ 28, 4078 },
	{ 30, 4079 },
	{ 32, 4080 },
	{ 38, 4081 },
	{ 44, 4082 },
	{ 33, 4083 },
	{ 27, 4084 },
	{ 26, 4085 },
	{ 34, 4086 },
	{ 35, 4087 },
	{ 67, 21258 },
	{ 88, 21258 },
	{ 68, 4085 },
};
static INVWEAPONCLASS sgatInvSpeedName[7] =
{
	{ 0, 4088 },
	{ 1, 4089 },
	{ 2, 4090 },
	{ 3, 4091 },
	{ 4, 4092 },
	{ 5, 4093 },
	{ 6, 4094 },
};
static int sgaanInvSpeed[18][5] =
{
	{ 1, 1, 1, 1, 1 },
	{ 1, 1, 1, 1, 1 },
	{ 1, 1, 1, 1, 1 },
	{ 1, 1, 2, 1, 1 },
	{ 2, 1, 2, 2, 1 },
	{ 2, 1, 2, 2, 2 },
	{ 2, 2, 3, 2, 2 },
	{ 3, 2, 3, 3, 2 },
	{ 3, 2, 3, 3, 3 },
	{ 3, 2, 4, 3, 3 },
	{ 4, 3, 4, 4, 3 },
	{ 4, 3, 4, 4, 4 },
	{ 4, 3, 5, 4, 4 },
	{ 5, 4, 5, 5, 4 },
	{ 5, 4, 5, 5, 5 },
	{ 5, 4, 5, 5, 5 },
	{ 5, 5, 5, 5, 5 },
	{ 5, 5, 5, 5, 5 },
};
static int sgaanInvSpeedColumn[7][2] = { { 0, 2 }, { 1, 4 }, { 1, 4 }, { 0, 3 }, { 0, 3 }, { 1, 4 }, { 0, 3 } };
static INVSPELLROW sgatInvSpellRow[10] =
{
	{ 13, 30, 1 },
	{ 14, 50, 1 },
	{ 15, 80, 1 },
	{ 16, 120, 1 },
	{ 17, 200, 1 },
	{ 18, 20 },
	{ 19, 40 },
	{ 20, 60 },
	{ 21, 80 },
	{ 22, 100 },
};
static DWORD sgdwInvSpellRows = 10;
struct INVPICPOS
{
	int nX;
	int nY;
};
static INVPICPOS sgatInvBodyPicPos[12] =
{
	{ 2, -2 },
	{ 0, -1 },
	{ -1, -4 },
	{ 0, -1 },
	{ -1, -2 },
	{ 0, -1 },
	{ 0, -1 },
	{ 0, -1 },
	{ 0, -2 },
	{ 0, -2 },
	{ -5, 4 },
	{ -5, 4 },
};
static INVTAB sgatInvTab[4] = { { 42, 20, 4036 }, { 121, 20, 4037 }, { 201, 20, 4037 }, { 281, 20, 4039 } };
static int sgnInvTabs = 4;
static int sgnInvPageTabRow = 3;
static int sgnInvPageTabs = 4;
static int sgaanInvPageTabX[4][4] =
{
	{ 273 }, { 169, 273 }, { 169, 221, 273 }, { 116, 169, 221, 273 },
};
static int sgn100faf94 = 4;
struct INVHIRESTAT
{
	int nLeft;
	int nRight;
	int nY;
	int nStat;
};
static INVHIRESTAT sgatInvHireStats[12] =
{
	{ 0, 120, 254, 13 },
	{ 0, 175, 254, 12 },
	{ 0, 305, 254, 30 },
	{ 0, 154, 282, 0 },
	{ 0, 154, 306, 2 },
	{ 0, 154, 330, 21 },
	{ 0, 154, 354, 31 },
	{ 0, 309, 282, 39 },
	{ 0, 309, 306, 43 },
	{ 0, 309, 330, 41 },
	{ 0, 309, 354, 45 },
	{ 210, 305, 215, 6 },
};
static int sgnInvUnused6fbb3b88 = -1;
static INVRECTTXT sgtInvTrophyFrame;
static INVRECTTXT sgtNpcBox;
static INVGRIDTXT sgtInvHirelingSlotsInfo;
static INVGRIDTXT sgtPlayerCells;
static INVGRIDTXT sgtInvBankGrid;
static INVRECTTXT sgtInvGuildBoundsTxt;
static INVRECTTXT sgtInvBigBankRect;
static INVGRIDTXT sgtBigBankSlots;
static BYTE sgabInvDrawColors[5];
static INVRECTTXT sgtHireRect;
static DWORD sgdwInv1013d9f8;
static INVRECTTXT sgtBankFrameInfo;
static INVPAGETAB sgatInvTabs[4];
static INVGRIDTXT sgtInvTrade1Grid;
static INVRECTTXT sgtTradeLeftBounds;
static INVGRIDTXT sgtTrophyLayout;
static INVGRIDTXT sgtTrade2Cells;
static INVRECTTXT sgtInvCubeRectTxt;
static ButtonWrapper *sgpInvGuildPostsAcceptButton;
static INVRECTTXT sgtTradeHisRect;
static DWORD sgdwInv1013dae0;
static EditBoxWrapper *sgpInvGuildPostEdit;
static ListBoxWrapper *sgpInvGuildPostsListBoxWrapper;
static INVGRIDTXT sgtGuildGridInfo;
static int sgnInvPointX;
static HCELFILE sghInv6fbf69fc;
static int sgnInv1013db10;
static INVGRIDTXT sgtStoreSlotsInfo;
static INVGRIDTXT sgtHoradricCubeGridTxt;
static DIALOG *sgpInvGuildWindow;
static INVRECTTXT sgtInvPlayerBox;
static BOOL sgfInvRowsCopied = 0;
static BOOL sgfInvNpcRowsCopied = 0;
static DWORD sgdwInvPlace = 0;
static DWORD sgdwInv1013db6c = 0;
static DWORD sgdwInv1013db70 = 0;
static int sgInventoryMode = 0;
static UNIT *sghSelItem = 0;
static UNIT *sghInv1013db7c = 0;
static DWORD sgdwInvUnused6fbf8a70 = 0;
static DWORD sgdwInvUnused6fbf8a74 = 0;
static BYTE sgbInvPage = 0;
static DWORD sgdwInv1013db8c = 0;
static BYTE sgbNPCMaxPages = 0;
static DWORD sgdwInv1013db94 = 0;
static DWORD sgdwInv1013db98 = 0;
static DWORD sgdwInv1013db9c = 0;
static DWORD sgdwInv1013dba0 = 0;
static HCELFILE sghInv1013dba4 = 0;
static DWORD sgdwInvBodyLoc = 0;
static HCELFILE sghInv1013dbac = 0;
static HCELFILE sghInv1013dbb0 = 0;
static HCELFILE sghInv1013dbb4 = 0;
static HCELFILE sghInv1013dbb8 = 0;
static HCELFILE sghInv1013dbbc = 0;
static HCELFILE sghInv1013dbc0 = 0;
static HCELFILE sghInvGoldButton = 0;
static HCELFILE sghInv6fbf8ab8 = 0;
static HCELFILE sghInvBankTabs = 0;
static int sgnInv1013dbc8 = 0;
static DWORD sgdwInv1013dbcc = 0;
static DWORD sgdwInv6fbf8ac8 = 0;
static int sgnInvWeaponTab = 0;
static INVBODYLOCTXT sgatInvBodyLocs[11] = { 0 };
static INVBODYLOCTXT sgatInvHireBodyLocs[11] = { 0 };
static int sgnInvRowsResolution = 0;
static DWORD sgdwInv1013dcac = 0;
static DWORD sgdwInv1013dcb0 = 0;
static DWORD sgdwInv1013dcb4 = 0;
static DWORD sgdwInv1013dcb8 = 0;
static DWORD sgdwInv1013dcbc = 0;
static DWORD sgdwInv1013dcc0 = 0;
static DWORD sgdwInvTradeHold = 0;
static DWORD sgdwInv1013dcc4 = 0;
static DWORD sgdwInv1013dcc8 = 0;
static DWORD sgdwInv1013dccc = 0;
static DWORD sgdwInv1013dcd0 = 0;
static DWORD sgdwInv1013dcd4 = 0;
static DWORD sgdwInv1013dcd8 = 0;
static DWORD sgdwInv1013dcdc = 0;
static DWORD sgdwInv1013dce0 = 0;
static DWORD sgdwInv1013dce4 = 0;
static DWORD sgdwInv1013dce8 = 0;
static DWORD sgdwInv1013dcec = 0;
static DWORD sgdwInv1013dcf0 = 0;
static DWORD sgdwInv1013dcf4 = 0;
static DWORD sgdwInv1013dcf8 = 0;
static DWORD sgdwInvUnused6fbf8ce4 = 0;
static HCELFILE sgahInvPics[7] = { 0 };
static HCELFILE sghInvWeaponTab = 0;
static HCELFILE sghInvNpcInv = 0;
static HCELFILE sghInv6fbf8d0c = 0;
static DWORD sgdwInv1013dd1c = 0;
static DWORD sgdwInv1013dd20 = 0;
static DWORD sgdwInvUnused6fbf8d18 = 0;
static DWORD sgdwInvUnused6fbf8d1c = 0;
static DWORD sgdwInv1013dd28 = 0;
static DWORD sgdwInv1013dd2c = 0;
static DWORD sgdwInv6fbf8d28 = 0;
static DWORD sgdwInvRecipeColor = 0;

void __fastcall UIInvCutTextAfterTag(WORD *pwszText, const WORD *pwszTag);
const WORD *__fastcall UIInvGetTextAfterEndTag(const WORD *pwszText);
void __fastcall UIInvReplaceTextArgument(WORD *pwszText, int nIndex, const WORD *pwszArg);
BOOL __fastcall UIInvTestPointInPanel(int nX, int nY);
static void __fastcall UIInvCopyInventoryRows(void);
static void __fastcall UIInvDrawGridItems(UNIT *ptUnit);
static void __fastcall UIInvDrawSockets(UNIT *ptItem, INVGRIDTXT *ptGrid, int nX, int nY);
static void __fastcall UIInvDrawGridBoxes(INVGRIDTXT *ptGrid, int dwX, int dwY, BYTE bWidth, BYTE bHeight, int nColor);
static void __fastcall UIInvWriteQuantityName(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteDurability(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteSocketed(UNIT *hItem, Unicode *pwszText);
static void __fastcall UIInvWriteRequiredLevel(Unicode *pwszText, int nValue);
static void __fastcall UIInvWriteRequiredStrength(Unicode *pwszText, ITEMSTXT *ptItemStats, int nBonus);
static void __fastcall UIInvWriteRequiredDexterity(Unicode *pwszText, ITEMSTXT *ptItemStats, int nBonus);
static void __fastcall UIInvWriteDamage(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteBlockChance(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteSmiteDamage(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteDefense(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteQuantity(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats);
static WORD *__fastcall UIInvWriteAttackSpeed(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteSpellLine(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteNamePrice(const WORD *pwszName, WORD *pwszText);
static void __fastcall UIInvWriteGemEffect(Unicode *pwszText);
static void __fastcall UIInvDrawBookDesc(void);
static void __fastcall UIInvDrawItemDesc(UNIT *ptUnit);
static void __fastcall UIInvDrawTransmuteDesc(void);
static void __fastcall UIInvDrawDesc(UNIT *ptUnit, BOOL fHireling); static void __fastcall UIInvClearTab(int nTab);
void __fastcall UIModsWriteItemStatLines(UNIT *ptItem, WORD *pwszOut, DWORD dwMax, BOOL fArg8, const WORD *pwszInsert);
void __fastcall UIModsWriteSetItemLines(UNIT *ptUnit, UNIT *ptItem, WORD *pwszText, int nMax);
UNIT *__fastcall UINPCMenuGetActive(void);
BOOL __fastcall UINPCMenuStartTransaction(UNIT *ptPlayer, UNIT *hItem, BOOL fOwn, int nX, int nY, DWORD dwKeyFlags, DWORD dwFromGrid, DWORD dwRepairAll);
extern int gnUiPanelX;
extern int gnUiPanelY;
BOOL __fastcall UIInvThrottleAction(void);
BOOL __fastcall UIInvTestNotTradeScreen(void);
void __fastcall UIInvSwapWeapons(void);
void __fastcall UIClearGuildBoxSlots(void);
void __stdcall UIInvOnLButtonDown(_PARAMS *ptMsg);
static void __fastcall UIInvCalcItemBox(UNIT *hItem, DWORD dwX, DWORD dwY, INVGRIDTXT *ptGrid, int *pnX, int *pnY);
static BOOL __fastcall UIInvClickGridBox(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY, DWORD dwKeyFlags, INVGRIDTXT *ptGrid, BYTE bPage);
void __stdcall UIInvOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvOnMouseMove(_PARAMS *ptMsg);
static void __fastcall UIInvSelectGridPlace(UNIT *ptPlayer, DWORD dwInventory, UNIT *hItem, DWORD dwX, DWORD dwY, INVGRIDTXT *ptGrid, BYTE bPage);
void __stdcall UIInvOnRButtonDown(_PARAMS *ptMsg);
static BOOL __fastcall UIInvUseItemAt(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY, BYTE bPage);
static void __fastcall UIInvSelectNPCTradePage(BYTE bPage);
void __stdcall UIInvNPCTradeOnRButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnRButton(_PARAMS *ptMsg);
void __stdcall UIInvOnEnterKey(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnBeltKey(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvTradeAnswerMessage(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvBankOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvBankOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvBankOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvBankNothing(_PARAMS *ptMsg);
void __stdcall UIInvBankOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvOnBeltKey(_PARAMS *ptMsg);
void __stdcall UIInvCubeOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvCubeOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvCubeOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvCubeAnswerMessage(_PARAMS *ptMsg);
void __stdcall UIInvCubeOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnChar(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnBeltKey(_PARAMS *ptMsg);
void __stdcall UIInvTrophyCaseOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvTrophyCaseOnLButtonUp(_PARAMS *ptMsg);
#define PLAYERCLASS_AMAZON	0
#define ITEMTYPE_GEM		20
#define ITEMTYPE_BOOK		18
#define ITEMTYPE_SOCKETFILLER_TYPE	53
#define ITEMSIsA(hItem, nType)	D2CommonITEMSIsA(hItem, nType)
#define BUYSELL_VERIFY		5
#define BUYSELL_WAITING_FOR_RESULTS	6
#define BUYSELL_DISPLAYING_RESULTS	7
#define MAX_INV_PAGES		5
#define ITEMSGetType(hItem)	ITEMSGetTypeRaw((DWORD)(hItem))
#define INV_CODE_BOX		544763746
#define INV_CODE_EAR		544366949
#define INV_TYPE_16		22

void __fastcall UIInvCutTextAfterTag(WORD *pwszText, const WORD *pwszTag)
{
	WORD wszOpen[3];
	const WORD *pwszFrom;
	int nLength;

	wszOpen[0] = '[';
	wszOpen[1] = 0;
	Unicode wszPart[100];
	pwszFrom = Unicode::strstr(pwszText, pwszTag);
	if (!pwszFrom)
		return;
	pwszFrom += 4;
	nLength = Unicode::strlen(pwszFrom);
	nLength -= Unicode::strlen(Unicode::strstr(pwszFrom, wszOpen));
	Unicode::strncpy(wszPart, pwszFrom, nLength);
	Unicode::strcpy(pwszText, wszPart);
}

const WORD * __fastcall UIInvGetTextAfterEndTag(const WORD *pwszText)
{
	int n;

	n = Unicode::strlen(pwszText);
	while (n > 0 && pwszText[n] != ']')
		n--;
	if (pwszText[n] == ']' && n >= 3 && pwszText[n - 3] == '[')
		return &pwszText[n + 1];
	return pwszText;
}

void __fastcall UIInvReplaceTextArgument(WORD *pwszText, int nIndex, const WORD *pwszArg)
{
	DWORD dwDigit;
	int nLen;
	int i;

	Unicode wszOut[400];
	dwDigit = (DWORD)(nIndex + '0');
	nLen = Unicode::strlen(pwszText);
	for (i = 0; i < nLen - 1; i++)
	{
		if (pwszText[i] == '%' && (DWORD)pwszText[i + 1] == dwDigit)
		{
			Unicode::strcat(wszOut, pwszArg);
			if (((WORD *)wszOut)[Unicode::strlen(wszOut) - 1] == ' ' && pwszText[i + 2] == ' ')
				Unicode::strcat(wszOut, &pwszText[i + 3]);
			else
				Unicode::strcat(wszOut, &pwszText[i + 2]);
			Unicode::strcpy(pwszText, wszOut);
			return;
		}
		((WORD *)wszOut)[i] = pwszText[i];
	}
}

void __cdecl UIInvFormatText(WORD *pwszDest, const WORD *pwszFormat, ...)
{
	const WORD *pwszColon;
	const WORD *pwszFrom;
	const WORD *pwszFound;
	WORD *pwszGender;
	va_list ap;
	int nArgs;
	int nGender;
	int nNoun;
	int k;

	if (!pwszFormat)
		return;
	Unicode awszArgs[10][200];

	nArgs = 0;
	va_start(ap, pwszFormat);
	for (pwszFrom = va_arg(ap, const WORD *); pwszFrom; pwszFrom = va_arg(ap, const WORD *))
		Unicode::strcpy((WORD *)awszArgs[nArgs++], pwszFrom);
	va_end(ap);
	pwszColon = (const WORD *)Unicode::strchr((const Unicode *)pwszFormat, Unicode(':'));
	if (pwszColon)
	{
		Unicode wszMs[5] = { '[', 'm', 's', ']', 0 };

		nGender = -1;
		pwszFound = (const WORD *)Unicode::strchr((const Unicode *)pwszFormat, Unicode('a'));
		if (pwszFound && pwszFound < pwszColon)
			nGender = pwszFound[1] - '0';
		nNoun = -1;
		pwszFound = (const WORD *)Unicode::strchr((const Unicode *)pwszFormat, Unicode('n'));
		if (pwszFound && pwszFound < pwszColon)
			nNoun = pwszFound[1] - '0';
		if (nGender != -1)
		{
			if (nNoun != -1)
			{
				Unicode wszTag[5];

				if (awszArgs[nNoun][0].wChar == '[')
				{
					Unicode::strncpy((WORD *)wszTag, (const WORD *)awszArgs[nNoun], 4);
					Unicode::strcpy((WORD *)awszArgs[nNoun], (const WORD *)&awszArgs[nNoun][4]);
				}
				else
					Unicode::strcpy((WORD *)wszTag, wszMs);
				pwszGender = (WORD *)awszArgs[nGender];
				if (pwszGender[0] == '[')
					UIInvCutTextAfterTag(pwszGender, (const WORD *)wszTag);
			}
			else
				UIInvCutTextAfterTag((WORD *)awszArgs[nGender], (const WORD *)wszMs);
		}
		else if (nNoun != -1)
			Unicode::strcpy((WORD *)awszArgs[nNoun], (const WORD *)&awszArgs[nNoun][4]);
		Unicode::strcpy(pwszDest, pwszColon + 1);
	}
	else
		Unicode::strcpy(pwszDest, pwszFormat);
	for (k = 0; k < nArgs; k++)
		UIInvReplaceTextArgument(pwszDest, k, (const WORD *)awszArgs[k]);
}

void __fastcall UIInvInitColors(void)
{
	sgabInvDrawColors[0] = (BYTE)D2WinPaletteGetColor(128, 0, 0);
	sgabInvDrawColors[1] = (BYTE)D2WinPaletteGetColor(0, 128, 0);
	sgabInvDrawColors[2] = (BYTE)D2WinPaletteGetColor(0, 0, 128);
	sgabInvDrawColors[3] = (BYTE)D2WinPaletteGetColor(128, 128, 0);
	sgabInvDrawColors[4] = (BYTE)D2WinPaletteGetColor(128, 64, 64);
}

BOOL __fastcall UIInvTestPointInPanel(int nX, int nY)
{
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
		return TRUE;
	return FALSE;
}

static inline const WORD *UIInvClassName(DWORD nClass)
{
#line 1659
	D2ASSERT(nClass >= PLAYERCLASS_AMAZON && nClass < NUM_PLAYERCLASS);
	switch (nClass)
	{
	case 0:
		return (const WORD *)D2LangStrGetStringByIndex(4011);
	case 1:
		return (const WORD *)D2LangStrGetStringByIndex(4010);
	case 2:
		return (const WORD *)D2LangStrGetStringByIndex(4009);
	case 3:
		return (const WORD *)D2LangStrGetStringByIndex(4008);
	case 4:
		return (const WORD *)D2LangStrGetStringByIndex(4007);
	case 5:
		return (const WORD *)D2LangStrGetStringByIndex(10096);
	case 6:
		return (const WORD *)D2LangStrGetStringByIndex(10097);
	}
	return NULL;
}

struct RUNESTXT
{
	char szName[64];
	char szRuneName[64];
};

static __inline void UIInvPersonalizeName(UNIT *ptItem, WORD *pwszName)
{
#line 1738
	if (ITEMSDataTestFlagsDebug(ptItem, 16777216))
	{
		int nQuality = D2CommonITEMSDataGetModType(ptItem);

		if (nQuality < 5 || nQuality > 7)
		{
			Unicode wszOwner[512];
			Unicode wszOut[512];
			Unicode wszUnused[32];

			Unicode::win2Unicode(wszOwner, (const char *)ITEMSGetNameBuffer(ptItem), 32);
			Unicode::Personalize(wszOut, wszOwner, (Unicode *)pwszName, 512, (ELANGUAGE)StrGetUseLanguage());
			D2LangUnicodestrcpy(pwszName, wszOut);
			UIPrependColorCode(pwszName, 8);
		}
	}
}

static __inline BOOL UIInvPersonalizeText(UNIT *ptItem, Unicode *pwszDest, const Unicode *pwszText)
{
#line 1775
	if (!ITEMSDataTestFlagsDebug(ptItem, 16777216))
		return FALSE;
	Unicode wszOwner[512];
	Unicode wszUnused[512];
	Unicode wszUnused2[32];

	Unicode::win2Unicode(wszOwner, (const char *)ITEMSGetNameBuffer(ptItem), 32);
	Unicode::Personalize(pwszDest, wszOwner, pwszText, 512, (ELANGUAGE)StrGetUseLanguage());
	return TRUE;
}

void __fastcall UIInvWriteItemName(UNIT *ptItem, WORD *pwszName, int MaxLen)
{
	ITEMSTXT *ptItemStats;
	RUNESTXT *ptRuneWord;
	LOWQUALITYITEMSTXT *pPrefix;
	MONSTATS *ptMonStats;
	RAREAFFIXTXT *ptRarePrefix;
	RAREAFFIXTXT *ptRareSuffix;
	MAGICAFFIXTXT *ptMagicPrefix;
	MAGICAFFIXTXT *ptMagicSuffix;
	UNIQUEITEMSTXT *ptUnique;
	SETITEMSTXT *ptSet;
	SETITEMINFO *ptSetInfo;
	const WORD *pwszF9b;
	const WORD *pwszF9e;
	const WORD *pwszArg;
	DWORD dwItem80;
	DWORD i;
	int nType;
	int Len;
	DWORD dwClassId;

	if (!ptItem)
		return;
	Unicode wszFirst[512];
	Unicode wszSecond[512];
	Unicode wszBuilt[512];
	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	Len = 0;
	dwClassId = ptItem->dwClassId;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(dwClassId);
#line 1815
	D2ASSERT(ptItemStats);
	nType = (int)D2CommonITEMSGetType(ptItem);
	ptRuneWord = (RUNESTXT *)ITEMSGetRuneWord((DWORD)ptItem);
	if (ptRuneWord)
	{
		pwszArg = (const WORD *)StrGetStringByKey(ptRuneWord->szName);
		if (pwszArg)
			D2LangUnicodestrcpy(pwszName, pwszArg);
		else
		{
			Unicode::toUnicode(wszFirst, ptRuneWord->szRuneName, 511);
			D2LangUnicodestrcpy(pwszName, wszFirst);
		}
		UIPrependColorCode(pwszName, 4);
	}
#line 1837
	else if (ITEMSDataTestFlagsDebug(ptItem, 16))
	{
		switch (D2CommonITEMSDataGetModType(ptItem))
		{
		case 1:
			pPrefix = (LOWQUALITYITEMSTXT *)ItemTblsGetLowQualityItem(D2CommonITEMSDataGetUniqueOrSetRow(ptItem));
#line 1845
			D2ASSERT(pPrefix);
			UIInvFormatText(pwszName, (const WORD *)D2LangStrGetStringByIndex(1712), (const WORD *)D2LangStrGetStringByIndex(pPrefix->wNameString), ptItemStats->wszName, NULL);
			break;
		case 2:
			if (nType == 18 || nType == 22)
			{
				switch (ITEMSDataGetMagicSuffixAt(ptItem, 0))
				{
				case 0:
					if (nType == 18)
						pwszArg = (const WORD *)D2LangStrGetStringByIndex(2199);
					else
						pwszArg = (const WORD *)D2LangStrGetStringByIndex(2200);
					D2LangUnicodestrcpy(pwszName, pwszArg);
					break;
				case 1:
					if (nType == 18)
						pwszArg = (const WORD *)D2LangStrGetStringByIndex(2201);
					else
						pwszArg = (const WORD *)D2LangStrGetStringByIndex(2202);
					D2LangUnicodestrcpy(pwszName, pwszArg);
					break;
				}
			}
			else if (nType == 40)
			{
				ptMonStats = (MONSTATS *)MonsterTblsGetStats(D2CommonITEMSDataGetUniqueOrSetRow(ptItem));
				UIInvFormatText(pwszName, (const WORD *)D2LangStrGetStringByIndex(1716), ptMonStats->awName, ptItemStats->wszName, NULL);
			}
			else if (nType == 7)
			{
				char szText[18] = {0};
				Unicode wszOwner[256];
				Unicode wszLevel[3];

				SStrPrintf(szText, 3, "%d", ITEMSDataGetEarLevel(ptItem));
				Unicode::win2Unicode(wszLevel, szText, 3);
				Unicode wszUnused[256];
				char szName[18];

				strcpy(szName, (const char *)ITEMSGetNameBuffer(ptItem));
				Unicode::win2Unicode(wszOwner, szName, 256);
#line 1988
				if (ITEMSDataTestFlagsDebug(ptItem, 32768))
				{
					D2LangUnicodestrcpy(pwszName, (const WORD *)D2LangStrGetStringByIndex(5126));
					D2LangUnicodestrcat(pwszName, pwszF9e);
					D2LangUnicodestrcat(pwszName, (const WORD *)D2LangStrGetStringByIndex(4141));
					D2LangUnicodestrcat(pwszName, pwszF9b);
					D2LangUnicodestrcat(pwszName, wszLevel);
				}
				else
				{
					D2LangUnicodestrcpy(pwszName, (const WORD *)D2LangStrGetStringByIndex(4141));
					D2LangUnicodestrcat(pwszName, pwszF9b);
					D2LangUnicodestrcat(pwszName, wszLevel);
				}

				D2LangUnicodestrcat(pwszName, pwszF9e);
				D2LangUnicodestrcat(pwszName, UIInvClassName(D2CommonITEMSDataGetUniqueOrSetRow(ptItem)));
				D2LangUnicodestrcat(pwszName, pwszF9e);
				Unicode wszText[100] = {0};
				Unicode::Personalize(wszText, wszOwner, (const Unicode *)ptItemStats->wszName, 100, (ELANGUAGE)StrGetUseLanguage());
				D2LangUnicodestrcat(pwszName, wszText);
			}
			else
			{
				dwItem80 = ptItem->ptInventory;
#line 2017
				if (ITEMSDataTestFlagsDebug(ptItem, 2048) && dwItem80 && INVENTORYGetCategoryListCount(dwItem80))
				{
					UIInvFormatText(pwszName, (const WORD *)D2LangStrGetStringByIndex(1715), (const WORD *)D2LangStrGetStringByIndex(1728), ptItemStats->wszName, NULL);
				}
				else
					D2LangUnicodestrcpy(pwszName, UIInvGetTextAfterEndTag(ptItemStats->wszName));
			}
			break;
		case 3:
			UIInvFormatText(pwszName, (const WORD *)D2LangStrGetStringByIndex(1711), (const WORD *)D2LangStrGetStringByIndex(1727), ptItemStats->wszName, NULL);
			break;
		case 6:
		case 8:
			{
			int nAffix = ITEMSDataGetRarePrefix(ptItem);
			ptRarePrefix = (RAREAFFIXTXT *)ItemTblsGetRareAffix(nAffix);
			nAffix = ITEMSDataGetRareSuffix(ptItem);
			ptRareSuffix = (RAREAFFIXTXT *)ItemTblsGetRareAffix(nAffix);
			if (ptRarePrefix)
			{
				if (ptRarePrefix->wNameString)
				{
					Len = Unicode::strlen((const WORD *)D2LangStrGetStringByIndex(ptRarePrefix->wNameString));
					D2LangUnicodestrcpy(wszFirst, (const WORD *)D2LangStrGetStringByIndex(ptRarePrefix->wNameString));
				}
				else
				{
					char szAffix[512];

					strcpy(szAffix, "(");
					strcat(szAffix, ptRarePrefix->name);
					strcat(szAffix, ")");
					Len = strlen(szAffix);
					Unicode::toUnicode(wszFirst, szAffix, 512);
				}
			}
			else
				wszFirst[0] = 0;
			if (ptRareSuffix)
			{
				if (ptRareSuffix->wNameString)
				{
					Len += Unicode::strlen((const WORD *)D2LangStrGetStringByIndex(ptRareSuffix->wNameString));
					if (ptRarePrefix)
						D2LangUnicodestrcat(wszSecond, (const WORD *)D2LangStrGetStringByIndex(ptRareSuffix->wNameString));
					else
						D2LangUnicodestrcpy(wszSecond, (const WORD *)D2LangStrGetStringByIndex(ptRareSuffix->wNameString));
				}
				else
				{
					Unicode wszSuffix[512];
					char szAffix[512];

					strcpy(szAffix, "(");
					strcat(szAffix, ptRareSuffix->name);
					strcat(szAffix, ")");
					Unicode::toUnicode(wszSuffix, szAffix, 512);
					Len += Unicode::strlen(wszSuffix);
					if (ptRarePrefix)
						D2LangUnicodestrcat(wszSecond, wszSuffix);
					else
						D2LangUnicodestrcpy(wszSecond, wszSuffix);
				}
			}
			else
				wszSecond[0] = 0;
			Len += Unicode::strlen(ptItemStats->wszName) + 3;
#line 2154
			D2ASSERT(Len < MaxLen); D2ASSERT(Len < MaxLen);
			D2LangUnicodestrcpy(wszBuilt, UIInvGetTextAfterEndTag(ptItemStats->wszName));
			D2LangUnicodestrcat(wszBuilt, pwszF9e);
			Unicode wszText[200] = {0};
			UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1718), wszFirst, wszSecond, NULL);
			Unicode wszOwned[512];
			if (UIInvPersonalizeText(ptItem, wszOwned, wszText))
				D2LangUnicodestrcat(wszBuilt, wszOwned);
			else
				D2LangUnicodestrcat(wszBuilt, wszText);
			D2LangUnicodestrcat(pwszName, wszBuilt);
			}
			break;
		case 7:
			ptUnique = (UNIQUEITEMSTXT *)ItemTblsGetUniqueItem(D2CommonITEMSDataGetUniqueOrSetRow(ptItem));
			if (!ptUnique)
			{
				D2LangUnicodestrcpy(pwszName, UIInvGetTextAfterEndTag(ptItemStats->wszName));
				break;
			}
			if (!ptItemStats->SkipName)
			{
				D2LangUnicodestrcpy(pwszName, UIInvGetTextAfterEndTag(ptItemStats->wszName));
				if (ptUnique->code != ptItemStats->code)
					break;
				D2LangUnicodestrcat(pwszName, pwszF9e);
			}
			if (ptUnique->code == ptItemStats->code)
			{
				Unicode wszOwned[512];

				if (UIInvPersonalizeText(ptItem, wszOwned, (const Unicode *)UIInvGetTextAfterEndTag((const WORD *)D2LangStrGetStringByIndex(ptUnique->wNameString))))
					D2LangUnicodestrcat(pwszName, wszOwned);
				else
					D2LangUnicodestrcat(pwszName, UIInvGetTextAfterEndTag((const WORD *)D2LangStrGetStringByIndex(ptUnique->wNameString)));
			}
			break;
		case 5:
			{
			ptSet = (SETITEMSTXT *)ItemTblsGetSetItem(D2CommonITEMSDataGetUniqueOrSetRow(ptItem));
#line 2226
			D2ASSERT(ptSet);
			for (i = 0; i < 6; i++)
			{
				ptSetInfo = &ptSet->items[i];
#line 2231
				D2ASSERT(ptSetInfo);
				if (ptItemStats->code == ptSetInfo->item)
					break;
			}
			D2LangUnicodestrcpy(pwszName, UIInvGetTextAfterEndTag(ptItemStats->wszName));
			D2LangUnicodestrcat(pwszName, pwszF9e);
			if (!ptSetInfo->wItemSuffixString)
				break;
			Unicode wszOwned[512];
			Unicode wszSetName[512];

			D2LangUnicodestrcpy(wszSetName, (const WORD *)D2LangStrGetStringByIndex(ptSetInfo->wItemSuffixString));
			if (UIInvPersonalizeText(ptItem, wszOwned, wszSetName))
				D2LangUnicodestrcat(pwszName, wszOwned);
			else
			{
				Unicode wszText[100] = {0};

				UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(10088), wszSetName, NULL);
				D2LangUnicodestrcat(pwszName, wszText);
			}
			}
			break;
		case 4:
			ptMagicPrefix = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicPrefixAt(ptItem, 0));
			ptMagicSuffix = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(ITEMSDataGetMagicSuffixAt(ptItem, 0));
			if (ptMagicPrefix)
			{
				if (ptMagicPrefix->wNameString)
				{
					Len = Unicode::strlen((const WORD *)D2LangStrGetStringByIndex(ptMagicPrefix->wNameString));
					D2LangUnicodestrcpy(wszFirst, (const WORD *)D2LangStrGetStringByIndex(ptMagicPrefix->wNameString));
				}
				else
				{
					char szAffix[512];

					strcpy(szAffix, "(");
					strcat(szAffix, ptMagicPrefix->name);
					strcat(szAffix, ")");
					Len = strlen(szAffix);
					Unicode::toUnicode(wszFirst, szAffix, 512);
				}
			}
			else
				wszFirst[0] = 0;
			if (ptMagicSuffix)
			{
				if (ptMagicSuffix->wNameString)
				{
					Len += Unicode::strlen((const WORD *)D2LangStrGetStringByIndex(ptMagicSuffix->wNameString));
					D2LangUnicodestrcat(wszSecond, (const WORD *)D2LangStrGetStringByIndex(ptMagicSuffix->wNameString));
				}
				else
				{
					Unicode wszSuffix[512];
					char szAffix[512];

					strcpy(szAffix, "(");
					strcat(szAffix, ptMagicSuffix->name);
					strcat(szAffix, ")");
					Len += strlen(szAffix);
					Unicode::toUnicode(wszSuffix, szAffix, 512);
					D2LangUnicodestrcat(wszSecond, wszSuffix);
				}
			}
			else
				wszSecond[0] = 0;
			Len += Unicode::strlen(ptItemStats->wszName) + 3;

#line 2317
			D2ASSERT(Len < MaxLen); D2ASSERT(Len < MaxLen);
			UIInvFormatText(pwszName, (const WORD *)D2LangStrGetStringByIndex(1714), wszFirst, ptItemStats->wszName, wszSecond, NULL);
			break;
		default:
#line 2326
			D2ASSERT(0);
			break;
		}
	}
	else
		D2LangUnicodestrcpy(pwszName, UIInvGetTextAfterEndTag(ptItemStats->wszName));
	UIInvPersonalizeName(ptItem, pwszName);
	UIIdentity((DWORD)pwszName);
	if (ptItemStats->quest && ptItemStats->code != 543647084)
		UIPrependColorCode(pwszName, 4);
}

void __fastcall UIInvLoadPictures(void)
{
	sgahInvPics[0] = UILoadCel("Panel\\inv_armor");
	sgahInvPics[1] = UILoadCel("Panel\\inv_belt");
	sgahInvPics[2] = UILoadCel("Panel\\inv_boots");
	sgahInvPics[3] = UILoadCel("Panel\\inv_helm_glove");
	sgahInvPics[4] = UILoadCel("Panel\\inv_ring_amulet");
	sgahInvPics[5] = UILoadCel("Panel\\inv_weapons");
	sgahInvPics[6] = UILoadCel("Panel\\tradebtn");
	sghInvGoldButton = UILoadCel("Panel\\goldcoinbtn");
	if (FogIsExpansion() && GameIsExpansion())
	{
		sghInvWeaponTab = UILoadCel("Panel\\invchar6Tab");
		sgnInvWeaponTab = 0;
		sghInvNpcInv = UILoadCel("Panel\\NPCInv");
	}
	else
	{
		sghInvWeaponTab = NULL;
		sgnInvWeaponTab = 0;
		sghInvNpcInv = NULL;
	}
}

void __fastcall UIInvUnloadPictures(void)
{
	if (sghInv1013dba4)
	{
		ArchiveFreeCel(sghInv1013dba4);
		sghInv1013dba4 = NULL;
	}
	if (sgahInvPics[0])
	{
		ArchiveFreeCel(sgahInvPics[0]);
		sgahInvPics[0] = NULL;
	}
	if (sgahInvPics[1])
	{
		ArchiveFreeCel(sgahInvPics[1]);
		sgahInvPics[1] = NULL;
	}
	if (sgahInvPics[2])
	{
		ArchiveFreeCel(sgahInvPics[2]);
		sgahInvPics[2] = NULL;
	}
	if (sgahInvPics[3])
	{
		ArchiveFreeCel(sgahInvPics[3]);
		sgahInvPics[3] = NULL;
	}
	if (sgahInvPics[4])
	{
		ArchiveFreeCel(sgahInvPics[4]);
		sgahInvPics[4] = NULL;
	}
	if (sgahInvPics[5])
	{
		ArchiveFreeCel(sgahInvPics[5]);
		sgahInvPics[5] = NULL;
	}
	if (sgahInvPics[6])
	{
		ArchiveFreeCel(sgahInvPics[6]);
		sgahInvPics[6] = NULL;
	}
	if (sghInvGoldButton)
	{
		ArchiveFreeCel(sghInvGoldButton);
		sghInvGoldButton = NULL;
	}
	if (FogIsExpansion() && GameIsExpansion() && sghInvWeaponTab)
	{
		ArchiveFreeCel(sghInvWeaponTab);
		sghInvWeaponTab = NULL;
	}
	if (sghInvNpcInv)
	{
		ArchiveFreeCel(sghInvNpcInv);
		sghInvNpcInv = NULL;
	}
	if (sghInv6fbf8d0c)
	{
		ArchiveFreeCel(sghInv6fbf8d0c);
		sghInv6fbf8d0c = NULL;
	}
	sgahInvPics[0] = NULL;
	sgahInvPics[1] = NULL;
	sgahInvPics[2] = NULL;
	sgahInvPics[3] = NULL;
	sgahInvPics[4] = NULL;
	sgahInvPics[5] = NULL;
	sgahInvPics[6] = NULL;
	sghInvGoldButton = NULL;
}

static inline DWORD UIInvGetClassId(UNIT *hItem)
{
	return hItem->dwClassId;
}

static void __fastcall UIInvDrawTransmuteDesc(void)
{
	const Unicode *pwszF9e;
	ITEMSTXT *ptOldItemStats;
	ITEMSTXT *ptNewItemStats;
	DWORD dwIndex;
	int nWidth;
	int nHeight;

	Unicode wszText[1024];
	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	if (!ITEMSTestTypeTransmogrify(sghSelItem))
		return;
	ptOldItemStats = (ITEMSTXT *)ItemTblsGetItemStats(sghSelItem->dwClassId);
#line 3780
	D2ASSERT(ptOldItemStats);
	dwIndex = 0;
	ptNewItemStats = (ITEMSTXT *)ItemTblsFindItemByCode(ptOldItemStats->TMogType, &dwIndex);
	D2ASSERT(ptNewItemStats);
	Unicode::strcpy(wszText, (const Unicode *)D2LangStrGetStringByIndex(5387));
	Unicode::strcpy(wszText, (const Unicode *)ptNewItemStats->wszName);
	Unicode::strcat(wszText, pwszF9e);
	Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(5387));
	Unicode::strcat(wszText, pwszF9e);
	Unicode wszName[128];
	UIInvWriteItemName(sghSelItem, (WORD *)wszName, 256);
	UIIdentity((DWORD)wszName);
	Unicode::strcat(wszText, wszName);
	Unicode wszLines[1024] = { 0 };
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvWriteNamePrice((const WORD *)wszText, (WORD *)wszLines);
	else
		Unicode::strcpy(wszLines, wszText);
	UIIdentity((DWORD)wszLines);
	D2WinFontGetTextSize((WORD *)wszLines, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText((WORD *)wszLines, sgnInvTextX, sgnInvTextY, 0, 0);
	else
		D2WinFontSetHoverText((WORD *)wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, 0, 0);
}

static __inline void UIInvWriteRunes(DWORD dwInventory, Unicode *pwszText)
{
	Unicode wszRune[6];
	BOOL fFound = FALSE;
	const Unicode *pwszF9e;
	DWORD dwNode;
	UNIT *ptRune;
	GEMSTXT *ptGem;
	int nGem;

	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	for (dwNode = (DWORD)INVENTORYGetCategoryListHead(dwInventory); dwNode; dwNode = D2CommonINVENTORYNodeGetNext(dwNode))
	{
		ptRune = (UNIT *)D2CommonINVENTORYNodeGetKeyA(dwNode);
		if (!ptRune)
			break;
		if (!ITEMSIsA(ptRune, 74))
			continue;
		nGem = ((ITEMSTXT *)ItemTblsGetItemStats(ptRune->dwClassId))->gemoffset;
		if (nGem <= 0)
			continue;
		ptGem = (GEMSTXT *)ItemTblsGetGem(nGem);
		if (!ptGem)
			continue;
		if (!fFound)
		{
			fFound = TRUE;
			Unicode::strcat(pwszText, (const Unicode *)D2LangStrGetStringByIndex(20506));
		}
		Unicode::toUnicode(wszRune, ptGem->letter, 5);
		Unicode::strcat(pwszText, wszRune);
	}
	if (fFound)
	{
		Unicode::toUnicode(wszRune, "'", 5);
		Unicode::strcat(pwszText, wszRune);
		Unicode::strcat(pwszText, pwszF9e);
	}
}

static __inline void UIInvWriteCharm(Unicode *pwszText)
{
	const Unicode *pwszF9e;

	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	Unicode::strcat(pwszText, (const Unicode *)D2LangStrGetStringByIndex(20438));
	Unicode::strcat(pwszText, pwszF9e);
}

static __inline void UIInvDrawWeaponTabHint(void)
{
	int nX;
	int nY;

	nY = (int)CursorGetY();
	nX = (int)CursorGetX();
	if (nX >= sgatInvBodyLocs[5].Left && nX <= sgatInvBodyLocs[5].Right && nY >= sgatInvBodyLocs[5].Top - 24 && nY < sgatInvBodyLocs[5].Top || nX >= sgatInvBodyLocs[4].Left && nX <= sgatInvBodyLocs[4].Right && nY >= sgatInvBodyLocs[4].Top - 24 && nY < sgatInvBodyLocs[4].Top)
	{
		Unicode wszHint[512];

		Unicode::strcpy(wszHint, (const Unicode *)D2LangStrGetStringByIndex(22726));
		if (UICmdTblFindKey(44, 1) != 65535)
		{
			Unicode::strcat(wszHint, (const Unicode *)D2LangStrGetStringByIndex(3997));
			Unicode::strcat(wszHint, (const Unicode *)UICmdTblFormatKeyShortName(44, 1));
		}
		else if (UICmdTblFindKey(44, 0) != 65535)
		{
			Unicode::strcat(wszHint, (const Unicode *)D2LangStrGetStringByIndex(3997));
			Unicode::strcat(wszHint, (const Unicode *)UICmdTblFormatKeyShortName(44, 0));
		}
		nX = 368;
		if ((int)CursorGetX() > gnUiPanelX + 500)
			nX = 600;
		D2WinFontSetHoverText((WORD *)wszHint, nX + gnUiPanelX, 21 - gnUiPanelY, 0, 1);
	}
}

static void __fastcall UIInvCopyInventoryRows(void)
{
	DWORD dwId;
	DWORD dwRecord;
	UNIT *ptUnit;

	if (gnResolution != sgnInvRowsResolution)
	{
		sgnInvRowsResolution = gnResolution;
		sgfInvRowsCopied = FALSE;
		sgfInvNpcRowsCopied = FALSE;
	}
	if (!sgfInvRowsCopied)
	{
		dwRecord = D2CommonUnitGetInvRecordIndex(UnitGetPlayer(), 0);
		InvTblsGetInvRect(dwRecord, &sgtInvPlayerBox);
		InvTblsGetGrid(dwRecord, &sgtPlayerCells);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[4], 0);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[3], 1);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[5], 2);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[1], 3);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[2], 4);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[6], 5);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[7], 6);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[8], 7);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[9], 8);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLocs[10], 9);
		InvTblsGetInvRect(13, &sgtHireRect);
		InvTblsGetGrid(13, &sgtInvHirelingSlotsInfo);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[4], 0);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[3], 1);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[5], 2);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[1], 3);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[2], 4);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[6], 5);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[7], 6);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[8], 7);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[9], 8);
		InvTblsGetBodyLoc(13, &sgatInvHireBodyLocs[10], 9);
		InvTblsGetInvRect(6, &sgtTradeLeftBounds);
		InvTblsGetGrid(6, &sgtInvTrade1Grid);
		InvTblsGetInvRect(7, &sgtTradeHisRect);
		InvTblsGetGrid(7, &sgtTrade2Cells);
		InvTblsGetInvRect(8, &sgtBankFrameInfo);
		InvTblsGetGrid(8, &sgtInvBankGrid);
		InvTblsGetInvRect(12, &sgtInvBigBankRect);
		InvTblsGetGrid(12, &sgtBigBankSlots);
		InvTblsGetInvRect(9, &sgtInvCubeRectTxt);
		InvTblsGetGrid(9, &sgtHoradricCubeGridTxt);
		InvTblsGetInvRect(10, &sgtInvGuildBoundsTxt);
		InvTblsGetGrid(10, &sgtGuildGridInfo);
		InvTblsGetInvRect(11, &sgtInvTrophyFrame);
		InvTblsGetGrid(11, &sgtTrophyLayout);
		sgfInvRowsCopied = TRUE;
	}
	if (!sgfInvNpcRowsCopied && sgInventoryMode && UINPCMenuGetActiveId(&dwId))
	{
		ptUnit = UnitGetFromId(dwId, 1);
		if (ptUnit)
		{
			dwRecord = D2CommonUnitGetInvRecordIndex(ptUnit, 0);
			InvTblsGetInvRect(dwRecord, &sgtNpcBox);
			InvTblsGetGrid(dwRecord, &sgtStoreSlotsInfo);
			sgfInvNpcRowsCopied = TRUE;
		}
	}
}

static void UIInvDrawPlace(DWORD dwInventory, INVGRIDTXT *ptGrid, int nRecord, BYTE bPage, UNIT *ptCursor)
{
	UNIT *ptFound;
	UNIT *ptOther;
	int nCount;
	BYTE bWidth;
	BYTE bHeight;

	if (bPage == 255)
	{
#line 1034
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ptOther = NULL;
	if (!sgdwInvPlace)
		return;
	ITEMSGetItemDimensions(ptCursor, &bWidth, &bHeight);
	if (sgnInvPlaceX < 0 || sgnInvPlaceY < 0)
		return;
	if (sgInventoryMode == 1 && (int)CursorGetX() < gnScreenWidth / 2)
		return;
	if ((int)CursorGetY() >= gnScreenHeight - 39)
		return;
	if (sgInventoryMode == 19 && (int)CursorGetX() < gnScreenWidth / 2)
		return;
	if ((int)CursorGetY() >= gnScreenHeight - 39)
		return;
	if (INVENTORYTestPlaceAt(dwInventory, ptCursor, sgnInvPlaceX, sgnInvPlaceY, nRecord, &ptFound, &nCount, bPage))
	{
		UIInvDrawGridBoxes(ptGrid, (DWORD)sgnInvPlaceX, (DWORD)sgnInvPlaceY, bWidth, bHeight, 1);
		return;
	}
	if (INVENTORYTestSwapAt(dwInventory, ptCursor, sgnInvPlaceX, sgnInvPlaceY, nRecord, &ptOther, bPage, TRUE) || ptOther && ((ITEMSTXT *)ItemTblsGetItemStats(ptOther->dwClassId))->code == INV_CODE_BOX)
	{
		BYTE bOtherWidth;
		BYTE bOtherHeight;

		ITEMSGetItemDimensions(ptOther, &bOtherWidth, &bOtherHeight);
		UIInvDrawGridBoxes(ptGrid, D2CommonUnitGetX(ptOther), D2CommonUnitGetY(ptOther), bOtherWidth, bOtherHeight, 3);
		return;
	}
	UIInvDrawGridBoxes(ptGrid, (DWORD)sgnInvPlaceX, (DWORD)sgnInvPlaceY, bWidth, bHeight, 0);
}

struct INVSOCKETPOS
{
	int nX;
	int nY;
};

static const INVSOCKETPOS sgatInvSocketPos[6][2][4][6] =
{
	{
		{
			{ { 1, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 4 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 2, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 2 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 4 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 1, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 2 }, { 1, 4 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 3 }, { 1, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 1, 1 }, { 3, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 1 }, { 2, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 2 }, { 2, 4 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 2 }, { 2, 6 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 1, 3 }, { 1, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 2 }, { 1, 4 }, { 1, 6 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 3, 1 }, { 2, 3 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 1 }, { 2, 3 }, { 2, 5 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 2 }, { 2, 4 }, { 2, 6 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 1, 3 }, { 1, 5 }, { 1, 7 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 3, 3 }, { 1, 3 }, { 3, 1 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 2 }, { 3, 4 }, { 1, 4 }, { 3, 2 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 1 }, { 2, 3 }, { 2, 5 }, { 2, 7 }, { 0, 0 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 2, 3 }, { 1, 1 }, { 3, 5 }, { 1, 5 }, { 3, 1 }, { 0, 0 } },
			{ { 2, 4 }, { 1, 2 }, { 3, 6 }, { 1, 6 }, { 3, 2 }, { 0, 0 } },
		},
	},
	{
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
		},
		{
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
			{ { 1, 1 }, { 1, 3 }, { 1, 5 }, { 3, 1 }, { 3, 3 }, { 3, 5 } },
			{ { 1, 2 }, { 1, 4 }, { 1, 6 }, { 3, 2 }, { 3, 4 }, { 3, 6 } },
		},
	},
};

static void __fastcall UIInvDrawSockets(UNIT *ptItem, INVGRIDTXT *ptGrid, int nX, int nY)
{
	D2CELCONTEXT tCelContext;
	const INVSOCKETPOS *ptPos;
	UNIT *ptGem;
	DWORD dwSocket;
	DWORD i;
	BYTE bWidth;
	BYTE bHeight;
	int nPosX;
	int nPosY;

#line 1099
	if (!ITEMSDataTestFlagsDebug(ptItem, 16))
		return;
	DWORD dwInventory = ptItem->ptInventory;
	dwSocket = (DWORD)INVENTORYGetCategoryListHead(dwInventory);
	ITEMSGetItemDimensions(ptItem, &bWidth, &bHeight);
	ptPos = sgatInvSocketPos[D2CommonITEMSCurGemSockets(ptItem) - 1][bWidth - 1][bHeight - 1];
	for (i = 0; i < D2CommonITEMSCurGemSockets(ptItem); i++)
	{
		nPosX = (ptPos[i].nX - 1) * ptGrid->BoxWidth / 2 + nX;
		nPosY = (ptPos[i].nY + 1) * ptGrid->BoxHeight / 2 + nY;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghPanelGemSocket;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, nPosX - 1, nPosY, -1, 0, 0);
		if (dwSocket)
		{
			ptGem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(dwSocket);
			GfxItemDrawInPanel(ptGem, nPosX, nPosY - ptGrid->BoxHeight);
			dwSocket = D2CommonINVENTORYNodeGetNext(dwSocket);
		}
	}
}

static __inline BOOL UIInvTestQuestItemDone(ITEMSTXT *ptItemStats)
{
	if (ptItemStats->quest)
	{
		if (ptItemStats->code == 544437089)
		{
			if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 9, 5))
				return TRUE;
		}
		else if (ptItemStats->code == 544897400)
		{
			if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 20, 5))
				return TRUE;
		}
		else if (ptItemStats->code == 540177012)
		{
			if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 37, 8) || StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 37, 7))
				return TRUE;
		}
	}
	return FALSE;
}

static void __fastcall UIInvDrawGridItems(UNIT *ptUnit)
{
	INVGRIDTXT *ptGrid;
	UNIT *ptPlayer;
	UNIT *ptItem;
	DWORD dwInventory;
	DWORD dwNode;
	int nRecord;
	int nX;
	int nY;
	UNIT *ptCursor;
	BYTE bWidth;
	BYTE bHeight;

	UIInvCopyInventoryRows();
	ptPlayer = UnitGetPlayer();
	switch (ptUnit->eType)
	{
	case 0:
		switch (sgbInvPage)
		{
		case 1:
			ptGrid = &sgtInvTrade1Grid;
			break;
		case 2:
			ptGrid = &sgtTrade2Cells;
			break;
		case 4:
			if (GameIsExpansion())
				ptGrid = &sgtBigBankSlots;
			else
				ptGrid = &sgtInvBankGrid;
			break;
		case 3:
			ptGrid = &sgtHoradricCubeGridTxt;
			break;
		default:
			ptGrid = &sgtPlayerCells;
			break;
		}
		break;
	case 1:
		ptGrid = &sgtStoreSlotsInfo;
		break;
	case 2:
		switch (ptUnit->dwClassId)
		{
		case 338:
			if (!GuildGetData())
				return;
			ptGrid = &sgtGuildGridInfo;
			break;
		case 339:
			if (!GuildGetData())
				return;
			ptGrid = &sgtTrophyLayout;
			break;
		default:
#line 1198
			D2WARNMSG("Tried to access inventory of unhandled object!");
			return;
		}
		break;
	default:
		return;
	}
	dwInventory = ptUnit->ptInventory;
	if (!dwInventory)
		return;
	nRecord = D2CommonUnitGetInvRecordIndex(ptUnit, sgbInvPage);
	dwNode = (DWORD)INVENTORYGetCategoryListHead(dwInventory);
	while (dwNode)
	{
		ptItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(dwNode);
		if (!ptItem || INVENTORYNodeGetCategory(dwNode) != 1)
			goto NextNode;
		nX = (int)D2CommonUnitGetX(ptItem);
		nY = (int)D2CommonUnitGetY(ptItem);
		ITEMSGetItemDimensions(ptItem, &bWidth, &bHeight);
		if (D2CommonITEMSDataGetPage(ptItem) != sgbInvPage)
		{
			dwNode = D2CommonINVENTORYNodeGetNext(dwNode);
			continue;
		}
		if (ptItem == sghSelItem && sgdwInvPlace)
		{
			if (CursorGetState() == 8 && !ITEMSTestTypeTransmogrify(sghSelItem))
				UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 0);
			else
				UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 1);
			GfxItemDrawInPanel(ptItem, ptGrid->Left + ptGrid->BoxWidth * nX, ptGrid->Top + ptGrid->BoxHeight * nY);
#line 1282
			if (!ITEMSGetTypeHasInv(ptItem) || ITEMSGetTypeGemSockets(ptItem) <= 0 || !ITEMSDataTestFlagsDebug(ptItem, 2048))
				goto NextNode;
			UIInvDrawSockets(ptItem, ptGrid, ptGrid->Left + ptGrid->BoxWidth * nX, ptGrid->Top + ptGrid->BoxHeight * nY);
		}
		else
		{
#line 1313
			if (D2CommonITEMSTestFitsInventorySpace(ptItem, ptPlayer, 0, 0, 0) && !ITEMSDataTestFlagsDebug(ptItem, 4) && !ItemTestStatListOrPlayerState(ptItem) && D2CommonITEMSTestEffectsActive(ptItem))
			{
#line 1317
				if (!ITEMSDataTestFlagsDebug(ptItem, 16))
					UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 4);
				else
				{
					ITEMSTXT *ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(ptItem->dwClassId);
					int nColor = 2;

					if (UIInvTestQuestItemDone(ptItemStats))
						nColor = 0;
					UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, nColor);
				}
			}
			else
				UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 0);
			GfxItemDrawInPanel(ptItem, ptGrid->Left + ptGrid->BoxWidth * nX, ptGrid->Top + ptGrid->BoxHeight * nY);
		}
NextNode:
		dwNode = D2CommonINVENTORYNodeGetNext(dwNode);
	}
	if (ptUnit->eType == 1)
		return;
	ptCursor = (UNIT *)INVENTORYGetCursorItem(ptPlayer->ptInventory);
	if (!ptCursor)
		return;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	switch (sgInventoryMode)
	{
	case 11:
		if (sgbInvPage == 1)
			return;
		if (sgbInvPage == 2)
		{
			if (nX <= sgtTrade2Cells.Left || nX >= sgtTrade2Cells.Right || nY < sgtTrade2Cells.Top || nY > sgtTrade2Cells.Bottom)
				return;
		}
		else
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				break;
			return;
		}
		break;
	case 12:
	case 13:
		if (sgbInvPage == 4)
		{
			if (GameIsExpansion())
			{
				if (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom)
					break;
				return;
			}
			if (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom)
				break;
			return;
		}
		else
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				break;
			return;
		}
		break;
	case 14:
		if (sgbInvPage == 3)
		{
			if (nX < sgtHoradricCubeGridTxt.Left || nX >= sgtHoradricCubeGridTxt.Right || nY < sgtHoradricCubeGridTxt.Top || nY > sgtHoradricCubeGridTxt.Bottom)
				return;
		}
		else
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				break;
			return;
		}
		break;
	case 15:
		if (ptUnit != ptPlayer)
		{
			if (nX < sgtGuildGridInfo.Left || nX >= sgtGuildGridInfo.Right || nY < sgtGuildGridInfo.Top || nY > sgtGuildGridInfo.Bottom)
				return;
		}
		else
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				break;
			return;
		}
		break;
	case 16:
		break;
	case 17:
		if (!sgbInvPage)
		{
			if (nX < sgtTrophyLayout.Left || nX >= sgtTrophyLayout.Right || nY < sgtTrophyLayout.Top || nY > sgtTrophyLayout.Bottom)
				return;
		}
		else
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				break;
			return;
		}
		break;
	}
	UIInvDrawPlace(dwInventory, ptGrid, nRecord, sgbInvPage, ptCursor);
}

static void __fastcall UIInvDrawGridBoxes(INVGRIDTXT *ptGrid, int dwX, int dwY, BYTE bWidth, BYTE bHeight, int nColor)
{
	int dwPlaceX = 0;
	int dwPlaceY = 0;
	int x = 0, y;

	for (y = dwY; y < dwY + bHeight; y++)
	{
		for (x = dwX; x < dwX + bWidth; x++)
		{
			dwPlaceX = ptGrid->BoxWidth * x + ptGrid->Left;
			dwPlaceY = ptGrid->BoxHeight * y + ptGrid->Top;
			if (dwPlaceX >= 0 && dwPlaceX < gnViewWidth && dwPlaceY >= 0 && dwPlaceY < gnVisibleHeight)
				GfxDrawRect((int)dwPlaceX, (int)dwPlaceY, ptGrid->BoxWidth, ptGrid->BoxHeight, sgabInvDrawColors[nColor], 0);
		}
	}
}

static BOOL __fastcall UIInvTestSocketItem(UNIT *hItem, UNIT *hTarget)
{
	DWORD dwInventory;

	if (!hItem || !hTarget || sgInventoryMode == 10 || sgInventoryMode == 11)
		return FALSE;
	if (!ITEMSIsGem(hItem))
		return FALSE;
#line 1455
	if (!ITEMSDataTestFlagsDebug(hTarget, 2048))
		return FALSE;
	if (!ITEMSGetTypeHasInv(hTarget) || ITEMSGetTypeGemSockets(hTarget) <= 0)
		return FALSE;
#line 1461
	if (!ITEMSDataTestFlagsDebug(hTarget, 16))
		return FALSE;
	if (ITEMSDataTestFlagsDebug(hTarget, 256))
		return FALSE;
	dwInventory = hTarget->ptInventory;
	if (!dwInventory)
		return FALSE;
	return D2CommonITEMSCurGemSockets(hTarget) > INVENTORYGetCategoryListCount(dwInventory);
}

static void __fastcall UIInvDrawDesc(UNIT *ptUnit, BOOL fHireling)
{
	const Unicode *pwszF9e;
	const Unicode *pwszText;
	UNIT *ptOwner;
	DWORD dwInventory;
	ITEMSTXT *ptItemStats;
	DWORD dwQuality;
	DWORD dwString;
	int nTextColor;
	int nNameColor;
	int nLevelColor;
	int nStrColor;
	int nDexColor;
	int nLevel;
	int nPercent;
	int nStrBonus;
	int nDexBonus;
	int nClass;
	int nLeft;
	int nBottom;
	int nX;
	int nY;
	int nWidth;
	int nHeight;

	nTextColor = 0;
	nNameColor = 0;
	nLevelColor = 0;
	nStrColor = 0;
	nDexColor = 0;
	Unicode wszText[1024];
	Unicode wszLines[1024];
	Unicode wszSuffix[256];
	Unicode wszGem[256];
	Unicode wszCharm[256];
	Unicode wszRunes[256];
	Unicode wszDurability[256];
	Unicode wszLevel[256];
	Unicode wszStr[256];
	Unicode wszDex[256];
	Unicode wszDamage[256];
	Unicode wszBlock[256];
	Unicode wszSmite[256];
	Unicode wszDefense[256];
	Unicode wszUnid[256];
	Unicode wszClass[256];
	int nClassColor = 0;
	Unicode wszFlag[256];
	Unicode wszQuantity[256];
	Unicode wszSpeed[256];
	Unicode wszName[512];
	Unicode wszMods[512];
	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	Unicode wszUnused[10];
	ptOwner = ptUnit;
	if (fHireling && UnitGetPlayer())
		ptOwner = UnitGetPlayer();
	if (!UIPanelTestBeltHasUpperRows())
	{
		if (UIGetState(36))
		{
			nBottom = gnScreenHeight + gnUiPanelY - 63;
			nLeft = gnUiPanelX + 272;
			nX = (int)CursorGetX();
			nY = (int)CursorGetY();
			if (nX >= nLeft && nX <= nLeft + 32 && nY >= nBottom - 32 && nY <= nBottom)
				D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), gnUiPanelX + 287, gnUiPanelY + gnScreenHeight - 98, 0, 1);
		}
		if (UIGetState(1) || UIGetState(23) || UIGetState(25) || UIGetState(12) || UIGetState(14) || UIGetState(26))
		{
			nBottom = gnUiPanelY + gnScreenHeight - 64;
			nLeft = gnScreenWidth - gnUiPanelX - 302;
			nX = (int)CursorGetX();
			nY = (int)CursorGetY();
			if (nX >= nLeft && nX <= nLeft + 32 && nY >= nBottom - 32 && nY <= nBottom)
				D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), gnScreenWidth - gnUiPanelX - 287, gnUiPanelY + gnScreenHeight - 99, 0, 1);
			nBottom = gnScreenHeight + gnUiPanelY - 69;
			nLeft = gnScreenWidth - gnUiPanelX - 237;
			nX = (int)CursorGetX();
			nY = (int)CursorGetY();
			if (nX >= nLeft && nX <= nLeft + 20 && nY >= nBottom - 18 && nY <= nBottom && !UINPCMenuTestDialogUp())
			{
				dwString = 4125;
				switch (sgInventoryMode)
				{
				case 1:
					dwString = 4099;
					break;
				case 12:
				case 13:
				case 15:
					dwString = 4126;
					break;
				case 11:
					dwString = 4129;
					break;
				}
				D2WinFontSetHoverText(D2LangStrGetStringByIndex(dwString), gnScreenWidth - gnUiPanelX - 222, gnScreenHeight + gnUiPanelY - 89, 0, 1);
			}
			if (FogIsExpansion() && GameIsExpansion())
				UIInvDrawWeaponTabHint();
		}
	}
	if ((sgdwInv1013db6c || sgdwInvPlace) && sghSelItem && ptUnit->ptInventory && !INVENTORYGetCursorItem(ptUnit->ptInventory))
	{
	dwInventory = ptUnit->ptInventory;
	if (!UIGetState(23) && dwInventory && sghSelItem && !INVENTORYTestHasItem(dwInventory, sghSelItem))
		return;
	if (sgdwInvPlace && !sgdwInv100fabe4 && UINPCMenuIsGamble() && (int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
	{
		UIInvWriteItemName(sghSelItem, (WORD *)wszName, 128);
		Unicode::strcpy(wszUnid, (const Unicode *)D2LangStrGetStringByIndex(3455));
		Unicode::strcat(wszUnid, pwszF9e);
		Unicode::strcat(wszText, wszUnid);
		switch (ITEMSGetType(sghSelItem))
		{
		case 60:
		case 85:
		case 86:
		case 87:
			Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(22507));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 61:
		case 71:
			Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(22508));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 62:
		case 69:
			Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(4095));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 63:
		case 70:
			Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(4096));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 64:
		case 68:
			Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(4097));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 65:
		case 67:
		case 88:
			Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(22506));
			Unicode::strcat(wszText, pwszF9e);
			break;
		case 66:
		case 72:
		case 73:
			Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(22505));
			Unicode::strcat(wszText, pwszF9e);
			break;
		}
		Unicode::strcat(wszText, wszName);
		UIPrependColorCode((WORD *)wszText, 0);
		UIInvWriteNamePrice((WORD *)wszText, (WORD *)wszLines);
		D2WinFontGetTextSize((WORD *)wszLines, &nWidth, &nHeight);
		if (sgnInvTextY - nHeight > 0)
			D2WinFontSetHoverText((WORD *)wszLines, sgnInvTextX, sgnInvTextY, nTextColor, 1);
		else
			D2WinFontSetHoverText((WORD *)wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, nTextColor, 1);
		return;
	}
	dwQuality = D2CommonITEMSDataGetModType(sghSelItem);
	if (CursorGetState() == 8 || ITEMSTestTypeTransmogrify(sghSelItem))
	{
		UIInvDrawTransmuteDesc();
		return;
	}
#line 4099
	if (dwQuality == 5 && ITEMSDataTestFlagsDebug(sghSelItem, 16))
	{
		UIInvDrawItemDesc(ptUnit);
		return;
	}
	if (ITEMSGetType(sghSelItem) == ITEMTYPE_BOOK)
	{
		UIInvDrawBookDesc();
		return;
	}
	nClass = ITEMSGetClassSpecific((DWORD)sghSelItem);
	if (nClass != 7)
	{
		Unicode::strcat(wszClass, (const Unicode *)D2LangStrGetStringByIndex((WORD)(nClass + 20426)));
		Unicode::strcat(wszClass, pwszF9e);
		if (ptOwner->dwClassId != nClass)
			nClassColor = 1;
	}
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UIInvGetClassId(sghSelItem));
#line 4135
	D2ASSERT(ptItemStats);
	if (ITEMSGetQuiver(sghSelItem))
		UIInvWriteQuantityName(sghSelItem, wszText, ptItemStats);
	else
		UIInvWriteDurability(sghSelItem, (WORD *)wszDurability, ptItemStats);
	{
		BOOL fStrOk;
		BOOL fDexOk;
		BOOL fLevelOk;

		D2CommonITEMSTestFitsInventorySpace(sghSelItem, ptOwner, &fStrOk, &fDexOk, &fLevelOk);
#line 4157
		if (dwQuality != 5 || ITEMSDataTestFlagsDebug(sghSelItem, 16))
		{
			nLevel = ITEMSGetRequiredLevel(sghSelItem, ptOwner);
			if (nLevel > 1)
			{
				if (!fLevelOk)
					nLevelColor = 1;
				UIInvWriteRequiredLevel(wszLevel, nLevel);
			}
		}
		if (ITEMSIsA(sghSelItem, ITEMTYPE_SOCKETFILLER_TYPE))
			UIInvWriteGemEffect(wszGem);
		if (ITEMSGetTypeHasInv(sghSelItem) && sghSelItem->ptInventory)
			UIInvWriteRunes(sghSelItem->ptInventory, wszRunes);
		if (ITEMSIsA(sghSelItem, 13))
			UIInvWriteCharm(wszCharm);
		if (D2CommonITEMSIsWeapon(sghSelItem) || D2CommonITEMSIsArmor(sghSelItem))
		{
			UIInvWriteSocketed(sghSelItem, wszFlag);
			nStrBonus = 0;
			nDexBonus = 0;
			nPercent = (int)StatsGetTotalValue(sghSelItem, 91);
			if (nPercent)
			{
				nStrBonus = ptItemStats->reqstr * nPercent / 100;
				nDexBonus = ptItemStats->reqdex * nPercent / 100;
			}
#line 4194
			if (ITEMSDataTestFlagsDebug(sghSelItem, 4194304))
			{
				nStrBonus -= 10;
				nDexBonus -= 10;
			}
			if (ptItemStats->reqstr > 0)
			{
				if (!fStrOk)
					nStrColor = 1;
				UIInvWriteRequiredStrength(wszStr, ptItemStats, nStrBonus);
			}
			if (ptItemStats->reqdex > 0)
			{
				if (!fDexOk)
					nDexColor = 1;
				UIInvWriteRequiredDexterity(wszDex, ptItemStats, nDexBonus);
			}
			if (D2CommonITEMSIsWeapon(sghSelItem))
			{
				if (StatsUnitCalcMinDamage(sghSelItem, FALSE) >= 0 && StatsUnitCalcMaxDamage(sghSelItem, FALSE) >= 0)
					UIInvWriteDamage(sghSelItem, (WORD *)wszDamage, ptItemStats);
				UIInvWriteAttackSpeed(sghSelItem, (WORD *)wszSpeed, ptItemStats);
			}
			if (D2CommonITEMSIsA(sghSelItem, 51))
			{
				if (ptUnit->dwClassId == 3 && (!ITEMSIsClassSpecific((DWORD)sghSelItem) || ITEMSGetClassSpecific((DWORD)sghSelItem) == 3))
					UIInvWriteSmiteDamage(sghSelItem, (WORD *)wszSmite, ptItemStats);
				UIInvWriteBlockChance(sghSelItem, (WORD *)wszBlock, ptItemStats);
			}
			if (D2CommonITEMSIsArmor(sghSelItem) && StatsUnitCalcArmorClass(sghSelItem) > 0)
				UIInvWriteDefense(sghSelItem, (WORD *)wszDefense, ptItemStats);
		}
		switch (dwQuality)
		{
		case 7:
			nNameColor = 4;
			break;
		case 4:
			nNameColor = 3;
			break;
		case 6:
			nNameColor = 9;
			break;
		case 8:
			nNameColor = 8;
			break;
		case 5:
			nNameColor = 2;
			break;
		default:
#line 4271
			if (ITEMSDataTestFlagsDebug(sghSelItem, 2048))
				nNameColor = 5;
#line 4275
			else if (ITEMSDataTestFlagsDebug(sghSelItem, 4194304))
				nNameColor = 5;
		}
#line 4283
		if (!ITEMSDataTestFlagsDebug(sghSelItem, 16) && (int)1 <= sgInventoryMode && (int)sgInventoryMode <= 9 && !sgdwInv100fabe4)
			nNameColor = 0;
#line 4295
		if (ITEMSDataTestFlagsDebug(sghSelItem, 16))
		{
#line 4298
			if (!ITEMSDataTestFlagsDebug(sghSelItem, 2048))
				UIInvWriteQuantity(sghSelItem, wszQuantity, ptItemStats);
			UIModsWriteItemStatLines(sghSelItem, (WORD *)wszMods, 1024, TRUE, NULL);
		}
		else
		{
			pwszText = (const Unicode *)D2LangStrGetStringByIndex(3455);
			Unicode::strcpy(wszUnid, pwszText);
			Unicode::strcat(wszUnid, pwszF9e);
		}
		if (ITEMSIsA(sghSelItem, 9))
			UIInvWriteSpellLine(sghSelItem, (WORD *)wszQuantity, ptItemStats);
		UIInvWriteItemName(sghSelItem, (WORD *)wszName, 256);
		Unicode::strcpy(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszFlag, 3));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszMods, 3));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszUnid, 1));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszSpeed, 0));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszLevel, nLevelColor));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszStr, nStrColor));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszDex, nDexColor));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszClass, nClassColor));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszDurability, 0));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszGem, 0));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszCharm, 0));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszQuantity, 0));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszDamage, 0));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszSmite, 0));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszBlock, 0));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszDefense, 0));
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszRunes, 4));
#line 4386
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszName, ITEMSDataTestFlagsDebug(sghSelItem, 256) ? 1 : nNameColor));
	}
	if (!sgInventoryMode)
		Unicode::strcpy(wszLines, wszText);
	else if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvWriteNamePrice((WORD *)wszText, (WORD *)wszLines);
	else
		Unicode::strcpy(wszLines, wszText);
	if (ptItemStats->quest && ptItemStats->code != 543647084)
	{
		if (!sgInventoryMode && !sghSelItem->dwMode)
		{
			if (ptItemStats->code == 543452002)
			{
				Unicode::strcpy(wszText, wszLines);
				Unicode::strcpy(wszLines, (const Unicode *)D2LangStrGetStringByIndex(2205));
				Unicode::strcat(wszLines, pwszF9e);
				Unicode::strcat(wszLines, wszText);
			}
			else if (ptItemStats->code == 544763746)
			{
				Unicode::strcpy(wszText, wszLines);
				Unicode::strcpy(wszLines, (const Unicode *)D2LangStrGetStringByIndex(2204));
				Unicode::strcat(wszLines, pwszF9e);
				Unicode::strcat(wszLines, wszText);
			}
		}
		nTextColor = 4;
		UIPrependColorCode((WORD *)wszLines, nTextColor);
	}
	UIIdentity((DWORD)(WORD *)wszLines);
	D2WinFontGetTextSize((WORD *)wszLines, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText((WORD *)wszLines, sgnInvTextX, sgnInvTextY, nTextColor, 1);
	else
		D2WinFontSetHoverText((WORD *)wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, nTextColor, 1);
	}
}
#define INV_BANK_BUTTON_X (!GameIsExpansion() ? gnUiPanelX + 275 : gnUiPanelX + 272)
#define INV_BANK_BUTTON_Y (!GameIsExpansion() ? gnScreenHeight + gnUiPanelY - 65 : gnScreenHeight + gnUiPanelY - 64)

#define INV_DRAW_QUARTERS(tContext) \
	do { \
		(tContext).dwFrame = 0; \
		D2GfxScaleDrawCel(&(tContext), gnUiPanelX, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0); \
		(tContext).dwFrame = 1; \
		D2GfxScaleDrawCel(&(tContext), gnUiPanelX + 256, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0); \
		(tContext).dwFrame = 2; \
		D2GfxScaleDrawCel(&(tContext), gnUiPanelX, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0); \
		(tContext).dwFrame = 3; \
		D2GfxScaleDrawCel(&(tContext), gnUiPanelX + 256, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0); \
	} while (0)

#define INV_BOX_LOC(ptLoc, bColor) \
	do { \
		INVBODYLOCTXT *ptBox = (ptLoc); \
		int dwBoxLeft = ptBox->Left; \
		int dwBoxTop = ptBox->Top; \
		if (dwBoxLeft >= 0 && dwBoxLeft < gnViewWidth && dwBoxTop >= 0 && dwBoxTop < gnVisibleHeight) \
			GfxDrawRect(dwBoxLeft, dwBoxTop, ptBox->Width, ptBox->Height, (bColor), 0); \
	} while (0)

#define INV_DRAW_EMPTY(tContext, dwInventory, nLoc, nPic, nFrame, nPos) \
	do { \
		if (!INVENTORYGetLocSlot(dwInventory, nLoc)) \
		{ \
			(tContext).hCelFile = sgahInvPics[nPic]; \
			(tContext).dwFrame = (nFrame); \
			D2GfxScaleDrawCel(&(tContext), sgatInvBodyLocs[nLoc].Left + sgatInvBodyPicPos[nPos].nX, \
				sgatInvBodyLocs[nLoc].Bottom + sgatInvBodyPicPos[nPos].nY, -1, 5, 0); \
		} \
	} while (0)

static void UIInvRefreshNpcPage(void)
{
	DWORD dwNpcId;

	if (GetTickCount() > sgdwInv1013db8c)
		sgdwInv1013db8c = 0;
	if (sgdwInv1013db94 == 1 && !sgdwInv1013db8c && UINPCMenuGetActiveId(&dwNpcId))
	{
		UIInvSelectNPCTradePage(sgbInvPage);
		sgdwInv1013db94 = 0;
	}
}

static void UIInvDrawNpcTrade(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwNpcId;
	DWORD dwFont;
	const WORD *pwszText;
	INVTAB *ptTab;
	UNIT *ptUnit;
	DWORD dwInventory;
	int nWidth;
	int nColor;
	int i;
	int k;

	if (sgdwInv1013db70 == 1)
	{
		for (i = 0; i < 4; i++)
			sgatInvTabs[i].dwPressed = 0;
		sgInventoryMode = 1;
		dwInventory = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
		sgdwInv1013db70 = 0;
	}
	for (k = 0; k < 18; k++)
		((DWORD *)&tCelContext)[k] = 0;
	tCelContext.hCelFile = sghNpcMenu1013dfcc;
	tCelContext.dwDirection = 0;
	INV_DRAW_QUARTERS(tCelContext);
	if (UINPCMenuGetActiveId(&dwNpcId))
	{
		ptUnit = UnitGetFromId(dwNpcId, 1);
		if (ptUnit)
			UIInvDrawGridItems(ptUnit);
	}
	tCelContext.hCelFile = UILoadBuySellFile();
	for (i = 0; i < sgnInvPageTabs; i++)
	{
		tCelContext.dwFrame = sgatInvTabs[i].dwPressed + sgatInvTabs[i].wFrame;
		D2GfxScaleDrawCel(&tCelContext, sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX - 1, gnScreenHeight + gnUiPanelY - 63, -1, 5, 0);
	}
	dwFont = D2WinFontSet(1);
	for (i = 0, ptTab = sgatInvTab; i < sgnInvTabs; i++, ptTab++)
	{
		nColor = 0;
		if (ptTab->dwSelected)
			nColor = 4;
		if (!ptTab->dwEnabled)
			continue;
		pwszText = (const WORD *)D2LangStrGetStringByIndex(ptTab->wString);
		nWidth = D2WinFontGetTextWidth(pwszText);
		tCelContext.hCelFile = sghInv1013dbac;
		if (nColor == 4)
			tCelContext.dwFrame = (DWORD)i;
		else if (nColor == 0)
			tCelContext.dwFrame = (DWORD)(i + 4);
		D2GfxScaleDrawCel(&tCelContext, 80 * i + gnUiPanelX, gnScreenHeight + gnUiPanelY - 449, -1, 5, 0);
		if (!UINPCMenuIsGamble())
			D2WinFontDrawText(pwszText, ptTab->nX - nWidth / 2 + gnUiPanelX, ptTab->nY + gnScreenHeight + gnUiPanelY - 480, nColor, 0);
	}
	D2WinFontSet(dwFont);
}

static void UIInvDrawCursorPlace(DWORD dwInventory)
{
	UNIT *ptCursorItem;
	BYTE bCursorWidth;
	BYTE bCursorHeight;

	if ((sgInventoryMode != 1 || (int)CursorGetX() >= gnScreenWidth / 2) && (int)CursorGetY() < gnScreenHeight - 39)
	{
		if ((int)CursorGetX() < gnScreenWidth / 2)
		{
			sgdwInvBodyLoc = 0;
			return;
		}
		ptCursorItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
		if (ptCursorItem && sgdwInv1013db6c)
		{
			ITEMSGetItemDimensions(ptCursorItem, &bCursorWidth, &bCursorHeight);
			if (D2CommonITEMSTestTypeBodyLocEqual(ptCursorItem, sgdwInvBodyLoc) && D2CommonITEMSTestFitsInventorySpace(ptCursorItem, UnitGetPlayer(), 0, 0, 0))
			{
				INV_BOX_LOC(&sgatInvBodyLocs[sgdwInvBodyLoc], sgabInvDrawColors[1]);
			}
			else if (UIInvTestSocketItem(ptCursorItem, (UNIT *)INVENTORYGetLocSlot(dwInventory, sgdwInvBodyLoc)))
			{
				INV_BOX_LOC(&sgatInvBodyLocs[sgdwInvBodyLoc], sgabInvDrawColors[1]);
			}
			else
			{
				INV_BOX_LOC(&sgatInvBodyLocs[sgdwInvBodyLoc], sgabInvDrawColors[0]);
			}
		}
	}
}

static __inline void UIInvDrawEquippedItem(UNIT *ptPlayer, DWORD dwInventory, int nLoc, int nOffsetX, int nOffsetY)
{
	UNIT *ptItem;
	UNIT *ptOther;
	BOOL fTwoHanded;
	int nX;
	int nY;
	BYTE bWidth;
	BYTE bHeight;

	ptOther = NULL;
	ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, nLoc);
	if (!ptItem)
		return;
	ITEMSGetItemDimensions(ptItem, &bWidth, &bHeight);
	fTwoHanded = INVENTORYTestCanEquipSlot(ptPlayer, dwInventory) == 2;
	switch (nLoc)
	{
	case 4:
		ptOther = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
		if (fTwoHanded && !ITEMSGetQuiver(ptOther) && !ITEMSGetQuiver(ptItem))
		{
			GfxItemDrawInPanel(ptItem, ((sgatInvBodyLocs[4].Width - bWidth * sgtPlayerCells.BoxWidth) >> 1) + nOffsetX + sgatInvBodyLocs[5].Left, ((sgatInvBodyLocs[4].Height - bHeight * sgtPlayerCells.BoxHeight) >> 1) + nOffsetY + sgatInvBodyLocs[5].Top);
			INV_BOX_LOC(&sgatInvBodyLocs[5], sgabInvDrawColors[0]);
		}
		break;
	case 5:
		ptOther = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
		if (fTwoHanded && !ITEMSGetQuiver(ptOther) && !ITEMSGetQuiver(ptItem))
		{
			GfxItemDrawInPanel(ptItem, ((sgatInvBodyLocs[5].Width - bWidth * sgtPlayerCells.BoxWidth) >> 1) + nOffsetX + sgatInvBodyLocs[4].Left, ((sgatInvBodyLocs[5].Height - bHeight * sgtPlayerCells.BoxHeight) >> 1) + nOffsetY + sgatInvBodyLocs[4].Top);
			INV_BOX_LOC(&sgatInvBodyLocs[4], sgabInvDrawColors[0]);
		}
		break;
	}
	nX = ((sgatInvBodyLocs[nLoc].Width - bWidth * sgtPlayerCells.BoxWidth) >> 1) + sgatInvBodyLocs[nLoc].Left;
	nY = ((sgatInvBodyLocs[nLoc].Height - bHeight * sgtPlayerCells.BoxHeight) >> 1) + sgatInvBodyLocs[nLoc].Top;
	switch (nLoc)
	{
	case 8:
		nX += 2;
		nY -= 2;
		break;
	case 2:
	case 6:
	case 7:
	case 10:
		nY -= 2;
		break;
	case 3:
		nX += 3;
		break;
	case 9:
		nX += 2;
		nY -= 4;
		break;
	case 4:
	case 5:
		nX += nOffsetX;
		nY += nOffsetY;
		break;
	}
	if (ptItem == sghSelItem && sgdwInv1013db6c)
	{
		if (CursorGetState() == 8)
			INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[0]);
		else
			INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[1]);
		GfxItemDrawInPanel(ptItem, nX, nY);
#line 1618
		if (!ITEMSGetTypeHasInv(ptItem) || ITEMSGetTypeGemSockets(ptItem) <= 0 || !ITEMSDataTestFlagsDebug(ptItem, 2048))
			return;
		UIInvDrawSockets(ptItem, &sgtPlayerCells, nX, nY);
		return;
	}
	if (!ptOther && (ITEMSGetShoots(ptItem) || ITEMSGetQuiver(ptItem)))
		INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[0]);
	else if (D2CommonITEMSTestFitsInventorySpace(ptItem, ptPlayer, 0, 0, 0) && !ItemTestStatListOrPlayerState(ptItem) && D2CommonITEMSTestEffectsActive(ptItem))
	{
#line 1633
		if (!ITEMSDataTestFlagsDebug(ptItem, 16))
			INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[4]);
	}
	else
		INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvDrawColors[0]);
	GfxItemDrawInPanel(ptItem, nX, nY);
}

static void UIInvDrawEquipped(void)
{
	UNIT *ptPlayer;
	DWORD dwInventory;
	int nLoc;
	int nOffsetX = 0;
	int nOffsetY = 0;

	if (GameIsExpansion() && sgnInvWeaponTab)
	{
		nOffsetX = 4;
		nOffsetY = -4;
	}
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	D2CommonUnitGetInvRecordIndex(ptPlayer, 0);
	UIInvCopyInventoryRows();
	for (nLoc = 0; nLoc < 11; nLoc++)
		UIInvDrawEquippedItem(ptPlayer, dwInventory, nLoc, nOffsetX, nOffsetY);
	UIInvDrawCursorPlace(dwInventory);
}

static void UIInvDrawTabHint(void)
{
	UNIT *ptPlayer;
	UNIT *ptNpc;
	int i;

	if (sgnInvPointX >= sgtNpcBox.Left && sgnInvPointX <= sgtNpcBox.Right && sgnInv1013db10 >= gnScreenHeight + gnUiPanelY - 109 && sgnInv1013db10 <= sgtNpcBox.Bottom)
	{
		for (i = 0; i < sgnInvPageTabs; i++)
		{
			if (sgatInvTabs[i].dwEnabled == 1 && sgnInvPointX > sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX && sgnInvPointX < sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX + 45 && sgnInv1013db10 > gnScreenHeight + gnUiPanelY - 109 && sgnInv1013db10 < gnScreenHeight + gnUiPanelY - 65)
			{
				if (sgatInvTabs[i].wString == 10094)
				{
					Unicode wszPrice[256];

					ptPlayer = UnitGetPlayer();
					ptNpc = UINPCMenuGetActive();
					if (ptPlayer && ptNpc)
					{
						D2LangUnicodesprintf(256, wszPrice, (DWORD)D2LangStrGetStringByIndex(10094), ITEMSGetAllRepairCosts(0, (DWORD)ptPlayer, ptNpc->dwClassId, GameGetDifficulty(), UINPCMenuGetFirstQuestRecord(), 0));
						D2WinFontSetHoverText(wszPrice, sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX, gnScreenHeight + gnUiPanelY - 100, 0, 0);
					}
				}
				else
					D2WinFontSetHoverText(D2LangStrGetStringByIndex(sgatInvTabs[i].wString), sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX, gnScreenHeight + gnUiPanelY - 100, 0, 0);
				break;
			}
		}
	}
}

static void UIInvDrawTradeNames(void)
{
	char szTradeGold[15];
	const char *pszName;
	UNIT *ptUnit;
	Unicode *pwc;
	int nLen;

	D2WinFontSet(1);
	Unicode wszMyName[23];
	ptUnit = UnitGetPlayer();
	if (ptUnit)
	{
		pszName = RosterGetPlayerName(ptUnit);
		if (pszName)
			Unicode::win2Unicode(wszMyName, pszName, 23);
	}
	Unicode wszTradeName[23];
	Unicode::strcpy(wszTradeName, UITradeGetPartnerName());
	nLen = Unicode::strlen(wszTradeName);
	if (D2WinFontGetTextWidth(wszTradeName) > 112)
	{
		pwc = &wszTradeName[nLen];
		do
		{
			*pwc = 0;
			pwc--;
		} while (D2WinFontGetTextWidth(wszTradeName) > 112);
	}
	D2WinFontDrawText(wszTradeName, gnUiPanelX + 25, 27 - gnUiPanelY, 0, 0);
	Unicode::strcpy(wszTradeName, wszMyName);
	nLen = Unicode::strlen(wszTradeName);
	if (D2WinFontGetTextWidth(wszTradeName) > 112)
	{
		pwc = &wszTradeName[nLen];
		do
		{
			*pwc = 0;
			pwc--;
		} while (D2WinFontGetTextWidth(wszTradeName) > 112);
	}
	D2WinFontDrawText(wszTradeName, gnUiPanelX + 25, 242 - gnUiPanelY, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(2215), gnUiPanelX - D2WinFontGetTextWidth(D2LangStrGetStringByIndex(2215)) / 2 + 187, 27 - gnUiPanelY, 0, 0);
	Unicode wszTradeGold[15];
	SStrPrintf(szTradeGold, 15, "%d", UITradeGetPartnerGold());
	Unicode::win2Unicode(wszTradeGold, szTradeGold, 15);
	D2WinFontDrawText(wszTradeGold, gnUiPanelX - D2WinFontGetTextWidth(wszTradeGold) + 292, 27 - gnUiPanelY, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(2215), gnUiPanelX - D2WinFontGetTextWidth(D2LangStrGetStringByIndex(2215)) / 2 + 187, 242 - gnUiPanelY, 0, 0);
	SStrPrintf(szTradeGold, 15, "%d", UITradeGetOwnGold());
	Unicode::win2Unicode(wszTradeGold, szTradeGold, 15);
	D2WinFontDrawText(wszTradeGold, gnUiPanelX - D2WinFontGetTextWidth(wszTradeGold) + 292, 242 - gnUiPanelY, 0, 0);
}

void __fastcall UIInvDrawPanel(void)
{
	D2CELCONTEXT tPanelContext;
	UNIT *ptPlayer;
	UNIT *ptUnit;
	UNIT *ptItem;
	UNIT *ptOther;
	DWORD dwInventory;
	BOOL fTwoHanded;
	int nCursorX;
	int nCursorY;
	int nOffsetX;
	int nOffsetY;
	BOOL fNpc;
	int k;
	DWORD dwFrame;
	BYTE bPage;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (sgInventoryMode == 10)
		return;
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
	{
		UIInvRefreshNpcPage();
		UIInvDrawNpcTrade();
		UIInvDrawGoldButton(2);
	}
	for (k = 0; k < 18; k++)
		((DWORD *)&tPanelContext)[k] = 0;
	tPanelContext.dwDirection = 0;
	switch (sgInventoryMode)
	{
	case 12:
	case 13:
	{
		DWORD dwLimit;
		BYTE bPage;
		int nX;
		int nY;
		const WORD *pwszText;

		if (sghInv1013dbb4)
		{
			if (GameIsExpansion())
				tPanelContext.hCelFile = sghInvBankTabs;
			else
				tPanelContext.hCelFile = sghInv1013dbb4;
			INV_DRAW_QUARTERS(tPanelContext);
		}
		dwLimit = UnitCalcGoldBankLimit(UnitGetPlayer());
		{
			Unicode wszGold[100];

			D2LangUnicodesprintf(100, wszGold, (DWORD)D2LangStrGetStringByIndex(4051), dwLimit);
			if (GameIsExpansion())
				D2WinFontDrawText(wszGold, gnUiPanelX + 78, gnScreenHeight + gnUiPanelY - 415, 0, 0);
			else
				D2WinFontDrawText(wszGold, gnUiPanelX + 78, gnScreenHeight + gnUiPanelY - 219, 0, 0);
		}
		bPage = sgbInvPage;
		sgbInvPage = 4;
		UIInvDrawGridItems(UnitGetPlayer());
		sgbInvPage = bPage;
		tPanelContext.hCelFile = UILoadBuySellFile();
		tPanelContext.dwFrame = sgdwInv1013dcd0 + 10;
		D2GfxScaleDrawCel(&tPanelContext, INV_BANK_BUTTON_X, INV_BANK_BUTTON_Y, -1, 5, 0);
		UIInvDrawGoldButton(0);
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= INV_BANK_BUTTON_X && nX <= INV_BANK_BUTTON_X + 40 && nY >= INV_BANK_BUTTON_Y - 35 && nY <= INV_BANK_BUTTON_Y + 5)
		{
			pwszText = (const WORD *)D2LangStrGetStringByIndex(4144);
			D2WinFontSetHoverText(pwszText, INV_BANK_BUTTON_X - D2WinFontGetTextWidth(pwszText) / 2 + 12, INV_BANK_BUTTON_Y - 35, 0, 0);
		}
		break;
	}
	case 14:
	{
		BYTE bPage;
		BOOL fRunning;
		DWORD dwTick;
		const WORD *pwszText;

		if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		{
			UIChangeState(26, 1, 0);
			MsgSendCommandThreeWords(79, 23, 0, 0);
			return;
		}
		if (sghInv1013dbb8)
		{
			tPanelContext.hCelFile = sghInv1013dbb8;
			INV_DRAW_QUARTERS(tPanelContext);
		}
		bPage = sgbInvPage;
		if (!sgdwInv1013db98 || sgdwInv1013db9c >= 14)
		{
			sgbInvPage = 3;
			UIInvDrawGridItems(UnitGetPlayer());
			sgbInvPage = bPage;
		}
		tPanelContext.hCelFile = UILoadBuySellFile();
		tPanelContext.dwFrame = sgdwInv1013dcd8 + 10;
		D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 275, gnScreenHeight + gnUiPanelY - 65, -1, 5, 0);
		tPanelContext.hCelFile = sghInv1013dbb0;
		tPanelContext.dwFrame = sgdwInv1013dce0;
		D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 144, gnScreenHeight + gnUiPanelY - 188, -1, 5, 0);
		if (sgdwInv1013db98)
		{
			fRunning = TRUE;
			dwTick = GetTickCount();
			if (dwTick - sgdwInv1013dba0 > 70)
			{
				sgdwInv1013dba0 = dwTick;
				sgdwInv1013db9c++;
				if (sgdwInv1013db9c >= 30)
				{
					sgdwInv1013db98 = 0;
					if (sghInv1013dba4)
					{
						ArchiveFreeCel(sghInv1013dba4);
						sghInv1013dba4 = NULL;
					}
					fRunning = FALSE;
				}
			}
			if (fRunning)
			{
				tPanelContext.hCelFile = sghInv1013dba4;
				tPanelContext.dwFrame = sgdwInv1013db9c;
				D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth / 2, gnScreenHeight / 2 - 1, -1, 3, 0);
			}
		}
		D2WinFontSet(1);
		if (nCursorX > gnUiPanelX + 275 && nCursorX < gnUiPanelX + 315 && nCursorY > gnScreenHeight + gnUiPanelY - 100 && nCursorY < gnScreenHeight + gnUiPanelY - 60)
		{
			pwszText = (const WORD *)D2LangStrGetStringByIndex(4144);
			D2WinFontSetHoverText(pwszText, gnUiPanelX - D2WinFontGetTextWidth(pwszText) / 2 + 289, gnScreenHeight + gnUiPanelY - 100, 0, 0);
		}
		else if (nCursorX > gnUiPanelX + 144 && nCursorX < gnUiPanelX + 184 && nCursorY > gnScreenHeight + gnUiPanelY - 223 && nCursorY < gnScreenHeight + gnUiPanelY - 183)
		{
			pwszText = (const WORD *)D2LangStrGetStringByIndex(3341);
			D2WinFontSetHoverText(pwszText, gnUiPanelX - D2WinFontGetTextWidth(pwszText) / 2 + 158, gnScreenHeight + gnUiPanelY - 223, 0, 0);
		}
		break;
	}
	case 15:
	case 16:
	{
		DWORD dwRecord;
		DWORD dwUnitId;
		UNIT *ptUnit;
		BYTE bPage;
		int nX;
		int nY;

		if (!(dwRecord = GuildGetData()))
		{
#line 4902
			D2WARNMSG("Invalid state for guild operations!");
			break;
		}
		dwUnitId = GuildsGetVaultUnitId(dwRecord);
		ptUnit = UnitGetFromId(dwUnitId, 2);
		if (!ptUnit)
		{
			D2WARNMSG("Missing Guild Vault!");
			break;
		}
		if (sghInv1013dbbc)
		{
			tPanelContext.hCelFile = sghInv1013dbbc;
			INV_DRAW_QUARTERS(tPanelContext);
		}
		if ((DWORD)GuildsGetCounterA(dwRecord) >= 100000000)
			D2WinFontDrawText(D2LangStrGetStringByIndex(3993), gnUiPanelX + 56, gnScreenHeight + gnUiPanelY - 297, 4, 0);
		else
		{
			Unicode wszGold[100];
			D2LangUnicodesprintf(100, wszGold, (DWORD)D2LangStrGetStringByIndex(4051), 100000000);
			D2WinFontDrawText(wszGold, gnUiPanelX + 56, gnScreenHeight + gnUiPanelY - 297, 0, 0);
		}
		bPage = sgbInvPage;
		sgbInvPage = 0;
		UIInvDrawGridItems(ptUnit);
		sgbInvPage = bPage;
		tPanelContext.hCelFile = UILoadBuySellFile();
		tPanelContext.dwFrame = sgdwInv1013dcec + 10;
		D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 65, -1, 5, 0);
		UIInvDrawGoldButton(4);
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= gnUiPanelX + 272 && nX <= gnUiPanelX + 312)
		{
			int nTop = gnScreenHeight + gnUiPanelY - 100;

			if (nY >= nTop && nY <= gnScreenHeight + gnUiPanelY - 60)
				D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), gnUiPanelX + 257, nTop, 0, 0);
		}
		break;
	}
	case 17:
	{
		DWORD dwRecord;
		DWORD dwUnitId;
		UNIT *ptUnit;
		BYTE bPage;
		int nX;
		int nY;

		if (!(dwRecord = GuildGetData()))
		{
#line 4966
			D2WARNMSG("Invalid state for guild operations!");
			break;
		}
		dwUnitId = GuildsGetTrophyCaseUnitId(dwRecord);
		ptUnit = UnitGetFromId(dwUnitId, 2);
		if (!ptUnit)
		{
#line 4974
			D2WARNMSG("Missing Guild Trophy Case!");
			break;
		}
		if (sghInv1013dbc0)
		{
			tPanelContext.hCelFile = sghInv1013dbc0;
			INV_DRAW_QUARTERS(tPanelContext);
		}
		bPage = sgbInvPage;
		sgbInvPage = 0;
		UIInvDrawGridItems(ptUnit);
		sgbInvPage = bPage;
		tPanelContext.hCelFile = UILoadBuySellFile();
		tPanelContext.dwFrame = sgdwInv1013dcf4 + 10;
		D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 65, -1, 5, 0);
		D2WinFontSet(1);
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= gnUiPanelX + 272 && nX <= gnUiPanelX + 312)
		{
			int nTop = gnScreenHeight + gnUiPanelY - 100;

			if (nY >= nTop && nY <= gnScreenHeight + gnUiPanelY - 60)
				D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), gnUiPanelX + 257, nTop, 0, 0);
		}
		break;
	}
	}
	tPanelContext.hCelFile = sghPanelInvChar;
	tPanelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 320, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0);
	tPanelContext.dwFrame = 5;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 64, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0);
	tPanelContext.dwFrame = 6;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 320, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0);
	tPanelContext.dwFrame = 7;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 64, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0);
	UIInvCopyInventoryRows();
	if (sgnInvWeaponTab && FogIsExpansion() && GameIsExpansion())
	{
		tPanelContext.hCelFile = sghInvWeaponTab;
		tPanelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyLocs[5].Left + sgatInvBodyPicPos[11].nX, sgatInvBodyLocs[5].Bottom + sgatInvBodyPicPos[11].nY, -1, 5, 0);
		tPanelContext.hCelFile = sghInvWeaponTab;
		tPanelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyLocs[4].Left + sgatInvBodyPicPos[10].nX, sgatInvBodyLocs[4].Bottom + sgatInvBodyPicPos[10].nY, -1, 5, 0);
	}
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 3, 0, 0, 0);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 8, 1, 0, 1);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 9, 2, 0, 2);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 1, 3, 1, 3);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 10, 3, 0, 4);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 2, 4, 0, 5);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 6, 4, 1, 7);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 7, 4, 1, 6);
	nOffsetX = 0;
	nOffsetY = 0;
	if (GameIsExpansion() && sgnInvWeaponTab)
	{
		nOffsetX = 4;
		nOffsetY = -4;
	}
	ptOther = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
	ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
	fTwoHanded = INVENTORYTestCanEquipSlot(ptPlayer, dwInventory) == 2;
	if (!INVENTORYGetLocSlot(dwInventory, 5))
	{
		tPanelContext.hCelFile = sgahInvPics[5];
		tPanelContext.dwFrame = 0;
		if (ptOther)
		{
			if (!fTwoHanded)
				D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[9].nX + sgatInvBodyLocs[5].Left + nOffsetX, sgatInvBodyPicPos[9].nY + nOffsetY + sgatInvBodyLocs[5].Bottom, -1, 5, 0);
		}
		else
			D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[9].nX + sgatInvBodyLocs[5].Left + nOffsetX, sgatInvBodyPicPos[9].nY + nOffsetY + sgatInvBodyLocs[5].Bottom, -1, 5, 0);
	}
	if (!INVENTORYGetLocSlot(dwInventory, 4))
	{
		tPanelContext.hCelFile = sgahInvPics[5];
		tPanelContext.dwFrame = 0;
		if (ptItem)
		{
			if (!fTwoHanded)
				D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[8].nX + sgatInvBodyLocs[4].Left + nOffsetX, sgatInvBodyPicPos[8].nY + sgatInvBodyLocs[4].Bottom + nOffsetY, -1, 5, 0);
		}
		else
			D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[8].nX + sgatInvBodyLocs[4].Left + nOffsetX, sgatInvBodyPicPos[8].nY + sgatInvBodyLocs[4].Bottom + nOffsetY, -1, 5, 0);
	}
	tPanelContext.hCelFile = sgahInvPics[5];
	tPanelContext.dwFrame = 0;
	if (ptOther && ptItem)
	{
		if (!fTwoHanded)
		{
			if (!INVENTORYGetLocSlot(dwInventory, 5))
				D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[9].nX + sgatInvBodyLocs[5].Left, sgatInvBodyPicPos[9].nY + sgatInvBodyLocs[5].Bottom, -1, 5, 0);
			if (!INVENTORYGetLocSlot(dwInventory, 4))
				D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[8].nX + sgatInvBodyLocs[4].Left, sgatInvBodyPicPos[8].nY + sgatInvBodyLocs[4].Bottom, -1, 5, 0);
		}
	}
	else if (!ptOther && ptItem)
	{
		if (!INVENTORYGetLocSlot(dwInventory, 5))
			D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[9].nX + sgatInvBodyLocs[5].Left, sgatInvBodyPicPos[9].nY + sgatInvBodyLocs[5].Bottom, -1, 5, 0);
	}
	else if (ptOther && !ptItem)
	{
		if (!INVENTORYGetLocSlot(dwInventory, 4))
			D2GfxScaleDrawCel(&tPanelContext, sgatInvBodyPicPos[8].nX + sgatInvBodyLocs[4].Left, sgatInvBodyPicPos[8].nY + sgatInvBodyLocs[4].Bottom, -1, 5, 0);
	}
	if (sgInventoryMode == 11 && sghInv6fbf69fc)
	{
		tPanelContext.hCelFile = sghInv6fbf69fc;
		INV_DRAW_QUARTERS(tPanelContext);
		tPanelContext.hCelFile = UILoadBuySellFile();
		if (sgdwInv1013dcb0)
		{
			tPanelContext.dwFrame = 17;
			D2GfxScaleDrawCelPalette(&tPanelContext, gnUiPanelX + 275, gnScreenHeight + gnUiPanelY - 278, -1, 5, 2);
		}
		else
		{
			tPanelContext.dwFrame = 16;
			D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 275, gnScreenHeight + gnUiPanelY - 278, -1, 5, 0);
		}
		if (sgdwInvTradeHold)
		{
			tPanelContext.dwFrame = 16;
			D2GfxScaleDrawCelPalette(&tPanelContext, gnUiPanelX + 223, gnScreenHeight + gnUiPanelY - 64, -1, 5, 1);
		}
		else if (!sgdwInv1013dcac && !sgdwInv1013dcb4)
		{
			tPanelContext.dwFrame = 16;
			D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 223, gnScreenHeight + gnUiPanelY - 64, -1, 5, 0);
		}
		else
		{
			tPanelContext.dwFrame = 17;
			D2GfxScaleDrawCelPalette(&tPanelContext, gnUiPanelX + 223, gnScreenHeight + gnUiPanelY - 64, -1, 5, 2);
		}
		dwFrame = 10;
		if (sgdwInv1013dcb8 == 1)
			dwFrame = 11;
		tPanelContext.dwFrame = dwFrame;
		D2GfxScaleDrawCel(&tPanelContext, gnUiPanelX + 275, gnScreenHeight + gnUiPanelY - 64, -1, 5, 0);
		bPage = sgbInvPage;
		sgbInvPage = 1;
		UIInvDrawGridItems(UnitGetPlayer());
		sgbInvPage = 2;
		UIInvDrawGridItems(UnitGetPlayer());
		sgbInvPage = bPage;
		UIInvDrawTradeNames();
	}
	bPage = sgbInvPage;
	sgbInvPage = 0;
	UIInvDrawGridItems(UnitGetPlayer());
	sgbInvPage = bPage;
	UIInvDrawEquipped();
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvDrawTabHint();
	UIInvDrawGoldButton(1);
	tPanelContext.hCelFile = UILoadBuySellFile();
	tPanelContext.dwFrame = (sgdwInv1013dd1c != 0) + 10;
	D2GfxScaleDrawCel(&tPanelContext, gnScreenWidth - gnUiPanelX - 302, gnScreenHeight + gnUiPanelY - 64, -1, 5, 0);
	ptUnit = UnitGetPlayer();
	fNpc = FALSE;
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9 && nCursorX < gnScreenWidth / 2)
	{
		DWORD dwNpcId;

		if (UINPCMenuGetActiveId(&dwNpcId))
		{
			ptItem = UnitGetFromId(dwNpcId, 1);
			if (ptItem)
			{
				ptUnit = ptItem;
				fNpc = TRUE;
			}
		}
	}
	UIInvDrawDesc(ptUnit, fNpc);
}

static void __fastcall UIInvWriteQuantityName(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;

	pwszF9b = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	if (StatsUnitGetValue(ptItem, 70) <= 0)
		return;
	Unicode::strcpy(pwszText, (const Unicode *)D2LangStrGetStringByIndex(3462));
	SStrPrintf(szNumber, 10, "%ld", StatsUnitGetValue(ptItem, 70));
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
	Unicode::strcat(pwszText, (const Unicode *)ptItemStats->wszName);
}

static void __fastcall UIInvWriteSocketed(UNIT *hItem, Unicode *pwszText)
{
	const WORD *pwszSep;
	BOOL fEthereal = FALSE;

	Unicode wszPart[16];
	pwszSep = (const WORD *)D2LangStrGetStringByIndex(3998);
	Unicode::win2Unicode(wszPart, "", 15);
	Unicode::strcpy(pwszText, wszPart);
#line 1696
	if (ITEMSDataTestFlagsDebug(hItem, 4194304))
	{
		Unicode::win2Unicode(wszPart, "Ethereal", 15);
		Unicode::strcat(pwszText, (const Unicode *)D2LangStrGetStringByIndex(22745));
		fEthereal = TRUE;
	}
#line 1704
	if (ITEMSDataTestFlagsDebug(hItem, 2048))
	{
		if (fEthereal)
		{
			Unicode::win2Unicode(wszPart, ", ", 15);
			Unicode::strcat(pwszText, wszPart);
		}
		Unicode::strcat(pwszText, (const Unicode *)D2LangStrGetStringByIndex(3453));
		Unicode wszNumber[10];
		char szNumber[10];
		const WORD *pwszF9b;

		pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
		SStrPrintf(szNumber, 10, "(%i)", D2CommonITEMSCurGemSockets(hItem));
		Unicode::win2Unicode(wszNumber, szNumber, 9);
		Unicode::strcat(pwszText, (const Unicode *)pwszF9b);
		Unicode::strcat(pwszText, wszNumber);
		fEthereal = TRUE;
	}
	if (fEthereal)
		Unicode::strcat(pwszText, (const Unicode *)pwszSep);
}

static void __fastcall UIInvWriteDurability(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const WORD *pwszF9b;
	const WORD *pwszF9e;
	BOOL fColored;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	if (!ITEMSTestTypeHasDurability(ptItem) || StatsUnitCalcMaxDurability(ptItem) <= 0 || ITEMSGetTypeThrowable(ptItem))
		return;
	fColored = FALSE;
	if (StatsUnitGetBonusValue(ptItem, 75))
		fColored = TRUE;
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3457));
	SStrPrintf(szNumber, 10, "%i", StatsUnitGetValue(ptItem, 72));
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3463));
	D2LangUnicodestrcat(pwszText, pwszF9b);
	SStrPrintf(szNumber, 10, "%i", StatsUnitCalcMaxDurability(ptItem));
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	if (fColored)
		UIPrependColorCode((WORD *)wszNumber, 3);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteRequiredLevel(Unicode *pwszText, int nValue)
{
	char szNumber[10];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;

	pwszF9b = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	Unicode::strcpy(pwszText, (const Unicode *)D2LangStrGetStringByIndex(3469));
	SStrPrintf(szNumber, 10, "%i", nValue);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteRequiredStrength(Unicode *pwszText, ITEMSTXT *ptItemStats, int nBonus)
{
	char szNumber[10];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;

	pwszF9b = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	Unicode::strcpy(pwszText, (const Unicode *)D2LangStrGetStringByIndex(3458));
	SStrPrintf(szNumber, 10, "%i", ptItemStats->reqstr + nBonus);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteRequiredDexterity(Unicode *pwszText, ITEMSTXT *ptItemStats, int nBonus)
{
	char szNumber[10];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;

	pwszF9b = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	Unicode::strcpy(pwszText, (const Unicode *)D2LangStrGetStringByIndex(3459));
	SStrPrintf(szNumber, 10, "%i", ptItemStats->reqdex + nBonus);
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteDamage(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[256];
	const WORD *pwszF9b;
	const WORD *pwszF9e;
	UNIT *ptPlayer;
	BOOL fColored;
	int nMax;
	int nMin;
	int nString;
	MISSILESTXT *ptMissile;
	BOOL fThrowColored;

	Unicode wszNumber[256];
	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	ptPlayer = UnitGetPlayer();
	if (D2CommonITEMSIsA(ptItem, 38))
	{
		ptMissile = (MISSILESTXT *)MissileTblsGetMissile(ITEMSGetTypeMissileType(ptItem));
		if (!ptMissile)
			return;
		Unicode wszThrow[256];
		int nElement = ptMissile->EType;
		int nColor = 0;
		int nSeconds;

		nMin = ptMissile->EMin;
		nMax = ptMissile->EMax;
		D2LangUnicodestrcpy(wszThrow, (const WORD *)D2LangStrGetStringByIndex(3467));
		UIPrependColorCode((WORD *)wszThrow, 0);
		switch (nElement)
		{
		case 5:
			nColor = 2;
			nSeconds = ptMissile->ELen / 25;
			if (nSeconds <= 0)
				nSeconds = 1;
			nMin /= nSeconds;
			nMax /= nSeconds;
			break;
		case 4:
			nColor = 3;
			break;
		case 3:
			break;
		case 1:
			nColor = 1;
			break;
		case 2:
			nColor = 4;
			break;
		}
		nMin = ((ptMissile->nMinDamage + nMin) << ptMissile->HitShift) >> 8;
		nMax = ((ptMissile->nMaxDamage + nMax) << ptMissile->HitShift) >> 8;
		if (nMax <= nMin)
			nMax = nMin;
		SStrPrintf(szNumber, 256, "%i", nMin);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		UIPrependColorCode((WORD *)wszNumber, nColor);
		D2LangUnicodestrcat(wszThrow, pwszF9b);
		D2LangUnicodestrcat(wszThrow, wszNumber);
		if (nMin != nMax)
		{
			D2LangUnicodestrcat(wszThrow, pwszF9b);
			D2LangUnicodestrcat(wszThrow, (const WORD *)D2LangStrGetStringByIndex(3464));
			SStrPrintf(szNumber, 256, "%i", nMax);
			D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
			UIPrependColorCode((WORD *)wszNumber, nColor);
			D2LangUnicodestrcat(wszThrow, pwszF9b);
			D2LangUnicodestrcat(wszThrow, wszNumber);
		}
		D2LangUnicodestrcat(wszThrow, pwszF9e);
		D2LangUnicodestrcpy(pwszText, wszThrow);
		return;
	}
	fColored = FALSE;
	if (StatsUnitGetBonusValue(ptItem, 18) || StatsUnitGetBonusValue(ptItem, 17) || StatsUnitGetBonusValue(ptItem, 21) || StatsUnitGetBonusValue(ptItem, 22) || StatsUnitGetBonusValue(ptItem, 23) || StatsUnitGetBonusValue(ptItem, 24))
		fColored = TRUE;
	if (D2CommonITEMSTestOneOrTwoHanded(ptPlayer, ptItem))
	{
		Unicode wszTwoHanded[128];
		Unicode wszOneHanded[128];
		int nLevel;
		int nValue;
		int nBase;
		ITEMSTATCOSTTXT *ptStats;
		nMin = StatsUnitCalcMinDamage(ptItem, TRUE);
		nMax = StatsUnitCalcMaxDamage(ptItem, TRUE);
		nLevel = StatsUnitGetValue(ptPlayer, 12);
		nValue = StatsUnitGetValue(ptItem, 218);
		if (nValue)
		{
			ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(218);
#line 2584
			D2ASSERT(ptStats);
			nMax += nValue * nLevel >> ptStats->perlevelshift;
			fColored = TRUE;
		}
		nValue = StatsUnitGetValue(ptItem, 219);
		if (nValue)
		{
			ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(219);
#line 2594
			D2ASSERT(ptStats);
			nBase = (int)StatsUnitGetBaseValue(ptItem, 22) + (ptItemStats->bTwoHandMaxDam - ptItemStats->maxdam);
			nMax += (nValue * nLevel >> ptStats->perlevelshift) * nBase / 100;
			fColored = TRUE;
		}
		nMax = nMax > nMin + 1 ? nMax : nMin + 1;
		D2LangUnicodestrcpy(wszTwoHanded, (const WORD *)D2LangStrGetStringByIndex(3466));
		D2LangUnicodestrcat(wszTwoHanded, pwszF9b);
		SStrPrintf(szNumber, 256, "%i", nMin);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 5);
		if (fColored)
			UIPrependColorCode((WORD *)wszNumber, 3);
		D2LangUnicodestrcat(wszTwoHanded, wszNumber);
		D2LangUnicodestrcat(wszTwoHanded, pwszF9b);
		D2LangUnicodestrcat(wszTwoHanded, (const WORD *)D2LangStrGetStringByIndex(3464));
		SStrPrintf(szNumber, 256, "%i", nMax);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 5);
		D2LangUnicodestrcat(wszTwoHanded, pwszF9b);
		D2LangUnicodestrcat(wszTwoHanded, wszNumber);
		D2LangUnicodestrcat(wszTwoHanded, pwszF9e);
		nMin = StatsUnitCalcMinDamage(ptItem, FALSE);
		nMax = StatsUnitCalcMaxDamage(ptItem, FALSE);
		nMax = nMax > nMin + 1 ? nMax : nMin + 1;
		nValue = StatsUnitGetValue(ptItem, 218);
		if (nValue)
		{
			ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(218);
#line 2633
			D2ASSERT(ptStats);
			nMax += nValue * nLevel >> ptStats->perlevelshift;
			fColored = TRUE;
		}
		nValue = StatsUnitGetValue(ptItem, 219);
		if (nValue)
		{
			ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(219);
#line 2643
			D2ASSERT(ptStats);
			nBase = (int)StatsUnitGetBaseValue(ptItem, 22) + (ptItemStats->bTwoHandMaxDam - ptItemStats->maxdam);
			nMax += (nValue * nLevel >> ptStats->perlevelshift) * nBase / 100;
			fColored = TRUE;
		}
		D2LangUnicodestrcpy(wszOneHanded, (const WORD *)D2LangStrGetStringByIndex(3465));
		D2LangUnicodestrcat(wszOneHanded, pwszF9b);
		SStrPrintf(szNumber, 256, "%i", nMin);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 5);
		if (fColored)
			UIPrependColorCode((WORD *)wszNumber, 3);
		D2LangUnicodestrcat(wszOneHanded, wszNumber);
		D2LangUnicodestrcat(wszOneHanded, pwszF9b);
		D2LangUnicodestrcat(wszOneHanded, (const WORD *)D2LangStrGetStringByIndex(3464));
		SStrPrintf(szNumber, 256, "%i", nMax);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 5);
		D2LangUnicodestrcat(wszOneHanded, pwszF9b);
		D2LangUnicodestrcat(wszOneHanded, wszNumber);
		D2LangUnicodestrcat(wszOneHanded, pwszF9e);
		UIPrependColorCode((WORD *)wszTwoHanded, 0);
		UIPrependColorCode((WORD *)wszOneHanded, 0);
		D2LangUnicodestrcpy(pwszText, wszTwoHanded);
		D2LangUnicodestrcat(pwszText, wszOneHanded);
	}
	else
	{
		int nLevel;
		int nValue;
		int nBase;
		ITEMSTATCOSTTXT *ptStats;

		if (D2CommonITEMSGetTypeTwoHanded(ptItem))
		{
			nMin = StatsUnitCalcMinDamage(ptItem, TRUE);
			nMax = StatsUnitCalcMaxDamage(ptItem, TRUE);
			nString = 3466;
		}
		else
		{
			nMin = StatsUnitCalcMinDamage(ptItem, FALSE);
			nMax = StatsUnitCalcMaxDamage(ptItem, FALSE);
			nString = 3465;
		}
		nLevel = StatsUnitGetValue(ptPlayer, 12);
		nValue = StatsUnitGetValue(ptItem, 218);
		if (nValue)
		{
			ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(218);
#line 2705
			D2ASSERT(ptStats);
			nMax += nValue * nLevel >> ptStats->perlevelshift;
			fColored = TRUE;
		}
		nValue = StatsUnitGetValue(ptItem, 219);
		if (nValue)
		{
			ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(219);
#line 2717
			D2ASSERT(ptStats);
			if (D2CommonITEMSGetTypeTwoHanded(ptItem))
				nBase = (int)StatsUnitGetBaseValue(ptItem, 22) + (ptItemStats->bTwoHandMaxDam - ptItemStats->maxdam);
			else
				nBase = (int)StatsUnitGetBaseValue(ptItem, 22);
			nMax += (nValue * nLevel >> ptStats->perlevelshift) * nBase / 100;
			fColored = TRUE;
		}
		nMax = nMax > nMin + 1 ? nMax : nMin + 1;
		D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex((WORD)nString));
		SStrPrintf(szNumber, 256, "%i", nMin);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(pwszText, pwszF9b);
		if (fColored)
			UIPrependColorCode((WORD *)wszNumber, 3);
		D2LangUnicodestrcat(pwszText, wszNumber);
		D2LangUnicodestrcat(pwszText, pwszF9b);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3464));
		SStrPrintf(szNumber, 256, "%i", nMax);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(pwszText, pwszF9b);
		D2LangUnicodestrcat(pwszText, wszNumber);
		D2LangUnicodestrcat(pwszText, pwszF9e);
	}
	fThrowColored = FALSE;
	if (StatsUnitGetBonusValue(ptItem, 18) || StatsUnitGetBonusValue(ptItem, 17) || StatsUnitGetBonusValue(ptItem, 159) || StatsUnitGetBonusValue(ptItem, 160))
		fThrowColored = TRUE;
	if (ITEMSGetTypeThrowable(ptItem))
	{
		Unicode wszThrow[256];
		int nLevel;
		int nValue;
		int nBase;
		ITEMSTATCOSTTXT *ptStats;
		D2LangUnicodestrcpy(wszThrow, (const WORD *)D2LangStrGetStringByIndex(3467));
		UIPrependColorCode((WORD *)wszThrow, 0);
		nMin = StatsUnitCalcMinThrowDamage(ptItem);
		nMax = StatsUnitCalcMaxThrowDamage(ptItem);
		nLevel = StatsUnitGetValue(ptPlayer, 12);
		nValue = StatsUnitGetValue(ptItem, 218);
		if (nValue)
		{
			ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(218);
#line 2781
			D2ASSERT(ptStats);
			nMax += nValue * nLevel >> ptStats->perlevelshift;
			fThrowColored = TRUE;
		}
		nValue = StatsUnitGetValue(ptItem, 219);
		if (nValue)
		{
			ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(219);
#line 2791
			D2ASSERT(ptStats);
			nBase = (int)StatsUnitGetBaseValue(ptItem, 160);
			nMax += (nValue * nLevel >> ptStats->perlevelshift) * nBase / 100;
			fThrowColored = TRUE;
		}
		nMax = nMax > nMin + 1 ? nMax : nMin + 1;
		SStrPrintf(szNumber, 256, "%i", nMin);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		UIPrependColorCode((WORD *)wszNumber, fThrowColored ? 3 : 0);
		D2LangUnicodestrcat(wszThrow, pwszF9b);
		D2LangUnicodestrcat(wszThrow, wszNumber);
		D2LangUnicodestrcat(wszThrow, pwszF9b);
		D2LangUnicodestrcat(wszThrow, (const WORD *)D2LangStrGetStringByIndex(3464));
		SStrPrintf(szNumber, 256, "%i", nMax);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		UIPrependColorCode((WORD *)wszNumber, fThrowColored ? 3 : 0);
		D2LangUnicodestrcat(wszThrow, pwszF9b);
		D2LangUnicodestrcat(wszThrow, wszNumber);
		D2LangUnicodestrcat(wszThrow, pwszF9e);
		D2LangUnicodestrcat(pwszText, wszThrow);
	}
}
static void __fastcall UIInvWriteBlockChance(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[32];
	UNIT *ptPlayer;
	DWORD dwSkill;
	int nBlock;
	int nLevel;

	nBlock = StatsUnitGetValue(ptItem, 20);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		nBlock += ((CHARSTATSTXT *)DataTblsGetCharStats(ptPlayer->dwClassId))->BlockFactor;
		dwSkill = SkillsFindByKey(ptPlayer, 117);
		if (dwSkill && StatsGetState(ptPlayer, 101))
		{
			nLevel = SkillsCalcNodeLevel(ptPlayer, dwSkill, 1);
			nBlock += SkillsCalcCurveParamFive(nLevel, SKILL_HOLY_SHIELD);
		}
		if (nBlock > 75)
			nBlock = 75;
	}
	if (!nBlock)
		return;
	Unicode wszNumber[32];
	Unicode wszText[256];
	SStrPrintf(szNumber, 32, "%d%%\n", nBlock);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 32);
	if (nBlock > ptItemStats->block)
		UIPrependColorCode((WORD *)wszNumber, 3);
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(10815));
	UIPrependColorCode((WORD *)wszText, 0);
	D2LangUnicodestrcpy(pwszText, wszText);
	D2LangUnicodestrcat(pwszText, wszNumber);
}

static void __fastcall UIInvWriteSmiteDamage(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const WORD *pwszF9b;
	const WORD *pwszF9e;
	UNIT *ptControl;
	DWORD dwSkill;
	DWORD dwLevel;
	int nMin;
	int nMax;
	int nString;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	nMin = ptItemStats->mindam;
	nMax = ptItemStats->maxdam;
	ptControl = UnitGetControlUnit();
	dwSkill = SkillsFindByKey(ptControl, 117);
	if (dwSkill && StatsGetState(ptControl, 101))
	{
		dwLevel = SkillsCalcNodeLevel(ptControl, dwSkill, 1);
		nMin += SkillsCalcValueA(SKILL_HOLY_SHIELD, ptControl, dwLevel);
		nMax += SkillsCalcValueB(SKILL_HOLY_SHIELD, ptControl, dwLevel);
	}
	nString = 0;
	if (D2CommonITEMSIsA(ptItem, 51))
		nString = 3468;
	else
#line 2902
		D2WARNMSG("Some type of armor is using the damage output but needs help");
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex((WORD)nString));
	SStrPrintf(szNumber, 10, "%i", nMin);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3464));
	SStrPrintf(szNumber, 10, "%i", nMax);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteDefense(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const WORD *pwszF9b;
	const WORD *pwszF9e;
	UNIT *ptControl;
	DWORD dwSkill;
	BOOL fColored;
	int nDefense;
	int nLevel;
	int nValue;
	ITEMSTATCOSTTXT *ptStats;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	fColored = FALSE;
	if (StatsUnitGetBonusValue(ptItem, 16) || StatsUnitGetBonusValue(ptItem, 31))
		fColored = TRUE;
	nDefense = StatsUnitCalcArmorClass(sghSelItem);
	ptControl = UnitGetControlUnit();
	dwSkill = SkillsFindByKey(ptControl, 117);
	if (dwSkill && StatsGetState(ptControl, 101) && D2CommonITEMSIsA(ptItem, 51))
	{
		nDefense += (int)((DWORD)SkillsCalcParamThreeByLevel(SKILL_HOLY_SHIELD, SkillsCalcNodeLevel(ptControl, dwSkill, 1)) * nDefense) / 100;
		fColored = TRUE;
	}
	nLevel = StatsUnitGetValue(ptControl, 12);
	nValue = StatsUnitGetValue(sghSelItem, 214);
	if (nValue)
	{
		ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(214);
#line 2957
		D2ASSERT(ptStats);
		nDefense += nValue * nLevel >> ptStats->perlevelshift;
		fColored = TRUE;
	}
	nValue = StatsUnitGetValue(sghSelItem, 215);
	if (nValue)
	{
		ptStats = (ITEMSTATCOSTTXT *)ItemTblsGetItemStatCost(215);
#line 2967
		D2ASSERT(ptStats);
		nDefense += (nValue * nLevel >> ptStats->perlevelshift) * (int)StatsUnitGetBaseValue(sghSelItem, 31) / 100;
		fColored = TRUE;
	}
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3461));
	D2LangUnicodestrcat(pwszText, pwszF9b);
	SStrPrintf(szNumber, 10, "%i", nDefense);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	if (fColored)
		UIPrependColorCode((WORD *)wszNumber, 3);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteQuantity(UNIT *ptItem, Unicode *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const Unicode *pwszF9b;
	const Unicode *pwszF9e;

	pwszF9b = (const Unicode *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	if (StatsUnitGetValue(ptItem, 70) <= 0 && (int)ITEMSGetTypeMaxStack(ptItem) <= 0)
		return;
	Unicode::strcpy(pwszText, (const Unicode *)D2LangStrGetStringByIndex(3462));
	SStrPrintf(szNumber, 10, "%ld", StatsUnitGetValue(ptItem, 70));
	Unicode::win2Unicode(wszNumber, szNumber, 9);
	Unicode::strcat(pwszText, pwszF9b);
	Unicode::strcat(pwszText, wszNumber);
	Unicode::strcat(pwszText, pwszF9e);
}

static WORD * __fastcall UIInvWriteAttackSpeed(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	const WORD *pwszF9b;
	const WORD *pwszF9e;
	const WORD *pwszF9c;
	int nRate;
	BOOL fColored;
	int nColumn;
	UNIT *ptControl;
	BOOL fThrown;
	int nClass;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	pwszF9c = (const WORD *)D2LangStrGetStringByIndex(3996);
	ptControl = UnitGetControlUnit();
	nRate = ITEMSGetAttackFrames(ptControl, ptItem);
	fColored = FALSE;
	if (StatsUnitGetBonusValue(ptItem, 92) || StatsUnitGetBonusValue(ptItem, 93) || StatsUnitGetBonusValue(ptItem, 94))
		fColored = TRUE;
	if (nRate >= 28)
		nColumn = 5;
	else if (nRate < 10)
		nColumn = 1;
	else
	{
		ptControl = UnitGetPlayer();
		fThrown = (D2CommonITEMSIsA(ptItem, 35) || D2CommonITEMSIsA(ptItem, 27)) ? 1 : 0;
		nColumn = sgaanInvSpeed[nRate - 10][sgaanInvSpeedColumn[ptControl->dwClassId][fThrown]];
	}
	nClass = -1;
	for (int i = 0; i < 14; i++)
	{
		if (D2CommonITEMSIsA(ptItem, sgatInvWeaponClass[i].nType))
		{
			nClass = i;
			break;
		}
	}
	if (nClass >= 0)
	{
		D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(sgatInvWeaponClass[nClass].wString));
		D2LangUnicodestrcat(pwszText, pwszF9b);
		D2LangUnicodestrcat(pwszText, pwszF9c);
		D2LangUnicodestrcat(pwszText, pwszF9b);
	}
	Unicode wszSpeed[256];
	D2LangUnicodestrcpy(wszSpeed, (const WORD *)D2LangStrGetStringByIndex(sgatInvSpeedName[nColumn].wString));
	if (fColored)
		UIPrependColorCode((WORD *)wszSpeed, 3);
	D2LangUnicodestrcat(pwszText, wszSpeed);
	return (WORD *)D2LangUnicodestrcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteSpellLine(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	const WORD *pwszF9b;
	const WORD *pwszF9e;
	DWORD dwValue;
	int nSpell;
	DWORD i;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	nSpell = ptItemStats->spelloffset;
	switch (nSpell)
	{
	case 8:
		D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3471));
		D2LangUnicodestrcat(pwszText, pwszF9e);
		return;
	case 9:
		D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3472));
		D2LangUnicodestrcat(pwszText, pwszF9e);
		return;
	}
	for (i = 0; ; i++)
	{
		if (i >= sgdwInvSpellRows)
			return;
		if (nSpell == (int)sgatInvSpellRow[i].dwSpellOffset)
			break;
	}
	Unicode wszNumber[10];
	if (sgatInvSpellRow[i].field_08)
		dwValue = ITEMSScaleValueByPlayerClass(UnitGetPlayer(), sgatInvSpellRow[i].dwPoints);
	else
		dwValue = ITEMSScaleValueByPlayerClassAlt(UnitGetPlayer(), sgatInvSpellRow[i].dwPoints);
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3470));
	SStrPrintf(szNumber, 10, "%ld", dwValue);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszF9e);
}

static UNIT *__fastcall UIInvFindOwnedSetItem(DWORD dwInventory, DWORD dwCode, DWORD dwClass)
{
	DWORD dwNode;
	DWORD dwStored;
	UNIT *ptOwned;
	BYTE bPage;

	for (dwNode = (DWORD)INVENTORYGetCategoryListHead(dwInventory); dwNode; dwNode = D2CommonINVENTORYNodeGetNext(dwNode))
	{
		ptOwned = (UNIT *)D2CommonINVENTORYNodeGetKeyA(dwNode);
		if (D2CommonITEMSDataGetModType(ptOwned) != 5)
			continue;
		bPage = D2CommonITEMSDataGetPage(ptOwned);
		if (bPage != 0 && bPage != 3 && bPage != 4 && bPage != 255)
			continue;
		dwStored = INVENTORYNodeGetCategory(dwNode);
		if (dwStored != 1 && dwStored != 3 && dwStored != 4)
			continue;
		if (D2CommonITEMSDataGetUniqueOrSetRow(ptOwned) == dwClass && ITEMSGetTypeCode(ptOwned) == dwCode)
			return ptOwned;
	}
	return NULL;
}

static void __fastcall UIInvWriteNamePrice(const WORD *pwszName, WORD *pwszText)
{
	Unicode wszPrice[64] = { 0 };
	const Unicode *pwszF9e;
	DWORD dwPrice;

	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	Unicode::strcpy((Unicode *)pwszText, (const Unicode *)pwszName);
#line 3297
	if (sgInventoryMode == 4 && ITEMSDataTestFlagsDebug(sghSelItem, 4194304))
	{
		Unicode wszEthereal[128];
		Unicode::strcpy(wszEthereal, (const Unicode *)D2LangStrGetStringByIndex(22746));
		Unicode::strcat((Unicode *)pwszText, pwszF9e);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)UIPrependColorCode((WORD *)wszEthereal, 1));
	}
	if (UINPCMenuFormatItemPrice(sghSelItem, sgdwInv100fabe4, &dwPrice, (WORD *)wszPrice, 64))
	{
		if (((WORD *)wszPrice)[0])
			Unicode::strcat((Unicode *)pwszText, pwszF9e);
		Unicode::strcat((Unicode *)pwszText, wszPrice);
	}
	else if (sgInventoryMode != 4)
	{
		Unicode wszNoSale[64];
		Unicode::strcpy(wszNoSale, (const Unicode *)D2LangStrGetStringByIndex(3333));
		Unicode::strcat((Unicode *)pwszText, pwszF9e);
		Unicode::strcat((Unicode *)pwszText, (const Unicode *)UIPrependColorCode((WORD *)wszNoSale, 1));
	}
}

static void __fastcall UIInvWriteGemEffect(Unicode *pwszText)
{
	const Unicode *pwszF9e;

	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
#line 3161
	D2ASSERT(ITEMSIsA(sghSelItem, ITEMTYPE_SOCKETFILLER_TYPE));
	UIModsWriteGemEffectText(sghSelItem, (WORD *)pwszText, 512);
	Unicode::strcat(pwszText, (const Unicode *)D2LangStrGetStringByIndex(21874));
	Unicode::strcat(pwszText, pwszF9e);
}

static void __fastcall UIInvDrawBookDesc(void)
{
	Unicode wszText[1024];
	Unicode wszUnused[512];
	const Unicode *pwszF9e;
	ITEMSTXT *ptItemStats;
	int nWidth;
	int nHeight;

	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
#line 3386
	D2ASSERT(sghSelItem && ITEMSGetType(sghSelItem) == ITEMTYPE_BOOK);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UIInvGetClassId(sghSelItem));
#line 3390
	D2ASSERT(ptItemStats);
	UIInvWriteQuantity(sghSelItem, wszText, ptItemStats);
	if (!sgInventoryMode)
	{
		Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(2203));
		Unicode::strcat(wszText, pwszF9e);
		Unicode::strcat(wszText, (const Unicode *)D2LangStrGetStringByIndex(2206));
		Unicode::strcat(wszText, pwszF9e);
	}
	Unicode wszName[128];
	UIInvWriteItemName(sghSelItem, (WORD *)wszName, 256);
	UIIdentity((DWORD)wszName);
	Unicode::strcat(wszText, wszName);
	Unicode wszLines[1024];
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvWriteNamePrice((const WORD *)wszText, (WORD *)wszLines);
	else
		Unicode::strcpy(wszLines, wszText);
	UIIdentity((DWORD)wszLines);
	D2WinFontGetTextSize(wszLines, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText(wszLines, sgnInvTextX, sgnInvTextY, 0, 0);
	else
		D2WinFontSetHoverText(wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, 0, 0);
}

static void __fastcall UIInvDrawItemDesc(UNIT *ptUnit)
{
	const Unicode *pwszF9e;
	UNIT *ptOwned;
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetMods;
	SETITEMINFO *ptItemInfo;
	DWORD dwInventory;
	DWORD dwClassId;
	BOOL fLevelOk;
	BOOL fStrOk;
	BOOL fDexOk;
	int nLevelColor;
	int nStrColor;
	int nDexColor;
	int nLevel;
	int nPercent;
	int nStrBonus;
	int nDexBonus;
	int nWidth;
	int nHeight;
	int nClass;
	int i;

	nLevelColor = 0;
	nStrColor = 0;
	nDexColor = 0;
	Unicode wszText[1024];
	Unicode wszFinal[2048];
	Unicode wszName[256];
	Unicode wszSetName[256];
	Unicode wszDurability[256];
	Unicode wszLevel[256];
	Unicode wszStr[256];
	Unicode wszDex[256];
	Unicode wszDamage[256];
	Unicode wszBlock[256];
	Unicode wszSmite[256];
	Unicode wszDefense[256];
	Unicode wszLines[1024];
	Unicode wszSpeed[256];
	Unicode wszSetItems[512];
	Unicode wszMods[512];
	Unicode wszItemBonus[512];
	Unicode wszOwner[512];
	Unicode wszClass[256];
	int nClassColor = 0;
	pwszF9e = (const Unicode *)D2LangStrGetStringByIndex(3998);
	dwInventory = ptUnit->ptInventory;
	if (!sgdwInv1013db6c && !sgdwInvPlace || !sghSelItem)
		return;
	if (INVENTORYGetCursorItem(dwInventory))
		return;
	dwClassId = sghSelItem->dwClassId;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(dwClassId);
#line 3483
	D2ASSERT(ptItemStats);
	ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(D2CommonITEMSDataGetUniqueOrSetRow(sghSelItem));
#line 3492
	D2ASSERT(ptSetMods);
	Unicode::strcpy(wszSetName, (const Unicode *)D2LangStrGetStringByIndex(ptSetMods->wNameString));
	Unicode::strcat(wszSetName, pwszF9e);
	D2CommonITEMSTestFitsInventorySpace(sghSelItem, ptUnit, &fStrOk, &fDexOk, &fLevelOk);
	UIInvWriteDurability(sghSelItem, (WORD *)wszDurability, ptItemStats);
	nLevel = ITEMSGetRequiredLevel(sghSelItem, ptUnit);
	if (nLevel > 1)
	{
		if (!fLevelOk)
			nLevelColor = 1;
		UIInvWriteRequiredLevel(wszLevel, nLevel);
	}
	if (D2CommonITEMSIsWeapon(sghSelItem) || D2CommonITEMSIsArmor(sghSelItem))
	{
		nStrBonus = 0;
		nDexBonus = 0;
		nPercent = (int)StatsGetTotalValue(sghSelItem, 91);
		if (nPercent)
		{
			nStrBonus = ptItemStats->reqstr * nPercent / 100;
			nDexBonus = ptItemStats->reqdex * nPercent / 100;
		}
#line 3525
		if (ITEMSDataTestFlagsDebug(sghSelItem, 4194304))
		{
			nStrBonus -= 10;
			nDexBonus -= 10;
		}
		if (ptItemStats->reqstr > 0)
		{
			if (!fStrOk)
				nStrColor = 1;
			UIInvWriteRequiredStrength(wszStr, ptItemStats, nStrBonus);
		}
		if (ptItemStats->reqdex > 0)
		{
			if (!fDexOk)
				nDexColor = 1;
			UIInvWriteRequiredDexterity(wszDex, ptItemStats, nDexBonus);
		}
	}
	Unicode::strcpy(wszLines, (const Unicode *)UIPrependColorCode((WORD *)wszLevel, nLevelColor));
	Unicode::strcat(wszLines, (const Unicode *)UIPrependColorCode((WORD *)wszStr, nStrColor));
	Unicode::strcat(wszLines, (const Unicode *)UIPrependColorCode((WORD *)wszDex, nDexColor));
	nClass = ITEMSGetClassSpecific((DWORD)sghSelItem);
	if (nClass != 7)
	{
		Unicode::strcat(wszClass, (const Unicode *)D2LangStrGetStringByIndex((WORD)(nClass + 20426)));
		Unicode::strcat(wszClass, pwszF9e);
		if (ptUnit->eType == UNIT_PLAYER)
			if (ptUnit->dwClassId != nClass)
				nClassColor = 1;
		Unicode::strcat(wszLines, (const Unicode *)UIPrependColorCode((WORD *)wszClass, nClassColor));
	}
	Unicode::strcat(wszLines, (const Unicode *)UIPrependColorCode((WORD *)wszDurability, 0));
	if (D2CommonITEMSIsWeapon(sghSelItem))
	{
		UIInvWriteAttackSpeed(sghSelItem, (WORD *)wszSpeed, ptItemStats);
		UIPrependColorCode((WORD *)wszSpeed, 0);
		Unicode::strcat(wszLines, wszSpeed);
		if (StatsUnitCalcMinDamage(sghSelItem, FALSE) >= 0)
			if (StatsUnitCalcMaxDamage(sghSelItem, FALSE) >= 0)
			{
				UIInvWriteDamage(sghSelItem, (WORD *)wszDamage, ptItemStats);
				UIPrependColorCode((WORD *)wszDamage, 0);
				Unicode::strcat(wszLines, wszDamage);
			}
	}
	if (D2CommonITEMSIsA(sghSelItem, 51))
	{
		if (ptUnit->eType == UNIT_PLAYER && ptUnit->dwClassId == 3 && (!ITEMSIsClassSpecific((DWORD)sghSelItem) || ITEMSGetClassSpecific((DWORD)sghSelItem) == 3))
		{
			UIInvWriteSmiteDamage(sghSelItem, (WORD *)wszSmite, ptItemStats);
			UIPrependColorCode((WORD *)wszSmite, 0);
			Unicode::strcat(wszLines, wszSmite);
		}
		UIInvWriteBlockChance(sghSelItem, (WORD *)wszBlock, ptItemStats);
		UIPrependColorCode((WORD *)wszBlock, 0);
		Unicode::strcat(wszLines, wszBlock);
	}
	if (D2CommonITEMSIsArmor(sghSelItem))
		if (StatsUnitCalcArmorClass(sghSelItem) > 0)
		{
			UIInvWriteDefense(sghSelItem, (WORD *)wszDefense, ptItemStats);
			UIPrependColorCode((WORD *)wszDefense, 0);
			Unicode::strcat(wszLines, wszDefense);
		}
	UIInvWriteItemName(sghSelItem, (WORD *)wszName, 512);
#line 3618
	if (ITEMSDataTestFlagsDebug(sghSelItem, 256))
		UIPrependColorCode((WORD *)wszName, 1);
	else
		UIPrependColorCode((WORD *)wszName, 2);
	Unicode::strcat(wszLines, wszName);
	wszMods[0] = 0;
#line 3627
	if (ITEMSDataTestFlagsDebug(sghSelItem, 2048))
	{
		Unicode wszFlag[300];

		UIInvWriteSocketed(sghSelItem, wszFlag);
		Unicode::strcpy(wszMods, wszFlag);
	}
	UIModsWriteItemStatLines(sghSelItem, (WORD *)wszMods, 1024, TRUE, NULL);
	wszItemBonus[0] = 0;
	UIModsWriteSetItemLines(ptUnit, sghSelItem, (WORD *)wszItemBonus, 1024);
	wszOwner[0] = 0;
	if (sghSelItem->dwMode == 1)
		UIModsWriteSetBonusLines(ptUnit, sghSelItem, (WORD *)wszOwner, 1024);
	for (i = 0; i < ptSetMods->numitems; i++)
	{
		ptItemInfo = &ptSetMods->items[i];
#line 3661
		D2ASSERT(ptItemInfo);
		ptOwned = UIInvFindOwnedSetItem(dwInventory, ptItemInfo->item, D2CommonITEMSDataGetUniqueOrSetRow(sghSelItem));
		if (ptItemInfo->wItemSuffixString)
		{
			UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(10088), (const Unicode *)D2LangStrGetStringByIndex(ptItemInfo->wItemSuffixString), NULL);
			Unicode::strcat(wszText, pwszF9e);
		}
		if (ptOwned)
			UIPrependColorCode((WORD *)wszText, 2);
		else
			UIPrependColorCode((WORD *)wszText, 1);
		Unicode::strcat(wszSetItems, wszText);
	}
	Unicode::strcpy(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszSetItems, 2));
	Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszSetName, 4));
	if (((WORD *)wszOwner)[0])
	{
		Unicode::strcat(wszText, pwszF9e);
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszOwner, 4));
	}
	Unicode::strcat(wszText, pwszF9e);
	if (((WORD *)wszItemBonus)[0])
		Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszItemBonus, 2));
	Unicode::strcat(wszText, (const Unicode *)UIPrependColorCode((WORD *)wszMods, 3));
	Unicode::strcat(wszText, wszLines);
	if (!sgInventoryMode)
		Unicode::strcpy(wszFinal, wszText);
	else if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
	{
		DWORD dwPrice;
		Unicode wszPrice[64];
		if (UINPCMenuFormatItemPrice(sghSelItem, sgdwInv100fabe4, &dwPrice, (WORD *)wszPrice, 64))
		{
			Unicode::strcpy(wszFinal, wszText);
			if (((WORD *)wszPrice)[0])
				Unicode::strcat(wszFinal, pwszF9e);
			Unicode::strcat(wszFinal, wszPrice);
		}
		else
		{
			Unicode::strcpy(wszFinal, wszText);
			if (sgInventoryMode != 4)
			{
				Unicode wszNoSale[64];
				Unicode::strcpy(wszNoSale, (const Unicode *)D2LangStrGetStringByIndex(3333));
				Unicode::strcat(wszFinal, pwszF9e);
				Unicode::strcat(wszFinal, (const Unicode *)UIPrependColorCode((WORD *)wszNoSale, 1));
			}
		}
	}
	else
		Unicode::strcpy(wszFinal, wszText);
	UIIdentity((DWORD)wszFinal);
	D2WinFontGetTextSize(wszFinal, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText(wszFinal, sgnInvTextX, sgnInvTextY, 0, 1);
	else
		D2WinFontSetHoverText(wszFinal, sgnInvTextLowX, nHeight + sgnInvTextLowY, 0, 1);
}

BOOL __fastcall UIInvThrottleAction(void)
{
	if (!GameGetGameType() || GameGetGameType() == 1)
		return TRUE;
	if (UITradeUpdateGiveUpTimeout())
	{
		UITradeWithdrawAccept();
		return FALSE;
	}
	if (GetTickCount() - sgdwInv1013dae0 > 400) {
		sgdwInv1013dae0 = GetTickCount();
		return TRUE; }
	return FALSE;
}

BOOL __fastcall UIInvTestNotTradeScreen(void)
{
	return sgInventoryMode != 11;
}

static BOOL UIInvTestTakeState(void)
{
	switch (sgInventoryMode)
	{
	case 0: case 1: case 2: case 11: case 12: case 14: case 15: case 19:
		return TRUE;
	case 3: case 4: case 5: case 17:
		return FALSE;
	}
	return FALSE;
}

static BOOL __fastcall UIInvBodyLocOnRArm(UNIT *ptPlayer, DWORD dwInventory, int nLoc)
{
	int nClass;
	UNIT *hCursorItem;
	UNIT *hLoc5;
	UNIT *hLoc4;
	UNIT *hPointer;
	BOOL bResult;

	bResult = FALSE;
	hCursorItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
	hLoc5 = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
	hLoc4 = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
	if (CursorGetState() == 6)
	{
		hPointer = CursorGetHeldItem();
		if (hPointer && hLoc4 && !ItemTestStatListOrPlayerState(hLoc4) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(39, hLoc4->dwId, hPointer->dwId);
			ItemCreateStatList(hLoc4);
			bResult = TRUE;
		}
	}
	else if (CursorGetState() == 8 && hLoc4 && !ItemTestStatListOrPlayerState(hLoc4) && UIInvThrottleAction())
	{
		MsgSendCommandDword(76, hLoc4->dwId);
		ItemCreateStatList(hLoc4);
		bResult = TRUE;
	}
	switch ((DWORD)INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 0))
	{
	case 0:
		if (hCursorItem)
		{
			if (INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 1))
			{
				nClass = ITEMSGetClassSpecific((DWORD)hCursorItem);
				if (nClass == 7 || nClass == (int)ptPlayer->dwClassId)
				{
					UnitSndPlayPlayerEvent(ptPlayer, 19);
					return TRUE;
				}
			}
			UnitSndPlayPlayerEvent(ptPlayer, 18);
		}
		return TRUE;
	case 1:
		if (!ItemTestStatListOrPlayerState(hCursorItem))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(26, hCursorItem->dwId, 4);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	case 2:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(27, hCursorItem->dwId, 4);
			ItemCreateStatList(hLoc5);
			ItemCreateStatList(hCursorItem);
			SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
			bResult = TRUE;
			sgdwInv1013db70 = bResult;
		}
		break;
	case 3:
		if (UIInvTestTakeState())
		{
			if (!ItemTestStatListOrPlayerState(hLoc4))
				if (UIInvThrottleAction())
				{
					MsgSendCommandWord(28, 4);
					ItemCreateStatList(hLoc4);
					bResult = TRUE;
					sgdwInv1013db70 = bResult;
				}
			return bResult;
		}
		if ((int)sgInventoryMode < 19 && hLoc4 && UINPCMenuStartTransaction(ptPlayer, hLoc4, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
		{
			sgInventoryMode = 5;
			CursorSetHeldItem(NULL);
		}
		return bResult;
	case 4:
		if (sgInventoryMode == 4)
		{
			if (hLoc5)
				if (UINPCMenuStartTransaction(ptPlayer, hLoc5, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
				{
					sgInventoryMode = 5;
					CursorSetHeldItem(NULL);
				}
			break;
		}
		if (!ItemTestStatListOrPlayerState(hLoc5))
			if (UIInvThrottleAction())
			{
				MsgSendCommandWord(28, 5);
				ItemCreateStatList(hLoc5);
				bResult = TRUE;
				sgdwInv1013db70 = bResult;
			}
		return bResult;
	case 5:
		if (!ItemTestStatListOrPlayerState(hLoc4))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(29, hCursorItem->dwId, 4);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	case 7:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && !ItemTestStatListOrPlayerState(hLoc4) && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(30, hCursorItem->dwId, 4);
			ItemCreateStatList(hCursorItem);
			ItemCreateStatList(hLoc4);
			ItemCreateStatList(hLoc5);
			bResult = TRUE;
		}
		break;
	case 6:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && UIInvTestNotTradeScreen())
		{
			MsgSendCommandTwoDwords(33, hCursorItem->dwId, hLoc4->dwId);
			ItemCreateStatList(hCursorItem);
			SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
			bResult = TRUE;
		}
		break;
	}
	return bResult;
}

static BOOL __fastcall UIInvBodyLocOnLArm(UNIT *ptPlayer, DWORD dwInventory, int nLoc)
{
	int nClass;
	UNIT *hCursorItem;
	UNIT *hLoc5;
	UNIT *hLoc4;
	UNIT *hPointer;
	BOOL bResult;

	bResult = FALSE;
	hCursorItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
	hLoc5 = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
	hLoc4 = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
	if (CursorGetState() == 6)
	{
		hPointer = CursorGetHeldItem();
		if (hPointer && hLoc5 && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(39, hLoc5->dwId, hPointer->dwId);
			ItemCreateStatList(hLoc5);
			bResult = TRUE;
		}
	}
	else if (CursorGetState() == 8 && hLoc5 && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
	{
		MsgSendCommandDword(76, hLoc5->dwId);
		ItemCreateStatList(hLoc5);
		bResult = TRUE;
	}
	switch ((DWORD)INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 0))
	{
	case 0:
		if (hCursorItem)
		{
			if (INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 1))
			{
				nClass = ITEMSGetClassSpecific((DWORD)hCursorItem);
				if (nClass == 7 || nClass == (int)ptPlayer->dwClassId)
				{
					UnitSndPlayPlayerEvent(ptPlayer, 19);
					return TRUE;
				}
			}
			UnitSndPlayPlayerEvent(ptPlayer, 18);
		}
		return TRUE;
	case 1:
		if (!ItemTestStatListOrPlayerState(hCursorItem))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(26, hCursorItem->dwId, 5);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	case 2:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && !ItemTestStatListOrPlayerState(hLoc4) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(27, hCursorItem->dwId, 5);
			ItemCreateStatList(hLoc4);
			ItemCreateStatList(hCursorItem);
			SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
			bResult = TRUE;
			sgdwInv1013db70 = bResult;
			break;
		}
		break;
	case 3:
		if (UIInvTestTakeState())
		{
			if (!ItemTestStatListOrPlayerState(hLoc5))
				if (UIInvThrottleAction())
				{
					MsgSendCommandWord(28, 5);
					ItemCreateStatList(hLoc5);
					bResult = TRUE;
					sgdwInv1013db70 = bResult;
				}
			return bResult;
		}
		if ((int)sgInventoryMode < 19 && hLoc5 && UINPCMenuStartTransaction(ptPlayer, hLoc5, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
		{
			sgInventoryMode = 5;
			CursorSetHeldItem(NULL);
		}
		return bResult;
	case 4:
		if (sgInventoryMode == 4)
		{
			if (hLoc4)
				if (UINPCMenuStartTransaction(ptPlayer, hLoc4, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
				{
					sgInventoryMode = 5;
					CursorSetHeldItem(NULL);
				}
			break;
		}
		if (!ItemTestStatListOrPlayerState(hLoc4))
			if (UIInvThrottleAction())
			{
				MsgSendCommandWord(28, 4);
				ItemCreateStatList(hLoc4);
				bResult = TRUE;
				sgdwInv1013db70 = bResult;
			}
		return bResult;
	case 5:
		if (!ItemTestStatListOrPlayerState(hLoc5))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(29, hCursorItem->dwId, 5);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	case 7:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && !ItemTestStatListOrPlayerState(hLoc4) && !ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(30, hCursorItem->dwId, 5);
			ItemCreateStatList(hCursorItem);
			ItemCreateStatList(hLoc4);
			ItemCreateStatList(hLoc5);
			bResult = TRUE;
		}
		break;
	case 6:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && UIInvTestNotTradeScreen())
		{
			MsgSendCommandTwoDwords(33, hCursorItem->dwId, hLoc5->dwId);
			ItemCreateStatList(hCursorItem);
			SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
			bResult = TRUE;
		}
		break;
	}
	return bResult;
}

static BOOL __fastcall UIInvBodyLocOnOther(UNIT *ptPlayer, DWORD dwInventory, int nLoc)
{
	int nClass;
	UNIT *hCursorItem;
	UNIT *hItem;
	UNIT *hPointer;
	BOOL bResult;

	bResult = FALSE;
	hCursorItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
	if (CursorGetState() == 6)
	{
		hPointer = CursorGetHeldItem();
		hItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, nLoc);
		if (hPointer && hItem && !ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
		{
			MsgSendCommandTwoDwords(39, hItem->dwId, hPointer->dwId);
			ItemCreateStatList(hItem);
			bResult = TRUE;
		}
	}
	else if (CursorGetState() == 8)
	{
		hItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, nLoc);
		if (hItem && !ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
		{
			MsgSendCommandDword(76, hItem->dwId);
			ItemCreateStatList(hItem);
			bResult = TRUE;
		}
	}
	else switch ((DWORD)INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 0))
	{
	case 0:
		if (hCursorItem)
		{
			if (INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 1))
			{
				nClass = ITEMSGetClassSpecific((DWORD)hCursorItem);
				if (nClass == 7 || nClass == (int)ptPlayer->dwClassId)
				{
					UnitSndPlayPlayerEvent(ptPlayer, 19);
					return TRUE;
				}
			}
			UnitSndPlayPlayerEvent(ptPlayer, 18);
		}
		return TRUE;
	case 1:
		if (!ItemTestStatListOrPlayerState(hCursorItem))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(26, hCursorItem->dwId, (WORD)nLoc);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				sgdwInv1013db70 = TRUE;
				bResult = TRUE;
			}
		break;
	case 3:
		if (UIInvTestTakeState())
		{
			if (UIInvThrottleAction())
			{
				MsgSendCommandWord(28, (WORD)nLoc);
				sgdwInv1013db70 = TRUE;
				bResult = TRUE;
			}
		}
		else if ((int)sgInventoryMode < 19)
		{
			hItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, nLoc);
			if (hItem)
				if (UINPCMenuStartTransaction(ptPlayer, hItem, TRUE, sgnInvPointX, sgnInv1013db10, 0, 0, 0))
				{
					sgInventoryMode = 5;
					CursorSetHeldItem(NULL);
				}
		}
		break;
	case 5:
		if (!ItemTestStatListOrPlayerState(hCursorItem))
			if (UIInvThrottleAction())
			{
				MsgSendCommandTwoDwords(29, hCursorItem->dwId, (WORD)nLoc);
				ItemCreateStatList(hCursorItem);
				SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
				bResult = TRUE;
			}
		break;
	}
	return bResult;
}

static BOOL UIInvTestPointOnGoldButton(int nX, int nY)
{
	return nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217;
}
static void __fastcall UIInvTakeOutsideClick(BOOL fHandled, int nX, int nY, _PARAMS *ptMsg)
{
	if (!fHandled && D2GfxGetResolution() == 2 && !UIPanelTestPointOnBelt(ptMsg) && nY <= gnScreenHeight - 48 && (ScrollGetSplit() != 1 || nX >= gnScreenWidth / 2))
	{
		if (CursorGetState() == 6)
			UISendCursorItemBack();
		if (ScrollGetSplit() != 3 || sgInventoryMode || nX >= gnScreenWidth / 2)
		{
			ptMsg->dwHandled = 1;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			SMsgBreakHandlerChain(ptMsg);
		}
	}
}

void __stdcall UIInvOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	DWORD dwInventory;
	int nX, nY;
	int nLoc;
	BOOL bResult;
	BOOL fIn;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX > gnScreenWidth)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	ptPlayer = UnitGetPlayer();
	UIInvCopyInventoryRows();
	fIn = FALSE;
	dwInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows())
	{
		if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && UIInvTestPointOnGoldButton(nX, nY) && (!sgInventoryMode || sgInventoryMode == 11 || sgInventoryMode == 12 || sgInventoryMode == 15))
		{
			sgdwInv1013dcc8 = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64 && (!sgInventoryMode || sgInventoryMode == 19))
		{
			sgdwInv1013dd1c = 1;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	if (!UIPanelTestPointOnBelt(ptMsg) && nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
		{
			sgdwInv1013dd1c = 1;
			UIChangeState(1, 1, 0);
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		bResult = FALSE;
		if (nX >= sgtPlayerCells.Left && nX <= sgtPlayerCells.Right && nY >= sgtPlayerCells.Top && nY <= sgtPlayerCells.Bottom)
		{
			bResult = UIInvClickGridBox(ptPlayer, dwInventory, nX, nY, ptMsg->dwWParam, &sgtPlayerCells, 0);
			fIn = TRUE;
		}
		else
		{
			for (nLoc = 0; nLoc < 11; nLoc++)
			{
				if (nX >= sgatInvBodyLocs[nLoc].Left && nX <= sgatInvBodyLocs[nLoc].Right && nY >= sgatInvBodyLocs[nLoc].Top && nY <= sgatInvBodyLocs[nLoc].Bottom)
				{
					UNIT *hCursorItem;
					UNIT *hItem;

					hCursorItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
					if (CursorGetState() != 6)
						if (CursorGetState() != 8)
						{
							hItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, nLoc);
							if (UIInvTestSocketItem(hCursorItem, hItem))
							{
								if (!ItemTestStatListOrPlayerState(hCursorItem))
									if (UIInvThrottleAction())
									{
										MsgSendCommandTwoDwords(40, hCursorItem->dwId, hItem->dwId);
										ItemCreateStatList(hCursorItem);
										SoundInstCreateOrReuse(ItemGetSound(hItem), NULL, 0, 0, 0);
										fIn = TRUE;
									}
								bResult = FALSE;
								break;
							}
					}
					bResult = sgapfnInvBodyLoc[nLoc](ptPlayer, dwInventory, nLoc);
					fIn = TRUE;
					break;
				}
			}
			if (!fIn)
				if (GameIsExpansion())
				{
					if (nX >= sgatInvBodyLocs[5].Left && nX <= sgatInvBodyLocs[5].Right && nY >= sgatInvBodyLocs[5].Top - 24 && nY < sgatInvBodyLocs[5].Top || nX >= sgatInvBodyLocs[4].Left && nX <= sgatInvBodyLocs[4].Right && nY >= sgatInvBodyLocs[4].Top - 24 && nY < sgatInvBodyLocs[4].Top)
					{
						ptMsg->dwHandled = 1;
						UIInvSwapWeapons();
						SMsgBreakHandlerChain(ptMsg);
						return;
					}
				}
		}
		ptMsg->dwResult = 0;
		ptMsg->dwHandled = 1;
		if (!bResult)
		{
			if (CursorGetState() == 6)
				UISendCursorItemBack();
			else if (CursorGetState() == 8)
				MsgSendCommandDword(76, (DWORD)-1);
		}
		SMsgBreakHandlerChain(ptMsg);
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
	}
	else
	{
		switch (sgInventoryMode)
		{
		case 11:
			if (nX < sgtTrade2Cells.Left || nX > sgtTrade2Cells.Right || nY < sgtTrade2Cells.Top || nY > sgtTrade2Cells.Bottom)
				break;
			bResult = UIInvClickGridBox(ptPlayer, dwInventory, nX, nY, ptMsg->dwWParam, &sgtTrade2Cells, 2);
			ptMsg->dwResult = 0;
			ptMsg->dwHandled = 1;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
			SMsgBreakHandlerChain(ptMsg);
			if (bResult)
				UITradeWithdrawAccept();
			return;
		case 12:
			{
				int nLeft, nRight, nTop, nBottom;

				if (GameIsExpansion())
				{
					nLeft = sgtBigBankSlots.Left;
					nRight = sgtBigBankSlots.Right;
					nTop = sgtBigBankSlots.Top;
					nBottom = sgtBigBankSlots.Bottom;
				}
				else
				{
					nLeft = sgtInvBankGrid.Left;
					nRight = sgtInvBankGrid.Right;
					nTop = sgtInvBankGrid.Top;
					nBottom = sgtInvBankGrid.Bottom;
				}
				if (nX < nLeft || nX > nRight || nY < nTop || nY > nBottom)
					break;
				if (GameIsExpansion())
					UIInvClickGridBox(ptPlayer, dwInventory, nX, nY, ptMsg->dwWParam, &sgtBigBankSlots, 4);
				else
					UIInvClickGridBox(ptPlayer, dwInventory, nX, nY, ptMsg->dwWParam, &sgtInvBankGrid, 4);
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				sgdwInvPlace = 0;
				sgdwInv1013db6c = 0;
				sghSelItem = NULL;
				sghInv1013db7c = NULL;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
		case 14:
			if (nX < sgtHoradricCubeGridTxt.Left || nX > sgtHoradricCubeGridTxt.Right || nY < sgtHoradricCubeGridTxt.Top || nY > sgtHoradricCubeGridTxt.Bottom)
				break;
			UIInvClickGridBox(ptPlayer, dwInventory, nX, nY, ptMsg->dwWParam, &sgtHoradricCubeGridTxt, 3);
			ptMsg->dwResult = 0;
			ptMsg->dwHandled = 1;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
			SMsgBreakHandlerChain(ptMsg);
			return;
		case 15:
			if (nX < sgtGuildGridInfo.Left || nX > sgtGuildGridInfo.Right || nY < sgtGuildGridInfo.Top || nY > sgtGuildGridInfo.Bottom)
				break;
			{
				DWORD dwRecord;
				DWORD dwVaultInv;
				UNIT *hCursorItem;
				UNIT *hFoundAt;
				int nItemX, nItemY;
				DWORD dwCol, dwRow;

				dwRecord = GuildGetData();
				if (dwRecord)
				{
					dwVaultInv = GuildsGetVaultInventory(dwRecord);
					if (dwVaultInv)
					{
						hCursorItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
						dwCol = (DWORD)(nX - sgtGuildGridInfo.Left) / sgtGuildGridInfo.BoxWidth;
						dwRow = (DWORD)(nY - sgtGuildGridInfo.Top) / sgtGuildGridInfo.BoxHeight;
						if (CursorGetState() != 6)
							if (CursorGetState() != 8)
							{
								if (!hCursorItem)
								{
									UNIT *hItem;

									hItem = (UNIT *)INVENTORYGetItemAt(dwVaultInv, dwCol, dwRow, &nItemX, &nItemY, 10, 0);
									if (hItem && !ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
									{
										MsgSendGuildItemMove(1, hItem->dwId, 0, 0);
										ItemCreateStatList(hItem);
									}
								}
								else
								{
									ITEMSTXT *ptItemStats;
									UNIT *hFound;
									DWORD dwCount;

									ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hCursorItem->dwClassId);
	#line 6323
									D2ASSERT(ptItemStats);
									if (ptItemStats->code != INV_CODE_BOX)
									{
										INVENTORYTestPlaceAt(dwVaultInv, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, 10, &hFound, &dwCount, 0);
										if (dwCount <= 1)
										{
											if (hFound && dwCount == 1)
											{
												UNIT *hSwap = NULL;

												if (ITEMSTestCanStack(hCursorItem, hFound))
												{
													if (UIInvThrottleAction())
													{
														SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
														MsgSendGuildItemPair(2, hCursorItem->dwId, hFound->dwId, 0, 0);
													}
												}
												else if (ITEMSGetType(hCursorItem) == INV_TYPE_16 && ITEMSGetType(hFound) == ITEMTYPE_BOOK && ITEMSDataGetMagicSuffixAt(hCursorItem, 0) == ITEMSDataGetMagicSuffixAt(hFound, 0) && (int)StatsUnitGetValue(hFound, 70) < (int)ITEMSGetTypeMaxStack(hFound))
												{
													if (UIInvThrottleAction())
													{
														SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
														MsgSendGuildItemPair(1, hCursorItem->dwId, hFound->dwId, 0, 0);
													}
												}
												else if (INVENTORYTestSwapAt(dwVaultInv, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, 10, &hSwap, 0, 0) && UIInvThrottleAction())
												{
													SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
													MsgSendGuildItemPair(0, hCursorItem->dwId, hFound->dwId, (BYTE)sgnInvPlaceX, (BYTE)sgnInvPlaceY);
												}
											}
											else
											{
												int nPlaceX, nPlaceY;

												UIInvCalcItemBox(hCursorItem, nX, nY, &sgtGuildGridInfo, &nPlaceX, &nPlaceY);
												if (INVENTORYTestPlaceAt(dwVaultInv, hCursorItem, nPlaceX, nPlaceY, 10, &hFoundAt, &dwCount, 0) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
												{
													MsgSendGuildItemMove(0, hCursorItem->dwId, (BYTE)nPlaceX, (BYTE)nPlaceY);
													ItemCreateStatList(hCursorItem);
													SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
												}
											}
										}
									}
								}
							}
					}
				}
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				sgdwInvPlace = 0;
				sgdwInv1013db6c = 0;
				sghSelItem = NULL;
				sghInv1013db7c = NULL;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
		case 17:
			if (nX < sgtTrophyLayout.Left || nX > sgtTrophyLayout.Right || nY < sgtTrophyLayout.Top || nY > sgtTrophyLayout.Bottom)
				break;
			{
				DWORD dwRecord;
				DWORD dwTrophyInv;
				UNIT *hCursorItem;
				UNIT *hFoundAt;
				int nItemX, nItemY;
				DWORD dwCol, dwRow;

				dwRecord = GuildGetData();
				if (dwRecord)
				{
					dwTrophyInv = GuildsGetTrophyCaseInventory(dwRecord);
					if (dwTrophyInv)
					{
						hCursorItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
						dwCol = (DWORD)(nX - sgtTrophyLayout.Left) / sgtTrophyLayout.BoxWidth;
						dwRow = (DWORD)(nY - sgtTrophyLayout.Top) / sgtTrophyLayout.BoxHeight;
						if (CursorGetState() != 6)
							if (CursorGetState() != 8)
							{
								if (!hCursorItem)
								{
									UNIT *hItem;

									hItem = (UNIT *)INVENTORYGetItemAt(dwTrophyInv, dwCol, dwRow, &nItemX, &nItemY, 11, 0);
									if (hItem && !ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
									{
										MsgSendGuildItemMove(3, hItem->dwId, 0, 0);
										ItemCreateStatList(hItem);
									}
								}
								else
								{
									ITEMSTXT *ptItemStats;
									UNIT *hFound;
									DWORD dwCount;

									ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hCursorItem->dwClassId);
	#line 6461
									D2ASSERT(ptItemStats);
									if (ptItemStats->code != INV_CODE_BOX)
									{
										INVENTORYTestPlaceAt(dwTrophyInv, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, 11, &hFound, &dwCount, 0);
										if (dwCount <= 1)
										{
											if (hFound && dwCount == 1)
											{
												UNIT *hSwap = NULL;

												if (INVENTORYTestSwapAt(dwTrophyInv, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, 11, &hSwap, 0, 0) && ((ITEMSTXT *)ItemTblsGetItemStats(hCursorItem->dwClassId))->code == INV_CODE_EAR && UIInvThrottleAction())
												{
													SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
													MsgSendGuildItemPair(3, hCursorItem->dwId, hFound->dwId, (BYTE)sgnInvPlaceX, (BYTE)sgnInvPlaceY);
												}
											}
											else
											{
												int nPlaceX, nPlaceY;

												UIInvCalcItemBox(hCursorItem, nX, nY, &sgtTrophyLayout, &nPlaceX, &nPlaceY);
												if (INVENTORYTestPlaceAt(dwTrophyInv, hCursorItem, nPlaceX, nPlaceY, 11, &hFoundAt, &dwCount, 0) && ((ITEMSTXT *)ItemTblsGetItemStats(hCursorItem->dwClassId))->code == INV_CODE_EAR && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
												{
													MsgSendGuildItemMove(2, hCursorItem->dwId, (BYTE)nPlaceX, (BYTE)nPlaceY);
													ItemCreateStatList(hCursorItem);
													SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
												}
											}
										}
									}
								}
							}
					}
				}
				ptMsg->dwResult = 0;
				ptMsg->dwHandled = 1;
				sgdwInvPlace = 0;
				sgdwInv1013db6c = 0;
				sghSelItem = NULL;
				sghInv1013db7c = NULL;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
		}
		ptMsg->dwHandled = 0;
	}
	UIInvTakeOutsideClick(fIn, nX, nY, ptMsg);
}

static void __fastcall UIInvCalcItemBox(UNIT *hItem, DWORD dwX, DWORD dwY, INVGRIDTXT *ptGrid, int *pnX, int *pnY)
{
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwCol;
	DWORD dwRow;
	BYTE bWidth;
	BYTE bHeight;
	int n;

#line 5465
	D2ASSERT(hItem);
	dwCol = (dwX - ptGrid->Left) / ptGrid->BoxWidth;
	dwRow = (dwY - ptGrid->Top) / ptGrid->BoxHeight;
	ITEMSGetItemDimensions(hItem, &bWidth, &bHeight);
	GFXUTILUnitGetCelSize(hItem, 0, 0, &dwWidth, &dwHeight);
	if (bWidth % 2 == 0)
		dwCol = ((dwWidth >> 2) - ptGrid->Left + dwX) / ptGrid->BoxWidth;
	if (bWidth == ptGrid->Rows)
		dwCol = ptGrid->Rows >> 1;
	if (bHeight % 2 == 0)
		dwRow = ((dwHeight >> 2) - ptGrid->Top + dwY) / ptGrid->BoxHeight;
	if (bHeight == ptGrid->Cols)
		dwRow = ptGrid->Cols >> 1;
	*pnX = (int)dwCol;
	*pnY = (int)dwRow;
	if (bWidth > 1)
	{
		bWidth >>= 1;
		n = *pnX;
		*pnX = n - bWidth < 0 ? 0 : n - bWidth;
	}
	if (bHeight > 1)
	{
		bHeight >>= 1;
		*pnY = *pnY - bHeight < 0 ? 0 : *pnY - bHeight;
	}
}

static BOOL __fastcall UIInvClickGridBox(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY, DWORD dwKeyFlags, INVGRIDTXT *ptGrid, BYTE bPage)
{
	UNIT *hCursorItem;
	UNIT *hItem;
	UNIT *hPointer;
	ITEMSTXT *ptItemStats;
	DWORD dwRecord;
	DWORD dwCol, dwRow;
	int nItemX, nItemY;
	BOOL fPlayer;
	BOOL bResult;

	bResult = FALSE;
	if (bPage == 255)
	{
#line 5568
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", bPage, __LINE__, D2_THIS_FILE);
		return FALSE;
	}
	hCursorItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
	dwRecord = D2CommonUnitGetInvRecordIndex(ptPlayer, bPage);
	dwCol = (DWORD)(nX - ptGrid->Left) / ptGrid->BoxWidth;
	dwRow = (DWORD)(nY - ptGrid->Top) / ptGrid->BoxHeight;
	if (CursorGetState() == 6)
	{
		hPointer = CursorGetHeldItem();
		hItem = (UNIT *)INVENTORYGetItemAt(dwInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
		if (hPointer && hItem)
		{
			bResult = TRUE;
			if (!ItemTestStatListOrPlayerState(hItem))
			{
				if (ptPlayer == UnitGetPlayer() && bPage != 1 && bPage != 2 && UIInvThrottleAction())
				{
					MsgSendCommandTwoDwords(39, hItem->dwId, hPointer->dwId);
					ItemCreateStatList(hItem);
				}
				else
					bResult = FALSE;
			}
		}
	}
	else if (CursorGetState() == 8)
	{
		hItem = (UNIT *)INVENTORYGetItemAt(dwInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
		if (hItem)
		{
			bResult = TRUE;
			if (!ItemTestStatListOrPlayerState(hItem))
			{
				if (ptPlayer == UnitGetPlayer() && bPage != 1 && bPage != 2 && UIInvThrottleAction())
				{
					MsgSendCommandDword(76, hItem->dwId);
					ItemCreateStatList(hItem);
				}
				else
					bResult = FALSE;
			}
		}
	}
	else
	{
		if (!hCursorItem)
		{
			hItem = (UNIT *)INVENTORYGetItemAt(dwInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
			if (hItem)
			{
				fPlayer = ptPlayer == UnitGetPlayer();
				switch (sgInventoryMode)
				{
				case 0: case 1: case 2: case 11: case 12: case 14: case 15: case 17: case 19:
					if (fPlayer == TRUE)
					{
						if (!ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
						{
							if ((dwKeyFlags & 4) && D2CommonITEMSGetTypeBelt(hItem) && !D2CommonITEMSDataGetPage(hItem))
							{
								MsgSendCommandDword(99, hItem->dwId);
								bResult = TRUE;
								ItemCreateStatList(hItem);
							}
							else
							{
								MsgSendCommandDword(25, hItem->dwId);
								sgdwInv1013db70 = TRUE;
								bResult = TRUE;
								ItemCreateStatList(hItem);
							}
						}
						break;
					}
				case 3: case 4: case 5:
					if ((int)sgInventoryMode < 19 && UINPCMenuStartTransaction(ptPlayer, hItem, fPlayer, nX, nY, 0, 0, 0))
					{
						sgInventoryMode = 5;
						CursorSetHeldItem(NULL);
					}
					break;
				default:
					if ((int)sgInventoryMode < 19 && UINPCMenuStartTransaction(ptPlayer, hItem, fPlayer, nX, nY, 0, 0, 0))
					{
						sgInventoryMode = 5;
						CursorSetHeldItem(NULL);
					}
					break;
				}
			}
		}
		else
		{
			UNIT *hFound;
			DWORD dwCount;
			UNIT *hSwap;
			BOOL fPlace;

			INVENTORYTestPlaceAt(dwInventory, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, dwRecord, &hFound, &dwCount, bPage);
			hSwap = NULL;
			fPlace = TRUE;
			if (dwCount > 1)
			{
				UNIT *hBox = NULL;

				INVENTORYTestSwapAt(dwInventory, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, dwRecord, &hBox, bPage, 1);
				if (hBox && ((ITEMSTXT *)ItemTblsGetItemStats(hBox->dwClassId))->code == INV_CODE_BOX)
				{
					hFound = hBox;
					goto PutInBox;
				}
			}
			if (hFound && dwCount == 1)
			{
				if (ITEMSTestCanStack(hCursorItem, hFound))
				{
					if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && UIInvTestNotTradeScreen() && bPage != 2)
					{
						MsgSendCommandTwoDwords(33, hCursorItem->dwId, hFound->dwId);
						ItemCreateStatList(hCursorItem);
						SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
						bResult = TRUE;
					}
				}
				else if (sgnInvPlaceX >= 0 && sgnInvPlaceY >= 0)
				{
					if (UIInvTestSocketItem(hCursorItem, hFound) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
					{
						MsgSendCommandTwoDwords(40, hCursorItem->dwId, hFound->dwId);
						ItemCreateStatList(hCursorItem);
						SoundInstCreateOrReuse(ItemGetSound(hFound), NULL, 0, 0, 0);
						fPlace = FALSE;
						bResult = TRUE;
					}
					if (ITEMSGetType(hCursorItem) == INV_TYPE_16 && ITEMSGetType(hFound) == ITEMTYPE_BOOK && ITEMSDataGetMagicSuffixAt(hCursorItem, 0) == ITEMSDataGetMagicSuffixAt(hFound, 0) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && UIInvTestNotTradeScreen())
					{
						UISpellselUnbindEmptyScrollKeys();
						MsgSendCommandTwoDwords(41, hCursorItem->dwId, hFound->dwId);
						ItemCreateStatList(hCursorItem);
						SoundInstCreateOrReuse(ItemGetSound(hFound), NULL, 0, 0, 0);
						fPlace = FALSE;
						bResult = TRUE;
					}
					if (((ITEMSTXT *)ItemTblsGetItemStats(hFound->dwClassId))->code == INV_CODE_BOX)
					{
PutInBox:
						if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
						{
							MsgSendCommandTwoDwords(42, hCursorItem->dwId, hFound->dwId);
							ItemCreateStatList(hCursorItem);
							SoundInstCreateOrReuse(ItemGetSound(hFound), NULL, 0, 0, 0);
							bResult = TRUE;
							goto Done;
						}
					}
					if (fPlace)
					{
						if (INVENTORYTestSwapAt(dwInventory, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, dwRecord, &hSwap, bPage, 0) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && bPage != 2)
						{
							MsgSendCommandFourDwords(31, hCursorItem->dwId, hSwap->dwId, (DWORD)sgnInvPlaceX, (DWORD)sgnInvPlaceY);
							ItemCreateStatList(hCursorItem);
							SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
							bResult = TRUE;
						}
					}
				}
			}
			else
			{
				UNIT *hFoundAt;
				DWORD dwCountAt;
				int nPlaceX, nPlaceY;

				if (bPage == 3)
				{
					ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hCursorItem->dwClassId);
#line 5767
					D2ASSERT(ptItemStats);
					if (ptItemStats->code == INV_CODE_BOX)
						return TRUE;
				}
				UIInvCalcItemBox(hCursorItem, (DWORD)nX, (DWORD)nY, ptGrid, &nPlaceX, &nPlaceY);
				if (INVENTORYTestPlaceAt(dwInventory, hCursorItem, nPlaceX, nPlaceY, dwRecord, &hFoundAt, &dwCountAt, bPage) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
				{
					MsgSendCommandFourDwords(24, hCursorItem->dwId, (DWORD)nPlaceX, (DWORD)nPlaceY, bPage);
					ItemCreateStatList(hCursorItem);
					SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
					bResult = TRUE;
				}
			}
		}
Done:
		return bResult;
	}
	return bResult;
}

void __stdcall UIInvOnLButtonUp(_PARAMS *ptMsg)
{
	DWORD dwInventory;
	int nX;
	int nY;

	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (int)(WORD)ptMsg->dwLParam;
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	dwInventory = UnitGetPlayer()->ptInventory;
	if (!UIPanelTestPointOnBelt(ptMsg))
	{
		if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
		{
			UIChangeState(1, 1, 0);
			return;
		}
		INVENTORYGetCursorItem(dwInventory);
	}
	if (sgdwInv1013dcc8 && !sgInventoryMode)
	{
		sgdwInv1013dcc8 = 0;
		if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217 && !sgdwInv1013dcc4)
			UICreateNumberBox(1);
	}
	GameButtonsClear();
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom && !UIPanelTestPointOnBelt(ptMsg))
	{
		ptMsg->dwResult = 0;
		ptMsg->dwHandled = 1;
		SMsgBreakHandlerChain(ptMsg);
	}
}

void __stdcall UIInvOnMouseMove(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	UNIT *hItem;
	UNIT *hHand;
	DWORD dwInventory;
	DWORD dwRecord;
	DWORD dwVaultInv;
	int nX, nY;
	int nLoc;
	BOOL fFound;
	BOOL fTwoHanded;
	BYTE bPage;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (!sgdwInv100fabe0)
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	ptPlayer = UnitGetPlayer();
	UIInvCopyInventoryRows();
	dwInventory = ptPlayer->ptInventory;
	fFound = FALSE;
	if (!UIPanelTestPointOnBelt(ptMsg) && nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		if (nX >= sgtPlayerCells.Left && nX <= sgtPlayerCells.Right && nY >= sgtPlayerCells.Top && nY <= sgtPlayerCells.Bottom)
		{
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			UIInvSelectGridPlace(ptPlayer, dwInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtPlayerCells, 0);
			sgdwInvBodyLoc = 0;
			sgdwInv100fabe4 = 1;
			return;
		}
		for (nLoc = 0; nLoc < 11; nLoc++)
		{
			if (nX >= sgatInvBodyLocs[nLoc].Left && nX <= sgatInvBodyLocs[nLoc].Right && nY >= sgatInvBodyLocs[nLoc].Top && nY <= sgatInvBodyLocs[nLoc].Bottom)
			{
				if (INVENTORYGetCursorItem(dwInventory))
				{
					sgnInvPlaceX = -1;
					sgnInvPlaceY = -1;
					sgdwInv1013db6c = 1;
					sgdwInvBodyLoc = (DWORD)nLoc;
					sghSelItem = NULL;
					sghInv1013db7c = NULL;
				}
				else
				{
					fTwoHanded = INVENTORYTestCanEquipSlot(ptPlayer, dwInventory) == 2;
					hItem = (UNIT *)INVENTORYGetLocSlot(ptPlayer->ptInventory, nLoc);
					if ((nLoc == 4 || nLoc == 5) && fTwoHanded)
					{
						hHand = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
						if (!hHand)
							hHand = (UNIT *)INVENTORYGetLocSlot(ptPlayer->ptInventory, 5);
						if (hHand && hItem && !ITEMSIsA(hHand, 35) && !ITEMSIsA(hItem, 35) && !ITEMSIsA(hHand, 27) && !ITEMSIsA(hItem, 27))
							hItem = hHand;
						if (hHand && !hItem && sgInventoryMode == 4)
							hItem = hHand;
					}
					if (hItem)
					{
						sgdwInv1013db6c = 1;
						if (hItem != sghInv1013db7c)
						{
							sgnInvTextX = (sgatInvBodyLocs[nLoc].Right + sgatInvBodyLocs[nLoc].Left) / 2;
							sgnInvTextY = sgatInvBodyLocs[nLoc].Top;
							sgnInvTextLowX = sgnInvTextX;
							sgnInvTextLowY = sgatInvBodyLocs[nLoc].Bottom;
							sghSelItem = hItem;
							sghInv1013db7c = hItem;
						}
					}
					else
					{
						sgdwInv1013db6c = 0;
						sghSelItem = NULL;
						sghInv1013db7c = NULL;
					}
				}
				fFound = TRUE;
				break;
			}
		}
		if (!fFound)
		{
			sgdwInvBodyLoc = 0;
			ptMsg->dwHandled = 0;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
		sgdwInv100fabe4 = 1;
	}
	else if (sgInventoryMode == 11)
	{
		bPage = sgbInvPage;
		if (nX > sgtInvTrade1Grid.Left && nX < sgtInvTrade1Grid.Right && nY >= sgtInvTrade1Grid.Top && nY <= sgtInvTrade1Grid.Bottom)
		{
			sgbInvPage = 1;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			UIInvSelectGridPlace(ptPlayer, dwInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtInvTrade1Grid, 1);
			fFound = TRUE;
		}
		else if (nX > sgtTrade2Cells.Left && nX < sgtTrade2Cells.Right && nY >= sgtTrade2Cells.Top && nY <= sgtTrade2Cells.Bottom)
		{
			sgbInvPage = 2;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			UIInvSelectGridPlace(ptPlayer, dwInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtTrade2Cells, 2);
			fFound = TRUE;
		}
		sgbInvPage = bPage;
		if (!fFound)
		{
			ptMsg->dwHandled = 0;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
		sgdwInv100fabe4 = 1;
		return;
	}
	else if (sgInventoryMode == 12)
	{
		BYTE bBankPage = sgbInvPage;

		if (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom))
		{
			sgbInvPage = 4;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			if (GameIsExpansion())
				UIInvSelectGridPlace(ptPlayer, dwInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtBigBankSlots, 4);
			else
				UIInvSelectGridPlace(ptPlayer, dwInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtInvBankGrid, 4);
		}
		else
		{
			ptMsg->dwHandled = 0;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
		sgdwInv100fabe4 = 1;
		sgbInvPage = bBankPage;
		return;
	}
	else if (sgInventoryMode == 14)
	{
		bPage = sgbInvPage;
		if (nX >= sgtHoradricCubeGridTxt.Left && nX < sgtHoradricCubeGridTxt.Right && nY >= sgtHoradricCubeGridTxt.Top && nY <= sgtHoradricCubeGridTxt.Bottom)
		{
			sgbInvPage = 3;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			UIInvSelectGridPlace(ptPlayer, dwInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtHoradricCubeGridTxt, 3);
		}
		else
		{
			ptMsg->dwHandled = 0;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
		sgdwInv100fabe4 = 1;
		sgbInvPage = bPage;
		return;
	}
	else if (sgInventoryMode == 15)
	{
		bPage = sgbInvPage;
		if (nX >= sgtGuildGridInfo.Left && nX < sgtGuildGridInfo.Right && nY >= sgtGuildGridInfo.Top && nY <= sgtGuildGridInfo.Bottom && (dwRecord = GuildGetData()) != 0 && (dwVaultInv = GuildsGetVaultInventory(dwRecord)) != 0)
		{
			sgbInvPage = 0;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			UIInvSelectGridPlace(ptPlayer, dwVaultInv, hItem, (DWORD)nX, (DWORD)nY, &sgtGuildGridInfo, 0);
		}
		else
		{
			ptMsg->dwHandled = 0;
			sgdwInvPlace = 0;
			sgdwInv1013db6c = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
		sgbInvPage = bPage;
		return;
	}
	else if (UIGetState(36))
		ptMsg->dwHandled = 0;
	else
	{
		ptMsg->dwHandled = 0;
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		sgdwInv100fabe4 = 0;
	}
}

static void __fastcall UIInvSelectGridPlace(UNIT *ptPlayer, DWORD dwInventory, UNIT *hItem, DWORD dwX, DWORD dwY, INVGRIDTXT *ptGrid, BYTE bPage)
{
	UNIT *hFound;
	DWORD dwRecord;

	DWORD dwCol, dwRow;
	int nItemX, nItemY;
	DWORD dwHeight;
	int n;

	dwRecord = D2CommonUnitGetInvRecordIndex(ptPlayer, bPage);
	dwCol = (dwX - ptGrid->Left) / ptGrid->BoxWidth;
	dwRow = (dwY - ptGrid->Top) / ptGrid->BoxHeight;
	if (hItem)
	{
		DWORD dwWidth;
		BYTE bWidth;
		BYTE bHeight;
		ITEMSGetItemDimensions(hItem, &bWidth, &bHeight);
		GFXUTILUnitGetCelSize(hItem, 0, 0, &dwWidth, &dwHeight);
		if (bWidth % 2 == 0)
			dwCol = ((dwWidth >> 2) - ptGrid->Left + dwX) / ptGrid->BoxWidth;
		if (bWidth == ptGrid->Rows)
			dwCol = ptGrid->Rows >> 1;
		if (bHeight % 2 == 0)
			dwRow = ((dwHeight >> 2) - ptGrid->Top + dwY) / ptGrid->BoxHeight;
		if (bHeight == ptGrid->Cols)
			dwRow = ptGrid->Cols >> 1;
		if (bWidth > 1)
		{
			n = (int)dwCol - (bWidth >> 1);
			if (n < 0)
				n = 0;
			dwCol = (DWORD)n;
			if ((int)(bWidth + dwCol) > (int)ptGrid->Rows)
				return;
		}
		if (bHeight > 1)
		{
			n = (int)dwRow - (bHeight >> 1);
			if (n < 0)
				n = 0;
			dwRow = (DWORD)n;
			if ((int)(bHeight + dwRow) > (int)ptGrid->Cols)
				return;
		}
		sgnInvPlaceY = (int)dwRow;
		sgnInvPlaceX = (int)dwCol;
		sgdwInvPlace = 1;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		return;
	}
	{
		int nUnitX, nUnitY;
		BYTE bWidth;
		BYTE bHeight;

		hFound = (UNIT *)INVENTORYGetItemAt(dwInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
		if (hFound)
		{
			sgdwInvPlace = 1;
			if (hFound != sghInv1013db7c)
			{
				ITEMSGetItemDimensions(hFound, &bWidth, &bHeight);
				nUnitX = (int)D2CommonUnitGetX(hFound);
				nUnitY = (int)D2CommonUnitGetY(hFound);
				sgnInvTextX = (bWidth * ptGrid->BoxWidth) / 2 + ptGrid->BoxWidth * nUnitX + ptGrid->Left;
				sgnInvTextY = ptGrid->BoxHeight * nUnitY + ptGrid->Top;
				sgnInvTextLowX = sgnInvTextX;
				sgnInvTextLowY = (bHeight + nUnitY) * ptGrid->BoxHeight + ptGrid->Top;
				sghSelItem = hFound;
				sghInv1013db7c = hFound;
			}
		}
		else
		{
			sgdwInvPlace = 0;
			sghSelItem = NULL;
			sghInv1013db7c = NULL;
		}
	}
}

void __stdcall UIInvOnRButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	DWORD dwInventory;
	UNIT *hItem;
	int nX, nY;
	int i;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	ptPlayer = UnitGetPlayer();
	UIInvCopyInventoryRows();
	dwInventory = ptPlayer->ptInventory;
	if (UIPanelTestPointOnBelt(ptMsg))
		return;
	if (nX < sgtInvPlayerBox.Left || nX >= sgtInvPlayerBox.Right || nY < sgtInvPlayerBox.Top || nY > sgtInvPlayerBox.Bottom)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	if (nX < sgtPlayerCells.Left || nX > sgtPlayerCells.Right || nY < sgtPlayerCells.Top || nY > sgtPlayerCells.Bottom)
		ptMsg->dwHandled = 0;
	else if (UIInvUseItemAt(ptPlayer, dwInventory, nX, nY, 0))
	{
		if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
		{
			for (i = 0; i < 4; i++)
				sgatInvTabs[i].dwPressed = 0;
			sgInventoryMode = 1;
			ptPlayer = UnitGetPlayer();
			dwInventory = ptPlayer->ptInventory;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			CursorSetHeldItem(hItem);
		}
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (sgInventoryMode)
	{
		if (CursorGetState() == 6)
			UISendCursorItemBack();
		else if (CursorGetState() == 8)
			MsgSendCommandDword(76, (DWORD)-1);
		else if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
		{
			for (i = 0; i < 4; i++)
				sgatInvTabs[i].dwPressed = 0;
			sgInventoryMode = 1;
			ptPlayer = UnitGetPlayer();
			dwInventory = ptPlayer->ptInventory;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			CursorSetHeldItem(hItem);
		}
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (CursorGetState() == 6)
		UISendCursorItemBack();
	else if (CursorGetState() == 8)
		MsgSendCommandDword(76, (DWORD)-1);
	return;
}

static BOOL __fastcall UIInvUseItemAt(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY, BYTE bPage)
{
	DWORD dwRecord;
	DWORD dwCol, dwRow;
	int nItemX, nItemY;
	DWORD dwPlayerX, dwPlayerY;
	UNIT *hItem;
	DWORD dwClassId;
	ITEMSTXT *ptItemStats;

	dwRecord = D2CommonUnitGetInvRecordIndex(ptPlayer, bPage);
	if (!bPage)
	{
		dwCol = (DWORD)(nX - sgtPlayerCells.Left) / sgtPlayerCells.BoxWidth;
		dwRow = (DWORD)(nY - sgtPlayerCells.Top) / sgtPlayerCells.BoxHeight;
	}
	else if (GameIsExpansion())
	{
		dwCol = (DWORD)(nX - sgtBigBankSlots.Left) / sgtBigBankSlots.BoxWidth;
		dwRow = (DWORD)(nY - sgtBigBankSlots.Top) / sgtBigBankSlots.BoxHeight;
	}
	else
	{
		dwCol = (DWORD)(nX - sgtInvBankGrid.Left) / sgtInvBankGrid.BoxWidth;
		dwRow = (DWORD)(nY - sgtInvBankGrid.Top) / sgtInvBankGrid.BoxHeight;
	}
	hItem = (UNIT *)INVENTORYGetItemAt(dwInventory, dwCol, dwRow, &nItemX, &nItemY, dwRecord, bPage);
	if (hItem)
	{
		if (!INVENTORYGetCursorItem(dwInventory) && ITEMSTestTypeTransmogrify(hItem))
		{
			if (!ItemTestStatListOrPlayerState(hItem))
			{
				MsgSendCommandDword(76, hItem->dwId);
				ItemCreateStatList(hItem);
				return TRUE;
			}
		}
		else if (ITEMSGetTypeUseable(hItem))
		{
			dwPlayerX = D2CommonUnitGetX(ptPlayer);
			dwPlayerY = D2CommonUnitGetY(ptPlayer);
			if (!ItemTestStatListOrPlayerState(hItem) && UIInvThrottleAction())
			{
				MsgSendCommandThreeDwords(32, hItem->dwId, dwPlayerX, dwPlayerY);
				ItemCreateStatList(hItem);
				SoundInstCreateOrReuse(ItemGetSoundRemapped(hItem), NULL, 0, 0, 0);
				sgdwInvPlace = 0;
				return TRUE;
			}
		}
		else if (ITEMSGetTypeUnique(hItem))
		{
			dwClassId = hItem->dwClassId;
			ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(dwClassId);
			if (ptItemStats->code == 544436852 || ptItemStats->code == 544435042 || ptItemStats->code == 543452002)
				UITextOpenScroll(hItem, ptItemStats);
			return TRUE;
		}
	}
	return FALSE;
}

void __fastcall UIInvClearDescAndSelection(void)
{
	sgnInvTextX = -1;
	sgnInvTextY = -1;
	sgnInvTextLowX = -1;
	sgnInvTextLowY = -1;
	sgnInvPlaceX = -1;
	sgnInvPlaceY = -1;
	sgdwInvPlace = 0;
	sgdwInv1013db6c = 0;
	sghSelItem = NULL;
	sghInv1013db7c = NULL;
}

static void __fastcall UIInvSelectNPCTradePage(BYTE bPage)
{
	int anCount[5];
	DWORD dwId;
	UNIT *ptNpc;
	DWORD hItem;
	BYTE bItemPage;
	int nTries;
	int i;

	if (bPage >= 5)
		bPage = 0;
	if (sgdwInv1013db8c)
		return;
	if (!(!UINPCMenuGetActiveId(&dwId)))
	{
		ptNpc = UnitGetFromId(dwId, 1);
		if (!ptNpc)
			return;
		if (!ptNpc->ptInventory)
			return;
		hItem = (DWORD)INVENTORYGetCategoryListHead(ptNpc->ptInventory);
		for (i = 0; i < 5; i++)
			anCount[i] = 0;
		while (hItem)
		{
			bItemPage = D2CommonITEMSDataGetPage(D2CommonINVENTORYNodeGetKeyA(hItem));
			if (bItemPage < 5)
				anCount[bItemPage]++;
			hItem = D2CommonINVENTORYNodeGetNext(hItem);
		}
		nTries = 0;
		sgbInvPage = bPage;
			for (i = 0; i < sgnInvTabs; i++)
		{
			sgatInvTab[i].dwSelected = 0;
			sgatInvTab[i].dwEnabled = anCount[i] != 0;
		}
		if (!anCount[bPage])
		{
			do
			{
				sgbInvPage++;
				nTries++;
				if (sgbInvPage > sgbNPCMaxPages || sgbInvPage == 255)
					sgbInvPage = 0;
			} while (!anCount[sgbInvPage] && nTries < 4); }
		sgatInvTab[sgbInvPage].dwSelected = 1;
		return; }
	return;
}

void __fastcall UIInvCloseNPCTrade(void)
{
	sgInventoryMode = 0;
	sgbInvPage = 0;
	sgdwInv1013dcc8 = 0;
	sgnInvPointX = 0;
	sgnInv1013db10 = 0;
	if (sghInv6fbf69fc)
	{
		ArchiveFreeCel(sghInv6fbf69fc);
		sghInv6fbf69fc = NULL;
	}
	sgdwInv1013dae0 = 0;
}

#define INV_SET_BUY_TAB(nTab) \
	do \
	{ \
		sgatInvTabs[nTab].wString = 3335; \
		sgatInvTabs[nTab].dwInventoryMode = 2; \
		sgatInvTabs[nTab].dwCursorFrame = 3; \
		sgatInvTabs[nTab].wFrame = 2; \
		sgatInvTabs[nTab].dwEnabled = 1; \
	} while (0)

#define INV_SET_SELL_TAB(nTab) \
	do \
	{ \
		sgatInvTabs[nTab].wString = 3336; \
		sgatInvTabs[nTab].dwInventoryMode = 3; \
		sgatInvTabs[nTab].dwCursorFrame = 4; \
		sgatInvTabs[nTab].wFrame = 4; \
		sgatInvTabs[nTab].dwEnabled = 1; \
	} while (0)

#define INV_SET_REPAIR_TAB(nTab) \
	do \
	{ \
		sgatInvTabs[nTab].wString = 3338; \
		sgatInvTabs[nTab].dwInventoryMode = 4; \
		sgatInvTabs[nTab].dwCursorFrame = 1; \
		sgatInvTabs[nTab].wFrame = 6; \
		sgatInvTabs[nTab].dwEnabled = 1; \
	} while (0)

#define INV_SET_REPAIR_ALL_TAB(nTab) \
	do \
	{ \
		sgatInvTabs[nTab].wString = 10094; \
		sgatInvTabs[nTab].dwInventoryMode = 1; \
		sgatInvTabs[nTab].dwCursorFrame = 8; \
		sgatInvTabs[nTab].wFrame = 18; \
		sgatInvTabs[nTab].dwEnabled = 1; \
	} while (0)

#define INV_SET_CLOSE_TAB(nTab) \
	do \
	{ \
		sgatInvTabs[nTab].dwEnabled = 1; \
		sgatInvTabs[nTab].wString = 4144; \
		sgatInvTabs[nTab].dwInventoryMode = 9; \
		sgatInvTabs[nTab].wFrame = 10; \
	} while (0)

static void UIInvSetNPCTradeTabs(void)
{
	DWORD dwGamble;
	DWORD dwId;
	UNIT *ptNpc;
	int nTab;
	int i;

	dwGamble = UINPCMenuIsGamble();
	if (!UINPCMenuGetActiveId(&dwId))
		return;
	ptNpc = UnitGetFromId(dwId, 1);
	if (!ptNpc)
		return;
	nTab = 0;
	if (dwGamble)
	{
		sgbNPCMaxPages = 1;
		INV_SET_BUY_TAB(nTab);
		nTab++;
		INV_SET_SELL_TAB(nTab);
		nTab++;
		UIInvClearTab(nTab);
		nTab++;
		INV_SET_CLOSE_TAB(nTab);
		nTab++;
	}
	else
	{
		switch ((int)ptNpc->dwClassId)
		{
		case 147:
		case 148:
		case 177:
		case 199:
		case 202:
		case 252:
		case 254:
		case 255:
		case 405:
		case 512:
		case 513:
			sgbNPCMaxPages = 3;
			INV_SET_BUY_TAB(nTab);
			nTab++;
			INV_SET_SELL_TAB(nTab);
			nTab++;
			UIInvClearTab(nTab);
			nTab++;
			INV_SET_CLOSE_TAB(nTab);
			nTab++;
			break;
		case 154:
		case 178:
		case 253:
		case 257:
		case 511:
			sgbNPCMaxPages = 3;
			INV_SET_BUY_TAB(nTab);
			nTab++;
			INV_SET_SELL_TAB(nTab);
			nTab++;
			INV_SET_REPAIR_TAB(nTab);
			nTab++;
			if (GameIsExpansion())
				INV_SET_REPAIR_ALL_TAB(nTab);
			else
				INV_SET_CLOSE_TAB(nTab);
			nTab++;
			break;
		default:
			sgnInvPageTabs = 0;
			return;
		}
	}
	sgnInvPageTabs = nTab;
	sgnInvPageTabRow = nTab - 1;
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
}

void __fastcall UIInvOpenNPCTrade(void)
{
	DWORD dwId2;
	UNIT *ptNpc;
	BOOL fTick;
	int i;

	sgnInv1013dbc8 = -1;
	sgbInvPage = 0;
	sgdwInv1013dcc8 = 0;
	sgdwInv1013d9f8 = 0;
	int nTabs = sgnInvTabs;
	for (i = 0; i < nTabs; i++)
	{
		sgatInvTab[i].dwSelected = 0;
		sgatInvTab[i].dwEnabled = 0;
	}
	sgdwInv1013db70 = 0;
	sgInventoryMode = 1;
	UIInvSetNPCTradeTabs();
	if (!UINPCMenuGetActiveId(&dwId2))
		return;
	ptNpc = UnitGetFromId(dwId2, 1);
	fTick = FALSE;
	if (ptNpc)
	{
		switch (ptNpc->dwClassId)
		{
		case 154:
		case 511:
			fTick = TRUE;
			sgbInvPage = 1;
			break;
		case 148:
		case 177:
		case 178:
		case 202:
		case 252:
		case 253:
		case 255:
		case 257:
		case 405:
		case 513:
			fTick = TRUE;
			sgbInvPage = 3;
			break;
		case 147:
		case 512:
			fTick = TRUE;
			sgbInvPage = 0;
			break;
		}
	}
	UIInvSelectNPCTradePage(sgbInvPage);
	if (fTick)
		sgdwInv1013db8c = GetTickCount() + 500;
}

void __fastcall UIInvSetNPCPageRefresh(UNIT *hUnit)
{
	sgdwInv1013db94 = 1;
}

void __fastcall UIInvSetUseItemMode(void)
{
	sgbInvPage = 0;
	sgInventoryMode = 19;
}

void __fastcall UIInvEndBuySellVerify(void)
{
	int i;

	if (sgInventoryMode != BUYSELL_VERIFY)
		ErrorManagerLog("Inventory mode is %d\n", sgInventoryMode);
#line 7863
	D2ASSERT(sgInventoryMode == BUYSELL_VERIFY);
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
}

void __fastcall UIInvSetBuySellWaitingChecked(void)
{
	D2ASSERT(sgInventoryMode == BUYSELL_VERIFY);
	sgInventoryMode = BUYSELL_WAITING_FOR_RESULTS;
}

void __fastcall UIInvSetBuySellWaiting(void)
{
	sgInventoryMode = BUYSELL_WAITING_FOR_RESULTS;
}

void __fastcall UIInvEndBuySellWaiting(void)
{
	int i;

#line 7890
	D2ASSERT(sgInventoryMode == BUYSELL_WAITING_FOR_RESULTS);
	sgnInv1013dbc8 = -1;
	for (i = 0; i < sgnInvPageTabs; i++)
	{
		if (sgatInvTabs[i].dwPressed)
		{
			sgnInv1013dbc8 = i;
			break;
		}
	}
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
}

void __fastcall UIInvSetBuySellDisplaying(void)
{
#line 7911
	D2ASSERT(sgInventoryMode == BUYSELL_WAITING_FOR_RESULTS);
	sgInventoryMode = BUYSELL_DISPLAYING_RESULTS;
}

void __fastcall UIInvEndBuySellDisplaying(void)
{
	int i;

#line 7917
	D2ASSERT(sgInventoryMode == BUYSELL_DISPLAYING_RESULTS);
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
}

static BOOL UIInvCursorOnButton(int nX, int nY)
{
	int nCursorX, nCursorY;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	return nCursorX >= nX && nCursorX <= nX + 20 && nCursorY >= nY - 18 && nCursorY <= nY;
}

static void __fastcall UIInvClearTab(int nTab)
{
	sgatInvTabs[nTab].wString = 0;
	sgatInvTabs[nTab].dwInventoryMode = 1;
	sgatInvTabs[nTab].dwCursorFrame = 1;
	sgatInvTabs[nTab].wFrame = 0;
	sgatInvTabs[nTab].dwEnabled = 0;
}

DWORD __fastcall UIInvDrawGoldButton(int nKind)
{
	D2CELCONTEXT tCelContext;
	char szNumber[20];
	DWORD dwFont;
	DWORD dwGold;
	DWORD dwRecord;
	int nNumberX;
	int nNumberY;
	int nButtonX, nButtonY;
	int nCelX;
	int nWidth;
	BOOL fDown;
	DWORD dwColor;
	const WORD *pwszText;
	int nTextWidth;

	dwFont = D2WinFontSet(1);
	Unicode wszText[60];
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	switch (nKind)
	{
	case 1:
		dwGold = StatsUnitGetValue(UnitGetPlayer(), 14);
		nNumberX = gnScreenWidth - gnUiPanelX - 212;
		nNumberY = gnScreenHeight + gnUiPanelY - 72;
		nButtonX = gnScreenWidth - gnUiPanelX - 237;
		nButtonY = gnScreenHeight + gnUiPanelY - 69;
		nWidth = 89;
		fDown = sgdwInv1013dcc8 != 0;
		break;
	case 0:
		dwGold = StatsUnitGetValue(UnitGetPlayer(), 15);
		nNumberX = gnUiPanelX + 165;
		if (GameIsExpansion())
		{
			nNumberY = gnScreenHeight + gnUiPanelY - 440;
			nButtonY = gnScreenHeight + gnUiPanelY - 438;
		}
		else
		{
			nNumberY = gnScreenHeight + gnUiPanelY - 244;
			nButtonY = gnScreenHeight + gnUiPanelY - 242;
		}
		nButtonX = gnUiPanelX + 73;
		nWidth = 77;
		fDown = sgdwInv1013dccc != 0;
		if (GameIsExpansion())
		{
			if (UIInvCursorOnButton(gnUiPanelX + 73, gnScreenHeight + gnUiPanelY - 438))
				D2WinFontSetHoverText(D2LangStrGetStringByIndex(4124), gnUiPanelX + 53, gnScreenHeight + gnUiPanelY - 458, 0, 0);
		}
		else
		{
			if (UIInvCursorOnButton(gnUiPanelX + 73, gnScreenHeight + gnUiPanelY - 242))
				D2WinFontSetHoverText(D2LangStrGetStringByIndex(4124), gnUiPanelX + 53, gnScreenHeight + gnUiPanelY - 262, 0, 0);
		}
		break;
	case 3:
		StatsUnitGetValue(UnitGetPlayer(), 15);
		StatsUnitGetValue(UnitGetPlayer(), 14);
		nNumberY = gnScreenHeight - 223;
		nButtonX = 213;
		nButtonY = gnScreenHeight - 297;
		nWidth = 77;
		fDown = sgdwGuildStone1013d870 != 0;
		break;
	case 4:
		dwRecord = GuildGetData();
		if (dwRecord)
			dwGold = GuildsGetCounterA(dwRecord);
		else
			dwGold = 0;
		nNumberX = gnUiPanelX + 165;
		nNumberY = gnScreenHeight + gnUiPanelY - 318;
		nButtonX = gnUiPanelX + 50;
		nButtonY = gnScreenHeight + gnUiPanelY - 316;
		nWidth = 77;
		fDown = sgdwInv1013dce8 != 0;
		break;
	default:
		dwGold = StatsUnitGetValue(UnitGetPlayer(), 15);
		nWidth = 77;
		nNumberX = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(3315)) + gnUiPanelX + 21;
		nButtonX = 0;
		nButtonY = 0;
		fDown = FALSE;
		nNumberY = gnScreenHeight + gnUiPanelY - 106;
		break;
	}
	if (nKind != 3)
	{
		Unicode wszNumber[20];
		SStrPrintf(szNumber, 20, "%d", dwGold);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 19);
		if (nKind == 2)
			nNumberX = gnUiPanelX - (int)D2WinFontGetTextWidth(wszNumber) + 198;
		D2WinFontDrawText(wszNumber, nNumberX, nNumberY, 0, 0);
	}
	nCelX = nButtonX;
	switch (nKind)
	{
	case 1:
		if (sgdwInv1013dcc8)
			nButtonY++;
		tCelContext.hCelFile = sghInvGoldButton;
		tCelContext.dwFrame = (DWORD)fDown;
		D2GfxScaleDrawCel(&tCelContext, nCelX + 1, nButtonY - 2, -1, 5, 0);
		break;
	case 0:
		if (sgdwInv1013dccc)
			nButtonY++;
		tCelContext.hCelFile = sghInvGoldButton;
		tCelContext.dwFrame = (DWORD)fDown;
		D2GfxScaleDrawCel(&tCelContext, nCelX + 2, nButtonY - 2, -1, 5, 0);
		break;
	case 3:
		if (sgdwGuildStone1013d870)
			nButtonY++;
		tCelContext.hCelFile = UIPartyGetGoldButtonCel();
		tCelContext.dwFrame = (DWORD)fDown;
		D2GfxScaleDrawCel(&tCelContext, nCelX + 1, nButtonY - 2, -1, 5, 0);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(1670);
		nTextWidth = D2WinFontGetTextWidth(pwszText);
		D2WinFontDrawText(pwszText, nWidth / 2 - nTextWidth / 2 + nCelX, nButtonY + 1, 0, 0);
		break;
	case 4:
		if (sgdwInv1013dce8)
		{
			dwColor = 4;
			nButtonY++;
		}
		else
			dwColor = 0;
		tCelContext.hCelFile = sghInvGoldButton;
		tCelContext.dwFrame = (DWORD)fDown;
		nCelX++;
		D2GfxScaleDrawCel(&tCelContext, nCelX, nButtonY - 2, -1, 5, 0);
		D2WinFontDrawText(D2LangStrGetStringByIndex(4124), nCelX, nButtonY - 3, dwColor, 0);
		break;
	default:
		D2WinFontDrawText(D2LangStrGetStringByIndex(3315), gnUiPanelX + 21, nNumberY, 0, 0);
		break;
	}
	return D2WinFontSet(dwFont);
}

void __stdcall UIInvNPCTradeOnRButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	UNIT *ptNpc;
	DWORD dwInventory;
	DWORD dwKind;
	int nX, nY;
	int i;

	ptPlayer = UnitGetPlayer();
	if (GameGetLeave() || !ptPlayer || UnitTestNoControlUnitOrDead())
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX >= sgtPlayerCells.Left && nX <= sgtPlayerCells.Right && nY >= sgtPlayerCells.Top && nY <= sgtPlayerCells.Bottom)
	{
		UIInvOnRButtonDown(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
		return;
	if (CursorGetState() == 6)
		UISendCursorItemBack();
	else if (CursorGetState() == 8)
		MsgSendCommandDword(76, (DWORD)-1);
	else if (!INVENTORYGetCursorItem(ptPlayer->ptInventory))
	{
		if (sgInventoryMode == 1 || sgInventoryMode == 2)
		{
			if (nX >= 0 && nX <= sgtInvPlayerBox.Left && nY >= 0 && nY <= sgtInvPlayerBox.Bottom)
			{
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				if (nX >= sgtStoreSlotsInfo.Left && nX <= sgtStoreSlotsInfo.Right && nY >= sgtStoreSlotsInfo.Top && nY <= sgtStoreSlotsInfo.Bottom)
				{
					if (sghSelItem)
					{ DWORD dwId;
						if (UINPCMenuGetActiveId(&dwId))
						{
							ptNpc = UnitGetFromId(dwId, 1);
							if (ptNpc)
							{
								DWORD dwKeyFlags = ptMsg->dwWParam;

								if (sghSelItem && UINPCMenuStartTransaction(ptNpc, sghSelItem, FALSE, nX, nY, dwKeyFlags, 1, 0))
									CursorSetHeldItem(NULL);
							}
							else
							{
								for (i = 0; i < 4; i++)
									sgatInvTabs[i].dwPressed = 0;
								sgInventoryMode = 1;
								dwInventory = UnitGetPlayer()->ptInventory;
								CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
							}
						}
						else
						{
							for (i = 0; i < 4; i++)
								sgatInvTabs[i].dwPressed = 0;
							sgInventoryMode = 1;
							dwInventory = UnitGetPlayer()->ptInventory;
							CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
						}
					}
					else if (sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 4 || sgInventoryMode == 3)
					{
						dwInventory = UnitGetPlayer()->ptInventory;
						if (!INVENTORYGetCursorItem(dwInventory))
						{
							dwKind = CursorGetState();
							if (dwKind == 7 || dwKind == 1 || dwKind == 4)
							{
								for (i = 0; i < 4; i++)
									sgatInvTabs[i].dwPressed = 0;
								sgInventoryMode = 1;
								dwInventory = UnitGetPlayer()->ptInventory;
								CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
							}
						}
					}
				}
				else if (sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 4 || sgInventoryMode == 3)
				{
					dwInventory = UnitGetPlayer()->ptInventory;
					if (!INVENTORYGetCursorItem(dwInventory))
					{
						dwKind = CursorGetState();
						if (dwKind == 7 || dwKind == 1 || dwKind == 4)
						{
							for (i = 0; i < 4; i++)
								sgatInvTabs[i].dwPressed = 0;
							sgInventoryMode = 1;
							dwInventory = UnitGetPlayer()->ptInventory;
							CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
						}
					}
				}
			}
		}
		else if (sgInventoryMode == 14)
		{
			if (nX >= sgtHoradricCubeGridTxt.Left && nX < sgtHoradricCubeGridTxt.Right && nY >= sgtHoradricCubeGridTxt.Top && nY <= sgtHoradricCubeGridTxt.Bottom)
				UnitSndPlayPlayerEvent(ptPlayer, 18);
		}
		else if (sgInventoryMode == 12 && (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom)))
		{
			if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
				UIInvOnRButtonDown(ptMsg);
			else if (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom))
				UIInvUseItemAt(ptPlayer, ptPlayer->ptInventory, nX, nY, 4);
			else
				UnitSndPlayPlayerEvent(ptPlayer, 18);
		}
		else if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
		{
			for (i = 0; i < 4; i++)
				sgatInvTabs[i].dwPressed = 0;
			sgInventoryMode = 1;
			dwInventory = UnitGetPlayer()->ptInventory;
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
		}
	}
	else if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
	{
		for (i = 0; i < 4; i++)
			sgatInvTabs[i].dwPressed = 0;
		sgInventoryMode = 1;
		dwInventory = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvNPCTradeOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 1 && sgInventoryMode != 2 && sgInventoryMode != 3 && sgInventoryMode != 4 && sgInventoryMode != 9)
		return;
	if (UIGetStateUnchecked(5))
		return;
	sgfInvNpcRowsCopied = FALSE;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	sgdwInv1013dd28 = 0;
	UINPCMenuClosePanelAndEnd();
	sgnInvPointX = 0;
	sgnInv1013db10 = 0;
	UIInvClearDescAndSelection();
}

void __stdcall UIInvNPCTradeOnMouseMove(_PARAMS *ptMsg)
{
	UNIT *ptNpc;
	DWORD dwNpcInv;
	DWORD dwId;
	int nX, nY;

	if (sgInventoryMode && sgInventoryMode != 1 && sgInventoryMode != 3 && sgInventoryMode != 2 && sgInventoryMode != 4)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (CursorGetHeldItem() && nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= sgtNpcBox.Top && nY <= sgtNpcBox.Bottom)
		return;
	if (sgInventoryMode && UINPCMenuGetActiveId(&dwId))
	{
		ptNpc = UnitGetFromId(dwId, 1);
		if (ptNpc)
		{
			dwNpcInv = ptNpc->ptInventory;
			if (nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= sgtNpcBox.Top && nY <= sgtNpcBox.Bottom)
			{
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				if (nX >= sgtStoreSlotsInfo.Left && nX <= sgtStoreSlotsInfo.Right && nY >= sgtStoreSlotsInfo.Top && nY <= sgtStoreSlotsInfo.Bottom)
				{
					UIInvSelectGridPlace(ptNpc, dwNpcInv, NULL, (DWORD)nX, (DWORD)nY, &sgtStoreSlotsInfo, sgbInvPage);
					ptMsg->dwHandled = 1;
					ptMsg->dwResult = 0;
					sgdwInv100fabe4 = 0;
					return;
				}
			}
		}
	}
	UIInvOnMouseMove(ptMsg);
}

void __stdcall UIInvNPCTradeOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptNpc;
	UNIT *hItem;
	int nX, nY;
	int nFound;
	int nActive;
	BOOL fActive;
	DWORD dwInventory;
	int i;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (!sgInventoryMode || sgInventoryMode == 1 || sgInventoryMode == 3 || sgInventoryMode == 2 || sgInventoryMode == 4)
	{
		if (!UIPanelTestPointOnBelt(ptMsg) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64 && (!sgInventoryMode || sgInventoryMode == 1 || sgInventoryMode == 3 || sgInventoryMode == 2 || sgInventoryMode == 4))
		{
			sgdwInv1013dd1c = 1;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (CursorGetHeldItem())
		{
			DWORD dwId;
			DWORD dwPrice;
			DWORD dwKeyFlags;

			if (UIPanelTestPointOnBelt(ptMsg) == 1)
			{
				for (i = 0; i < 4; i++)
					sgatInvTabs[i].dwPressed = 0;
				sgInventoryMode = 1;
				dwInventory = UnitGetPlayer()->ptInventory;
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
				return;
			}
			if (nX < 0 || nX > sgtInvPlayerBox.Left || nY < 0 || nY > sgtInvPlayerBox.Bottom)
			{
				UIInvOnLButtonDown(ptMsg);
				return;
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			if (nX < sgtStoreSlotsInfo.Left || nX > sgtStoreSlotsInfo.Right || nY < sgtStoreSlotsInfo.Top || nY > sgtStoreSlotsInfo.Bottom)
				return;
			if (CursorGetState() == 6 || !UINPCMenuGetActiveId(&dwId))
				return;
			ptNpc = UnitGetFromId(dwId, 1);
			if (!ptNpc)
				return;
			Unicode wszPrice[64];

			if (!UINPCMenuFormatItemPrice(CursorGetHeldItem(), 1, &dwPrice, (WORD *)wszPrice, 64))
				return;
			dwKeyFlags = ptMsg->dwWParam;
			hItem = CursorGetHeldItem();
			if (!hItem)
				return;
			if (UINPCMenuStartTransaction(ptNpc, hItem, TRUE, nX, nY, dwKeyFlags, 1, 0))
				CursorSetHeldItem(NULL);
			return;
		}
		if (UIPanelTestPointOnBelt(ptMsg) == 1)
		{
			for (i = 0; i < 4; i++)
				sgatInvTabs[i].dwPressed = 0;
			sgInventoryMode = 1;
			dwInventory = UnitGetPlayer()->ptInventory;
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
			return;
		}
		ptMsg->dwHandled = 0;
		if (nX >= gnUiPanelX && nX <= gnScreenWidth / 2 - 1 && nY >= gnScreenHeight + gnUiPanelY - 479 && nY <= gnScreenHeight + gnUiPanelY - 449)
		{
			if (nX <= gnUiPanelX + 80)
			{
				if (sgatInvTab[0].dwEnabled && sgbInvPage)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(0);
				}
			}
			else if (nX > gnUiPanelX + 80 && nX <= gnUiPanelX + 160)
			{
				if (sgatInvTab[1].dwEnabled && sgbInvPage != 1)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(1);
				}
			}
			else if (nX > gnUiPanelX + 160 && nX <= gnUiPanelX + 240)
			{
				if (sgatInvTab[2].dwEnabled && sgbInvPage != 2)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(2);
				}
			}
			else if (nX > gnUiPanelX + 240 && nX < gnUiPanelX + 320)
			{
				if (sgatInvTab[3].dwEnabled && sgbInvPage != 3)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(3);
				}
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= gnScreenHeight + gnUiPanelY - 109 && nY <= sgtNpcBox.Bottom)
		{
			fActive = FALSE;
			nFound = -1;
			nActive = 0;
			for (i = 0; i < sgnInvPageTabs; i++)
			{
				if (sgatInvTabs[i].dwPressed == 1)
				{
					nActive = i;
					fActive = TRUE;
				}
				if (sgnInvPointX > sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX && sgnInvPointX < sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX + 45 && sgnInv1013db10 > gnScreenHeight + gnUiPanelY - 109 && sgnInv1013db10 < gnScreenHeight + gnUiPanelY - 65)
					nFound = i;
			}
			if (nFound != -1)
			{
				if (sgatInvTabs[nFound].dwEnabled == 1)
				{
					SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
					if (fActive == 1)
					{
						if (nFound == nActive)
						{
							sgatInvTabs[nFound].dwPressed = 0;
							sgInventoryMode = 1;
							if (UnitGetPlayer())
							{
								dwInventory = UnitGetPlayer()->ptInventory;
								if (dwInventory && !INVENTORYGetCursorItem(dwInventory))
									CursorSetHeldItem(NULL);
							}
						}
						else
						{
							sgatInvTabs[nFound].dwPressed = 1;
							sgatInvTabs[nActive].dwPressed = 0;
						}
					}
					else
						sgatInvTabs[nFound].dwPressed = 1;
					sgdwInv1013dd28 = 1;
				}
				else
				{
					for (i = 0; i < 4; i++)
						sgatInvTabs[i].dwPressed = 0;
					sgInventoryMode = 1;
					dwInventory = UnitGetPlayer()->ptInventory;
					CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
					sgdwInv1013dd28 = 0;
				}
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= sgtNpcBox.Top && nY <= sgtNpcBox.Bottom)
		{
			DWORD dwId;

			if ((sgInventoryMode == 1 || sgInventoryMode == 2) && nX >= sgtStoreSlotsInfo.Left && nX <= sgtStoreSlotsInfo.Right && nY >= sgtStoreSlotsInfo.Top && nY <= sgtStoreSlotsInfo.Bottom && UINPCMenuGetActiveId(&dwId))
			{
				ptNpc = UnitGetFromId(dwId, 1);
				if (ptNpc)
					UIInvClickGridBox(ptNpc, ptNpc->ptInventory, nX, nY, ptMsg->dwWParam, &sgtStoreSlotsInfo, sgbInvPage);
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		UIInvOnLButtonDown(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvNPCTradeOnLButtonUp(_PARAMS *ptMsg)
{
	INVPAGETAB *ptTab;
	WORD wFrame;
	DWORD dwInventory;
	DWORD dwKind;
	int nX, nY;
	BOOL fCursor;
	int i;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	if (CursorGetHeldItem())
	{
		ptMsg->dwHandled = 0;
		return;
	}
	if (sgdwInv1013dd28 == 1)
	{
		fCursor = FALSE;
		if (nX >= sgtNpcBox.Left && nX <= sgtNpcBox.Right && nY >= gnScreenHeight + gnUiPanelY - 109 && nY <= sgtNpcBox.Bottom)
		{
			i = 0; ptTab = sgatInvTabs;
			if (sgnInvPageTabs > 0) while (1)
			{
				if (ptTab->dwEnabled == 1 && sgnInvPointX > sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX && sgnInvPointX < sgaanInvPageTabX[sgnInvPageTabRow][i] + gnUiPanelX + 45 && sgnInv1013db10 > gnScreenHeight + gnUiPanelY - 109 && sgnInv1013db10 < gnScreenHeight + gnUiPanelY - 65 && ptTab->dwPressed == 1)
				{
					if (ptTab->dwInventoryMode == 9)
					{
						ptMsg->dwHandled = 1;
						ptMsg->dwResult = 0;
						SMsgBreakHandlerChain(ptMsg);
						sgdwInv1013dd28 = 0;
						dwInventory = UnitGetPlayer()->ptInventory;
						if (!INVENTORYGetCursorItem(dwInventory))
							CursorSetHeldItem(NULL);
						UINPCMenuClosePanelAndEnd();
						sgnInvPointX = 0;
						sgnInv1013db10 = 0;
						return;
					}
					sgInventoryMode = ptTab->dwInventoryMode;
#line 8952
					D2ASSERT(sgbNPCMaxPages < MAX_INV_PAGES);
					wFrame = ptTab->wFrame;
					if (wFrame == 14)
					{
						UIInvClearDescAndSelection();
						fCursor = FALSE;
					}
					else if (wFrame == 12)
					{
						UIInvClearDescAndSelection();
						fCursor = FALSE;
					}
					else
					{
						fCursor = TRUE;
						if (wFrame == 18)
						{
							sgdwInv6fbf8ac8 = 1;
							UINPCMenuStartTransaction(UnitGetPlayer(), NULL, TRUE, nX, nY, 0, 1, 1);
							sgdwInv6fbf8ac8 = 0;
						}
						else
						{
							CursorSetBuySell(ptTab->dwCursorFrame, FALSE);
							sgnInv1013dbc8 = i;
							sgdwInv1013dbcc = ptTab->wFrame;
						}
					}
				}
				i++; ptTab++;
				if (i >= sgnInvPageTabs) break;
			}
		}
		if (!fCursor)
		{
			if (sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 4 || sgInventoryMode == 3)
			{
				dwInventory = UnitGetPlayer()->ptInventory;
				if (!INVENTORYGetCursorItem(dwInventory))
				{
					dwKind = CursorGetState();
					if (dwKind == 7 || dwKind == 1 || dwKind == 4)
					{
						dwInventory = UnitGetPlayer()->ptInventory;
						CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
					}
				}
			}
			for (i = 0; i < sgnInvPageTabs; i++)
			{
				if (sgatInvTabs[i].dwPressed == 1)
					sgatInvTabs[i].dwPressed = 0;
			}
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dd28 = 0;
	}
	dwInventory = UnitGetPlayer()->ptInventory;
	if (!UIPanelTestPointOnBelt(ptMsg) && !INVENTORYGetCursorItem(dwInventory) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		dwInventory = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
		UINPCMenuClosePanelAndEnd();
	}
}

void __stdcall UIInvOnEnterKey(_PARAMS *ptMsg)
{
	if (UIGetStateUnchecked(5) || UINPCMenuTestDialogUp())
		return;
	if (!(ptMsg->dwLParam & 1073741824))
		UIChangeState(5, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvNPCTradeOnBeltKey(_PARAMS *ptMsg)
{
	if ((sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 3 || sgInventoryMode == 4 || sgInventoryMode == 9) && !(ptMsg->dwLParam & 1073741824))
		UICmdTblOnBeltShow();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 1;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UIInvLeaveNPCPages(void)
{
	UNIT *hNpc;
	DWORD dwNpcId;
	int nX;
	int nY;
	DWORD dwKind;
	DWORD dwInventory;
	int nTab;
	int i;

	if (sgInventoryMode != 1 && sgInventoryMode != 2 && sgInventoryMode != 4 && sgInventoryMode != 3)
		return;
	if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory))
		return;
	dwKind = CursorGetState();
	if (dwKind != 7 && dwKind != 1 && dwKind != 4)
		return;
	for (i = 0; i < 4; i++)
		sgatInvTabs[i].dwPressed = 0;
	sgInventoryMode = 1;
	dwInventory = UnitGetPlayer()->ptInventory;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
	nTab = sgnInv1013dbc8;
	if (nTab >= 0 && nTab < sgnInvPageTabs && sgatInvTabs[nTab].wString != 10094)
	{
		for (i = 0; i < 4; i++)
			sgatInvTabs[i].dwPressed = sgatInvTabs[i].wFrame == sgdwInv1013dbcc;
		sgInventoryMode = sgatInvTabs[nTab].dwInventoryMode;
		CursorSetBuySell(sgatInvTabs[nTab].dwCursorFrame, FALSE);
	}
	if (!UINPCMenuGetActiveId(&dwNpcId))
		return;
	hNpc = UnitGetFromId(dwNpcId, UNIT_MONSTER);
	if (!hNpc)
		return;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nX >= sgtStoreSlotsInfo.Left && nX <= sgtStoreSlotsInfo.Right && nY >= sgtStoreSlotsInfo.Top && nY <= sgtStoreSlotsInfo.Bottom)
	{
		UIInvSelectGridPlace(hNpc, hNpc->ptInventory, NULL, (DWORD)nX, (DWORD)nY, &sgtStoreSlotsInfo, sgbInvPage);
		sgdwInv100fabe4 = 0;
	}
}

BOOL __stdcall UIInvPassMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnMouseMove(ptMsg);
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall UIInvPassLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall UIInvPassLButtonUp(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64 && sgdwInv1013dd1c)
		{
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			UIUseItemCancel();
		}
		sgdwInv1013dd1c = 0;
		return TRUE;
	}
	sgdwInv1013dd1c = 0;
	return FALSE;
}

BOOL __fastcall UIInvPressCloseButton(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return TRUE;
	}
	return FALSE;
}

void __fastcall UIInvLoadNPCTradePictures(void)
{
	char szPath[260];

	if (!sghInv1013dbac)
	{
		SStrPrintf(szPath, 260, "%s\\ui\\panel\\buyselltabs", "DATA\\GLOBAL");
		sghInv1013dbac = ArchiveLoadCel(szPath, 0);
	}
	if (!sghInv1013dbb0)
	{
		SStrPrintf(szPath, 260, "%s\\ui\\panel\\miniconvert", "DATA\\GLOBAL");
		sghInv1013dbb0 = ArchiveLoadCel(szPath, 0);
	}
	if (!sghInv6fbf8ab8 && FogIsExpansion() && GameIsExpansion())
	{
		SStrPrintf(szPath, 260, "%s\\ui\\panel\\invchar6tab", "DATA\\GLOBAL");
		sghInv6fbf8ab8 = ArchiveLoadCel(szPath, 0);
	}
}

void __fastcall UIInvUnloadTradePictures(void)
{
	if (sghInv6fbf69fc)
	{
		ArchiveFreeCel(sghInv6fbf69fc);
		sghInv6fbf69fc = NULL;
	}
	if (sghInv1013dbac)
	{
		ArchiveFreeCel(sghInv1013dbac);
		sghInv1013dbac = NULL;
	}
	if (sghInv1013dbb0)
	{
		ArchiveFreeCel(sghInv1013dbb0);
		sghInv1013dbb0 = NULL;
	}
	if (GameIsExpansion() && sghInv6fbf8ab8)
	{
		ArchiveFreeCel(sghInv6fbf8ab8);
		sghInv6fbf8ab8 = NULL;
	}
}

void __fastcall UIInvOpenTrade(BOOL fTrade)
{
	char szPath[260];

	if (sgdwInv1013dcac || sgdwInv1013dcb0)
		SoundInstCreateOrReuse(3, NULL, 0, 0, 0);
	sgdwInv1013dcac = 0;
	sgdwInv1013dcb0 = 0;
	sgdwInv1013dcc8 = 0;
	if (fTrade)
	{
		sgdwInv1013dae0 = 0;
		sgInventoryMode = 11;
		ScrollSetSplit(3);
		if (!sghInv6fbf69fc)
		{
			SStrPrintf(szPath, 260, "%s\\ui\\panel\\trade", "DATA\\GLOBAL");
			sghInv6fbf69fc = ArchiveLoadCel(szPath, 0);
		}
	}
	else
	{
		sgInventoryMode = 10;
		ScrollSetSplit(0);
	}
	sgdwInv1013dd28 = 0;
	sgdwInv1013dcb4 = 0;
	sgdwInv1013dcb8 = 0;
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcc0 = 0;
}

void __stdcall UIInvTradeOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 11)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnMouseMove(ptMsg);
		return;
	}
	if (nX > sgtTrade2Cells.Left && nX < sgtTrade2Cells.Right && nY >= sgtTrade2Cells.Top && nY <= sgtTrade2Cells.Bottom)
	{
		UIInvOnMouseMove(ptMsg);
		return;
	}
	if (nX > sgtInvTrade1Grid.Left && nX < sgtInvTrade1Grid.Right && nY >= sgtInvTrade1Grid.Top && nY <= sgtInvTrade1Grid.Bottom)
	{
		UIInvOnMouseMove(ptMsg);
		return;
	}
	UIInvClearDescAndSelection();
	D2WinFontSetHoverText(NULL, -1, -1, 0, 0);
}

void __stdcall UIInvTradeOnLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 11)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestPointOnBelt(ptMsg) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
		return;
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		return;
	}
	if (nX > sgtTrade2Cells.Left && nX < sgtTrade2Cells.Right && nY >= sgtTrade2Cells.Top && nY <= sgtTrade2Cells.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		return;
	}
	if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory))
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcb8 = 0;
		UITradeWithdrawAccept();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 223 && nX < gnUiPanelX + 255 && nY > gnScreenHeight + gnUiPanelY - 96 && nY < gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dcbc = 1;
		if (sgdwInv1013dcb4 == 1)
		{
			sgdwInv1013dcb4 = 0;
			UITradeWithdrawAccept();
		}
		else
		{
			sgdwInv1013dcb4 = 1;
			sgdwInv1013dd28 = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 275 && nX < gnUiPanelX + 307 && nY > gnScreenHeight + gnUiPanelY - 96 && nY < gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dcc0 = 1;
		sgdwInv1013dcb8 = 1;
		sgdwInv1013dd28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217)
	{
		sgdwInv1013dcc8 = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcb8 = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
	}
	else if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcb8 = 0;
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcc0 = 0;
}

void __stdcall UIInvTradeOnLButtonUp(_PARAMS *ptMsg)
{
	DWORD dwInventory;
	int nX, nY;
	UNIT *ptPlayer;

	if (sgInventoryMode != 11)
	{
		sgdwInv1013dd28 = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	if (!UIPanelTestPointOnBelt(ptMsg) && !INVENTORYGetCursorItem(dwInventory) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		UITradeGiveUp();
		return;
	}
	if (nX <= sgtTrade2Cells.Left || nX >= sgtTrade2Cells.Right || nY < sgtTrade2Cells.Top || nY > sgtTrade2Cells.Bottom)
	{
		if (nX > gnUiPanelX + 223 && nX < gnUiPanelX + 255 && nY > gnScreenHeight + gnUiPanelY - 96 && nY < gnScreenHeight + gnUiPanelY - 64)
		{
			if (sgdwInv1013dcb4 && sgdwInv1013dcbc)
				UITradeAccept(0);
			sgdwInv1013dd28 = 0;
			sgdwInv1013dcbc = 0;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (nX > gnUiPanelX + 275 && nX < gnUiPanelX + 307 && nY > gnScreenHeight + gnUiPanelY - 96 && nY < gnScreenHeight + gnUiPanelY - 64)
		{
			if (sgdwInv1013dcb8 && sgdwInv1013dcc0)
			{
				UITradeGiveUp();
				sgdwInv1013dcb8 = 0;
			}
			sgdwInv1013dcc0 = 0;
			sgdwInv1013dd28 = 0;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (UIPanelTestPointOnBelt(ptMsg) == 1)
		{
			sgdwInv1013dcbc = 0;
			sgdwInv1013dcb4 = 0;
			sgdwInv1013dd28 = 0;
			sgdwInv1013dcb8 = 0;
			return;
		}
		if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217 && !sgdwInv1013dcc4)
			UICreateNumberBox(2);
		if (sgdwInv1013dd28)
		{
			sgdwInv1013dd28 = 0;
			if (sgdwInv1013dcbc)
			{
				if (sgdwInv1013dcb4 == 1)
				{
					sgdwInv1013dcb4 = 0;
					UITradeWithdrawAccept();
				}
			}
			else if (sgdwInv1013dcc0 && sgdwInv1013dcb8)
				sgdwInv1013dcb8 = 0;
			sgdwInv1013dcbc = 0;
			sgdwInv1013dcc0 = 0;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (sgdwInv1013dcb4)
		UITradeWithdrawAccept();
	sgdwInv1013dd28 = 0;
	sgdwInv1013dcb8 = 0;
	sgdwInv1013dcb4 = 0;
}

void __stdcall UIInvTradeAnswerMessage(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 11)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvTradeOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 11)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (!UIGetStateUnchecked(5))
		UITradeGiveUp();
}

void __fastcall UIInvSetTradeStates(DWORD dwMine, DWORD dwTheirs)
{
	if ((sgdwInv1013dcac || sgdwInv1013dcb0) && (!dwMine || !dwTheirs))
		SoundInstCreateOrReuse(3, NULL, 0, 0, 0);
	else if ((!sgdwInv1013dcac && dwMine) || (dwTheirs && !sgdwInv1013dcb0))
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	sgdwInv1013dcac = dwMine;
	sgdwInv1013dcb0 = dwTheirs;
}

BOOL __fastcall UIInvTestNPCTradeMode(void)
{
	if (sgInventoryMode == 1 || sgInventoryMode == 2 || sgInventoryMode == 3)
		return TRUE;
	return FALSE;
}

BOOL __fastcall UIInvTestRepairMode(void)
{
	return sgInventoryMode == 4;
}

DWORD __fastcall UIInvGetUnused6fbf8ac8(void)
{
	return sgdwInv6fbf8ac8;
}

void __fastcall UIInvCloseGoldPrompt(void)
{
	sgdwInv1013dcc4 = 0;
	if (sgInventoryMode == 13)
		sgInventoryMode = 12;
	else if (sgInventoryMode == 16)
		sgInventoryMode = 15;
}

DWORD __fastcall UIInvOpenGoldPrompt(int nKind)
{
	sgdwInv1013dcc4 = 1;
	if (sgInventoryMode == 13)
		sgInventoryMode = 12;
	else if (sgInventoryMode == 16)
		sgInventoryMode = 15;
	return UIChangeState(5, 1, 0);
}

void __fastcall UIInvSetMouseMoveActive(DWORD dwValue)
{
	sgdwInv100fabe0 = dwValue;
	if (dwValue)
		return;
	sgdwInvPlace = 0;
	sgnInvTextX = -1;
	sgnInvTextY = -1;
	sgnInvTextLowX = -1;
	sgnInvTextLowY = -1;
	sgnInvPlaceX = -1;
	sgnInvPlaceY = -1;
	sgdwInv1013db6c = 0;
	sghSelItem = NULL;
	sghInv1013db7c = NULL;
}

void __stdcall UIInvBankOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;
	BOOL fIn;

	if (sgInventoryMode != 12 && sgInventoryMode != 13)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom) || (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom)))
		fIn = TRUE;
	if (!fIn)
	{
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		D2WinFontSetHoverText(0, -1, -1, 0, 0);
		return;
	}
	UIInvOnMouseMove(ptMsg);
}

void __stdcall UIInvBankOnLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 12 && sgInventoryMode != 13)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if ((!UIPanelTestBeltHasUpperRows() || !UIPanelTestPointOnBelt(ptMsg)) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (GameIsExpansion() ? (nY >= gnScreenHeight + gnUiPanelY - 455 && nY <= gnScreenHeight + gnUiPanelY - 438 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150) : (nY >= gnScreenHeight + gnUiPanelY - 259 && nY <= gnScreenHeight + gnUiPanelY - 242 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150))
	{
		sgdwInv1013dccc = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > INV_BANK_BUTTON_X && nX < INV_BANK_BUTTON_X + 40 && nY > INV_BANK_BUTTON_Y - 35 && nY < INV_BANK_BUTTON_Y + 5)
	{
		sgdwInv1013dcd4 = 1;
		sgdwInv1013dcd0 = 1;
		sgdwInv1013dd28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dccc = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd0 = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (GameIsExpansion() ? (nX > sgtBigBankSlots.Left && nX <= sgtBigBankSlots.Right && nY >= sgtBigBankSlots.Top && nY <= sgtBigBankSlots.Bottom) : (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom))
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217)
	{
		sgdwInv1013dcc8 = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd0 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (GameIsExpansion() ? (nY >= gnScreenHeight + gnUiPanelY - 455 && nY <= gnScreenHeight + gnUiPanelY - 438 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150) : (nY >= gnScreenHeight + gnUiPanelY - 259 && nY <= gnScreenHeight + gnUiPanelY - 242 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150))
	{
		sgdwInv1013dccc = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd0 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dcd4 = 0;
		return;
	}
	if (GameIsExpansion() ? (nX >= sgtInvBigBankRect.Left && nX < sgtInvBigBankRect.Right && nY >= 0 && nY <= sgtInvBigBankRect.Bottom) : (nX >= sgtBankFrameInfo.Left && nX < sgtBankFrameInfo.Right && nY >= 0 && nY <= sgtBankFrameInfo.Bottom))
	{
		sgdwInv1013dccc = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd0 = 0;
		sgdwInv1013dcd4 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	UIInvTakeOutsideClick(FALSE, nX, nY, ptMsg);
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcd4 = 0;
}

void __stdcall UIInvBankOnLButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nX, nY;
	DWORD dwInventory;

	if (sgInventoryMode != 12 && sgInventoryMode != 13)
	{
		sgdwInv1013dd28 = 0;
		return;
	}
	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (int)(WORD)ptMsg->dwLParam;
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	if ((!UIPanelTestBeltHasUpperRows() || !UIPanelTestPointOnBelt(ptMsg)) && !INVENTORYGetCursorItem(dwInventory) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		UIChangeState(25, 1, 0);
		return;
	}
	if (nX > INV_BANK_BUTTON_X && nX < INV_BANK_BUTTON_X + 40 && nY > INV_BANK_BUTTON_Y - 35 && nY < INV_BANK_BUTTON_Y + 5)
	{
		if (sgdwInv1013dcd0)
		{
			sgdwInv1013dcd0 = 0;
			UIChangeState(25, 1, 0);
			MsgSendCommandThreeWords(79, 18, 0, 0);
		}
		sgdwInv1013dcd4 = 0;
		sgdwInv1013dd28 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgdwInv1013dcd0 = 0;
	sgdwInv1013dcd4 = 0;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217 && !sgdwInv1013dcc4)
		UICreateNumberBox(3);
	if ((GameIsExpansion() ? (nY >= gnScreenHeight + gnUiPanelY - 455 && nY <= gnScreenHeight + gnUiPanelY - 438 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150) : (nY >= gnScreenHeight + gnUiPanelY - 259 && nY <= gnScreenHeight + gnUiPanelY - 242 && nX >= gnUiPanelX + 73 && nX <= gnUiPanelX + 150)) && !sgdwInv1013dcc4)
		UICreateNumberBox(4);
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		return;
	}
	sgdwInv1013dccc = 0;
	sgdwInv1013dcc8 = 0;
	if (sgdwInv1013dd28)
	{
		sgdwInv1013dd28 = 0;
		if (sgdwInv1013dcbc)
		{
			if (sgdwInv1013dcb4 == 1)
				sgdwInv1013dcb4 = 0;
		}
		else if (sgdwInv1013dcd4 && sgdwInv1013dcd0)
			sgdwInv1013dcd0 = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcd4 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	sgdwInv1013dd28 = 0;
	sgdwInv1013dcd0 = 0;
	sgdwInv1013dcb4 = 0;
}

void __stdcall UIInvBankOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 12)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (UIGetStateUnchecked(5))
		return;
	UIChangeState(25, 1, 0);
	MsgSendCommandThreeWords(79, 18, 0, 0);
	UIInvClearDescAndSelection();
}

void __stdcall UIInvTradeOnRButton(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvOnBeltKey(_PARAMS *ptMsg)
{
	if (!(ptMsg->dwLParam & 1073741824))
		UICmdTblOnBeltShow();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvOnWeaponSwapKey(_PARAMS *ptMsg)
{
	if (!GameIsExpansion())
		return;
	if (!(ptMsg->dwLParam & 1073741824) && !UIGetStateUnchecked(5))
		UIInvSwapWeapons();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UIInvOpenBank(void)
{
	if (!UIChangeState(25, 0, 0))
		return;
	sgInventoryMode = 12;
	GameButtonsRelease();
	sgdwInv1013dcc8 = 0;
	sgdwInv1013dccc = 0;
	sgdwInv1013dcd0 = 0;
	sgdwInv1013dcd4 = 0;
}

void __fastcall UIInvLoadBankPicture(void)
{
	char szPath[260];

	sgdwInv1013d9f8 = 0;
	if (sghInv1013dbb4)
		return;
	SStrPrintf(szPath, 260, "%s\\ui\\panel\\bank", "DATA\\GLOBAL");
	sghInv1013dbb4 = ArchiveLoadCel(szPath, 0);
	if (FogIsExpansion())
	{
		SStrPrintf(szPath, 260, "%s\\ui\\panel\\TradeStash", "DATA\\GLOBAL");
		sghInvBankTabs = ArchiveLoadCel(szPath, 0);
	}
}

void __fastcall UIInvCloseBank(void)
{
	if (sgInventoryMode == 12 || sgInventoryMode == 13)
	{
		sgInventoryMode = 0;
		UIChangeState(25, 1, 0);
		MsgSendCommandThreeWords(79, 18, 0, 0);
	}
	if (sghInv1013dbb4)
	{
		ArchiveFreeCel(sghInv1013dbb4);
		sghInv1013dbb4 = NULL;
	}
	if (sghInvBankTabs)
	{
		ArchiveFreeCel(sghInvBankTabs);
		sghInvBankTabs = NULL;
	}
}

void __fastcall UIInvCloseBankQuiet(void)
{
	if (sgInventoryMode == 12 || sgInventoryMode == 13)
	{
		sgInventoryMode = 0;
		UIChangeState(25, 1, 0);
	}
	if (sghInv1013dbb4)
	{
		ArchiveFreeCel(sghInv1013dbb4);
		sghInv1013dbb4 = NULL;
	}
	if (sghInvBankTabs)
	{
		ArchiveFreeCel(sghInvBankTabs);
		sghInvBankTabs = NULL;
	}
}

void __stdcall UIInvCubeOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;
	BOOL fIn;

	if (sgInventoryMode != 14)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom) || (nX >= sgtHoradricCubeGridTxt.Left && nX < sgtHoradricCubeGridTxt.Right && nY >= sgtHoradricCubeGridTxt.Top && nY <= sgtHoradricCubeGridTxt.Bottom))
		fIn = TRUE;
	if (!fIn)
	{
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		D2WinFontSetHoverText(0, -1, -1, 0, 0);
		return;
	}
	UIInvOnMouseMove(ptMsg);
}

void __stdcall UIInvCubeOnLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 14)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestPointOnBelt(ptMsg) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 275 && nX < gnUiPanelX + 315 && nY > gnScreenHeight + gnUiPanelY - 100 && nY < gnScreenHeight + gnUiPanelY - 60)
	{
		sgdwInv1013dcdc = 1;
		sgdwInv1013dcd8 = 1;
		sgdwInv1013dce4 = 0;
		sgdwInv1013dce0 = 0;
		sgdwInv1013dd28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 144 && nX < gnUiPanelX + 184 && nY > gnScreenHeight + gnUiPanelY - 223 && nY < gnScreenHeight + gnUiPanelY - 183)
	{
		sgdwInv1013dcdc = 0;
		sgdwInv1013dcd8 = 0;
		if (!CursorGetHeldItem())
		{
			sgdwInv1013dce4 = 1;
			sgdwInv1013dce0 = 1;
			sgdwInv1013dd28 = 1;
			ptMsg->dwHandled = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd8 = 0;
		sgdwInv1013dcdc = 0;
		sgdwInv1013dce0 = 0;
		sgdwInv1013dce4 = 0;
		return;
	}
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtHoradricCubeGridTxt.Left && nX < sgtHoradricCubeGridTxt.Right && nY >= sgtHoradricCubeGridTxt.Top && nY <= sgtHoradricCubeGridTxt.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217)
	{
		sgdwInv1013dcc8 = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd8 = 0;
		sgdwInv1013dce0 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtInvCubeRectTxt.Left && nX < sgtInvCubeRectTxt.Right && nY >= 0 && nY <= sgtInvCubeRectTxt.Bottom)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcd8 = 0;
		sgdwInv1013dcdc = 0;
		sgdwInv1013dce0 = 0;
		sgdwInv1013dce4 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	UIInvTakeOutsideClick(ptMsg->dwHandled, nX, nY, ptMsg);
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcdc = 0;
	sgdwInv1013dce4 = 0;
}

void __stdcall UIInvCubeOnLButtonUp(_PARAMS *ptMsg)
{
	DWORD dwInventory;
	int nX, nY;
	UNIT *ptPlayer;

	if (sgInventoryMode != 14)
	{
		sgdwInv1013dd28 = 0;
		return;
	}
	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (int)(WORD)ptMsg->dwLParam;
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(dwInventory) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		UIChangeState(26, 1, 0);
		return;
	}
	if (nX > gnUiPanelX + 275 && nX < gnUiPanelX + 315 && nY > gnScreenHeight + gnUiPanelY - 100 && nY < gnScreenHeight + gnUiPanelY - 60)
	{
		if (sgdwInv1013dcd8)
		{
			sgdwInv1013dcd8 = 0;
			sgdwInv1013db98 = 0;
			UIChangeState(26, 1, 0);
			MsgSendCommandThreeWords(79, 23, 0, 0);
		}
		sgdwInv1013dcdc = 0;
		sgdwInv1013dd28 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	else if (nX > gnUiPanelX + 144 && nX < gnUiPanelX + 184 && nY > gnScreenHeight + gnUiPanelY - 223 && nY < gnScreenHeight + gnUiPanelY - 183)
	{
		if (sgdwInv1013dce0)
		{
			sgdwInv1013dce0 = 0;
			MsgSendCommandThreeWords(79, 24, 0, 0);
		}
		sgdwInv1013dce4 = 0;
		sgdwInv1013dd28 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	else
	{
		sgdwInv1013dcd8 = 0;
		sgdwInv1013dcdc = 0;
		sgdwInv1013dce0 = 0;
		sgdwInv1013dce4 = 0;
		if (UIPanelTestPointOnBelt(ptMsg) == 1)
		{
			sgdwInv1013dcbc = 0;
			sgdwInv1013dcdc = 0;
			sgdwInv1013dce4 = 0;
			return;
		}
		if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217 && !sgdwInv1013dcc4)
			UICreateNumberBox(1);
		sgdwInv1013dcc8 = 0;
		if (sgdwInv1013dd28)
		{
			sgdwInv1013dd28 = 0;
			if (sgdwInv1013dcbc)
			{
				if (sgdwInv1013dcb4)
					sgdwInv1013dcb4 = 0;
			}
			else if (sgdwInv1013dcdc)
			{
				if (sgdwInv1013dcd8)
					sgdwInv1013dcd8 = 0;
			}
			else if (sgdwInv1013dce4 && sgdwInv1013dce0)
				sgdwInv1013dce0 = 0;
			sgdwInv1013dcbc = 0;
			sgdwInv1013dcdc = 0;
			sgdwInv1013dce4 = 0;
		}
		else
		{
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			sgdwInv1013dd28 = 0;
			sgdwInv1013dcd8 = 0;
			sgdwInv1013dce0 = 0;
			sgdwInv1013dcb4 = 0;
			return;
		}
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvCubeAnswerMessage(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 14)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvCubeOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 14)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (!UIGetState(1))
		UIInvClearDescAndSelection();
	if (UIGetStateUnchecked(5))
		return;
	sgdwInv1013db98 = 0;
	UIChangeState(26, 1, 0);
	MsgSendCommandThreeWords(79, 23, 0, 0);
}

void __fastcall UIInvOpenCube(void)
{
	if (!UIChangeState(26, 0, 0))
		return;
	sgInventoryMode = 14;
	GameButtonsRelease();
	sgdwInv1013dcc8 = 0;
	sgdwInv1013dcd8 = 0;
	sgdwInv1013dcdc = 0;
	sgdwInv1013dce0 = 0;
	sgdwInv1013dce4 = 0;
}

void __fastcall UIInvLoadCubePicture(void)
{
	char szPath[260];

	sgdwInv1013d9f8 = 0;
	if (sghInv1013dbb8)
		return;
	SStrPrintf(szPath, 260, "%s\\ui\\panel\\supertransmogrifier", "DATA\\GLOBAL");
	sghInv1013dbb8 = ArchiveLoadCel(szPath, 0);
}

void __fastcall UIInvCloseCube(void)
{
	if (sgInventoryMode == 14)
	{
		sgInventoryMode = 0;
		sgdwInv1013db98 = 0;
		UIChangeState(26, 1, 0);
		MsgSendCommandThreeWords(79, 23, 0, 0);
	}
	if (sghInv1013dbb8)
	{
		ArchiveFreeCel(sghInv1013dbb8);
		sghInv1013dbb8 = NULL;
	}
}

void __fastcall UIInvDrawDialog(void)
{
	if (sgpInvGuildWindow)
		UIDialogDraw(sgpInvGuildWindow);
}

void __fastcall UIInvOpenGuildVault(void)
{
	if (!UIChangeState(28, 0, 0))
		return;
	sgInventoryMode = 15;
	GameButtonsRelease();
	sgdwInv1013dcc8 = 0;
	sgdwInv1013dce8 = 0;
	sgdwInv1013dcec = 0;
	sgdwInv1013dcf0 = 0;
}

void __fastcall UIInvLoadGuildVaultPicture(void)
{
	char szPath[260];

	sgdwInv1013d9f8 = 0;
	if (sghInv1013dbbc)
		return;
	SStrPrintf(szPath, 260, "%s\\ui\\panel\\guildvault", "DATA\\GLOBAL");
	sghInv1013dbbc = ArchiveLoadCel(szPath, 0);
}

void __fastcall UIInvCloseGuildVault(void)
{
	if (sgInventoryMode == 15 || sgInventoryMode == 16)
	{
		sgInventoryMode = 0;
		UIChangeState(28, 1, 0);
		MsgSendCommandThreeWords(79, 31, 0, 0);
	}
	if (sghInv1013dbbc)
	{
		ArchiveFreeCel(sghInv1013dbbc);
		sghInv1013dbbc = NULL;
	}
}

void __stdcall UIInvGuildVaultOnLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 15 && sgInventoryMode != 16)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestBeltHasUpperRows() && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nY >= gnScreenHeight + gnUiPanelY - 333 && nY <= gnScreenHeight + gnUiPanelY - 316 && nX >= gnUiPanelX + 50 && nX <= gnUiPanelX + 127)
	{
		sgdwInv1013dce8 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 272 && nX < gnUiPanelX + 312 && nY > gnScreenHeight + gnUiPanelY - 100 && nY < gnScreenHeight + gnUiPanelY - 60)
	{
		sgdwInv1013dcf0 = 1;
		sgdwInv1013dcec = 1;
		sgdwInv1013dd28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dce8 = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcec = 0;
		sgdwInv1013dcf0 = 0;
		return;
	}
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtGuildGridInfo.Left && nX < sgtGuildGridInfo.Right && nY >= sgtGuildGridInfo.Top && nY <= sgtGuildGridInfo.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217)
	{
		sgdwInv1013dcc8 = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcec = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nY >= gnScreenHeight + gnUiPanelY - 333 && nY <= gnScreenHeight + gnUiPanelY - 316 && nX >= gnUiPanelX + 50 && nX <= gnUiPanelX + 127)
	{
		sgdwInv1013dce8 = 1;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcec = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtInvGuildBoundsTxt.Left && nX < sgtInvGuildBoundsTxt.Right && nY >= 0 && nY <= sgtInvGuildBoundsTxt.Bottom)
	{
		sgdwInv1013dce8 = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcec = 0;
		sgdwInv1013dcf0 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcf0 = 0;
}

void __stdcall UIInvGuildVaultOnLButtonUp(_PARAMS *ptMsg)
{
	DWORD dwInventory;
	UNIT *ptPlayer;
	int nX, nY;

	if (sgInventoryMode != 15 && sgInventoryMode != 16)
	{
		sgdwInv1013dd28 = 0;
		return;
	}
	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (int)(WORD)ptMsg->dwLParam;
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(dwInventory) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		UIChangeState(28, 1, 0);
		return;
	}
	if (nX > gnUiPanelX + 272 && nX < gnUiPanelX + 312 && nY > gnScreenHeight + gnUiPanelY - 100 && nY < gnScreenHeight + gnUiPanelY - 60)
	{
		if (sgdwInv1013dcec)
		{
			sgdwInv1013dcec = 0;
			UIChangeState(28, 1, 0);
			MsgSendCommandThreeWords(79, 31, 0, 0);
		}
		sgdwInv1013dcf0 = 0;
		sgdwInv1013dd28 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgdwInv1013dcec = 0;
	sgdwInv1013dcf0 = 0;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= gnScreenHeight + gnUiPanelY - 87 && nY <= gnScreenHeight + gnUiPanelY - 69 && nX >= gnScreenWidth - gnUiPanelX - 237 && nX <= gnScreenWidth - gnUiPanelX - 217 && !sgdwInv1013dcc4)
		UICreateNumberBox(6);
	if (nY >= gnScreenHeight + gnUiPanelY - 333 && nY <= gnScreenHeight + gnUiPanelY - 316 && nX >= gnUiPanelX + 50 && nX <= gnUiPanelX + 127 && !sgdwInv1013dcc4)
		UICreateNumberBox(7);
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcf0 = 0;
		return;
	}
	sgdwInv1013dce8 = 0;
	sgdwInv1013dcc8 = 0;
	if (sgdwInv1013dd28)
	{
		sgdwInv1013dd28 = 0;
		if (sgdwInv1013dcbc)
		{
			if (sgdwInv1013dcb4 == 1)
				sgdwInv1013dcb4 = 0;
		}
		else if (sgdwInv1013dcf0 && sgdwInv1013dcec)
			sgdwInv1013dcec = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcf0 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	sgdwInv1013dd28 = 0;
	sgdwInv1013dcec = 0;
	sgdwInv1013dcb4 = 0;
}

void __stdcall UIInvGuildVaultOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;
	BOOL fIn;

	if (sgInventoryMode != 15 && sgInventoryMode != 16)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom) || (nX >= sgtGuildGridInfo.Left && nX < sgtGuildGridInfo.Right && nY >= sgtGuildGridInfo.Top && nY <= sgtGuildGridInfo.Bottom))
		fIn = TRUE;
	if (!fIn)
	{
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		D2WinFontSetHoverText(0, -1, -1, 0, 0);
		return;
	}
	UIInvOnMouseMove(ptMsg);
}

void __stdcall UIInvGuildVaultOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 15)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	UIChangeState(28, 1, 0);
	MsgSendCommandThreeWords(79, 31, 0, 0);
}

void __stdcall UIInvGuildVaultOnChar(_PARAMS *ptMsg)
{
}

void __stdcall UIInvGuildVaultOnBeltKey(_PARAMS *ptMsg)
{
	if (!(ptMsg->dwLParam & 1073741824))
		UICmdTblOnBeltShow();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UIInvOpenTrophyCase(void)
{
	if (!UIChangeState(29, 0, 0))
		return;
	sgInventoryMode = 17;
	GameButtonsRelease();
	sgdwInv1013dcf4 = 0;
	sgdwInv1013dcf8 = 0;
}

void __fastcall UIInvLoadTrophyCasePicture(void)
{
	char szPath[260];

	sgdwInv1013d9f8 = 0;
	if (sghInv1013dbc0)
		return;
	SStrPrintf(szPath, 260, "%s\\ui\\panel\\trophycase", "DATA\\GLOBAL");
	sghInv1013dbc0 = ArchiveLoadCel(szPath, 0);
}

void __fastcall UIInvCloseTrophyCase(void)
{
	if (sgInventoryMode == 17)
	{
		sgInventoryMode = 0;
		UIChangeState(29, 1, 0);
		MsgSendCommandThreeWords(79, 36, 0, 0);
	}
	if (sghInv1013dbc0)
	{
		ArchiveFreeCel(sghInv1013dbc0);
		sghInv1013dbc0 = NULL;
	}
}

void __stdcall UIInvTrophyCaseOnLButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	if (sgInventoryMode != 17)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestBeltHasUpperRows() && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > gnUiPanelX + 272 && nX < gnUiPanelX + 312 && nY > gnScreenHeight + gnUiPanelY - 100 && nY < gnScreenHeight + gnUiPanelY - 60)
	{
		sgdwInv1013dcf8 = 1;
		sgdwInv1013dcf4 = 1;
		sgdwInv1013dd28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcf4 = 0;
		sgdwInv1013dcf8 = 0;
		return;
	}
	if (nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtTrophyLayout.Left && nX < sgtTrophyLayout.Right && nY >= sgtTrophyLayout.Top && nY <= sgtTrophyLayout.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX > sgtInvTrophyFrame.Left && nX < sgtInvTrophyFrame.Right && nY >= 0 && nY <= sgtInvTrophyFrame.Bottom)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcb4 = 0;
		sgdwInv1013dd28 = 0;
		sgdwInv1013dcf4 = 0;
		sgdwInv1013dcf8 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgdwInv1013dcbc = 0;
	sgdwInv1013dcf0 = 0;
}

void __stdcall UIInvTrophyCaseOnLButtonUp(_PARAMS *ptMsg)
{
	DWORD dwInventory;
	int nX, nY;

	if (sgInventoryMode != 17)
	{
		sgdwInv1013dd28 = 0;
		return;
	}
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	dwInventory = UnitGetPlayer()->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(dwInventory) && nX >= gnScreenWidth - gnUiPanelX - 302 && nX <= gnScreenWidth - gnUiPanelX - 270 && nY >= gnScreenHeight + gnUiPanelY - 96 && nY <= gnScreenHeight + gnUiPanelY - 64)
	{
		UIChangeState(29, 1, 0);
		return;
	}
	if (nX > gnUiPanelX + 272 && nX < gnUiPanelX + 312 && nY > gnScreenHeight + gnUiPanelY - 100 && nY < gnScreenHeight + gnUiPanelY - 60)
	{
		if (sgdwInv1013dcf4)
		{
			sgdwInv1013dcf4 = 0;
			UIChangeState(29, 1, 0);
			MsgSendCommandThreeWords(79, 36, 0, 0);
		}
		sgdwInv1013dcf8 = 0;
		sgdwInv1013dd28 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgdwInv1013dcf4 = 0;
	sgdwInv1013dcf8 = 0;
	if (UIPanelTestPointOnBelt(ptMsg) == 1)
	{
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcf8 = 0;
		return;
	}
	if (sgdwInv1013dd28)
	{
		sgdwInv1013dd28 = 0;
		if (sgdwInv1013dcbc)
		{
			if (sgdwInv1013dcb4 == 1)
				sgdwInv1013dcb4 = 0;
		}
		else if (sgdwInv1013dcf8 && sgdwInv1013dcf4)
			sgdwInv1013dcf4 = 0;
		sgdwInv1013dcbc = 0;
		sgdwInv1013dcf8 = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	sgdwInv1013dd28 = 0;
	sgdwInv1013dcf4 = 0;
	sgdwInv1013dcb4 = 0;
}

void __stdcall UIInvTrophyCaseOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;
	BOOL fIn;

	if (sgInventoryMode != 17)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInvPointX = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX >= sgtInvPlayerBox.Left && nX < sgtInvPlayerBox.Right && nY >= sgtInvPlayerBox.Top && nY <= sgtInvPlayerBox.Bottom) || (nX >= sgtTrophyLayout.Left && nX < sgtTrophyLayout.Right && nY >= sgtTrophyLayout.Top && nY <= sgtTrophyLayout.Bottom))
		fIn = TRUE;
	if (!fIn)
	{
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		D2WinFontSetHoverText(0, -1, -1, 0, 0);
		return;
	}
	UIInvOnMouseMove(ptMsg);
}

void __stdcall UIInvTrophyCaseOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 17)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	UIChangeState(29, 1, 0);
	MsgSendCommandThreeWords(79, 36, 0, 0);
}

void __stdcall UIInvTrophyCaseOnChar(_PARAMS *ptMsg)
{
}

void __stdcall UIInvTrophyCaseOnBeltKey(_PARAMS *ptMsg)
{
	if (!(ptMsg->dwLParam & 1073741824))
		UICmdTblOnBeltShow();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UIInvOpenGuildPosts(void)
{
	if (!UIChangeState(30, 0, 0))
		return;
	sgInventoryMode = 18;
	GameButtonsRelease();
}

static BOOL __fastcall UIInvOnGuildPostsCancel(void);
static BOOL __fastcall UIInvOnGuildPostsEditKey(EditBoxImplementation *ptBox, _PARAMS *ptMsg);
static BOOL __fastcall UIInvOnGuildPostsButton(void);
static void __stdcall UIInvOnGuildPostsTimer(HWND hWnd, UINT uMsg, UINT_PTR uId, DWORD dwTime);

void __fastcall UIInvCreateGuildPostsDialog(void)
{
	ListBoxWrapper *ptList;
	EditBoxWrapper *ptEdit;

	if (sgpInvGuildWindow)
		return;
	sgpInvGuildWindow = UIDialogCreateWithFrame(75, 30, UIInvOnGuildPostsCancel, NULL, 0, 0, FALSE, 490, 350, 1, 1);
	UIDialogSetHighlightMode(sgpInvGuildWindow, 1);
	UIDialogAddLine(sgpInvGuildWindow, (const WCHAR *)D2LangStrGetStringByIndex(4035), 21, 0, 4, 1, NULL, FALSE);
	ptList = new ListBoxWrapper(75, 65, 490, 280, 2, 0, 1, NULL);
	sgpInvGuildPostsListBoxWrapper = ptList;
	if (!ptList)
		return;
	UIDialogAddWidget(sgpInvGuildWindow, sgpInvGuildPostsListBoxWrapper, 35, 30);
	ptEdit = new EditBoxWrapper(100, 368, -1, -1, (DWORD)-1, 256, NULL, 1);
	sgpInvGuildPostEdit = ptEdit;
	if (!ptEdit)
		return;
	UIDialogAddWidget(sgpInvGuildWindow, sgpInvGuildPostEdit, 0, 0);
	sgpInvGuildPostEdit->SetKeyFilter(UIInvOnGuildPostsEditKey);
	sgpInvGuildPostEdit->SetWidth(280);
	sgpInvGuildPostEdit->SetKeyRepeat(1);
	sgpInvGuildPostsAcceptButton = new ButtonWrapper(460, 378, 1, UIInvOnGuildPostsButton);
	UIDialogAddWidget(sgpInvGuildWindow, sgpInvGuildPostsAcceptButton, 0, 0);
	sgdwInv1013dd2c = (DWORD)SetTimer(NULL, 0, 500, (TIMERPROC)UIInvOnGuildPostsTimer);
}

static BOOL __fastcall UIInvOnGuildPostsCancel(void)
{
	UIChangeState(30, 1, 0);
	MsgSendCommandThreeWords(79, 39, 0, 0);
	return TRUE;
}

static BOOL __fastcall UIInvOnGuildPostsEditKey(EditBoxImplementation *ptBox, _PARAMS *ptMsg)
{
	char szText[256];
	BYTE bKey;

	bKey = (BYTE)ptMsg->dwWParam;
	if (bKey != 13 && bKey != 10)
		return TRUE;
	sgpInvGuildPostEdit->GetText((DWORD)szText);
	MsgSendGuildText(szText);
	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
	sgpInvGuildPostEdit->SetText((DWORD)"");
	return FALSE;
}

static BOOL __fastcall UIInvOnGuildPostsButton(void)
{
	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
	UIChangeState(30, 1, 0);
	MsgSendCommandThreeWords(79, 39, 0, 0);
	return TRUE;
}

void __fastcall UIInvCloseGuildPosts(void)
{
	KillTimer(NULL, (UINT_PTR)sgdwInv1013dd2c);
	if (sgInventoryMode == 18)
	{
		sgInventoryMode = 0;
		UIChangeState(30, 1, 0);
		MsgSendCommandThreeWords(79, 39, 0, 0);
	}
	if (sgpInvGuildPostsListBoxWrapper)
	{
		delete sgpInvGuildPostsListBoxWrapper;
		sgpInvGuildPostsListBoxWrapper = NULL;
	}
	if (sgpInvGuildPostEdit)
	{
		delete sgpInvGuildPostEdit;
		sgpInvGuildPostEdit = NULL;
	}
	if (sgpInvGuildPostsAcceptButton)
	{
		delete sgpInvGuildPostsAcceptButton;
		sgpInvGuildPostsAcceptButton = NULL;
	}
	if (sgpInvGuildWindow)
	{
		UIDialogDestroy(sgpInvGuildWindow);
		sgpInvGuildWindow = NULL;
	}
}

void __stdcall UIInvGuildPostsOnCloseKey(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 18)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	UIChangeState(30, 1, 0);
	MsgSendCommandThreeWords(79, 39, 0, 0);
}

void __stdcall UIInvGuildPostsAnswerMessage(_PARAMS *ptMsg)
{
	if (sgInventoryMode != 18)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall UIInvOnGuildPostsTimer(HWND hWnd, UINT uMsg, UINT_PTR uId, DWORD dwTime)
{
	struct
	{
		char szName[256];
		char szText[256];
		char szLine[1024];
	} tPost;
	DWORD dwGuild;
	DWORD dwPos;

	sgpInvGuildPostsListBoxWrapper->RemoveAllEntries();
	dwGuild = GuildGetData();
	if (!dwGuild)
		return;
	dwPos = 0;
	do
	{
		dwPos = GuildsPostRead(dwGuild, dwPos, tPost.szName, tPost.szText);
		if (dwPos || strlen(tPost.szName))
		{
			Unicode wszLine[1024];
			SStrPrintf(tPost.szLine, 1024, "%s: %s", tPost.szName, tPost.szText);
			D2LangUnicodewin2Unicode((WORD *)wszLine, tPost.szLine, 1024);
			sgpInvGuildPostsListBoxWrapper->AddEntry((WORD *)wszLine, NULL, NULL, NULL, NULL, NULL, 0, 0, 1, 14);
		}
	} while (dwPos);
}

void __fastcall UIInvStartCubeAnimation(DWORD dwCode)
{
	char szPath[260];
	DWORD dwQuests;

	dwQuests = UINPCMenuGetFirstQuestRecord();
	if (dwCode == 544502632)
	{
		if (!dwQuests || StepTestGridBit(dwQuests, 10, 11))
			return;
		QuestRecordSetBit(dwQuests, 10, 11);
	}
	else if (dwCode == 540173937)
	{
		if (!dwQuests || StepTestGridBit(dwQuests, 18, 11))
			return;
		QuestRecordSetBit(dwQuests, 18, 11);
	}
	sgdwInv1013db98 = 1;
	sgdwInv1013db9c = 0;
	sgdwInv1013dba0 = GetTickCount();
	if (sghInv1013dba4)
		return;
	SStrPrintf(szPath, 260, "%s\\ui\\menu\\horadric", "DATA\\GLOBAL");
	sghInv1013dba4 = ArchiveLoadCel(szPath, 0);
}

void __fastcall UIInvStopCubeAnimation(void)
{
	if (sghInv1013dba4)
	{
		ArchiveFreeCel(sghInv1013dba4);
		sghInv1013dba4 = NULL;
	}
	sgdwInv1013db98 = 0;
	sgdwInv1013db9c = 0;
	sgdwInv1013dba0 = 0;
}

void __fastcall UIInvRestoreNPCModeNotify(void)
{
	SCMD_53 tCmd;

	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
	tCmd.bCmd = 90;
	tCmd.bColor = 1;
	tCmd.dwArg = 0;
	tCmd.bKind = 14;
	UITextShowEventMessage(&tCmd);
}

void __stdcall UIInvBankNothing(_PARAMS *ptMsg)
{
}

void __fastcall UIInvClearOpeningFlag(void)
{
	sgdwInv1013d9f8 = 0;
}

BOOL __fastcall UIInvTestItemSelected(void)
{
	return sghSelItem != NULL;
}

UNIT *UIInvGetCursorItem(void)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
		return (UNIT *)INVENTORYGetCursorItem(ptPlayer->ptInventory);
	return NULL;
}

void __fastcall UIInvClearModeAndPoint(void)
{
	sgdwInv1013dd28 = 0;
	sgInventoryMode = 0;
	sgnInvPointX = 0;
	sgnInv1013db10 = 0;
	UNIT *ptPlayer;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		if (!INVENTORYGetCursorItem(ptPlayer->ptInventory))
			CursorSetHeldItem(NULL);
	}
	else
		CursorSetHeldItem(NULL);
}

void __fastcall UIInvSetTradeHold(void)
{
	sgdwInvTradeHold = 1;
}

void __fastcall UIInvClearTradeHold(void)
{
	sgdwInvTradeHold = 0;
}

void __fastcall UIInvToggleWeaponTab(void)
{
	if (FogIsExpansion() && GameIsExpansion())
		sgnInvWeaponTab = !sgnInvWeaponTab;
}

void __fastcall UIInvSwapWeapons(void)
{
	DWORD dwInventory;
	UNIT *ptItem;

	if (FogIsExpansion() && GameIsExpansion())
	{
		SoundInstCreateOrReuse(1, 0, 0, 0, 0);
		MsgSendCommand(96);
		dwInventory = UnitGetPlayer()->ptInventory;
		ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
		if (ptItem)
			ItemCreateStatList(ptItem);
		ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
		if (ptItem)
			ItemCreateStatList(ptItem);
	}
}

static BOOL __fastcall UIInvTestHirelingItem(UNIT *ptHire, UNIT *ptItem, BOOL *pfFits)
{
	BOOL fFits;

	*pfFits = FALSE;
	if (!GameIsExpansion())
		return FALSE;
	fFits = FALSE;
#line 12306
	if (!ITEMSDataTestFlagsDebug(ptItem, 16))
		return FALSE;
#line 12309
	if (ITEMSDataTestFlagsDebug(ptItem, 256))
		return FALSE;
	if (D2CommonITEMSIsA(ptItem, 3) || D2CommonITEMSIsA(ptItem, 37))
		*pfFits = fFits = TRUE;
	switch ((int)RosterPetsGetClass(ptHire->dwId))
	{
	case 271:
		if (D2CommonITEMSIsA(ptItem, 27))
			*pfFits = fFits = TRUE;
		break;
	case 338:
		if (D2CommonITEMSIsA(ptItem, 33) || D2CommonITEMSIsA(ptItem, 34))
			*pfFits = fFits = TRUE;
		break;
	case 359:
		if (D2CommonITEMSIsA(ptItem, 2))
			*pfFits = fFits = TRUE;
		if (D2CommonITEMSIsA(ptItem, 30) && !D2CommonITEMSGetTypeTwoHanded(ptItem))
			*pfFits = fFits = TRUE;
		break;
	case 560:
		if (D2CommonITEMSIsA(ptItem, 28) && !D2CommonITEMSGetTypeTwoHanded(ptItem))
			*pfFits = fFits = TRUE;
		if (D2CommonITEMSIsA(ptItem, 71))
			*pfFits = fFits = TRUE;
		break;
	case 561:
		if (D2CommonITEMSIsA(ptItem, 30))
			*pfFits = fFits = TRUE;
		if (D2CommonITEMSIsA(ptItem, 71))
			*pfFits = fFits = TRUE;
		break;
	}
	if (fFits && !D2CommonITEMSTestFitsInventorySpace(ptItem, ptHire, 0, 0, 0))
		fFits = FALSE;
	return fFits;
}

static BOOL UIInvCursorInBox(int nLeft, int nTop, int nRight, int nBottom)
{
	int nX, nY;

	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	return nX >= nLeft && nX <= nRight && nY >= nTop && nY <= nBottom;
}

void __fastcall UIInvDrawHirelingPlace(UNIT *ptHire)
{
	UNIT *ptCursor;
	BOOL fFits;
	int nLoc;
	BYTE bWidth;
	BYTE bHeight;

	ptCursor = (UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory);
	if (!ptCursor)
		return;
	for (nLoc = 0; nLoc < 11; nLoc++)
	{
		if (sgatInvHireBodyLocs[nLoc].Left <= 0 || !UIInvCursorInBox(sgatInvHireBodyLocs[nLoc].Left, sgatInvHireBodyLocs[nLoc].Top, sgatInvHireBodyLocs[nLoc].Right, sgatInvHireBodyLocs[nLoc].Bottom))
			continue;
		ITEMSGetItemDimensions(ptCursor, &bWidth, &bHeight);
		fFits = FALSE;
		if (D2CommonITEMSTestTypeBodyLocEqual(ptCursor, nLoc) && UIInvTestHirelingItem(ptHire, ptCursor, &fFits) && D2CommonITEMSTestFitsInventorySpace(ptCursor, ptHire, 0, 0, 0))
			INV_BOX_LOC(&sgatInvHireBodyLocs[nLoc], sgabInvDrawColors[1]);
		else
			INV_BOX_LOC(&sgatInvHireBodyLocs[nLoc], sgabInvDrawColors[0]);
	}
}

struct INVHIREELEMENT
{
	int nMinStat;
	int nMaxStat;
	int nColor;
};

static void __fastcall UIInvDrawHirelingStats(UNIT *ptHire)
{
	char szText[128];
	DWORD nRow;
	DIFFICULTYLEVELSTXT *ptDifficulty;
	UNIT *ptWeapon;
	DWORD dwFont;
	int nColor;
	int nValue;
	int nMax;
	int nLeft;
	int nRight;
	int nY;
	int nBonus;
	int nLimit;
	int nMinPercent;
	int nMaxPercent;
	int nDamage;
	int nPart;
	int nPartMax;
	int nOut;
	int i;

	if (!ptHire)
		return;
	dwFont = D2WinFontSet(0);
	for (nRow = 0; nRow < 12; nRow++)
	{
		nColor = 0;
		Unicode wszText[128];
		nValue = StatsUnitGetValue(ptHire, sgatInvHireStats[nRow].nStat);
		if (nValue != (int)StatsUnitGetBaseValue(ptHire, sgatInvHireStats[nRow].nStat))
			nColor = 3;
		nLeft = sgatInvHireStats[nRow].nLeft + gnUiPanelX;
		nRight = sgatInvHireStats[nRow].nRight + gnUiPanelX;
		nY = sgatInvHireStats[nRow].nY - gnUiPanelY - 2;
		switch (sgatInvHireStats[nRow].nStat)
		{
		case 6:
			nMax = StatsUnitCalcMaxHp(ptHire) >> 8;
			nValue = (int)(RosterPetsGetLife(ptHire->dwId) * nMax) / 100;
			SStrPrintf(szText, 128, "%d / %d", nValue, nMax);
			Unicode::toUnicode(wszText, szText, 128);
			break;
		case 21:
		{
			ptWeapon = NULL;
			nDamage = 0;
			nBonus = StatsUnitGetValue(ptHire, 25);
			nMinPercent = StatsUnitGetValue(ptHire, 18);
			nMaxPercent = StatsUnitGetValue(ptHire, 17);
			if (ptHire->ptInventory)
				ptWeapon = (UNIT *)INVENTORYGetLocSlot(ptHire->ptInventory, 4);
			nMax = StatsUnitGetValue(ptHire, 22);
			if (ptWeapon)
			{
				if (D2CommonITEMSGetTypeTwoHanded(ptWeapon))
				{
					nValue += StatsUnitGetValue(ptHire, 23);
					nMax += StatsUnitGetValue(ptHire, 24);
				}
				nPart = ITEMSGetTypeStrBonus(ptWeapon);
				if (nPart)
					nBonus += StatsUnitGetValue(ptHire, 0) * nPart / 100;
				nPart = ITEMSGetTypeDexBonus(ptWeapon);
				if (nPart)
					nBonus += StatsUnitGetValue(ptHire, 2) * nPart / 100;
				nOut = 0;
				nBonus += SkillsGetItemSkillValueAny(ptHire, 0, ptWeapon, &nOut, 0, 0);
				nDamage = (int)StatsGetTotalValue(ptWeapon, 111);
			}
			else if (ptHire->dwClassId == 271)
				nBonus += StatsUnitGetValue(ptHire, 2);
			else
				nBonus += StatsUnitGetValue(ptHire, 0);
			if (StatsGetState(ptHire, 16))
			{
				SkillsAddListRange(ptHire, &nValue, &nMax, COMPOSITIsRangedAttack(ptHire));
				nColor = 1;
			}
			nValue = (nMinPercent + nBonus + 100) * nValue / 100 + nDamage;
			nMax = (nMaxPercent + nBonus + 100) * nMax / 100 + nDamage;
			INVHIREELEMENT atElements[4] = { { 48, 49, 1 }, { 50, 51, 9 }, { 52, 53, 3 }, { 54, 55, 3 } };

			for (i = 0; i < 4; i++)
			{
				nPart = StatsUnitGetValue(ptHire, atElements[i].nMinStat);
				nPartMax = StatsUnitGetValue(ptHire, atElements[i].nMaxStat);
				if (nPart || nPartMax)
					nColor = atElements[i].nColor;
				nValue += nPart;
				nMax += nPartMax;
			}
			int nBurn = StatsUnitGetValue(ptHire, 57);
			int nBurnMax = StatsUnitGetValue(ptHire, 58);
			if (nBurn || nBurnMax)
			{
				int nLength = StatsUnitGetValue(ptHire, 59);
				nColor = 2;
				nValue += nLength * nBurn >> 8;
				nMax += nLength * nBurnMax >> 8;
			}
			SStrPrintf(szText, 128, "%d-%d", nValue, nMax);
			Unicode::toUnicode(wszText, szText, 128);
			break;
		}
		case 31:
			nValue = UnitCalcArmorClassWithBonus(ptHire);
			if (StatsUnitTestArmorClassRaised(ptHire))
				nColor = 3;
			StrFormatInt(wszText, nValue, 128);
			break;
		case 39:
		case 41:
		case 43:
		case 45:
			ptDifficulty = (DIFFICULTYLEVELSTXT *)DataTblsGetDifficultyLevel(GameGetDifficulty());
			nBonus = 0;
			switch (sgatInvHireStats[nRow].nStat)
			{
			case 39:
				if (D2CommonOrdinal10540((DWORD)ptHire))
					nColor = 3;
				if (D2CommonOrdinal10547((DWORD)ptHire))
					nColor = 1;
				nBonus = StatsUnitGetValue(ptHire, 40);
				break;
			case 41:
				if (D2CommonOrdinal10542((DWORD)ptHire))
					nColor = 3;
				if (D2CommonOrdinal10549((DWORD)ptHire))
					nColor = 1;
				nBonus = StatsUnitGetValue(ptHire, 42);
				break;
			case 43:
				if (D2CommonOrdinal10541((DWORD)ptHire))
					nColor = 3;
				if (D2CommonOrdinal10548((DWORD)ptHire))
					nColor = 1;
				nBonus = StatsUnitGetValue(ptHire, 44);
				break;
			case 45:
				if (D2CommonOrdinal10543((DWORD)ptHire))
					nColor = 3;
				if (D2CommonOrdinal10550((DWORD)ptHire))
					nColor = 1;
				nBonus = StatsUnitGetValue(ptHire, 46);
				break;
			}
			if (GameIsExpansion())
				nValue += ptDifficulty->ResistPenalty;
			else
			{
				switch (GameGetDifficulty())
				{
				case 1:
					nValue -= 20;
					break;
				case 2:
					nValue -= 50;
					break;
				}
			}
			nLimit = nBonus + 75 < 95 ? nBonus + 75 : 95;
			if (nValue >= nLimit)
			{
				nValue = nLimit;
				nColor = 4;
			}
			StrFormatInt(wszText, nValue, 128);
			break;
		default:
			StrFormatInt(wszText, nValue, 128);
			break;
		}
		if (!sgatInvHireStats[nRow].nLeft)
			D2WinFontDrawText(wszText, nRight - D2WinFontGetTextWidth(wszText), nY, nColor, 0);
		else if (!sgatInvHireStats[nRow].nRight)
			D2WinFontDrawText(wszText, nLeft, nY, nColor, 0);
		else
			UICharDrawTextCentered(nLeft, nY, nRight, (WORD *)wszText, nColor);
	}
	D2WinFontSet(dwFont);
}

#define INV_DRAW_HIRE_PIC(nLoc, nPic, nPicFrame, nPos) \
	do { \
		tCelContext.hCelFile = sgahInvPics[nPic]; \
		tCelContext.dwFrame = (nPicFrame); \
		D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[nLoc].Left + sgatInvBodyPicPos[nPos].nX, sgatInvHireBodyLocs[nLoc].Bottom + sgatInvBodyPicPos[nPos].nY, -1, 5, 0); \
	} while (0)

static void __fastcall UIInvDrawHirelingPictures(UNIT *ptHire)
{
	D2CELCONTEXT tCelContext;
	DWORD dwInventory;
	UNIT *ptRight;
	UNIT *ptLeft;
	BOOL fTwoHanded;

	dwInventory = ptHire->ptInventory;
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (!dwInventory || !INVENTORYGetLocSlot(dwInventory, 3))
		INV_DRAW_HIRE_PIC(3, 0, 0, 0);
	if (!dwInventory || !INVENTORYGetLocSlot(dwInventory, 1))
		INV_DRAW_HIRE_PIC(1, 3, 1, 3);
	ptRight = dwInventory ? (UNIT *)INVENTORYGetLocSlot(dwInventory, 4) : NULL;
	ptLeft = dwInventory ? (UNIT *)INVENTORYGetLocSlot(dwInventory, 5) : NULL;
	fTwoHanded = dwInventory ? INVENTORYTestCanEquipSlot(ptHire, dwInventory) == 2 : FALSE;
	if (!ptLeft)
	{
		tCelContext.hCelFile = sgahInvPics[5];
		tCelContext.dwFrame = 0;
		if (ptRight)
		{
			if (!fTwoHanded)
				D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[5].Left + sgatInvBodyPicPos[9].nX, sgatInvHireBodyLocs[5].Bottom + sgatInvBodyPicPos[9].nY, -1, 5, 0);
		}
		else
			D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[5].Left + sgatInvBodyPicPos[9].nX, sgatInvHireBodyLocs[5].Bottom + sgatInvBodyPicPos[9].nY, -1, 5, 0);
	}
	if (!ptRight)
	{
		tCelContext.hCelFile = sgahInvPics[5];
		tCelContext.dwFrame = 0;
		if (ptLeft)
		{
			if (!fTwoHanded)
				D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[4].Left + sgatInvBodyPicPos[8].nX, sgatInvHireBodyLocs[4].Bottom + sgatInvBodyPicPos[8].nY, -1, 5, 0);
		}
		else
			D2GfxScaleDrawCel(&tCelContext, sgatInvHireBodyLocs[4].Left + sgatInvBodyPicPos[8].nX, sgatInvHireBodyLocs[4].Bottom + sgatInvBodyPicPos[8].nY, -1, 5, 0);
	}
}

static const INVHIRELABEL sgatInvHireLabels[12] =
{
	{ 15, 0, 236, 4058 },
	{ 145, 0, 236, 4057 },
	{ 200, 0, 236, 4059 },
	{ 15, 0, 281, 4060 },
	{ 15, 0, 305, 4062 },
	{ 15, 0, 329, 4061 },
	{ 15, 0, 353, 4064 },
	{ 180, 245, 281, 4071 },
	{ 180, 245, 305, 4072 },
	{ 180, 245, 329, 4073 },
	{ 180, 245, 353, 4074 },
	{ 180, 0, 214, 4068 },
};
extern const int gnInvUnused6fba90f8 = 4;
static void UIInvDrawHirelingName(UNIT *ptHire)
{
	DWORD dwFont;
	Unicode *pwc;

	Unicode wszName[60];
	dwFont = D2WinFontSet(6);
	Unicode::strncpy(wszName, (const Unicode *)UnitGetName(ptHire), 60);
	wszName[59] = 0;
	pwc = &wszName[59];
	while (D2WinFontGetTextWidth(wszName) > 160)
	{
		pwc--;
		*pwc = 0;
	}
	D2WinFontDrawText(wszName, gnUiPanelX + 15, 214 - gnUiPanelY, 0, 0);
	D2WinFontSet(dwFont);
}

static void UIInvDrawHirelingLabels(void)
{
	DWORD i;
	WORD *pwszSecond;
	DWORD dwFont;
	int nLeft;
	int nRight;
	int nY;

	dwFont = D2WinFontSet(6);
	for (i = 0; i < 12; i++)
	{
		Unicode wszLabel[100];

		Unicode::strncpy(wszLabel, (const Unicode *)D2LangStrGetStringByIndex(sgatInvHireLabels[i].wString), 99);
		wszLabel[99] = 0;
		nLeft = sgatInvHireLabels[i].nLeft + gnUiPanelX;
		nRight = sgatInvHireLabels[i].nRight + gnUiPanelX;
		nY = sgatInvHireLabels[i].nY - gnUiPanelY;
		if (UICharSplitText((WORD *)wszLabel, &pwszSecond))
		{
			UICharDrawTextCentered(nLeft, nY - 4, nRight, (WORD *)wszLabel, 0);
			UICharDrawTextCentered(nLeft, nY + 4, nRight, pwszSecond, 0);
		}
		else if (nRight)
			UICharDrawTextCentered(nLeft, nY, nRight, (WORD *)wszLabel, 0);
		else
			D2WinFontDrawText(wszLabel, nLeft, nY, 0, 0);
	}
	D2WinFontSet(dwFont);
}

static void UIInvDrawHirelingItems(UNIT *ptHire)
{
	DWORD dwInventory;
	UNIT *ptItem;
	int nLoc;
	int nX;
	int nY;
	BYTE bWidth;
	BYTE bHeight;

	dwInventory = ptHire->ptInventory;
	if (!dwInventory)
		return;
	for (nLoc = 0; nLoc < 11; nLoc++)
	{
		ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, nLoc);
		if (!ptItem)
			continue;
		ITEMSGetItemDimensions(ptItem, &bWidth, &bHeight);
		nX = (sgatInvHireBodyLocs[nLoc].Width - bWidth * sgtInvHirelingSlotsInfo.BoxWidth) / 2 + sgatInvHireBodyLocs[nLoc].Left;
		nY = (sgatInvHireBodyLocs[nLoc].Height - bHeight * sgtInvHirelingSlotsInfo.BoxWidth) / 2 + sgatInvHireBodyLocs[nLoc].Top;
		GfxItemDrawInPanel(ptItem, nX, nY);
#line 12462
		if (sghSelItem == ptItem && ITEMSGetTypeHasInv(ptItem) && ITEMSGetTypeGemSockets(ptItem) > 0 && ITEMSDataTestFlagsDebug(ptItem, 2048))
			UIInvDrawSockets(ptItem, &sgtInvHirelingSlotsInfo, nX, nY);
	}
}

void __fastcall UIInvDrawHirelingPanel(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptHire;
	DWORD dwId;

	if (!GameIsExpansion())
		return;
	dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE);
	ptHire = NULL;
	if (dwId != (DWORD)-1)
		ptHire = UnitGetFromId(dwId, 1);
	if (!ptHire)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	UIInvCopyInventoryRows();
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghInvNpcInv;
	tCelContext.dwDirection = 0;
	INV_DRAW_QUARTERS(tCelContext);
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = (sgdwInv6fbf8d28 != 0) + 10;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 63, -1, 5, 0);
	UIInvDrawHirelingName(ptHire);
	UIInvDrawHirelingLabels();
	UIInvDrawHirelingStats(ptHire);
	UIInvDrawHirelingPictures(ptHire);
	UIInvDrawHirelingItems(ptHire);
	UIInvDrawHirelingPlace(ptHire);
	UIInvDrawDesc(ptHire, FALSE);
}

void __stdcall UIInvHirelingOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptHire;
	DWORD dwId;

	dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE);
	ptHire = NULL;
	if (dwId != (DWORD)-1)
		ptHire = UnitGetFromId(dwId, 1);
	if (!ptHire)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptMsg->dwHandled = 0;
	if (!UIInvCursorInBox(0, 0, gnScreenWidth / 2, gnScreenHeight - 49))
		return;
	if (UIInvCursorInBox(gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 95, gnUiPanelX + 304, gnScreenHeight + gnUiPanelY - 63))
	{
		sgdwInv6fbf8d28 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIInvHirelingOnLButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptHire;
	UNIT *ptCursor;
	UNIT *ptItem;
	DWORD dwId;
	int nLoc;

	dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE);
	if (dwId == (DWORD)-1)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptHire = UnitGetFromId(dwId, 1);
	if (!ptHire)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptMsg->dwHandled = 0;
	CursorOnButtonUp(ptMsg);
	sgdwInv6fbf8d28 = 0;
	if (!UIInvCursorInBox(0, 0, gnScreenWidth / 2, gnScreenHeight - 49))
		return;
	if (UIInvCursorInBox(gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 95, gnUiPanelX + 304, gnScreenHeight + gnUiPanelY - 63))
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		UIChangeState(36, 2, 0);
	}
	else
	{
		ptCursor = (UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory);
		for (nLoc = 0; nLoc < 11; nLoc++)
		{
			if (sgatInvHireBodyLocs[nLoc].Left <= 0 || !UIInvCursorInBox(sgatInvHireBodyLocs[nLoc].Left, sgatInvHireBodyLocs[nLoc].Top, sgatInvHireBodyLocs[nLoc].Right, sgatInvHireBodyLocs[nLoc].Bottom))
				continue;
			if (ptCursor)
			{
				BOOL fFits = FALSE;

				if (D2CommonITEMSTestTypeBodyLocEqual(ptCursor, nLoc) && D2CommonITEMSTestFitsInventorySpace(ptCursor, ptHire, 0, 0, 0) && UIInvTestHirelingItem(ptHire, ptCursor, &fFits))
				{
					ItemCreateStatList(ptCursor);
					SoundInstCreateOrReuse(ItemGetSound(ptCursor), NULL, 0, 0, 0);
					MsgSendCommandWord(97, 0);
					ptMsg->dwHandled = 1;
					ptMsg->dwResult = 0;
					SMsgBreakHandlerChain(ptMsg);
					return;
				}
				if (D2CommonITEMSTestTypeBodyLocEqual(ptCursor, nLoc) && UIInvTestHirelingItem(ptHire, ptCursor, &fFits) && fFits)
					UnitSndPlayEventById(ptHire->dwId, 1, 85);
				else
					UnitSndPlayEventById(ptHire->dwId, 1, 84);
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
			if (ptHire->ptInventory)
			{
				ptItem = (UNIT *)INVENTORYGetLocSlot(ptHire->ptInventory, nLoc);
				if (ptItem)
				{
					ItemCreateStatList(ptItem);
					MsgSendCommandWord(97, (WORD)nLoc);
					sgdwInvPlace = 0;
					sgdwInv1013db6c = 0;
					sghSelItem = NULL;
				}
			}
		}
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}

void __stdcall UIInvHirelingOnMouseMove(_PARAMS *ptMsg)
{
	UNIT *ptHire;
	UNIT *ptItem;
	DWORD dwId;
	DWORD dwInventory;
	int nLoc;

	dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE);
	ptHire = NULL;
	if (dwId != (DWORD)-1)
		ptHire = UnitGetFromId(dwId, 1);
	if (!ptHire)
	{
		UIChangeState(36, 2, 0);
		return;
	}
	ptMsg->dwHandled = 0;
	if (!UIInvCursorInBox(0, 0, gnScreenWidth / 2, gnScreenHeight - 49))
		return;
	if (sgdwInv6fbf8d28 && !UIInvCursorInBox(gnUiPanelX + 272, gnScreenHeight + gnUiPanelY - 95, gnUiPanelX + 304, gnScreenHeight + gnUiPanelY - 63))
		sgdwInv6fbf8d28 = 0;
	dwInventory = ptHire->ptInventory;
	if (!dwInventory)
		return;
	sgnInvTextX = -1;
	sgnInvTextY = -1;
	sgnInvTextLowX = -1;
	sgnInvTextLowY = -1;
	sgnInvPlaceX = -1;
	sgnInvPlaceY = -1;
	sgdwInvPlace = 0;
	sgdwInv1013db6c = 0;
	sghSelItem = NULL;
	sghInv1013db7c = NULL;
	if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory))
		return;
	for (nLoc = 0; nLoc < 11; nLoc++)
	{
		if (sgatInvHireBodyLocs[nLoc].Left <= 0 || !UIInvCursorInBox(sgatInvHireBodyLocs[nLoc].Left, sgatInvHireBodyLocs[nLoc].Top, sgatInvHireBodyLocs[nLoc].Right, sgatInvHireBodyLocs[nLoc].Bottom))
			continue;
		ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, nLoc);
		if (ptItem)
		{
			sgdwInv1013db6c = 1;
			if (ptItem != sghInv1013db7c)
			{
				sgnInvTextX = (sgatInvHireBodyLocs[nLoc].Right + sgatInvHireBodyLocs[nLoc].Left) / 2;
				sgnInvTextY = sgatInvHireBodyLocs[nLoc].Top;
				sgnInvTextLowX = sgnInvTextX;
				sgnInvTextLowY = sgatInvHireBodyLocs[nLoc].Bottom;
				sghSelItem = ptItem;
				sghInv1013db7c = ptItem;
			}
		}
	}
}

static Unicode sgawszInvCubeRecipeWork[4096];

void __fastcall UIInvOpenRecipeScroll(const Unicode *pwszText, int nLanguage, DWORD dwColor)
{
	Unicode::strcpy(sgawszInvCubeRecipeWork, pwszText);
	sgdwInvRecipeColor = dwColor;
	UIChangeState(37, 0, 0);
}

void __fastcall UIInvDrawRecipeScroll(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwFont;

	if (!GameIsExpansion() || !UIGetState(37))
		return;
	if (!sghInv6fbf8d0c)
	{
		sghInv6fbf8d0c = UILoadCel("menu\\recipescroll");
		if (!sghInv6fbf8d0c)
			return;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghInv6fbf8d0c;
	tCelContext.dwDirection = 0;
	INV_DRAW_QUARTERS(tCelContext);
	dwFont = D2WinFontSet(4);
	D2WinFontDrawText(sgawszInvCubeRecipeWork, gnUiPanelX + 80, 130 - gnUiPanelY, sgdwInvRecipeColor, 0);
	D2WinFontSet(dwFont);
}

void __stdcall UIInvRecipeScrollOnLButtonDown(_PARAMS *ptMsg)
{
	if (UIInvCursorInBox(0, 0, gnScreenWidth / 2, gnScreenHeight - 49))
	{
		UIChangeState(37, 1, 0);
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}
