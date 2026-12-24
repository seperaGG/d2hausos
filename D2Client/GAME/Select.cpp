#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\Select.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../D2Macros.h"

DWORD sgdwSelectType = 0;
DWORD sgdwSelectId = 0;
RECT sgtSelectNot = { 0 };
BOOL sgfSelected = 0;
BOOL sgfSelectHeld = 0;
BOOL sgfSelectNot = 0;
BOOL sgf101348dc = 0;
DWORD sgdwPlayerRoom = 0;
int sgnSelectMonsterClass = 19;
int sgnSelectLiveMonsterClass = 19;

static void __fastcall SelectSetUnit(UNIT *hUnit);
static BOOL __fastcall SelectOnSearchItem(UNIT *ptUnit);
static BOOL __fastcall SelectOnSearchMonster(UNIT *ptUnit);

static const int sganSelectX[8] =
{
	0,
	-2,
	-3,
	-2,
	0,
	2,
	3,
	2,
};

static const int sganSelectY[8] =
{
	3,
	2,
	0,
	-2,
	-3,
	-2,
	0,
	2,
};

static const int sganSelectTurn[7] =
{
	0,
	-1,
	1,
	-2,
	2,
	-3,
	3,
};

int sganSelectOrder[6] =
{
	0,
	0,
	-6,
	0,
	-4,
	0,
};

UNIT * __fastcall SelectFindSelectedUnit(void)
{
	UNIT *ptUnit;

	if (sgfSelected)
	{
		ptUnit = UnitGetFromId(sgdwSelectId, sgdwSelectType);
		if (ptUnit && UnitTestSelect(ptUnit, 0, 0, FALSE))
			return ptUnit;
		sgfSelectHeld = FALSE;
		sgfSelected = FALSE;
		return NULL;
	}
	return NULL;
}

int __fastcall SelectGetMonsterClass(void)
{
	return sgnSelectMonsterClass;
}

int __fastcall SelectGetLiveMonsterClass(void)
{
	return sgnSelectLiveMonsterClass;
}

void __fastcall SelectSetUnitHeld(UNIT *hUnit)
{
	if (hUnit)
	{
		if (UnitTestSelect(hUnit, 0, 0, FALSE))
		{
			sgfSelectHeld = FALSE;
			SelectSetUnit(hUnit);
			sgfSelectHeld = TRUE;
			return;
		}
		sgfSelectHeld = FALSE;
		sgfSelected = FALSE;
	}
	else
	{
		sgfSelectHeld = TRUE;
		sgfSelected = FALSE;
	}
}

static void __fastcall SelectSetUnit(UNIT *hUnit)
{
	UNIT *ptTile;
	BOOL fSame;
	DWORD dwTick;
	MONSTATS *ptStats;
	int nClass;
	char szMsg[512];

	if (sgfSelectHeld)
		return;
	if (UITextIsScrollUp() && UITextGetScrollUnit() == hUnit)
	{
		UITextSetKeptUnit(hUnit);
		return;
	}
	UITextClearKeptUnit();
	fSame = FALSE;
	if (hUnit)
	{
#line 78
		D2WARN(UnitTestSelect (hUnit, 0, 0, FALSE));
		if (sgfSelected && hUnit->eType == sgdwSelectType && hUnit->dwId == sgdwSelectId)
			fSame = TRUE;
	}
	if (!fSame && sgfSelected && sgdwSelectType == UNIT_ROOMTILE)
	{
		ptTile = UnitGetFromId(sgdwSelectId, UNIT_ROOMTILE);
		if (ptTile)
		{
			DungeonRoomHideWarpTiles(UnitGetPathRoom(ptTile), ptTile->dwClassId);
			ViewSetChanged(sgdwView);
		}
	}
	if (!hUnit)
	{
		sgfSelected = FALSE;
		return;
	}
	sgdwSelectType = hUnit->eType;
	sgdwSelectId = hUnit->dwId;
	sgfSelected = TRUE;
	switch (sgdwSelectType)
	{
	case UNIT_MONSTER:
		if (fSame)
			return;
		nClass = (int)hUnit->dwClassId;
		ptStats = (MONSTATS *)MonsterTblsGetStats(nClass);
		if (ptStats->bIsNPC || !ptStats->bIsAtt)
			return;
		if (!ptStats->Inert)
			sgnSelectLiveMonsterClass = nClass;
		sgnSelectMonsterClass = nClass;
		break;
	case UNIT_OBJECT:
		if (!UnitIsDoorRaw((DWORD)hUnit) || hUnit->dwMode == 4)
			return;
		dwTick = GetTickCount();
		if (dwTick - hUnit->field_f4 > 500)
		{
			sprintf(szMsg, "msg at %d\n", dwTick);
			OutputDebugString(szMsg);
			hUnit->field_f4 = dwTick;
			MsgSendCommandDword(61, sgdwSelectId);
		}
		break;
	case UNIT_ROOMTILE:
		if (!fSame)
		{
			DungeonRoomShowWarpTiles(UnitGetPathRoom(hUnit), hUnit->dwClassId);
			ViewSetChanged(sgdwView);
		}
		break;
	}
}

void __fastcall SelectClear(void)
{
	sgfSelectHeld = FALSE;
	sgfSelected = FALSE;
}

void __fastcall SelectReleaseHold(void)
{
	sgfSelectHeld = FALSE;
}

static __inline BOOL SelectDoorLetsUnitBeforeIt(UNIT *ptUnit, UNIT *ptDoor)
{
	GAMECOORD tPlayer;
	GAMECOORD tUnit;
	GAMECOORD tDoor;
	UNIT *ptPlayer;

	if (ptDoor->dwMode)
		return FALSE;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
		UnitGetPosition(ptPlayer, &tPlayer);
	else
	{
		tPlayer.dwX = 0;
		tPlayer.dwY = 0;
	}
	UnitGetPosition(ptUnit, &tUnit);
	UnitGetPosition(ptDoor, &tDoor);
	if (((OBJECTSTXT *)UnitGetObjectClassInfoPtr(ptDoor))->Orientation == 1)
	{
		if (tDoor.dwY > tUnit.dwY && tDoor.dwY < tPlayer.dwY || tDoor.dwY < tUnit.dwY && tDoor.dwY > tPlayer.dwY)
			return FALSE;
	}
	else
	{
		if (tDoor.dwX < tUnit.dwX && tDoor.dwX > tPlayer.dwX || tDoor.dwX > tUnit.dwX && tDoor.dwX < tPlayer.dwX)
			return FALSE;
	}
	return TRUE;
}

static __inline BOOL SelectDoorHidesUnit(UNIT *ptUnit, UNIT *ptDoor)
{
	OBJECTSTXT *ptObject;
	GAMECOORD tPlayer;
	GAMECOORD tDoor;
	GAMECOORD tUnit;
	UNIT *ptPlayer;

	if (ptDoor->dwMode)
		return FALSE;
	ptObject = (OBJECTSTXT *)UnitGetObjectClassInfoPtr(ptDoor);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
		UnitGetPosition(ptPlayer, &tPlayer);
	else
	{
		tPlayer.dwX = 0;
		tPlayer.dwY = 0;
	}
	UnitGetPosition(ptDoor, &tDoor);
	UnitGetPosition(ptUnit, &tUnit);
	if (ptObject->Orientation == 1)
	{
		if (tUnit.dwY > tDoor.dwY && tDoor.dwY > tPlayer.dwY || tUnit.dwY < tDoor.dwY && tDoor.dwY < tPlayer.dwY)
			return TRUE;
	}
	else
	{
		if (tUnit.dwX < tDoor.dwX && tDoor.dwX < tPlayer.dwX || tUnit.dwX > tDoor.dwX && tDoor.dwX > tPlayer.dwX)
			return TRUE;
	}
	return FALSE;
}

static __inline int SelectScreenDistance(UNIT *ptFrom, UNIT *ptTo)
{
	int nDX, nDY;

	nDX = (int)UnitGetScreenX(ptFrom) - (int)UnitGetScreenX(ptTo);
	nDY = (int)UnitGetScreenY(ptFrom) - (int)UnitGetScreenY(ptTo);
	return nDY * nDY + nDX * nDX;
}

void __fastcall SelectUpdateUnderCursor(void)
{
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	UNIT *ptSelected;
	UNIT *ptPlayer;
	UNIT *ptUnit;
	UNIT *ptPrev;
	UNIT *ptBest;
	DWORD dwRoom;
	DWORD dwTick;
	DWORD eType;
	DWORD eBest;
	DWORD i;
	int nPlayerX, nPlayerY;
	int nRankUnit, nRankBest;
	int nSplit;
	int nCount;
	int nX, nY;

	if (sgfSelectHeld)
		return;
	nSplit = ScrollGetSplit();
	if (nSplit == 3)
	{
		SelectSetUnit(NULL);
		return;
	}
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nY > gnScreenHeight - 49)
	{
		SelectSetUnit(NULL);
		return;
	}
	if (sgfSelectNot && nX > sgtSelectNot.left && nX < sgtSelectNot.right && nY > sgtSelectNot.top && nY < sgtSelectNot.bottom)
	{
		SelectSetUnit(NULL);
		return;
	}
	switch (nSplit)
	{
	case 1:
		if (nX >= gnScreenWidth / 2)
		{
			SelectSetUnit(NULL);
			return;
		}
		break;
	case 2:
		if (nX < gnScreenWidth / 2)
		{
			SelectSetUnit(NULL);
			return;
		}
		break;
	}
	if (D2GfxGetPerspective())
	{
		nY += nY / -40;
		nX += (40 - nY / 4) * (nX - gnScreenWidth / 2) / (gnScreenWidth / 2);
	}
	nX += ScrollGetOffsetX();
	nY += ScrollGetOffsetY();
	ptSelected = SelectFindSelectedUnit();
	if (ptSelected && UnitTestSelect(ptSelected, nX, nY, TRUE))
	{
		SelectSetUnit(ptSelected);
		return;
	}
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	dwRoom = UnitGetPathRoom(ptPlayer);
	if (!dwRoom)
		return;
	if (sgdwPlayerRoom != dwRoom)
		sgf101348dc = TRUE;
	sgdwPlayerRoom = dwRoom;
	nPlayerX = (int)D2CommonUnitGetX(ptPlayer);
	nPlayerY = (int)D2CommonUnitGetY(ptPlayer);
	DungeonCalcSubtileToScreen(&nPlayerX, &nPlayerY);
	ptBest = NULL;
	D2CommonDungeonRoomGetNear(dwRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		ptPrev = NULL;
		nCount = 0;
		for (ptUnit = pptNear[i]->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			eType = ptUnit->eType;
			if (eType == UNIT_MISSILE)
				continue;
			if (ptPrev == ptUnit)
				break;
			ptPrev = ptUnit;
			if (nCount++ > 30000)
			{
#line 518
				D2WARNMSG("Far too many units on screen");
				break;
			}
			if (ptUnit == ptPlayer)
				continue;
			if (ptUnit->eType == UNIT_ROOMTILE && UnitTestPointOnWarpTile(ptUnit, nPlayerX, nPlayerY) && UnitTestPointOnWarpTile(ptUnit, nX, nY) && UnitTestModeGroup(ptPlayer) && GameGetLeftButtonDown())
			{
				dwTick = GameGetTileClickWaitTick();
				if (GameGetTickNow() < dwTick)
				{
					GameSetTileClickWaitTick(GameGetTickNow() + 500);
					continue;
				}
				if (!sgf101348dc)
				{
					GameSetTileClickWaitTick(GameGetTickNow() + 500);
					sgf101348dc = TRUE;
				}
			}
			if (!UnitTestSelect(ptUnit, nX, nY, TRUE))
				continue;
			if (ptSelected == ptUnit && !UnitIsDead(ptUnit))
			{
				ptBest = ptUnit;
				break;
			}
			if (!ptBest)
			{
				ptBest = ptUnit;
				continue;
			}
			eBest = ptBest->eType;
			nRankUnit = sganSelectOrder[eType];
			nRankBest = sganSelectOrder[eBest];
			if (eType == UNIT_PLAYER)
			{
				if (UnitIsDead(ptUnit))
					nRankUnit = 1;
			}
			else if (eType == UNIT_MONSTER && MonsterUnitTestFieldC(ptUnit))
				nRankUnit = -8;
			if (eBest == UNIT_MONSTER && MonsterUnitTestFieldC(ptBest))
				nRankBest = -8;
			if (eType != UNIT_OBJECT && eBest == UNIT_OBJECT)
			{
				if (UnitIsDoorRaw((DWORD)ptBest))
				{
					if (SelectDoorLetsUnitBeforeIt(ptUnit, ptBest))
						ptBest = ptUnit;
				}
				else if (nRankBest < nRankUnit)
					ptBest = ptUnit;
			}
			else if (eType == UNIT_OBJECT && eBest != UNIT_OBJECT)
			{
				if (UnitIsDoorRaw((DWORD)ptUnit))
				{
					if (SelectDoorHidesUnit(ptBest, ptUnit) && nRankBest < nRankUnit)
						ptBest = ptUnit;
				}
				else if (nRankBest < nRankUnit)
					ptBest = ptUnit;
			}
			else if (nRankUnit != nRankBest)
			{
				if (nRankBest < nRankUnit)
					ptBest = ptUnit;
			}
			else if (SelectScreenDistance(ptPlayer, ptUnit) < SelectScreenDistance(ptPlayer, ptBest))
				ptBest = ptUnit;
		}
	}
	SelectSetUnit(ptBest);
}

BOOL __fastcall SelectTestSelected(void)
{
	return sgfSelected;
}
void __fastcall SelectSetPetInfoValue(UNIT *ptUnit, UNIT *ptOther, DWORD dwValue)
{
	if (ptUnit && ptOther)
		RosterPetsFindInfo(ptOther->dwId)->field_08 = dwValue;
}

void __fastcall SelectSetNoSelectRect(RECT *ptRect)
{
	if (ptRect)
	{
		sgtSelectNot.left = ptRect->left;
		sgtSelectNot.top = ptRect->top;
		sgtSelectNot.right = ptRect->right;
		sgtSelectNot.bottom = ptRect->bottom;
		sgfSelectNot = TRUE;
	}
	else
		sgfSelectNot = FALSE;
}

UNIT * __fastcall SelectFindSkillTarget(DWORD hSkill, UNIT *ptSelected, DWORD *pdwX, DWORD *pdwY, BOOL fAtPosition)
{
	UNITFINDARGS tQuery;
	UNITFINDDATA tFound;

	SKILLSTXT *ptSkill;
	UNIT *ptPlayer;
	UNIT *ptFound;
	UNIT *ptUnit;
	void *pfnFind;
	DWORD dwFlags;
	DWORD dwRoom;
	int nDir, nTurn;
	int nBest, nDist;
	int nX, nY;
	int i;
	ptSkill = (SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	ptPlayer = UnitGetPlayer();
	if (ptSelected)
	{
		if (ptSelected->eType == UNIT_PLAYER && UnitIsDead(ptSelected))
			return ptSelected;
		if (!ptSkill->SelectDead && UnitIsDead(ptSelected))
		{
			SelectSetUnit(NULL);
			*pdwX = D2CommonUnitGetX(ptSelected);
			*pdwY = D2CommonUnitGetY(ptSelected);
			ptSelected = NULL;
		}
	}
	if (!ptSelected && *pdwX == D2CommonUnitGetX(ptPlayer) && *pdwY == D2CommonUnitGetY(ptPlayer))
		SkillsCalcAheadPosition(ptPlayer, (int *)pdwX, (int *)pdwY);
	if (ptSkill->SearchMonsterNear)
	{
		ptFound = ptSelected;
		if (ptSelected)
		{
			if (ptSkill->SelectDead && UnitIsDead(ptSelected))
				return ptSelected;
			*pdwX = D2CommonUnitGetX(ptSelected);
			*pdwY = D2CommonUnitGetY(ptSelected);
		}
		dwFlags = 8194;
		if (ptSkill->SelectDead)
			dwFlags = 12290;
		pfnFind = NULL;
		if (D2CommonSkillsGetNodeType(hSkill) == 90)
		{
			if (ptSelected && ptSelected->eType == UNIT_ITEM && ITEMSTestTypeBitfieldSecondBit(ptSelected->dwClassId))
				return ptSelected;
			dwFlags = 32;
			pfnFind = (void *)SelectOnSearchItem;
		}
		memset(&tQuery, 0, sizeof(tQuery));
		tQuery.dwFlags = dwFlags;
		tQuery.hExcluded = UnitGetControlUnit();
		tQuery.nDistance = 9;
		tQuery.nX = (int)*pdwX;
		tQuery.nY = (int)*pdwY;
		UnitFindsInit(0, &tFound, UnitGetControlRoom(), tQuery.nX, tQuery.nY, 9, pfnFind, &tQuery);
		tFound.dwFlags = dwFlags;
		UnitFindsFindUnits(&tFound);
		nBest = 10;
		for (i = 0; i < tFound.nNumUnits; i++)
		{
			ptUnit = tFound.phUnitsArray[i];
			nDist = UnitUtilGetDistance(ptUnit, *pdwX, *pdwY);
			if (UnitTestSelect(ptUnit, 0, 0, FALSE) && nDist < nBest)
			{
				ptFound = ptUnit;
				nBest = nDist;
			}
		}
		UnitFindsFreeArray(&tFound);
		return ptFound;
	}
	if (!ptSelected && ptSkill->SearchEnemyXY && fAtPosition)
	{
		nDir = UnitSyncPosition(ptPlayer) >> 3;
		dwRoom = UnitGetPathRoom(ptPlayer);
		for (i = 0; i < 5; i++)
		{
			nTurn = (sganSelectTurn[i] + nDir) & 7;
			nX = (int)D2CommonUnitGetX(ptPlayer) + sganSelectX[nTurn];
			nY = (int)D2CommonUnitGetY(ptPlayer) + sganSelectY[nTurn];
			if (!CollisnTestSize(dwRoom, nX, nY, 1, 384))
				continue;
			ptUnit = (UNIT *)UnitUtilFindUnitAtPoint(dwRoom, nX, nY, SelectOnSearchMonster, 1);
			if (!ptUnit || !(ptUnit->dwFlags0 & CUNITFLAG_04))
				continue;
			if (!ptSkill->TargetableOnly || UnitTestSelectEnemy(ptPlayer, ptUnit))
			{
				UnitSetTarget(ptPlayer, ptUnit);
				return ptUnit;
			}
		}
		return NULL;
	}
	if (ptSkill->SearchOpenXY)
	{ GAMECOORD tPos;
		if (ptSelected)
		{
			tPos.dwX = D2CommonUnitGetX(ptSelected);
			tPos.dwY = D2CommonUnitGetY(ptSelected);
		}
		else
		{
			tPos.dwX = *pdwX;
			tPos.dwY = *pdwY;
		}
		dwRoom = UnitGetControlRoom();
		if (!dwRoom)
			return ptSelected;
		if (!CollisnTestPoint(dwRoom, tPos.dwX, tPos.dwY, 1))
			return ptSelected;
		if (!CollisnFindSpawnPointRadius(dwRoom, &tPos, 1, 1, 0, 7))
			return ptSelected;
		*pdwX = tPos.dwX;
		*pdwY = tPos.dwY;
		return NULL; }
	return ptSelected;
}

static BOOL __fastcall SelectOnSearchItem(UNIT *ptUnit)
{
	if (ptUnit && ptUnit->eType == UNIT_ITEM && ITEMSTestTypeBitfieldSecondBit(ptUnit->dwClassId))
		return TRUE;
	return FALSE;
}

static BOOL __fastcall SelectOnSearchMonster(UNIT *ptUnit)
{
	return ptUnit->eType == UNIT_MONSTER;
}

void __fastcall SelectResetMonsterClasses(void)
{
	sgnSelectLiveMonsterClass = sgnSelectMonsterClass = 19;
}
