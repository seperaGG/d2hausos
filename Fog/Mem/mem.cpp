#define D2_THIS_FILE "C:\\D2\\Source\\Fog\\Src\\Mem\\mem.cpp"
#include "FogLocal.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mem.h"
#include "StormImports.h"
#include "FogLocalSafesock.h"
#include "D2Macros.h"

#define D2POOL_MAX_POOLS	40

void __cdecl ErrorManagerLog(const char *pszFormat, ...);
void __cdecl ErrorManagerLogText(const char *pszFormat, ...);

extern "C" const DWORD gdwBitMasks[32];
extern "C" const DWORD gdwInvBitMasks[32];

#define SETBITDWORD(pdw, n)		((pdw)[(n) >> 5] |= gdwBitMasks[(n) & 31])
#define CLEARBITDWORD(pdw, n)	((pdw)[(n) >> 5] &= gdwInvBitMasks[(n) & 31])

#define D2POOL_DEBUG_MAGIC	0xD2D2D2D2
#define D2POOL_LARGE_HASH	1023
#define D2POOL_MAX_STATS	16384
#define D2POOL_STAT_HASH	1024

struct D2POOL;

struct TD2PoolDebugHeader
{
	DWORD		dwHdrTop;
	const char	*pszFile;
	int			nLine;
	int			nActualSize;
	DWORD		dwHdrBottom;
};

struct TD2PoolFreeAllocHdr
{
	DWORD		dwHdrTop;
	const char	*pszFile;
	int			nLine;
	int			nActualSize;
	TD2PoolFreeAllocHdr	*pNext;
	DWORD		dwHdrBottom;
};

struct D2POOLSTAT
{
	const char	*pszFile;
	int			nLine;
	int			nAllocs;
	int			nFrees;
	D2POOLSTAT	*pNext;
};

struct D2POOLSOURCE
{
	const char	*pszFile;
	int			nLine;
};

struct D2POOLBLOCK
{
 	BYTE		*pbElements;
 	DWORD		*pUsageTable;
 	int			nUsedElements;
 	D2POOLBLOCK	*ptPrev;
 	D2POOLBLOCK	*ptNext;
 	D2POOL		*ptPool;
};

struct D2POOL
{
 	CRITICAL_SECTION	tLock;
 	int			nElementSize;
 	int			nMemBlocksPerPool;
 	int			nBlockBytes;
 	int			nNumPoolBlocks;
 	int			nWastedBytes;
 	D2POOLBLOCK	*ptHead;
 	D2POOLBLOCK	*pTail;
};

struct D2POOLTREE
{
 	D2POOLBLOCK	*ptPoolBlock;
 	BYTE		*pbElements;
};

struct D2POOLSYSTEM
{
 	BOOL		fDisabled;
 	CRITICAL_SECTION	tLock;
 	int			nPools;
 	D2POOL		*ptPools;
 	int			nNumTreeEntries;
 	int			nMaxPoolBlocks;
 	D2POOLTREE	*ptBlockTree;
 	TD2PoolFreeAllocHdr	*ptLargeBlocks[D2POOL_LARGE_HASH];
 	int			nPoolBytes;
 	int			nLargeBlocks;
 	int			nLargeBytes;
 	D2POOLSTAT	tStats[D2POOL_MAX_STATS];
 	int			nStats;
 	D2POOLSTAT	*ptStatHash[D2POOL_STAT_HASH];
 	DWORD		dwStatsTick;
 	int			nTotalAllocs;
 	int			nTotalFrees;
};

static const DWORD sgcdwPartialMasks[33] =
{
	0, 1, 3, 7, 15, 31, 63, 127,
	255, 511, 1023, 2047, 4095, 8191, 16383, 32767,
	65535, 131071, 262143, 524287, 1048575, 2097151, 4194303, 8388607,
	16777215, 33554431, 67108863, 134217727, 268435455, 536870911, 1073741823, 2147483647,
	0xFFFFFFFF,
};

static D2POOLSYSTEM sgtDefaultPoolSystem = { 0 };
static D2POOLSYSTEM *sgptDefaultPoolSystem = &sgtDefaultPoolSystem;
static BOOL sgfPoolSystemInit = 0;
DWORD gdwTraceUnfreedMemory = 0;

void __cdecl MemPoolSystemDestroy(D2POOLSYSTEM *ptPoolSystem);
DWORD __cdecl MemPoolSystemInit(D2POOLSYSTEM **pptPoolSystem, int nLargestSize, int nMaxPoolBlocks);

static __inline DWORD TESTBITDWORD(DWORD *pdw, int n)
{
	return pdw[n >> 5] & gdwBitMasks[n & 31];
}

static __inline int MemLargeHash(void *pBlock)
{
	return (int)(INT_PTR)pBlock % D2POOL_LARGE_HASH;
}

static __inline int MemBitLength(unsigned int nValue)
{
	if (!nValue)
		return 0;
	__asm bsr eax, nValue
	__asm inc eax
	__asm mov nValue, eax
	return nValue;
}

static __inline int MemGetPoolClass(int nSize)
{
	return nSize < 3 ? 1 : MemBitLength(nSize - 1);
}

#define MEMFIRSTCLEARBIT(nBit, dwWord) \
	{ \
		nBit = (dwWord); \
		__asm mov ebx, nBit \
		__asm not ebx \
		__asm bsf eax, ebx \
		__asm mov nBit, eax \
	}

void * __fastcall MemLargeAlloc(D2POOLSYSTEM *ptPoolSystem, int nSize, const char *pszFile, int nLine)
{
	TD2PoolFreeAllocHdr *pHdr;
	int nHash;

	pHdr = (TD2PoolFreeAllocHdr *)malloc(nSize + sizeof(TD2PoolFreeAllocHdr) + sizeof(DWORD));
	if (!pHdr)
		return NULL;
	pHdr->dwHdrTop = D2POOL_DEBUG_MAGIC;
	pHdr->pszFile = pszFile;
	pHdr->nLine = nLine;
	pHdr->nActualSize = nSize;
	pHdr->dwHdrBottom = D2POOL_DEBUG_MAGIC;
	nHash = MemLargeHash(pHdr);
	EnterCriticalSection(&ptPoolSystem->tLock);
	pHdr->pNext = ptPoolSystem->ptLargeBlocks[nHash];
	ptPoolSystem->ptLargeBlocks[nHash] = pHdr;
	ptPoolSystem->nLargeBytes += nSize;
	ptPoolSystem->nLargeBlocks++;
	LeaveCriticalSection(&ptPoolSystem->tLock);
	*(DWORD *)((BYTE *)(pHdr + 1) + nSize) = D2POOL_DEBUG_MAGIC;
	return pHdr + 1;
}

void __fastcall MemLargeFree(D2POOLSYSTEM *ptPoolSystem, void *pMemory, const char *pszFile, int nLine)
{
	TD2PoolFreeAllocHdr *pPrev;
	TD2PoolFreeAllocHdr *pHdr;
	int nHash;
	char szMessage[256];

	pMemory = (TD2PoolFreeAllocHdr *)pMemory - 1;
	pPrev = NULL;
	nHash = MemLargeHash(pMemory);
	EnterCriticalSection(&ptPoolSystem->tLock);
	for (pHdr = ptPoolSystem->ptLargeBlocks[nHash]; pHdr; pHdr = pHdr->pNext)
	{
		if (pHdr == pMemory)
		{
			if (!pPrev)
				ptPoolSystem->ptLargeBlocks[nHash] = pHdr->pNext;
			else
				pPrev->pNext = pHdr->pNext;
			ptPoolSystem->nLargeBytes -= pHdr->nActualSize;
			ptPoolSystem->nLargeBlocks--;
			LeaveCriticalSection(&ptPoolSystem->tLock);
#line 779
			D2ASSERT(pHdr->dwHdrTop == D2POOL_DEBUG_MAGIC);
			D2ASSERT(pHdr->dwHdrBottom == D2POOL_DEBUG_MAGIC);
			D2ASSERT(*(int *)( (char *)pHdr + sizeof(TD2PoolFreeAllocHdr) + pHdr->nActualSize ) == D2POOL_DEBUG_MAGIC);
			free(pMemory);
			return;
		}
		pPrev = pHdr;
	}
	LeaveCriticalSection(&ptPoolSystem->tLock);
	SStrPrintf(szMessage, sizeof(szMessage), "Unable to find pointer in free allocation hash -- file:%s  line:%d\n", pszFile, nLine);
#line 795
	D2WARNMSG(szMessage);
	free(pMemory);
}

void * __fastcall MemLargeRealloc(D2POOLSYSTEM *ptPoolSystem, void *pMemory, int nSize, const char *pszFile, int nLine)
{
	TD2PoolFreeAllocHdr *pPrev;
	TD2PoolFreeAllocHdr *pHdr;
	const char *pszOwnerFile;
	int nOwnerLine;
	int nHash;
	char szMessage[512];

	pMemory = (TD2PoolFreeAllocHdr *)pMemory - 1;
	pPrev = NULL;
	nHash = MemLargeHash(pMemory);
	EnterCriticalSection(&ptPoolSystem->tLock);
	for (pHdr = ptPoolSystem->ptLargeBlocks[nHash]; pHdr; pHdr = pHdr->pNext)
	{
		if (pHdr == pMemory)
		{
#line 828
			D2ASSERT(pHdr->dwHdrTop == D2POOL_DEBUG_MAGIC);
			D2ASSERT(pHdr->dwHdrBottom == D2POOL_DEBUG_MAGIC);
			D2ASSERT(*(int *)( (char *)pHdr + sizeof(TD2PoolFreeAllocHdr) + pHdr->nActualSize ) == D2POOL_DEBUG_MAGIC);
			if (!pPrev)
				ptPoolSystem->ptLargeBlocks[nHash] = pHdr->pNext;
			else
				pPrev->pNext = pHdr->pNext;
			ptPoolSystem->nLargeBytes -= pHdr->nActualSize;
			ptPoolSystem->nLargeBlocks--;
			pszOwnerFile = pHdr->pszFile;
			nOwnerLine = pHdr->nLine;
			pHdr = (TD2PoolFreeAllocHdr *)realloc(pMemory, nSize + sizeof(TD2PoolFreeAllocHdr) + sizeof(DWORD));
			if (!pHdr)
			{
				LeaveCriticalSection(&ptPoolSystem->tLock);
				return NULL;
			}
			ptPoolSystem->nLargeBytes += nSize;
			ptPoolSystem->nLargeBlocks++;
			nHash = MemLargeHash(pHdr);
			pHdr->pNext = ptPoolSystem->ptLargeBlocks[nHash];
			ptPoolSystem->ptLargeBlocks[nHash] = pHdr;
			LeaveCriticalSection(&ptPoolSystem->tLock);
			pHdr->dwHdrTop = D2POOL_DEBUG_MAGIC;
			pHdr->pszFile = pszOwnerFile;
			pHdr->nLine = nOwnerLine;
			pHdr->nActualSize = nSize;
			pHdr->dwHdrBottom = D2POOL_DEBUG_MAGIC;
			*(DWORD *)((BYTE *)(pHdr + 1) + nSize) = D2POOL_DEBUG_MAGIC;
			return pHdr + 1;
		}
		pPrev = pHdr;
	}
	LeaveCriticalSection(&ptPoolSystem->tLock);
	SStrPrintf(szMessage, sizeof(szMessage), "Realloc attempt: Unable to find pointer in free allocation hash.  Called from file:%s  line:%d\n", pszFile, nLine);
#line 884
	D2WARNMSG(szMessage);
	return NULL;
}

static __inline int MemPoolUsageBytes(D2POOL *pPool)
{
	return ((pPool->nMemBlocksPerPool + 31) >> 5) * sizeof(DWORD);
}

static __inline int MemPoolBlockBytes(D2POOL *pPool)
{
	return pPool->nBlockBytes + MemPoolUsageBytes(pPool) + sizeof(D2POOLBLOCK);
}

static __inline void __fastcall MemPoolTreeInsert(D2POOLSYSTEM *ptPoolSystem, D2POOLBLOCK *pPoolBlock);
static void __fastcall MemPoolValidate(D2POOL *pPool);
static D2POOLBLOCK * __fastcall MemPoolBlockNew(D2POOLSYSTEM *ptPoolSystem, D2POOL *pPool);
static int __fastcall MemFindFreeElement(DWORD *pdwUsage, int nElements);

static __inline void MemPoolStatAlloc(D2POOLSYSTEM *ptPoolSystem, const char *pszFile, int nLine)
{
	D2POOLSTAT *ptStat;
	int nHash;

	nHash = (int)(INT_PTR)(pszFile + nLine) & (D2POOL_STAT_HASH - 1);
	EnterCriticalSection(&ptPoolSystem->tLock);
	for (ptStat = ptPoolSystem->ptStatHash[nHash]; ptStat; ptStat = ptStat->pNext)
	{
		if (ptStat->pszFile == pszFile && ptStat->nLine == nLine)
		{
			ptStat->nAllocs++;
			ptPoolSystem->nTotalAllocs++;
			LeaveCriticalSection(&ptPoolSystem->tLock);
			return;
		}
	}
	ptStat = &ptPoolSystem->tStats[ptPoolSystem->nStats++];
	ptStat->pszFile = pszFile;
	ptStat->nLine = nLine;
	ptStat->nAllocs++;
	ptPoolSystem->nTotalAllocs++;
	ptStat->pNext = ptPoolSystem->ptStatHash[nHash];
	ptPoolSystem->ptStatHash[nHash] = ptStat;
	LeaveCriticalSection(&ptPoolSystem->tLock);
}

static __inline void MemPoolStatFree(D2POOLSYSTEM *ptPoolSystem, const char *pszFile, int nLine)
{
	D2POOLSTAT *ptStat;
	int nHash;

	nHash = (int)(INT_PTR)(pszFile + nLine) & (D2POOL_STAT_HASH - 1);
	EnterCriticalSection(&ptPoolSystem->tLock);
	for (ptStat = ptPoolSystem->ptStatHash[nHash]; ptStat; ptStat = ptStat->pNext)
	{
		if (ptStat->pszFile == pszFile && ptStat->nLine == nLine)
		{
			ptStat->nFrees++;
			ptPoolSystem->nTotalFrees++;
			LeaveCriticalSection(&ptPoolSystem->tLock);
			return;
		}
	}
	ptStat = &ptPoolSystem->tStats[ptPoolSystem->nStats++];
	ptStat->pszFile = pszFile;
	ptStat->nLine = nLine;
	ptStat->nFrees++;
	ptPoolSystem->nTotalFrees++;
	ptStat->pNext = ptPoolSystem->ptStatHash[nHash];
	ptPoolSystem->ptStatHash[nHash] = ptStat;
	LeaveCriticalSection(&ptPoolSystem->tLock);
}

static __inline int MemPoolLocateFree(D2POOLBLOCK **ppPoolBlock, D2POOL *pPool, D2POOLSYSTEM *ptPoolSystem)
{
	D2POOLBLOCK *pPoolBlock;
	int nBlockOffset;

	pPoolBlock = pPool->ptHead;
	if (!pPoolBlock)
	{
		pPoolBlock = MemPoolBlockNew(ptPoolSystem, pPool);
		pPool->ptHead = pPoolBlock;
		pPool->pTail = pPoolBlock;
		*ppPoolBlock = pPoolBlock;
		return 0;
	}
	if (pPoolBlock->nUsedElements < pPool->nMemBlocksPerPool)
	{
		nBlockOffset = MemFindFreeElement(pPoolBlock->pUsageTable, pPool->nMemBlocksPerPool);
		if (nBlockOffset >= 0)
		{
			*ppPoolBlock = pPoolBlock;
			return nBlockOffset;
		}
	}
	pPoolBlock = MemPoolBlockNew(ptPoolSystem, pPool);
	if (pPoolBlock)
	{
		pPoolBlock->ptNext = pPool->ptHead;
		pPool->ptHead->ptPrev = pPoolBlock;
		pPool->ptHead = pPoolBlock;
		MemPoolValidate(pPool);
	}
	*ppPoolBlock = pPoolBlock;
	return 0;
}

void * __fastcall MemPoolAlloc(D2POOLSYSTEM *ptPoolSystem, int nSize, const char *pszFile, int nLine)
{
	D2POOLSYSTEM *ptSystem;
	D2POOL *pPool;
	D2POOLBLOCK *pPoolBlock;
	int nBlockOffset;
	int nClass;
	TD2PoolDebugHeader *pDebugHdr;

	if (!ptPoolSystem)
		ptSystem = sgptDefaultPoolSystem;
	else
		ptSystem = ptPoolSystem;
	if (!sgfPoolSystemInit)
		MemPoolSystemInit(NULL, 262144, 32768);
	if (ptSystem->fDisabled)
		return MemLargeAlloc(ptSystem, nSize, pszFile, nLine);
	nClass = MemGetPoolClass(nSize);
	if (nClass > ptSystem->nPools)
		return MemLargeAlloc(ptSystem, nSize, pszFile, nLine);
	pPool = &ptSystem->ptPools[nClass - 1];
	EnterCriticalSection(&pPool->tLock);
	nBlockOffset = MemPoolLocateFree(&pPoolBlock, pPool, ptSystem);
#line 997
	D2ASSERT(nBlockOffset < pPool->nMemBlocksPerPool);
	if (!pPoolBlock)
	{
		LeaveCriticalSection(&pPool->tLock);
#line 1002
		D2WARNMSG("insufficient memory for allocation allowed by memory system");
		return NULL;
	}
	pPoolBlock->nUsedElements++;
#line 1008
	D2ASSERT(!TESTBITDWORD( pPoolBlock->pUsageTable, nBlockOffset ));
	SETBITDWORD(pPoolBlock->pUsageTable, nBlockOffset);
	if (pPoolBlock->nUsedElements >= pPool->nMemBlocksPerPool && pPoolBlock->ptNext && pPoolBlock->ptNext->nUsedElements < pPool->nMemBlocksPerPool)
	{
		if (!pPoolBlock->ptPrev)
			pPool->ptHead = pPoolBlock->ptNext;
		else
			pPoolBlock->ptPrev->ptNext = pPoolBlock->ptNext;
		if (pPoolBlock->ptNext)
			pPoolBlock->ptNext->ptPrev = pPoolBlock->ptPrev;
#line 1022
		D2ASSERT(pPool->pTail);
		pPool->pTail->ptNext = pPoolBlock;
		pPoolBlock->ptPrev = pPool->pTail;
		pPool->pTail = pPoolBlock;
		pPoolBlock->ptNext = NULL; }
	pDebugHdr = (TD2PoolDebugHeader *)(pPoolBlock->pbElements + pPool->nElementSize * nBlockOffset);
	pPool->nWastedBytes += pPool->nElementSize - nSize - sizeof(TD2PoolDebugHeader);
	LeaveCriticalSection(&pPool->tLock);
	pDebugHdr->dwHdrTop = D2POOL_DEBUG_MAGIC;
	memmove(&pDebugHdr->nActualSize, &pDebugHdr->pszFile, 0);
	pDebugHdr->dwHdrBottom = D2POOL_DEBUG_MAGIC;
	pDebugHdr->pszFile = pszFile;
	pDebugHdr->nActualSize = nSize;
	pDebugHdr->nLine = nLine;
	pDebugHdr++;
	if (nSize + (int)(sizeof(TD2PoolDebugHeader) + sizeof(int)) <= pPool->nElementSize)
		*(int *)((BYTE *)pDebugHdr + nSize) = D2POOL_DEBUG_MAGIC;
	MemPoolStatAlloc(ptSystem, pszFile, nLine);
	return pDebugHdr;
}

static int __fastcall MemFindFreeElement(DWORD *pdwUsage, int nElements)
{
	int nWords;
	int nBase;
	int nResult;
	int nBit;

	nWords = nElements >> 5;
	nBase = 0;
	nResult = -1;
	for (;;)
	{
		switch (nWords)
		{
		default:
			if (pdwUsage[7] != 0xFFFFFFFF)
			{
				MEMFIRSTCLEARBIT(nBit, pdwUsage[7]);
				return nBit + nBase + 224;
			}
		case 7:
			if (pdwUsage[6] != 0xFFFFFFFF)
			{
				MEMFIRSTCLEARBIT(nBit, pdwUsage[6]);
				return nBit + nBase + 192;
			}
		case 6:
			if (pdwUsage[5] != 0xFFFFFFFF)
			{
				MEMFIRSTCLEARBIT(nBit, pdwUsage[5]);
				return nBit + nBase + 160;
			}
		case 5:
			if (pdwUsage[4] != 0xFFFFFFFF)
			{
				MEMFIRSTCLEARBIT(nBit, pdwUsage[4]);
				return nBit + nBase + 128;
			}
		case 4:
			if (pdwUsage[3] != 0xFFFFFFFF)
			{
				MEMFIRSTCLEARBIT(nBit, pdwUsage[3]);
				return nBit + nBase + 96;
			}
		case 3:
			if (pdwUsage[2] != 0xFFFFFFFF)
			{
				MEMFIRSTCLEARBIT(nBit, pdwUsage[2]);
				return nBit + nBase + 64;
			}
		case 2:
			if (pdwUsage[1] != 0xFFFFFFFF)
			{
				MEMFIRSTCLEARBIT(nBit, pdwUsage[1]);
				return nBit + nBase + 32;
			}
		case 1:
			if (pdwUsage[0] != 0xFFFFFFFF)
			{
				MEMFIRSTCLEARBIT(nBit, pdwUsage[0]);
				return nBit + nBase;
			}
		case 0:
			break;
		}
		if (nWords <= 8)
			break;
		nWords -= 8;
		pdwUsage += 8;
		nBase += 256;
	}
	if (!((nElements & 31) && pdwUsage[nWords] != sgcdwPartialMasks[nElements & 31]))
		return nResult;
	MEMFIRSTCLEARBIT(nBit, pdwUsage[nWords]);
	nResult = (nWords << 5) + nBit + nBase;

	return nResult;
}

static __inline void __fastcall MemPoolTreeInsert(D2POOLSYSTEM *ptPoolSystem, D2POOLBLOCK *pPoolBlock)
{
	D2POOLTREE *ptTree;
	BYTE *pbKey;
	int nLow;
	int nHigh;
	int nMid;

	ptTree = ptPoolSystem->ptBlockTree;
	EnterCriticalSection(&ptPoolSystem->tLock);
	if (ptPoolSystem->nNumTreeEntries >= ptPoolSystem->nMaxPoolBlocks)
	{
#line 475
		D2WARN(0);
#line 476
		D2FATAL("Pool Blocks Overflowed");
	}
	ptPoolSystem->nPoolBytes += MemPoolBlockBytes(pPoolBlock->ptPool);
	nLow = 0;
	nHigh = ptPoolSystem->nNumTreeEntries;
	pbKey = pPoolBlock->pbElements;
	while (nLow < nHigh)
	{
		nMid = nLow + ((nHigh - nLow) >> 1);
		if (pbKey > ptTree[nMid].pbElements)
			nLow = nMid + 1;
		else
			nHigh = nMid;
	}
	if (nLow < ptPoolSystem->nNumTreeEntries)
		memmove(&ptTree[nLow + 1], &ptTree[nLow], (ptPoolSystem->nNumTreeEntries - nLow) * sizeof(D2POOLTREE));
	ptTree[nLow].ptPoolBlock = pPoolBlock;
	ptTree[nLow].pbElements = pPoolBlock->pbElements;
	ptPoolSystem->nNumTreeEntries++;
	LeaveCriticalSection(&ptPoolSystem->tLock);
}

static void __fastcall MemPoolValidate(D2POOL *pPool)
{
}

static __inline D2POOLBLOCK * __fastcall MemPoolBlockNew(D2POOLSYSTEM *ptPoolSystem, D2POOL *pPool)
{
	D2POOLBLOCK *pPoolBlock;
	BYTE *pbElements;
	int nUsageBytes;

	if (ptPoolSystem->nNumTreeEntries >= ptPoolSystem->nMaxPoolBlocks)
	{
#line 611
		D2FATAL("MEMORY ERROR: Pool Blocks Overflowed");
	}
	nUsageBytes = MemPoolUsageBytes(pPool);
	pPoolBlock = (D2POOLBLOCK *)malloc(nUsageBytes + sizeof(D2POOLBLOCK));
	pbElements = (BYTE *)malloc(pPool->nBlockBytes);
	if (!pPoolBlock || !pbElements)
	{
		ErrorManagerLog("ERROR: Out of Memory.  Pool Blocks over flowed at %d\n", ptPoolSystem->nMaxPoolBlocks);
#line 639
		D2FATAL("MEMORY ERROR: Out of Memory");
	}
	memset(pPoolBlock, 0, sizeof(D2POOLBLOCK));
	pPoolBlock->pUsageTable = (DWORD *)(pPoolBlock + 1);
	memset(pPoolBlock->pUsageTable, 0, nUsageBytes);
	pPoolBlock->pbElements = pbElements;
	pPoolBlock->ptPool = pPool;
	pPool->nNumPoolBlocks++;
	MemPoolTreeInsert(ptPoolSystem, pPoolBlock);
	return pPoolBlock;
}

static __inline D2POOLBLOCK *MemPoolTreeFind(D2POOLSYSTEM *ptPoolSystem, BYTE *pMemory)
{
	D2POOLTREE *ptTree;
	D2POOLBLOCK *pPoolBlock;
	int nLow;
	int nHigh;
	int nMid;

	ptTree = ptPoolSystem->ptBlockTree;
	EnterCriticalSection(&ptPoolSystem->tLock);

	nLow = 0;
	nHigh = ptPoolSystem->nNumTreeEntries;
	while (nLow < nHigh)
	{
		nMid = nLow + ((nHigh - nLow) >> 1);
		if (pMemory >= ptTree[nMid].pbElements)
			nLow = nMid + 1;
		else
			nHigh = nMid;
	}
	nMid = nLow - 1;
	if (nMid < 0 || nMid >= ptPoolSystem->nNumTreeEntries)
		pPoolBlock = NULL;
	else
		pPoolBlock = ptTree[nMid].ptPoolBlock;
	LeaveCriticalSection(&ptPoolSystem->tLock);
	return pPoolBlock;
}

static __inline void MemPoolBlockToHead(D2POOL *pPool, D2POOLBLOCK *pPoolBlock)
{
	if (pPoolBlock->ptPrev && pPoolBlock->ptPrev->nUsedElements >= pPool->nMemBlocksPerPool)
	{
		pPoolBlock->ptPrev->ptNext = pPoolBlock->ptNext;
		if (pPoolBlock->ptNext)
			pPoolBlock->ptNext->ptPrev = pPoolBlock->ptPrev;
		else
			pPool->pTail = pPoolBlock->ptPrev;
		pPoolBlock->ptNext = pPool->ptHead;
		pPool->ptHead->ptPrev = pPoolBlock;
		pPool->ptHead = pPoolBlock;
		pPoolBlock->ptPrev = NULL;
	}
}

#define MEMPOOLFILLFREED(pMemory, nSize) \
	switch (nSize) \
	{ \
	case 0: \
		break; \
	case 1: \
		*(BYTE *)(pMemory) = 254; \
		break; \
	case 2: \
		*(WORD *)(pMemory) = 65278; \
		break; \
	default: \
		*(DWORD *)(pMemory) = 0xFEFEFEFE; \
		break; \
	}

void __fastcall MemPoolFree(D2POOLSYSTEM *ptPoolSystem, void **ppMemory, const char *pszFile, int nLine)
{
	D2POOLSYSTEM *ptSystem;
	D2POOLBLOCK *pPoolBlock;
	D2POOL *pPool;
	TD2PoolDebugHeader *pDebugHdr;
	int nBlockOffset;
	char szMessage[1024];

	if (!ptPoolSystem)
		ptSystem = sgptDefaultPoolSystem;
	else
		ptSystem = ptPoolSystem;
	if (!*ppMemory)
		return;
	pPoolBlock = MemPoolTreeFind(ptSystem, (BYTE *)*ppMemory);
	if (pPoolBlock && (BYTE *)*ppMemory >= pPoolBlock->pbElements)
	{
		pPool = pPoolBlock->ptPool;
		nBlockOffset = (DWORD)((BYTE *)*ppMemory - pPoolBlock->pbElements - sizeof(TD2PoolDebugHeader)) / pPool->nElementSize;
		if (nBlockOffset >= pPool->nMemBlocksPerPool)
		{
			MemLargeFree(ptSystem, *ppMemory, pszFile, nLine);
			return;
		}
		EnterCriticalSection(&pPool->tLock);
		if (TESTBITDWORD(pPoolBlock->pUsageTable, nBlockOffset))
		{
			CLEARBITDWORD(pPoolBlock->pUsageTable, nBlockOffset);
			pPoolBlock->nUsedElements--;
			pDebugHdr = (TD2PoolDebugHeader *)((BYTE *)*ppMemory - sizeof(TD2PoolDebugHeader));
#line 1210
			if (pDebugHdr->dwHdrTop != D2POOL_DEBUG_MAGIC) D2WARNMSG("pool free detected out-of-bounds memory write");
			if (pDebugHdr->dwHdrBottom != D2POOL_DEBUG_MAGIC) D2WARNMSG("pool free detected out-of-bounds memory write");
			if (pDebugHdr->nActualSize < pPool->nElementSize - (int)(sizeof(TD2PoolDebugHeader) + sizeof(int)) && *(int *)((BYTE *)*ppMemory + pDebugHdr->nActualSize) != D2POOL_DEBUG_MAGIC)
			{
				SStrPrintf(szMessage, sizeof(szMessage), "pool free detected out-of-bounds memory write in block owned by file:%s  line:%d", pDebugHdr->pszFile, pDebugHdr->nLine);
#line 1219
				if (*(int *)((BYTE *)*ppMemory + pDebugHdr->nActualSize) != D2POOL_DEBUG_MAGIC) D2WARNMSG(szMessage);
			}
			MEMPOOLFILLFREED(*ppMemory, pDebugHdr->nActualSize);
			*ppMemory = (void *)1717986918;
			MemPoolStatFree(ptSystem, pDebugHdr->pszFile, pDebugHdr->nLine);
			pPool->nWastedBytes -= pPool->nElementSize - pDebugHdr->nActualSize - sizeof(TD2PoolDebugHeader);
			MemPoolBlockToHead(pPool, pPoolBlock);
			LeaveCriticalSection(&pPool->tLock);
		}
		else
		{
			LeaveCriticalSection(&pPool->tLock);
			pDebugHdr = (TD2PoolDebugHeader *)*ppMemory - 1;
			SStrPrintf(szMessage, 512, "Tried to free block twice allocated from file:%s  line:%d, freed from file:%s  line:%d", pDebugHdr->pszFile, pDebugHdr->nLine, pszFile, nLine);
#line 1259
			D2WARNMSG(szMessage);
		}
		return;
	}
	MemLargeFree(ptSystem, *ppMemory, pszFile, nLine);
}

static __inline void MemPoolBlockDelete(D2POOLSYSTEM *ptPoolSystem, D2POOLBLOCK *pPoolBlock)
{
	D2POOLTREE *ptTree;
	BYTE *pbElements;
	int nLow;
	int nHigh;
	int nMid;
	BOOL fFound;

	ptTree = ptPoolSystem->ptBlockTree;
	EnterCriticalSection(&ptPoolSystem->tLock);
	fFound = FALSE;
	nLow = 0;
	nHigh = ptPoolSystem->nNumTreeEntries;
	pbElements = pPoolBlock->pbElements;
	while (nLow < nHigh)
	{
		nMid = nLow + ((nHigh - nLow) >> 1);
		if (pbElements > ptTree[nMid].pbElements)
			nLow = nMid + 1;
		else if (pbElements >= ptTree[nMid].pbElements)
		{
			fFound = TRUE;
			break;
		}
		else
			nHigh = nMid;
	}
	if (fFound)
	{
		if (nMid < ptPoolSystem->nNumTreeEntries - 1)
			memmove(&ptTree[nMid], &ptTree[nMid + 1], (ptPoolSystem->nNumTreeEntries - (nMid + 1)) * sizeof(D2POOLTREE));
		ptPoolSystem->nNumTreeEntries--;
		ptPoolSystem->nPoolBytes -= MemPoolBlockBytes(pPoolBlock->ptPool);
		LeaveCriticalSection(&ptPoolSystem->tLock);
	}
	else
	{
		LeaveCriticalSection(&ptPoolSystem->tLock);
#line 552
		D2WARNMSG("Unable to find pool block in allocation tree!");
	}
	free(pPoolBlock->pbElements);
	free(pPoolBlock);
}

void * __fastcall MemPoolRealloc(D2POOLSYSTEM *ptPoolSystem, void *pMemory, int nSize, const char *pszFile, int nLine)
{
	D2POOLSYSTEM *ptSystem;
	D2POOLBLOCK *pPoolBlock;
	D2POOL *pPool;
	TD2PoolDebugHeader *pDebugHdr;
	int nBlockOffset;
	const char *pszOwnerFile;
	int nOwnerLine;
	void *pNew;

	if (!ptPoolSystem)
		ptSystem = sgptDefaultPoolSystem;
	else
		ptSystem = ptPoolSystem;
	pNew = NULL;
	if (!pMemory)
	{
		pNew = MemPoolAlloc(ptPoolSystem, nSize, pszFile, nLine);
#line 1279
		D2ASSERT(pNew);
		return pNew;
	}
	pPoolBlock = MemPoolTreeFind(ptSystem, (BYTE *)pMemory);
	if (!pPoolBlock)
	{
		pNew = MemLargeRealloc(ptSystem, pMemory, nSize, pszFile, nLine);
#line 1287
		D2ASSERT(pNew);
		return pNew;
	}
	if ((BYTE *)pMemory < pPoolBlock->pbElements)
	{
		pNew = MemLargeRealloc(ptSystem, pMemory, nSize, pszFile, nLine);
#line 1294
		D2ASSERT(pNew);
		return pNew;
	}
	pPool = pPoolBlock->ptPool;
	nBlockOffset = (DWORD)((BYTE *)pMemory - pPoolBlock->pbElements - sizeof(TD2PoolDebugHeader)) / pPool->nElementSize;
	if (nBlockOffset >= pPool->nMemBlocksPerPool)
	{
		pNew = MemLargeRealloc(ptSystem, pMemory, nSize, pszFile, nLine);
#line 1306
		D2ASSERT(pNew);
		return pNew;
	}
	EnterCriticalSection(&pPool->tLock);
	if (TESTBITDWORD(pPoolBlock->pUsageTable, nBlockOffset))
	{
		pDebugHdr = (TD2PoolDebugHeader *)pMemory - 1;
		pszOwnerFile = pDebugHdr->pszFile;
		nOwnerLine = pDebugHdr->nLine;
#line 1323
		if (pDebugHdr->dwHdrTop != D2POOL_DEBUG_MAGIC) D2WARNMSG("pool free detected out-of-bounds memory write");
		if (pDebugHdr->dwHdrBottom != D2POOL_DEBUG_MAGIC) D2WARNMSG("pool free detected out-of-bounds memory write");
		if (pDebugHdr->nActualSize < pPool->nElementSize - (int)(sizeof(TD2PoolDebugHeader) + sizeof(int)) && *(int *)((BYTE *)pMemory + pDebugHdr->nActualSize) != D2POOL_DEBUG_MAGIC)
		{
#line 1328
			D2WARNMSG("pool realloc detected out-of-bounds memory write");
		}
		pPool->nWastedBytes -= pPool->nElementSize - pDebugHdr->nActualSize - sizeof(TD2PoolDebugHeader);
		if (pPool->nElementSize >= nSize + (int)sizeof(TD2PoolDebugHeader))
		{
			pDebugHdr->nActualSize = nSize;
			pPool->nWastedBytes += pPool->nElementSize - nSize - sizeof(TD2PoolDebugHeader);
			if (nSize + (int)(sizeof(TD2PoolDebugHeader) + sizeof(int)) <= pPool->nElementSize)
				*(int *)((BYTE *)pMemory + nSize) = D2POOL_DEBUG_MAGIC;
			pNew = pMemory;
		}
		else
		{
			pNew = MemPoolAlloc(ptPoolSystem, nSize, pszOwnerFile, nOwnerLine);
#line 1350
			D2ASSERT(pNew);
			memcpy(pNew, pMemory, pPool->nElementSize - sizeof(TD2PoolDebugHeader));
			CLEARBITDWORD(pPoolBlock->pUsageTable, nBlockOffset);
			pPoolBlock->nUsedElements--;
			MEMPOOLFILLFREED(pMemory, pDebugHdr->nActualSize);
			MemPoolBlockToHead(pPool, pPoolBlock);
		}
		LeaveCriticalSection(&pPool->tLock);
	}
	else
	{
		LeaveCriticalSection(&pPool->tLock);
#line 1384
		D2WARNMSG("pool realloc was called for a block that has already been freed");
	}
#line 1387
	if (!pNew) D2WARNMSG("Failure to reallocate memory");
	return pNew;
}

void __cdecl MemPoolSystemCompact(D2POOLSYSTEM *ptPoolSystem)
{
	D2POOLSYSTEM *ptSystem;
	D2POOL *pPool;
	D2POOLBLOCK *pPoolBlock;
	D2POOLBLOCK *pNext;
	int i;
	int j;

	if (!ptPoolSystem)
		ptSystem = sgptDefaultPoolSystem;
	else
		ptSystem = ptPoolSystem;
	if (!ptSystem->nPools)
		return;
	EnterCriticalSection(&ptSystem->tLock);
	for (i = 0; i < ptSystem->nPools; i++)
	{
		pPool = &ptSystem->ptPools[i];
		EnterCriticalSection(&pPool->tLock);
		for (pPoolBlock = pPool->ptHead; pPoolBlock; pPoolBlock = pNext)
		{
			pNext = pPoolBlock->ptNext;
			if (pPoolBlock->nUsedElements)
				continue;
			if (pPoolBlock->ptPrev)
				pPoolBlock->ptPrev->ptNext = pPoolBlock->ptNext;
			if (pPoolBlock->ptNext)
				pPoolBlock->ptNext->ptPrev = pPoolBlock->ptPrev;
			if (pPool->ptHead == pPoolBlock)
				pPool->ptHead = pPoolBlock->ptNext;
			if (pPool->pTail == pPoolBlock)
				pPool->pTail = pPoolBlock->ptPrev;
			pPool->nNumPoolBlocks--;
			for (j = 0; j < pPool->nMemBlocksPerPool; j++)
			{
				if (TESTBITDWORD(pPoolBlock->pUsageTable, j))
					pPool->nWastedBytes -= pPool->nElementSize - ((TD2PoolDebugHeader *)(pPoolBlock->pbElements + pPool->nElementSize * j))->nActualSize - sizeof(TD2PoolDebugHeader);
			}
			MemPoolBlockDelete(ptSystem, pPoolBlock);
		}
		LeaveCriticalSection(&pPool->tLock);
	}
	LeaveCriticalSection(&ptSystem->tLock);
}

static __inline BOOL MemPoolSourceSeen(D2POOLSOURCE *ptSeen, int nSeen, const char *pszFile, int nLine)
{
	int i;

	for (i = 0; i < nSeen; i++)
	{
		if (ptSeen[i].pszFile == pszFile && ptSeen[i].nLine == nLine)
			return TRUE;
	}
	return FALSE;
}

static __inline void MemPoolTraceSources(D2POOLSYSTEM *ptSystem, BOOL fDump)
{
	D2POOL *pPool;
	D2POOL *pOther;
	D2POOLBLOCK *pPoolBlock;
	D2POOLBLOCK *pOtherBlock;
	TD2PoolDebugHeader *pDebugHdr;
	TD2PoolDebugHeader *pOtherHdr;
	TD2PoolFreeAllocHdr *pHdr;
	TD2PoolFreeAllocHdr *pOtherLarge;
	TD2PoolFreeAllocHdr *pNextHdr;
	D2POOLSOURCE tSeen[4096];
	int nSeen;
	int nCount;
	int nLargeCount;
	int nActual;
	int nUsed;
	int nElementBytes;
	int i;
	int j;
	int m;
	int n;
	const char *pszName;
	struct tm *ptTime;
	struct tm tDefault;
	time_t tNow;
	int anBins[256];
	int nLength;

	if (fDump)
	{
		time(&tNow);
		ptTime = localtime(&tNow);
		if (!ptTime)
		{
			ptTime = &tDefault;
			tDefault.tm_mon = 0;
			tDefault.tm_mday = 1;
			tDefault.tm_year = 99;
			tDefault.tm_hour = 6;
			tDefault.tm_min = 6;
			tDefault.tm_sec = 6;
		}
		ErrorManagerLog("********************* %02d:%02d:%02d  Dumping Pooled Memory *********************", ptTime->tm_hour, ptTime->tm_min, ptTime->tm_sec);
		ErrorManagerLog("FILE\tLINE\t#OF\tACTUAL\tUSED\tPER-BIN");
	}
	nSeen = 0;
	EnterCriticalSection(&ptSystem->tLock);
	for (i = 0; i < ptSystem->nPools; i++)
	{
		pPool = &ptSystem->ptPools[i];
		for (pPoolBlock = pPool->ptHead; pPoolBlock; pPoolBlock = pPoolBlock->ptNext)
		{
			for (j = 0; j < pPool->nMemBlocksPerPool; j++)
			{
				if (!TESTBITDWORD(pPoolBlock->pUsageTable, j))
					continue;
				pDebugHdr = (TD2PoolDebugHeader *)(pPoolBlock->pbElements + pPool->nElementSize * j);
				if (MemPoolSourceSeen(tSeen, nSeen, pDebugHdr->pszFile, pDebugHdr->nLine))
					continue;
				nCount = 0;
				nActual = 0;
				nUsed = 0;
				if (fDump)
				{
					pszName = pDebugHdr->pszFile;
					nLength = strlen(pszName);
					if (nLength > 24)
						pszName += nLength - 30;
					memset(anBins, 0, ptSystem->nPools * sizeof(int));
				}
				for (m = i; m < ptSystem->nPools; m++)
				{
					pOther = &ptSystem->ptPools[m];
					nElementBytes = pOther->nElementSize - sizeof(TD2PoolDebugHeader);
					for (pOtherBlock = pOther->ptHead; pOtherBlock; pOtherBlock = pOtherBlock->ptNext)
					{
						for (n = 0; n < pOther->nMemBlocksPerPool; n++)
						{
							if (!TESTBITDWORD(pOtherBlock->pUsageTable, n))
								continue;
							pOtherHdr = (TD2PoolDebugHeader *)(pOtherBlock->pbElements + pOther->nElementSize * n);
							if (pOtherHdr->pszFile == pDebugHdr->pszFile && pOtherHdr->nLine == pDebugHdr->nLine)
							{
								nCount++;
								if (fDump)
									anBins[m]++;
								nActual += pOtherHdr->nActualSize;
								nUsed += nElementBytes;
							}
						}
					}
				}
				if (fDump)
					ErrorManagerLogText("%-30s\t%5d\t%6d\t%8d\t%8d\t", pszName, pDebugHdr->nLine, nCount, nActual, nUsed);
				Sleep(2);
				tSeen[nSeen].pszFile = pDebugHdr->pszFile;
				tSeen[nSeen].nLine = pDebugHdr->nLine;
				nSeen++;
			}
		}
	}
	memset(tSeen, 0, sizeof(tSeen));
	nSeen = 0;
	for (i = 0; i < D2POOL_LARGE_HASH; i++)
	{
		for (pHdr = ptSystem->ptLargeBlocks[i]; pHdr; pHdr = pNextHdr)
		{
			pNextHdr = pHdr->pNext;
			if (MemPoolSourceSeen(tSeen, nSeen, pHdr->pszFile, pHdr->nLine))
				continue;
			nLargeCount = 0;
			nActual = 0;
			for (m = i; m < D2POOL_LARGE_HASH; m++)
			{
				for (pOtherLarge = ptSystem->ptLargeBlocks[m]; pOtherLarge; pOtherLarge = pOtherLarge->pNext)
				{
					if (pHdr->pszFile == pOtherLarge->pszFile && pHdr->nLine == pOtherLarge->nLine)
					{
						nLargeCount++;
						nActual += pOtherLarge->nActualSize;
					}
				}
			}
			Sleep(2);
			tSeen[nSeen].pszFile = pHdr->pszFile;
			tSeen[nSeen].nLine = pHdr->nLine;
			nSeen++;
		}
	}
	LeaveCriticalSection(&ptSystem->tLock);
}

void __cdecl MemPoolSystemDestroy(D2POOLSYSTEM *ptPoolSystem)
{
	D2POOLSYSTEM *ptSystem;
	D2POOL *pPool;
	D2POOLBLOCK *pPoolBlock;
	D2POOLBLOCK *pNext;
	TD2PoolDebugHeader *pDebugHdr;
	TD2PoolFreeAllocHdr *pHdr;
	TD2PoolFreeAllocHdr *pNextHdr;
	int i;
	int j;
	int nPool;

	if (!ptPoolSystem)
		ptSystem = sgptDefaultPoolSystem;
	else
		ptSystem = ptPoolSystem;
	if (!ptSystem->nPools)
		return;
	if (gdwTraceUnfreedMemory)
		MemPoolTraceSources(ptSystem, FALSE);
	EnterCriticalSection(&ptSystem->tLock);
	if (!ptSystem->nPools)
		LeaveCriticalSection(&ptSystem->tLock);
	else
	{
		for (nPool = 0; nPool < ptSystem->nPools; nPool++)
		{
			EnterCriticalSection(&ptSystem->ptPools[nPool].tLock);
			for (pPoolBlock = ptSystem->ptPools[nPool].ptHead; pPoolBlock; pPoolBlock = pNext)
			{
				pPool = &ptSystem->ptPools[nPool];
				pNext = pPoolBlock->ptNext;
				for (j = 0; j < pPool->nMemBlocksPerPool; j++)
				{
					if (TESTBITDWORD(pPoolBlock->pUsageTable, j))
					{
						pDebugHdr = (TD2PoolDebugHeader *)(pPoolBlock->pbElements + pPool->nElementSize * j);
#line 1691
						D2ASSERT(pDebugHdr->dwHdrTop == D2POOL_DEBUG_MAGIC);
						D2ASSERT(pDebugHdr->dwHdrBottom == D2POOL_DEBUG_MAGIC);
						if (pDebugHdr->nActualSize + (int)(sizeof(TD2PoolDebugHeader) + sizeof(int)) <= pPool->nElementSize)
#line 1694
							D2ASSERT(*(int *)( (char *)pDebugHdr + sizeof(TD2PoolDebugHeader) + pDebugHdr->nActualSize ) == D2POOL_DEBUG_MAGIC);
					}
				}
				free(pPoolBlock->pbElements);
				free(pPoolBlock);
			}
			DeleteCriticalSection(&ptSystem->ptPools[nPool].tLock);
		}
		free(ptSystem->ptPools);
		free(ptSystem->ptBlockTree);
		for (i = 0; i < D2POOL_LARGE_HASH; i++)
		{
			for (pHdr = ptSystem->ptLargeBlocks[i]; pHdr; pHdr = pNextHdr)
			{
				pNextHdr = pHdr->pNext;
#line 1720
				D2ASSERT(pHdr->dwHdrTop == D2POOL_DEBUG_MAGIC);
				D2ASSERT(pHdr->dwHdrBottom == D2POOL_DEBUG_MAGIC);
				D2ASSERT(*(int *)( (char *)pHdr + sizeof(TD2PoolFreeAllocHdr) + pHdr->nActualSize ) == D2POOL_DEBUG_MAGIC);
				free(pHdr);
			}
		}
		DeleteCriticalSection(&ptSystem->tLock);
		for (i = 0; i < sizeof(D2POOLSYSTEM) / sizeof(DWORD); i++)
			((DWORD *)ptSystem)[i] = 0;
	}
	if (ptSystem != &sgtDefaultPoolSystem)
		free(ptSystem);
}

DWORD __cdecl MemPoolSystemInit(D2POOLSYSTEM **pptPoolSystem, int nLargestSize, int nMaxPoolBlocks)
{
	D2POOLSYSTEM *ptPoolSystem;
	int nPools;
	int nTotal;
	int nElementSize;
	int i;

	if (!pptPoolSystem)
	{
		ptPoolSystem = sgptDefaultPoolSystem;
		sgfPoolSystemInit = TRUE;
		MemPoolSystemDestroy(ptPoolSystem);
	}
	else
	{
		ptPoolSystem = (D2POOLSYSTEM *)malloc(sizeof(D2POOLSYSTEM));
		memset(ptPoolSystem, 0, sizeof(D2POOLSYSTEM));
		*pptPoolSystem = ptPoolSystem;
	}
	InitializeCriticalSection(&ptPoolSystem->tLock);
	EnterCriticalSection(&ptPoolSystem->tLock);
	nPools = MemGetPoolClass(nLargestSize);
#line 1770
	D2ASSERT(nPools <= D2POOL_MAX_POOLS);
	ptPoolSystem->nPools = nPools;
	ptPoolSystem->nMaxPoolBlocks = nMaxPoolBlocks;
	ptPoolSystem->ptPools = (D2POOL *)malloc(nPools * sizeof(D2POOL));
	ptPoolSystem->ptBlockTree = (D2POOLTREE *)malloc(nMaxPoolBlocks * sizeof(D2POOLTREE));
	memset(ptPoolSystem->ptPools, 0, nPools * sizeof(D2POOL));
	memset(ptPoolSystem->ptBlockTree, 0, nMaxPoolBlocks * sizeof(D2POOLTREE));
	ptPoolSystem->nStats = 0;
	memset(ptPoolSystem->tStats, 0, sizeof(ptPoolSystem->tStats));
	memset(ptPoolSystem->ptStatHash, 0, sizeof(ptPoolSystem->ptStatHash));
	ptPoolSystem->dwStatsTick = GetTickCount();
	nTotal = 1 << nPools;
	for (i = 0; i < nPools; i++)
	{
		InitializeCriticalSection(&ptPoolSystem->ptPools[i].tLock);
		nElementSize = 1 << (i + 1);
		ptPoolSystem->ptPools[i].nElementSize = nElementSize + sizeof(TD2PoolDebugHeader);
		ptPoolSystem->ptPools[i].nMemBlocksPerPool =
			nElementSize <= 1000000 && (nElementSize << 8) < nTotal ? 256 : nTotal / nElementSize;

		ptPoolSystem->ptPools[i].nBlockBytes = ptPoolSystem->ptPools[i].nMemBlocksPerPool
			* ptPoolSystem->ptPools[i].nElementSize;
	}
	memset(ptPoolSystem->ptLargeBlocks, 0, sizeof(ptPoolSystem->ptLargeBlocks));
	LeaveCriticalSection(&ptPoolSystem->tLock);
	return 0;
}

void __cdecl MemPoolSystemDisable(D2POOLSYSTEM *ptPoolSystem, BOOL fDisable)
{
	if (!ptPoolSystem)
		ptPoolSystem = sgptDefaultPoolSystem;
	if (!ptPoolSystem->nPools)
		return;
	EnterCriticalSection(&ptPoolSystem->tLock);
	ptPoolSystem->fDisabled = fDisable;
	LeaveCriticalSection(&ptPoolSystem->tLock);
}

void __cdecl MemPoolSleepBlocks(D2POOLSYSTEM *ptPoolSystem, int nPool)
{
	D2POOL *pPool;
	D2POOLBLOCK *pPoolBlock;
	int nUsageWords;
	int i;

	EnterCriticalSection(&ptPoolSystem->tLock);
	pPool = &ptPoolSystem->ptPools[nPool];
	nUsageWords = (pPool->nMemBlocksPerPool + 31) >> 5;
	for (pPoolBlock = pPool->ptHead; pPoolBlock; pPoolBlock = pPoolBlock->ptNext)
	{
		for (i = 0; i < nUsageWords; i++)
		{
		}
		Sleep(40);
	}
	LeaveCriticalSection(&ptPoolSystem->tLock);
}

void __fastcall MemPoolDumpUsage(D2POOLSYSTEM *ptPoolSystem)
{
	D2POOL *pPool;
	D2POOLBLOCK *pPoolBlock;
	int nOverhead;
	int nHeaderBytes;
	int nUsedBytes;
	int nFreeBytes;
	int nWastedBytes;
	int nTotalBytes;
	int nUsedElements;
	int nElementBytes;
	int i;

	nTotalBytes = 0;
	nUsedBytes = 0;
	nFreeBytes = 0;
	nWastedBytes = 0;
	nHeaderBytes = 0;
	EnterCriticalSection(&ptPoolSystem->tLock);
	nOverhead = ptPoolSystem->nPools * sizeof(D2POOL) + sizeof(DWORD);
	for (i = 0; i < ptPoolSystem->nPools; i++)
	{
		pPool = &ptPoolSystem->ptPools[i];
		nElementBytes = pPool->nElementSize - sizeof(TD2PoolDebugHeader);
		nUsedElements = 0;
		for (pPoolBlock = pPool->ptHead; pPoolBlock; pPoolBlock = pPoolBlock->ptNext)
		{
			nUsedElements += pPoolBlock->nUsedElements;
			nOverhead += ((pPool->nMemBlocksPerPool + 31) >> 5) + sizeof(D2POOLBLOCK);
			nHeaderBytes += pPoolBlock->nUsedElements * sizeof(TD2PoolDebugHeader);
		}
		nUsedBytes += nUsedElements * nElementBytes;
		nFreeBytes += (pPool->nNumPoolBlocks * pPool->nMemBlocksPerPool - nUsedElements) * nElementBytes;
		nWastedBytes += pPool->nWastedBytes;
		for (pPoolBlock = pPool->ptHead; pPoolBlock; pPoolBlock = pPoolBlock->ptNext)
		{
		}
		Sleep(10);
		nTotalBytes += pPool->nNumPoolBlocks * nElementBytes * pPool->nMemBlocksPerPool;
	}
	LeaveCriticalSection(&ptPoolSystem->tLock);
}

void __fastcall MemPoolDumpSources(D2POOLSYSTEM *ptPoolSystem)
{
	D2POOL *pPool;
	D2POOL *pOther;
	D2POOLBLOCK *pPoolBlock;
	D2POOLBLOCK *pOtherBlock;
	TD2PoolDebugHeader *pDebugHdr;
	TD2PoolDebugHeader *pOtherHdr;
	TD2PoolFreeAllocHdr *pHdr;
	TD2PoolFreeAllocHdr *pOtherLarge;
	TD2PoolFreeAllocHdr *pNextHdr;
	const char *pszFile;
	const char *pszName;
	struct tm *ptTime;
	struct tm tDefault;
	time_t tNow;
	int anBins[256];
	D2POOLSOURCE tSeen[4096];
	int nSeen;
	int nCount;
	int nLargeCount;
	int nActual;
	int nUsed;
	int nElementBytes;
	int nLength;
	int i;
	int j;
	int m;
	int n;

	nSeen = 0;
	time(&tNow);
	ptTime = localtime(&tNow);
	if (!ptTime)
	{
		ptTime = &tDefault;
		tDefault.tm_mon = 0;
		tDefault.tm_mday = 1;
		tDefault.tm_year = 99;
		tDefault.tm_hour = 6;
		tDefault.tm_min = 6;
		tDefault.tm_sec = 6;
	}
	ErrorManagerLog("********************* %02d:%02d:%02d  Dumping Pooled Memory *********************", ptTime->tm_hour, ptTime->tm_min, ptTime->tm_sec);
	ErrorManagerLog("FILE\tLINE\t#OF\tACTUAL\tUSED\tPER-BIN");
	EnterCriticalSection(&ptPoolSystem->tLock);
	for (i = 0; i < ptPoolSystem->nPools; i++)
	{
		pPool = &ptPoolSystem->ptPools[i];
		for (pPoolBlock = pPool->ptHead; pPoolBlock; pPoolBlock = pPoolBlock->ptNext)
		{
			for (j = 0; j < pPool->nMemBlocksPerPool; j++)
			{
				if (!TESTBITDWORD(pPoolBlock->pUsageTable, j))
					continue;
				pDebugHdr = (TD2PoolDebugHeader *)(pPoolBlock->pbElements + pPool->nElementSize * j);
				if (MemPoolSourceSeen(tSeen, nSeen, pDebugHdr->pszFile, pDebugHdr->nLine))
					continue;
				nCount = 0;
				nActual = 0;
				nUsed = 0;
				pszFile = pDebugHdr->pszFile;
				pszName = pDebugHdr->pszFile;
				nLength = strlen(pszName);
				if (nLength > 24)
					pszName += nLength - 30;
				memset(anBins, 0, ptPoolSystem->nPools * sizeof(int));
				for (m = i; m < ptPoolSystem->nPools; m++)
				{
					pOther = &ptPoolSystem->ptPools[m];
					nElementBytes = pOther->nElementSize - sizeof(TD2PoolDebugHeader);
					for (pOtherBlock = pOther->ptHead; pOtherBlock; pOtherBlock = pOtherBlock->ptNext)
					{
						for (n = 0; n < pOther->nMemBlocksPerPool; n++)
						{
							if (!TESTBITDWORD(pOtherBlock->pUsageTable, n))
								continue;
							pOtherHdr = (TD2PoolDebugHeader *)(pOtherBlock->pbElements + pOther->nElementSize * n);
							if (pOtherHdr->pszFile == pszFile)
							{
								if (pOtherHdr->nLine == pDebugHdr->nLine)
								{
									nCount++;
									anBins[m]++;
									nActual += pOtherHdr->nActualSize;
									nUsed += nElementBytes;
								}
							}
						}
					}
				}
				ErrorManagerLogText("%-30s\t%5d\t%6d\t%8d\t%8d\t", pszName, pDebugHdr->nLine, nCount, nActual, nUsed);
				Sleep(10);
				tSeen[nSeen].pszFile = pDebugHdr->pszFile;
				tSeen[nSeen].nLine = pDebugHdr->nLine;
				nSeen++;
			}
		}
	}
	memset(tSeen, 0, sizeof(tSeen));
	nSeen = 0;
	for (i = 0; i < D2POOL_LARGE_HASH; i++)
	{
		for (pHdr = ptPoolSystem->ptLargeBlocks[i]; pHdr; pHdr = pNextHdr)
		{
			pNextHdr = pHdr->pNext;
			if (MemPoolSourceSeen(tSeen, nSeen, pHdr->pszFile, pHdr->nLine))
				continue;
			nLargeCount = 0;
			nActual = 0;
			for (m = i; m < D2POOL_LARGE_HASH; m++)
			{
				for (pOtherLarge = ptPoolSystem->ptLargeBlocks[m]; pOtherLarge; pOtherLarge = pOtherLarge->pNext)
				{
					if (pHdr->pszFile == pOtherLarge->pszFile && pHdr->nLine == pOtherLarge->nLine)
					{
						nLargeCount++;
						nActual += pOtherLarge->nActualSize;
					}
				}
			}
			Sleep(10);
			tSeen[nSeen].pszFile = pHdr->pszFile;
			tSeen[nSeen].nLine = pHdr->nLine;
			nSeen++;
		}
	}
	LeaveCriticalSection(&ptPoolSystem->tLock);
}

extern __inline void __fastcall MemPoolResetStats(D2POOLSYSTEM *ptPoolSystem)
{
	D2POOLSTAT *ptStat;
	int i;

	EnterCriticalSection(&ptPoolSystem->tLock);
	for (i = 0; i < D2POOL_STAT_HASH; i++)
	{
		for (ptStat = ptPoolSystem->ptStatHash[i]; ptStat; ptStat = ptStat->pNext)
		{
			ptStat->nAllocs = 0;
			ptStat->nFrees = 0;
		}
	}
	ptPoolSystem->dwStatsTick = GetTickCount();
	LeaveCriticalSection(&ptPoolSystem->tLock);
}

extern __inline void __fastcall MemPoolSumStats(D2POOLSYSTEM *ptPoolSystem)
{
	D2POOLSTAT *ptStat;
	DWORD dwTick;
	int nAllocs;
	int nFrees;
	int i;

	nAllocs = 0;
	nFrees = 0;
	EnterCriticalSection(&ptPoolSystem->tLock);
	dwTick = GetTickCount();
	for (i = 0; i < D2POOL_STAT_HASH; i++)
	{
		for (ptStat = ptPoolSystem->ptStatHash[i]; ptStat; ptStat = ptStat->pNext)
		{
			nAllocs += ptStat->nAllocs;
			nFrees += ptStat->nFrees;
		}
	}
	LeaveCriticalSection(&ptPoolSystem->tLock);
}

void __cdecl MemPoolSystemDebug(D2POOLSYSTEM *ptPoolSystem, int nCommand)
{
	if (!ptPoolSystem)
		ptPoolSystem = sgptDefaultPoolSystem;
	switch (nCommand)
	{
	case 1:
		MemPoolDumpSources(ptPoolSystem);
		break;
	case 2:
		MemPoolResetStats(ptPoolSystem);
		break;
	case 3:
		MemPoolSumStats(ptPoolSystem);
		break;
	default:
		MemPoolDumpUsage(ptPoolSystem);
		break;
	}
}

DWORD __cdecl MemPoolSystemGetSize(D2POOLSYSTEM *ptPoolSystem)
{
	DWORD dwSize;

	if (!ptPoolSystem)
		ptPoolSystem = sgptDefaultPoolSystem;
	EnterCriticalSection(&ptPoolSystem->tLock);
	dwSize = ptPoolSystem->nLargeBytes + ptPoolSystem->nPoolBytes;
	LeaveCriticalSection(&ptPoolSystem->tLock);
	return dwSize;
}

int __fastcall MemPoolGetActualSize(void *pMemory)
{
	TD2PoolDebugHeader *pDebugPoolHdr;
	TD2PoolFreeAllocHdr *pDebugFreeAllocHdr;
	int nSize;

	pDebugPoolHdr = (TD2PoolDebugHeader *)pMemory - 1;
#line 2347
	D2ASSERT(pDebugPoolHdr);
	if (pDebugPoolHdr->dwHdrTop == D2POOL_DEBUG_MAGIC && pDebugPoolHdr->dwHdrBottom == D2POOL_DEBUG_MAGIC)
		nSize = pDebugPoolHdr->nActualSize;
	else
	{
		pDebugFreeAllocHdr = (TD2PoolFreeAllocHdr *)pMemory - 1;
#line 2356
		D2ASSERT(pDebugFreeAllocHdr);
		if (pDebugFreeAllocHdr->dwHdrTop == D2POOL_DEBUG_MAGIC && pDebugFreeAllocHdr->dwHdrBottom == D2POOL_DEBUG_MAGIC)
			nSize = pDebugFreeAllocHdr->nActualSize;
		else
#line 2364
			D2FATAL("Unknown allocation type! Memory might have been overwritten!\n");
	}
	return nSize;
}
