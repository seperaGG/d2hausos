#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UNIT\\Player.cpp"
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
	DungeonRoomGetNear_tm2(hRoom, &pptNear, &dwNumNear);
	for (i = 0; i < dwNumNear; i++)
	{
		for (ptOther = pptNear[i]->ptUnitFirst; ptOther; ptOther = ptOther->ptRoomNext)
		{
			if (ptOther->eType == UNIT_MONSTER && StatsGetState_yq(ptOther, 63))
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
	dwX = UnitGetX_ypi(ptUnit);
	dwY = UnitGetY_a1(ptUnit);
	hRoom = UnitGetPathRoom_018(ptUnit);
	dwValue = UnitGetRoomChanged_kv3(ptUnit);
	DungeonRoomUpdateDoors_ksg(hRoom, dwX, dwY, dwValue);
}

void __fastcall PlayerCreate(UNIT *ptUnit, DWORD hRoom, int nX, int nY)
{
	UNIT *ptPlayer;
	DWORD dwLight;
	PATH *hPath;

	CritterAddPlayer(ptUnit);
	PathCreate_2f(0, hRoom, nX, nY, ptUnit, 1);
	if (!ptUnit->ptInventory)
		ptUnit->ptInventory = INVENTORYCreate_89c(0, ptUnit->dwId, ptUnit->eType, ptUnit->dwClassId, 0);
	ptUnit->field_c8 = (SKILLHEAD *)SkillsAllocNode_baz(0);
	SkillsRebuildCaches_u6(ptUnit);
	StatsUnitAllocStats_6bb(ptUnit, 0);
	StatsUnitSetValue_wz(ptUnit, 68, 100);
	StatsUnitSetValue_wz(ptUnit, 67, 75);
	StatsUnitSetValue_wz(ptUnit, 69, 100);
	sgfInTown = DungeonRoomIsTown_5b(hRoom);
	UnitSetMode_hny(ptUnit, 5);
	ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_20) | 14;
	ptPlayer = UnitGetPlayer();
	if (!DungeonRoomIsNone_11p(hRoom))
	{
		if (ptPlayer && ptUnit != ptPlayer)
			dwLight = (DWORD)DLightMapCreateLight(ptUnit, 1, 13, 255, 255, 255, 255);
		else
			dwLight = (DWORD)DLightMapCreateLight(ptUnit, 0, 13, 255, 255, 255, 255);
		ptUnit->field_84 = dwLight;
		UnitSetLightRadius(ptUnit, DLightMapGetRadius((LIGHT *)dwLight));
	}
	UnitCreatePlrInfo_0l(ptUnit);
	if (ptUnit != ptPlayer)
	{
		BYTE bDir;

		hPath = ptUnit->ptPath;
		bDir = (BYTE)SeedRand_0fv(&ptUnit->tSeed, 64);
		PathSetFacingImmediate_xt(hPath, bDir);
	}
	PlayerTellNear();
}

void __fastcall PlayerDestroy(UNIT *ptUnit)
{
	CritterRemovePlayer(ptUnit);
	GfxDestroyUnitInfo(ptUnit);
	if (ghAct)
	{
		PathClearIfExists_8s6(ptUnit);
		UnitRoomRemoveUnit_8ei(ptUnit);
	}
	PathFreePool_rg(0, ptUnit->ptPath);
	UnitDestroyInventoryItems(ptUnit, 0);
	INVENTORYDestroy_25i(ptUnit->ptInventory);
	ptUnit->ptInventory = 0;
	StatsUnitFreeStats_fyl(ptUnit);
	SkillsFreeList_1le(ptUnit);
	UnitDestroyLight(ptUnit);
	if (ptUnit == UnitGetPlayer())
		UnitChangeControlUnit(NULL);
	UnitFreePlrInfo_4r(0, ptUnit);
	PlayerTellNear();
}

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
		hSkill = UnitGetSkillThirdCached_ej(ptUnit);
		if (hSkill)
		{
			dwFlags = SkillsGetNodeFlags_65h(hSkill);
			fMore = TRUE;
			if (dwFlags & 1)
			{
				if (UnitModeUpdateWalkStep(ptUnit))
				{
					SkillsSetNodeFlags_w1(hSkill, dwFlags | 2);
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
		UnitStepAnimState_cki(ptUnit);
		break;
	case 1:
		if (!UnitTestAnimComplete_msu(ptUnit))
			UnitStepAnimState_cki(ptUnit);
		break;
	case 2:
		if (UnitTestAnimComplete_msu(ptUnit))
		{
			ptUnit->nAnimPos = ptUnit->nAnimLength - 256;
			ptUnit->nAnimRate = 0;
		}
		else
			UnitStepAnimState_cki(ptUnit);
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
			dwEnd = UnitTestAnimComplete_msu(ptUnit);
	}
	else
		dwEnd = fDone;
	if (dwEnd)
	{
		if (ptUnit->dwMode == 19)
		{
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.field_00 = UnitGetX_ypi(ptUnit);
			tArgs.field_04 = UnitGetY_a1(ptUnit);
			StepSnapToSquare_hkk(hPath);
			PathRestoreType_0yu(hPath);
			PlayerOnMode(6, ptUnit, &tArgs, 1);
		}
		else if (!ptUnit->nKeptCmd)
			PlayerOnMode(7, ptUnit, NULL, 1);
		else
			ptUnit->dwKeptCmdPending = 1;
	}
	if (UnitGetRoomChanged_kv3(ptUnit))
	{
		UnitSetRoomChanged_1w(ptUnit, 0);
		if (ptUnit == UnitGetPlayer())
		{
			hRoom = UnitGetPathRoom_018(ptUnit);
			if (hRoom)
			{
				dwLevel = DungeonRoomGetLevelId_r3(hRoom);
				dwBits = UnitGetPlayerLevelBits_1e3(ptUnit);
				dwBits |= DungeonGetPortalLevelBit_vfgy(dwLevel);
				UnitSetPlayerLevelBits_eb9(ptUnit, dwBits);
				DungeonActSyncAnimFrames_ogr(ghAct, PathGetPrevRoom_1j0(ptUnit->ptPath), UnitGetPathRoom_018(ptUnit));
				fTown = DungeonRoomIsTown_5b(hRoom) != 0;
				if (sgfInTown != fTown && !fTown)
					UINPCMenuOnLeaveTown(ptUnit);
				sgfInTown = fTown;
				EnvSetUnreadValue(DungeonRoomGetKindFlag_nx(hRoom));
			}
		}
	}
	PathStepFacing_89(hPath);
	if (ptUnit->dwMode == 3 && ptUnit == UnitGetControlUnit() && !StatsUnitGetValue_8t(ptUnit, 10))
	{
		memset(&tArgs, 0, sizeof(tArgs));
		hPath = ptUnit->ptPath;
		ptTarget = UnitFindPathTarget(ptUnit);
		if (PathGetTarget_kx6(hPath))
		{
			tArgs.field_00 = ptTarget->eType;
			tArgs.field_04 = ptTarget->dwId;
			PlayerOnMode(0, ptUnit, &tArgs, 0);
		}
		else
		{
			tArgs.field_00 = PathGetTargetX_lcRaw((DWORD)hPath);
			tArgs.field_04 = PathGetTargetY_ojRaw((DWORD)hPath);
			PlayerOnMode(1, ptUnit, &tArgs, 0);
		}
	}
	if (StatsUnitTestHasAction_x0(ptUnit))
		SkillsUpdateActiveStates(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 1:
	case 5:
	{ GAMECOORD tPos;
		tPos.dwX = UnitGetX_ypi(ptUnit);
		tPos.dwY = UnitGetY_a1(ptUnit);
		hRoom = UnitGetPathRoom_018(ptUnit);
		if (hRoom)
		{
			if (CollisnTestPattern_csy(hRoom, tPos.dwX, tPos.dwY, PathGetCollisionPatternByUnit_ak(ptUnit), 3073))
			{
				(void)CollisnFindSpawnPointNear_l(hRoom, &tPos, UnitGetSizeX_eg7(ptUnit), 3073, 1);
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
		dwX = UnitGetX_ypi(ptUnit);
		dwY = UnitGetY_a1(ptUnit);
		if (dwX && dwY)
			UnitModeApplyServerPosition(ptUnit, dwX, dwY, 0, 0, 0);
	}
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

	dwLight = SkillsExchangeSelected_tv(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
	ptPlayer = UnitGetPlayer();
	if (dwMode != 19)
	{
		if (ptUnit != ptPlayer)
		{
			DWORD hThird = UnitGetSkillThirdCached_ej(ptUnit);
			if (hThird)
			{
				dwFlags = SkillsGetNodeFlags_65h(hThird);
				if (dwFlags & 1)
				{
					SkillsSetNodeFlags_w1(hThird, dwFlags | 2);
					SkillsOnSelectedSkillUse(ptUnit);
				}
				else if (!(ptUnit->dwFlags0 & 64))
					SkillsOnSelectedSkillUse(ptUnit);
			}
		}
		UnitSetSkillThirdCached_zz(ptUnit, 0);
	}
	hPath = ptUnit->ptPath;
	if (ptUnit->dwMode == 19)
	{
		if (!dwForce)
			return 1;
		StepSnapToSquare_hkk(hPath);
		PathRestoreType_0yu(hPath);
	}
	if (DungeonRoomIsTown_5b(UnitGetPathRoom_018(ptUnit)))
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

		hSkill = SkillsFindByKey_ij(ptUnit, ptArgs->field_00);
		if (hSkill)
		{
			if (!PlayerValidateSkill(ptUnit, &hSkill))
				return 1;
			ptArgs->field_00 = SkillsGetNodeType_6k(hSkill);
		}
		SkillsOnModeStartAtUnit(ptUnit, ptArgs);
		return 1;
	}
	case 21:
	{
		DWORD hSkill;

		hSkill = SkillsFindByKey_ij(ptUnit, ptArgs->field_00);
		if (hSkill)
		{
			if (!PlayerValidateSkill(ptUnit, &hSkill))
				return 1;
			ptArgs->field_00 = SkillsGetNodeType_6k(hSkill);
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
		UnitSndPlayModeSounds(ptUnit, 19);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 1, 0, 0);
		return 1;
	case 20:
		ptUnit->dwHitClass = ptArgs->field_08;
		StepSnapToSquare_hkk(hPath);
		PathSetType_cnt(hPath, 11);
		PathSetSquareCountdown_wv9(hPath, 5);
		PathSetTargetCoord_gx(hPath, ptArgs->field_00, ptArgs->field_04);
		PathCompute_34d(hPath, ptUnit);
		UnitSndChangeMode(ptUnit, 19);
		return 1;
	case 18:
		ptUnit->dwHitClass = ptArgs->field_08;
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
		PathReplaceCollisionMask_om(ptUnit, 0);
		UnitSetDead(ptUnit);
		ptUnit->dwFlags0 &= ~CUNITFLAG_04;
		if (!StatsGetState_yq(ptUnit, 7))
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		GfxUnitFreeCofNodesKeepDeath(ptUnit);
		GfxUnitSetAllModesLoaded(ptUnit, 0);
		StatsUnitSetValue_wz(ptUnit, 6, 0);
		UnitSndClearKeptCommand(ptUnit);
		return 1;
	case 9:
		UnitSndChangeMode(ptUnit, 17);
		ItemSetWeaponClassesNone();
		PathReplaceCollisionMask_om(ptUnit, 0);
		UnitSetDead(ptUnit);
		ptUnit->dwFlags0 &= ~CUNITFLAG_04;
		if (!StatsGetState_yq(ptUnit, 7))
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		GfxUnitFreeCofNodesKeepDeath(ptUnit);
		GfxUnitSetAllModesLoaded(ptUnit, 0);
		StatsUnitSetValue_wz(ptUnit, 6, 0);
		return 1;
	case 7:
		UnitSetAlive(ptUnit);
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		UnitSndChangeMode(ptUnit, dwStand);
		if (!ptArgs)
			return 1;
		UnitModeWalkToPoint(ptUnit, (int)ptArgs->field_00, (int)ptArgs->field_04);
		return 1;
	case 2:
		UnitModeSendActionOnUnit((WORD)ptArgs->field_00, ptArgs->field_04);
		return 1;
	case 25:
		UnitSndChangeMode(ptUnit, 13);
		UnitModeApplyServerPosition(ptUnit, ptArgs->field_00, ptArgs->field_04, 0, 0, 0);
		return 1;
	default:
#line 816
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
#line 532
	D2ASSERTMSG(sgtPlayerData.sgNumSnds[0] > eStatus, "sgNumSnds > eStatus");
	return (WORD)sgtPlayerData.sganStatusSnd[eStatus];
}

static BOOL __fastcall PlayerValidateSkill(UNIT *hUnit, DWORD *phSkill)
{
	int eStatus;
	SKILLSTXT *ptSkill;
	WORD wSnd;

#line 546
	D2ASSERT(hUnit);
	D2ASSERT(phSkill);
	if (hUnit != UnitGetPlayer())
		return TRUE;
	eStatus = SkillsTestUsable_kc(hUnit, *phSkill);
	ptSkill = (SKILLSTXT *)SkillsGetNodeTypeRecord_xx3(*phSkill);
	if (eStatus > 0 && eStatus <= 2 && ptSkill->AttackNoMana)
	{
		*phSkill = SkillsFindByKey_ij(hUnit, 0);
		eStatus = SkillsTestUsable_kc(hUnit, *phSkill);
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

	if (UnitCalcEdgeDistance_hwn(ptUnit, ptPlayer) <= 2 && !UnitTestLineBlockedIgnoring_evm(ptUnit, ptPlayer, 2052))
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

#line 1025
	D2ASSERT(hUnit);
	D2ASSERT(hTarget);
	D2ASSERT(hSkill);
	*pdwArg3 = 0;
	dwLevel = SkillsCalcNodeLevel_yz8(hUnit, hSkill, 1);

	*pdwArg3 = (DWORD)(SkillsCalcParamOneByLevel_001(SkillsGetNodeType_6k(hSkill), dwLevel) / 4 - 2);
	nDist = (int)UnitGetProximityMetric_1g1(hUnit, hTarget);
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

	dwId = RosterPetsFindFirstOfKind(ptMouse->hUnit, 7);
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
			tMouse.dwX = UnitGetX_ypi(tMouse.hSelected);
			tMouse.dwY = UnitGetY_a1(tMouse.hSelected);
			break;
		}
	}
	if (wFlags & 8)
	{
		if (StatsUnitGetValue_8t(tMouse.hUnit, 10))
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
		hSkill = UnitGetLeftSkill_y5(tMouse.hUnit);
		tMouse.dwSkill = hSkill;
		if (UnitTestPlayerModeForClick(tMouse.hUnit, hSkill))
		{
			tMouse.dwFlags |= 128;
			break;
		}
		PlayerCursorGiveUp();
		ptItem = (UNIT *)INVENTORYGetCursorItem_nkc(tMouse.hUnit->ptInventory);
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
		hSkill = UnitGetLeftSkill_y5(tMouse.hUnit);
		tMouse.dwSkill = hSkill;
		if (!UnitTestPlayerModeForClick(tMouse.hUnit, hSkill))
			return TRUE;
		UnitGetLookupBytes_gpe(tMouse.hUnit, tMouse.hUnit->dwClassId, &dwValue, &dwOther);
		dwValue <<= 8;
		hPath = tMouse.hUnit->ptPath;
		nSpeed = (int)((DWORD)StatsUnitGetValue_8t(tMouse.hUnit, 67) * dwValue) / 100;
		if ((int)PathGetVelocity_kho(hPath) == nSpeed)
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
			PathSetTarget_ec(hPath, tMouse.hSelected);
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
		hSkill = UnitGetRightSkill_djr(tMouse.hUnit); tMouse.dwSkill = hSkill;
		if (UnitTestPlayerModeForClick(tMouse.hUnit, hSkill))
		{
			nRange = ((SKILLSTXT *)DataTblsGetSkill_1br(SkillsGetNodeType_6k(tMouse.dwSkill)))->dwRangeType;
			switch (nRange)
			{
			case 1: if (!(tMouse.dwFlags & 64)) tMouse.dwFlags |= 128; break;
			case 4: if (tMouse.dwFlags & 64) tMouse.dwFlags |= 256; else tMouse.dwFlags |= 384; break;
			}
			break;
		}
		return FALSE;
	case 4:
		tMouse.dwFlags |= 10;
		if (!PlayerUpdateButtonKept(&tMouse))
			return TRUE;
		hSkill = UnitGetRightSkill_djr(tMouse.hUnit); tMouse.dwSkill = hSkill;
		if (UnitTestPlayerModeForClick(tMouse.hUnit, hSkill))
		{
			nRange = ((SKILLSTXT *)DataTblsGetSkill_1br(SkillsGetNodeType_6k(tMouse.dwSkill)))->dwRangeType;
			switch (nRange)
			{
			case 1: if (!(tMouse.dwFlags & 64)) tMouse.dwFlags |= 128; break;
			case 4: if (tMouse.dwFlags & 64) tMouse.dwFlags |= 256; else tMouse.dwFlags |= 384; break;
			}
			break;
		}
		return FALSE;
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
	PathSetTargetCoord_gx(hPath, ptMouse->dwX, ptMouse->dwY);
	if (PathCompute_34d(hPath, hUnit))
	{
		DWORD dwY;
		dwX = PathGetStepX_x18Raw((DWORD)hPath);
		dwY = PathGetStepY_stdRaw((DWORD)hPath);
		UnitModeApplyCommand(dwCmd, hUnit, dwX, dwY, 0);
	}
}
static inline BOOL PlayerGoTo(DWORD dwCmd, UNIT *hUnit, DWORD dwX, DWORD dwY)
{
	PATH *hPath = hUnit->ptPath;
	DWORD dwPathX;
	DWORD dwPathY;

	PathSetTargetCoord_gx(hPath, dwX, dwY);
	if (!PathCompute_34d(hPath, hUnit))
		return FALSE;
	dwPathX = PathGetStepX_x18Raw((DWORD)hPath);
	dwPathY = PathGetStepY_stdRaw((DWORD)hPath);
	UnitModeApplyCommand(dwCmd, hUnit, dwPathX, dwPathY, 0);
	return TRUE;
}

static inline BOOL PlayerMouseSkill(PLAYERMOUSE *ptMouse)
{
#line 583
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
#line 959
	D2ASSERT(hObject);
	ptObjectData = (OBJECTSTXT *)ObjTblsGetObject_stg(hObject->dwClassId);
#line 961
	D2ASSERT(ptObjectData);
	fOperate = TRUE;
	if (hObject->dwClassId == 59 && StatsGetState_yq(UnitGetPlayer(), 102))
		fOperate = FALSE;
	if (UnitCalcEdgeDistance_hwn(ptMouse->hSelected, ptMouse->hUnit) <= ptObjectData->OperateRange && !UnitTestLineBlockedIgnoring_evm(ptMouse->hUnit, ptMouse->hUnit, 2052))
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

	if (ptMouse->dwSkill && (ptMouse->dwFlags & 2))
	{
		ptSkill = (SKILLSTXT *)SkillsGetNodeTypeRecord_xx3(ptMouse->dwSkill);
		hRoom = UnitGetPathRoom_018(ptMouse->hUnit);
		if (!ptSkill->InTown && DungeonRoomIsTown_5b(hRoom))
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
			if (ptKept && (DWORD)UnitUtilGetDistance_73(ptKept, ptMouse->dwX, ptMouse->dwY) > 3)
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
	nUnitX = (int)UnitGetX_ypi(hWalker);
	nUnitY = (int)UnitGetY_a1(hWalker);
	nDX = (int)ptMouse->dwX - nUnitX;
	nDY = (int)ptMouse->dwY - nUnitY;
	if (PLAYER_ABS(nDX) >= 256)
		return FALSE;
	if (PLAYER_ABS(nDY) >= 256)
		return FALSE;
	if (PLAYER_ABS(nDX) <= 1 && PLAYER_ABS(nDY) <= 1)
		return FALSE;
	nLen = DLightMapCalcLength(nDX, nDY);
	nMin = 3;
	if (ptMouse->dwFlags & 64)
		nMin = 5;
	else if (ptMouse->dwFlags & 8)
		nMin = 4;
	else if (ptMouse->dwFlags & 16)
		nMin = 2;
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
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nDist;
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
	if (!hSelected)
		goto ground;
	if (!ptMouse->dwSkill)
		goto unit;
	ptSkill = (SKILLSTXT *)SkillsGetNodeTypeRecord_xx3(ptMouse->dwSkill);
#line 1601
	D2ASSERT(ptSkill);
	if (ptMouse->dwFlags & 2)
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
	if (!(dwFlags & 34))
	{
		if (dwFlags & 256)
		{
			nX = (int)ptMouse->dwX;
			nY = (int)ptMouse->dwY;
			ptSkill = (SKILLSTXT *)SkillsGetNodeTypeRecord_xx3(ptMouse->dwSkill);
			if (ptSkill->dwRangeType == 4)
			{
				nDX = (int)UnitGetX_ypi(hUnit) - nX;
				nDY = (int)UnitGetY_a1(hUnit) - nY;
				nDist = UnitUtilGetDistance_73(hUnit, nX, nY);
				nX += nDX * 4 / nDist;
				nY += nDY * 4 / nDist;
			}
			PlayerGoTo(ptMouse->dwMoveCmd, hUnit, (DWORD)nX, (DWORD)nY);
			UnitSndSetKeptCommand(5, ptMouse->hUnit, ptMouse->dwX, ptMouse->dwY);
			return;
		}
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
			if (dwFlags & 2)
				return;
			break;
		}
	}
	if (SkillsGetNodeModeIfAny_gyl(hUnit, ptMouse->dwSkill))
	{
		dwSkill = SkillsGetNodeType_6k(ptMouse->dwSkill);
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
				if (DungeonRoomIsTown_5b(UnitGetPathRoom_018(hSelected)) && DungeonRoomIsTown_5b(UnitGetPathRoom_018(hUnit)))
				{
					if (UnitCalcEdgeDistance_hwn(ptMouse->hSelected, ptMouse->hUnit) <= 2 && !UnitTestLineBlockedIgnoring_evm(ptMouse->hSelected, ptMouse->hUnit, 2052))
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
			if (DungeonRoomIsTown_5b(UnitGetPathRoom_018(hSelected)))
			{
				if (!ptMouse->dwSkill)
					return;
				ptSkill = (SKILLSTXT *)DataTblsGetSkill_1br(SkillsGetNodeType_6k(ptMouse->dwSkill));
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
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(hSelected->dwClassId);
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

	UnitGetPosition_ut(UnitGetPlayer(), &tPlayer);
	UnitGetPosition_ut(ptUnit, ptPos);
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

	if (!PlayerMouseSkill(ptMouse))
		return;
	dwKind = SkillsGetNodeRangeForUnit_d23(ptMouse->hUnit, ptMouse->dwSkill);
	dwValue = UnitGetThreeIfInModeGroup_h7(UnitGetFromId(dwId, eTOU));
	if (UnitTestPositionClear_la(ptMouse->hUnit, ptMouse->hSelected, dwValue))
	{
		PlayerSendSkillCommand(ptMouse, 1);
		return;
	}
	if (ptMouse->dwSkill && SkillsGetNodeType_6k(ptMouse->dwSkill) == 41)
	{
		dwRange = 0;
		{
			DWORD dwDist = 0;
#line 1051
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
#line 1076
		D2ASSERT(nDR > 0);
		D2ASSERT(nDist);
		nUnitX = (int)UnitGetX_ypi(ptMouse->hUnit);
		nUnitY = (int)UnitGetY_a1(ptMouse->hUnit);
		nDX = (int)UnitGetX_ypi(ptMouse->hSelected) - nUnitX;
		nDY = (int)UnitGetY_a1(ptMouse->hSelected) - nUnitY;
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
			dwY = UnitGetY_a1(ptMouse->hSelected);
			PlayerGoTo(ptMouse->dwMoveCmd, ptMouse->hUnit, UnitGetX_ypi(ptMouse->hSelected), dwY);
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
		UnitGetPosition_ut(UnitGetPlayer(), &tPlayer);
		UnitGetPosition_ut(hSelected, &tPos);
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
		ptObjectData = (OBJECTSTXT *)ObjTblsGetObject_stg(hSelected->dwClassId);
		fOperate = TRUE;
		nRange = ptObjectData->OperateRange;
		if (ptMouse->hSelected->dwClassId == 59 && StatsGetState_yq(ptPlayer, 102))
			fOperate = FALSE;
		if ((int)UnitCalcEdgeDistance_hwn(ptMouse->hSelected, ptMouse->hUnit) > nRange || UnitTestLineBlockedIgnoring_evm(ptMouse->hUnit, ptMouse->hSelected, 2052))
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
		if ((int)UnitCalcEdgeDistance_hwn(hSelected, ptMouse->hUnit) > 4 || UnitTestLineBlockedIgnoring_evm(ptMouse->hUnit, ptMouse->hSelected, 2052))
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
		if ((int)UnitCalcEdgeDistance_hwn(hSelected, ptMouse->hUnit) <= 4 && !UnitTestLineBlockedIgnoring_evm(ptMouse->hUnit, ptMouse->hSelected, 2052))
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
		if ((int)UnitCalcEdgeDistance_hwn(ptMouse->hSelected, ptMouse->hUnit) > 4)
		{
			UnitModeApplyCommand(ptMouse->dwUnitCmd, ptMouse->hUnit, eTOU, dwId, 0);
			UnitSndSetKeptCommand(19, ptMouse->hUnit, eTOU, dwId);
		}
		else
			UnitModeApplyCommand(19, ptMouse->hUnit, eTOU, dwId, 0);
		GameSetTileClickWaitTick(GameGetTickNow() + 500);
		return;
	case UNIT_MONSTER:
		ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(hSelected->dwClassId);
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
		ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptMouse->hSelected->dwClassId);
		if (ptMonStats && ptMonStats->bInteract && ptMonStats->bIsNPC)
		{
			if (ptMouse->hSelected->ptPath)
				PathClearSteps_cw9(ptMouse->hSelected->ptPath);
			MsgSendCommandFourDwords(89, ptMouse->hSelected->eType, ptMouse->hSelected->dwId, UnitGetX_ypi(ptMouse->hSelected), UnitGetY_a1(ptMouse->hSelected));
			MonsterSetDataFlag(CMonsterData(ptMouse->hSelected), 8, 1);
			UnitSndChangeMode(ptMouse->hSelected, 1);
		}
	}
	if ((int)UnitCalcEdgeDistance_hwn(ptMouse->hSelected, ptMouse->hUnit) > nRange)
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
	dwId = RosterPetsFindFirstOfKind(ptMouse->hUnit, 7);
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
	if (hUnit == UnitGetPlayer())
	{
		hDeadBody = UnitGetFromId(ptCmd->dwDeadBodyId, UNIT_PLAYER);
#line 2386
		D2ASSERT(hDeadBody);
		hPath = hDeadBody->ptPath;
		PathSetCollisionTestMask_4rx(hPath, 0);
		PathSetCollisionPatternByUnit_aka(hDeadBody, 3);
		dwY = UnitGetY_a1(hUnit);

		fRet = StepTeleportUnit_1sh(hPath, hDeadBody, UnitGetPathRoom_018(hUnit), UnitGetX_ypi(hUnit), dwY);
#line 2393
		D2ASSERT(fRet);
		PathSetFacingImmediate_xt(hDeadBody->ptPath, PathGetFacing_hcbRaw((DWORD)hUnit->ptPath));
	}
	hInventory = hUnit->ptInventory;
	for (hNode = (DWORD)INVENTORYGetCategoryListHead_3rh(hInventory); hNode; hNode = hNext)
	{
		hNext = INVENTORYNodeGetNext_0t(hNode);
		if (INVENTORYNodeGetCategory_tm1(hNode) != 3)
			continue;
		hItem = (UNIT *)INVENTORYNodeGetKeyA_omb(hNode);
		INVENTORYOfferRemoveDelta_nrf(hInventory, hItem);
		dwLoc = ITEMSGetCategory_c9Raw((DWORD)hItem) & 255;
		bComp = 0;
		if (dwLoc == 5 || dwLoc == 4)
		{
			hPlayerInv = hUnit->ptInventory;
			hRight = INVENTORYGetLocSlot_gb(hPlayerInv, 4);
			hLeft = INVENTORYGetLocSlot_gb(hPlayerInv, 5);
			if (hRight && hLeft && !ITEMSGetTypeTwoHanded_vj(hRight) && !ITEMSGetTypeTwoHanded_vj(hLeft) && (DWORD)hItem != INVENTORYFindEquippedMatch_6q(hPlayerInv))
				bComp = 6;
		}
		if (bComp != 6)
			bComp = ITEMSGetTypeComponent_ts(hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, bComp);
		hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hItem);
#line 2407
		D2ASSERT(hRemove);
		D2ASSERT(hRemove == hItem);
		ItemRemoveStatsFromUnit(hItem, hUnit, 0, 1);
		INVENTORYClearLocSlot_ft(hInventory, ITEMSGetCategory_c9Raw((DWORD)hItem) & 255);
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
	INVENTORYWriteSaveHeaderItems_750(ptPlayer, &sgtHeader10145968);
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
	INVENTORYWriteSaveHeaderItems_750(ptPlayer, &sgtHeader101458e0);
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
	dwResult = StepTeleportUnitForceRecalc_tw(hPath, ptUnit, hRoom, nX, nY);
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
