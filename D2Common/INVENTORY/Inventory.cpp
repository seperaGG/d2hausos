#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\INVENTORY\\Inventory.cpp"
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
 	HUNIT		unobserved_2c[2];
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

PTINVENTORY __stdcall INVENTORYCreate(void *pPool, DWORD dwUnitId, DWORD dwUnitType, DWORD dwClassId, DWORD dwSkipLocInfo)
{
	PTINVENTORY ptInventory;
	int i;

#line 38
	ptInventory = (PTINVENTORY)D2ALLOCPOOL(pPool, sizeof(INVENTORY));
#line 39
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
#line 49
		ptInventory->ptLocInfo = (PTLOCINFO)D2ALLOCPOOL(pPool, sizeof(LOCINFO));
#line 50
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
#line 75
		D2FREEPOOL(ptInventory->pPool, ptA);
	}
	for (ptB = ptInventory->ptFirstDeltaNode; ptB != NULL; ptB = ptBNext)
	{
		ptBNext = ptB->ptNext;
#line 82
		D2FREEPOOL(ptInventory->pPool, ptB);
	}
	for (ptC = ptInventory->ptFirstTrackedNode; ptC != NULL; ptC = ptCNext)
	{
		ptCNext = ptC->ptNext;
#line 89
		D2FREEPOOL(ptInventory->pPool, ptC);
	}
	if (ptInventory->ptLocInfo != NULL)
	{
#line 95
		D2FREEPOOL(ptInventory->pPool, ptInventory->ptLocInfo);
	}
#line 97
	D2FREEPOOL(ptInventory->pPool, ptInventory);
}

BOOL __stdcall INVENTORYAddItem(PTINVENTORY ptInventory, HUNIT hItem, DWORD dwCategory)
{
	struct INVFREECHAINA *ptNewInvNode;
	struct INVFREECHAINA *ptOldHead;
	struct INVFREECHAINA *ptOldTail;

	if (hItem == NULL)
		return FALSE;
#line 125
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
#line 128
	D2ASSERT(ptInventory);
	ptOldTail = ptInventory->ptLastItemNode;
#line 130
	ptNewInvNode = (struct INVFREECHAINA *)D2ALLOCPOOL(ptInventory->pPool, sizeof(struct INVFREECHAINA));
#line 131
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
	if (ptInventory->field_04 == UNIT_PLAYER)
		ITEMSDataSetOwnerId(hItem, ptInventory->field_0c);
	else
		ITEMSDataSetOwnerId(hItem, (DWORD)-1);
	return TRUE;
}

BOOL __stdcall INVENTORYTestHasItem(PTINVENTORY ptInventory, HUNIT hItemKey)
{
	struct INVFREECHAINA *ptNode;

#line 174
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

#line 191
	D2ASSERT(ptInventory);
	ITEMSDataSetOwnerId(hItemKey, (DWORD)-1);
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
#line 216
			D2FREEPOOL(ptInventory->pPool, ptNode);
			ptInventory->nEntries--;
			return hFoundItem;
		}
		ptPrev = ptNode;
	}
	return NULL;
}

static void __fastcall INVENTORYFillItemRect(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, BYTE bPage, int nRecord, DWORD dwArg);

static BOOL __fastcall INVENTORYTestRectFree(PTINVENTORY ptInventory, INVGRIDINFO tGrid, BYTE bWidth, BYTE bHeight, int nX, int nY, BYTE bPage)
{
	int x, y;

	if (nX + bWidth > tGrid.bRows)
		return FALSE;
	if (nY + bHeight > tGrid.bCols)
		return FALSE;
	for (x = nX; x < nX + bWidth; x++)
	{
		for (y = nY; y < nY + bHeight; y++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] != NULL)
				return FALSE;
		}
	}
	return TRUE;
}

static int __fastcall INVENTORYCountNeighbours(PTINVENTORY ptInventory, INVGRIDINFO tGrid, BYTE bWidth, BYTE bHeight, int nX, int nY, BYTE bPage)
{
	int nTaken;
	int nAll;
	int x, y;

	nTaken = 0;
	nAll = (bWidth + bHeight) * 2;
	if (nX > 0)
	{
		x = nX - 1;
		for (y = nY; y < nY + bHeight; y++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] != NULL)
				nTaken++;
		}
	}
	else
		nTaken += bHeight;
	if (nX + bWidth < tGrid.bRows)
	{
		x = nX + bWidth;
		for (y = nY; y < nY + bHeight; y++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] != NULL)
				nTaken++;
		}
	}
	else
		nTaken += bHeight;
	if (nY > 0)
	{
		y = nY - 1;
		for (x = nX; x < nX + bWidth; x++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] != NULL)
				nTaken++;
		}
	}
	else
		nTaken += bWidth;
	if (nY + bHeight < tGrid.bCols)
	{
		y = nY + bHeight;
		for (x = nX; x < nX + bWidth; x++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] != NULL)
				nTaken++;
		}
	}
	else
		nTaken += bWidth;
	if (nTaken >= nAll)
		return 255;
	return nTaken;
}

static BOOL __fastcall INVENTORYFindBestFromEnd(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage)
{
	BYTE abTaken[MAX_INV_GRID_ROWS][MAX_INV_GRID_COLS];
	BYTE bBest;
	int x, y;

	for (x = ptGrid->bRows - 1; x >= 0; x--)
	{
		for (y = ptGrid->bCols - 1; y >= 0; y--)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] == NULL && INVENTORYTestRectFree(ptInventory, *ptGrid, bWidth, bHeight, x, y, bPage))
			{
				abTaken[y][x] = (BYTE)INVENTORYCountNeighbours(ptInventory, *ptGrid, bWidth, bHeight, x, y, bPage);
				if (abTaken[y][x] >= 255)
				{
					*pnX = x;
					*pnY = y;
					return TRUE;
				}
			}
			else
				abTaken[y][x] = 0;
		}
	}
	bBest = 0;
	for (x = ptGrid->bRows - 1; x >= 0; x--)
	{
		for (y = ptGrid->bCols - 1; y >= 0; y--)
		{
			if (abTaken[y][x] > bBest)
			{
				bBest = abTaken[y][x];
				*pnX = x;
				*pnY = y;
			}
		}
	}
	if (bBest > 0)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall INVENTORYFindBestFromStart(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage)
{
	BYTE abTaken[MAX_INV_GRID_ROWS][MAX_INV_GRID_COLS];
	BYTE bBest;
	int x, y;

	for (y = 0; y < ptGrid->bCols; y++)
	{
		for (x = 0; x < ptGrid->bRows; x++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] == NULL && INVENTORYTestRectFree(ptInventory, *ptGrid, bWidth, bHeight, x, y, bPage))
			{
				abTaken[y][x] = (BYTE)INVENTORYCountNeighbours(ptInventory, *ptGrid, bWidth, bHeight, x, y, bPage);
				if (abTaken[y][x] >= 255)
				{
					*pnX = x;
					*pnY = y;
					return TRUE;
				}
			}
			else
				abTaken[y][x] = 0;
		}
	}
	bBest = 0;
	for (y = 0; y < ptGrid->bCols; y++)
	{
		for (x = 0; x < ptGrid->bRows; x++)
		{
			if (abTaken[y][x] > bBest)
			{
				bBest = abTaken[y][x];
				*pnX = x;
				*pnY = y;
			}
		}
	}
	if (bBest > 0)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall INVENTORYFindFirst(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage)
{
	int x, y;

	for (x = 0; x < ptGrid->bRows; x++)
	{
		for (y = 0; y < ptGrid->bCols; y++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] == NULL && INVENTORYTestRectFree(ptInventory, *ptGrid, bWidth, bHeight, x, y, bPage))
			{
				*pnX = x;
				*pnY = y;
				return TRUE;
			}
		}
	}
	return FALSE;
}

static BOOL __fastcall INVENTORYFindLast(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage)
{
	int x, y;

	for (x = ptGrid->bRows - 1; x >= 0; x--)
	{
		for (y = 0; y < ptGrid->bCols; y++)
		{
			if (ptInventory->ptLocInfo->ahGrid[bPage][y][x] == NULL && INVENTORYTestRectFree(ptInventory, *ptGrid, bWidth, bHeight, x, y, bPage))
			{
				*pnX = x;
				*pnY = y;
				return TRUE;
			}
		}
	}
	return FALSE;
}

static BOOL INVENTORYFindSpaceOneHigh(PTINVENTORY ptInventory, INVGRIDINFO *ptGrid, BYTE bWidth, int *pnX, int *pnY, BYTE bPage)
{
#line 634
	if (!(ptInventory)) { FogAssert("ptInventory", (const char *)(short)D2_THIS_FILE, __LINE__); exit(-1); }
	D2ASSERT(ptInventory->ptLocInfo);
	if (ptInventory->field_04 == UNIT_PLAYER)
		return INVENTORYFindBestFromEnd(ptInventory, ptGrid, bWidth, 1, pnX, pnY, bPage);
	return INVENTORYFindLast(ptInventory, ptGrid, bWidth, 1, pnX, pnY, bPage);
}

static BOOL INVENTORYFindSpaceTall(PTINVENTORY ptInventory, INVGRIDINFO tGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage)
{
#line 766
	D2ASSERT(ptInventory);
	D2ASSERT(ptInventory->ptLocInfo);
	if (ptInventory->field_04 == UNIT_PLAYER)
		return INVENTORYFindBestFromStart(ptInventory, &tGrid, bWidth, bHeight, pnX, pnY, bPage);
	return INVENTORYFindFirst(ptInventory, &tGrid, bWidth, bHeight, pnX, pnY, bPage);
}

static BOOL INVENTORYFindSpaceTwoByTwo(PTINVENTORY ptInventory, INVGRIDINFO tGrid, int *pnX, int *pnY, BYTE bPage)
{
#line 814
	D2ASSERT(ptInventory);
	D2ASSERT(ptInventory->ptLocInfo);
	if (ptInventory->field_04 == UNIT_PLAYER)
		return INVENTORYFindBestFromStart(ptInventory, &tGrid, 2, 2, pnX, pnY, bPage);
	return INVENTORYFindFirst(ptInventory, &tGrid, 2, 2, pnX, pnY, bPage);
}

static BOOL INVENTORYFindSpaceAny(PTINVENTORY ptInventory, INVGRIDINFO tGrid, BYTE bWidth, BYTE bHeight, int *pnX, int *pnY, BYTE bPage)
{
#line 862
	D2ASSERT(ptInventory);
	D2ASSERT(ptInventory->ptLocInfo);
	if (ptInventory->field_04 == UNIT_PLAYER)
		return INVENTORYFindBestFromStart(ptInventory, &tGrid, bWidth, bHeight, pnX, pnY, bPage);
	return INVENTORYFindFirst(ptInventory, &tGrid, bWidth, bHeight, pnX, pnY, bPage);
}

BOOL __stdcall INVENTORYFindFreeSpace(PTINVENTORY ptInventory, HUNIT hItem, int nRecord, int *pnX, int *pnY, BYTE bPage)
{
	BYTE bWidth, bHeight;
	INVGRIDINFO tGrid;

#line 912
	D2ASSERT(ptInventory);
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	InvTblsGetGrid(nRecord, 0, (struct INVGRIDTXT *)&tGrid);
	if (bHeight == 1)
		return INVENTORYFindSpaceOneHigh(ptInventory, &tGrid, bWidth, pnX, pnY, bPage);
	if (bWidth == 1 && bHeight == 3 || bWidth == 2 && bHeight == 3)
		return INVENTORYFindSpaceTall(ptInventory, tGrid, bWidth, bHeight, pnX, pnY, bPage);
	if (bWidth == 2 && bHeight == 2)
		return INVENTORYFindSpaceTwoByTwo(ptInventory, tGrid, pnX, pnY, bPage);
	return INVENTORYFindSpaceAny(ptInventory, tGrid, bWidth, bHeight, pnX, pnY, bPage);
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

#line 334
	D2ASSERT(hItem);
#line 336
	D2ASSERT(ptInventory);
#line 337
	D2ASSERT(ptInventory->ptLocInfo);
	UnitSetX(hItem, (DWORD)nX);
	UnitSetY(hItem, (DWORD)nY);
#line 341
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	for (y = nY; y < nY + bHeight; y++)
	{
		for (x = nX; x < nX + bWidth; x++)
			ptInventory->ptLocInfo->ahGrid[bPage][y][x] = (HUNIT)-1;
	}
	ptInventory->ptLocInfo->ahGrid[bPage][nY][nX] = hItem;
	ITEMSDataSetPage(hItem, bPage);
}

BOOL __stdcall INVENTORYTestPlaceAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, HUNIT *phItemFound, int *pnCount, BYTE bPage)
{
	BYTE bWidth, bHeight;
	INVGRIDINFO tGrid;
	BOOL fFree;
	HUNIT hLast;
	HUNIT hCell;
	int nItemX, nItemY;
	int x, y;

	*pnCount = 0;
#line 983
	D2ASSERTMSG(bPage != 255, "This should not happen. [INVENTORYTestGridLocation]\n");
	if (hItem == NULL || nX == -1 || nY == -1)
		return FALSE;
#line 993
	D2ASSERT(ptInventory);
#line 994
	D2ASSERT(ptInventory->ptLocInfo);
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	InvTblsGetGrid(nRecord, 0, (struct INVGRIDTXT *)&tGrid);
	fFree = TRUE;
	hLast = NULL;
	for (y = nY; y < nY + bHeight; y++)
	{
		if (y >= tGrid.bCols)
		{
			fFree = FALSE;
			break;
		}
		for (x = nX; x < nX + bWidth; x++)
		{
			if (x >= tGrid.bRows)
			{
				fFree = FALSE;
				break;
			}
			hCell = ptInventory->ptLocInfo->ahGrid[bPage][y][x];
			if (hCell == NULL)
				continue;
			fFree = FALSE;
			if (hCell == (HUNIT)-1)
				*phItemFound = INVENTORYGetItemAt(ptInventory, x, y, &nItemX, &nItemY, nRecord, bPage);
			else
				*phItemFound = hCell;
#line 1019
			D2ASSERT(*phItemFound);
			if (*phItemFound != hLast)
				(*pnCount)++;
			hLast = *phItemFound;
		}
	}
	return fFree;
}

BOOL __stdcall INVENTORYTestSwapAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, HUNIT *phItemFound, BYTE bPage, BOOL fNoCube)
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
#line 1052
	D2ASSERT(ptInventory);
#line 1053
	D2ASSERT(ptInventory->ptLocInfo);
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	InvTblsGetGrid(nRecord, 0, (struct INVGRIDTXT *)&tGrid);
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
				if (*phItemFound != NULL)
				{
					if (fNoCube && ItemTblsGetItemStats((*phItemFound)->dwClassId)->code == 544763746)
						return FALSE;
					if (*phItemFound != hLast)
					{
						hLast = *phItemFound;
						dwCount++;
					}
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

	if (hItem == NULL || nX < 0 || nY < 0)
		return FALSE;
	if (!INVENTORYTestPlaceAt(ptInventory, hItem, nX, nY, nRecord, &hItemFound, &nCount, bPage))
		return FALSE;
	INVENTORYFillItemRect(ptInventory, hItem, nX, nY, bPage, nRecord, dwClient);
	return TRUE;
}

static void INVENTORYClearItemRect(PTINVENTORY ptInventory, int nX, int nY, BYTE bWidth, BYTE bHeight, BYTE bPage)
{
	int x, y;

#line 375
	D2ASSERT(ptInventory);
#line 376
	D2ASSERT(ptInventory->ptLocInfo);
	for (y = nY; y < nY + bHeight; y++)
	{
		for (x = nX; x < nX + bWidth; x++)
			ptInventory->ptLocInfo->ahGrid[bPage][y][x] = NULL;
	}
}

void __stdcall INVENTORYRemoveItemAt(PTINVENTORY ptInventory, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage)
{
	HUNIT hItem;
	int nItemX, nItemY;
	BYTE bWidth, bHeight;

	hItem = INVENTORYGetItemAt(ptInventory, nX, nY, &nItemX, &nItemY, nRecord, bPage);
#line 1155
	D2ASSERT(hItem);
#line 1158
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	INVENTORYClearItemRect(ptInventory, nItemX, nItemY, bWidth, bHeight, bPage);
}

void __stdcall INVENTORYClearGrid(PTINVENTORY ptInventory)
{
	PTLOCINFO ptLocInfo;
	HUNIT *phCell;
	int i;

#line 1168
	D2ASSERT(ptInventory);
#line 1169
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	phCell = &ptLocInfo->ahGrid[0][0][0];
	memset(phCell, 0, ((int)(sizeof(ptLocInfo->ahGrid) / sizeof(HUNIT))) * sizeof(phCell[0]));
}

static __inline BOOL INVENTORYGetItemSize(HUNIT hItem, BYTE *pbWidth, BYTE *pbHeight)
{
	if (hItem == NULL)
		return FALSE;
#line 1213
	ITEMSGetTypeInvWidthHeight(hItem, pbWidth, pbHeight, D2_THIS_FILE, __LINE__);
	return TRUE;
}

HUNIT __stdcall INVENTORYGetItemAt(PTINVENTORY ptInventory, int nCurrRow, int nCurrCol, int *pnItemX, int *pnItemY, int nRecord, BYTE bPage)
{
	INVGRIDINFO tInvStats;
	HUNIT hCell;
	BYTE bWidth, bHeight;
	int x, y;

	InvTblsGetGrid(nRecord, 0, (struct INVGRIDTXT *)&tInvStats);
#line 1191
	D2ASSERTMSG(nCurrRow >= 0 && nCurrRow < tInvStats.bRows, "Outside inventories bounds.\n");
#line 1192
	D2ASSERTMSG(nCurrCol >= 0 && nCurrCol < tInvStats.bCols, "Outside inventories bounds.\n");
	if (ptInventory)
	{
#line 1197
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
#line 1239
	D2ASSERT(ptInventory);
#line 1240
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

#line 1256
	D2ASSERT(ptInventory);
#line 1257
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
#line 1271
	D2ASSERT(ptInventory);
#line 1272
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

#line 1292
	D2ASSERT(hInventory);
	ptInventory = hInventory;
#line 1319
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	hSlot = ptLocInfo->ahSlot00[5];
	if (ITEMSTestEffectsActive(hSlot) != 0 && ITEMSTestTypeWClassEqual(hSlot, dwWeaponClass) != 0)
		return TRUE;
#line 1319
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

#line 1318
	D2ASSERT(ptInventory);
#line 1319
	D2ASSERT(ptInventory->ptLocInfo);
	ptLocInfo = ptInventory->ptLocInfo;
	return ptLocInfo->ahSlot00[nIndex];
}

static PTLOCINFO INVENTORYGetLocInfoChecked(PTINVENTORY ptInventory)
{
#line 1319
	D2ASSERT(ptInventory->ptLocInfo);
	return ptInventory->ptLocInfo;
}

HUNIT __stdcall INVENTORYFindEquippedMatch(PTINVENTORY ptInventory)
{
	HUNIT hSlot;
	PTINVLISTNODE hFound;
	int i;

#line 1329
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

static HUNIT INVENTORYFindAcceptedSlot(PTINVENTORY ptInventory);

HUNIT __stdcall INVENTORYGetBodyLocItem(PTINVENTORY ptInventory, int nLoc)
{
	HUNIT hFound;
	HUNIT hAccepted;
	int nClass;
	int i;

	hFound = NULL;
#line 1353
	D2ASSERT(ptInventory);
#line 1354
	D2ASSERT(ptInventory->ptLocInfo);
	hAccepted = INVENTORYFindAcceptedSlot(ptInventory);
	for (i = 0; i < (int)arrsize(ptInventory->ptLocInfo->ahSlot00); i++)
	{
		if (ptInventory->ptLocInfo->ahSlot00[i] == NULL)
			continue;
		nClass = ITEMSGetWClassIndex(ptInventory->ptLocInfo->ahSlot00[i]);
		if (nClass == 2 || nClass == 3 || nClass == 12)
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

#line 1389
	D2ASSERT(hItem);
#line 1391
	D2ASSERT(ptInventory);
#line 1392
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
#line 1409
	D2ASSERT(ptInventory);
	ptInventory->dwCursorItem = dwValue;
}

DWORD __stdcall INVENTORYGetCursorItem(PTINVENTORY ptInventory)
{
#line 1420
	D2ASSERT(ptInventory);
	return ptInventory->dwCursorItem;
}

HUNIT __stdcall INVENTORYFindGridStack(PTINVENTORY ptInventory, DWORD dwWantedKind, HUNIT hExclude)
{
	struct INVFREECHAINA *ptNode;
	BOOL fPastExclude;
	int nLevel, nMaxLevel;

	fPastExclude = FALSE;
#line 1434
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
			if (ITEMSGetType(ptNode->hItem) == dwWantedKind)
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
#line 1466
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
			if (ITEMSGetType(ptNode->hItem) == dwWantedKind)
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
#line 1497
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
			if (ITEMSGetType(ptNode->hItem) == 18)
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
#line 1528
	D2ASSERT(ptInventory);
#line 1529
	D2ASSERT(ptInventory->ptLocInfo);
	nFree = 0;
	DWORD dwRecord = UnitGetInvRecordIndex(hUnit, 0, TRUE);
	InvTblsGetGrid(dwRecord, 0, (struct INVGRIDTXT *)&tGrid);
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
#line 1558
	D2ASSERT(ptInventory);
#line 1559
	D2ASSERT(ptInventory->ptLocInfo);
	UnitSetX(hItem, (DWORD)nSlot);
	ptInventory->ptLocInfo->ahSlot[nSlot] = hItem;
}

BOOL __stdcall INVENTORYPlaceBeltItem(PTINVENTORY ptInventory, HUNIT hItem, int nSlot)
{
	BYTE bWidth, bHeight;

	if (hItem == NULL || nSlot == -1)
		return FALSE;
#line 1577
	D2ASSERT(ptInventory);
#line 1578
	D2ASSERT(ptInventory->ptLocInfo);
	if (!ITEMSGetTypeBelt(hItem))
		return FALSE;
#line 1583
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
#line 1600
	D2ASSERT(ptInventory);
#line 1601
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
#line 1635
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
#line 1667
	D2ASSERT(ptInventory);
#line 1668
	D2ASSERT(ptInventory->ptLocInfo);
#line 1670
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth != 1 || bHeight != 1)
		return FALSE;
	hBelt = INVENTORYGetLocInfoChecked(ptInventory)->ahSlot00[8];
	nBelt = 2;
	if (hBelt != NULL)
		nBelt = (int)UnitGetItemCodeValue(hBelt);
	BeltTblsGetBelt(nBelt, 0, &tBelt);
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
#line 1760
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
#line 1784
	D2ASSERT(ptInventory);
	ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
	if (ptItemStats->useable != 1 || ptItemStats->belt != 1)
		return FALSE;
#line 1793
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (bWidth != 1 || bHeight != 1)
		return FALSE;
	*phItem = INVENTORYGetBeltSlot(ptInventory, nSlot);
	return TRUE;
}

BOOL __stdcall INVENTORYFindShieldInHands(PTINVENTORY ptInventory, HUNIT *phItem)
{
	HUNIT hSlot;

#line 1807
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

#line 1841
	D2ASSERT(ptInventory);
	*pfPrimaryWeapon = FALSE;
	hAccepted = INVENTORYFindEquippedMatch(ptInventory);
	hSlot = INVENTORYGetLocInfoChecked(ptInventory)->ahSlot00[4];
	if (ITEMSTestEffectsActive(hSlot))
	{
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

#line 1889
	D2ASSERT(ptInventory);
	hSlot = INVENTORYGetLocInfoChecked(ptInventory)->ahSlot00[3];
	if (hSlot != NULL && ITEMSGetType(hSlot) == 3)
		return TRUE;
	return FALSE;
}

BOOL __stdcall INVENTORYTestSlotFits(PTINVENTORY ptInventory, DWORD dwItem, int nSlotIndex, DWORD dwRecord)
{
	HUNIT hSlotItem;
	DWORD dwScratch1, dwScratch2;

#line 1318
	D2ASSERT(ptInventory);
#line 1319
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
	if (ptInventory == NULL)
		return NULL;
	return ptInventory->ptFirstItemNode;
}

void * __stdcall INVENTORYGetCategoryListHeadAlt(PTINVENTORY ptInventory)
{
#line 1940
	D2ASSERT(ptInventory);
	return ptInventory->ptFirstItemNode;
}

void __stdcall INVENTORYClearCategoryList(PTINVENTORY ptInventory)
{
	struct INVFREECHAINA *ptNode, *ptNext;

#line 1950
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstItemNode; ptNode != NULL; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 1954
		D2FREEPOOL(ptInventory->pPool, ptNode);
	}
	ptInventory->ptFirstItemNode = NULL;
	ptInventory->ptLastItemNode = NULL;
}

void * __stdcall INVENTORYGetDeltaListHead(PTINVENTORY ptInventory)
{
#line 1967
	D2ASSERT(ptInventory);
	return ptInventory->ptFirstDeltaNode;
}

void __stdcall INVENTORYClearDeltaList(PTINVENTORY ptInventory)
{
	struct INVFREECHAINB *ptNode, *ptNext;

#line 1977
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstDeltaNode; ptNode != NULL; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 1981
		D2FREEPOOL(ptInventory->pPool, ptNode);
	}
	ptInventory->ptFirstDeltaNode = NULL;
	ptInventory->ptLastDeltaNode = NULL;
}

BOOL __stdcall INVENTORYTestHasDeltaKey(PTINVENTORY ptInventory, DWORD dwItemId)
{
	struct INVFREECHAINB *ptNode;

#line 1995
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
#line 1995
	D2ASSERT(ptInventory);
	for (ptNode = ptInventory->ptFirstDeltaNode; ptNode != NULL; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwItemId == dwItemId)
			return;
	}
	ptOldTail = ptInventory->ptLastDeltaNode;
#line 2029
	ptInvDeltaNode = (struct INVFREECHAINB *)D2ALLOCPOOL(ptInventory->pPool, sizeof(struct INVFREECHAINB));
#line 2030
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
#line 2048
	D2ASSERT(ptInventory);
	return ptInventory->nEntries;
}

HUNIT __stdcall INVENTORYFindGridItemByType(PTINVENTORY ptInventory, DWORD dwItemType, HUNIT hExclude)
{
	struct INVFREECHAINA *ptNode;
	BOOL fPastExclude;

	fPastExclude = FALSE;
#line 2062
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
#line 2094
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
#line 2126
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
#line 2140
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
#line 2160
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
	BYTE bCategory;
	HUNIT hSlotItem;

#line 2182
	D2ASSERT(hInventory);
#line 2183
	D2ASSERT(hAddItem);
	if (ITEMSIsA(hAddItem, 45) == 0)
		return;
	hInvList = INVENTORYListFindNode(hInventory, hAddItem);
	if (hInvList == NULL)
		return;
	bCategory = ITEMSGetCategory(hAddItem);
	if (bCategory == 11 || bCategory == 12)
		return;
	if (ITEMSTestEffectsActive(hAddItem) != 0)
	{
		hSlotItem = INVENTORYFindEquippedMatch(hInventory);
		if (hSlotItem == NULL)
		{
			INVENTORYNodeSetAcceptedIfWeapon(hInvList, 1);
			return;
		}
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

#line 2238
	D2ASSERT(hInventory);
#line 2239
	D2ASSERT(hRemoveItem);
	if (!(ITEMSIsA(hRemoveItem, 45) == 0))
	{
		hInvList = INVENTORYListFindNode(hInventory, hRemoveItem);
		if (hInvList == NULL)
			return;
		hBrokeOnItem = INVENTORYFindEquippedMatch(hInventory);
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
		if (hInvList != NULL)
			INVENTORYNodeSetAcceptedIfWeapon(hInvList, 1); }
}

int __stdcall INVENTORYTestCanEquipSlot(HUNIT hPlayer, PTINVENTORY ptInventory)
{
	HUNIT hSlot5, hSlot4;

#line 1318
	D2ASSERT(ptInventory);
#line 1319
	D2ASSERT(ptInventory->ptLocInfo);
	hSlot5 = ptInventory->ptLocInfo->ahSlot00[5];
	hSlot4 = ptInventory->ptLocInfo->ahSlot00[4];
	if (hSlot5 != NULL)
	{
		if (hSlot4 != NULL)
		{
			if (ITEMSTestOneOrTwoHanded(hPlayer, hSlot5) || ITEMSTestOneOrTwoHanded(hPlayer, hSlot4))
				return 1;
			if (ITEMSGetTypeTwoHanded(hSlot5) || ITEMSGetTypeTwoHanded(hSlot4))
				return 2;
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
#line 2335
	D2ASSERT(ptInventory);
	ptInventory->dwOwnerId = dwValue;
}

DWORD __stdcall INVENTORYGetOwnerId(PTINVENTORY ptInventory)
{
#line 2345
	D2ASSERT(ptInventory);
	return ptInventory->dwOwnerId;
}

void __stdcall INVENTORYAppendTrackedNode(PTINVENTORY ptInventory, DWORD dwKey, DWORD dwHire, DWORD dwKind)
{
	struct INVFREECHAINC *ptNewNode;
	struct INVFREECHAINC *ptOldHead, *ptOldTail;

#line 2355
	D2ASSERT(ptInventory);
	ptOldTail = ptInventory->ptLastTrackedNode;
#line 2357
	ptNewNode = (struct INVFREECHAINC *)D2ALLOCPOOL(ptInventory->pPool, sizeof(struct INVFREECHAINC));
#line 2358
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

#line 2385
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
#line 2412
			D2FREEPOOL(ptInventory->pPool, ptNode);
			return TRUE;
		}
		ptPrev = ptNode;
	}
	return FALSE;
}

void * __stdcall INVENTORYGetTrackedListHead(PTINVENTORY ptInventory)
{
#line 2428
	D2ASSERT(ptInventory);
	return ptInventory->ptFirstTrackedNode;
}

DWORD __stdcall INVENTORYGetTrackedListCount(PTINVENTORY ptInventory)
{
#line 2455
	D2ASSERT(ptInventory);
	return ptInventory->dwNumCorpses;
}

DWORD gadwItemGfxCodes[310] =
{
	0, 544500076, 543450477, 544831080, 544235875, 544238451, 544042088, 543975526,
	544041063, 544109155, 543912813, 543518819, 543911011, 543321970, 543782257, 543253868,
	543255656, 544568435, 543649394, 543974259, 544106595, 544436834, 543977587, 544500848,
	543452262, 543716455, 543978854, 543389026, 543650412, 544500075, 544698228, 543975276,
	543975277, 543975272, 544498284, 544498285, 544498280, 543973996, 543973997, 543973992,
	544041058, 543716194, 543912051, 540107375, 540172911, 540238447, 540303983, 540369519,
	540108142, 540173678, 540239214, 540304750, 540370286, 540111460, 540176996, 540242532,
	540308068, 540373604, 543452791, 544110457, 544110434, 543321187, 544760168, 543454067,
	544039795, 543383917, 543520865, 543386726, 543454060, 543255654, 544040040, 544041079,
	544436835, 544435302, 543977575, 544436327, 543977583, 544436335, 544368484, 540226404,
	540226407, 544368996, 544629098, 544631911, 543975792, 544042083, 543454055, 544370803,
	543781492, 543910256, 544370803, 544694899, 544694892, 543318643, 543318636, 544502643,
	544502636, 544502627, 544502626, 544760172, 544826227, 544762215, 544765026, 543973736,
	544563565, 544760176, 543973736, 543324264, 543324268, 544760180, 543387763, 544367219,
	544502637, 544236403, 544043111, 544043119, 543583092, 543452258, 543454050, 544699234,
	544434226, 544109154, 544694888, 544694883, 543324019, 543324012, 544502647, 544760162,
	544366946, 544760167, 543324274, 543324269, 544498298, 544366945, 544240748, 543976819,
	544437351, 544633185, 544633187, 543974006, 543974004, 543975286, 543975284, 544498294,
	544498292, 543321190, 543780973, 543973730, 543647084, 544500849, 544760114, 544760183,
	544110439, 543255911, 543454071, 544434535, 543452258, 543583074, 544240499, 544240500,
	543518835, 544567158, 543388535, 543781483, 544501875, 543388519, 544240503, 544502632,
	543585133, 543712872, 543254585, 544760121, 543240761, 544238905, 543258425, 543255609,
	543253049, 544498233, 543254329, 543778617, 544110393, 544700729, 544694841, 544696121,
	543974201, 543388473, 544436537, 544438073, 544240441, 543255865, 544501049, 543974969,
	543717177, 540634425, 544040761, 544437049, 544043833, 543322937, 543385145, 544367417,
	544432697, 544435257, 543455033, 543699513, 544039737, 544433977, 540631609, 543319609,
	543450937, 543646777, 543777849, 544369465, 543973945, 543913017, 543257657, 543908409,
	540566073, 543255097, 543780921, 540635961, 543975225, 544437305, 544371513, 544371769,
	544367161, 544502585, 540635193, 540500537, 544175673, 540570425, 543256633, 540633145,
	543389497, 544437048, 544435256, 544432952, 544432696, 544438072, 543322936, 543320120,
	543321144, 543318840, 540570424, 540568632, 544699192, 544697400, 544762936, 544763192,
	544761912, 544764472, 544371819, 543586401, 544697443, 544369523, 544366905, 543586361,
	544697401, 544371001, 544235896, 544238456, 544042104, 543975544, 544041080, 544109176,
	543912824, 543782264, 543253880, 543255672, 544568440, 543649400, 543974264, 544106616,
	544436856, 543977592, 544500856, 543452280, 543716472, 543978872, 544366968, 544240760,
	543389048, 543976824, 543650424, 544500088, 544698232, 544437368, 543648888, 543651448,
	543649144, 543650936, 543647864, 543321208, 543323768, 543321464, 543323256, 543320184,
	543321210, 543323770, 543321466, 543323258, 543320186, 540633208, 543716216, 543912056,
	540108401, 540173937, 540043619, 540109155, 540174691, 540240227
};
DWORD gdwItemGfxCodeCount = 310;

struct ITEMSTATSDATATBLDESC
{
	int			nSize;
	PTITEMSTXT	ptItemStats;
};

struct ITEMGFXCODE
{
	DWORD	dwCode;
	int		eType;
};

static ITEMGFXCODE sgtOldItemGfxCodes[283] =
{
	{ 0, 1 }, { 544500076, 1 }, { 543450477, 1 }, { 544831080, 1 }, { 544235875, 37 }, { 544238451, 37 },
	{ 544042088, 37 }, { 543975526, 37 }, { 544041063, 37 }, { 544109155, 37 }, { 543912813, 37 }, { 543518819, 3 },
	{ 543911011, 3 }, { 543321970, 3 }, { 543782257, 3 }, { 543253868, 3 }, { 543255656, 3 }, { 544568435, 3 },
	{ 543649394, 3 }, { 543974259, 3 }, { 544106595, 3 }, { 544436834, 3 }, { 543977587, 3 }, { 544500848, 3 },
	{ 543452262, 3 }, { 543716455, 3 }, { 543978854, 3 }, { 543389026, 2 }, { 543650412, 2 }, { 544500075, 2 },
	{ 544698228, 2 }, { 543975276, 16 }, { 543975277, 16 }, { 543975272, 16 }, { 544498284, 15 }, { 544498285, 15 },
	{ 544498280, 15 }, { 543973996, 19 }, { 543973997, 19 }, { 543973992, 19 }, { 544041058, 37 }, { 543716194, 2 },
	{ 543912051, 2 }, { 543452791, 25 }, { 544110457, 25 }, { 544110434, 25 }, { 543321187, 29 }, { 544760168, 43 },
	{ 543454067, 30 }, { 544039795, 30 }, { 543383917, 36 }, { 543520865, 28 }, { 543386726, 30 }, { 543454060, 30 },
	{ 543255654, 36 }, { 544040040, 31 }, { 544041079, 31 }, { 544436835, 30 }, { 544435302, 30 }, { 543977575, 38 },
	{ 544436327, 38 }, { 543977583, 38 }, { 544436335, 38 }, { 544368484, 32 }, { 540226404, 32 }, { 540226407, 32 },
	{ 544368996, 32 }, { 544629098, 33 }, { 544631911, 33 }, { 543975792, 33 }, { 544042083, 30 }, { 543454055, 30 },
	{ 544370803, 33 }, { 543781492, 33 }, { 543910256, 33 }, { 544370803, 33 }, { 544694899, 27 }, { 544694892, 27 },
	{ 543318643, 27 }, { 543318636, 27 }, { 544502643, 26 }, { 544502636, 26 }, { 544502627, 26 }, { 544502626, 26 },
	{ 544760172, 28 }, { 544826227, 34 }, { 544762215, 28 }, { 544765026, 28 }, { 543973736, 34 }, { 544563565, 31 },
	{ 544760176, 34 }, { 543973736, 34 }, { 543324264, 35 }, { 543324268, 35 }, { 544760180, 43 }, { 543387763, 29 },
	{ 544367219, 30 }, { 544502637, 36 }, { 544236403, 24 }, { 544043111, 38 }, { 544043119, 38 }, { 543583092, 42 },
	{ 543452258, 32 }, { 543454050, 30 }, { 544699234, 30 }, { 544434226, 30 }, { 544109154, 33 }, { 544694888, 27 },
	{ 544694883, 27 }, { 543324019, 27 }, { 543324012, 27 }, { 544502647, 26 }, { 544760162, 28 }, { 544366946, 34 },
	{ 544760167, 28 }, { 543324274, 35 }, { 543324269, 35 }, { 544498298, 1 }, { 544366945, 3 }, { 544240748, 3 },
	{ 543976819, 2 }, { 544437351, 3 }, { 544633185, 40 }, { 544633187, 40 }, { 543974006, 19 }, { 543974004, 19 },
	{ 543975286, 16 }, { 543975284, 16 }, { 544498294, 15 }, { 544498292, 15 }, { 543321190, 30 }, { 543780973, 28 },
	{ 543973730, 43 }, { 543647084, 29 }, { 544500849, 3 }, { 544760114, 28 }, { 544760183, 28 }, { 544110439, 36 },
	{ 543255911, 36 }, { 543454071, 30 }, { 544434535, 30 }, { 543452258, 32 }, { 543583074, 32 }, { 544240499, 33 },
	{ 544240500, 33 }, { 543518835, 33 }, { 544567158, 34 }, { 543388535, 34 }, { 543781483, 32 }, { 544501875, 33 },
	{ 543388519, 24 }, { 544240503, 24 }, { 544502632, 26 }, { 543585133, 26 }, { 543712872, 36 }, { 543254585, 28 },
	{ 544760121, 28 }, { 543240761, 28 }, { 544238905, 28 }, { 543258425, 28 }, { 543255609, 28 }, { 543253049, 28 },
	{ 544498233, 28 }, { 543254329, 28 }, { 543778617, 28 }, { 544110393, 25 }, { 544700729, 25 }, { 544694841, 25 },
	{ 544696121, 25 }, { 543974201, 36 }, { 543388473, 24 }, { 544436537, 24 }, { 544438073, 24 }, { 544240441, 36 },
	{ 543255865, 36 }, { 544501049, 36 }, { 543974969, 36 }, { 543717177, 36 }, { 540634425, 36 }, { 544040761, 36 },
	{ 544437049, 30 }, { 544043833, 30 }, { 543322937, 30 }, { 543385145, 30 }, { 544367417, 30 }, { 544432697, 30 },
	{ 544435257, 30 }, { 543455033, 30 }, { 543699513, 30 }, { 544039737, 30 }, { 544433977, 30 }, { 540631609, 30 },
	{ 543319609, 30 }, { 543450937, 30 }, { 543646777, 32 }, { 543777849, 32 }, { 544369465, 32 }, { 543973945, 32 },
	{ 543913017, 42 }, { 543257657, 43 }, { 543908409, 42 }, { 540566073, 43 }, { 543255097, 33 }, { 543780921, 33 },
	{ 540635961, 33 }, { 543975225, 33 }, { 544437305, 33 }, { 544371513, 33 }, { 544371769, 33 }, { 544367161, 33 },
	{ 544502585, 33 }, { 540635193, 33 }, { 540500537, 34 }, { 544175673, 34 }, { 540570425, 34 }, { 543256633, 34 },
	{ 540633145, 34 }, { 543389497, 34 }, { 544437048, 26 }, { 544435256, 26 }, { 544432952, 26 }, { 544432696, 26 },
	{ 544438072, 26 }, { 543322936, 27 }, { 543320120, 27 }, { 543321144, 27 }, { 543318840, 27 }, { 540570424, 27 },
	{ 540568632, 27 }, { 544699192, 27 }, { 544697400, 27 }, { 544762936, 35 }, { 544763192, 35 }, { 544761912, 35 },
	{ 544764472, 35 }, { 544235896, 37 }, { 544238456, 37 }, { 544042104, 37 }, { 543975544, 37 }, { 544041080, 37 },
	{ 544109176, 37 }, { 543912824, 37 }, { 543782264, 3 }, { 543253880, 3 }, { 543255672, 3 }, { 544568440, 3 },
	{ 543649400, 3 }, { 543974264, 3 }, { 544106616, 3 }, { 544436856, 3 }, { 543977592, 3 }, { 544500856, 3 },
	{ 543452280, 3 }, { 543716472, 3 }, { 543978872, 3 }, { 544366968, 3 }, { 544240760, 3 }, { 543389048, 2 },
	{ 543976824, 2 }, { 543650424, 2 }, { 544500088, 2 }, { 544698232, 2 }, { 544437368, 2 }, { 543648888, 16 },
	{ 543651448, 16 }, { 543649144, 16 }, { 543650936, 16 }, { 543647864, 16 }, { 543321208, 15 }, { 543323768, 15 },
	{ 543321464, 15 }, { 543323256, 15 }, { 543320184, 15 }, { 543321210, 19 }, { 543323770, 19 }, { 543321466, 19 },
	{ 543323258, 19 }, { 543320186, 19 }, { 540633208, 37 }, { 543716216, 2 }, { 543912056, 2 }, { 540108401, 36 },
	{ 540173937, 36 }
};
DWORD gdwOldItemGfxCodeCount = 283;

static ITEMGFXCODE sgtItemGfxCodes[255];
static int sgnItemGfxCodes = 0;
static BOOL sgfItemGfxCodesReady = FALSE;


static __inline void INVENTORYInitItemGfxCodes()
{
	ITEMSTATSDATATBLDESC *ptDesc;
	PTITEMSTXT ptItem;
	DWORD dwCode;
	BOOL fAdd;
	int nNext;
	int i, j;

	if (!sgfItemGfxCodesReady)
	{
		sgfItemGfxCodesReady = TRUE;
		memset(sgtItemGfxCodes, 0, sizeof(sgtItemGfxCodes));
		ptDesc = ItemTblsGetItemStatsDesc();
		sgtItemGfxCodes[1].dwCode = 544500076;
		sgtItemGfxCodes[1].eType = 3;
		sgtItemGfxCodes[2].dwCode = 543450477;
		sgtItemGfxCodes[2].eType = 3;
		sgtItemGfxCodes[3].dwCode = 544831080;
		sgtItemGfxCodes[3].eType = 3;
		nNext = 4;
		for (i = 0; i < ptDesc->nSize; i++)
		{
			ptItem = &ptDesc->ptItemStats[i];
			dwCode = (ptItem->alternategfx != 0) ? ptItem->alternategfx : ptItem->code;
			fAdd = TRUE;
			if (!ITEMSTypeIsA(ptItem->type, 45) && !ITEMSTypeIsA(ptItem->type, 3) && !ITEMSTypeIsA(ptItem->type, 2) && !ITEMSTypeIsA(ptItem->type, 37) || ITEMSTypeIsA(ptItem->type, 75))
				fAdd = FALSE;
			for (j = 0; j < nNext; j++)
			{
				if (sgtItemGfxCodes[j].dwCode == dwCode)
				{
					fAdd = FALSE;
					break;
				}
			}
			if (fAdd == TRUE)
			{
				j = nNext;
				while (ITEMSTypeIsA(sgtOldItemGfxCodes[j].eType, 45) && ITEMSTypeIsA(ptItem->type, 45) || ITEMSTypeIsA(sgtOldItemGfxCodes[j].eType, 50) && ITEMSTypeIsA(ptItem->type, 50) || sgtItemGfxCodes[j].dwCode)
					j++;
				if (j >= (int)arrsize(sgtItemGfxCodes))
					j = nNext;
				sgtItemGfxCodes[j].dwCode = dwCode;
				sgtItemGfxCodes[j].eType = ptItem->type;
				if (nNext == j)
					nNext++;
			}
		}
		sgnItemGfxCodes = arrsize(sgtItemGfxCodes);
	}
}

static DWORD INVENTORYGetItemGfxIndex(DWORD dwAltCode, DWORD dwCode)
{
	DWORD i;

	INVENTORYInitItemGfxCodes();
	for (i = 1; i < arrsize(sgtItemGfxCodes); i++)
	{
		if (sgtItemGfxCodes[i].dwCode == dwAltCode || sgtItemGfxCodes[i].dwCode == dwCode)
			return i;
	}
	return 0;
}

static void __fastcall INVENTORYWriteSaveHeaderWeapon(HUNIT hUnit, PTSAVEHEADER ptSaveHeader, HUNIT hItem);

static void INVENTORYGetItemArmTypes(HUNIT hItem, BYTE *pbArmTypes)
{
	PTITEMSTXT ptStats;
	BYTE *pbSrc;
	int i;

	if (hItem != NULL)
	{
		ptStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 2806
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
	int nIndex;
	BYTE *pbByte;
	DWORD dwClassId;

	ptInventory = (PTINVENTORY)hUnit->ptInventory;
	hLoc5 = INVENTORYGetBodyLocItem(ptInventory, 5);
	hLoc6 = INVENTORYGetBodyLocItem(ptInventory, 6);
	dwClassId = hItem->dwClassId;
	ptItemStats = ItemTblsGetItemStats(dwClassId);
#line 3355
	D2ASSERT(ptItemStats);
	bSlot = ITEMSGetTypeComponent(hItem);
	nIndex = INVENTORYGetItemGfxIndex(ptItemStats->alternategfx, ptItemStats->code);
	if (nIndex == 0)
	{
		if (bSlot < 16)
		{
			ptSaveHeader->abComponentGfx[bSlot] = 255;
			ptSaveHeader->abComponentColors[bSlot] = 255;
		}
		return;
	}
	if (hItem == hLoc5)
		bSlot = 5;
	else if (hItem == hLoc6)
		bSlot = 6;
	else if (bSlot >= 16)
		return;
	ptSaveHeader->abComponentGfx[bSlot] = (BYTE)nIndex;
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
	int nIndex;
	BYTE *pbByte;

	for (ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hUnit->ptInventory); ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (hItem->dwMode != 1)
			continue;
		ptItemStats = ItemTblsGetItemStats(hItem->dwClassId);
#line 3433
		D2ASSERT(ptItemStats);
		bCategory = ITEMSGetCategory(hItem);
		if (bCategory == 1 || bCategory == 4 || bCategory == 5)
		{
			if (ITEMSTypeIsA(ptItemStats->type, 75))
				continue;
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
			nIndex = 0;
			if ((int)hItem->dwClassId > 0)
				nIndex = INVENTORYGetItemGfxIndex(ptArmType->token, ptArmType->token);
			if (nIndex != 0)
			{
				if (i < 16)
				{
				ptSaveHeader->abComponentGfx[i] = (BYTE)nIndex;
				pbByte = &ptSaveHeader->abComponentColors[i];
				if (ITEMSGetColorTransform(hUnit, hItem, pbByte, 0) == NULL)
					*pbByte = 255;
				else
					(*pbByte)++;
				}
			}
			else if (i < 16)
			{
				ptSaveHeader->abComponentGfx[i] = 255;
				ptSaveHeader->abComponentColors[i] = 255;
			}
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
	int nIndex;

#line 3244
	D2ASSERT(hUnit);
#line 3245
	D2ASSERT(hItem);
#line 3246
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
#line 3269
			D2ASSERT(ptStats);
			nIndex = INVENTORYGetItemGfxIndex(ptStats->alternategfx, ptStats->code);
			if (nIndex <= 0)
			{
				ptSaveHeader->abComponentGfx[6] = 255;
				ptSaveHeader->abComponentColors[6] = 255;
			}
			else
				ptSaveHeader->abComponentGfx[6] = (BYTE)nIndex;
		}
		else
		{
#line 3301
			D2ASSERT(0);
		}
	}
	else if (dwCode == 544698210 && bSlot == 6)
	{
		int nItem;

		ptStats = ItemTblsFindItemByCode(1953065984, &nItem);
		if (ptStats != NULL)
		{
			nIndex = INVENTORYGetItemGfxIndex(ptStats->alternategfx, ptStats->code);
			if (nIndex == 0)
			{
				ptSaveHeader->abComponentGfx[5] = 255;
				ptSaveHeader->abComponentColors[5] = 255;
			}
			else
				ptSaveHeader->abComponentGfx[5] = (BYTE)nIndex;
		}
	}
}

void __stdcall INVENTORYNothing(DWORD dwUnused1, DWORD dwUnused2)
{
}


static BOOL INVENTORYTestTwoWeapons(HUNIT hUnit, HUNIT hItem, HUNIT hOther)
{
	if (hUnit->eType != UNIT_PLAYER)
		return FALSE;
	if (hUnit->dwClassId == 4)
		return TRUE;
	if (hUnit->dwClassId == 6 && ITEMSIsA(hItem, 67) && ITEMSIsA(hOther, 67))
		return TRUE;
	return FALSE;
}

static BOOL __fastcall INVENTORYTestHandsCompatible(HUNIT hUnit, HUNIT hItem, HUNIT hOther)
{
	if (hItem == NULL)
		return TRUE;
	if (hOther == NULL)
		return TRUE;
	if ((ITEMSGetShoots(hItem) && ITEMSIsA(hOther, ITEMSGetShoots(hItem))) || (ITEMSGetShoots(hOther) && ITEMSIsA(hItem, ITEMSGetShoots(hOther))))
		return TRUE;
	if (ITEMSGetQuiver(hItem) || ITEMSGetQuiver(hOther))
		return FALSE;
	if (ITEMSGetTypeTwoHanded(hItem) && !ITEMSTestOneOrTwoHanded(hUnit, hItem))
		return FALSE;
	if (ITEMSGetTypeTwoHanded(hOther) && !ITEMSTestOneOrTwoHanded(hUnit, hOther))
		return FALSE;
	if (ITEMSIsA(hItem, 45) && ITEMSIsA(hOther, 45))
		return INVENTORYTestTwoWeapons(hUnit, hItem, hOther);
	if (ITEMSIsA(hItem, 45) || ITEMSIsA(hOther, 45))
		return TRUE;
	return FALSE;
}

static int __fastcall INVENTORYTestHandPlace(HUNIT hUnit, int nLoc, HUNIT hItem, HUNIT hCur, HUNIT hOther, BOOL fNoFitTest)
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

					nRecord = UnitGetInvRecordIndex(hUnit, 0, TRUE);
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
	int nResult;

	switch (nLoc)
	{
	case 0:
		return 0;
	case 4:
	case 5:
		ptInventory = (PTINVENTORY)hUnit->ptInventory;
		hCur = INVENTORYGetLocSlot(ptInventory, nLoc);
		hOther = INVENTORYGetLocSlot(ptInventory, nLoc == 5 ? 4 : 5);
		nResult = INVENTORYTestHandPlace(hUnit, nLoc, hItem, hCur, hOther, fNoFitTest);
		break;
	case 11:
	case 12:
		ptInventory = (PTINVENTORY)hUnit->ptInventory;
		hCur = INVENTORYGetLocSlot(ptInventory, nLoc);
		hOther = INVENTORYGetLocSlot(ptInventory, nLoc == 12 ? 11 : 12);
		return INVENTORYTestHandPlace(hUnit, nLoc, hItem, hCur, hOther, fNoFitTest);
	default:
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
		return 0;
	}
	return nResult;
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
#line 3802
		D2FREEPOOL(ptInventory->pPool, ptNode);
		ptInventory->nEntries--;
	}
#line 3806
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

	nRecord = UnitGetInvRecordIndex(hUnit, 0, TRUE);
	InvTblsGetGrid(nRecord, 0, (struct INVGRIDTXT *)&tGrid);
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
#line 3890
	D2ASSERT(ptInventory);
#line 3891
	D2ASSERT(ptInventory->ptLocInfo);
#line 3893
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

	DWORD dwRecord = UnitGetInvRecordIndex(hUnit, 0, TRUE);
	InvTblsGetGrid(dwRecord, 0, (struct INVGRIDTXT *)&tGrid);
	ptNode = (PTINVLISTNODE)INVENTORYGetCategoryListHead((PTINVENTORY)hUnit->ptInventory);
#line 3840
	D2ASSERT(ptInventory);
#line 3841
	D2ASSERT(ptInventory->ptLocInfo);
	for (; ptNode != NULL; ptNode = INVENTORYNodeGetNext(ptNode))
	{
		hItem = INVENTORYNodeGetKeyA(ptNode);
		if (ITEMSDataGetPage(hItem) != 0)
			continue;
		nX = (int)UnitGetX(hItem);
		nY = (int)UnitGetY(hItem);
#line 3851
		ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
		for (y = nY; y < nY + bHeight; y++)
		{
			for (x = nX; x < nX + bWidth; x++)
				ptInventory->ptLocInfo->ahGrid[0][y][x] = (HUNIT)-1;
		}
	}
}

static HUNIT INVENTORYFindAcceptedSlot(PTINVENTORY ptInventory)
{
	HUNIT hSlot;
	PTINVLISTNODE hFound;
	int i;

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
