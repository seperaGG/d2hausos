#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Direct3D\\Src\\d3dSubtileCache.cpp"
#include "d3dCaches.h"
#include "Storm.h"
#include "D2Direct3DImports.h"
#include "Macros.h"
#include "d3dMinMax.h"

#define INVALID_HARDWARE_ADDRESS 0

static inline D3DCACHEITEM *D3DSubtileUsedPopFront(D3DCACHE *tCache)
{
	D3DCACHEITEM *ptItem;

	if (!tCache->pUsedHead)
		return NULL;
	ptItem = (D3DCACHEITEM *)tCache->pUsedHead;
	tCache->pUsedHead = ptItem->ptNext;
	if (tCache->pUsedHead)
		((D3DCACHEITEM *)tCache->pUsedHead)->ptPrev = NULL;
	else
		tCache->pUsedTail = NULL;
	ptItem->ptNext = NULL;
	ptItem->ptPrev = NULL;
	return ptItem;
}

static inline D3DCACHEITEM *D3DSubtileFreePopFront(D3DCACHE *tCache)
{
	D3DCACHEITEM *ptItem;

	if (!tCache->pFreeHead)
		return NULL;
	ptItem = (D3DCACHEITEM *)tCache->pFreeHead;
	tCache->pFreeHead = ptItem->ptNext;
	if (tCache->pFreeHead)
		((D3DCACHEITEM *)tCache->pFreeHead)->ptPrev = NULL;
	else
		tCache->pFreeTail = NULL;
	ptItem->ptNext = NULL;
	ptItem->ptPrev = NULL;
	return ptItem;
}

static inline void D3DSubtileUsedPushBack(D3DCACHE *tCache, D3DCACHEITEM *ptItem)
{
	if (!tCache->pUsedHead)
	{
		tCache->pUsedHead = ptItem;
		tCache->pUsedTail = ptItem;
	}
	else
	{
		((D3DCACHEITEM *)tCache->pUsedTail)->ptNext = ptItem;
		ptItem->ptPrev = (D3DCACHEITEM *)tCache->pUsedTail;
		tCache->pUsedTail = ptItem;
	}
}

static inline void D3DSubtileFreePushBack(D3DCACHE *tCache, D3DCACHEITEM *ptItem)
{
	if (!tCache->pFreeHead)
	{
		tCache->pFreeHead = ptItem;
		tCache->pFreeTail = ptItem;
	}
	else
	{
		((D3DCACHEITEM *)tCache->pFreeTail)->ptNext = ptItem;
		ptItem->ptPrev = (D3DCACHEITEM *)tCache->pFreeTail;
		tCache->pFreeTail = ptItem;
	}
}

static inline D3DCACHEITEM *D3DSubtileListRemove(D3DCACHE *tCache, int nIndex)
{
	D3DCACHEITEM *ptItem;

	if (!tCache->pUsedHead)
		return NULL;
	ptItem = (D3DCACHEITEM *)tCache->tItems + nIndex;
	if (ptItem == (D3DCACHEITEM *)tCache->pUsedHead)
		return D3DSubtileUsedPopFront(tCache);
	if (ptItem == (D3DCACHEITEM *)tCache->pUsedTail)
	{
		tCache->pUsedTail = ((D3DCACHEITEM *)tCache->pUsedTail)->ptPrev;
		((D3DCACHEITEM *)tCache->pUsedTail)->ptNext = NULL;
	}
	else
	{
		ptItem->ptPrev->ptNext = ptItem->ptNext;
		ptItem->ptNext->ptPrev = ptItem->ptPrev;
	}
	ptItem->ptNext = NULL;
	ptItem->ptPrev = NULL;
	return ptItem;
}

DWORD __fastcall D3DSubtileCacheInit(D3DCACHE *tCache, DWORD dwBase, DWORD dwLimit, DWORD dwItemBytes)
{
	D3DCACHEITEM *ptItem;
	DWORD dwArrayBytes;
	int i;

	tCache->nMaxNumItems = (dwLimit - dwBase) / dwItemBytes;
	tCache->nMaxNumItems = D3DIntMin(2048, tCache->nMaxNumItems);
	dwArrayBytes = tCache->nMaxNumItems * sizeof(D3DCACHEITEM);
#line 45
	tCache->tItems = D2ALLOC2(dwArrayBytes);
#line 46
	D2ASSERT(tCache->tItems);
	memset(tCache->tItems, 0, dwArrayBytes);
	for (i = 0; i <= tCache->nMaxNumItems - 1; i++)
	{
		ptItem = (D3DCACHEITEM *)tCache->tItems + i;
		ptItem->nIndex = i;
		if (i < tCache->nMaxNumItems - 1)
			ptItem->ptNext = (D3DCACHEITEM *)tCache->tItems + (i + 1);
		if (i > 0)
			ptItem->ptPrev = (D3DCACHEITEM *)tCache->tItems + (i - 1);
		if (!D3DCreateDeviceTexture(&ptItem->lpddsDeviceSurface, &ptItem->lptexDevice, 32, 32))
		{
			if (ptItem->ptPrev)
				ptItem->ptPrev->ptNext = NULL;
			tCache->nMaxNumItems = i;
#line 73
			D2ASSERT(tCache->nMaxNumItems);
			break;
		}
	}
	tCache->nNumItems = 0;
	tCache->pUsedHead = NULL;
	tCache->pUsedTail = NULL;
	tCache->pFreeHead = tCache->tItems;
	tCache->pFreeTail = (D3DCACHEITEM *)tCache->tItems + (tCache->nMaxNumItems - 1);
	return tCache->nMaxNumItems * dwItemBytes + dwBase;
}

static inline int D3DSubtileCacheTake(D3DCACHE *tCache)
{
	D3DCACHEITEM *ptItem;

	if (tCache->nNumItems == tCache->nMaxNumItems)
		return 0;
	ptItem = D3DSubtileFreePopFront(tCache);
	D3DSubtileUsedPushBack(tCache, ptItem);
	tCache->nNumItems++;
	return ptItem->nIndex + 1;
}

static inline void D3DSubtileCacheEvict(D3DCACHE *tCache)
{
	D3DCACHEITEM *ptItem;

	if (!tCache->nNumItems)
		return;
	ptItem = D3DSubtileUsedPopFront(tCache);
	if (ptItem)
	{
		if (ptItem->pOwner)
		{
			((D2TILECOMP *)ptItem->pOwner)->sCacheIndex = 0;
			ptItem->pOwner = NULL;
		}
		D3DSubtileFreePushBack(tCache, ptItem);
	}
	tCache->nNumItems--;
}

void __fastcall D3DSubtileCacheFlush(D3DCACHE *tCache, BOOL fWhole)
{
	D3DCACHEITEM *ptItem;
	int i;

#line 96
	D2ASSERT(tCache);
	if (!tCache->tItems)
	{
#line 99
		D2ASSERT(tCache->nNumItems == 0);
		return;
	}
	for (i = 0; i <= tCache->nMaxNumItems - 1; i++)
	{
		ptItem = (D3DCACHEITEM *)tCache->tItems + i;
		if (ptItem->lptexDevice)
		{
			ptItem->lptexDevice->lpVtbl->field_08(ptItem->lptexDevice);
			ptItem->lptexDevice = NULL;
		}
		if (ptItem->lpddsDeviceSurface)
		{
			ptItem->lpddsDeviceSurface->lpVtbl->field_08(ptItem->lpddsDeviceSurface);
			ptItem->lpddsDeviceSurface = NULL;
		}
	}
	if (fWhole)
	{
		while (tCache->nNumItems)
			D3DSubtileCacheEvict(tCache);
	}
	if (tCache->tItems)
	{
#line 130
		D2FREE2(tCache->tItems);
		tCache->tItems = NULL;
	}
	memset(tCache, 0, sizeof(D3DCACHE));
}

int __fastcall D3DSubtileCacheAlloc(D3DCACHE *tCache)
{
	int nIndex;

	nIndex = D3DSubtileCacheTake(tCache);
	while (nIndex == 0)
	{
		D3DSubtileCacheEvict(tCache);
		nIndex = D3DSubtileCacheTake(tCache);
	}
	return nIndex;
}

void __fastcall D3DSubtileCacheTouch(D3DCACHE *tCache, int nIndex)
{
	D3DCACHEITEM *ptItem;

	if (tCache->nNumItems <= 1)
		return;
#line 199
	D2ASSERT(nIndex!= INVALID_HARDWARE_ADDRESS);
#line 200
	D2ASSERT(nIndex <= tCache->nMaxNumItems);
#line 201
	D2ASSERT(nIndex >= 1);
	ptItem = D3DSubtileListRemove(tCache, nIndex - 1);
	D3DSubtileUsedPushBack(tCache, ptItem);
}

void __fastcall D3DSubtileCacheFree(D3DCACHE *tCache, int nIndex)
{
	D3DCACHEITEM *ptItem;

	if (!tCache->nNumItems)
		return;
	ptItem = D3DSubtileListRemove(tCache, nIndex);
	if (ptItem)
	{
		if (ptItem->pOwner)
		{
			((D2TILECOMP *)ptItem->pOwner)->sCacheIndex = 0;
			ptItem->pOwner = NULL;
		}
		D3DSubtileFreePushBack(tCache, ptItem);
	}
	tCache->nNumItems--;
}

void __fastcall D3DSubtileCacheSetPalette(D3DCACHE *tCache, void *ptPalette)
{
	D3DCACHEITEM *ptItem;
	HRESULT hResult;
	int i;

	if (!ptPalette)
		return;
	for (i = 0; i < tCache->nMaxNumItems - 1; i++)
	{
		ptItem = (D3DCACHEITEM *)tCache->tItems + i;
		if (!ptItem->lpddsDeviceSurface)
			continue;
		hResult = ptItem->lpddsDeviceSurface->lpVtbl->pfnSetPalette(ptItem->lpddsDeviceSurface, ptPalette);
		if (hResult)
		{
			D3DLogDDError("SetPalette (subtile surface)", hResult);
			return;
		}
	}
}
