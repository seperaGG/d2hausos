#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\Core\\Video.cpp"
#include "D2Client.h"
#include "D2Macros.h"

VIDEOENTRY gatVideos[6] =
	{
		{0, "d2_promo.bik"},
		{1, "d2intro%s.bik", 1, 1},
		{2, "ACT02START%s.BIK", 1, 1},
		{3, "ACT03START%s.BIK", 1, 1},
		{4, "ACT04START%s.BIK", 1, 1},
		{5, "ACT04END%s.BIK", 1, 1},
};
int NumVideos = 6;
BYTE sgbLeaveAfterVideo;
BYTE sgbVideoPlaying;
BYTE sgbFastCpu;

void __fastcall VideoRaiseAuxBattleNet(int nVideo);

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
		if (bHave & 16)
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
		bNeeded = 5;
		break;
	default:
		bNeeded = 1;
		break;
	}
	if (bNeeded > bHave)
	{
		switch (bNeeded)
		{
		case 5:
			nLast = 50;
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

void __fastcall VideoPlay(int VideoId)
{
	char szPath[260];
	char szName[260];
	DWORD dwMode;

#line 181
	D2ASSERT(VideoId < NumVideos);
	VideoRaiseAuxBattleNet(VideoId);
	if (sgbVideoPlaying)
		return;
	if (VideoId >= NumVideos)
	{
		MsgSendCommand(72);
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
	ErrorManagerLog("switch to video cd %d\n", GetTickCount());
	if (D2WinArchiveOpenCinematicsDisc(DiscAskCinematics, FALSE))
	{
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
		}
		D2WinCutsceneCloseWindow(0);
		UIChangeState(18, 1, 0);
		sgbVideoPlaying = FALSE;
	}
	if (sgbLeaveAfterVideo)
	{
		sgbLeaveAfterVideo = FALSE;
		GameLeaveNotifyServer();
	}
	MsgSendCommand(72);
	D2WinArchiveCloseDiscs();
	D2WinArchiveOpenPlayDisc(DiscAskPlay, FALSE);
	ErrorManagerLog("switch to play cd %d\n", GetTickCount());
}
