#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Launch\\Src\\CharSel.cpp"
#include "D2Launch.h"
#include "D2Macros.h"

static BOOL __fastcall CharSelAdd(const char *pszName, const char *pszRealm, const BYTE *pbSummary);
static void __fastcall CharSelFill(void);
static void __fastcall CharSelFreeSelected(void);
void __fastcall CharSelFromList(const char *pszRealm, const BYTE *pbData, BOOL fCache);
BOOL __fastcall CharSelAddEntry(const Unicode *pwszName, const Unicode *pwszRealm, int eType, BYTE bClass);

typedef D2WINCONTROL *D2LAUNCHSLOTS[5];
typedef char D2LAUNCHNAME[128];

static D2WINCONTROL * sgptFrameNew;
static D2WINCONTROL * sgptUp;
static D2WINCONTROL * sgptSelName;
static D2WINCONTROL * sgptFrame;
static D2WINCONTROL * sgptOk;
static D2WINCONTROL * sgptSelClass;
static D2WINCONTROL * sgptSelRealm;
static D2WINCONTROL * sgptDown;
static D2WINCONTROL * sgptGatewayCanvas;
static D2WINCONTROL * sgptGatewayList;
static int sganSlotTop[5];
static D2WINCONTROL * sgptGatewayOkButton;
static D2WINCONTROL * sgptRealmLabel;
static char sgszPickedRealm[128];
static char sgszCurrentRealm[128] = { 0 };
static D2WINCONTROL * sgptDelete = 0;
static D2WINCONTROL * sgptExit = 0;
static D2WINCONTROL * sgptGatewayCancel = 0;
static D2WINCONTROL * sgptGatewayTitle = 0;
static BOOL sgfGatewayBox = 0;
static D2WINCONTROL * sgptNewImage = 0;
static D2LAUNCHSLOTS sgaptSlot = { 0 };
static D2WINCONTROL * sgptGatewayText = 0;
static D2LAUNCHNAME sgszName = { 0 };
static D2WINCONTROL * sgptRealmButton = 0;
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
static D2WINCONTROL * sgptRequestStatus = 0;
static D2WINCONTROL * sgptMoreNote = 0;
static BOOL sgfNoFreeSlots = 0;
static int sgnFreeSlots = 0;
static int sgnScanned = 0;
static HANDLE sgh1002da68 = 0;
static struct D2CHARCACHE * sgptCharCache = 0;
static DWORD sgdwLastClick = 0;

#define NUM_REFUSED_REALMS	8
Unicode gawszRefusedRealm[NUM_REFUSED_REALMS][128];
static int sgnSelected = -997;
static int sgnNewEntry = -999;
static int sgnMoreEntry = -998;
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
#line 234
			SMemFree(ptCache->pbData, D2_THIS_FILE, __LINE__, 0);
			ptCache->pbData = (BYTE *)SMemAlloc(nSize, D2_THIS_FILE, __LINE__, 0);
			memcpy(ptCache->pbData, pbData, nSize);
			ptCache->nExpire = GetTickCount() + 300000;
			return;
		}
	}
#line 243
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
#line 261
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
		D2WinChildSetEnabled(sgptDelete, sgnCharEntries > 0 && sgnSelected != -997 && sgnSelected != sgnNewEntry && sgnSelected != sgnMoreEntry);
		D2WinChildSetEnabled(sgptOk, sgnCharEntries > 0 && sgnSelected != -997);
		D2WinChildSetEnabled(sgptExit, TRUE);
		D2WinChildSetEnabled(sgptUp, TRUE);
		D2WinChildSetEnabled(sgptDown, TRUE);
		sgnSelected = -997;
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
	CharSelAddEntry(pwszName, pwszRealm, eNewCharacter, 10);
}

static __inline void __fastcall CharSelAddMore(const Unicode *pwszName)
{
	sgnMoreEntry = sgnCharEntries;
	CharSelAddEntry(pwszName, &Unicode(0), eMoreCharacters, 14);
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
			MainMenusOkBox((const WORD *)StrGetStringByIndex(5347), MainMenusOpen);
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
		CharSelAddNew((const Unicode *)StrGetStringByIndex(5145));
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
	D2WinChildSetVisible(sgptFrameNew, FALSE);
}

BOOL __stdcall CharSelOnGatewayList(_PARAMS *ptMsg)
{
	const WORD *pwszLine;

	pwszLine = D2WinTextBoxGetSelectedLine(sgptGatewayList);
	D2LangUnicodetoUtf(sgszPickedRealm, pwszLine, 128);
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
		sgptGatewayCanvas = MainMenusCreateBoxChild(87);
		D2WinSetInputChild(sgptGatewayCanvas);
		sgptGatewayTitle = MainMenusCreateBoxChild(88);
		sgptGatewayText = MainMenusCreateBoxChild(89);
		sgptGatewayList = MainMenusCreateBoxChild(90);
		sgptGatewayOkButton = MainMenusCreateBoxChild(91);
		sgptGatewayCancel = MainMenusCreateBoxChild(92);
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
#line 632
		D2FREE2(sgptSelected);
		sgptSelected = NULL;
	}
}

static __inline void CharSelClassName(Unicode *pwszDest, BYTE bClass)
{
	switch (bClass)
	{
	case LAUNCHCLASS_AMAZON:
		D2LangUnicodestrcpy(pwszDest, (const WORD *)StrGetStringByIndex(4011));
		return;
	case LAUNCHCLASS_SORCERESS:
		D2LangUnicodestrcpy(pwszDest, (const WORD *)StrGetStringByIndex(4010));
		return;
	case LAUNCHCLASS_NECROMANCER:
		D2LangUnicodestrcpy(pwszDest, (const WORD *)StrGetStringByIndex(4009));
		return;
	case LAUNCHCLASS_PALADIN:
		D2LangUnicodestrcpy(pwszDest, (const WORD *)StrGetStringByIndex(4008));
		return;
	case LAUNCHCLASS_BARBARIAN:
		D2LangUnicodestrcpy(pwszDest, (const WORD *)StrGetStringByIndex(4007));
		return;
	}
	D2LangUnicodestrcpy(pwszDest, (const WORD *)StrGetStringByIndex(5383));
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

	ptCurr = sgptCharList;
	nY = sganSlotTop[0] - 13;
	i = 0;
	(void)D2LangUnicodetoUtf(szNew, (const WORD *)StrGetStringByIndex(5145), 256);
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
			D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], (const WORD *)StrGetStringByIndex(5145), 1, 0);
			if (geMode == LAUNCHMODE_BATTLENET && sgfNoFreeSlots)
			{
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], (const WORD *)StrGetStringByIndex(5142), 0, 0);
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], (const WORD *)StrGetStringByIndex(5143), 0, 0);
			}
			else
			{
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], (const WORD *)StrGetStringByIndex(5144), 0, 0);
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
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], (const WORD *)StrGetStringByIndex(10056), 1, 0);
			else
			{
#line 715
				D2ASSERT(ptCurr->eType == eCharacter);
				Unicode wszClass[100];
				szText[0] = '\0';
				pszTitle = D2CompTitleOf(ptCurr->bClass, (ptCurr->wFlags >> 8) & 31, fFlag4);
				if (pszTitle)
					strcat(szText, pszTitle);
				strcat(szText, ptCurr->szName);
				if (strlen(ptCurr->szGuildTag) != 0)
					sprintf(szText + strlen(szText), " {%s}", ptCurr->szGuildTag);
				D2WinTextBoxAddColorLineUTF(sgaptSlot[nSlot], szText, fFlag4 ? 1 : 4);
				CharSelClassName(wszClass, ptCurr->bClass);
				Unicode wszLine[100];
				Unicode wszLevel[10];
				sprintf(szText, " %d ", ptCurr->wLevel);
				Unicode::win2Unicode(wszLevel, szText, 9);
				Unicode::strcpy(wszLine, (const WORD *)StrGetStringByIndex(4057));
				Unicode::strcat(wszLine, wszLevel);
				Unicode::strcat(wszLine, wszClass);
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], wszLine, 0, 0);
			}
		}
		nY += 93;
	}
}

static __inline BOOL __cdecl CharSelClassTest(int nClass)
{
	return nClass < 0 || (nClass > 1 && nClass != 7);
}

static BOOL __fastcall CharSelAdd(const char *pszName, const char *pszRealm, const BYTE *pbSummary)
{
	char szText[128];
	D2CHARSELENTRY *ptNode;
	D2CHARSELENTRY *ptLast;
	DWORD eMode;
	BYTE bClass;
	WORD wFlags;
	int i;

#line 778
	ptNode = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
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
		strcpy(szText, "BlizNorth");
		Unicode::win2Unicode(gawszRefusedRealm[7], szText, 127);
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

	wFlags = ptNode->wFlags;
	bClass = ptNode->bClass;
	if (wFlags & 4)
	{
		if (wFlags & 8)
		{
			bClass = CharSelClassTest(ptNode->bClass) ? 7 : 6;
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
		ptNode->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(5, 5, ptNode->abGfx, ptNode->abColors);
	}
#line 935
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
		while (ptLast->ptNext)
			ptLast = ptLast->ptNext;
		ptLast->ptNext = ptNode;
	}
	else
		sgptCharList = ptNode;
	sgnCharEntries++;
	CharSelFill();
	if ((DWORD)(ptNode->wFlags & 7936) >= 1024 || (ptNode->wFlags & 4))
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
#line 985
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
				CharSelAdd(sgszName, NULL, abSummary);
				sgnScanned++;
			}
		} while (FindNextFileA(hFind, &tFind));
		FindClose(hFind);
	}
	return TRUE;
}

BOOL __fastcall CharSelShowSelected(void)
{
	char szText[100];

	D2CHARSELENTRY *ptNode;
	DWORD dwFlags;
	DWORD eMode;
	BOOL fFrame;
	BOOL fFrameShown;
	BYTE bClass;
	int nSlot;
	int i;

	if (sgnCharEntries == 0)
		sgnSelected = -997;
	nSlot = sgnSelected - sgnTop;
	D2WinChildSetEnabled(sgptDelete, sgnCharEntries > 0 && sgnSelected != -997 && sgnSelected != sgnNewEntry && sgnSelected != sgnMoreEntry);
	D2WinChildSetEnabled(sgptOk, sgnCharEntries > 0 && sgnSelected != -997);
	fFrameShown = TRUE;
	if (sgnSelected != -997 && nSlot >= 0 && nSlot < sgnSlots)
	{
		if (sgnSelected == sgnNewEntry && sgfNoFreeSlots)
		{
			D2WinImageSetPosition(sgptFrameNew, 514, sganSlotTop[nSlot]);
			D2WinChildSetVisible(sgptFrameNew, TRUE);
			D2WinChildSetVisible(sgptFrame, FALSE);
			fFrameShown = FALSE;
		}
		else
		{
			D2WinImageSetPosition(sgptFrame, 514, sganSlotTop[nSlot]);
			fFrame = TRUE;
		}
	}
	else
		fFrame = FALSE;
	if (fFrameShown)
	{
		D2WinChildSetVisible(sgptFrame, fFrame);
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
#line 1126
		D2FREE2(sgptSelected);
		sgptSelected = NULL;
	}
#line 1130
	sgptSelected = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
	SMemCopy(sgptSelected, ptNode, sizeof(D2CHARSELENTRY));
	sgptSelected->ptNext = NULL;
	if (ptNode->eType == eNewCharacter)
	{
		D2WinClearTextBox(sgptSelName);
		D2WinTextBoxAddColorLineUnicode(sgptSelName, (const WORD *)StrGetStringByIndex(5145), 1, 0);
		D2WinClearTextBox(sgptSelClass);
		D2WinClearTextBox(sgptSelRealm);
		return TRUE;
	}
	else if (ptNode->eType == eMoreCharacters)
	{
		D2WinClearTextBox(sgptSelName);
		D2WinTextBoxAddColorLineUnicode(sgptSelName, (const WORD *)StrGetStringByIndex(10056), 1, 0);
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
			bClass = CharSelClassTest(bClass) ? 7 : 6;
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
		sgptSelected->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(5, 5, sgptSelected->abGfx, sgptSelected->abColors);
	}
#line 1181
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
	CharSelClassName(wszClass, sgptSelected->bClass);
	Unicode wszLine[100];
	Unicode wszLevel[10];
	sprintf(szText, " %d ", ptNode->wLevel);
	Unicode::win2Unicode(wszLevel, szText, 9);
	Unicode::strcpy(wszLine, (const WORD *)StrGetStringByIndex(4057));
	Unicode::strcat(wszLine, wszLevel);
	Unicode::strcat(wszLine, wszClass);
	D2WinTextBoxAddColorLineUnicode(sgptSelClass, wszLine, 0, 0);
	D2WinClearTextBox(sgptSelRealm);
	if (sgptSelected->wszRealm[0].wChar != 0)
		D2WinTextBoxAddColorLineUnicode(sgptSelRealm, sgptSelected->wszRealm, 0, 0);
	else
		D2WinTextBoxAddColorLineUnicode(sgptSelRealm, (const WORD *)StrGetStringByIndex(5164), 0, 0);
	}
	return TRUE;
}

BOOL __stdcall CharSelOnSlot(_PARAMS *ptMsg)
{
	DWORD dwNow;
	int nPrevious;
	int nEntry;
	int i;
	D2WINCONTROL *ptWindow;

	if (!sgfGatewayBox)
	{
		nPrevious = sgnSelected;
		ptWindow = ptMsg->window;
		for (i = 0; i < sgnSlots; i++)
		{
			if (ptWindow == sgaptSlot[i])
				break;
		}
		nEntry = sgnTop + i;
		if (sgnCharEntries < nEntry)
			return FALSE;
		sgnSelected = nEntry;
		if (sgnCharEntries <= 0)
			sgnSelected = -997;
		if (ptMsg->dwMessage == WM_LBUTTONDOWN)
		{
			dwNow = GetTickCount();
			if (sgnSelected != -997 && sgnSelected == nPrevious && dwNow - sgdwLastClick < 300)
				return CharSelOnOk(ptMsg);
			sgdwLastClick = dwNow;
		}
		return CharSelShowSelected();
	}
	return TRUE;
}

D2WINCONTROL * __fastcall CharSelDifficultyBox(int nTitle)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(118);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(117);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5157), 7, 0);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(114);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(115);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(116);
	D2WinChildSetEnabled(ptChild, FALSE);
	D2WinChildSetOnTop(ptChild, TRUE);
	if (nTitle >= 8)
		D2WinChildSetEnabled(ptChild, TRUE);
	return MainMenusCreateBoxChild(119);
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
		if (geMode == LAUNCHMODE_BATTLENET && sgfNoFreeSlots)
			return TRUE;
		MainMenusOnNewCharacter(ptMsg);
		sgnFreeSlots--;
		if (sgnFreeSlots > 0)
			return TRUE;
		sgfNoFreeSlots = TRUE;
		return TRUE;
	}
	if (sgnSelected == sgnMoreEntry)
	{
		D2WinClearTextBox(sgptMoreNote);
		D2WinTextBoxAddColorLineUnicode(sgptMoreNote, (const WORD *)StrGetStringByIndex(10057), 0, 0);
		D2WinTextBoxAddColorLineUnicode(sgptMoreNote, (const WORD *)StrGetStringByIndex(10058), 0, 0);
		return TRUE;
	}
	if (sgnSelected == -997)
		return TRUE;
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
		MainMenusOkBox((const WORD *)StrGetStringByIndex(5304), MainMenusDestroyBoxChildren);
		return TRUE;
	}
	if (geMode == LAUNCHMODE_SINGLE || (geMode == LAUNCHMODE_TCPIP && gptParams->dwGameType == 6))
	{
		nTitle = (ptNode->wFlags >> 8) & 31;
		if (nTitle >= 4)
		{
			CharSelDifficultyBox(nTitle);
			return TRUE;
		}
	}
	Unicode::unicode2Win(szRealm, ptNode->wszRealm, 127);
	MainMenusStart(ptNode->szName, ptNode->wFlags, ptNode->bClass, szRealm);
	return TRUE;
}

void __fastcall CharSelStart(DWORD dwUnused, BYTE bDifficulty)
{
	char szRealm[128];
	D2CHARSELENTRY *ptNode;
	int i;

	if (sgnSelected == -997)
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

BOOL __stdcall CharSelOnDeleteNo(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	return TRUE;
}

BOOL __stdcall CharSelOnDelete(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(142);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(143);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(144);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(145);
	D2WinChildSetOnTop(ptChild, TRUE);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5163), 0, 0);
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
		if (pwszRealm && pwszRealm[0].wChar != 0)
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
				MainMenusOkBox((const WORD *)StrGetStringByIndex(5211), CharSelOpen);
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
	if (sgnSelected != -997 && sgnSelected > 0)
		sgnSelected--;
	CharSelFill();
	CharSelShowSelected();
	return TRUE;
}

BOOL __stdcall CharSelOnDown(_PARAMS *ptMsg)
{
	if (sgnTop + sgnSlots < sgnCharEntries)
	{
		if (sgnSelected != -997 && sgnSelected < sgnCharEntries - 1)
			sgnSelected++;
		sgnTop++;
		CharSelFill();
		CharSelShowSelected();
	}
	return TRUE;
}

BOOL __stdcall CharSelOnKey(_PARAMS *ptMsg)
{
	int nSelected;
	BOOL fFirst;

	if (!(ptMsg->dwMessage == WM_CHAR))
	{
		fFirst = FALSE;
		switch (ptMsg->dwWParam)
		{
		case VK_DOWN:
			if (sgnSelected != -997)
			{
				if (sgnSelected >= sgnCharEntries - 1)
					goto refresh;
				nSelected = sgnSelected + 1;
				goto select;
			}
			fFirst = TRUE;
			break;
		case VK_UP:
			if (sgnSelected != -997)
			{
				if (sgnSelected <= 0)
					goto refresh;
				nSelected = sgnSelected - 1;
				goto select;
			}
			fFirst = TRUE;
			break;
		case VK_HOME:
			if (sgnCharEntries > 0)
			{
				sgnTop = 0;
				sgnSelected = 0;
				CharSelFill();
				CharSelShowSelected();
				return TRUE;
			}
			goto refresh;
		case VK_END:
			if (sgnCharEntries > 0)
			{
				if (sgnCharEntries > sgnSlots)
					sgnTop = sgnCharEntries - sgnSlots;
				sgnSelected = sgnCharEntries - 1;
				CharSelFill();
				CharSelShowSelected();
				return TRUE;
			}
			goto refresh;
		}
		if (!fFirst)
			goto refresh;
		nSelected = 0;
	select:
		sgnSelected = nSelected;
		if (sgnSelected < sgnTop)
			sgnTop = sgnSelected;
		else if (sgnSelected > sgnSlots + sgnTop - 1)
			sgnTop = sgnSelected - sgnSlots + 1;
	refresh:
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
				if (!CharSelAdd(pszName, NULL, (const BYTE *)pszSummary))
					nFree++;
			}
			return nFree;
		}
	}
	MainMenusOkBox((const WORD *)StrGetStringByIndex(5347), MainMenusOpen);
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

	nCount = *(const WORD *)(pbData + 7);
	pszText = (const char *)pbData + 9;
	CharSelAddNew((const Unicode *)StrGetStringByIndex(5145));
	nShown = *(const WORD *)(pbData + 3);
	if (nCount < nShown)
		nShown = nCount;
	for (i = 0; i < (DWORD)nShown; i++)
	{
		pszName = pszText;
		pszText += strlen(pszText) + 1;
		pszSummary = pszText;
		pszText += strlen(pszText) + 1;
		if (!CharSelAdd(pszName, pszRealm, (const BYTE *)pszSummary))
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
		CharSelAddMore((const Unicode *)StrGetStringByIndex(10056));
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
			D2WinTextBoxAddColorLineUnicode(sgptRequestStatus, (const WORD *)StrGetStringByIndex(10054), 4, 0);
		switch (MainMenusRealmState())
		{
		case 0:
			D2MCPSetLastCharacterData(NULL, 0);
			sgnRequestState = 3;
			if (!ToMCPSendCharacterDataRequest())
			{
				sgnRequestState = 0;
				D2WinClearTextBox(sgptRequestStatus);
				D2WinTextBoxAddColorLineUnicode(sgptRequestStatus, (const WORD *)StrGetStringByIndex(10055), 4, 0);
				if (sgfGatewayBox)
					D2WinTextBoxSetLineColor(sgptGatewayList, -1, 4);
				return TRUE;
			}
			break;
		case 2:
			sgnRequestState = 0;
			D2WinClearTextBox(sgptRequestStatus);
			D2WinTextBoxAddColorLineUnicode(sgptRequestStatus, (const WORD *)StrGetStringByIndex(10055), 4, 0);
			if (sgfGatewayBox)
				D2WinTextBoxSetLineColor(sgptGatewayList, -1, 4);
			return TRUE;
		}
		return TRUE;
	case 3:
		D2WinClearTextBox(sgptRequestStatus);
		if (GetTickCount() - sgdwRequestTime > 1000)
			D2WinTextBoxAddColorLineUnicode(sgptRequestStatus, (const WORD *)StrGetStringByIndex(10054), 4, 0);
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

void __fastcall CharSelOpen(void)
{
	D2WINCONTROL *ptTimer;
	BNGatewayAccess *ptGateways;
	int nGateway;
	int nShards;
	int i;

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
			MainMenusOkBox((const WORD *)StrGetStringByIndex(5347), MainMenusOpen);
			return;
		case 0:
			BNetLeave();
			MainMenusOkBox((const WORD *)StrGetStringByIndex(5290), MainMenusOpen);
			return;
		}
	}
	sgnCharEntries = 0;
	sgnTop = 0;
	sgnSelected = -997;
	gfHardcoreAvailable = FALSE;
	sgfGatewayBox = FALSE;
	sgptMoreNote = NULL;
	sgptRequestStatus = NULL;
	sgnNewEntry = -999;
	sgnMoreEntry = -998;
	sgnRequestState = 0;
	ptTimer = MainMenusCreateChild(94);
	D2WinTimerDisableKey(ptTimer);
	D2WinTimerSetPeriodic(ptTimer);
	gptParams->bDifficulty = 0;
	sgptExit = MainMenusCreateChild(96);
	sgptDelete = MainMenusCreateChild(97);
	D2WinChildSetEnabled(sgptDelete, FALSE);
	sgptOk = MainMenusCreateChild(98);
	sgptUp = MainMenusCreateChild(107);
	sgptDown = MainMenusCreateChild(108);
	D2WinChildSetVisible(sgptUp, FALSE);
	D2WinChildSetVisible(sgptDown, FALSE);
	sgptSelName = MainMenusCreateChild(109);
	sgptSelClass = MainMenusCreateChild(110);
	sgptSelRealm = MainMenusCreateChild(111);
	sgptNewImage = MainMenusCreateChild(112);
	memset(sgaptSlot, 0, sizeof(sgaptSlot));
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		sgnSlots = 4;
		for (i = 0; i < sgnSlots; i++)
		{
			sgaptSlot[i] = MainMenusCreateChild(i + 100);
			sganSlotTop[i] = i * 93 + 246;
		}
		sgptRequestStatus = MainMenusCreateChild(106);
		sgptMoreNote = MainMenusCreateChild(93);
		D2WinButtonSetRect(sgptUp, 634, 143, 29, 20);
		MainMenusCreateChild(83);
		sgptRealmButton = MainMenusCreateChild(85);
		sgptRealmLabel = MainMenusCreateChild(86);
		D2WinTextBoxAddColorLineUnicode(MainMenusCreateChild(84), (const WORD *)StrGetStringByIndex(10047), 4, 0);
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
			sgaptSlot[i] = MainMenusCreateChild(i + 99);
			sganSlotTop[i] = i * 93 + 153;
		}
		D2WinButtonSetRect(sgptUp, 634, 50, 29, 20);
	}
	sgptFrame = MainMenusCreateChild(104);
	sgptFrameNew = MainMenusCreateChild(105);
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

#line 2195
	ptNode = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
	(void)D2LangUnicodetoUtf(ptNode->szName, (const WORD *)pwszName, 256);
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
	ptNode->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(ptNode->bClass, 5, ptNode->abGfx, ptNode->abColors);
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
