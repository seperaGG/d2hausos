#define D2_THIS_FILE "C:\\D2\\Source\\D2Multi\\Src\\ChatDlg.cpp"
#include "D2Multi.h"
extern int gnChatDlgUnused01; extern int gnChatDlgUnused02; extern int gnChatDlgUnused03; extern int gnChatDlgUnused04; extern int gnChatDlgUnused05;
extern int gnChatDlgUnused06; extern int gnChatDlgUnused07; extern int gnChatDlgUnused08; extern int gnChatDlgUnused09; extern int gnChatDlgUnused10;
extern int gnChatDlgUnused11; extern int gnChatDlgUnused12; extern int gnChatDlgUnused13; extern int gnChatDlgUnused14; extern int gnChatDlgUnused15;
extern int gnChatDlgUnused16; extern int gnChatDlgUnused17; extern int gnChatDlgUnused18; extern int gnChatDlgUnused19; extern int gnChatDlgUnused20;
extern int gnChatDlgUnused21; extern int gnChatDlgUnused22; extern int gnChatDlgUnused23; extern int gnChatDlgUnused24; extern int gnChatDlgUnused25;
extern int gnChatDlgUnused26; extern int gnChatDlgUnused27; extern int gnChatDlgUnused28; extern int gnChatDlgUnused29; extern int gnChatDlgUnused30;
extern int gnChatDlgUnused31;

struct D2CHATNAME
{
 	char		szText[512];
 	DWORD		dwKind;
 	D2CHATNAME	*ptNext;
};

struct D2CHATLADDERROW
{
 	DWORD		dwExperienceLo;
 	DWORD		dwExperienceHi;
 	union {
				DWORD	dwPacked;
				WORD	wClassTitle;
			};
 	char		szName[1];
};

typedef D2WINCONTROL *CHATSUBCHILDREN[MAX_CHILDREN];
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
D2WINCONTROL *ghUserList = 0;
static D2WINCONTROL *sghGem = 0;
static D2WINCONTROL *sghNamesBox = 0;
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
static HCELFILE sghCelSquelchAura = 0;
static HCELFILE sghCelSelectAura = 0;
static HCELFILE sghCelNumberArrows1 = 0;
static HCELFILE sghCelNumberArrows2 = 0;
static HCELFILE sghCelNumberArrows3 = 0;
static HCELFILE sghCelNumberArrows4 = 0;
static HCELFILE sghCelNumberGreyArrows = 0;
static HCELFILE sghCelCreateJoinBckg = 0;
static HCELFILE sghCelOkayButton = 0;
static D2WINCONTROL *sghSubBckg = 0;
static D2WINCONTROL *sghSubTitle = 0;
static D2WINCONTROL *sghSubEditLabel = 0;
static D2WINCONTROL *sghSubListLabel = 0;
static D2WINCONTROL *sghSubOk = 0;
static D2WINCONTROL *sghSubCancel = 0;
static D2WINCONTROL *sghSubEdit = 0;
static D2WINCONTROL *PLACEHOLDER_UnreferencedData_100282cc = 0;
static D2WINCONTROL *sghSubList = 0;
static D2WINCONTROL *sghLadderList = 0;
static D2WINCONTROL *PLACEHOLDER_UnreferencedData_100282d8 = 0;
static D2WINCONTROL *sghLadderClassRadio = 0;

static D2WINCONTROL *sghLadderAllRadio = 0;
static D2WINCONTROL *sghNamesFrame = 0;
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
static D2WINCONTROL *sghChatBox = 0;
static D2WINCONTROL *sgh10028364 = 0;
D2WINCONTROL *ghChatEdit = 0;
static D2WINCONTROL *sghTitleBox = 0;
static D2WINCONTROL *sghOkBox = 0;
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
static BOOL __stdcall ChatDlgChannelKey(D2WINEDITBOX *ptEdit, int nPos, char *pchKey);
static BOOL __stdcall ChatDlgOnOkDone(DWORD dwArg);
BOOL __stdcall ChatDlgOnReconnectCancel(DWORD dwArg);
static void __fastcall ChatDlgDestroyPanelControls(void);
static D2WINCONTROL * __fastcall ChatDlgCreatePanelChild(int nControl);
static void __fastcall ChatDlgKeepAlive(BOOL fLost);
static __forceinline BOOL __fastcall ChatDlgKeepAliveTick(void);
static BOOL __stdcall ChatDlgChatKey(D2WINEDITBOX *ptEdit, int nPos, char *pchKey);
static BOOL __stdcall ChatDlgChatPost(DWORD dwZero);
static BOOL __stdcall ChatDlgChannelPost(DWORD dwZero);
static BOOL __stdcall ChatDlgOnBoxDone(DWORD dwArg);
static BOOL __stdcall ChatDlgOnBoxButton(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnPanelCancel(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadderBack(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadderTimer(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnConfirmOk(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnConfirmCancel(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadderPageUp(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnLadderPageDown(_PARAMS *ptMsg);
static void __fastcall ChatDlgCreateLadderPageButtons(void);
static BOOL __stdcall ChatDlgOnLadderCancel(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnHardcoreLadderByClass(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnHardcoreLadderOverall(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnStandardLadderByClass(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnStandardLadderOverall(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnGem(_PARAMS *ptMsg);
static BOOL __stdcall ChatDlgOnPopupClose(_PARAMS *ptMsg);
static void __fastcall ChatDlgOnNews(DWORD dwKind, DWORD dwLength, const char *pszText);
void __fastcall ChatDlgCreateHardcoreLadder(void);
void __fastcall ChatDlgCreateStandardLadder(void);
void __fastcall ChatDlgCreateHardcoreClassLadder(void);
void __fastcall ChatDlgCreateStandardClassLadder(void);
static void __fastcall ChatDlgLadderRows(int nStart, int nRows, int nNameSize, BYTE *pbRows);
static void __fastcall ChatDlgLadderClassRows(int nStart, int nRows, int nNameSize, BYTE *pbRows);
static void __fastcall ChatDlgLadderDone(void);
static BOOL __stdcall ChatDlgOnProfileCancel(DWORD dwArg);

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
	{ 6, 27, 470, 80, 20, 0, 5305, &sghCelChatLeft, (DWORD)ComCallbackOnSend, 0, 0, 0 },
	{ 6, 107, 470, 80, 20, 0, 5306, &sghCelChatLeft, (DWORD)ComCallbackOnWhisper, 0, 0, 0 },
	{ 6, 187, 470, 80, 20, 0, 5308, &sghCelChatLeft, (DWORD)ComCallbackOnPopup, 0, 0, 0 },
	{ 6, 27, 490, 72, 20, 0, 5307, &sghCelChatLeft1, (DWORD)ComCallbackOnSquelch, 0, 0, 0 },
	{ 6, 99, 490, 96, 20, 0, 5310, &sghCelChatLeft2, (DWORD)ComCallbackOnUnsquelch, 0, 0, 0 },
	{ 6, 195, 490, 72, 20, 0, 5309, &sghCelChatLeft1, (DWORD)ComCallbackOnEmote, 0, 0, 0 },
	{ 6, 533, 469, 120, 20, 0, 5312, &sghCelChatRightTop, (DWORD)GateOnCreateButton, 0, 0, 1 },
	{ 6, 535, 490, 80, 20, 0, 5314, &sghCelChatRight, (DWORD)ChatDlgOnChannels, 0, 0, 1 },
	{ 6, 652, 469, 120, 20, 0, 5313, &sghCelChatRightTop, (DWORD)GateOnJoinButton, 0, 0, 1 },
	{ 6, 614, 490, 80, 20, 0, 5315, &sghCelChatRight, (DWORD)ChatDlgOnLadder, 0, 0, 1 },
	{ 6, 693, 490, 80, 20, 0, 5316, &sghCelChatRight, (DWORD)ChatDlgOnQuit, 0, 0, 0 },
	{ 6, 725, 583, 25, 30, 0, 0, &sghCelChatArrows, (DWORD)ChatDlgOnUsersPageUp, 0, 0, 0 },
	{ 6, 751, 583, 25, 30, 0, 0, &sghCelChatArrows, (DWORD)ChatDlgOnUsersPageDown, 2, 0, 0 },
	{ 6, 725, 528, 25, 30, 0, 0, &sghCelChatArrows, (DWORD)ChatDlgOnUsersLineUp, 4, 0, 0 },
	{ 6, 751, 528, 25, 30, 0, 0, &sghCelChatArrows, (DWORD)ChatDlgOnUsersLineDown, 6, 0, 0 },
	{ 2, 145, 69, 510, 60, 0, 0, NULL, 0, 0, 0, 0 },
	{ 9, 145, 69, 510, 60, 0, 0, NULL, (DWORD)ChatDlgOnAd, 0, 0, 0 },
	{ 12, 40, 591, 720, 75, 0, 0, NULL, 0, 0, 0, 0 },
	{ 4, 28, 410, 354, 298, 0, 0, &sghCelScrollbar,
		0, (DWORD)&sgatBars[0], (DWORD)&sgatFontDesc[0], 4 },
	{ 1, 28, 450, 335, 32, 0, 0, NULL, 0, (DWORD)ChatDlgChatEnter, (DWORD)&sgatFontDesc[0], 22 },
	{ 4, 28, 138, 354, 60, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 2 },
	{ 3, 84, 52, 147, 68, 0, 0, NULL, 0, (DWORD)&sgatAnimStates[0], 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelBlankBckg2, 0, 0, 0, 0 },
	{ 4, 447, 398, 290, 269, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 2 },
	{ 3, 726, 52, 147, 68, 0, 0, NULL, 0, (DWORD)&sgatAnimStates[0], 0, 0 },
	{ 6, 398, 474, 12, 13, 0, 0, &sghCelGemButton, (DWORD)ChatDlgOnGem, 0, 0, 4 },
	{ 4, 438, 300, 326, 150, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 7, 438, 240, 326, 50, 0, 0, NULL, 0, (DWORD)&sgtListEntry10028338, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 438, 200, 326, 50, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 7, 438, 240, 326, 50, 0, 0, NULL, 0, (DWORD)&sgtListEntry10028348, (DWORD)&sgatFontDesc[2], 2 },
	{ 2, 268, 350, 264, 176, 0, 0, &sghCelPopUpOk, 0, 0, 0, 0 },
	{ 6, 351, 337, 96, 32, VK_RETURN, 5102, &sghCelCancel, (DWORD)ChatDlgOnBoxButton, 0, 0, 2 },
	{ 6, 351, 337, 96, 32, VK_RETURN, 5103, &sghCelCancel, (DWORD)ChatDlgOnBoxButton, 0, 0, 2 },
	{ 4, 268, 320, 264, 120, 10, 8, NULL, 0, 0, (DWORD)&sgatFontDesc[4], 2 },
	{ 2, 158, 460, 485, 290, 0, 0, &sghCelPopUpLargest2, 0, 0, 0, 0 },
	{ 6, 205, 440, 128, 35, VK_RETURN, 5103, &sghCelMediumButtonBlank2, (DWORD)ChatDlgOnConfirmCancel, 0, 0, 0 },
	{ 6, 465, 440, 128, 35, 0, 5102, &sghCelMediumButtonBlank2, (DWORD)ChatDlgOnConfirmOk, 0, 0, 0 },
	{ 4, 158, 240, 485, 40, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 172, 420, 457, 180, 10, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[4], 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelJoinBckg, 0, 0, 0, 0 },
	{ 4, 496, 106, 200, 22, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 428, 121, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 602, 121, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 431, 212, 200, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 1, 432, 148, 155, 20, 0, 0, NULL, 0, (DWORD)GateOnJoin, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 606, 148, 155, 20, 0, 0, NULL, 0, (DWORD)GateOnJoin, (DWORD)&sgatFontDesc[0], 1 },
	{ 4, 432, 393, 160, 173, 0, 0, &sghCelJoinScrollbars,
		(DWORD)GateOnListClick, (DWORD)&sgatBars[1], (DWORD)&sgatFontDesc[0], 5 },
	{ 6, 594, 433, 172, 32, VK_RETURN, 5151, &sghCelGameButton, (DWORD)GateOnJoin, 0, 0, 0 },
	{ 6, 471, 185, 15, 16, 0, 0, &sghCelJoinClickBox, (DWORD)GateOnColumn, 0, 0, 2 },
	{ 6, 554, 185, 15, 16, 0, 0, &sghCelJoinClickBox, (DWORD)GateOnColumn, 0, 0, 2 },
	{ 6, 622, 185, 15, 16, 0, 0, &sghCelJoinClickBox, (DWORD)GateOnColumn, 0, 0, 2 },
	{ 6, 713, 185, 15, 16, 0, 0, &sghCelJoinClickBox, (DWORD)GateOnColumn, 0, 0, 2 },
	{ 4, 609, 393, 143, 194, 0, 0, &sghCelJoinScrollbars, 0, (DWORD)&sgatBars[2],
		(DWORD)&sgtFont10028358, 6 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelCreateJoinBckg, 0, 0, 0, 0 },
	{ 4, 496, 114, 200, 22, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 427, 135, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 427, 187, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 1, 432, 162, 155, 20, 0, 0, NULL, 0, (DWORD)ChatDlgOnChannelOk, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 606, 162, 158, 20, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 432, 397, 321, 200, 0, 0, &sghCelJoinScrollbars,
		(DWORD)ChatDlgOnChannelList, (DWORD)&sgatBars[3], (DWORD)&sgatFontDesc[0], 5 },
	{ 6, 671, 433, 96, 32, VK_RETURN, 5102, &sghCelCancelBlank, (DWORD)ChatDlgOnChannelOk, 0, 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelCreateGameBckg, 0, 0, 0, 0 },
	{ 4, 496, 111, 200, 22, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 427, 134, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 427, 188, 300, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 427, 243, 300, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 632, 306, 300, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 16 },
	{ 4, 632, 342, 300, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 16 },
	{ 4, 705, 342, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 1, 432, 162, 158, 20, 0, 0, NULL, 0, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 432, 217, 158, 20, 0, 0, NULL, 0, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 1 },
	{ 1, 432, 268, 333, 20, 0, 0, NULL, 0, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 657, 308, 27, 20, 0, 0, NULL, 0, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 657, 342, 27, 20, 0, 0, NULL, 0, (DWORD)GateOnCreate, (DWORD)&sgatFontDesc[0], 0 },
	{ 6, 594, 433, 172, 32, VK_RETURN, 5150, &sghCelGameButton, (DWORD)GateOnCreate, 0, 0, 0 },
	{ 6, 431, 341, 15, 16, 0, 0, &sghCelJoinClickBox, (DWORD)GateOnLevelCheck, 0, 0, 2 },
	{ 2, 647, 346, 33, 26, 0, 0, &sghCelGreyLevelBox, 0, 0, 0, 0 },
	{ 6, 430, 381, 16, 16, 0, 0, &sghCelRadio, (DWORD)GateOnNormal, 0, 0, 2 },
	{ 6, 555, 381, 16, 16, 0, 0, &sghCelRadio, (DWORD)GateOnNightmare, 0, 0, 2 },
	{ 6, 698, 381, 16, 16, 0, 0, &sghCelRadio, (DWORD)GateOnHell, 0, 0, 2 },
	{ 4, 459, 380, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 579, 380, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 723, 380, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 681, 296, 15, 12, 0, 0, &sghCelNumberArrows3, (DWORD)GateOnPlayersUp, 0, 0, 0 },
	{ 6, 681, 310, 15, 12, 0, 0, &sghCelNumberArrows4, (DWORD)GateOnPlayersDown, 0, 0, 0 },
	{ 6, 681, 332, 15, 12, 0, 0, &sghCelNumberArrows1, (DWORD)GateOnLevelUp, 0, 0, 0 },
	{ 6, 681, 346, 15, 12, 0, 0, &sghCelNumberArrows2, (DWORD)GateOnLevelDown, 0, 0, 0 },
	{ 6, 681, 346, 15, 26, 0, 0, &sghCelNumberGreyArrows, 0, 0, 0, 0 },
	{ 2, 647, 311, 33, 26, 0, 0, &sghCelGreyLevelBox, 0, 0, 0, 0 },
	{ 6, 681, 311, 15, 26, 0, 0, &sghCelNumberGreyArrows, 0, 0, 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelLadderChoice, 0, 0, 0, 0 },
	{ 4, 496, 112, 200, 22, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 6, 463, 238, 272, 35, 0, 5318, &sghCelWideButton, (DWORD)ChatDlgOnHardcoreLadderOverall, 0, 0, 0 },
	{ 6, 463, 238, 272, 35, 0, 1656, &sghCelWideButton, (DWORD)ChatDlgOnLadderCancel, 0, 0, 0 },
	{ 6, 463, 188, 272, 35, 0, 5317, &sghCelWideButton, (DWORD)ChatDlgOnStandardLadderOverall, 0, 0, 0 },
	{ 6, 433, 433, 96, 32, 0, 5103, &sghCelCancelBlank, (DWORD)ChatDlgOnPanelCancel, 0, 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelHardcoreLadder, 0, 0, 0, 0 },
	{ 4, 421, 112, 350, 22, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 436, 137, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 540, 137, 15, 16, 0, 0, &sghCelRadio, (DWORD)ChatDlgOnHardcoreLadderOverall, 0, 0, 2 },
	{ 4, 562, 137, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 668, 137, 15, 16, 0, 0, &sghCelRadio, (DWORD)ChatDlgOnHardcoreLadderByClass, 0, 0, 2 },
	{ 4, 691, 137, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 434, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 468, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 596, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 640, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 703, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 434, 471, 313, 301, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 6, 433, 433, 96, 32, 0, 5103, &sghCelCancelBlank, (DWORD)ChatDlgOnLadderBack, 0, 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelHardcoreLadder, 0, 0, 0, 0 },
	{ 4, 421, 112, 350, 22, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 436, 137, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 540, 137, 15, 16, 0, 0, &sghCelRadio, (DWORD)ChatDlgOnStandardLadderOverall, 0, 0, 2 },
	{ 4, 562, 137, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 668, 137, 15, 16, 0, 0, &sghCelRadio, (DWORD)ChatDlgOnStandardLadderByClass, 0, 0, 2 },
	{ 4, 691, 137, 150, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 434, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 468, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 596, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 640, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 703, 162, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 434, 471, 313, 301, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 6, 433, 433, 96, 32, 0, 5103, &sghCelCancelBlank, (DWORD)ChatDlgOnLadderBack, 0, 0, 0 },
	{ 6, 631, 433, 70, 32, 0, 0, &sghCelYesNoButtonBlank, (DWORD)ChatDlgOnLadderPageUp, 0, 0, 0 },
	{ 6, 701, 433, 70, 32, 0, 0, &sghCelYesNoButtonBlank, (DWORD)ChatDlgOnLadderPageDown, 0, 0, 0 },
	{ 8, 100, 0, 0, 0, 0, 0, NULL, (DWORD)ChatDlgOnLadderTimer, 0, 0, 0 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelEditProfile, 0, 0, 0, 0 },
	{ 4, 432, 147, 155, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 625, 155, 55, 20, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 723, 155, 40, 20, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 432, 207, 259, 20, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 1, 432, 387, 327, 150, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 8 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelPlayerProfile, 0, 0, 0, 0 },
	{ 4, 432, 147, 155, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 625, 147, 55, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 34 },
	{ 4, 723, 147, 40, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 34 },
	{ 4, 432, 199, 259, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 32 },
	{ 4, 432, 387, 327, 150, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 0 },
	{ 4, 425, 129, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 618, 129, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 716, 129, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 425, 180, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 425, 230, 217, 12, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 433, 433, 96, 32, 0, 5103, &sghCelCancelBlank, (DWORD)GateOnPanelCancel, 0, 0, 0 },
	{ 6, 671, 433, 96, 32, 0, 5102, &sghCelCancelBlank, (DWORD)GateOnPanelOk, 0, 0, 0 },
	{ 6, 552, 433, 96, 32, 0, 5315, &sghCelCancelBlank, (DWORD)GateOnPanelLadder, 0, 0, 0 },
	{ 4, 400, 112, 400, 22, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 2, 415, 446, 373, 373, 0, 0, &sghCelHelpBckg, 0, 0, 0, 0 },
	{ 4, 400, 112, 400, 22, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 447, 398, 290, 269, 0, 0, &sghCelJoinScrollbars,
		0, (DWORD)&sgatBars[6], (DWORD)&sgatFontDesc[0], 4 },
	{ 6, 671, 433, 96, 32, VK_RETURN, 5102, &sghCelCancelBlank, (DWORD)ChatDlgOnPopupClose, 0, 0, 0 },
	{ 4, 496, 121, 200, 22, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	{ 4, 427, 234, 300, 100, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 4, 427, 243, 300, 70, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	{ 6, 433, 433, 96, 32, VK_RETURN, 5103, &sghCelCancelBlank, (DWORD)GateOnQueueCancel, 0, 0, 0 },
	{ 8, 2, 0, 0, 0, 0, 0, NULL, (DWORD)GateOnQueueTimer, 0, 0, 0 },
};
static int sgnLastChannelLine = -2;
static int PLACEHOLDER_UnreferencedData_1002460c = -1;

#define CHAT_DATA			"DATA\\GLOBAL"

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
	sprintf(szPath, "%s\\UI\\BIGMENU\\LadderChoice", CHAT_DATA);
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
	const WORD *pwszText;
	D2WINCONTROL *ptChild;

	pwszText = (const WORD *)StrGetStringByIndex(5243);
	ChatDlgDestroyPanelChildren();
	ptChild = ChatDlgCreatePanelChild(30);
	D2WinSetInputChild(ptChild);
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

BOOL __stdcall ChatDlgCallStored(DWORD dwArg)
{
	do
		gwNextToken++;
	while (!gwNextToken);
	sgpfnDone(dwArg);
	return TRUE;
}

BOOL __stdcall ChatDlgSetCallback(DWORD dwUnused, PFNCHATDONE lpCallback)
{
#line 1171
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
			ChatDlgMessageBox((const WORD *)StrGetStringByIndex(5340), NULL);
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
	const WORD *pwszName;
	BOOL fEnabled;

	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	ChatDlgClearPanels();
	sghSubBckg = D2WinCreateChild(&gatControls[53]);
	sghSubTitle = D2WinCreateChild(&gatControls[54]);
	D2WinTextBoxAddLineUnicode(sghSubTitle, (const WORD *)StrGetStringByIndex(5261));
	sghSubEditLabel = D2WinCreateChild(&gatControls[55]);
	D2WinTextBoxAddLineUnicode(sghSubEditLabel, (const WORD *)StrGetStringByIndex(5262));
	sghSubListLabel = D2WinCreateChild(&gatControls[56]);
	D2WinTextBoxAddLineUnicode(sghSubListLabel, (const WORD *)StrGetStringByIndex(5263));
	sghSubOk = D2WinCreateChild(&gatControls[60]);
	sghSubCancel = D2WinCreateChild(&gatControls[95]);
	D2WinSetEscapeButton(sghSubCancel);
	sghSubEdit = D2WinCreateChild(&gatControls[57]);
	D2WinEditBoxSetMaxLength(sghSubEdit, 32);
	D2WinEditBoxSetKeyProc(sghSubEdit, ChatDlgChannelKey);
	D2WinEditBoxSetKeyPostProc(sghSubEdit, ChatDlgChannelPost);
	sghSubList = D2WinCreateChild(&gatControls[59]);
	pszChannel = (const char *)gptComInt->pfnRequest0B();
	D2WinTextBoxAddLineUTF(sghSubList, gptParams->abFirstChannel);
	if (gptParams->abChannel[0] && strcmp((const char *)gptParams->abFirstChannel, (const char *)gptParams->abChannel))
		D2WinTextBoxAddLineUTF(sghSubList, gptParams->abChannel);
	while (*pszChannel)
	{
		if (!gptParams->abChannel[0] || strcmp(pszChannel, (const char *)gptParams->abChannel))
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

static BOOL __stdcall ChatDlgOnLadder(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;

	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	ChatDlgClearPanels();
	ChatDlgCreatePanelChild(90);
	ptChild = ChatDlgCreatePanelChild(91);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5317));
	ChatDlgCreatePanelChild(92);
	ChatDlgCreatePanelChild(94);
	ptChild = ChatDlgCreatePanelChild(95);
	D2WinSetEscapeButton(ptChild);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnChannelOk(_PARAMS *ptMsg)
{
	char szChannel[256];
	const WORD *pwszChannel;

	if (!D2WinChildGetEnabled(sghSubOk))
		return FALSE;
	pwszChannel = D2WinEditBoxGetString(sghSubEdit);
	if (pwszChannel)
	{
		Unicode::unicode2Win(szChannel, pwszChannel, 256);
		gptComInt->pfnSend0C(szChannel, FALSE);
		ChatDlgClosePanels();
	}
	return TRUE;
}

extern BOOL __fastcall ChatDlgChannelDoubleClick(int nLine);
__inline BOOL __fastcall ChatDlgChannelDoubleClick(int nLine)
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
	const WORD *pwszText;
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
		gptComInt->pfnSend0C(szChannel, FALSE);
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

static BOOL __stdcall ChatDlgChatKey(D2WINEDITBOX *ptEdit, int nPos, char *pchKey)
{
	struct
	{
		char szText[256];
		char szChar[256];
		char szBefore[256];
		char szAfter[256];
	} t;
	const WORD *pwszText;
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

static BOOL __stdcall ChatDlgChannelKey(D2WINEDITBOX *ptEdit, int nPos, char *pchKey)
{
	D2WinTextBoxSetSelectedNum(sghSubList, -1);
	return TRUE;
}

BOOL __fastcall ChatDlgOkBox(const WORD *pwszText, PFNCHATDONE pfnDone)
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

BOOL __stdcall ChatDlgIdle(int nPass)
{

	RECT tRect;
	BOOL fPolled;
	BOOL fTimer;
	D2MCPGAMEINFO *ptInfo;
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
				ChatDlgOkBox((const WORD *)StrGetStringByIndex(5141), NULL);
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
			if (!D2MCPIsConnected())
				break;
			dwToken = D2MCPGetReplyToken();
			if (!dwToken || dwToken != gwRequestToken)
				break;
			switch (D2MCPGetStatus())
			{
			case 0:
				gnRequest = REQUEST_JOIN;
				do
					gwNextToken++;
				while (!gwNextToken);
				ToMCPSendJoinGame(gptParams->szGameName, &gptParams->bGamePassword, gwNextToken);
				gwRequestToken = gwNextToken;
				gptComInt->pfnSend1C(gptParams->szGameName, (const char *)&gptParams->bGamePassword, &gchBlank);
				break;
			case 30:
				gnRequest = REQUEST_NONE;
				ChatDlgOkBox((const WORD *)StrGetStringByIndex(5137), ChatDlgOnOkDone);
				break;
			case 31:
				gnRequest = REQUEST_NONE;
				ChatDlgOkBox((const WORD *)StrGetStringByIndex(5138), ChatDlgOnOkDone);
				break;
			case 32:
				gnRequest = REQUEST_NONE;
				ChatDlgOkBox((const WORD *)StrGetStringByIndex(5139), ChatDlgOnOkDone);
				break;
			default:
				gnRequest = REQUEST_NONE;
				ChatDlgOkBox((const WORD *)StrGetStringByIndex(5140), ChatDlgOnOkDone);
				break;
			}
			break;
		case REQUEST_JOIN:
			if (!D2MCPIsConnected())
				break;
			dwToken = D2MCPGetReplyToken();
			if (!dwToken || dwToken != gwRequestToken)
				break;
			{
				Unicode awszUnused2[512];

				switch (D2MCPGetStatus())
				{
				case 0:
					gptParams->dwGameType = 3;
					gptParams->wJoinId = (WORD)D2MCPGetGameId();
					*(DWORD *)gptParams->abGameToken = D2MCPGetGameToken();
					strcpy(gptParams->szServerIp, D2MCPGetGameAddress());
					sgnNextMode = MULTIMODE_GAME;
					gptComInt->pfnSend22(gptParams->szGameName, (const char *)&gptParams->bGamePassword);
					D2WinSetCursor(0);
					D2WinQuitLoop();
					return TRUE;
				case 42:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox((const WORD *)StrGetStringByIndex(5159), ChatDlgOnOkDone);
					break;
				case 41:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox((const WORD *)StrGetStringByIndex(5160), ChatDlgOnOkDone);
					break;
				case 43:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox((const WORD *)StrGetStringByIndex(5161), ChatDlgOnOkDone);
					break;
				case 44:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox((const WORD *)StrGetStringByIndex(5162), ChatDlgOnOkDone);
					break;
				case 115:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox((const WORD *)StrGetStringByIndex(5364), ChatDlgOnOkDone);
					break;
				case 116:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox((const WORD *)StrGetStringByIndex(5363), ChatDlgOnOkDone);
					break;
				case 113:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox((const WORD *)StrGetStringByIndex(5158), ChatDlgOnOkDone);
					break;
				default:
					gnRequest = REQUEST_NONE;
					ChatDlgOkBox((const WORD *)StrGetStringByIndex(5141), ChatDlgOnOkDone);
					break;
				}
			}
			break;
		case REQUEST_GAMEINFO:
			if (!D2MCPIsConnected())
				break;
			ptInfo = (D2MCPGAMEINFO *)D2MCPGetGameInfo();
			if (!ptInfo->wToken)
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

static BOOL __stdcall ChatDlgOnOkDone(DWORD dwArg)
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
	D2WinSetKeyFocus(ghChatEdit);
}

static __forceinline BOOL __fastcall ChatDlgKeepAliveTick(void)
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
			ChatDlgMessageBox((const WORD *)StrGetStringByIndex(5351), ChatDlgOnLeave);
			return;
		}
		gnRequest = REQUEST_NONE;
		ChatDlgOkBox((const WORD *)StrGetStringByIndex(10009), ChatDlgOnOkDone);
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

BOOL __stdcall ChatDlgWaitDone(DWORD dwArg)
{
	if (WaitForSingleObject(D2MCPGetThread(), 0) == WAIT_OBJECT_0 || sgfReconnectCancelled)
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall ChatDlgReconnectIdle(DWORD dwArg)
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
	ChatDlgMessageBoxCancel((const WORD *)StrGetStringByIndex(5243), ChatDlgOnReconnectCancel);
	ptReply = gptComInt->pfnRequest35(gptParams->szRealm, "password");
	if (!ptReply || ptReply->dwLength <= 8)
		return FALSE;
	D2MCPConnect(ptReply->abData);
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

BOOL __stdcall ChatDlgOnReconnectCancel(DWORD dwArg)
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
	D2WINCONTROL *ptPicture;
	D2WINCONTROL *ptBanner;
	D2CHATNAME *ptName;
	D2CHATNAME *ptNext;
	DWORD dwStart;
	DWORD dwElapsed;
	int nLength;
	int i;

	dwStart = GetTickCount();
	ErrorManagerLog("[D2MULTI]  Start entering at %d\n", dwStart);
	if (!StrNewTable(D2WinArchiveGetArchive(), NULL))
		return TRUE;
	sgnNextMode = 0;
	gnRequest = REQUEST_NONE;
	gptComInt = (BNCLIENTINTERFACE *)ptParams->dwComInt;
#line 2464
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
		D2WinTextBoxSetLineSpacing(sghChatBox, -3, -3);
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
		((BOOL (__cdecl *)(void))ToMCPSendNewsRequestRaw)();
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
			gptComInt->pfnEnterChat(ptParams->szName, szChat, 37, (const char *)ptParams->abChannel);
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
#line 5540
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

static BOOL __stdcall ChatDlgChatPost(DWORD dwZero)
{
	ComCallbackUpdateButtons();
	return TRUE;
}

BOOL __fastcall ChatDlgCreateGame(D2MCPGAMECREATE *ptGame, const char *pszServerIp)
{
	ChatDlgSetCallback(0, ChatDlgOnOkDone);
	strcpy(gptParams->szGameName, ptGame->szGameName);
	strcpy((char *)&gptParams->bGamePassword, ptGame->szPassword);
	strcpy((char *)&gptParams->field_21b[23], ptGame->szDescription);
	gnRequest = REQUEST_CREATE;
	if (gptParams->szRealm[0])
	{
		if (D2MCPIsConnected())
		{
			gptParams->dwGameType = 2;
			do
				gwNextToken++;
			while (!gwNextToken);
			D2MCPSetQueueReply(FALSE);
			ToMCPSendCreateGame(ptGame, gwNextToken);
			gwRequestToken = gwNextToken;
			return TRUE;
		}
		gnRequest = REQUEST_NONE;
		ChatDlgOkBox((const WORD *)StrGetStringByIndex(10009), ChatDlgOnOkDone);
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
	strcpy((char *)&gptParams->bGamePassword, pszPassword);
	if (gptParams->szRealm[0])
	{
		if (D2MCPIsConnected())
		{
			gptParams->dwGameType = 3;
			do
				gwNextToken++;
			while (!gwNextToken);
			ToMCPSendJoinGame(pszName, pszPassword, gwNextToken);
			gwRequestToken = gwNextToken;
			ChatDlgShowNames(TRUE);
			return TRUE;
		}
		gnRequest = REQUEST_NONE;
		ChatDlgOkBox((const WORD *)StrGetStringByIndex(5139), ChatDlgOnOkDone);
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

BOOL __fastcall ChatDlgAddLine(const WORD *pwszText, DWORD dwColor)
{
	if (sghChatBox)
		D2WinTextBoxAddColorLineUnicode(sghChatBox, pwszText, dwColor, 0);
	return TRUE;
}

BOOL __fastcall ChatDlgAddLineTwin(const WORD *pwszText, DWORD dwColor)
{
	if (sghChatBox)
		D2WinTextBoxAddColorLineUnicode(sghChatBox, pwszText, dwColor, 0);
	return TRUE;
}

BOOL __fastcall ChatDlgSetTitle(const WORD *pwszText)
{
	D2WinClearTextBox(sghTitleBox);
	D2WinTextBoxAddColorLineUnicode(sghTitleBox, pwszText, 3, 0);
	return TRUE;
}

static BOOL __stdcall ChatDlgChannelPost(DWORD dwZero)
{
	char szName[32];
	const WORD *pwszName;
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

BOOL __stdcall ChatDlgOnLeave(DWORD dwArg)
{
	sgnNextMode = MULTIMODE_FRONTEND;
	D2WinQuitLoop();
	return TRUE;
}

static __inline void __fastcall ChatDlgSendChatText(void);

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

BOOL __stdcall ChatDlgChatEnter(const WORD *pwszText)
{
	char szText[256];

	sgnHistoryIndex = -1;
	if (!Unicode::strlen(pwszText))
		return FALSE;
#line 3744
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

static void __fastcall ChatDlgAddHistory(const char *pszText)
{
	memmove(&sgaszHistory[1], &sgaszHistory[0], sizeof(sgaszHistory) - sizeof(sgaszHistory[0]));
	strcpy(sgaszHistory[0], pszText);
}

static BOOL __fastcall ChatDlgNotifyCommand(char *pszText, const char *pszCommand)
{
	unsigned int nLength;

	nLength = strlen(pszCommand);
	if (ChatDlgCommandCompare(pszText, pszCommand) || (pszText[nLength] != ' ' && pszText[nLength]))
		return FALSE;
	if (!ChatDlgCommandCompare(pszText, pszCommand))
	{
		char szNotice[256];

		gfNotify = !gfNotify;
		Unicode awszNotice[256];
		if (gfNotify)
			strcpy(szNotice, "Player entering/leaving notifications are enabled.");
		else
			strcpy(szNotice, "Player entering/leaving notifications are disabled.");
		Unicode::toUnicode(awszNotice, szNotice, 512);
		ChatDlgAddLine((const WORD *)awszNotice, 3);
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
		ChatDlgAddLine((const WORD *)awszLine, 1);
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
		ChatDlgAddLine((const WORD *)awszLine, 1);
		return TRUE;
	}
	if (!gptComInt->pfnIsConnected())
		ChatDlgMessageBox((const WORD *)StrGetStringByIndex(5351), ChatDlgOnLeave);
	else
	{
		char szLine[256];

		sprintf(szLine, "/w *%s %s", gszReplyName, pszMessage);
		gptComInt->pfnSend0E(szLine);
	}
	return TRUE;
}

static void __fastcall ChatDlgSendCommand(void)
{
	int nHistory;

	ChatDlgAddHistory(sgszChatText);
	nHistory = sgnHistory + 1;
	sgnHistory = nHistory;
	if (nHistory >= NUM_HISTORY)
		sgnHistory = NUM_HISTORY;
	if (ChatDlgReplyCommand(sgszChatText, "/r") == FALSE && ChatDlgReplyCommand(sgszChatText, "/reply") == FALSE && ChatDlgNotifyCommand(sgszChatText, "/d2notify") == FALSE)
	{
		if (gptComInt->pfnIsConnected() == FALSE)
			ChatDlgMessageBox((const WORD *)StrGetStringByIndex(5351), ChatDlgOnLeave);
		else
			gptComInt->pfnSend0E(sgszChatText);
	}
}

static __inline void __fastcall ChatDlgSendChatText(void)
{
	int nVisible;
	int nLines;

	if (sgszChatText[0] == '/')
		ChatDlgSendCommand();
	else
	{
		if (!gptComInt->pfnIsConnected())
		{
			ChatDlgMessageBox((const WORD *)StrGetStringByIndex(5351), ChatDlgOnLeave);
			return;
		}
		gptComInt->pfnSend0E(sgszChatText);
		ComCallbackEchoLine(sgszChatText);
	}
	D2WinEditBoxSetStringUnicode(ghChatEdit, 0);
	nVisible = D2WinTextBoxGetVisibleLines(sghChatBox);
	nLines = D2WinTextBoxGetNumLines(sghChatBox);
	if (nLines > nVisible)
		D2WinTextBoxSetTop(sghChatBox, nLines - nVisible);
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
	ChatDlgSendChatText();
	return TRUE;
}

static D2WINCONTROL * __fastcall ChatDlgCreatePanelChild(int nControl)
{
	D2WINCONTROL *ptChild;

#line 4062
	D2ASSERT(sgnNumSubChildren < MAX_CHILDREN);
	ptChild = D2WinCreateChild(&gatControls[nControl]);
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

void __fastcall ChatDlgMessageBox(const WORD *pwszText, PFNCHATDONE pfnDone)
{
	D2WINCONTROL *ptChild;

	ChatDlgDestroyPanelChildren();
	ptChild = ChatDlgCreatePanelChild(30);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = ChatDlgCreatePanelChild(31);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = ChatDlgCreatePanelChild(33);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, pwszText, 0, 0);
	sgpfnDone = pfnDone ? pfnDone : ChatDlgOnBoxDone;
}

void __fastcall ChatDlgMessageBoxCancel(const WORD *pwszText, PFNCHATDONE pfnDone)
{
	D2WINCONTROL *ptChild;

	ChatDlgDestroyPanelChildren();
	ptChild = ChatDlgCreatePanelChild(30);
	D2WinSetInputChild(ptChild);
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

static BOOL __stdcall ChatDlgOnBoxDone(DWORD dwArg)
{
	ChatDlgDestroyPanelChildren();
	return TRUE;
}

static BOOL __stdcall ChatDlgOnBoxButton(_PARAMS *ptMsg)
{
	if (sgpfnDone)
		sgpfnDone((DWORD)ptMsg);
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
	D2WINCONTROL *ptChild;

	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	ChatDlgClearPanels();
	ChatDlgCreatePanelChild(90);
	ptChild = ChatDlgCreatePanelChild(91);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5317));
	ChatDlgCreatePanelChild(92);
	ChatDlgCreatePanelChild(94);
	ptChild = ChatDlgCreatePanelChild(95);
	D2WinSetEscapeButton(ptChild);
	return TRUE;
}

static BOOL __stdcall ChatDlgOnLadderTimer(_PARAMS *ptMsg)
{
	if (GetTickCount() > sgdwLadderNextTick && sghLadderList)
	{
		if (sgbLadderType != sgbLadderShownType || sgnLadderStart != sgnLadderShownStart)
		{
			D2WinClearTextBox(sghLadderList);
			sgbLadderShownType = sgbLadderType;
			sgnLadderShownStart = sgnLadderStart;
			ToMCPSendLadder(sgbLadderType, sgnLadderStart);
			sgdwLadderNextTick = GetTickCount() + 1000;
		}
	}
	return TRUE;
}

void __fastcall ChatDlgShowAccountLadder(const char *pszAccount, BOOL fHardcore)
{
	if (sghLadderList)
	{
		SStrCopy(sgszLadderAccount, pszAccount, 2147483647);
		D2WinClearTextBox(sghLadderList);
		sgnLadderStart = 0;
		sgnLadderShownStart = 0;
		sgbLadderShownType = sgbLadderType = fHardcore ? 0 : 9;
		ToMCPSendTextAndDword(pszAccount, fHardcore);
		sgdwLadderNextTick = GetTickCount() + 1000;
	}
}

static BOOL __stdcall ChatDlgOnLadderPageUp(_PARAMS *ptMsg)
{
	int nStart;

	nStart = sgnLadderStart - sgnLadderPageRows;
	nStart = nStart > 0 ? nStart : 0;
	sgszLadderAccount[0] = 0;
	sgbLadderType = sgbLadderShownType ? sgbLadderShownType : 0;
	sgnLadderStart = nStart;
	return TRUE;
}

static BOOL __stdcall ChatDlgOnLadderPageDown(_PARAMS *ptMsg)
{
	int nStart;
	int nLast;

	nLast = sgnLadderTotal - sgnLadderPageRows;
	nStart = sgnLadderStart + sgnLadderPageRows;
	if (nStart < nLast)
		nLast = nStart;
	sgszLadderAccount[0] = 0;
	sgbLadderType = sgbLadderShownType;
	sgnLadderStart = nLast;
	return TRUE;
}

static BOOL __stdcall ChatDlgOnLadderCancel(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	return TRUE;
}

void __fastcall ChatDlgCreateHardcoreLadder(void)
{
	D2WINCONTROL *ptChild;

	sghLadderAllRadio = NULL;
	sghLadderClassRadio = NULL;
	sghLadderList = NULL;
	if (gptParams->szRealm[0] && !D2MCPIsConnected())
	{
		ChatDlgOkBox((const WORD *)StrGetStringByIndex(5139), NULL);
		return;
	}
	ChatDlgCreatePanelChild(96);
	ptChild = ChatDlgCreatePanelChild(97);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5318));
	ptChild = ChatDlgCreatePanelChild(98);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5325));
	sghLadderAllRadio = ChatDlgCreatePanelChild(99);
	ptChild = ChatDlgCreatePanelChild(100);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5326));
	sghLadderClassRadio = ChatDlgCreatePanelChild(101);
	ptChild = ChatDlgCreatePanelChild(102);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5327));
	ptChild = ChatDlgCreatePanelChild(104);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5321));
	ptChild = ChatDlgCreatePanelChild(105);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5322));
	ptChild = ChatDlgCreatePanelChild(107);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5324));
	ptChild = ChatDlgCreatePanelChild(106);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(4057));
	D2WinButtonSetPressed(sghLadderClassRadio, FALSE);
	D2WinButtonSetPressed(sghLadderAllRadio, TRUE);
	sghLadderList = ChatDlgCreatePanelChild(108);
	ptChild = ChatDlgCreatePanelChild(109);
	D2WinSetEscapeButton(ptChild);
	ChatDlgCreateLadderPageButtons();
	sgbLadderShownType = 19;
	sgnLadderPageRows = 16;
	sgnLadderTotal = 999;
	D2MCPSetLadderCallback(ChatDlgLadderRows, ChatDlgLadderDone);
}

static void __fastcall ChatDlgLadderDone(void)
{
	D2WinClearTextBox(sghLadderList);
}

static void __fastcall ChatDlgLadderRows(int nStart, int nRows, int nNameSize, BYTE *pbRows)
{
	D2CHATLADDERROW *ptRow;
	const char *pszTitle;
	int nLine;
	int nClass;
	int nNumber;
	DWORD dwPacked;
	int nColor;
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
		ChatDlgOkBox((const WORD *)awszText, NULL);
		return;
	}
	sgnLadderStart = nStart;
	sgnLadderShownStart = nStart;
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
	ptRow = (D2CHATLADDERROW *)pbRows;
	for (i = 1; i <= nRows; i++)
	{
		const char *apszClass[7] = { "ama", "sor", "nec", "pal", "bar", "dru", "ass" };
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
		_itoa(nStart + i, szNumber, 10);
		D2WinTextBoxAddColorLineUTF(sghLadderList, szNumber, nColor);
		nLine = D2WinTextBoxGetLastLineNum(sghLadderList);
		szName[0] = 0;
		pszTitle = D2CompGetTitleOf(nClass, (dwPacked >> 8) & 31, dwPacked & 32);
		if (pszTitle)
			strcat(szName, pszTitle);
		strcat(szName, ptRow->szName);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, szName, nLine, 1);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, apszClass[nClass], nLine, 2);
		_itoa(nNumber, szNumber, 10);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, szNumber, nLine, 3);
		Unicode awszNumber[128];

		StrFormatUInt64SuffixRaw((DWORD)awszNumber, ptRow->dwExperienceLo, ptRow->dwExperienceHi, 127);
		D2WinTextBoxAddColumnTextUnicode(sghLadderList, 	awszNumber, nLine, 4);
		ptRow = (D2CHATLADDERROW *)((BYTE *)ptRow + nNameSize + 12);
	}
	D2WinTextBoxSetTop(sghLadderList, 0);
}

static void __fastcall ChatDlgCreateLadderPageButtons(void)
{
	D2WINCONTROL *ptChild;
	WORD awszPrev[3];
	WORD awszNext[3];

	awszPrev[0] = '<';
	awszPrev[1] = '<';
	awszPrev[2] = 0;
	awszNext[0] = '>';
	awszNext[1] = '>';
	awszNext[2] = 0;
	ptChild = ChatDlgCreatePanelChild(124);
	D2WinButtonSetTextUnicode(ptChild, 9, awszPrev, 6);
	ptChild = ChatDlgCreatePanelChild(125);
	D2WinButtonSetTextUnicode(ptChild, 9, awszNext, 6);
	ptChild = ChatDlgCreatePanelChild(126);
	D2WinTimerDisableKey(ptChild);
	D2WinTimerSetPeriodic(ptChild);
}

static BOOL __stdcall ChatDlgOnHardcoreLadderByClass(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	ChatDlgCreateHardcoreClassLadder();
	sgszLadderAccount[0] = 0;
	sgbLadderType = 17;
	sgnLadderStart = 0;
	return TRUE;
}

static BOOL __stdcall ChatDlgOnHardcoreLadderOverall(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	ChatDlgCreateHardcoreLadder();
	sgszLadderAccount[0] = 0;
	sgbLadderType = 0;
	sgnLadderStart = 0;
	return TRUE;
}

void __fastcall ChatDlgCreateHardcoreClassLadder(void)
{
	D2WINCONTROL *ptChild;

	sghLadderAllRadio = NULL;
	sghLadderClassRadio = NULL;
	sghLadderList = NULL;
	if (gptParams->szRealm[0] && !D2MCPIsConnected())
	{
		ChatDlgOkBox((const WORD *)StrGetStringByIndex(5139), NULL);
		return;
	}
	ChatDlgCreatePanelChild(96);
	ptChild = ChatDlgCreatePanelChild(97);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5318));
	ptChild = ChatDlgCreatePanelChild(98);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5325));
	sghLadderAllRadio = ChatDlgCreatePanelChild(99);
	ptChild = ChatDlgCreatePanelChild(100);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5326));
	sghLadderClassRadio = ChatDlgCreatePanelChild(101);
	ptChild = ChatDlgCreatePanelChild(102);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5327));
	ptChild = ChatDlgCreatePanelChild(104);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5321));
	ptChild = ChatDlgCreatePanelChild(105);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5322));
	ptChild = ChatDlgCreatePanelChild(107);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5324));
	ptChild = ChatDlgCreatePanelChild(106);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(4057));
	D2WinButtonSetPressed(sghLadderAllRadio, FALSE);
	D2WinButtonSetPressed(sghLadderClassRadio, TRUE);
	sghLadderList = ChatDlgCreatePanelChild(108);
	ptChild = ChatDlgCreatePanelChild(109);
	D2WinSetEscapeButton(ptChild);
	ChatDlgCreateLadderPageButtons();
	sgbLadderShownType = 19;
	sgnLadderPageRows = 3;
	sgnLadderTotal = 198;
	D2MCPSetLadderCallback(ChatDlgLadderClassRows, ChatDlgLadderDone);
}

static void __fastcall ChatDlgLadderClassRows(int nStart, int nRows, int nNameSize, BYTE *pbRows)
{
	D2CHATLADDERROW *ptRow;
	const char *pszTitle;
	int nLine;
	int nClass;
	int nNumber;
	DWORD dwPacked;
	int nColor;
	int i;

	if (!sghLadderList)
		return;
	sgnLadderStart = nStart;
	sgnLadderShownStart = nStart;
	D2WinTextBoxSetNumColumns(sghLadderList, 5);
	D2WinTextBoxSetLineSpacing(sghLadderList, -13, -7);
	D2WinTextBoxSetColumnX(sghLadderList, 0, 0);
	D2WinTextBoxSetColumnAlign(sghLadderList, 0, 16);
	D2WinTextBoxSetColumnX(sghLadderList, 1, 35);
	D2WinTextBoxSetColumnX(sghLadderList, 2, 165);
	D2WinTextBoxSetColumnX(sghLadderList, 3, 195);
	D2WinTextBoxSetColumnAlign(sghLadderList, 3, 16);
	D2WinTextBoxSetColumnX(sghLadderList, 4, 220);
	D2WinTextBoxSetColumnAlign(sghLadderList, 4, 16);
	ptRow = (D2CHATLADDERROW *)pbRows;
	for (i = 1; i <= nRows; i++)
	{
		const char *apszClass[7] = { "ama", "sor", "nec", "pal", "bar", "dru", "ass" };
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
		_itoa(nStart + i, szNumber, 10);
		D2WinTextBoxAddColorLineUTF(sghLadderList, szNumber, nColor);
		nLine = D2WinTextBoxGetLastLineNum(sghLadderList);
		szName[0] = 0;
		pszTitle = D2CompGetTitleOf(nClass, (dwPacked >> 8) & 31, dwPacked & 32);
		if (pszTitle)
			strcat(szName, pszTitle);
		strcat(szName, ptRow->szName);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, szName, nLine, 1);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, apszClass[nClass], nLine, 2);
		_itoa(nNumber, szNumber, 10);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, szNumber, nLine, 3);
		Unicode awszNumber[128];

		StrFormatUInt64SuffixRaw((DWORD)awszNumber, ptRow->dwExperienceLo, ptRow->dwExperienceHi, 127);
		D2WinTextBoxAddColumnTextUnicode(sghLadderList, 	awszNumber, nLine, 4);
		ptRow = (D2CHATLADDERROW *)((BYTE *)ptRow + nNameSize + 12);
	}
	for (; nRows <= 3; nRows++)
	{
		WORD awszSpace[3];

		awszSpace[0] = ' ';
		awszSpace[1] = 0;
		D2WinTextBoxAddColorLineUnicode(sghLadderList, awszSpace, 4, 1);
		nLine = D2WinTextBoxGetLastLineNum(sghLadderList);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, " ", nLine, 1);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, " ", nLine, 2);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, " ", nLine, 3);
		D2WinTextBoxAddColumnTextUTF(sghLadderList, " ", nLine, 4);
	}
	D2WinTextBoxSetTop(sghLadderList, 0);
}

void __fastcall ChatDlgCreateStandardLadder(void)
{
	D2WINCONTROL *ptChild;

	sghLadderAllRadio = NULL;
	sghLadderClassRadio = NULL;
	sghLadderList = NULL;
	if (gptParams->szRealm[0] && !D2MCPIsConnected())
	{
		ChatDlgOkBox((const WORD *)StrGetStringByIndex(5139), NULL);
		return;
	}
	ChatDlgCreatePanelChild(110);
	ptChild = ChatDlgCreatePanelChild(111);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5317));
	ptChild = ChatDlgCreatePanelChild(112);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5325));
	sghLadderAllRadio = ChatDlgCreatePanelChild(113);
	ptChild = ChatDlgCreatePanelChild(114);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5326));
	sghLadderClassRadio = ChatDlgCreatePanelChild(115);
	ptChild = ChatDlgCreatePanelChild(116);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5327));
	ptChild = ChatDlgCreatePanelChild(118);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5321));
	ptChild = ChatDlgCreatePanelChild(119);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5322));
	ptChild = ChatDlgCreatePanelChild(121);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5324));
	ptChild = ChatDlgCreatePanelChild(120);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(4057));
	D2WinButtonSetPressed(sghLadderClassRadio, FALSE);
	D2WinButtonSetPressed(sghLadderAllRadio, TRUE);
	sghLadderList = ChatDlgCreatePanelChild(122);
	ptChild = ChatDlgCreatePanelChild(123);
	D2WinSetEscapeButton(ptChild);
	ChatDlgCreateLadderPageButtons();
	sgbLadderShownType = 19;
	sgnLadderPageRows = 16;
	sgnLadderTotal = 999;
	D2MCPSetLadderCallback(ChatDlgLadderRows, ChatDlgLadderDone);
}

static BOOL __stdcall ChatDlgOnStandardLadderByClass(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	ChatDlgCreateStandardClassLadder();
	sgszLadderAccount[0] = 0;
	sgbLadderType = 18;
	sgnLadderStart = 0;
	return TRUE;
}

static BOOL __stdcall ChatDlgOnStandardLadderOverall(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	ChatDlgCreateStandardLadder();
	sgszLadderAccount[0] = 0;
	sgbLadderType = 9;
	sgnLadderStart = 0;
	return TRUE;
}

void __fastcall ChatDlgCreateStandardClassLadder(void)
{
	D2WINCONTROL *ptChild;

	sghLadderAllRadio = NULL;
	sghLadderClassRadio = NULL;
	sghLadderList = NULL;
	if (gptParams->szRealm[0] && !D2MCPIsConnected())
	{
		ChatDlgOkBox((const WORD *)StrGetStringByIndex(5139), NULL);
		return;
	}
	ChatDlgCreatePanelChild(110);
	ptChild = ChatDlgCreatePanelChild(111);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5317));
	ptChild = ChatDlgCreatePanelChild(112);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5325));
	sghLadderAllRadio = ChatDlgCreatePanelChild(113);
	ptChild = ChatDlgCreatePanelChild(114);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5326));
	sghLadderClassRadio = ChatDlgCreatePanelChild(115);
	ptChild = ChatDlgCreatePanelChild(116);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5327));
	ptChild = ChatDlgCreatePanelChild(118);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5321));
	ptChild = ChatDlgCreatePanelChild(119);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5322));
	ptChild = ChatDlgCreatePanelChild(121);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5324));
	ptChild = ChatDlgCreatePanelChild(120);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(4057));
	D2WinButtonSetPressed(sghLadderAllRadio, FALSE);
	D2WinButtonSetPressed(sghLadderClassRadio, TRUE);
	sghLadderList = ChatDlgCreatePanelChild(122);
	ptChild = ChatDlgCreatePanelChild(123);
	D2WinSetEscapeButton(ptChild);
	ChatDlgCreateLadderPageButtons();
	sgbLadderShownType = 19;
	sgnLadderPageRows = 3;
	sgnLadderTotal = 198;
	D2MCPSetLadderCallback(ChatDlgLadderClassRows, ChatDlgLadderDone);
}

void __fastcall ChatDlgGreyRadio(D2WINCONTROL *ptControl)
{
	D2WinChildSetCelFile(ptControl, sghCelRadioGrey);
	D2WinChildSetEnabled(ptControl, FALSE);
}

BOOL __stdcall ChatDlgProfileIdle(int nPass)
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
	ChatDlgMessageBoxCancel((const WORD *)StrGetStringByIndex(5243), ChatDlgOnProfileCancel);
	D2WinLoop(ChatDlgProfileIdle);
	ChatDlgDestroyPanelChildren();
	return sgfProfileCancel == FALSE;
}

static BOOL __stdcall ChatDlgOnProfileCancel(DWORD dwArg)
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
		ChatDlgAddLine((const WORD *)StrGetStringByIndex(5335), 11);
	}
	else
	{
		D2WinButtonSetFirstCel(sghGem, 2);
		sgdwGemActive = 1;
		if (!(rand() % 1000))
			ChatDlgAddLine((const WORD *)StrGetStringByIndex(5336), 11);
		else if (!(rand() % 1000) && !(rand() % 1000))
		{
			Unicode awszMoo[20];
			Unicode::toUnicode(awszMoo, "Moooooooo!", 12);
			ChatDlgAddLine((const WORD *)awszMoo, 9);
		}
		else
			ChatDlgAddLine((const WORD *)StrGetStringByIndex(5334), 11);
	}
	return TRUE;
}

static BOOL __stdcall ChatDlgOnPopupClose(_PARAMS *ptMsg)
{
	GateClosePopup();
	return TRUE;
}

static void __fastcall ChatDlgOnNews(DWORD dwKind, DWORD dwLength, const char *pszText)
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
#line 5456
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
	strncpy(ptName->szText, pszText, sizeof(ptName->szText));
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
		D2WinTextBoxAddColorLineUnicode(sghNamesBox, (const WORD *)awszNames, 1, 0);
	}
}

BOOL __fastcall ChatDlgCancelQueue(void)
{
	ToMCPSendQueueCancel();
	D2MCPSetQueueReply(FALSE);
	return TRUE;
}
