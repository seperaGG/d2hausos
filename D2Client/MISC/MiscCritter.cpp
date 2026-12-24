#include "D2Client.h"
#include "DataTbls.h"

static UNIT *sgahNear[8];
static DWORD __fastcall CritterFindNearest(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist);
static BOOL __fastcall CritterStepAway(UNIT *ptUnit, UNIT *ptTarget, BYTE bStep, DWORD dwMode, DWORD dwArg5);
static void __fastcall CritterStepRandom(UNIT *ptUnit, BYTE bStep, DWORD dwMode, DWORD dwArg4);
static void __fastcall CritterCastHere(UNIT *ptUnit);
static void __fastcall CritterSetWait(UNIT *ptUnit, int nValue);
static void __fastcall CritterUpdateBird(UNIT *ptUnit, DWORD dwEdx, DWORD dwUnused3);
static void __fastcall CritterModeAtUnit(UNIT *ptUnit, UNIT *ptTarget, DWORD dwMode, DWORD dwArg);
static void __fastcall CritterUpdateClass227(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist);
static void __fastcall CritterUpdateClass318(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist);
static void __fastcall CritterUpdateClass556(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist);
static void __fastcall CritterUpdateClass574(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist);
static void __fastcall CritterStepAwayOrSeekDead(UNIT *ptUnit, UNIT *ptTarget, DWORD dwDist);
static DWORD __fastcall CritterFindDead(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist);

void __fastcall CritterSpawnNear(UNIT *ptUnit, DWORD dwMissile, int nCount)
{
	DWORD dwRoom;
	MONSTATS *ptMonStats;
	D2SEED *ptSeed;
	POINT tPos;
	int i;
	int nX;
	int nY;

	dwRoom = UnitGetPathRoom(ptUnit);
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(dwMissile);
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	UnitGetPosition(ptUnit, &tPos);
	i = 0;
	do
	{
		nX = (int)SeedRand(ptSeed, 5) + tPos.x - 2;
		nY = (int)SeedRand(ptSeed, 5) + tPos.y - 2;
		dwRoom = (DWORD)D2CommonDungeonFindRoomGame(dwRoom, nX, nY);
		if (!CollisnTestSize(dwRoom, nX, nY, ptMonStats->dwSizeX, 16145))
		{
			UnitCreateWithClientId(dwMissile, nX, nY, UNIT_MONSTER, 0);
			nCount--;
		}
		if (nCount <= 0)
			break;
		i++;
	} while (i < 10);
}

void __fastcall CritterSpawnRoom(GAMEROOM *ptRoom)
{
	DWORD dwLevel;
	LEVELDATAREC *ptLevel;
	D2SEED *ptSeed;
	int i;
	MONSTATS *ptMonStats;
	int nRange;
	int nCount;
	int nLeftToSpawn;
	DWORD dwClass;
	GAMERECT atRect[2];
	int nLeft;
	int nTop;
	int nWidth;
	int nHeight;
	DWORD dwSizeX;
	int j;
	int nX;
	int nY;

	dwLevel = D2CommonDungeonRoomGetLevelId(ptRoom);
	if (!dwLevel)
		return;
	ptLevel = (LEVELDATAREC *)LvlTblsGetLevelData(dwLevel);
	if (ptRoom)
		ptSeed = (D2SEED *)&((DUNGEONROOM *)ptRoom)->unobserved_3c;
	else
		ptSeed = NULL;
	for (i = 0; i < 5; i++)
	{
		if (!ptLevel->C[i])
			return;
		if (SeedRand(ptSeed, 100) >= (DWORD)ptLevel->CA[i])
			continue;
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptLevel->C[i]);
		nRange = (int)ptMonStats->bMaxGrp - (int)ptMonStats->bMinGrp;
		nCount = (nRange ? (int)SeedRand(ptSeed, nRange) : 0) + ptMonStats->bMinGrp;
		if (ptLevel->CD[i])
			nCount = ptLevel->CD[i] * nCount;
		if (nCount <= 0)
			continue;
		nLeftToSpawn = nCount;
		do
		{
			dwClass = ptLevel->C[i];
			D2CommonDungeonRoomCopyRects(ptRoom, atRect);
			nTop = atRect[0].nY;
			nLeft = atRect[0].nX;
			nWidth = atRect[0].nWidth - 1;
			nHeight = atRect[0].nHeight - 1;
			dwSizeX = ((MONSTATS *)MonsterTblsGetStats(dwClass))->dwSizeX;
			for (j = 0; j < 10; j++)
			{
				nX = (nWidth ? (int)SeedRand(ptSeed, nWidth) : 0) + nLeft;
				nY = (nHeight ? (int)SeedRand(ptSeed, nHeight) : 0) + nTop;
				if (!CollisnTestSize(ptRoom, nX, nY, dwSizeX, 16145))
					break;
			}
			if (j < 10)
				UnitCreateWithClientId(dwClass, nX, nY, UNIT_MONSTER, 0);
		} while (--nLeftToSpawn);
	}
}

DWORD __fastcall CritterFindInNearRooms(UNIT *ptUnit, DWORD dwContext1, DWORD dwContext2, PFNMISSILEFIND pfnFind)
{
	DWORD dwRoom;
	DUNGEONROOM **pptNear;
	DWORD dwNumNear;
	DWORD i;
	UNIT *ptOther;
	DWORD dwFound;
	dwRoom = UnitGetPathRoom(ptUnit);
	if (!dwRoom)
		return 0;
	D2CommonDungeonRoomGetNear(dwRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		for (ptOther = pptNear[i]->ptUnitFirst; ptOther; ptOther = ptOther->ptRoomNext)
		{
			dwFound = pfnFind(ptUnit, ptOther, dwContext1, dwContext2);
			if (dwFound)
				return dwFound;
		}
	}
	return 0;
}

void __fastcall CritterAddPlayer(UNIT *ptUnit)
{
	UNIT **pptSlot;
	int i;

	pptSlot = sgahNear;
	for (i = 0; i < 8; pptSlot++, i++)
	{
		if (!*pptSlot)
		{
			*pptSlot = ptUnit;
			return;
		}
	}
}

void __fastcall CritterRemovePlayer(UNIT *ptUnit)
{
	UNIT **pptSlot;
	int i;

	pptSlot = sgahNear;
	for (i = 0; i < 8; pptSlot++, i++)
	{
		if (*pptSlot == ptUnit)
		{
			*pptSlot = NULL;
			return;
		}
	}
}

DWORD __fastcall CritterClearPlayers(void)
{
	int i;

	for (i = 0; i < 8; i++)
		sgahNear[i] = NULL;
	return 0;
}

static __inline void CritterModeHere(DWORD dwMode, UNIT *ptUnit)
{
	UNITMODEARGS tArgs;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.field_00 = D2CommonUnitGetX(ptUnit);
	tArgs.field_04 = D2CommonUnitGetY(ptUnit);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static __inline int CritterFindNearestSlot(UNIT *ptUnit, UNIT **pptNear)
{
	UNIT **pptSlot;
	UNIT *ptOther;
	int nNear;
	int nDist;
	int nLeft;

	nNear = 2147483647;
	*pptNear = NULL;
	pptSlot = sgahNear;
	nLeft = 8;
	do
	{
		ptOther = *pptSlot;
		if (ptOther && ptOther->dwMode != 0 && ptOther->dwMode != 12)
		{
			nDist = (int)UnitGetProximityMetric(ptUnit, ptOther);
			if (nDist < nNear)
			{
				*pptNear = *pptSlot;
				nNear = nDist;
			}
		}
		pptSlot++;
		nLeft--;
	} while (nLeft);
	return nNear;
}

void __fastcall CritterUpdate(UNIT *ptUnit)
{
	int *pnWait;
	int nNear;
	UNIT *ptNear;
	int nWait;
	DWORD dwMode;
	int nRandom;

	pnWait = MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit)));
	if (*pnWait > 0)
	{
		(*pnWait)--;
		return;
	}
	nNear = CritterFindNearestSlot(ptUnit, &ptNear);
	if (!ptNear)
	{
		ptNear = UnitGetPlayer();
		if (!ptNear)
		{
			*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 25;
			CritterModeHere(7, ptUnit);
			return;
		}
	}
	if (nNear > 30)
	{
		nWait = nNear - 15;
		if (nWait > 200)
			nWait = 200;
		*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = nWait;
		CritterModeHere(7, ptUnit);
		return;
	}
	if (((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->Zoo)
	{
		dwMode = ptUnit->dwMode;
		if (MonsterUnitTestFieldC(ptUnit) || dwMode != 1)
			return;
		if (!((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->bModeW)
		{
			CritterSetWait(ptUnit, 20);
			CritterCastHere(ptUnit);
			return;
		}
		nRandom = (int)SeedRand(&ptUnit->tSeed, 100);
		if (nRandom >= 40)
		{
			if (nRandom < 60 && ptNear)
			{
				CritterModeAtUnit(ptUnit, ptNear, 0, 6);
				return;
			}
			if (nRandom < 80 && ptNear)
			{
				CritterStepAway(ptUnit, ptNear, 8, 1, 4);
				return;
			}
			CritterStepRandom(ptUnit, 8, 1, 4);
			return;
		}
		CritterSetWait(ptUnit, 20);
		CritterCastHere(ptUnit);
		return;
	}
	switch ((int)ptUnit->dwClassId)
	{
	case 149:
	case 268:
	{
		UNIT *hFound;
		int nFound;
		PATH *hPath;

		if (ptUnit->dwMode != 1)
			return;
		hFound = NULL;
		nFound = 2147483647;
		CritterFindInNearRooms(ptUnit, (DWORD)&hFound, (DWORD)&nFound, (PFNMISSILEFIND)CritterFindNearest);
		if (!hFound)
			return;
		hPath = ptUnit->ptPath;
		PathSetCollisionMask(hPath, 15361);
		if (nFound < 4)
		{
			PathSetCollisionMask(hPath, 3073);
			if (CritterStepAway(ptUnit, hFound, 4, 12, 120))
				return;
			CritterStepRandom(ptUnit, 4, 12, 120);
			return;
		}
		if (SeedRand(&ptUnit->tSeed, 100) < 30)
		{
			CritterStepRandom(ptUnit, 2, 1, 0);
			return;
		}
		CritterSetWait(ptUnit, 5);
		return;
	}
	case 159:
		if (ptUnit->dwMode != 1)
			return;
		if ((DWORD)nNear < 5)
		{
			if (SeedRand(&ptUnit->tSeed, 100) < 66)
			{
				CritterStepAway(ptUnit, ptNear, 8, 1, 30);
				return;
			}
			CritterStepRandom(ptUnit, 12, 1, 30);
			return;
		}
		CritterStepRandom(ptUnit, 9, 1, 0);
		return;
	case 157:
	case 158:
	case 319:
		CritterUpdateBird(ptUnit, (DWORD)ptNear, nNear);
		return;
	case 227:
		CritterUpdateClass227(ptUnit, ptNear, nNear);
		return;
	case 278:
	case 279:
	case 280:
	case 281:
	case 282:
		return;
	case 151:
	case 269:
	case 283:
	case 339:
		CritterStepAwayOrSeekDead(ptUnit, ptNear, nNear);
		return;
	case 318:
		CritterUpdateClass318(ptUnit, ptNear, nNear);
		return;
	case 320:
		CritterModeHere(7, ptUnit);
		return;
	case 556:
		CritterUpdateClass556(ptUnit, ptNear, nNear);
		return;
	case 574:
		CritterUpdateClass574(ptUnit, ptNear, nNear);
		return;
	default:
		CritterModeHere(7, ptUnit);
		return;
	}
}

static DWORD __fastcall CritterFindNearest(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist)
{
	int nDist;

	if (ptUnit != ptOther && (ptOther->eType == UNIT_PLAYER || (ptOther->eType == UNIT_MONSTER && ptOther->dwClassId != 149 && ptOther->dwClassId != 556)) && !UnitIsDead(ptUnit))
	{
		nDist = (int)UnitGetProximityMetric(ptUnit, ptOther);
		if (nDist < *pnDist)
		{
			*phFound = ptOther;
			*pnDist = nDist;
		}
	}
	return 0;
}

static void __fastcall CritterModeAtUnit(UNIT *ptUnit, UNIT *ptTarget, DWORD dwMode, DWORD dwArg)
{
	UNITMODEARGS tArgs;
	PATH *hPath;

	hPath = ptUnit->ptPath;
	tArgs.field_00 = ptTarget->eType;
	tArgs.field_04 = ptTarget->dwId;
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static BOOL __fastcall CritterStepAway(UNIT *ptUnit, UNIT *ptTarget, BYTE bStep, DWORD dwMode, DWORD dwArg5)
{
	UNITMODEARGS tArgs;
	DWORD dwX;
	DWORD dwY;
	DWORD dwTargetX;
	DWORD dwTargetY;
	int nStepX;
	int nStepY;
	PATH *hPath;
	DWORD dwSize;

	dwX = D2CommonUnitGetX(ptUnit);
	dwY = D2CommonUnitGetY(ptUnit);
	dwTargetX = D2CommonUnitGetX(ptTarget);
	dwTargetY = D2CommonUnitGetY(ptTarget);
	nStepY = 0;
	nStepX = 0;
	if (dwTargetX > dwX)
		nStepX = -1;
	if (dwTargetX < dwX)
		nStepX = 1;
	if (dwTargetY > dwY)
		nStepY = -1;
	if (dwTargetY < dwY)
		nStepY = 1;
	hPath = ptUnit->ptPath;
	dwSize = PathGetCollisionMask(hPath);
	if (CollisnTestSize(UnitGetPathRoom(ptUnit), dwX + nStepX, dwY + nStepY, 1, dwSize))
		return FALSE;
	tArgs.field_08 = 0;
	tArgs.field_00 = bStep * nStepX + dwX;
	tArgs.field_04 = bStep * nStepY + dwY;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg5;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
	return TRUE;
}

static void __fastcall CritterStepRandom(UNIT *ptUnit, BYTE bStep, DWORD dwMode, DWORD dwArg4)
{
	UNITMODEARGS tArgs;
	DWORD dwX;
	DWORD dwY;
	int nStepX;
	int nStepY;
	PATH *hPath;

	dwX = D2CommonUnitGetX(ptUnit);
	dwY = D2CommonUnitGetY(ptUnit);
	nStepX = bStep;
	nStepY = bStep;
	if (SeedRand(&ptUnit->tSeed, 2))
		nStepX = -nStepX;
	if (SeedRand(&ptUnit->tSeed, 2))
		nStepY = -nStepY;
	hPath = ptUnit->ptPath;
	tArgs.field_00 = nStepX + dwX;
	tArgs.field_04 = nStepY + dwY;
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg4;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static void __fastcall CritterCastHere(UNIT *ptUnit)
{
	CritterModeHere(7, ptUnit);
}

static void __fastcall CritterSetWait(UNIT *ptUnit, int nValue)
{
	if (nValue > 200)
		nValue = 200;
	*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = nValue;
}

static __inline BOOL CritterTestSamePosition(UNIT *ptUnit, UNIT *ptOther)
{
	DWORD dwX;
	DWORD dwY;
	DWORD dwOtherX;
	DWORD dwOtherY;

	dwX = D2CommonUnitGetX(ptUnit);
	dwY = D2CommonUnitGetY(ptUnit);
	dwOtherX = D2CommonUnitGetX(ptOther);
	dwOtherY = D2CommonUnitGetY(ptOther);
	if (dwX == dwOtherX && dwY == dwOtherY)
		return TRUE;
	return FALSE;
}

static __inline void CritterModeToSpot(DWORD dwMode, UNIT *ptUnit, DWORD dwX, DWORD dwArg, DWORD dwY)
{
	PATH *hPath;
	UNITMODEARGS tArgs;

	hPath = ptUnit->ptPath;
	tArgs.field_00 = dwX;
	tArgs.field_04 = dwY;
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static void __fastcall CritterUpdateBird(UNIT *ptUnit, DWORD dwEdx, DWORD dwUnused3)
{
	CMONAI *ptAi;
	DWORD *pdwDone;
	UNIT *ptPlayer;
	int nDist;
	D2SEED *ptSeed;
	int nOffX;
	int nOffY;
	DWORD dwX;
	DWORD dwY;
	DWORD dwUnitX;
	DWORD dwUnitY;

	if (ptUnit->dwMode != 1)
		return;
	ptAi = MonsterGetAi(CMonsterData(ptUnit));
	pdwDone = MonsterGetAiDoneFlag(ptAi);
	ptPlayer = UnitGetPlayer();
	nDist = (int)UnitGetProximityMetric(ptUnit, ptPlayer);
	if (*pdwDone && nDist > 25)
	{
		UnitDestroyClientById(ptUnit->dwId, UNIT_MONSTER);
		return;
	}
	*pdwDone = 1;
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	if (SeedRand(ptSeed, 2))
	{
		nOffX = 40;
		nOffY = (int)SeedRand(ptSeed, 40);
	}
	else
	{
		nOffX = (int)SeedRand(ptSeed, 40);
		nOffY = 40;
	}
	if (SeedRand(ptSeed, 2))
		nOffX = -nOffX;
	if (SeedRand(ptSeed, 2))
	{
		nOffY = -nOffY;
		dwX = D2CommonUnitGetX(ptPlayer);
	}
	else
	{
		dwX = D2CommonUnitGetX(ptPlayer);
	}
	dwX += nOffX;
	dwY = D2CommonUnitGetY(ptPlayer) + nOffY;
	dwUnitX = D2CommonUnitGetX(ptUnit);
	dwUnitY = D2CommonUnitGetY(ptUnit);
	PathSetDistMax(ptUnit->ptPath, 90);
	nOffX = (int)(dwX - dwUnitX);
	nOffY = (int)(dwY - dwUnitY);
	CritterModeToSpot(1, ptUnit, dwX + nOffX * 2, 0, dwY + nOffY * 2);
}

static void __fastcall CritterUpdateClass227(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist)
{
	DWORD dwMode;

	dwMode = ptUnit->dwMode;
	if (MonsterUnitTestFieldC(ptUnit))
		return;
	if (CritterTestSamePosition(ptUnit, ptNear))
	{
		CritterModeHere(8, ptUnit);
		return;
	}
	if (dwMode != 1)
		return;
	if (SeedRand(&ptUnit->tSeed, 100) < 40)
	{
		*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 20;
		CritterModeHere(7, ptUnit);
		return;
	}
	CritterStepRandom(ptUnit, 4, 1, 0);
}

static __inline void CritterModeOnUnit(DWORD dwMode, DWORD dwArg, UNIT *ptUnit, UNIT *ptTarget)
{
	UNITMODEARGS tArgs;
	PATH *hPath;

	hPath = ptUnit->ptPath;
	tArgs.field_00 = ptTarget->eType;
	tArgs.field_04 = ptTarget->dwId;
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType(hPath);
	tArgs.field_10 = dwArg;
	tArgs.field_14 = PathGetDistMax(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static __inline void CritterFindDeadNear(UNIT *ptUnit, UNIT **phFound, int *pnFound)
{
	DWORD hRoom;
	DUNGEONROOM **pptNear;
	DWORD dwNumNear;
	DWORD i;
	UNIT *ptOther;

	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return;
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		for (ptOther = pptNear[i]->ptUnitFirst; ptOther; ptOther = ptOther->ptRoomNext)
		{
			if (CritterFindDead(ptUnit, ptOther, phFound, pnFound))
				return;
		}
	}
}

static void __fastcall CritterStepAwayOrSeekDead(UNIT *ptUnit, UNIT *ptTarget, DWORD dwDist)
{
	DWORD dwMode;
	DWORD dwX;
	DWORD dwY;
	DWORD dwTargetX;
	DWORD dwTargetY;
	UNIT *hFound;
	int nFound;
	D2SEED *ptSeed;
	DWORD *pdwBusy;

	dwMode = ptUnit->dwMode;
	if (dwMode == 12 || dwMode == 0)
		return;
	if (dwDist < 2)
	{
		dwX = D2CommonUnitGetX(ptUnit);
		dwY = D2CommonUnitGetY(ptUnit);
		dwTargetX = D2CommonUnitGetX(ptTarget);
		dwTargetY = D2CommonUnitGetY(ptTarget);
		if (dwX == dwTargetX && dwY == dwTargetY)
		{
			CritterModeHere(8, ptUnit);
			return;
		}
	}
	if (dwMode != 1)
		return;
	if (dwDist < 4)
	{
		CritterStepAway(ptUnit, ptTarget, 6, dwMode, 0);
		return;
	}
	hFound = NULL;
	nFound = 0;
	if (dwDist > 7)
		CritterFindDeadNear(ptUnit, &hFound, &nFound);
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	pdwBusy = MonsterGetAiDoneFlag(MonsterGetAi(CMonsterData(ptUnit)));
	if ((hFound && dwDist > 7) || *pdwBusy)
	{
		if (*pdwBusy == 0)
		{
			CritterModeOnUnit(0, 6, ptUnit, hFound);
			*pdwBusy = 1;
			return;
		}
		if (SeedRand(ptSeed, 100) < 20)
			*pdwBusy = 0;
		*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 32;
		CritterModeHere(7, ptUnit);
		return;
	}
	if (SeedRand(ptSeed, 100) < 75)
	{
		*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 30;
		CritterModeHere(7, ptUnit);
		return;
	}
	CritterStepRandom(ptUnit, 5, 1, 0);
}

static DWORD __fastcall CritterFindDead(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist)
{
	DWORD eType;
	DWORD dwMode;
	int nDist;
	UNIT *ptPlayer;

	eType = ptOther->eType;
	if (eType != UNIT_PLAYER && eType != UNIT_MONSTER)
		return 0;
	dwMode = ptOther->dwMode;
	if (eType == UNIT_PLAYER)
	{
		if (dwMode != 0 && dwMode != 17)
			return eType;
	}
	else if (dwMode != 0 && dwMode != 12)
		return 0;
	nDist = (int)UnitGetProximityMetric(ptUnit, ptOther);
	if (nDist < 3 || nDist > 25)
		return 0;
	ptPlayer = UnitGetPlayer();
	if (UnitGetProximityMetric(ptOther, ptPlayer) <= 7)
		return 0;
	if (!SeedRand(&ptUnit->tSeed, 2))
		return 0;
	*pnDist = nDist;
	*phFound = ptOther;
	return 0;
}

static void __fastcall CritterUpdateClass318(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist)
{
	if (MonsterUnitTestFieldC(ptUnit))
		return;
	if (CritterTestSamePosition(ptUnit, ptNear))
	{
		CritterModeHere(8, ptUnit);
		return;
	}
	if (ptUnit->dwMode != 1)
		return;
	if (dwDist <= 1)
	{
		CritterStepAway(ptUnit, ptNear, 4, 1, 0);
		return;
	}
	if (SeedRand(&ptUnit->tSeed, 100) < 75)
	{
		*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 32;
		CritterModeHere(7, ptUnit);
		return;
	}
	CritterStepRandom(ptUnit, 4, 1, 0);
}

static __inline DWORD CritterTestNearer(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist)
{
	int nDist;

	if (ptUnit != ptOther && (ptOther->eType == UNIT_PLAYER || (ptOther->eType == UNIT_MONSTER && ptOther->dwClassId != 149 && ptOther->dwClassId != 556)) && !UnitIsDead(ptUnit))
	{
		nDist = (int)UnitGetProximityMetric(ptUnit, ptOther);
		if (nDist < *pnDist)
		{
			*phFound = ptOther;
			*pnDist = nDist;
		}
	}
	return 0;
}

static __inline void CritterFindNearestNear(UNIT *ptUnit, UNIT **phFound, int *pnFound)
{
	DWORD hRoom;
	DUNGEONROOM **pptNear;
	DWORD dwNumNear;
	DWORD i;
	UNIT *ptOther;

	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return;
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		for (ptOther = pptNear[i]->ptUnitFirst; ptOther; ptOther = ptOther->ptRoomNext)
		{
			if (CritterTestNearer(ptUnit, ptOther, phFound, pnFound))
				return;
		}
	}
}

static void __fastcall CritterUpdateClass556(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist)
{
	UNIT *hFound;
	int nFound;
	PATH *hPath;

	if (ptUnit->dwMode != 1)
		return;
	if (CollisnTestPoint(UnitGetPathRoom(ptUnit), D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 448))
	{
		CritterModeHere(8, ptUnit);
		return;
	}
	hFound = NULL;
	nFound = 2147483647;
	CritterFindNearestNear(ptUnit, &hFound, &nFound);
	if (!hFound)
		return;
	hPath = ptUnit->ptPath;
	PathSetCollisionMask(hPath, 15361);
	if (nFound < 6)
	{
		PathSetCollisionMask(hPath, 3073);
		if (CritterStepAway(ptUnit, hFound, 6, 1, 120))
			return;
		CritterStepRandom(ptUnit, 6, 1, 120);
		return;
	}
	if (SeedRand(&ptUnit->tSeed, 100) < 30)
	{
		CritterStepRandom(ptUnit, 2, 1, 0);
		return;
	}
	*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 5;
}

static void __fastcall CritterUpdateClass574(UNIT *ptUnit, UNIT *ptNear, DWORD dwDist)
{
	D2SEED *ptSeed;
	DWORD dwMissile;
	int nX;
	int nY;
	UNIT *ptMissile;

	ptSeed = (D2SEED *)&ptUnit->tSeed;
	if (!UnitGetPlayer())
	{
		*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 5;
		return;
	}
	if (SeedRand(ptSeed, 100) >= 5)
		return;
	dwMissile = SeedRand(ptSeed, 4) + 570;
	nX = (int)D2CommonUnitGetX(ptUnit) + (int)SeedRand(ptSeed, 60) - 30;
	nY = (int)D2CommonUnitGetY(ptUnit) + (int)SeedRand(ptSeed, 60) - 30;
	ptMissile = MissileSpawnAtPosition(ptUnit, dwMissile, nX, nY, 1);
	if (!ptMissile)
		return;
	if (SeedRand(ptSeed, 2))
	{
		ParticleSetPlace(ptMissile, 0, 0, -100);
		ParticleSetSpeed(ptMissile, 0, 0, 6, 1);
		ParticleSetEnd(ptMissile, 0, 0, 300, 1);
		ParticleSetEndFromBelow(ptMissile, 1);
	}
	else
	{
		ParticleSetPlace(ptMissile, 0, 0, 300);
		ParticleSetSpeed(ptMissile, 0, 0, (DWORD)-6, 1);
		ParticleSetEnd(ptMissile, 0, 0, (DWORD)-100, 1);
		ParticleSetEndFromBelow(ptMissile, 0);
	}
	ParticleUpdate(ptMissile);
	MissileSetRange(ptMissile, 60);
	MissileSetRangeLeft(ptMissile, 60);
	MissileSetScratchFirst(ptMissile, 100);
	MissileSetScratchSecond(ptMissile, 300);
}
