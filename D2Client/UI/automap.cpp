#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\automap.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

static AUTOMAPPAIR sgatCelGroupPairs[49] =
{
	{ 0 },
	{ 1 },
	{ 2 },
	{ 3 },
	{ 6, 1 },
	{ 7, 1 },
	{ 8, 1 },
	{ 11, 2 },
	{ 12, 2 },
	{ 13, 3 },
	{ 14, 3 },
	{ 20, 4 },
	{ 38, 4 },
	{ 21, 5 },
	{ 39, 5 },
	{ 46, 6 },
	{ 47, 6 },
	{ 48, 6 },
	{ 49, 6 },
	{ 51, 7 },
	{ 52, 7 },
	{ 53, 7 },
	{ 54, 7 },
	{ 60, 8 },
	{ 70, 8 },
	{ 61, 9 },
	{ 71, 9 },
	{ 120, 10 },
	{ 169, 10 },
	{ 171, 10 },
	{ 121, 11 },
	{ 170, 11 },
	{ 172, 11 },
	{ 257, 12 },
	{ 258, 12 },
	{ 259, 12 },
	{ 266, 13 },
	{ 267, 13 },
	{ 337, 14 },
	{ 338, 14 },
	{ 472, 15 },
	{ 473, 15 },
	{ 474, 15 },
	{ 475, 15 },
	{ 520, 16 },
	{ 521, 16 },
	{ 522, 16 },
	{ 533, 17 },
	{ 534, 17 },
};
static BOOL sgfAutomapCenters = 1;
static BOOL sgfAutomapParty = 1;
static BOOL sgfAutomapPartyNames = 1;
static int sganCelGroups[2048] = {0};
static WORD *sgpwSaveCursor = 0;
static AUTOMAPBLOCK *sgptAutomapCellBlocks = 0;
static int sgnAutomapCellCount = 0;
static AUTOMAPLEVEL *sgptAutomapLevels = 0;
static AUTOMAPLEVEL *sgptAutomapLevelShown = 0;
static HCELFILE sgahAutomapMaps[3] = { 0 };

static DWORD sgadwNumMapFrames[3] = {0};
static int sgnAutomapOffsetX = 0;
static int sgnAutomapOffsetY = 0;
static int sgnAutomapCenterX = 0;
static int sgnAutomapCenterY = 0;
static int sgnAutomapDrawX = 0;
static int sgnAutomapDrawY = 0;
static BOOL sgfAutomapRevealAll = 0;
static int sgnAutomapWaitFrames = 0;
static int sgnAutomapFades = 0;
static BYTE sgabAutomapColors[11] = {0};
static int sgnAutomapTextY = 0;
static int sgnAutomapLastX = 0;
static int sgnAutomapLastY = 0;
static int sgnAutomapPlayerX = 0;
static int sgnAutomapPlayerY = 0;

static void __fastcall UIAutomapSaveLevel(void);
static void __fastcall UIAutomapWriteLevelRecord(AUTOMAPSAVE *ptSave);

#include <limits.h>

#define BALANCE_LHIGH	(-1)
#define BALANCE_MHIGH	1

static const int sganTownSkippedCels[12] =
	{ 0, 10, 15, 16, 19, 20, 25, 30, 35, 36, 39, -1 };

static const int sganUnitMarkCross[13][2] =
{
	{ 0, -1 }, { 2, -2 }, { 4, -1 }, { 2, 0 }, { 4, 1 }, { 2, 2 }, { 0, 1 }, { -2, 2 }, { -4, 1 }, { -2, 0 },
	{ -4, -1 }, { -2, -2 }, { 0, -1 },
};

#define AUTOMAP_LOCAL_BUFFER_MAX	300
enum
{
	strautomapdif = 4183,
};

void __stdcall UIAutomapOnDownKey(_PARAMS *ptMsg);
void __stdcall UIAutomapOnUpKey(_PARAMS *ptMsg);
void __stdcall UIAutomapOnLeftKey(_PARAMS *ptMsg);
void __stdcall UIAutomapOnRightKey(_PARAMS *ptMsg);
void __stdcall UIAutomapOnEndKey(_PARAMS *ptMsg);
void __fastcall UIAutomapResetOffset(DWORD dwArg);
int __fastcall UIAutomapGetFades(void);
int __fastcall UIAutomapSetFades(int nValue);
BOOL __fastcall UIAutomapGetCenters(void);
BOOL __fastcall UIAutomapSetCenters(BOOL fValue);
BOOL __fastcall UIAutomapGetParty(void);
BOOL __fastcall UIAutomapSetParty(BOOL fValue);
BOOL __fastcall UIAutomapGetPartyNames(void);
BOOL __fastcall UIAutomapSetPartyNames(BOOL fValue);
AUTOMAPCELL * __fastcall UIAutomapAllocCell(void);
void __fastcall UIAutomapUpdate(void);
static void __fastcall UIAutomapSaveLevel(void);
static void __fastcall UIAutomapWriteLevelRecord(AUTOMAPSAVE *ptSave);
static DWORD __fastcall UIAutomapOpenSlotFile(void);
static inline void __fastcall UIAutomapCalcTreeSaveSize(AUTOMAPCELL *ptCell, DWORD *pdwSize);
static inline void __fastcall UIAutomapWriteTreeCells(AUTOMAPCELL *ptCell);
static void __fastcall UIAutomapLoadLevel(void);
static int __fastcall UIAutomapAddCell(AUTOMAPCELL *ptNew, AUTOMAPCELL **ppRoot);
static inline void __fastcall UIAutomapRotateTreeLess(AUTOMAPCELL **ppRoot);
static inline void __fastcall UIAutomapRotateTreeMore(AUTOMAPCELL **ppRoot);
static void __fastcall UIAutomapAddRoom(GAMEROOM *hRoom, BOOL fAll, AUTOMAPLEVEL *ptLevel);
static void __fastcall UIAutomapAddTile(DRLGTILE *ptTile, ROOM *ptDrlgRoom, AUTOMAPCELL **ppRoot);
static void __fastcall UIAutomapAddObject(UNIT *ptUnit, int nCelNum, AUTOMAPCELL **ppRoot);
void __fastcall UIAutomapSetSkipFrames(void);
void __stdcall UIAutomapOnRoomBuilt(GAMEROOM *hRoom);
void __stdcall AutoMapAddTown(int nLevel, int nFile, int nX, int nY);
void __fastcall UIAutomapDraw(void);
static void __fastcall UIAutomapDrawTree(AUTOMAPCELL *ptCell, AUTOMAPDRAW *ptDraw);
static void __fastcall UIAutomapDrawUnit(UNIT *ptUnit);
static inline void __fastcall UIAutomapDrawCross(int nX, int nY, BYTE bColor);
static void __fastcall UIAutomapDrawRosterPlayer(ROSTERINFO *ptRoster);
static void __fastcall UIAutomapDrawVersion(void);
static void __fastcall UIAutomapDrawDifficulty(void);
void __fastcall UIAutomapInit(void);
void __fastcall UIAutomapShutdown(void);
void __fastcall UIAutomapSetColors(void);

void __stdcall UIAutomapOnDownKey(_PARAMS *ptMsg)
{
	sgnAutomapOffsetY += 16;
}

void __stdcall UIAutomapOnUpKey(_PARAMS *ptMsg)
{
	sgnAutomapOffsetY -= 16;
}

void __stdcall UIAutomapOnLeftKey(_PARAMS *ptMsg)
{
	sgnAutomapOffsetX -= 16;
}

void __stdcall UIAutomapOnRightKey(_PARAMS *ptMsg)
{
	sgnAutomapOffsetX += 16;
}

void __stdcall UIAutomapOnEndKey(_PARAMS *ptMsg)
{
}

void __fastcall UIAutomapResetOffset(DWORD dwArg)
{
	if (sgfAutomapCenters || dwArg)
	{
		sgnAutomapOffsetX = 0;
		sgnAutomapOffsetY = 0;
	}
}

int __fastcall UIAutomapGetFades(void)
{
	return sgnAutomapFades;
}

int __fastcall UIAutomapSetFades(int nValue)
{
	SRegSaveValue("Diablo II", "AutoMap Fades", 0, nValue);
	sgnAutomapFades = nValue;
	return nValue;
}

BOOL __fastcall UIAutomapGetCenters(void)
{
	return sgfAutomapCenters;
}

BOOL __fastcall UIAutomapSetCenters(BOOL fValue)
{
	SRegSaveValue("Diablo II", "AutoMap Centers", 0, fValue);
	sgfAutomapCenters = fValue;
	return fValue;
}

BOOL __fastcall UIAutomapGetParty(void)
{
	return sgfAutomapParty;
}

BOOL __fastcall UIAutomapSetParty(BOOL fValue)
{
	SRegSaveValue("Diablo II", "AutoMap Party", 0, fValue);
	sgfAutomapParty = fValue;
	return fValue;
}

BOOL __fastcall UIAutomapGetPartyNames(void)
{
	return sgfAutomapPartyNames;
}

BOOL __fastcall UIAutomapSetPartyNames(BOOL fValue)
{
	SRegSaveValue("Diablo II", "AutoMap Party Names", 0, fValue);
	sgfAutomapPartyNames = fValue;
	return fValue;
}

AUTOMAPCELL * __fastcall UIAutomapAllocCell(void)
{
	int nCell;

	int nBlock;
	AUTOMAPBLOCK *ptBlock, *ptPrev;
	int i;

	ptPrev = NULL;
	ptBlock = sgptAutomapCellBlocks;
	nBlock = sgnAutomapCellCount / 512;
	nCell = sgnAutomapCellCount % 512;
	i = 0;
	sgnAutomapCellCount++;
	while (ptBlock)
	{
		if (!(i >= nBlock))
		{
			ptPrev = ptBlock;
			ptBlock = ptBlock->ptNext;
			i++;
		}
		else
			break;
	}
	if (!ptBlock)
	{
#line 689
		ptBlock = (AUTOMAPBLOCK *)D2ALLOC2(sizeof(AUTOMAPBLOCK));
		for (i = 0; i < (int)(sizeof(AUTOMAPBLOCK) / sizeof(DWORD)); i++)
			((DWORD *)ptBlock)[i] = 0;
		if (ptPrev)
			ptPrev->ptNext = ptBlock;
		else
			sgptAutomapCellBlocks = ptBlock;
	}
	AUTOMAPCELL *ptCell = &ptBlock->atCell[nCell];
	memset(ptCell, 0, sizeof(AUTOMAPCELL));
	return ptCell;
}

static inline void UIAutomapFreeCells(void)
{
	AUTOMAPBLOCK *ptBlock;
	AUTOMAPBLOCK *ptNext;

	UIAutomapSaveLevel();
	if (!sgptAutomapLevelShown)
		return;
	ptBlock = sgptAutomapCellBlocks;
	while (ptBlock)
	{
		ptNext = ptBlock;
		ptBlock = ptBlock->ptNext;
#line 1133
		D2FREE2(ptNext);
	}
	sgptAutomapCellBlocks = NULL;
	sgnAutomapCellCount = 0;
	sgptAutomapLevelShown->ptFloorCells = NULL;
	sgptAutomapLevelShown->ptWallCells = NULL;
	sgptAutomapLevelShown->ptUnitCells = NULL;
	sgptAutomapLevelShown->ptExtraCells = NULL;
}

static inline AUTOMAPLEVEL *UIAutomapLevelShow(DWORD dwLayer)
{
	AUTOMAPLEVEL *ptLevel;
	AUTOMAPLEVEL *ptNew;
	int i;

	for (ptLevel = sgptAutomapLevels; ptLevel; ptLevel = ptLevel->ptNext)
	{
		if (ptLevel->dwLayer == dwLayer)
			break;
	}
	if (!ptLevel)
	{
#line 1340
		ptNew = (AUTOMAPLEVEL *)D2ALLOC2(sizeof(AUTOMAPLEVEL));
		for (i = 0; i < (int)(sizeof(AUTOMAPLEVEL) / sizeof(DWORD)); i++)
			((DWORD *)ptNew)[i] = 0;
		ptNew->dwLayer = dwLayer;
		ptNew->ptNext = sgptAutomapLevels;
		sgptAutomapLevels = ptNew;
		ptLevel = ptNew;
	}
	if (ptLevel != sgptAutomapLevelShown)
	{
		UIAutomapFreeCells();
		sgptAutomapLevelShown = ptLevel;
		UIAutomapLoadLevel();
	}
	return ptLevel;
}

void __fastcall UIAutomapUpdate(void)
{
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	UNIT *hUnit;
	GAMEROOM *hRoom;
	AUTOMAPLEVEL *ptLevel;
	DWORD dwLayer;
	int nDX;
	int nDY;
	int nDist;
	DWORD i;

	if (sgnAutomapWaitFrames)
	{
		sgnAutomapWaitFrames--;
		return;
	}
	hUnit = UnitGetPlayer();
#line 1503
	D2ASSERT(hUnit);
	sgnAutomapPlayerX = (int)UnitGetScreenX(hUnit);
	sgnAutomapPlayerY = (int)UnitGetScreenY(hUnit);
	nDX = sgnAutomapLastX - sgnAutomapPlayerX;
	if (nDX < 0)
		nDX = -nDX;
	nDY = sgnAutomapLastY - sgnAutomapPlayerY;
	if (nDY < 0)
		nDY = -nDY;
	if (nDX > nDY)
		nDist = (nDY + nDX * 2) / 2;
	else
		nDist = (nDX + nDY * 2) / 2;
	if (nDist < 80)
		return;
	sgnAutomapLastX = sgnAutomapPlayerX;
	sgnAutomapLastY = sgnAutomapPlayerY;
	hRoom = (GAMEROOM *)UnitGetControlRoom();
	if (!hRoom)
		return;
	pptNear = NULL;
	dwNumNear = 0;
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	dwLayer = (DWORD)((LEVELSREC *)LvlTblsGetLevelDef(D2CommonDungeonRoomGetLevelId(hRoom)))->Layer;
	ptLevel = UIAutomapLevelShow(dwLayer);
	for (i = 0; i < dwNumNear; i++)
	{
		if (dwLayer == (DWORD)((LEVELSREC *)LvlTblsGetLevelDef(D2CommonDungeonRoomGetLevelId(pptNear[i])))->Layer)
			UIAutomapAddRoom(pptNear[i], FALSE, ptLevel);
	}
}

static void __fastcall UIAutomapSaveLevel(void)
{
	if (!sgptAutomapLevelShown)
		return;
	{ AUTOMAPSAVE tSave = { 0 };
	tSave.dwLayer = sgptAutomapLevelShown->dwLayer;
	tSave.dwMapStyle = sgptAutomapLevelShown->dwMapStyle;
	tSave.dwObjectSeed = sgptGameSeeds->dwObjectSeed;
	UIAutomapCalcTreeSaveSize(sgptAutomapLevelShown->ptFloorCells, &tSave.dwFloorSize);
	UIAutomapCalcTreeSaveSize(sgptAutomapLevelShown->ptWallCells, &tSave.dwWallsSize);
	UIAutomapCalcTreeSaveSize(sgptAutomapLevelShown->ptUnitCells, &tSave.dwUnitsSize);
	UIAutomapCalcTreeSaveSize(sgptAutomapLevelShown->ptExtraCells, &tSave.dwExtraSize);
	if (!tSave.dwFloorSize && !tSave.dwWallsSize && !tSave.dwUnitsSize && !tSave.dwExtraSize)
		return;
	if (tSave.dwFloorSize)
	{
#line 1081
		sgpwSaveCursor = (WORD *)D2ALLOC2(tSave.dwFloorSize);
		tSave.apwCells[0] = sgpwSaveCursor;
		UIAutomapWriteTreeCells(sgptAutomapLevelShown->ptFloorCells);
	}
	if (tSave.dwWallsSize)
	{
#line 1088
		sgpwSaveCursor = (WORD *)D2ALLOC2(tSave.dwWallsSize);
		tSave.apwCells[1] = sgpwSaveCursor;
		UIAutomapWriteTreeCells(sgptAutomapLevelShown->ptWallCells);
	}
	if (tSave.dwUnitsSize)
	{
#line 1095
		sgpwSaveCursor = (WORD *)D2ALLOC2(tSave.dwUnitsSize);
		tSave.apwCells[2] = sgpwSaveCursor;
		UIAutomapWriteTreeCells(sgptAutomapLevelShown->ptUnitCells);
	}
	if (tSave.dwExtraSize)
	{
#line 1102
		sgpwSaveCursor = (WORD *)D2ALLOC2(tSave.dwExtraSize);
		tSave.apwCells[3] = sgpwSaveCursor;
		UIAutomapWriteTreeCells(sgptAutomapLevelShown->ptExtraCells);
	}
	UIAutomapWriteLevelRecord(&tSave);
	if (tSave.apwCells[0])
	{
#line 1112
		D2FREE2(tSave.apwCells[0]);
	}
	if (tSave.apwCells[1])
	{
#line 1113
		D2FREE2(tSave.apwCells[1]);
	}
	if (tSave.apwCells[2])
	{
#line 1114
		D2FREE2(tSave.apwCells[2]);
	}
	if (tSave.apwCells[3])
	{
#line 1115
		D2FREE2(tSave.apwCells[3]);
	}
	}
}

static void __fastcall UIAutomapWriteLevelRecord(AUTOMAPSAVE *ptSave)
{
	DWORD dwDone;
	DWORD dwPos;
	DWORD dwEnd;
	DWORD dwLast;
	DWORD hFile;
	int i;

	hFile = UIAutomapOpenSlotFile();
	if (hFile == (DWORD)-1)
		return;
	DWORD adwIndex[100] = { 0 };
	dwDone = 0;
	SafesockReadFile(hFile, adwIndex, sizeof(adwIndex), &dwDone, 0);
	if (dwDone != sizeof(adwIndex))
	{
		for (i = 0; i < 100; i++)
			adwIndex[i] = 0;
		SafesockSetFilePointer(hFile, 0, 0, 0);
		SafesockWriteFile(hFile, adwIndex, sizeof(adwIndex), &dwDone, 0);
	}
	dwPos = adwIndex[ptSave->dwLayer];
	dwEnd = GetFileSize((HANDLE)hFile, NULL);
	if (dwPos)
	{
		do
		{
			SafesockSetFilePointer(hFile, dwPos, 0, 0);
			dwLast = dwPos;
			SafesockReadFile(hFile, &dwPos, sizeof(dwPos), &dwDone, 0);
		}
		while (dwPos);
		SafesockSetFilePointer(hFile, dwLast, 0, 0);
		SafesockWriteFile(hFile, &dwEnd, sizeof(dwEnd), &dwDone, 0);
	}
	else
		adwIndex[ptSave->dwLayer] = dwEnd;
	SafesockSetFilePointer(hFile, 0, 0, 0);
	SafesockWriteFile(hFile, adwIndex, sizeof(adwIndex), &dwDone, 0);
	SafesockSetFilePointer(hFile, dwEnd, 0, 0);
	dwEnd = 0;
	SafesockWriteFile(hFile, &dwEnd, sizeof(dwEnd), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwLayer, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwMapStyle, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwObjectSeed, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwFloorSize, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwWallsSize, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwUnitsSize, sizeof(DWORD), &dwDone, 0);
	SafesockWriteFile(hFile, &ptSave->dwExtraSize, sizeof(DWORD), &dwDone, 0);
	if (ptSave->dwFloorSize)
		SafesockWriteFile(hFile, ptSave->apwCells[0], ptSave->dwFloorSize, &dwDone, 0);
	if (ptSave->dwWallsSize)
		SafesockWriteFile(hFile, ptSave->apwCells[1], ptSave->dwWallsSize, &dwDone, 0);
	if (ptSave->dwUnitsSize)
		SafesockWriteFile(hFile, ptSave->apwCells[2], ptSave->dwUnitsSize, &dwDone, 0);
	if (ptSave->dwExtraSize)
		SafesockWriteFile(hFile, ptSave->apwCells[3], ptSave->dwExtraSize, &dwDone, 0);
	SafesockCloseHandle(hFile);
}

static DWORD __fastcall UIAutomapOpenSlotFile(void)
{
	DWORD dwDone;
	char szDirectory[MAX_PATH] = "";
	char szPath[MAX_PATH] = "";
	char szRealmDirectory[MAX_PATH] = "";
	DWORD hFile;
	int nSlot;
	BOOL fNew;
	BOOL fWrite;

	SafesockGetSavePath(szDirectory, MAX_PATH);
	hFile = (DWORD)-1;
	if (gszRealm[0])
	{
		SStrPrintf(szRealmDirectory, MAX_PATH, "%s%s\\", szDirectory, gszRealm);
		SafesockCreateDirectories(szRealmDirectory);
		SStrPrintf(szPath, MAX_PATH, "%s%s.map", szRealmDirectory, gszPlrName);
		hFile = (DWORD)SafesockCreateFile(szPath, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
		if (hFile != (DWORD)-1)
			SStrCopy(szDirectory, szRealmDirectory, MAX_PATH);
	}
	if (hFile == (DWORD)-1)
	{
		sprintf(szPath, "%s%s.map", szDirectory, gszPlrName);
		hFile = (DWORD)SafesockCreateFile(szPath, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
		if (hFile == (DWORD)-1)
			return (DWORD)-1;
	}
	AUTOMAPHEAD tHead = { 0 };
	dwDone = 0;
	SafesockReadFile(hFile, &tHead, sizeof(tHead), &dwDone, 0);
	fNew = TRUE;
	if (dwDone == sizeof(tHead))
		fNew = tHead.dwVersion != 11;
	fWrite = FALSE;
	if (fNew)
	{
		tHead.dwVersion = 11;
		tHead.nNextSlot = 1;
		tHead.adwSlotSeeds[0] = sgptGameSeeds->dwSeed;
		for (nSlot = 0; nSlot < 4; nSlot++)
		{
			sprintf(szPath, "%s%s.ma%d", szDirectory, gszPlrName, nSlot);
			SafesockDeleteFile(szPath);
		}
		nSlot = 0;
		fWrite = TRUE;
	}
	else
	{
		for (nSlot = 0; nSlot < 4; nSlot++)
		{
			if (tHead.adwSlotSeeds[nSlot] == sgptGameSeeds->dwSeed)
				break;
		}
		if (nSlot == 4)
		{
			nSlot = tHead.nNextSlot;
			tHead.nNextSlot = (nSlot + 1) % 4;
			tHead.adwSlotSeeds[nSlot] = sgptGameSeeds->dwSeed;
			sprintf(szPath, "%s%s.ma%d", szDirectory, gszPlrName, nSlot);
			SafesockDeleteFile(szPath);
			fWrite = TRUE;
		}
	}
	if (fWrite)
	{
		SafesockSetFilePointer(hFile, 0, 0, 0);
		SafesockWriteFile(hFile, &tHead, sizeof(tHead), &dwDone, 0);
	}
	SafesockCloseHandle(hFile);
	sprintf(szPath, "%s%s.ma%d", szDirectory, gszPlrName, nSlot);
	return (DWORD)SafesockCreateFile(szPath, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
}

static inline void __fastcall UIAutomapCalcTreeSaveSize(AUTOMAPCELL *ptCell, DWORD *pdwSize)
{
	if (!ptCell)
		return;
	UIAutomapCalcTreeSaveSize(ptCell->ptLess, pdwSize);
	if (!ptCell->dwFromFile)
		*pdwSize += 6;
	UIAutomapCalcTreeSaveSize(ptCell->ptMore, pdwSize);
}

static inline void __fastcall UIAutomapWriteTreeCells(AUTOMAPCELL *ptCell)
{
	if (!ptCell)
		return;
	UIAutomapWriteTreeCells(ptCell->ptLess);
	if (!ptCell->dwFromFile)
	{
		*sgpwSaveCursor = (WORD)ptCell->sCelNum;
		sgpwSaveCursor++;
		*sgpwSaveCursor = (WORD)ptCell->sPixelX;
		sgpwSaveCursor++;
		*sgpwSaveCursor = (WORD)ptCell->sPixelY;
		sgpwSaveCursor++;
	}
	UIAutomapWriteTreeCells(ptCell->ptMore);
}

extern void UIAutomapLoadCell(short sCelNum, short sPixelX, short sPixelY, AUTOMAPCELL **ppRoot);   __inline void UIAutomapLoadCell(short sCelNum, short sPixelX, short sPixelY, AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptCell;

	ptCell = UIAutomapAllocCell();
	ptCell->sCelNum = sCelNum;
	ptCell->sPixelX = sPixelX;
	ptCell->dwFromFile = 1;
	ptCell->sPixelY = sPixelY;
	UIAutomapAddCell(ptCell, ppRoot);
}

static inline void UIAutomapCutChain(DWORD hFile, DWORD dwPos, DWORD *adwIndex)
{
	DWORD dwWritten;

	dwWritten = 0;
	if (dwPos)
	{
		SafesockSetFilePointer(hFile, dwPos, 0, 0);
		dwPos = 0;
		SafesockWriteFile(hFile, &dwPos, sizeof(DWORD), &dwWritten, 0);
	}
	else
	{
		adwIndex[sgptAutomapLevelShown->dwLayer] = 0;
		SafesockSetFilePointer(hFile, 0, 0, 0);
		SafesockWriteFile(hFile, adwIndex, 100 * sizeof(DWORD), &dwWritten, 0);
	}
}

static void __fastcall UIAutomapLoadLevel(void)
{
	DWORD dwBytes;
	DWORD dwNext;
	DWORD dwPos;
	DWORD hFile;
	short *pwBuf;
	DWORD dwWords;
	DWORD i;

	if (!sgptAutomapLevelShown)
		return;
	hFile = UIAutomapOpenSlotFile();
	if (hFile == (DWORD)-1)
		return;
	DWORD adwIndex[100] = { 0 };

	dwBytes = 0;
	SafesockReadFile(hFile, adwIndex, sizeof(adwIndex), &dwBytes, 0);
	if (dwBytes == sizeof(adwIndex))
	{
		dwPos = 0;
		dwNext = adwIndex[sgptAutomapLevelShown->dwLayer];
		while (dwNext)
		{
			AUTOMAPSAVE tAutoData = { 0 };

			SafesockSetFilePointer(hFile, dwNext, 0, 0);
			SafesockReadFile(hFile, &dwNext, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwLayer, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwMapStyle, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwObjectSeed, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwFloorSize, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwWallsSize, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwUnitsSize, sizeof(DWORD), &dwBytes, 0);
			SafesockReadFile(hFile, &tAutoData.dwExtraSize, sizeof(DWORD), &dwBytes, 0);
			if (tAutoData.dwLayer != sgptAutomapLevelShown->dwLayer)
			{
				UIAutomapCutChain(hFile, dwPos, adwIndex);
				break;
			}
			if (tAutoData.dwFloorSize)
			{
#line 1220
				pwBuf = (short *)D2ALLOC2(tAutoData.dwFloorSize);
				dwWords = tAutoData.dwFloorSize >> 1;
				SafesockReadFile(hFile, pwBuf, tAutoData.dwFloorSize, &dwBytes, 0);
#line 1225
				D2ASSERT(dwBytes == tAutoData.dwFloorSize);
				for (i = 0; i < dwWords; i += 3)
				{
					if (pwBuf[i] >= (int)sgadwNumMapFrames[0])
					{
						UIAutomapCutChain(hFile, dwPos, adwIndex);
						break;
					}
					UIAutomapLoadCell(pwBuf[i], pwBuf[i + 1], pwBuf[i + 2], &sgptAutomapLevelShown->ptFloorCells);
				}
#line 1237
				D2FREE2(pwBuf);
			}
			if (tAutoData.dwWallsSize)
			{
#line 1241
				pwBuf = (short *)D2ALLOC2(tAutoData.dwWallsSize);
				dwWords = tAutoData.dwWallsSize >> 1;
				SafesockReadFile(hFile, pwBuf, tAutoData.dwWallsSize, &dwBytes, 0);
#line 1246
				D2ASSERT(dwBytes == tAutoData.dwWallsSize);
				for (i = 0; i < dwWords; i += 3)
				{
					if (pwBuf[i] >= (int)sgadwNumMapFrames[0])
					{
						UIAutomapCutChain(hFile, dwPos, adwIndex);
						break;
					}
					UIAutomapLoadCell(pwBuf[i], pwBuf[i + 1], pwBuf[i + 2], &sgptAutomapLevelShown->ptWallCells);
				}
#line 1258
				D2FREE2(pwBuf);
			}
			if (tAutoData.dwUnitsSize)
			{
				if (tAutoData.dwObjectSeed == sgptGameSeeds->dwObjectSeed)
				{
#line 1265
					pwBuf = (short *)D2ALLOC2(tAutoData.dwUnitsSize);
					dwWords = tAutoData.dwUnitsSize >> 1;
					SafesockReadFile(hFile, pwBuf, tAutoData.dwUnitsSize, &dwBytes, 0);
#line 1270
					D2ASSERT(dwBytes == tAutoData.dwUnitsSize);
					for (i = 0; i < dwWords; i += 3)
					{
						if (pwBuf[i] >= (int)sgadwNumMapFrames[0])
						{
							UIAutomapCutChain(hFile, dwPos, adwIndex);
							break;
						}
						UIAutomapLoadCell(pwBuf[i], pwBuf[i + 1], pwBuf[i + 2], &sgptAutomapLevelShown->ptUnitCells);
					}
#line 1282
					D2FREE2(pwBuf);
				}
				else
					SafesockSetFilePointer(hFile, tAutoData.dwUnitsSize, 0, 1);
			}
			if (tAutoData.dwExtraSize)
			{
#line 1292
				pwBuf = (short *)D2ALLOC2(tAutoData.dwExtraSize);
				dwWords = tAutoData.dwExtraSize >> 1;
				SafesockReadFile(hFile, pwBuf, tAutoData.dwExtraSize, &dwBytes, 0);
#line 1297
				D2ASSERT(dwBytes == tAutoData.dwExtraSize);
				for (i = 0; i < dwWords; i += 3)
				{
					if (pwBuf[i] >= (int)sgadwNumMapFrames[tAutoData.dwMapStyle])
					{
						UIAutomapCutChain(hFile, dwPos, adwIndex);
						break;
					}
					UIAutomapLoadCell(pwBuf[i], pwBuf[i + 1], pwBuf[i + 2], &sgptAutomapLevelShown->ptExtraCells);
				}
#line 1309
				D2FREE2(pwBuf);
			}
			dwPos = dwNext;
		}
	}
	SafesockCloseHandle(hFile);
}

static inline AUTOMAPCELL *UIAutomapBalanceLessHigh(AUTOMAPCELL *ptRoot)
{
	AUTOMAPCELL *ptLess;
	AUTOMAPCELL *ptPivot;

	ptLess = ptRoot->ptLess;
#line 429
	D2ASSERT(ptLess->sBalence == BALANCE_LHIGH || ptLess->sBalence == BALANCE_MHIGH);
	if (ptLess->sBalence == BALANCE_LHIGH)
	{
		ptRoot->sBalence = 0;
		ptLess->sBalence = 0;
		UIAutomapRotateTreeMore(&ptRoot);
	}
	else
	{
		ptPivot = ptLess->ptMore;
		switch (ptPivot->sBalence)
		{
		case BALANCE_LHIGH:
			ptRoot->sBalence = BALANCE_MHIGH;
			ptLess->sBalence = 0;
			break;
		case 0:
			ptRoot->sBalence = 0;
			ptLess->sBalence = 0;
			break;
		case BALANCE_MHIGH:
			ptRoot->sBalence = 0;
			ptLess->sBalence = BALANCE_LHIGH;
			break;
		}
		ptPivot->sBalence = 0;
		UIAutomapRotateTreeLess(&ptRoot->ptLess);
		UIAutomapRotateTreeMore(&ptRoot);
	}
	return ptRoot;
}

static inline AUTOMAPCELL *UIAutomapBalanceMoreHigh(AUTOMAPCELL *ptRoot)
{
	AUTOMAPCELL *ptMore;
	AUTOMAPCELL *ptPivot;

	ptMore = ptRoot->ptMore;
#line 488
	D2ASSERT(ptMore->sBalence == BALANCE_LHIGH || ptMore->sBalence == BALANCE_MHIGH);
	if (ptMore->sBalence == BALANCE_MHIGH)
	{
		ptRoot->sBalence = 0;
		ptMore->sBalence = 0;
		UIAutomapRotateTreeLess(&ptRoot);
	}
	else
	{
		ptPivot = ptMore->ptLess;
		switch (ptPivot->sBalence)
		{
		case BALANCE_LHIGH:
			ptRoot->sBalence = 0;
			ptMore->sBalence = BALANCE_MHIGH;
			break;
		case 0:
			ptRoot->sBalence = 0;
			ptMore->sBalence = 0;
			break;
		case BALANCE_MHIGH:
			ptRoot->sBalence = BALANCE_LHIGH;
			ptMore->sBalence = 0;
			break;
		}
		ptPivot->sBalence = 0;
		UIAutomapRotateTreeMore(&ptRoot->ptMore);
		UIAutomapRotateTreeLess(&ptRoot);
	}
	return ptRoot;
}

static inline void UIAutomapInitLeaf(AUTOMAPCELL *ptCell)
{
	ptCell->ptLess = NULL;
	ptCell->ptMore = NULL;
	ptCell->sBalence = 0;
}

static int __fastcall UIAutomapAddCell(AUTOMAPCELL *ptNew, AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptRoot;
	int nCmp;
	int nGroup;
	int nGrew;

	ptRoot = *ppRoot;
	if (ptRoot)
	{
		nCmp = ptNew->sPixelY - ptRoot->sPixelY;
		if (!nCmp)
			nCmp = ptNew->sPixelX - ptRoot->sPixelX;
		if (!nCmp)
		{
			nGroup = sganCelGroups[ptNew->sCelNum];
			if (nGroup != -1 && nGroup != sganCelGroups[ptRoot->sCelNum])
				nCmp = ptNew->sCelNum - ptRoot->sCelNum;
		}
		if (nCmp < 0)
		{
			nGrew = UIAutomapAddCell(ptNew, &ptRoot->ptLess);
			if (nGrew)
			{
				switch (ptRoot->sBalence)
				{
				case BALANCE_LHIGH:
					ptRoot = UIAutomapBalanceLessHigh(ptRoot);
					nGrew = 0;
					break;
				case 0:
					ptRoot->sBalence = BALANCE_LHIGH;
					break;
				case BALANCE_MHIGH:
					ptRoot->sBalence = 0;
					nGrew = 0;
					break;
				}
			}
		}
		else if (nCmp > 0)
		{
			nGrew = UIAutomapAddCell(ptNew, &ptRoot->ptMore);
			if (nGrew)
			{
				switch (ptRoot->sBalence)
				{
				case BALANCE_LHIGH:
					ptRoot->sBalence = 0;
					nGrew = 0;
					break;
				case 0:
					ptRoot->sBalence = BALANCE_MHIGH;
					break;
				case BALANCE_MHIGH:
					ptRoot = UIAutomapBalanceMoreHigh(ptRoot);
					nGrew = 0;
					break;
				}
			}
		}
		else
			nGrew = 0;
	}
	else
	{
		ptRoot = ptNew;
		UIAutomapInitLeaf(ptNew);
		nGrew = 1;
	}
	*ppRoot = ptRoot;
	return nGrew;
}

static inline void __fastcall UIAutomapRotateTreeLess(AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptRoot;
	AUTOMAPCELL *ptMore;

	ptRoot = *ppRoot;
#line 391
	D2ASSERT(ptRoot != NULL);
#line 392
	D2ASSERT(ptRoot->ptMore != NULL);
	ptMore = ptRoot->ptMore;
	ptRoot->ptMore = ptMore->ptLess;
	ptMore->ptLess = ptRoot;
	*ppRoot = ptMore;
}

static inline void __fastcall UIAutomapRotateTreeMore(AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptRoot;
	AUTOMAPCELL *ptLess;

	ptRoot = *ppRoot;
#line 408
	D2ASSERT(ptRoot != NULL);
#line 409
	D2ASSERT(ptRoot->ptLess != NULL);
	ptLess = ptRoot->ptLess;
	ptRoot->ptLess = ptLess->ptMore;
	ptLess->ptMore = ptRoot;
	*ppRoot = ptLess;
}

static void __fastcall UIAutomapAddRoom(GAMEROOM *hRoom, BOOL fAll, AUTOMAPLEVEL *ptLevel)
{
	DWORD dwCount;
	ROOM *ptDrlgRoom;
	DRLGTILE *ptTile;
	UNIT *ptUnit;
	OBJECTSTXT *ptStats;
	BYTE bAct;
	int nClass;
	DWORD i;
	AUTOMAPCELL **ppUnitCells;
	DWORD dwFlags;

	dwCount = 0;
	ptDrlgRoom = (ROOM *)DungeonRoomGetDrlgRoom(hRoom);
	ptTile = (DRLGTILE *)D2CommonDungeonRoomGetSecondTileArray(hRoom, &dwCount);
	for (i = 0; i < dwCount; i++)
	{
		if (!(ptTile[i].dwFlags & 8) && ((ptTile[i].dwFlags & 131072) || sgfAutomapRevealAll || fAll))
			UIAutomapAddTile(&ptTile[i], ptDrlgRoom, &ptLevel->ptFloorCells);
	}
	ptTile = (DRLGTILE *)D2CommonDungeonRoomGetFirstTileArray(hRoom, &dwCount);
	for (i = 0; i < dwCount; i++)
	{
		if (!(ptTile[i].dwFlags & 8) && ((ptTile[i].dwFlags & 131072) || sgfAutomapRevealAll || fAll))
			UIAutomapAddTile(&ptTile[i], ptDrlgRoom, &ptLevel->ptWallCells);
	}
	ppUnitCells = &ptLevel->ptUnitCells;
	for (ptUnit = hRoom->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
	{
		if (ptUnit->eType != 2)
			continue;
		if (!sgfAutomapRevealAll && !(ptUnit->dwFlags0 & 268435456))
			continue;
		dwFlags = ptUnit->dwFlags0;
		if (dwFlags & 536870912)
			continue;
		else
			ptUnit->dwFlags0 = dwFlags | 536870912;
		nClass = (int)ptUnit->dwClassId;
		ptStats = (OBJECTSTXT *)ObjTblsGetObject(nClass);
		if (!ptStats->AutoMap)
			continue;
		switch (nClass)
		{
		case 267:
			bAct = DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(hRoom));
			if (bAct == 2 || bAct == 3)
				UIAutomapAddObject(ptUnit, ptStats->AutoMap, ppUnitCells);
			break;
		case 366:
			if (ptUnit->dwMode == 2)
				UIAutomapAddObject(ptUnit, ptStats->AutoMap, ppUnitCells);
			break;
		case 402:
			if (D2CommonDungeonRoomGetLevelId(hRoom) == 74)
				UIAutomapAddObject(ptUnit, ptStats->AutoMap, ppUnitCells);
			break;
		default:
			UIAutomapAddObject(ptUnit, ptStats->AutoMap, ppUnitCells);
			break;
		}
	}
}

static void __fastcall UIAutomapAddTile(DRLGTILE *ptTile, ROOM *ptDrlgRoom, AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptCell;
	int nPixelX;
	int nPixelY;
	int nCelNum;
	DWORD dwLevelType;
	DWORD dwTile;
	DWORD dwStyle;

	if (ptTile->dwFlags & 262144)
		return;
	ptTile->dwFlags |= 262144;
	dwLevelType = DrlgGetLevelType(ptDrlgRoom->ptLevel->nLevelId);
	dwTile = D2CMPTileGetBaseTile(ptTile->pTile);
	dwStyle = D2CMPTileGetStyle(ptTile->pTile);
	nCelNum = LvlTblsGetAutomapCel(dwLevelType, dwTile, dwStyle, D2CMPTileGetSequence(ptTile->pTile));
	if (nCelNum == -1)
		return;
	ptCell = UIAutomapAllocCell();
	nPixelX = ptTile->nX + ptDrlgRoom->tCoords.nTileX;
	nPixelY = ptTile->nY + ptDrlgRoom->tCoords.nTileY;
	DungeonCalcTileToScreen(&nPixelX, &nPixelY);
	nPixelX /= 10;
	nPixelY /= 10;
#line 741
	D2ASSERT(nPixelX >= SHRT_MIN && nPixelX <= SHRT_MAX);
#line 742
	D2ASSERT(nPixelY >= SHRT_MIN && nPixelY <= SHRT_MAX);
#line 743
	D2ASSERT(nCelNum >= SHRT_MIN && nCelNum <= SHRT_MAX);
	ptCell->sCelNum = (short)nCelNum;
	ptCell->sPixelX = (short)nPixelX;
	ptCell->sPixelY = (short)nPixelY;
	UIAutomapAddCell(ptCell, ppRoot);
}

static void __fastcall UIAutomapAddObject(UNIT *ptUnit, int nCelNum, AUTOMAPCELL **ppRoot)
{
	AUTOMAPCELL *ptCell;
	int nPixelX;
	int nPixelY;

	ptCell = UIAutomapAllocCell();
	nPixelX = (int)UnitGetScreenX(ptUnit) / 10 + 1;
	nPixelY = (int)UnitGetScreenY(ptUnit) / 10 - 3;
#line 788
	D2ASSERT(nPixelX >= SHRT_MIN && nPixelX <= SHRT_MAX);
#line 789
	D2ASSERT(nPixelY >= SHRT_MIN && nPixelY <= SHRT_MAX);
#line 790
	D2ASSERT(nCelNum >= SHRT_MIN && nCelNum <= SHRT_MAX);
	ptCell->sCelNum = (short)nCelNum;
	ptCell->sPixelX = (short)nPixelX;
	ptCell->sPixelY = (short)nPixelY;
	UIAutomapAddCell(ptCell, ppRoot);
}

void __fastcall UIAutomapSetSkipFrames(void)
{
	sgnAutomapWaitFrames = 2;
}

void __stdcall UIAutomapOnRoomBuilt(GAMEROOM *hRoom)
{
	AUTOMAPLEVEL *ptLevel;
	DWORD dwShown;

	if (sgptAutomapLevelShown)
		dwShown = sgptAutomapLevelShown->dwLayer;
	else
		dwShown = (DWORD)-1;
	ptLevel = UIAutomapLevelShow((DWORD)((LEVELSREC *)LvlTblsGetLevelDef(D2CommonDungeonRoomGetLevelId(hRoom)))->Layer);
	UIAutomapAddRoom(hRoom, TRUE, ptLevel);
	if (dwShown != (DWORD)-1)
		UIAutomapLevelShow(dwShown);
}

void __stdcall AutoMapAddTown(int nLevel, int nFile, int nX, int nY)
{
	AUTOMAPLEVEL *ptLevel;
	AUTOMAPCELL *ptCell;
	const int *pnSkip;
	const int *pn;
	DWORD dwShown;
	BOOL fSkip;
	int nCols;
	int nRows;
	int nStepX;
	int nStepY;
	int nOffX;
	int nOffY;
	int nCelNum;
	int nPixelX;
	int nPixelY;
	int nLeft;
	int nRow;
	int nCol;

	if (sgptAutomapLevelShown)
		dwShown = sgptAutomapLevelShown->dwLayer;
	else
		dwShown = (DWORD)-1;
	ptLevel = UIAutomapLevelShow((DWORD)((LEVELSREC *)LvlTblsGetLevelDef(nLevel))->Layer);
	if (nLevel != 40)
	{
#line 1648
		D2ASSERTMSG(nLevel == 103, "AutoMapAddTown() - Why are you calling this function here???");
		pnSkip = NULL;
		ptLevel->dwMapStyle = 2;
		nCols = 2;
		nRows = 2;
		nOffX = -3;
		nOffY = -50;
		nStepX = 136;
		nStepY = 90;
		nCelNum = 0;
	}
	else
	{
		ptLevel->dwMapStyle = 1;
		pnSkip = sganTownSkippedCels;
		nCols = 5;
		nRows = 4;
		nOffX = 53;
		nOffY = -81;
		nStepX = 160;
		nStepY = 100;
		nCelNum = nFile == 1 ? 0 : 20;
	}
	DungeonCalcTileToScreen(&nX, &nY);
	nX /= 10;
	nY /= 10;
	nLeft = nStepX * nCols / 2 + nOffX;
	nPixelY = nY - nStepY * nRows / 2 - nOffY;
	for (nRow = 0; nRow < nRows; nRow++)
	{
		nPixelX = nX - nLeft;
		for (nCol = 0; nCol < nCols; nCol++)
		{
			fSkip = FALSE;
			if (pnSkip)
			{
				pn = pnSkip; while (1)
				{ if (*pn == -1) break;
					if (*pn == nCelNum)
					{
						fSkip = TRUE;
						break;
					}
				pn++; }
			}
			if (!fSkip)
			{
#line 1686
				D2ASSERT(nPixelX >= SHRT_MIN && nPixelX <= SHRT_MAX);
#line 1687
				D2ASSERT(nPixelY >= SHRT_MIN && nPixelY <= SHRT_MAX);
#line 1688
				D2ASSERT(nCelNum >= SHRT_MIN && nCelNum <= SHRT_MAX);
				ptCell = UIAutomapAllocCell();
				ptCell->dwFromFile = 0;
				ptCell->sCelNum = (short)nCelNum;
				ptCell->sPixelX = (short)nPixelX;
				ptCell->sPixelY = (short)nPixelY;
				UIAutomapAddCell(ptCell, &ptLevel->ptExtraCells);
			}
			nCelNum++;
			nPixelX += nStepX;
		}
		nPixelY += nStepY;
	}
	if (dwShown != (DWORD)-1)
		UIAutomapLevelShow(dwShown);
}

#pragma inline_depth(0)
void __fastcall UIAutomapDraw(void)
{
	ROSTERINFO *ptRoster;
	ROSTERINFO *ptOther;
	UNIT *ptUnit;
	DWORD hRoom;
	DWORD dwGameType;
	DWORD dwFont;
	const WORD *pwszLevel;
	WORD wParty;
	int i;

	if (!ghAct || !UnitGetControlUnit() || !UnitGetPathRoom(UnitGetControlUnit()))
		return;
	if (sgptAutomapLevelShown)
	{
		int nCenterX = ScrollGetX() / 10 - ScrollGetSplit() - 320;
		int nCenterY = ScrollGetY() / 10 - 240;
		sgnAutomapCenterX = nCenterX;
		sgnAutomapCenterY = nCenterY;
		sgnAutomapDrawX = nCenterX + sgnAutomapOffsetX + 40;
		sgnAutomapDrawY = nCenterY + sgnAutomapOffsetY + 15;
		AUTOMAPDRAW tDraw;
		tDraw.hCelFile = sgahAutomapMaps[0];
		tDraw.nLeft = -16;
		tDraw.nTop = -32;
		tDraw.nRight = 656;
		tDraw.nBottom = 512;
		tDraw.nFadeOffsetX = 8;
		tDraw.nFadeOffsetY = 16;
		UIAutomapDrawTree(sgptAutomapLevelShown->ptFloorCells, &tDraw);
		UIAutomapDrawTree(sgptAutomapLevelShown->ptWallCells, &tDraw);
		UIAutomapDrawTree(sgptAutomapLevelShown->ptUnitCells, &tDraw);
		switch (sgptAutomapLevelShown->dwMapStyle)
		{
		case 1:
			tDraw.nLeft = -160;
			tDraw.hCelFile = sgahAutomapMaps[1];
			tDraw.nTop = -100;
			tDraw.nRight = 800;
			tDraw.nBottom = 580;
			tDraw.nFadeOffsetX = 80;
			tDraw.nFadeOffsetY = 50;
			break;
		case 2:
			tDraw.nLeft = -136;
			tDraw.hCelFile = sgahAutomapMaps[2];
			tDraw.nTop = -90;
			tDraw.nRight = 776;
			tDraw.nBottom = 570;
			tDraw.nFadeOffsetX = 68;
			tDraw.nFadeOffsetY = 45;
			break;
		default:
			tDraw.nLeft = -16;
			tDraw.hCelFile = sgahAutomapMaps[0];
			tDraw.nTop = -32;
			tDraw.nRight = 656;
			tDraw.nBottom = 512;
			tDraw.nFadeOffsetX = 8;
			tDraw.nFadeOffsetY = 16;
			break;
		}
		UIAutomapDrawTree(sgptAutomapLevelShown->ptExtraCells, &tDraw);
	}
	ptRoster = RosterGetNext(NULL);
	{
		GAMEROOM **pptNear;
		int nNear;
		int nRooms;
		UNIT *ptPlayer;

		ptPlayer = UnitGetPlayer();
		pptNear = NULL;
		nNear = 0;
		D2CommonDungeonRoomGetNear(UnitGetPathRoom(ptPlayer), &pptNear, &nNear);
		nRooms = nNear;
		for (i = 0; i < nRooms; i++)
		{
			for (ptUnit = pptNear[i]->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
				UIAutomapDrawUnit(ptUnit);
		}
	}
	wParty = RosterGetSharedParty(ptRoster);
	if (wParty != 65535 && sgfAutomapParty)
	{
		for (ptOther = RosterGetNext(ptRoster); ptOther; ptOther = RosterGetNext(ptOther))
		{
			if (!UnitGetFromId(RosterGetUnitId(ptOther), UNIT_PLAYER) && wParty == RosterGetSharedParty(ptOther))
				UIAutomapDrawRosterPlayer(ptOther);
		}
	}
	sgnAutomapTextY = 24;
	dwGameType = GameGetGameType();
	dwFont = D2WinFontSet(1);
	{
		char szText[25];
		Unicode wszName[25];
		Unicode wszLine[50];
		const char *pszGameName;
		const char *pszServerIp;
		const char *pszPassword;

		pszGameName = ClientGetGameName();
		pszServerIp = ClientGetServerIp();
		if (pszGameName || pszServerIp)
		{
			if (pszGameName)
			{
				sprintf(szText, "%s", pszGameName);
				D2LangUnicodetoUnicode(wszName, szText, 25);
				D2LangUnicodestrcpy(wszLine, (const WORD *)D2LangStrGetStringByIndex(4181));
				D2LangUnicodestrcat(wszLine, wszName);
				D2WinFontDrawText(wszLine, 624 - (DWORD)D2WinFontGetTextWidth(wszLine), sgnAutomapTextY, 4, 0);
				sgnAutomapTextY += 16;
			}
			pszPassword = ClientGetGamePassword();
			if (pszPassword)
			{
				sprintf(szText, "%s", pszPassword);
				D2LangUnicodetoUnicode(wszName, szText, 25);
				D2LangUnicodestrcpy(wszLine, (const WORD *)D2LangStrGetStringByIndex(4182));
				D2LangUnicodestrcat(wszLine, wszName);
				D2WinFontDrawText(wszLine, 624 - (DWORD)D2WinFontGetTextWidth(wszLine), sgnAutomapTextY, 4, 0);
				sgnAutomapTextY += 16;
			}
		}
	}
	hRoom = UnitGetControlRoom();
	if (hRoom)
	{
		pwszLevel = UIGetLevelName(D2CommonDungeonRoomGetLevelId(hRoom));
		D2WinFontDrawText(pwszLevel, 624 - (DWORD)D2WinFontGetTextWidth(pwszLevel), sgnAutomapTextY, 4, 0);
		sgnAutomapTextY += 16;
	}
	if (dwGameType)
	{
		UIAutomapDrawVersion();
		UIAutomapDrawDifficulty();
	}
	if (dwGameType == 6)
	{
		Unicode wszText[AUTOMAP_LOCAL_BUFFER_MAX];

		D2LangUnicodetoUnicode(wszText, SafesockGetLocalAddress(), AUTOMAP_LOCAL_BUFFER_MAX);
		D2WinFontDrawText(wszText, 624 - (DWORD)D2WinFontGetTextWidth(wszText), sgnAutomapTextY, 4, 0);
		sgnAutomapTextY += 16;
	}
	D2WinFontSet(dwFont);
}
#pragma inline_depth(8)

static void __fastcall UIAutomapDrawTree(AUTOMAPCELL *ptCell, AUTOMAPDRAW *ptDraw)
{
	D2CELCONTEXT tContext;
	DWORD dwMode;
	int nX;
	int nY;
	int nFadeX;
	int nFadeY;
	int nSplit;
	int nDX;
	int nDY;
	int nT;
	int nDist;

	while (ptCell)
	{
		nX = ptCell->sPixelX - sgnAutomapDrawX;
		nY = ptCell->sPixelY - sgnAutomapDrawY;
		if (nY >= ptDraw->nTop)
			UIAutomapDrawTree(ptCell->ptLess, ptDraw);
		if (nY >= ptDraw->nTop && nY <= ptDraw->nBottom && nX >= ptDraw->nLeft && nX <= ptDraw->nRight)
		{
		memset(&tContext, 0, sizeof(tContext));
		tContext.dwFrame = (DWORD)(int)ptCell->sCelNum;
		dwMode = 5;
		tContext.hCelFile = ptDraw->hCelFile;
		tContext.dwDirection = 0;
		if (sgnAutomapFades == 2)
			dwMode = 1;
		if (sgnAutomapFades && ptDraw->hCelFile == sgahAutomapMaps[0])
		{
			nFadeX = ptDraw->nFadeOffsetX + nX;
			nFadeY = ptDraw->nFadeOffsetY + nY;
			nSplit = ScrollGetSplit();
			if (nFadeX >= nSplit + 180 && nFadeX <= nSplit + 460 && nFadeY >= 70 && nFadeY <= 350)
			{
				nT = nSplit + 320 - nFadeX;
				nDX = nT < 0 ? -nT : nT;
				nDY = 210 - nFadeY;
				if (nDY < 0)
					nDY = -nDY;
				if (nDX > nDY)
					nDist = (nDY + nDX * 2) / 2;
				else
					nDist = (nDX + nDY * 2) / 2;
				if (nDist < 150)
				{
					dwMode = (DWORD)(sgnAutomapFades != 2) + 1;
					if (nDist < 100)
					{
						dwMode = 1;
						if (nDist < 50)
							dwMode = 0;
					}
				}
			}
		}
		D2GfxScaleDrawCel(&tContext, nX, nY, -1, dwMode, 0);
		}
		if (nY > ptDraw->nBottom)
			break;
		ptCell = ptCell->ptMore;
	}
}

static void __fastcall UIAutomapDrawUnit(UNIT *ptUnit)
{

	const char *pszName;
	const WORD *pwszName;
	MONSTATS *ptStats;
	DWORD eType;
	DWORD dwFont;
	WORD wParty;
	BYTE bColor;
	int nX;
	int nY;
	DWORD i;

	bColor = 0;
	eType = ptUnit->eType;
	switch (eType)
	{
	case UNIT_PLAYER:
		if (!sgfAutomapParty && ptUnit != UnitGetPlayer())
			return;
		if (UnitIsDead(ptUnit) && !StatsGetState(ptUnit, 7))
			return;
		break;
	case UNIT_MONSTER:
		if (!sgfAutomapParty)
			return;
		break;
	}
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		if (ptUnit->dwMode == 17)
		{
			if (!ptUnit->ptInventory || INVENTORYGetOwnerId(ptUnit->ptInventory) != ptUnit->dwId)
				return;
			bColor = sgabAutomapColors[2];
		}
		else if (ptUnit == UnitGetPlayer())
			bColor = sgabAutomapColors[0];
		else
		{
			wParty = FriendlyGetUnitParty(UnitGetPlayer());
			if (wParty != 65535 && wParty == FriendlyGetUnitParty(ptUnit))
				bColor = sgabAutomapColors[3];
			else
				bColor = sgabAutomapColors[1];
		}
		break;
	case UNIT_MONSTER:
		if (ptUnit->dwMode == 12 || (ptUnit->dwFlags0 & 2097152))
			return;
		if (ptUnit->dwFlags0 & 512)
		{
			bColor = sgabAutomapColors[4];
			break;
		}
		ptStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
		if (ptStats->bInteract)
		{
			bColor = sgabAutomapColors[6];
			break;
		}
		switch (RosterPetsGetOwnerRelation(ptUnit->dwId))
		{
		case 0:
			if (!ptStats->NoMap)
				return;
			bColor = sgabAutomapColors[1];
			break;
		case 1:
			bColor = sgabAutomapColors[4];
			break;
		case 2:
			bColor = sgabAutomapColors[5];
			break;
		}
		break;
	case UNIT_OBJECT:
		if (ptUnit->dwClassId < 59)
			return;
		if (ptUnit->dwClassId > 60)
		{
			if (ptUnit->dwClassId != 267)
				return;
			bColor = 0;
		}
		else
			bColor = sgabAutomapColors[8];
		break;
	default:
		return;
	}
	nX = (int)UnitGetScreenX(ptUnit);
	nY = (int)UnitGetScreenY(ptUnit);
	nY = nY / 10 - 8;
	nX = nX / 10 - sgnAutomapDrawX + 8;
	nY -= sgnAutomapDrawY;
	if (nX < 0 || nX > 640 || nY < 0 || nY > 480)
		return;
	switch (eType)
	{
	case UNIT_OBJECT:
		if (sgfAutomapPartyNames && ptUnit->dwClassId == 267)
		{
			dwFont = D2WinFontSet(6);
			pwszName = (const WORD *)D2LangStrGetStringByIndex(3315);
			D2WinFontDrawText(pwszName, nX - D2WinFontGetTextWidth(pwszName) / 2, nY - 10, bColor, 0);
			D2WinFontSet(dwFont);
			return;
		}
		UIAutomapDrawCross(nX, nY, bColor);
		return;
	case UNIT_MONSTER:
		for (i = 0; i < 12; i++)
			D2GfxScaleDrawLine(nX + sganUnitMarkCross[i][0] * 2, nY + sganUnitMarkCross[i][1] * 2, nX + sganUnitMarkCross[i + 1][0] * 2, nY + sganUnitMarkCross[i + 1][1] * 2, bColor, 255);
		if (!sgfAutomapPartyNames || !((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->bInteract)
			return;
		dwFont = D2WinFontSet(6);
		pwszName = UnitGetName(ptUnit);
		D2WinFontDrawText(pwszName, nX - D2WinFontGetTextWidth(pwszName) / 2, nY - 10, 4, 0);
		D2WinFontSet(dwFont);
		return;
	case UNIT_PLAYER:
		for (i = 0; i < 12; i++)
			D2GfxScaleDrawLine(nX + sganUnitMarkCross[i][0] * 2, nY + sganUnitMarkCross[i][1] * 2, nX + sganUnitMarkCross[i + 1][0] * 2, nY + sganUnitMarkCross[i + 1][1] * 2, bColor, 255);
		if (!sgfAutomapPartyNames || !sgfAutomapParty || ptUnit == UnitGetPlayer())
			return;
		bColor = bColor == sgabAutomapColors[3] ? 2 : 1;
		pszName = (const char *)UnitGetPlrInfo(ptUnit);
		if (!strlen(pszName))
			return;
		if (bColor >= 13)
			bColor = 0;
		dwFont = D2WinFontSet(6);
		Unicode wszName[23];
		memset(wszName, 0, sizeof(wszName));

		D2LangUnicodetoUnicode(wszName, pszName, 23);
		D2WinFontDrawText(wszName, nX - D2WinFontGetTextWidth(wszName) / 2, nY - 10, bColor, 0);
		D2WinFontSet(dwFont);
		return;
	}
}

static inline void __fastcall UIAutomapDrawCross(int nX, int nY, BYTE bColor)
{
	int nX1 = 0;
	int nY1 = 0;
	int nX2 = 0;
	int nY2 = 0;
	DWORD i = 0;

	for (i = 0; i < 12; i++)
	{
		nX1 = sganUnitMarkCross[i][0];
		nY1 = sganUnitMarkCross[i][1];
		nX2 = sganUnitMarkCross[i + 1][0];
		nY2 = sganUnitMarkCross[i + 1][1];
		nX1 = nX + nX1 * 2;
		nY1 = nY + nY1 * 2;
		nX2 = nX + nX2 * 2;
		nY2 = nY + nY2 * 2;
		D2GfxScaleDrawLine(nX1, nY1, nX2, nY2, bColor, 255);
	}
}

static void __fastcall UIAutomapDrawRosterPlayer(ROSTERINFO *ptRoster)
{

	const char *pszName;
	DWORD dwLevel;
	DWORD dwFont;
	DWORD dwX;
	DWORD dwY;
	BYTE bAct;
	int nX;
	int nY;
	DWORD i;

	dwX = 0;
	dwY = 0;
	dwLevel = D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(UnitGetPlayer()));
	bAct = DrlgGetActNum(0, RosterGetLevelId(ptRoster));
	if (DrlgGetActNum(0, dwLevel) != bAct)
		return;
	RosterGetPosition(ptRoster, &dwX, &dwY);
	DungeonCalcSubtileToScreen(&dwX, &dwY);
	dwX = (int)dwX / 10 - sgnAutomapDrawX + 8;
	dwY = (int)dwY / 10 - sgnAutomapDrawY - 8;
	if ((int)dwX < 0 || (int)dwX > 640 || (int)dwY < 0 || (int)dwY > 480)
		return;
	for (i = 0; i < 12; i++)
		D2GfxScaleDrawLine((int)dwX + sganUnitMarkCross[i][0] * 2, (int)dwY + sganUnitMarkCross[i][1] * 2, (int)dwX + sganUnitMarkCross[i + 1][0] * 2, (int)dwY + sganUnitMarkCross[i + 1][1] * 2, sgabAutomapColors[3], 255);
	if (!sgfAutomapPartyNames)
		return;
	nY = (int)dwY;
	nX = (int)dwX;
	pszName = RosterGetName(ptRoster);
	if (!strlen(pszName))
		return;
	dwFont = D2WinFontSet(6);
	Unicode wszName[23];
	memset(wszName, 0, sizeof(wszName));

	D2LangUnicodetoUnicode(wszName, pszName, 23);
	D2WinFontDrawText(wszName, nX - D2WinFontGetTextWidth(wszName) / 2, nY - 10, 2, 0);
	D2WinFontSet(dwFont);
}
static void __fastcall UIAutomapDrawVersion(void)
{
	char szVersion[100];
	Unicode wszVersion[100];
	int nVersion;
	int nX;

	if (GameGetComInt())
	{
		nVersion = (int)GameGetComInt()->field_58();
		sprintf(szVersion, "v %d.%02d", nVersion / 100 + 1, nVersion % 100);
		D2LangUnicodetoUnicode(wszVersion, szVersion, 100);
		nX = 624 - D2WinFontGetTextWidth(wszVersion);
		D2WinFontDrawText(wszVersion, nX, sgnAutomapTextY, 4, 0);
	}
	sgnAutomapTextY += 16;
}

static void __fastcall UIAutomapDrawDifficulty(void)
{

	const WORD *pwszFormat;
	const WORD *pwszDifficulty;
	WORD wStringId;
	int nLength;
	int i;

	switch (GameGetDifficulty())
	{
	case 1:
		wStringId = 5155;
		break;
	case 2:
		wStringId = 5154;
		break;
	default:
		return;
	}
	Unicode wszText[AUTOMAP_LOCAL_BUFFER_MAX];

	nLength = D2LangUnicodestrlen((const WORD *)D2LangStrGetStringByIndex(wStringId))
		+ D2LangUnicodestrlen((const WORD *)D2LangStrGetStringByIndex(strautomapdif));
#line 2377
	D2ASSERTMSG(nLength + 3 < AUTOMAP_LOCAL_BUFFER_MAX, "Unicode::strlen(StrGetStringByIndex(strautomapdif)) + " "Unicode::strlen(StrGetStringByIndex(wStringId)) + 3 < AUTOMAP_LOCAL_BUFFER_MAX");

	pwszDifficulty = (const WORD *)D2LangStrGetStringByIndex(wStringId);

	D2LangUnicodesprintf(AUTOMAP_LOCAL_BUFFER_MAX, wszText, ((const WORD *)D2LangStrGetStringByIndex(strautomapdif)), pwszDifficulty);
	D2WinFontDrawText(wszText, 624 - (DWORD)D2WinFontGetTextWidth(wszText), sgnAutomapTextY, 4, 0);
	sgnAutomapTextY += 16;
}

void __fastcall UIAutomapInit(void)
{
	char szPath[MAX_PATH] = "";
	DWORD dwValue = 0;
	int i;

	sprintf(szPath, "%s\\UI\\AutoMap\\MaxiMap", "DATA\\GLOBAL");
	sgahAutomapMaps[0] = ArchiveLoadCel(szPath, 0);
	sgadwNumMapFrames[0] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[0]);
	sprintf(szPath, "%s\\UI\\AutoMap\\Act2Map", "DATA\\GLOBAL");
	sgahAutomapMaps[1] = ArchiveLoadCel(szPath, 0);
	sgadwNumMapFrames[1] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[1]);
	sprintf(szPath, "%s\\UI\\AutoMap\\Act4Map", "DATA\\GLOBAL");
	sgahAutomapMaps[2] = ArchiveLoadCel(szPath, 0);
	sgadwNumMapFrames[2] = D2CMPCelFileGetNumFrames(sgahAutomapMaps[2]);
	for (i = 0; i < 2048; i++)
		sganCelGroups[i] = -1;
	for (i = 0; i < (int)(sizeof(sgatCelGroupPairs) / sizeof(sgatCelGroupPairs[0])); i++)
		sganCelGroups[sgatCelGroupPairs[i].nCelNum] = sgatCelGroupPairs[i].nGroup;
	dwValue = 0;
	SRegLoadValue("Diablo II", "AutoMap Fades", 0, &dwValue);
	sgnAutomapFades = (int)dwValue;
	dwValue = 1;
	SRegLoadValue("Diablo II", "AutoMap Centers", 0, &dwValue);
	sgfAutomapCenters = (BOOL)dwValue;
	dwValue = 1;
	SRegLoadValue("Diablo II", "AutoMap Party", 0, &dwValue);
	sgfAutomapParty = (BOOL)dwValue;
	dwValue = 1;
	SRegLoadValue("Diablo II", "AutoMap Party Names", 0, &dwValue);
	sgfAutomapPartyNames = (BOOL)dwValue;
}

void __fastcall UIAutomapShutdown(void)
{
	AUTOMAPLEVEL *ptLevel;
	AUTOMAPLEVEL *ptNext;
	int i;

	UIAutomapFreeCells();
	for (i = 0; i < 3; i++)
		ArchiveFreeCel(sgahAutomapMaps[i]);
	ptLevel = sgptAutomapLevels;
	while (ptLevel)
	{
		ptNext = ptLevel;
		ptLevel = ptLevel->ptNext;
#line 2516
		D2FREE2(ptNext);
	}
	sgptAutomapLevels = NULL;
	sgptAutomapLevelShown = NULL;
}

void __fastcall UIAutomapSetColors(void)
{
	sgabAutomapColors[0] = D2WinPaletteGetColor(0, 0, 255);
	sgabAutomapColors[1] = D2WinPaletteGetColor(255, 0, 0);
	sgabAutomapColors[2] = D2WinPaletteGetColor(255, 0, 255);
	sgabAutomapColors[3] = D2WinPaletteGetColor(0, 255, 0);
	sgabAutomapColors[4] = D2WinPaletteGetColor(68, 112, 116);
	sgabAutomapColors[5] = D2WinPaletteGetColor(72, 160, 52);
	sgabAutomapColors[6] = D2WinPaletteGetColor(244, 244, 244);
	sgabAutomapColors[7] = D2WinPaletteGetColor(128, 128, 128);
	sgabAutomapColors[8] = D2WinPaletteGetColor(244, 244, 0);
	sgabAutomapColors[9] = D2WinPaletteGetColor(0, 0, 255);
	sgabAutomapColors[10] = D2WinPaletteGetColor(0, 255, 0);
}
