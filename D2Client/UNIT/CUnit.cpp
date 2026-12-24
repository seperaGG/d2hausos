#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UNIT\\CUnit.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"

DWORD sgdwLastClientId = 1;
UNIT *sgaptUnit[768] = {0};
UNIT *sgaptClientUnit[768] = {0};
UNIT *sgptControlUnit = 0;
DWORD sgdwEnvCycleValue = 0;

void __fastcall UnitUpdatePathFromServer(UNIT *ptUnit);

UNIT * __fastcall UnitFindReferenced(UNIT *ptUnit);
void __fastcall UnitDestroyClientById(DWORD dwId, DWORD eTOU);
static UNIT * __fastcall UnitInit(UNIT *ptUnit, DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bObjectMode);
static UNIT * __fastcall UnitLink(UNIT *ptUnit);
static BOOL __fastcall UnitInsert(UNIT *ptUnit);
static UNIT * __fastcall UnitListFind(UNIT **pptRow, DWORD dwList, DWORD dwId, DWORD eTOU);
UNIT * __fastcall UnitCreateWithClientId(DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode);
void __fastcall UnitAdjustRoomPlayerUnits(UNIT *ptUnit, BYTE bOld, BYTE bNew);
static void __fastcall UnitFree(UNIT *ptUnit);
static void __fastcall UnitWalk(UNIT **pptRow, PFNCUNIT pfnUnitFunction);
static void __fastcall UnitNothing(UNIT *ptUnit);
static void __fastcall UnitClearStatsBitmap(UNIT *ptUnit);
BOOL __fastcall UnitTestNoControlUnitOrDead(void);
DWORD __fastcall UnitGetGfx(UNIT *ptUnit);
void __fastcall UnitSetFirstShift(UNIT *ptUnit, DWORD dwFirstShift);
DWORD __fastcall UnitGetFirstShift(UNIT *ptUnit);
void __fastcall UnitSetShift(UNIT *ptUnit, DWORD dwShift);
DWORD __fastcall UnitGetShift(UNIT *ptUnit);
BOOL __fastcall UnitTestPointOnWarpTile(UNIT *ptUnit, int nX, int nY);
static BOOL __fastcall UnitTestSelectCorpseExplosion(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseRaise(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseRevive(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpsePotion(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseGrimWard(UNIT *hControlUnit, UNIT *ptUnit);
static BOOL __fastcall UnitTestSelectCorpseItem(UNIT *hControlUnit, UNIT *ptUnit);
BOOL __fastcall UnitTestSelectedUnit(UNIT *ptUnit);
BOOL __fastcall UnitTestSelect(UNIT *ptUnit, int nX, int nY, BOOL fExact);
static BOOL __fastcall UnitFindComponentBox(UNIT *ptUnit, DWORD dwMode, DWORD dwComponent, DWORD nAnimFrame, CUNITBOX *ptBox, DWORD dwUnused6);
BOOL __fastcall UnitIsPlayerOrMonster(UNIT *ptUnit);
void __fastcall UnitSetTargetFromId(UNIT *ptUnit, DWORD eTOU, DWORD dwId);
void __fastcall UnitTurnToFollowed(UNIT *ptUnit, DWORD dwImmediate);
void __fastcall UnitSetModeFacingControlUnit(UNIT *ptUnit);
void __fastcall UnitTurnControlUnitToUnit(UNIT *ptUnit);
BOOL __fastcall UnitTestPlayerModeForClick(UNIT *ptUnit, DWORD hSkill);
void __fastcall UnitSetDead(UNIT *ptUnit);
BOOL __fastcall UnitIsDead(UNIT *ptUnit);
BOOL __fastcall UnitTestDrawnUnder(UNIT *ptUnit);
UNIT * __fastcall UnitFindPathTarget(UNIT *ptUnit);
void __fastcall UnitDestroyLight(UNIT *ptUnit);
void __fastcall UnitWalkPlayers(PFNCUNIT pfnUnitFunction);
void __fastcall UnitWalkMonsters(PFNCUNIT pfnUnitFunction);
void __fastcall UnitWalkObjects(PFNCUNIT pfnUnitFunction);
const WORD * __fastcall UnitGetWarpLevelName(GAMEROOM *ptRoom, UNIT *ptUnit);
const WORD * __fastcall UnitGetName(UNIT *ptUnit);
BOOL __fastcall UnitUpdateDrawColorCount(UNIT *ptUnit);
void __fastcall UnitSetDrawColorCount(UNIT *ptUnit);
DWORD __fastcall UnitGetLightRadius(UNIT *ptUnit);
void __fastcall UnitSetLightRadius(UNIT *ptUnit, DWORD dwValue);
void __fastcall UnitDestroyInventoryItems(UNIT *hUnit, BOOL fKeepHeld);
CUNITSELECT sgatSelect[8] =
{
	{ 2, 74, UnitTestSelectCorpseExplosion },
	{ 2, 83, UnitTestSelectCorpseExplosion },
	{ 2, 70, UnitTestSelectCorpseRaise },
	{ 2, 80, UnitTestSelectCorpseRaise },
	{ 2, 95, UnitTestSelectCorpseRevive },
	{ 4, 131, UnitTestSelectCorpsePotion },
	{ 4, 142, UnitTestSelectCorpseItem },
	{ 4, 150, UnitTestSelectCorpseGrimWard },
};
int sgnSelect = 8;

static const DWORD sgaeFreeOrder[6] =
{
	1,
	0,
	2,
	3,
	4,
	5,
};

UNIT * __fastcall UnitGetFromId(DWORD dwId, DWORD eTOU)
{
	return UnitListFind(CUnitRow(sgaptUnit, eTOU), dwId & 127, dwId, eTOU);
}

UNIT * __fastcall UnitGetFromClientId(DWORD dwId, DWORD eTOU)
{
	UNIT **pptRow = CUnitRow(sgaptClientUnit, eTOU);
	DWORD dwList = dwId & 127;

	return UnitListFind(pptRow, dwList, dwId, eTOU);
}

UNIT * __fastcall UnitFindReferenced(UNIT *ptUnit)
{
#line 125
	D2ASSERT(ptUnit);
	if (ptUnit->dwFlags & 1024)
		return UnitGetFromId(ptUnit->dwLinkedUnitId, ptUnit->dwLinkedUnitType);
	return NULL;
}

static __inline UNIT *UnitListUnlink(UNIT **aptTable, DWORD dwId, DWORD eTOU)
{
	DWORD dwList = dwId & 127;
	UNIT **pptRow = CUnitRow(aptTable, eTOU);
	UNIT *ptPrev = NULL;
	UNIT *ptUnit;

	for (ptUnit = pptRow[dwList]; ptUnit; ptUnit = CUnitNext(ptUnit))
	{
		if (ptUnit->dwId == dwId && ptUnit->eType == eTOU)
			break;
		ptPrev = ptUnit;
	}
	if (!ptUnit)
		return NULL;
	if (!ptPrev)
		pptRow[dwList] = CUnitNext(ptUnit);
	else
		ptPrev->ptListNext = ptUnit->ptListNext;
	return ptUnit;
}

void __fastcall UnitDestroyById(DWORD dwId, DWORD eType)
{
	UNIT *ptUnit = UnitListUnlink(sgaptUnit, dwId, eType);

	if (ptUnit)
		UnitFree(ptUnit);
}

void __fastcall UnitDestroyClientById(DWORD dwId, DWORD eTOU)
{
	UNIT *ptUnit = UnitListUnlink(sgaptClientUnit, dwId, eTOU);

	if (ptUnit)
		UnitFree(ptUnit);
}

DWORD __fastcall UnitFindRoom(int nX, int nY)
{
	char szMessage[512];
	UNIT *hControlUnit = sgptControlUnit;
	DWORD hFindRoom;
	DWORD hUnitRoom = 0;

	if (nX == 0 && nY == 0)
		return 0;
	if (hControlUnit)
	{
		hUnitRoom = UnitGetPathRoom_018(hControlUnit);
		hFindRoom = (DWORD)DungeonFindRoomGame_pr(hUnitRoom, nX, nY);
		if (hFindRoom)
			return hFindRoom;
	}
	hFindRoom = (DWORD)DungeonActFindRoomByPoint_1a(ghAct, nX, nY);
	if (hFindRoom)
		return hFindRoom;
	SStrPrintf(szMessage, sizeof(szMessage), "Unable to find room for unit...  hControlUnit:%8x  hUnitRoom:%8x  ghAct:%8x  nX:%d  nY:%d", hControlUnit, hUnitRoom, ghAct, nX, nY);
#line 270
	D2WARNMSG(szMessage);
#line 271
	D2ASSERT(hFindRoom);
	return hFindRoom;
}

void __fastcall UnitWarpToPoint(UNIT *hUnit, int nX, int nY, DWORD dwArg4)
{

	UNIT *hControlUnit = sgptControlUnit;
	DWORD hRoom;
	PATH *hPath;
	DWORD hSkill;
	DWORD dwMode;
	BOOL fRet;

	if (hUnit == hControlUnit)
		SelectClear();
	hRoom = UnitFindRoom(nX, nY);
	hPath = hUnit->ptPath;
#line 307
	D2ASSERT(hPath);
#line 308
	D2ASSERTMSG(!nX || !nY || hRoom, "Tried to warp to a room we didn't know about - Tell Tyler");
	if (UnitIsDead(hUnit))
		return;
	if (hUnit == hControlUnit)
	{
		if (UnitGetPathRoom_018(hUnit))
		{
			hSkill = UnitGetSkillThirdCached_ej(hUnit);
			if ((!hSkill || SkillsGetNodeType_6k(hSkill) != 54) && dwArg4)
			{
#line 323
				D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
				DWallStartCover();
			}
			EnvResetSplashesAndBubbles();
		}
		if (hRoom)
		{
			DungeonRoomUpdateDoors_ksg(hRoom, nX, nY, UnitGetRoomChanged_kv3(hUnit));
			D2GfxSetPerspectiveAllowed(!LvlTblsGetNoPer_iohg(DungeonRoomGetLevelId_r3(hRoom)));
		}
	}
	fRet = StepTeleportUnit_1sh(hPath, hUnit, hRoom, nX, nY);
	if (!fRet)
	{ GAMECOORD tCoord;
		tCoord.dwX = nX;
		tCoord.dwY = nY;
		int nSize = UnitGetSizeX_eg7(hUnit);
		(void)CollisnFindSpawnPointNear_l(hRoom, &tCoord, nSize, 7177, 1);
		fRet = StepPlaceUnit_g4h(hPath, hUnit, hRoom, tCoord.dwX, tCoord.dwY);
#line 352
		D2ASSERT(fRet);
	}
	UIAutomapSetSkipFrames();
	if (hUnit->eType == UNIT_PLAYER)
	{
		dwMode = hUnit->dwMode;
		if (UnitGetPathRoom_018(hUnit))
		{
			switch (dwMode)
			{
			case 1:
			case 5:
				PlayerOnMode(7, hUnit, NULL, 1);
				break;
			}
		}
	}
}

UNIT * __fastcall UnitCreateById(DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode)
{
	UNIT *ptUnit;
	int i;

#line 480
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	return UnitInit(ptUnit, dwId, dwClass, nX, nY, eTOU, dwItemMode, 0);
}

static UNIT * __fastcall UnitInit(UNIT *ptUnit, DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bObjectMode)
{
	DWORD hRoom = 0;
	DWORD dwSeed;
	ptUnit->eType = eTOU;
	ptUnit->dwClassId = dwClass;
	ptUnit->dwId = dwId;
	ptUnit->field_f4 = 0;
	ptUnit->dwMemPool = 0;
	if (nX || nY)
	{
		hRoom = UnitFindRoom(nX, nY);
		ptUnit->bAct = DrlgGetActNum_8(0, DungeonRoomGetLevelId_r3(hRoom));
	}
	SeedInit_99f(&ptUnit->tSeed);
	if (eTOU == UNIT_ITEM)
	{
		ITEMSCreateItemData_eg(0, ptUnit);
		ITEMSAdvanceItemSeed_dr(ptUnit);
	}
	if (hRoom)
	{
		dwSeed = SeedNext_c45(&((GAMEROOM *)hRoom)->tSeed);
		ptUnit->dwInitSeed = dwSeed;
		SeedSet_zey(&ptUnit->tSeed, dwSeed);
	}
	switch (eTOU)
	{
	case UNIT_PLAYER:
		PlayerCreate(ptUnit, hRoom, nX, nY);
		break;
	case UNIT_MONSTER:
#line 436
		D2ASSERT(eTOU != UNIT_MONSTER);
		break;
	case UNIT_OBJECT:
		UnitAllocAuxBlock_n1x(ptUnit);
		ObjectCreate(ptUnit, hRoom, nX, nY, dwClass, bObjectMode);
		break;
	case UNIT_ITEM:
		UnitAllocAuxBlock_n1x(ptUnit);
		ItemChangeMode(ptUnit, hRoom, nX, nY, dwItemMode, 1);
		break;
	case UNIT_MISSILE:
		MissileCreateUnitData(ptUnit, hRoom, nX, nY, dwClass);
		break;
	case UNIT_ROOMTILE:
		UnitAllocAuxBlock_n1x(ptUnit);
		ptUnit->dwFlags0 |= CUNITFLAG_20 | CUNITFLAG_02;
		UnitInitPosition_93(0, ptUnit, hRoom, nX, nY);
		UnitSetCollision_ax(ptUnit, hRoom, nX, nY);
		AddUnitToRoom_wcm(ptUnit, hRoom);
		break;
	}
	if (eTOU != UNIT_ROOMTILE)
		UnitInitGFX(ptUnit);
	if (eTOU == UNIT_PLAYER || eTOU == UNIT_MONSTER)
		UnitUpdateAnimRate_jz(ptUnit);
	ptUnit = UnitLink(ptUnit);
	if (ptUnit && eTOU == UNIT_OBJECT)
		ObjectAddClassOverlay(ptUnit);
	return ptUnit;
}

static UNIT * __fastcall UnitLink(UNIT *ptUnit)
{
	UNIT *hToRemove = NULL;
	BOOL fInserted;

	fInserted = UnitInsert(ptUnit);
	if (!fInserted)
	{
		hToRemove = UnitGetFromId(ptUnit->dwId, ptUnit->eType);
#line 378
		D2ASSERT(hToRemove != (HUNIT) ptUnit);
		if (hToRemove)
		{
			if (hToRemove->dwFlags0 & CUNITFLAG_CLIENTID)
				UnitDestroyClientById(hToRemove->dwId, hToRemove->eType);
			else
				UnitDestroyById(hToRemove->dwId, hToRemove->eType);
		}
		if (!hToRemove || !UnitInsert(ptUnit))
		{
			UnitFree(ptUnit);
			ptUnit = NULL;
		}
	}
	return ptUnit;
}

static __inline BOOL UnitIsClientMade(UNIT *ptUnit)
{
	return (ptUnit->dwFlags0 & CUNITFLAG_CLIENTID) == CUNITFLAG_CLIENTID;
}

static __inline void UnitListInsert(UNIT **pptRow, DWORD dwList, UNIT *ptUnit)
{
	UNIT *ptNext = pptRow[dwList];
	UNIT *ptPrev = NULL;

	for (;;)
	{
		if (!ptNext)
		{
			ptUnit->ptListNext = (DWORD)ptNext;
			break;
		}
		if (ptNext->dwId <= ptUnit->dwId)
		{
			ptUnit->ptListNext = (DWORD)ptNext;
			break;
		}
		ptPrev = ptNext;
		ptNext = CUnitNext(ptNext);
	}
	if (ptPrev)
		ptPrev->ptListNext = (DWORD)ptUnit;
	else
		pptRow[dwList] = ptUnit;
}

static BOOL __fastcall UnitInsert(UNIT *ptUnit)
{
	UNIT **pptRow;
	DWORD dwList;
	DWORD dwId;

	if (UnitIsClientMade(ptUnit))
	{
		if (UnitGetFromClientId(ptUnit->dwId, ptUnit->eType))
			return FALSE;
#line 146
		D2ASSERT(!UnitGetFromClientId(ptUnit->dwId, ptUnit->eType));
	}
	else
	{
		if (UnitGetFromId(ptUnit->dwId, ptUnit->eType))
			return FALSE;
#line 155
		D2ASSERT(!UnitGetFromId(ptUnit->dwId, ptUnit->eType));
	}
	UnitSndPause(ptUnit, 1);
	dwId = ptUnit->dwId;
	if (UnitIsClientMade(ptUnit))
	{
		dwList = dwId & 127;
		pptRow = CUnitRow(sgaptClientUnit, ptUnit->eType);
	}
	else
	{
		dwList = dwId & 127;
		pptRow = CUnitRow(sgaptUnit, ptUnit->eType);
	}
	UnitListInsert(pptRow, dwList, ptUnit);
	return TRUE;
}

static UNIT * __fastcall UnitListFind(UNIT **pptRow, DWORD dwList, DWORD dwId, DWORD eTOU)
{
	UNIT *ptUnit = NULL;

	for (ptUnit = pptRow[dwList]; ptUnit != NULL; ptUnit = CUnitNext(ptUnit))
	{
		if (ptUnit->dwId == dwId)
		{
			if (ptUnit->eType != eTOU)
			{
				ErrorManagerLog("current unit is %d, table is supposed to be %d\n", ptUnit->eType, eTOU);
#line 84
				D2ASSERT(ptUnit->eType == eTOU);
			}
			else
			{
				return ptUnit;
			}
		}
	}
	ptUnit = NULL;
	return ptUnit;
}

UNIT * __fastcall UnitCreatePlayer(DWORD dwId, DWORD dwClass, int nX, int nY, BYTE *pbArg5)
{
	UNIT *ptUnit;
	int i;

#line 491
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit = UnitInit(ptUnit, dwId, dwClass, nX, nY, UNIT_PLAYER, 0, 0);
	if (ptUnit)
		UnitSetPlayerName_b4i(ptUnit, pbArg5);
	return ptUnit;
}

UNIT * __fastcall UnitCreateObject(DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bMode, BYTE bArg8)
{
	UNIT *ptUnit;
	int i;

#line 505
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit = UnitInit(ptUnit, dwId, dwClass, nX, nY, eTOU, dwItemMode, bMode);
	if (ptUnit)
	{
		((OBJECTUNITDATA *)ptUnit->uTypeData)->field_04 = bArg8;
		if (UnitTestObjectSubclassBitZero_8(ptUnit))
			ObjectCreateShrine(ptUnit);
	}
	return ptUnit;
}

UNIT * __fastcall UnitCreateMonster(CUNITNEWARGS *ptArgs, BYTE *pbArg2, BYTE *pbArg3, WORD bWNameNumber, DWORD dwClientMade)
{
	int nRunIndex;
	int nRunCount;
	UNIT *ptUnit;
	UNIT *ptCreated;
	DWORD hRoom;
	DWORD dwSeed;
	CMONSTERDATA *ptMonData;
	CMONUNIQUE *ptUnique;
	DWORD *pdwValue;
	DWORD *pdwAiId;
	MONSTATS *ptMonStats;
	ROSTERPETARGS *ptPet;
	int nX;
	int nY;
	int nShift;
	int i;
	int nRun;
	int nOverlay;

#line 584
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptCreated = ptUnit;
	if (dwClientMade)
		ptUnit->dwFlags0 |= CUNITFLAG_400000 | CUNITFLAG_CLIENTID;
	nX = ptArgs->dwX;
	nY = ptArgs->dwY;
	ptUnit->eType = UNIT_MONSTER;
	ptUnit->dwClassId = ptArgs->dwClassId;
	ptUnit->dwId = ptArgs->dwId;
	ptUnit->dwMemPool = 0;
	ptUnit->field_f4 = 0;
	hRoom = UnitFindRoom(nX, nY);
	SeedInit_99f(&ptUnit->tSeed);
	dwSeed = SeedNext_c45(hRoom ? (DWORD)&((GAMEROOM *)hRoom)->tSeed : 0);
	ptUnit->dwInitSeed = dwSeed;
	SeedSet_zey(&ptUnit->tSeed, dwSeed);
	ptMonData = MonsterCreateData((WORD)ptArgs->dwFlags);
	ptUnit->uTypeData = (DWORD)ptMonData;
	pdwAiId = MonsterGetAiIdSlot(MonsterGetAi(ptMonData));
	*pdwAiId = ptArgs->dwPlayerId;
	ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId);
	MonsterSetName(ptMonData, ptMonStats->awName);
	if (pbArg3)
	{
		ptUnique = MonsterGetUnique(ptMonData);
		*MonUniqueGetNameNumber(ptUnique) = bWNameNumber;
		pdwValue = MonUniqueGetMods(ptUnique);
		for (i = 9; i; i--)
			*pdwValue++ = *pbArg3++;
	}
	if (pbArg2)
	{
		for (i = 0; i < 16; i++)
			ptUnit->abComponentVariations[(BYTE)i] = *pbArg2++;
	}
	MonsterCreate(ptUnit, hRoom, nX, nY, ptUnit->dwClassId, ptArgs->dwMode);
	PathSetStopDistance_z7(ptUnit->ptPath, ptMonStats->bMeleeRng);
	UnitInitGFX(ptUnit);
	switch (ptUnit->dwClassId)
	{
	case 242:
		GfxUnitAddOverlay(ptUnit, 122, 3, 0, 0, 0, 0, 0);
		break;
	case 333:
		GfxUnitAddOverlay(ptUnit, 186, 2, 0, 0, 0, 0, 0);
		break;
	case 340:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, -32, -32, 0);
		break;
	case 341:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, -32, 32, 0);
		break;
	case 342:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, 32, 32, 0);
		break;
	case 343:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, 32, -32, 0);
		break;
	case 351:
	case 352:
	case 353:
		nOverlay = ptUnit->dwClassId - 179;
		GfxUnitAddOverlay(ptUnit, nOverlay, 4, 0, nOverlay + 3, 0, 0, 0);
		break;
	case 406:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, 0, 0, -55);
		ParticleSetSpeed(ptUnit, 0, 0, 1, 1);
		ParticleSetEnd(ptUnit, 0, 0, 50);
		ParticleSetEndFromBelow(ptUnit, 1);
		break;
	}
	nRun = MonsterTblsGetRun_iy(ptUnit->dwClassId, &nRunCount, &nRunIndex);
	nShift = nRunIndex + nRun + 2;
	if (ptUnit->dwClassId == 363 || ptUnit->dwClassId == 364)
		nShift = !RosterPetsTestHostileToPlayer(ptUnit);
	if (MonsterIsUnique(ptUnit) && !ptMonStats->NoUniqueShift)
		nShift = PalShiftRollUnique(ptUnit, bWNameNumber);
	switch (ptUnit->dwClassId)
	{
	case 156:
	case 211:
	case 242:
	case 243:
		switch (GameGetDifficulty())
		{
		case 0:
			nShift = 2;
			break;
		case 1:
			nShift = 3;
			break;
		case 2:
			nShift = 4;
			break;
		}
		break;
	}
	UnitSetFirstShift(ptUnit, nShift);
	UnitSetShift(ptUnit, nShift);
	ptUnit = UnitLink(ptUnit);
	if (RosterPetsGetKind(ptUnit->dwId) == 7)
	{
		ptPet = RosterPetsFindInfo(ptUnit->dwId);
		if (ptPet)
		{
			MONUNIQUE100B4080 tUnique;

			tUnique.dwSeed = ptPet->field_00;
			tUnique.wNameString = (WORD)ptPet->field_04;
			MonsterApplyPetRecord(ptCreated, &tUnique);
		}
	}
	UnitSndPlayCreateSound(ptCreated);
	return ptCreated;
}

UNIT * __fastcall UnitCreateWithClientId(DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode)
{
	CUNITNEWARGS tArgs;
	UNIT *ptUnit;
	DWORD dwId;
	int i;

	sgdwLastClientId++;
	if (sgdwLastClientId == 0xFFFFFFFF)
		sgdwLastClientId = 0;
	dwId = sgdwLastClientId;
	if (eTOU == UNIT_MONSTER)
	{
		for (i = 0; i < (int)(sizeof(tArgs) / sizeof(DWORD)); i++)
			((DWORD *)&tArgs)[i] = 0;
		tArgs.dwId = dwId;
		tArgs.dwClassId = dwClass;
		tArgs.dwX = nX;
		tArgs.dwY = nY;
		tArgs.dwMode = 1;
		return UnitCreateMonster(&tArgs, NULL, NULL, 0, 1);
	}
#line 729
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit->dwMemPool = 0;
	ptUnit->dwFlags0 |= CUNITFLAG_400000 | CUNITFLAG_CLIENTID;
	return UnitInit(ptUnit, sgdwLastClientId, dwClass, nX, nY, eTOU, dwItemMode, 0);
}

void __fastcall UnitAdjustRoomPlayerUnits(UNIT *ptUnit, BYTE bOld, BYTE bBNew)
{
	int bNew = bBNew; int bOldI = bOld; DWORD hRoom;

	if (ptUnit->eType == UNIT_MONSTER && bOldI != bNew)
	{
		hRoom = UnitGetPathRoom_018(ptUnit);
		if (hRoom)
		{
			if (!bNew)
				DungeonRoomIncPlayerUnits_f7u(hRoom);
			else if (!bOldI)
				DungeonRoomDecPlayerUnits_dod(hRoom);
		}
	}
}

void __fastcall UnitCreateRoomPresets(GAMEROOM *ptRoom)
{
	GAMERECT atRect[2];
	PRESETUNIT *ptPreset;

	for (ptPreset = (PRESETUNIT *)DungeonRoomGetPresetUnits_1vk(ptRoom); ptPreset; ptPreset = ptPreset->ptNext)
	{
		if ((BYTE)ptPreset->dwFlags & 1)
		{
			DungeonRoomCopyRects_d2(ptRoom, atRect);
			UnitCreateWithClientId(ptPreset->nClassId, ptPreset->nX + atRect[0].nX, ptPreset->nY + atRect[0].nY, ptPreset->nUnitType, ptPreset->nMode);
		}
	}
}

static void __fastcall UnitFree(UNIT *ptUnit)
{
	DWORD dwLight;

	UnitDestroyLight(ptUnit);
	dwLight = SkillsExchangeSelected_tv(ptUnit, 0);
	if (dwLight)
		DLightMapDestroyLight((LIGHT *)dwLight);
	ParticleDestroyOnUnit(ptUnit);
	UnitSndRemoveInstances(ptUnit, 0);
	UnitSndPause(ptUnit, -1);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		if (ptUnit->ptChatNode)
		{
			UITextFreeChatNode(ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
		}
		PlayerDestroy(ptUnit);
		UnitSndRemoveInstances(ptUnit, 1);
		break;
	case UNIT_MONSTER:
		if (ptUnit->ptChatNode)
		{
			UITextFreeChatNode(ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
		}
		MonsterDestroy(ptUnit);
		UnitSndRemoveInstances(ptUnit, 1);
		break;
	case UNIT_ITEM:
		ItemDestroy(ptUnit);
		UnitFreeAuxBlock_gi7(ptUnit);
		break;
	case UNIT_OBJECT:
		if (ptUnit->ptChatNode)
		{
			UITextFreeChatNode(ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
		}
		ObjectDestroy(ptUnit);
		UnitFreeAuxBlock_gi7(ptUnit);
		UnitSndRemoveInstances(ptUnit, 1);
		break;
	case UNIT_MISSILE:
		MissileDestroyUnit(ptUnit);
		break;
	case UNIT_ROOMTILE:
		if (ghAct)
			UnitRoomRemoveUnit_8ei(ptUnit);
		UnitFreeAuxBlock_gi7(ptUnit);
		break;
	}
	if (ptUnit->eType == UNIT_ITEM)
		ITEMSFreeItemData_uc(0, ptUnit);
	SCmdFreeUnitPackets(ptUnit);
	if (ptUnit == sgptControlUnit)
	{
		if (sgptControlUnit)
			UIShutdownPanelFiles();
		sgptControlUnit = NULL;
	}
	if (ptUnit)
	{
#line 873
		D2FREE2(ptUnit);
	}
}

DWORD __fastcall UnitInitTables(void)
{
	int i;

	for (i = 0; i < CUNIT_TYPES * CUNIT_LISTS; i++)
		sgaptUnit[i] = NULL;
	for (i = 0; i < CUNIT_TYPES * CUNIT_LISTS; i++)
		sgaptClientUnit[i] = NULL;
	return 0;
}

void __fastcall UnitFreeAll(void)
{
	UNIT *ptUnit;
	UNIT *ptNext;
	int nType;
	int i;

	for (nType = 0; nType < CUNIT_TYPES; nType++)
	{
		for (i = 0; i < CUNIT_LISTS; i++)
		{
			for (ptUnit = sgaptUnit[(sgaeFreeOrder[nType] << 7) + i]; ptUnit; ptUnit = ptNext)
			{
				ptNext = CUnitNext(ptUnit);
				UnitFree(ptUnit);
			}
			sgaptUnit[(sgaeFreeOrder[nType] << 7) + i] = NULL;
		}
	}
	for (nType = 0; nType < CUNIT_TYPES; nType++)
	{
		for (i = 0; i < CUNIT_LISTS; i++)
		{
			for (ptUnit = sgaptClientUnit[(sgaeFreeOrder[nType] << 7) + i]; ptUnit; ptUnit = ptNext)
			{
				ptNext = CUnitNext(ptUnit);
				UnitFree(ptUnit);
			}
			sgaptClientUnit[(sgaeFreeOrder[nType] << 7) + i] = NULL;
		}
	}
}

static __inline void UnitRowFrame(DWORD eTOU)
{
	UNIT *ptUnit;
	UNIT *ptNext;
	int i;

	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = CUnitRow(sgaptUnit, eTOU)[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
			UnitModeUpdate(ptUnit);
		}
	}
}

static __inline void UnitClientRowFrame(DWORD eRow)
{
	UNIT *ptUnit;
	UNIT *ptNext;
	DWORD dwId;
	DWORD eTOU;
	int i;

	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = CUnitRow(sgaptClientUnit, eRow)[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
			dwId = ptUnit->dwId;
			eTOU = ptUnit->eType;
			UnitModeUpdate(ptUnit);
			ptUnit = UnitGetFromClientId(dwId, eTOU);
			if (ptUnit)
			{
				if (ptUnit->eType == UNIT_MONSTER)
					CritterUpdate(ptUnit);
				else if (ptUnit->eType == UNIT_OBJECT)
					ObjectUpdateByClientFn(ptUnit);
			}
		}
	}
}

void __fastcall UnitUpdateAll(void)
{
	UnitRowFrame(UNIT_MISSILE);
	UnitClientRowFrame(UNIT_MISSILE);
	UnitClientRowFrame(UNIT_OBJECT);
	UnitRowFrame(UNIT_PLAYER);
	UnitRowFrame(UNIT_MONSTER);
	UnitRowFrame(UNIT_OBJECT);
	UnitRowFrame(UNIT_ITEM);
	UnitClientRowFrame(UNIT_MONSTER);
	UnitWalk(CUnitRow(sgaptClientUnit, UNIT_MONSTER), UnitNothing);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_ITEM), UnitNothing);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_PLAYER), UnitNothing);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_MONSTER), UnitNothing);
	UnitWalk(CUnitRow(sgaptClientUnit, UNIT_MONSTER), UnitClearStatsBitmap);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_ITEM), UnitClearStatsBitmap);
	UnitWalk(CUnitRow(sgaptUnit, UNIT_PLAYER), UnitClearStatsBitmap);
	if (gnGameType == GT_SINGLE_PLAYER)
	{
		UnitWalk(CUnitRow(sgaptUnit, UNIT_PLAYER), UnitUpdatePathFromServer);
		UnitWalk(CUnitRow(sgaptUnit, UNIT_MONSTER), UnitUpdatePathFromServer);
	}
}

static void __fastcall UnitWalk(UNIT **pptRow, PFNCUNIT pfnUnitFunction)
{
	UNIT *ptUnit;
	UNIT *ptNext;
	int i;

	for (i = CUNIT_LISTS; i; i--)
	{
		for (ptUnit = *pptRow; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
			pfnUnitFunction(ptUnit);
		}
		pptRow++;
	}
}

static void __fastcall UnitNothing(UNIT *ptUnit)
{
}

static void __fastcall UnitClearStatsBitmap(UNIT *ptUnit)
{
	StatsUnitClearFieldEc_hb2(ptUnit);
}

void __fastcall UnitChangeControlUnit(UNIT *ptUnit)
{
	if (sgptControlUnit)
		UIShutdownPanelFiles();
	if (ptUnit)
	{
		PathSetFacingImmediate_xt(ptUnit->ptPath, 0);
		gbPlayerType = (BYTE)ptUnit->dwClassId;
		GameSetStandStillKeyHeld(FALSE);
		UIInitPanelFiles();
	}
	sgptControlUnit = ptUnit;
}

UNIT * __fastcall UnitGetPlayer(void)
{
	return sgptControlUnit;
}

UNIT * __fastcall UnitGetControlUnit(void)
{
	return sgptControlUnit;
}

BOOL __fastcall UnitTestNoControlUnitOrDead(void)
{
	if (!sgptControlUnit)
		return TRUE;
	return sgptControlUnit->dwMode == 17;
}

DWORD __fastcall UnitGetGfx(UNIT *ptUnit)
{
#line 1180
	D2ASSERT(ptUnit);
	return ptUnit->uGfx.hGFX;
}

void __fastcall UnitSetFirstShift(UNIT *ptUnit, DWORD dwFirstShift)
{
	GfxInfoSetFirstShift(UnitGetGfx(ptUnit), dwFirstShift);
}

DWORD __fastcall UnitGetFirstShift(UNIT *ptUnit)
{
	return GfxInfoGetFirstShift(UnitGetGfx(ptUnit));
}

void __fastcall UnitSetShift(UNIT *ptUnit, DWORD dwShift)
{
	GfxInfoSetShift(UnitGetGfx(ptUnit), dwShift);
}

DWORD __fastcall UnitGetShift(UNIT *ptUnit)
{
	return GfxInfoGetShift(UnitGetGfx(ptUnit));
}

BOOL __fastcall UnitTestPointOnWarpTile(UNIT *ptUnit, int nX, int nY)
{
	LVLWARPTXT *ptWarp;
	int nUnitX;
	int nUnitY;
	int nLeft;
	int nTop;
	DWORD hRoom;

#line 1225
	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	hRoom = UnitGetPathRoom_018(ptUnit);
	ptWarp = (LVLWARPTXT *)DungeonRoomGetUnitWarpDef_rgu(hRoom, ptUnit);
	if (!ptWarp)
		return FALSE;
	nUnitX = UnitGetX_ypi(ptUnit);
	nUnitY = UnitGetY_a1(ptUnit);
	DungeonCalcSubtileToScreen_fs(&nUnitX, &nUnitY);
	nLeft = ptWarp->SelectX + nUnitX;
	nTop = ptWarp->SelectY + nUnitY;
	if (nX < nLeft || nY < nTop || nX > ptWarp->SelectDX + nLeft || nY > ptWarp->SelectDY + nTop)
		return FALSE;
	return TRUE;
}

static BOOL __fastcall UnitTestSelectCorpseExplosion(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardB_2y6(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseRaise(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardF_x9n(ptUnit, 0);
}

static BOOL __fastcall UnitTestSelectCorpseRevive(UNIT *hControlUnit, UNIT *ptUnit)
{
	if (!ptUnit)
		return FALSE;
	if (!SkillsUnitTestGuardF_x9n(ptUnit, 0))
		return FALSE;
	if (!MonsterTestNotUniqueNorSuper(ptUnit))
		return FALSE;
	if (ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	return MonsterUnitGetTypeLocalIndex_82(ptUnit) != 78;
}

static BOOL __fastcall UnitTestSelectCorpsePotion(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardD_y4(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseGrimWard(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardE_u3t(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseItem(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardA_qhq(ptUnit);
}

BOOL __fastcall UnitTestSelectedUnit(UNIT *ptUnit)
{
	UNIT *ptSelected = SelectFindSelectedUnit();

	if (ptSelected && ptSelected->eType == UNIT_OBJECT && (((OBJECTSTXT *)ObjTblsGetObject_stg(ptSelected->dwClassId))->SubClass & 128))
		return FALSE;
	return SelectFindSelectedUnit() == ptUnit;
}

static __inline BOOL UnitTestPointOnHitBox(MONSTATS *ptMonStats, int nUnitX, int nUnitY, int nX, int nY)
{
	RECT tRect;
	POINT tPoint;

	tRect.top = ptMonStats->HitTestTop + nUnitY;
	tRect.left = ptMonStats->HitTestLeft + nUnitX;
	tRect.right = tRect.left + ptMonStats->HitTestWidth;
	tRect.bottom = tRect.top + ptMonStats->HitTestHeight;
	tPoint.x = nX;
	tPoint.y = nY;
	return PtInRect(&tRect, tPoint) != 0;
}

static __inline BOOL UnitTestPointOnObjectBox(UNIT *ptUnit, OBJECTSTXT *ptObjectData, int nX, int nY)
{
	int nUnitX;
	int nUnitY;
	int nLeft;
	int nTop;

	nUnitX = UnitGetX_ypi(ptUnit);
	nUnitY = UnitGetY_a1(ptUnit);
	DungeonCalcSubtileToScreen_fs(&nUnitX, &nUnitY);
	nLeft = ptObjectData->Left + nUnitX;
	nTop = ptObjectData->Top + nUnitY;
	if (nX < nLeft || nY < nTop || nX > ptObjectData->Width + nLeft || nY > ptObjectData->Height + nTop)
		return FALSE;
	return TRUE;
}

BOOL __fastcall UnitTestSelect(UNIT *ptUnit, int nX, int nY, BOOL fExact)
{
	CUNITBOX tBox;
	UNIT *hControlUnit;
	MONSTATS *ptMonStats;
	OBJECTSTXT *ptObjectData;
	DWORD eType;
	DWORD dwClass;
	DWORD dwMode;
	DWORD nAnimFrame;
	DWORD dwCount;
	DWORD dwControlClass;
	DWORD dwLeftSkill;
	DWORD dwRightSkill;
	BOOL fSelect;
	BOOL fFound;
	BOOL fPieces;
	int nCursorX;
	int nScroll;
	int nUnitX;
	int nUnitY;
	int i;
	DWORD dwPiece;

	nCursorX = CursorGetX();
	nScroll = ScrollGetSplit();
	if (nScroll == 1)
		return FALSE;
	if (nScroll == -160)
	{
		if (nCursorX >= 320)
			return FALSE;
	}
	else if (nScroll == 160 && nCursorX < 320)
		return FALSE;
	hControlUnit = sgptControlUnit;
	if (ptUnit->dwFlags0 & CUNITFLAG_CLIENTID)
		return FALSE;
	if (!UnitTestSelectEnemy(hControlUnit, ptUnit) && !UnitTestSelectPet(hControlUnit, ptUnit) && !UnitTestSelectAlly(hControlUnit, ptUnit))
		return FALSE;
	fSelect = FALSE;
	dwControlClass = hControlUnit->dwClassId;
	dwLeftSkill = SkillsGetNodeType_6k(UnitGetLeftSkill_y5(hControlUnit));
	dwRightSkill = SkillsGetNodeType_6k(UnitGetRightSkill_djr(hControlUnit));
	fFound = FALSE;
	for (i = 0; i < sgnSelect; i++)
	{
		if (dwControlClass == sgatSelect[i].dwClass && (dwLeftSkill == sgatSelect[i].dwSkill || dwRightSkill == sgatSelect[i].dwSkill))
		{
			fFound = TRUE;
			break;
		}
	}
	if (fFound && (!sgatSelect[i].pfnTest || sgatSelect[i].pfnTest(hControlUnit, ptUnit)))
	{
		if (ptUnit->dwFlags0 & CUNITFLAG_02)
			fSelect = TRUE;
		else if (ptUnit->eType == UNIT_MONSTER && UnitIsDead(ptUnit) && (ptUnit->dwFlags0 & CUNITFLAG_04))
			fSelect = TRUE;
	}
	else if (ptUnit->dwFlags0 & CUNITFLAG_02)
		fSelect = TRUE;
	if (!(ptUnit->dwFlags & 128))
		return FALSE;
	if (!fSelect)
		return FALSE;
	if (!fExact)
		return TRUE;
#line 1555
	D2ASSERT(ptUnit);
	dwMode = UnitGetAnimMode_ngb(ptUnit);
	dwClass = ptUnit->dwClassId;
	eType = ptUnit->eType;
	SkillsClearFlagIfMatched_ewe(ptUnit, &eType, &dwClass, &dwMode);
	ptObjectData = NULL;
	nUnitX = UnitGetScreenX_yb5(ptUnit);
	nUnitY = UnitGetScreenY_lew(ptUnit);
	switch (eType)
	{
	case UNIT_MONSTER:
		ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(GFXUTILUnitGetClass(ptUnit));
		if (ptMonStats->NoGfxHitTest)
			return UnitTestPointOnHitBox(ptMonStats, nUnitX, nUnitY, nX, nY);
		if (!GfxUnitTestPointOnPicture(ptUnit, nUnitX, nUnitY, nX, nY))
			return FALSE;
		break;
	case UNIT_PLAYER:
		if (!GfxUnitTestPointOnPicture(ptUnit, nUnitX, nUnitY, nX, nY))
			return FALSE;
		break;
	case UNIT_OBJECT:
		ptObjectData = (OBJECTSTXT *)ObjTblsGetObject_stg(dwClass);
		if (!GfxUnitTestPointOnPicture(ptUnit, nUnitX, nUnitY, nX, nY) && !ptObjectData->IsDoor && !ptObjectData->CollisionSubst)
			return FALSE;
		break;
	case UNIT_ITEM:
		if (ptUnit->dwMode != 3)
			return FALSE;
		if (UIGetState(13))
			return FALSE;
		break;
	case UNIT_ROOMTILE:
		return UnitTestPointOnWarpTile(ptUnit, nX, nY);
	}
	fPieces = FALSE;
	switch (eType)
	{
	case UNIT_PLAYER:
		fPieces = TRUE;
		break;
	case UNIT_MONSTER:
		ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(dwClass);
#line 1636
		D2ASSERT(ptMonStats);
		if (ptMonStats->TotalPieces > 1)
			fPieces = TRUE;
		break;
	case UNIT_OBJECT:
#line 1645
		D2ASSERT(ptObjectData);
		if (ptObjectData->IsDoor)
		{
			if (ptUnit->dwMode == 2 || ptUnit->dwMode == 4 || ptUnit->dwMode == 5)
				return UnitTestPointOnObjectBox(ptUnit, ptObjectData, nX, nY);
		}
		else if (ptObjectData->CollisionSubst)
			return UnitTestPointOnObjectBox(ptUnit, ptObjectData, nX, nY);
		if (ptObjectData->TotalPieces > 1)
			fPieces = TRUE;
		break;
	}
	UnitGetAnimFrameAndCount_34k(ptUnit, &nAnimFrame, &dwCount);
	tBox.nLeft = 0;
	tBox.nBottom = 0;
	tBox.nRight = 0;
	tBox.nTop = 0;
	if (fPieces)
	{
		for (dwPiece = 0; dwPiece < 16; dwPiece++)
		{
			if (UnitFindComponentBox(ptUnit, dwMode, dwPiece, nAnimFrame, &tBox, fPieces) && GFXUTILUnitTestComponentSelect(ptUnit, dwPiece) && nX >= tBox.nLeft && nX <= tBox.nRight && nY >= tBox.nTop && nY <= tBox.nBottom)
				return TRUE;
		}
		return FALSE;
	}
	if (!UnitFindComponentBox(ptUnit, dwMode, 1, nAnimFrame, &tBox, FALSE))
		return FALSE;
	if (nX < tBox.nLeft || nX > tBox.nRight || nY < tBox.nTop || nY > tBox.nBottom)
		return FALSE;
	return TRUE;
}

static BOOL __fastcall UnitFindComponentBox(UNIT *ptUnit, DWORD dwMode, DWORD dwComponent, DWORD nAnimFrame, CUNITBOX *ptBox, DWORD dwUnused6)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	D2CEL *hCel;
	int nBottom;
	int nGrow;
	int nOffsetX;
	int nOffsetY;
	int nSize;

	if (!(!GFXUTILDoesUnitUseComponent(ptUnit, dwComponent)))
	{
		memset(&tCelContext, 0, sizeof(tCelContext));
		if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, UnitGetPathFlagByte_l1(ptUnit), nAnimFrame, &dwOut, (BYTE)dwComponent, 0xFFFFFFFF))
			return FALSE;
		if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
			return FALSE;
		hCel = tCelContext.hCel;
		if (!hCel)
			return FALSE;
#line 1309
		D2ASSERT((UINT)nAnimFrame <= tCelContext.dwCelsPerDirection);
		ptBox->nLeft = D2CMPCelGetOffsetX(hCel) + UnitGetScreenX_yb5(ptUnit) - 12;
		ptBox->nRight = D2CMPCelGetWidth(hCel) + ptBox->nLeft + 24;
		nOffsetY = D2CMPCelGetOffsetY(hCel);
		ptBox->nBottom = nOffsetY + UnitGetScreenY_lew(ptUnit) + 12;
		ptBox->nTop = ptBox->nBottom - D2CMPCelGetHeight(hCel) - 24;
		nBottom = ptBox->nBottom;
		nSize = ptBox->nRight - ptBox->nLeft;
		if (nSize < 32)
		{
			ptBox->nLeft -= (32 - nSize) >> 1;
			ptBox->nRight = ((32 - nSize) >> 1) + ptBox->nRight;
		}
		nSize = nBottom - ptBox->nTop;
		if (nSize < 32)
		{
			nGrow = (32 - nSize) >> 1;
			ptBox->nBottom = nBottom + nGrow;
			ptBox->nTop -= nGrow;
		}
		nOffsetX = ParticleGetScreenX(ptUnit);
		nOffsetY = ParticleGetScreenY(ptUnit);
		nOffsetY += ParticleGetScreenHeight(ptUnit);
		ptBox->nLeft += nOffsetX;
		ptBox->nRight += nOffsetX;
		ptBox->nBottom += nOffsetY;
		ptBox->nTop += nOffsetY;
		return TRUE; }
	return FALSE;
}

BOOL __fastcall UnitIsPlayerOrMonster(UNIT *ptUnit)
{
#line 1717
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_PLAYER || ptUnit->eType == UNIT_MONSTER)
		return TRUE;
	return FALSE;
}

void __fastcall UnitSetTargetFromId(UNIT *ptUnit, DWORD eTOU, DWORD dwId)
{
	UnitSetTarget_xc(ptUnit, UnitGetFromId(dwId, eTOU));
}

void __fastcall UnitTurnToFollowed(UNIT *ptUnit, DWORD dwImmediate)
{
	UNIT *ptTarget = UnitFindPathTarget(ptUnit);
	PATH *hPath;

	if (ptTarget && ptTarget != ptUnit)
	{
		hPath = ptUnit->ptPath;
#line 1796
		D2ASSERT(hPath != NULL);
		PathTurnToSquare_rsj(hPath, UnitGetX_ypi(ptTarget), UnitGetY_a1(ptTarget), dwImmediate);
	}
}

void __fastcall UnitSetModeFacingControlUnit(UNIT *ptUnit)
{
	UNIT *hControlUnit = sgptControlUnit;
	PATH *hPath = ptUnit->ptPath;

#line 1813
	D2ASSERT(hPath != NULL);
	UnitSetMode_hny(ptUnit, 1);
	PathTurnToSquare_rsj(hPath, UnitGetX_ypi(hControlUnit), UnitGetY_a1(hControlUnit), 0);
}

void __fastcall UnitTurnControlUnitToUnit(UNIT *ptUnit)
{
	UNIT *hControlUnit = sgptControlUnit;
	PATH *hPath;

	if (hControlUnit && (hControlUnit->dwMode == 1 || hControlUnit->dwMode == 5))
	{
		hPath = hControlUnit->ptPath;
#line 1828
		D2ASSERT(hPath != NULL);
		PathTurnToSquare_rsj(hPath, UnitGetX_ypi(ptUnit), UnitGetY_a1(ptUnit), 0);
	}
}

BOOL __fastcall UnitTestPlayerModeForClick(UNIT *ptUnit, DWORD hSkill)
{
	if (INVENTORYGetCursorItem_nkc(ptUnit->ptInventory))
		goto denied;
	if (ptUnit->eType != UNIT_PLAYER)
		goto denied;
	switch (ptUnit->dwMode)
	{
	case 0:
	case 4:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 17:
	case 19:
		break;
	case 18:
		if (!hSkill)
			break;
		if (SkillsGetNodeType_6k(hSkill) != 41)
			break;
		if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) < 2560)
			break;
		return TRUE;
	default:
	allowed:
		return TRUE;
	case 13:
		if (ptUnit->dwClassId != 3)
			goto allowed;
		break;
	case 15:
	case 16:
		if (ptUnit->dwClassId != 4)
			goto allowed;
		break;
	}
denied:
	return FALSE;
}

DWORD __fastcall UnitGetControlRoom(void)
{
	if (sgptControlUnit)
		return UnitGetPathRoom_018(sgptControlUnit);
	return 0;
}

void __fastcall UnitUpdateObjects(void)
{
	UNIT **pptRow;
	UNIT *ptUnit;
	UNIT *ptNext;
	DWORD dwValue;
	int i;

	dwValue = EnvGetCycleValue_k5m(ghAct);
	if (dwValue == sgdwEnvCycleValue)
		return;
	sgdwEnvCycleValue = dwValue;
	pptRow = CUnitRow(sgaptUnit, UNIT_OBJECT);
	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = pptRow[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
#line 1932
			D2ASSERT(ptUnit->eType == UNIT_OBJECT);
			ObjectUpdateEnvEffect(ptUnit, 0);
		}
	}
	pptRow = CUnitRow(sgaptClientUnit, UNIT_OBJECT);
	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = pptRow[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
#line 1942
			D2ASSERT(ptUnit->eType == UNIT_OBJECT);
			ObjectUpdateEnvEffect(ptUnit, 0);
		}
	}
}

UNITPACKETS * __fastcall UnitGetPackets(UNIT *ptUnit)
{
#line 1957
	D2ASSERT(ptUnit);
	return (UNITPACKETS *)ptUnit->dwUnitPackets;
}

void __fastcall UnitSetPackets(UNIT *ptUnit, UNITPACKETS *ptPacket)
{
#line 1967
	D2ASSERT(ptUnit);
	ptUnit->dwUnitPackets = (DWORD)ptPacket;
}

void __fastcall UnitSetAlive(UNIT *ptUnit)
{
	ptUnit->dwFlags0 &= ~CUNITFLAG_DEAD;
	if (ptUnit->eType != UNIT_MONSTER)
		ptUnit->dwFlags0 |= CUNITFLAG_04;
	else if (((MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId))->bIsAtt)
		ptUnit->dwFlags0 |= CUNITFLAG_04;
}
void __fastcall UnitSetDead(UNIT *ptUnit)
{
	ptUnit->dwFlags0 |= CUNITFLAG_DEAD;
}

BOOL __fastcall UnitIsDead(UNIT *ptUnit)
{
	DWORD dwMode;

	if (ptUnit->dwFlags0 & CUNITFLAG_DEAD)
		return TRUE;
	dwMode = ptUnit->dwMode;
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		if (dwMode == 0 || dwMode == 17)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (dwMode == 0 || dwMode == 12)
			return TRUE;
		break;
	}
	return FALSE;
}

BOOL __fastcall UnitTestDrawnUnder(UNIT *ptUnit)
{
	DWORD dwMode = ptUnit->dwMode;
	BYTE bDrawUnder;

	switch (ptUnit->eType)
	{
	case UNIT_OBJECT:
		bDrawUnder = ((OBJECTSTXT *)ObjTblsGetObject_stg(ptUnit->dwClassId))->DrawUnder;
		if (bDrawUnder & 2)
			return TRUE;
		if (dwMode == 2 && (bDrawUnder & 1))
			return TRUE;
		break;
	case UNIT_ITEM:
		return dwMode == 3;
	case UNIT_MONSTER:
		if (!((MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId))->UnflatDead && dwMode == 12)
			return TRUE;
		break;
	case UNIT_PLAYER:
		if (dwMode == 17)
			return TRUE;
		break;
	case UNIT_MISSILE:
		if (ptUnit->dwFlags0 & CUNITFLAG_DEAD)
			return TRUE;
		break;
	}
	return FALSE;
}

UNIT * __fastcall UnitFindPathTarget(UNIT *ptUnit)
{
	PATH *hPath;

	UnitModeRemoveStaleTarget(ptUnit);
	hPath = ptUnit->ptPath;
#line 2114
	D2ASSERT(hPath);
	return (UNIT *)PathGetTarget_kx6(hPath);
}

void __fastcall UnitDestroyLight(UNIT *ptUnit)
{
	if (ptUnit->field_84)
	{
		DLightMapDestroyLight((LIGHT *)ptUnit->field_84);
		ptUnit->field_84 = 0;
	}
}

void __fastcall UnitWalkPlayers(PFNCUNIT pfnUnitFunction)
{
#line 2141
	D2ASSERT(pfnUnitFunction);
	{
		UNIT *ptUnit;
		UNIT *ptNext;
		int nRow;

		for (nRow = (int)&sgaptUnit[0]; nRow < (int)&sgaptUnit[128]; nRow += sizeof(UNIT *))
		{
			for (ptUnit = *(UNIT **)nRow; ptUnit; ptUnit = ptNext)
			{
				ptNext = CUnitNext(ptUnit);
				pfnUnitFunction(ptUnit);
			}
		}
	}
}

void __fastcall UnitWalkMonsters(PFNCUNIT pfnUnitFunction)
{
#line 2152
	D2ASSERT(pfnUnitFunction);
	{
		UNIT *ptUnit;
		UNIT *ptNext;
		int nRow;

		for (nRow = (int)&sgaptUnit[128]; nRow < (int)&sgaptUnit[256]; nRow += sizeof(UNIT *))
		{
			for (ptUnit = *(UNIT **)nRow; ptUnit; ptUnit = ptNext)
			{
				ptNext = CUnitNext(ptUnit);
				pfnUnitFunction(ptUnit);
			}
		}
	}
}

void __fastcall UnitWalkObjects(PFNCUNIT pfnUnitFunction)
{
#line 2163
	D2ASSERT(pfnUnitFunction);
	{
		UNIT *ptUnit;
		UNIT *ptNext;
		int nRow;

		for (nRow = (int)&sgaptUnit[256]; nRow < (int)&sgaptUnit[384]; nRow += sizeof(UNIT *))
		{
			for (ptUnit = *(UNIT **)nRow; ptUnit; ptUnit = ptNext)
			{
				ptNext = CUnitNext(ptUnit);
				pfnUnitFunction(ptUnit);
			}
		}
	}
}

const WORD * __fastcall UnitGetWarpLevelName(GAMEROOM *ptRoom, UNIT *ptUnit)
{
	DWORD dwLevel;
	DWORD dwClass;

	dwClass = ptUnit->dwClassId;
	dwLevel = DungeonRoomGetVisLevel_755(ptRoom, dwClass);
	if (dwLevel)
		return ((LEVELDATAREC *)LvlTblsGetLevelData_9zg(dwLevel))->wszLevelWarp;
	return NULL;
}

const WORD * __fastcall UnitGetName(UNIT *ptUnit)
{
	GAMEROOM **pptNear;
	DWORD dwNumNear;
	OBJECTUNITDATA *ptData;
	OBJECTSTXT *ptObject;
	GAMEROOM *ptRoom;
	UNIT *ptTile;
	const WORD *pwszName;
	DWORD dwString;
	DWORD i;

#line 2201
	D2ASSERT(ptUnit);
	{
		switch (ptUnit->eType)
		{
		case UNIT_OBJECT:
			ptObject = (OBJECTSTXT *)((OBJECTUNITDATA *)ptUnit->uTypeData)->ptClassInfo;
			if (ptObject->OpenWarp && ptUnit->dwMode == 2)
			{
				ptRoom = (GAMEROOM *)UnitGetPathRoom_018(ptUnit);
				for (ptTile = ptRoom->ptUnitFirst; ptTile; ptTile = ptTile->ptRoomNext)
				{
					if (ptTile->eType == UNIT_ROOMTILE)
						break;
				}
				if (ptTile)
					return UnitGetWarpLevelName(ptRoom, ptTile);
				DungeonRoomGetNear_tm2(ptRoom, &pptNear, &dwNumNear);
				for (i = 0; i < dwNumNear; i++)
				{
					if (pptNear[i] == ptRoom)
						continue;
					for (ptTile = pptNear[i]->ptUnitFirst; ptTile; ptTile = ptTile->ptRoomNext)
					{
						if (ptTile->eType == UNIT_ROOMTILE)
							break;
					}
					if (ptTile)
						return UnitGetWarpLevelName(pptNear[i], ptTile);
				}
			}
			ptData = (OBJECTUNITDATA *)ptUnit->uTypeData;
			ptObject = (OBJECTSTXT *)ptData->ptClassInfo;
			if (ptObject->IsDoor)
			{
				dwString = 3227;
				if (ptUnit->dwMode == 5 || ptUnit->dwMode == 4)
					dwString = 3228;
				else if (ptUnit->dwMode == 0)
					dwString = 3225;
				else if (ptUnit->dwMode == 6)
					dwString = 3229;
				return (const WORD *)D2LangStrGetStringByIndex(dwString);
			}
			if (UnitTestObjectSubclassBitZero_8(ptUnit))
				return (const WORD *)D2LangStrGetStringByIndex((WORD)(((OBJECTUNITDATA *)ptUnit->uTypeData)->field_04 + 3660));
			ptData = (OBJECTUNITDATA *)ptUnit->uTypeData;
			ptObject = (OBJECTSTXT *)ptData->ptClassInfo;
			if (ptObject->Lockable && (ptData->field_04 & 128))
				return (const WORD *)D2LangStrGetStringByIndex(3262);
			return ptObject->wszName;
		case UNIT_MONSTER:
			pwszName = MonsterGetName(CMonsterData(ptUnit));
			if (!D2LangUnicodestrlen(pwszName))
				return ((MONSTATS *)MonsterTblsGetStats_e3(ptUnit->dwClassId))->awName;
			return pwszName;
		case UNIT_ITEM:
			return ((ITEMSTXT *)ItemTblsGetItemStats_wb2(ptUnit->dwClassId))->wszName;
		case UNIT_PLAYER:
		case UNIT_MISSILE:
		case UNIT_ROOMTILE:
			return NULL;
		}
		return NULL; }
}

BOOL __fastcall UnitUpdateDrawColorCount(UNIT *ptUnit)
{
#line 2319
	D2ASSERT(ptUnit);
	if (!ptUnit->dwDrawColorCount)
		return FALSE;
	ptUnit->dwDrawColorCount--;
	return TRUE;
}

void __fastcall UnitSetDrawColorCount(UNIT *ptUnit)
{
#line 2340
	D2ASSERT(ptUnit);
	ptUnit->dwDrawColorCount = 3;
}

DWORD __fastcall UnitGetLightRadius(UNIT *ptUnit)
{
#line 2351
	D2ASSERT(ptUnit);
	return ptUnit->field_88;
}

void __fastcall UnitSetLightRadius(UNIT *ptUnit, DWORD dwValue)
{
#line 2362
	D2ASSERT(ptUnit);
	ptUnit->field_88 = dwValue;
}

static __inline BOOL UnitCarriesItem(UNIT *hUnit, UNIT *ptItem, UNIT *ptUnit)
{
	UNIT *hItem;
	DWORD dwNode;

	if (hUnit == ptUnit)
		return FALSE;
	if (ptUnit->ptInventory)
	{
		for (dwNode = (DWORD)INVENTORYGetCategoryListHead_3rh(ptUnit->ptInventory); dwNode; dwNode = INVENTORYNodeGetNext_0t(dwNode))
		{
			hItem = (UNIT *)INVENTORYNodeGetKeyA_omb(dwNode);
#line 2379
			D2ASSERT(hItem);
			if (hItem == ptItem)
				return TRUE;
		}
	}
	return FALSE;
}

static __inline BOOL UnitItemIsHeld(UNIT *hUnit, UNIT *ptItem)
{
	UNIT **pptRow;
	UNIT *ptUnit;
	DWORD eTOU;
	int i;

	pptRow = CUnitRow(sgaptUnit, UNIT_PLAYER);
	for (eTOU = UNIT_PLAYER; (int)eTOU < 2; eTOU++)
	{
		for (i = 0; i < CUNIT_LISTS; i++)
		{
			for (ptUnit = pptRow[i]; ptUnit; ptUnit = CUnitNext(ptUnit))
			{
				if (UnitCarriesItem(hUnit, ptItem, ptUnit))
					return TRUE;
			}
		}
		pptRow = CUnitRow(sgaptUnit, UNIT_MONSTER);
	}
	return FALSE;
}

void __fastcall UnitDestroyInventoryItems(UNIT *hUnit, BOOL fKeepHeld)
{
	DWORD dwInventory;
	DWORD dwNode;
	DWORD dwNext;
	UNIT *ptItem;
	UNIT *hRemovedItem;
	BOOL fDestroy;

#line 2415
	D2ASSERT(hUnit);
	dwInventory = hUnit->ptInventory;
	if (!dwInventory)
		return;
	for (dwNode = (DWORD)INVENTORYGetCategoryListHead_3rh(dwInventory); dwNode; dwNode = dwNext)
	{
		dwNext = INVENTORYNodeGetNext_0t(dwNode);
		ptItem = UnitGetFromId(INVENTORYNodeGetItemId_m7(dwNode), UNIT_ITEM);
		if (!ptItem)
			continue;
		fDestroy = TRUE;
		if (fKeepHeld)
			fDestroy = !UnitItemIsHeld(hUnit, ptItem);
		if (fDestroy)
		{
			if (INVENTORYNodeGetCategory_tm1(dwNode) == 3)
				ItemRemoveStatsFromUnit(ptItem, hUnit, 0, 1);
			hRemovedItem = (UNIT *)INVENTORYRemoveItem_vge(dwInventory, ptItem);
#line 2434
			D2ASSERT(hRemovedItem);
			UnitDestroyById(ptItem->dwId, ptItem->eType);
		}
		else
		{
			hRemovedItem = (UNIT *)INVENTORYRemoveItem_vge(dwInventory, ptItem);
#line 2438
			D2ASSERT(hRemovedItem);
		}
	}
}

void __fastcall UnitAddOverlay(UNIT *ptUnit, DWORD dwOverlay, DWORD dwFrames)
{
	int eSound;

	if (!ptUnit)
		return;
	if ((int)dwFrames > 0)
		GfxUnitAddOverlay(ptUnit, dwOverlay, 1, 0, dwFrames, 0, 0, 0);
	else
		GfxUnitAddOverlay(ptUnit, dwOverlay, 2, 0, 0, 0, 0, 0);
	switch (dwOverlay)
	{
	case 152:
		eSound = 384;
		break;
	case 151:
		eSound = 383;
		break;
	default:
		return;
	}
	SoundInstCreateOrReuse(eSound, ptUnit, 0, 0, 0);
}

BOOL __fastcall UnitTestSelectEnemy(UNIT *hControlUnit, UNIT *ptUnit)
{
	DWORD dwId = hControlUnit->dwId;
	DWORD dwUnitId = ptUnit->dwId;
	DWORD eType = hControlUnit->eType;
	DWORD eUnitType = ptUnit->eType;
	DWORD dwOwner;

	if (DungeonRoomIsTown_5b(UnitGetPathRoom_018(hControlUnit)))
	{
		if (ptUnit->eType == UNIT_PLAYER && UnitIsDead(ptUnit) && !RosterTestSelfOrLootAllowed(dwId, ptUnit->dwId))
			return FALSE;
		if (hControlUnit->eType == UNIT_PLAYER && ptUnit->eType == UNIT_MONSTER && RosterPetsGetOwnerId(ptUnit->dwId) != 0xFFFFFFFF && !UnitTestSelectPet(hControlUnit, ptUnit))
			return FALSE;
		return TRUE;
	}
	if (eType == UNIT_MONSTER)
	{
		dwOwner = RosterPetsGetOwnerId(dwId);
		if (dwOwner != 0xFFFFFFFF)
		{
			eType = UNIT_PLAYER;
			dwId = dwOwner;
		}
	}
	if (eUnitType == UNIT_MONSTER)
	{
		dwOwner = RosterPetsGetOwnerId(dwUnitId);
		if (dwOwner != 0xFFFFFFFF)
		{
			eUnitType = UNIT_PLAYER;
			dwUnitId = dwOwner;
		}
	}
	if (eType == eUnitType && dwId == dwUnitId)
		return FALSE;
	if (eType == UNIT_PLAYER && eUnitType == UNIT_PLAYER)
	{
		if (ptUnit->eType == UNIT_PLAYER && UnitIsDead(ptUnit) && RosterTestSelfOrLootAllowed(dwId, ptUnit->dwId))
			return TRUE;
		return PlayerListGetFlagsMasked(dwId, dwUnitId, 8);
	}
	if (eUnitType == UNIT_MONSTER)
	{
		if (MonsterTblsTestSecondIsSel_hg(ptUnit))
			return TRUE;
		if (MonsterTblsTestNeverSel_nu(ptUnit))
			return FALSE;
	}
	return !StatsUnitsTestSameAlignment_ed(hControlUnit, ptUnit);
}

BOOL __fastcall UnitTestSelectPet(UNIT *hControlUnit, UNIT *ptUnit)
{
	DWORD hSkill;
	BOOL fTarget = FALSE;
	BOOL fResult;

	if (!hControlUnit || !ptUnit)
		fResult = FALSE;
	else if (hControlUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		fResult = FALSE;
	else
	{
		hSkill = UnitGetLeftSkill_y5(hControlUnit);
		if (hSkill && ((SKILLSTXT *)DataTblsGetSkill_1br(SkillsGetNodeType_6k(hSkill)))->TargetPet)
			fTarget = TRUE;
		hSkill = UnitGetRightSkill_djr(hControlUnit);
		if (!(hSkill && ((SKILLSTXT *)DataTblsGetSkill_1br(SkillsGetNodeType_6k(hSkill)))->TargetPet) && !fTarget)
			fResult = FALSE;
		else
			fResult = RosterPetsGetOwnerId(ptUnit->dwId) == hControlUnit->dwId;
	}
	return fResult;
}

BOOL __fastcall UnitTestSelectAlly(UNIT *hControlUnit, UNIT *ptUnit)
{
	DWORD hSkill;
	DWORD dwUnitId;
	BOOL fTarget = FALSE;

	if (!hControlUnit || !ptUnit)
		return FALSE;
	if (hControlUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	hSkill = UnitGetLeftSkill_y5(hControlUnit);
	if (hSkill && ((SKILLSTXT *)DataTblsGetSkill_1br(SkillsGetNodeType_6k(hSkill)))->TargetAlly)
		fTarget = TRUE;
	hSkill = UnitGetRightSkill_djr(hControlUnit);
	if (!(hSkill && ((SKILLSTXT *)DataTblsGetSkill_1br(SkillsGetNodeType_6k(hSkill)))->TargetAlly) && !fTarget)
		return FALSE;
	dwUnitId = ptUnit->dwId;
	if (ptUnit->eType == UNIT_MONSTER)
	{
		dwUnitId = RosterPetsGetOwnerId(dwUnitId);
		if (dwUnitId == 0xFFFFFFFF)
			return FALSE;
	}
	return RosterTestSameParty(hControlUnit->dwId, dwUnitId) != 0;
}

void __fastcall UnitUpdatePathFromServer(UNIT *ptUnit)
{
	UNIT *ptServerUnit;
	PATH *ptServerPath;
	PATH *ptPath;
	DWORD hRoom;
	DWORD hSkill;
	DWORD hServerSkill;
	DWORD dwFlags;
	DWORD dwMode;
	DWORD dwServerMode;
	DWORD dwX;
	DWORD dwY;
	DWORD eType;
	DWORD dwId;

#line 2732
	D2ASSERT(gnGameType == GT_SINGLE_PLAYER);
	eType = ptUnit->eType;
	dwId = ptUnit->dwId;
	ptServerUnit = (UNIT *)D2gameDebugFindUnit(eType, dwId);
	if (!ptServerUnit)
		return;
	ptServerPath = ptServerUnit->ptPath;
	ptPath = ptUnit->ptPath;
	hRoom = UnitGetPathRoom_018(ptUnit);
	if (!hRoom)
		return;
	dwX = ptServerPath->tGameCoord.dwX >> 16;
	dwY = ptServerPath->tGameCoord.dwY >> 16;
	if (dwX != ptPath->tGameCoord.dwX >> 16 || dwY != ptPath->tGameCoord.dwY >> 16)
	{
		if (!DungeonFindRoomGame_pr(hRoom, dwX, dwY))
			return;
		StepPlaceUnit_g4h(ptPath, ptUnit, hRoom, dwX, dwY);
	}
	ptPath->tGameCoord.dwX = ptServerPath->tGameCoord.dwX;
	ptPath->tGameCoord.dwY = ptServerPath->tGameCoord.dwY;
	ptPath->tRoomTileCoord = ptServerPath->tRoomTileCoord;
	ptPath->dwStepIndex = ptServerPath->dwStepIndex;
	ptPath->dwNumSteps = ptServerPath->dwNumSteps;
	ptPath->dwRecalcCounter = ptServerPath->dwRecalcCounter;
	ptPath->tTargetCoord = ptServerPath->tTargetCoord;
	ptPath->tKeptTarget = ptServerPath->tKeptTarget;
	ptPath->tEndCoord = ptServerPath->tEndCoord;
	ptPath->dwTargetType = ptServerPath->dwTargetType;
	ptPath->dwTargetId = ptServerPath->dwTargetId;
	ptPath->field_67 = ptServerPath->field_67;
	ptPath->bTargetOffset = ptServerPath->bTargetOffset;
	ptPath->dwVelocity = ptServerPath->dwVelocity;
	ptPath->dwSavedVelocity = ptServerPath->dwSavedVelocity;
	ptPath->dwMaxVelocity = ptServerPath->dwMaxVelocity;
	ptPath->dwAccel = ptServerPath->dwAccel;
	ptPath->nAccelCounter = ptServerPath->nAccelCounter;
	ptPath->bDistMax = ptServerPath->bDistMax;
	ptPath->bSearchReach = ptServerPath->bSearchReach;
	ptPath->bStopDist = ptServerPath->bStopDist;
	ptPath->bRecalcDist = ptServerPath->bRecalcDist;
	ptPath->adwSteps[0] = ptServerPath->adwSteps[0];
	ptPath->nStepVectorX = ptServerPath->nStepVectorX;
	ptPath->nStepVectorY = ptServerPath->nStepVectorY;
	if (ptServerPath->dwNumSteps)
		memcpy(&ptPath->adwSteps[1], &ptServerPath->adwSteps[1], ptServerPath->dwNumSteps * sizeof(DWORD));
	if (ptServerPath->nSteps)
		memcpy(ptPath->atSavedSteps, ptServerPath->atSavedSteps, ptServerPath->nSteps * sizeof(DWORD));
	ptPath->nSteps = ptServerPath->nSteps;
	if (ptServerPath->eType != 8 && ptServerPath->eType != 11)
		ptPath->eType = ptServerPath->eType;
	if (ptServerPath->ePrevType != 8 && ptServerPath->ePrevType != 11)
		ptPath->ePrevType = ptServerPath->ePrevType;
	ptPath->ePrevType = ptServerPath->ePrevType;
	ptPath->dwUnitSize = ptServerPath->dwUnitSize;
	dwMode = ptUnit->dwMode;
	dwServerMode = ptServerUnit->dwMode;
	if (dwMode != dwServerMode)
	{
		switch (ptUnit->eType)
		{
		case UNIT_MONSTER:
			switch (dwServerMode)
			{
			case 15:
				switch (dwMode)
				{
				case 1:
					UnitSetMode_hny(ptUnit, 15);
					PathSetMoving_cdc(ptPath, 1);
				}
				break;
			case 2:
				switch (dwMode)
				{
				case 1:
					UnitSetMode_hny(ptUnit, 2);
					PathSetMoving_cdc(ptPath, 1);
				}
				break;
			case 1:
				switch (dwMode)
				{
				case 2:
				case 15:
					UnitSetMode_hny(ptUnit, 1);
					PathSetMoving_cdc(ptPath, 0);
				}
				break;
			}
			break;
		case UNIT_PLAYER:
			switch (dwServerMode)
			{
			case 2:
			case 6:
				switch (dwMode)
				{
				case 1:
				case 5:
					if (DungeonRoomIsTown_5b(UnitGetPathRoom_018(ptUnit)))
						UnitSetMode_hny(ptUnit, 6);
					else
						UnitSetMode_hny(ptUnit, 2);
					PathSetMoving_cdc(ptPath, 1);
				}
				break;
			case 3:
				switch (dwMode)
				{
				case 1:
				case 5:
					UnitSetMode_hny(ptUnit, 3);
					PathSetMoving_cdc(ptPath, 1);
				}
				break;
			case 1:
			case 5:
				switch (dwMode)
				{
				case 2:
				case 3:
				case 6:
					if (DungeonRoomIsTown_5b(UnitGetPathRoom_018(ptUnit)))
						UnitSetMode_hny(ptUnit, 5);
					else
						UnitSetMode_hny(ptUnit, 1);
					PathSetMoving_cdc(ptPath, 0);
				}
				break;
			case 18:
				break;
			default:
				if (dwMode != 19)
				{
					hSkill = UnitGetSkillThirdCached_ej(ptUnit);
					hServerSkill = UnitGetSkillThirdCached_ej(ptServerUnit);
					if (!hSkill)
						break;
					if (hServerSkill && (SkillsGetNodeFlags_65h(hServerSkill) & 1) && !(SkillsGetNodeFlags_65h(hServerSkill) & 2))
						break;
					dwFlags = SkillsGetNodeFlags_65h(hSkill);
					if (!(dwFlags & 1))
						break;
					SkillsSetNodeFlags_w1(hSkill, dwFlags | 2);
					break;
				}
				UnitSetMode_hny(ptUnit, dwServerMode);
				PathSetMoving_cdc(ptPath, 0);
			}
			break;
		}
	}
	PathUnitSetPeriodicRecalc_l9c(ptUnit, 0);
}
