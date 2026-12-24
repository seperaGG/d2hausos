#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\Player.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "D2Macros.h"

static BOOL sgfInTown;
static PLAYERHEADER sgtHeader101458e0 = { 0 };
static PLAYERHEADER sgtHeader10145968 = { 0 };
static DWORD sgdwFrame101459f0 = 0;
static BOOL sgfPlayerButtonDown = 0;
static DWORD sgdwButtonDownKind = 0;
static BOOL __fastcall PlayerValidateSkill(UNIT *hUnit, DWORD *phSkill);
static void __fastcall PlayerOnLeftButtonUp(PLAYERMOUSE *ptMouse);
static void __fastcall PlayerUseMouseSkill(PLAYERMOUSE *ptMouse);
static void __fastcall PlayerSendSkillCommand(PLAYERMOUSE *ptMouse, DWORD dwOnUnit);
static void __fastcall PlayerCalcStepTowardPlayer(UNIT *ptUnit, GAMECOORD *ptPos);
static void __fastcall PlayerUseMouseSkillOnUnit(PLAYERMOUSE *ptMouse, DWORD eTOU, DWORD dwId);
static void __fastcall PlayerInteractWithSelected(PLAYERMOUSE *ptMouse, DWORD eTOU, DWORD dwId);
static BOOL __fastcall PlayerUpdateButtonKept(PLAYERMOUSE *ptMouse);
static DWORD __fastcall PlayerOnRightButtonUp(PLAYERMOUSE *ptMouse);
DWORD __fastcall PlayerOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs, DWORD dwForce);

#define PLAYER_ABS(n)	((n) >= 0 ? (n) : (int)(0u - (DWORD)(n)))

static struct
{
	PLRMODEINFO sgatPlrModeInfo[20];
	int sganStatusSnd[9];
	int sgNumSnds[1];
} sgtPlayerData =
{
	{
		{ 0, 2, 0 },
		{ 0, 0, 0 },
		{ 1, 0, 1 },
		{ 1, 0, 1 },
		{ 0, 1, 2 },
		{ 0, 0, 0 },
		{ 1, 0, 1 },
		{ 2, 1, 3 },
		{ 2, 1, 3 },
		{ 0, 1, 2 },
		{ 2, 1, 3 },
		{ 2, 1, 3 },
		{ 2, 1, 3 },
		{ 0, 1, 2 },
		{ 2, 1, 3 },
		{ 2, 1, 3 },
		{ 2, 1, 3 },
		{ 0, 2, 0 },
		{ 2, 1, 3 },
		{ 1, 3, 1 },
	},
	{
		0,
		20,
		18,
		18,
		18,
		0,
		0,
		0,
		0,
	},
	{
		9,
	},
};

static inline void PlayerTellNear(void)
{
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	DWORD hRoom;
	UNIT *ptOther;
	DWORD i;

	if (!UnitGetControlUnit())
		return;
	hRoom = UnitGetControlRoom();
	if (!hRoom)
		return;
	D2CommonDungeonRoomGetNear(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		for (ptOther = pptNear[i]->ptUnitFirst; ptOther; ptOther = ptOther->ptRoomNext)
		{
			if (ptOther->eType == UNIT_MONSTER && StatsGetState(ptOther, 63))
				GfxUnitLoadSet(ptOther, 0);
		}
	}
}

static inline void PlayerTellRoom(UNIT *ptUnit)
{
	DWORD dwX;
	DWORD dwY;
	DWORD hRoom;
	DWORD dwValue;

	if (ptUnit != UnitGetPlayer())
		return;
	dwX = D2CommonUnitGetX(ptUnit);
	dwY = D2CommonUnitGetY(ptUnit);
	hRoom = UnitGetPathRoom(ptUnit);
	dwValue = UnitGetRoomChanged(ptUnit);
	DungeonRoomUpdateDoors(hRoom, dwX, dwY, dwValue);
}

void __fastcall PlayerCreate(UNIT *ptUnit, DWORD hRoom, int nX, int nY)
{
	UNIT *ptPlayer;
	DWORD dwLight;
	PATH *hPath;

	CritterAddPlayer(ptUnit);
	PathCreate(0, hRoom, nX, nY, ptUnit, 1);
	if (!ptUnit->ptInventory)
		ptUnit->ptInventory = INVENTORYCreate(0, ptUnit->dwId, ptUnit->eType, ptUnit->dwClassId, 0);
	ptUnit->field_c8 = (SKILLHEAD *)SkillsAllocNode(0);
	SkillsRebuildCaches(ptUnit);
	StatsUnitAllocStats(ptUnit, 0);
	StatsUnitSetValue(ptUnit, 68, 100);
	StatsUnitSetValue(ptUnit, 67, 100);
	StatsUnitSetValue(ptUnit, 69, 100);
	sgfInTown = DungeonRoomIsTown(hRoom);
	UnitSetMode(ptUnit, 5);
	ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_20) | 14;
	if (ptUnit->dwMode == 17 || ptUnit->dwMode == 0)
	{
		PathClearCollisionByType(ptUnit, TRUE);
		PathSetCollisionPatternByUnit(ptUnit, 5);
		PathSetCollisionMask(ptUnit->ptPath, 32768);
	}
	ptPlayer = UnitGetPlayer();
	if (!DungeonRoomIsNone(hRoom))
	{
		if (ptPlayer && ptUnit != ptPlayer)
			dwLight = (DWORD)DLightMapCreateLight(ptUnit, 1, 13, 255, 255, 255, 255);
		else
			dwLight = (DWORD)DLightMapCreateLight(ptUnit, 0, 13, 255, 255, 255, 255);
		if (dwLight)
		{
			ptUnit->field_84 = dwLight;
			UnitSetLightRadius(ptUnit, DLightMapGetRadius((LIGHT *)dwLight));
		}
	}
	UnitCreatePlrInfo(ptUnit);
	if (ptUnit != ptPlayer)
	{
		BYTE bDir;

		hPath = ptUnit->ptPath;
		bDir = (BYTE)SeedRand(&ptUnit->tSeed, 64);
		PathSetFacingImmediate(hPath, bDir);
	}
	PlayerTellNear();
}

void __fastcall PlayerDestroy(UNIT *ptUnit)
{
	CritterRemovePlayer(ptUnit);
	GfxDestroyUnitInfo(ptUnit);
	if (ghAct)
	{
		PathClearIfExists(ptUnit);
		UnitRoomRemoveUnit(ptUnit);
	}
	PathFreePool(0, ptUnit->ptPath);
	UnitDestroyInventoryItems(ptUnit, 0);
	INVENTORYDestroy(ptUnit->ptInventory);
	ptUnit->ptInventory = 0;
	StatsUnitFreeStats(ptUnit);
	SkillsFreeList(ptUnit);
	UnitDestroyLight(ptUnit);
	if (ptUnit == UnitGetPlayer())
		UnitChangeControlUnit(NULL);
	UnitFreePlrInfo(0, ptUnit);
	PlayerTellNear();
}

void __fastcall QuestsFXOnPlayerRoomChange(DWORD hRoom);

void __fastcall PlayerUpdate(UNIT *ptUnit)
{
	UNITMODEARGS tArgs;

	BOOL fDone;
	PATH *hPath;
	DWORD hSkill;
	DWORD dwFlags;
	BOOL fMore;
	DWORD dwFrame;
	int nEnd;
	DWORD dwEnd;
	DWORD hRoom;
	DWORD dwLevel;
	DWORD dwBits;
	BOOL fTown;
	UNIT *ptTarget;

	fDone = FALSE;
	hPath = ptUnit->ptPath;
	if (sgtPlayerData.sgatPlrModeInfo[ptUnit->dwMode].dwMoveType == 1)
	{
		fDone = UnitModeUpdateWalkStep(ptUnit);
		PlayerTellRoom(ptUnit);
		UnitSndUpdateFootsteps(ptUnit);
	}
	if (sgtPlayerData.sgatPlrModeInfo[ptUnit->dwMode].dwMoveType == 2)
	{
		hSkill = UnitGetSkillThirdCached(ptUnit);
		if (hSkill)
		{
			dwFlags = SkillsGetNodeFlags(hSkill);
			fMore = TRUE;
			if (dwFlags & 1)
			{
				if (UnitModeUpdateWalkStep(ptUnit))
				{
					SkillsSetNodeFlags(hSkill, dwFlags | 2);
					SkillsOnSelectedSkillUse(ptUnit);
					fMore = FALSE;
				}
				PlayerTellRoom(ptUnit);
			}
			dwFrame = ptUnit->bAnimEvent;
			if (fMore && !(ptUnit->dwFlags0 & 64) && (dwFrame == 1 || dwFrame == 2 || dwFrame == 3))
				SkillsOnSelectedSkillUse(ptUnit);
		}
	}
	switch (sgtPlayerData.sgatPlrModeInfo[ptUnit->dwMode].dwAnimType)
	{
	case 0:
		UnitStepAnimState(ptUnit);
		break;
	case 1:
		if (!UnitTestAnimComplete(ptUnit))
			UnitStepAnimState(ptUnit);
		break;
	case 2:
		if (UnitTestAnimComplete(ptUnit))
		{
			ptUnit->nAnimPos = ptUnit->nAnimLength - 256;
			ptUnit->nAnimRate = 0;
		}
		else
			UnitStepAnimState(ptUnit);
		break;
	case 3:
		ptUnit->nAnimPos = 256;
		ptUnit->nAnimRate = 0;
		break;
	}
	if (ptUnit->dwMode == 18 && (ptUnit->dwFlags0 & 16384))
		GfxUnitLoadSet(ptUnit, 0);
	nEnd = sgtPlayerData.sgatPlrModeInfo[ptUnit->dwMode].nEndType;
	dwEnd = 0;
	if (nEnd != 1)
	{
		if (nEnd > 1 && nEnd <= 3)
			dwEnd = UnitTestAnimComplete(ptUnit);
	}
	else
		dwEnd = fDone;
	if (dwEnd)
	{
		if (ptUnit->dwMode == 19)
		{
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.field_00 = D2CommonUnitGetX(ptUnit);
			tArgs.field_04 = D2CommonUnitGetY(ptUnit);
			StepSnapToSquare(hPath);
			PathRestoreType(hPath);
			PlayerOnMode(6, ptUnit, &tArgs, 1);
		}
		else if (!ptUnit->nKeptCmd)
			PlayerOnMode(7, ptUnit, NULL, 1);
		else
			ptUnit->dwKeptCmdPending = 1;
	}
	if (UnitGetRoomChanged(ptUnit))
	{
		UnitSetRoomChanged(ptUnit, 0);
		if (ptUnit == UnitGetPlayer())
		{
			hRoom = UnitGetPathRoom(ptUnit);
			if (hRoom)
			{
				dwLevel = D2CommonDungeonRoomGetLevelId(hRoom);
				dwBits = UnitGetPlayerLevelBits(ptUnit);
				dwBits |= DungeonGetPortalLevelBit(dwLevel);
				UnitSetPlayerLevelBits(ptUnit, dwBits);
				DungeonActSyncAnimFrames(ghAct, PathGetPrevRoom(ptUnit->ptPath), UnitGetPathRoom(ptUnit));
				fTown = DungeonRoomIsTown(hRoom) != 0;
				if (sgfInTown != fTown && !fTown)
					UINPCMenuOnLeaveTown(ptUnit);
				sgfInTown = fTown;
				EnvSetUnreadValue(DungeonRoomGetKindFlag(hRoom));
				QuestsFXOnPlayerRoomChange(hRoom);
			}
		}
	}
	PathStepFacing(hPath);
	if (ptUnit->dwMode == 3 && ptUnit == UnitGetControlUnit() && !StatsUnitGetValue(ptUnit, 10))
	{
		memset(&tArgs, 0, sizeof(tArgs));
		hPath = ptUnit->ptPath;
		ptTarget = UnitFindPathTarget(ptUnit);
		if (PathGetTarget(hPath))
		{
			tArgs.field_00 = ptTarget->eType;
			tArgs.field_04 = ptTarget->dwId;
			PlayerOnMode(0, ptUnit, &tArgs, 0);
		}
		else
		{
			tArgs.field_00 = PathGetTargetXRaw((DWORD)hPath);
			tArgs.field_04 = PathGetTargetYRaw((DWORD)hPath);
			PlayerOnMode(1, ptUnit, &tArgs, 0);
		}
	}
	if (StatsUnitTestHasAction(ptUnit))
		SkillsUpdateActiveStates(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 1:
	case 5:
	{ GAMECOORD tPos;
		tPos.dwX = D2CommonUnitGetX(ptUnit);
		tPos.dwY = D2CommonUnitGetY(ptUnit);
		hRoom = UnitGetPathRoom(ptUnit);
		if (hRoom)
		{
			if (CollisnTestPattern(hRoom, tPos.dwX, tPos.dwY, PathGetCollisionPatternByUnit(ptUnit), 3073))
			{
				(void)CollisnFindSpawnPointNear(hRoom, &tPos, UnitGetSizeX(ptUnit), 3073, 1);
				UnitWarpToPoint(ptUnit, (int)tPos.dwX, (int)tPos.dwY, 0);
			}
		}
	}
	}
}

static inline void PlayerStandAtOwnPlace(UNIT *ptUnit, DWORD dwStand)
{
	DWORD dwX;
	DWORD dwY;

	UnitSndChangeMode(ptUnit, dwStand);
	if (ptUnit == UnitGetControlUnit())
	{
		dwX = D2CommonUnitGetX(ptUnit);
		dwY = D2CommonUnitGetY(ptUnit);
		if (dwX && dwY)
			UnitModeApplyServerPosition(ptUnit, dwX, dwY, 0, 0, 0);
	}
}

static __inline BOOL PlayerTestCanBlock(UNIT *ptUnit)
{
	DWORD dwWeaponClass;

	if (INVENTORYFindShieldInHands(ptUnit->ptInventory, 0))
		return TRUE;
	D2CommonCOMPOSITGetUnitWeaponClass(ptUnit, ptUnit->ptInventory, &dwWeaponClass, -1, 1);
	if (dwWeaponClass == 13)
		return TRUE;
	return FALSE;
}

DWORD __fastcall PlayerOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs, DWORD dwForce)
{
	DWORD dwLight;
	UNIT *ptPlayer;
	DWORD dwFlags;
	PATH *hPath;
	DWORD dwWalk;
	DWORD dwStand;
	BOOL fPath;
	BOOL fDead;

	dwLight = SkillsExchangeSelected(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
	ptPlayer = UnitGetPlayer();
	if (dwMode != 19)
	{
		DWORD hThird = UnitGetSkillThirdCached(ptUnit);
		if (hThird)
		{
			dwFlags = SkillsGetNodeFlags(hThird);
			if (dwFlags & 1)
			{
				SkillsSetNodeFlags(hThird, dwFlags | 2);
				SkillsOnSelectedSkillUse(ptUnit);
			}
			else if (ptUnit != ptPlayer && !(ptUnit->dwFlags0 & 64))
				SkillsOnSelectedSkillUse(ptUnit);
		}
		UnitSetSkillThirdCached(ptUnit, 0);
	}
	hPath = ptUnit->ptPath;
	if (ptUnit->dwMode == 19)
	{
		if (!dwForce)
			return 1;
		StepSnapToSquare(hPath);
	}
	PathRestoreType(hPath);
	if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
	{
		dwStand = 5;
		dwWalk = 6;
	}
	else
	{
		dwStand = 1;
		dwWalk = 2;
	}
	fPath = FALSE;
	switch (dwMode)
	{
	case 22:
	{
		DWORD hSkill;

		hSkill = SkillsFindByKey(ptUnit, ptArgs->field_00);
		if (hSkill)
		{
			if (!PlayerValidateSkill(ptUnit, &hSkill))
				return 1;
			ptArgs->field_00 = D2CommonSkillsGetNodeType(hSkill);
		}
		SkillsOnModeStartAtUnit(ptUnit, ptArgs);
		return 1;
	}
	case 21:
	{
		DWORD hSkill;

		hSkill = SkillsFindByKey(ptUnit, ptArgs->field_00);
		if (hSkill)
		{
			if (!PlayerValidateSkill(ptUnit, &hSkill))
				return 1;
			ptArgs->field_00 = D2CommonSkillsGetNodeType(hSkill);
		}
		SkillsOnModeStartAtPlace(ptUnit, ptArgs);
		return 1;
	}
	case 1:
		fPath = UnitModeFindPathToPoint(ptUnit, ptArgs->field_00, ptArgs->field_04);
		break;
	case 0:
		if (UnitModeFindPathToUnit(ptUnit, ptArgs->field_00, ptArgs->field_04))
		{
			UnitSndChangeMode(ptUnit, dwWalk);
			return 1;
		}
		PlayerStandAtOwnPlace(ptUnit, dwStand);
		return 0;
	case 23:
		if (UnitModeFindPathToPoint(ptUnit, ptArgs->field_00, ptArgs->field_04))
		{
			UnitSndChangeMode(ptUnit, 3);
			return 1;
		}
		PlayerStandAtOwnPlace(ptUnit, dwStand);
		return 0;
	case 24:
		if (UnitModeFindPathToUnit(ptUnit, ptArgs->field_00, ptArgs->field_04))
		{
			UnitSndChangeMode(ptUnit, 3);
			return 1;
		}
		PlayerStandAtOwnPlace(ptUnit, dwStand);
		return 0;
	case 6:
		ptUnit->dwHitClass = ptArgs->field_08;
		UnitSndChangeMode(ptUnit, 4);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 1, 0, 0);
		return 1;
	case 19:
		ptUnit->dwHitClass = ptArgs->field_08;
		UnitSndAddHitOverlay(ptUnit, 19);
		if (StatsUnitTestMatchState(ptUnit))
			UnitSndPlayModeSounds(ptUnit, 3, TRUE);
		else
			UnitSndPlayModeSounds(ptUnit, 19, TRUE);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 1, 0, 0);
		return 1;
	case 20:
		ptUnit->dwHitClass = ptArgs->field_08;
		StepSnapToSquare(hPath);
		PathSetType(hPath, 11);
		PathSetSquareCountdown(hPath, 5);
		PathSetTargetCoord(hPath, ptArgs->field_00, ptArgs->field_04);
		PathCompute(hPath, ptUnit);
		UnitSndChangeMode(ptUnit, 19);
		return 1;
	case 18:
		ptUnit->dwHitClass = ptArgs->field_08;
		if (PlayerTestCanBlock(ptUnit))
			UnitSndChangeMode(ptUnit, 9);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 1, 0, 0);
		return 1;
	case 8:
		if (UnitGetPlayer() == ptUnit)
			UICloseOpenPanels(1, 0);
		ptUnit->dwHitClass = ptArgs->field_08;
		if (SelectFindSelectedUnit() == ptUnit)
		{
			if ((GameGetLeftButtonState() & 8) || (GameGetRightButtonState() & 8))
			{
				GameButtonsRelease();
				SelectSetUnitHeld(0);
			}
			else
				SelectClear();
		}
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 0, 0, 0);
		UnitSndChangeMode(ptUnit, 0);
		ItemSetWeaponClassesNone();
		PathReplaceCollisionMask(ptUnit, 0);
		UnitSetDead(ptUnit);
		ptUnit->dwFlags0 &= ~CUNITFLAG_04;
		if (!StatsGetState(ptUnit, 7))
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		GfxUnitFreeCofNodesKeepDeath(ptUnit);
		GfxUnitSetAllModesLoaded(ptUnit, 0);
		StatsUnitSetValue(ptUnit, 6, 0);
		UnitSndClearKeptCommand(ptUnit);
		return 1;
	case 9:
		UnitSndChangeMode(ptUnit, 17);
		ItemSetWeaponClassesNone();
		PathReplaceCollisionMask(ptUnit, 0);
		UnitSetDead(ptUnit);
		ptUnit->dwFlags0 &= ~CUNITFLAG_04;
		if (!StatsGetState(ptUnit, 7))
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		GfxUnitFreeCofNodesKeepDeath(ptUnit);
		GfxUnitSetAllModesLoaded(ptUnit, 0);
		StatsUnitSetValue(ptUnit, 6, 0);
		return 1;
	case 7:
		fDead = UnitIsDead(ptUnit);
		UnitSetAlive(ptUnit);
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		UnitSndChangeMode(ptUnit, dwStand);
		if (!ptArgs)
			return 1;
		UnitModeWalkToPoint(ptUnit, (int)ptArgs->field_00, (int)ptArgs->field_04, fDead);
		return 1;
	case 2:
		UnitModeSendActionOnUnit((WORD)ptArgs->field_00, ptArgs->field_04);
		return 1;
	case 25:
		UnitSndChangeMode(ptUnit, 13);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 0, 0, 0);
		return 1;
	default:
#line 879
		D2ASSERT(0);
		return 0;
	}
	if (fPath)
	{
		UnitSndChangeMode(ptUnit, dwWalk);
		return 1;
	}
	PlayerStandAtOwnPlace(ptUnit, dwStand);
	return 0;
}

static inline WORD PlayerStatusSnd(int eStatus)
{
#line 578
	D2ASSERTMSG(sgtPlayerData.sgNumSnds[0] > eStatus, "sgNumSnds > eStatus");
	return (WORD)sgtPlayerData.sganStatusSnd[eStatus];
}

static BOOL __fastcall PlayerValidateSkill(UNIT *hUnit, DWORD *phSkill)
{
	int eStatus;
	SKILLSTXT *ptSkill;
	WORD wSnd;

#line 592
	D2ASSERT(hUnit);
	D2ASSERT(phSkill);
	if (hUnit != UnitGetPlayer())
		return TRUE;
	eStatus = SkillsTestUsable(hUnit, *phSkill);
	ptSkill = (SKILLSTXT *)SkillsGetNodeTypeRecord(*phSkill);
	if (eStatus > 0 && (eStatus <= 2 || eStatus == 4) && ptSkill->AttackNoMana)
	{
		*phSkill = SkillsFindByKey(hUnit, 0);
		eStatus = SkillsTestUsable(hUnit, *phSkill);
	}
	if (eStatus == 5 || eStatus == 0)
		return TRUE;
	wSnd = PlayerStatusSnd(eStatus);
	if (wSnd)
		UnitSndPlayPlayerEvent(hUnit, wSnd);
	return FALSE;
}

void __fastcall PlayerSendCommandToUnit(UNIT *ptUnit)
{
	UNIT *ptPlayer = UnitGetPlayer();
	DWORD dwId = ptUnit->dwId;

	if (UnitCalcEdgeDistance(ptUnit, ptPlayer) <= 2 && !UnitTestLineBlockedIgnoring(ptUnit, ptPlayer, 2052))
	{
		UnitModeApplyCommand(19, ptPlayer, UNIT_PLAYER, dwId, 0);
		return;
	}
	UnitModeApplyCommand(2, ptPlayer, UNIT_PLAYER, dwId, 0);
	UnitSndSetKeptCommand(19, ptPlayer, UNIT_PLAYER, dwId);
}

BOOL __fastcall PlayerTestSkillInReach(DWORD hSkill, UNIT *hTarget, DWORD *pdwArg3, DWORD *pdwArg4)
{
	UNIT *hUnit = UnitGetPlayer();
	DWORD dwLevel;
	DWORD dwSkill;
	int nDist;

#line 1088
	D2ASSERT(hUnit);
	D2ASSERT(hTarget);
	D2ASSERT(hSkill);
	*pdwArg3 = 0;
	dwLevel = SkillsCalcNodeLevel(hUnit, hSkill, 1);

	*pdwArg3 = (DWORD)(SkillsCalcParamOneByLevel(D2CommonSkillsGetNodeType(hSkill), dwLevel) / 4 - 2);
	nDist = (int)UnitGetProximityMetric(hUnit, hTarget);
	*pdwArg4 = (DWORD)nDist;
	return nDist <= (int)*pdwArg3;
}

void __fastcall PlayerSetButtonUp(void)
{
	sgfPlayerButtonDown = FALSE;
}

static inline void PlayerCursorGiveUp(void)
{
	if (CursorGetState() == 6)
		UISendCursorItemBack();
	else if (CursorGetState() == 8)
		MsgSendCommandDword(76, 0xFFFFFFFF);
}

static inline void PlayerPetLetGo(PLAYERMOUSE *ptMouse)
{
	DWORD dwId;
	UNIT *ptPet;

	dwId = RosterPetsFindFirstOfKind(ptMouse->hUnit, 7, FALSE);
	if (dwId != 0xFFFFFFFF)
	{
		ptPet = UnitGetFromId(dwId, UNIT_MONSTER);
		if (ptPet && RosterPetsFindInfo(dwId)->field_08 == 2)
			SelectSetPetInfoValue(ptMouse->hUnit, ptPet, 0);
	}
}

BOOL __fastcall PlayerOnMouseButton(DWORD dwButton, DWORD dwX, DWORD dwY, WORD wFlags)
{
	PLAYERMOUSE tMouse;
	DWORD hSkill;
	UNIT *ptItem;

	DWORD dwOther;
	PATH *hPath;
	int nSpeed;
	BOOL fChange;
	int nRange;

	if (UIGetState(9))
		return FALSE;
	if (sgfPlayerButtonDown && (dwX || dwY))
		return FALSE;
	sgfPlayerButtonDown = TRUE;
	ScrollCalcGamePosition((int *)&dwX, (int *)&dwY);
	memset(&tMouse, 0, sizeof(tMouse));
	tMouse.dwFlags = 0;
	tMouse.hUnit = UnitGetPlayer();
	tMouse.hSelected = SelectFindSelectedUnit();
	tMouse.dwX = dwX;
	tMouse.dwY = dwY;
	if (tMouse.hSelected)
	{
		switch (tMouse.hSelected->eType)
		{
		case UNIT_OBJECT:
		case UNIT_ITEM:
			tMouse.dwX = D2CommonUnitGetX(tMouse.hSelected);
			tMouse.dwY = D2CommonUnitGetY(tMouse.hSelected);
			break;
		}
	}
	if (wFlags & 8)
	{
		if (StatsUnitGetValue(tMouse.hUnit, 10))
			tMouse.dwFlags |= 64;
	}
	if (wFlags & 4)
		tMouse.dwFlags |= 32;
	switch (dwButton)
	{ DWORD dwValue;
	case 0:
		if (tMouse.hSelected)
			SelectSetUnitHeld(tMouse.hSelected);
		else
			SelectClear();
		tMouse.dwFlags |= 5;
		if (!PlayerUpdateButtonKept(&tMouse))
			return TRUE;
		hSkill = UnitGetLeftSkill(tMouse.hUnit);
		tMouse.dwSkill = hSkill;
		if (UnitTestPlayerModeForClick(tMouse.hUnit, hSkill))
		{
			tMouse.dwFlags |= 128;
			break;
		}
		PlayerCursorGiveUp();
		ptItem = (UNIT *)INVENTORYGetCursorItem(tMouse.hUnit->ptInventory);
		if (ptItem)
		{
			MsgSendCommandDword(23, ptItem->dwId);
			return FALSE;
		}
		return TRUE;
	case 1:
		tMouse.dwFlags |= 9;
		fChange = FALSE;
		if (!PlayerUpdateButtonKept(&tMouse))
			return TRUE;
		hSkill = UnitGetLeftSkill(tMouse.hUnit);
		tMouse.dwSkill = hSkill;
		if (!UnitTestPlayerModeForClick(tMouse.hUnit, hSkill))
			return TRUE;
		UnitGetLookupBytes(tMouse.hUnit, tMouse.hUnit->dwClassId, &dwValue, &dwOther);
		dwValue <<= 8;
		hPath = tMouse.hUnit->ptPath;
		nSpeed = (int)((DWORD)StatsUnitGetValue(tMouse.hUnit, 67) * dwValue) / 100;
		if ((int)PathGetVelocity(hPath) == nSpeed)
		{
			if (tMouse.dwFlags & 64)
				fChange = TRUE;
		}
		else if (!(tMouse.dwFlags & 64))
			fChange = TRUE;
		if (tMouse.hSelected)
		{
			if (tMouse.hSelected == UnitFindPathTarget(tMouse.hUnit) && !fChange)
				break;
			PathSetTarget(hPath, tMouse.hSelected);
			tMouse.dwFlags |= 128;
		}
		else if (!(tMouse.dwFlags & 32))
		{
			if (tMouse.hUnit->nKeptCmd)
				return TRUE;
			tMouse.dwFlags |= 128;
		}
		break;
	case 2:
		SelectClear();
		tMouse.dwFlags |= 17;
		PlayerUpdateButtonKept(&tMouse);
		PlayerPetLetGo(&tMouse);
		PlayerOnLeftButtonUp(&tMouse);
		return FALSE;
	case 3:
		if (tMouse.hSelected)
			SelectSetUnitHeld(tMouse.hSelected);
		else
			SelectClear();
		tMouse.dwFlags |= 6;
		if (!PlayerUpdateButtonKept(&tMouse))
			return TRUE;
		hSkill = UnitGetRightSkill(tMouse.hUnit); tMouse.dwSkill = hSkill;
		if (UnitTestPlayerModeForClick(tMouse.hUnit, hSkill))
		{
			nRange = ((SKILLSTXT *)DataTblsGetSkill(D2CommonSkillsGetNodeType(tMouse.dwSkill)))->dwRangeType;
			switch (nRange)
			{
			case 1: if (!(tMouse.dwFlags & 64)) tMouse.dwFlags |= 128; break;
			}
			break;
		}
		return TRUE;
	case 4:
		tMouse.dwFlags |= 10;
		if (!PlayerUpdateButtonKept(&tMouse))
			return TRUE;
		hSkill = UnitGetRightSkill(tMouse.hUnit); tMouse.dwSkill = hSkill;
		if (UnitTestPlayerModeForClick(tMouse.hUnit, hSkill))
		{
			nRange = ((SKILLSTXT *)DataTblsGetSkill(D2CommonSkillsGetNodeType(tMouse.dwSkill)))->dwRangeType;
			switch (nRange)
			{
			case 1: if (!(tMouse.dwFlags & 64)) tMouse.dwFlags |= 128; break;
			}
			break;
		}
		return TRUE;
	case 5:
		SelectClear();
		tMouse.dwFlags |= 18;
		return PlayerOnRightButtonUp(&tMouse);
	default:
		return TRUE;
	}
	PlayerUseMouseSkill(&tMouse);
	return TRUE;
}
static void __fastcall PlayerOnLeftButtonUp(PLAYERMOUSE *ptMouse)
{
	UNIT *hUnit = ptMouse->hUnit;
	DWORD dwCmd;
	PATH *hPath;
	DWORD dwX;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	if (UnitFindPathTarget(hUnit))
		return;
	switch (hUnit->dwMode)
	{
	case 2:
	case 6:
		dwCmd = 1;
		break;
	case 3:
		dwCmd = 3;
		break;
	default:
		return;
	}
	hPath = hUnit->ptPath;
	PathSetTargetCoord(hPath, ptMouse->dwX, ptMouse->dwY);
	if (PathCompute(hPath, hUnit))
	{
		DWORD dwY;
		dwX = PathGetStepXRaw((DWORD)hPath);
		dwY = PathGetStepYRaw((DWORD)hPath);
		UnitModeApplyCommand(dwCmd, hUnit, dwX, dwY, 0);
	}
}
static inline BOOL PlayerGoTo(DWORD dwCmd, UNIT *hUnit, DWORD dwX, DWORD dwY)
{
	PATH *hPath = hUnit->ptPath;
	DWORD dwPathX;
	DWORD dwPathY;

	PathSetTargetCoord(hPath, dwX, dwY);
	if (!PathCompute(hPath, hUnit))
		return FALSE;
	dwPathX = PathGetStepXRaw((DWORD)hPath);
	dwPathY = PathGetStepYRaw((DWORD)hPath);
	UnitModeApplyCommand(dwCmd, hUnit, dwPathX, dwPathY, 0);
	return TRUE;
}

static inline BOOL PlayerMouseSkill(PLAYERMOUSE *ptMouse)
{
#line 630
	D2ASSERT(ptMouse);
	return PlayerValidateSkill(ptMouse->hUnit, &ptMouse->dwSkill);
}

static inline void PlayerMouseObject(PLAYERMOUSE *ptMouse, DWORD dwFlags, DWORD eTOU, DWORD dwId)
{
	UNIT *hObject;
	OBJECTSTXT *ptObjectData;
	BOOL fOperate;
	GAMECOORD tPos;

	if (dwFlags & 32)
		return;
	hObject = UnitGetFromId(dwId, eTOU);
#line 1022
	D2ASSERT(hObject);
	ptObjectData = (OBJECTSTXT *)ObjTblsGetObject(hObject->dwClassId);
	D2ASSERT(ptObjectData);
	fOperate = TRUE;
	if (hObject->dwClassId == 59 && StatsGetState(UnitGetPlayer(), 102))
		fOperate = FALSE;
	if (UnitCalcEdgeDistance(ptMouse->hSelected, ptMouse->hUnit) <= ptObjectData->OperateRange && !UnitTestLineBlockedIgnoring(ptMouse->hUnit, ptMouse->hUnit, 2052))
	{
		if (fOperate)
			UnitModeApplyCommand(19, ptMouse->hUnit, UNIT_OBJECT, dwId, 0);
		return;
	}
	PlayerCalcStepTowardPlayer(ptMouse->hSelected, &tPos);
	PlayerGoTo(ptMouse->dwMoveCmd, ptMouse->hUnit, tPos.dwX, tPos.dwY);
	if (fOperate)
		UnitSndSetKeptCommand(19, ptMouse->hUnit, UNIT_OBJECT, dwId);
}

static inline BOOL PlayerMousePrepare(PLAYERMOUSE *ptMouse)
{
	SKILLSTXT *ptSkill;
	DWORD hRoom;
	UNIT *hUnit;
	UNIT *ptKept;
	BOOL fArg;
	DWORD dwRange;

	dwRange = SkillsGetNodeRangeForUnit(ptMouse->hUnit, ptMouse->dwSkill);
	if (ptMouse->dwSkill && (ptMouse->dwFlags & 2) && dwRange != 1)
	{
		ptSkill = (SKILLSTXT *)SkillsGetNodeTypeRecord(ptMouse->dwSkill);
		hRoom = UnitGetPathRoom(ptMouse->hUnit);
		if (!ptSkill->InTown && DungeonRoomIsTown(hRoom))
		{
			UnitSndPlayPlayerEvent(ptMouse->hUnit, 23);
			return FALSE;
		}
		if (ptSkill->Passive)
			return FALSE;
	}
	if (ptMouse->dwFlags & 64)
	{
		ptMouse->dwMoveCmd = 3;
		ptMouse->dwUnitCmd = 4;
	}
	else
	{
		ptMouse->dwMoveCmd = 1;
		ptMouse->dwUnitCmd = 2;
	}
	hUnit = ptMouse->hUnit;
	if (hUnit->nKeptCmd)
	{
		if (hUnit->nKeptCmd == 19)
		{
			ptKept = UnitGetFromId(hUnit->dwKeptTargetId, hUnit->dwKeptTargetType);
			if (ptKept)
				UnitSndClearKeptCommand(ptMouse->hUnit);
		}
		else
			UnitSndClearKeptCommand(hUnit);
	}
	if (!ptMouse->dwSkill)
		return FALSE;
	fArg = (ptMouse->dwFlags >> 5) & 1;
	if ((ptMouse->dwFlags & 2) && !ptMouse->hSelected)
		fArg = TRUE;
	ptMouse->hSelected = SelectFindSkillTarget(ptMouse->dwSkill, ptMouse->hSelected, &ptMouse->dwX, &ptMouse->dwY, fArg);
	PlayerCursorGiveUp();
	return TRUE;
}

static inline BOOL PlayerClampWalk(PLAYERMOUSE *ptMouse)
{
	UNIT *hWalker;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;
	int nLen;
	int nMin;
	double dScale;
	DWORD dwFrame;

	hWalker = ptMouse->hUnit;
	nUnitX = (int)D2CommonUnitGetX(hWalker);
	nUnitY = (int)D2CommonUnitGetY(hWalker);
	nDX = (int)ptMouse->dwX - nUnitX;
	nDY = (int)ptMouse->dwY - nUnitY;
	if (PLAYER_ABS(nDX) >= 256)
		return FALSE;
	if (PLAYER_ABS(nDY) >= 256)
		return FALSE;
	if (PLAYER_ABS(nDX) < 1 && PLAYER_ABS(nDY) < 1)
		return FALSE;
	nLen = DLightMapCalcLength(nDX, nDY);
	nMin = 3;
	if ((ptMouse->dwFlags & 4) && (ptMouse->dwFlags & 64))
		nMin = 5;
	else if (ptMouse->dwFlags & 8)
	{
		if (ptMouse->dwFlags & 64)
			nMin = 5;
		else
			nMin = 4;
	}
	else if (ptMouse->dwFlags & 16)
		nMin = 0;
	if (nLen < nMin)
	{
		dScale = (double)nMin / (double)nLen;
		nDX = (int)(__int64)((double)nDX * dScale);
		nDY = (int)(__int64)((double)nDY * dScale);
	}
	ptMouse->dwX = (DWORD)(nDX + nUnitX);
	ptMouse->dwY = (DWORD)(nDY + nUnitY);
	dwFrame = GameGetFrame();
	if (hWalker->eType == UNIT_PLAYER && (ptMouse->dwFlags & 8))
	{
		switch (hWalker->dwMode)
		{
		case 2:
		case 3:
		case 6:
			if (dwFrame - sgdwFrame101459f0 < 7)
				return FALSE;
			break;
		}
	}
	sgdwFrame101459f0 = dwFrame;
	return TRUE;
}

static void __fastcall PlayerUseMouseSkill(PLAYERMOUSE *ptMouse)
{
	SKILLSTXT *ptSkill;
	UNIT *hUnit;
	UNIT *hSelected;
	DWORD dwFlags;
	BOOL fItemSkill;
	int eTOU;
	DWORD dwId;
	DWORD dwSkill;
	MONSTATS *ptMonStats;
	DWORD dwRange;
	DWORD *pdwX;
	DWORD *pdwY;

	if (!PlayerMousePrepare(ptMouse))
		return;
	pdwY = &ptMouse->dwY;
	pdwX = &ptMouse->dwX;
	hSelected = ptMouse->hSelected;
	hUnit = ptMouse->hUnit;
	dwFlags = ptMouse->dwFlags;
	fItemSkill = FALSE;
	dwRange = SkillsGetNodeRangeForUnit(hUnit, ptMouse->dwSkill);
	if (!hSelected)
		goto ground;
	if (!ptMouse->dwSkill)
		goto unit;
	ptSkill = (SKILLSTXT *)SkillsGetNodeTypeRecord(ptMouse->dwSkill);
#line 1679
	D2ASSERT(ptSkill);
	if ((ptMouse->dwFlags & 2) && dwRange != 1)
	{
		switch (hSelected->eType)
		{
		case UNIT_OBJECT:
		case UNIT_ITEM:
			switch (ptSkill->dwSkillId)
			{
			case 1:
				break;
			case 43:
			case 90:
				fItemSkill = TRUE;
				break;
			default:
				goto ground;
			}
			break;
		case 5:
			dwFlags |= 256;
			goto ground;
		}
	}
	if (hSelected->eType != UNIT_MONSTER || !UnitIsDead(hSelected) || ptSkill->SelectDead)
		goto unit;
ground:
	if (!(dwFlags & 32) && (!(dwFlags & 2) || dwRange == 1))
	{
		if (!PlayerClampWalk(ptMouse))
			return;
		PlayerGoTo(ptMouse->dwMoveCmd, hUnit, *pdwX, *pdwY);
		SelectSetUnitHeld(0);
		return;
	}
	if (PlayerMouseSkill(ptMouse))
	{
		PlayerSendSkillCommand(ptMouse, 0);
		SelectSetUnitHeld(0);
	}
	return;
unit:
	dwId = hSelected->dwId;
	eTOU = hSelected->eType;
	if (!fItemSkill)
	{
		switch (eTOU)
		{
		case UNIT_OBJECT:
		case UNIT_ITEM:
		case 5:
			if ((dwFlags & 2) && dwRange != 1)
				return;
			break;
		}
	}
	if (SkillsGetNodeModeIfAny(hUnit, ptMouse->dwSkill))
	{
		dwSkill = D2CommonSkillsGetNodeType(ptMouse->dwSkill);
		if (dwSkill == 43 || dwSkill == 90)
		{
			if (PlayerMouseSkill(ptMouse))
				PlayerSendSkillCommand(ptMouse, 1);
			return;
		}
		if (hSelected->dwFlags0 & CUNITFLAG_04)
		{
			if (eTOU == UNIT_OBJECT)
			{
				PlayerMouseObject(ptMouse, dwFlags, eTOU, dwId);
				return;
			}
			if (eTOU == UNIT_PLAYER)
			{
				if (DungeonRoomIsTown(UnitGetPathRoom(hSelected)) && DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
				{
					if (UnitCalcEdgeDistance(ptMouse->hSelected, ptMouse->hUnit) <= 2 && !UnitTestLineBlockedIgnoring(ptMouse->hSelected, ptMouse->hUnit, 2052))
					{
						UnitModeApplyCommand(19, ptMouse->hUnit, UNIT_PLAYER, dwId, 0);
						return;
					}
					UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, UNIT_PLAYER, dwId, 0);
					UnitSndSetKeptCommand(19, ptMouse->hUnit, UNIT_PLAYER, dwId);
					return;
				}
				PlayerUseMouseSkillOnUnit(ptMouse, UNIT_PLAYER, dwId);
				return;
			}
			if (DungeonRoomIsTown(UnitGetPathRoom(hSelected)))
			{
				if (!ptMouse->dwSkill)
					return;
				ptSkill = (SKILLSTXT *)DataTblsGetSkill(D2CommonSkillsGetNodeType(ptMouse->dwSkill));
				if (!ptSkill->InTown)
					return;
				PlayerUseMouseSkillOnUnit(ptMouse, eTOU, dwId);
				return;
			}
			PlayerUseMouseSkillOnUnit(ptMouse, eTOU, dwId);
			return;
		}
		if (dwFlags & 32)
		{
			if (PlayerMouseSkill(ptMouse))
				PlayerSendSkillCommand(ptMouse, 0);
			return;
		}
	}
	if (dwFlags & 32)
		return;
	if (eTOU != UNIT_MONSTER)
	{
		PlayerInteractWithSelected(ptMouse, eTOU, dwId);
		return;
	}
	if (!(dwFlags & 4))
		return;
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(hSelected->dwClassId);
	if (ptMonStats && ptMonStats->bInteract)
	{
		PlayerInteractWithSelected(ptMouse, UNIT_MONSTER, dwId);
		return;
	}
	UnitModeApplyCommand(ptMouse->dwUnitCmd, hUnit, UNIT_MONSTER, dwId, 0);
}

static void __fastcall PlayerSendSkillCommand(PLAYERMOUSE *ptMouse, DWORD dwOnUnit)
{
	DWORD eTOU;
	DWORD dwId;
	DWORD dwFlags;

	if ((int)CursorGetY() > UIGetWorldClickLimitY())
		return;
	if (dwOnUnit == 1)
	{
		eTOU = ptMouse->hSelected->eType;
		dwId = ptMouse->hSelected->dwId;
		dwFlags = ptMouse->dwFlags;
		if (dwFlags & 1)
		{
			if (dwFlags & 32)
			{
				if (dwFlags & 8)
					UnitModeApplyCommand(10, ptMouse->hUnit, eTOU, dwId, 0);
				else
					UnitModeApplyCommand(7, ptMouse->hUnit, eTOU, dwId, 0);
			}
			else if (dwFlags & 8)
				UnitModeApplyCommand(9, ptMouse->hUnit, eTOU, dwId, 0);
			else
				UnitModeApplyCommand(6, ptMouse->hUnit, eTOU, dwId, 0);
		}
		dwFlags = ptMouse->dwFlags;
		if (!(dwFlags & 2))
			return;
		if (dwFlags & 32)
		{
			if (dwFlags & 8)
				UnitModeApplyCommand(17, ptMouse->hUnit, eTOU, dwId, 0);
			else
				UnitModeApplyCommand(14, ptMouse->hUnit, eTOU, dwId, 0);
		}
		else if (dwFlags & 8)
			UnitModeApplyCommand(16, ptMouse->hUnit, eTOU, dwId, 0);
		else
			UnitModeApplyCommand(13, ptMouse->hUnit, eTOU, dwId, 0);
		return;
	}
	dwFlags = ptMouse->dwFlags;
	if (dwFlags & 1)
	{
		if (dwFlags & 8)
			UnitModeApplyCommand(8, ptMouse->hUnit, ptMouse->dwX, ptMouse->dwY, 0);
		else
			UnitModeApplyCommand(5, ptMouse->hUnit, ptMouse->dwX, ptMouse->dwY, 0);
	}
	dwFlags = ptMouse->dwFlags;
	if (dwFlags & 2)
	{
		if (dwFlags & 8)
			UnitModeApplyCommand(15, ptMouse->hUnit, ptMouse->dwX, ptMouse->dwY, 0);
		else
			UnitModeApplyCommand(12, ptMouse->hUnit, ptMouse->dwX, ptMouse->dwY, 0);
	}
}

static void __fastcall PlayerCalcStepTowardPlayer(UNIT *ptUnit, GAMECOORD *ptPos)
{
	GAMECOORD tPlayer;

	UnitGetPosition(UnitGetPlayer(), &tPlayer);
	UnitGetPosition(ptUnit, ptPos);
	if (tPlayer.dwX > ptPos->dwX)
		ptPos->dwX++;
	else if (tPlayer.dwX < ptPos->dwX)
		ptPos->dwX--;
	if (tPlayer.dwY > ptPos->dwY)
		ptPos->dwY++;
	else
		ptPos->dwY--;
}

static void __fastcall PlayerUseMouseSkillOnUnit(PLAYERMOUSE *ptMouse, DWORD eTOU, DWORD dwId)
{
	DWORD dwKind;
	DWORD dwValue;
	DWORD dwRange;
	int nDR;
	int nDist;
	int nUnitX;
	int nUnitY;
	int nDX;
	int nDY;
	DWORD dwY;
	DWORD dwType;

	if (!PlayerMouseSkill(ptMouse))
		return;
	dwKind = SkillsGetNodeRangeForUnit(ptMouse->hUnit, ptMouse->dwSkill);
	dwValue = UnitGetThreeIfInModeGroup(UnitGetFromId(dwId, eTOU));
	if (UnitTestPositionClear(ptMouse->hUnit, ptMouse->hSelected, dwValue))
	{
		PlayerSendSkillCommand(ptMouse, 1);
		return;
	}
	if (ptMouse->dwSkill && ((dwType = D2CommonSkillsGetNodeType(ptMouse->dwSkill)) == 41 || dwType == 230))
	{
		dwRange = 0;
		{
			DWORD dwDist = 0;
#line 1114
			D2ASSERT(ptMouse->hSelected);
			D2ASSERT(ptMouse->hUnit);
			if (ptMouse->dwFlags & 32)
			{
				PlayerSendSkillCommand(ptMouse, 1);
				return;
			}
			if (PlayerTestSkillInReach(ptMouse->dwSkill, ptMouse->hSelected, &dwRange, &dwDist))
			{
				PlayerSendSkillCommand(ptMouse, 1);
				return;
			}
			if (ptMouse->dwFlags & 1)
				UnitSndSetKeptCommand(6, ptMouse->hUnit, eTOU, dwId);
			if (ptMouse->dwFlags & 2)
				UnitSndSetKeptCommand(13, ptMouse->hUnit, eTOU, dwId);
			nDist = (int)dwDist;
		}
		nDR = nDist - (int)dwRange;
#line 1139
		D2ASSERT(nDR > 0);
		D2ASSERT(nDist);
		nUnitX = (int)D2CommonUnitGetX(ptMouse->hUnit);
		nUnitY = (int)D2CommonUnitGetY(ptMouse->hUnit);
		nDX = (int)D2CommonUnitGetX(ptMouse->hSelected) - nUnitX;
		nDY = (int)D2CommonUnitGetY(ptMouse->hSelected) - nUnitY;
		PlayerGoTo(ptMouse->dwMoveCmd, ptMouse->hUnit, (DWORD)(nDX * nDR / nDist + nUnitX), (DWORD)(nDY * nDR / nDist + nUnitY));
		return;
	}
	switch (dwKind)
	{
	case 1: case 4: break;
	default: PlayerSendSkillCommand(ptMouse, 1); return;
	}
	if (!(ptMouse->dwFlags & 32))
	{
		if (ptMouse->hSelected->eType == UNIT_MONSTER && ptMouse->hSelected->dwMode == 12 && ptMouse->hUnit->dwClassId == 2)
		{
			dwY = D2CommonUnitGetY(ptMouse->hSelected);
			PlayerGoTo(ptMouse->dwMoveCmd, ptMouse->hUnit, D2CommonUnitGetX(ptMouse->hSelected), dwY);
			return;
		}
		UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
		if (ptMouse->dwFlags & 1)
			UnitSndSetKeptCommand(6, ptMouse->hUnit, eTOU, dwId);
		if (ptMouse->dwFlags & 2)
			UnitSndSetKeptCommand(13, ptMouse->hUnit, eTOU, dwId);
		return;
	}
	PlayerSendSkillCommand(ptMouse, 0);
}

static __inline void PlayerGoToObjectSpot(PLAYERMOUSE *ptMouse, OBJECTSTXT *ptObjectData)
{
	GAMECOORD tPos;

	{
		UNIT *hSelected;
		GAMECOORD tPlayer;

		hSelected = ptMouse->hSelected;
		UnitGetPosition(UnitGetPlayer(), &tPlayer);
		UnitGetPosition(hSelected, &tPos);
		if (tPlayer.dwX > tPos.dwX)
			tPos.dwX++;
		else if (tPlayer.dwX < tPos.dwX)
			tPos.dwX--;
		if (tPlayer.dwY > tPos.dwY)
			tPos.dwY++;
		else
			tPos.dwY--;
	}
	PlayerGoTo(ptMouse->dwMoveCmd, ptMouse->hUnit, ptObjectData->nTgtFX + tPos.dwX, ptObjectData->nTgtFY + tPos.dwY);
}

static void __fastcall PlayerInteractWithSelected(PLAYERMOUSE *ptMouse, DWORD eTOU, DWORD dwId)
{
	UNIT *ptPlayer;
	UNIT *hSelected;
	OBJECTSTXT *ptObjectData;
	MONSTATS *ptMonStats;
	BOOL fOperate;
	int nRange;
	DWORD dwTime;

	ptPlayer = UnitGetPlayer();
	hSelected = ptMouse->hSelected;
	switch (hSelected->eType)
	{
	case UNIT_OBJECT:
		if (ptMouse->dwFlags & 8)
			return;
		ptObjectData = (OBJECTSTXT *)ObjTblsGetObject(hSelected->dwClassId);
		fOperate = TRUE;
		nRange = ptObjectData->OperateRange;
		if (ptMouse->hSelected->dwClassId == 59 && StatsGetState(ptPlayer, 102))
			fOperate = FALSE;
		if ((int)UnitCalcEdgeDistance(ptMouse->hSelected, ptMouse->hUnit) > nRange || UnitTestLineBlockedIgnoring(ptMouse->hUnit, ptMouse->hSelected, 2052))
		{
			ptPlayer = UnitGetPlayer();
			if (UnitSndGetKeptCommand(ptPlayer) == 19 && ptPlayer->dwKeptTargetType == eTOU && ptPlayer->dwKeptTargetId == dwId)
				return;
			PlayerGoToObjectSpot(ptMouse, ptObjectData);
			if (!fOperate)
				return;
			UnitSndSetKeptCommand(19, ptMouse->hUnit, eTOU, dwId);
			GameSetClickUsed();
			return;
		}
		if (!fOperate)
			return;
		UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
		GameSetClickUsed();
		return;
	case UNIT_ITEM:
		if (ptMouse->dwFlags & 8)
			return;
		if ((int)UnitCalcEdgeDistance(hSelected, ptMouse->hUnit) > 4 || UnitTestLineBlockedIgnoring(ptMouse->hUnit, ptMouse->hSelected, 2052))
		{
			ptPlayer = UnitGetPlayer();
			if (UnitSndGetKeptCommand(ptPlayer) == 19 && ptPlayer->dwKeptTargetType == eTOU && ptPlayer->dwKeptTargetId == dwId)
				return;
			UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
			UnitSndSetKeptCommand(19, ptMouse->hUnit, eTOU, dwId);
			GameSetClickUsed();
			return;
		}
		UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
		GameSetClickUsed();
		return;
	case UNIT_PLAYER:
		if ((int)UnitCalcEdgeDistance(hSelected, ptMouse->hUnit) <= 4 && !UnitTestLineBlockedIgnoring(ptMouse->hUnit, ptMouse->hSelected, 2052))
		{
			UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
			return;
		}
		UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
		UnitSndSetKeptCommand(19, ptMouse->hUnit, eTOU, dwId);
		return;
	case 5:
		dwTime = GameGetTileClickWaitTick();
		if (GameGetTickNow() < dwTime)
			return;
		if ((int)UnitCalcEdgeDistance(ptMouse->hSelected, ptMouse->hUnit) > 4)
		{
			UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
			UnitSndSetKeptCommand(19, ptMouse->hUnit, eTOU, dwId);
		}
		else
			UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
		GameSetTileClickWaitTick(GameGetTickNow() + 500);
		return;
	case UNIT_MONSTER:
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(hSelected->dwClassId);
		if (ptMonStats && ptMonStats->bInteract)
			nRange = 2;
		else nRange = 5;
		break;
	default:
		nRange = 5;
		break;
	}
	if (ptMouse->hSelected->eType == UNIT_MONSTER)
	{
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptMouse->hSelected->dwClassId);
		if (ptMonStats && ptMonStats->bInteract && ptMonStats->bIsNPC)
		{
			if (ptMouse->hSelected->ptPath)
				PathClearSteps(ptMouse->hSelected->ptPath);
			MsgSendCommandFourDwords(89, ptMouse->hSelected->eType, ptMouse->hSelected->dwId, D2CommonUnitGetX(ptMouse->hSelected), D2CommonUnitGetY(ptMouse->hSelected));
			MonsterSetDataFlag(CMonsterData(ptMouse->hSelected), 8, 1);
			UnitSndChangeMode(ptMouse->hSelected, 1);
		}
	}
	if ((int)UnitCalcEdgeDistance(ptMouse->hSelected, ptMouse->hUnit) > nRange)
	{
		UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
		UnitSndSetKeptCommand(19, ptMouse->hUnit, eTOU, dwId);
	}
	else
		UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
}

static BOOL __fastcall PlayerUpdateButtonKept(PLAYERMOUSE *ptMouse)
{
	int eTOU;

	if (ptMouse->dwFlags & 16)
	{
		sgdwButtonDownKind = 0;
		return FALSE;
	}
	if (ptMouse->dwFlags & 4)
	{
		sgdwButtonDownKind = (ptMouse->hSelected != NULL) + 1;
		return TRUE;
	}
	if (ptMouse->dwFlags & 8)
	{
		if (!sgdwButtonDownKind)
			return FALSE;
		if (ptMouse->hSelected)
		{
			eTOU = (int)ptMouse->hSelected->eType;
			if (eTOU < 0 || (eTOU > 1 && eTOU != 5) || ptMouse->hUnit->dwMode == 2 || ptMouse->hUnit->dwMode == 3)
				return FALSE;
		}
	}
	return TRUE;
}
static DWORD __fastcall PlayerOnRightButtonUp(PLAYERMOUSE *ptMouse)
{
	DWORD dwId;
	ROSTERPETARGS *ptPetInfo;

	PlayerUpdateButtonKept(ptMouse);
	dwId = RosterPetsFindFirstOfKind(ptMouse->hUnit, 7, FALSE);
	if (dwId != 0xFFFFFFFF)
	{
		UNIT *ptPet = UnitGetFromId(dwId, UNIT_MONSTER);
		if (ptPet)
		{
			ptPetInfo = RosterPetsFindInfo(dwId);
			if (ptPetInfo->field_08 == 2)
				SelectSetPetInfoValue(ptMouse->hUnit, ptPet, 0);
		}
	}
	return 0;
}
void __fastcall PlayerRemoveBodyItems(SCMD_67 *ptCmd)
{
	UNIT *hUnit;
	UNIT *hDeadBody;
	PATH *hPath;
	DWORD dwX;
	DWORD dwY;
	BOOL fRet;
	DWORD hInventory;
	DWORD hNode;
	DWORD hNext;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD dwLoc;
	DWORD hPlayerInv;
	DWORD hRight;
	DWORD hLeft;
	BYTE bComp;

	if (!ptCmd->bGate)
		return;
	hUnit = UnitGetFromId(ptCmd->dwId, UNIT_PLAYER);
	if (!hUnit)
		return;
	if (!UnitIsDead(hUnit))
		UnitSndChangeMode(hUnit, 0);
	if (hUnit == UnitGetPlayer())
	{
		hDeadBody = UnitGetFromId(ptCmd->dwDeadBodyId, UNIT_PLAYER);
#line 2453
		D2ASSERT(hDeadBody);
		hPath = hDeadBody->ptPath;
		PathSetCollisionTestMask(hPath, 0);
		PathSetCollisionPatternByUnit(hDeadBody, 5);
		dwY = D2CommonUnitGetY(hUnit);

		fRet = StepTeleportUnit(hPath, hDeadBody, UnitGetPathRoom(hUnit), D2CommonUnitGetX(hUnit), dwY);
		D2ASSERT(fRet);
		PathSetFacingImmediate(hDeadBody->ptPath, PathGetFacingRaw((DWORD)hUnit->ptPath));
	}
	hInventory = hUnit->ptInventory;
	for (hNode = (DWORD)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		if (INVENTORYNodeGetCategory(hNode) != 3)
			continue;
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		INVENTORYOfferRemoveDelta(hInventory, hItem);
		dwLoc = ITEMSGetCategoryRaw((DWORD)hItem) & 255;
		bComp = 0;
		if (dwLoc == 5 || dwLoc == 4)
		{
			hPlayerInv = hUnit->ptInventory;
			hRight = INVENTORYGetLocSlot(hPlayerInv, 4);
			hLeft = INVENTORYGetLocSlot(hPlayerInv, 5);
			if (hRight && hLeft && !D2CommonITEMSGetTypeTwoHanded(hRight) && !D2CommonITEMSGetTypeTwoHanded(hLeft) && (DWORD)hItem != INVENTORYFindEquippedMatch(hPlayerInv))
				bComp = 6;
		}
		if (bComp != 6)
			bComp = D2CommonITEMSGetTypeComponent(hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, bComp);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2474
		D2ASSERT(hRemove);
		D2ASSERT(hRemove == hItem);
		ItemRemoveStatsFromUnit(hItem, hUnit, 0, 1);
		INVENTORYClearLocSlot(hInventory, ITEMSGetCategoryRaw((DWORD)hItem) & 255);
		GfxUnitLoadSet(hUnit, 0);
		UnitDestroyById(hItem->dwId, hItem->eType);
	}
}

BYTE * __fastcall PlayerWriteHeaderItemsA(void)
{
	UNIT *ptPlayer;
	int i;

	for (i = 0; i < 4; i++)
		((DWORD *)sgtHeader10145968.abComponentGfx)[i] = 0xFFFFFFFF;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return NULL;
	INVENTORYWriteSaveHeaderItems(ptPlayer, &sgtHeader10145968);
	return sgtHeader10145968.abComponentGfx;
}

BYTE * __fastcall PlayerWriteHeaderItemsB(void)
{
	UNIT *ptPlayer;
	int i;

	for (i = 0; i < 4; i++)
		((DWORD *)sgtHeader101458e0.abComponentColors)[i] = 0xFFFFFFFF;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return NULL;
	INVENTORYWriteSaveHeaderItems(ptPlayer, &sgtHeader101458e0);
	return sgtHeader101458e0.abComponentColors;
}

DWORD __fastcall PlayerTeleportToPoint(UNIT *ptUnit, DWORD hRoom, int nX, int nY)
{
	DWORD dwUnitMode = ptUnit->dwMode;
	PATH *hPath = ptUnit->ptPath;
	DWORD dwArgA = 0;
	DWORD dwArgB = 0;
	BOOL fGoOn = FALSE;
	UNIT *ptTarget = NULL;
	DWORD dwResult;

	if ((int)dwUnitMode >= 2 && ((int)dwUnitMode <= 3 || dwUnitMode == 6))
	{
		fGoOn = TRUE;
		ptTarget = UnitFindPathTarget(ptUnit);
		if (!ptTarget)
			SkillsGetAimPosition(ptUnit, &dwArgA, &dwArgB);
	}
	dwResult = StepTeleportUnitForceRecalc(hPath, ptUnit, hRoom, nX, nY);
	if (fGoOn)
	{
		UNITMODEARGS tArgs;

		memset(&tArgs, 0, sizeof(tArgs));
		if (ptTarget)
		{
			tArgs.field_00 = ptTarget->eType;
			tArgs.field_04 = ptTarget->dwId;
			return PlayerOnMode(dwUnitMode == 3 ? 24 : 0, ptUnit, &tArgs, 0);
		}
		tArgs.field_00 = dwArgA;
		tArgs.field_04 = dwArgB;
		return PlayerOnMode(dwUnitMode == 3 ? 23 : 1, ptUnit, &tArgs, 0);
	}
	return dwResult;
}
