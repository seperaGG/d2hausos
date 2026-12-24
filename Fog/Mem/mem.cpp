#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\Fog\\Src\\Mem\\mem.cpp"
#include "FogLocal.h"
#include <stddef.h>   /* FIT: only the number of names it declares counts; nothing of it is used */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "mem.h"
#include "Storm.h"
#include "FogLocalSafesock.h"
#include "D2Macros.h"

#define D2POOL_MAX_POOLS	40
#define D2POOL_MAX_SYSTEMS	8

void __cdecl ErrorManagerLog(const char *pszFormat, ...);
void __cdecl ErrorManagerLogText(const char *pszFormat, ...);

extern const DWORD gdwBitMasks[32];
extern const DWORD gdwInvBitMasks[32];

#define SETBITDWORD(pdw, n)		((pdw)[(n) >> 5] |= gdwBitMasks[(n) & 31])
#define CLEARBITDWORD(pdw, n)	((pdw)[(n) >> 5] &= gdwInvBitMasks[(n) & 31])

#define D2POOL_DEBUG_MAGIC	0xD2D2D2D2
#define D2POOL_LARGE_HASH	1023

struct D2POOL;

struct D2POOLLARGEHDR
{
	D2POOLLARGEHDR	*pNext;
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
 	D2POOL		tPools[D2POOL_MAX_POOLS];
 	int			nNumTreeEntries;
 	int			nMaxPoolBlocks;
 	D2POOLTREE	*ptBlockTree;
 	D2POOLLARGEHDR	*ptLargeBlocks[D2POOL_LARGE_HASH];
 	int			nPoolBytes;
 	char		szName[32];
};

struct D2MEMORYSYSTEM
{
	BOOL		fInitialized;
	CRITICAL_SECTION	tLock;
	D2POOLSYSTEM	tPoolSystems[D2POOL_MAX_SYSTEMS];
	int			nPoolSystems;
	int			nFreeList[D2POOL_MAX_SYSTEMS];
	int			nFreeSystems;
};

static const DWORD sgcdwPartialMasks[33] =
{
	0, 1, 3, 7, 15, 31, 63, 127,
	255, 511, 1023, 2047, 4095, 8191, 16383, 32767,
	65535, 131071, 262143, 524287, 1048575, 2097151, 4194303, 8388607,
	16777215, 33554431, 67108863, 134217727, 268435455, 536870911, 1073741823, 2147483647,
	0xFFFFFFFF,
};

D2MEMORYSYSTEM sgtMemorySystem;

void __cdecl MemPoolSystemDestroy(D2POOLSYSTEM *ptPoolSystem);
DWORD __cdecl MemPoolSystemInit(D2POOLSYSTEM **pptPoolSystem, const char *pszName, int nLargestSize, int nMaxPoolBlocks);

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

#define MEMCHECKOUTOFMEMORY(p, ptPoolSystem, pszText) \
	if (!(p)) \
	{ \
		MemOutOfMemory((ptPoolSystem), (pszText), (ptPoolSystem)->nNumTreeEntries); \
		D2FATAL("MEMORY ERROR: Out of Memory"); \
	}

void __cdecl ErrorManagerLogTo(const char *pszLog, const char *pszFormat, ...);
char * __fastcall FogStringFormatNumber(__int64 nValue, char *pszBuffer, DWORD dwSize);

static void __cdecl MemOutOfMemory(D2POOLSYSTEM *ptPoolSystem, const char *pszFormat, ...)
{
	MEMORYSTATUS tStatus;
	char szNumber[32];
	char szMessage[4096];
	va_list pArgs;

	va_start(pArgs, pszFormat);
	vsprintf(szMessage, pszFormat, pArgs);
	ErrorManagerLogTo("", "--------------------------------------------------------");
	ErrorManagerLogTo("", "ERROR: Out of memory!");
	ErrorManagerLogTo("", "%s", szMessage);
	GlobalMemoryStatus(&tStatus);
	ErrorManagerLogTo("", "total physical:     %s", FogStringFormatNumber(tStatus.dwTotalPhys, szNumber, sizeof(szNumber)));
	ErrorManagerLogTo("", "available physical: %s", FogStringFormatNumber(tStatus.dwAvailPhys, szNumber, sizeof(szNumber)));
	ErrorManagerLogTo("", "total page:         %s", FogStringFormatNumber(tStatus.dwTotalPageFile, szNumber, sizeof(szNumber)));
	ErrorManagerLogTo("", "available page:     %s", FogStringFormatNumber(tStatus.dwAvailPageFile, szNumber, sizeof(szNumber)));
	ErrorManagerLogTo("", "total virtual:      %s", FogStringFormatNumber(tStatus.dwTotalVirtual, szNumber, sizeof(szNumber)));
	ErrorManagerLogTo("", "available virtual:  %s", FogStringFormatNumber(tStatus.dwAvailVirtual, szNumber, sizeof(szNumber)));
	ErrorManagerLogTo("", "");
}

void * __fastcall MemLargeAlloc(D2POOLSYSTEM *ptPoolSystem, int nSize, const char *pszFile, int nLine)
{
	D2POOLLARGEHDR *pHdr;
	int nHash;

	pHdr = (D2POOLLARGEHDR *)malloc(nSize + sizeof(D2POOLLARGEHDR));
#line 932
	MEMCHECKOUTOFMEMORY(pHdr, ptPoolSystem, "(3) Pool Blocks overflowed at %d");
	nHash = MemLargeHash(pHdr);
#line 949
	FOG_ENTER_CRITICAL_SECTION(&ptPoolSystem->tLock);
	pHdr->pNext = ptPoolSystem->ptLargeBlocks[nHash];
	ptPoolSystem->ptLargeBlocks[nHash] = pHdr;
#line 959
	FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
	return pHdr + 1;
}

/* name ours: MemLargeFree and MemLargeRealloc take the block out of its hash list with these lines */
static void __fastcall MemLargeUnlink(D2POOLSYSTEM *ptPoolSystem, int nHash, D2POOLLARGEHDR *pPrev, D2POOLLARGEHDR *pHdr)
{
	if (!pPrev)
		ptPoolSystem->ptLargeBlocks[nHash] = pHdr->pNext;
	else
		pPrev->pNext = pHdr->pNext;
}

void __fastcall MemLargeFree(D2POOLSYSTEM *ptPoolSystem, void *pMemory, const char *pszFile, int nLine)
{
	D2POOLLARGEHDR *pPrev;
	D2POOLLARGEHDR *pHdr;
	int nHash;

	pMemory = (D2POOLLARGEHDR *)pMemory - 1;
	pPrev = NULL;
	nHash = MemLargeHash(pMemory);
#line 983
	FOG_ENTER_CRITICAL_SECTION(&ptPoolSystem->tLock);
	for (pHdr = ptPoolSystem->ptLargeBlocks[nHash]; pHdr; pHdr = pHdr->pNext)
	{
		if (pHdr == pMemory)
		{
			MemLargeUnlink(ptPoolSystem, nHash, pPrev, pHdr);
#line 999
			FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
			free(pMemory);
			return;
		}
		pPrev = pHdr;
	}
#line 1013
	FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
	free(pMemory);
}

void * __fastcall MemLargeRealloc(D2POOLSYSTEM *ptPoolSystem, void *pMemory, int nSize, const char *pszFile, int nLine)
{
	D2POOLLARGEHDR *pPrev;
	D2POOLLARGEHDR *pHdr;
	int nHash;

	pMemory = (D2POOLLARGEHDR *)pMemory - 1;
	pPrev = NULL;
	nHash = MemLargeHash(pMemory);
#line 1038
	FOG_ENTER_CRITICAL_SECTION(&ptPoolSystem->tLock);
	for (pHdr = ptPoolSystem->ptLargeBlocks[nHash]; pHdr; pHdr = pHdr->pNext)
	{
		if (pHdr == pMemory)
		{
			MemLargeUnlink(ptPoolSystem, nHash, pPrev, pHdr);
			pHdr = (D2POOLLARGEHDR *)realloc(pMemory, nSize + sizeof(D2POOLLARGEHDR));
			if (!pHdr)
			{
				MemOutOfMemory(ptPoolSystem, "Unable to allocate free block of %s", nSize);
#line 1071
				D2FATAL("MEMORY ERROR: Out of Memory");
			}
			nHash = MemLargeHash(pHdr);
			pHdr->pNext = ptPoolSystem->ptLargeBlocks[nHash];
			ptPoolSystem->ptLargeBlocks[nHash] = pHdr;
#line 1088
			FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
			return pHdr + 1;
		}
		pPrev = pHdr;
	}
#line 1105
	FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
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

static __inline int MemGetPoolIndex(int nSize)
{
	return nSize <= 16 ? 0 : MemGetPoolClass(nSize) - 4;
}

#define MEMTREEGROW(ptPoolSystem) \
	if ((ptPoolSystem)->nNumTreeEntries >= (ptPoolSystem)->nMaxPoolBlocks) \
	{ \
		(ptPoolSystem)->nMaxPoolBlocks += 32; \
		(ptPoolSystem)->ptBlockTree = (D2POOLTREE *)realloc((ptPoolSystem)->ptBlockTree, (ptPoolSystem)->nMaxPoolBlocks * sizeof(D2POOLTREE)); \
		if (!(ptPoolSystem)->ptBlockTree) \
		{ \
			MemOutOfMemory((ptPoolSystem), "(1) Pool Blocks overflowed at %d", (ptPoolSystem)->nMaxPoolBlocks); \
			D2FATAL("MEMORY ERROR: Pool Blocks Overflowed"); \
		} \
	}

static int __fastcall MemFindFreeElement(DWORD *pdwUsage, int nElements);
static D2POOLBLOCK * __fastcall MemPoolBlockNew(D2POOLSYSTEM *ptPoolSystem, D2POOL *pPool);

static __inline int MemPoolLocateFree(D2POOLBLOCK **ppPoolBlock, D2POOL *pPool, D2POOLSYSTEM *ptPoolSystem)
{
	D2POOLBLOCK *pPoolBlock;
	int nBlockOffset;

	pPoolBlock = pPool->ptHead;
	if (!pPoolBlock)
	{
		pPoolBlock = MemPoolBlockNew(ptPoolSystem, pPool);
		if (pPoolBlock)
		{
			pPool->ptHead = pPoolBlock;
			pPool->pTail = pPoolBlock;
		}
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
	BYTE *pbElement;

	nClass = 0;
	nBlockOffset = 0;
	ptSystem = ptPoolSystem;
	if (!ptSystem)
		ptSystem = &sgtMemorySystem.tPoolSystems[0];
	if (!sgtMemorySystem.fInitialized)
		MemPoolSystemInit(NULL, "Global Pool System", 262144, 32768);
	if (ptSystem->fDisabled)
		return MemLargeAlloc(ptSystem, nSize, pszFile, nLine);
	nClass = MemGetPoolIndex(nSize);
	if (nClass >= ptSystem->nPools)
		return MemLargeAlloc(ptSystem, nSize, pszFile, nLine);
	pPool = &ptSystem->tPools[nClass];
#line 1269
	FOG_ENTER_CRITICAL_SECTION(&pPool->tLock);
	nBlockOffset = MemPoolLocateFree(&pPoolBlock, pPool, ptSystem);
#line 1273
	D2ASSERT(nBlockOffset < pPool->nMemBlocksPerPool);
	if (!pPoolBlock)
	{
#line 1277
		FOG_LEAVE_CRITICAL_SECTION(&pPool->tLock);
#line 1278
		D2WARNMSG("insufficient memory for allocation allowed by memory system");
		return NULL;
	}
	pPoolBlock->nUsedElements++;
#line 1285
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
#line 1299
		D2ASSERT(pPool->pTail);
		pPool->pTail->ptNext = pPoolBlock;
		pPoolBlock->ptPrev = pPool->pTail;
		pPool->pTail = pPoolBlock;
		pPoolBlock->ptNext = NULL; }
	pbElement = pPoolBlock->pbElements + pPool->nElementSize * nBlockOffset;
#line 1315
	FOG_LEAVE_CRITICAL_SECTION(&pPool->tLock);
	return pbElement;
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

#line 632
	FOG_ENTER_CRITICAL_SECTION(&ptPoolSystem->tLock);
#line 641
	MEMTREEGROW(ptPoolSystem);
	ptPoolSystem->nPoolBytes += MemPoolBlockBytes(pPoolBlock->ptPool);
	ptTree = ptPoolSystem->ptBlockTree;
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
#line 674
	FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
}

static D2POOLBLOCK * __fastcall MemPoolBlockNew(D2POOLSYSTEM *ptPoolSystem, D2POOL *pPool)
{
	D2POOLBLOCK *pPoolBlock;
	BYTE *pbElements;
	int nUsageBytes;

#line 799
	MEMTREEGROW(ptPoolSystem);
	nUsageBytes = MemPoolUsageBytes(pPool);
	pPoolBlock = (D2POOLBLOCK *)malloc(nUsageBytes + sizeof(D2POOLBLOCK));
	pbElements = (BYTE *)VirtualAlloc(NULL, pPool->nBlockBytes, MEM_COMMIT, PAGE_READWRITE);
	if (!pPoolBlock || !pbElements)
	{
		MemOutOfMemory(ptPoolSystem, "(2) nPoolBlocks = %d/%d  nBlockSize = %d  nUsageTableSize = %d", ptPoolSystem->nNumTreeEntries, ptPoolSystem->nMaxPoolBlocks, pPool->nBlockBytes, nUsageBytes);
#line 828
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
#line 1361
	FOG_ENTER_CRITICAL_SECTION(&ptPoolSystem->tLock);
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
#line 1380
	FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
	return pPoolBlock;
}

static __inline void __fastcall MemPoolBlockToHead(D2POOLSYSTEM *ptPoolSystem, D2POOL *pPool, D2POOLBLOCK *pPoolBlock)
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

void __fastcall MemPoolFree(D2POOLSYSTEM *ptPoolSystem, void **ppMemory, const char *pszFile, int nLine)
{
	D2POOLSYSTEM *ptSystem;
	D2POOLBLOCK *pPoolBlock;
	D2POOL *pPool;
	int nBlockOffset;

	ptSystem = ptPoolSystem;
	if (!ptSystem)
		ptSystem = &sgtMemorySystem.tPoolSystems[0];
	if (!*ppMemory)
		return;
	pPoolBlock = MemPoolTreeFind(ptSystem, (BYTE *)*ppMemory);
	if (pPoolBlock && (BYTE *)*ppMemory >= pPoolBlock->pbElements)
	{
		pPool = pPoolBlock->ptPool;
		nBlockOffset = ((BYTE *)*ppMemory - pPoolBlock->pbElements) / pPool->nElementSize;
		if (nBlockOffset >= pPool->nMemBlocksPerPool)
		{
			MemLargeFree(ptSystem, *ppMemory, pszFile, nLine);
			return;
		}
#line 1482
		FOG_ENTER_CRITICAL_SECTION(&pPool->tLock);
		if (TESTBITDWORD(pPoolBlock->pUsageTable, nBlockOffset))
		{
			CLEARBITDWORD(pPoolBlock->pUsageTable, nBlockOffset);
			pPoolBlock->nUsedElements--;
			MemPoolBlockToHead(ptSystem, pPool, pPoolBlock);
#line 1527
			FOG_LEAVE_CRITICAL_SECTION(&pPool->tLock);
			return;
		}
#line 1531
		FOG_LEAVE_CRITICAL_SECTION(&pPool->tLock);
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
#line 691
	FOG_ENTER_CRITICAL_SECTION(&ptPoolSystem->tLock);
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
		if (ptPoolSystem->nNumTreeEntries + 64 < ptPoolSystem->nMaxPoolBlocks)
		{
			ptPoolSystem->nMaxPoolBlocks -= 32;
			ptPoolSystem->ptBlockTree = (D2POOLTREE *)realloc(ptPoolSystem->ptBlockTree, ptPoolSystem->nMaxPoolBlocks * sizeof(D2POOLTREE));
			if (!ptPoolSystem->ptBlockTree)
			{
				MemOutOfMemory(ptPoolSystem, "(1) Pool Blocks overflowed at %d", ptPoolSystem->nMaxPoolBlocks);
#line 724
				D2FATAL("MEMORY ERROR: Pool Blocks Overflowed");
			}
		}
#line 729
		FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
	}
	else
	{
#line 734
		FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
#line 735
		D2WARNMSG("Unable to find pool block in allocation tree!");
	}
	VirtualFree(pPoolBlock->pbElements, 0, MEM_RELEASE);
	free(pPoolBlock);
}

void * __fastcall MemPoolRealloc(D2POOLSYSTEM *ptPoolSystem, void *pMemory, int nSize, const char *pszFile, int nLine)
{
	D2POOLSYSTEM *ptSystem;
	D2POOLBLOCK *pPoolBlock;
	D2POOL *pPool;
	int nBlockOffset;
	int nElementSize;
	void *pNew;

	ptSystem = ptPoolSystem;
	if (!ptPoolSystem)
		ptSystem = &sgtMemorySystem.tPoolSystems[0];
	pNew = NULL;
	if (!pMemory)
	{
		pNew = MemPoolAlloc(ptPoolSystem, nSize, pszFile, nLine);
#line 1567
		D2ASSERT(pNew);
		return pNew;
	}
	pPoolBlock = MemPoolTreeFind(ptSystem, (BYTE *)pMemory);
	if (!pPoolBlock)
	{
		pNew = MemLargeRealloc(ptSystem, pMemory, nSize, pszFile, nLine);
#line 1575
		D2ASSERT(pNew);
		return pNew;
	}
	if ((BYTE *)pMemory < pPoolBlock->pbElements)
	{
		pNew = MemLargeRealloc(ptSystem, pMemory, nSize, pszFile, nLine);
#line 1582
		D2ASSERT(pNew);
		return pNew;
	}
	pPool = pPoolBlock->ptPool;
	nBlockOffset = ((BYTE *)pMemory - pPoolBlock->pbElements) / pPool->nElementSize;
	if (nBlockOffset >= pPool->nMemBlocksPerPool)
	{
		pNew = MemLargeRealloc(ptSystem, pMemory, nSize, pszFile, nLine);
#line 1594
		D2ASSERT(pNew);
		return pNew;
	}
#line 1598
	FOG_ENTER_CRITICAL_SECTION(&pPool->tLock);
	if (TESTBITDWORD(pPoolBlock->pUsageTable, nBlockOffset))
	{
		nElementSize = pPool->nElementSize;
		if (nElementSize >= nSize)
		{
			pNew = pMemory;
#line 1650
			D2ASSERT(pNew);
#line 1652
			FOG_LEAVE_CRITICAL_SECTION(&pPool->tLock);
		}
		else
		{
#line 1658
			FOG_LEAVE_CRITICAL_SECTION(&pPool->tLock);
			pNew = MemPoolAlloc(ptPoolSystem, nSize, pszFile, nLine);
#line 1661
			D2ASSERT(pNew);
			memcpy(pNew, pMemory, nElementSize);
			MemPoolFree(ptPoolSystem, &pMemory, pszFile, nLine);
		}
	}
	else
	{
#line 1680
		FOG_LEAVE_CRITICAL_SECTION(&pPool->tLock);
#line 1682
		D2WARNMSG("pool realloc was called for a block that has already been freed");
	}
#line 1685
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

	ptSystem = ptPoolSystem ? ptPoolSystem : &sgtMemorySystem.tPoolSystems[0];
	if (!ptSystem->nPools)
		return;
#line 1700
	FOG_ENTER_CRITICAL_SECTION(&ptSystem->tLock);
	pNext = NULL;
	for (i = 0; i < ptSystem->nPools; i++)
	{
		pPool = &ptSystem->tPools[i];
#line 1711
		FOG_ENTER_CRITICAL_SECTION(&pPool->tLock);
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
			MemPoolBlockDelete(ptSystem, pPoolBlock);
		}
#line 1756
		FOG_LEAVE_CRITICAL_SECTION(&pPool->tLock);
	}
#line 1759
	FOG_LEAVE_CRITICAL_SECTION(&ptSystem->tLock);
}

static __inline BOOL MemPoolSystemHasPools(D2POOLSYSTEM *ptSystem)
{
	return ptSystem && ptSystem->nPools;
}

void __cdecl MemPoolSystemDestroy(D2POOLSYSTEM *ptPoolSystem)
{
	D2POOLSYSTEM *ptSystem;
	D2POOLBLOCK *pPoolBlock;
	D2POOLBLOCK *pNext;
	D2POOLLARGEHDR *pHdr;
	D2POOLLARGEHDR *pNextHdr;
	int i;
	int nPool;

	if (!sgtMemorySystem.fInitialized)
		return;
	ptSystem = ptPoolSystem;
	if (!ptSystem)
		ptSystem = &sgtMemorySystem.tPoolSystems[0];
	if (!MemPoolSystemHasPools(ptSystem))
		return;
#line 1960
	FOG_ENTER_CRITICAL_SECTION(&ptSystem->tLock);
	if (!ptSystem->nPools)
#line 1963
		FOG_LEAVE_CRITICAL_SECTION(&ptSystem->tLock);
	else
	{
		for (nPool = 0; nPool < ptSystem->nPools; nPool++)
		{
#line 1972
			FOG_ENTER_CRITICAL_SECTION(&ptSystem->tPools[nPool].tLock);
			for (pPoolBlock = ptSystem->tPools[nPool].ptHead; pPoolBlock; pPoolBlock = pNext)
			{
				pNext = pPoolBlock->ptNext;
				VirtualFree(pPoolBlock->pbElements, 0, MEM_RELEASE);
				free(pPoolBlock);
			}
			DeleteCriticalSection(&ptSystem->tPools[nPool].tLock);
		}
		free(ptSystem->ptBlockTree);
		for (i = 0; i < D2POOL_LARGE_HASH; i++)
		{
			for (pHdr = ptSystem->ptLargeBlocks[i]; pHdr; pHdr = pNextHdr)
			{
				pNextHdr = pHdr->pNext;
				free(pHdr);
			}
		}
		DeleteCriticalSection(&ptSystem->tLock);
	}
	memset(ptSystem, 0, sizeof(D2POOLSYSTEM));
#line 2034
	FOG_ENTER_CRITICAL_SECTION(&sgtMemorySystem.tLock);
	sgtMemorySystem.nFreeList[sgtMemorySystem.nFreeSystems] = ((BYTE *)ptSystem - (BYTE *)sgtMemorySystem.tPoolSystems) / sizeof(D2POOLSYSTEM);
	sgtMemorySystem.nFreeSystems++;
#line 2041
	FOG_LEAVE_CRITICAL_SECTION(&sgtMemorySystem.tLock);
	if (ptSystem == &sgtMemorySystem.tPoolSystems[0])
	{
#line 2046
		FOG_ENTER_CRITICAL_SECTION(&sgtMemorySystem.tLock);
		sgtMemorySystem.fInitialized = FALSE;
		DeleteCriticalSection(&sgtMemorySystem.tLock);
	}
}

DWORD __cdecl MemPoolSystemInit(D2POOLSYSTEM **pptPoolSystem, const char *pszName, int nLargestSize, int nMaxPoolBlocks)
{
	D2POOLSYSTEM *ptPoolSystem;
	int nPools;
	int nElementSize;
	int nBlocks;
	int i;

	if (!pptPoolSystem)
	{
		memset(&sgtMemorySystem, 0, sizeof(sgtMemorySystem));
		InitializeCriticalSection(&sgtMemorySystem.tLock);
		sgtMemorySystem.fInitialized = TRUE;
	}
	EnterCriticalSection(&sgtMemorySystem.tLock);
	if (sgtMemorySystem.nFreeSystems)
	{
		sgtMemorySystem.nFreeSystems--;
		ptPoolSystem = &sgtMemorySystem.tPoolSystems[sgtMemorySystem.nFreeList[sgtMemorySystem.nFreeSystems]];
	}
	else
	{
		if (sgtMemorySystem.nPoolSystems >= D2POOL_MAX_SYSTEMS)
		{
			LeaveCriticalSection(&sgtMemorySystem.tLock);
			MemOutOfMemory(NULL, "Insufficient pre-allocated pool systems");
			RaiseException(0xE0000001, 0, 0, NULL);
			return 0;
		}
		ptPoolSystem = &sgtMemorySystem.tPoolSystems[sgtMemorySystem.nPoolSystems++];
	}
	LeaveCriticalSection(&sgtMemorySystem.tLock);
	memset(ptPoolSystem, 0, sizeof(D2POOLSYSTEM));
	if (pptPoolSystem)
		*pptPoolSystem = ptPoolSystem;
	InitializeCriticalSection(&ptPoolSystem->tLock);
#line 2111
	FOG_ENTER_CRITICAL_SECTION(&ptPoolSystem->tLock);
	if (pszName)
	{
		SStrCopy(ptPoolSystem->szName, pszName, sizeof(ptPoolSystem->szName));
		ptPoolSystem->szName[sizeof(ptPoolSystem->szName) - 1] = '\0';
	}
	nPools = MemGetPoolIndex(nLargestSize) + 1;
#line 2120
	D2ASSERT(nPools <= D2POOL_MAX_POOLS);
	ptPoolSystem->nPools = nPools;
	ptPoolSystem->ptBlockTree = NULL;
	for (i = 0; i < nPools; i++)
	{
		InitializeCriticalSection(&ptPoolSystem->tPools[i].tLock);
		nElementSize = i == 0 ? 16 : 1 << (i + 4);
		ptPoolSystem->tPools[i].nElementSize = nElementSize;
		if (nElementSize <= 1000000 && (nElementSize << 8) < 262144)
		{
			nBlocks = 256;
			if ((nElementSize << 8) < 65536)
				nBlocks = 65536 / nElementSize;
		}
		else
			nBlocks = 524287 / nElementSize;
		ptPoolSystem->tPools[i].nMemBlocksPerPool = nBlocks;
		ptPoolSystem->tPools[i].nBlockBytes = ptPoolSystem->tPools[i].nMemBlocksPerPool * ptPoolSystem->tPools[i].nElementSize;
	}
	memset(ptPoolSystem->ptLargeBlocks, 0, sizeof(ptPoolSystem->ptLargeBlocks));
#line 2169
	FOG_LEAVE_CRITICAL_SECTION(&ptPoolSystem->tLock);
	return 0;
}

void __cdecl MemPoolSystemDisable(D2POOLSYSTEM *ptPoolSystem, BOOL fDisable)
{
	D2POOLSYSTEM *ptSystem;

	ptSystem = ptPoolSystem;
	if (!ptSystem)
		ptSystem = &sgtMemorySystem.tPoolSystems[0];
	if (!ptSystem->nPools)
		return;
#line 2184
	FOG_ENTER_CRITICAL_SECTION(&ptSystem->tLock);
	ptSystem->fDisabled = fDisable;
#line 2188
	FOG_LEAVE_CRITICAL_SECTION(&ptSystem->tLock);
}

void __cdecl MemPoolSystemDebug(D2POOLSYSTEM *ptPoolSystem, int nCommand)
{
}

DWORD __cdecl MemPoolSystemGetSize(D2POOLSYSTEM *ptPoolSystem)
{
	D2POOLSYSTEM *ptSystem;
	DWORD dwSize;

	ptSystem = ptPoolSystem;
	if (!ptSystem)
		ptSystem = &sgtMemorySystem.tPoolSystems[0];
#line 2754
	FOG_ENTER_CRITICAL_SECTION(&ptSystem->tLock);
	dwSize = ptSystem->nPoolBytes;
#line 2762
	FOG_LEAVE_CRITICAL_SECTION(&ptSystem->tLock);
	return dwSize;
}

int __fastcall MemPoolGetActualSize(void *pMemory)
{
	return 0;
}
