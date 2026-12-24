#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Launch\\Src\\MainMenus.cpp"
#include "D2Launch.h"
#include "D2Macros.h"

static BOOL __stdcall MainMenusNameFilter(D2WINEDITBOX *ptEdit, int nPos, char *pchKey);
static BOOL __stdcall MainMenusOnNameChange(DWORD dwZero);
static void __fastcall MainMenusNameCheck(void);
static void __fastcall MainMenusLoginCheck(void);
static BOOL __fastcall MainMenusSaveExists(void);
static void __fastcall MainMenusNewChar(void);
static BOOL __fastcall MainMenusSetBoxText(D2WINCONTROL *ptBox, const WORD *pwszText, DWORD dwColor, BYTE bBroken);
static void __fastcall MainMenusTcpIpShowAddress(void);
static void __fastcall MainMenusShowGateway(void);

typedef D2WINCONTROL *D2LAUNCHCHILDREN[MAX_CHILDREN];
typedef HCELFILE D2LAUNCHCELS5[5];
typedef HCELFILE D2LAUNCHCELS3[3];
typedef D2WINCONTROL *D2LAUNCHHEROES[5];
typedef char D2LAUNCHREALM[128];

static D2WINCONTROL * sgptTcpIpAddress = 0;
static D2LAUNCHHEROES sgaptHero = { 0 };
static D2WINCONTROL * sgptNewCharOk = 0;
static D2WINCONTROL * PLACEHOLDER_UnreferencedData_1002dac8 = 0;
static D2WINCONTROL * sgptLoginNewPassword = 0;
static D2WINCONTROL * sgptShardText = 0;
static D2WINCONTROL * sgptTcpIpTimer = 0;
static D2WINCONTROL * sgptShardList = 0;
static D2WINCONTROL * sgptNameLabel = 0;
static BOOL sgfPatchCancelled = 0;
static D2LAUNCHCHILDREN sgaptChildren = { 0 };
static D2WINCONTROL * PLACEHOLDER_UnreferencedData_1002dbdc = 0;
static BOOL sgfTermsForNewAccount = 0;
static D2COMINTREALMS * sgptRealmList = 0;
static D2WINCONTROL * sgptHardcoreBox = 0;
static D2WINCONTROL * PLACEHOLDER_UnreferencedData_1002dbe8 = 0;
static D2WINCONTROL * sgptLoginOk = 0;
PFNLAUNCHPENDING gpfnPending = { 0 };
static D2LAUNCHCHILDREN sgaptSubChildren = { 0 };
static BOOL sgfConnected = 0;
static D2WINCONTROL * sgptHardcoreLabel = 0;
static D2WINCONTROL * sgptNameBox = 0;
static D2WINCONTROL * sgptTcpIpHost = 0;
static D2WINCONTROL * sgptLoginPassword = 0;
static D2WINCONTROL * sgptGatewayButton = 0;
static D2WINCONTROL * sgptNameEdit = 0;
char gszNewPassword[24] = { 0 };
static D2WINCONTROL * sgptLoginPasswordAgain = 0;
static D2WINCONTROL * sgptLoginAccount = 0;
static D2WINCONTROL * sgptGatewayList = 0;
static D2WINCONTROL * sgptTcpIpLabel = 0;
static D2WINCONTROL * sgptTcpIpJoin = 0;
static D2WINCONTROL * sgptLoginTerms = 0;
static D2WINCONTROL * sgptClassNote = 0;
INIT_PARAMS * gptParams = 0;
static D2WINCONTROL * sgptClassName = 0;
static D2WINCONTROL * sgptClassText = 0;
static D2WINCONTROL * sgptTcpIpHostHelp = 0;
static D2WINCONTROL * sgptTcpIpJoinHelp = 0;
static int sgnResult = 0;
int geMode = 0;
static BOOL sgfCharPalette = 0;
static char sgszJoinAddress[256] = { 0 };
BOOL gfConnectBoxCancelled = 0;
static HCELFILE sghCelBlizno = { 0 };
static HCELFILE sghCelTrademark = { 0 };
static HCELFILE sghCel1002ddc8 = { 0 };
static HCELFILE sghCelDiablo2 = { 0 };
static HCELFILE sghCelLogoBlackLeft = { 0 };
static HCELFILE sghCelLogoFireLeft = { 0 };
static HCELFILE sghCelLogoBlackRight = { 0 };
static HCELFILE sghCelLogoFireRight = { 0 };
static HCELFILE sghCelTitleScreen = { 0 };
static HCELFILE sghCelCursor = { 0 };
static HCELFILE sghCelCreditsBckg = { 0 };
static HCELFILE sghCel1002ddec = { 0 };
static HCELFILE sghCel1002ddf0 = { 0 };
static HCELFILE sghCelWideButton = { 0 };
static HCELFILE sghCelMediumButton = { 0 };
static HCELFILE sghCelShortButton = { 0 };
static HCELFILE sghCel1002de00 = { 0 };
static HCELFILE sghCelTextBox2 = { 0 };
static HCELFILE sghCel3WideButton = { 0 };
static HCELFILE sghCelWideButton02 = { 0 };
static HCELFILE sghCelNarrowButton = { 0 };
static HCELFILE sghCelGWListBox = { 0 };
static HCELFILE PLACEHOLDER_UnreferencedData_1002de08 = 0;
static HCELFILE sghCelTermsOfUseBckg = { 0 };
HCELFILE ghCelCharSelectBckg = { 0 };
static HCELFILE sghCelDifficultyLevels = { 0 };
static HCELFILE sghCelCinematicsSelection = { 0 };
static HCELFILE sghCelCharSelectBox = { 0 };
static HCELFILE sghCelCharSelectBoxGrey = { 0 };
static HCELFILE sghCelPopUpOkCancel = { 0 };
static HCELFILE sghCelPopUpOkCancel2 = { 0 };
static HCELFILE sghCelSelectCharArrows = { 0 };
static HCELFILE sghCelCurRealm = { 0 };
static HCELFILE sghCelNarrowButton02 = { 0 };
static HCELFILE sghCelCreateNewChar = { 0 };
static HCELFILE sghCelPopUpOk = { 0 };
static HCELFILE sghCelPopUp340x224 = { 0 };
static HCELFILE sghCelPopUpWide = { 0 };
static HCELFILE sghCelPopUpLargest = { 0 };
static HCELFILE sghCelPopUpOk2 = { 0 };
static HCELFILE sghCelOkCancelButton = { 0 };
static HCELFILE sghCelCancelButton = { 0 };
static HCELFILE sghCelPassword = { 0 };
static HCELFILE sghCel1002de54 = { 0 };
static HCELFILE sghCel1002de58 = { 0 };
static HCELFILE sghCelRealmBckg = { 0 };
static HCELFILE sghCelJoinGameScrollbars = { 0 };
static HCELFILE sghCelTcpIpBckg = { 0 };
static HCELFILE sghCelIpAddressBox = { 0 };
static HCELFILE sghCelDownloadPatchBckg = { 0 };
static HCELFILE sghCelDownloadPatchBall = { 0 };
static D2LAUNCHCELS5 sgahCel1002de74 = { 0 };
static D2LAUNCHCELS5 sgahCel1002de88 = { 0 };
static D2LAUNCHCELS5 sgahCel1002de9c = { 0 };
static D2LAUNCHCELS5 sgahCel1002deb0 = { 0 };
static D2LAUNCHCELS5 sgahCel1002dec4 = { 0 };
static HCELFILE PLACEHOLDER_UnreferencedData_1002ded8[7] = { 0 };
static D2LAUNCHCELS3 sgahCel1002def4 = { 0 };
static HCELFILE PLACEHOLDER_UnreferencedData_1002df00[2] = { 0 };
static D2LAUNCHCELS3 sgahCel1002df08 = { 0 };
static HCELFILE PLACEHOLDER_UnreferencedData_1002df14[2] = { 0 };
static HCELFILE sghCel1002df1c = { 0 };
static RECT PLACEHOLDER_UnreferencedData_1002df20 = { 0 };
static HCELFILE sghCel1002df30 = { 0 };
static HCELFILE PLACEHOLDER_UnreferencedData_1002df34[2] = { 0 };
static BOOL sgfDiscCancel = 0;
static BOOL sgfDiscOk = 0;
static DWORD sgpfnDiscOpen = 0;
static DWORD PLACEHOLDER_UnreferencedData_1002df48[24] = { 0 };
static int sgnNumChildren = 0;
static int sgnNumSubChildren = 0;
static DWORD sgdw1002dfb0 = 0;
static DWORD sgdw1002dfb4 = 0;
BOOL gf1002dfb8 = 0;
static D2WINCONTROL * sgptJoinEdit = 0;
static D2WINCONTROL * sgptCreditsLeft = 0;
static D2WINCONTROL * sgptCreditsRight = 0;
static D2WINCONTROL * sgptCreditsCentre = 0;
static D2WINCONTROL * sgptCreditsTimer = 0;
static int sgnCreditsEnd = 0;
static BOOL sgfPaletteLoaded = 0;
static BOOL sgfWaitCancelled = 0;
static D2WINCONTROL * sgptPatchText = 0;
static D2WINCONTROL * sgptPatchBall = 0;
static D2LAUNCHSHARD ** sgptShardArray = 0;
static int sgnShardListSize = 0;
static DWORD sgdwLastClick = 0;
static int sgnLastClickX = 0;
static int sgnLastClickY = 0;
static BOOL sgfJoined = 0;
static BOOL sgfRealmFailed = 0;
static BOOL __stdcall MainMenusNewAccountFilter(D2WINEDITBOX *ptEdit, int nPos, char *pchKey);
static BOOL __stdcall MainMenusOnLoginChange(DWORD dwZero);
void __fastcall MainMenusLoadShards(void);
static void __fastcall MainMenusAccountConfirm(void);

const char * const gszPaletteCharDat = "palette\\fechar\\pal.dat";
const char * const gszPaletteCharPl2 = "palette\\fechar\\pal.pl2";
const char * const gszPaletteSkyDat = "palette\\sky\\pal.dat";
const char * const gszPaletteSkyPl2 = "palette\\sky\\pal.pl2";

static D2WINFONTDESC sgatFontDesc[9] =
{
	{ 3, 0 }, { 2, 0 }, { 7, 0 }, { 1, 0 }, { 0, 4 }, { 4, 1 }, { 5, 0 }, { 4, 0 }, { 8, 0 },
};

static D2WINANIMSTATE sgatAnimStates[35] =
{
	  { &sgahCel1002de74[0], NULL, 5, 3 },
	  { &sgahCel1002de74[1], NULL, 5, 3 },
	  { &sgahCel1002de74[2], NULL, 5, 1 },
	  { &sgahCel1002de74[3], NULL, 5, 2 },
	  { &sgahCel1002de74[4], NULL, 5, 1 },
	  { &sgahCel1002de88[0], NULL, 5, 3 },
	  { &sgahCel1002de88[1], NULL, 5, 3 },
	  { &sgahCel1002de88[2], &sgahCel1002def4[0], 3, 1 },
	  { &sgahCel1002de88[3], &sgahCel1002def4[1], 3, 2 },
	  { &sgahCel1002de88[4], &sgahCel1002def4[2], 3, 1 },
	  { &sgahCel1002de9c[0], NULL, 5, 2 },
	  { &sgahCel1002de9c[1], NULL, 5, 2 },
	  { &sgahCel1002de9c[2], &sghCel1002df1c, 5, 1 },
	  { &sgahCel1002de9c[3], NULL, 5, 1 },
	  { &sgahCel1002de9c[4], NULL, 5, 1 },
	  { &sgahCel1002deb0[0], NULL, 5, 2 },
	  { &sgahCel1002deb0[1], NULL, 5, 2 },
	  { &sgahCel1002deb0[2], &sgahCel1002df08[0], 3, 1 },
	  { &sgahCel1002deb0[3], &sgahCel1002df08[1], 3, 1 },
	  { &sgahCel1002deb0[4], &sgahCel1002df08[2], 3, 1 },
	  { &sgahCel1002dec4[0], NULL, 5, 2 },
	  { &sgahCel1002dec4[1], NULL, 5, 2 },
	  { &sgahCel1002dec4[2], &sghCel1002df30, 5, 1 },
	  { &sgahCel1002dec4[3], NULL, 5, 2 },
	  { &sgahCel1002dec4[4], NULL, 5, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackLeft, &sghCelLogoFireLeft, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
	  { &sghCelLogoBlackRight, &sghCelLogoFireRight, 3, 1 },
};

static D2LAUNCHBAR sgatBars[5] =
{
	{ { 48, 501, 319 }, 0 }, { { 51, 456, 270 }, 0 }, { { 681, 467, 323 }, 0 }, { { 549, 491, 154 }, 0 }, { { 439, 391, 154 }, 0 },
};

D2WIN_STRUCT sgatControls[NUM_CONTROLS] =
{
	  { D2WIN_IMAGE, 0, 479, 640, 480, 0, 0, &sghCelBlizno, (DWORD)MainMenusOnIntro, 0, 0, 0 },
	  { D2WIN_TIMER, 8, 0, 0, 0, 0, 0, NULL, (DWORD)MainMenusOnIntro, 0, 0, 0 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelTrademark, (DWORD)MainMenusOnTitleEnd, 0, (DWORD)MainMenusOnTitleEnd, 0 },
	  { D2WIN_TIMER, 9, 0, 0, 0, 0, 0, NULL, (DWORD)MainMenusOnTitleEnd, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 100, 580, 600, 80, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_IMAGE, 240, 120, 320, 151, 0, 0, &sghCelDiablo2, 0, 0, 0, 0 },
	  { D2WIN_ANIMIMAGE, 400, 120, 181, 170, 0, 0, NULL, 0, (DWORD)&sgatAnimStates[25], 0, 0 },
	  { D2WIN_ANIMIMAGE, 400, 120, 188, 177, 0, 0, NULL, 0, (DWORD)&sgatAnimStates[30], 0, 0 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelTitleScreen, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 224, 272, 35, 0, 5106, &sghCelWideButton, (DWORD)MainMenusOnSinglePlayer, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 266, 272, 35, 0, 5107, &sghCelWideButton02, (DWORD)MainMenusOnBattleNet, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 291, 272, 25, 0, 0, &sghCelNarrowButton, (DWORD)MainMenusOnGateway, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 333, 272, 35, 0, 5108, &sghCelWideButton, (DWORD)MainMenusOnOtherMultiplayer, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 528, 135, 25, 0, 5110, &sghCelShortButton, (DWORD)MainMenusOnCredits, 0, 0, 0 },
	  { D2WIN_BUTTON, 402, 528, 135, 25, 0, 5111, &sghCelShortButton, (DWORD)MainMenusOnCinematics, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 568, 272, 35, 27, 5109, &sghCelWideButton, (DWORD)MainMenusOnExit, 0, 0, 0 },
	  { D2WIN_IMAGE, 319, 347, 169, 26, 0, 0, &sghCelTextBox2, 0, 0, 0, 0 },
	  { D2WIN_IMAGE, 319, 401, 169, 26, 0, 0, &sghCelTextBox2, 0, 0, 0, 0 },
	  { D2WIN_IMAGE, 319, 455, 169, 26, 0, 0, &sghCelTextBox2, 0, 0, 0, 0 },
	  { D2WIN_IMAGE, 319, 455, 169, 26, 0, 0, &sghCelTextBox2, 0, 0, 0, 0 },
	  { D2WIN_IMAGE, 319, 509, 169, 26, 0, 0, &sghCelTextBox2, 0, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 321, 340, 200, 32, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 321, 394, 200, 32, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 321, 448, 200, 32, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 321, 448, 200, 32, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 321, 502, 200, 32, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 0, 260, 800, 50, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 200, 350, 400, 100, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_EDITBOX, 322, 342, 162, 19, 8, 4, NULL, 0, (DWORD)MainMenusOnLogin, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_EDITBOX, 322, 396, 162, 19, 8, 4, NULL, 0, (DWORD)MainMenusOnLogin, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_BUTTON, 264, 572, 272, 35, 0, 5221, &sghCelWideButton, (DWORD)MainMenusOnNewAccount, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 528, 272, 35, 0, 10039, &sghCelWideButton, (DWORD)MainMenusOnReturn, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 545, 528, 230, 100, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_BUTTON, 264, 459, 272, 35, 13, 5288, &sghCelWideButton02, (DWORD)MainMenusOnLogin, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 484, 272, 25, 0, 10059, &sghCelNarrowButton, (DWORD)MainMenusOnLoginTerms, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCelMediumButton, (DWORD)MainMenusOnLoginExit, 0, 0, 0 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelCreditsBckg, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 578, 128, 35, 27, 5103, &sghCelMediumButton, (DWORD)MainMenusOnTitleEnd, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 560, 615, 250, 610, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[5], 144 },
	  { D2WIN_TEXTBOX, 570, 615, 250, 610, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[5], 128 },
	  { D2WIN_TEXTBOX, 440, 615, 250, 610, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[5], 130 },
	  { D2WIN_TIMER, 50, 0, 0, 0, 0, 0, NULL, (DWORD)MainMenusOnCreditsTimer, 0, 0, 0 },
	  { D2WIN_IMAGE, 237, 555, 326, 341, 0, 0, &sghCelCinematicsSelection, 0, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 262, 283, 272, 35, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 262, 316, 272, 35, 0, 4137, &sghCelWideButton, (DWORD)MainMenusOnFilmIntro, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 359, 272, 35, 0, 4138, &sghCelWideButton, (DWORD)MainMenusOnFilmActTwoStart, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 402, 272, 35, 0, 4139, &sghCelWideButton, (DWORD)MainMenusOnFilmActThreeStart, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 445, 272, 35, 0, 4140, &sghCelWideButton, (DWORD)MainMenusOnFilmActFourStart, 0, 0, 0 },
	  { D2WIN_BUTTON, 262, 488, 272, 35, 0, 5113, &sghCelWideButton, (DWORD)MainMenusOnFilmEnd, 0, 0, 0 },
	  { D2WIN_BUTTON, 334, 538, 128, 35, 27, 5103, &sghCelMediumButton, (DWORD)MainMenusOnCinematicsCancel, 0, 0, 0 },
	  { D2WIN_BUTTON, 281, 337, 96, 32, 27, 5103, &sghCelCancelButton, (DWORD)MainMenusOnDiscCancel, 0, 0, 2 },
	  { D2WIN_BUTTON, 421, 337, 96, 32, 13, 5102, &sghCelCancelButton, (DWORD)MainMenusOnCinematicsDiscOk, 0, 0, 2 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 13, 5102, &sghCelCancelButton, (DWORD)MainMenusOnPlayDiscOk, 0, 0, 2 },
	  { D2WIN_IMAGE, 237, 555, 340, 340, 0, 0, &sghCelGWListBox, 0, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 237, 270, 340, 35, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 247, 336, 320, 84, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[4], 0 },
	  { D2WIN_TEXTBOX, 257, 500, 292, 160, 0, 0, &sghCelJoinGameScrollbars, (DWORD)MainMenusOnGatewayList, (DWORD)&sgatBars[3], (DWORD)&sgatFontDesc[6], 13 },
	  { D2WIN_BUTTON, 281, 538, 96, 32, 13, 5102, &sghCelCancelButton, (DWORD)MainMenusOnGatewayOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 436, 538, 96, 32, 27, 5103, &sghCelCancelButton, (DWORD)MainMenusOnGatewayCancel, 0, 0, 0 },
	  { D2WIN_IMAGE, 103, 526, 593, 451, 0, 0, &sghCelTermsOfUseBckg, 0, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 120, 467, 560, 318, 0, 0, &sghCelJoinGameScrollbars, 0, (DWORD)&sgatBars[2], (DWORD)&sgatFontDesc[7], 4 },
	  { D2WIN_BUTTON, 525, 513, 128, 35, 0, 5181, &sghCelMediumButton, (DWORD)MainMenusOnTermsAgree, 0, 0, 0 },
	  { D2WIN_BUTTON, 133, 513, 128, 35, 13, 5182, &sghCelMediumButton, (DWORD)MainMenusOnTermsDecline, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 103, 173, 570, 69, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 2 },
	  { D2WIN_BUTTON, 900, 900, 128, 35, 38, 0, NULL, (DWORD)MainMenusOnTermsUp, 0, 0, 6 },
	  { D2WIN_BUTTON, 900, 900, 128, 35, 40, 0, NULL, (DWORD)MainMenusOnTermsDown, 0, 0, 6 },
	  { D2WIN_EDITBOX, 322, 342, 162, 19, 8, 4, NULL, 0, (DWORD)MainMenusOnNewAccountOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_EDITBOX, 322, 396, 162, 19, 8, 4, NULL, 0, (DWORD)MainMenusOnNewAccountOk, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_EDITBOX, 322, 450, 162, 19, 8, 4, NULL, 0, (DWORD)MainMenusOnNewAccountOk, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_BUTTON, 627, 572, 128, 35, 13, 5102, &sghCelMediumButton, (DWORD)MainMenusOnNewAccountOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCelMediumButton, (DWORD)MainMenusOnTermsDecline, 0, 0, 0 },
	  { D2WIN_EDITBOX, 322, 342, 162, 19, 8, 4, NULL, 0, (DWORD)MainMenusOnChangePassword, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_EDITBOX, 322, 396, 162, 19, 8, 4, NULL, 0, (DWORD)MainMenusOnChangePassword, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_EDITBOX, 322, 450, 162, 19, 8, 4, NULL, 0, (DWORD)MainMenusOnChangePassword, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_EDITBOX, 322, 504, 162, 19, 8, 4, NULL, 0, (DWORD)MainMenusOnChangePassword, (DWORD)&sgatFontDesc[6], 33 },
	  { D2WIN_BUTTON, 627, 572, 128, 35, 13, 5102, &sghCelMediumButton, (DWORD)MainMenusOnChangePassword, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCelMediumButton, (DWORD)MainMenusOnToLoginScreen, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 103, 173, 570, 69, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 2 },
	  { D2WIN_TEXTBOX, 110, 480, 570, 318, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_TEXTBOX, 110, 610, 570, 318, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_TEXTBOX, 110, 700, 570, 318, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_BUTTON, 525, 513, 128, 35, 13, 5102, &sghCelMediumButton, (DWORD)MainMenusOnAccountCreate, 0, 0, 0 },
	  { D2WIN_BUTTON, 133, 513, 128, 35, 27, 5103, &sghCelMediumButton, (DWORD)MainMenusOnAccountCancel, 0, 0, 0 },
	  { D2WIN_IMAGE, 513, 80, 272, 73, 0, 0, &sghCelCurRealm, 0, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 559, 33, 183, 18, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_BUTTON, 513, 105, 272, 25, 0, 10046, &sghCelNarrowButton02, (DWORD)CharSelOnGateway, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 528, 96, 246, 47, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 2 },
	  { D2WIN_IMAGE, 127, 455, 340, 340, 0, 0, &sghCelGWListBox, 0, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 127, 173, 340, 35, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 137, 230, 320, 70, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[4], 0 },
	  { D2WIN_TEXTBOX, 147, 400, 292, 160, 0, 0, &sghCelJoinGameScrollbars, (DWORD)CharSelOnGatewayList, (DWORD)&sgatBars[4], (DWORD)&sgatFontDesc[6], 13 },
	  { D2WIN_BUTTON, 171, 438, 96, 32, 13, 5102, &sghCelCancelButton, (DWORD)CharSelOnGatewayOk, 0, 0, 0 },
	  { D2WIN_BUTTON, 326, 438, 96, 32, 27, 5103, &sghCelCancelButton, (DWORD)CharSelOnGatewayCancel, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 33, 530, 448, 120, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[7], 0 },
	  { D2WIN_TIMER, 50, 0, 0, 0, 0, 0, NULL, (DWORD)CharSelOnTimer, 0, 0, 0 },
	  { D2WIN_BUTTON, 514, 572, 272, 35, 0, 5273, &sghCelWideButton, (DWORD)MainMenusOnNewCharacter, 0, 0, 0 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCelMediumButton, (DWORD)MainMenusOnCharSelExit, 0, 0, 0 },
	  { D2WIN_BUTTON, 193, 572, 128, 35, 0, 5272, &sghCelMediumButton, (DWORD)CharSelOnDelete, 0, 0, 0 },
	  { D2WIN_BUTTON, 353, 572, 128, 35, 13, 5102, &sghCelMediumButton, (DWORD)CharSelOnOk, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 514, 153, 200, 90, 76, 15, NULL, (DWORD)CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 514, 246, 200, 90, 76, 15, NULL, (DWORD)CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 514, 339, 200, 90, 76, 15, NULL, (DWORD)CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 514, 432, 200, 90, 76, 15, NULL, (DWORD)CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_TEXTBOX, 514, 525, 200, 90, 76, 15, NULL, (DWORD)CharSelOnSlot, 0, (DWORD)&sgatFontDesc[3], 32 },
	  { D2WIN_IMAGE, 514, 1000, 272, 93, 0, 0, &sghCelCharSelectBox, 0, 0, (DWORD)CharSelOnKey, 0 },
	  { D2WIN_IMAGE, 514, 1000, 272, 93, 0, 0, &sghCelCharSelectBoxGrey, 0, 0, (DWORD)CharSelOnKey, 0 },
	  { D2WIN_TEXTBOX, 514, 385, 272, 93, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 634, 50, 29, 20, 105, 0, &sghCelSelectCharArrows, (DWORD)CharSelOnUp, 0, 0, 8 },
	  { D2WIN_BUTTON, 634, 555, 29, 20, 99, 0, &sghCelSelectCharArrows, (DWORD)CharSelOnDown, 2, 0, 16 },
	  { D2WIN_TEXTBOX, 70, 103, 450, 50, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 34 },
	  { D2WIN_TEXTBOX, 86, 143, 400, 50, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 86, 178, 400, 50, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_IMAGE, 512, 150, 84, 86, 0, 0, &sghCelCreateNewChar, 0, 0, (DWORD)CharSelOnKey, 0 },
	  { D2WIN_TEXTBOX, 86, 300, 400, 200, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[8], 2 },
	  { D2WIN_BUTTON, 264, 297, 272, 35, 0, 5156, &sghCelWideButton, (DWORD)CharSelOnDifficultyNormal, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 340, 272, 35, 0, 5155, &sghCelWideButton, (DWORD)CharSelOnDifficultyNightmare, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 383, 272, 35, 0, 5154, &sghCelWideButton, (DWORD)CharSelOnDifficultyHell, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 264, 260, 272, 35, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_IMAGE, 237, 400, 326, 200, 0, 0, &sghCelDifficultyLevels, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 900, 900, 10, 10, 27, 0, NULL, (DWORD)MainMenusOnDifficultyCancel, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 0, 80, 800, 50, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_BUTTON, 33, 572, 128, 35, 27, 5101, &sghCel1002de00, (DWORD)MainMenusOnToCharSel, 0, 0, 0 },
	  { D2WIN_BUTTON, 627, 572, 128, 35, 13, 5102, &sghCel1002de00, (DWORD)MainMenusOnNewCharOk, 0, 0, 0 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCel1002ddec, 0, 0, 0, 0 },
	  { D2WIN_ANIMIMAGE, 345, 454, 110, 127, 1, 3, &sghCel1002ddf0, 0, 0, 0, 0 },
	  { D2WIN_ANIMIMAGE, 195, 341, 88, 184, 0, 0, NULL, (DWORD)MainMenusOnHero, (DWORD)&sgatAnimStates[0], (DWORD)MainMenusOnHoverAmazon, 0 },
	  { D2WIN_ANIMIMAGE, 301, 333, 88, 184, 0, 0, NULL, (DWORD)MainMenusOnHero, (DWORD)&sgatAnimStates[5], (DWORD)MainMenusOnHoverNecromancer, 0 },
	  { D2WIN_ANIMIMAGE, 400, 320, 88, 184, 0, 0, NULL, (DWORD)MainMenusOnHero, (DWORD)&sgatAnimStates[10], (DWORD)MainMenusOnHoverBarbarian, 0 },
	  { D2WIN_ANIMIMAGE, 521, 344, 88, 184, 0, 0, NULL, (DWORD)MainMenusOnHero, (DWORD)&sgatAnimStates[15], (DWORD)MainMenusOnHoverSorceress, 0 },
	  { D2WIN_ANIMIMAGE, 610, 359, 88, 184, 0, 0, NULL, (DWORD)MainMenusOnHero, (DWORD)&sgatAnimStates[20], (DWORD)MainMenusOnHoverPaladin, 0 },
	  { D2WIN_TEXTBOX, 0, 180, 800, 100, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 250, 210, 300, 100, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_TEXTBOX, 210, 610, 430, 120, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[4], 0 },
	  { D2WIN_IMAGE, 319, 539, 169, 26, 0, 0, &sghCel1002de54, 0, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 321, 532, 200, 32, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_TEXTBOX, 339, 581, 100, 32, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_BUTTON, 319, 560, 15, 16, 0, 0, &sghCel1002de58, (DWORD)MainMenusOnHardcoreBox, 0, 0, 2 },
	  { D2WIN_EDITBOX, 318, 530, 157, 16, 8, 4, NULL, 0, (DWORD)MainMenusOnNewCharOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOkCancel, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 281, 337, 96, 32, 0, 5103, &sghCelOkCancelButton, (DWORD)MainMenusOnHardcoreCancel, 0, 0, 2 },
	  { D2WIN_BUTTON, 421, 337, 96, 32, 0, 5102, &sghCelOkCancelButton, (DWORD)MainMenusOnHardcoreOk, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 320, 264, 120, 10, 8, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOkCancel2, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 281, 337, 96, 32, 27, 5167, &sghCelCancelButton, (DWORD)CharSelOnDeleteNo, 0, 0, 2 },
	  { D2WIN_BUTTON, 421, 337, 96, 32, 0, 5166, &sghCelCancelButton, (DWORD)CharSelOnDeleteYes, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 320, 264, 120, 10, 8, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOk, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 27, 5103, &sghCelCancelButton, (DWORD)MainMenusOnBoxButton, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 337, 264, 120, 10, 8, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 13, 5102, &sghCelCancelButton, (DWORD)MainMenusOnBoxButton, 0, 0, 2 },
	  { D2WIN_IMAGE, 222, 426, 340, 224, 0, 0, &sghCelPopUp340x224, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 330, 416, 128, 35, 27, 5103, &sghCelMediumButton, (DWORD)MainMenusOnBoxButton, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 222, 280, 340, 60, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 222, 360, 340, 70, 10, 8, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 222, 370, 340, 20, 10, 4, NULL, 0, 0, (DWORD)&sgatFontDesc[6], 2 },
	  { D2WIN_IMAGE, 195, 422, 410, 245, 0, 0, &sghCelPopUpWide, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 335, 412, 128, 35, 13, 5102, &sghCelMediumButton, (DWORD)MainMenusOnBoxButton, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 195, 237, 410, 40, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 199, 377, 402, 140, 10, 8, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_IMAGE, 158, 460, 485, 290, 0, 0, &sghCelPopUpLargest, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 335, 450, 128, 35, 13, 5102, &sghCelMediumButton, (DWORD)MainMenusOnBoxButton, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 158, 220, 485, 40, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 162, 420, 477, 200, 10, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_TEXTBOX, 162, 320, 477, 100, 10, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_TEXTBOX, 162, 420, 477, 100, 10, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_IMAGE, 158, 460, 485, 290, 0, 0, &sghCelPopUpLargest, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 335, 450, 128, 35, 13, 5102, &sghCelMediumButton, (DWORD)MainMenusOnBoxButton, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 158, 220, 485, 40, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 162, 270, 477, 50, 10, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 0 },
	  { D2WIN_TEXTBOX, 158, 310, 485, 40, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_TEXTBOX, 162, 420, 477, 100, 10, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 0 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOk2, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 13, 5102, &sghCelOkCancelButton, (DWORD)MainMenusOnBoxButton, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 320, 264, 120, 10, 8, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 27, 5103, &sghCelOkCancelButton, (DWORD)MainMenusOnBoxButton, 0, 0, 2 },
	  { D2WIN_TIMER, 40, 0, 0, 0, 0, 0, NULL, (DWORD)MainMenusOnConnectTimer, 0, 0, 0 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 27, 5103, &sghCelCancelButton, (DWORD)MainMenusOnPatchCancel, 0, 0, 2 },
	  { D2WIN_BUTTON, 351, 337, 96, 32, 13, 5102, &sghCelCancelButton, (DWORD)MainMenusOnPatchCancel, 0, 0, 2 },
	  { D2WIN_TEXTBOX, 268, 337, 264, 120, 10, 8, NULL, 0, 0, (DWORD)&sgatFontDesc[2], 2 },
	  { D2WIN_BUTTON, 264, 244, 272, 35, 0, 5115, &sghCelWideButton, (DWORD)MainMenusOnOpenBattleNet, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 284, 272, 35, 0, 5116, &sghCelWideButton, (DWORD)MainMenusOnTcpIp, 0, 0, 0 },
	  { D2WIN_BUTTON, 264, 568, 272, 35, 27, 5103, &sghCelWideButton, (DWORD)MainMenusOnBackToMain, 0, 0, 0 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelTcpIpBckg, 0, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 100, 76, 600, 40, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[0], 2 },
	  { D2WIN_TEXTBOX, 270, 156, 272, 40, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_TEXTBOX, 265, 171, 272, 40, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_BUTTON, 265, 206, 272, 35, 0, 5118, &sghCelWideButton, (DWORD)MainMenusOnHostGame, 0, (DWORD)MainMenusOnHostHover, 0 },
	  { D2WIN_BUTTON, 265, 264, 272, 35, 0, 5119, &sghCelWideButton, (DWORD)MainMenusOnJoinGame, 0, (DWORD)MainMenusOnJoinHover, 0 },
	  { D2WIN_TEXTBOX, 265, 520, 272, 210, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[8], 2 },
	  { D2WIN_TEXTBOX, 265, 520, 272, 210, 2, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[8], 2 },
	  { D2WIN_BUTTON, 39, 571, 128, 35, 27, 5103, &sghCelMediumButton, (DWORD)MainMenusOnOtherMultiplayer, 0, 0, 0 },
	  { D2WIN_TIMER, 5000, 0, 0, 0, 0, 0, NULL, (DWORD)MainMenusOnTcpIpTimer, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 300, 250, 200, 50, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_EDITBOX, 300, 268, 213, 20, 0, 0, NULL, 0, (DWORD)MainMenusOnJoinOk, (DWORD)&sgatFontDesc[6], 0 },
	  { D2WIN_IMAGE, 291, 270, 218, 26, 0, 0, &sghCelIpAddressBox, 0, 0, 0, 0 },
	  { D2WIN_IMAGE, 268, 350, 264, 176, 0, 0, &sghCelPopUpOkCancel2, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 281, 337, 96, 32, 27, 5103, &sghCelCancelButton, (DWORD)MainMenusOnJoinCancel, 0, 0, 0 },
	  { D2WIN_BUTTON, 421, 337, 96, 32, 13, 5102, &sghCelCancelButton, (DWORD)MainMenusOnJoinOk, 0, 0, 0 },
	  { D2WIN_TEXTBOX, 0, 96, 800, 30, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 2 },
	  { D2WIN_TEXTBOX, 323, 134, 300, 30, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 16 },
	  { D2WIN_TEXTBOX, 351, 134, 425, 30, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[1], 0 },
	  { D2WIN_TEXTBOX, 0, 599, 200, 40, 0, 0, NULL, 0, 0, (DWORD)&sgatFontDesc[3], 2 },
	  { D2WIN_IMAGE, 0, 599, 800, 600, 0, 0, &sghCelDownloadPatchBckg, 0, 0, 0, 0 },
	  { D2WIN_IMAGE, 400, 300, 207, 172, 0, 0, &sghCelDownloadPatchBall, 0, 0, 0, 0 },
	  { D2WIN_BUTTON, 336, 540, 128, 35, 27, 5103, &sghCelMediumButton, (DWORD)MainMenusOnPatchCancel, 0, 0, 0 },
};

static int sgnClassHover = -1;
static int sgnClass = -1;
static int PLACEHOLDER_UnreferencedData_1002a4dc = -1;

static void __fastcall MainMenusFreeCels(void);
static void __fastcall MainMenusLogo(void);
static void __fastcall MainMenusTitle(void);

void __fastcall MainMenusSetPending(PFNLAUNCHPENDING pfnPending)
{
	gpfnPending = pfnPending;
}

void __fastcall MainMenusSetWaitMark(BOOL fUnused)
{
	gf1002dfb8 = TRUE;
}

BOOL __fastcall MainMenusGetWaitMark(void)
{
	return gf1002dfb8;
}

BOOL __stdcall MainMenusMcpLoopCreateCharacter(DWORD dwArg)
{
	D2MCPPoll();
	if (D2MCPGetCreateCharacterReply() || !D2MCPIsConnected() || MainMenusWaitCancelled())
	{
		D2MCPSetCreateCharacterReply(0);
		D2WinQuitLoop();
	}
	return TRUE;
}

BOOL __stdcall MainMenusMcpLoopSelectCharacter(DWORD dwArg)
{
	D2MCPPoll();
	if (D2MCPGetSelectCharacterReply() || !D2MCPIsConnected() || MainMenusWaitCancelled())
	{
		D2MCPSetSelectCharacterReply(0);
		D2WinQuitLoop();
	}
	return TRUE;
}

BOOL __stdcall MainMenusMcpLoopDeleteCharacter(DWORD dwArg)
{
	D2MCPPoll();
	if (D2MCPGetDeleteCharacterReply() || !D2MCPIsConnected() || MainMenusWaitCancelled())
	{
		D2MCPSetDeleteCharacterReply(0);
		D2WinQuitLoop();
	}
	return TRUE;
}

BOOL __fastcall MainMenusLoadPalette(const char *pszDat, const char *pszPl2)
{
	char szPl2[260];
	char szDat[260];

	sgfPaletteLoaded = TRUE;
	wsprintfA(szDat, "%s\\%s", "DATA\\GLOBAL", pszDat);
	wsprintfA(szPl2, "%s\\%s", "DATA\\GLOBAL", pszPl2);
	sgfCharPalette = strcmp(pszDat, gszPaletteCharDat) == 0;
	D2WinPaletteLoad(szDat, szPl2);
	return TRUE;
}

D2WINCONTROL * __fastcall MainMenusCreateBoxChild(int nControl)
{
	D2WINCONTROL *ptChild;

#line 1386
	D2ASSERT(sgnNumSubChildren < MAX_CHILDREN);
	ptChild = (D2WINCONTROL *)D2WinCreateChild(&sgatControls[nControl]);
	sgaptSubChildren[sgnNumSubChildren] = ptChild;
	sgnNumSubChildren++;
	return ptChild;
}

void __fastcall MainMenusDestroyBoxChildren(void)
{
	int i;

	for (i = 0; i < sgnNumSubChildren; i++)
		D2WinDestroyChild(&sgaptSubChildren[i]);
	sgnNumSubChildren = 0;
}

D2WINCONTROL * __fastcall MainMenusCreateChild(int nControl)
{
	D2WINCONTROL *ptChild;

#line 1409
	D2ASSERT(sgnNumChildren < MAX_CHILDREN);
	sgaptChildren[sgnNumChildren] = ptChild = (D2WINCONTROL *)D2WinCreateChild((void *)&sgatControls[nControl]);
	sgnNumChildren++;
	return ptChild;
}

void __stdcall MainMenusRestorePalette(void)
{
	MainMenusLoadPalette(gszPaletteCharDat, gszPaletteCharPl2);
	sgfPaletteLoaded = FALSE;
}

void __fastcall MainMenusClear(void)
{
	int i;

	for (i = 0; i < sgnNumChildren; i++)
		D2WinDestroyChild(&sgaptChildren[i]);
	sgdw1002dfb0 = 0;
	sgdw1002dfb4 = 0;
	sgnNumChildren = 0;
	MainMenusDestroyBoxChildren();
	D2WinSetBackground(0);
	if (sgfPaletteLoaded)
		MainMenusRestorePalette();
	CharSelFree();
	CharSelCacheFree();
	D2WinShowCursor(TRUE);
}

BOOL __stdcall MainMenusOnToLogin(_PARAMS *ptMsg)
{
	gf1002dfb8 = TRUE;
	MainMenusOpenLogin();
	return TRUE;
}

void __fastcall MainMenusTitleBox(const WORD *pwszTitle, const WORD *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(155);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(156);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(157);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszTitle, 0, 0);
	ptChild = MainMenusCreateBoxChild(158);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszText, 0, 0);
	gpfnPending = pfnAfter;
}

void __fastcall MainMenusTitleBoxLarge(const WORD *pwszTitle, const WORD *pwszText, const WORD *pwszText2, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(159);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(160);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(161);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszTitle, 0, 0);
	if (!pwszText2 || !*pwszText2)
	{
		ptChild = MainMenusCreateBoxChild(162);
		D2WinChildSetOnTop(ptChild, TRUE);
		MainMenusSetBoxText(ptChild, pwszText, 0, 0);
	}
	else
	{
		ptChild = MainMenusCreateBoxChild(163);
		D2WinChildSetOnTop(ptChild, TRUE);
		MainMenusSetBoxText(ptChild, pwszText, 0, 0);
		ptChild = MainMenusCreateBoxChild(164);
		D2WinChildSetOnTop(ptChild, TRUE);
		MainMenusSetBoxText(ptChild, pwszText2, 4, 0);
	}
	MainMenusSetPending(pfnAfter);
}

static BOOL __fastcall MainMenusSetBoxText(D2WINCONTROL *ptBox, const WORD *pwszText, DWORD dwColor, BYTE bBroken)
{
	Unicode awszText[1024];
	WORD *pwszLine;
	WORD *pwsz;

	Unicode::strncpy(awszText, pwszText, 1024);
	pwszLine = pwsz = (WORD *)awszText;
	if (*pwsz)
	{
		do
		{
			if (*pwsz == '\n')
			{
				*pwsz = 0;
				D2WinTextBoxAddColorLineUnicode(ptBox, pwszLine, dwColor, bBroken);
				pwszLine = pwsz + 1;
			}
			pwsz++;
		} while (*pwsz);
		if (pwszLine < pwsz)
			D2WinTextBoxAddColorLineUnicode(ptBox, pwszLine, dwColor, bBroken);
	}
	return TRUE;
}

void __fastcall MainMenusParmBox(const WORD *pwszTitle, const WORD *pwszText, const WORD *pwszParm, const WORD *pwszText2, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(165);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(166);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(167);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszTitle, 0, 0);
	ptChild = MainMenusCreateBoxChild(168);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszText, 0, 0);
	ptChild = MainMenusCreateBoxChild(169);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszParm, 0, 0);
	ptChild = MainMenusCreateBoxChild(170);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszText2, 4, 0);
	MainMenusSetPending(pfnAfter);
}

void __fastcall MainMenusCancelBox(const WORD *pwszText, PFNLAUNCHPENDING pfnAfter, BOOL fOk)
{
	D2WINCONTROL *ptBox;
	D2WINCONTROL *ptButton;
	D2WINCONTROL *ptText;
	int nButton;

	MainMenusDestroyBoxChildren();
	if (sgfCharPalette != FALSE)
	{
		ptBox = MainMenusCreateBoxChild(171);
		D2WinSetInputChild(ptBox);
		nButton = fOk != FALSE ? 172 : 174;
		ptButton = MainMenusCreateBoxChild(nButton);
		ptText = MainMenusCreateBoxChild(173);
	}
	else
	{
		ptBox = MainMenusCreateBoxChild(146);
		D2WinSetInputChild(ptBox);
		nButton = fOk != FALSE ? 149 : 147;
		ptButton = MainMenusCreateBoxChild(nButton);
		ptText = MainMenusCreateBoxChild(148);
	}
	D2WinChildSetOnTop(ptBox, TRUE);
	D2WinChildSetOnTop(ptButton, TRUE);
	D2WinChildSetOnTop(ptText, TRUE);
	MainMenusSetBoxText(ptText, pwszText, 0, 0);
	gpfnPending = pfnAfter;
}

void __fastcall MainMenusOkBox(const WORD *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptBox;
	D2WINCONTROL *ptButton;
	D2WINCONTROL *ptText;

	MainMenusDestroyBoxChildren();
	if (sgfCharPalette != FALSE)
	{
		ptBox = MainMenusCreateBoxChild(171);
		D2WinSetInputChild(ptBox);
		ptButton = MainMenusCreateBoxChild(172);
		ptText = MainMenusCreateBoxChild(173);
	}
	else
	{
		ptBox = MainMenusCreateBoxChild(146);
		D2WinSetInputChild(ptBox);
		ptButton = MainMenusCreateBoxChild(149);
		ptText = MainMenusCreateBoxChild(148);
	}
	D2WinChildSetOnTop(ptBox, TRUE);
	D2WinChildSetOnTop(ptButton, TRUE);
	D2WinChildSetOnTop(ptText, TRUE);
	MainMenusSetBoxText(ptText, pwszText, 0, 0);
	gpfnPending = pfnAfter;
}

void __fastcall MainMenusCancelWait(void)
{
	sgfWaitCancelled = TRUE;
}

BOOL __fastcall MainMenusWaitCancelled(void)
{
	return sgfWaitCancelled;
}

static void __fastcall MainMenusFailBox(const WORD *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	MainMenusCancelBox(pwszText, pfnAfter, TRUE);
}

void __fastcall MainMenusMessageBox(const WORD *pwszText, PFNLAUNCHPENDING pfnAfter)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(171);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(174);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(173);
	D2WinChildSetOnTop(ptChild, TRUE);
	MainMenusSetBoxText(ptChild, pwszText, 0, 0);
	gpfnPending = pfnAfter;
}

void __fastcall MainMenusWaitBox(void)
{
	D2WINCONTROL *ptBox;
	D2WINCONTROL *ptButton;
	D2WINCONTROL *ptText;

	MainMenusDestroyBoxChildren();
	gf1002dfb8 = TRUE;
	sgfWaitCancelled = FALSE;
	if (sgfCharPalette)
	{
		ptBox = MainMenusCreateBoxChild(171);
		D2WinSetInputChild(ptBox);
		ptButton = MainMenusCreateBoxChild(174);
		ptText = MainMenusCreateBoxChild(173);
	}
	else
	{
		ptBox = MainMenusCreateBoxChild(146);
		D2WinSetInputChild(ptBox);
		ptButton = MainMenusCreateBoxChild(147);
		ptText = MainMenusCreateBoxChild(148);
	}
	D2WinChildSetOnTop(ptBox, TRUE);
	D2WinChildSetOnTop(ptButton, TRUE);
	D2WinChildSetOnTop(ptText, TRUE);
	D2WinTextBoxAddLineUnicode(ptText, (const WORD *)StrGetStringByIndex(5243));
	gpfnPending = MainMenusCancelWait;
}

BOOL __stdcall MainMenusOnConnectTimer(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;

	gpfnPending = MainMenusCancelWait;
	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(146);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(177);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(178);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddLineUTF(ptChild, "Can't connect to Battle.Net. Try again later.");
	return TRUE;
}

BOOL __stdcall MainMenusOnLoginAgain(_PARAMS *ptMsg)
{
	gpfnPending = MainMenusCancelWait;
	MainMenusDestroyBoxChildren();
	MainMenusOpenLogin();
	return TRUE;
}

DWORD __fastcall MainMenusConnectBox(void)
{
	D2WINCONTROL *ptChild;
	D2WINCONTROL *ptText;

	MainMenusDestroyBoxChildren();
	gf1002dfb8 = TRUE;
	sgfWaitCancelled = FALSE;
	ptChild = MainMenusCreateBoxChild(146);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(176);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptText = MainMenusCreateBoxChild(148);
	D2WinChildSetOnTop(ptText, TRUE);
	MainMenusCreateBoxChild(175);
	return D2WinTextBoxAddLineUnicode(ptText, 	(const WORD *)StrGetStringByIndex(5243));
}

void __fastcall MainMenusCloseBox(void)
{
	int i;

	for (i = 0; i < sgnNumSubChildren; i++)
		D2WinDestroyChild(&sgaptSubChildren[i]);
	sgnNumSubChildren = 0;
}

void __fastcall MainMenusPatchScreen(void)
{
	char szPercent[100];
	D2WINCONTROL *ptChild;
	int nPercent;

	MainMenusBackground();
	MainMenusCreateChild(202);
	sgptPatchBall = MainMenusCreateChild(203);
	D2WinImageSetDrawMode(sgptPatchBall, 3);
	sgptPatchText = MainMenusCreateChild(199);
	nPercent = gptComInt->pfnGetProgress();
	if (nPercent > 100)
		nPercent = 100;
	ptChild = MainMenusCreateChild(200);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5178), 0, 0);
	ptChild = MainMenusCreateChild(198);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5179), 0, 0);
	MainMenusCreateChild(204);
	D2WinImageSetCel(sgptPatchBall, D2WinImageGetCels(sgptPatchBall) * nPercent / 100);
	sprintf(szPercent, "%d%%", nPercent);
	D2WinTextBoxAddColorLineUTF(sgptPatchText, szPercent, 0);
}

void __fastcall MainMenusPatchUpdate(void)
{
	char szPercent[100];
	int nPercent;

	D2WinClearTextBox(sgptPatchText);
	nPercent = gptComInt->pfnGetProgress();
	if (nPercent > 100)
		nPercent = 100;
	D2WinImageSetCel(sgptPatchBall, D2WinImageGetCels(sgptPatchBall) * nPercent / 100);
	sprintf(szPercent, "%d%%", nPercent);
	if (sgptPatchText)
		D2WinTextBoxAddColorLineUTF(sgptPatchText, szPercent, 0);
}

void __fastcall MainMenusPatchReset(void)
{
	sgfPatchCancelled = FALSE;
}

BOOL __fastcall MainMenusPatchCancelled(void)
{
	return sgfPatchCancelled;
}

BOOL __stdcall MainMenusOnPatchCancel(_PARAMS *ptMsg)
{
	gptComInt->pfnCancelDownload();
	sgfPatchCancelled = TRUE;
	MainMenusOpen();
	return TRUE;
}

void __fastcall MainMenusOpen(void)
{
	char szVersion[32];
	D2WINCONTROL *ptBattleNet;
	D2WINCONTROL *ptOther;
	D2WINCONTROL *ptVersion;
	int nVersion;

	BNetLeave();
	gptParams->szServerIp[0] = 0;
	MainMenusBackground();
	ptBattleNet = MainMenusCreateChild(10);
	sgptGatewayButton = MainMenusCreateChild(11);
	MainMenusShowGateway();
	MainMenusCreateChild(9);
	ptOther = MainMenusCreateChild(12);
	if (D2WinArchiveNeedPlayDisc())
	{
		D2WinChildSetEnabled(ptBattleNet, FALSE);
		D2WinChildSetEnabled(ptOther, FALSE);
		D2WinChildSetEnabled(sgptGatewayButton, FALSE);
	}
	MainMenusCreateChild(13);
	MainMenusCreateChild(14);
	MainMenusCreateChild(15);
	ptVersion = MainMenusCreateChild(201);
#line 2165
	D2ASSERT(gptComInt != NULL);
	nVersion = gptComInt->pfnGetVersion();
	SStrPrintf(szVersion, sizeof(szVersion), "v %d.%02d", nVersion / 100 + 1, nVersion % 100);
	D2WinTextBoxAddColorLineUTF(ptVersion, szVersion, 0);
	if (D2SoundGetOptionsMusic())
		D2SoundSmpMusicSetState(1);
}

void __fastcall MainMenusToCharSel(void)
{
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
}

static BOOL __stdcall MainMenusAccountFilter(D2WINEDITBOX *ptEdit, int nPos, char *pchKey);
static BOOL __stdcall MainMenusPasswordFilter(D2WINEDITBOX *ptEdit, int nPos, char *pchKey);

void __fastcall MainMenusOpenLogin(void)
{
	char szLast[1024];
	D2WINCONTROL *ptChild;
	BOOL fConnected;

	gf1002dfb8 = TRUE;
	fConnected = gptComInt->pfnIsConnected();
	if (fConnected)
	{
		if (BNetLoggedIn())
		{
			BNetLeave();
			fConnected = FALSE;
		}
	}
	if (!fConnected)
	{
		MainMenusOpen();
		if (!BNetConnect())
			return;
	}
	sgptLoginAccount = NULL;
	sgptLoginPassword = NULL;
	sgptLoginPasswordAgain = NULL;
	sgptLoginOk = NULL;
	sgptLoginTerms = NULL;
	MainMenusBackground();
	MainMenusCreateChild(16);
	MainMenusCreateChild(17);
	ptChild = MainMenusCreateChild(21);
	D2WinTextBoxAddLineUnicode(ptChild, 	(const WORD *)StrGetStringByIndex(5224));
	ptChild = MainMenusCreateChild(22);
	D2WinTextBoxAddLineUnicode(ptChild, 	(const WORD *)StrGetStringByIndex(5225));
	ptChild = MainMenusCreateChild(26);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5204), 0, 0);
	ptChild = MainMenusCreateChild(27);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5205), 0, 0);
	sgptLoginAccount = MainMenusCreateChild(28);
	D2WinEditBoxSetMaxLength(sgptLoginAccount, 16);
	D2WinEditBoxSetKeyPostProc(sgptLoginAccount, MainMenusOnLoginChange);
	D2WinEditBoxSetKeyProc(sgptLoginAccount, MainMenusAccountFilter);
	sgptLoginPassword = MainMenusCreateChild(29);
	D2WinEditBoxSetMaxLength(sgptLoginPassword, 13);
	D2WinEditBoxSetKeyPostProc(sgptLoginPassword, MainMenusOnLoginChange);
	D2WinEditBoxSetKeyProc(sgptLoginPassword, MainMenusPasswordFilter);
	if (SRegLoadString("Diablo II", "Last BNet", 0, szLast, sizeof(szLast)))
	{
		D2WinEditBoxSetStringUTF(sgptLoginAccount, szLast);
		D2WinSetKeyFocus(sgptLoginPassword);
	}
	else
		D2WinSetKeyFocus(sgptLoginAccount);
	D2WinEditBoxSetTabNext(sgptLoginAccount, sgptLoginPassword);
	D2WinEditBoxSetTabNext(sgptLoginPassword, sgptLoginAccount);
	MainMenusCreateChild(30);
	MainMenusCreateChild(31);
	ptChild = MainMenusCreateChild(32);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(10060), 1, 0);
	sgptLoginOk = MainMenusCreateChild(33);
	sgptLoginTerms = MainMenusCreateChild(34);
	MainMenusCreateChild(35);
	MainMenusLoginCheck();
	if (D2SoundGetOptionsMusic())
		D2SoundSmpMusicSetState(1);
}

BOOL __stdcall MainMenusAccountFilter(D2WINEDITBOX *ptEdit, int nPos, char *pchKey)
{
	char ch;

	ch = *pchKey;
	switch (ch)
	{
	case '"':
	case '#':
	case '%':
	case '*':
	case ',':
	case '/':
	case '<':
	case '>':
	case '?':
	case '\\':
		return FALSE;
	default:
		if (ch <= ' ')
			return FALSE;
		return ch < 127;
	}
}

BOOL __stdcall MainMenusOnTcpIpTimer(_PARAMS *ptMsg)
{
	const char *pszAddress;
	BOOL fNetwork;

	pszAddress = SafesockGetLocalAddress();
	D2WinClearTextBox(sgptTcpIpAddress);
	if (strcmp(pszAddress, "127.0.0.1") == 0)
	{
		D2WinTextBoxAddLineUnicode(sgptTcpIpAddress, 	(const WORD *)StrGetStringByIndex(5124));
		D2WinChildSetEnabled(sgptTcpIpHost, FALSE);
		D2WinChildSetEnabled(sgptTcpIpJoin, FALSE);
		fNetwork = FALSE;
	}
	else
	{
		D2WinTextBoxAddLineUTF(sgptTcpIpAddress, pszAddress);
		D2WinChildSetEnabled(sgptTcpIpHost, TRUE);
		D2WinChildSetEnabled(sgptTcpIpJoin, TRUE);
		fNetwork = TRUE;
	}
	D2WinChildSetEnabled(sgptTcpIpLabel, fNetwork);
	return TRUE;
}

void __fastcall MainMenusOpenTcpIp(void)
{
	D2WINCONTROL *ptChild;

	gf1002dfb8 = TRUE;
	BNetLeave();
	MainMenusClear();
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	MainMenusCreateChild(182);
	ptChild = MainMenusCreateChild(183);
	D2WinTextBoxAddLineUnicode(ptChild, 	(const WORD *)StrGetStringByIndex(5117));
	sgptTcpIpLabel = MainMenusCreateChild(184);
	D2WinTextBoxAddLineUnicode(sgptTcpIpLabel, 	(const WORD *)StrGetStringByIndex(5121));
	sgptTcpIpHost = MainMenusCreateChild(186);
	sgptTcpIpJoin = MainMenusCreateChild(187);
	sgptTcpIpHostHelp = MainMenusCreateChild(188);
	D2WinTextBoxAddLineUnicode(sgptTcpIpHostHelp, 	(const WORD *)StrGetStringByIndex(5122));
	sgptTcpIpJoinHelp = MainMenusCreateChild(189);
	D2WinTextBoxAddLineUnicode(sgptTcpIpJoinHelp, 	(const WORD *)StrGetStringByIndex(5123));
	D2WinChildSetVisible(sgptTcpIpHostHelp, FALSE);
	D2WinChildSetVisible(sgptTcpIpJoinHelp, FALSE);
	ptChild = MainMenusCreateChild(190);
	D2WinSetEscapeButton(ptChild);
	sgptTcpIpTimer = MainMenusCreateChild(191);
	D2WinTimerDisableKey(sgptTcpIpTimer);
	D2WinTimerSetPeriodic(sgptTcpIpTimer);
	sgptTcpIpAddress = MainMenusCreateChild(185);
	MainMenusTcpIpShowAddress();
}

static void __fastcall MainMenusTcpIpShowAddress(void)
{
	const char *pszAddress;

	pszAddress = SafesockGetLocalAddress();
	D2WinClearTextBox(sgptTcpIpAddress);
	if (strcmp(pszAddress, "127.0.0.1") == 0)
	{
		D2WinTextBoxAddLineUnicode(sgptTcpIpAddress, 	(const WORD *)StrGetStringByIndex(5124));
		D2WinChildSetEnabled(sgptTcpIpHost, FALSE);
		D2WinChildSetEnabled(sgptTcpIpJoin, FALSE);
		D2WinChildSetEnabled(sgptTcpIpLabel, FALSE);
		return;
	}
	D2WinTextBoxAddLineUTF(sgptTcpIpAddress, pszAddress);
	D2WinChildSetEnabled(sgptTcpIpHost, TRUE);
	D2WinChildSetEnabled(sgptTcpIpJoin, TRUE);
	D2WinChildSetEnabled(sgptTcpIpLabel, TRUE);
}

BOOL __stdcall MainMenusOnHostHover(_PARAMS *ptMsg)
{
	if (ptMsg->dwLParam)
		D2WinChildSetVisible(sgptTcpIpHostHelp, TRUE);
	else
		D2WinChildSetVisible(sgptTcpIpHostHelp, FALSE);
	return TRUE;
}

BOOL __stdcall MainMenusOnJoinHover(_PARAMS *ptMsg)
{
	if (ptMsg->dwLParam)
		D2WinChildSetVisible(sgptTcpIpJoinHelp, TRUE);
	else
		D2WinChildSetVisible(sgptTcpIpJoinHelp, FALSE);
	return TRUE;
}

void __fastcall MainMenusOpenNewAccount(void)
{
	D2WINCONTROL *ptChild;
	const char *pszAccount;
	const char *pszPassword;

	MainMenusBackground();
	MainMenusCreateChild(16);
	MainMenusCreateChild(17);
	MainMenusCreateChild(18);
	ptChild = MainMenusCreateChild(21);
	D2WinTextBoxAddLineUnicode(ptChild, 	(const WORD *)StrGetStringByIndex(5224));
	ptChild = MainMenusCreateChild(22);
	D2WinTextBoxAddLineUnicode(ptChild, 	(const WORD *)StrGetStringByIndex(5225));
	ptChild = MainMenusCreateChild(23);
	D2WinTextBoxAddLineUnicode(ptChild, 	(const WORD *)StrGetStringByIndex(5226));
	ptChild = MainMenusCreateChild(26);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5222), 0, 0);
	ptChild = MainMenusCreateChild(27);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5223), 0, 0);
	sgptLoginAccount = MainMenusCreateChild(66);
	pszAccount = BNET_ACCOUNT(gptParams);
	D2WinEditBoxSetKeyProc(sgptLoginAccount, MainMenusNewAccountFilter);
	D2WinEditBoxSetMaxLength(sgptLoginAccount, 16);
	D2WinEditBoxSetStringUTF(sgptLoginAccount, pszAccount);
	pszPassword = BNET_PASSWORD(gptParams);
	sgptLoginPassword = MainMenusCreateChild(67);
	D2WinEditBoxSetKeyProc(sgptLoginPassword, MainMenusPasswordFilter);
	D2WinEditBoxSetMaxLength(sgptLoginPassword, 13);
	D2WinEditBoxSetStringUTF(sgptLoginPassword, pszPassword);
	sgptLoginPasswordAgain = MainMenusCreateChild(68);
	D2WinEditBoxSetMaxLength(sgptLoginPasswordAgain, 13);
	if (*pszAccount)
	{ if (*pszPassword)
		D2WinSetKeyFocus(sgptLoginPasswordAgain);
	else
		D2WinSetKeyFocus(sgptLoginPassword); }
	else D2WinSetKeyFocus(sgptLoginAccount);
	D2WinEditBoxSetTabNext(sgptLoginAccount, sgptLoginPassword);
	D2WinEditBoxSetTabNext(sgptLoginPassword, sgptLoginPasswordAgain);
	D2WinEditBoxSetTabNext(sgptLoginPasswordAgain, sgptLoginAccount);
	MainMenusCreateChild(69);
	MainMenusCreateChild(70);
}

static BOOL __stdcall MainMenusNewAccountFilter(D2WINEDITBOX *ptEdit, int nPos, char *pchKey)
{
	char ch;

	ch = *pchKey;
	switch (ch)
	{
	case '"':
	case '#':
	case '%':
	case '*':
	case ',':
	case '/':
	case '<':
	case '>':
	case '?':
	case '\\':
		return FALSE;
	default:
		if (ch <= ' ')
			return FALSE;
		return ch < 127;
	}
}

static BOOL __stdcall MainMenusPasswordFilter(D2WINEDITBOX *ptEdit, int nPos, char *pchKey)
{
	return TRUE;
}

static void __fastcall MainMenusSkyStill(void)
{
	D2WINCONTROL *ptChild;

	MainMenusClear();
	ptChild = MainMenusCreateChild(6);
	D2WinAnimImageSetAnimate(ptChild, 0);
	ptChild = MainMenusCreateChild(7);
	D2WinAnimImageSetAnimate(ptChild, 0);
	MainMenusCreateChild(8);
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
}

BOOL __fastcall MainMenusOpenTerms(void)
{
	char szLanguage[128];
	char szPath[128];
	D2WINCONTROL *ptChild;
	D2WINCONTROL *ptText;
	HANDLE hFile;
	BYTE *pbFile;
	Unicode *pwszText;
	Unicode *pwszFree;
	DWORD dwSize;
	DWORD dwRead;
	int nCount;
	int nPos;
	int nStart;
	int nLen;
	int i;
	const WORD *pwszError;

	sgfPatchCancelled = FALSE;
	MainMenusConnectBox();
	StrGetLanguageName(szLanguage, 2);
	SStrCopy(szPath, "tos-unicode_", sizeof(szPath));
	SStrAppend(szPath, szLanguage, sizeof(szPath));
	SStrAppend(szPath, ".txt", sizeof(szPath));
	gptComInt->pfnDownloadPatch(szPath, strlen(szPath));
	D2WinLoop(MainMenusTermsLoop);
	if (sgfPatchCancelled)
	{
		MainMenusDestroyBoxChildren();
		return FALSE;
	}
	if (!gptComInt->pfnIsConnected())
		goto failed;
	MainMenusDestroyBoxChildren();
	MainMenusSkyStill();
	MainMenusCreateChild(59);
	ptText = MainMenusCreateChild(60);
	hFile = SafesockCreateFile(szPath, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, 0);
	if (hFile == INVALID_HANDLE_VALUE)
	{
failed:
		pwszError = (const WORD *)StrGetStringByIndex(5347);
		MainMenusCancelBox(pwszError, MainMenusOpen, TRUE);
		return FALSE;
	}
	dwSize = GetFileSize(hFile, NULL);
#line 2709
	pbFile = (BYTE *)D2ALLOC2(dwSize);
	pwszFree = (Unicode *)pbFile;
	SafesockReadFile(hFile, pbFile, dwSize, &dwRead, 0);
	SafesockCloseHandle(hFile);
	SafesockDeleteFile(szPath);
	pwszText = NULL;
	if (dwSize == dwRead && dwSize > 2)
	{
		if (*(WORD *)pbFile == 65279)
		{
			pwszText = (Unicode *)(pbFile + 2);
			nCount = (dwSize - 2) / 2;
		}
		else if (*(WORD *)pbFile == 65534)
		{
			DWORD dwSwap;

			pwszText = (Unicode *)(pbFile + 2);
			nCount = (dwSize - 2) / 2;
			for (dwSwap = 0; dwSwap < nCount; dwSwap++)
				pwszText[dwSwap] = MAKEWORD(HIBYTE(pwszText[dwSwap]), LOBYTE(pwszText[dwSwap]));
		}
		else
		{
#line 2739
			pwszText = (Unicode *)D2ALLOC2(dwSize * 2 + 1);
			Unicode::win2Unicode(pwszText, (const char *)pbFile, dwSize);
			D2FREE2(pbFile);
			pwszFree = pwszText;
			nCount = dwSize;
		}
	}
	else
		nCount = 0;
	nPos = 0;
	nStart = 0;
	while (nPos < nCount)
	{
		Unicode wszLine[200];
		Unicode *pwsz;
		int nChars;

		memset(wszLine, 0, sizeof(wszLine));
		nChars = 0;
		pwsz = &pwszText[nPos];
		while (1)
		{
			if (nPos >= nCount)
				break;
			if (*pwsz == '\r' || *pwsz == '\n')
			{
				nPos++;
				wszLine[nChars] = ' ';
				pwsz++;
				nChars = 200;
			}
			else if (*pwsz != '\t')
			{
				wszLine[nChars++] = *pwsz;
				nPos++;
				pwsz++;
			}
			else
			{
				nPos++;
				pwsz++;
				wszLine[nChars++] = ' ';
			}
			if ((int)D2WinOrdinal10114((const WORD *)wszLine) > 540)
			{
				nChars = Unicode::strlen(wszLine);
				while (nChars > 1 && !Unicode::isLineBreak(&pwszText[nStart], nChars))
					nChars--;
				wszLine[nChars] = 0;
				nPos = nChars + nStart;
				if (nChars && wszLine[nChars - 1] == ' ')
					wszLine[nChars - 1] = 0;
				break;
			}
			if (nChars >= 200)
				break;
		}
		nLen = Unicode::strlen(wszLine);
		for (i = 0; i < nLen; i++)
		{
			if (wszLine[i] != ' ')
			{
				D2WinTextBoxAddColorLineUnicode(ptText, wszLine, 0, 0);
				break;
			}
		}
		nStart = nPos;
	}
#line 2812
	D2FREE2(pwszFree);
	D2WinTextBoxSetTop(ptText, 0);
	MainMenusCreateChild(61);
	MainMenusCreateChild(62);
	ptChild = MainMenusCreateChild(63);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5180), 0, 0);
	MainMenusCreateChild(64);
	MainMenusCreateChild(65);
	return TRUE;
}

BOOL __stdcall MainMenusTermsLoop(DWORD dwArg)
{
	if (gptComInt->pfnGetProgress() == 101 || sgfPatchCancelled)
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnTermsAgree(_PARAMS *ptMsg)
{
	if (sgfTermsForNewAccount == FALSE)
		MainMenusOpenLogin();
	else
		MainMenusOpenNewAccount();
	sgfTermsForNewAccount = TRUE;
	return TRUE;
}

BOOL __stdcall MainMenusOnTermsUp(_PARAMS *ptMsg)
{
	D2WINCONTROL *hChild;
	int nTop;
	int i;

	hChild = NULL;
	for (i = 0; i <= sgnNumChildren; i++)
	{
		hChild = sgaptChildren[i];
		if ((DWORD)D2WinDereference(hChild) == 4)
			break;
	}
#line 2875
	D2ASSERT(hChild != NULL);
	nTop = D2WinTextBoxGetTop(hChild);
	if (nTop > 0)
		D2WinTextBoxSetTop(hChild, nTop - 1);
	return TRUE;
}

BOOL __stdcall MainMenusOnTermsDown(_PARAMS *ptMsg)
{
	D2WINCONTROL *hChild;
	int i;

	hChild = NULL;
	for (i = 0; i <= sgnNumChildren; i++)
	{
		hChild = sgaptChildren[i];
		if ((DWORD)D2WinDereference(hChild) == 4)
			break;
	}
#line 2898
	D2ASSERT(hChild != NULL);
	DWORD dwTop = D2WinTextBoxGetTop(hChild);
	D2WinTextBoxSetTop(hChild, (DWORD)dwTop + 1);
	return TRUE;
}

void __fastcall MainMenusOpenClassSelectOld(void)
{
	D2WINCONTROL *ptChild;

	MainMenusClear();
	MainMenusLoadPalette(gszPaletteCharDat, gszPaletteCharPl2);
	MainMenusCreateBoxChild(123);
	ptChild = MainMenusCreateBoxChild(120);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5127), 0, 0);
	MainMenusCreateBoxChild(127);
	MainMenusCreateBoxChild(126);
	MainMenusCreateBoxChild(125);
	MainMenusCreateBoxChild(128);
	MainMenusCreateBoxChild(129);
	MainMenusCreateBoxChild(124);
}

void __fastcall MainMenusOpenHardcore(void)
{
	D2WINCONTROL *ptChild;

	ptChild = MainMenusCreateBoxChild(138);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(139);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(140);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(141);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5303), 0, 0);
}

BOOL __stdcall MainMenusOnHardcoreOk(_PARAMS *ptMsg)
{
	if (geMode == LAUNCHMODE_OPENBATTLENET)
	{
		D2MCPClose();
		SaveLoadSetExtraFlag(FALSE);
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName, NULL);
		gptParams->bConnectMode = 4;
		sgnResult = 3;
		gptParams->dwGameFlags = 2052;
		gptParams->szRealm[0] = 0;
		gptParams->szCharRealm[0] = 0;
		D2WinQuitLoop();
		return TRUE;
	}
	if (geMode == LAUNCHMODE_SINGLE)
	{
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName, NULL);
		gptParams->bConnectMode = 1;
		gptParams->dwGameType = 0;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		sgnResult = 1;
		D2WinQuitLoop();
		return TRUE;
	}
	if (geMode == LAUNCHMODE_TCPIP)
	{
		SaveLoadSetExtraFlag(FALSE);
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName, NULL);
		gptParams->bConnectMode = 3;
		sgnResult = 1;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		D2WinQuitLoop();
		return TRUE;
	}
	if (geMode == LAUNCHMODE_BATTLENET)
		MainMenusCreateOnRealm();
	return TRUE;
}

BOOL __stdcall MainMenusOnHardcoreCancel(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __stdcall MainMenusOnNewCharOk(_PARAMS *ptMsg)
{
	char szPath[1024];
	DWORD dwSectorsPerCluster;
	DWORD dwBytesPerSector;
	DWORD dwFreeClusters;
	DWORD dwClusters;
	DWORD i;

	if (D2WinChildGetEnabled(sgptNewCharOk))
	{
		SafesockGetSavePath(szPath, 1024);
		for (i = 0; i < 1024; i++)
		{
			if (szPath[i] == '\\')
			{
				szPath[i + 1] = 0;
				break;
			}
		}
		dwSectorsPerCluster = 0;
		dwBytesPerSector = 0;
		dwFreeClusters = 0;
		dwClusters = 0;
		GetDiskFreeSpaceA(szPath, &dwSectorsPerCluster, &dwBytesPerSector, &dwFreeClusters, &dwClusters);
		if (dwBytesPerSector * dwFreeClusters * dwSectorsPerCluster < 5000)
		{
			MainMenusMessageBox((const WORD *)StrGetStringByIndex(5149), MainMenusToCharSel);
			return TRUE;
		}
		D2WinChildSetEnabled(sgptNewCharOk, FALSE);
		MainMenusNewChar();
	}
	return TRUE;
}

void __fastcall MainMenusOpenClassSelect(void)
{
	D2WINCONTROL *ptChild;

	MainMenusLoadClassCels();
	MainMenusClear();
	sgnClassHover = LAUNCHCLASS_NONE;
	sgnClass = LAUNCHCLASS_NONE;
	gptParams->wCharFlags = 0;
	MainMenusLoadPalette(gszPaletteCharDat, gszPaletteCharPl2);
	MainMenusCreateChild(123);
	sgptClassName = MainMenusCreateChild(130);
	sgptClassText = MainMenusCreateChild(131);
	ptChild = MainMenusCreateChild(120);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5127), 0, 0);
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		sgptClassNote = MainMenusCreateChild(132);
		D2WinTextBoxSetLineSpacing(sgptClassNote, -6, 0);
		D2WinTextBoxAddColorLineUnicode(sgptClassNote, (const WORD *)StrGetStringByIndex(5276), 1, 0);
		D2WinTextBoxAddColorLineUnicode(sgptClassNote, (const WORD *)StrGetStringByIndex(5277), 1, 0);
	}
	ptChild = MainMenusCreateChild(121);
	D2WinSetEscapeButton(ptChild);
	sgptNameBox = MainMenusCreateChild(133);
	sgptNameLabel = MainMenusCreateChild(134);
	D2WinTextBoxAddColorLineUnicode(sgptNameLabel, (const WORD *)StrGetStringByIndex(5125), 4, 0);
	sgptHardcoreLabel = MainMenusCreateChild(135);
	D2WinTextBoxAddColorLineUnicode(sgptHardcoreLabel, (const WORD *)StrGetStringByIndex(5126), 4, 0);
	sgptHardcoreBox = MainMenusCreateChild(136);
	sgptNameEdit = MainMenusCreateChild(137);
	D2WinEditBoxSetMaxLength(sgptNameEdit, 16);
	D2WinEditBoxSetKeyProc(sgptNameEdit, MainMenusNameFilter);
	D2WinEditBoxSetKeyPostProc(sgptNameEdit, MainMenusOnNameChange);
	sgptNewCharOk = MainMenusCreateChild(122);
	if (!gfHardcoreAvailable)
	{
		D2WinChildSetEnabled(sgptHardcoreBox, FALSE);
		D2WinChildSetEnabled(sgptHardcoreLabel, FALSE);
	}
	D2WinChildSetVisible(sgptNameBox, FALSE);
	D2WinChildSetVisible(sgptNameLabel, FALSE);
	D2WinChildSetVisible(sgptHardcoreLabel, FALSE);
	D2WinChildSetVisible(sgptHardcoreBox, FALSE);
	D2WinChildSetVisible(sgptNameEdit, FALSE);
	D2WinChildSetVisible(sgptNewCharOk, FALSE);
	sgaptHero[0] = MainMenusCreateChild(127);
	sgaptHero[1] = MainMenusCreateChild(126);
	sgaptHero[2] = MainMenusCreateChild(125);
	sgaptHero[3] = MainMenusCreateChild(128);
	sgaptHero[4] = MainMenusCreateChild(129);
	MainMenusCreateChild(124);
	MainMenusNameCheck();
}

static BOOL __stdcall MainMenusNameFilter(D2WINEDITBOX *ptEdit, int nPos, char *pchKey)
{
	char szName[32];
	int i;
	char ch;

	ch = *pchKey;
	if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))
		return TRUE;
	if (ch != '-' && ch != '_')
		return FALSE;
	if (nPos)
	{
		DWORD dwEdit = (DWORD)D2WinEditBoxGetString(ptEdit);
		(void)D2LangUnicodetoUtf(szName, dwEdit, 32);
		for (i = 0; szName[i]; i++)
		{
			if (szName[i] == '-' || szName[i] == '_')
				return FALSE; }
		return TRUE; }
	return FALSE;
}

static BOOL __stdcall MainMenusOnNameChange(DWORD dwZero)
{
	char szName[32];
	const WORD *pwszName;
	BOOL fUsable;
	int nLength;

	pwszName = D2WinEditBoxGetString(sgptNameEdit);
	fUsable = FALSE;
	if (pwszName)
	{
		nLength = Unicode::strlen(pwszName);
		(void)D2LangUnicodetoUtf(szName, pwszName, 32);
		if (nLength >= 2 && nLength < 16 && szName[nLength - 1] != '_' && szName[0] != '_' && szName[nLength - 1] != '-' && szName[0] != '-')
			fUsable = TRUE;
	}
	D2WinChildSetEnabled(sgptNewCharOk, fUsable);
	return TRUE;
}

static void __fastcall MainMenusNameCheck(void)
{
	char szName[32];
	const WORD *pwszName;
	BOOL fUsable;
	int nLength;

	pwszName = D2WinEditBoxGetString(sgptNameEdit);
	fUsable = FALSE;
	if (pwszName)
	{
		nLength = Unicode::strlen(pwszName);
		(void)D2LangUnicodetoUtf(szName, pwszName, 32);
		if (nLength >= 2 && nLength < 16 && szName[nLength - 1] != '_' && szName[0] != '_' && szName[nLength - 1] != '-' && szName[0] != '-')
			fUsable = TRUE;
	}
	D2WinChildSetEnabled(sgptNewCharOk, fUsable);
}

static BOOL __stdcall MainMenusOnLoginChange(DWORD dwZero)
{
	const WORD *pwszAccount;
	const WORD *pwszPassword;
	BOOL fUsable;
	int nAccount;
	int nPassword;

	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	pwszPassword = D2WinEditBoxGetString(sgptLoginPassword);
	fUsable = FALSE;
	if (pwszAccount && pwszPassword)
	{
		nAccount = Unicode::strlen(pwszAccount);
		nPassword = Unicode::strlen(pwszPassword);
		if (nAccount >= 1 && nAccount <= 16 && nPassword >= 1 && nPassword <= 13)
			fUsable = TRUE;
	}
	if (sgptLoginOk)
		D2WinChildSetEnabled(sgptLoginOk, fUsable);
	if (sgptLoginTerms)
		D2WinChildSetEnabled(sgptLoginTerms, TRUE);
	return TRUE;
}

static void __fastcall MainMenusLoginCheck(void)
{
	const WORD *pwszAccount;
	const WORD *pwszPassword;
	BOOL fUsable;
	int nAccount;
	int nPassword;

	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	pwszPassword = D2WinEditBoxGetString(sgptLoginPassword);
	fUsable = FALSE;
	if (pwszAccount && pwszPassword)
	{
		nAccount = Unicode::strlen(pwszAccount);
		nPassword = Unicode::strlen(pwszPassword);
		if (nAccount >= 1 && nAccount <= 16 && nPassword >= 1 && nPassword <= 13)
			fUsable = TRUE;
	}
	if (sgptLoginOk)
		D2WinChildSetEnabled(sgptLoginOk, fUsable);
	if (sgptLoginTerms)
		D2WinChildSetEnabled(sgptLoginTerms, TRUE);
}

BOOL __stdcall MainMenusOnHardcoreBox(_PARAMS *ptMsg)
{
	gptParams->wCharFlags ^= 4;
	return TRUE;
}

BOOL __stdcall MainMenusOnHero(_PARAMS *ptMsg)
{
	int eState;
	int nPrevious;
	int nClass;
	BYTE bClass;
	int i;

	eState = D2WinAnimImageGetState(ptMsg->window);
	for (i = 0; i < 5; i++)
	{
		if (!D2WinAnimImageDeselect(sgaptHero[i]))
			return FALSE;
	}
	nPrevious = sgnClass;
	nClass = LAUNCHCLASS_NONE;
	sgnClass = LAUNCHCLASS_NONE;
	if (nPrevious != LAUNCHCLASS_NONE)
	{
		D2SoundFastFadeAll();
		switch (nPrevious)
		{
		case LAUNCHCLASS_AMAZON:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\amazon deselect.wav");
			break;
		case LAUNCHCLASS_BARBARIAN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\barbarian deselect.wav");
			break;
		case LAUNCHCLASS_PALADIN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\paladin deselect.wav");
			break;
		case LAUNCHCLASS_NECROMANCER:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\necromancer deselect.wav");
			break;
		case LAUNCHCLASS_SORCERESS:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\sorceress deselect.wav");
			break;
		}
	}
	if (ptMsg->window == sgaptHero[0])
	{
		nClass = LAUNCHCLASS_BARBARIAN;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4007, 5130);
	}
	else if (ptMsg->window == sgaptHero[1])
	{
		nClass = LAUNCHCLASS_NECROMANCER;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4009, 5129);
	}
	else if (ptMsg->window == sgaptHero[2])
	{
		nClass = LAUNCHCLASS_AMAZON;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4011, 5128);
	}
	else if (ptMsg->window == sgaptHero[3])
	{
		nClass = LAUNCHCLASS_SORCERESS;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4010, 5131);
	}
	else if (ptMsg->window == sgaptHero[4])
	{
		nClass = LAUNCHCLASS_PALADIN;
		if (sgnClass == LAUNCHCLASS_NONE)
			MainMenusClassDescribe(ptMsg->dwLParam, nClass, 4008, 5132);
	}
	if (nClass != nPrevious && eState == ANIMSTATE_OVER)
	{
		switch (nClass)
		{
		case LAUNCHCLASS_AMAZON:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\amazon select.wav");
			break;
		case LAUNCHCLASS_BARBARIAN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\barbarian select.wav");
			break;
		case LAUNCHCLASS_PALADIN:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\paladin select.wav");
			break;
		case LAUNCHCLASS_NECROMANCER:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\necromancer select.wav");
			break;
		case LAUNCHCLASS_SORCERESS:
			D2SoundFastPlay("data\\global\\sfx\\cursor\\intro\\sorceress select.wav");
			break;
		}
	}
	if (nClass != nPrevious && eState != ANIMSTATE_SELECTING && eState != ANIMSTATE_SELECTED && eState != ANIMSTATE_DESELECTING)
		sgnClass = nClass;
	bClass = (BYTE)sgnClass;
	gptParams->bClass = bClass;
	gptParams->bAmazon = 0;
	gptParams->bBarbarian = 0;
	gptParams->bNecromancer = 0;
	gptParams->bPaladin = 0;
	gptParams->bSorceress = 0;
	if (bClass == LAUNCHCLASS_AMAZON)
		gptParams->bAmazon = 1;
	else if (bClass == LAUNCHCLASS_BARBARIAN)
		gptParams->bBarbarian = 1;
	else if (bClass == LAUNCHCLASS_NECROMANCER)
		gptParams->bNecromancer = 1;
	else if (bClass == LAUNCHCLASS_PALADIN)
		gptParams->bPaladin = 1;
	else if (bClass == LAUNCHCLASS_SORCERESS)
		gptParams->bSorceress = bClass;
	if (sgnClass == LAUNCHCLASS_NONE && eState != ANIMSTATE_OVER)
	{
		D2WinChildSetVisible(sgptNameBox, FALSE);
		D2WinChildSetVisible(sgptNameLabel, FALSE);
		D2WinChildSetVisible(sgptHardcoreLabel, FALSE);
		D2WinChildSetVisible(sgptHardcoreBox, FALSE);
		D2WinChildSetVisible(sgptNameEdit, FALSE);
		D2WinChildSetVisible(sgptNewCharOk, FALSE);
		D2WinSetKeyFocus(0);
		if (geMode == LAUNCHMODE_BATTLENET)
			D2WinChildSetVisible(sgptClassNote, TRUE);
	}
	else
	{
		D2WinChildSetVisible(sgptNameBox, TRUE);
		D2WinChildSetVisible(sgptNameLabel, TRUE);
		if (gfHardcoreAvailable)
		{
			D2WinChildSetVisible(sgptHardcoreLabel, TRUE);
			D2WinChildSetVisible(sgptHardcoreBox, TRUE);
		}
		D2WinChildSetVisible(sgptNameEdit, TRUE);
		D2WinSetKeyFocus(sgptNameEdit);
		D2WinChildSetVisible(sgptNewCharOk, TRUE);
		if (geMode == LAUNCHMODE_BATTLENET)
			D2WinChildSetVisible(sgptClassNote, FALSE);
	}
	return TRUE;
}

BOOL __fastcall MainMenusClassDescribe(BOOL fOver, int nClass, int nNameString, int nTextString)
{
	if (sgnClass != LAUNCHCLASS_NONE)
		return TRUE;
	if (fOver)
	{
		D2WinClearTextBox(sgptClassName);
		D2WinTextBoxAddColorLineUnicode(sgptClassName, (const WORD *)StrGetStringByIndex(nNameString), 0, 0);
		D2WinClearTextBox(sgptClassText);
		D2WinTextBoxAddColorLineUnicode(sgptClassText, (const WORD *)StrGetStringByIndex(nTextString), 0, 0);
		sgnClassHover = nClass;
		return TRUE;
	}
	if (sgnClassHover == nClass)
	{
		D2WinClearTextBox(sgptClassName);
		D2WinClearTextBox(sgptClassText);
	}
	return TRUE;
}

BOOL __stdcall MainMenusOnHoverSorceress(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_SORCERESS, 4010, 5131);
}

BOOL __stdcall MainMenusOnHoverAmazon(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_AMAZON, 4011, 5128);
}

BOOL __stdcall MainMenusOnHoverNecromancer(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_NECROMANCER, 4009, 5129);
}

BOOL __stdcall MainMenusOnHoverBarbarian(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_BARBARIAN, 4007, 5130);
}

BOOL __stdcall MainMenusOnHoverPaladin(_PARAMS *ptMsg)
{
	return MainMenusClassDescribe(ptMsg->dwLParam, LAUNCHCLASS_PALADIN, 4008, 5132);
}

void __cdecl MainMenusQuit(void)
{
	sgnResult = 0;
}

static __inline void MainMenusAddShard(D2LAUNCHSHARD *ptShard)
{
	int i;

#line 3871
	D2ASSERT(sgptShardArray);
	for (i = 0; i < sgnShardListSize; i++)
	{
		if (!sgptShardArray[i])
		{
			sgptShardArray[i] = ptShard;
			break;
		}
	}
}

BOOL __fastcall MainMenusFreeShards(void)
{
	int i;

	if (sgptShardArray)
	{
		for (i = 0; i < sgnShardListSize; i++)
		{
			if (sgptShardArray[i])
			{
#line 3897
				D2ASSERT(sgptShardArray[i]->pszDescription);
				D2FREE2(sgptShardArray[i]->pszDescription);
#line 3899
				D2ASSERT(sgptShardArray[i]->pszName);
				D2FREE2(sgptShardArray[i]->pszName);
#line 3902
				D2FREE2(sgptShardArray[i]);
			}
		}
#line 3905
		D2FREE2(sgptShardArray);
		sgptShardArray = NULL;
	}
	return TRUE;
}

int __cdecl MainMenusCompareShards(const void *pvFirst, const void *pvSecond)
{
	return strcmp((*(D2LAUNCHSHARD * const *)pvFirst)->pszName, (*(D2LAUNCHSHARD * const *)pvSecond)->pszName);
}

int __fastcall MainMenusGetShardCount(void)
{
	return sgnShardListSize;
}

const char * __fastcall MainMenusGetShardName(int index)
{
#line 3932
	D2ASSERT(sgptShardArray[index]);
	return sgptShardArray[index]->pszName;
}

/* Nothing calls it: 1.14d's Windows file keeps it as an uncalled copy (0x430b80), and the lines of its neighbours leave room for it here. */
const char * __fastcall MainMenusGetShardDescription(int index)
{
#line 3938
	D2ASSERT(sgptShardArray[index]);
	return sgptShardArray[index]->pszDescription;
}

void __fastcall MainMenusLoadShards(void)
{
	const D2LAUNCHSHARDINFO *ptInfo;
	D2LAUNCHSHARD *ptShard;
	const char *pb;
	int nCount;
	int nSize;
	int i;

	MainMenusWaitBox();
	D2WinLoop(MainMenusLoopOnce);
	if (gptComInt)
		sgptRealmList = gptComInt->pfnRequestRealmList(NULL);
	MainMenusDestroyBoxChildren();
	if (!sgptRealmList)
	{
		sgnShardListSize = -1;
		return;
	}
	sgnShardListSize = sgptRealmList->nCount;
#line 3969
	D2ASSERT(sgnShardListSize < 512);
	pb = sgptRealmList->abEntries;
	MainMenusFreeShards();
	nCount = MainMenusGetShardCount();
	if (!nCount)
		return;
	nSize = nCount * sizeof(D2LAUNCHSHARD *);
#line 3980
	sgptShardArray = (D2LAUNCHSHARD **)D2ALLOC2(nSize);
	memset(sgptShardArray, 0, nSize);
	for (i = 0; i < nCount; i++)
	{
#line 3986
		ptShard = (D2LAUNCHSHARD *)D2ALLOC2(sizeof(D2LAUNCHSHARD));
		ptInfo = (const D2LAUNCHSHARDINFO *)pb;
		pb += sizeof(D2LAUNCHSHARDINFO);
		ptShard->tInfo.adwInfo[1] = ptInfo->adwInfo[1];
		ptShard->tInfo.adwInfo[0] = ptInfo->adwInfo[0];
		ptShard->tInfo.adwInfo[4] = ptInfo->adwInfo[4];
		ptShard->tInfo.adwInfo[2] = ptInfo->adwInfo[2];
		ptShard->tInfo.adwInfo[3] = ptInfo->adwInfo[3];
		ptShard->tInfo.adwInfo[5] = ptInfo->adwInfo[5];
		ptShard->tInfo.adwInfo[6] = ptInfo->adwInfo[6];
		nSize = strlen(pb) + 1;
#line 4000
		ptShard->pszName = (char *)D2ALLOC2(nSize);
		SStrCopy(ptShard->pszName, pb, nSize);
		pb += nSize;
		nSize = strlen(pb) + 1;
#line 4006
		ptShard->pszDescription = (char *)D2ALLOC2(nSize);
		SStrCopy(ptShard->pszDescription, pb, nSize);
		pb += nSize;
		MainMenusAddShard(ptShard);
	}
	qsort(sgptShardArray, sgnShardListSize, sizeof(D2LAUNCHSHARD *), MainMenusCompareShards);
}

BOOL __stdcall MainMenusLoop(DWORD dwArg)
{
	return TRUE;
}

static void __fastcall MainMenusLoadCels(void)
{
	char szPath[260];

	wsprintfA(szPath, "%s\\UI\\FrontEnd\\blizno", "DATA\\GLOBAL");
	sghCelBlizno = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\trademark", "DATA\\GLOBAL");
	sghCelTrademark = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\CURSOR\\ohand", "DATA\\GLOBAL");
	sghCelCursor = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\Diablo2", "DATA\\GLOBAL");
	sghCelDiablo2 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\D2logoBlackLeft", "DATA\\GLOBAL");
	sghCelLogoBlackLeft = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\D2logoFireLeft", "DATA\\GLOBAL");
	sghCelLogoFireLeft = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\D2logoBlackRight", "DATA\\GLOBAL");
	sghCelLogoBlackRight = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\D2logoFireRight", "DATA\\GLOBAL");
	sghCelLogoFireRight = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\TitleScreen", "DATA\\GLOBAL");
	sghCelTitleScreen = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\creditsbckg", "DATA\\GLOBAL");
	sghCelCreditsBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\WideButtonBlank", "DATA\\GLOBAL");
	sghCelWideButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\WideButtonBlank02", "DATA\\GLOBAL");
	sghCelWideButton02 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\NarrowButtonBlank", "DATA\\GLOBAL");
	sghCelNarrowButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\GWListBox", "DATA\\GLOBAL");
	sghCelGWListBox = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\MediumButtonBlank", "DATA\\GLOBAL");
	sghCelMediumButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\ShortButtonBlank", "DATA\\GLOBAL");
	sghCelShortButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\textbox2", "DATA\\GLOBAL");
	sghCelTextBox2 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\3WideButtonBlank", "DATA\\GLOBAL");
	sghCel3WideButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\TermsofUseBckg", "DATA\\GLOBAL");
	sghCelTermsOfUseBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\charselectbckg", "DATA\\GLOBAL");
	ghCelCharSelectBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\DifficultyLevels", "DATA\\GLOBAL");
	sghCelDifficultyLevels = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\CinematicsSelection", "DATA\\GLOBAL");
	sghCelCinematicsSelection = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\charselectbox", "DATA\\GLOBAL");
	sghCelCharSelectBox = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\charselectboxgrey", "DATA\\GLOBAL");
	sghCelCharSelectBoxGrey = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\CreateNewCharImage", "DATA\\GLOBAL");
	sghCelCreateNewChar = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpOK", "DATA\\GLOBAL");
	sghCelPopUpOk = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUp_340x224", "DATA\\GLOBAL");
	sghCelPopUp340x224 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpWide", "DATA\\GLOBAL");
	sghCelPopUpWide = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpLargest", "DATA\\GLOBAL");
	sghCelPopUpLargest = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpOK2", "DATA\\GLOBAL");
	sghCelPopUpOk2 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpOKCancel", "DATA\\GLOBAL");
	sghCelPopUpOkCancel = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\PopUpOKCancel2", "DATA\\GLOBAL");
	sghCelPopUpOkCancel2 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\OkCancelButtonBlank", "DATA\\GLOBAL");
	sghCelOkCancelButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\CancelButtonBlank", "DATA\\GLOBAL");
	sghCelCancelButton = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\selectchararrows", "DATA\\GLOBAL");
	sghCelSelectCharArrows = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\CurRealm", "DATA\\GLOBAL");
	sghCelCurRealm = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\NarrowButtonBlank02", "DATA\\GLOBAL");
	sghCelNarrowButton02 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\CharSelect\\password", "DATA\\GLOBAL");
	sghCelPassword = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\realmbckg", "DATA\\GLOBAL");
	sghCelRealmBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\FRONTEND\\joingamescrollbars", "DATA\\GLOBAL");
	sghCelJoinGameScrollbars = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\tcpipbckg", "DATA\\GLOBAL");
	sghCelTcpIpBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\IPAddressBox", "DATA\\GLOBAL");
	sghCelIpAddressBox = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\downloadpatchbckg", "DATA\\GLOBAL");
	sghCelDownloadPatchBckg = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\FrontEnd\\downloadpatchball2", "DATA\\GLOBAL");
	sghCelDownloadPatchBall = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	D2WinSetCursor(sghCelCursor);
}

int __fastcall MainMenusMain(INIT_PARAMS *ptParams)
{
	BOOL fCharacters;
	BYTE bFirst;

	gptParams = ptParams;
	D2WinCreateParent();
	if (!D2LangStrNewTableArchive(D2WinArchiveGetArchive(), NULL))
	{
#line 4043
		D2ASSERT(0);
	}
	MainMenusLoadCels();
	gptParams->abChannel[0] = 0;
	gptParams->abFirstChannel[0] = 0;
	gptParams->szGameName[0] = 0;
	gptParams->bGamePassword = 0;
	if (geMode != LAUNCHMODE_TCPIP)
		gptParams->szServerIp[0] = 0;
	D2SoundFastInit();
	D2SoundFastLoad("data\\global\\sfx\\cursor\\button.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\amazon select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\amazon deselect.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\barbarian select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\barbarian deselect.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\paladin select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\paladin deselect.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\necromancer select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\necromancer deselect.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\sorceress select.wav");
	D2SoundFastLoad("data\\global\\sfx\\cursor\\intro\\sorceress deselect.wav");
	gptComInt = (D2COMINT *)ptParams->dwComInt;
	bFirst = gptParams->bConnectMode;
	if (bFirst == 2)
	{
		fCharacters = gptComInt->pfnIsConnected();
		if (fCharacters)
		{
			geMode = LAUNCHMODE_BATTLENET;
			D2WinResizeWindow(1);
			CharSelOpen();
		}
		else
		{
			geMode = LAUNCHMODE_BATTLENET;
			D2WinResizeWindow(1);
			MainMenusOpenLogin();
		}
	}
	else if (bFirst == 4)
	{
		fCharacters = gptComInt->pfnIsConnected();
		if (fCharacters)
		{
			geMode = LAUNCHMODE_OPENBATTLENET;
			D2WinResizeWindow(1);
			CharSelOpen();
		}
		else
		{
			geMode = LAUNCHMODE_OPENBATTLENET;
			D2WinResizeWindow(1);
			MainMenusOpenLogin();
		}
	}
	else if (bFirst == 3)
	{
		BNetLoadProvider(gptParams);
		geMode = LAUNCHMODE_TCPIP;
		D2WinResizeWindow(1);
		MainMenusOpenTcpIp();
	}
	else
	{
		BNetLoadProvider(gptParams);
		if (gptParams->bSkipToBnet)
		{
			DWORD dwSkipToOpen;

			dwSkipToOpen = 0;
			SRegLoadValue("Diablo II", "Skip To Open", 0, &dwSkipToOpen);
			gptParams->bSkipToBnet = 0;
			gptParams->bShownLogo = 1;
			D2WinResizeWindow(1);
			geMode = dwSkipToOpen ? LAUNCHMODE_OPENBATTLENET : LAUNCHMODE_BATTLENET;
			MainMenusOpenLogin();
		}
		else
		{
			if (!gptParams->bShownLogo)
			{
				geMode = LAUNCHMODE_SINGLE;
				D2WinResizeWindow(0);
				MainMenusLogo();
				gptParams->bShownLogo = 1;
			}
			else
			{
				geMode = LAUNCHMODE_SINGLE;
				D2WinResizeWindow(1);
				MainMenusOpen();
			}
		}
	}
	D2WinSetQuitCallback(MainMenusQuit);
	D2WinLoop(MainMenusLoop);
	D2SoundFastFadeAll();
	while (D2SoundFastIsPlaying())
		Sleep(0);
	D2SoundFastShutdown();
	MainMenusClear();
	MainMenusFreeCels();
	StrDeleteTable();
	D2WinCloseParent();
	return sgnResult;
}

static void __fastcall MainMenusFreeCels(void)
{
	int i;

	D2WinArchiveFreeCel(sghCelBlizno);
	D2WinArchiveFreeCel(sghCelTrademark);
	D2WinArchiveFreeCel(sghCel1002ddc8);
	D2WinArchiveFreeCel(sghCelCursor);
	D2WinArchiveFreeCel(sghCelDiablo2);
	D2WinArchiveFreeCel(sghCelLogoBlackLeft);
	D2WinArchiveFreeCel(sghCelLogoFireLeft);
	D2WinArchiveFreeCel(sghCelLogoBlackRight);
	D2WinArchiveFreeCel(sghCelLogoFireRight);
	D2WinArchiveFreeCel(sghCelTitleScreen);
	D2WinArchiveFreeCel(sghCelCreditsBckg);
	D2WinArchiveFreeCel(sghCelWideButton);
	D2WinArchiveFreeCel(sghCelWideButton02);
	D2WinArchiveFreeCel(sghCelNarrowButton);
	D2WinArchiveFreeCel(sghCelGWListBox);
	D2WinArchiveFreeCel(sghCelMediumButton);
	D2WinArchiveFreeCel(sghCelShortButton);
	D2WinArchiveFreeCel(sghCelTextBox2);
	D2WinArchiveFreeCel(sghCel3WideButton);
	D2WinArchiveFreeCel(sghCelTermsOfUseBckg);
	D2WinArchiveFreeCel(ghCelCharSelectBckg);
	D2WinArchiveFreeCel(sghCelDifficultyLevels);
	D2WinArchiveFreeCel(sghCelCinematicsSelection);
	D2WinArchiveFreeCel(sghCelCharSelectBox);
	D2WinArchiveFreeCel(sghCelCharSelectBoxGrey);
	D2WinArchiveFreeCel(sghCelPopUpOk);
	D2WinArchiveFreeCel(sghCelPopUp340x224);
	D2WinArchiveFreeCel(sghCelPopUpWide);
	D2WinArchiveFreeCel(sghCelPopUpLargest);
	D2WinArchiveFreeCel(sghCelPopUpOk2);
	D2WinArchiveFreeCel(sghCelPopUpOkCancel);
	D2WinArchiveFreeCel(sghCelPopUpOkCancel2);
	D2WinArchiveFreeCel(sghCelOkCancelButton);
	D2WinArchiveFreeCel(sghCelCancelButton);
	D2WinArchiveFreeCel(sghCelSelectCharArrows);
	D2WinArchiveFreeCel(sghCelCurRealm);
	D2WinArchiveFreeCel(sghCelNarrowButton02);
	D2WinArchiveFreeCel(sghCelPassword);
	D2WinArchiveFreeCel(sghCelCreateNewChar);
	if (sghCel1002ddec)
	{
		D2WinArchiveFreeCel(sghCel1002ddec);
		sghCel1002ddec = NULL;
		D2WinArchiveFreeCel(sghCel1002ddf0);
		D2WinArchiveFreeCel(sghCel1002de00);
		D2WinArchiveFreeCel(sghCel1002de54);
		D2WinArchiveFreeCel(sghCel1002de58);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002de74[i]);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002de88[i]);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002de9c[i]);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002deb0[i]);
		for (i = 0; i < 5; i++)
			D2WinArchiveFreeCel(sgahCel1002dec4[i]);
		for (i = 0; i < 3; i++)
			D2WinArchiveFreeCel(sgahCel1002df08[i]);
		for (i = 0; i < 3; i++)
			D2WinArchiveFreeCel(sgahCel1002def4[i]);
		D2WinArchiveFreeCel(sghCel1002df1c);
		D2WinArchiveFreeCel(sghCel1002df30);
	}
	D2WinArchiveFreeCel(sghCelRealmBckg);
	D2WinArchiveFreeCel(sghCelJoinGameScrollbars);
	D2WinArchiveFreeCel(sghCelTcpIpBckg);
	D2WinArchiveFreeCel(sghCelIpAddressBox);
	D2WinArchiveFreeCel(sghCelDownloadPatchBckg);
	D2WinArchiveFreeCel(sghCelDownloadPatchBall);
}

static void __fastcall MainMenusFlushInput(void);
static void __fastcall MainMenusPlayIntro(void);

static BOOL __fastcall MainMenusCinematicSeen(int nAct)
{
	char szValue[100];
	BYTE bProgress;

	if (SRegLoadString("Diablo II", "Aux Battle.net", 0, szValue, sizeof(szValue)))
	{
		int nFirst;
		int nSecond;
		int nThird;
		int nFourth;

		nFourth = 34;
		sscanf(szValue, "%d.%d.%d.%d", &nFirst, &nSecond, &nThird, &nFourth);
		if ((BYTE)nFourth & 16)
			bProgress = 5;
		else if ((BYTE)nFourth & 8)
			bProgress = 4;
		else if ((BYTE)nFourth & 64)
			bProgress = 3;
		else
			bProgress = ((BYTE)nFourth & 4) ? 2 : 1;
		return nAct <= bProgress;
	}
	sprintf(szValue, "%d.%d.%d.%d", 216, 148, 246, 34);
	SRegSaveString("Diablo II", "Aux Battle.net", 0, szValue);
	return FALSE;
}

static void __fastcall MainMenusLogo(void)
{
#line 1942
	D2ASSERT(!gptParams->bShownLogo);
	D2WinShowCursor(FALSE);
	MainMenusClear();
	MainMenusFlushInput();
	if (D2WinCutsceneCreateWindow())
	{
		if (!CpuIsSlow())
		{
			D2GfxWindowPlayCutscene("Data\\Local\\Video\\New_BLIZ640x480.bik", 0, 0);
			D2GfxWindowPlayCutscene("Data\\Local\\Video\\BlizNorth640x480.bik", 0, 0);
		}
		else
		{
			D2GfxWindowPlayCutscene("Data\\Local\\Video\\New_BLIZ640x240.bik", 2, 0);
			D2GfxWindowPlayCutscene("Data\\Local\\Video\\BlizNorth640x240.bik", 2, 0);
		}
		if (!MainMenusCinematicSeen(1))
			MainMenusPlayIntro();
	}
	D2WinCutsceneCloseWindow(TRUE);
	MainMenusTitle();
}

static void __fastcall MainMenusTitle(void)
{
	D2WINCONTROL *ptText;

	MainMenusClear();
	MainMenusCreateChild(2);
	MainMenusCreateChild(3);
	MainMenusCreateChild(6);
	MainMenusCreateChild(7);
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	ptText = MainMenusCreateChild(4);
	D2WinTextBoxAddColorLineUnicode(ptText, StrGetStringByIndex(5104), 4, 0);
	D2WinTextBoxAddColorLineUnicode(ptText, StrGetStringByIndex(5105), 4, 0);
	D2WinShowCursor(FALSE);
	if (D2SoundGetOptionsMusic())
		D2SoundSmpMusicSetState(1);
}

static void __fastcall MainMenusPlayIntro(void)
{
	char szPath[260];
	char szSize[8];
	char szLanguage[4];
	HANDLE hFile;
	DWORD dwMode;

	MainMenusFlushInput();
	dwMode = 0;
	if (!CpuIsSlow())
		strcpy(szSize, "640x292");
	else
	{
		dwMode = 2;
		strcpy(szSize, "640x146");
	}
	StrGetLanguageName(szLanguage, 0);
	sprintf(szPath, "%s\\video\\%s\\d2intro%s.bik", "DATA\\LOCAL", szLanguage, szSize);
	if (SFileOpenFileEx(NULL, szPath, 0, &hFile))
		SFileCloseFile(hFile);
	else
		sprintf(szPath, "%s\\video\\%s\\d2intro%s.bik", "DATA\\LOCAL", "ENG", szSize);
	D2GfxWindowPlayCutscene(szPath, dwMode, 0);
	MainMenusTitle();
}

BOOL __stdcall MainMenusOnSinglePlayer(_PARAMS *ptMsg)
{
	char szPattern[1024];
	char szSave[1024];
	HANDLE hFind;

	geMode = LAUNCHMODE_SINGLE;
	SafesockGetSavePath(szSave, 1024);
	sprintf(szPattern, "%s*.d2s", szSave);
	{
		WIN32_FIND_DATAA tFind;

		hFind = FindFirstFileA(szPattern, &tFind);
	}
	if (hFind != INVALID_HANDLE_VALUE)
	{
		FindClose(hFind);
		D2SoundFastFadeAll();
		MainMenusClear();
		CharSelOpen();
		return TRUE;
	}
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __stdcall MainMenusOnOpenBattleNet(_PARAMS *ptMsg)
{
	geMode = LAUNCHMODE_OPENBATTLENET;
	MainMenusOpenLogin();
	return TRUE;
}

BOOL __fastcall MainMenusAnySave(void)
{
	char szPattern[1024];
	char szSave[1024];
	WIN32_FIND_DATAA tFind;
	HANDLE hFind;

	SafesockGetSavePath(szSave, 1024);
	sprintf(szPattern, "%s*.d2s", szSave);
	hFind = FindFirstFileA(szPattern, &tFind);
	if (!(hFind == INVALID_HANDLE_VALUE)) {
		FindClose(hFind);
		return TRUE; }
	return FALSE;
}

BOOL __stdcall MainMenusOnToCharSel(_PARAMS *ptMsg)
{
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnOtherMultiplayer(_PARAMS *ptMsg)
{
	MainMenusBackground();
	MainMenusCreateChild(179);
	MainMenusCreateChild(180);
	MainMenusCreateChild(181);
	return TRUE;
}

void __fastcall MainMenusCreditsEnd(void)
{
	int i;

	for (i = 50; i != 0; i--)
		D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
	D2WinTextBoxAddLineUTF(sgptCreditsCentre, "The End");
	sgnCreditsEnd = D2WinTextBoxGetTop(sgptCreditsCentre);
}

static Unicode * __fastcall MainMenusCreditsRead(int *pnCount)
{
	char szPath[260];
	char szLanguage[4];
	HANDLE hFile;
	char *ptFile;
	Unicode *pwszText;
	Unicode *pwszDst;
	Unicode *pwszSrc;
	int nSize;
	int i;

	StrGetLanguageName(szLanguage, 0);
	char szName[12] = "Credits.txt";
	SStrPrintf(szPath, sizeof(szPath), "%s\\UI\\%s\\%s", "DATA\\LOCAL", szLanguage, szName);
	if (!SafesockOpenStormFile(szPath, &hFile))
		return NULL;
	nSize = (int)SafesockGetStormFileSize(hFile, 0);
#line 4331
	ptFile = (char *)D2ALLOC2(nSize);
	D2ASSERT(ptFile);
	pwszText = NULL;
	memset(ptFile, 0, nSize);
	SafesockReadStormFile(hFile, ptFile, nSize, 0, 0, 0, 0);
	SafesockCloseStormFile(hFile);
	if (((BYTE)ptFile[0] == 255 && (BYTE)ptFile[1] == 254) || ((BYTE)ptFile[1] == 255 && (BYTE)ptFile[0] == 254))
	{
		if (nSize > 2)
		{
			*pnCount = (nSize - 2) / 2;
#line 4346
			pwszText = (Unicode *)D2ALLOC2(*pnCount * 2);
			pwszDst = pwszText;
			pwszSrc = (Unicode *)(ptFile + 2);
			for (i = 0; i < *pnCount; i++)
			{
				Unicode ch = *pwszSrc++;
				*pwszDst++ = ch;
			}
		}
		else
		{
			*pnCount = 0;
		}
	}
	else
	{
		*pnCount = nSize;
		pwszText = (Unicode *)D2ALLOC2(nSize * 2);
		Unicode::win2Unicode(pwszText, ptFile, nSize);
	}
	D2FREE2(ptFile);
	for (i = 0; i < nSize; i++)
	{
		if (pwszText[i].wChar == '\n' || pwszText[i].wChar == '\r')
			pwszText[i] = 0;
	}
	return pwszText;
}

void __fastcall MainMenusCreditsPad(void)
{
	int nCentre;
	int nLeft;
	int nRight;

	nCentre = D2WinTextBoxGetTop(sgptCreditsCentre);
	nLeft = D2WinTextBoxGetTop(sgptCreditsLeft);
	nRight = D2WinTextBoxGetTop(sgptCreditsRight);
	while (nLeft > nRight)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
		nRight = D2WinTextBoxGetTop(sgptCreditsRight);
	}
	while (nLeft < nRight)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
		nLeft = D2WinTextBoxGetTop(sgptCreditsLeft);
	}
	while (nCentre > nLeft)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
		nLeft = D2WinTextBoxGetTop(sgptCreditsLeft);
		D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
	}
	while (nCentre < nLeft)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
		nCentre = D2WinTextBoxGetTop(sgptCreditsCentre);
	}
	D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
	D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
	D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
}

static __inline Unicode *MainMenusCreditsLine(Unicode *pwszLine, const Unicode *pwszText)
{
	return Unicode::strcpy(pwszLine, pwszText);
}

BOOL __fastcall MainMenusCreditsGapSides(void)
{
	D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
	return D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
}

BOOL __fastcall MainMenusCreditsGapCentre(void)
{
	return D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
}

BOOL __fastcall MainMenusCreditsLoad(DWORD dwUnused)
{
	Unicode *pwszFile;
	Unicode *pwszText;
	int nCount;
	int nLength;
	int i;

	nCount = 0;
	pwszFile = MainMenusCreditsRead(&nCount);
	pwszText = pwszFile;
	Unicode wszLine[1024];
#line 4444
	D2ASSERTMSG(pwszFile, "Credits.txt not found");
	for (i = 50; i != 0; i--)
	{
		D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
		D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
		D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
	}
	if (nCount != 0)
	{
		do
		{
			if (pwszText->wChar == '*')
			{
				D2WinTextBoxAddLineUTF(sgptCreditsLeft, "");
				D2WinTextBoxAddLineUTF(sgptCreditsRight, "");
				pwszText++;
				if (MainMenusCreditsLine(wszLine, pwszText))
					D2WinTextBoxAddColorLineUnicode(sgptCreditsCentre, wszLine, 1, 0);
				else
					nCount = 0;
				nLength = Unicode::strlen(wszLine) + 2;
				nCount -= nLength;
				pwszText += nLength;
			}
			else
			{
				while (1)
				{
					if (nCount == 0)
						break;
					Unicode wszLeft[256];
					Unicode wszRight[256];
					wszLeft[0] = 0;
					wszRight[0] = 0;
					if (pwszText->wChar < 128 && isalpha((char)pwszText->wChar))
					{
						if (MainMenusCreditsLine(wszLine, pwszText))
						{
							Unicode::strcpy(wszLeft, wszLine);
							nLength = Unicode::strlen(wszLine) + 2;
							nCount -= nLength;
							pwszText += nLength;
						}
						else
							nCount = 0;
						if (nCount != 0 && pwszText->wChar != '*')
						{
							if (MainMenusCreditsLine(wszLine, pwszText))
							{
								Unicode::strcpy(wszRight, wszLine);
								nLength = Unicode::strlen(wszLine) + 2;
								nCount -= nLength;
								pwszText += nLength;
							}
							else
								nCount = 0;
						}
					}
					else
						nCount = 0;
					if (wszLeft[0].wChar && wszRight[0].wChar)
					{
						D2WinTextBoxAddLineUnicode(sgptCreditsLeft, wszLeft);
						D2WinTextBoxAddLineUnicode(sgptCreditsRight, wszRight);
					}
					else
						D2WinTextBoxAddLineUnicode(sgptCreditsCentre, wszLeft);
					D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
					if (pwszText->wChar == '*')
						break;
				}
			}
			MainMenusCreditsPad();
		} while (nCount != 0);
	}
	for (i = 50; i != 0; i--)
		D2WinTextBoxAddLineUTF(sgptCreditsCentre, "");
	D2WinTextBoxAddLineUTF(sgptCreditsCentre, "The End");
	sgnCreditsEnd = D2WinTextBoxGetTop(sgptCreditsCentre);
#line 4528
	D2FREE2(pwszFile);
	return TRUE;
}

BOOL __stdcall MainMenusOnCredits(_PARAMS *ptMsg)
{
	MainMenusClear();
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	MainMenusCreateChild(36);
	MainMenusCreateChild(37);
	sgptCreditsLeft = MainMenusCreateChild(38);
	sgptCreditsRight = MainMenusCreateChild(39);
	sgptCreditsCentre = MainMenusCreateChild(40);
	sgptCreditsTimer = MainMenusCreateChild(41);
	D2WinTimerDisableKey(sgptCreditsTimer);
	D2WinTimerSetPeriodic(sgptCreditsTimer);
	MainMenusCreditsLoad(0);
	D2WinTextBoxSetTop(sgptCreditsCentre, 20);
	D2WinTextBoxSetTop(sgptCreditsLeft, 20);
	D2WinTextBoxSetTop(sgptCreditsRight, 20);
	return TRUE;
}

BOOL __stdcall MainMenusOnCreditsTimer(_PARAMS *ptMsg)
{
	int nLine;

	nLine = D2WinTextBoxGetTop(sgptCreditsCentre);
	if (sgnCreditsEnd <= nLine + 10)
		MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnCinematics(_PARAMS *ptMsg)
{
	char szValue[100];
	D2WINCONTROL *ptTitle;
	D2WINCONTROL *ptAct2;
	D2WINCONTROL *ptAct3;
	D2WINCONTROL *ptAct4;
	D2WINCONTROL *ptEnd;
	BYTE bProgress;

	MainMenusClear();
	D2SoundSmpFadeOutMasterRaw(180);
	D2SoundSmpMusicStop();
	D2SoundSmpSetMasterVolume(255);
	MainMenusBackground();
	D2WinArchiveCloseDiscs();
	if (!D2WinArchiveOpenCinematicsDisc(MainMenusAskCinematicsDisc, FALSE))
	{
		D2WinArchiveCloseDiscs();
		D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, FALSE);
		if (D2SoundGetOptionsMusic())
			D2SoundSmpMusicSetState(1);
		return FALSE;
	}
	MainMenusCreateChild(42);
	ptTitle = MainMenusCreateChild(43);
	D2WinTextBoxAddLineUnicode(ptTitle, 	(DWORD)StrGetStringByIndex(5114));
	if (SRegLoadString("Diablo II", "Aux Battle.net", 0, szValue, sizeof(szValue)))
	{
		int nFirst;
		int nSecond;
		int nThird;
		int nFourth;

		nFourth = 34;
		sscanf(szValue, "%d.%d.%d.%d", &nFirst, &nSecond, &nThird, &nFourth);
		if ((BYTE)nFourth & 16)
			bProgress = 5;
		else if ((BYTE)nFourth & 8)
			bProgress = 4;
		else if ((BYTE)nFourth & 64)
			bProgress = 3;
		else
			bProgress = ((BYTE)nFourth & 4) ? 2 : 1;
	}
	else
	{
		bProgress = 1;
		sprintf(szValue, "%d.%d.%d.%d", 216, 148, 246, 34);
		SRegSaveString("Diablo II", "Aux Battle.net", 0, szValue);
	}
	MainMenusCreateChild(44);
	ptAct2 = MainMenusCreateChild(45);
	ptAct3 = MainMenusCreateChild(46);
	ptAct4 = MainMenusCreateChild(47);
	ptEnd = MainMenusCreateChild(48);
	switch (bProgress)
	{
	default:
		D2WinChildSetEnabled(ptAct2, FALSE);
	case 2:
		D2WinChildSetEnabled(ptAct3, FALSE);
	case 3:
		D2WinChildSetEnabled(ptAct4, FALSE);
	case 4:
		D2WinChildSetEnabled(ptEnd, FALSE);
	case 5:
		break;
	}
	MainMenusCreateChild(49);
	return TRUE;
}

static void __fastcall MainMenusFlushInput(void)	/* FIT: static, as in 1.03 */
{
	MSG tMsg;

	while (PeekMessageA(&tMsg, NULL, 0, 0, PM_REMOVE))
		switch (tMsg.message)
		{
		case WM_QUIT:
		case WM_CHAR:
		case WM_LBUTTONDOWN:
		case WM_LBUTTONUP:
		case WM_RBUTTONDOWN:
		case WM_RBUTTONUP:
		case WM_MBUTTONDOWN:
		case WM_MBUTTONUP:
			break;
		default:
			TranslateMessage(&tMsg);
			DispatchMessageA(&tMsg);
			break;
		}
}

static void __fastcall MainMenusPlayFilm(_PARAMS *ptMsg, const char *pszFormat)
{
	MainMenusClear();
	MainMenusDestroyBoxChildren();
	MainMenusFlushInput();
	if (D2WinCutsceneCreateWindow())
	{
		char szPath[260];
		char szSize[8];
		char szLanguage[4];
		HANDLE hFile;
		DWORD dwMode;

		dwMode = 0;
		if (!CpuIsSlow())
			strcpy(szSize, "640x292");
		else
		{
			dwMode = 2;
			strcpy(szSize, "640x146");
		}
		StrGetLanguageName(szLanguage, 0);
		sprintf(szPath, pszFormat, "DATA\\LOCAL", szLanguage, szSize);
		if (SFileOpenFileEx(NULL, szPath, 0, &hFile))
			SFileCloseFile(hFile);
		else
			sprintf(szPath, pszFormat, "DATA\\LOCAL", "ENG", szSize);
		D2GfxWindowPlayCutscene(szPath, dwMode, 0);
		D2WinCutsceneCloseWindow(TRUE);
	}
	MainMenusFlushInput();
	MainMenusOnCinematics(ptMsg);
}

BOOL __stdcall MainMenusOnFilmIntro(_PARAMS *ptMsg)
{
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\d2intro%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmActTwoStart(_PARAMS *ptMsg)
{
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\Act02start%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmActThreeStart(_PARAMS *ptMsg)
{
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\Act03start%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmActFourStart(_PARAMS *ptMsg)
{
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\Act04start%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnFilmEnd(_PARAMS *ptMsg)
{
	MainMenusPlayFilm(ptMsg, "%s\\video\\%s\\Act04end%s.bik");
	return TRUE;
}

BOOL __stdcall MainMenusOnCinematicsCancel(_PARAMS *ptMsg)
{
	D2WinArchiveCloseDiscs();
	D2WinArchiveOpenPlayDisc(MainMenusAskPlayDisc, FALSE);
	if (D2SoundGetOptionsMusic())
		D2SoundSmpMusicSetState(1);
	MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnPlayDiscOk(_PARAMS *ptMsg)
{
	sgfDiscOk = TRUE;
	return TRUE;
}

BOOL __stdcall MainMenusOnCinematicsDiscOk(_PARAMS *ptMsg)
{
	sgfDiscOk = TRUE;
	return TRUE;
}

BOOL __stdcall MainMenusOnDiscCancel(_PARAMS *ptMsg)
{
	MainMenusOpen();
	sgfDiscCancel = TRUE;
	return TRUE;
}

BOOL __stdcall MainMenusDiscLoop(DWORD dwArg)
{
	if (sgfDiscCancel || sgfDiscOk)
		D2WinQuitLoop();
	return TRUE;
}

void __fastcall MainMenusCinematicsDiscBox(void)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(142);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(50);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(51);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(145);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5168), 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5170), 0, 0);
}

void __fastcall MainMenusPlayDiscBox(void)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(146);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(52);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(145);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5168), 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5169), 0, 0);
}

BOOL __cdecl MainMenusAskPlayDisc(void)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(146);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(52);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(145);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5168), 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5169), 0, 0);
	sgfDiscCancel = FALSE;
	sgfDiscOk = FALSE;
	sgpfnDiscOpen = (DWORD)D2WinArchiveOpenPlayDiscRaw;
	D2WinLoop(MainMenusDiscLoop);
	MainMenusDestroyBoxChildren();
	return sgfDiscOk;
}

BOOL __cdecl MainMenusAskCinematicsDisc(void)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(142);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(50);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(51);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(145);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5168), 0, 0);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5170), 0, 0);
	sgfDiscCancel = FALSE;
	sgfDiscOk = FALSE;
	sgpfnDiscOpen = (DWORD)D2WinArchiveOpenCinematicsDiscRaw;
	D2WinLoop(MainMenusDiscLoop);
	MainMenusDestroyBoxChildren();
	return sgfDiscOk;
}

BOOL __stdcall MainMenusOnTcpIp(_PARAMS *ptMsg)
{
	geMode = LAUNCHMODE_TCPIP;
	MainMenusOpenTcpIp();
	return TRUE;
}

BOOL __stdcall MainMenusOnBattleNet(_PARAMS *ptMsg)
{
	geMode = LAUNCHMODE_BATTLENET;
	MainMenusOpenLogin();
	return TRUE;
}

BOOL __stdcall MainMenusOnGateway(_PARAMS *ptMsg)
{
	BNGatewayAccess *ptGateways;
	int nCurrent;
	int nLine;
	int nTop;
	int nLines;
	int i;

	MainMenusBackground();
	MainMenusCreateChild(53);
	D2WinTextBoxAddLineUnicode(MainMenusCreateChild(54), StrGetStringByIndex(10044));
	D2WinTextBoxAddLineUnicode(MainMenusCreateChild(55), StrGetStringByIndex(10045));
	sgptGatewayList = MainMenusCreateChild(56);
	MainMenusCreateChild(57);
	MainMenusCreateChild(58);
	ptGateways = gptComInt->pfnGetGateways();
	nCurrent = ptGateways->nCurrent;
	for (i = 1; i <= ptGateways->nCount; i++)
		D2WinTextBoxAddLineUTF(sgptGatewayList, ptGateways->Name(i));
	nTop = D2WinTextBoxGetTop(sgptGatewayList);
	nLines = D2WinTextBoxGetVisibleLines(sgptGatewayList);
	nLine = nCurrent - 1;
	if (nLine < nTop || nLine - nTop > nLines)
	{
		D2WinTextBoxSetTop(sgptGatewayList, nLine);
		nLine = 0;
	}
	D2WinTextBoxSetSelectedNum(sgptGatewayList, nLine);
	MainMenusShowGateway();
	return TRUE;
}

BOOL __fastcall MainMenusIsDoubleClick(_PARAMS *ptMsg)
{
	POINT tCursor;
	DWORD dwNow;
	BOOL fDouble;

	fDouble = TRUE;
	if (ptMsg->dwMessage != WM_LBUTTONDOWN)
		fDouble = FALSE;
	dwNow = GetTickCount();
	if ((int)(dwNow - sgdwLastClick) > 300)
		fDouble = FALSE;
	GetCursorPos(&tCursor);
	if (abs(tCursor.y - sgnLastClickY) + abs(tCursor.x - sgnLastClickX) > 4)
		fDouble = FALSE;
	sgdwLastClick = dwNow;
	sgnLastClickX = tCursor.x;
	sgnLastClickY = tCursor.y;
	return fDouble;
}

void __fastcall MainMenusRestart(void)	/* FIT: external, by the number of dropped addresses */
{
	MainMenusClear();
	MainMenusOpen();
}

void __fastcall MainMenusPickGateway(void)
{
	BNGatewayAccess *ptGateways;
	int nLine;

	ptGateways = gptComInt->pfnGetGateways();
	nLine = D2WinTextBoxGetSelectedNum(sgptGatewayList);
	if (nLine != -1)
	{
		nLine++;
		ptGateways->SetCurGateway(nLine);
		SRegSaveString("Diablo II", "Preferred Realm", 0, ptGateways->Realm(nLine));
	}
}

BOOL __stdcall MainMenusOnGatewayList(_PARAMS *ptMsg)
{
	if (MainMenusIsDoubleClick(ptMsg))
	{
		MainMenusPickGateway();
		MainMenusRestart();
	}
	return TRUE;
}

BOOL __stdcall MainMenusOnGatewayOk(_PARAMS *ptMsg)
{
	MainMenusPickGateway();
	MainMenusRestart();
	return TRUE;
}

BOOL __stdcall MainMenusOnGatewayCancel(_PARAMS *ptMsg)
{
	MainMenusClear();
	if (D2SoundGetOptionsMusic())
		D2SoundSmpMusicSetState(1);
	MainMenusOpen();
	return TRUE;
}

static void __fastcall MainMenusShowGateway(void)
{
	char szName[256];
	BNGatewayAccess *ptGateways;
	int nCurrent;
	int i;

	ptGateways = gptComInt->pfnGetGateways();
	nCurrent = ptGateways->nCurrent;
	SStrCopy(szName, ptGateways->Name(nCurrent), 256);
	Unicode wszName[256];
	Unicode::toUnicode(wszName, szName, 256);
	Unicode wszFormat[256];
	Unicode::strcpy(wszFormat, (const Unicode *)StrGetStringByIndex(10038));
	Unicode wszText[256];
	memset(wszText, 0, 256);
	Unicode::sprintf(256, wszText, wszFormat, wszName);
	for (i = 0; i < Unicode::strlen(wszText); i++)
		wszText[i] = wszText[i].toUpper();
	D2WinButtonSetTextUnicode(sgptGatewayButton, 10, wszText, 0);
}

BOOL __stdcall MainMenusOnExit(_PARAMS *ptMsg)
{
	sgnResult = 0;
	D2SoundSmpFadeOutMasterRaw(180);
	D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnHostGame(_PARAMS *ptMsg)
{
	gptParams->dwGameType = 6;
	strcpy(gptParams->szServerIp, SafesockGetLocalAddress());
	geMode = LAUNCHMODE_TCPIP;
	gptParams->dwGameFlags = 4;
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
	return TRUE;
}

void __fastcall MainMenusJoinAnswer(const BYTE *pbMessage, int nSize)
{
	if (nSize == -1)
		return;
	switch (pbMessage[0])
	{
	case 151:
		sgfJoined = TRUE;
		break;
	case 152:
		sgfJoined = FALSE;
		break;
	}
}

BOOL __stdcall MainMenusJoinLoop(DWORD dwArg)
{
	BYTE abMessage[512];

	if ((DWORD)D2NetGetCltSysMsg(abMessage, sizeof(abMessage)) != (DWORD)-1)
	{
		switch (abMessage[0])
		{
		case 151:
			sgfJoined = TRUE;
			D2WinQuitLoop();
			return TRUE;
		case 152:
			sgfJoined = FALSE;
			break;

		}
	}
	if (sgfJoined || MainMenusWaitCancelled())
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusLoopOnce(DWORD dwArg)
{
	D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnJoinGame(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;

	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	D2WinDestroyChild(&sgptTcpIpTimer);
	ptChild = MainMenusCreateBoxChild(195);
	D2WinSetInputChild(ptChild);
	MainMenusCreateBoxChild(194);
	ptChild = MainMenusCreateBoxChild(192);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(10028));
	sgptJoinEdit = MainMenusCreateBoxChild(193);
	D2WinEditBoxSetStringUTF(sgptJoinEdit, sgszJoinAddress);
	D2WinSetKeyFocus(sgptJoinEdit);
	D2WinEditBoxSelectAll(sgptJoinEdit);
	ptChild = MainMenusCreateBoxChild(196);
	D2WinSetEscapeButton(ptChild);
	MainMenusCreateBoxChild(197);
	return TRUE;
}

BOOL __stdcall MainMenusOnJoinCancel(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	sgptTcpIpTimer = MainMenusCreateChild(191);
	D2WinTimerDisableKey(sgptTcpIpTimer);
	D2WinTimerSetPeriodic(sgptTcpIpTimer);
	return TRUE;
}

BOOL __stdcall MainMenusConnectLoop(DWORD dwArg)
{
	DWORD dwState;

	dwState = D2NetClientPollConnect();
	if (dwState == 0)
	{
		sgfConnected = FALSE;
		D2WinQuitLoop();
		return TRUE;
	}
	if (dwState == 2)
	{
		sgfConnected = TRUE;
		D2WinQuitLoop();
	}
	return TRUE;
}

static BOOL __fastcall MainMenusJoinAddress(char *pszAddress)
{
	const char *pszResolved;
	int nPart1, nPart2, nPart3, nPart4;

	Unicode::toUtf(pszAddress, D2WinEditBoxGetString(sgptJoinEdit), 256);
	if (!pszAddress[0])
		return FALSE;
	strncpy(sgszJoinAddress, pszAddress, 255);
	sgszJoinAddress[255] = 0;
	if (sscanf(pszAddress, "%d.%d.%d.%d", &nPart1, &nPart2, &nPart3, &nPart4) != 4)
	{
		pszResolved = FogSafesockResolve(pszAddress);
		if (pszResolved)
			strcpy(pszAddress, pszResolved);
		else
		{
			D2WinEditBoxSetStringUTF(sgptJoinEdit, "");
			return FALSE;
		}
	}
	return TRUE;
}

static BOOL __fastcall MainMenusJoinConnect(const char *pszAddress)
{
	sgfConnected = FALSE;
	D2NetClientInit(0, pszAddress);
	D2WinLoop(MainMenusConnectLoop);
	return sgfConnected;
}

BOOL __stdcall MainMenusOnJoinOk(_PARAMS *ptMsg)
{
	char szAddress[1024];
	const WORD *pwszText;

	if (!MainMenusJoinAddress(szAddress))
		return TRUE;
	strcpy(gptParams->szServerIp, szAddress);
	MainMenusWaitBox();
	D2WinLoop(MainMenusLoopOnce);
	if (!MainMenusJoinConnect(szAddress))
	{
		D2NetClientClose();
		MainMenusDestroyBoxChildren();
		pwszText = (const WORD *)StrGetStringByIndex(5211);
		MainMenusCancelBox(pwszText, MainMenusOpenTcpIp, TRUE);
		return TRUE;
	}
	MainMenusWaitBox();
	D2WinLoop(MainMenusJoinLoop);
	D2NetClientClose();
	MainMenusDestroyBoxChildren();
	if (sgfWaitCancelled)
		return TRUE;
	geMode = LAUNCHMODE_TCPIP;
	gptParams->dwGameType = 7;
	gptParams->wJoinId = 1;
	MainMenusToCharSel();
	return TRUE;
}

BOOL __stdcall MainMenusOnCreateOnRealm(_PARAMS *ptMsg)
{
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __fastcall MainMenusEnterRealm(const char *pszName, const char *pszRealm)
{
	int nState;

	if (!D2MCPIsConnected())
	{
		nState = MainMenusConnectRealm(pszRealm, FALSE);
		if (nState > 0 && nState <= 2)
		{
			D2MCPClose();
			return FALSE;
		}
	}
	MainMenusWaitBox();
	ToMCPSendDeleteCharacter(pszName, 0);
	D2WinLoop(MainMenusMcpLoopDeleteCharacter);
	return TRUE;
}

static void __fastcall MainMenusSetClass(BYTE bClass)
{
	gptParams->bClass = bClass;
	gptParams->bAmazon = 0;
	gptParams->bBarbarian = 0;
	gptParams->bNecromancer = 0;
	gptParams->bPaladin = 0;
	gptParams->bSorceress = 0;
	if (bClass == LAUNCHCLASS_AMAZON)
		gptParams->bAmazon = 1;
	else if (bClass == LAUNCHCLASS_BARBARIAN)
		gptParams->bBarbarian = 1;
	else if (bClass == LAUNCHCLASS_NECROMANCER)
		gptParams->bNecromancer = 1;
	else if (bClass == LAUNCHCLASS_PALADIN)
		gptParams->bPaladin = 1;
	else if (bClass == LAUNCHCLASS_SORCERESS)
		gptParams->bSorceress = 1;
}

static void __fastcall MainMenusErrorBox(int nString, PFNLAUNCHPENDING pfnAfter);

BOOL __fastcall MainMenusStart(const char *pszName, WORD wFlags, BYTE bClass, const char *pszRealm)
{
	int nString;
	BOOL fRealm;

	fRealm = (BOOL)(pszRealm[0] != '\0');
	strcpy((char *)gptParams->szName, (const char *)pszName);
	strcpy((char *)gptParams->szCharRealm, (const char *)pszRealm);
	gptParams->wCharFlags = (WORD)wFlags;
	MainMenusSetClass(bClass);
	if (geMode == LAUNCHMODE_BATTLENET || geMode == LAUNCHMODE_OPENBATTLENET)
	{
		if (gptComInt->pfnIsConnected() == FALSE)
		{
			MainMenusBackground();
			if (BNetConnect() == FALSE)
				return FALSE;
			if (!BNetLogin(gptParams, FALSE, FALSE))
				return FALSE;
		}
	}
	if (geMode == LAUNCHMODE_SINGLE)
	{
		gptParams->bConnectMode = 1;
		sgnResult = 1;
		gptParams->dwGameType = 0;
		gptParams->dwGameFlags = 4;
		if ((wFlags & 4) != 0)
			gptParams->dwGameFlags = 2052;
		D2WinQuitLoop();
		return TRUE;
	}
	if (geMode == LAUNCHMODE_TCPIP)
	{
		gptParams->bConnectMode = 3;
		sgnResult = 1;
		gptParams->dwGameFlags = 4;
		if ((wFlags & 4) != 0)
			gptParams->dwGameFlags = 2052;
		D2WinQuitLoop();
		return TRUE;
	}
	if (fRealm != FALSE)
	{
		switch (MainMenusConnectRealm(pszRealm, FALSE))
		{
		case 1:
			return FALSE;
		case 2:
			MainMenusFailBox((const WORD *)StrGetStringByIndex(5211), MainMenusToCharSel);
			return TRUE;
		}
		if (D2MCPGetStatus())
		{
			D2MCPClose();
			switch (D2MCPGetStatus())
			{
			case 2:
				nString = 5211;
				break;
			case 71:
				nString = 5212;
				break;
			default:
				nString = 5211;
				break;
			}
			MainMenusFailBox((const WORD *)StrGetStringByIndex(nString), MainMenusToCharSel);
			return TRUE;
		}
		ToMCPSelectCharacter((const char *)gptParams->szName);
		MainMenusWaitBox();
		D2WinLoop(MainMenusMcpLoopSelectCharacter);
		if (D2MCPGetStatus() == 70 || D2MCPIsConnected() == FALSE)
		{
			MainMenusDestroyBoxChildren();
			MainMenusErrorBox(5133, MainMenusToCharSel);
			return FALSE;
		}
		if (MainMenusWaitCancelled() != FALSE)
		{
			MainMenusDestroyBoxChildren();
			return FALSE;
		}
	}
	else
	{
		gptParams->szRealm[0] = 0;
		gptParams->szCharRealm[0] = 0;
	}
	if (fRealm != FALSE)
		gptParams->bConnectMode = 2;
	else
	{
		gptParams->bConnectMode = 4;
		gptParams->dwGameFlags = 4;
		if ((wFlags & 4) != 0)
			gptParams->dwGameFlags = 2052;
	}
	sgnResult = 3;
	MainMenusWaitBox();
	D2WinLoop(MainMenusLoopOnce);
	D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnNewCharacter(_PARAMS *ptMsg)
{
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __stdcall MainMenusOnIntro(_PARAMS *ptMsg)
{
	if (D2WinCutsceneCreateWindow())
		MainMenusPlayIntro();
	D2WinCutsceneCloseWindow(TRUE);
	MainMenusTitle();
	return TRUE;
}

BOOL __stdcall MainMenusOnTitleEnd(_PARAMS *ptMsg)
{
	MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnCharSelExit(_PARAMS *ptMsg)
{
	BNetLeave();
	MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnBackToMain(_PARAMS *ptMsg)
{
	MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusToCharSelSecond(_PARAMS *ptMsg)
{
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
	return TRUE;
}

static BOOL __fastcall MainMenusSaveExists(void)
{
	char szSave[1024];
	char szUtf[256];
	char szPath[260];
	char szName[256];
	DWORD hFile;
	DWORD dwEdit;

	SafesockGetSavePath(szSave, 1024);
	dwEdit = (DWORD)D2WinEditBoxGetString(sgptNameEdit);
	(void)D2LangUnicodetoUtf(szUtf, dwEdit, 256);
	sprintf(szName, "%s", szUtf);
	sprintf(szPath, "%s%s.d2s", szSave, szName);
	hFile = (DWORD)SafesockCreateFile(szPath, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, 0);
	if (!(hFile == (DWORD)INVALID_HANDLE_VALUE)) {
		SafesockCloseHandle(hFile);
		return TRUE; }
	return FALSE;
}

static void __fastcall MainMenusNewChar(void)
{
	char szName[256];
	DWORD dwEdit;

	if (MainMenusSaveExists() == TRUE && geMode != LAUNCHMODE_BATTLENET)
	{
		MainMenusMessageBox((const WORD *)StrGetStringByIndex(5165), MainMenusDestroyBoxChildren);
		return;
	}
	dwEdit = (DWORD)D2WinEditBoxGetString(sgptNameEdit);
	(void)D2LangUnicodetoUtf(szName, dwEdit, 256);
	sprintf(gptParams->szName, "%s", szName);
	gptParams->szCharRealm[0] = 0;
	if (gptParams->wCharFlags & 4)
	{
		MainMenusOpenHardcore();
		return;
	}
	if (geMode == LAUNCHMODE_SINGLE)
	{
		MainMenusClear();
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName, NULL);
		gptParams->bConnectMode = 1;
		gptParams->dwGameType = 0;
		sgnResult = 1;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		D2WinQuitLoop();
		return;
	}
	if (geMode == LAUNCHMODE_TCPIP)
	{
		MainMenusClear();
		SaveLoadSetExtraFlag(FALSE);
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName, NULL);
		gptParams->bConnectMode = 3;
		sgnResult = 1;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		D2WinQuitLoop();
		return;
	}
	if (geMode == LAUNCHMODE_OPENBATTLENET)
	{
		MainMenusClear();
		D2MCPClose();
		SaveLoadSetExtraFlag(FALSE);
		SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
		SaveLoadWrite(gptParams->szName, NULL);
		gptParams->bConnectMode = 4;
		gptParams->szRealm[0] = 0;
		gptParams->szCharRealm[0] = 0;
		sgnResult = 3;
		gptParams->dwGameFlags = 4;
		if (gptParams->wCharFlags & 4)
			gptParams->dwGameFlags = 2052;
		D2WinQuitLoop();
		return;
	}
	if (geMode == LAUNCHMODE_BATTLENET)
		MainMenusCreateOnRealm();
}

BOOL __stdcall MainMenusOnCreateLocal(_PARAMS *ptMsg)
{
	char szFile[260];
	char szName[32];
	DWORD hFile;

	{
		char szPath[1024];

		SafesockGetSavePath(szPath, sizeof(szPath));
		strcpy(szName, gptParams->szName);
		sprintf(szFile, "%s%s.d2s", szPath, szName);
	}
	hFile = (DWORD)SafesockCreateFile(szFile, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, 0);
	if (hFile != (DWORD)-1)
	{
		SafesockCloseHandle(hFile);
		MainMenusCancelBox((const WORD *)StrGetStringByIndex(5165), CharSelOpen, FALSE);
		return TRUE;
	}
	D2MCPClose();
	SaveLoadSetExtraFlag(FALSE);
	SaveLoadNew(gptParams->szName, gptParams->bClass, gptParams->abSummary, gptParams->wCharFlags);
	SaveLoadWrite(gptParams->szName, NULL);
	gptParams->bConnectMode = 2;
	sgnResult = 3;
	D2WinQuitLoop();
	return TRUE;
}

void __fastcall MainMenusCreateOnRealm(void)
{
	char szName[80];
	int nState;

	nState = MainMenusConnectRealm(CharSelGetRealm(), FALSE);
	if (nState > 0 && nState <= 2)
	{
		MainMenusOpenClassSelect();
		return;
	}
	if (D2MCPGetStatus() || !D2MCPIsConnected())
	{
		D2MCPClose();
		switch (D2MCPGetStatus())
		{
		case 2:
			MainMenusFailBox((const WORD *)StrGetStringByIndex(5211), MainMenusToCharSel);
			break;
		case 71:
			MainMenusFailBox((const WORD *)StrGetStringByIndex(5212), MainMenusToCharSel);
			break;
		case 10:
		case 11:
		case 12:
			MainMenusFailBox((const WORD *)StrGetStringByIndex(5213), MainMenusOpenClassSelect);
			break;
		default:
			MainMenusFailBox((const WORD *)StrGetStringByIndex(5212), MainMenusToCharSel);
			break;
		}
		return;
	}
	ErrorManagerLog("Authorized by Shard");
	if (D2MCPIsConnected())
	{
		ErrorManagerLog("Send Create Character to Shard");
		ToMCPCreateCharacter(gptParams->szName, gptParams->bClass, gptParams->wCharFlags);
		MainMenusWaitBox();
		D2WinLoop(MainMenusMcpLoopCreateCharacter);
		if (MainMenusWaitCancelled())
		{
			MainMenusDestroyBoxChildren();
			return;
		}
		switch (D2MCPGetStatus())
		{
		case 0:
			ErrorManagerLog("Created Character '%s'", gptParams->szName);
			SaveLoadSetExtraFlag(TRUE);
			SStrCopy(gptParams->szCharRealm, CharSelGetRealm(), 2147483647);
			gptParams->wCharFlags |= 2;
			gptParams->bConnectMode = 2;
			sgnResult = 3;
			break;
		case 20:
			{
			ErrorManagerLog("Character '%s' already exists in Realm", gptParams->szName);
			D2MCPClose();
			Unicode awszText[128];
			Unicode awszName[128];
			Unicode::win2Unicode(awszName, gptParams->szName, 128);
			Unicode::sprintf(128, awszText, (const Unicode *)D2LangOrdinal10004(10048), awszName);
			MainMenusCancelBox((const WORD *)awszText, MainMenusOpenClassSelect, TRUE);
			return;
			}
		default:
			Unicode awszName[100];
			ErrorManagerLog("Error from MCP trying to create '%s' (err=%d)", gptParams->szName, D2MCPGetStatus());
			D2MCPClose();
			Unicode awszText[255];
			Unicode::strcpy(awszText, (const Unicode *)D2LangOrdinal10004(5214));
			Unicode awszText2[255];
			Unicode::strcpy(awszText2, (const Unicode *)D2LangOrdinal10004(5215));
			sprintf(szName, "%s", gptParams->szName);
			Unicode::toUnicode(awszName, szName, 100);
			Unicode::strcat(awszText, awszName);
			Unicode::strcat(awszText, awszText2);
			MainMenusOkBox((const WORD *)awszText, MainMenusOpenClassSelect);
			return;
		}
	}
	D2WinQuitLoop();
}

BOOL __stdcall MainMenusOnBoxButton(_PARAMS *ptMsg)
{
	if (gpfnPending)
		gpfnPending();
	return TRUE;
}

BOOL __stdcall MainMenusOnNewAccount(_PARAMS *ptMsg)
{
	char szRoot[1024];
	DWORD dwTotal;
	DWORD dwFree;
	DWORD dwBytes;
	DWORD dwSectors;
	const WORD *pwszAccount;
	const WORD *pwszPassword;
	DWORD i;

	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	pwszPassword = D2WinEditBoxGetString(sgptLoginPassword);
	Unicode::unicode2Win(BNET_ACCOUNT(gptParams), pwszAccount, 256);
	Unicode::unicode2Win(BNET_PASSWORD(gptParams), pwszPassword, 256);
	SafesockGetSavePath(szRoot, sizeof(szRoot));
	for (i = 0; i < sizeof(szRoot); i++)
	{
		if (szRoot[i] == '\\')
		{
			szRoot[i + 1] = 0;
			break;
		}
	}
	dwSectors = 0;
	dwBytes = 0;
	dwFree = 0;
	dwTotal = 0;
	GetDiskFreeSpaceA(szRoot, &dwSectors, &dwBytes, &dwFree, &dwTotal);
	if (!(dwFree * dwBytes * dwSectors >= 5000)) {
		MainMenusOkBox((const WORD *)StrGetStringByIndex(5149), MainMenusToCharSel);
		return TRUE; }
	sgfTermsForNewAccount = TRUE;
	return MainMenusOpenTerms();
}

void __fastcall MainMenusOpenChangePassword(void)
{
	D2WINCONTROL *ptChild;
	const char *pszAccount;

	Unicode::unicode2Win(BNET_ACCOUNT(gptParams), D2WinEditBoxGetString(sgptLoginAccount), 256);
	MainMenusBackground();
	MainMenusCreateChild(16);
	MainMenusCreateChild(17);
	MainMenusCreateChild(19);
	MainMenusCreateChild(20);
	ptChild = MainMenusCreateChild(21);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5224));
	ptChild = MainMenusCreateChild(22);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(10041));
	ptChild = MainMenusCreateChild(24);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(10042));
	ptChild = MainMenusCreateChild(25);
	D2WinTextBoxAddLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(10043));
	ptChild = MainMenusCreateChild(26);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(10040), 0, 0);
	sgptLoginAccount = MainMenusCreateChild(71);
	pszAccount = BNET_ACCOUNT(gptParams);
	D2WinEditBoxSetKeyProc(sgptLoginAccount, MainMenusNewAccountFilter);
	D2WinEditBoxSetMaxLength(sgptLoginAccount, 16);
	D2WinEditBoxSetStringUTF(sgptLoginAccount, pszAccount);
	sgptLoginPassword = MainMenusCreateChild(72);
	D2WinEditBoxSetKeyProc(sgptLoginPassword, MainMenusPasswordFilter);
	D2WinEditBoxSetMaxLength(sgptLoginPassword, 13);
	sgptLoginNewPassword = MainMenusCreateChild(73);
	D2WinEditBoxSetMaxLength(sgptLoginNewPassword, 13);
	sgptLoginPasswordAgain = MainMenusCreateChild(74);
	D2WinEditBoxSetMaxLength(sgptLoginPasswordAgain, 13);
	if (*pszAccount)
		D2WinSetKeyFocus(sgptLoginPassword);
	else
		D2WinSetKeyFocus(sgptLoginAccount);
	D2WinEditBoxSetTabNext(sgptLoginAccount, sgptLoginPassword);
	D2WinEditBoxSetTabNext(sgptLoginPassword, sgptLoginNewPassword);
	D2WinEditBoxSetTabNext(sgptLoginNewPassword, sgptLoginPasswordAgain);
	D2WinEditBoxSetTabNext(sgptLoginPasswordAgain, sgptLoginAccount);
	MainMenusCreateChild(75);
	MainMenusCreateChild(76);
}

static void __fastcall MainMenusErrorBox(int nString, PFNLAUNCHPENDING pfnAfter)
{
	MainMenusOkBox((const WORD *)StrGetStringByIndex(nString), pfnAfter);
}

BOOL __stdcall MainMenusOnNothing(_PARAMS *ptMsg)
{
	return TRUE;
}

BOOL __stdcall MainMenusOnReturn(_PARAMS *ptMsg)
{
	MainMenusOpenChangePassword();
	return TRUE;
}

BOOL __stdcall MainMenusOnLogin(_PARAMS *ptMsg)
{
	char szPattern[1024];
	char szPath[1024];
	const WORD *pwszAccount;
	const WORD *pwszPassword;
	HANDLE hFind;

	if (!ptMsg)
	{
		MainMenusOpen();
		return TRUE;
	}
	if (!D2WinChildGetEnabled(sgptLoginOk))
		return FALSE;
	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	pwszPassword = D2WinEditBoxGetString(sgptLoginPassword);
	Unicode::unicode2Win(BNET_ACCOUNT(gptParams), pwszAccount, 256);
	Unicode::unicode2Win(BNET_PASSWORD(gptParams), pwszPassword, 256);
	if (!BNetLogin(gptParams, FALSE, FALSE))
		return TRUE;
	SRegSaveString("Diablo II", "Last BNet", 0, BNET_ACCOUNT(gptParams));
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		D2SoundFastFadeAll();
		MainMenusClear();
		CharSelOpen();
	}
	else
	{
		SafesockGetSavePath(szPath, sizeof(szPath));
		sprintf(szPattern, "%s*.d2s", szPath);
		{ WIN32_FIND_DATAA tFind;
		hFind = FindFirstFileA(szPattern, &tFind); }
		if (hFind != INVALID_HANDLE_VALUE)
		{
			FindClose(hFind);
			D2SoundFastFadeAll();
			MainMenusClear();
			CharSelOpen();
		}
		else
			MainMenusOpenClassSelect();
	}
	return TRUE;
}

BOOL __stdcall MainMenusOnLoginTerms(_PARAMS *ptMsg)
{
	if (!D2WinChildGetEnabled(sgptLoginTerms))
		return FALSE;
	sgfTermsForNewAccount = FALSE;
	return MainMenusOpenTerms();
}

BOOL __stdcall MainMenusOnLoginExit(_PARAMS *ptMsg)
{
	MainMenusOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnNewAccountOk(_PARAMS *ptMsg)
{
	const WORD *pwszAccount;
	const WORD *pwszPassword;
	const WORD *pwszAgain;
	int nLength;

	if (!ptMsg)
		return MainMenusOnTermsDecline(ptMsg);
	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	pwszPassword = D2WinEditBoxGetString(sgptLoginPassword);
	pwszAgain = D2WinEditBoxGetString(sgptLoginPasswordAgain);
	D2LangUnicodeunicode2Win(BNET_ACCOUNT(gptParams), pwszAccount, 256);
	D2LangUnicodeunicode2Win(BNET_PASSWORD(gptParams), pwszPassword, 256);
	nLength = D2LangUnicodestrlen(pwszAccount);
	if (nLength < 2) { MainMenusErrorBox(5216, MainMenusOpenNewAccount); return TRUE; }
	if (nLength > 15) { MainMenusErrorBox(5217, MainMenusOpenNewAccount); return TRUE; }
	if (D2LangUnicodestrcmp(pwszPassword, pwszAgain)) { MainMenusErrorBox(5218, MainMenusOpenNewAccount); return TRUE; }
	nLength = D2LangUnicodestrlen(pwszPassword);
	if (nLength < 2) { MainMenusErrorBox(5219, MainMenusOpenNewAccount); return TRUE; }
	if (nLength > 20) { MainMenusErrorBox(5220, MainMenusOpenNewAccount); return TRUE; }
	MainMenusAccountConfirm();
	return TRUE;

}

BOOL __stdcall MainMenusOnTermsDecline(_PARAMS *ptMsg)
{
	if (sgfTermsForNewAccount == FALSE)
		MainMenusOpen();
	else
		MainMenusOpenLogin();
	sgfTermsForNewAccount = TRUE;
	return TRUE;
}

BOOL __stdcall MainMenusOnChangePassword(_PARAMS *ptMsg)
{
	const WORD *pwszAccount;
	const WORD *pwszPassword;
	const WORD *pwszNewPassword;
	const WORD *pwszAgain;
	const WORD *pwszText;
	int nLength;

	if (!ptMsg)
	{
		MainMenusOpenLogin();
		return TRUE;
	}
	pwszAccount = D2WinEditBoxGetString(sgptLoginAccount);
	pwszPassword = D2WinEditBoxGetString(sgptLoginPassword);
	pwszNewPassword = D2WinEditBoxGetString(sgptLoginNewPassword);
	pwszAgain = D2WinEditBoxGetString(sgptLoginPasswordAgain);
	D2LangUnicodeunicode2Win(BNET_ACCOUNT(gptParams), pwszAccount, 256);
	D2LangUnicodeunicode2Win(gszNewPassword, pwszPassword, 256);
	D2LangUnicodeunicode2Win(BNET_PASSWORD(gptParams), pwszNewPassword, 256);
	nLength = D2LangUnicodestrlen(pwszAccount);
	if (nLength < 2)
	{
		pwszText = (const WORD *)StrGetStringByIndex(5216);
		MainMenusCancelBox(pwszText, MainMenusOpenChangePassword, TRUE);
		return TRUE;
	}
	if (nLength > 15) { MainMenusErrorBox(5217, MainMenusOpenChangePassword); return TRUE; }
	if (D2LangUnicodestrcmp(pwszNewPassword, pwszAgain)) { MainMenusErrorBox(5218, MainMenusOpenChangePassword); return TRUE; }
	nLength = D2LangUnicodestrlen(pwszNewPassword);
	if (nLength < 2) { MainMenusErrorBox(5219, MainMenusOpenChangePassword); return TRUE; }
	if (nLength > 20) { MainMenusErrorBox(5220, MainMenusOpenChangePassword); return TRUE; }
	gfConnectBoxCancelled = FALSE;
	if (!BNetLogin(gptParams, FALSE, TRUE))
	{
		if (gfConnectBoxCancelled)
			MainMenusOpenChangePassword();
		return TRUE;
	}
	SRegSaveString("Diablo II", "Last BNet", 0, BNET_ACCOUNT(gptParams));
	MainMenusDestroyBoxChildren();
	D2SoundFastFadeAll();
	MainMenusClear();
	CharSelOpen();
	return TRUE;
}

BOOL __stdcall MainMenusOnToLoginScreen(_PARAMS *ptMsg)
{
	MainMenusOpenLogin();
	return TRUE;
}

int __fastcall MainMenusRealmState(void)
{
	DWORD dwResult;

	if (sgfRealmFailed)
		return 1;
	if (!D2MCPGetThread())
		return 2;
	dwResult = WaitForSingleObject(D2MCPGetThread(), 0);
	switch (dwResult)
	{
	case WAIT_OBJECT_0:
		return 0;
	case WAIT_TIMEOUT:
		return 3;
	case WAIT_FAILED:
		return 2;
	}
	return 2;
}

int __fastcall MainMenusConnectRealm(const char *pszRealm, BOOL fAsync)
{
	D2COMINTREPLY *ptReply;
	const WORD *pwszText;
	int nState;

	if (*pszRealm && gptParams->szRealm[0] && !strcmp(pszRealm, gptParams->szRealm) && D2MCPIsConnected())
		return 0;
	if (!fAsync)
		MainMenusWaitBox();
	D2MCPClose();
	sgfRealmFailed = FALSE;
	if (!*pszRealm)
	{
		gptParams->szRealm[0] = 0;
		gptParams->szCharRealm[0] = 0;
		return 0;
	}
	ptReply = NULL;
	if (gptComInt != NULL)
		ptReply = gptComInt->pfnRequestRealmLogon(pszRealm, "password");
	if (ptReply == NULL)
	{
		pwszText = (const WORD *)StrGetStringByIndex(5210);
		MainMenusCancelBox(pwszText, MainMenusToCharSel, TRUE);
		return 2;
	}
	if (ptReply->dwLength == 8)
	{
		if (ptReply->dwReason == 70)
			MainMenusErrorBox(5133, MainMenusToCharSel);
		else
			MainMenusErrorBox(5210, MainMenusToCharSel);
		return 2;
	}
	SStrCopy(gptParams->szRealm, pszRealm, 128);
	SStrCopy(gptParams->szCharRealm, pszRealm, 128);
	D2MCPConnect(&ptReply->field_04);
	nState = 3;
	if (!fAsync)
	{
		D2WinLoop(MainMenusRealmLoop);
		nState = MainMenusRealmState();
		MainMenusDestroyBoxChildren();
	}
	return nState;
}

BOOL __stdcall MainMenusRealmLoop(DWORD dwArg)
{
	if (MainMenusWaitCancelled())
	{
		sgfRealmFailed = TRUE;
		D2WinQuitLoop();
		return TRUE;
	}
	if (MainMenusRealmState() != 3)
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall MainMenusOnAccountCreate(_PARAMS *ptMsg)
{
	char szPattern[1024];
	char szSave[1024];
	HANDLE hFind;

	gfConnectBoxCancelled = FALSE;
	if (!BNetLogin(gptParams, TRUE, FALSE))
	{
		if (gfConnectBoxCancelled)
			MainMenusOpenLogin();
		return TRUE;
	}
	SRegSaveString("Diablo II", "Last BNet", 0, BNET_ACCOUNT(gptParams));
	SafesockGetSavePath(szSave, 1024);
	sprintf(szPattern, "%s*.d2s", szSave);
	{
		WIN32_FIND_DATAA tFind;

		hFind = FindFirstFileA(szPattern, &tFind);
	}
	if (hFind != INVALID_HANDLE_VALUE)
	{
		FindClose(hFind);
		D2SoundFastFadeAll();
		MainMenusClear();
		CharSelOpen();
		return TRUE;
	}
	MainMenusOpenClassSelect();
	return TRUE;
}

BOOL __stdcall MainMenusOnAccountCancel(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	MainMenusOpenLogin();
	return TRUE;
}

static void __fastcall MainMenusAccountConfirm(void)
{
	D2WINCONTROL *ptChild;
	DWORD eFont;
	int nHeight;
	int nSpacing;

	MainMenusSkyStill();
	MainMenusCreateBoxChild(59);
	MainMenusCreateBoxChild(81);
	MainMenusCreateBoxChild(82);
	ptChild = MainMenusCreateBoxChild(77);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5227), 0, 0);
	ptChild = MainMenusCreateBoxChild(78);
	eFont = D2WinFontSet(5);
	nHeight = D2WinFontGetHeight();
	D2WinFontSet(eFont);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5228), 0, 0);
	nSpacing = -nHeight / 10;
	D2WinTextBoxSetLineSpacing(ptChild, nSpacing, 0);
	ptChild = MainMenusCreateBoxChild(79);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5229), 0, 0);
	D2WinTextBoxSetLineSpacing(ptChild, nSpacing, 0);
	ptChild = MainMenusCreateBoxChild(80);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5230), 0, 0);
}

void __fastcall MainMenusLoadClassCels(void)
{
	char szPath[260];

	if (sghCel1002ddec)
		return;
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\MediumSelButtonBlank", "DATA\\GLOBAL");
	sghCel1002de00 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\CharacterCreate", "DATA\\GLOBAL");
	sghCel1002ddec = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\fire", "DATA\\GLOBAL");
	sghCel1002ddf0 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\textbox", "DATA\\GLOBAL");
	sghCel1002de54 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\clickbox", "DATA\\GLOBAL");
	sghCel1002de58 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\amnu1", "DATA\\GLOBAL");
	sgahCel1002de74[0] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\amnu2", "DATA\\GLOBAL");
	sgahCel1002de74[1] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\amfw", "DATA\\GLOBAL");
	sgahCel1002de74[2] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\amnu3", "DATA\\GLOBAL");
	sgahCel1002de74[3] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\amazon\\ambw", "DATA\\GLOBAL");
	sgahCel1002de74[4] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nenu1", "DATA\\GLOBAL");
	sgahCel1002de88[0] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nenu2", "DATA\\GLOBAL");
	sgahCel1002de88[1] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nefw", "DATA\\GLOBAL");
	sgahCel1002de88[2] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nenu3", "DATA\\GLOBAL");
	sgahCel1002de88[3] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nebw", "DATA\\GLOBAL");
	sgahCel1002de88[4] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\banu1", "DATA\\GLOBAL");
	sgahCel1002de9c[0] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\banu2", "DATA\\GLOBAL");
	sgahCel1002de9c[1] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\bafw", "DATA\\GLOBAL");
	sgahCel1002de9c[2] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\banu3", "DATA\\GLOBAL");
	sgahCel1002de9c[3] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\babw", "DATA\\GLOBAL");
	sgahCel1002de9c[4] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sonu1", "DATA\\GLOBAL");
	sgahCel1002deb0[0] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sonu2", "DATA\\GLOBAL");
	sgahCel1002deb0[1] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sofw", "DATA\\GLOBAL");
	sgahCel1002deb0[2] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sonu3", "DATA\\GLOBAL");
	sgahCel1002deb0[3] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sobw", "DATA\\GLOBAL");
	sgahCel1002deb0[4] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\panu1", "DATA\\GLOBAL");
	sgahCel1002dec4[0] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\panu2", "DATA\\GLOBAL");
	sgahCel1002dec4[1] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\pafw", "DATA\\GLOBAL");
	sgahCel1002dec4[2] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\panu3", "DATA\\GLOBAL");
	sgahCel1002dec4[3] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\pabw", "DATA\\GLOBAL");
	sgahCel1002dec4[4] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sofws", "DATA\\GLOBAL");
	sgahCel1002df08[0] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sonu3s", "DATA\\GLOBAL");
	sgahCel1002df08[1] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\sorceress\\sobws", "DATA\\GLOBAL");
	sgahCel1002df08[2] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nefws", "DATA\\GLOBAL");
	sgahCel1002def4[0] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nenu3s", "DATA\\GLOBAL");
	sgahCel1002def4[1] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\necromancer\\nebws", "DATA\\GLOBAL");
	sgahCel1002def4[2] = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\barbarian\\bafws", "DATA\\GLOBAL");
	sghCel1002df1c = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\ui\\FrontEnd\\paladin\\pafws", "DATA\\GLOBAL");
	sghCel1002df30 = (HCELFILE)D2WinArchiveLoadCel(szPath, 0);
}

BOOL __stdcall MainMenusOnDifficultyCancel(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	return TRUE;
}

void __fastcall MainMenusAdjustLayout(void)
{
	if (StrGetUseLanguage() == 9)
	{
		sgatControls[63].nY = 155;
		sgatControls[21].nY = 334;
		sgatControls[22].nY = 388;
		sgatControls[23].nY = 442;
		sgatControls[26].nY = 240;
		sgatControls[27].nY = 326;
		sgatControls[77].nY = 156;
		sgatControls[134].nY = 526;
		sgatControls[135].nY = 575;
		sgatControls[183].nY = 70;
		sgatControls[192].nY = 238;
	}
}
