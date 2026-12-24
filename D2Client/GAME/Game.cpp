#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\Game.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#define WM_MOUSEWHEEL 522
#define WM_XBUTTONDOWN 523
#define WM_XBUTTONUP 524
#define GAME_FRAME_RATE 25

static void __stdcall GameOnClose(_PARAMS *ptMsg);
static void __stdcall GameOnLButtonDown(_PARAMS *ptMsg);
static void __stdcall GameOnLButtonUp(_PARAMS *ptMsg);
static void __stdcall GameOnRButtonDown(_PARAMS *ptMsg);
static void __stdcall GameOnRButtonUp(_PARAMS *ptMsg);
static void __stdcall GameOnMouseWheel(_PARAMS *ptMsg);
static void __stdcall GameOnMButtonUp(_PARAMS *ptMsg);
static void __stdcall GameOnMButtonDown(_PARAMS *ptMsg);
static void __stdcall GameOnXButtonDown(_PARAMS *ptMsg);
static void __stdcall GameOnXButtonUp(_PARAMS *ptMsg);
static void __stdcall GameOnSysCommand(_PARAMS *ptMsg);
static void __stdcall GameOnKeyIgnore(_PARAMS *ptMsg);
static void __stdcall GameOnActivateApp(_PARAMS *ptMsg);
void __fastcall GameInit(void);
static void __fastcall GameDrawGame(DWORD dwArg);
BOOL __stdcall GameDrawLeaveReason(DWORD dwCount);
static void __fastcall GameUpdateFrame(void);
DWORD __stdcall GameOpenServerThread(LPVOID pArg);
static void __stdcall GameOnSlideButton(_PARAMS *ptMsg);
static void __stdcall GameOnSlideKey(_PARAMS *ptMsg);
BOOL __stdcall GameDrawSlideShow(DWORD dwCount);
static void __stdcall GameOnEndButtonDown(_PARAMS *ptMsg);
static void __stdcall GameOnEndButtonUp(_PARAMS *ptMsg);
static void __stdcall GameOnEndKey(_PARAMS *ptMsg);
BOOL __stdcall GameDrawEndGame(DWORD dwCount);
static void __fastcall GameOptionNoSave(INIT_PARAMS *ptParams);
static void __fastcall GameOptionAct(INIT_PARAMS *ptParams);
static void __fastcall GameOptionServer(INIT_PARAMS *ptParams);
static void __fastcall GameOptionBattleNetIp(INIT_PARAMS *ptParams);
static void __fastcall GameOptionMcpIp(INIT_PARAMS *ptParams);
static void __fastcall GameOptionClass(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyC(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyD(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyB(INIT_PARAMS *ptParams);
static void __fastcall GameOptionWindow(INIT_PARAMS *ptParams);
static void __fastcall GameOption3dfx(INIT_PARAMS *ptParams);
static void __fastcall GameOptionOpenGL(INIT_PARAMS *ptParams);
static void __fastcall GameOptionD3D(INIT_PARAMS *ptParams);
static void __fastcall GameOptionRave(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyA(INIT_PARAMS *ptParams);
static void __fastcall GameOptionGamma(INIT_PARAMS *ptParams);
static void __fastcall GameOptionVSync(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyE(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyJ(INIT_PARAMS *ptParams);
static void __fastcall GameOptionFrameRate(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyF(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyG(INIT_PARAMS *ptParams);
static void __fastcall GameOptionLog(INIT_PARAMS *ptParams);
static void __fastcall GameOptionSeed(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyH(INIT_PARAMS *ptParams);
static void __fastcall GameOptionName(INIT_PARAMS *ptParams);
static void __fastcall GameOptionRealm(INIT_PARAMS *ptParams);
static void __fastcall GameOptionSetEnvFlag(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyI(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyM(INIT_PARAMS *ptParams);
static void __fastcall GameOptionCTemp(INIT_PARAMS *ptParams);
static void __fastcall GameOptionComInt(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyK(INIT_PARAMS *ptParams);
static void __fastcall GameOptionEmptyL(INIT_PARAMS *ptParams);
static void __fastcall GameOptionNoCompress(INIT_PARAMS *ptParams);
static void __fastcall GameOptionTxt(INIT_PARAMS *ptParams);
void __fastcall SelectResetMonsterClasses(void);
PFNGAMEDRAW sgapfnDrawMode[3] =
{
	GameDrawGame,
	DiscPlayDraw,
	DiscCinematicsDraw,
};
int sgnStartNext = 5;
DWORD sgdwFrameMs = 1000 / GAME_FRAME_RATE;
char sgszServer[260] = "207.82.87.243";
char sgszServerType4[260] = "207.82.87.139";
char sgszMcpIp[260] = "207.82.87.133";
GAMESLIDE sgatSlides[10] =
{
	{ 0, NULL, 0, { 0 }, "screen01" },
	{ 0, NULL, 0, { 0 }, "screen02" },
	{ 0, NULL, 0, { 0 }, "screen03" },
	{ 0, NULL, 0, { 0 }, "screen04" },
	{ 0, NULL, 0, { 0 }, "screen05" },
	{ 0, NULL, 0, { 0 }, "screen06" },
	{ 0, NULL, 0, { 0 }, "screen07" },
	{ 0, NULL, 0, { 0 }, "screen08" },
	{ 0, NULL, 0, { 0 }, "screen09" },
	{ 0, NULL, 0, { 0 }, "screen10" },
};
int sgnSlides = 10;
BYTE sgab100f6b84[4] = { 1 };
DWORD sgdwLeftButtonState = 16;
DWORD sgdwRightButtonState = 16;
int sgnClearScreenFrames = 1;
CLIENTMSGHANDLER sgatGameHandlers[10] =
{
	{ 0, WM_LBUTTONDOWN, GameOnLButtonDown },
	{ 0, WM_LBUTTONUP, GameOnLButtonUp },
	{ 0, WM_RBUTTONDOWN, GameOnRButtonDown },
	{ 0, WM_RBUTTONUP, GameOnRButtonUp },
	{ 3, VK_LWIN, GameOnKeyIgnore },
	{ 3, VK_RWIN, GameOnKeyIgnore },
	{ 3, VK_APPS, GameOnKeyIgnore },
	{ 0, WM_SYSCOMMAND, GameOnSysCommand },
	{ 0, WM_CLOSE, GameOnClose },
	{ 0, WM_ACTIVATEAPP, GameOnActivateApp },
};
CLIENTMSGHANDLER sgatWheelHandlers[1] =
{
	{ 0, WM_MOUSEWHEEL, GameOnMouseWheel },
};
CLIENTMSGHANDLER sgatMButtonHandlers[2] =
{
	{ 0, WM_MBUTTONUP, GameOnMButtonUp },
	{ 0, WM_MBUTTONDOWN, GameOnMButtonDown },
};
CLIENTMSGHANDLER sgatXButtonHandlers[2] =
{
	{ 0, WM_XBUTTONDOWN, GameOnXButtonDown },
	{ 0, WM_XBUTTONUP, GameOnXButtonUp },
};
CLIENTMSGHANDLER sgatMsWheelHandlers[1] =
{
	{ 0, 0, GameOnMouseWheel },
};
int sgnViewX = -1;
int sgnViewY = -1;
WORD sgawLeaveText[28] =
{
	5365, 5366, 5367, 5368, 5369, 5371, 5370, 5357, 5358, 5372, 5373, 5374,
	5375, 5376, 5377, 5378, 5379, 5380, 5381, 5360, 5364, 5363, 5362, 5361,
	5359, 10101, 10102,
};
int sgnPlayerThreshold = 4;
CLIENTMSGHANDLER sgatGameHandlers6ca0[7] =
{
	{ 0, WM_LBUTTONDOWN, GameOnSlideButton },
	{ 0, WM_RBUTTONDOWN, GameOnSlideButton },
	{ 0, WM_KEYDOWN, GameOnSlideKey },
	{ 0, WM_ACTIVATEAPP, GameOnActivateApp },
	{ 3, VK_LWIN, GameOnKeyIgnore },
	{ 3, VK_RWIN, GameOnKeyIgnore },
	{ 3, VK_APPS, GameOnKeyIgnore },
};
CLIENTMSGHANDLER sgatGameHandlers6cf8[9] =
{
	{ 0, WM_LBUTTONDOWN, GameOnEndButtonDown },
	{ 0, WM_RBUTTONDOWN, GameOnEndButtonDown },
	{ 0, WM_LBUTTONUP, GameOnEndButtonUp },
	{ 0, WM_RBUTTONUP, GameOnEndButtonUp },
	{ 0, WM_KEYDOWN, GameOnEndKey },
	{ 0, WM_ACTIVATEAPP, GameOnActivateApp },
	{ 3, VK_LWIN, GameOnKeyIgnore },
	{ 3, VK_RWIN, GameOnKeyIgnore },
	{ 3, VK_APPS, GameOnKeyIgnore },
};
BOOL sgfOptionsOk = 1;

PFNGAMEOPTION sgapfnOptions[47] =
{
	GameOptionWindow,
	GameOption3dfx,
	GameOptionOpenGL,
	GameOptionD3D,
	GameOptionRave,
	GameOptionEmptyA,
	GameOptionGamma,
	GameOptionVSync,
	GameOptionFrameRate,
	GameOptionServer,
	GameOptionServer,
	GameOptionServer,
	GameOptionServer,
	GameOptionServer,
	GameOptionBattleNetIp,
	GameOptionMcpIp,
	GameOptionClass,
	GameOptionClass,
	GameOptionClass,
	GameOptionClass,
	GameOptionClass,
	GameOptionEmptyB,
	GameOptionName,
	GameOptionRealm,
	GameOptionCTemp,
	GameOptionEmptyC,
	GameOptionEmptyD,
	GameOptionEmptyE,
	GameOptionEmptyF,
	GameOptionEmptyG,
	GameOptionAct,
	GameOptionLog,
	GameOptionEmptyH,
	GameOptionNoSave,
	GameOptionSeed,
	GameOptionSetEnvFlag,
	GameOptionEmptyI,
	GameOptionEmptyJ,
	GameOptionEmptyK,
	NULL,
	GameOptionEmptyL,
	GameOptionEmptyM,
	GameOptionComInt,
	GameOptionServer,
	NULL,
	GameOptionNoCompress,
	GameOptionTxt,
};
WORD sgwClientGameId;
DWORD sgdwWorkerThreadId;
CLIENTGAMEDATA sgtGame;
DWORD sgdwActLeaveTick;
static struct
{
	CRITICAL_SECTION tCrit;
	int nLeaveReason;
} sgtGameCritBlock;
typedef CRITICAL_SECTION T_sgtCrit;
#define sgtCrit (*(T_sgtCrit *)((BYTE *)&sgtGameCritBlock + 0))
typedef int T_sgnLeaveReason;
#define sgnLeaveReason (*(T_sgnLeaveReason *)((BYTE *)&sgtGameCritBlock + 24))
char gszRealm[32];
char gszPlrName[16];
DWORD sgdwGameUnused;
HANDLE sghWorkerThreadHandle;
DWORD sgdwServerTicket;
BYTE gbPlayerType;
DWORD sgadwGameOsBlock[50] = { 0 };
typedef char T_sgszGameName[24];
#define sgszGameName (*(T_sgszGameName *)((BYTE *)&sgadwGameOsBlock + 0))
typedef OSVERSIONINFOA T_sgtOsVersion;
#define sgtOsVersion (*(T_sgtOsVersion *)((BYTE *)&sgadwGameOsBlock + 24))
typedef GAMEINT1012EDC4 *T_sgptComInt;
#define sgptComInt (*(T_sgptComInt *)((BYTE *)&sgadwGameOsBlock + 172))
typedef DWORD T_sgdwGameLoadTick;
#define sgdwGameLoadTick (*(T_sgdwGameLoadTick *)((BYTE *)&sgadwGameOsBlock + 176))
typedef BOOL T_sgfColor;
#define sgfColor (*(T_sgfColor *)((BYTE *)&sgadwGameOsBlock + 180))
typedef BOOL T_sgfSlideShow;
#define sgfSlideShow (*(T_sgfSlideShow *)((BYTE *)&sgadwGameOsBlock + 184))
typedef BOOL T_sgfEndGameQueued;
#define sgfEndGameQueued (*(T_sgfEndGameQueued *)((BYTE *)&sgadwGameOsBlock + 188))
typedef BOOL T_sgfEndGameDone;
#define sgfEndGameDone (*(T_sgfEndGameDone *)((BYTE *)&sgadwGameOsBlock + 192))
typedef BYTE T_sgbDifficulty;
#define sgbDifficulty (*(T_sgbDifficulty *)((BYTE *)&sgadwGameOsBlock + 196))
int gnGameType = 0;
DWORD sgdwGameUnused1012ede4 = 0;
BOOL sgfServerSessionOpen = 0;
BOOL sgfInGame = 0;
BOOL sgfLeave = 0;
BOOL sgfActLeft = 0;
BOOL sgfVideoLeave107 = 0;
BOOL sgfLeaveAfterVideo107 = 0;
DWORD sgdwGameList = 0;
DWORD ghAct = 0;
GAME1012EE00 *sgptGameSeeds = 0;
DWORD sgdwInitLevel = 0;
DWORD sgdwView = 0;
BYTE sgbSlide = 0;
BOOL sgfOsVersion = 0;
DWORD sgdwLeaveFrames = 0;
BOOL sgfThreadStop = 0;
BOOL sgfThreadGo = 0;
BOOL sgfLeftButtonDown = 0;
BOOL sgfRightButtonDown = 0;
BOOL sgfClickUsed = 0;
BOOL sgfRunKeyHeld = 0;
BOOL sgfAlwaysRun = 0;
BOOL sgfStandStillKeyHeld = 0;
DWORD sgdwGameFlagUnused44 = 0;
BOOL sgfLeftButtonRepeat = 0;
BOOL sgfRightButtonRepeat = 0;
int sgnWheelTurn = 0;
BYTE sgbEnvCyclePending = 0;
BOOL sgfLeaveSent = 0;
int sgnViewDX = 0;
int sgnViewDY = 0;
int sgnFrameSkip = 0;
BOOL sgfEndButtonHeld = 0;
HCELFILE sghEndGame = 0;
HCELFILE sghEndGameOk = 0;
#include "GameTbl.h"

#define SM_MOUSEWHEELPRESENT_	75

CLIENTGAMEDATATBL sgtDatTbl;

void __fastcall GameSetRunKeyHeld(BOOL fValue)
{
	sgfRunKeyHeld = fValue;
}

BOOL __fastcall GameGetRunKeyHeld(void)
{
	return sgfRunKeyHeld;
}

void __fastcall GameSetAlwaysRun(BOOL fValue)
{
	sgfAlwaysRun = fValue;
}

BOOL __fastcall GameGetAlwaysRun(void)
{
	return sgfAlwaysRun;
}

void __fastcall GameSetStandStillKeyHeld(BOOL fValue)
{
	sgfStandStillKeyHeld = fValue;
}

BOOL __fastcall GameGetStandStillKeyHeld(void)
{
	return sgfStandStillKeyHeld;
}

DWORD __fastcall GameClickFlags(void)
{
	DWORD dwFlags;

	dwFlags = 0;
	if (sgfRunKeyHeld)
		dwFlags = 8;
	if (sgfAlwaysRun)
		dwFlags |= 8;
	if (sgfStandStillKeyHeld)
		dwFlags |= 4;
	return dwFlags;
}

void __fastcall GameSetClickUsed(void)
{
	sgfClickUsed = TRUE;
}

DWORD __fastcall GameGetLeftButtonState(void)
{
	return sgdwLeftButtonState;
}

DWORD __fastcall GameGetRightButtonState(void)
{
	return sgdwRightButtonState;
}

BOOL __fastcall GameGetLeftButtonDown(void)
{
	return sgfLeftButtonDown;
}

static void __stdcall GameOnClose(_PARAMS *ptMsg)
{
	sgfRunKeyHeld = FALSE;
	if (sgfLeave)
	{
		UIShutdownPanelFiles();
		SelectResetMonsterClasses();
		ptMsg->dwHandled = 0;
		return;
	}
	MsgSendEndGameAndLeave();
	sgfLeaveSent = TRUE;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
}

static __inline void GameReleaseLeftButton(void)
{
	sgdwLeftButtonState = 16;
	sgfLeftButtonDown = FALSE;
	sgfLeftButtonRepeat = FALSE;
	sgfClickUsed = FALSE;
	SelectReleaseHold();
	if (sgfInGame && UnitGetPlayer()->eType == UNIT_PLAYER)
		PlayerOnMouseButton(2, CursorGetX(), CursorGetY(), (WORD)GameClickFlags());
}

static void __stdcall GameOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	DWORD dwFlags;

	sgdwLeftButtonState = 4;
	sgfClickUsed = FALSE;
	SelectReleaseHold();
	if (!sgfInGame)
		return;
	sgfLeftButtonDown = TRUE;
	ptPlayer = UnitGetPlayer();
	dwFlags = GameClickFlags();
	if (ptPlayer->eType == UNIT_PLAYER)
		sgfLeftButtonDown = PlayerOnMouseButton(0, LOWORD(ptMsg->dwLParam), ptMsg->dwLParam >> 16, (WORD)dwFlags);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}
BOOL __fastcall GameTestLeftButtonRepeat(void)
{
	return sgfLeftButtonRepeat != FALSE;
}

BOOL __fastcall GameTestRightButtonRepeat(void)
{
	return sgfRightButtonRepeat != FALSE;
}

static void __stdcall GameOnLButtonUp(_PARAMS *ptMsg)
{
	GameReleaseLeftButton();
}

static void __stdcall GameOnRButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	DWORD dwFlags;
	BOOL fLeft;
	BOOL fRight;
	int nX;
	int nY;

	sgdwRightButtonState = 4;
	sgfClickUsed = FALSE;
	SelectReleaseHold();
	if (!sgfInGame)
		return;
	if (ScrollGetSplit() == 3)
		return;
	nY = (int)(ptMsg->dwLParam >> 16);
	nX = LOWORD(ptMsg->dwLParam);
	fLeft = FALSE;
	if (ScrollGetSplit() == 2 && nX > 0 && nX < gnScreenWidth / 2 && nY > 0 && nY < gnScreenHeight - 47)
		fLeft = TRUE;
	fRight = FALSE;
	if (ScrollGetSplit() == 1 && nX > gnScreenWidth / 2 && nX < gnScreenWidth && nY > 0 && nY < gnVisibleHeight)
		fRight = TRUE;
	if (!fLeft && !fRight)
	{
		sgfRightButtonDown = TRUE;
		ptPlayer = UnitGetPlayer();
		dwFlags = GameClickFlags();
		if (ptPlayer->eType == UNIT_PLAYER)
			sgfRightButtonDown = PlayerOnMouseButton(3, LOWORD(ptMsg->dwLParam), ptMsg->dwLParam >> 16, (WORD)dwFlags);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnRButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;

	sgdwRightButtonState = 16;
	sgfRightButtonDown = FALSE;
	sgfRightButtonRepeat = TRUE;
	sgfClickUsed = FALSE;
	SelectReleaseHold();
	if (!sgfInGame)
		return;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer->eType == UNIT_PLAYER)
		sgfRightButtonDown = PlayerOnMouseButton(5, LOWORD(ptMsg->dwLParam), ptMsg->dwLParam >> 16, (WORD)ptMsg->dwWParam);
	if (StatsUnitGetZero(ptPlayer))
		MsgSendCommand(18);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnMouseWheel(_PARAMS *ptMsg)
{
	int nTurn;

	if (!sgfInGame)
		return;
	sgnWheelTurn += (short)(ptMsg->dwWParam >> 16);
	nTurn = sgnWheelTurn;
	if (abs(nTurn) >= 120)
	{
		UICmdTblOnMouseWheel(nTurn / 120);
		sgnWheelTurn = 0;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnMButtonUp(_PARAMS *ptMsg)
{
	if (!sgfInGame)
		return;
	UICmdTblOnMouseThirdLift();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnMButtonDown(_PARAMS *ptMsg)
{
	if (!sgfInGame)
		return;
	UICmdTblOnMouseThirdDown();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnXButtonDown(_PARAMS *ptMsg)
{
	WORD wButton;

	if (!sgfInGame)
		return;
	wButton = (WORD)(ptMsg->dwWParam >> 16);
	if (wButton == 1)
		UICmdTblOnMouseFourthDown();
	else if (wButton == 2)
		UICmdTblOnMouseFifthDown();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnXButtonUp(_PARAMS *ptMsg)
{
	WORD wButton;

	if (!sgfInGame)
		return;
	wButton = (WORD)(ptMsg->dwWParam >> 16);
	if (wButton == 1)
		UICmdTblOnMouseFourthLift();
	else if (wButton == 2)
		UICmdTblOnMouseFifthLift();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnSysCommand(_PARAMS *ptMsg)
{
	WORD wCommand;

	wCommand = (WORD)ptMsg->dwWParam & 65520;
	if (wCommand == SC_TASKLIST || wCommand == SC_KEYMENU || (wCommand == SC_MOVE && D2GfxWindowTestFullScreen()))
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}

static void __stdcall GameOnKeyIgnore(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnActivateApp(_PARAMS *ptMsg)
{
	if (ptMsg->dwWParam)
	{
		UIChangeState(13, 1, 0);
		sgfStandStillKeyHeld = FALSE;
		SelectClear();
		D2WinPaletteRefresh(0);
	}
	else
	{
		if (UICmdTblHasKey(34, 1) && !(GetAsyncKeyState(UICmdTblFindKey(34, 1)) & 32768))
			sgfRunKeyHeld = FALSE;
		if (sgdwLeftButtonState != 16)
			GameReleaseLeftButton();
		if (sgdwRightButtonState != 16)
		{
			sgdwRightButtonState = 16;
			sgfRightButtonDown = FALSE;
			sgfRightButtonRepeat = TRUE;
			sgfClickUsed = FALSE;
			SelectReleaseHold();
			if (StatsUnitGetZero(UnitGetPlayer()))
				MsgSendCommand(18);
		}
	}
	ptMsg->dwHandled = 0;
}

static __inline DWORD GameGetBlankScreen(DWORD hRoom)
{
	LEVELDATAREC *ptLevelData;

	if (!hRoom)
		return 0;
	ptLevelData = (LEVELDATAREC *)LvlTblsGetLevelData(D2CommonDungeonRoomGetLevelId(hRoom));
#line 1516
	D2ASSERT(ptLevelData);
	return ptLevelData->BlankScreen;
}

void __fastcall GameEmptyUnused(void)
{
}

void __cdecl GameCloseAutomapOrPanels(void)
{
	if (!sgfInGame)
		return;
	if (UICloseOpenPanels(0, 1))
		return;
	UIAutomapResetOffset(0);
	UICloseOpenPanels(1, 0);
}

void __fastcall GameSetActEnvCycle(void)
{
	if (ghAct)
	{
		EnvSetCycle(ghAct, UnitGetControlRoom(), 5, 0, 1);
		return;
	}
	sgbEnvCyclePending = 1;
}

void __fastcall GameExtendLatenessGrace(DWORD dwMs);

void __fastcall GameCreateAct(BYTE bAct, DWORD dwSeed, DWORD dwObjectSeed, DWORD dwInitLevel)
{
	char szFile[60];
	char szSeed[40];
	DWORD dwMissile;
	DWORD hTiles;
	BYTE bNextAct;
	int i, j;

	bNextAct = bAct + 1;

	for (i = 0; i < 36; i++)
	{
		if (LvlTblsTestLevelTypeAct(i, bNextAct))
		{
			for (j = 0; j < 32; j++)
			{
				LvlTblsGetLevelTypeFile(i, j, szFile);
				if (szFile[0] != '0' && szFile[0] != '\0')
					D2CMPTileProjectsGet(&hTiles, szFile);
			}
		}
	}
	D2CMPTileProjectsGet(&hTiles, "data\\global\\tiles\\act1\\barracks\\warp.dt1");
	D2CMPTileProjectsGet(&hTiles, "data\\global\\tiles\\act1\\outdoors\\blank.dt1");
	if (ghAct)
		DungeonFreeAct(ghAct);
	ghAct = DungeonNewAct(bAct, dwSeed, 1, 0, 0, dwInitLevel, UIAutomapOnRoomBuilt, AutoMapAddTown);
	if (sgbEnvCyclePending && (BYTE)bAct == 1 && ghAct)
		EnvSetCycle(ghAct, UnitGetControlRoom(), 5, 0, 1);
	sgbEnvCyclePending = 0;
	UISetLoadingAct((BYTE)bAct);
	UIDrawLoadingScreen(1);
	memset(sgptGameSeeds, 0, sizeof(GAME1012EE00));
	sgptGameSeeds->dwSeed = dwSeed;
	sgptGameSeeds->dwObjectSeed = dwObjectSeed;
	UIAutomapSetColors();
	DLightMapInit();
	UIResetActPanels();
	sgdwInitLevel = dwInitLevel;
	MonRegionGet((BOOL *)&dwMissile);
	if (dwMissile)
	{
		GfxFreeActCofTable();
		GfxLoadActPaletteShifts(bAct);
		GfxLoadActCofTable(bAct);
	}
	sprintf(szSeed, "Seed: %d", dwSeed);
	ErrorManagerLog(szSeed);
	sgnClearScreenFrames = 1;
	GameExtendLatenessGrace(10000);
}

void __stdcall GameOnFatalError(DWORD dwFile, DWORD dwLine, DWORD dwExpression)
{
	D2GfxWindowDestroy();
	D2GfxRelease();
}

void __fastcall GameSetLeaveSent(BOOL fValue)
{
	sgfLeaveSent = fValue;
}

BOOL __fastcall GameGetLeaveSent(void)
{
	return sgfLeaveSent;
}

void __fastcall GameColorLoad(void);
static void __fastcall GameDrawGame(DWORD dwArg);

void __fastcall UIRestartLoadResolution(void);

void __fastcall GameInit(void)
{
	DWORD *pdw;
	int i;

	pdw = (DWORD *)&sgtGame;
	for (i = 0; i < 30; i++)
		pdw[i] = 0;
	sgfLeaveAfterVideo107 = FALSE;
	sgfVideoLeave107 = FALSE;
	sgfEndGameDone = FALSE;
	sgfActLeft = FALSE;
	sgfStandStillKeyHeld = FALSE;
	MemPoolSystemInit(&sgtGame.dwMemPool, "Client Pool System", 262144, 4096);
	UnitChangeControlUnit(NULL);
	GameColorLoad();
	if (!sgdwView)
		sgdwView = ViewCreate();
	UIRestartLoadResolution();
	UIBeginLoadingScreen();
	UIDrawLoadingScreen(1);
	if (gnGameType == 7 || gnGameType == 9 || gnGameType == 6 || gnGameType == 8)
		MsgSendSavedCharacter(1);
	FaultSetAssertHook(GameOnFatalError);
	PalShiftInit();
	D2CMPPalShiftLoad();
	MemInitCaches(sgtGame.dwMemPool, TRUE);
	sgfLeave = MsgTestConnectFailed() != 0;
	sgdwActLeaveTick = GetTickCount();
	sgdwGameLoadTick = GetTickCount();
	sgdwLeaveFrames = 0;
	sgtGame.pfnDraw = GameDrawGame;
	sgtGame.dwFrame = 0;
	sgtGame.dwDrawCount = 0;
	ViewSetPosition(sgdwView, 0, 0);
	ScrollSetSplit(0);
	MonRegionInit();
	CritterClearPlayers();
	EnvInitStub();
	QuestsFXInit();
#line 1360
	sgptGameSeeds = (GAME1012EE00 *)D2ALLOC2(sizeof(GAME1012EE00));
	UnitInitTables();
	DLightMapClear();
	EnvInit();
	ChatInit();
	sgfLeaveSent = FALSE;
	sgfInGame = FALSE;
}

void __fastcall GameUnloadActEnv(void)
{
	EnvUnload();
}

void __fastcall GameFreeAct(void);
void __fastcall GameShutdown(void)
{
	DWORD dwArg;
	DWORD *pdw;
	int i;

	GameFreeAct();
	PalShiftShutdown();
	UnitFreeAll();
	D2CMPSpriteCacheAbandonLoads();
	D2CMPTileCacheFlush();
	MemShutdownCaches(0);
	MonsterRegionFreeLevelPopulation(0, MonRegionGet((BOOL *)&dwArg));
	ViewDestroy(sgdwView);
	sgdwView = 0;
	UIShutdown();
	EnvShutdownStub();
	DLightMapFreeLights();
	EnvShutdown();
	MemPoolSystemDestroy(sgtGame.dwMemPool);
	pdw = (DWORD *)&sgtGame;
	for (i = 0; i < 30; i++)
		pdw[i] = 0;
#line 1448
	D2FREE2(sgptGameSeeds);
}

void __fastcall GameSetDrawMode(int nMode)
{
	sgtGame.nDrawMode = nMode;
	sgtGame.pfnDraw = sgapfnDrawMode[nMode];
}

static inline void GameClearScreen(void)
{
	if (sgnClearScreenFrames)
	{
		D2GfxScaleClearBackBuffer(0);
		if (--sgnClearScreenFrames < 0)
		{
			sgnClearScreenFrames = 0;
#line 1719
			ErrorManagerLog("global static overwrite error at line %d of file %s\n", __LINE__,
				D2_THIS_FILE);
		}
	}
}

static void __fastcall GameDrawGame(DWORD dwArg)
{
	UNIT *ptPlayer;
	GAMERECTLTRB tRect;
	DWORD dwRed, dwGreen, dwBlue;
	int nX, nY;

	UIEndLoadingScreen();
	if (D2GfxWindowUpdateMinimized())
		return;
	ptPlayer = UnitGetPlayer();
	ViewGetRect(sgdwView, &tRect.left, &tRect.top, &tRect.right, &tRect.bottom);
	nX = (int)UnitGetScreenX(ptPlayer) - (tRect.right - tRect.left) / 2;
	nY = (int)UnitGetScreenY(ptPlayer) - (tRect.bottom - tRect.top) / 2;
	ViewApplyShake(&nX, &nY);
	if (sgnViewX != -1 || sgnViewY != -1)
	{
		sgnViewDX = nX - sgnViewX;
		sgnViewDY = nY - sgnViewY;
	}
	sgnViewX = nX;
	sgnViewY = nY;
	ViewSetPosition(sgdwView, nX, nY);
	ViewUpdate(sgdwView, 0);
	EnvUpdateWeather();
	EnvGetColor(ghAct, &dwRed, &dwGreen, &dwBlue);
	D2GfxScaleSetVertexColor(dwRed & 255, dwGreen & 255, dwBlue & 255);
	if (!D2GfxBeginFrame(GameGetBlankScreen(UnitGetControlRoom()), 0, 0, 0))
		return;
	D2WinPaletteUpdate();
	ScrollUpdatePosition();
	if (ScrollGetSplit() != 3)
		ViewDrawWorld(sgdwView);
	UIDraw(sgdwView);
	D2WinMainDraw();
	GfxDrawFrameNoOp(10, 10);
	if (!dwArg)
		CursorDraw();
	ClientStatsUpdateAndDraw();
	GameClearScreen();
	D2GfxEndFrameAndPresent();
}

void __fastcall GameLeaveWithReason(int nReason)
{
	if (sgdwLeaveFrames || sgfEndGameQueued || sgfLeaveAfterVideo107)
		return;
	sgnLeaveReason = nReason;
	if (nReason >= 27)
		sgnLeaveReason = 9;
	UICloseOpenPanels(1, 0);
	sgdwLeaveFrames = 600;
	sgfLeave = TRUE;
	sgfInGame = FALSE;
	sgfServerSessionOpen = FALSE;
	ClientSetExitOnReturn(FALSE);
}

BOOL __fastcall GameGetRightButtonDown(void)
{
	return sgfRightButtonDown;
}

BOOL __stdcall GameDrawLeaveReason(DWORD dwCount)
{
	const WCHAR *pwszText;
	D2WINFONTLINE *ptLines;
	D2WINFONTLINE *ptLine;
	DWORD dwLines;
	DWORD i;
	int nWidth;
	int nX;

	if (sgdwLeaveFrames)
	{
		if (!D2GfxWindowUpdateMinimized() && D2GfxBeginFrame(TRUE, 0, 0, 0))
		{
			D2GfxScaleClearBackBuffer(0);
			D2WinFontSet(3);
			pwszText = (const WCHAR *)D2LangStrGetStringByIndex(sgawLeaveText[sgnLeaveReason]);
			if (sgptInitParams->wCharFlags & 32)
			{
				if (sgnLeaveReason == 20)
					pwszText = (const WCHAR *)D2LangStrGetStringByIndex(21794);
				else if (sgnLeaveReason == 21)
					pwszText = (const WCHAR *)D2LangStrGetStringByIndex(21793);
			}
			nWidth = D2WinFontGetTextWidth(pwszText);
			if (nWidth < gnViewWidth - 40)
			{
				D2WinFontDrawText(pwszText, (gnViewWidth - nWidth) >> 1, 200, 0, 0);
			}
			else
			{
				D2WinFontSet(2);
				ptLines = D2WinFontBreakText(pwszText, &dwLines, 600);
				ptLine = ptLines;
				for (i = 0; i < dwLines; i++)
				{
					nX = (gnViewWidth - D2WinFontGetTextWidth(ptLine->pwszText)) >> 1;
					D2WinFontDrawText(ptLine->pwszText, nX, (int)(D2WinFontGetHeight() * i * 2 + 200), 0, 0);
					ptLine = ptLine->ptNext;
				}
				D2WinFontFreeLines(ptLines);
			}
			D2WinMainDraw();
			D2GfxEndFrameAndPresent();
		}
		if (--sgdwLeaveFrames == 0)
		{
			UIEndLoadingScreen();
			return TRUE;
		}
	}
	return FALSE;
}

void __fastcall GameUpdatePing(void)
{
	DWORD dwTick;

	dwTick = GetTickCount();
	if (sgtGame.dwTickPing < dwTick)
	{
		MsgSendPing();
		sgtGame.dwTickPingSent = dwTick;
		if (sgptInitParams->wCharFlags & 4)
			sgtGame.dwTickPing = dwTick + 5000;
		else
			sgtGame.dwTickPing = dwTick + 15000;
	}
}

void __fastcall GameOnPingReply(BYTE *pbCmd)
{
	int nTo;
	DWORD dwPing, dwSum;

	nTo = (int)sgtGame.adwPingReply;
	pbCmd++;
	do
	{
		*(DWORD *)nTo = *(DWORD *)pbCmd;
		nTo += 4; pbCmd += 4;
	}
	while (nTo < (int)&sgtGame.adwPingReply[8]);
	sgtGame.adwPingReply[4] = GetTickCount();
	dwPing = GetTickCount() - sgtGame.dwTickPingSent;
	sgtGame.dwPing = dwPing;
	if (sgtGame.dwPingCount < 10)
	{
		dwSum = sgtGame.dwPingMean * sgtGame.dwPingCount;
		sgtGame.dwPingCount++;
		sgtGame.dwPingMean = (dwPing + dwSum) / sgtGame.dwPingCount;
	}
}

DWORD __fastcall GameGetPing(void)
{
	return sgtGame.dwPing;
}

DWORD __fastcall GameGetPingMean(void)
{
	return sgtGame.dwPingMean;
}

DWORD * __fastcall GameGetPingReply(void)
{
	return sgtGame.adwPingReply;
}

static void GameButtonHeld(DWORD dwButton)
{
	UNIT *ptPlayer;
	DWORD dwFlags;
	DWORD dwX;
	DWORD dwY;

	ptPlayer = UnitGetPlayer();
	dwFlags = 0;
	if (sgfRunKeyHeld)
		dwFlags = 8;
	if (sgfAlwaysRun)
		dwFlags |= 8;
	if (sgfStandStillKeyHeld)
		dwFlags |= 4;
	if (ptPlayer->eType == UNIT_PLAYER)
	{

		PlayerOnMouseButton(dwButton, CursorGetX(), CursorGetY(), dwFlags);
	}
}

static __inline void GameStopMusic(void)
{
	if (D2SoundSmpMusicIsPlaying())
	{
		D2SoundSmpFadeOutMaster(180);
		D2SoundSmpMusicStop();
		D2SoundSmpSetMasterVolume(255);
	}
}

static __inline void GameCloseOnLeave(void)
{
	D2WinPaletteSetAct(0);
	UICloseOpenPanels(1, 0);
	if (gnGameType == 0 || gnGameType == 1)
		GameCloseAll();
	if (gnGameType == 6 || gnGameType == 8)
	{
		EnterCriticalSection(&sgtCrit);
		sgfThreadStop = TRUE;
		LeaveCriticalSection(&sgtCrit);
		WaitForSingleObject(sghWorkerThreadHandle, 10000);
		sghWorkerThreadHandle = NULL;
	}
}

static __inline void GameCheckConnection(void)
{
	DWORD dwTick;

	if (gnGameType != 0 && gnGameType != 1)
	{
		dwTick = GetTickCount();
		if (!D2NetGetRemoteConnection() && !sgfLeave && sgfInGame)
			GameLeaveWithReason(7);
		if (sgfActLeft && dwTick - sgdwActLeaveTick > 180000)
			GameLeaveWithReason(7);
		if (dwTick - sgdwGameLoadTick > 30000 && !sgfInGame && !sgfLeave && !sgfActLeft)
			GameLeaveWithReason(6);
		if (!sgfServerSessionOpen && !sgfInGame && !sgfLeave && !sgfActLeft && (gnGameType == 9 || gnGameType == 7))
			GameLeaveWithReason(6);
	}
}

BOOL __stdcall GameFrame(DWORD dwCount)
{
	BYTE abBuffer[512];
	BOOL fDue;
	BOOL fAdvanced;
	DWORD dwElapsed;
	DWORD dwServer;
	DWORD dwNow;
	DWORD dwTick;
	DWORD dwRate;
	DWORD dwLate;
	int nSize;
	int nBehind;
	int nLimit;
	UNIT *ptPlayer;

	fDue = FALSE;
	fAdvanced = FALSE;
	ptPlayer = UnitGetPlayer();
	if (gnGameType == 0 || gnGameType == 1)
	{
		if (D2GfxWindowUpdateMinimized())
		{
			sgtGame.dwTickFrame = GetTickCount();
			return FALSE;
		}
		if ((UIGetStateUnchecked(9) || UIGetStateUnchecked(11)) && ptPlayer && UnitGetControlRoom())
		{
			sgtGame.dwTickFrame = GetTickCount();
			sgtGame.pfnDraw(0);
			SoundHdrUpdateFrame();
			return FALSE;
		}
	}
	RecordUpdateReplay();
	if (sgfLeftButtonDown)
	{
		sgdwLeftButtonState = 8;
		if (sgfInGame && !sgfClickUsed)
		{
			sgfLeftButtonRepeat = TRUE;
			GameButtonHeld(1);
		}
	}
	if (sgfRightButtonDown)
	{
		sgdwRightButtonState = 8;
		if (sgfInGame)
		{
			sgfRightButtonRepeat = TRUE;
			GameButtonHeld(4);
		}
	}
	if (!(WORD)GetKeyState(VK_SHIFT))
		sgfStandStillKeyHeld = FALSE;
	GameUpdatePing();
	sgtGame.dwTickNow = GetTickCount();
	dwNow = sgtGame.dwTickNow;
	if (sgtGame.dwTickFrame == 0)
		sgtGame.dwTickFrame = dwNow - sgdwFrameMs;
	if (dwNow - sgtGame.dwTickFps > 3000)
	{
		sgtGame.dwTickFps = dwNow;
		sgtGame.nFps = sgtGame.nDrawn / 3;
		sgtGame.nDrawn = 0;
		sgtGame.nSkippedFps = sgtGame.nSkipped / 3;
		sgtGame.nSkipped = 0;
	}
	dwElapsed = dwNow - sgtGame.dwTickFrame;
	dwRate = sgdwFrameMs;
	if (dwElapsed >= dwRate)
	{
		sgtGame.dwTickFrame = dwNow;
		fDue = TRUE;
		if (dwNow < sgtGame.dwTickLatenessGrace)
		{
			nBehind = dwElapsed - dwRate;
			dwLate = dwRate - 1;
			if (nBehind < (int)dwLate)
				dwLate = nBehind;
			sgnFrameSkip = 0;
			sgtGame.dwTickFrame = dwNow - dwLate;
			dwElapsed = dwRate;
			sgtGame.dwTickFps = dwNow;
			sgtGame.nFps = GAME_FRAME_RATE;
			sgtGame.nSkippedFps = 0;
			sgtGame.nDrawn = 0;
			sgtGame.nSkipped = 0;
		}
		if (sgfInGame)
			UnitModeRunKeptCommand(ptPlayer);
	}
	dwServer = 0;
	if (gnGameType == 0)
	{
		GameProcessMessages();
		dwServer = GameUpdateAll(1);
		if (dwServer)
			GameSendAll(1, 0);
	}
	else if (gnGameType == 1)
	{
		GameProcessMessages();
		dwServer = GameUpdateAll(1);
		GameSendAll(0, 0);
	}
	do
	{
		nSize = D2NetGetCltSysMsg(abBuffer, 512);
		SCmdDispatchSysMsg(abBuffer, nSize);
		Sleep(0);
	}
	while (nSize != -1);
	do
	{
		nSize = D2NetClientReceiveGameMessage(abBuffer, 512);
		SCmdDispatch(abBuffer, nSize);
		Sleep(0);
	}
	while (nSize != -1);
	ChatReceiveBattleNetEvent();
	D2MCPPoll();
	GameCheckConnection();
	if (sgfInGame)
	{
		if (gnGameType != 0 && gnGameType != 1)
		{
			if (fDue)
			{
				GameUpdateFrame();
				dwRate = sgdwFrameMs;
				sgtGame.dwTickFrame += dwRate - dwElapsed;
				nBehind = (int)(dwElapsed / dwRate);
				fAdvanced = TRUE;
				nLimit = 0;
				if (sgtGame.nFps < GAME_FRAME_RATE / 4 + 1)
					nLimit = 1;
				if (nBehind > 1)
					nLimit++;
				if (nBehind > 9)
					nLimit++;
				if (nBehind > 19)
					nLimit++;
				if (nBehind > 29)
					nLimit++;
				if (sgtGame.nFps > GAME_FRAME_RATE + 3)
					nLimit = 0;
				if (sgnFrameSkip > nLimit)
					sgnFrameSkip = 0;
			}
			else if (sgtGame.nFps > GAME_FRAME_RATE - 3)
				sgnFrameSkip = 0;
		}
		else if (dwServer)
		{
			GameUpdateFrame();
			dwRate = sgdwFrameMs;
			fAdvanced = TRUE;
			if (dwElapsed <= dwRate)
				sgnFrameSkip = 0;
			else if (dwElapsed < dwRate + dwRate)
			{
				sgnFrameSkip = 0;
				sgtGame.dwTickFrame += dwRate - dwElapsed;
			}
			else
			{
				dwElapsed = dwRate + dwRate - 1;
				sgnFrameSkip = sgnFrameSkip <= 1;
				sgtGame.dwTickFrame += dwRate - dwElapsed;
			}
		}
	}
	if (sgfInGame)
	{
		PlayerSetButtonUp();
		SelectUpdateUnderCursor();
		GameStopMusic();
		if (!sgnFrameSkip)
		{
			if (UnitGetControlRoom())
			{
				sgtGame.pfnDraw(0);
				sgtGame.dwDrawCount++;
				sgtGame.nDrawn++;
			}
		}
		else if (fDue)
			sgtGame.nSkipped++;
		if (fAdvanced)
			SoundHdrUpdateFrame();
		sgnFrameSkip++;
	}
	else
		D2GfxWindowUpdateMinimized();
	if (sgfLeave)
	{
		GameCloseOnLeave();
		return TRUE;
	}
	return FALSE;
}

static __inline void __fastcall GameUpdateFrame(void)
{
	GAMEROOM *ptRoom;

	sgtGame.dwTickNow = GetTickCount();
	for (ptRoom = (GAMEROOM *)DungeonActGetFirstRoom(ghAct); ptRoom; ptRoom = ptRoom->ptActNext)
	{
		if (!(ptRoom->dwFlags & 1))
		{
			CritterSpawnRoom(ptRoom);
			UnitCreateRoomPresets(ptRoom);
			QuestsFXUpdateNewRoom(ptRoom);
			ptRoom->dwFlags |= 1;
		}
	}
	UnitUpdateAll();
	DungeonRoomAnimateNear(UnitGetControlRoom());
	QuestsFXUpdate();
	GfxUpdateNearSets(1);
	if (EnvTick(ghAct, UnitGetControlRoom()))
		UnitUpdateObjects();
	DrlgActUpdateRooms(DungeonActGetDrlgAct(ghAct));
	UIAutomapUpdate();
	sgtGame.dwFrame++;
	if (sgtGame.dwFrame % 13 == 0)
		DungeonActFreeIdleLevels(ghAct);
}

DWORD __stdcall GameOpenServerThread(LPVOID pArg)
{
	BOOL fStarted;
	BOOL fStop;
	BOOL fGo;
	int nPlayers;
	int nLast;
	CLIENTCOMINT *ptComInt;
	INIT_PARAMS *ptParams;

	nLast = 0;
	fStarted = FALSE;
	while (1)
	{
		EnterCriticalSection(&sgtCrit);
		fStop = sgfThreadStop;
		fGo = sgfThreadGo;
		LeaveCriticalSection(&sgtCrit);
		if (fStop)
			break;
		if (fGo)
		{
			GameProcessMessages();
			fStarted = (BOOL)GameUpdateAll(fStop);
			if (fStarted)
				GameSendAll(0, 0);
		}
		if (fStarted)
		{
			Sleep(30);
			ptComInt = (CLIENTCOMINT *)ClientGetComInt();
			if (ptComInt)
			{
				nPlayers = D2GameCountPlayers(1);
				if (nPlayers != nLast)
				{
					if (nLast < sgnPlayerThreshold)
					{
						if (nPlayers >= sgnPlayerThreshold)
							ptComInt->field_98();
					}
					else if (nPlayers < sgnPlayerThreshold)
					{
						ptParams = sgptInitParams;
						((GAMEINT1012EDC4 *)ptComInt)->field_30(ptParams->szGameName, &ptParams->bGamePassword, &ptParams->field_21b[23]);
					}
					nLast = nPlayers;
				}
			}
		}
		else Sleep(10);
	}
	GameCloseAll();
	GameSendAll(0, 1);
	DeleteCriticalSection(&sgtCrit);
	OutputDebugStringA("Open server thread shut down\n");
	return 1;
}

int __fastcall ClientStartMode(void)
{
	if (sgnStartNext == APPMODE_JOIN)
		ClientAppModePush(APPMODE_GAME);
	return sgnStartNext;
}

static void __stdcall GameOnSlideButton(_PARAMS *ptMsg)
{
	sgbSlide++;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnSlideKey(_PARAMS *ptMsg)
{
	if (!(ptMsg->dwLParam & 1073741824))
		sgbSlide++;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static inline void GameClearCelContext(D2CELCONTEXT *ptContext)
{
	int i;

	for (i = 0; i < (int)(sizeof(D2CELCONTEXT) / sizeof(DWORD)); i++)
		((DWORD *)ptContext)[i] = 0;
}

BOOL __stdcall GameDrawSlideShow(DWORD dwCount)
{
	char szPath[260];
	D2CELCONTEXT tContext;
	int i;

	if (!D2GfxWindowUpdateMinimized())
	{
		if (!D2GfxBeginFrame(TRUE, 0, 0, 0))
			return FALSE;
		if ((int)sgbSlide < sgnSlides)
		{
			if (!sgatSlides[sgbSlide].hCelFile)
			{
				wsprintfA(szPath, "%s\\ui\\betascreens\\%s", "DATA\\GLOBAL", sgatSlides[sgbSlide].pszFile);
				sgatSlides[sgbSlide].hCelFile = ArchiveLoadCel(szPath, 0);
				sgatSlides[sgbSlide].dwTick = GetTickCount();
				D2WinPaletteSetAct(sgatSlides[sgbSlide].bAct);
			}
			GameClearCelContext(&tContext);
			tContext.hCelFile = sgatSlides[sgbSlide].hCelFile;
			tContext.dwDirection = 0;
			tContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tContext, 0, 256, -1, 5, 0);
			tContext.dwFrame = 1;
			D2GfxScaleDrawCel(&tContext, 256, 256, -1, 5, 0);
			tContext.dwFrame = 2;
			D2GfxScaleDrawCel(&tContext, 512, 256, -1, 5, 0);
			tContext.dwFrame = 3;
			D2GfxScaleDrawCel(&tContext, 0, 480, -1, 5, 0);
			tContext.dwFrame = 4;
			D2GfxScaleDrawCel(&tContext, 256, 480, -1, 5, 0);
			tContext.dwFrame = 5;
			D2GfxScaleDrawCel(&tContext, 512, 480, -1, 5, 0);
		}
		D2GfxEndFrameAndPresent();
	}
	if ((int)sgbSlide < sgnSlides && GetTickCount() <= sgatSlides[sgbSlide].dwTick + 10000)
		return FALSE;
	sgbSlide++;
	if (!((int)sgbSlide < sgnSlides))
	{
		for (i = 0; i < sgnSlides; i++)
		{
			if (sgatSlides[i].hCelFile)
			{
				ArchiveFreeCel(sgatSlides[i].hCelFile);
				sgatSlides[i].hCelFile = NULL;
				sgatSlides[i].dwTick = 0;
			} }
		ErrorManagerLog("slide show end %d\n", GetTickCount());
		ClientSetExitOnReturn(FALSE);
		return TRUE; }
	return FALSE;
}

void __fastcall GameButtonsClear(void);

static void __stdcall GameOnEndButtonDown(_PARAMS *ptMsg)
{
	int nBottom;
	int nLeft;
	int nX;
	int nY;

	nBottom = gnScreenHeight - 80;
	nLeft = gnScreenWidth / 2 - 48;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nX >= nLeft && nX <= nLeft + 96 && nY >= nBottom - 32 && nY <= nBottom)
	{
		sgfEndButtonHeld = TRUE;
		GameButtonsClear();
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnEndButtonUp(_PARAMS *ptMsg)
{
	int nBottom;
	int nLeft;
	int nX;
	int nY;

	sgfEndButtonHeld = FALSE;
	nBottom = gnScreenHeight - 80;
	nLeft = gnScreenWidth / 2 - 48;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nX >= nLeft && nX <= nLeft + 96 && nY >= nBottom - 32 && nY <= nBottom)
	{
		sgfEndGameDone = TRUE;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	GameButtonsClear();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __stdcall GameOnEndKey(_PARAMS *ptMsg)
{
	if (!(ptMsg->dwLParam & 1073741824))
		sgfEndGameDone = TRUE;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

int __fastcall GameCalcCentredStringX(DWORD dwString, int nX)
{
	Unicode wszText[100];

	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	return nX - D2WinFontGetTextWidth(wszText) / 2;
}

void __fastcall GameDrawEndTexts(void)
{
	int nX;
	int nY;

	nX = GameCalcCentredStringX(5098, gnScreenWidth / 2);
	nY = 62;
	if (sgtGame.fExpansion)
		nY = 100;
	D2WinFontDrawText(D2LangStrGetStringByIndex(5098), nX, nY, 4, 0);
	if (!sgtGame.fExpansion)
	{
		nX = GameCalcCentredStringX(5099, gnScreenWidth / 2);
		D2WinFontDrawText(D2LangStrGetStringByIndex(5099), nX, 107, 4, 0);
	}
	nY = 232;
	if (sgtGame.fExpansion)
		nY = 272;
	nX = GameCalcCentredStringX(5100, gnScreenWidth / 2);
	D2WinFontDrawText(D2LangStrGetStringByIndex(5100), nX, nY, 4, 0);
}

BOOL __stdcall GameDrawEndGame(DWORD dwCount)
{
	char szPalette[260];
	char szName[100];
	char szTitle[100];
	D2CELCONTEXT tContext;
	INIT_PARAMS *ptParams;
	const char *pszTitle;
	DWORD dwFlag;
	DWORD dwExpansion;
	int nRank;
	BYTE bClass;
	int nX;
	int nY;
	int nShift;
	int nTitle;
	BOOL fHeld;

	if (!D2GfxWindowUpdateMinimized())
	{
		if (!D2GfxBeginFrame(TRUE, 0, 0, 0))
			return FALSE;
		if (!sghEndGame)
		{
			char szBase[260];
			char szPath[260];
			char szPl2[260];

			if (!sgtGame.fExpansion)
				strcpy(szBase, "endgame");
			else
				strcpy(szBase, "endgame2");
			sprintf(szPath, "%s\\ui\\menu\\%s", "DATA\\GLOBAL", szBase);
			sghEndGame = ArchiveLoadCel(szPath, 0);
			sprintf(szPalette, "%s\\Palette\\%s\\pal.dat", "DATA\\GLOBAL", szBase);
			sprintf(szPl2, "%s\\Palette\\%s\\pal.pl2", "DATA\\GLOBAL", szBase);
			D2WinPaletteLoad(szPalette, szPl2);
		}
		if (!sghEndGameOk)
		{
			sprintf(szPalette, "%s\\ui\\menu\\endgameok", "DATA\\GLOBAL");
			sghEndGameOk = ArchiveLoadCel(szPalette, 0);
		}
		GameClearCelContext(&tContext);
		tContext.dwDirection = 0;
		tContext.hCelFile = sghEndGame;
		D2WinPaletteUpdate();
		if (!sgtGame.fExpansion)
		{
			tContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tContext, 0, 256, -1, 5, 0);
			tContext.dwFrame = 1;
			D2GfxScaleDrawCel(&tContext, 256, 256, -1, 5, 0);
			tContext.dwFrame = 2;
			D2GfxScaleDrawCel(&tContext, 0, gnScreenHeight - 1, -1, 5, 0);
			tContext.dwFrame = 3;
			D2GfxScaleDrawCel(&tContext, 256, gnScreenHeight - 1, -1, 5, 0);
			tContext.dwFrame = 4;
			D2GfxScaleDrawCel(&tContext, gnScreenWidth / 2, 256, -1, 5, 0);
			tContext.dwFrame = 5;
			D2GfxScaleDrawCel(&tContext, gnScreenWidth / 2 + 256, 256, -1, 5, 0);
			tContext.dwFrame = 6;
			D2GfxScaleDrawCel(&tContext, gnScreenWidth / 2, gnScreenHeight, -1, 5, 0);
			tContext.dwFrame = 7;
			D2GfxScaleDrawCel(&tContext, gnScreenWidth / 2 + 256, gnScreenHeight, -1, 5, 0);
		}
		else
		{
			tContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tContext, 0, 256, -1, 5, 0);
			tContext.dwFrame = 1;
			D2GfxScaleDrawCel(&tContext, 256, 256, -1, 5, 0);
			tContext.dwFrame = 2;
			D2GfxScaleDrawCel(&tContext, 512, 256, -1, 5, 0);
			tContext.dwFrame = 3;
			D2GfxScaleDrawCel(&tContext, 768, 256, -1, 5, 0);
			tContext.dwFrame = 4;
			D2GfxScaleDrawCel(&tContext, 0, 512, -1, 5, 0);
			tContext.dwFrame = 5;
			D2GfxScaleDrawCel(&tContext, 256, 512, -1, 5, 0);
			tContext.dwFrame = 6;
			D2GfxScaleDrawCel(&tContext, 512, 512, -1, 5, 0);
			tContext.dwFrame = 7;
			D2GfxScaleDrawCel(&tContext, 768, 512, -1, 5, 0);
			tContext.dwFrame = 8;
			D2GfxScaleDrawCel(&tContext, 0, 600, -1, 5, 0);
			tContext.dwFrame = 9;
			D2GfxScaleDrawCel(&tContext, 256, 600, -1, 5, 0);
			tContext.dwFrame = 10;
			D2GfxScaleDrawCel(&tContext, 512, 600, -1, 5, 0);
			tContext.dwFrame = 11;
			D2GfxScaleDrawCel(&tContext, 768, 600, -1, 5, 0);
		}
		D2WinFontSet(3);
		GameDrawEndTexts();
		ptParams = ClientGetParams();
		{
			Unicode wszName[100];
			strcpy(szName, ptParams->szName);
			D2LangUnicodetoUnicode(wszName, szName, 64);
			nX = D2WinFontGetTextWidth(wszName) / 2;
			D2WinFontDrawText(wszName, gnScreenWidth / 2 - nX, 187, 4, 0);
			nRank = sgbDifficulty;
			bClass = gbPlayerType;
			dwFlag = ptParams->wCharFlags & 4;
			dwExpansion = ptParams->wCharFlags & 32;
			Unicode wszText[100];
			if (nRank == 0)
			{
				nTitle = dwExpansion ? 5 : 4;
				if (dwFlag)
					pszTitle = D2CompGetTitleOf(bClass, nTitle, dwFlag, dwExpansion);
				else
					pszTitle = D2CompGetTitleOf(bClass, nTitle, 0, dwExpansion);
			}
			else if (nRank == 1)
			{
				nTitle = dwExpansion ? 10 : 8;
				if (dwFlag)
					pszTitle = D2CompGetTitleOf(bClass, nTitle, dwFlag, dwExpansion);
				else
					pszTitle = D2CompGetTitleOf(bClass, nTitle, 0, dwExpansion);
			}
			else if (nRank == 2)
			{
				nTitle = dwExpansion ? 15 : 12;
				if (dwFlag)
					pszTitle = D2CompGetTitleOf(bClass, nTitle, dwFlag, dwExpansion);
				else
					pszTitle = D2CompGetTitleOf(bClass, nTitle, 0, dwExpansion);
			}
			else
				pszTitle = NULL;
			if (pszTitle)
			{
				strcpy(szTitle, pszTitle);
				strcat(szTitle, szName);
				D2LangUnicodetoUnicode(wszText, szTitle, 64);
				nX = gnScreenWidth / 2 - D2WinFontGetTextWidth(wszText) / 2;
				nY = 277;
				if (sgtGame.fExpansion)
					nY = 357;
				D2WinFontDrawText(wszText, nX, nY, 4, 0);
			}
		}
		D2WinFontSet(1);
		fHeld = sgfEndButtonHeld;
		GameClearCelContext(&tContext);
		tContext.hCelFile = sghEndGameOk;
		tContext.dwFrame = fHeld != 0;
		tContext.dwDirection = 0;
		D2GfxScaleDrawCel(&tContext, gnScreenWidth / 2 - 48, gnScreenHeight - 80, -1, 5, 0);
		nX = GameCalcCentredStringX(5102, gnScreenWidth / 2);
		nShift = 0;
		if (sgfEndButtonHeld)
			nShift = 2;
		D2WinFontDrawText(D2LangStrGetStringByIndex(5102), nX - nShift, gnScreenHeight - 88 + nShift, 0, 0);
		CursorDraw();
		D2GfxEndFrameAndPresent();
	}
	if (sgfEndGameDone)
	{
		if (sghEndGame)
		{
			ArchiveFreeCel(sghEndGame);
			sghEndGame = NULL;
		}
		if (sghEndGameOk)
		{
			ArchiveFreeCel(sghEndGameOk);
			sghEndGameOk = NULL;
		}
		ClientSetExitOnReturn(FALSE);
		return TRUE;
	}
	return FALSE;
}

void __fastcall GameLeaveToSlideShow(void)
{
	sgfSlideShow = TRUE;
	sgbSlide = 0;
	MsgSendEndGameAndLeave();
	sgfLeave = TRUE;
}

void __fastcall GameQueueEndGame(void)
{
	sgfEndGameQueued = TRUE;
	sgptInitParams->wCharFlags = (WORD)(((sgbDifficulty + 1) << 10) | (sgptInitParams->wCharFlags & 57599));
}

void __fastcall GameSetLeaveAfterVideo(void)
{
	sgfLeaveAfterVideo107 = TRUE;
}

void __fastcall GameSetLeave(void)
{
	sgfLeave = TRUE;
}

BOOL __fastcall GameHasMsWheel(void)
{
	if (GetSystemMetrics(SM_MOUSEWHEELPRESENT_)) { if (sgfOsVersion) { switch (sgtOsVersion.dwPlatformId) {
	case VER_PLATFORM_WIN32_WINDOWS: if (sgtOsVersion.dwMinorVersion == 0) return TRUE; return FALSE;
	case VER_PLATFORM_WIN32_NT: if (sgtOsVersion.dwMajorVersion == 4 || sgtOsVersion.dwMajorVersion == 5) return FALSE; } } }
	return FALSE;
}

BOOL __fastcall GameHasWheel(void)
{
	if (GetSystemMetrics(SM_MOUSEWHEELPRESENT_)) { if (sgfOsVersion) { switch (sgtOsVersion.dwPlatformId) {
	case VER_PLATFORM_WIN32_WINDOWS: if (sgtOsVersion.dwMinorVersion != 0) return TRUE; return FALSE;
	case VER_PLATFORM_WIN32_NT: return sgtOsVersion.dwMajorVersion == 4 || sgtOsVersion.dwMajorVersion == 5; } } }
	return FALSE;
}

BOOL __fastcall GameHasMButton(void)
{
	if (sgfOsVersion) { switch (sgtOsVersion.dwPlatformId) {
	case VER_PLATFORM_WIN32_WINDOWS: return TRUE;
	case VER_PLATFORM_WIN32_NT: if (sgtOsVersion.dwMajorVersion == 4) return TRUE;
		if (sgtOsVersion.dwMajorVersion == 5) return TRUE; } }
	return FALSE;
}

BOOL __fastcall GameHasXButton(void)
{
	if (sgfOsVersion) { switch (sgtOsVersion.dwPlatformId) {
	case VER_PLATFORM_WIN32_WINDOWS: return FALSE;
	case VER_PLATFORM_WIN32_NT: if (sgtOsVersion.dwMajorVersion == 4) return FALSE;
		if (sgtOsVersion.dwMajorVersion == 5) return TRUE; } }
	return FALSE;
}

void __fastcall GameInputRegister(void);

static void GameCreate(void)
{
	MsgSendCreateGame(sgszGameName, EnvGetFlags());
	if (gnGameType == 6 || gnGameType == 8)
	{
		sgfThreadStop = FALSE;
		sgfThreadGo = FALSE;
		InitializeCriticalSection(&sgtCrit);
		sghWorkerThreadHandle = CreateThread(NULL, 0, GameOpenServerThread, NULL, 0, &sgdwWorkerThreadId);
	}
}

static __inline int GameGetTitle(INIT_PARAMS *ptParams)
{
	return (ptParams->wCharFlags >> 8) & 31;
}

static __inline void GameSetTitle(INIT_PARAMS *ptParams, int nTitle)
{
	ptParams->wCharFlags = (WORD)((nTitle << 8) | (ptParams->wCharFlags & 57599));
}

void __fastcall GameSetVideoLeave(BOOL fValue)
{
	sgfVideoLeave107 = fValue;
}

int __cdecl ClientGameMode(void)
{
	MSG tMsg;
	DWORD dwStart;
	DWORD dwClose;
	DWORD dwElapsed;
	BYTE bNewTitle;
	int nTitle;
	int nDifficulty;

	if (!sgdwLeaveFrames)
		ClientSetExitOnReturn(TRUE);
	dwStart = GetTickCount();
	ErrorManagerLog("[D2CLIENT]  Start entering at %d\n", dwStart);
	sgtOsVersion.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
	if (GetVersionExA(&sgtOsVersion))
		sgfOsVersion = TRUE;
	ViewInitGouraudTables();
	ClientResetVideoState();
	CreateInit();
	CursorInit(0);
	WndProcRegister(D2GfxWindowGetHandle(), sgatGameHandlers, 10);
	GameInputRegister();
	if (gnGameType == 3 || gnGameType == 7 || gnGameType == 9)
		MsgSendJoinGame(sgwClientGameId, sgdwServerTicket);
	else
		GameCreate();
	SoundHdrInit();
	GameInit();
	if (RecordTestRecordOption() || RecordTestFileRead())
	{
		while (PeekMessageA(&tMsg, NULL, 0, 0, PM_REMOVE))
			;
		if (RecordTestFileRead())
			RecordStartReplay();
		else if (RecordTestRecordOption())
			RecordStartRecording();
	}
	MemPoolSystemDisable(0, 0);
	if (gnGameType == 6 || gnGameType == 8)
	{
		EnterCriticalSection(&sgtCrit);
		sgfThreadGo = TRUE;
		LeaveCriticalSection(&sgtCrit);
	}
	dwElapsed = GetTickCount() - dwStart;
	ErrorManagerLog("[D2CLIENT]  Finish entering at %d.  Elapsed: %d\n", GetTickCount(), dwElapsed);
	ClientPump(GameFrame);
	dwClose = GetTickCount();
	ErrorManagerLog("[D2CLIENT]  Start closing at %d.\n", dwClose);
	D2SoundSmpFadeOutMaster(180);
	SoundHdrStopAll();
	if (sgdwLeaveFrames && !sgfEndGameQueued && !sgfLeaveAfterVideo107)
		ClientPump(GameDrawLeaveReason);
	if (RecordTestRecordOption())
		RecordWriteFile();
	if (sgfSlideShow)
	{
		ErrorManagerLog("slide show start %d\n", GetTickCount());
		WndProcUnregister(D2GfxWindowGetHandle(), sgatGameHandlers, 10);
		GameInputUnregister();
		WndProcRegister(D2GfxWindowGetHandle(), sgatGameHandlers6ca0, 7);
		ClientPump(GameDrawSlideShow);
	}
	else if (sgfEndGameQueued)
	{
		VideoPlay(5);
		WndProcUnregister(D2GfxWindowGetHandle(), sgatGameHandlers, 10);
		GameInputUnregister();
		ClientSetResolution(0);
		WndProcRegister(D2GfxWindowGetHandle(), sgatGameHandlers6cf8, 9);
		ClientPump(GameDrawEndGame);
	}
	else if (sgfVideoLeave107)
	{
		VideoPlay(7);
		sgfLeaveAfterVideo107 = TRUE;
	}
	bNewTitle = TRUE;
	if (sgfLeaveAfterVideo107)
	{
		nDifficulty = GameGetDifficulty();
		nTitle = GameGetTitle(sgptInitParams);
		switch (nDifficulty)
		{
		case 0:
			if (nTitle == 8 || nTitle == 12)
				bNewTitle = FALSE;
			break;
		case 1:
			if (nTitle == 12)
				bNewTitle = FALSE;
			break;
		}
		GameSetTitle(sgptInitParams, nDifficulty * 4 + 5);
		if (bNewTitle)
		{
			WndProcUnregister(D2GfxWindowGetHandle(), sgatGameHandlers, 10);
			GameInputUnregister();
			ClientSetResolution(2);
			WndProcRegister(D2GfxWindowGetHandle(), sgatGameHandlers6cf8, 9);
			ClientPump(GameDrawEndGame);
		}
	}
	ErrorManagerLog("game close start %d\n", GetTickCount());
	GameShutdown();
	ErrorManagerLog("game close end %d\n", GetTickCount());
	SoundHdrShutdown();
	CursorShutdown();
	D2WinNukeCaches();
	ClientAppModePush(APPMODE_CLOSE);
	if (sgfSlideShow)
	{
		WndProcUnregister(D2GfxWindowGetHandle(), sgatGameHandlers6ca0, 7);
		sgfSlideShow = FALSE;
	}
	else if (sgfEndGameQueued)
	{
		WndProcUnregister(D2GfxWindowGetHandle(), sgatGameHandlers6cf8, 9);
		sgfEndGameQueued = FALSE;
	}
	else if (bNewTitle && sgfLeaveAfterVideo107)
	{
		WndProcUnregister(D2GfxWindowGetHandle(), sgatGameHandlers6cf8, 9);
		sgfLeaveAfterVideo107 = FALSE;
	}
	else
	{
		WndProcUnregister(D2GfxWindowGetHandle(), sgatGameHandlers, 10);
		GameInputUnregister();
	}
	dwElapsed = GetTickCount() - dwClose;
	ErrorManagerLog("[D2CLIENT]  Finish closing at %d.  Elapsed: %d\n", GetTickCount(), dwElapsed);
	return APPMODE_LEAVE;
}

int __fastcall ClientCloseMode(void)
{
	ViewFreeGouraudTables();
	CursorShutdown();
	RecordFreeHolders();
	RosterFreeEntries();
	RosterPetsFreeAll();
	CreateFree();
	return APPMODE_EXIT;
}

static void __fastcall GameOptionNoSave(INIT_PARAMS *ptParams)
{
	if (ptParams->bNoSave)
		PlrMsgSetSaveEnabled(0);
}

static void __fastcall GameOptionAct(INIT_PARAMS *ptParams)
{
	if (ptParams->nAct)
	{
#line 3369
		D2ASSERT(ptParams->nAct < NUM_ACTS + 1);
		D2ASSERT(ptParams->nAct > 0);
		GameSetStartAct(ptParams->nAct - 1);
	}
}

static void __fastcall GameOptionServer(INIT_PARAMS *ptParams)
{
	if (strcmp(ptParams->szServerIp, "0") != 0)
		lstrcpyA(sgszServer, ptParams->szServerIp);
	lstrcpyA(sgszGameName, ptParams->szGameName);
	gnGameType = ptParams->dwGameType;
	sgwClientGameId = ptParams->wJoinId;
	sgdwServerTicket = *(DWORD *)ptParams->abGameToken;
}

static void __fastcall GameOptionBattleNetIp(INIT_PARAMS *ptParams)
{
	if (strcmp(ptParams->szBattleNetIp, "0") != 0)
		lstrcpyA(sgszServerType4, ptParams->szServerIp);
}

static void __fastcall GameOptionMcpIp(INIT_PARAMS *ptParams)
{
	if (strcmp(ptParams->szMcpIp, "0") != 0)
		lstrcpyA(sgszMcpIp, ptParams->szMcpIp);
}

static void __fastcall GameOptionClass(INIT_PARAMS *ptParams)
{
	if (ptParams->bAmazon)
		gbPlayerType = 0;
	if (ptParams->bPaladin)
		gbPlayerType = 3;
	if (ptParams->bSorceress)
		gbPlayerType = 1;
	if (ptParams->bNecromancer)
		gbPlayerType = 2;
	if (ptParams->bBarbarian)
		gbPlayerType = 4;
	if (ptParams->field_085[0])
		gbPlayerType = 5;
	if (ptParams->field_085[1])
		gbPlayerType = 6;
}

static void __fastcall GameOptionEmptyC(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionEmptyD(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionEmptyB(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionWindow(INIT_PARAMS *ptParams)
{
	if (ptParams->bWindow)
		ClientDisplaySetGdi();
}

static void __fastcall GameOption3dfx(INIT_PARAMS *ptParams)
{
	if (ptParams->b3dfx)
		ClientDisplaySetGlide();
}

static void __fastcall GameOptionOpenGL(INIT_PARAMS *ptParams)
{
	if (ptParams->bOpenGL)
		ClientDisplaySetOpenGL();
}

static void __fastcall GameOptionD3D(INIT_PARAMS *ptParams)
{
	if (ptParams->bD3D)
		ClientDisplaySetDirect3D();
}

static void __fastcall GameOptionRave(INIT_PARAMS *ptParams)
{
	if (ptParams->bRave)
		ClientDisplaySetRave();
}

static void __fastcall GameOptionEmptyA(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionGamma(INIT_PARAMS *ptParams)
{
	if (ptParams->dwGamma)
		ClientDisplaySetGamma(ptParams->dwGamma);
}

static void __fastcall GameOptionVSync(INIT_PARAMS *ptParams)
{
	if (ptParams->bVSync)
		D2GfxEnableVSync();
}

static void __fastcall GameOptionEmptyE(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionEmptyJ(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionFrameRate(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionEmptyF(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionEmptyG(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionLog(INIT_PARAMS *ptParams)
{
	if (ptParams->bLog)
		LoggingToggle(1);
}

void __fastcall GameFreeAct(void)
{
	EnvUnload();
	if (ghAct)
		DungeonFreeAct(ghAct);
	ghAct = 0;
}

static void __fastcall GameOptionSeed(INIT_PARAMS *ptParams)
{
	if (ptParams->dwSeed)
		GameSetSeed(ptParams->dwSeed);
}

static void __fastcall GameOptionEmptyH(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionName(INIT_PARAMS *ptParams)
{
	int nSize;
	int nLen;

	if (strcmp(ptParams->szName, "0") != 0)
	{
		nLen = (int)strlen(ptParams->szName);
		memset(gszPlrName, 0, 16);
		nSize = nLen + 1;
		if (nSize > 16)
			nSize = 16;
		strncpy(gszPlrName, ptParams->szName, nSize);
	}
}

static void __fastcall GameOptionRealm(INIT_PARAMS *ptParams)
{
	SStrCopy(gszRealm, ptParams->szCharRealm, 32);
}

static void __fastcall GameOptionSetEnvFlag(INIT_PARAMS *ptParams)
{
	EnvSetFlagsFirstBitInverted(0);
}

static void __fastcall GameOptionEmptyI(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionEmptyM(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionCTemp(INIT_PARAMS *ptParams)
{
	EnvSetClass(ptParams->bCTemp);
}

GAMEINT1012EDC4 * __fastcall GameGetComInt(void)
{
	return sgptComInt;
}

static void __fastcall GameOptionComInt(INIT_PARAMS *ptParams)
{
	if (ptParams->dwComInt)
		sgptComInt = (GAMEINT1012EDC4 *)ptParams->dwComInt;
}

static void __fastcall GameOptionEmptyK(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionEmptyL(INIT_PARAMS *ptParams)
{
}

static void __fastcall GameOptionNoCompress(INIT_PARAMS *ptParams)
{
	if (ptParams->bNoCompress)
		D2CMPSpriteCacheLoadSettings(ptParams->bNoCompress);
}

static void __fastcall GameOptionTxt(INIT_PARAMS *ptParams)
{
	DataTblsSetReady(ptParams->bTxt == 0);
}

BOOL __fastcall GameOptionsCopy(INIT_PARAMS *ptParams)
{
	DWORD i;

	sgfOptionsOk = TRUE;
	for (i = 0; i < 47; i++)
	{
		if (sgapfnOptions[i])
			sgapfnOptions[i](ptParams);
	}
	return sgfOptionsOk;
}

BOOL __fastcall GameGetLeave(void)
{
	return sgfLeave;
}

void __fastcall GameButtonsRelease(void)
{
	sgdwRightButtonState = 16;
	sgdwLeftButtonState = 16;
	sgfLeftButtonDown = FALSE;
	sgfRightButtonDown = FALSE;
	sgfLeftButtonRepeat = FALSE;
	sgfRightButtonRepeat = FALSE;
	SelectClear();
}

void __fastcall GameButtonsClear(void)
{
	sgfLeftButtonDown = FALSE;
	sgfRightButtonDown = FALSE;
	sgfLeftButtonRepeat = FALSE;
	sgfRightButtonRepeat = FALSE;
}

DWORD __fastcall GameGetFrame(void)
{
	return sgtGame.dwFrame;
}

DWORD __fastcall GameGetTickNow(void)
{
	return sgtGame.dwTickNow;
}

DWORD __fastcall GameGetDrawCount(void)
{
	return sgtGame.dwDrawCount;
}
DWORD __fastcall GameGetTileClickWaitTick(void)
{
	return sgtGame.dwTickTileClickWait;
}

void __fastcall GameSetTileClickWaitTick(DWORD dwValue)
{
	sgtGame.dwTickTileClickWait = dwValue;
}

int __fastcall GameGetFps(void)
{
	return sgtGame.nFps;
}
int __fastcall GameGetSkippedFps(void)
{
	return sgtGame.nSkippedFps;
}

DWORD __fastcall GameGetFrameNumber(void)
{
	return sgtGame.dwFrame;
}

DWORD __fastcall GameGetWalkStepArg(void)
{
	return sgtGame.field_44;
}

DWORD __fastcall GameGetMemPool(void)
{
	return sgtGame.dwMemPool;
}

DWORD __fastcall GameGetGameType(void)
{
	return gnGameType;
}

void __fastcall GameExtendLatenessGrace(DWORD dwMs)
{
	DWORD dwTick;

	dwTick = GetTickCount() + dwMs;
	if (dwTick > sgtGame.dwTickLatenessGrace)
		sgtGame.dwTickLatenessGrace = dwTick;
}

void __fastcall GameColorLoad(void)
{
	HANDLE hFile;
	BYTE bValue;

	sgfColor = FALSE;
	if (ArchiveOpenFile(NULL, "Data\\Local\\Color.txt", &hFile, TRUE))
	{
		ArchiveReadFile(NULL, hFile, &bValue, 1);
		ArchiveCloseFile(NULL, hFile);
		if (bValue == '1')
			sgfColor = TRUE;
	}
}

void __fastcall GameColorToggle(void)
{
	sgfColor = sgfColor == FALSE;
}

BOOL __fastcall GameGetColor(void)
{
	return sgfColor;
}

void __fastcall GameSetDifficulty(BYTE bValue)
{
	sgbDifficulty = bValue;
}

void __fastcall GameSetExpansion(BYTE bValue)
{
	sgtGame.fExpansion = bValue;
}

BOOL __fastcall GameIsExpansion(void)
{
	return sgtGame.fExpansion;
}

BYTE __fastcall GameGetDifficulty(void)
{
	return sgbDifficulty;
}

void __fastcall GameInputUnregister(void)
{
	if (GameHasWheel())
		WndProcUnregister(D2GfxWindowGetHandle(), sgatWheelHandlers, 1);
	if (GameHasMButton())
		WndProcUnregister(D2GfxWindowGetHandle(), sgatMButtonHandlers, 2);
	if (GameHasXButton())
		WndProcUnregister(D2GfxWindowGetHandle(), sgatXButtonHandlers, 2);
	if (GameHasMsWheel() && sgatGameHandlers[0].dwId)
		WndProcUnregister(D2GfxWindowGetHandle(), sgatMsWheelHandlers, 1);
}
void __fastcall GameInputRegister(void)
{
	UINT uMsg = 0;
	HWND hWheel = NULL;

	if (GameHasWheel())
		WndProcRegister(D2GfxWindowGetHandle(), sgatWheelHandlers, 1);
	if (GameHasMButton())
		WndProcRegister(D2GfxWindowGetHandle(), sgatMButtonHandlers, 2);
	if (GameHasXButton())
		WndProcRegister(D2GfxWindowGetHandle(), sgatXButtonHandlers, 2);
	if (GameHasMsWheel())
	{
		uMsg = RegisterWindowMessageA("MSH_WHEELSUPPORT_MSG");
		hWheel = FindWindowA("MouseZ", "Magellan MSWHEEL");
		if (hWheel && uMsg && SendMessageA(hWheel, uMsg, 0, 0))
		{
			sgatMsWheelHandlers[0].dwId = uMsg;
			WndProcRegister(D2GfxWindowGetHandle(), sgatMsWheelHandlers, 1);
		}
	}
}

void __fastcall GameLeaveNotifyServer(void)
{
	ClientSetExitOnReturn(FALSE);
	sgfLeaveSent = TRUE;
	MsgSendEndGameAndLeave();
	sgfLeave = TRUE;
}
