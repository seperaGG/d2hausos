#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Multi\\Src\\ChatDlg.cpp"
#include "D2Multi.h"
#include "D2gfx.h"   /* FIT: only the number of names it declares counts; nothing of it is used */
#include "D2MCPGame.h"
#include <ctype.h>
#include "D2sound.h"


#define NUM_LADDER_TABS 8

struct D2CHATNAME
{
 	char		szText[512];
 	DWORD		dwKind;
 	D2CHATNAME	*ptNext;
};

struct D2CHATLADDERROW
{
 	unsigned __int64	qwExperience;
 	union {
				DWORD	dwPacked;
				WORD	wClassTitle;
			};
 	char		szName[1];
};

typedef void *CHATSUBCHILDREN[MAX_CHILDREN];
typedef char CHATHISTORY[NUM_HISTORY][256];
typedef char *CHATPROFILEVALUES[NUM_PROFILE_KEYS];
typedef const char *CHATPROFILEKEYS[NUM_PROFILE_KEYS];

static int sgnLadderPageRows = 0;
static CHATPROFILEVALUES sgapszProfileValues = { 0 };
static char sgch100271f4 = 0;
CHATREPLYNAME gszReplyName = { 0 };
static int sgnLadderTotal = 0;
static char sgch100272f8 = 0;
static DWORD PLACEHOLDER_UnreferencedData_100272fc[6] = { 0 };
static BOOL sgfProfileCancel = 0;
BNCLIENTINTERFACE *gptComInt = 0;
static CHATSUBCHILDREN sgaptSubChildren = { 0 };

DWORD gdwAdId = 0;
static CHATHISTORY sgaszHistory = { 0 };
static int sgnLadderMax = 0;
static char sgszChatText[512] = { 0 };
CHATLOBBY gahLobby = { 0 };
static char sgszLadderAccount[16] = { 0 };
CHATBUTTONS gahLobbyButtons = { 0 };
INIT_PARAMS *gptParams = 0;
WORD gwRequestToken = 0;
WORD gwGameInfoToken = 0;
int gnRequest = 0;
static int sgnNumSubChildren = 0;
static DWORD sgdwGemActive = 0;
static DWORD sgdwBoxTick = 0;
static int sgnLadderAsked = 0;
static DWORD PLACEHOLDER_UnreferencedData_10028224 = 0;
static HCELFILE sghCelBnet = 0;
static HCELFILE sghCelPopUpLargest2 = 0;
static HCELFILE sghCelMediumButtonBlank2 = 0;
static HCELFILE sghCelHand = 0;
static HCELFILE sghCelRotate = 0;
static HCELFILE sghCelScrollbar = 0;
static HCELFILE sghCelJoinScrollbars = 0;
HCELFILE ghCelAd = 0;
static HCELFILE sghCelChatLeft = 0;
static HCELFILE sghCelChatLeft1 = 0;
static HCELFILE sghCelChatLeft2 = 0;
static HCELFILE sghCelChatRight = 0;
static HCELFILE sghCelChatRightTop = 0;
static HCELFILE sghCelChatArrows = 0;
void *ghUserList = 0;
static void *sghGem = 0;
static void *sghNamesBox = 0;
static HCELFILE sghCelJoinBckg = 0;
static HCELFILE sghCelBlankBckg2 = 0;
static HCELFILE sghCelGemButton = 0;
static HCELFILE sghCelGameButton = 0;
static HCELFILE sghCelJoinClickBox = 0;
static HCELFILE sghCelGreyLevelBox = 0;
static HCELFILE sghCelRadio = 0;
static HCELFILE sghCelRadioGrey = 0;
static HCELFILE sghCelPopUpOk = 0;
static HCELFILE sghCelCancel = 0;
static HCELFILE sghCelOverallTab = 0;
static HCELFILE sghCelAmazonTab = 0;
static HCELFILE sghCelSorceressTab = 0;
static HCELFILE sghCelNecromancerTab = 0;
static HCELFILE sghCelPaladinTab = 0;
static HCELFILE sghCelBarbarianTab = 0;
static HCELFILE sghCelDruidTab = 0;
static HCELFILE sghCelAssassinTab = 0;
static void *sgahLadderTabs[NUM_LADDER_TABS] = { 0 };
static HCELFILE sghCelSquelchAura = 0;
static HCELFILE sghCelSelectAura = 0;
static HCELFILE sghCelNumberArrows1 = 0;
static HCELFILE sghCelNumberArrows2 = 0;
static HCELFILE sghCelNumberArrows3 = 0;
static HCELFILE sghCelNumberArrows4 = 0;
static HCELFILE sghCelNumberGreyArrows = 0;
static HCELFILE sghCelCreateJoinBckg = 0;
static HCELFILE sghCelOkayButton = 0;
static void *sghSubBckg = 0;
static void *sghSubTitle = 0;
static void *sghSubEditLabel = 0;
static void *sghSubListLabel = 0;
static void *sghSubOk = 0;
static void *sghSubCancel = 0;
static void *sghSubEdit = 0;
static D2WINCONTROL *PLACEHOLDER_UnreferencedData_100282cc = 0;
static void *sghSubList = 0;
static void *sghLadderList = 0;
static D2WINCONTROL *PLACEHOLDER_UnreferencedData_100282d8 = 0;
static void *sghNamesFrame = 0;
static HCELFILE sghCelCreateGameBckg = 0;
static HCELFILE sghCelCreateGameButton = 0;
static HCELFILE PLACEHOLDER_UnreferencedData_100282ec = 0;
static HCELFILE sghCelWideButton = 0;
static HCELFILE PLACEHOLDER_UnreferencedData_100282f4[4] = { 0 };
static HCELFILE sghCelCancelBlank = 0;
static HCELFILE sghCelYesNoButtonBlank = 0;
static HCELFILE sghCelLadderChoice = 0;
static HCELFILE sghCelHardcoreLadder = 0;
static HCELFILE sghCelPlayerProfile = 0;
static HCELFILE sghCelEditProfile = 0;
static HCELFILE sghCelHelpBckg = 0;

static HCELFILE sghCelLogoBlack = 0;
static HCELFILE sghCelLogo = 0;
static int sgnHistory = 0;
BOOL gfNotify = 0;
BOOL gfOpenBattleNet = 0;
static DWORD sgdwLadderNextTick = 0;
static BOOL sgfReconnectCancelled = 0;
static D2WINLISTENTRY sgtListEntry10028338 = { 0 };
static D2WINLISTENTRY sgtListEntry10028348 = { 0 };
static D2WINFONTDESC sgtFont10028358 = { 0 };
static void *sghChatBox = 0;
static void *sgh10028364 = 0;
void *ghChatEdit = 0;
static void *sghTitleBox = 0;
static void *sghOkBox = 0;
static int sgnNextMode = 0;
static PFNCHATDONE sgpfnDone = 0;
static DWORD sgdwLastClick = 0;
static DWORD sgdwKeepAliveTick = 0;
static DWORD sgdwGameInfoTick = 0;
static DWORD sgdwListTick = 0;
static D2CHATNAME *sgptNames = 0;

static CHATPROFILEKEYS sgapszProfileKeys =
{
	"profile\\sex", "profile\\age", "profile\\location", "profile\\description",
};
WORD gwNextToken = 1;
static BOOL sgfLadderAsk = TRUE;
static BOOL sgfLadderExpansion = TRUE;
static int sgnHistoryIndex = -1;
static int PLACEHOLDER_UnreferencedData_10022a48 = -1;
static BYTE sgbLadderType = 255;
static int sgnLadderStart = -1;
static BYTE sgbLadderShownType = 255;
static int sgnLadderShownStart = -1;

static BOOL __stdcall ChatDlgOnQuit(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnUsersPageUp(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnUsersPageDown(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnUsersLineUp(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnUsersLineDown(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnAd(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnChannels(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadder(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnChannelOk(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnChannelList(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgChannelKey(void *hEditBox, int nPos, char *pchKey);
static BOOL __stdcall ChatDlgOnOkDone(_PARAMS *ptMsg);
BOOL __stdcall ChatDlgOnReconnectCancel(_PARAMS *ptMsg);
static void __fastcall ChatDlgDestroyPanelControls(void);
static D2WINCONTROL * __fastcall ChatDlgCreatePanelChild(int nControl);
static void __fastcall ChatDlgKeepAlive(BOOL fLost);
static BOOL __fastcall ChatDlgKeepAliveTick(void);
static BOOL __stdcall ChatDlgChatKey(void *hEditBox, int nPos, char *pchKey);
static BOOL __stdcall ChatDlgChatPost(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgChannelPost(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnBoxDone(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnBoxButton(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnPanelCancel(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadderBack(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadderTimer(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnConfirmOk(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnConfirmCancel(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadderPageUp(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadderPageDown(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadderCancel(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnHardcoreLadder(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnStandardLadder(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnExpansionLadder(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnExpansionHardcoreLadder(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnOverallTab(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnAmazonTab(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnSorceressTab(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnNecromancerTab(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnPaladinTab(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnBarbarianTab(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnDruidTab(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnAssassinTab(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnGem(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnPopupClose(_PARAMS *ptMsg);
static void __fastcall ChatDlgOnNews(DWORD dwKind, DWORD dwLength, BYTE *pbData);
static void __fastcall ChatDlgLadderRows(int nStart, int nRows, int nNameSize, BYTE bType, BYTE *pbRows);
static void __fastcall ChatDlgResetLadderList(void);
static void __fastcall ChatDlgLadderDone(void);
static BOOL __stdcall ChatDlgOnProfileCancel(_PARAMS *ptMsg);

static D2WINFONTDESC sgatFontDesc[5] =
{
	{ 4, 0 }, { 3, 0 }, { 2, 0 }, { 1, 0 }, { 7, 0 },
};

struct CHATBAR
{
 	D2WINTEXTBOXBAR	tBar;
 	DWORD		unobserved_0c;
};

static CHATBAR sgatBars[7] =
{
	{ { 400, 390, 314 }, 0 }, { { 592, 393, 173 }, 0 }, { { 753, 394, 196 }, 0 },
	{ { 753, 393, 197 }, 0 }, { { 756, 391, 238 }, 0 }, { { 756, 391, 266 }, 0 },
	{ { 753, 391, 266 }, 0 },
};

static D2WINANIMSTATE sgatAnimStates[5] =
{
	{ &sghCelLogoBlack, &sghCelLogo, 3, 1 }, { &sghCelLogoBlack, &sghCelLogo, 3, 1 },
	{ &sghCelLogoBlack, &sghCelLogo, 3, 1 }, { &sghCelLogoBlack, &sghCelLogo, 3, 1 },
	{ &sghCelLogoBlack, &sghCelLogo, 3, 1 },
};

D2WIN_STRUCT gatControls[NUM_CONTROLS] =
{
	{ 6, 27, 470, 80, 20, 0, 5305, &sghCelChatLeft, ComCallbackOnSend, 0, 0, 0 },
	{ 6, 107, 470, 80, 20, 0, 5306, &sghCelChatLeft, ComCallbackOnWhisper, 0, 0, 0 },
	{ 6, 187, 470, 80, 20, 0, 5308, &sghCelChatLeft, ComCallbackOnPopup, 0, 0, 0 },
	{ 6, 27, 490, 72, 20, 0, 5307, &sghCelChatLeft1, ComCallbackOnSquelch, 0, 0, 0 },
	{ 6, 99, 490, 96, 20, 0, 5310, &sghCelChatLeft2, ComCallbackOnUnsquelch, 0, 0, 0 },
	{ 6, 195, 490, 72, 20, 0, 5309, &sghCelChatLeft1, ComCallbackOnEmote, 0, 0, 0 },
	{ 6, 533, 469, 120, 20, 0, 5312, &sghCelChatRightTop, GateOnCreateButton, 0, 0, 1 },
	{ 6, 535, 490, 80, 20, 0, 5314, &sghCelChatRight, ChatDlgOnChannels, 0, 0, 1 },
	{ 6, 652, 469, 120, 20, 0, 5313, &sghCelChatRightTop, GateOnJoinButton, 0, 0, 1 },
	{ 6, 614, 490, 80, 20, 0, 5315, &sghCelChatRight, ChatDlgOnLadder, 0, 0, 1 },
	{ 6, 693, 490, 80, 20, 0, 5316, &sghCelChatRight, ChatDlgOnQuit, 0, 0, 0 },
	{ 6, 725, 583, 25, 30, 0, 0, &sghCelChatArrows, ChatDlgOnUsersPageUp, 0, 0, 0 },
	{ 6, 751, 583, 25, 30, 0, 0, &sghCelChatArrows, ChatDlgOnUsersPageDown, 2, 0, 0 },
	{ 6, 725, 528, 25, 30, 0, 0, &sghCelChatArrows, ChatDlgOnUsersLineUp, 4, 0, 0 },
	{ 6, 751, 528, 25, 30, 0, 0, &sghCelChatArrows, ChatDlgOnUsersLineDown, 6, 0, 0 },
	{ 2, 145, 69, 510, 60, 0, 0, NULL, NULL, 0, 0, 0 },
	{ 9, 145, 69, 510, 60, 0, 0, NULL, ChatDlgOnAd, 0, 0, 0 },
	{ 12, 40, 591, 720, 75, 0, 0, NULL, NULL, 0, 0, 0 },
	{ 4, 28, 410, 354, 298, 0, 0, &sghCelScrollbar,
		NULL, (DWORD)&sgatBars[0], (DWORD)&sgatFontDesc[0], 4 },
	{ 1, 28, 450, 335, 32, 0, 0, NULL, NULL, (DWORD)ChatDlgChatEnter, (DWORD)&sgatFontDesc[0], 22 },
	{ 4, 28, 138, 354, 60, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 2 },
	{ 3, 84, 52, 147, 68, 0, 0, NULL, NULL, (DWORD)&sgatAnimStates[0], 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelBlankBckg2, NULL, 0, 0, 0 },
	{ 4, 447, 398, 290, 269, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 2 },
	{ 3, 726, 52, 147, 68, 0, 0, NULL, NULL, (DWORD)&sgatAnimStates[0], 0, 0 },
	{ 6, 398, 474, 12, 13, 0, 0, &sghCelGemButton, ChatDlgOnGem, 0, 0, 4 },
	{ 4, 438, 300, 326, 150, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 7, 438, 240, 326, 50, 0, 0, NULL, NULL, (DWORD)&sgtListEntry10028338, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 438, 200, 326, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 7, 438, 240, 326, 50, 0, 0, NULL, NULL, (DWORD)&sgtListEntry10028348, (DWORD)&sgatFontDesc[2], 2 },
	{ 2, 268, 350, 264, 176, 0, 0, &sghCelPopUpOk, NULL, 0, 0, 0 },
	{ 6, 351, 337, 96, 32, VK_RETURN, 5102, &sghCelCancel, ChatDlgOnBoxButton, 0, 0, 2 },
	{ 6, 351, 337, 96, 32, VK_RETURN, 5103, &sghCelCancel, ChatDlgOnBoxButton, 0, 0, 2 },
	{ 4, 268, 320, 264, 120, 10, 8, NULL, NULL, 0, (DWORD)&sgatFontDesc[4], 2 },
	{ 2, 158, 460, 485, 290, 0, 0, &sghCelPopUpLargest2, NULL, 0, 0, 0 },
	{ 6, 205, 440, 128, 35, VK_RETURN, 5103, &sghCelMediumButtonBlank2, ChatDlgOnConfirmCancel, 0, 0, 0 },
	{ 6, 465, 440, 128, 35, 0, 5102, &sghCelMediumButtonBlank2, ChatDlgOnConfirmOk, 0, 0, 0 },
	{ 4, 158, 240, 485, 40, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 172, 420, 457, 180, 10, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[4], 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelJoinBckg, NULL, 0, 0, 0 },
	{ 4, 496, 106, 200, 22, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 428, 121, 150, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 602, 121, 150, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 431, 212, 200, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 1, 432, 148, 155, 20, 0, 0, NULL, NULL, (DWORD)GateOnJoin, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 606, 148, 155, 20, 0, 0, NULL, NULL, (DWORD)GateOnJoin, (DWORD)&sgatFontDesc[0], 1 },
	{ 4, 432, 393, 160, 173, 0, 0, &sghCelJoinScrollbars,
		GateOnListClick, (DWORD)&sgatBars[1], (DWORD)&sgatFontDesc[0], 5 },
	{ 6, 594, 433, 172, 32, VK_RETURN, 5151, &sghCelGameButton, GateOnJoin, 0, 0, 0 },
	{ 6, 471, 185, 15, 16, 0, 0, &sghCelJoinClickBox, GateOnColumn, 0, 0, 2 },
	{ 6, 554, 185, 15, 16, 0, 0, &sghCelJoinClickBox, GateOnColumn, 0, 0, 2 },
	{ 6, 622, 185, 15, 16, 0, 0, &sghCelJoinClickBox, GateOnColumn, 0, 0, 2 },
	{ 6, 713, 185, 15, 16, 0, 0, &sghCelJoinClickBox, GateOnColumn, 0, 0, 2 },
	{ 4, 609, 393, 143, 194, 0, 0, &sghCelJoinScrollbars, NULL, (DWORD)&sgatBars[2],
		(DWORD)&sgtFont10028358, 6 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelCreateJoinBckg, NULL, 0, 0, 0 },
	{ 4, 496, 114, 200, 22, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 427, 135, 150, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 427, 187, 150, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 1, 432, 162, 155, 20, 0, 0, NULL, NULL, (DWORD)ChatDlgOnChannelOk, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 606, 162, 158, 20, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 432, 397, 321, 200, 0, 0, &sghCelJoinScrollbars,
		ChatDlgOnChannelList, (DWORD)&sgatBars[3], (DWORD)&sgatFontDesc[0], 5 },
	{ 6, 671, 433, 96, 32, VK_RETURN, 5102, &sghCelCancelBlank, ChatDlgOnChannelOk, 0, 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelCreateGameBckg, NULL, 0, 0, 0 },
	{ 4, 496, 111, 200, 22, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 427, 134, 150, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 427, 188, 300, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 427, 243, 300, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 632, 306, 300, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 16 },
	{ 4, 632, 342, 300, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 16 },
	{ 4, 705, 342, 150, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 1, 432, 162, 158, 20, 0, 0, NULL, NULL, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 432, 217, 158, 20, 0, 0, NULL, NULL, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 1 },
	{ 1, 432, 268, 333, 20, 0, 0, NULL, NULL, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 657, 308, 27, 20, 0, 0, NULL, NULL, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 657, 342, 27, 20, 0, 0, NULL, NULL, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 0 },
	{ 6, 594, 433, 172, 32, VK_RETURN, 5150, &sghCelGameButton, GateOnCreate, 0, 0, 0 },
	{ 6, 431, 341, 15, 16, 0, 0, &sghCelJoinClickBox, GateOnLevelCheck, 0, 0, 2 },
	{ 2, 647, 346, 33, 26, 0, 0, &sghCelGreyLevelBox, NULL, 0, 0, 0 },
	{ 6, 430, 381, 16, 16, 0, 0, &sghCelRadio, GateOnNormal, 0, 0, 2 },
	{ 6, 555, 381, 16, 16, 0, 0, &sghCelRadio, GateOnNightmare, 0, 0, 2 },
	{ 6, 698, 381, 16, 16, 0, 0, &sghCelRadio, GateOnHell, 0, 0, 2 },
	{ 4, 459, 380, 150, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 579, 380, 150, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 723, 380, 150, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 681, 296, 15, 12, 0, 0, &sghCelNumberArrows3, GateOnPlayersUp, 0, 0, 0 },
	{ 6, 681, 310, 15, 12, 0, 0, &sghCelNumberArrows4, GateOnPlayersDown, 0, 0, 0 },
	{ 6, 681, 332, 15, 12, 0, 0, &sghCelNumberArrows1, GateOnLevelUp, 0, 0, 0 },
	{ 6, 681, 346, 15, 12, 0, 0, &sghCelNumberArrows2, GateOnLevelDown, 0, 0, 0 },
	{ 6, 681, 346, 15, 26, 0, 0, &sghCelNumberGreyArrows, NULL, 0, 0, 0 },
	{ 2, 647, 311, 33, 26, 0, 0, &sghCelGreyLevelBox, NULL, 0, 0, 0 },
	{ 6, 681, 311, 15, 26, 0, 0, &sghCelNumberGreyArrows, NULL, 0, 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelLadderChoice, NULL, 0, 0, 0 },
	{ 4, 496, 112, 200, 22, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 6, 463, 238, 272, 32, 0, 5318, &sghCelWideButton, ChatDlgOnHardcoreLadder, 0, 0, 0 },
	{ 6, 463, 238, 272, 35, 0, 1656, &sghCelWideButton, ChatDlgOnLadderCancel, 0, 0, 0 },
	{ 6, 463, 188, 272, 32, 0, 5317, &sghCelWideButton, ChatDlgOnStandardLadder, 0, 0, 0 },
	{ 6, 463, 338, 272, 32, 0, 10091, &sghCelWideButton, ChatDlgOnExpansionHardcoreLadder, 0, 0, 0 },
	{ 6, 463, 288, 272, 32, 0, 10090, &sghCelWideButton, ChatDlgOnExpansionLadder, 0, 0, 0 },
	{ 6, 433, 433, 96, 32, 0, 5103, &sghCelCancelBlank, ChatDlgOnPanelCancel, 0, 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelHardcoreLadder, NULL, 0, 0, 0 },
	{ 4, 421, 136, 350, 50, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[4], 2 },
	{ 4, 434, 162, 217, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 468, 162, 217, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 596, 162, 217, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 640, 162, 217, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 703, 162, 217, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 434, 391, 313, 218, 0, 0, &sghCelJoinScrollbars, NULL, (DWORD)&sgatBars[4], (DWORD)&sgatFontDesc[0], 4 },
	{ 6, 433, 433, 96, 32, 0, 5103, &sghCelCancelBlank, ChatDlgOnLadderBack, 0, 0, 0 },
	{ 6, 427, 149, 85, 29, 0, 0, &sghCelOverallTab, ChatDlgOnOverallTab, 0, 0, 2 },
	{ 6, 513, 149, 36, 29, 0, 0, &sghCelAmazonTab, ChatDlgOnAmazonTab, 0, 0, 2 },
	{ 6, 550, 149, 36, 29, 0, 0, &sghCelSorceressTab, ChatDlgOnSorceressTab, 0, 0, 2 },
	{ 6, 587, 149, 36, 29, 0, 0, &sghCelNecromancerTab, ChatDlgOnNecromancerTab, 0, 0, 2 },
	{ 6, 624, 149, 36, 29, 0, 0, &sghCelPaladinTab, ChatDlgOnPaladinTab, 0, 0, 2 },
	{ 6, 661, 149, 36, 29, 0, 0, &sghCelBarbarianTab, ChatDlgOnBarbarianTab, 0, 0, 2 },
	{ 6, 698, 149, 36, 29, 0, 0, &sghCelDruidTab, ChatDlgOnDruidTab, 0, 0, 2 },
	{ 6, 735, 149, 36, 29, 0, 0, &sghCelAssassinTab, ChatDlgOnAssassinTab, 0, 0, 2 },
	{ 4, 427, 157, 85, 29, 0, 0, NULL, NULL, 0, (DWORD)&sgtFont10028358, 2 },
	{ 4, 513, 157, 36, 29, 0, 0, NULL, NULL, 0, (DWORD)&sgtFont10028358, 2 },
	{ 4, 550, 157, 36, 29, 0, 0, NULL, NULL, 0, (DWORD)&sgtFont10028358, 2 },
	{ 4, 587, 157, 36, 29, 0, 0, NULL, NULL, 0, (DWORD)&sgtFont10028358, 2 },
	{ 4, 624, 157, 36, 29, 0, 0, NULL, NULL, 0, (DWORD)&sgtFont10028358, 2 },
	{ 4, 661, 157, 36, 29, 0, 0, NULL, NULL, 0, (DWORD)&sgtFont10028358, 2 },
	{ 4, 698, 157, 36, 29, 0, 0, NULL, NULL, 0, (DWORD)&sgtFont10028358, 2 },
	{ 4, 735, 157, 36, 29, 0, 0, NULL, NULL, 0, (DWORD)&sgtFont10028358, 2 },
	{ 6, 631, 433, 70, 32, 0, 0, &sghCelYesNoButtonBlank, ChatDlgOnLadderPageUp, 0, 0, 0 },
	{ 6, 701, 433, 70, 32, 0, 0, &sghCelYesNoButtonBlank, ChatDlgOnLadderPageDown, 0, 0, 0 },
	{ 8, 100, 0, 0, 0, 0, 0, NULL, ChatDlgOnLadderTimer, 0, 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelEditProfile, NULL, 0, 0, 0 },
	{ 4, 432, 147, 155, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 625, 155, 55, 20, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 723, 155, 40, 20, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 432, 207, 259, 20, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 432, 387, 327, 150, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 8 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelPlayerProfile, NULL, 0, 0, 0 },
	{ 4, 432, 147, 155, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 625, 147, 55, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 34 },
	{ 4, 723, 147, 40, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 34 },
	{ 4, 432, 199, 259, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 32 },
	{ 4, 432, 387, 327, 150, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 425, 129, 217, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 618, 129, 217, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 716, 129, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 425, 180, 217, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 425, 230, 217, 12, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 433, 433, 96, 32, 0, 5103, &sghCelCancelBlank, GateOnPanelCancel, 0, 0, 0 },
	{ 6, 671, 433, 96, 32, 0, 5102, &sghCelCancelBlank, GateOnPanelOk, 0, 0, 0 },
	{ 6, 552, 433, 96, 32, 0, 5315, &sghCelCancelBlank, GateOnPanelLadder, 0, 0, 0 },
	{ 4, 400, 112, 400, 22, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelHelpBckg, NULL, 0, 0, 0 },
	{ 4, 400, 112, 400, 22, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 447, 398, 290, 269, 0, 0, &sghCelJoinScrollbars,
		NULL, (DWORD)&sgatBars[6], (DWORD)&sgatFontDesc[0], 4 },
	{ 6, 671, 433, 96, 32, VK_RETURN, 5102, &sghCelCancelBlank, ChatDlgOnPopupClose, 0, 0, 0 },
	{ 4, 496, 121, 200, 22, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 427, 234, 300, 100, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 427, 243, 300, 70, 0, 0, NULL, NULL, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 433, 433, 96, 32, VK_RETURN, 5103, &sghCelCancelBlank, GateOnQueueCancel, 0, 0, 0 },
	{ 8, 2, 0, 0, 0, 0, 0, NULL, GateOnQueueTimer, 0, 0, 0 },
};
static int sgnLastChannelLine = -2;
static int PLACEHOLDER_UnreferencedData_1002460c = -1;

#define CHAT_DATA			"DATA\\GLOBAL"
#define LADDER_MARK			"-"

void __fastcall ChatDlgClearPanels(void)
{
	GateCloseCreate();
	GateCloseJoin();
	ChatDlgDestroyPanelControls();
	ChatDlgDestroyPanelChildren();
	GateClosePanel();
	sghLadderList = NULL;
	D2WinDestroyChild(&sghOkBox);
	D2WinDestroyChild(&sgh10028364);
	if (gfPopupOpen == 1)
		GateClosePopup();
	if (gnRequest == REQUEST_GAMEINFO)
		gnRequest = REQUEST_NONE;
	if (sghNamesBox)
		D2WinChildSetVisible(sghNamesBox, TRUE);
}

void __fastcall ChatDlgLoadCels(void)
{
	char szPath[MAX_PATH];

	sprintf(szPath, "%s\\UI\\FrontEnd\\PopUpLargest2", CHAT_DATA);
	sghCelPopUpLargest2 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\FrontEnd\\MediumButtonBlank2", CHAT_DATA);
	sghCelMediumButtonBlank2 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\bnet", CHAT_DATA);
	sghCelBnet = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\CURSOR\\ohand", CHAT_DATA);
	sghCelHand = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\CURSOR\\lrotate", CHAT_DATA);
	sghCelRotate = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\scrollbar", CHAT_DATA);
	sghCelScrollbar = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\FRONTEND\\joingamescrollbars", CHAT_DATA);
	sghCelJoinScrollbars = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\chatleftbuttons", CHAT_DATA);
	sghCelChatLeft = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\chatleftbuttons1", CHAT_DATA);
	sghCelChatLeft1 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\chatleftbuttons2", CHAT_DATA);
	sghCelChatLeft2 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\chatrightbuttons", CHAT_DATA);
	sghCelChatRight = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\chatrighttopbuttons", CHAT_DATA);
	sghCelChatRightTop = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\chatarrows", CHAT_DATA);
	sghCelChatArrows = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\joingamebckg", CHAT_DATA);
	sghCelJoinBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\GameButtonBlank", CHAT_DATA);
	sghCelGameButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\joingameclickbox", CHAT_DATA);
	sghCelJoinClickBox = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\numberarrows", CHAT_DATA);
	sghCelNumberArrows1 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\numberarrows", CHAT_DATA);
	sghCelNumberArrows2 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\numberarrows", CHAT_DATA);
	sghCelNumberArrows3 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\numberarrows", CHAT_DATA);
	sghCelNumberArrows4 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\numbergreyarrows", CHAT_DATA);
	sghCelNumberGreyArrows = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\GreyLevelBox", CHAT_DATA);
	sghCelGreyLevelBox = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\createjoinbckg", CHAT_DATA);
	sghCelCreateJoinBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\okaybutton", CHAT_DATA);
	sghCelOkayButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\creategamebckg", CHAT_DATA);
	sghCelCreateGameBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\creategamebutton", CHAT_DATA);
	sghCelCreateGameButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\widebuttonblank", CHAT_DATA);
	sghCelWideButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\CancelButtonBlank", CHAT_DATA);
	sghCelCancelBlank = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\yesnobuttonblank", CHAT_DATA);
	sghCelYesNoButtonBlank = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\D2logoBlackBnet", CHAT_DATA);
	sghCelLogoBlack = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\D2logoBnet", CHAT_DATA);
	sghCelLogo = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\blankbckg2", CHAT_DATA);
	sghCelBlankBckg2 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\gembutton", CHAT_DATA);
	sghCelGemButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\LadderChoiceEXP", CHAT_DATA);
	sghCelLadderChoice = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\HardcoreLadderBckg", CHAT_DATA);
	sghCelHardcoreLadder = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\EditProfileBckg", CHAT_DATA);
	sghCelEditProfile = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\PlayerProfileBckg", CHAT_DATA);
	sghCelPlayerProfile = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\HelpBckg", CHAT_DATA);
	sghCelHelpBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\radiobutton", CHAT_DATA);
	sghCelRadio = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\BIGMENU\\radiobuttonGrey", CHAT_DATA);
	sghCelRadioGrey = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\PopUpOK", CHAT_DATA);
	sghCelPopUpOk = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\CancelButtonBlank", CHAT_DATA);
	sghCelCancel = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\overalltab", CHAT_DATA);
	sghCelOverallTab = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\amazontab", CHAT_DATA);
	sghCelAmazonTab = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\sorceresstab", CHAT_DATA);
	sghCelSorceressTab = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\necromancertab", CHAT_DATA);
	sghCelNecromancerTab = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\paladintab", CHAT_DATA);
	sghCelPaladinTab = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\barbariantab", CHAT_DATA);
	sghCelBarbarianTab = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\druidtab", CHAT_DATA);
	sghCelDruidTab = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\BIGMENU\\assassintab", CHAT_DATA);
	sghCelAssassinTab = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\SquelchAura", CHAT_DATA);
	sghCelSquelchAura = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\SelectAura", CHAT_DATA);
	sghCelSelectAura = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	D2CompSetMarkerCels(sghCelSquelchAura, sghCelSelectAura);
}

void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}

void __fastcall ChatDlgFreeCels(void)
{
	if (sghCelPopUpLargest2)
	{
		D2WinArchiveFreeCel(sghCelPopUpLargest2);
		sghCelPopUpLargest2 = NULL;
	}
	if (sghCelMediumButtonBlank2)
	{
		D2WinArchiveFreeCel(sghCelMediumButtonBlank2);
		sghCelMediumButtonBlank2 = NULL;
	}
	if (sghCelBnet)
	{
		D2WinArchiveFreeCel(sghCelBnet);
		sghCelBnet = NULL;
	}
	if (sghCelHand)
	{
		D2WinArchiveFreeCel(sghCelHand);
		sghCelHand = NULL;
	}
	if (sghCelRotate)
	{
		D2WinArchiveFreeCel(sghCelRotate);
		sghCelRotate = NULL;
	}
	if (sghCelScrollbar)
	{
		D2WinArchiveFreeCel(sghCelScrollbar);
		sghCelScrollbar = NULL;
	}
	if (sghCelJoinScrollbars)
	{
		D2WinArchiveFreeCel(sghCelJoinScrollbars);
		sghCelJoinScrollbars = NULL;
	}
	if (sghCelChatLeft)
	{
		D2WinArchiveFreeCel(sghCelChatLeft);
		sghCelChatLeft = NULL;
	}
	if (sghCelChatLeft1)
	{
		D2WinArchiveFreeCel(sghCelChatLeft1);
		sghCelChatLeft1 = NULL;
	}
	if (sghCelChatLeft2)
	{
		D2WinArchiveFreeCel(sghCelChatLeft2);
		sghCelChatLeft2 = NULL;
	}
	if (sghCelChatRight)
	{
		D2WinArchiveFreeCel(sghCelChatRight);
		sghCelChatRight = NULL;
	}
	if (sghCelChatRightTop)
	{
		D2WinArchiveFreeCel(sghCelChatRightTop);
		sghCelChatRightTop = NULL;
	}
	if (sghCelChatArrows)
	{
		D2WinArchiveFreeCel(sghCelChatArrows);
		sghCelChatArrows = NULL;
	}
	if (sghCelJoinBckg)
	{
		D2WinArchiveFreeCel(sghCelJoinBckg);
		sghCelJoinBckg = NULL;
	}
	if (sghCelGameButton)
	{
		D2WinArchiveFreeCel(sghCelGameButton);
		sghCelGameButton = NULL;
	}
	if (sghCelJoinClickBox)
	{
		D2WinArchiveFreeCel(sghCelJoinClickBox);
		sghCelJoinClickBox = NULL;
	}
	if (sghCelNumberArrows1)
	{
		D2WinArchiveFreeCel(sghCelNumberArrows1);
		sghCelNumberArrows1 = NULL;
	}
	if (sghCelNumberArrows2)
	{
		D2WinArchiveFreeCel(sghCelNumberArrows2);
		sghCelNumberArrows2 = NULL;
	}
	if (sghCelNumberArrows3)
	{
		D2WinArchiveFreeCel(sghCelNumberArrows3);
		sghCelNumberArrows3 = NULL;
	}
	if (sghCelNumberArrows4)
	{
		D2WinArchiveFreeCel(sghCelNumberArrows4);
		sghCelNumberArrows4 = NULL;
	}
	if (sghCelNumberGreyArrows)
	{
		D2WinArchiveFreeCel(sghCelNumberGreyArrows);
		sghCelNumberGreyArrows = NULL;
	}
	if (sghCelGreyLevelBox)
	{
		D2WinArchiveFreeCel(sghCelGreyLevelBox);
		sghCelGreyLevelBox = NULL;
	}
	if (sghCelCreateJoinBckg)
	{
		D2WinArchiveFreeCel(sghCelCreateJoinBckg);
		sghCelCreateJoinBckg = NULL;
	}
	if (sghCelOkayButton)
	{
		D2WinArchiveFreeCel(sghCelOkayButton);
		sghCelOkayButton = NULL;
	}
	if (sghCelCreateGameBckg)
	{
		D2WinArchiveFreeCel(sghCelCreateGameBckg);
		sghCelCreateGameBckg = NULL;
	}
	if (sghCelCreateGameButton)
	{
		D2WinArchiveFreeCel(sghCelCreateGameButton);
		sghCelCreateGameButton = NULL;
	}
	if (ghCelAd)
	{
		D2WinArchiveFreeCel(ghCelAd);
		ghCelAd = NULL;
	}
	if (sghCelWideButton)
	{
		D2WinArchiveFreeCel(sghCelWideButton);
		sghCelWideButton = NULL;
	}
	if (sghCelCancelBlank)
	{
		D2WinArchiveFreeCel(sghCelCancelBlank);
		sghCelCancelBlank = NULL;
	}
	if (sghCelYesNoButtonBlank)
	{
		D2WinArchiveFreeCel(sghCelYesNoButtonBlank);
		sghCelYesNoButtonBlank = NULL;
	}
	if (sghCelLogoBlack)
	{
		D2WinArchiveFreeCel(sghCelLogoBlack);
		sghCelLogoBlack = NULL;
	}
	if (sghCelLogo)
	{
		D2WinArchiveFreeCel(sghCelLogo);
		sghCelLogo = NULL;
	}
	if (sghCelBlankBckg2)
	{
		D2WinArchiveFreeCel(sghCelBlankBckg2);
		sghCelBlankBckg2 = NULL;
	}
	if (sghCelGemButton)
	{
		D2WinArchiveFreeCel(sghCelGemButton);
		sghCelGemButton = NULL;
	}
	if (sghCelLadderChoice)
	{
		D2WinArchiveFreeCel(sghCelLadderChoice);
		sghCelLadderChoice = NULL;
	}
	if (sghCelHardcoreLadder)
	{
		D2WinArchiveFreeCel(sghCelHardcoreLadder);
		sghCelHardcoreLadder = NULL;
	}
	if (sghCelPlayerProfile)
	{
		D2WinArchiveFreeCel(sghCelPlayerProfile);
		sghCelPlayerProfile = NULL;
	}
	if (sghCelHelpBckg)
	{
		D2WinArchiveFreeCel(sghCelHelpBckg);
		sghCelHelpBckg = NULL;
	}
	if (sghCelEditProfile)
	{
		D2WinArchiveFreeCel(sghCelEditProfile);
		sghCelEditProfile = NULL;
	}
	if (sghCelRadio)
	{
		D2WinArchiveFreeCel(sghCelRadio);
		sghCelRadio = NULL;
	}
	if (sghCelRadioGrey)
	{
		D2WinArchiveFreeCel(sghCelRadioGrey);
		sghCelRadio = NULL;
	}
	if (sghCelPopUpOk)
	{
		D2WinArchiveFreeCel(sghCelPopUpOk);
		sghCelPopUpOk = NULL;
	}
	if (sghCelCancel)
	{
		D2WinArchiveFreeCel(sghCelCancel);
		sghCelCancel = NULL;
	}
	if (sghCelOverallTab)
	{
		D2WinArchiveFreeCel(sghCelOverallTab);
		sghCelOverallTab = NULL;
	}
	if (sghCelAmazonTab)
	{
		D2WinArchiveFreeCel(sghCelAmazonTab);
		sghCelAmazonTab = NULL;
	}
	if (sghCelSorceressTab)
	{
		D2WinArchiveFreeCel(sghCelSorceressTab);
		sghCelSorceressTab = NULL;
	}
	if (sghCelNecromancerTab)
	{
		D2WinArchiveFreeCel(sghCelNecromancerTab);
		sghCelNecromancerTab = NULL;
	}
	if (sghCelPaladinTab)
	{
		D2WinArchiveFreeCel(sghCelPaladinTab);
		sghCelPaladinTab = NULL;
	}
	if (sghCelBarbarianTab)
	{
		D2WinArchiveFreeCel(sghCelBarbarianTab);
		sghCelBarbarianTab = NULL;
	}
	if (sghCelDruidTab)
	{
		D2WinArchiveFreeCel(sghCelDruidTab);
		sghCelDruidTab = NULL;
	}
	if (sghCelAssassinTab)
	{
		D2WinArchiveFreeCel(sghCelAssassinTab);
		sghCelAssassinTab = NULL;
	}
	if (sghCelSquelchAura)
	{
		D2WinArchiveFreeCel(sghCelSquelchAura);
		sghCelSquelchAura = NULL;
	}
	if (sghCelSelectAura)
	{
		D2WinArchiveFreeCel(sghCelSelectAura);
		sghCelSelectAura = NULL;
	}
}

void * __cdecl operator new(unsigned int nSize)
{
	return SMemAlloc(nSize, "new", -1, 0);
}

BOOL __fastcall ChatDlgFocusChat(void)
{
	return D2WinSetKeyFocus(ghChatEdit);
}

static BOOL __stdcall ChatDlgOnQuit(_PARAMS *ptMsg)
{
	const Unicode *pwszText;
	D2WINCONTROL *ptChild;

	pwszText = StrGetStringByIndex(5243);
	ChatDlgDestroyPanelChildren();
	ptChild = ChatDlgCreatePanelChild(30);
	D2WinSetInputChild(ptChild, FALSE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = ChatDlgCreatePanelChild(32);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = ChatDlgCreatePanelChild(33);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, pwszText, 0, 0);
	sgpfnDone = ChatDlgOnBoxDone;
	sgdwBoxTick = GetTickCount();
	sgnNextMode = MULTIMODE_FRONTEND;
	D2WinQuitLoop();
	return TRUE;
}

void __fastcall ChatDlgNextToken(void)
{
	do
		gwNextToken++;
	while (!gwNextToken);
}

BOOL __fastcall ChatDlgIsExpansionChar(void)
{
	return gptParams->wCharFlags & 32;
}

BOOL __stdcall ChatDlgCallStored(_PARAMS *ptMsg)
{
	ChatDlgNextToken();
	sgpfnDone(ptMsg);
	return TRUE;
}

BOOL __stdcall ChatDlgSetCallback(DWORD dwUnused, PFNCHATDONE lpCallback)
{
#line 1318
	D2ASSERT(lpCallback);
	ChatDlgClearPanels();
	sgpfnDone = lpCallback;
	return TRUE;
}

static BOOL __stdcall ChatDlgOnUsersPageUp(_PARAMS *ptMsg)
{
	ComCallbackScrollUsers(-10);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnUsersPageDown(_PARAMS *ptMsg)
{
	ComCallbackScrollUsers(10);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnUsersLineUp(_PARAMS *ptMsg)
{
	ComCallbackScrollUsers(-1);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnUsersLineDown(_PARAMS *ptMsg)
{
	ComCallbackScrollUsers(1);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnAd(_PARAMS *ptMsg)
{
	HKEY hKey;
	DWORD dwSize;
	DWORD dwType;
	PROCESS_INFORMATION tProcess;
	STARTUPINFOA tStartup;
	struct
	{
		char szCommand[1024];
		char szKey[1024];
		char szCommandKey[1024];
		char szClass[2048];
	} t;
	const char *pszUrl;
	BOOL fOpened;
	int i;

	pszUrl = (const char *)gptComInt->pfnQueryAdUrl(gdwAdId);
	if (pszUrl)
	{
		fOpened = FALSE;
		t.szClass[0] = gchBlank;
		for (i = 1; i < (int)sizeof(t.szClass); i++)
			t.szClass[i] = 0;
		SetForegroundWindow(GetDesktopWindow());
		sprintf(t.szKey, "%s\\.html", "SOFTWARE\\Classes");
		dwSize = 0;
		if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, t.szKey, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
		{
			dwSize = 1024;
			if (RegQueryValueExA(hKey, NULL, NULL, &dwType, (BYTE *)t.szClass, &dwSize) != ERROR_SUCCESS)
				RegCloseKey(hKey);
			else if (RegCloseKey(hKey) == ERROR_SUCCESS)
			{
				sprintf(t.szCommandKey, "%s\\%s\\shell\\open\\command", "SOFTWARE\\Classes", t.szClass);
				t.szCommand[0] = gchBlank;
				for (i = 1; i < (int)sizeof(t.szCommand); i++)
					t.szCommand[i] = 0;
				dwSize = 0;
				if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, t.szCommandKey, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
				{
					dwSize = 1024;
					if (RegQueryValueExA(hKey, NULL, NULL, &dwType, (BYTE *)t.szCommand, &dwSize) != ERROR_SUCCESS)
						RegCloseKey(hKey);
					else if (RegCloseKey(hKey) == ERROR_SUCCESS)
					{
						strcat(t.szCommand, " ");
						strcat(t.szCommand, pszUrl);
						SMemZero(&tStartup, sizeof(tStartup));
						tStartup.cb = sizeof(tStartup);
						if (CreateProcessA(NULL, t.szCommand, NULL, NULL, FALSE, NORMAL_PRIORITY_CLASS, NULL, NULL, &tStartup, &tProcess))
						{
							CloseHandle(tProcess.hThread);
							CloseHandle(tProcess.hProcess);
							fOpened = TRUE;
						}
					}
				}
			}
		}
		if (!fOpened)
			ChatDlgMessageBox(StrGetStringByIndex(5340), NULL);
		gptComInt->pfnSend16(gdwAdId, !fOpened);
	}
	return TRUE;
}

BOOL __fastcall ChatDlgShowNames(BOOL fShow)
{
	D2WinChildSetVisible(sghNamesBox, fShow);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnChannels(_PARAMS *ptMsg)
{
	char szName[32];
	const char *pszChannel;
	const Unicode *pwszName;
	BOOL fEnabled;

	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	ChatDlgClearPanels();
	sghSubBckg = D2WinCreateChild(&gatControls[53]);
	sghSubTitle = D2WinCreateChild(&gatControls[54]);
	D2WinTextBoxAddLineUnicode(sghSubTitle, StrGetStringByIndex(5261));
	sghSubEditLabel = D2WinCreateChild(&gatControls[55]);
	D2WinTextBoxAddLineUnicode(sghSubEditLabel, StrGetStringByIndex(5262));
	sghSubListLabel = D2WinCreateChild(&gatControls[56]);
	D2WinTextBoxAddLineUnicode(sghSubListLabel, StrGetStringByIndex(5263));
	sghSubOk = D2WinCreateChild(&gatControls[60]);
	sghSubCancel = D2WinCreateChild(&gatControls[97]);
	D2WinSetEscapeButton(sghSubCancel);
	sghSubEdit = D2WinCreateChild(&gatControls[57]);
	D2WinEditBoxSetMaxLength(sghSubEdit, 32);
	D2WinEditBoxSetKeyProc(sghSubEdit, ChatDlgChannelKey);
	D2WinEditBoxSetKeyPostProc(sghSubEdit, ChatDlgChannelPost);
	sghSubList = D2WinCreateChild(&gatControls[59]);
	pszChannel = (const char *)gptComInt->pfnRequest0B(gptParams->wCharFlags & 32);
	D2WinTextBoxAddLineUTF(sghSubList, gptParams->szFirstChannel);
	if (gptParams->szChannel[0] && strcmp((const char *)gptParams->szFirstChannel, (const char *)gptParams->szChannel))
		D2WinTextBoxAddLineUTF(sghSubList, gptParams->szChannel);
	while (*pszChannel)
	{
		if (!gptParams->szChannel[0] || strcmp(pszChannel, (const char *)gptParams->szChannel))
			D2WinTextBoxAddLineUTF(sghSubList, pszChannel);
		while (*pszChannel)
			pszChannel++;
		pszChannel++;
	}
	D2WinEditBoxSetStringUTF(sghSubEdit, ComCallbackChannelName());
	D2WinSetKeyFocus(sghSubEdit);
	D2WinEditBoxSelectAll(sghSubEdit);
	D2WinTextBoxSetTop(sghSubList, 0);
	pwszName = D2WinEditBoxGetString(sghSubEdit);
	fEnabled = FALSE;
	if (pwszName)
	{
		Unicode::unicode2Win(szName, pwszName, 31);
		if (strlen(szName) >= 1)
			fEnabled = TRUE;
	}
	D2WinChildSetEnabled(sghSubOk, fEnabled);
	return TRUE;
}

static void __fastcall ChatDlgCreateLadderMenu(void)
{
	D2WINCONTROL *ptChild;

	ChatDlgCreatePanelChild(90);
	ptChild = ChatDlgCreatePanelChild(91);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5317));
	ChatDlgCreatePanelChild(92);
	ChatDlgCreatePanelChild(94);
	ChatDlgCreatePanelChild(95);
	ChatDlgCreatePanelChild(96);
	ptChild = ChatDlgCreatePanelChild(97);
	D2WinSetEscapeButton(ptChild);
}

static BOOL __stdcall ChatDlgOnLadder(_PARAMS *ptMsg)
{
	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	ChatDlgClearPanels();
	ChatDlgCreateLadderMenu();
	return TRUE;
}

static BOOL __stdcall ChatDlgOnChannelOk(_PARAMS *ptMsg)
{
	char szChannel[256];
	const Unicode *pwszChannel;

	if (!D2WinChildGetEnabled(sghSubOk))
		return FALSE;
	pwszChannel = D2WinEditBoxGetString(sghSubEdit);
	if (pwszChannel)
	{
		Unicode::unicode2Win(szChannel, pwszChannel, 256);
		gptComInt->pfnSend0C(szChannel, FALSE, FALSE);
		ChatDlgClosePanels();
	}
	return TRUE;
}

static BOOL __fastcall ChatDlgChannelDoubleClick(int nLine)
{
	DWORD dwTick;

	dwTick = GetTickCount();
	if (nLine == sgnLastChannelLine && dwTick - sgdwLastClick <= DOUBLECLICK_TICKS)
		return TRUE;
	sgnLastChannelLine = nLine;
	sgdwLastClick = dwTick;
	return FALSE;
}

static BOOL __stdcall ChatDlgOnChannelList(_PARAMS *ptMsg)
{
	char szChannel[256];
	const Unicode *pwszText;
	int nLine;
	DWORD dwTick;

	nLine = D2WinTextBoxGetSelectedNum(sghSubList);
	if (nLine == -1)
		return FALSE;
	if (ptMsg->dwMessage == WM_LBUTTONDOWN && ChatDlgChannelDoubleClick(nLine))
	{
		pwszText = D2WinEditBoxGetString(sghSubEdit);
		if (!pwszText)
			return FALSE;
		Unicode::unicode2Win(szChannel, pwszText, 256);
		gptComInt->pfnSend0C(szChannel, FALSE, FALSE);
		ChatDlgClosePanels();
		return FALSE;
	}
	pwszText = D2WinTextBoxGetSelectedLine(sghSubList);
	if (pwszText)
	{
		D2WinEditBoxSetStringUnicode(sghSubEdit, pwszText);
		D2WinSetKeyFocus(0);
	}
	return FALSE;
}

static BOOL __stdcall ChatDlgChatKey(void *hEditBox, int nPos, char *pchKey)
{
	struct
	{
		char szText[256];
		char szChar[256];
		char szBefore[256];
		char szAfter[256];
	} t;
	const Unicode *pwszText;
	int nLength;

	if (*pchKey == 14)
	{
		pwszText = D2WinEditBoxGetString(ghChatEdit);
		if (pwszText && gptSelectedUnit)
		{
			ChatDlgGetCharName(gptSelectedUnit->szName, t.szChar);
			Unicode awszText[256];

			Unicode::unicode2Win(t.szText, pwszText, 256);
			nLength = strlen(t.szText);
			if (nLength + (int)strlen(t.szChar) > 255)
				return FALSE;
			strncpy(t.szBefore, t.szText, nPos);
			t.szBefore[nPos] = 0;
			strncpy(t.szAfter, &t.szText[nPos], nLength - nPos);
			t.szAfter[nLength - nPos] = 0;
			sprintf(t.szText, "%s%s%s", t.szBefore, t.szChar, t.szAfter);
			Unicode::win2Unicode(awszText, t.szText, 256);
			D2WinEditBoxSetStringUnicode(ghChatEdit, awszText);
		}
		return FALSE;
	}
	if (*pchKey == '\t')
	{
		if (sgnHistory)
		{
			if (++sgnHistoryIndex >= sgnHistory)
				sgnHistoryIndex = 0;
			D2WinEditBoxSetStringUTF(ghChatEdit, sgaszHistory[sgnHistoryIndex]);
		}
		return FALSE;
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgChannelKey(void *hEditBox, int nPos, char *pchKey)
{
	D2WinTextBoxSetSelectedNum(sghSubList, -1);
	return TRUE;
}

BOOL __fastcall ChatDlgOkBox(const Unicode *pwszText, PFNCHATDONE pfnDone)
{
	ChatDlgClearPanels();
	if (sghNamesBox)
		D2WinChildSetVisible(sghNamesBox, FALSE);
	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	D2WinTextBoxAddLineUnicode(sghOkBox = D2WinCreateChild(&gatControls[26]), pwszText);
	sgpfnDone = pfnDone;
	return TRUE;
}

void __fastcall ChatDlgClosePanels(void)
{
	ChatDlgClearPanels();
	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	gnRequest = REQUEST_NONE;
}

BOOL __stdcall ChatDlgIdle(DWORD dwPass)	/* FIT: == 0 / == FALSE, dwStatus and pszAddress for the inline size */
{

	RECT tRect;
	BOOL fPolled;
	BOOL fTimer;
	D2MCPGAMEINFO *ptInfo;
	const char *pszAddress;
	DWORD dwStatus;
	DWORD dwElapsed;
	DWORD dwToken;

	Unicode awszUnused[128];
	SetRect(&tRect, 145, 11, 655, 71);
	if (D2WinMouseInRect(&tRect))
		D2WinSetCursor(sghCelRotate);
	else
		D2WinSetCursor(sghCelHand);
	if (gnRequest == REQUEST_JOIN)
	{
		if (sgdwBoxTick > 0)
		{
			dwElapsed = GetTickCount() - sgdwBoxTick;
			if (dwElapsed > 30000)
			{
				gnRequest = REQUEST_NONE;
				ChatDlgOkBox(StrGetStringByIndex(5141), NULL);
				sgdwBoxTick = 0;
			}
		}
	}
	fPolled = TRUE;
	while (fPolled)
	{
		fPolled = ComCallbackPump();
		fPolled |= D2MCPPoll();
		switch (gnRequest)
		{
		case REQUEST_CREATE:
			if (D2MCPIsConnected() == FALSE)
				break;
			dwToken = D2MCPGetReplyToken();
			if (!dwToken || dwToken != gwRequestToken)
				break;
			dwStatus = D2MCPGetStatus();
			switch (dwStatus)
			{
			case 0:
				gnRequest = REQUEST_JOIN;
				ChatDlgNextToken();
				ToMCPSendJoinGame(gptParams->szGameName, gptParams->szGamePassword, gwNextToken);
				gwRequestToken = gwNextToken;
				gptComInt->pfnSend1C(gptParams->szGameName, (const char *)gptParams->szGamePassword, &gchBlank);
				break;
			case 30:
				gnRequest = REQUEST_NONE;
				ChatDlgOkBox(StrGetStringByIndex(5137), ChatDlgOnOkDone);
				break;
			case 31:
				gnRequest = REQUEST_NONE;
				ChatDlgOkBox(StrGetStringByIndex(5138), ChatDlgOnOkDone);
				break;
			case 32:
				gnRequest = REQUEST_NONE;
				ChatDlgOkBox(StrGetStringByIndex(5139), ChatDlgOnOkDone);
				break;
			default:
				gnRequest = REQUEST_NONE;
				ChatDlgOkBox(StrGetStringByIndex(5140), ChatDlgOnOkDone);
				break;
			}
			break;
		case REQUEST_JOIN:
			if (D2MCPIsConnected() == FALSE)
				break;
			dwToken = D2MCPGetReplyToken();
			if (!dwToken || dwToken != gwRequestToken)
				break;
			{
				Unicode awszUnused2[512];

				dwStatus = D2MCPGetStatus();
				switch (dwStatus)
				{
				case 0:
					gptParams->dwGameType = 3;
					gptParams->wJoinId = (WORD)D2MCPGetGameId();
					*(DWORD *)gptParams->abGameToken = D2MCPGetGameToken();
					pszAddress = D2MCPGetGameAddress();
					strcpy(gptParams->szServerIp, pszAddress);
					sgnNextMode = MULTIMODE_GAME;
					gptComInt->pfnSend22(gptParams->szGameName, (const char *)gptParams->szGamePassword);
					D2WinSetCursor(0);
					D2WinQuitLoop();
					return TRUE;
				case 42:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox(StrGetStringByIndex(5159), ChatDlgOnOkDone);
					break;
				case 41:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox(StrGetStringByIndex(5160), ChatDlgOnOkDone);
					break;
				case 43:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox(StrGetStringByIndex(5161), ChatDlgOnOkDone);
					break;
				case 44:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox(StrGetStringByIndex(5162), ChatDlgOnOkDone);
					break;
				case 115:
					gnRequest = REQUEST_NONE;
					if (ChatDlgIsExpansionChar())
						ChatDlgOkBox(StrGetStringByIndex(21794), ChatDlgOnOkDone);
					else
						ChatDlgOkBox(StrGetStringByIndex(5364), ChatDlgOnOkDone);
					break;
				case 116:
					gnRequest = REQUEST_NONE;
					if (ChatDlgIsExpansionChar())
						ChatDlgOkBox(StrGetStringByIndex(21793), ChatDlgOnOkDone);
					else
						ChatDlgOkBox(StrGetStringByIndex(5363), ChatDlgOnOkDone);
					break;
				case 113:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox(StrGetStringByIndex(5158), ChatDlgOnOkDone);
					break;
				case 120:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox(StrGetStringByIndex(10101), ChatDlgOnOkDone);
					break;
				case 121:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox(StrGetStringByIndex(10102), ChatDlgOnOkDone);
					break;
				default:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox(StrGetStringByIndex(5141), ChatDlgOnOkDone);
					break;
				}
			}
			break;
		case REQUEST_GAMEINFO:
			if (D2MCPIsConnected() == FALSE)
				break;
			ptInfo = (D2MCPGAMEINFO *)D2MCPGetGameInfo();
			if (ptInfo->wToken == 0)
				break;
			if (ptInfo->wToken == gwRequestToken)
			{
				dwStatus = D2MCPGetStatus();
				if (dwStatus == 51)
					GateShowList();
				else if (dwStatus == 50)
				{
					GateCloseJoin();
					ChatDlgKeepAlive(TRUE);
				}
				else if (ptInfo->fTrailingData)
					GateShowList();
				else
					GateAddGame(ptInfo);
			}
			else if (ptInfo->wToken == gwGameInfoToken)
				GateShowInfo(ptInfo);
			D2MCPClearGameInfo();
			break;
		}
		fTimer = ChatDlgKeepAliveTick();
		if (gnRequest == REQUEST_GAMEINFO)
		{
			dwElapsed = GetTickCount() - sgdwGameInfoTick;
			if (dwElapsed >= KEEPALIVE_TICKS)
			{
				fTimer = TRUE;
				sgdwGameInfoTick += dwElapsed;
				GateRefreshList();
			}
		}
		dwElapsed = GetTickCount() - sgdwListTick;
		if (dwElapsed >= 1000)
		{
			fTimer = TRUE;
			sgdwListTick += dwElapsed;
			GateRequestInfo();
		}
		if (!fTimer)
			return FALSE;
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnOkDone(_PARAMS *ptMsg)
{
	D2WinChildSetVisible(sghNamesBox, TRUE);
	return TRUE;
}

static void __fastcall ChatDlgDestroyPanelControls(void)
{
	D2WinDestroyChild(&sghSubBckg);
	D2WinDestroyChild(&sghSubTitle);
	D2WinDestroyChild(&sghSubEditLabel);
	D2WinDestroyChild(&sghSubListLabel);
	D2WinDestroyChild(&sghSubOk);
	D2WinDestroyChild(&sghSubCancel);
	D2WinDestroyChild(&sghSubEdit);
	D2WinDestroyChild(&sghSubList);
	D2WinSetEscapeButton(gahLobby[10]);
	ChatDlgFocusChat();
}

static BOOL __fastcall ChatDlgKeepAliveTick(void)
{
	DWORD dwElapsed;
	WORD wFlags;
	BOOL fLost;
	BOOL fTimer;

	fTimer = FALSE;
	dwElapsed = GetTickCount() - sgdwKeepAliveTick;
	if (dwElapsed >= KEEPALIVE_TICKS)
	{
		fTimer = TRUE;
		sgdwKeepAliveTick += dwElapsed;
		gptComInt->pfnSend15();
		wFlags = gptParams->wCharFlags;
		if (!(wFlags & 8) || !(wFlags & 4))
		{
			fLost = FALSE;
			if (gptParams->szRealm[0] && !D2MCPIsConnected())
				fLost = TRUE;
			ChatDlgKeepAlive(fLost);
		}
	}
	return fTimer;
}

static void __fastcall ChatDlgKeepAlive(BOOL fLost)
{
	WORD wFlags;

	if (fLost)
	{
		if (!D2MCPIsConnected())
		{
			ChatDlgMessageBox(StrGetStringByIndex(5351), ChatDlgOnLeave);
			return;
		}
		gnRequest = REQUEST_NONE;
		ChatDlgOkBox(StrGetStringByIndex(10818), ChatDlgOnOkDone);
		if (sghNamesBox)
			D2WinChildSetVisible(sghNamesBox, FALSE);
		return;
	}
	if (gnRequest == REQUEST_NONE && sghOkBox)
		ChatDlgClearPanels();
	wFlags = gptParams->wCharFlags;
	if (!(wFlags & 8) || !(wFlags & 4))
	{
		D2WinChildSetEnabled(gahLobby[6], TRUE);
		D2WinChildSetEnabled(gahLobby[8], TRUE);
	}
	D2WinChildSetEnabled(gahLobby[9], gfOpenBattleNet == FALSE);
	if (sghNamesBox)
		D2WinChildSetVisible(sghNamesBox, TRUE);
}

BOOL __stdcall ChatDlgWaitDone(DWORD dwPass)
{
	if (WaitForSingleObject(D2MCPGetThread(), 0) == WAIT_OBJECT_0 || sgfReconnectCancelled)
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall ChatDlgReconnectIdle(DWORD dwPass)
{
	D2MCPPoll();
	if (D2MCPGetSelectCharacterReply() || !D2MCPIsConnected() || sgfReconnectCancelled)
	{
		D2MCPSetSelectCharacterReply(FALSE);
		D2WinQuitLoop();
	}
	return TRUE;
}

BOOL __fastcall ChatDlgReconnect(void)
{
	BNREPLY35 *ptReply;

	if (!gptParams->szRealm[0])
		return TRUE;
	if (!gptComInt || !gptComInt->pfnIsConnected())
		return FALSE;
	if (D2MCPIsConnected())
		return TRUE;
	sgfReconnectCancelled = FALSE;
	ChatDlgMessageBoxCancel(StrGetStringByIndex(5243), ChatDlgOnReconnectCancel);
	ptReply = gptComInt->pfnRequest35(gptParams->szRealm, "password");
	if (!ptReply || ptReply->dwLength <= 8)
		return FALSE;
	D2MCPConnect((D2MCPCONNECT *)ptReply->abData);
	D2WinLoop(ChatDlgWaitDone);
	ChatDlgDestroyPanelChildren();
	if (!sgfReconnectCancelled && D2MCPIsConnected() && !D2MCPGetStatus())
	{
		ToMCPSelectCharacter(gptParams->szName);
		D2WinLoop(ChatDlgReconnectIdle);
		ChatDlgDestroyPanelChildren();
		return D2MCPGetStatus() == 0;
	}
	ChatDlgDestroyPanelChildren();
	return FALSE;
}

BOOL __stdcall ChatDlgOnReconnectCancel(_PARAMS *ptMsg)
{
	sgfReconnectCancelled = TRUE;
	return TRUE;
}

int __fastcall ChatDlgRealmLost(void)
{
	if (gptParams->szRealm[0])
	{
		if (!D2MCPIsConnected())
			return -1;
	}
	return 0;
}
BOOL __fastcall ChatDlgMain(INIT_PARAMS *ptParams)
{
	char szChat[128];
	char szNames[512];
	void *ptPicture;
	void *ptBanner;
	D2CHATNAME *ptName;
	D2CHATNAME *ptNext;
	DWORD dwStart;
	DWORD dwElapsed;
	int nLength;
	int i;

	dwStart = GetTickCount();
	ErrorManagerLog("[D2MULTI]  Start entering at %d\n", dwStart);
	if (!StrNewTable(D2WinArchiveGetArchive(), NULL, FogIsExpansion()))
		return TRUE;
	sgnNextMode = 0;
	gnRequest = REQUEST_NONE;
	gptComInt = (BNCLIENTINTERFACE *)ptParams->dwComInt;
#line 2627
	D2ASSERT(gptComInt);
	if (!gptComInt->pfnIsConnected())
		sgnNextMode = MULTIMODE_FRONTEND;
	else
	{
		ChatDlgLoadCels();
		D2WinSetCursor(sghCelHand);
		sghChatBox = NULL;
		D2WinSetBackground(sghCelBnet);
		for (i = 0; i < NUM_LOBBY_CONTROLS; i++)
			gahLobby[i] = D2WinCreateChild(&gatControls[i]);
		sghTitleBox = D2WinCreateChild(&gatControls[20]);
		sghChatBox = D2WinCreateChild(&gatControls[18]);
		ghChatEdit = D2WinCreateChild(&gatControls[19]);
		D2WinEditBoxSetKeyProc(ghChatEdit, ChatDlgChatKey);
		D2WinEditBoxSetKeyPostProc(ghChatEdit, ChatDlgChatPost);
		D2WinSetKeyFocus(ghChatEdit);
		D2WinEditBoxSetMaxLength(ghChatEdit, 200);
		ComCallbackUpdateButtons();
		D2WinChildSetOnTop(gahLobby[11], TRUE);
		D2WinChildSetOnTop(gahLobby[12], TRUE);
		D2WinChildSetOnTop(gahLobby[13], TRUE);
		D2WinChildSetOnTop(gahLobby[14], TRUE);
		for (i = 0; i < NUM_LOBBY_BUTTONS; i++)
			gahLobbyButtons[i] = (D2WINCONTROL *)D2WinButtonCreate(40 + i * 60, 591, 60, 100, 0, ComCallbackOnUserButton, 0, 0, 4, 0, 0);
		ghUserList = D2WinCreateChild(&gatControls[17]);
		D2WinChildSetVisible(ghUserList, FALSE);
		for (i = 0; i < NUM_HISTORY; i++)
			sgaszHistory[i][0] = 0;
		sgnHistoryIndex = -1;
		sgnHistory = 0;
		ChatDlgClosePanels();
		ptPicture = D2WinCreateChild(&gatControls[21]);
		sghNamesFrame = D2WinCreateChild(&gatControls[22]);
		sghNamesBox = D2WinCreateChild(&gatControls[23]);
		D2MCPSetNewsCallback(ChatDlgOnNews);
		((BOOL (__cdecl *)(void))ToMCPSendNewsRequest)();
		{
			Unicode awszNames[512];

			if (sghNamesBox)
			{
				szNames[0] = 0;
				nLength = 0;
				for (ptName = sgptNames; ptName && nLength < 512; ptName = ptName->ptNext)
				{
					strncat(szNames, ptName->szText, 512 - nLength);
					nLength = strlen(szNames);
				}
				if (!szNames[0])
					D2WinChildSetVisible(sghNamesFrame, TRUE);
				else
					D2WinChildSetVisible(sghNamesFrame, FALSE);
				Unicode::win2Unicode(awszNames, szNames, 512);
				D2WinTextBoxAddColorLineUnicode(sghNamesBox, awszNames, 1, 0);
			}
		}
		ptBanner = D2WinCreateChild(&gatControls[24]);
		sghGem = D2WinCreateChild(&gatControls[25]);
		if (sgdwGemActive)
			D2WinButtonSetFirstCel(sghGem, 2);
		if ((gptParams->wCharFlags & 8) && (gptParams->wCharFlags & 4))
		{
			D2WinChildSetEnabled(gahLobby[6], FALSE);
			D2WinChildSetEnabled(gahLobby[8], FALSE);
		}
		D2WinSetEscapeButton(gahLobby[10]);
		sgch100271f4 = 0;
		sgch100272f8 = 0;
		D2SoundFastInit();
		D2SoundFastLoad("data\\global\\sfx\\cursor\\button.wav");
		if (D2SoundGetOptionsMusic())
			D2SoundSmpMusicSetState(1);
		gfOpenBattleNet = gptParams->bConnectMode == 4;
		D2WinChildSetEnabled(gahLobby[9], gfOpenBattleNet == FALSE);
		if (ChatDlgReconnect())
		{
			sprintf(szChat, "%s,%s", ptParams->szRealm, ptParams->szName);
			gptComInt->pfnEnterChat(ptParams->szName, szChat, 37, (const char *)ptParams->szChannel, ptParams->wCharFlags & 32);
			dwElapsed = GetTickCount() - dwStart;
			ErrorManagerLog("[D2MULTI]  Finish entering at %d.  Elapsed: %d\n", GetTickCount(), dwElapsed);
		}
		else
		{
			ErrorManagerLog("[D2MULTI]  Could not restore MCP connection.");
			gptComInt->pfnDisconnect();
		}
		if (gptComInt->pfnIsConnected())
		{
			D2MCPSetQueueReply(FALSE);
			D2WinLoop(ChatDlgIdle);
			if (D2MCPGetQueueReply())
				ChatDlgCancelQueue();
			gptComInt->pfnLeaveChannel();
			if (sgnNextMode != MULTIMODE_FRONTEND)
				D2MCPClose();
		}
		else
			sgnNextMode = MULTIMODE_FRONTEND;
		dwStart = GetTickCount();
		ErrorManagerLog("[D2MULTI]  Start closing at %d\n", dwStart);
		D2SoundFastShutdown();
		ComCallbackFreeUsers();
		D2CompFreeAll();
		ChatDlgClearPanels();
		for (ptName = sgptNames; ptName; ptName = ptNext)
		{
			ptNext = ptName->ptNext;
#line 6103
			D2FREE2(ptName);
		}
		sgptNames = NULL;
		D2WinDestroyChild(&sghChatBox);
		D2WinDestroyChild(&sghTitleBox);
		D2WinDestroyChild(&ptPicture);
		D2WinDestroyChild(&ptBanner);
		D2WinDestroyChild(&sghNamesFrame);
		D2WinDestroyChild(&sghNamesBox);
		D2WinDestroyChild(&sghGem);
		D2WinDestroyChild(&ghChatEdit);
		for (i = 0; i < NUM_LOBBY_BUTTONS; i++)
			D2WinDestroyChild(&gahLobbyButtons[i]);
		D2WinDestroyChild(&ghUserList);
		for (i = 0; i < NUM_LOBBY_CONTROLS; i++)
			D2WinDestroyChild(&gahLobby[i]);
		D2WinSetBackground(0);
		D2WinSetCursor(0);
		ChatDlgFreeCels();
	}
	StrDeleteTable();
	ErrorManagerLog("[D2MULTI]  Finish closing at %d.  Elapsed: %d\n", GetTickCount(), GetTickCount() - dwStart);
	return TRUE;
}

static BOOL __stdcall ChatDlgChatPost(_PARAMS *ptMsg)
{
	ComCallbackUpdateButtons();
	return TRUE;
}

BOOL __fastcall ChatDlgCreateGame(D2MCPGAMECREATE *ptGame, const char *pszServerIp)
{
	ChatDlgSetCallback(0, ChatDlgOnOkDone);
	strcpy(gptParams->szGameName, ptGame->szGameName);
	strcpy(gptParams->szGamePassword, ptGame->szPassword);
	strcpy(gptParams->szGameDescription, ptGame->szDescription);
	gnRequest = REQUEST_CREATE;
	if (gptParams->szRealm[0])
	{
		if (D2MCPIsConnected())
		{
			gptParams->dwGameType = 2;
			ChatDlgNextToken();
			D2MCPSetQueueReply(FALSE);
			ToMCPSendCreateGame(ptGame, gwNextToken);
			gwRequestToken = gwNextToken;
			return TRUE;
		}
		gnRequest = REQUEST_NONE;
		ChatDlgOkBox(StrGetStringByIndex(10818), ChatDlgOnOkDone);
		return FALSE;
	}
	gptParams->dwGameType = 6;
	strcpy(gptParams->szServerIp, pszServerIp);
	sgnNextMode = MULTIMODE_GAME;
	D2WinSetCursor(0);
	D2WinQuitLoop();
	return TRUE;
}

BOOL __fastcall ChatDlgJoinGame(WORD wGameId, const char *pszName, const char *pszPassword, const char *pszServerIp)
{
	gnRequest = REQUEST_JOIN;
	ChatDlgSetCallback(0, ChatDlgOnOkDone);
	gptParams->wJoinId = wGameId;
	strcpy(gptParams->szGameName, pszName);
	strcpy(gptParams->szGamePassword, pszPassword);
	if (gptParams->szRealm[0])
	{
		if (D2MCPIsConnected())
		{
			gptParams->dwGameType = 3;
			ChatDlgNextToken();
			ToMCPSendJoinGame(pszName, pszPassword, gwNextToken);
			gwRequestToken = gwNextToken;
			D2WinChildSetVisible(sghNamesBox, TRUE);
			return TRUE;
		}
		gnRequest = REQUEST_NONE;
		ChatDlgOkBox(StrGetStringByIndex(5139), ChatDlgOnOkDone);
		return FALSE;
	}
	gptParams->dwGameType = 7;
	strcpy(gptParams->szServerIp, pszServerIp);
	sgnNextMode = MULTIMODE_GAME;
	D2WinSetCursor(0);
	D2WinQuitLoop();
	return TRUE;
}

int __fastcall ChatDlgRun(INIT_PARAMS *ptParams)
{
	gptParams = ptParams;
	D2WinCreateParent();
	D2WinResizeWindow(1);
	ChatDlgMain(ptParams);
	D2WinCloseParent();
	return sgnNextMode;
}

BOOL __fastcall ChatDlgAddLine(const Unicode *pwszText, DWORD dwColor)
{
	if (sghChatBox != NULL)	/* FIT: != NULL for the inline size */
		D2WinTextBoxAddColorLineUnicode(sghChatBox, pwszText, dwColor, 0);
	return TRUE;
}

BOOL __fastcall ChatDlgSetTitle(const Unicode *pwszText)
{
	D2WinClearTextBox(sghTitleBox);
	D2WinTextBoxAddColorLineUnicode(sghTitleBox, pwszText, 3, 0);
	return TRUE;
}

static BOOL __stdcall ChatDlgChannelPost(_PARAMS *ptMsg)
{
	char szName[32];
	const Unicode *pwszName;
	BOOL fEnabled;

	pwszName = D2WinEditBoxGetString(sghSubEdit);
	fEnabled = FALSE;
	if (pwszName)
	{
		Unicode::unicode2Win(szName, pwszName, 31);
		if (strlen(szName) >= 1)
			fEnabled = TRUE;
	}
	D2WinChildSetEnabled(sghSubOk, fEnabled);
	return TRUE;
}

BOOL __stdcall ChatDlgOnLeave(_PARAMS *ptMsg)
{
	sgnNextMode = MULTIMODE_FRONTEND;
	D2WinQuitLoop();
	return TRUE;
}

static BOOL __fastcall ChatDlgSendChatText(void);

static BOOL __fastcall ChatDlgHasWord(const char *pszText)
{
	char szCopy[256];

	strcpy(szCopy, pszText);
	char szDelim[] = " ";
	if (strtok(szCopy, szDelim))
		return TRUE;
	D2WinEditBoxSetStringUnicode(ghChatEdit, 0);
	return FALSE;
}

BOOL __stdcall ChatDlgChatEnter(const Unicode *pwszText)
{
	char szText[256];

	sgnHistoryIndex = -1;
	if (!Unicode::strlen(pwszText))
		return FALSE;
#line 3912
	D2ASSERT(gptComInt);
	Unicode::unicode2Win(szText, pwszText, 256);
	if (!ChatDlgHasWord(szText))
		return TRUE;
	strcpy(sgszChatText, szText);
	ChatDlgSendChatText();
	return TRUE;
}

static int __fastcall ChatDlgCommandCompare(const char *pszText, const char *pszCommand)
{
	unsigned int nCount;
	int nDiff;

	if (strlen(pszText) < strlen(pszCommand))
		return -1;
	nCount = strlen(pszCommand);
	while (nCount--)
	{
		nDiff = toupper(*pszText) - toupper(*pszCommand);
		if (nDiff)
		{
			if (nDiff > 0)
				return 1;
			return -1;
		}
		pszText++;
		pszCommand++;
	}
	return 0;
}

void __fastcall ChatDlgAddHistory(const char *pszText)
{
	memmove(&sgaszHistory[1], &sgaszHistory[0], sizeof(sgaszHistory) - sizeof(sgaszHistory[0]));
	strcpy(sgaszHistory[0], pszText);
}

static BOOL __fastcall ChatDlgNotifyCommand(char *pszText, const char *pszCommand)	/* FIT: != 0 / == 0 for the inline size */
{
	unsigned int nLength;

	nLength = strlen(pszCommand);
	if (ChatDlgCommandCompare(pszText, pszCommand) != 0 || (pszText[nLength] != ' ' && pszText[nLength] != 0))
		return FALSE;
	if (ChatDlgCommandCompare(pszText, pszCommand) == 0)
	{
		char szNotice[256];

		gfNotify = !gfNotify;
		Unicode awszNotice[256];
		if (gfNotify)
			strcpy(szNotice, "Player entering/leaving notifications are enabled.");
		else
			strcpy(szNotice, "Player entering/leaving notifications are disabled.");
		Unicode::toUnicode(awszNotice, szNotice, 512);
		ChatDlgAddLine(awszNotice, 3);
	}
	return TRUE;
}

static BOOL __fastcall ChatDlgReplyCommand(char *pszText, const char *pszCommand)
{
	char szPrefix[256];
	char szCopy[256];
	char *pszWord;
	char *pszMessage;
	unsigned int nLength;
	int nWords;

	nLength = strlen(pszCommand);
	if (ChatDlgCommandCompare(pszText, pszCommand) || (pszText[nLength] != ' ' && pszText[nLength]))
		return FALSE;
	if (!strlen(gszReplyName))
	{
		char szLine[256];
		Unicode awszLine[256];

		sprintf(szLine, "Nobody to reply to!");
		Unicode::toUnicode(awszLine, szLine, 256);
		ChatDlgAddLine(awszLine, 1);
		return TRUE;
	}
	sprintf(szPrefix, "%s ", pszCommand);
	strcpy(szCopy, pszText);
	char szDelim[] = " ";
	pszWord = strtok(szCopy, szDelim);
	nWords = 0;
	pszMessage = NULL;
	while (pszWord)
	{
		if (++nWords == 2)
		{
			pszMessage = pszText + (pszWord - szCopy);
			break;
		}
		pszWord = strtok(NULL, szDelim);
	}
	if (nWords != 2)
	{
		char szLine[256];
		Unicode awszLine[256];

		sprintf(szLine, "Correct usage is: %s (message)", pszCommand);
		Unicode::toUnicode(awszLine, szLine, 256);
		ChatDlgAddLine(awszLine, 1);
		return TRUE;
	}
	if (!gptComInt->pfnIsConnected())
		ChatDlgMessageBox(StrGetStringByIndex(5351), ChatDlgOnLeave);
	else
	{
		char szLine[256];

		sprintf(szLine, "/w *%s %s", gszReplyName, pszMessage);
		gptComInt->pfnSend0E(szLine);
	}
	return TRUE;
}

static void __fastcall ChatDlgSendCommand(void)	/* FIT: == FALSE and nHistory for the inline size */
{
	int nHistory;

	ChatDlgAddHistory(sgszChatText);
	nHistory = sgnHistory + 1;
	sgnHistory = nHistory;
	if (nHistory >= NUM_HISTORY)
		sgnHistory = NUM_HISTORY;
	if (ChatDlgReplyCommand(sgszChatText, "/r") == FALSE && ChatDlgReplyCommand(sgszChatText, "/reply") == FALSE && ChatDlgNotifyCommand(sgszChatText, "/d2notify") == FALSE)
	{
		if (!gptComInt->pfnIsConnected())
			ChatDlgMessageBox(StrGetStringByIndex(5351), ChatDlgOnLeave);
		else
			gptComInt->pfnSend0E(sgszChatText);
	}
}

static BOOL __fastcall ChatDlgSendChatText(void)
{
	int nVisible;
	int nLines;

	if (sgszChatText[0] == '/')
		ChatDlgSendCommand();
	else
	{
		if (!gptComInt->pfnIsConnected())
		{
			ChatDlgMessageBox(StrGetStringByIndex(5351), ChatDlgOnLeave);
			return TRUE;
		}
		gptComInt->pfnSend0E(sgszChatText);
		ComCallbackEchoLine(sgszChatText);
	}
	D2WinEditBoxSetStringUnicode(ghChatEdit, 0);
	nVisible = D2WinTextBoxGetVisibleLines(sghChatBox);
	nLines = D2WinTextBoxGetNumLines(sghChatBox);
	if (nLines > nVisible)
		D2WinTextBoxSetTop(sghChatBox, nLines - nVisible);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnConfirmOk(_PARAMS *ptMsg)
{
	ChatDlgSendChatText();
	ChatDlgDestroyPanelChildren();
	return TRUE;
}

static BOOL __stdcall ChatDlgOnConfirmCancel(_PARAMS *ptMsg)
{
	D2WinEditBoxSetStringUnicode(ghChatEdit, 0);
	ChatDlgDestroyPanelChildren();
	return TRUE;
}

BOOL __fastcall ChatDlgSendText(char *pszText, BOOL fWhisper)
{
	if (fWhisper && *pszText != '/' && gptSelectedUnit)
		sprintf(sgszChatText, "/whisper *%s %s", ChatDlgGetAccountName(gptSelectedUnit->szName), pszText);
	else
		strcpy(sgszChatText, pszText);
	return ChatDlgSendChatText();
}

static D2WINCONTROL *__fastcall ChatDlgCreatePanelChild(int nControl)
{
	D2WINCONTROL *ptChild;

#line 4230
	D2ASSERT(sgnNumSubChildren < MAX_CHILDREN);
	ptChild = (D2WINCONTROL *)D2WinCreateChild(&gatControls[nControl]);
	sgaptSubChildren[sgnNumSubChildren] = ptChild;
	sgnNumSubChildren = sgnNumSubChildren + 1;
	return ptChild;
}

void __fastcall ChatDlgDestroyPanelChildren(void)
{
	int i;

	for (i = 0; i < sgnNumSubChildren; i++)
		D2WinDestroyChild(&sgaptSubChildren[i]);
	sgnNumSubChildren = 0;
	D2WinSetEscapeButton(gahLobby[10]);
	sgdwBoxTick = 0;
}

void __fastcall ChatDlgMessageBox(const Unicode *pwszText, PFNCHATDONE pfnDone)
{
	D2WINCONTROL *ptChild;

	ChatDlgDestroyPanelChildren();
	ptChild = ChatDlgCreatePanelChild(30);
	D2WinSetInputChild(ptChild, FALSE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = ChatDlgCreatePanelChild(31);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = ChatDlgCreatePanelChild(33);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, pwszText, 0, 0);
	sgpfnDone = pfnDone ? pfnDone : ChatDlgOnBoxDone;
}

void __fastcall ChatDlgMessageBoxCancel(const Unicode *pwszText, PFNCHATDONE pfnDone)
{
	D2WINCONTROL *ptChild;

	ChatDlgDestroyPanelChildren();
	ptChild = ChatDlgCreatePanelChild(30);
	D2WinSetInputChild(ptChild, FALSE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = ChatDlgCreatePanelChild(32);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = ChatDlgCreatePanelChild(33);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, pwszText, 0, 0);
	sgpfnDone = pfnDone;
	if (!pfnDone)
		sgpfnDone = ChatDlgOnBoxDone;
	sgdwBoxTick = GetTickCount();
}

static BOOL __stdcall ChatDlgOnBoxDone(_PARAMS *ptMsg)
{
	ChatDlgDestroyPanelChildren();
	return TRUE;
}

static BOOL __stdcall ChatDlgOnBoxButton(_PARAMS *ptMsg)
{
	if (sgpfnDone)
		sgpfnDone(ptMsg);
	return TRUE;
}

BOOL __fastcall ChatDlgResetLobbyButtons(void)
{
	WORD wFlags;

	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	wFlags = gptParams->wCharFlags;
	if (!(wFlags & 8) || !(wFlags & 4))
	{
		D2WinChildSetEnabled(gahLobby[6], TRUE);
		D2WinChildSetEnabled(gahLobby[8], TRUE);
	}
	D2WinChildSetEnabled(gahLobby[7], TRUE);
	D2WinChildSetEnabled(gahLobby[9], gfOpenBattleNet == FALSE);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnPanelCancel(_PARAMS *ptMsg)
{
	WORD wFlags;

	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	wFlags = gptParams->wCharFlags;
	if (!(wFlags & 8) || !(wFlags & 4))
	{
		D2WinChildSetEnabled(gahLobby[6], TRUE);
		D2WinChildSetEnabled(gahLobby[8], TRUE);
	}
	D2WinChildSetEnabled(gahLobby[7], TRUE);
	D2WinChildSetEnabled(gahLobby[9], gfOpenBattleNet == FALSE);
	ChatDlgClearPanels();
	return TRUE;
}

static BOOL __stdcall ChatDlgOnLadderBack(_PARAMS *ptMsg)
{
	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	ChatDlgClearPanels();
	ChatDlgCreateLadderMenu();
	return TRUE;
}

static BOOL __stdcall ChatDlgOnLadderTimer(_PARAMS *ptMsg)
{
	char szText[256];
	int nTop;
	int nLast;
	int i;
	BOOL fAsk;
	const Unicode *pwszName;

	if (GetTickCount() > sgdwLadderNextTick && sghLadderList)
	{
		nTop = D2WinTextBoxGetTop(sghLadderList);
		nLast = min(nTop + 16, sgnLadderMax);
		fAsk = FALSE;
		for (i = nTop; i < nLast; i++)
		{
			pwszName = D2WinTextBoxGetColumnText(sghLadderList, i, 0);
			Unicode::unicode2Win(szText, pwszName, 256);
			if (!strcmp(szText, LADDER_MARK))
			{
				sgnLadderStart = i / 16 * 16;
				fAsk = TRUE;
				break;
			}
		}
		if ((fAsk || sgfLadderAsk) && sgnLadderAsked != sgnLadderStart)
		{
			sgbLadderShownType = sgbLadderType;
			sgnLadderShownStart = sgnLadderStart;
			ToMCPSendLadder(sgbLadderType, sgnLadderStart);
			sgdwLadderNextTick = GetTickCount() + 1000;
			sgnLadderAsked = sgnLadderShownStart;
		}
	}
	return TRUE;
}

void __fastcall ChatDlgShowAccountLadder(const char *pszAccount, BOOL fHardcore, BOOL fExpansion)
{
	if (sghLadderList)
	{
		SStrCopy(sgszLadderAccount, pszAccount, 2147483647);
		if (fExpansion)
			sgbLadderType = fHardcore ? 19 : 27;
		else
			sgbLadderType = fHardcore ? 0 : 9;
		sgbLadderShownType = sgbLadderType;
		sgnLadderStart = -1;
		sgnLadderShownStart = -1;
		ToMCPSendTextAndDword(pszAccount, fHardcore, fExpansion);
		sgdwLadderNextTick = GetTickCount() + 1000;
	}
}

static void __fastcall ChatDlgSelectLadder(BYTE bType, int nStart)
{
	sgbLadderType = bType;
	sgnLadderStart = nStart;
}

static BOOL __stdcall ChatDlgOnLadderPageUp(_PARAMS *ptMsg)
{
	ChatDlgSelectLadder(sgbLadderShownType, max(sgnLadderStart - sgnLadderPageRows, 0));
	return TRUE;
}

static BOOL __stdcall ChatDlgOnLadderPageDown(_PARAMS *ptMsg)
{
	ChatDlgSelectLadder(sgbLadderShownType, min(sgnLadderStart + sgnLadderPageRows, sgnLadderTotal - sgnLadderPageRows));
	return TRUE;
}

static BOOL __stdcall ChatDlgOnLadderCancel(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	return TRUE;
}

static BOOL __stdcall ChatDlgOnHardcoreLadder(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	ChatDlgCreateHardcoreLadder();
	ChatDlgSelectLadder(0, 0);
	return TRUE;
}

static void __fastcall ChatDlgLadderDone(void)
{
}

static void __fastcall ChatDlgLadderRows(int nStart, int nRows, int nNameSize, BYTE bType, BYTE *pbRows)
{
	D2CHATLADDERROW *ptRow;
	const char *pszTitle;
	int nClass;
	int nNumber;
	DWORD dwPacked;
	int nColor;
	int nLast;
	int i;

	if (!sghLadderList)
		return;
	if (!nRows)
	{
		Unicode awszText[256];
		Unicode awszFormat[256];
		Unicode awszName[256];
		char szName[256];

		GateGetProfileCharName(szName);
		Unicode::win2Unicode(awszFormat, "Player '%s' is not on the ladder.", 256);
		Unicode::win2Unicode(awszName, szName, 256);
		Unicode::sprintf(256, awszText, awszFormat, awszName);
		ChatDlgOkBox(awszText, NULL);
		return;
	}
	if (bType != sgbLadderType)
		return;
	if (sgnLadderStart == -1)
		D2WinTextBoxSetTop(sghLadderList, nStart);
	ptRow = (D2CHATLADDERROW *)pbRows;
	const char *apszClass[7] = { "ama", "sor", "nec", "pal", "bar", "dru", "asn" };
	nLast = nStart + nRows;
	if (nLast > sgnLadderMax)
		nLast = sgnLadderMax;
	for (i = nStart; i < nLast; i++)
	{
		char szNumber[128];
		char szName[128];

		dwPacked = ptRow->dwPacked;
		nNumber = dwPacked;
		nClass = dwPacked & 15;
		nNumber = (nNumber >> 16) & 255;
		if (!strcmp(ptRow->szName, sgszLadderAccount))
			nColor = 0;
		else
			nColor = (dwPacked & 16 | 64) >> 4;
		D2WinTextBoxClearLine(sghLadderList, i);
		D2WinTextBoxSetLineColor(sghLadderList, i, nColor);
		_itoa(i + 1, szNumber, 10);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, szNumber, i, 0);
		szName[0] = 0;
		pszTitle = D2CompGetTitleOf(nClass, (dwPacked >> 8) & 31, dwPacked & 32, dwPacked & 64);
		if (pszTitle)
			strcat(szName, pszTitle);
		strcat(szName, ptRow->szName);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, szName, i, 1);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, apszClass[nClass], i, 2);
		_itoa(nNumber, szNumber, 10);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, szNumber, i, 3);
		Unicode awszNumber[128];

		StrFormatUInt64Suffix(awszNumber, ptRow->qwExperience, 127);
		D2WinTextBoxAddColumnTextUnicode(sghLadderList, awszNumber, i, 4);
		ptRow = (D2CHATLADDERROW *)((BYTE *)ptRow + nNameSize + 12);
	}
}

static void __fastcall ChatDlgCreateLadderTabs(void)
{
	D2WINCONTROL *ptChild;
	Unicode awszAmazon[16];
	Unicode awszSorceress[16];
	Unicode awszNecromancer[16];
	Unicode awszPaladin[16];
	Unicode awszBarbarian[16];
	Unicode awszDruid[16];
	Unicode awszAssassin[16];

	Unicode::win2Unicode(awszAmazon, "AMA", 16);
	Unicode::win2Unicode(awszSorceress, "SOR", 16);
	Unicode::win2Unicode(awszNecromancer, "NEC", 16);
	Unicode::win2Unicode(awszPaladin, "PAL", 16);
	Unicode::win2Unicode(awszBarbarian, "BAR", 16);
	Unicode::win2Unicode(awszDruid, "DRU", 16);
	Unicode::win2Unicode(awszAssassin, "ASN", 16);
	ptChild = ChatDlgCreatePanelChild(107);
	sgahLadderTabs[0] = ptChild;
	D2WinButtonSetPressed(ptChild, TRUE);
	ptChild = ChatDlgCreatePanelChild(115);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5326));
	ptChild = ChatDlgCreatePanelChild(108);
	sgahLadderTabs[1] = ptChild;
	D2WinButtonSetPressed(ptChild, FALSE);
	ptChild = ChatDlgCreatePanelChild(116);
	D2WinTextBoxAddLineUnicode(ptChild, awszAmazon);
	ptChild = ChatDlgCreatePanelChild(109);
	sgahLadderTabs[2] = ptChild;
	D2WinButtonSetPressed(ptChild, FALSE);
	ptChild = ChatDlgCreatePanelChild(117);
	D2WinTextBoxAddLineUnicode(ptChild, awszSorceress);
	ptChild = ChatDlgCreatePanelChild(110);
	sgahLadderTabs[3] = ptChild;
	D2WinButtonSetPressed(ptChild, FALSE);
	ptChild = ChatDlgCreatePanelChild(118);
	D2WinTextBoxAddLineUnicode(ptChild, awszNecromancer);
	ptChild = ChatDlgCreatePanelChild(111);
	sgahLadderTabs[4] = ptChild;
	D2WinButtonSetPressed(ptChild, FALSE);
	ptChild = ChatDlgCreatePanelChild(119);
	D2WinTextBoxAddLineUnicode(ptChild, awszPaladin);
	ptChild = ChatDlgCreatePanelChild(112);
	sgahLadderTabs[5] = ptChild;
	D2WinButtonSetPressed(ptChild, FALSE);
	ptChild = ChatDlgCreatePanelChild(120);
	D2WinTextBoxAddLineUnicode(ptChild, awszBarbarian);
	if (sgfLadderExpansion)
	{
		ptChild = ChatDlgCreatePanelChild(113);
		sgahLadderTabs[6] = ptChild;
		D2WinButtonSetPressed(ptChild, FALSE);
		ptChild = ChatDlgCreatePanelChild(121);
		D2WinTextBoxAddLineUnicode(ptChild, awszDruid);
		ptChild = ChatDlgCreatePanelChild(114);
		sgahLadderTabs[7] = ptChild;
		D2WinButtonSetPressed(ptChild, FALSE);
		ptChild = ChatDlgCreatePanelChild(122);
		D2WinTextBoxAddLineUnicode(ptChild, awszAssassin);
	}
}

static void __fastcall ChatDlgCreateLadderPanel(void)
{
	D2WINCONTROL *ptChild;

	ChatDlgCreateLadderTabs();
	ptChild = ChatDlgCreatePanelChild(106);
	D2WinSetEscapeButton(ptChild);
	ptChild = ChatDlgCreatePanelChild(100);
	if (StrGetUseLanguage() == 3)
		D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(10890));
	else
		D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5320));
	ptChild = ChatDlgCreatePanelChild(101);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5321));
	ptChild = ChatDlgCreatePanelChild(102);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5322));
	ptChild = ChatDlgCreatePanelChild(104);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5324));
	ptChild = ChatDlgCreatePanelChild(103);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(4057));
	sghLadderList = ChatDlgCreatePanelChild(105);
	D2WinTextBoxScrollbarSetPageStep(sghLadderList, 16);
	D2WinTextBoxSetNumColumns(sghLadderList, 5);
	D2WinTextBoxSetLineSpacing(sghLadderList, 0, -6);
	D2WinTextBoxSetColumnX(sghLadderList, 0, 0);
	D2WinTextBoxSetColumnAlign(sghLadderList, 0, 16);
	D2WinTextBoxSetColumnX(sghLadderList, 1, 35);
	D2WinTextBoxSetColumnX(sghLadderList, 2, 165);
	D2WinTextBoxSetColumnX(sghLadderList, 3, 195);
	D2WinTextBoxSetColumnAlign(sghLadderList, 3, 16);
	D2WinTextBoxSetColumnX(sghLadderList, 4, 220);
	D2WinTextBoxSetColumnAlign(sghLadderList, 4, 16);
	ChatDlgResetLadderList();
	ptChild = ChatDlgCreatePanelChild(125);
	D2WinTimerDisableKey(ptChild);
	D2WinTimerSetPeriodic(ptChild);
	sgszLadderAccount[0] = 0;
}

void __fastcall ChatDlgCreateStandardLadder(void)
{
	D2WINCONTROL *ptChild;

	sgfLadderExpansion = FALSE;
	sgahLadderTabs[0] = NULL;
	sgahLadderTabs[1] = NULL;
	sgahLadderTabs[2] = NULL;
	sgahLadderTabs[3] = NULL;
	sgahLadderTabs[4] = NULL;
	sgahLadderTabs[5] = NULL;
	sgahLadderTabs[6] = NULL;
	sgahLadderTabs[7] = NULL;
	sghLadderList = NULL;
	sgnLadderMax = 1000;
	if (gptParams->szRealm[0] && !D2MCPIsConnected())
	{
		ChatDlgOkBox(StrGetStringByIndex(5139), NULL);
		return;
	}
	ChatDlgCreatePanelChild(98);
	ptChild = ChatDlgCreatePanelChild(99);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5317));
	ChatDlgCreateLadderPanel();
	sgnLadderAsked = -2;
	sgbLadderShownType = 35;
	sgnLadderPageRows = 16;
	sgnLadderTotal = 1000;
	D2MCPSetLadderCallback(ChatDlgLadderRows, ChatDlgLadderDone);
}

void __fastcall ChatDlgCreateHardcoreLadder(void)
{
	D2WINCONTROL *ptChild;

	sgfLadderExpansion = FALSE;
	sgahLadderTabs[0] = NULL;
	sgahLadderTabs[1] = NULL;
	sgahLadderTabs[2] = NULL;
	sgahLadderTabs[3] = NULL;
	sgahLadderTabs[4] = NULL;
	sgahLadderTabs[5] = NULL;
	sgahLadderTabs[6] = NULL;
	sgahLadderTabs[7] = NULL;
	sghLadderList = NULL;
	sgnLadderMax = 1000;
	if (gptParams->szRealm[0] && !D2MCPIsConnected())
	{
		ChatDlgOkBox(StrGetStringByIndex(5139), NULL);
		return;
	}
	ChatDlgCreatePanelChild(98);
	ptChild = ChatDlgCreatePanelChild(99);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(5318));
	ChatDlgCreateLadderPanel();
	sgnLadderAsked = -2;
	sgbLadderShownType = 35;
	sgnLadderPageRows = 16;
	sgnLadderTotal = 1000;
	D2MCPSetLadderCallback(ChatDlgLadderRows, ChatDlgLadderDone);
}

void __fastcall ChatDlgCreateExpansionLadder(void)
{
	D2WINCONTROL *ptChild;

	sgfLadderExpansion = TRUE;
	sgahLadderTabs[0] = NULL;
	sgahLadderTabs[1] = NULL;
	sgahLadderTabs[2] = NULL;
	sgahLadderTabs[3] = NULL;
	sgahLadderTabs[4] = NULL;
	sgahLadderTabs[5] = NULL;
	sgahLadderTabs[6] = NULL;
	sgahLadderTabs[7] = NULL;
	sghLadderList = NULL;
	sgnLadderMax = 1000;
	if (gptParams->szRealm[0] && !D2MCPIsConnected())
	{
		ChatDlgOkBox(StrGetStringByIndex(5139), NULL);
		return;
	}
	ChatDlgCreatePanelChild(98);
	ptChild = ChatDlgCreatePanelChild(99);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(10090));
	ChatDlgCreateLadderPanel();
	sgnLadderAsked = -2;
	sgbLadderShownType = 35;
	sgnLadderPageRows = 16;
	sgnLadderTotal = 1000;
	D2MCPSetLadderCallback(ChatDlgLadderRows, ChatDlgLadderDone);
}

void __fastcall ChatDlgCreateExpansionHardcoreLadder(void)
{
	D2WINCONTROL *ptChild;

	sgfLadderExpansion = TRUE;
	sgahLadderTabs[0] = NULL;
	sgahLadderTabs[1] = NULL;
	sgahLadderTabs[2] = NULL;
	sgahLadderTabs[3] = NULL;
	sgahLadderTabs[4] = NULL;
	sgahLadderTabs[5] = NULL;
	sgahLadderTabs[6] = NULL;
	sgahLadderTabs[7] = NULL;
	sghLadderList = NULL;
	sgnLadderMax = 1000;
	if (gptParams->szRealm[0] && !D2MCPIsConnected())
	{
		ChatDlgOkBox(StrGetStringByIndex(5139), NULL);
		return;
	}
	ChatDlgCreatePanelChild(98);
	ptChild = ChatDlgCreatePanelChild(99);
	D2WinTextBoxAddLineUnicode(ptChild, StrGetStringByIndex(10091));
	ChatDlgCreateLadderPanel();
	sgnLadderAsked = -2;
	sgbLadderShownType = 35;
	sgnLadderPageRows = 16;
	sgnLadderTotal = 1000;
	D2MCPSetLadderCallback(ChatDlgLadderRows, ChatDlgLadderDone);
}

static BOOL __stdcall ChatDlgOnStandardLadder(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	ChatDlgCreateStandardLadder();
	ChatDlgSelectLadder(9, 0);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnExpansionLadder(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	ChatDlgCreateExpansionLadder();
	ChatDlgSelectLadder(27, 0);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnExpansionHardcoreLadder(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	ChatDlgCreateExpansionHardcoreLadder();
	ChatDlgSelectLadder(19, 0);
	return TRUE;
}

static void __fastcall ChatDlgResetLadderList(void)
{
	char szMark[2];

	D2WinClearTextBox(sghLadderList);
	Unicode awszMark[2];
	sprintf(szMark, LADDER_MARK);
	Unicode::win2Unicode(awszMark, szMark, 2);
	D2WinTextBoxAddLines(sghLadderList, awszMark, sgnLadderMax, 4, 0);
	D2WinTextBoxSetTop(sghLadderList, 0);
	sgnLadderAsked = -2;
}

static void __fastcall ChatDlgReleaseLadderTabs(void)
{
	D2WinButtonSetPressed(sgahLadderTabs[0], FALSE);
	D2WinButtonSetPressed(sgahLadderTabs[1], FALSE);
	D2WinButtonSetPressed(sgahLadderTabs[2], FALSE);
	D2WinButtonSetPressed(sgahLadderTabs[3], FALSE);
	D2WinButtonSetPressed(sgahLadderTabs[4], FALSE);
	D2WinButtonSetPressed(sgahLadderTabs[5], FALSE);
	if (sgfLadderExpansion)
	{
		D2WinButtonSetPressed(sgahLadderTabs[6], FALSE);
		D2WinButtonSetPressed(sgahLadderTabs[7], FALSE);
	}
}

static int __fastcall ChatDlgLadderFirstType(int nType)
{
	if (nType >= 9 && nType <= 16)
		return 9;
	if (nType >= 0 && nType <= 7)
		return 0;
	if (nType >= 19 && nType <= 26)
		return 19;
	if (nType >= 27 && nType <= 34)
		return 27;
#line 5626
	D2ASSERT(0);
	return 0;
}

static BOOL __stdcall ChatDlgOnOverallTab(_PARAMS *ptMsg)
{
	ChatDlgReleaseLadderTabs();
	D2WinButtonSetPressed(sgahLadderTabs[0], TRUE);
	if (sgbLadderType != 9 && sgbLadderType != 0)
	{
		sgnLadderMax = 1000;
		ChatDlgResetLadderList();
		sgfLadderAsk = TRUE;
		sgbLadderType = ChatDlgLadderFirstType(sgbLadderType);
		sgnLadderStart = 0;
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnAmazonTab(_PARAMS *ptMsg)
{
	ChatDlgReleaseLadderTabs();
	D2WinButtonSetPressed(sgahLadderTabs[1], TRUE);
	if (sgbLadderType != 10 && sgbLadderType != 1)
	{
		sgnLadderMax = 200;
		ChatDlgResetLadderList();
		sgfLadderAsk = TRUE;
		sgbLadderType = ChatDlgLadderFirstType(sgbLadderType) + 1;
		sgnLadderStart = 0;
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnSorceressTab(_PARAMS *ptMsg)
{
	ChatDlgReleaseLadderTabs();
	D2WinButtonSetPressed(sgahLadderTabs[2], TRUE);
	if (sgbLadderType != 11 && sgbLadderType != 2)
	{
		sgnLadderMax = 200;
		ChatDlgResetLadderList();
		sgfLadderAsk = TRUE;
		sgbLadderType = ChatDlgLadderFirstType(sgbLadderType) + 2;
		sgnLadderStart = 0;
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnNecromancerTab(_PARAMS *ptMsg)
{
	ChatDlgReleaseLadderTabs();
	D2WinButtonSetPressed(sgahLadderTabs[3], TRUE);
	if (sgbLadderType != 12 && sgbLadderType != 3)
	{
		sgnLadderMax = 200;
		ChatDlgResetLadderList();
		sgfLadderAsk = TRUE;
		sgbLadderType = ChatDlgLadderFirstType(sgbLadderType) + 3;
		sgnLadderStart = 0;
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnPaladinTab(_PARAMS *ptMsg)
{
	ChatDlgReleaseLadderTabs();
	D2WinButtonSetPressed(sgahLadderTabs[4], TRUE);
	if (sgbLadderType != 13 && sgbLadderType != 4)
	{
		sgnLadderMax = 200;
		ChatDlgResetLadderList();
		sgfLadderAsk = TRUE;
		sgbLadderType = ChatDlgLadderFirstType(sgbLadderType) + 4;
		sgnLadderStart = 0;
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnBarbarianTab(_PARAMS *ptMsg)
{
	ChatDlgReleaseLadderTabs();
	D2WinButtonSetPressed(sgahLadderTabs[5], TRUE);
	if (sgbLadderType != 14 && sgbLadderType != 5)
	{
		sgnLadderMax = 200;
		ChatDlgResetLadderList();
		sgfLadderAsk = TRUE;
		sgbLadderType = ChatDlgLadderFirstType(sgbLadderType) + 5;
		sgnLadderStart = 0;
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnDruidTab(_PARAMS *ptMsg)
{
	ChatDlgReleaseLadderTabs();
	D2WinButtonSetPressed(sgahLadderTabs[6], TRUE);
	if (sgbLadderType != 15 && sgbLadderType != 6)
	{
		sgnLadderMax = 200;
		ChatDlgResetLadderList();
		sgfLadderAsk = TRUE;
		sgbLadderType = ChatDlgLadderFirstType(sgbLadderType) + 6;
		sgnLadderStart = 0;
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnAssassinTab(_PARAMS *ptMsg)
{
	ChatDlgReleaseLadderTabs();
	D2WinButtonSetPressed(sgahLadderTabs[7], TRUE);
	if (sgbLadderType != 16 && sgbLadderType != 7)
	{
		sgnLadderMax = 200;
		ChatDlgResetLadderList();
		sgfLadderAsk = TRUE;
		sgbLadderType = ChatDlgLadderFirstType(sgbLadderType) + 7;
		sgnLadderStart = 0;
	}
	return TRUE;
}

void __fastcall ChatDlgGreyRadio(void *ptControl)
{
	D2WinChildSetCelFile(ptControl, sghCelRadioGrey);
	D2WinChildSetEnabled(ptControl, FALSE);
}

BOOL __stdcall ChatDlgProfileIdle(DWORD dwPass)
{
	DWORD adwSizes[NUM_PROFILE_KEYS];

	adwSizes[0] = 8;
	adwSizes[1] = 4;
	adwSizes[2] = 40;
	adwSizes[3] = 200;
	if (gptComInt->pfnReadUserData(NUM_PROFILE_KEYS, 1, sgapszProfileValues, adwSizes) || sgfProfileCancel)
		D2WinQuitLoop();
	return TRUE;
}

BOOL __fastcall ChatDlgGetProfile(const char *pszAccount, char *pszSex, char *pszAge, char *pszLocation, char *pszDescription)
{
	sgapszProfileValues[1] = pszAge;
	sgapszProfileValues[0] = pszSex;
	sgapszProfileValues[2] = pszLocation;
	sgapszProfileValues[3] = pszDescription;
	gptComInt->pfnSend26(pszAccount, NUM_PROFILE_KEYS, 1, sgapszProfileKeys);
	sgfProfileCancel = FALSE;
	ChatDlgMessageBoxCancel(StrGetStringByIndex(5243), ChatDlgOnProfileCancel);
	D2WinLoop(ChatDlgProfileIdle);
	ChatDlgDestroyPanelChildren();
	return sgfProfileCancel == FALSE;
}

static BOOL __stdcall ChatDlgOnProfileCancel(_PARAMS *ptMsg)
{
	sgfProfileCancel = TRUE;
	return TRUE;
}

int __fastcall ChatDlgSetProfile(const char *pszAccount, const char *pszSex, const char *pszAge, const char *pszLocation, const char *pszDescription)
{
	const char *apszValues[NUM_PROFILE_KEYS];

	apszValues[0] = pszSex;
	apszValues[1] = pszAge;
	apszValues[2] = pszLocation;
	apszValues[3] = pszDescription;
	return gptComInt->pfnSend27(pszAccount, NUM_PROFILE_KEYS, sgapszProfileKeys, apszValues);
}

static BOOL __stdcall ChatDlgOnGem(_PARAMS *ptMsg)
{

	if (sgdwGemActive)
	{
		D2WinButtonSetFirstCel(sghGem, 0);
		sgdwGemActive = 0;
		ChatDlgAddLine(StrGetStringByIndex(5335), 11);
	}
	else
	{
		D2WinButtonSetFirstCel(sghGem, 2);
		sgdwGemActive = 1;
		if (!(rand() % 1000))
			ChatDlgAddLine(StrGetStringByIndex(5336), 11);
		else if (!(rand() % 1000) && !(rand() % 1000))
		{
			Unicode awszMoo[20];
			Unicode::toUnicode(awszMoo, "Moooooooo!", 12);
			ChatDlgAddLine(awszMoo, 9);
		}
		else
			ChatDlgAddLine(StrGetStringByIndex(5334), 11);
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnPopupClose(_PARAMS *ptMsg)
{
	GateClosePopup();
	return TRUE;
}

static void __fastcall ChatDlgOnNews(DWORD dwKind, DWORD dwLength, BYTE *pbData)
{
	char szNames[512];
	D2CHATNAME *ptName, *ptNew;
	D2CHATNAME *ptPrev;
	D2CHATNAME *ptNext;
	int nLength;

	for (ptName = sgptNames; ptName; ptName = ptName->ptNext)
		if (ptName->dwKind == dwKind)
			break;
	if (!ptName)
	{
#line 6019
		ptNew = (D2CHATNAME *)D2ALLOC2(sizeof(D2CHATNAME));
		ptNew->dwKind = dwKind;  ptNext = sgptNames;
		if (!ptNext || (int)ptNext->dwKind > (int)dwKind)
		{
			ptNew->ptNext = ptNext;
			sgptNames = ptNew;
		}
		else
		{
			ptPrev = ptNext;
			while (1)
			{
				if ((int)ptNext->dwKind >= (int)dwKind) break;
				ptPrev = ptNext;
				ptNext = ptNext->ptNext;
				if (!ptNext) break;
			}
			ptNew->ptNext = ptNext;
			ptPrev->ptNext = ptNew;
		}
		ptName = ptNew;
	}
	strncpy(ptName->szText, (char *)pbData, sizeof(ptName->szText));
	ptName->szText[sizeof(ptName->szText)] = 0;
	Unicode awszNames[512];
	if (sghNamesBox)
	{
		nLength = 0;
		szNames[0] = 0;
		for (ptName = sgptNames; ptName && nLength < 512; ptName = ptName->ptNext)
		{
			strncat(szNames, ptName->szText, 512 - nLength);
			nLength = strlen(szNames);
		}
		if (!szNames[0])
			D2WinChildSetVisible(sghNamesFrame, TRUE);
		else
			D2WinChildSetVisible(sghNamesFrame, FALSE);
		Unicode::win2Unicode(awszNames, szNames, 512);
		D2WinTextBoxAddColorLineUnicode(sghNamesBox, awszNames, 1, 0);
	}
}

BOOL __fastcall ChatDlgCancelQueue(void)
{
	ToMCPSendQueueCancel();
	D2MCPSetQueueReply(FALSE);
	return TRUE;
}
