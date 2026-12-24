#define D2_THIS_FILE "C:\\D2\\Source\\D2Common\\UNITS\\Units.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "StormImports.h"
#include "D2Macros.h"
#include "UnitsLocal.h"
#include "../DATATBLS/DataTbls.h"
extern "C" DWORD __stdcall D2CommonOrdinal10157(DWORD);

BYTE __stdcall UnitGetPathFlagByte(PTUNIT ptUnit)
{
#line 922
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
		return (BYTE)ptUnit->ptPath->tEndCoord.wX;
	}
	return PathGetFacing(ptUnit->ptPath);
}

PTSKILL __stdcall UnitGetFirstSkill(HUNIT hUnit)
{
#line 1696
	D2ASSERT(hUnit);
	return SkillsHeadGetFirst(hUnit->field_c8);
}

PTSKILL __stdcall UnitGetLeftSkill(HUNIT hUnit)
{
#line 1705
	D2ASSERT(hUnit);
	return SkillsHeadGetLeftSkill(hUnit->field_c8);
}

PTSKILL __stdcall UnitGetRightSkill(HUNIT hUnit)
{
#line 1714
	D2ASSERT(hUnit);
	return SkillsHeadGetRightSkill(hUnit->field_c8);
}

void __stdcall UnitSetSkillThirdCached(HUNIT hUnit, PTSKILL ptSkill)
{
#line 1723
	D2ASSERT(hUnit);
	SkillsHeadSetThirdCached(hUnit->field_c8, ptSkill);
}

PTSKILL __stdcall UnitGetSkillThirdCached(HUNIT hUnit)
{
#line 1732
	D2ASSERT(hUnit);
	return SkillsHeadGetThirdCached(hUnit->field_c8);
}

PTUNIT __fastcall UnitAllocRoomTile(void *pMemPool, int eType)
{
	PTUNIT ptUnit;
	int i;

#line 1741
	D2ASSERT(eType == UNIT_ROOMTILE);
#line 1743
	ptUnit = (PTUNIT)D2ALLOCPOOL(pMemPool, sizeof(UNIT));
	for (i = 0; i < (int)(sizeof(UNIT) / sizeof(DWORD)); i++)
		((DWORD *)ptUnit)[i] = 0;
	ptUnit->dwDropItemCode = 0;
	ptUnit->eType = UNIT_ROOMTILE;
	return ptUnit;
}

void __fastcall UnitSetRoomTilePath(PTUNIT ptUnit, DWORD dwX, DWORD dwY, DWORD dwTarget, DWORD dwKeptTarget)
{
	PTPATH ptPath;

#line 1761
	D2ASSERT(ptUnit);
#line 1763
	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	ptPath = ptUnit->ptPath;
	ptPath->tRoomTileCoord.dwX = dwX;
	ptPath->tRoomTileCoord.dwY = dwY;
	*(DWORD *)&ptPath->tTargetCoord = dwTarget;
	*(DWORD *)&ptPath->wKeptTargetX = dwKeptTarget;
}

DWORD __stdcall UnitGetX(PTUNIT ptUnit)
{
	PTPATH ptPath;

#line 1781
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tRoomTileCoord.dwX;
	ptPath = ptUnit->ptPath;
	if (!(ptPath == NULL)) {
		return PathGetGameX(ptPath); }
	return 0;
}

DWORD __stdcall UnitGetXFixed(PTUNIT ptUnit)
{
#line 1806
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tRoomTileCoord.dwX << 16;
	return PathGetRawX(ptUnit->ptPath);
}

DWORD __stdcall UnitGetYFixed(PTUNIT ptUnit)
{
#line 1828
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tRoomTileCoord.dwY << 16;
	return PathGetRawY(ptUnit->ptPath);
}

void __stdcall UnitSetX(PTUNIT ptUnit, DWORD dwX)
{
#line 1849
	D2ASSERT(ptUnit);
	switch ((int)ptUnit->eType)
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		break;
	default:
#line 1860
		D2ASSERT(0);
	}
	ptUnit->ptPath->tRoomTileCoord.dwX = dwX;
}

DWORD __stdcall UnitGetY(PTUNIT ptUnit)
{
	PTPATH ptPath;

#line 1872
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tRoomTileCoord.dwY;
	ptPath = ptUnit->ptPath;
	if (!(ptPath == NULL)) {
		return PathGetGameY(ptPath); }
	return 0;
}

void __stdcall UnitSetY(PTUNIT ptUnit, DWORD dwY)
{
#line 1895
	D2ASSERT(ptUnit);
	switch ((int)ptUnit->eType)
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
	case UNIT_ROOMTILE:
		break;
	default:
#line 1906
		D2ASSERT(0);
	}
	ptUnit->ptPath->tRoomTileCoord.dwY = dwY;
}

DWORD __stdcall UnitGetSizeX(PTUNIT ptUnit)
{
	PTMONSTATS ptStats;

#line 1918
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		return 2;
	case UNIT_MONSTER:
		ptStats = MonsterTblsGetStats(ptUnit->dwClassId);
		return ptStats->dwSizeX;
	case UNIT_OBJECT:
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->SizeX;
	case UNIT_ITEM:
		return 1;
	case UNIT_MISSILE:
		return ((PTMISSILETBLREC)MissileTblsGetMissile(ptUnit->dwClassId))->Size;
	case UNIT_ROOMTILE:
		return 0;
	}
	return 0;
}

DWORD __stdcall UnitGetSizeY(PTUNIT ptUnit)
{
#line 1948
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		return 2;
	case UNIT_MONSTER:
		return (MonsterTblsGetStats(ptUnit->dwClassId))->SizeY;
	case UNIT_OBJECT:
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->SizeY;
	case UNIT_ITEM:
		return 1;
	case UNIT_MISSILE:
		return ((PTMISSILETBLREC)MissileTblsGetMissile(ptUnit->dwClassId))->Size;
	case UNIT_ROOMTILE:
		return 0;
	}
	return 0;
}

DWORD __stdcall UnitGetScreenX(PTUNIT ptUnit)
{
#line 1978
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tGameCoord.dwX;
	return PathGetScreenX(ptUnit->ptPath);
}

DWORD __stdcall UnitGetScreenY(PTUNIT ptUnit)
{
#line 1999
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->tGameCoord.dwY;
	return PathGetScreenY(ptUnit->ptPath);
}

DWORD __stdcall UnitGetDistanceX(HUNIT hUnitA, HUNIT hUnitB)
{
	PTUNIT ptUnit;
	PTPATH ptPath;
	int nA;
	int nB;
	int nDiff;

	ptUnit = hUnitA;
#line 1781
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		nA = (int)ptUnit->ptPath->tRoomTileCoord.dwX;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		nA = (ptPath != NULL) ? (int)PathGetGameX(ptPath) : 0;
	}
	ptUnit = hUnitB;
#line 1781
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		nB = (int)ptUnit->ptPath->tRoomTileCoord.dwX;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		nB = (ptPath != NULL) ? (int)PathGetGameX(ptPath) : 0;
	}
	nDiff = nA - nB;
	if (nDiff < 0)
		nDiff = -nDiff;
	return (DWORD)nDiff;
}

DWORD __stdcall UnitGetDistanceY(HUNIT hUnitA, HUNIT hUnitB)
{
	PTUNIT ptUnit;
	PTPATH ptPath;
	int nA;
	int nB;
	int nDiff;

	ptUnit = hUnitA;
#line 1872
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		nA = (int)ptUnit->ptPath->tRoomTileCoord.dwY;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		nA = (ptPath != NULL) ? (int)PathGetGameY(ptPath) : 0;
	}
	ptUnit = hUnitB;
#line 1872
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		nB = (int)ptUnit->ptPath->tRoomTileCoord.dwY;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		nB = (ptPath != NULL) ? (int)PathGetGameY(ptPath) : 0;
	}
	nDiff = nA - nB;
	if (nDiff < 0)
		nDiff = -nDiff;
	return (DWORD)nDiff;
}

void __fastcall PathSetScreenX(PTPATH ptPath, DWORD dwValue);
void __fastcall PathSetScreenY(PTPATH ptPath, DWORD dwValue);

void __stdcall UnitSetScreenX(PTUNIT ptUnit, DWORD dwValue)
{
#line 2039
	D2ASSERT(ptUnit);
	PathSetScreenX(ptUnit->ptPath, dwValue);
}

void __stdcall UnitSetScreenY(PTUNIT ptUnit, DWORD dwValue)
{
#line 2051
	D2ASSERT(ptUnit);
	PathSetScreenY(ptUnit->ptPath, dwValue);
}

void __stdcall UnitGetPosition(PTUNIT ptUnit, GAMECOORD *ptOut)
{
	PTPATH ptPath;

#line 2063
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		ptPath = ptUnit->ptPath;
		*ptOut = ptPath->tRoomTileCoord;

		return;
	}
	ptPath = ptUnit->ptPath;
	if (ptPath != NULL)
	{
		ptOut->dwX = PathGetGameX(ptUnit->ptPath);
		ptOut->dwY = PathGetGameY(ptUnit->ptPath);
		return;
	}
	ptOut->dwX = 0;
	ptOut->dwY = 0;
}

void __stdcall UnitGetScreenPosition(PTUNIT ptUnit, GAMECOORD *ptOut)
{
	PTPATH ptPath;

#line 2092
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		ptPath = ptUnit->ptPath;
		*ptOut = ptPath->tGameCoord;
		return;
	}
	ptOut->dwX = PathGetScreenX(ptUnit->ptPath);
	ptOut->dwY = PathGetScreenY(ptUnit->ptPath);
}

void __fastcall UnitSetRoomTileGameCoord(PTUNIT ptUnit, DWORD dwX, DWORD dwY)
{
	PTPATH ptPath;

#line 2116
	D2ASSERT(ptUnit);
#line 2118
	D2ASSERT(ptUnit->eType == UNIT_ROOMTILE);
	ptPath = ptUnit->ptPath;
	ptPath->tGameCoord.dwX = dwX;
	ptPath->tGameCoord.dwY = dwY;
}

DWORD __fastcall UnitGetTypeFlags(PTUNIT ptUnit)
{
	PTOBJECTCLASSINFO ptClassInfo;
	int eType;

#line 2131
	D2ASSERT(ptUnit);
	eType = ptUnit->eType;
	switch (eType)
	{
	case UNIT_OBJECT:
		ptClassInfo = ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo;
		if (ptClassInfo->IsDoor)
		{
			if (ptClassInfo->BlocksVis)
				return 2054;
			if (ptClassInfo->BlockMissile)
				return 2052;
			return 1024;
		}
		if (ptClassInfo->SubClass & 4)
			return 32768;
		if (ptClassInfo->BlockMissile)
			return 1028;
		return 1024;
	case UNIT_ROOMTILE:
		return 1;
	case UNIT_ITEM:
		return 512;
	default:
		return PathGetCollisionMask(ptUnit->ptPath);
	}
}


void __stdcall UnitClearCollision(PTUNIT ptUnit)
{
	DWORD dwSizeY;
	DWORD dwSizeX;
	DWORD dwY;
	DWORD dwX;
	DWORD dwRoom;
	DWORD dwFlags;

	dwSizeY = UnitGetSizeY(ptUnit);
	dwSizeX = UnitGetSizeX(ptUnit);
	dwY = UnitGetY(ptUnit);
	dwX = UnitGetX(ptUnit);
	dwRoom = UnitGetPathRoom(ptUnit);
	dwFlags = UnitGetTypeFlags(ptUnit);
	CollisnClearArea((PTGAMEROOM)dwRoom, dwX, dwY, dwSizeX, dwSizeY, dwFlags);
}

void __stdcall UnitSetCollision(HUNIT hUnit, GAMEROOM *hRoom, int nX, int nY)
{
	DWORD dwSizeX;
	DWORD dwSizeY;
	DWORD dwFlags;

#line 2198
	D2ASSERT(hUnit);
	dwSizeX = UnitGetSizeX(hUnit);
	dwSizeY = UnitGetSizeY(hUnit);
	if (dwSizeX && dwSizeY)
	{
		dwFlags = UnitGetTypeFlags(hUnit);
		CollisnSetArea(hRoom, nX, nY, dwSizeX, dwSizeY, dwFlags);
	}
}

void UNITSTHIS::UnitInitPosition(PTUNIT ptUnit, DWORD dwRoom, DWORD dwTileX, DWORD dwTileY)
{
	PTPATH ptPath;
	DWORD dwA;
	DWORD dwB;

#line 2219
	D2ASSERT(ptUnit);
	ptPath = ptUnit->ptPath;
	*(BYTE *)&ptPath->tEndCoord.wX = 0;
	ptPath->tRoomTileCoord.dwX = dwTileX;
	ptPath->tRoomTileCoord.dwY = dwTileY;
	ptPath->dwRoom = dwRoom;
	dwA = dwTileX;
	dwB = dwTileY;
	DungeonCalcSubtileToScreen((int *)&dwA, (int *)&dwB);
	ptPath->tGameCoord.dwX = dwA;
	ptPath->tGameCoord.dwY = dwB;
}

void __stdcall UnitClearPathRoom(HUNIT hUnit)
{
	PTPATH ptPath;

#line 2242
	D2ASSERT(hUnit);
	if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
	{
		hUnit->ptPath->dwRoom = 0;
		return;
	}
	ptPath = hUnit->ptPath;
	if (ptPath == NULL)
		return;
	PathSetRoom(ptPath, 0);
}

DWORD __stdcall UnitGetPathRoom(PTUNIT ptUnit)
{
	PTPATH ptPath;

#line 2267
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
		return ptUnit->ptPath->dwRoom;
	ptPath = ptUnit->ptPath;
	if (!(ptPath == NULL)) {
		return PathGetRoom(ptPath); }
	return 0;
}

void __stdcall UnitSetTarget(PTUNIT ptUnit, HUNIT hTarget)
{
#line 2289
	D2ASSERT(ptUnit);
#line 2290
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER) ||
		(ptUnit->eType == UNIT_MISSILE));
	PathSetTarget(ptUnit->ptPath, hTarget);
}

DWORD UNITSTHIS::UnitGetTargetType(PTUNIT ptUnit)
{
	DWORD dwType;
	DWORD dwId;

#line 2302
	D2ASSERT(ptUnit);
#line 2303
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER) ||
		(ptUnit->eType == UNIT_MISSILE));
	PathGetTargetSnapshot(ptUnit->ptPath, &dwType, &dwId);
	return dwType;
}

DWORD UNITSTHIS::UnitGetTargetId(PTUNIT ptUnit)
{
	DWORD dwType;
	DWORD dwId;

#line 2319
	D2ASSERT(ptUnit);
#line 2320
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER) ||
		(ptUnit->eType == UNIT_MISSILE));
	PathGetTargetSnapshot(ptUnit->ptPath, &dwType, &dwId);
	return dwId;
}

void __stdcall UnitSetTargetStrict(PTUNIT ptUnit, HUNIT hTarget)
{
#line 2337
	D2ASSERT(ptUnit);
#line 2339
	D2ASSERT((ptUnit->eType == UNIT_PLAYER) || (ptUnit->eType == UNIT_MONSTER));
	PathSetTarget(ptUnit->ptPath, hTarget);
}

void __stdcall UnitUpdateMonsterSpeed(PTUNIT ptUnit)
{
	PTMONSTATS ptMonStats;
	int nSpeed;

#line 2350
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_MONSTER:
		break;
	default:
		return;
	}
	ptMonStats = MonsterTblsGetStats(ptUnit->dwClassId);
	if (ptUnit->ptStats == NULL)
	{
		ptUnit->nAnimRate = ptMonStats->nWalkAnimRate;
		return;
	}
	nSpeed = StatsUnitGetValue(ptUnit, 67);
	ptUnit->nAnimRate = ptMonStats->nWalkAnimRate * nSpeed / 100;
}

PTUNITLOOKUPREC __stdcall UnitGetLookupBytes(DWORD dwArg1Unused, DWORD dwIndex, DWORD *pdwWalkVelocity, DWORD *pdwRunVelocity)
{
	PTUNITLOOKUPREC ptRec;

	ptRec = (PTUNITLOOKUPREC)DataTblsGetCharStats(dwIndex);
	*pdwWalkVelocity = ptRec->WalkVelocity;
	*pdwRunVelocity = ptRec->RunVelocity;
	return ptRec;
}

PTANIMDATAREC __stdcall UnitSetAnimRecord(PTUNIT ptUnit, DWORD eType, DWORD nClass, DWORD nMode)
{
	PTANIMDATAREC ptRec;

#line 2413
	D2ASSERT(ptUnit);
	ptRec = AnimTblsFindSequence((DWORD)ptUnit, nClass, nMode, eType, ptUnit->ptInventory);
	ptUnit->ptAnimRecord = (BYTE *)ptRec;
	return ptRec;
}

static __inline void UnitMakeRunSpeedList(PTUNIT ptUnit, DWORD dwClass)
{
	DWORD dwStatList;
	PTUNITLOOKUPREC ptRec;
	int nWalk;

	dwStatList = (DWORD)StatsAllocList(ptUnit->dwMemPool, 4, 0, ptUnit->eType, ptUnit->dwId);
	ptRec = (PTUNITLOOKUPREC)DataTblsGetCharStats(dwClass);
	nWalk = ptRec->WalkVelocity;
	if (nWalk == 0)
		return;
	StatsListSetValueA((PTSTATLIST)dwStatList, 67, ptRec->RunVelocity * 100 / nWalk - 100);
	StatsUnitLinkList(ptUnit, (PTSTATLIST)dwStatList);
}

static __inline DWORD UnitRollBelow(DWORD *ptSeed, DWORD dwRange)
{
	return dwRange ? SeedRand((struct D2SEED *)ptSeed, dwRange) : 0;
}

static __inline void UnitInitObjectAnim(PTUNIT ptUnit, int nNewMode)
{
	PTOBJECTCLASSINFO ptObjInfo;
	DWORD dwDelta;
	DWORD dwRand;

#line 2495
	D2ASSERT(nNewMode < NUM_OBJECTMODES);
	ptObjInfo = (PTOBJECTCLASSINFO)ObjTblsGetObject(ptUnit->dwClassId);
	ptUnit->nAnimLength = (&ptObjInfo->FrameCnt0)[nNewMode];
	dwDelta = ptObjInfo->FrameDelta[nNewMode];
	ptUnit->nAnimPos = (DWORD)ptObjInfo->Start[nNewMode] << 8;
	if (ptObjInfo->Sync)
	{
		ptUnit->nAnimRate = dwDelta;
		return;
	}
	dwRand = UnitRollBelow(&ptUnit->tSeed, dwDelta >> 3);
	ptUnit->nAnimRate = dwRand - (dwDelta >> 4) + dwDelta;
}

static __inline void UnitStartAnimSequence(PTUNIT ptUnit)
{
	DWORD dwOut1;
	DWORD dwOut2;
	DWORD dwOut3;
	DWORD dwOut4;

	ptUnit->hAnimSequence = (void *)OverlayTblsGetAnimSequence(ptUnit);
#line 2803
	D2ASSERT(ptUnit->hAnimSequence);
	ptUnit->nSeqLength = SequenceGetLengthFixed(ptUnit);
	ptUnit->nSeqPos = 0;
	ptUnit->nSeqRate = 256;
	ptUnit->nAnimLength = SequenceGetFrameCount(ptUnit) << 8;
	TokTblsGetFrameData((BYTE *)ptUnit->hAnimSequence, ptUnit->nSeqPos, (void **)&dwOut1, &dwOut2, &dwOut3, &dwOut4);
	ptUnit->dwSeqMode = dwOut1;
	ptUnit->nAnimPos = dwOut2 << 8;
	ptUnit->bAnimEvent = (BYTE)dwOut4;
	ptUnit->dwFlags0 |= 16384;
}

BOOL __stdcall UnitInitModeAnim(PTUNIT ptUnit)
{
	DWORD dwType;
	DWORD dwClass;
	int nNewMode;
	PTMISSILETBLREC ptMissileRec;

#line 2440
	D2ASSERT(ptUnit);
	ptUnit->bAnimEvent = 0;
	ptUnit->nAnimPos = UnitGetWClassModeValue(ptUnit) << 8;
	dwType = ptUnit->eType;
	nNewMode = (int)ptUnit->dwMode;
	dwClass = ptUnit->dwClassId;
	SkillsClearFlagIfMatched(ptUnit, &dwType, &dwClass, (DWORD *)&nNewMode);
	switch (dwType)
	{
	case UNIT_PLAYER:
		if (nNewMode == 3 || nNewMode == 19)
			UnitMakeRunSpeedList(ptUnit, dwClass);
		if (nNewMode == 18)
		{
			UnitStartAnimSequence(ptUnit);
			UnitUpdateAnimRate(ptUnit);
			break;
		}
		ptUnit->hAnimSequence = NULL;
		UnitUpdateAnimRate(ptUnit);
		ptUnit->nAnimLength = ((PTUNITSEQREC)ptUnit->ptAnimRecord)->dwFrames << 8;
		break;
	case UNIT_MONSTER:
		if (nNewMode == 14)
		{
			UnitStartAnimSequence(ptUnit);
			UnitUpdateAnimRate(ptUnit);
			break;
		}
		UnitUpdateAnimRate(ptUnit);
		ptUnit->hAnimSequence = NULL;
		ptUnit->nAnimLength = ((PTUNITSEQREC)ptUnit->ptAnimRecord)->dwFrames << 8;
		break;
	case UNIT_OBJECT:
		UnitInitObjectAnim(ptUnit, nNewMode);
		break;
	case UNIT_ITEM:
		switch (nNewMode)
		{
		case 3:
			ptUnit->nAnimRate = 0;
			ptUnit->nAnimLength = 4352;
			ptUnit->nAnimPos = 4096;
			break;
		case 5:
			ptUnit->nAnimRate = 256;
			ptUnit->nAnimLength = 4352;
			break;
		}
		break;
	case UNIT_MISSILE:
		ptMissileRec = (PTMISSILETBLREC)MissileTblsGetMissile(ptUnit->dwClassId);
		ptUnit->nAnimRate = 256;
		ptUnit->nAnimLength = (DWORD)ptMissileRec->AnimLen << 8;
		break;
	}
	return TRUE;
}

BOOL __stdcall UnitSetMode(PTUNIT ptUnit, DWORD dwNewMode)
{
#line 2581
	D2ASSERT(ptUnit);
#line 2582
	D2ASSERT(ptUnit->eType != UNIT_ROOMTILE);
	if (ptUnit->dwMode != dwNewMode)
	{
		UnitRoomAddToChangedList(ptUnit);
		ptUnit->dwFlags0 |= 1;
		ptUnit->dwMode = dwNewMode;
		StatsUnitFreeStateLists(ptUnit);
		UnitInitModeAnim(ptUnit);
		return TRUE;
	}
	if (ptUnit->eType != UNIT_MONSTER || ptUnit->dwMode != 1)
	{
		UnitRoomAddToChangedList(ptUnit);
		ptUnit->dwFlags0 |= 1;
	}
	return FALSE;
}

DWORD __stdcall UnitGetRoomChanged(PTUNIT ptUnit)
{
#line 2612
	D2ASSERT(ptUnit);
	switch (ptUnit->eType)
	{
	case UNIT_OBJECT:
	case UNIT_ITEM:
		return ptUnit->ptPath->field_20;
	}
	return PathTestLeftRoom(ptUnit->ptPath);
}

void __stdcall UnitSetRoomChanged(PTUNIT ptUnit, DWORD dwValue)
{
#line 2630
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		ptUnit->ptPath->field_20 = dwValue;
		return;
	}
	PathSetLeftRoom(ptUnit->ptPath, dwValue);
}

void __stdcall UnitSetChanged(HUNIT hUnit, DWORD fEnable)
{
	DWORD dwFlags;
	BOOL fPlayer = FALSE;

	if (fEnable)
	{
		UnitRoomAddToChangedList(hUnit);
		dwFlags = hUnit->dwFlags | 1;
		hUnit->dwFlags = dwFlags;
		if (hUnit->eType == UNIT_PLAYER)
			fPlayer = TRUE;
	}
	else
	{
		hUnit->dwFlags &= 0xFFFFFFFEu;
	}
	if (fPlayer)
		hUnit->dwFlags = dwFlags | 2;
}

static struct { DWORD dwClass; int nRecord; } sgtPlayerInvRecordTable[5] =
{
	{ 0, 0 },
	{ 1, 1 },
	{ 2, 2 },
	{ 3, 3 },
	{ 4, 4 },
};

static int sgnPlayerInvRecordCount = 5;

int __stdcall UnitGetInvRecordIndex(HUNIT hUnit, BYTE bPage)
{
	DWORD i;
	DWORD nCount;
	DWORD dwClass;
	int nRecord;

#line 2679
	D2ASSERT(hUnit);
	nRecord = -1;
	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		switch (bPage)
		{
		case 1:
			return 6;
		case 2:
			return 7;
		case 4:
			return 8;
		case 3:
			return 9;
		}
		nCount = sgnPlayerInvRecordCount;
		dwClass = hUnit->dwClassId;
		for (i = 0; i < nCount; i++)
		{
			if (dwClass == sgtPlayerInvRecordTable[i].dwClass)
			{
				nRecord = sgtPlayerInvRecordTable[i].nRecord;
				break;
			}
		}
		break;
	case UNIT_MONSTER:
		return 5;
	case UNIT_OBJECT:
		switch (hUnit->dwClassId)
		{
		case 338:
			return 10;
		case 339:
			return 11;
		}
		return -1;
	}
	return nRecord;
}

DWORD __stdcall UnitTakeLight(PTUNIT ptUnit)
{
	DWORD dwOld;

#line 2738
	D2ASSERT(ptUnit);
	dwOld = ptUnit->field_84;
	ptUnit->field_84 = 0;
	return dwOld;
}

DWORD __stdcall UnitGetAnimMode(PTUNIT ptUnit)
{
#line 2750
	D2ASSERT(ptUnit);
	if ((ptUnit->eType == UNIT_PLAYER || ptUnit->eType == UNIT_MONSTER) && ptUnit->hAnimSequence != NULL)
		return ptUnit->dwSeqMode;
	return ptUnit->dwMode;
}

void __stdcall UnitSetAnimMode(PTUNIT ptUnit, DWORD dwValue)
{
#line 2766
	D2ASSERT(ptUnit);
	if ((ptUnit->eType == UNIT_PLAYER || ptUnit->eType == UNIT_MONSTER) && ptUnit->hAnimSequence != NULL)
	{
		ptUnit->dwSeqMode = dwValue;
		return;
	}
	ptUnit->dwMode = dwValue;
}

void __stdcall UnitInitAnimState(PTUNIT ptUnit)
{
#line 2800
	D2ASSERT(ptUnit);
	UnitStartAnimSequence(ptUnit);
}

void __stdcall UnitSetAnimSequencePos(PTUNIT ptUnit, DWORD dwFrame)
{
#line 2818
	D2ASSERT(ptUnit);
	ptUnit->nSeqPos = (ptUnit->nSeqPos & 255) + (dwFrame << 8);
}


void __stdcall UnitStepAnimState(PTUNIT ptUnit)
{
	void *hAnimSequence;

	hAnimSequence = ptUnit->hAnimSequence;
	ptUnit->bAnimEvent = 0;
	if (hAnimSequence != NULL)
	{
		DWORD dwRate;
		DWORD dwOldFrame;
		DWORD dwOut1;
		DWORD dwOut2;
		DWORD dwOut3;
		DWORD dwOut4;

		ptUnit->dwFlags0 &= 0xFFFFBFFF;
		dwRate = ptUnit->nSeqRate;
		ptUnit->nSeqPos += dwRate;
		if ((int)ptUnit->nSeqPos >= (int)ptUnit->nSeqLength)
			ptUnit->nSeqPos -= ptUnit->nSeqLength;
		dwOldFrame = ptUnit->dwSeqMode;
		ptUnit->nAnimLength -= dwRate;
		TokTblsGetFrameData((BYTE *)hAnimSequence, ptUnit->nSeqPos, (void **)&dwOut1, &dwOut2, &dwOut3, &dwOut4);
		ptUnit->dwSeqMode = dwOut1;
		ptUnit->nAnimPos = dwOut2 << 8;
		ptUnit->bAnimEvent = (BYTE)dwOut4;
		if (dwOut1 != dwOldFrame)
			ptUnit->dwFlags0 |= 16384;
		return;
	}
	{
		int nStart;
		DWORD dwAccum;
		DWORD dwLimit;
		int nUpper;
		int i;

		if ((int)ptUnit->nAnimRate >= 256)
			nStart = (ptUnit->nAnimPos >> 8) + 1;
		else
			nStart = ptUnit->nAnimPos >> 8;
		dwLimit = ptUnit->nAnimLength;
		dwAccum = ptUnit->nAnimPos + ptUnit->nAnimRate;
		ptUnit->nAnimPos = dwAccum;
		while ((int)dwAccum >= (int)dwLimit)
		{
			nUpper = (int)dwLimit >> 8;
			for (i = nStart; i < nUpper; i++)
				UnitSetAnimEventFlagByte(ptUnit, i);
			ptUnit->nAnimPos -= dwLimit;
			nStart = 0;
			ptUnit->nAnimPos += UnitGetWClassModeValue(ptUnit) << 8;
			dwAccum = ptUnit->nAnimPos;
			dwLimit = ptUnit->nAnimLength;
		}
		nUpper = ptUnit->nAnimPos >> 8;
		for (i = nStart; i <= nUpper; i++)
			UnitSetAnimEventFlagByte(ptUnit, i);
	}
}

void __stdcall UnitStepAnimPos(PTUNIT ptUnit)
{
	ptUnit->nAnimPos += ptUnit->nAnimRate;
	if (ptUnit->nAnimPos >= (int)ptUnit->nAnimLength)
		ptUnit->nAnimPos -= ptUnit->nAnimLength;
}

void __stdcall UnitStepAnimPosTo(PTUNIT ptUnit, DWORD dwLoopFrame, DWORD dwFrameCount)
{
	DWORD dwNew;

	dwFrameCount <<= 8;
	ptUnit->nAnimPos += ptUnit->nAnimRate;
	dwNew = ptUnit->nAnimPos;
	if ((int)dwNew < (int)dwFrameCount)
		return;
	ptUnit->nAnimPos = dwNew + (dwLoopFrame << 8) - dwFrameCount;
}

struct UNITMODEANIMREC
{
	DWORD	field_00;
	DWORD	field_04;
	DWORD	field_08;
	DWORD	field_0c;
	DWORD	field_10;
};
typedef struct UNITMODEANIMREC UNITMODEANIMREC;

struct UNITMODEANIMTABLES
{
	UNITMODEANIMREC	atPlayer[20];
	UNITMODEANIMREC	atMonster[16];
	DWORD	adwStats[5][3];
};
typedef struct UNITMODEANIMTABLES UNITMODEANIMTABLES;

static const UNITMODEANIMTABLES sgtModeAnimTables =
{
	{
		{ 0, 0, 0, 0, 1 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 1, 0, 0, 0 },
		{ 0, 1, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 1, 0, 0, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 0, 0, 0, 0, 1 },
		{ 1, 0, 1, 0, 0 },
		{ 0, 0, 0, 0, 0 },
	},
	{
		{ 0, 0, 0, 0, 1 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 1, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 1, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 0, 0, 0, 0, 0 },
		{ 1, 1, 0, 0, 0 },
		{ 1, 1, 0, 0, 0 },
		{ 1, 1, 0, 0, 0 },
		{ 1, 1, 0, 0, 0 },
		{ 0, 0, 0, 0, 1 },
		{ 0, 0, 0, 0, 0 },
		{ 1, 0, 1, 0, 0 },
		{ 0, 1, 0, 0, 0 },
	},
	{
		{ 92, 93, 94 },
		{ 98, 99, 100 },
		{ 104, 105, 106 },
		{ 101, 102, 103 },
		{ 95, 96, 97 },
	},
};

#define sgtPlayerModeAnim	(sgtModeAnimTables.atPlayer)
#define sgtMonsterModeAnim	(sgtModeAnimTables.atMonster)

static __inline DWORD UnitGetModeFixedRate(PTUNIT ptUnit, DWORD eTOU, DWORD nMode)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		return sgtPlayerModeAnim[nMode].field_10;
	case UNIT_MONSTER:
		return sgtMonsterModeAnim[nMode].field_10;
	}
	return 0;
}

static __inline int UnitSumStats(PTUNIT ptUnit, int nIndex)
{
	int nSum;
	DWORD i;

	nSum = 0;
	for (i = 0; i < 3; i++)
		nSum += (int)StatsGetTotalValue(ptUnit, sgtModeAnimTables.adwStats[nIndex][i]);
	return nSum;
}

static __inline int UnitGetModeSpeedBase(DWORD eTOU, DWORD nClass, DWORD nMode)
{
	int nSpeed;

	switch (eTOU)
	{
	case UNIT_PLAYER:
		return nMode == 3 ? 101 : 213;
	case UNIT_MONSTER:
		nSpeed = (MonsterTblsGetStats(nClass))->nWalkAnimRate;
		if (nMode == 15)
			nSpeed /= 2;
		return nSpeed;
	}
	return 0;
}

extern int UnitGetClassVelocity(DWORD eTOU, DWORD nClass);   __inline int UnitGetClassVelocity(DWORD eTOU, DWORD nClass)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		return ((PTUNITLOOKUPREC)DataTblsGetCharStats(nClass))->WalkVelocity << 8;
	case UNIT_MONSTER:
		return (MonsterTblsGetStats(nClass))->nVelocity << 8;
	}
	return 0;
}

static __inline BOOL UnitTestModeMoving(PTUNIT ptUnit, DWORD eTOU, DWORD nMode)
{
	const UNITMODEANIMREC *ptRec;
	PTSKILL ptSkill;
	DWORD dwFlags;

	switch (eTOU)
	{
	case UNIT_PLAYER:
		ptRec = &sgtPlayerModeAnim[nMode];
		break;
	case UNIT_MONSTER:
		if ((MonsterTblsGetStats(ptUnit->dwClassId))->bIsNPC)
		{
			switch (nMode)
			{
			case 2:
			case 15:
				return TRUE;
			}
			return FALSE;
		}
		ptRec = &sgtMonsterModeAnim[nMode];
		break;
	default:
#line 3077
		D2ASSERT((eTOU == UNIT_PLAYER) || (eTOU == UNIT_MONSTER));
		return FALSE;
	}
	if (ptRec->field_04)
		return TRUE;
	if (!ptRec->field_00)
		return FALSE;
	ptSkill = SkillsHeadGetThirdCached(ptUnit->field_c8);
	if (ptSkill == NULL)
		return FALSE;
	dwFlags = SkillsGetNodeFlags(ptSkill);
	if (!(dwFlags & 1))
		return FALSE;
	if (!(dwFlags & 4096)) {
		return TRUE; }
	return FALSE;
}

static __inline BOOL UnitTestModeAttacking(PTUNIT ptUnit, DWORD eTOU, DWORD nMode)
{
	const UNITMODEANIMREC *ptRec;
	PTSKILL ptSkill;

	switch (eTOU)
	{
	case UNIT_PLAYER:
		ptRec = &sgtPlayerModeAnim[nMode];
		break;
	case UNIT_MONSTER:
		ptRec = &sgtMonsterModeAnim[nMode];
		break;
	default:
#line 3105
		D2ASSERT((eTOU == UNIT_PLAYER) || (eTOU == UNIT_MONSTER));
		return FALSE;
	}
	if (ptRec->field_0c)
		return TRUE;
	if (!ptRec->field_08)
		return FALSE;
	ptSkill = UnitGetSkillThirdCached(ptUnit);
	if (ptSkill == NULL)
		return FALSE;
#line 3115
	if (!(DataTblsGetSkill(SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__)))->UseAttackRate)
		return FALSE;
	return TRUE;
}

static __inline BOOL UnitTestModePair(DWORD eTOU, DWORD nMode, DWORD nPlayerMode, DWORD nMonsterMode)
{
	switch (eTOU)
	{
	case UNIT_PLAYER:
		if (nMode == nPlayerMode)
			return TRUE;
		break;
	case UNIT_MONSTER:
		if (nMode == nMonsterMode)
			return TRUE;
		break;
	}
	return FALSE;
}

extern "C" DWORD __stdcall D2CommonOrdinal11109(DWORD);
#define D2CommonUnitIsBarbarian(hUnit) \
	((BOOL)D2CommonOrdinal11109((DWORD)(hUnit)))
static __inline void UnitSwapPrimaryWeapon(HUNIT hUnit);

void __stdcall UnitUpdateAnimRate(PTUNIT ptUnit)
{
	DWORD eTOU;
	DWORD nClass;
	DWORD nMode;
	PTANIMDATAREC ptAnim;
	int nSum;
	int nRate;
	DWORD dwInventory;
	HUNIT hRight;
	HUNIT hLeft;

	eTOU = ptUnit->eType;
	nClass = ptUnit->dwClassId;
	nMode = ptUnit->dwMode;
	if (eTOU == UNIT_ITEM)
		return;
	SkillsClearFlagIfMatched(ptUnit, &eTOU, &nClass, &nMode);
	ptAnim = UnitSetAnimRecord(ptUnit, eTOU, nClass, nMode);

	if (UnitTestModePair(eTOU, nMode, 10, 7))
	{
		nSum = UnitSumStats(ptUnit, 2);
		ptUnit->nAnimRate = ((nSum + 100) * ptAnim->dwSpeed) / 100;
		return;
	}
	if (UnitTestModePair(eTOU, nMode, 9, 6))
	{
		nSum = UnitSumStats(ptUnit, 3);
		nRate = 50;
		if (StatsGetState(ptUnit, 101))
			nRate = 100;
		nSum += nRate;
		nRate = (int)((nSum * ptAnim->dwSpeed) / 100);
		if (nRate < 1)
			nRate = 1;
		ptUnit->nAnimRate = (DWORD)nRate;
		return;
	}
	if (UnitTestModePair(eTOU, nMode, 4, 3))
	{
		nSum = UnitSumStats(ptUnit, 1);
		ptUnit->nAnimRate = ((nSum + 50) * ptAnim->dwSpeed) / 100;
		return;
	}
	if (UnitTestModePair(eTOU, nMode, 19, 13))
	{
		ptUnit->nAnimRate = (DWORD)UnitGetModeSpeedBase(eTOU, nClass, nMode);
		PathSetVelocity(ptUnit->ptPath, 4096);
		return;
	}
	if (UnitTestModeMoving(ptUnit, eTOU, nMode))
	{
		nSum = UnitSumStats(ptUnit, 4) + StatsUnitGetValue(ptUnit, 67);
		if (nSum < 25)
			nSum = 25;
		ptUnit->nAnimRate = (DWORD)(UnitGetModeSpeedBase(eTOU, nClass, nMode) * nSum / 100);
		PathSetVelocity(ptUnit->ptPath, UnitGetClassVelocity(eTOU, nClass) * nSum / 100);
		return;
	}
	if (UnitTestModeAttacking(ptUnit, eTOU, nMode))
	{
		if (D2CommonUnitIsBarbarian(ptUnit))
			UnitSwapPrimaryWeapon(ptUnit);
		nRate = UnitSumStats(ptUnit, 0);
		nSum = StatsUnitGetValue(ptUnit, 68) + nRate;
		if (D2CommonUnitIsBarbarian(ptUnit))
		{
			dwInventory = ptUnit->ptInventory;
			hRight = INVENTORYGetLocSlot((PTINVENTORY)dwInventory, 4);
			if (!ITEMSTestEffectsActive(hRight))
				hRight = NULL;
			hLeft = INVENTORYGetLocSlot((PTINVENTORY)dwInventory, 5);
			if (!ITEMSTestEffectsActive(hLeft))
				hLeft = NULL;
			if (ITEMSIsA(hRight, 45) && ITEMSIsA(hLeft, 45))
				nSum += 10;
		}
		if (nSum < 15)
			nSum = 15;
		ptUnit->nAnimRate = (ptAnim->dwSpeed * nSum) / 100;
		UnitApplyEquipStatSwap(ptUnit);
		return;
	}
	if (UnitGetModeFixedRate(ptUnit, eTOU, nMode))
	{
		ptUnit->nAnimRate = ptAnim->dwSpeed;
		return;
	}
	nRate = StatsUnitGetValue(ptUnit, 69);
	if (nRate < 0)
		nRate = 0;
	ptUnit->nAnimRate = (ptAnim->dwSpeed * nRate) / 100;
}

#define StatsUnitIsDisguised(hUnit)	StatsUnitTestMatchState(hUnit)

void __stdcall UnitSetMissileAnimRate(HUNIT hUnit, DWORD dwValue)
{
#line 3347
	D2ASSERT(UnitGetType (hUnit) == UNIT_MISSILE || StatsUnitIsDisguised (hUnit));
	hUnit->nAnimRate = dwValue;
}

BOOL __stdcall UnitTestAnimComplete(PTUNIT ptUnit)
{
#line 3365
	D2ASSERT(ptUnit);
	if (ptUnit->hAnimSequence != NULL)
		return ptUnit->nAnimLength == 0;
	return (int)(ptUnit->nAnimRate + ptUnit->nAnimPos) >= (int)ptUnit->nAnimLength;
}

void __stdcall UnitGetAnimFrameAndCount(PTUNIT ptUnit, DWORD *pdwFrame, DWORD *pdwCount)
{
#line 3379
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT) {
		*pdwFrame = (DWORD)(ptUnit->nAnimPos >> 8);
		*pdwCount = (&((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->FrameCnt0)[ptUnit->dwMode];
	} else {
		*pdwFrame = (DWORD)(ptUnit->nAnimPos >> 8);
		*pdwCount = (DWORD)((int)ptUnit->nAnimLength >> 8);
	}
}

void __stdcall UnitGetAnimPosAndLength(HUNIT hUnit, DWORD *pdwPos, DWORD *pdwLength)
{
	if (hUnit == NULL)
	{
		*pdwPos = 0;
		*pdwLength = 0;
		return;
	}
	if (hUnit->eType == UNIT_OBJECT)
	{
		*pdwPos = hUnit->nAnimPos;
		*pdwLength = (&((PTOBJECTUNITDATA)hUnit->uTypeData)->ptClassInfo->FrameCnt0)[hUnit->dwMode];
	}
	else
	{
		*pdwPos = hUnit->nAnimPos;
		*pdwLength = hUnit->nAnimLength;
	}
}

void __stdcall UnitSetAnimEventFlagByte(PTUNIT ptUnit, DWORD dwIndex)
{
	PBYTE pRec;

#line 3417
	D2ASSERT(ptUnit);
	pRec = ptUnit->ptAnimRecord;
	if (pRec[16 + dwIndex] == 1)
		ptUnit->bAnimEvent = 1;
	if (pRec[16 + dwIndex] == 2)
		ptUnit->bAnimEvent = 2;
	if (pRec[16 + dwIndex] == 3)
		ptUnit->bAnimEvent = 3;
	if (pRec[16 + dwIndex] == 4)
		ptUnit->bAnimEvent = 4;
}

DWORD __stdcall UnitGetAnimFrameByte(PTUNIT ptUnit, int nFrame)
{
	void *hAnimSequence;
	DWORD dwOut1;
	DWORD dwOut2;
	DWORD dwOut3;
	DWORD dwOut4;
	BOOL fAttack;

#line 3431
	D2ASSERT(ptUnit);
#line 3432
	D2ASSERT(nFrame < MAX_FRAMES);
	fAttack = FALSE;
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		if (ptUnit->dwMode == 18)
			fAttack = TRUE;
	case UNIT_MONSTER:
		if (ptUnit->dwMode == 14)
			fAttack = TRUE;
	}
	if (fAttack)
	{
		hAnimSequence = (void *)OverlayTblsGetAnimSequence(ptUnit);
		TokTblsGetFrameData((BYTE *)hAnimSequence, nFrame << 8, (void **)&dwOut1, &dwOut2, &dwOut3, &dwOut4);
		return dwOut4;
	}
	return ptUnit->ptAnimRecord[16 + nFrame];
}

DWORD __stdcall UnitTestObjectHasCollision(HUNIT hUnit)
{
	if (!(hUnit->eType != UNIT_OBJECT)) {
		return (&((PTOBJECTUNITDATA)hUnit->uTypeData)->ptClassInfo->HasCollision0)[hUnit->dwMode]; }
	return 1;
}

PTSKILL __stdcall UnitFindSkillByType(HUNIT hUnit, DWORD nSkillId)
{
	PTSKILLTYPEINFO ptTable;
	PTSKILL ptSkill;

	ptTable = (PTSKILLTYPEINFO)DataTblsGetSkill(nSkillId);
#line 3476
	D2ASSERT(ptTable);
	for (ptSkill = UnitGetFirstSkill(hUnit); ptSkill != NULL; ptSkill = ptSkill->ptNext)
	{
		if (ptSkill->ptType == ptTable)
			return ptSkill;
	}
	return NULL;
}

int __stdcall UnitIsDoor(PTUNIT ptUnit)
{
#line 3497
	D2ASSERT(ptUnit);
	if (!(ptUnit->eType != UNIT_OBJECT)) {
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->IsDoor; }
	return 0;
}

BOOL __fastcall UnitDoorOpensAlongY(HUNIT ptUnit)
{
#line 3511
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->Orientation == 1;
}

DWORD __stdcall UnitTestObjectSubclassBitZero(HUNIT hUnit)
{
	if (!(hUnit->eType != UNIT_OBJECT)) {
		if (((PTOBJECTUNITDATA)hUnit->uTypeData)->ptClassInfo->SubClass & 1)
			return 1; }
	return 0;
}

DWORD __stdcall UnitGetObjectClassInfoPtr(PTUNIT ptUnit)
{
#line 3541
	D2ASSERT(ptUnit);
	if (!(ptUnit->eType != UNIT_OBJECT))
		return (DWORD)((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo;
#line 3548
	D2FATAL(NULL);

	return (DWORD)((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo;
}

DWORD __stdcall UnitGetObjectShrine(PTUNIT ptUnit)
{
#line 3559
	D2ASSERT(ptUnit);
	if (!(ptUnit->eType != UNIT_OBJECT))
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->dwShrineData;
#line 3566
	D2FATAL(NULL);

	return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->dwShrineData;
}

void __stdcall UnitSetObjectShrine(PTUNIT ptUnit, DWORD dwValue)
{
#line 3577
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT)
	{
		((PTOBJECTUNITDATA)ptUnit->uTypeData)->dwShrineData = dwValue;
		return;
	}
#line 3584
	D2FATAL(NULL);
}

void __stdcall UnitPathSetExtra(HUNIT hUnit, DWORD dwX, DWORD dwY)
{
	PTPATH hPath;

	hPath = hUnit->ptPath;
#line 3594
	D2ASSERT(hPath);
	PathTurnToSquare(hPath, dwX, dwY, 0);
}

DWORD __stdcall UnitSyncPosition(HUNIT hUnit)
{
	PTPATH ptPath;
	DWORD dwX1;
	DWORD dwY1;
	DWORD dwCachedX;
	DWORD dwCachedY;
	DWORD dwX2;
	DWORD dwY2;

#line 3604
	D2ASSERT(hUnit);

	if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
		dwX1 = hUnit->ptPath->tRoomTileCoord.dwX;
	else
	{
		ptPath = hUnit->ptPath;
		dwX1 = (ptPath != NULL) ? PathGetGameX(ptPath) : 0;
	}
	if (PathGetTargetX(hUnit->ptPath) == dwX1)
	{
		if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
			dwY1 = hUnit->ptPath->tRoomTileCoord.dwY;
		else
		{
			ptPath = hUnit->ptPath;
			dwY1 = (ptPath != NULL) ? PathGetGameY(ptPath) : 0;
		}
		if (PathGetTargetY(hUnit->ptPath) == dwY1)
			return D2CommonOrdinal10157((DWORD)hUnit->ptPath);
	}

	dwCachedY = PathGetTargetY(hUnit->ptPath);
	dwCachedX = PathGetTargetX(hUnit->ptPath);

	if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
		dwX2 = hUnit->ptPath->tRoomTileCoord.dwX;
	else
	{
		ptPath = hUnit->ptPath;
		dwX2 = (ptPath != NULL) ? PathGetGameX(ptPath) : 0;
	}

	if (hUnit->eType == UNIT_OBJECT || ((int)hUnit->eType > UNIT_MISSILE && (int)hUnit->eType <= UNIT_ROOMTILE))
		dwY2 = hUnit->ptPath->tRoomTileCoord.dwY;
	else
	{
		ptPath = hUnit->ptPath;
		dwY2 = (ptPath != NULL) ? PathGetGameY(ptPath) : 0;
	}

	return ((int)StepGetSquareDirection((DWORD)dwX2, (DWORD)dwY2, (DWORD)dwCachedX, (DWORD)dwCachedY));
}

void __stdcall UnitSetLinkedUnitIds(PTUNIT ptUnit, DWORD dwB4, DWORD dwB8)
{
#line 3617
	D2ASSERT(ptUnit);
	ptUnit->dwLinkedUnitType = dwB4;
	ptUnit->dwLinkedUnitId = dwB8;
	if (ptUnit->ptStats != NULL)
		StatsUnitSetActiveStateBit(ptUnit, 98, 1);
	ptUnit->dwFlags |= 1024;
}

void __stdcall UnitSetLinkedUnit(PTUNIT ptUnit, DWORD *pdwPair)
{
#line 3632
	D2ASSERT(ptUnit);
	if (pdwPair != NULL)
	{
		ptUnit->dwLinkedUnitType = pdwPair[0];
		ptUnit->dwLinkedUnitId = pdwPair[2];
		if (ptUnit->ptStats != NULL)
			StatsUnitSetActiveStateBit(ptUnit, 98, 1);
		ptUnit->dwFlags |= 1024;
	}
	else
	{
		ptUnit->dwLinkedUnitType = 0;
		ptUnit->dwLinkedUnitId = 0;
		if (ptUnit->ptStats != NULL)
			StatsUnitSetActiveStateBit(ptUnit, 98, 0);
		ptUnit->dwFlags &= 0xFFFFFBFF;
	}
}

void __stdcall UnitSetSecondLinkedUnit(PTUNIT ptUnit, DWORD *pdwPair)
{
#line 3655
	D2ASSERT(ptUnit);
	if (pdwPair != NULL)
	{
		ptUnit->dwLastAttackerType = pdwPair[0];
		ptUnit->dwLastAttackerId = pdwPair[2];
		ptUnit->dwFlags |= 131072;
	}
	else
	{
		ptUnit->dwLastAttackerType = 0;
		ptUnit->dwLastAttackerId = 0;
		ptUnit->dwFlags &= 0xFFFDFFFF;
	}
}

DWORD __stdcall UnitSetPositionExtra(PTUNIT ptUnit, DWORD dwTargetX, DWORD dwTargetY)
{
	PTPATH ptPath;
	DWORD dwX;
	DWORD dwY;

#line 1781
	D2ASSERT(ptUnit);
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		dwX = ptUnit->ptPath->tRoomTileCoord.dwX;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		dwX = (ptPath != NULL) ? PathGetGameX(ptPath) : 0;
	}
	if (ptUnit->eType == UNIT_OBJECT || ((int)ptUnit->eType > UNIT_MISSILE && (int)ptUnit->eType <= UNIT_ROOMTILE))
	{
		dwY = ptUnit->ptPath->tRoomTileCoord.dwY;
	}
	else
	{
		ptPath = ptUnit->ptPath;
		dwY = (ptPath != NULL) ? PathGetGameY(ptPath) : 0;
	}
	return StepGetSquareDirection(dwX, dwY, dwTargetX, dwTargetY);
}

void __stdcall UnitAddAnimOverlay(PTUNIT ptUnit, DWORD eOverlay, int nFrames)
{
	void *pRecord;

	pRecord = (void *)StatsFindListByMask(ptUnit, 128);
	if (pRecord == NULL)
	{
		pRecord = (void *)StatsAllocList(ptUnit->dwMemPool, 128, (DWORD)pRecord, ptUnit->eType, ptUnit->dwId);
		StatsUnitLinkList(ptUnit, (PTSTATLIST)pRecord);
	}
#line 3692
	D2ASSERT(((int)eOverlay) < 256);
#line 3693
	D2ASSERT(nFrames < 256);
	StatsUnitSetHasOverlay(ptUnit);
	StatsListSetValuePacked((PTSTATLIST)pRecord, 178, eOverlay & 255, nFrames);
	UnitRoomAddToChangedList(ptUnit);
}

static struct { DWORD dwCode; DWORD dwValue; } sgtItemCodeTable[10] =
{
	{ 543973996, 1 },
	{ 543973997, 0 },
	{ 543973992, 3 },
	{ 543974006, 4 },
	{ 543974004, 5 },
	{ 543321210, 6 },
	{ 543323770, 6 },
	{ 543321466, 6 },
	{ 543323258, 6 },
	{ 543320186, 6 },
};
static DWORD sgnItemCodeTable = arrsize(sgtItemCodeTable);

DWORD __stdcall UnitGetItemCodeValue(HUNIT hItem)
{
	PTITEMTYPEDATA ptStats;
	DWORD i;

#line 3707
	D2ASSERT(UnitGetType(hItem) == UNIT_ITEM);
	ptStats = (PTITEMTYPEDATA)ItemTblsGetItemStats(hItem->dwClassId);
#line 3724
	D2ASSERT(ptStats);
	for (i = 0; i < sgnItemCodeTable; i++)
	{
		if (ptStats->code == sgtItemCodeTable[i].dwCode)
			return sgtItemCodeTable[i].dwValue;
	}
	return 2;
}

int __stdcall UnitCalcLifePercent(HUNIT hUnit)
{
	DWORD dwA;
	DWORD dwB;

	dwA = StatsUnitGetValue(hUnit, 6);
	dwB = StatsUnitCalcMaxHp(hUnit);
	if (dwB)
		return (int)((int)dwA * 100 / (int)dwB);
	return 0;
}

BOOL __stdcall UnitTestMonsterSoft(HUNIT hUnit)
{
	PTMONSTERTBLREC ptStats;

#line 3750
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	ptStats = (PTMONSTERTBLREC)MonsterTblsGetStats(hUnit->dwClassId);
#line 3754
	D2ASSERT(ptStats);
	return ptStats->bSoft != 0;
}


void __stdcall UnitCreatePlrInfo(PTUNIT ptUnit)
{
	PTPLRINFO ptPlrInfo;
	int i;

#line 3768
	D2ASSERT(ptUnit);
#line 3770
	D2ASSERTMSG(ptUnit->uTypeData == 0, "ptUnit->uTypeData.ptPlrInfo == NULL");
#line 3771
	ptPlrInfo = (PTPLRINFO)D2ALLOCPOOL(ptUnit->dwMemPool, sizeof(PLRINFO));
	ptUnit->uTypeData = (DWORD)ptPlrInfo;
	for (i = 0; i < (int)(sizeof(PLRINFO) / sizeof(DWORD)); i++)
		((DWORD *)ptPlrInfo)[i] = 0;
	((PTPLRINFO)ptUnit->uTypeData)->szName[0] = 0;
	for (i = 0; i < 3; i++)
	{
		((PTPLRINFO)ptUnit->uTypeData)->apQuestRecords[i] = (DWORD)QuestRecordNew((void *)ptUnit->dwMemPool);
		((PTPLRINFO)ptUnit->uTypeData)->apwWaypoints[i]
			= (DWORD)WaypointNewHistory((void *)ptUnit->dwMemPool);
	}
	((PTPLRINFO)ptUnit->uTypeData)->dwPortalLevelBits = DungeonGetPortalLevelBit(LEVEL_ACT_1_TOWN);
	((PTPLRINFO)ptUnit->uTypeData)->bBusy = 0;
	MonsterKillsLogClearRecord((DWORD)ptUnit);
}

void __stdcall UnitFreePlrInfo(DWORD dwPool, PTUNIT ptUnit)
{
	int i;

#line 3791
	D2ASSERT(ptUnit);
#line 3793
	D2ASSERTMSG(ptUnit->uTypeData, "ptUnit->uTypeData.ptPlrInfo");
	for (i = 0; i < 3; i++)
	{
		QuestRecordFree((void *)dwPool, (PTQUESTBITARRAY)((PTPLRINFO)ptUnit->uTypeData)->apQuestRecords[i]);
		WaypointFreeHistory((void *)dwPool, (WORD *)((PTPLRINFO)ptUnit->uTypeData)->apwWaypoints[i]);
	}
#line 3800
	D2FREEPOOL(dwPool, ptUnit->uTypeData);
	ptUnit->uTypeData = 0;
}

void __stdcall UnitSetPlayerName(PTUNIT ptUnit, const char *pszName)
{
#line 3833
	D2ASSERT(ptUnit);
#line 3835
	D2ASSERTMSG(ptUnit->uTypeData, "ptUnit->uTypeData.ptPlrInfo");
#line 3836
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	SStrCopy(((PTPLRINFO)ptUnit->uTypeData)->szName, pszName, 2147483647);
}

char * __stdcall UnitGetPlayerName(PTUNIT ptUnit)
{
#line 3847
	D2ASSERT(ptUnit);
#line 3849
	D2ASSERTMSG(ptUnit->uTypeData, "ptUnit->uTypeData.ptPlrInfo");
#line 3850
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	return ((PTPLRINFO)ptUnit->uTypeData)->szName;
}

PTPLRINFO __stdcall UnitGetPlrInfo(PTUNIT ptUnit)
{
#line 3862
	D2ASSERT(ptUnit);
#line 3864
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	return (PTPLRINFO)ptUnit->uTypeData;
}

void __stdcall UnitSetPlayerLevelBits(PTUNIT ptUnit, DWORD dwValue)
{
#line 3873
	D2ASSERT(ptUnit);
#line 3874
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	((PTPLRINFO)ptUnit->uTypeData)->dwPortalLevelBits = dwValue;
}

DWORD __stdcall UnitGetPlayerLevelBits(PTUNIT ptUnit)
{
#line 3883
	D2ASSERT(ptUnit);
#line 3884
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	return ((PTPLRINFO)ptUnit->uTypeData)->dwPortalLevelBits;
}

DWORD __stdcall UnitGetObjectNameOffset(PTUNIT ptUnit)
{
#line 3893
	D2ASSERT(ptUnit);
	if (!(ptUnit->eType != UNIT_OBJECT)) {
		return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->ptClassInfo->NameOffset; }
	return 0;
}

BYTE __stdcall UnitGetObjectFlags(PTUNIT ptUnit)
{
#line 3910
	D2ASSERT(ptUnit);
#line 3911
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	return ((PTOBJECTUNITDATA)ptUnit->uTypeData)->bFlags;
}

void __stdcall UnitSetObjectFlags(PTUNIT ptUnit, BYTE bValue)
{
#line 3921
	D2ASSERT(ptUnit);
#line 3922
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	((PTOBJECTUNITDATA)ptUnit->uTypeData)->bFlags = bValue;
}

BOOL __stdcall UnitTestObjectFlags(PTUNIT ptUnit, BYTE bMask)
{
#line 3932
	D2ASSERT(ptUnit);
#line 3933
	D2ASSERT(ptUnit->eType == UNIT_OBJECT);
	return (((PTOBJECTUNITDATA)ptUnit->uTypeData)->bFlags & bMask) != 0;
}

DWORD __stdcall UnitGetOverlayHeightClass(HUNIT hUnit)
{
	PTMONSTERTBLREC ptRec;

	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		return 1;
	case UNIT_MONSTER:
		ptRec = (PTMONSTERTBLREC)MonsterTblsGetStats(hUnit->dwClassId);
		return (DWORD)ptRec->OverlayHeight - 1;
	}
	return 0;
}


int __stdcall UnitCalcArmorClassWithBonus(HUNIT hUnit)
{
	int nValue;
	int nPercent;
	DWORD dwInventory;
	PTSKILL ptSkill;
	HUNIT hShield;

	nValue = StatsUnitGetValue(hUnit, 31);
	nValue += StatsUnitGetValue(hUnit, 2) / 4;
	if (StatsGetState(hUnit, 101))
	{
		dwInventory = hUnit->ptInventory;
		hShield = NULL;
		ptSkill = SkillsFindByKey(hUnit, 117);
		if (ptSkill != NULL && INVENTORYFindShieldInHands((PTINVENTORY)dwInventory, &hShield))
		{
#line 3974
			D2ASSERT(hShield);
			nValue += SkillsCalcParamThreeByLevel(SKILL_HOLY_SHIELD, SkillsCalcNodeLevel(hUnit, ptSkill, 1)) * StatsUnitGetValue(hShield, 31) / 100;
		}
	}
	nPercent = (int)StatsGetTotalValue(hUnit, 171);
	if (nValue > 0)
		nValue += nPercent * nValue / 100;
	else
		nValue += nPercent * nValue / -100;
	return nValue;
}

DWORD __stdcall UnitGetAttackerIndexedValue(HUNIT hAttacker)
{
	DWORD dwBase;
	DWORD dwIndex;

#line 3995
	D2ASSERT(UnitGetType ( hAttacker ) == UNIT_PLAYER);
	dwBase = StatsUnitGetValue(hAttacker, 19);
	dwIndex = StatsUnitGetValue(hAttacker, 2);
	return dwBase + dwIndex * 4 - 28;
}

HUNIT __stdcall UnitGetActiveWeapon(HUNIT hUnit)
{
	PTINVENTORY ptInventory;
	HUNIT hItem;
	DWORD dwOut3;
	DWORD dwOut4;
	PTSKILL ptSkill;

	if (hUnit->eType == UNIT_PLAYER)
	{
		ptInventory = (PTINVENTORY)hUnit->ptInventory;
		if (INVENTORYGetWeapon(ptInventory, &hItem, (int *)&dwOut3, (int *)&dwOut4))
		{
			if (hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == 4)
			{
				ptSkill = SkillsHeadGetThirdCached(hUnit->field_c8);
				if (!ptSkill)
					return hItem;
#line 4021
				switch (SkillsGetNodeType(ptSkill, D2_THIS_FILE, __LINE__))
				{
				case 4:
				case 5:
					hItem = INVENTORYGetBodyLocItem(ptInventory, 6);
					break;
				case 133:
				case 147:
					if ((int)(hUnit->nSeqPos & 0xFFFFFF00) > 512)
						hItem = INVENTORYGetBodyLocItem(ptInventory, 6);
					else
						hItem = INVENTORYGetBodyLocItem(ptInventory, 5);
					break;
				case 140:
					if ((int)(hUnit->nSeqPos & 0xFFFFFF00) > 1536)
						hItem = INVENTORYGetBodyLocItem(ptInventory, 6);
					else
						hItem = INVENTORYGetBodyLocItem(ptInventory, 5);
					break;
				default:
					hItem = INVENTORYGetBodyLocItem(ptInventory, 5);
					if (!hItem || !ITEMSIsA(hItem, 45))
						hItem = INVENTORYGetBodyLocItem(ptInventory, 6);
					break;
				}
				if (!ITEMSIsA(hItem, 45) || !ITEMSTestEffectsActive(hItem))
					return NULL;
			}
			return hItem;
		}
	}
	return NULL;
}

static const DWORD sgadwWClassModeTbl[60] =
{
	1, 1, 0, 0, 0,
	0, 0, 0, 0, 0,
	2, 2, 0, 0, 0,
	2, 2, 0, 0, 0,
	2, 2, 0, 0, 0,
	2, 2, 0, 0, 0,
	2, 2, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
	0, 0, 0, 0, 0,
};

DWORD __stdcall UnitGetWClassModeValue(PTUNIT ptUnit)
{
	DWORD eType;
	DWORD nClass;
	DWORD nMode;
	HUNIT hWeapon;
	WORD wIndex;

	eType = ptUnit->eType;
	nClass = ptUnit->dwClassId;
	nMode = ptUnit->dwMode;
	SkillsClearFlagIfMatched(ptUnit, &eType, &nClass, &nMode);
	if (eType != UNIT_PLAYER)
		return 0;
	switch ((int)nMode)
	{
	case 7:
	case 8:
		break;
	case 15:
		if (ptUnit->eType == UNIT_PLAYER && ptUnit->dwClassId == 4)
		{
			hWeapon = UnitGetActiveWeapon(ptUnit);
			wIndex = 0;
			if (hWeapon != NULL)
				wIndex = ITEMSGetWClassIndex(hWeapon);
			return sgadwWClassModeTbl[nClass + wIndex * 5];
		}
		return 0;
	default:
		return 0;
	}
	hWeapon = UnitGetActiveWeapon(ptUnit);
	wIndex = 0;
	if (hWeapon != NULL)
		wIndex = ITEMSGetWClassIndex(hWeapon);
	return sgadwWClassModeTbl[nClass + wIndex * 5];
}

DWORD __stdcall UnitGetWeaponNumber(HUNIT hUnit)
{
	HUNIT hItem;
	DWORD dwOut3;
	DWORD dwOut4;
	PTMONSTATS ptStats;
	DWORD dwValue;
	DWORD dwResult;

#line 4182
	D2ASSERT(hUnit);
	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		dwResult = INVENTORYGetWeapon((PTINVENTORY)hUnit->ptInventory, &hItem, (int *)&dwOut3, (int *)&dwOut4);
		if (!dwResult)
			return dwResult;
		return ITEMSGetTypeRangeAdder(hItem) & 255;
	case UNIT_MONSTER:
		ptStats = MonsterTblsGetStats(hUnit->dwClassId);
#line 4202
		D2ASSERT(ptStats);
		dwValue = ptStats->bMeleeRng;
		if (dwValue != 255)
			return dwValue;
		COMPOSITGetUnitWeaponClass(hUnit, hUnit->ptInventory, (DWORD)&hItem, (DWORD)-1, 1);
		return (DWORD)hItem == 6 ? 2 : 0;
	}
	return 0;
}

static BOOL __fastcall UnitTestLineCollision(DWORD dwX1, DWORD dwY1, int nSize1, DWORD dwX2, DWORD dwY2, int nSize2, GAMEROOM *hRoom, DWORD dwMask);

BOOL __stdcall UnitTestLineBlockedToPoint(HUNIT hUnit, DWORD dwX, DWORD dwY, DWORD dwMask)
{
	DWORD dwRoom;
	DWORD dwUnitX;
	DWORD dwUnitY;
	DWORD dwSize;

	if (!hUnit)
		return FALSE;
	dwRoom = UnitGetPathRoom(hUnit);
	if (!dwRoom)
		return FALSE;
	dwUnitX = UnitGetX(hUnit);
	dwUnitY = UnitGetY(hUnit);
	dwSize = UnitGetSizeX(hUnit);
	return UnitTestLineCollision(dwUnitX, dwUnitY, (int)dwSize, dwX, dwY, 2, (GAMEROOM *)dwRoom, dwMask);
}

static BOOL __fastcall UnitTestLineCollision(DWORD dwX1, DWORD dwY1, int nSize1, DWORD dwX2, DWORD dwY2, int nSize2, GAMEROOM *hRoom, DWORD dwMask)
{
	DWORD dwMinX1;
	DWORD dwMaxX1;
	DWORD dwMinY1;
	DWORD dwMaxY1;
	DWORD dwMinX2;
	DWORD dwMaxX2;
	DWORD dwMinY2;
	DWORD dwMaxY2;
	int nHalf;
	int nDX;
	int nDY;
	int nAX;
	int nAY;
	int nSX;
	int nSY;
	int nErr;
	DWORD dwX;
	DWORD dwY;

	dwX = dwX1;
	dwY = dwY1;
	nHalf = nSize1 >> 1;
	dwMinX1 = dwX1 - nHalf;
	dwMaxX1 = dwX1 + nHalf;
	dwMinY1 = dwY1 - nHalf;
	dwMaxY1 = dwY1 + nHalf;
	nHalf = nSize2 >> 1;
	dwMinX2 = dwX2 - nHalf;
	dwMaxX2 = dwX2 + nHalf;
	dwMinY2 = dwY2 - nHalf;
	dwMaxY2 = dwY2 + nHalf;
	hRoom = DungeonFindRoomGame(hRoom, (int)dwX1, (int)dwY1);
	nDX = (int)(dwX2 - dwX1);
	nDY = (int)(dwY2 - dwY1);
	nAX = (nDX < 0 ? -nDX : nDX) * 2;
	nAY = (nDY < 0 ? -nDY : nDY) * 2;
	nSX = (nDX < 0) ? -1 : 1;
	nSY = (nDY < 0) ? -1 : 1;
	if (nAX > nAY)
	{
		nErr = nAY - nAX / 2;
		for (;;)
		{
			if (dwX < dwMinX1 || dwX > dwMaxX1 || dwY < dwMinY1 || dwY > dwMaxY1)
			{
				if (CollisnTestPoint(hRoom, dwX, dwY, dwMask))
					return TRUE;
			}
			if (dwX >= dwMinX2 && dwX <= dwMaxX2 && dwY >= dwMinY2 && dwY <= dwMaxY2)
				return FALSE;
			if (nErr >= 0)
			{
				dwY += nSY;
				nErr -= nAX;
			}
			dwX += nSX;
			nErr += nAY;
		}
	}
	nErr = nAX - nAY / 2;
	for (;;)
	{
		if (dwX < dwMinX1 || dwX > dwMaxX1 || dwY < dwMinY1 || dwY > dwMaxY1)
		{
			if (CollisnTestPoint(hRoom, dwX, dwY, dwMask))
				return TRUE;
		}
		if (dwX >= dwMinX2 && dwX <= dwMaxX2 && dwY >= dwMinY2 && dwY <= dwMaxY2)
			return FALSE;
		if (nErr >= 0)
		{
			dwX += nSX;
			nErr -= nAY;
		}
		dwY += nSY;
		nErr += nAX;
	}
}

BOOL __stdcall UnitTestLineBlocked(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask)
{
	DWORD dwRoom;
	DWORD dwX1;
	DWORD dwY1;
	DWORD dwSize1;
	DWORD dwX2;
	DWORD dwY2;
	DWORD dwSize2;

#line 4329
	D2ASSERT(hUnit1);
#line 4330
	D2ASSERT(hUnit2);
	dwRoom = UnitGetPathRoom(hUnit1);
	if (!dwRoom)
		return FALSE;
	dwX1 = UnitGetX(hUnit1);
	dwY1 = UnitGetY(hUnit1);
	dwSize1 = UnitGetSizeX(hUnit1);
	dwX2 = UnitGetX(hUnit2);
	dwY2 = UnitGetY(hUnit2);
	dwSize2 = UnitGetSizeX(hUnit2);
	return UnitTestLineCollision(dwX1, dwY1, (int)dwSize1, dwX2, dwY2, (int)dwSize2, (GAMEROOM *)dwRoom, dwMask);
}

BOOL __stdcall UnitTestLineBlockedIgnoring(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask)
{
	DWORD dwRoom;
	DWORD dwX1;
	DWORD dwY1;
	DWORD dwX2;
	DWORD dwY2;
	BOOL fCleared1;
	BOOL fCleared2;
	BOOL fBlocked;

	if (!hUnit1 || !hUnit2)
		return FALSE;
	dwRoom = UnitGetPathRoom(hUnit1);
	if (dwRoom) {
		dwX1 = UnitGetX(hUnit1);
		dwY1 = UnitGetY(hUnit1);
		dwX2 = UnitGetX(hUnit2);
		dwY2 = UnitGetY(hUnit2);
		fCleared1 = FALSE;
		fCleared2 = FALSE;
		if (dwMask & UnitGetTypeFlags(hUnit1))
			fCleared1 = PathClearCollisionByType(hUnit1, 0);
		if (dwMask & UnitGetTypeFlags(hUnit2))
			fCleared2 = PathClearCollisionByType(hUnit2, 0);
		fBlocked = UnitTestLineCollision(dwX1, dwY1, 0, dwX2, dwY2, 2, (GAMEROOM *)dwRoom, dwMask);
		if (fCleared1)
			PathSetCollisionByType(hUnit1);
		if (fCleared2)
			PathSetCollisionByType(hUnit2);
		return fBlocked; }
	return FALSE;
}


BOOL __stdcall UnitTestPositionClear(HUNIT hUnitA, HUNIT hUnitB, DWORD dwDistanceAdjust)
{
	DWORD dwSize;
	int nDist;

	if (!hUnitB || !hUnitA)
		return 0;
	if (hUnitB->eType == UNIT_MONSTER)
	{
		DWORD dwFlags = MonsterUnitGetTypeLocalIndex(hUnitB);

		if (dwFlags == 261 || dwFlags == 258)
		{
			nDist = (int)UnitCalcEdgeDistance(hUnitA, hUnitB);
			dwSize = UnitGetWeaponNumber(hUnitA);
			if ((int)(dwSize + 8) > nDist)
				return 1;
		}
	}
	dwSize = UnitGetWeaponNumber(hUnitA) + 1;
	nDist = (int)UnitCalcEdgeDistance(hUnitA, hUnitB);
	if (nDist > 0)
	{
		nDist += (int)dwDistanceAdjust;
		if ((int)dwSize < nDist)
			return 0;
	}
	return UnitTestLineBlocked(hUnitA, hUnitB, 2052) == 0;
}

BOOL __stdcall UnitTestModeGroup(HUNIT hUnit)
{
	DWORD dwMode;

	if (!hUnit)
		return FALSE;
	switch (hUnit->eType)
	{
	case UNIT_MISSILE:
#line 4465
		D2ASSERT(UnitGetType (hUnit) != UNIT_MISSILE);
	case UNIT_MONSTER:
		switch (hUnit->dwMode)
		{
		case 2:
		case 15:
			return TRUE;
		case 8:
		case 9:
			if (MonsterUnitGetTypeLocalIndex(hUnit) == 110)
				return TRUE;
			return FALSE;
		}
		return FALSE;
	case UNIT_PLAYER:
		dwMode = hUnit->hAnimSequence ? hUnit->dwSeqMode : hUnit->dwMode;
		switch (dwMode)
		{
		case 2:
		case 3:
		case 6:
			return TRUE;
		}
		return FALSE;
	}
	return FALSE;
}

DWORD __stdcall UnitGetThreeIfInModeGroup(HUNIT hUnit)
{
	return UnitTestModeGroup(hUnit) ? 3 : 0;
}

DWORD __fastcall UnitGetStateByte(HUNIT hUnit)
{
	PTMONSTERTBLREC ptRec;
	DWORD dwHandle;
	DWORD dwClassId;

	if (hUnit->eType == UNIT_PLAYER)
	{
		dwHandle = (DWORD)UnitGetActiveWeapon(hUnit);
		if (dwHandle != 0)
			return ITEMSGetTypeHitClass((HUNIT)dwHandle) & 255;
		return 1;
	}
	if (hUnit->eType == UNIT_MONSTER)
	{
		dwClassId = hUnit->dwClassId;
		return ((PTMONSTERTBLREC)MonsterTblsGetStats(dwClassId))->HitClass;
	}
	return 0;

}

DWORD __fastcall UnitGetItemFlagsWord(HUNIT hUnit)
{
	DWORD dwHandle;

	dwHandle = (DWORD)UnitGetActiveWeapon(hUnit);
	if (dwHandle)
		return ITEMSGetWClassIndex((HUNIT)dwHandle) & 65535;
	return 0;
}

DWORD __stdcall UnitGetCombinedStatDelta(DWORD dwArg)
{
	DWORD dwA;
	DWORD dwB;
	DWORD dwC;
	DWORD dwD;
	DWORD dwDeltaA;
	DWORD dwDeltaB;

	dwA = StatsUnitCalcMaxHp((HUNIT)dwArg);
	dwB = StatsUnitCalcMaxMana((HUNIT)dwArg);
	dwC = StatsUnitGetValue((HUNIT)dwArg, 6);
	dwD = StatsUnitGetValue((HUNIT)dwArg, 8);

	dwDeltaA = 0;
	dwDeltaB = 0;
	if (dwA > dwC)
		dwDeltaA = (dwA - dwC) >> 8;
	if (dwB > dwD)
		dwDeltaB = (dwB - dwD) >> 8;
	if (dwDeltaA == 0 && dwDeltaB == 0)
		return 0;
	return ((DWORD)StatsUnitGetValue((HUNIT)dwArg, 12) * (dwDeltaA + dwDeltaB)) >> 2;
}

DWORD __stdcall UnitCalcGoldLimit(DWORD dwArg)
{
	return (DWORD)StatsUnitGetValue((HUNIT)dwArg, 12) * 10000;
}

static __inline void UnitSwapPrimaryWeapon(HUNIT hUnit)
{
	DWORD hOtherWeapon;
	DWORD hPrimaryWeapon;

	hOtherWeapon = (DWORD)UnitGetActiveWeapon(hUnit);
	hPrimaryWeapon = (DWORD)INVENTORYFindEquippedMatch((PTINVENTORY)hUnit->ptInventory);
	if (hOtherWeapon == 0)
		return;
	if (hOtherWeapon == hPrimaryWeapon)
		return;
#line 4574
	D2ASSERT(hPrimaryWeapon);
	if (StatsTestModifying((HUNIT)hOtherWeapon) != FALSE)
	{
		StatsUnitRemoveDye(hUnit, (HUNIT)hOtherWeapon);
		StatsUnitApplyDye(hUnit, (HUNIT)hOtherWeapon, 1);
	}
	if (StatsTestModifying((HUNIT)hPrimaryWeapon) != FALSE)
	{
		StatsUnitRemoveDye(hUnit, (HUNIT)hPrimaryWeapon);
		StatsUnitApplyDye(hUnit, (HUNIT)hPrimaryWeapon, 0);
	}
}

void __stdcall UnitApplyPrimaryWeaponSwap(HUNIT hUnit)
{
	if (hUnit->eType != UNIT_PLAYER)
		return;
	if (hUnit->dwClassId != 4)
		return;
	UnitSwapPrimaryWeapon(hUnit);
}

void __stdcall UnitApplyEquipStatSwap(HUNIT hUnit)
{
	DWORD dwNewItem;
	DWORD dwOldItem;

	if (hUnit->eType != UNIT_PLAYER || hUnit->dwClassId != 4)
		return;
	dwOldItem = (DWORD)UnitGetActiveWeapon(hUnit);
	dwNewItem = (DWORD)INVENTORYFindEquippedMatch((PTINVENTORY)hUnit->ptInventory);
	if (dwNewItem != 0 && StatsTestModifying((HUNIT)dwNewItem))
	{
		StatsUnitRemoveDye(hUnit, (HUNIT)dwNewItem);
		StatsUnitApplyDye(hUnit, (HUNIT)dwNewItem, 1);
	}
	if (dwOldItem != 0 && dwOldItem != dwNewItem && StatsTestModifying((HUNIT)dwOldItem))
	{
		StatsUnitRemoveDye(hUnit, (HUNIT)dwOldItem);
		StatsUnitApplyDye(hUnit, (HUNIT)dwOldItem, 0);
	}
}

BYTE __stdcall UnitTestEquipSlotConflict(HUNIT hUnit, DWORD dwItemArg)
{
	DWORD dwKind;
	DWORD dwContainer;
	DWORD dwSlotA;
	DWORD dwSlotB;

	dwKind = ITEMSGetCategory((HUNIT)dwItemArg) & 255;
	if (dwKind == 5 || dwKind == 4)
	{
		dwContainer = hUnit->ptInventory;
		dwSlotA = (DWORD)INVENTORYGetLocSlot((PTINVENTORY)dwContainer, 4);
		if (!ITEMSTestEffectsActive((HUNIT)dwSlotA))
			dwSlotA = 0;
		dwSlotB = (DWORD)INVENTORYGetLocSlot((PTINVENTORY)dwContainer, 5);
		if (!ITEMSTestEffectsActive((HUNIT)dwSlotB))
			dwSlotB = 0;
		if (dwSlotA != 0 && dwSlotB != 0 && !ITEMSGetTypeTwoHanded((HUNIT)dwSlotA) && !ITEMSGetTypeTwoHanded((HUNIT)dwSlotB) && hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == 4 && (HUNIT)(HUNIT)(HUNIT)(HUNIT)(HUNIT)(HUNIT)(HUNIT)(HUNIT)(HUNIT)(HUNIT)(HUNIT)dwItemArg != INVENTORYFindEquippedMatch((PTINVENTORY)dwContainer))
		{
			return 6;
		}
	}
	return ITEMSGetTypeComponent((HUNIT)dwItemArg);
}

void __stdcall UnitSyncPlayerRightSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	HSKILL hSkill;

	if (ptUnit->eType != 0)
		return;
#line 3862
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4663
	D2ASSERT(ptInfo);
	hSkill = SkillsHeadGetRightSkill(ptUnit->field_c8);
#line 4665
	ptInfo->dwRightSkillId = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
}

void __stdcall UnitSyncPlayerLeftSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;
	HSKILL hSkill;

	if (ptUnit->eType != 0)
		return;
#line 3862
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4676
	D2ASSERT(ptInfo);
	hSkill = SkillsHeadGetLeftSkill(ptUnit->field_c8);
#line 4678
	ptInfo->dwLeftSkillId = SkillsGetNodeType(hSkill, D2_THIS_FILE, __LINE__);
}

DWORD __stdcall UnitGetPlayerRightSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != 0)
		return 0;
#line 3862
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4689
	D2ASSERT(ptInfo);
	return ptInfo->dwRightSkillId;
}

DWORD __stdcall UnitGetPlayerLeftSkill(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != 0)
		return 0;
#line 3862
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4700
	D2ASSERT(ptInfo);
	return ptInfo->dwLeftSkillId;
}

DWORD __stdcall UnitSetPlayerWeaponId(PTUNIT ptUnit, PTUNIT hWeapon)
{
	PTPLRINFO ptInfo;

	if (ptUnit->eType != 0)
		return (DWORD)ptUnit;
#line 3862
	D2ASSERT(ptUnit);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4711
	D2ASSERT(ptInfo);
	if (hWeapon != NULL)
	{
#line 4715
		D2ASSERT(UnitGetType (hWeapon) == UNIT_ITEM);
		ptInfo->dwWeaponId = hWeapon->dwId;
	}
	else
	{
		ptInfo->dwWeaponId = 0;
	}
	return (DWORD)ptInfo;
}

DWORD __stdcall UnitGetPlayerWeaponId(PTUNIT ptUnit)
{
	PTPLRINFO ptInfo;

#line 3862
	D2ASSERT(ptUnit);
#line 3864
	D2ASSERT(ptUnit->eType == UNIT_PLAYER);
	ptInfo = (PTPLRINFO)ptUnit->uTypeData;
#line 4729
	D2ASSERT(ptInfo);
	return ptInfo->dwWeaponId;
}

DWORD __stdcall UnitCalcGoldBankLimit(DWORD dwArg)
{
	int nStat;

	nStat = StatsUnitGetValue((HUNIT)dwArg, 12);
	return (DWORD)(nStat / 10 + 1) * 50000;
}

DWORD __fastcall UnitTestMonsterCombinedFlag(HUNIT hUnit)
{
	PTMONSTERTBLREC ptRec;

	ptRec = (PTMONSTERTBLREC)MonsterTblsGetStats((int)hUnit);
	if (ptRec == NULL)
		return 0;
	if (ptRec->bModeW == 0)
		return 0;
	if (ptRec->eBoss != 0)
		return 0;
	return ptRec->bSwitch != 0;
}

void __fastcall UnitSetObjectLinks(HUNIT hUnit, DWORD dwValue)
{
#line 4778
	D2ASSERT(hUnit);
	hUnit->field_9c = dwValue;
}

DWORD __fastcall UnitGetObjectLinks(HUNIT hUnit)
{
#line 4786
	D2ASSERT(hUnit);
	return hUnit->field_9c;
}

void __stdcall UnitAllocAuxBlock(HUNIT hUnit)
{
	PTUNITAUXBLOCK ptAux;
	DWORD i;

	if (hUnit->ptPath != NULL)
		return;
#line 4797
	ptAux = (PTUNITAUXBLOCK)D2ALLOCPOOL((void *)hUnit->dwMemPool, sizeof(UNITAUXBLOCK));
	hUnit->ptPath = (struct PATH *)ptAux;
	for (i = 0; i < sizeof(UNITAUXBLOCK) / sizeof(DWORD); i++)
		((DWORD *)ptAux)[i] = 0;
}

void __stdcall UnitFreeAuxBlock(HUNIT hUnit)
{
	if (hUnit->ptPath == NULL)
		return;
#line 4810
	D2FREEPOOL((void *)hUnit->dwMemPool, (void *)hUnit->ptPath);
}

BOOL __stdcall UnitIsBarbarian(HUNIT hUnit)
{
	if (hUnit->eType != UNIT_PLAYER)
		return FALSE;
	return hUnit->dwClassId == 4;
}

HUNIT __stdcall UnitGetMonsterAttackingWeapon(HUNIT hUnit)
{
	return NULL;
}
