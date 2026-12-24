extern "C" unsigned long __stdcall D2CommonOrdinal10328(unsigned long); extern "C" unsigned long __stdcall D2CommonOrdinal10329(unsigned long); int __stdcall ParticleGetAcrossWhole(struct UNIT *ptUnit); int __stdcall ParticleGetDownWhole(struct UNIT *ptUnit);
#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\ENGINE\\Gfx.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"

static struct
{
	DWORD adw1011b340[8];
	DWORD dw1011b360;
	DWORD adw1011b364[15];
	DWORD dw1011b3a0;
	char *apsz1011b3a4[5];
	DWORD adw1011b3b8[2];
	DWORD dw1011b3c0;
	DWORD adw1011b3c4[4];
} sgtGfxModeBlock =
{
	{ 5, 6, 1, 2, 3, 7, 10, 4 },
	8,
	{ 12, 0, 1, 2, 15, 4, 3, 5, 7, 6, 13, 8, 9, 10, 11 },
	15,
	{
		"cmncof_a1.d2", "cmncof_a2.d2", "cmncof_a3.d2", "cmncof_a4.d2", "chars_cof.d2",
	},
	{ 538994791, 13 },
	1,
	{ 2, 41, 76, 104 },
};
BYTE sgabActFirstRegions[5] = { 1, 40, 75, 103, 109 };
typedef DWORD T_sgadwPlayerSetModes[8];
#define sgadwPlayerSetModes (*(T_sgadwPlayerSetModes *)((BYTE *)&sgtGfxModeBlock + 0))
typedef DWORD T_sgdwNumPlayerSetModes;
#define sgdwNumPlayerSetModes (*(T_sgdwNumPlayerSetModes *)((BYTE *)&sgtGfxModeBlock + 32))
typedef DWORD T_sgadwMonsterSetModes[15];
#define sgadwMonsterSetModes (*(T_sgadwMonsterSetModes *)((BYTE *)&sgtGfxModeBlock + 36))
typedef DWORD T_sgdwNumMonsterSetModes;
#define sgdwNumMonsterSetModes (*(T_sgdwNumMonsterSetModes *)((BYTE *)&sgtGfxModeBlock + 96))
typedef char *T_sgapszCofFileNames[5];
#define sgapszCofFileNames (*(T_sgapszCofFileNames *)((BYTE *)&sgtGfxModeBlock + 100))
typedef DWORD T_sgadwModeCodePairs[2];
#define sgadwModeCodePairs (*(T_sgadwModeCodePairs *)((BYTE *)&sgtGfxModeBlock + 120))
typedef DWORD T_sgdwNumModeCodePairs;
#define sgdwNumModeCodePairs (*(T_sgdwNumModeCodePairs *)((BYTE *)&sgtGfxModeBlock + 128))
typedef DWORD T_sgadwActRegions[4];
#define sgadwActRegions (*(T_sgadwActRegions *)((BYTE *)&sgtGfxModeBlock + 132))
static GFXCOFHASH sgtPlayerCofHash = { 0 };
static GFXCLASSSETS sgatPlayerClassSets[5] = { 0 };
static GFXCOFHASH sgtActCofHash = { 0 };
static GFXCLASSSETS sgatMonsterClassSets[410] = { 0 };
static BYTE sgabLifeColors[4] = { 0 };
DWORD sgdwNearSetsTick = 0;
static struct
{
	DWORD dwGfxMemory;
	DWORD dw1017956c;
	DWORD dwCofMemoryMax;
	DWORD dwLevelSetsLoading;
	BOOL f10179578;
} sgtGfxStateBlock = { 0 };
typedef DWORD T_sgdwGfxMemory;
#define sgdwGfxMemory (*(T_sgdwGfxMemory *)((BYTE *)&sgtGfxStateBlock + 0))
typedef DWORD T_sgdwCofMemory;
#define sgdwCofMemory (*(T_sgdwCofMemory *)((BYTE *)&sgtGfxStateBlock + 4))
typedef DWORD T_sgdwCofMemoryMax;
#define sgdwCofMemoryMax (*(T_sgdwCofMemoryMax *)((BYTE *)&sgtGfxStateBlock + 8))
typedef DWORD T_sgdwLevelSetsLoading;
#define sgdwLevelSetsLoading (*(T_sgdwLevelSetsLoading *)((BYTE *)&sgtGfxStateBlock + 12))
typedef BOOL T_sgfUnitDrawColorsMade;
#define sgfUnitDrawColorsMade (*(T_sgfUnitDrawColorsMade *)((BYTE *)&sgtGfxStateBlock + 16))
DWORD sgdwNeedPlayDisc = 0;
BYTE sgbGfxUnused10179580 = 0;
void __fastcall GfxUnitSetTimedOverlayCount(UNIT *ptUnit, int eClass, int nCount);
static void __fastcall GfxUnitUpdateStateOverlayTurn(UNIT *ptUnit, GFXINFO *ptGfxInfo, GFXOVERLAY *ptOverlay);
static void __fastcall GfxUnitRemoveOverlay(UNIT *ptUnit, GFXOVERLAY *ptOverlay);
static BYTE *__fastcall GfxUnitLoadCof(UNIT *ptUnit, BYTE **plpbData, DWORD dwMode);
static GFXCOFDATA *__fastcall GfxLoadCofFile(GFXCOFHASH *ptHash, const char *pszFile);
static BOOL __fastcall GfxUnitRemoveCofNode(UNIT *ptUnit, GFXCOFDATA *ptCofData);
static void __fastcall GfxMonsterLoadModeSet(UNIT *ptUnit, DWORD dwMode, DWORD dwUnused3, DWORD dwUnused4);
static BOOL __fastcall GfxMonsterLoadSet(UNIT *hUnit, DWORD dwMode);
static BOOL __fastcall GfxObjectLoadSet(UNIT *hUnit, DWORD dwMode);
static void __fastcall GfxLoadCofTable(GFXCOFHASH *ptHash, const char *pszFile);
void __fastcall GfxUnitFreeCofNodes(UNIT *ptUnit);
BOOL __fastcall GfxUnitDrawShadowCel(UNIT *ptUnit);
BOOL __fastcall GfxUnitDrawColorCel(UNIT *ptUnit);
static BYTE __fastcall GfxUnitGetDrawColor(UNIT *ptUnit);
BOOL __fastcall GfxUnitDrawColor(UNIT *ptUnit);
static void __fastcall GfxUnitDrawOverlays(UNIT *ptUnit, DWORD dwLight, BOOL fPreDraw, int nX, int nY, BOOL fPerspectiveOff);
static DWORD __fastcall GfxUnitLoadSetAhead(UNIT *ptUnit, DWORD dwMode, DWORD dwLoadCels);
DWORD __fastcall GfxFreePlayerCofTable(void);
static void __fastcall GfxLoadMonsterClassSet(MONSTATS *ptMonStats, DWORD dwMode, MONPOPSLOT *ptSlot, DWORD dwLoadCels);
static inline void __fastcall GfxUnitLoadMonsterSetAhead(UNIT *ptUnit, DWORD dwMode, DWORD dwLoadCels);
static inline void __fastcall GfxUnitLoadPlayerSetAhead(UNIT *ptUnit, DWORD dwMode, DWORD dwLoadCels);
static inline void __fastcall GfxLoadNearSetsAhead(DWORD dwArg);
void __fastcall GfxNoOpFirst(void);
void __fastcall GfxNoOpSecond(void);
#define MAX_COFDATA_FILENAME		8
#define GFXUTILUnitGetType(hUnit)	GfxUtil100d25b0(hUnit)
static inline void GfxPlayerSet(UNIT *hUnit, DWORD dwMode);
BOOL __fastcall GfxUnitHasOverlay(UNIT *ptUnit, DWORD dwOverlay)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlayCurr;

#line 475
	D2ASSERT(ptGfxInfo);
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr; ptOverlayCurr = ptOverlayCurr->ptNext)
	{
		if ((DWORD)ptOverlayCurr->eClass == dwOverlay)
			return TRUE;
	}
	return FALSE;
}

void __fastcall GfxUnitSetTimedOverlayCount(UNIT *ptUnit, int eClass, int nCount)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlayCurr;

#line 495
	D2ASSERT(ptGfxInfo);
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr; ptOverlayCurr = ptOverlayCurr->ptNext)
	{
		if (ptOverlayCurr->eClass == eClass)
		{
#line 502
			D2ASSERT(ptOverlayCurr->eType == OVERLAY_TIMED);
			ptOverlayCurr->field_08 = nCount;
		}
	}
}

void __fastcall GfxUnitUpdateOverlays(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlay;
	DWORD dwTick;
	BOOL fEnd;
	int nFirst;
	int nSecond;
	int nState;
	int nRest;

#line 655
	D2ASSERT(ptGfxInfo);
	dwTick = GetTickCount();
	for (;;)
	{
		for (ptOverlay = ptGfxInfo->ptOverlay; ptOverlay; ptOverlay = ptOverlay->ptNext)
		{
			if (ptOverlay->dwUpdateTick != dwTick)
				break;
		}
		if (!ptOverlay)
			return;
		ptOverlay->dwUpdateTick = dwTick;
		fEnd = FALSE;
		switch (ptOverlay->eType)
		{
		case 0:
			if (GFXUTILUnitGetMode(ptUnit) != (DWORD)ptOverlay->field_08)
				fEnd = TRUE;
			break;
		case 2:
			if (ptOverlay->field_08 == 0)
				fEnd = TRUE;
			break;
		case 1:
			nFirst = ptOverlay->field_08;
			if (nFirst == 0)
				fEnd = TRUE;
			ptOverlay->field_08 = nFirst - 1;
			break;
		case 6:
			if (ptOverlay->field_08 == 0)
			{
				if (GetTickCount() - ptOverlay->dwLoopEndTick < ptOverlay->dwLoopWaitTime)
					continue;
				ptOverlay->field_08 = 1;
			}
			break;
		case 8:
			if (!StatsGetState(ptUnit, ptOverlay->nState))
				fEnd = TRUE;
			else if (ptOverlay->dwShown)
			{
				if (ptOverlay->field_08 >= 50)
					GfxUnitUpdateStateOverlayTurn(ptUnit, ptGfxInfo, ptOverlay);
				else
					ptOverlay->field_08++;
			}
			break;
		}
		if (fEnd)
		{
			GfxUnitRemoveOverlay(ptUnit, ptOverlay);
			continue;
		}
		ptOverlay->nAnimPos += ptOverlay->nAnimRate;
		if (ptOverlay->nAnimPos < ptOverlay->nAnimLength)
			continue;
		switch (ptOverlay->eType)
		{
		default:
			break;
		case 5:
			ptOverlay->nAnimRate = 0;
			ptOverlay->field_08 = 1;
			ptOverlay->nAnimPos = ptOverlay->nAnimLength - 1;
			break;
		case 2:
			ptOverlay->field_08 = 0;
			break;
		case 4:
			nFirst = ptOverlay->field_08;
			nSecond = ptOverlay->nSecondClass;
			GfxUnitRemoveOverlay(ptUnit, ptOverlay);
			if (nFirst != -1)
				GfxUnitAddOverlay(ptUnit, (DWORD)nFirst, 3, 0, 0, 0, 0, 0);
			if (nSecond != -1)
				GfxUnitAddOverlay(ptUnit, (DWORD)nSecond, 3, 0, 0, 0, 0, 0);
			break;
		case 9:
			nSecond = ptOverlay->nSecondClass;
			nFirst = ptOverlay->field_08;
			nState = ptOverlay->nNextState;
			GfxUnitRemoveOverlay(ptUnit, ptOverlay);
			if (!StatsGetState(ptUnit, nState))
				break;
			if (nFirst != -1)
				GfxUnitAddOverlay(ptUnit, (DWORD)nFirst, 8, 0, (DWORD)nState, 0, 0, 0);
			if (nSecond != -1)
				GfxUnitAddOverlay(ptUnit, (DWORD)nSecond, 8, 0, (DWORD)nState, 0, 0, 0);
			break;
		case 1:
		case 3:
		case 8:
			ptOverlay->nAnimPos -= ptOverlay->nAnimLength;
			break;
		case 6:
			nRest = ptOverlay->nAnimPos - ptOverlay->nAnimLength;
			ptOverlay->field_08 = 0;
			ptOverlay->nAnimPos = nRest;
			ptOverlay->dwLoopEndTick = GetTickCount();
			break;
		case 7:
			GfxUnitRemoveOverlay(ptUnit, ptOverlay);
			GfxUnitAddOverlay(ptUnit, 140, 4, 0, 141, 142, 0, 0);
			break;
		}
	}
}

static void __fastcall GfxUnitUpdateStateOverlayTurn(UNIT *ptUnit, GFXINFO *ptGfxInfo, GFXOVERLAY *ptOverlay)
{
	int nState = ptOverlay->nState;
	BOOL fHas;
	GFXOVERLAY *ptCurr;
	GFXOVERLAY *ptFirst;
	int nNext;
	int nLowest;
	int nOther;

	fHas = StatsGetState(ptUnit, nState);
	if (fHas)
		D2CommonStatsUnitSetActiveStateBit(ptUnit, nState, 0);
	if (!StatsUnitTestOverlayGroup(ptUnit))
	{
		ptOverlay->field_08 = 0;
		if (fHas)
			D2CommonStatsUnitSetActiveStateBit(ptUnit, nState, 1);
	}
	if (fHas)
		D2CommonStatsUnitSetActiveStateBit(ptUnit, nState, 1);
	for (ptCurr = ptGfxInfo->ptOverlay; ptCurr; ptCurr = ptCurr->ptNext)
	{
		if (ptCurr->nState == nState && ptCurr->eType == 8)
		{
			ptCurr->dwShown = 0;
			ptCurr->field_08 = -1;
		}
	}
	ptFirst = ptGfxInfo->ptOverlay;
	nNext = nState;
	nLowest = nState;
	for (ptCurr = ptFirst; ptCurr; ptCurr = ptCurr->ptNext)
	{
		if (ptCurr->eType == 8)
		{
			nOther = ptCurr->nState;
			if (nOther - nState > nNext - nState)
				nNext = nOther;
			if (nOther < nLowest)
				nLowest = nOther;
		}
	}
	if (nNext == nState)
		nNext = nLowest;
	for (ptCurr = ptGfxInfo->ptOverlay; ptCurr; ptCurr = ptCurr->ptNext)
	{
		if (ptCurr->nState == nNext && ptCurr->eType == 8)
		{
			ptCurr->dwShown = 1;
			ptCurr->field_08 = 0;
		}
	}
}

static void __fastcall GfxUnitRemoveOverlay(UNIT *ptUnit, GFXOVERLAY *ptOverlay)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlayCurr;
	GFXOVERLAY *ptPrev;

#line 432
	D2ASSERT(ptGfxInfo);
	ptPrev = NULL;
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr; ptOverlayCurr = ptOverlayCurr->ptNext)
	{
		if (ptOverlayCurr == ptOverlay)
			break;
		ptPrev = ptOverlayCurr;
	}
	if (!ptOverlayCurr)
		return;
	if (ptOverlayCurr->ptLight)
	{
		DLightMapDestroyLight(ptOverlayCurr->ptLight);
		ptOverlayCurr->ptLight = NULL;
	}
	if (ptPrev)
		ptPrev->ptNext = ptOverlayCurr->ptNext;
	else
		ptGfxInfo->ptOverlay = ptOverlayCurr->ptNext;
	if (ptOverlayCurr->eType == 8)
		GfxUnitUpdateStateOverlayTurn(ptUnit, ptGfxInfo, ptOverlayCurr);
#line 466
	D2FREE2(ptOverlayCurr);
}

BYTE * __fastcall GfxUnitFindCofData(UNIT *ptUnit, DWORD dwMode)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;

#line 801
	D2ASSERT(ptGfxInfo);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->dwMode == dwMode)
		{
#line 807
			D2ASSERT(ptUnitCofNode->ptCofData->lpbData);
			return ptUnitCofNode->ptCofData->lpbData;
		}
	}
	return NULL;
}

GFXCOFNODE * __fastcall GfxUnitFindCofNode(UNIT *ptUnit, DWORD dwWClassToken, DWORD dwMode)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;

#line 824
	D2ASSERT(ptGfxInfo);
	if (dwMode == 0xFFFFFFFF)
		dwMode = GFXUTILUnitGetMode(ptUnit);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->dwMode == dwMode && ptUnitCofNode->dwWClassToken == dwWClassToken)
			return ptUnitCofNode;
	}
	return NULL;
}

static inline DWORD GfxCofHash(const char *pszFileName)
{
	DWORD dwHash;

#line 120
	D2ASSERT(strlen(pszFileName) < MAX_COFDATA_FILENAME);
	dwHash = SStrHash(pszFileName, 1, 0);
	return ((((((dwHash & 33488896) ^ (dwHash >> 8)) >> 8) ^ (dwHash & 130816)) >> 8) ^ (dwHash & 511));
}

static inline void GfxCofName(char *pszName, const char *pszPath)
{
	int nPath = strlen(pszPath);
	const char *psz;
	int nLength;

	if (pszPath[nPath - 4] == '.')
	{
		psz = pszPath + nPath - 4;
		nLength = 0;
		while (*psz != '\\')
		{
			psz--;
			nLength++;
		}
		nLength--;
		psz++;
		strncpy(pszName, psz, nLength);
		pszName[nLength] = 0;
	}
	_strlwr(pszName);
}

static inline GFXCOFDATA *GfxCofFind(GFXCOFHASH *ptHash, char *pszName, const char *pszFileName)
{
	GFXCOFDATA *ptCofData;
	DWORD dwHash;

	GfxCofName(pszName, pszFileName);
	dwHash = GfxCofHash(pszName);
	for (ptCofData = ptHash->aptCofData[dwHash]; ptCofData; ptCofData = ptCofData->ptNext)
	{
		if (((const DWORD *)pszName)[0] == ((const DWORD *)ptCofData->szFileName)[0] && ((const DWORD *)pszName)[1] == ((const DWORD *)ptCofData->szFileName)[1])
			return ptCofData;
	}
	return NULL;
}

GFXCOFNODE * __fastcall GfxUnitLoadCofNode(UNIT *ptUnit, DWORD dwWClassToken, DWORD dwMode)
{
	DWORD eType = GfxUtil100d25b0(ptUnit);

	if (dwMode == 0xFFFFFFFF)
		dwMode = GFXUTILUnitGetMode(ptUnit);
	if (eType == UNIT_MONSTER)
	{
		GfxMonsterLoadModeSet(ptUnit, dwMode, 0, 1);
		return GfxUnitFindCofNode(ptUnit, dwWClassToken, dwMode);
	}
	if (eType == UNIT_PLAYER)
	{
		GfxPlayerSet(ptUnit, dwMode);
		return GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	}
	if (eType == UNIT_OBJECT)
	{
		GfxObjectLoadSet(ptUnit, dwMode);
		return GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	}
	return NULL;
}

static inline BOOL GfxCofNodeCurrent(UNIT *ptUnit, DWORD dwMode, DWORD dwWClassToken, BYTE **plpbData)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;

#line 892
	D2ASSERT(ptGfxInfo);
	if (dwMode == 0xFFFFFFFF)
		dwMode = GFXUTILUnitGetMode(ptUnit);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (!ptUnitCofNode)
			return FALSE;
		if (ptUnitCofNode->dwMode == dwMode)
			break;
	}
	if (ptUnitCofNode->dwWClassToken == dwWClassToken)
		return TRUE;
	*plpbData = GfxUnitFindCofData(ptUnit, dwMode);
	if (!GfxUnitRemoveCofNode(ptUnit, ptUnitCofNode->ptCofData))
	{
#line 914
		D2ASSERT(0);
	}
	return FALSE;
}

static BYTE * __fastcall GfxUnitLoadCof(UNIT *ptUnit, BYTE **plpbData, DWORD dwMode)
{
	char szPath[MAX_PATH] = {0};
	char *szFileName;
	DWORD dwWClassToken;
	GFXINFO *ptGfxInfo;
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFHASH *ptHash;
	GFXCOFDATA *ptCofData;
	DWORD *pdw;
	int i;

	dwWClassToken = 0;
	if (!GFXUTILUnitHasSets(ptUnit))
	{
#line 937
		D2ASSERT(0);
	}
	{
		COMPOSITGetCofNameForUnit(ptUnit, szPath, &dwWClassToken, 1, 1, GFXUTILUnitGetDrawInventory(ptUnit), dwMode);
		szFileName = szPath;
#line 943
		D2ASSERT(szFileName != NULL);
		ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
#line 946
		D2ASSERT(ptGfxInfo);
		if (!GfxCofNodeCurrent(ptUnit, dwMode, dwWClassToken, plpbData))
		{
#line 952
			ptUnitCofNode = (GFXCOFNODE *)D2ALLOC2(sizeof(GFXCOFNODE));
#line 953
			D2ASSERT(ptUnitCofNode);
			pdw = (DWORD *)ptUnitCofNode;
			for (i = 0; i < 5; i++)
				pdw[i] = 0;
			ptHash = !GfxUtil100d25b0(ptUnit) ? &sgtPlayerCofHash : &sgtActCofHash;
			{ char szName[MAX_PATH] = {0};
			ptCofData = GfxCofFind(ptHash, szName, szPath);
			if (!ptCofData)
			{
				ptCofData = GfxLoadCofFile(ptHash, szPath);
				if (!ptCofData)
				{
#line 974
					D2FATAL((const char *)DataArraysSprintf(szName, "Could not add cof file: %s", szPath));
				}
			}
			ptUnitCofNode->dwMode = dwMode;
			ptUnitCofNode->dwWClassToken = dwWClassToken;
			ptUnitCofNode->ptCofData = ptCofData;
			ptUnitCofNode->ptNext = ptGfxInfo->ptCofNode;
			ptGfxInfo->ptCofNode = ptUnitCofNode; }
		}
	}
	return GfxUnitFindCofData(ptUnit, dwMode);
}

static GFXCOFDATA * __fastcall GfxLoadCofFile(GFXCOFHASH *ptHash, const char *pszFile)
{
	char szName[MAX_PATH] = {0};
	GFXCOFDATA *ptNewNode;
	GFXCOFHEADER *swapCofHeader;
	BYTE *lpb;
	DWORD *pdw;
	DWORD dwHash;
	int i;

	GfxCofName(szName, pszFile);
	{ char szFind[MAX_PATH] = {0};
	if (!(GfxCofFind(ptHash, szFind, szName))) {
#line 218
		ptNewNode = (GFXCOFDATA *)D2ALLOC2(sizeof(GFXCOFDATA) + 4);
		pdw = (DWORD *)ptNewNode;
		for (i = 0; i < 7; i++)
			pdw[i] = 0;
		ptNewNode->dwFlags |= 1;
		strcpy(ptNewNode->szFileName, szName);
		lpb = (BYTE *)ArchiveAllocBufferAndRead(D2WinArchiveGetArchive(),
#line 222
			pszFile, &ptNewNode->dwSize, D2_THIS_FILE, __LINE__);
		ptNewNode->lpbData = lpb;
#line 223
		D2ASSERT(ptNewNode->lpbData);
		swapCofHeader = (GFXCOFHEADER *)ptNewNode->lpbData;
#line 227
		D2ASSERT(swapCofHeader->bNumDirections <= 64);
		dwHash = GfxCofHash(szName);
		ptNewNode->ptNext = ptHash->aptCofData[dwHash];
		ptHash->aptCofData[dwHash] = ptNewNode;
		sgdwCofMemory += ptNewNode->dwSize + 28;
		return ptNewNode; } }
	return NULL;
}

static BOOL __fastcall GfxUnitRemoveCofNode(UNIT *ptUnit, GFXCOFDATA *ptCofData)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptPrev;
	GFXCOFNODE *ptNext;

#line 852
	D2ASSERT(ptGfxInfo);
	ptPrev = NULL;
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->ptCofData == ptCofData)
		{
			ptNext = ptUnitCofNode->ptNext;
#line 860
			D2FREE2(ptUnitCofNode);
			if (!ptPrev)
				ptGfxInfo->ptCofNode = ptNext;
			else
				ptPrev->ptNext = ptNext;
			return TRUE;
		}
		ptPrev = ptUnitCofNode;
	}
	return FALSE;
}

static void __fastcall GfxMonsterLoadModeSet(UNIT *ptUnit, DWORD dwMode, DWORD dwUnused3, DWORD dwUnused4)
{
	MONSTATS *ptStats = (MONSTATS *)MonsterTblsGetStats(GFXUTILUnitGetClass(ptUnit));

	(void)dwUnused3;
	(void)dwUnused4;
#line 1040
	D2ASSERT(ptStats);
	if (dwMode == 14)
		dwMode = GFXUTILUnitGetMode(ptUnit);
	if ((&ptStats->ModeDH)[dwMode] != 1)
		return;
	if (dwMode == 12)
	{
		GfxUnitFreeCofNodes(ptUnit);
		GfxUnitSetAllModesLoaded(ptUnit, 0);
		GfxMonsterLoadSet(ptUnit, 12);
		return;
	}
	if (dwMode == 14)
		dwMode = GFXUTILUnitGetMode(ptUnit);
	GfxMonsterLoadSet(ptUnit, dwMode);
}

static BOOL __fastcall GfxMonsterLoadSet(UNIT *hUnit, DWORD dwMode)
{
	MONSTATS *ptStats;
	BYTE *lpbCofData;
	BYTE *lpbPrev;
	int nClass;
	char szMessage[256];

#line 994
	D2ASSERT(GFXUTILUnitGetType(hUnit) == UNIT_MONSTER);
	nClass = GFXUTILUnitGetClass(hUnit);
	ptStats = (MONSTATS *)MonsterTblsGetStats(nClass);
#line 999
	D2ASSERT(ptStats);
	if ((&ptStats->ModeDH)[dwMode] == 1)
	{
		if (GFXUTILUnitGetModeLoaded(hUnit, (int)dwMode))
			return FALSE;
		lpbPrev = NULL;
		lpbCofData = GfxUnitLoadCof(hUnit, &lpbPrev, dwMode);
#line 1017
		D2ASSERT(lpbCofData);
		GFXUTILUnitSetModeLoaded(hUnit, (int)dwMode, 1);
		return TRUE;
	}
#line 1025
	D2FATAL((const char *)DataArraysSprintf(szMessage, "[GFX.CPP] Mode (%i) is not used by monster (%i)", dwMode, nClass));
	return FALSE;
}

static BOOL __fastcall GfxObjectLoadSet(UNIT *hUnit, DWORD dwMode)
{
	OBJECTSTXT *ptStats;
	BYTE *lpbCofData;
	BYTE *lpbPrev;
	int nClass;
	char szMessage[256];

#line 1076
	D2ASSERT(GFXUTILUnitGetType(hUnit) == UNIT_OBJECT);
	nClass = GFXUTILUnitGetClass(hUnit);
	ptStats = (OBJECTSTXT *)ObjTblsGetObject(nClass);
#line 1081
	D2ASSERT(ptStats);
	if (ptStats->Mode[dwMode] == 1)
	{
		if (GFXUTILUnitGetModeLoaded(hUnit, (int)dwMode))
			return FALSE;
		lpbPrev = NULL;
		lpbCofData = GfxUnitLoadCof(hUnit, &lpbPrev, dwMode);
#line 1099
		D2ASSERT(lpbCofData);
		GFXUTILUnitSetModeLoaded(hUnit, (int)dwMode, 1);
		return TRUE;
	}
#line 1107
	D2FATAL((const char *)DataArraysSprintf(szMessage, "[GFX.CPP] Mode (%i) is not used by object (%i)", dwMode, nClass));
	return FALSE;
}

static inline void GfxPlayerSet(UNIT *hUnit, DWORD dwMode)
{
	BYTE *lpbCurrCofData;
	BYTE *lpbPrev;

#line 1118
	D2ASSERT(GFXUTILUnitGetType(hUnit) == UNIT_PLAYER);
	lpbPrev = NULL;
	lpbCurrCofData = GfxUnitLoadCof(hUnit, &lpbPrev, dwMode);
#line 1122
	D2ASSERT(lpbCurrCofData);
	GFXUTILUnitSetModeLoaded(hUnit, (int)dwMode, 1);
}

void __fastcall GfxInit(DWORD dwBytes)
{
	char szPath[MAX_PATH];
	int i;

	sgdwNearSetsTick = 0;
	sgdwCofMemoryMax = dwBytes;
	memset(&sgtPlayerCofHash, 0, sizeof(sgtPlayerCofHash));
	memset(&sgtActCofHash, 0, sizeof(sgtActCofHash));
	for (i = 0; i < (int)(sizeof sgatPlayerClassSets / (sizeof(DWORD))); i++)
		((DWORD *)sgatPlayerClassSets)[i] = 0;
	for (i = 0; i < (int)(sizeof sgatMonsterClassSets / (sizeof(DWORD))); i++)
		((DWORD *)sgatMonsterClassSets)[i] = 0;
	sgdwNeedPlayDisc = D2WinArchiveNeedPlayDisc();
	GFXUTILInitTokenCodes();
	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL", sgapszCofFileNames[4]);
	GfxLoadCofTable(&sgtPlayerCofHash, szPath);
}

static void __fastcall GfxLoadCofTable(GFXCOFHASH *ptHash, const char *pszFile)
{
	GFXCOFDATA *ptCofData;
	GFXCOFHEADER *swapCofHeader;
	BYTE *lpb;
	DWORD dwLeft;
	DWORD dwHash;

	if (ptHash->fLoaded)
		return;
	ptHash->lpbFileData = (BYTE *)ArchiveAllocBufferAndRead(D2WinArchiveGetArchive(),
#line 260
		pszFile, &ptHash->dwFileSize, D2_THIS_FILE, __LINE__);
#line 261
	D2ASSERT(ptHash->lpbFileData);
	lpb = ptHash->lpbFileData;
	dwLeft = ptHash->dwFileSize;
	sgdwCofMemory += dwLeft;
	while (dwLeft)
	{
		ptCofData = (GFXCOFDATA *)lpb;
		if (ptCofData->dwFlags)
			ptCofData->dwFlags = 0;
		swapCofHeader = (GFXCOFHEADER *)(lpb + sizeof(GFXCOFDATA));
#line 287
		D2ASSERT(swapCofHeader->bNumDirections <= 64);
		lpb += sizeof(GFXCOFDATA);
		ptCofData->lpbData = lpb;
		dwHash = GfxCofHash(ptCofData->szFileName);
		ptCofData->ptNext = ptHash->aptCofData[dwHash];
		ptHash->aptCofData[dwHash] = ptCofData;
		lpb += ptCofData->dwSize;
		dwLeft -= sizeof(GFXCOFDATA) + ptCofData->dwSize;
	}
	ptHash->fLoaded = TRUE;
}

DWORD __fastcall GfxShutdown(void)
{
	GfxFreePlayerCofTable();
	return GfxFreeActCofTable();
}

DWORD __fastcall GfxCreateUnitInfo(void)
{
	GFXINFO *ptGfxInfo;
	DWORD *pdw;
	int i;

#line 1829
	ptGfxInfo = (GFXINFO *)D2ALLOC2(sizeof(GFXINFO));
#line 1830
	D2ASSERT(ptGfxInfo);
	pdw = (DWORD *)ptGfxInfo;
	for (i = 0; i < 15; i++)
		pdw[i] = 0;
	ptGfxInfo->dwFirstShift = 2;
	ptGfxInfo->dwShift = 2;
	return (DWORD)ptGfxInfo;
}

static __inline void GfxFreeOverlays(GFXINFO *ptGfxInfo)
{
	GFXOVERLAY *ptOverlay;
	GFXOVERLAY *ptNext;

	for (ptOverlay = ptGfxInfo->ptOverlay; ptOverlay; ptOverlay = ptNext)
	{
		ptNext = ptOverlay->ptNext;
		if (ptOverlay->ptLight)
			DLightMapDestroyLight(ptOverlay->ptLight);
#line 1517
		D2FREE2(ptOverlay);
	}
}

void __fastcall GfxDestroyUnitInfo(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptNext;

#line 1845
	D2ASSERT(ptGfxInfo);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptNext)
	{
		ptNext = ptUnitCofNode->ptNext;
#line 1851
		D2FREE2(ptUnitCofNode);
	}
	GfxFreeOverlays(ptGfxInfo);
#line 1857
	D2FREE2(ptGfxInfo);
}

void __fastcall GfxUnitFreeCofNodes(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptNext;

#line 1867
	D2ASSERT(ptGfxInfo);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptNext)
	{
		ptNext = ptUnitCofNode->ptNext;
#line 1873
		D2FREE2(ptUnitCofNode);
	}
	ptGfxInfo->ptCofNode = NULL;
}

void __fastcall GfxUnitFreeCofNodesKeepDeath(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptNext;
	GFXCOFNODE *ptPrev;

#line 1886
	D2ASSERT(ptGfxInfo);
	ptPrev = NULL;
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptNext)
	{
		ptNext = ptUnitCofNode->ptNext;
		if (ptUnitCofNode->dwMode == 0 || ptUnitCofNode->dwMode == 17)
		{
			ptPrev = ptUnitCofNode;
			continue;
		}
#line 1896
		D2FREE2(ptUnitCofNode);
		if (!ptPrev)
			ptGfxInfo->ptCofNode = ptNext;
		else
			ptPrev->ptNext = ptNext;
	}
}

BOOL __fastcall GfxUnitDrawShadowCel(UNIT *ptUnit)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	DWORD dwCount;
	DWORD dwFrame;
	BOOL fPerspective = D2GfxGetPerspective();
	DWORD dwMode = GFXUTILUnitGetMode(ptUnit);
	int nXOffset = 0;
	int nYOffset = 0;
	int nX;
	int nY;
	OBJECTSTXT *ptStats;
	BYTE dwDirection;
	int nScroll;

	if (GfxUtil100d25b0(ptUnit) == UNIT_OBJECT)
	{
		ptStats = (OBJECTSTXT *)ObjTblsGetObject(GFXUTILUnitGetClass(ptUnit));
#line 1938
		D2ASSERT(ptStats);
		if (!ptStats->Draw || !ptStats->BlocksLight[dwMode])
			return FALSE;
		nXOffset = ptStats->Xoffset;
		nYOffset = ptStats->Yoffset;
	}
	nX = nXOffset - ScrollGetOffsetX() + ParticleGetAcrossWhole(ptUnit) + (int)UnitGetScreenX(ptUnit);
	nY = nYOffset - ScrollGetOffsetY() + ParticleGetDownWhole(ptUnit) + (int)UnitGetScreenY(ptUnit);
	if (fPerspective)
	{
		nScroll = ScrollGetSplit();
		if (nScroll == -160)
			nX -= 160;
		else if (nScroll == 160)
			nX += 160;
		nY += 16;
	}
	if (!GfxUnitTestOnScreen(ptUnit, nX, nY, 0))
		return FALSE;
	dwDirection = UnitGetPathFlagByte(ptUnit);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, dwDirection, dwFrame, &dwOut, 1, 0xFFFFFFFF))
		return FALSE;
	D2GfxScaleDrawSpriteShadow(&tCelContext, nX, nY);
	return TRUE;
}

BOOL __fastcall GfxUnitDrawShadow(UNIT *ptUnit)
{
	D2CELCONTEXT tCelContext;
	DWORD dwIndex;
	DWORD dwOut;
	DWORD dwBaseDirections;
	DWORD dwCount;
	DWORD dwDirectionIndex;
	int nMax;
	DWORD dwDirection;
	DWORD dwFrame;
	BOOL fOption;
	BOOL fSwitched;
	BOOL fPerspective;
	int nX;
	int nY;
	int nDrawX;
	int nDrawY;
	int nHalf;
	int nTileX;
	int nTileY;
	int nScroll;
	DWORD dwMode;
	DWORD dwWClassToken;
	GFXCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int eComponent;
	DWORD i;

	if (ptUnit->dwFlags0 & 32)
		return FALSE;
	if (!GFXUTILUnitHasSets(ptUnit))
	{
		GfxUnitDrawShadowCel(ptUnit);
		return TRUE;
	}
	fSwitched = FALSE;
	fOption = D2GfxGetPerspectiveAllowed();
	if (fOption && D2GfxGetPerspective() && ptUnit == UnitGetPlayer() && GFXUTILUnitGetType(ptUnit) == UNIT_PLAYER)
	{
		D2GfxSetPerspectiveAllowed(FALSE);
		fSwitched = TRUE;
	}
	fPerspective = D2GfxGetPerspective();
	if (fPerspective)
	{
		nHalf = ParticleGetUp(ptUnit) / 2;
		nTileX = (int)UnitGetXFixed(ptUnit) - nHalf;
		nTileY = (int)UnitGetYFixed(ptUnit) - nHalf;
		if (!D2GfxScaleTestPerspectiveRange(nTileX, nTileY))
		{
			if (fSwitched)
				D2GfxSetPerspectiveAllowed(fOption);
			return FALSE;
		}
		D2GfxScaleProjectPoint(nTileX, nTileY, 0, &nX, &nY);
		nX += ScrollGetOffsetX();
		nY = nY + ScrollGetOffsetY() + 16;
	}
	else
	{
		nHalf = ParticleGetScreenHeight(ptUnit) / 2;
		nX = (int)UnitGetScreenX(ptUnit) + nHalf;
		nY = (int)UnitGetScreenY(ptUnit) + nHalf;
	}
	if (fSwitched)
		nY -= 8;
	nX += ParticleGetScreenX(ptUnit);
	nY += ParticleGetScreenY(ptUnit);
	nDrawX = nX - ScrollGetOffsetX() - 2;
	nDrawY = nY - ScrollGetOffsetY();
	if (fPerspective)
	{
		nScroll = ScrollGetSplit();
		if (nScroll == -160)
			nDrawX -= 160;
		else if (nScroll == 160)
			nDrawX += 160;
	}
	if (!GfxUnitTestOnScreen(ptUnit, nDrawX, nDrawY, 0))
	{
		if (fSwitched)
			D2GfxSetPerspectiveAllowed(fOption);
		return FALSE;
	}
	dwMode = GFXUTILUnitGetMode(ptUnit);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	dwWClassToken = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, GFXUTILUnitGetDrawInventory(ptUnit), (DWORD)&dwIndex, dwMode, 0);
	ptUnitCofNode = GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	if (!ptUnitCofNode)
	{
		ptUnitCofNode = GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
#line 2112
		D2ASSERT(ptUnitCofNode);
	}
	lpbCofData = GfxUnitFindCofData(ptUnit, dwMode);
#line 2115
	D2ASSERT(lpbCofData);
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
	dwDirection = UnitGetPathFlagByte(ptUnit);
	GFXUTILUnitUpdateDirection(ptUnit, dwMode, &dwDirection, &dwDirectionIndex, &dwBaseDirections, ptCofHeader->bNumDirections, 1);
	lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, dwDirectionIndex, dwFrame);
#line 2126
	D2ASSERT(lpbCompByte);
	nMax = 0;
	if (GFXUTILUnitCountComponentCels(ptUnit, ptCofHeader, lpbCompByte, &nMax, dwDirection, dwFrame) <= 0)
	{
		if (fSwitched)
			D2GfxSetPerspectiveAllowed(fOption);
		return FALSE;
	}
	for (i = 0; i < ptCofHeader->bNumLayers; i++)
	{
		eComponent = lpbCompByte[i];
#line 2144
		D2ASSERT(eComponent < NUM_COMPONENTS);
		if (!GFXUTILCofTestLayerShadow(lpbCofData, eComponent))
			continue;
		memset(&tCelContext, 0, sizeof(tCelContext));
		if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, dwDirection, dwFrame, &dwOut, (BYTE)eComponent, 0xFFFFFFFF))
			D2GfxScaleDrawSpriteShadow(&tCelContext, nDrawX, nDrawY);
	}
	if (fSwitched)
		D2GfxSetPerspectiveAllowed(fOption);
	return TRUE;
}

BOOL __fastcall GfxUnitDrawColorCel(UNIT *ptUnit)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	DWORD dwCount;
	DWORD dwFrame;
	int nXOffset = 0;
	int nYOffset = 0;
	DWORD dwMode = GFXUTILUnitGetMode(ptUnit);
	BOOL fPerspective = D2GfxGetPerspective();
	OBJECTSTXT *ptStats;
	int nX;
	int nY;
	BYTE bDirection;
	BYTE bColor;
	int nScroll;

	if (GfxUtil100d25b0(ptUnit) == UNIT_OBJECT)
	{
		ptStats = (OBJECTSTXT *)ObjTblsGetObject(GFXUTILUnitGetClass(ptUnit));
#line 2226
		D2ASSERT(ptStats);
		if (!ptStats->Draw || !ptStats->BlocksLight[dwMode])
			return FALSE;
		nXOffset = ptStats->Xoffset;
		nYOffset = ptStats->Yoffset;
	}
	nX = nXOffset - ScrollGetOffsetX() + (int)UnitGetScreenX(ptUnit);
	nY = nYOffset - ScrollGetOffsetY() + (int)UnitGetScreenY(ptUnit);
	if (fPerspective)
	{
		nScroll = ScrollGetSplit();
		if (nScroll == -160)
			nX -= 160;
		else if (nScroll == 160)
			nX += 160;
	}
	if (!GfxUnitTestOnScreen(ptUnit, nX, nY, 0))
		return FALSE;
	bColor = GfxUnitGetDrawColor(ptUnit);
	bDirection = UnitGetPathFlagByte(ptUnit);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, bDirection, dwFrame, &dwOut, 1, 0xFFFFFFFF))
		return FALSE;
	D2GfxWindowDrawCelOutline(&tCelContext, nX, nY, bColor);
	return TRUE;
}

static BYTE __fastcall GfxUnitGetDrawColor(UNIT *ptUnit)
{
	MONSTATS *ptMonStats;
	int nMaxLife;
	int nPercent;

	if (!sgfUnitDrawColorsMade)
	{
		sgabLifeColors[0] = (BYTE)D2WinPaletteGetColor(0, 192, 0);
		sgabLifeColors[1] = (BYTE)D2WinPaletteGetColor(224, 224, 0);
		sgabLifeColors[2] = (BYTE)D2WinPaletteGetColor(224, 0, 0);
		sgabLifeColors[3] = (BYTE)D2WinPaletteGetColor(0, 0, 192);
		sgfUnitDrawColorsMade = TRUE;
	}
	if (GfxUtil100d25b0(ptUnit) == UNIT_MONSTER)
	{
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(GFXUTILUnitGetClass(ptUnit));
		if (ptMonStats->bInteract)
			return sgabLifeColors[3];
		nMaxLife = StatsUnitCalcMaxHp(ptUnit);
		if (nMaxLife)
		{
			nPercent = (int)((DWORD)StatsUnitGetValue(ptUnit, 6) * 100u) / nMaxLife;
			if (nPercent < 33)
				return sgabLifeColors[2];
			if (nPercent < 66)
				return sgabLifeColors[1];
		}
	}
	return sgabLifeColors[0];
}

BOOL __fastcall GfxUnitDrawColor(UNIT *ptUnit)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	DWORD dwBaseDirections;
	DWORD dwIndex;
	DWORD dwCount;
	int nMax;
	DWORD dwDirectionIndex;
	DWORD dwDirection;
	DWORD dwFrame;
	int nX;
	int nY;
	BOOL fPerspective = D2GfxGetPerspective();
	DWORD eType = GFXUTILUnitGetType(ptUnit);
	int nHeight;
	int nScroll;
	BYTE bColor;
	DWORD dwMode;
	DWORD dwWClassToken;
	GFXCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int eComponent;
	DWORD i;

	if (eType != UNIT_PLAYER && eType != UNIT_MONSTER && eType != UNIT_OBJECT)
	{
		GfxUnitDrawColorCel(ptUnit);
		return TRUE;
	}
	if (fPerspective)
	{
		nHeight = ParticleGetScreenHeight(ptUnit);
		D2GfxScaleProjectPoint(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), nHeight, &nX, &nY);
		nScroll = ScrollGetSplit();
		if (nScroll == -160)
			nX -= 160;
		else if (nScroll == 160)
			nX += 160;
		nY += 16;
		nX += ParticleGetScreenX(ptUnit);
		nY += ParticleGetScreenY(ptUnit);
	}
	else
	{
		nX = (int)UnitGetScreenX(ptUnit) - ScrollGetOffsetX() + ParticleGetScreenX(ptUnit);
		nY = (int)UnitGetScreenY(ptUnit) - ScrollGetOffsetY() + ParticleGetScreenY(ptUnit);
		nY += ParticleGetScreenHeight(ptUnit);
	}
	if (!(!GfxUnitTestOnScreen(ptUnit, nX, nY, 0)))
	{
		bColor = GfxUnitGetDrawColor(ptUnit);
		dwMode = GFXUTILUnitGetMode(ptUnit);
		dwDirection = UnitGetPathFlagByte(ptUnit);
		UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
		dwWClassToken = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, GFXUTILUnitGetDrawInventory(ptUnit), (DWORD)&dwIndex, dwMode, 0);
		ptUnitCofNode = GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
		if (!ptUnitCofNode)
		{
			ptUnitCofNode = GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
#line 2346
			D2ASSERT(ptUnitCofNode);
		}
		lpbCofData = GfxUnitFindCofData(ptUnit, dwMode);
#line 2349
		D2ASSERT(lpbCofData);
		ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
		GFXUTILUnitUpdateDirection(ptUnit, dwMode, &dwDirection, &dwDirectionIndex, &dwBaseDirections, ptCofHeader->bNumDirections, 1);
		lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, dwDirectionIndex, dwFrame);
#line 2359
		D2ASSERT(lpbCompByte);
		nMax = 0;
		if (GFXUTILUnitCountComponentCels(ptUnit, ptCofHeader, lpbCompByte, &nMax, dwDirection, dwFrame) <= 0)
			return FALSE;
		for (i = 0; i < ptCofHeader->bNumLayers; i++)
		{
			eComponent = lpbCompByte[i];
			if (!GFXUTILUnitTestComponentSelect(ptUnit, (DWORD)eComponent))
				continue;
			memset(&tCelContext, 0, sizeof(tCelContext));
			if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, dwDirection, dwFrame, &dwOut, (BYTE)eComponent, 0xFFFFFFFF))
				D2GfxWindowDrawCelOutline(&tCelContext, nX, nY, bColor); }
		return TRUE; }
	return FALSE;
}

BOOL __fastcall GfxItemDrawInPanel(UNIT *hItem, int nX, int nY)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	BYTE bTransform;
	DWORD dwPile;
	DWORD dwGold;
	BYTE *pbColors;

#line 2406
	D2ASSERT(GFXUTILUnitGetType(hItem) == UNIT_ITEM);
	dwPile = 0;
#line 2411
	if (ITEMSGetTypeDebug(hItem) == 4)
	{
		dwGold = StatsUnitGetValue(hItem, 14);
		if (dwGold >= 100)
		{
			if (dwGold < 500)
				dwPile = 1;
			else
				dwPile = dwGold < 5000 ? 2 : 3;
		}
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (!GFXUTILUnitGetCelContext(&tCelContext, hItem, 0, dwPile, 0, &dwOut, 1, 0xFFFFFFFF))
		return FALSE;
	if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
		return FALSE;
	if (!GFXUTILCelTestOnScreen(tCelContext.hCel, nX, (int)D2CMPCelGetHeight(tCelContext.hCel) + nY, 0))
		return FALSE;
	pbColors = ITEMSGetColorTransform(0, hItem, &bTransform, 1);
	D2GfxScaleDrawCel(&tCelContext, nX, D2CMPCelGetHeight(tCelContext.hCel) + (DWORD)nY, 0xFFFFFFFF, 5, pbColors);
	GfxUnitDrawOverlays(hItem, 255, 0, (int)((D2CMPCelGetWidth(tCelContext.hCel) >> 1) + (DWORD)nX), (int)((D2CMPCelGetHeight(tCelContext.hCel) >> 1) + (DWORD)nY), 0);
	return TRUE;
}

static void __fastcall GfxUnitDrawOverlays(UNIT *ptUnit, DWORD dwLight, BOOL fPreDraw, int nX, int nY, BOOL fPerspectiveOff)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlay;
	OVERLAYTXT *ptStats;
	BOOL fPerspective;
	BOOL fDraw;
	int nPlaceX;
	int nPlaceY;
	int nFrame;
	int nScroll;
#line 521
	D2ASSERT(ptGfxInfo);
	fPerspective = D2GfxGetPerspective();
	ptOverlay = ptGfxInfo->ptOverlay;
	if (!ptOverlay)
		return;
	if (fPerspective && (GfxUtil100d25b0(ptUnit) != UNIT_ITEM || GFXUTILUnitGetMode(ptUnit) == 3))
	{

		D2GfxScaleProjectPoint(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), 0, &nX, &nY);
		nScroll = ScrollGetSplit();
		if (nScroll == -160)
			nX -= 160;
		else if (nScroll == 160)
			nX += 160;
		nPlaceX = nX;
		nPlaceY = nY + 16;
	}
	else
	{
		nPlaceX = (int)UnitGetScreenX(ptUnit);
		nPlaceX -= ScrollGetOffsetX();
		nPlaceY = (int)UnitGetScreenY(ptUnit);
		nPlaceY -= ScrollGetOffsetY();
		if (GfxUtil100d25b0(ptUnit) == UNIT_ITEM && nX != -1 && nY != -1)
		{
			nPlaceX = nX;
			nPlaceY = nY;
		}
	}
	nPlaceX += ParticleGetScreenX(ptUnit);
	nPlaceY += ParticleGetScreenY(ptUnit);
	nPlaceY += ParticleGetScreenHeight(ptUnit);
	if (fPerspectiveOff)
		nPlaceY -= 8;
	while (ptOverlay)
	{
		fDraw = TRUE;
		if (ptOverlay->dwPreDraw && !fPreDraw)
			fDraw = FALSE;
		if (!ptOverlay->dwPreDraw && fPreDraw)
			fDraw = FALSE;
		if (ptOverlay->eType == 6 && !ptOverlay->field_08)
			fDraw = FALSE;
		if ((ptOverlay->eType != 8 || ptOverlay->dwShown) && fDraw)
		{
			D2CELCONTEXT tCelContext;

			nFrame = ptOverlay->nAnimPos >> 8;
			ptStats = (OVERLAYTXT *)OverlayTblsGetOverlay(ptOverlay->eClass);
#line 610
			D2ASSERT(ptStats);
			memset(&tCelContext, 0, sizeof(tCelContext));
			tCelContext.dwOverlayClass = (DWORD)ptOverlay->eClass;
			if (!GFXUTILUnitGetCelContext(&tCelContext, NULL, 0, UnitGetPathFlagByte(ptUnit), (DWORD)nFrame, (DWORD *)&nX, 1, 0xFFFFFFFF))
				continue;
			if (nFrame < (ptOverlay->nAnimLength >> 8))
			{
				if (ptStats->LocalBlood && GameGetColor())
					PalShiftGetGreenBlood();
				D2GfxScaleDrawCel(&tCelContext, nPlaceX + (int)ptOverlay->dwXoffset, nPlaceY + (int)ptOverlay->dwYoffset, dwLight, ptStats->Trans, 0);
			}
		}
		ptOverlay = ptOverlay->ptNext;
	}
}

static DWORD GfxUnitHighlightLight(DWORD dwLight)
{
	int nLow;

	nLow = (int)(dwLight & 255) << 1;
	if (nLow <= 64)
		nLow = 64;
	else if (nLow >= 255)
		nLow = 255;
	return (dwLight & 0xFFFFFF00) | (DWORD)nLow;
}

static inline BOOL GfxUnitDrawSets(UNIT *ptUnit, DWORD dwLight, int nX, int nY, DWORD dwArg5, DWORD dwWithOverlays)
{
	D2CELCONTEXT tCelContext;
	DWORD dwIndex;
	DWORD dwBaseDirections;
	DWORD dwCount;
	DWORD dwFrame;
	DWORD dwDirectionIndex;
	DWORD dwDirection;
	DWORD dwOut;
	DWORD eType3;
	OBJECTSTXT *ptStats;
	int nDrawX;
	int nDrawY;
	int nScroll;
	BOOL fPersp;
	BOOL fOption;
	BOOL fSwitched;
	BOOL fOrder;
	BOOL fColors;
	BOOL fSelected;
	BOOL fOwnMode;
	DWORD dwMode;
	DWORD dwWClassToken;
	DWORD dwTileX;
	DWORD dwTileY;
	BYTE *pbShift;
	BYTE *pbDraw;
	GFXCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int eComponent;
	int i;
	eType3 = GFXUTILUnitGetType(ptUnit);
	nDrawX = nX - ScrollGetOffsetX();
	nDrawY = nY - ScrollGetOffsetY();
	fPersp = D2GfxGetPerspective();
	nScroll = ScrollGetSplit();
	if (fPersp)
	{
		if (nScroll == -160)
			nDrawX -= 160;
		else if (nScroll == 160)
			nDrawX += 160;
	}
	fSwitched = FALSE;
	fOption = D2GfxGetPerspectiveAllowed();
	if (fOption && fPersp && ptUnit == UnitGetPlayer() && eType3 == UNIT_PLAYER)
	{
		D2GfxSetPerspectiveAllowed(FALSE);
		fSwitched = TRUE;
		fPersp = FALSE;
	}
	if (!GfxUnitTestOnScreen(ptUnit, nDrawX, nDrawY, 1))
	{
		if (fSwitched)
			D2GfxSetPerspectiveAllowed(fOption);
		return FALSE;
	}
	if (dwWithOverlays)
		GfxUnitDrawOverlays(ptUnit, dwLight, TRUE, -1, -1, fSwitched);
	dwMode = GFXUTILUnitGetMode(ptUnit);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	pbShift = NULL;
	if (ptUnit->field_8c)
		pbShift = D2WinPaletteGetHueRamp(ptUnit->field_8c - 1);
	dwWClassToken = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, GFXUTILUnitGetDrawInventory(ptUnit), (DWORD)&dwIndex, dwMode, 0);
	ptUnitCofNode = GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	if (!ptUnitCofNode)
	{
		ptUnitCofNode = GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
#line 1242
		D2ASSERT(ptUnitCofNode);
	}
	lpbCofData = GfxUnitFindCofData(ptUnit, dwMode);
#line 1244
	D2ASSERT(lpbCofData);
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
	if (!pbShift)
		pbShift = PalShiftFindTable(ptUnit);
	fSelected = UnitTestSelectedUnit(ptUnit);
	dwDirection = UnitGetPathFlagByte(ptUnit);
	GFXUTILUnitUpdateDirection(ptUnit, dwMode, &dwDirection, &dwDirectionIndex, &dwBaseDirections, ptCofHeader->bNumDirections, 1);
	lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, dwDirectionIndex, dwFrame);
#line 1262
	D2ASSERT(lpbCompByte);
	fOrder = FALSE;
	if (eType3 == UNIT_OBJECT)
	{
		ptStats = (OBJECTSTXT *)ObjTblsGetObject(GFXUTILUnitGetClass(ptUnit));
		if (ptStats->OrderFlag[dwMode] == 1)
			fOrder = TRUE;
	}
	fColors = TRUE;
	if (StatsUnitTestNoColors(ptUnit))
	{
		if (ptUnit != UnitGetPlayer())
			fColors = FALSE;
		else if (!ClientDisplayIs3D())
			fColors = FALSE;
	}
	for (i = 0; i < (int)ptCofHeader->bNumLayers; i++)
	{
		int nDrawMode;

		eComponent = lpbCompByte[i];
#line 1295
		D2ASSERT(eComponent < NUM_COMPONENTS);
		pbDraw = pbShift;
		if (eComponent == 15)
		{
			pbDraw = NULL;
			if (GFXUTILUnitGetType(ptUnit) == UNIT_MONSTER && ((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->BloodLocal == 1 && GameGetColor())
				pbDraw = (BYTE *)PalShiftGetGreenBlood();
		}
		memset(&tCelContext, 0, sizeof(tCelContext));
		dwOut = 0xFFFFFFFF;
		if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, dwDirection, dwFrame, &dwOut, (BYTE)eComponent, 0xFFFFFFFF))
			continue;
		nDrawMode = 5;
		fOwnMode = GFXUTILUnitGetOwnDrawMode(ptUnit, eComponent, &nDrawMode, dwOut);
		if (fColors && (eType3 != UNIT_PLAYER || ptUnit->field_8c != 108))
			pbDraw = GFXUTILUnitGetComponentColors(ptUnit, eComponent, pbDraw);
		if (GFXUTILCofHasLayerDrawMode(lpbCofData, eComponent))
		{
			if (dwArg5)
				nDrawMode = 1;
			else if (!fOwnMode)
				nDrawMode = (int)GFXUTILCofGetLayerDrawMode(lpbCofData, eComponent);
			if (fPersp && fOrder)
			{
				dwTileX = UnitGetXFixed(ptUnit);
				dwTileY = UnitGetYFixed(ptUnit);
				D2GfxScaleDrawCelPerspective(&tCelContext, dwTileX, dwTileY, dwLight, nDrawMode, nScroll, pbDraw);
			}
			else
				D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, nDrawMode, pbDraw);
		}
		else if (!fSelected && !fOwnMode && !dwArg5)
		{
			if (fPersp && fOrder)
			{
				dwTileX = UnitGetXFixed(ptUnit);
				dwTileY = UnitGetYFixed(ptUnit);
				D2GfxScaleDrawCelPerspective(&tCelContext, dwTileX, dwTileY, dwLight, 5, nScroll, pbDraw);
			}
			else
				D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, 5, pbDraw);
		}
		else
		{
			if (dwArg5)
				nDrawMode = 1;
			else if (!fOwnMode && fSelected)
			{
				nDrawMode = 7;
				dwLight = GfxUnitHighlightLight(dwLight);
			}
			D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, nDrawMode, pbDraw);
		}
	}
	if (dwWithOverlays)
		GfxUnitDrawOverlays(ptUnit, dwLight, FALSE, -1, -1, fSwitched);
	if (fSwitched)
		D2GfxSetPerspectiveAllowed(fOption);
	return TRUE;
}

BOOL __fastcall GfxUnitDraw(UNIT *ptUnit, DWORD dwLight, int nX, int nY, DWORD dwArg5, DWORD dwWithOverlays)
{
	D2CELCONTEXT tCelContext;
	DWORD dwCount;
	DWORD dwFrame;
	DWORD dwDirection;
	BYTE bDirection;
	DWORD dwOut;
	BYTE bTransform;
	BOOL fPerspective = D2GfxGetPerspective();
	DWORD eType;
	OBJECTSTXT *ptStats;
	MISSILESTXT *ptMissile;
	int nOffsetX;
	int nOffsetY;
	int nDrawX;
	int nDrawY;
	int nScroll;
	BOOL fSelected;
	DWORD dwGold;
	BYTE *pbShift;
	BYTE *pbColors;
	int nDrawMode;

	if (GFXUTILUnitGetType(ptUnit) == 5)
		return FALSE;
	if (UnitUpdateDrawColorCount(ptUnit))
		GfxUnitDrawColor(ptUnit);
	eType = GFXUTILUnitGetType(ptUnit);
	nOffsetX = 0;
	nOffsetY = 0;
	nX += ParticleGetScreenX(ptUnit);
	nY += ParticleGetScreenY(ptUnit);
	nY += ParticleGetScreenHeight(ptUnit);
	if (eType == UNIT_OBJECT)
	{
		DWORD t07 = GFXUTILUnitGetClass(ptUnit);
		ptStats = (OBJECTSTXT *)ObjTblsGetObject(t07);
#line 2516
		D2ASSERT(ptStats);
		if (!ptStats->Draw)
			return FALSE;
		nOffsetX = ptStats->Xoffset;
		nOffsetY = ptStats->Yoffset;
		nX += nOffsetX;
		nY += nOffsetY;
	}
	if (GFXUTILUnitHasSets(ptUnit))
		return GfxUnitDrawSets(ptUnit, dwLight, nX, nY, dwArg5, dwWithOverlays);
	bDirection = UnitGetPathFlagByte(ptUnit);
	UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwCount);
	if (ptUnit->field_8c)
	{
		pbShift = D2WinPaletteGetHueRamp(ptUnit->field_8c - 1);
		if (ptUnit == UnitGetPlayer())
			pbShift = NULL;
	}
	else
		pbShift = NULL;
	dwDirection = bDirection;
#line 2555
	if (eType == UNIT_ITEM && ITEMSGetTypeDebug(ptUnit) == 4)
	{
		dwGold = StatsUnitGetValue(ptUnit, 14);
		if (dwGold < 100)
			dwDirection = 0;
		else if (dwGold < 500)
			dwDirection = 1;
		else
			dwDirection = dwGold < 5000 ? 2 : 3;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, dwDirection, dwFrame, &dwOut, 1, 0xFFFFFFFF))
		return FALSE;
	if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
		return FALSE;
	nDrawX = nOffsetX + nX - ScrollGetOffsetX();
	nDrawY = nY + nOffsetY - ScrollGetOffsetY();
	if (fPerspective)
	{
		nScroll = ScrollGetSplit();
		if (nScroll == -160)
			nDrawX -= 160;
		else if (nScroll == 160)
			nDrawX += 160;
	}
	fSelected = SelectFindSelectedUnit() == ptUnit;
	if (fSelected)
	{
		dwLight = GfxUnitHighlightLight(dwLight);
	}
	if (eType == UNIT_MISSILE)
	{
		DWORD t14 = GFXUTILUnitGetClass(ptUnit);
		ptMissile = (MISSILESTXT *)MissileTblsGetMissile(t14);
		nDrawMode = 5;
		if (ptMissile->Trans == 1)
			nDrawMode = 3;
		if (ptMissile->Trans == 2)
			nDrawMode = 4;
		if (fSelected)
			nDrawMode = 7;
		if (ptMissile->LocalBlood && GameGetColor())
			pbShift = (BYTE *)PalShiftGetGreenBlood();
		D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, nDrawMode, pbShift);
		return TRUE; }
	nDrawMode = 5;
	if (fSelected)
		nDrawMode = 7;
	if (eType == UNIT_ITEM) {
		pbColors = ITEMSGetColorTransform(0, ptUnit, &bTransform, 0);
		if (pbColors)
			pbShift = pbColors; }
	D2GfxScaleDrawCel(&tCelContext, nDrawX, nDrawY, dwLight, nDrawMode, pbShift);
	if (dwWithOverlays)
		GfxUnitDrawOverlays(ptUnit, dwLight, FALSE, -1, -1, FALSE);
	return TRUE;
}

void __fastcall GfxDrawRect(int nX, int nY, int nWidth, int nHeight, BYTE bColor, DWORD dwEnvIndex)
{
	D2GfxScaleFillSpan(nX, nY, nWidth + nX, nHeight + nY, bColor, dwEnvIndex);
}

void __fastcall GfxUnitFreeSetsAndFlags(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo;
	GFXCOFNODE *ptUnitCofNode;
	GFXCOFNODE *ptNext;
	int eComponent;
	int i;

	for (eComponent = 0; eComponent < NUM_COMPONENTS; eComponent++)
	{
#line 1468
		D2ASSERT(eComponent < NUM_COMPONENTS);
		for (i = 0; i < NUM_COMPONENTS; i++)
			GFXUTILUnitSetModeLoaded(ptUnit, i, 0);
		ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
#line 1477
		D2ASSERT(ptGfxInfo);
		for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptNext)
		{
			ptNext = ptUnitCofNode->ptNext;
#line 1482
			D2FREE2(ptUnitCofNode);
		}
		ptGfxInfo->ptCofNode = NULL;
	}
}

void __fastcall GfxUnitSetAllModesLoaded(UNIT *ptUnit, BYTE bLoaded)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	int i;

#line 2711
	D2ASSERT(ptGfxInfo);
	for (i = 0; i < 20; i++)
		ptGfxInfo->atComponent[i].bLoaded = bLoaded;
}

void __fastcall GfxUpdateNearSets(DWORD dwArg)
{
	if (!sgdwLevelSetsLoading && GetTickCount() < sgdwNearSetsTick + 600)
		return;
	GfxLoadNearSetsAhead(dwArg);
	sgdwNearSetsTick = GetTickCount();
}

static DWORD __fastcall GfxUnitLoadSetAhead(UNIT *ptUnit, DWORD dwMode, DWORD dwLoadCels)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	DWORD dwBaseDirections;
	DWORD dwIndex;
	DWORD dwDirection;
	DWORD dwResult = 1;
	DWORD dwDirectionIndex;
	DWORD dwKey;
	GFXCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;
	DWORD nNumDirections;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int eComponent;
	int i;

	dwKey = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, GFXUTILUnitGetDrawInventory(ptUnit), (DWORD)&dwIndex, dwMode, 1);
	ptUnitCofNode = GfxUnitFindCofNode(ptUnit, dwKey, dwMode);
	if (!ptUnitCofNode)
	{
		ptUnitCofNode = GfxUnitLoadCofNode(ptUnit, dwKey, dwMode);
#line 1539
		D2ASSERT(ptUnitCofNode);
	}
	lpbCofData = GfxUnitFindCofData(ptUnit, dwMode);
#line 1541
	D2ASSERT(lpbCofData);
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
#line 1543
	D2ASSERT(ptCofHeader);
	nNumDirections = ptCofHeader->bNumDirections;
	dwDirectionIndex = 0;
	dwDirection = UnitGetPathFlagByte(ptUnit);
	GFXUTILUnitUpdateDirection(ptUnit, dwMode, &dwDirection, &dwDirectionIndex, &dwBaseDirections, nNumDirections, 0);
	lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, dwDirectionIndex, 0);
#line 1552
	D2ASSERT(lpbCompByte);
	for (i = 0; i < (int)ptCofHeader->bNumLayers; i++)
	{
		eComponent = lpbCompByte[i];
#line 1559
		D2ASSERT(eComponent < NUM_COMPONENTS);
		memset(&tCelContext, 0, sizeof(tCelContext));
		if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, UnitGetPathFlagByte(ptUnit), 0, &dwOut, (BYTE)eComponent, dwMode))
			continue;
		if (D2CMPSpriteCacheGetContextCel(&tCelContext, dwLoadCels, dwLoadCels))
			continue;
		tCelContext.hCelFile = NULL;
		if (!D2CMPSpriteCacheLoadContext(&tCelContext))
			return 0xFFFFFFFF;
		if (!(tCelContext.dwFlags & 4))
			dwResult = 0;
	}
	return dwResult;
}

PARTICLE * __fastcall GfxUnitGetParticle(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);

	if (ptGfxInfo)
		return ptGfxInfo->ptParticle;
	return NULL;
}

void __fastcall GfxUnitSetParticle(UNIT *ptUnit, PARTICLE *ptParticle)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);

	if (ptGfxInfo)
		ptGfxInfo->ptParticle = ptParticle;
}

static __inline void GfxOverlaySetShown(GFXOVERLAY *ptOverlay, GFXOVERLAY *ptCurr, int nState)
{
	for (; ptCurr; ptCurr = ptCurr->ptNext)
	{
		if (ptCurr->eType == 8 && ptCurr != ptOverlay)
		{
			if (ptCurr->nState == nState)
			{
				ptOverlay->dwShown = ptCurr->dwShown;
				ptOverlay->field_08 = ptCurr->field_08;
				return;
			}
			if (ptCurr->dwShown)
			{
				ptOverlay->dwShown = 0;
				return;
			}
		}
	}
	ptOverlay->dwShown = 1;
	ptOverlay->field_08 = 0;
}

void __fastcall GfxUnitAddOverlay(UNIT *ptUnit, DWORD dwOverlay, DWORD dwType, DWORD dwFrameRange, DWORD dwArg5, DWORD dwArg6, DWORD dwArg7, DWORD dwRateRange)
{
	int eClass = (int)dwOverlay;
	OVERLAYTXT *ptStats;
	UNIT *ptPlayer;
	GFXOVERLAY *ptOverlay;
	GFXOVERLAY *ptCurr;
	GFXINFO *ptGfxInfo;
	DWORD *pdw;
	DWORD dwLength;
	DWORD dwBound;
	LIGHT *ptLight;
	int i;
#line 2767
	D2ASSERT(eClass < NUM_OVERLAY_CLASSES);
	ptStats = (OVERLAYTXT *)OverlayTblsGetOverlay(dwOverlay);
#line 2769
	D2ASSERT(ptStats);
	ptPlayer = UnitGetPlayer();
	if (eClass < 140 || (eClass > 142 && eClass != 158))
		GfxUnitRemoveOverlayClass(ptUnit, ptStats->PreDraw, dwOverlay);
#line 2796
	ptOverlay = (GFXOVERLAY *)D2ALLOC2(sizeof(GFXOVERLAY));
#line 2797
	D2ASSERT(ptOverlay);
	pdw = (DWORD *)ptOverlay;
	for (i = 0; i < 42; i++)
		pdw[i] = 0;
	ptOverlay->eClass = eClass;
	ptOverlay->eType = dwType;
	dwLength = GFXUTILGetOverlayAnimLength(ptUnit, ptOverlay);
	ptOverlay->nAnimLength = (int)dwLength;
	switch (dwType)
	{
	case 2:
		ptOverlay->field_08 = 1;
		break;
	case 6:
		ptOverlay->nAnimPos = dwLength ?
			(int)SeedRand(&ptPlayer->tSeed, dwLength)
			: 0;
		break;
	default:
		ptOverlay->field_08 = (int)dwArg5;
		ptOverlay->nSecondClass = (int)dwArg6;
		ptOverlay->nNextState = (int)dwArg7;
		break;
	}
	ptOverlay->dwXoffset = ptStats->Xoffset;
	ptOverlay->dwYoffset = ptStats->Yoffset;
	switch ((int)UnitGetOverlayHeightClass(ptUnit))
	{
	case -1:
		ptOverlay->dwYoffset += 75;
		break;
	case 0:
		ptOverlay->dwYoffset += ptStats->Height1;
		break;
	case 1:
		ptOverlay->dwYoffset += ptStats->Height2;
		break;
	case 2:
		ptOverlay->dwYoffset += ptStats->Height3;
		break;
	case 3:
		ptOverlay->dwYoffset += ptStats->Height4;
		break;
	default:
		break;
	}
	if (ptStats->Radius)
	{
		ptLight = DLightMapCreateLight(ptUnit, 1, ptStats->InitRadius, 255, ptStats->Red, ptStats->Green, ptStats->Blue);
		ptOverlay->ptLight = ptLight;
		if (ptStats->Radius != ptStats->InitRadius)
			DLightMapSetRadius(ptLight, ptStats->Radius);
	}
	ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
#line 2846
	D2ASSERT(ptGfxInfo);
	ptOverlay->dwPreDraw = ptStats->PreDraw;
	ptOverlay->ptNext = ptGfxInfo->ptOverlay;
	ptGfxInfo->ptOverlay = ptOverlay;
	if (ptOverlay->eType == 8)
	{
		ptOverlay->nState = (int)dwArg5;
		GfxOverlaySetShown(ptOverlay, ptGfxInfo->ptOverlay, (int)dwArg5);
	}
	if (dwFrameRange)
	{
		dwBound = dwFrameRange << 8;
		ptOverlay->nAnimPos = dwBound ?
			(int)SeedRand(&ptPlayer->tSeed, dwBound)
			: 0;
	}
	ptOverlay->nAnimRate = ptStats->AnimRate << 4;
	if (dwRateRange)
	{
		dwBound = dwRateRange << 4;
		ptOverlay->nAnimRate += dwBound ?
			(int)SeedRand(&ptPlayer->tSeed, dwBound)
			: 0;
	}
	ptOverlay->dwLoopWaitTime = ptStats->LoopWaitTime;
}

void __fastcall GfxUnitRemoveOverlayClass(UNIT *ptUnit, DWORD dwUnused2, DWORD dwOverlay)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	OVERLAYTXT *ptStats;
	int eClass = (int)dwOverlay;
	GFXOVERLAY *ptOverlayCurr;
	GFXOVERLAY *hNext;

	(void)dwUnused2;
#line 2881
	D2ASSERT(ptGfxInfo);
	ptStats = (OVERLAYTXT *)OverlayTblsGetOverlay(dwOverlay);
#line 2886
	D2ASSERT(ptStats);
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr; ptOverlayCurr = hNext)
	{
		hNext = ptOverlayCurr->ptNext;
		if (ptOverlayCurr->eClass == eClass || ((ptOverlayCurr->eType == 4 || ptOverlayCurr->eType == 9) && (ptOverlayCurr->field_08 == eClass || ptOverlayCurr->nSecondClass == eClass)))
		{
			GfxUnitRemoveOverlay(ptUnit, ptOverlayCurr);
			return;
		}
	}
}

void __fastcall GfxUnitRemoveAllOverlays(UNIT *ptUnit)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
	GFXOVERLAY *ptOverlayCurr;
	GFXOVERLAY *ptNext;

#line 2924
	D2ASSERT(ptGfxInfo);
	for (ptOverlayCurr = ptGfxInfo->ptOverlay; ptOverlayCurr; ptOverlayCurr = ptNext)
	{
		ptNext = ptOverlayCurr->ptNext;
		GfxUnitRemoveOverlay(ptUnit, ptOverlayCurr);
	}
}

void __fastcall GfxInfoSetFirstShift(DWORD dwGfx, DWORD dwFirstShift)
{
	GFXINFO *ptInfo = (GFXINFO *)dwGfx;

#line 2945
	D2ASSERT(ptInfo);
	ptInfo->dwFirstShift = dwFirstShift;
}

DWORD __fastcall GfxInfoGetFirstShift(DWORD dwGfx)
{
	GFXINFO *ptInfo = (GFXINFO *)dwGfx;

#line 2958
	D2ASSERT(ptInfo);
	return ptInfo->dwFirstShift;
}

void __fastcall GfxInfoSetShift(DWORD dwGfx, DWORD dwShift)
{
	GFXINFO *ptInfo = (GFXINFO *)dwGfx;

#line 2970
	D2ASSERT(ptInfo);
	ptInfo->dwShift = dwShift;
}

DWORD __fastcall GfxInfoGetShift(DWORD dwGfx)
{
	GFXINFO *ptInfo = (GFXINFO *)dwGfx;

#line 2983
	D2ASSERT(ptInfo);
	return ptInfo->dwShift;
}

void __fastcall GfxUnitLoadSet(UNIT *ptUnit, DWORD dwArg2)
{
	DWORD eType = GfxUtil100d25b0(ptUnit);
	DWORD dwClass = GFXUTILUnitGetClass(ptUnit);
	DWORD dwMode = GFXUTILUnitGetMode(ptUnit);

	SkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	switch (eType)
	{
	case UNIT_PLAYER:
		GfxPlayerSet(ptUnit, dwMode);
		return;
	case UNIT_MONSTER:
		GfxMonsterLoadModeSet(ptUnit, dwMode, dwArg2, 0);
		return;
	default:
#line 3011
		D2ASSERT(0);
	case UNIT_OBJECT:
		GfxObjectLoadSet(ptUnit, dwMode);
		return;
	}
}

static inline void GfxPlayerSetsNone(UNIT *hUnit)
{
	DWORD i;

#line 1436
	D2ASSERT(GFXUTILUnitGetType(hUnit) == UNIT_PLAYER);
	for (i = 0; i < 20; i++)
		GFXUTILUnitSetModeLoaded(hUnit, (int)i, 0);
}

static inline void GfxMonsterSetsNone(UNIT *hUnit)
{
	int i;

#line 1452
	D2ASSERT(GFXUTILUnitGetType(hUnit) == UNIT_MONSTER);
	for (i = 0; i < 16; i++)
		GFXUTILUnitSetModeLoaded(hUnit, i, 0);
}

static inline void GfxObjectSetsNone(UNIT *hUnit)
{
	int i;

#line 1494
	D2ASSERT(GFXUTILUnitGetType(hUnit) == UNIT_OBJECT);
	for (i = 0; i < 8; i++)
		GFXUTILUnitSetModeLoaded(hUnit, i, 0);
}

void __fastcall GfxUnitSetTypeModesNotLoaded(UNIT *ptUnit, int nArg2)
{
	if (nArg2 >= 16)
		return;
	switch (GfxUtil100d25b0(ptUnit))
	{
	case UNIT_PLAYER:
		GfxPlayerSetsNone(ptUnit);
		return;
	case UNIT_MONSTER:
		GfxMonsterSetsNone(ptUnit);
		return;
	default:
#line 3035
		D2ASSERT(0);
	case UNIT_OBJECT:
		GfxObjectSetsNone(ptUnit);
		return;
	}
}

void __fastcall GfxUnitLoadCelOffsets(UNIT *ptUnit, DWORD dwComponent, int *pnX, int *pnY)
{
	D2CELCONTEXT tCelContext;
	PATH *hPath = ptUnit->ptPath;
	DWORD dwMode = GFXUTILUnitGetMode(ptUnit);
	DWORD dwIndex;
	DWORD dwOut;
	DWORD dwWClassToken;
	GFXCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;

	dwWClassToken = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, GFXUTILUnitGetDrawInventory(ptUnit), (DWORD)&dwIndex, dwMode, 0);
	ptUnitCofNode = GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	if (!ptUnitCofNode)
	{
		ptUnitCofNode = GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
#line 3056
		D2ASSERT(ptUnitCofNode);
	}
	lpbCofData = GfxUnitFindCofData(ptUnit, dwMode);
#line 3058
	D2ASSERT(lpbCofData);
	memset(&tCelContext, 0, sizeof(tCelContext));
	if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, PathGetFacing(hPath), ptUnit->nAnimPos >> 8, &dwOut, (BYTE)dwComponent, 0xFFFFFFFF))
		return;
	if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
		return;
#line 3079
	D2ASSERT(tCelContext.hCel);
	*pnX = D2CMPCelGetOffsetX(tCelContext.hCel);
	*pnY = D2CMPCelGetOffsetY(tCelContext.hCel);
}

BOOL __fastcall GfxUnitTestPointOnPicture(UNIT *ptUnit, int nUnitX, int nUnitY, int nX, int nY)
{
	DWORD dwIndex;
	DWORD dwWClassToken;
	GFXCOFHEADER *ptCofHeader;

	dwWClassToken = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, GFXUTILUnitGetDrawInventory(ptUnit), (DWORD)&dwIndex, 0xFFFFFFFF, 1);
	if (!GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF))
		GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	ptCofHeader = GFXUTILCofGetHeader(GfxUnitFindCofData(ptUnit, GFXUTILUnitGetMode(ptUnit)));
#line 3113
	D2ASSERT(ptCofHeader);
	if (nX >= ptCofHeader->nLeft + nUnitX - 16 && nX < ptCofHeader->nRight + nUnitX + 16 && nY >= ptCofHeader->nTop + nUnitY - 16 && nY < ptCofHeader->nBottom + nUnitY + 16)
		return TRUE;
	return FALSE;
}

BOOL __fastcall GfxUnitTestOnScreen(UNIT *ptUnit, int nX, int nY, DWORD dwUnused4)
{
	DWORD dwIndex;
	DWORD dwWClassToken;
	GFXCOFHEADER *ptCofHeader;

	(void)dwUnused4;
	dwWClassToken = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, GFXUTILUnitGetDrawInventory(ptUnit), (DWORD)&dwIndex, 0xFFFFFFFF, 1);
	if (!GfxUnitFindCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF))
		GfxUnitLoadCofNode(ptUnit, dwWClassToken, 0xFFFFFFFF);
	ptCofHeader = GFXUTILCofGetHeader(GfxUnitFindCofData(ptUnit, GFXUTILUnitGetMode(ptUnit)));
#line 3155
	D2ASSERT(ptCofHeader);
	if (ptCofHeader->nLeft + nX >= 639)
		return FALSE;
	if (ptCofHeader->nRight + nX < 0)
		return FALSE;
	if (ptCofHeader->nBottom + nY < 0)
		return FALSE;
	return ptCofHeader->nTop + nY < 479;
}

void __fastcall GfxLoadActCofTable(BYTE bAct)
{
	char szPath[MAX_PATH];

	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL", sgapszCofFileNames[bAct]);
	GfxLoadCofTable(&sgtActCofHash, szPath);
}

void __fastcall GfxLoadPlayerCofTable(void)
{
	char szPath[MAX_PATH];

	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL", sgapszCofFileNames[4]);
	GfxLoadCofTable(&sgtPlayerCofHash, szPath);
}

static inline void GfxCofHashFreeSets(GFXCOFHASH *ptHash)
{
	GFXCOFDATA *ptCofData;
	GFXCOFDATA *ptNext;
	DWORD i;

	for (i = 0; i < 512; i++)
	{
		for (ptCofData = ptHash->aptCofData[i]; ptCofData; ptCofData = ptNext)
		{
			ptNext = ptCofData->ptNext;
			if ((BYTE)ptCofData->dwFlags & 1)
			{
				sgdwCofMemory -= ptCofData->dwSize + 28;
#line 3261
				D2FREE2(ptCofData->lpbData);
#line 3262
				D2FREE2(ptCofData);
			}
		}
	}
}

DWORD __fastcall GfxFreePlayerCofTable(void)
{

	GfxCofHashFreeSets(&sgtPlayerCofHash);
	sgdwCofMemory -= sgtPlayerCofHash.dwFileSize;
	if (sgtPlayerCofHash.lpbFileData)
	{
#line 3281
		D2FREE2(sgtPlayerCofHash.lpbFileData);
		sgtPlayerCofHash.lpbFileData = NULL;
	}
	memset(&sgtPlayerCofHash, 0, sizeof(sgtPlayerCofHash));
	return 0;
}

DWORD __fastcall GfxFreeActCofTable(void)
{

	GfxCofHashFreeSets(&sgtActCofHash);
	sgdwCofMemory -= sgtActCofHash.dwFileSize;
	if (sgtActCofHash.lpbFileData)
	{
#line 3298
		D2FREE2(sgtActCofHash.lpbFileData);
		sgtActCofHash.lpbFileData = NULL;
	}
	memset(&sgtActCofHash, 0, sizeof(sgtActCofHash));
	return 0;
}

void __fastcall GfxLoadMonsterClassSets(int eClass, DWORD dwLoadCels)
{
	MONPOPSLOT tSlot;
	BOOL fInitialized;
	DWORD *phRegionStats;
	MONSTATS *ptMonStats;
	DWORD dwMode;
	DWORD i;

	phRegionStats = MonRegionGet(&fInitialized);
#line 3484
	D2ASSERT(phRegionStats);
#line 3485
	D2ASSERT(fInitialized);
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(eClass);
#line 3488
	D2ASSERT(ptMonStats);
	for (i = 0; i < sgdwNumMonsterSetModes; i++)
	{
		if ((&ptMonStats->ModeDH)[sgadwMonsterSetModes[i]] != 1)
			continue;
		dwMode = sgadwMonsterSetModes[i];
		memset(&tSlot, 0, sizeof tSlot);
		tSlot.nClass = eClass;
		GfxLoadMonsterClassSet(ptMonStats, dwMode, &tSlot, dwLoadCels);
	}
}

#define CODECHAR(dw, i) (((char *)&(dw))[i] == ' ' ? 0 : ((char *)&(dw))[i])

static __inline void GfxLoadSlotCels(int eComponent, DWORD dwMode, DWORD dwWClass, GFXCOFDATA *ptCofData, MONPOPSLOT *ptSlot, MONSTATS *ptMonStats, DWORD dwVariation, DWORD dwLoadCels)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	if (GFXUTILPopSlotGetCelContext(&tCelContext, 0, 0, eComponent, dwMode, dwWClass, ptCofData, ptSlot, ptMonStats, dwVariation))
	{
		if (dwLoadCels)
		{
			if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 1, 1))
			{
				tCelContext.hCelFile = NULL;
				D2CMPSpriteCacheLoadContext(&tCelContext);
			}
		}
		else
			D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 0);
	}
}

static __inline void GfxMonsterCofPath(char *pszPath, DWORD dwToken, DWORD dwModeCode, DWORD dwWClass)
{
	char szMode[4];
	char szWClass[4];
	char szToken[4];

	szWClass[3] = 0;
	szToken[3] = 0;
	szMode[3] = 0;
	szWClass[0] = CODECHAR(dwWClass, 0);
	szWClass[1] = CODECHAR(dwWClass, 1);
	szWClass[2] = CODECHAR(dwWClass, 2);
	szToken[0] = CODECHAR(dwToken, 0);
	szToken[1] = CODECHAR(dwToken, 1);
	szToken[2] = CODECHAR(dwToken, 2);
	szMode[0] = CODECHAR(dwModeCode, 0);
	szMode[1] = CODECHAR(dwModeCode, 1);
	szMode[2] = CODECHAR(dwModeCode, 2);
	wsprintfA(pszPath, "%s\\%s\\COF\\%s%s%s.COF", "DATA\\GLOBAL\\MONSTERS", szToken, szToken, szMode, szWClass);
}

static void __fastcall GfxLoadMonsterClassSet(MONSTATS *ptMonStats, DWORD dwMode, MONPOPSLOT *ptSlot, DWORD dwLoadCels)
{
	char szPath[MAX_PATH] = {0};
	TOKENTXT *ptToken;
	DWORD dwToken;
	DWORD dwModeCode;
	DWORD dwWClass;
	GFXCOFDATA *ptCofData;
	BYTE *lpbCofData;
	GFXCOFHEADER *ptCofHeader;
	BYTE *lpbCompByte;
	int nClass = ptSlot->nClass;
	int eComponent;
	DWORD j, k;
	int i;
#line 3313
	D2ASSERT(ptMonStats);
	ptToken = (TOKENTXT *)TokTblsGetMonsterToken(nClass, 0);
#line 3321
	D2ASSERT(ptToken);
	dwToken = ptToken->token;
	ptToken = (TOKENTXT *)TokTblsGetMonsterToken(dwMode, 1);
#line 3324
	D2ASSERT(ptToken);
	dwModeCode = ptToken->token;
	if (dwMode != 0 && dwMode != 12)
		dwWClass = ptMonStats->BaseW;
	else if (ptMonStats->CompositeDeath)
		dwWClass = ptMonStats->BaseW;
	else
		dwWClass = 543716456;
	for (k = 0; k < sgdwNumModeCodePairs; k++)
	{
		if (dwMode == sgadwModeCodePairs[2 * k + 1])
			dwModeCode = sgadwModeCodePairs[2 * k];
	}
	GfxMonsterCofPath(szPath, dwToken, dwModeCode, dwWClass);
	char szName[MAX_PATH] = {0};
	ptCofData = GfxCofFind(&sgtActCofHash, szName, szPath);
	if (!ptCofData)
	{
		ptCofData = GfxLoadCofFile(&sgtActCofHash, szPath);
		if (!ptCofData)
		{
#line 3385
			D2FATAL((const char *)DataArraysSprintf(szName, "Could not add cof file: %s", szPath));
		}
	}
	lpbCofData = ptCofData->lpbData;
#line 3390
	D2ASSERT(lpbCofData);
	ptCofHeader = GFXUTILCofGetHeader(lpbCofData);
#line 3392
	D2ASSERT(ptCofHeader);
	lpbCompByte = GFXUTILCofGetFrameComponents(lpbCofData, 0, 0);
#line 3397
	D2ASSERT(lpbCompByte);
	for (i = 0; i < (int)ptCofHeader->bNumLayers; i++)
	{
		eComponent = lpbCompByte[i];
#line 3404
		D2ASSERT(eComponent < NUM_COMPONENTS);
		if (ptSlot->bTotalVariations)
		{
			for (j = 0; j < ptSlot->bTotalVariations; j++)
				GfxLoadSlotCels(eComponent, dwMode, dwWClass, ptCofData, ptSlot, ptMonStats, j, dwLoadCels);
		}
		else
			GfxLoadSlotCels(eComponent, dwMode, dwWClass, ptCofData, ptSlot, ptMonStats, 0, dwLoadCels);
	}
}

static inline void GfxRegionSets(DWORD *phRegionStats, BYTE bAct)
{
	MONPOPSLOT tSlot;
	MONPOPRECORD *ptRegion;
	MONSTATS *ptMonStats;
	DWORD dwClasses;
	DWORD i, k;

	ptRegion = (MONPOPRECORD *)MonsterRegionArrayGetDword(phRegionStats, sgadwActRegions[bAct]);
#line 3511
	D2ASSERT(ptRegion);
	dwClasses = 0;
	for (i = 0; i < ptRegion->bNumLevelSlots; i++)
	{
		tSlot = ptRegion->tSlots[i];
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(tSlot.nClass);
#line 3517
		D2ASSERT(ptMonStats);
		for (k = 0; k < sgdwNumMonsterSetModes; k++)
		{
			if ((&ptMonStats->ModeDH)[sgadwMonsterSetModes[k]] == 1)
				GfxLoadMonsterClassSet(ptMonStats, sgadwMonsterSetModes[k], &tSlot, 0);
		}
		if (dwClasses++ & 3)
			UIDrawLoadingScreen(1);
	}
}

void __fastcall GfxLoadLevelSets(BYTE bAct)
{
	DWORD *phRegionStats;

	sgdwLevelSetsLoading = 1;
	GfxUpdateNearSets(0);
	{
		BOOL fInitialized;

		phRegionStats = MonRegionGet(&fInitialized);
#line 3554
		D2ASSERT(phRegionStats);
#line 3555
		D2ASSERT(fInitialized);
	}
	GfxRegionSets(phRegionStats, bAct);
	GfxUpdateNearSets(1);
	sgdwLevelSetsLoading = 0;
}

static inline void __fastcall GfxUnitLoadMonsterSetAhead(UNIT *ptUnit, DWORD dwMode, DWORD dwLoadCels)
{
	DWORD dwClass = GFXUTILUnitGetClass(ptUnit);
	DWORD eType = GfxUtil100d25b0(ptUnit);

	if (sgatMonsterClassSets[dwClass].adwLoaded[dwMode])
		return;
	if (!sgatMonsterClassSets[dwClass].adwRequested[dwMode])
	{
		if (GfxUnitLoadSetAhead(ptUnit, dwMode, dwLoadCels) != 1)
		{
			sgatMonsterClassSets[dwClass].adwRequested[dwMode] = 0;
			sgatMonsterClassSets[dwClass].adwLoaded[dwMode] = 0;
		}
		else
			sgatMonsterClassSets[dwClass].adwRequested[dwMode] = 1;
	}
	else if (!D2CMPSpriteCacheIsLoading(eType, dwMode, dwClass))
		sgatMonsterClassSets[dwClass].adwLoaded[dwMode] = 1;
}

static inline void __fastcall GfxUnitLoadPlayerSetAhead(UNIT *ptUnit, DWORD dwMode, DWORD dwLoadCels)
{
	DWORD dwClass = GFXUTILUnitGetClass(ptUnit);
	DWORD eType = GfxUtil100d25b0(ptUnit);

	if (sgatPlayerClassSets[dwClass].adwLoaded[dwMode])
		return;
	if (!sgatPlayerClassSets[dwClass].adwRequested[dwMode])
	{
		if (GfxUnitLoadSetAhead(ptUnit, dwMode, dwLoadCels) != 1)
		{
			sgatPlayerClassSets[dwClass].adwRequested[dwMode] = 0;
			sgatPlayerClassSets[dwClass].adwLoaded[dwMode] = 0;
		}
		else
			sgatPlayerClassSets[dwClass].adwRequested[dwMode] = 1;
	}
	else if (!D2CMPSpriteCacheIsLoading(eType, dwMode, dwClass))
		sgatPlayerClassSets[dwClass].adwLoaded[dwMode] = 1;
}

static inline void GfxUnitLoadMonsterModesAhead(UNIT *ptUnit, DWORD dwArg)
{
	MONSTATS *ptStats;
	DWORD dwClass;
	DWORD k;

	dwClass = GFXUTILUnitGetClass(ptUnit);
	ptStats = (MONSTATS *)MonsterTblsGetStats(dwClass);
#line 1643
	D2ASSERT(ptStats);
	for (k = 0; k < sgdwNumMonsterSetModes; k++)
	{
		if ((&ptStats->ModeDH)[sgadwMonsterSetModes[k]] == 1)
			GfxUnitLoadMonsterSetAhead(ptUnit, sgadwMonsterSetModes[k], dwArg);
	}
}

static inline void __fastcall GfxLoadNearSetsAhead(DWORD dwArg)
{
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	DWORD hRoom;
	UNIT *ptUnit;
	DWORD dwRooms;
	DWORD dwMode;
	DWORD dwClass;
	DWORD eType;
	DWORD i, j;

	hRoom = UnitGetPathRoom(UnitGetPlayer());
	if (!hRoom)
		return;
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	dwRooms = 0;
	for (i = 0; i < dwNumNear; i++)
	{
		if (sgdwLevelSetsLoading)
		{
			if (!dwArg || sgdwNeedPlayDisc)
			{
				if (dwRooms++ & 31)
					UIDrawLoadingScreen(1);
			}
		}
		if (!sgdwLevelSetsLoading && (DWORD)D2CMPSpriteCacheCountLoading() >= 30)
			break;
		for (ptUnit = pptNear[i]->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			dwMode = GFXUTILUnitGetMode(ptUnit);
			eType = GfxUtil100d25b0(ptUnit);
			dwClass = GFXUTILUnitGetClass(ptUnit);
			if (eType == UNIT_MONSTER)
			{
				if (dwMode != 12 || !sgatMonsterClassSets[dwClass].adwLoaded[12])
					GfxUnitLoadMonsterModesAhead(ptUnit, dwArg);
			}
			else if (eType == UNIT_PLAYER)
			{
				if (sgdwNeedPlayDisc)
					dwArg = 0;
				for (j = 0; j < sgdwNumPlayerSetModes; j++)
					GfxUnitLoadPlayerSetAhead(ptUnit, sgadwPlayerSetModes[j], dwArg);
			}
			if (!sgdwLevelSetsLoading && (DWORD)D2CMPSpriteCacheCountLoading() >= 30)
				return;
		}
	}
}

void __fastcall GfxPlayerRevive(UNIT *ptUnit)
{
	if (!UnitIsDead(ptUnit) && ptUnit->eType == UNIT_PLAYER)
		PlayerOnMode(7, ptUnit, NULL, 1);
}

DWORD __fastcall GfxGetMemory(void)
{
	return sgdwGfxMemory;
}

DWORD __fastcall GfxGetCofMemory(void)
{
	return sgdwCofMemory;
}

DWORD __fastcall GfxGetCofMemoryMax(void)
{
	return sgdwCofMemoryMax;
}

void __fastcall GfxNoOpFirst(void)
{
}

void __fastcall GfxNoOpSecond(void)
{
}

static inline int GfxClassBase(int eClass)
{
	int nRunCount;
	int nRunIndex;

#line 3654
	D2ASSERT(eClass < NUM_MONSTERCLASS);
	MonsterTblsGetRun(eClass, &nRunCount, &nRunIndex);
	return eClass - nRunIndex;
}

void __fastcall GfxLoadActPaletteShifts(BYTE bAct)
{
	DWORD *phRegionTable;
	MONPOPRECORD *ptRegionStats;
	int eClass;
	int nCount;
	BYTE bRegion;
	int i;
	BOOL fInitialized;

	PalShiftReload();
	phRegionTable = MonRegionGet(&fInitialized);
#line 3718
	D2ASSERT(phRegionTable);
	for (bRegion = sgabActFirstRegions[bAct]; bRegion < sgabActFirstRegions[bAct + 1]; bRegion++)
	{
		ptRegionStats = (MONPOPRECORD *)MonsterRegionArrayGetDword(phRegionTable, bRegion);
#line 3723
		D2ASSERT(ptRegionStats);
		for (i = 0; i < (int)ptRegionStats->bNumLevelSlots; i++)
		{
			eClass = GfxClassBase(ptRegionStats->tSlots[i].nClass);
			switch (eClass)
			{
			case 68:
			case 69:
			case 70:
			case 71:
			case 72:
				PalShiftLoadClass(180);
				PalShiftLoadClass(181);
				PalShiftLoadClass(182);
				PalShiftLoadClass(183);
				PalShiftLoadClass(184);
				break;
			case 298:
			case 299:
			case 300:
				PalShiftLoadClass(301);
				PalShiftLoadClass(302);
				PalShiftLoadClass(303);
				break;
			default:
				break;
			}
			PalShiftLoadClass(eClass);
			if (ptRegionStats->tSlots[i].dwWeight)
			{
				eClass = GfxClassBase((int)ptRegionStats->tSlots[i].dwWeight);
				PalShiftLoadClass(eClass);
				switch (eClass)
				{
				case 68:
				case 69:
				case 70:
				case 71:
				case 72:
					PalShiftLoadClass(180);
					PalShiftLoadClass(181);
					PalShiftLoadClass(182);
					PalShiftLoadClass(183);
					PalShiftLoadClass(184);
					break;
				case 298:
				case 299:
				case 300:
					PalShiftLoadClass(301);
					PalShiftLoadClass(302);
					PalShiftLoadClass(303);
					break;
				default:
					break;
				}
			}
		}
	}
	nCount = PresetMonsterRemapCountRow(bAct);
	for (i = 0; i < nCount; i++)
	{
		int nRunCount;
		int nRunIndex;

		eClass = PresetMonsterRemapGetCell(bAct, i);
		if (eClass >= NUM_MONSTERCLASS)
			continue;
		MonsterTblsGetRun(eClass, &nRunCount, &nRunIndex);
		eClass -= nRunIndex;
		PalShiftLoadClass(eClass);
		switch (eClass)
		{
		case 68:
		case 69:
		case 70:
		case 71:
		case 72:
			PalShiftLoadClass(180);
			PalShiftLoadClass(181);
			PalShiftLoadClass(182);
			PalShiftLoadClass(183);
			PalShiftLoadClass(184);
			break;
		case 298:
		case 299:
		case 300:
			PalShiftLoadClass(301);
			PalShiftLoadClass(302);
			PalShiftLoadClass(303);
			break;
		default:
			break;
		}
	}
}

GFXCLASSSETS * __fastcall GfxGetMonsterClassSets(DWORD dwClass)
{
	return &sgatMonsterClassSets[dwClass];
}

void __fastcall GfxUnitLoadAllMonsterSets(UNIT *ptUnit)
{
	DWORD dwClass = GFXUTILUnitGetClass(ptUnit);
	DWORD dwMode = GFXUTILUnitGetMode(ptUnit);
	MONSTATS *ptStats;
	DWORD dwArg;
	DWORD k;

	switch (GfxUtil100d25b0(ptUnit))
	{
		case UNIT_MONSTER:
			break;
		default:
			return;
	}
	sgatMonsterClassSets[dwClass].adwLoaded[dwMode] = 0;
	sgatMonsterClassSets[dwClass].adwRequested[dwMode] = 0;
	dwArg = 1;
	if (!UnitGetPathRoom(ptUnit) || D2GfxWindowUpdateMinimized() || UIIsLoading())
		dwArg = 0;
	ptStats = (MONSTATS *)MonsterTblsGetStats(GFXUTILUnitGetClass(ptUnit));
#line 1643
	D2ASSERT(ptStats);
	for (k = 0; k < sgdwNumMonsterSetModes; k++)
	{
		dwMode = sgadwMonsterSetModes[k];
		if ((&ptStats->ModeDH)[dwMode] == 1)
			GfxUnitLoadMonsterSetAhead(ptUnit, dwMode, dwArg);
	}
}
