#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Common\\INVENTORY\\Inventory.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"

#define INV_NO_PAGE		255
#define MAX_INV_PAGES		5
#define MAX_INV_GRID_COLS	10
#define MAX_INV_GRID_ROWS	10

struct INVFREECHAINA
{
 	DWORD			field_00;
 	HUNIT			hItem;
 	DWORD			dwItemId;
 	DWORD			dwCategory;
 	struct INVFREECHAINA	*ptNext;
};
struct INVFREECHAINB
{
 	DWORD			dwItemId;
 	struct INVFREECHAINB	*ptNext;
};
struct INVFREECHAINC
{
 	DWORD			dwKind;
 	DWORD			dwKey;
 	DWORD			dwHire;
 	struct INVFREECHAINC	*ptNext;
};
struct LOCINFO
{
 	HUNIT		ahSlot00[11];
 	HUNIT		ahSlot[16];
 	HUNIT		ahGrid[5][10][10];
};
typedef struct LOCINFO LOCINFO, *PTLOCINFO;

struct INVGRIDINFO
{
 	BYTE		bRows;
 	BYTE		bCols;
 	BYTE		unobserved_2[2];
 	int			gridLeft;
 	int			gridRight;
 	int			gridTop;
 	int			gridBottom;
 	BYTE		gridBoxWidth;
 	BYTE		gridBoxHeight;
 	BYTE		unobserved_16[2];
};
typedef struct INVGRIDINFO INVGRIDINFO;
struct SAVEHEADER
{
 	BYTE		unobserved_0[38];
 	BYTE		abComponentGfx[16];
 	BYTE		abComponentColors[16];
};
typedef struct SAVEHEADER SAVEHEADER, *PTSAVEHEADER;
struct INVENTORY
{
 	void			*pPool;
 	DWORD			field_04;
 	DWORD			field_08;
 	DWORD			field_0c;
 	DWORD			dwOwnerId;
 	BYTE			unobserved_14[24 - 20];
 	DWORD			dwCursorItem;
 	PTLOCINFO		ptLocInfo;
 	struct INVFREECHAINB	*ptFirstDeltaNode;
 	struct INVFREECHAINB	*ptLastDeltaNode;
 	struct INVFREECHAINA	*ptFirstItemNode;
 	struct INVFREECHAINA	*ptLastItemNode;
 	DWORD			nEntries;
 	struct INVFREECHAINC	*ptFirstTrackedNode;
 	struct INVFREECHAINC	*ptLastTrackedNode;
 	DWORD			dwNumCorpses;
};
typedef struct INVENTORY INVENTORY, *PTINVENTORY;
int __fastcall ITEMSGetLastSkillStat(HUNIT hItem, int *pnFreeStat);

void __stdcall INVENTORYCheckDebug(PTINVENTORY ptInventory, const char *pszFile, int nLine)
{
	if (ptInventory == NULL)
		ErrorManagerLog("INVENTORYCheckDebug: Null inventory.  File:%s  Line:%d", pszFile, nLine);
	if (ptInventory->ptLocInfo == NULL)
		ErrorManagerLog("INVENTORYCheckDebug: Null ptLocInfo.  File:%s  Line:%d", pszFile, nLine);
}

PTINVENTORY __stdcall INVENTORYCreate(void *pPool, DWORD dwUnitId, DWORD dwUnitType, DWORD dwClassId, DWORD dwSkipLocInfo)
{
	PTINVENTORY ptInventory;
	int i;

#line 86
	ptInventory = (PTINVENTORY)D2ALLOCPOOL(pPool, sizeof(INVENTORY));
#line 87
	D2ASSERT(ptInventory);
	for (i = 0; i < (int)(sizeof(INVENTORY) / sizeof(DWORD)); i++)
		((DWORD *)ptInventory)[i] = 0;
	ptInventory->field_0c = dwUnitId;
	ptInventory->dwOwnerId = dwUnitId;
	ptInventory->pPool = pPool;
	ptInventory->field_04 = dwUnitType;
	ptInventory->field_08 = dwClassId;
	if (dwSkipLocInfo == 0)
	{
#line 97
		ptInventory->ptLocInfo = (PTLOCINFO)D2ALLOCPOOL(pPool, sizeof(LOCINFO));
#line 98
		D2ASSERT(ptInventory->ptLocInfo);
		memset(ptInventory->ptLocInfo, 0, ((int)(sizeof(LOCINFO) / sizeof(DWORD))) * sizeof(DWORD));
	}
	else
	{
		ptInventory->ptLocInfo = NULL;
	}
	return ptInventory;
}

void __stdcall INVENTORYDestroy(PTINVENTORY ptInventory)
{
	struct INVFREECHAINA *ptA, *ptANext;
	struct INVFREECHAINB *ptB, *ptBNext;
	struct INVFREECHAINC *ptC, *ptCNext;

	if (ptInventory == NULL)
		return;
	for (ptA = ptInventory->ptFirstItemNode; ptA != NULL; ptA = ptANext)
	{
		ptANext = ptA->ptNext;
#line 123
		D2FREEPOOL(ptInventory->pPool, ptA);
	}
	for (ptB = ptInventory->ptFirstDeltaNode; ptB != NULL; ptB = ptBNext)
	{
		ptBNext = ptB->ptNext;
#line 130
		D2FREEPOOL(ptInventory->pPool, ptB);
	}
	for (ptC = ptInventory->ptFirstTrackedNode; ptC != NULL; ptC = ptCNext)
	{
		ptCNext = ptC->ptNext;
#line 137
		D2FREEPOOL(ptInventory->pPool, ptC);
	}
	if (ptInventory->ptLocInfo != NULL)
	{
#line 143
		D2FREEPOOL(ptInventory->pPool, ptInventory->ptLocInfo);
	}
#line 145
	D2FREEPOOL(ptInventory->pPool, ptInventory);
}

BOOL __stdcall INVENTORYAddItem(PTINVENTORY ptInventory, HUNIT hItem, DWORD dwCategory)
{
	struct INVFREECHAINA *ptNewInvNode;
	struct INVFREECHAINA *ptOldHead;
	struct INVFREECHAINA *ptOldTail;

	if (hItem == NULL)
		return FALSE;
#line 173
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
#line 176
	D2ASSERT(ptInventory);
	ptOldTail = ptInventory->ptLastItemNode;
#line 178
	ptNewInvNode = (struct INVFREECHAINA *)D2ALLOCPOOL(ptInventory->pPool, sizeof(struct INVFREECHAINA));
#line 179
	D2ASSERT(ptNewInvNode);
	memset(ptNewInvNode, 0, sizeof(struct INVFREECHAINA));
	ptNewInvNode->hItem = hItem;
	ptNewInvNode->dwItemId = hItem->dwId;
	ptNewInvNode->dwCategory = dwCategory;

	if (ITEMSGetLastSkillStat(hItem, NULL) != -1)
	{
		ptOldHead = ptInventory->ptFirstItemNode;
		ptNewInvNode->ptNext = ptOldHead;
		ptInventory->ptFirstItemNode = ptNewInvNode;
		if (ptInventory->ptLastItemNode == NULL)
			ptInventory->ptLastItemNode = ptNewInvNode;
	}
	else
	{
		ptNewInvNode->ptNext = NULL;
		ptOldHead = ptInventory->ptFirstItemNode;
		ptInventory->ptLastItemNode = ptNewInvNode;
		if (ptOldHead == NULL)
			ptInventory->ptFirstItemNode = ptNewInvNode;
		else
			ptOldTail->ptNext = ptNewInvNode;
	}
	ptInventory->nEntries++;
	return TRUE;
}

BOOL __stdcall INVENTORYTestHasItem(PTINVENTORY ptInventory, HUNIT hItemKey)
{
	struct INVFREECHAINA *ptNode;

#line 216
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstItemNode; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->hItem == hItemKey)
			return TRUE;
	}
	return FALSE;
}

HUNIT __stdcall INVENTORYRemoveItem(PTINVENTORY ptInventory, HUNIT hItemKey)
{
	struct INVFREECHAINA *ptNode, *ptPrev, *ptNext;
	HUNIT hFoundItem;

#line 234
	D2ASSERT(ptInventory);
	ptPrev = NULL;
	for (ptNode = ptInventory->ptFirstItemNode; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->hItem == hItemKey)
		{
			hFoundItem = ptNode->hItem;
			ptNext = ptNode->ptNext;
			if (ptPrev == NULL)
			{
				ptInventory->ptFirstItemNode = ptNext;
				if (ptNext == NULL)
					ptInventory->ptLastItemNode = ptNext;
			}
			else
			{
				ptPrev->ptNext = ptNext;
				if (ptNext == NULL)
					ptInventory->ptLastItemNode = ptPrev; }
#line 257
			D2FREEPOOL(ptInventory->pPool, ptNode);
			ptInventory->nEntries--;
			return hFoundItem;
		}
		ptPrev = ptNode;
	}
	return NULL;
}

static BOOL __fastcall INVENTORYTestRectFree(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage);
static void __fastcall INVENTORYFillItemRect(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, BYTE bPage, int nRecord, DWORD dwArg);

static BOOL INVENTORYFindSpaceOneByOne(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, int *pnX, int *pnY, BYTE bPage)
{
	BOOL fFits;

#line 462
	D2ASSERT(ptInventory->ptLocInfo);
	fFits = FALSE;
	for (*pnX = ptGrid->bRows - 1; *pnX >= 0; (*pnX)--)
	{
		for (*pnY = ptGrid->bCols - 1; *pnY >= 0; (*pnY)--)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][*pnY][*pnX] == NULL)
				fFits = INVENTORYTestRectFree(ptInventory, ptGrid, 1, 1, pnX, pnY, bPage);
			else
				fFits = FALSE;
			if (fFits)
				break;
		}
		if (fFits)
			return TRUE;
	}
	return FALSE;
}

static BOOL INVENTORYFindSpaceTall(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage)
{
	BOOL fFits;

#line 503
	D2ASSERT(ptInventory->ptLocInfo);
	fFits = FALSE;
	for (*pnX = 0; *pnX < ptGrid->bRows; (*pnX)++)
	{
		for (*pnY = 0; *pnY < ptGrid->bCols - 2; (*pnY)++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][*pnY][*pnX] == NULL)
				fFits = INVENTORYTestRectFree(ptInventory, ptGrid, bWidth, bHeight, pnX, pnY, bPage);
			else
				fFits = FALSE;
			if (fFits)
				break;
		}
		if (fFits)
			return TRUE;
	}
	return FALSE;
}

static BOOL INVENTORYFindSpaceTwoByTwo(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, int *pnX, int *pnY, BYTE bPage)
{
	BOOL fFits;

#line 544
	D2ASSERT(ptInventory->ptLocInfo);
	fFits = FALSE;
	for (*pnY = ptGrid->bCols - 2; *pnY >= 0; (*pnY)--)
	{
		for (*pnX = ptGrid->bRows - 1; *pnX >= 0; (*pnX)--)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][*pnY][*pnX] == NULL)
				fFits = INVENTORYTestRectFree(ptInventory, ptGrid, 2, 2, pnX, pnY, bPage);
			else
				fFits = FALSE;
			if (fFits)
				break;
		}
		if (fFits)
			return TRUE;
	}
	return FALSE;
}

static BOOL INVENTORYFindSpaceAny(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage)
{
	BOOL fFits;

#line 585
	D2ASSERT(ptInventory->ptLocInfo);
	fFits = FALSE;
	for (*pnX = 0; *pnX < ptGrid->bRows; (*pnX)++)
	{
		for (*pnY = 0; *pnY < ptGrid->bCols; (*pnY)++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][*pnY][*pnX] == NULL)
				fFits = INVENTORYTestRectFree(ptInventory, ptGrid, bWidth, bHeight, pnX, pnY, bPage);
			else
				fFits = FALSE;
			if (fFits)
				break;
		}
		if (fFits)
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall INVENTORYFindFreeSpace(PTINVENTORY ptInventory, HUNIT hItem, int nRecord, int *pnX, int *pnY, BYTE bPage)
{
	BYTE bWidth, bHeight;
	INVGRIDINFO tGrid;

#line 627
	D2ASSERT(ptInventory);
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	InvTblsGetGrid(nRecord, (struct INVGRIDTXT *)&tGrid);
	if (bWidth == 1 && bHeight == 1)
		return INVENTORYFindSpaceOneByOne(ptInventory, &tGrid, pnX, pnY, bPage);
	if (bWidth == 1 && bHeight == 3 || bWidth == 2 && bHeight == 3)
		return INVENTORYFindSpaceTall(ptInventory, &tGrid, bWidth, bHeight, pnX, pnY, bPage);
	if (bWidth == 2 && bHeight == 2)
		return INVENTORYFindSpaceTwoByTwo(ptInventory, &tGrid, pnX, pnY, bPage);
	return INVENTORYFindSpaceAny(ptInventory, &tGrid, bWidth, bHeight, pnX, pnY, bPage);
}

static BOOL __fastcall INVENTORYTestRectFree(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage)
{
	PTLOCINFO ptLocInfo;
	int nX, nY;
	int x, y;
	BOOL fFree;

	nX = *pnX;
	if (nX == -1)
		return FALSE;
	nY = *pnY;
	if (nY == -1)
		return FALSE;
#line 418
	D2ASSERTMSG(nX >= 0 && nX < ptGrid->bRows, "Outside inventories bounds.\n");
#line 419
	D2ASSERTMSG(nY >= 0 && nY < ptGrid->bCols, "Outside inventories bounds.\n");
#line 421
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	fFree = TRUE;
	for (y = nY; y < nY + bHeight; y++)
	{
		if (y >= ptGrid->bCols)
		{
			fFree = FALSE;
			break;
		}
		for (x = *pnX; x < *pnX + bWidth; x++)
		{
			if (x >= ptGrid->bRows || ptLocInfo->ahGrid[bPage][y][x] != NULL)
			{
				fFree = FALSE;
				break;
			}
		}
		if (!fFree)
			break;
	}
	return fFree;
}

BOOL __stdcall INVENTORYPlaceItem(PTINVENTORY ptInventory, HUNIT hItem, int nRecord, DWORD dwClient, BYTE bPage)
{
	int nX, nY;
	if (hItem == NULL)
		return FALSE;
	if (!INVENTORYFindFreeSpace(ptInventory, hItem, nRecord, &nX, &nY, bPage))
		return FALSE;
	INVENTORYFillItemRect(ptInventory, hItem, nX, nY, bPage, nRecord, dwClient);
	return TRUE;
}

static void __fastcall INVENTORYFillItemRect(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, BYTE bPage, int nRecord, DWORD dwArg)
{
	BYTE bWidth, bHeight;
	int x, y;

#line 351
	D2ASSERT(hItem);
#line 353
	D2ASSERT(ptInventory);
#line 354
	D2ASSERT(ptInventory->ptLocInfo);
	UnitSetX(hItem, (DWORD)nX);
	UnitSetY(hItem, (DWORD)nY);
#line 358
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	for (y = nY; y < nY + bHeight; y++)
	{
		for (x = nX; x < nX + bWidth; x++)
			ptInventory->ptLocInfo->ahGrid[bPage][y][x] = (HUNIT)-1;
	}
	ptInventory->ptLocInfo->ahGrid[bPage][nY][nX] = hItem;
}

BOOL __stdcall INVENTORYTestPlaceAt(PTINVENTORY ptInventory, HUNIT hItem, int nRow, int nCol, int nRecord, HUNIT *phItemFound, int *pnCount, BYTE bPage)
{
	BYTE bWidth, bHeight;
	INVGRIDINFO tInvStats;
	BOOL fFree;
	HUNIT hLast;
	HUNIT hCell;
	int x, y;
	int nEndX, nEndY;

	*pnCount = 0;
#line 688
	D2ASSERTMSG(bPage < MAX_INV_PAGES, "bPage != INV_NO_PAGE && bPage < MAX_INV_PAGES");
	if (hItem == NULL || nRow == -1 || nCol == -1)
		return FALSE;
#line 700
	D2ASSERT(ptInventory);
#line 701
	D2ASSERT(ptInventory->ptLocInfo);
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	InvTblsGetGrid(nRecord, (struct INVGRIDTXT *)&tInvStats);
	fFree = TRUE;
	hLast = NULL;
	if (nCol < 0 || nCol >= MAX_INV_GRID_COLS || tInvStats.bCols > MAX_INV_GRID_COLS || nRow < 0 || nRow >= MAX_INV_GRID_ROWS || tInvStats.bRows > MAX_INV_GRID_ROWS)
	{
#line 719
		D2ASSERT(nCol >= 0 && nCol < MAX_INV_GRID_COLS);
#line 720
		D2ASSERT(nRow >= 0 && nRow < MAX_INV_GRID_ROWS);
#line 721
		D2ASSERT(tInvStats.bCols <= MAX_INV_GRID_COLS && tInvStats.bRows <= MAX_INV_GRID_ROWS);
	}
	nEndY = nCol + bHeight;
	nEndX = nRow + bWidth;
	for (y = nCol; y < nEndY; y++)
	{
		if (y >= tInvStats.bCols)
		{
			fFree = FALSE;
			break;
		}
		for (x = nRow; x < nEndX; x++)
		{
			if (x >= tInvStats.bRows)
			{
				fFree = FALSE;
				break;
			}
			hCell = ptInventory->ptLocInfo->ahGrid[bPage][y][x];
			if (hCell == NULL)
				continue;
			fFree = FALSE;
			if (hCell == (HUNIT)-1)
			{
				int nItemX, nItemY;

				*phItemFound = INVENTORYGetItemAt(ptInventory, x, y, &nItemX, &nItemY, nRecord, bPage);
				if (*phItemFound == NULL)
					return FALSE;
			}
			else
				*phItemFound = hCell;
#line 761
			D2ASSERT(*phItemFound);
			if (*phItemFound != hLast)
				(*pnCount)++;
			hLast = *phItemFound;
		}
	}
	return fFree;
}

BOOL __stdcall INVENTORYTestSwapAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, HUNIT *phItemFound, BYTE bPage)
{
	BYTE bWidth, bHeight;
	INVGRIDINFO tGrid;
	DWORD dwCount;
	HUNIT hLast;
	int x, y;

	if (hItem == NULL || nX == -1 || nY == -1)
		return FALSE;
	dwCount = 0;
	hLast = NULL;
#line 793
	D2ASSERT(ptInventory);
#line 794
	D2ASSERT(ptInventory->ptLocInfo);
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	InvTblsGetGrid(nRecord, (struct INVGRIDTXT *)&tGrid);
	for (y = nY; y < nY + bHeight; y++)
	{
		if (y >= tGrid.bCols)
			return FALSE;
		for (x = nX; x < nX + bWidth; x++)
		{
			if (x >= tGrid.bRows)
				return FALSE;
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] != NULL)
			{
				int nItemX, nItemY;

				*phItemFound = INVENTORYGetItemAt(ptInventory, x, y, &nItemX, &nItemY, nRecord, bPage);
				if (*phItemFound != NULL && *phItemFound != hLast)
				{
					hLast = *phItemFound;
					dwCount++;
				}
			}
		}
	}
	if (dwCount > 1)
	{
		*phItemFound = NULL;
		return FALSE;
	}
	return TRUE;
}

BOOL __stdcall INVENTORYPlaceItemAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage)
{
	HUNIT hItemFound;
	int nCount;

	if (hItem == NULL || nX == -1 || nY == -1)
		return FALSE;
	if (!INVENTORYTestPlaceAt(ptInventory, hItem, nX, nY, nRecord, &hItemFound, &nCount, bPage))
		return FALSE;
	INVENTORYFillItemRect(ptInventory, hItem, nX, nY, bPage, nRecord, dwClient);
	return TRUE;
}

static void INVENTORYClearItemRect(PTINVENTORY ptInventory, int nX, int nY, BYTE bWidth, BYTE bHeight, BYTE bPage, int nRecord, DWORD dwClient)
{
	int x, y; (void)((int)ptInventory + (int)ptInventory + (int)ptInventory + (int)ptInventory + (int)ptInventory);

#line 386
	D2ASSERT(ptInventory);
#line 387
	D2ASSERT(ptInventory->ptLocInfo);
	for (y = nY; y < nY + bHeight; y++)
	{
		for (x = nX; x < nX + bWidth; x++)
			ptInventory->ptLocInfo->ahGrid[bPage][y][x] = NULL;
	}
}

void __stdcall INVENTORYClearGridLocationSafe(PTINVENTORY ptInventory, HUNIT hUnit, HUNIT hItem, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage, const char *pszFile, int nLine)
{
	HUNIT hFound;
	INVGRIDINFO tGrid;
	int nItemX, nItemY;
	BYTE bWidth, bHeight;
	int x, y;

	nItemX = -1;
	nItemY = -1;
	hFound = INVENTORYGetItemAt(ptInventory, nX, nY, &nItemX, &nItemY, nRecord, bPage);
	if (hFound == NULL)
	{
		if (hItem == NULL)
			return;
		ErrorManagerLog("Searching all grids for item...");
		for (bPage = 0; bPage <= 4; bPage++)
		{
			nRecord = UnitGetInvRecordIndex(hUnit, bPage);
			InvTblsGetGrid(nRecord, (struct INVGRIDTXT *)&tGrid);
			for (x = 0; x < tGrid.bRows; x++)
			{
				for (y = 0; y < tGrid.bCols; y++)
				{
					if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] == hItem)
					{
						ErrorManagerLog("Found item on page:%d  row:%d  col:%d  TOU:%d", bPage, x, y, hUnit->eType);
#line 892
						ITEMSGetTypeInvWidthHeight(hFound, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
						INVENTORYClearItemRect(ptInventory, x, y, bWidth, bHeight, bPage, nRecord, dwClient);
						return;
					}
				}
			}
		}
		ErrorManagerLog("Unable to find item in grid, do nothing!");
		return;
	}
#line 904
	ITEMSGetTypeInvWidthHeight(hFound, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	INVENTORYClearItemRect(ptInventory, nItemX, nItemY, bWidth, bHeight, bPage, nRecord, dwClient);
}

void __stdcall INVENTORYRemoveItemAt(PTINVENTORY ptInventory, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage)
{
	HUNIT hItem;
	int nItemX, nItemY;
	BYTE bWidth, bHeight;

	nItemX = -1;
	nItemY = -1;
	hItem = INVENTORYGetItemAt(ptInventory, nX, nY, &nItemX, &nItemY, nRecord, bPage);
#line 932
	D2ASSERT(hItem);
#line 934
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	INVENTORYClearItemRect(ptInventory, nItemX, nItemY, bWidth, bHeight, bPage, nRecord, dwClient);
}

void __stdcall INVENTORYClearGrid(PTINVENTORY ptInventory)
{
	PTLOCINFO ptLocInfo;
	HUNIT *phCell;
	int i;

#line 944
	D2ASSERT(ptInventory);
#line 945
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	phCell = &ptLocInfo->ahGrid[0][0][0];
	memset(phCell, 0, ((int)(sizeof(ptLocInfo->ahGrid) / sizeof(HUNIT))) * sizeof(phCell[0]));
}

static __inline BOOL INVENTORYGetItemSize(HUNIT hItem, BYTE *pbWidth, BYTE *pbHeight)
{
	if (hItem == NULL)
		return FALSE;
#line 1007
	ITEMSGetTypeInvWidthHeight(hItem, pbWidth, pbHeight, D2_THIS_FILE, __LINE__);
	return TRUE;
}

HUNIT __stdcall INVENTORYGetItemAt(PTINVENTORY ptInventory, int nCurrRow, int nCurrCol, int *pnItemX, int *pnItemY, int nRecord, BYTE bPage)
{
	INVGRIDINFO tInvStats;
	HUNIT hCell;
	BYTE bWidth, bHeight;
	int x, y;

	InvTblsGetGrid(nRecord, (struct INVGRIDTXT *)&tInvStats);
	if (!(nCurrRow >= 0 && nCurrRow < tInvStats.bRows && 0 <= nCurrCol && nCurrCol < tInvStats.bCols))
	{
		if (!(nCurrRow >= 0 && nCurrRow < tInvStats.bRows))
			return NULL;
		if (!(nCurrCol >= 0 && nCurrCol < tInvStats.bCols))
			return NULL;
	}
	if (ptInventory)
	{
		D2ASSERT(ptInventory);
#line 991
		D2ASSERT(ptInventory->ptLocInfo);
		for (y = 0; y < tInvStats.bCols; y++)
		{
			for (x = 0; x < tInvStats.bRows; x++)
			{
				if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] == (HUNIT)-1 || ptInventory->ptLocInfo->ahGrid[bPage][y][x] == NULL)
					continue;
				hCell = ptInventory->ptLocInfo->ahGrid[bPage][y][x];
				if (!INVENTORYGetItemSize(hCell, &bWidth, &bHeight))
					continue;
				if (nCurrRow >= x && nCurrRow < x + bWidth && nCurrCol >= y && nCurrCol < y + bHeight)
				{
					*pnItemX = x;
					*pnItemY = y;
					return hCell;
				}
			}
		}
	}
	return NULL;
}

BOOL __stdcall INVENTORYSetLocSlot(PTINVENTORY ptInventory, HUNIT hValue, int nIndex)
{
	PTLOCINFO ptLocInfo;

	if (hValue == NULL)
		return FALSE;
#line 1033
	D2ASSERT(ptInventory);
#line 1034
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	if (ptLocInfo->ahSlot00[nIndex] != NULL)
		return FALSE;
	ptLocInfo->ahSlot00[nIndex] = hValue;
	return TRUE;
}

void __stdcall INVENTORYClearLocSlot(PTINVENTORY ptInventory, int nIndex)
{
	PTLOCINFO ptLocInfo;

#line 1050
	D2ASSERT(ptInventory);
#line 1051
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	ptLocInfo->ahSlot00[nIndex] = NULL;
}

DWORD __stdcall INVENTORYGetEquipField(DWORD dwPlayer, PTINVENTORY ptInventory, DWORD *pdwOut, DWORD dwSlotSel)
{
	DWORD dwClass;
	PTLOCINFO ptLocInfo;
	DWORD dwSlotVal;
	dwClass = (INVENTORYTestCanEquipSlot((HUNIT)dwPlayer, ptInventory) == 2) ? 1 : 0;
#line 1065
	D2ASSERT(ptInventory);
#line 1066
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	if (*pdwOut == 0)
	{
		if (dwSlotSel == 4)
		{
			if (dwClass)
			{
				dwSlotVal = (DWORD)ptLocInfo->ahSlot00[5];
				*pdwOut = dwSlotVal;
				return dwClass;
			}
		}
		else if (dwSlotSel == 5)
		{
			if (dwClass)
			{
				dwClass = (DWORD)ptLocInfo->ahSlot00[4];
				*pdwOut = dwClass;
			}
		}
	}
	return dwClass;
}

BOOL __stdcall INVENTORYTestEquipCompat(PTINVENTORY hInventory, DWORD dwWeaponClass)
{
	PTINVENTORY ptInventory;
	PTLOCINFO ptLocInfo;
	HUNIT hSlot;

#line 1086
	D2ASSERT(hInventory);
	ptInventory = hInventory;
#line 1113
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	hSlot = ptLocInfo->ahSlot00[5];
	if (ITEMSTestEffectsActive(hSlot) != 0 && ITEMSTestTypeWClassEqual(hSlot, dwWeaponClass) != 0)
		return TRUE;
#line 1113
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	hSlot = ptLocInfo->ahSlot00[4];
	if (ITEMSTestEffectsActive(hSlot) != 0 && ITEMSTestTypeWClassEqual(hSlot, dwWeaponClass) != 0)
		return TRUE;
	return FALSE;
}

HUNIT __stdcall INVENTORYGetLocSlot(PTINVENTORY ptInventory, int nIndex)
{
	PTLOCINFO ptLocInfo;

#line 1112
	D2ASSERT(ptInventory);
#line 1113
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	return ptLocInfo->ahSlot00[nIndex];
}

static PTLOCINFO INVENTORYGetLocInfoChecked(PTINVENTORY ptInventory)
{
#line 1113
	D2ASSERT(ptInventory->ptLocInfo);
	return ptInventory->ptLocInfo;
}

static HUNIT INVENTORYScanAcceptedSlot(PTINVENTORY ptInventory)
{
	PTLOCINFO ptLocInfo;
	HUNIT hSlot;
	PTINVLISTNODE hFound;
	int i;

#line 1124
	D2ASSERT(ptInventory->ptLocInfo);
	for (i = 0; i < (int)arrsize(ptInventory->ptLocInfo->ahSlot00); i++)
	{
		ptLocInfo = ptInventory->ptLocInfo;
		hSlot = ptLocInfo->ahSlot00[i];
		if (hSlot == NULL)
			continue;
		hFound = INVENTORYListFindNode(ptInventory, hSlot);
		if (hFound == NULL)
			continue;
		if (INVENTORYNodeGetAccepted(hFound) == 0)
			continue;
		return hSlot;
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindEquippedMatch(PTINVENTORY ptInventory)
{
	HUNIT hSlot;
	PTINVLISTNODE hFound;
	int i;

#line 1123
	D2ASSERT(ptInventory);
	D2ASSERT(ptInventory->ptLocInfo);
	for (i = 0; i < (int)arrsize(ptInventory->ptLocInfo->ahSlot00); i++)
	{
		hSlot = ptInventory->ptLocInfo->ahSlot00[i];
		if (hSlot == NULL)
			continue;
		hFound = INVENTORYListFindNode(ptInventory, hSlot);
		if (hFound == NULL)
			continue;
		if (INVENTORYNodeGetAccepted(hFound) == 0)
			continue;
		return hSlot;
	}
	return NULL;
}

HUNIT __stdcall INVENTORYGetBodyLocItem(PTINVENTORY ptInventory, int nLoc)
{
	HUNIT hFound;
	HUNIT hAccepted;
	int nClass;
	int i;

	hFound = NULL;
#line 1147
	D2ASSERT(ptInventory);
#line 1148
	D2ASSERT(ptInventory->ptLocInfo);
	hAccepted = INVENTORYScanAcceptedSlot(ptInventory);
	for (i = 0; i < (int)arrsize(ptInventory->ptLocInfo->ahSlot00); i++)
	{
		if (ptInventory->ptLocInfo->ahSlot00[i] == NULL)
			continue;
		nClass = ITEMSGetWClassIndex(ptInventory->ptLocInfo->ahSlot00[i]);
		if (nClass == 2 || nClass == 3)
		{
			if (nLoc == 6)
			{
				if (ptInventory->ptLocInfo->ahSlot00[i] != hAccepted)
				{
					hFound = ptInventory->ptLocInfo->ahSlot00[i];
					break;
				}
			}
			else if (nLoc == 5)
			{
				if (ptInventory->ptLocInfo->ahSlot00[i] == hAccepted)
				{
					hFound = ptInventory->ptLocInfo->ahSlot00[i];
					break;
				}
			}
		}
		else if ((int)ITEMSGetTypeComponent(ptInventory->ptLocInfo->ahSlot00[i]) == nLoc)
		{
			hFound = ptInventory->ptLocInfo->ahSlot00[i];
			break;
		}
	}
	return hFound;
}

int __stdcall INVENTORYFindSlotIndex(PTINVENTORY ptInventory, HUNIT hItem)
{
	PTLOCINFO ptLocInfo;
	int i;

#line 1183
	D2ASSERT(hItem);
#line 1185
	D2ASSERT(ptInventory);
#line 1186
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	for (i = 0; i < (int)arrsize(ptLocInfo->ahSlot00); i++)
	{
		if (ptLocInfo->ahSlot00[i] == hItem)
			break;
	}
	return i;
}

void __stdcall INVENTORYSetCursorItem(PTINVENTORY ptInventory, DWORD dwValue)
{
#line 1203
	D2ASSERT(ptInventory);
	ptInventory->dwCursorItem = dwValue;
}

DWORD __stdcall INVENTORYGetCursorItem(PTINVENTORY ptInventory)
{
#line 1214
	D2ASSERT(ptInventory);
	return ptInventory->dwCursorItem;
}

HUNIT __stdcall INVENTORYFindGridStack(PTINVENTORY ptInventory, DWORD dwWantedKind, HUNIT hExclude)
{
	struct INVFREECHAINA *ptNode;
	BOOL fPastExclude;
	int nLevel, nMaxLevel;

	fPastExclude = FALSE;
#line 1228
	D2ASSERT(ptInventory);
	ptNode = ptInventory->ptFirstItemNode;
	while (ptNode != NULL)
	{
		if (hExclude == NULL)
		{
			fPastExclude = TRUE;
		}
		else if (ptNode->hItem == hExclude)
		{
			ptNode = ptNode->ptNext;
			fPastExclude = TRUE;
		}
		if (ptNode == NULL)
			return NULL;
		if (ptNode->dwCategory == 1 && fPastExclude)
		{
#line 1240
			if (ITEMSGetTypeDebug(ptNode->hItem, D2_THIS_FILE, __LINE__) == dwWantedKind)
			{
				if (StatsUnitGetValue(ptNode->hItem, 70) < (int)ITEMSGetTypeMaxStack(ptNode->hItem))
				{
					if (!ITEMSDataGetPage(ptNode->hItem))
						return ptNode->hItem;
				}
			}
		}
		ptNode = ptNode->ptNext;
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindEquippedStack(PTINVENTORY ptInventory, DWORD dwWantedKind, HUNIT hExclude)
{
	struct INVFREECHAINA *ptNode;
	BOOL fPastExclude;
	int nLevel, nMaxLevel;

	fPastExclude = FALSE;
#line 1260
	D2ASSERT(ptInventory);
	ptNode = ptInventory->ptFirstItemNode;
	while (ptNode != NULL)
	{
		if (hExclude == NULL)
		{
			fPastExclude = TRUE;
		}
		else if (ptNode->hItem == hExclude)
		{
			ptNode = ptNode->ptNext;
			fPastExclude = TRUE;
		}
		if (ptNode == NULL)
			return NULL;
		if (ptNode->dwCategory == 3 && fPastExclude)
		{
#line 1272
			if (ITEMSGetTypeDebug(ptNode->hItem, D2_THIS_FILE, __LINE__) == dwWantedKind)
			{
				if (StatsUnitGetValue(ptNode->hItem, 70) < (int)ITEMSGetTypeMaxStack(ptNode->hItem))
					return ptNode->hItem;
			}
		}
		ptNode = ptNode->ptNext;
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindGridBook(PTINVENTORY ptInventory, HUNIT hItem2, HUNIT hExclude)
{
	struct INVFREECHAINA *ptNode;
	BOOL fPastExclude;
	DWORD dwGot;
	int nLevel, nMaxLevel;

	fPastExclude = FALSE;
#line 1291
	D2ASSERT(ptInventory);
	ptNode = ptInventory->ptFirstItemNode;
	while (ptNode != NULL)
	{
		if (hExclude == NULL)
		{
			fPastExclude = TRUE;
		}
		else if (ptNode->hItem == hExclude)
		{
			ptNode = ptNode->ptNext;
			fPastExclude = TRUE;
		}
		if (ptNode == NULL)
			return NULL;
		if (ptNode->dwCategory == 1 && fPastExclude)
		{
#line 1303
			if (ITEMSGetTypeDebug(ptNode->hItem, D2_THIS_FILE, __LINE__) == 18)
			{

				if (ITEMSDataGetMagicSuffixAt(ptNode->hItem, 0) == ITEMSDataGetMagicSuffixAt(hItem2, 0))
				{
					if (StatsUnitGetValue(ptNode->hItem, 70) < (int)ITEMSGetTypeMaxStack(ptNode->hItem))
					{
						if (!ITEMSDataGetPage(ptNode->hItem))
							return ptNode->hItem;
					}
				}
			}
		}
		ptNode = ptNode->ptNext;
	}
	return NULL;
}

int __stdcall INVENTORYCountFreeCells(HUNIT hUnit)
{
	PTINVENTORY ptInventory;
	INVGRIDINFO tGrid;
	int nFree;
	int x, y;

	ptInventory = (PTINVENTORY)hUnit->ptInventory;
#line 1322
	D2ASSERT(ptInventory);
#line 1323
	D2ASSERT(ptInventory->ptLocInfo);
	nFree = 0;
	DWORD dwRecord = UnitGetInvRecordIndex(hUnit, 0);
	InvTblsGetGrid(dwRecord, (struct INVGRIDTXT *)&tGrid);
	for (x = 0; x < tGrid.bRows; x++)
	{
		for (y = 0; y < tGrid.bCols; y++)
		{
			if (ptInventory->ptLocInfo->ahGrid[0][y][x] == NULL)
				nFree++;
		}
	}
	return nFree;
}

static void INVENTORYSetBeltSlot(PTINVENTORY ptInventory, HUNIT hItem, int nSlot)
{
#line 1352
	D2ASSERT(ptInventory);
#line 1353
	D2ASSERT(ptInventory->ptLocInfo);
	UnitSetX(hItem, (DWORD)nSlot);
	ptInventory->ptLocInfo->ahSlot[nSlot] = hItem;
}

BOOL __stdcall INVENTORYPlaceBeltItem(PTINVENTORY ptInventory, HUNIT hItem, int nSlot)
{
	BYTE bWidth, bHeight;

	if (hItem == NULL || nSlot == -1)
		return FALSE;
#line 1371
	D2ASSERT(ptInventory);
#line 1372
	D2ASSERT(ptInventory->ptLocInfo);
	if (!ITEMSGetTypeBelt(hItem))
		return FALSE;
#line 1377
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (ptInventory->ptLocInfo->ahSlot[nSlot] != NULL)
		return FALSE;
	if (bWidth != 1 || bHeight != 1)
		return FALSE;
	if (!ITEMSGetTypeBelt(hItem))
		return FALSE;
	INVENTORYSetBeltSlot(ptInventory, hItem, nSlot);
	return TRUE;
}

void __stdcall INVENTORYClearBeltSlot(PTINVENTORY ptInventory, int nSlot)
{
#line 1394
	D2ASSERT(ptInventory);
#line 1395
	D2ASSERT(ptInventory->ptLocInfo);
	ptInventory->ptLocInfo->ahSlot[nSlot] = NULL;
}

DWORD __stdcall INVENTORYTestItemFits(PTINVENTORY ptInventory, HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;
	int i;

	if (ptInventory == NULL)
		return FALSE;
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
	if (ptStats->code == 543388521 || ptStats->code == 543388532)
		return FALSE;
#line 1429
	D2ASSERT(ptInventory->ptLocInfo);
	for (i = 0; i < 4; i++)
	{
		if (ptInventory->ptLocInfo->ahSlot[i] != NULL && ITEMSTestTypeGroupMatch(hItem, ptInventory->ptLocInfo->ahSlot[i]))
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall INVENTORYFindBeltSlot(PTINVENTORY ptInventory, HUNIT hItem, int *pnSlot)
{
	BYTE bWidth, bHeight;
	HUNIT hBelt;
	int nBelt;
	BELTSTXT tBelt;
	PTITEMSTXT ptItemStats;
	int i, j;

	if (hItem == NULL ? TRUE : *pnSlot == -1)
		return FALSE;
#line 1461
	D2ASSERT(ptInventory);
#line 1462
	D2ASSERT(ptInventory->ptLocInfo);
#line 1464
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth != 1 || bHeight != 1)
		return FALSE;
	hBelt = INVENTORYGetLocInfoChecked(ptInventory)->ahSlot00[8];
	nBelt = 2;
	if (hBelt != NULL)
		nBelt = (int)UnitGetItemCodeValue(hBelt);
	BeltTblsGetBelt(nBelt, &tBelt);
	for (i = 0; i < 4; i++)
	{
		if (ptInventory->ptLocInfo->ahSlot[i] == NULL)
			continue;
		if (!ITEMSTestTypeGroupMatch(hItem, ptInventory->ptLocInfo->ahSlot[i]))
			continue;
		for (j = i; j < tBelt.numboxes; j += 4)
		{
			if (ptInventory->ptLocInfo->ahSlot[j] == NULL)
			{
				*pnSlot = j;
				return TRUE;
			}
		}
	}
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats == NULL || ptItemStats->autobelt == 0)
		return FALSE;
	for (i = 0; i < 4; i++)
	{
		if (ptInventory->ptLocInfo->ahSlot[i] == NULL)
		{
			*pnSlot = i;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __stdcall INVENTORYAddBeltItem(PTINVENTORY ptInventory, HUNIT hItem)
{
	int nSlot;

	if (hItem == NULL)
		return FALSE;
	if (!ITEMSGetTypeBelt(hItem))
		return FALSE;
	nSlot = 0;
	if (!INVENTORYFindBeltSlot(ptInventory, hItem, &nSlot))
		return FALSE;
	INVENTORYSetBeltSlot(ptInventory, hItem, nSlot);
	return TRUE;
}

HUNIT __stdcall INVENTORYGetBeltSlot(PTINVENTORY ptInventory, int nSlot)
{
	HUNIT hSlot;

	if (!(ptInventory == NULL)) {
#line 1554
		D2ASSERT(ptInventory->ptLocInfo);
		hSlot = ptInventory->ptLocInfo->ahSlot[nSlot];
		return (hSlot != (HUNIT)-1) ? hSlot : NULL; }
	return NULL;
}

BOOL __stdcall INVENTORYGetBeltSlotFor(PTINVENTORY ptInventory, HUNIT hItem, int nSlot, HUNIT *phItem)
{
	PTITEMSTXT ptItemStats;
	BYTE bWidth, bHeight;

	if (hItem == NULL || nSlot == -1)
		return FALSE;
#line 1578
	D2ASSERT(ptInventory);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats->useable != 1 || ptItemStats->belt != 1)
		return FALSE;
#line 1587
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth != 1 || bHeight != 1)
		return FALSE;
	*phItem = INVENTORYGetBeltSlot(ptInventory, nSlot);
	return TRUE;
}

BOOL __stdcall INVENTORYFindShieldInHands(PTINVENTORY ptInventory, HUNIT *phItem)
{
	HUNIT hSlot;

#line 1601
	D2ASSERT(ptInventory);
	if (phItem != NULL)
		*phItem = NULL;
	hSlot = INVENTORYGetLocInfoChecked(ptInventory)->ahSlot00[4];
	if (ITEMSTestEffectsActive(hSlot) && ITEMSIsA(hSlot, 51))
	{
		if (phItem != NULL)
			*phItem = hSlot;
		return TRUE;
	}
	hSlot = INVENTORYGetLocInfoChecked(ptInventory)->ahSlot00[5];
	if (ITEMSTestEffectsActive(hSlot) && ITEMSIsA(hSlot, 51))
	{
		if (phItem != NULL)
			*phItem = hSlot;
		return TRUE;
	}
	return FALSE;
}

BOOL __stdcall INVENTORYGetWeapon(PTINVENTORY ptInventory, HUNIT *phItem, int *pnLoc, BOOL *pfPrimaryWeapon)
{
	HUNIT hAccepted;
	HUNIT hSlot;

#line 1635
	D2ASSERT(ptInventory);
	*pfPrimaryWeapon = FALSE;
	hAccepted = INVENTORYScanAcceptedSlot(ptInventory);
	hSlot = INVENTORYGetLocInfoChecked(ptInventory)->ahSlot00[4];
	if (ITEMSTestEffectsActive(hSlot))
	{
#line 1644
		ITEMSGetType(hSlot);
		if (ITEMSIsA(hSlot, 45))
		{
			*phItem = hSlot;
			*pnLoc = 4;
			if (hSlot == hAccepted)
				*pfPrimaryWeapon = TRUE;
			return TRUE;
		}
	}
	hSlot = INVENTORYGetLocInfoChecked(ptInventory)->ahSlot00[5];
	if (ITEMSTestEffectsActive(hSlot))
	{
#line 1660
		ITEMSGetType(hSlot);
		if (ITEMSIsA(hSlot, 45))
		{
			*phItem = hSlot;
			*pnLoc = 5;
			if (hSlot == hAccepted)
				*pfPrimaryWeapon = TRUE;
			return TRUE;
		}
	}
	*phItem = NULL;
	return FALSE;
}

BOOL __stdcall INVENTORYTestTorsoArmorWorn(PTINVENTORY ptInventory)
{
	HUNIT hSlot;

#line 1683
	D2ASSERT(ptInventory);
	hSlot = INVENTORYGetLocInfoChecked(ptInventory)->ahSlot00[3];
#line 1687
	if (hSlot != NULL && ITEMSGetType(hSlot) == 3)
		return TRUE;
	return FALSE;
}

BOOL __stdcall INVENTORYTestSlotFits(PTINVENTORY ptInventory, DWORD dwItem, int nSlotIndex, DWORD dwRecord)
{
	HUNIT hSlotItem;
	DWORD dwScratch1, dwScratch2;

#line 1112
	D2ASSERT(ptInventory);
#line 1113
	D2ASSERT(ptInventory->ptLocInfo);
	hSlotItem = ptInventory->ptLocInfo->ahSlot00[nSlotIndex];
	if (!(hSlotItem == NULL)) {
		if (dwItem == 0)
			return FALSE;
		return (BOOL)(INVENTORYFindFreeSpace(ptInventory, hSlotItem, dwRecord, (int *)&dwScratch2, (int *)&dwScratch1, 0) != 0); }
	return FALSE;
}

void * __stdcall INVENTORYGetCategoryListHead(PTINVENTORY ptInventory)
{
#line 1721
	D2ASSERT(ptInventory);
	return ptInventory->ptFirstItemNode;
}

void * __stdcall INVENTORYGetCategoryListHeadAlt(PTINVENTORY ptInventory)
{
#line 1731
	D2ASSERT(ptInventory);
	return ptInventory->ptFirstItemNode;
}

void __stdcall INVENTORYClearCategoryList(PTINVENTORY ptInventory)
{
	struct INVFREECHAINA *ptNode, *ptNext;

#line 1741
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstItemNode; ptNode != NULL; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 1745
		D2FREEPOOL(ptInventory->pPool, ptNode);
	}
	ptInventory->ptFirstItemNode = NULL;
	ptInventory->ptLastItemNode = NULL;
}

void * __stdcall INVENTORYGetDeltaListHead(PTINVENTORY ptInventory)
{
#line 1758
	D2ASSERT(ptInventory);
	return ptInventory->ptFirstDeltaNode;
}

void __stdcall INVENTORYClearDeltaList(PTINVENTORY ptInventory)
{
	struct INVFREECHAINB *ptNode, *ptNext;

#line 1768
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstDeltaNode; ptNode != NULL; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 1772
		D2FREEPOOL(ptInventory->pPool, ptNode);
	}
	ptInventory->ptFirstDeltaNode = NULL;
	ptInventory->ptLastDeltaNode = NULL;
}

BOOL __stdcall INVENTORYTestHasDeltaKey(PTINVENTORY ptInventory, DWORD dwItemId)
{
	struct INVFREECHAINB *ptNode;

#line 1786
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstDeltaNode; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwItemId == dwItemId)
			return TRUE;
	}
	return FALSE;
}

void __stdcall INVENTORYAddDeltaNode(PTINVENTORY ptInventory, HUNIT hItem)
{
	struct INVFREECHAINB *ptNode;
	struct INVFREECHAINB *ptInvDeltaNode;
	struct INVFREECHAINB *ptOldHead, *ptOldTail;
	DWORD dwItemId;

	if (hItem == NULL)
		return;
	dwItemId = hItem->dwId;
#line 1786
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstDeltaNode; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwItemId == dwItemId)
			return;
	}
	ptOldTail = ptInventory->ptLastDeltaNode;
#line 1820
	ptInvDeltaNode = (struct INVFREECHAINB *)D2ALLOCPOOL(ptInventory->pPool, sizeof(struct INVFREECHAINB));
#line 1821
	D2ASSERT(ptInvDeltaNode);
	memset(ptInvDeltaNode, 0, sizeof(struct INVFREECHAINB));
	ptInvDeltaNode->dwItemId = hItem->dwId;
	ptInvDeltaNode->ptNext = NULL;
	ptOldHead = ptInventory->ptFirstDeltaNode;
	ptInventory->ptLastDeltaNode = ptInvDeltaNode;
	if (ptOldHead == NULL)
		ptInventory->ptFirstDeltaNode = ptInvDeltaNode;
	else
		ptOldTail->ptNext = ptInvDeltaNode;
}

DWORD __stdcall INVENTORYGetCategoryListCount(PTINVENTORY ptInventory)
{
#line 1839
	D2ASSERT(ptInventory);
	return ptInventory->nEntries;
}

HUNIT __stdcall INVENTORYFindGridItemByType(PTINVENTORY ptInventory, DWORD dwItemType, HUNIT hExclude)
{
	struct INVFREECHAINA *ptNode;
	BOOL fPastExclude;

	fPastExclude = FALSE;
#line 1853
	D2ASSERT(ptInventory);
	ptNode = ptInventory->ptFirstItemNode;
	while (ptNode != NULL)
	{
		if (hExclude == NULL)
		{
			fPastExclude = TRUE;
		}
		else if (ptNode->hItem == hExclude)
		{
			ptNode = ptNode->ptNext;
			fPastExclude = TRUE;
		}
		if (ptNode == NULL)
			return NULL;
		if (ptNode->dwCategory == 1 && fPastExclude)
		{
#line 1865
			if (ITEMSGetType(ptNode->hItem) == dwItemType && ITEMSDataGetPage(ptNode->hItem) == 0)
				return ptNode->hItem;
		}
		ptNode = ptNode->ptNext;
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindEquippedByType(PTINVENTORY ptInventory, DWORD dwItemType, HUNIT hExclude)
{
	struct INVFREECHAINA *ptNode;
	BOOL fPastExclude;

	fPastExclude = FALSE;
#line 1885
	D2ASSERT(ptInventory);
	ptNode = ptInventory->ptFirstItemNode;
	while (ptNode != NULL)
	{
		if (hExclude == NULL)
		{
			fPastExclude = TRUE;
		}
		else if (ptNode->hItem == hExclude)
		{
			ptNode = ptNode->ptNext;
			fPastExclude = TRUE;
		}
		if (ptNode == NULL)
			return NULL;
		if (ptNode->dwCategory == 3 && fPastExclude)
		{
#line 1897
			if (ITEMSGetType(ptNode->hItem) == dwItemType)
				return ptNode->hItem;
		}
		ptNode = ptNode->ptNext;
	}
	return NULL;
}

HUNIT __stdcall INVENTORYFindEquippedByCode(PTINVENTORY ptInventory, DWORD dwCode, HUNIT hExclude)
{
	struct INVFREECHAINA *ptNode;
	BOOL fPastExclude;
	DWORD ptStats;
	DWORD dwOutVal;

	fPastExclude = FALSE;
#line 1917
	D2ASSERT(ptInventory);
	ptNode = ptInventory->ptFirstItemNode;
	while (ptNode != NULL)
	{
		if (hExclude == NULL)
		{
			fPastExclude = TRUE;
		}
		else if (ptNode->hItem == hExclude)
		{
			ptNode = ptNode->ptNext;
			fPastExclude = TRUE;
		}
		if (ptNode == NULL)
			return NULL;
		if (ptNode->dwCategory == 3 && fPastExclude)
		{
			ptStats = (DWORD)ItemTblsFindItemByCode(dwCode, (int *)&dwOutVal);
#line 1931
			D2ASSERT(ptStats);
			if (ptNode->hItem->dwClassId == dwOutVal)
				return ptNode->hItem;
		}
		ptNode = ptNode->ptNext;
	}
	return NULL;
}

DWORD __stdcall INVENTORYCountEquippedSetItems(PTINVENTORY ptInventory, DWORD dwSetRow)
{
	struct INVFREECHAINA *ptNode;
	DWORD dwCount;

	dwCount = 0;
#line 1951
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstItemNode; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwCategory == 3 && ITEMSDataGetModType(ptNode->hItem) == 5 && ITEMSDataGetUniqueOrSetRow(ptNode->hItem) == dwSetRow)
			dwCount++;
	}
	return dwCount;
}

void __stdcall INVENTORYOfferAddDelta(PTINVENTORY hInventory, HUNIT hAddItem)
{
	PTINVLISTNODE hInvList;
	PTINVLISTNODE hFoundSlotNode;
	HUNIT hSlotItem;

#line 1973
	D2ASSERT(hInventory);
#line 1974
	D2ASSERT(hAddItem);
	if (ITEMSIsA(hAddItem, 45) == 0)
		return;
	hInvList = INVENTORYListFindNode(hInventory, hAddItem);
	if (hInventory == NULL || hAddItem == NULL || hInvList == NULL)
	{
		return;
	}
#line 1985
	D2ASSERT(hInvList);
	if (ITEMSTestEffectsActive(hAddItem) != 0)
	{
		hSlotItem = INVENTORYScanAcceptedSlot(hInventory);
		if (hSlotItem == NULL)
		{
			INVENTORYNodeSetAcceptedIfWeapon(hInvList, 1);
			return;
		}
#line 1999
		if (ITEMSGetType(hSlotItem) == 38)
		{
			INVENTORYNodeSetAcceptedIfWeapon(hInvList, 1);
			hFoundSlotNode = INVENTORYListFindNode(hInventory, hSlotItem);
			INVENTORYNodeSetAcceptedIfWeapon(hFoundSlotNode, 0);
			return;
		}
	}
	INVENTORYNodeSetAcceptedIfWeapon(hInvList, 0);
}

void __stdcall INVENTORYOfferRemoveDelta(PTINVENTORY hInventory, HUNIT hRemoveItem)
{
	PTINVLISTNODE hInvList;
	PTLOCINFO ptLocInfo;
	HUNIT hSlotItem;
	HUNIT hBrokeOnItem;
	int nCategory;

#line 2025
	D2ASSERT(hInventory);
#line 2026
	D2ASSERT(hRemoveItem);
	if (!(ITEMSIsA(hRemoveItem, 45) == 0))
	{
		hInvList = INVENTORYListFindNode(hInventory, hRemoveItem);
		if (hInvList == NULL)
			return;
		hBrokeOnItem = INVENTORYScanAcceptedSlot(hInventory);
		if (hRemoveItem == hBrokeOnItem)
			INVENTORYNodeSetAcceptedIfWeapon(hInvList, 0);
		hSlotItem = NULL;
		nCategory = ITEMSGetCategory(hRemoveItem);
		if (nCategory == 4)
		{
			ptLocInfo = INVENTORYGetLocInfoChecked(hInventory);
			hSlotItem = ptLocInfo->ahSlot00[5];
		}
		else if (nCategory == 5)
		{
			ptLocInfo = INVENTORYGetLocInfoChecked(hInventory);
			hSlotItem = ptLocInfo->ahSlot00[4]; }
		if (ITEMSTestEffectsActive(hSlotItem) == 0)
			return;
		hInvList = INVENTORYListFindNode(hInventory, hSlotItem);
#line 2055
		D2ASSERT(hInvList);
		INVENTORYNodeSetAcceptedIfWeapon(hInvList, 1); }
}

int __stdcall INVENTORYTestCanEquipSlot(HUNIT hPlayer, PTINVENTORY ptInventory)
{
	HUNIT hSlot5, hSlot4;

#line 1112
	D2ASSERT(ptInventory);
#line 1113
	D2ASSERT(ptInventory->ptLocInfo);
	hSlot5 = ptInventory->ptLocInfo->ahSlot00[5];
	hSlot4 = ptInventory->ptLocInfo->ahSlot00[4];
	if (hSlot5 != NULL)
	{
		if (hSlot4 != NULL)
		{
			if (ITEMSTestOneOrTwoHanded(hPlayer, hSlot5) || ITEMSTestOneOrTwoHanded(hPlayer, hSlot4))
				return 1;
		}
		else
		{
			if (ITEMSGetTypeTwoHanded(hSlot5) != 0)
				return 2;
			if (ITEMSTestOneOrTwoHanded(hPlayer, hSlot5))
				return 2;
		}
	}
	else if (hSlot4 != NULL)
	{
		if (ITEMSGetTypeTwoHanded(hSlot4) != 0)
			return 2;
		if (ITEMSTestOneOrTwoHanded(hPlayer, hSlot4))
			return 2;
	}
	return -1;
}

void __stdcall INVENTORYSetOwnerId(PTINVENTORY ptInventory, DWORD dwValue)
{
#line 2112
	D2ASSERT(ptInventory);
	ptInventory->dwOwnerId = dwValue;
}

DWORD __stdcall INVENTORYGetOwnerId(PTINVENTORY ptInventory)
{
#line 2122
	D2ASSERT(ptInventory);
	return ptInventory->dwOwnerId;
}

void __stdcall INVENTORYAppendTrackedNode(PTINVENTORY ptInventory, DWORD dwKey, DWORD dwHire, DWORD dwKind)
{
	struct INVFREECHAINC *ptNewNode;
	struct INVFREECHAINC *ptOldHead, *ptOldTail;

#line 2132
	D2ASSERT(ptInventory);
	ptOldTail = ptInventory->ptLastTrackedNode;
#line 2134
	ptNewNode = (struct INVFREECHAINC *)D2ALLOCPOOL(ptInventory->pPool, sizeof(struct INVFREECHAINC));
#line 2135
	D2ASSERT(ptNewNode);
	memset(ptNewNode, 0, sizeof(struct INVFREECHAINC));
	ptNewNode->dwKind = dwKind;
	ptNewNode->dwKey = dwKey;
	ptNewNode->dwHire = dwHire;
	ptNewNode->ptNext = NULL;
	ptInventory->ptLastTrackedNode = ptNewNode;
	if (ptInventory->ptFirstTrackedNode == NULL)
		ptInventory->ptFirstTrackedNode = ptNewNode;
	else
		ptOldTail->ptNext = ptNewNode;
	if (ptNewNode->dwKind != 0)
		ptInventory->dwNumCorpses++;
}

BOOL __stdcall INVENTORYRemoveTrackedNode(PTINVENTORY ptInventory, DWORD dwKey, DWORD dwKind)
{
	struct INVFREECHAINC *ptNode, *ptPrev, *ptNext;

#line 2162
	D2ASSERT(ptInventory);
	ptPrev = NULL;
	for (ptNode = ptInventory->ptFirstTrackedNode; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwKey == dwKey && ptNode->dwKind == dwKind)
		{
			ptNext = ptNode->ptNext;
			if (ptPrev == NULL)
			{
				ptInventory->ptFirstTrackedNode = ptNext;
				if (ptNext == NULL)
					ptInventory->ptLastTrackedNode = ptNext;
			}
			else
			{
				ptPrev->ptNext = ptNext;
				if (ptNext == NULL)
					ptInventory->ptLastTrackedNode = ptPrev; }
			if (ptNode->dwKind != 0)
				ptInventory->dwNumCorpses--;
#line 2189
			D2FREEPOOL(ptInventory->pPool, ptNode);
			return TRUE;
		}
		ptPrev = ptNode;
	}
	return FALSE;
}

void * __stdcall INVENTORYGetTrackedListHead(PTINVENTORY ptInventory)
{
#line 2205
	D2ASSERT(ptInventory);
	return ptInventory->ptFirstTrackedNode;
}

void __stdcall INVENTORYFreeTrackedList(PTINVENTORY ptInventory)
{
	struct INVFREECHAINC *ptNode;
	struct INVFREECHAINC *ptNext;

#line 2215
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstTrackedNode; ptNode != NULL; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 2219
		D2FREEPOOL(ptInventory->pPool, ptNode);
	}
	ptInventory->ptFirstTrackedNode = NULL;
	ptInventory->ptLastTrackedNode = NULL;
}

DWORD __stdcall INVENTORYGetTrackedListCount(PTINVENTORY ptInventory)
{
#line 2232
	D2ASSERT(ptInventory);
	return ptInventory->dwNumCorpses;
}

static DWORD sgadwItemGfxCodes[283] =
{
	0, 544500076, 543450477, 544831080, 544235875, 544238451, 544042088, 543975526,
	544041063, 544109155, 543912813, 543518819, 543911011, 543321970, 543782257, 543253868,
	543255656, 544568435, 543649394, 543974259, 544106595, 544436834, 543977587, 544500848,
	543452262, 543716455, 543978854, 543389026, 543650412, 544500075, 544698228, 543975276,
	543975277, 543975272, 544498284, 544498285, 544498280, 543973996, 543973997, 543973992,
	544041058, 543716194, 543912051, 543452791, 544110457, 544110434, 543321187, 544760168,
	543454067, 544039795, 543383917, 543520865, 543386726, 543454060, 543255654, 544040040,
	544041079, 544436835, 544435302, 543977575, 544436327, 543977583, 544436335, 544368484,
	540226404, 540226407, 544368996, 544629098, 544631911, 543975792, 544042083, 543454055,
	544370803, 543781492, 543910256, 544370803, 544694899, 544694892, 543318643, 543318636,
	544502643, 544502636, 544502627, 544502626, 544760172, 544826227, 544762215, 544765026,
	543973736, 544563565, 544760176, 543973736, 543324264, 543324268, 544760180, 543387763,
	544367219, 544502637, 544236403, 544043111, 544043119, 543583092, 543452258, 543454050,
	544699234, 544434226, 544109154, 544694888, 544694883, 543324019, 543324012, 544502647,
	544760162, 544366946, 544760167, 543324274, 543324269, 544498298, 544366945, 544240748,
	543976819, 544437351, 544633185, 544633187, 543974006, 543974004, 543975286, 543975284,
	544498294, 544498292, 543321190, 543780973, 543973730, 543647084, 544500849, 544760114,
	544760183, 544110439, 543255911, 543454071, 544434535, 543452258, 543583074, 544240499,
	544240500, 543518835, 544567158, 543388535, 543781483, 544501875, 543388519, 544240503,
	544502632, 543585133, 543712872, 543254585, 544760121, 543240761, 544238905, 543258425,
	543255609, 543253049, 544498233, 543254329, 543778617, 544110393, 544700729, 544694841,
	544696121, 543974201, 543388473, 544436537, 544438073, 544240441, 543255865, 544501049,
	543974969, 543717177, 540634425, 544040761, 544437049, 544043833, 543322937, 543385145,
	544367417, 544432697, 544435257, 543455033, 543699513, 544039737, 544433977, 540631609,
	543319609, 543450937, 543646777, 543777849, 544369465, 543973945, 543913017, 543257657,
	543908409, 540566073, 543255097, 543780921, 540635961, 543975225, 544437305, 544371513,
	544371769, 544367161, 544502585, 540635193, 540500537, 544175673, 540570425, 543256633,
	540633145, 543389497, 544437048, 544435256, 544432952, 544432696, 544438072, 543322936,
	543320120, 543321144, 543318840, 540570424, 540568632, 544699192, 544697400, 544762936,
	544763192, 544761912, 544764472, 544235896, 544238456, 544042104, 543975544, 544041080,
	544109176, 543912824, 543782264, 543253880, 543255672, 544568440, 543649400, 543974264,
	544106616, 544436856, 543977592, 544500856, 543452280, 543716472, 543978872, 544366968,
	544240760, 543389048, 543976824, 543650424, 544500088, 544698232, 544437368, 543648888,
	543651448, 543649144, 543650936, 543647864, 543321208, 543323768, 543321464, 543323256,
	543320184, 543321210, 543323770, 543321466, 543323258, 543320186, 540633208, 543716216,
	543912056, 540108401, 540173937
};
static DWORD sgdwItemGfxCodeCount = 283;

static void __fastcall INVENTORYWriteSaveHeaderWeapon(HUNIT hUnit, PTSAVEHEADER ptSaveHeader, HUNIT hItem);

static void INVENTORYGetItemArmTypes(HUNIT hItem, BYTE *pbArmTypes)
{
	PTITEMSTXT ptStats;
	BYTE *pbSrc;
	int i;

	if (hItem != NULL)
	{
		ptStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 2583
		D2ASSERT(ptStats);
		pbSrc = &ptStats->rArm;
		for (i = 0; i < 6; i++)
			pbArmTypes[i] = pbSrc[i];
	}
	else
	{
		for (i = 0; i < 6; i++)
			pbArmTypes[i] = 0;
	}
}

static void INVENTORYWriteSaveHeaderBodyItem(HUNIT hUnit, PTSAVEHEADER ptSaveHeader, HUNIT hItem)
{
	PTINVENTORY ptInventory;
	HUNIT hLoc5, hLoc6;
	PTITEMSTXT ptItemStats;
	BYTE bSlot;
	DWORD dwCode;
	DWORD dwIndex;
	DWORD i;
	BYTE *pbByte;

	ptInventory = (PTINVENTORY)hUnit->ptInventory;
	hLoc5 = INVENTORYGetBodyLocItem(ptInventory, 5);
	hLoc6 = INVENTORYGetBodyLocItem(ptInventory, 6);
	dwCode = hItem->dwClassId;
	ptItemStats = ItemTblsGetItemStats(dwCode);
#line 2800
	D2ASSERT(ptItemStats);
	bSlot = ITEMSGetTypeComponent(hItem);
	dwCode = (ptItemStats->alternategfx != 0) ? ptItemStats->alternategfx : ptItemStats->code;
	dwIndex = 0;
	for (i = 1; i < sgdwItemGfxCodeCount; i++)
	{
		if (sgadwItemGfxCodes[i] == dwCode)
		{
			dwIndex = i;
			break;
		}
	}
	if (!dwIndex)
	{
#line 2818
		D2ASSERT(0);
	}
	if (hItem == hLoc5)
		bSlot = 5;
	else if (hItem == hLoc6)
		bSlot = 6;
	else if (bSlot >= 16)
		return;
	ptSaveHeader->abComponentGfx[bSlot] = (BYTE)dwIndex;
	INVENTORYWriteSaveHeaderWeapon(hUnit, ptSaveHeader, hItem);
	pbByte = &ptSaveHeader->abComponentColors[bSlot];
	if (ITEMSGetColorTransform(hUnit, hItem, pbByte, 0) == NULL)
		*pbByte = 255;
	else
		(*pbByte)++;
}

void __stdcall INVENTORYWriteSaveHeaderItems(HUNIT hUnit, PTSAVEHEADER ptSaveHeader)
{
	PTINVLISTNODE ptNode;
	HUNIT hItem;
	PTITEMSTXT ptItemStats;
	BYTE bCategory;
	BYTE abArmTypes[6];
	DWORD i;
	int nArmType;
	PTTOKENTXT ptArmType;
	DWORD dwIndex;
	BYTE *pbByte;

	for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hUnit->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (hItem->dwMode != 1)
			continue;
		ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 2893
		D2ASSERT(ptItemStats);
		bCategory = ITEMSGetCategory(hItem);
		if (bCategory == 1 || bCategory == 4 || bCategory == 5)
		{
			INVENTORYWriteSaveHeaderBodyItem(hUnit, ptSaveHeader, hItem);
			continue;
		}
		if (bCategory != 3)
			continue;
		INVENTORYGetItemArmTypes(hItem, abArmTypes);
		for (i = 0; i < 16; i++)
		{
			if (!COMPOSITTestSlotMember((int)i))
				continue;
			nArmType = COMPOSITGetComponentByte(i, abArmTypes);
			ptArmType = TokTblsGetArmor(nArmType);
			for (dwIndex = 1; ; dwIndex++)
			{
				if (dwIndex >= sgdwItemGfxCodeCount)
				{
#line 2955
					D2ASSERT(0);
					break;
				}
				if (sgadwItemGfxCodes[dwIndex] == ptArmType->token)
					break;
			}
			ptSaveHeader->abComponentGfx[i] = (BYTE)dwIndex;
			pbByte = &ptSaveHeader->abComponentColors[i];
			if (ITEMSGetColorTransform(hUnit, hItem, pbByte, 0) == NULL)
				*pbByte = 255;
			else
				(*pbByte)++;
		}
	}
}

static void __fastcall INVENTORYWriteSaveHeaderWeapon(HUNIT hUnit, PTSAVEHEADER ptSaveHeader, HUNIT hItem)
{
	PTINVENTORY ptInventory;
	DWORD dwOut;
	DWORD dwCode;
	BYTE bCategory;
	BYTE bSlot;
	HUNIT hLoc5;
	PTITEMSTXT ptStats;
	DWORD dwLoc5Code;
	DWORD dwIndex;
	DWORD dwGfx;

#line 2689
	D2ASSERT(hUnit);
#line 2690
	D2ASSERT(hItem);
#line 2691
	D2ASSERT(ptSaveHeader);
	bCategory = ITEMSGetCategory(hItem);
	if (bCategory != 4 && bCategory != 5)
		return;
	ptInventory = (PTINVENTORY)hUnit->ptInventory;
	dwCode = COMPOSITGetUnitWeaponClass(hUnit, (DWORD)ptInventory, (DWORD)&dwOut, (DWORD)-1, 1);
	bSlot = ITEMSGetTypeComponent(hItem);
	if (dwCode == 544694904)
	{
		if (bSlot != 5 && bSlot != 6)
			return;
		hLoc5 = INVENTORYGetBodyLocItem(ptInventory, 5);
		if (hLoc5 != NULL)
		{
			dwLoc5Code = hLoc5->dwClassId;
			ptStats = ItemTblsGetItemStats(dwLoc5Code);
#line 2714
			D2ASSERT(ptStats);
			dwLoc5Code = (ptStats->alternategfx != 0) ? ptStats->alternategfx : ptStats->code;
			dwGfx = 0;
			for (dwIndex = 1; dwIndex < sgdwItemGfxCodeCount; dwIndex++)
			{
				if (sgadwItemGfxCodes[dwIndex] == dwLoc5Code)
				{
					dwGfx = dwIndex;
					break;
				}
			}
			if (dwGfx == 0)
			{
#line 2733
				D2ASSERT(0);
			}
			ptSaveHeader->abComponentGfx[6] = (BYTE)dwGfx;
		}
		else
		{
#line 2746
			D2ASSERT(0);
		}
	}
	else if (dwCode == 544698210 && bSlot == 6)
	{
		dwGfx = 0;
		for (dwIndex = 1; dwIndex < sgdwItemGfxCodeCount; dwIndex++)
		{
			if (sgadwItemGfxCodes[dwIndex] == 544500076)
			{
				dwGfx = dwIndex;
				break;
			}
		}
		if (dwGfx == 0)
		{
#line 2778
			D2ASSERT(0);
		}
		ptSaveHeader->abComponentGfx[5] = (BYTE)dwGfx;
	}
}

void __stdcall INVENTORYNothing(DWORD dwUnused1, DWORD dwUnused2)
{
}


static BOOL __fastcall INVENTORYTestHandsCompatible(HUNIT hUnit, HUNIT hItem, HUNIT hOther)
{
	if (hItem == NULL)
		return TRUE;
	if (hOther == NULL)
		return TRUE;
#line 3054
	if ((ITEMSGetShoots(hItem) && ITEMSGetShoots(hItem) == ITEMSGetType(hOther))
#line 3055
		|| (ITEMSGetShoots(hOther) && ITEMSGetShoots(hOther) == ITEMSGetType(hItem)))
		return TRUE;
	if (ITEMSGetQuiver(hItem) || ITEMSGetQuiver(hOther))
		return FALSE;
	if (ITEMSGetTypeTwoHanded(hItem) && !ITEMSTestOneOrTwoHanded(hUnit, hItem))
		return FALSE;
	if (ITEMSGetTypeTwoHanded(hOther) && !ITEMSTestOneOrTwoHanded(hUnit, hOther))
		return FALSE;
	if (ITEMSIsA(hItem, 45) && ITEMSIsA(hOther, 45))
		return UnitIsBarbarian(hUnit);
	if (ITEMSIsA(hItem, 45) || ITEMSIsA(hOther, 45))
		return TRUE;
	return FALSE;
}

static int INVENTORYTestHandPlace(HUNIT hUnit, int nLoc, HUNIT hItem, BOOL fNoFitTest, HUNIT hCur, HUNIT hOther)
{
	PTINVENTORY ptInventory;
	int nResult;
	int nOtherLoc;

	nResult = 0;
	ptInventory = (PTINVENTORY)hUnit->ptInventory;
	nOtherLoc = nLoc == 4 ? 5 : 4;
	if (hItem != NULL)
	{
		if (!ITEMSTestTypeBodyLocEqual(hItem, (DWORD)nLoc))
			nResult = 0;
		else if (fNoFitTest || ITEMSTestFitsInventorySpace(hItem, hUnit, FALSE, NULL, NULL, NULL))
		{
			if (hCur != NULL)
			{
				if (ITEMSTestCanStack(hCur, hItem))
					nResult = 6;
				else if (INVENTORYTestHandsCompatible(hUnit, hItem, hOther))
					nResult = 5;
				else
				{
					int nRecord, nX, nY;
					HUNIT hMove;

					nRecord = UnitGetInvRecordIndex(hUnit, 0);
					hMove = INVENTORYGetLocSlot(ptInventory, nOtherLoc);
					if (hMove == NULL || !INVENTORYFindFreeSpace(ptInventory, hMove, nRecord, &nX, &nY, 0))
						nResult = 0;
					else
						nResult = 7;
				}
			}
			else if (hOther != NULL)
				nResult = INVENTORYTestHandsCompatible(hUnit, hItem, hOther) ? 1 : 2;
			else
				nResult = 1;
		}
		else
			nResult = 0;
	}
	else if (hCur != NULL)
		return 3;
	else if (hOther != NULL && ITEMSGetTypeTwoHanded(hOther))
		return 4;
	return nResult;
}

int __stdcall INVENTORYTestBodyLocPlace(HUNIT hUnit, int nLoc, HUNIT hItem, BOOL fNoFitTest)
{
	PTINVENTORY ptInventory;
	HUNIT hCur, hOther;
	int nOtherLoc;
	int nResult;

	if (nLoc != 0)
	{
		if (nLoc > 3 && nLoc <= 5)
		{
			ptInventory = (PTINVENTORY)hUnit->ptInventory;
			hCur = INVENTORYGetLocSlot(ptInventory, nLoc);
			hOther = INVENTORYGetLocSlot(ptInventory, nLoc == 5 ? 4 : 5);
			return INVENTORYTestHandPlace(hUnit, nLoc, hItem, fNoFitTest, hCur, hOther);
		}
		nResult = 0;
		ptInventory = (PTINVENTORY)hUnit->ptInventory;
		hCur = INVENTORYGetLocSlot(ptInventory, nLoc);
		if (hItem == NULL || ITEMSTestTypeBodyLocEqual(hItem, (DWORD)nLoc))
		{
			if (hCur == NULL)
			{
				if (hItem != NULL)
				{
					if (fNoFitTest || ITEMSTestFitsInventorySpace(hItem, hUnit, TRUE, NULL, NULL, NULL))
						nResult = 1;
				}
			}
			else if (hItem == NULL)
				nResult = 3;
			else if (ITEMSTestFitsInventorySpace(hItem, hUnit, TRUE, NULL, NULL, NULL))
				nResult = 5;
			return nResult;
		}
	}
	return 0;
}

void __stdcall INVENTORYSoftReset(PTINVENTORY ptInventory)
{
	struct INVFREECHAINA *ptNode, *ptNext;
	DWORD *pdwGrid;
	int i;

	if (ptInventory == NULL)
		return;
	for (ptNode = ptInventory->ptFirstItemNode; ptNode != NULL; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 3219
		D2FREEPOOL(ptInventory->pPool, ptNode);
		ptInventory->nEntries--;
	}
#line 3223
	D2ASSERTMSG(ptInventory->nEntries == 0, "ptInventory->tInventoryList.nEntries == 0");
	ptInventory->ptFirstItemNode = NULL;
	ptInventory->ptLastItemNode = NULL;
	pdwGrid = (DWORD *)ptInventory->ptLocInfo;
	for (i = 0; i < (int)(sizeof(LOCINFO) / sizeof(DWORD)); i++)
		pdwGrid[i] = 0;
	ptInventory->dwCursorItem = 0;
}

static void __fastcall INVENTORYMarkUnitItems(PTINVENTORY ptInventory, HUNIT hUnit);

static __inline BOOL INVENTORYMarkTradeItem(PTINVENTORY ptInventory, HUNIT hUnit, HUNIT hItem)
{
	int nRecord;
	INVGRIDINFO tGrid;
	int nX, nY;
	BYTE bWidth, bHeight;
	int x, y;

	nRecord = UnitGetInvRecordIndex(hUnit, 0);
	InvTblsGetGrid(nRecord, (struct INVGRIDTXT *)&tGrid);
	if (!INVENTORYFindFreeSpace(ptInventory, hItem, nRecord, &nX, &nY, 0))
		return FALSE;
	if (nX < 0)
		return FALSE;
	if (nX >= tGrid.bRows)
		return FALSE;
	if (nY < 0)
		return FALSE;
	if (nY >= tGrid.bCols)
		return FALSE;
#line 3307
	D2ASSERT(ptInventory);
#line 3308
	D2ASSERT(ptInventory->ptLocInfo);
#line 3310
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	for (y = nY; y < nY + bHeight; y++)
	{
		for (x = nX; x < nX + bWidth; x++)
			ptInventory->ptLocInfo->ahGrid[0][y][x] = (HUNIT)-1;
	}
	return TRUE;
}

static __inline BOOL INVENTORYTradeFits(PTINVENTORY ptInventory, HUNIT hUnit, HUNIT hFrom)
{
	PTINVLISTNODE ptNode, ptNext;
	HUNIT hItem;

	for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hFrom->ptInventory); ptNode != NULL; ptNode = ptNext)
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		ptNext = INVENTORYNodeGetNext(ptNode);
		if (ITEMSDataGetPage(hItem) != 2)
			continue;
		if (!INVENTORYMarkTradeItem(ptInventory, hUnit, hItem))
			return FALSE;
	}
	return TRUE;
}

BOOL __stdcall INVENTORYTestTradeSpace(void *pPool, HUNIT hUnit1, HUNIT hUnit2, BOOL *pfFirstFits)
{
	PTINVENTORY ptInventory1, ptInventory2;

	ptInventory1 = INVENTORYCreate(pPool, hUnit1->dwId, 0, hUnit1->dwClassId, 0);
	ptInventory2 = INVENTORYCreate(pPool, hUnit2->dwId, 0, hUnit2->dwClassId, 0);
	INVENTORYMarkUnitItems(ptInventory1, hUnit1);
	INVENTORYMarkUnitItems(ptInventory2, hUnit2);
	*pfFirstFits = TRUE;
	if (!INVENTORYTradeFits(ptInventory2, hUnit2, hUnit1))
	{
		INVENTORYDestroy(ptInventory1);
		INVENTORYDestroy(ptInventory2);
		*pfFirstFits = FALSE;
		return FALSE;
	}
	if (!INVENTORYTradeFits(ptInventory1, hUnit1, hUnit2))
	{
		INVENTORYDestroy(ptInventory1);
		INVENTORYDestroy(ptInventory2);
		return FALSE;
	}
	INVENTORYDestroy(ptInventory1);
	INVENTORYDestroy(ptInventory2);
	return TRUE;
}

static void __fastcall INVENTORYMarkUnitItems(PTINVENTORY ptInventory, HUNIT hUnit)
{
	INVGRIDINFO tGrid;
	PTINVLISTNODE ptNode;
	HUNIT hItem;
	int nX, nY;
	BYTE bWidth, bHeight;
	int x, y;

	DWORD dwRecord = UnitGetInvRecordIndex(hUnit, 0);
	InvTblsGetGrid(dwRecord, (struct INVGRIDTXT *)&tGrid);
	ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hUnit->ptInventory);
#line 3257
	D2ASSERT(ptInventory);
#line 3258
	D2ASSERT(ptInventory->ptLocInfo);
	for (; ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (ITEMSDataGetPage(hItem) != 0)
			continue;
		nX = (int)UnitGetX(hItem);
		nY = (int)UnitGetY(hItem);
#line 3268
		ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
		for (y = nY; y < nY + bHeight; y++)
		{
			for (x = nX; x < nX + bWidth; x++)
				ptInventory->ptLocInfo->ahGrid[0][y][x] = (HUNIT)-1;
		}
	}
}
