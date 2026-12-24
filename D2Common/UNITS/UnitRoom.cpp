#define D2_THIS_FILE "C:\\D2\\Source\\D2Common\\UNITS\\UnitRoom.cpp"
#define D2_FOG_ASSERT_PROTOTYPE
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "UnitsLocal.h"


#define DungeonTestRoomGame(hRoom, nX, nY) \
	((nX) >= (hRoom)->tRect.nX && (nX) < (hRoom)->tRect.nX + (hRoom)->tRect.nWidth && \
	(nY) >= (hRoom)->tRect.nY && (nY) < (hRoom)->tRect.nY + (hRoom)->tRect.nHeight)

static BOOL sTestUnitInRoom(PTUNIT hUnit, PTDUNGEONROOM hRoom)
{
	GAMERECT atCopy[2];
	int nX, nY;
	PTUNIT ptWalk;

	DungeonRoomCopyRects((PTGAMEROOM)hRoom, atCopy);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	if (!DungeonTestRoomGame(hRoom, nX, nY))
	{
		ErrorManagerLog("----------------------------------------------------------------");
		ErrorManagerLog("Assertion Error");
		ErrorManagerLog("FILE:%s  LINE:%d", D2_THIS_FILE, __LINE__);
		ErrorManagerLog("sTestUnitInRoom( %08x, %08x )", hUnit, hRoom);
		ErrorManagerLog("UnitType:%d  UnitClass:%d  UnitMode:%d", hUnit->eType, hUnit->dwClassId, hUnit->dwMode);
		ErrorManagerLog("Unit XY:%d,%d  Room Coords: (%d,%d) - (%d,%d)", nX, nY, atCopy[0].nX, atCopy[0].nY, atCopy[0].nX + atCopy[0].nWidth, atCopy[0].nY + atCopy[0].nHeight);
		return FALSE;
	}
	for (ptWalk = hRoom->ptUnitFirst; ptWalk != NULL; ptWalk = ptWalk->ptRoomNext)
	{
#line 40
		D2ASSERTMSG(hUnit != ptWalk, "Unit being added to a room it is already in");
	}
	return TRUE;
}

static void UnitRoomAssertChangedListUnit(PTUNIT hUnit)
{
#line 86
	D2ASSERT(hUnit);
}

void __stdcall AddUnitToRoom(PTUNIT ptUnit, PTDUNGEONROOM hRoom)
{
	PTUNIT hUnit;
	PTUNIT *pptUnitFirst;
	PTDUNGEONROOM hPathRoom;
	DWORD dwFlags;

#line 52
	D2ASSERT(ptUnit);
#line 53
	D2ASSERT(hRoom);

	hUnit = ptUnit;
#line 55
	D2ASSERT(sTestUnitInRoom( hUnit, hRoom));

	pptUnitFirst = DungeonRoomGetUnitListHead(hRoom);
#line 59
	D2ASSERT(pptUnitFirst);
	ptUnit->ptRoomNext = *pptUnitFirst;
	*pptUnitFirst = ptUnit;

	hPathRoom = (PTDUNGEONROOM)UnitGetPathRoom(ptUnit);
	if (hPathRoom != NULL && !DungeonRoomTestSkipsChangedList(hPathRoom))
	{
		dwFlags = ptUnit->dwFlags0;
		if (!(dwFlags & 8192))
		{
			ptUnit->dwFlags0 = dwFlags | 8192;
			pptUnitFirst = DungeonRoomGetChangedListHead(hPathRoom, TRUE);
#line 105
			D2ASSERT(pptUnitFirst);
			ptUnit->ptChangedNext = *pptUnitFirst;
			*pptUnitFirst = ptUnit;
		}
	}

	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		DungeonRoomIncPlayerUnits(hRoom);
		break;
	case UNIT_MONSTER:
		if (StatsUnitGetAlignment(ptUnit) == 0)
			DungeonRoomIncPlayerUnits(hRoom);
		break;
	}
}

void __stdcall UnitRoomAddToChangedList(PTUNIT hUnit)
{
	PTDUNGEONROOM hRoom;
	PTUNIT *pptUnitFirst;
	DWORD dwFlags;
	DWORD dwResult;

	UnitRoomAssertChangedListUnit(hUnit);
	hRoom = (PTDUNGEONROOM)UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
		return;
	dwResult = DungeonRoomTestSkipsChangedList(hRoom);
	if (dwResult)
		return;
	dwFlags = hUnit->dwFlags0;
	if (dwFlags & 8192)
		return;
	hUnit->dwFlags0 = dwFlags | 8192;
	pptUnitFirst = DungeonRoomGetChangedListHead(hRoom, TRUE);
#line 105
	D2ASSERT(pptUnitFirst);
	hUnit->ptChangedNext = *pptUnitFirst;
	*pptUnitFirst = hUnit;
}

void __stdcall UnitRoomSortByTileY(PTDUNGEONROOM ptRoom)
{
	PTUNIT *pptUnitFirst;
	PTUNIT ptPrev, ptCur, ptNext;
	BOOL fMoved;
	int nY;

	pptUnitFirst = DungeonRoomGetUnitListHead(ptRoom);
	ptPrev = NULL;
	ptCur = *pptUnitFirst;
	if (ptCur == NULL)
		return;
	ptNext = ptCur->ptRoomNext;
	do
	{
		fMoved = FALSE;
		while (ptNext != NULL)
		{
			nY = UnitGetScreenY(ptCur);
			if (nY > (int)UnitGetScreenY(ptNext))
			{
				if (ptPrev != NULL)
					ptPrev->ptRoomNext = ptNext;
				else
					*pptUnitFirst = ptNext;
				ptCur->ptRoomNext = ptNext->ptRoomNext;
				ptPrev = ptNext;
				ptNext->ptRoomNext = ptCur;
				ptNext = ptCur->ptRoomNext;
				fMoved = TRUE;
			}
			else
			{
				ptPrev = ptCur;
				ptCur = ptNext;
				ptNext = ptNext->ptRoomNext;
			}
		}
	} while (fMoved);
}

void __stdcall UnitRoomLeave(PTUNIT ptUnit)
{
	PTPATH ptPath;

#line 173
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		ptPath = ptUnit->ptPath;
		if (ptPath->dwRoom != 0)
			UnitRoomRemoveUnit(ptUnit);
		ptPath->dwRoom = 0;
		return;
	}
	StepLeaveRoom(ptUnit->ptPath);
}

void __stdcall UnitRoomClearChangedList(PTDUNGEONROOM ptRoom)
{
	PTUNIT *pptChangedFirst;
	PTUNIT ptCur, ptNext;

	pptChangedFirst = DungeonRoomGetChangedListHead(ptRoom, FALSE);
	ptCur = *pptChangedFirst;
	while (ptCur != NULL)
	{
		ptNext = ptCur->ptChangedNext;
		ptCur->dwFlags0 &= ~8192;
		ptCur->ptChangedNext = NULL;
		ptCur = ptNext;
	}
	*pptChangedFirst = NULL;
}

void __stdcall UnitRoomRemoveUnit(PTUNIT hUnit)
{
	PTUNIT ptUnit = hUnit;
	PTDUNGEONROOM hRoom;
	PTUNIT *pptUnitFirst;
	PTUNIT ptPrev, ptCur;
	BOOL fFound = FALSE;

#line 208
	D2ASSERT(hUnit);
	hRoom = (PTDUNGEONROOM)UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
	{
#line 216
		D2ASSERT(! ptUnit->ptRoomNext);
		return;
	}

	pptUnitFirst = DungeonRoomGetUnitListHead(hRoom);
	ptPrev = NULL;
	ptCur = *pptUnitFirst;
	while (ptCur != NULL && ptCur != hUnit)
	{
		ptPrev = ptCur;
		ptCur = ptCur->ptRoomNext;
	}
	if (ptCur != NULL)
	{
		fFound = TRUE;
		if (ptPrev == NULL)
			*pptUnitFirst = ptCur->ptRoomNext;
		else
			ptPrev->ptRoomNext = ptCur->ptRoomNext;
		ptCur->ptRoomNext = NULL;

		switch (hUnit->eType) {
		case UNIT_MONSTER:
			if (StatsUnitGetAlignment(hUnit) != 0)
				break;
		case UNIT_PLAYER:
			DungeonRoomDecPlayerUnits(hRoom);
		}
	}

	UnitRoomRemoveFromChangedList(hUnit);
	hUnit->dwFlags0 &= ~8192;
	if (fFound)
		UnitClearPathRoom(hUnit);
}

void __stdcall UnitRoomRemoveFromChangedList(PTUNIT hUnit)
{
	PTUNIT ptUnit = hUnit;
	PTDUNGEONROOM hRoom;
	PTUNIT *pptChangedFirst;
	PTUNIT ptPrev, ptCur;

#line 264
	D2ASSERT(hUnit);
	hRoom = (PTDUNGEONROOM)UnitGetPathRoom(hUnit);
	if (hRoom == NULL)
	{
#line 275
		D2ASSERT(! ptUnit->ptChangedNext);
		return;
	}

	pptChangedFirst = DungeonRoomGetChangedListHead(hRoom, FALSE);
	ptPrev = NULL;
	ptCur = *pptChangedFirst;
	while (ptCur != NULL)
	{
		if (ptCur == hUnit)
			break;
		ptPrev = ptCur;
		ptCur = ptCur->ptChangedNext;
	}
	if (ptCur != NULL)
	{
		if (ptPrev == NULL)
			*pptChangedFirst = ptCur->ptChangedNext;
		else
			ptPrev->ptChangedNext = ptCur->ptChangedNext;
		ptCur->ptChangedNext = NULL;
	}
}

BOOL __stdcall UnitRoomTestUnitInRoom(PTDUNGEONROOM ptRoom, PTUNIT hUnit)
{
	PTUNIT *pptUnitFirst;
	PTUNIT ptCur;

#line 303
	D2ASSERT(hUnit);
	if (ptRoom == NULL)
		return FALSE;
	pptUnitFirst = DungeonRoomGetUnitListHead(ptRoom);
	ptCur = *pptUnitFirst;
	while (ptCur != hUnit) {
		ptCur = ptCur->ptRoomNext;
		if (ptCur == NULL)
			return FALSE;
	}
	return TRUE;
}
