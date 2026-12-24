#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\GAME\\Arena.cpp"
#include "../D2game.h"
#include "../StormNew.h"
#include "D2Macros.h"
#include "Arena.h"
#include "Game.h"
#include "Clients.h"
#include "SCmd.h"

static __inline ARENA *ArenaGetChecked(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 37
	D2ASSERT(ptArena);
	return ptArena;
}

void __fastcall ArenaNew(GAME *ptGame, WORD wUnused, DWORD dwFlags, BYTE bType)
{
	ARENA *ptArena;
	int i;

#line 48
	ptArena = (ARENA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(ARENA));
	for (i = 0; i < (int)(sizeof(ARENA) / sizeof(DWORD)); i++)
		((DWORD *)ptArena)[i] = 0;
	ptGame->ptArena = ptArena;
	ptArena->dwFlags = dwFlags & 1145287;
	ptArena->bType = bType;
}

void __fastcall ArenaFree(GAME *ptGame)
{
	if (ptGame->ptArena)
	{
#line 62
		D2FREEPOOL(ptGame->pMemPool, ptGame->ptArena);
		ptGame->ptArena = NULL;
	}
}

void __fastcall ArenaUnitNew(GAME *ptGame, UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;
	PLRINFO *ptPlayerInfo;
	int i;

#line 69
	ptArenaUnit = (ARENAUNIT *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(ARENAUNIT));
	for (i = 0; i < (int)(sizeof(ARENAUNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptArenaUnit)[i] = 0;
	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
#line 72
	D2ASSERT(ptPlayerInfo);
	ptPlayerInfo->ptArenaUnit = ptArenaUnit;
}

void __fastcall ArenaUnitFree(GAME *ptGame, UNIT *hUnit)
{
	PLRINFO *ptPlayerInfo;

	ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
#line 80
	D2ASSERT(ptPlayerInfo);
	if (ptPlayerInfo->ptArenaUnit)
	{
#line 85
		D2FREEPOOL(ptGame->pMemPool, ptPlayerInfo->ptArenaUnit);
		ptPlayerInfo->ptArenaUnit = NULL;
	}
}

DWORD __fastcall ArenaGetField00(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 97
	D2ASSERT(ptArena);
	return ptArena->field_00;
}

static __inline DWORD ArenaGetScoreType(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 106
	D2ASSERT(ptArena);
	return ptArena->field_04;
}

#define NUM_ARENA_SCORES	7

static void __fastcall ArenaAddScore(GAME *ptGame, UNIT *hDestUnit, UNIT *hSrcUnit, int eScore);

static void __fastcall ArenaAddScore(GAME *ptGame, UNIT *hDestUnit, UNIT *hSrcUnit, int eScore)
{
	ARENAUNIT *ptArenaUnit;
	ARENAUNIT *ptSrcArenaUnit;
	ARENA *ptArena;
	int *pnScores;
	PLRINFO *ptInfo;

#line 113
	D2ASSERT(UnitGetType ( hDestUnit ) == UNIT_PLAYER);
	ptArenaUnit = ((PLRINFO *)UnitGetPlrInfo(hDestUnit))->ptArenaUnit;
#line 117
	D2ASSERT(ptArenaUnit);
	pnScores = (int *)ArenaGetArena(ArenaGetScoreType(ptGame));
#line 123
	D2ASSERT(eScore < NUM_ARENA_SCORES);
	switch (eScore)
	{
	case 0:
	case 1:
	case 3:
	case 4:
	case 6:
		ptArenaUnit->nScore += pnScores[eScore];
		break;
	case 2:
	case 5:
		ptInfo = (PLRINFO *)UnitGetPlrInfo(hSrcUnit);
		ptSrcArenaUnit = ptInfo->ptArenaUnit;
#line 138
		D2ASSERT(ptSrcArenaUnit);
		ptArenaUnit->nScore += pnScores[eScore] * ptSrcArenaUnit->nScore / 100;
		break;
	}
	ptArenaUnit->field_04 = 1;
	ptArena = ptGame->ptArena;
#line 146
	D2ASSERT(ptArena);
	ptArena->dwFlags |= 1024;
	UnitRoomAddToChangedList(hSrcUnit);
}

void __fastcall ArenaUnitKilled(GAME *ptGame, UNIT *hKiller, UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;
	PLRINFO *ptPlrInfo;

	if (!ptGame->ptArena)
		return;
	switch (hKiller->eType)
	{
	case UNIT_PLAYER:
		ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hKiller);
		ptArenaUnit = ptPlrInfo->ptArenaUnit;
#line 170
		D2ASSERT(ptArenaUnit);
		if (hKiller == hUnit)
		{
			ArenaAddScore(ptGame, hKiller, hKiller, 0);
			return;
		}
		if (hUnit->eType == UNIT_PLAYER)
		{
			ArenaAddScore(ptGame, hKiller, hUnit, 1);
			ArenaAddScore(ptGame, hKiller, hUnit, 2);
			ArenaAddScore(ptGame, hUnit, hKiller, 4);
			ArenaAddScore(ptGame, hUnit, hKiller, 5);
		}
		else if (hUnit->eType == UNIT_MONSTER)
			ArenaAddScore(ptGame, hKiller, hUnit, 3);
		break;
	case UNIT_MONSTER:
		if (hUnit->eType == UNIT_PLAYER)
			ArenaAddScore(ptGame, hUnit, hKiller, 6);
		break;
	}
}

void __fastcall ArenaUnitClear(GAME *ptGame, UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;

#line 195
	D2ASSERT(UnitGetType ( hUnit ) == UNIT_PLAYER);
	ptArenaUnit = ((PLRINFO *)UnitGetPlrInfo(hUnit))->ptArenaUnit;
#line 199
	D2ASSERT(ptArenaUnit);
	ptArenaUnit->field_04 = 0;
}

void __fastcall ArenaClearTagSendFlag(GAME *ptGame)
{
	if (ptGame->ptArena)
		ptGame->ptArena->dwFlags &= ~1024;
}

extern DWORD ArenaUnitGetTagGate(UNIT *hUnit);
__inline DWORD ArenaUnitGetTagGate(UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;

	ptArenaUnit = ((PLRINFO *)UnitGetPlrInfo(hUnit))->ptArenaUnit;
#line 217
	D2ASSERT(ptArenaUnit);
	return ptArenaUnit->field_04;
}

extern WORD ArenaUnitGetTag(UNIT *hUnit);
__inline WORD ArenaUnitGetTag(UNIT *hUnit)
{
	ARENAUNIT *ptArenaUnit;

	ptArenaUnit = ((PLRINFO *)UnitGetPlrInfo(hUnit))->ptArenaUnit;
#line 227
	D2ASSERT(ptArenaUnit);
	return (WORD)ptArenaUnit->nScore;
}

void __fastcall ArenaSendTagsToClient(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hUnit;
	UNIT *hOwnUnit;
	CLIENT *ptOther;

	if (!ptGame->ptArena || !(ptGame->ptArena->dwFlags & 1024))
		return;
	hUnit = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit && ArenaUnitGetTagGate(hUnit))
		SCmdSendArenaTag(ptClient, hUnit->dwId, ArenaUnitGetTag(hUnit));
	if (!ClientTestSeesOtherTags(ptClient))
		return;
	hOwnUnit = ClientGetPlayerUnit(ptClient, FALSE);
	for (ptOther = ptGame->ptClientList; ptOther; ptOther = ptOther->ptNextInGame)
	{
		hUnit = ClientGetPlayerUnit(ptOther, FALSE);
		if (ptOther->dwState == 4 && hUnit && hUnit != hOwnUnit && ArenaUnitGetTagGate(hUnit))
			SCmdSendArenaTag(ptClient, hUnit->dwId, ArenaUnitGetTag(hUnit));
	}
}

void __fastcall ArenaSendTagsOnJoin(GAME *ptGame, CLIENT *ptClient)
{
	UNIT *hUnit;
	CLIENT *ptOther;

	ClientGetPlayerUnit(ptClient, FALSE);
	for (ptOther = ptGame->ptClientList; ptOther; ptOther = ptOther->ptNextInGame)
	{
		hUnit = ClientGetPlayerUnit(ptOther, FALSE);
		if (ptOther->dwState == 4 && hUnit)
			SCmdSendArenaTag(ptClient, hUnit->dwId, ArenaUnitGetTag(hUnit));
	}
	hUnit = ClientGetPlayerUnit(ptClient, TRUE);
	if (ptClient->dwState != 4 && hUnit)
		SCmdSendArenaTag(ptClient, hUnit->dwId, ArenaUnitGetTag(hUnit));
}

DWORD __fastcall ArenaTestRequiredFlag(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	if (ptArena->dwFlags & 4)
		return TRUE;
	return FALSE;
}

DWORD __fastcall ArenaTestNoActChange(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	if (ptArena->dwFlags & 2)
		return TRUE;
	return FALSE;
}

DWORD __fastcall ArenaHasGuild(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	return (ptArena->dwFlags >> 16) & 1;
}

DWORD __fastcall ArenaGetFlags(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 311
	D2ASSERT(ptArena);
	return ptArena->dwFlags;
}

BOOL __fastcall ArenaUnitAlwaysFalse(GAME *ptGame, UNIT *hUnit)
{
	return FALSE;
}

DWORD __fastcall ArenaTestCharTemplate(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ArenaGetChecked(ptGame);
	return (ptArena->dwFlags >> 8) & 1;
}

DWORD __fastcall ArenaGetType(GAME *ptGame)
{
	ARENA *ptArena;

	ptArena = ptGame->ptArena;
#line 368
	D2ASSERT(ptArena);
	return ptArena->bType;
}

BOOL __fastcall ArenaStringIsTerminated(const char *psz, int nMax)
{
	int i;

	for (i = 0; i < nMax; i++)
		if (!*psz++)
			return TRUE;
	return FALSE;
}
