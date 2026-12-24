#include "D2Client.h"
#include <imm.h>

static int sgnChat100f98e0 = 7;
static int sgnChat100f98e4 = 7;
void __stdcall ChatOnHistoryKey(_PARAMS *ptMsg);
void __stdcall ChatOnLButtonDown(_PARAMS *ptMsg);
void __stdcall ChatOnChar(_PARAMS *ptMsg);
void __stdcall ChatOnImeNotify(_PARAMS *ptMsg);
void __stdcall ChatOnImeComposition(_PARAMS *ptMsg);
void __stdcall ChatOnImeStartComposition(_PARAMS *ptMsg);
void __stdcall ChatOnImeEndComposition(_PARAMS *ptMsg);
static CLIENTMSGHANDLER sgatChatHandlers[4] =
{
	{ 0, WM_CHAR, ChatOnChar },
	{ 3, VK_UP, ChatOnHistoryKey },
	{ 3, VK_DOWN, ChatOnHistoryKey },
	{ 0, WM_LBUTTONDOWN, ChatOnLButtonDown },
};
static CLIENTMSGHANDLER sgatChatImeHandlers[4] =
{
	{ 0, WM_IME_NOTIFY, ChatOnImeNotify },
	{ 0, WM_IME_COMPOSITION, ChatOnImeComposition },
	{ 0, WM_IME_STARTCOMPOSITION, ChatOnImeStartComposition },
	{ 0, WM_IME_ENDCOMPOSITION, ChatOnImeEndComposition },
};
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
#define sgnChatPos sgnChatPos_vh27
static int sgnChatPos;
static char sgszChatLine[257];
static Unicode sgwszChatIme[20];
static char sgaszChatHistory[8][257] = {0};
static BYTE sgbChatComposing = 0;
static int sgnChatLanguage = 0;
static WORD sgwChatHistory = 0;
static WORD sgwChatLength = 0;
static int sgnChat1013c488 = 0;
static int sgnChatUnused1013c1a8 = 0;
static int sgnChatImeMode = 0;
static BYTE sgbChatIme = 0;
static DWORD sgdwChatTick = 0;
static BOOL __fastcall ChatRunCommand(char *pszText, const char *pszCommand);
static BOOL __fastcall ChatRunWhisperCommand(char *pszText, const char *pszCommand, DWORD dwTryRoster);

static BOOL __fastcall ChatFindPrefix(char **ppszText, BYTE *pbType, char *pszName);

void __stdcall ChatOnImeComposition(_PARAMS *ptMsg)
{
	char szComposition[100];

	memset(szComposition, 0, sizeof(szComposition));
	ImmGetCompositionStringA(ImmGetContext(D2GfxWindowGetHandle()), GCS_COMPSTR, szComposition, 100);
	MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, szComposition, 100, (WCHAR *)sgwszChatIme, 20);
	sgwszChatIme[19] = 0;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall ChatOnImeStartComposition(_PARAMS *ptMsg)
{
	sgwszChatIme[0] = 0;
	sgbChatComposing = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall ChatOnImeEndComposition(_PARAMS *ptMsg)
{
	char szResult[100];

	memset(szResult, 0, sizeof(szResult));
	ImmGetCompositionStringA(ImmGetContext(D2GfxWindowGetHandle()), GCS_RESULTSTR, szResult, 100);
	MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, szResult, 100, (WCHAR *)sgwszChatIme, 20);
	sgwszChatIme[19] = 0;
	{
		Unicode wszLine[257];

		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, sgszChatLine, 256, (WCHAR *)wszLine, 256);
		Unicode::strcat(wszLine, sgwszChatIme);
		WideCharToMultiByte(CP_ACP, 1616, (WCHAR *)wszLine, -1, sgszChatLine, 256, NULL, NULL);
	}
	sgbChatComposing = 0;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall ChatOnImeNotify(_PARAMS *ptMsg)
{
	DWORD dwConversion;
	DWORD dwSentence;

	ptMsg->dwResult = 0;
	switch (ptMsg->dwWParam)
	{
	case IMN_SETOPENSTATUS:
		if (sgnChatLanguage != 6)
			break;
		sgwszChatIme[0] = 0;
		if (ImmGetOpenStatus(ImmGetContext(D2GfxWindowGetHandle())))
		{
			sgbChatComposing = 1;
			sgnChatImeMode = 3;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		sgnChatImeMode = 0;
		break;
	case IMN_SETCONVERSIONMODE:
		ImmGetConversionStatus(ImmGetContext(D2GfxWindowGetHandle()), &dwConversion, &dwSentence);
		if (sgnChatLanguage != 7)
			break;
		if (dwConversion & IME_CMODE_NATIVE)
		{
			sgnChatImeMode = 1;
			sgbChatComposing = 1;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
		sgnChatImeMode = 0;
		break;
	}
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall ChatRegister(void)
{
	WndProcRegister(D2GfxWindowGetHandle(), sgatChatHandlers, 4);
	sgnChatLanguage = StrGetUseLanguage();
	if (sgnChatLanguage >= 6 && sgnChatLanguage <= 9)
		sgbChatIme = 0;
}

void __fastcall ChatUnregister(void)
{
	WndProcUnregister(D2GfxWindowGetHandle(), sgatChatHandlers, 4);
	if (sgbChatIme)
		WndProcUnregister(D2GfxWindowGetHandle(), sgatChatImeHandlers, 4);
}

void __fastcall ChatOnOpen(void)
{
}

void __fastcall ChatOnClose(void)
{
}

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
	if (sgbChatIme)
	{
		Unicode wszMode[50];

		switch (sgnChatImeMode)
		{
		case 0:
			Unicode::win2Unicode(wszMode, "Alphanumeric", 50);
			D2WinFontDrawText(wszMode, 20, 352, 0, 0);
			break;
		case 1:
			Unicode::win2Unicode(wszMode, "Hangul", 50);
			D2WinFontDrawText(wszMode, 20, 352, 0, 0);
			break;
		case 2:
		case 3:
			Unicode::win2Unicode(wszMode, "Japanese", 50);
			D2WinFontDrawText(wszMode, 20, 352, 0, 0);
			break;
		}
		if (sgbChatComposing)
			D2WinFontDrawText(sgwszChatIme, 20, 372, 0, 0);
	}
	sgnChat1013c488++;
	GfxDrawRect(127, 377, 385, 47, 0, 1);
	nWidth = 0;
	if (GameGetLeave() || UnitTestNoControlUnitOrDead())
		UIChangeState(5, 1, 0);
	nLine = 0;
	if (strlen(sgszChatLine) != 0)
	{
		Unicode wszLine[256];
		if (sgbChatIme)
			MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, sgszChatLine, 256, (WCHAR *)wszLine, 257);
		else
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
	memcpy(sgszChatLine, sgaszChatHistory[sgnChatPos], sizeof(sgszChatLine));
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

BYTE __fastcall ChatTestAnsi(const Unicode *pwszText)
{
	int nLength;
	int i;

	nLength = Unicode::strlen(pwszText);
	for (i = 0; i < nLength; i++)
	{
		if (pwszText[nLength].wChar > 255)
			return FALSE;
	}
	return TRUE;
}

static void ChatSendLine(char *pszLine, const Unicode *pwszLine)
{
	CMSG_NAMED tMsg;
	char *pszText;
	CLIENTCOMINT *ptComInt;
	int i;

	memset(tMsg.abText, 0, sizeof(tMsg.abText));
	tMsg.field_02 = (BYTE)sgnChatLanguage;
	pszText = pszLine;
	if (stricmp(pszText, "fps") == 0)
	{
		ClientStatsToggleBrief();
		UIChangeState(5, 1, 0);
		return;
	}
	if (stricmp(pszText, "scrollhack2") == 0)
	{
		ScrollSetSplit(0);
		UIChangeState(5, 1, 0);
		return;
	}
	if (stricmp(pszText, "scrollhack1") == 0)
	{
		ScrollSetSplit(1);
		UIChangeState(5, 1, 0);
		return;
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
		return;
	}
	if (stricmp(pszText, "soundchaosdebug") == 0)
	{
		SoundInstToggleSpeech();
		UIChangeState(5, 1, 0);
		return;
	}
	tMsg.bKind = 1;
	tMsg.bCmd = 21;
	tMsg.field_02 = (BYTE)sgnChatLanguage;
	if ((!sgbChatIme || ChatTestAnsi(pwszLine)) && ChatFindPrefix(&pszText, &tMsg.bKind, tMsg.szName) && tMsg.bKind == 0)
		tMsg.bCmd = 20;
	else if (tMsg.bKind == 3 && (!sgbChatIme || ChatTestAnsi(pwszLine)))
	{
		if (!ChatRunWhisperCommand(pszText, "/msg", 1) && !ChatRunWhisperCommand(pszText, "/m", 1) && !ChatRunWhisperCommand(pszText, "/whisper", 1) && !ChatRunWhisperCommand(pszText, "/w", 1) && !ChatRunCommand(pszText, "/help") && !ChatRunCommand(pszText, "/?"))
		{
			ptComInt = (CLIENTCOMINT *)ClientGetComInt();
			if (ptComInt)
				ptComInt->field_10(pszText);
		}
		UIChangeState(5, 1, 0);
		return;
	}
	if (Unicode::strlen(pwszLine) > 0)
	{
		memcpy(tMsg.abText, pszText, 255);
		tMsg.abText[255] = 0;
		if (tMsg.bKind == 2)
			MsgSendChat(&tMsg);
		else
			MsgSendChat(&tMsg);
	}
	UIChangeState(5, 1, 0);
}

void __stdcall ChatOnChar(_PARAMS *ptMsg)
{
	TEXTLINE *ptLines;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	int nWidth;
	int nNewest;
	int nLength;
	int i;

	if (sgnChat1013c488 < 1)
		return;
	Unicode wszLine[257];

	memset(wszLine, 0, sizeof(wszLine));
	if (sgbChatIme)
		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, sgszChatLine, 256, (WCHAR *)wszLine, 257);
	else
		Unicode::win2Unicode(wszLine, sgszChatLine, 256);
	nLength = Unicode::strlen(wszLine);
	switch (ptMsg->dwWParam)
	{
	case VK_BACK:
		if (sgwChatLength > 0)
		{
			sgwChatLength--;
			if (sgbChatIme)
			{
				if (nLength)
				{
					wszLine[nLength - 1] = 0;
					memset(sgszChatLine, 0, 256);
					WideCharToMultiByte(CP_ACP, 1616, (WCHAR *)wszLine, nLength - 1, sgszChatLine, 256, NULL, NULL);
				}
			}
			else
				sgszChatLine[sgwChatLength] = 0;
		}
		break;
	case VK_RETURN:
	{
		char *pszLine;

		i = 0;
		while (wszLine[i].wChar == ' ' || wszLine[i].wChar == '\n' || wszLine[i].wChar == '\t')
			i++;
		if (Unicode::strlen(&wszLine[i]) == 0)
		{
			UIChangeState(5, 1, 0);
			ChatMsgDone(ptMsg);
			return;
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
		pszLine = &sgszChatLine[i];
		sgnChatPos = nNewest;
		memcpy(sgaszChatHistory[nNewest], pszLine, sizeof(sgaszChatHistory[nNewest]));
		ChatSendLine(pszLine, wszLine);
		break;
	}
	case VK_ESCAPE:
		UIChangeState(5, 1, 0);
		break;
	default:
	{
		if (!sgbChatIme && !D2WinFontIsValidChar((BYTE)ptMsg->dwWParam))
			break;
		if (sgwChatLength >= 255)
			break;
		if (nLength >= 255)
			break;
		DWORD dwLines;
		DWORD dwFont;

		dwFont = D2WinFontSet(13);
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
			wszLine[nLength] = (WORD)ptMsg->dwWParam;
			ptLines = UITextCreateLines((const WCHAR *)wszLine, &dwLines, 375);
			nWidth = 0;
			for (ptLine = ptLines; ptLine; ptLine = ptNext)
			{
				ptNext = ptLine->ptNext;
				nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
			}
			UITextFreeLines(ptLines);
			if (dwLines != 3 || nWidth < 365)
			{
				sgwChatLength++;
				memset(sgszChatLine, 0, 256);
				if (sgbChatIme)
					WideCharToMultiByte(CP_ACP, 1616, (WCHAR *)wszLine, nLength + 1, sgszChatLine, 256, NULL, NULL);
				else
					Unicode::unicode2Win(sgszChatLine, wszLine, 256);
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
			SCMD_1F tCmd;

			tCmd.bKind = 4;
			tCmd.bColor = 1;
			sprintf(szUsage, "Correct usage is: %s (name) (message)", pszCommand);
			memcpy(tCmd.szText, szUsage, 256);
			UITextShowPlayerChat(&tCmd);
			return TRUE;
		}
		if (dwTryRoster)
		{
			for (ptRoster = RosterGetNext(NULL); ptRoster; ptRoster = RosterGetNext(ptRoster))
			{
				if (!stricmp(RosterGetName(ptRoster), szName))
				{
					CMSG_NAMED tMsg;

					strncpy((char *)tMsg.abText, szMessage, 255);
					tMsg.abText[255] = 0;
					strcpy(tMsg.szName, szName);
					tMsg.bKind = 2;
					tMsg.field_02 = (BYTE)sgnChatLanguage;
					tMsg.bCmd = 21;
					MsgSendChat(&tMsg);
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

void __fastcall ChatWin2Unicode(Unicode *pwszDest, const char *pszSrc, int nLanguage)
{
	if (nLanguage == 7 || nLanguage == 6)
		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, pszSrc, 256, (WCHAR *)pwszDest, 256);
	else
		Unicode::win2Unicode(pwszDest, pszSrc, 256);
}

