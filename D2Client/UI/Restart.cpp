#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\Restart.cpp"
#include "D2Client.h"
#include "D2Macros.h"

#define MAX_CHOICE			3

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
};
static struct
{
	int an101400a0[8];
	int an101400c0[8];
	DWORD adw101400e0[8];
	DWORD adw10140100[8];
	DWORD adw10140120[8];
	int nMenuSel10140140;
	RESTARTMENUINFO *ptMenuInfo;
	RESTARTMENUITEM *ptMenuItem;
	int n1014014c;
	DWORD dwMenuButtonDown;
	DWORD dwSliderHeld;
	HCELFILE h10140158;
	HCELFILE h1014015c;
	HCELFILE h10140160;
	int nPentagramLeftX;
	int nPentagramRightX;
	int n1014016c;
	int nMenuCursorY;
	HCELFILE h10140174;
	HCELFILE h10140178;
	DWORD dw1014017c;
	DWORD dwMiniPanelShiftRight;
	DWORD dwMiniPanelCovered;
	DWORD dw10140188;
} sgtRestartBlock;
typedef int T_sganMiniButtonX[8];
#define sganMiniButtonX (*(T_sganMiniButtonX *)((BYTE *)&sgtRestartBlock + 0))
typedef int T_sganMiniButtonY[8];
#define sganMiniButtonY (*(T_sganMiniButtonY *)((BYTE *)&sgtRestartBlock + 32))
typedef DWORD T_sgadwMiniButtonKinds[8];
#define sgadwMiniButtonKinds (*(T_sgadwMiniButtonKinds *)((BYTE *)&sgtRestartBlock + 64))
typedef DWORD T_sgadwMiniButtonsHeld[8];
#define sgadwMiniButtonsHeld (*(T_sgadwMiniButtonsHeld *)((BYTE *)&sgtRestartBlock + 96))
typedef DWORD T_sgadwMiniButtonFrames[8];
#define sgadwMiniButtonFrames (*(T_sgadwMiniButtonFrames *)((BYTE *)&sgtRestartBlock + 128))
typedef int T_sgnMenuSel10140140;
#define sgnMenuSel10140140 (*(T_sgnMenuSel10140140 *)((BYTE *)&sgtRestartBlock + 160))
typedef RESTARTMENUINFO *T_sgptMenuInfo;
#define sgptMenuInfo (*(T_sgptMenuInfo *)((BYTE *)&sgtRestartBlock + 164))
typedef RESTARTMENUITEM *T_sgptMenuItem;
#define sgptMenuItem (*(T_sgptMenuItem *)((BYTE *)&sgtRestartBlock + 168))
typedef int T_sgnPentagramFrame;
#define sgnPentagramFrame (*(T_sgnPentagramFrame *)((BYTE *)&sgtRestartBlock + 172))
typedef DWORD T_sgdwMenuButtonDown;
#define sgdwMenuButtonDown (*(T_sgdwMenuButtonDown *)((BYTE *)&sgtRestartBlock + 176))
typedef DWORD T_sgdwSliderHeld;
#define sgdwSliderHeld (*(T_sgdwSliderHeld *)((BYTE *)&sgtRestartBlock + 180))
typedef HCELFILE T_sghOptBar;
#define sghOptBar (*(T_sghOptBar *)((BYTE *)&sgtRestartBlock + 184))
typedef HCELFILE T_sghOptBarC;
#define sghOptBarC (*(T_sghOptBarC *)((BYTE *)&sgtRestartBlock + 188))
typedef HCELFILE T_sghOptSkull;
#define sghOptSkull (*(T_sghOptSkull *)((BYTE *)&sgtRestartBlock + 192))
typedef int T_sgnPentagramLeftX;
#define sgnPentagramLeftX (*(T_sgnPentagramLeftX *)((BYTE *)&sgtRestartBlock + 196))
typedef int T_sgnPentagramRightX;
#define sgnPentagramRightX (*(T_sgnPentagramRightX *)((BYTE *)&sgtRestartBlock + 200))
typedef int T_sgnMenuCursorX;
#define sgnMenuCursorX (*(T_sgnMenuCursorX *)((BYTE *)&sgtRestartBlock + 204))
typedef int T_sgnMenuCursorY;
#define sgnMenuCursorY (*(T_sgnMenuCursorY *)((BYTE *)&sgtRestartBlock + 208))
typedef HCELFILE T_sghMiniPanel;
#define sghMiniPanel (*(T_sghMiniPanel *)((BYTE *)&sgtRestartBlock + 212))
typedef HCELFILE T_sghMiniPanelBtn;
#define sghMiniPanelBtn (*(T_sghMiniPanelBtn *)((BYTE *)&sgtRestartBlock + 216))
typedef DWORD T_sgdwMiniPanelShiftLeft;
#define sgdwMiniPanelShiftLeft (*(T_sgdwMiniPanelShiftLeft *)((BYTE *)&sgtRestartBlock + 220))
typedef DWORD T_sgdwMiniPanelShiftRight;
#define sgdwMiniPanelShiftRight (*(T_sgdwMiniPanelShiftRight *)((BYTE *)&sgtRestartBlock + 224))
typedef DWORD T_sgdwMiniPanelCovered;
#define sgdwMiniPanelCovered (*(T_sgdwMiniPanelCovered *)((BYTE *)&sgtRestartBlock + 228))
typedef DWORD T_sgdw10140188;
#define sgdw10140188 (*(T_sgdw10140188 *)((BYTE *)&sgtRestartBlock + 232))
static DWORD sgdwMiniPanelSingle = 0;
static DWORD sgdwMiniButtonDown = 0;

static void __fastcall UIRestartSelectOrDragAt(int nX, int nY);
static void __fastcall UIRestartDrawSlider(RESTARTMENUITEM *ptItem, int nItemY, DWORD dwMode, BOOL fCompact);
static void __fastcall UIRestartChooseSelected(_PARAMS *ptMsg);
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
	RESTARTMENUITEM atMenuItem10103ca0[6];
	RESTARTMENUINFO atMenuInfo10105620[1];
	RESTARTMENUITEM atMenuItem10105638[6];
} sgtRestartMenus =
{
	{
		{ 3, 50, 39, 51, 0, 0 },
	},
	{
		{
			0,
			"Options",
			NULL,
			UIRestartOnOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			0,
			"Exit",
			NULL,
			(PFNRESTARTITEM)UIRestartOnExit,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			0,
			"ReturnToGame",
			NULL,
			UIRestartOnReturnToGame,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
	},
	{
		{ 5, 50, 39, 51, 0, 0 },
	},
	{
		{
			0,
			"SoundOptions",
			UIRestartCanSoundOptions,
			UIRestartOnSoundOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			0,
			"VideoOptions",
			NULL,
			UIRestartOnVideoOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			0,
			"AutoMapOptions",
			NULL,
			UIRestartOnAutoMapOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			0,
			"CfgOptions",
			NULL,
			UIRestartOnCfgOptions,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			0,
			"Previous",
			NULL,
			UIRestartOnPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
	},
	{
		{ 8, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			"SoundOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			2,
			"Sound",
			UIRestartCanSound,
			UIRestartOnSound,
			UIRestartSetSoundStep,
			NULL,
			21,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			2,
			"Music",
			UIRestartCanMusic,
			UIRestartOnMusic,
			UIRestartSetMusicStep,
			NULL,
			21,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"3DSound",
			UIRestartCan3DSound,
			UIRestartOn3DSound,
			UIRestartSet3DSound,
			UIRestartSet3DSound,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"EAX",
			UIRestartCanEAX,
			UIRestartOnEAX,
			UIRestartSetEAX,
			UIRestartSetEAX,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			2,
			"3DBias",
			UIRestartCan3DBias,
			UIRestartOnPositionalBias,
			UIRestartSetPositionalBiasStep,
			NULL,
			21,
			0,
			1,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"NPCSpeech",
			UIRestartCanNPCSpeech,
			UIRestartOnNPCSpeech,
			UIRestartLoadNPCSpeech,
			NULL,
			3,
			2,
			0,
			{ "AudioOnly", "TextOnly", "AudioText" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			0,
			"SPrevious",
			NULL,
			UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
	},
	{
		{ 6, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			"VideoOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"LightQuality",
			NULL,
			UIRestartOnLightQuality,
			UIRestartLoadLightQuality,
			NULL,
			3,
			2,
			0,
			{ "Low", "Medium", "High" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"BlendShadow",
			NULL,
			UIRestartOnBlendShadow,
			UIRestartLoadBlendShadow,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"Perspective",
			UIRestartCanPerspective,
			UIRestartOnPerspective,
			UIRestartLoadPerspective,
			NULL,
			2,
			1,
			0,
			{ "SmallOff", "SmallOn", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			2,
			"Gamma",
			UIRestartCanGamma,
			UIRestartOnGamma,
			UIRestartLoadGamma,
			NULL,
			21,
			0,
			1,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			0,
			"SPrevious",
			NULL,
			UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
	},
	{
		{ 6, 45, 34, 49, 36, 0 },
	},
	{
		{
			-1,
			"AutoMapOptions",
			NULL,
			NULL,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"AutoMapFade",
			NULL,
			UIRestartOnAutoMapFade,
			UIRestartSetAutoMapFade,
			UIRestartSetAutoMapFade,
			3,
			0,
			0,
			{ "SmallNo", "Center", "Everything" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"AutoMapCenter",
			NULL,
			UIRestartOnAutoMapCenter,
			UIRestartSetAutoMapCenter,
			UIRestartSetAutoMapCenter,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"AutoMapParty",
			NULL,
			UIRestartOnAutoMapParty,
			UIRestartSetAutoMapParty,
			UIRestartSetAutoMapParty,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			1,
			"AutoMapPartyNames",
			UIRestartCanAutoMapPartyNames,
			UIRestartOnAutoMapPartyNames,
			UIRestartSetAutoMapPartyNames,
			UIRestartSetAutoMapPartyNames,
			2,
			1,
			0,
			{ "SmallNo", "SmallYes", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
		{
			0,
			"SPrevious",
			NULL,
			UIRestartOnSPrevious,
			NULL,
			NULL,
			0,
			0,
			0,
			{ "", "", "" },
			NULL,
			{ NULL, NULL, NULL },
		},
	},
};

static void __fastcall UIRestartOnOptions(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIRestartOpenMenu(0, 1);
}

static void __fastcall UIRestartOnExit(DWORD dwMenuItem, HWND *phWnd)
{
	int i;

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
	int i;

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

static BOOL __cdecl UIRestartCanPerspective(void)
{
	return D2GfxGetPerspectiveAllowed();
}

static void __fastcall UIRestartOnPerspective(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SRegSaveValue("Diablo II", "Perspective", 0, ptItem->nValue);
	D2GfxSetPerspective(ptItem->nValue);
}

static void __fastcall UIRestartLoadPerspective(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	SRegLoadValue("Diablo II", "Perspective", 0, &ptItem->nValue);
	if (D2GfxGetPerspectiveAllowed())
	{
		SRegSaveValue("Diablo II", "Perspective", 0, ptItem->nValue);
		D2GfxSetPerspective(ptItem->nValue);
	}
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

static void __fastcall UIRestartOnAutoMapFade(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
	UIAutomapSetFades(ptItem->nValue);
}

static void __fastcall UIRestartSetAutoMapFade(RESTARTMENUITEM *ptItem, DWORD dwArg)
{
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
	RESTARTMENUITEM *ptItem;
	int nHeight;
	int nHalf;
	int nTop;
	int nX;
	int nY;
	int nIndex;

	nHeight = sgptMenuInfo->nItemHeight;
	nHalf = sgptMenuInfo->nNumItems * nHeight / 2;
	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (int)(WORD)ptMsg->dwLParam;
	nTop = 200 - nHalf;
	if (nY > nTop && nY < nHalf + 200)
	{
		nIndex = (nY - nTop) / nHeight;
		if (sgptMenuItem[nIndex].nType != -1 && sgptMenuItem[nIndex].nType != 3 && (!sgptMenuItem[nIndex].pfnEnabled || sgptMenuItem[nIndex].pfnEnabled()) && nIndex != -1)
			sgnMenuSel10140140 = nIndex;
	}
	UIRestartSelectOrDragAt(nX, nY);
	sgdwMenuButtonDown = 1;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void __fastcall UIRestartSelectOrDragAt(int nX, int nY)
{
	RESTARTMENUITEM *ptItem;
	int nHalf;
	int nTop;
	int nIndex;
	int nOld;
	int nLeft;
	int nSlider;
	int nStart;
	int nHeight;

	if (!sgdwSliderHeld)
	{
		nHeight = sgptMenuInfo->nItemHeight;
		nHalf = sgptMenuInfo->nNumItems * nHeight / 2;
		nTop = 200 - nHalf;
		nIndex = -1;
		if (nY > nTop && nY < nHalf + 200)
		{
			nIndex = (nY - nTop) / nHeight;
			if (sgptMenuItem[nIndex].nType == -1 || sgptMenuItem[nIndex].nType == 3 || (sgptMenuItem[nIndex].pfnEnabled && !sgptMenuItem[nIndex].pfnEnabled()))
				nIndex = -1;
		}
		if (nIndex != sgnMenuSel10140140)
			return;
	}
	nOld = sgptMenuItem[sgnMenuSel10140140].nValue;
	if (!sgptMenuItem[sgnMenuSel10140140].pfnEnabled || sgptMenuItem[sgnMenuSel10140140].pfnEnabled())
	{
		ptItem = &sgptMenuItem[sgnMenuSel10140140];
		switch (sgptMenuItem[sgnMenuSel10140140].nType)
		{
		case 2:
		case 5:
			nLeft = 261;
			nSlider = 260;
			if (sgptMenuItem[sgnMenuSel10140140].nType == 5)
			{
				nLeft = 176;
				nSlider = 175;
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
	RESTARTMENUITEM *ptItem;
	int nY;
	int nHeight;
	int nHalf;
	int nTop;
	int nIndex;

	nY = (int)(ptMsg->dwLParam >> 16);
	if (sgdwMenuButtonDown)
	{
		nHeight = sgptMenuInfo->nItemHeight;
		nHalf = sgptMenuInfo->nNumItems * nHeight / 2;
		nIndex = -1;
		nTop = 200 - nHalf;
		if (nY > nTop && nY < nHalf + 200)
		{
			nIndex = (nY - nTop) / nHeight;
			if (sgptMenuItem[nIndex].nType == -1 || sgptMenuItem[nIndex].nType == 3 || (sgptMenuItem[nIndex].pfnEnabled && !sgptMenuItem[nIndex].pfnEnabled()))
				nIndex = -1;
		}
		if (nIndex == sgnMenuSel10140140)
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
	case 4:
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
		if (sgptMenuItem[sgnMenuSel10140140].nType == -1 || sgptMenuItem[sgnMenuSel10140140].nType == 3)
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
		if (sgptMenuItem[sgnMenuSel10140140].nType == -1 || sgptMenuItem[sgnMenuSel10140140].nType == 3)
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
		case 5:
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
		case 5:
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

#line 1078
	D2ASSERT(ptMenuInfo);
#line 1079
	D2ASSERT(ptMenuItem);
	char szPath[MAX_PATH] = "";
	char szLanguage[4] = "";
	StrGetLanguageName(szLanguage, 0);
	for (ii = 0; ii < ptMenuInfo->nNumItems; ii++)
	{
		if (ptMenuItem[ii].nType != 3 && ptMenuItem[ii].nType != 4 && ptMenuItem[ii].nType != 5)
		{
#line 1096
			D2ASSERT(ptMenuItem[ii].pcButtonFile[0] != 0);
			sprintf(szPath, "%s\\UI\\%s\\%s", "DATA\\LOCAL", szLanguage, ptMenuItem[ii].pcButtonFile);
			ptMenuItem[ii].hButtonCelFile = ArchiveLoadCel(szPath, 0);
			if (ptMenuItem[ii].nType == 1)
			{
#line 1103
				D2ASSERT(ptMenuItem[ii].dwCount > 0 && ptMenuItem[ii].dwCount <= MAX_CHOICE);
				for (jj = 0; jj < ptMenuItem[ii].dwCount; jj++)
				{
#line 1106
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
	sgnPentagramRightX = 569;
	sgnPentagramLeftX = 71 - nWidth;
}

void __fastcall UIRestartUnloadMenu(RESTARTMENUINFO *ptMenuInfo, RESTARTMENUITEM *ptMenuItem)
{
	int ii;
	DWORD jj;

#line 1181
	D2ASSERT(ptMenuInfo);
#line 1182
	D2ASSERT(ptMenuItem);
	for (ii = 0; ii < ptMenuInfo->nNumItems; ii++)
	{
		if (ptMenuItem[ii].nType != 3 && ptMenuItem[ii].nType != 4 && ptMenuItem[ii].nType != 5)
		{
			ArchiveFreeCel(ptMenuItem[ii].hButtonCelFile);
			ptMenuItem[ii].hButtonCelFile = NULL;
			if (ptMenuItem[ii].nType == 1)
			{
#line 1198
				D2ASSERT(ptMenuItem[ii].dwCount > 0 && ptMenuItem[ii].dwCount <= MAX_CHOICE);
				for (jj = 0; jj < ptMenuItem[ii].dwCount; jj++)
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
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10103c88, sgtRestartMenus.atMenuItem10103ca0);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10101a70, sgtRestartMenus.atMenuItem10101a88);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo10100518, sgtRestartMenus.atMenuItem10100530);
	UIRestartUnloadMenu(sgtRestartMenus.atMenuInfo100ff840, sgtRestartMenus.atMenuItem100ff858);
	ArchiveFreeCel(sghOptBar);
	ArchiveFreeCel(sghOptBarC);
	ArchiveFreeCel(sghOptSkull);
}

void __fastcall UIRestartOpenMenu(BOOL fClose, DWORD dwMenu)
{
	int i;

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
		sgptMenuInfo = sgtRestartMenus.atMenuInfo10103c88;
		sgptMenuItem = sgtRestartMenus.atMenuItem10103ca0;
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
	int i;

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

void __fastcall UIRestartDrawMenu(void)
{
	D2CELCONTEXT tCelContext;
	RESTARTMENUITEM *ptItem;
	int nCursorX;
	int nCursorY;
	int nTop;
	int nHalf;
	int nTop2;
	int nIndex;
	DWORD dwMode;
	BOOL fEnabled;
	int nItemY;
	int nY;
	int nX;
	int nSelY;
	int i, k;

#line 1383
	D2ASSERT(sgptMenuInfo);
#line 1384
	D2ASSERT(sgptMenuItem);
	nCursorX = (int)CursorGetX();
	nCursorY = (int)CursorGetY();
	nTop = 200 - sgptMenuInfo->nItemHeight * sgptMenuInfo->nNumItems / 2;
	if (sgnMenuCursorY != nCursorY || sgnMenuCursorX != nCursorX)
	{
		sgnMenuCursorY = nCursorY;
		sgnMenuCursorX = nCursorX;
		if (sgdwMenuButtonDown)
			UIRestartSelectOrDragAt(nCursorX, nCursorY);
		else
		{
			nHalf = sgptMenuInfo->nItemHeight * sgptMenuInfo->nNumItems / 2;
			nTop2 = 200 - nHalf;
			if (nCursorY > nTop2 && nCursorY < nHalf + 200)
			{
				nIndex = (nCursorY - nTop2) / sgptMenuInfo->nItemHeight;
				if (sgptMenuItem[nIndex].nType != -1 && sgptMenuItem[nIndex].nType != 3 && (!sgptMenuItem[nIndex].pfnEnabled || sgptMenuItem[nIndex].pfnEnabled()) && nIndex != -1)
					sgnMenuSel10140140 = nIndex;
			}
		}
	}
	for (i = 0; i < sgptMenuInfo->nNumItems; i++)
	{
		ptItem = &sgptMenuItem[i];
		fEnabled = !ptItem->pfnEnabled || ptItem->pfnEnabled();
		dwMode = fEnabled ? 5 : 1;
		ptItem = &sgptMenuItem[i];
		if (ptItem->pfnRefresh)
			ptItem->pfnRefresh(ptItem, 0);
		nItemY = sgptMenuInfo->nItemHeight * i + nTop;
		nY = sgptMenuInfo->nButtonY + nItemY;
		switch (sgptMenuItem[i].nType + 1)
		{
		case 0:
		case 1:
			D2WinFontDrawCelFile(sgptMenuItem[i].hButtonCelFile, 320, nY, 1, dwMode, -1);
			break;
		case 4:
		case 5:
		case 6:
		{
			DWORD dwOldFont = D2WinFontSet(sgptMenuItem[i].dwCount > 0 ? 2 : 3);
			Unicode wszText[30];

			D2LangUnicodetoUnicode(wszText, sgptMenuItem[i].pcButtonFile, 30);
			nX = 90;
			if (sgptMenuItem[i].nType != 5)
				nX = 320 - D2WinFontGetTextWidth(wszText) / 2;
			D2WinFontDrawTextWithMode(wszText, nX, nY, 0, 1, dwMode);
			D2WinFontSet(dwOldFont);
			if (sgptMenuItem[i].nType == 5)
				UIRestartDrawSlider(&sgptMenuItem[i], nItemY, dwMode, TRUE);
			break;
		}
		case 2:
			D2WinFontDrawCelFile(sgptMenuItem[i].hButtonCelFile, 90, nY, 0, dwMode, -1);
			D2WinFontDrawCelFile(sgptMenuItem[i].ahChoiceCelFiles[sgptMenuItem[i].nValue], 550, nY, 2, dwMode, -1);
			break;
		case 3:
			D2WinFontDrawCelFile(sgptMenuItem[i].hButtonCelFile, 90, nY, 0, dwMode, -1);
			UIRestartDrawSlider(&sgptMenuItem[i], nItemY, dwMode, FALSE);
			break;
		}
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = UIGetPentagramFile();
	if (sgnPentagramFrame)
		tCelContext.dwFrame = 8 - sgnPentagramFrame;
	else
		tCelContext.dwFrame = 0;
	nSelY = sgptMenuInfo->nItemHeight * sgnMenuSel10140140 + sgptMenuInfo->nPentagramY + nTop;
	D2GfxScaleDrawCel(&tCelContext, sgnPentagramLeftX, nSelY, -1, 5, 0);
	tCelContext.dwFrame = sgnPentagramFrame;
	D2GfxScaleDrawCel(&tCelContext, sgnPentagramRightX, nSelY, -1, 5, 0);
	if (UITestAnimTickDue())
		sgnPentagramFrame = (sgnPentagramFrame + 1) % 8;
}

static void __fastcall UIRestartDrawSlider(RESTARTMENUITEM *ptItem, int nItemY, DWORD dwMode, BOOL fCompact)
{
	D2CELCONTEXT tKnob;
	HCELFILE hBar;
	int nY;
	int nBase;
	int nLeft;
	int nKnob;
	int nKnobY;
	int nFill;
	int nBarX;
	DWORD dwAlign;

	nY = sgptMenuInfo->nSliderY + nItemY;
	nBase = fCompact ? 175 : 260;
	nKnob = nBase - (int)(__int64)(-265.0f / (RESTARTX87)(__int64)(DWORD)(ptItem->dwCount - 1) * (DWORD)ptItem->nValue);
	nKnobY = nY - (ptItem->field_120 == 0) - 1;
	nFill = nKnob - nBase + 12;
	nLeft = fCompact ? 176 : 261;
	GfxDrawRect(nLeft, nY - 30, nFill, 30, 0, ptItem->field_120 ? 1 : 2);
	GfxDrawRect(nLeft + nFill, nY - 30, 289 - nFill, 30, 0, ptItem->field_120 != 0);
	nBarX = 550;
	dwAlign = 2;
	if (fCompact)
	{
		nBarX = 320;
		dwAlign = 1;
	}
	hBar = ptItem->field_120 ? sghOptBarC : sghOptBar;
	D2WinFontDrawCelFile(hBar, nBarX, nY, dwAlign, dwMode, -1);
	memset(&tKnob, 0, sizeof(tKnob));
	tKnob.hCelFile = sghOptSkull;
	D2GfxScaleDrawCel(&tKnob, nKnob, nKnobY, -1, dwMode, 0);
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
	if (UIGetState(23) || UIGetState(25) || UIGetState(26) || UIGetState(12) || UIGetState(28) || UIGetState(29) || UIGetState(24) || UIGetState(3) || UIGetState(16) || UIGetState(22) || UIGetState(2) || UIGetState(15) || UIGetState(20) || UIGetState(27))
	{
		fPanels = TRUE;
		sgdwMiniPanelShiftRight = TRUE;
	}
	else
		sgdwMiniPanelShiftRight = FALSE;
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
		D2GfxScaleDrawCel(&tCelContext, sgdwMiniPanelSingle ? 374 : 353, 433, -1, 5, 0);
		UIRestartSetMiniButtons(3);
		nCount = 8;
		if (sgdwMiniPanelSingle)
			nCount = 7;
		for (i = 0; i < nCount; i++)
		{
			if (sgadwMiniButtonsHeld[i] == 1)
				UIRestartDrawMiniButton(sgadwMiniButtonFrames[i] + 1, sganMiniButtonX[i], sganMiniButtonY[i], 1);
			else
				UIRestartDrawMiniButton(sgadwMiniButtonFrames[i], sganMiniButtonX[i], sganMiniButtonY[i], 1);
		}
		UIRestartDrawMiniHint(3);
		sgdwMiniPanelCovered = 0;
	}
	if (!fPanels && !fSides)
	{
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghMiniPanel;
		D2GfxScaleDrawCel(&tCelContext, sgdwMiniPanelSingle ? 243 : 233, 433, -1, 5, 0);
		UIRestartSetMiniButtons(2);
		nCount = 8;
		if (sgdwMiniPanelSingle)
			nCount = 7;
		for (i = 0; i < nCount; i++)
		{
			if (sgadwMiniButtonsHeld[i] == 1)
				UIRestartDrawMiniButton(sgadwMiniButtonFrames[i] + 1, sganMiniButtonX[i], sganMiniButtonY[i], 1);
			else
				UIRestartDrawMiniButton(sgadwMiniButtonFrames[i], sganMiniButtonX[i], sganMiniButtonY[i], 1);
		}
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
		D2GfxScaleDrawCel(&tCelContext, 115, 433, -1, 5, 0);
		break;
	case 2:
		D2GfxScaleDrawCel(&tCelContext, sgdwMiniPanelSingle ? 243 : 233, 433, -1, 5, 0);
		break;
	case 3:
		D2GfxScaleDrawCel(&tCelContext, sgdwMiniPanelSingle ? 374 : 353, 433, -1, 5, 0);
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
	int nX;
	int i;

	fSingle = sgdwMiniPanelSingle;
	nFrameSkip = 0;
	nCount = 8;
	if (fSingle)
		nCount = 7;
	nSkip = 0;
	if (!dwState)
		return;
	nX = 236;
	if (fSingle)
		nX = 246;
	if (dwState == 1)
		nX = 118;
	else if (dwState == 3)
		nX = fSingle ? 377 : 355;
	sganMiniButtonX[0] = nX;
	sganMiniButtonY[0] = 430;
	sgadwMiniButtonKinds[0] = 0;
	sgadwMiniButtonFrames[0] = 0;
	nX += 21;
	for (i = 1; i < nCount; i++)
	{
		sganMiniButtonX[i] = nX;

		if (fSingle)
		{
			sganMiniButtonY[i] = 430; if (i == 3)
			{
				nFrameSkip += 2;
				nSkip++;
			}
			sgadwMiniButtonKinds[i] = nSkip + i;
			sgadwMiniButtonFrames[i] = nFrameSkip + i * 2;
		}
		else
		{
			sganMiniButtonY[i] = 430; sgadwMiniButtonKinds[i] = i;
			sgadwMiniButtonFrames[i] = i + i;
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
		if (sgadwMiniButtonsHeld[i] == 1)
		{
			memset(&tHeld, 0, sizeof(tHeld));
			tHeld.hCelFile = sghMiniPanelBtn;
			tHeld.dwFrame = sgadwMiniButtonFrames[i] + 1;
			D2GfxScaleDrawCel(&tHeld, sganMiniButtonX[i], sganMiniButtonY[i], -1, 5, 0);
		}
		else
		{
			memset(&tCelContext, 0, sizeof(tCelContext));
			tCelContext.hCelFile = sghMiniPanelBtn;
			tCelContext.dwFrame = sgadwMiniButtonFrames[i];
			D2GfxScaleDrawCel(&tCelContext, sganMiniButtonX[i], sganMiniButtonY[i], -1, 5, 0);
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
		nShift = -108;
	else if (dwState == 3)
		nShift = 109;
	if (nCursorX <= nShift + 236 || nCursorX >= nShift + 409 || nCursorY <= 411 || nCursorY >= 433 || nCount <= 0)
		return;
	for (i = 0; i < nCount; i++)
	{
		if (nCursorX <= sganMiniButtonX[i] || nCursorX >= sganMiniButtonX[i] + 20)
			continue;
		nX = sganMiniButtonX[i];
		nY = sganMiniButtonY[i];
		fKeys = FALSE;
		dwCommand = 45;
		switch (sgadwMiniButtonKinds[i])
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
		if (fKeys && dwCommand != 45)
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
	if (!ptPlayer || !ptPlayer->ptInventory || INVENTORYGetCursorItem_nkc(ptPlayer->ptInventory))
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
			sgadwMiniButtonsHeld[i] = 0;
		if (UIPanelTestBeltHasUpperRows() && UIPanelGetBeltRowCount() > 1)
			nShift = -108;
		if (sgdwMiniPanelShiftLeft)
			nShift -= 108;
		if (sgdwMiniPanelShiftRight)
			nShift += 109;
		if (nX > nShift + 236 && nX < nShift + 409 && nY > 411 && nY < 433)
		{
			for (i = 0; i < nCount; i++)
			{
				if (nX <= sganMiniButtonX[i] || nX >= sganMiniButtonX[i] + 20)
					continue;
				if (sgadwMiniButtonKinds[i] == 7)
					UIRestartPressMiniButton(sgadwMiniButtonKinds[i], i);
				else if (ptPlayer->eType == 0 && ptPlayer->dwMode != 17)
					UIRestartPressMiniButton(sgadwMiniButtonKinds[i], i);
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
	if (!ptPlayer || !ptPlayer->ptInventory || INVENTORYGetCursorItem_nkc(ptPlayer->ptInventory) || sgdwMiniPanelCovered)
		return;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	nX = (int)(WORD)ptMsg->dwLParam;
	nShift = 0;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (UIPanelTestBeltHasUpperRows() && UIPanelGetBeltRowCount() > 1)
		nShift = -108;
	if (sgdwMiniPanelShiftLeft)
		nShift -= 108;
	if (sgdwMiniPanelShiftRight)
		nShift += 109;
	if (nX <= nShift + 236 || nX >= nShift + 409 || nY <= 411 || nY >= 433)
		return;
	for (i = 0; i < nCount; i++)
	{
		if (nX > sganMiniButtonX[i] && nX < sganMiniButtonX[i] + 20)
		{
			if (sgadwMiniButtonKinds[i] == 7)
				sgadwMiniButtonsHeld[i] = 1;
			else if (ptPlayer->eType == 0 && ptPlayer->dwMode != 17)
			{
				if (!UIGetState(9))
					sgadwMiniButtonsHeld[i] = 1;
				else if (!GameGetGameType())
				{
					if (i >= 4)
						sgadwMiniButtonsHeld[i] = 1;
				}
				else if (i >= 5)
					sgadwMiniButtonsHeld[i] = 1;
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
		sgadwMiniButtonsHeld[i] = 0;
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
	if (nX > 236 && nX < 409 && nY < 430 && nY > 404)
		return TRUE;
	return FALSE;
}
