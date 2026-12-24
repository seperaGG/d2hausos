#include <stdarg.h>
#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\inv.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
#include "CmnItems.h"
typedef int InvPad01; typedef int InvPad02; typedef int InvPad03; typedef int InvPad04; typedef int InvPad05; typedef int InvPad06; typedef int InvPad07; typedef int InvPad08; typedef int InvPad09; typedef int InvPad10; typedef int InvPad11; typedef int InvPad12;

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

static struct
{
	PFNINVBODYLOC apfnInvBodyLoc[11];
	INVWEAPONCLASS atInvWeaponClass[11];
	BYTE field_42[6];
	BYTE abAtInvSpeedName[40];
	int aanInvSpeed[18][5];
	int aanInvSpeedColumn[5][2];
	BYTE field_1fc[4];
	INVSPELLROW atInvSpellRow[10];
	DWORD dwInvSpellRows;
	BYTE field_27c[4];
	int aanInvBodyPicPos[10][2];
	INVTAB atInvTab[4];
	int nInvTabs;
} sgtInvDataBlock =
{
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
	},
	{
		{ 36, 4077 },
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
	},
	{ 0 },
	{
		248, 15, 1, 0, 0, 0, 249, 15, 2, 0, 0, 0, 250,
		15, 3, 0, 0, 0, 251, 15, 4, 0, 0, 0, 252, 15,
		5, 0, 0, 0, 253, 15, 6, 0, 0, 0, 254, 15,
	},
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
	},
	{ { 0, 2 }, { 1, 4 }, { 1, 4 }, { 0, 3 }, { 0, 3 } },
	{ 0 },
	{
		{ 13, 20, 1 },
		{ 14, 40, 1 },
		{ 15, 60, 1 },
		{ 16, 80, 1 },
		{ 17, 100, 1 },
		{ 18, 20 },
		{ 19, 40 },
		{ 20, 60 },
		{ 21, 80 },
		{ 22, 100 },
	},
	10,
	{ 0 },
	{
		{ 455, 158 },
		{ 456, 203 },
		{ 571, 230 },
		{ 455, 59 },
		{ 340, 232 },
		{ 528, 58 },
		{ 414, 203 },
		{ 528, 203 },
		{ 571, 157 },
		{ 340, 157 },
	},
	{ { 42, 20, 4036 }, { 121, 20, 4037 }, { 201, 20, 4038 }, { 281, 20, 4039 } },
	4,
};
static int sgnInvPageTabRow = 3;
static int sgnInvPageTabs = 4;
static int sgaanInvPageTabX[4][4] =
{
	{ 273 }, { 169, 273 }, { 169, 221, 273 }, { 115, 169, 221, 273 },
};
static int sgn100faf94 = 4;
typedef PFNINVBODYLOC T_sgapfnInvBodyLoc[11]; typedef INVWEAPONCLASS T_sgatInvWeaponClass[11];
#define sgapfnInvBodyLoc (*(T_sgapfnInvBodyLoc *)((BYTE *)&sgtInvDataBlock + 0))
#define sgatInvWeaponClass (*(T_sgatInvWeaponClass *)((BYTE *)&sgtInvDataBlock + 44))
typedef INVNAMEDVALUE T_sgatInvSpeedName[7];
#define sgatInvSpeedName (*(T_sgatInvSpeedName *)((BYTE *)&sgtInvDataBlock + 116))
typedef int T_sgaanInvSpeed[18][5];
#define sgaanInvSpeed (*(T_sgaanInvSpeed *)((BYTE *)&sgtInvDataBlock + 156))
typedef int T_sgaanInvSpeedColumn[5][2];
#define sgaanInvSpeedColumn (*(T_sgaanInvSpeedColumn *)((BYTE *)&sgtInvDataBlock + 516))
typedef INVSPELLROW T_sgatInvSpellRow[10];
#define sgatInvSpellRow (*(T_sgatInvSpellRow *)((BYTE *)&sgtInvDataBlock + 560))
typedef DWORD T_sgdwInvSpellRows;
#define sgdwInvSpellRows (*(T_sgdwInvSpellRows *)((BYTE *)&sgtInvDataBlock + 680))
typedef int T_sgaanInvBodyPicPos[10][2];
#define sgaanInvBodyPicPos (*(T_sgaanInvBodyPicPos *)((BYTE *)&sgtInvDataBlock + 688))
typedef INVTAB T_sgatInvTab[4];
#define sgatInvTab (*(T_sgatInvTab *)((BYTE *)&sgtInvDataBlock + 768))
typedef int T_sgnInvTabs;
#define sgnInvTabs (*(T_sgnInvTabs *)((BYTE *)&sgtInvDataBlock + 840))
static struct
{
	INVRECTTXT tInvTrophyRect;
	INVRECTTXT tInvNpcRect;
	INVGRIDTXT tInvGrid;
	INVGRIDTXT tInvBankGrid;
	INVRECTTXT tInvGuildRect;
	BYTE abInvColors[5];
	BYTE field_65[3];
	DWORD dwInv1013d9f8;
	BYTE field_6c[4];
	INVRECTTXT tInvBankRect;
	INVPAGETAB atInvPageTab[4];
	INVGRIDTXT tInvTrade1Grid;
	INVRECTTXT tInvTrade1Rect;
	INVGRIDTXT tInvTrophyGrid;
	INVGRIDTXT tInvTrade2Grid;
	INVRECTTXT tInvCubeRect;
	ButtonWrapper *pInv1013dac8;
	BYTE field_13c[4];
	INVRECTTXT tInvTrade2Rect;
	DWORD dwInv1013dae0;
	EditBoxWrapper *pInv1013dae4;
	ListBoxWrapper *pInv1013dae8;
	BYTE field_15c[4];
	INVGRIDTXT tInvGuildGrid;
} sgtInvBlock = { 0 };
static struct
{
	int nInv1013db08;
	HCELFILE hInv1013db0c;
	int nInv1013db10;
	BYTE field_184[4];
	INVGRIDTXT tInvNpcGrid;
	INVGRIDTXT tInvCubeGrid;
	DIALOG *pInv1013db48;
	BYTE field_1bc[4];
	INVRECTTXT tInvRect;
} sgtInv1013db08Block = { 0 };
static struct
{
	BOOL fInvRowsCopied;
	BOOL fInvNpcRowsCopied;
	DWORD dwInvPlace;
	DWORD dwInv1013db6c;
	DWORD dwInv1013db70;
	int InventoryMode;
	UNIT *hSelItem;
	UNIT *hInv1013db7c;
	BYTE field_1f0[8];
	BYTE bInvPage;
	BYTE field_1f9[3];
	DWORD dwInv1013db8c;
	BYTE bNPCMaxPages;
	BYTE field_201[3];
	DWORD dwInv1013db94;
	DWORD dwInv1013db98;
	DWORD dwInv1013db9c;
	DWORD dwInv1013dba0;
	HCELFILE hInv1013dba4;
} sgtInvStateBlock = { 0 };
static struct
{
	DWORD dwInvBodyLoc;
	HCELFILE hInv1013dbac;
	HCELFILE hInv1013dbb0;
	HCELFILE hInv1013dbb4;
	HCELFILE hInv1013dbb8;
	HCELFILE hInv1013dbbc;
	HCELFILE hInv1013dbc0;
	HCELFILE hInvGoldButton;
} sgtInv1013dba8Block = { 0 };
static int sgnInv1013dbc8 = 0;
static DWORD sgdwInv1013dbcc = 0;
static struct
{
	BYTE field_240[20];
	INVBODYLOCTXT atInvBodyLoc[10];
	DWORD dwInv1013dcac;
	DWORD dwInv1013dcb0;
	DWORD dwInv1013dcb4;
	DWORD dwInv1013dcb8;
	DWORD dwInv1013dcbc;
	DWORD dwInv1013dcc0;
	DWORD dwInvTradeHold;
	DWORD dwInv1013dcc4;
	DWORD dwInv1013dcc8;
	DWORD dwInv1013dccc;
	DWORD dwInv1013dcd0;
	DWORD dwInv1013dcd4;
	DWORD dwInv1013dcd8;
	DWORD dwInv1013dcdc;
	DWORD dwInv1013dce0;
	DWORD dwInv1013dce4;
	DWORD dwInv1013dce8;
	DWORD dwInv1013dcec;
	DWORD dwInv1013dcf0;
	DWORD dwInv1013dcf4;
	DWORD dwInv1013dcf8;
	BYTE field_36c[4];
} sgtInvBodyLocBlock = { 0 };
static DWORD sgtInv1013dd00Block[12] = { 0 };
typedef INVRECTTXT T_sgtInvTrophyRect;
#define sgtInvTrophyRect (*(T_sgtInvTrophyRect *)((BYTE *)&sgtInvBlock + 0))
typedef INVRECTTXT T_sgtInvNpcRect;
#define sgtInvNpcRect (*(T_sgtInvNpcRect *)((BYTE *)&sgtInvBlock + 16))
typedef INVGRIDTXT T_sgtInvGrid;
#define sgtInvGrid (*(T_sgtInvGrid *)((BYTE *)&sgtInvBlock + 32))
typedef INVGRIDTXT T_sgtInvBankGrid;
#define sgtInvBankGrid (*(T_sgtInvBankGrid *)((BYTE *)&sgtInvBlock + 56))
typedef INVRECTTXT T_sgtInvGuildRect;
#define sgtInvGuildRect (*(T_sgtInvGuildRect *)((BYTE *)&sgtInvBlock + 80))
typedef BYTE T_sgabInvColors[5];
#define sgabInvColors (*(T_sgabInvColors *)((BYTE *)&sgtInvBlock + 96))
typedef DWORD T_sgdwInv1013d9f8;
#define sgdwInv1013d9f8 (*(T_sgdwInv1013d9f8 *)((BYTE *)&sgtInvBlock + 104))
typedef INVRECTTXT T_sgtInvBankRect;
#define sgtInvBankRect (*(T_sgtInvBankRect *)((BYTE *)&sgtInvBlock + 112))
typedef INVPAGETAB T_sgatInvPageTab[4];
#define sgatInvPageTab (*(T_sgatInvPageTab *)((BYTE *)&sgtInvBlock + 128))
typedef INVGRIDTXT T_sgtInvTrade1Grid;
#define sgtInvTrade1Grid (*(T_sgtInvTrade1Grid *)((BYTE *)&sgtInvBlock + 208))
typedef INVRECTTXT T_sgtInvTrade1Rect;
#define sgtInvTrade1Rect (*(T_sgtInvTrade1Rect *)((BYTE *)&sgtInvBlock + 232))
typedef INVGRIDTXT T_sgtInvTrophyGrid;
#define sgtInvTrophyGrid (*(T_sgtInvTrophyGrid *)((BYTE *)&sgtInvBlock + 248))
typedef INVGRIDTXT T_sgtInvTrade2Grid;
#define sgtInvTrade2Grid (*(T_sgtInvTrade2Grid *)((BYTE *)&sgtInvBlock + 272))
typedef INVRECTTXT T_sgtInvCubeRect;
#define sgtInvCubeRect (*(T_sgtInvCubeRect *)((BYTE *)&sgtInvBlock + 296))
typedef ButtonWrapper *T_sgpInv1013dac8;
#define sgpInv1013dac8 (*(T_sgpInv1013dac8 *)((BYTE *)&sgtInvBlock + 312))
typedef INVRECTTXT T_sgtInvTrade2Rect;
#define sgtInvTrade2Rect (*(T_sgtInvTrade2Rect *)((BYTE *)&sgtInvBlock + 320))
typedef DWORD T_sgdwInv1013dae0;
#define sgdwInv1013dae0 (*(T_sgdwInv1013dae0 *)((BYTE *)&sgtInvBlock + 336))
typedef EditBoxWrapper *T_sgpInv1013dae4;
#define sgpInv1013dae4 (*(T_sgpInv1013dae4 *)((BYTE *)&sgtInvBlock + 340))
typedef ListBoxWrapper *T_sgpInv1013dae8;
#define sgpInv1013dae8 (*(T_sgpInv1013dae8 *)((BYTE *)&sgtInvBlock + 344))
typedef INVGRIDTXT T_sgtInvGuildGrid;
#define sgtInvGuildGrid (*(T_sgtInvGuildGrid *)((BYTE *)&sgtInvBlock + 352))
typedef int T_sgnInv1013db08;
#define sgnInv1013db08 (*(T_sgnInv1013db08 *)((BYTE *)&sgtInv1013db08Block + 0))
typedef HCELFILE T_sghInv1013db0c;
#define sghInv1013db0c (*(T_sghInv1013db0c *)((BYTE *)&sgtInv1013db08Block + 4))
typedef int T_sgnInv1013db10;
#define sgnInv1013db10 (*(T_sgnInv1013db10 *)((BYTE *)&sgtInv1013db08Block + 8))
typedef INVGRIDTXT T_sgtInvNpcGrid;
#define sgtInvNpcGrid (*(T_sgtInvNpcGrid *)((BYTE *)&sgtInv1013db08Block + 16))
typedef INVGRIDTXT T_sgtInvCubeGrid;
#define sgtInvCubeGrid (*(T_sgtInvCubeGrid *)((BYTE *)&sgtInv1013db08Block + 40))
typedef DIALOG *T_sgpInv1013db48;
#define sgpInv1013db48 (*(T_sgpInv1013db48 *)((BYTE *)&sgtInv1013db08Block + 64))
typedef INVRECTTXT T_sgtInvRect;
#define sgtInvRect (*(T_sgtInvRect *)((BYTE *)&sgtInv1013db08Block + 72))
typedef BOOL T_sgfInvRowsCopied;
#define sgfInvRowsCopied (*(T_sgfInvRowsCopied *)((BYTE *)&sgtInvStateBlock + 0))
typedef BOOL T_sgfInvNpcRowsCopied;
#define sgfInvNpcRowsCopied (*(T_sgfInvNpcRowsCopied *)((BYTE *)&sgtInvStateBlock + 4))
typedef DWORD T_sgdwInvPlace;
#define sgdwInvPlace (*(T_sgdwInvPlace *)((BYTE *)&sgtInvStateBlock + 8))
typedef DWORD T_sgdwInv1013db6c;
#define sgdwInv1013db6c (*(T_sgdwInv1013db6c *)((BYTE *)&sgtInvStateBlock + 12))
typedef DWORD T_sgdwInv1013db70;
#define sgdwInv1013db70 (*(T_sgdwInv1013db70 *)((BYTE *)&sgtInvStateBlock + 16))
typedef int T_sgInventoryMode;
#define sgInventoryMode (*(T_sgInventoryMode *)((BYTE *)&sgtInvStateBlock + 20))
typedef UNIT *T_sghSelItem;
#define sghSelItem (*(T_sghSelItem *)((BYTE *)&sgtInvStateBlock + 24))
typedef UNIT *T_sghInv1013db7c;
#define sghInv1013db7c (*(T_sghInv1013db7c *)((BYTE *)&sgtInvStateBlock + 28))
typedef BYTE T_sgbInvPage;
#define sgbInvPage (*(T_sgbInvPage *)((BYTE *)&sgtInvStateBlock + 40))
typedef DWORD T_sgdwInv1013db8c;
#define sgdwInv1013db8c (*(T_sgdwInv1013db8c *)((BYTE *)&sgtInvStateBlock + 44))
typedef BYTE T_sgbNPCMaxPages;
#define sgbNPCMaxPages (*(T_sgbNPCMaxPages *)((BYTE *)&sgtInvStateBlock + 48))
typedef DWORD T_sgdwInv1013db94;
#define sgdwInv1013db94 (*(T_sgdwInv1013db94 *)((BYTE *)&sgtInvStateBlock + 52))
typedef DWORD T_sgdwInv1013db98;
#define sgdwInv1013db98 (*(T_sgdwInv1013db98 *)((BYTE *)&sgtInvStateBlock + 56))
typedef DWORD T_sgdwInv1013db9c;
#define sgdwInv1013db9c (*(T_sgdwInv1013db9c *)((BYTE *)&sgtInvStateBlock + 60))
typedef DWORD T_sgdwInv1013dba0;
#define sgdwInv1013dba0 (*(T_sgdwInv1013dba0 *)((BYTE *)&sgtInvStateBlock + 64))
typedef HCELFILE T_sghInv1013dba4;
#define sghInv1013dba4 (*(T_sghInv1013dba4 *)((BYTE *)&sgtInvStateBlock + 68))
typedef DWORD T_sgdwInvBodyLoc;
#define sgdwInvBodyLoc (*(T_sgdwInvBodyLoc *)((BYTE *)&sgtInv1013dba8Block + 0))
typedef HCELFILE T_sghInv1013dbac;
#define sghInv1013dbac (*(T_sghInv1013dbac *)((BYTE *)&sgtInv1013dba8Block + 4))
typedef HCELFILE T_sghInv1013dbb0;
#define sghInv1013dbb0 (*(T_sghInv1013dbb0 *)((BYTE *)&sgtInv1013dba8Block + 8))
typedef HCELFILE T_sghInv1013dbb4;
#define sghInv1013dbb4 (*(T_sghInv1013dbb4 *)((BYTE *)&sgtInv1013dba8Block + 12))
typedef HCELFILE T_sghInv1013dbb8;
#define sghInv1013dbb8 (*(T_sghInv1013dbb8 *)((BYTE *)&sgtInv1013dba8Block + 16))
typedef HCELFILE T_sghInv1013dbbc;
#define sghInv1013dbbc (*(T_sghInv1013dbbc *)((BYTE *)&sgtInv1013dba8Block + 20))
typedef HCELFILE T_sghInv1013dbc0;
#define sghInv1013dbc0 (*(T_sghInv1013dbc0 *)((BYTE *)&sgtInv1013dba8Block + 24))
typedef HCELFILE T_sghInvGoldButton;
#define sghInvGoldButton (*(T_sghInvGoldButton *)((BYTE *)&sgtInv1013dba8Block + 28))
typedef INVBODYLOCTXT T_sgatInvBodyLoc[10];
#define sgatInvBodyLoc (*(T_sgatInvBodyLoc *)((BYTE *)&sgtInvBodyLocBlock + 20))
typedef INVBODYLOCTXT T_sgatInvBodyLocs[11];
#define sgatInvBodyLocs (*(T_sgatInvBodyLocs *)&sgtInvBodyLocBlock)
typedef DWORD T_sgdwInv1013dcac;
#define sgdwInv1013dcac (*(T_sgdwInv1013dcac *)((BYTE *)&sgtInvBodyLocBlock + 220))
typedef DWORD T_sgdwInv1013dcb0;
#define sgdwInv1013dcb0 (*(T_sgdwInv1013dcb0 *)((BYTE *)&sgtInvBodyLocBlock + 224))
typedef DWORD T_sgdwInv1013dcb4;
#define sgdwInv1013dcb4 (*(T_sgdwInv1013dcb4 *)((BYTE *)&sgtInvBodyLocBlock + 228))
typedef DWORD T_sgdwInv1013dcb8;
#define sgdwInv1013dcb8 (*(T_sgdwInv1013dcb8 *)((BYTE *)&sgtInvBodyLocBlock + 232))
typedef DWORD T_sgdwInv1013dcbc;
#define sgdwInv1013dcbc (*(T_sgdwInv1013dcbc *)((BYTE *)&sgtInvBodyLocBlock + 236))
typedef DWORD T_sgdwInv1013dcc0;
#define sgdwInv1013dcc0 (*(T_sgdwInv1013dcc0 *)((BYTE *)&sgtInvBodyLocBlock + 240))
typedef DWORD T_sgdwInvTradeHold;
#define sgdwInvTradeHold (*(T_sgdwInvTradeHold *)((BYTE *)&sgtInvBodyLocBlock + 244))
typedef DWORD T_sgdwInv1013dcc4;
#define sgdwInv1013dcc4 (*(T_sgdwInv1013dcc4 *)((BYTE *)&sgtInvBodyLocBlock + 248))
typedef DWORD T_sgdwInv1013dcc8;
#define sgdwInv1013dcc8 (*(T_sgdwInv1013dcc8 *)((BYTE *)&sgtInvBodyLocBlock + 252))
typedef DWORD T_sgdwInv1013dccc;
#define sgdwInv1013dccc (*(T_sgdwInv1013dccc *)((BYTE *)&sgtInvBodyLocBlock + 256))
typedef DWORD T_sgdwInv1013dcd0;
#define sgdwInv1013dcd0 (*(T_sgdwInv1013dcd0 *)((BYTE *)&sgtInvBodyLocBlock + 260))
typedef DWORD T_sgdwInv1013dcd4;
#define sgdwInv1013dcd4 (*(T_sgdwInv1013dcd4 *)((BYTE *)&sgtInvBodyLocBlock + 264))
typedef DWORD T_sgdwInv1013dcd8;
#define sgdwInv1013dcd8 (*(T_sgdwInv1013dcd8 *)((BYTE *)&sgtInvBodyLocBlock + 268))
typedef DWORD T_sgdwInv1013dcdc;
#define sgdwInv1013dcdc (*(T_sgdwInv1013dcdc *)((BYTE *)&sgtInvBodyLocBlock + 272))
typedef DWORD T_sgdwInv1013dce0;
#define sgdwInv1013dce0 (*(T_sgdwInv1013dce0 *)((BYTE *)&sgtInvBodyLocBlock + 276))
typedef DWORD T_sgdwInv1013dce4;
#define sgdwInv1013dce4 (*(T_sgdwInv1013dce4 *)((BYTE *)&sgtInvBodyLocBlock + 280))
typedef DWORD T_sgdwInv1013dce8;
#define sgdwInv1013dce8 (*(T_sgdwInv1013dce8 *)((BYTE *)&sgtInvBodyLocBlock + 284))
typedef DWORD T_sgdwInv1013dcec;
#define sgdwInv1013dcec (*(T_sgdwInv1013dcec *)((BYTE *)&sgtInvBodyLocBlock + 288))
typedef DWORD T_sgdwInv1013dcf0;
#define sgdwInv1013dcf0 (*(T_sgdwInv1013dcf0 *)((BYTE *)&sgtInvBodyLocBlock + 292))
typedef DWORD T_sgdwInv1013dcf4;
#define sgdwInv1013dcf4 (*(T_sgdwInv1013dcf4 *)((BYTE *)&sgtInvBodyLocBlock + 296))
typedef DWORD T_sgdwInv1013dcf8;
#define sgdwInv1013dcf8 (*(T_sgdwInv1013dcf8 *)((BYTE *)&sgtInvBodyLocBlock + 300))
typedef HCELFILE T_sgahInvPics[7];
#define sgahInvPics (*(T_sgahInvPics *)((BYTE *)&sgtInv1013dd00Block + 0))
typedef DWORD T_sgdwInv1013dd1c;
#define sgdwInv1013dd1c (*(T_sgdwInv1013dd1c *)((BYTE *)&sgtInv1013dd00Block + 28))
typedef DWORD T_sgdwInv1013dd20;
#define sgdwInv1013dd20 (*(T_sgdwInv1013dd20 *)((BYTE *)&sgtInv1013dd00Block + 32))
typedef DWORD T_sgdwInv1013dd28;
#define sgdwInv1013dd28 (*(T_sgdwInv1013dd28 *)((BYTE *)&sgtInv1013dd00Block + 40))
typedef DWORD T_sgdwInv1013dd2c;
#define sgdwInv1013dd2c (*(T_sgdwInv1013dd2c *)((BYTE *)&sgtInv1013dd00Block + 44))

void __fastcall UIInvCutTextAfterTag(WORD *pwszText, const WORD *pwszTag);
const WORD *__fastcall UIInvGetTextAfterEndTag(const WORD *pwszText);
void __fastcall UIInvReplaceTextArgument(WORD *pwszText, int nIndex, const WORD *pwszArg);
BOOL __fastcall UIInvTestPointInPanel(int nX, int nY);
static void __fastcall UIInvCopyInventoryRows(void);
static void __fastcall UIInvDrawGridItems(UNIT *ptUnit);
static void __fastcall UIInvDrawSockets(UNIT *ptItem, INVGRIDTXT *ptGrid, int nX, int nY);
static void __fastcall UIInvDrawGridBoxes(INVGRIDTXT *ptGrid, DWORD dwX, DWORD dwY, BYTE bWidth, BYTE bHeight, int nColor);
static void __fastcall UIInvWriteQuantityName(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteDurability(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteSocketed(UNIT *hItem, Unicode *pwszText);
static WORD *__fastcall UIInvWriteRequiredLevel(WORD *pwszText, int nValue);
static WORD *__fastcall UIInvWriteRequiredStrength(WORD *pwszText, ITEMSTXT *ptItemStats, int nBonus);
static WORD *__fastcall UIInvWriteRequiredDexterity(WORD *pwszText, ITEMSTXT *ptItemStats, int nBonus);
static void __fastcall UIInvWriteDamage(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteBlockChance(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteSmiteDamage(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteDefense(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteQuantity(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static WORD *__fastcall UIInvWriteAttackSpeed(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteSpellLine(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats);
static void __fastcall UIInvWriteNamePrice(const WORD *pwszName, WORD *pwszText);
static void __fastcall UIInvDrawGemDesc(void);
static void __fastcall UIInvDrawBookDesc(void);
static void __fastcall UIInvDrawItemDesc(void);
static void __fastcall UIInvDrawTransmuteDesc(void);
BOOL __fastcall UIInvThrottleAction(void);
BOOL __fastcall UIInvTestNotTradeScreen(void);
void __stdcall UIInvOnLButtonDown(_PARAMS *ptMsg);
static void __fastcall UIInvCalcItemBox(UNIT *hItem, DWORD dwX, DWORD dwY, INVGRIDTXT *ptGrid, int *pnX, int *pnY);
static BOOL __fastcall UIInvClickGridBox(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY, INVGRIDTXT *ptGrid, BYTE bPage);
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
#define ITEMSGetType(hItem)	ITEMSGetTypeDebugRaw((DWORD)(hItem), (DWORD)D2_THIS_FILE, (DWORD)__LINE__)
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
		pwszFrom = pwszColon + 1;
	}
	else
		pwszFrom = pwszFormat;
	Unicode::strcpy(pwszDest, pwszFrom);
	for (k = 0; k < nArgs; k++)
		UIInvReplaceTextArgument(pwszDest, k, (const WORD *)awszArgs[k]);
}

void __fastcall UIInvInitColors(void)
{
	sgabInvColors[0] = (BYTE)D2WinPaletteGetColor(128, 0, 0);
	sgabInvColors[1] = (BYTE)D2WinPaletteGetColor(0, 128, 0);
	sgabInvColors[2] = (BYTE)D2WinPaletteGetColor(0, 0, 128);
	sgabInvColors[3] = (BYTE)D2WinPaletteGetColor(128, 128, 0);
	sgabInvColors[4] = (BYTE)D2WinPaletteGetColor(128, 64, 64);
}

BOOL __fastcall UIInvTestPointInPanel(int nX, int nY)
{
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
		return TRUE;
	return FALSE;
}

static inline const WORD *UIInvClassName(DWORD nClass)
{
#line 1450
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
	}
	return NULL;
}

void __fastcall UIInvWriteItemName(UNIT *ptItem, WORD *pwszName, int MaxLen)
{
	ITEMSTXT *ptItemStats;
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
	char szAffix[512];
	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	Len = 0;
	dwClassId = ptItem->dwClassId;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(dwClassId);
#line 1495
	D2ASSERT(ptItemStats);
#line 1496
	nType = (int)ITEMSGetTypeDebug(ptItem);
#line 1508
	if (ITEMSDataTestFlagsDebug(ptItem, 16))
	{
		switch (D2CommonITEMSDataGetModType(ptItem))
		{
		case 1:
			pPrefix = (LOWQUALITYITEMSTXT *)ItemTblsGetLowQualityItem(D2CommonITEMSDataGetUniqueOrSetRow(ptItem));
#line 1516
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
				Unicode wszOwner[18];
				Unicode wszLevel[3];

				SStrPrintf(szText, 3, "%d", ITEMSDataGetEarLevel(ptItem));
				Unicode::win2Unicode(wszLevel, szText, 3);
				if (!StrGetUseLanguage())
				{
					SStrPrintf(szText, 18, "%s's", ITEMSGetNameBuffer(ptItem));
					Unicode::win2Unicode(wszOwner, szText, 18);
				}
				else
				{
					char szParen[2];
					Unicode wszParen[2];
					Unicode wszName[18];

					strcpy(szParen, "(");
					Unicode::win2Unicode(wszParen, szParen, 2);
					D2LangUnicodestrcpy(wszOwner, wszParen);
					SStrPrintf(szText, 16, "%s", ITEMSGetNameBuffer(ptItem));
					Unicode::win2Unicode(wszName, szText, 16);
					D2LangUnicodestrcat(wszOwner, wszName);
					strcpy(szParen, ")");
					Unicode::win2Unicode(wszParen, szParen, 2);
					D2LangUnicodestrcat(wszOwner, wszParen);
				}
#line 1670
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
				UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1717), wszOwner, ptItemStats->wszName, NULL);
				D2LangUnicodestrcat(pwszName, wszText);
			}
			else
			{
				dwItem80 = ptItem->ptInventory;
#line 1695
				if (ITEMSDataTestFlagsDebug(ptItem, 2048) && INVENTORYGetCategoryListCount(dwItem80))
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
			{
			int nPrefix = ITEMSDataGetRarePrefix(ptItem);
			ptRarePrefix = (RAREAFFIXTXT *)ItemTblsGetRareAffix(nPrefix);
			ptRareSuffix = (RAREAFFIXTXT *)ItemTblsGetRareAffix(ITEMSDataGetRareSuffix(ptItem));
			if (ptRarePrefix)
			{
				if (ptRarePrefix->wNameString)
				{
					Len = Unicode::strlen((const WORD *)D2LangStrGetStringByIndex(ptRarePrefix->wNameString));
					D2LangUnicodestrcpy(wszFirst, (const WORD *)D2LangStrGetStringByIndex(ptRarePrefix->wNameString));
				}
				else
				{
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
#line 1828
			D2ASSERT(Len < MaxLen); D2ASSERT(Len < MaxLen);
			D2LangUnicodestrcpy(wszBuilt, UIInvGetTextAfterEndTag(ptItemStats->wszName));
			D2LangUnicodestrcat(wszBuilt, pwszF9e);
			Unicode wszText[100] = {0};
			UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1718), wszFirst, wszSecond, NULL);
			D2LangUnicodestrcat(wszBuilt, wszText);
			D2LangUnicodestrcat(pwszName, wszBuilt);
			}
			break;
		case 7:
			ptUnique = (UNIQUEITEMSTXT *)ItemTblsGetUniqueItem(D2CommonITEMSDataGetUniqueOrSetRow(ptItem));
#line 1846
			D2ASSERT(ptUnique);
			if (!ptItemStats->SkipName)
			{
				D2LangUnicodestrcpy(pwszName, UIInvGetTextAfterEndTag(ptItemStats->wszName));
				D2LangUnicodestrcat(pwszName, pwszF9e);
			}
			D2LangUnicodestrcat(pwszName, UIInvGetTextAfterEndTag((const WORD *)D2LangStrGetStringByIndex(ptUnique->wNameString)));
			break;
		case 5:
			{
			ptSet = (SETITEMSTXT *)ItemTblsGetSetItem(D2CommonITEMSDataGetUniqueOrSetRow(ptItem));
#line 1875
			D2ASSERT(ptSet);
			for (i = 0; i < 6; i++)
			{
				ptSetInfo = (SETITEMINFO *)&ptSet->item1 + i;
#line 1880
				D2ASSERT(ptSetInfo);
				if (ptItemStats->code == ptSetInfo->item)
					break;
			}
			D2LangUnicodestrcpy(pwszName, UIInvGetTextAfterEndTag(ptItemStats->wszName));
			D2LangUnicodestrcat(pwszName, pwszF9e);
			if (!ptSet->wPrefixString || !ptSetInfo->wItemSuffixString)
				break;
			Unicode wszText[100] = {0};
			UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1719), (const WORD *)D2LangStrGetStringByIndex(ptSet->wPrefixString), (const WORD *)D2LangStrGetStringByIndex(ptSetInfo->wItemSuffixString), NULL);
			D2LangUnicodestrcat(pwszName, wszText);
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
					strcpy(szAffix, "(");
					strcat(szAffix, ptMagicSuffix->name);
					strcat(szAffix, ")");
					Len += strlen(szAffix);
					Unicode::toUnicode(wszFirst, szAffix, 512);
					D2LangUnicodestrcat(wszSecond, wszFirst);
				}
			}
			else
				wszSecond[0] = 0;
			Len += Unicode::strlen(ptItemStats->wszName) + 3;

#line 1951
			D2ASSERT(Len < MaxLen); D2ASSERT(Len < MaxLen);
			UIInvFormatText(pwszName, (const WORD *)D2LangStrGetStringByIndex(1714), wszFirst, ptItemStats->wszName, wszSecond, NULL);
			break;
		default:
#line 1960
			D2ASSERT(0);
			break;
		}
	}
	else
		D2LangUnicodestrcpy(pwszName, UIInvGetTextAfterEndTag(ptItemStats->wszName));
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
}

void __fastcall UIInvUnloadPictures(void)
{
	if (sghInv1013dba4)
	{
		ArchiveFreeCel(sghInv1013dba4);
		sghInv1013dba4 = NULL;
	}
	ArchiveFreeCel(sgahInvPics[0]);
	ArchiveFreeCel(sgahInvPics[1]);
	ArchiveFreeCel(sgahInvPics[2]);
	ArchiveFreeCel(sgahInvPics[3]);
	ArchiveFreeCel(sgahInvPics[4]);
	ArchiveFreeCel(sgahInvPics[5]);
	ArchiveFreeCel(sgahInvPics[6]);
	ArchiveFreeCel(sghInvGoldButton);
	sgahInvPics[0] = NULL;
	sgahInvPics[1] = NULL;
	sgahInvPics[2] = NULL;
	sgahInvPics[3] = NULL;
	sgahInvPics[4] = NULL;
	sgahInvPics[5] = NULL;
	sgahInvPics[6] = NULL;
	sghInvGoldButton = NULL;
}

static void __fastcall UIInvDrawTransmuteDesc(void)
{
	const WORD *pwszF9e;
	ITEMSTXT *ptOldItemStats;
	ITEMSTXT *ptNewItemStats;
	DWORD dwIndex;
	int nWidth;
	int nHeight;

	Unicode wszText[1024];
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	if (!ITEMSTestTypeTransmogrify(sghSelItem))
		return;
	ptOldItemStats = (ITEMSTXT *)ItemTblsGetItemStats(sghSelItem->dwClassId);
#line 3160
	D2ASSERT(ptOldItemStats);
	dwIndex = 0;
	ptNewItemStats = (ITEMSTXT *)ItemTblsFindItemByCode(ptOldItemStats->TMogType, &dwIndex);
#line 3163
	D2ASSERT(ptNewItemStats);
	Unicode::strcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(5387));
	Unicode::strcpy(wszText, ptNewItemStats->wszName);
	Unicode::strcat(wszText, pwszF9e);
	Unicode::strcat(wszText, (const WORD *)D2LangStrGetStringByIndex(5387));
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

static inline DWORD UIInvGetClassId(UNIT *hItem)
{
	return hItem->dwClassId;
}

static void UIInvDrawDesc(void)
{
	const WORD *pwszF9e;
	UNIT *ptPlayer;
	ITEMSTXT *ptItemStats;
	QUALITYITEMSTXT *ptHiquality;
	BOOL fStrOk;
	BOOL fDexOk;
	BOOL fLevelOk;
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
	Unicode wszDurability[256];
	Unicode wszLevel[256];
	Unicode wszStr[256];
	Unicode wszDex[256];
	Unicode wszDamage[256];
	Unicode wszBlock[256];
	Unicode wszSmite[256];
	Unicode wszDefense[256];
	Unicode wszUnid[256];
	Unicode wszFlag[256];
	Unicode wszQuantity[256];
	Unicode wszSpeed[256];
	Unicode wszName[512];
	Unicode wszMods[512];
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	Unicode wszUnused[10];
	ptPlayer = UnitGetPlayer();
	if (!UIPanelTestBeltHasUpperRows())
	{
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
			D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), 353, 381, 0, 1);
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 403 && nX <= 423 && nY >= 393 && nY <= 411)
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
			D2WinFontSetHoverText(D2LangStrGetStringByIndex(dwString), 418, 391, 0, 1);
		}
	}
	if ((sgdwInv1013db6c || sgdwInvPlace) && sghSelItem && !INVENTORYGetCursorItem(ptPlayer->ptInventory))
	{
	if (sgdwInvPlace && !sgdwInv100fabe4 && UINPCMenuIsGamble() && (int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
	{
		UIInvWriteItemName(sghSelItem, (WORD *)wszName, 128);
		Unicode::strcpy(wszUnid, (const WORD *)D2LangStrGetStringByIndex(3455));
		Unicode::strcat(wszUnid, pwszF9e);
		Unicode::strcat(wszText, wszUnid);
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
#line 3342
	if (dwQuality == 5 && ITEMSDataTestFlagsDebug(sghSelItem, 16))
	{
		UIInvDrawItemDesc();
		return;
	}
	if (ITEMSIsA(sghSelItem, ITEMTYPE_SOCKETFILLER_TYPE))
	{
		UIInvDrawGemDesc();
		return;
	}
#line 3355
	if (ITEMSGetType(sghSelItem) == ITEMTYPE_BOOK)
	{
		UIInvDrawBookDesc();
		return;
	}
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(UIInvGetClassId(sghSelItem));
#line 3374
	D2ASSERT(ptItemStats);
	if (D2CommonITEMSGetQuiver(sghSelItem))
		UIInvWriteQuantityName(sghSelItem, (WORD *)wszText, ptItemStats);
	else
	{
		UIInvWriteDurability(sghSelItem, (WORD *)wszDurability, ptItemStats);
		D2CommonITEMSTestFitsInventorySpace(sghSelItem, ptPlayer, &fStrOk, &fDexOk, &fLevelOk);
#line 3395
		if (dwQuality != 5 || ITEMSDataTestFlagsDebug(sghSelItem, 16))
		{
			nLevel = ITEMSGetRequiredLevel(sghSelItem);
			if (nLevel > 1)
			{
				if (!fLevelOk)
					nLevelColor = 1;
				UIInvWriteRequiredLevel((WORD *)wszLevel, nLevel);
			}
		}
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
			if (ptItemStats->reqstr > 0)
			{
				if (!fStrOk)
					nStrColor = 1;
				UIInvWriteRequiredStrength((WORD *)wszStr, ptItemStats, nStrBonus);
			}
			if (ptItemStats->reqdex > 0)
			{
				if (!fDexOk)
					nDexColor = 1;
				UIInvWriteRequiredDexterity((WORD *)wszDex, ptItemStats, nDexBonus);
			}
			if (D2CommonITEMSIsWeapon(sghSelItem))
			{
				if (StatsUnitCalcMinDamage(sghSelItem) >= 0 && StatsUnitCalcMaxDamage(sghSelItem) >= 0)
					UIInvWriteDamage(sghSelItem, (WORD *)wszDamage, ptItemStats);
				UIInvWriteAttackSpeed(sghSelItem, (WORD *)wszSpeed, ptItemStats);
			}
			if (D2CommonITEMSIsA(sghSelItem, 51))
			{
				if (ptPlayer->dwClassId == 3)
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
		case 5:
			nNameColor = 2;
			break;
		default:
#line 3484
			if (ITEMSDataTestFlagsDebug(sghSelItem, 2048))
				nNameColor = 5;
		}
#line 3496
		if (!ITEMSDataTestFlagsDebug(sghSelItem, 16) && (int)1 <= sgInventoryMode && (int)sgInventoryMode <= 9 && !sgdwInv100fabe4)
			nNameColor = 0;
#line 3508
		if (ITEMSDataTestFlagsDebug(sghSelItem, 16))
		{
#line 3511
			if (!ITEMSDataTestFlagsDebug(sghSelItem, 2048))
				UIInvWriteQuantity(sghSelItem, (WORD *)wszQuantity, ptItemStats);
			if (dwQuality == 3)
			{
				UIModsWriteSkillLines(sghSelItem, (WORD *)wszText, 2048);
				Unicode::strcat(wszMods, wszText);
				if (D2CommonITEMSIsA(sghSelItem, 36) && !StatsGetTotalValue(sghSelItem, 122))
				{
					wszText[0] = 0;
					UIModsWriteUndeadDamageLine(sghSelItem, (WORD *)wszText, 2048);
					Unicode::strcat(wszMods, wszText);
				}
				ptHiquality = (QUALITYITEMSTXT *)ItemTblsGetQualityItem(D2CommonITEMSDataGetUniqueOrSetRow(sghSelItem));
#line 3533
				D2ASSERT(ptHiquality);
				if (ptHiquality->wEffect1String)
				{
					Unicode::strcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(ptHiquality->wEffect1String));
					Unicode::strcat(wszText, pwszF9e);
				}
				else
					wszText[0] = 0;
				if (ptHiquality->wEffect2String)
				{
					Unicode::strcpy(wszSuffix, (const WORD *)D2LangStrGetStringByIndex(ptHiquality->wEffect2String));
					Unicode::strcat(wszSuffix, pwszF9e);
				}
				else
					wszSuffix[0] = 0;
				Unicode::strcat(wszMods, wszText);
				Unicode::strcat(wszMods, wszSuffix);
			}
			else
				UIModsWriteItemStatLines(sghSelItem, (WORD *)wszMods, 1024);
		}
		else
		{
			Unicode::strcpy(wszUnid, (const WORD *)D2LangStrGetStringByIndex(3455));
			Unicode::strcat(wszUnid, pwszF9e);
		}
#line 3556
		if (ITEMSGetType(sghSelItem) == 9)
			UIInvWriteSpellLine(sghSelItem, (WORD *)wszQuantity, ptItemStats);
		UIInvWriteItemName(sghSelItem, (WORD *)wszName, 256);
		Unicode::strcpy(wszText, UIPrependColorCode((WORD *)wszFlag, 3));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszMods, 3));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszUnid, 1));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszSpeed, 0));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszLevel, nLevelColor));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszStr, nStrColor));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszDex, nDexColor));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszDurability, 0));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszQuantity, 0));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszDamage, 0));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszSmite, 0));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszBlock, 0));
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszDefense, 0));
#line 3589
		if (ITEMSDataTestFlagsDebug(sghSelItem, 256))
			nNameColor = 1;
		Unicode::strcat(wszText, UIPrependColorCode((WORD *)wszName, nNameColor));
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
				Unicode::strcpy(wszLines, (const WORD *)D2LangStrGetStringByIndex(2205));
				Unicode::strcat(wszLines, pwszF9e);
				Unicode::strcat(wszLines, wszText);
			}
			else if (ptItemStats->code == 544763746)
			{
				Unicode::strcpy(wszText, wszLines);
				Unicode::strcpy(wszLines, (const WORD *)D2LangStrGetStringByIndex(2204));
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
#define INV_DRAW_QUARTERS(tContext) \
	do { \
		(tContext).dwFrame = 0; \
		D2GfxScaleDrawCel(&(tContext), 0, 256, -1, 5, 0); \
		(tContext).dwFrame = 1; \
		D2GfxScaleDrawCel(&(tContext), 256, 256, -1, 5, 0); \
		(tContext).dwFrame = 2; \
		D2GfxScaleDrawCel(&(tContext), 0, 431, -1, 5, 0); \
		(tContext).dwFrame = 3; \
		D2GfxScaleDrawCel(&(tContext), 256, 431, -1, 5, 0); \
	} while (0)

#define INV_BOX_LOC(ptLoc, bColor) \
	do { \
		INVBODYLOCTXT *ptBox = (ptLoc); \
		DWORD dwBoxLeft = ptBox->Left; \
		DWORD dwBoxTop = ptBox->Top; \
		if (dwBoxLeft < 640 && dwBoxTop < 480) \
			GfxDrawRect(dwBoxLeft, dwBoxTop, ptBox->Width, ptBox->Height, (bColor), 0); \
	} while (0)

#define INV_DRAW_EMPTY(tContext, dwInventory, nLoc, nPic, nFrame, nPos) \
	do { \
		if (!INVENTORYGetLocSlot(dwInventory, nLoc)) \
		{ \
			(tContext).hCelFile = sgahInvPics[nPic]; \
			(tContext).dwFrame = (nFrame); \
			D2GfxScaleDrawCel(&(tContext), sgaanInvBodyPicPos[nPos][0], \
				sgaanInvBodyPicPos[nPos][1], -1, 5, 0); \
		} \
	} while (0)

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

	if (sgdwInv1013db70 == 1)
	{
		for (i = 0; i < 4; i++)
			sgatInvPageTab[i].dwPressed = 0;
		sgInventoryMode = 1;
		dwInventory = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
		sgdwInv1013db70 = 0;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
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
		tCelContext.dwFrame = sgatInvPageTab[i].dwPressed + sgatInvPageTab[i].wFrame;
		D2GfxScaleDrawCel(&tCelContext, sgaanInvPageTabX[sgnInvPageTabRow][i], 415, -1, 5, 0);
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
		D2GfxScaleDrawCel(&tCelContext, 80 * i, 31, -1, 5, 0);
		if (!UINPCMenuIsGamble())
			D2WinFontDrawText(pwszText, ptTab->nX - nWidth / 2, ptTab->nY, nColor, 0);
	}
	D2WinFontSet(dwFont);
}

static void UIInvDrawCursorPlace(DWORD dwInventory)
{
	UNIT *ptCursorItem;
	BYTE bCursorWidth;
	BYTE bCursorHeight;

	if ((sgInventoryMode != 1 || (int)CursorGetX() >= 320) && (int)CursorGetY() < 441)
	{
		ptCursorItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
		if (ptCursorItem && sgdwInv1013db6c)
		{
			ITEMSGetItemDimensions(ptCursorItem, &bCursorWidth, &bCursorHeight);
			if (D2CommonITEMSTestTypeBodyLocEqual(ptCursorItem, sgdwInvBodyLoc) && D2CommonITEMSTestFitsInventorySpace(ptCursorItem, UnitGetPlayer(), 0, 0, 0))
			{
				INV_BOX_LOC(&sgatInvBodyLoc[sgdwInvBodyLoc - 1], sgabInvColors[1]);
			}
			else
			{
				INV_BOX_LOC(&sgatInvBodyLoc[sgdwInvBodyLoc - 1], sgabInvColors[0]);
			}
		}
	}
}

static __inline void UIInvDrawEquippedItem(UNIT *ptPlayer, DWORD dwInventory, int nLoc)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptItem;
	UNIT *ptOther;
	UNIT *ptGem;
	DWORD dwItemInventory;
	DWORD dwSocket;
	DWORD dwSocketCount;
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
		if (fTwoHanded && !D2CommonITEMSGetTypeQuivered(ptItem))
		{
			GfxItemDrawInPanel(ptItem, ((sgatInvBodyLoc[3].Width - bWidth * sgtInvGrid.BoxWidth) >> 1) + sgatInvBodyLoc[4].Left, ((sgatInvBodyLoc[3].Height - bHeight * sgtInvGrid.BoxHeight) >> 1) + sgatInvBodyLoc[4].Top);
			INV_BOX_LOC(&sgatInvBodyLoc[4], sgabInvColors[0]);
		}
		break;
	case 5:
		ptOther = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
		if (fTwoHanded && !D2CommonITEMSGetTypeQuivered(ptItem))
		{
			GfxItemDrawInPanel(ptItem, ((sgatInvBodyLoc[4].Width - bWidth * sgtInvGrid.BoxWidth) >> 1) + sgatInvBodyLoc[3].Left, ((sgatInvBodyLoc[4].Height - bHeight * sgtInvGrid.BoxHeight) >> 1) + sgatInvBodyLoc[3].Top);
			INV_BOX_LOC(&sgatInvBodyLoc[3], sgabInvColors[0]);
		}
		break;
	}
	nX = ((sgatInvBodyLocs[nLoc].Width - bWidth * sgtInvGrid.BoxWidth) >> 1) + sgatInvBodyLocs[nLoc].Left;
	nY = ((sgatInvBodyLocs[nLoc].Height - bHeight * sgtInvGrid.BoxHeight) >> 1) + sgatInvBodyLocs[nLoc].Top;
	switch (nLoc)
	{
	case 8:
		nX += 2;
		nY -= 2;
		break;
	case 3:
		nX += 3;
		break;
	case 9:
		nX += 2;
		nY -= 4;
		break;
	case 2:
	case 6:
	case 7:
	case 10:
		nY -= 2;
		break;
	}
	if (ptItem == sghSelItem && sgdwInv1013db6c)
	{
		if (CursorGetState() == 8)
			INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvColors[0]);
		else
			INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvColors[1]);
		GfxItemDrawInPanel(ptItem, nX, nY);
#line 1379
		if (!ITEMSGetTypeHasInv(ptItem) || ITEMSGetTypeGemSockets(ptItem) <= 0 || !ITEMSDataTestFlagsDebug(ptItem, 2048))
			return;
		UIInvDrawSockets(ptItem, &sgtInvGrid, nX, nY);
		return;
	}
	if (!ptOther && (D2CommonITEMSGetShoots(ptItem) || D2CommonITEMSGetQuiver(ptItem)))
		INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvColors[0]);
	else if (D2CommonITEMSTestFitsInventorySpace(ptItem, ptPlayer, 0, 0, 0) && !ItemTestStatListOrPlayerState(ptItem) && D2CommonITEMSTestEffectsActive(ptItem))
	{
#line 1424
		if (!ITEMSDataTestFlagsDebug(ptItem, 16))
			INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvColors[4]);
	}
	else
		INV_BOX_LOC(&sgatInvBodyLocs[nLoc], sgabInvColors[0]);
	GfxItemDrawInPanel(ptItem, nX, nY);
}

static void UIInvDrawEquipped(void)
{
	UNIT *ptPlayer;
	DWORD dwInventory;
	int nLoc;

	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	D2CommonUnitGetInvRecordIndex(ptPlayer, 0);
	UIInvCopyInventoryRows();
	for (nLoc = 0; nLoc < 11; nLoc++)
		UIInvDrawEquippedItem(ptPlayer, dwInventory, nLoc);
	UIInvDrawCursorPlace(dwInventory);
}

static void UIInvDrawTabHint(void)
{
	int i;

	if (sgnInv1013db08 >= sgtInvNpcRect.Left && sgnInv1013db08 <= sgtInvNpcRect.Right && sgnInv1013db10 >= 371 && sgnInv1013db10 <= sgtInvNpcRect.Bottom)
	{
		for (i = 0; i < sgnInvPageTabs; i++)
		{
			if (sgatInvPageTab[i].dwEnabled == 1 && sgnInv1013db08 > sgaanInvPageTabX[sgnInvPageTabRow][i] && sgnInv1013db08 < sgaanInvPageTabX[sgnInvPageTabRow][i] + 45 && sgnInv1013db10 > 371 && sgnInv1013db10 < 415)
			{
				D2WinFontSetHoverText(D2LangStrGetStringByIndex(sgatInvPageTab[i].wString), sgaanInvPageTabX[sgnInvPageTabRow][i] - 10, 380, 0, 0);
				break;
			}
		}
	}
}

static void UIInvDrawTradeNames(void)
{
	char szTradeGold[20];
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
	D2WinFontDrawText(wszTradeName, 25, 27, 0, 0);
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
	D2WinFontDrawText(wszTradeName, 25, 242, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(2215), 187 - D2WinFontGetTextWidth(D2LangStrGetStringByIndex(2215)) / 2, 27, 0, 0);
	Unicode wszTradeGold[15];
	SStrPrintf(szTradeGold, 15, "%d", UITradeGetPartnerGold());
	Unicode::win2Unicode(wszTradeGold, szTradeGold, 15);
	D2WinFontDrawText(wszTradeGold, 292 - D2WinFontGetTextWidth(wszTradeGold), 27, 0, 0);
	D2WinFontDrawText(D2LangStrGetStringByIndex(2215), 187 - D2WinFontGetTextWidth(D2LangStrGetStringByIndex(2215)) / 2, 242, 0, 0);
	SStrPrintf(szTradeGold, 15, "%d", UITradeGetOwnGold());
	Unicode::win2Unicode(wszTradeGold, szTradeGold, 15);
	D2WinFontDrawText(wszTradeGold, 292 - D2WinFontGetTextWidth(wszTradeGold), 242, 0, 0);
}

void __fastcall UIInvDrawPanel(void)
{
	D2CELCONTEXT tPanelContext;
	const WORD *pwszText;
	UNIT *ptPlayer;
	UNIT *ptUnit;
	UNIT *ptItem;
	UNIT *ptOther;
	DWORD dwInventory;
	int nUnitsUnused = (int)sgInventoryMode + (int)sgInventoryMode + (int)sgInventoryMode + (int)sgInventoryMode + (int)sgInventoryMode + (int)sgInventoryMode + (int)sgInventoryMode + (int)sgInventoryMode + (int)sgInventoryMode + (int)sgInventoryMode;
	DWORD dwRecord;
	DWORD dwUnitId;
	DWORD dwTick;
	DWORD dwGold;
	DWORD dwLimit;
	BOOL fTwoHanded;
	BOOL fRunning;
	int nCursorX;
	int nCursorY;
	int nX;
	int nY;
	int k;
	DWORD dwFrame;
	BYTE bPage;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	if (sgInventoryMode == 10)
		return;
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
	{
		DWORD dwNpcId;

		if (GetTickCount() > sgdwInv1013db8c)
			sgdwInv1013db8c = 0;
		if (sgdwInv1013db94 == 1 && !sgdwInv1013db8c && UINPCMenuGetActiveId(&dwNpcId))
		{
			UIInvSelectNPCTradePage(sgbInvPage);
			sgdwInv1013db94 = 0;
		}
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
		if (sghInv1013dbb4)
		{
			tPanelContext.hCelFile = sghInv1013dbb4;
			INV_DRAW_QUARTERS(tPanelContext);
		}
		ptPlayer = UnitGetPlayer();
		dwGold = StatsUnitGetValue(ptPlayer, 15);
		dwLimit = UnitCalcGoldBankLimit(ptPlayer);
		if (dwGold >= dwLimit)
			D2WinFontDrawText(D2LangStrGetStringByIndex(3993), 145, 262, 4, 0);
		else
		{
			Unicode wszGold[100];
			D2LangUnicodesprintf(100, wszGold, (DWORD)D2LangStrGetStringByIndex(4051), dwLimit);
			D2WinFontDrawText(wszGold, 78, 261, 0, 0);
		}
		bPage = sgbInvPage;
		sgbInvPage = 4;
		UIInvDrawGridItems(UnitGetPlayer());
		sgbInvPage = bPage;
		tPanelContext.hCelFile = UILoadBuySellFile();
		tPanelContext.dwFrame = sgdwInv1013dcd0 + 10;
		D2GfxScaleDrawCel(&tPanelContext, 275, 415, -1, 5, 0);
		UIInvDrawGoldButton(0);
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 275 && nX <= 315 && nY >= 380 && nY <= 420)
		{
			pwszText = (const WORD *)D2LangStrGetStringByIndex(4144);
			D2WinFontSetHoverText(pwszText, 287 - D2WinFontGetTextWidth(pwszText) / 2, 380, 0, 0);
		}
		break;
	case 14:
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
		D2GfxScaleDrawCel(&tPanelContext, 275, 415, -1, 5, 0);
		tPanelContext.hCelFile = sghInv1013dbb0;
		tPanelContext.dwFrame = sgdwInv1013dce0;
		D2GfxScaleDrawCel(&tPanelContext, 144, 292, -1, 5, 0);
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
					ArchiveFreeCel(sghInv1013dba4);
					sghInv1013dba4 = NULL;
					fRunning = FALSE;
				}
			}
			if (fRunning)
			{
				tPanelContext.hCelFile = sghInv1013dba4;
				tPanelContext.dwFrame = sgdwInv1013db9c;
				D2GfxScaleDrawCel(&tPanelContext, 320, 239, -1, 3, 0);
			}
		}
		D2WinFontSet(1);
		if (nCursorX > 275 && nCursorX < 315 && nCursorY > 380 && nCursorY < 420)
		{
			pwszText = (const WORD *)D2LangStrGetStringByIndex(4144);
			D2WinFontSetHoverText(pwszText, 289 - D2WinFontGetTextWidth(pwszText) / 2, 380, 0, 0);
		}
		else if (nCursorX > 144 && nCursorX < 184 && nCursorY > 257 && nCursorY < 297)
		{
			pwszText = (const WORD *)D2LangStrGetStringByIndex(3341);
			D2WinFontSetHoverText(pwszText, 158 - D2WinFontGetTextWidth(pwszText) / 2, 257, 0, 0);
		}
		break;
	case 15:
	case 16:
		if (!(dwRecord = GuildGetData()))
		{
#line 3976
			D2WARNMSG("Invalid state for guild operations!");
			break;
		}
		dwUnitId = GuildsGetVaultUnitId(dwRecord); ptUnit = UnitGetFromId(dwUnitId, 2);
		if (!ptUnit)
		{
#line 3983
			D2WARNMSG("Missing Guild Vault!");
			break;
		}
		if (sghInv1013dbbc)
		{
			tPanelContext.hCelFile = sghInv1013dbbc;
			INV_DRAW_QUARTERS(tPanelContext);
		}
		if ((DWORD)GuildsGetCounterA(dwRecord) >= 100000000)
			D2WinFontDrawText(D2LangStrGetStringByIndex(3993), 56, 183, 4, 0);
		else
		{
			Unicode wszGold[100];
			D2LangUnicodesprintf(100, wszGold, (DWORD)D2LangStrGetStringByIndex(4051), 100000000);
			D2WinFontDrawText(wszGold, 56, 183, 0, 0);
		}
		bPage = sgbInvPage;
		sgbInvPage = 0;
		UIInvDrawGridItems(ptUnit);
		sgbInvPage = bPage;
		tPanelContext.hCelFile = UILoadBuySellFile();
		tPanelContext.dwFrame = sgdwInv1013dcec + 10;
		D2GfxScaleDrawCel(&tPanelContext, 272, 415, -1, 5, 0);
		UIInvDrawGoldButton(4);
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 272 && nX <= 312 && nY >= 380 && nY <= 420)
			D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), 257, 380, 0, 0);
		break;
	case 17:
		if (!(dwRecord = GuildGetData()))
		{
#line 4040
			D2WARNMSG("Invalid state for guild operations!");
			break;
		}
		dwUnitId = GuildsGetTrophyCaseUnitId(dwRecord); ptUnit = UnitGetFromId(dwUnitId, 2);
		if (!ptUnit)
		{
#line 4048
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
		D2GfxScaleDrawCel(&tPanelContext, 272, 415, -1, 5, 0);
		D2WinFontSet(1);
		nX = (int)CursorGetX();
		nY = (int)CursorGetY();
		if (nX >= 272 && nX <= 312 && nY >= 380 && nY <= 420)
			D2WinFontSetHoverText(D2LangStrGetStringByIndex(4144), 257, 380, 0, 0);
		break;
	}
	tPanelContext.hCelFile = sghPanelInvChar;
	tPanelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tPanelContext, 320, 256, -1, 5, 0);
	tPanelContext.dwFrame = 5;
	D2GfxScaleDrawCel(&tPanelContext, 576, 256, -1, 5, 0);
	tPanelContext.dwFrame = 6;
	D2GfxScaleDrawCel(&tPanelContext, 320, 432, -1, 5, 0);
	tPanelContext.dwFrame = 7;
	D2GfxScaleDrawCel(&tPanelContext, 576, 432, -1, 5, 0);
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 3, 0, 0, 0);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 8, 1, 0, 1);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 9, 2, 0, 2);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 1, 3, 1, 3);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 10, 3, 0, 4);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 2, 4, 0, 5);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 6, 4, 1, 6);
	INV_DRAW_EMPTY(tPanelContext, dwInventory, 7, 4, 1, 7);
	ptOther = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
	ptItem = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
	fTwoHanded = INVENTORYTestCanEquipSlot(ptPlayer, dwInventory) == 2;
	if (!INVENTORYGetLocSlot(dwInventory, 5))
	{
		tPanelContext.hCelFile = sgahInvPics[5];
		tPanelContext.dwFrame = 0;
		if (!ptOther || !fTwoHanded)
			D2GfxScaleDrawCel(&tPanelContext, sgaanInvBodyPicPos[8][0], sgaanInvBodyPicPos[8][1], -1, 5, 0);
	}
	if (!INVENTORYGetLocSlot(dwInventory, 4))
	{
		tPanelContext.hCelFile = sgahInvPics[5];
		tPanelContext.dwFrame = 0;
		if (!ptItem || !fTwoHanded)
			D2GfxScaleDrawCel(&tPanelContext, sgaanInvBodyPicPos[9][0], sgaanInvBodyPicPos[9][1], -1, 5, 0);
	}
	tPanelContext.hCelFile = sgahInvPics[5];
	tPanelContext.dwFrame = 0;
	if (ptOther && ptItem)
	{
		if (!fTwoHanded)
		{
			if (!INVENTORYGetLocSlot(dwInventory, 5))
				D2GfxScaleDrawCel(&tPanelContext, 571, 158, -1, 5, 0);
			if (!INVENTORYGetLocSlot(dwInventory, 4))
				D2GfxScaleDrawCel(&tPanelContext, 340, 158, -1, 5, 0);
		}
	}
	else if (!ptOther && ptItem)
	{
		if (!INVENTORYGetLocSlot(dwInventory, 5))
			D2GfxScaleDrawCel(&tPanelContext, 571, 158, -1, 5, 0);
	}
	else if (ptOther && !ptItem)
	{
		if (!INVENTORYGetLocSlot(dwInventory, 4))
			D2GfxScaleDrawCel(&tPanelContext, 340, 158, -1, 5, 0);
	}
	if (sgInventoryMode == 11 && sghInv1013db0c)
	{
		tPanelContext.hCelFile = sghInv1013db0c;
		INV_DRAW_QUARTERS(tPanelContext);
		tPanelContext.hCelFile = UILoadBuySellFile();
		if (sgdwInv1013dcb0)
		{
			tPanelContext.dwFrame = 17;
			D2GfxScaleDrawCelPalette(&tPanelContext, 275, 202, -1, 5, 2);
		}
		else
		{
			tPanelContext.dwFrame = 16;
			D2GfxScaleDrawCel(&tPanelContext, 275, 202, -1, 5, 0);
		}
		if (sgdwInvTradeHold)
		{
			tPanelContext.dwFrame = 16;
			D2GfxScaleDrawCelPalette(&tPanelContext, 223, 416, -1, 5, 1);
		}
		else if (!sgdwInv1013dcac && !sgdwInv1013dcb4)
		{
			tPanelContext.dwFrame = 16;
			D2GfxScaleDrawCel(&tPanelContext, 223, 416, -1, 5, 0);
		}
		else
		{
			tPanelContext.dwFrame = 17;
			D2GfxScaleDrawCelPalette(&tPanelContext, 223, 416, -1, 5, 2);
		}
		dwFrame = 10;
		if (sgdwInv1013dcb8 == 1)
			dwFrame = 11;
		tPanelContext.dwFrame = dwFrame;
		D2GfxScaleDrawCel(&tPanelContext, 275, 416, -1, 5, 0);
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
	D2GfxScaleDrawCel(&tPanelContext, 338, 416, -1, 5, 0);
	UIInvDrawDesc();
}

static void __fastcall UIInvCopyInventoryRows(void)
{
	DWORD dwId;
	DWORD dwRecord;
	UNIT *ptUnit;

	if (!sgfInvRowsCopied)
	{
		dwRecord = D2CommonUnitGetInvRecordIndex(UnitGetPlayer(), 0);
		InvTblsGetInvRect(dwRecord, &sgtInvRect);
		InvTblsGetGrid(dwRecord, &sgtInvGrid);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[3], 0);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[2], 1);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[4], 2);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[0], 3);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[1], 4);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[5], 5);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[6], 6);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[7], 7);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[8], 8);
		InvTblsGetBodyLoc(dwRecord, &sgatInvBodyLoc[9], 9);
		InvTblsGetInvRect(6, &sgtInvTrade1Rect);
		InvTblsGetGrid(6, &sgtInvTrade1Grid);
		InvTblsGetInvRect(7, &sgtInvTrade2Rect);
		InvTblsGetGrid(7, &sgtInvTrade2Grid);
		InvTblsGetInvRect(8, &sgtInvBankRect);
		InvTblsGetGrid(8, &sgtInvBankGrid);
		InvTblsGetInvRect(9, &sgtInvCubeRect);
		InvTblsGetGrid(9, &sgtInvCubeGrid);
		InvTblsGetInvRect(10, &sgtInvGuildRect);
		InvTblsGetGrid(10, &sgtInvGuildGrid);
		InvTblsGetInvRect(11, &sgtInvTrophyRect);
		InvTblsGetGrid(11, &sgtInvTrophyGrid);
		sgfInvRowsCopied = TRUE;
	}
	if (!sgfInvNpcRowsCopied && sgInventoryMode && UINPCMenuGetActiveId(&dwId))
	{
		ptUnit = UnitGetFromId(dwId, 1);
		if (ptUnit)
		{
			dwRecord = D2CommonUnitGetInvRecordIndex(ptUnit, 0);
			InvTblsGetInvRect(dwRecord, &sgtInvNpcRect);
			InvTblsGetGrid(dwRecord, &sgtInvNpcGrid);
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
#line 905
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ptOther = NULL;
	if (!sgdwInvPlace)
		return;
	ITEMSGetItemDimensions(ptCursor, &bWidth, &bHeight);
	if (sgnInvPlaceX < 0 || sgnInvPlaceY < 0)
		return;
	if (sgInventoryMode == 1 && (int)CursorGetX() < 320)
		return;
	if ((int)CursorGetY() >= 441)
		return;
	if (INVENTORYTestPlaceAt(dwInventory, ptCursor, sgnInvPlaceX, sgnInvPlaceY, nRecord, &ptFound, &nCount, bPage))
	{
		UIInvDrawGridBoxes(ptGrid, (DWORD)sgnInvPlaceX, (DWORD)sgnInvPlaceY, bWidth, bHeight, 1);
		return;
	}
	if (INVENTORYTestSwapAt(dwInventory, ptCursor, sgnInvPlaceX, sgnInvPlaceY, nRecord, &ptOther, bPage))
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

static void __fastcall UIInvDrawGridItems(UNIT *ptUnit)
{
	D2CELCONTEXT tCelContext;
	INVGRIDTXT *ptGrid;
	UNIT *ptPlayer;
	UNIT *ptItem;
	DWORD dwInventory;
	DWORD dwNode;
	DWORD dwSocket;
	DWORD i;
	int nRecord;
	int nX;
	int nY;
	int nLeft;
	int nTop;
	int nSocketY;
	UNIT *ptGem;
	UNIT *ptCursor;
	DWORD dwItemInventory;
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
			ptGrid = &sgtInvTrade2Grid;
			break;
		case 4:
			ptGrid = &sgtInvBankGrid;
			break;
		case 3:
			ptGrid = &sgtInvCubeGrid;
			break;
		default:
			ptGrid = &sgtInvGrid;
			break;
		}
		break;
	case 1:
		ptGrid = &sgtInvNpcGrid;
		break;
	case 2:
		switch (ptUnit->dwClassId)
		{
		case 338:
			if (!GuildGetData())
				return;
			ptGrid = &sgtInvGuildGrid;
			break;
		case 339:
			if (!GuildGetData())
				return;
			ptGrid = &sgtInvTrophyGrid;
			break;
		default:
#line 1024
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
#line 1103
			if (!ITEMSGetTypeHasInv(ptItem) || ITEMSGetTypeGemSockets(ptItem) <= 0 || !ITEMSDataTestFlagsDebug(ptItem, 2048))
				goto NextNode;
			UIInvDrawSockets(ptItem, ptGrid, ptGrid->Left + ptGrid->BoxWidth * nX, ptGrid->Top + ptGrid->BoxHeight * nY);
		}
		else
		{
#line 1134
			if (D2CommonITEMSTestFitsInventorySpace(ptItem, ptPlayer, 0, 0, 0) && !ITEMSDataTestFlagsDebug(ptItem, 4) && !ItemTestStatListOrPlayerState(ptItem) && D2CommonITEMSTestEffectsActive(ptItem))
			{
#line 1138
				if (!ITEMSDataTestFlagsDebug(ptItem, 16))
					UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 4);
				else
					UIInvDrawGridBoxes(ptGrid, (DWORD)nX, (DWORD)nY, bWidth, bHeight, 2);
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
			if (nX <= sgtInvTrade2Grid.Left || nX >= sgtInvTrade2Grid.Right || nY < sgtInvTrade2Grid.Top || nY > sgtInvTrade2Grid.Bottom)
				return;
		}
		else
		{
			if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
				break;
			return;
		}
		break;
	case 12:
	case 13:
		if (sgbInvPage == 4)
		{
			if (nX <= sgtInvBankGrid.Left || nX > sgtInvBankGrid.Right || nY < sgtInvBankGrid.Top || nY > sgtInvBankGrid.Bottom)
				return;
		}
		else
		{
			if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
				break;
			return;
		}
		break;
	case 14:
		if (sgbInvPage == 3)
		{
			if (nX < sgtInvCubeGrid.Left || nX >= sgtInvCubeGrid.Right || nY < sgtInvCubeGrid.Top || nY > sgtInvCubeGrid.Bottom)
				return;
		}
		else
		{
			if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
				break;
			return;
		}
		break;
	case 15:
		if (ptUnit != ptPlayer)
		{
			if (nX < sgtInvGuildGrid.Left || nX >= sgtInvGuildGrid.Right || nY < sgtInvGuildGrid.Top || nY > sgtInvGuildGrid.Bottom)
				return;
		}
		else
		{
			if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
				break;
			return;
		}
		break;
	case 16:
		break;
	case 17:
		if (!sgbInvPage)
		{
			if (nX < sgtInvTrophyGrid.Left || nX >= sgtInvTrophyGrid.Right || nY < sgtInvTrophyGrid.Top || nY > sgtInvTrophyGrid.Bottom)
				return;
		}
		else
		{
			if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
				break;
			return;
		}
		break;
	}
	UIInvDrawPlace(dwInventory, ptGrid, nRecord, sgbInvPage, ptCursor);
}

static void __fastcall UIInvDrawGridBoxes(INVGRIDTXT *ptGrid, DWORD dwX, DWORD dwY, BYTE bWidth, BYTE bHeight, int nColor)
{
	DWORD dwPlaceX = 0;
	DWORD dwPlaceY = 0;
	DWORD x = 0, y;

	for (y = dwY; y < dwY + bHeight; y++)
	{
		for (x = dwX; x < dwX + bWidth; x++)
		{
			dwPlaceX = ptGrid->BoxWidth * x + ptGrid->Left;
			dwPlaceY = ptGrid->BoxHeight * y + ptGrid->Top;
			if (dwPlaceX < 640 && dwPlaceY < 480)
				GfxDrawRect((int)dwPlaceX, (int)dwPlaceY, ptGrid->BoxWidth, ptGrid->BoxHeight, sgabInvColors[nColor], 0);
		}
	}
}

static void __fastcall UIInvWriteQuantityName(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const WORD *pwszF9b;
	const WORD *pwszF9e;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	if (StatsUnitGetValue(ptItem, 70) <= 0)
		return;
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3462));
	SStrPrintf(szNumber, 10, "%ld", StatsUnitGetValue(ptItem, 70));
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszF9e);
	D2LangUnicodestrcat(pwszText, ptItemStats->wszName);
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

static void __fastcall UIInvWriteSocketed(UNIT *hItem, Unicode *pwszText)
{
	const WORD *pwszSep;
	Unicode wszEmpty[16];
	pwszSep = (const WORD *)D2LangStrGetStringByIndex(3998);
	Unicode::win2Unicode(wszEmpty, "", 15);
	Unicode::strcpy(pwszText, wszEmpty);
#line 2071
	if (ITEMSDataTestFlagsDebug(hItem, 2048))
	{
		Unicode::strcat(pwszText, (const Unicode *)D2LangStrGetStringByIndex(3453));
		Unicode::strcat(pwszText, (const Unicode *)pwszSep);
	}
}

static WORD * __fastcall UIInvWriteRequiredLevel(WORD *pwszText, int nValue)
{
	char szNumber[10];
	Unicode wszNumber[10];
	const WORD *pwszF9b;
	const WORD *pwszF9e;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3469));
	SStrPrintf(szNumber, 10, "%i", nValue);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, wszNumber);
	return (WORD *)D2LangUnicodestrcat(pwszText, pwszF9e);
}

static WORD * __fastcall UIInvWriteRequiredStrength(WORD *pwszText, ITEMSTXT *ptItemStats, int nBonus)
{
	char szNumber[10];
	Unicode wszNumber[10];
	const WORD *pwszF9b;
	const WORD *pwszF9e;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3458));
	SStrPrintf(szNumber, 10, "%i", ptItemStats->reqstr + nBonus);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, wszNumber);
	return (WORD *)D2LangUnicodestrcat(pwszText, pwszF9e);
}

static WORD * __fastcall UIInvWriteRequiredDexterity(WORD *pwszText, ITEMSTXT *ptItemStats, int nBonus)
{
	char szNumber[10];
	Unicode wszNumber[10];
	const WORD *pwszF9b;
	const WORD *pwszF9e;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3459));
	SStrPrintf(szNumber, 10, "%i", ptItemStats->reqdex + nBonus);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, wszNumber);
	return (WORD *)D2LangUnicodestrcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteDamage(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[256];
	const WORD *pwszF9b;
	const WORD *pwszF9e;
	UNIT *ptPlayer;
	BOOL fColored;
	int nMin;
	int nMax;
	int nString;

	Unicode wszNumber[256];
	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	ptPlayer = UnitGetPlayer();
#line 2167
	if (ITEMSGetTypeDebug(ptItem) == 38)
		return;
	fColored = FALSE;
	if (StatsUnitGetBonusValue(ptItem, 18) || StatsUnitGetBonusValue(ptItem, 17) || StatsUnitGetBonusValue(ptItem, 21) || StatsUnitGetBonusValue(ptItem, 22))
		fColored = TRUE;
	if (D2CommonITEMSTestOneOrTwoHanded(ptPlayer, ptItem))
	{
		Unicode wszTwoHanded[128];
		Unicode wszOneHanded[128];
		nMin = StatsUnitCalcMinDamage(ptItem) + (ptItemStats->bTwoHandMinDam - ptItemStats->mindam);
		nMax = StatsUnitCalcMaxDamage(ptItem) + (ptItemStats->bTwoHandMaxDam - ptItemStats->maxdam);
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
		nMin = StatsUnitCalcMinDamage(ptItem);
		nMax = StatsUnitCalcMaxDamage(ptItem);
		nMax = nMax > nMin + 1 ? nMax : nMin + 1;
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
		if (D2CommonITEMSGetTypeTwoHanded(ptItem))
		{
			nMin = StatsUnitCalcMinDamage(ptItem) + (ptItemStats->bTwoHandMinDam - ptItemStats->mindam);
			nMax = StatsUnitCalcMaxDamage(ptItem) + (ptItemStats->bTwoHandMaxDam - ptItemStats->maxdam);
			nString = 3466;
		}
		else
		{
			nMin = StatsUnitCalcMinDamage(ptItem);
			nMax = StatsUnitCalcMaxDamage(ptItem);
			nString = 3465;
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
	if (ITEMSGetTypeThrowable(ptItem))
	{
		Unicode wszThrow[256];
		D2LangUnicodestrcpy(wszThrow, (const WORD *)D2LangStrGetStringByIndex(3467));
		UIPrependColorCode((WORD *)wszThrow, 0);
		SStrPrintf(szNumber, 256, "%i", StatsGetTotalValue(ptItem, 159));
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszThrow, pwszF9b);
		D2LangUnicodestrcat(wszThrow, wszNumber);
		D2LangUnicodestrcat(wszThrow, pwszF9b);
		D2LangUnicodestrcat(wszThrow, (const WORD *)D2LangStrGetStringByIndex(3464));
		SStrPrintf(szNumber, 256, "%i", StatsGetTotalValue(ptItem, 160));
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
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
	}
	if (!nBlock)
		return;
	Unicode wszNumber[32];
	Unicode wszText[256];
	SStrPrintf(szNumber, 32, "%d%%\n", nBlock);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 32);
	if (nBlock > ptItemStats->block)
		UIPrependColorCode((WORD *)wszNumber, 3);
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(10007));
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
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3468));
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
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3461));
	D2LangUnicodestrcat(pwszText, pwszF9b);
	SStrPrintf(szNumber, 10, "%i", nDefense);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	if (fColored)
		UIPrependColorCode((WORD *)wszNumber, 3);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszF9e);
}

static void __fastcall UIInvWriteQuantity(UNIT *ptItem, WORD *pwszText, ITEMSTXT *ptItemStats)
{
	char szNumber[12];
	Unicode wszNumber[10];
	const WORD *pwszF9b;
	const WORD *pwszF9e;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	if (StatsUnitGetValue(ptItem, 70) <= 0)
		return;
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(3462));
	SStrPrintf(szNumber, 10, "%ld", StatsUnitGetValue(ptItem, 70));
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
	D2LangUnicodestrcat(pwszText, pwszF9b);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszF9e);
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
	DWORD dwType;
	BOOL fThrown;
	int nClass;

	pwszF9b = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	pwszF9c = (const WORD *)D2LangStrGetStringByIndex(3996);
	ptControl = UnitGetPlayer();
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
		ptControl = UnitGetControlUnit();
#line 2484
		dwType = ITEMSGetTypeDebug(ptItem);
		fThrown = (dwType == 27 || dwType == 35) ? 1 : 0;
		nColumn = sgaanInvSpeed[nRate - 10][sgaanInvSpeedColumn[ptControl->dwClassId][fThrown]];
	}
	nClass = -1;
	for (int i = 0; i < 11; i++)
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

static void __fastcall UIInvWriteNamePrice(const WORD *pwszName, WORD *pwszText)
{
	Unicode wszPrice[64] = { 0 };
	const WORD *pwszF9e;
	DWORD dwPrice;

	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	D2LangUnicodestrcpy(pwszText, pwszName);
	if (UINPCMenuFormatItemPrice(sghSelItem, sgdwInv100fabe4, &dwPrice, (WORD *)wszPrice, 64))
	{
		if (((WORD *)wszPrice)[0])
			D2LangUnicodestrcat(pwszText, pwszF9e);
		D2LangUnicodestrcat(pwszText, wszPrice);
	}
	else if (sgInventoryMode != 4)
	{
		Unicode wszNoSale[64];
		D2LangUnicodestrcpy(wszNoSale, (const WORD *)D2LangStrGetStringByIndex(3333));
		D2LangUnicodestrcat(pwszText, pwszF9e);
		D2LangUnicodestrcat(pwszText, UIPrependColorCode((WORD *)wszNoSale, 1));
	}
}

static void __fastcall UIInvDrawGemDesc(void)
{
	const WORD *pwszF9e;
	int nWidth;
	int nHeight;

	Unicode wszText[1024];
	Unicode wszGem[512];
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
#line 2771
	D2ASSERT(ITEMSIsA(sghSelItem, ITEMTYPE_SOCKETFILLER_TYPE));
	UIModsWriteGemEffectText(sghSelItem, (WORD *)wszGem, 512);
	D2LangUnicodestrcpy(wszText, wszGem);
	D2LangUnicodestrcat(wszText, pwszF9e);
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3631));
	D2LangUnicodestrcat(wszText, pwszF9e);
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3630));
	D2LangUnicodestrcat(wszText, pwszF9e);
	Unicode wszName[128];
	UIInvWriteItemName(sghSelItem, (WORD *)wszName, 256);
	UIIdentity((DWORD)wszName);
	D2LangUnicodestrcat(wszText, wszName);
	Unicode wszLines[1024];
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvWriteNamePrice((const WORD *)wszText, (WORD *)wszLines);
	else
		D2LangUnicodestrcpy(wszLines, wszText);
	UIIdentity((DWORD)wszLines);
	D2WinFontGetTextSize(wszLines, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText(wszLines, sgnInvTextX, sgnInvTextY, 0, 0);
	else
		D2WinFontSetHoverText(wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, 0, 0);
}

static void __fastcall UIInvDrawBookDesc(void)
{
	Unicode wszText[1024];
	Unicode wszUnused[512];
	const WORD *pwszF9e;
	ITEMSTXT *ptItemStats;
	DWORD dwClassId;
	int nWidth;
	int nHeight;

	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
#line 2824
	D2ASSERT(sghSelItem && ITEMSGetType(sghSelItem) == ITEMTYPE_BOOK);
	dwClassId = sghSelItem->dwClassId;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(dwClassId);
#line 2828
	D2ASSERT(ptItemStats);
	UIInvWriteQuantity(sghSelItem, (WORD *)wszText, ptItemStats);
	if (!sgInventoryMode)
	{
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(2203));
		D2LangUnicodestrcat(wszText, pwszF9e);
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(2206));
		D2LangUnicodestrcat(wszText, pwszF9e);
	}
	Unicode wszName[128];
	UIInvWriteItemName(sghSelItem, (WORD *)wszName, 256);
	UIIdentity((DWORD)wszName);
	D2LangUnicodestrcat(wszText, wszName);
	Unicode wszLines[1024];
	if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
		UIInvWriteNamePrice((const WORD *)wszText, (WORD *)wszLines);
	else
		D2LangUnicodestrcpy(wszLines, wszText);
	UIIdentity((DWORD)wszLines);
	D2WinFontGetTextSize(wszLines, &nWidth, &nHeight);
	if (sgnInvTextY - nHeight > 0)
		D2WinFontSetHoverText(wszLines, sgnInvTextX, sgnInvTextY, 0, 0);
	else
		D2WinFontSetHoverText(wszLines, sgnInvTextLowX, sgnInvTextLowY + nHeight, 0, 0);
}

static __inline UNIT *UIInvFindOwnedSetItem(DWORD dwInventory, DWORD dwCode, DWORD dwClass)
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
		if (dwStored != 1 && dwStored != 3)
			continue;
		if (D2CommonITEMSDataGetUniqueOrSetRow(ptOwned) == dwClass && ITEMSGetTypeCode(ptOwned) == dwCode)
			return ptOwned;
	}
	return NULL;
}

static void __fastcall UIInvDrawItemDesc(void)
{
	const WORD *pwszF9e;
	UNIT *ptPlayer;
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
	Unicode wszUnused[512];
	Unicode wszOwner[512];
	pwszF9e = (const WORD *)D2LangStrGetStringByIndex(3998);
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	if (!sgdwInv1013db6c && !sgdwInvPlace)
		return;
	if (!sghSelItem)
		return;
	if (INVENTORYGetCursorItem(dwInventory))
		return;
	dwClassId = sghSelItem->dwClassId;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(dwClassId);
#line 2914
	D2ASSERT(ptItemStats);
	ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(D2CommonITEMSDataGetUniqueOrSetRow(sghSelItem));
#line 2923
	D2ASSERT(ptSetMods);
	D2LangUnicodestrcpy(wszSetName, (const WORD *)D2LangStrGetStringByIndex(ptSetMods->wNameString));
	D2LangUnicodestrcat(wszSetName, pwszF9e);
	D2CommonITEMSTestFitsInventorySpace(sghSelItem, ptPlayer, &fStrOk, &fDexOk, &fLevelOk);
	UIInvWriteDurability(sghSelItem, (WORD *)wszDurability, ptItemStats);
	nLevel = ITEMSGetRequiredLevel(sghSelItem);
	if (nLevel > 1)
	{
		if (!fLevelOk)
			nLevelColor = 1;
		UIInvWriteRequiredLevel((WORD *)wszLevel, nLevel);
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
		if (ptItemStats->reqstr > 0)
		{
			if (!fStrOk)
				nStrColor = 1;
			UIInvWriteRequiredStrength((WORD *)wszStr, ptItemStats, nStrBonus);
		}
		if (ptItemStats->reqdex > 0)
		{
			if (!fDexOk)
				nDexColor = 1;
			UIInvWriteRequiredDexterity((WORD *)wszDex, ptItemStats, nDexBonus);
		}
	}
	D2LangUnicodestrcpy(wszLines, UIPrependColorCode((WORD *)wszLevel, nLevelColor));
	D2LangUnicodestrcat(wszLines, UIPrependColorCode((WORD *)wszStr, nStrColor));
	D2LangUnicodestrcat(wszLines, UIPrependColorCode((WORD *)wszDex, nDexColor));
	D2LangUnicodestrcat(wszLines, UIPrependColorCode((WORD *)wszDurability, 0));
	if (D2CommonITEMSIsWeapon(sghSelItem))
	{
		UIInvWriteAttackSpeed(sghSelItem, (WORD *)wszSpeed, ptItemStats);
		UIPrependColorCode((WORD *)wszSpeed, 0);
		D2LangUnicodestrcat(wszLines, wszSpeed);
		if (StatsUnitCalcMinDamage(sghSelItem) >= 0 && StatsUnitCalcMaxDamage(sghSelItem) >= 0)
		{
			UIInvWriteDamage(sghSelItem, (WORD *)wszDamage, ptItemStats);
			UIPrependColorCode((WORD *)wszDamage, 0);
			D2LangUnicodestrcat(wszLines, wszDamage);
		}
	}
	if (D2CommonITEMSIsA(sghSelItem, 51))
	{
		if (ptPlayer->dwClassId == 3)
		{
			UIInvWriteSmiteDamage(sghSelItem, (WORD *)wszSmite, ptItemStats);
			UIPrependColorCode((WORD *)wszSmite, 0);
			D2LangUnicodestrcat(wszLines, wszSmite);
		}
		UIInvWriteBlockChance(sghSelItem, (WORD *)wszBlock, ptItemStats);
		UIPrependColorCode((WORD *)wszBlock, 0);
		D2LangUnicodestrcat(wszLines, wszBlock);
	}
	if (D2CommonITEMSIsArmor(sghSelItem) && StatsUnitCalcArmorClass(sghSelItem) > 0)
	{
		UIInvWriteDefense(sghSelItem, (WORD *)wszDefense, ptItemStats);
		UIPrependColorCode((WORD *)wszDefense, 0);
		D2LangUnicodestrcat(wszLines, wszDefense);
	}
	UIInvWriteItemName(sghSelItem, (WORD *)wszName, 512);
	UIPrependColorCode((WORD *)wszName, 2);
	D2LangUnicodestrcat(wszLines, wszName);
	wszMods[0] = 0;
	UIModsWriteItemStatLines(sghSelItem, (WORD *)wszMods, 1024);
	wszOwner[0] = 0;
	if (sghSelItem->dwMode == 1 && ITEMSTestSetComplete(ptPlayer, sghSelItem))
		UIModsWriteSetBonusLines(ptPlayer, sghSelItem, (WORD *)wszOwner, 1024);
	for (i = 0; i < ptSetMods->numitems; i++)
	{
		ptItemInfo = &((SETITEMINFO *)&ptSetMods->item1)[i];
#line 3047
		D2ASSERT(ptItemInfo);
		ptOwned = UIInvFindOwnedSetItem(dwInventory, ptItemInfo->item, D2CommonITEMSDataGetUniqueOrSetRow(sghSelItem));
		if (ptSetMods->wPrefixString && ptItemInfo->wItemSuffixString)
		{
			UIInvFormatText((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(1719), (const WORD *)D2LangStrGetStringByIndex(ptSetMods->wPrefixString), (const WORD *)D2LangStrGetStringByIndex(ptItemInfo->wItemSuffixString), NULL);
			D2LangUnicodestrcat(wszText, pwszF9e);
		}
		if (ptOwned)
			UIPrependColorCode((WORD *)wszText, 2);
		else
			UIPrependColorCode((WORD *)wszText, 1);
		D2LangUnicodestrcat(wszSetItems, wszText);
	}
	D2LangUnicodestrcpy(wszText, UIPrependColorCode((WORD *)wszSetItems, 2));
	D2LangUnicodestrcat(wszText, UIPrependColorCode((WORD *)wszSetName, 4));
	if (((WORD *)wszOwner)[0])
	{
		D2LangUnicodestrcat(wszText, pwszF9e);
		D2LangUnicodestrcat(wszText, UIPrependColorCode((WORD *)wszOwner, 4));
	}
	D2LangUnicodestrcat(wszText, pwszF9e);
	D2LangUnicodestrcat(wszText, UIPrependColorCode((WORD *)wszMods, 3));
	D2LangUnicodestrcat(wszText, wszLines);
	if (!sgInventoryMode)
		D2LangUnicodestrcpy(wszFinal, wszText);
	else if ((int)sgInventoryMode >= 1 && (int)sgInventoryMode <= 9)
	{
		DWORD dwPrice;
		Unicode wszPrice[64];
		if (UINPCMenuFormatItemPrice(sghSelItem, sgdwInv100fabe4, &dwPrice, (WORD *)wszPrice, 64))
		{
			D2LangUnicodestrcpy(wszFinal, wszText);
			if (((WORD *)wszPrice)[0])
				D2LangUnicodestrcat(wszFinal, pwszF9e);
			D2LangUnicodestrcat(wszFinal, wszPrice);
		}
		else
		{
			D2LangUnicodestrcpy(wszFinal, wszText);
			if (sgInventoryMode != 4)
			{
				Unicode wszNoSale[64];
				D2LangUnicodestrcpy(wszNoSale, (const WORD *)D2LangStrGetStringByIndex(3333));
				D2LangUnicodestrcat(wszFinal, pwszF9e);
				D2LangUnicodestrcat(wszFinal, UIPrependColorCode((WORD *)wszNoSale, 1));
			}
		}
	}
	else
		D2LangUnicodestrcpy(wszFinal, wszText);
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
				UnitSndPlayPlayerEvent(ptPlayer, 19);
			else
				UnitSndPlayPlayerEvent(ptPlayer, 18);
		}
		return TRUE;
	case 1:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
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
			if (!ItemTestStatListOrPlayerState(hLoc4) && UIInvThrottleAction())
			{
				MsgSendCommandWord(28, 4);
				ItemCreateStatList(hLoc4);
				bResult = TRUE;
				sgdwInv1013db70 = bResult;
			}
			return bResult;
		}
		if ((int)sgInventoryMode < 19 && hLoc4 && UINPCMenuStartTransaction(ptPlayer, hLoc4, TRUE, sgnInv1013db08, sgnInv1013db10, 0, 0))
		{
			sgInventoryMode = 5;
			CursorSetHeldItem(NULL);
		}
		return bResult;
	case 4:
		if (!ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
		{
			MsgSendCommandWord(28, 5);
			ItemCreateStatList(hLoc5);
			bResult = TRUE;
			sgdwInv1013db70 = bResult;
		}
		return bResult;
	case 5:
		if (!ItemTestStatListOrPlayerState(hLoc4) && UIInvThrottleAction())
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
			if (INVENTORYTestBodyLocPlace(ptPlayer, nLoc, hCursorItem, 1)) UnitSndPlayPlayerEvent(ptPlayer, 19);
			else UnitSndPlayPlayerEvent(ptPlayer, 18);
		return TRUE;
	case 1:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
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
			if (!ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
			{
				MsgSendCommandWord(28, 5);
				ItemCreateStatList(hLoc5);
				bResult = TRUE;
				sgdwInv1013db70 = bResult;
			}
			return bResult;
		}
		if ((int)sgInventoryMode < 19 && hLoc5 && UINPCMenuStartTransaction(ptPlayer, hLoc5, TRUE, sgnInv1013db08, sgnInv1013db10, 0, 0))
		{
			sgInventoryMode = 5;
			CursorSetHeldItem(NULL);
		}
		return bResult;
	case 4:
		if (!ItemTestStatListOrPlayerState(hLoc4) && UIInvThrottleAction())
		{
			MsgSendCommandWord(28, 4);
			ItemCreateStatList(hLoc4);
			bResult = TRUE;
			sgdwInv1013db70 = bResult;
		}
		return bResult;
	case 5:
		if (!ItemTestStatListOrPlayerState(hLoc5) && UIInvThrottleAction())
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
				UnitSndPlayPlayerEvent(ptPlayer, 19);
			else
				UnitSndPlayPlayerEvent(ptPlayer, 18);
		}
		return TRUE;
	case 1:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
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
			if (hItem && UINPCMenuStartTransaction(ptPlayer, hItem, TRUE, sgnInv1013db08, sgnInv1013db10, 0, 0))
			{
				sgInventoryMode = 5;
				CursorSetHeldItem(NULL);
			}
		}
		break;
	case 5:
		if (!ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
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
	ptPlayer = UnitGetPlayer();
	UIInvCopyInventoryRows();
	dwInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows())
	{
		if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423 && (!sgInventoryMode || sgInventoryMode == 11 || sgInventoryMode == 12 || sgInventoryMode == 15))
		{
			sgdwInv1013dcc8 = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		if (nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416 && (!sgInventoryMode || sgInventoryMode == 19))
		{
			sgdwInv1013dd1c = 1;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	else if (UIPanelGetBeltRowCount() == 2 && nX >= 338 && nX <= 370 && nY >= 387 && nY <= 406)
	{
		sgdwInv1013dd1c = 1;
		UIChangeState(1, 1, 0);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (!UIPanelTestPointOnBelt(ptMsg) && nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		bResult = FALSE;
		if (nX >= sgtInvGrid.Left && nX <= sgtInvGrid.Right && nY >= sgtInvGrid.Top && nY <= sgtInvGrid.Bottom)
		{
			bResult = UIInvClickGridBox(ptPlayer, dwInventory, nX, nY, &sgtInvGrid, 0);
			fIn = TRUE;
		}
		else
		{
			for (nLoc = 0; nLoc < 11; nLoc++)
			{
				if (nX >= sgatInvBodyLoc[nLoc - 1].Left && nX <= sgatInvBodyLoc[nLoc - 1].Right && nY >= sgatInvBodyLoc[nLoc - 1].Top && nY <= sgatInvBodyLoc[nLoc - 1].Bottom)
				{
					bResult = sgapfnInvBodyLoc[nLoc](ptPlayer, dwInventory, nLoc);
					fIn = TRUE;
				}
				else
					fIn = FALSE;
			}
		}
		ptMsg->dwHandled = fIn;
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
		return;
	}
	switch (sgInventoryMode)
	{
	case 11:
		if (nX < sgtInvTrade2Grid.Left || nX > sgtInvTrade2Grid.Right || nY < sgtInvTrade2Grid.Top || nY > sgtInvTrade2Grid.Bottom)
			break;
		bResult = UIInvClickGridBox(ptPlayer, dwInventory, nX, nY, &sgtInvTrade2Grid, 2);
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
		if (nX < sgtInvBankGrid.Left || nX > sgtInvBankGrid.Right || nY < sgtInvBankGrid.Top || nY > sgtInvBankGrid.Bottom)
			break;
		UIInvClickGridBox(ptPlayer, dwInventory, nX, nY, &sgtInvBankGrid, 4);
		ptMsg->dwResult = 0;
		ptMsg->dwHandled = 1;
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		SMsgBreakHandlerChain(ptMsg);
		return;
	case 14:
		if (nX < sgtInvCubeGrid.Left || nX > sgtInvCubeGrid.Right || nY < sgtInvCubeGrid.Top || nY > sgtInvCubeGrid.Bottom)
			break;
		UIInvClickGridBox(ptPlayer, dwInventory, nX, nY, &sgtInvCubeGrid, 3);
		ptMsg->dwResult = 0;
		ptMsg->dwHandled = 1;
		sgdwInvPlace = 0;
		sgdwInv1013db6c = 0;
		sghSelItem = NULL;
		sghInv1013db7c = NULL;
		SMsgBreakHandlerChain(ptMsg);
		return;
	case 15:
		if (nX < sgtInvGuildGrid.Left || nX > sgtInvGuildGrid.Right || nY < sgtInvGuildGrid.Top || nY > sgtInvGuildGrid.Bottom)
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
				dwCol = (DWORD)(nX - sgtInvGuildGrid.Left) / sgtInvGuildGrid.BoxWidth;
				dwRow = (DWORD)(nY - sgtInvGuildGrid.Top) / sgtInvGuildGrid.BoxHeight;
				if (CursorGetState() != 6 && CursorGetState() != 8)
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
#line 5223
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
#line 5245
									else if (ITEMSGetType(hCursorItem) == INV_TYPE_16 &&
										ITEMSGetType(hFound) == ITEMTYPE_BOOK && ITEMSDataGetMagicSuffixAt(hCursorItem, 0) == ITEMSDataGetMagicSuffixAt(hFound, 0) && (int)StatsUnitGetValue(hFound, 70) < (int)ITEMSGetTypeMaxStack(hFound))
									{
										if (UIInvThrottleAction())
										{
											SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
											MsgSendGuildItemPair(1, hCursorItem->dwId, hFound->dwId, 0, 0);
										}
									}
									else if (INVENTORYTestSwapAt(dwVaultInv, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, 10, &hSwap, 0) && UIInvThrottleAction())
									{
										SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
										MsgSendGuildItemPair(0, hCursorItem->dwId, hFound->dwId, (BYTE)sgnInvPlaceX, (BYTE)sgnInvPlaceY);
									}
								}
								else
								{
									int nPlaceX, nPlaceY;

									UIInvCalcItemBox(hCursorItem, nX, nY, &sgtInvGuildGrid, &nPlaceX, &nPlaceY);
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
		if (nX < sgtInvTrophyGrid.Left || nX > sgtInvTrophyGrid.Right || nY < sgtInvTrophyGrid.Top || nY > sgtInvTrophyGrid.Bottom)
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
				dwCol = (DWORD)(nX - sgtInvTrophyGrid.Left) / sgtInvTrophyGrid.BoxWidth;
				dwRow = (DWORD)(nY - sgtInvTrophyGrid.Top) / sgtInvTrophyGrid.BoxHeight;
				if (CursorGetState() != 6 && CursorGetState() != 8)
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
#line 5361
						D2ASSERT(ptItemStats);
						if (ptItemStats->code != INV_CODE_BOX)
						{
							INVENTORYTestPlaceAt(dwTrophyInv, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, 11, &hFound, &dwCount, 0);
							if (dwCount <= 1)
							{
								if (hFound && dwCount == 1)
								{
									UNIT *hSwap = NULL;

									if (INVENTORYTestSwapAt(dwTrophyInv, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, 11, &hSwap, 0) && ((ITEMSTXT *)ItemTblsGetItemStats(hCursorItem->dwClassId))->code == INV_CODE_EAR && UIInvThrottleAction())
									{
										SoundInstCreateOrReuse(ItemGetSound(hCursorItem), NULL, 0, 0, 0);
										MsgSendGuildItemPair(3, hCursorItem->dwId, hFound->dwId, (BYTE)sgnInvPlaceX, (BYTE)sgnInvPlaceY);
									}
								}
								else
								{
									int nPlaceX, nPlaceY;

									UIInvCalcItemBox(hCursorItem, nX, nY, &sgtInvTrophyGrid, &nPlaceX, &nPlaceY);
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

static void __fastcall UIInvCalcItemBox(UNIT *hItem, DWORD dwX, DWORD dwY, INVGRIDTXT *ptGrid, int *pnX, int *pnY)
{
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwCol;
	DWORD dwRow;
	BYTE bWidth;
	BYTE bHeight;
	int n;

#line 4438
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

static BOOL __fastcall UIInvClickGridBox(UNIT *ptPlayer, DWORD dwInventory, int nX, int nY, INVGRIDTXT *ptGrid, BYTE bPage)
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
#line 4540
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
							MsgSendCommandDword(25, hItem->dwId);
							ItemCreateStatList(hItem);
							sgdwInv1013db70 = TRUE;
							bResult = TRUE;
						}
						break;
					}
				case 3: case 4: case 5:
					if ((int)sgInventoryMode < 19 && UINPCMenuStartTransaction(ptPlayer, hItem, fPlayer, nX, nY, 0, 0))
					{
						sgInventoryMode = 5;
						CursorSetHeldItem(NULL);
					}
					break;
				default:
					if ((int)sgInventoryMode < 19 && UINPCMenuStartTransaction(ptPlayer, hItem, fPlayer, nX, nY, 0, 0))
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

			INVENTORYTestPlaceAt(dwInventory, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, dwRecord, &hFound, &dwCount, bPage);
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
					UNIT *hSwap = NULL;
					BOOL fPlace = TRUE;
					DWORD dwFoundInv = hFound->ptInventory;

#line 4648
					if (D2CommonITEMSIsGem(hCursorItem) &&
						ITEMSDataTestFlagsDebug(hFound, 2048) &&
						ITEMSGetTypeHasInv(hFound) &&
						ITEMSGetTypeGemSockets(hFound) > 0 &&
						sgInventoryMode != 10 && sgInventoryMode != 11 &&
						!ITEMSDataTestFlagsDebug(hFound, 256))
					{
						if (INVENTORYGetCategoryListCount(dwFoundInv) < D2CommonITEMSCurGemSockets(hFound) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
						{
							MsgSendCommandTwoDwords(40, hCursorItem->dwId, hFound->dwId);
							ItemCreateStatList(hCursorItem);
							SoundInstCreateOrReuse(ItemGetSound(hFound), NULL, 0, 0, 0);
							fPlace = FALSE;
							bResult = TRUE;
						}
					}
#line 4667
					if (ITEMSGetType(hCursorItem) == INV_TYPE_16 &&
						ITEMSGetType(hFound) == ITEMTYPE_BOOK && ITEMSDataGetMagicSuffixAt(hCursorItem, 0) == ITEMSDataGetMagicSuffixAt(hFound, 0) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && UIInvTestNotTradeScreen())
					{
						UISpellselUnbindEmptyScrollKeys();
						MsgSendCommandTwoDwords(41, hCursorItem->dwId, hFound->dwId);
						ItemCreateStatList(hCursorItem);
						SoundInstCreateOrReuse(ItemGetSound(hFound), NULL, 0, 0, 0);
						fPlace = FALSE;
						bResult = TRUE;
					}
					ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hFound->dwClassId);
#line 4686
					D2ASSERT(ptItemStats);
					if (ptItemStats->code == INV_CODE_BOX && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction())
					{
						MsgSendCommandTwoDwords(42, hCursorItem->dwId, hFound->dwId);
						ItemCreateStatList(hCursorItem);
						SoundInstCreateOrReuse(ItemGetSound(hFound), NULL, 0, 0, 0);
						bResult = TRUE;
					}
					else if (fPlace)
					{
						if (INVENTORYTestSwapAt(dwInventory, hCursorItem, sgnInvPlaceX, sgnInvPlaceY, dwRecord, &hSwap, bPage) && !ItemTestStatListOrPlayerState(hCursorItem) && UIInvThrottleAction() && bPage != 2)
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
#line 4723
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
	if (!UIPanelTestBeltHasUpperRows())
	{
		if (nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
		{
			UIChangeState(1, 1, 0);
			return;
		}
		INVENTORYGetCursorItem(dwInventory);
	}
	if (sgdwInv1013dcc8 && !sgInventoryMode)
	{
		sgdwInv1013dcc8 = 0;
		if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423 && !sgdwInv1013dcc4)
			UICreateNumberBox(1);
	}
	GameButtonsClear();
}

void __stdcall UIInvOnMouseMove(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	UNIT *hItem;
	UNIT *hHand;
	DWORD dwInventory;
	DWORD dwRecord;
	DWORD dwVaultInv;
	INVBODYLOCTXT *ptLoc;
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
	if (!UIPanelTestPointOnBelt(ptMsg) && nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		if (nX >= sgtInvGrid.Left && nX <= sgtInvGrid.Right && nY >= sgtInvGrid.Top && nY <= sgtInvGrid.Bottom)
		{
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			UIInvSelectGridPlace(ptPlayer, dwInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtInvGrid, 0);
			sgdwInv100fabe4 = 1;
			return;
		}
		for (nLoc = 0; nLoc < 11; nLoc++)
		{
			ptLoc = &sgatInvBodyLoc[nLoc - 1];
			if (nX < sgatInvBodyLoc[nLoc - 1].Left || nX > sgatInvBodyLoc[nLoc - 1].Right || nY < sgatInvBodyLoc[nLoc - 1].Top || nY > sgatInvBodyLoc[nLoc - 1].Bottom)
				continue;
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
				if ((ptLoc == &sgatInvBodyLoc[3] || ptLoc == &sgatInvBodyLoc[4]) && fTwoHanded)
				{
					hHand = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
					if (!hHand)
						hHand = (UNIT *)INVENTORYGetLocSlot(ptPlayer->ptInventory, 5);
#line 5865
					if (hHand && hItem && ITEMSGetType(hHand) != 35 &&
						ITEMSGetType(hItem) != 35 &&
						ITEMSGetType(hHand) != 27 &&
						ITEMSGetType(hItem) != 27)
						hItem = hHand;
				}
				if (hItem)
				{
					sgdwInv1013db6c = 1;
					if (hItem != sghInv1013db7c)
					{
						sgnInvTextX = (sgatInvBodyLoc[nLoc - 1].Right + sgatInvBodyLoc[nLoc - 1].Left) / 2;
						sgnInvTextY = sgatInvBodyLoc[nLoc - 1].Top;
						sgnInvTextLowX = sgnInvTextX;
						sgnInvTextLowY = sgatInvBodyLoc[nLoc - 1].Bottom;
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
		}
		if (!fFound)
		{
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
		else if (nX > sgtInvTrade2Grid.Left && nX < sgtInvTrade2Grid.Right && nY >= sgtInvTrade2Grid.Top && nY <= sgtInvTrade2Grid.Bottom)
		{
			sgbInvPage = 2;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			UIInvSelectGridPlace(ptPlayer, dwInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtInvTrade2Grid, 2);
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

		if (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom)
		{
			sgbInvPage = 4;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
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
		BYTE bCubePage = sgbInvPage;

		if (nX >= sgtInvCubeGrid.Left && nX < sgtInvCubeGrid.Right && nY >= sgtInvCubeGrid.Top && nY <= sgtInvCubeGrid.Bottom)
		{
			sgbInvPage = 3;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			UIInvSelectGridPlace(ptPlayer, dwInventory, hItem, (DWORD)nX, (DWORD)nY, &sgtInvCubeGrid, 3);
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
		sgbInvPage = bCubePage;
		return;
	}
	else if (sgInventoryMode == 15)
	{
		bPage = sgbInvPage;
		if (nX >= sgtInvGuildGrid.Left && nX < sgtInvGuildGrid.Right && nY >= sgtInvGuildGrid.Top && nY <= sgtInvGuildGrid.Bottom && (dwRecord = GuildGetData()) != 0 && (dwVaultInv = GuildsGetVaultInventory(dwRecord)) != 0)
		{
			sgbInvPage = 0;
			hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
			UIInvSelectGridPlace(ptPlayer, dwVaultInv, hItem, (DWORD)nX, (DWORD)nY, &sgtInvGuildGrid, 0);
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
	if (nX <= sgtInvRect.Left || nX >= sgtInvRect.Right || nY < sgtInvRect.Top || nY > sgtInvRect.Bottom)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	if (nX < sgtInvGrid.Left || nX > sgtInvGrid.Right || nY < sgtInvGrid.Top || nY > sgtInvGrid.Bottom)
		ptMsg->dwHandled = 0;
	else if (UIInvUseItemAt(ptPlayer, dwInventory, nX, nY, 0))
	{
		if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
		{
			for (i = 0; i < 4; i++)
				sgatInvPageTab[i].dwPressed = 0;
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
				sgatInvPageTab[i].dwPressed = 0;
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

	dwRecord = D2CommonUnitGetInvRecordIndex(ptPlayer, 0);
	if (!bPage)
	{
		dwCol = (DWORD)(nX - sgtInvGrid.Left) / sgtInvGrid.BoxWidth;
		dwRow = (DWORD)(nY - sgtInvGrid.Top) / sgtInvGrid.BoxHeight;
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
		int nTabs = sgnInvTabs;
		for (i = 0; i < nTabs; i++)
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
	sgnInv1013db08 = 0;
	sgnInv1013db10 = 0;
	if (sghInv1013db0c)
	{
		ArchiveFreeCel(sghInv1013db0c);
		sghInv1013db0c = NULL;
	}
	sgdwInv1013dae0 = 0;
}

#define INV_PAGE_TABS(wThird, dwThird0a, wThird0e, dwThird00) \
	do \
	{ \
		sgatInvPageTab[0].wString = 3335; \
		sgatInvPageTab[0].dwInventoryMode = 2; \
		sgatInvPageTab[0].dwCursorFrame = 3; \
		sgatInvPageTab[0].wFrame = 2; \
		sgatInvPageTab[0].dwEnabled = 1; \
		sgatInvPageTab[1].wString = 3336; \
		sgatInvPageTab[1].dwInventoryMode = 3; \
		sgatInvPageTab[1].dwCursorFrame = 4; \
		sgatInvPageTab[1].wFrame = 4; \
		sgatInvPageTab[1].dwEnabled = 1; \
		sgatInvPageTab[2].wString = (wThird); \
		sgatInvPageTab[2].dwInventoryMode = (dwThird0a); \
		sgatInvPageTab[2].dwCursorFrame = 1; \
		sgatInvPageTab[2].wFrame = (wThird0e); \
		sgatInvPageTab[2].dwEnabled = (dwThird00); \
	} while (0)

#define INV_PAGE_TABS_LAST(i) \
	do \
	{ \
		sgnInvPageTabs = 4; \
		sgatInvPageTab[3].dwEnabled = 1; \
		sgatInvPageTab[3].wString = 4144; \
		sgatInvPageTab[3].dwInventoryMode = 9; \
		sgatInvPageTab[3].wFrame = 10; \
		sgnInvPageTabRow = 3; \
		for ((i) = 0; (i) < 4; (i)++) \
			sgatInvPageTab[i].dwPressed = 0; \
	} while (0)

static void UIInvSetNPCTradeTabs(void)
{
	DWORD dwGamble;
	DWORD dwId;
	UNIT *ptNpc;
	int i;

	dwGamble = UINPCMenuIsGamble();
	if (!UINPCMenuGetActiveId(&dwId))
		return;
	ptNpc = UnitGetFromId(dwId, 1);
	if (!ptNpc)
		return;
	if (dwGamble)
	{
		sgbNPCMaxPages = 1;
		INV_PAGE_TABS(0, 1, 0, 0);
	}
	else
	{
		switch ((int)ptNpc->dwClassId)
		{
		case 154:
		case 178:
		case 253:
		case 257:
			sgbNPCMaxPages = 3;
			INV_PAGE_TABS(3338, 4, 6, 1);
			break;
		case 147:
		case 148:
		case 177:
		case 199:
		case 202:
		case 252:
		case 254:
		case 255:
		case 405:
			sgbNPCMaxPages = 3;
			INV_PAGE_TABS(0, 1, 0, 0);
			break;
		default:
			sgnInvPageTabs = 0;
			return;
		}
	}
	INV_PAGE_TABS_LAST(i);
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
		case 147:
			fTick = TRUE;
			sgbInvPage = 0;
			break;
		case 148:
		case 257:
		case 405:
			fTick = TRUE;
			sgbInvPage = 3;
			break;
		case 154:
			fTick = TRUE;
			sgbInvPage = 1;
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
#line 6537
	D2ASSERT(sgInventoryMode == BUYSELL_VERIFY);
	for (i = 0; i < 4; i++)
		sgatInvPageTab[i].dwPressed = 0;
	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
}

void __fastcall UIInvSetBuySellWaitingChecked(void)
{
#line 6546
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

#line 6564
	D2ASSERT(sgInventoryMode == BUYSELL_WAITING_FOR_RESULTS);
	sgnInv1013dbc8 = -1;
	for (i = 0; i < sgnInvPageTabs; i++)
	{
		if (sgatInvPageTab[i].dwPressed)
		{
			sgnInv1013dbc8 = i;
			break;
		}
	}
	for (i = 0; i < 4; i++)
		sgatInvPageTab[i].dwPressed = 0;
	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
}

void __fastcall UIInvSetBuySellDisplaying(void)
{
#line 6585
	D2ASSERT(sgInventoryMode == BUYSELL_WAITING_FOR_RESULTS);
	sgInventoryMode = BUYSELL_DISPLAYING_RESULTS;
}

void __fastcall UIInvEndBuySellDisplaying(void)
{
	int i;

#line 6591
	D2ASSERT(sgInventoryMode == BUYSELL_DISPLAYING_RESULTS);
	for (i = 0; i < 4; i++)
		sgatInvPageTab[i].dwPressed = 0;
	sgInventoryMode = 1;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory));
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
	int nCursorX, nCursorY;
	BOOL fDown;
	DWORD dwColor;
	const WORD *pwszText;
	int nTextWidth;
	int k;

	dwFont = D2WinFontSet(1);
	Unicode wszText[60];
	for (k = 0; k < 18; k++)
		((DWORD *)&tCelContext)[k] = 0;
	tCelContext.dwDirection = 0;
	switch (nKind)
	{
	case 1:
		dwGold = StatsUnitGetValue(UnitGetPlayer(), 14);
		nNumberX = 428;
		nNumberY = 408;
		nButtonX = 403;
		nButtonY = 411;
		nWidth = 89;
		fDown = sgdwInv1013dcc8 != 0;
		break;
	case 0:
		dwGold = StatsUnitGetValue(UnitGetPlayer(), 15);
		nNumberX = 165;
		nNumberY = 236;
		nButtonX = 73;
		nButtonY = 238;
		nWidth = 77;
		fDown = sgdwInv1013dccc != 0;
		nCursorX = (int)CursorGetX();
		nCursorY = (int)CursorGetY();
		if (nCursorX >= nButtonX && nCursorX <= 93 && nCursorY >= 220 && nCursorY <= nButtonY)
			D2WinFontSetHoverText(D2LangStrGetStringByIndex(4124), 53, 218, 0, 0);
		break;
	case 3:
		StatsUnitGetValue(UnitGetPlayer(), 15);
		StatsUnitGetValue(UnitGetPlayer(), 14);
		nNumberY = 257;
		nButtonX = 213;
		nButtonY = 183;
		nWidth = 77;
		fDown = sgdwGuildStone1013d870 != 0;
		break;
	case 4:
		dwRecord = GuildGetData();
		if (dwRecord)
			dwGold = GuildsGetCounterA(dwRecord);
		else
			dwGold = 0;
		nNumberX = 165;
		nNumberY = 162;
		nButtonX = 50;
		nButtonY = 164;
		nWidth = 77;
		fDown = sgdwInv1013dce8 != 0;
		break;
	default:
		dwGold = StatsUnitGetValue(UnitGetPlayer(), 15);
		nWidth = 77;
		nNumberX = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(4128)) + 22;
		nButtonX = 0;
		nButtonY = 0;
		fDown = FALSE;
		nNumberY = 372;
		break;
	}
	if (nKind != 3)
	{
		Unicode wszNumber[20];
		SStrPrintf(szNumber, 20, "%d", dwGold);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 19);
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
		D2WinFontDrawText(D2LangStrGetStringByIndex(4128), 21, nNumberY, 0, 0);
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
	if (nX >= sgtInvGrid.Left && nX <= sgtInvGrid.Right && nY >= sgtInvGrid.Top && nY <= sgtInvGrid.Bottom)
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
			if (nX >= 0 && nX <= sgtInvRect.Left && nY >= 0 && nY <= sgtInvRect.Bottom)
			{
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				if (nX >= sgtInvNpcGrid.Left && nX <= sgtInvNpcGrid.Right && nY >= sgtInvNpcGrid.Top && nY <= sgtInvNpcGrid.Bottom)
				{
					if (sghSelItem)
					{ DWORD dwId;
						if (UINPCMenuGetActiveId(&dwId))
						{
							ptNpc = UnitGetFromId(dwId, 1);
							if (ptNpc)
							{
								if (sghSelItem && UINPCMenuStartTransaction(ptNpc, sghSelItem, FALSE, nX, nY, 1, 0))
									CursorSetHeldItem(NULL);
							}
							else
							{
								for (i = 0; i < 4; i++)
									sgatInvPageTab[i].dwPressed = 0;
								sgInventoryMode = 1;
								dwInventory = UnitGetPlayer()->ptInventory;
								CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
							}
						}
						else
						{
							for (i = 0; i < 4; i++)
								sgatInvPageTab[i].dwPressed = 0;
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
									sgatInvPageTab[i].dwPressed = 0;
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
								sgatInvPageTab[i].dwPressed = 0;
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
			if (nX >= sgtInvCubeGrid.Left && nX < sgtInvCubeGrid.Right && nY >= sgtInvCubeGrid.Top && nY <= sgtInvCubeGrid.Bottom)
				UnitSndPlayPlayerEvent(ptPlayer, 18);
		}
		else if (sgInventoryMode == 12)
		{
			if (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom)
			{
				if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
					UIInvOnRButtonDown(ptMsg);
				else
					UIInvUseItemAt(ptPlayer, ptPlayer->ptInventory, nX, nY, 4);
			}
		}
		else if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
		{
			for (i = 0; i < 4; i++)
				sgatInvPageTab[i].dwPressed = 0;
			sgInventoryMode = 1;
			dwInventory = UnitGetPlayer()->ptInventory;
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
		}
	}
	else if ((int)sgInventoryMode >= 2 && (int)sgInventoryMode <= 4)
	{
		for (i = 0; i < 4; i++)
			sgatInvPageTab[i].dwPressed = 0;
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
	sgnInv1013db08 = 0;
	sgnInv1013db10 = 0;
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	if (CursorGetHeldItem() && nX >= sgtInvNpcRect.Left && nX <= sgtInvNpcRect.Right && nY >= sgtInvNpcRect.Top && nY <= sgtInvNpcRect.Bottom)
		return;
	if (sgInventoryMode && UINPCMenuGetActiveId(&dwId))
	{
		ptNpc = UnitGetFromId(dwId, 1);
		if (ptNpc)
		{
			dwNpcInv = ptNpc->ptInventory;
			if (nX >= sgtInvNpcRect.Left && nX <= sgtInvNpcRect.Right && nY >= sgtInvNpcRect.Top && nY <= sgtInvNpcRect.Bottom)
			{
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				if (nX >= sgtInvNpcGrid.Left && nX <= sgtInvNpcGrid.Right && nY >= sgtInvNpcGrid.Top && nY <= sgtInvNpcGrid.Bottom)
				{
					UIInvSelectGridPlace(ptNpc, dwNpcInv, NULL, (DWORD)nX, (DWORD)nY, &sgtInvNpcGrid, sgbInvPage);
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
		if (!UIPanelTestBeltHasUpperRows() && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416 && sgInventoryMode == 1)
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

			if (nX < 0 || nX > sgtInvRect.Left || nY < 0 || nY > sgtInvRect.Bottom)
			{
				UIInvOnLButtonDown(ptMsg);
				return;
			}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			if (nX < sgtInvNpcGrid.Left || nX > sgtInvNpcGrid.Right || nY < sgtInvNpcGrid.Top || nY > sgtInvNpcGrid.Bottom)
				return;
			if (CursorGetState() == 6 || !UINPCMenuGetActiveId(&dwId))
				return;
			ptNpc = UnitGetFromId(dwId, 1);
			if (!ptNpc)
				return;
			hItem = CursorGetHeldItem();
			if (!hItem)
				return;
			if (UINPCMenuStartTransaction(ptNpc, hItem, TRUE, nX, nY, 1, 0))
				CursorSetHeldItem(NULL);
			return;
		}
		if (UIPanelTestPointOnBelt(ptMsg) == 1)
		{
			for (i = 0; i < 4; i++)
				sgatInvPageTab[i].dwPressed = 0;
			sgInventoryMode = 1;
			dwInventory = UnitGetPlayer()->ptInventory;
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
			return;
		}
		ptMsg->dwHandled = 0;
		if (nX >= 0 && nX <= 319 && nY >= 0 && nY <= 30)
		{
			if (nX <= 80)
			{
				if (sgatInvTab[0].dwEnabled && sgbInvPage)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(0);
				}
			}
			else if (nX <= 160)
			{
				if (sgatInvTab[1].dwEnabled && sgbInvPage != 1)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(1);
				}
			}
			else if (nX <= 240)
			{
				if (sgatInvTab[2].dwEnabled && sgbInvPage != 2)
				{
					SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
					sgdwInv1013db8c = 0;
					UIInvSelectNPCTradePage(2);
				}
			}
			else if (nX < 320)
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
		if (nX >= sgtInvNpcRect.Left && nX <= sgtInvNpcRect.Right && nY >= 371 && nY <= sgtInvNpcRect.Bottom)
		{
			fActive = FALSE;
			nFound = -1;
			nActive = 0;
			for (i = 0; i < sgnInvPageTabs; i++)
			{
				if (sgatInvPageTab[i].dwPressed == 1)
				{
					nActive = i;
					fActive = TRUE;
				}
				if (sgnInv1013db08 > sgaanInvPageTabX[sgnInvPageTabRow][i] && sgnInv1013db08 < sgaanInvPageTabX[sgnInvPageTabRow][i] + 45 && sgnInv1013db10 > 371 && sgnInv1013db10 < 415)
					nFound = i;
			}
			if (nFound != -1)
			{
				if (sgatInvPageTab[nFound].dwEnabled == 1)
				{
					SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
					if (fActive == 1)
					{
						if (nFound == nActive)
						{
							sgatInvPageTab[nFound].dwPressed = 0;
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
							sgatInvPageTab[nFound].dwPressed = 1;
							sgatInvPageTab[nActive].dwPressed = 0;
						}
					}
					else
						sgatInvPageTab[nFound].dwPressed = 1;
					sgdwInv1013dd28 = 1;
				}
				else
				{
					for (i = 0; i < 4; i++)
						sgatInvPageTab[i].dwPressed = 0;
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
		if (nX >= sgtInvNpcRect.Left && nX <= sgtInvNpcRect.Right && nY >= sgtInvNpcRect.Top && nY <= sgtInvNpcRect.Bottom)
		{
			DWORD dwId;

			if ((sgInventoryMode == 1 || sgInventoryMode == 2) && nX >= sgtInvNpcGrid.Left && nX <= sgtInvNpcGrid.Right && nY >= sgtInvNpcGrid.Top && nY <= sgtInvNpcGrid.Bottom && UINPCMenuGetActiveId(&dwId))
			{
				ptNpc = UnitGetFromId(dwId, 1);
				if (ptNpc)
					UIInvClickGridBox(ptNpc, ptNpc->ptInventory, nX, nY, &sgtInvNpcGrid, sgbInvPage);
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
typedef int InvTradePad01; typedef int InvTradePad02; typedef int InvTradePad03; typedef int InvTradePad04; typedef int InvTradePad05; typedef int InvTradePad06; typedef int InvTradePad07; typedef int InvTradePad08; typedef int InvTradePad09; typedef int InvTradePad10; typedef int InvTradePad11; typedef int InvTradePad12; typedef int InvTradePad13; typedef int InvTradePad14; typedef int InvTradePad15; typedef int InvTradePad16; typedef int InvTradePad17; typedef int InvTradePad18; typedef int InvTradePad19; typedef int InvTradePad20; typedef int InvTradePad21; typedef int InvTradePad22; typedef int InvTradePad23; typedef int InvTradePad24; typedef int InvTradePad25; typedef int InvTradePad26; typedef int InvTradePad27; typedef int InvTradePad28; typedef int InvTradePad29; typedef int InvTradePad30; typedef int InvTradePad31; typedef int InvTradePad32; typedef int InvTradePad33; typedef int InvTradePad34; typedef int InvTradePad35; typedef int InvTradePad36; typedef int InvTradePad37; typedef int InvTradePad38; typedef int InvTradePad39; typedef int InvTradePad40; typedef int InvTradePad41; typedef int InvTradePad42; typedef int InvTradePad43; typedef int InvTradePad44; typedef int InvTradePad45; typedef int InvTradePad46;
void __stdcall UIInvNPCTradeOnLButtonUp(_PARAMS *ptMsg)
{
	INVPAGETAB *ptTab;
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
		if (nX >= sgtInvNpcRect.Left && nX <= sgtInvNpcRect.Right && nY >= 371 && nY <= sgtInvNpcRect.Bottom)
		{
			i = 0; ptTab = sgatInvPageTab;
			if (sgnInvPageTabs > 0) while (1)
			{
				if (ptTab->dwEnabled == 1 && sgnInv1013db08 > sgaanInvPageTabX[sgnInvPageTabRow][i] && sgnInv1013db08 < sgaanInvPageTabX[sgnInvPageTabRow][i] + 45 && sgnInv1013db10 > 371 && sgnInv1013db10 < 415 && ptTab->dwPressed == 1)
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
						sgnInv1013db08 = 0;
						sgnInv1013db10 = 0;
						return;
					}
					sgInventoryMode = ptTab->dwInventoryMode;
#line 7599
					D2ASSERT(sgbNPCMaxPages < MAX_INV_PAGES);
					if (ptTab->wFrame == 14)
					{
						UIInvClearDescAndSelection();
						fCursor = FALSE;
					}
					else if (ptTab->wFrame == 12)
					{
						UIInvClearDescAndSelection();
						fCursor = FALSE;
					}
					else
					{
						fCursor = TRUE;
						CursorSetBuySell(ptTab->dwCursorFrame, FALSE);
						sgnInv1013dbc8 = i;
						sgdwInv1013dbcc = ptTab->wFrame;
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
				if (sgatInvPageTab[i].dwPressed == 1)
					sgatInvPageTab[i].dwPressed = 0;
			}
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		sgdwInv1013dd28 = 0;
	}
	dwInventory = UnitGetPlayer()->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(dwInventory) && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		dwInventory = UnitGetPlayer()->ptInventory;
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
		UINPCMenuClosePanelAndEnd();
	}
}

void __stdcall UIInvTradeOnRButton(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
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
		sgatInvPageTab[i].dwPressed = 0;
	sgInventoryMode = 1;
	dwInventory = UnitGetPlayer()->ptInventory;
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(dwInventory));
	nTab = sgnInv1013dbc8;
	if (nTab >= 0 && nTab < sgnInvPageTabs)
	{
		for (i = 0; i < 4; i++)
			sgatInvPageTab[i].dwPressed = sgatInvPageTab[i].wFrame == sgdwInv1013dbcc;
		sgInventoryMode = sgatInvPageTab[nTab].dwInventoryMode;
		CursorSetBuySell(sgatInvPageTab[nTab].dwCursorFrame, FALSE);
	}
	if (!UINPCMenuGetActiveId(&dwNpcId))
		return;
	hNpc = UnitGetFromId(dwNpcId, UNIT_MONSTER);
	if (!hNpc)
		return;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nX >= sgtInvNpcGrid.Left && nX <= sgtInvNpcGrid.Right && nY >= sgtInvNpcGrid.Top && nY <= sgtInvNpcGrid.Bottom)
	{
		UIInvSelectGridPlace(hNpc, hNpc->ptInventory, NULL, (DWORD)nX, (DWORD)nY, &sgtInvNpcGrid, sgbInvPage);
		sgdwInv100fabe4 = 0;
	}
}

BOOL __stdcall UIInvPassMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
	{
		if (nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416 && sgdwInv1013dd1c)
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
	if (nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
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
}

void __fastcall UIInvUnloadTradePictures(void)
{
	if (sghInv1013db0c)
	{
		ArchiveFreeCel(sghInv1013db0c);
		sghInv1013db0c = NULL;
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
		ScrollSetSplit(1);
		if (!sghInv1013db0c)
		{
			SStrPrintf(szPath, 260, "%s\\ui\\panel\\trade", "DATA\\GLOBAL");
			sghInv1013db0c = ArchiveLoadCel(szPath, 0);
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
	{
		UIInvOnMouseMove(ptMsg);
		return;
	}
	if (nX > sgtInvTrade2Grid.Left && nX < sgtInvTrade2Grid.Right && nY >= sgtInvTrade2Grid.Top && nY <= sgtInvTrade2Grid.Bottom)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestBeltHasUpperRows() && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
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
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		return;
	}
	if (nX > sgtInvTrade2Grid.Left && nX < sgtInvTrade2Grid.Right && nY >= sgtInvTrade2Grid.Top && nY <= sgtInvTrade2Grid.Bottom)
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
	if (nX > 223 && nX < 255 && nY > 384 && nY < 416)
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
	}
	else if (nX > 275 && nX < 307 && nY > 384 && nY < 416)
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
	else
	{
		if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423)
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
		return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	sgdwInv1013dd1c = 0;
	sgdwInv1013dd20 = 0;
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(dwInventory) && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		UITradeGiveUp();
		return;
	}
	if (nX <= sgtInvTrade2Grid.Left || nX >= sgtInvTrade2Grid.Right || nY < sgtInvTrade2Grid.Top || nY > sgtInvTrade2Grid.Bottom)
	{
		if (nX > 223 && nX < 255 && nY > 384 && nY < 416)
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
		if (nX > 275 && nX < 307 && nY > 384 && nY < 416)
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
		if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423 && !sgdwInv1013dcc4)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom) || (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom))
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestBeltHasUpperRows() && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nY >= 221 && nY <= 238 && nX >= 73 && nX <= 150)
	{
		sgdwInv1013dccc = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > 275 && nX < 315 && nY > 380 && nY < 420)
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
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX > sgtInvBankGrid.Left && nX <= sgtInvBankGrid.Right && nY >= sgtInvBankGrid.Top && nY <= sgtInvBankGrid.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423)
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
	}
	else if (nY >= 221 && nY <= 238 && nX >= 73 && nX <= 150)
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
	}
	else if (nX >= sgtInvBankRect.Left && nX < sgtInvBankRect.Right && nY >= 0 && nY <= sgtInvBankRect.Bottom)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(dwInventory) && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		UIChangeState(25, 1, 0);
		return;
	}
	if (nX > 275 && nX < 315 && nY > 380 && nY < 420)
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
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423 && !sgdwInv1013dcc4)
		UICreateNumberBox(3);
	if (nY >= 221 && nY <= 238 && nX >= 73 && nX <= 150 && !sgdwInv1013dcc4)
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

void __stdcall UIInvBankNothing(_PARAMS *ptMsg)
{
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
}

void __stdcall UIInvOnBeltKey(_PARAMS *ptMsg)
{
	if (!(ptMsg->dwLParam & 1073741824))
		UICmdTblOnBeltShow();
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
}

void __stdcall UIInvCubeOnMouseMove(_PARAMS *ptMsg)
{
	int nX, nY;
	BOOL fIn;

	if (sgInventoryMode != 14)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom) || (nX >= sgtInvCubeGrid.Left && nX < sgtInvCubeGrid.Right && nY >= sgtInvCubeGrid.Top && nY <= sgtInvCubeGrid.Bottom))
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestBeltHasUpperRows() && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > 275 && nX < 315 && nY > 380 && nY < 420)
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
	if (nX > 144 && nX < 184 && nY > 257 && nY < 297)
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
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtInvCubeGrid.Left && nX < sgtInvCubeGrid.Right && nY >= sgtInvCubeGrid.Top && nY <= sgtInvCubeGrid.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423)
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
	else if (nX >= sgtInvCubeRect.Left && nX < sgtInvCubeRect.Right && nY >= 0 && nY <= sgtInvCubeRect.Bottom)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(dwInventory) && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		UIChangeState(26, 1, 0);
		return;
	}
	if (nX > 275 && nX < 315 && nY > 380 && nY < 420)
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
	else if (nX > 144 && nX < 184 && nY > 257 && nY < 297)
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
		if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423 && !sgdwInv1013dcc4)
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
	if (sgpInv1013db48)
		UIDialogDraw(sgpInv1013db48);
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestBeltHasUpperRows() && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nY >= 147 && nY <= 164 && nX >= 50 && nX <= 127)
	{
		sgdwInv1013dce8 = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > 272 && nX < 312 && nY > 380 && nY < 420)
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
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtInvGuildGrid.Left && nX < sgtInvGuildGrid.Right && nY >= sgtInvGuildGrid.Top && nY <= sgtInvGuildGrid.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (!INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423)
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
	else if (nY >= 147 && nY <= 164 && nX >= 50 && nX <= 127)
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
	else if (nX >= sgtInvGuildRect.Left && nX < sgtInvGuildRect.Right && nY >= 0 && nY <= sgtInvGuildRect.Bottom)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(dwInventory) && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		UIChangeState(28, 1, 0);
		return;
	}
	if (nX > 272 && nX < 312 && nY > 380 && nY < 420)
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
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) && nY >= 393 && nY <= 411 && nX >= 403 && nX <= 423 && !sgdwInv1013dcc4)
		UICreateNumberBox(6);
	if (nY >= 147 && nY <= 164 && nX >= 50 && nX <= 127 && !sgdwInv1013dcc4)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom) || (nX >= sgtInvGuildGrid.Left && nX < sgtInvGuildGrid.Right && nY >= sgtInvGuildGrid.Top && nY <= sgtInvGuildGrid.Bottom))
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	if (!UIPanelTestBeltHasUpperRows() && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		sgdwInv1013dd1c = 1;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	if (nX > 272 && nX < 312 && nY > 380 && nY < 420)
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
	if (nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX >= sgtInvTrophyGrid.Left && nX < sgtInvTrophyGrid.Right && nY >= sgtInvTrophyGrid.Top && nY <= sgtInvTrophyGrid.Bottom)
	{
		UIInvOnLButtonDown(ptMsg);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	else if (nX > sgtInvTrophyRect.Left && nX < sgtInvTrophyRect.Right && nY >= 0 && nY <= sgtInvTrophyRect.Bottom)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	dwInventory = UnitGetPlayer()->ptInventory;
	if (!UIPanelTestBeltHasUpperRows() && !INVENTORYGetCursorItem(dwInventory) && nX >= 338 && nX <= 370 && nY >= 384 && nY <= 416)
	{
		UIChangeState(29, 1, 0);
		return;
	}
	if (nX > 272 && nX < 312 && nY > 380 && nY < 420)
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
	sgnInv1013db08 = nX;
	sgnInv1013db10 = nY;
	fIn = FALSE;
	if ((nX > sgtInvRect.Left && nX < sgtInvRect.Right && nY >= sgtInvRect.Top && nY <= sgtInvRect.Bottom) || (nX >= sgtInvTrophyGrid.Left && nX < sgtInvTrophyGrid.Right && nY >= sgtInvTrophyGrid.Top && nY <= sgtInvTrophyGrid.Bottom))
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

	if (sgpInv1013db48)
		return;
	sgpInv1013db48 = UIDialogCreateWithFrame(75, 30, UIInvOnGuildPostsCancel, NULL, 0, 0, FALSE, 490, 350, 1, 1);
	UIDialogSetHighlightMode(sgpInv1013db48, 1);
	UIDialogAddLine(sgpInv1013db48, (const WCHAR *)D2LangStrGetStringByIndex(4035), 21, 0, 4, 1, NULL, FALSE);
	ptList = new ListBoxWrapper(75, 65, 490, 280, 2, 0, 1, NULL);
	sgpInv1013dae8 = ptList;
	if (!ptList)
		return;
	UIDialogAddWidget(sgpInv1013db48, sgpInv1013dae8, 35, 30);
	ptEdit = new EditBoxWrapper(100, 368, -1, -1, (DWORD)-1, 256, NULL, 1);
	sgpInv1013dae4 = ptEdit;
	if (!ptEdit)
		return;
	UIDialogAddWidget(sgpInv1013db48, sgpInv1013dae4, 0, 0);
	sgpInv1013dae4->SetKeyFilter(UIInvOnGuildPostsEditKey);
	sgpInv1013dae4->SetWidth(280);
	sgpInv1013dae4->SetKeyRepeat(1);
	sgpInv1013dac8 = new ButtonWrapper(460, 378, 1, UIInvOnGuildPostsButton);
	UIDialogAddWidget(sgpInv1013db48, sgpInv1013dac8, 0, 0);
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
	sgpInv1013dae4->GetText((DWORD)szText);
	MsgSendGuildText(szText);
	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
	sgpInv1013dae4->SetText((DWORD)"");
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
	if (sgpInv1013dae8)
	{
		delete sgpInv1013dae8;
		sgpInv1013dae8 = NULL;
	}
	if (sgpInv1013dae4)
	{
		delete sgpInv1013dae4;
		sgpInv1013dae4 = NULL;
	}
	if (sgpInv1013dac8)
	{
		delete sgpInv1013dac8;
		sgpInv1013dac8 = NULL;
	}
	if (sgpInv1013db48)
	{
		UIDialogDestroy(sgpInv1013db48);
		sgpInv1013db48 = NULL;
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

	sgpInv1013dae8->RemoveAllEntries();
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
			sgpInv1013dae8->AddEntry((WORD *)wszLine, NULL, NULL, NULL, NULL, NULL, 0, 0, 1, 14);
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
		ArchiveFreeCel(sghInv1013dba4);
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

void __fastcall UIInvClearOpeningFlag(void)
{
	sgdwInv1013d9f8 = 0;
}

BOOL __fastcall UIInvTestItemSelected(void)
{
	return sghSelItem != NULL;
}

static __inline UNIT *UIInvGetCursorItem(void)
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
	sgnInv1013db08 = 0;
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
