#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\QuestLog.cpp"
#include "D2Client.h"
#include "D2Macros.h"

#pragma pack(push, 1)
struct QUESTLOGREC
{
 	BYTE		bShown;
 	DWORD		dwQuestRecordIndex;
 	WORD		wNameId;
 	Unicode		wszText[300];
 	WORD		wSpeechId;
 	BYTE		bSlot;
 	BYTE		bPicture;
 	BYTE		bStatusChanged;
 	BYTE		bHasText;
 	BYTE		bStatus;
        DWORD           dwPictureState;
};

struct QUESTLOGMSG
{
 	BYTE		bCmd;
 	BYTE		abStatus[41];
};

struct QUESTLOGSTATE
{
 	int			anActSelectedSlots[5];
 	BYTE		unobserved_014[4];
 	DWORD		dwPanelState;
 	BYTE		unobserved_01c[4];
        int                     nPageActiveButtonCount;
 	DWORD		field_01c;
 	DWORD		field_020;
 	DWORD		field_02c;
 	BYTE		bOpenButtonHeld;
 	BYTE		bSlotButtonHeld;
 	BYTE		bCloseButtonHeld;
 	BYTE		bTextActive;
 	BYTE		bSpeechButtonHeld;
 	int			nHeldSlot;
 	int			nSelectedSlot;
 	int			anActClickedSlots[5];
 	HCELFILE	hQuestSockets;
 	HCELFILE	hQuestBackground;
 	HCELFILE	hQuestTabs;
 	HCELFILE	hQuestDone;
 	HCELFILE	ahQuestPictures[27];
 	HCELFILE	hQuestLast;
 	HCELFILE	hInvPs;
 	QUESTLOGMSG	tMsg;
 	BYTE		unobserved_0ff;
 	BYTE		abStatusShown[41];
 	QUESTLOGREC	atRecs[6];
 	DWORD		adwDoneFrames[6];
 	DWORD		adwDoneFrameTicks[6];
 	int			nActShown;
 	DWORD		dwCloseTick;
 	BYTE		fClassSetsALoaded;
 	BYTE		fClassSetsBLoaded;
 	BYTE		fQuestUnitPending;
 	BYTE		fQuestUnitSpawned;
 	DWORD		dwQuestUnitId;
 	DWORD		dwQuestUnitArg;
 	BYTE		unobserved_fe9[3];
 	DWORD		field_fac;
 	DWORD		field_fb0;
};

struct QUESTLOGSTATUS
{
 	WORD		wShortDescriptionId;
 	WORD		wSpeechId;
};

struct QUESTLOGDESC
{
        WORD            wNameId;
 	WORD		wSpeechId;
 	WORD		field_04;
 	QUESTLOGSTATUS	QuestStatus[14];
 	WORD		unobserved_3e;
};

struct QUESTLOGQUEST
{
 	BYTE		bInLog;
 	BYTE		bPicture;
 	BYTE		bSlot;
 	BYTE		bAct;
 	const QUESTLOGDESC *ptDesc;
 	DWORD		dwQuestId;
 	DWORD		dwQuestRecordIndex;
};
#pragma pack(pop)

struct QUESTLOGBUTTONPOSITIONT
{
 	int			nPictureX;
 	int			nPictureY;
 	int			nButtonX;
 	int			nButtonY;
};

struct QUESTLOGRECT
{
 	int			nLeft;
 	int			nRight;
 	int			nTop;
 	int			nBottom;
 	int			nTextY;
};

static QUESTLOGRECT sgatCloseButtonRects[4] =
{
	{ 40, 75, gnScreenHeight - 140, gnScreenHeight - 105, gnScreenHeight - 143 },
	{ gnScreenWidth / 2 + 40, gnScreenWidth / 2 + 75, gnScreenHeight - 140, gnScreenHeight - 105, gnScreenHeight - 143 },
	{ 40, 75, gnScreenHeight - 195, gnScreenHeight - 160, gnScreenHeight - 198 },
	{ gnScreenWidth / 2 + 40, gnScreenWidth / 2 + 75, gnScreenHeight - 195, gnScreenHeight - 160, gnScreenHeight - 198 },
};

static const char *sgapszQuestPictureNames[27] =
{
	"a1q1",
	"a1q2",
	"a1q3",
	"a1q4",
	"a1q5",
	"a1q6",
	"a2q1",
	"a2q2",
	"a2q3",
	"a2q4",
	"a2q5",
	"a2q6",
	"a3q1",
	"a3q2",
	"a3q3",
	"a3q4",
	"a3q5",
	"a3q6",
	"a4q1",
	"a4q2",
	"a4q3",
	"a5q1",
	"a5q2",
	"a5q3",
	"a5q4",
	"a5q5",
	"a5q6",
};
static QUESTLOGDESC sgatQuestDescs[28] =
{
	{
		3714,
		76,
		4,
		{
			{ 3735, 64 },
			{ 3736, 64 },
			{ 3737, 64 },
			{ 3738, 64 },
			{ 3740, 64 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3740, 64 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 64 },
		},
	},
	{
		3715,
		92,
		2,
		{
			{ 3741, 81 },
			{ 3742, 81 },
			{ 3743, 81 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3743, 81 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 81 },
		},
	},
	{
		3716,
		163,
		65535,
		{
			{ 3755, 146 },
			{ 3756, 146 },
			{ 3733, 146 },
			{ 3732, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3757, 163 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 146 },
		},
	},
	{
		3717,
		123,
		65535,
		{
			{ 3744, 97 },
			{ 3745, 97 },
			{ 3746, 97 },
			{ 3747, 97 },
			{ 3748, 97 },
			{ 3749, 97 },
			{ 3734, 97 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3750, 97 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 97 },
		},
	},
	{
		3718,
		127,
		65535,
		{
			{ 3751, 127 },
			{ 3754, 127 },
			{ 3752, 127 },
			{ 3753, 127 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 127 },
		},
	},
	{
		3719,
		184,
		9,
		{
			{ 3758, 166 },
			{ 3759, 166 },
			{ 3761, 166 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3760, 166 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 184 },
		},
	},
	{
		923,
		334,
		2,
		{
			{ 941, 304 },
			{ 942, 304 },
			{ 943, 304 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 943, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 304 },
		},
	},
	{
		924,
		339,
		65535,
		{
			{ 944, 3725 },
			{ 945, 335 },
			{ 946, 338 },
			{ 948, 3725 },
			{ 947, 339 },
			{ 947, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3730, 3725 },
			{ 947, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 339 },
		},
	},
	{
		925,
		3725,
		65535,
		{
			{ 950, 3725 },
			{ 951, 3725 },
			{ 952, 348 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 952, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		926,
		3725,
		65535,
		{
			{ 954, 3725 },
			{ 953, 373 },
			{ 953, 377 },
			{ 955, 377 },
			{ 956, 396 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 956, 396 },
			{ 3728, 396 },
			{ 3727, 3725 },
			{ 3726, 396 },
		},
	},
	{
		927,
		3725,
		65535,
		{
			{ 957, 3725 },
			{ 958, 3725 },
			{ 3726, 3725 },
			{ 959, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 959, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		928,
		442,
		4,
		{
			{ 960, 430 },
			{ 962, 431 },
			{ 10828, 431 },
			{ 964, 431 },
			{ 965, 302 },
			{ 966, 442 },
			{ 961, 396 },
			{ 3729, 3725 },
			{ 3730, 3725 },
			{ 965, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 442 },
		},
	},
	{
		929,
		3725,
		65535,
		{
			{ 967, 465 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
		},
	},
	{
		930,
		564,
		65535,
		{
			{ 968, 549 },
			{ 969, 549 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3730, 3725 },
			{ 3729, 3725 },
			{ 3725, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		931,
		548,
		65535,
		{
			{ 970, 543 },
			{ 971, 543 },
			{ 972, 543 },
			{ 973, 543 },
			{ 974, 543 },
			{ 975, 548 },
			{ 976, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		932,
		587,
		65535,
		{
			{ 993, 3725 },
			{ 977, 571 },
			{ 978, 571 },
			{ 979, 571 },
			{ 980, 587 },
			{ 981, 587 },
			{ 3730, 3725 },
			{ 3729, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 587 },
		},
	},
	{
		933,
		3725,
		4,
		{
			{ 982, 3725 },
			{ 983, 527 },
			{ 984, 529 },
			{ 985, 531 },
			{ 986, 534 },
			{ 3729, 3725 },
			{ 3730, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		934,
		3725,
		3,
		{
			{ 994, 3725 },
			{ 987, 594 },
			{ 988, 594 },
			{ 989, 594 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 989, 594 },
			{ 3728, 626 },
			{ 3727, 3725 },
			{ 3726, 626 },
		},
	},
	{
		935,
		3725,
		4,
		{
			{ 995, 3725 },
			{ 990, 628 },
			{ 991, 628 },
			{ 992, 628 },
			{ 935, 628 },
			{ 3729, 3725 },
			{ 3730, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3728, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		937,
		675,
		65535,
		{
			{ 996, 670 },
			{ 997, 670 },
			{ 998, 670 },
			{ 999, 675 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 999, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 676 },
		},
	},
	{
		938,
		3725,
		65535,
		{
			{ 1004, 681 },
			{ 1005, 681 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		939,
		3725,
		65535,
		{
			{ 1000, 678 },
			{ 1001, 678 },
			{ 1002, 678 },
			{ 1000, 679 },
			{ 3725, 3725 },
			{ 3729, 3725 },
			{ 3730, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3728, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		22618,
		3725,
		65535,
		{
			{ 22619, 20077 },
			{ 22620, 20077 },
			{ 22621, 20077 },
			{ 21786, 20090 },
			{ 3725, 3725 },
			{ 3729, 3725 },
			{ 3730, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 21786, 20090 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		22622,
		3725,
		65535,
		{
			{ 22623, 20096 },
			{ 22624, 20104 },
			{ 22625, 20096 },
			{ 22626, 20096 },
			{ 21789, 20096 },
			{ 3729, 3725 },
			{ 3730, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 22625, 20096 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		22627,
		3725,
		65535,
		{
			{ 22628, 20116 },
			{ 21788, 20116 },
			{ 22629, 20116 },
			{ 22630, 20116 },
			{ 22631, 20116 },
			{ 22632, 20116 },
			{ 3730, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 22631, 20116 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		22633,
		3725,
		65535,
		{
			{ 22634, 20137 },
			{ 21787, 20137 },
			{ 22635, 20137 },
			{ 22636, 20137 },
			{ 21790, 20148 },
			{ 3729, 3725 },
			{ 3730, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 21790, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		22637,
		3725,
		3,
		{
			{ 22638, 20153 },
			{ 22639, 20153 },
			{ 22640, 20002 },
			{ 22639, 20002 },
			{ 3725, 3725 },
			{ 3729, 3725 },
			{ 3730, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 22639, 20002 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
	{
		22641,
		3725,
		65535,
		{
			{ 21792, 20169 },
			{ 21881, 20169 },
			{ 22643, 20169 },
			{ 22644, 20169 },
			{ 22645, 20169 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3725, 3725 },
			{ 3728, 3725 },
			{ 3728, 3725 },
			{ 3727, 3725 },
			{ 3726, 3725 },
		},
	},
};
static QUESTLOGBUTTONPOSITIONT sgQuestLogButtonPositions[6] =
{
	{ 26, 121, 32, 65 },
	{ 123, 121, 128, 65 },
	{ 220, 121, 224, 65 },
	{ 26, 218, 32, 163 },
	{ 123, 218, 128, 163 },
	{ 220, 218, 224, 163 },
};
static int sgaanActPictureRanges[5][2] = { { 0, 5 }, { 6, 11 }, { 12, 17 }, { 18, 20 }, { 21, 26 } };
static QUESTLOGQUEST sgatQuestLogQuests[41] =
{
	{ 0, 0, 0, 0, NULL, 37, 0 },
	{ 1, 0, 0, 0, &sgatQuestDescs[0], 1, 1 },
	{ 1, 1, 1, 0, &sgatQuestDescs[1], 2, 2 },
	{ 1, 2, 4, 0, &sgatQuestDescs[2], 3, 3 },
	{ 1, 3, 2, 0, &sgatQuestDescs[3], 4, 4 },
	{ 1, 4, 3, 0, &sgatQuestDescs[4], 5, 5 },
	{ 1, 5, 5, 0, &sgatQuestDescs[5], 6, 6 },
	{ 0, 0, 0, 0, NULL, 37, 7 },
	{ 0, 0, 0, 1, NULL, 37, 8 },
	{ 1, 6, 0, 1, &sgatQuestDescs[6], 8, 9 },
	{ 1, 7, 1, 1, &sgatQuestDescs[7], 9, 10 },
	{ 1, 8, 2, 1, &sgatQuestDescs[8], 10, 11 },
	{ 1, 9, 3, 1, &sgatQuestDescs[9], 11, 12 },
	{ 1, 10, 4, 1, &sgatQuestDescs[10], 12, 13 },
	{ 1, 11, 5, 1, &sgatQuestDescs[11], 13, 14 },
	{ 0, 0, 0, 1, NULL, 37, 15 },
	{ 0, 0, 0, 2, NULL, 37, 16 },
	{ 1, 12, 3, 2, &sgatQuestDescs[13], 15, 17 },
	{ 1, 13, 2, 2, &sgatQuestDescs[14], 16, 18 },
	{ 1, 14, 1, 2, &sgatQuestDescs[15], 17, 19 },
	{ 1, 15, 0, 2, &sgatQuestDescs[16], 18, 20 },
	{ 1, 16, 4, 2, &sgatQuestDescs[17], 19, 21 },
	{ 1, 17, 5, 2, &sgatQuestDescs[18], 20, 22 },
	{ 0, 0, 0, 2, NULL, 37, 23 },
	{ 0, 0, 0, 3, NULL, 37, 24 },
	{ 1, 18, 0, 3, &sgatQuestDescs[19], 22, 25 },
	{ 1, 20, 2, 3, &sgatQuestDescs[20], 23, 26 },
	{ 1, 19, 1, 3, &sgatQuestDescs[21], 24, 27 },
	{ 0, 0, 0, 3, NULL, 37, 28 },
	{ 0, 0, 0, 9, NULL, 37, 29 },
	{ 0, 0, 0, 9, NULL, 37, 30 },
	{ 0, 0, 0, 9, NULL, 37, 31 },
	{ 0, 0, 0, 9, NULL, 37, 32 },
	{ 0, 0, 0, 9, NULL, 37, 33 },
	{ 0, 0, 0, 4, NULL, 30, 34 },
	{ 1, 21, 0, 4, &sgatQuestDescs[22], 31, 35 },
	{ 1, 22, 1, 4, &sgatQuestDescs[23], 32, 36 },
	{ 1, 23, 2, 4, &sgatQuestDescs[24], 33, 37 },
	{ 1, 24, 3, 4, &sgatQuestDescs[25], 34, 38 },
	{ 1, 25, 4, 4, &sgatQuestDescs[26], 35, 39 },
	{ 1, 26, 5, 4, &sgatQuestDescs[27], 36, 40 },
};
static int sgnQuestDoneOffsetY = -1;
static int sgnQuestSocketOffsetY = -1;
static int sgnQuestTextX = 16;
static int sgnQuestTitleY = 248;
static int sgnQuestTextY = 270;
static struct QUESTLOGBLOCK
{
	QUESTLOGSTATE QuestLog;
} sgtQuestLogBlock;
typedef QUESTLOGSTATE T_sgQuestLog;
#define sgQuestLog (*(T_sgQuestLog *)((BYTE *)&sgtQuestLogBlock + 0))

static void __fastcall UIQuestLogUnloadCels(void);
BYTE __fastcall ClientGetVideoBusy(void);
extern int gnUiPanelX;
extern int gnUiPanelY;
static void __fastcall UIQuestLogFillRecord(QUESTLOGREC *ptRec);
static void __fastcall UIQuestLogSelectAct(int nAct);
static void __fastcall UIQuestLogBuildActRecords(int nAct, BOOL fReset);
static BOOL __fastcall UIQuestLogOnQuestionAnswered(DWORD dwContext, BOOL fByInput, DWORD dwButtonDown);
static void __fastcall UIQuestLogClearCainUnitFlag(UNIT *ptUnit);
static void __fastcall UIQuestLogClearAct5UnitFlag(UNIT *ptUnit);
void __fastcall ClientSetPlaySecondVideo(void);
void __fastcall GameSetVideoLeave(BOOL fValue);
DWORD __fastcall ItemGetSoundByIndex(BYTE bSound);
void __fastcall UIQuestLogTogglePanel(BOOL fMoveCursor);
void __fastcall UITextEndInputFromPanel(void);
void __fastcall QuestsFXSetGameEndsTime(int nSeconds);
static void __fastcall UIQuestLogLoadCels(void);

void __fastcall UIQuestLogInit(void)
{
	int i;

	SRegSaveValue("Diablo II", "GAMEOVER", 0, 0);
	sgQuestLog.dwPanelState = 0;
	sgQuestLog.hQuestBackground = NULL;
	sgQuestLog.hQuestTabs = NULL;
	sgQuestLog.hQuestSockets = NULL;
	sgQuestLog.hQuestDone = NULL;
	sgQuestLog.hInvPs = NULL;
	sgQuestLog.hQuestLast = NULL;
	for (i = 0; i < 27; i++)
		sgQuestLog.ahQuestPictures[i] = NULL;
	sgQuestLog.field_01c = 0;
	sgQuestLog.field_02c = 0;
	sgQuestLog.dwCloseTick = 0;
	for (i = 0; i < 41; i++)
	{
		sgQuestLog.tMsg.abStatus[i] = 0;
		sgQuestLog.abStatusShown[i] = 0;
	}
	sgQuestLog.bSlotButtonHeld = 0;
	sgQuestLog.bCloseButtonHeld = 0;
	sgQuestLog.bOpenButtonHeld = 0;
	sgQuestLog.bSpeechButtonHeld = 0;
	sgQuestLog.fClassSetsALoaded = 0;
	sgQuestLog.fClassSetsBLoaded = 0;
	sgQuestLog.fQuestUnitPending = 0;
	sgQuestLog.fQuestUnitSpawned = 0;
	sgQuestLog.bTextActive = 0;
	sgQuestLog.nHeldSlot = -1;
	for (i = 0; i < 5; i++)
		sgQuestLog.anActClickedSlots[i] = -1;
}

void __fastcall UIQuestLogShutdown(void)
{
	UIQuestLogUnloadCels();
}

static void __fastcall UIQuestLogUnloadCels(void)
{
	int i;

	if (sgQuestLog.hQuestBackground)
	{
		ArchiveFreeCel(sgQuestLog.hQuestBackground);
		sgQuestLog.hQuestBackground = NULL;
	}
	if (sgQuestLog.hQuestTabs)
	{
		ArchiveFreeCel(sgQuestLog.hQuestTabs);
		sgQuestLog.hQuestTabs = NULL;
	}
	if (sgQuestLog.hQuestLast)
	{
		ArchiveFreeCel(sgQuestLog.hQuestLast);
		sgQuestLog.hQuestLast = NULL;
	}
	if (sgQuestLog.hQuestSockets)
	{
		ArchiveFreeCel(sgQuestLog.hQuestSockets);
		sgQuestLog.hQuestSockets = NULL;
	}
	if (sgQuestLog.hQuestDone)
	{
		ArchiveFreeCel(sgQuestLog.hQuestDone);
		sgQuestLog.hQuestDone = NULL;
	}
	if (sgQuestLog.hInvPs)
	{
		ArchiveFreeCel(sgQuestLog.hInvPs);
		sgQuestLog.hInvPs = NULL;
	}
	for (i = 0; i < 27; i++)
		if (sgQuestLog.ahQuestPictures[i])
		{
			ArchiveFreeCel(sgQuestLog.ahQuestPictures[i]);
			sgQuestLog.ahQuestPictures[i] = NULL;
		}
}

static __inline void UIQuestLogDrawClose(void)
{
	if (sgQuestLog.dwPanelState == 2)
	{
		sgQuestLog.dwPanelState = 0;
		sgQuestLog.bOpenButtonHeld = 0;
		sgQuestLog.bTextActive = 0;
	}
	UIQuestLogUnloadCels();
	UIChangeState(15, 1, 0);
}

static inline DWORD UIQuestLogMonstersLeft(const QUESTLOGDESC *pQuestLog)
{
	if (pQuestLog->wNameId == 3714)
		return sgQuestLog.field_01c;
	return 0;
}

void __fastcall UIQuestLogDraw(void)
{
	D2CELCONTEXT tCelContext;
	const QUESTLOGQUEST *ptQuest;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	const WORD *pwszName;

	DWORD dwTick;
	DWORD hQuest;
	int nSlot;
	int nSelected, nRec;
	int nX, nY, nFrame;
	int nQuest;
	int nTabY;
	int i, k;
	BYTE fShown;
	BYTE fDone;
	BYTE fAllowed;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	if (UnitTestNoControlUnitOrDead())
	{
		UIQuestLogDrawClose();
		return;
	}
	if (UIGetState(18))
	{
		UIQuestLogDrawClose();
		return;
	}
	if (ClientGetVideoBusy())
	{
		UIQuestLogDrawClose();
		return;
	}
	if (!sgQuestLog.hQuestBackground)
	{
		UIQuestLogLoadCels();
		UIQuestLogBuildActRecords(0, TRUE);
	}
	if (sgQuestLog.hQuestBackground)
	{
		tCelContext.hCelFile = sgQuestLog.hQuestBackground;
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0);
		tCelContext.dwFrame = 1;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 256, gnScreenHeight + gnUiPanelY - 224, -1, 5, 0);
		tCelContext.dwFrame = 2;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0);
		tCelContext.dwFrame = 3;
		D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 256, gnScreenHeight + gnUiPanelY - 48, -1, 5, 0);
	}
	if (sgQuestLog.hQuestTabs)
	{
		int anTabX[5];

		tCelContext.hCelFile = sgQuestLog.hQuestTabs;
		for (i = 0; i < 5; i++)
		{
			nTabY = 0;
			if (FogIsExpansion() && GameIsExpansion())
			{
				nTabY = 1;
				anTabX[0] = 5;
				anTabX[1] = 67;
				anTabX[2] = 129;
				anTabX[3] = 191;
				anTabX[4] = 253;
			}
			else
			{
				anTabX[0] = 5;
				anTabX[1] = 82;
				anTabX[2] = 159;
				anTabX[3] = 236;
				if (i > 3)
					break;
			}
			if (i == sgQuestLog.nActShown)
			{
				tCelContext.dwFrame = 2 * i;
				D2GfxScaleDrawCel(&tCelContext, anTabX[i] + gnUiPanelX, gnScreenHeight + gnUiPanelY + nTabY - 448, -1, 5, 0);
			}
			else
			{
				fAllowed = TRUE;
				switch (i)
				{
				case 1:
					if (StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 7, 0))
						break;
					continue;
				case 2:
					if (StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 15, 0))
						break;
					continue;
				case 3:
					if (StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 23, 0))
						break;
					continue;
				case 4:
					if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 26, 0))
						fAllowed = FALSE;
					if (FogIsExpansion() && GameIsExpansion() && fAllowed)
						break;
					continue;
				}
				tCelContext.dwFrame = 2 * i + 1;
				D2GfxScaleDrawCel(&tCelContext, anTabX[i] + gnUiPanelX, gnScreenHeight + gnUiPanelY + nTabY - 448, -1, 5, 0);
			}
		}
	}
	for (i = 0; i < 6; i++)
		for (k = 0; k < 927; k++)
			((DWORD *)sgQuestLog.atRecs)[k] = 0;
	fShown = FALSE;
	if (sgQuestLog.nActShown < 5)
	{
		sgQuestLog.nPageActiveButtonCount = 0;
		nQuest = 0;
		fDone = FALSE;
		ptQuest = sgatQuestLogQuests;
		do
		{
			nSlot = -1;
			if (ptQuest->bAct == sgQuestLog.nActShown && ptQuest->bInLog && ptQuest->bPicture < 27 && sgQuestLog.ahQuestPictures[ptQuest->bPicture] && sgQuestLog.nPageActiveButtonCount < 6)
			{
				sgQuestLog.atRecs[sgQuestLog.nPageActiveButtonCount].dwQuestRecordIndex
					= ptQuest->dwQuestRecordIndex;
				UIQuestLogFillRecord(&sgQuestLog.atRecs[sgQuestLog.nPageActiveButtonCount]);
				switch (sgQuestLog.atRecs[sgQuestLog.nPageActiveButtonCount].dwPictureState)
				{
				case 0:
					sgQuestLog.atRecs[sgQuestLog.nPageActiveButtonCount].bShown = 1;
					nFrame = (int)sgQuestLog.adwDoneFrames[sgQuestLog.nPageActiveButtonCount];
					if (nFrame >= 25)
					{
						nFrame = 24;
						hQuest = UINPCMenuGetFirstQuestRecord();
						QuestRecordSetBit(hQuest, ptQuest->dwQuestRecordIndex, 12);
						MsgSendCommandWord(88, (WORD)ptQuest->dwQuestRecordIndex);
					}
					tCelContext.dwFrame = (DWORD)nFrame;
					tCelContext.hCelFile = sgQuestLog.ahQuestPictures[ptQuest->bPicture];
					D2GfxScaleDrawCel(&tCelContext, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureX + gnUiPanelX, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureY - gnUiPanelY, -1, 5, 0);
					dwTick = GetTickCount();
					if (!sgQuestLog.adwDoneFrameTicks[sgQuestLog.nPageActiveButtonCount])
						sgQuestLog.adwDoneFrameTicks[sgQuestLog.nPageActiveButtonCount] = dwTick;
					if (dwTick - sgQuestLog.adwDoneFrameTicks[sgQuestLog.nPageActiveButtonCount] > 100)
					{
						sgQuestLog.adwDoneFrameTicks[sgQuestLog.nPageActiveButtonCount] = dwTick;
						sgQuestLog.adwDoneFrames[sgQuestLog.nPageActiveButtonCount]++;
						if (sgQuestLog.adwDoneFrames[sgQuestLog.nPageActiveButtonCount] == 1 && FogIsExpansion())
							SoundInstCreateOrReuse(14, NULL, 0, 0, 0);
					}
					nSlot = ptQuest->bSlot;
					sgQuestLog.nPageActiveButtonCount++;
					break;
				case 1:
					sgQuestLog.atRecs[sgQuestLog.nPageActiveButtonCount].bShown = 1;
					if (sgQuestLog.nHeldSlot == ptQuest->bSlot)
					{
						tCelContext.hCelFile = sgQuestLog.hQuestDone;
						tCelContext.dwFrame = ptQuest->bPicture;
						D2GfxScaleDrawCel(&tCelContext, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureX + (int)sgQuestLog.field_fac + gnUiPanelX, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureY - gnUiPanelY + sgnQuestDoneOffsetY, -1, 5, 0);
					}
					else
					{
						tCelContext.dwFrame = 24;
						tCelContext.hCelFile = sgQuestLog.ahQuestPictures[ptQuest->bPicture];
						D2GfxScaleDrawCel(&tCelContext, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureX + gnUiPanelX, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureY - gnUiPanelY, -1, 5, 0);
					}
					nSlot = ptQuest->bSlot;
					sgQuestLog.nPageActiveButtonCount++;
					break;
				case 2:
					sgQuestLog.atRecs[sgQuestLog.nPageActiveButtonCount].bShown = 1;
					tCelContext.dwFrame = 26;
					tCelContext.hCelFile = sgQuestLog.ahQuestPictures[ptQuest->bPicture];
					D2GfxScaleDrawCel(&tCelContext, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureX + gnUiPanelX, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureY - gnUiPanelY, -1, 5, 0);
					nSlot = ptQuest->bSlot;
					sgQuestLog.nPageActiveButtonCount++;
					break;
				case 3:
					if (sgQuestLog.atRecs[sgQuestLog.nPageActiveButtonCount].wNameId == 928 && sgQuestLog.atRecs[sgQuestLog.nPageActiveButtonCount].bStatus == 7)
						fShown = TRUE;
					sgQuestLog.atRecs[sgQuestLog.nPageActiveButtonCount].bShown = 1;
					tCelContext.hCelFile = sgQuestLog.ahQuestPictures[ptQuest->bPicture];
					tCelContext.dwFrame = sgQuestLog.nHeldSlot == ptQuest->bSlot ? 25 : 0;
					D2GfxScaleDrawCel(&tCelContext, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureX + gnUiPanelX, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureY - gnUiPanelY, -1, 5, 0);
					nSlot = ptQuest->bSlot;
					sgQuestLog.nPageActiveButtonCount++;
					break;
				}
				tCelContext.hCelFile = sgQuestLog.hQuestSockets;
				if (nSlot == sgQuestLog.nSelectedSlot)
				{
					tCelContext.dwFrame = 1;
					D2GfxScaleDrawCel(&tCelContext, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureX + gnUiPanelX - 4, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureY - gnUiPanelY + sgnQuestSocketOffsetY + 5, -1, 5, 0);
				}
				else
				{
					tCelContext.dwFrame = 0;
					D2GfxScaleDrawCel(&tCelContext, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureX + gnUiPanelX - 4, sgQuestLogButtonPositions[ptQuest->bSlot].nPictureY - gnUiPanelY + (int)sgQuestLog.field_fb0 + 5, -1, 5, 0);
				}
			}
			nQuest++;
			if (nQuest > 41 || sgQuestLog.nPageActiveButtonCount >= 6)
				fDone = TRUE;
			ptQuest++;
		} while (!fDone);
		if (fShown && sgQuestLog.nSelectedSlot == 5)
		{
			tCelContext.hCelFile = sgQuestLog.hInvPs;
			nFrame = (int)sgQuestLog.field_020;
			tCelContext.dwFrame = (DWORD)nFrame;
			if (nFrame < 0 || nFrame > 6)
				tCelContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 110, gnScreenHeight + gnUiPanelY - 110, -1, 3, 0);
		}
	}
	D2WinFontSet(8);
	nSelected = sgQuestLog.nSelectedSlot;
	if (nSelected != -1 && nSelected < 6 && nSelected < sgQuestLog.nPageActiveButtonCount)
	{
		nRec = -1;
		for (i = 0; i < sgQuestLog.nPageActiveButtonCount; i++)
			if (sgQuestLog.atRecs[i].bSlot == nSelected)
			{
				nRec = i;
				break;
			}
		if (nRec != -1 && sgQuestLog.atRecs[nRec].bShown)
		{
			if (sgQuestLog.atRecs[nRec].wNameId != 3724)
			{
				pwszName = (const WORD *)D2LangStrGetStringByIndex(sgQuestLog.atRecs[nRec].wNameId);
				D2WinFontDrawText(pwszName, gnUiPanelX - D2WinFontGetTextWidth(pwszName) / 2 + 160, sgnQuestTitleY - gnUiPanelY, 0, 0);
			}
			if (!sgQuestLog.bTextActive && sgQuestLog.atRecs[nRec].wszText[0].wChar)
			{
				DWORD dwLines;

				ptLine = (TEXTLINE *)D2WinFontBreakText((const WCHAR *)sgQuestLog.atRecs[nRec].wszText, &dwLines, 270);
				if (ptLine)
				{
					k = 0;
					do
					{
						D2WinFontDrawText(ptLine->pwszText, gnUiPanelX + sgnQuestTextX, k * 20 - gnUiPanelY + sgnQuestTextY, 0, 0);
						ptNext = ptLine->ptNext;
#line 2255
						D2FREE2(ptLine->pwszText);
						D2FREE2(ptLine);
						k++;
						ptLine = ptNext;
					}
					while (ptNext);
				}
			}
		}
	}
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = sgQuestLog.bCloseButtonHeld ? 11 : 10;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 278, gnScreenHeight + gnUiPanelY - 58, -1, 5, 0);
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	nX -= gnUiPanelX;
	nY += gnUiPanelY;
	if (nX >= 278 && nX <= 313 && nY >= 392 && nY <= 425)
	{
		D2WinFontSet(9);
		pwszName = (const WORD *)D2LangStrGetStringByIndex(4144);
		D2WinFontSetHoverText(pwszName, gnUiPanelX + 296, gnScreenHeight + gnUiPanelY - 95, 0, 1);
	}
	tCelContext.hCelFile = sgQuestLog.hQuestLast;
	tCelContext.dwFrame = sgQuestLog.bSpeechButtonHeld ? 1 : 0;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 226, gnScreenHeight + gnUiPanelY - 58, -1, 5, 0);
	if (nX > 229 && nX < 260 && nY > 390 && nY < 424)
	{
		pwszName = (const WORD *)D2LangStrGetStringByIndex(3720);
		D2WinFontSet(9);
		D2WinFontSetHoverText(pwszName, gnUiPanelX + 241, gnScreenHeight + gnUiPanelY - 95, 0, 1);
	}
}

#define StrGetStringByIndex(nString)	((const WORD *)StrGetStringByIndexRaw(nString))
#define QUESTLOG_MAX_CHARS	300
#define strQuestA1Q140		3739

static void __fastcall UIQuestLogFillRecord(QUESTLOGREC *ptRec)
{
	const QUESTLOGDESC *pQuestLog;
	const WORD *pszTemplate;

	DWORD hQuest;
	DWORD hQuest2;
	DWORD fStarted;
	DWORD fDone;
	DWORD fRewarded;
	int nIndex, i;
	WORD wStringId;
	BYTE bStatus;

	ptRec->wNameId = 3724;
	ptRec->wSpeechId = 3724;
	ptRec->wszText[0].wChar = 0;
	ptRec->bStatusChanged = 0;
	ptRec->bHasText = 0;
	nIndex = -1;
	for (i = 0; i < 41; i++)
		if (sgatQuestLogQuests[i].dwQuestRecordIndex == ptRec->dwQuestRecordIndex)
		{
			nIndex = i;
			break;
		}
	if (nIndex == -1)
	{
lFail:
		ptRec->dwPictureState = 2;
		return;
	}
	ptRec->bSlot = sgatQuestLogQuests[nIndex].bSlot;
	ptRec->bPicture = sgatQuestLogQuests[nIndex].bPicture;
	hQuest = UINPCMenuGetFirstQuestRecord();
	hQuest2 = UINPCMenuGetSecondQuestRecord();
	bStatus = sgQuestLog.tMsg.abStatus[nIndex];
	ptRec->bStatus = sgQuestLog.tMsg.abStatus[nIndex];
	if (!sgatQuestLogQuests[nIndex].ptDesc)
	{
		ptRec->dwPictureState = 2;
		return;
	}
	fStarted = StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 0);
	fDone = StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 13);
	fRewarded = StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 1);
	pQuestLog = sgatQuestLogQuests[nIndex].ptDesc;
	if (pQuestLog == &sgatQuestDescs[22] && fRewarded)
	{
		if (!bStatus)
			bStatus = 4;
		goto lShowStatus;
	}
	if (pQuestLog == &sgatQuestDescs[11] && !fStarted && !fDone)
	{
		if ((StepTestGridBit(hQuest, 12, 0) || StepTestGridBit(hQuest, 12, 13)) && bStatus == 1)
		{
			ptRec->wNameId = pQuestLog->wNameId;
			bStatus = 7;
			D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(pQuestLog->QuestStatus[bStatus - 1].wShortDescriptionId), QUESTLOG_MAX_CHARS);
			ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
			sgQuestLog.abStatusShown[nIndex] = bStatus;
			ptRec->wSpeechId = pQuestLog->QuestStatus[bStatus - 1].wSpeechId;
			ptRec->dwPictureState = 3;
			ptRec->bHasText = 1;
			ptRec->bStatus = bStatus;
			return;
		}
		if (StepTestGridBit(hQuest, 14, 3) == 1)
		{
			ptRec->wNameId = pQuestLog->wNameId;
			bStatus = 5;
			D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(pQuestLog->QuestStatus[bStatus - 1].wShortDescriptionId), QUESTLOG_MAX_CHARS);
			ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
			sgQuestLog.abStatusShown[nIndex] = bStatus;
			ptRec->wSpeechId = pQuestLog->QuestStatus[bStatus - 1].wSpeechId;
			ptRec->dwPictureState = 3;
			ptRec->bHasText = 1;
			ptRec->bStatus = bStatus;
			return;
		}
		if (StepTestGridBit(hQuest, 14, 4) == 1)
		{
			ptRec->wNameId = pQuestLog->wNameId;
			bStatus = 6;
			D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(pQuestLog->QuestStatus[bStatus - 1].wShortDescriptionId), QUESTLOG_MAX_CHARS);
			ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
			sgQuestLog.abStatusShown[nIndex] = bStatus;
			ptRec->wSpeechId = pQuestLog->QuestStatus[bStatus - 1].wSpeechId;
			ptRec->dwPictureState = 3;
			ptRec->bHasText = 1;
			ptRec->bStatus = bStatus;
			return;
		}
	}
	if (fDone && !fStarted)
	{
		if (pQuestLog->field_04 != 65535 && fRewarded && pQuestLog != &sgatQuestDescs[19])
		{
			bStatus = (BYTE)(pQuestLog->field_04 + 1);
			ptRec->wNameId = pQuestLog->wNameId;
			D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(pQuestLog->QuestStatus[bStatus - 1].wShortDescriptionId), QUESTLOG_MAX_CHARS);
			ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
			ptRec->bStatusChanged = bStatus != sgQuestLog.abStatusShown[nIndex];
			{
			const WORD wSpeechId = pQuestLog->QuestStatus[bStatus - 1].wSpeechId;
			sgQuestLog.abStatusShown[nIndex] = bStatus;
			ptRec->wSpeechId = wSpeechId;
			}
			ptRec->dwPictureState = 3;
			ptRec->bHasText = 1;
			ptRec->bStatus = bStatus;
			return;
		}
	}
	else if (fStarted)
	{
		if (fDone)
		{
			wStringId = 3726;
			bStatus = 13;
		}
		else
		{
			wStringId = 3728;
			bStatus = 11;
		}
		ptRec->bStatus = bStatus;
		if (!pQuestLog)
		{
			ptRec->dwPictureState = 2;
			return;
		}
		ptRec->wNameId = pQuestLog->wNameId;
		D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(wStringId), QUESTLOG_MAX_CHARS);
		ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
		ptRec->wSpeechId = pQuestLog->wSpeechId;
		sgQuestLog.abStatusShown[nIndex] = bStatus;
		ptRec->bHasText = 1;
		if (StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 12))
			ptRec->dwPictureState = 1;
		else
			ptRec->dwPictureState = 0;
		return;
	}
	if (fRewarded && StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 15))
	{
		bStatus = 10;
		if (ptRec->dwQuestRecordIndex == 37)
		{
			if (StepTestGridBit(hQuest, 37, 8) && !StepTestGridBit(hQuest, 37, 9))
				bStatus = 6;
			else if (!StepTestGridBit(hQuest, 37, 8))
				bStatus = 5;
		}
		if (ptRec->dwQuestRecordIndex == 34)
			bStatus = StepTestGridBit(hQuest, 38, 4) != 0 ? 5 : 4;
		ptRec->bStatus = bStatus;
		if (!pQuestLog || pQuestLog->QuestStatus[bStatus - 1].wShortDescriptionId == 3725)
		{
			ptRec->dwPictureState = 2;
			return;
		}
		ptRec->wNameId = pQuestLog->wNameId;
		D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(pQuestLog->QuestStatus[bStatus - 1].wShortDescriptionId), QUESTLOG_MAX_CHARS);
		ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
		ptRec->wSpeechId = pQuestLog->QuestStatus[bStatus - 1].wSpeechId;
		sgQuestLog.abStatusShown[nIndex] = bStatus;
		if (ptRec->dwQuestRecordIndex == 27)
		{
			ptRec->dwPictureState = 1;
			ptRec->bHasText = 1;
			return;
		}
		ptRec->dwPictureState = 3;
		ptRec->bHasText = 1;
		return;
	}
	if (bStatus)
	{
lShowStatus:
		if (!sgatQuestLogQuests[nIndex].ptDesc)
		{
			ptRec->dwPictureState = 2;
			return;
		}
		if (pQuestLog->wNameId == 3714)
		{
			pszTemplate = StrGetStringByIndex(pQuestLog->QuestStatus[bStatus - 1].wShortDescriptionId);
			if (bStatus - 1 == 2 || bStatus - 1 == 3)
			{
				if (pQuestLog->wNameId == 3714 && (int)sgQuestLog.field_01c > 1)
				{
					char szNumber[8];
					Unicode wszNumber[10];

					sprintf(szNumber, "%d", UIQuestLogMonstersLeft(pQuestLog));
					D2LangUnicodetoUnicode(wszNumber, szNumber, 9);
					D2LangUnicodestrcpy(ptRec->wszText, pszTemplate);
#line 1272
					D2ASSERT(Unicode::strlen(pszTemplate) < QUESTLOG_MAX_CHARS - 20);
					D2LangUnicodestrcat(ptRec->wszText, wszNumber);
				}
				else
				{
					pszTemplate = StrGetStringByIndex(strQuestA1Q140);
					D2LangUnicodestrncpy(ptRec->wszText, pszTemplate, QUESTLOG_MAX_CHARS);
					ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
				}
			}
			else
			{
				D2LangUnicodestrncpy(ptRec->wszText, pszTemplate, QUESTLOG_MAX_CHARS);
				ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
			}
			ptRec->wNameId = pQuestLog->wNameId;
			ptRec->bStatusChanged = 0;
			if (bStatus != sgQuestLog.abStatusShown[nIndex])
				ptRec->bStatusChanged = 1;
			sgQuestLog.abStatusShown[nIndex] = bStatus;
			{
			const WORD wSpeechId = pQuestLog->QuestStatus[bStatus - 1].wSpeechId;
			ptRec->wSpeechId = wSpeechId;
			ptRec->dwPictureState = 3;
			}
			ptRec->bHasText = 1;
			ptRec->bStatus = bStatus;
			if (bStatus == 13)
				ptRec->dwPictureState = StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 12)
					? 1 : 0;
			return;
		}
		ptRec->wNameId = pQuestLog->wNameId;
		if ((!fStarted && !fDone && !StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 1) && hQuest2 && StepTestGridBit(hQuest2, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 13) && ptRec->dwQuestRecordIndex != 19) || StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 14))
			wStringId = gnGameType ? 3730 : 3729;
		else
		{
			wStringId = pQuestLog->QuestStatus[bStatus - 1].wShortDescriptionId;
			if (wStringId == 3727 && !gnGameType)
				wStringId = 3729;
		}
		D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(wStringId), QUESTLOG_MAX_CHARS);
		if (pQuestLog->wNameId == 22622 && wStringId == 22624)
		{
			if (!sgQuestLog.field_02c)
				D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(3729), QUESTLOG_MAX_CHARS);
			else
				D2LangUnicodesprintf(QUESTLOG_MAX_CHARS, ptRec->wszText, StrGetStringByIndex(22624), sgQuestLog.field_02c);
		}
		ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
		{
		WORD wSpeechId;
		ptRec->bStatusChanged = 0;
		if (bStatus != sgQuestLog.abStatusShown[nIndex] && sgatQuestLogQuests[nIndex].ptDesc)
			ptRec->bStatusChanged = 1;
		wSpeechId = pQuestLog->QuestStatus[bStatus - 1].wSpeechId;
		sgQuestLog.abStatusShown[nIndex] = bStatus;
		ptRec->wSpeechId = wSpeechId;
		}
		ptRec->dwPictureState = 3;
		ptRec->bHasText = 1;
		if (bStatus == 13)
			ptRec->dwPictureState = StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 12) ? 1 : 0;
		return;
	}
	if (StepTestGridBit(hQuest2, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 13))
	{
		if (ptRec->dwQuestRecordIndex == 21 && !StepTestGridBit(hQuest, 21, 0) && StepTestGridBit(hQuest, 21, 4) == 1)
		{
			wStringId = 989;
			D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(wStringId), QUESTLOG_MAX_CHARS);
			ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
			ptRec->wSpeechId = 3725;
			ptRec->bHasText = 1;
			ptRec->dwPictureState = 3;
			return;
		}
		else
		{
			if (fDone || StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 1))
			{
				goto lFail;
			}
			wStringId = 3730;
			if (!gnGameType)
				wStringId = 3729;
			D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(wStringId), QUESTLOG_MAX_CHARS);
			ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
			ptRec->wSpeechId = 3725;
			ptRec->bHasText = 1;
			ptRec->dwPictureState = 3;
			return;
		}
	}
	else if (StepTestGridBit(hQuest2, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 15))
	{
		if (fDone || StepTestGridBit(hQuest, sgatQuestLogQuests[nIndex].dwQuestRecordIndex, 1))
		{
			goto lFail;
		}
		wStringId = 3730;
		if (!gnGameType)
			wStringId = 3729;
	}
	else
	{
		ptRec->dwPictureState = 2;
		return;
	}
	D2LangUnicodestrncpy(ptRec->wszText, StrGetStringByIndex(wStringId), QUESTLOG_MAX_CHARS);
	ptRec->wszText[QUESTLOG_MAX_CHARS - 1].wChar = 0;
	ptRec->wSpeechId = 3725;
	ptRec->bHasText = 1;
	ptRec->dwPictureState = 3;
}

void __fastcall UIQuestLogSendDoneRecords(void)
{
	int i;

	for (i = 0; i < sgQuestLog.nPageActiveButtonCount; i++)
		if (!sgQuestLog.atRecs[i].dwPictureState)
		{
			DWORD dwRec = UINPCMenuGetFirstQuestRecord();
			QuestRecordSetBit(dwRec, sgQuestLog.atRecs[i].dwQuestRecordIndex, 12);
			MsgSendCommandWord(88, (WORD)sgQuestLog.atRecs[i].dwQuestRecordIndex);
		}
}
static inline int UIQuestLogButtonAt(int nX, int nY)
{
	int i;

#line 1846
	D2ASSERT(sgQuestLog.nPageActiveButtonCount <= sizeof(sgQuestLogButtonPositions)/sizeof(QUESTLOGBUTTONPOSITIONT));
	for (i = 0; i < sgQuestLog.nPageActiveButtonCount; i++)
		if (nX >= sgQuestLogButtonPositions[i].nButtonX && nX < sgQuestLogButtonPositions[i].nButtonX + 56 && nY >= sgQuestLogButtonPositions[i].nButtonY && nY < sgQuestLogButtonPositions[i].nButtonY + 52)
			return i;
	return -1;
}

static inline int UIQuestLogTabAt(int nY, int nX)
{
	if (nY < 0 || nY > 27 || nX < 0 || nX > 319)
		return -1;
	if (FogIsExpansion() && GameIsExpansion())
	{
		for (int i = 0; i * 64 < 320; i++)
			if (nX >= i * 64 && nX <= i * 64 + 64)
				return i;
	}
	else
	{
		for (int i = 0; i * 80 < 320; i++)
			if (nX >= i * 80 && nX <= i * 80 + 80)
				return i;
	}
	return -1;
}

static void __fastcall UIQuestLogBuildActRecords(int nAct, BOOL fReset)
{
	char szPath[MAX_PATH];
	const QUESTLOGQUEST *ptQuest;
	int nFirst;
	int nCount;
	int i;
	int nPic;
	int j;

	i = 0;
	nCount = 0;
	nFirst = -1;
	sgQuestLog.nSelectedSlot = -1;
	if (!(FogIsExpansion() && GameIsExpansion()) && nAct == 4)
		return;
	for (nPic = sgaanActPictureRanges[nAct][0]; nPic <= sgaanActPictureRanges[nAct][1]; nPic++)
		if (!sgQuestLog.ahQuestPictures[nPic])
		{
			sprintf(szPath, "%s\\ui\\menu\\%s", "DATA\\GLOBAL", sgapszQuestPictureNames[nPic]);
			sgQuestLog.ahQuestPictures[nPic] = ArchiveLoadCel(szPath, 0);
		}
	if (sgQuestLog.anActSelectedSlots[nAct] != -1)
	{
		sgQuestLog.nSelectedSlot = sgQuestLog.anActSelectedSlots[nAct];
		if (fReset)
			for (j = 0; j < 5; j++)
				sgQuestLog.anActSelectedSlots[j] = -1;
		return;
	}
	ptQuest = sgatQuestLogQuests;
	for (;;)
	{
		if (ptQuest->bAct == nAct && ptQuest->bInLog && ptQuest->bPicture < 27 && sgQuestLog.ahQuestPictures[ptQuest->bPicture])
		{
			QUESTLOGREC tRec;

			tRec.dwQuestRecordIndex = ptQuest->dwQuestRecordIndex;
			UIQuestLogFillRecord(&tRec);
			if (tRec.bStatusChanged || !tRec.dwPictureState)
			{
				i = 41;
				sgQuestLog.nSelectedSlot = tRec.bSlot;
			}
			if (tRec.dwPictureState == 1 || tRec.dwPictureState == 2 || tRec.dwPictureState == 3)
			{
				if (tRec.dwPictureState != 2 && tRec.dwPictureState != 1 && nFirst == -1)
					nFirst = tRec.bSlot;
				nCount++;
			}
		}
		if (++i >= 41)
			break;
		ptQuest++;
	}
	if (nCount && sgQuestLog.nSelectedSlot == -1)
	{
		if (sgQuestLog.anActClickedSlots[nAct] != -1)
			sgQuestLog.nSelectedSlot = sgQuestLog.anActClickedSlots[nAct];
		else if (nFirst != -1)
			sgQuestLog.nSelectedSlot = nFirst;
	}
	if (fReset)
		for (j = 0; j < 5; j++)
			sgQuestLog.anActSelectedSlots[j] = -1;
}

static void __fastcall UIQuestLogLoadCels(void)
{
	char szPath[MAX_PATH];

	if (ClientGetVideoBusy())
		return;
	if (!sgQuestLog.hQuestBackground)
	{
		sprintf(szPath, "%s\\ui\\menu\\questbackground", "DATA\\GLOBAL");
		sgQuestLog.hQuestBackground = ArchiveLoadCel(szPath, 0);
	}
	if (!sgQuestLog.hQuestTabs)
	{
		if (FogIsExpansion() && GameIsExpansion())
			sprintf(szPath, "%s\\ui\\menu\\expquesttabs", "DATA\\GLOBAL");
		else
			sprintf(szPath, "%s\\ui\\menu\\questtabs", "DATA\\GLOBAL");
		sgQuestLog.hQuestTabs = ArchiveLoadCel(szPath, 0);
	}
	if (!sgQuestLog.hQuestSockets)
	{
		sprintf(szPath, "%s\\ui\\menu\\questsockets", "DATA\\GLOBAL");
		sgQuestLog.hQuestSockets = ArchiveLoadCel(szPath, 0);
	}
	if (!sgQuestLog.hQuestDone)
	{
		sprintf(szPath, "%s\\ui\\menu\\questdone", "DATA\\GLOBAL");
		sgQuestLog.hQuestDone = ArchiveLoadCel(szPath, 0);
	}
	if (!sgQuestLog.hInvPs)
	{
		sprintf(szPath, "%s\\ui\\menu\\invps", "DATA\\GLOBAL");
		sgQuestLog.hInvPs = ArchiveLoadCel(szPath, 0);
	}
	if (!sgQuestLog.hQuestLast)
	{
		sprintf(szPath, "%s\\ui\\menu\\questlast", "DATA\\GLOBAL");
		sgQuestLog.hQuestLast = ArchiveLoadCel(szPath, 0);
	}
}

void __stdcall UIQuestLogOnPanelButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;
	int nTab, nButton, i;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (ClientGetVideoBusy())
		return;
	if (nX > gnScreenWidth / 2)
		return;
	if (D2GfxGetResolution() == 2)
	{
		if (nY > gnScreenHeight - 47)
			return;
	}
	else if (nY > gnScreenHeight - 49)
		return;
	nX -= gnUiPanelX;
	nY += gnUiPanelY;
	if (sgQuestLog.bTextActive)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	nTab = UIQuestLogTabAt(nY, nX);
	if (nTab != -1)
	{
		if (nTab < 5 && nTab != sgQuestLog.nActShown)
		{
			if (!(FogIsExpansion() && GameIsExpansion()) && nTab == 4)
			{
				ptMsg->dwHandled = 1;
				ptMsg->dwResult = 0;
				SMsgBreakHandlerChain(ptMsg);
				return;
			}
			UIQuestLogSendDoneRecords();
			UIQuestLogSelectAct(nTab);
			UIQuestLogBuildActRecords(sgQuestLog.nActShown, TRUE);
			sgQuestLog.bSlotButtonHeld = 0;
			sgQuestLog.bCloseButtonHeld = 0;
			sgQuestLog.bOpenButtonHeld = 0;
			sgQuestLog.nHeldSlot = -1;
			sgQuestLog.bSpeechButtonHeld = 0;
			sgQuestLog.fClassSetsALoaded = 0;
			sgQuestLog.fClassSetsBLoaded = 0;
			sgQuestLog.fQuestUnitPending = 0;
			sgQuestLog.fQuestUnitSpawned = 0;
		}
	}
	else
	{
		nButton = UIQuestLogButtonAt(nX, nY);
		if (nButton != -1 && nButton < sgQuestLog.nPageActiveButtonCount)
		{
			for (i = 0; i < sgQuestLog.nPageActiveButtonCount; i++)
				if (nButton == sgQuestLog.atRecs[i].bSlot && sgQuestLog.atRecs[i].bHasText)
				{
					sgQuestLog.bSlotButtonHeld = 1;
					sgQuestLog.nHeldSlot = nButton;
					SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
				}
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		if (nX >= 278 && nX <= 313 && nY >= 392 && nY <= 425)
		{
			sgQuestLog.bCloseButtonHeld = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
		else if (nX > 229 && nX < 260 && nY > 390 && nY < 424)
		{
			sgQuestLog.bSpeechButtonHeld = 1;
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		}
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __fastcall UIQuestLogSelectAct(int nAct)
{
	int i;

	if (nAct >= 5)
		nAct = 0;
	switch (nAct)
	{
	case 2:
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 15, 0))
			nAct = 1;
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 7, 0))
			nAct = 0;
		break;
	case 3:
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 23, 0))
			nAct = 2;
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 15, 0))
			nAct = 1;
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 7, 0))
			nAct = 0;
		break;
	case 1:
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 7, 0))
			nAct = 0;
		break;
	case 4:
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 26, 0))
			nAct = 3;
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 23, 0))
			nAct = 2;
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 15, 0))
			nAct = 1;
		if (!StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 7, 0))
			nAct = 0;
		break;
	}
	sgQuestLog.nActShown = nAct;
	sgQuestLog.nSelectedSlot = -1;
	for (i = 0; i < 6; i++)
	{
		sgQuestLog.adwDoneFrames[i] = 0;
		sgQuestLog.adwDoneFrameTicks[i] = 0;
	}
	sgQuestLog.nHeldSlot = -1;
}

void __stdcall UIQuestLogOnPanelButtonUp(_PARAMS *ptMsg)
{
	int nX, nY;
	int nButton, nRec, i;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	nX -= gnUiPanelX;
	nY += gnUiPanelY;
	if (sgQuestLog.bCloseButtonHeld)
	{
		if (nX >= 278 && nX <= 313 && nY >= 392 && nY <= 425)
			UIQuestLogTogglePanel(0);
	}
	else if (!sgQuestLog.bTextActive)
	{
		if (sgQuestLog.nHeldSlot != -1)
		{
			nButton = UIQuestLogButtonAt(nX, nY);
			if (nButton == sgQuestLog.nHeldSlot)
			{
				sgQuestLog.anActClickedSlots[sgQuestLog.nActShown] = nButton;
				sgQuestLog.nSelectedSlot = nButton;
			}
		}
		else if (sgQuestLog.bSpeechButtonHeld == 1 && nX > 229 && nX < 260 && nY > 390 && nY < 424 && sgQuestLog.nSelectedSlot != -1)
		{
			nRec = -1;
			for (i = 0; i < sgQuestLog.nPageActiveButtonCount; i++)
				if (sgQuestLog.atRecs[i].bSlot == sgQuestLog.nSelectedSlot)
				{
					nRec = i;
					break;
				}
			if (nRec != -1 && sgQuestLog.atRecs[nRec].wSpeechId != 3724 && sgQuestLog.atRecs[nRec].wSpeechId != 3725)
			{
				UITextBeginScroll(sgQuestLog.atRecs[nRec].wSpeechId, TRUE, 0);
				UITextSetDoneCallback(UIQuestLogOnQuestionAnswered, 0);
				sgQuestLog.bTextActive = 1;
			}
		}
	}
	sgQuestLog.bSlotButtonHeld = 0;
	sgQuestLog.bCloseButtonHeld = 0;
	sgQuestLog.bOpenButtonHeld = 0;
	sgQuestLog.nHeldSlot = -1;
	sgQuestLog.bSpeechButtonHeld = 0;
	sgQuestLog.fClassSetsALoaded = 0;
	sgQuestLog.fClassSetsBLoaded = 0;
	sgQuestLog.fQuestUnitPending = 0;
	sgQuestLog.fQuestUnitSpawned = 0;
	if ((int)(WORD)ptMsg->dwLParam > gnScreenWidth / 2)
		return;
	if (D2GfxGetResolution() == 2)
	{
		if ((int)(ptMsg->dwLParam >> 16) > gnScreenHeight - 47)
			return;
	}
	else if ((int)(ptMsg->dwLParam >> 16) > gnScreenHeight - 49)
		return;
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static BOOL __fastcall UIQuestLogOnQuestionAnswered(DWORD dwContext, BOOL fByInput, DWORD dwButtonDown)
{
	sgQuestLog.bTextActive = 0;
	UITextSetDoneCallback(NULL, dwContext);
	return FALSE;
}

void __stdcall UIQuestLogOnCloseKey(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (sgQuestLog.dwPanelState == 2)
	{
		sgQuestLog.dwPanelState = 0;
		sgQuestLog.bOpenButtonHeld = 0;
		sgQuestLog.bTextActive = 0;
	}
	UIQuestLogUnloadCels();
	UIChangeState(15, 1, 1);
	sgQuestLog.dwCloseTick = GetTickCount();
}

static __inline void UIQuestLogOpenPanel(BOOL fMoveCursor)
{
	UNIT *ptPlayer;
	DWORD dwRoom;
	DWORD dwLevel;

	if (ClientGetVideoBusy())
		return;
	if (UIChangeState(15, 0, fMoveCursor) != 1)
		return;
	UIQuestLogLoadCels();
	sgQuestLog.dwPanelState = 2;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer && (dwRoom = UnitGetPathRoom(ptPlayer)) != 0 && (dwLevel = D2CommonDungeonRoomGetLevelId(dwRoom)) != 0)
		UIQuestLogSelectAct(DrlgGetActNum(0, dwLevel));
	else
		UIQuestLogSelectAct(0);
	UIQuestLogBuildActRecords(sgQuestLog.nActShown, FALSE);
	MsgSendCommand(64);
}

void __fastcall UIQuestLogTogglePanel(BOOL fMoveCursor)
{
	if (sgQuestLog.dwPanelState == 0)
	{
		if (GetTickCount() - sgQuestLog.dwCloseTick < 250)
			return;
		if (UnitTestNoControlUnitOrDead())
			return;
		UIQuestLogOpenPanel(fMoveCursor);
	}
	else if (sgQuestLog.dwPanelState == 1)
	{
		sgQuestLog.dwPanelState = 0;
		UIQuestLogOpenPanel(fMoveCursor);
	}
	else
	{
		if (sgQuestLog.dwPanelState == 2)
		{
			sgQuestLog.dwPanelState = 0;
			sgQuestLog.bOpenButtonHeld = 0;
			sgQuestLog.bTextActive = 0;
		}
		UIQuestLogUnloadCels();
		UIChangeState(15, 1, fMoveCursor);
		sgQuestLog.dwCloseTick = GetTickCount();
		UITextEndInputFromPanel();
	}
}

void __fastcall UIQuestLogOnStates(BYTE *pbCmd)
{
	sgQuestLog.tMsg = *(QUESTLOGMSG *)pbCmd;
	sgQuestLog.bOpenButtonHeld = 0;
	if (ClientGetVideoBusy())
		return;
	if (sgQuestLog.dwPanelState == 2)
		UIQuestLogLoadCels();
	UIQuestLogBuildActRecords(sgQuestLog.nActShown, TRUE);
}

void __fastcall UIQuestLogOnQuestCommandCounts(SCMD_49 *ptCmd)
{
	switch (ptCmd->wKind)
	{
	case 1:
		sgQuestLog.field_01c = ptCmd->awArg[0];
		sgQuestLog.field_020 = ptCmd->awArg[1];
		sgQuestLog.field_02c = ptCmd->awArg[2];
		break;
	}
}

void __fastcall UIQuestLogOnPanelClosed(void)
{
	int i;

	if (sgQuestLog.nActShown < 5)
		for (i = 0; i < sgQuestLog.nPageActiveButtonCount; i++)
			if (!sgQuestLog.atRecs[i].dwPictureState)
			{
				DWORD dwRec = UINPCMenuGetFirstQuestRecord();
				QuestRecordSetBit(dwRec, sgQuestLog.atRecs[i].dwQuestRecordIndex, 12);
				MsgSendCommandWord(88, (WORD)sgQuestLog.atRecs[i].dwQuestRecordIndex);
			}
	sgQuestLog.bOpenButtonHeld = 0;
	sgQuestLog.dwPanelState = 0;
	sgQuestLog.bTextActive = 0;
	UIQuestLogUnloadCels();
}
#define QUESTLOG_OPEN_X(nSplit)	((nSplit) == 2 ? (gnScreenWidth - 640) / 2 : 0)
void __stdcall UIQuestLogOnOpenButtonDown(_PARAMS *ptMsg)
{
	int nX, nY, nScroll, nRect;
	int nLeft, nTop, nRight, nBottom;

	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (int)(WORD)ptMsg->dwLParam;
	nScroll = ScrollGetSplit();
	if (UIGetState(6) && !UIGetState(2))
		nRect = nScroll == 2 ? (D2GfxGetResolution() == 2 ? 1 : 3) : (D2GfxGetResolution() == 2 ? 0 : 2);
	else
		nRect = nScroll == 2 ? (D2GfxGetResolution() == 2 || UIGetState(2) ? 1 : 3) : (D2GfxGetResolution() == 2 ? 0 : 2);
	nLeft = sgatCloseButtonRects[nRect].nLeft + QUESTLOG_OPEN_X(nScroll);
	nTop = sgatCloseButtonRects[nRect].nTop + gnScreenHeight - 480;
	nRight = sgatCloseButtonRects[nRect].nRight + QUESTLOG_OPEN_X(nScroll);
	nBottom = sgatCloseButtonRects[nRect].nBottom + gnScreenHeight - 480;
	if (nX > nLeft && nX < nRight && nY > nTop && nY < nBottom)
	{
		sgQuestLog.bOpenButtonHeld = 1;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgQuestLog.bOpenButtonHeld = 0;
	ptMsg->dwHandled = 0;
}

void __stdcall UIQuestLogOnOpenButtonUp(_PARAMS *ptMsg)
{
	int nX, nY, nScroll, nRect;
	int nLeft, nTop, nRight, nBottom;

	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (int)(WORD)ptMsg->dwLParam;
	nScroll = ScrollGetSplit();
	if (UIGetState(6) && !UIGetState(2))
		nRect = nScroll == 2 ? (D2GfxGetResolution() == 2 ? 1 : 3) : (D2GfxGetResolution() == 2 ? 0 : 2);
	else
		nRect = nScroll == 2 ? (D2GfxGetResolution() == 2 || UIGetState(2) ? 1 : 3) : (D2GfxGetResolution() == 2 ? 0 : 2);
	nLeft = sgatCloseButtonRects[nRect].nLeft + QUESTLOG_OPEN_X(nScroll);
	nTop = sgatCloseButtonRects[nRect].nTop + gnScreenHeight - 480;
	nRight = sgatCloseButtonRects[nRect].nRight + QUESTLOG_OPEN_X(nScroll);
	nBottom = sgatCloseButtonRects[nRect].nBottom + gnScreenHeight - 480;
	if (nX > nLeft && nX < nRight && nY > nTop && nY < nBottom && sgQuestLog.bOpenButtonHeld)
	{
		UIChangeState(17, 1, 0);
		UIQuestLogTogglePanel(0);
		sgQuestLog.bOpenButtonHeld = 0;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	sgQuestLog.bOpenButtonHeld = 0;
	ptMsg->dwHandled = 0;
}

static __inline BOOL __fastcall UIQuestLogTestPointerOverOpenButton(void)
{
	int nCursorX, nCursorY, nScroll, nRect;
	int nLeft, nTop, nRight, nBottom;

	nCursorY = (int)CursorGetY();
	nCursorX = (int)CursorGetX();
	nScroll = ScrollGetSplit();
	if (UIGetState(6) && !UIGetState(2))
		nRect = nScroll == 2 ? (D2GfxGetResolution() == 2 ? 1 : 3) : (D2GfxGetResolution() == 2 ? 0 : 2);
	else
		nRect = nScroll == 2 ? (D2GfxGetResolution() == 2 || UIGetState(2) ? 1 : 3) : (D2GfxGetResolution() == 2 ? 0 : 2);
	nLeft = sgatCloseButtonRects[nRect].nLeft + QUESTLOG_OPEN_X(nScroll);
	nTop = sgatCloseButtonRects[nRect].nTop + gnScreenHeight - 480;
	nRight = sgatCloseButtonRects[nRect].nRight + QUESTLOG_OPEN_X(nScroll);
	nBottom = sgatCloseButtonRects[nRect].nBottom + gnScreenHeight - 480;
	return nCursorX > nLeft && nCursorX < nRight && nCursorY > nTop && nCursorY < nBottom;
}

void __fastcall UIQuestLogDrawOpenButton(void)
{
	D2CELCONTEXT tCelContext;

	int nScroll;
	int nRect;
	int nWidth, nTextWidth, nX, nY;

	if (UnitTestNoControlUnitOrDead())
	{
		UIChangeState(17, 1, 0);
		if (sgQuestLog.dwPanelState == 1)
		{
			sgQuestLog.bOpenButtonHeld = 0;
			sgQuestLog.dwPanelState = 0;
		}
		return;
	}
	nScroll = ScrollGetSplit();
	if (nScroll == 3 || UIGetState(15))
		return;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	tCelContext.hCelFile = sghLevelSocket;
	tCelContext.dwFrame = 0;
	if (UIGetState(6) && !UIGetState(2))
		nRect = nScroll == 2 ? (D2GfxGetResolution() == 2 ? 1 : 3) : (D2GfxGetResolution() == 2 ? 0 : 2);
	else
		nRect = nScroll == 2 ? (D2GfxGetResolution() == 2 || UIGetState(2) ? 1 : 3) : (D2GfxGetResolution() == 2 ? 0 : 2);
	nWidth = (int)D2CMPCelGetWidth(D2CMPCelContextGetCel(&tCelContext));
	nTextWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(3928));
	nX = nWidth / 2 - nTextWidth / 2 + sgatCloseButtonRects[nRect].nLeft + 1;
	nY = sgatCloseButtonRects[nRect].nTextY + gnScreenHeight - 480;
	if (ScrollGetSplit() == 2)
		nX += (gnScreenWidth - 640) / 2;
	D2WinFontDrawText(D2LangStrGetStringByIndex(3928), nX, nY, 0, 0);
	nX = sgatCloseButtonRects[nRect].nLeft;
	nY = sgatCloseButtonRects[nRect].nBottom + gnScreenHeight - 480;
	if (ScrollGetSplit() == 2)
		nX += (gnScreenWidth - 640) / 2;
	D2GfxScaleDrawCel(&tCelContext, nX, nY, -1, 5, 0);
	tCelContext.hCelFile = sghLevelButton;
	tCelContext.dwFrame = sgQuestLog.bOpenButtonHeld && UIQuestLogTestPointerOverOpenButton();
	D2GfxScaleDrawCel(&tCelContext, nX + 3, nY - 4, -1, 5, 0);
}

static int UIQuestLogFindQuest(DWORD dwQuest)
{
	int i;

	for (i = 0; i < 41; i++)
		if (sgatQuestLogQuests[i].dwQuestId == dwQuest)
			return i;
	return -1;
}

void __fastcall UIQuestLogSelectQuest(DWORD dwQuest)
{
	int nIndex;

	nIndex = UIQuestLogFindQuest(dwQuest);
	if (nIndex == -1)
		return;
	sgQuestLog.anActSelectedSlots[sgatQuestLogQuests[nIndex].bAct] = sgatQuestLogQuests[nIndex].bSlot;
}

void __fastcall UIQuestLogOnUpdate(DWORD dwUnused1, BYTE *pbCmd)
{
	DWORD hQuest;
	int nIndex;
	const QUESTLOGQUEST *ptQuest;

	if (pbCmd)
	{
		if (pbCmd[2] & 1)
		{
			switch (pbCmd[1])
			{
			case 13:
				GfxLoadMonsterClassSets(211, 1);
				return;
			case 23:
				GameSetLeave();
				return;
			case 3:
				UITextAddGlobalMessage((const WCHAR *)D2LangStrGetStringByIndex(3708), 0);
				return;
			case 4:
				UnitWalkMonsters(UIQuestLogClearCainUnitFlag);
				return;
			case 15:
				UITextAddGlobalMessage((const WCHAR *)D2LangStrGetStringByIndex(3710), 0);
				return;
			case 10:
				GameSetActEnvCycle();
				return;
			case 33:
				SoundInstCreateOrReuse(237, NULL, 0, 0, 0);
				return;
			}
			return;
		}
		if (pbCmd[2] & 2)
		{
			switch (pbCmd[1])
			{
			case 23:
				if (GameIsExpansion())
					ClientSetPlaySecondVideo();
				else
				{
					GameQueueEndGame();
					ClientSetLeaveAfterVideo();
				}
				return;
			case 4:
				SoundInstCreateOrReuse(241, NULL, 0, 0, 0);
				return;
			case 32:
				SoundInstCreateOrReuse(217, NULL, 0, 0, 0);
				return;
			case 33:
				SoundInstCreateOrReuse(243, NULL, 0, 0, 0);
				return;
			case 8:
			case 15:
			case 18:
			case 22:
			case 35:
				SoundInstCreateOrReuse(7, NULL, 0, 0, 0);
				return;
			case 36:
				GameSetVideoLeave(TRUE);
				return;
			}
			return;
		}
		if (pbCmd[2] == 16)
		{
			if (pbCmd[1] == 10)
			{
				SoundInstCreateOrReuse(2456, NULL, 0, 0, 0);
				SoundInstCreateOrReuse(2474, NULL, 0, 0, 0);
			}
			else if (pbCmd[1] == 33)
				SoundInstCreateOrReuse(ItemGetSoundByIndex(pbCmd[4]), NULL, 0, 0, 0);
			return;
		}
		if (pbCmd[2] & 32)
		{
			if (pbCmd[1] == 32)
				sgQuestLog.field_02c = pbCmd[4];
			else if (pbCmd[1] == 33)
			{
				UnitWalkMonsters(UIQuestLogClearAct5UnitFlag);
				return;
			}
			else
			{
				hQuest = UINPCMenuGetFirstQuestRecord();
				if (hQuest && StepTestGridBit(hQuest, 1, 0))
					return;
				if (StepTestGridBit(hQuest, 1, 1))
					return;
				sgQuestLog.field_01c = pbCmd[4];
				if ((int)sgQuestLog.field_01c > 5 || (int)sgQuestLog.field_01c < 0)
					sgQuestLog.field_01c = 666;
				if (sgQuestLog.field_01c != 5)
				{
					nIndex = UIQuestLogFindQuest(1);
					sgQuestLog.tMsg.abStatus[nIndex] = pbCmd[3];
					return;
				}
				if (pbCmd[1] == 23)
				{
					QuestsFXSetGameEndsTime(pbCmd[4] < 1 ? 1 : pbCmd[4]);
					return;
				}
			}
		}
	}
	if (!sgQuestLog.dwPanelState)
	{
		if (UIChangeState(17, 0, 0) != 1)
			return;
		UIQuestLogSelectQuest(pbCmd[1]);
		sgQuestLog.dwPanelState = 1;
		return;
	}
	if (!UIGetState(15))
		return;
	nIndex = UIQuestLogFindQuest(pbCmd[1]);
	if (nIndex != -1)
	{
		if (pbCmd[3] >= 14)
			ErrorManagerLog("Bad ptCmd->bNewStatus = %d for %d alert %d\n", pbCmd[3], pbCmd[1], pbCmd[2]);
		sgQuestLog.tMsg.abStatus[nIndex] = pbCmd[3];
		if (!sgQuestLog.bTextActive)
		{
			ptQuest = &sgatQuestLogQuests[nIndex];
			if (ptQuest->bAct == sgQuestLog.nActShown)
				sgQuestLog.nSelectedSlot = ptQuest->bSlot;
		}
	}
}

static void __fastcall UIQuestLogClearCainUnitFlag(UNIT *ptUnit)
{
	if (ptUnit->dwClassId == 146)
		ptUnit->dwFlags0 &= ~2u;
}

static void __fastcall UIQuestLogClearAct5UnitFlag(UNIT *ptUnit)
{
	if (ptUnit->dwClassId == 527)
		ptUnit->dwFlags0 &= ~2u;
}

void __fastcall UIQuestLogOnButtonPanelClosed(void)
{
	if (sgQuestLog.dwPanelState == 1)
		sgQuestLog.dwPanelState = 0;
}

void __fastcall UIQuestLogClearStateRows(void)
{
	int i;

	for (i = 0; i < 41; i++)
	{
		sgQuestLog.tMsg.abStatus[i] = 0;
		sgQuestLog.abStatusShown[i] = 0;
	}
}

void __fastcall UIQuestLogClearActSelections(void)
{
	sgQuestLog.anActSelectedSlots[0] = -1;
	sgQuestLog.anActSelectedSlots[1] = -1;
	sgQuestLog.anActSelectedSlots[2] = -1;
	sgQuestLog.anActSelectedSlots[3] = -1;
	sgQuestLog.anActSelectedSlots[4] = -1;
}

BOOL __fastcall UIQuestLogTestQuestFlagsClear(DWORD dwQuest)
{
	DWORD dwNumber;
	DWORD i;

	if (QuestsGetState(0, (int)dwQuest))
	{
		for (i = 0; i < 41; i++)
		{
			if (sgatQuestLogQuests[i].dwQuestId == dwQuest)
			{
				dwNumber = sgatQuestLogQuests[i].dwQuestRecordIndex;
				if (dwNumber != 41 && UINPCMenuGetSecondQuestRecord() && !StepTestGridBit(UINPCMenuGetSecondQuestRecord(), dwNumber, 13) && UINPCMenuGetFirstQuestRecord() && !StepTestGridBit(UINPCMenuGetFirstQuestRecord(), dwNumber, 1) && !StepTestGridBit(UINPCMenuGetFirstQuestRecord(), dwNumber, 0) && !StepTestGridBit(UINPCMenuGetFirstQuestRecord(), dwNumber, 14))
				{
					if (dwQuest == 1)
					{
						QUESTLOGREC tRec;

						tRec.dwQuestRecordIndex = dwNumber;
						UIQuestLogFillRecord(&tRec);
						if (tRec.bStatus >= 5)
							return FALSE;
					}
					return TRUE;
				}
				return FALSE;
			}
		}
	}
	return FALSE;
}

void __fastcall UIQuestLogPreloadClassA(void)
{
	if (sgQuestLog.fClassSetsALoaded)
		return;
	sgQuestLog.fClassSetsALoaded = TRUE;
	GfxLoadMonsterClassSets(211, TRUE);
}

void __fastcall UIQuestLogPreloadClassesB(void)
{
	if (sgQuestLog.fClassSetsBLoaded)
		return;
	sgQuestLog.fClassSetsBLoaded = TRUE;
	GfxLoadMonsterClassSets(537, FALSE);
	GfxLoadMonsterClassSets(538, FALSE);
	GfxLoadMonsterClassSets(539, FALSE);
}

void __fastcall UIQuestLogSetQuestUnitPending(DWORD dwArg)
{
	sgQuestLog.fQuestUnitPending = TRUE;
	sgQuestLog.dwQuestUnitArg = dwArg;
}

BYTE __fastcall UIQuestLogGetQuestUnitPending(void)
{
	return sgQuestLog.fQuestUnitPending;
}

BYTE __fastcall UIQuestLogTestQuestUnitSpawned(void)
{
	if (sgQuestLog.fQuestUnitSpawned && UnitGetFromClientId(sgQuestLog.dwQuestUnitId, UNIT_MONSTER))
		return TRUE;
	return FALSE;
}

void __fastcall UIQuestLogSpawnQuestUnits(int nX, int nY)
{
	int nCount;
	int i;
	DWORD *pdwSeed;

	if (!sgQuestLog.fQuestUnitPending)
		return;
	pdwSeed = &UnitGetPlayer()->tSeed;
	nCount = (int)SeedRand(pdwSeed, 3) + 2;
	for (i = 0; i < nCount; i++)
	{
		sgQuestLog.dwQuestUnitId = UnitCreateWithClientId(149, nX + i % 2, nY + i % 2, UNIT_MONSTER, 1)->dwId;
		sgQuestLog.fQuestUnitSpawned = TRUE;
	}
}
