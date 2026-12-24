#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\CORE\\WINMAIN.CPP"
#include "D2Client.h"
#include "D2Macros.h"

extern BYTE sgbVideoBusy;
extern BYTE sgbPlaySecondVideo;

int gnAppMode = 3;
static const char *const sgpszTitle = "Diablo II";

extern const char *const gpszTitle100ee01c = "Diablo II";

static BOOL __stdcall ClientCmdHelp(CLIENTCMDARG *ptArg, DWORD dwArg);
static BOOL __stdcall ClientCmdPrecache(CLIENTCMDARG *ptArg, DWORD dwArg);
static BOOL __stdcall ClientCmdRecord(CLIENTCMDARG *ptArg, DWORD dwArg);
static BOOL __stdcall ClientCmdPlay(CLIENTCMDARG *ptArg, DWORD dwArg);
static BOOL __stdcall ClientCmdSet(CLIENTCMDARG *ptArg, DWORD dwArg);
static BOOL __stdcall ClientCmdMode(CLIENTCMDARG *ptArg, DWORD dwArg);

static const PFNCLIENTSTART sgapfnStart[1] =
{
	LngCmdLine,
};

static const CLIENTCMDOPTION sgatCmdOptions[8] =
{
	{ 0, -1, "?", ClientCmdHelp },
	{ 0, -1, "h", ClientCmdHelp },
	{ 0, -1, "help", ClientCmdHelp },
	{ 131072, -1, "set", ClientCmdSet },
	{ 131072, -1, "mode", ClientCmdMode },
	{ 0, -1, "c", ClientCmdPrecache },
	{ 0, -1, "r", ClientCmdRecord },
	{ 0, -1, "p", ClientCmdPlay },
};

static const char *sgapszGen100f53ac[5] =
{
	NULL, NULL, "GEN", (const char *)1, "D2GEN.LOG",
};

extern const char *const sgapszUsage[1] =
{
	"Available command line options:\n"
	"  -set[default command line]\t\tSet new default command line string\n"
	"  -lng[lngfile]\t\t\tUse \"lngfile\" for language resources\n"
	"  -s[name]\t\t\t\tAttach to server \"name\"\n"
	"  -mode[mode]\t\t\tStart in [mode], where mode is\n"
	"  -c\t\t\t\tPrecache\n"
	"  \t\t\t\tgame\n"
	"  \t\t\t\tTyler\n"
	"  \t\t\t\tPath\n"
	"  \t\t\t\tComposite\n",
};

PFNAPPMODE gapfnAppMode[7] =
{
	NULL,
	NULL,
	(PFNAPPMODE)ClientGameMode,
	ClientStartMode,
	ClientCloseMode,
	ClientJoinMode,
	ClientLeaveMode,
};
static const char *sgapszAppModeNames[11] =
{
	NULL,
	NULL,
	"Game",
	NULL,
	NULL,
	NULL,
	NULL,
	"Tyler",
	"Path",
	"Test",
	"Composite",
};
static struct
{
	const char *pszDefaultGameDescription;
	BOOL fExitOnReturn;
} sgtAppNameBlock =
{
	"",
	1,
};
typedef const char *T_sgpszDefaultGameDescription;
#define sgpszDefaultGameDescription (*(T_sgpszDefaultGameDescription *)((BYTE *)&sgtAppNameBlock + 0))
typedef BOOL T_sgfExitOnReturn;
#define sgfExitOnReturn (*(T_sgfExitOnReturn *)((BYTE *)&sgtAppNameBlock + 4))
char sgszExePath[260];
int sganModeStack[APPMODE_STACK_SIZE];
INIT_PARAMS *sgptInitParams;
HINSTANCE sghDllInst;
int sgnStatus;
HACCEL sghAccelTable;
BOOL sgfUsageTold;
int sgnLastAppmode;

void __fastcall ClientSetLeaveAfterVideo(void)
{
	sgbLeaveAfterVideo = 1;
}

void __fastcall ClientResetVideoState(void)
{
	sgbLeaveAfterVideo = 0;
	sgbFastCpu = CpuIsSlow() == 0;
	sgbPlaySecondVideo = 0;
	sgbVideoBusy = 0;
}

void __fastcall ClientSetPlaySecondVideo(void)
{
	sgbPlaySecondVideo = 1;
}

BYTE __fastcall ClientGetVideoBusy(void)
{
	return sgbVideoBusy;
}

void __fastcall ClientAppModePush(int nMode)
{
#line 166
	D2ASSERT(sgnLastAppmode < APPMODE_STACK_SIZE);
	sganModeStack[sgnLastAppmode] = nMode;
	sgnLastAppmode++;
}

int __fastcall ClientAppModePop(void)
{
	int nMode;
	int i;

#line 176
	D2ASSERT(sgnLastAppmode);
	nMode = sganModeStack[0];
	for (i = 1; i < APPMODE_STACK_SIZE - 1; i++)
		sganModeStack[i - 1] = sganModeStack[i];
	sgnLastAppmode--;
	return nMode;
}

static void ClientUsage(void)
{
	char szUser[16];
	DWORD dwSize;

	if (!sgfUsageTold)
	{
		sgfUsageTold = TRUE;
		dwSize = 15;
		GetUserNameA(szUser, &dwSize);
		if (SStrCmp(szUser, "rseis", 2147483647))
			MessageBoxA(NULL, sgapszUsage[0], sgpszTitle, 0);
	}
}

static BOOL __stdcall ClientCmdHelp(CLIENTCMDARG *ptArg, DWORD dwArg)
{
	ClientUsage();
	return FALSE;
}

static BOOL __stdcall ClientCmdPrecache(CLIENTCMDARG *ptArg, DWORD dwArg)
{
	BYTE *pbBlock;
	BYTE *pb;

#line 285
	pbBlock = (BYTE *)D2ALLOC2(100663296);
	for (pb = pbBlock; pb < pbBlock + 100663296; pb += 4096)
		*pb = 0;
#line 288
	D2FREE2(pbBlock);
	return TRUE;
}

static BOOL __stdcall ClientCmdRecord(CLIENTCMDARG *ptArg, DWORD dwArg)
{
	RecordSetRecordOption();
	return TRUE;
}

static BOOL __stdcall ClientCmdPlay(CLIENTCMDARG *ptArg, DWORD dwArg)
{
	RecordReadFileForReplay();
	return TRUE;
}

static BOOL __stdcall ClientCmdSet(CLIENTCMDARG *ptArg, DWORD dwArg)
{
	return SRegSaveString("Diablo II", "Default Command Line", 0, ptArg->pszValue);
}

static BOOL __stdcall ClientCmdMode(CLIENTCMDARG *ptArg, DWORD dwArg)
{
	DWORD nMode;

	for (nMode = 0; nMode < 11; nMode++)
	{
		if (sgapszAppModeNames[nMode] && _stricmp(sgapszAppModeNames[nMode], ptArg->pszValue) == 0)
		{
			gnAppMode = nMode;
			return TRUE;
		}
	}
	ClientUsage();
	return FALSE;
}

void __cdecl ClientDeactivate(void)
{
	HWND hWnd;

	hWnd = D2GfxWindowGetHandle();
	if (hWnd)
		SendMessageA(hWnd, WM_ACTIVATEAPP, 0, 0);
	D2GfxWindowShowAppBars();
}

INIT_PARAMS * __fastcall ClientGetParams(void)
{
	return sgptInitParams;
}

DWORD __fastcall ClientGetComInt(void)
{
	return sgptInitParams->dwComInt;
}

const char * __fastcall ClientGetGameName(void)
{
	const char *psz;

	if (sgptInitParams)
	{
		psz = sgptInitParams->szGameName;
		if (strlen(psz) >= 1)
			return psz;
	}
	return NULL;
}

const char * __fastcall ClientGetGamePassword(void)
{
	const char *psz;

	if (sgptInitParams)
	{
		psz = (const char *)&sgptInitParams->bGamePassword;
		if (strlen(psz) >= 1)
			return psz;
	}
	return NULL;
}

const char * __cdecl ClientGetGameDescription(void)
{
	if (sgptInitParams)
		return (const char *)&sgptInitParams->field_21b[23];
	return sgpszDefaultGameDescription;
}
const char * __fastcall ClientGetServerIp(void)
{
	const char *psz;

	if (sgptInitParams)
	{
		psz = sgptInitParams->szServerIp;
		if (strlen(psz) >= 1)
			return psz;
	}
	return NULL;
}

int __fastcall ClientTestHardcore(void)
{
	return (BYTE)sgptInitParams->wCharFlags & 4;
}

void __fastcall ClientSetCharacterDied(void)
{
	sgptInitParams->wCharFlags |= 8;
}

void __cdecl ClientExit(void)
{
	gnAppMode = APPMODE_EXIT;
}
void __fastcall ClientSetExitOnReturn(BOOL fValue)
{
	sgfExitOnReturn = fValue;
}

BOOL __fastcall ClientGetExitOnReturn(void)
{
	return sgfExitOnReturn;
}
static BOOL __stdcall ClientCmdLineError(DWORD dwArg);
static void __stdcall ClientCmdLineUnknown(DWORD dwArg);

static __inline BOOL ClientReadCmdLine(INIT_PARAMS *ptParams)
{
	char szCmdLine[260];
	DWORD i;

	SCmdRegisterArgList(sgatCmdOptions, 8);
	for (i = 0; i < 1; i++)
	{
		if (!sgapfnStart[i]())
			return FALSE;
	}
	if (!GameOptionsCopy(ptParams))
		return FALSE;
	if (SRegLoadString("Diablo II", "Default Command Line", 0, szCmdLine, 260))
		SCmdProcess(szCmdLine, 0, ClientCmdLineError, ClientCmdLineUnknown);
	{
		DWORD dwSize;

		dwSize = 15;
		if (!gszPlrName[0])
		{
			if (!GetUserNameA(gszPlrName, &dwSize))
				wsprintfA(gszPlrName, "%s", "noname");
		}
	}
	return TRUE;
}

int __stdcall ClientMain(HINSTANCE hInstance, INIT_PARAMS *ptParams)
{
	int nResult;

	sgptInitParams = ptParams;
	MemPoolSystemCompact(0);
	MemPoolSystemDisable(0, 1);
	sghDllInst = hInstance;
	GetModuleFileNameA(hInstance, sgszExePath, 260);
	if (!ClientReadCmdLine(ptParams))
		return 0;
	if (!LngInit())
		return 0;
	D2WinCreateParent();
	D2WinSetWindowProc(ClientWndProc);
	sghAccelTable = LoadAcceleratorsA(sghDllInst, MAKEINTRESOURCEA(101));
	if (!StrNewTableRaw((DWORD)D2WinArchiveGetArchive(), 0, FogIsExpansion()))
		return 0;
	{
		char szLocale[4];

		StrGetLanguageName(szLocale, 0);
		ErrorManagerLog("%s is locale\n", szLocale);
	}
	DataTblsLoadAll(D2WinArchiveGetArchive(), 0, ptParams->dwGameType == 6);
	sgfExitOnReturn = TRUE;
	gnAppMode = APPMODE_START;
	while (gnAppMode != APPMODE_EXIT)
	{
		gnAppMode = gapfnAppMode[gnAppMode]();
#line 662
		D2ASSERT(gnAppMode < APPMODE_LAST);
		D2ASSERT(gnAppMode > APPMODE_CONTINUE);
	}
	D2WinCloseParent();
	DataTblsFreeAll();
	StrDeleteTable();
	LngFree();
	ProfDump();
	MsgShutdownLocalServer();
	if (sgfExitOnReturn)
		nResult = 0;
	else
	{
		switch (ptParams->dwGameType)
		{
		case 0:
		case 8:
		case 9:
			nResult = 4;
			break;
		case 2:
		case 3:
		case 6:
		case 7:
			nResult = 3;
			break;
		default:
			nResult = 4;
			break;
		}
	}
	sgnStatus = nResult;
	return nResult;
}

static BOOL __stdcall ClientCmdLineError(DWORD dwArg)
{
	ClientUsage();
	return FALSE;
}

static void __stdcall ClientCmdLineUnknown(DWORD dwArg)
{
	ClientUsage();
}

void __fastcall ChatOnResolutionChange(DWORD dwMode);
void __fastcall UIOnResolutionChange(DWORD dwMode);

void __fastcall ClientSetResolution(DWORD dwMode)
{
	if (dwMode == D2GfxGetResolution())
		return;
	switch (dwMode)
	{
	case 0:
		gnScreenWidth = 640;
		gnScreenHeight = 480;
		gnResolution = 0;
		break;
	case 2:
		gnScreenWidth = 800;
		gnScreenHeight = 600;
		gnResolution = 1;
		break;
	}
	gnViewWidth = gnScreenWidth;
	gnVisibleHeight = gnScreenHeight - 40;
	gnWindowWidth = gnScreenWidth;
	D2WinResizeWindow(dwMode);
	ScrollSetSplit(ScrollGetSplit());
	UIAutomapResetOffset(1);
	ChatOnResolutionChange(dwMode);
	UIOnResolutionChange(dwMode);
}
