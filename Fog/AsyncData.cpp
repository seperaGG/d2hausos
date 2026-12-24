#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\Fog\\Src\\AsyncData.cpp"
#include "FogLocal.h"
#include <time.h>
#include "FogLocalAsync.h"
#include <string.h>
#include "ErrorManager.h"
#include "mem.h"
#include "D2Macros.h"

#define TEST_FLAG(dwFlags, dwFlag) ((dwFlags) & (dwFlag))
#define ASYNC_DATA_FLAGS_LOADED 1
#define ASYNC_DATA_FLAGS_OWNS_BUFFER 2
#define ASYNC_DATA_FLAGS_POSTPONED 8
#define ASYNC_DATA_FLAGS_DEBUG_TAG_MASK 0xfffffff0
#define ASYNC_DATA_FLAGS_DEBUG_TAG 1098086752
#define ASYNC_DATA_PRIORITY_NORMAL 0

struct ASYNCEVENT
{
	HANDLE hEvent;
	BOOL fFree;
	struct ASYNCDATA *ptAsyncData;
};

struct ASYNCDATA
{
	HANDLE hStormFile;
	DWORD dwMemPool;
	OVERLAPPED tOverlapped;
	DWORD adwCallback[7];
	ASYNCEVENT *ptEvent;
	BYTE *ptBuffer;
	DWORD dwSize;
	int nPriority;
	DWORD dwFlags;
	int nPostponedPriority;
	ASYNCDATA *ptNextPostponed;
};

static int sgnPostponedPriorityChanges = 0;
static ASYNCDATA *sgptPostponedAsyncData = 0;
static BOOL sgfAsyncDataEnabled = 0;
static DWORD sgdwAsyncEvents = 0;
static ASYNCEVENT *sgptAsyncEventArray = 0;

void __fastcall AsyncDataInit(BOOL fEnable)
{
	int i;
	ASYNCEVENT *ptEvent;

#line 123
	D2ASSERT(!sgfAsyncDataEnabled);
	SFileSetAsyncRate(262144);
	SFileSetDataChunkSize(16384);
	if (!fEnable)
		return;
#line 136
	sgptAsyncEventArray = (ASYNCEVENT *)D2ALLOC2(1024 * sizeof(ASYNCEVENT));
#line 137
	D2ASSERT(sgptAsyncEventArray);
	for (i = 0; i < 256; i++)
	{
		ptEvent = &sgptAsyncEventArray[i];
		ptEvent->hEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
		ptEvent->fFree = TRUE;
	}
	sgdwAsyncEvents = 256;
	sgfAsyncDataEnabled = TRUE;
}

void __fastcall AsyncDataShutdown(void)
{
	ASYNCEVENT *ptEvent;
	DWORD i;

	if (sgptAsyncEventArray)
	{
		for (i = 0; i < sgdwAsyncEvents; i++)
		{
			ptEvent = &sgptAsyncEventArray[i];
			if (ptEvent && ptEvent->hEvent)
			{
				CloseHandle(ptEvent->hEvent);
				ptEvent->hEvent = NULL;
			}
		}
#line 174
		D2FREE2(sgptAsyncEventArray);
		sgptAsyncEventArray = NULL;
		sgdwAsyncEvents = 0;
	}
	sgfAsyncDataEnabled = FALSE;
}

void __fastcall AsyncDataComplete(ASYNCDATA *ptAsyncData)
{
	ASYNCEVENT *ptEvent;

	if (TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_LOADED))
		return;
	ptEvent = ptAsyncData->ptEvent;
	if (ptEvent)
	{
		ResetEvent(ptEvent->hEvent);
		ptEvent->fFree = TRUE;
		ptEvent->ptAsyncData = NULL;
		ptAsyncData->ptEvent = NULL;
	}
	if (ptAsyncData->hStormFile)
	{
		SafesockCloseStormFile(ptAsyncData->hStormFile);
		ptAsyncData->hStormFile = 0;
	}
	ptAsyncData->dwFlags |= ASYNC_DATA_FLAGS_LOADED;
	if (ptAsyncData->adwCallback[5])
	{
#line 215
		D2FREEPOOL(ptAsyncData->dwMemPool, ptAsyncData->ptBuffer);
		ptAsyncData->ptBuffer = (BYTE *)ptAsyncData->adwCallback[5];
		ptAsyncData->dwSize = ptAsyncData->adwCallback[6];
		memset(ptAsyncData->adwCallback, 0, sizeof(ptAsyncData->adwCallback));
	}
}

ASYNCEVENT *__fastcall AsyncDataGetFreeEvent(void)
{
	ASYNCEVENT *ptEvent;
	DWORD i;

	if (!sgfAsyncDataEnabled)
		return NULL;
	for (i = 0; i < sgdwAsyncEvents; i++)
	{
		ptEvent = &sgptAsyncEventArray[i];
		if (ptEvent->fFree)
		{
			ptEvent->fFree = FALSE;
			return ptEvent;
		}
	}
	for (i = 0; i < sgdwAsyncEvents; i++)
	{
		ptEvent = &sgptAsyncEventArray[i];
		if (WaitForSingleObject(ptEvent->hEvent, 0) == WAIT_OBJECT_0)
		{
			AsyncDataComplete(ptEvent->ptAsyncData);
			ptEvent->fFree = FALSE;
			return ptEvent;
		}
	}
	if (sgdwAsyncEvents < 1024)
	{
		ptEvent = &sgptAsyncEventArray[sgdwAsyncEvents++];
		ptEvent->hEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
		ptEvent->fFree = FALSE;
		return ptEvent;
	}
	return NULL;
}

ASYNCDATA *__fastcall AsyncDataLoad(void *pPool, const char *pszFile, BOOL fAsync, DWORD dwOffset, int nSize, BYTE *pbBuffer, DWORD *pCallback, int nPriority, const char *pszSrcFile, int nSrcLine)
{
	ASYNCDATA *ptAsyncData;
	int i;

#line 301
	ptAsyncData = (ASYNCDATA *)D2ALLOCPOOL(pPool, sizeof(ASYNCDATA));
	for (i = 0; i < (int)(sizeof(ASYNCDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptAsyncData)[i] = 0;
	ptAsyncData->dwFlags = ASYNC_DATA_FLAGS_DEBUG_TAG;
	if (!SafesockOpenStormFile(pszFile, &ptAsyncData->hStormFile))
	{
#line 311
		FogErrorManagerError(3, pszFile, D2_THIS_FILE, __LINE__);
		exit(-1);
	}
	ptAsyncData->dwMemPool = (DWORD)(INT_PTR)pPool;
	ptAsyncData->nPriority = nPriority;
	if (dwOffset && SafesockSetStormFilePointer(ptAsyncData->hStormFile, dwOffset, 0, 0) == (DWORD)-1)
	{
#line 325
		FogErrorManagerError(3, pszFile, D2_THIS_FILE, __LINE__);
		exit(-1);
	}
	if (nSize > 0)
		ptAsyncData->dwSize = nSize;
	else
		ptAsyncData->dwSize = SafesockGetStormFileSize(ptAsyncData->hStormFile, 0);
	if (pbBuffer)
	{
		ptAsyncData->ptBuffer = pbBuffer;
		ptAsyncData->dwFlags &= ~ASYNC_DATA_FLAGS_OWNS_BUFFER;
	}
	else
	{
		ptAsyncData->ptBuffer = (BYTE *)MemPoolAlloc((D2POOLSYSTEM *)pPool, ptAsyncData->dwSize, pszSrcFile, nSrcLine);
		ptAsyncData->dwFlags |= ASYNC_DATA_FLAGS_OWNS_BUFFER;
	}
	if (pCallback)
	{
		memcpy(ptAsyncData->adwCallback, pCallback, sizeof(ptAsyncData->adwCallback));

		pCallback = ptAsyncData->adwCallback;
	}
	if (fAsync && sgfAsyncDataEnabled)
	{
		ptAsyncData->ptEvent = AsyncDataGetFreeEvent();
		if (!ptAsyncData->ptEvent)
		{
			if (ptAsyncData->hStormFile)
			{
				SafesockCloseStormFile(ptAsyncData->hStormFile);
				ptAsyncData->hStormFile = 0;
			}
			if (TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_OWNS_BUFFER))
			{
#line 391
				D2FREEPOOL(pPool, ptAsyncData->ptBuffer);
			}
#line 393
			D2FREEPOOL(pPool, ptAsyncData);
			return NULL;
		}
		ptAsyncData->ptEvent->ptAsyncData = ptAsyncData;
		ptAsyncData->tOverlapped.hEvent = ptAsyncData->ptEvent->hEvent;
		ptAsyncData->tOverlapped.Offset = dwOffset;
		SafesockReadStormFile(ptAsyncData->hStormFile, ptAsyncData->ptBuffer, ptAsyncData->dwSize, 0, &ptAsyncData->tOverlapped, (FILECALLBACK *)pCallback, nPriority);
		return ptAsyncData;
	}
	SafesockReadStormFile(ptAsyncData->hStormFile, ptAsyncData->ptBuffer, ptAsyncData->dwSize, 0, 0, 0, nPriority);
	if (pCallback && pCallback[0])
		((void(__stdcall *)(BYTE *, DWORD, DWORD *))(INT_PTR)pCallback[0])(ptAsyncData->ptBuffer, ptAsyncData->dwSize, pCallback);
	AsyncDataComplete(ptAsyncData);
	return ptAsyncData;
}

BOOL __fastcall AsyncDataIsLoaded(ASYNCDATA *ptAsyncData)
{
#line 449
	D2ASSERT(ptAsyncData);
	D2ASSERT((ptAsyncData->dwFlags & ASYNC_DATA_FLAGS_DEBUG_TAG_MASK) == ASYNC_DATA_FLAGS_DEBUG_TAG);
	if (!TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_LOADED) && WaitForSingleObject(ptAsyncData->ptEvent->hEvent, 0) == WAIT_OBJECT_0)
		AsyncDataComplete(ptAsyncData);
	return TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_LOADED);
}

void __fastcall AsyncDataSetPriority(ASYNCDATA *ptAsyncData, int nPriority)
{
#line 472
	D2ASSERT(ptAsyncData);
	D2ASSERT((ptAsyncData->dwFlags & ASYNC_DATA_FLAGS_DEBUG_TAG_MASK) == ASYNC_DATA_FLAGS_DEBUG_TAG);
	D2ASSERT(nPriority <= ASYNC_DATA_PRIORITY_NORMAL);
	if (sgnPostponedPriorityChanges > 0)
	{
		if (TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_POSTPONED))
		{
			if (nPriority > ptAsyncData->nPriority)
				ptAsyncData->nPriority = nPriority;
		}
		else
		{
			ptAsyncData->nPostponedPriority = ptAsyncData->nPriority;
			ptAsyncData->nPriority = nPriority;
			ptAsyncData->dwFlags |= ASYNC_DATA_FLAGS_POSTPONED;
			ptAsyncData->ptNextPostponed = sgptPostponedAsyncData;
			sgptPostponedAsyncData = ptAsyncData;
		}
	}
	else if (nPriority != ptAsyncData->nPriority)
	{
		ptAsyncData->nPriority = nPriority;
		SFilePrioritizeRequest(ptAsyncData->ptBuffer, nPriority);
	}
}

static __inline void AsyncDataClearFlags(ASYNCDATA *ptAsyncData, DWORD dwFlags)
{
	ptAsyncData->dwFlags &= ~dwFlags;
}

void __fastcall AsyncDataPostponePriorityChanges(BOOL fPostpone)
{
	ASYNCDATA *ptAsyncData;
	ASYNCDATA *ptNext;

	if (fPostpone)
	{
		sgnPostponedPriorityChanges++;
		return;
	}
#line 527
	D2ASSERT(sgnPostponedPriorityChanges > 0);
	if (--sgnPostponedPriorityChanges)
		return;
	for (ptAsyncData = sgptPostponedAsyncData; ptAsyncData; ptAsyncData = ptNext)
	{
		ptNext = ptAsyncData->ptNextPostponed;
		if (ptAsyncData->nPriority != ptAsyncData->nPostponedPriority)
			SFilePrioritizeRequest(ptAsyncData->ptBuffer, ptAsyncData->nPriority);
		AsyncDataClearFlags(ptAsyncData, ASYNC_DATA_FLAGS_POSTPONED);
		ptAsyncData->nPostponedPriority = 0;
		ptAsyncData->ptNextPostponed = NULL;
	}
	sgptPostponedAsyncData = NULL;
}

void __fastcall AsyncDataWait(ASYNCDATA *ptAsyncData)
{
	DWORD dwRet;

#line 560
	D2ASSERT(ptAsyncData);
	D2ASSERT((ptAsyncData->dwFlags & ASYNC_DATA_FLAGS_DEBUG_TAG_MASK) == ASYNC_DATA_FLAGS_DEBUG_TAG);
	if (!TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_LOADED) && WaitForSingleObject(ptAsyncData->ptEvent->hEvent, 0) == WAIT_OBJECT_0)
		AsyncDataComplete(ptAsyncData);
	if (TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_LOADED))
		return;
	SFilePrioritizeRequest(ptAsyncData->ptBuffer, 1);
	dwRet = WaitForSingleObject(ptAsyncData->ptEvent->hEvent, INFINITE);
#line 582
	D2ASSERT(dwRet == WAIT_OBJECT_0);
	AsyncDataComplete(ptAsyncData);
}

BYTE *__fastcall AsyncDataGetBuffer(ASYNCDATA *ptAsyncData)
{
#line 605
	D2ASSERT(ptAsyncData);
	D2ASSERT((ptAsyncData->dwFlags & ASYNC_DATA_FLAGS_DEBUG_TAG_MASK) == ASYNC_DATA_FLAGS_DEBUG_TAG);
	if (!TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_LOADED))
		AsyncDataWait(ptAsyncData);
#line 612
	D2ASSERT(TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_LOADED));
	return ptAsyncData->ptBuffer;
}

DWORD __fastcall AsyncDataGetSize(ASYNCDATA *ptAsyncData)
{
#line 623
	D2ASSERT(ptAsyncData);
	D2ASSERT((ptAsyncData->dwFlags & ASYNC_DATA_FLAGS_DEBUG_TAG_MASK) == ASYNC_DATA_FLAGS_DEBUG_TAG);
	return ptAsyncData->dwSize;
}

void __fastcall AsyncDataSetBuffer(ASYNCDATA *ptAsyncData, int nUnused, BYTE *pbBuffer, DWORD dwSize)
{
#line 636
	D2ASSERT(ptAsyncData);
	D2ASSERT((ptAsyncData->dwFlags & ASYNC_DATA_FLAGS_DEBUG_TAG_MASK) == ASYNC_DATA_FLAGS_DEBUG_TAG);
#line 639
	D2ASSERT(TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_LOADED));
#line 642
	D2FREEPOOL(ptAsyncData->dwMemPool, ptAsyncData->ptBuffer);
	ptAsyncData->ptBuffer = pbBuffer;
	ptAsyncData->dwSize = dwSize;
}

void __fastcall AsyncDataFree(ASYNCDATA *ptAsyncData)
{
	ASYNCDATA **pptLink;

#line 654
	D2ASSERT(ptAsyncData);
	D2ASSERT((ptAsyncData->dwFlags & ASYNC_DATA_FLAGS_DEBUG_TAG_MASK) == ASYNC_DATA_FLAGS_DEBUG_TAG);
	if (TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_POSTPONED))
	{
		for (pptLink = &sgptPostponedAsyncData; pptLink; pptLink = &(*pptLink)->ptNextPostponed)
		{
			if (*pptLink == ptAsyncData)
			{
				*pptLink = ptAsyncData->ptNextPostponed;
				break;
			}
		}
	}
	if (!AsyncDataIsLoaded(ptAsyncData))
	{
		SFileCancelRequest(ptAsyncData->ptBuffer);
		WaitForSingleObject(ptAsyncData->ptEvent->hEvent, INFINITE);
		AsyncDataComplete(ptAsyncData);
	}
	if (TEST_FLAG(ptAsyncData->dwFlags, ASYNC_DATA_FLAGS_OWNS_BUFFER))
	{
#line 705
		D2ASSERT(ptAsyncData->ptBuffer);
#line 708
		D2FREEPOOL(ptAsyncData->dwMemPool, ptAsyncData->ptBuffer);
		ptAsyncData->ptBuffer = NULL;
		ptAsyncData->dwFlags &= ~ASYNC_DATA_FLAGS_DEBUG_TAG_MASK;
	}
#line 715
	D2FREEPOOL(ptAsyncData->dwMemPool, ptAsyncData);
}

BOOL __fastcall AsyncDataNothing(void)
{
	return FALSE;
}
