#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterSpawn.cpp"

#include "../D2game.h"
#include "D2Macros.h"
#include "D2CMP.imports.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "Monster.h"
#include "MonsterAI.h"
#include "../GAME/Task.h"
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

struct DRLGTILE
{
 	BYTE		unobserved_00[8];
 	int			nX;
 	int			nY;
 	BYTE		unobserved_10[24 - 16];
 	void		*pTile;
 	BYTE		unobserved_1c[48 - 28];
};
typedef struct DRLGTILE DRLGTILE;

struct UNIQUEOFFSET
{
	int			nX;
	int			nY;
};
struct ITEMSTXT7
{
 	BYTE		unobserved_00[72];
 	DWORD		dwUltraCode;
 	BYTE		unobserved_4c[136 - 76];
 	DWORD		dwUberCode;
};
static const INITITEM sgatAct5BossItems[4][3] =
{
	{ { 543454050, 4, 1 }, { 544760180, 4, 1 }, { 544567158, 4, 1 } },
	{ { 544698228, 5, 1 }, { 544760180, 5, 1 }, { 544106866, 6, 1 } },
	{ { 543452262, 3, 1 }, { 543975272, 10, 1 }, { 543452262, 3, 1 } },
	{ { 544498280, 9, 1 }, { 544498280, 9, 1 }, { 544109155, 1, 1 } },
};

static const struct UNIQUEOFFSET sgatUniqueGroupOffsets[2][6] =
{
	{ { -1, -4 }, { 1, 4 }, { 1, -3 }, { -1, 3 }, { 0, 2 }, { 0, -2 } },
	{ { -3, -1 }, { 3, 1 }, { 2, -1 }, { -2, 1 }, { 1, 0 }, { -1, 0 } },
};

static const POINT sgatSpawnOffsets[4] =
{
	{ 0, -3 }, { 3, 0 }, { 0, 3 }, { -3, 0 },
};

static int sganUniqueFormation154[5][3] =
{
	{ 4, 0, 1 }, { 1, 1, 1 }, { 1, -1, 3 }, { -1, -1, 3 }, { -1, 1, 3 },
};

static __inline int MonRandI(D2SEED *ptSeed, int n)
{
	if (n)
		return (int)SeedRand(ptSeed, n);
	return 0;
}

BOOL __fastcall MonsterHasRoom(int nClass, GAMEROOM *hRoom, int nX, int nY, BOOL bArg)
{
	GAMEROOM *hRoomAt;
	int nRunCount;
	int nRunIndex;
	int nPX, nPY;

	MonsterTblsGetRun(nClass, &nRunCount, &nRunIndex);
	nClass -= nRunIndex;
	if (nClass == 206)
	{
		nPY = nY + 3;
		hRoomAt = (GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nPY);
		if (!hRoomAt)
			return FALSE;
		if (CollisnTestSize(hRoomAt, nX, nPY, 2, 15361))
			return FALSE;
	}
	else if (nClass == 228)
	{
		nPY = nY + 2;
		hRoomAt = (GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nPY);
		if (!hRoomAt)
			return FALSE;
		if (CollisnTestSize(hRoomAt, nX, nPY, 2, 15361))
			return FALSE;
	}
	else if (nClass == 334)
	{
		nPX = nX - 2;
		nPY = nY - 2;
		hRoomAt = (GAMEROOM *)DungeonFindRoomGame(hRoom, nPX, nPY);
		if (!hRoomAt)
			return FALSE;
		if (CollisnTestSize(hRoomAt, nPX, nPY, 2, 448))
			return FALSE;
	}
	else if (nClass == 298)
	{
		if (!bArg)
		{
			hRoomAt = (GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nY);
			if (!hRoomAt)
				return FALSE;
			if (CollisnTestSize(hRoomAt, nX, nY, 2, 15361))
				return FALSE;
		}
	}
	else if (nClass == 528)
	{
		nPX = nX + 2;
		nPY = nY + 4;
		hRoomAt = (GAMEROOM *)DungeonFindRoomGame(hRoom, nPX, nPY);
		if (!hRoomAt)
			return FALSE;
		if (CollisnTestSize(hRoomAt, nPX, nPY, 2, 15361))
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall MonsterCanUseSkill(GAME *ptGame, UNIT *hUnit, int nKind, UNIT *hTarget, int nX, int nY)
{
	GAMEROOM *hRoomAt;
	POINT tPoint;
	DWORD dwPath;
	int nUnitX;
	int nUnitY;
	int nTargetX;
	int nTargetY;

	MonsterUnitGetTypeLocalIndex(hUnit);
	if (nKind == 167)
		return FALSE;
	if (nKind == 181)
	{
		if (!hTarget)
			return FALSE;
		if (!(hTarget->dwFlags0 & 2))
			return FALSE;
		dwPath = PathGetCollisionPatternByUnit(hTarget);
		return !CollisnTestPatternAny((GAMEROOM *)UnitGetPathRoom(hTarget), UnitGetX(hTarget), UnitGetY(hTarget), dwPath, 15361);
	}
	if (nKind == 164)
		return hTarget != NULL;
	if (nKind == 132)
	{
		int nFromX, nFromY, nDX;

		if (!hTarget)
			return FALSE;
		if (MonsterUnitTestFieldC(hUnit))
			return FALSE;
		nFromX = (int)UnitGetX(hUnit);
		nFromY = (int)UnitGetY(hUnit);
		nTargetX = (int)UnitGetX(hTarget);
		nDX = nTargetX - nFromX;
		nTargetX += nDX;
		nTargetY = 2 * (int)UnitGetY(hTarget) - nFromY;
		tPoint.x = nTargetX;
		tPoint.y = nTargetY;
		hRoomAt = (GAMEROOM *)CollisnFindSpawnPointNear((GAMEROOM *)UnitGetPathRoom(hUnit), (COLPOINT *)&tPoint, UnitGetSizeX(hUnit), 15361, 0);
		if (!hRoomAt)
			return FALSE;
		if (DungeonRoomIsTown((DUNGEONROOM *)hRoomAt))
			return FALSE;
		if (CollisnTestPatternAny(hRoomAt, nTargetX, nTargetY, PathGetCollisionPatternByUnit(hUnit), 15361)) return FALSE;
		return SkillsAddFieldA(nFromX, nFromY, nTargetX, nTargetY, hRoomAt, 3073) != 0;
	}
	if (nKind == 199)
		return MonsterSpawnFormationAt(ptGame, (GAMEROOM *)UnitGetPathRoom(hTarget), 0, 0, hTarget, 340, 1);
	if (nKind == 184)
	{
		if (!hUnit)
			return FALSE;
		hRoomAt = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
		if (!hRoomAt)
			return FALSE;
		if (DungeonRoomIsTown((DUNGEONROOM *)hRoomAt))
			return FALSE;
		if (CollisnTestPatternAny(hRoomAt, nX, nY, PathGetCollisionPatternByUnit(hUnit), 15361))
			return FALSE;
		nUnitX = (int)UnitGetX(hUnit);
		nUnitY = (int)UnitGetY(hUnit);
		return SkillsAddFieldA(nUnitX, nUnitY, nX, nY, hRoomAt, 3073) != 0;
	}
	if (nKind == 107)
	{
		if (!hUnit)
			return FALSE;
		hRoomAt = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
		if (!hRoomAt)
			return FALSE;
		if (DungeonRoomIsTown((DUNGEONROOM *)hRoomAt))
			return FALSE;
		nUnitX = (int)UnitGetX(hUnit);
		nUnitY = (int)UnitGetY(hUnit);
		return SkillsAddFieldA(nUnitX, nUnitY, nX, nY, hRoomAt, 3073) != 0;
	}
	if (nKind == 203)
	{
		if (!hUnit)
			return FALSE;
		hRoomAt = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
		if (!hRoomAt)
			return FALSE;
		if (DungeonRoomIsTown((DUNGEONROOM *)hRoomAt))
			return FALSE;
		nUnitX = (int)UnitGetX(hUnit);
		nUnitY = (int)UnitGetY(hUnit);
		return SkillsAddFieldA(nUnitX, nUnitY, nX, nY, hRoomAt, 2053) != 0;
	}
	return TRUE;
}

int __fastcall MonsterGetSpawnMode(UNIT *hUnit, int nSkill, DWORD dwUnused)
{
	void *pSkill;
	DWORD dwClass;

	dwClass = MonsterUnitGetTypeLocalIndex(hUnit);
	if (nSkill == 181)
	{
		if (dwClass == 19)
			return 8;
		if (dwClass == 0 || dwClass == 274 || dwClass == 379 || dwClass == 383 || dwClass == 387)
		{
			pSkill = (void *)SkillsFindByKey(hUnit, 158, -1);
			UnitSetSkillThirdCached(hUnit, pSkill);
			return 14;
		}
		if (dwClass == 96)
			return 8;
		if (dwClass != 141 && dwClass != 396)
			return 1;
		pSkill = (void *)SkillsFindByKey(hUnit, 158, -1);
		UnitSetSkillThirdCached(hUnit, pSkill);
		return 14;
	}
	return 1;
}

static __inline UNIT *MonsterPlaceNear(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	tCtx.nRadius = nRadius;
	tCtx.ptGame = ptGame;
	tCtx.ptArea = NULL;
	tCtx.wFlags = wFlags;
	tCtx.nX = (int)UnitGetX(hUnit);
	tCtx.nY = (int)UnitGetY(hUnit);
	return MonsterSpawnAround(&tCtx);
}

UNIT * __fastcall MonsterSpawnNear(GAME *ptGame, UNIT *hUnit, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	return MonsterPlaceNear(ptGame, hUnit, nClass, dwMode, nRadius, wFlags);
}

static __inline void MonsterSpawnAroundGroup(GAME *ptGame, UNIT *hMonster, int nMinionClass)
{
	MONSTATSTXT *ptRunStats;
	int nCount;

	ptRunStats = (MONSTATSTXT *)MonsterTblsGetStats(nMinionClass);
	nCount = MonRandI(&hMonster->tSeed, ptRunStats->bMaxGrp - ptRunStats->bMinGrp) + ptRunStats->bMinGrp;
	MonsterSpawnMinions(ptGame, hMonster, nMinionClass, 1, 4, nCount, 64);
}

static __inline void MonsterSpawnAroundMinions(MONSPAWNCTX *ptCtx, UNIT *hMonster)
{
	GAME *ptGame;
	MONSTATSTXT *ptRunStats;
	int nClass;
	int nCount;
	WORD wFlags;
	int nRunCount;
	int nFirst;

	nClass = ptCtx->nClass;
	MonsterTblsGetRun(nClass, &nRunCount, &nFirst);
	ptGame = ptCtx->ptGame;
	wFlags = ptCtx->wFlags;
	switch (ptCtx->nClass - nFirst)
	{
	case 58:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 0);
		nCount = (int)SeedRand(&hMonster->tSeed, 5) + 2;
		MonsterSpawnMinions(ptGame, hMonster, nFirst + 19, 1, 4, nCount, 64);
		return;
	case 261:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 0);
		nCount = (int)SeedRand(&hMonster->tSeed, 3) + 4;
		MonsterUniqueSpawnGroup(ptGame, hMonster, nFirst + 258, 1, nCount, !(wFlags & 4), 64);
		return;
	case 19:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 1);
		ptRunStats = (MONSTATSTXT *)MonsterTblsGetStats(nClass);
		nCount = MonRandI(&hMonster->tSeed, ptRunStats->bMaxGrp - ptRunStats->bMinGrp) + ptRunStats->bMinGrp;
		MonsterSpawnMinions(ptGame, hMonster, nFirst + 19, 1, 4, nCount, 64);
		return;
	case 141:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 1);
		ptRunStats = (MONSTATSTXT *)MonsterTblsGetStats(nClass);
		nCount = MonRandI(&hMonster->tSeed, ptRunStats->bMaxGrp - ptRunStats->bMinGrp) + ptRunStats->bMinGrp;
		MonsterSpawnMinions(ptGame, hMonster, nFirst + 141, 1, 4, nCount, 64);
		return;
	case 101:
	{
		int anClass[4];

		anClass[0] = 1;
		anClass[1] = 2;
		anClass[2] = 3;
		anClass[3] = 4;
		nCount = (int)SeedRand(&hMonster->tSeed, 7) + 2;
		for (; nCount; nCount--)
			MonsterSpawnNear(ptGame, hMonster, anClass[nFirst], 1, 4, 64);
		return;
	}
	case 238:
		nCount = (int)SeedRand(&hMonster->tSeed, 3) + 2;
		for (; nCount; nCount--)
			MonsterSpawnNear(ptGame, hMonster, nFirst + 235, 1, 4, 64);
		return;
	case 91:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 1);
		MonsterSpawnAroundGroup(ptGame, hMonster, nClass);
		return;
	case 267:
		nCount = (int)SeedRand(&hMonster->tSeed, 5) + 5;
		for (; nCount; nCount--)
			MonsterSpawnNear(ptGame, hMonster, 6, 1, 4, 64);
		return;
	case 396:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 1);
		ptRunStats = (MONSTATSTXT *)MonsterTblsGetStats(nClass);
		nCount = MonRandI(&hMonster->tSeed, ptRunStats->bMaxGrp - ptRunStats->bMinGrp) + ptRunStats->bMinGrp;
		MonsterSpawnMinions(ptGame, hMonster, nFirst + 396, 1, 4, nCount, 64);
		return;
	case 278:
	case 407:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 1);
		nCount = ((int)(SeedNext(&hMonster->tSeed) & 3) + 2) >> 1;
		MonsterSpawnMinions(ptGame, hMonster, nFirst + 141, 1, 4, nCount, 64);
		MonsterSpawnMinions(ptGame, hMonster, nFirst + 396, 1, 4, nCount, 64);
		return;
	case 313:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 0);
		nCount = (int)SeedRand(&hMonster->tSeed, 7);
		MonsterSpawnMinions(ptGame, hMonster, nFirst + 63, 1, 4, nCount + 3, 64);
		AiForEachMinion(hMonster, (DWORD)hMonster, 0, (PFNAIMINIONFN)MonsterUniqueMinionAddLife);
		return;
	case 312:
		nCount = (int)SeedRand(&hMonster->tSeed, 3) + 2;
		for (; nCount; nCount--)
			MonsterSpawnNear(ptGame, hMonster, 310, 1, 4, 64);
		return;
	case 479:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 0);
		MonsterSpawnAroundGroup(ptGame, hMonster, nFirst + 453);
		return;
	case 441:
		AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 0);
		MonsterSpawnAroundGroup(ptGame, hMonster, (int)MonsterResolvePopulationIndex(UnitGetPathRoom(hMonster), 492));
		return;
	default:
		return;
	}
}

UNIT * __fastcall MonsterSpawnAround(MONSPAWNCTX *ptCtx)
{
	RECT tRect;
	GAMERECT atTileRects[2];
	MONSTATSTXT *ptStats;
	DRLGTILE *ptTiles;
	DRLGTILE *ptTile;
	int i;
	POINT tPoint;
	GAMEROOM *hRoom;
	D2SEED *ptSeed;
	UNIT *hMonster;
	UNIT *hMinion;
	GAME *ptGame;
	void *ptArea;
	DWORD dwPattern;
	DWORD dwTile;
	DWORD dwStart;
	DWORD dwNeverCount;
	BOOL bArea;
	BOOL bInside;
	int nLogic;
	int nRadius;
	int nRing;
	int nRings;
	int nSide;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nOffX;
	int nOffY;
	int nMinX;
	int nMinY;
	int nMaxX;
	int nMaxY;
	int nFoundX;
	int nFoundY;
	int nCreateFlags;
	int nDiff;
	int nClass;
	WORD wFlags;

	hRoom = ptCtx->hRoom;
	wFlags = ptCtx->wFlags;
	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(ptCtx->nClass);
	switch (ptStats->bSpawnCol)
	{
	case 0:
		dwPattern = 15361;
		break;
	case 1:
		dwPattern = 448;
		break;
	case 2:
		dwPattern = 16145;
		break;
	case 3:
		dwPattern = 0;
		break;
	default:
		dwPattern = 15361;
		break;
	}
	if (!ptCtx->ptArea)
	{
		GAMERECT atRoomRects[2];

		DungeonRoomCopyRects(hRoom, atRoomRects);
		tRect.bottom = atRoomRects[0].nY + atRoomRects[0].nHeight;
		tRect.left = atRoomRects[0].nX;
		tRect.right = atRoomRects[0].nX + atRoomRects[0].nWidth;
		tRect.top = atRoomRects[0].nY;
		nLogic = 0;
		bArea = FALSE;
	}
	else
	{
		CopyRect(&tRect, &ptCtx->ptArea->tRect);
		EnvTileToSubtile((int *)&tRect.left, (int *)&tRect.top);
		EnvTileToSubtile((int *)&tRect.right, (int *)&tRect.bottom);
		bArea = TRUE;
		nLogic = ptCtx->ptArea->nLogic;
	}
	if (hRoom)
		ptSeed = &ROOM5(hRoom)->tSeed;
	else
		ptSeed = NULL;
	if (!ptSeed)
		return NULL;
	nRadius = ptCtx->nRadius;
	if (nRadius < 0)
		nRing = 0;
	else
		nRing = 3;
	if (!nRing)
		nRings = 0;
	else
		nRings = nRadius * 3;
	nFoundY = 0;
	nFoundX = 0;
	if (ptStats->bSpawnCol == 1 && !(ptCtx->nClass >= 258 && ptCtx->nClass <= 263) && ptCtx->nClass != 153)
	{
		DWORD dwTiles;

		ptTiles = (DRLGTILE *)DungeonRoomGetSecondTileArray(hRoom, &dwTiles);
		if (ptTiles && dwTiles)
		{
			DWORD dwFirst;

			dwFirst = SeedRand(hRoom ? &ROOM5(hRoom)->tSeed : NULL, dwTiles);
			if (!dwFirst)
				dwFirst = 1;
			DungeonRoomCopyRects(hRoom, atTileRects);
			dwTile = dwFirst;
			dwStart = dwFirst - 1;
			while (dwTile != dwStart)
			{
				ptTile = &ptTiles[dwTile];
				if (ptTile->pTile && D2CMPTileGetFlags(ptTile->pTile) & 2)
				{
					nX = (ptTile->nX + atTileRects[1].nX) * 5 + 3;
					nY = (ptTile->nY + atTileRects[1].nY) * 5 + 3;
					if (!CollisnTestPoint(hRoom, nX, nY, 256))
					{
						for (i = 0; i < 4; i++)
						{
							if (!CollisnTestSize(hRoom, nX + sgatSpawnOffsets[i].x, nY + sgatSpawnOffsets[i].y, 2, 7177))
							{
								nFoundX = nX;
								nFoundY = nY;
								goto lFound;
							}
						}
					}
				}
				dwTile = (dwTile + 1) % dwTiles;
			}
		}
lFound:
		hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, nFoundX, nFoundY);
	}
	else
	{
		while (nRing <= nRings)
		{
			nX = ptCtx->nX;
			nY = ptCtx->nY;
			nSide = nRing * 2;
			if (SeedNext(ptSeed) & 1)
			{
				nOffX = nRing;
				nOffY = MonRandI(ptSeed, nSide >> 1);
				nDX = 0;
				nDY = 1;
			}
			else
			{
				nOffX = MonRandI(ptSeed, nSide >> 1);
				nOffY = nRing;
				nDX = 1;
				nDY = 0;
			}
			if (SeedNext(ptSeed) & 1)
				nOffX = -nOffX;
			if (SeedNext(ptSeed) & 1)
				nOffY = -nOffY;
			nX += nOffX;
			nY += nOffY;
			nMinX = ptCtx->nX - nRing;
			nMaxX = nMinX + nSide;
			nMaxY = ptCtx->nY - nRing + nSide;
			nMinY = ptCtx->nY - nRing;
			i = nSide * 4;
			if (!i)
				i = 1;
			for (; i > 0; i--)
			{
				if (nX == nMinX && nY == nMinY)
				{
					nDX = 1;
					nDY = 0;
				}
				if (nX == nMaxX)
				{
					if (nY == nMinY)
					{
						nDX = 0;
						nDY = 1;
					}
					if (nY == nMaxY)
					{
						nDX = -1;
						nDY = 0;
					}
				}
				if (nX == nMinX)
				{
					if (nY == nMaxY)
					{
						nDX = 0;
						nDY = -1;
					}
					if (nY == nMinY && nX == nMaxX && nY == nMaxY)
					{
						nDX = 0;
						nDY = 0;
					}
				}
				nX += nDX;
				nY += nDY;
				tPoint.x = nX;
				tPoint.y = nY;
				bInside = PtInRect(&tRect, tPoint);
				if (bInside && bArea && DungeonGetLogicValue(hRoom, nX, nY) != nLogic)
					bInside = FALSE;
				if (!bInside)
					continue;
				if (!MonsterHasRoom(ptCtx->nClass, hRoom, nX, nY, TRUE))
					continue;
				if (CollisnTestSize(hRoom, nX, nY, ptStats->dwSizeX, dwPattern) && !((BYTE)ptCtx->wFlags & 128))
					continue;
				nFoundX = nX;
				nFoundY = nY;
				nRing = nRings;
				break;
			}
			nRing += 3;
		}
	}
	if (!nFoundX || !nFoundY)
		return NULL;
	if ((BYTE)wFlags & 1)
		return (UNIT *)1;
	nCreateFlags = 1;
	if ((BYTE)wFlags & 32)
		nCreateFlags = 3;
	hMonster = SUnitCreate(1, ptCtx->nClass, nFoundX, nFoundY, ptCtx->ptGame, hRoom, nCreateFlags, ptCtx->dwMode, ptCtx->dwUnitId);
	if (hMonster)
	{
		dwNeverCount = wFlags & 8;
		if (ptStats->bNeverCount)
			dwNeverCount = 1;
		MonsterRegionAdd((DWORD *)&ptCtx->ptGame->pMonRegions, hRoom, hMonster, dwNeverCount);
		ptArea = ptCtx->ptArea;
		if (!ptArea)
			ptArea = (void *)DungeonRoomGetLogicNode(hRoom, nFoundX, nFoundY);
		((MONSTERDATA *)hMonster->uTypeData)->ptArea = ptArea;
		switch (ptStats->bAlign)
		{
		case 1:
			SUnitSetAlignment(hMonster, 0, TRUE);
			hMonster->dwFlags0 |= 131072;
			break;
		case 2:
			SUnitSetAlignment(hMonster, 1, TRUE);
			break;
		default:
			SUnitSetAlignment(hMonster, 2, TRUE);
			break;
		}
		if (!((BYTE)wFlags & 2))
		{
			int nRunCount;
			int nRunIndex;

			nClass = ptCtx->nClass;
			MonsterTblsGetRun(nClass, &nRunCount, &nRunIndex);
			ptGame = ptCtx->ptGame;
			switch (nClass - nRunIndex)
			{
			case 96:
				MonsterUniqueAddMod(ptGame, hMonster, 10, 0);
				break;
			case 91:
				MonsterUniqueAddMod(ptGame, hMonster, 20, 0);
				break;
			case 24:
				MonsterUniqueAddMod(ptGame, hMonster, 13, 0);
				break;
			case 211:
				MonsterUniqueAddMod(ptGame, hMonster, 11, 0);
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				break;
			case 340:
			case 341:
			case 342:
			case 343:
				MonsterUniqueAddMod(ptGame, hMonster, 15, 0);
				break;
			case 326:
			case 327:
			case 328:
			case 329:
			case 330:
			case 354:
				MonsterUniqueAddMod(ptGame, hMonster, 14, 0);
				break;
			case 461:
				MonsterUniqueAddMod(ptGame, hMonster, 33, 0);
				break;
			case 436:
				MonsterUniqueAddMod(ptGame, hMonster, 34, 0);
				break;
			case 501:
				MonsterUniqueAddMod(ptGame, hMonster, 35, 0);
				break;
			case 540:
			case 541:
			case 542:
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				break;
			}
		}
		{
			int nRunCount;
			int nRunIndex;

			MonsterTblsGetRun(ptCtx->nClass, &nRunCount, &nRunIndex);
			ptGame = ptCtx->ptGame;
			hRoom = ptCtx->hRoom;
			switch (ptCtx->nClass - nRunIndex)
			{
			case 211:
				QuestsAttachUnit(ptGame, hMonster, 13);
				QuestsAttachUnit(ptGame, hMonster, 9);
				break;
			case 175:
				QuestsObjectSpawned(ptGame, hRoom, (int)UnitGetX(hMonster), (int)UnitGetY(hMonster), 175);
				break;
			case 250:
				QuestsAttachUnit(ptGame, hMonster, 12);
				hMonster->dwFlags0 |= 2048;
				AiRecordSetFlags((AIRECORDHEAD *)((MONSTERDATA *)hMonster->uTypeData)->pRegionRef, AIFLAG_01, TRUE);   /* FIT: names AiRecordSetFlags, the right function is MonsterRegionRefSetFlags */
				break;
			case 243:
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				QuestsAttachUnit(ptGame, hMonster, 23);
				break;
			case 242:
				QuestsAttachUnit(ptGame, hMonster, 20);
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				break;
			case 156:
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				QuestsAttachUnit(ptGame, hMonster, 6);
				break;
			case 256:
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				QuestsAttachUnit(ptGame, hMonster, 22);
				break;
			case 229:
				QuestsAttachUnit(ptGame, hMonster, 8);
				break;
			case 267:
				MonsterUniqueAddMod(ptGame, hMonster, 12, 1);
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				QuestsAttachUnit(ptGame, hMonster, 2);
				StatsUnitSetActiveStateBit(hMonster, 118, 1);
				break;
			case 284:
				MonsterUniqueAddMod(ptGame, hMonster, 23, 1);
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				break;
			case 292:
				MonsterUniqueAddMod(ptGame, hMonster, 31, 0);
				break;
			case 366:
				QuestsAttachUnit(ptGame, hMonster, 19);
				hMonster->dwFlags0 |= 131072;
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				break;
			case 526:
				QuestsAttachUnit(ptGame, hMonster, 34);
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				break;
			case 544:
				QuestsAttachUnit(ptGame, hMonster, 36);
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				break;
			case 540:
			{
				INITITEM tItem;
				GAME *ptItemGame;
				int nLevel, nItemIndex, nIndex;

				nIndex = hMonster->dwClassId - 540;
				ptItemGame = SUnitGetGame(hMonster);
				nLevel = StatsUnitGetValue(hMonster, 12);
				for (i = 0; i < 4; i++)
				{
					ITEMSTXT7 *ptItemTxt;

					tItem = sgatAct5BossItems[i][nIndex];
					ptItemTxt = (ITEMSTXT7 *)ItemTblsFindItemByCode(sgatAct5BossItems[i][nIndex].dwCode, &nItemIndex);
					switch (ptItemGame->bDifficultyLevel)
					{
					case 1:
						tItem.dwCode = ptItemTxt->dwUberCode;
						break;
					case 2:
						tItem.dwCode = ptItemTxt->dwUltraCode;
						break;
					}
					MonsterAddInitItem(ptItemGame, hMonster, &tItem, nLevel, 4);
				}
				MonsterUniqueAddMod(ptGame, hMonster, 41, 1);
				break;
			}
			case 340:
			case 341:
			case 342:
			case 343:
				hMonster->dwFlags0 |= 131072;
				break;
			case 409:
				QuestsAttachUnit(ptGame, hMonster, 24);
				break;
			case 407:
				QuestsAttachUnit(ptGame, hMonster, 17);
				break;
			case 434:
				QuestsAttachUnit(ptGame, hMonster, 32);
				break;
			case 402:
				MonsterUniqueAddMod(ptGame, hMonster, 22, 1);
				break;
			}
		}
		if (!((BYTE)wFlags & 64))
			MonsterSpawnAroundMinions(ptCtx, hMonster);
	}
	return hMonster;
}

void __fastcall MonsterUniqueMinionAddLife(UNIT *hMinion, UNIT *hLeader, DWORD dwUnused)
{
	int nLife;

	nLife = StatsUnitGetValue(hMinion, 6);
	nLife += (DWORD)StatsUnitGetValue(hLeader, 12);
	StatsUnitSetValue(hMinion, 7, nLife);
	StatsUnitSetValue(hMinion, 6, nLife);
}

UNIT *__fastcall MonsterSpawn(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = hRoom;
	tCtx.nRadius = nRadius;
	tCtx.ptGame = ptGame;
	tCtx.ptArea = NULL;
	tCtx.wFlags = wFlags;
	tCtx.nX = nX;
	tCtx.nY = nY;
	return MonsterSpawnAround(&tCtx);
}

UNIT *__fastcall MonsterSpawnMinion(GAME *ptGame, struct DRLGLOGICNODE *ptArea, UNIT *hLeader, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = (GAMEROOM *)UnitGetPathRoom(hLeader);
	tCtx.ptGame = ptGame;
	tCtx.ptArea = ptArea;
	tCtx.nRadius = nRadius;
	tCtx.wFlags = wFlags;
	tCtx.nX = (int)UnitGetX(hLeader);
	tCtx.nY = (int)UnitGetY(hLeader);
	return MonsterSpawnAround(&tCtx);
}

UNIT *__fastcall MonsterSpawnInArea(GAME *ptGame, GAMEROOM *hRoom, struct DRLGLOGICNODE *ptArea, int nX, int nY, int nClass, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.nClass = nClass;
	tCtx.dwUnitId = 0;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = hRoom;
	tCtx.nRadius = nRadius;
	tCtx.ptArea = ptArea;
	tCtx.nX = nX;
	tCtx.ptGame = ptGame;
	tCtx.nY = nY;
	tCtx.wFlags = wFlags;
	return MonsterSpawnAround(&tCtx);
}

static __inline UNIT *MonsterPlaceAt(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, DWORD dwMode, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = hRoom;
	tCtx.nRadius = -1;
	tCtx.ptGame = ptGame;
	tCtx.ptArea = NULL;
	tCtx.wFlags = wFlags;
	tCtx.nX = nX;
	tCtx.nY = nY;
	return MonsterSpawnAround(&tCtx);
}

UNIT *__fastcall MonsterSpawnAt(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, DWORD dwMode, WORD wFlags)
{
	return MonsterPlaceAt(ptGame, hRoom, nX, nY, nClass, dwMode, wFlags);
}

UNIT *__fastcall MonsterSpawnWithArg(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, int nClass, DWORD dwMode, DWORD dwUnitId, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;

	tCtx.dwUnitId = dwUnitId;
	tCtx.ptArea = NULL;
	tCtx.nClass = nClass;
	tCtx.dwMode = dwMode;
	tCtx.hRoom = hRoom;
	tCtx.nRadius = nRadius;
	tCtx.wFlags = wFlags;
	tCtx.ptGame = ptGame;
	tCtx.nX = nX;
	tCtx.nY = nY;
	return MonsterSpawnAround(&tCtx);
}

UNIT *__fastcall MonsterSpawnFromPopulation(GAME *ptGame, UNIT *hUnit, int nIndex, DWORD dwMode, int nRadius, WORD wFlags)
{
	MONSPAWNCTX tCtx;
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!DungeonRoomGetLevelIdChecked(hRoom))
		return NULL;
	tCtx.dwUnitId = 0;
	tCtx.nClass = (int)MonsterResolvePopulationIndex(hRoom, nIndex);
	tCtx.dwMode = dwMode;
	tCtx.hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	tCtx.ptGame = ptGame;
	tCtx.ptArea = NULL;
	tCtx.nRadius = nRadius;
	tCtx.wFlags = wFlags;
	tCtx.nX = (int)UnitGetX(hUnit);
	tCtx.nY = (int)UnitGetY(hUnit);
	return MonsterSpawnAround(&tCtx);
}

BOOL __fastcall MonsterSpawnMinions(GAME *ptGame, UNIT *hLeader, int nClass, DWORD dwMode, int nRadius, int nCount, WORD wFlags)
{
	UNIT *hMinion;
	DWORD dwLeaderId;
	BOOL bSpawned;
	int i;

	bSpawned = FALSE;
	if (!hLeader)
		return FALSE;
	UnitGetPathRoom(hLeader);
	dwLeaderId = hLeader->dwId;
	for (i = nCount; i > 0; i--)
	{
		hMinion = MonsterPlaceNear(ptGame, hLeader, nClass, dwMode, nRadius, wFlags);
		if (!hMinion)
			continue;
		bSpawned = TRUE;
		AiSetOwner(ptGame, hMinion, dwLeaderId, 1, 0, 0);
		AiAddMinion(ptGame, hLeader, hMinion);
	}
	return bSpawned;
}

BOOL __fastcall MonsterSpawnFormation(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY, UNIT *hOwner, int nClass, DWORD dwMode, const FORMATIONPOINT *ptFormation, WORD wFlags)
{
	UNIT *hLeader, *hMonster;
	GAMEROOM *hLeaderRoom;
	DWORD dwLeaderId;
	BOOL bSpawned, bTest, bStepClass;
	int nCount, nKind, nPointX, nPointY, i;

	bSpawned = FALSE;
	hLeader = NULL;
	bTest = FALSE;
	bStepClass = FALSE;
	if (ptFormation->field_08 & 1)
		bStepClass = TRUE;
	if (wFlags & 1)
		bTest = TRUE;
	nCount = ptFormation->nX;
	for (i = 0; i < nCount; i++)
	{
		ptFormation++;
		if (bTest)
			nKind = 4;
		else
			nKind = ptFormation->field_08;
		switch (nKind)
		{
		case 1:
			hMonster = MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, 0);
			if (hMonster)
				AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 0);
			hLeader = hMonster;
			if (hMonster)
				bSpawned = TRUE;
			break;
		case 2:
			hMonster = MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, 0);
			if (hMonster)
				AiSetOwner(ptGame, hMonster, hMonster->dwId, 1, 1, 1);
			hLeader = hMonster;
			if (hMonster)
				bSpawned = TRUE;
			break;
		case 5:
			if (!hOwner)
				break;
			hMonster = MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, 0);
			if (!hMonster)
				break;
			AiSetOwner(ptGame, hMonster, hOwner->dwId, hOwner->eType, 0, 0);
			bSpawned = TRUE;
			break;
		case 3:
			if (!hLeader)
				break;
			nPointY = ptFormation->nY + nY;
			nPointX = ptFormation->nX + nX;
			hLeaderRoom = (GAMEROOM *)UnitGetPathRoom(hLeader);
			dwLeaderId = hLeader->dwId;
			hMonster = MonsterPlaceAt(ptGame, hLeaderRoom, nPointX, nPointY, nClass, dwMode, 0);
			if (!hMonster)
				break;
			AiSetOwner(ptGame, hMonster, dwLeaderId, 1, 0, 0);
			AiAddMinion(ptGame, hLeader, hMonster);
			bSpawned = TRUE;
			break;
		case 0:
			if (MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, wFlags))
				bSpawned = TRUE;
			break;
		case 4:
			bSpawned = TRUE;
			if (!MonsterPlaceAt(ptGame, hRoom, ptFormation->nX + nX, ptFormation->nY + nY, nClass, dwMode, wFlags))
				return FALSE;
			break;
		}
		if (bStepClass)
			nClass++;
	}
	return bSpawned;
}

BOOL __fastcall MonsterSpawnFormationAt(GAME *ptGame, GAMEROOM *hRoom, DWORD dwUnused1, DWORD dwUnused2, UNIT *hUnit, int nClass, WORD wFlags)
{
	int nX, nY;
	BOOL bRet;

	bRet = FALSE;
	if (nClass == 340)
	{
		if (!hUnit)
			return bRet;
		nX = (int)UnitGetX(hUnit);
		nY = (int)UnitGetY(hUnit);
		bRet = MonsterSpawnFormation(ptGame, hRoom, nX, nY, NULL, 340, 8, (const FORMATIONPOINT *)sganUniqueFormation154, wFlags);
	}
	return bRet;
}

BOOL __fastcall MonsterUniqueSpawnGroup(GAME *ptGame, UNIT *hLeader, int nClass, DWORD dwMode, int nCount, int nKind, WORD wFlags)
{
	GAMEROOM *hRoom;
	int nSpotX, nSpotY;
	UNIT *hMinion;
	DWORD dwLeaderId;
	BOOL bSpawned;
	int nX, nY, nIndex, i;

	if (!hLeader)
		return FALSE;
	if (nKind < 0 || nKind > 2)
		nKind = 0;
	bSpawned = FALSE;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hLeader);
	dwLeaderId = hLeader->dwId;
	nX = (int)UnitGetX(hLeader);
	nY = (int)UnitGetY(hLeader);
	nIndex = (int)SeedRand(&hLeader->tSeed, 6);
	for (i = nCount; i > 0; i--)
	{
		nSpotX = sgatUniqueGroupOffsets[nKind][nIndex].nX + nX;
		nSpotY = sgatUniqueGroupOffsets[nKind][nIndex].nY + nY;
		nIndex = (nIndex + 5) % 6;
		hMinion = MonsterPlaceAt(ptGame, hRoom, nSpotX, nSpotY, nClass, dwMode, wFlags);
		if (!hMinion)
			continue;
		bSpawned = TRUE;
		AiSetOwner(ptGame, hMinion, dwLeaderId, 1, 0, 0);
		AiAddMinion(ptGame, hLeader, hMinion);
	}
	return bSpawned;
}

struct LEVELMOND2GAME7
{
 	BYTE		unobserved_00[25];
 	BYTE		bMonTot;
 	BYTE		unobserved_1a[2];
 	int			anMon[25];
};

struct MONSTATSSPAWNED7
{
 	BYTE		unobserved_000[364];
 	BYTE		bSpawned;
};

BOOL __fastcall MonsterSpawnAtMissile(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY)
{
	struct LEVELMOND2GAME7 *ptLevelData;
	MONSPAWNCTX tCtx;
	int nClass, nIndex, i;
	struct MONSTATSSPAWNED7 *ptMonStats;

	ptLevelData = (struct LEVELMOND2GAME7 *)LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom));
	nClass = 575;
#line 1233
	D2WARN(ptLevelData->bMonTot);
	if (!ptLevelData->bMonTot)
		return FALSE;
	nIndex = MonRandI(hRoom ? &ROOM5(hRoom)->tSeed : NULL, ptLevelData->bMonTot);
	for (i = 0; i < ptLevelData->bMonTot; i++)
	{
		nIndex++;
		if (nIndex >= ptLevelData->bMonTot)
			nIndex = 0;
		nClass = ptLevelData->anMon[nIndex];
		ptMonStats = (struct MONSTATSSPAWNED7 *)MonsterTblsGetStats(nClass);
		if (ptMonStats->bSpawned)
			break;
	}
#line 1248
	D2WARN(i < ptLevelData->bMonTot);
	if (i >= ptLevelData->bMonTot)
		return FALSE;
	tCtx.hRoom = hRoom;
	tCtx.dwUnitId = 0;
	tCtx.ptGame = ptGame;
	tCtx.ptArea = NULL;
	tCtx.wFlags = 0;
	tCtx.nClass = nClass;
	tCtx.dwMode = 1;
	tCtx.nRadius = 5;
	tCtx.nX = nX;
	tCtx.nY = nY;
	return MonsterSpawnAround(&tCtx) != NULL;
}
