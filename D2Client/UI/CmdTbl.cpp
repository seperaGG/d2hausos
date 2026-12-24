#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Ui\\CmdTbl.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "D2Common.imports.h"
#include "D2Lang.imports.h"
#define VK_OEM_1 186
#define VK_OEM_PLUS 187
#define VK_OEM_COMMA 188
#define VK_OEM_MINUS 189
#define VK_OEM_PERIOD 190
#define VK_OEM_2 191
#define VK_OEM_3 192
#define VK_OEM_4 219
#define VK_OEM_5 220
#define VK_OEM_6 221
#define VK_OEM_7 222

#define CMD_KEYFILE_VERSION		36
#define CMD_DEFAULTS_MAGIC		21335
#define CMD_DEFAULTS_SIZE		906

#pragma pack(push, 1)
struct CMDKEYFILE
{
 	WORD		wVersion;
 	CMDMAPPING	atMappings[NUM_CMD_MAPPINGS];
};

struct CMDDEFAULTSFILE
{
 	WORD		wMagic;
 	WORD		wVersion;
 	WORD		wSize;
 	CMDMAPPING	atMappings[NUM_CMD_MAPPINGS];
};
#pragma pack(pop)

static CMDMAPPING sgatCmdDefaults[NUM_CMD_MAPPINGS] =
{
	{ 0, 'A', 1 },
	{ 0, 'C' },
	{ 1, 'B' },
	{ 1, 'I', 1 },
	{ 2, 'P', 1 },
	{ 2, 65535 },
	{ 3, 'M', 1 },
	{ 3, 65535 },
	{ 4, 'Q', 1 },
	{ 4, 65535 },
	{ 5, VK_RETURN, 1 },
	{ 5, 65535 },
	{ 6, 'H', 1 },
	{ 6, 65535 },
	{ 7, 9, 1 },
	{ 7, 256 },
	{ 8, VK_F9, 1 },
	{ 8, 65535 },
	{ 9, VK_F10, 1 },
	{ 9, 65535 },
	{ 10, VK_F11, 1 },
	{ 10, 65535 },
	{ 11, VK_F12, 1 },
	{ 11, 65535 },
	{ 12, 'T', 1 },
	{ 12, 65535 },
	{ 13, 'S', 1 },
	{ 13, 65535 },
	{ 14, VK_F1, 1 },
	{ 14, 65535 },
	{ 15, VK_F2, 1 },
	{ 15, 65535 },
	{ 16, VK_F3, 1 },
	{ 16, 65535 },
	{ 17, VK_F4, 1 },
	{ 17, 65535 },
	{ 18, VK_F5, 1 },
	{ 18, 65535 },
	{ 19, VK_F6, 1 },
	{ 19, 65535 },
	{ 20, VK_F7, 1 },
	{ 20, 65535 },
	{ 21, VK_F8, 1 },
	{ 21, 65535 },
	{ 22, VK_OEM_3, 1 },
	{ 22, 65535 },
	{ 23, '1', 1 },
	{ 23, 65535 },
	{ 24, '2', 1 },
	{ 24, 65535 },
	{ 25, '3', 1 },
	{ 25, 65535 },
	{ 26, '4', 1 },
	{ 26, 65535 },
	{ 27, VK_NUMPAD0, 1 },
	{ 27, 65535 },
	{ 28, VK_NUMPAD1, 1 },
	{ 28, 65535 },
	{ 29, VK_NUMPAD2, 1 },
	{ 29, 65535 },
	{ 30, VK_NUMPAD3, 1 },
	{ 30, 65535 },
	{ 31, VK_NUMPAD4, 1 },
	{ 31, 65535 },
	{ 32, VK_NUMPAD5, 1 },
	{ 32, 65535 },
	{ 33, VK_NUMPAD6, 1 },
	{ 33, 65535 },
	{ 34, VK_CONTROL, 1 },
	{ 34, 65535 },
	{ 35, 'R', 1 },
	{ 35, 258 },
	{ 36, VK_SHIFT, 1 },
	{ 36, 65535 },
	{ 37, VK_MENU, 1 },
	{ 37, 257 },
	{ 38, VK_SPACE, 1 },
	{ 38, 65535 },
	{ 39, 259, 1 },
	{ 39, 65535 },
	{ 40, 260, 1 },
	{ 40, 65535 },
	{ 41, 'N', 1 },
	{ 41, 65535 },
	{ 42, VK_SNAPSHOT, 1 },
	{ 42, 65535 },
	{ 43, 'Z', 1 },
	{ 43, 65535 },
	{ 44, VK_ESCAPE, 1 },
	{ 44, 65535 },
};
static DWORD sgdwCmdDefaultsUnused900 = 90;
static PFNCMDKEY sgpfnMouse5LiftFn;
static Unicode sgwszCmdKeyName[4];
static PFNCMDKEY sgpfnMouse5DownFn = NULL;
static PFNCMDKEY sgpfnMouseWheelDownFn = NULL;
static PFNCMDKEY sgpfnMouse4LiftFn = NULL;
static CMDMAPPING sgCurrCmdMapping[NUM_CMD_MAPPINGS] = {0};
static PFNCMDKEY sgpfnMouse4DownFn = NULL;
static CMDMAPPING sgatCmdMappingKept[NUM_CMD_MAPPINGS] = {0};
static PFNCMDKEY sgpfnMouse3DownFn = NULL;
static PFNCMDKEY sgpfnMouse3LiftFn = NULL;
static PFNCMDKEY sgpfnMouseWheelUpFn = NULL;
static BYTE sgbCmdDefaultsRead = 0;
static BOOL sgfCmdRegistered = 0;
static BOOL sgfCmdLiftRegistered = 0;

static void __fastcall UICmdTblSetMouseFunctions(void);
static HANDLE __fastcall UICmdTblOpenKeyFile(DWORD dwDesiredAccess, DWORD dwCreationDisposition);
static void __fastcall UICmdTblWriteKeyFile(void);
static void __fastcall UICmdTblLoadDefaultKeys(void);
void __fastcall UICmdTblOnDefaultButton(void);

static void __cdecl UICmdTblOnCharacter(void)
{
	UIChangeState(2, 2, 1);
}

static void __cdecl UICmdTblOnInventory(void)
{
	UIChangeState(1, 2, 1);
}

static void __cdecl UICmdTblOnParty(void)
{
	if (GameGetGameType())
		UIChangeState(22, 2, 1);
}

static void __cdecl UICmdTblOnMessageLog(void)
{
	UIChangeState(24, 2, 0);
}

static void __cdecl UICmdTblOnQuestLog(void)
{
	if (!GameGetLeave() && !UnitTestNoControlUnitOrDead())
		UIQuestLogTogglePanel(1);
}

static void __cdecl UICmdTblOnChat(void)
{
	if (!GameGetLeave() && !UnitTestNoControlUnitOrDead())
		UIChangeState(5, 2, 0);
}

static void __cdecl UICmdTblOnHelp(void)
{
	DWORD dwHelp;

	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	UIChangeState(33, 2, 0);
	if (!SRegLoadValue("Diablo II", "Help Menu", 1, &dwHelp) || !dwHelp)
	{
		dwHelp = 1;
		SRegSaveValue("Diablo II", "Help Menu", 1, 1);
	}
}

static void __cdecl UICmdTblOnAutoMap(void)
{
	UIChangeState(10, 2, 0);
	if (!UIGetState(10))
		UIAutomapResetOffset(0);
}

static void __cdecl UICmdTblOnAutoMapCenter(void)
{
	UIAutomapResetOffset(1);
}

static void __cdecl UICmdTblOnAutoMapFade(void)
{
	UIAutomapSetFades((UIAutomapGetFades() + 1) % 3);
}

static void __cdecl UICmdTblOnAutoMapParty(void)
{
	UIAutomapSetParty(!UIAutomapGetParty());
}

static void __cdecl UICmdTblOnAutoMapNames(void)
{
	UIAutomapSetPartyNames(!UIAutomapGetPartyNames());
}

static void __cdecl UICmdTblOnSkillTree(void)
{
	UIChangeState(4, 2, 1);
}

static void __cdecl UICmdTblOnSkillPick(void)
{
	UIChangeState(3, 2, 0);
	UISpellselSetLeftShown(0);
}

static void __cdecl UICmdTblOnSkillOne(void)
{
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (UIGetState(3))
		UISpellselBindKeyAtPointer(0);
	else
		UISpellselUseKey(0);
}

static void __cdecl UICmdTblOnSkillTwo(void)
{
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (UIGetState(3))
		UISpellselBindKeyAtPointer(1);
	else
		UISpellselUseKey(1);
}

static void __cdecl UICmdTblOnSkillThree(void)
{
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (UIGetState(3))
		UISpellselBindKeyAtPointer(2);
	else
		UISpellselUseKey(2);
}
void __fastcall UICmdTblUnusedSortRow(int nA, int nB) { UnitSndChangeMode((UNIT *)(nA * nB + nA / 3 - nB * 5), nA ^ nB); }

static void __cdecl UICmdTblOnSkillFour(void)
{
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (UIGetState(3))
		UISpellselBindKeyAtPointer(3);
	else
		UISpellselUseKey(3);
}

static void __cdecl UICmdTblOnSkillFive(void)
{
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (UIGetState(3))
		UISpellselBindKeyAtPointer(4);
	else
		UISpellselUseKey(4);
}

static void __cdecl UICmdTblOnSkillSix(void)
{
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (UIGetState(3))
		UISpellselBindKeyAtPointer(5);
	else
		UISpellselUseKey(5);
}

static void __cdecl UICmdTblOnSkillSeven(void)
{
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (UIGetState(3))
		UISpellselBindKeyAtPointer(6);
	else
		UISpellselUseKey(6);
}

static void __cdecl UICmdTblOnSkillEight(void)
{
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (UIGetState(3))
		UISpellselBindKeyAtPointer(7);
	else
		UISpellselUseKey(7);
}

void __cdecl UICmdTblOnBeltShow(void)
{
	UNIT *ptPlayer;
	DWORD hItem;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hItem = INVENTORYGetLocSlot(ptPlayer->ptInventory, 8);
#line 306
	if (hItem && ITEMSGetTypeDebug(hItem) == 19)
		UIChangeState(31, 2, 0);
}

static void __cdecl UICmdTblOnBeltBoxOne(void)
{
	UIPanelOnUseBeltBoxOne();
}

static void __cdecl UICmdTblOnBeltBoxTwo(void)
{
	UIPanelOnUseBeltBoxTwo();
}

static void __cdecl UICmdTblOnBeltBoxThree(void)
{
	UIPanelOnUseBeltBoxThree();
}

static void __cdecl UICmdTblOnBeltBoxFour(void)
{
	UIPanelOnUseBeltBoxFour();
}

static void __cdecl UICmdTblOnSayHelp(void)
{
	MsgSendCommandWord(63, 24);
}

static void __cdecl UICmdTblOnSayFollowMe(void)
{
	MsgSendCommandWord(63, 25);
}

static void __cdecl UICmdTblOnSayThisIsForYou(void)
{
	MsgSendCommandWord(63, 26);
}

static void __cdecl UICmdTblOnSayThanks(void)
{
	MsgSendCommandWord(63, 27);
}

static void __cdecl UICmdTblOnSaySorry(void)
{
	MsgSendCommandWord(63, 28);
}

static void __cdecl UICmdTblOnSayBye(void)
{
	MsgSendCommandWord(63, 29);
}

static void __cdecl UICmdTblOnSayNowYouDie(void)
{
	MsgSendCommandWord(63, 30);
}

static void __cdecl UICmdTblOnRun(void)
{
	UNIT *ptPlayer;

	GameSetRunKeyHeld(TRUE);
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer || GameGetLeave() || UnitTestNoControlUnitOrDead())
		return;
	if (ptPlayer->eType == 0 && ptPlayer->dwMode == 2 && StatsUnitGetValue(ptPlayer, 10))
	{
		UnitSndChangeMode(ptPlayer, 3);
		MsgSendCommand(83);
	}
}

static void __cdecl UICmdTblOnRunLock(void)
{
	GameSetAlwaysRun(!GameGetAlwaysRun());
}

static void __cdecl UICmdTblOnStandStill(void)
{
	GameSetStandStillKeyHeld(TRUE);
}

static void __cdecl UICmdTblOnShowItems(void)
{
	UIChangeState(13, 0, 0);
}

static void __cdecl UICmdTblOnClearScreen(void)
{
	GameCloseAutomapOrPanels();
}

static void __cdecl UICmdTblOnGameMenu(void)
{
	if (UINPCMenuTestDialogUp() || UITextIsScrollUp())
		return;
	if (UIGetState(9))
		UIRestartCloseMenu(1);
	else if (!UICloseOpenPanels(0, 1))
		UIRestartOpenMenu(1, 0);
}

static void __cdecl UICmdTblOnSkillUp(void)
{
	if (!GameGetLeave() && !UnitTestNoControlUnitOrDead())
		UISpellselCycleKey(-1);
}

static void __cdecl UICmdTblOnSkillDown(void)
{
	if (!GameGetLeave() && !UnitTestNoControlUnitOrDead())
		UISpellselCycleKey(1);
}

static void __cdecl UICmdTblOnClearMessages(void)
{
	UITextExpireGlobalMessages();
}

static void __cdecl UICmdTblOnRunLift(void)
{
	UNIT *ptPlayer;

	GameSetRunKeyHeld(FALSE);
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer || GameGetAlwaysRun())
		return;
	if (ptPlayer->eType == 0 && ptPlayer->dwMode == 3)
	{
		UnitSndChangeMode(ptPlayer, 2);
		MsgSendCommand(84);
	}
}

static void __cdecl UICmdTblOnStandStillLift(void)
{
	GameSetStandStillKeyHeld(FALSE);
}

static void __cdecl UICmdTblOnShowItemsLift(void)
{
	UIChangeState(13, 1, 0);
	SelectClear();
}

static void __stdcall UICmdTblOnKeyDown(_PARAMS *ptMsg);
static void __stdcall UICmdTblOnKeyLift(_PARAMS *ptMsg);

static PFNCMDKEY sgKeyDownFunctions[NUM_CMDS] =
{
	UICmdTblOnCharacter,
	UICmdTblOnInventory,
	UICmdTblOnParty,
	UICmdTblOnMessageLog,
	UICmdTblOnQuestLog,
	UICmdTblOnChat,
	UICmdTblOnHelp,
	UICmdTblOnAutoMap,
	UICmdTblOnAutoMapCenter,
	UICmdTblOnAutoMapFade,
	UICmdTblOnAutoMapParty,
	UICmdTblOnAutoMapNames,
	UICmdTblOnSkillTree,
	UICmdTblOnSkillPick,
	UICmdTblOnSkillOne,
	UICmdTblOnSkillTwo,
	UICmdTblOnSkillThree,
	UICmdTblOnSkillFour,
	UICmdTblOnSkillFive,
	UICmdTblOnSkillSix,
	UICmdTblOnSkillSeven,
	UICmdTblOnSkillEight,
	UICmdTblOnBeltShow,
	UICmdTblOnBeltBoxOne,
	UICmdTblOnBeltBoxTwo,
	UICmdTblOnBeltBoxThree,
	UICmdTblOnBeltBoxFour,
	UICmdTblOnSayHelp,
	UICmdTblOnSayFollowMe,
	UICmdTblOnSayThisIsForYou,
	UICmdTblOnSayThanks,
	UICmdTblOnSaySorry,
	UICmdTblOnSayBye,
	UICmdTblOnSayNowYouDie,
	UICmdTblOnRun,
	UICmdTblOnRunLock,
	UICmdTblOnStandStill,
	UICmdTblOnShowItems,
	UICmdTblOnClearScreen,
	UICmdTblOnSkillUp,
	UICmdTblOnSkillDown,
	UICmdTblOnClearMessages,
	NULL,
	PartyToggleIcons,
	UICmdTblOnGameMenu,
};

static PFNCMDKEY sgKeyLiftFunctions[NUM_CMDS] =
{
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	UICmdTblOnRunLift,
	NULL,
	UICmdTblOnStandStillLift,
	UICmdTblOnShowItemsLift,
	NULL,
	NULL,
	NULL,
	NULL,
	(PFNCMDKEY)D2WinScreenshot,
	NULL,
	NULL,
};

static CLIENTMSGHANDLER sgatCmdHandlers[4] =
{
	{ 0, WM_KEYDOWN, UICmdTblOnKeyDown },
	{ 0, WM_SYSKEYDOWN, UICmdTblOnKeyDown },
	{ 0, WM_KEYUP, UICmdTblOnKeyLift },
	{ 0, WM_SYSKEYUP, UICmdTblOnKeyLift },
};

static CLIENTMSGHANDLER sgatCmdLiftHandlers[2] =
{
	{ 0, WM_KEYUP, UICmdTblOnKeyLift },
	{ 0, WM_SYSKEYUP, UICmdTblOnKeyLift },
};

void __fastcall UICmdTblOnMouseThirdDown(void)
{
	if (sgpfnMouse3DownFn)
	{
#line 804
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnMouse3DownFn), "sgpfnMouse3DownFn");
		sgpfnMouse3DownFn();
	}
}

void __fastcall UICmdTblOnMouseThirdLift(void)
{
	if (sgpfnMouse3LiftFn)
	{
#line 816
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnMouse3LiftFn), "sgpfnMouse3LiftFn");
		sgpfnMouse3LiftFn();
	}
}

void __fastcall UICmdTblOnMouseFourthDown(void)
{
	if (sgpfnMouse4DownFn)
	{
#line 827
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnMouse4DownFn), "sgpfnMouse4DownFn");
		sgpfnMouse4DownFn();
	}
}

void __fastcall UICmdTblOnMouseFourthLift(void)
{
	if (sgpfnMouse4LiftFn)
	{
#line 840
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnMouse4LiftFn), "sgpfnMouse4LiftFn");
		sgpfnMouse4LiftFn();
	}
}

void __fastcall UICmdTblOnMouseFifthDown(void)
{
	if (sgpfnMouse5DownFn)
	{
#line 852
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnMouse5DownFn), "sgpfnMouse5DownFn");
		sgpfnMouse5DownFn();
	}
}

void __fastcall UICmdTblOnMouseFifthLift(void)
{
	if (sgpfnMouse5LiftFn)
	{
#line 864
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnMouse5LiftFn), "sgpfnMouse5LiftFn");
		sgpfnMouse5LiftFn();
	}
}

void __fastcall UICmdTblOnMouseWheel(int nNotches)
{
	if (nNotches > 0)
	{
		if (sgpfnMouseWheelUpFn)
		{
#line 878
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnMouseWheelUpFn), "sgpfnMouseWheelUpFn");
			sgpfnMouseWheelUpFn();
		}
	}
	else if (nNotches < 0)
	{
		if (sgpfnMouseWheelDownFn)
		{
#line 886
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnMouseWheelDownFn), "sgpfnMouseWheelDownFn");
			sgpfnMouseWheelDownFn();
		}
	}
}

static void __fastcall UICmdTblLoadPlayerKeys(void)
{
	DWORD hFile;
	BOOL fFound;
	BOOL fLoaded;
	BOOL fBad;
	int i, j;

	fLoaded = FALSE;
	hFile = (DWORD)UICmdTblOpenKeyFile(GENERIC_READ, OPEN_EXISTING);
	if (hFile != (DWORD)-1)
	{
		DWORD dwRead;
		CMDKEYFILE tFile;

		tFile.wVersion = 0;
		for (i = 0; i < (int)(sizeof(tFile.atMappings) / 4); i++)
			((DWORD *)tFile.atMappings)[i] = 0;
		dwRead = 0;
		SafesockReadFile(hFile, &tFile, sizeof(tFile), &dwRead, 0);
		SafesockCloseHandle(hFile);
		if (dwRead == sizeof(tFile) && tFile.wVersion == CMD_KEYFILE_VERSION)
		{
			fBad = FALSE;
			for (i = 0; i < NUM_CMDS; i++)
			{
				fFound = FALSE;
				for (j = 0; j < NUM_CMD_MAPPINGS; j++)
				{
					if (fFound)
						break;
					if (tFile.atMappings[j].eCmd == i)
						fFound = TRUE;
				}
				if (!fFound)
				{
					fBad = TRUE;
					break;
				}
			}
			if (!fBad)
			{
				for (i = 0; i < NUM_CMD_MAPPINGS; i++)
				{
					for (j = 0; j < NUM_CMD_MAPPINGS; j++)
					{
						if (tFile.atMappings[i].wKey != CMD_KEY_NONE && i != j && tFile.atMappings[i].wKey == tFile.atMappings[j].wKey)
						{
							fBad = TRUE;
							break;
						}
					}
					if (fBad)
						break;
				}
			}
			if (!fBad)
			{
				for (i = 0; i < NUM_CMD_MAPPINGS; i++)
					sgCurrCmdMapping[i].wKey = CMD_KEY_NONE;
				memcpy(sgCurrCmdMapping, tFile.atMappings, sizeof(sgCurrCmdMapping));
				UICmdTblSetMouseFunctions();
				fLoaded = TRUE;
			}
		}
	}
	if (!fLoaded)
	{
		UICmdTblOnDefaultButton();
		UICmdTblWriteKeyFile();
	}
}

static void __fastcall UICmdTblAttachHandlers(void)
{
	if (!sgfCmdRegistered)
	{
		sgfCmdRegistered = TRUE;
		WndProcRegister(D2GfxWindowGetHandle(), sgatCmdHandlers, 4);
	}
}

void __fastcall UICmdTblInit(void)
{
	UICmdTblLoadPlayerKeys();
	UICmdTblAttachHandlers();
}

static __inline BOOL UICmdTblTestMouseKey(DWORD dwCommand, WORD wKey)
{
	switch (wKey)
	{
	case 256:
		if (!GameHasMButton())
			return FALSE;
		break;
	case 257:
	case 258:
		if (!GameHasXButton())
			return FALSE;
		break;
	case 259:
	case 260:
		if ((!GameHasMsWheel() && !GameHasWheel()) || sgKeyLiftFunctions[dwCommand])
			return FALSE;
		break;
	}
	return TRUE;
}

static void __fastcall UICmdTblSetMouseFunctions(void)
{
	CMDMAPPING *ptMapping;
	int i;

	sgpfnMouseWheelUpFn = NULL;
	sgpfnMouseWheelDownFn = NULL;
	sgpfnMouse3DownFn = NULL;
	sgpfnMouse3LiftFn = NULL;
	sgpfnMouse4DownFn = NULL;
	sgpfnMouse4LiftFn = NULL;
	sgpfnMouse5DownFn = NULL;
	sgpfnMouse5LiftFn = NULL;
	for (i = 0; i < NUM_CMD_MAPPINGS; i++)
	{
		ptMapping = &sgCurrCmdMapping[i];
		if (ptMapping->wKey <= 223 || ptMapping->eCmd >= NUM_CMDS)
			continue;
		switch (ptMapping->wKey)
		{
		case 256:
			if (UICmdTblTestMouseKey(ptMapping->eCmd, ptMapping->wKey))
			{
				sgpfnMouse3DownFn = sgKeyDownFunctions[ptMapping->eCmd];
				sgpfnMouse3LiftFn = sgKeyLiftFunctions[ptMapping->eCmd];
			}
			else
				ptMapping->wKey = CMD_KEY_NONE;
			break;
		case 257:
			if (UICmdTblTestMouseKey(ptMapping->eCmd, ptMapping->wKey))
			{
				sgpfnMouse4DownFn = sgKeyDownFunctions[ptMapping->eCmd];
				sgpfnMouse4LiftFn = sgKeyLiftFunctions[ptMapping->eCmd];
			}
			else
				ptMapping->wKey = CMD_KEY_NONE;
			break;
		case 258:
			if (UICmdTblTestMouseKey(ptMapping->eCmd, ptMapping->wKey))
			{
				sgpfnMouse5DownFn = sgKeyDownFunctions[ptMapping->eCmd];
				sgpfnMouse5LiftFn = sgKeyLiftFunctions[ptMapping->eCmd];
			}
			else
				ptMapping->wKey = CMD_KEY_NONE;
			break;
		case 259:
			if (UICmdTblTestMouseKey(ptMapping->eCmd, ptMapping->wKey))
			{
				sgpfnMouseWheelUpFn = sgKeyDownFunctions[ptMapping->eCmd];
			}
			else
				ptMapping->wKey = CMD_KEY_NONE;
			break;
		case 260:
			if (UICmdTblTestMouseKey(ptMapping->eCmd, ptMapping->wKey))
			{
				sgpfnMouseWheelDownFn = sgKeyDownFunctions[ptMapping->eCmd];
			}
			else
				ptMapping->wKey = CMD_KEY_NONE;
			break;
		}
	}
}

static HANDLE __fastcall UICmdTblOpenKeyFile(DWORD dwDesiredAccess, DWORD dwCreationDisposition)
{
	char szDirectory[MAX_PATH] = "";
	char szPath[MAX_PATH] = "";
	char szRealmDirectory[MAX_PATH] = "";
	HANDLE hFile;

	SafesockGetSavePath(szDirectory, MAX_PATH);
	if (gszRealm[0])
	{
		SStrPrintf(szRealmDirectory, MAX_PATH, "%s%s\\", szDirectory, gszRealm);
		SafesockCreateDirectories(szRealmDirectory);
		SStrPrintf(szPath, MAX_PATH, "%s%s.key", szRealmDirectory, gszPlrName);
		hFile = SafesockCreateFile(szPath, dwDesiredAccess, 0, 0, dwCreationDisposition, FILE_ATTRIBUTE_NORMAL, 0);
		if (hFile != INVALID_HANDLE_VALUE)
			return hFile;
	}
	SStrPrintf(szPath, MAX_PATH, "%s%s.key", szDirectory, gszPlrName);
	return SafesockCreateFile(szPath, dwDesiredAccess, 0, 0, dwCreationDisposition, FILE_ATTRIBUTE_NORMAL, 0);
}

static void __fastcall UICmdTblWriteKeyFile(void)
{
	CMDKEYFILE tFile;
	DWORD dwWritten;
	DWORD hFile;
	int i;

	hFile = (DWORD)UICmdTblOpenKeyFile(GENERIC_WRITE, CREATE_ALWAYS);
	if (hFile == (DWORD)-1)
		return;
	for (i = 0; i < (int)(sizeof(tFile.atMappings) / 4); i++)
		((DWORD *)tFile.atMappings)[i] = 0;
	dwWritten = 0;
	tFile.wVersion = CMD_KEYFILE_VERSION;
	for (i = 0; i < NUM_CMD_MAPPINGS; i++)
		tFile.atMappings[i].wKey = CMD_KEY_NONE;
	memcpy(tFile.atMappings, sgCurrCmdMapping, sizeof(tFile.atMappings));
	SafesockWriteFile(hFile, &tFile, sizeof(tFile), &dwWritten, 0);
	SafesockCloseHandle(hFile);
}

void __fastcall UICmdTblShutdown(void)
{
	if (sgfCmdRegistered == TRUE)
	{
		sgfCmdRegistered = FALSE;
		WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdHandlers, 4);
	}
}

static void __fastcall UICmdTblLoadDefaultKeys(void)
{
	char szPath[MAX_PATH];
	char szLanguage[4];
	CMDDEFAULTSFILE *ptFile;

	StrGetLanguageName(szLanguage, 0);
	sprintf(szPath, "%s\\CMD\\%s\\default.key", "DATA\\LOCAL", szLanguage);
	ptFile = (CMDDEFAULTSFILE *)ArchiveAllocBufferAndRead(D2WinArchiveGetArchive(),
#line 1210
		szPath, NULL, D2_THIS_FILE, __LINE__);
	if (!ptFile)
		return;
	if (ptFile->wMagic == CMD_DEFAULTS_MAGIC && ptFile->wVersion == CMD_KEYFILE_VERSION && ptFile->wSize == CMD_DEFAULTS_SIZE)
	{
		memcpy(sgatCmdDefaults, ptFile->atMappings, sizeof(sgatCmdDefaults));
#line 1222
		D2FREE2(ptFile);
		return;
	}
#line 1227
	D2FREE2(ptFile);
}

void __fastcall UICmdTblOnDefaultButton(void)
{
	int i;

	if (!sgbCmdDefaultsRead)
	{
		sgbCmdDefaultsRead = 1;
		UICmdTblLoadDefaultKeys();
	}
	for (i = 0; i < NUM_CMD_MAPPINGS; i++)
		sgCurrCmdMapping[i].wKey = CMD_KEY_NONE;
	memcpy(sgCurrCmdMapping, sgatCmdDefaults, sizeof(sgCurrCmdMapping));
	UICmdTblSetMouseFunctions();
}

WORD __fastcall UICmdTblFindKey(DWORD dwCommand, DWORD dwBinding)
{
	int i;

	for (i = 0; i < NUM_CMD_MAPPINGS; i++)
	{
		if (dwCommand == (DWORD)sgCurrCmdMapping[i].eCmd && dwBinding == sgCurrCmdMapping[i].dwBinding)
			return sgCurrCmdMapping[i].wKey;
	}
	return CMD_KEY_NONE;
}

BOOL __fastcall UICmdTblTestKeyBindable(WORD wKey)
{
	switch (wKey)
	{
	case VK_LBUTTON: case VK_RBUTTON: case VK_CANCEL: case VK_MBUTTON: case VK_KANA: case VK_JUNJA:
	case VK_FINAL: case VK_KANJI: case VK_ESCAPE: case VK_CONVERT: case VK_NONCONVERT: case VK_ACCEPT:
	case VK_MODECHANGE: case VK_LEFT: case VK_UP: case VK_RIGHT: case VK_DOWN: case VK_SELECT:
	case VK_EXECUTE: case VK_LWIN: case VK_RWIN: case VK_APPS: case VK_NUMLOCK:
		return FALSE;
	case VK_BACK: case VK_TAB: case VK_CLEAR: case VK_RETURN: case VK_SHIFT: case VK_CONTROL: case VK_MENU:
	case VK_PAUSE: case VK_CAPITAL: case VK_SPACE: case VK_PRIOR: case VK_NEXT: case VK_END: case VK_HOME:
	case VK_PRINT: case VK_SNAPSHOT: case VK_INSERT: case VK_DELETE: case VK_HELP: case VK_NUMPAD0:
	case VK_NUMPAD1: case VK_NUMPAD2: case VK_NUMPAD3: case VK_NUMPAD4: case VK_NUMPAD5: case VK_NUMPAD6:
	case VK_NUMPAD7: case VK_NUMPAD8: case VK_NUMPAD9: case VK_MULTIPLY: case VK_ADD: case VK_SEPARATOR:
	case VK_SUBTRACT: case VK_DECIMAL: case VK_DIVIDE: case VK_F1: case VK_F2: case VK_F3: case VK_F4:
	case VK_F5: case VK_F6: case VK_F7: case VK_F8: case VK_F9: case VK_F10: case VK_F11: case VK_F12:
	case VK_F13: case VK_F14: case VK_F15: case VK_F16: case VK_F17: case VK_F18: case VK_F19: case VK_F20:
	case VK_F21: case VK_F22: case VK_F23: case VK_F24: case VK_SCROLL: case VK_OEM_1: case VK_OEM_PLUS:
	case VK_OEM_COMMA: case VK_OEM_MINUS: case VK_OEM_PERIOD: case VK_OEM_2: case VK_OEM_3: case VK_OEM_4:
	case VK_OEM_5: case VK_OEM_6: case VK_OEM_7: case 256: case 257: case 258: case 259: case 260:
		return TRUE;
	}
	if (isalpha(wKey) || isdigit(wKey))
		return TRUE;
	return FALSE;
}

BOOL __fastcall UICmdTblSetKey(DWORD dwCommand, DWORD dwBinding, WORD wKey, WORD *pwMessage)
{
	int nOld;
	int i;
	if (pwMessage)
		*pwMessage = 0;
	if (!((int)dwCommand >= 44))
	{
		if (!UICmdTblTestKeyBindable(wKey))
		{
			if (pwMessage)
				*pwMessage = 3979;
			return FALSE;
		}
		switch (wKey)
		{
		case 256:
			if (!GameHasMButton())
			{
				if (pwMessage)
					*pwMessage = 3977;
				return FALSE;
			}
			break;
		case 257:
		case 258:
			if (!GameHasXButton())
			{
				if (pwMessage)
					*pwMessage = 3977;
				return FALSE;
			}
			break;
		case 259:
		case 260:
			if ((!GameHasMsWheel() && !GameHasWheel()) || sgKeyLiftFunctions[dwCommand])
			{
				if (pwMessage)
					*pwMessage = 3978;
				return FALSE;
			}
			break;
		}
		if (wKey == VK_SNAPSHOT && sgKeyDownFunctions[dwCommand])
		{
			if (pwMessage)
				*pwMessage = 3979;
			return FALSE;
		}
		nOld = NUM_CMD_MAPPINGS;
		for (i = 0; i < NUM_CMD_MAPPINGS; i++)
		{
			if (sgCurrCmdMapping[i].wKey == wKey)
			{
				sgCurrCmdMapping[i].wKey = CMD_KEY_NONE;
				nOld = i;
				break;
			}
		}
		for (i = 0; i < NUM_CMD_MAPPINGS; i++)
		{
			if ((DWORD)sgCurrCmdMapping[i].eCmd == dwCommand && sgCurrCmdMapping[i].dwBinding == dwBinding)
			{
				sgCurrCmdMapping[i].wKey = wKey;
				return TRUE;
			} }
		if (nOld != NUM_CMD_MAPPINGS)
			sgCurrCmdMapping[nOld].wKey = wKey;
		return FALSE; }
	return FALSE;
}

void __fastcall UICmdTblSetKeptKeys(void)
{
	memcpy(sgatCmdMappingKept, sgCurrCmdMapping, sizeof(sgatCmdMappingKept));
	UICmdTblSetMouseFunctions();
}
void __fastcall UICmdTblWriteKeyFileAndMouse(void)
{
	CMDKEYFILE tFile;
	DWORD dwWritten;
	DWORD hFile;
	int i;

	hFile = (DWORD)UICmdTblOpenKeyFile(GENERIC_WRITE, CREATE_ALWAYS);
	if (hFile != (DWORD)-1)
	{
		for (i = 0; i < (int)(sizeof(tFile.atMappings) / 4); i++)
			((DWORD *)tFile.atMappings)[i] = 0;
		dwWritten = 0;
		tFile.wVersion = CMD_KEYFILE_VERSION;
		for (i = 0; i < NUM_CMD_MAPPINGS; i++)
			tFile.atMappings[i].wKey = CMD_KEY_NONE;
		memcpy(tFile.atMappings, sgCurrCmdMapping, sizeof(tFile.atMappings));
		SafesockWriteFile(hFile, &tFile, sizeof(tFile), &dwWritten, 0);
		SafesockCloseHandle(hFile);
	}
	UICmdTblSetMouseFunctions();
}

void __fastcall UICmdTblSetKeysFromKept(void)
{
	memcpy(sgCurrCmdMapping, sgatCmdMappingKept, sizeof(sgCurrCmdMapping));
	UICmdTblSetMouseFunctions();
}

void __fastcall UICmdTblRemoveKey(DWORD dwCommand, DWORD dwBinding)
{
	int i;

	for (i = 0; i < NUM_CMD_MAPPINGS; i++)
	{
		if (dwCommand == (DWORD)sgCurrCmdMapping[i].eCmd && dwBinding == sgCurrCmdMapping[i].dwBinding)
			sgCurrCmdMapping[i].wKey = CMD_KEY_NONE;
	}
}

BOOL __fastcall UICmdTblHasKey(DWORD dwCommand, DWORD dwBinding)
{
	return UICmdTblFindKey(dwCommand, dwBinding) != CMD_KEY_NONE;
}

const WORD * __fastcall UICmdTblFormatKeyName(DWORD dwCommand, DWORD dwBinding)
{
	WORD wKey;
	wKey = UICmdTblFindKey(dwCommand, dwBinding);
	if (wKey == CMD_KEY_NONE)
		return (const WORD *)D2LangStrGetStringByIndex(3762);
	else
	{
		if (wKey > 223)
		{
			switch (wKey)
			{
			case 259:
				return (const WORD *)D2LangStrGetStringByIndex(3769);
			case 260:
				return (const WORD *)D2LangStrGetStringByIndex(3770);
			case 256:
				return (const WORD *)D2LangStrGetStringByIndex(3766);
			case 257:
				return (const WORD *)D2LangStrGetStringByIndex(3767);
			case 258:
				return (const WORD *)D2LangStrGetStringByIndex(3768);
			}
		}
		else switch (wKey)
		{
		case VK_LBUTTON:
			return (const WORD *)D2LangStrGetStringByIndex(3763);
		case VK_RBUTTON:
			return (const WORD *)D2LangStrGetStringByIndex(3764);
		case VK_CANCEL:
			return (const WORD *)D2LangStrGetStringByIndex(3765);
		case VK_MBUTTON:
			return (const WORD *)D2LangStrGetStringByIndex(3766);
		case VK_KANA:
			return (const WORD *)D2LangStrGetStringByIndex(3771);
		case VK_JUNJA:
			return (const WORD *)D2LangStrGetStringByIndex(3772);
		case VK_FINAL:
			return (const WORD *)D2LangStrGetStringByIndex(3773);
		case VK_KANJI:
			return (const WORD *)D2LangStrGetStringByIndex(3774);
		case VK_ESCAPE:
			return (const WORD *)D2LangStrGetStringByIndex(3775);
		case VK_CONVERT:
			return (const WORD *)D2LangStrGetStringByIndex(3776);
		case VK_NONCONVERT:
			return (const WORD *)D2LangStrGetStringByIndex(3777);
		case VK_ACCEPT:
			return (const WORD *)D2LangStrGetStringByIndex(3778);
		case VK_MODECHANGE:
			return (const WORD *)D2LangStrGetStringByIndex(3779);
		case VK_LEFT:
			return (const WORD *)D2LangStrGetStringByIndex(3780);
		case VK_UP:
			return (const WORD *)D2LangStrGetStringByIndex(3781);
		case VK_RIGHT:
			return (const WORD *)D2LangStrGetStringByIndex(3782);
		case VK_DOWN:
			return (const WORD *)D2LangStrGetStringByIndex(3783);
		case VK_SELECT:
			return (const WORD *)D2LangStrGetStringByIndex(3784);
		case VK_EXECUTE:
			return (const WORD *)D2LangStrGetStringByIndex(3785);
		case VK_LWIN:
			return (const WORD *)D2LangStrGetStringByIndex(3786);
		case VK_RWIN:
			return (const WORD *)D2LangStrGetStringByIndex(3787);
		case VK_APPS:
			return (const WORD *)D2LangStrGetStringByIndex(3788);
		case VK_NUMLOCK:
			return (const WORD *)D2LangStrGetStringByIndex(3789);
		case VK_BACK:
			return (const WORD *)D2LangStrGetStringByIndex(3790);
		case VK_TAB:
			return (const WORD *)D2LangStrGetStringByIndex(3791);
		case VK_CLEAR:
			return (const WORD *)D2LangStrGetStringByIndex(3792);
		case VK_RETURN:
			return (const WORD *)D2LangStrGetStringByIndex(3793);
		case VK_SHIFT:
			return (const WORD *)D2LangStrGetStringByIndex(3794);
		case VK_CONTROL:
			return (const WORD *)D2LangStrGetStringByIndex(3795);
		case VK_MENU:
			return (const WORD *)D2LangStrGetStringByIndex(3796);
		case VK_PAUSE:
			return (const WORD *)D2LangStrGetStringByIndex(3797);
		case VK_CAPITAL:
			return (const WORD *)D2LangStrGetStringByIndex(3798);
		case VK_SPACE:
			return (const WORD *)D2LangStrGetStringByIndex(3799);
		case VK_PRIOR:
			return (const WORD *)D2LangStrGetStringByIndex(3800);
		case VK_NEXT:
			return (const WORD *)D2LangStrGetStringByIndex(3801);
		case VK_END:
			return (const WORD *)D2LangStrGetStringByIndex(3802);
		case VK_HOME:
			return (const WORD *)D2LangStrGetStringByIndex(3803);
		case VK_PRINT:
			return (const WORD *)D2LangStrGetStringByIndex(3804);
		case VK_SNAPSHOT:
			return (const WORD *)D2LangStrGetStringByIndex(3805);
		case VK_INSERT:
			return (const WORD *)D2LangStrGetStringByIndex(3806);
		case VK_DELETE:
			return (const WORD *)D2LangStrGetStringByIndex(3807);
		case VK_HELP:
			return (const WORD *)D2LangStrGetStringByIndex(3808);
		case VK_NUMPAD0:
			return (const WORD *)D2LangStrGetStringByIndex(3809);
		case VK_NUMPAD1:
			return (const WORD *)D2LangStrGetStringByIndex(3810);
		case VK_NUMPAD2:
			return (const WORD *)D2LangStrGetStringByIndex(3811);
		case VK_NUMPAD3:
			return (const WORD *)D2LangStrGetStringByIndex(3812);
		case VK_NUMPAD4:
			return (const WORD *)D2LangStrGetStringByIndex(3813);
		case VK_NUMPAD5:
			return (const WORD *)D2LangStrGetStringByIndex(3814);
		case VK_NUMPAD6:
			return (const WORD *)D2LangStrGetStringByIndex(3815);
		case VK_NUMPAD7:
			return (const WORD *)D2LangStrGetStringByIndex(3816);
		case VK_NUMPAD8:
			return (const WORD *)D2LangStrGetStringByIndex(3817);
		case VK_NUMPAD9:
			return (const WORD *)D2LangStrGetStringByIndex(3818);
		case VK_MULTIPLY:
			return (const WORD *)D2LangStrGetStringByIndex(3819);
		case VK_ADD:
			return (const WORD *)D2LangStrGetStringByIndex(3820);
		case VK_SEPARATOR:
			return (const WORD *)D2LangStrGetStringByIndex(3821);
		case VK_SUBTRACT:
			return (const WORD *)D2LangStrGetStringByIndex(3822);
		case VK_DECIMAL:
			return (const WORD *)D2LangStrGetStringByIndex(3823);
		case VK_DIVIDE:
			return (const WORD *)D2LangStrGetStringByIndex(3824);
		case VK_F1:
			return (const WORD *)D2LangStrGetStringByIndex(3825);
		case VK_F2:
			return (const WORD *)D2LangStrGetStringByIndex(3826);
		case VK_F3:
			return (const WORD *)D2LangStrGetStringByIndex(3827);
		case VK_F4:
			return (const WORD *)D2LangStrGetStringByIndex(3828);
		case VK_F5:
			return (const WORD *)D2LangStrGetStringByIndex(3829);
		case VK_F6:
			return (const WORD *)D2LangStrGetStringByIndex(3830);
		case VK_F7:
			return (const WORD *)D2LangStrGetStringByIndex(3831);
		case VK_F8:
			return (const WORD *)D2LangStrGetStringByIndex(3832);
		case VK_F9:
			return (const WORD *)D2LangStrGetStringByIndex(3833);
		case VK_F10:
			return (const WORD *)D2LangStrGetStringByIndex(3834);
		case VK_F11:
			return (const WORD *)D2LangStrGetStringByIndex(3835);
		case VK_F12:
			return (const WORD *)D2LangStrGetStringByIndex(3836);
		case VK_F13:
			return (const WORD *)D2LangStrGetStringByIndex(3837);
		case VK_F14:
			return (const WORD *)D2LangStrGetStringByIndex(3838);
		case VK_F15:
			return (const WORD *)D2LangStrGetStringByIndex(3839);
		case VK_F16:
			return (const WORD *)D2LangStrGetStringByIndex(3840);
		case VK_F17:
			return (const WORD *)D2LangStrGetStringByIndex(3841);
		case VK_F18:
			return (const WORD *)D2LangStrGetStringByIndex(3842);
		case VK_F19:
			return (const WORD *)D2LangStrGetStringByIndex(3843);
		case VK_F20:
			return (const WORD *)D2LangStrGetStringByIndex(3844);
		case VK_F21:
			return (const WORD *)D2LangStrGetStringByIndex(3845);
		case VK_F22:
			return (const WORD *)D2LangStrGetStringByIndex(3846);
		case VK_F23:
			return (const WORD *)D2LangStrGetStringByIndex(3847);
		case VK_F24:
			return (const WORD *)D2LangStrGetStringByIndex(3848);
		case VK_SCROLL:
			return (const WORD *)D2LangStrGetStringByIndex(3849);
		case VK_OEM_1:
			return (const WORD *)D2LangStrGetStringByIndex(3850);
		case VK_OEM_PLUS:
			return (const WORD *)D2LangStrGetStringByIndex(3851);
		case VK_OEM_COMMA:
			return (const WORD *)D2LangStrGetStringByIndex(3852);
		case VK_OEM_MINUS:
			return (const WORD *)D2LangStrGetStringByIndex(3853);
		case VK_OEM_PERIOD:
			return (const WORD *)D2LangStrGetStringByIndex(3854);
		case VK_OEM_2:
			return (const WORD *)D2LangStrGetStringByIndex(3855);
		case VK_OEM_3:
			return (const WORD *)D2LangStrGetStringByIndex(3856);
		case VK_OEM_4:
			return (const WORD *)D2LangStrGetStringByIndex(3857);
		case VK_OEM_5:
			return (const WORD *)D2LangStrGetStringByIndex(3858);
		case VK_OEM_6:
			return (const WORD *)D2LangStrGetStringByIndex(3859);
		case VK_OEM_7:
			return (const WORD *)D2LangStrGetStringByIndex(3860);
		}
		memset(sgwszCmdKeyName, 0, sizeof(sgwszCmdKeyName));
		sgwszCmdKeyName[0] = (BYTE)wKey;
		return (const WORD *)sgwszCmdKeyName;
	}
}

const WORD * __fastcall UICmdTblFormatKeyShortName(DWORD dwCommand, DWORD dwBinding)
{
	WORD wKey;

	wKey = UICmdTblFindKey(dwCommand, dwBinding);
	switch (wKey)
	{
	case 256:
		return (const WORD *)D2LangStrGetStringByIndex(3861);
	case 257:
		return (const WORD *)D2LangStrGetStringByIndex(3862);
	case 258:
		return (const WORD *)D2LangStrGetStringByIndex(3863);
	case 259:
		return (const WORD *)D2LangStrGetStringByIndex(3864);
	case 260:
		return (const WORD *)D2LangStrGetStringByIndex(3865);
	case VK_CONTROL:
		return (const WORD *)D2LangStrGetStringByIndex(3888);
	case VK_PRIOR:
		return (const WORD *)D2LangStrGetStringByIndex(3892);
	case VK_NEXT:
		return (const WORD *)D2LangStrGetStringByIndex(3893);
	case VK_ESCAPE:
		return (const WORD *)D2LangStrGetStringByIndex(3870);
	case VK_NUMLOCK:
		return (const WORD *)D2LangStrGetStringByIndex(3883);
	case VK_BACK:
		return (const WORD *)D2LangStrGetStringByIndex(3884);
	case VK_SHIFT:
		return (const WORD *)D2LangStrGetStringByIndex(3887);
	case VK_NUMPAD0:
		return (const WORD *)D2LangStrGetStringByIndex(3899);
	case VK_NUMPAD1:
		return (const WORD *)D2LangStrGetStringByIndex(3900);
	case VK_NUMPAD2:
		return (const WORD *)D2LangStrGetStringByIndex(3901);
	case VK_NUMPAD3:
		return (const WORD *)D2LangStrGetStringByIndex(3902);
	case VK_NUMPAD4:
		return (const WORD *)D2LangStrGetStringByIndex(3903);
	case VK_NUMPAD5:
		return (const WORD *)D2LangStrGetStringByIndex(3904);
	case VK_NUMPAD6:
		return (const WORD *)D2LangStrGetStringByIndex(3905);
	case VK_NUMPAD7:
		return (const WORD *)D2LangStrGetStringByIndex(3906);
	case VK_NUMPAD8:
		return (const WORD *)D2LangStrGetStringByIndex(3907);
	case VK_NUMPAD9:
		return (const WORD *)D2LangStrGetStringByIndex(3908);
	case VK_MULTIPLY:
		return (const WORD *)D2LangStrGetStringByIndex(3909);
	case VK_ADD:
		return (const WORD *)D2LangStrGetStringByIndex(3910);
	case VK_SEPARATOR:
		return (const WORD *)D2LangStrGetStringByIndex(3912);
	case VK_SUBTRACT:
		return (const WORD *)D2LangStrGetStringByIndex(3911);
	case VK_DIVIDE:
		return (const WORD *)D2LangStrGetStringByIndex(3913);
	case VK_SCROLL:
		return (const WORD *)D2LangStrGetStringByIndex(3914);
	case VK_SNAPSHOT:
		return (const WORD *)D2LangStrGetStringByIndex(3895);
	case VK_INSERT:
		return (const WORD *)D2LangStrGetStringByIndex(3896);
	case VK_DELETE:
		return (const WORD *)D2LangStrGetStringByIndex(3897);
	}
	return UICmdTblFormatKeyName(dwCommand, dwBinding);
}

static void __stdcall UICmdTblOnKeyDown(_PARAMS *ptMsg)
{
	PFNCMDKEY pfnFound;
	int idx;

	if (ptMsg->dwLParam & 1073741824)
		return;
	for (idx = 0; idx < NUM_CMD_MAPPINGS; idx++)
	{
		if ((DWORD)sgCurrCmdMapping[idx].wKey != ptMsg->dwWParam)
			continue;
		if (sgCurrCmdMapping[idx].eCmd == CMD_KEY_NONE || sgCurrCmdMapping[idx].eCmd >= NUM_CMDS || sgCurrCmdMapping[idx].eCmd > 223)
			continue;
		pfnFound = sgKeyDownFunctions[sgCurrCmdMapping[idx].eCmd];
		if (pfnFound)
		{
			if (sgCurrCmdMapping[idx].wKey == VK_F4 && (GetKeyState(VK_MENU) & 32768))
				return;
#line 1914
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgKeyDownFunctions[sgCurrCmdMapping[idx].eCmd]), "sgKeyDownFunctions[sgCurrCmdMapping[idx].eCmd]");
			sgKeyDownFunctions[sgCurrCmdMapping[idx].eCmd]();
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
}

static void __stdcall UICmdTblOnKeyLift(_PARAMS *ptMsg)
{
	PFNCMDKEY pfnFound;
	int idx;

	for (idx = 0; idx < NUM_CMD_MAPPINGS; idx++)
	{
		if ((DWORD)sgCurrCmdMapping[idx].wKey != ptMsg->dwWParam)
			continue;
		if (sgCurrCmdMapping[idx].eCmd == CMD_KEY_NONE || sgCurrCmdMapping[idx].eCmd >= NUM_CMDS || sgCurrCmdMapping[idx].eCmd > 223)
			continue;
		pfnFound = sgKeyLiftFunctions[sgCurrCmdMapping[idx].eCmd];
		if (pfnFound)
		{
#line 1949
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgKeyLiftFunctions[sgCurrCmdMapping[idx].eCmd]), "sgKeyLiftFunctions[sgCurrCmdMapping[idx].eCmd]");
			sgKeyLiftFunctions[sgCurrCmdMapping[idx].eCmd]();
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
}

void __fastcall UICmdTblRegisterKeyHandlers(DWORD dwRegister, DWORD dwLift)
{
	BOOL fRegistered;

	fRegistered = sgfCmdRegistered;
	if (dwRegister)
	{
		if (fRegistered)
			return;
		sgfCmdRegistered = TRUE;
		if (dwLift && sgfCmdLiftRegistered)
		{
			WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdLiftHandlers, 2);
			sgfCmdLiftRegistered = FALSE;
		}
		WndProcRegister(D2GfxWindowGetHandle(), sgatCmdHandlers, 4);
		return;
	}
	if (fRegistered != TRUE)
		return;
	sgfCmdRegistered = FALSE;
	WndProcUnregister(D2GfxWindowGetHandle(), sgatCmdHandlers, 4);
	if (dwLift && !sgfCmdLiftRegistered)
	{
		WndProcRegister(D2GfxWindowGetHandle(), sgatCmdLiftHandlers, 2);
		sgfCmdLiftRegistered = TRUE;
	}
}
