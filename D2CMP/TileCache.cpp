#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2CMP\\SRC\\TileCache.cpp"
#include "D2Cmp.h"

#include "Macros.h"

#define TILECACHE_BLOCKS 4096

static D2LRUCACHE sgtTileCache;
static BOOL sgbTileCacheReady;
static DWORD sgdwTileCacheSize;
static void(__fastcall *sgpfnHardwareFreeCallback)(D2TILE *ptTile);

void __fastcall TileCacheFreeBlock(D2LRUBLOCK *ptBlock);

void WINAPI D2CMPTileCacheInit(D2POOLSYSTEM *pPool, DWORD dwSize)
{
	sgdwTileCacheSize = dwSize;
	memset(&sgtTileCache, 0, sizeof(sgtTileCache));
	LRUCacheInit(&sgtTileCache, pPool, dwSize, TileCacheFreeBlock, TILECACHE_BLOCKS);
	sgbTileCacheReady = TRUE;
}

void WINAPI D2CMPTileCacheShutdown(BOOL bFree)
{
	if (!sgbTileCacheReady)
	{
		D2CMPTileProjectsFreeAll();
		return;
	}
	if (bFree)
		LRUCacheDestroy(&sgtTileCache);
	memset(&sgtTileCache, 0, sizeof(sgtTileCache));
	sgdwTileCacheSize = 0;
	D2CMPTileProjectsFreeAll();
}

void __fastcall TileCacheFreeBlock(D2LRUBLOCK *ptBlock)
{
	D2TILE *ptTile;

	ptTile = (D2TILE *)ptBlock->pOwner;
	if (sgpfnHardwareFreeCallback)
	{
#line 178
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgpfnHardwareFreeCallback), "sgpfnHardwareFreeCallback");
		sgpfnHardwareFreeCallback(ptTile);
	}
	ptTile->ptCompArray = NULL;
	ptTile->ptLRUCache = NULL;
}

BOOL WINAPI D2CMPTileCacheLoadTile(D2TILE *ptTile, DWORD dwUnused, DWORD dwUnused2)
{
	HANDLE hFile;

	if (ptTile->ptLRUCache)
	{
		LRUCacheTouch(&sgtTileCache, ptTile->ptLRUCache);
		return TRUE;
	}
	if (!ptTile->nCompCount)
		return FALSE;
	ptTile->ptLRUCache = LRUCacheAlloc(&sgtTileCache, ptTile->dwCompSize, ptTile);
	ptTile->ptCompArray = (D2TILECOMP *)ptTile->ptLRUCache->lpData;
	memset(ptTile->ptCompArray, 0, ptTile->dwCompSize);
	if (!ArchiveOpenFile(NULL, ptTile->pszProjectName, &hFile, FALSE))
		return FALSE;
	ArchiveSeekFile(NULL, hFile, ptTile->dwCompOffset, NULL, FILE_BEGIN);
	ArchiveReadFile(NULL, hFile, ptTile->ptCompArray, ptTile->dwCompSize);
	ArchiveCloseFile(NULL, hFile);
	TileProjectTileParts(ptTile);
	return TRUE;
}

void WINAPI TileCacheReleaseTile(D2TILE *ptTile)
{
	LRUCacheFree(&sgtTileCache, ptTile->ptLRUCache);
	ptTile->ptCompArray = NULL;
	ptTile->ptLRUCache = NULL;
}

DWORD __fastcall TileCacheProjectSize(const char *pszName)
{
	HANDLE hFile;
	D2TILEPROJECT tProject;

	if (!ArchiveOpenFile(NULL, pszName, &hFile, FALSE))
		return 0;
	ArchiveReadFile(NULL, hFile, &tProject, sizeof(tProject));
	ArchiveCloseFile(NULL, hFile);
	return sizeof(D2TILEPROJECT) + tProject.nNumTiles * sizeof(D2TILE);
}

void __fastcall TileCacheSetHardwareFree(void(__fastcall *pfnFree)(D2TILE *ptTile))
{
	sgpfnHardwareFreeCallback = pfnFree;
}

void WINAPI D2CMPTileCacheGetStats(DWORD *pdwSize, DWORD *pdwAllocs, DWORD *pdwUses, DWORD *pdwPercent)
{
	*pdwSize = sgdwTileCacheSize;
	*pdwUses = sgtTileCache.dwNumUses;
	*pdwAllocs = sgtTileCache.dwNumAllocs;
	if (sgtTileCache.dwMaxAllocated)
		*pdwPercent = sgtTileCache.dwAllocated * 100 / sgtTileCache.dwMaxAllocated;
	else
		*pdwPercent = (DWORD)-1;
}

void __fastcall D2CMPTileCacheResetStats(void)
{
	sgtTileCache.dwNumUses = 0;
	sgtTileCache.dwNumAllocs = 0;
}

void __fastcall D2CMPTileCacheFlush(void)
{
	LRUCacheDestroy(&sgtTileCache);
}

void __fastcall TileCacheReleaseProject(D2TILEPROJECT *ptProject)
{
	D2TILE *ptTile;
	int nTile;

	for (nTile = 0; nTile < ptProject->nNumTiles; nTile++)
	{
		ptTile = &ptProject->ptTileArray[nTile];
		if (ptTile->ptLRUCache)
		{
			LRUCacheFree(&sgtTileCache, ptTile->ptLRUCache);
			ptTile->ptCompArray = NULL;
			ptTile->ptLRUCache = NULL;
		}
	}
}

void WINAPI D2CMPTileCacheNothing1(void)
{
}

void WINAPI D2CMPTileCacheNothing2(void)
{
}

void WINAPI D2CMPTileCacheNothing3(DWORD dwArg1, DWORD dwArg2)
{
}

void WINAPI D2CMPTileCacheNothing4(void)
{
}
