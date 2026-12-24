#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\CORE\\ARCHIVE.CPP"
#define D2RE_NO_PROGRAM_NEW
#define D2RE_PLACEMENT_NEW
inline void * __cdecl operator new(unsigned int nSize, void *pMemory) { return pMemory; }
void __cdecl operator delete(void *, void *);
#include "D2Client.h"
#include "CelList.h"
#include "D2Macros.h"

static BOOL __cdecl ArchiveFilePrintf(HANDLE hFile, const char *pszFormat, ...);

HCELFILE __fastcall ArchiveLoadCel(const char *pszName, DWORD eType)
{
	HCELFILE hCelFile;
	char szPath[MAX_PATH];
	void *pFile;

	strcpy(szPath, pszName);
	strcat(szPath, D2CMPSpriteCacheGetExtension(eType));
	pFile = ArchiveAllocBufferAndRead((HD2ARCHIVE)D2WinArchiveGetArchive(),
#line 75
		szPath, NULL, D2_THIS_FILE, __LINE__);
	D2CMPCelFileLoadSerialized(pFile, &hCelFile, D2_THIS_FILE, __LINE__, -1, szPath);
	return hCelFile;
}

HCELFILE __fastcall ArchiveLoadCelWithSize(const char *pszName, DWORD *pdwSize, DWORD eType)
{
	HCELFILE hCelFile;
	char szPath[MAX_PATH];
	void *pFile;

	strcpy(szPath, pszName);
	strcat(szPath, D2CMPSpriteCacheGetExtension(eType));
	pFile = ArchiveAllocBufferAndRead((HD2ARCHIVE)D2WinArchiveGetArchive(),
#line 90
		szPath, pdwSize, D2_THIS_FILE, __LINE__);
	D2CMPCelFileLoadSerialized(pFile, &hCelFile, D2_THIS_FILE, __LINE__, -1, szPath);
	return hCelFile;
}

void __fastcall ArchiveFreeCel(HCELFILE hCelFile)
{
	D2CMPCelFileFreeHardware(hCelFile);
	if (hCelFile)
	{
#line 105
		D2FREE2(hCelFile);
	}
}

inline void __cdecl operator delete(void *pMemory) { if (pMemory) SMemFree(pMemory, "delete", -1, 0); }
inline void * __cdecl operator new(unsigned int nSize) { return SMemAlloc(nSize, "new", -1, 0); }

struct STORMHEAPINFO
{
 	DWORD		dwSize;
 	DWORD		unobserved_04;
 	char		szFile[260];
 	DWORD		dwLine;
 	DWORD		dwRegions;
 	DWORD		dwCommitted;
 	DWORD		dwReserved;
 	DWORD		dwMax;
 	DWORD		dwBlocks;
 	DWORD		dwBytes;

	DWORD Bytes() const { return dwBytes; }
};

struct STORMBLOCKINFO
{
 	DWORD		dwSize;
 	DWORD		unobserved_04;
 	DWORD		dwUsed;
 	DWORD		dwValid;
 	DWORD		dwBytes;
 	DWORD		unobserved_14[2];
};

struct ARCHIVELOADMARK
{
 	DWORD		adwSignature[4];
 	DWORD		dwLine;
 	DWORD		dwBytes;
 	char		szFile[260];
 	char		szName[1];
};

struct TALLOCREC : TSLinkedNode<TALLOCREC>
{
 	STORMHEAPINFO	tInfo;

	void SetInfo(const STORMHEAPINFO *ptInfo) { tInfo = *ptInfo; }
	DWORD Size() const { return tInfo.dwBytes; }
	TALLOCREC *NextRaw() const { return m_link.m_next; }
};

inline const char *StormTypeTag(TALLOCREC *) { return ".?AUTALLOCREC@@"; }

typedef TSList<TALLOCREC, TSGetLink<TALLOCREC> > TALLOCLIST;

static TALLOCREC *ArchiveFirstRaw(TALLOCLIST *ptList)
{
	return ptList->m_terminator.m_next;
}

void __cdecl ArchiveDumpMemory(void)
{
	STORMHEAPINFO tHeapInfo;
	STORMBLOCKINFO tBlock;
	TALLOCREC *ptRec;
	TALLOCREC *ptAt;
	TALLOCREC *ptNext;
	ARCHIVELOADMARK *ptMark;
	HANDLE hFile;
	DWORD hHeap;
	DWORD *pdwBlock;
	DWORD *pdw;
	DWORD *pdwEnd;
	DWORD dwBytes, dwBlocks, dwReserved, dwCommitted, dwMax, dwRegions, dwAlloc;
	int nHeaps, nBlocks;

	hFile = CreateFileA("D2Mem.txt", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	ArchiveFilePrintf(hFile, "D2 MEMORY CHECK\n");
	ArchiveFilePrintf(hFile, "================================================\n\n");
	TALLOCLIST tHeaps;
	hHeap = 0;
	tHeapInfo.dwSize = sizeof(tHeapInfo);
	while (SMemFindNextHeap(hHeap, &hHeap, &tHeapInfo))
	{
		ptRec = tHeaps.NewNode(0, 0, 0);
		ptRec->SetInfo(&tHeapInfo);
		ptNext = ArchiveFirstRaw(&tHeaps);
		ptAt = NULL;
		if ((INT_PTR)ptNext > 0)
			ptAt = ptNext;
		if (ptAt)
		{
			if (ptAt->tInfo.dwBytes < tHeapInfo.Bytes())
				tHeaps.LinkNode(ptRec, LINK_AFTER, NULL);
			else
			{
				while ((INT_PTR)(ptNext = ptAt->NextRaw()) > 0 && ptNext->Size() > tHeapInfo.dwBytes)
					ptAt = ptNext;
				tHeaps.LinkNode(ptRec, LINK_AFTER, ptAt);
			}
		}
		else
			tHeaps.LinkNode(ptRec, LINK_AFTER, NULL);
	}
	dwBlocks = 0;
	dwReserved = 0;
	dwCommitted = 0;
	dwMax = 0;
	dwRegions = 0;
	nHeaps = 0;
	ArchiveFilePrintf(hFile, "      SIZE|    BLOCKS|  RESERVED| COMMITTED|       MAX|   REGIONS|FILENAME:LINE\n");
	for (ptRec = tHeaps.Head(), dwBytes = 0; (INT_PTR)ptRec > 0; ptRec = tHeaps.LinkNext(ptRec))
	{
		ArchiveFilePrintf(hFile, "%10d|%10d|%10d|%10d|%10d|%10d|%s:%d\n", ptRec->tInfo.dwBytes, ptRec->tInfo.dwBlocks, ptRec->tInfo.dwReserved, ptRec->tInfo.dwCommitted, ptRec->tInfo.dwMax, ptRec->tInfo.dwRegions, ptRec->tInfo.szFile, ptRec->tInfo.dwLine);
		dwBytes += ptRec->tInfo.dwBytes;
		dwBlocks += ptRec->tInfo.dwBlocks;
		dwReserved += ptRec->tInfo.dwReserved;
		dwCommitted += ptRec->tInfo.dwCommitted;
		dwMax += ptRec->tInfo.dwMax;
		dwRegions += ptRec->tInfo.dwRegions;
		nHeaps++;
	}
	ArchiveFilePrintf(hFile, "================================================\n\n");
	ArchiveFilePrintf(hFile, "NUM HEAPS:       %10d\n", nHeaps);
	ArchiveFilePrintf(hFile, "TOTAL MEMORY:    %10d\n", dwBytes);
	ArchiveFilePrintf(hFile, "TOTAL BLOCKS:    %10d\n", dwBlocks);
	ArchiveFilePrintf(hFile, "TOTAL RESERVED:  %10d\n", dwReserved);
	ArchiveFilePrintf(hFile, "TOTAL COMMITTED: %10d\n", dwCommitted);
	ArchiveFilePrintf(hFile, "TOTAL MAX:       %10d\n", dwMax);
	ArchiveFilePrintf(hFile, "TOTAL REGIONS:   %10d\n\n\n\n\n", dwRegions);
	ArchiveFilePrintf(hFile, "================================================\n\n");
	hHeap = SMemGetHeapByCaller("SOURCE\\D2HELL\\Src\\Archive.cpp", 245);
	tBlock.dwSize = sizeof(tBlock);
	pdwBlock = NULL;
	nBlocks = 0;
	dwBytes = 0;
	dwAlloc = 0;
	while (SMemFindNextBlock(hHeap, pdwBlock, &pdwBlock, &tBlock))
	{
		if (tBlock.dwBytes > 544 && tBlock.dwValid && tBlock.dwUsed)
		{
			pdwEnd = (DWORD *)((BYTE *)pdwBlock + tBlock.dwBytes);
			for (pdw = pdwBlock; pdw < pdwEnd; pdw++)
			{
				if (pdw[0] == 1280262468 && pdw[1] == 1179992907 && pdw[2] == 1414023507 && pdw[3] == 1313822496)
				{
					ptMark = (ARCHIVELOADMARK *)pdw;
					ArchiveFilePrintf(hFile, "%8d\t%50s\t(%s:%d)\n", ptMark->dwBytes, ptMark->szName, ptMark->szFile, ptMark->dwLine);
					dwBytes += ptMark->dwBytes;
					dwAlloc += tBlock.dwBytes;
					nBlocks++;
					break;
				}
			}
		}
	}
	ArchiveFilePrintf(hFile, "TOTAL MEMORY: %8d\n", dwBytes);
	ArchiveFilePrintf(hFile, "TOTAL ALLOC:  %8d\n", dwAlloc);
	ArchiveFilePrintf(hFile, "TOTAL BLOCKS: %8d\n\n\n\n", nBlocks);
	CloseHandle(hFile);
}

static BOOL __cdecl ArchiveFilePrintf(HANDLE hFile, const char *pszFormat, ...)
{
	char szText[256];
	DWORD dwWritten;
	va_list pArgs;

	va_start(pArgs, pszFormat);
	dwWritten = (DWORD)wvsprintfA(szText, pszFormat, pArgs);
	return WriteFile(hFile, szText, dwWritten, &dwWritten, NULL);
}

void __cdecl operator delete(void *, void *) { }
