#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Multi\\Src\\Gate.cpp"
#include "D2Multi.h"
#include "D2MCPGame.h"

struct D2MCPGAMEQUERY
{
	char field_00[20];
	DWORD dwFlags;
};

#define NUM_GAMES			1000
#define LIST_REFRESH_TICKS	5000
#define DOUBLECLICK_ROW_TICKS	500
#define MAX_PLAYERS			8
#define MAX_LEVEL_DIFF		99

#pragma pack(push, 1)
struct GATEGAME
{
 	BYTE		unobserved_00;
 	char		szName[16];
 	char		szDesc[32];
 	WORD		wNumPlayers;
 	WORD		wId;
 	WORD		unobserved_35;
 	DWORD		dwAddress;
};
#pragma pack(pop)

struct GATEPROFILE
{
 	char		szAge[8];
 	char		szSex[12];
 	char		szLocation[44];
 	char		szDescription[204];
};

typedef GATEGAME GATEGAMES[NUM_GAMES];
typedef char GATEINFONAME[256];
typedef char GATENUMBER[4];

static GATEGAMES sgatShown = { 0 };
static GATEGAMES sgatGames = { 0 };
static GATEINFONAME sgszInfoName = { 0 };
static DWORD PLACEHOLDER_UnreferencedData_10045738[2] = { 0 };
static void *sghGameList = 0;
static void *sghGameInfo = 0;
static void *sghJoinBckg = 0;
static void *sghJoinOk = 0;
static void *sghJoinCancel = 0;
static void *sghJoinName = 0;
static void *sghJoinPassword = 0;
static void *sghJoinText35 = 0;
static void *sghJoinText36 = 0;
static void *sghJoinText37 = 0;
static void *sghJoinText38 = 0;
static void *sghCreateBckg = 0;
static void *sghCreateText57 = 0;
static void *sghCreateText58 = 0;
static void *sghCreateText59 = 0;
static void *sghCreateText60 = 0;
static void *sghCreateText61 = 0;
static void *sghCreateText62 = 0;
static void *sghCreateText63 = 0;
static void *sghCreate83 = 0;
static void *sghCreate84 = 0;
static void *sghPlayersUp = 0;
static void *sghPlayersDown = 0;
static void *sghLevelUp = 0;
static void *sghLevelDown = 0;
static void *sghCreate82 = 0;
static void *sghCreateOk = 0;
static void *sghCreateName = 0;
static void *sghCreatePassword = 0;
static void *sghCreateDesc = 0;
static void *sghCreatePlayers = 0;
static void *sghCreateLevel = 0;
static void *sghLevelCheck = 0;
static void *sghCreate71 = 0;
static void *sghCreateCancel = 0;
static void *sghNormal = 0;
static void *sghNightmare = 0;
static void *sghHell = 0;
static void *sghNormalText = 0;
static void *sghNightmareText = 0;
static void *sghHellText = 0;
static void *sghProfileBckg = 0;
static void *sghProfileAccount = 0;
static void *sghProfileSex = 0;
static void *sghProfileAge = 0;
static void *sghProfileLocation = 0;
static void *sghProfileDescription = 0;
static void *sghMyProfileBckg = 0;
static void *sghMyProfileAccount = 0;
static void *sghMyProfileSex = 0;
static void *sghMyProfileAge = 0;
static void *sghMyProfileLocation = 0;
static void *sghMyProfileDescription = 0;
static void *sghMyProfileCancel = 0;
static void *sghPanelText131 = 0;
static void *sghPanelText132 = 0;
static void *sghPanelText133 = 0;
static void *sghPanelText134 = 0;
static void *sghPanelText135 = 0;
static void *sghPanelOk = 0;
static void *sghPanelLadder = 0;
static void *sghPanelText138 = 0;
static int sgnPanel = 0;
static void *sghPopupTitle = 0;
static void *sghPopupText = 0;
static void *sghPopupClose = 0;
static void *sghPopupBckg = 0;
BOOL gfPopupOpen = 0;
static BOOL sgfQueueCancel = 0;
static int sgnShown = 0;
static int sgnGames = 0;
static int sgnDifficulty = 0;
static char sgszProfileCharName[16] = { 0 };
static BOOL sgfProfileHardcore = 0;
static BOOL sgfProfileExpansion = 0;
static DWORD sgdwListTick = 0;
static DWORD sgdwLastRowTick = 0;

static GATENUMBER sgszLevelDiff = "4";
static GATENUMBER sgszMaxPlayers = "4";
static int sgnInfoToken = -1;
static int sgnLastRow = -2;

static BOOL __stdcall GateNameKey(void *hEditBox, int nPos, char *pchKey);
static BOOL __stdcall GateNamePost(_PARAMS *ptMsg);
static BOOL __stdcall GateGameNameKey(void *hEditBox, int nPos, char *pchKey);
static BOOL __stdcall GateDescKey(void *hEditBox, int nPos, char *pchKey);
static BOOL __stdcall GatePasswordKey(void *hEditBox, int nPos, char *pchKey);
static BOOL __stdcall GateCreateNamePost(_PARAMS *ptMsg);
static BOOL __stdcall GatePlayersPost(_PARAMS *ptMsg);
static BOOL __stdcall GateLevelPost(_PARAMS *ptMsg);
static void __fastcall GateUpdateCreateOk(void);
static BOOL __stdcall GateOnQueueBoxCancel(_PARAMS *ptMsg);

const char * __fastcall GateNextString(const char *pszStr)
{
#line 173
	D2ASSERT(pszStr);
	while (*pszStr)
		pszStr++;
	return pszStr + 1;
}

BOOL __fastcall GateLevelTooHigh(const char *pszLevel)
{
	BYTE bLevel;
	WORD wFlags;
	int nStep;

	bLevel = *pszLevel;
	wFlags = gptParams->wCharFlags;
	nStep = ((wFlags >> 8) & 31) / 5 + 1;
	if (wFlags & 4)
	{
		if ((int)bLevel - 51 > nStep || bLevel < 51)
			return TRUE;
		return FALSE;
	}
	if ((int)bLevel - 48 > nStep) return TRUE; return FALSE;
}

void __fastcall GateRequestList(void)
{
	char *pszList;
	const char *pszText;
	GATEGAME *ptGame;
	int nIndex;

	pszList = (char *)gptComInt->pfnRequest09(NULL, NULL);
	if (pszList)
	{
		sgnGames = *(int *)pszList;
		pszList += 4;
		nIndex = 0;
		ptGame = &sgatGames[0];
		{
			while (nIndex < sgnGames)
			{
				pszList += 12;
				ptGame->wId = 1;
				ptGame->dwAddress = *(DWORD *)pszList;
				pszList += 20;
				strcpy(ptGame->szName, pszList);
				if (sghGameList)
					D2WinTextBoxAddLineUTF(sghGameList, pszList);
				pszText = GateNextString(pszList);
				pszText = GateNextString(pszText);
				if (GateLevelTooHigh(pszText))
					sgnGames--;
				else
				{
					strcpy(ptGame->szDesc, pszText + 1);
					nIndex++;
					ptGame++;
				}
				pszList = (char *)GateNextString(pszText);
			}
		}
	}
	GateShowList();

}

void __fastcall GateAddGame(D2MCPGAMEINFO *ptInfo)
{
	GATEGAME *ptGame;
	int i;
	int nGames;

	nGames = sgnGames;
	for (i = 0; i < nGames; i++)
	{
		if (sgatGames[i].wId == (WORD)ptInfo->dwGameKey)
			return;
	}
	sgatGames[nGames].wId = (WORD)ptInfo->dwGameKey;
	sgatGames[nGames].dwAddress = 0;
	sgatGames[nGames].wNumPlayers = (WORD)ptInfo->dwNumPlayers;
	strcpy(sgatGames[nGames].szName, ptInfo->szGameName);
	strcpy(sgatGames[nGames].szDesc, ptInfo->szDescription);
	sgnGames = nGames + 1;
}

void __fastcall GateOpenJoin(void)
{
	DWORD dwElapsed;

	if (ChatDlgRealmLost() == -1)
	{
		ChatDlgOkBox(StrGetStringByIndex(5139), NULL);
		return;
	}
	sghJoinBckg = D2WinCreateChild(&gatControls[39]);
	sghJoinText35 = D2WinCreateChild(&gatControls[40]);
	D2WinTextBoxAddLineUnicode(sghJoinText35, StrGetStringByIndex(5151));
	sghJoinText36 = D2WinCreateChild(&gatControls[41]);
	D2WinTextBoxAddLineUnicode(sghJoinText36, StrGetStringByIndex(5274));
	sghJoinText37 = D2WinCreateChild(&gatControls[42]);
	D2WinTextBoxAddLineUnicode(sghJoinText37, StrGetStringByIndex(5225));
	sghJoinText38 = D2WinCreateChild(&gatControls[43]);
	D2WinTextBoxAddLineUnicode(sghJoinText38, StrGetStringByIndex(5275));
	sghJoinOk = D2WinCreateChild(&gatControls[47]);
	sghJoinCancel = D2WinCreateChild(&gatControls[97]);
	D2WinSetEscapeButton(sghJoinCancel);
	sghJoinName = D2WinCreateChild(&gatControls[44]);
	D2WinEditBoxSetMaxLength(sghJoinName, 16);
	D2WinEditBoxSetKeyProc(sghJoinName, GateNameKey);
	D2WinEditBoxSetKeyPostProc(sghJoinName, GateNamePost);
	sghJoinPassword = D2WinCreateChild(&gatControls[45]);
	D2WinEditBoxSetMaxLength(sghJoinPassword, 16);
	D2WinEditBoxSetKeyProc(sghJoinPassword, GatePasswordKey);
	D2WinEditBoxSetTabNext(sghJoinName, sghJoinPassword);
	D2WinEditBoxSetTabNext(sghJoinPassword, sghJoinName);
	sghGameList = D2WinCreateChild(&gatControls[46]);
	if (D2MCPIsConnected())
	{
		D2WinTextBoxSetNumColumns(sghGameList, 2);
		D2WinTextBoxSetColumnX(sghGameList, 1, 135);
	}
	sghGameInfo = D2WinCreateChild(&gatControls[52]);
	dwElapsed = GetTickCount() - sgdwListTick;
	if (dwElapsed >= LIST_REFRESH_TICKS)
	{
		sgdwListTick += dwElapsed;
		GateRefreshList();
	}
	D2WinSetKeyFocus(sghJoinName);
	sgnShown = 0;
	sgnGames = 0;
	GateNamePost(0);
}

void __fastcall GateRefreshList(void)
{
	D2MCPGAMEQUERY tQuery;
	int i;

	gnRequest = REQUEST_GAMEINFO;
	sgnGames = 0;
	if (gptParams->bConnectMode == 2)
	{
		for (i = 0; i < (int)(sizeof(tQuery) / sizeof(DWORD)); i++)
			((DWORD *)&tQuery)[i] = 0;
		if (gptParams->wCharFlags & 4)
			tQuery.dwFlags |= 2048;
		do
			gwNextToken++;
		while (!gwNextToken);
		ToMCPSendGameListQuery(&tQuery, gwNextToken);
		gwRequestToken = gwNextToken;
	}
	else
		GateRequestList();
}

void __fastcall GateShowList(void)
{
	struct
	{
		BOOL fSelected;
		DWORD dwTop;
		char szNumber[16];
		char szSelected[256];
	} t;
	BOOL fNoRealm;
	int nRow;
	int i;
	const Unicode *pwszRow;

	if (!sghGameList)
		return;
	pwszRow = D2WinTextBoxGetSelectedLine(sghGameList);
	t.fSelected = FALSE;
	if (pwszRow)
	{
		Unicode::unicode2Win(t.szSelected, pwszRow, sizeof(t.szSelected));
		t.fSelected = TRUE;
	}
	t.dwTop = D2WinTextBoxGetTop(sghGameList);
	D2WinClearTextBox(sghGameList);
	D2WinClearTextBox(sghGameInfo);
	sgnShown = sgnGames;
	if (!sgnGames)
		return;
	fNoRealm = !D2MCPIsConnected();
	memcpy(sgatShown, sgatGames, sgnGames * sizeof(GATEGAME));
	for (i = 0; i < sgnShown; i++)
	{
		D2WinTextBoxAddLineUTF(sghGameList, sgatShown[i].szName);
		nRow = D2WinTextBoxGetLastLineNum(sghGameList);
		if (!fNoRealm)
		{
			_itoa(sgatShown[i].wNumPlayers, t.szNumber, 10);
			D2WinTextBoxAddColumnTextUTF(sghGameList, t.szNumber, nRow, 1);
		}
	}
	if (t.fSelected)
	{
		for (i = 0; i < sgnShown; i++)
		{
			if (!strcmp(t.szSelected, sgatShown[i].szName))
			{
				D2WinTextBoxSetSelectedNum(sghGameList, i);
				break;
			}
		}
		D2WinTextBoxSetTop(sghGameList, t.dwTop);
	}
	else
		D2WinTextBoxSetTop(sghGameList, 0);
}

static BOOL __stdcall GateNameKey(void *hEditBox, int nPos, char *pchKey)
{
	char chKey;

	D2WinTextBoxSetSelectedNum(sghGameList, -1);
	chKey = *pchKey;
	switch (chKey)
	{
	case ' ':
	case '\'':
	case '-':
	case '_':
		return TRUE;
	}
	if (chKey >= '0' && chKey <= '9')
		return TRUE;
	if (chKey >= 'A' && chKey <= 'Z')
		return TRUE;
	if (chKey >= 'a' && chKey <= 'z')
		return TRUE;
	return FALSE;
}

static BOOL __stdcall GateNamePost(_PARAMS *ptMsg)
{
	char szName[256];
	const Unicode *pwszName;
	BOOL fEnable;

	pwszName = D2WinEditBoxGetString(sghJoinName);
	fEnable = FALSE;
	if (pwszName)
	{
		Unicode::unicode2Win(szName, pwszName, 255);
		if (strlen(szName) >= 1)
			fEnable = TRUE;
	}
	D2WinChildSetEnabled(sghJoinOk, fEnable);
	return TRUE;
}

void __fastcall GateSetInfoRequest(const char *pszName, WORD wToken)
{
	strncpy(sgszInfoName, pszName, sizeof(sgszInfoName));
	sgnInfoToken = wToken;
}

void __fastcall GateRequestInfo(void)
{
	if (sgnInfoToken == -1)
		return;
	ToMCPSendGameDetailsQuery(sgszInfoName, sgnInfoToken);
	gwGameInfoToken = (WORD)sgnInfoToken;
	sgnInfoToken = -1;
}

static BOOL __fastcall GateRowDoubleClick(int nRow)
{
	DWORD dwNow;

	dwNow = GetTickCount();
	if (nRow == sgnLastRow && dwNow - sgdwLastRowTick <= DOUBLECLICK_ROW_TICKS)
		return TRUE;
	sgnLastRow = nRow;
	sgdwLastRowTick = dwNow;
	return FALSE;
}

BOOL __stdcall GateOnListClick(_PARAMS *ptMsg)
{
	struct
	{
		WORD wToken; WORD wPad;
		char szName[256];
	} t;
	int nRow;
	const Unicode *pwszRow;
	GATEGAME *ptGame;
	const char *pszName;

	nRow = D2WinTextBoxGetSelectedNum(sghGameList);
	D2WinClearTextBox(sghGameInfo);
	if (!(nRow == -1))
	{
		if (ptMsg->dwMessage == WM_LBUTTONDOWN && GateRowDoubleClick(nRow))
		{
			GateOnJoin(NULL);
			return FALSE;
		}
		if (D2MCPIsConnected())
		{
			pwszRow = D2WinTextBoxGetSelectedLine(sghGameList);
			if (pwszRow)
			{
				Unicode::unicode2Win(t.szName, pwszRow, sizeof(t.szName));
				do
					gwNextToken++;
				while (!gwNextToken);
				t.wToken = gwNextToken;
				strncpy(sgszInfoName, t.szName, sizeof(sgszInfoName));
				sgnInfoToken = t.wToken;
				D2WinEditBoxSetStringUnicode(sghJoinName, pwszRow);
				D2WinSetKeyFocus(0);
			}
		}
		else if (sghGameInfo)
		{
			ptGame = &sgatGames[nRow];
			D2WinClearTextBox(sghGameInfo);
			if (strlen(ptGame->szDesc))
			{
				D2WinTextBoxAddLineUTF(sghGameInfo, ptGame->szDesc);
				D2WinTextBoxAddLineUTF(sghGameInfo, &gchBlank);
			}
			D2WinTextBoxSetTop(sghGameInfo, 0);
			pszName = ptGame->szName;
			if (pszName)
			{
				D2WinEditBoxSetStringUTF(sghJoinName, pszName);
				D2WinSetKeyFocus(0);
			} }
		return FALSE; }
	return FALSE;
}

void __fastcall GateShowInfo(D2MCPGAMEINFO *ptInfo)
{
	char szLine[256];
	DWORD dwSeconds;
	int nLow;
	int nHigh;
	int i;

	if (!sghGameInfo)
		return;
	D2WinClearTextBox(sghGameInfo);
	if (strlen(ptInfo->szDescription))
	{
		D2WinTextBoxAddLineUTF(sghGameInfo, ptInfo->szDescription);
		D2WinTextBoxAddLineUTF(sghGameInfo, &gchBlank);
	}
	dwSeconds = ptInfo->dwElapsedSeconds;
	sprintf(szLine, "Elapsed Time: %d:%02d:%02d", dwSeconds / 3600, dwSeconds % 3600 / 60, dwSeconds % 60);
	D2WinTextBoxAddLineUTF(sghGameInfo, szLine);
	if (ptInfo->bLevelDifference < 100)
	{
		if (ptInfo->bLevelDifference)
		{
			nLow = (int)ptInfo->bLevel - (int)ptInfo->bLevelDifference;
			if (nLow <= 1)
				nLow = 1;
			nHigh = (int)ptInfo->bLevelDifference + (int)ptInfo->bLevel;
			if (nHigh >= 99)
				nHigh = 99;
			sprintf(szLine, "Level %d to %d", nLow, nHigh);
		}
		else
			sprintf(szLine, "Level %d", ptInfo->bLevel);
		D2WinTextBoxAddLineUTF(sghGameInfo, szLine);
	}
	if (ptInfo->bMaxPlayers > 0 && ptInfo->bMaxPlayers < 8)
	{
		sprintf(szLine, "Up to %d Players", ptInfo->bMaxPlayers);
		D2WinTextBoxAddLineUTF(sghGameInfo, szLine);
	}
	D2WinTextBoxAddLineUTF(sghGameInfo, &gchBlank);
	for (i = 0; i < (int)ptInfo->dwNumPlayers; i++)
	{
		if (!ptInfo->aszPlayerNames[i][0])
			continue;
		D2WinTextBoxAddLineUTF(sghGameInfo, ptInfo->aszPlayerNames[i]);
		switch (ptInfo->awClasses[i])
		{
		case 0:
			sprintf(szLine, "Level %d Amazon", ptInfo->awLevels[i]);
			break;
		case 1:
			sprintf(szLine, "Level %d Sorceress", ptInfo->awLevels[i]);
			break;
		case 2:
			sprintf(szLine, "Level %d Necromancer", ptInfo->awLevels[i]);
			break;
		case 3:
			sprintf(szLine, "Level %d Paladin", ptInfo->awLevels[i]);
			break;
		case 4:
			sprintf(szLine, "Level %d Barbarian", ptInfo->awLevels[i]);
			break;
		case 5:
			sprintf(szLine, "Level %d Druid", ptInfo->awLevels[i]);
			break;
		case 6:
			sprintf(szLine, "Level %d Assassin", ptInfo->awLevels[i]);
			break;
		default:
			sprintf(szLine, "Level %d", ptInfo->awLevels[i]);
			break;
		}
		D2WinTextBoxAddColorLineUTF(sghGameInfo, szLine, 5);
	}
	D2WinTextBoxSetTop(sghGameInfo, 0);
}

void __fastcall GateCloseJoin(void)
{
	D2WinDestroyChild(&sghJoinBckg);
	D2WinDestroyChild(&sghJoinName);
	D2WinDestroyChild(&sghJoinPassword);
	D2WinDestroyChild(&sghGameList);
	D2WinDestroyChild(&sghGameInfo);
	D2WinDestroyChild(&sghJoinOk);
	D2WinDestroyChild(&sghJoinCancel);
	D2WinDestroyChild(&sghJoinText35);
	D2WinDestroyChild(&sghJoinText36);
	D2WinDestroyChild(&sghJoinText37);
	D2WinDestroyChild(&sghJoinText38);
	D2WinSetEscapeButton(gahLobby[10]);
}

void __fastcall GateSetLevelRestriction(void)
{
	if (D2WinButtonIsPressed(sghLevelCheck))
	{
		D2WinChildSetVisible(sghCreate71, FALSE);
		D2WinChildSetVisible(sghCreate82, FALSE);
		D2WinChildSetVisible(sghLevelUp, TRUE);
		D2WinChildSetVisible(sghLevelDown, TRUE);
		D2WinChildSetEnabled(sghCreateLevel, TRUE);
		D2WinChildSetEnabled(sghLevelUp, TRUE);
		D2WinChildSetEnabled(sghLevelDown, TRUE);
		D2WinTextBoxAddColorLineUnicode(sghCreateText62, StrGetStringByIndex(5259), 4, 0);
		D2WinTextBoxAddColorLineUnicode(sghCreateText63, StrGetStringByIndex(5260), 4, 0);
	}
	else
	{
		D2WinChildSetVisible(sghCreate71, TRUE);
		D2WinChildSetVisible(sghCreate82, TRUE);
		D2WinChildSetVisible(sghLevelUp, FALSE);
		D2WinChildSetVisible(sghLevelDown, FALSE);
		D2WinChildSetEnabled(sghCreateLevel, FALSE);
		D2WinChildSetEnabled(sghLevelUp, FALSE);
		D2WinChildSetEnabled(sghLevelDown, FALSE);
		D2WinTextBoxAddColorLineUnicode(sghCreateText62, StrGetStringByIndex(5259), 5, 0);
		D2WinTextBoxAddColorLineUnicode(sghCreateText63, StrGetStringByIndex(5260), 5, 0);
	}
	GateUpdateCreateOk();
}

void __fastcall GateOpenQueue(void)
{
	sghCreateBckg = D2WinCreateChild(&gatControls[22]);
	sghCreateText57 = D2WinCreateChild(&gatControls[151]);
	D2WinTextBoxAddLineUnicode(sghCreateText57, StrGetStringByIndex(5150));
	sghCreateText58 = D2WinCreateChild(&gatControls[152]);
	D2WinTextBoxAddLineUnicode(sghCreateText58, StrGetStringByIndex(10821));
	D2WinTextBoxAddColorLineUTF(sghCreateText58, " ", 0);
	Unicode awszText[200];
	Unicode awszPosition[100];
	char szPosition[100];
	sprintf(szPosition, "%d ", D2MCPGetQueuePosition());
	Unicode::toUnicode(awszPosition, szPosition, 50);
	Unicode::strcpy(awszText, (const Unicode *)StrGetStringByIndex(10824));
	Unicode::strcat(awszText, (const Unicode *)StrGetStringByIndex(3994));
	Unicode awszZero[3];
	char szZero[4];
	wsprintfA(szZero, "%d", 0);
	Unicode::win2Unicode(awszZero, szZero, 2);
	Unicode::strcat(awszText, awszZero);
	Unicode::strcat(awszText, awszPosition);
	D2WinTextBoxAddLineUnicode(sghCreateText58, awszText);
	sghCreateCancel = D2WinCreateChild(&gatControls[154]);
	D2WinSetEscapeButton(sghCreateCancel);
	sghCreateOk = D2WinCreateChild(&gatControls[155]);
	ChatDlgShowNames(FALSE);
}

BOOL __stdcall GateOnQueueTimer(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	GateOpenQueue();
	return TRUE;
}

void __fastcall GateOpenCreate(void)
{
	int nSteps;
	int dwValue;
	int nDifficulty;
	BOOL fExpansion;
	BOOL fDifficulty;

	if (ChatDlgRealmLost() == -1)
	{
		ChatDlgOkBox(StrGetStringByIndex(5139), NULL);
		return;
	}
	if (D2MCPGetQueueReply())
	{
		GateOpenQueue();
		return;
	}
	gptParams->bDifficulty = 0;
	sghCreateBckg = D2WinCreateChild(&gatControls[61]);
	sghCreateText57 = D2WinCreateChild(&gatControls[62]);
	D2WinTextBoxAddLineUnicode(sghCreateText57, StrGetStringByIndex(5150));
	sghCreateText58 = D2WinCreateChild(&gatControls[63]);
	D2WinTextBoxAddLineUnicode(sghCreateText58, StrGetStringByIndex(5274));
	sghCreateText59 = D2WinCreateChild(&gatControls[64]);
	D2WinTextBoxAddLineUnicode(sghCreateText59, StrGetStringByIndex(5256));
	sghCreateText60 = D2WinCreateChild(&gatControls[65]);
	D2WinTextBoxAddLineUnicode(sghCreateText60, StrGetStringByIndex(5257));
	if (D2MCPIsConnected())
	{
		sghCreateText61 = D2WinCreateChild(&gatControls[66]);
		D2WinTextBoxAddLineUnicode(sghCreateText61, StrGetStringByIndex(5258));
	}
	sghCreateOk = D2WinCreateChild(&gatControls[74]);
	sghCreateCancel = D2WinCreateChild(&gatControls[97]);
	D2WinSetEscapeButton(sghCreateCancel);
	sghCreateName = D2WinCreateChild(&gatControls[69]);
	D2WinEditBoxSetMaxLength(sghCreateName, 16);
	D2WinEditBoxSetKeyProc(sghCreateName, GateGameNameKey);
	D2WinEditBoxSetKeyPostProc(sghCreateName, GateCreateNamePost);
	sghCreatePassword = D2WinCreateChild(&gatControls[70]);
	D2WinEditBoxSetMaxLength(sghCreatePassword, 16);
	D2WinEditBoxSetKeyProc(sghCreatePassword, GatePasswordKey);
	sghCreateDesc = D2WinCreateChild(&gatControls[71]);
	D2WinEditBoxSetMaxLength(sghCreateDesc, 32);
	D2WinEditBoxSetKeyProc(sghCreateDesc, GateDescKey);
	sprintf(sgszLevelDiff, "%d", 4);
	sprintf(sgszMaxPlayers, "%d", 4);
	if (D2MCPIsConnected())
	{
		sghCreatePlayers = D2WinCreateChild(&gatControls[72]);
		D2WinEditBoxSetStringUTF(sghCreatePlayers, sgszMaxPlayers);
		D2WinEditBoxSetMaxLength(sghCreatePlayers, 3);
		D2WinEditBoxSetKeyProc(sghCreatePlayers, D2WinEditBoxNumericCallback);
		D2WinEditBoxSetKeyPostProc(sghCreatePlayers, GatePlayersPost);
		sghLevelCheck = D2WinCreateChild(&gatControls[75]);
		D2WinButtonSetPressed(sghLevelCheck, TRUE);
		sghCreate71 = D2WinCreateChild(&gatControls[76]);
		sghCreateLevel = D2WinCreateChild(&gatControls[73]);
		D2WinEditBoxSetStringUTF(sghCreateLevel, sgszLevelDiff);
		D2WinEditBoxSetMaxLength(sghCreateLevel, 3);
		D2WinEditBoxSetKeyProc(sghCreateLevel, D2WinEditBoxNumericCallback);
		D2WinEditBoxSetKeyPostProc(sghCreateLevel, GateLevelPost);
		D2WinChildSetEnabled(sghCreateLevel, FALSE);
		sghCreateText62 = D2WinCreateChild(&gatControls[67]);
		D2WinTextBoxAddColorLineUnicode(sghCreateText62, StrGetStringByIndex(5259), 5, 0);
		sghCreateText63 = D2WinCreateChild(&gatControls[68]);
		D2WinTextBoxAddColorLineUnicode(sghCreateText63, StrGetStringByIndex(5260), 5, 0);
		sghPlayersUp = D2WinCreateChild(&gatControls[83]);
		sghPlayersDown = D2WinCreateChild(&gatControls[84]);
		sghLevelUp = D2WinCreateChild(&gatControls[85]);
		sghLevelDown = D2WinCreateChild(&gatControls[86]);
		sghCreate82 = D2WinCreateChild(&gatControls[87]);
		D2WinButtonSetFirstCel(sghPlayersDown, 2);
		D2WinButtonSetFirstCel(sghLevelDown, 2);
		D2WinChildSetVisible(sghCreate82, TRUE);
		D2WinChildSetEnabled(sghCreate82, FALSE);
		D2WinChildSetVisible(sghLevelUp, FALSE);
		D2WinChildSetVisible(sghLevelDown, FALSE);
		D2WinChildSetEnabled(sghLevelUp, FALSE);
		D2WinChildSetEnabled(sghLevelDown, FALSE);
		D2WinEditBoxSetTabNext(sghCreateName, sghCreatePassword);
		D2WinEditBoxSetTabNext(sghCreatePassword, sghCreateDesc);
		D2WinEditBoxSetTabNext(sghCreateDesc, sghCreatePlayers);
		D2WinEditBoxSetTabNext(sghCreatePlayers, sghCreateLevel);
		D2WinEditBoxSetTabNext(sghCreateLevel, sghCreateName);
		dwValue = 4;
		if (!SRegLoadValue("Diablo II", "LVL_REST", 0, (DWORD *)&dwValue))
			SRegSaveValue("Diablo II", "LVL_REST", 0, dwValue);
		else
		{
			char szLevel[2] = "4";

			if (dwValue == 666)
				D2WinButtonSetPressed(sghLevelCheck, FALSE);
			else
			{
				sprintf(szLevel, "%d", dwValue);
				D2WinEditBoxSetStringUTF(sghCreateLevel, szLevel);
				D2WinButtonSetPressed(sghLevelCheck, TRUE);
			}
			GateSetLevelRestriction();
		}
		dwValue = 4;
		if (!SRegLoadValue("Diablo II", "MAX_PLAYER", 0, (DWORD *)&dwValue))
			SRegSaveValue("Diablo II", "MAX_PLAYER", 0, dwValue);
		{
			char szPlayers[2] = "4";

			if (dwValue < 9 && dwValue > 0)
			{
				sprintf(szPlayers, "%d", dwValue);
				D2WinEditBoxSetStringUTF(sghCreatePlayers, szPlayers);
			}
		}
	}
	else
	{
		D2WinEditBoxSetTabNext(sghCreateName, sghCreatePassword);
		D2WinEditBoxSetTabNext(sghCreatePassword, sghCreateDesc);
		D2WinEditBoxSetTabNext(sghCreateDesc, sghCreateName);
		sghCreateText61 = D2WinCreateChild(&gatControls[66]);
		D2WinTextBoxAddColorLineUnicode(sghCreateText61, StrGetStringByIndex(5258), 5, 0);
		sghCreateText62 = D2WinCreateChild(&gatControls[67]);
		D2WinTextBoxAddColorLineUnicode(sghCreateText62, StrGetStringByIndex(5259), 5, 0);
		sghCreateText63 = D2WinCreateChild(&gatControls[68]);
		D2WinTextBoxAddColorLineUnicode(sghCreateText63, StrGetStringByIndex(5260), 5, 0);
		sghCreate71 = D2WinCreateChild(&gatControls[76]);
		D2WinChildSetVisible(sghCreate71, TRUE);
		sghCreate82 = D2WinCreateChild(&gatControls[87]);
		D2WinChildSetVisible(sghCreate82, TRUE);
		D2WinChildSetEnabled(sghCreate82, FALSE);
		sghCreate83 = D2WinCreateChild(&gatControls[88]);
		D2WinChildSetVisible(sghCreate83, TRUE);
		sghCreate84 = D2WinCreateChild(&gatControls[89]);
		D2WinChildSetVisible(sghCreate84, TRUE);
		D2WinChildSetEnabled(sghCreate84, FALSE);
	}
	nDifficulty = 0;
	if (!SRegLoadValue("Diablo II", "DIFF_LEVEL", 0, (DWORD *)&nDifficulty))
		SRegSaveValue("Diablo II", "DIFF_LEVEL", 0, 0);
	fDifficulty = FALSE;
	nSteps = (gptParams->wCharFlags >> 8) & 31;
	sghHell = D2WinCreateChild(&gatControls[79]);
	sghHellText = D2WinCreateChild(&gatControls[82]);
	sghNightmare = D2WinCreateChild(&gatControls[78]);
	sghNightmareText = D2WinCreateChild(&gatControls[81]);
	fExpansion = gptParams->wCharFlags & 32;
	if ((!fExpansion && nSteps >= 8) || nSteps >= 10)
	{
		D2WinTextBoxAddColorLineUnicode(sghHellText, StrGetStringByIndex(10016), 4, 0);
		if (nDifficulty == 2)
		{
			D2WinButtonSetPressed(sghHell, TRUE);
			sgnDifficulty = 2;
			fDifficulty = TRUE;
			gptParams->bDifficulty = 2;
		}
	}
	else
	{
		D2WinTextBoxAddColorLineUnicode(sghHellText, StrGetStringByIndex(10016), 5, 0);
		ChatDlgGreyRadio(sghHell);
	}
	if ((!fExpansion && nSteps >= 4) || nSteps >= 5)
	{
		D2WinTextBoxAddColorLineUnicode(sghNightmareText, StrGetStringByIndex(10017), 4, 0);
		if (nDifficulty == 1)
		{
			D2WinButtonSetPressed(sghNightmare, TRUE);
			sgnDifficulty = 1;
			fDifficulty = TRUE;
			gptParams->bDifficulty = 1;
		}
	}
	else
	{
		D2WinTextBoxAddColorLineUnicode(sghNightmareText, StrGetStringByIndex(10017), 5, 0);
		ChatDlgGreyRadio(sghNightmare);
	}
	sghNormalText = D2WinCreateChild(&gatControls[80]);
	D2WinTextBoxAddColorLineUnicode(sghNormalText, StrGetStringByIndex(10018), 4, 0);
	sghNormal = D2WinCreateChild(&gatControls[77]);
	if (!fDifficulty)
	{
		D2WinButtonSetPressed(sghNormal, TRUE);
		sgnDifficulty = 0;
	}
	D2WinSetKeyFocus(sghCreateName);
	if (D2MCPIsConnected())
		GateOnLevelCheck(NULL);
}

void __fastcall GateCloseCreate(void)
{
	D2WinDestroyChild(&sghCreateBckg);
	D2WinDestroyChild(&sghCreateText57);
	D2WinDestroyChild(&sghCreateText58);
	D2WinDestroyChild(&sghCreateText59);
	D2WinDestroyChild(&sghCreateText60);
	D2WinDestroyChild(&sghCreateText61);
	D2WinDestroyChild(&sghCreateText62);
	D2WinDestroyChild(&sghCreateText63);
	D2WinDestroyChild(&sghCreateName);
	D2WinDestroyChild(&sghCreatePassword);
	D2WinDestroyChild(&sghCreateDesc);
	D2WinDestroyChild(&sghCreatePlayers);
	D2WinDestroyChild(&sghCreateLevel);
	D2WinDestroyChild(&sghCreateOk);
	D2WinDestroyChild(&sghCreateCancel);
	D2WinDestroyChild(&sghLevelCheck);
	D2WinDestroyChild(&sghNormal);
	D2WinDestroyChild(&sghNightmare);
	D2WinDestroyChild(&sghHell);
	D2WinDestroyChild(&sghNormalText);
	D2WinDestroyChild(&sghNightmareText);
	D2WinDestroyChild(&sghHellText);
	D2WinDestroyChild(&sghCreate71);
	D2WinDestroyChild(&sghPlayersUp);
	D2WinDestroyChild(&sghPlayersDown);
	D2WinDestroyChild(&sghLevelUp);
	D2WinDestroyChild(&sghLevelDown);
	D2WinDestroyChild(&sghCreate82);
	D2WinDestroyChild(&sghCreate83);
	D2WinDestroyChild(&sghCreate84);
	D2WinSetEscapeButton(gahLobby[10]);
	ChatDlgFocusChat();
}

BOOL __stdcall GateOnLevelCheck(_PARAMS *ptMsg)
{
	if (D2WinButtonIsPressed(sghLevelCheck))
	{
		D2WinChildSetVisible(sghCreate71, FALSE);
		D2WinChildSetVisible(sghCreate82, FALSE);
		D2WinChildSetVisible(sghLevelUp, TRUE);
		D2WinChildSetVisible(sghLevelDown, TRUE);
		D2WinChildSetEnabled(sghCreateLevel, TRUE);
		D2WinChildSetEnabled(sghLevelUp, TRUE);
		D2WinChildSetEnabled(sghLevelDown, TRUE);
		D2WinTextBoxAddColorLineUnicode(sghCreateText62, StrGetStringByIndex(5259), 4, 0);
		D2WinTextBoxAddColorLineUnicode(sghCreateText63, StrGetStringByIndex(5260), 4, 0);
	}
	else
	{
		D2WinChildSetVisible(sghCreate71, TRUE);
		D2WinChildSetVisible(sghCreate82, TRUE);
		D2WinChildSetVisible(sghLevelUp, FALSE);
		D2WinChildSetVisible(sghLevelDown, FALSE);
		D2WinChildSetEnabled(sghCreateLevel, FALSE);
		D2WinChildSetEnabled(sghLevelUp, FALSE);
		D2WinChildSetEnabled(sghLevelDown, FALSE);
		D2WinTextBoxAddColorLineUnicode(sghCreateText62, StrGetStringByIndex(5259), 5, 0);
		D2WinTextBoxAddColorLineUnicode(sghCreateText63, StrGetStringByIndex(5260), 5, 0);
	}
	GateUpdateCreateOk();
	return TRUE;
}

BOOL __stdcall GateOnPlayersUp(_PARAMS *ptMsg)
{
	char szValue[5];
	const Unicode *pwszValue;
	int nValue;

	pwszValue = D2WinEditBoxGetString(sghCreatePlayers);
	Unicode::toUtf(szValue, pwszValue, 5);
	nValue = atoi(szValue);
	if (nValue < MAX_PLAYERS)
		nValue++;
	sprintf(sgszMaxPlayers, "%d", nValue);
	D2WinEditBoxSetStringUTF(sghCreatePlayers, sgszMaxPlayers);
	return TRUE;
}

BOOL __stdcall GateOnPlayersDown(_PARAMS *ptMsg)
{
	char szValue[5];
	const Unicode *pwszValue;
	int nValue;

	pwszValue = D2WinEditBoxGetString(sghCreatePlayers);
	Unicode::toUtf(szValue, pwszValue, 5);
	nValue = atoi(szValue);
	if (nValue > 1)
		nValue--;
	sprintf(sgszMaxPlayers, "%d", nValue);
	D2WinEditBoxSetStringUTF(sghCreatePlayers, sgszMaxPlayers);
	return TRUE;
}

BOOL __stdcall GateOnLevelUp(_PARAMS *ptMsg)
{
	char szValue[5];
	const Unicode *pwszValue;
	int nValue;

	pwszValue = D2WinEditBoxGetString(sghCreateLevel);
	Unicode::toUtf(szValue, pwszValue, 5);
	nValue = atoi(szValue);
	if (nValue < MAX_LEVEL_DIFF)
		nValue++;
	sprintf(sgszLevelDiff, "%d", nValue);
	D2WinEditBoxSetStringUTF(sghCreateLevel, sgszLevelDiff);
	return TRUE;
}

BOOL __stdcall GateOnLevelDown(_PARAMS *ptMsg)
{
	char szValue[5];
	const Unicode *pwszValue;
	int nValue;

	pwszValue = D2WinEditBoxGetString(sghCreateLevel);
	Unicode::toUtf(szValue, pwszValue, 5);
	nValue = atoi(szValue);
	if (nValue > 0)
		nValue--;
	sprintf(sgszLevelDiff, "%d", nValue);
	D2WinEditBoxSetStringUTF(sghCreateLevel, sgszLevelDiff);
	return TRUE;
}

static BOOL __stdcall GateGameNameKey(void *hEditBox, int nPos, char *pchKey)
{
	char chKey;

	chKey = *pchKey;
	switch (chKey)
	{
	case ' ':
	case '\'':
	case '-':
	case '_':
		return TRUE;
	}
	if (chKey >= '0' && chKey <= '9')
		return TRUE;
	if (chKey >= 'A' && chKey <= 'Z')
		return TRUE;
	if (chKey >= 'a' && chKey <= 'z')
		return TRUE;
	return FALSE;
}

static BOOL __stdcall GateDescKey(void *hEditBox, int nPos, char *pchKey)
{
	char chKey;

	chKey = *pchKey;
	if (chKey >= ' ' && (int)chKey < 128)
		return TRUE;
	return FALSE;
}

static BOOL __stdcall GatePasswordKey(void *hEditBox, int nPos, char *pchKey)
{
	char chKey;

	chKey = *pchKey;
	if (chKey >= ' ' && (int)chKey < 128)
		return TRUE;
	return FALSE;
}

static BOOL __stdcall GateCreateNamePost(_PARAMS *ptMsg)
{
	GateUpdateCreateOk();
	return TRUE;
}

static BOOL __stdcall GatePlayersPost(_PARAMS *ptMsg)
{
	GateUpdateCreateOk();
	return TRUE;
}

static BOOL __stdcall GateLevelPost(_PARAMS *ptMsg)
{
	GateUpdateCreateOk();
	return TRUE;
}

static void __fastcall GateUpdateCreateOk(void)
{
	struct
	{
		BOOL fName;
		char szText[256];
	} t;
	BOOL fPlayers;
	BOOL fLevel;
	const Unicode *pwszText;
	int nLength;
	int nValue;

	t.fName = FALSE;
	fPlayers = FALSE;
	fLevel = FALSE;
	pwszText = D2WinEditBoxGetString(sghCreateName);
	if (pwszText)
	{
		Unicode::unicode2Win(t.szText, pwszText, 16);
		nLength = strlen(t.szText);
		if (t.szText[0] != ' ' && nLength >= 1 && t.szText[nLength - 1] != ' ')
			t.fName = TRUE;
	}
	if (D2MCPIsConnected())
	{
		pwszText = D2WinEditBoxGetString(sghCreatePlayers);
		if (pwszText)
		{
			Unicode::unicode2Win(t.szText, pwszText, 3);
			if (strlen(t.szText))
			{
				fPlayers = TRUE;
				nValue = atoi(t.szText);
				if (nValue < 1 || nValue > MAX_PLAYERS)
				{
					if (nValue <= 1)
						nValue = 1;
					else if (nValue >= MAX_PLAYERS)
						nValue = MAX_PLAYERS;
					sprintf(t.szText, "%d", nValue);
					D2WinEditBoxSetStringUTF(sghCreatePlayers, t.szText);
				}
			}
		}
		if (D2WinButtonIsPressed(sghLevelCheck))
		{
			pwszText = D2WinEditBoxGetString(sghCreateLevel);
			Unicode::unicode2Win(t.szText, pwszText, 3);
			if (strlen(t.szText) && atoi(t.szText) >= 0)
				fLevel = TRUE;
		}
		else
			fLevel = TRUE;
	}
	else
	{
		fPlayers = TRUE;
		fLevel = TRUE;
	}
	D2WinChildSetEnabled(sghCreateOk, t.fName && fPlayers && fLevel);
}

BOOL __stdcall GateCreateIdle(DWORD dwPass)
{
	DWORD dwResult;

	if (gptComInt->pfnGet1C(&dwResult))
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall GateQueueIdle(DWORD dwPass)
{
	D2MCPPoll();
	if (D2MCPGetQueueReply() || D2MCPGetGameId() || D2MCPGetStatus() || sgfQueueCancel)
		D2WinQuitLoop();
	return TRUE;
}

BOOL __stdcall GateOnQueueCancel(_PARAMS *ptMsg)
{
	ChatDlgResetLobbyButtons();
	ChatDlgCancelQueue();
	GateCloseCreate();
	return TRUE;
}

BOOL __stdcall GateOnCreate(_PARAMS *ptMsg)
{
	struct
	{
		union
		{
			DWORD dwResult;
			char szValue[5];
		};
		char szNumber[8];
		D2MCPGAMECREATE tCreate;
		char szName[256];
		char szStat[512];
	} t;
	const Unicode *pwszName;
	const Unicode *pwszPassword;
	const Unicode *pwszDesc;
	const Unicode *pwszValue;
	BOOL fHardcore;
	BOOL fExpansion;

	if (!D2WinChildGetEnabled(sghCreateOk))
		return FALSE;
	pwszName = D2WinEditBoxGetString(sghCreateName);
	if (!pwszName)
		return TRUE;
	Unicode::unicode2Win(t.szName, pwszName, 255);
	if (strlen(t.szName) < 1)
		return FALSE;
	pwszPassword = D2WinEditBoxGetString(sghCreatePassword);
	pwszDesc = D2WinEditBoxGetString(sghCreateDesc);
	if (D2MCPIsConnected())
	{
		t.dwResult = (DWORD)D2WinEditBoxGetString(sghCreatePlayers);
		t.tCreate.field_44 = 1;
		if (D2WinButtonIsPressed(sghLevelCheck))
		{
			pwszValue = D2WinEditBoxGetString(sghCreateLevel);
			Unicode::unicode2Win(t.szNumber, pwszValue, 3);
			t.tCreate.bLevelDifference = (BYTE)atoi(t.szNumber);
		}
		else
			t.tCreate.bLevelDifference = 255;
		Unicode::unicode2Win(t.szNumber, (const Unicode *)t.dwResult, 3);
		t.tCreate.bMaxPlayers = (BYTE)atoi(t.szNumber);
	}
	Unicode::unicode2Win(t.tCreate.szGameName, pwszName, 16);
	Unicode::unicode2Win(t.tCreate.szPassword, pwszPassword, 16);
	Unicode::unicode2Win(t.tCreate.szDescription, pwszDesc, 32);
	t.tCreate.dwFlags = 0;
	(void)FogStringCapitalize(t.tCreate.szGameName);
	(void)FogStringCapitalize(t.tCreate.szPassword);
	t.tCreate.dwFlags = (t.tCreate.dwFlags & ~28672) | (sgnDifficulty << 12);
	if (strlen(t.tCreate.szGameName) < 1)
		return FALSE;
	if (!D2MCPIsConnected())
	{
		fHardcore = gptParams->wCharFlags & 4;
		fExpansion = gptParams->wCharFlags & 32;
		if (fHardcore)
			gptParams->dwGameFlags |= 2048;
		if (fExpansion)
			gptParams->dwGameFlags |= 1048576;
		t.szStat[0] = (char)((fHardcore ? 3 : 0) + sgnDifficulty + '1');
		SStrCopy(&t.szStat[1], t.tCreate.szDescription, 2147483647);
		gptComInt->pfnSend1C(t.tCreate.szGameName, t.tCreate.szPassword, t.szStat);
		ChatDlgMessageBoxCancel(StrGetStringByIndex(5243), NULL);
		D2WinLoop(GateCreateIdle);
		ChatDlgDestroyPanelChildren();
		gptComInt->pfnGet1C(&t.dwResult);
		if (!t.dwResult)
		{
			ChatDlgMessageBoxCancel(StrGetStringByIndex(5138), NULL);
			return TRUE;
		}
	}
	else
	{
		pwszValue = D2WinEditBoxGetString(sghCreatePlayers);
		Unicode::toUtf(t.szValue, pwszValue, 5);
		SRegSaveValue("Diablo II", "MAX_PLAYER", 0, atoi(t.szValue));
		SRegSaveValue("Diablo II", "DIFF_LEVEL", 0, sgnDifficulty);
		if (!D2WinButtonIsPressed(sghLevelCheck))
			SRegSaveValue("Diablo II", "LVL_REST", 0, 666);
		else
		{
			pwszValue = D2WinEditBoxGetString(sghCreateLevel);
			Unicode::toUtf(t.szValue, pwszValue, 5);
			SRegSaveValue("Diablo II", "LVL_REST", 0, atoi(t.szValue));
		}
	}
	ChatDlgCreateGame(&t.tCreate, SafesockGetLocalAddress());
	if (!D2MCPIsConnected())
	{
		ChatDlgMessageBoxCancel(StrGetStringByIndex(5243), NULL);
		GateCloseCreate();
		return TRUE;
	}
	sgfQueueCancel = FALSE;
	ChatDlgMessageBoxCancel(StrGetStringByIndex(5243), GateOnQueueBoxCancel);
	D2WinLoop(GateQueueIdle);
	ChatDlgDestroyPanelChildren();
	if (sgfQueueCancel)
		ChatDlgCancelQueue();
	GateCloseCreate();
	if (D2MCPGetQueueReply())
		GateOpenQueue();
	return TRUE;
}

static BOOL __stdcall GateOnQueueBoxCancel(_PARAMS *ptMsg)
{
	sgfQueueCancel = TRUE;
	return TRUE;
}

int __fastcall GateFindGame(const char *pszName, const char *pszPassword, GATEGAME *ptGame)
{
	char *pszList;
	const char *pszText;
	int nCount;

	pszList = (char *)gptComInt->pfnRequest09(pszName, pszPassword);
	if (pszList) {
		nCount = *(int *)pszList;
		if (nCount < 1)
			return 0;
		pszList += 4 + 12;
		ptGame->wId = 1;
		ptGame->dwAddress = *(DWORD *)pszList;
		pszList += 20;
		strcpy(ptGame->szName, pszList);
		pszText = GateNextString(pszList);
		pszText = GateNextString(pszText);
		if (GateLevelTooHigh(pszText))
			return 0;
		strcpy(ptGame->szDesc, pszText);
		GateNextString(pszText);
		return nCount; }
	return 0;
}

BOOL __stdcall GateOnJoin(_PARAMS *ptMsg)
{
	GATEGAME tGame;
	char szName[256];
	char szPassword[256];
	const Unicode *pwszName;
	const Unicode *pwszPassword;
	int i;

	if (!D2WinChildGetEnabled(sghJoinOk))
		return FALSE;
	pwszName = D2WinEditBoxGetString(sghJoinName);
	pwszPassword = D2WinEditBoxGetString(sghJoinPassword);
	if (!pwszName)
		return FALSE;
	Unicode::unicode2Win(szName, pwszName, sizeof(szName));
	Unicode::unicode2Win(szPassword, pwszPassword, sizeof(szPassword));
	(void)FogStringCapitalize(szName);
	(void)FogStringCapitalize(szPassword);
	if (D2MCPIsConnected())
	{
		ChatDlgJoinGame(0, szName, szPassword, NULL);
		GateCloseJoin();
		ChatDlgMessageBoxCancel(StrGetStringByIndex(5243), NULL);
		return TRUE;
	}
	for (i = 0; i < sgnGames; i++)
	{
		if (!strcmp(sgatShown[i].szName, szName))
		{
			ChatDlgJoinGame(sgatShown[i].wId, szName, szPassword, SafesockAddressToString(sgatShown[i].dwAddress));
			GateCloseJoin();
			ChatDlgMessageBoxCancel(StrGetStringByIndex(5243), NULL);
			return TRUE;
		}
	}
	if (GateFindGame(szName, szPassword, &tGame))
	{
		if (!(strcmp(tGame.szName, szName))) {
			ChatDlgJoinGame(tGame.wId, szName, szPassword, SafesockAddressToString(tGame.dwAddress));
			GateCloseJoin();
			ChatDlgMessageBoxCancel(StrGetStringByIndex(5243), NULL);
			return TRUE; }
		return FALSE;
	}
	ChatDlgMessageBox(StrGetStringByIndex(5137), NULL);
	return FALSE;
}

BOOL __stdcall GateOnJoinButton(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	gnRequest = REQUEST_GAMEINFO;
	GateOpenJoin();
	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	return TRUE;
}

BOOL __stdcall GateOnCreateButton(_PARAMS *ptMsg)
{
	ChatDlgClearPanels();
	GateOpenCreate();
	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	return TRUE;
}

BOOL __stdcall GateOnColumn(_PARAMS *ptMsg)
{
	return TRUE;
}

BOOL __stdcall GateOnNormal(_PARAMS *ptMsg)
{
	D2WinButtonSetPressed(sghNormal, TRUE);
	D2WinButtonSetPressed(sghNightmare, FALSE);
	D2WinButtonSetPressed(sghHell, FALSE);
	sgnDifficulty = 0;
	gptParams->bDifficulty = 0;
	return TRUE;
}

BOOL __stdcall GateOnNightmare(_PARAMS *ptMsg)
{
	D2WinButtonSetPressed(sghNormal, FALSE);
	D2WinButtonSetPressed(sghNightmare, TRUE);
	D2WinButtonSetPressed(sghHell, FALSE);
	sgnDifficulty = 1;
	gptParams->bDifficulty = 1;
	return TRUE;
}

BOOL __stdcall GateOnHell(_PARAMS *ptMsg)
{
	D2WinButtonSetPressed(sghNormal, FALSE);
	D2WinButtonSetPressed(sghNightmare, FALSE);
	D2WinButtonSetPressed(sghHell, TRUE);
	sgnDifficulty = 2;
	gptParams->bDifficulty = 2;
	return TRUE;
}

void __fastcall GateShowMyProfile(const char *pszCharName, BOOL fHardcore, BOOL fExpansion)
{
	GATEPROFILE t;
	const char *pszAccount;

	pszAccount = (const char *)gptParams->abAccountLogin;
	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	if (!ChatDlgGetProfile(pszAccount, t.szSex, t.szAge, t.szLocation, t.szDescription))
		return;
	ChatDlgClearPanels();
	sgnPanel = 2;
	sghMyProfileBckg = D2WinCreateChild(&gatControls[126]);
	sghMyProfileAccount = D2WinCreateChild(&gatControls[127]);
	D2WinTextBoxAddLineUTF(sghMyProfileAccount, pszAccount);
	sghMyProfileSex = D2WinCreateChild(&gatControls[128]);
	D2WinEditBoxSetStringUTF(sghMyProfileSex, t.szSex);
	D2WinEditBoxSetMaxLength(sghMyProfileSex, 8);
	sghMyProfileAge = D2WinCreateChild(&gatControls[129]);
	D2WinEditBoxSetStringUTF(sghMyProfileAge, t.szAge);
	D2WinEditBoxSetMaxLength(sghMyProfileAge, 4);
	D2WinEditBoxSetKeyProc(sghMyProfileAge, D2WinEditBoxNumericCallback);
	sghMyProfileLocation = D2WinCreateChild(&gatControls[130]);
	D2WinEditBoxSetStringUTF(sghMyProfileLocation, t.szLocation);
	D2WinEditBoxSetMaxLength(sghMyProfileLocation, 40);
	sghMyProfileDescription = D2WinCreateChild(&gatControls[131]);
	D2WinEditBoxSetStringUTF(sghMyProfileDescription, t.szDescription);
	D2WinEditBoxSetMaxLength(sghMyProfileDescription, 200);
	sghMyProfileCancel = D2WinCreateChild(&gatControls[143]);
	D2WinSetEscapeButton(sghMyProfileCancel);
	sghPanelOk = D2WinCreateChild(&gatControls[144]);
	if (!gfOpenBattleNet)
		sghPanelLadder = D2WinCreateChild(&gatControls[145]);
	sghPanelText131 = D2WinCreateChild(&gatControls[138]);
	D2WinTextBoxAddLineUnicode(sghPanelText131, StrGetStringByIndex(5267));
	sghPanelText132 = D2WinCreateChild(&gatControls[139]);
	D2WinTextBoxAddLineUnicode(sghPanelText132, StrGetStringByIndex(5268));
	sghPanelText133 = D2WinCreateChild(&gatControls[140]);
	D2WinTextBoxAddLineUnicode(sghPanelText133, StrGetStringByIndex(5269));
	sghPanelText134 = D2WinCreateChild(&gatControls[141]);
	D2WinTextBoxAddLineUnicode(sghPanelText134, StrGetStringByIndex(5270));
	sghPanelText135 = D2WinCreateChild(&gatControls[142]);
	D2WinTextBoxAddLineUnicode(sghPanelText135, StrGetStringByIndex(5271));
	sghPanelText138 = D2WinCreateChild(&gatControls[146]);
	D2WinTextBoxAddLineUnicode(sghPanelText138, StrGetStringByIndex(5266));
	D2WinEditBoxSetTabNext(sghMyProfileDescription, sghMyProfileSex);
	D2WinEditBoxSetTabNext(sghMyProfileSex, sghMyProfileAge);
	D2WinEditBoxSetTabNext(sghMyProfileAge, sghMyProfileLocation);
	D2WinEditBoxSetTabNext(sghMyProfileLocation, sghMyProfileDescription);
	if (!t.szSex[0] && !t.szAge[0] && !t.szLocation[0] && !t.szDescription[0])
		D2WinSetKeyFocus(sghMyProfileSex);
	else
	{
		D2WinSetKeyFocus(sghMyProfileDescription);
		D2WinEditBoxSelectAll(sghMyProfileDescription);
	}
	strcpy(sgszProfileCharName, pszCharName);
	sgfProfileHardcore = fHardcore;
	sgfProfileExpansion = fExpansion;
}

void __fastcall GateShowProfile(const char *pszName, const char *pszCharName, BOOL fHardcore, BOOL fExpansion)
{
	GATEPROFILE tProfile;
	char *pszLine;
	const char *pszAccount;

	pszAccount = ChatDlgGetAccountName(pszName);
	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	if (!ChatDlgGetProfile(pszAccount, tProfile.szSex, tProfile.szAge, tProfile.szLocation, tProfile.szDescription))
		return;
	ChatDlgClearPanels();
	sgnPanel = 1;
	sghProfileBckg = D2WinCreateChild(&gatControls[132]);
	sghProfileAccount = D2WinCreateChild(&gatControls[133]);
	D2WinTextBoxAddLineUTF(sghProfileAccount, pszAccount);
	sghProfileSex = D2WinCreateChild(&gatControls[134]);
	D2WinTextBoxAddLineUTF(sghProfileSex, tProfile.szSex);
	sghProfileAge = D2WinCreateChild(&gatControls[135]);
	D2WinTextBoxAddLineUTF(sghProfileAge, tProfile.szAge);
	sghProfileLocation = D2WinCreateChild(&gatControls[136]);
	D2WinTextBoxAddLineUTF(sghProfileLocation, tProfile.szLocation);
	sghProfileDescription = D2WinCreateChild(&gatControls[137]);
	char szDelim[] = "\r\n";
	for (pszLine = strtok(tProfile.szDescription, szDelim); pszLine; pszLine = strtok(NULL, szDelim))
		D2WinTextBoxAddLineUTF(sghProfileDescription, pszLine);
	sghPanelOk = D2WinCreateChild(&gatControls[144]);
	D2WinSetEscapeButton(sghPanelOk);
	if (!gfOpenBattleNet)
		sghPanelLadder = D2WinCreateChild(&gatControls[145]);
	sghPanelText131 = D2WinCreateChild(&gatControls[138]);
	D2WinTextBoxAddLineUnicode(sghPanelText131, StrGetStringByIndex(5267));
	sghPanelText132 = D2WinCreateChild(&gatControls[139]);
	D2WinTextBoxAddLineUnicode(sghPanelText132, StrGetStringByIndex(5268));
	sghPanelText133 = D2WinCreateChild(&gatControls[140]);
	D2WinTextBoxAddLineUnicode(sghPanelText133, StrGetStringByIndex(5269));
	sghPanelText134 = D2WinCreateChild(&gatControls[141]);
	D2WinTextBoxAddLineUnicode(sghPanelText134, StrGetStringByIndex(5270));
	sghPanelText135 = D2WinCreateChild(&gatControls[142]);
	D2WinTextBoxAddLineUnicode(sghPanelText135, StrGetStringByIndex(5271));
	sghPanelText138 = D2WinCreateChild(&gatControls[146]);
	D2WinTextBoxAddLineUnicode(sghPanelText138, StrGetStringByIndex(5266));
	ChatDlgFocusChat();
	strcpy(sgszProfileCharName, pszCharName);
	sgfProfileHardcore = fHardcore;
	sgfProfileExpansion = fExpansion;
}

void __fastcall GateClosePanel(void)
{
	if (sgnPanel)
	{
		if (sgnPanel == 1)
		{
			D2WinDestroyChild(&sghProfileBckg);
			D2WinDestroyChild(&sghProfileAccount);
			D2WinDestroyChild(&sghProfileSex);
			D2WinDestroyChild(&sghProfileAge);
			D2WinDestroyChild(&sghProfileLocation);
			D2WinDestroyChild(&sghProfileDescription);
		}
		else
		{
			D2WinDestroyChild(&sghMyProfileBckg);
			D2WinDestroyChild(&sghMyProfileAccount);
			D2WinDestroyChild(&sghMyProfileSex);
			D2WinDestroyChild(&sghMyProfileAge);
			D2WinDestroyChild(&sghMyProfileLocation);
			D2WinDestroyChild(&sghMyProfileDescription);
			D2WinDestroyChild(&sghMyProfileCancel);
		}
		sgnPanel = 0;
		D2WinDestroyChild(&sghPanelText131);
		D2WinDestroyChild(&sghPanelText132);
		D2WinDestroyChild(&sghPanelText133);
		D2WinDestroyChild(&sghPanelText134);
		D2WinDestroyChild(&sghPanelText135);
		D2WinDestroyChild(&sghPanelOk);
		D2WinDestroyChild(&sghPanelLadder);
		D2WinDestroyChild(&sghPanelText138);
	}
	D2WinSetEscapeButton(gahLobby[10]);
	ChatDlgFocusChat();
}

BOOL __stdcall GateOnPanelLadder(_PARAMS *ptMsg)
{
	GateClosePanel();
	if (sgfProfileExpansion)
	{
		if (sgfProfileHardcore)
			ChatDlgCreateExpansionHardcoreLadder();
		else
			ChatDlgCreateExpansionLadder();
	}
	else if (sgfProfileHardcore)
		ChatDlgCreateHardcoreLadder();
	else
		ChatDlgCreateStandardLadder();
	ChatDlgShowAccountLadder(sgszProfileCharName, sgfProfileHardcore, sgfProfileExpansion);
	return TRUE;
}

void __fastcall GateGetProfileCharName(char *pszDest)
{
	SStrCopy(pszDest, sgszProfileCharName, 2147483647);
}

BOOL __stdcall GateOnPanelCancel(_PARAMS *ptMsg)
{
	GateClosePanel();
	return TRUE;
}

BOOL __stdcall GateOnPanelOk(_PARAMS *ptMsg)
{
	struct
	{
		const char *pszAccount;
		GATEPROFILE tProfile;
	} t;
	const Unicode *pwszSex;
	const Unicode *pwszAge;
	const Unicode *pwszLocation;
	const Unicode *pwszDescription;

	if (sgnPanel == 2)
	{
		pwszSex = D2WinEditBoxGetString(sghMyProfileSex);
		pwszAge = D2WinEditBoxGetString(sghMyProfileAge);
		pwszLocation = D2WinEditBoxGetString(sghMyProfileLocation);
		pwszDescription = D2WinEditBoxGetString(sghMyProfileDescription);
		t.pszAccount = (const char *)gptParams->abAccountLogin;
		Unicode::unicode2Win(t.tProfile.szSex, pwszSex, 8);
		Unicode::unicode2Win(t.tProfile.szAge, pwszAge, 4);
		Unicode::unicode2Win(t.tProfile.szLocation, pwszLocation, 40);
		Unicode::unicode2Win(t.tProfile.szDescription, pwszDescription, 200);
		if (!ChatDlgSetProfile(t.pszAccount, t.tProfile.szSex, t.tProfile.szAge, t.tProfile.szLocation, t.tProfile.szDescription))
			return TRUE;
	}
	GateClosePanel();
	return TRUE;
}

BOOL __fastcall GateOpenPopup(void)
{
	ChatDlgClearPanels();
	D2WinButtonSetPressed(gahLobby[7], FALSE);
	D2WinButtonSetPressed(gahLobby[6], FALSE);
	D2WinButtonSetPressed(gahLobby[8], FALSE);
	D2WinButtonSetPressed(gahLobby[9], FALSE);
	sghPopupBckg = D2WinCreateChild(&gatControls[147]);
	sghPopupTitle = D2WinCreateChild(&gatControls[148]);
	D2WinTextBoxAddLineUnicode(sghPopupTitle, StrGetStringByIndex(686));
	sghPopupText = D2WinCreateChild(&gatControls[149]);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(687));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(688));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(689));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(690));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(691));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(692));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(693));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(694));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(695));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(696));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10858));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(697));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(698));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(699));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10859));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(701));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(702));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(703));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(704));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(705));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(706));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(707));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(708));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(709));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(710));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(711));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(712));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(713));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(714));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(715));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(716));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(717));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(718));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(719));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(720));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(721));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(722));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10092));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10093));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(723));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(724));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10844));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10845));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10846));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10004));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10005));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(730));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10839));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10840));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(731));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(732));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10006));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10007));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(735));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10008));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10009));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(738));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(739));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(740));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(741));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(742));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(743));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(744));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(745));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(746));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10010));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(748));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(749));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(750));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10011));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(752));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10012));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(754));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(755));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(756));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10013));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10014));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(759));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(760));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(761));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(762));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(763));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(764));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(765));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(766));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(767));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(768));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(769));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10015));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(771));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(772));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(773));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(774));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(775));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(10841));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(777));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(778));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(779));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(780));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(781));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(782));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(783));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(784));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(785));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(786));
	D2WinTextBoxAddLineUnicode(sghPopupText, StrGetStringByIndex(787));
	D2WinTextBoxAddColorLineUTF(sghPopupText, " ", 0);
	sghPopupClose = D2WinCreateChild(&gatControls[150]);
	D2WinSetEscapeButton(sghPopupClose);
	gfPopupOpen = TRUE;
	D2WinTextBoxSetTop(sghPopupText, 0);
	return TRUE;
}

BOOL __fastcall GateClosePopup(void)
{
	D2WinDestroyChild(&sghPopupBckg);
	D2WinDestroyChild(&sghPopupTitle);
	D2WinDestroyChild(&sghPopupText);
	D2WinDestroyChild(&sghPopupClose);
	gfPopupOpen = FALSE;
	D2WinSetEscapeButton(gahLobby[10]);
	return TRUE;
}
