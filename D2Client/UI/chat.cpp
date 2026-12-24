#include "D2Client.h"

static int sgnChat100f98e0 = 7;
static int sgnChat100f98e4 = 7;
static DWORD sgfChatCursor = 1;
static WORD sgwChatBlink = 500;
static CHATCOMMAND sgatChatCommands[5] =
{
	{ "/", 3 },
	{ "!" },
	{ "SHOUT ", 1 },
	{ "^", 2, 1 },
	{ "@", 2, 1 },
};
static int sgnChatCommands = 5;
static char sgszChatSpace[2] = " ";
static int sgnChatPos;
static char sgszChatLine[257] = {0};
static char sgaszChatHistory[8][257] = {0};
static DWORD sgdwChat1013c480 = 0;
static WORD sgwChatHistory = 0;
static WORD sgwChatLength = 0;
static int sgnChat1013c488 = 0;
static DWORD sgdwChatTick = 0;
static BOOL __fastcall ChatRunCommand(char *pszText, const char *pszCommand);
static BOOL __fastcall ChatRunWhisperCommand(char *pszText, const char *pszCommand, DWORD dwTryRoster);

static BOOL __fastcall ChatFindPrefix(char **ppszText, BYTE *pbType, char *pszName);

void __fastcall ChatDrawLine(void)
{
	TEXTLINE *ptLines;
	TEXTLINE *ptLine;
	DWORD dwLines;
	DWORD dwFont;
	DWORD dwTick;
	int nWidth;
	int nLine;
	int i;

	dwFont = D2WinFontSet(13);
	sgnChat1013c488++;
	GfxDrawRect(127, 377, 385, 47, 0, 1);
	nWidth = 0;
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		UIChangeState(5, 1, 0);
	nLine = 0;
	if (strlen(sgszChatLine) != 0)
	{
		Unicode wszLine[256];
		Unicode::win2Unicode(wszLine, sgszChatLine, 256);
		ptLines = UITextCreateLines((const WCHAR *)wszLine, &dwLines, 375);
		i = 0;
		for (ptLine = ptLines; ptLine; ptLine = ptLine->ptNext)
		{
			nLine = i;
			if (i < 3)
			{
				D2WinFontDrawText(ptLine->pwszText, 131, i * 15 + 392, 0, 0);
				nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
			}
			i++;
		}
		UITextFreeLines(ptLines);
		if (i > 0)
			nLine = i - 1 > 2 ? 2 : i - 1;
	}
	if (sgfChatCursor == 1)
		D2WinFontDrawText(D2LangStrGetStringByIndex(3404), nWidth + 131, nLine * 15 + 392, 0, 0);
	dwTick = GetTickCount();
	if (dwTick - sgdwChatTick > (DWORD)sgwChatBlink)
	{
		sgdwChatTick = dwTick;
		if (sgfChatCursor)
		{
			sgwChatBlink = 100;
			sgfChatCursor = 0;
		}
		else
		{
			sgwChatBlink = 500;
			sgfChatCursor = 1;
		}
	}
	D2WinFontSet(dwFont);
}

void __stdcall ChatOnLButtonDown(_PARAMS *ptMsg)
{
	if (HIWORD(ptMsg->dwLParam) > 431)
		UIChangeState(5, 1, 0);
}

static __inline void ChatTakeLine(void)
{
	memset(sgszChatLine, 0, sizeof(sgszChatLine));
	strcpy(sgszChatLine, sgaszChatHistory[sgnChatPos]);
	sgwChatLength = (WORD)strlen(sgaszChatHistory[sgnChatPos]);
}

static __inline void ChatStepPos(int nDelta)
{
	int nOld = sgnChatPos;
	sgnChatPos += nDelta;
	if (sgnChatPos >= 8)
		sgnChatPos = 0;
	else if (sgnChatPos < 0)
		sgnChatPos = 7;
	if (sgwChatHistory < 7 && 8 - sgnChatPos > (int)sgwChatHistory)
		sgnChatPos = nOld;
}

void __stdcall ChatOnHistoryKey(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (ptMsg->dwLParam & 1073741824)
		return;
	switch (ptMsg->dwWParam)
	{
	case VK_UP:
		ChatTakeLine();
		ChatStepPos(1);
		break;
	case VK_DOWN:
		ChatStepPos(-1);
		ChatTakeLine();
		break;
	}
}

static __inline void ChatMsgDone(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall ChatOnChar(_PARAMS *ptMsg)
{
	TEXTLINE *ptLines;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	CLIENTCOMINT *ptComInt;
	int nWidth;
	int nNewest;
	int i;

	if (sgnChat1013c488 < 1)
		return;
	switch (ptMsg->dwWParam)
	{
	case VK_BACK:
		if (sgwChatLength > 0)
		{
			sgwChatLength--;
			sgszChatLine[sgwChatLength] = 0;
		}
		ChatMsgDone(ptMsg);
		return;
	case VK_RETURN:
	{
		CMSG_NAMED tMsg;
		char *pszText;
		char *pszLine;

		i = 0;
		while (sgszChatLine[i] == ' ' || sgszChatLine[i] == '\n' || sgszChatLine[i] == '\t')
			i++;
		pszLine = &sgszChatLine[i];
		if (strlen(pszLine) == 0)
		{
			UIChangeState(5, 1, 0);
			break;
		}
		if (sgwChatHistory != 8)
		{
			nNewest = sgnChat100f98e0;
			if (sgwChatHistory)
			{
				sgnChat100f98e0 = nNewest - 1;
				if (nNewest - 1 < 0)
					sgnChat100f98e0 = 7;
				nNewest = sgnChat100f98e0;
			}
			sgwChatHistory++;
		}
		else
		{
			sgnChat100f98e0 = sgnChat100f98e4;
			if (--sgnChat100f98e4 < 0)
				sgnChat100f98e4 = 7;
			nNewest = sgnChat100f98e0;
		}
		sgnChatPos = nNewest;
		strcpy(sgaszChatHistory[nNewest], pszLine);
		pszText = pszLine;
		memset(tMsg.abText, 0, sizeof(tMsg.abText));
		tMsg.field_02 = sgdwChat1013c480;
		if (stricmp(pszText, "fps") == 0)
		{
			ClientStatsToggleBrief();
			UIChangeState(5, 1, 0);
			break;
		}
		if (stricmp(pszText, "scrollhack2") == 0)
		{
			ScrollSetSplit(0);
			UIChangeState(5, 1, 0);
			break;
		}
		if (stricmp(pszText, "scrollhack1") == 0)
		{
			ScrollSetSplit(1);
			UIChangeState(5, 1, 0);
			break;
		}
		if (stricmp(pszText, "dumpui") == 0)
		{
			ErrorManagerLog("%d is ScrollGetWindow()\n", ScrollGetSplit());
			for (i = 0; i < 35; i++)
			{
				if (UIGetState((DWORD)i))
					ErrorManagerLog("%d is active\n", i);
				else
					ErrorManagerLog("%d is not active\n", i);
			}
			UIChangeState(5, 1, 0);
			break;
		}
		if (stricmp(pszText, "soundchaosdebug") == 0)
		{
			SoundInstToggleSpeech();
			UIChangeState(5, 1, 0);
			break;
		}
		tMsg.bKind = 1;
		tMsg.bCmd = 21;
		if (ChatFindPrefix(&pszText, &tMsg.bKind, tMsg.szName) && tMsg.bKind == 0)
			tMsg.bCmd = 20;
		else if (tMsg.bKind == 3)
		{
			if (!ChatRunWhisperCommand(pszText, "/msg", 1) && !ChatRunWhisperCommand(pszText, "/m", 1) && !ChatRunWhisperCommand(pszText, "/whisper", 1) && !ChatRunWhisperCommand(pszText, "/w", 1) && !ChatRunCommand(pszText, "/help") && !ChatRunCommand(pszText, "/?"))
			{
				ptComInt = (CLIENTCOMINT *)ClientGetComInt();
				if (ptComInt)
					ptComInt->field_10(pszText);
			}
			UIChangeState(5, 1, 0);
			break;
		}
		if ((int)strlen(pszText) > 0)
		{
			strncpy((char *)tMsg.abText, pszText, 255);
			tMsg.abText[255] = 0;
			if (tMsg.bKind == 2)
				MsgSendChat(&tMsg);
			else
				MsgSendChat(&tMsg);
		}
		UIChangeState(5, 1, 0);
		break;
	}
	case VK_ESCAPE:
		UIChangeState(5, 1, 0);
		break;
	case VK_SPACE:
		if (sgwChatLength < 255)
		{
			sgszChatLine[sgwChatLength] = (char)ptMsg->dwWParam;
			sgwChatLength++;
		}
		break;
	default:
	{
		if (!D2WinFontIsValidChar((BYTE)ptMsg->dwWParam))
			break;
		if (sgwChatLength >= 255)
			break;
		DWORD dwLines;
		DWORD dwFont;

		dwFont = D2WinFontSet(13);
		Unicode wszLine[256];

		Unicode::win2Unicode(wszLine, sgszChatLine, 256);
		ptLines = UITextCreateLines((const WCHAR *)wszLine, &dwLines, 375);
		nWidth = 0;
		for (ptLine = ptLines; ptLine; ptLine = ptNext)
		{
			ptNext = ptLine->ptNext;
			nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
		}
		UITextFreeLines(ptLines);
		if (dwLines <= 3 && (dwLines != 3 || nWidth <= 365))
		{
			sgszChatLine[sgwChatLength] = (char)ptMsg->dwWParam;
			sgwChatLength++;
			Unicode::win2Unicode(wszLine, sgszChatLine, 256);
			ptLines = UITextCreateLines((const WCHAR *)wszLine, &dwLines, 375);
			nWidth = 0;
			for (ptLine = ptLines; ptLine; ptLine = ptNext)
			{
				ptNext = ptLine->ptNext;
				nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
			}
			UITextFreeLines(ptLines);
			if (dwLines == 3 && nWidth >= 365)
			{
				sgwChatLength--;
				sgszChatLine[sgwChatLength] = 0;
			}
		}
		D2WinFontSet(dwFont);
		break;
	}
	}
	ChatMsgDone(ptMsg);
}

static BOOL __fastcall ChatFindPrefix(char **ppszText, BYTE *pbType, char *pszName)
{
	char szCopy[256];
	char szWord[260];
	char *pszCur;
	int nLength;
	int nPrefix;
	int i;

	pszCur = szCopy;
	*pszName = 0;
	strncpy(szCopy, *ppszText, 256);
	nLength = (int)SStrLen(pszCur);
	for (i = 0; i < sgnChatCommands; i++)
	{
		nPrefix = (int)SStrLen(sgatChatCommands[i].pszName);
		if (sgatChatCommands[i].wKind == 3)
		{
			if (nLength >= nPrefix && !SStrCmpI(pszCur, sgatChatCommands[i].pszName, nPrefix))
			{
				*pbType = (BYTE)sgatChatCommands[i].wKind;
				return TRUE;
			}
		}
		else if (nLength > nPrefix && !SStrCmpI(pszCur, sgatChatCommands[i].pszName, nPrefix) && pszCur[nPrefix])
		{
			pszCur += nPrefix;
			if (sgatChatCommands[i].dwNameFollows)
			{
				SStrTokenize(&pszCur, szWord, 256, " ", 0);
				if (strlen(pszCur) == 0)
					return FALSE;
				if (strlen(szWord) >= 16)
					return FALSE;
				SStrCopy(pszName, szWord, 2147483647);
				*ppszText += strlen(szWord) + nPrefix + 1;
			}
			else
				*ppszText += nPrefix;
			*pbType = (BYTE)sgatChatCommands[i].wKind;
			return TRUE;
		}
	}
	return FALSE;
}

DWORD __fastcall ChatInit(void)
{
	sgnChat100f98e0 = 7;
	sgnChat100f98e4 = 7;
	sgnChatPos = 0;
	sgwChatHistory = 0;
	sgwChatLength = 0;
	return 0;
}

void __fastcall ChatClearLine(void)
{
	memset(sgszChatLine, 0, sizeof(sgszChatLine));
	sgwChatLength = 0;
	sgnChat1013c488 = 0;
}

void __fastcall ChatOnOpen(void)
{
}

void __fastcall ChatOnClose(void)
{
}

BOOL __fastcall ChatReceiveBattleNetEvent(void)
{
	BNCHATEVENT tEvent;
	char szPrefix[20];
	CLIENTCOMINT *ptComInt;
	const char *pszText;
	DWORD dwFlag;
	int nLength;
	int nName;
	int nKind;

	ptComInt = (CLIENTCOMINT *)ClientGetComInt();
	if (!ptComInt)
		return FALSE;
	if (!ptComInt->field_20(&dwFlag, &tEvent))
		return FALSE;
	if (!dwFlag)
	{
		Unicode wszName[340];
		Unicode wszText[340];
		Unicode wszLine[340];
		nKind = tEvent.nKind;
		pszText = tEvent.szName + strlen(tEvent.szName) + 1;
		switch (nKind)
		{
		case 4:
		case 5:
		case 6:
		case 10:
		case 23:
			Unicode::win2Unicode(wszName, tEvent.szName, 340);
			Unicode::win2Unicode(wszText, pszText, 340);
			wszName[339] = 0;
			wszText[339] = 0;
			if (nKind == 10)
				D2LangUnicodesprintf(339, (DWORD)wszLine, (DWORD)D2LangStrGetStringByIndex(5333), (DWORD)wszName, (DWORD)wszText);
			else
				D2LangUnicodesprintf(339, (DWORD)wszLine, (DWORD)D2LangStrGetStringByIndex(5332), (DWORD)wszName, (DWORD)wszText);
			wszLine[339] = 0;
			UITextAddGlobalMessage((const WCHAR *)wszLine, 2);
			break;
		default:
			strcpy(szPrefix, "<BattleNet>: ");
			Unicode::win2Unicode(wszName, szPrefix, 340);
			Unicode::win2Unicode(wszText, pszText, 340);
			wszName[339] = 0;
			wszText[339] = 0;
			nLength = Unicode::strlen(wszText) + Unicode::strlen(wszName);
			if (nLength >= 340)
			{
				nName = Unicode::strlen(wszName);
				if (nName < 339)
					wszText[339 - nName] = 0;
				else
					wszText[0] = 0;
			}
			Unicode::strcat(wszName, wszText);
			wszName[339] = 0;
			UITextAddGlobalMessage((const WCHAR *)wszName, 3);
			return TRUE;
		}
	}
	return TRUE;
}

static __inline int ChatCommandDiffers(const char *pszText, const char *pszCommand)
{
	size_t n;
	int nText;
	int nCommand;
	int nDiff;

	if (strlen(pszText) < strlen(pszCommand))
		return 1;
	n = strlen(pszCommand);
	while (n--)
	{
		nText = toupper(*pszText);
		nCommand = toupper(*pszCommand);
		nDiff = nText - nCommand;
		if (nDiff)
			return 1;
		pszCommand++;
		pszText++;
	}
	return 0;
}

static BOOL __fastcall ChatRunCommand(char *pszText, const char *pszCommand)
{
	SCMD_1F tCmd;
	char szUsage[256];
	CLIENTCOMINT *ptComInt;
	char *pszWord;
	int nWords;
	size_t nCommand;

	nCommand = strlen(pszCommand);
	if (ChatCommandDiffers(pszText, pszCommand) || pszText[nCommand] != ' ' && pszText[nCommand] != 0)
		return FALSE;
	char szSeparator[] = " ";

	nWords = 0;
	for (pszWord = strtok(pszText, szSeparator); pszWord && nWords < 2; pszWord = strtok(NULL, szSeparator))
		nWords++;
	if (nWords != 1)
	{
		tCmd.bKind = 4;
		tCmd.bColor = 1;
		sprintf(szUsage, "Correct usage is: %s", pszCommand);
		memcpy(tCmd.szText, szUsage, 256);
		UITextShowPlayerChat(&tCmd);
		return TRUE;
	}
	ptComInt = (CLIENTCOMINT *)ClientGetComInt();
	if (ptComInt)
		ptComInt->field_10(pszText);
	return TRUE;
}

static BOOL __fastcall ChatRunWhisperCommand(char *pszText, const char *pszCommand, DWORD dwTryRoster)
{
	union
	{
		SCMD_1F tCmd;
		CMSG_NAMED tMsg;
	} u;
	char szName[256];
	char szMessage[256];
	CLIENTCOMINT *ptComInt;
	char *pszWord;
	ROSTERINFO *ptRoster;
	int nWords;
	size_t nCommand;

	nCommand = strlen(pszCommand);
	if (!ChatCommandDiffers(pszText, pszCommand) && (pszText[nCommand] == ' ' || pszText[nCommand] == 0))
	{
		{
			char szCopy[256];

			strcpy(szCopy, pszText);
			pszWord = strtok(pszText, sgszChatSpace);
			nWords = 0;
			for (; pszWord; pszWord = strtok(NULL, sgszChatSpace))
			{
				nWords++;
				if (nWords == 2)
					strcpy(szName, pszWord);
				else if (nWords == 3)
				{
					strcpy(szMessage, &szCopy[pszWord - pszText]);
					break;
				}
			}
		}
		if (nWords != 3)
		{
			char szUsage[256];

			u.tCmd.bKind = 4;
			u.tCmd.bColor = 1;
			sprintf(szUsage, "Correct usage is: %s (name) (message)", pszCommand);
			memcpy(u.tCmd.szText, szUsage, 256);
			UITextShowPlayerChat(&u.tCmd);
			return TRUE;
		}
		if (dwTryRoster)
		{
			for (ptRoster = RosterGetNext(NULL); ptRoster; ptRoster = RosterGetNext(ptRoster))
			{
				if (!stricmp(RosterGetName(ptRoster), szName))
				{
					strncpy((char *)u.tMsg.abText, szMessage, 255);
					u.tMsg.abText[255] = 0;
					strcpy(u.tMsg.szName, szName);
					u.tMsg.bKind = 2;
					u.tMsg.field_02 = sgdwChat1013c480;
					u.tMsg.bCmd = 21;
					MsgSendChat(&u.tMsg);
					return TRUE;
				}
			}
		}
		sprintf(pszText, "%s %s %s", pszCommand, szName, szMessage);
		ptComInt = (CLIENTCOMINT *)ClientGetComInt();
		if (ptComInt)
			ptComInt->field_10(pszText);
		return TRUE;
	}
	return FALSE;
}

static void __fastcall sDeadReferences(void)
{
	ChatFindPrefix(0, 0, 0);
}
