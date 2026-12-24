#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Ai\\AiUtil.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterUnique.h"
#include "../SKILLS/Skills.h"
#include "../UNIT/SUnit.h"
#include "AiGeneral.h"
#include "AiUtil.h"
#include "AiThink.h"
#include "../GUILDS/Guilds.h"

#define UNIT_OBJECT				2
#define UNIT_MISSILE			3
#define MONDATA(hUnit)	((MONSTERDATA *)(hUnit)->uTypeData)
#define EVENT_RUN_AI			2
#define AISCARE_SKILL			77
#define AIFIND_NONE				2147483647
#define AIFIND_KINDS			13
#define AITARGET_PLAYER_LISTS	8
#define AITARGET_LIST_FURTHER	8
#define AITARGET_LIST_LAST		9
#define AITARGET_RANGE			55
#define AITARGET_NEAR			35
#define ALIGN_HOSTILE			0
#define ALIGN_NEUTRAL			1
#define ALIGN_FRIENDLY			2

struct AIFINDMINION
{
 	PFNAIFIND	pfnFind;
 	GAME		*ptGame;
 	UNIT		*hUnit;
 	AIFINDRECORD	*pArg;
};
typedef struct AIFINDMINION AIFINDMINION;

static __inline int AiUtilHalfSpan(int nDx, int nDy)
{
	if (nDx > nDy)
		return (nDy + nDx * 2) / 2;
	return (nDx + nDy * 2) / 2;
}

static __inline int AiUtilSpan(int nDx, int nDy, UNIT *hSizeUnit)
{
	int nSize;

	if (nDx < 0)
		nDx = -nDx;
	if (nDy < 0)
		nDy = -nDy;
	nSize = (int)UnitGetSizeX(hSizeUnit);
	nDx -= nSize;
	nDy -= nSize;
	if (nDx < 0)
		nDx = 0;
	if (nDy < 0)
		nDy = 0;
	return AiUtilHalfSpan(nDx, nDy);
}

static __inline DWORD AiUtilTargetSpan(UNIT *hTarget, int nX, int nY)
{
	int nDx;
	int nDy;

	nDx = (int)UnitGetX(hTarget) - nX;
	nDy = (int)UnitGetY(hTarget) - nY;
	if (nDx < 0)
		nDx = -nDx;
	if (nDy < 0)
		nDy = -nDy;
	if (nDx > nDy)
		return (DWORD)((nDy + nDx * 2) >> 1);
	return (DWORD)((nDx + nDy * 2) >> 1);
}

int __fastcall AiThinkDistance(UNIT *hUnit, UNIT *hTarget)
{
	int nDx;
	int nDy;
	int nSize;

	nDx = (int)UnitGetX(hUnit);
	nDx -= (int)UnitGetX(hTarget);
	nDy = (int)UnitGetY(hUnit);
	nDy -= (int)UnitGetY(hTarget);
	if (nDx < 0)
		nDx = -nDx;
	if (nDy < 0)
		nDy = -nDy;
	nSize = (int)UnitGetSizeX(hUnit);
	nDx -= nSize;
	nDy -= nSize;
	if (nDx < 0)
		nDx = 0;
	if (nDy < 0)
		nDy = 0;
	return AiUtilHalfSpan(nDx, nDy);
}

int __fastcall AiThinkEdgeDistance(UNIT *hUnit, int nX, int nY)
{
	int nDx;
	int nDy;
	int nSize;

	nDx = (int)UnitGetX(hUnit) - nX;
	if (nDx < 0)
		nDx = -nDx;
	nDy = (int)UnitGetY(hUnit) - nY;
	if (nDy < 0)
		nDy = -nDy;
	nSize = (int)((UnitGetSizeX(hUnit) >> 1) + 1);
	nDx -= nSize;
	nDy -= nSize;
	if (nDx < 0)
		nDx = 0;
	if (nDy < 0)
		nDy = 0;
	return AiUtilHalfSpan(nDx, nDy);
}

int __fastcall AiThinkPointDistance(UNIT *hUnit, int nX, int nY)
{
	PATH *ptPath = hUnit->ptPath;
	int nDx;
	int nDy;

	nDx = (int)PathGetGameX(ptPath) - nX;
	if (nDx < 0)
		nDx = -nDx;
	nDy = (int)PathGetGameY(ptPath) - nY;
	if (nDy < 0)
		nDy = -nDy;
	return AiUtilHalfSpan(nDx, nDy);
}

BOOL __fastcall AiThinkSees(UNIT *hUnit, UNIT *hTarget)
{
	int nDist;
	int nStep;
	int nTargetX;
	int nTargetY;
	int nDx;
	int nDy;

	if (!hUnit || !hTarget)
		return FALSE;
	{
	BYTE abStep[25] = { 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 };
	nDist = AiThinkDistance(hUnit, hTarget);
	if (nDist >= 25)
		nStep = 3;
	else
		nStep = abStep[nDist];
	nTargetX = (int)UnitGetX(hTarget);
	nTargetY = (int)UnitGetY(hTarget);
	nDx = (int)UnitGetX(hUnit) - nTargetX;
	nDy = (int)UnitGetY(hUnit) - nTargetY;
	if (nDx < 0)
		nDx = -nStep;
	if (nDx > 0)
		nDx = nStep;
	if (nDy < 0)
		nDy = -nStep;
	if (nDy > 0)
		nDy = nStep;
	if (!UnitTestLineBlockedToPoint(hUnit, nTargetX, nTargetY, 15361))
		return TRUE;
	if (!UnitTestLineBlockedToPoint(hUnit, nTargetX - nDy, nTargetY + nDx, 15361))
		return TRUE;
	return !UnitTestLineBlockedToPoint(hUnit, nTargetX + nDy, nTargetY - nDx, 15361);
	}
}

UNIT * __fastcall AiFindAllyFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nX;
	int nY;
	int nDx;
	int nDy;
	int nDist;

	if (hCandidate->eType != UNIT_MONSTER || hUnit == hCandidate)
		return NULL;
	if (SUnitIsDead(hCandidate) || SUnitIsHostile(ptGame, hUnit, hCandidate))
		return NULL;
	nX = (int)UnitGetX(hUnit);
	nDx = nX - (int)UnitGetX(hCandidate);
	nY = (int)UnitGetY(hUnit);
	nDy = nY - (int)UnitGetY(hCandidate);
	nDist = AiUtilSpan(nDx, nDy, hUnit);
	if (nDist < ptFind->tNearest.nMax)
	{
		ptFind->tNearest.nCount++;
		if (nDist < ptFind->tNearest.nDist)
		{
			ptFind->tNearest.nDist = nDist;
			ptFind->tNearest.hUnit = hCandidate;
		}
	}
	return NULL;
}

UNIT * __fastcall AiFindDyingFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nX;
	int nY;
	int nDx;
	int nDy;
	int nDist;

	if (hCandidate->eType != UNIT_MONSTER)
		return NULL;
	if (hCandidate->dwMode != MONMODE_DEATH)
		return NULL;
	nX = (int)UnitGetX(hUnit);
	nDx = (int)UnitGetX(hCandidate) - nX;
	nY = (int)UnitGetY(hUnit);
	nDy = (int)UnitGetY(hCandidate) - nY;
	nDist = AiUtilSpan(nDx, nDy, hCandidate);
	if ((DWORD)nDist < ptFind->dwMax)
		return hCandidate;
	return NULL;
}

UNIT * __fastcall AiFindNearFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nDx;
	int nDy;
	int nSize;
	int nDist;
	AIGENERAL *ptAi;
	DWORD dwLogic;

	if ((hCandidate->eType == UNIT_MONSTER || hCandidate->eType == UNIT_PLAYER) && (hCandidate->dwFlags0 & 4) && !SUnitIsDead(hCandidate) && SUnitIsHostile(ptGame, hUnit, hCandidate))
	{
		nDx = (int)UnitGetX(hCandidate) - (int)UnitGetX(hUnit);
		nDy = (int)UnitGetY(hCandidate) - (int)UnitGetY(hUnit);
		if (nDx < 0)
			nDx = -nDx;
		if (nDy < 0)
			nDy = -nDy;
		nSize = (int)UnitGetSizeX(hCandidate);
		nDx -= nSize;
		nDy -= nSize;
		if (nDx < 0)
			nDx = 0;
		if (nDy < 0)
			nDy = 0;
		if (nDx > nDy)
			nDist = (nDy + nDx * 2) / 2;
		else
			nDist = (nDx + nDy * 2) / 2;
		if (nDist > ptFind->tNear.nMax)
			return NULL;
		if (ptFind->tNear.bCheck && UnitTestLineBlocked(hCandidate, hUnit, 4))
			return NULL;
		if (StatsUnitGetAlignment(hCandidate) != ALIGN_NEUTRAL)
		{
			if (nDist < ptFind->tNear.nDist)
			{
				ptFind->tNear.hUnit = hCandidate;
				ptFind->tNear.nDist = nDist;
			}
		}
		else if (nDist < ptFind->tNear.nDist2)
		{
			ptFind->tNear.hUnit2 = hCandidate;
			ptFind->tNear.nDist2 = nDist;
		}
		return NULL;
	}
	if (hCandidate->eType == UNIT_MONSTER && hUnit->eType != UNIT_PLAYER && StatsUnitGetAlignment(hUnit) == ALIGN_FRIENDLY && ptFind->tNear.bCheck && !MonsterUnitTestFieldC(hCandidate))
	{
		ptAi = MONDATA(hCandidate)->ptAi;
		if (ptAi->wFlags & AIFLAG_08)
		{
			dwLogic = DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hCandidate), (int)UnitGetX(hCandidate), (int)UnitGetY(hCandidate));
			if (ptFind->tNear.nLogic == dwLogic)
			{
				ptAi->wFlags |= AIFLAG_08;
				ptFind->tNear.bCheck = FALSE;
			}
		}
	}
	return NULL;
}

BOOL __fastcall AiIsHostileTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget);

UNIT * __fastcall AiFindHostileFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nX;
	int nY;
	int nDx;
	int nDy;
	int nDist;

	if (AiIsHostileTarget(ptGame, hUnit, hCandidate) && !UnitTestLineBlocked(hCandidate, hUnit, 4))
	{
		nX = (int)UnitGetX(hUnit);
		nDx = (int)UnitGetX(hCandidate) - nX;
		nY = (int)UnitGetY(hUnit);
		nDy = (int)UnitGetY(hCandidate) - nY;
		nDist = AiUtilSpan(nDx, nDy, hCandidate);
		if (StatsUnitGetAlignment(hCandidate) != ALIGN_NEUTRAL)
		{
			if (nDist < ptFind->tPair.nDist)
			{
				ptFind->tPair.nDist = nDist;
				ptFind->tPair.hUnit = hCandidate;
			}
		}
		else if (nDist < ptFind->tPair.nDist2)
		{
			ptFind->tPair.hUnit2 = hCandidate;
			ptFind->tPair.nDist2 = nDist;
		}
	}
	return NULL;
}

BOOL __fastcall AiIsHostileTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	DWORD eTargetType = hTarget->eType;

	if (hUnit->eType != UNIT_MONSTER && hUnit->eType != UNIT_PLAYER)
		return FALSE;
	if (eTargetType != UNIT_MONSTER && eTargetType != UNIT_PLAYER)
		return FALSE;
	if (DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hTarget)))
		return FALSE;
	if (!(hTarget->dwFlags0 & 4))
		return FALSE;
	if (SUnitIsDead(hTarget))
		return FALSE;
	if (SUnitIsDead(hUnit))
		return FALSE;
	if (StatsGetState(hTarget, 146))
	{
		switch (eTargetType)
		{
			case UNIT_PLAYER:
				if (SeedRand(&hTarget->tSeed, 100) < 80 && !UnitTestPositionClear(hUnit, hTarget, 0))
					return FALSE;
				break;
			case UNIT_MONSTER:
				if (UnitTestPositionClear(hUnit, hTarget, 0))
					return FALSE;
				break;
		}
	}
	return SUnitIsHostile(ptGame, hUnit, hTarget);
}

UNIT * __fastcall AiFindHostileButFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	BOOL bHostile;
	int nDx;
	int nDy;
	int nSize;
	int nDist;

	bHostile = AiIsHostileTarget(ptGame, hUnit, hCandidate);
	if (hCandidate != ptFind->tExcl.hExclude && bHostile && !UnitTestLineBlocked(hCandidate, hUnit, 4))
	{
		nDx = (int)UnitGetX(hCandidate) - (int)UnitGetX(hUnit);
		nDy = (int)UnitGetY(hCandidate) - (int)UnitGetY(hUnit);
		if (nDx < 0)
			nDx = -nDx;
		if (nDy < 0)
			nDy = -nDy;
		nSize = (int)UnitGetSizeX(hCandidate);
		nDx -= nSize;
		nDy -= nSize;
		if (nDx < 0)
			nDx = 0;
		if (nDy < 0)
			nDy = 0;
		if (nDx > nDy)
			nDist = (nDy + nDx * 2) / 2;
		else
			nDist = (nDx + nDy * 2) / 2;
		if (StatsUnitGetAlignment(hCandidate) != ALIGN_NEUTRAL && nDist < ptFind->tExcl.nDist)
		{
			ptFind->tExcl.hUnit = hCandidate;
			ptFind->tExcl.nDist = nDist;
		}
	}
	return NULL;
}

UNIT * __fastcall AiFindObjectFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nX;
	int nY;
	int nDx;
	int nDy;
	int nDist;

	if (hCandidate->eType == UNIT_OBJECT && UnitIsDoor(hCandidate) && !hCandidate->dwMode)
	{
		nX = (int)UnitGetX(hUnit);
		nDx = (int)UnitGetX(hCandidate) - nX;
		nY = (int)UnitGetY(hUnit);
		nDy = (int)UnitGetY(hCandidate) - nY;
		nDist = AiUtilSpan(nDx, nDy, hCandidate);
		if (nDist < ptFind->tUnit.nDist)
		{
			ptFind->tUnit.hUnit = hCandidate;
			ptFind->tUnit.nDist = nDist;
		}
	}
	return NULL;
}

UNIT * __fastcall AiFindDeadMinionFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nX;
	int nY;
	int nDx;
	int nDy;
	int nDist;

	nX = (int)UnitGetX(hUnit);
	nDx = nX - (int)UnitGetX(hCandidate);
	nY = (int)UnitGetY(hUnit);
	nDy = nY - (int)UnitGetY(hCandidate);
	nDist = AiUtilSpan(nDx, nDy, hUnit);
	if (nDist <= ptFind->tDead.nMax && hCandidate->dwMode == MONMODE_DEAD && AiGetOwner(hCandidate) == hUnit && (hCandidate->dwFlags0 & 2) && !StatsUnitTestStateGroupC(hCandidate))
	{
		ptFind->tDead.hUnit = hCandidate;
		ptFind->tDead.nCount++;
		ptFind->tDead.nDist = nDist;
	}
	return NULL;
}

UNIT * __fastcall AiFindHostileSeenFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	BOOL bHostile;
	int nDx;
	int nDy;
	int nSize;
	int nDist;
	DWORD eCandType = hCandidate->eType;

	if (eCandType != UNIT_MONSTER && eCandType != UNIT_PLAYER)
		bHostile = FALSE;
	else if (!(hCandidate->dwFlags0 & 4))
		bHostile = FALSE;
	else if (SUnitIsDead(hCandidate))
		bHostile = FALSE;
	else
		bHostile = SUnitIsHostile(ptGame, hUnit, hCandidate);
	if (hCandidate != ptFind->tExcl.hExclude && bHostile && StatsUnitGetAlignment(hCandidate) != ALIGN_NEUTRAL && AiThinkSees(hUnit, hCandidate))
	{
		nDx = (int)UnitGetX(hCandidate) - (int)UnitGetX(hUnit);
		nDy = (int)UnitGetY(hCandidate) - (int)UnitGetY(hUnit);
		if (nDx < 0)
			nDx = -nDx;
		if (nDy < 0)
			nDy = -nDy;
		nSize = (int)UnitGetSizeX(hCandidate);
		nDx -= nSize;
		nDy -= nSize;
		if (nDx < 0)
			nDx = 0;
		if (nDy < 0)
			nDy = 0;
		if (nDx > nDy)
			nDist = (nDy + nDx * 2) / 2;
		else
			nDist = (nDx + nDy * 2) / 2;
		if (nDist < ptFind->tExcl.nDist)
		{
			ptFind->tExcl.hUnit = hCandidate;
			ptFind->tExcl.nDist = nDist;
		}
	}
	return NULL;
}

UNIT * __fastcall AiCountClassFn(GAME *ptGame, UNIT *hUnit, UNIT *hCandidate, AIFINDRECORD *ptFind)
{
	int nX;
	int nY;
	int nDx;
	int nDy;
	int nDist;

	if (hCandidate->eType == UNIT_MONSTER && hCandidate->dwClassId == ptFind->tClass.dwClassId)
	{
		nX = (int)UnitGetX(hUnit);
		nDx = nX - (int)UnitGetX(hCandidate);
		nY = (int)UnitGetY(hUnit);
		nDy = nY - (int)UnitGetY(hCandidate);
		nDist = AiUtilSpan(nDx, nDy, hUnit);
		if (nDist <= ptFind->tClass.nMax && !MonsterUnitTestFieldC(hCandidate))
			ptFind->tClass.nCount++;
	}
	return NULL;
}

static const AIFINDKIND sgatAiFindKinds[AIFIND_KINDS] =
{
	{ 0, NULL },
	{ 0, NULL },
	{ 1, NULL },
	{ 0, AiFindAllyFn },
	{ 0, AiFindDyingFn },
	{ 2, AiFindNearFn },
	{ 0, AiFindHostileFn },
	{ 0, AiFindHostileButFn },
	{ 0, AiFindObjectFn },
	{ 3, AiFindDeadMinionFn },
	{ 3, NULL },
	{ 2, AiFindHostileSeenFn },
	{ 0, AiCountClassFn },
};

extern UNIT * AiFindInRooms(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind);
__inline UNIT * AiFindInRooms(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind)
{
	GAMEROOM **pptRooms;
	DWORD dwRooms;
	DWORD i;
	UNIT *hCandidate;
	UNIT *hFound;
	GAMEROOM *hRoom;

#line 731
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnFind), "pfnFind");
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 734
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &pptRooms, &dwRooms);
	for (i = 0; i < dwRooms; i++)
	{
		for (hCandidate = pptRooms[i]->ptUnitFirst; hCandidate; hCandidate = hCandidate->ptRoomNext)
		{
			hFound = pfnFind(ptGame, hUnit, hCandidate, pArg);
			if (hFound)
				return hFound;
		}
	}
	return NULL;
}

extern UNIT * AiFindPlayersInView(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind);
__inline UNIT * AiFindPlayersInView(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind)
{
	GAMEROOM **pptRooms;
	DWORD dwRooms;
	DWORD i;
	DWORD dwClients;
	struct CLIENT **phClients;
	UNIT *hPlayer;
	UNIT *hFound;
	GAMEROOM *hRoom;

#line 760
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnFind), "pfnFind");
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 765
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &pptRooms, &dwRooms);
	for (i = 0; i < dwRooms; i++)
	{
		dwClients = (*pptRooms)->nNumClients;
		phClients = (*pptRooms)->phClients;
		for (; dwClients; dwClients--)
		{
			hPlayer = ClientGetPlayerUnit(*phClients, FALSE);
			if (hPlayer)
			{
				hFound = pfnFind(ptGame, hUnit, hPlayer, pArg);
				if (hFound)
					return hFound;
			}
			phClients++;
		}
		pptRooms++;
	}
	return NULL;
}

extern UNIT * AiFindInViewedRooms(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind); __inline UNIT * AiFindInViewedRooms(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind)
{
	GAMEROOM **pptRooms;
	DWORD dwRooms;
	DWORD i;
	UNIT *hCandidate;
	UNIT *hFound;
	GAMEROOM *hRoom;

#line 800
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnFind), "pfnFind");
	if (hUnit->eType != UNIT_MONSTER && hUnit->eType != UNIT_PLAYER)
		return NULL;
	if (SUnitIsDead(hUnit))
		return NULL;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
#line 809
	D2ASSERT(hRoom);
	DungeonRoomGetNear(hRoom, &pptRooms, &dwRooms);
	for (i = 0; i < dwRooms; pptRooms++, i++)
	{
		if (!(*pptRooms)->nNumClients || DungeonRoomIsTown(*pptRooms))
			continue;
		for (hCandidate = (*pptRooms)->ptUnitFirst; hCandidate; hCandidate = hCandidate->ptRoomNext)
		{
			hFound = pfnFind(ptGame, hUnit, hCandidate, pArg);
			if (hFound)
				return hFound;
		}
	}
	return NULL;
}

extern UNIT * AiFindMinions(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind); __inline UNIT * AiFindMinions(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind)
{
	AIFINDMINION tFind;
	UNIT *hOwner;
	UNIT *hFound;

#line 861
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnFind), "pfnFind");
	hOwner = AiGetOwner(hUnit);
	if (!hOwner || hOwner->eType != UNIT_MONSTER)
		return NULL;
	tFind.ptGame = ptGame;
	tFind.pArg = pArg;
	hFound = NULL;
	tFind.pfnFind = pfnFind;
	tFind.hUnit = hUnit;
	AiForEachMinion(hOwner, (DWORD)&tFind, (DWORD)&hFound, AiFindMinionFn);
	return hFound;
}

UNIT * __fastcall AiFind(GAME *ptGame, UNIT *hUnit, AIFINDRECORD *pArg, PFNAIFIND pfnFind, int nKind)
{
	int nSearch;

	if (nKind != 1 && nKind != 10 && nKind != 2)
		pfnFind = sgatAiFindKinds[nKind].pfnFind;
	nSearch = sgatAiFindKinds[nKind].nSearch;
#line 945
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnFind), "pfnFind");
	if (nSearch == 1)
		return AiFindPlayersInView(ptGame, hUnit, pArg, pfnFind);
	if (nSearch == 2)
		return AiFindInViewedRooms(ptGame, hUnit, pArg, pfnFind);
	if (nSearch == 3)
		return AiFindMinions(ptGame, hUnit, pArg, pfnFind);
	return AiFindInRooms(ptGame, hUnit, pArg, pfnFind);
}

void __fastcall AiFindMinionFn(UNIT *hMinion, DWORD dwFind, DWORD dwResult)
{
	AIFINDMINION *ptFind;
	UNIT **phResult;
	UNIT *hFound;
	GAME *ptGame;
	UNIT *hUnit;
	PFNAIFIND pfnFind;

	ptFind = (AIFINDMINION *)dwFind;
	phResult = (UNIT **)dwResult;
	hFound = *phResult;
	if (hFound)
		return;
	ptGame = ptFind->ptGame;
	hUnit = ptFind->hUnit;
	pfnFind = ptFind->pfnFind;
	hFound = pfnFind(ptGame, hUnit, hMinion, ptFind->pArg);
	if (hFound)
		*phResult = hFound;
}

UNIT * __fastcall AiFindTarget(GAME *ptGame, UNIT *hUnit, AIGENERAL *ptAi, int *pnDist, DWORD *pdwDir)
{
	AIFINDRECORD tFind;
	TARGET **pptList;
	TARGET *ptTargetNode;
	DRLGLOGICNODE *ptArea;
	UNIT *hTarget;
	UNIT *hBest;
	UNIT *hLast;
	GAMEROOM *dwRoom;
	DWORD dwDist;
	DWORD dwBest;
	DWORD dwLast;
	DWORD dwNearest;
	BOOL bAreaFlag;
	BOOL bCheck;
	BOOL bForceCheck;
	BYTE bAct;
	int nLogic;
	int nX;
	int nY;
	int i;

	dwRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	bAreaFlag = FALSE;
	ptArea = NULL;
	bForceCheck = AiRecordTestFlags((AIRECORDHEAD *)ptAi, AIFLAG_40);
	if (bForceCheck)
		bCheck = TRUE;
	else if (DungeonRoomGetKindFlag(dwRoom))
		bCheck = FALSE;
	else
	{
		bCheck = !AiRecordTestFlags((AIRECORDHEAD *)ptAi, AIFLAG_08);
		if (hUnit->eType == UNIT_MONSTER)
		{
			ptArea = (DRLGLOGICNODE *)MONDATA(hUnit)->ptArea;
			if (bCheck && ptArea)
			{
				bAreaFlag = ptArea->fSkipTargetCheck;
				bCheck = !bAreaFlag;
			}
		}
	}
	if (bForceCheck)
		ptAi->wFlags &= ~AIFLAG_40;
	dwNearest = AIFIND_NONE;
	if (!AiFindCommandTarget(ptGame, hUnit, bCheck, FALSE, &hBest, (int *)&dwBest))
	{
		if (StatsUnitGetAlignment(hUnit) == ALIGN_FRIENDLY)
		{
			pptList = ptGame->aptTargetList;
			ptTargetNode = *pptList;
			hBest = NULL;
			dwBest = AITARGET_NEAR;
			nX = (int)UnitGetX(hUnit);
			nY = (int)UnitGetY(hUnit);
			bAct = hUnit->bAct;
			for (i = 0; i < AITARGET_PLAYER_LISTS; i++)
			{
				if (ptTargetNode)
				{
					hTarget = ptTargetNode->hUnit;
#line 1029
					D2ASSERT(UnitGetType (ptTargetNode->hUnit) == UNIT_PLAYER);
					if (bAct == hTarget->bAct && UnitGetPathRoom(hTarget) && !DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hTarget)))
					{
						dwDist = AiUtilTargetSpan(hTarget, nX, nY);
						if (dwDist < dwNearest)
							dwNearest = dwDist;
						if (dwDist < AITARGET_RANGE)
						{
							if (hTarget->dwMode == PLRMODE_DEAD || hTarget->dwMode == PLRMODE_DEATH)
								dwDist = AIFIND_NONE;
							for (;;)
							{
								if (dwDist < dwBest && (!bCheck || !UnitTestLineBlocked(hUnit, hTarget, 4)))
								{
									dwBest = dwDist;
									hBest = hTarget;
								}
								ptTargetNode = ptTargetNode->ptNext;
								if (!ptTargetNode)
									break;
								hTarget = ptTargetNode->hUnit;
								dwDist = AiUtilTargetSpan(hTarget, nX, nY);
							}
						}
					}
				}
				ptTargetNode = *++pptList;
			}
			while (ptTargetNode)
			{
				hTarget = ptTargetNode->hUnit;
				if (bAct == hTarget->bAct)
				{
					dwDist = AiUtilTargetSpan(hTarget, nX, nY);
					if (dwDist < dwBest && (!bCheck || !UnitTestLineBlocked(hUnit, hTarget, 4)))
					{
						dwBest = dwDist;
						hBest = hTarget;
					}
				}
				ptTargetNode = ptTargetNode->ptNext;
			}
			ptTargetNode = pptList[1];
			hLast = NULL;
			dwLast = AIFIND_NONE;
			while (ptTargetNode)
			{
				hTarget = ptTargetNode->hUnit;
				if (bAct == hTarget->bAct)
				{
					dwDist = AiUtilTargetSpan(hTarget, nX, nY);
					if (dwDist < dwLast && (!bCheck || !UnitTestLineBlocked(hUnit, hTarget, 4)))
					{
						dwLast = dwDist;
						hLast = hTarget;
					}
				}
				ptTargetNode = ptTargetNode->ptNext;
			}
			if (hLast && AiPreferTarget(hUnit, &hBest, (int *)&dwBest, hLast, (int)dwLast))
			{
				hBest = hLast;
				dwBest = dwLast;
			}
		}
		else
		{
			nLogic = DungeonGetLogicValue(dwRoom, (int)UnitGetX(hUnit), (int)UnitGetY(hUnit));
			tFind.tNear.hUnit = NULL;
			tFind.tNear.nDist = AIFIND_NONE;
			tFind.tNear.bCheck = bCheck;
			tFind.tNear.nMax = AITARGET_NEAR;
			tFind.tNear.nLogic = nLogic;
			tFind.tNear.hUnit2 = NULL;
			tFind.tNear.nDist2 = AIFIND_NONE;
			AiFind(ptGame, hUnit, &tFind, NULL, 5);
			if (tFind.tNear.hUnit2 && AiPreferTarget(hUnit, &tFind.tNear.hUnit, &tFind.tNear.nDist, tFind.tNear.hUnit2, tFind.tNear.nDist2))
			{
				hBest = tFind.tNear.hUnit2;
				dwBest = (DWORD)tFind.tNear.nDist2;
			}
			else
			{
				hBest = tFind.tNear.hUnit;
				dwBest = (DWORD)tFind.tNear.nDist;
			}
		}
	}
	if (!hBest)
	{
		*pdwDir = 0;
		*pnDist = (int)dwNearest;
		return NULL;
	}
	if (StatsUnitGetAlignment(hUnit) != ALIGN_HOSTILE)
	{
		ptAi->wFlags |= AIFLAG_08;
		if (ptArea)
			ptArea->fSkipTargetCheck = !bAreaFlag;
	}
	*pdwDir = UnitTestPositionClear(hUnit, hBest, 0);
	*pnDist = (int)dwBest;
	return hBest;
}

BOOL __fastcall AiPreferTarget(UNIT *hUnit, UNIT **phBest, int *pnDist, UNIT *hOther, int nOtherDist)
{
	AIFINDRECORD tFind;
	UNIT *hBest;
	PATH *ptPath;
	DWORD dwType;
	DWORD dwTarget;
	DWORD dwX;
	DWORD dwY;

	if (!hOther || hUnit->eType == UNIT_PLAYER)
		return FALSE;
	hBest = *phBest;
	if (!hBest)
		return TRUE;
	if (nOtherDist > 5)
		return FALSE;
	ptPath = hUnit->ptPath;
	dwType = PathGetType(ptPath);
	dwTarget = (DWORD)PathGetTarget(ptPath);
	dwX = PathGetTargetX(ptPath);
	dwY = PathGetTargetY(ptPath);
	PathSetTarget(ptPath, hBest);
	PathSetType(ptPath, 2);
	PathCompute(ptPath, hUnit, 0);
	PathSetTarget(ptPath, (UNIT *)dwTarget);
	PathSetTargetCoord(ptPath, dwX, dwY);
	PathSetType(ptPath, dwType);
	if (PathGetStepCount(ptPath))
		return FALSE;
	tFind.tExcl.hUnit = NULL;
	tFind.tExcl.nDist = AIFIND_NONE;
	tFind.tExcl.hExclude = hBest;
	AiFind(SUnitGetGame(hUnit), hUnit, &tFind, NULL, 7);
	if (!tFind.tExcl.hUnit || tFind.tExcl.nDist >= 20)
		return TRUE;
	*phBest = tFind.tExcl.hUnit;
	*pnDist = tFind.tExcl.nDist;
	return FALSE;
}

BOOL __fastcall AiFindCommandTarget(GAME *ptGame, UNIT *hUnit, BOOL bCheck, BOOL bSight, UNIT **phTarget, int *pnDist)
{
	UNIT *hTarget;
	DWORD eType;
	DWORD dwId;
	DWORD dwAlign;
	int nCmd;
	int nDist;
	DWORD dwMode;
	int nLogic;
	AIFINDRECORD tFind;

	if (hUnit->eType != UNIT_MONSTER)
		return FALSE;
	nCmd = MonsterAIGetTargetCmd(hUnit);
	if (!nCmd)
		return FALSE;
	switch (nCmd)
	{
	case 1:
		dwId = MonsterAIGetTargetCmdArg(hUnit);
		hTarget = SUnitFind(ptGame, UNIT_PLAYER, dwId);
		if (!hTarget)
			break;
		nDist = AiThinkDistance(hTarget, hUnit);
		if (bSight && UnitTestLineBlocked(hTarget, hUnit, 4))
			hTarget = NULL;
		break;
	case 2:
		dwId = MonsterAIGetTargetCmdArg(hUnit);
		hTarget = SUnitFind(ptGame, UNIT_MONSTER, dwId);
		if (!hTarget)
			break;
		nDist = AiThinkDistance(hTarget, hUnit);
		if (bSight && UnitTestLineBlocked(hTarget, hUnit, 4))
			hTarget = NULL;
		break;
	case 4:
		dwId = MonsterAIGetTargetCmdArg(hUnit);
		hTarget = SUnitFind(ptGame, UNIT_MISSILE, dwId);
		if (!hTarget)
			break;
		nDist = AiThinkDistance(hTarget, hUnit);
		if (bSight && UnitTestLineBlocked(hTarget, hUnit, 4))
			hTarget = NULL;
		break;
	case 3:
		dwAlign = StatsUnitGetAlignment(hUnit);
		if (SeedNext(&hUnit->tSeed) & 1)
		{
			if (dwAlign == ALIGN_FRIENDLY)
				SUnitSetAlignment(hUnit, ALIGN_HOSTILE, TRUE);
			else if (dwAlign == ALIGN_HOSTILE)
				SUnitSetAlignment(hUnit, ALIGN_FRIENDLY, TRUE);
		}
		tFind.tNear.hUnit = NULL;
		tFind.tNear.nDist = AIFIND_NONE;
		if (!bSight)
		{
			nLogic = DungeonGetLogicValue((GAMEROOM *)UnitGetPathRoom(hUnit), (int)UnitGetX(hUnit), (int)UnitGetY(hUnit));
			tFind.tNear.nMax = AITARGET_NEAR;
			tFind.tNear.bCheck = bCheck;
			tFind.tNear.nLogic = nLogic;
			tFind.tNear.hUnit2 = NULL;
			tFind.tNear.nDist2 = AIFIND_NONE;
			AiFind(ptGame, hUnit, &tFind, NULL, 5);
		}
		else
		{
			tFind.tPair.hUnit2 = NULL;
			tFind.tPair.nDist2 = AIFIND_NONE;
			AiFind(ptGame, hUnit, &tFind, NULL, 6);
		}
		hTarget = tFind.tNear.hUnit;
		nDist = tFind.tNear.nDist;
		SUnitSetAlignment(hUnit, (BYTE)dwAlign, TRUE);
		break;
	default:
		hTarget = NULL;
		break;
	}
	if (hTarget)
	{
		dwMode = hTarget->dwMode;
		switch (hTarget->eType)
		{
		case UNIT_MONSTER:
			if (dwMode == MONMODE_DEATH)
				break;
			if (dwMode == MONMODE_DEAD)
			{
				MonsterAIClearTargetCmd(hUnit);
				return FALSE;
			}
			goto lFound;
		case UNIT_PLAYER:
			if (dwMode == PLRMODE_DEATH || dwMode == PLRMODE_DEAD)
				break;
		case UNIT_MISSILE:
		lFound:
			*phTarget = hTarget;
			*pnDist = nDist;
			return TRUE;
		}
	}
	MonsterAIClearTargetCmd(hUnit);
	return FALSE;
}

UNIT * __fastcall AiFindTargetInSight(GAME *ptGame, UNIT *hUnit, int *pnDist, DWORD *pdwDir)
{
	AIFINDRECORD tFind;
	UNIT *hBest;
	int nDist;

	if (!AiFindCommandTarget(ptGame, hUnit, FALSE, TRUE, &hBest, &nDist))
	{
		tFind.tPair.hUnit = NULL;
		tFind.tPair.nDist = AIFIND_NONE;
		tFind.tPair.hUnit2 = NULL;
		tFind.tPair.nDist2 = AIFIND_NONE;
		AiFind(ptGame, hUnit, &tFind, NULL, 6);
		if (AiPreferTarget(hUnit, &tFind.tPair.hUnit, &tFind.tPair.nDist, tFind.tPair.hUnit2, tFind.tPair.nDist2))
		{
			hBest = tFind.tPair.hUnit2;
			nDist = tFind.tPair.nDist2;
		}
		else
		{
			hBest = tFind.tPair.hUnit;
			nDist = tFind.tPair.nDist;
		}
	}
	if (!hBest)
	{
		*pdwDir = 0;
		*pnDist = AIFIND_NONE;
		return NULL;
	}
	*pdwDir = UnitTestPositionClear(hUnit, hBest, 0);
	*pnDist = nDist;
	return hBest;
}

__inline BOOL __fastcall AiRecordTestFlags(AIRECORDHEAD *ptRecord, WORD wMask)
{
	if ((WORD)(ptRecord->wFlags & wMask))
		return TRUE;
	return FALSE;
}

void __fastcall AiRecordSetFlags(AIRECORDHEAD *ptRecord, WORD wMask, BOOL bSet)
{
	if (bSet)
		ptRecord->wFlags |= wMask;
	else
		ptRecord->wFlags &= ~wMask;
}

void __fastcall AiSetMonTeleportFlag(UNIT *hUnit, BOOL bSet)
{
	AIGENERAL *ptAi;

	ptAi = MONDATA(hUnit)->ptAi;
	if (bSet)
		ptAi->wFlags |= AIFLAG_20;
	else
		ptAi->wFlags &= ~AIFLAG_20;
}

int __fastcall MonsterGetLifePercent(UNIT *hUnit)
{
	return UnitCalcLifePercent(hUnit);
}

BOOL __fastcall UnitLineClear(UNIT *hUnit, UNIT *hTarget)
{
	return UnitTestLineBlocked(hUnit, hTarget, 4) == 0;
}

BOOL __fastcall MonsterTestPrevModeGetHit(UNIT *hUnit)
{
	int nKind;

	nKind = MonsterRegionRefGetPrevMode((AIRECORDHEAD *)MONDATA(hUnit)->pRegionRef);
	if (nKind == 3 || nKind == 19)
		return TRUE;
	return FALSE;
}

BOOL __fastcall MonsterHasSkill(UNIT *hUnit, int nSkill)
{
	MONSTATSTXT *ptStats;
	int i;

	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	for (i = 0; i < 5; i++)
	{
		if (ptStats->Skill1[i] == (DWORD)nSkill)
			return TRUE;
	}
	return FALSE;
}

void __fastcall AiSetUnitRef(UNIT *hUnit, UNIT *hRef)
{
	AIGENERAL *ptAi;

	if (hUnit->eType != UNIT_MONSTER)
		return;
	ptAi = MONDATA(hUnit)->ptAi;
	if (hRef)
	{
		ptAi->dwRefUnitId = hRef->dwId;
		ptAi->dwRefUnitType = hRef->eType;
		return;
	}
	ptAi->dwRefUnitId = (DWORD)-1;
	ptAi->dwRefUnitType = UNIT_MONSTER;
}

void __fastcall MonsterScare(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwUnused, DWORD dwUnused2, int nLength)
{
	SKILLSTATE tState;
	int i;

	if (SUnitIsDead(hTarget))
		return;
	if (!MonsterCanBeAffected(hTarget, 11))
		return;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nLevel = 1;
	tState.nDuration = nLength;
	tState.dwStatId = (DWORD)-1;
	tState.nSkill = AISCARE_SKILL;
	tState.dwState = 56;
	SkillsSetState(&tState);
	UnitSetTarget(hTarget, hUnit);
	AiThinkSet(ptGame, hTarget, MONDATA(hTarget)->ptAi, 11);
	EventRemoveByType(ptGame, hTarget, EVENT_RUN_AI);
	EventAdd(ptGame, hTarget, EVENT_RUN_AI, ptGame->nFrame + 1);
}

BOOL __fastcall MonsterCanBeAffected(UNIT *hUnit, int nKind)
{
	struct MONSTERUNIQUE *ptUnique;
	MONSTATSTXT *ptStats;

	if (!hUnit)
		return FALSE;
	if (hUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (nKind > 19)
		return FALSE;
	if (StatsGetState(hUnit, 54))
		return FALSE;
	if (!UnitTestMonsterCombinedFlag((UNIT *)hUnit->dwClassId))
		return FALSE;
	if (!(hUnit->dwFlags0 & 4) && !SUnitIsDead(hUnit))
		return FALSE;
	ptUnique = MONDATA(hUnit)->ptUnique;
	if (MonsterUniqueIsCounted(ptUnique))
		return FALSE;
	if (MonsterUniqueIsSuperUnique(ptUnique))
		return FALSE;
	if (nKind != 19)
	{
		ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
		if (!AiThinkKindApplies(hUnit, ptStats, nKind, TRUE))
			return FALSE;
	}
	return TRUE;
}

DWORD PLACEHOLDER_UnreferencedData_6fd55ce8;
