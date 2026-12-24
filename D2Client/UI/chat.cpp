#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\chat.cpp"
#include "D2Client.h"
#include "D2Macros.h"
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
void __stdcall ChatOnImeIgnore(_PARAMS *ptMsg);
static CLIENTMSGHANDLER sgatChatHandlers[4] =
{
	{ 0, WM_CHAR, ChatOnChar },
	{ 3, VK_UP, ChatOnHistoryKey },
	{ 3, VK_DOWN, ChatOnHistoryKey },
	{ 0, WM_LBUTTONDOWN, ChatOnLButtonDown },
};
static CLIENTMSGHANDLER sgatChatImeHandlers[7] =
{
	{ 0, WM_IME_NOTIFY, ChatOnImeNotify },
	{ 0, WM_IME_COMPOSITION, ChatOnImeComposition },
	{ 0, WM_IME_STARTCOMPOSITION, ChatOnImeStartComposition },
	{ 0, WM_IME_ENDCOMPOSITION, ChatOnImeEndComposition },
	{ 0, WM_IME_COMPOSITIONFULL, ChatOnImeIgnore },
	{ 0, WM_IME_SELECT, ChatOnImeIgnore },
	{ 0, WM_IME_CONTROL, ChatOnImeIgnore },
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
static char sgszChatSpace[2] = " ";

static Unicode sgwszChatLine[257];
static Unicode sgawszChatHistoryTable[8][257];
static Unicode sgwszChatIme[32];
static Unicode sgwszChatResult[32];
static int sgnChatPos;
static BYTE sgbChatComposing = 0;
static int sgnChatLanguage = 0;
static WORD sgwChatHistory = 0;
static DWORD sgdwChatLength = 0;
static int sgnChat1013c488 = 0;
static int sgnChatImeMode = 0;
static CANDIDATELIST *sgpChatCandidates = NULL;
static BYTE sgbChatIme = 0;
static DWORD sgdwChatTick = 0;
static BOOL __fastcall ChatRunWhisperCommand(char *pszText, const char *pszCommand, DWORD dwTryRoster);
static BOOL __fastcall ChatRunPlainCommand(char *pszText, const char *pszCommand);
void __fastcall ClientStatsToggle(void);

static BOOL __fastcall ChatFindPrefix(char **ppszText, BYTE *pbType, char *pszName);
static void __fastcall ChatDrawComposition(int nX, int nY);

void __stdcall ChatOnImeComposition(_PARAMS *ptMsg)
{
	char szComposition[200];
	HIMC hImc;
	int nLength;
	DWORD dwSize;

	memset(szComposition, 0, sizeof(szComposition));
	hImc = ImmGetContext(D2GfxWindowGetHandle());
	if (hImc)
	{
		Unicode wszText[32];

		if (ptMsg->dwLParam & GCS_RESULTSTR)
		{
			dwSize = ImmGetCompositionStringA(hImc, GCS_RESULTSTR, NULL, 0);
			if (dwSize > 199)
				dwSize = 199;
			ImmGetCompositionStringA(hImc, GCS_RESULTSTR, szComposition, dwSize);
			szComposition[199] = 0;
			MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, szComposition, -1, (WCHAR *)wszText, 32);
			wszText[31] = 0;
			nLength = Unicode::strlen(wszText);
			if (Unicode::strlen(sgwszChatLine) + Unicode::strlen(sgwszChatResult) < 127)
			{
				Unicode::strcat(sgwszChatLine, sgwszChatResult);
				sgdwChatLength += Unicode::strlen(sgwszChatResult);
			}
			if (Unicode::strlen(sgwszChatLine) + nLength < 127)
			{
				Unicode::strcat(sgwszChatLine, wszText);
				sgdwChatLength += nLength;
			}
			sgwszChatResult[0] = 0;
			sgwszChatIme[0] = 0;
		}
		if (ptMsg->dwLParam & GCS_COMPSTR && ImmGetOpenStatus(hImc))
		{
			dwSize = ImmGetCompositionStringA(hImc, GCS_COMPSTR, NULL, 0);
			if (dwSize > 0)
			{
				memset(szComposition, 0, sizeof(szComposition));
				memset(wszText, 0, sizeof(wszText));
				if (dwSize > 199)
					dwSize = 199;
				if (ImmGetCompositionStringA(hImc, GCS_COMPSTR, szComposition, dwSize) > 0)
				{
					szComposition[199] = 0;
					MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, szComposition, -1, (WCHAR *)wszText, 32);
					nLength = Unicode::strlen(wszText);
					if (nLength < 31)
						wszText[nLength] = 0;
					else
						wszText[31] = 0;
					if (nLength >= 32)
					{
						Unicode::strncpy(sgwszChatIme, wszText, 31);
						sgwszChatIme[31] = 0;
						SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
					}
					else
						Unicode::strcpy(sgwszChatIme, wszText);
				}
			}
		}
		ImmReleaseContext(D2GfxWindowGetHandle(), hImc);
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall ChatOnImeStartComposition(_PARAMS *ptMsg)
{
	sgbChatComposing = 1;
	sgwszChatIme[0] = 0;
	sgwszChatResult[0] = 0;
	if (sgnChatLanguage == 9)
		sgnChatImeMode = 4;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall ChatOnImeEndComposition(_PARAMS *ptMsg)
{
	sgwszChatIme[0] = 0;
	sgwszChatResult[0] = 0;
	sgnChat1013c488 = -2;
	if (sgnChatLanguage == 6)
		sgbChatComposing = 0;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static __inline void ChatLoadCandidates(HIMC hImc)
{
	DWORD dwCount;
	DWORD dwSize;

	dwSize = ImmGetCandidateListCountA(hImc, &dwCount);
	if (ImmGetCandidateListA(hImc, 0, NULL, 0) && dwSize)
	{
		if (sgpChatCandidates)
#line 221
			D2FREE2(sgpChatCandidates);
#line 223
		sgpChatCandidates = (CANDIDATELIST *)D2ALLOC2(dwSize);
		ImmGetCandidateListA(hImc, 0, sgpChatCandidates, dwSize);
		if (sgpChatCandidates->dwStyle == IME_CAND_CODE && sgpChatCandidates->dwCount == 1)
		{
#line 228
			D2FREE2(sgpChatCandidates);
			sgpChatCandidates = NULL;
		}
	}
}

void __stdcall ChatOnImeNotify(_PARAMS *ptMsg)
{
	DWORD dwConversion;
	DWORD dwSentence;
	HIMC hImc;

	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	hImc = ImmGetContext(D2GfxWindowGetHandle());
	if (!hImc)
		return;
	switch (ptMsg->dwWParam)
	{
	case IMN_SETOPENSTATUS:
		switch (sgnChatLanguage)
		{
		case 6:
			if (ImmGetOpenStatus(hImc))
			{
				sgbChatComposing = 1;
				sgnChatImeMode = 3;
			}
			else
			{
				sgbChatComposing = 0;
				sgnChatImeMode = 0;
			}
			break;
		case 9:
			if (ImmGetOpenStatus(hImc))
			{
				sgbChatComposing = 1;
				sgnChatImeMode = 4;
			}
			else
			{
				sgbChatComposing = 0;
				sgnChatImeMode = 0;
			}
			break;
		}
		break;
	case IMN_SETCONVERSIONMODE:
		ImmGetConversionStatus(hImc, &dwConversion, &dwSentence);
		if (sgnChatLanguage == 7 || sgnChatLanguage == 12)
		{
			if (dwConversion & IME_CMODE_NATIVE)
			{
				sgnChatImeMode = 1;
				sgbChatComposing = 1;
			}
			else
			{
				sgbChatComposing = 0;
				sgnChatImeMode = 0;
			}
		}
		break;
	case IMN_OPENCANDIDATE:
		if (sgnChatLanguage != 9)
			break;
		ChatLoadCandidates(hImc);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		break;
	case IMN_CLOSECANDIDATE:
		if (sgnChatLanguage != 9)
			break;
		if (sgpChatCandidates)
		{
#line 318
			D2FREE2(sgpChatCandidates);
			sgpChatCandidates = NULL;
		}
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		break;
	case IMN_CHANGECANDIDATE:
		if (sgnChatLanguage != 9)
			break;
		ChatLoadCandidates(hImc);
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		break;
	case IMN_OPENSTATUSWINDOW:
		if (sgnChatLanguage != 9)
			break;
		sgnChatImeMode = ImmIsIME(GetKeyboardLayout(0)) ? 0 : 4;
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		break;
	}
	ImmReleaseContext(D2GfxWindowGetHandle(), hImc);
}

void __stdcall ChatOnImeIgnore(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
}

void __fastcall ChatRegister(void)
{
	DWORD dwConversion;
	DWORD dwSentence;
	WORD wLanguage;
	HIMC hImc;

	WndProcRegister(D2GfxWindowGetHandle(), sgatChatHandlers, 4);
	sgnChatLanguage = StrGetUseLanguage();
	if (sgnChatLanguage == 6 || sgnChatLanguage == 9 || sgnChatLanguage == 7 || sgnChatLanguage == 12)
	{
	sgbChatIme = 0;
	if (sgnChatLanguage == 9)
	{
		wLanguage = GetSystemDefaultLangID();
		if (wLanguage != 1028 && wLanguage != 3076)
			return;
	}
	else if (!ImmIsIME(GetKeyboardLayout(0)))
		return;
	wLanguage = GetSystemDefaultLangID();
	hImc = ImmGetContext(D2GfxWindowGetHandle());
	if (hImc)
	{
	sgwszChatIme[0] = 0;
	sgwszChatResult[0] = 0;
	switch (sgnChatLanguage)
	{
	case 6:
		if (wLanguage != 1041)
			break;
		sgbChatIme = 1;
		WndProcRegister(D2GfxWindowGetHandle(), sgatChatImeHandlers, 7);
		if (ImmSetOpenStatus(hImc, TRUE))
		{
			sgbChatComposing = 1;
			sgnChatImeMode = 3;
		}
		else
		{
			sgbChatComposing = 0;
			sgnChatImeMode = 0;
		}
		break;
	case 7:
	case 12:
		if (wLanguage != 1042 && wLanguage != 2066)
			break;
		ImmSetOpenStatus(hImc, TRUE);
		ImmGetConversionStatus(hImc, &dwConversion, &dwSentence);
		ImmSetConversionStatus(hImc, IME_CMODE_NATIVE, dwSentence);
		ImmGetConversionStatus(hImc, &dwConversion, &dwSentence);
		if (dwConversion & IME_CMODE_NATIVE)
		{
			sgnChatImeMode = 1;
			sgbChatComposing = 1;
			sgbChatIme = 1;
		}
		else
		{
			sgnChatImeMode = 0;
			sgbChatIme = 1;
		}
		WndProcRegister(D2GfxWindowGetHandle(), sgatChatImeHandlers, 7);
		break;
	case 9:
		sgbChatComposing = 0;
		sgbChatIme = 1;
		if (!ImmIsIME(GetKeyboardLayout(0)))
			ImmSimulateHotKey(D2GfxWindowGetHandle(), IME_THOTKEY_IME_NONIME_TOGGLE);
		ImmSetOpenStatus(hImc, TRUE);
		sgnChatImeMode = 4;
		WndProcRegister(D2GfxWindowGetHandle(), sgatChatImeHandlers, 7);
		break;
	}
	ImmReleaseContext(D2GfxWindowGetHandle(), hImc);
	}
	}
}

void __fastcall ChatUnregister(void)
{
	DWORD dwConversion;
	DWORD dwSentence;
	HIMC hImc;

	WndProcUnregister(D2GfxWindowGetHandle(), sgatChatHandlers, 4);
	if (!sgbChatIme)
		return;
	WndProcUnregister(D2GfxWindowGetHandle(), sgatChatImeHandlers, 7);
	hImc = ImmGetContext(D2GfxWindowGetHandle());
	if (hImc)
	{
		ImmSetOpenStatus(hImc, FALSE);
		if (sgnChatLanguage == 7 || sgnChatLanguage == 12)
		{
			ImmGetConversionStatus(hImc, &dwConversion, &dwSentence);
			ImmSetConversionStatus(hImc, 0, dwSentence);
		}
		ImmReleaseContext(D2GfxWindowGetHandle(), hImc);
	}
	sgwszChatResult[0] = 0;
	sgwszChatIme[0] = 0;
	if (sgpChatCandidates)
	{
#line 600
		D2FREE2(sgpChatCandidates);
		sgpChatCandidates = NULL;
	}
}

void __fastcall ChatOnOpen(void)
{
}

void __fastcall ChatOnClose(void)
{
}

void __fastcall ChatOnResolutionChange(DWORD dwMode)
{
}

static __inline void ChatBlinkCursor(void)
{
	DWORD dwTick;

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
}

void __fastcall ChatDrawLine(void)
{
	TEXTLINE *ptLines;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	DWORD dwFont;
	int nWidth;
	int nLine;
	int i;

	dwFont = D2WinFontSet(13);
	if (sgbChatIme)
	{
		Unicode wszMode[20];
		int nCandidate;

		switch (sgnChatImeMode)
		{
		case 0:
			Unicode::win2Unicode(wszMode, "Alphanumeric", 20);
			D2WinFontDrawText(wszMode, 20, gnScreenHeight - 128, 0, 0);
			break;
		case 4:
			wszMode[1] = 28450;
			wszMode[2] = 0;
			D2WinFontDrawText(wszMode, 20, gnScreenHeight - 128, 0, 0);
			if (sgpChatCandidates != NULL)
			{
				CANDIDATELIST *ptList;
				int nFirst;
				int nEnd;
				int nHeight;
				int nY;
				int nNumber;

				ptList = sgpChatCandidates;
				if (ptList->dwPageSize != 0)
				{
					nFirst = ptList->dwPageStart;
					nEnd = (int)ptList->dwCount < (int)(ptList->dwPageSize + nFirst) ? ptList->dwCount : ptList->dwPageSize + nFirst;
				}
				else
				{
					nFirst = 0;
					nEnd = ptList->dwCount;
					if (nEnd >= 20)
						nEnd = 20;
				}
				nNumber = 0;
				nHeight = D2WinFontGetHeight();
				for (nCandidate = nFirst; nCandidate < nEnd; nCandidate++)
				{
					const char *pszCandidate = (const char *)ptList + ptList->dwOffset[nCandidate];
					char szNumber[20];
					Unicode wszNumber[20];

					nNumber++;
					nY = nNumber * nHeight;
					sprintf(szNumber, "%d: ", nNumber);
					Unicode::win2Unicode(wszNumber, szNumber, 20);
					D2WinFontDrawText(wszNumber, 20, gnScreenHeight + nY - 368, 0, 0);
					{
						Unicode wszCandidate[256];

						if (MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, pszCandidate, -1, (WCHAR *)wszCandidate, 257))
							D2WinFontDrawText(wszCandidate, 30, gnScreenHeight + nY - 368, 0, 0);
					}
					if (nY > 280)
						break;
				}
			}
			break;
		case 1:
			wszMode[0] = 54620;
			wszMode[1] = 44544;
			wszMode[2] = 0;
			D2WinFontDrawText(wszMode, 20, gnScreenHeight - 128, 0, 0);
			break;
		case 2:
		case 3:
			wszMode[0] = 26085;
			wszMode[1] = 26412;
			wszMode[2] = 35486;
			wszMode[3] = 0;
			D2WinFontDrawText(wszMode, 20, gnScreenHeight - 128, 0, 0);
			break;
		}
	}
	sgnChat1013c488++;
	GfxDrawRect(127, gnScreenHeight - 103, gnScreenWidth - 255, 47, 0, 1);
	nWidth = 0;
	if (GameGetLeave())
		UIChangeState(5, 1, 0);
	nLine = 0;
	if (Unicode::strlen(sgwszChatLine) > 0)
	{
		Unicode wszLine[257];
		DWORD dwLines;

		Unicode::strncpy(wszLine, sgwszChatLine, 256);
		ptLines = (TEXTLINE *)D2WinFontBreakText((const WCHAR *)wszLine, &dwLines, gnScreenWidth - 265);
		i = 0;
		for (ptLine = ptLines; ptLine; ptLine = ptNext)
		{
			nLine = i;
			if (i < 3)
			{
				D2WinFontDrawText(ptLine->pwszText, 131, i * 15 + gnScreenHeight - 88, 0, 0);
				nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
			}
			ptNext = ptLine->ptNext;
			if (!ptNext && sgbChatIme && sgbChatComposing)
				ChatDrawComposition(D2WinFontGetTextWidth(ptLine->pwszText) + 131, i * 15 + gnScreenHeight - 88);
			i++;
		}
		D2WinFontFreeLines(ptLines);
		if (i > 0)
			nLine = i - 1 > 2 ? 2 : i - 1;
	}
	else if (sgbChatIme && sgbChatComposing)
		ChatDrawComposition(131, gnScreenHeight - 88);
	if (!sgbChatIme || !sgbChatComposing)
	{
		int nY;

		nY = nLine * 15 + gnScreenHeight - 88;
		if (sgfChatCursor == 1)
			D2WinFontDrawText(D2LangStrGetStringByIndex(3404), nWidth + 131, nY, 0, 0);
		ChatBlinkCursor();
	}
	D2WinFontSet(dwFont);
}

static void __fastcall ChatDrawComposition(int nX, int nY)
{
	int nResultWidth;
	int nImeWidth;
	int nLineX;
	int nLineY;

	nResultWidth = 0;
	nLineX = nX;
	nLineY = nY;
	if (Unicode::strlen(sgwszChatResult))
	{
		nResultWidth = D2WinFontGetTextWidth(sgwszChatResult);
		if (nResultWidth + nLineX - 131 > gnScreenWidth - 265)
		{
			nLineX = 131;
			nLineY = nY + 15;
		}
		D2WinFontDrawText(sgwszChatResult, nLineX, nLineY, 4, 0);
	}
	nImeWidth = D2WinFontGetTextWidth(sgwszChatIme);
	if (Unicode::strlen(sgwszChatIme))
	{
		if (nLineX + nImeWidth + nResultWidth - 131 > gnScreenWidth - 265)
		{
			nLineX = 131;
			nLineY += 15;
		}
		D2WinFontDrawText(sgwszChatIme, nLineX + nResultWidth, nLineY, 4, 0);
	}
	if (sgfChatCursor == 1)
		D2WinFontDrawText(D2LangStrGetStringByIndex(3404), nLineX + nImeWidth + nResultWidth, nLineY, 4, 0);
	ChatBlinkCursor();
}

void __stdcall ChatOnLButtonDown(_PARAMS *ptMsg)
{
	if (HIWORD(ptMsg->dwLParam) > gnScreenHeight - 49)
		UIChangeState(5, 1, 0);
}

static __inline void ChatTakeLine(void)
{
	memcpy(sgwszChatLine, sgawszChatHistoryTable[sgnChatPos], sizeof(sgwszChatLine));
	sgdwChatLength = Unicode::strlen(sgawszChatHistoryTable[sgnChatPos]);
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

static __inline BYTE ChatTestAnsi(const Unicode *pwszText)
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

static void ChatSendLine(char *pszLine)
{
	CMSG_NAMED tMsg;
	char *pszText;
	CLIENTCOMINT *ptComInt;

	memset(tMsg.abText, 0, sizeof(tMsg.abText));
	tMsg.field_02 = (BYTE)sgnChatLanguage;
	pszText = pszLine;
	if (_stricmp(pszText, "fps") == 0)
	{
		ClientStatsToggleBrief();
		UIChangeState(5, 1, 0);
		return;
	}
	if (stricmp(pszText, "framerate") == 0)
	{
		ClientStatsToggle();
		UIChangeState(5, 1, 0);
		return;
	}
	if (_stricmp(pszText, "soundchaosdebug") == 0)
	{
		SoundInstToggleSpeech();
		UIChangeState(5, 1, 0);
		return;
	}
	tMsg.bKind = 1;
	tMsg.field_02 = (BYTE)sgnChatLanguage;
	tMsg.bCmd = 21;
	if ((!sgbChatIme || ChatTestAnsi(sgwszChatLine)) && ChatFindPrefix(&pszText, &tMsg.bKind, tMsg.szName) && tMsg.bKind == 0)
		tMsg.bCmd = 20;
	if (tMsg.bKind != 3 || (sgbChatIme && !ChatTestAnsi(sgwszChatLine)))
	{
		if (Unicode::strlen(sgwszChatLine) > 0)
		{
			memcpy(tMsg.abText, pszText, 255);
			tMsg.abText[255] = 0;
			if (tMsg.bKind == 2)
				MsgSendChat(&tMsg);
			else
				MsgSendChat(&tMsg);
		}
		UIChangeState(5, 1, 0);
		return;
	}
	if (!ChatRunWhisperCommand(pszText, "/msg", 1) && !ChatRunWhisperCommand(pszText, "/m", 1) && !ChatRunWhisperCommand(pszText, "/whisper", 1) && !ChatRunWhisperCommand(pszText, "/w", 1) && !ChatRunPlainCommand(pszText, "/help") && !ChatRunPlainCommand(pszText, "/?"))
	{
		ptComInt = (CLIENTCOMINT *)ClientGetComInt();
		if (ptComInt)
			ptComInt->field_10(pszText);
	}
	UIChangeState(5, 1, 0);
}

void __stdcall ChatOnChar(_PARAMS *ptMsg)
{
	TEXTLINE *ptLines;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	int nWidth;
	int nLength;
	int nNewest;
	int i;

	if (sgnChat1013c488 >= 1)
	{
	nLength = Unicode::strlen(sgwszChatLine);
	switch (ptMsg->dwWParam)
	{
	case VK_BACK:
		if (sgdwChatLength > 0)
		{
			sgdwChatLength--;
			sgwszChatLine[sgdwChatLength] = 0;
		}
		break;
	case VK_RETURN:
	{
		char szLine[260];

		i = 0;
		while (1)
		{
			if (sgwszChatLine[i].wChar >= 256 || !isspace(sgwszChatLine[i].wChar))
				break;
			i++;
		}
		if (Unicode::strlen(&sgwszChatLine[i]) == 0)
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
		sgnChatPos = nNewest;
		memcpy(sgawszChatHistoryTable[nNewest], &sgwszChatLine[i], sizeof(sgawszChatHistoryTable[nNewest]));
		WideCharToMultiByte(CP_ACP, 592, (WCHAR *)sgwszChatLine, -1, szLine, 256, NULL, NULL);
		ChatSendLine(&szLine[i]);
		break;
	}
	case VK_ESCAPE:
		UIChangeState(5, 1, 0);
		break;
	default:
	{
		if (!sgbChatIme && !D2WinFontIsValidChar((BYTE)ptMsg->dwWParam))
			break;
		if (sgdwChatLength >= 255)
			break;
		if (nLength >= 255)
			break;
		DWORD dwLines;
		DWORD dwFont;

		dwFont = D2WinFontSet(13);
		ptLines = (TEXTLINE *)D2WinFontBreakText((const WCHAR *)sgwszChatLine, &dwLines, gnScreenWidth - 265);
		nWidth = 0;
		for (ptLine = ptLines; ptLine; ptLine = ptNext)
		{
			ptNext = ptLine->ptNext;
			nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
		}
		D2WinFontFreeLines(ptLines);
		if (dwLines <= 3 && (dwLines != 3 || nWidth <= gnScreenWidth - 275))
		{
			sgwszChatLine[nLength] = (WORD)ptMsg->dwWParam;
			ptLines = (TEXTLINE *)D2WinFontBreakText((const WCHAR *)sgwszChatLine, &dwLines, gnScreenWidth - 265);
			nWidth = 0;
			for (ptLine = ptLines; ptLine; ptLine = ptNext)
			{
				ptNext = ptLine->ptNext;
				nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
			}
			D2WinFontFreeLines(ptLines);
			if (dwLines != 3 || nWidth < gnScreenWidth - 275)
				sgdwChatLength++;
		}
		D2WinFontSet(dwFont);
		break;
	}
	}
	ChatMsgDone(ptMsg);
	}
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
	if (!GameGetGameType())
		return FALSE;
	for (i = 0; i < 5; i++)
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
	sgdwChatLength = 0;
	return 0;
}

void __fastcall ChatClearLine(void)
{
	memset(sgwszChatLine, 0, sizeof(sgwszChatLine));
	sgdwChatLength = 0;
	sgnChat1013c488 = 0;
}

static __inline const char *ChatGetAccount(const char *pszName)
{
	const char *pszAccount;

	pszAccount = SStrChr(pszName, '*');
	if (pszAccount && pszAccount[1])
		return pszAccount + 1;
	return pszName;
}

BOOL __fastcall ChatReceiveBattleNetEvent(void)
{
	BNCHATEVENT tEvent;
	char szPrefix[20];
	char szName[340];
	char szLine[340];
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
		char *pszAccount;
		nKind = tEvent.nKind;
		pszText = tEvent.szName + strlen(tEvent.szName) + 1;
		switch (nKind)
		{
		case 4:
		case 5:
		case 6:
		case 10:
		case 23:
			if (tEvent.szName[0] == '*')
				SStrCopy(szName, tEvent.szName, 2147483647);
			else
			{
				pszAccount = SStrChr(tEvent.szName, '*');
				if (pszAccount)
				{
					memcpy(szName, tEvent.szName, pszAccount - tEvent.szName);
					szName[pszAccount - tEvent.szName] = 0;
				}
				else
					SStrCopy(szName, tEvent.szName, 2147483647);
			}
			if (szName[0] && (szName[0] != '*' || strcmp(ChatGetAccount(szName), ChatGetAccount(tEvent.szName))))
				sprintf(szLine, "%s (*%s)", szName, ChatGetAccount(tEvent.szName));
			else
				sprintf(szLine, "%s", szName);
			Unicode::win2Unicode(wszName, szLine, 340);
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

static BOOL __fastcall ChatRunPlainCommand(char *pszText, const char *pszCommand)
{
	CLIENTCOMINT *ptComInt;
	char *pszWord;
	int nWords;
	size_t nCommand;

	nCommand = strlen(pszCommand);
	if (ChatCommandDiffers(pszText, pszCommand) || pszText[nCommand] != ' ' && pszText[nCommand] != 0)
		return FALSE;

	char szSpace[] = " ";
	nWords = 0;
	for (pszWord = strtok(pszText, szSpace); pszWord; pszWord = strtok(NULL, szSpace))
	{
		if (nWords >= 2)
			break;
		nWords++;
	}
	if (nWords != 1)
	{
		char szUsage[256];
		SCMD_1F tCmd;

		tCmd.bKind = 4;
		tCmd.bColor = 3;
		sprintf(szUsage, "<BattleNet>: Correct usage is: %s", pszCommand);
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
			tCmd.bColor = 3;
			sprintf(szUsage, "<BattleNet>: Correct usage is: %s (name) (message)", pszCommand);
			memcpy(tCmd.szText, szUsage, 256);
			UITextShowPlayerChat(&tCmd);
			return TRUE;
		}
		if (dwTryRoster)
		{
			for (ptRoster = RosterGetNext(NULL); ptRoster; ptRoster = RosterGetNext(ptRoster))
			{
				if (!_stricmp(RosterGetName(ptRoster), szName))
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
	if (nLanguage == 7 || nLanguage == 12 || nLanguage == 6 || nLanguage == 9)
		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, pszSrc, 256, (WCHAR *)pwszDest, 256);
	else
		Unicode::win2Unicode(pwszDest, pszSrc, 256);
}

