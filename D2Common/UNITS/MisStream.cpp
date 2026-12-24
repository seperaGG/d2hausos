#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Units\\MisStream.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"

struct MISSTREAM
{
	HUNIT *phUnits;
	int nUnits;
};
typedef struct MISSTREAM MISSTREAM, *PTMISSTREAM;

struct MISSTEP
{
	WORD wX;
	WORD wY;
};
typedef struct MISSTEP MISSTEP, *PTMISSTEP;



void __stdcall MisStreamCreate(HUNIT hMissile)
{
	PTMISSTREAM ptStream;

	if (MissileGetStream(hMissile) == NULL)
	{
#line 46
		ptStream = (PTMISSTREAM)D2ALLOCPOOL((void *)hMissile->dwMemPool, sizeof(MISSTREAM));
		memset(ptStream, 0, sizeof(MISSTREAM));
		MissileSetStream(hMissile, ptStream);
	}
}

void __stdcall MisStreamFree(HUNIT hMissile)
{
	PTMISSTREAM ptStream;

	ptStream = MissileGetStream(hMissile);
	if (ptStream != NULL)
	{
		if (ptStream->phUnits != NULL)
#line 59
			D2FREEPOOL((void *)hMissile->dwMemPool, ptStream->phUnits);
#line 60
		D2FREEPOOL((void *)hMissile->dwMemPool, ptStream);
	}
}

static BOOL __fastcall sTestAnyUnit(HUNIT hUnit)
{
	return TRUE;
}

void __stdcall MisStreamHitUnits(HUNIT hMissile, DWORD dwPattern, int nSize, PFNMISSTREAMHIT pfnHit)
{
	PTPATH ptPath;
	PTMISSTEP ptSteps;
	PTDUNGEONROOM hRoom;
	HUNIT hUnit;
	int nSteps;
	int nX;
	int nY;
	int i;

	ptPath = (PTPATH)hMissile->ptPath;
	PathSetType(ptPath, 16);
	PathCompute(ptPath, hMissile, FALSE);
	nSteps = (int)PathGetSteps(ptPath, (DWORD **)&ptSteps);
	hRoom = (PTDUNGEONROOM)UnitGetPathRoom(hMissile);
	for (i = 0; i < nSteps; i++)
	{
		nX = ptSteps[i].wX;
		nY = ptSteps[i].wY;
		if (CollisnTestSize((GAMEROOM *)hRoom, nX, nY, nSize, dwPattern))
		{
			hUnit = UnitUtilFindUnitAtPoint(hRoom, nX, nY, sTestAnyUnit, nSize);
			if (hUnit != NULL)
			{
#line 110
				D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnHit), "pfnHit");
				pfnHit(hMissile, hUnit);
			}
		}
	}
}

void __stdcall MisStreamUpdate(void *pGame, HUNIT hMissile, int nRange, int nStepRange, PFNMISSTREAMCREATE pfnCreate, PFNMISSTREAMFREE pfnFree)
{
	PTPATH ptPath;
	PTMISSTEP ptSteps;
	PTMISSTREAM ptStream;
	BOOL fExtra;
	int nSteps;
	int nNeeded;
	int nUnits;
	int nSkip;
	int nSkipped;
	int nExtra;
	int nPhase;
	int nLeft;
	int nX;
	int nY;
	BYTE bDirection;
	int nCount;
	int i;
	int j;

	ptPath = (PTPATH)hMissile->ptPath;
	PathSetType(ptPath, 16);
	PathCompute(ptPath, hMissile, FALSE);
	nSteps = (int)PathGetSteps(ptPath, (DWORD **)&ptSteps);
	if (nSteps == 0 || nSteps == 1)
		return;
	ptStream = MissileGetStream(hMissile);
#line 135
	D2ASSERT(ptStream);
	fExtra = FALSE;
	nNeeded = nRange / nStepRange;
	nUnits = nSteps - 1;
	nSteps--;
	if (nSteps < nNeeded)
	{
		nUnits = nNeeded;
		fExtra = TRUE;
	}
	if (ptStream->nUnits == 0)
	{
		ptStream->nUnits = nUnits;
#line 148
		ptStream->phUnits = (HUNIT *)D2ALLOCPOOL((void *)hMissile->dwMemPool, nUnits * sizeof(HUNIT));
		memset(ptStream->phUnits, 0, nUnits * sizeof(HUNIT));
	}
	else if (ptStream->nUnits < nUnits)
	{
#line 151
		ptStream->phUnits = (HUNIT *)ErrorManagerPoolReallocRaw(hMissile->dwMemPool, (DWORD)ptStream->phUnits, nUnits * sizeof(HUNIT), (DWORD)D2_THIS_FILE, __LINE__, 0);
	}
	nSkip = nSteps / nNeeded;
	nExtra = 0;
	if (fExtra)
		nExtra = (nNeeded - nSteps) * 4 / nSteps;
	nPhase = 4;
	nLeft = nRange;
#line 166
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnCreate), "pfnCreate");
	nSkipped = 0;
	for (i = 0; i < nSteps; i++)
	{
		nX = ptSteps[i].wX;
		nY = ptSteps[i].wY;
		bDirection = (BYTE)StepGetSquareDirection(ptSteps[i + 1].wX, ptSteps[i + 1].wY, nX, nY);
		if (nSkipped >= nSkip && nRange != 0)
		{
			nSkipped = 1;
			ptStream->phUnits[i] = pfnCreate(hMissile, ptStream->phUnits[i], nX, nY, nLeft, 1, bDirection);
			nLeft -= nStepRange;
			if (fExtra)
			{
				nCount = nExtra / 4;
				if (nPhase < nExtra % 4)
					nCount++;
				nPhase--;
				if (nPhase <= 0)
					nPhase = 4;
				for (j = 0; j < nCount; j++)
				{
					ptStream->phUnits[i] = pfnCreate(pGame, ptStream->phUnits[i], nX, nY, nLeft, 2, bDirection);
					nLeft -= nStepRange;
				}
			}
		}
		else
		{
			nSkipped++;
			ptStream->phUnits[i] = pfnCreate(pGame, ptStream->phUnits[i], nX, nY, nLeft, 0, bDirection);
		}
	}
	for (; i < ptStream->nUnits; i++)
	{
		pfnFree(ptStream->phUnits[i]);
		ptStream->phUnits[i] = NULL;
	}
}
