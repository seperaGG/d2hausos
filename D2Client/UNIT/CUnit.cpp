#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\CUnit.cpp"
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
#line 128
	D2ASSERT(ptUnit);
	if (ptUnit->dwFlags & 1024)
	{
		if (ptUnit->dwLinkedUnitType == UNIT_MISSILE)
			return UnitGetFromClientId(ptUnit->dwLinkedUnitId, UNIT_MISSILE);
		return UnitGetFromId(ptUnit->dwLinkedUnitId, ptUnit->dwLinkedUnitType);
	}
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
		hUnitRoom = UnitGetPathRoom(hControlUnit);
		hFindRoom = (DWORD)D2CommonDungeonFindRoomGame(hUnitRoom, nX, nY);
		if (hFindRoom)
			return hFindRoom;
	}
	hFindRoom = (DWORD)DungeonActFindRoomByPoint(ghAct, nX, nY);
	if (hFindRoom)
		return hFindRoom;
	SStrPrintf(szMessage, sizeof(szMessage), "Unable to find room for unit...  hControlUnit:%8x  hUnitRoom:%8x  ghAct:%8x  nX:%d  nY:%d", hControlUnit, hUnitRoom, ghAct, nX, nY);
#line 277
	D2WARNMSG(szMessage);
	D2ASSERT(hFindRoom);
	return hFindRoom;
}

void __fastcall UnitWarpToPoint(UNIT *hUnit, int nX, int nY, DWORD dwArg4)
{

	UNIT *hControlUnit = sgptControlUnit;
	DWORD hRoom;
	PATH *hPath;
	DWORD hSkill;
	DWORD dwSkill;
	DWORD dwMode;
	BOOL fRet;
	DWORD hOldRoom;

	if (hUnit == hControlUnit)
		SelectClear();
	hRoom = UnitFindRoom(nX, nY);
	hPath = hUnit->ptPath;
#line 319
	D2ASSERT(hPath);
#line 321
	D2ASSERTMSG(!nX || !nY || hRoom, "Tried to warp to a room we didn't know about");
	if (UnitIsDead(hUnit))
		return;
	if (hUnit == hControlUnit)
	{
		hOldRoom = UnitGetPathRoom(hUnit);
		if (hOldRoom)
		{
			hSkill = UnitGetSkillThirdCached(hUnit);
			if (hSkill && ((dwSkill = D2CommonSkillsGetNodeType(hSkill)) == 54 || dwSkill == 275))
				dwArg4 = FALSE;
			else if (dwArg4)
			{
#line 342
				D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
				DWallStartCover();
			}
		}
		if (hRoom)
		{
			DungeonRoomUpdateDoors(hRoom, nX, nY, hOldRoom != hRoom);
			D2GfxSetPerspectiveAllowed(!LvlTblsGetNoPer(D2CommonDungeonRoomGetLevelId(hRoom)));
			if (hOldRoom)
			{
				LEVELDATAREC *ptOldLevel = (LEVELDATAREC *)LvlTblsGetLevelData(D2CommonDungeonRoomGetLevelId(hOldRoom));
				LEVELDATAREC *ptLevel = (LEVELDATAREC *)LvlTblsGetLevelData(D2CommonDungeonRoomGetLevelId(hRoom));
				if (ptOldLevel->Pal != ptLevel->Pal)
				{
					D2WinPaletteSetAct(ptLevel->Pal);
					D2CMPPalShiftSetLevel(ptLevel->Pal);
				}
			}
		}
	}
	fRet = StepTeleportUnit(hPath, hUnit, hRoom, nX, nY);
	if (!fRet)
	{ GAMECOORD tCoord;
		tCoord.dwX = nX;
		tCoord.dwY = nY;
		int nSize = UnitGetSizeX(hUnit);
		(void)CollisnFindSpawnPointNear(hRoom, &tCoord, nSize, 7177, 1);
		fRet = StepPlaceUnit(hPath, hUnit, hRoom, tCoord.dwX, tCoord.dwY);
	}
#line 386
	D2ASSERT(fRet);
	UIAutomapSetSkipFrames();
	if (hUnit == hControlUnit)
		EnvResetSplashesAndBubbles(dwArg4);
	if (hUnit->eType == UNIT_PLAYER)
	{
		dwMode = hUnit->dwMode;
		if (UnitGetPathRoom(hUnit))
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

#line 519
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	return UnitInit(ptUnit, dwId, dwClass, nX, nY, eTOU, dwItemMode, 0);
}

static UNIT * __fastcall UnitInit(UNIT *ptUnit, DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bObjectMode)
{
	DWORD hRoom;
	DWORD dwSeed;

	if (GameIsExpansion())
		ptUnit->dwFlags |= 33554432;
	else
		ptUnit->dwFlags &= ~33554432;
	ptUnit->eType = eTOU;
	ptUnit->dwClassId = dwClass;
	ptUnit->dwId = dwId;
	ptUnit->field_f4 = 0;
	ptUnit->dwMemPool = 0;
	hRoom = 0;
	if (nX || nY)
	{
		hRoom = UnitFindRoom(nX, nY);
		ptUnit->bAct = DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(hRoom));
		ptUnit->ptAct = (struct ACT *)ghAct;
	}
	SeedInit(&ptUnit->tSeed);
	if (eTOU == UNIT_ITEM)
	{
		ITEMSCreateItemData(0, ptUnit);
		ITEMSAdvanceItemSeed(ptUnit);
	}
	if (hRoom)
	{
		dwSeed = D2CommonSeedNext(&((GAMEROOM *)hRoom)->tSeed);
		ptUnit->dwInitSeed = dwSeed;
		SeedSet(&ptUnit->tSeed, dwSeed);
	}
	switch (eTOU)
	{
	case UNIT_PLAYER:
		PlayerCreate(ptUnit, hRoom, nX, nY);
		break;
	case UNIT_MONSTER:
#line 475
		D2ASSERT(eTOU != UNIT_MONSTER);
		break;
	case UNIT_OBJECT:
		UnitAllocAuxBlock(ptUnit);
		ObjectCreate(ptUnit, hRoom, nX, nY, dwClass, bObjectMode);
		break;
	case UNIT_ITEM:
		UnitAllocAuxBlock(ptUnit);
		ItemChangeMode(ptUnit, hRoom, nX, nY, dwItemMode, 1);
		break;
	case UNIT_MISSILE:
		MissileCreateUnitData(ptUnit, hRoom, nX, nY, dwClass);
		break;
	case UNIT_ROOMTILE:
		UnitAllocAuxBlock(ptUnit);
		ptUnit->dwFlags0 |= CUNITFLAG_20 | CUNITFLAG_02;
		UnitInitPosition(0, ptUnit, hRoom, nX, nY);
		UnitSetCollision(ptUnit, hRoom, nX, nY);
		AddUnitToRoom(ptUnit, hRoom);
		break;
	}
	if (eTOU != UNIT_ROOMTILE)
		UnitInitGFX(ptUnit);
	if (eTOU == UNIT_PLAYER || eTOU == UNIT_MONSTER)
		UnitUpdateAnimRate(ptUnit);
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
#line 415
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
#line 153
		D2ASSERT(!UnitGetFromClientId(ptUnit->dwId, ptUnit->eType));
	}
	else
	{
		if (UnitGetFromId(ptUnit->dwId, ptUnit->eType))
			return FALSE;
#line 162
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
#line 87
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

#line 530
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit = UnitInit(ptUnit, dwId, dwClass, nX, nY, UNIT_PLAYER, 0, 0);
	if (ptUnit)
		UnitSetPlayerName(ptUnit, pbArg5);
	return ptUnit;
}

UNIT * __fastcall UnitCreateObject(DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bMode, BYTE bArg8)
{
	UNIT *ptUnit;
	int i;

	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit = UnitInit(ptUnit, dwId, dwClass, nX, nY, eTOU, dwItemMode, bMode);
	if (ptUnit)
	{
		((OBJECTUNITDATA *)ptUnit->uTypeData)->field_04 = bArg8;
		if (UnitTestObjectSubclassBitZero(ptUnit))
			ObjectCreateShrine(ptUnit);
	}
	return ptUnit;
}

void __fastcall QuestsFXOnMonster521Create(UNIT *ptUnit);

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
	int nClass;

	if (ptArgs->dwId == RosterPetsFindFirstOfKind(sgptControlUnit, 7, TRUE))
	{
		ptUnit = UnitListFind(&sgaptUnit[UNIT_MONSTER << 7], ptArgs->dwId & 127, ptArgs->dwId, UNIT_MONSTER);
		if (ptUnit)
		{
			GfxDestroyUnitInfo(ptUnit);
			UnitInitGFX(ptUnit);
			UnitSetMode(ptUnit, ptArgs->dwMode);
			return ptUnit;
		}
	}
#line 655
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
	SeedInit(&ptUnit->tSeed);
	if (hRoom)
		ptUnit->dwInitSeed = D2CommonSeedNext(&((GAMEROOM *)hRoom)->tSeed);
	SeedSet(&ptUnit->tSeed, ptUnit->dwInitSeed);
	ptMonData = MonsterCreateData((WORD)ptArgs->dwFlags);
	ptUnit->uTypeData = (DWORD)ptMonData;
	pdwAiId = MonsterGetAiIdSlot(MonsterGetAi(ptMonData));
	*pdwAiId = ptArgs->dwPlayerId;
	ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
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
	PathSetStopDistance(ptUnit->ptPath, ptMonStats->bMeleeRng);
	UnitInitGFX(ptUnit);
	nClass = ptUnit->dwClassId;
	switch (nClass)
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
		nOverlay = nClass - 179;
		GfxUnitAddOverlay(ptUnit, nOverlay, 4, 0, nOverlay + 3, 0, 0, 0);
		break;
	case 406:
		ParticleCreateOnUnit(ptUnit);
		ParticleSetPlace(ptUnit, 0, 0, -55);
		ParticleSetSpeed(ptUnit, 0, 0, 1, 1);
		ParticleSetEnd(ptUnit, 0, 0, 50, 0);
		ParticleSetEndFromBelow(ptUnit, 1);
		break;
	case 417:
	case 418:
		if (ptUnit)
			GfxUnitAddOverlay(ptUnit, 270, 2, 0, 0, 0, 0, 0);
		break;
	case 521:
		QuestsFXOnMonster521Create(ptUnit);
		break;
	case 543:
		GfxUnitAddOverlay(ptUnit, 275, 3, 0, 0, 0, 0, 0);
		break;
	}
	nRun = MonsterTblsGetRun(ptUnit->dwClassId, &nRunCount, &nRunIndex);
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
	case 543:
	case 544:
	case 570:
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
	case 479:
		if (MonsterIsSuperUnique(ptUnit))
			nShift = 7;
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
	if (MonsterGetDexDamageKind(ptCreated))
		ptCreated->ptInventory = (DWORD)INVENTORYCreate(0, ptCreated->dwId, UNIT_MONSTER, ptCreated->dwClassId, 0);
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
#line 817
	ptUnit = (UNIT *)D2ALLOC2(sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit->dwMemPool = 0;
	ptUnit->dwFlags0 |= CUNITFLAG_400000 | CUNITFLAG_CLIENTID;
	return UnitInit(ptUnit, sgdwLastClientId, dwClass, nX, nY, eTOU, dwItemMode, 0);
}

void __fastcall UnitAdjustRoomPlayerUnits(UNIT *ptUnit, BYTE bOld, BYTE bBNew)
{
	int bOldI = bOld; int bNew = bBNew; DWORD hRoom;

	if (ptUnit->eType == UNIT_MONSTER && bOldI != bNew)
	{
		hRoom = UnitGetPathRoom(ptUnit);
		if (hRoom)
		{
			if (!bNew)
				DungeonRoomIncPlayerUnits(hRoom);
			else if (!bOldI)
				DungeonRoomDecPlayerUnits(hRoom);
			PathResetCollisionPattern(ptUnit);
		}
	}
}

void __fastcall UnitCreateRoomPresets(GAMEROOM *ptRoom)
{
	GAMERECT atRect[2];
	PRESETUNIT *ptPreset;

	for (ptPreset = (PRESETUNIT *)DungeonRoomGetPresetUnits(ptRoom); ptPreset; ptPreset = ptPreset->ptNext)
	{
		if ((BYTE)ptPreset->dwFlags & 1)
		{
			D2CommonDungeonRoomCopyRects(ptRoom, atRect);
			UnitCreateWithClientId(ptPreset->nClassId, ptPreset->nX + atRect[0].nX, ptPreset->nY + atRect[0].nY, ptPreset->nUnitType, ptPreset->nMode);
		}
	}
}

static void __fastcall UnitFree(UNIT *ptUnit)
{
	DWORD dwLight;

	UnitDestroyLight(ptUnit);
	dwLight = SkillsExchangeSelected(ptUnit, 0);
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
		UnitFreeAuxBlock(ptUnit);
		break;
	case UNIT_OBJECT:
		if (ptUnit->ptChatNode)
		{
			UITextFreeChatNode(ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
		}
		ObjectDestroy(ptUnit);
		UnitFreeAuxBlock(ptUnit);
		UnitSndRemoveInstances(ptUnit, 1);
		break;
	case UNIT_MISSILE:
		MissileDestroyUnit(ptUnit);
		break;
	case UNIT_ROOMTILE:
		if (ghAct)
			UnitRoomRemoveUnit(ptUnit);
		UnitFreeAuxBlock(ptUnit);
		break;
	}
	if (ptUnit->eType == UNIT_ITEM)
		ITEMSFreeItemData(0, ptUnit);
	SCmdFreeUnitPackets(ptUnit);
	if (ptUnit == sgptControlUnit)
	{
		if (sgptControlUnit)
			UIShutdownPanelFiles();
		sgptControlUnit = NULL;
	}
	if (ptUnit)
	{
#line 966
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
			ptUnit = sgaptUnit[(sgaeFreeOrder[nType] << 7) + i];
			while (ptUnit)
			{
				ptNext = CUnitNext(ptUnit);
				UnitFree(ptUnit);
				ptUnit = ptNext;
				sgaptUnit[(sgaeFreeOrder[nType] << 7) + i] = ptUnit;
			}
		}
	}
	for (nType = 0; nType < CUNIT_TYPES; nType++)
	{
		for (i = 0; i < CUNIT_LISTS; i++)
		{
			ptUnit = sgaptClientUnit[(sgaeFreeOrder[nType] << 7) + i];
			while (ptUnit)
			{
				ptNext = CUnitNext(ptUnit);
				UnitFree(ptUnit);
				ptUnit = ptNext;
				sgaptClientUnit[(sgaeFreeOrder[nType] << 7) + i] = ptUnit;
			}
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
	StatsUnitClearFieldEc(ptUnit);
}

void __fastcall UnitChangeControlUnit(UNIT *ptUnit)
{
	if (sgptControlUnit)
		UIShutdownPanelFiles();
	if (ptUnit)
	{
		PathSetFacingImmediate(ptUnit->ptPath, 0);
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

BOOL __fastcall UnitIsPlayerOrMonster(UNIT *ptUnit)
{
#line 1815
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_PLAYER || ptUnit->eType == UNIT_MONSTER)
		return TRUE;
	return FALSE;
}

BOOL __fastcall UnitTestNoControlUnitOrDead(void)
{
	if (!sgptControlUnit)
		return TRUE;
	return sgptControlUnit->dwMode == 17;
}

DWORD __fastcall UnitGetGfx(UNIT *ptUnit)
{
	if (!ptUnit)
		return 0;
	return ptUnit->uGfx.hGFX;
}

UNIT * __fastcall UnitGetControlUnit(void)
{
	return sgptControlUnit;
}

void __fastcall UnitSetFirstShift(UNIT *hUnit, DWORD dwFirstShift)
{
#line 1283
	D2ASSERT(hUnit);
	GfxInfoSetFirstShift(hUnit->uGfx.hGFX, dwFirstShift);
}

DWORD __fastcall UnitGetFirstShift(UNIT *hUnit)
{
#line 1292
	D2ASSERT(hUnit);
	return GfxInfoGetFirstShift(hUnit->uGfx.hGFX);
}

void __fastcall UnitSetShift(UNIT *hUnit, DWORD dwShift)
{
#line 1301
	D2ASSERT(hUnit);
	GfxInfoSetShift(hUnit->uGfx.hGFX, dwShift);
}

DWORD __fastcall UnitGetShift(UNIT *hUnit)
{
#line 1310
	D2ASSERT(hUnit);
	return GfxInfoGetShift(hUnit->uGfx.hGFX);
}

BOOL __fastcall UnitTestPointOnWarpTile(UNIT *ptUnit, int nX, int nY)
{
	LVLWARPTXT *ptWarp;
	int nUnitX;
	int nUnitY;
	int nLeft;
	int nTop;
	DWORD hRoom;

	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	hRoom = UnitGetPathRoom(ptUnit);
	ptWarp = (LVLWARPTXT *)DungeonRoomGetUnitWarpDef(hRoom, ptUnit);
	if (!ptWarp)
		return FALSE;
	nUnitX = D2CommonUnitGetX(ptUnit);
	nUnitY = D2CommonUnitGetY(ptUnit);
	DungeonCalcSubtileToScreen(&nUnitX, &nUnitY);
	nLeft = ptWarp->SelectX + nUnitX;
	nTop = ptWarp->SelectY + nUnitY;
	if (nX < nLeft || nY < nTop || nX > ptWarp->SelectDX + nLeft || nY > ptWarp->SelectDY + nTop)
		return FALSE;
	return TRUE;
}

static BOOL __fastcall UnitTestSelectCorpseExplosion(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardB(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseRaise(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardF(ptUnit, 0);
}

static BOOL __fastcall UnitTestSelectCorpseRevive(UNIT *hControlUnit, UNIT *ptUnit)
{
	if (!ptUnit)
		return FALSE;
	if (!SkillsUnitTestGuardF(ptUnit, 0))
		return FALSE;
	if (!MonsterTestNotUniqueNorSuper(ptUnit))
		return FALSE;
	if (ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	return MonsterUnitGetTypeLocalIndex(ptUnit) != 78;
}

static BOOL __fastcall UnitTestSelectCorpsePotion(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardD(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseGrimWard(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardE(ptUnit);
}

static BOOL __fastcall UnitTestSelectCorpseItem(UNIT *hControlUnit, UNIT *ptUnit)
{
	return SkillsUnitTestGuardA(ptUnit);
}

BOOL __fastcall UnitTestSelectedUnit(UNIT *ptUnit)
{
	UNIT *ptSelected = SelectFindSelectedUnit();

	if (ptSelected && ptSelected->eType == UNIT_OBJECT && (((OBJECTSTXT *)ObjTblsGetObject(ptSelected->dwClassId))->SubClass & 128))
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

	nUnitX = D2CommonUnitGetX(ptUnit);
	nUnitY = D2CommonUnitGetY(ptUnit);
	DungeonCalcSubtileToScreen(&nUnitX, &nUnitY);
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
	DWORD dwLeftSkill;
	DWORD dwRightSkill;
	BOOL fSelect;
	BOOL fFound;
	BOOL fPieces;
	int nCursorX;
	int nUnitX;
	int nUnitY;
	int i;
	DWORD dwPiece;

	nCursorX = CursorGetX();
	switch (ScrollGetSplit())
	{
	case 1:
		if (nCursorX >= gnScreenWidth / 2)
			return FALSE;
		break;
	case 2:
		if (nCursorX < gnScreenWidth / 2)
			return FALSE;
		break;
	case 3:
		return FALSE;
	}
	hControlUnit = sgptControlUnit;
	if (ptUnit->dwFlags0 & CUNITFLAG_CLIENTID)
		return FALSE;
	if (!UnitTestSelectEnemy(hControlUnit, ptUnit) && !UnitTestSelectPet(hControlUnit, ptUnit) && !UnitTestSelectAlly(hControlUnit, ptUnit))
		return FALSE;
	fSelect = FALSE;
	fFound = FALSE;
	if (ptUnit->eType == UNIT_MONSTER)
	{
		dwLeftSkill = D2CommonSkillsGetNodeType(UnitGetLeftSkill(hControlUnit));
		dwRightSkill = D2CommonSkillsGetNodeType(UnitGetRightSkill(hControlUnit));
		for (i = 0; i < sgnSelect; i++)
		{
			if (dwLeftSkill == sgatSelect[i].dwSkill || dwRightSkill == sgatSelect[i].dwSkill)
			{
				fFound = TRUE;
				break;
			}
		}
	}
	if (fFound && (!sgatSelect[i].pfnTest || sgatSelect[i].pfnTest(hControlUnit, ptUnit)))
	{
		if ((ptUnit->dwFlags0 & CUNITFLAG_02) || (ptUnit->eType == UNIT_MONSTER && UnitIsDead(ptUnit) && (ptUnit->dwFlags0 & CUNITFLAG_04)))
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
#line 1665
	D2ASSERT(ptUnit);
	dwMode = UnitGetAnimMode(ptUnit);
	dwClass = ptUnit->dwClassId;
	eType = ptUnit->eType;
	SkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	ptObjectData = NULL;
	nUnitX = UnitGetScreenX(ptUnit);
	nUnitY = UnitGetScreenY(ptUnit);
	switch (eType)
	{
	case UNIT_MONSTER:
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(GFXUTILUnitGetClass(ptUnit));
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
		ptObjectData = (OBJECTSTXT *)ObjTblsGetObject(dwClass);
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
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(dwClass);
#line 1746
		D2ASSERT(ptMonStats);
		if (ptMonStats->TotalPieces > 1)
			fPieces = TRUE;
		break;
	case UNIT_OBJECT:
#line 1755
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
	UnitGetAnimFrameAndCount(ptUnit, &nAnimFrame, &dwCount);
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
		if (!GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, UnitGetPathFlagByte(ptUnit), nAnimFrame, &dwOut, (BYTE)dwComponent, 0xFFFFFFFF))
			return FALSE;
		if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
			return FALSE;
		hCel = tCelContext.hCel;
		if (!hCel)
			return FALSE;
#line 1407
		D2ASSERT((UINT)nAnimFrame <= tCelContext.dwCelsPerDirection);
		ptBox->nLeft = D2CMPCelGetOffsetX(hCel) + UnitGetScreenX(ptUnit) - 12;
		ptBox->nRight = D2CMPCelGetWidth(hCel) + ptBox->nLeft + 24;
		nOffsetY = D2CMPCelGetOffsetY(hCel);
		ptBox->nBottom = nOffsetY + UnitGetScreenY(ptUnit) + 12;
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

void __fastcall UnitSetTargetFromId(UNIT *ptUnit, DWORD eTOU, DWORD dwId)
{
	UnitSetTarget(ptUnit, UnitGetFromId(dwId, eTOU));
}

void __fastcall UnitTurnToFollowed(UNIT *ptUnit, DWORD dwImmediate)
{
	UNIT *ptTarget = UnitFindPathTarget(ptUnit);
	PATH *hPath;

	if (ptTarget && ptTarget != ptUnit)
	{
		hPath = ptUnit->ptPath;
#line 1906
		D2ASSERT(hPath != NULL);
		PathTurnToSquare(hPath, D2CommonUnitGetX(ptTarget), D2CommonUnitGetY(ptTarget), dwImmediate);
	}
}

void __fastcall UnitSetModeFacingControlUnit(UNIT *ptUnit)
{
	UNIT *hControlUnit = sgptControlUnit;
	PATH *hPath = ptUnit->ptPath;

#line 1923
	D2ASSERT(hPath != NULL);
	UnitSetMode(ptUnit, 1);
	PathTurnToSquare(hPath, D2CommonUnitGetX(hControlUnit), D2CommonUnitGetY(hControlUnit), 0);
}

void __fastcall UnitTurnControlUnitToUnit(UNIT *ptUnit)
{
	UNIT *hControlUnit = sgptControlUnit;
	PATH *hPath;

	if (hControlUnit && (hControlUnit->dwMode == 1 || hControlUnit->dwMode == 5))
	{
		hPath = hControlUnit->ptPath;
#line 1938
		D2ASSERT(hPath != NULL);
		PathTurnToSquare(hPath, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 0);
	}
}

BOOL __fastcall UnitTestPlayerModeForClick(UNIT *ptUnit, DWORD hSkill)
{
	if (INVENTORYGetCursorItem(ptUnit->ptInventory))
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
		switch (D2CommonSkillsGetNodeType(hSkill))
		{
		case 266:
			if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) < 3328)
				goto denied;
			return TRUE;
		case 41:
		case 230:
			if ((int)(ptUnit->nSeqPos & 0xFFFFFF00) < 2560)
				goto denied;
			return TRUE;
		}
		break;
	default:
	allowed:
		return TRUE;
	case 13:
		if (ptUnit->dwClassId != 3)
			goto allowed;
		break;
	case 14:
		if (ptUnit->dwClassId != 6)
			goto allowed;
		break;
	case 15:
	case 16:
		if (ptUnit->dwClassId != 4 && ptUnit->dwClassId != 6 && ptUnit->dwClassId != 5)
			goto allowed;
		break;
	}
denied:
	return FALSE;
}

DWORD __fastcall UnitGetControlRoom(void)
{
	if (sgptControlUnit)
		return UnitGetPathRoom(sgptControlUnit);
	return 0;
}

void __fastcall UnitUpdateObjects(void)
{
	UNIT **pptRow;
	UNIT *ptUnit;
	UNIT *ptNext;
	DWORD dwValue;
	int i;

	dwValue = EnvGetCycleValue(ghAct);
	if (dwValue == sgdwEnvCycleValue)
		return;
	sgdwEnvCycleValue = dwValue;
	pptRow = CUnitRow(sgaptUnit, UNIT_OBJECT);
	for (i = 0; i < CUNIT_LISTS; i++)
	{
		for (ptUnit = pptRow[i]; ptUnit; ptUnit = ptNext)
		{
			ptNext = CUnitNext(ptUnit);
#line 2059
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
			D2ASSERT(ptUnit->eType == UNIT_OBJECT);
			ObjectUpdateEnvEffect(ptUnit, 0);
		}
	}
}

UNITPACKETS * __fastcall UnitGetPackets(UNIT *ptUnit)
{
#line 2084
	D2ASSERT(ptUnit);
	return (UNITPACKETS *)ptUnit->dwUnitPackets;
}

void __fastcall UnitSetPackets(UNIT *ptUnit, UNITPACKETS *ptPacket)
{
#line 2094
	D2ASSERT(ptUnit);
	ptUnit->dwUnitPackets = (DWORD)ptPacket;
}

void __fastcall UnitSetAlive(UNIT *ptUnit)
{
	ptUnit->dwFlags0 &= ~CUNITFLAG_DEAD;
	if (ptUnit->eType != UNIT_MONSTER)
		ptUnit->dwFlags0 |= CUNITFLAG_04;
	else if (((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->bIsAtt)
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
		bDrawUnder = ((OBJECTSTXT *)ObjTblsGetObject(ptUnit->dwClassId))->DrawUnder;
		if (bDrawUnder & 2)
			return TRUE;
		if (dwMode == 2 && (bDrawUnder & 1))
			return TRUE;
		break;
	case UNIT_ITEM:
		return dwMode == 3;
	case UNIT_MONSTER:
		if (!((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->UnflatDead && dwMode == 12)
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
#line 2241
	D2ASSERT(hPath);
	return (UNIT *)PathGetTarget(hPath);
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
#line 2268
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
#line 2279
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
#line 2290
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
	dwLevel = DungeonRoomGetVisLevel(ptRoom, dwClass);
	if (dwLevel)
		return ((LEVELDATAREC *)LvlTblsGetLevelData(dwLevel))->wszLevelWarp;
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

#line 2328
	D2ASSERT(ptUnit);
	{
		switch (ptUnit->eType)
		{
		case UNIT_OBJECT:
			ptObject = (OBJECTSTXT *)((OBJECTUNITDATA *)ptUnit->uTypeData)->ptClassInfo;
			if (ptObject->OpenWarp && ptUnit->dwMode == 2)
			{
				ptRoom = (GAMEROOM *)UnitGetPathRoom(ptUnit);
				for (ptTile = ptRoom->ptUnitFirst; ptTile; ptTile = ptTile->ptRoomNext)
				{
					if (ptTile->eType == UNIT_ROOMTILE)
						break;
				}
				if (ptTile)
					return UnitGetWarpLevelName(ptRoom, ptTile);
				D2CommonDungeonRoomGetNear(ptRoom, &pptNear, &dwNumNear);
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
			if (UnitTestObjectSubclassBitZero(ptUnit))
				return (const WORD *)D2LangStrGetStringByIndex((WORD)(((OBJECTUNITDATA *)ptUnit->uTypeData)->field_04 + 3660));
			ptData = (OBJECTUNITDATA *)ptUnit->uTypeData;
			ptObject = (OBJECTSTXT *)ptData->ptClassInfo;
			if (ptObject->Lockable && (ptData->field_04 & 128))
				return (const WORD *)D2LangStrGetStringByIndex(3262);
			return ptObject->wszName;
		case UNIT_MONSTER:
			pwszName = MonsterGetName(CMonsterData(ptUnit));
			if (!D2LangUnicodestrlen(pwszName))
				return ((MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId))->awName;
			return pwszName;
		case UNIT_ITEM:
			return ((ITEMSTXT *)ItemTblsGetItemStats(ptUnit->dwClassId))->wszName;
		case UNIT_PLAYER:
		case UNIT_MISSILE:
		case UNIT_ROOMTILE:
			return NULL;
		}
		return NULL; }
}

BOOL __fastcall UnitUpdateDrawColorCount(UNIT *ptUnit)
{
#line 2446
	D2ASSERT(ptUnit);
	if (!ptUnit->dwDrawColorCount)
		return FALSE;
	ptUnit->dwDrawColorCount--;
	return !StatsGetState(ptUnit, 143);
}

void __fastcall UnitSetDrawColorCount(UNIT *ptUnit)
{
#line 2473
	D2ASSERT(ptUnit);
	ptUnit->dwDrawColorCount = 3;
}

#line 2481
DWORD __fastcall UnitGetLightRadius(UNIT *ptUnit)
{
	D2ASSERT(ptUnit);
	return ptUnit->field_88;
}
void __fastcall UnitSetLightRadius(UNIT *ptUnit, DWORD dwValue)
{
#line 2495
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
		for (dwNode = (DWORD)INVENTORYGetCategoryListHead(ptUnit->ptInventory); dwNode; dwNode = D2CommonINVENTORYNodeGetNext(dwNode))
		{
			hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(dwNode);
#line 2512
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

#line 2548
	D2ASSERT(hUnit);
	dwInventory = hUnit->ptInventory;
	if (!dwInventory)
		return;
	for (dwNode = (DWORD)INVENTORYGetCategoryListHead(dwInventory); dwNode; dwNode = dwNext)
	{
		dwNext = D2CommonINVENTORYNodeGetNext(dwNode);
		ptItem = UnitGetFromId(INVENTORYNodeGetItemId(dwNode), UNIT_ITEM);
		if (!ptItem)
			continue;
		fDestroy = TRUE;
		if (fKeepHeld)
			fDestroy = !UnitItemIsHeld(hUnit, ptItem);
		if (fDestroy)
		{
			if (INVENTORYNodeGetCategory(dwNode) == 3)
				ItemRemoveStatsFromUnit(ptItem, hUnit, 0, 1);
			hRemovedItem = (UNIT *)INVENTORYRemoveItem(dwInventory, ptItem);
#line 2567
			D2ASSERT(hRemovedItem);
			UnitDestroyById(ptItem->dwId, ptItem->eType);
		}
		else
		{
			hRemovedItem = (UNIT *)INVENTORYRemoveItem(dwInventory, ptItem);
#line 2571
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
		eSound = 397;
		break;
	case 151:
		eSound = 396;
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

	if (DungeonRoomIsTown(UnitGetPathRoom(hControlUnit)))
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
		if (MonsterTblsTestSecondIsSel(ptUnit))
			return TRUE;
		if (MonsterTblsTestNeverSel(ptUnit))
			return FALSE;
	}
	return !StatsUnitsTestSameAlignment(hControlUnit, ptUnit);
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
		hSkill = UnitGetLeftSkill(hControlUnit);
		if (hSkill && ((SKILLSTXT *)DataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->TargetPet)
			fTarget = TRUE;
		hSkill = UnitGetRightSkill(hControlUnit);
		if (!(hSkill && ((SKILLSTXT *)DataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->TargetPet) && !fTarget)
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
	hSkill = UnitGetLeftSkill(hControlUnit);
	if (hSkill && ((SKILLSTXT *)DataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->TargetAlly)
		fTarget = TRUE;
	hSkill = UnitGetRightSkill(hControlUnit);
	if (!(hSkill && ((SKILLSTXT *)DataTblsGetSkill(D2CommonSkillsGetNodeType(hSkill)))->TargetAlly) && !fTarget)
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

#line 2865
	D2ASSERT(gnGameType == GT_SINGLE_PLAYER);
	eType = ptUnit->eType;
	ptServerUnit = DebugFindUnit(eType, ptUnit->dwId);
	if (!ptServerUnit)
		return;
	ptServerPath = ptServerUnit->ptPath;
	ptPath = ptUnit->ptPath;
	hRoom = UnitGetPathRoom(ptUnit);
	if (!hRoom)
		return;
	dwX = ptServerPath->tGameCoord.dwX >> 16;
	dwY = ptServerPath->tGameCoord.dwY >> 16;
	if (dwX != ptPath->tGameCoord.dwX >> 16 || dwY != ptPath->tGameCoord.dwY >> 16)
	{
		if (!D2CommonDungeonFindRoomGame(hRoom, dwX, dwY))
			return;
		StepPlaceUnit(ptPath, ptUnit, hRoom, dwX, dwY);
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
	PathSetMoving(ptPath, PathTestMoving(ptServerPath));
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
					UnitSetMode(ptUnit, 15);
				}
				break;
			case 2:
				switch (dwMode)
				{
				case 1:
					UnitSetMode(ptUnit, 2);
				}
				break;
			case 1:
				switch (dwMode)
				{
				case 2:
				case 15:
					UnitSetMode(ptUnit, 1);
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
					if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
						UnitSetMode(ptUnit, 6);
					else
						UnitSetMode(ptUnit, 2);
				}
				break;
			case 3:
				switch (dwMode)
				{
				case 1:
				case 3:
				case 5:
					UnitSetMode(ptUnit, 3);
				}
				break;
			case 1:
			case 5:
				switch (dwMode)
				{
				case 2:
				case 3:
				case 6:
					if (DungeonRoomIsTown(UnitGetPathRoom(ptUnit)))
						UnitSetMode(ptUnit, 5);
					else
						UnitSetMode(ptUnit, 1);
				}
				break;
			case 18:
				break;
			default:
				if (dwMode != 19)
				{
					hSkill = UnitGetSkillThirdCached(ptUnit);
					hServerSkill = UnitGetSkillThirdCached(ptServerUnit);
					if (!hSkill)
						break;
					if (hServerSkill && (SkillsGetNodeFlags(hServerSkill) & 1) && !(SkillsGetNodeFlags(hServerSkill) & 2))
						break;
					dwFlags = SkillsGetNodeFlags(hSkill);
					if (!(dwFlags & 1))
						break;
					SkillsSetNodeFlags(hSkill, dwFlags | 2);
					break;
				}
				UnitSetMode(ptUnit, dwServerMode);
			}
			break;
		}
	}
	PathUnitSetPeriodicRecalc(ptUnit, 0);
}
