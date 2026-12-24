#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Multi\\Src\\ComCallback.cpp"
#include "D2Multi.h"

#define PRODUCT_D2DV		1144144982
#define PRODUCT_D2ST		1144148820
#define PRODUCT_D2XP		1144150096
#define PRODUCT_DRHS		1146308690
#define PRODUCT_DRTL		1146246220
#define PRODUCT_DTST		1146377044
#define PRODUCT_SSHR		1397966930
#define PRODUCT_STAR		1398030674
#define PRODUCT_JSTR		1246975058
#define PRODUCT_SEXP		1397053520
#define PRODUCT_W2BN		1462911566
#define PRODUCT_CHAT		1128808788
#define PRODUCT_UNKNOWN		1431194446

struct D2CHATCHARNAME
{
 	char		szAccount[50];
 	char		szChar[18];
 	D2CHATCHARNAME	*ptNext;
};

struct D2CHATEVENT
{
 	DWORD		dwEvent;
 	DWORD		dwFlags;
 	DWORD		field_08;
 	DWORD		unobserved_0c[3];
 	char		szName[1];
};

typedef char COMMYNAME[16];
typedef char COMCHANNEL[128];
typedef char COMTEMPFILE[260];

char gchBlank = 0;
static COMMYNAME sgszMyName = { 0 };
static COMCHANNEL sgszChannel = { 0 };
static COMTEMPFILE sgszTempFile = { 0 };
static D2CHATUSER *sgptUsers = 0;
static D2CHATCHARNAME *sgptCharNames = 0;
static int sgnCharNames = 0;
static int sgnUserCount = 0;
static int sgnUserTop = 0;
D2CHATUSER *gptSelectedUnit = 0;
static DWORD sgdwSelectTick = 0;
static DWORD sgdwLastCommandTick = 0;
static BOOL sgfRandSeeded = 0;

static int sgnSelectedRow = -1;

extern void __fastcall ComCallbackScrollUsersFrom(int nLines, int nOld);
static void __fastcall ComCallbackLayoutUsers(void);
static D2CHATUSER * __fastcall ComCallbackAddUser(const char *pszName, const char *pszText, DWORD dwFlags);
static void __fastcall ComCallbackStripTag(Unicode *pszSrc);
static void __fastcall ComCallbackAddLine(const char *pszLine, int nColor);
static BYTE __fastcall ComCallbackParseUser(D2CHATUSER *ptNode, const char *pszName, const BYTE *pbText, DWORD dwFlags);
static void __fastcall ComCallbackSetUserData(D2CHATUSER *ptNode);

static PFNCOMEVENT sgapfnEvents[NUM_COMEVENTS] =
{
	ComCallbackEventNone,
	ComCallbackEventUser,
	ComCallbackEventJoin,
	ComCallbackEventLeave,
	ComCallbackEventWhisper,
	ComCallbackEventTalk,
	ComCallbackEventInfo,
	ComCallbackEventChannel,
	ComCallbackEventFalse,
	ComCallbackEventFlags,
	ComCallbackEventWhisperSent,
	ComCallbackEventFalse,
	ComCallbackEventFalse,
	ComCallbackEventChannelFull,
	ComCallbackEventChannelEmpty,
	ComCallbackEventChannelRestricted,
	ComCallbackEventFalse,
	ComCallbackEventFalse,
	ComCallbackEventInfo,
	ComCallbackEventError,
	ComCallbackEventFalse,
	ComCallbackEventInfo,
	ComCallbackEventInfo,
	ComCallbackEventEmote,
};

const char * __fastcall ChatDlgGetAccountName(const char *pszName)
{
	const char *pszAccount;

	pszAccount = SStrChr(pszName, '*');
	if (pszAccount && *++pszAccount)
		return pszAccount;
	return pszName;
}

void __fastcall ChatDlgGetCharName(const char *pszName, char *pszChar)
{
	const char *pszStar;

	if (*pszName != '*')
	{
		pszStar = SStrChr(pszName, '*');
		if (pszStar)
		{
			memcpy(pszChar, pszName, pszStar - pszName);
			pszChar[pszStar - pszName] = 0;
			return;
		}
	}
	SStrCopy(pszChar, pszName, 2147483647);
}

BOOL __fastcall ComCallbackPump(void)
{
	struct
	{
		int nKind;
		DWORD dwWritten;
		union
		{
			BYTE abData[288];
			char szName[288];
			D2CHATEVENT tEvent;
			BNAD tAd;
		} u;
		char szTempFile[260];
		char szTempPath[260];
	} t;
	const char *pszText;
	PFNCOMEVENT pfnEvent;
	char *pszExtension;
	HANDLE hFile;

	if (!gptComInt->pfnPop(&t.nKind, t.u.abData))
		return FALSE;
	switch (t.nKind)
	{
	case 0:
		pszText = t.u.tEvent.szName + strlen(t.u.tEvent.szName) + 1;
		pfnEvent = t.u.tEvent.dwEvent < NUM_COMEVENTS ? sgapfnEvents[t.u.tEvent.dwEvent] : NULL;
		if (pfnEvent)
			pfnEvent(t.u.tEvent.dwFlags, t.u.tEvent.field_08, t.u.tEvent.szName, pszText);
		break;
	case 2:
		SStrCopy(sgszMyName, t.u.szName, sizeof(sgszMyName));
		break;
	case 3:
		D2WinSmackClose(gahLobby[16]);
		if (!GetTempPathA(sizeof(t.szTempPath), t.szTempPath))
			strcpy(t.szTempPath, ".");
		if (GetTempFileNameA(t.szTempPath, "BNetAd", 0, t.szTempFile) > 0)
		{
			DeleteFileA(sgszTempFile);
			hFile = SafesockCreateFile(t.szTempFile, GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_FLAG_SEQUENTIAL_SCAN, 0);
			if (hFile != INVALID_HANDLE_VALUE)
			{
				SafesockWriteFile(hFile, t.u.tAd.pbData, t.u.tAd.dwBytes, &t.dwWritten, 0);
				SafesockCloseHandle(hFile);
			}
			pszExtension = strrchr(t.u.tAd.pszFile, '.') + 1;
			D2WinSmackOpen(gahLobby[16], t.szTempFile, tolower(*pszExtension));
			strcpy(sgszTempFile, t.szTempFile);
		}
		gdwAdId = t.u.tAd.dwFirst;
#line 874
		D2FREE2(t.u.tAd.pszFile);
		D2FREE2(t.u.tAd.pszText);
		break;
	}
	return TRUE;
}

void __fastcall ComCallbackScrollUsersFrom(int nLines, int nOld)
{
	int nTop;
	int nLast;
	BOOL fUp;
	BOOL fDown;

	fDown = fUp = FALSE;
	if (sgnUserCount <= USERS_SHOWN)
		sgnUserTop = 0;
	else
	{
		nLast = sgnUserCount - USERS_SHOWN;
		nTop = max(nOld + nLines, 0);
		sgnUserTop = min(nTop, nLast);
		if (sgnUserTop > 0)
			fUp = TRUE;
		if (sgnUserTop < sgnUserCount - USERS_SHOWN)
			fDown = TRUE;
	}
	if (sgnUserTop != nOld)
		ComCallbackLayoutUsers();
	D2WinChildSetEnabled(gahLobby[11], fUp);
	D2WinChildSetEnabled(gahLobby[12], fDown);
	D2WinChildSetEnabled(gahLobby[13], fUp);
	D2WinChildSetEnabled(gahLobby[14], fDown);
}

void __fastcall ComCallbackScrollUsers(int nLines)
{
	ComCallbackScrollUsersFrom(nLines, sgnUserTop);
}

static inline void __fastcall ComCallbackDeselect(void)
{
	DWORD dwFlags;

	if (gptSelectedUnit)
	{
#line 2065
		D2ASSERT(gptSelectedUnit->hUnit);
		dwFlags = D2CompGetFlags(gptSelectedUnit->hUnit);
		D2CompSetFlags(gptSelectedUnit->hUnit, gdwInvBitMasks[10] & dwFlags);
		gptSelectedUnit = NULL;
		sgnSelectedRow = -1;
	}
}

BOOL __stdcall ComCallbackOnUserButton(_PARAMS *ptMsg)
{
	D2CHATUSER *ptCurr;
	DWORD dwTick;
	DWORD dwFlags;
	int nButton;
	int nRow;
	int i;
	BOOL fFound;

	fFound = FALSE;
	for (nButton = 0; nButton < NUM_LOBBY_BUTTONS; nButton++)
	{
		if (ptMsg->window == gahLobbyButtons[nButton])
		{
			fFound = TRUE;
			break;
		}
	}
	if (!fFound)
		return FALSE;
	nRow = sgnUserTop + nButton;
	if (ptMsg->dwMessage == WM_RBUTTONUP)
	{
		for (i = 0, ptCurr = sgptUsers; ptCurr; ptCurr = ptCurr->ptNext, i++)
		{
			if (i == nRow)
			{
				GateClosePanel();
				if (!strcmp(ChatDlgGetAccountName(ptCurr->szName), (const char *)gptParams->abAccountLogin))
					GateShowMyProfile(ptCurr->szCharName, (ptCurr->wCharFlags >> 2) & 1, (ptCurr->wCharFlags >> 5) & 1);
				else
					GateShowProfile(ptCurr->szName, ptCurr->szCharName, (ptCurr->wCharFlags >> 2) & 1, (ptCurr->wCharFlags >> 5) & 1);
				return TRUE;
			}
		}
		return TRUE;
	}
	dwTick = GetTickCount();
	if (nRow == sgnSelectedRow)
	{
		ComCallbackDeselect();
		ComCallbackUpdateButtons();
	}
	else if (nRow < sgnUserCount)
	{
		ComCallbackDeselect();
		ComCallbackUpdateButtons();
		for (i = 0, ptCurr = sgptUsers; ptCurr; ptCurr = ptCurr->ptNext, i++)
		{
			if (i != nRow)
				continue;
#line 313
			D2ASSERT(ptCurr->hUnit);
			dwFlags = D2CompGetFlags(ptCurr->hUnit);
			D2CompSetFlags(ptCurr->hUnit, gdwBitMasks[10] | dwFlags);
			gptSelectedUnit = ptCurr;
			sgnSelectedRow = nRow;
			sgdwSelectTick = dwTick;
			ComCallbackUpdateButtons();
		}
	}
	return TRUE;
}

BOOL __stdcall ComCallbackOnSend(_PARAMS *ptMsg)
{
	char szLine[256];
	const Unicode *pwszLine;

	pwszLine = D2WinEditBoxGetString(ghChatEdit);
	if (pwszLine && Unicode::strlen(pwszLine))
	{
		Unicode::unicode2Win(szLine, pwszLine, sizeof(szLine));
		return ChatDlgSendText(szLine, FALSE);
	}
	return TRUE;
}

BOOL __stdcall ComCallbackOnWhisper(_PARAMS *ptMsg)
{
	char szLine[256];
	const Unicode *pwszLine;

	pwszLine = D2WinEditBoxGetString(ghChatEdit);
	if (pwszLine && Unicode::strlen(pwszLine))
	{
		Unicode::unicode2Win(szLine, pwszLine, sizeof(szLine));
		return ChatDlgSendText(szLine, TRUE);
	}
	return TRUE;
}

BOOL __stdcall ComCallbackOnSquelch(_PARAMS *ptMsg)
{
	char szName[256];
	char szLine[256];
	DWORD dwTick;

	if (gptSelectedUnit)
	{
		strcpy(szName, gptSelectedUnit->szName);
		dwTick = GetTickCount();
		if (dwTick >= sgdwLastCommandTick + 1000)
		{
			sgdwLastCommandTick = dwTick;
			sprintf(szLine, "/squelch *%s", ChatDlgGetAccountName(szName));
			ComCallbackDeselect();
			ComCallbackUpdateButtons();
			if (!gptComInt->pfnIsConnected())
			{
				ChatDlgMessageBox(StrGetStringByIndex(5351), ChatDlgOnLeave);
				return FALSE;
			}
			gptComInt->pfnSend0E(szLine);
			D2WinEditBoxSetStringUnicode(ghChatEdit, 0);
		}
	}
	return TRUE;
}

BOOL __stdcall ComCallbackOnPopup(_PARAMS *ptMsg)
{
	GateOpenPopup();
	ChatDlgFocusChat();
	return TRUE;
}

BOOL __stdcall ComCallbackOnUnsquelch(_PARAMS *ptMsg)
{
	char szName[256];
	char szLine[256];
	DWORD dwTick;

	if (gptSelectedUnit)
	{
		strcpy(szName, gptSelectedUnit->szName);
		dwTick = GetTickCount();
		if (dwTick >= sgdwLastCommandTick + 1000)
		{
			sgdwLastCommandTick = dwTick;
			sprintf(szLine, "/unsquelch *%s", ChatDlgGetAccountName(szName));
			ComCallbackDeselect();
			ComCallbackUpdateButtons();
			if (!gptComInt->pfnIsConnected())
			{
				ChatDlgMessageBox(StrGetStringByIndex(5351), ChatDlgOnLeave);
				return FALSE;
			}
			gptComInt->pfnSend0E(szLine);
			D2WinEditBoxSetStringUnicode(ghChatEdit, 0);
		}
	}
	return TRUE;
}

BOOL __stdcall ComCallbackOnEmote(_PARAMS *ptMsg)
{
	struct
	{
		char szText[300];
		char szLine[300];
	} t;
	const Unicode *pwszLine;
	DWORD dwTick;

	pwszLine = D2WinEditBoxGetString(ghChatEdit);
	if (pwszLine && Unicode::strlen(pwszLine))
	{
		Unicode::unicode2Win(t.szText, pwszLine, sizeof(t.szText));
		if (t.szText[0] != '/')
		{
			dwTick = GetTickCount();
			if (dwTick >= sgdwLastCommandTick + 1000)
			{
				sgdwLastCommandTick = dwTick;
				sprintf(t.szLine, "/me %s", t.szText);
				ChatDlgSendText(t.szLine, FALSE);
			}
		}
	}
	return TRUE;
}

BOOL __stdcall ComCallbackOnAway(_PARAMS *ptMsg)
{
	char szLine[256];
	DWORD dwTick;

	dwTick = GetTickCount();
	if (dwTick >= sgdwLastCommandTick + 1000)
	{
		sgdwLastCommandTick = dwTick;
		sprintf(szLine, "/away Away from the keyboard.");
		if (!gptComInt->pfnIsConnected())
		{
			ChatDlgMessageBox(StrGetStringByIndex(5351), ChatDlgOnLeave);
			return FALSE;
		}
		gptComInt->pfnSend0E(szLine);
		D2WinEditBoxSetStringUnicode(ghChatEdit, 0);
	}
	return TRUE;
}

BOOL __fastcall ComCallbackPlayTempFile(void)
{
	if (sgszTempFile[0] && GetFileAttributesA(sgszTempFile) != INVALID_FILE_ATTRIBUTES)
	{
		D2WinSmackOpen(gahLobby[16], sgszTempFile, 's');
		return TRUE;
	}
	return FALSE;
}

char * __fastcall ComCallbackChannelName(void)
{
	return sgszChannel;
}

BOOL __fastcall ComCallbackEventNone(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	return TRUE;
}

static inline int __fastcall ComCallbackPriority(const D2CHATUSER *ptUser)
{
	if (ptUser->dwFlags & 2)
		return 4;
	if (ptUser->dwFlags & 8)
		return 3;
	if (ptUser->dwFlags & 1)
		return 2;
	if (ptUser->dwFlags & 4)
		return 1;
	return 0;
}

static inline DWORD __fastcall ComCallbackUserFlags(const D2CHATUSER *ptUser, BOOL fShown, int i)
{
	DWORD dwFlags;
	int nNumber;
	int nRank;

	dwFlags = fShown ? 15 : 0;
	if (ptUser->dwFlags & 9)
		dwFlags |= gdwBitMasks[11];
	else
		dwFlags &= gdwInvBitMasks[11];
	if (ptUser->wCharFlags & 8)
		dwFlags |= gdwBitMasks[4];
	else
		dwFlags &= gdwInvBitMasks[4];
	if (ptUser->wCharFlags & 4)
		dwFlags |= gdwBitMasks[5];
	else
		dwFlags &= gdwInvBitMasks[5];
	if (ptUser->wCharFlags & 32)
		dwFlags |= gdwBitMasks[12];
	else
		dwFlags &= gdwInvBitMasks[12];
	nNumber = (ptUser->wCharFlags >> 8) & 31;
	if (ptUser->wCharFlags & 32)
	{
		if (nNumber >= 15)
			nRank = 3;
		else if (nNumber >= 10)
			nRank = 2;
		else
			nRank = nNumber >= 5;
	}
	else if (nNumber >= 12)
		nRank = 3;
	else if (nNumber >= 8)
		nRank = 2;
	else
		nRank = nNumber >= 4;
	if (nRank & 1)
		dwFlags |= gdwBitMasks[6];
	else
		dwFlags &= gdwInvBitMasks[6];
	if (nRank & 2)
		dwFlags |= gdwBitMasks[7];
	else
		dwFlags &= gdwInvBitMasks[7];
	if (fShown && (i & 1))
		dwFlags |= gdwBitMasks[8];
	if (ptUser->dwFlags & 32)
		dwFlags |= gdwBitMasks[9];
	else
		dwFlags &= gdwInvBitMasks[9];
	if (ptUser == gptSelectedUnit)
		dwFlags |= gdwBitMasks[10];
	else
		dwFlags &= gdwInvBitMasks[10];
	return dwFlags;
}

static void __fastcall ComCallbackLayoutUsers(void)
{
	D2CHATUSER *ptSorted;
	D2CHATUSER *ptPrev;
	D2CHATUSER *ptCurr;
	D2CHATUSER *ptUser;
	int nPriority;
	BOOL fInserted;
	DWORD dwFlags;
	int nY;
	int i;

	if (sgptUsers)
	{
		ptSorted = sgptUsers;
		sgptUsers = ptSorted->ptNext;
		ptSorted->ptNext = NULL;
		while (sgptUsers)
		{
			nPriority = ComCallbackPriority(sgptUsers);
			ptPrev = NULL;
			fInserted = FALSE;
			for (ptCurr = ptSorted; ptCurr && !fInserted; )
			{
				if (nPriority > ComCallbackPriority(ptCurr))
				{
					ptUser = sgptUsers;
					sgptUsers = ptUser->ptNext;
					ptUser->ptNext = ptCurr;
					if (ptPrev)
						ptPrev->ptNext = ptUser;
					else
						ptSorted = ptUser;
					fInserted = TRUE;
				}
				else
				{
					ptPrev = ptCurr;
					ptCurr = ptCurr->ptNext;
				}
			}
			if (!fInserted)
			{
				ptUser = sgptUsers;
				ptPrev->ptNext = sgptUsers;
				sgptUsers = sgptUsers->ptNext;
				ptUser->ptNext = NULL;
			}
		}
		sgptUsers = ptSorted;
	}
	for (ptUser = sgptUsers, nY = 70, i = 0; ptUser; ptUser = ptUser->ptNext, i++)
	{
		if (i >= sgnUserTop && i < sgnUserTop + USERS_SHOWN)
		{
			D2CompSetX(ptUser->hUnit, nY);
			dwFlags = ComCallbackUserFlags(ptUser, TRUE, i);
			nY += 60;
		}
		else
			dwFlags = ComCallbackUserFlags(ptUser, FALSE, i);
		D2CompSetFlags(ptUser->hUnit, dwFlags);
	}
}

BOOL __fastcall ComCallbackEventUser(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	ComCallbackAddUser(pszName, pszText, dwFlags);
	return TRUE;
}

static inline void __fastcall ComCallbackClearLook(D2CHATUSER *ptNode)
{
	int i;
	BYTE *pbCodes;
	BYTE *pbColors;

	pbCodes = ptNode->abCodes;
	pbColors = ptNode->abColors;
	for (i = 0; i < (int)sizeof(ptNode->abCodes); i++)
	{
		if (i == 1)
			pbCodes[1] = 1;
		else
			ptNode->abCodes[i] = 0;
		ptNode->abColors[i] = 255;
	}
}

static D2CHATUSER * __fastcall ComCallbackAddUser(const char *pszName, const char *pszText, DWORD dwFlags)
{
	D2CHATUSER *ptNode;
	D2CHATUSER *ptLast;
	BYTE bClass;
	int nMode;
	int nFrames;
	int i;
	char szTitle[256];
	const char *pszNodeName;
	const char *pszNewName;

	for (ptNode = sgptUsers; ptNode; ptNode = ptNode->ptNext)
	{
		pszNodeName = strchr(ptNode->szName, '*');
		pszNodeName = !pszNodeName ? ptNode->szName : pszNodeName + 1;
		pszNewName = strchr(pszName, '*');
		pszNewName = !pszNewName ? pszName : pszNewName + 1;
		if (strcmp(pszNodeName, pszNewName))
			continue;
		ptNode->dwFlags = dwFlags;
		bClass = ComCallbackParseUser(ptNode, pszName, (const BYTE *)pszText, dwFlags);
		SStrCopy(ptNode->szName, pszName, 2147483647);
		nMode = (ptNode->wCharFlags & 4) && !(ptNode->wCharFlags & 8) ? 1 : 5;
		D2CompReset(ptNode->hUnit, bClass, nMode, ptNode->abCodes, ptNode->abColors);
		ComCallbackSetUserData(ptNode);
		ComCallbackLayoutUsers();
		return ptNode;
	}
#line 1684
	ptNode = (D2CHATUSER *)D2ALLOC2(sizeof(D2CHATUSER));
	for (i = 0; i < (int)(sizeof(D2CHATUSER) / sizeof(DWORD)); i++)
		((DWORD *)ptNode)[i] = 0;
	strcpy(ptNode->szName, pszName);
	ptNode->dwFlags = dwFlags;
	bClass = ComCallbackParseUser(ptNode, pszName, (const BYTE *)pszText, dwFlags);
	nMode = 5;
	if ((ptNode->wCharFlags & 4) && !(ptNode->wCharFlags & 8))
		nMode = 1;
	ptNode->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(bClass, nMode, ptNode->abCodes, ptNode->abColors);
	if (!ptNode->hUnit)
	{
		ptNode->bClass = 7;
		ComCallbackClearLook(ptNode);
		ptNode->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(ptNode->bClass, 5, ptNode->abCodes, ptNode->abColors);
	}
#line 1729
	D2ASSERT(ptNode->hUnit);
	if (ptNode->abEmblem[0])
		D2CompSetEmblem(ptNode->hUnit, ptNode->abEmblem[0], ptNode->abEmblem[1], ptNode->abEmblem[2]);
	D2CompSetY(ptNode->hUnit, 571);
	D2CompSetDirection(ptNode->hUnit, 0);
	if (!sgfRandSeeded)
	{
		srand(GetTickCount());
		sgfRandSeeded = TRUE;
	}
	nFrames = D2CompGetFrames(ptNode->hUnit) << 8;
	D2CompSetFrame(ptNode->hUnit, rand() % nFrames);
	ComCallbackSetUserData(ptNode);
	if (sgptUsers)
	{
		for (ptLast = sgptUsers; ptLast->ptNext; ptLast = ptLast->ptNext)
			;
		ptLast->ptNext = ptNode;
	}
	else
		sgptUsers = ptNode;
	ComCallbackAddCharName(ptNode->szName, ptNode->szCharName);
	sgnUserCount++;
	sprintf(szTitle, "%s (%d)", sgszChannel, sgnUserCount);
	Unicode awszTitle[576];
	Unicode::win2Unicode(awszTitle, szTitle, 576);
	ChatDlgSetTitle(awszTitle);
	ComCallbackScrollUsersFrom(0, sgnUserTop);
	ComCallbackLayoutUsers();
	return ptNode;
}

static BOOL ComCallbackClassIsMale(int nClass)
{
	switch (nClass)
	{
	case 0:
	case 1:
	case 6:
	case 9:
		return FALSE;
	}
	return TRUE;
}

static BYTE __fastcall ComCallbackParseUser(D2CHATUSER *ptNode, const char *pszName, const BYTE *pbText, DWORD dwFlags)
{
	int nDescriptionStrLen;
	BOOL fStats;
	BYTE bIcon;
	char *pch;
	int nClass;
	int i;

	bIcon = 7;
	nDescriptionStrLen = (int)strlen((const char *)pbText);
	ptNode->wCharFlags = 0;
	fStats = FALSE;

	if (dwFlags & 2)
		bIcon = 17;
	else if (dwFlags & 8)
		bIcon = 18;
	else if (dwFlags & 1)
		bIcon = 16;
	else if (dwFlags & 4)
		bIcon = 21;
	else if (dwFlags & 5120)
		bIcon = 19;
	else if (nDescriptionStrLen < 4)
		bIcon = 7;
	else
		fStats = TRUE;
	if ((bIcon == 17 || fStats) && nDescriptionStrLen >= 4)
	{
		ptNode->dwProduct = *(const DWORD *)pbText;
		nDescriptionStrLen -= 4;
		pbText += 4;
		switch (ptNode->dwProduct)
		{
		case PRODUCT_DRHS:
		case PRODUCT_DRTL:
		case PRODUCT_DTST:
			if (fStats)
				bIcon = 10;
			break;
		case PRODUCT_SSHR:
		case PRODUCT_STAR:
		case PRODUCT_JSTR:
			if (fStats)
				bIcon = 13;
			break;
		case PRODUCT_SEXP:
			if (fStats)
				bIcon = 14;
			break;
		case PRODUCT_W2BN:
			if (fStats)
				bIcon = 15;
			break;
		case PRODUCT_CHAT:
			if (fStats)
				bIcon = 20;
			break;
		case PRODUCT_D2DV:
		case PRODUCT_D2ST:
		case PRODUCT_D2XP:
			if (!*pbText)
			{
				if (bIcon == 7)
					bIcon = 22;
				ptNode->dwProduct = PRODUCT_UNKNOWN;
				strcpy(ptNode->szCharName, ptNode->szName);
				break;
			}
#line 1366
			D2ASSERT(nDescriptionStrLen > 0);
			for (pch = ptNode->szRealmName; *pbText != ','; )
				*pch++ = *pbText++;
			pbText++;
			*pch = 0;
			for (pch = ptNode->szCharName; *pbText != ','; )
				*pch++ = *pbText++;
			pbText++;
			*pch = 0;
			D2QSSocketReadSevenBitPair(pbText);
			pbText += 2;
			for (i = 0; i < 11; i++)
				ptNode->abCodes[i] = *pbText++;
			for (; i < (int)sizeof(ptNode->abCodes); i++)
				ptNode->abCodes[i] = 255;
			if (ptNode->abCodes[0])
			{
				ptNode->bClass = *pbText++ - 1;
				for (i = 0; i < 11; i++)
					ptNode->abColors[i] = *pbText++;
				for (; i < (int)sizeof(ptNode->abColors); i++)
					ptNode->abColors[i] = 255;
				ptNode->wLevel = *pbText++;
				ptNode->wCharFlags = (WORD)D2QSSocketReadSevenBitPair(pbText);
				pbText += 2;
				if (fStats)
				{
					if ((ptNode->wCharFlags & 12) == 12)
					{
						nClass = ptNode->bClass;
						bIcon = ComCallbackClassIsMale(nClass) ? 8 : 9;
					}
					else
						bIcon = ptNode->bClass;
				}
				ptNode->field_6a = (WORD)D2QSSocketReadSevenBitPair(pbText);
				pbText += 2;
				ptNode->abEmblem[0] = *pbText++;
				ptNode->abEmblem[0] = ptNode->abEmblem[0] == 255 ? 0 : ptNode->abEmblem[0];
				ptNode->abEmblem[1] = *pbText++;
				ptNode->abEmblem[1] = ptNode->abEmblem[1] == 255 ? 0 : ptNode->abEmblem[1];
				ptNode->abEmblem[2] = *pbText++;
				ptNode->abEmblem[2] = ptNode->abEmblem[2] == 255 ? 0 : ptNode->abEmblem[2];
				if (fStats)
					return bIcon;
				break;
			}
		default:
			if (fStats)
			{
				ptNode->dwProduct = PRODUCT_UNKNOWN;
				bIcon = 7;
				strcpy(ptNode->szCharName, ptNode->szName);
			}
			break;
		}
	}
	ComCallbackClearLook(ptNode);
	return bIcon;
}

static void __fastcall ComCallbackSetUserData(D2CHATUSER *ptNode)
{
	char szChar[50];
	const char *pszName;
	WORD wArg;

	Unicode awszName[51];
	Unicode awszChar[17];
	Unicode awszLast[51];
	Unicode awszFirst[32];
	pszName = ptNode->szName;
	if (*pszName == '*')
	{
		Unicode::win2Unicode(awszName, pszName, 50);
		awszChar[0] = 0;
	}
	else
	{
		Unicode awszAccount[50];
		const char *pszStar;
		const char *pszAccount;

		if (*pszName == '*')
			SStrCopy(szChar, pszName, 2147483647);
		else
		{
			pszStar = SStrChr(pszName, '*');
			if (pszStar)
			{
				memcpy(szChar, pszName, pszStar - pszName);
				szChar[pszStar - pszName] = 0;
			}
			else
				SStrCopy(szChar, pszName, 2147483647);
		}
		pszAccount = SStrChr(pszName, '*');
		if (pszAccount && pszAccount[1])
			pszAccount++;
		else
			pszAccount = pszName;
		Unicode::win2Unicode(awszAccount, pszAccount, 50);
		Unicode::win2Unicode(awszName, "*", 50);
		Unicode::strncat(awszName, awszAccount, 50);
		Unicode::win2Unicode(awszChar, szChar, 16);
	}
	Unicode::win2Unicode(awszLast, ptNode->szBracedText, 50);
	Unicode::win2Unicode(awszFirst, ptNode->szRealmName, 32);
	wArg = 0;
	if (ptNode->dwProduct == PRODUCT_D2DV || ptNode->dwProduct == PRODUCT_D2ST || ptNode->dwProduct == PRODUCT_D2XP)
		wArg = ptNode->wLevel;
	D2CompSetUserData(ptNode->hUnit, awszName, awszChar, awszLast, awszFirst, wArg, ptNode->dwProduct);
}

BOOL __fastcall ComCallbackEventJoin(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	D2CHATUSER *ptUser;
	char szLine[500];

	ptUser = ComCallbackAddUser(pszName, pszText, dwFlags);
	if (gfNotify)
	{
		if (strlen(ptUser->szCharName))
			sprintf(szLine, "%s has joined the channel.", ptUser->szCharName);
		else
			sprintf(szLine, "%s has joined the channel.", pszName);

		ComCallbackAddLine(szLine, 5);
	}
	return TRUE;
}

void __fastcall ComCallbackFreeUsers(void)
{
	D2CHATUSER *ptUser;
	D2CHATUSER *ptNext;
	D2CHATCHARNAME *ptName;
	D2CHATCHARNAME *ptNextName;
	char szTitle[256];

	ComCallbackDeselect();
	ComCallbackUpdateButtons();
	for (ptUser = sgptUsers; ptUser; ptUser = ptNext)
	{
		ptNext = ptUser->ptNext;
		D2CompFree(ptUser->hUnit, TRUE);
		ptUser->hUnit = NULL;
#line 2009
		D2FREE2(ptUser);
	}
	sgptUsers = NULL;
	for (ptName = sgptCharNames; ptName; ptName = ptNextName)
	{
		ptNextName = ptName->ptNext;
#line 2017
		D2FREE2(ptName);
	}
	sgptCharNames = NULL;
	sgnCharNames = 0;
	sgnUserCount = 0;
	sprintf(szTitle, "%s (%d)", sgszChannel, sgnUserCount);
	Unicode awszTitle[576];
	Unicode::win2Unicode(awszTitle, szTitle, 576);
	ChatDlgSetTitle(awszTitle);
	ComCallbackScrollUsersFrom(0, 0);
}

extern void __fastcall ComCallbackRemoveUser(D2CHATUSER *ptUser, D2CHATUSER *ptPrev);
__inline void __fastcall ComCallbackRemoveUser(D2CHATUSER *ptUser, D2CHATUSER *ptPrev)
{
	const char *pszChar;
	char szLine[500];

	if (gfNotify)
	{
		pszChar = ptUser->szCharName;
		if (pszChar && strlen(pszChar))
			sprintf(szLine, "%s has left the channel.", pszChar);
		else
			sprintf(szLine, "%s has left the channel.", ptUser->szName);
		ComCallbackAddLine(szLine, 5);
	}
	if (ptPrev)
		ptPrev->ptNext = ptUser->ptNext;
	else
		sgptUsers = ptUser->ptNext;
	if (gptSelectedUnit == ptUser)
	{
		ComCallbackDeselect();
		ComCallbackUpdateButtons();
	}
	D2CompFree(ptUser->hUnit, TRUE);
	ptUser->hUnit = NULL;
#line 1973
	D2FREE2(ptUser);
}

BOOL __fastcall ComCallbackEventLeave(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	D2CHATUSER *ptUser;
	D2CHATUSER *ptPrev;
	char szTitle[256];
	const char *pszNodeName;
	const char *pszLeaveName;

	ptPrev = NULL;
	for (ptUser = sgptUsers; ptUser; ptPrev = ptUser, ptUser = ptUser->ptNext)
	{
		/* 1.08: names compare after their '*' (account) prefix, as in ComCallbackAddUser (1.07 compared the whole names, as 1.05) */
		pszNodeName = strchr(ptUser->szName, '*');
		pszNodeName = !pszNodeName ? ptUser->szName : pszNodeName + 1;
		pszLeaveName = strchr(pszName, '*');
		pszLeaveName = !pszLeaveName ? pszName : pszLeaveName + 1;
		if (!strcmp(pszNodeName, pszLeaveName))
			break;
	}
	if (ptUser)
		ComCallbackRemoveUser(ptUser, ptPrev);
	sgnUserCount--;
	sprintf(szTitle, "%s (%d)", sgszChannel, sgnUserCount);
	{
		Unicode awszLine[576];

		Unicode::win2Unicode(awszLine, szTitle, 576);
		ChatDlgSetTitle(awszLine);
	}
	ComCallbackScrollUsersFrom(0, sgnUserTop);
	ComCallbackLayoutUsers();
	return TRUE;
}

static void __fastcall ComCallbackStripTag(Unicode *pszSrc)
{
	const Unicode *pwszTag;
	Unicode *pwszFound;
	int nLength;

#line 740
	D2ASSERT(Unicode::strlen(pszSrc) < 500);
	pwszTag = StrGetStringByIndex(3994);
	nLength = Unicode::strlen(pwszTag);
	for (pwszFound = Unicode::strstr(pszSrc, pwszTag); pwszFound && pwszFound[nLength]; pwszFound = Unicode::strstr(pszSrc, pwszTag))
		memmove(pwszFound, pwszFound + nLength + 1, (Unicode::strlen(pwszFound) - nLength) * sizeof(WORD));
}

static void __fastcall ComCallbackAddLine(const char *pszLine, int nColor)
{
	Unicode awszLine[576];

	Unicode::win2Unicode(awszLine, pszLine, 576);
	ComCallbackStripTag(awszLine);
	ChatDlgAddLine(awszLine, nColor);
}

BOOL __fastcall ComCallbackEventChannel(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	char szLine[500];
	int i;

	sprintf(szLine, "You have joined channel: %s", pszText);
	ComCallbackAddLine(szLine, 5);
	strcpy(sgszChannel, pszText);
	strcpy((char *)gptParams->szChannel, sgszChannel);
	if (!gptParams->szFirstChannel[0])
		strcpy((char *)gptParams->szFirstChannel, sgszChannel);
	for (i = 0; i < NUM_LOBBY_BUTTONS; i++)
		D2WinChildSetEnabled(gahLobbyButtons[i], TRUE);
	D2WinChildSetVisible(ghUserList, FALSE);
	ComCallbackFreeUsers();
	return TRUE;
}

BOOL __fastcall ComCallbackEventFlags(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	D2CHATUSER *ptUser;
	BYTE bClass;
	int nMode;

	for (ptUser = sgptUsers; ptUser; ptUser = ptUser->ptNext)
	{
		if (strcmp(ptUser->szName, pszName))
			continue;
		ptUser->dwFlags = dwFlags;
		bClass = ComCallbackParseUser(ptUser, pszName, (const BYTE *)pszText, dwFlags);
		SStrCopy(ptUser->szName, pszName, 2147483647);
		nMode = (ptUser->wCharFlags & 4) && !(ptUser->wCharFlags & 8) ? 1 : 5;
		D2CompReset(ptUser->hUnit, bClass, nMode, ptUser->abCodes, ptUser->abColors);
		ComCallbackSetUserData(ptUser);
		ComCallbackLayoutUsers();
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall ComCallbackEventText(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	ComCallbackAddLine(pszText, 0);
	return TRUE;
}

static inline void __fastcall ComCallbackShowLine(const char *pszWho, const char *pszText, int nColor, int nTextColor)
{
	Unicode awszLine[576];
	Unicode awszText[576];

	Unicode::win2Unicode(awszLine, pszWho, 576);
	Unicode::win2Unicode(awszText, pszText, 576);
	ComCallbackStripTag(awszLine);
	ComCallbackStripTag(awszText);
	ComCallbackPrependColor(awszLine, nColor);
	ComCallbackAppendColor(awszLine, nTextColor);
	Unicode::strcat(awszLine, awszText);
	ChatDlgAddLine(awszLine, nTextColor);
}

static inline void __fastcall ComCallbackShowTalk(const char *pszWho, const char *pszText, int nColor, int nTextColor)
{
	char szPrefix[256];

	sprintf(szPrefix, "<%s> ", pszWho);
	ComCallbackShowLine(szPrefix, pszText, nColor, nTextColor);
}

void __fastcall ComCallbackEchoLine(const char *pszLine)
{
	D2CHATUSER *ptUser;
	int nColor;
	int nTextColor;
	char szMe[256];
	char szChar[256];
	char szWho[256];
	char szTitle[256];

	SStrCopy(szMe, gptComInt->pfnGetName(), 2147483647);
	nColor = 4;
	nTextColor = 0;
	for (ptUser = sgptUsers; ptUser; ptUser = ptUser->ptNext)
	{
		if (strcmp(ChatDlgGetAccountName(ptUser->szName), szMe))
			continue;
		SStrCopy(szMe, ptUser->szName, 2147483647);
		if (ptUser->dwFlags & 2)
			nColor = 0;
		else if (ptUser->dwFlags & 1)
		{
			nColor = 3;
			nTextColor = 3;
		}
		else if (ptUser->dwFlags & 8)
		{
			nColor = 3;
			nTextColor = 3;
		}
		break;
	}
	ComCallbackGetNames(szMe, szTitle, szChar);
	if (strlen(szChar))
	{
		if (strlen(szTitle))
			sprintf(szWho, "<%s%s> ", szTitle, szChar);
		else
			sprintf(szWho, "<%s> ", szChar);
	}
	else
		sprintf(szWho, "<%s> ", szMe);
	ComCallbackShowLine(szWho, pszLine, nColor, nTextColor);
}

void __fastcall ComCallbackAddCharName(const char *pszName, const char *pszChar)
{
	D2CHATCHARNAME *ptName;
	D2CHATCHARNAME *ptPrev;
	const char *pszAccount;

	ptPrev = NULL;
	ptName = sgptCharNames;
	pszAccount = ChatDlgGetAccountName(pszName);
	for (; ptName; ptPrev = ptName, ptName = ptName->ptNext)
	{
		if (!strcmp(ChatDlgGetAccountName(ptName->szAccount), pszAccount))
			break;
	}
	if (ptName)
	{
		strcpy(ptName->szChar, pszChar);
		return;
	}
	if (sgnCharNames >= MAX_CHARNAMES)
	{
		ptName = sgptCharNames;
		sgptCharNames = ptName->ptNext;
#line 2284
		D2FREE2(ptName);
		sgnCharNames--;
	}
#line 2288
	ptName = (D2CHATCHARNAME *)D2ALLOC2(sizeof(D2CHATCHARNAME));
	strcpy(ptName->szAccount, pszName);
	strcpy(ptName->szChar, pszChar);
	ptName->ptNext = NULL;
	if (ptPrev)
		ptPrev->ptNext = ptName;
	else
		sgptCharNames = ptName;
	sgnCharNames++;
}

void __fastcall ComCallbackGetNames(const char *pszName, char *pszTitle, char *pszChar)
{
	D2CHATCHARNAME *ptName;
	D2CHATUSER *ptUser;
	const char *pszAt;
	const char *pszStar;
	DWORD dwFlags;

	*pszChar = 0;
	*pszTitle = 0;
	if (*pszName == '*')
	{
		SStrCopy(pszChar, pszName, 2147483647);
		return;
	}
	{
		pszAt = SStrChr(pszName, '@');
		pszStar = SStrChr(pszName, '*');
		if (pszAt && pszStar && pszAt < pszStar)
		{
			SStrCopy(pszChar, pszName, 2147483647);
			*SStrChr(pszChar, '*') = 0;
			return;
		}
		for (ptName = sgptCharNames; ptName; ptName = ptName->ptNext)
			if (!_stricmp(ptName->szAccount, pszName))
				break;
		if (ptName)
		{
			for (ptUser = sgptUsers; ptUser; ptUser = ptUser->ptNext)
				if (!_stricmp(ptUser->szName, pszName))
					break;
			if (ptUser)
			{
				dwFlags = D2CompGetFlags(ptUser->hUnit);
				if ((gdwBitMasks[6] & dwFlags) || (gdwBitMasks[7] & dwFlags))
					SStrCopy(pszTitle, D2CompGetTitle(ptUser->bClass, ((dwFlags >> 5) & 1) * 3 + ((dwFlags >> 7) & 1) * 2 + ((dwFlags >> 6) & 1), (dwFlags >> 12) & 1), 2147483647);
			}
			SStrCopy(pszChar, ptName->szChar, 2147483647);
		}
	}
	ChatDlgGetCharName(pszName, pszChar);
}

BOOL __fastcall ComCallbackEventTalk(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	char szChar[256];
	char szTitle[256];
	D2CHATUSER *ptUser;
	int nColor;
	int nTextColor;

	ComCallbackGetNames(pszName, szTitle, szChar);
	nColor = 4;
	nTextColor = 0;
	for (ptUser = sgptUsers; ptUser; ptUser = ptUser->ptNext)
	{
		if (strcmp(ptUser->szName, pszName))
			continue;
		if (ptUser->dwFlags & 2)
			nColor = 0;
		else if (ptUser->dwFlags & 1)
		{
			nColor = 3;
			nTextColor = 3;
		}
		else if (ptUser->dwFlags & 8)
		{
			nColor = 3;
			nTextColor = 3;
		}
		break;
	}
	if (strlen(szChar))
	{
		char szWho[256];

		if (strlen(szTitle))
			sprintf(szWho, "%s%s", szTitle, szChar);
		else
			strcpy(szWho, szChar);
		ComCallbackShowTalk(szWho, pszText, nColor, nTextColor);
	}
	else
		ComCallbackShowTalk(pszName, pszText, nColor, nTextColor);
	return TRUE;
}

BOOL __fastcall ComCallbackTrue(void)
{
	return TRUE;
}

BOOL __fastcall ComCallbackEventInfo(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	ComCallbackAddLine(pszText, 3);
	return TRUE;
}

BOOL __fastcall ComCallbackEventError(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	char szLine[500];

	sprintf(szLine, "%s %s", pszText, "If you are having problems using Battle.net commands, please click the Help button.");
	ComCallbackAddLine(szLine, 1);
	return TRUE;
}

BOOL __fastcall ComCallbackEventChannelFull(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	char szLine[500];

	sprintf(szLine, "The channel \"%s\" is full. If you are having problems using Battle.net commands, please click the Help button.", pszText);
	ComCallbackAddLine(szLine, 1);
	return TRUE;
}

BOOL __fastcall ComCallbackEventChannelRestricted(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	char szLine[500];

	sprintf(szLine, "The channel \"%s\" is restricted. If you are having problems using Battle.net commands, please click the Help button.", pszText);
	ComCallbackAddLine(szLine, 1);
	return TRUE;
}

BOOL __fastcall ComCallbackEventChannelEmpty(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	gptComInt->pfnSend0C(pszText, TRUE, FALSE);
	ChatDlgClosePanels();
	return TRUE;
}

BOOL __fastcall ComCallbackEventEmote(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	char szChar[256];
	char szTitle[256];
	char szWho[256];
	char szLine[500];

	ComCallbackGetNames(pszName, szTitle, szChar);
	if (strlen(szChar))
	{
		if (strlen(szTitle))
			sprintf(szWho, "%s%s", szTitle, szChar);
		else
			strcpy(szWho, szChar);
		sprintf(szLine, "*%s %s*", szWho, pszText);
		{
			ComCallbackAddLine(szLine, 5);
		}
	}
	else
	{
		sprintf(szLine, "*%s %s*", pszName, pszText);
		{
			ComCallbackAddLine(szLine, 5);
		}
	}
	return TRUE;
}

static inline void __fastcall ComCallbackWhisperLine(char *pszLine, const char *pszWho, const char *pszName, const char *pszText)
{
	const char *pszAccount;

	pszAccount = ChatDlgGetAccountName(pszName);
	strcpy(gszReplyName, pszAccount);
	if (pszWho[0] && (pszWho[0] != '*' || strcmp(ChatDlgGetAccountName(pszWho), ChatDlgGetAccountName(pszAccount))))
		sprintf(pszLine, "%s (*%s) whispers: %s", pszWho, pszAccount, pszText);
	else
		sprintf(pszLine, "%s whispers: %s", pszWho, pszText);
}

void __fastcall ComCallbackWhisperAdd(const char *pszLine)
{
	ComCallbackAddLine(pszLine, 2);
}

BOOL __fastcall ComCallbackEventWhisper(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	char szChar[256];
	char szTitle[256];
	char szWho[256];
	char szLine[500];

	ComCallbackGetNames(pszName, szTitle, szChar);
	if (strlen(szChar))
	{
		if (strlen(szTitle))
			sprintf(szWho, "%s%s", szTitle, szChar);
		else
			strcpy(szWho, szChar);
		ComCallbackWhisperLine(szLine, szWho, pszName, pszText);
		{
			ComCallbackWhisperAdd(szLine);
		}
	}
	else
	{
		ComCallbackWhisperLine(szLine, NULL, pszName, pszText);
		{
			ComCallbackWhisperAdd(szLine);
		}
	}
	return TRUE;
}

BOOL __fastcall ComCallbackEventWhisperSent(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	char szChar[256];
	char szTitle[256];
	char szWho[256];
	char szLine[500];

	ComCallbackGetNames(pszName, szTitle, szChar);
	if (strlen(szChar))
	{
		if (strlen(szTitle))
			sprintf(szWho, "%s%s", szTitle, szChar);
		else
			strcpy(szWho, szChar);
		sprintf(szLine, "You whisper to %s: %s", szWho, pszText);
		{
			ComCallbackWhisperAdd(szLine);
		}
	}
	else
	{
		sprintf(szLine, "You whisper to %s: %s", ChatDlgGetAccountName(pszName), pszText);
		{
			ComCallbackWhisperAdd(szLine);
		}
	}
	return TRUE;
}

BOOL __fastcall ComCallbackEventFalse(DWORD dwFlags, DWORD dwArg, const char *pszName, const char *pszText)
{
	return FALSE;
}

void __fastcall ComCallbackUpdateButtons(void)
{
	const Unicode *pwszLine;
	BOOL fLine;
	DWORD dwSquelched;

	pwszLine = D2WinEditBoxGetString(ghChatEdit);
	fLine = FALSE;
	if (pwszLine && Unicode::strlen(pwszLine))
		fLine = TRUE;
	D2WinChildSetEnabled(gahLobby[5], fLine);
	D2WinChildSetEnabled(gahLobby[0], fLine);
	D2WinChildSetEnabled(gahLobby[1], gptSelectedUnit && fLine);
	dwSquelched = 0;
	if (gptSelectedUnit && gptSelectedUnit->hUnit)
	{
		DWORD dwFlags = D2CompGetFlags(gptSelectedUnit->hUnit);
		dwSquelched = gdwBitMasks[9] & dwFlags;
	}
	D2WinChildSetEnabled(gahLobby[3], gptSelectedUnit && !dwSquelched);
	D2WinChildSetEnabled(gahLobby[4], gptSelectedUnit && dwSquelched);
}

void __fastcall ComCallbackAppendColor(Unicode *pszSrc, int nColor)
{
	char szColor[3];
	Unicode awszCode[512];
	Unicode awszColor[3];

	Unicode::strcpy(awszCode, StrGetStringByIndex(3994));
	wsprintfA(szColor, "%d", nColor);
	Unicode::toUnicode(awszColor, szColor, 2);
	Unicode::strcat(awszCode, awszColor);
	if (!pszSrc[0])
		Unicode::strcpy(pszSrc, awszCode);
	else
	{
#line 2855
		D2ASSERT(Unicode::strlen(pszSrc) < 500);
		Unicode::strcat(pszSrc, awszCode);
	}
}

void __fastcall ComCallbackPrependColor(Unicode *pszSrc, int nColor)
{
	char szColor[3];
	Unicode awszCode[512];
	Unicode awszColor[3];

	Unicode::strcpy(awszCode, StrGetStringByIndex(3994));
	wsprintfA(szColor, "%d", nColor);
	Unicode::toUnicode(awszColor, szColor, 2);
	Unicode::strcat(awszCode, awszColor);
	if (!pszSrc[0])
		Unicode::strcpy(pszSrc, awszCode);
	else
	{
#line 2885
		D2ASSERT(Unicode::strlen(pszSrc) < 500);
		Unicode::strcat(awszCode, pszSrc);
		Unicode::strcpy(pszSrc, awszCode);
	}
}
