#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\Object.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

#define OBJECT_DATA(ptUnit)		((COBJECTDATA *)(ptUnit)->uTypeData)

BOOL __fastcall ObjectUpdateEnvEffect(UNIT *ptUnit, BOOL fNoGfx);
static void __fastcall ObjectUpdateLight(UNIT *ptUnit, WORD wLit, BYTE bRed, BYTE bGreen, BYTE bBlue);
static void __fastcall ObjectUpdateDoorFrame(UNIT *ptUnit);
static void __fastcall ObjectUpdateDoorEnd(UNIT *ptUnit);
static void __fastcall ObjectShrineOnEnirhs(UNIT *ptUnit, UNIT *ptPlayer, SHRINESTXT *ptShrineData);
static void __fastcall ObjectShrineOnStorm(UNIT *ptUnit, UNIT *ptPlayer, SHRINESTXT *ptShrineData);
static void __fastcall ObjectShrineOnExploding(UNIT *ptUnit, UNIT *ptPlayer, SHRINESTXT *ptShrineData);
static void __fastcall ObjectShrineOnPoison(UNIT *ptUnit, UNIT *ptPlayer, SHRINESTXT *ptShrineData);
void __fastcall ObjectShrineOnBooster(UNIT *ptUnit, SHRINESTXT *ptShrineData);
void __fastcall ObjectChangeDoorMode(UNIT *ptUnit, DWORD dwParam1, int nParam2);
static BYTE __fastcall ObjectClientOnRipple(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnBlinkSound(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnDrinker(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnGesturer(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnTurner(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnSkeletonSpawn(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnAmbientSound(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnTimedSpawn(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnDistantDestroy(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnQuestWalkTo(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnEnvEffect(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnToggleOverlay(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnRandomSound(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnOpenEnd(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnPreloadClassesB(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnPreloadClassA(UNIT *ptUnit);
static BYTE __fastcall ObjectClientOnSpawnQuestUnits(UNIT *ptUnit);
void __fastcall UIQuestLogPreloadClassA(void);
void __fastcall UIQuestLogPreloadClassesB(void);
BYTE __fastcall UIQuestLogGetQuestUnitPending(void);
BYTE __fastcall UIQuestLogTestQuestUnitSpawned(void);
void __fastcall UIQuestLogSpawnQuestUnits(int nX, int nY);
BYTE __fastcall ObjectUpdateByClientFn(UNIT *ptUnit);

static const SHRINECHART sgatShrineChart[23] =
{
	{ NULL, NULL, -1, -1, 0 },
	{ NULL, NULL, -1, -1, 2673 },
	{ NULL, NULL, -1, -1, 2673 },
	{ NULL, NULL, -1, -1, 2672 },
	{ NULL, NULL, -1, -1, 2666 },
	{ NULL, NULL, -1, -1, 2666 },
	{ ObjectShrineOnBooster, NULL, 59, 57, 2664 },
	{ ObjectShrineOnBooster, NULL, 60, 57, 2665 },
	{ ObjectShrineOnBooster, NULL, 62, 57, 2675 },
	{ ObjectShrineOnBooster, NULL, 63, 58, 2674 },
	{ ObjectShrineOnBooster, NULL, 61, 58, 2676 },
	{ ObjectShrineOnBooster, NULL, 64, 58, 2677 },
	{ ObjectShrineOnBooster, NULL, 65, 57, 2679 },
	{ ObjectShrineOnBooster, NULL, 66, 58, 2672 },
	{ ObjectShrineOnBooster, NULL, 67, 58, 2672 },
	{ ObjectShrineOnBooster, NULL, 68, 57, 2667 },
	{ NULL, ObjectShrineOnEnirhs, -1, -1, 2678 },
	{ NULL, NULL, -1, -1, 2671 },
	{ NULL, NULL, -1, -1, 2669 },
	{ NULL, ObjectShrineOnStorm, -1, -1, 2680 },
	{ NULL, NULL, -1, -1, 2671 },
	{ NULL, ObjectShrineOnExploding, -1, -1, 2668 },
	{ NULL, ObjectShrineOnPoison, -1, -1, 2670 },
};

int sganObjectWave10113a14[21] = { 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 9, 9, 8, 7, 6, 5, 4, 3, 2, 2, 1 };
int sganObjectWave10113a68[17] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
int *sgapnObjectWaves[2] = { sganObjectWave10113a14, sganObjectWave10113a68 };
int sgnObjectWaves = 2;

int sgnShrineChartSize = 23;
ptClientObjectProcess sgpfnProcessFunctions[19] =
{
	NULL,
	ObjectClientOnAmbientSound,
	ObjectClientOnRipple,
	ObjectClientOnBlinkSound,
	ObjectClientOnDrinker,
	ObjectClientOnGesturer,
	ObjectClientOnTurner,
	ObjectClientOnSkeletonSpawn,
	ObjectClientOnPreloadClassA,
	ObjectClientOnDistantDestroy,
	ObjectClientOnTimedSpawn,
	ObjectClientOnAmbientSound,
	ObjectClientOnPreloadClassesB,
	ObjectClientOnQuestWalkTo,
	ObjectClientOnEnvEffect,
	ObjectClientOnToggleOverlay,
	ObjectClientOnOpenEnd,
	ObjectClientOnSpawnQuestUnits,
	ObjectClientOnRandomSound,
};

static inline BOOL ObjectHasMultiGleam(DWORD dwClass)
{
	return dwClass == 354 || dwClass == 355 || dwClass == 397 || dwClass == 405 || dwClass == 407
		|| dwClass == 406 || dwClass == 356;
}

BOOL __fastcall ObjectUpdateEnvEffect(UNIT *ptUnit, BOOL fNoGfx)
{
	OBJECTSTXT *ptObjectTxt = OBJECT_DATA(ptUnit)->ptObjectTxt;
	int nTime;
	DWORD dwMode;

	if (!ptObjectTxt->EnvEffect)
		return FALSE;
	nTime = EnvGetCycleValue(ghAct);
	if (nTime != 0)
	{
		if (nTime <= 0 || nTime > 3)
		{
#line 100
			D2WARN(0);
			return FALSE;
		}
		dwMode = ptUnit->dwMode;
		if (!dwMode)
		{
			ptUnit->dwMode = 1;
			if (!fNoGfx)
				GfxUnitLoadSet(ptUnit, 0);
			UnitInitModeAnim(ptUnit);
			dwMode = ptUnit->dwMode;
			if (ptObjectTxt->Selectable[dwMode])
				ptUnit->dwFlags0 |= 2;
			else
				ptUnit->dwFlags0 &= ~2;
		}
		ObjectUpdateLight(ptUnit, ptObjectTxt->Lit[dwMode], ptObjectTxt->Red, ptObjectTxt->Green, ptObjectTxt->Blue);
		return TRUE;
	}
	if (ptUnit->dwMode != 2 && ptUnit->dwMode != 1)
		return FALSE;
	ptUnit->dwMode = 0;
	if (!fNoGfx)
		GfxUnitLoadSet(ptUnit, 0);
	UnitInitModeAnim(ptUnit);
	ObjectUpdateLight(ptUnit, ptObjectTxt->Lit[ptUnit->dwMode], ptObjectTxt->Red, ptObjectTxt->Green, ptObjectTxt->Blue);
	if (ptObjectTxt->Selectable[ptUnit->dwMode])
		ptUnit->dwFlags0 |= 2;
	else
		ptUnit->dwFlags0 &= ~2;
	return TRUE;
}

static void __fastcall ObjectUpdateLight(UNIT *ptUnit, WORD wLit, BYTE bRed, BYTE bGreen, BYTE bBlue)
{
	DWORD dwLight = ptUnit->field_84;
	LIGHT *ptLight = NULL;

	if (!wLit)
	{
		if (!dwLight)
			return;
		if (ptUnit->dwClassId == 37)
			ErrorManagerLog("removed light source for tiki torch\n");
		else if (ptUnit->dwClassId == 29)
			ErrorManagerLog("removed light source for brazier\n");
		UnitDestroyLight(ptUnit);
		return;
	}
	if (!dwLight)
	{
		ptLight = DLightMapCreateLight(ptUnit, 2, wLit >> 1, 255, bRed, bGreen, bBlue);
		dwLight = (DWORD)ptLight;
		ptUnit->field_84 = dwLight;
		if (!dwLight)
			return;
	}
	DLightMapSetRadius((LIGHT *)dwLight, wLit >> 1);
}

void __fastcall ObjectCreate(UNIT *ptUnit, DWORD hRoom, int nX, int nY, DWORD dwClass, BYTE bMode)
{
	COBJECTDATA *ptData;
	OBJECTSTXT *ptObjectTxt;
	DWORD dwRecord;
	DWORD dwLevel;
	int eLevelId;
	int i;

	ptUnit->field_84 = 0;
	ptUnit->dwMode = bMode;
#line 116
	ptData = (COBJECTDATA *)D2ALLOC2(sizeof(COBJECTDATA));
	ptUnit->uTypeData = (DWORD)ptData;
	for (i = 0; i < (int)(sizeof(COBJECTDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptData)[i] = 0;
	OBJECT_DATA(ptUnit)->field_10 = 0;
	OBJECT_DATA(ptUnit)->field_14 = 0;
	ptObjectTxt = (OBJECTSTXT *)ObjTblsGetObject(dwClass);
	if (ptObjectTxt->Selectable[ptUnit->dwMode])
		ptUnit->dwFlags0 |= 2;
	else
		ptUnit->dwFlags0 &= ~2;
	OBJECT_DATA(ptUnit)->ptObjectTxt = ptObjectTxt;
	UnitInitPosition(0, ptUnit, hRoom, nX, nY);
	if (ptObjectTxt->HasCollision[ptUnit->dwMode])
		UnitSetCollision(ptUnit, hRoom, nX, nY);
	if (ptObjectTxt->IsAttackable0)
		ptUnit->dwFlags0 |= 4;
	else
		ptUnit->dwFlags0 &= ~4;
	AddUnitToRoom(ptUnit, hRoom);
	ptUnit->dwFlags0 &= ~8;
	UnitInitModeAnim(ptUnit);
	if (!ptObjectTxt->BlocksLight[ptUnit->dwMode])
		ptUnit->dwFlags0 |= 32;
	else
		ptUnit->dwFlags0 &= ~32;
	if (ptObjectTxt->OrderFlag[ptUnit->dwMode] == 1)
		ptUnit->dwFlags0 |= 1048576;
	switch (ptUnit->dwClassId)
	{
	case OBJECTCLASS_TOWNPORTAL:
	{
		BYTE bAct;

		bAct = DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(hRoom));
		eLevelId = (int)DungeonActGetTownLevelId(bAct);
#line 147
		D2ASSERT(eLevelId <= 255);
		OBJECT_DATA(ptUnit)->field_04 = (BYTE)eLevelId;
		break;
	}
	case OBJECTCLASS_PORTALPERMANENT:
		dwLevel = D2CommonDungeonRoomGetLevelId(hRoom);
		if (dwLevel == 38)
			OBJECT_DATA(ptUnit)->field_04 = 4;
		else if (dwLevel == 4)
			OBJECT_DATA(ptUnit)->field_04 = 38;
		break;
	case 338:
		dwRecord = GuildGetData();
		if (dwRecord)
		{
			ptUnit->ptInventory = GuildsGetVaultInventory(dwRecord);
			GuildsSetVaultUnitId(dwRecord, ptUnit->dwId);
		}
		break;
	case 339:
		dwRecord = GuildGetData();
		if (dwRecord)
		{
			ptUnit->ptInventory = GuildsGetTrophyCaseInventory(dwRecord);
			GuildsSetTrophyCaseUnitId(dwRecord, ptUnit->dwId);
		}
		break;
	case 340:
		dwRecord = GuildGetData();
		if (dwRecord)
			GuildsSetMessageBoardUnitId(dwRecord, ptUnit->dwId);
		break;
	}
	if (!ObjectUpdateEnvEffect(ptUnit, TRUE))
		ObjectUpdateLight(ptUnit, ptObjectTxt->Lit[ptUnit->dwMode], ptObjectTxt->Red, ptObjectTxt->Green, ptObjectTxt->Blue);
}

void __fastcall ObjectAddClassOverlay(UNIT *ptUnit)
{
	if (!OBJECT_DATA(ptUnit)->ptObjectTxt->Overlay)
		return;
	switch (ptUnit->dwClassId)
	{
	case 149:
		if (ptUnit->dwMode == 1)
			GfxUnitAddOverlay(ptUnit, 182, 3, 0, 0, 0, 0, 0);
		break;
	case 152:
		GfxUnitAddOverlay(ptUnit, 182, 3, 0, 0, 0, 0, 0);
		break;
	case 354:
	case 355:
	case 356:
	case 397:
	case 405:
	case 406:
	case 407:
	case 455:
		if (ptUnit->dwMode == 0)
			GfxUnitAddOverlay(ptUnit, 71, 3, 0, 0, 0, 0, 0);
		break;
	}
}

void __fastcall ObjectDestroy(UNIT *ptUnit)
{
	GfxDestroyUnitInfo(ptUnit);
	if (ghAct)
	{
		UnitClearCollision(ptUnit);
		UnitRoomRemoveUnit(ptUnit);
		UnitDestroyLight(ptUnit);
	}
#line 250
	D2FREE2((void *)ptUnit->uTypeData);
}

static inline void ObjectUpdateFrame(UNIT *ptUnit)
{
	OBJECTSTXT *ptObjectTxt = OBJECT_DATA(ptUnit)->ptObjectTxt;
	DWORD dwMode = ptUnit->dwMode;
	int nFrames = ptObjectTxt->FrameCnt[dwMode];
	int nFrame;
	int bCycle;

	if (nFrames == 256)
		return;
	bCycle = ptObjectTxt->CycleAnim[dwMode];
	if (!bCycle)
	{
		if (ptObjectTxt->IsDoor)
		{
			ObjectUpdateDoorFrame(ptUnit);
			return;
		}
		if (ptUnit->nAnimPos >= nFrames - 256)
		{
			if (ptUnit->dwClassId == 189 && (dwMode == 2 || dwMode == 3))
			{
				dwMode++;
				ptUnit->dwMode = dwMode;
				ptUnit->nAnimPos = ptObjectTxt->Start[dwMode] << 8;
				GfxUnitLoadSet(ptUnit, 0);
				UnitInitModeAnim(ptUnit);
				return;
			}
			if (dwMode != 1)
				return;
			ptUnit->dwMode = 2;
			if (ptObjectTxt->OrderFlag[2] == 1)
				ptUnit->dwFlags0 |= 1048576;
			if (ptObjectTxt->Parm[7])
			{
				if (ptObjectTxt->Parm[7] == 255)
					CritterSpawnNear(ptUnit, 339, 4);
				else
					CritterSpawnNear(ptUnit, 151, 4);
			}
			ptUnit->nAnimPos = ptObjectTxt->Start[2] << 8;
			GfxUnitLoadSet(ptUnit, 0);
			UnitInitModeAnim(ptUnit);
			if (ptObjectTxt->Overlay && ObjectHasMultiGleam(ptUnit->dwClassId))
				GfxUnitRemoveOverlayClass(ptUnit, 0, 71);
			if (ptObjectTxt->Selectable[ptUnit->dwMode])
				ptUnit->dwFlags0 |= 2;
			else
				ptUnit->dwFlags0 &= ~2;
			ObjectUpdateLight(ptUnit, ptObjectTxt->Lit[2], ptObjectTxt->Red, ptObjectTxt->Green, ptObjectTxt->Blue);
			if (!ptObjectTxt->HasCollision[ptUnit->dwMode] && ptObjectTxt->HasCollision[1])
				UnitClearCollision(ptUnit);
			return;
		}
	}
	if (ptUnit->dwClassId == 12)
	{
		ptUnit->nAnimPos -= ptUnit->nAnimRate;
		if (ptUnit->nAnimPos < 0)
			ptUnit->nAnimPos += nFrames;
	}
	else if (ptUnit->dwClassId == 189 && dwMode == 3)
	{
		ptUnit->nAnimPos -= ptUnit->nAnimRate;
		nFrame = ptUnit->nAnimPos;
		if (nFrame < 0)
		{
			ptUnit->dwMode = 4;
			ptUnit->nAnimPos = ptObjectTxt->Start[4] << 8;
			GfxUnitLoadSet(ptUnit, 0);
			UnitInitModeAnim(ptUnit);
			return;
		}
	}
	else
	{
		ptUnit->nAnimPos += ptUnit->nAnimRate;
		nFrame = ptUnit->nAnimPos;
		if (nFrame >= nFrames)
		{
			if (!bCycle)
				ptUnit->nAnimPos = nFrames - 256;
			else
				ptUnit->nAnimPos = (ptObjectTxt->Start[dwMode] << 8) - nFrames + nFrame;
		}
	}
}

void __fastcall ObjectUpdate(UNIT *ptUnit)
{
	ObjectUpdateFrame(ptUnit);
	if (OBJECT_DATA(ptUnit)->ptObjectTxt->bClientProcessFunction > 3 && !ObjectUpdateByClientFn(ptUnit))
		return;
	UnitSndUpdateModeSounds(ptUnit);
}

static void __fastcall ObjectUpdateDoorFrame(UNIT *ptUnit)
{
	DWORD dwMode = ptUnit->dwMode;
	int nFrames;
	int nLast;
	int nFrame;

	nFrames = OBJECT_DATA(ptUnit)->ptObjectTxt->FrameCnt[dwMode];
	if (dwMode == 1)
	{
		nLast = nFrames - 256;
		if (ptUnit->nAnimPos == nLast)
		{
			ObjectUpdateDoorEnd(ptUnit);
			return;
		}
		ptUnit->nAnimPos += ptUnit->nAnimRate;
		if (ptUnit->nAnimPos > nFrames - 256)
			ptUnit->nAnimPos = nLast;
		return;
	}
	if (dwMode == 3)
	{
		nFrame = ptUnit->nAnimPos;
		if (nFrame <= 0)
		{
			ObjectUpdateDoorEnd(ptUnit);
			return;
		}
		if ((int)ptUnit->nAnimRate > nFrame)
			ptUnit->nAnimPos = 0;
		else
			ptUnit->nAnimPos = nFrame - (int)ptUnit->nAnimRate;
		return;
	}
#line 337
	D2WARN(0);
}

static void __fastcall ObjectUpdateDoorEnd(UNIT *ptUnit)
{
	if (ptUnit->dwMode == 3)
	{
		ptUnit->dwMode = 0;
		ptUnit->nAnimPos = OBJECT_DATA(ptUnit)->ptObjectTxt->Start[0];
		GfxUnitLoadSet(ptUnit, 0);
		UnitInitModeAnim(ptUnit);
	}
	else if (ptUnit->dwMode == 1)
	{
		UnitClearCollision(ptUnit);
		ptUnit->dwMode = 2;
		ptUnit->nAnimPos = OBJECT_DATA(ptUnit)->ptObjectTxt->Start[2];
		GfxUnitLoadSet(ptUnit, 0);
		UnitInitModeAnim(ptUnit);
	}
	else
	{
#line 283
		D2WARN(0);
	}
	if (OBJECT_DATA(ptUnit)->ptObjectTxt->Selectable[ptUnit->dwMode])
		ptUnit->dwFlags0 |= 2;
	else
		ptUnit->dwFlags0 &= ~2;
}

static void __fastcall ObjectShrineOnEnirhs(UNIT *ptUnit, UNIT *ptPlayer, SHRINESTXT *ptShrineData)
{
	char *pszName = (char *)UnitGetPlrInfo(ptPlayer);

	if (pszName)
		strncpy(pszName, _strrev(pszName), 16);
}

static inline int ObjectMissileLevel(UNIT *ptPlayer)
{
	int nLevel = StatsUnitGetValue(ptPlayer, 12) / 5;

	if (nLevel < 1)
		nLevel = 1;
	else if (nLevel > 8)
		nLevel = 8;
	return nLevel;
}

static void __fastcall ObjectShrineOnStorm(UNIT *ptUnit, UNIT *ptPlayer, SHRINESTXT *ptShrineData)
{
	CMISSILEARGS tArgs;
	int i, j, k;

	for (i = 1; i < 5; i++)
	{
		for (j = 1; j < 5; j++)
		{
			memset(&tArgs, 0, sizeof(tArgs));
			tArgs.dwFlags = 3;
			tArgs.nX = D2CommonUnitGetX(ptUnit);
			tArgs.nY = D2CommonUnitGetY(ptUnit);
			if (i & 1)
				tArgs.nDX = 5 * i;
			else
				tArgs.nDX = -5 * i;
			if (j & 1)
				tArgs.nDY = 5 * j;
			else
				tArgs.nDY = -5 * j;
			tArgs.hSource = ptPlayer;
			tArgs.dwMissile = 62;
			tArgs.nLevel = ObjectMissileLevel(ptPlayer);
			MissileSpawnFromArgs(&tArgs);
		}
	}
}

static inline void ObjectShrineMissiles(UNIT *ptUnit, UNIT *ptPlayer, DWORD dwMissile)
{
	int anAimX[6] = { -6, -6, 0, 0, 6, 6 };
	int anAimY[6] = { 6, -6, 6, -6, 6, -6 };
	CMISSILEARGS tArgs;
	DWORD dwY;
	int i, k;

	for (i = 0; i < 6; i++)
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 1312;
		tArgs.nX = D2CommonUnitGetX(ptUnit);
		dwY = D2CommonUnitGetY(ptUnit);
		tArgs.hSource = ptPlayer;
		tArgs.nY = dwY;
		tArgs.nDX = anAimX[i] + tArgs.nX;
		tArgs.nDY = anAimY[i] + dwY;
		tArgs.hSpawnLocation = ptUnit;
		tArgs.dwFallHeight = 1;
		tArgs.dwMissile = dwMissile;
		tArgs.nLevel = ObjectMissileLevel(ptPlayer);
		MissileSpawnFromArgs(&tArgs);
	}
}

static void __fastcall ObjectShrineOnExploding(UNIT *ptUnit, UNIT *ptPlayer, SHRINESTXT *ptShrineData)
{
	ObjectShrineMissiles(ptUnit, ptPlayer, MISSILE_EXPLOSIVEPOTION);
}

static void __fastcall ObjectShrineOnPoison(UNIT *ptUnit, UNIT *ptPlayer, SHRINESTXT *ptShrineData)
{
	ObjectShrineMissiles(ptUnit, ptPlayer, MISSILE_CHOKINGGASPOTION);
}

void __fastcall ObjectShrineOnBooster(UNIT *ptUnit, SHRINESTXT *ptShrineData)
{
	const SHRINECHART *ptChart;

#line 860
	D2ASSERT(ptShrineData->bCode < sgnShrineChartSize);
	ptChart = &sgatShrineChart[ptShrineData->bCode];
	if (ptChart->dwOverlay != 0xFFFFFFFF)
	{
		GfxUnitRemoveOverlayClass(ptUnit, 0, ptChart->dwOverlay);
		if (ptUnit->dwMode == 0)
			GfxUnitAddOverlay(ptUnit, ptChart->dwOverlay, 3, 0, 0, 0, 0, 0);
	}
	if (ptChart->dwOverlay2 != 0xFFFFFFFF)
	{
		GfxUnitRemoveOverlayClass(ptUnit, 0, ptChart->dwOverlay2);
		if (ptUnit->dwMode == 0)
			GfxUnitAddOverlay(ptUnit, ptChart->dwOverlay2, 3, 0, 0, 0, 0, 0);
	}
}

static inline void ObjectShrineSound(UNIT *ptUnit, UNIT *ptPlayer)
{
	SHRINESTXT *ptShrineData = (SHRINESTXT *)UnitGetObjectShrine(ptUnit);
	const SHRINECHART *ptChart;

#line 882
	D2ASSERT(ptShrineData);
#line 883
	D2ASSERT(ptShrineData->bCode < sgnShrineChartSize);
	ptChart = &sgatShrineChart[ptShrineData->bCode];
	if (ptChart->dwSound)
		SoundInstCreateOrReuse(ptChart->dwSound, ptPlayer, 0, 0, 0);
}

static inline void ObjectShrineInit(UNIT *ptUnit)
{
	SHRINESTXT *ptShrineData = (SHRINESTXT *)UnitGetObjectShrine(ptUnit);
	const SHRINECHART *ptChart;

#line 922
	D2ASSERT(ptShrineData);
#line 923
	D2ASSERT(ptShrineData->bCode < sgnShrineChartSize);
	ptChart = &sgatShrineChart[ptShrineData->bCode];
	if (ptChart->pfnInit)
		ptChart->pfnInit(ptUnit, ptShrineData);
}

void __fastcall ObjectCreateShrine(UNIT *ptUnit)
{
	UnitSetObjectShrine(ptUnit, ObjTblsGetShrine(OBJECT_DATA(ptUnit)->field_04));
	ObjectShrineInit(ptUnit);
}

void __fastcall ObjectOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs)
{
	OBJECTSTXT *ptObjectTxt;
	SHRINESTXT *ptShrineData;
	UNIT *ptPlayer;
	int nCode;

	switch (dwMode)
	{
	default:
#line 956
		D2WARN(0);
		return;
	case 21:
		ptShrineData = NULL;
		if (UnitTestObjectSubclassBitZero(ptUnit))
		{
			ptShrineData = (SHRINESTXT *)UnitGetObjectShrine(ptUnit);
			nCode = ptShrineData->bCode;
		}
		else
		{
			nCode = ((OBJECTSTXT *)ObjTblsGetObject(ptUnit->dwClassId))->ShrineFunction;
		}
		ptPlayer = UnitGetFromId(ptArgs->field_00, UNIT_PLAYER);
		if (nCode > 0 && nCode < sgnShrineChartSize && sgatShrineChart[nCode].pfnUse)
			sgatShrineChart[nCode].pfnUse(ptUnit, ptPlayer, ptShrineData);
		ObjectShrineSound(ptUnit, ptPlayer);
		return;
	case 3:
			ptObjectTxt = OBJECT_DATA(ptUnit)->ptObjectTxt;
			if (ptObjectTxt->IsDoor)
			{
				ObjectChangeDoorMode(ptUnit, ptArgs->field_00, (int)ptArgs->field_04);
			}
			else
			{
				UnitSetMode(ptUnit, ptArgs->field_04);
				GfxUnitLoadSet(ptUnit, 0);
				if (ptObjectTxt->Overlay && ObjectHasMultiGleam(ptUnit->dwClassId) && ptUnit->dwMode == 0)
					GfxUnitAddOverlay(ptUnit, 71, 3, 0, 0, 0, 0, 0);
				if (ptObjectTxt->Selectable[ptUnit->dwMode])
					ptUnit->dwFlags0 |= 2;
				else
					ptUnit->dwFlags0 &= ~2;
				if (!ptObjectTxt->HasCollision[ptUnit->dwMode])
					UnitClearCollision(ptUnit);
				if (ptObjectTxt->OrderFlag[ptUnit->dwMode] == 1)
					ptUnit->dwFlags0 |= 1048576;
				ObjectUpdateLight(ptUnit, ptObjectTxt->Lit[ptArgs->field_04], ptObjectTxt->Red, ptObjectTxt->Green, ptObjectTxt->Blue);
			}
			UnitSndUpdateModeSounds(ptUnit);
			UnitInitModeAnim(ptUnit);
			if (!ptObjectTxt->BlocksLight[ptUnit->dwMode])
				ptUnit->dwFlags0 |= 32;
			else
				ptUnit->dwFlags0 &= ~32;
			if (UnitTestObjectSubclassBitZero(ptUnit))
				ObjectShrineInit(ptUnit);
			return;
	}
}

void __fastcall ObjectChangeDoorMode(UNIT *ptUnit, DWORD dwParam1, int nParam2)
{
	OBJECTSTXT *ptObjectTxt = OBJECT_DATA(ptUnit)->ptObjectTxt;
	DWORD dwUnitMode;
	DWORD dwX, dwY, hRoom;
	int nOpenFrames;

#line 565
	D2ASSERT(nParam2 < NUM_OBJECTMODES);
	nOpenFrames = ptObjectTxt->FrameCnt[1];
	if (nParam2 == 0 && ptUnit->dwMode == 2 && ptObjectTxt->FrameCnt[3] != 256)
	{
		ptUnit->nAnimPos = ptObjectTxt->Start[0];
		UnitSetMode(ptUnit, 3);
		GfxUnitLoadSet(ptUnit, 0);
		ptUnit->dwFlags0 &= ~2;
		dwY = D2CommonUnitGetY(ptUnit);

		UnitSetCollision(ptUnit, UnitGetPathRoom(ptUnit), D2CommonUnitGetX(ptUnit), dwY);
	}
	else if (nParam2 == 2 && ptUnit->dwMode == 0 && nOpenFrames != 256)
	{
		UnitSetMode(ptUnit, 1);
		GfxUnitLoadSet(ptUnit, 0);
		ptUnit->dwFlags0 &= ~2;
		ptUnit->nAnimPos = OBJECT_DATA(ptUnit)->ptObjectTxt->Start[2];
	}
	else
	{
		if (dwParam1)
			ptUnit->dwFlags0 |= 2;
		else
			ptUnit->dwFlags0 &= ~2;
		dwUnitMode = ptUnit->dwMode;
		if ((DWORD)nParam2 != dwUnitMode)
		{
			if (nParam2 == 4 || nParam2 == 2 || nParam2 == 5)
			{
				if (dwUnitMode != 5 && dwUnitMode != 2 && dwUnitMode != 4)
					UnitClearCollision(ptUnit);
			}
			else if (nParam2 == 0 && dwUnitMode != 0)
			{
				dwY = D2CommonUnitGetY(ptUnit);

				UnitSetCollision(ptUnit, UnitGetPathRoom(ptUnit), D2CommonUnitGetX(ptUnit), dwY);
			}
			UnitSetMode(ptUnit, nParam2);
			GfxUnitLoadSet(ptUnit, 0);
		}
		ptUnit->nAnimPos = OBJECT_DATA(ptUnit)->ptObjectTxt->Start[nParam2];
	}
	if (!ptObjectTxt->BlocksLight[ptUnit->dwMode])
		ptUnit->dwFlags0 |= 32;
	else
		ptUnit->dwFlags0 &= ~32;
}

static BYTE __fastcall ObjectClientOnRipple(UNIT *ptUnit)
{
	if (!ptUnit->dwFlags)
	{
		ptUnit->field_f4 = SeedRand(&ptUnit->tSeed, 64);
		ptUnit->dwFlags = 1;
	}
	if (!(ptUnit->field_f4 & 63) && ptUnit->dwMode != 1)
	{
		ptUnit->dwMode = 1;
		UnitInitModeAnim(ptUnit);
	}
	ptUnit->field_f4++;
	if (ptUnit->dwMode == 2)
	{
		ptUnit->field_f4 += SeedRand(&ptUnit->tSeed, 64);
		ptUnit->dwMode = 0;
		UnitInitModeAnim(ptUnit);
	}
	return TRUE;
}

static BYTE __fastcall ObjectClientOnBlinkSound(UNIT *ptUnit)
{
	ObjectClientOnRipple(ptUnit);
	UnitSndUpdateModeSounds(ptUnit);
	return TRUE;
}

static BYTE __fastcall ObjectClientOnDrinker(UNIT *ptUnit)
{
	DWORD dwTick = GetTickCount();
	OBJECTSTXT *ptObjectTxt;

	if (ptUnit->field_f4 < dwTick)
	{
		ptUnit->field_f4 = (DWORD)SeedBetween(&ptUnit->tSeed, 7000, 12000) + dwTick;
		ptUnit->nAnimPos = OBJECT_DATA(ptUnit)->ptObjectTxt->Start[5];
		UnitSetMode(ptUnit, 3);
		GfxUnitLoadSet(ptUnit, 0);
	}
	if (ptUnit->dwMode == 3)
	{
		ptObjectTxt = OBJECT_DATA(ptUnit)->ptObjectTxt;
		if (ptUnit->nAnimPos >= ptObjectTxt->FrameCnt[3] - 256)
		{
			ptUnit->nAnimPos = ptObjectTxt->Start[0];
			UnitSetMode(ptUnit, 0);
			GfxUnitLoadSet(ptUnit, 0);
		}
	}
	UnitSndUpdateModeSounds(ptUnit);
	return FALSE;
}

static BYTE __fastcall ObjectClientOnGesturer(UNIT *ptUnit)
{
	DWORD dwTick = GetTickCount();
	OBJECTSTXT *ptObjectTxt;
	DWORD dwMode;

	if (ptUnit->field_f4 < dwTick)
	{
		ptUnit->field_f4 = (DWORD)SeedBetween(&ptUnit->tSeed, 23000, 33000) + dwTick;
		ptUnit->nAnimPos = OBJECT_DATA(ptUnit)->ptObjectTxt->Start[5];
		if (SeedRand(&ptUnit->tSeed, 2))
			UnitSetMode(ptUnit, 3);
		else
			UnitSetMode(ptUnit, 4);
		GfxUnitLoadSet(ptUnit, 0);
	}
	dwMode = ptUnit->dwMode;
	if (dwMode == 3 || dwMode == 4)
	{
		ptObjectTxt = OBJECT_DATA(ptUnit)->ptObjectTxt;
		if (ptUnit->nAnimPos >= ptObjectTxt->FrameCnt[dwMode] - 256)
		{
			ptUnit->nAnimPos = ptObjectTxt->Start[0];
			UnitSetMode(ptUnit, 0);
			GfxUnitLoadSet(ptUnit, 0);
		}
	}
	UnitSndUpdateModeSounds(ptUnit);
	return FALSE;
}

static BYTE __fastcall ObjectClientOnTurner(UNIT *ptUnit)
{
	DWORD dwTick = GetTickCount();
	OBJECTSTXT *ptObjectTxt;
	DWORD dwMode;

	if (ptUnit->field_f4 < dwTick)
	{
		ptUnit->field_f4 = (DWORD)SeedBetween(&ptUnit->tSeed, 20000, 30000) + dwTick;
		ptUnit->nAnimPos = OBJECT_DATA(ptUnit)->ptObjectTxt->Start[5];
		UnitSetMode(ptUnit, 3);
		GfxUnitLoadSet(ptUnit, 0);
	}
	dwMode = ptUnit->dwMode;
	if (dwMode >= 3)
	{
		ptObjectTxt = OBJECT_DATA(ptUnit)->ptObjectTxt;
		if (ptUnit->nAnimPos == ptObjectTxt->FrameCnt[dwMode] - 256)
		{
			ptUnit->nAnimPos = ptObjectTxt->Start[0];
			UnitSetMode(ptUnit, 0);
			GfxUnitLoadSet(ptUnit, 0);
		}
	}
	UnitSndUpdateModeSounds(ptUnit);
	return FALSE;
}

static BYTE __fastcall ObjectClientOnSkeletonSpawn(UNIT *ptUnit)
{
	DWORD dwTick = GetTickCount();

	if (ptUnit->dwMode == 0)
	{
		if (ptUnit->field_f4 < dwTick)
		{
			ptUnit->field_f4 = dwTick + 10000;
			ptUnit->nAnimPos = OBJECT_DATA(ptUnit)->ptObjectTxt->Start[1];
			UnitSetMode(ptUnit, 1);
			GfxUnitLoadSet(ptUnit, 0);
			return TRUE;
		}
	}
	else if (ptUnit->dwMode >= 1 && ptUnit->field_f4 < dwTick)
	{
		ptUnit->field_f4 = (DWORD)SeedBetween(&ptUnit->tSeed, 4500, 7500) + dwTick;
		UnitSetMode(ptUnit, 0);
		GfxUnitLoadSet(ptUnit, 0);
	}
	return TRUE;
}

static BYTE __fastcall ObjectClientOnAmbientSound(UNIT *ptUnit)
{
	return TRUE;
}

static BYTE __fastcall ObjectClientOnTimedSpawn(UNIT *ptUnit)
{
	DWORD dwTick = GetTickCount();

	if (ptUnit->dwMode == 0)
	{
		if (ptUnit->field_f4 < dwTick)
		{
			ptUnit->field_f4 = dwTick + 3000;
			ptUnit->nAnimPos = OBJECT_DATA(ptUnit)->ptObjectTxt->Start[1];
			UnitSetMode(ptUnit, 1);
			GfxUnitLoadSet(ptUnit, 0);
			return TRUE;
		}
	}
	else if (ptUnit->dwMode >= 1 && ptUnit->field_f4 < dwTick)
	{
		ptUnit->field_f4 = (DWORD)SeedBetween(&ptUnit->tSeed, 2500, 7500) + dwTick;
		UnitSetMode(ptUnit, 0);
		GfxUnitLoadSet(ptUnit, 0);
	}
	return TRUE;
}

static BYTE __fastcall ObjectClientOnDistantDestroy(UNIT *ptUnit)
{
	DWORD dwTick = GetTickCount();

	if (ptUnit->field_f4)
	{
		if (dwTick - ptUnit->field_f4 <= 1000)
			return TRUE;
		if (UnitGetProximityMetric(ptUnit, UnitGetPlayer()) > 25)
		{
			UnitDestroyClientById(ptUnit->dwId, UNIT_OBJECT);
			return FALSE;
		}
	}
	ptUnit->field_f4 = dwTick;
	return TRUE;
}

static BYTE __fastcall ObjectClientOnPreloadClassesB(UNIT *ptUnit)
{
	if (ptUnit->dwMode)
		UIQuestLogPreloadClassesB();
	return TRUE;
}

static BYTE __fastcall ObjectClientOnQuestWalkTo(UNIT *ptUnit)
{
	UNIT *ptPlayer;

	if (!ptUnit->dwMode)
	{
		ptPlayer = UnitGetPlayer();
		if (ptPlayer && StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 39, 0) && !StepTestGridBit(UINPCMenuGetFirstQuestRecord(), 39, 4) && UnitGetProximityMetric(ptUnit, UnitGetPlayer()) < 25)
		{
			if (ptPlayer->ptPath)
				PathClearSteps(ptPlayer->ptPath);
			UnitModeApplyCommand(19, ptPlayer, UNIT_OBJECT, ptUnit->dwId, 0);
			UnitSetMode(ptUnit, 2);
			GfxUnitLoadSet(ptUnit, 0);
		}
	}
	return TRUE;
}

static BYTE __fastcall ObjectClientOnPreloadClassA(UNIT *ptUnit)
{
	if (ptUnit->dwMode)
		UIQuestLogPreloadClassA();
	return TRUE;
}

static BYTE __fastcall ObjectClientOnEnvEffect(UNIT *ptUnit)
{
	if (GetTickCount() > ptUnit->field_f4)
	{
		ObjectUpdateEnvEffect(ptUnit, FALSE);
		ptUnit->field_f4 = GetTickCount() + 500;
	}
	return TRUE;
}

static BYTE __fastcall ObjectClientOnToggleOverlay(UNIT *ptUnit)
{
	if (GetTickCount() > ptUnit->field_f4)
	{
		if (!ptUnit->dwMode)
		{
			GfxUnitAddOverlay(ptUnit, 72, 3, 0, 0, 0, 0, 0);
			ptUnit->field_f4 = GetTickCount() + 500;
			return TRUE;
		}
		GfxUnitRemoveOverlayClass(ptUnit, 0, 72);
		ptUnit->field_f4 = GetTickCount() + 500;
	}
	return TRUE;
}

static BYTE __fastcall ObjectClientOnRandomSound(UNIT *ptUnit)
{
	int nSeconds;

	if (GetTickCount() > ptUnit->field_f4)
	{
		if (SeedRand(&ptUnit->tSeed, 100) < 10)
			SoundInstCreateOrReuse(2505, ptUnit, 0, 0, 0);
		nSeconds = SeedRand(&ptUnit->tSeed, 60);
		ptUnit->field_f4 = GetTickCount() + nSeconds * 1000;
	}
	return TRUE;
}

static BYTE __fastcall ObjectClientOnOpenEnd(UNIT *ptUnit)
{
	if (ptUnit->dwMode == 1 && ptUnit->nAnimPos == (DWORD)(OBJECT_DATA(ptUnit)->ptObjectTxt->Start[1] << 8))
	{
		ptUnit->dwMode = 2;
		ptUnit->nAnimPos = 0;
		GfxUnitLoadSet(ptUnit, 0);
		UnitInitModeAnim(ptUnit);
	}
	return TRUE;
}

static BYTE __fastcall ObjectClientOnSpawnQuestUnits(UNIT *ptUnit)
{
	if (UIQuestLogGetQuestUnitPending() && !UIQuestLogTestQuestUnitSpawned())
		UIQuestLogSpawnQuestUnits(D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit));
	return TRUE;
}

BYTE __fastcall ObjectUpdateByClientFn(UNIT *ptUnit)
{
	OBJECTSTXT *ptTypeData = (OBJECTSTXT *)ObjTblsGetObject(ptUnit->dwClassId);

#line 1381
	D2ASSERT(ptTypeData->bClientProcessFunction < sizeof( sgpfnProcessFunctions ) / \
		sizeof( ptClientObjectProcess ));
	if (ptTypeData->bClientProcessFunction)
		return sgpfnProcessFunctions[ptTypeData->bClientProcessFunction](ptUnit);
	return TRUE;
}

void __fastcall ObjectSetPortalInfo(SCMD_59 *ptCmd)
{
	UNIT *hSrcPortal;
	BYTE bFlags;

#line 1398
	D2ASSERT(ptCmd);
	hSrcPortal = UnitGetFromId(ptCmd->dwPortalId, UNIT_OBJECT);
#line 1401
	D2ASSERT(hSrcPortal);
#line 1404
	D2ASSERT(UnitGetClass(hSrcPortal) == OBJECTCLASS_TOWNPORTAL || UnitGetClass(hSrcPortal) == OBJECTCLASS_PORTALPERMANENT);
#line 1406
	D2ASSERT(ptCmd->bLevelId <= 255);
	OBJECT_DATA(hSrcPortal)->field_04 = ptCmd->bLevelId;
	bFlags = UnitGetObjectFlags(hSrcPortal);
	if (ptCmd->bFlags & 2)
		bFlags |= 2;
	if (ptCmd->bFlags & 1)
		bFlags |= 1;
	UnitSetObjectFlags(hSrcPortal, bFlags);
}

char * __fastcall ObjectGetOwnerName(UNIT *ptUnit)
{
	return OBJECT_DATA(ptUnit)->szName;
}

DWORD __fastcall ObjectSetOwnerName(UNIT *ptUnit, const char *pszName)
{
	return SStrCopy(OBJECT_DATA(ptUnit)->szName, pszName, 16);
}

