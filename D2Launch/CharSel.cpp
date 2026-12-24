#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Launch\\Src\\CharSel.cpp"
#include "D2Launch.h"
#include "Macros.h"
#include <time.h>

static BOOL __fastcall CharSelAdd(const char *pszName, const char *pszRealm, const BYTE *pbSummary, FILETIME tTime);
static void __fastcall CharSelFill(void);
static void __fastcall CharSelFreeSelected(void);
void __fastcall CharSelFromList(const char *pszRealm, const BYTE *pbData, BOOL fCache);
BOOL __fastcall CharSelAddEntry(const Unicode *pwszName, const Unicode *pwszRealm, int eType, BYTE bClass);

typedef void *D2LAUNCHSLOTS[8];
typedef char D2LAUNCHNAME[128];

static void *sgptFrameNew;
static void *sgptUp;
static void *sgptSelName;
static void *sgptFrame;
static void *sgptOk;
static void *sgptSelClass;
static void *sgptSelRealm;
static void *sgptDown;
static void *sgptGatewayCanvas;
static void *sgptGatewayList;
static int sganSlotTop[8];
static void *sgptGatewayOkButton;
static void *sgptRealmLabel;
static void *sgptScroll;
static char sgszPickedRealm[128];
static char sgszCurrentRealm[128] = { 0 };
static void *sgptDelete = 0;
static void *sgptExit = 0;
static void *sgptGatewayCancel = 0;
static D2LAUNCHSLOTS sgaptSlotFigure = { 0 };
static void *sgptGatewayTitle = 0;
static BOOL sgfGatewayBox = 0;
static void *sgptNewImage = 0;
static D2LAUNCHSLOTS sgaptSlot = { 0 };
static void *sgptGatewayText = 0;
static D2LAUNCHNAME sgszName = { 0 };
static void *sgptConvert = 0;
static void *sgptRealmButton = 0;
static BOOL sgfOkDisabled = 0;
BOOL gfHardcoreAvailable = 0;
static bool sgfRefusedRealms = false;
static int sgnRequestState = 0;
static char * sgpszRequestRealm = 0;
static DWORD sgdwRequestTime = 0;
static D2CHARSELENTRY * sgptCharList = 0;
static D2CHARSELENTRY * sgptSelected = 0;
static int sgnCharEntries = 0;
static int sgnTop = 0;
static int sgnScroll = 0;
static void *sgptRequestStatus = 0;
static void *sgptMoreNote = 0;
static BOOL sgfNoFreeSlots = 0;
static int sgnFreeSlots = 0;
static int sgnScanned = 0;
static HANDLE sgh1002da68 = 0;
static struct D2CHARCACHE * sgptCharCache = 0;
static DWORD sgdwLastClick = 0;

#define NUM_REFUSED_REALMS	7
Unicode gawszRefusedRealm[NUM_REFUSED_REALMS][128];
static int sgnSelected = -1;
static int sgnNewEntry = -999;
static int sgnMoreEntry = -999;
static int sgnSlots = 5;

struct D2CHARCACHE
{
	DWORD dwHash;
	BYTE *pbData;
	int nExpire;
	D2CHARCACHE *pNext;
};

BYTE * __fastcall CharSelCacheFind(const char *pszRealm)
{
	D2CHARCACHE *ptCache;
	DWORD dwHash;
	int nNow;

	dwHash = SStrHash(pszRealm, 0, 0);
	nNow = GetTickCount();
	for (ptCache = sgptCharCache; ptCache; ptCache = ptCache->pNext)
	{
		if (ptCache->dwHash == dwHash && nNow <= ptCache->nExpire)
			return ptCache->pbData;
	}
	return NULL;
}

void __fastcall CharSelCacheAdd(const char *pszRealm, const BYTE *pbData, int nSize)
{
	D2CHARCACHE *ptCache;
	DWORD dwHash;

	dwHash = SStrHash(pszRealm, 0, 0);
	for (ptCache = sgptCharCache; ptCache; ptCache = ptCache->pNext)
	{
		if (ptCache->dwHash == dwHash)
		{
#line 237
			SMemFree(ptCache->pbData, D2_THIS_FILE, __LINE__, 0);
			ptCache->pbData = (BYTE *)SMemAlloc(nSize, D2_THIS_FILE, __LINE__, 0);
			memcpy(ptCache->pbData, pbData, nSize);
			ptCache->nExpire = GetTickCount() + 300000;
			return;
		}
	}
#line 246
	ptCache = (D2CHARCACHE *)SMemAlloc(sizeof(D2CHARCACHE), D2_THIS_FILE, __LINE__, 0);
	ptCache->dwHash = dwHash;
	ptCache->pbData = (BYTE *)SMemAlloc(nSize, D2_THIS_FILE, __LINE__, 0);
	memcpy(ptCache->pbData, pbData, nSize);
	ptCache->nExpire = GetTickCount() + 300000;
	ptCache->pNext = sgptCharCache;
	sgptCharCache = ptCache;
}

void __fastcall CharSelCacheFree(void)
{
	D2CHARCACHE *ptCache;
	D2CHARCACHE *ptNext;

	ptCache = sgptCharCache;
	while (ptCache)
	{
		ptNext = ptCache->pNext;
#line 264
		SMemFree(ptCache->pbData, D2_THIS_FILE, __LINE__, 0);
		SMemFree(ptCache, D2_THIS_FILE, __LINE__, 0);
		ptCache = ptNext;
	}
	sgptCharCache = NULL;
	MainMenusFreeShards();
}

static __inline void __fastcall CharSelCloseGateway(void)
{
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		MainMenusDestroyBoxChildren();
		D2WinChildSetEnabled(sgptDelete, sgnCharEntries > 0 && sgnSelected > sgnNewEntry);
		D2WinChildSetEnabled(sgptOk, sgnCharEntries > 0);
		D2WinChildSetEnabled(sgptExit, TRUE);
		D2WinChildSetEnabled(sgptUp, TRUE);
		D2WinChildSetEnabled(sgptDown, TRUE);
		if (FogIsExpansion())
		{
			D2WinChildSetEnabled(sgptConvert, TRUE);
			D2WinChildSetEnabled(sgptNewImage, TRUE);
		}
		sgnSelected = 0;
		CharSelShowSelected();
	}
	sgfGatewayBox = FALSE;
}

BOOL __stdcall CharSelOnGatewayOk(_PARAMS *ptMsg)
{
	SStrCopy(sgszCurrentRealm, sgszPickedRealm, 2147483647);
	SRegSaveString("Diablo II", "Preferred Realm", 0, sgszCurrentRealm);
	CharSelCloseGateway();
	return TRUE;
}

static __inline void __fastcall CharSelAddNew(const Unicode *pwszName)
{
	const Unicode *pwszRealm;

	pwszRealm = (const Unicode *)(geMode == LAUNCHMODE_BATTLENET ? StrGetStringByIndex(5147) : StrGetStringByIndex(5146));
	sgnNewEntry = sgnCharEntries;
	CharSelAddEntry(pwszName, pwszRealm, eNewCharacter, 12);
}

static __inline void __fastcall CharSelAddMore(const Unicode *pwszName)
{
	sgnMoreEntry = sgnCharEntries;
	CharSelAddEntry(pwszName, &Unicode(0), eMoreCharacters, 16);
}

static __inline void __fastcall CharSelLoadBattleNet(char *pszRealm)
{
	BYTE *pbData;

	D2WinClearTextBox(sgptRealmLabel);
	D2WinTextBoxAddColorLineUTF(sgptRealmLabel, pszRealm, 0);
	CharSelFree();
	pbData = CharSelCacheFind(pszRealm);
	if (!pbData)
	{
		if (!gptComInt->pfnIsConnected())
			MainMenusOkBox(StrGetStringByIndex(5347), MainMenusOpen);
		else
		{
			sgnRequestState = 1;
			sgpszRequestRealm = pszRealm;
		}
	}
	else
		CharSelFromList(pszRealm, pbData, FALSE);
}

static __inline void __fastcall CharSelLoadRealm(char *pszRealm)
{
	sgfNoFreeSlots = FALSE;
	if (geMode == LAUNCHMODE_BATTLENET)
		CharSelLoadBattleNet(pszRealm);
	else if (geMode == LAUNCHMODE_SINGLE || geMode == LAUNCHMODE_OPENBATTLENET || geMode == LAUNCHMODE_TCPIP)
	{
		CharSelFree();
		if (!FogIsExpansion())
			CharSelAddNew(StrGetStringByIndex(5145));
		CharSelScan();
	}
	CharSelShowSelected();
	CharSelFill();
}

BOOL __stdcall CharSelOnGatewayCancel(_PARAMS *ptMsg)
{
	CharSelLoadRealm(sgszCurrentRealm);
	CharSelCloseGateway();
	return TRUE;
}

static __inline void __fastcall CharSelDisable(void)
{
	CharSelFreeSelected();
	D2WinClearTextBox(sgptSelName);
	D2WinClearTextBox(sgptSelClass);
	D2WinClearTextBox(sgptSelRealm);
	D2WinChildSetEnabled(sgptDelete, FALSE);
	D2WinChildSetEnabled(sgptOk, FALSE);
	D2WinChildSetEnabled(sgptExit, FALSE);
	D2WinChildSetEnabled(sgptUp, FALSE);
	D2WinChildSetEnabled(sgptDown, FALSE);
	D2WinChildSetVisible(sgptFrame, FALSE);
	if (FogIsExpansion())
	{
		D2WinChildSetEnabled(sgptConvert, FALSE);
		D2WinChildSetEnabled(sgptNewImage, FALSE);
	}
	else
		D2WinChildSetVisible(sgptFrameNew, FALSE);
}

BOOL __stdcall CharSelOnGatewayList(_PARAMS *ptMsg)
{
	const Unicode *pwszLine;

	pwszLine = D2WinTextBoxGetSelectedLine(sgptGatewayList);
	Unicode::toUtf(sgszPickedRealm, pwszLine, 128);
	CharSelLoadRealm(sgszPickedRealm);
	CharSelDisable();
	if (MainMenusIsDoubleClick(ptMsg))
	{
		SStrCopy(sgszCurrentRealm, sgszPickedRealm, 2147483647);
		SRegSaveString("Diablo II", "Preferred Realm", 0, sgszCurrentRealm);
		CharSelCloseGateway();
	}
	return TRUE;
}

BOOL __stdcall CharSelOnGateway(_PARAMS *ptMsg)
{
	const char *pszName;
	int i;

	SStrCopy(sgszPickedRealm, sgszCurrentRealm, 2147483647);
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		if (FogIsExpansion())
		{
			sgptGatewayCanvas = MainMenusCreateBoxChild(108);
			D2WinSetInputChild(sgptGatewayCanvas, TRUE);
			D2WinChildSetOnTop(sgptGatewayCanvas, TRUE);
			sgptGatewayTitle = MainMenusCreateBoxChild(109);
			D2WinChildSetOnTop(sgptGatewayTitle, TRUE);
			sgptGatewayText = MainMenusCreateBoxChild(110);
			D2WinChildSetOnTop(sgptGatewayText, TRUE);
			sgptGatewayList = MainMenusCreateBoxChild(111);
			D2WinChildSetOnTop(sgptGatewayList, TRUE);
			sgptGatewayOkButton = MainMenusCreateBoxChild(112);
			D2WinChildSetOnTop(sgptGatewayOkButton, TRUE);
			sgptGatewayCancel = MainMenusCreateBoxChild(113);
			D2WinChildSetOnTop(sgptGatewayCancel, TRUE);
		}
		else
		{
			sgptGatewayCanvas = MainMenusCreateBoxChild(114);
			D2WinSetInputChild(sgptGatewayCanvas, TRUE);
			D2WinChildSetOnTop(sgptGatewayCanvas, TRUE);
			sgptGatewayTitle = MainMenusCreateBoxChild(115);
			D2WinChildSetOnTop(sgptGatewayTitle, TRUE);
			sgptGatewayText = MainMenusCreateBoxChild(116);
			D2WinChildSetOnTop(sgptGatewayText, TRUE);
			sgptGatewayList = MainMenusCreateBoxChild(117);
			D2WinChildSetOnTop(sgptGatewayList, TRUE);
			sgptGatewayOkButton = MainMenusCreateBoxChild(118);
			D2WinChildSetOnTop(sgptGatewayOkButton, TRUE);
			sgptGatewayCancel = MainMenusCreateBoxChild(119);
			D2WinChildSetOnTop(sgptGatewayCancel, TRUE);
		}
		D2WinTextBoxAddColorLineUTF(sgptGatewayTitle, "CHANGE REALM", 0);
		D2WinTextBoxAddLineUnicode(sgptGatewayText, StrGetStringByIndex(5300));
		D2WinTextBoxSetLineSpacing(sgptGatewayText, -6, 0);
		i = 0;
		while (TRUE)
		{
			if (i >= MainMenusGetShardCount())
				break;
			pszName = MainMenusGetShardName(i);
			if (!pszName)
				break;
			D2WinTextBoxAddLineUTF(sgptGatewayList, pszName);
			if (!SStrCmpI(sgszCurrentRealm, pszName, 2147483647))
				D2WinTextBoxSetSelectedNum(sgptGatewayList, i);
			i++;
		}
		CharSelDisable();
	}
	sgfGatewayBox = TRUE;
	return TRUE;
}

char * __fastcall CharSelGetRealm(void)
{
	return sgszCurrentRealm;
}

static void __fastcall CharSelFreeSelected(void)
{
	if (sgptSelected)
	{
		if (sgptSelected->eType == eCharacter)
			D2CompFree(sgptSelected->hUnit, TRUE);
#line 668
		D2FREE2(sgptSelected);
		sgptSelected = NULL;
	}
}

static __inline void __fastcall CharSelGetClassName(Unicode *pwszDest, int eClass)	/* FIT: the braces and the default case for the inline size */
{
	switch (eClass)
	{
	case LAUNCHCLASS_AMAZON:
	{
		Unicode::strcpy(pwszDest, StrGetStringByIndex(4011));
		return;
	}
	case LAUNCHCLASS_SORCERESS:
	{
		Unicode::strcpy(pwszDest, StrGetStringByIndex(4010));
		return;
	}
	case LAUNCHCLASS_NECROMANCER:
	{
		Unicode::strcpy(pwszDest, StrGetStringByIndex(4009));
		return;
	}
	case LAUNCHCLASS_PALADIN:
	{
		Unicode::strcpy(pwszDest, StrGetStringByIndex(4008));
		return;
	}
	case LAUNCHCLASS_BARBARIAN:
	{
		Unicode::strcpy(pwszDest, StrGetStringByIndex(4007));
		return;
	}
	case LAUNCHCLASS_DRUID:
	{
		Unicode::strcpy(pwszDest, StrGetStringByIndex(10097));
		return;
	}
	case LAUNCHCLASS_ASSASSIN:
	{
		Unicode::strcpy(pwszDest, StrGetStringByIndex(10098));
		return;
	}
	default:
	{
		Unicode::strcpy(pwszDest, StrGetStringByIndex(5383));
		return;
	}
	}
}

static void __fastcall CharSelFillExpansion(void)
{
	D2CHARSELENTRY *ptCurr;
	const char *pszTitle;
	DWORD dwFlags;
	DWORD fFlag4;
	int nSlot;
	int nX;
	int nY;
	int i;

	ptCurr = sgptCharList;
	nX = 37;
	nY = sganSlotTop[0] - 13;
	i = 0;
	for (nSlot = 0; nSlot < sgnSlots; nSlot++)
		D2WinClearTextBox(sgaptSlot[nSlot]);
	if (sgptRequestStatus)
		D2WinClearTextBox(sgptRequestStatus);
	if (geMode == LAUNCHMODE_BATTLENET && sgnRequestState)
		return;
	for (; ptCurr; ptCurr = ptCurr->ptNext, i++)
	{
		char szText[100];

		if (i < sgnTop || i >= sgnTop + sgnSlots)
		{
			D2CompSetFlags(ptCurr->hUnit, 0);
			continue;
		}
		nSlot = i - sgnTop;
		D2CompSetX(ptCurr->hUnit, nX + 30);
		D2CompSetY(ptCurr->hUnit, nY);
		fFlag4 = ptCurr->wFlags & 4;
		if (ptCurr->wFlags & 8)
			dwFlags = gdwBitMasks[4] | 1;
		else
			dwFlags = gdwInvBitMasks[4] & 1;
		if (fFlag4)
			dwFlags |= gdwBitMasks[5];
		else
			dwFlags &= gdwInvBitMasks[5];
		D2CompSetFlags(ptCurr->hUnit, dwFlags);
		if (ptCurr->eType == eMoreCharacters)
			D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], StrGetStringByIndex(10865), 1, 0);
		else if (ptCurr->eType == eCharacter)
		{
			Unicode wszClass[100];
			szText[0] = '\0';
			pszTitle = D2CompGetTitleOf(ptCurr->bClass, (ptCurr->wFlags >> 8) & 31, fFlag4, ptCurr->wFlags & 32);
			if (pszTitle)
				D2WinTextBoxAddColorLineUTF(sgaptSlot[nSlot], pszTitle, fFlag4 ? 1 : 4);
			strcat(szText, ptCurr->szName);
			if (strlen(ptCurr->szGuildTag) != 0)
				sprintf(szText + strlen(szText), " {%s}", ptCurr->szGuildTag);
			D2WinTextBoxAddColorLineUTF(sgaptSlot[nSlot], szText, fFlag4 ? 1 : 4);
			CharSelGetClassName(wszClass, ptCurr->bClass);
			Unicode wszLine[100];
			Unicode wszLevel[10];
			sprintf(szText, " %d ", ptCurr->wLevel);
			Unicode::win2Unicode(wszLevel, szText, 9);
			Unicode::strcpy(wszLine, StrGetStringByIndex(4057));
			Unicode::strcat(wszLine, wszLevel);
			Unicode::strcat(wszLine, wszClass);
			D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], wszLine, 0, 0);
			if (ptCurr->wFlags & 32)
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], StrGetStringByIndex(22731), 2, 0);
		}
		if (nX == 37)
			nX = 309;
		else
		{
			nX = 37;
			nY += 93;
		}
	}
}

static void __fastcall CharSelFill(void)
{
	char szNew[256];
	D2CHARSELENTRY *ptCurr;
	const char *pszTitle;
	DWORD dwFlags;
	DWORD fFlag4;
	int nSlot;
	int nY;
	int i;

	if (FogIsExpansion())
	{
		CharSelFillExpansion();
		return;
	}
	ptCurr = sgptCharList;
	nY = sganSlotTop[0] - 13;
	i = 0;
	Unicode::toUtf(szNew, StrGetStringByIndex(5145), 256);
	D2WinChildSetVisible(sgptNewImage, FALSE);
	for (nSlot = 0; nSlot < sgnSlots; nSlot++)
		D2WinClearTextBox(sgaptSlot[nSlot]);
	if (sgptRequestStatus)
		D2WinClearTextBox(sgptRequestStatus);
	if (geMode == LAUNCHMODE_BATTLENET && sgnRequestState)
		return;
	for (; ptCurr; ptCurr = ptCurr->ptNext, i++)
	{
		char szText[100];

		if (i < sgnTop || i >= sgnTop + sgnSlots)
		{
			D2CompSetFlags(ptCurr->hUnit, 0);
			continue;
		}
		nSlot = i - sgnTop;
		D2CompSetX(ptCurr->hUnit, 545);
		D2CompSetY(ptCurr->hUnit, nY);
		if (ptCurr->eType == eNewCharacter)
		{
			D2CompSetFlags(ptCurr->hUnit, 0);
			D2WinImageSetPosition(sgptNewImage, 512, sganSlotTop[nSlot] - 3);
			D2WinChildSetVisible(sgptNewImage, TRUE);
			D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], StrGetStringByIndex(5145), 1, 0);
			if (geMode == LAUNCHMODE_BATTLENET && sgfNoFreeSlots)
			{
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], StrGetStringByIndex(5142), 0, 0);
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], StrGetStringByIndex(5143), 0, 0);
			}
			else
			{
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], StrGetStringByIndex(5144), 0, 0);
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], ptCurr->wszRealm, 0, 0);
			}
		}
		else
		{
			fFlag4 = ptCurr->wFlags & 4;
			if (ptCurr->wFlags & 8)
				dwFlags = gdwBitMasks[4] | 1;
			else
				dwFlags = gdwInvBitMasks[4] & 1;
			if (fFlag4)
				dwFlags |= gdwBitMasks[5];
			else
				dwFlags &= gdwInvBitMasks[5];
			D2CompSetFlags(ptCurr->hUnit, dwFlags);
			if (ptCurr->eType == eMoreCharacters)
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], StrGetStringByIndex(10865), 1, 0);
			else
			{
#line 867
				D2ASSERT(ptCurr->eType == eCharacter);
				Unicode wszClass[100];
				szText[0] = '\0';
				pszTitle = D2CompGetTitleOf(ptCurr->bClass, (ptCurr->wFlags >> 8) & 31, fFlag4, ptCurr->wFlags & 32);
				if (pszTitle)
					strcat(szText, pszTitle);
				strcat(szText, ptCurr->szName);
				if (strlen(ptCurr->szGuildTag) != 0)
					sprintf(szText + strlen(szText), " {%s}", ptCurr->szGuildTag);
				D2WinTextBoxAddColorLineUTF(sgaptSlot[nSlot], szText, fFlag4 ? 1 : 4);
				CharSelGetClassName(wszClass, ptCurr->bClass);
				Unicode wszLine[100];
				Unicode wszLevel[10];
				sprintf(szText, " %d ", ptCurr->wLevel);
				Unicode::win2Unicode(wszLevel, szText, 9);
				Unicode::strcpy(wszLine, StrGetStringByIndex(4057));
				Unicode::strcat(wszLine, wszLevel);
				Unicode::strcat(wszLine, wszClass);
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], wszLine, 0, 0);
				if (ptCurr->wFlags & 32)
					D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], StrGetStringByIndex(10875), 2, 0);
			}
		}
		nY += 93;
	}
}

static __inline BOOL __cdecl CharSelClassTest(int nClass)
{
	switch (nClass)
	{
	case 0:
	case 1:
	case 6:
	case 9:
		return FALSE;
	default:
		return TRUE;
	}
}

static BOOL __fastcall CharSelAdd(const char *pszName, const char *pszRealm, const BYTE *pbSummary, FILETIME tTime)
{
	char szText[128];
	D2CHARSELENTRY *ptNode;
	D2CHARSELENTRY *ptLast;
	D2CHARSELENTRY *ptPrev;
	DWORD eMode;
	BYTE bClass;
	WORD wFlags;
	WORD wTitle;
	int i;

#line 926
	ptNode = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
	memcpy(&ptNode->uTime, &tTime, sizeof(tTime));
	SStrCopy(ptNode->szName, pszName, 2147483647);
	if (pszRealm)
		Unicode::win2Unicode(ptNode->wszRealm, pszRealm, 127);
	else
		ptNode->wszRealm[0] = 0;
	ptNode->wField126 = (WORD)D2QSSocketReadSevenBitPair(pbSummary);
	pbSummary += 2;
	if (!sgfRefusedRealms)
	{
		sgfRefusedRealms = true;
		strcpy(szText, "Testv104");
		Unicode::win2Unicode(gawszRefusedRealm[0], szText, 127);
		strcpy(szText, "FatRealm");
		Unicode::win2Unicode(gawszRefusedRealm[1], szText, 127);
		strcpy(szText, "BetaWest");
		Unicode::win2Unicode(gawszRefusedRealm[2], szText, 127);
		strcpy(szText, "BetaEurope");
		Unicode::win2Unicode(gawszRefusedRealm[3], szText, 127);
		strcpy(szText, "BetaUSWest");
		Unicode::win2Unicode(gawszRefusedRealm[4], szText, 127);
		strcpy(szText, "BetaUSEast");
		Unicode::win2Unicode(gawszRefusedRealm[5], szText, 127);
		strcpy(szText, "BetaAsia");
		Unicode::win2Unicode(gawszRefusedRealm[6], szText, 127);
	}
	for (i = 0; i < NUM_REFUSED_REALMS; i++)
	{
		if (Unicode::strcmp(ptNode->wszRealm, gawszRefusedRealm[i]) == 0)
		{
			char szCharName[128];
			Unicode::unicode2Win(szText, ptNode->wszRealm, 127);
			sprintf(szCharName, "%s,%s", szText, ptNode->szName);
			gptComInt->pfnDeleteCharacter(szCharName);
			SaveLoadDelete(ptNode->szName, szText);
			return FALSE;
		}
	}
	for (i = 0; i < 11; i++)
		ptNode->abGfx[i] = *pbSummary++;
	for (; i < 16; i++)
		ptNode->abGfx[i] = 255;
	ptNode->bClass = (BYTE)(*pbSummary++ - 1);
	for (i = 0; i < 11; i++)
		ptNode->abColors[i] = *pbSummary++;
	for (; i < 16; i++)
		ptNode->abColors[i] = 255;
	ptNode->ptNext = NULL;
	ptNode->wLevel = *pbSummary++;
	ptNode->wFlags = (WORD)D2QSSocketReadSevenBitPair(pbSummary);
	pbSummary += 2;
	ptNode->wGuildFlags = (WORD)D2QSSocketReadSevenBitPair(pbSummary);
	pbSummary += 2;
	ptNode->bEmblemIcon = *pbSummary++;
	ptNode->bEmblemIcon = ptNode->bEmblemIcon == 255 ? 0 : ptNode->bEmblemIcon;
	ptNode->bEmblemColor1 = *pbSummary++;
	ptNode->bEmblemColor1 = ptNode->bEmblemColor1 == 255 ? 0 : ptNode->bEmblemColor1;
	ptNode->bEmblemColor2 = *pbSummary++;
	ptNode->bEmblemColor2 = ptNode->bEmblemColor2 == 255 ? 0 : ptNode->bEmblemColor2;
	strncpy(ptNode->szGuildTag, (const char *)pbSummary, 3);

	bClass = ptNode->bClass;
	wFlags = ptNode->wFlags;
	if (wFlags & 4)
	{
		if (wFlags & 8)
		{
			bClass = CharSelClassTest(ptNode->bClass) ? 9 : 8;
			eMode = 5;
		}
		else
			eMode = 1;
	}
	else
		eMode = 5;
	ptNode->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(bClass, eMode, ptNode->abGfx, ptNode->abColors);
	if (!ptNode->hUnit)
	{
		for (i = 0; i < 16; i++)
		{
			ptNode->abGfx[i] = 0;
			ptNode->abColors[i] = 255;
		}
		ptNode->abGfx[1] = 1;
		ptNode->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(7, 5, ptNode->abGfx, ptNode->abColors);
	}
#line 1085
	D2ASSERT(ptNode->hUnit);
	ptNode->eType = eCharacter;
	if (ptNode->bEmblemIcon)
		D2CompSetEmblem(ptNode->hUnit, ptNode->bEmblemIcon, ptNode->bEmblemColor1, ptNode->bEmblemColor2);
	D2CompSetDirection(ptNode->hUnit, 0);
	D2CompSetFrame(ptNode->hUnit, 0);
	D2CompSetMode(ptNode->hUnit, 5);
	if (sgptCharList)
	{
		ptLast = sgptCharList;
		ptPrev = NULL;
		if (FogIsExpansion())
		{
			while (ptLast)
			{
				if (tTime.dwHighDateTime > ptLast->uTime.HighPart || (tTime.dwHighDateTime == ptLast->uTime.HighPart && tTime.dwLowDateTime > ptLast->uTime.LowPart))
					break;
				ptPrev = ptLast;
				ptLast = ptLast->ptNext;
			}
			if (ptPrev)
			{
				ptNode->ptNext = ptPrev->ptNext;
				ptPrev->ptNext = ptNode;
			}
			else
			{
				ptNode->ptNext = sgptCharList;
				sgptCharList = ptNode;
			}
		}
		else
		{
			while (ptLast->ptNext)
				ptLast = ptLast->ptNext;
			ptLast->ptNext = ptNode;
		}
	}
	else
		sgptCharList = ptNode;
	sgnCharEntries++;
	CharSelFill();
	wTitle = (WORD)(ptNode->wFlags & 7936);
	if ((wTitle >= 1024 && !(ptNode->wFlags & 32)) || wTitle >= 1280 || (ptNode->wFlags & 4))
		gfHardcoreAvailable = TRUE;
	return TRUE;
}

BOOL __stdcall CharSelWaitLoop(DWORD dwArg)
{
	if (WaitForSingleObject(sgh1002da68, 0) == WAIT_OBJECT_0)
		D2WinQuitLoop();
	return TRUE;
}

void __fastcall CharSelNameOfFile(const char *pszFile)
{
	char *pszName;

	pszName = sgszName;
	while (*pszFile != '\0' && *pszFile != '.')
		*pszName++ = *pszFile++;
	*pszName = '\0';
}

void __fastcall CharSelFree(void)
{
	D2CHARSELENTRY *ptEntry;
	D2CHARSELENTRY *ptNext;
	D2COMPOSITEUNIT *hUnit;

	ptEntry = sgptCharList;
	while (ptEntry)
	{
		hUnit = ptEntry->hUnit;
		ptNext = ptEntry->ptNext;
		D2CompFree(hUnit, TRUE);
#line 1164
		D2FREE2(ptEntry);
		ptEntry = ptNext;
	}
	sgptCharList = NULL;
	sgnCharEntries = 0;
	sgnTop = 0;
	sgfNoFreeSlots = FALSE;
	CharSelFreeSelected();
}

BOOL __fastcall CharSelNameValid(const char *pszName)
{
	int nLength;

	nLength = strlen(pszName);
	if (nLength < 2 || nLength >= 16 || pszName[nLength - 1] == '-' || pszName[0] == '_')
		return FALSE;
	return TRUE;
}

BOOL __fastcall CharSelScan(void)
{
	char szPattern[1024];
	char szSave[1024];
	BYTE abSummary[256];
	WIN32_FIND_DATAA tFind;
	HANDLE hFind;

	sgnScanned = 0;
	SafesockGetSavePath(szSave, 1024);
	sprintf(szPattern, "%s*.d2s", szSave);
	hFind = FindFirstFileA(szPattern, &tFind);
	if (hFind != INVALID_HANDLE_VALUE)
	{
		do
		{
			CharSelNameOfFile(tFind.cFileName);
			if (CharSelNameValid(sgszName) && SaveLoadSummary(sgszName, abSummary))
			{
				CharSelAdd(sgszName, NULL, abSummary, tFind.ftLastWriteTime);
				sgnScanned++;
			}
		} while (FindNextFileA(hFind, &tFind));
		FindClose(hFind);
	}
	return TRUE;
}

static BOOL __fastcall CharSelShowSelectedExpansion(void)
{
	D2CHARSELENTRY *ptNode;
	int nSlot;
	int i;

	ptNode = sgptCharList;
	i = 0;
	if (sgnCharEntries == 0)
		sgnSelected = 0;
	nSlot = sgnSelected - sgnTop;
	if (nSlot >= 0 && nSlot < sgnSlots)
	{
		D2WinImageSetPosition(sgptFrame, nSlot % 2 ? 309 : 37, sganSlotTop[nSlot]);
		D2WinChildSetVisible(sgptFrame, TRUE);
	}
	else
		D2WinChildSetVisible(sgptFrame, FALSE);
	for (; ptNode; i++)
	{
		if (sgnSelected == i)
			break;
		ptNode = ptNode->ptNext;
	}
	D2WinChildSetEnabled(sgptDelete, TRUE);
	if (!ptNode)
	{
		D2WinChildSetEnabled(sgptConvert, FALSE);
		D2WinChildSetEnabled(sgptDelete, FALSE);
		D2WinChildSetVisible(sgptFrame, FALSE);
		return TRUE;
	}
	D2WinChildSetEnabled(sgptConvert, TRUE);
	if (ptNode->wFlags & 32)
		D2WinChildSetEnabled(sgptConvert, FALSE);
	D2WinChildSetEnabled(sgptNewImage, TRUE);
	if (geMode == LAUNCHMODE_BATTLENET && sgfNoFreeSlots)
		D2WinChildSetEnabled(sgptNewImage, FALSE);
	D2WinClearTextBox(sgptSelName);
	D2WinTextBoxAddColorLineUTF(sgptSelName, ptNode->szName, 0);
	return TRUE;
}

BOOL __fastcall CharSelShowSelected(void)
{
	char szText[100];

	D2CHARSELENTRY *ptNode;
	DWORD dwFlags;
	DWORD eMode;
	BYTE bClass;
	int nSlot;
	int i;

	if (FogIsExpansion())
		return CharSelShowSelectedExpansion();
	if (sgnCharEntries == 0)
		sgnSelected = 0;
	nSlot = sgnSelected - sgnTop;
	D2WinChildSetEnabled(sgptDelete, sgnCharEntries > 0 && sgnSelected > sgnNewEntry && sgnSelected != sgnMoreEntry);
	D2WinChildSetEnabled(sgptOk, TRUE);
	if (nSlot >= 0 && nSlot < sgnSlots)
	{
		if (sgnSelected == sgnNewEntry && sgfNoFreeSlots)
		{
			D2WinImageSetPosition(sgptFrameNew, 514, sganSlotTop[nSlot]);
			D2WinChildSetVisible(sgptFrameNew, TRUE);
			D2WinChildSetVisible(sgptFrame, FALSE);
		}
		else
		{
			D2WinImageSetPosition(sgptFrame, 514, sganSlotTop[nSlot]);
			D2WinChildSetVisible(sgptFrame, TRUE);
			D2WinChildSetVisible(sgptFrameNew, FALSE);
		}
	}
	else
	{
		D2WinChildSetVisible(sgptFrame, FALSE);
		D2WinChildSetVisible(sgptFrameNew, FALSE);
	}
	if (sgnTop > 0) D2WinChildSetVisible(sgptUp, 1); else D2WinChildSetVisible(sgptUp, 0);
	if (sgnTop + sgnSlots < sgnCharEntries) D2WinChildSetVisible(sgptDown, 1); else D2WinChildSetVisible(sgptDown, 0);
	ptNode = sgptCharList;
	for (i = 0; ptNode; i++)
	{
		if (sgnSelected == i)
			break;
		ptNode = ptNode->ptNext;
	}
	if (!ptNode)
		return TRUE;
	if (sgptSelected)
	{
		if (sgptSelected->eType == eCharacter)
			D2CompFree(sgptSelected->hUnit, TRUE);
#line 1358
		D2FREE2(sgptSelected);
		sgptSelected = NULL;
	}
#line 1362
	sgptSelected = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
	SMemCopy(sgptSelected, ptNode, sizeof(D2CHARSELENTRY));
	sgptSelected->ptNext = NULL;
	if (ptNode->eType == eNewCharacter)
	{
		D2WinClearTextBox(sgptSelName);
		D2WinTextBoxAddColorLineUnicode(sgptSelName, StrGetStringByIndex(5145), 1, 0);
		D2WinClearTextBox(sgptSelClass);
		D2WinClearTextBox(sgptSelRealm);
		return TRUE;
	}
	else if (ptNode->eType == eMoreCharacters)
	{
		D2WinClearTextBox(sgptSelName);
		D2WinTextBoxAddColorLineUnicode(sgptSelName, StrGetStringByIndex(10865), 1, 0);
		D2WinClearTextBox(sgptSelClass);
		D2WinClearTextBox(sgptSelRealm);
	}
	else
	{
	bClass = sgptSelected->bClass;
	if (sgptSelected->wFlags & 4)
	{
		if (sgptSelected->wFlags & 8)
		{
			bClass = CharSelClassTest(bClass) ? 9 : 8;
			eMode = 5;
		}
		else
			eMode = 1;
	}
	else
		eMode = 5;
	sgptSelected->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(bClass, eMode, sgptSelected->abGfx, sgptSelected->abColors);
	if (!sgptSelected->hUnit)
	{
		for (i = 0; i < 16; i++)
		{
			sgptSelected->abGfx[i] = 0;
			sgptSelected->abColors[i] = 255;
		}
		sgptSelected->abGfx[1] = 1;
		sgptSelected->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(7, 5, sgptSelected->abGfx, sgptSelected->abColors);
	}
#line 1413
	D2ASSERT(sgptSelected->hUnit);
	if (sgptSelected->bEmblemIcon)
		D2CompSetEmblem(sgptSelected->hUnit, sgptSelected->bEmblemIcon, sgptSelected->bEmblemColor1, sgptSelected->bEmblemColor2);
	D2CompSetDirection(sgptSelected->hUnit, 0);
	D2CompSetFrame(sgptSelected->hUnit, 0);
	D2CompSetMode(sgptSelected->hUnit, 5);
	D2CompSetX(sgptSelected->hUnit, 280);
	D2CompSetY(sgptSelected->hUnit, 370);
	if (sgptSelected->wFlags & 8)
		dwFlags = gdwBitMasks[4] | 5;
	else
		dwFlags = gdwInvBitMasks[4] & 5;
	if (sgptSelected->wFlags & 4)
		dwFlags |= gdwBitMasks[5];
	else
		dwFlags &= gdwInvBitMasks[5];
	if (sgptSelected->wFlags & 32)
		dwFlags |= gdwBitMasks[12];
	else
		dwFlags &= gdwInvBitMasks[12];
	D2CompSetFlags(sgptSelected->hUnit, dwFlags);
	Unicode wszClass[100];
	D2WinClearTextBox(sgptSelName);
	if (strlen(sgptSelected->szGuildTag) != 0)
	{
		sprintf(szText, "%s {%s}", sgptSelected->szName, sgptSelected->szGuildTag);
		D2WinTextBoxAddColorLineUTF(sgptSelName, szText, 0);
	}
	else
		D2WinTextBoxAddColorLineUTF(sgptSelName, sgptSelected->szName, 0);
	D2WinClearTextBox(sgptSelClass);
	CharSelGetClassName(wszClass, sgptSelected->bClass);
	Unicode wszLine[100];
	Unicode wszLevel[10];
	sprintf(szText, " %d ", ptNode->wLevel);
	Unicode::win2Unicode(wszLevel, szText, 9);
	Unicode::strcpy(wszLine, StrGetStringByIndex(4057));
	Unicode::strcat(wszLine, wszLevel);
	Unicode::strcat(wszLine, wszClass);
	D2WinTextBoxAddColorLineUnicode(sgptSelClass, wszLine, 0, 0);
	D2WinClearTextBox(sgptSelRealm);
	if (sgptSelected->wszRealm[0].wUnit != 0)
		D2WinTextBoxAddColorLineUnicode(sgptSelRealm, sgptSelected->wszRealm, 0, 0);
	else
		D2WinTextBoxAddColorLineUnicode(sgptSelRealm, StrGetStringByIndex(5164), 0, 0);
	if (ptNode->wFlags & 32)
		D2WinChildSetEnabled(sgptOk, FALSE);
	}
	return TRUE;
}

BOOL __stdcall CharSelOnSlot(_PARAMS *ptMsg)
{
	DWORD dwNow;
	int nPrevious;
	int nEntry;
	int i;
	void *ptWindow;

	if (!sgfGatewayBox)
	{
		nPrevious = sgnSelected;
		ptWindow = ptMsg->window;
		for (i = 0; i < sgnSlots; i++)
		{
			if (FogIsExpansion())
			{
				if (ptWindow == sgaptSlotFigure[i] || ptWindow == sgaptSlot[i])
					break;
			}
			else if (ptWindow == sgaptSlot[i])
				break;
		}
		nEntry = sgnTop + i;
		if (sgnCharEntries < nEntry)
			return FALSE;
		sgnSelected = nEntry;
		if (sgnCharEntries <= 0)
			sgnSelected = -1;
		if (ptMsg->dwMessage == WM_LBUTTONDOWN)
		{
			dwNow = GetTickCount();
			if (sgnSelected != -1 && sgnSelected == nPrevious && dwNow - sgdwLastClick < 500)
				return CharSelOnOk(ptMsg);
			sgdwLastClick = dwNow;
		}
		return CharSelShowSelected();
	}
	return TRUE;
}

D2WINCONTROL * __fastcall CharSelDifficultyBox(int nTitle, BOOL fExpansion)
{
	void *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(171);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(170);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(10019), 7, 0);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(167);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(168);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(169);
	D2WinChildSetEnabled(ptChild, FALSE);
	D2WinChildSetOnTop(ptChild, TRUE);
	if ((!fExpansion && nTitle >= 8) || nTitle >= 10)
		D2WinChildSetEnabled(ptChild, TRUE);
	return MainMenusCreateBoxChild(172);
}

BOOL __stdcall CharSelOnOk(_PARAMS *ptMsg)
{
	char szRealm[128];
	D2CHARSELENTRY *ptNode;
	int nTitle;
	int i;

	if (sgfOkDisabled)
		return TRUE;
	gptParams->bDifficulty = 0;
	if (sgnSelected == sgnNewEntry)
	{
		if (geMode != LAUNCHMODE_BATTLENET || !sgfNoFreeSlots)
		{
			MainMenusOnNewCharacter(ptMsg);
			sgnFreeSlots--;
			if (sgnFreeSlots <= 0)
				sgfNoFreeSlots = TRUE;
		}
	}
	else if (sgnSelected == sgnMoreEntry)
	{
		D2WinClearTextBox(sgptMoreNote);
		D2WinTextBoxAddColorLineUnicode(sgptMoreNote, StrGetStringByIndex(10866), 0, 0);
		D2WinTextBoxAddColorLineUnicode(sgptMoreNote, StrGetStringByIndex(10867), 0, 0);
	}
	else if (sgnSelected != -1)
	{
		ptNode = sgptCharList; i = 0;
		if (!ptNode)
			return TRUE;
		while (ptNode && sgnSelected != i)
		{
			ptNode = ptNode->ptNext;
			i++;
		}
		if (!ptNode) return TRUE;
		if ((ptNode->wFlags & 4) && (ptNode->wFlags & 8) && (geMode == LAUNCHMODE_SINGLE || geMode == LAUNCHMODE_TCPIP))
		{
			MainMenusOkBox(StrGetStringByIndex(5304), MainMenusDestroyBoxChildren);
			return TRUE;
		}
		if (geMode == LAUNCHMODE_SINGLE || (geMode == LAUNCHMODE_TCPIP && gptParams->dwGameType == 8))
		{
			nTitle = (ptNode->wFlags >> 8) & 31;
			if ((!(ptNode->wFlags & 32) && nTitle >= 4) || nTitle >= 5)
			{
				CharSelDifficultyBox(nTitle, ptNode->wFlags & 32);
				return TRUE;
			}
		}
		if ((ptNode->wFlags & 32) && !FogIsExpansion())
			return FALSE;
		Unicode::unicode2Win(szRealm, ptNode->wszRealm, 127);
		MainMenusStart(ptNode->szName, ptNode->wFlags, ptNode->bClass, szRealm);
	}
	return TRUE;
}

void __fastcall CharSelStart(DWORD dwUnused, BYTE bDifficulty)
{
	char szRealm[128];
	D2CHARSELENTRY *ptNode;
	int i;

	if (sgnSelected == -1)
		return;
	ptNode = sgptCharList;
	i = 0;
	if (!ptNode)
		return;
	while (ptNode && sgnSelected != i)
	{
		ptNode = ptNode->ptNext;
		i++;
	}
	if (!ptNode)
		return;
	gptParams->bDifficulty = bDifficulty;
	MainMenusDestroyBoxChildren();
	Unicode::unicode2Win(szRealm, ptNode->wszRealm, 127);
	MainMenusStart(ptNode->szName, ptNode->wFlags, ptNode->bClass, szRealm);
}

BOOL __stdcall CharSelOnDifficultyNormal(_PARAMS *ptMsg)
{
	CharSelStart(0, 0);
	return TRUE;
}

BOOL __stdcall CharSelOnDifficultyNightmare(_PARAMS *ptMsg)
{
	CharSelStart(0, 1);
	return TRUE;
}

BOOL __stdcall CharSelOnDifficultyHell(_PARAMS *ptMsg)
{
	CharSelStart(0, 2);
	return TRUE;
}

BOOL __stdcall CharSelOnConvert(_PARAMS *ptMsg)
{
	void *ptChild;

	if (FogIsExpansion())
	{
		MainMenusDestroyBoxChildren();
		ptChild = MainMenusCreateBoxChild(211);
		D2WinSetInputChild(ptChild, TRUE);
		D2WinChildSetOnTop(ptChild, TRUE);
		ptChild = MainMenusCreateBoxChild(212);
		D2WinChildSetOnTop(ptChild, TRUE);
		ptChild = MainMenusCreateBoxChild(213);
		D2WinChildSetOnTop(ptChild, TRUE);
		ptChild = MainMenusCreateBoxChild(214);
		D2WinChildSetOnTop(ptChild, TRUE);
		D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(22734), 0, 0);
		D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(22735), 0, 0);
		D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(22736), 0, 0);
	}
	return TRUE;
}

BOOL __stdcall CharSelOnConvertNo(_PARAMS *ptMsg)
{
	if (FogIsExpansion())
		MainMenusDestroyBoxChildren();
	return TRUE;
}

BOOL __stdcall CharSelOnConvertYes(_PARAMS *ptMsg)
{
	char szRealm[128];
	D2CHARSELENTRY *ptNode;
	const Unicode *pwszRealm;
	int i;

	if (!FogIsExpansion())
		return TRUE;
	ptNode = sgptCharList;
	for (i = 0; ptNode; i++)
	{
		if (sgnSelected == i)
			break;
		ptNode = ptNode->ptNext;
	}
	if (ptNode)
	{
		if (ptNode->wFlags & 32)
			return TRUE;
		pwszRealm = ptNode->wszRealm;
		if (pwszRealm && pwszRealm->wUnit)
		{
			Unicode::unicode2Win(szRealm, pwszRealm, 127);
			if (MainMenusUpgradeCharacter(ptNode->szName, szRealm))
			{
				ptNode->wFlags |= 32;
				CharSelFill();
				MainMenusDestroyBoxChildren();
			}
			else
			{
				if (D2MCPGetStatus() != 123)
				{
					MainMenusOkBox(StrGetStringByIndex(5211), CharSelOpen);
					sgfOkDisabled = FALSE;
					return TRUE;
				}
				Unicode awszText[128];
				Unicode awszName[128];
				Unicode::win2Unicode(awszName, ptNode->szName, 128);
				Unicode::sprintf(128, awszText, StrGetStringByIndex(10075), awszName);
				MainMenusOkBox(awszText, CharSelOpen);
				sgfOkDisabled = FALSE;
				return TRUE;
			}
		}
		else if (SaveLoadConvert(ptNode->szName))
		{
			ptNode->wFlags |= 32;
			CharSelFill();
			MainMenusDestroyBoxChildren();
		}
		else
			MainMenusTextBox(StrGetStringByIndex(21872), CharSelOpen, TRUE);
	}
	D2WinChildSetEnabled(sgptConvert, FALSE);
	return TRUE;
}

BOOL __stdcall CharSelOnDeleteNo(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	return TRUE;
}

BOOL __stdcall CharSelOnDelete(_PARAMS *ptMsg)
{
	void *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(207);
	D2WinSetInputChild(ptChild, TRUE);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(208);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(209);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(210);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, StrGetStringByIndex(5163), 0, 0);
	return TRUE;
}

BOOL __stdcall CharSelOnDeleteYes(_PARAMS *ptMsg)
{
	char szText[128];
	D2CHARSELENTRY *ptNode;
	const Unicode *pwszRealm;
	int i;

	ptNode = sgptCharList;
	i = 0;
	if (ptNode)
	{
		while (ptNode && sgnSelected != i)
		{
			ptNode = ptNode->ptNext;
			i++;
		}
		if (!ptNode)
			return FALSE;
		sgfOkDisabled = TRUE;
		pwszRealm = ptNode->wszRealm;
		if (pwszRealm && pwszRealm[0].wUnit != 0)
		{
			char szRealm[128];
			Unicode::unicode2Win(szRealm, pwszRealm, 127);
			if (MainMenusEnterRealm(ptNode->szName, szRealm))
			{
				sprintf(szText, "%s,%s", szRealm, ptNode->szName);
				gptComInt->pfnDeleteCharacter(szText);
				sgfNoFreeSlots = FALSE;
				sgnFreeSlots++;
				SaveLoadDelete(ptNode->szName, szRealm);
			}
			else
			{
				MainMenusOkBox(StrGetStringByIndex(5211), CharSelOpen);
				sgfOkDisabled = FALSE;
				return TRUE;
			}
		}
		else
			SaveLoadDelete(ptNode->szName, "");
		CharSelOpen();
		sgfOkDisabled = FALSE;
		return TRUE; }
	return FALSE;
}

BOOL __stdcall CharSelOnUp(_PARAMS *ptMsg)
{
	if (sgnTop > 0)
		sgnTop--;
	if (sgnSelected > 0)
		sgnSelected--;
	CharSelFill();
	CharSelShowSelected();
	return TRUE;
}

BOOL __stdcall CharSelOnDown(_PARAMS *ptMsg)
{
	if (sgnTop + sgnSlots < sgnCharEntries)
	{
		if (sgnSelected < sgnCharEntries - 1)
			sgnSelected++;
		sgnTop++;
		CharSelFill();
		CharSelShowSelected();
	}
	return TRUE;
}

BOOL __stdcall CharSelOnScroll(_PARAMS *ptMsg)
{
	int nValue;

	nValue = D2WinTextBoxScrollbarGetValue(sgptScroll);
	if (sgnScroll == nValue)
		return FALSE;
	sgnTop += (nValue - sgnScroll) * 2;
	if (sgnTop < 0)
		sgnTop = 0;
	if (sgnTop >= sgnCharEntries)
		sgnTop = sgnCharEntries - 1;
	sgnScroll = nValue;
	CharSelFill();
	CharSelShowSelected();
	return TRUE;
}

BOOL __stdcall CharSelOnKeyExpansion(_PARAMS *ptMsg)
{
	int nValue;

	if (!(ptMsg->dwMessage == WM_CHAR))
	{
		switch (ptMsg->dwWParam)
		{
		case VK_DOWN:
			if (sgnSelected < sgnCharEntries - 1)
			{
				sgnSelected += 2;
				if (sgnSelected > sgnCharEntries - 1)
					sgnSelected -= 2;
				else if (sgnSelected < sgnTop)
					sgnTop = sgnSelected;
				else if (sgnSelected > sgnSlots + sgnTop - 1)
				{
					if (sgnSelected % 2 == 0)
						sgnTop = sgnSelected - sgnSlots + 2;
					else
						sgnTop = sgnSelected - sgnSlots + 1;
					nValue = D2WinTextBoxScrollbarGetValue(sgptScroll);
					nValue++;
					D2WinTextBoxScrollbarSetValue(sgptScroll, nValue);
				}
			}
			break;
		case VK_UP:
			if (sgnSelected > 0)
			{
				sgnSelected -= 2;
				if (sgnSelected < 0)
					sgnSelected += 2;
				else if (sgnSelected < sgnTop)
				{
					if (sgnSelected % 2 == 0)
						sgnTop = sgnSelected;
					else
						sgnTop = sgnSelected - 1;
					nValue = D2WinTextBoxScrollbarGetValue(sgptScroll);
					nValue--;
					D2WinTextBoxScrollbarSetValue(sgptScroll, nValue);
				}
				else if (sgnSelected > sgnSlots + sgnTop - 1)
					sgnTop = sgnSelected - sgnSlots + 2;
			}
			break;
		case VK_RIGHT:
			if (sgnSelected < sgnCharEntries - 1)
			{
				if (sgnSelected % 2 == 0)
				{
					sgnSelected++;
					if (sgnSelected < sgnTop)
						sgnTop = sgnSelected;
					else if (sgnSelected > sgnSlots + sgnTop - 1)
						sgnTop = sgnSelected - sgnSlots + 1;
				}
			}
			break;
		case VK_LEFT:
			if (sgnSelected > 0)
			{
				if (sgnSelected % 2 != 0)
				{
					sgnSelected--;
					if (sgnSelected < sgnTop)
						sgnTop = sgnSelected;
					else if (sgnSelected > sgnSlots + sgnTop - 1)
						sgnTop = sgnSelected - sgnSlots + 1;
				}
			}
			break;
		case VK_HOME:
			sgnTop = 0;
			sgnSelected = 0;
			break;
		case VK_END:
			if (sgnCharEntries > sgnSlots)
				sgnTop = sgnCharEntries - sgnSlots;
			sgnSelected = sgnCharEntries - 1;
			break;
		}
		CharSelFill();
		CharSelShowSelected();
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall CharSelOnKey(_PARAMS *ptMsg)
{
	if (FogIsExpansion())
		return CharSelOnKeyExpansion(ptMsg);
	/* 1.05: Page Up / Page Down (and the Ctrl test) are gone */
	if (!(ptMsg->dwMessage == WM_CHAR))
	{
		switch (ptMsg->dwWParam)
		{
		case VK_DOWN:
			if (sgnSelected < sgnCharEntries - 1)
			{
				sgnSelected++;
				if (sgnSelected < sgnTop)
					sgnTop = sgnSelected;
				else if (sgnSelected > sgnSlots + sgnTop - 1)
					sgnTop = sgnSelected - sgnSlots + 1;
			}
			break;
		case VK_UP:
			if (sgnSelected > 0)
			{
				sgnSelected--;
				if (sgnSelected < sgnTop)
					sgnTop = sgnSelected;
				else if (sgnSelected > sgnSlots + sgnTop - 1)
					sgnTop = sgnSelected - sgnSlots + 1;
			}
			break;
		case VK_HOME:
			sgnTop = 0;
			sgnSelected = 0;
			break;
		case VK_END:
			if (sgnCharEntries > sgnSlots)
				sgnTop = sgnCharEntries - sgnSlots;
			sgnSelected = sgnCharEntries - 1;
			break;
		}
		CharSelFill();
		CharSelShowSelected();
		return TRUE;
	}
	return FALSE;
}

int CharSelRealmList(void)	/* FIT: external, by the number of dropped addresses */
{
	char *pszName;
	char *pszSummary;
	char *pszText;
	D2LAUNCHERRINFO tState;
	int nMax;
	int nLeft;
	int nFree;
	FILETIME tTime = { 0 };

	if (gptComInt->pfnIsConnected())
	{
		pszText = (char *)gptComInt->pfnRequestCharacterList(0);
		gptComInt->pfnGetError(&tState);
		if (gptComInt->pfnIsConnected() && tState.dwReason == 0)
		{
			if (!pszText)
				return 0;
			pszText += 4;
			nMax = *(DWORD *)pszText;
			pszText += 4;
			nLeft = *(DWORD *)pszText;
			pszText += 4;
			nFree = nMax - nLeft;
			while (nLeft--)
			{
				pszName = pszText;
				pszText += strlen(pszText) + 1;
				pszSummary = pszText;
				pszText += strlen(pszText) + 1;
				if (!CharSelAdd(pszName, NULL, (const BYTE *)pszSummary, tTime))
					nFree++;
			}
			return nFree;
		}
	}
	MainMenusOkBox(StrGetStringByIndex(5347), MainMenusOpen);
	return 0;
}

void __fastcall CharSelFromList(const char *pszRealm, const BYTE *pbData, BOOL fCache)
{
	const char *pszText;
	const char *pszName;
	const char *pszSummary;
	int nCount;
	int nShown;
	DWORD i;

	pszText = (const char *)pbData + 9;
	nCount = *(const WORD *)(pbData + 7);
	if (!FogIsExpansion())
		CharSelAddNew((const Unicode *)StrGetStringByIndex(5145));
	nShown = *(const WORD *)(pbData + 3);
	if (nCount < nShown)
		nShown = nCount;
	for (i = 0; i < (DWORD)nShown; i++)
	{
		FILETIME tTime = { 0, 0 };

		pszName = pszText;
		pszText += strlen(pszText) + 1;
		pszSummary = pszText;
		pszText += strlen(pszText) + 1;
		if (!CharSelAdd(pszName, pszRealm, (const BYTE *)pszSummary, tTime))
		{
			nCount--;
			CharSelCacheFree();
			fCache = FALSE;
		}
	}
	if (fCache != FALSE)
		CharSelCacheAdd(pszRealm, pbData, pszText - (const char *)pbData);
	if ((DWORD)nCount >= *(const WORD *)(pbData + 1))
		sgfNoFreeSlots = TRUE;
	if (*(const WORD *)(pbData + 3) > *(const WORD *)(pbData + 7))
		CharSelAddMore((const Unicode *)StrGetStringByIndex(10865));
	CharSelShowSelected();
}

BOOL __stdcall CharSelOnTimer(_PARAMS *ptMsg)
{
	BYTE *pbData;
	const char *pszName;
	char *pszRealm;
	int i;

	switch (sgnRequestState)
	{
	case 1:
		if (sgfGatewayBox)
			D2WinTextBoxSetLineColor(sgptGatewayList, -1, 4);
		pszRealm = sgpszRequestRealm;
		if (sgfGatewayBox)
		{
			i = 0;
			while (TRUE)
			{
				if (i >= MainMenusGetShardCount())
					break;
				pszName = MainMenusGetShardName(i);
				if (!pszName)
					break;
				if (!SStrCmpI(pszRealm, pszName, 2147483647))
					D2WinTextBoxSetLineColor(sgptGatewayList, i, 1);
				i++;
			}
		}
		MainMenusConnectRealm(sgpszRequestRealm, TRUE);
		sgnRequestState = 2;
		sgdwRequestTime = GetTickCount();
		break;
	case 2:
		D2WinClearTextBox(sgptRequestStatus);
		if (GetTickCount() - sgdwRequestTime > 1000)
			D2WinTextBoxAddColorLineUnicode(sgptRequestStatus, StrGetStringByIndex(10863), 4, 0);
		switch (MainMenusRealmState())
		{
		case 0:
			D2MCPSetLastCharacterData(NULL, 0);
			sgnRequestState = 3;
			if (!ToMCPSendCharacterDataRequest())
			{
				sgnRequestState = 0;
				D2WinClearTextBox(sgptRequestStatus);
				D2WinTextBoxAddColorLineUnicode(sgptRequestStatus, StrGetStringByIndex(10864), 4, 0);
				if (sgfGatewayBox)
					D2WinTextBoxSetLineColor(sgptGatewayList, -1, 4);
				return TRUE;
			}
			break;
		case 2:
			sgnRequestState = 0;
			D2WinClearTextBox(sgptRequestStatus);
			D2WinTextBoxAddColorLineUnicode(sgptRequestStatus, StrGetStringByIndex(10864), 4, 0);
			if (sgfGatewayBox)
				D2WinTextBoxSetLineColor(sgptGatewayList, -1, 4);
			return TRUE;
		}
		return TRUE;
	case 3:
		D2WinClearTextBox(sgptRequestStatus);
		if (GetTickCount() - sgdwRequestTime > 1000)
			D2WinTextBoxAddColorLineUnicode(sgptRequestStatus, StrGetStringByIndex(10863), 4, 0);
		D2MCPPoll();
		pbData = D2MCPGetLastCharacterData();
		if (pbData)
		{
			sgnRequestState = 0;
			if (sgfGatewayBox)
				D2WinTextBoxSetLineColor(sgptGatewayList, -1, 4);
			CharSelFromList(sgpszRequestRealm, pbData, TRUE);
			return TRUE;
		}
		break;
	}
	return TRUE;
}

static __inline BOOL __fastcall CharSelIsShard(const char *pszRealm)
{
	const char *pszName;
	int i;

	i = 0;
	while (TRUE)
	{
		if (i >= MainMenusGetShardCount())
			break;
		pszName = MainMenusGetShardName(i);
		if (!pszName)
			break;
		if (!SStrCmpI(pszRealm, pszName, 2147483647))
			return TRUE;
		i++;
	}
	return FALSE;
}

BOOL __fastcall CharSelOpenRealms(void)
{
	void *ptTimer;
	BNGatewayAccess *ptGateways;
	int nGateway;

	sgnRequestState = 0;
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		MainMenusLoadShards();
		switch (MainMenusGetShardCount())
		{
		case -1:
			BNetLeave();
			MainMenusOkBox(StrGetStringByIndex(5347), MainMenusOpen);
			return FALSE;
		case 0:
			BNetLeave();
			MainMenusOkBox(StrGetStringByIndex(5290), MainMenusOpen);
			return FALSE;
		}
		ptTimer = MainMenusCreateChild(121);
		D2WinTimerDisableKey(ptTimer);
		D2WinTimerSetPeriodic(ptTimer);
		sgptRequestStatus = MainMenusCreateChild(147);
		sgptMoreNote = MainMenusCreateChild(148);
		MainMenusCreateChild(104);
		sgptRealmButton = MainMenusCreateChild(106);
		sgptRealmLabel = MainMenusCreateChild(107);
		D2WinTextBoxAddColorLineUnicode(MainMenusCreateChild(105), StrGetStringByIndex(10856), 4, 0);
		if (!SRegLoadString("Diablo II", "Preferred Realm", 0, sgszCurrentRealm, 128) || !CharSelIsShard(sgszCurrentRealm))
		{
			ptGateways = gptComInt->pfnGetGateways();
			nGateway = ptGateways->nCurrent;
			SStrCopy(sgszCurrentRealm, ptGateways->Realm(nGateway), 2147483647);
			SRegSaveString("Diablo II", "Preferred Realm", 0, sgszCurrentRealm);
			if (!CharSelIsShard(sgszCurrentRealm))
			{
				SStrCopy(sgszCurrentRealm, MainMenusGetShardCount() > 0 ? MainMenusGetShardName(0) : NULL, 2147483647);
				SRegSaveString("Diablo II", "Preferred Realm", 0, sgszCurrentRealm);
			}
		}
	}
	return TRUE;
}

void __fastcall CharSelOpenExpansion(void)
{
	int nMore;
	int i;

	MainMenusClear();
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	sgnCharEntries = 0;
	sgnTop = 0;
	sgnSelected = 0;
	gfHardcoreAvailable = FALSE;
	sgfGatewayBox = FALSE;
	sgptMoreNote = NULL;
	sgptRequestStatus = NULL;
	sgnScroll = 0;
	gptParams->bDifficulty = 0;
	MainMenusCreateChild(160);
	sgptOk = MainMenusCreateChild(161);
	sgptExit = MainMenusCreateChild(162);
	sgptNewImage = MainMenusCreateChild(163);
	sgptConvert = MainMenusCreateChild(164);
	sgptDelete = MainMenusCreateChild(165);
	sgptSelName = MainMenusCreateChild(155);
	D2WinButtonSetSecondText(sgptNewImage, 21796);
	D2WinButtonSetSecondText(sgptConvert, 22730);
	D2WinButtonSetSecondText(sgptDelete, 21796);
	sgptScroll = MainMenusCreateChild(166);
	D2WinTextBoxScrollbarSetTextBox(sgptScroll, 0);
	D2WinTextBoxScrollbarSetScrollProc(sgptScroll, CharSelOnScroll);
	memset(sgaptSlot, 0, sizeof(sgaptSlot));
	sgnSlots = 8;
	for (i = 0; i < sgnSlots; i++)
	{
		if (FogIsExpansion())
		{
			sgaptSlotFigure[i] = MainMenusCreateChild(i + 139);
			D2WinTextBoxAddLineUTF(sgaptSlotFigure[i], " ");
		}
		sgaptSlot[i] = MainMenusCreateChild(i + 131);
		sganSlotTop[i] = i / 2 * 93 + 178;
	}
	sgptFrame = MainMenusCreateChild(149);
	if (!CharSelOpenRealms())
		return;
	D2WinChildSetEnabled(sgptExit, FALSE);
	CharSelLoadRealm(sgszCurrentRealm);
	nMore = sgnCharEntries - sgnSlots;
	if (nMore > 0)
		D2WinTextBoxScrollbarSetMaxValue(sgptScroll, nMore / 2 + (nMore % 2 ? 1 : 0));
	if (D2SoundGetOptionsMusic())
		D2SoundSmpMusicSetState(1);
	D2WinChildSetEnabled(sgptExit, TRUE);
}

void __fastcall CharSelOpen(void)
{
	void *ptTimer;
	BNGatewayAccess *ptGateways;
	int nGateway;
	int nShards;
	int i;

	if (FogIsExpansion())
	{
		CharSelOpenExpansion();
		return;
	}
	MainMenusClear();
	D2WinSetBackground(ghCelCharSelectBckg);
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		MainMenusLoadShards();
		nShards = MainMenusGetShardCount();
		switch (nShards)
		{
		case -1:
			BNetLeave();
			MainMenusOkBox(StrGetStringByIndex(5347), MainMenusOpen);
			return;
		case 0:
			BNetLeave();
			MainMenusOkBox(StrGetStringByIndex(5290), MainMenusOpen);
			return;
		}
	}
	sgnCharEntries = 0;
	sgnTop = 0;
	sgnSelected = 0;
	gfHardcoreAvailable = FALSE;
	sgfGatewayBox = FALSE;
	sgptMoreNote = NULL;
	sgptRequestStatus = NULL;
	sgnRequestState = 0;
	ptTimer = MainMenusCreateChild(121);
	D2WinTimerDisableKey(ptTimer);
	D2WinTimerSetPeriodic(ptTimer);
	gptParams->bDifficulty = 0;
	sgptExit = MainMenusCreateChild(123);
	sgptDelete = MainMenusCreateChild(124);
	D2WinChildSetEnabled(sgptDelete, FALSE);
	sgptOk = MainMenusCreateChild(125);
	sgptUp = MainMenusCreateChild(152);
	sgptDown = MainMenusCreateChild(153);
	D2WinChildSetVisible(sgptUp, FALSE);
	D2WinChildSetVisible(sgptDown, FALSE);
	sgptSelName = MainMenusCreateChild(154);
	sgptSelClass = MainMenusCreateChild(156);
	sgptSelRealm = MainMenusCreateChild(157);
	sgptNewImage = MainMenusCreateChild(158);
	memset(sgaptSlot, 0, sizeof(sgaptSlot));
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		sgnSlots = 4;
		for (i = 0; i < sgnSlots; i++)
		{
			sgaptSlot[i] = MainMenusCreateChild(i + 127);
			sganSlotTop[i] = i * 93 + 246;
		}
		sgptRequestStatus = MainMenusCreateChild(151);
		sgptMoreNote = MainMenusCreateChild(120);
		D2WinButtonSetRect(sgptUp, 634, 143, 29, 20);
		MainMenusCreateChild(100);
		sgptRealmButton = MainMenusCreateChild(102);
		sgptRealmLabel = MainMenusCreateChild(103);
		D2WinTextBoxAddColorLineUnicode(MainMenusCreateChild(101), StrGetStringByIndex(10856), 4, 0);
		if (!SRegLoadString("Diablo II", "Preferred Realm", 0, sgszCurrentRealm, 128) || !CharSelIsShard(sgszCurrentRealm))
		{
			ptGateways = gptComInt->pfnGetGateways();
			nGateway = ptGateways->nCurrent;
			SStrCopy(sgszCurrentRealm, ptGateways->Realm(nGateway), 2147483647);
			SRegSaveString("Diablo II", "Preferred Realm", 0, sgszCurrentRealm);
			if (!CharSelIsShard(sgszCurrentRealm))
			{
				SStrCopy(sgszCurrentRealm, MainMenusGetShardCount() > 0 ? MainMenusGetShardName(0) : NULL, 2147483647);
				SRegSaveString("Diablo II", "Preferred Realm", 0, sgszCurrentRealm);
			}
		}
	}
	else
	{
		sgnSlots = 5;
		for (i = 0; i < sgnSlots; i++)
		{
			sgaptSlot[i] = MainMenusCreateChild(i + 126);
			sganSlotTop[i] = i * 93 + 153;
		}
		D2WinButtonSetRect(sgptUp, 634, 50, 29, 20);
	}
	sgptFrame = MainMenusCreateChild(149);
	sgptFrameNew = MainMenusCreateChild(150);
	D2WinChildSetVisible(sgptFrameNew, FALSE);
	D2WinChildSetEnabled(sgptExit, FALSE);
	CharSelLoadRealm(sgszCurrentRealm);
	if (D2SoundGetOptionsMusic())
		D2SoundSmpMusicSetState(1);
	D2WinChildSetEnabled(sgptExit, TRUE);
}

BOOL __fastcall CharSelAddEntry(const Unicode *pwszName, const Unicode *pwszRealm, int eType, BYTE bClass)
{
	D2CHARSELENTRY *ptNode;
	D2CHARSELENTRY *ptLast;
	int i;

#line 2781
	ptNode = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
	Unicode::toUtf(ptNode->szName, pwszName, 256);
	Unicode::strcpy(ptNode->wszRealm, pwszRealm);
	for (i = 0; i < 16; i++)
		ptNode->abGfx[i] = 0;
	for (i = 0; i < 16; i++)
		ptNode->abColors[i] = 0;
	ptNode->wLevel = 0;
	ptNode->wFlags = 0;
	ptNode->wField126 = 0;
	ptNode->wGuildFlags = 0;
	ptNode->bEmblemIcon = 0;
	ptNode->bEmblemColor1 = 0;
	ptNode->bEmblemColor2 = 0;
	ptNode->hUnit = NULL;
	ptNode->ptNext = NULL;
	ptNode->bClass = bClass;
	for (i = 0; i < 16; i++)
	{
		ptNode->abGfx[i] = 0;
		ptNode->abColors[i] = 255;
	}
	ptNode->abGfx[1] = 1;
	ptNode->hUnit = D2CompCreate(ptNode->bClass, 5, ptNode->abGfx, ptNode->abColors);
	ptNode->eType = eType;
	D2CompSetDirection(ptNode->hUnit, 0);
	D2CompSetFrame(ptNode->hUnit, 0);
	D2CompSetMode(ptNode->hUnit, 5);
	if (!sgptCharList)
		sgptCharList = ptNode;
	else
	{
		ptLast = sgptCharList;
		while (ptLast->ptNext)
			ptLast = ptLast->ptNext;
		ptLast->ptNext = ptNode;
	}
	sgnCharEntries++;
	CharSelFill();
	return TRUE;
}
