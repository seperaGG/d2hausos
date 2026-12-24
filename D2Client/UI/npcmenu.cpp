#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\npcmenu.cpp"
#include "D2Client.h"

#include "D2Macros.h"
#include "D2Lang.imports.h"

#pragma pack(push, 1)

struct NPCRECORD;

struct UISTATEITEM
{
 	WORD		wNameString;
 	BYTE		unobserved_02[2];
 	DWORD		dwSeed;
 	BOOL		fUsed;
 	BYTE		unobserved_0c[4];
};
struct UISTATE
{
 	BYTE		field_00;
 	BYTE		fText;
 	BYTE		bEntriesRolled;
 	DWORD		CurrentState;
 	BYTE		unobserved_07[4];
 	DWORD		dwPlayerGold;
 	WORD		wScrollText;
 	WORD		wFollowUpText;
 	WORD		wChosenText;
 	NPCRECORD	*ptRecord;
 	DWORD		dwRecordIndex;
 	UISTATEITEM	atItems[10];
 	DWORD		dwNpcId;
 	BOOL		fNpc;
 	DWORD		dwNpcClass;
 	DWORD		Transaction;
 	BYTE		unobserved_cd[4];
 	DWORD		dwQuestMessagePending;
 	WORD		wQuestMessageKind;
 	DWORD		dwSoldFromCursor;
 	DWORD		dwPlayerQuestRecord;
 	DWORD		dwGameQuestRecord;
 	DWORD		field_e3;
 	DWORD		field_e7;
 	DWORD		dwWaitLimitTick;
 	DWORD		dwWaitEndTick;
 	DWORD		dwBoughtItemSound;
 	DIALOG		*hDialogConfirm;
 	DIALOG		*hDialogResults;
 	DIALOG		*hDialogWaiting;
 	DIALOG		*hDialogMainMenu;
 	DIALOG		*hDialogTalkMenu;
 	DIALOG		*hDialogHireList;
 	DIALOG		*hDialogInterrupt;
 	DWORD		dwPrice;
 	ListBoxWrapper	*ptList;
 	SCMD_23		tCmd;
 	DWORD		dwItemAnswerPending;
 	WORD		awTextsShown[10];
 	WORD		wNumTextsShown;
 	DWORD		dwTradeKind;
 	BOOL		fSound;
 	DWORD		dwSound;
};

struct NPCMENUTRADE
{
 	BYTE		bHasItem;
 	DWORD		dwItemClassId;
 	DWORD		dwItemId;
 	DWORD		dwCancelTick;
 	DWORD		dwNumCancelled;
 	DWORD		dwSendTick;
 	Unicode		wszText[40];
};

struct NPCENTRY
{
 	WORD		wText;
 	BYTE		bQuestTest;
 	DWORD		dwQuestTestWanted;
 	DWORD		dwQuest;
 	DWORD		dwPlayerClass;
};

struct NPCRECORD
{
 	DWORD		dwClass;
 	BYTE		field_04;
 	NPCENTRY	*ptEntries;
 	DWORD		dwEntries;
 	DWORD		dwEntry;
 	BYTE		bEntrySaid;
 	BYTE		field_12;
 	BYTE		field_13;
 	BYTE		bNoIntroduction;
 	BYTE		bGreetingDue;
};

struct NPCMENU
{
 	DWORD		dwClass;
 	DWORD		nItems;
 	WORD		awString[5];
 	PFNUIWIDGET	apfn[5];
 	BYTE		bOpenAfterText;
};

struct NPCTEXTSWAP
{
 	DWORD		dwClass;
 	WORD		wFrom;
 	WORD		wTo;
};

#pragma pack(pop)

struct NPCMENULINE
{
 	DWORD		dwClass;
 	DWORD		dwQuest;
 	DWORD		dwQuestFlag;
 	BOOL		fSet;
 	PFNUIWIDGET	pfn;
};

#define HealPlayer			6
#define UIStateHealPlayer	8
#define UIStateGraphicVerifyingAction	4

static BOOL __fastcall UINPCMenuAddHireLine(void);
static BOOL __fastcall UINPCMenuAddGoEastLine(void);
static BOOL __fastcall UINPCMenuAddSailEastLine(void);
static BOOL __fastcall UINPCMenuAddImbueLine(void);
static struct
{
	NPCMENULINE atLines100fc028[4];
	int nLines100fc028[1];
} sgtNpcMenuLines =
{
	{
		{ 155, 6, 0, 1, UINPCMenuAddGoEastLine },
		{ 210, 14, 0, 1, UINPCMenuAddSailEastLine },
		{ 150, 2, 0, 1, UINPCMenuAddHireLine },
		{ 154, 3, 1, 1, UINPCMenuAddImbueLine },
	},
	{
		4,
	},
};

static struct
{
	NPCENTRY atNpcEntries100fc080[12];
	DWORD nNpcEntries100fc134;
	NPCENTRY atNpcEntries100fc138[11];
	BYTE field_15d[3];
	DWORD nNpcEntries100fc1e0;
	BYTE field_164[4];
	NPCENTRY atNpcEntries100fc1e8[9];
	BYTE field_1ef[1];
	DWORD nNpcEntries100fc270;
	BYTE field_1f4[4];
	NPCENTRY atNpcEntries100fc278[7];
	BYTE field_261[3];
	DWORD nNpcEntries100fc2e4;
	NPCENTRY atNpcEntries100fc2e8[7];
	BYTE field_2d1[3];
	DWORD nNpcEntries100fc354;
	NPCENTRY atNpcEntries100fc358[8];
	DWORD nNpcEntries100fc3d0;
	BYTE field_354[4];
	NPCENTRY atNpcEntries100fc3d8[9];
	BYTE field_3df[1];
	DWORD nNpcEntries100fc460;
	BYTE field_3e4[200];
	DWORD nNpcEntries100fc52c;
	NPCENTRY atNpcEntries100fc530[10];
	BYTE field_546[2];
	DWORD nNpcEntries100fc5c8;
	BYTE field_54c[4];
	NPCENTRY atNpcEntries100fc5d0[12];
	DWORD nNpcEntries100fc684;
	NPCENTRY atNpcEntries100fc688[14];
	BYTE field_6da[2];
	DWORD nNpcEntries100fc75c;
	NPCENTRY atNpcEntries100fc760[12];
	DWORD nNpcEntries100fc814;
	NPCENTRY atNpcEntries100fc818[11];
	BYTE field_83d[3];
	DWORD nNpcEntries100fc8c0;
	BYTE field_844[4];
	NPCENTRY atNpcEntries100fc8c8[10];
	BYTE field_8de[2];
	DWORD nNpcEntries100fc960;
	BYTE field_8e4[4];
	NPCENTRY atNpcEntries100fc968[12];
	DWORD nNpcEntries100fca1c;
	NPCENTRY atNpcEntries100fca20[11];
	BYTE field_a45[3];
	DWORD nNpcEntries100fcac8;
	BYTE field_a4c[4];
	NPCENTRY atNpcEntries100fcad0[12];
	DWORD nNpcEntries100fcb84;
	NPCENTRY atNpcEntries100fcb88[7];
	BYTE field_b71[3];
	DWORD nNpcEntries100fcbf4;
	NPCENTRY atNpcEntries100fcbf8[11];
	BYTE field_c1d[3];
	DWORD nNpcEntries100fcca0;
	BYTE field_c24[4];
	NPCENTRY atNpcEntries100fcca8[12];
	DWORD nNpcEntries100fcd5c;
	NPCENTRY atNpcEntries100fcd60[9];
	BYTE field_d67[1];
	DWORD nNpcEntries100fcde8;
	BYTE field_d6c[4];
	NPCENTRY atNpcEntries100fcdf0[11];
	BYTE field_e15[3];
	DWORD nNpcEntries100fce98;
	BYTE field_e1c[4];
	NPCENTRY atNpcEntries100fcea0[12];
	DWORD nNpcEntries100fcf64;
	NPCENTRY atNpcEntries100fcf68[3];
	BYTE field_f15[3];
	DWORD nNpcEntries100fcf98;
	BYTE field_f1c[4];
	NPCENTRY atNpcEntries100fcfa0[3];
	BYTE field_f4d[3];
	DWORD nNpcEntries100fcfd0;
	BYTE field_f54[4];
	NPCENTRY atNpcEntries100fcfd8[6];
	BYTE field_fb2[2];
	DWORD nNpcEntries100fd034;
	NPCRECORD atNpcRecords[35];
} sgtNpcEntryBlock =
{
	{
		{ 24, 0, 1, 7, 5 },
		{ 25, 0, 1, 7 },
		{ 26, 0, 1, 7 },
		{ 27, 1, 0, 4, 5 },
		{ 28, 1, 0, 7, 5 },
		{ 29, 0, 1, 7, 5 },
		{ 30, 1, 0, 3, 5 },
		{ 31, 0, 1, 7, 5 },
		{ 32, 0, 1, 7, 5 },
		{ 33, 0, 1, 7, 5 },
		{ 34, 0, 1, 7, 5 },
		{ 35, 0, 1, 7, 5 },
	},
	12,
	{
		{ 0, 0, 1, 7, 5 },
		{ 1, 0, 1, 7, 3 },
		{ 2, 0, 1, 7, 3 },
		{ 3, 1, 1, 4, 5 },
		{ 4, 0, 1, 7, 5 },
		{ 5, 0, 1, 7, 5 },
		{ 6, 0, 1, 7, 5 },
		{ 7, 0, 1, 7, 5 },
		{ 8, 0, 1, 7, 5 },
		{ 9, 1, 0, 6, 5 },
		{ 10, 1, 0, 4, 5 },
	},
	{ 0 },
	11,
	{ 0 },
	{
		{ 45, 0, 1, 7, 5 },
		{ 46, 0, 1, 7, 2 },
		{ 47, 0, 1, 7, 2 },
		{ 48, 1, 0, 4, 5 },
		{ 49, 0, 1, 7, 5 },
		{ 50, 0, 1, 7, 5 },
		{ 51, 0, 1, 7, 5 },
		{ 52, 1, 0, 6, 5 },
		{ 53, 0, 1, 7, 5 },
	},
	{ 0 },
	9,
	{ 0 },
	{
		{ 54, 0, 1, 7, 5 },
		{ 54, 0, 1, 7, 5 },
		{ 54, 0, 1, 7, 5 },
		{ 55, 0, 1, 7, 5 },
		{ 56, 0, 1, 7, 5 },
		{ 57, 0, 1, 7, 5 },
		{ 58, 0, 1, 7, 5 },
	},
	{ 0 },
	7,
	{
		{ 297, 0, 1, 7, 5 },
		{ 297, 0, 1, 7, 5 },
		{ 297, 0, 1, 7, 5 },
		{ 298, 0, 1, 7, 5 },
		{ 299, 0, 1, 7, 5 },
		{ 300, 0, 1, 7, 5 },
		{ 301, 0, 1, 7, 5 },
	},
	{ 0 },
	7,
	{
		{ 458, 0, 1, 7, 5 },
		{ 458, 0, 1, 7, 5 },
		{ 459, 0, 1, 7, 5 },
		{ 460, 0, 1, 7, 5 },
		{ 461, 0, 1, 7, 5 },
		{ 462, 0, 1, 7, 5 },
		{ 463, 0, 1, 7, 5 },
		{ 464, 0, 1, 7, 5 },
	},
	8,
	{ 0 },
	{
		{ 36, 0, 1, 7, 5 },
		{ 37, 0, 1, 7, 4 },
		{ 38, 0, 1, 7, 4 },
		{ 39, 1, 1, 4, 5 },
		{ 40, 0, 1, 7, 5 },
		{ 41, 0, 1, 7, 5 },
		{ 42, 0, 1, 7, 5 },
		{ 43, 0, 1, 7, 5 },
		{ 44, 0, 1, 7, 5 },
	},
	{ 0 },
	9,
	{
		0, 0, 0, 0, 11, 0, 0, 1, 0, 0, 0, 7, 0,
		0, 0, 5, 0, 0, 0, 12, 0, 0, 1, 0, 0, 0,
		7, 0, 0, 0, 1, 0, 0, 0, 13, 0, 0, 1, 0,
		0, 0, 7, 0, 0, 0, 1, 0, 0, 0, 14, 0, 0,
		1, 0, 0, 0, 7, 0, 0, 0, 5, 0, 0, 0, 15,
		0, 0, 1, 0, 0, 0, 7, 0, 0, 0, 5, 0, 0,
		0, 16, 0, 0, 1, 0, 0, 0, 7, 0, 0, 0, 5,
		0, 0, 0, 17, 0, 0, 1, 0, 0, 0, 7, 0, 0,
		0, 5, 0, 0, 0, 18, 0, 0, 1, 0, 0, 0, 7,
		0, 0, 0, 5, 0, 0, 0, 19, 0, 0, 1, 0, 0,
		0, 7, 0, 0, 0, 5, 0, 0, 0, 20, 0, 0, 1,
		0, 0, 0, 7, 0, 0, 0, 5, 0, 0, 0, 21, 0,
		0, 1, 0, 0, 0, 7, 0, 0, 0, 5, 0, 0, 0,
		22, 0, 0, 1, 0, 0, 0, 7, 0, 0, 0, 5, 0,
		0, 0, 23, 0, 1, 0, 0, 0, 0, 6, 0, 0, 0,
		5,
	},
	13,
	{
		{ 221, 0, 1, 15, 5 },
		{ 221, 0, 1, 15, 5 },
		{ 222, 0, 1, 15, 5 },
		{ 223, 0, 1, 15, 5 },
		{ 224, 1, 0, 11, 5 },
		{ 225, 0, 1, 15, 5 },
		{ 226, 0, 1, 15, 5 },
		{ 227, 0, 1, 15, 5 },
		{ 228, 0, 1, 15, 5 },
		{ 229, 0, 1, 15, 5 },
	},
	{ 0 },
	10,
	{ 0 },
	{
		{ 285, 0, 1, 15, 5 },
		{ 286, 0, 1, 15, 1 },
		{ 287, 0, 1, 15, 1 },
		{ 288, 0, 1, 15, 5 },
		{ 289, 0, 1, 15, 5 },
		{ 290, 1, 0, 13, 5 },
		{ 291, 0, 1, 15, 5 },
		{ 292, 0, 1, 15, 5 },
		{ 293, 0, 1, 15, 5 },
		{ 294, 1, 0, 14, 5 },
		{ 295, 1, 0, 11, 5 },
		{ 296, 0, 1, 15, 5 },
	},
	12,
	{
		{ 190, 0, 1, 15, 5 },
		{ 190, 0, 1, 15, 5 },
		{ 191, 0, 1, 15, 5 },
		{ 192, 1, 0, 11, 5 },
		{ 193, 0, 1, 15, 5 },
		{ 194, 0, 1, 15, 5 },
		{ 195, 0, 1, 15, 5 },
		{ 196, 0, 1, 15, 5 },
		{ 197, 0, 1, 15, 5 },
		{ 198, 0, 1, 15, 5 },
		{ 199, 1, 0, 14, 5 },
		{ 200, 0, 1, 15, 5 },
		{ 201, 0, 1, 15, 5 },
		{ 202, 0, 1, 15, 5 },
	},
	{ 0 },
	14,
	{
		{ 203, 0, 1, 15, 5 },
		{ 204, 0, 1, 15, 2 },
		{ 205, 0, 1, 15, 2 },
		{ 206, 0, 1, 15, 5 },
		{ 207, 0, 1, 15, 5 },
		{ 208, 1, 0, 11, 5 },
		{ 209, 1, 0, 9, 5 },
		{ 210, 1, 0, 11, 5 },
		{ 211, 0, 1, 15, 5 },
		{ 212, 0, 1, 15, 5 },
		{ 213, 0, 1, 15, 5 },
		{ 214, 0, 1, 15, 5 },
	},
	12,
	{
		{ 230, 0, 1, 15, 5 },
		{ 231, 0, 1, 15, 4 },
		{ 232, 0, 1, 15, 4 },
		{ 233, 1, 0, 11, 5 },
		{ 234, 0, 1, 15, 5 },
		{ 235, 0, 1, 15, 5 },
		{ 236, 0, 1, 15, 5 },
		{ 237, 0, 1, 15, 5 },
		{ 238, 1, 0, 11, 5 },
		{ 239, 0, 1, 15, 5 },
		{ 240, 0, 1, 15, 5 },
	},
	{ 0 },
	11,
	{ 0 },
	{
		{ 253, 0, 1, 15, 5 },
		{ 253, 0, 1, 15, 5 },
		{ 255, 1, 0, 9, 5 },
		{ 256, 1, 0, 9, 5 },
		{ 257, 0, 1, 15, 5 },
		{ 258, 1, 0, 11, 5 },
		{ 259, 0, 1, 15, 5 },
		{ 260, 0, 1, 15, 5 },
		{ 261, 1, 0, 14, 5 },
		{ 262, 0, 1, 15, 5 },
	},
	{ 0 },
	10,
	{ 0 },
	{
		{ 274, 0, 1, 15, 5 },
		{ 274, 0, 1, 15, 5 },
		{ 275, 0, 1, 15, 5 },
		{ 276, 0, 1, 15, 5 },
		{ 277, 0, 1, 15, 5 },
		{ 278, 0, 1, 15, 5 },
		{ 279, 1, 0, 11, 5 },
		{ 280, 0, 1, 15, 5 },
		{ 281, 0, 1, 15, 5 },
		{ 282, 0, 1, 15, 5 },
		{ 283, 1, 0, 11, 5 },
		{ 284, 0, 1, 15, 5 },
	},
	12,
	{
		{ 263, 0, 1, 15, 5 },
		{ 264, 0, 1, 15, 3 },
		{ 265, 0, 1, 15, 3 },
		{ 266, 0, 1, 15, 5 },
		{ 267, 1, 0, 11, 5 },
		{ 268, 0, 1, 15, 5 },
		{ 269, 0, 1, 15, 5 },
		{ 270, 0, 1, 15, 5 },
		{ 271, 0, 1, 15, 5 },
		{ 272, 0, 1, 15, 5 },
		{ 273, 0, 1, 15, 5 },
	},
	{ 0 },
	11,
	{ 0 },
	{
		{ 241, 0, 1, 15, 5 },
		{ 242, 0, 1, 15 },
		{ 243, 0, 1, 15 },
		{ 244, 1, 0, 11, 5 },
		{ 245, 0, 1, 15, 5 },
		{ 246, 1, 0, 14, 5 },
		{ 247, 0, 1, 15, 5 },
		{ 248, 0, 1, 15, 5 },
		{ 249, 0, 1, 15, 5 },
		{ 250, 0, 1, 15, 5 },
		{ 251, 0, 1, 15, 5 },
		{ 252, 0, 1, 15, 5 },
	},
	12,
	{
		{ 215, 0, 1, 15, 5 },
		{ 216, 0, 1, 15, 5 },
		{ 216, 0, 1, 15, 5 },
		{ 217, 0, 1, 15, 5 },
		{ 218, 1, 0, 11, 5 },
		{ 219, 0, 1, 15, 5 },
		{ 220, 0, 1, 15, 5 },
	},
	{ 0 },
	7,
	{
		{ 478, 0, 1, 23, 5 },
		{ 479, 0, 1, 23, 4 },
		{ 480, 0, 1, 23, 4 },
		{ 481, 0, 1, 23, 5 },
		{ 482, 0, 1, 23, 5 },
		{ 483, 0, 1, 23, 5 },
		{ 484, 0, 1, 23, 5 },
		{ 485, 0, 1, 23, 5 },
		{ 486, 0, 1, 23, 5 },
		{ 487, 0, 1, 23, 5 },
		{ 488, 0, 1, 23, 5 },
	},
	{ 0 },
	11,
	{ 0 },
	{
		{ 465, 0, 1, 23, 5 },
		{ 466, 0, 1, 23, 1 },
		{ 467, 0, 1, 23, 1 },
		{ 468, 1, 0, 22, 5 },
		{ 469, 0, 1, 23, 5 },
		{ 470, 0, 1, 23, 5 },
		{ 471, 0, 1, 23, 5 },
		{ 472, 0, 1, 23, 5 },
		{ 473, 0, 1, 23, 5 },
		{ 474, 0, 1, 23, 5 },
		{ 475, 0, 1, 23, 5 },
		{ 476, 1, 1, 32, 5 },
	},
	12,
	{
		{ 490, 0, 1, 23, 5 },
		{ 491, 0, 1, 23 },
		{ 492, 0, 1, 23 },
		{ 493, 0, 1, 23, 5 },
		{ 494, 0, 1, 23, 5 },
		{ 495, 0, 1, 23, 5 },
		{ 496, 0, 1, 23, 5 },
		{ 497, 0, 1, 23, 5 },
		{ 498, 0, 1, 23, 5 },
	},
	{ 0 },
	9,
	{ 0 },
	{
		{ 501, 0, 1, 23, 5 },
		{ 502, 0, 1, 23, 2 },
		{ 503, 0, 1, 23, 2 },
		{ 504, 0, 1, 23, 5 },
		{ 505, 0, 1, 23, 5 },
		{ 506, 0, 1, 23, 5 },
		{ 508, 0, 1, 23, 5 },
		{ 509, 0, 1, 23, 5 },
		{ 510, 0, 1, 23, 5 },
		{ 511, 0, 1, 23, 5 },
		{ 512, 0, 1, 23, 5 },
	},
	{ 0 },
	11,
	{ 0 },
	{
		{ 514, 0, 1, 23, 5 },
		{ 515, 0, 1, 23, 3 },
		{ 516, 0, 1, 23, 3 },
		{ 518, 0, 1, 23, 5 },
		{ 519, 0, 1, 23, 5 },
		{ 520, 0, 1, 23, 5 },
		{ 521, 1, 0, 22, 5 },
		{ 522, 0, 1, 23, 5 },
		{ 523, 0, 1, 23, 5 },
		{ 524, 0, 1, 23, 5 },
		{ 525, 0, 1, 23, 5 },
		{ 526, 0, 1, 23, 5 },
	},
	12,
	{ { 664, 0, 1, 23, 5 }, { 664, 0, 1, 23, 5 }, { 665, 0, 1, 23, 5 } },
	{ 0 },
	3,
	{ 0 },
	{ { 666, 0, 1, 23, 5 }, { 666, 0, 1, 23, 5 }, { 667, 0, 1, 23, 5 } },
	{ 0 },
	3,
	{ 0 },
	{
		{ 453, 0, 1, 23, 5 },
		{ 453, 0, 1, 23, 5 },
		{ 454, 0, 1, 23, 5 },
		{ 455, 0, 1, 23, 5 },
		{ 456, 0, 1, 23, 5 },
		{ 457, 0, 1, 23, 5 },
	},
	{ 0 },
	6,
	{ { 148, 0, (NPCENTRY *)((BYTE *)&sgtNpcEntryBlock + 1000) } },
};
typedef NPCENTRY T_sgatNpcEntries100fc080[12];
#define sgatNpcEntries100fc080 (*(T_sgatNpcEntries100fc080 *)((BYTE *)&sgtNpcEntryBlock + 0))
typedef DWORD T_sgnNpcEntries100fc134;
#define sgnNpcEntries100fc134 (*(T_sgnNpcEntries100fc134 *)((BYTE *)&sgtNpcEntryBlock + 180))
typedef NPCENTRY T_sgatNpcEntries100fc138[11];
#define sgatNpcEntries100fc138 (*(T_sgatNpcEntries100fc138 *)((BYTE *)&sgtNpcEntryBlock + 184))
typedef DWORD T_sgnNpcEntries100fc1e0;
#define sgnNpcEntries100fc1e0 (*(T_sgnNpcEntries100fc1e0 *)((BYTE *)&sgtNpcEntryBlock + 352))
typedef NPCENTRY T_sgatNpcEntries100fc1e8[9];
#define sgatNpcEntries100fc1e8 (*(T_sgatNpcEntries100fc1e8 *)((BYTE *)&sgtNpcEntryBlock + 360))
typedef DWORD T_sgnNpcEntries100fc270;
#define sgnNpcEntries100fc270 (*(T_sgnNpcEntries100fc270 *)((BYTE *)&sgtNpcEntryBlock + 496))
typedef NPCENTRY T_sgatNpcEntries100fc278[7];
#define sgatNpcEntries100fc278 (*(T_sgatNpcEntries100fc278 *)((BYTE *)&sgtNpcEntryBlock + 504))
typedef DWORD T_sgnNpcEntries100fc2e4;
#define sgnNpcEntries100fc2e4 (*(T_sgnNpcEntries100fc2e4 *)((BYTE *)&sgtNpcEntryBlock + 612))
typedef NPCENTRY T_sgatNpcEntries100fc2e8[7];
#define sgatNpcEntries100fc2e8 (*(T_sgatNpcEntries100fc2e8 *)((BYTE *)&sgtNpcEntryBlock + 616))
typedef DWORD T_sgnNpcEntries100fc354;
#define sgnNpcEntries100fc354 (*(T_sgnNpcEntries100fc354 *)((BYTE *)&sgtNpcEntryBlock + 724))
typedef NPCENTRY T_sgatNpcEntries100fc358[8];
#define sgatNpcEntries100fc358 (*(T_sgatNpcEntries100fc358 *)((BYTE *)&sgtNpcEntryBlock + 728))
typedef DWORD T_sgnNpcEntries100fc3d0;
#define sgnNpcEntries100fc3d0 (*(T_sgnNpcEntries100fc3d0 *)((BYTE *)&sgtNpcEntryBlock + 848))
typedef NPCENTRY T_sgatNpcEntries100fc3d8[9];
#define sgatNpcEntries100fc3d8 (*(T_sgatNpcEntries100fc3d8 *)((BYTE *)&sgtNpcEntryBlock + 856))
typedef DWORD T_sgnNpcEntries100fc460;
#define sgnNpcEntries100fc460 (*(T_sgnNpcEntries100fc460 *)((BYTE *)&sgtNpcEntryBlock + 992))
typedef DWORD T_sgnNpcEntries100fc52c;
#define sgnNpcEntries100fc52c (*(T_sgnNpcEntries100fc52c *)((BYTE *)&sgtNpcEntryBlock + 1196))
typedef NPCENTRY T_sgatNpcEntries100fc530[10];
#define sgatNpcEntries100fc530 (*(T_sgatNpcEntries100fc530 *)((BYTE *)&sgtNpcEntryBlock + 1200))
typedef DWORD T_sgnNpcEntries100fc5c8;
#define sgnNpcEntries100fc5c8 (*(T_sgnNpcEntries100fc5c8 *)((BYTE *)&sgtNpcEntryBlock + 1352))
typedef NPCENTRY T_sgatNpcEntries100fc5d0[12];
#define sgatNpcEntries100fc5d0 (*(T_sgatNpcEntries100fc5d0 *)((BYTE *)&sgtNpcEntryBlock + 1360))
typedef DWORD T_sgnNpcEntries100fc684;
#define sgnNpcEntries100fc684 (*(T_sgnNpcEntries100fc684 *)((BYTE *)&sgtNpcEntryBlock + 1540))
typedef NPCENTRY T_sgatNpcEntries100fc688[14];
#define sgatNpcEntries100fc688 (*(T_sgatNpcEntries100fc688 *)((BYTE *)&sgtNpcEntryBlock + 1544))
typedef DWORD T_sgnNpcEntries100fc75c;
#define sgnNpcEntries100fc75c (*(T_sgnNpcEntries100fc75c *)((BYTE *)&sgtNpcEntryBlock + 1756))
typedef NPCENTRY T_sgatNpcEntries100fc760[12];
#define sgatNpcEntries100fc760 (*(T_sgatNpcEntries100fc760 *)((BYTE *)&sgtNpcEntryBlock + 1760))
typedef DWORD T_sgnNpcEntries100fc814;
#define sgnNpcEntries100fc814 (*(T_sgnNpcEntries100fc814 *)((BYTE *)&sgtNpcEntryBlock + 1940))
typedef NPCENTRY T_sgatNpcEntries100fc818[11];
#define sgatNpcEntries100fc818 (*(T_sgatNpcEntries100fc818 *)((BYTE *)&sgtNpcEntryBlock + 1944))
typedef DWORD T_sgnNpcEntries100fc8c0;
#define sgnNpcEntries100fc8c0 (*(T_sgnNpcEntries100fc8c0 *)((BYTE *)&sgtNpcEntryBlock + 2112))
typedef NPCENTRY T_sgatNpcEntries100fc8c8[10];
#define sgatNpcEntries100fc8c8 (*(T_sgatNpcEntries100fc8c8 *)((BYTE *)&sgtNpcEntryBlock + 2120))
typedef DWORD T_sgnNpcEntries100fc960;
#define sgnNpcEntries100fc960 (*(T_sgnNpcEntries100fc960 *)((BYTE *)&sgtNpcEntryBlock + 2272))
typedef NPCENTRY T_sgatNpcEntries100fc968[12];
#define sgatNpcEntries100fc968 (*(T_sgatNpcEntries100fc968 *)((BYTE *)&sgtNpcEntryBlock + 2280))
typedef DWORD T_sgnNpcEntries100fca1c;
#define sgnNpcEntries100fca1c (*(T_sgnNpcEntries100fca1c *)((BYTE *)&sgtNpcEntryBlock + 2460))
typedef NPCENTRY T_sgatNpcEntries100fca20[11];
#define sgatNpcEntries100fca20 (*(T_sgatNpcEntries100fca20 *)((BYTE *)&sgtNpcEntryBlock + 2464))
typedef DWORD T_sgnNpcEntries100fcac8;
#define sgnNpcEntries100fcac8 (*(T_sgnNpcEntries100fcac8 *)((BYTE *)&sgtNpcEntryBlock + 2632))
typedef NPCENTRY T_sgatNpcEntries100fcad0[12];
#define sgatNpcEntries100fcad0 (*(T_sgatNpcEntries100fcad0 *)((BYTE *)&sgtNpcEntryBlock + 2640))
typedef DWORD T_sgnNpcEntries100fcb84;
#define sgnNpcEntries100fcb84 (*(T_sgnNpcEntries100fcb84 *)((BYTE *)&sgtNpcEntryBlock + 2820))
typedef NPCENTRY T_sgatNpcEntries100fcb88[7];
#define sgatNpcEntries100fcb88 (*(T_sgatNpcEntries100fcb88 *)((BYTE *)&sgtNpcEntryBlock + 2824))
typedef DWORD T_sgnNpcEntries100fcbf4;
#define sgnNpcEntries100fcbf4 (*(T_sgnNpcEntries100fcbf4 *)((BYTE *)&sgtNpcEntryBlock + 2932))
typedef NPCENTRY T_sgatNpcEntries100fcbf8[11];
#define sgatNpcEntries100fcbf8 (*(T_sgatNpcEntries100fcbf8 *)((BYTE *)&sgtNpcEntryBlock + 2936))
typedef DWORD T_sgnNpcEntries100fcca0;
#define sgnNpcEntries100fcca0 (*(T_sgnNpcEntries100fcca0 *)((BYTE *)&sgtNpcEntryBlock + 3104))
typedef NPCENTRY T_sgatNpcEntries100fcca8[12];
#define sgatNpcEntries100fcca8 (*(T_sgatNpcEntries100fcca8 *)((BYTE *)&sgtNpcEntryBlock + 3112))
typedef DWORD T_sgnNpcEntries100fcd5c;
#define sgnNpcEntries100fcd5c (*(T_sgnNpcEntries100fcd5c *)((BYTE *)&sgtNpcEntryBlock + 3292))
typedef NPCENTRY T_sgatNpcEntries100fcd60[9];
#define sgatNpcEntries100fcd60 (*(T_sgatNpcEntries100fcd60 *)((BYTE *)&sgtNpcEntryBlock + 3296))
typedef DWORD T_sgnNpcEntries100fcde8;
#define sgnNpcEntries100fcde8 (*(T_sgnNpcEntries100fcde8 *)((BYTE *)&sgtNpcEntryBlock + 3432))
typedef NPCENTRY T_sgatNpcEntries100fcdf0[11];
#define sgatNpcEntries100fcdf0 (*(T_sgatNpcEntries100fcdf0 *)((BYTE *)&sgtNpcEntryBlock + 3440))
typedef DWORD T_sgnNpcEntries100fce98;
#define sgnNpcEntries100fce98 (*(T_sgnNpcEntries100fce98 *)((BYTE *)&sgtNpcEntryBlock + 3608))
typedef NPCENTRY T_sgatNpcEntries100fcea0[12];
#define sgatNpcEntries100fcea0 (*(T_sgatNpcEntries100fcea0 *)((BYTE *)&sgtNpcEntryBlock + 3616))
typedef DWORD T_sgnNpcEntries100fcf64;
#define sgnNpcEntries100fcf64 (*(T_sgnNpcEntries100fcf64 *)((BYTE *)&sgtNpcEntryBlock + 3796))
typedef NPCENTRY T_sgatNpcEntries100fcf68[3];
#define sgatNpcEntries100fcf68 (*(T_sgatNpcEntries100fcf68 *)((BYTE *)&sgtNpcEntryBlock + 3800))
typedef DWORD T_sgnNpcEntries100fcf98;
#define sgnNpcEntries100fcf98 (*(T_sgnNpcEntries100fcf98 *)((BYTE *)&sgtNpcEntryBlock + 3848))
typedef NPCENTRY T_sgatNpcEntries100fcfa0[3];
#define sgatNpcEntries100fcfa0 (*(T_sgatNpcEntries100fcfa0 *)((BYTE *)&sgtNpcEntryBlock + 3856))
typedef DWORD T_sgnNpcEntries100fcfd0;
#define sgnNpcEntries100fcfd0 (*(T_sgnNpcEntries100fcfd0 *)((BYTE *)&sgtNpcEntryBlock + 3904))
typedef NPCENTRY T_sgatNpcEntries100fcfd8[6];
#define sgatNpcEntries100fcfd8 (*(T_sgatNpcEntries100fcfd8 *)((BYTE *)&sgtNpcEntryBlock + 3912))
typedef DWORD T_sgnNpcEntries100fd034;
#define sgnNpcEntries100fd034 (*(T_sgnNpcEntries100fd034 *)((BYTE *)&sgtNpcEntryBlock + 4004))
typedef NPCRECORD T_sgatNpcRecords[35];
#define sgatNpcRecords (*(T_sgatNpcRecords *)((BYTE *)&sgtNpcEntryBlock + 4008))
static int sgnNpcRecords = 35;
#define sgdwNpcMenu1013de08 sgdwNpcMenu1013de08_hwq
static DWORD sgdwNpcMenu1013de08;
struct NPCMENUBLOCK
{
	NPCMENUTRADE NpcMenuTrade;
	BYTE field_65[3];
	UISTATE UIState;
	DWORD dwNpcMenu1013dfc8;
};
typedef NPCMENUTRADE T_sgNpcMenuTrade;
#define sgNpcMenuTrade (*(T_sgNpcMenuTrade *)((BYTE *)&sgtNpcMenuBlock + 0))
typedef UISTATE T_sgUIState;
#define sgUIState (*(T_sgUIState *)((BYTE *)&sgtNpcMenuBlock + 104))
typedef DWORD T_sgdwNpcMenu1013dfc8;
#define sgdwNpcMenu1013dfc8 (*(T_sgdwNpcMenu1013dfc8 *)((BYTE *)&sgtNpcMenuBlock + 440))
HCELFILE sghNpcMenu1013dfcc = { 0 };
static DWORD sgdwNpcMenu1013dfd0 = 0;
static WORD sgwNpcMenu1013dfd4 = 0;
static BYTE sgbNpcMenu1013dfd6 = 0;

static void __fastcall UINPCMenuInitRecords(void);
UNIT *__fastcall UINPCMenuGetActive(void);
WORD __fastcall UINPCMenuFindFollowUpText(WORD wString);
static BOOL __fastcall UINPCMenuOnTalk(void);
static void __fastcall UINPCMenuCreateTalkMenu(DWORD dwUnused1, DWORD dwString, int nRecord);
static BOOL __fastcall UINPCMenuOnTalkMenuCancel(void);
static BOOL __fastcall UINPCMenuOnTalkMenuOutside(void);
static BOOL __fastcall UINPCMenuOnGossip(void);
static void __fastcall UINPCMenuSetActive(UNIT *ptUnit);
static void __fastcall UINPCMenuRollEntry(NPCRECORD *ptRecord);
static BOOL __fastcall UINPCMenuOnTalkTextDone(DWORD dwContext, BOOL fByInput, DWORD dwButtonDown);
static BOOL __fastcall UINPCMenuOnIntroduction(void);
static BOOL __fastcall UINPCMenuOnTalkTextLine(void);
static BOOL __fastcall UINPCMenuOnAboutMerchants(void);
static BOOL __fastcall UINPCMenuOnHoradricCube(void);
static BOOL __fastcall UINPCMenuOnHire(void);
static BOOL __fastcall UINPCMenuOnHireListCancel(void);
static BOOL __fastcall UINPCMenuOnHireListSelect(void);
static void __fastcall UINPCMenuSendHireRequest(void);
static BOOL __fastcall UINPCMenuOnWaitingCancel(void);
static BOOL __fastcall UINPCMenuOnTrade(void);
static BOOL __fastcall UINPCMenuOnGamble(void);
static BOOL __fastcall UINPCMenuOnIdentify(void);
static void __fastcall UINPCMenuDestroyDialogs(void);
static BOOL __fastcall UINPCMenuAddHireLine(void);
static BOOL __fastcall UINPCMenuAddGoEastLine(void);
static BOOL __fastcall UINPCMenuAddSailEastLine(void);
static BOOL __fastcall UINPCMenuAddImbueLine(void);
static BOOL __fastcall UINPCMenuOnImbue(void);
static void __fastcall UINPCMenuCreateMainMenu(void);
static BOOL __fastcall UINPCMenuOnMainMenuCancel(void);
static BOOL __fastcall UINPCMenuOnMainMenuOutside(void);
static BOOL __fastcall UINPCMenuOnResultsContinue(void);
static BOOL __fastcall UINPCMenuOnGoEast(void);
static BOOL __fastcall UINPCMenuOnSailEast(void);
static BOOL __fastcall UINPCMenuOnSailWest(void);
static BOOL __fastcall UINPCMenuOnGoWest(void);
__inline void __fastcall UINPCMenuClearRowsAndItems(UNIT *ptUnit);
void __fastcall UINPCMenuRemoveNpcOverlay(UNIT *ptUnit);
static BYTE __fastcall UINPCMenuTestClassSkipsMenu(DWORD dwClass);
static BOOL __fastcall UINPCMenuOnFirstTextDone(DWORD dwContext, BOOL fByInput, DWORD dwButtonDown);
static BYTE __fastcall UINPCMenuTestTextNotShown(WORD wString);
static int __fastcall UINPCMenuFindRecordIndex(void);
static void __fastcall UINPCMenuCutToOneLine(int nMenu);
static void __fastcall UINPCMenuCutToTwoLines(int nMenu);
static void __fastcall UINPCMenuAddIdentifyLine(int nMenu);
static void __fastcall UINPCMenuCreateInterrupt(void);
static BOOL __fastcall UINPCMenuOnInterruptCancel(void);
static BOOL __fastcall UINPCMenuOnInterruptOutside(void);
static BOOL __fastcall UINPCMenuOnNews(void);
static void __fastcall UINPCMenuOpenForUnit(UNIT *ptUnit, DWORD dwAfterText);
static BOOL __fastcall UINPCMenuAddClassLines(DWORD dwClass, DWORD dwRecord, const NPCMENULINE *ptLines, int nLines);
static void __fastcall UINPCMenuCancelTalk(void);
static void __fastcall UINPCMenuSendTransaction(BOOL fArg);
static void __fastcall UINPCMenuOnHireResult(void);
static void __fastcall UINPCMenuCreateConfirm(void);
static BOOL __fastcall UINPCMenuOnConfirmYes(void);
static BOOL __fastcall UINPCMenuOnConfirmNo(void);
void __fastcall UINPCMenuMarkUnitOfClassMode(UNIT *ptUnit);

static NPCMENU sgatNpcMenus[37] =
{
	{
		148,
		3,
		{ 3381, 3396, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL },
		1,
	},
	{ 176, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{ 146, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 0 },
	{
		154,
		3,
		{ 3381, 3334, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL },
		1,
	},
	{
		177,
		3,
		{ 3381, 3396, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL },
		1,
	},
	{
		199,
		4,
		{ 3381, 3396, 3398, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, UINPCMenuOnGamble, NULL, NULL },
		1,
	},
	{ 200, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{
		147,
		4,
		{ 3381, 3396, 3398, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, UINPCMenuOnGamble, NULL, NULL },
		1,
	},
	{
		198,
		3,
		{ 3381, 3397, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnHire, NULL, NULL, NULL },
		1,
	},
	{ 201, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{
		202,
		3,
		{ 3381, 3396, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL },
		1,
	},
	{ 150, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{
		178,
		3,
		{ 3381, 3334, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL },
		1,
	},
	{ 155, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{
		175,
		3,
		{ 3381, 3383, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnGoWest, NULL, NULL, NULL },
		1,
	},
	{ 210, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{
		244,
		3,
		{ 3381, 4020, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnIdentify, NULL, NULL, NULL },
		1,
	},
	{
		265,
		3,
		{ 3381, 4020, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnIdentify, NULL, NULL, NULL },
		1,
	},
	{
		245,
		3,
		{ 3381, 4020, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnIdentify, NULL, NULL, NULL },
		1,
	},
	{
		246,
		3,
		{ 3381, 4020, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnIdentify, NULL, NULL, NULL },
		1,
	},
	{ 251, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 0 },
	{ 367, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 0 },
	{ 257, 2, { 3334, 0, 0, 0, 0 }, { UINPCMenuOnTrade, NULL, NULL, NULL, NULL }, 1 },
	{
		405,
		3,
		{ 3396, 3398, 0, 0, 0 },
		{ UINPCMenuOnTrade, UINPCMenuOnGamble, NULL, NULL, NULL },
		1,
	},
	{
		252,
		4,
		{ 3381, 3397, 3396, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnHire, UINPCMenuOnTrade, NULL, NULL },
		1,
	},
	{
		253,
		3,
		{ 3381, 3334, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL },
		1,
	},
	{
		254,
		4,
		{ 3381, 3396, 3398, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, UINPCMenuOnGamble, NULL, NULL },
		1,
	},
	{
		255,
		3,
		{ 3381, 3396, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL },
		1,
	},
	{ 406, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{ 257, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{
		264,
		3,
		{ 3381, 3385, 0, 0, 0 },
		{ UINPCMenuOnTalk, UINPCMenuOnSailWest, NULL, NULL, NULL },
		1,
	},
	{ 297, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{ 266, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{ 331, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{ 408, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{ 378, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
	{ 377, 2, { 3381, 0, 0, 0, 0 }, { UINPCMenuOnTalk, NULL, NULL, NULL, NULL }, 1 },
};
static int sgnNpcMenus = 37;
static NPCTEXTSWAP sgatNpcTextSwaps[2] =
{
	{ 265, 123, 126 }, { 265, 125, 126 },
};
static int sgnNpcTextSwaps = 2;

static BOOL __fastcall UINPCMenuOnResultsContinue(void);

struct NPCRECORDSINIT
{
	NPCRECORDSINIT() { UINPCMenuInitRecords(); }
};
static NPCRECORDSINIT sgNpcRecordsInit;

static void __fastcall UINPCMenuInitRecords(void)
{
	sgatNpcRecords[0].dwEntries = sgnNpcEntries100fc52c;
	sgatNpcRecords[0].dwEntry = 0;
	sgatNpcRecords[0].bEntrySaid = 0;
	sgatNpcRecords[0].field_12 = 0;
	sgatNpcRecords[0].field_13 = 0;
	sgatNpcRecords[0].bNoIntroduction = 0;
	sgatNpcRecords[0].bGreetingDue = 1;
	sgatNpcRecords[1].dwClass = MONSTER_CHARSI;
	sgatNpcRecords[1].field_04 = 0;
	sgatNpcRecords[1].ptEntries = sgatNpcEntries100fc3d8;
	sgatNpcRecords[1].dwEntries = sgnNpcEntries100fc460;
	sgatNpcRecords[1].dwEntry = 0;
	sgatNpcRecords[1].bEntrySaid = 0;
	sgatNpcRecords[1].field_12 = 0;
	sgatNpcRecords[1].field_13 = 0;
	sgatNpcRecords[1].bNoIntroduction = 0;
	sgatNpcRecords[1].bGreetingDue = 1;
	sgatNpcRecords[2].dwClass = MONSTER_DECKARDCAIN;
	sgatNpcRecords[2].field_04 = 0;
	sgatNpcRecords[2].ptEntries = sgatNpcEntries100fc278;
	sgatNpcRecords[2].dwEntries = sgnNpcEntries100fc2e4;
	sgatNpcRecords[2].dwEntry = 0;
	sgatNpcRecords[2].bEntrySaid = 0;
	sgatNpcRecords[2].field_12 = 0;
	sgatNpcRecords[2].field_13 = 0;
	sgatNpcRecords[2].bNoIntroduction = 1;
	sgatNpcRecords[2].bGreetingDue = 1;
	sgatNpcRecords[3].dwClass = MONSTER_GHEED;
	sgatNpcRecords[3].field_04 = 0;
	sgatNpcRecords[3].ptEntries = sgatNpcEntries100fc1e8;
	sgatNpcRecords[3].dwEntries = sgnNpcEntries100fc270;
	sgatNpcRecords[3].dwEntry = 0;
	sgatNpcRecords[3].bEntrySaid = 0;
	sgatNpcRecords[3].field_12 = 0;
	sgatNpcRecords[3].field_13 = 0;
	sgatNpcRecords[3].bNoIntroduction = 0;
	sgatNpcRecords[3].bGreetingDue = 1;
	sgatNpcRecords[4].dwClass = MONSTER_KASHYA;
	sgatNpcRecords[4].field_04 = 0;
	sgatNpcRecords[4].ptEntries = sgatNpcEntries100fc080;
	sgatNpcRecords[4].dwEntries = sgnNpcEntries100fc134;
	sgatNpcRecords[4].dwEntry = 0;
	sgatNpcRecords[4].bEntrySaid = 0;
	sgatNpcRecords[4].field_12 = 0;
	sgatNpcRecords[4].field_13 = 0;
	sgatNpcRecords[4].bNoIntroduction = 0;
	sgatNpcRecords[4].bGreetingDue = 1;
	sgatNpcRecords[5].dwClass = MONSTER_WARRIV;
	sgatNpcRecords[5].field_04 = 0;
	sgatNpcRecords[5].ptEntries = sgatNpcEntries100fc138;
	sgatNpcRecords[5].dwEntries = sgnNpcEntries100fc1e0;
	sgatNpcRecords[5].dwEntry = 0;
	sgatNpcRecords[5].bEntrySaid = 0;
	sgatNpcRecords[5].field_12 = 0;
	sgatNpcRecords[5].field_13 = 1;
	sgatNpcRecords[5].bNoIntroduction = 0;
	sgatNpcRecords[5].bGreetingDue = 1;
	sgatNpcRecords[6].dwClass = MONSTER_KAELAN;
	sgatNpcRecords[6].field_04 = 0;
	sgatNpcRecords[6].ptEntries = sgatNpcEntries100fc138;
	sgatNpcRecords[6].dwEntries = 0;
	sgatNpcRecords[6].dwEntry = 0;
	sgatNpcRecords[6].bEntrySaid = 0;
	sgatNpcRecords[6].field_12 = 0;
	sgatNpcRecords[6].field_13 = 0;
	sgatNpcRecords[6].bNoIntroduction = 0;
	sgatNpcRecords[6].bGreetingDue = 1;
	sgatNpcRecords[7].dwClass = MONSTER_NAVI;
	sgatNpcRecords[7].field_04 = 0;
	sgatNpcRecords[7].ptEntries = sgatNpcEntries100fc138;
	sgatNpcRecords[7].dwEntries = 0;
	sgatNpcRecords[7].dwEntry = 0;
	sgatNpcRecords[7].bEntrySaid = 0;
	sgatNpcRecords[7].field_12 = 0;
	sgatNpcRecords[7].field_13 = 0;
	sgatNpcRecords[7].bNoIntroduction = 0;
	sgatNpcRecords[7].bGreetingDue = 1;
	sgatNpcRecords[8].dwClass = MONSTER_MALACHAI;
	sgatNpcRecords[8].field_04 = 3;
	sgatNpcRecords[8].ptEntries = sgatNpcEntries100fc138;
	sgatNpcRecords[8].dwEntries = 0;
	sgatNpcRecords[8].dwEntry = 0;
	sgatNpcRecords[8].bEntrySaid = 0;
	sgatNpcRecords[8].field_12 = 0;
	sgatNpcRecords[8].field_13 = 0;
	sgatNpcRecords[8].bNoIntroduction = 0;
	sgatNpcRecords[8].bGreetingDue = 1;
	sgatNpcRecords[9].dwClass = MONSTER_WARRIV_175;
	sgatNpcRecords[9].field_04 = 1;
	sgatNpcRecords[9].ptEntries = sgatNpcEntries100fcb88;
	sgatNpcRecords[9].dwEntries = sgnNpcEntries100fcbf4;
	sgatNpcRecords[9].dwEntry = 0;
	sgatNpcRecords[9].bEntrySaid = 0;
	sgatNpcRecords[9].field_12 = 0;
	sgatNpcRecords[9].field_13 = 0;
	sgatNpcRecords[9].bNoIntroduction = 1;
	sgatNpcRecords[9].bGreetingDue = 1;
	sgatNpcRecords[10].dwClass = MONSTER_ATMA;
	sgatNpcRecords[10].field_04 = 1;
	sgatNpcRecords[10].ptEntries = sgatNpcEntries100fc530;
	sgatNpcRecords[10].dwEntries = sgnNpcEntries100fc5c8;
	sgatNpcRecords[10].dwEntry = 0;
	sgatNpcRecords[10].bEntrySaid = 0;
	sgatNpcRecords[10].field_12 = 0;
	sgatNpcRecords[10].field_13 = 0;
	sgatNpcRecords[10].bNoIntroduction = 1;
	sgatNpcRecords[10].bGreetingDue = 1;
	sgatNpcRecords[11].dwClass = MONSTER_DROGNAN;
	sgatNpcRecords[11].field_04 = 1;
	sgatNpcRecords[11].ptEntries = sgatNpcEntries100fc5d0;
	sgatNpcRecords[11].dwEntries = sgnNpcEntries100fc684;
	sgatNpcRecords[11].dwEntry = 0;
	sgatNpcRecords[11].bEntrySaid = 0;
	sgatNpcRecords[11].field_12 = 0;
	sgatNpcRecords[11].field_13 = 0;
	sgatNpcRecords[11].bNoIntroduction = 0;
	sgatNpcRecords[11].bGreetingDue = 1;
	sgatNpcRecords[12].dwClass = MONSTER_ELZIX;
	sgatNpcRecords[12].field_04 = 1;
	sgatNpcRecords[12].ptEntries = sgatNpcEntries100fc760;
	sgatNpcRecords[12].dwEntries = sgnNpcEntries100fc814;
	sgatNpcRecords[12].dwEntry = 0;
	sgatNpcRecords[12].bEntrySaid = 0;
	sgatNpcRecords[12].field_12 = 0;
	sgatNpcRecords[12].field_13 = 0;
	sgatNpcRecords[12].bNoIntroduction = 0;
	sgatNpcRecords[12].bGreetingDue = 1;
	sgatNpcRecords[13].dwClass = MONSTER_GEGLASH;
	sgatNpcRecords[13].field_04 = 1;
	sgatNpcRecords[13].ptEntries = sgatNpcEntries100fc818;
	sgatNpcRecords[13].dwEntries = sgnNpcEntries100fc8c0;
	sgatNpcRecords[13].dwEntry = 0;
	sgatNpcRecords[13].bEntrySaid = 0;
	sgatNpcRecords[13].field_12 = 0;
	sgatNpcRecords[13].field_13 = 0;
	sgatNpcRecords[13].bNoIntroduction = 0;
	sgatNpcRecords[13].bGreetingDue = 1;
	sgatNpcRecords[14].dwClass = MONSTER_GREIZ;
	sgatNpcRecords[14].field_04 = 1;
	sgatNpcRecords[14].ptEntries = sgatNpcEntries100fc688;
	sgatNpcRecords[14].dwEntries = sgnNpcEntries100fc75c;
	sgatNpcRecords[14].dwEntry = 0;
	sgatNpcRecords[14].bEntrySaid = 0;
	sgatNpcRecords[14].field_12 = 0;
	sgatNpcRecords[14].field_13 = 0;
	sgatNpcRecords[14].bNoIntroduction = 0;
	sgatNpcRecords[14].bGreetingDue = 1;
	sgatNpcRecords[15].dwClass = MONSTER_JERHYN;
	sgatNpcRecords[15].field_04 = 1;
	sgatNpcRecords[15].ptEntries = sgatNpcEntries100fc8c8;
	sgatNpcRecords[15].dwEntries = sgnNpcEntries100fc960;
	sgatNpcRecords[15].dwEntry = 0;
	sgatNpcRecords[15].bEntrySaid = 0;
	sgatNpcRecords[15].field_12 = 0;
	sgatNpcRecords[15].field_13 = 0;
	sgatNpcRecords[15].bNoIntroduction = 0;
	sgatNpcRecords[15].bGreetingDue = 1;
	sgatNpcRecords[16].dwClass = MONSTER_LYSANDER;
	sgatNpcRecords[16].field_04 = 1;
	sgatNpcRecords[16].ptEntries = sgatNpcEntries100fc968;
	sgatNpcRecords[16].dwEntries = sgnNpcEntries100fca1c;
	sgatNpcRecords[16].dwEntry = 0;
	sgatNpcRecords[16].bEntrySaid = 0;
	sgatNpcRecords[16].field_12 = 0;
	sgatNpcRecords[16].field_13 = 0;
	sgatNpcRecords[16].bNoIntroduction = 0;
	sgatNpcRecords[16].bGreetingDue = 1;
	sgatNpcRecords[17].dwClass = MONSTER_FARA;
	sgatNpcRecords[17].field_04 = 1;
	sgatNpcRecords[17].ptEntries = sgatNpcEntries100fca20;
	sgatNpcRecords[17].dwEntries = sgnNpcEntries100fcac8;
	sgatNpcRecords[17].dwEntry = 0;
	sgatNpcRecords[17].bEntrySaid = 0;
	sgatNpcRecords[17].field_12 = 0;
	sgatNpcRecords[17].field_13 = 0;
	sgatNpcRecords[17].bNoIntroduction = 0;
	sgatNpcRecords[17].bGreetingDue = 1;
	sgatNpcRecords[18].dwClass = MONSTER_MESHIF;
	sgatNpcRecords[18].field_04 = 1;
	sgatNpcRecords[18].ptEntries = sgatNpcEntries100fcad0;
	sgatNpcRecords[18].dwEntries = sgnNpcEntries100fcb84;
	sgatNpcRecords[18].dwEntry = 0;
	sgatNpcRecords[18].bEntrySaid = 0;
	sgatNpcRecords[18].field_12 = 0;
	sgatNpcRecords[18].field_13 = 1;
	sgatNpcRecords[18].bNoIntroduction = 0;
	sgatNpcRecords[18].bGreetingDue = 1;
	sgatNpcRecords[19].dwClass = MONSTER_DECKARDCAIN_265;
	sgatNpcRecords[19].field_04 = 0;
	sgatNpcRecords[19].ptEntries = sgatNpcEntries100fc278;
	sgatNpcRecords[19].dwEntries = sgnNpcEntries100fc2e4;
	sgatNpcRecords[19].dwEntry = 0;
	sgatNpcRecords[19].bEntrySaid = 0;
	sgatNpcRecords[19].field_12 = 0;
	sgatNpcRecords[19].field_13 = 0;
	sgatNpcRecords[19].bNoIntroduction = 1;
	sgatNpcRecords[19].bGreetingDue = 1;
	sgatNpcRecords[20].dwClass = MONSTER_DECKARDCAIN_244;
	sgatNpcRecords[20].field_04 = 1;
	sgatNpcRecords[20].ptEntries = sgatNpcEntries100fc2e8;
	sgatNpcRecords[20].dwEntries = sgnNpcEntries100fc354;
	sgatNpcRecords[20].dwEntry = 0;
	sgatNpcRecords[20].bEntrySaid = 0;
	sgatNpcRecords[20].field_12 = 0;
	sgatNpcRecords[20].field_13 = 0;
	sgatNpcRecords[20].bNoIntroduction = 1;
	sgatNpcRecords[20].bGreetingDue = 1;
	sgatNpcRecords[21].dwClass = MONSTER_DECKARDCAIN_245;
	sgatNpcRecords[21].field_04 = 2;
	sgatNpcRecords[21].ptEntries = sgatNpcEntries100fc358;
	sgatNpcRecords[21].dwEntries = sgnNpcEntries100fc3d0;
	sgatNpcRecords[21].dwEntry = 0;
	sgatNpcRecords[21].bEntrySaid = 0;
	sgatNpcRecords[21].field_12 = 0;
	sgatNpcRecords[21].field_13 = 0;
	sgatNpcRecords[21].bNoIntroduction = 0;
	sgatNpcRecords[21].bGreetingDue = 1;
	sgatNpcRecords[22].dwClass = MONSTER_DECKARDCAIN_246;
	sgatNpcRecords[22].field_04 = 3;
	sgatNpcRecords[22].ptEntries = sgatNpcEntries100fcfa0;
	sgatNpcRecords[22].dwEntries = sgnNpcEntries100fcfd0;
	sgatNpcRecords[22].dwEntry = 0;
	sgatNpcRecords[22].bEntrySaid = 0;
	sgatNpcRecords[22].field_12 = 0;
	sgatNpcRecords[22].field_13 = 0;
	sgatNpcRecords[22].bNoIntroduction = 0;
	sgatNpcRecords[22].bGreetingDue = 1;
	sgatNpcRecords[23].dwClass = MONSTER_TYRAEL;
	sgatNpcRecords[23].field_04 = 1;
	sgatNpcRecords[23].ptEntries = sgatNpcEntries100fcf68;
	sgatNpcRecords[23].dwEntries = sgnNpcEntries100fcf98;
	sgatNpcRecords[23].dwEntry = 0;
	sgatNpcRecords[23].bEntrySaid = 0;
	sgatNpcRecords[23].field_12 = 0;
	sgatNpcRecords[23].field_13 = 0;
	sgatNpcRecords[23].bNoIntroduction = 0;
	sgatNpcRecords[23].bGreetingDue = 1;
	sgatNpcRecords[24].dwClass = MONSTER_ASHEARA;
	sgatNpcRecords[24].field_04 = 2;
	sgatNpcRecords[24].ptEntries = sgatNpcEntries100fcd60;
	sgatNpcRecords[24].dwEntries = sgnNpcEntries100fcde8;
	sgatNpcRecords[24].dwEntry = 0;
	sgatNpcRecords[24].bEntrySaid = 0;
	sgatNpcRecords[24].field_12 = 0;
	sgatNpcRecords[24].field_13 = 0;
	sgatNpcRecords[24].bNoIntroduction = 0;
	sgatNpcRecords[24].bGreetingDue = 1;
	sgatNpcRecords[25].dwClass = MONSTER_HRATLI;
	sgatNpcRecords[25].field_04 = 2;
	sgatNpcRecords[25].ptEntries = sgatNpcEntries100fcca8;
	sgatNpcRecords[25].dwEntries = sgnNpcEntries100fcd5c;
	sgatNpcRecords[25].dwEntry = 0;
	sgatNpcRecords[25].bEntrySaid = 0;
	sgatNpcRecords[25].field_12 = 0;
	sgatNpcRecords[25].field_13 = 0;
	sgatNpcRecords[25].bNoIntroduction = 0;
	sgatNpcRecords[25].bGreetingDue = 1;
	sgatNpcRecords[26].dwClass = MONSTER_ALKOR;
	sgatNpcRecords[26].field_04 = 2;
	sgatNpcRecords[26].ptEntries = sgatNpcEntries100fcdf0;
	sgatNpcRecords[26].dwEntries = sgnNpcEntries100fce98;
	sgatNpcRecords[26].dwEntry = 0;
	sgatNpcRecords[26].bEntrySaid = 0;
	sgatNpcRecords[26].field_12 = 0;
	sgatNpcRecords[26].field_13 = 0;
	sgatNpcRecords[26].bNoIntroduction = 0;
	sgatNpcRecords[26].bGreetingDue = 1;
	sgatNpcRecords[27].dwClass = MONSTER_ORMUS;
	sgatNpcRecords[27].field_04 = 2;
	sgatNpcRecords[27].ptEntries = sgatNpcEntries100fcea0;
	sgatNpcRecords[27].dwEntries = sgnNpcEntries100fcf64;
	sgatNpcRecords[27].dwEntry = 0;
	sgatNpcRecords[27].bEntrySaid = 0;
	sgatNpcRecords[27].field_12 = 0;
	sgatNpcRecords[27].field_13 = 0;
	sgatNpcRecords[27].bNoIntroduction = 0;
	sgatNpcRecords[27].bGreetingDue = 1;
	sgatNpcRecords[28].dwClass = MONSTER_IZUALS_GHOST;
	sgatNpcRecords[28].field_04 = 2;
	sgatNpcRecords[28].ptEntries = sgatNpcEntries100fca20;
	sgatNpcRecords[28].dwEntries = sgnNpcEntries100fcac8;
	sgatNpcRecords[28].dwEntry = 0;
	sgatNpcRecords[28].bEntrySaid = 0;
	sgatNpcRecords[28].field_12 = 0;
	sgatNpcRecords[28].field_13 = 0;
	sgatNpcRecords[28].bNoIntroduction = 0;
	sgatNpcRecords[28].bGreetingDue = 1;
	sgatNpcRecords[29].dwClass = MONSTER_HALBU;
	sgatNpcRecords[29].field_04 = 2;
	sgatNpcRecords[29].ptEntries = sgatNpcEntries100fca20;
	sgatNpcRecords[29].dwEntries = sgnNpcEntries100fcac8;
	sgatNpcRecords[29].dwEntry = 0;
	sgatNpcRecords[29].bEntrySaid = 0;
	sgatNpcRecords[29].field_12 = 0;
	sgatNpcRecords[29].field_13 = 0;
	sgatNpcRecords[29].bNoIntroduction = 0;
	sgatNpcRecords[29].bGreetingDue = 1;
	sgatNpcRecords[30].dwClass = MONSTER_MESHIF_264;
	sgatNpcRecords[30].field_04 = 2;
	sgatNpcRecords[30].ptEntries = sgatNpcEntries100fcbf8;
	sgatNpcRecords[30].dwEntries = sgnNpcEntries100fcca0;
	sgatNpcRecords[30].dwEntry = 0;
	sgatNpcRecords[30].bEntrySaid = 0;
	sgatNpcRecords[30].field_12 = 0;
	sgatNpcRecords[30].field_13 = 0;
	sgatNpcRecords[30].bNoIntroduction = 0;
	sgatNpcRecords[30].bGreetingDue = 1;
	sgatNpcRecords[31].dwClass = MONSTER_NATALYA;
	sgatNpcRecords[31].field_04 = 2;
	sgatNpcRecords[31].ptEntries = sgatNpcEntries100fcfd8;
	sgatNpcRecords[31].dwEntries = sgnNpcEntries100fd034;
	sgatNpcRecords[31].dwEntry = 0;
	sgatNpcRecords[31].bEntrySaid = 0;
	sgatNpcRecords[31].field_12 = 0;
	sgatNpcRecords[31].field_13 = 0;
	sgatNpcRecords[31].bNoIntroduction = 0;
	sgatNpcRecords[31].bGreetingDue = 1;
	sgatNpcRecords[32].dwClass = MONSTER_TYRAEL_367;
	sgatNpcRecords[32].field_04 = 3;
	sgatNpcRecords[32].ptEntries = sgatNpcEntries100fcf68;
	sgatNpcRecords[32].dwEntries = sgnNpcEntries100fcf98;
	sgatNpcRecords[32].dwEntry = 0;
	sgatNpcRecords[32].bEntrySaid = 0;
	sgatNpcRecords[32].field_12 = 0;
	sgatNpcRecords[32].field_13 = 0;
	sgatNpcRecords[32].bNoIntroduction = 0;
	sgatNpcRecords[32].bGreetingDue = 1;
	sgatNpcRecords[33].dwClass = MONSTER_JAMELLA;
	sgatNpcRecords[33].field_04 = 3;
	sgatNpcRecords[33].ptEntries = sgatNpcEntries100fcf68;
	sgatNpcRecords[33].dwEntries = sgnNpcEntries100fcf98;
	sgatNpcRecords[33].dwEntry = 0;
	sgatNpcRecords[33].bEntrySaid = 0;
	sgatNpcRecords[33].field_12 = 0;
	sgatNpcRecords[33].field_13 = 0;
	sgatNpcRecords[33].bNoIntroduction = 0;
	sgatNpcRecords[33].bGreetingDue = 1;
	sgatNpcRecords[34].dwClass = MONSTER_HALBU;
	sgatNpcRecords[34].field_04 = 3;
	sgatNpcRecords[34].ptEntries = sgatNpcEntries100fcf68;
	sgatNpcRecords[34].dwEntries = sgnNpcEntries100fcf98;
	sgatNpcRecords[34].dwEntry = 0;
	sgatNpcRecords[34].bEntrySaid = 0;
	sgatNpcRecords[34].field_12 = 0;
	sgatNpcRecords[34].field_13 = 0;
	sgatNpcRecords[34].bNoIntroduction = 0;
	sgatNpcRecords[34].bGreetingDue = 1;
}

static NPCMENUBLOCK sgtNpcMenuBlock;

static void UINPCMenuSetFirstTextDone(void)
{
	sgUIState.fText = 1;
	UITextSetDoneCallback(UINPCMenuOnFirstTextDone, 0);
}

static void UINPCMenuAddTextShown(WORD wText)
{
	if (sgUIState.wNumTextsShown < 9)
	{
		sgUIState.awTextsShown[sgUIState.wNumTextsShown] = wText;
		sgUIState.wNumTextsShown++;
	}
}

static void UINPCMenuSetTalkTextDone(void)
{
	sgUIState.fText = 1;
	UITextSetDoneCallback(UINPCMenuOnTalkTextDone, 0);
}

static void UINPCMenuClearTextDone(DWORD dwContext)
{
	sgUIState.fText = 0;
	UITextSetDoneCallback(NULL, dwContext);
}

static void UINPCMenuFreeTalkMenu(void)
{
	UIDialogDestroy(sgUIState.hDialogTalkMenu);
	sgUIState.hDialogTalkMenu = NULL;
}

static void UINPCMenuEndWaiting(void)
{
	sgUIState.CurrentState = 3;
	UIInvEndBuySellWaiting();
	UIInvLeaveNPCPages();
}

static void UINPCMenuFreeDialog(DIALOG **phDialog)
{
	if (*phDialog)
	{
		UIDialogDestroy(*phDialog);
		*phDialog = NULL;
	}
}

static void UINPCMenuStopSound(void)
{
	if (sgUIState.fSound)
	{
		if (sgUIState.dwSound)
		{
			SoundInstStopByHandle(sgUIState.dwSound);
			sgUIState.dwSound = 0;
		}
		sgUIState.fSound = FALSE;
	}
}

static void UINPCMenuSetTradeKind(DWORD dwKind)
{
	sgUIState.CurrentState = 3;
	sgUIState.dwTradeKind = dwKind;
}

static void UINPCMenuSendTradeRequest(DWORD dwKind)
{
	MsgSendCommandThreeDwords(56, dwKind, sgUIState.dwNpcId, 0);
}

static void UINPCMenuKeepTradePlayer(void)
{
	sgdwNpcMenu1013dfd0 = (DWORD)UnitGetPlayer();
	sgwNpcMenu1013dfd4 = 0;
}

UNIT * __fastcall UINPCMenuGetActive(void)
{
	if (sgUIState.fNpc)
		return UnitGetFromId(sgUIState.dwNpcId, UNIT_MONSTER);
	return NULL;
}

DWORD __fastcall UINPCMenuEndInteraction(void)
{
	sgUIState.CurrentState = 0;
	UIInvClearDescAndSelection();
	UINPCMenuEndInteractionForId(sgUIState.dwNpcId);
	return UIChangeState(8, 1, 0);
}

DWORD __fastcall UINPCMenuEndInteractionCopy(void)
{
	sgUIState.CurrentState = 0;
	UIInvClearDescAndSelection();
	UINPCMenuEndInteractionForId(sgUIState.dwNpcId);
	return UIChangeState(8, 1, 0);
}

WORD __fastcall UINPCMenuFindFollowUpText(WORD wString)
{
	DWORD dwList;
	DWORD dwIndex;
	WORD wText;
	int i;

	for (i = 0; i < sgnNpcTextSwaps; i++)
	{
		if (sgatNpcTextSwaps[i].wFrom == wString)
			return sgatNpcTextSwaps[i].wTo;
	}
	dwList = UITextGetTextList();
	dwIndex = 0;
	wText = TextListFindOpeningTextId_xs(dwList, dwIndex);
	while (wText != 65535)
	{
		if (wText != wString && wText != 65535 && UINPCMenuTestTextNotShown(wText))
			return wText;
		dwIndex++;
		wText = TextListFindOpeningTextId_xs(dwList, dwIndex);
	}
	return 65535;
}

static BOOL __fastcall UINPCMenuOnTalk(void)
{
	int nRecord;

	if (!UINPCMenuGetActive())
	{
		UINPCMenuEndInteraction();
		return FALSE;
	}
	UINPCMenuFreeDialog(&sgUIState.hDialogMainMenu);
	sgUIState.CurrentState = 1;
	nRecord = UINPCMenuFindRecordIndex();
	sgUIState.ptRecord = &sgatNpcRecords[nRecord];
	UINPCMenuCreateTalkMenu(0, 3381, nRecord);
	return TRUE;
}

static BOOL UINPCMenuGetDialogPos(GAMECOORD *ptPos)
{
	RECT tView;
	GAMERECTLTRB tRect;
	int nViewX, nViewY;

	if (UINPCMenuGetActive())
	{
		UnitGetScreenPosition_otz(UINPCMenuGetActive(), (GAMECOORD *)ptPos);
		ViewGetRect(sgdwView, &tRect.left, &tRect.top, &tRect.right, &tRect.bottom);
		ViewGetPosition(sgdwView, &nViewX, &nViewY);
		SetRect(&tView, nViewX, nViewY, tRect.right - tRect.left + nViewX, nViewY - tRect.top + tRect.bottom);
		ptPos->dwY = ptPos->dwY - 150 - tView.top;
		ptPos->dwX -= tView.left;
		if ((int)ptPos->dwY < 20)
			ptPos->dwY = 20;
		return TRUE;
	}
	return FALSE;
}

static void __fastcall UINPCMenuSetActive(UNIT *ptUnit)
{
	if (ptUnit)
	{
		sgUIState.fNpc = TRUE;
		sgUIState.dwNpcId = ptUnit->dwId;
		sgUIState.dwNpcClass = ptUnit->dwClassId;
		return;
	}
	sgUIState.fNpc = FALSE;
}

static void __fastcall UINPCMenuCreateTalkMenu(DWORD dwUnused1, DWORD dwString, int nRecord)
{
	GAMECOORD tPos;
	DWORD hTextList;
	WORD wLine;
	UNIT *ptPlayer;
	DWORD dwInventory;
	DWORD dwNode;
	UNIT *hItem;
	int nTexts;
	int i;

#line 1626
	D2ASSERT(sgUIState.hDialogTalkMenu == NULL);
	UINPCMenuGetDialogPos(&tPos);
	sgUIState.hDialogTalkMenu = UIDialogCreateWithFrame(tPos.dwX, tPos.dwY, UINPCMenuOnTalkMenuCancel, UINPCMenuOnTalkMenuOutside, 0, 0, 1, 0, 0, 0, 1);
	UIDialogSetHighlightMode(sgUIState.hDialogTalkMenu, 1);
	UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(dwString), 21, 0, 4, 1, NULL, FALSE);
	hTextList = UITextGetTextList();
#line 1641
	D2ASSERT(hTextList != NULL);
	nTexts = (int)TextListCountMenuLines_83(hTextList);
	sgUIState.dwRecordIndex = (DWORD)nRecord;
	if (!sgatNpcRecords[nRecord].bNoIntroduction)
		UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(3399), 15, 0, 0, 1, UINPCMenuOnIntroduction, TRUE);
	UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(3395), 15, 0, 0, 1, UINPCMenuOnGossip, TRUE);
	for (i = 0; i < nTexts; i++)
	{
		wLine = TextListFindMenuLineId_53j(hTextList, i);
		UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)UITextGetKeyString(wLine), 15, 0, 0, 1, UINPCMenuOnTalkTextLine, TRUE);
	}
	if (sgUIState.dwNpcClass == 201)
		UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(3392), 15, 0, 0, 1, UINPCMenuOnAboutMerchants, TRUE);
	if ((sgUIState.dwNpcClass == 265 || sgUIState.dwNpcClass == 244 || sgUIState.dwNpcClass == 245 || sgUIState.dwNpcClass == 246) && (ptPlayer = UnitGetPlayer()) != NULL)
	{
		dwInventory = ptPlayer->ptInventory;
		if (dwInventory)
		{
			for (dwNode = (DWORD)INVENTORYGetCategoryListHead_3rh(dwInventory); dwNode; dwNode = INVENTORYNodeGetNext_0t(dwNode))
			{
				hItem = (UNIT *)INVENTORYNodeGetKeyA_omb(dwNode);
				if (hItem && ITEMSGetTypeCode_w3(hItem) == 544763746)
				{
					UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(2231), 15, 0, 0, 1, UINPCMenuOnHoradricCube, TRUE);
					break;
				}
			}
		}
	}
	UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(3400), 15, 0, 0, 1, UINPCMenuOnTalkMenuCancel, TRUE);
}

static BOOL __fastcall UINPCMenuOnTalkMenuCancel(void)
{
	if (sgUIState.fText)
		return FALSE;
	if (sgUIState.hDialogTalkMenu)
	{
		UIDialogDestroy(sgUIState.hDialogTalkMenu);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
		sgUIState.hDialogTalkMenu = NULL;
		UINPCMenuCreateMainMenu();
	}
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnTalkMenuOutside(void)
{
	if (sgUIState.fText)
		return FALSE;
	if (sgUIState.hDialogTalkMenu)
	{
		UIDialogDestroy(sgUIState.hDialogTalkMenu);
		sgUIState.hDialogTalkMenu = NULL;
		UINPCMenuEndInteraction();
	}
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnGossip(void)
{
	int nEntry = (int)sgUIState.ptRecord->dwEntry;
	NPCRECORD *ptRecord;
	UNIT *ptNpc;
	int i;

	if (!UINPCMenuGetActive())
	{
		UINPCMenuEndInteraction();
		return TRUE;
	}
	UINPCMenuSetTalkTextDone();
	UIDialogDestroy(sgUIState.hDialogTalkMenu);
	sgUIState.hDialogTalkMenu = NULL;
	sgUIState.ptRecord->bEntrySaid = 1;
	if (!sgUIState.bEntriesRolled)
	{
		for (i = 0; i < sgnNpcRecords; i++)
			UINPCMenuRollEntry(&sgatNpcRecords[i]);
		sgUIState.bEntriesRolled = 1;
		nEntry = (int)sgUIState.ptRecord->dwEntry;
	}
	ptNpc = UINPCMenuGetActive();
	ptRecord = sgUIState.ptRecord;
	UITextBeginNpcScroll(ptNpc, ptRecord->ptEntries[nEntry % (int)ptRecord->dwEntries].wText, 0);
	return TRUE;
}

static void __fastcall UINPCMenuRollEntry(NPCRECORD *ptRecord)
{
	int nDraws = 10;
	UNIT *ptPlayer = UnitGetPlayer();
	DWORD dwClass = ptPlayer->dwClassId;
	DWORD *pdwSeed = &ptPlayer->tSeed;
	DWORD dwEntry;

	while (1)
	{
		nDraws--;
		if (ptRecord->dwEntries)
			dwEntry = SeedRand_0fv(pdwSeed, ptRecord->dwEntries);
		else
			dwEntry = 0;
		ptRecord->dwEntry = dwEntry;
		if ((int)dwEntry >= 2)
		{
			if (ptRecord->ptEntries[dwEntry].dwPlayerClass == dwClass || ptRecord->ptEntries[dwEntry].dwPlayerClass == 5)
			{
				if (!ptRecord->ptEntries[dwEntry].bQuestTest)
					return;
				if ((DWORD)StepTestGridBit_u70(sgUIState.dwPlayerQuestRecord, ptRecord->ptEntries[dwEntry].dwQuest, 0) == ptRecord->ptEntries[ptRecord->dwEntry].dwQuestTestWanted)
					break;
			}
		}
		if (!nDraws)
		{
			ptRecord->dwEntry = 2;
			return;
		}
	}
	if (ptRecord->ptEntries == sgatNpcEntries100fc8c8 && ptRecord->ptEntries[ptRecord->dwEntry].wText == 255 && StepTestGridBit_u70(sgUIState.dwGameQuestRecord, 12, 13) == 1)
		ptRecord->dwEntry = 2;
}

static BOOL __fastcall UINPCMenuOnTalkTextDone(DWORD dwContext, BOOL fByInput, DWORD dwButtonDown)
{
	WORD wText;
	int nRecord;

	if (sgUIState.fText == 1)
	{
		wText = UINPCMenuFindFollowUpText(sgUIState.wChosenText);
		if (wText != 65535 && UINPCMenuGetActive())
		{
			sgUIState.wChosenText = wText;
			UITextBeginNpcScroll(UINPCMenuGetActive(), wText, 0);
			UITextSetDoneCallback(UINPCMenuOnTalkTextDone, 0);
			return TRUE;
		}
	}
	sgUIState.fText = 0;
	UITextSetDoneCallback(NULL, dwContext);
	sgUIState.CurrentState = 1;
	nRecord = UINPCMenuFindRecordIndex();
	sgUIState.ptRecord = &sgatNpcRecords[nRecord];
	UINPCMenuCreateTalkMenu(0, 3381, nRecord);
	return TRUE;
}

static BOOL UINPCMenuSayEntry(int nEntry)
{
	NPCRECORD *ptRecord;
	UNIT *ptNpc;
	int i;

	if (!UINPCMenuGetActive())
	{
		UINPCMenuEndInteraction();
		return TRUE;
	}
	UINPCMenuSetTalkTextDone();
	UINPCMenuFreeTalkMenu();
	sgUIState.ptRecord->bEntrySaid = 1;
	if (!sgUIState.bEntriesRolled)
	{
		for (i = 0; i < sgnNpcRecords; i++)
			UINPCMenuRollEntry(&sgatNpcRecords[i]);
		sgUIState.bEntriesRolled = 1;
	}
	ptNpc = UINPCMenuGetActive();
	ptRecord = sgUIState.ptRecord;
	UITextBeginNpcScroll(ptNpc, ptRecord->ptEntries[nEntry % (int)ptRecord->dwEntries].wText, 0);
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnIntroduction(void)
{
	DWORD dwClass;

	dwClass = UnitGetPlayer()->dwClassId;
	if (dwClass == sgUIState.ptRecord->ptEntries[1].dwPlayerClass)
		return UINPCMenuSayEntry(1);
	return UINPCMenuSayEntry(0);
}

static BOOL __fastcall UINPCMenuOnTalkTextLine(void)
{
	int nFirst;
	int nText;
	DWORD hTextList;
	WORD wText;

	nText = UIDialogGetHighlightLine(sgUIState.hDialogTalkMenu);
	nFirst = sgatNpcRecords[sgUIState.dwRecordIndex].bNoIntroduction ? 2 : 3;
	if (nText < nFirst || !UINPCMenuGetActive())
		return FALSE;
	nText = UIDialogGetHighlightLine(sgUIState.hDialogTalkMenu) - nFirst;
	hTextList = UITextGetTextList();
#line 1539
	D2ASSERT(hTextList != NULL);
	wText = TextListFindMenuLineId_53j(hTextList, nText);
	sgUIState.wChosenText = wText;
	UITextBeginNpcScroll(UINPCMenuGetActive(), wText, 0);
	UINPCMenuSetTalkTextDone();
	UIDialogDestroy(sgUIState.hDialogTalkMenu);
	sgUIState.hDialogTalkMenu = NULL;
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnAboutMerchants(void)
{
	if (UINPCMenuGetActive())
	{
		UITextBeginNpcScroll(UINPCMenuGetActive(), 254, 0);
		UINPCMenuSetTalkTextDone();
		UIDialogDestroy(sgUIState.hDialogTalkMenu);
		sgUIState.hDialogTalkMenu = NULL;
	}
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnHoradricCube(void)
{
	if (UINPCMenuGetActive())
	{
		UITextBeginNpcScroll(UINPCMenuGetActive(), 338, 0);
		UINPCMenuSetTalkTextDone();
		UIDialogDestroy(sgUIState.hDialogTalkMenu);
		sgUIState.hDialogTalkMenu = NULL;
	}
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnHire(void)
{
	CMONUNIQUEROLL tRecord;
	char szNumber[10];
	UISTATEITEM *ptRow;
	int nLines;
	int nStat;
	int i;

	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	if (sgUIState.hDialogHireList)
	{
		UIDialogDestroy(sgUIState.hDialogHireList);
		if (sgUIState.ptList)
			delete sgUIState.ptList;
		sgUIState.ptList = NULL;
		sgUIState.hDialogHireList = NULL;
		UINPCMenuCreateMainMenu();
		return FALSE;
	}
	sgUIState.hDialogHireList = UIDialogCreateWithFrame(75, 30, UINPCMenuOnHireListCancel, 0, 0, 0, 0, 490, 350, 0, 1);
	UIDialogSetHighlightMode(sgUIState.hDialogHireList, 1);
	Unicode wszTitle[300];
	nStat = StatsUnitGetValue_8t(UnitGetPlayer(), 15);
	nStat += StatsUnitGetValue_8t(UnitGetPlayer(), 14);
	D2LangUnicodesprintf(300, wszTitle, (DWORD)D2LangStrGetStringByIndex(3364), nStat);
	UIDialogAddLine(sgUIState.hDialogHireList, (const WCHAR *)wszTitle, 21, 0, 4, 1, NULL, FALSE);
	UIDialogAddLine(sgUIState.hDialogHireList, (const WCHAR *)D2LangStrGetStringByIndex(3400), 315, 0, 0, 1, UINPCMenuOnHireListCancel, TRUE);
	sgUIState.ptList = new ListBoxWrapper(75, 65, 490, 280, 6, 0, 1, UINPCMenuOnHireListSelect);
	if (!sgUIState.ptList)
	{
		if (sgUIState.hDialogHireList)
		{
			UIDialogDestroy(sgUIState.hDialogHireList);
			if (sgUIState.ptList)
				delete sgUIState.ptList;
			sgUIState.ptList = NULL;
			sgUIState.hDialogHireList = NULL;
		}
		UINPCMenuCreateMainMenu();
		return FALSE;
	}
	UIDialogAddWidget(sgUIState.hDialogHireList, sgUIState.ptList, 35, 30);
	nLines = 0;
	ptRow = sgUIState.atItems;
	for (i = 0; i < 10; i++, ptRow++)
	{
		if (!ptRow->fUsed)
			continue;
		tRecord.nKind = MonsterKillsLogClassify_zdh(0, ptRow->wNameString);
		if (tRecord.nKind < 0)
			return FALSE;
		MonsterKillsLogRollRecord_xzd(ptRow->dwSeed, &tRecord, GameGetDifficulty());
		Unicode wszName[150];
		Unicode wszInfo[150];
		D2LangUnicodestrcpy(wszName, (const WORD *)D2LangStrGetStringByIndex(ptRow->wNameString));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3996));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		Unicode wszLabel[20];
		Unicode wszNumber[10];
		D2LangUnicodestrncpy(wszLabel, (const WORD *)D2LangStrGetStringByIndex(3368), 20);
		D2LangUnicodestrcat(wszName, wszLabel);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3997));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		wsprintfA(szNumber, "%2u", tRecord.nLevel);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszName, wszNumber);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrncpy(wszLabel, (const WORD *)D2LangStrGetStringByIndex(3366), 20);
		D2LangUnicodestrcat(wszName, wszLabel);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3997));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		wsprintfA(szNumber, "%2u", tRecord.nLife);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszName, wszNumber);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrncpy(wszLabel, (const WORD *)D2LangStrGetStringByIndex(3367), 20);
		D2LangUnicodestrcat(wszName, wszLabel);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3997));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		wsprintfA(szNumber, "%2u", tRecord.nDefense);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszName, wszNumber);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrncpy(wszLabel, (const WORD *)D2LangStrGetStringByIndex(3369), 20);
		D2LangUnicodestrcat(wszName, wszLabel);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3997));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		wsprintfA(szNumber, "%2u", tRecord.nCost);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszName, wszNumber);
		D2LangUnicodestrcpy(wszInfo, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszInfo, (const WORD *)D2LangStrGetStringByIndex(3995));
		wsprintfA(szNumber, "%u", tRecord.nDamageMin);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszInfo, wszNumber);
		D2LangUnicodestrcat(wszInfo, (const WORD *)D2LangStrGetStringByIndex(3996));
		wsprintfA(szNumber, "%u", tRecord.nDamageMax);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszInfo, wszNumber);
		D2LangUnicodestrcat(wszInfo, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrncpy(wszLabel, (const WORD *)D2LangStrGetStringByIndex(3370), 20);
		D2LangUnicodestrcat(wszInfo, wszLabel);
		D2LangUnicodestrcat(wszInfo, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszInfo, (const WORD *)D2LangStrGetStringByIndex(3995));
		if (MonsterKillsLogGetString_0p2(tRecord.nHireSpecial))
		{
			Unicode wszSpecial[150];
			Unicode wszFormat[6] = { 'a', '0', ':', '%', '0', 0 };

			UIInvFormatText((WORD *)wszSpecial, (const WORD *)wszFormat, MonsterKillsLogGetString_0p2(tRecord.nHireSpecial), NULL);
			D2LangUnicodestrcat(wszInfo, wszSpecial);
		}
		sgUIState.ptList->AddEntry((const WORD *)wszName, (const WORD *)wszInfo, NULL, NULL, NULL, NULL, (DWORD)i, 0, 1, 14);
		nLines++;
	}
	if (!nLines)
		sgUIState.ptList->AddEntry((const WORD *)D2LangStrGetStringByIndex(3365), NULL, NULL, NULL, NULL, NULL, 10, 0, 1, 14);
	UIDialogSetHighlightLine(sgUIState.hDialogHireList, -1);
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnHireListCancel(void)
{
	if (sgUIState.hDialogHireList)
	{
		UIDialogDestroy(sgUIState.hDialogHireList);
		if (sgUIState.ptList)
			delete sgUIState.ptList;
		sgUIState.ptList = NULL;
		sgUIState.hDialogHireList = NULL;
	}
	UINPCMenuCreateMainMenu();
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnHireListSelect(void)
{
	int nRow;

	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
	nRow = (int)sgUIState.ptList->GetSelection();
	sgdwNpcMenu1013de08 = (DWORD)nRow;
	sgdwNpcMenu1013dfc8 = sgUIState.dwNpcId;
	if (nRow >= 10)
		return FALSE;
	if (sgUIState.ptList->GetEntryValue((DWORD)nRow) >= 10)
		return FALSE;
	if (RosterPetsCalcKindCount(UnitGetPlayer(), 7))
	{
		if (sgUIState.hDialogHireList)
		{
			UIDialogDestroy(sgUIState.hDialogHireList);
			if (sgUIState.ptList)
				delete sgUIState.ptList;
			sgUIState.ptList = NULL;
			sgUIState.hDialogHireList = NULL;
		}
		sgUIState.Transaction = 5;
		UINPCMenuCreateConfirm();
		return FALSE;
	}
	UINPCMenuSendHireRequest();
	return FALSE;
}

static void __fastcall UINPCMenuSendHireRequest(void)
{
	GAMECOORD tPos;
	RECT tView;
	int nLeft, nTop, nRight, nBottom;
	int nViewX, nViewY;

	MsgSendCommandTwoDwords(54, sgdwNpcMenu1013dfc8, sgUIState.atItems[sgdwNpcMenu1013de08].wNameString);
	if (sgUIState.hDialogHireList)
	{
		UIDialogDestroy(sgUIState.hDialogHireList);
		if (sgUIState.ptList)
			delete sgUIState.ptList;
		sgUIState.ptList = NULL;
		sgUIState.hDialogHireList = NULL;
	}
	sgUIState.CurrentState = 10;
	UINPCMenuGetDialogPos(&tPos);
	sgUIState.hDialogWaiting = UIDialogCreateWithFrame(tPos.dwX, tPos.dwY, UINPCMenuOnWaitingCancel, 0, 0, 0, 1, 0, 0, 0, 1);
	sgUIState.dwWaitLimitTick = GetTickCount() + 60000;
	sgUIState.dwWaitEndTick = 0;
	UIDialogSetHighlightMode(sgUIState.hDialogWaiting, 0);
	UIDialogAddLine(sgUIState.hDialogWaiting, (const WCHAR *)D2LangStrGetStringByIndex(3353), 15, 0, 0, 1, NULL, FALSE);
}

static BOOL __fastcall UINPCMenuOnWaitingCancel(void)
{
	return FALSE;
}

static inline void UINPCMenuOnTradeResult(void)
{
	DWORD dwInventory;
	UNIT *hItem;
	WORD wString;

	dwInventory = UnitGetPlayer()->ptInventory;
	if (sgUIState.tCmd.bResult <= 6)
	{
		switch (sgUIState.tCmd.bResult)
		{
		case 0:
			SoundInstCreateOrReuse(sgUIState.dwBoughtItemSound, NULL, 0, 0, 0);
			sgUIState.dwBoughtItemSound = 0;
			if (!UnitGetFromId(sgUIState.tCmd.dwItemId, UNIT_ITEM))
			{
				sgUIState.dwItemAnswerPending = 1;
				return;
			}
			break;
		case 1:
			SoundInstCreateOrReuse(213, NULL, 0, 0, 0);
			if (UnitGetFromId(sgUIState.tCmd.dwItemId, UNIT_ITEM))
			{
				sgUIState.dwItemAnswerPending = 1;
				return;
			}
			break;
		case 5:
			PartySetIconsShown();
			break;
		}
		sgUIState.dwItemAnswerPending = 0;
		if (sgUIState.hDialogWaiting)
		{
			UIDialogDestroy(sgUIState.hDialogWaiting);
			sgUIState.hDialogWaiting = NULL;
		}
		SelectClear();
		sgNpcMenuTrade.bHasItem = 0;
		sgNpcMenuTrade.dwItemClassId = 0;
		sgNpcMenuTrade.dwItemId = 0;
		UINPCMenuEndWaiting();
		return;
	}
	if (sgUIState.hDialogWaiting)
	{
		UIDialogDestroy(sgUIState.hDialogWaiting);
		sgUIState.hDialogWaiting = NULL;
	}
	switch (sgUIState.tCmd.bResult)
	{
	case 15:
		wString = 3363;
		break;
	case 16:
		wString = 3357;
		break;
	case 12:
		wString = 3362;
		break;
	case 10:
		wString = 3356;
		break;
	case 11:
		wString = 3360;
		break;
	case 7:
	case 8:
		wString = 3358;
		break;
	default:
		wString = 3361;
		break;
	}
	if (sgUIState.CurrentState == 5)
	{
		sgUIState.CurrentState = 6;
		UIInvSetBuySellDisplaying();
#line 4233
		D2ASSERT(sgUIState.hDialogResults == NULL);
		if (sgUIState.Transaction == 2)
		{
			hItem = (UNIT *)INVENTORYGetCursorItem_nkc(dwInventory);
			if (sgUIState.dwSoldFromCursor == 1 && hItem && !CursorGetHeldItem())
				CursorSetHeldItem(hItem);
		}
		sgUIState.hDialogResults = UIDialogCreateWithFrame(CursorGetX(), CursorGetY(), UINPCMenuOnResultsContinue, 0, 0, 1, 1, 0, 0, 0, 1);
		UIDialogSetHighlightMode(sgUIState.hDialogResults, 1);
		UIDialogAddLine(sgUIState.hDialogResults, (const WCHAR *)D2LangStrGetStringByIndex(wString), 21, 0, 1, 1, NULL, FALSE);
		UIDialogAddLine(sgUIState.hDialogResults, (const WCHAR *)D2LangStrGetStringByIndex(3403), 15, 0, 0, 1, UINPCMenuOnResultsContinue, TRUE);
	}
	else
	{
#line 4253
		D2ASSERT(0);
	}
}

void __fastcall UINPCMenuOnTransactionResult(SCMD_23 *ptCmd)
{
	sgUIState.tCmd = *ptCmd;
	sgUIState.dwPlayerGold = StatsUnitGetValue_8t(UnitGetPlayer(), 14);
	if (sgUIState.CurrentState == 5)
		UINPCMenuOnTradeResult();
	else if (sgUIState.CurrentState == 10)
		UINPCMenuOnHireResult();
}

static BOOL __fastcall UINPCMenuOnTrade(void)
{
	UNIT *ptNpc;
	BOOL fShop;

	UINPCMenuStopSound();
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	ptNpc = UnitGetFromId(sgUIState.dwNpcId, UNIT_MONSTER);
	fShop = ptNpc && ptNpc->ptInventory;
	if (!fShop)
	{
		UINPCMenuEndInteraction();
		return TRUE;
	}
	UINPCMenuSetTradeKind(0);
	if (!UIChangeState(12, 0, 0))
	{
#line 2151
		D2WARN("could not activate buy sell interface");
	}
	UINPCMenuSendTradeRequest(1);
	UINPCMenuKeepTradePlayer();
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnGamble(void)
{
	UNIT *ptNpc;
	BOOL fShop;

	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	ptNpc = UnitGetFromId(sgUIState.dwNpcId, UNIT_MONSTER);
	fShop = ptNpc && ptNpc->ptInventory;
	if (!fShop)
	{
		UINPCMenuEndInteractionForId(sgUIState.dwNpcId);
		return TRUE;
	}
	UINPCMenuSetTradeKind(1);
	if (!UIChangeState(12, 0, 0))
	{
#line 2176
		D2WARN("could not activate buy sell interface");
	}
	UINPCMenuSendTradeRequest(2);
	UINPCMenuKeepTradePlayer();
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnIdentify(void)
{
	GAMECOORD tPos;
	RECT tView;
	int nLeft, nTop, nRight, nBottom;
	int nViewX, nViewY;

	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
#line 2223
	D2ASSERT(sgUIState.hDialogWaiting == NULL);
	UINPCMenuGetDialogPos(&tPos);
	sgUIState.hDialogWaiting = UIDialogCreateWithFrame(tPos.dwX, tPos.dwY, UINPCMenuOnWaitingCancel, 0, 0, 0, 1, 0, 0, 0, 1);
	sgUIState.dwWaitLimitTick = GetTickCount() + 60000;
	sgUIState.dwWaitEndTick = 0;
	UIDialogSetHighlightMode(sgUIState.hDialogWaiting, 0);
	UIDialogAddLine(sgUIState.hDialogWaiting, (const WCHAR *)D2LangStrGetStringByIndex(3353), 15, 0, 0, 1, NULL, FALSE);
	sgUIState.CurrentState = 10;
	sgUIState.Transaction = 4;
	sgUIState.dwItemAnswerPending = 0;
	MsgSendCommandDword(52, sgUIState.dwNpcId);
	return TRUE;
}

void __fastcall UINPCMenuUpdate(void)
{
	if (UnitTestNoControlUnitOrDead() || (UINPCMenuGetActive() && UINPCMenuGetActive()->dwMode == 12) || !UINPCMenuGetActive())
	{
		UINPCMenuDestroyDialogs();
		UINPCMenuEndInteraction();
	}
	if (sgUIState.hDialogTalkMenu)
	{
		UIDialogDraw(sgUIState.hDialogTalkMenu);
		return;
	}
	if (sgUIState.hDialogMainMenu)
	{
		GameButtonsRelease();
		UIDialogDraw(sgUIState.hDialogMainMenu);
		return;
	}
	if (sgUIState.hDialogResults)
	{
		UIDialogDraw(sgUIState.hDialogResults);
		return;
	}
	if (sgUIState.hDialogWaiting)
	{
		if (GameGetGameType() && sgUIState.dwWaitEndTick && sgUIState.dwWaitEndTick < GetTickCount())
		{
			UINPCMenuFreeDialog(&sgUIState.hDialogWaiting);
			UINPCMenuEndWaiting();
			SelectClear();
			return;
		}
		if (sgUIState.dwWaitLimitTick < GetTickCount())
		{
			MsgSendEndGameAndLeave();
			ClientSetExitOnReturn(FALSE);
			GameSetLeaveSent(TRUE);
			GameSetLeave();
		}
		return;
	}
	if (sgUIState.hDialogConfirm)
	{
		if (INVENTORYGetCursorItem_nkc(UnitGetPlayer()->ptInventory) || CursorGetHeldItem())
		{
			sgUIState.CurrentState = 3;
			UIInvRestoreNPCModeNotify();
			sgNpcMenuTrade.dwCancelTick = GetTickCount();
			sgNpcMenuTrade.dwNumCancelled++;
			UIDialogDestroy(sgUIState.hDialogConfirm);
			sgUIState.hDialogConfirm = NULL;
			return;
		}
		UIDialogDraw(sgUIState.hDialogConfirm);
		return;
	}
	if (sgUIState.hDialogHireList)
	{
		UIDialogDraw(sgUIState.hDialogHireList);
		return;
	}
	if (sgUIState.hDialogInterrupt)
		UIDialogDraw(sgUIState.hDialogInterrupt);
}

static void __fastcall UINPCMenuDestroyDialogs(void)
{
	if (sgUIState.hDialogTalkMenu)
	{
		UIDialogDestroy(sgUIState.hDialogTalkMenu);
		sgUIState.hDialogTalkMenu = NULL;
	}
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	if (sgUIState.hDialogInterrupt)
	{
		UIDialogDestroy(sgUIState.hDialogInterrupt);
		sgUIState.hDialogInterrupt = NULL;
	}
	if (sgUIState.hDialogConfirm)
	{
		UIDialogDestroy(sgUIState.hDialogConfirm);
		sgUIState.hDialogConfirm = NULL;
	}
	if (sgUIState.hDialogResults)
	{
		UIDialogDestroy(sgUIState.hDialogResults);
		sgUIState.hDialogResults = NULL;
	}
	if (sgUIState.hDialogWaiting)
	{
		UIDialogDestroy(sgUIState.hDialogWaiting);
		sgUIState.hDialogWaiting = NULL;
	}
	if (sgUIState.hDialogHireList)
	{
		UIDialogDestroy(sgUIState.hDialogHireList);
		sgUIState.hDialogHireList = NULL;
	}
}

static void UINPCMenuCloseDialogs(void)
{
	UINPCMenuDestroyDialogs();
	sgUIState.CurrentState = 0;
}

static BOOL __fastcall UINPCMenuAddHireLine(void)
{
	sgatNpcMenus[11].nItems = 3;
	sgatNpcMenus[11].apfn[1] = UINPCMenuOnHire;
	sgatNpcMenus[11].awString[1] = 3397;
	return TRUE;
}

static BOOL __fastcall UINPCMenuAddGoEastLine(void)
{
	sgatNpcMenus[13].nItems = 3;
	sgatNpcMenus[13].apfn[1] = UINPCMenuOnGoEast;
	sgatNpcMenus[13].awString[1] = 3382;
	return TRUE;
}

static BOOL __fastcall UINPCMenuAddSailEastLine(void)
{
	sgatNpcMenus[15].nItems = 3;
	sgatNpcMenus[15].apfn[1] = UINPCMenuOnSailEast;
	sgatNpcMenus[15].awString[1] = 3384;
	return TRUE;
}

static BOOL __fastcall UINPCMenuAddImbueLine(void)
{
	sgatNpcMenus[3].nItems = 4;
	sgatNpcMenus[3].apfn[2] = UINPCMenuOnImbue;
	sgatNpcMenus[3].awString[2] = 4017;
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnImbue(void)
{
	DWORD dwNpc;

	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	UIChangeState(8, 1, 0);
	UISetOpenDelay();
	UIInvClearDescAndSelection();
	dwNpc = sgUIState.dwNpcId;
	sgUIState.CurrentState = 7;
	sgUIState.Transaction = 0;
	UIUseItemOpenFromNpcMenu(dwNpc);
	return TRUE;
}

static int UINPCMenuNameLength(const Unicode *wszName)
{
	return Unicode::strlen(wszName);
}

static void __fastcall UINPCMenuCreateMainMenu(void)
{

	GAMECOORD tPos;
	RECT tView;
	int nLeft, nTop, nRight, nBottom;
	int nViewX, nViewY;
	UNIT *ptNpc;
	BOOL fLine;
	BOOL fNone;
	DWORD dwClass;
	DWORD dwPrice;
	int nMenus;
	int nMenu;
	int nCost;
	int nStat;
	int i;

#line 2636
	D2ASSERT(sgUIState.hDialogMainMenu == NULL);
	if (!UINPCMenuGetActive())
	{
		UINPCMenuEndInteraction();
		return;
	}
	if (sgUIState.dwNpcClass == 252 || sgUIState.dwNpcClass == 198 || sgUIState.dwNpcClass == 150)
		MsgSendCommandThreeDwords(56, 3, sgUIState.dwNpcId, UnitGetPlayer()->dwId);
	UINPCMenuGetDialogPos(&tPos);
	sgUIState.hDialogMainMenu = UIDialogCreateWithFrame(tPos.dwX, tPos.dwY, UINPCMenuOnMainMenuCancel, UINPCMenuOnMainMenuOutside, 0, 0, 1, 0, 0, 0, 1);
	UIDialogSetHighlightMode(sgUIState.hDialogMainMenu, 1);
	Unicode wszName[80];
	Unicode::strcpy(wszName, UnitGetName(UINPCMenuGetActive()));
	nMenus = UINPCMenuNameLength(wszName);
	for (i = 0; i < nMenus; i++)
		;
	UIDialogAddLine(sgUIState.hDialogMainMenu, (const WCHAR *)wszName, 21, 0, 4, 1, NULL, FALSE);
	ptNpc = UINPCMenuGetActive();
	if (!ptNpc)
		return;
	dwClass = ptNpc->dwClassId;
	nMenus = sgnNpcMenus;
	for (nMenu = 0; ; nMenu++)
	{
		if (nMenu >= nMenus)
		{
			nMenu = 0;
			break;
		}
		if (sgatNpcMenus[nMenu].dwClass == dwClass)
			break;
	}
	if (nMenu < 0 || nMenu >= nMenus)
		return;
	sgUIState.CurrentState = 1;
	for (i = 0; i < (int)sgatNpcMenus[nMenu].nItems - 1; i++)
	{
		Unicode wszLine[512];
		fLine = TRUE;
		if (sgatNpcMenus[nMenu].awString[i] == 3337)
		{
			nStat = StatsUnitGetValue_8t(UnitGetPlayer(), 6);
			if (nStat >= StatsUnitCalcMaxHp_kb(UnitGetPlayer()))
				continue;
			nCost = (int)UnitGetCombinedStatDelta_2xy(UnitGetPlayer());
			if (!nCost)
				nCost = 1;
			D2LangUnicodestrcpy(wszLine, (const WORD *)D2LangStrGetStringByIndex(sgatNpcMenus[nMenu].awString[i]));
			Unicode wszCost[10];
			char szCost[12];
			wsprintfA(szCost, "%d", nCost);
			Unicode::win2Unicode(wszCost, szCost, 9);
			D2LangUnicodestrcat(wszLine, wszCost);
			if (!nCost)
				fLine = FALSE;
		}
		else if (sgatNpcMenus[nMenu].awString[i] == 4020)
		{
			fNone = FALSE;
			if (!StepTestGridBit_u70(sgUIState.dwPlayerQuestRecord, 4, 0) && !StepTestGridBit_u70(sgUIState.dwPlayerQuestRecord, 4, 1))
				fNone = TRUE;
			dwPrice = ITEMSCountUnidentified_758(UnitGetPlayer());
			if (dwPrice)
			{
				sgatNpcMenus[nMenu].nItems = 3;
				if (fNone)
				{
					D2LangUnicodestrcpy(wszLine, (const WORD *)D2LangStrGetStringByIndex(4021));
					Unicode wszPrice[10];
					char szPrice[12];
					wsprintfA(szPrice, "%d", dwPrice * 100);
					Unicode::win2Unicode(wszPrice, szPrice, 9);
					D2LangUnicodestrcat(wszLine, wszPrice);
				}
				else
					D2LangUnicodestrcpy(wszLine, (const WORD *)D2LangStrGetStringByIndex(4020));
			}
			else
			{
				sgatNpcMenus[nMenu].nItems = 2;
				continue;
			}
		}
		else
			D2LangUnicodestrcpy(wszLine, (const WORD *)D2LangStrGetStringByIndex(sgatNpcMenus[nMenu].awString[i]));
		UIDialogAddLine(sgUIState.hDialogMainMenu, (const WCHAR *)wszLine, 15, 0, 0, 1, sgatNpcMenus[nMenu].apfn[i], fLine);
	}
	UIDialogAddLine(sgUIState.hDialogMainMenu, (const WCHAR *)D2LangStrGetStringByIndex(4142), 15, 0, 0, 1, UINPCMenuOnMainMenuCancel, TRUE);
}

static BOOL __fastcall UINPCMenuOnMainMenuCancel(void)
{
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	UINPCMenuEndInteraction();
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnMainMenuOutside(void)
{
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	UINPCMenuEndInteraction();
	return TRUE;
}

static __inline void UINPCMenuClosePanel(void)
{
	UIChangeState(8, 1, 0);
}

static __inline BOOL UINPCMenuOpenPanel(void)
{
	return UIChangeState(8, 0, 0);
}

static BOOL __fastcall UINPCMenuOnResultsContinue(void)
{
	DWORD dwState;

	SelectClear();
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	UIDialogDestroy(sgUIState.hDialogResults);
	dwState = sgUIState.CurrentState;
	sgUIState.hDialogResults = NULL;
	if (dwState == 12)
	{
		if (sgUIState.Transaction == 5)
		{
			UINPCMenuEndInteractionForId(sgUIState.dwNpcId);
			UINPCMenuClosePanel();
			return TRUE;
		}
		UINPCMenuCreateMainMenu();
		return TRUE;
	}
#line 2813
	D2ASSERT(sgUIState.Transaction != HealPlayer);
#line 2814
	D2ASSERT(sgUIState.CurrentState != UIStateHealPlayer);
	sgUIState.CurrentState = 3;
	UIInvEndBuySellDisplaying();
	return TRUE;
}

void __fastcall UINPCMenuSendImbueItem(DWORD dwItem)
{
	DWORD dwNpc = sgUIState.dwNpcId;

	sgUIState.dwItemAnswerPending = 0;
	MsgSendCommandThreeDwords(56, 0, dwNpc, dwItem);
}

static BOOL __fastcall UINPCMenuOnGoEast(void)
{
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	UINPCMenuEndInteraction();
	MsgSendCommandThreeDwords(56, 0, sgUIState.dwNpcId, 40);
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnSailEast(void)
{
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	UINPCMenuEndInteraction();
	MsgSendCommandThreeDwords(56, 0, sgUIState.dwNpcId, 75);
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnSailWest(void)
{
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	UINPCMenuEndInteraction();
	MsgSendCommandThreeDwords(56, 0, sgUIState.dwNpcId, 40);
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnGoWest(void)
{
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	UINPCMenuEndInteraction();
	MsgSendCommandThreeDwords(56, 0, sgUIState.dwNpcId, 1);
	return TRUE;
}

__inline void __fastcall UINPCMenuClearRowsAndItems(UNIT *ptUnit)
{
	UISTATEITEM *ptRow;
	DWORD dwInventory;
	DWORD dwNode;
	DWORD dwNext;
	UNIT *hItem;

	UINPCMenuClearHireListRows();
	if (!ptUnit)
		return;
	dwInventory = ptUnit->ptInventory;
	if (!dwInventory)
		return;
	dwNode = (DWORD)INVENTORYGetCategoryListHead_3rh(dwInventory);
	if (dwNode)
	{
		do
		{
			dwNext = INVENTORYNodeGetNext_0t(dwNode);
			hItem = (UNIT *)INVENTORYNodeGetKeyA_omb(dwNode);
			if (hItem)
				UnitDestroyById(hItem->dwId, hItem->eType);
			dwNode = dwNext;
		}
		while (dwNext);
	}
	INVENTORYClearCategoryList_lq(dwInventory);
	INVENTORYClearGrid_o14(dwInventory);
}

void __fastcall UINPCMenuDropItemsStopSpeech(DWORD dwUnitId)
{
	UNIT *ptNpc;

	if (dwUnitId != sgUIState.dwNpcId)
		ErrorManagerLog("mismatch npc ids\n");
	ptNpc = UnitGetFromId(dwUnitId, UNIT_MONSTER);
	if (ptNpc)
		UINPCMenuClearRowsAndItems(ptNpc);
	if (sgUIState.fSound)
		SoundInstStopByHandle(sgUIState.dwSound);
	sgUIState.fSound = FALSE;
	sgUIState.dwSound = 0;
}

void __fastcall UINPCMenuRemoveNpcOverlay(UNIT *ptUnit)
{
	if (((MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId))->bIsNPC)
		GfxUnitRemoveOverlayClass(ptUnit, 0, 72);
}

void __fastcall UINPCMenuInit(void)
{
	char szPath[MAX_PATH];
	HCELFILE hCelFile;
	DWORD i;

	sgUIState.dwTradeKind = 0;
	memset(&sgUIState, 0, sizeof(UISTATE));
	sgUIState.dwPlayerQuestRecord = QuestRecordNew_12(0);
	sgUIState.dwGameQuestRecord = QuestRecordNew_12(0);
	sgUIState.CurrentState = 0;
	sprintf(szPath, "%s\\ui\\panel\\buysell", "DATA\\GLOBAL");
	hCelFile = ArchiveLoadCel(szPath, 0);
	sgNpcMenuTrade.dwNumCancelled = 0;
	sgNpcMenuTrade.bHasItem = 0;
	sgNpcMenuTrade.dwSendTick = 0;
	sgNpcMenuTrade.dwCancelTick = 0;
	sghNpcMenu1013dfcc = hCelFile;
}

void __fastcall UINPCMenuShutdown(void)
{
	QuestRecordFree_hwy(0, sgUIState.dwPlayerQuestRecord);
	QuestRecordFree_hwy(0, sgUIState.dwGameQuestRecord);
	sgUIState.dwPlayerQuestRecord = 0;
	sgUIState.dwGameQuestRecord = 0;
	ArchiveFreeCel(sghNpcMenu1013dfcc);
	if (sgUIState.ptList)
	{
		delete sgUIState.ptList;
		sgUIState.ptList = NULL;
	}
	if (sgUIState.hDialogConfirm)
	{
		UIDialogDestroy(sgUIState.hDialogConfirm);
		sgUIState.hDialogConfirm = NULL;
	}
	if (sgUIState.hDialogResults)
	{
		UIDialogDestroy(sgUIState.hDialogResults);
		sgUIState.hDialogResults = NULL;
	}
	if (sgUIState.hDialogWaiting)
	{
		UIDialogDestroy(sgUIState.hDialogWaiting);
		sgUIState.hDialogWaiting = NULL;
	}
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	if (sgUIState.hDialogHireList)
	{
		UIDialogDestroy(sgUIState.hDialogHireList);
		sgUIState.hDialogHireList = NULL;
	}
	if (sgUIState.hDialogInterrupt)
	{
		UIDialogDestroy(sgUIState.hDialogInterrupt);
		sgUIState.hDialogInterrupt = NULL;
	}
	if (sgUIState.hDialogTalkMenu)
	{
		UIDialogDestroy(sgUIState.hDialogTalkMenu);
		sgUIState.hDialogTalkMenu = NULL;
	}
}

void __fastcall UINPCMenuOnLeaveTown(UNIT *ptUnit)
{
	NPCRECORD *ptRecord;
	UNIT *hCtrlUnit;
	int i;

	if (ptUnit != UnitGetPlayer())
		return;
	ptRecord = sgatNpcRecords;
	for (i = 0; i < sgnNpcRecords; i++, ptRecord++)
	{
		if (ptRecord->bEntrySaid == 1)
		{
			ptRecord->bEntrySaid = 0;
			hCtrlUnit = UnitGetPlayer();
#line 3346
			D2ASSERT(hCtrlUnit != NULL);
			if (hCtrlUnit)
				UINPCMenuRollEntry(ptRecord);
		}
		ptRecord->bGreetingDue = 1;
	}
	if (UINPCMenuGetActive())
	{
		sgUIState.CurrentState = 0;
		UIInvClearDescAndSelection();
		UINPCMenuEndInteractionForId(sgUIState.dwNpcId);
		UINPCMenuClosePanel();
		sgUIState.fNpc = FALSE;
	}
}

void __fastcall UINPCMenuOnQuestMessage(SCMD_49 *ptCmd)
{
#line 3373
	D2ASSERT(ptCmd);
	if (ptCmd->wKind == 3)
	{
		if (!UINPCMenuGetActive())
			return;
		if (sgUIState.dwQuestMessagePending == 1)
		{
#line 3385
			ErrorManagerLog("%d %s\n", __LINE__, D2_THIS_FILE);
		}
		sgUIState.dwQuestMessagePending = 1;
		sgUIState.wQuestMessageKind = ptCmd->wKind;
		return;
	}
#line 3394
	ErrorManagerLog("%d %s\n", __LINE__, D2_THIS_FILE);
}

void __fastcall UINPCMenuCopyQuestRecord(BYTE *pbData)
{
	QuestRecordCopyAndSweep_g9(sgUIState.dwGameQuestRecord, pbData, 96, 0);
}

void __fastcall UINPCMenuOnInteractionStop(BYTE bUnitType, DWORD dwUnitId)
{
	UNIT *ptUnit = NULL;
	int nState;

	if (bUnitType < 6)
		ptUnit = UnitGetFromId(dwUnitId, bUnitType);
	switch (bUnitType)
	{
	case 1:
		if (ptUnit)
			ptUnit->dwFlags0 |= CUNITFLAG_02;
		nState = sgUIState.CurrentState;
		if (nState == 1)
		{
			sgUIState.fText = 0;
			ErrorManagerLog("SCMD_INTERACTION_STOP while menus active");
			UINPCMenuEndInteraction();
		}
		else if (nState >= 3 && nState <= 6)
		{
			UINPCMenuClosePanelAndEnd();
			UIInvClearModeAndPoint();
			ErrorManagerLog("SCMD_INTERACTION_STOP");
		}
		else if (nState == 7)
			UIUseItemCancel();
		else if (sgUIState.fText)
		{
			sgUIState.fText = 0;
			ErrorManagerLog("SCMD_INTERACTION_STOP while text active");
			UINPCMenuEndInteraction();
		}
		UINPCMenuCloseDialogs();
		break;
	case 2:
	case 4:
	case 6:
		UICloseOpenPanels(1, 0);
		break;
	default:
		break;
	}
}

static void UINPCMenuInitMenuLines(void)
{
	UINPCMenuCutToOneLine(11);
	UINPCMenuCutToOneLine(13);
	UINPCMenuCutToOneLine(15);
	UINPCMenuCutToTwoLines(3);
	UINPCMenuAddIdentifyLine(16);
	UINPCMenuAddIdentifyLine(17);
	UINPCMenuAddIdentifyLine(18);
	UINPCMenuAddIdentifyLine(19);
}

static void UINPCMenuStartTalk(UNIT *ptUnit)
{
	int nRecord;
	DWORD dwSound;

	GameButtonsRelease();
	if (UINPCMenuGetActive())
	{
		UINPCMenuCancelTalk();
		return;
	}
	sgUIState.CurrentState = 1;
	sgUIState.Transaction = 0;
	sgUIState.dwPlayerGold = StatsUnitGetValue_8t(UnitGetPlayer(), 14);
	UICloseOpenPanels(0, 0);
	GameButtonsRelease();
#line 2929
	D2ASSERT(UINPCMenuGetActive() == NULL);
	UINPCMenuSetActive(ptUnit);
	UINPCMenuGetActive()->dwFlags0 &= ~CUNITFLAG_02;
	if (!UIChangeState(8, 2, 0))
	{
#line 2935
		D2WARN("could not bring up npcmenu");
		UINPCMenuCancelTalk();
		return;
	}
	UINPCMenuCreateInterrupt();
	nRecord = UINPCMenuFindRecordIndex();
	if (sgatNpcRecords[nRecord].bGreetingDue)
	{
		dwSound = NpcChooseSound(UINPCMenuGetActive(), 1);
		if (dwSound)
		{
			UnitSndRemoveSkillSounds(ptUnit);
			SoundInstCreateOrReuse(dwSound, UnitGetPlayer(), 0, 1, 0);
		}
		sgatNpcRecords[nRecord].bGreetingDue = 0;
	}
}

void __fastcall UINPCMenuOnInteractionStart(BYTE bUnitType, DWORD dwUnitId, BYTE *pbArg3, BYTE bArg4)
{
	UNIT *ptUnit;
	DWORD hTextList;
	WORD wText;
	MONSTATS *ptMonStats;
	DWORD dwInventory;

	if (bUnitType == 6)
	{
		QuestRecordCopyAndSweep_g9(sgUIState.dwPlayerQuestRecord, pbArg3, 96, 0);
		return;
	}
	if (!(ptUnit = UnitGetFromId(dwUnitId, bUnitType)))
	{
		UnitSndClearKeptCommand(UnitGetPlayer());
		MsgSendCommandTwoDwords(48, bArg4, dwUnitId);
		UINPCMenuDropItemsStopSpeech(dwUnitId);
		return;
	}
	UnitWalkMonsters(UINPCMenuRemoveNpcOverlay);
	ptUnit->dwFlags0 |= CUNITFLAG_02;
	QuestRecordCopyAndSweep_g9(sgUIState.dwPlayerQuestRecord, pbArg3, 96, 0);
	UINPCMenuInitMenuLines();
	MsgSendCommandTwoDwords(47, bUnitType, dwUnitId);
	GameButtonsRelease();
	if (sgUIState.field_00)
	{
		sgUIState.fText = 1;
		sgUIState.fNpc = TRUE;
		sgUIState.dwNpcId = ptUnit->dwId;
		sgUIState.dwNpcClass = ptUnit->dwClassId;
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		return;
	}
	hTextList = UITextGetTextList();
#line 3517
	D2ASSERT(hTextList != NULL);
	wText = TextListFindOpeningTextId_xs(hTextList, 0);
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId);
	if (ptMonStats->bInteract)
		UnitSetModeFacingControlUnit(ptUnit);
	dwInventory = UnitGetPlayer()->ptInventory;
	if (INVENTORYGetCursorItem_nkc(dwInventory))
	{
		UINPCMenuSetActive(ptUnit);
		UINPCMenuEndInteractionForId(sgUIState.dwNpcId);
		UIChangeState(8, 1, 0);
		return;
	}
	sgUIState.wNumTextsShown = 0;
	if (wText != 65535)
	{
		UICloseOpenPanels(0, 0);
		sgUIState.wScrollText = wText;
		UITextBeginNpcScroll(ptUnit, wText, 1);
		UINPCMenuAddTextShown(wText);
		sgUIState.wFollowUpText = UINPCMenuFindFollowUpText(wText);
		MsgSendCommandTwoDwords(49, ptUnit->dwId, wText);
		sgUIState.fText = 1;
		UITextSetDoneCallback(UINPCMenuOnFirstTextDone, 0);
		UINPCMenuSetActive(ptUnit);
		sgUIState.dwTradeKind = 0;
		return;
	}
	wText = TextListFindFallbackTextId_uyb(hTextList, 0);
	UnitTurnControlUnitToUnit(ptUnit);
	if (ptUnit->ptPath)
		PathClearSteps_cw9(ptUnit->ptPath);
	if (wText != 65535)
	{
		UIInvClearDescAndSelection();
		UICloseOpenPanels(0, 0);
		sgUIState.wScrollText = wText;
		sgUIState.wFollowUpText = UINPCMenuFindFollowUpText(wText);
		UINPCMenuStartTalk(ptUnit);
	}
	else if (ptMonStats->bInteract)
	{
		if (UINPCMenuTestClassSkipsMenu(ptUnit->dwClassId))
		{
			sgUIState.fNpc = TRUE;
			sgUIState.dwNpcId = ptUnit->dwId;
			sgUIState.dwNpcClass = ptUnit->dwClassId;
			UINPCMenuEndInteractionForId(sgUIState.dwNpcId);
			UIChangeState(8, 1, 0);
			return;
		}
		UIInvClearDescAndSelection();
		UICloseOpenPanels(0, 0);
		UINPCMenuOpenForUnit(ptUnit, 0);
	}
	else
	{
		UINPCMenuEndInteractionForId(sgUIState.dwNpcId);
		UIChangeState(8, 1, 0);
	}
	sgUIState.dwTradeKind = 0;
}

static BYTE __fastcall UINPCMenuTestClassSkipsMenu(DWORD dwClass)
{
	if (dwClass == 146 || dwClass == 266 || dwClass == 378 || dwClass == 251 || dwClass == 377 || dwClass == 331 || dwClass == 406 || dwClass == 408)
		return 1;
	return 0;
}

static BOOL __fastcall UINPCMenuOnFirstTextDone(DWORD dwContext, BOOL fByInput, DWORD dwButtonDown)
{
	UNIT *ptNpc;
	int nMenu;
	int i;
	DWORD dwClass;

	sgUIState.wFollowUpText = UINPCMenuFindFollowUpText(sgUIState.wScrollText);
	if (sgUIState.wScrollText == 593)
		SoundInstCreateOrReuse(230, NULL, 0, 0, 0);
	if (sgUIState.wScrollText == 538)
		SoundInstCreateOrReuse(226, NULL, 0, 0, 0);
	if (sgUIState.fText == 1)
	{
		if (sgUIState.wFollowUpText != 65535 && UINPCMenuGetActive())
		{
			sgUIState.wChosenText = sgUIState.wFollowUpText;
			UITextBeginNpcScroll(UINPCMenuGetActive(), sgUIState.wChosenText, 1);
			UINPCMenuAddTextShown(sgUIState.wChosenText);
			UITextSetDoneCallback(UINPCMenuOnFirstTextDone, 0);
			sgUIState.wScrollText = sgUIState.wChosenText;
			MsgSendCommandTwoDwords(49, sgUIState.dwNpcId, sgUIState.wChosenText);
			sgUIState.wFollowUpText = UINPCMenuFindFollowUpText(sgUIState.wChosenText);
			return TRUE;
		}
		UINPCMenuClearTextDone(0);
		if (!(ptNpc = UINPCMenuGetActive()))
			nMenu = -1;
		else
		{
			dwClass = ptNpc->dwClassId;
			for (i = 0; i < sgnNpcMenus; i++)
				if (sgatNpcMenus[i].dwClass == dwClass)
				{
					nMenu = i;
					goto found;
				}
			nMenu = 0;
		}
	found:
		if ((!fByInput || !dwButtonDown) && !UINPCMenuTestClassSkipsMenu(sgUIState.dwNpcClass) && nMenu >= 0 && UINPCMenuGetActive() && nMenu < sgnNpcMenus && sgatNpcMenus[nMenu].bOpenAfterText)
		{
			sgUIState.CurrentState = 1;
			if (UINPCMenuGetActive())
			{
				UINPCMenuOpenForUnit(UINPCMenuGetActive(), 1);
				return TRUE;
			}
			UINPCMenuEndInteraction();
			return FALSE;
		}
		UINPCMenuEndInteraction();
		return FALSE;
	}
	UINPCMenuClearTextDone(dwContext);
	sgUIState.wScrollText = 65535;
	UINPCMenuCreateInterrupt();
	return FALSE;
}

static BYTE __fastcall UINPCMenuTestTextNotShown(WORD wString)
{
	int i;

	for (i = 0; i < (int)sgUIState.wNumTextsShown; i++)
	{
		if (sgUIState.awTextsShown[i] == wString)
			return 0;
	}
	return 1;
}

static int __fastcall UINPCMenuFindRecordIndex(void)
{
	int i = 0;
	BOOL fFound = FALSE;

	while (i < sgnNpcRecords && !fFound)
	{
		if (sgatNpcRecords[i].dwClass == sgUIState.dwNpcClass)
			fFound = TRUE;
		else
			i++;
	}
	if (fFound == TRUE)
		return i;
	return 0;
}

static void __fastcall UINPCMenuCutToOneLine(int nMenu)
{
	sgatNpcMenus[nMenu].nItems = 2;
	sgatNpcMenus[nMenu].awString[2] = 0;
	sgatNpcMenus[nMenu].apfn[2] = NULL;
}

static void __fastcall UINPCMenuCutToTwoLines(int nMenu)
{
	sgatNpcMenus[nMenu].nItems = 3;
	sgatNpcMenus[nMenu].awString[3] = 0;
	sgatNpcMenus[nMenu].apfn[3] = NULL;
}

static void __fastcall UINPCMenuAddIdentifyLine(int nMenu)
{
	sgatNpcMenus[nMenu].nItems = 3;
	sgatNpcMenus[nMenu].awString[2] = 4020;
	sgatNpcMenus[nMenu].apfn[2] = UINPCMenuOnIdentify;
}

static DWORD UINPCMenuSeedRand(DWORD *ptSeed, DWORD nMax)
{
	return SeedRand_0fv(ptSeed, nMax);
}

static WORD UINPCMenuToLower(WORD wChar)
{
	if (wChar < 256)
		return ((WORD *)D2LangUnicode_toLowerTable)[wChar];
	return wChar;
}

static void __fastcall UINPCMenuCreateInterrupt(void)
{

	WORD awString[5];
	GAMECOORD tPos;

	int nLeft, nTop, nRight, nBottom;
	int nViewX, nViewY;
	int i;
	int nLength;
	int nString;

	if (!UINPCMenuGetActive())
	{
		UINPCMenuEndInteraction();
		return;
	}
#line 2833
	D2ASSERT(sgUIState.hDialogInterrupt == NULL);
	UINPCMenuGetDialogPos(&tPos);
	sgUIState.hDialogInterrupt = UIDialogCreateWithFrame(tPos.dwX, tPos.dwY, UINPCMenuOnInterruptCancel, UINPCMenuOnInterruptOutside, 0, 0, 1, 0, 0, 0, 1);
	UIDialogSetHighlightMode(sgUIState.hDialogInterrupt, 1);
	Unicode wszName[80];
	Unicode::strcpy(wszName, UnitGetName(UINPCMenuGetActive()));
	nLength = UINPCMenuNameLength(wszName);
	for (i = 0; i < nLength; i++)
	{
		wszName[i].wChar = UINPCMenuToLower(wszName[i].wChar);
	}
	UIDialogAddLine(sgUIState.hDialogInterrupt, (const WCHAR *)wszName, 21, 0, 4, 1, NULL, FALSE);
	sgUIState.CurrentState = 1;
	awString[0] = 3386;
	awString[1] = 3387;
	awString[2] = 3388;
	awString[3] = 3389;
	awString[4] = 3390;
	nString = UINPCMenuSeedRand(&UnitGetPlayer()->tSeed, 5);
	UIDialogAddLine(sgUIState.hDialogInterrupt, (const WCHAR *)D2LangStrGetStringByIndex(awString[nString]), 15, 0, 0, 1, UINPCMenuOnNews, TRUE);
	UIDialogAddLine(sgUIState.hDialogInterrupt, (const WCHAR *)D2LangStrGetStringByIndex(4142), 15, 0, 0, 1, UINPCMenuOnInterruptCancel, TRUE);
	UIDialogSetHighlightLine(sgUIState.hDialogInterrupt, 1);
}

static BOOL __fastcall UINPCMenuOnInterruptCancel(void)
{
	if (sgUIState.hDialogInterrupt)
	{
		UIDialogDestroy(sgUIState.hDialogInterrupt);
		sgUIState.hDialogInterrupt = NULL;
		MsgSendCommandTwoDwords(49, sgUIState.dwNpcId, sgUIState.wScrollText);
	}
	UINPCMenuEndInteraction();
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnInterruptOutside(void)
{
	if (sgUIState.hDialogInterrupt)
	{
		UIDialogDestroy(sgUIState.hDialogInterrupt);
		sgUIState.hDialogInterrupt = NULL;
		MsgSendCommandTwoDwords(49, sgUIState.dwNpcId, sgUIState.wScrollText);
	}
	UINPCMenuEndInteraction();
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnNews(void)
{
	if (sgUIState.hDialogInterrupt)
	{
		UIDialogDestroy(sgUIState.hDialogInterrupt);
		sgUIState.hDialogInterrupt = NULL;
	}
	if (!UINPCMenuGetActive())
	{
		UINPCMenuEndInteraction();
		return TRUE;
	}
	UITextBeginNpcScroll(UINPCMenuGetActive(), sgUIState.wScrollText, 0);
	UINPCMenuAddTextShown(sgUIState.wScrollText);
	if (sgUIState.wFollowUpText == 65535)
		sgUIState.CurrentState = 0;
	else
		UINPCMenuSetFirstTextDone();
	MsgSendCommandTwoDwords(49, sgUIState.dwNpcId, sgUIState.wScrollText);
	return TRUE;
}

static void __fastcall UINPCMenuOpenForUnit(UNIT *ptUnit, DWORD dwAfterText)
{
	DWORD dwClass;
	DWORD dwSound;
	DWORD dwKind;
	int nRecords;
	int i;

	GameButtonsRelease();
	if (!ptUnit)
	{
		UINPCMenuEndInteraction();
		return;
	}
	sgUIState.CurrentState = 1;
	sgUIState.Transaction = 0;
	sgUIState.dwPlayerGold = StatsUnitGetValue_8t(UnitGetPlayer(), 14);
	UICloseOpenPanels(0, 0);
	if (!dwAfterText)
	{
		if (ptUnit == UINPCMenuGetActive())
			return;
		if (UINPCMenuGetActive())
		{
			UINPCMenuEndInteraction();
			return;
		}
	}
	else if (ptUnit != UINPCMenuGetActive())
	{
#line 2990
		ErrorManagerLog("log at %d %s\n", __LINE__, D2_THIS_FILE);
	}
	UINPCMenuSetActive(ptUnit);
	ptUnit->dwFlags0 &= ~CUNITFLAG_02;
	dwClass = ptUnit->dwClassId;
	UINPCMenuAddClassLines(dwClass, UINPCMenuGetFirstQuestRecord(), sgtNpcMenuLines.atLines100fc028, sgtNpcMenuLines.nLines100fc028[0]);
	UINPCMenuStopSound();
	if (StatsUnitGetValue_8t(UnitGetPlayer(), 12) >= 8)
	{
		sgatNpcMenus[11].nItems = 3;
		sgatNpcMenus[11].apfn[1] = UINPCMenuOnHire;
		sgatNpcMenus[11].awString[1] = 3397;
	}
	if (!UINPCMenuOpenPanel())
	{
		sgUIState.CurrentState = 0;
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		MsgSendCommandTwoDwords(48, 1, ptUnit->dwId);
		sgUIState.fNpc = FALSE;
		UINPCMenuDropItemsStopSpeech(ptUnit->dwId);
		return;
	}
	UINPCMenuCreateMainMenu();
	if (dwAfterText)
		return;
	dwKind = 0;
	nRecords = sgnNpcRecords;
	for (i = 0; i < nRecords; i++)
	{
		if (sgatNpcRecords[i].dwClass == dwClass)
		{
			if (sgatNpcRecords[i].field_12 == 1)
			{
				sgatNpcRecords[i].field_12 = 0;
				dwKind = 2;
			}
			if (sgatNpcRecords[i].bGreetingDue != 1)
				return;
			sgatNpcRecords[i].bGreetingDue = 0;
			break;
		}
	}
	dwSound = NpcChooseSound(ptUnit, dwKind);
	if (!dwSound)
		return;
	UnitSndRemoveSkillSounds(ptUnit);
	sgUIState.dwSound = SoundInstCreateOrReuse(dwSound, UnitGetPlayer(), 0, 1, 0);
	if (dwKind == 2)
	{
		MsgSendCommandWord(77, (WORD)dwClass);
		sgUIState.fSound = TRUE;
		return;
	}
	sgUIState.dwSound = 0;
}

static void __fastcall UINPCMenuCancelTalk(void)
{
	DWORD dwNpcId;

	sgUIState.CurrentState = 0;
	UIInvClearDescAndSelection();
	dwNpcId = sgUIState.dwNpcId;
	UINPCMenuEndInteractionForId(dwNpcId);
	UIChangeState(8, 1, 0);
}

static BOOL __fastcall UINPCMenuAddClassLines(DWORD dwClass, DWORD dwRecord, const NPCMENULINE *ptLines, int nLines)
{
	BOOL fResult = TRUE;
	int i;

	for (i = 0; i < nLines; i++)
	{
		if (ptLines[i].dwClass == dwClass)
		{
			if (ptLines[i].fSet)
			{
				if (StepTestGridBit_u70(dwRecord, ptLines[i].dwQuest, ptLines[i].dwQuestFlag))
					fResult = ptLines[i].pfn();
			}
			else
			{
				if (!StepTestGridBit_u70(dwRecord, ptLines[i].dwQuest, ptLines[i].dwQuestFlag))
					fResult = ptLines[i].pfn();
			}
		}
	}
	return fResult;
}

void __fastcall UINPCMenuSetTradePageRefresh(UNIT *hUnit)
{
	UIInvSetNPCPageRefresh(hUnit);
}

void __fastcall UINPCMenuClosePanelAndEnd(void)
{
	UIChangeState(12, 1, 0);
	UINPCMenuCancelTalk();
}

void __fastcall UINPCMenuStopInteraction(void)
{
	int nState;

	nState = sgUIState.CurrentState;
	if (nState == 1)
	{
		sgUIState.fText = 0;
		UINPCMenuEndInteraction();
	}
	else if (nState >= 3 && nState <= 6)
	{
		UINPCMenuClosePanelAndEnd();
		UIInvClearModeAndPoint();
	}
	else if (nState == 7)
		UIUseItemCancel();
	else if (sgUIState.fText)
	{
		sgUIState.fText = 0;
		UINPCMenuEndInteraction();
	}
	UINPCMenuCloseDialogs();
}

static BOOL UINPCMenuTestRepairable(UNIT *hItem)
{
	DWORD dwMax;

	if (ITEMSGetType_4qv(hItem) == 4 || !ITEMSTestRepairable_nd0(hItem))
		return FALSE;
	dwMax = StatsUnitCalcMaxDurability_0a(hItem);
	if (!dwMax || (DWORD)StatsUnitGetValue_8t(hItem, 72) == dwMax)
		return FALSE;
	return TRUE;
}

static BOOL UINPCMenuTestNotIdentifiable(UNIT *hItem)
{
	if (ITEMSGetType_4qv(hItem) == 4 || ITEMSDataTestFlags_z4(hItem, 16) == 1 || ITEMSGetTypeQuest_qd(hItem))
		return TRUE;
	return !ITEMSTestTypeIdentifiable_qzy0(ITEMSGetType_4qv(hItem));
}

BOOL __fastcall UINPCMenuStartTransaction(UNIT *ptPlayer, UNIT *hItem, BOOL fOwn, int nX, int nY, DWORD dwFromGrid)
{
	DWORD dwMax;
	DWORD dwKind;
	DWORD dwInventory;

	if (ITEMSGetType_4qv(hItem) == 4)
		return FALSE;
	if (dwFromGrid && GetTickCount() - sgNpcMenuTrade.dwSendTick < 500)
		return FALSE;
	sgUIState.field_e3 = (DWORD)nX;
	sgUIState.field_e7 = (DWORD)nY;
	if (fOwn == 1)
	{
		switch (UINPCMenuGetActive()->dwClassId)
		{
		case 154:
		case 178:
		case 253:
		case 257:
			if (UIInvTestRepairMode())
			{
				if (!UINPCMenuTestRepairable(hItem))
					return FALSE;
				sgUIState.Transaction = 3;
				sgUIState.dwPrice = ITEMSGetPrice_dmz(hItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, UINPCMenuGetActive()->dwClassId, 3);
				break;
			}
			sgUIState.dwPrice = ITEMSGetPrice_dmz(hItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, UINPCMenuGetActive()->dwClassId, 1);
			if (!ITEMSTestSellable_i2w(hItem))
				return FALSE;
			sgUIState.Transaction = 2;
			break;
		case 147:
		case 148:
		case 177:
		case 199:
		case 202:
		case 246:
		case 252:
		case 254:
		case 255:
		case 405:
			sgUIState.dwPrice = ITEMSGetPrice_dmz(hItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, UINPCMenuGetActive()->dwClassId, 1);
			if (!ITEMSTestSellable_i2w(hItem))
				return FALSE;
			sgUIState.Transaction = 2;
			break;
		case 244:
		case 245:
		case 265:
			if (UINPCMenuTestNotIdentifiable(hItem) == TRUE)
				return FALSE;
			sgUIState.Transaction = 4;
			break;
		default:
			return FALSE;
		}
	}
	else
	{
		dwInventory = UnitGetPlayer()->ptInventory;
		if (INVENTORYGetCursorItem_nkc(dwInventory))
			return FALSE;
		sgUIState.Transaction = 1;
		dwKind = 0;
		if (sgUIState.dwTradeKind)
			dwKind = 2;
		sgUIState.dwPrice = ITEMSGetPrice_dmz(hItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, UINPCMenuGetActive()->dwClassId, dwKind);
	}
	sgNpcMenuTrade.bHasItem = 1;
	sgNpcMenuTrade.dwItemId = hItem->dwId;
	sgNpcMenuTrade.dwItemClassId = hItem->dwClassId;
	SelectSetUnitHeld(NULL);
	if ((sgUIState.Transaction == 2 && dwFromGrid) || (sgUIState.Transaction == 1 && dwFromGrid))
	{
		UINPCMenuSendTransaction(TRUE);
		return TRUE;
	}
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	sgUIState.CurrentState = 4;
	UINPCMenuCreateConfirm();
	return TRUE;
}
static void __fastcall UINPCMenuSendTransaction(BOOL fArg)
{
	GAMECOORD tPos;
	RECT tView;
	int nLeft, nTop, nRight, nBottom;
	int nViewX, nViewY;
	UNIT *hItem;
	DWORD dwStat;
	DWORD dwWord;
	DWORD dwInventory;
	WORD wWord;
	BYTE bCmd;

	if (!sgNpcMenuTrade.bHasItem)
	{
#line 3677
		ErrorManagerLog("Error at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		UIInvEndBuySellVerify();
		return;
	}
	switch (sgUIState.Transaction)
	{
	case 1:
		bCmd = 50;
		break;
	case 2:
		bCmd = 51;
		break;
	case 3:
		bCmd = 53;
		SoundInstCreateOrReuse(13, NULL, 0, 0, 0);
		break;
	default:
		sgUIState.CurrentState = 3;
		UIInvEndBuySellVerify();
		return;
	}
	sgUIState.dwItemAnswerPending = 0;
	hItem = UnitGetFromId(sgNpcMenuTrade.dwItemId, UNIT_ITEM);
	if (hItem)
	{
	wWord = (WORD)hItem->dwMode;
	if (sgUIState.Transaction == 2)
	{
		dwInventory = ((UNIT *)sgdwNpcMenu1013dfd0)->ptInventory;
		sgUIState.dwSoldFromCursor = INVENTORYGetCursorItem_nkc(dwInventory) == (DWORD)hItem;
	}
	if (fArg)
		UIInvSetBuySellWaiting();
	else
		UIInvSetBuySellWaitingChecked();
	sgUIState.CurrentState = 5;
	sgNpcMenuTrade.dwSendTick = GetTickCount();
	if (bCmd == 50)
	{
		if (sgUIState.dwTradeKind)
			dwWord = ((DWORD)wWord << 16) | 2;
		else
			dwWord = (DWORD)wWord << 16;
		MsgSendCommandFourDwords(50, sgUIState.dwNpcId, sgNpcMenuTrade.dwItemId, dwWord, sgUIState.dwPrice);
		sgUIState.dwBoughtItemSound = ItemGetSound(hItem);
	}
	else if (bCmd == 53)
	{
		dwStat = StatsUnitGetValue_8t(hItem, 72);
		MsgSendCommandFourDwords(bCmd, sgUIState.dwNpcId, sgNpcMenuTrade.dwItemId, wWord, dwStat);
	}
	else
		MsgSendCommandFourDwords(bCmd, sgUIState.dwNpcId, sgNpcMenuTrade.dwItemId, wWord, sgUIState.dwPrice);
#line 3798
	D2ASSERT(sgUIState.hDialogWaiting == NULL);
	UINPCMenuGetDialogPos(&tPos);
	sgUIState.hDialogWaiting = UIDialogCreateWithFrame(tPos.dwX, tPos.dwY, UINPCMenuOnWaitingCancel, 0, 0, 0, 1, 0, 0, 0, 1);
	sgUIState.dwWaitLimitTick = GetTickCount() + 60000;
	sgUIState.dwWaitEndTick = 0;
	UIDialogSetHighlightMode(sgUIState.hDialogWaiting, 0);
	UIDialogAddLine(sgUIState.hDialogWaiting, (const WCHAR *)D2LangStrGetStringByIndex(3353), 15, 0, 0, 1, NULL, FALSE);
	}
	else
	{
		sgUIState.CurrentState = 3;
		UIInvRestoreNPCModeNotify();
		ErrorManagerLog("buy cancelled for non existant item?");
		sgNpcMenuTrade.dwCancelTick = GetTickCount();
		sgNpcMenuTrade.dwNumCancelled++;
		sgNpcMenuTrade.bHasItem = 0;
	}
}

static inline void UINPCMenuItemAnswered(DWORD dwItemId, BYTE bKind)
{
	DWORD dwTick;
	DWORD dwCount;
	DIALOG *hDialog;

	if (!sgUIState.dwItemAnswerPending || sgUIState.tCmd.bResult != bKind || dwItemId != sgUIState.tCmd.dwItemId)
		return;
	dwTick = GetTickCount();
	if (dwTick - sgNpcMenuTrade.dwCancelTick > 1000)
		dwTick += 100;
	else
	{
		dwCount = sgNpcMenuTrade.dwNumCancelled;
		if (dwCount >= 10)
			dwCount = 10;
		dwTick += (dwCount * 5 + 150) * 100;
	}
	sgUIState.dwWaitEndTick = dwTick;
	sgUIState.dwItemAnswerPending = 0;
	if (!sgNpcMenuTrade.bHasItem)
	{
#line 3990
		ErrorManagerLog("got overlapping item msgs at line %d of file %s\n", __LINE__, D2_THIS_FILE);
	}
	sgNpcMenuTrade.bHasItem = 0;
	sgNpcMenuTrade.dwItemClassId = 0;
	sgNpcMenuTrade.dwItemId = 0;
	if (GameGetGameType())
		return;
	hDialog = sgUIState.hDialogWaiting;
	if (hDialog)
	{
		UIDialogDestroy(hDialog);
		sgUIState.hDialogWaiting = NULL;
	}
	UINPCMenuEndWaiting();
	SelectClear();
}

void __fastcall UINPCMenuOnCursorItemFreed(DWORD dwItemId)
{
	UINPCMenuItemAnswered(dwItemId, 1);
}

void __fastcall UINPCMenuOnGridItemLeft(DWORD dwItemId)
{
	UINPCMenuItemAnswered(dwItemId, 1);
}

void __fastcall UINPCMenuOnBodyItemLeft(DWORD dwItemId)
{
	UINPCMenuItemAnswered(dwItemId, 1);
}

void __fastcall UINPCMenuOnBodyItemPut(DWORD dwItemId)
{
	UINPCMenuItemAnswered(dwItemId, 0);
}

void __fastcall UINPCMenuOnGridItemPut(DWORD dwItemId)
{
	UINPCMenuItemAnswered(dwItemId, 0);
}

void __fastcall UINPCMenuOnBeltItemPut(DWORD dwItemId)
{
	UINPCMenuItemAnswered(dwItemId, 0);
}

void __fastcall UINPCMenuOnNpcItemRemoved(DWORD dwItemId)
{
	UNIT *ptSelected;

	ptSelected = SelectFindSelectedUnit();
	if (!ptSelected)
		return;
	if (!UINPCMenuGetActive())
		return;
	if (ptSelected->eType != UNIT_ITEM || ptSelected->dwId != dwItemId)
		return;
	SelectClear();
	UIInvClearDescAndSelection();
}

static void __fastcall UINPCMenuOnHireResult(void)
{
	DWORD dwClass;
	BYTE bResult;
	WORD wString;

	if (sgUIState.hDialogWaiting)
	{
		UIDialogDestroy(sgUIState.hDialogWaiting);
		sgUIState.hDialogWaiting = NULL;
	}
	bResult = sgUIState.tCmd.bResult;
	if (bResult == 5 || bResult == 6 || bResult == 3)
	{
		if (bResult == 5)
			PartySetIconsShown();
		dwClass = UINPCMenuGetActive()->dwClassId;
		if (dwClass >= 244 && (dwClass <= 246 || dwClass == 265))
		{
			sgatNpcMenus[16].nItems = 2;
			sgatNpcMenus[17].nItems = 2;
			sgatNpcMenus[18].nItems = 2;
			sgatNpcMenus[19].nItems = 2;
		}
		UINPCMenuCreateMainMenu();
		return;
	}
	switch (bResult)
	{
	case 15:
		wString = 3363;
		break;
	case 16:
		wString = 3357;
		break;
	case 12:
		wString = 3362;
		break;
	case 10:
		wString = 3356;
		break;
	case 11:
		if (sgUIState.fNpc)
		{
			UNIT * volatile ptDummy = UnitGetFromId(sgUIState.dwNpcId, UNIT_MONSTER);
		}
		wString = 3360;
		break;
	case 7:
	case 8:
		wString = 3358;
		break;
	default:
		wString = 3361;
		break;
	}
	sgUIState.CurrentState = 12;
#line 4368
	D2ASSERT(sgUIState.hDialogResults == NULL);
	sgUIState.hDialogResults = UIDialogCreateWithFrame(CursorGetX(), CursorGetY(), UINPCMenuOnResultsContinue, 0, 0, 1, 1, 0, 0, 0, 1);
	UIDialogSetHighlightMode(sgUIState.hDialogResults, 1);
	UIDialogAddLine(sgUIState.hDialogResults, (const WCHAR *)D2LangStrGetStringByIndex(wString), 21, 0, 1, 1, NULL, FALSE);
	UIDialogAddLine(sgUIState.hDialogResults, (const WCHAR *)D2LangStrGetStringByIndex(3403), 15, 0, 0, 1, UINPCMenuOnResultsContinue, TRUE);
}

BOOL __fastcall UINPCMenuFormatItemPrice(UNIT *ptItem, DWORD dwOwn, DWORD *pdwValue, WORD *pwszOut, int nMax)
{

	char szNumber[20];
	const WORD *pwszString;
	DWORD dwItemClass;
	DWORD dwClass;
	DWORD dwMax;
	DWORD dwKind;
	WORD wString;

	*pdwValue = 0;
	if (!ptItem)
		return FALSE;
	if (ITEMSGetType_4qv(ptItem) == 4)
		return FALSE;
	if (dwOwn)
	{
		dwItemClass = ptItem->dwClassId;
		if (!UINPCMenuGetActive())
			return FALSE;
		dwClass = UINPCMenuGetActive()->dwClassId;
		ItemTblsGetItemStats_wb2(dwItemClass);
		switch (dwClass)
		{
		case 147:
		case 148:
		case 177:
		case 199:
		case 202:
		case 246:
		case 252:
		case 254:
		case 255:
		case 405:
			if (!ITEMSTestSellable_i2w(ptItem))
				return FALSE;
			*pdwValue = ITEMSGetPrice_dmz(ptItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, UINPCMenuGetActive()->dwClassId, 1);
			wString = 3331;
			break;
		case 244:
		case 245:
		case 265:
			if (UINPCMenuTestNotIdentifiable(ptItem) == TRUE)
			{
				*(DWORD *)pwszOut = 0;
				return TRUE;
			}
			*pdwValue = StepTestGridBit_u70(sgUIState.dwPlayerQuestRecord, 4, 0) ? 0 : 100;
			wString = 3332;
			break;
		case 154:
		case 178:
		case 253:
		case 257:
			if (UIInvTestRepairMode())
			{
				if (!ITEMSDataTestFlags_z4(ptItem, 16))
				{
					D2LangUnicodestrcat(pwszOut, (const WORD *)D2LangStrGetStringByIndex(4022));
					UIPrependColorCode(pwszOut, 1);
					return TRUE;
				}
				if (!UINPCMenuTestRepairable(ptItem))
					return FALSE;
				*pdwValue = ITEMSGetPrice_dmz(ptItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, UINPCMenuGetActive()->dwClassId, 3);
				wString = 3330;
				break;
			}
			if (!ITEMSTestSellable_i2w(ptItem))
				return FALSE;
			*pdwValue = ITEMSGetPrice_dmz(ptItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, UINPCMenuGetActive()->dwClassId, 1);
			wString = 3331;
			break;
		default:
			return FALSE;
		}
	}
	else
	{
		dwKind = 0;
		if (sgUIState.dwTradeKind)
			dwKind = 2;
		*pdwValue = ITEMSGetPrice_dmz(ptItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, UINPCMenuGetActive()->dwClassId, dwKind);
		wString = 3329;
	}
	pwszString = (const WORD *)D2LangStrGetStringByIndex(wString);
	if (D2LangUnicodestrlen(pwszString) + 10 > nMax)
		return FALSE;
	D2LangUnicodestrcpy(pwszOut, pwszString);
	Unicode wszNumber[20];
	wsprintfA(szNumber, "%d", *pdwValue);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 19);
	D2LangUnicodestrcat(pwszOut, wszNumber);
	return TRUE;
}
BOOL __fastcall UINPCMenuTestStateSet(void)
{
	return sgUIState.CurrentState != 0;
}
static void __fastcall UINPCMenuCreateConfirm(void)
{
	char szPrice[12];
	DWORD dwPrice;
	UNIT *hItem;
	BOOL fOwn;
	BOOL fTrade = TRUE;
	int nLength;
	int i;

#line 4624
	D2ASSERT(sgUIState.hDialogConfirm == NULL);
	sgUIState.CurrentState = UIStateGraphicVerifyingAction;
	sgUIState.hDialogConfirm = UIDialogCreateWithFrame(CursorGetX(), CursorGetY(), UINPCMenuOnConfirmNo, 0, 0, 1, 1, 0, 0, 0, 1);

	UIDialogSetHighlightMode(sgUIState.hDialogConfirm, 1);
	switch (sgUIState.Transaction)
	{
	case 1:
		UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)D2LangStrGetStringByIndex(3348), 21, 0, 4, 1, NULL, FALSE);
		fOwn = FALSE;
		break;
	case 2:
		UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)D2LangStrGetStringByIndex(3347), 21, 0, 4, 1, NULL, FALSE);
		fOwn = TRUE;
		break;
	case 3:
		fOwn = TRUE;
		UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)D2LangStrGetStringByIndex(3351), 21, 0, 4, 1, NULL, FALSE);
		break;
	case 4:
		fOwn = TRUE;
		UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)D2LangStrGetStringByIndex(3350), 21, 0, 4, 1, NULL, FALSE);
		break;
	case 5:
		UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)D2LangStrGetStringByIndex(3352), 21, 0, 4, 1, NULL, FALSE);
		fTrade = FALSE;
		break;
	default:
#line 4677
		D2ASSERT(0);
		return;
	}
	if (fTrade)
	{
	if (!sgNpcMenuTrade.bHasItem)
	{
#line 4685
		ErrorManagerLog("Error at line %d of file %s\n", __LINE__, D2_THIS_FILE);
	}
	hItem = UnitGetFromId(sgNpcMenuTrade.dwItemId, UNIT_ITEM);
	if (!hItem)
		return;
	{
		Unicode wszName[192];
		UIInvWriteItemName(hItem, (WORD *)wszName, 191);
		nLength = D2LangUnicodestrlen(wszName);
		i = 0;
		while (1)
		{
			if (i >= nLength)
				break;
			if (wszName[i].wChar == 10)
			{
				wszName[i] = 0;
				break;
			}
			i++;
		}
		UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)wszName, 15, 0, 4, 1, UINPCMenuOnConfirmYes, FALSE);
		sgNpcMenuTrade.wszText[0] = 0;
		UINPCMenuFormatItemPrice(hItem, (DWORD)fOwn, &dwPrice, (WORD *)sgNpcMenuTrade.wszText, 40);
		Unicode wszPrice[10];
		wsprintfA(szPrice, "%d", dwPrice);
		D2LangUnicodewin2Unicode(wszPrice, szPrice, 9);
		D2LangUnicodestrcpy(sgNpcMenuTrade.wszText, wszPrice);
		UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)D2LangStrGetStringByIndex(3346), 15, 0, 4, 1, UINPCMenuOnConfirmYes, FALSE);
		UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)sgNpcMenuTrade.wszText, 15, 0, 4, 1, UINPCMenuOnConfirmYes, FALSE);
	}
	}
	UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)D2LangStrGetStringByIndex(3344), 15, 0, 0, 1, UINPCMenuOnConfirmYes, TRUE);
	UIDialogAddLine(sgUIState.hDialogConfirm, (const WCHAR *)D2LangStrGetStringByIndex(3345), 15, 0, 0, 1, UINPCMenuOnConfirmNo, TRUE);
}

static BOOL __fastcall UINPCMenuOnConfirmYes(void)
{
	if (sgUIState.Transaction == 5)
	{
		if (sgUIState.hDialogConfirm)
		{
			UIDialogDestroy(sgUIState.hDialogConfirm);
			sgUIState.hDialogConfirm = NULL;
		}
		UINPCMenuSendHireRequest();
		return TRUE;
	}
	if (sgUIState.CurrentState == UIStateGraphicVerifyingAction)
	{
		if (sgUIState.hDialogConfirm)
		{
			UIDialogDestroy(sgUIState.hDialogConfirm);
			sgUIState.hDialogConfirm = NULL;
		}
		UINPCMenuSendTransaction(FALSE);
		return TRUE;
	}
	SelectClear();
#line 4590
	D2ASSERT(sgUIState.CurrentState != UIStateGraphicVerifyingAction);
	return TRUE;
}

static BOOL __fastcall UINPCMenuOnConfirmNo(void)
{
	UIDialogDestroy(sgUIState.hDialogConfirm);
	sgUIState.hDialogConfirm = NULL;
	if (sgUIState.Transaction == 5)
	{
		UINPCMenuOnHire();
		return TRUE;
	}
	UIInvEndBuySellVerify();
	sgUIState.CurrentState = 3;
	SelectClear();
	return TRUE;
}

DWORD __fastcall UINPCMenuGetActiveId(DWORD *pdwId)
{
	*pdwId = sgUIState.dwNpcId;
	return (DWORD)sgUIState.fNpc;
}

void __fastcall UINPCMenuEndInteractionForId(DWORD dwId)
{
	UNIT *ptNpc;

	if (UnitGetPlayer())
		UnitSndClearKeptCommand(UnitGetPlayer());
	UINPCMenuDropItemsStopSpeech(dwId);
	ptNpc = UnitGetFromId(dwId, UNIT_MONSTER);
	if (ptNpc)
		ptNpc->dwFlags0 |= CUNITFLAG_02;
	MsgSendCommandTwoDwords(48, 1, dwId);
	UITextEndScrollFreeList();
	UINPCMenuSetActive(NULL);
	UIChangeState(8, 1, 0);
	if (ptNpc)
	{
		MonsterSetDataFlag(CMonsterData(ptNpc), 8, 0);
		UnitSndChangeMode(ptNpc, 1);
	}
}

void __fastcall UINPCMenuAddHireListRow(SCMD_47 *ptCmd)
{
	UISTATEITEM *ptRow;
	int i;

	if (!ptCmd)
		return;
	for (i = 0; i < 10; i++)
	{
		if (!sgUIState.atItems[i].fUsed)
		{
			ptRow = &sgUIState.atItems[i];
			ptRow->wNameString = ptCmd->wNameString;
			ptRow->dwSeed = ptCmd->dwSeed;
			ptRow->fUsed = TRUE;
			return;
		}
	}
}

void __fastcall UINPCMenuClearHireListRows(void)
{
	int i;

	for (i = 0; i < 10; i++)
		sgUIState.atItems[i].fUsed = FALSE;
}

DWORD __fastcall UINPCMenuGetFirstQuestRecord(void)
{
	return sgUIState.dwPlayerQuestRecord;
}

DWORD __fastcall UINPCMenuGetSecondQuestRecord(void)
{
	return sgUIState.dwGameQuestRecord;
}

void __fastcall UINPCMenuResetState(void)
{
	char szPath[MAX_PATH];
	NPCRECORD *ptRecord;
	int nRecords;

	UINPCMenuShutdown();
	sgUIState.dwTradeKind = 0;
	memset(&sgUIState, 0, sizeof(sgUIState));
	sgUIState.dwPlayerQuestRecord = QuestRecordNew_12(0);
	sgUIState.dwGameQuestRecord = QuestRecordNew_12(0);
	sgUIState.CurrentState = 0;
	sprintf(szPath, "%s\\ui\\panel\\buysell", "DATA\\GLOBAL");
	sghNpcMenu1013dfcc = ArchiveLoadCel(szPath, 0);
	nRecords = sgnNpcRecords;
	sgNpcMenuTrade.dwNumCancelled = 0;
	sgNpcMenuTrade.bHasItem = 0;
	sgNpcMenuTrade.dwSendTick = 0;
	sgNpcMenuTrade.dwCancelTick = 0;
	sgUIState.bEntriesRolled = 0;
	if (nRecords > 0)
	{
		ptRecord = sgatNpcRecords;
		do
		{
			ptRecord->bEntrySaid = 0;
			ptRecord->field_12 = 0;
			ptRecord++;
		}
		while (--nRecords);
	}
}

void __fastcall UINPCMenuNothing(void)
{
}

void __fastcall UINPCMenuOnQuestRowShowParty(WORD wRow)
{
	int i;

	for (i = 0; i < 10; i++)
	{
		if (sgUIState.atItems[i].wNameString == wRow)
			break;
	}
	PartySetIconsShown();
}

void __fastcall UINPCMenuMarkUnitOfClassMode(UNIT *ptUnit)
{
	if (ptUnit->dwClassId == 318 && ptUnit->dwMode == 2)
		sgbNpcMenu1013dfd6 = 1;
}

void __fastcall UINPCMenuOnNpcHail(SCMD_7D *ptCmd)
{
	UNIT *ptUnit;

	ptUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (!ptUnit)
		return;
	if (ptUnit == UINPCMenuGetActive())
		return;
	GfxUnitAddOverlay(ptUnit, 72, 3, 0, 0, 0, 0, 0);
	if (ptUnit->dwClassId != 331)
		return;
	if (UINPCMenuGetActive())
		return;
	if (!sgUIState.dwPlayerQuestRecord)
		return;
	if (StepTestGridBit_u70(sgUIState.dwPlayerQuestRecord, 12, 8))
		return;
	if (StepTestGridBit_u70(sgUIState.dwPlayerQuestRecord, 12, 1))
		return;
	sgbNpcMenu1013dfd6 = 0;
	UnitWalkObjects(UINPCMenuMarkUnitOfClassMode);
	if (sgbNpcMenu1013dfd6)
		return;
	SoundInstCreateOrReuse(3140, ptUnit, 0, 0, 0);
}

void __fastcall UINPCMenuOnScrollTextEnd(DWORD dwUnitId)
{
	UNIT *ptNpc;

	if (dwUnitId != sgUIState.dwNpcId)
	{
#line 4945
		ErrorManagerLog(" different ids at line %d file %s\n", __LINE__, D2_THIS_FILE);
	}
	UINPCMenuEndInteractionForId(dwUnitId);
	ptNpc = UnitGetFromId(dwUnitId, UNIT_MONSTER);
	if (ptNpc)
		ptNpc->dwFlags0 |= CUNITFLAG_02;
}

BOOL __fastcall UINPCMenuTestMainMenuUp(void)
{
	if (UINPCMenuGetActive() && sgUIState.CurrentState == 1)
		return TRUE;
	return FALSE;
}

BOOL __fastcall UINPCMenuTestDialogUp(void)
{
	if (sgUIState.hDialogConfirm || sgUIState.hDialogResults || sgUIState.hDialogWaiting || sgUIState.hDialogMainMenu || sgUIState.hDialogTalkMenu || sgUIState.hDialogHireList || sgUIState.hDialogInterrupt)
		return TRUE;
	return FALSE;
}

DWORD __fastcall UINPCMenuIsGamble(void)
{
	return sgUIState.dwTradeKind;
}

void __fastcall UINPCMenuOnNpcGreeting(SCMD_84 *ptCmd)
{
	int nRecords;
	int i;
	int j;

	nRecords = sgnNpcRecords;
	for (i = 0; i < 12; i++)
	{
		if (ptCmd->awClass[i] == 410)
			continue;
		for (j = 0; j < nRecords; j++)
		{
			if (sgatNpcRecords[j].dwClass == ptCmd->awClass[i])
				sgatNpcRecords[j].field_12 = 1;
		}
	}
}

