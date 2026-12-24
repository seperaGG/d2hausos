#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\Restart.cpp"
#include "D2Client.h"
#include "D2Macros.h"

#define MAX_CHOICE			4

struct RESTARTUIREC
{
 	DWORD		dwCloseOnMenu;
 	DWORD		dwRestore;
 	DWORD		dwWasOpen;
};

struct RESTARTMENUINFO
{
 	int			nNumItems;
 	int			nItemHeight;
 	int			nButtonY;
 	int			nPentagramY;
 	int			nSliderY;
 	int			field_14;
};

struct RESTARTMENUITEM;
typedef BOOL (__cdecl *PFNRESTARTENABLED)(void);
typedef void (__fastcall *PFNRESTARTITEM)(struct RESTARTMENUITEM *ptItem, DWORD dwArg);

struct RESTARTMENUITEM
{
 	int			nType;
 	BOOL		fExpansion;
 	int			nY;
 	char		pcButtonFile[MAX_PATH];
 	PFNRESTARTENABLED	pfnEnabled;
 	PFNRESTARTITEM		pfnOnChoose;
 	PFNRESTARTITEM		pfnLoad;
 	PFNRESTARTITEM		pfnRefresh;
 	DWORD		dwCount;
 	DWORD		nValue;
 	DWORD		field_120;
 	char		pcChoiceFile[MAX_CHOICE][MAX_PATH];
 	HCELFILE	hButtonCelFile;
 	HCELFILE	ahChoiceCelFiles[MAX_CHOICE];
};

typedef float RESTARTX87;

static RESTARTUIREC sgatRestartUiRecs[NUM_UI] =
{
	{ 0 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1, 1 },
	{ 1, 1 },
	{ 1 },
	{ 0 },
	{ 1, 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1, 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1, 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1 },
	{ 1, 1 }, { 1 }, { 1 },
};
static struct
{
	int anX[8];
	int anY[8];
	DWORD adwKinds[8];
	DWORD adwHeld[8];
	DWORD adwFrames[8];
} sgtMiniButtons = { 0 };
static int sgnMenuSel10140140 = 0;
static RESTARTMENUINFO *sgptMenuInfo = NULL;
static RESTARTMENUITEM *sgptMenuItem = NULL;
static int sgnPentagramFrame = 0;
static DWORD sgdwMenuButtonDown = 0;
static DWORD sgdwSliderHeld = 0;
static HCELFILE sghOptBar = NULL;
static HCELFILE sghOptBarC = NULL;
static HCELFILE sghOptSkull = NULL;
static int sgnPentagramWidth = 0;
static int sgnMenuCursorX = 0;
static int sgnMenuCursorY = 0;
static HCELFILE sghMiniPanel = NULL;
static HCELFILE sghMiniPanelBtn = NULL;
static DWORD sgdwMiniPanelShiftLeft = 0;
static DWORD sgdwMiniPanelShiftRight = 0;
static DWORD sgdwMiniPanelCovered = 0;
static DWORD sgdw10140188 = 0;
static DWORD sgdwMiniPanelSingle = 0;
static DWORD sgdwMiniButtonDown = 0;

static void __fastcall UIRestartSelectOrDragAt(int nX, int nY);
static __inline void __fastcall UIRestartDrawSlider(RESTARTMENUITEM *ptItem, int nItemY, DWORD dwMode, BOOL fCompact);
static void __fastcall UIRestartChooseSelected(_PARAMS *ptMsg);
static int __fastcall UIRestartFindItemAt(int nY);
static void __fastcall UIRestartDrawMiniPanelPic(DWORD dwState);
static void __fastcall UIRestartDrawMiniButton(DWORD dwFrame, int nX, int nY, DWORD dwUnused);
static void __fastcall UIRestartSetMiniButtons(DWORD dwState);
static void __fastcall UIRestartDrawMiniButtons(DWORD dwState);
static void __fastcall UIRestartDrawMiniHint(DWORD dwState);
static void __fastcall UIRestartPressMiniButton(DWORD dwKind, int nIndex);

static BOOL __cdecl UIRestartCanSoundOptions(void);
static BOOL __cdecl UIRestartCanSound(void);
static BOOL __cdecl UIRestartCanMusic(void);
static BOOL __cdecl UIRestartCan3DSound(void);
static void __fastcall UIRestartOn3DSound(RESTARTMENUITEM *ptItem, DWORD dwArg);
static BOOL __cdecl UIRestartCan3DBias(void);
static BOOL __cdecl UIRestartCanEAX(void);
static void __fastcall UIRestartOnEAX(RESTARTMENUITEM *ptItem, DWORD dwArg);
static BOOL __cdecl UIRestartCanNPCSpeech(void);
static BOOL __cdecl UIRestartCanPerspective(void);
static BOOL __cdecl UIRestartCanGamma(void);
static BOOL __cdecl UIRestartCanAutoMapPartyNames(void);
static void __fastcall UIRestartOnOptions(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnExit(DWORD dwMenuItem, HWND *phWnd);
static void __fastcall UIRestartOnReturnToGame(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnSoundOptions(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnVideoOptions(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnAutoMapOptions(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnCfgOptions(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnPrevious(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnSound(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartSetSoundStep(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnMusic(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartSetMusicStep(RESTARTMENUITEM *ptItem, DWORD dwArg);
BOOL __fastcall SoundChanIs3D(void);
BOOL __fastcall SoundChanToggle3D(void);
static void __fastcall UIRestartSet3DSound(RESTARTMENUITEM *ptItem, DWORD dwArg);
BOOL __fastcall SoundChanIsEaxWanted(void);
BOOL __fastcall SoundChanToggleEax(void);
static void __fastcall UIRestartSetEAX(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnPositionalBias(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartSetPositionalBiasStep(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnNPCSpeech(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartLoadNPCSpeech(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnSPrevious(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnLightQuality(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartLoadLightQuality(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnBlendShadow(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartLoadBlendShadow(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnPerspective(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartLoadPerspective(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnGamma(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartLoadGamma(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnContrast(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartLoadContrast(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnResolution(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartSetResolution(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnAutoMapMode(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartSetAutoMapMode(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnAutoMapFade(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartSetAutoMapFade(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnAutoMapCenter(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartSetAutoMapCenter(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnAutoMapParty(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartSetAutoMapParty(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartOnAutoMapPartyNames(RESTARTMENUITEM *ptItem, DWORD dwArg);
static void __fastcall UIRestartSetAutoMapPartyNames(RESTARTMENUITEM *ptItem, DWORD dwArg);

static struct
{
	RESTARTMENUINFO atMenuInfo100ff840[1];
	RESTARTMENUITEM atMenuItem100ff858[3];
	RESTARTMENUINFO atMenuInfo10100518[1];
	RESTARTMENUITEM atMenuItem10100530[5];
	RESTARTMENUINFO atMenuInfo10101a70[1];
	RESTARTMENUITEM atMenuItem10101a88[8];
	RESTARTMENUINFO atMenuInfo10103c88[1];
	RESTARTMENUITEM atMenuItem10103ca0[7];
	RESTARTMENUINFO atMenuInfoVideoEx[1];
	RESTARTMENUITEM atMenuItemVideoEx[8];
	RESTARTMENUINFO atMenuInfo10105620[1];
	RESTARTMENUITEM atMenuItem10105638[7];
} sgtRestartMenus =
{
	{
		{ 3, 50, 39, 51, 0, 0 },
	},
	{
		{
			0,
			0,
			0,
			"Options",
			NULL,
			UIRestartOnOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"Exit",
			NULL,
			(PFNRESTARTITEM)UIRestartOnExit,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"ReturnToGame",
			NULL,
			UIRestartOnReturnToGame,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 5, 50, 39, 51, 0, 0 },
	},
	{
		{
			0,
			0,
			0,
			"SoundOptions",
			UIRestartCanSoundOptions,
			UIRestartOnSoundOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"VideoOptions",
			NULL,
			UIRestartOnVideoOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"AutoMapOptions",
			NULL,
			UIRestartOnAutoMapOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"CfgOptions",
			NULL,
			UIRestartOnCfgOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"Previous",
			NULL,
			UIRestartOnPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 8, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			0,
			0,
			"SoundOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Sound",
			UIRestartCanSound,
			UIRestartOnSound,
			UIRestartSetSoundStep,
			NULL,
			21,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Music",
			UIRestartCanMusic,
			UIRestartOnMusic,
			UIRestartSetMusicStep,
			NULL,
			21,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"3DSound",
			UIRestartCan3DSound,
			UIRestartOn3DSound,
			UIRestartSet3DSound,
			UIRestartSet3DSound,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"EAX",
			UIRestartCanEAX,
			UIRestartOnEAX,
			UIRestartSetEAX,
			UIRestartSetEAX,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"3DBias",
			UIRestartCan3DBias,
			UIRestartOnPositionalBias,
			UIRestartSetPositionalBiasStep,
			NULL,
			21,
			0,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"NPCSpeech",
			UIRestartCanNPCSpeech,
			UIRestartOnNPCSpeech,
			UIRestartLoadNPCSpeech,
			NULL,
			3,
			2,
			0,
			{ "AudioOnly", "TextOnly", "AudioText", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"SPrevious",
			NULL,
			UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 7, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			0,
			0,
			"VideoOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"LightQuality",
			NULL,
			UIRestartOnLightQuality,
			UIRestartLoadLightQuality,
			NULL,
			3,
			2,
			0,
			{ "Low", "Medium", "High", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"BlendShadow",
			NULL,
			UIRestartOnBlendShadow,
			UIRestartLoadBlendShadow,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"Perspective",
			UIRestartCanPerspective,
			UIRestartOnPerspective,
			UIRestartLoadPerspective,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Gamma",
			UIRestartCanGamma,
			UIRestartOnGamma,
			UIRestartLoadGamma,
			NULL,
			21,
			0,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Contrast",
			NULL,
			UIRestartOnContrast,
			UIRestartLoadContrast,
			NULL,
			100,
			50,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"SPrevious",
			NULL,
			UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 8, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			0,
			0,
			"VideoOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			1,
			0,
			"Resolution",
			NULL,
			UIRestartOnResolution,
			UIRestartSetResolution,
			NULL,
			2,
			0,
			0,
			{ "640x480", "800x600", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"LightQuality",
			NULL,
			UIRestartOnLightQuality,
			UIRestartLoadLightQuality,
			NULL,
			3,
			2,
			0,
			{ "Low", "Medium", "High", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"BlendShadow",
			NULL,
			UIRestartOnBlendShadow,
			UIRestartLoadBlendShadow,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"Perspective",
			UIRestartCanPerspective,
			UIRestartOnPerspective,
			UIRestartLoadPerspective,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Gamma",
			UIRestartCanGamma,
			UIRestartOnGamma,
			UIRestartLoadGamma,
			NULL,
			21,
			0,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			2,
			0,
			0,
			"Contrast",
			NULL,
			UIRestartOnContrast,
			UIRestartLoadContrast,
			NULL,
			100,
			50,
			1,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"SPrevious",
			NULL,
			UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
	{
		{ 7, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			0,
			0,
			"AutoMapOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			1,
			0,
			"AutoMapMode",
			NULL,
			UIRestartOnAutoMapMode,
			UIRestartSetAutoMapMode,
			NULL,
			2,
			0,
			0,
			{ "Full", "Mini", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapFade",
			NULL,
			UIRestartOnAutoMapFade,
			UIRestartSetAutoMapFade,
			UIRestartSetAutoMapFade,
			4,
			0,
			0,
			{ "SmallNo", "Center", "Everything", "Auto" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapCenter",
			NULL,
			UIRestartOnAutoMapCenter,
			UIRestartSetAutoMapCenter,
			UIRestartSetAutoMapCenter,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapParty",
			NULL,
			UIRestartOnAutoMapParty,
			UIRestartSetAutoMapParty,
			UIRestartSetAutoMapParty,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			1,
			0,
			0,
			"AutoMapPartyNames",
			UIRestartCanAutoMapPartyNames,
			UIRestartOnAutoMapPartyNames,
			UIRestartSetAutoMapPartyNames,
			UIRestartSetAutoMapPartyNames,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
		{
			0,
			0,
			0,
			"SPrevious",
			NULL,
			UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "", "" },
			NULL,
			{ NULL, NULL, NULL, NULL },
		},
	},
};

static void __fastcall UIRestartOnOptions(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIRestartOpenMenu(0, 1);
}

static void __fastcall UIRestartOnExit(DWORD dwMenuItem, HWND *phWnd)
{
	DWORD i;

	ClientSetExitOnReturn(FALSE);
	SendMessageA(*phWnd, WM_CLOSE, 0, 0);
	GameSetLeaveSent(TRUE);
	if (UIGetState(9))
		UIChangeState(9, 1, 0);
	for (i = 0; i < NUM_UI; i++)
	{
		if (sgatRestartUiRecs[i].dwWasOpen)
			UIChangeState(i, 0, 0);
	}
}

static void __fastcall UIRestartOnReturnToGame(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD i;

	if (UIGetState(9))
		UIChangeState(9, 1, 0);
	for (i = 0; i < NUM_UI; i++)
	{
		if (sgatRestartUiRecs[i].dwWasOpen)
			UIChangeState(i, 0, 0);
	}
}

static BOOL __cdecl UIRestartCanSoundOptions(void)
{
	return SoundChanIsActive();
}

static void __fastcall UIRestartOnSoundOptions(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIRestartOpenMenu(0, 2);
}

static void __fastcall UIRestartOnVideoOptions(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIRestartOpenMenu(0, 3);
}

static void __fastcall UIRestartOnAutoMapOptions(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIRestartOpenMenu(0, 4);
}

static void __fastcall UIRestartOnCfgOptions(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	if (UIGetState(9))
		UIChangeState(9, 1, 0);
	UIChangeState(11, 0, 0);
}

static BOOL __cdecl UIRestartCanSound(void)
{
	return SoundChanIsActive();
}

static void __fastcall UIRestartOnSound(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	D2SoundSetMasterVolume((int)(__int64)(100.0f / (float)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue));
}

static void __fastcall UIRestartSetSoundStep(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD nVolume;

	nVolume = (int)D2SoundGetMasterVolume();
	ptItem->nValue = (int)(__int64)((float)(__int64)(DWORD)(ptItem->dwCount - 1) * (nVolume + 1) * 0.01f);
}

static BOOL __cdecl UIRestartCanMusic(void)
{
	return SoundChanIsActive();
}

static void __fastcall UIRestartOnMusic(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	D2SoundSetMusicVolume((int)(__int64)(100.0f / (float)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue));
}

static void __fastcall UIRestartSetMusicStep(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD nVolume;

	nVolume = (int)D2SoundGetMusicVolume();
	ptItem->nValue = (int)(__int64)((float)(__int64)(DWORD)(ptItem->dwCount - 1) * (nVolume + 1) * 0.01f);
}

static BOOL __cdecl UIRestartCan3DSound(void)
{
	return SoundChanIs3D();
}

static void __fastcall UIRestartOn3DSound(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SoundChanToggle3D();
}

static void __fastcall UIRestartSet3DSound(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	ptItem->nValue = SoundChanTestMixer3D();
}

static BOOL __cdecl UIRestartCan3DBias(void)
{
	return SoundChanTestMixer3D();
}

static void __fastcall UIRestartOnPositionalBias(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	D2SoundSetPositionalBias((int)(__int64)(100.0f / (float)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue));
}

static void __fastcall UIRestartSetPositionalBiasStep(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD nBias;

	nBias = (int)D2SoundGetPositionalBias();
	ptItem->nValue = (int)(__int64)((float)(__int64)(DWORD)(ptItem->dwCount - 1) * (nBias + 1) * 0.01f);
}

static BOOL __cdecl UIRestartCanEAX(void)
{
	return SoundChanIsEaxWanted();
}

static void __fastcall UIRestartOnEAX(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SoundChanToggleEax();
}

static void __fastcall UIRestartSetEAX(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	ptItem->nValue = SoundChanTestMixerEax();
}

static BOOL __cdecl UIRestartCanNPCSpeech(void)
{
	return SoundChanIsActive();
}

static void __fastcall UIRestartOnNPCSpeech(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	D2SoundSetNpcSpeech(ptItem->nValue);
	switch (ptItem->nValue)
	{
	case 0:
		NpcSetSpeechAudio(1);
		UITextSetDisplayBeta(0);
		break;
	case 1:
		NpcSetSpeechAudio(0);
		UITextSetDisplayBeta(1);
		break;
	case 2:
		NpcSetSpeechAudio(1);
		UITextSetDisplayBeta(1);
		break;
	}
}

static void __fastcall UIRestartLoadNPCSpeech(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	ptItem->nValue = (int)D2SoundGetNpcSpeech();
	if (!SoundChanIsActive())
		return;
	D2SoundSetNpcSpeech(ptItem->nValue);
	switch (ptItem->nValue)
	{
	case 0:
		NpcSetSpeechAudio(1);
		UITextSetDisplayBeta(0);
		break;
	case 1:
		NpcSetSpeechAudio(0);
		UITextSetDisplayBeta(1);
		break;
	case 2:
		NpcSetSpeechAudio(1);
		UITextSetDisplayBeta(1);
		break;
	}
}

static void __fastcall UIRestartOnLightQuality(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SRegSaveValue("Diablo II", "Light Quality", 0, ptItem->nValue);
	switch (ptItem->nValue)
	{
	case 0:
		D2GfxSetFlatLighting(1);
		MissileSetLightSwitch(0);
		break;
	case 1:
		D2GfxSetFlatLighting(0);
		MissileSetLightSwitch(0);
		break;
	case 2:
		D2GfxSetFlatLighting(0);
		MissileSetLightSwitch(1);
		break;
	}
}

static void __fastcall UIRestartLoadLightQuality(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SRegLoadValue("Diablo II", "Light Quality", 0, &ptItem->nValue);
	switch (ptItem->nValue)
	{
	case 0:
		D2GfxSetFlatLighting(1);
		MissileSetLightSwitch(0);
		break;
	case 1:
		D2GfxSetFlatLighting(0);
		MissileSetLightSwitch(0);
		break;
	case 2:
		D2GfxSetFlatLighting(0);
		MissileSetLightSwitch(1);
		break;
	}
}

static void __fastcall UIRestartOnBlendShadow(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SRegSaveValue("Diablo II", "Blended Shadows", 0, ptItem->nValue);
	D2GfxSetBlendShadow(ptItem->nValue);
}

static void __fastcall UIRestartLoadBlendShadow(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SRegLoadValue("Diablo II", "Blended Shadows", 0, &ptItem->nValue);
	D2GfxSetBlendShadow(ptItem->nValue);
}

static void __fastcall UIRestartOnResolution(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD dwMode;

	SRegSaveValue("Diablo II", "Resolution", 0, ptItem->nValue);
	dwMode = 0;
	switch (ptItem->nValue)
	{
	case 1:
		dwMode = 2;
		break;
	}
	ClientSetResolution(dwMode);
}

static void __fastcall UIRestartSetResolution(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD dwMode;

	SRegLoadValue("Diablo II", "Resolution", 0, &ptItem->nValue);
	dwMode = 0;
	switch (ptItem->nValue)
	{
	case 1:
		dwMode = 2;
		break;
	}
	ClientSetResolution(dwMode);
}

static BOOL __cdecl UIRestartCanPerspective(void)
{
	return D2GfxGetPerspectiveAllowed();
}

static void __fastcall UIRestartOnPerspective(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SRegSaveValue("Diablo II", "Perspective", 0, ptItem->nValue);
	D2GfxSetPerspective(ptItem->nValue);
	ViewSetRect(sgdwView, 0, 0, gnViewWidth, gnVisibleHeight);
}

static void __fastcall UIRestartLoadPerspective(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SRegLoadValue("Diablo II", "Perspective", 0, &ptItem->nValue);
	if (D2GfxGetPerspectiveAllowed())
	{
		SRegSaveValue("Diablo II", "Perspective", 0, ptItem->nValue);
		D2GfxSetPerspective(ptItem->nValue);
		ViewSetRect(sgdwView, 0, 0, gnViewWidth, gnVisibleHeight);
		return;
	}
	ptItem->nValue = 0;
}

static BOOL __cdecl UIRestartCanGamma(void)
{
	return D2GfxHasGammaControl();
}

static void __fastcall UIRestartOnGamma(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD dwGamma;

	dwGamma = (DWORD)(int)(__int64)(200.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue + 55.0f);
	SRegSaveValue("Diablo II", "Gamma", 0, dwGamma);
	ClientDisplaySetGamma(dwGamma);
}

static void __fastcall UIRestartLoadGamma(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD dwGamma;
	RESTARTX87 flSteps;

	dwGamma = 155;
	SRegLoadValue("Diablo II", "Gamma", 0, &dwGamma);
	flSteps = (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1);
	ptItem->nValue = (int)(__int64)(flSteps * (DWORD)(dwGamma - 54) * 0.005f);
	if (D2GfxHasGammaControl())
	{
		DWORD dwNewGamma;

		dwNewGamma = (DWORD)(int)(__int64)(200.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue + 55.0f);
		SRegSaveValue("Diablo II", "Gamma", 0, dwNewGamma);
		ClientDisplaySetGamma(dwNewGamma);
	}
}

static void __fastcall UIRestartOnContrast(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SRegSaveValue("Diablo II", "Contrast", 0, (DWORD)(int)(__int64)(100.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue));
	D2GfxQueryRenderer(11, ptItem->nValue);
	D2GfxSetGamma(0);
}

static void __fastcall UIRestartLoadContrast(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD dwContrast;
	RESTARTX87 flSteps;

	dwContrast = D2GfxGetDisplayType() != 4 ? 100 : 0;
	SRegLoadValue("Diablo II", "Contrast", 0, &dwContrast);
	flSteps = (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1);
	ptItem->nValue = (int)(__int64)(flSteps * (DWORD)(dwContrast + 1) * 0.01f);
	SRegSaveValue("Diablo II", "Contrast", 0, (DWORD)(int)(__int64)(100.0f / flSteps * (DWORD)ptItem->nValue));
	D2GfxQueryRenderer(11, ptItem->nValue);
	D2GfxSetGamma(0);
}

static void __fastcall UIRestartOnAutoMapMode(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	if (ptItem->nValue > 2)
		ptItem->nValue = 0;
	UIAutomapSetMode(ptItem->nValue);
	SRegSaveValue("Diablo II", "AutoMapMode", 0, ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapMode(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD dwValue;

	SRegLoadValue("Diablo II", "AutoMapMode", 0, &dwValue);
	if (dwValue > 2)
		dwValue = 0;
	UIAutomapSetMode(dwValue);
	ptItem->nValue = UIAutomapGetMode();
}

static void __fastcall UIRestartOnAutoMapFade(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	if (ptItem->nValue > 4)
		ptItem->nValue = 0;
	UIAutomapSetFades(ptItem->nValue);
	SRegSaveValue("Diablo II", "AutoMapFade", 0, ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapFade(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	DWORD dwValue;

	SRegLoadValue("Diablo II", "AutoMapFade", 0, &dwValue);
	if (dwValue > 4)
	{
		dwValue = 0;
		UIAutomapSetFades(dwValue);
	}
	ptItem->nValue = UIAutomapGetFades();
}

static void __fastcall UIRestartOnAutoMapCenter(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIAutomapSetCenters((BOOL)ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapCenter(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	ptItem->nValue = UIAutomapGetCenters();
}

static void __fastcall UIRestartOnAutoMapParty(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIAutomapSetParty((BOOL)ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapParty(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	ptItem->nValue = UIAutomapGetParty();
}

static BOOL __cdecl UIRestartCanAutoMapPartyNames(void)
{
	return UIAutomapGetParty();
}

static void __fastcall UIRestartOnAutoMapPartyNames(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIAutomapSetPartyNames((BOOL)ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapPartyNames(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	ptItem->nValue = UIAutomapGetParty() && UIAutomapGetPartyNames();
}

static void __fastcall UIRestartOnPrevious(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIRestartOpenMenu(0, 0);
}

static void __fastcall UIRestartOnSPrevious(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIRestartOpenMenu(0, 1);
}

void __stdcall UIRestartMenuOnLButtonDown(_PARAMS *ptMsg)
{
	int nX;
	int nY;
	int nIndex;

	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (int)(WORD)ptMsg->dwLParam;
	nIndex = UIRestartFindItemAt(nY);
	if (nIndex != -1)
		sgnMenuSel10140140 = nIndex;
	UIRestartSelectOrDragAt(nX, nY);
	sgdwMenuButtonDown = 1;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static int __fastcall UIRestartFindItemAt(int nY)
{
	int nHalf;
	int nMiddle;
	int nIndex;
	int i;

	nIndex = -1;
	nHalf = sgptMenuInfo->nItemHeight * sgptMenuInfo->nNumItems / 2;
	nMiddle = (gnScreenHeight - 80) / 2;
	if (nY > nMiddle - nHalf && nY < nMiddle + nHalf)
	{
		for (i = 0; i < sgptMenuInfo->nNumItems; i++)
		{
			if (sgptMenuItem[i].nY && nY >= sgptMenuItem[i].nY + sgptMenuInfo->nNumItems)
				nIndex = i;
		}
		if (nIndex < 0)
			return nIndex;
		if (sgptMenuItem[nIndex].nType == -1 || (sgptMenuItem[nIndex].pfnEnabled && !sgptMenuItem[nIndex].pfnEnabled()))
			nIndex = -1;
	}
	return nIndex;
}

static void __fastcall UIRestartSelectOrDragAt(int nX, int nY)
{
	RESTARTMENUITEM *ptItem;
	int nOld;
	int nLeft;
	int nSlider;
	int nStart;

	if (!sgdwSliderHeld)
	{
		if (UIRestartFindItemAt(nY) != sgnMenuSel10140140)
			return;
	}
	nOld = sgptMenuItem[sgnMenuSel10140140].nValue;
	if (!sgptMenuItem[sgnMenuSel10140140].pfnEnabled || sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
	{
		ptItem = &sgptMenuItem[sgnMenuSel10140140];
		switch (sgptMenuItem[sgnMenuSel10140140].nType)
		{
		case 2:
			nLeft = gnScreenWidth / 2 - 59;
			nSlider = gnScreenWidth / 2 - 60;
			if (!ptItem->hButtonCelFile)
			{
				nLeft = gnScreenWidth / 2 - 144;
				nSlider = gnScreenWidth / 2 - 145;
			}
			if (sgdwSliderHeld || (nX > nLeft && nX < nLeft + 289))
			{
				nStart = nSlider + 12;
				if (nX < nStart)
					ptItem->nValue = 0;
				else if (nX > nStart + 265)
					ptItem->nValue = ptItem->dwCount - 1;
				else
					ptItem->nValue = (int)(__int64)((RESTARTX87)(nX - nStart) / (265.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * 0.5f) + 1.0f) / 2;
				sgdwSliderHeld = 1;
			}
		}
	}
	ptItem = &sgptMenuItem[sgnMenuSel10140140];
	if (nOld != sgptMenuItem[sgnMenuSel10140140].nValue)
	{
		if (ptItem->pfnOnChoose)
			ptItem->pfnOnChoose(ptItem, 0);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
}

void __stdcall UIRestartMenuOnLButtonUp(_PARAMS *ptMsg)
{
	int nY;

	nY = (int)(ptMsg->dwLParam >> 16);
	if (sgdwMenuButtonDown)
	{
		if (UIRestartFindItemAt(nY) == sgnMenuSel10140140)
			UIRestartChooseSelected(ptMsg);
	}
	GameButtonsRelease();
	sgdwMenuButtonDown = 0;
	sgdwSliderHeld = 0;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __fastcall UIRestartChooseSelected(_PARAMS *ptMsg)
{
	RESTARTMENUITEM *ptItem;

	ptItem = &sgptMenuItem[sgnMenuSel10140140];
	if (ptItem->pfnEnabled && !ptItem->pfnEnabled())
		return;
	ptItem = &sgptMenuItem[sgnMenuSel10140140];
	switch (ptItem->nType)
	{
	case 0:
		if (!ptItem->pfnOnChoose)
			return;
		ptItem->pfnOnChoose(ptItem, (DWORD)ptMsg);
		SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
		return;
	case 1:
		sgptMenuItem[sgnMenuSel10140140].nValue++;
		if ((DWORD)sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
			sgptMenuItem[sgnMenuSel10140140].nValue = 0;
		if (sgptMenuItem[sgnMenuSel10140140].pfnOnChoose)
			sgptMenuItem[sgnMenuSel10140140].pfnOnChoose(&sgptMenuItem[sgnMenuSel10140140], (DWORD)ptMsg);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
		return;
	}
}

void __stdcall UIRestartMenuOnDownKey(_PARAMS *ptMsg)
{
	for (;;)
	{
		sgnMenuSel10140140++;
		if (sgnMenuSel10140140 > sgptMenuInfo->nNumItems - 1)
			sgnMenuSel10140140 = 0;
		if (sgptMenuItem[sgnMenuSel10140140].nType == -1)
			continue;
		if (sgptMenuItem[sgnMenuSel10140140].pfnEnabled && !sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
			continue;
		break;
	}
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIRestartMenuOnUpKey(_PARAMS *ptMsg)
{
	for (;;)
	{
		sgnMenuSel10140140--;
		if (sgnMenuSel10140140 < 0)
			sgnMenuSel10140140 = sgptMenuInfo->nNumItems - 1;
		if (sgptMenuItem[sgnMenuSel10140140].nType == -1)
			continue;
		if (sgptMenuItem[sgnMenuSel10140140].pfnEnabled && !sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
			continue;
		break;
	}
	SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIRestartMenuOnLeftKey(_PARAMS *ptMsg)
{
	DWORD nOld;

	nOld = sgptMenuItem[sgnMenuSel10140140].nValue;
	if (!sgptMenuItem[sgnMenuSel10140140].pfnEnabled || sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
	{
		switch (sgptMenuItem[sgnMenuSel10140140].nType)
		{
		case 1:
			--sgptMenuItem[sgnMenuSel10140140].nValue;
			if (sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
				sgptMenuItem[sgnMenuSel10140140].nValue = sgptMenuItem[sgnMenuSel10140140].dwCount - 1;
			break;
		case 2:
			--sgptMenuItem[sgnMenuSel10140140].nValue;
			if (sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
				sgptMenuItem[sgnMenuSel10140140].nValue = 0;
			break;
		}
	}
	if (nOld != sgptMenuItem[sgnMenuSel10140140].nValue)
	{
		if (sgptMenuItem[sgnMenuSel10140140].pfnOnChoose)
			sgptMenuItem[sgnMenuSel10140140].pfnOnChoose(&sgptMenuItem[sgnMenuSel10140140], 0);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIRestartMenuOnRightKey(_PARAMS *ptMsg)
{
	DWORD nOld;

	nOld = sgptMenuItem[sgnMenuSel10140140].nValue;
	if (!sgptMenuItem[sgnMenuSel10140140].pfnEnabled || sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
	{
		switch (sgptMenuItem[sgnMenuSel10140140].nType)
		{
		case 1:
			++sgptMenuItem[sgnMenuSel10140140].nValue;
			if (sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
				sgptMenuItem[sgnMenuSel10140140].nValue = 0;
			break;
		case 2:
			++sgptMenuItem[sgnMenuSel10140140].nValue;
			if (sgptMenuItem[sgnMenuSel10140140].nValue > sgptMenuItem[sgnMenuSel10140140].dwCount - 1)
				sgptMenuItem[sgnMenuSel10140140].nValue = sgptMenuItem[sgnMenuSel10140140].dwCount - 1;
			break;
		}
	}
	if (nOld != sgptMenuItem[sgnMenuSel10140140].nValue)
	{
		if (sgptMenuItem[sgnMenuSel10140140].pfnOnChoose)
			sgptMenuItem[sgnMenuSel10140140].pfnOnChoose(&sgptMenuItem[sgnMenuSel10140140], 0);
		SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIRestartMenuOnEnterKey(_PARAMS *ptMsg)
{
	UIRestartChooseSelected(ptMsg);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UIRestartLoadMenu(RESTARTMENUINFO *ptMenuInfo, RESTARTMENUITEM *ptMenuItem)
{
	int ii;
	DWORD jj;

#line 1303
	D2ASSERT(ptMenuInfo);
	D2ASSERT(ptMenuItem);
	char szPath[MAX_PATH] = "";
	char szLanguage[4] = "";
	StrGetLanguageName(szLanguage, 0);
	for (ii = 0; ii < ptMenuInfo->nNumItems; ii++)
	{
		if (ptMenuItem[ii].fExpansion && !FogIsExpansion())
			continue;
		if (ptMenuItem[ii].pcButtonFile[0])
		{
			sprintf(szPath, "%s\\UI\\%s\\%s", "DATA\\LOCAL", szLanguage, ptMenuItem[ii].pcButtonFile);
			ptMenuItem[ii].hButtonCelFile = ArchiveLoadCel(szPath, 0);
			if (ptMenuItem[ii].nType == 1)
			{
#line 1364
				D2ASSERT(ptMenuItem[ii].dwCount > 0 && ptMenuItem[ii].dwCount <= MAX_CHOICE);
				for (jj = 0; jj < ptMenuItem[ii].dwCount; jj++)
				{
					D2ASSERT(ptMenuItem[ii].pcChoiceFile[jj][0] != 0);
					sprintf(szPath, "%s\\UI\\%s\\%s", "DATA\\LOCAL", szLanguage, ptMenuItem[ii].pcChoiceFile[jj]);
					ptMenuItem[ii].ahChoiceCelFiles[jj] = ArchiveLoadCel(szPath, 0);
				}
			}
		}
		if (ptMenuItem[ii].pfnLoad)
			ptMenuItem[ii].pfnLoad(&ptMenuItem[ii], 0);
	}
}

void __fastcall UIRestartInitMenus(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwFrames;
	int nWidth;
	int nFrameWidth;

	UIRestartLoadMenu(sgtRestartMenus.atMenuInfo100ff840, sgtRestartMenus.atMenuItem100ff858);
	UIRestartLoadMenu(sgtRestartMenus.atMenuInfo10100518, sgtRestartMenus.atMenuItem10100530);
	UIRestartLoadMenu(sgtRestartMenus.atMenuInfo10101a70, sgtRestartMenus.atMenuItem10101a88);
	UIRestartLoadMenu(sgtRestartMenus.atMenuInfoVideoEx, sgtRestartMenus.atMenuItemVideoEx);
	UIRestartLoadMenu(sgtRestartMenus.atMenuInfo10103c88, sgtRestartMenus.atMenuItem10103ca0);
	UIRestartLoadMenu(sgtRestartMenus.atMenuInfo10105620, sgtRestartMenus.atMenuItem10105638);
	sgptMenuInfo = sgtRestartMenus.atMenuInfo100ff840;
	sgptMenuItem = sgtRestartMenus.atMenuItem100ff858;
	char szPath[MAX_PATH] = "";
	sprintf(szPath, "%s\\UI\\Widgets\\OptBar", "DATA\\GLOBAL");
	sghOptBar = ArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\Widgets\\OptBarC", "DATA\\GLOBAL");
	sghOptBarC = ArchiveLoadCel(szPath, 0);
	sprintf(szPath, "%s\\UI\\Widgets\\OptSkull", "DATA\\GLOBAL");
	sghOptSkull = ArchiveLoadCel(szPath, 0);
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = UIGetPentagramFile();
	dwFrames = D2CMPCelFileGetNumFrames(tCelContext.hCelFile);
	nWidth = 0;
	for (tCelContext.dwFrame = 0; tCelContext.dwFrame < dwFrames; tCelContext.dwFrame++)
	{
		nFrameWidth = (int)D2CMPCelGetWidth(D2CMPCelContextGetCel(&tCelContext));
		if (nWidth <= nFrameWidth)
			nWidth = nFrameWidth;
	}
	sgnPentagramWidth = nWidth;
}

void __fastcall UIRestartUnloadMenu(RESTARTMENUINFO *ptMenuInfo, RESTARTMENUITEM *ptMenuItem)
{
	int ii;
	DWORD jj;

#line 1445
	D2ASSERT(ptMenuInfo);
	D2ASSERT(ptMenuItem);
	for (ii = 0; ii < ptMenuInfo->nNumItems; ii++)
	{
		if (ptMenuItem[ii].hButtonCelFile)
		{
			ArchiveFreeCel(ptMenuItem[ii].hButtonCelFile);
			ptMenuItem[ii].hButtonCelFile = NULL;
		}
		if (ptMenuItem[ii].nType == 1)
		{
#line 1475
			D2ASSERT(ptMenuItem[ii].dwCount > 0 && ptMenuItem[ii].dwCount <= MAX_CHOICE);
			for (jj = 0; jj < ptMenuItem[ii].dwCount; jj++)
			{
				if (ptMenuItem[ii].ahChoiceCelFiles[jj])
				{
					ArchiveFreeCel(ptMenuItem[ii].ahChoiceCelFiles[jj]);
					ptMenuItem[ii].ahChoiceCelFiles[jj] = NULL;
				}
			}
		}
	}
}

void __fastcall UIRestartShutdownMenus(void)
{
	sgptMenuInfo = NULL;
	sgptMenuItem = NULL;
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10105620, sgtRestartMenus.atMenuItem10105638);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfoVideoEx, sgtRestartMenus.atMenuItemVideoEx);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10103c88, sgtRestartMenus.atMenuItem10103ca0);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10101a70, sgtRestartMenus.atMenuItem10101a88);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10100518, sgtRestartMenus.atMenuItem10100530);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo100ff840, sgtRestartMenus.atMenuItem100ff858);
	if (sghOptBar)
	{
		ArchiveFreeCel(sghOptBar);
		sghOptBar = NULL;
	}
	if (sghOptBarC)
	{
		ArchiveFreeCel(sghOptBarC);
		sghOptBarC = NULL;
	}
	if (sghOptSkull)
	{
		ArchiveFreeCel(sghOptSkull);
		sghOptSkull = NULL;
	}
}

void __fastcall UIRestartOpenMenu(BOOL fClose, DWORD dwMenu)
{
	DWORD i;

	if (fClose)
	{
		for (i = 0; i < NUM_UI; i++)
		{
			sgatRestartUiRecs[i].dwWasOpen = 0;
			if (sgatRestartUiRecs[i].dwCloseOnMenu)
			{
				if (sgatRestartUiRecs[i].dwRestore)
					sgatRestartUiRecs[i].dwWasOpen = UIGetState(i);
				if (UIGetState(i))
					UIChangeState(i, 1, 0);
			}
		}
	}
	UIChangeState(9, 0, 0);
	switch (dwMenu)
	{
	case 0:
		sgptMenuInfo = sgtRestartMenus.atMenuInfo100ff840;
		sgptMenuItem = sgtRestartMenus.atMenuItem100ff858;
		break;
	case 1:
		sgptMenuInfo = sgtRestartMenus.atMenuInfo10100518;
		sgptMenuItem = sgtRestartMenus.atMenuItem10100530;
		break;
	case 2:
		sgptMenuInfo = sgtRestartMenus.atMenuInfo10101a70;
		sgptMenuItem = sgtRestartMenus.atMenuItem10101a88;
		break;
	case 3:
		if (FogIsExpansion())
		{
			sgptMenuInfo = sgtRestartMenus.atMenuInfoVideoEx;
			sgptMenuItem = sgtRestartMenus.atMenuItemVideoEx;
		}
		else
		{
			sgptMenuInfo = sgtRestartMenus.atMenuInfo10103c88;
			sgptMenuItem = sgtRestartMenus.atMenuItem10103ca0;
		}
		break;
	case 4:
		sgptMenuInfo = sgtRestartMenus.atMenuInfo10105620;
		sgptMenuItem = sgtRestartMenus.atMenuItem10105638;
		break;
	}
	sgnMenuSel10140140 = sgptMenuInfo->nNumItems - 1;
	if (dwMenu == 5)
		sgnMenuSel10140140 = 1;
}

void __fastcall UIRestartCloseMenu(BOOL fRestore)
{
	DWORD i;

	if (UIGetState(9))
		UIChangeState(9, 1, 0);
	if (fRestore)
	{
		for (i = 0; i < NUM_UI; i++)
		{
			if (sgatRestartUiRecs[i].dwWasOpen)
				UIChangeState(i, 0, 0);
		}
	}
}

static __inline void __fastcall UIRestartDrawSlider(RESTARTMENUITEM *ptItem, int nItemY, DWORD dwMode, BOOL fCompact)
{
	D2CELCONTEXT tKnob;
	HCELFILE hBar;
	int nY;
	int nBase;
	int nLeft;
	int nKnob;
	int nKnobY;
	int nBoxesY;
	int nFill;
	int nBarX;
	DWORD dwAlign;

	nY = sgptMenuInfo->nSliderY + nItemY;
	nBase = fCompact ? gnScreenWidth / 2 - 145 : gnScreenWidth / 2 - 60;
	nKnob = nBase - (int)(__int64)(-265.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue);
	nKnobY = nY - (ptItem->field_120 == 0) - 1;
	nFill = nKnob - nBase + 12;
	nBoxesY = nY - 30;
	nLeft = fCompact ? gnScreenWidth / 2 - 144 : gnScreenWidth / 2 - 59;
	GfxDrawRect(nLeft, nBoxesY, nFill, 30, 0, ptItem->field_120 ? 1 : 2);
	GfxDrawRect(nLeft + nFill, nBoxesY, 289 - nFill, 30, 0, ptItem->field_120 != 0);
	nBarX = gnScreenWidth / 2 + 230;
	dwAlign = 2;
	if (fCompact)
	{
		nBarX = gnScreenWidth / 2;
		dwAlign = 1;
	}
	hBar = ptItem->field_120 ? sghOptBarC : sghOptBar;
	D2WinFontDrawCelFile(hBar, nBarX, nY, dwAlign, dwMode, -1);
	memset(&tKnob, 0, sizeof(tKnob));
	tKnob.hCelFile = sghOptSkull;
	D2GfxScaleDrawCel(&tKnob, nKnob, nKnobY, -1, dwMode, 0);
}

void __fastcall UIRestartDrawMenu(void)
{
	D2CELCONTEXT tCelContext;
	RESTARTMENUITEM *ptItem;
	int nCursorX;
	int nCursorY;
	int nTop;
	int nIndex;
	DWORD dwMode;
	BOOL fEnabled;
	int nItemY;
	int nY;
	int nSelY;
	int nShown;
	int i, k;

#line 1685
	D2ASSERT(sgptMenuInfo);
	D2ASSERT(sgptMenuItem);
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	nTop = (gnScreenHeight - 80) / 2 - sgptMenuInfo->nItemHeight * sgptMenuInfo->nNumItems / 2;
	if (sgnMenuCursorY != nCursorY || sgnMenuCursorX != nCursorX)
	{
		sgnMenuCursorY = nCursorY;
		sgnMenuCursorX = nCursorX;
		if (sgdwMenuButtonDown)
			UIRestartSelectOrDragAt(nCursorX, nCursorY);
		else
		{
			nIndex = UIRestartFindItemAt(nCursorY);
			if (nIndex != -1)
				sgnMenuSel10140140 = nIndex;
		}
	}
	nShown = 0;
	for (i = 0; i < sgptMenuInfo->nNumItems; i++)
	{
		sgptMenuItem[i].nY = 0;
		if (sgptMenuItem[i].fExpansion && !FogIsExpansion())
			continue;
		ptItem = &sgptMenuItem[i];
		fEnabled = !ptItem->pfnEnabled || ptItem->pfnEnabled();
		dwMode = fEnabled ? 5 : 1;
		ptItem = &sgptMenuItem[i];
		if (ptItem->pfnRefresh)
			ptItem->pfnRefresh(ptItem, 0);
		nItemY = sgptMenuInfo->nItemHeight * nShown + nTop;
		nY = sgptMenuInfo->nButtonY + nItemY;
		sgptMenuItem[i].nY = nItemY;
		switch (sgptMenuItem[i].nType + 1)
		{
		case 0:
		case 1:
			D2WinFontDrawCelFile(sgptMenuItem[i].hButtonCelFile, gnScreenWidth / 2, nY, 1, dwMode, -1);
			break;
		case 2:
			D2WinFontDrawCelFile(sgptMenuItem[i].hButtonCelFile, gnScreenWidth / 2 - 230, nY, 0, dwMode, -1);
			D2WinFontDrawCelFile(sgptMenuItem[i].ahChoiceCelFiles[sgptMenuItem[i].nValue], gnScreenWidth / 2 + 230, nY, 2, dwMode, -1);
			break;
		case 3:
			if (sgptMenuItem[i].hButtonCelFile)
				D2WinFontDrawCelFile(sgptMenuItem[i].hButtonCelFile, gnScreenWidth / 2 - 230, nY, 0, dwMode, -1);
			UIRestartDrawSlider(&sgptMenuItem[i], nItemY, dwMode, !sgptMenuItem[i].hButtonCelFile);
			break;
		}
		nShown++;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = UIGetPentagramFile();
	if (sgnPentagramFrame)
		tCelContext.dwFrame = 8 - sgnPentagramFrame;
	else
		tCelContext.dwFrame = 0;
	nSelY = sgptMenuItem[sgnMenuSel10140140].nY + sgptMenuInfo->nPentagramY;
	D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 - sgnPentagramWidth - 249, nSelY, -1, 5, 0);
	tCelContext.dwFrame = sgnPentagramFrame;
	D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 + 249, nSelY, -1, 5, 0);
	if (UITestAnimTickDue())
		sgnPentagramFrame = (sgnPentagramFrame + 1) % 8;
}

void __fastcall UIRestartLoadAlwaysRun(void)
{
	DWORD dwValue;

	dwValue = 0;
	SRegLoadValue("Diablo II", "Always Run", 0, &dwValue);
	GameSetAlwaysRun(dwValue);
}

void __fastcall UIRestartSaveAlwaysRun(void)
{
	SRegSaveValue("Diablo II", "Always Run", 0, GameGetAlwaysRun());
}

void __fastcall UIRestartDrawMiniPanel(void)
{
	D2CELCONTEXT tCelContext;
	BOOL fPanels;
	BOOL fSides;
	int nCount;
	int i;

	fPanels = FALSE;
	if (UIGetState(23) || UIGetState(25) || UIGetState(26) || UIGetState(12) || UIGetState(28) || UIGetState(29) || UIGetState(24) || UIGetState(3) || UIGetState(16) || UIGetState(22) || UIGetState(36) || UIGetState(2) || UIGetState(15) || UIGetState(20) || UIGetState(27))
	{
		fPanels = TRUE;
		sgdwMiniPanelShiftRight = TRUE;
	}
	else
		sgdwMiniPanelShiftRight = FALSE;
	if (UIGetState(36))
	{
		fPanels = TRUE;
		sgdwMiniPanelShiftRight = TRUE;
	}
	fSides = FALSE;
	if (UIGetState(23) || UIGetState(25) || UIGetState(28) || UIGetState(26) || UIGetState(12) || UIGetState(24) || UIGetState(27) || UIGetState(3))
	{
		fSides = TRUE;
		sgdwMiniPanelShiftLeft = TRUE;
	}
	if ((UIGetState(31) || UIPanelTestBeltHasUpperRows()) && UIPanelGetBeltRowCount() > 1)
	{
		fSides = TRUE;
		sgdwMiniPanelShiftLeft = TRUE;
	}
	if (UIGetState(1) || UIGetState(4))
	{
		fSides = TRUE;
		sgdwMiniPanelShiftLeft = TRUE;
	}
	else
		sgdwMiniPanelShiftLeft = FALSE;
	if (fPanels && !fSides)
	{
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghMiniPanel;
		D2GfxScaleDrawCel(&tCelContext, (sgdwMiniPanelSingle ? gnScreenWidth / 2 + 56 : gnScreenWidth / 2 + 35) - 2, gnScreenHeight - 47, -1, 5, 0);
		UIRestartSetMiniButtons(3);
		nCount = 8;
		if (sgdwMiniPanelSingle)
			nCount = 7;
		for (i = 0; i < nCount; i++)
		{
			if (sgtMiniButtons.adwHeld[i] == 1)
				UIRestartDrawMiniButton(sgtMiniButtons.adwFrames[i] + 1, sgtMiniButtons.anX[i], sgtMiniButtons.anY[i], 1);
			else
				UIRestartDrawMiniButton(sgtMiniButtons.adwFrames[i], sgtMiniButtons.anX[i], sgtMiniButtons.anY[i], 1);
		}
		UIRestartDrawMiniHint(3);
		sgdwMiniPanelCovered = 0;
	}
	if (!fPanels && !fSides)
	{
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghMiniPanel;
		D2GfxScaleDrawCel(&tCelContext, (sgdwMiniPanelSingle ? gnScreenWidth / 2 - 74 : gnScreenWidth / 2 - 84) - 3, gnScreenHeight - 47, -1, 5, 0);
		UIRestartSetMiniButtons(2);
		UIRestartDrawMiniButtons(1);
		UIRestartDrawMiniHint(2);
		sgdwMiniPanelCovered = 0;
	}
	if (!fPanels && fSides)
	{
		UIRestartDrawMiniPanelPic(1);
		UIRestartSetMiniButtons(1);
		UIRestartDrawMiniButtons(1);
		UIRestartDrawMiniHint(1);
		sgdwMiniPanelCovered = 0;
	}
	if (fPanels && fSides)
	{
		UIRestartDrawMiniPanelPic(0);
		UIRestartSetMiniButtons(0);
		UIRestartDrawMiniButtons(0);
		UIRestartDrawMiniHint(0);
		sgdwMiniPanelCovered = 1;
	}
}

static void __fastcall UIRestartDrawMiniPanelPic(DWORD dwState)
{
	D2CELCONTEXT tCelContext;
	if (!dwState)
		return;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghMiniPanel;
	switch (dwState)
	{
	case 1:
		D2GfxScaleDrawCel(&tCelContext, gnScreenWidth / 2 - 205, gnScreenHeight - 47, -1, 5, 0);
		break;
	case 2:
		D2GfxScaleDrawCel(&tCelContext, (sgdwMiniPanelSingle ? gnScreenWidth / 2 - 74 : gnScreenWidth / 2 - 84) - 3, gnScreenHeight - 47, -1, 5, 0);
		break;
	case 3:
		D2GfxScaleDrawCel(&tCelContext, (sgdwMiniPanelSingle ? gnScreenWidth / 2 + 56 : gnScreenWidth / 2 + 35) - 2, gnScreenHeight - 47, -1, 5, 0);
		break;
	}
}
static void __fastcall UIRestartDrawMiniButton(DWORD dwFrame, int nX, int nY, DWORD dwUnused)
{
	D2CELCONTEXT tCelContext;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sghMiniPanelBtn;
	tCelContext.dwFrame = dwFrame;
	D2GfxScaleDrawCel(&tCelContext, nX, nY, -1, 5, 0);
}

static void __fastcall UIRestartSetMiniButtons(DWORD dwState)
{
	BOOL fSingle;
	int nCount;
	int nFrameSkip;
	int nSkip;
	int nMiddle;
	int nX;
	int nY;
	int i;

	fSingle = sgdwMiniPanelSingle;
	nFrameSkip = 0;
	nCount = 8;
	if (fSingle)
		nCount = 7;
	nSkip = 0;
	if (!dwState)
		return;
	nMiddle = gnScreenWidth / 2;
	nX = nMiddle - 84;
	if (fSingle)
		nX = nMiddle - 74;
	nY = gnScreenHeight - 50;
	if (dwState == 1)
		nX = nMiddle - 202;
	else if (dwState == 3)
		nX = fSingle ? nMiddle + 57 : nMiddle + 35;
	sgtMiniButtons.anX[0] = nX;
	sgtMiniButtons.anY[0] = nY;
	sgtMiniButtons.adwKinds[0] = 0;
	sgtMiniButtons.adwFrames[0] = 0;
	nX += 21;
	for (i = 1; i < nCount; i++)
	{
		sgtMiniButtons.anX[i] = nX;
		sgtMiniButtons.anY[i] = nY;
		if (fSingle)
		{
			if (i == 3)
			{
				nFrameSkip += 2;
				nSkip++;
			}
			sgtMiniButtons.adwKinds[i] = nSkip + i;
			sgtMiniButtons.adwFrames[i] = nFrameSkip + i * 2;
		}
		else
		{
			sgtMiniButtons.adwKinds[i] = i;
			sgtMiniButtons.adwFrames[i] = i * 2;
		}
		nX += 21;
	}
}

static void __fastcall UIRestartDrawMiniButtons(DWORD dwState)
{
	D2CELCONTEXT tHeld;
	D2CELCONTEXT tCelContext;
	int nCount;
	int i, k;

	nCount = 8;
	if (!dwState)
		return;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	for (i = 0; i < nCount; i++)
	{
		if (sgtMiniButtons.adwHeld[i] == 1)
		{
			memset(&tHeld, 0, sizeof(tHeld));
			tHeld.hCelFile = sghMiniPanelBtn;
			tHeld.dwFrame = sgtMiniButtons.adwFrames[i] + 1;
			D2GfxScaleDrawCel(&tHeld, sgtMiniButtons.anX[i], sgtMiniButtons.anY[i], -1, 5, 0);
		}
		else
		{
			memset(&tCelContext, 0, sizeof(tCelContext));
			tCelContext.hCelFile = sghMiniPanelBtn;
			tCelContext.dwFrame = sgtMiniButtons.adwFrames[i];
			D2GfxScaleDrawCel(&tCelContext, sgtMiniButtons.anX[i], sgtMiniButtons.anY[i], -1, 5, 0);
		}
	}
}

static void __fastcall UIRestartDrawMiniHint(DWORD dwState)
{

	int nCursorX;
	int nCursorY;
	int nShift;
	int nCount;
	int nX;
	int nY;
	DWORD dwString;
	BOOL fKeys;
	DWORD dwCommand;
	BOOL fSingleLocal;
	int i, k;

	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	nShift = 0;
	fSingleLocal = sgdwMiniPanelSingle;
	nCount = 8;
	if (fSingleLocal)
		nCount = 7;
	if (!dwState)
		return;
	if (dwState == 1)
		nShift = -118;
	else if (dwState == 3)
		nShift = 119;
	if (nCursorX <= nShift + gnScreenWidth / 2 - 84 || nCursorX >= nShift + gnScreenWidth / 2 + 89 || nCursorY <= gnScreenHeight - 69 || nCursorY >= gnScreenHeight - 47 || nCount <= 0)
		return;
	for (i = 0; i < nCount; i++)
	{
		if (nCursorX <= sgtMiniButtons.anX[i] || nCursorX >= sgtMiniButtons.anX[i] + 20)
			continue;
		nX = sgtMiniButtons.anX[i];
		nY = sgtMiniButtons.anY[i];
		fKeys = FALSE;
		dwCommand = 57;
		switch (sgtMiniButtons.adwKinds[i])
		{
		case 0: dwString = 4169; fKeys = TRUE; dwCommand = 0; break;
		case 1: fKeys = TRUE; dwString = 4170; dwCommand = 1; break;
		case 2: dwString = 4171; fKeys = TRUE; dwCommand = 12; break;
		case 3: dwString = 4172; fKeys = TRUE; dwCommand = 2; break;
		case 4: dwString = 4173; fKeys = TRUE; dwCommand = 7; break;
		case 5: dwString = 4174; fKeys = TRUE; dwCommand = 3; break;
		case 6: dwString = 4175; fKeys = TRUE; dwCommand = 4; break;
		case 7: dwString = 4176; break;
		default: continue;
		}
		Unicode wszText[200];
		D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
		if (fKeys && dwCommand != 57)
		{
			Unicode wszKey[30];
			if (UICmdTblFindKey(dwCommand, 1) != 65535)
			{
				for (k = 0; k < 15; k++)
					((DWORD *)wszKey)[k] = 0;
				D2LangUnicodesprintf(30, wszKey, (const WORD *)D2LangStrGetStringByIndex(4178), UICmdTblFormatKeyName(dwCommand, 1));
				D2LangUnicodestrcat(wszText, wszKey);
			}
			if (UICmdTblFindKey(dwCommand, 0) != 65535)
			{
				for (k = 0; k < 15; k++)
					((DWORD *)wszKey)[k] = 0;
				D2LangUnicodesprintf(30, wszKey, (const WORD *)D2LangStrGetStringByIndex(4178), UICmdTblFormatKeyName(dwCommand, 0));
				D2LangUnicodestrcat(wszText, wszKey);
			}
		}
		D2WinFontSetHoverText(wszText, nX - 3, nY - 26, 0, 1);
	}
}

BOOL __fastcall UIRestartTestFlagNoTrade(BOOL fArg)
{
	if (fArg && !UIGetState(23))
		return TRUE;
	return FALSE;
}

BOOL __fastcall UIRestartTestMiniUpFlag(void)
{
	return sgdw10140188 != 0;
}
void __stdcall UIRestartMiniOnLButtonUp(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nCount;
	int nX;
	int nY;
	int nShift;
	int i;

	ptPlayer = UnitGetPlayer();
	if (!sgdwMiniButtonDown)
		return;
	sgdwMiniButtonDown = 0;
	if (!ptPlayer || !ptPlayer->ptInventory || INVENTORYGetCursorItem(ptPlayer->ptInventory))
		return;
	if (CursorGetState() != 7)
		CursorSetHeldItem(NULL);
	nCount = 8;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	if (!sgdwMiniPanelCovered)
	{
		nShift = 0;
		ptPlayer = UnitGetPlayer();
		nX = (int)(WORD)ptMsg->dwLParam;
		nY = (int)(ptMsg->dwLParam >> 16);
		for (i = 0; i < nCount; i++)
			sgtMiniButtons.adwHeld[i] = 0;
		if (UIPanelTestBeltHasUpperRows() && UIPanelGetBeltRowCount() > 1)
			nShift = -118;
		if (sgdwMiniPanelShiftLeft)
			nShift -= 118;
		if (sgdwMiniPanelShiftRight)
			nShift += 119;
		if (nX > nShift + gnScreenWidth / 2 - 84 && nX < nShift + gnScreenWidth / 2 + 89 && nY > gnScreenHeight - 69 && nY < gnScreenHeight - 47)
		{
			for (i = 0; i < nCount; i++)
			{
				if (nX <= sgtMiniButtons.anX[i] || nX >= sgtMiniButtons.anX[i] + 20)
					continue;
				if (sgtMiniButtons.adwKinds[i] == 7)
					UIRestartPressMiniButton(sgtMiniButtons.adwKinds[i], i);
				else if (ptPlayer->eType == 0 && ptPlayer->dwMode != 17)
					UIRestartPressMiniButton(sgtMiniButtons.adwKinds[i], i);
			}
			GameButtonsRelease();
			GameButtonsClear();
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		ptMsg->dwHandled = 0;
	}
	sgdw10140188 = 0;
}

static void __fastcall UIRestartPressMiniButton(DWORD dwKind, int nIndex)
{
	switch (dwKind)
	{
	case 0:
		if (UIGetState(2))
			UIChangeState(2, 1, 0);
		else
			UIChangeState(2, 2, 0);
		break;
	case 1:
		if (UIGetState(1))
			UIChangeState(1, 1, 0);
		else
			UIChangeState(1, 2, 0);
		break;
	case 2:
		if (UIGetState(4))
			UIChangeState(4, 1, 0);
		else
			UIChangeState(4, 2, 0);
		break;
	case 3:
		if (!GameGetGameType())
			break;
		if (UIGetState(22))
			UIChangeState(22, 1, 0);
		else
			UIChangeState(22, 2, 0);
		break;
	case 4:
		if (UIGetState(10))
			UIChangeState(10, 1, 0);
		else
			UIChangeState(10, 2, 0);
		break;
	case 5:
		if (UIGetState(31))
			UIChangeState(31, 1, 0);
		if (UIGetState(24))
			UIChangeState(24, 1, 0);
		else
			UIChangeState(24, 2, 0);
		break;
	case 6:
		OutputDebugStringA("Panel quest log toggle\n");
		UIQuestLogTogglePanel(0);
		break;
	case 7:
		UICloseOpenPanels(0, 0);
		UIClearOpenDelay();
		UIRestartOpenMenu(1, 0);
		UIEnableOpenDelay();
		UISetOpenDelay();
		break;
	}
}

void __stdcall UIRestartMiniOnLButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nCount;
	int nX;
	int nY;
	int nShift;
	int i;

	nCount = 8;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer || !ptPlayer->ptInventory || INVENTORYGetCursorItem(ptPlayer->ptInventory) || sgdwMiniPanelCovered)
		return;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nShift = 0;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (UIPanelTestBeltHasUpperRows() && UIPanelGetBeltRowCount() > 1)
		nShift = -118;
	if (sgdwMiniPanelShiftLeft)
		nShift -= 118;
	if (sgdwMiniPanelShiftRight)
		nShift += 119;
	if (nX <= nShift + gnScreenWidth / 2 - 84 || nX >= nShift + gnScreenWidth / 2 + 89 || nY <= gnScreenHeight - 69 || nY >= gnScreenHeight - 47)
		return;
	for (i = 0; i < nCount; i++)
	{
		if (nX > sgtMiniButtons.anX[i] && nX < sgtMiniButtons.anX[i] + 20)
		{
			if (sgtMiniButtons.adwKinds[i] == 7)
				sgtMiniButtons.adwHeld[i] = 1;
			else if (ptPlayer->eType == 0 && ptPlayer->dwMode != 17)
			{
				if (!UIGetState(9))
					sgtMiniButtons.adwHeld[i] = 1;
				else if (!GameGetGameType())
				{
					if (i >= 4)
						sgtMiniButtons.adwHeld[i] = 1;
				}
				else if (i >= 5)
					sgtMiniButtons.adwHeld[i] = 1;
			}
			SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
			sgdwMiniButtonDown = 1;
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
}

void __fastcall UIRestartInitMiniPanel(void)
{
	int nCount;
	int i;

	if (GameGetGameType())
	{
		sghMiniPanel = UILoadCel("Panel\\minipanel");
		sgdwMiniPanelSingle = 0;
	}
	else
	{
		sghMiniPanel = UILoadCel("Panel\\minipanel_s");
		sgdwMiniPanelSingle = 1;
	}
	sghMiniPanelBtn = UILoadCel("Panel\\minipanelbtn");
	nCount = 8;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	for (i = 0; i < nCount; i++)
		sgtMiniButtons.adwHeld[i] = 0;
}

void __fastcall UIRestartShutdownMiniPanel(void)
{
	BOOL bClosed = FALSE;

	if (!sgatRestartUiRecs[21].dwWasOpen)
		bClosed = TRUE;
	SRegSaveValue("Diablo II", "Mini Panel", 1, bClosed);
	if (sghMiniPanel)
	{
		ArchiveFreeCel(sghMiniPanel);
		sghMiniPanel = NULL;
	}
	if (sghMiniPanelBtn)
	{
		ArchiveFreeCel(sghMiniPanelBtn);
		sghMiniPanelBtn = NULL;
	}
}

BOOL __fastcall UIRestartTestPointOnMiniPanel(int nX, int nY)
{
	if (nX > gnScreenWidth / 2 - 74 && nX < gnScreenWidth / 2 + 71 && nY < gnScreenHeight - 50 && nY > gnScreenHeight - 69)
		return TRUE;
	return FALSE;
}

void __fastcall UIRestartLoadResolution(void)
{
	int nValue;
	DWORD dwMode;

	SRegLoadValue("Diablo II", "Resolution", 0, &nValue);
	dwMode = 0;
	switch (nValue)
	{
	case 1:
		dwMode = 2;
		break;
	}
	ClientSetResolution(dwMode);
}

BOOL __fastcall UIRestartTestCursorOnMiniButtons(void)
{
	int nX;
	int nY;
	int nLeft;
	int nBottom;
	int nCount;

	nX = CursorGetX();
	nY = CursorGetY();
	if (!UIGetState(20) || !UIGetState(21))
		return FALSE;
	if (sgdwMiniPanelSingle)
		nLeft = gnScreenWidth / 2 + 56;
	else
		nLeft = gnScreenWidth / 2 + 35;
	nBottom = gnScreenHeight - 50;
	nCount = 8;
	if (sgdwMiniPanelSingle)
		nCount = 7;
	if (nX > nLeft && nX < nLeft + nCount * 20 && nY > nBottom - 26 && nY < nBottom)
		return TRUE;
	return FALSE;
}
