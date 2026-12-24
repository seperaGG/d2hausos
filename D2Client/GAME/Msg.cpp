#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\GAME\\Msg.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

extern char sgszServer[260];
extern char sgszServerType4[260];
extern DWORD sgdwGameList;
DWORD sgdwPingTick = 0;
int sgnProgress = 0;
DWORD sgadwMsg1012ef20[2] = { 0 };
DWORD sgdwConnectFailed = 0;
DWORD sgdwConnectTick = 0;
DWORD sgdwLeaveTick = 0;
BOOL sgfLocalServer = 0;
extern DWORD sgdwMsgBytes;
extern DWORD sgdwMsgCount;

BOOL __stdcall MsgUpdateJoinedGame(DWORD dwCount);
BOOL __stdcall MsgUpdateConnect(DWORD dwCount);
BOOL __stdcall MsgConnLeaveIdle(DWORD dwCount);

#define D2NET_MAX_MESSAGE_SIZE	512
#define MSG_SAVEPIECE			255

#pragma pack(push, 1)
struct CMSG_00
{
 	BYTE		bCmd;
 	char		szGameName[16];
 	BYTE		bGameType;
 	BYTE		bClass;
 	BYTE		bArenaType;
 	BYTE		bDifficulty;
 	char		szPlrName[16];
 	WORD		wArena;
 	DWORD		dwFlags;
 	BYTE		field_2b;
 	BYTE		field_2c;
};

struct CMSG_01
{
 	BYTE		bCmd;
 	DWORD		dwToken;
 	WORD		wGameId;
 	BYTE		bClass;
 	DWORD		field_08;
 	char		szPlrName[16];
};

struct CMSG_05
{
 	BYTE		bCmd;
 	BYTE		bSize;
 	DWORD		dwTotal;
 	BYTE		abData[256];
};

struct CMSG_06
{
 	BYTE		bCmd;
 	DWORD		dwTick;
 	DWORD		dwDelay;
};

struct CMSG_W
{
	BYTE		bCmd;
	WORD		wArg1;
};

struct CMSG_WW
{
	BYTE		bCmd;
	WORD		wArg1;
	WORD		wArg2;
};

struct CMSG_WWW
{
	BYTE		bCmd;
	WORD		wArg1;
	WORD		wArg2;
	WORD		wArg3;
};

struct CMSG_WWWW
{
	BYTE		bCmd;
	WORD		wArg1;
	WORD		wArg2;
	WORD		wArg3;
	WORD		wArg4;
};

struct CMSG_D
{
	BYTE		bCmd;
	DWORD		dwArg1;
};

struct CMSG_DD
{
	BYTE		bCmd;
	DWORD		dwArg1;
	DWORD		dwArg2;
};

struct CMSG_DDD
{
	BYTE		bCmd;
	DWORD		dwArg1;
	DWORD		dwArg2;
	DWORD		dwArg3;
};

struct CMSG_DDDD
{
	BYTE		bCmd;
	DWORD		dwArg1;
	DWORD		dwArg2;
	DWORD		dwArg3;
	DWORD		dwArg4;
};

struct CMSG_55
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	DWORD		dwItemId;
 	BYTE		bY;
 	BYTE		bX;
};

struct CMSG_56
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	DWORD		dwCursorId;
 	DWORD		dwItemId;
 	BYTE		bX;
 	BYTE		bY;
};

struct CMSG_57
{
 	BYTE		bCmd;
 	BYTE		bLanguage;
 	char		szText[256];
};

struct CMSG_5A
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	char		szText[258];
};

struct CMSG_5B
{
 	BYTE		bCmd;
 	BYTE		bIcon;
 	BYTE		bColor1;
 	BYTE		bColor2;
};

struct CMSG_5C
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	DWORD		dwRank;
 	char		szName[16];
};

struct CMSG_5D
{
 	BYTE		bCmd;
 	BYTE		bCommand;
 	BYTE		bFlagState;
 	DWORD		dwUnitId;
};

struct CMSG_5E
{
 	BYTE		bCmd;
 	BYTE		bCommand;
 	DWORD		dwUnitId;
};
#pragma pack(pop)

int __fastcall MsgSetProgress(int nPart, int nWhole);

void __fastcall MsgSendCreateGame(const char *pszGameName, DWORD dwArg)
{
	CMSG_00 tMsg;

	tMsg.bCmd = 0;
	SStrCopy(tMsg.szGameName, pszGameName, 2147483647);
	switch (gnGameType)
	{
	case 0:
		tMsg.bGameType = 3;
		break;
	case 6:
		tMsg.bGameType = 1;
		break;
	case 8:
		tMsg.bGameType = 2;
		break;
	default:
		tMsg.bGameType = 0;
		break;
	}
	if (EnvTestFlagsNinthBit())
		tMsg.bClass = (BYTE)EnvGetClass();
	else
		tMsg.bClass = gbPlayerType;
	if (!sgptParams->dwGameFlags)
		sgptParams->dwGameFlags = 4;
	tMsg.wArena = sgptParams->wArena;
	tMsg.dwFlags = sgptParams->dwGameFlags;
	tMsg.bArenaType = sgptParams->field_1ea[0];
	tMsg.field_2b = sgptParams->field_1ea[1];
	tMsg.field_2c = sgptParams->field_1ea[2];
	tMsg.bDifficulty = sgptParams->bDifficulty;
	SStrCopy(tMsg.szPlrName, gszPlrName, 2147483647);
	D2NetSendToServer(0, &tMsg, sizeof(CMSG_00));
	sgdwMsgBytes += sizeof(CMSG_00);
	sgdwMsgCount++;
}

void __fastcall MsgSendJoinAct(BYTE *pbCmd)
{
	BYTE bCmd = 4;

	D2NetSendToServer(0, &bCmd, 1);
	sgdwMsgBytes += 1;
	sgdwMsgCount++;
}

void __fastcall MsgSendPing(void)
{
	CMSG_06 tMsg;
	DWORD dwTick = GetTickCount();

	if (dwTick - sgdwPingTick < 5000)
		return;
	sgdwPingTick = dwTick;
	tMsg.bCmd = 6;
	tMsg.dwTick = GetTickCount();
	tMsg.dwDelay = GameGetPingMean() >> 1;
	D2NetSendToServer(0, &tMsg, sizeof(CMSG_06));
	sgdwMsgBytes += sizeof(CMSG_06);
	sgdwMsgCount++;
}

DWORD __fastcall MsgSendEndGameAndLeave(void)
{
	BYTE bCmd = 2;
	CLIENTCOMINT *ptComInt;
	int nGameType;

	D2NetSendToServer(0, &bCmd, 1);
	sgdwMsgBytes += 1;
	nGameType = gnGameType;
	sgdwMsgCount++;
	if (nGameType != 0 && nGameType != 1 && nGameType != 6 && nGameType != 7 && nGameType != 8 && nGameType != 9)
	{
		sgfLeave = TRUE;
		sgfInGame = FALSE;
		sgfServerSessionOpen = FALSE;
	}
	if (nGameType == 6 || nGameType == 7)
	{
		ptComInt = (CLIENTCOMINT *)ClientGetComInt();
		nGameType = (int)ptComInt;
		if (ptComInt)
			nGameType = ptComInt->field_98();
	}
	return (DWORD)nGameType;
}

void __fastcall MsgSendJoinGame(WORD wGameId, DWORD dwToken)
{
	CMSG_01 tMsg;

	tMsg.bCmd = 1;
	tMsg.dwToken = dwToken;
	tMsg.wGameId = wGameId;
	tMsg.field_08 = GameGetComInt()->field_58();
	if (EnvTestFlagsNinthBit())
		tMsg.bClass = (BYTE)EnvGetClass();
	else
		tMsg.bClass = gbPlayerType;
	SStrCopy(tMsg.szPlrName, gszPlrName, 2147483647);
	D2NetSendToServer(0, &tMsg, sizeof(CMSG_01));
	sgdwMsgBytes += sizeof(CMSG_01);
	sgdwMsgCount++;
}

void __fastcall MsgSendGameList(void)
{
	BYTE bCmd = 3;

	D2NetSendToServer(0, &bCmd, 1);
	sgdwMsgBytes += 1;
	sgdwMsgCount++;
}

int __fastcall MsgSetProgress(int nPart, int nWhole)
{
	if (!nWhole)
	{
		sgnProgress = nWhole;
		return nPart;
	}
	sgnProgress = nPart * 256 / nWhole;
	return sgnProgress;
}

int __fastcall MsgGetProgress(void)
{
	return sgnProgress;
}

void __fastcall MsgDrawProgressWait(int nPart, int nWhole)
{
	int i;

	nPart *= 8;
	nWhole *= 8;
	for (i = 8; i; i--)
	{
		MsgSetProgress(nPart, nWhole);
		UIDrawLoadingScreen(0);
		Sleep(250);
		nPart++;
	}
}

void __fastcall MsgSendSavedCharacter(BOOL fShow)
{
	char szPath[1024];
	char szFile[500];
	CMSG_05 tMsg;
	FILE *pFile;
	BYTE *pbData = NULL;
	BYTE *pb;
	int nSize = 0;
	int nPieces;
	int nRest;
	int nLen;
	int i, j;

#line 372
	D2ASSERT(gszPlrName[0] != '\0');
	SafesockGetSavePath(szPath, 1024);
	sprintf(szFile, "%s%s.d2s", szPath, gszPlrName);
	pFile = fopen(szFile, "rb");
	if (pFile)
	{
		if (fseek(pFile, 0, 2))
		{
			fclose(pFile);
		}
		else
		{
			nSize = ftell(pFile);
			fseek(pFile, 0, 0);
#line 392
			pbData = (BYTE *)D2ALLOC2(nSize);
			fread(pbData, nSize, 1, pFile);
			fclose(pFile);
		}
	}
#line 443
	D2ASSERT(pbData);
	if (fShow)
		MsgDrawProgressWait(0, 0);
	pb = pbData;
	nPieces = nSize / MSG_SAVEPIECE;
	for (i = 0; i < nPieces; i++)
	{
		tMsg.bCmd = 5;
		tMsg.dwTotal = nSize;
		tMsg.bSize = MSG_SAVEPIECE;
		for (j = 0; j < MSG_SAVEPIECE; j++)
			tMsg.abData[j] = *pb++;
		D2NetSendToServer(0, &tMsg, sizeof(CMSG_05));
		sgdwMsgBytes += sizeof(CMSG_05);
		sgdwMsgCount++;
		if (fShow)
			MsgDrawProgressWait(i, nPieces);
	}
	nRest = nSize - nPieces * MSG_SAVEPIECE;
	tMsg.bCmd = 5;
	tMsg.dwTotal = nSize;
	tMsg.bSize = (BYTE)nRest;
	for (j = 0; j < nRest; j++)
		tMsg.abData[j] = *pb++;
	nLen = nRest + 7;
	D2NetSendToServer(0, &tMsg, nLen);
	sgdwMsgBytes += nLen;
	sgdwMsgCount++;
#line 491
	D2FREE2(pbData);
	MsgSetProgress(nPieces, nPieces);
}

static inline void MsgSend(const void *pMsg, int nLen)
{
	BYTE abBuffer[D2NET_MAX_MESSAGE_SIZE];

#line 502
	D2ASSERT(nLen < (D2NET_MAX_MESSAGE_SIZE ));
	memcpy(abBuffer, pMsg, nLen);
	if (D2NetSendToServer(1, abBuffer, nLen))
	{
		sgdwMsgBytes += nLen;
		sgdwMsgCount++;
	}
}

void __fastcall MsgSendCommand(BYTE bCmd)
{
	MsgSend(&bCmd, 1);
}

void __fastcall MsgSendCommandWord(BYTE bCmd, WORD wArg1)
{
	CMSG_W tMsg;

	tMsg.bCmd = bCmd;
	tMsg.wArg1 = wArg1;
	MsgSend(&tMsg, sizeof(CMSG_W));
}

void __fastcall MsgSendCommandTwoWords(BYTE bCmd, WORD wArg1, WORD wArg2)
{
	CMSG_WW tMsg;

	tMsg.bCmd = bCmd;
	tMsg.wArg2 = wArg2;
	tMsg.wArg1 = wArg1;
	MsgSend(&tMsg, sizeof(CMSG_WW));
}

void __fastcall MsgSendCommandThreeWords(BYTE bCmd, WORD wArg1, WORD wArg2, WORD wArg3)
{
	CMSG_WWW tMsg;

	tMsg.bCmd = bCmd;
	tMsg.wArg1 = wArg1;
	tMsg.wArg2 = wArg2;
	tMsg.wArg3 = wArg3;
	MsgSend(&tMsg, sizeof(CMSG_WWW));
}

void __fastcall MsgSendCommandFourWords(BYTE bCmd, WORD wArg1, WORD wArg2, WORD wArg3, WORD wArg4)
{
	CMSG_WWWW tMsg;

	tMsg.bCmd = bCmd;
	tMsg.wArg1 = wArg1;
	tMsg.wArg2 = wArg2;
	tMsg.wArg3 = wArg3;
	tMsg.wArg4 = wArg4;
	MsgSend(&tMsg, sizeof(CMSG_WWWW));
}

void __fastcall MsgSendCommandDword(BYTE bCmd, DWORD dwArg1)
{
	CMSG_D tMsg;

	tMsg.dwArg1 = dwArg1;
	tMsg.bCmd = bCmd;
	MsgSend(&tMsg, sizeof(CMSG_D));
}

void __fastcall MsgSendCommandTwoDwords(BYTE bCmd, DWORD dwArg1, DWORD dwArg2)
{
	CMSG_DD tMsg;

	tMsg.bCmd = bCmd;
	tMsg.dwArg1 = dwArg1;
	tMsg.dwArg2 = dwArg2;
	MsgSend(&tMsg, sizeof(CMSG_DD));
}

void __fastcall MsgSendCommandThreeDwords(BYTE bCmd, DWORD dwArg1, DWORD dwArg2, DWORD dwArg3)
{
	CMSG_DDD tMsg;

	tMsg.dwArg1 = dwArg1;
	tMsg.dwArg2 = dwArg2;
	tMsg.bCmd = bCmd;
	tMsg.dwArg3 = dwArg3;
	MsgSend(&tMsg, sizeof(CMSG_DDD));
}

void __fastcall MsgSendCommandFourDwords(BYTE bCmd, DWORD dwArg1, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	CMSG_DDDD tMsg;

	tMsg.bCmd = bCmd;
	tMsg.dwArg1 = dwArg1;
	tMsg.dwArg2 = dwArg2;
	tMsg.dwArg3 = dwArg3;
	tMsg.dwArg4 = dwArg4;
	MsgSend(&tMsg, sizeof(CMSG_DDDD));
}

void __fastcall MsgSendPartyCommandFlag(DWORD dwCommand, DWORD dwUnitId, BOOL fFlagState)
{
	CMSG_5D tMsg;

	memset(&tMsg, 0, sizeof(CMSG_5D));
	tMsg.bCmd = 93;
	tMsg.bCommand = (BYTE)dwCommand;
	tMsg.dwUnitId = dwUnitId;
	if (fFlagState)
		tMsg.bFlagState = 1;
	MsgSend(&tMsg, sizeof(CMSG_5D));
}

void __fastcall MsgSendPartyCommand(DWORD dwCommand, DWORD dwUnitId)
{
	CMSG_5E tMsg;

	memset(&tMsg, 0, sizeof(CMSG_5E));
	tMsg.bCmd = 94;
	tMsg.bCommand = (BYTE)dwCommand;
	tMsg.dwUnitId = dwUnitId;
	MsgSend(&tMsg, sizeof(CMSG_5E));
}

void __fastcall MsgSendGuildItemMove(BYTE bSubCmd, DWORD dwItemId, BYTE bX, BYTE bY)
{
	CMSG_55 tMsg;

	tMsg.bSubCmd = bSubCmd;
	tMsg.bCmd = 85;
	tMsg.dwItemId = dwItemId;
	tMsg.bX = bX;
	tMsg.bY = bY;
	MsgSend(&tMsg, sizeof(CMSG_55));
}

void __fastcall MsgSendGuildItemPair(BYTE bSubCmd, DWORD dwCursorId, DWORD dwItemId, BYTE bX, BYTE bY)
{
	CMSG_56 tMsg;

	tMsg.bCmd = 86;
	tMsg.bSubCmd = bSubCmd;
	tMsg.dwCursorId = dwCursorId;
	tMsg.dwItemId = dwItemId;
	tMsg.bX = bX;
	tMsg.bY = bY;
	MsgSend(&tMsg, sizeof(CMSG_56));
}

void __fastcall MsgSendGuildText(const char *pszText)
{
	CMSG_57 tMsg;

	tMsg.bCmd = 87;
	tMsg.bLanguage = (BYTE)StrGetUseLanguage();
	strncpy(tMsg.szText, pszText, 256);
	tMsg.szText[255] = '\0';
	MsgSend(&tMsg, strlen(tMsg.szText) + 3);
}

void __fastcall MsgSendGuildSetText(BYTE bSubCmd, const char *pszText)
{
	CMSG_5A tMsg;

	tMsg.bSubCmd = bSubCmd;
	tMsg.bCmd = 90;
	strcpy(tMsg.szText, pszText);
	tMsg.szText[257] = '\0';
	MsgSend(&tMsg, sizeof(CMSG_5A));
}

void __fastcall MsgSendGuildEmblem(BYTE bIcon, BYTE bColor1, BYTE bColor2)
{
	CMSG_5B tMsg;

	tMsg.bColor1 = bColor1;
	tMsg.bCmd = 91;
	tMsg.bIcon = bIcon;
	tMsg.bColor2 = bColor2;
	MsgSend(&tMsg, sizeof(CMSG_5B));
}

void __fastcall MsgSendGuildMember(BYTE bSubCmd, const char *pszName, DWORD dwRank)
{
	CMSG_5C tMsg;

	tMsg.bSubCmd = bSubCmd;
	tMsg.bCmd = 92;
	tMsg.dwRank = dwRank;
	strncpy(tMsg.szName, pszName, 16);
	tMsg.szName[15] = '\0';
	MsgSend(&tMsg, strlen(tMsg.szName) + 7);
}

void __fastcall MsgSendChat(const CMSG_NAMED *ptRecord)
{
	CMSG_NAMED tMsg;

	tMsg.bCmd = ptRecord->bCmd;
	tMsg.bKind = ptRecord->bKind;
	tMsg.field_02 = ptRecord->field_02;
	memcpy(tMsg.abText, ptRecord->abText, sizeof(tMsg.abText));
	if (ptRecord->szName)
		strcpy(tMsg.szName, ptRecord->szName);
	else
		tMsg.szName[0] = '\0';
	MsgSend(&tMsg, sizeof(CMSG_NAMED));
}

BOOL __stdcall MsgUpdateJoinedGame(DWORD dwCount)
{
	BYTE abBuffer[512];
	if (!D2GfxWindowUpdateMinimized())
	{
		if (GetTickCount() - sgdwConnectTick > 10000)
		{
			GameLeaveWithReason(6);
			sgfServerSessionOpen = FALSE;
			sgdwConnectFailed = 1;
			return TRUE;
		}
		if (!D2NetGetRemoteConnection())
			return TRUE;
	}
	SCmdDispatchSysMsg(abBuffer, D2NetGetCltSysMsg(abBuffer, 512));
	return sgfServerSessionOpen != 0;
}

DWORD __fastcall MsgInitLocalServer(void)
{
	sgfLocalServer = TRUE;
	return D2gameGameServerInit();
}

DWORD __fastcall MsgShutdownLocalServer(void)
{
	if (!sgfLocalServer)
		return 0;
	sgfLocalServer = FALSE;
	return D2gameGameListFree();
}

DWORD __fastcall MsgTestConnectFailed(void)
{
	return sgdwConnectFailed;
}

BOOL __stdcall MsgUpdateConnect(DWORD dwCount)
{
	DWORD dwState;

	if (!(D2GfxWindowUpdateMinimized()))
	{
		dwState = D2NetClientPollConnect();
		if (!dwState)
		{
			GameLeaveWithReason(6);
			sgfServerSessionOpen = FALSE;
			sgdwConnectFailed = 1;
			return TRUE; }
		return dwState == 2; }
	return FALSE;
}

BOOL __fastcall MsgConnConnect(DWORD dwType, const char *pszAddress)
{
	D2NetClientInit(dwType, pszAddress);
	ClientPump(MsgUpdateConnect);
	return TRUE;
}

int __fastcall ClientJoinMode(void)
{
	sgfServerSessionOpen = FALSE;
	if (gnGameType == 0)
	{
		(void)D2NetServerInit(1, 1);
		D2NetClientInit(1, 0);
		ClientPump(MsgUpdateConnect);
		D2NetServerSetBlocking(0);
		D2gameGameSetDataTable(&sgtGameDataTbl, &sgdwGameList);
		sgfLocalServer = TRUE;
		D2gameGameServerInit();
	}
	else if (gnGameType == 1)
	{
		(void)D2NetServerInit(2, 1);
		D2NetClientInit(2, 0);
		ClientPump(MsgUpdateConnect);
		D2NetServerSetBlocking(0);
		D2gameGameSetDataTable(&sgtGameDataTbl, &sgdwGameList);
		sgfLocalServer = TRUE;
		D2gameGameServerInit();
	}
	else if (gnGameType == 4)
	{
		D2NetClientInit(0, sgszServerType4);
		ClientPump(MsgUpdateConnect);
	}
	else if (gnGameType == 6)
	{
		(void)D2NetServerInit(0, 1);
		D2NetServerSetMaxConnections(8);
		D2NetServerSetBlocking(0);
		D2NetClientInit(0, sgszServer);
		ClientPump(MsgUpdateConnect);
		D2gameGameSetDataTable(&sgtGameDataTbl, &sgdwGameList);
		sgfLocalServer = TRUE;
		D2gameGameServerInit();
	}
	else
	{
		D2NetClientInit(0, sgszServer);
		ClientPump(MsgUpdateConnect);
	}
	sgdwConnectTick = GetTickCount();
	sgdwConnectFailed = 0;
	ClientPump(MsgUpdateJoinedGame);
	return ClientAppModePop();
}

BOOL __stdcall MsgConnLeaveIdle(DWORD dwCount)
{
	BYTE abBuffer[512];

	D2GfxWindowUpdateMinimized();
	if (gnGameType == 0 || gnGameType == 1)
		D2gameGameProcessMessages();
	SCmdDispatchSysMsg(abBuffer, D2NetGetCltSysMsg(abBuffer, sizeof(abBuffer)));
	if (GetTickCount() - sgdwLeaveTick > 10000)
		return TRUE;
	return sgfServerSessionOpen == 0;
}

int __fastcall ClientLeaveMode(void)
{
	sgdwLeaveTick = GetTickCount();
	ClientPump(MsgConnLeaveIdle);
	D2NetClientClose();
	if (gnGameType == 0 || gnGameType == 1 || gnGameType == 6)
		D2NetServerShutdown();
	return ClientAppModePop();
}
