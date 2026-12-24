#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2CMP\\SRC\\TileProjects.cpp"
#include "D2Cmp.h"
#include "Macros.h"

typedef struct D2TILEPROJECTRECORD D2TILEPROJECTRECORD;

struct D2TILEPROJECTRECORD
{
	char szName[MAX_PATH];
	D2TILEPROJECT *ptProject;
	D2FINDTILEKEY **pptFindTiles;
	D2TILEPROJECTRECORD *ptNext;
};

static D2TILEPROJECTRECORD *sgptTileProjects;

void __cdecl D2CMPTileProjectsFreeAll(void)
{
	D2TILEPROJECTRECORD *ptRecord;
	D2TILEPROJECTRECORD *ptNext;

	for (ptRecord = sgptTileProjects; ptRecord; ptRecord = ptNext)
	{
		ptNext = ptRecord->ptNext;
		D2CMPTileProjectFree(ptRecord->ptProject, FALSE);
		ptRecord->ptProject = NULL;
		FindTilesFree(ptRecord->pptFindTiles);
		ptRecord->pptFindTiles = NULL;
#line 41
		D2FREE2(ptRecord);
	}
	sgptTileProjects = NULL;
}

D2FINDTILEKEY **WINAPI TileProjectsFind(const char *szName)
{
	D2TILEPROJECTRECORD *ptRecord;

	ptRecord = sgptTileProjects;
	while (ptRecord && strcmp(ptRecord->szName, szName))
		ptRecord = ptRecord->ptNext;
	if (ptRecord)
		return ptRecord->pptFindTiles;
	return NULL;
}

D2TILEPROJECT *WINAPI D2CMPTileProjectsGet(D2FINDTILEKEY ***pptHash, const char *szName)
{
	D2TILEPROJECTRECORD *ptRecord;
	D2TILEPROJECT *ptProject = NULL;
	D2FINDTILEKEY **hFindTile;
	HANDLE hFile = NULL;
	BYTE *ptData;
	DWORD dwSize;

	ptRecord = sgptTileProjects;
	while (ptRecord && strcmp(ptRecord->szName, szName))
		ptRecord = ptRecord->ptNext;
	if (ptRecord)
	{
		*pptHash = ptRecord->pptFindTiles;
		return ptRecord->ptProject;
	}
	dwSize = TileCacheProjectSize(szName);
#line 106
	ptData = (BYTE *)D2ALLOC2(dwSize);
#line 107
	D2ASSERT(ptData);
	memset(ptData, 0, dwSize);
	ArchiveOpenFile(NULL, szName, &hFile, FALSE);
	ArchiveReadFile(NULL, hFile, ptData, dwSize);
	ArchiveCloseFile(NULL, hFile);
	TileProjectLoadTiles((D2TILEPROJECT *)ptData, &ptProject, szName);
	hFindTile = TileProjectFindTiles(ptProject);
#line 122
	ptRecord = (D2TILEPROJECTRECORD *)D2ALLOC2(sizeof(D2TILEPROJECTRECORD));
#line 123
	D2ASSERT(ptRecord);
	memset(ptRecord, 0, sizeof(D2TILEPROJECTRECORD));
	ptRecord->ptNext = sgptTileProjects;
	sgptTileProjects = ptRecord;
	ptRecord->ptProject = ptProject;
	ptRecord->pptFindTiles = hFindTile;
	strcpy(ptRecord->szName, szName);
	*pptHash = ptRecord->pptFindTiles;
	return ptProject;
}

int WINAPI TileProjectsForEachTile(void(__fastcall *pfnTile)(D2TILE *ptTile, void *pArg), void *pArg)
{
	D2TILEPROJECTRECORD *ptRecord;
	D2TILEPROJECT *ptProject;
	int nCount;
	int ii;

	nCount = 0;
	ptRecord = sgptTileProjects;
	if (!pfnTile)
		return 0;
	for (; ptRecord; ptRecord = ptRecord->ptNext)
	{
		ptProject = ptRecord->ptProject;
		for (ii = 0; ii < ptProject->nNumTiles; ii++)
		{
			pfnTile(&ptProject->ptTileArray[ii], pArg);
			nCount++;
		}
	}
	return nCount;
}

D2TILEPROJECT *WINAPI TileProjectsFindTileProject(D2TILE *ptTile)
{
	D2TILEPROJECTRECORD *ptRecord;
	D2TILEPROJECT *ptProject;
	int ii;

	for (ptRecord = sgptTileProjects; ptRecord; ptRecord = ptRecord->ptNext)
	{
		ptProject = ptRecord->ptProject;
		for (ii = 0; ii < ptProject->nNumTiles; ii++)
		{
			if (ptTile == &ptProject->ptTileArray[ii])
				return ptProject;
		}
	}
	return NULL;
}
