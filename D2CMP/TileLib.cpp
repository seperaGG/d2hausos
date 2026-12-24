#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2CMP\\Src\\TileLib.cpp"
#include "D2Cmp.h"

#include "Macros.h"

#define MAX_TILEPROJECT 32

void WINAPI D2CMPTileLibrarySetHardwareFree(void(__fastcall *pfnFree)(D2TILE *ptTile))
{
	TileCacheSetHardwareFree(pfnFree);
}

void WINAPI D2CMPTileLibraryAddProject(D2FINDTILEKEY ***ptTileLibrary, const char *szName)
{
	int ii;

#line 27
	D2ASSERT(ptTileLibrary);
#line 28
	D2ASSERT(szName);
	for (ii = 0; ii < MAX_TILEPROJECT; ii++)
	{
		if (!ptTileLibrary[ii])
		{
			D2CMPTileProjectsGet(&ptTileLibrary[ii], szName);
			break;
		}
	}
#line 41
	D2ASSERT(ii < MAX_TILEPROJECT);
}

void WINAPI TileLibraryRemoveProject(D2FINDTILEKEY ***ptTileLibrary, D2TILEPROJECT *ptProject)
{
	D2FINDTILEKEY **hFindTile;
	int ii;

	if (!ptProject)
		return;
	hFindTile = TileProjectsFind(ptProject->szName);
	if (!hFindTile)
		return;
	for (ii = 0; ii < MAX_TILEPROJECT; ii++)
	{
		if (ptTileLibrary[ii] == hFindTile)
		{
			ptTileLibrary[ii] = NULL;
			return;
		}
	}
}

int WINAPI D2CMPTileLibraryFindTiles(D2FINDTILEKEY ***ptTileLibrary, DWORD dwValue1, DWORD dwValue2, DWORD dwValue3, D2TILE **pptTiles, int nMax)
{
	int nLeft;
	int nFound;
	int nCount;
	int ii;

#line 92
	D2ASSERT(ptTileLibrary);
	nLeft = nMax;
	nFound = 0;
	for (ii = 0; ii < MAX_TILEPROJECT; ii++)
	{
		if (!ptTileLibrary[ii])
			break;
		nCount = FindTilesGet(ptTileLibrary[ii], &pptTiles[nFound], nLeft, dwValue1, dwValue2, dwValue3);
		nLeft -= nCount;
		nFound += nCount;
		if (!nLeft)
			return nMax;
	}
	return nMax - nLeft;
}

DWORD WINAPI D2CMPTileGetBaseTile(D2TILE *hTile)
{
#line 120
	D2WARN(hTile);
	return hTile->dwOrientation;
}

DWORD WINAPI D2CMPTileGetStyle(D2TILE *hTile)
{
#line 121
	D2WARN(hTile);
	return hTile->dwStyle;
}

DWORD WINAPI D2CMPTileGetFlags(D2TILE *hTile)
{
#line 122
	D2WARN(hTile);
	return hTile->wFlags;
}

DWORD WINAPI D2CMPTileGetWidth(D2TILE *hTile)
{
#line 123
	D2WARN(hTile);
	return hTile->dwWidth;
}

DWORD WINAPI D2CMPTileGetRarity(D2TILE *hTile)
{
#line 124
	D2WARN(hTile);
	return hTile->dwRarity;
}

DWORD WINAPI D2CMPTileGetSequence(D2TILE *hTile)
{
#line 125
	D2WARN(hTile);
	return hTile->dwSequence;
}

DWORD WINAPI D2CMPTileGetFirstDword(D2TILE *hTile)
{
#line 126
	D2WARN(hTile);
	return hTile->field_00;
}

DWORD WINAPI D2CMPTileGetHeight(D2TILE *hTile)
{
#line 127
	D2WARN(hTile);
	return hTile->dwHeight;
}

BYTE *WINAPI D2CMPTileGetCollisionMask(D2TILE *hTile)
{
#line 128
	D2WARN(hTile);
	return hTile->abCollisionMask;
}

DWORD WINAPI D2CMPTileGetFifthDword(D2TILE *hTile)
{
#line 129
	D2WARN(hTile);
	return hTile->field_10;
}

WORD WINAPI D2CMPTileGetYOffset(D2TILE *hTile)
{
#line 130
	D2WARN(hTile);
	return hTile->wYOffset;
}

char *WINAPI D2CMPTileGetProjectName(D2TILE *hTile)
{
#line 131
	D2WARN(hTile);
	return hTile->pszProjectName;
}
