#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterRegion.cpp"

#include "../D2game.h"
#include "D2Macros.h"
#include "D2CMP.imports.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "Monster.h"
#include "MonsterAI.h"
#include "MonsterEval.h"
#include "MonsterMsg.h"
#include "MonsterUnique.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a4q2.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../AI/AiGeneral.h"
#include "../GUILDS/Guilds.h"
#include "MonsterSpawn.h"
#include "Fog.imports.h"

struct LEVELWARPS
{
 	int			anX[9];
 	int			anY[9];
 	int			nCount;
};
typedef struct LEVELWARPS LEVELWARPS;

struct LEVELSTXT
{
 	BYTE		unobserved_00[2];
 	BYTE		bAct;
 	BYTE		unobserved_03[8 - 3];
 	int			nWarpDist;
 	BYTE		unobserved_0c[16 - 12];
 	int			nMonDen;
 	BYTE		unobserved_14[22 - 20];
 	BYTE		bMonWndr;
};
typedef struct LEVELSTXT LEVELSTXT;

static int sgnCritterClass[1] =
{
	270,
};
struct CRITTERRUN
{
 	BYTE		bFirst;
 	BYTE		bCount;
};
static struct CRITTERRUN sgatCritterRun[6] =
{
	{ 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
};

BOOL __fastcall MonsterFindSpawnPoint(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, int nClass, int *pnX, int *pnY, BOOL bAwayFromWarps)
{
	RECT atRect[2];
	D2SEED *ptSeed;
	LEVELWARPS *ptWarps;
	BOOL bArea;
	int nLogic;
	int nX0;
	int nY0;
	int nWidth;
	int nHeight;
	int nTry;
	int nX;
	int nY;
	int nLevelId;
	int nWarpDist;
	LEVELSTXT *ptLevel;
	int nDX;
	int nDY;
	int nWarpX;
	int nWarpY;
	int i;
	BYTE bAct;

	if (!ptArea)
	{
		DungeonRoomCopyRects(hRoom, atRect);
		nX0 = atRect[0].left + 1;
		nY0 = atRect[0].top + 1;
		nWidth = atRect[0].right - 1;
		nHeight = atRect[0].bottom - 1;
		nLogic = 0;
		bArea = FALSE;
	}
	else
	{
		CopyRect(&atRect[0], &ptArea->tRect);
		EnvTileToSubtile((int *)&atRect[0].left, (int *)&atRect[0].top);
		EnvTileToSubtile((int *)&atRect[0].right, (int *)&atRect[0].bottom);
		bArea = TRUE;
		nX0 = atRect[0].left + 1;
		nY0 = atRect[0].top + 1;
		nWidth = atRect[0].right - nX0;
		nHeight = atRect[0].bottom - nY0;
		nLogic = ptArea->nLogic;
	}
	if (hRoom)
		ptSeed = &ROOM5(hRoom)->tSeed;
	else
		ptSeed = NULL;
	for (nTry = 0; nTry < 20; nTry++)
	{
		nX = (int)SeedRand(ptSeed, nWidth) + nX0;
		nY = (int)SeedRand(ptSeed, nHeight) + nY0;
		if (bAwayFromWarps && hRoom)
		{
			nLevelId = (int)DungeonRoomGetLevelId(hRoom);
			if (nLevelId)
			{
				ptWarps = (LEVELWARPS *)DungeonRoomGetLevelWarpX(hRoom);
				if (ptWarps)
				{
					ptLevel = (LEVELSTXT *)LvlTblsGetLevelData(nLevelId);
					nWarpDist = ptLevel->nWarpDist;
					for (i = 0; i < ptWarps->nCount; i++)
					{
						nDX = nX - ptWarps->anX[i];
						nDY = nY - ptWarps->anY[i];
						if (nDY * nDY + nDX * nDX < nWarpDist)
							goto lNext;
					}

					DungeonGetWarpRoom(ptGame->ptAct[DrlgGetActNum(nLevelId)], nLevelId, 11, &nWarpX, &nWarpY);
					if (nWarpX > 0 && nWarpY > 0)
					{
						EnvTileToSubtile(&nWarpX, &nWarpY);
						nDX = nX - nWarpX;
						nDY = nY - nWarpY;
						if (nDY * nDY + nDX * nDX < nWarpDist)
							continue;
					}
				}
			}
		}
		if (bArea)
		{
			if (DungeonGetLogicValue(hRoom, nX, nY) != nLogic)
				continue;
			if (MonsterSpawnInArea(ptGame, hRoom, ptArea, nX, nY, nClass, 1, -1, 1))
				break;
		}
		else if (MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, -1, 1))
			break;
	lNext:;
	}
	if (nTry >= 20)
		return FALSE;
	*pnX = nX;
	*pnY = nY;
	return TRUE;
}

static __inline int MonRandI(D2SEED *ptSeed, int n)
{
	if (n)
		return (int)SeedRand(ptSeed, n);
	return 0;
}

static UNIT * __fastcall MonsterSpawnPlain(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwArg)
{
	MONSTATSTXT *ptStats;
	UNIT *hMonster;
	DWORD dwFlags;

	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(nClass);
	if (nClass == 434)
	{
		nX--;
		if (!QuestsTestQuest(ptGame, 32))
			dwArg = 12;
	}
	if (ptStats->bIsCritter)
		return NULL;
	dwFlags = 0;
	if (ptStats->bNeverCount)
		dwFlags = 8;
	hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, dwArg, -1, dwFlags);
	if (hMonster)
	{
		if (ptStats->bOpensObject)
		{
			if (nClass == 432)
			{
				SUnitCreate(2, 571, (int)UnitGetX(hMonster), (int)UnitGetY(hMonster), ptGame, hRoom, 1, 0, 0);
				return hMonster;
			}
			if (nClass == 433)
			{
				SUnitCreate(2, 572, (int)UnitGetX(hMonster), (int)UnitGetY(hMonster), ptGame, hRoom, 1, 0, 0);
				return hMonster;
			}
		}
		return hMonster;
	}
	switch (nClass)
	{
	case 229:
	case 284:
	case 285:
	case 286:
	case 287:
	case 288:
	case 392:
	case 393:
		break;
	default:
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, dwArg, 4, dwFlags);
	}
	return hMonster;
}

UNIT * __fastcall MonsterSpawnClass(GAME *ptGame, GAMEROOM *hRoom, int nClass, int nX, int nY, DWORD dwArg)
{
	UNIT *hMonster;

	hMonster = NULL;
	if (nClass >= 612 && nClass <= 677)
		return MonsterUniqueSpawnSuper(ptGame, hRoom, nX, nY, 3, nClass - 612);
	switch (nClass)
	{
	case 585:
	case 586:
	{
		DWORD dwFlags;
		int nLevelId;
		int nOffset;

		nLevelId = (int)DungeonRoomGetLevelId(hRoom);
		dwFlags = 0;
		if (nClass == 585)
			dwFlags = 4;
		nOffset = 0;
		switch (nLevelId)
		{
		case 76:
		case 77:
		case 78:
			nOffset = 1;
			break;
		case 92:
		case 93:
			nOffset = 2;
			break;
		case 86:
		case 87:
		case 88:
		case 89:
		case 90:
		case 91:
			nOffset = 0;
			break;
		}
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, 261 + nOffset, dwArg, -1, dwFlags);
		break;
	}
	case 580:
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, 267, dwArg, -1, 0);
		break;
	case 577:
	{
		MONSTATSTXT *ptStats;
		MONREGION *ptRegion;
		int nPicked;

		ptRegion = (MONREGION *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, DungeonRoomGetLevelIdChecked(hRoom));
		nPicked = MonsterRegionPickClass(ptRegion, hRoom, &ptStats, 0, 1);
		if (!ptStats)
			return NULL;
		MonsterUniqueSpawnBoss(ptGame, hRoom, NULL, nPicked, 0);
		break;
	}
	case 578:
	{
		MONSTATSTXT *ptStats;
		MONREGION *ptRegion;
		UNIT *hMinion;
		int nPicked;
		int nCount;

		ptRegion = (MONREGION *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, DungeonRoomGetLevelIdChecked(hRoom));
		nPicked = MonsterRegionPickClass(ptRegion, hRoom, &ptStats, 0, 1);
		if (!ptStats)
			return NULL;
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nPicked, dwArg, -1, 0);
		if (!hMonster)
			break;
		MonsterUniqueMakeChampion(ptGame, hMonster, 16);
		if (!MonsterUniqueIsChampion(((MONSTERDATA *)hMonster->uTypeData)->ptUnique))
			break;
		for (nCount = (int)SeedRand(&hMonster->tSeed, 3) + 1; nCount > 0; nCount--)
		{
			hMinion = MonsterSpawnMinion(ptGame, NULL, hMonster, nPicked, 1, 4, 0);
			if (hMinion)
				MonsterUniqueMakeChampion(ptGame, hMinion, 16);
		}
		return hMonster;
	}
	case 579:
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, 266, dwArg, -1, 0);
		break;
	case 583:
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, 284, dwArg, -1, 8);
		break;
	case 592:
	case 593:
	case 597:
	case 598:
	case 600:
	case 602:
	case 603:
	case 604:
	case 605:
	case 606:
	case 607:
	{
		int nLevelId;
		DWORD dwMode;

		dwMode = dwArg;
		nLevelId = (int)DungeonRoomGetLevelId(hRoom);
		switch (nClass)
		{
		case 592:
			nClass = 19;
			break;
		case 593:
			nClass = 58;
			break;
		case 597:
			nClass = 141;
			break;
		case 598:
			nClass = 278;
			break;
		case 600:
			nClass = nLevelId != 110 ? 492 : 529;
			break;
		case 602:
			nClass = 453;
			break;
		case 603:
			nClass = 506;
			break;
		case 604:
			nClass = 453;
			dwMode = 12;
			break;
		case 605:
			nClass = nLevelId != 110 ? 492 : 529;
			dwMode = 12;
			break;
		case 606:
			nClass = 522;
			dwMode = 12;
			break;
		case 607:
			nClass = 438;
			dwMode = 12;
			break;
		}
		{
		int nPopClass;

		nPopClass = (int)MonsterResolvePopulationIndex(hRoom, nClass);
		{
		int nRunCount;
		int nRunIndex;

		MonsterTblsGetRun(nPopClass, &nRunCount, &nRunIndex);
		switch (nPopClass - nRunIndex)
		{
		case 19:
			if (nLevelId == 6)
				nPopClass = 20;
			else if (nLevelId == 7 || nLevelId == 12 || nLevelId == 16)
				nPopClass = 21;
			break;
		case 58:
			if (nLevelId == 6)
				nPopClass = 59;
			else if (nLevelId == 7)
				nPopClass = 59;
			else if (nLevelId == 12)
				nPopClass = 60;
			else if (nLevelId == 16)
				nPopClass = 60;
			break;
		}
		}
		{
		MONSTATSTXT *ptStats;
		DWORD dwFlags;

		ptStats = (MONSTATSTXT *)MonsterTblsGetStats(nPopClass);
		dwFlags = 0;
		if (ptStats->bNeverCount)
			dwFlags = 8;
		hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nPopClass, dwMode, -1, dwFlags);
		if (!hMonster)
		{
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nPopClass, dwMode, 4, dwFlags);
			if (!hMonster)
				break;
		}
		}
		}
		if (nClass == 438)
		{
			int nFrame;

			nFrame = ptGame->nFrame + SeedRand(&hMonster->tSeed, 50) + 250;
			EventAdd(ptGame, hMonster, 7, nFrame);
		}
		if (hMonster && dwMode == 12)
			hMonster->dwFlags0 |= 33554432;
		return hMonster;
	}
	case 599:
	case 601:
	{
		MONSTATSTXT *ptStats;
		DRLGLOGICNODE *ptArea;
		UNIT *hLeader;
		int nLevelId, nCount;
		int nPopClass;
		BYTE bMinGrp, bMaxGrp;

		nLevelId = (int)DungeonRoomGetLevelId(hRoom);
		switch (nClass)
		{
		case 599:
			nClass = nLevelId != 110 ? 492 : 529;
			break;
		case 601:
			nClass = 453;
			break;
		}
		nPopClass = (int)MonsterResolvePopulationIndex(hRoom, nClass);
		ptStats = (MONSTATSTXT *)MonsterTblsGetStats(nPopClass);
		bMinGrp = ptStats->bMinGrp;
		bMaxGrp = ptStats->bMaxGrp;
		if (!bMinGrp && !bMaxGrp || bMaxGrp < bMinGrp)
			break;
		ptArea = (DRLGLOGICNODE *)DungeonRoomGetLogicNode(hRoom, nX, nY);
		if (!ptArea)
			break;
		hLeader = MonsterSpawnInArea(ptGame, hRoom, ptArea, nX, nY, nPopClass, 1, -1, 0);
		if (!hLeader)
			break;
		bMinGrp--;
		bMaxGrp--;
		for (nCount = MonRandI(&hLeader->tSeed, bMaxGrp - bMinGrp + 1) + bMinGrp; nCount > 0; nCount--)
			MonsterSpawnMinion(ptGame, ptArea, hLeader, nPopClass, 1, 3, 0);
		break;
	}
	case 498:
	case 517:
		if (QuestsTestQuest(ptGame, 31) && DungeonRoomGetLevelId(hRoom) == 110)
			nClass++;
		hMonster = MonsterSpawnPlain(ptGame, hRoom, nClass, nX, nY, dwArg);
		break;
	default:
		if (nClass >= 575)
			break;
		hMonster = MonsterSpawnPlain(ptGame, hRoom, nClass, nX, nY, dwArg);
		break;
	}
	return hMonster;
}

struct MONSTATSSPAWN7
{
 	BYTE		unobserved_000[857];
 	BYTE		bSparsePopulate;
};

static __inline UNIT *MonsterPopulateGroup(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, int nClass, BYTE bMinGrp, BYTE bMaxGrp)
{
	UNIT *hLeader;
	int nX;
	int nY;
	int nMinions;

	if (!bMinGrp && !bMaxGrp)
		return NULL;
	if (bMinGrp && bMaxGrp < bMinGrp)
		return NULL;
	if (!MonsterFindSpawnPoint(ptGame, hRoom, ptArea, nClass, &nX, &nY, TRUE))
		return NULL;
	hLeader = MonsterSpawnInArea(ptGame, hRoom, ptArea, nX, nY, nClass, 1, -1, 0);
	if (!hLeader)
		return NULL;
	bMinGrp--;
	bMaxGrp--;
	if (((MONSTATSTXT *)MonsterTblsGetStats(nClass))->bOpensObject && nClass == 528)
		SUnitCreate(2, 562, (int)UnitGetX(hLeader), (int)UnitGetY(hLeader), ptGame, hRoom, 1, 0, 0);
	for (nMinions = MonRandI(&hLeader->tSeed, bMaxGrp - bMinGrp + 1) + bMinGrp; nMinions > 0; nMinions--)
		MonsterSpawnMinion(ptGame, ptArea, hLeader, nClass, 1, 3, 0);
	return hLeader;
}

extern void MonsterPopulateAreas(GAME *ptGame, GAMEROOM *hRoom);
__inline void MonsterPopulateAreas(GAME *ptGame, GAMEROOM *hRoom)
{
	MONREGION *ptRegion;
	MONSTATSTXT *ptStats;
	DRLGLOGICNODE *ptArea;
	FORMATIONPOINT *ptFormation;
	D2SEED *ptSeed;
	UNIT *hLeader;
	UNIT *hMinion;
	RECT tRect;
	BOOL bSpawned;
	int nTries;
	int nPicked;
	int nKind;
	int nMinions;

	ptArea = (DRLGLOGICNODE *)DungeonRoomGetLogicList(hRoom);
	ptRegion = (MONREGION *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, DungeonRoomGetLevelIdChecked(hRoom));
	if ((int)ptRegion->dwMonDen > 100000)
		ptRegion->dwMonDen = 100000;
	bSpawned = FALSE;
	if (!ptArea)
		return;
	for (; ptArea; ptArea = ptArea->ptNext)
	{
		if (!ptArea->nLogic || ptArea->field_20)
			continue;
		CopyRect(&tRect, &ptArea->tRect);
		if (!tRect.left && !tRect.right)
			continue;
		EnvTileToSubtile((int *)&tRect.left, (int *)&tRect.top);
		EnvTileToSubtile((int *)&tRect.right, (int *)&tRect.bottom);
		nTries = (tRect.bottom - tRect.top) / 3 * ((tRect.right - tRect.left) / 3);
		if (hRoom)
			ptSeed = &ROOM5(hRoom)->tSeed;
		else
			ptSeed = NULL;
		while (nTries > 0)
		{
			if (SeedRand(ptSeed, 100000) > ptRegion->dwMonDen)
			{
				nTries--;
				continue;
			}
			nPicked = MonsterRegionPickClass(ptRegion, hRoom, &ptStats, 20, 0);
			if (!ptStats)
				return;
			nKind = MonsterRegionGetKind(ptRegion, hRoom);
			if (nKind == 1)
				nKind = 2;
			switch (nKind)
			{
			case 0:
				nPicked = MonsterRegionPickClass(ptRegion, hRoom, &ptStats, 0, 1);
				hLeader = MonsterUniqueSpawnBoss(ptGame, hRoom, ptArea, nPicked, 1);
				if (hLeader)
				{
					if (MonsterUniqueIsChampion(((MONSTERDATA *)hLeader->uTypeData)->ptUnique))
					{
						for (nMinions = (int)SeedRand(&hLeader->tSeed, 3) + 1; nMinions > 0; nMinions--)
						{
							hMinion = MonsterSpawnMinion(ptGame, ptArea, hLeader, nPicked, 1, 4, 0);
							if (hMinion)
								MonsterUniqueMakeChampion(ptGame, hMinion, 16);
						}
					}
					goto lSpawned;
				}
				break;
			case 1:
			{
				int nX;
				int nY;

				ptFormation = MonsterPickFormation(hRoom);
				if (!MonsterFindFormationPoint(ptGame, hRoom, NULL, nPicked, ptFormation, &nX, &nY))
					goto lNextTry;
				hLeader = (UNIT *)MonsterSpawnFormation(ptGame, hRoom, nX, nY, NULL, nPicked, 1, ptFormation, 0);
				break;
			}
			default:
			{
				int nRunCount;
				int nRunIndex;
				BYTE bMinGrp;
				BYTE bMaxGrp;

				bMaxGrp = 0;
				bMinGrp = 0;
				MonsterTblsGetRun(nPicked, &nRunCount, &nRunIndex);
				if (nPicked - nRunIndex != 19 && nPicked - nRunIndex != 91)
				{
					bMinGrp = ptStats->bMinGrp;
					bMaxGrp = ptStats->bMaxGrp;
				}
				hLeader = NULL;
				if (!((struct MONSTATSSPAWN7 *)ptStats)->bSparsePopulate || SeedRand(ptSeed, 100) <= ((struct MONSTATSSPAWN7 *)ptStats)->bSparsePopulate)
					hLeader = MonsterPopulateGroup(ptGame, hRoom, ptArea, nPicked, bMinGrp, bMaxGrp);
				break;
			}
			}
			if (!hLeader)
				goto lNextTry;
lSpawned:
			bSpawned = TRUE;
lNextTry:
			nTries--;
		}
	}
	if (bSpawned)
		ptRegion->dwRoomsWithMonsters++;
}

void __fastcall MonsterPopulateRoom(GAME *ptGame, GAMEROOM *hRoom)
{
	MONREGION *ptRegion;
	int nLevelId;

	ptRegion = (MONREGION *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, DungeonRoomGetLevelId(hRoom));
	if (!ptRegion)
		return;
	ptRegion->dwRoomsPopulated++;
	nLevelId = (int)DungeonRoomGetLevelIdChecked(hRoom);
	if (!nLevelId)
		return;
	if (ptRegion->nRooms < 0)
		ptRegion->nRooms = DungeonActCountLevelRooms(ptGame->ptAct[ptRegion->bAct], nLevelId);
	if (!ptRegion->dwMonDen || !ptRegion->nRooms)
		return;
	if (DungeonRoomGetLevelId(hRoom) == 108 && A4Q2MonstersReleased(ptGame))
		return;
	MonsterPopulateAreas(ptGame, hRoom);
}

BOOL __fastcall MonsterFindFormationPoint(GAME *ptGame, GAMEROOM *hRoom, DRLGLOGICNODE *ptArea, int nClass, FORMATIONPOINT *ptFormation, int *pnX, int *pnY)
{
	RECT atRect[2];
	D2SEED *ptSeed;
	FORMATIONPOINT *ptPoint;
	BOOL bArea;
	int nLogic;
	int nX0;
	int nY0;
	int nWidth;
	int nHeight;
	int nCount;
	int nTry;
	int nX;
	int nY;
	int i;

	if (!ptArea)
	{
		DungeonRoomCopyRects(hRoom, atRect);
		nX0 = atRect[0].left + 1;
		nY0 = atRect[0].top + 1;
		nWidth = atRect[0].right - 1;
		nHeight = atRect[0].bottom - 1;
		nLogic = 0;
		bArea = FALSE;
	}
	else
	{
		CopyRect(&atRect[0], &ptArea->tRect);
		EnvTileToSubtile((int *)&atRect[0].left, (int *)&atRect[0].top);
		EnvTileToSubtile((int *)&atRect[0].right, (int *)&atRect[0].bottom);
		bArea = TRUE;
		nX0 = atRect[0].left + 1;
		nY0 = atRect[0].top + 1;
		nWidth = atRect[0].right - nX0;
		nHeight = atRect[0].bottom - nY0;
		nLogic = ptArea->nLogic;
	}
	if (hRoom)
		ptSeed = &ROOM5(hRoom)->tSeed;
	else
		ptSeed = NULL;
	nCount = ptFormation->nX;
	ptFormation++;
	for (nTry = 0; nTry < 20; nTry++)
	{
		nX = (int)SeedRand(ptSeed, nWidth) + nX0;
		nY = (int)SeedRand(ptSeed, nHeight) + nY0;
		for (ptPoint = ptFormation, i = 0; i < nCount; ptPoint++, i++)
		{
			if (bArea)
			{
				if (DungeonGetLogicValue(hRoom, ptPoint->nX + nX, ptPoint->nY) != nLogic)
					break;
				if (!MonsterSpawnInArea(ptGame, hRoom, ptArea, ptPoint->nX + nX, ptPoint->nY + nY, nClass, 1, -1, 1))
					break;
			}
			else if (!MonsterSpawn(ptGame, hRoom, ptPoint->nX + nX, ptPoint->nY + nY, nClass, 1, -1, 1))
				break;
		}
		if (i >= nCount)
			break;
	}
	if (nTry >= 20)
		return FALSE;
	*pnX = nX;
	*pnY = nY;
	return TRUE;
}

void __fastcall MonsterSpawnCritter(GAME *ptGame, GAMEROOM *hRoom)
{
	LEVELSTXT *ptLevel;
	MONREGION *ptRegion;
	UNIT *hMonster;
	int nClass;
	int nLevelId;
	int nCount;
	int nFirst;

	if (SeedNext(hRoom ? &ROOM5(hRoom)->tSeed : NULL) & 32767)
		return;
	if (hRoom->nNumClients)
		return;
	nLevelId = (int)DungeonRoomGetLevelId(hRoom);
	ptLevel = (LEVELSTXT *)LvlTblsGetLevelData(nLevelId);
	if (!ptLevel->bMonWndr || !ptLevel->nMonDen)
		return;
	if ((int)SeedRand(hRoom ? &ROOM5(hRoom)->tSeed : NULL, 100) >= 3)
		return;
	ptRegion = (MONREGION *)MonsterRegionArrayGetDword((DWORD *)&ptGame->pMonRegions, nLevelId);
	if (ptRegion->nCritters >= 3)
		return;
	{
	BYTE bAct = ptLevel->bAct;
	if (bAct >= NUM_ACTS)
		return;
	nFirst = sgatCritterRun[bAct].bFirst; nCount = sgatCritterRun[bAct].bCount; }
	if (!nCount) return;
	nClass = sgnCritterClass[SeedRand(hRoom ? &ROOM5(hRoom)->tSeed : NULL, nCount) + nFirst];
	{ int nX; int nY;
	if (!MonsterFindSpawnPoint(ptGame, hRoom, NULL, nClass, &nX, &nY, FALSE))
		return;
	hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, -1, 0); }
	if (!hMonster)
		return;
	TargetsAddToFurtherList(ptGame, hMonster, 0, 8);
	ptRegion->nCritters++;
}

void __fastcall MonsterRegionsInit(GAME *ptGame)
{
	D2SEED tSeed;
	DWORD dwSeed;

	SeedInit(&tSeed);
	dwSeed = SeedInvent(0);
	SeedSet(&tSeed, dwSeed);
	ptGame->dwMonRegionSeed = dwSeed;
	MonsterRegionCreatePopulation(ptGame->pMemPool, (MONPOPRECORD **)&ptGame->pMonRegions, (void *)&tSeed, dwSeed, ptGame->bDifficultyLevel);
}

void __fastcall MonsterRegionAdd(DWORD *padwRegions, GAMEROOM *hRoom, UNIT *hUnit, BOOL bFlag)
{
	MONREGION *ptRegion;
	void *pRecord;

	pRecord = ((MONSTERDATA *)hUnit->uTypeData)->pRegionRef;
	ptRegion = (MONREGION *)MonsterRegionArrayGetDword(padwRegions, DungeonRoomGetLevelId(hRoom));
	if (bFlag)
	{
		AiRecordSetFlags((AIRECORDHEAD *)pRecord, AIFLAG_02, TRUE);   /* FIT: names AiRecordSetFlags, the right function is MonsterRegionRefSetFlags */
		return;
	}
	ptRegion->nMonsters++;
}

void __fastcall MonsterRegionModeChange(DWORD *padwRegions, UNIT *hUnit, int nModeOld, int nModeNew)
{
	MONREGION *ptRegion;
	void *pRecord;

	if (hUnit->eType != 1)
		return;
	if (SUnitIsDead(hUnit))
		return;
	pRecord = ((MONSTERDATA *)hUnit->uTypeData)->pRegionRef;
	if (AiRecordTestFlags((AIRECORDHEAD *)pRecord, AIFLAG_02))   /* FIT: names AiRecordTestFlags, the right function is MonsterRegionRefTestFlags */
		return;
	ptRegion = (MONREGION *)MonsterRegionArrayGetDword(padwRegions, MonsterRegionRefGetLevel(pRecord));
	if (!ptRegion)
		return;
	if (ptRegion->bField138)
		return;
	if (nModeOld == nModeNew)
		return;
	if (nModeOld == 2 && (nModeNew == 1 || nModeNew == 0))
		ptRegion->nMonsters--;
	if (nModeNew == 2 && nModeOld != 4)
		ptRegion->nMonsters++;
}

void __fastcall MonsterRegionAddAligned(DWORD *padwRegions, UNIT *hUnit)
{
	MONREGION *ptRegion;
	void *pRecord;

	pRecord = ((MONSTERDATA *)hUnit->uTypeData)->pRegionRef;
	if (AiRecordTestFlags((AIRECORDHEAD *)pRecord, AIFLAG_02))   /* FIT: names AiRecordTestFlags, the right function is MonsterRegionRefTestFlags */
		return;
	ptRegion = (MONREGION *)MonsterRegionArrayGetDword(padwRegions, MonsterRegionRefGetLevel(pRecord));
	if (StatsUnitGetAlignment(hUnit) == 2)
		ptRegion->field_130++;
}

void __fastcall MonsterRegionRemoveAligned(DWORD *padwRegions, UNIT *hUnit)
{
	MONREGION *ptRegion;
	void *pRecord;

	pRecord = ((MONSTERDATA *)hUnit->uTypeData)->pRegionRef;
	if (AiRecordTestFlags((AIRECORDHEAD *)pRecord, AIFLAG_02))   /* FIT: names AiRecordTestFlags, the right function is MonsterRegionRefTestFlags */
		return;
	ptRegion = (MONREGION *)MonsterRegionArrayGetDword(padwRegions, MonsterRegionRefGetLevel(pRecord));
	if (StatsUnitGetAlignment(hUnit) == 2)
		ptRegion->field_130--;
}

void __fastcall MonsterRegionRemove(DWORD *padwRegions, int nLevel, int nLevelOld, int nMode, BOOL fDead, BOOL fNoCount, UNIT *hUnit)
{
	MONREGION *ptRegion;
	MONREGION *ptRegionOld;
	MONSTERDATA *ptData;

	ptRegion = (MONREGION *)MonsterRegionArrayGetDword(padwRegions, nLevel);
	ptRegionOld = (MONREGION *)MonsterRegionArrayGetDword(padwRegions, nLevelOld);
	if (hUnit)
	{
		ptData = (MONSTERDATA *)hUnit->uTypeData;
		if (ptRegionOld != ptRegion)
			MonsterRegionRefSetLevel((MONSTERREGIONREF *)ptData->pRegionRef, (DWORD)nLevel);
		if (fNoCount)
			return;
		if (StatsUnitGetAlignment(hUnit) != 2)
			return;
		ptRegionOld->nMonsters--;
		if (MonsterUniqueIsUnique(ptData->ptUnique))
			ptRegionOld->nUniques--;
		return;
	}
	if (!fNoCount && !fDead && nMode == 2)
		ptRegion->nMonsters--;
}
