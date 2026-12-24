#define D2_THIS_FILE "C:\\D2\\Source\\D2Launch\\Src\\CharSel.cpp"
#include "D2Launch.h"
#include "D2Macros.h"

static BOOL __fastcall CharSelAdd(char *pszName, const BYTE *pbSummary);
static void __fastcall CharSelFill(void);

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
static D2WINCONTROL * sgptDelete = 0;
static D2WINCONTROL * sgptNewImage = 0;
static D2LAUNCHSLOTS sgaptSlot = { 0 };
static D2LAUNCHNAME sgszName = { 0 };
static BOOL sgfOkDisabled = 0;
BOOL gfHardcoreAvailable = 0;
static bool sgfRefusedRealms = false;
static D2CHARSELENTRY * sgptCharList = 0;
static D2CHARSELENTRY * sgptSelected = 0;
static int sgnCharEntries = 0;
static int sgnTop = 0;
static BOOL sgfNoFreeSlots = 0;
static int sgnFreeSlots = 0;
static int sgnScanned = 0;
static HANDLE sgh1002da68 = 0;
static DWORD sgdwLastClick = 0;

WORD gawRefused[] =
{
	77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91,
	92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106,
	107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 0
};

#define NUM_REFUSED_REALMS	8
Unicode gawszRefusedRealm[NUM_REFUSED_REALMS][128];
static int sgnSelected = -1;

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
	char szName[256];
	D2CHARSELENTRY *ptEntry;
	D2CHARSELENTRY *ptNext;
	D2COMPOSITEUNIT *hUnit;

	ptEntry = sgptCharList;
	while (ptEntry)
	{
		hUnit = ptEntry->hUnit;
		ptNext = ptEntry->ptNext;
		D2CompFree(hUnit, TRUE);
#line 585
		D2FREE2(ptEntry);
		ptEntry = ptNext;
	}
	sgptCharList = NULL;
	sgnCharEntries = 0;
	sgnTop = 0;
	sgfNoFreeSlots = FALSE;
	if (sgptSelected)
	{
		(void)D2LangUnicodetoUtf(szName, (const WORD *)StrGetStringByIndex(5145), 256);
		if (strcmp(sgptSelected->szName, szName) != 0)
			D2CompFree(sgptSelected->hUnit, TRUE);
#line 602
		D2FREE2(sgptSelected);
		sgptSelected = NULL;
	}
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
		CharSelNameOfFile(tFind.cFileName);
		if (CharSelNameValid(sgszName) && SaveLoadSummary(sgszName, abSummary))
		{
			CharSelAdd(sgszName, abSummary);
			sgnScanned++;
		}
		while (FindNextFileA(hFind, &tFind))
		{
			CharSelNameOfFile(tFind.cFileName);
			if (CharSelNameValid(sgszName) && SaveLoadSummary(sgszName, abSummary))
			{
				CharSelAdd(sgszName, abSummary);
				sgnScanned++;
			}
		}
		FindClose(hFind);
	}
	return TRUE;
}

static __inline BOOL __cdecl CharSelClassTest(int nClass)
{
	return nClass < 0 || (nClass > 1 && nClass != 7);
}

static BOOL __fastcall CharSelAdd(char *pszName, const BYTE *pbSummary)
{
	char szText[128];
	D2CHARSELENTRY *ptNode;
	D2CHARSELENTRY *ptLast;
	char *pszComma;
	DWORD eMode;
	BYTE bClass;
	WORD wFlags;
	int i;

#line 391
	ptNode = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
	pszComma = strchr(pszName, ',');
	if (pszComma)
	{
		*pszComma = '\0';
		pszComma++;
		Unicode wszRealm[128];
		Unicode::win2Unicode(wszRealm, pszName, 127);
		Unicode::strcpy(ptNode->wszRealm, wszRealm);
		SStrCopy(ptNode->szName, pszComma, 2147483647);
	}
	else
	{
		ptNode->wszRealm[0] = 0;
		SStrCopy(ptNode->szName, pszName, 2147483647);
	}
	ptNode->wField126 = (WORD)D2QSSocketReadSevenBitPair(pbSummary);
	pbSummary += 2;
	for (i = 0; gawRefused[i] != 0; i++)
	{
		if (ptNode->wField126 == gawRefused[i])
		{
			if (ptNode->wszRealm[0].wChar != 0)
			{
				Unicode::unicode2Win(szText, ptNode->wszRealm, 127);
				if (MainMenusEnterRealm(ptNode->szName, szText))
				{
					char szCharName[256];
					sprintf(szCharName, "%s,%s", szText, ptNode->szName);
					gptComInt->pfnDeleteCharacter(szCharName);
					SaveLoadDelete(ptNode->szName, szText);
				}
				MainMenusDestroyBoxChildren();
			}
			return FALSE;
		}
	}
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
			char szCharName[256];
			Unicode::unicode2Win(szText, ptNode->wszRealm, 127);
			sprintf(szCharName, "%s,%s", szText, ptNode->szName);
			gptComInt->pfnDeleteCharacter(szCharName);
			SaveLoadDelete(ptNode->szName, szText);
			return FALSE;
		}
	}
	for (i = 0; i < 16; i++)
		ptNode->abGfx[i] = *pbSummary++;
	ptNode->bClass = (BYTE)(*pbSummary++ - 1);
	for (i = 0; i < 16; i++)
		ptNode->abColors[i] = *pbSummary++;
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
	memcpy(ptNode->szGuildTag, pbSummary, 3);
	ptNode->szGuildTag[3] = '\0';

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
			if (i == 1)
				ptNode->abGfx[i] = 1;
			else
				ptNode->abGfx[i] = 0;
			ptNode->abColors[i] = 255;
		}
		ptNode->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(5, 5, ptNode->abGfx, ptNode->abColors);
	}
#line 537
	D2ASSERT(ptNode->hUnit);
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
	D2CHARSELENTRY *ptNode;
	const char *pszTitle;
	DWORD dwFlags;
	DWORD fFlag4;
	int nSlot;
	int nY;
	int i;

	ptNode = sgptCharList;
	nY = 140;
	i = 0;
	(void)D2LangUnicodetoUtf(szNew, (const WORD *)StrGetStringByIndex(5145), 256);
	for (; ptNode; ptNode = ptNode->ptNext, i++)
	{
		char szText[100];

		if (i < sgnTop || i >= sgnTop + 5)
		{
			D2CompSetFlags(ptNode->hUnit, 0);
			continue;
		}
		if (strcmp(ptNode->szName, szNew) == 0)
		{
			nY += 93;
			D2WinChildSetVisible(sgptNewImage, TRUE);
			D2WinClearTextBox(sgaptSlot[0]);
			if (geMode == LAUNCHMODE_BATTLENET && sgfNoFreeSlots)
			{
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[0], (const WORD *)StrGetStringByIndex(5145), 1, 0);
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[0], (const WORD *)StrGetStringByIndex(5142), 0, 0);
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[0], (const WORD *)StrGetStringByIndex(5143), 0, 0);
			}
			else
			{
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[0], (const WORD *)StrGetStringByIndex(5145), 1, 0);
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[0], (const WORD *)StrGetStringByIndex(5144), 0, 0);
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[0], ptNode->wszRealm, 0, 0);
			}
			continue;
		}
		nSlot = i - sgnTop;
		D2CompSetX(ptNode->hUnit, 545);
		D2CompSetY(ptNode->hUnit, nY);
		fFlag4 = ptNode->wFlags & 4;
		if (ptNode->wFlags & 8)
			dwFlags = gdwBitMasks[4] | 1;
		else
			dwFlags = gdwInvBitMasks[4] & 1;
		if (fFlag4)
			dwFlags |= gdwBitMasks[5];
		else
			dwFlags &= gdwInvBitMasks[5];
		D2CompSetFlags(ptNode->hUnit, dwFlags);
		nY += 93;
		Unicode wszClass[100];
		D2WinClearTextBox(sgaptSlot[nSlot]);
		szText[0] = '\0';
		pszTitle = D2CompTitleOf(ptNode->bClass, (ptNode->wFlags >> 8) & 31, fFlag4);
		if (pszTitle)
			strcat(szText, pszTitle);
		strcat(szText, ptNode->szName);
		if (strlen(ptNode->szGuildTag) != 0)
			sprintf(szText + strlen(szText), " {%s}", ptNode->szGuildTag);
		D2WinTextBoxAddColorLineUTF(sgaptSlot[nSlot], szText, fFlag4 ? 1 : 4);
		CharSelClassName(wszClass, ptNode->bClass);
		Unicode wszLine[100];
		Unicode wszLevel[10];
		sprintf(szText, " %d ", ptNode->wLevel);
		Unicode::win2Unicode(wszLevel, szText, 9);
		Unicode::strcpy(wszLine, (const WORD *)StrGetStringByIndex(4057));
		Unicode::strcat(wszLine, wszLevel);
		Unicode::strcat(wszLine, wszClass);
		D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], wszLine, 0, 0);
		if (geMode == LAUNCHMODE_BATTLENET)
		{
			if (ptNode->wszRealm[0].wChar != 0)
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], ptNode->wszRealm, 0, 0);
			else
				D2WinTextBoxAddColorLineUnicode(sgaptSlot[nSlot], (const WORD *)StrGetStringByIndex(5164), 0, 0);
		}
	}
}

BOOL __fastcall CharSelShowSelected(void)
{
	char szNew[256];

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
		sgnSelected = -1;
	nSlot = sgnSelected - sgnTop;
	D2WinChildSetEnabled(sgptDelete, sgnSelected > 0);
	D2WinChildSetVisible(sgptNewImage, sgnTop == 0);
	D2WinChildSetEnabled(sgptOk, TRUE);
	fFrameShown = TRUE;
	switch ((DWORD)nSlot)
	{
	case 0:
		if (sgnSelected == 0 && sgfNoFreeSlots && sgnTop == 0)
		{
			D2WinImageSetPosition(sgptFrameNew, 514, 153);
			D2WinChildSetVisible(sgptFrameNew, TRUE);
			D2WinChildSetVisible(sgptFrame, FALSE);
			D2WinChildSetEnabled(sgptOk, FALSE);
			fFrameShown = FALSE;
			break;
		}
		D2WinImageSetPosition(sgptFrame, 514, 153);
		fFrame = TRUE;
		break;
	case 1:
		D2WinImageSetPosition(sgptFrame, 514, 246);
		fFrame = TRUE;
		break;
	case 2:
		D2WinImageSetPosition(sgptFrame, 514, 339);
		fFrame = TRUE;
		break;
	case 3:
		D2WinImageSetPosition(sgptFrame, 514, 432);
		fFrame = TRUE;
		break;
	case 4:
		D2WinImageSetPosition(sgptFrame, 514, 525);
		fFrame = TRUE;
		break;
	default:
		fFrame = FALSE;
		break;
	}
	if (fFrameShown)
	{
		D2WinChildSetVisible(sgptFrame, fFrame);
		D2WinChildSetVisible(sgptFrameNew, FALSE);
	}
	if (sgnTop > 0) D2WinChildSetVisible(sgptUp, 1); else D2WinChildSetVisible(sgptUp, 0);
	if (sgnTop + 5 < sgnCharEntries) D2WinChildSetVisible(sgptDown, 1); else D2WinChildSetVisible(sgptDown, 0);
	ptNode = sgptCharList;
	for (i = 0; ptNode; i++)
	{
		if (sgnSelected == i)
			break;
		ptNode = ptNode->ptNext;
	}
	if (!ptNode)
		return TRUE;
	(void)D2LangUnicodetoUtf(szNew, (const WORD *)StrGetStringByIndex(5145), 256);
	if (sgptSelected)
	{
		if (strcmp(sgptSelected->szName, szNew) != 0)
			D2CompFree(sgptSelected->hUnit, TRUE);
#line 769
		D2FREE2(sgptSelected);
		sgptSelected = NULL;
	}
	if (strcmp(ptNode->szName, szNew) == 0)
	{
#line 775
		sgptSelected = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
		SMemCopy(sgptSelected, ptNode, sizeof(D2CHARSELENTRY));
		sgptSelected->ptNext = NULL;
		D2WinClearTextBox(sgptSelName);
		D2WinTextBoxAddColorLineUnicode(sgptSelName, (const WORD *)StrGetStringByIndex(5145), 1, 0);
		D2WinClearTextBox(sgptSelClass);
		D2WinClearTextBox(sgptSelRealm);
		return TRUE;
	}
#line 797
	sgptSelected = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
	SMemCopy(sgptSelected, ptNode, sizeof(D2CHARSELENTRY));
	sgptSelected->ptNext = NULL;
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
			if (i == 1)
				sgptSelected->abGfx[1] = 1;
			else
				sgptSelected->abGfx[i] = 0;
			sgptSelected->abColors[i] = 255;
		}
		sgptSelected->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(5, 5, sgptSelected->abGfx, sgptSelected->abColors);
	}
#line 836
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
	return TRUE;
}

BOOL __stdcall CharSelOnSlot(_PARAMS *ptMsg)
{
	DWORD dwNow;
	int nPrevious;
	int nEntry;
	int i;

	nPrevious = sgnSelected;
	for (i = 0; i < 5; i++)
	{
		if (ptMsg->window == sgaptSlot[i])
			break;
	}
	nEntry = sgnTop + i;
	if (sgnCharEntries < nEntry)
		return FALSE;
	sgnSelected = nEntry;
	if (sgnCharEntries <= 0)
		sgnSelected = -1;
	dwNow = GetTickCount();
	if (sgnSelected != -1 && sgnSelected == nPrevious && dwNow - sgdwLastClick < 300)
		return CharSelOnOk(ptMsg);
	sgdwLastClick = dwNow;
	return CharSelShowSelected();
}

D2WINCONTROL * __fastcall CharSelDifficultyBox(int nTitle)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(85);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(84);
	D2WinTextBoxAddColorLineUnicode(ptChild, (const WORD *)StrGetStringByIndex(5157), 7, 0);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(81);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(82);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(83);
	D2WinChildSetEnabled(ptChild, FALSE);
	D2WinChildSetOnTop(ptChild, TRUE);
	if (nTitle >= 8)
		D2WinChildSetEnabled(ptChild, TRUE);
	return MainMenusCreateBoxChild(86);
}

BOOL __stdcall CharSelOnOk(_PARAMS *ptMsg)
{
	char szRealm[128];
	D2CHARSELENTRY *ptNode;
	int nTitle;
	int i;

	if (sgfOkDisabled)
	{
		((void (__cdecl *)(const char *))ErrorManagerLog)("OK disabled");
		return TRUE;
	}
	((void (__cdecl *)(const char *))ErrorManagerLog)("OK enabled, continuing");
	gptParams->bDifficulty = 0;
	if (sgnSelected == 0)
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
	if (sgnSelected == -1)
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

BOOL __stdcall CharSelOnDeleteNo(_PARAMS *ptMsg)
{
	MainMenusDestroyBoxChildren();
	return TRUE;
}

BOOL __stdcall CharSelOnDelete(_PARAMS *ptMsg)
{
	D2WINCONTROL *ptChild;

	MainMenusDestroyBoxChildren();
	ptChild = MainMenusCreateBoxChild(108);
	D2WinSetInputChild(ptChild);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(109);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(110);
	D2WinChildSetOnTop(ptChild, TRUE);
	ptChild = MainMenusCreateBoxChild(111);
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
		((void (__cdecl *)(const char *))ErrorManagerLog)("Disabled OK button");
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
				((void (__cdecl *)(const char *))ErrorManagerLog)("Reenabled OK button");
				return TRUE;
			}
		}
		else
			SaveLoadDelete(ptNode->szName, "");
		CharSelOpen();
		sgfOkDisabled = FALSE;
		((void (__cdecl *)(const char *))ErrorManagerLog)("Reenabled OK button");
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
	if (sgnTop + 5 < sgnCharEntries)
	{
		if (sgnSelected < sgnCharEntries - 1)
			sgnSelected++;
		sgnTop++;
		CharSelFill();
		CharSelShowSelected();
	}
	return TRUE;
}

BOOL __stdcall CharSelOnKey(_PARAMS *ptMsg)
{
	if (!(ptMsg->dwMessage == WM_CHAR))
	{
		switch (ptMsg->dwWParam)
		{
		case VK_UP:
			if (sgnSelected > 0)
			{
				sgnSelected--;
				if (sgnSelected < sgnTop)
					sgnTop--;
			}
			break;
		case VK_DOWN:
			if (sgnSelected < sgnCharEntries - 1)
			{
				sgnSelected++;
				if (sgnSelected - sgnTop >= 5)
					sgnTop++;
			}
			break; }
		CharSelFill();
		CharSelShowSelected();
		return TRUE; }
	return FALSE;
}

static __inline int CharSelRealmList(void)
{
	D2COMINTCHARS *ptChars;
	char *pszName;
	char *pszSummary;
	char *pszText;
	D2LAUNCHERRINFO tState;
	int nMax;
	int nLeft;
	int nFree;

	if (gptComInt->pfnIsConnected())
	{
		ptChars = gptComInt->pfnRequestCharacterList(0);
		gptComInt->pfnGetError(&tState);
		if (gptComInt->pfnIsConnected() && tState.dwReason == 0)
		{
			if (!ptChars)
				return 0;
			pszText = (char *)ptChars;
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
				if (!CharSelAdd(pszName, (const BYTE *)pszSummary))
					nFree++;
			}
			return nFree;
		}
	}
	MainMenusCancelBox((const WORD *)StrGetStringByIndex(5347), MainMenusOpen);
	return 0;
}

void __fastcall CharSelOpen(void)
{
	char szNew[256];
	D2CHARSELENTRY *ptNode;
	D2WINCONTROL *ptExit;
	int i;

	MainMenusClear();
	sgnCharEntries = 0;
	sgnTop = 0;
	sgnSelected = 0;
	gfHardcoreAvailable = FALSE;
	ptExit = MainMenusCreateChild(64);
	sgptDelete = MainMenusCreateChild(65);
	D2WinChildSetEnabled(sgptDelete, FALSE);
	sgptOk = MainMenusCreateChild(66);
	sgptUp = MainMenusCreateChild(74);
	sgptDown = MainMenusCreateChild(75);
	D2WinChildSetVisible(sgptUp, FALSE);
	D2WinChildSetVisible(sgptDown, FALSE);
	sgptSelName = MainMenusCreateChild(76);
	sgptSelClass = MainMenusCreateChild(77);
	sgptSelRealm = MainMenusCreateChild(78);
	sgptNewImage = MainMenusCreateChild(79);
	sgaptSlot[0] = MainMenusCreateChild(67);
	sgaptSlot[1] = MainMenusCreateChild(68);
	sgaptSlot[2] = MainMenusCreateChild(69);
	sgaptSlot[3] = MainMenusCreateChild(70);
	sgaptSlot[4] = MainMenusCreateChild(71);
	sgptFrame = MainMenusCreateChild(72);
	sgptFrameNew = MainMenusCreateChild(73);
	D2WinChildSetVisible(sgptFrameNew, FALSE);
	D2WinSetBackground(ghCelCharSelectBckg);
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
#line 1502
	ptNode = (D2CHARSELENTRY *)D2ALLOC2(sizeof(D2CHARSELENTRY));
	(void)D2LangUnicodetoUtf(szNew, (const WORD *)StrGetStringByIndex(5145), 256);
	strcpy(ptNode->szName, szNew);
	if (geMode == LAUNCHMODE_BATTLENET)
		Unicode::strcpy(ptNode->wszRealm, (const Unicode *)StrGetStringByIndex(5147));
	else
		Unicode::strcpy(ptNode->wszRealm, (const Unicode *)StrGetStringByIndex(5146));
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
	ptNode->bClass = 5;
	for (i = 0; i < 16; i++)
	{
		if (i == 1)
			ptNode->abGfx[i] = 1;
		else
			ptNode->abGfx[i] = 0;
		ptNode->abColors[i] = 255;
	}
	ptNode->hUnit = (D2COMPOSITEUNIT *)D2CompCreate(ptNode->bClass, 5, ptNode->abGfx, ptNode->abColors);
	D2CompSetDirection(ptNode->hUnit, 0);
	D2CompSetFrame(ptNode->hUnit, 0);
	D2CompSetMode(ptNode->hUnit, 5);
	sgptCharList = ptNode;
	sgnCharEntries++;
	CharSelFill();
	D2WinChildSetEnabled(ptExit, FALSE);
	sgfNoFreeSlots = FALSE;
	if (geMode == LAUNCHMODE_BATTLENET)
	{
		sgnFreeSlots = CharSelRealmList();
		if (sgnFreeSlots == 0)
			sgfNoFreeSlots = TRUE;
	}
	else if (geMode == LAUNCHMODE_SINGLE || geMode == LAUNCHMODE_OPENBATTLENET || geMode == LAUNCHMODE_TCPIP)
	{
		CharSelScan();
	}
	if (D2SoundGetOptionsMusic())
		D2SoundSmpMusicSetState(1);
	D2WinChildSetEnabled(ptExit, TRUE);
	D2WinChildSetEnabled(sgptDelete, sgnCharEntries > 0);
	CharSelShowSelected();
	CharSelFill();
}
