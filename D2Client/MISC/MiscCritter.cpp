#include "D2Client.h"

static UNIT *sgahNear[8];
#define MISSILE_CLEAR(t) \
	{ int iClear_; for (iClear_ = 0; iClear_ < (int)(sizeof(t) / sizeof(DWORD)); iClear_++) \
		((DWORD *)&(t))[iClear_] = 0; }
static DWORD __fastcall CritterFindNearest(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist);
static BOOL __fastcall CritterStepAway(UNIT *ptUnit, UNIT *ptTarget, BYTE bStep, DWORD dwMode, DWORD dwArg5);
static void __fastcall CritterStepRandom(UNIT *ptUnit, BYTE bStep, DWORD dwMode, DWORD dwArg4);
static void __fastcall CritterSkillHere(UNIT *ptUnit);
static void __fastcall CritterCastHere(UNIT *ptUnit);
static void __fastcall CritterSetWait(UNIT *ptUnit, int nValue);
static BOOL __fastcall CritterTestSamePosition(UNIT *ptUnit, UNIT *ptOther);
static void __fastcall CritterUpdateBird(UNIT *ptUnit, DWORD dwEdx, DWORD dwUnused3);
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

	dwRoom = UnitGetPathRoom_018(ptUnit);
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(dwMissile);
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	UnitGetPosition_ut(ptUnit, &tPos);
	i = 0;
	do
	{
		nX = (int)SeedRand_0fv(ptSeed, 5) + tPos.x - 2;
		nY = (int)SeedRand_0fv(ptSeed, 5) + tPos.y - 2;
		dwRoom = (DWORD)DungeonFindRoomGame_pr(dwRoom, nX, nY);
		if (!CollisnTestSize_n0h(dwRoom, nX, nY, ptMonStats->dwSizeX, 7953))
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

	dwLevel = DungeonRoomGetLevelId_r3(ptRoom);
	if (!dwLevel)
		return;
	ptLevel = (LEVELDATAREC *)LvlTblsGetLevelData_9zg(dwLevel);
	if (ptRoom)
		ptSeed = (D2SEED *)&((DUNGEONROOM *)ptRoom)->unobserved_3c;
	else
		ptSeed = NULL;
	for (i = 0; i < 5; i++)
	{
		if (!ptLevel->C[i])
			return;
		if (SeedRand_0fv(ptSeed, 100) >= (DWORD)ptLevel->CA[i])
			continue;
		ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptLevel->C[i]);
		nRange = (int)ptMonStats->bMaxGrp - (int)ptMonStats->bMinGrp;
		nCount = (nRange ? (int)SeedRand_0fv(ptSeed, nRange) : 0) + ptMonStats->bMinGrp;
		if (ptLevel->CD[i])
			nCount = ptLevel->CD[i] * nCount;
		if (nCount <= 0)
			continue;
		nLeftToSpawn = nCount;
		do
		{
			dwClass = ptLevel->C[i];
			DungeonRoomCopyRects_d2(ptRoom, atRect);
			nTop = atRect[0].nY;
			nLeft = atRect[0].nX;
			nWidth = atRect[0].nWidth - 1;
			nHeight = atRect[0].nHeight - 1;
			dwSizeX = ((MONSTATS *)MonsterTblsGetStats_e3(dwClass))->dwSizeX;
			for (j = 0; j < 10; j++)
			{
				nX = (nWidth ? (int)SeedRand_0fv(ptSeed, nWidth) : 0) + nLeft;
				nY = (nHeight ? (int)SeedRand_0fv(ptSeed, nHeight) : 0) + nTop;
				if (!CollisnTestSize_n0h(ptRoom, nX, nY, dwSizeX, 7953))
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
	dwRoom = UnitGetPathRoom_018(ptUnit);
	if (!dwRoom)
		return 0;
	DungeonRoomGetNear_tm2(dwRoom, &pptNear, &dwNumNear);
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

static __inline UNIT *CritterFindNearestSlot(UNIT *ptUnit, int *pnNear)
{
	UNIT *ptNear;
	UNIT **pptSlot;
	UNIT *ptOther;
	int nDist;
	int nLeft;

	ptNear = NULL;
	pptSlot = sgahNear;
	nLeft = 8;
	do
	{
		ptOther = *pptSlot;
		if (ptOther && ptOther->dwMode != 0 && ptOther->dwMode != 12)
		{
			nDist = (int)UnitGetProximityMetric_1g1(ptUnit, ptOther);
			if (nDist < *pnNear)
			{
				ptNear = *pptSlot;
				*pnNear = nDist;
			}
		}
		pptSlot++;
		nLeft--;
	} while (nLeft);
	return ptNear;
}

void __fastcall CritterUpdate(UNIT *ptUnit)
{
	UNITMODEARGS tArgs;
	int *pnWait;
	int nNear;
	UNIT *ptNear;
	int nWait;
	DWORD dwMode;

	pnWait = MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit)));
	if (*pnWait > 0)
	{
		(*pnWait)--;
		return;
	}
	nNear = 2147483647;
	ptNear = CritterFindNearestSlot(ptUnit, &nNear);
	if (!ptNear)
	{
		ptNear = UnitGetPlayer();
		if (!ptNear)
		{
			*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 25;
			MISSILE_CLEAR(tArgs);
			tArgs.field_00 = UnitGetX_ypi(ptUnit);
			tArgs.field_04 = UnitGetY_a1(ptUnit);
			MonsterOnMode(7, ptUnit, &tArgs);
			return;
		}
	}
	if (nNear > 30)
	{
		nWait = nNear - 15;
		if (nWait > 200)
			nWait = 200;
		*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = nWait;
		MISSILE_CLEAR(tArgs);
		tArgs.field_00 = UnitGetX_ypi(ptUnit);
		tArgs.field_04 = UnitGetY_a1(ptUnit);
		MonsterOnMode(7, ptUnit, &tArgs);
		return;
	}
	switch (ptUnit->dwClassId)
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
		PathSetCollisionMask_pz(hPath, 7169);
		if (nFound < 4)
		{
			PathSetCollisionMask_pz(hPath, 3073);
			if (CritterStepAway(ptUnit, hFound, 4, 12, 120))
				return;
			CritterStepRandom(ptUnit, 4, 12, 120);
			return;
		}
		if (SeedRand_0fv(&ptUnit->tSeed, 100) < 30)
		{
			CritterStepRandom(ptUnit, 2, 1, 0);
			return;
		}
		*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 5;
		return;
	}
	case 159:
		if (ptUnit->dwMode != 1)
			return;
		if ((DWORD)nNear < 5)
		{
			if (SeedRand_0fv(&ptUnit->tSeed, 100) < 66)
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
		dwMode = ptUnit->dwMode;
		if (MonsterUnitTestFieldC_z(ptUnit))
			return;
		if (CritterTestSamePosition(ptUnit, ptNear))
		{
			CritterSkillHere(ptUnit);
			return;
		}
		if (dwMode != 1)
			return;
		if (SeedRand_0fv(&ptUnit->tSeed, 100) < 40)
		{
			CritterSetWait(ptUnit, 20);
			CritterCastHere(ptUnit);
			return;
		}
		CritterStepRandom(ptUnit, 4, 1, 0);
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
		if (MonsterUnitTestFieldC_z(ptUnit))
			return;
		if (CritterTestSamePosition(ptUnit, ptNear))
		{
			CritterSkillHere(ptUnit);
			return;
		}
		if (ptUnit->dwMode != 1)
			return;
		if ((DWORD)nNear <= 1)
		{
			CritterStepAway(ptUnit, ptNear, 4, 1, 0);
			return;
		}
		if (SeedRand_0fv(&ptUnit->tSeed, 100) < 75)
		{
			CritterSetWait(ptUnit, 32);
			CritterCastHere(ptUnit);
			return;
		}
		CritterStepRandom(ptUnit, 4, 1, 0);
		return;
	case 320:
		CritterCastHere(ptUnit);
		return;
	default:
		CritterCastHere(ptUnit);
		return;
	}
}

static DWORD __fastcall CritterFindNearest(UNIT *ptUnit, UNIT *ptOther, UNIT **phFound, int *pnDist)
{
	int nDist;

	if (ptUnit != ptOther && (ptOther->eType == UNIT_PLAYER || (ptOther->eType == UNIT_MONSTER && ptOther->dwClassId != 149)))
	{
		nDist = (int)UnitGetProximityMetric_1g1(ptUnit, ptOther);
		if (nDist < *pnDist)
		{
			*phFound = ptOther;
			*pnDist = nDist;
		}
	}
	return 0;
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

	dwX = UnitGetX_ypi(ptUnit);
	dwY = UnitGetY_a1(ptUnit);
	dwTargetX = UnitGetX_ypi(ptTarget);
	dwTargetY = UnitGetY_a1(ptTarget);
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
	dwSize = PathGetCollisionMask_pdq(hPath);
	if (CollisnTestSize_n0h(UnitGetPathRoom_018(ptUnit), dwX + nStepX, dwY + nStepY, 1, dwSize))
		return FALSE;
	tArgs.field_08 = 0;
	tArgs.field_00 = bStep * nStepX + dwX;
	tArgs.field_04 = bStep * nStepY + dwY;
	tArgs.field_0c = PathGetType_eqa(hPath);
	tArgs.field_10 = dwArg5;
	tArgs.field_14 = PathGetDistMax_mc(hPath);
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

	dwX = UnitGetX_ypi(ptUnit);
	dwY = UnitGetY_a1(ptUnit);
	nStepX = bStep;
	nStepY = bStep;
	if (SeedRand_0fv(&ptUnit->tSeed, 2))
		nStepX = -nStepX;
	if (SeedRand_0fv(&ptUnit->tSeed, 2))
		nStepY = -nStepY;
	hPath = ptUnit->ptPath;
	tArgs.field_00 = nStepX + dwX;
	tArgs.field_04 = nStepY + dwY;
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType_eqa(hPath);
	tArgs.field_10 = dwArg4;
	tArgs.field_14 = PathGetDistMax_mc(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static __inline void CritterModeHere(DWORD dwMode, UNIT *ptUnit)
{
	UNITMODEARGS tArgs;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.field_00 = UnitGetX_ypi(ptUnit);
	tArgs.field_04 = UnitGetY_a1(ptUnit);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static void __fastcall CritterSkillHere(UNIT *ptUnit)
{
	CritterModeHere(8, ptUnit);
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

static BOOL __fastcall CritterTestSamePosition(UNIT *ptUnit, UNIT *ptOther)
{
	DWORD dwX;
	DWORD dwY;
	DWORD dwOtherX;
	DWORD dwOtherY;

	dwX = UnitGetX_ypi(ptUnit);
	dwY = UnitGetY_a1(ptUnit);
	dwOtherX = UnitGetX_ypi(ptOther);
	dwOtherY = UnitGetY_a1(ptOther);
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
	tArgs.field_0c = PathGetType_eqa(hPath);
	tArgs.field_10 = dwArg;
	tArgs.field_14 = PathGetDistMax_mc(hPath);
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
	nDist = (int)UnitGetProximityMetric_1g1(ptUnit, ptPlayer);
	if (*pdwDone && nDist > 25)
	{
		UnitDestroyClientById(ptUnit->dwId, UNIT_MONSTER);
		return;
	}
	*pdwDone = 1;
	ptSeed = (D2SEED *)&ptUnit->tSeed;
	if (SeedRand_0fv(ptSeed, 2))
	{
		nOffX = 40;
		nOffY = (int)SeedRand_0fv(ptSeed, 40);
	}
	else
	{
		nOffX = (int)SeedRand_0fv(ptSeed, 40);
		nOffY = 40;
	}
	if (SeedRand_0fv(ptSeed, 2))
		nOffX = -nOffX;
	if (SeedRand_0fv(ptSeed, 2))
	{
		nOffY = -nOffY;
		dwX = UnitGetX_ypi(ptPlayer);
	}
	else
	{
		dwX = UnitGetX_ypi(ptPlayer);
	}
	dwX += nOffX;
	dwY = UnitGetY_a1(ptPlayer) + nOffY;
	dwUnitX = UnitGetX_ypi(ptUnit);
	dwUnitY = UnitGetY_a1(ptUnit);
	PathSetDistMax_0q(ptUnit->ptPath, 90);
	nOffX = (int)(dwX - dwUnitX);
	nOffY = (int)(dwY - dwUnitY);
	CritterModeToSpot(1, ptUnit, dwX + nOffX * 2, 0, dwY + nOffY * 2);
}

static __inline void CritterModeOnUnit(DWORD dwMode, DWORD dwArg, UNIT *ptUnit, UNIT *ptTarget)
{
	UNITMODEARGS tArgs;
	PATH *hPath;

	hPath = ptUnit->ptPath;
	tArgs.field_00 = ptTarget->eType;
	tArgs.field_04 = ptTarget->dwId;
	tArgs.field_08 = 0;
	tArgs.field_0c = PathGetType_eqa(hPath);
	tArgs.field_10 = dwArg;
	tArgs.field_14 = PathGetDistMax_mc(hPath);
	MonsterOnMode(dwMode, ptUnit, &tArgs);
}

static __inline void CritterFindDeadNear(UNIT *ptUnit, UNIT **phFound, int *pnFound)
{
	DWORD hRoom;
	DUNGEONROOM **pptNear;
	DWORD dwNumNear;
	DWORD i;
	UNIT *ptOther;

	hRoom = UnitGetPathRoom_018(ptUnit);
	if (!hRoom)
		return;
	DungeonRoomGetNear_tm2(hRoom, &pptNear, &dwNumNear);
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
		dwX = UnitGetX_ypi(ptUnit);
		dwY = UnitGetY_a1(ptUnit);
		dwTargetX = UnitGetX_ypi(ptTarget);
		dwTargetY = UnitGetY_a1(ptTarget);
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
		if (SeedRand_0fv(ptSeed, 100) < 20)
			*pdwBusy = 0;
		*MonsterGetAiWaitCounter(MonsterGetAi(CMonsterData(ptUnit))) = 32;
		CritterModeHere(7, ptUnit);
		return;
	}
	if (SeedRand_0fv(ptSeed, 100) < 75)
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
	nDist = (int)UnitGetProximityMetric_1g1(ptUnit, ptOther);
	if (nDist < 3 || nDist > 25)
		return 0;
	ptPlayer = UnitGetPlayer();
	if (UnitGetProximityMetric_1g1(ptOther, ptPlayer) <= 7)
		return 0;
	if (!SeedRand_0fv(&ptUnit->tSeed, 2))
		return 0;
	*pnDist = nDist;
	*phFound = ptOther;
	return 0;
}
