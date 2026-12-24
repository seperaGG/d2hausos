#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Core\\Video.cpp"
#include "D2Client.h"
#include "D2Macros.h"

VIDEOENTRY gatVideos[8] =
	{
		{0, "d2_promo.bik"},
		{1, "d2intro%s.bik", 1, 1},
		{2, "ACT02START%s.BIK", 1, 1},
		{3, "ACT03START%s.BIK", 1, 1},
		{4, "ACT04START%s.BIK", 1, 1},
		{5, "ACT04END%s.BIK", 1, 1},
		{6, "D2X_INTRO_%s.BIK", 1, 1},
		{7, "D2X_OUT_%s.BIK", 1, 1},
};
int NumVideos = 8;
BYTE sgbLeaveAfterVideo = 0;
BYTE sgbVideoPlaying = 0;
BYTE sgbFastCpu = 0;
BYTE sgbVideoBusy = 0;
BYTE sgbPlaySecondVideo = 0;

void __fastcall VideoRaiseAuxBattleNet(int nVideo);

void __fastcall ChatOnResolutionChange(DWORD dwMode)
{
}

void __fastcall VideoRaiseAuxBattleNet(int nVideo)
{
	char szValue[100];
	BYTE bNeeded;
	int nAddress1;
	int nAddress2;
	int nAddress3;
	int nLast;
	BYTE bHave;
	int nId;

	nId = gatVideos[nVideo].nId;
	nLast = 34;
	if (SRegLoadString("Diablo II", "Aux Battle.net", 0, szValue, sizeof(szValue)))
	{
		sscanf(szValue, "%d.%d.%d.%d", &nAddress1, &nAddress2, &nAddress3, &nLast);
		bHave = (BYTE)nLast;
		if (bHave & 1)
			bHave = 7;
		else if (bHave & 128)
			bHave = 6;
		else if (bHave & 16)
			bHave = 5;
		else if (bHave & 8)
			bHave = 4;
		else if (bHave & 64)
			bHave = 3;
		else if (bHave & 4)
			bHave = 2;
		else
			bHave = 1;
	}
	else
	{
		bHave = 34;
	}
	switch (nId)
	{
	case 2:
		bNeeded = 2;
		break;
	case 3:
		bNeeded = 3;
		break;
	case 4:
		bNeeded = 4;
		break;
	case 5:
	case 6:
		bNeeded = 5;
		break;
	case 7:
		bNeeded = 7;
		break;
	default:
		bNeeded = 1;
		break;
	}
	if (bNeeded > bHave)
	{
		switch (bNeeded)
		{
		case 7:
			nLast = 35;
			break;
		case 5:
			nLast = 178;
			break;
		case 4:
			nLast = 42;
			break;
		case 3:
			nLast = 98;
			break;
		case 2:
			nLast = 38;
			break;
		default:
			nLast = 34;
			break;
		}
		sprintf(szValue, "%d.%d.%d.%d", 216, 148, 246, nLast);
		SRegSaveString("Diablo II", "Aux Battle.net", 0, szValue);
	}
}

BOOL __fastcall DiscAskPlayAgain(void);
void __fastcall DiscSetExpansion(BOOL fExpansion);
void __fastcall GameSetVideoLeave(BOOL fValue);
void __fastcall GameSetLeaveAfterVideo(void);

void __fastcall VideoPlay(int VideoId)
{
	char szPath[260];
	char szName[260];
	DWORD dwMode;
	BOOL fExpansion;
	BOOL fOpened;
	BOOL fWindow;

#line 197
	D2ASSERT(VideoId < NumVideos);
	sgbVideoBusy = TRUE;
	VideoRaiseAuxBattleNet(VideoId);
	if (sgbVideoPlaying)
		return;
	if (VideoId >= NumVideos)
	{
		MsgSendCommand(72);
		sgbVideoBusy = FALSE;
		return;
	}
	dwMode = 0;
	if (gatVideos[VideoId].bSizedName)
	{
		if (sgbFastCpu)
		{
			sprintf(szName, gatVideos[VideoId].pszFile, "640x292");
		}
		else
		{
			dwMode = 2;
			sprintf(szName, gatVideos[VideoId].pszFile, "640x146");
		}
	}
	else
	{
		strcpy(szName, gatVideos[VideoId].pszFile);
	}
	if (gatVideos[VideoId].fLocal)
	{
		char szLocale[4];

		StrGetLanguageName(szLocale, 0);
		sprintf(szPath, "%s\\video\\%s\\%s", "DATA\\LOCAL", szLocale, szName);
	}
	else
	{
		sprintf(szPath, "%s\\video\\%s", "DATA\\GLOBAL", szName);
	}
	ErrorManagerLog("video sound prep start %d\n", GetTickCount());
	SoundHdrStopAll();
	SoundSongInit();
	ErrorManagerLog("video sound prep end %d\n", GetTickCount());
	D2WinArchiveCloseDiscs();
	fExpansion = FALSE;
	fOpened = FALSE;
	fWindow = FALSE;
	if (VideoId == 7)
	{
		char szDll[260];
		HANDLE hDll;

		fExpansion = TRUE;
		SafesockGetInstallPath(szDll, 260);
		strcat(szDll, "d2game.dll");
		hDll = CreateFileA(szDll, 0, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
		if (hDll != INVALID_HANDLE_VALUE)
			CloseHandle(hDll);
		else
		{
			GameSetVideoLeave(FALSE);
			goto leave;
		}
	}
	else if (VideoId == 6)
		fExpansion = TRUE;
	DiscSetExpansion(fExpansion);
	ErrorManagerLog("switch to video cd %d\n", GetTickCount());
	if (D2WinArchiveOpenCinematicsDisc(fExpansion ? DiscAskPlay : DiscAskCinematics, FALSE, fExpansion))
	{
		fOpened = TRUE;
		if (gatVideos[VideoId].fLocal)
		{
			HANDLE hFile;

			if (SFileOpenFileEx(0, szPath, 0, &hFile))
				SFileCloseFile(hFile);
			else
				sprintf(szPath, "%s\\video\\%s\\%s", "DATA\\LOCAL", "ENG", szName);
		}
		sgbVideoPlaying = TRUE;
		DWallStopCover();
		UIChangeState(18, 0, 0);
		if (D2WinCutsceneCreateWindow())
		{
			if (sgbLeaveAfterVideo)
				D2GfxWindowPlayCutscene(szPath, dwMode, 0);
			else
				D2GfxWindowPlayCutscene(szPath, dwMode, MsgSendPing);
			fWindow = TRUE;
		}
		if (VideoId != 5 || !sgbPlaySecondVideo)
		{
			D2WinCutsceneCloseWindow(D2GfxGetResolution());
			UIChangeState(18, 1, 0);
			sgbVideoPlaying = FALSE;
		}
	}
	if (sgbPlaySecondVideo)
	{
		if (fOpened)
			D2WinArchiveCloseDiscs();
		if (fWindow)
			D2WinCutsceneCloseWindow(D2GfxGetResolution());
		DiscSetExpansion(TRUE);
		if (D2WinArchiveOpenCinematicsDisc(DiscAskPlay, FALSE, TRUE))
		{
			HANDLE hFile;

			VideoId = 6;
			if (sgbFastCpu)
			{
				sprintf(szName, gatVideos[6].pszFile, "640x292");
			}
			else
			{
				dwMode = 2;
				sprintf(szName, gatVideos[6].pszFile, "640x146");
			}
			if (gatVideos[6].fLocal)
			{
				char szLocale[4];

				StrGetLanguageName(szLocale, 0);
				sprintf(szPath, "%s\\video\\%s\\%s", "DATA\\LOCAL", szLocale, szName);
			}
			else
			{
				sprintf(szPath, "%s\\video\\%s", "DATA\\GLOBAL", szName);
			}
			if (SFileOpenFileEx(0, szPath, 0, &hFile))
				SFileCloseFile(hFile);
			else
				sprintf(szPath, "%s\\video\\%s\\%s", "DATA\\LOCAL", "ENG", szName);
			if (D2WinCutsceneCreateWindow())
			{
				D2GfxWindowPlayCutscene(szPath, dwMode, MsgSendPing);
				VideoRaiseAuxBattleNet(6);
			}
		}
		D2WinCutsceneCloseWindow(D2GfxGetResolution());
		UIChangeState(18, 1, 0);
		sgbVideoPlaying = FALSE;
		sgbPlaySecondVideo = FALSE;
		D2WinPaletteSetAct(4);
	}
	MsgSendCommand(72);
	if (sgbLeaveAfterVideo)
	{
		sgbLeaveAfterVideo = FALSE;
		GameLeaveNotifyServer();
	}
	else if (VideoId == 7)
	{
	leave:
		GameSetVideoLeave(FALSE);
		sgbLeaveAfterVideo = FALSE;
		GameSetLeaveAfterVideo();
		GameLeaveNotifyServer();
	}
	D2WinArchiveCloseDiscs();
	D2WinArchiveOpenPlayDisc(DiscAskPlay, DiscAskPlayAgain, FALSE, sgptInitParams);
	sgbVideoBusy = FALSE;
	ErrorManagerLog("switch to play cd %d\n", GetTickCount());
}
