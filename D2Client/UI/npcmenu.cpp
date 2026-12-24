#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\npcmenu.cpp"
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
 	DWORD		field_150;
 	DWORD		field_154;
 	DWORD		dwUpdateTick;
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
 	int		dwEntries;
 	int		dwEntry;
 	BYTE		bEntrySaid;
 	BYTE		field_12;
 	BYTE		field_13;
 	BYTE		bNoIntroduction;
 	BYTE		bGreetingDue;
};

struct NPCMENU
{
 	DWORD		dwClass;
 	int		nItems;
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

struct NPCMENUBLOCK
{
	NPCMENUTRADE NpcMenuTrade;
	BYTE field_65[3];
	union
	{
		UISTATE UIState;
		struct
		{
			BYTE field_00;
			BYTE fText;
			BYTE bEntriesRolled;
			BYTE gap_03[18];
			NPCRECORD *ptRecord;
			BYTE gap_19[238];
			DIALOG *hDialogTalkMenu;
		};
	};
	DWORD dwNpcMenu1013dfc8;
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

struct HIREOFFER
{
 	int			nId;
 	int			nLevel;
 	int			nLife;
 	int			nStrength;
 	int			nDexterity;
 	int			nCost;
 	int			nExperience;
 	int			nDefense;
 	int			nDamageMin;
 	int			nDamageMax;
 	int			nShare;
 	int			nResist;
 	int			nDescription;
 	BOOL		fValid;
 	WORD		wFlags;
};

#define HealPlayer			6
#define UIStateHealPlayer	8
#define UIStateGraphicVerifyingAction	4

static BOOL __fastcall UINPCMenuAddHireLine(void);
static BOOL __fastcall UINPCMenuAddGoEastLine(void);
static BOOL __fastcall UINPCMenuAddSailEastLine(void);
static BOOL __fastcall UINPCMenuAddImbueLine(void);
static BOOL __fastcall UINPCMenuAddSocketLine(void);
static BOOL __fastcall UINPCMenuAddPersonalizeLine(void);
static BOOL __fastcall UINPCMenuAddAct5HireLine(void);
static BOOL __fastcall UINPCMenuAddGoToAct5Line(void);
static struct
{
	NPCMENULINE atLines100fc028[8];
	int nLines100fc028[1];
} sgtNpcMenuLines =
{
	{
		{ 155, 6, 0, 1, UINPCMenuAddGoEastLine },
		{ 210, 14, 0, 1, UINPCMenuAddSailEastLine },
		{ 150, 2, 0, 1, UINPCMenuAddHireLine },
		{ 154, 3, 1, 1, UINPCMenuAddImbueLine },
		{ 511, 35, 1, 1, UINPCMenuAddSocketLine },
		{ 512, 38, 1, 1, UINPCMenuAddPersonalizeLine },
		{ 515, 36, 0, 1, UINPCMenuAddAct5HireLine },
		{ 367, 28, 0, 1, UINPCMenuAddGoToAct5Line },
	},
	{
		8,
	},
};
static WORD sgwNpcMenuHireName = 65535;

static NPCENTRY sgatNpcEntries6fbb4d08[12] =
{
	{ 24, 0, 1, 7, 7 },
	{ 25, 0, 1, 7, 0 },
	{ 26, 0, 1, 7, 0 },
	{ 27, 1, 0, 4, 7 },
	{ 28, 1, 0, 7, 7 },
	{ 29, 0, 1, 7, 7 },
	{ 30, 1, 0, 3, 7 },
	{ 31, 0, 1, 7, 7 },
	{ 32, 0, 1, 7, 7 },
	{ 33, 0, 1, 7, 7 },
	{ 34, 0, 1, 7, 7 },
	{ 35, 0, 1, 7, 7 },
};
static NPCENTRY sgatNpcEntries6fbb4dc0[11] =
{
	{ 0, 0, 1, 7, 7 },
	{ 1, 0, 1, 7, 3 },
	{ 2, 0, 1, 7, 3 },
	{ 3, 1, 1, 4, 7 },
	{ 4, 0, 1, 7, 7 },
	{ 5, 0, 1, 7, 7 },
	{ 6, 0, 1, 7, 7 },
	{ 7, 0, 1, 7, 7 },
	{ 8, 0, 1, 7, 7 },
	{ 9, 1, 0, 6, 7 },
	{ 10, 1, 0, 4, 7 },
};
static NPCENTRY sgatNpcEntries6fbb4e68[9] =
{
	{ 45, 0, 1, 7, 7 },
	{ 46, 0, 1, 7, 2 },
	{ 47, 0, 1, 7, 2 },
	{ 48, 1, 0, 4, 7 },
	{ 49, 0, 1, 7, 7 },
	{ 50, 0, 1, 7, 7 },
	{ 51, 0, 1, 7, 7 },
	{ 52, 1, 0, 6, 7 },
	{ 53, 0, 1, 7, 7 },
};
static NPCENTRY sgatNpcEntries6fbb4ef0[7] =
{
	{ 54, 0, 1, 7, 7 },
	{ 54, 0, 1, 7, 7 },
	{ 54, 0, 1, 7, 7 },
	{ 55, 0, 1, 7, 7 },
	{ 56, 0, 1, 7, 7 },
	{ 57, 0, 1, 7, 7 },
	{ 58, 0, 1, 7, 7 },
};
static NPCENTRY sgatNpcEntries6fbb4f60[7] =
{
	{ 297, 0, 1, 7, 7 },
	{ 297, 0, 1, 7, 7 },
	{ 297, 0, 1, 7, 7 },
	{ 298, 0, 1, 7, 7 },
	{ 299, 0, 1, 7, 7 },
	{ 300, 0, 1, 7, 7 },
	{ 301, 0, 1, 7, 7 },
};
static NPCENTRY sgatNpcEntries6fbb4fd0[8] =
{
	{ 458, 0, 1, 7, 7 },
	{ 458, 0, 1, 7, 7 },
	{ 459, 0, 1, 7, 7 },
	{ 460, 0, 1, 7, 7 },
	{ 461, 0, 1, 7, 7 },
	{ 462, 0, 1, 7, 7 },
	{ 463, 0, 1, 7, 7 },
	{ 464, 0, 1, 7, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5048[9] =
{
	{ 36, 0, 1, 7, 7 },
	{ 37, 0, 1, 7, 4 },
	{ 38, 0, 1, 7, 4 },
	{ 39, 1, 1, 4, 7 },
	{ 40, 0, 1, 7, 7 },
	{ 41, 0, 1, 7, 7 },
	{ 42, 0, 1, 7, 7 },
	{ 43, 0, 1, 7, 7 },
	{ 44, 0, 1, 7, 7 },
};
static NPCENTRY sgatNpcEntries6fbb50d0[13] =
{
	{ 11, 0, 1, 7, 7 },
	{ 12, 0, 1, 7, 1 },
	{ 13, 0, 1, 7, 1 },
	{ 14, 0, 1, 7, 7 },
	{ 15, 0, 1, 7, 7 },
	{ 16, 0, 1, 7, 7 },
	{ 17, 0, 1, 7, 7 },
	{ 18, 0, 1, 7, 7 },
	{ 19, 0, 1, 7, 7 },
	{ 20, 0, 1, 7, 7 },
	{ 21, 0, 1, 7, 7 },
	{ 22, 0, 1, 7, 7 },
	{ 23, 1, 0, 6, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5198[10] =
{
	{ 221, 0, 1, 15, 7 },
	{ 221, 0, 1, 15, 7 },
	{ 222, 0, 1, 15, 7 },
	{ 223, 0, 1, 15, 7 },
	{ 224, 1, 0, 11, 7 },
	{ 225, 0, 1, 15, 7 },
	{ 226, 0, 1, 15, 7 },
	{ 227, 0, 1, 15, 7 },
	{ 228, 0, 1, 15, 7 },
	{ 229, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5230[12] =
{
	{ 285, 0, 1, 15, 7 },
	{ 286, 0, 1, 15, 1 },
	{ 287, 0, 1, 15, 1 },
	{ 288, 0, 1, 15, 7 },
	{ 289, 0, 1, 15, 7 },
	{ 290, 1, 0, 13, 7 },
	{ 291, 0, 1, 15, 7 },
	{ 292, 0, 1, 15, 7 },
	{ 293, 0, 1, 15, 7 },
	{ 294, 1, 0, 14, 7 },
	{ 295, 1, 0, 11, 7 },
	{ 296, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb52e8[14] =
{
	{ 190, 0, 1, 15, 7 },
	{ 190, 0, 1, 15, 7 },
	{ 191, 0, 1, 15, 7 },
	{ 192, 1, 0, 11, 7 },
	{ 193, 0, 1, 15, 7 },
	{ 194, 0, 1, 15, 7 },
	{ 195, 0, 1, 15, 7 },
	{ 196, 0, 1, 15, 7 },
	{ 197, 0, 1, 15, 7 },
	{ 198, 0, 1, 15, 7 },
	{ 199, 1, 0, 14, 7 },
	{ 200, 0, 1, 15, 7 },
	{ 201, 0, 1, 15, 7 },
	{ 202, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb53c0[12] =
{
	{ 203, 0, 1, 15, 7 },
	{ 204, 0, 1, 15, 2 },
	{ 205, 0, 1, 15, 2 },
	{ 206, 0, 1, 15, 7 },
	{ 207, 0, 1, 15, 7 },
	{ 208, 1, 0, 11, 7 },
	{ 209, 1, 0, 9, 7 },
	{ 210, 1, 0, 11, 7 },
	{ 211, 0, 1, 15, 7 },
	{ 212, 0, 1, 15, 7 },
	{ 213, 0, 1, 15, 7 },
	{ 214, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5478[11] =
{
	{ 230, 0, 1, 15, 7 },
	{ 231, 0, 1, 15, 4 },
	{ 232, 0, 1, 15, 4 },
	{ 233, 1, 0, 11, 7 },
	{ 234, 0, 1, 15, 7 },
	{ 235, 0, 1, 15, 7 },
	{ 236, 0, 1, 15, 7 },
	{ 237, 0, 1, 15, 7 },
	{ 238, 1, 0, 11, 7 },
	{ 239, 0, 1, 15, 7 },
	{ 240, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5520[10] =
{
	{ 253, 0, 1, 15, 7 },
	{ 253, 0, 1, 15, 7 },
	{ 255, 1, 0, 9, 7 },
	{ 256, 1, 0, 9, 7 },
	{ 257, 0, 1, 15, 7 },
	{ 258, 1, 0, 11, 7 },
	{ 259, 0, 1, 15, 7 },
	{ 260, 0, 1, 15, 7 },
	{ 261, 1, 0, 14, 7 },
	{ 262, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb55b8[12] =
{
	{ 274, 0, 1, 15, 7 },
	{ 274, 0, 1, 15, 7 },
	{ 275, 0, 1, 15, 7 },
	{ 276, 0, 1, 15, 7 },
	{ 277, 0, 1, 15, 7 },
	{ 278, 0, 1, 15, 7 },
	{ 279, 1, 0, 11, 7 },
	{ 280, 0, 1, 15, 7 },
	{ 281, 0, 1, 15, 7 },
	{ 282, 0, 1, 15, 7 },
	{ 283, 1, 0, 11, 7 },
	{ 284, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5670[11] =
{
	{ 263, 0, 1, 15, 7 },
	{ 264, 0, 1, 15, 3 },
	{ 265, 0, 1, 15, 3 },
	{ 266, 0, 1, 15, 7 },
	{ 267, 1, 0, 11, 7 },
	{ 268, 0, 1, 15, 7 },
	{ 269, 0, 1, 15, 7 },
	{ 270, 0, 1, 15, 7 },
	{ 271, 0, 1, 15, 7 },
	{ 272, 0, 1, 15, 7 },
	{ 273, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5718[12] =
{
	{ 241, 0, 1, 15, 7 },
	{ 242, 0, 1, 15, 0 },
	{ 243, 0, 1, 15, 0 },
	{ 244, 1, 0, 11, 7 },
	{ 245, 0, 1, 15, 7 },
	{ 246, 1, 0, 14, 7 },
	{ 247, 0, 1, 15, 7 },
	{ 248, 0, 1, 15, 7 },
	{ 249, 0, 1, 15, 7 },
	{ 250, 0, 1, 15, 7 },
	{ 251, 0, 1, 15, 7 },
	{ 252, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb57d0[7] =
{
	{ 215, 0, 1, 15, 7 },
	{ 216, 0, 1, 15, 7 },
	{ 216, 0, 1, 15, 7 },
	{ 217, 0, 1, 15, 7 },
	{ 218, 1, 0, 11, 7 },
	{ 219, 0, 1, 15, 7 },
	{ 220, 0, 1, 15, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5840[11] =
{
	{ 478, 0, 1, 23, 7 },
	{ 479, 0, 1, 23, 4 },
	{ 480, 0, 1, 23, 4 },
	{ 481, 0, 1, 23, 7 },
	{ 482, 0, 1, 23, 7 },
	{ 483, 0, 1, 23, 7 },
	{ 484, 0, 1, 23, 7 },
	{ 485, 0, 1, 23, 7 },
	{ 486, 0, 1, 23, 7 },
	{ 487, 0, 1, 23, 7 },
	{ 488, 0, 1, 23, 7 },
};
static NPCENTRY sgatNpcEntries6fbb58e8[12] =
{
	{ 465, 0, 1, 23, 7 },
	{ 466, 0, 1, 23, 1 },
	{ 467, 0, 1, 23, 1 },
	{ 468, 1, 0, 22, 7 },
	{ 469, 0, 1, 23, 7 },
	{ 470, 0, 1, 23, 7 },
	{ 471, 0, 1, 23, 7 },
	{ 472, 0, 1, 23, 7 },
	{ 473, 0, 1, 23, 7 },
	{ 474, 0, 1, 23, 7 },
	{ 475, 0, 1, 23, 7 },
	{ 476, 1, 1, 32, 7 },
};
static NPCENTRY sgatNpcEntries6fbb59a0[9] =
{
	{ 490, 0, 1, 23, 7 },
	{ 491, 0, 1, 23, 0 },
	{ 492, 0, 1, 23, 0 },
	{ 493, 0, 1, 23, 7 },
	{ 494, 0, 1, 23, 7 },
	{ 495, 0, 1, 23, 7 },
	{ 496, 0, 1, 23, 7 },
	{ 497, 0, 1, 23, 7 },
	{ 498, 0, 1, 23, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5a28[11] =
{
	{ 501, 0, 1, 23, 7 },
	{ 502, 0, 1, 23, 2 },
	{ 503, 0, 1, 23, 2 },
	{ 504, 0, 1, 23, 7 },
	{ 505, 0, 1, 23, 7 },
	{ 506, 0, 1, 23, 7 },
	{ 508, 0, 1, 23, 7 },
	{ 509, 0, 1, 23, 7 },
	{ 510, 0, 1, 23, 7 },
	{ 511, 0, 1, 23, 7 },
	{ 512, 0, 1, 23, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5ad0[12] =
{
	{ 514, 0, 1, 23, 7 },
	{ 515, 0, 1, 23, 3 },
	{ 516, 0, 1, 23, 3 },
	{ 518, 0, 1, 23, 7 },
	{ 519, 0, 1, 23, 7 },
	{ 520, 0, 1, 23, 7 },
	{ 521, 1, 0, 22, 7 },
	{ 522, 0, 1, 23, 7 },
	{ 523, 0, 1, 23, 7 },
	{ 524, 0, 1, 23, 7 },
	{ 525, 0, 1, 23, 7 },
	{ 526, 0, 1, 23, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5b88[3] =
{
	{ 664, 0, 1, 23, 7 },
	{ 664, 0, 1, 23, 7 },
	{ 665, 0, 1, 23, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5bb8[3] =
{
	{ 666, 0, 1, 23, 7 },
	{ 666, 0, 1, 23, 7 },
	{ 667, 0, 1, 23, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5be8[6] =
{
	{ 453, 0, 1, 23, 7 },
	{ 453, 0, 1, 23, 7 },
	{ 454, 0, 1, 23, 7 },
	{ 455, 0, 1, 23, 7 },
	{ 456, 0, 1, 23, 7 },
	{ 457, 0, 1, 23, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5c48[12] =
{
	{ 20003, 0, 1, 28, 7 },
	{ 20003, 0, 1, 28, 7 },
	{ 20004, 0, 1, 28, 7 },
	{ 20005, 0, 1, 28, 7 },
	{ 20006, 0, 1, 28, 7 },
	{ 20007, 0, 1, 28, 7 },
	{ 20008, 0, 1, 28, 7 },
	{ 20009, 0, 1, 28, 7 },
	{ 20010, 0, 1, 28, 7 },
	{ 20011, 0, 1, 28, 7 },
	{ 20012, 0, 1, 28, 7 },
	{ 20013, 0, 1, 28, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5d00[12] =
{
	{ 20014, 0, 1, 28, 7 },
	{ 20014, 0, 1, 28, 7 },
	{ 20015, 0, 1, 28, 7 },
	{ 20016, 0, 1, 28, 7 },
	{ 20017, 0, 1, 28, 7 },
	{ 20018, 0, 1, 28, 7 },
	{ 20019, 0, 1, 28, 7 },
	{ 20020, 0, 1, 28, 7 },
	{ 20021, 0, 1, 28, 7 },
	{ 20022, 0, 1, 28, 7 },
	{ 20023, 0, 1, 28, 7 },
	{ 20024, 0, 1, 28, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5db8[12] =
{
	{ 20025, 0, 1, 28, 7 },
	{ 20026, 0, 1, 28, 0 },
	{ 20027, 0, 1, 28, 0 },
	{ 20028, 0, 1, 28, 0 },
	{ 20029, 0, 1, 28, 7 },
	{ 20030, 0, 1, 28, 7 },
	{ 20031, 0, 1, 28, 7 },
	{ 20032, 0, 1, 28, 7 },
	{ 20033, 0, 1, 28, 7 },
	{ 20034, 0, 1, 28, 7 },
	{ 20035, 0, 1, 28, 7 },
	{ 20036, 0, 1, 28, 7 },
};
static NPCENTRY sgatNpcEntries6fbb5e70[16] =
{
	{ 20037, 0, 1, 28, 7 },
	{ 20038, 0, 1, 28, 1 },
	{ 20040, 0, 1, 28, 1 },
	{ 20041, 0, 1, 28, 4 },
	{ 20042, 0, 1, 28, 7 },
	{ 20043, 0, 1, 28, 7 },
	{ 20044, 0, 1, 28, 7 },
	{ 20045, 0, 1, 28, 7 },
	{ 20046, 0, 1, 28, 7 },
	{ 20047, 0, 1, 28, 7 },
	{ 20048, 0, 1, 28, 7 },
	{ 20049, 0, 1, 28, 7 },
	{ 20050, 0, 1, 28, 7 },
	{ 20051, 0, 1, 28, 7 },
	{ 20052, 0, 1, 28, 7 },
	{ 20039, 0, 1, 28, 4 },
};
static NPCENTRY sgatNpcEntries6fbb5f60[12] =
{
	{ 20053, 0, 1, 28, 7 },
	{ 20054, 0, 1, 28, 6 },
	{ 20056, 0, 1, 28, 6 },
	{ 20057, 0, 1, 28, 2 },
	{ 20058, 0, 1, 28, 7 },
	{ 20059, 0, 1, 28, 7 },
	{ 20060, 0, 1, 28, 7 },
	{ 20061, 0, 1, 28, 7 },
	{ 20062, 0, 1, 28, 7 },
	{ 20063, 0, 1, 28, 7 },
	{ 20064, 0, 1, 28, 7 },
	{ 20055, 0, 1, 28, 2 },
};
static NPCENTRY sgatNpcEntries6fbb6018[11] =
{
	{ 20065, 0, 1, 28, 7 },
	{ 20067, 0, 1, 28, 5 },
	{ 20068, 0, 1, 28, 3 },
	{ 20069, 0, 1, 28, 5 },
	{ 20070, 0, 1, 28, 7 },
	{ 20071, 0, 1, 28, 7 },
	{ 20072, 0, 1, 28, 7 },
	{ 20073, 0, 1, 28, 7 },
	{ 20074, 0, 1, 28, 7 },
	{ 20075, 0, 1, 28, 7 },
	{ 20066, 0, 1, 28, 3 },
};
static NPCRECORD sgatNpcRecords[46] =
{
	{ 148, 0, sgatNpcEntries6fbb50d0, 13, 0, 0, 0, 0, 0, 1 },
	{ 154, 0, sgatNpcEntries6fbb5048, 9, 0, 0, 0, 0, 0, 1 },
	{ 146, 0, sgatNpcEntries6fbb4ef0, 7, 0, 0, 0, 0, 1, 1 },
	{ 147, 0, sgatNpcEntries6fbb4e68, 9, 0, 0, 0, 0, 0, 1 },
	{ 150, 0, sgatNpcEntries6fbb4d08, 12, 0, 0, 0, 0, 0, 1 },
	{ 155, 0, sgatNpcEntries6fbb4dc0, 11, 0, 0, 0, 1, 0, 1 },
	{ 331, 0, sgatNpcEntries6fbb4dc0, 0, 0, 0, 0, 0, 0, 1 },
	{ 266, 0, sgatNpcEntries6fbb4dc0, 0, 0, 0, 0, 0, 0, 1 },
	{ 408, 3, sgatNpcEntries6fbb4dc0, 0, 0, 0, 0, 0, 0, 1 },
	{ 175, 1, sgatNpcEntries6fbb57d0, 7, 0, 0, 0, 0, 1, 1 },
	{ 176, 1, sgatNpcEntries6fbb5198, 10, 0, 0, 0, 0, 1, 1 },
	{ 177, 1, sgatNpcEntries6fbb5230, 12, 0, 0, 0, 0, 0, 1 },
	{ 199, 1, sgatNpcEntries6fbb53c0, 12, 0, 0, 0, 0, 0, 1 },
	{ 200, 1, sgatNpcEntries6fbb5478, 11, 0, 0, 0, 0, 0, 1 },
	{ 198, 1, sgatNpcEntries6fbb52e8, 14, 0, 0, 0, 0, 0, 1 },
	{ 201, 1, sgatNpcEntries6fbb5520, 10, 0, 0, 0, 0, 0, 1 },
	{ 202, 1, sgatNpcEntries6fbb55b8, 12, 0, 0, 0, 0, 0, 1 },
	{ 178, 1, sgatNpcEntries6fbb5670, 11, 0, 0, 0, 0, 0, 1 },
	{ 210, 1, sgatNpcEntries6fbb5718, 12, 0, 0, 0, 1, 0, 1 },
	{ 265, 0, sgatNpcEntries6fbb4ef0, 7, 0, 0, 0, 0, 1, 1 },
	{ 244, 1, sgatNpcEntries6fbb4f60, 7, 0, 0, 0, 0, 1, 1 },
	{ 245, 2, sgatNpcEntries6fbb4fd0, 8, 0, 0, 0, 0, 0, 1 },
	{ 246, 3, sgatNpcEntries6fbb5bb8, 3, 0, 0, 0, 0, 0, 1 },
	{ 251, 1, sgatNpcEntries6fbb5b88, 3, 0, 0, 0, 0, 0, 1 },
	{ 252, 2, sgatNpcEntries6fbb59a0, 9, 0, 0, 0, 0, 0, 1 },
	{ 253, 2, sgatNpcEntries6fbb58e8, 12, 0, 0, 0, 0, 0, 1 },
	{ 254, 2, sgatNpcEntries6fbb5a28, 11, 0, 0, 0, 0, 0, 1 },
	{ 255, 2, sgatNpcEntries6fbb5ad0, 12, 0, 0, 0, 0, 0, 1 },
	{ 406, 2, sgatNpcEntries6fbb5670, 11, 0, 0, 0, 0, 0, 1 },
	{ 257, 2, sgatNpcEntries6fbb5670, 11, 0, 0, 0, 0, 0, 1 },
	{ 264, 2, sgatNpcEntries6fbb5840, 11, 0, 0, 0, 0, 0, 1 },
	{ 297, 2, sgatNpcEntries6fbb5be8, 6, 0, 0, 0, 0, 0, 1 },
	{ 367, 3, sgatNpcEntries6fbb5b88, 3, 0, 0, 0, 1, 0, 1 },
	{ 405, 3, sgatNpcEntries6fbb5b88, 3, 0, 0, 0, 0, 0, 1 },
	{ 257, 3, sgatNpcEntries6fbb5b88, 3, 0, 0, 0, 0, 0, 1 },
	{ 511, 4, sgatNpcEntries6fbb5db8, 12, 0, 0, 0, 0, 0, 1 },
	{ 512, 4, sgatNpcEntries6fbb5d00, 12, 0, 0, 0, 0, 0, 1 },
	{ 513, 4, sgatNpcEntries6fbb5e70, 16, 0, 0, 0, 0, 0, 1 },
	{ 514, 4, sgatNpcEntries6fbb5f60, 12, 0, 0, 0, 0, 0, 1 },
	{ 515, 4, sgatNpcEntries6fbb6018, 11, 0, 0, 0, 0, 0, 1 },
	{ 521, 4, sgatNpcEntries6fbb5b88, 3, 0, 0, 0, 1, 0, 1 },
	{ 520, 4, sgatNpcEntries6fbb5c48, 12, 0, 0, 0, 0, 0, 1 },
	{ 527, 4, sgatNpcEntries6fbb5d00, 12, 0, 0, 0, 0, 0, 1 },
	{ 537, 4, sgatNpcEntries6fbb5d00, 12, 0, 0, 0, 0, 0, 1 },
	{ 538, 4, sgatNpcEntries6fbb5d00, 12, 0, 0, 0, 0, 0, 1 },
	{ 539, 4, sgatNpcEntries6fbb5d00, 12, 0, 0, 0, 0, 0, 1 },
};
static int sgnNpcRecords = 46;
static DWORD sgdwNpcMenu1013de08;
static HCELFILE sghNpcMenuGoldBtn;
#define sgUITalk sgtNpcMenuBlock
typedef NPCMENUTRADE T_sgNpcMenuTrade;
#define sgNpcMenuTrade (*(T_sgNpcMenuTrade *)((BYTE *)&sgtNpcMenuBlock + 0))
typedef UISTATE T_sgUIState;
#define sgUIState (*(T_sgUIState *)((BYTE *)&sgtNpcMenuBlock + 104))
typedef DWORD T_sgdwNpcMenu1013dfc8;
#define sgdwNpcMenu1013dfc8 (*(T_sgdwNpcMenu1013dfc8 *)((BYTE *)&sgtNpcMenuBlock + 452))
HCELFILE sghNpcMenu1013dfcc = { 0 };
static DWORD sgdwNpcMenuHireValue = 0;
static DWORD sgdwNpcMenu1013dfd0 = 0;
static WORD sgwNpcMenu1013dfd4 = 0;
static BYTE sgbNpcMenu1013dfd6 = 0;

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
static BOOL __fastcall UINPCMenuOnGoToAct5(void);
static BOOL __fastcall UINPCMenuOnResurrect(void);
BOOL __fastcall UINPCMenuSetResurrectLine(int nMenu, BOOL fAdd);
__inline void __fastcall UINPCMenuClearRowsAndItems(UNIT *ptUnit);
void __fastcall UINPCMenuRemoveNpcOverlay(UNIT *ptUnit);
static BYTE __fastcall UINPCMenuTestClassSkipsMenu(DWORD dwClass);
static BOOL __fastcall UINPCMenuOnFirstTextDone(DWORD dwContext, BOOL fByInput, DWORD dwButtonDown);
static BYTE __fastcall UINPCMenuTestTextNotShown(WORD wString);
static int __fastcall UINPCMenuFindRecordIndex(void);
static void __fastcall UINPCMenuCutToOneLine(int nMenu);
static void __fastcall UINPCMenuCutToTwoLines(int nMenu);
static void __fastcall UINPCMenuCutToThreeLines(int nMenu);
static void __fastcall UINPCMenuAddIdentifyLine(int nMenu);
static void __fastcall UINPCMenuCreateInterrupt(void);
static BOOL __fastcall UINPCMenuOnInterruptCancel(void);
static BOOL __fastcall UINPCMenuOnInterruptOutside(void);
static BOOL __fastcall UINPCMenuOnNews(void);
static void __fastcall UINPCMenuOpenForUnit(UNIT *ptUnit, DWORD dwAfterText);
static BOOL __fastcall UINPCMenuAddClassLines(DWORD dwClass, DWORD dwRecord, const NPCMENULINE *ptLines, int nLines);
void __fastcall UINPCMenuCancelTalk(void);
static void __fastcall UINPCMenuSendTransaction(BOOL fArg, DWORD dwKeyFlags);
DWORD __fastcall UIInvGetUnused6fbf8ac8(void);
void __fastcall UINPCMenuOnHireResult(void);
static void __fastcall UINPCMenuCreateConfirm(void);
static BOOL __fastcall UINPCMenuOnConfirmYes(void);
static BOOL __fastcall UINPCMenuOnConfirmNo(void);
void __fastcall UINPCMenuMarkUnitOfClassMode(UNIT *ptUnit);

static NPCMENU sgatNpcMenus[48] =
{
	{ 148, 3, 3381, 3396, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL, 1 },
	{ 176, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 146, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 0 },
	{ 154, 3, 3381, 3334, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL, 1 },
	{ 177, 3, 3381, 3396, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL, 1 },
	{ 199, 4, 3381, 3396, 3398, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, UINPCMenuOnGamble, NULL, NULL, 1 },
	{ 200, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 147, 4, 3381, 3396, 3398, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, UINPCMenuOnGamble, NULL, NULL, 1 },
	{ 198, 3, 3381, 3397, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnHire, NULL, NULL, NULL, 1 },
	{ 201, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 202, 3, 3381, 3396, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL, 1 },
	{ 150, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 178, 3, 3381, 3334, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL, 1 },
	{ 155, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 175, 3, 3381, 3383, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnGoWest, NULL, NULL, NULL, 1 },
	{ 210, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 244, 3, 3381, 4020, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnIdentify, NULL, NULL, NULL, 1 },
	{ 265, 3, 3381, 4020, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnIdentify, NULL, NULL, NULL, 1 },
	{ 245, 3, 3381, 4020, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnIdentify, NULL, NULL, NULL, 1 },
	{ 246, 3, 3381, 4020, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnIdentify, NULL, NULL, NULL, 1 },
	{ 251, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 0 },
	{ 367, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 257, 2, 3334, 0, 0, 0, 0, UINPCMenuOnTrade, NULL, NULL, NULL, NULL, 1 },
	{ 405, 3, 3396, 3398, 0, 0, 0, UINPCMenuOnTrade, UINPCMenuOnGamble, NULL, NULL, NULL, 1 },
	{ 252, 4, 3381, 3397, 3396, 0, 0, UINPCMenuOnTalk, UINPCMenuOnHire, UINPCMenuOnTrade, NULL, NULL, 1 },
	{ 253, 3, 3381, 3334, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL, 1 },
	{ 254, 4, 3381, 3396, 3398, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, UINPCMenuOnGamble, NULL, NULL, 1 },
	{ 255, 3, 3381, 3396, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL, 1 },
	{ 406, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 257, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 264, 3, 3381, 3385, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnSailWest, NULL, NULL, NULL, 1 },
	{ 297, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 266, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 331, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 408, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 378, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 377, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 521, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 520, 3, 3381, 4020, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnIdentify, NULL, NULL, NULL, 1 },
	{ 511, 3, 3381, 3334, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL, 1 },
	{ 513, 3, 3381, 3396, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, NULL, NULL, NULL, 1 },
	{ 512, 4, 3381, 3396, 3398, 0, 0, UINPCMenuOnTalk, UINPCMenuOnTrade, UINPCMenuOnGamble, NULL, NULL, 1 },
	{ 514, 3, 3381, 3398, 0, 0, 0, UINPCMenuOnTalk, UINPCMenuOnGamble, NULL, NULL, NULL, 1 },
	{ 515, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 1 },
	{ 527, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 0 },
	{ 537, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 0 },
	{ 538, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 0 },
	{ 539, 2, 3381, 0, 0, 0, 0, UINPCMenuOnTalk, NULL, NULL, NULL, NULL, 0 },
};
static int sgnNpcMenus = 48;
static NPCTEXTSWAP sgatNpcTextSwaps[2] =
{
	{ 265, 123, 126 }, { 265, 125, 126 },
};
static int sgnNpcTextSwaps = 2;

static BOOL __fastcall UINPCMenuOnResultsContinue(void);

static NPCMENUBLOCK sgtNpcMenuBlock;

static void UINPCMenuRollEntries(void);
static DWORD UINPCMenuSeedRand(DWORD *ptSeed, DWORD nMax);
static void __fastcall UINPCMenuSayEntry(int nEntry, BYTE bRolled);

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

static void UINPCMenuRestoreTrade(void)
{
	sgUIState.CurrentState = 3;
	UIInvRestoreNPCModeNotify();
}

static void UINPCMenuCountCancelled(void)
{
	sgNpcMenuTrade.dwCancelTick = GetTickCount();
	sgNpcMenuTrade.dwNumCancelled++;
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

void UINPCMenuSetTradeKind(DWORD dwKind)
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

DWORD __fastcall UINPCMenuGetNpcClass(void)
{
	return sgUIState.dwNpcClass;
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
	wText = TextListFindOpeningTextId(dwList, dwIndex);
	while (wText != 65535)
	{
		if (wText != wString && wText != 65535 && UINPCMenuTestTextNotShown(wText))
			return wText;
		dwIndex++;
		wText = TextListFindOpeningTextId(dwList, dwIndex);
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
		UnitGetScreenPosition(UINPCMenuGetActive(), (GAMECOORD *)ptPos);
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

#line 1844
	D2ASSERT(sgUIState.hDialogTalkMenu == NULL);
	tPos.dwX = 0;
	tPos.dwY = 0;
	UINPCMenuGetDialogPos(&tPos);
	sgUIState.hDialogTalkMenu = UIDialogCreateWithFrame(tPos.dwX, tPos.dwY, UINPCMenuOnTalkMenuCancel, UINPCMenuOnTalkMenuOutside, 0, 0, 1, 0, 0, 0, 1);
	UIDialogSetHighlightMode(sgUIState.hDialogTalkMenu, 1);
	UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(dwString), 21, 0, 4, 1, NULL, FALSE);
	hTextList = UITextGetTextList();
#line 1859
	D2ASSERT(hTextList != NULL);
	nTexts = (int)TextListCountMenuLines(hTextList);
	sgUIState.dwRecordIndex = (DWORD)nRecord;
	if (!sgatNpcRecords[nRecord].bNoIntroduction)
		UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(3399), 15, 0, 0, 1, UINPCMenuOnIntroduction, TRUE);
	UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(3395), 15, 0, 0, 1, UINPCMenuOnGossip, TRUE);
	for (i = 0; i < nTexts; i++)
	{
		wLine = TextListFindMenuLineId(hTextList, i);
		UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)UITextGetKeyString(wLine), 15, 0, 0, 1, UINPCMenuOnTalkTextLine, TRUE);
	}
	if (sgUIState.dwNpcClass == 201)
		UIDialogAddLine(sgUIState.hDialogTalkMenu, (const WCHAR *)D2LangStrGetStringByIndex(3392), 15, 0, 0, 1, UINPCMenuOnAboutMerchants, TRUE);
	if ((sgUIState.dwNpcClass == 265 || sgUIState.dwNpcClass == 244 || sgUIState.dwNpcClass == 245 || sgUIState.dwNpcClass == 520 || sgUIState.dwNpcClass == 246) && (ptPlayer = UnitGetPlayer()) != NULL)
	{
		dwInventory = ptPlayer->ptInventory;
		if (dwInventory)
		{
			for (dwNode = (DWORD)INVENTORYGetCategoryListHead(dwInventory); dwNode; dwNode = D2CommonINVENTORYNodeGetNext(dwNode))
			{
				hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(dwNode);
				if (hItem && ITEMSGetTypeCode(hItem) == 544763746)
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
			dwEntry = SeedRand(pdwSeed, ptRecord->dwEntries);
		else
			dwEntry = 0;
		ptRecord->dwEntry = dwEntry;
		if ((int)dwEntry >= 2)
		{
			if (ptRecord->ptEntries[dwEntry].dwPlayerClass == dwClass || ptRecord->ptEntries[dwEntry].dwPlayerClass == 7)
			{
				if (!ptRecord->ptEntries[dwEntry].bQuestTest)
					return;
				if ((DWORD)StepTestGridBit(sgUIState.dwPlayerQuestRecord, ptRecord->ptEntries[dwEntry].dwQuest, 0) == ptRecord->ptEntries[ptRecord->dwEntry].dwQuestTestWanted)
					break;
			}
		}
		if (!nDraws)
		{
			ptRecord->dwEntry = 2;
			return;
		}
	}
	if (ptRecord->ptEntries == sgatNpcEntries6fbb5520 && ptRecord->ptEntries[ptRecord->dwEntry].wText == 255 && StepTestGridBit(sgUIState.dwGameQuestRecord, 12, 13) == 1)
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

static BOOL __fastcall UINPCMenuOnIntroduction(void)
{
	DWORD dwClass;
	UNIT *ptNpc;

	dwClass = UnitGetPlayer()->dwClassId;
	if (sgUIState.fNpc)
	{
		ptNpc = UnitGetFromId(sgUIState.dwNpcId, UNIT_MONSTER);
		if (ptNpc)
		{
			switch (ptNpc->dwClassId)
			{
			case 513:
				if (dwClass == 4)
				{
					UINPCMenuSayEntry(15, FALSE);
					return TRUE;
				}
				break;
			case 514:
				if (dwClass == 2)
				{
					UINPCMenuSayEntry(11, FALSE);
					return TRUE;
				}
				break;
			case 515:
				if (dwClass == 3)
				{
					UINPCMenuSayEntry(10, FALSE);
					return TRUE;
				}
				break;
			}
		}
	}
	if (dwClass == sgUIState.ptRecord->ptEntries[1].dwPlayerClass)
		UINPCMenuSayEntry(1, FALSE);
	else
		UINPCMenuSayEntry(0, FALSE);
	return TRUE;
}

static void UINPCMenuRollEntries(void)
{
	int i;

	for (i = 0; i < sgnNpcRecords; i++)
		UINPCMenuRollEntry(&sgatNpcRecords[i]);
	sgUITalk.bEntriesRolled = 1;
}

static void __fastcall UINPCMenuSayEntry(int nEntry, BYTE bRolled)
{
	if (!UINPCMenuGetActive())
	{
		UINPCMenuCancelTalk();
		return;
	}
	sgUITalk.fText = 1;
	UITextSetDoneCallback(UINPCMenuOnTalkTextDone, 0);
	UIDialogDestroy(sgUITalk.hDialogTalkMenu);
	sgUITalk.hDialogTalkMenu = NULL;
	sgUITalk.ptRecord->bEntrySaid = 1;
	if (!sgUITalk.bEntriesRolled)
	{
		UINPCMenuRollEntries();
		if (bRolled)
			nEntry = sgUITalk.ptRecord->dwEntry;
	}
	UITextBeginNpcScroll(UINPCMenuGetActive(), sgUITalk.ptRecord->ptEntries[nEntry % sgUITalk.ptRecord->dwEntries].wText, 0);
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
#line 1757
	D2ASSERT(hTextList != NULL);
	wText = TextListFindMenuLineId(hTextList, nText);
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
	HIREOFFER tOffer;
	char szNumber[10];
	UISTATEITEM *ptRow;
	int nLines;
	int nStat;
	int nLevel;
	int nLife;
	int nDefense;
	int nCost;
	int nDescription;
	int nHireling;
	int i;
	WORD wNameString;
	int nDifficulty;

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
	sgUIState.hDialogHireList = UIDialogCreateWithFrame((gnScreenWidth - 490) / 2, gnVisibleHeight / 2 - 195, UINPCMenuOnHireListCancel, 0, 0, 0, 0, 490, 350, 0, 1);
	UIDialogSetHighlightMode(sgUIState.hDialogHireList, 1);
	Unicode wszTitle[300];
	nStat = StatsUnitGetValue(UnitGetPlayer(), 15);
	nStat += StatsUnitGetValue(UnitGetPlayer(), 14);
	D2LangUnicodesprintf(300, wszTitle, (DWORD)D2LangStrGetStringByIndex(3364), nStat);
	UIDialogAddLine(sgUIState.hDialogHireList, (const WCHAR *)wszTitle, 21, 0, 4, 1, NULL, FALSE);
	UIDialogAddLine(sgUIState.hDialogHireList, (const WCHAR *)D2LangStrGetStringByIndex(3400), 315, 0, 0, 1, UINPCMenuOnHireListCancel, TRUE);
	sgUIState.ptList = new ListBoxWrapper((gnScreenWidth - 490) / 2, gnVisibleHeight / 2 - 160, 490, 280, 6, 0, 1, UINPCMenuOnHireListSelect, 0);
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
		nHireling = MonsterKillsLogClassify(0, ptRow->wNameString);
		nDifficulty = GameGetDifficulty();
		if (!MonsterKillsLogRollHireling(ptRow->dwSeed, nHireling, nDifficulty, &tOffer))
			return FALSE;
		nLevel = tOffer.nLevel;
		nLife = tOffer.nLife;
		nDefense = tOffer.nDefense;
		nCost = tOffer.nCost;
		nDescription = tOffer.nDescription;
		Unicode wszName[150];
		Unicode wszInfo[150];
		wNameString = ptRow->wNameString;
		if (wNameString == 1057)
			wNameString = 10818;
		D2LangUnicodestrcpy(wszName, (const WORD *)D2LangStrGetStringByIndex(wNameString));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3996));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		Unicode wszLabel[20];
		Unicode wszNumber[10];
		D2LangUnicodestrncpy(wszLabel, (const WORD *)D2LangStrGetStringByIndex(3368), 20);
		D2LangUnicodestrcat(wszName, wszLabel);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3997));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		wsprintfA(szNumber, "%2u", nLevel);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszName, wszNumber);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrncpy(wszLabel, (const WORD *)D2LangStrGetStringByIndex(3366), 20);
		D2LangUnicodestrcat(wszName, wszLabel);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3997));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		wsprintfA(szNumber, "%2u", nLife);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszName, wszNumber);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrncpy(wszLabel, (const WORD *)D2LangStrGetStringByIndex(3367), 20);
		D2LangUnicodestrcat(wszName, wszLabel);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3997));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		wsprintfA(szNumber, "%2u", nDefense);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszName, wszNumber);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrncpy(wszLabel, (const WORD *)D2LangStrGetStringByIndex(3369), 20);
		D2LangUnicodestrcat(wszName, wszLabel);
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3997));
		D2LangUnicodestrcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
		wsprintfA(szNumber, "%2u", nCost);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcat(wszName, wszNumber);
		D2LangUnicodestrcat(wszInfo, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(wszInfo, (const WORD *)D2LangStrGetStringByIndex(3995));
		if (MonsterKillsLogGetString(nDescription))
		{
			Unicode wszSpecial[150];
			Unicode wszFormat[6] = { 'a', '0', ':', '%', '0', 0 };

			UIInvFormatText((WORD *)wszSpecial, (const WORD *)wszFormat, MonsterKillsLogGetString(nDescription), NULL);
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
	if (RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE) == (DWORD)-1 && (!GameIsExpansion() || !RosterPetsCalcKindCount(UnitGetPlayer(), 7)))
	{
		UINPCMenuSendHireRequest();
		return FALSE;
	}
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
	tPos.dwX = 0;
	tPos.dwY = 0;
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

void __fastcall UINPCMenuNothing(void)
{
}

void __fastcall UINPCMenuOnTransactionResult(SCMD_23 *ptCmd)
{
	DWORD dwInventory;
	UNIT *hItem;
	WORD wString;

	sgUIState.tCmd = *ptCmd;
	sgUIState.dwPlayerGold = StatsUnitGetValue(UnitGetPlayer(), 14);
	if (sgUIState.CurrentState == 5)
	{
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
				SoundInstCreateOrReuse(221, NULL, 0, 0, 0);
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
#line 4851
			D2ASSERT(sgUIState.hDialogResults == NULL);
			if (sgUIState.Transaction == 2)
			{
				hItem = (UNIT *)INVENTORYGetCursorItem(dwInventory);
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
#line 4871
			D2ASSERT(0);
		}
	}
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
#line 2441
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
#line 2466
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
#line 2513
	D2ASSERT(sgUIState.hDialogWaiting == NULL);
	tPos.dwX = 0;
	tPos.dwY = 0;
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
		if (UINPCMenuGetActive() && UINPCMenuGetActive()->dwClassId == 514 && !sgUIState.field_150)
		{
			if (!sgUIState.field_154)
			{
				sgUIState.field_154 = 1;
				sgUIState.dwUpdateTick = GetTickCount() + UINPCMenuSeedRand(&UnitGetPlayer()->tSeed, 30) * 1000 + 120000;
			}
			if (sgUIState.dwUpdateTick > GetTickCount())
			{
				sgUIState.field_150 = 1;
				SoundInstCreateOrReuse(4560, NULL, 0, 0, 0);
			}
		}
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
		if (INVENTORYGetCursorItem(UnitGetPlayer()->ptInventory) || CursorGetHeldItem())
		{
			UINPCMenuRestoreTrade();
			UINPCMenuCountCancelled();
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

static BOOL __fastcall UINPCMenuAddSocketLine(void)
{
	sgatNpcMenus[39].nItems = 4;
	sgatNpcMenus[39].apfn[2] = UINPCMenuOnImbue;
	sgatNpcMenus[39].awString[2] = 22748;
	return TRUE;
}

static BOOL __fastcall UINPCMenuAddPersonalizeLine(void)
{
	sgatNpcMenus[41].nItems = 5;
	sgatNpcMenus[41].apfn[3] = UINPCMenuOnImbue;
	sgatNpcMenus[41].awString[3] = 22749;
	return TRUE;
}

static BOOL __fastcall UINPCMenuAddAct5HireLine(void)
{
	sgatNpcMenus[43].nItems = 3;
	sgatNpcMenus[43].apfn[1] = UINPCMenuOnHire;
	sgatNpcMenus[43].awString[1] = 3397;
	return TRUE;
}

static BOOL __fastcall UINPCMenuAddGoToAct5Line(void)
{
	if (GameIsExpansion())
	{
		sgatNpcMenus[21].nItems = 3;
		sgatNpcMenus[21].apfn[1] = UINPCMenuOnGoToAct5;
		sgatNpcMenus[21].awString[1] = 22738;
	}
	return TRUE;
}

static int UINPCMenuNameLength(const Unicode *wszName)
{
	return Unicode::strlen(wszName);
}

static const WORD *UINPCMenuGetHireName(void)
{
	const WORD *pwszName;

	pwszName = (const WORD *)D2LangStrGetStringByIndex(10818);
	if (sgwNpcMenuHireName != 1057)
		pwszName = (const WORD *)D2LangStrGetStringByIndex(sgwNpcMenuHireName);
	return pwszName;
}

static void __fastcall UINPCMenuCreateMainMenu(void)
{
	GAMECOORD tPos;
	UNIT *ptNpc;
	const WORD *pwszHireName;
	BOOL fLine;
	BOOL fNone;
	DWORD dwClass;
	DWORD dwPrice;
	int nMenus;
	int nMenu;
	int nCost;
	int nStat;
	int i;

#line 3079
	D2ASSERT(sgUIState.hDialogMainMenu == NULL);
	if (!UINPCMenuGetActive())
	{
		UINPCMenuEndInteraction();
		return;
	}
	if (sgUIState.dwNpcClass == 252 || sgUIState.dwNpcClass == 198 || sgUIState.dwNpcClass == 515 || sgUIState.dwNpcClass == 150)
		MsgSendCommandThreeDwords(56, 3, sgUIState.dwNpcId, UnitGetPlayer()->dwId);
	tPos.dwX = 0;
	tPos.dwY = 0;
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
		if (sgatNpcMenus[nMenu].awString[i] == 5383)
		{
			pwszHireName = UINPCMenuGetHireName();
			D2LangUnicodesprintf(512, wszLine, (DWORD)D2LangStrGetStringByIndex(22696), (DWORD)pwszHireName, sgdwNpcMenuHireValue);
		}
		else if (sgatNpcMenus[nMenu].awString[i] == 3337)
		{
			nStat = StatsUnitGetValue(UnitGetPlayer(), 6);
			if (nStat >= StatsUnitCalcMaxHp(UnitGetPlayer()))
				continue;
			nCost = (int)UnitGetCombinedStatDelta(UnitGetPlayer());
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
			if (!StepTestGridBit(sgUIState.dwPlayerQuestRecord, 4, 0) && !StepTestGridBit(sgUIState.dwPlayerQuestRecord, 4, 1))
				fNone = TRUE;
			dwPrice = ITEMSCountUnidentified(UnitGetPlayer());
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
#line 3278
	D2ASSERT(sgUIState.Transaction != HealPlayer);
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

static BOOL __fastcall UINPCMenuOnGoToAct5(void)
{
	if (sgUIState.hDialogMainMenu)
	{
		UIDialogDestroy(sgUIState.hDialogMainMenu);
		sgUIState.hDialogMainMenu = NULL;
	}
	UINPCMenuEndInteraction();
	MsgSendCommandThreeDwords(56, 0, sgUIState.dwNpcId, 109);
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
	dwNode = (DWORD)INVENTORYGetCategoryListHead(dwInventory);
	if (dwNode)
	{
		do
		{
			dwNext = D2CommonINVENTORYNodeGetNext(dwNode);
			hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(dwNode);
			if (hItem)
				UnitDestroyById(hItem->dwId, hItem->eType);
			dwNode = dwNext;
		}
		while (dwNext);
	}
	INVENTORYClearCategoryList(dwInventory);
	INVENTORYClearGrid(dwInventory);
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
	if (((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->bIsNPC)
		GfxUnitRemoveOverlayClass(ptUnit, 0, 72);
}

void __fastcall UINPCMenuCancelTalk(void)
{
	DWORD dwNpcId;

	sgUIState.CurrentState = 0;
	UIInvClearDescAndSelection();
	dwNpcId = sgUIState.dwNpcId;
	UINPCMenuEndInteractionForId(dwNpcId);
	UIChangeState(8, 1, 0);
}

void __fastcall UINPCMenuInit(void)
{
	char szPath[MAX_PATH];
	HCELFILE hCelFile;
	DWORD i;

	sgUIState.field_154 = 0;
	sgUIState.field_150 = 0;
	sgUIState.dwUpdateTick = GetTickCount();
	sgUIState.dwTradeKind = 0;
	memset(&sgUIState, 0, sizeof(UISTATE));
	sgUIState.dwPlayerQuestRecord = QuestRecordNew(0);
	sgUIState.dwGameQuestRecord = QuestRecordNew(0);
	sgUIState.CurrentState = 0;
	sprintf(szPath, "%s\\ui\\panel\\buysell", "DATA\\GLOBAL");
	sghNpcMenu1013dfcc = ArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\ui\\menu\\goldbtn", "DATA\\GLOBAL");
	hCelFile = ArchiveLoadCel(szPath, 0);
	sgNpcMenuTrade.dwNumCancelled = 0;
	sgNpcMenuTrade.bHasItem = 0;
	sgNpcMenuTrade.dwSendTick = 0;
	sgNpcMenuTrade.dwCancelTick = 0;
	sghNpcMenuGoldBtn = hCelFile;
}

void __fastcall UINPCMenuShutdown(void)
{
	QuestRecordFree(0, sgUIState.dwPlayerQuestRecord);
	QuestRecordFree(0, sgUIState.dwGameQuestRecord);
	sgUIState.dwPlayerQuestRecord = 0;
	sgUIState.dwGameQuestRecord = 0;
	if (sghNpcMenu1013dfcc)
	{
		ArchiveFreeCel(sghNpcMenu1013dfcc);
		sghNpcMenu1013dfcc = NULL;
	}
	if (sghNpcMenuGoldBtn)
	{
		ArchiveFreeCel(sghNpcMenuGoldBtn);
		sghNpcMenuGoldBtn = NULL;
	}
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
#line 3868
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
#line 3895
	D2ASSERT(ptCmd);
	if (ptCmd->wKind == 3)
	{
		if (!UINPCMenuGetActive())
			return;
		if (sgUIState.dwQuestMessagePending == 1)
		{
#line 3907
			ErrorManagerLog("%d %s\n", __LINE__, D2_THIS_FILE);
		}
		sgUIState.dwQuestMessagePending = 1;
		sgUIState.wQuestMessageKind = ptCmd->wKind;
		return;
	}
#line 3916
	ErrorManagerLog("%d %s\n", __LINE__, D2_THIS_FILE);
}

void __fastcall UINPCMenuCopyQuestRecord(BYTE *pbData)
{
	QuestRecordCopyAndSweep(sgUIState.dwGameQuestRecord, pbData, 96, 0);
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
	UINPCMenuCutToOneLine(43);
	if (sgatNpcMenus[43].apfn[1] == UINPCMenuOnResurrect)
		sgatNpcMenus[43].nItems = 3;
	UINPCMenuCutToTwoLines(39);
	UINPCMenuCutToThreeLines(41);
	UINPCMenuCutToOneLine(21);
	sgatNpcMenus[21].awString[1] = 0;
	sgatNpcMenus[21].apfn[1] = NULL;
	UINPCMenuAddIdentifyLine(16);
	UINPCMenuAddIdentifyLine(17);
	UINPCMenuAddIdentifyLine(18);
	UINPCMenuAddIdentifyLine(19);
	UINPCMenuAddIdentifyLine(38);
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
	sgUIState.dwPlayerGold = StatsUnitGetValue(UnitGetPlayer(), 14);
	UICloseOpenPanels(0, 0);
	GameButtonsRelease();
#line 3394
	D2ASSERT(UINPCMenuGetActive() == NULL);
	UINPCMenuSetActive(ptUnit);
	UINPCMenuGetActive()->dwFlags0 &= ~CUNITFLAG_02;
	if (!UIChangeState(8, 2, 0))
	{
#line 3400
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
	DWORD dwClass;

	if (bUnitType == 6)
	{
		QuestRecordCopyAndSweep(sgUIState.dwPlayerQuestRecord, pbArg3, 96, 0);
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
	QuestRecordCopyAndSweep(sgUIState.dwPlayerQuestRecord, pbArg3, 96, 0);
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
#line 4039
	D2ASSERT(hTextList != NULL);
	wText = TextListFindOpeningTextId(hTextList, 0);
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
	if (ptMonStats->bInteract && ptUnit->dwClassId != 537 && ptUnit->dwClassId != 538 && ptUnit->dwClassId != 539 && ptUnit->dwClassId != 527)
		UnitSetModeFacingControlUnit(ptUnit);
	dwInventory = UnitGetPlayer()->ptInventory;
	if (INVENTORYGetCursorItem(dwInventory))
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
	}
	else
	{
		wText = TextListFindFallbackTextId(hTextList, 0);
		if (ptUnit->dwClassId != 527)
			UnitTurnControlUnitToUnit(ptUnit);
		if (ptUnit->ptPath)
			PathClearSteps(ptUnit->ptPath);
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
			dwClass = ptUnit->dwClassId;
			if (UINPCMenuTestClassSkipsMenu(dwClass))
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
	}
	sgUIState.dwTradeKind = 0;
}

static BYTE __fastcall UINPCMenuTestClassSkipsMenu(DWORD dwClass)
{
	if (dwClass == 146 || dwClass == 527 || dwClass == 537 || dwClass == 538 || dwClass == 539 || dwClass == 521 || dwClass == 266 || dwClass == 378 || dwClass == 251 || dwClass == 377 || dwClass == 331 || dwClass == 406 || dwClass == 408)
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
		SoundInstCreateOrReuse(241, NULL, 0, 0, 0);
	if (sgUIState.wScrollText == 538)
		SoundInstCreateOrReuse(237, NULL, 0, 0, 0);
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

static BOOL __fastcall UINPCMenuOnResurrect(void)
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
	MsgSendCommandDword(98, sgUIState.dwNpcId);
	sgUIState.CurrentState = 10;
	tPos.dwX = 0;
	tPos.dwY = 0;
	UINPCMenuGetDialogPos(&tPos);
	sgUIState.hDialogWaiting = UIDialogCreateWithFrame(tPos.dwX, tPos.dwY, UINPCMenuOnWaitingCancel, 0, 0, 0, 1, 0, 0, 0, 1);
	sgUIState.dwWaitLimitTick = GetTickCount() + 60000;
	sgUIState.dwWaitEndTick = 0;
	UIDialogSetHighlightMode(sgUIState.hDialogWaiting, 0);
	UIDialogAddLine(sgUIState.hDialogWaiting, (const WCHAR *)D2LangStrGetStringByIndex(3353), 15, 0, 0, 1, NULL, FALSE);
	return TRUE;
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

static void __fastcall UINPCMenuCutToThreeLines(int nMenu)
{
	sgatNpcMenus[nMenu].nItems = 4;
	sgatNpcMenus[nMenu].awString[4] = 0;
	sgatNpcMenus[nMenu].apfn[4] = NULL;
}

static void __fastcall UINPCMenuAddIdentifyLine(int nMenu)
{
	sgatNpcMenus[nMenu].awString[1] = 4020;
	sgatNpcMenus[nMenu].apfn[1] = UINPCMenuOnIdentify;
	sgatNpcMenus[nMenu].nItems = 3;
}

static DWORD UINPCMenuSeedRand(DWORD *ptSeed, DWORD nMax)
{
	return SeedRand(ptSeed, nMax);
}

WORD UINPCMenuToLower(WORD wChar)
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
#line 3298
	D2ASSERT(sgUIState.hDialogInterrupt == NULL);
	tPos.dwX = 0;
	tPos.dwY = 0;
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

static BOOL UINPCMenuTestDeadHireling(void)
{
	return sgwNpcMenuHireName != 65535;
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
	sgUIState.dwPlayerGold = StatsUnitGetValue(UnitGetPlayer(), 14);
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
#line 3455
		ErrorManagerLog("log at %d %s\n", __LINE__, D2_THIS_FILE);
	}
	UINPCMenuSetActive(ptUnit);
	ptUnit->dwFlags0 &= ~CUNITFLAG_02;
	dwClass = ptUnit->dwClassId;
	UINPCMenuAddClassLines(dwClass, UINPCMenuGetFirstQuestRecord(), sgtNpcMenuLines.atLines100fc028, sgtNpcMenuLines.nLines100fc028[0]);
	UINPCMenuStopSound();
	switch (ptUnit->dwClassId)
	{
	case 150:
		if (StatsUnitGetValue(UnitGetPlayer(), 12) >= 8)
		{
			sgatNpcMenus[11].nItems = 3;
			sgatNpcMenus[11].apfn[1] = UINPCMenuOnHire;
			sgatNpcMenus[11].awString[1] = 3397;
		}
		UINPCMenuSetResurrectLine(11, UINPCMenuTestDeadHireling());
		break;
	case 198:
		UINPCMenuSetResurrectLine(8, UINPCMenuTestDeadHireling());
		break;
	case 252:
		UINPCMenuSetResurrectLine(24, UINPCMenuTestDeadHireling());
		break;
	case 367:
		UINPCMenuSetResurrectLine(21, UINPCMenuTestDeadHireling());
		break;
	case 515:
		UINPCMenuSetResurrectLine(43, UINPCMenuTestDeadHireling());
		break;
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

static __inline void UINPCMenuInsertLine(int nMenu, int nPos, WORD wString, PFNUIWIDGET pfn)
{
	int j;

	for (j = sgatNpcMenus[nMenu].nItems - 1; j >= nPos; j--)
	{
		sgatNpcMenus[nMenu].apfn[j + 1] = sgatNpcMenus[nMenu].apfn[j];
		sgatNpcMenus[nMenu].awString[j + 1] = sgatNpcMenus[nMenu].awString[j];
	}
	sgatNpcMenus[nMenu].nItems++;
	sgatNpcMenus[nMenu].apfn[nPos] = pfn;
	sgatNpcMenus[nMenu].awString[nPos] = wString;
}

BOOL __fastcall UINPCMenuSetResurrectLine(int nMenu, BOOL fAdd)
{
	int i;
	int j;

	if (!FogIsExpansion() || !GameIsExpansion())
		return FALSE;
	if (fAdd)
	{
		for (i = 0; i < sgatNpcMenus[nMenu].nItems; i++)
		{
			if (sgatNpcMenus[nMenu].apfn[i] == UINPCMenuOnResurrect)
				return TRUE;
		}
		for (i = 0; i < sgatNpcMenus[nMenu].nItems; i++)
		{
			if (sgatNpcMenus[nMenu].apfn[i] == UINPCMenuOnHire)
			{
				UINPCMenuInsertLine(nMenu, i, 5383, UINPCMenuOnResurrect);
				return TRUE;
			}
		}
		UINPCMenuInsertLine(nMenu, sgatNpcMenus[nMenu].nItems - 1, 5383, UINPCMenuOnResurrect);
		return TRUE;
	}
	for (i = 0; i < sgatNpcMenus[nMenu].nItems; i++)
	{
		if (sgatNpcMenus[nMenu].apfn[i] == UINPCMenuOnResurrect)
		{
			for (j = i; j < sgatNpcMenus[nMenu].nItems - 1; j++)
			{
				sgatNpcMenus[nMenu].apfn[j] = sgatNpcMenus[nMenu].apfn[j + 1];
				sgatNpcMenus[nMenu].awString[j] = sgatNpcMenus[nMenu].awString[j + 1];
			}
			sgatNpcMenus[nMenu].nItems--;
			return TRUE;
		}
	}
	return TRUE;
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
				if (StepTestGridBit(dwRecord, ptLines[i].dwQuest, ptLines[i].dwQuestFlag))
					fResult = ptLines[i].pfn();
			}
			else
			{
				if (!StepTestGridBit(dwRecord, ptLines[i].dwQuest, ptLines[i].dwQuestFlag))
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
	int nMax;
	BOOL fFull;

	if (D2CommonITEMSGetType(hItem) == 4 || !ITEMSTestRepairable(hItem))
		return FALSE;
	if (ITEMSTestTypeHasDurability(hItem))
	{
		nMax = (int)StatsUnitCalcMaxDurability(hItem);
		if (nMax && StatsUnitGetValue(hItem, 72) < nMax)
			return TRUE;
	}
	if (ITEMSGetTypeStackable(hItem) && StatsUnitGetValue(hItem, 70) < (int)ITEMSGetTypeMaxStack(hItem))
		return TRUE;
	if (ITEMSTestHasCharges(hItem, &fFull) && !fFull)
		return TRUE;
	return FALSE;
}

static BOOL UINPCMenuTestNotIdentifiable(UNIT *hItem)
{
	if (D2CommonITEMSGetType(hItem) == 4)
		return TRUE;
#line 2354
	if (ITEMSDataTestFlagsDebug(hItem, 16) == 1)
		return TRUE;
	if (ITEMSGetTypeQuest(hItem))
		return TRUE;
	return !ITEMSTestTypeIdentifiable(D2CommonITEMSGetType(hItem));
}

BOOL __fastcall UINPCMenuStartTransaction(UNIT *ptPlayer, UNIT *hItem, BOOL fOwn, int nX, int nY, DWORD dwKeyFlags, DWORD dwFromGrid, DWORD dwRepairAll)
{
	DWORD dwKind;
	DWORD dwInventory;
	int nClassId;
	int nLevel;

	nClassId = UINPCMenuGetActive()->dwClassId;
	if (dwRepairAll)
	{
		switch (nClassId)
		{
		case 154:
		case 178:
		case 253:
		case 257:
		case 511:
			if (!UIInvGetUnused6fbf8ac8())
				return TRUE;
			sgUIState.dwPrice = ITEMSGetAllRepairCosts(0, ptPlayer, nClassId, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, 0);
			sgUIState.Transaction = 3;
			sgNpcMenuTrade.bHasItem = 1;
			sgNpcMenuTrade.dwItemId = 0;
			SelectSetUnitHeld(NULL);
			sgUIState.field_e3 = (DWORD)nX;
			sgUIState.field_e7 = (DWORD)nY;
			UINPCMenuSendTransaction(TRUE, dwKeyFlags);
			return TRUE;
		default:
			return FALSE;
		}
	}
	if (D2CommonITEMSGetType(hItem) == 4)
		return FALSE;
	if (dwFromGrid && GetTickCount() - sgNpcMenuTrade.dwSendTick < 500)
		return FALSE;
	sgUIState.field_e3 = (DWORD)nX;
	sgUIState.field_e7 = (DWORD)nY;
	if (fOwn == 1)
	{
		switch (nClassId)
		{
		case 154:
		case 178:
		case 253:
		case 257:
		case 511:
			if (UIInvTestRepairMode())
			{
				if (!UINPCMenuTestRepairable(hItem))
					return FALSE;
				sgUIState.Transaction = 3;
				nLevel = StatsUnitGetValue(UnitGetPlayer(), 12);
				sgUIState.dwPrice = ITEMSGetPrice(hItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, nClassId, 3, nLevel);
				break;
			}
			nLevel = StatsUnitGetValue(UnitGetPlayer(), 12);
			sgUIState.dwPrice = ITEMSGetPrice(hItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, nClassId, 1, nLevel);
			if (!ITEMSTestSellable(hItem))
				return FALSE;
			sgUIState.Transaction = 2;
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
		case 512:
		case 513:
		case 514:
			nLevel = StatsUnitGetValue(UnitGetPlayer(), 12);
			sgUIState.dwPrice = ITEMSGetPrice(hItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, nClassId, 1, nLevel);
			if (!ITEMSTestSellable(hItem))
				return FALSE;
			sgUIState.Transaction = 2;
			break;
		case 244:
		case 245:
		case 246:
		case 265:
		case 520:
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
		if (INVENTORYGetCursorItem(dwInventory))
			return FALSE;
		sgUIState.Transaction = 1;
		dwKind = 0;
		if (sgUIState.dwTradeKind)
			dwKind = 2;
		nLevel = StatsUnitGetValue(UnitGetPlayer(), 12);
		sgUIState.dwPrice = ITEMSGetPrice(hItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, nClassId, dwKind, nLevel);
	}
	sgNpcMenuTrade.bHasItem = 1;
	sgNpcMenuTrade.dwItemId = hItem->dwId;
	sgNpcMenuTrade.dwItemClassId = hItem->dwClassId;
	SelectSetUnitHeld(NULL);
	if ((sgUIState.Transaction == 2 && dwFromGrid) || (sgUIState.Transaction == 1 && dwFromGrid))
	{
		UINPCMenuSendTransaction(TRUE, dwKeyFlags);
		return TRUE;
	}
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	sgUIState.CurrentState = 4;
	UINPCMenuCreateConfirm();
	return TRUE;
}
static void __fastcall UINPCMenuSendTransaction(BOOL fArg, DWORD dwKeyFlags)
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
	BOOL fCancelled;

	if (!sgNpcMenuTrade.bHasItem)
	{
#line 4211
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
		SoundInstCreateOrReuse(15, NULL, 0, 0, 0);
		break;
	default:
		sgUIState.CurrentState = 3;
		UIInvEndBuySellVerify();
		return;
	}
	wWord = 0;
	hItem = NULL;
	fCancelled = FALSE;
	sgUIState.dwItemAnswerPending = 0;
	if (!UIInvGetUnused6fbf8ac8())
	{
		hItem = UnitGetFromId(sgNpcMenuTrade.dwItemId, UNIT_ITEM);
		if (hItem)
		{
			wWord = (WORD)hItem->dwMode;
			if (sgUIState.Transaction == 2)
			{
				dwInventory = ((UNIT *)sgdwNpcMenu1013dfd0)->ptInventory;
				sgUIState.dwSoldFromCursor = INVENTORYGetCursorItem(dwInventory) == (DWORD)hItem;
			}
		}
		else
			fCancelled = TRUE;
	}
	if (!fCancelled)
	{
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
			if ((D2CommonITEMSIsA(hItem, 22) || D2CommonITEMSIsA(hItem, 76)) && (dwKeyFlags & 4))
				dwWord |= 0x80000000;
			MsgSendCommandFourDwords(50, sgUIState.dwNpcId, sgNpcMenuTrade.dwItemId, dwWord, sgUIState.dwPrice);
			sgUIState.dwBoughtItemSound = ItemGetSound(hItem);
		}
		else if (bCmd == 53)
		{
			if (UIInvGetUnused6fbf8ac8())
				MsgSendCommandFourDwords(bCmd, sgUIState.dwNpcId, sgNpcMenuTrade.dwItemId, wWord, 0x80000000);
			else if (hItem)
			{
				dwStat = StatsUnitGetValue(hItem, 72);
				MsgSendCommandFourDwords(53, sgUIState.dwNpcId, sgNpcMenuTrade.dwItemId, wWord, dwStat);
			}
			else
				MsgSendCommandFourDwords(53, sgUIState.dwNpcId, sgNpcMenuTrade.dwItemId, wWord, 0);
		}
		else
			MsgSendCommandFourDwords(bCmd, sgUIState.dwNpcId, sgNpcMenuTrade.dwItemId, wWord, sgUIState.dwPrice);
#line 4371
		D2ASSERT(sgUIState.hDialogWaiting == NULL);
		tPos.dwX = 0;
		tPos.dwY = 0;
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
#line 4608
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

void __fastcall UINPCMenuOnHireResult(void)
{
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
		switch (UINPCMenuGetActive()->dwClassId)
		{
		case 244:
		case 245:
		case 246:
		case 265:
		case 520:
			sgatNpcMenus[16].nItems = 2;
			sgatNpcMenus[17].nItems = 2;
			sgatNpcMenus[18].nItems = 2;
			sgatNpcMenus[19].nItems = 2;
			sgatNpcMenus[38].nItems = 2;
			break;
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
#line 4973
	D2ASSERT(sgUIState.hDialogResults == NULL);
	sgUIState.hDialogResults = UIDialogCreateWithFrame(CursorGetX(), CursorGetY(), UINPCMenuOnResultsContinue, 0, 0, 1, 1, 0, 0, 0, 1);
	UIDialogSetHighlightMode(sgUIState.hDialogResults, 1);
	UIDialogAddLine(sgUIState.hDialogResults, (const WCHAR *)D2LangStrGetStringByIndex(wString), 21, 0, 1, 1, NULL, FALSE);
	UIDialogAddLine(sgUIState.hDialogResults, (const WCHAR *)D2LangStrGetStringByIndex(3403), 15, 0, 0, 1, UINPCMenuOnResultsContinue, TRUE);
}

DWORD UINPCMenuGetPrice(UNIT *hItem, DWORD dwKind)
{
	int nLevel;

	nLevel = StatsUnitGetValue(UnitGetPlayer(), 12);
	return ITEMSGetPrice(hItem, GameGetDifficulty(), sgUIState.dwPlayerQuestRecord, UINPCMenuGetActive()->dwClassId, dwKind, nLevel);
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
	if (D2CommonITEMSGetType(ptItem) == 4)
		return FALSE;
	if (dwOwn)
	{
		dwItemClass = ptItem->dwClassId;
		if (!UINPCMenuGetActive())
			return FALSE;
		dwClass = UINPCMenuGetActive()->dwClassId;
		ItemTblsGetItemStats(dwItemClass);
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
		case 512:
		case 513:
		case 514:
			if (!ITEMSTestSellable(ptItem))
				return FALSE;
			*pdwValue = UINPCMenuGetPrice(ptItem, 1);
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
			*pdwValue = StepTestGridBit(sgUIState.dwPlayerQuestRecord, 4, 0) ? 0 : 100;
			wString = 3332;
			break;
		case 154:
		case 178:
		case 253:
		case 257:
		case 511:
			if (UIInvTestRepairMode())
			{
#line 5079
				if (!ITEMSDataTestFlagsDebug(ptItem, 16))
				{
					D2LangUnicodestrcat(pwszOut, (const WORD *)D2LangStrGetStringByIndex(4022));
					UIPrependColorCode(pwszOut, 1);
					return TRUE;
				}
				if (!UINPCMenuTestRepairable(ptItem))
					return FALSE;
				*pdwValue = UINPCMenuGetPrice(ptItem, 3);
				wString = 3330;
				break;
			}
			if (!ITEMSTestSellable(ptItem))
				return FALSE;
			*pdwValue = UINPCMenuGetPrice(ptItem, 1);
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
		*pdwValue = UINPCMenuGetPrice(ptItem, dwKind);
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

#line 5242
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
#line 5295
		D2ASSERT(0);
		return;
	}
	if (fTrade)
	{
	if (!sgNpcMenuTrade.bHasItem)
	{
#line 5303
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
		UINPCMenuSendTransaction(FALSE, 0);
		return TRUE;
	}
	SelectClear();
#line 5208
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

	sgwNpcMenuHireName = 65535;
	UINPCMenuShutdown();
	sgUIState.field_154 = 0;
	sgUIState.field_150 = 0;
	sgUIState.dwUpdateTick = GetTickCount();
	sgUIState.dwTradeKind = 0;
	memset(&sgUIState, 0, sizeof(sgUIState));
	sgUIState.dwPlayerQuestRecord = QuestRecordNew(0);
	sgUIState.dwGameQuestRecord = QuestRecordNew(0);
	sgUIState.CurrentState = 0;
	sprintf(szPath, "%s\\ui\\panel\\buysell", "DATA\\GLOBAL");
	sghNpcMenu1013dfcc = ArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\ui\\menu\\goldbtn", "DATA\\GLOBAL");
	sghNpcMenuGoldBtn = ArchiveLoadCel(szPath, 0);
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
	if (ptUnit->dwClassId == 534)
	{
		if (*MonsterGetAiIdSlot(MonsterGetAi(CMonsterData(ptUnit))) != (DWORD)-1)
			SoundInstCreateOrReuse(4603, ptUnit, 0, 0, 0);
		else
			SoundInstCreateOrReuse(4607, ptUnit, 0, 0, 0);
		return;
	}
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
	if (StepTestGridBit(sgUIState.dwPlayerQuestRecord, 12, 8))
		return;
	if (StepTestGridBit(sgUIState.dwPlayerQuestRecord, 12, 1))
		return;
	sgbNpcMenu1013dfd6 = 0;
	UnitWalkObjects(UINPCMenuMarkUnitOfClassMode);
	if (sgbNpcMenu1013dfd6)
		return;
	SoundInstCreateOrReuse(3983, ptUnit, 0, 0, 0);
}

void __fastcall UINPCMenuOnScrollTextEnd(DWORD dwUnitId)
{
	UNIT *ptNpc;

	if (dwUnitId != sgUIState.dwNpcId)
	{
#line 5582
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
		if (ptCmd->awClass[i] == 575)
			continue;
		for (j = 0; j < nRecords; j++)
		{
			if (sgatNpcRecords[j].dwClass == ptCmd->awClass[i])
				sgatNpcRecords[j].field_12 = 1;
		}
	}
}

void __fastcall UINPCMenu2a640(WORD wName, DWORD dwValue)
{
	sgwNpcMenuHireName = wName;
	sgdwNpcMenuHireValue = dwValue;
	if (wName != 65535)
		return;
	UINPCMenuSetResurrectLine(11, FALSE);
	UINPCMenuSetResurrectLine(8, FALSE);
	UINPCMenuSetResurrectLine(24, FALSE);
	UINPCMenuSetResurrectLine(21, FALSE);
	UINPCMenuSetResurrectLine(43, FALSE);
}

void __fastcall UINPCMenuReopenAfterHireList(void)
{
	if (!sgUIState.ptList)
		return;
	if (sgUIState.hDialogHireList)
	{
		UIDialogDestroy(sgUIState.hDialogHireList);
		if (sgUIState.ptList)
			delete sgUIState.ptList;
		sgUIState.ptList = NULL;
		sgUIState.hDialogHireList = NULL;
	}
	UINPCMenuCreateMainMenu();
}

