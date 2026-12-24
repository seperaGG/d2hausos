#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UNIT\\UnitMode.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "../D2Macros.h"

#define UNITMODE_ABS(n)	((n) < 0 ? -(n) : (n))

void __fastcall UnitModeSnapToSquare(UNIT *ptUnit);
DWORD __fastcall UnitModeFindPathToPoint(UNIT *ptUnit, DWORD dwX, DWORD dwY);
void __fastcall UnitModeWalkToPoint(UNIT *hUnit, int nX, int nY);
DWORD __fastcall UnitModeFindPathToUnit(UNIT *ptUnit, DWORD eTOU, DWORD dwId);
BOOL __fastcall UnitModeUpdateWalkStep(UNIT *hUnit);
void __fastcall UnitModeSendActionOnUnit(WORD wTOU, DWORD dwId);
void __fastcall UnitModeSendCommandMessage(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5);
void __fastcall UnitModeApplyCommand(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5);
BOOL __fastcall UnitModeDispatchByType(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs, DWORD dwForce);

void __fastcall UnitModeRemoveStaleTarget(UNIT *hUnit)
{
	PATH *hPath;
	DWORD eTOU;
	DWORD dwId;
	UNIT *ptTarget;

#line 37
	D2ASSERT(hUnit);
	hPath = hUnit->ptPath;
#line 41
	D2ASSERT(hPath);
	if (PathGetTarget_kx6(hPath))
	{
		PathGetTargetSnapshot_87(hPath, &eTOU, &dwId);
		ptTarget = UnitGetFromId(dwId, eTOU);
		if ((DWORD)ptTarget != PathGetTarget_kx6(hPath))
			PathSetTarget_ec(hPath, 0);
	}
}

void __fastcall UnitModeSnapToSquare(UNIT *ptUnit)
{
	StepSnapToSquare_hkk(ptUnit->ptPath);
}

DWORD __fastcall UnitModeFindPathToPoint(UNIT *ptUnit, DWORD dwX, DWORD dwY)
{
	PATH *hPath = ptUnit->ptPath;

	PathSetTargetCoord_gx(hPath, dwX, dwY);
	return PathCompute_34d(hPath, ptUnit);
}

void __fastcall UnitModeApplyServerPosition(UNIT *ptUnit, DWORD dwServerX, DWORD dwServerY, DWORD dwToleranceKind, DWORD dwTargetX, DWORD dwTargetY)
{
	int nX = (int)dwServerX;
	int nY = (int)dwServerY;
	DWORD hRoom;
	DWORD hNewRoom;
	BOOL fFar;
	int nUnitX;
	int nUnitY;
	int nLimit;
	int nDelta;
	int nDist;
	DWORD dwUnitA;
	DWORD dwUnitB;

	if (!nX || !nY)
		return;
	if (UnitIsDead(ptUnit))
		return;
	ptUnit->dwServerX = nX;
	ptUnit->dwServerY = nY;
	hRoom = UnitGetPathRoom_018(ptUnit);
	fFar = FALSE;
	nUnitX = UnitGetX_ypi(ptUnit);
	nUnitY = UnitGetY_a1(ptUnit);
	switch (dwToleranceKind)
	{
	case 1:
		nLimit = 10;
		break;
	case 2:
		nLimit = 0;
		break;
	default:
	{
			if (ptUnit == UnitGetPlayer())
			{
				switch (ptUnit->dwMode)
				{
				case 1:
					nLimit = 3;
					break;
				case 3:
					nLimit = 7;
					break;
				default:
					nLimit = 5;
					break;
				}
				nLimit += (GameGetPing() + 50) >> 7;
			}
			else
			{
				nLimit = 15;
				if (ptUnit->eType == UNIT_MONSTER)
				{
					switch (ptUnit->dwMode)
					{
					case 3:
					case 4:
					case 5:
						nLimit = 5;
						break;
					case 6:
					case 7:
					case 8:
					case 9:
					case 10:
					case 11:
						nLimit = 7;
						break;
					}
				}
			}

	}
		break;
	}
	nDelta = nX - nUnitX;
	if (UNITMODE_ABS(nDelta) > nLimit)
		fFar = TRUE;
	nDelta = nY - nUnitY;
	if (UNITMODE_ABS(nDelta) > nLimit)
		fFar = TRUE;
	if (fFar)
	{
		if (!dwToleranceKind && (int)dwTargetX > 0)
		{
			nDist = PathDistanceSquared_bh7(nUnitX, nUnitY, nX, nY);
			if (nDist < 100 && PathDistanceSquared_bh7(nUnitX, nUnitY, dwTargetX, dwTargetY) < nDist)
				fFar = FALSE;
		}
	}
	if (!fFar)
	{ int nConvX; int nConvY;
		dwUnitA = UnitGetScreenX_yb5(ptUnit);
		dwUnitB = UnitGetScreenY_lew(ptUnit);
		nConvX = nX;
		nConvY = nY;
		DungeonCalcSubtileToScreen_fs(&nConvX, &nConvY);
		if (nX == nUnitX)
			return;
		if (nY == nUnitY)
			return;
		if (GFXUTILUnitTestCelOnScreen(ptUnit, dwUnitA, dwUnitB))
			return;
		if (GFXUTILUnitTestCelOnScreen(ptUnit, nConvX, nConvY))
			return;
	}
	hNewRoom = (DWORD)DungeonFindRoomGame_pr(hRoom, nX, nY);
	if (!hNewRoom)
	{
		hNewRoom = (DWORD)DungeonActFindRoomByPoint_1a(ghAct, nX, nY);
		if (!hNewRoom)
			return;
	}
	if (ptUnit == UnitGetPlayer())
	{
		nUnitY = UnitGetY_a1(ptUnit);
		MsgSendCommandTwoWords(95, UnitGetX_ypi(ptUnit), nUnitY);
		return;
	}
	if (ptUnit->eType == UNIT_PLAYER)
		PlayerTeleportToPoint(ptUnit, hNewRoom, nX, nY);
	else
		StepTeleportUnitForceRecalc_tw(ptUnit->ptPath, ptUnit, hNewRoom, nX, nY);
}

void __fastcall UnitModeWalkToPoint(UNIT *hUnit, int nX, int nY)
{
	UNITMODEARGS tArgs;
	BOOL fFar = FALSE;
	BOOL fMove;
	int nDelta;
	DWORD dwMode;

	nDelta = nX - (int)UnitGetX_ypi(hUnit);
	if (nDelta < 0)
		nDelta = -nDelta;
	if (nDelta > 1)
		fFar = TRUE;
	nDelta = nY - (int)UnitGetY_a1(hUnit);
	if (nDelta < 0)
		nDelta = -nDelta;
	fMove = nDelta > 1 || fFar;
	if (fMove)
	{
		tArgs.field_00 = nX;
		tArgs.field_04 = nY;
		dwMode = 1;
		switch (hUnit->eType)
		{
		case UNIT_PLAYER:
			if (hUnit != UnitGetControlUnit())
				dwMode = 23;
			break;
		case UNIT_MONSTER:
			tArgs.field_0c = 1;
			break;
		}
		tArgs.field_10 = 100;
		tArgs.field_14 = 15;
		switch (hUnit->eType)
		{
		case UNIT_PLAYER:
			PlayerOnMode(dwMode, hUnit, &tArgs, 0);
			break;
		case UNIT_MONSTER:
			MonsterOnMode(dwMode, hUnit, &tArgs);
			break;
		case UNIT_OBJECT:
			ObjectOnMode(dwMode, hUnit, &tArgs);
			break;
		case UNIT_ITEM:
			ItemOnMode(dwMode, hUnit, tArgs.field_00, tArgs.field_04);
			break;
		}
		return;
	}
#line 335
	D2ASSERT(hUnit);
	PathSetMoving_cdc(hUnit->ptPath, 0);
}

DWORD __fastcall UnitModeFindPathToUnit(UNIT *ptUnit, DWORD eTOU, DWORD dwId)
{
	PATH *hPath = ptUnit->ptPath;
	UNIT *ptTarget;

	ptTarget = UnitGetFromId(dwId, eTOU);
	PathSetTarget_ec(hPath, ptTarget);
	if (!ptTarget)
		return 0;
	return PathCompute_34d(hPath, ptUnit);
}

BOOL __fastcall UnitModeUpdateWalkStep(UNIT *hUnit)
{
	UnitModeRemoveStaleTarget(hUnit);
	if (StatsGetState_yq(hUnit, 13))
		SkillsSorUpdateBlaze(hUnit);
	if (StatsGetState_yq(hUnit, 22))
		SkillsMonUpdateSpiderLay(hUnit);
	return !StepUnitWalk_4qf(hUnit, GameGetWalkStepArg());
}

void __fastcall UnitModeUpdate(UNIT *ptUnit)
{
	BOOL fClientId;
	DWORD dwId;
	DWORD eTOU;
	UNIT *ptFound;

	if (UnitGetPlayer() != ptUnit && (ptUnit->dwFlags0 & 8388608))
	{
		if (ptUnit->dwFlags & 32)
			MsgSendCommandTwoDwords(75, ptUnit->eType, ptUnit->dwId);
		if (ptUnit->dwFlags0 & CUNITFLAG_CLIENTID)
			UnitDestroyClientById(ptUnit->dwId, ptUnit->eType);
		return;
	}
	StatsUnitExpireLists_47z(ptUnit, 0);
	ParticleUpdate(ptUnit);
	fClientId = (ptUnit->dwFlags0 >> 21) & 1;
	dwId = ptUnit->dwId;
	eTOU = ptUnit->eType;
	GfxUnitUpdateOverlays(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		PlayerUpdate(ptUnit);
		break;
	case UNIT_MONSTER:
		MonsterUpdate(ptUnit);
		break;
	case UNIT_OBJECT:
		ObjectUpdate(ptUnit);
		break;
	case UNIT_MISSILE:
		MissileUpdate(ptUnit);
		break;
	case UNIT_ITEM:
		ItemUpdate(ptUnit);
		break;
	}
	if (fClientId)
		ptFound = UnitGetFromClientId(dwId, eTOU);
	else
		ptFound = UnitGetFromId(dwId, eTOU);
	if (ptFound)
		SCmdProcessUnitPackets(ptFound);
}

void __fastcall UnitModeSendActionOnUnit(WORD wTOU, DWORD dwId)
{
	UNITMODEARGS tArgs;
	UNIT *hControlUnit;
	UNIT *ptUnit;
	DWORD hItem;
	DWORD dwTick;
	int nY;

	hControlUnit = UnitGetPlayer();
	ptUnit = UnitGetFromId(dwId, wTOU);
	if (!ptUnit)
		return;
	switch (wTOU)
	{
	case UNIT_OBJECT:
		PathSetTarget_ec(hControlUnit->ptPath, 0);
		if (!(ptUnit->dwFlags0 & CUNITFLAG_04))
			break;
		nY = UnitGetY_a1(ptUnit);
		UnitPathSetExtra_0ak(hControlUnit, UnitGetX_ypi(ptUnit), nY);
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.field_00 = SkillsGetNodeType_6k(SkillsFindByKey_ij(hControlUnit, 1));
		if (ptUnit->dwClassId == 404)
		{
			if (ptUnit->dwMode == 0)
			{
				hItem = INVENTORYFindEquippedMatch_6q(hControlUnit->ptInventory);
				if (!hItem || ITEMSGetTypeCode_w3(hItem) != 540173937)
				{
					UnitSndPlayPlayerEvent(hControlUnit, 18);
					return;
				}
				tArgs.field_00 = SkillsGetNodeType_6k(SkillsFindByKey_ij(hControlUnit, 0));
			}
		}
		else if (ptUnit->dwClassId == 376)
		{
			if (ptUnit->dwMode == 0)
			{
				MsgSendCommandTwoDwords(19, UNIT_OBJECT, dwId);
				return;
			}
			if (ptUnit->dwMode == 2)
			{
				hItem = INVENTORYFindEquippedMatch_6q(hControlUnit->ptInventory);
				if (!hItem || ITEMSGetTypeCode_w3(hItem) != 543712872)
				{
					UnitSndPlayPlayerEvent(hControlUnit, 18);
					return;
				}
				tArgs.field_00 = SkillsGetNodeType_6k(SkillsFindByKey_ij(hControlUnit, 0));
			}
		}
		tArgs.field_0c = dwId;
		tArgs.field_04 = 0;
		tArgs.field_08 = 2;
		SkillsOnModeStartAtUnit(hControlUnit, &tArgs);
		break;
	case UNIT_MISSILE:
		break;
	case UNIT_MONSTER:
		dwTick = GetTickCount();
		if (dwTick - ptUnit->field_f4 < 200)
			return;
		ptUnit->field_f4 = dwTick;
		break;
	case UNIT_PLAYER:
		nY = UnitGetY_a1(ptUnit);
		UnitPathSetExtra_0ak(hControlUnit, UnitGetX_ypi(ptUnit), nY);
		break;
	case UNIT_ITEM:
		MsgSendCommandThreeDwords(22, 4, dwId, UIGetState(1) & 255);
		return;
	}
	MsgSendCommandTwoDwords(19, wTOU, dwId);
}

void __fastcall UnitModeSendCommandMessage(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5)
{
	if (dwCmd == 19)
		return;
	switch (dwCmd)
	{
	case 1:
	case 3:
		MsgSendCommandTwoWords((BYTE)dwCmd, dwArg3, dwArg4);
		break;
	case 2:
	case 4:
	case 6:
	case 7:
	case 9:
	case 10:
	case 13:
	case 14:
	case 16:
	case 17:
		MsgSendCommandTwoDwords((BYTE)dwCmd, dwArg3, dwArg4);
		break;
	default:
		MsgSendCommandTwoWords((BYTE)dwCmd, dwArg3, dwArg4);
		break;
	}
}

void __fastcall UnitModeApplyCommand(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5)
{
	UNITMODEARGS tArgs;
	DWORD hSkill;
	DWORD dwMode;
	UNIT *ptItem;

	hSkill = UnitGetSkillThirdCached_ej(ptUnit);
	if (hSkill && !((SKILLSTXT *)DataTblsGetSkill_1br(SkillsGetNodeType_6k(hSkill)))->Interrupt)
		return;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.field_00 = dwArg3;
	tArgs.field_04 = dwArg4;
	switch (dwCmd)
	{
	case 1:
		dwMode = 1;
		break;
	case 2:
		dwMode = 0;
		break;
	case 3:
		dwMode = 23;
		break;
	case 4:
		dwMode = 24;
		break;
	case 19:
		if (dwArg3 == UNIT_ITEM)
		{
			ptItem = UnitGetFromId(dwArg4, UNIT_ITEM);
			if (ptItem && ptItem->eType == UNIT_ITEM && !(ptItem->dwFlags0 & CUNITFLAG_02))
				return;
		}
		dwMode = 2;
		break;
	case 5:
	case 8:
		hSkill = UnitGetLeftSkill_y5(ptUnit);
		hSkill = SkillsGetNodeType_6k(hSkill);
		tArgs.field_04 = 0;
		tArgs.field_08 = dwArg3;
		tArgs.field_00 = hSkill;
		tArgs.field_0c = dwArg4;
		dwMode = 21;
		break;
	case 6:
	case 7:
	case 9:
	case 10:
		hSkill = UnitGetLeftSkill_y5(ptUnit);
		hSkill = SkillsGetNodeType_6k(hSkill);
		tArgs.field_04 = 0;
		tArgs.field_08 = dwArg3;
		tArgs.field_00 = hSkill;
		tArgs.field_0c = dwArg4;
		dwMode = 22;
		break;
	case 12:
	case 15:
		hSkill = UnitGetRightSkill_djr(ptUnit);
		hSkill = SkillsGetNodeType_6k(hSkill);
		tArgs.field_04 = 0;
		tArgs.field_08 = dwArg3;
		tArgs.field_00 = hSkill;
		tArgs.field_0c = dwArg4;
		dwMode = 21;
		break;
	case 13:
	case 14:
	case 16:
	case 17:
		hSkill = UnitGetRightSkill_djr(ptUnit);
		hSkill = SkillsGetNodeType_6k(hSkill);
		tArgs.field_04 = 0;
		tArgs.field_08 = dwArg3;
		tArgs.field_00 = hSkill;
		tArgs.field_0c = dwArg4;
		dwMode = 22;
		break;
	default:
#line 802
		D2ASSERT(0);
	}
	if ((dwMode == 1 || dwMode == 23) && ptUnit->nKeptCmd == 19)
		return;
	if (UnitModeDispatchByType(dwMode, ptUnit, &tArgs, 0))
		UnitModeSendCommandMessage(dwCmd, ptUnit, dwArg3, dwArg4, dwUnused5);
	ptUnit->dwKeptCmdPending = 0;
	ptUnit->nKeptCmd = 0;
	ptUnit->dwKeptTargetType = 0;
	ptUnit->dwKeptTargetId = 0;
}

BOOL __fastcall UnitModeDispatchByType(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs, DWORD dwForce)
{
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		return PlayerOnMode(dwMode, ptUnit, ptArgs, dwForce);
	case UNIT_MONSTER:
		MonsterOnMode(dwMode, ptUnit, ptArgs);
		break;
	case UNIT_OBJECT:
		ObjectOnMode(dwMode, ptUnit, ptArgs);
		return TRUE;
	case UNIT_ITEM:
		ItemOnMode(dwMode, ptUnit, ptArgs->field_00, ptArgs->field_04);
		return TRUE;
	}
	return TRUE;
}

void __fastcall UnitModeRunKeptCommand(UNIT *ptUnit)
{
	DWORD dwCmd;
	DWORD eTOU;
	DWORD dwId;
	UNIT *ptTarget;
	DWORD hSkill;
	BOOL fBreak;

	if (!ptUnit->dwKeptCmdPending)
		return;
	dwCmd = ptUnit->nKeptCmd;
	dwId = ptUnit->dwKeptTargetId;
	eTOU = ptUnit->dwKeptTargetType;
	ptTarget = UnitGetFromId(dwId, eTOU);
	ptUnit->dwKeptCmdPending = 0;
	ptUnit->nKeptCmd = 0;
	ptUnit->dwKeptTargetType = 0;
	ptUnit->dwKeptTargetId = 0;
	if (dwCmd == 19 && eTOU == 5)
		GameSetTileClickWaitTick(GameGetTickNow() + 500);
	if (!ptTarget || !dwCmd)
		return;
	switch (eTOU)
	{
	default:
		if (!(ptTarget->dwFlags0 & CUNITFLAG_02))
		{
			SelectSetUnitHeld(0);
			return;
		}
		break;
	case UNIT_MONSTER:
		{
			DWORD dwOut1;
			DWORD dwOut2;

			if (UnitIsDead(ptTarget))
			{
				hSkill = 0;
				switch (dwCmd)
				{
				case 5: case 6: case 7: case 8: case 9: case 10: case 11:
					hSkill = UnitGetLeftSkill_y5(ptUnit);
					break;
				case 12: case 13: case 14: case 15: case 16: case 17: case 18:
					hSkill = UnitGetRightSkill_djr(ptUnit);
					break;
				}
				if (hSkill && ((SKILLSTXT *)DataTblsGetSkill_1br(SkillsGetNodeType_6k(hSkill)))->SelectDead)
					break;
				SelectSetUnitHeld(0);
				return;
			}
			if (!(ptTarget->dwFlags0 & CUNITFLAG_02))
			{
				SelectSetUnitHeld(0);
				return;
			}
			hSkill = 0;
			if (dwCmd != 6)
			{
				if (dwCmd == 13)
					hSkill = UnitGetRightSkill_djr(ptUnit);
			}
			else
				hSkill = UnitGetLeftSkill_y5(ptUnit);
			fBreak = FALSE;
			if (hSkill && SkillsGetNodeType_6k(hSkill) == 41)
			{
				if (!PlayerTestSkillInReach(hSkill, ptTarget, &dwOut1, &dwOut2))
					fBreak = TRUE;
			}
			else if (UnitTestPositionClear_la(ptUnit, ptTarget, UnitGetThreeIfInModeGroup_h7(ptTarget)))
				break;
			if (fBreak)
				break;
			if (GameClickFlags() & 8) UnitModeApplyCommand(4, ptUnit, 1, dwId, 0); else UnitModeApplyCommand(2, ptUnit, 1, dwId, 0);
			UnitSndSetKeptCommand(dwCmd, ptUnit, 1, dwId);
			return;
		}
	case UNIT_PLAYER:
		{
			DWORD dwOut1;
			DWORD dwOut2;

			if (UnitIsDead(ptTarget))
			{
				if (RosterTestSelfOrLootAllowed(ptUnit->dwId, dwId))
					UnitModeApplyCommand(dwCmd, ptUnit, 0, dwId, 0);
				else
					SelectSetUnitHeld(0);
				return;
			}
			if (!(ptTarget->dwFlags0 & CUNITFLAG_02))
			{
				SelectSetUnitHeld(0);
				return;
			}
			hSkill = 0;
			if (dwCmd != 6)
			{
				if (dwCmd == 13)
					hSkill = UnitGetRightSkill_djr(ptUnit);
			}
			else
				hSkill = UnitGetLeftSkill_y5(ptUnit);
			fBreak = FALSE;
			if (hSkill && SkillsGetNodeType_6k(hSkill) == 41)
			{
				if (!PlayerTestSkillInReach(hSkill, ptTarget, &dwOut1, &dwOut2))
					fBreak = TRUE;
			}
			else if (UnitTestPositionClear_la(ptUnit, ptTarget, UnitGetThreeIfInModeGroup_h7(ptTarget)))
				fBreak = TRUE;
			if (!fBreak)
			{
				if (GameClickFlags() & 8) UnitModeApplyCommand(4, ptUnit, 0, dwId, 0); else UnitModeApplyCommand(2, ptUnit, 0, dwId, 0);
				ptUnit->dwKeptTargetId = dwId;
				ptUnit->dwKeptCmdPending = 0;
				ptUnit->nKeptCmd = dwCmd;
				ptUnit->dwKeptTargetType = 0;
				return;
			}
			break;
		}
	}
	UnitModeApplyCommand(dwCmd, ptUnit, eTOU, dwId, 0);
}
