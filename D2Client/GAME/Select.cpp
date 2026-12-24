#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\GAME\\Select.cpp"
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
#line 60
		D2WARN(UnitTestSelect (hUnit, 0, 0, FALSE));
		if (sgfSelected && hUnit->eType == sgdwSelectType && hUnit->dwId == sgdwSelectId)
			fSame = TRUE;
	}
	if (!fSame && sgfSelected && sgdwSelectType == UNIT_ROOMTILE)
	{
		ptTile = UnitGetFromId(sgdwSelectId, UNIT_ROOMTILE);
		if (ptTile)
		{
			DungeonRoomHideWarpTiles_x4(UnitGetPathRoom_018(ptTile), ptTile->dwClassId);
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
	case UNIT_OBJECT:
		if (!UnitIsDoor_hizRaw((DWORD)hUnit) || hUnit->dwMode == 4)
			return;
		dwTick = GetTickCount();
		if (dwTick - hUnit->field_f4 > 500)
		{
			hUnit->field_f4 = dwTick;
			MsgSendCommandDword(61, sgdwSelectId);
		}
		break;
	case UNIT_ROOMTILE:
		if (!fSame)
		{
			DungeonRoomShowWarpTiles_u4y(UnitGetPathRoom_018(hUnit), hUnit->dwClassId);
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
		UnitGetPosition_ut(ptPlayer, &tPlayer);
	else
	{
		tPlayer.dwX = 0;
		tPlayer.dwY = 0;
	}
	UnitGetPosition_ut(ptUnit, &tUnit);
	UnitGetPosition_ut(ptDoor, &tDoor);
	if (((OBJECTSTXT *)UnitGetObjectClassInfoPtr_gm(ptDoor))->Orientation == 1)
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
	ptObject = (OBJECTSTXT *)UnitGetObjectClassInfoPtr_gm(ptDoor);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
		UnitGetPosition_ut(ptPlayer, &tPlayer);
	else
	{
		tPlayer.dwX = 0;
		tPlayer.dwY = 0;
	}
	UnitGetPosition_ut(ptDoor, &tDoor);
	UnitGetPosition_ut(ptUnit, &tUnit);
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

	nDX = (int)UnitGetScreenX_yb5(ptFrom) - (int)UnitGetScreenX_yb5(ptTo);
	nDY = (int)UnitGetScreenY_lew(ptFrom) - (int)UnitGetScreenY_lew(ptTo);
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
	BOOL fGo;

	if (sgfSelectHeld)
		return;
	nSplit = ScrollGetSplit();
	if (nSplit == 1)
	{
		SelectSetUnit(NULL);
		return;
	}
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	if (nY > 431)
	{
		SelectSetUnit(NULL);
		return;
	}
	if (sgfSelectNot && nX > sgtSelectNot.left && nX < sgtSelectNot.right && nY > sgtSelectNot.top && nY < sgtSelectNot.bottom)
	{
		SelectSetUnit(NULL);
		return;
	}
	if (nSplit == 160)
	{
		if (nX <= 320)
		{
			SelectSetUnit(NULL);
			return;
		}
	}
	else if (nSplit == -160 && nX > 320)
	{
		SelectSetUnit(NULL);
		return;
	}
	if (D2GfxGetPerspective())
	{
		nY += nY / -40;
		nX += (40 - nY / 4) * (nX - 320) / 320;
	}
	nX += ScrollGetOffsetX();
	nY += ScrollGetOffsetY();
	ptSelected = SelectFindSelectedUnit();
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	dwRoom = UnitGetPathRoom_018(ptPlayer);
	if (!dwRoom)
		return;
	if (sgdwPlayerRoom != dwRoom)
		sgf101348dc = TRUE;
	sgdwPlayerRoom = dwRoom;
	nPlayerX = (int)UnitGetX_ypi(ptPlayer);
	nPlayerY = (int)UnitGetY_a1(ptPlayer);
	DungeonCalcSubtileToScreen_fs(&nPlayerX, &nPlayerY);
	ptBest = NULL;
	DungeonRoomGetNear_tm2(dwRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		ptPrev = NULL;
		fGo = TRUE;
		nCount = 0;
		for (ptUnit = pptNear[i]->ptUnitFirst; ptUnit && fGo; ptUnit = ptUnit->ptRoomNext)
		{
			eType = ptUnit->eType;
			if (eType == UNIT_MISSILE)
				continue;
			if (ptPrev == ptUnit)
			{
				fGo = FALSE;
				continue;
			}
			ptPrev = ptUnit;
			if (nCount >= 128)
			{
				fGo = FALSE;
				continue;
			}
			nCount++;
			if (ptUnit == UnitGetControlUnit())
				continue;
			if (ptUnit->eType == UNIT_ROOMTILE && UnitTestPointOnWarpTile(ptUnit, nPlayerX, nPlayerY) && UnitTestPointOnWarpTile(ptUnit, nX, nY) && UnitTestModeGroup_un(ptPlayer) && GameGetLeftButtonDown())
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
			else if (eType == UNIT_MONSTER && MonsterUnitTestFieldC_z(ptUnit))
				nRankUnit = -8;
			if (eBest == UNIT_MONSTER && MonsterUnitTestFieldC_z(ptBest))
				nRankBest = -8;
			if (eType != UNIT_OBJECT)
			{
				if (eBest == UNIT_OBJECT)
					goto door;
			}
			else if (eBest != UNIT_OBJECT)
			{
				if (UnitIsDoor_hizRaw((DWORD)ptUnit))
				{
					if (SelectDoorHidesUnit(ptBest, ptUnit) && nRankBest < nRankUnit)
						ptBest = ptUnit;
					continue;
				}
				if (nRankBest < nRankUnit)
					ptBest = ptUnit;
				continue;
			}
			if (nRankUnit == nRankBest)
			{
				if (SelectScreenDistance(ptPlayer, ptUnit) < SelectScreenDistance(ptPlayer, ptBest))
					ptBest = ptUnit;
			}
			else if (nRankBest < nRankUnit)
				ptBest = ptUnit;
			continue;
door:
			if (UnitIsDoor_hizRaw((DWORD)ptBest))
			{
				if (SelectDoorLetsUnitBeforeIt(ptUnit, ptBest))
					ptBest = ptUnit;
				continue;
			}
			if (nRankBest < nRankUnit)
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
	ptSkill = (SKILLSTXT *)SkillsGetNodeTypeRecord_xx3(hSkill);
	ptPlayer = UnitGetPlayer();
	if (ptSelected)
	{
		if (ptSelected->eType == UNIT_PLAYER && UnitIsDead(ptSelected))
			return ptSelected;
		if (!ptSkill->SelectDead && UnitIsDead(ptSelected))
		{
			SelectSetUnit(NULL);
			*pdwX = UnitGetX_ypi(ptSelected);
			*pdwY = UnitGetY_a1(ptSelected);
			ptSelected = NULL;
		}
	}
	if (!ptSelected && *pdwX == UnitGetX_ypi(ptPlayer) && *pdwY == UnitGetY_a1(ptPlayer))
		SkillsCalcAheadPosition(ptPlayer, (int *)pdwX, (int *)pdwY);
	if (ptSkill->SearchMonsterNear)
	{
		ptFound = ptSelected;
		if (ptSelected)
		{
			if (ptSkill->SelectDead && UnitIsDead(ptSelected))
				return ptSelected;
			*pdwX = UnitGetX_ypi(ptSelected);
			*pdwY = UnitGetY_a1(ptSelected);
		}
		dwFlags = 8194;
		if (ptSkill->SelectDead)
			dwFlags = 12290;
		pfnFind = NULL;
		if (SkillsGetNodeType_6k(hSkill) == 90)
		{
			if (ptSelected && ptSelected->eType == UNIT_ITEM && ITEMSTestTypeBitfieldSecondBit_qff(ptSelected->dwClassId))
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
		UnitFindsInit_vq0(0, &tFound, UnitGetControlRoom(), tQuery.nX, tQuery.nY, 9, pfnFind, &tQuery);
		tFound.dwFlags = dwFlags;
		UnitFindsFindUnits_wj(&tFound);
		nBest = 10;
		for (i = 0; i < tFound.nNumUnits; i++)
		{
			ptUnit = tFound.phUnitsArray[i];
			nDist = UnitUtilGetDistance_73(ptUnit, *pdwX, *pdwY);
			if (UnitTestSelect(ptUnit, 0, 0, FALSE) && nDist < nBest)
			{
				ptFound = ptUnit;
				nBest = nDist;
			}
		}
		UnitFindsFreeArray_88d(&tFound);
		return ptFound;
	}
	if (!ptSelected && ptSkill->SearchEnemyXY && fAtPosition)
	{
		nDir = UnitSyncPosition_1xt(ptPlayer) >> 3;
		dwRoom = UnitGetPathRoom_018(ptPlayer);
		for (i = 0; i < 5; i++)
		{
			nTurn = (sganSelectTurn[i] + nDir) & 7;
			nX = (int)UnitGetX_ypi(ptPlayer) + sganSelectX[nTurn];
			nY = (int)UnitGetY_a1(ptPlayer) + sganSelectY[nTurn];
			if (!CollisnTestSize_n0h(dwRoom, nX, nY, 1, 384))
				continue;
			ptUnit = (UNIT *)UnitUtilFindUnitAtPoint_hw(dwRoom, nX, nY, SelectOnSearchMonster, 1);
			if (!ptUnit || !(ptUnit->dwFlags0 & CUNITFLAG_04))
				continue;
			if (!ptSkill->TargetableOnly || UnitTestSelectEnemy(ptPlayer, ptUnit))
			{
				UnitSetTarget_xc(ptPlayer, ptUnit);
				return ptUnit;
			}
		}
		return NULL;
	}
	if (ptSkill->SearchOpenXY)
	{ GAMECOORD tPos;
		if (ptSelected)
		{
			tPos.dwX = UnitGetX_ypi(ptSelected);
			tPos.dwY = UnitGetY_a1(ptSelected);
		}
		else
		{
			tPos.dwX = *pdwX;
			tPos.dwY = *pdwY;
		}
		dwRoom = UnitGetControlRoom();
		if (!dwRoom)
			return ptSelected;
		if (!CollisnTestPoint_gu6(dwRoom, tPos.dwX, tPos.dwY, 1))
			return ptSelected;
		if (!CollisnFindSpawnPointRadius_0o(dwRoom, &tPos, 1, 1, 0, 7))
			return ptSelected;
		*pdwX = tPos.dwX;
		*pdwY = tPos.dwY;
		return NULL; }
	return ptSelected;
}

static BOOL __fastcall SelectOnSearchItem(UNIT *ptUnit)
{
	if (ptUnit && ptUnit->eType == UNIT_ITEM && ITEMSTestTypeBitfieldSecondBit_qff(ptUnit->dwClassId))
		return TRUE;
	return FALSE;
}

static BOOL __fastcall SelectOnSearchMonster(UNIT *ptUnit)
{
	return ptUnit->eType == UNIT_MONSTER;
}
