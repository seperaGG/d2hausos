#ifndef MATCH_D2COMMON_IMPORTS_WRAPPERS_H
#define MATCH_D2COMMON_IMPORTS_WRAPPERS_H

#include "D2Common.imports.h"

#define DrlgGetLevelType(nLevelId) \
	D2CommonOrdinal10000((DWORD)(nLevelId))

#define DrlgGetActNum(dwUnused, nLevelId) \
	((BYTE)D2CommonOrdinal10001((DWORD)(nLevelId)))

#define DrlgGetLevelLOSDraw(nLevelId) \
	D2CommonOrdinal10002((DWORD)(nLevelId))

#define DrlgActUpdateRooms(ptAct) \
	D2CommonOrdinal10003((DWORD)(ptAct))

#define DrlgGetLevelSaveMonsters(nLevelId) \
	D2CommonOrdinal10004((DWORD)(nLevelId))

#define DrlgGetLevel(pDrlgAct, nLevelId) \
	D2CommonOrdinal10005((DWORD)(pDrlgAct), (DWORD)(nLevelId))

#define DrlgGenerateLevel(ptLevel) \
	D2CommonOrdinal10006((DWORD)(ptLevel))

#define DungeonRoomGetDrlgRoom(ptRoom) \
	((void *)D2CommonOrdinal10007((DWORD)(ptRoom)))

#define PresetRoomGetInfoFirstDword(pRoom) \
	D2CommonOrdinal10008((DWORD)(pRoom))

#define PresetRoomGetFile(pRoom) \
	((BYTE *)D2CommonOrdinal10009((DWORD)(pRoom)))

#define LvlTblsGetLevelDef(eLevelID) \
	D2CommonOrdinal10010((DWORD)(eLevelID))

#define LvlTblsGetAutomapCel(eLevelType, nTile, nStyle, nSequence) \
	((int)D2CommonOrdinal10011((DWORD)(eLevelType), (DWORD)(nTile), (DWORD)(nStyle), (DWORD)(nSequence)))

#define DrlgFreeAct(ptAct) \
	D2CommonOrdinal10012((DWORD)(ptAct))

#define DrlgNewLevel(ptAct, nLevelId) \
	((void *)D2CommonOrdinal10013((DWORD)(ptAct), (DWORD)(nLevelId)))

#define DrlgNewAct(ptOwner, bAct, hArchive, dwMapSeed, nInitLevel, dwFlags, dwGame, pfnRoomBuilt, \
	pfnTownPlaced)                                                                                        \
	((void *)D2CommonOrdinal10014((DWORD)(ptOwner), (DWORD)(bAct), (DWORD)(hArchive), (DWORD)(dwMapSeed), \
		(DWORD)(nInitLevel), (DWORD)(dwFlags), (DWORD)(dwGame), (DWORD)(pfnRoomBuilt),                    \
		(DWORD)(pfnTownPlaced)))

#define DrlgGetBuiltCounts(pdwClientBuilt, pdwClientCount, pdwServerBuilt, pdwServerCount)  \
	D2CommonOrdinal10015((DWORD)(pdwClientBuilt), (DWORD)(pdwClientCount), (DWORD)(pdwServerBuilt), \
		(DWORD)(pdwServerCount))

#define D2CommonCollisnGetZero() \
	D2CommonOrdinal10016Old106()

#define RoomTileGetThirdArrayCount(ptRoom) \
	D2CommonOrdinal10017((DWORD)(ptRoom))

#define RandomNothingZero() \
	D2CommonOrdinal10016()

#define D2CommonSkillsNothing(dwUnused1) \
	D2CommonOrdinal10019Old106((DWORD)(dwUnused1))

#define PresetFileListClone(pPool, pSource) \
	D2CommonOrdinal10020((DWORD)(pPool), (DWORD)(pSource))

#define PresetInfoDetachFirstDword(pInfo, pdwOut) \
	D2CommonOrdinal10021((DWORD)(pInfo), (DWORD)(pdwOut))

#define PresetFileListFree(pPool, pList) \
	D2CommonOrdinal10022((DWORD)(pPool), (DWORD)(pList))

#define LvlTblsGetLevelTypeDef(nType) \
	D2CommonOrdinal10023((DWORD)(nType))

#define LvlTblsGetPrest(nIndex) \
	D2CommonOrdinal10024((DWORD)(nIndex))

#define DungeonRoomGetLevelWarpX(ptRoom) \
	((int *)D2CommonOrdinal10025((DWORD)(ptRoom)))

#define DungeonRoomSetWarpsDefAllowed(ptRoom, nValue) \
	D2CommonOrdinal10026((DWORD)(ptRoom), (DWORD)(nValue))

#define DungeonRoomGetWarpUnit(ptRoom, bExit, pptWarpDef) \
	((void *)D2CommonOrdinal10027((DWORD)(ptRoom), (DWORD)(bExit), (DWORD)(pptWarpDef)))

#define DungeonRoomGetUnitWarpDef(ptRoom, ptUnit) \
	D2CommonOrdinal10028((DWORD)(ptRoom), (DWORD)(ptUnit))

#define DungeonRoomGetUnitList(ptRoom) \
	D2CommonOrdinal10029((DWORD)(ptRoom))

#define D2CommonDungeonRoomGetSecondTileArray(ptRoom, pdwOut) \
	D2CommonOrdinal10030((DWORD)(ptRoom), (DWORD)(pdwOut))

#define D2CommonDungeonRoomGetFirstTileArray(ptRoom, pdwOut) \
	D2CommonOrdinal10031((DWORD)(ptRoom), (DWORD)(pdwOut))

#define D2CommonDungeonRoomGetThirdTileArray(ptRoom, pdwOut) \
	D2CommonOrdinal10032((DWORD)(ptRoom), (DWORD)(pdwOut))

#define D2CommonDungeonRoomCopyRects(ptRoom, ptCoords) \
	D2CommonOrdinal10034((DWORD)(ptRoom), (DWORD)(ptCoords))

#define D2CommonDungeonRoomGetNear(ptRoom, pppNear, pdwNumNear) \
	D2CommonOrdinal10035((DWORD)(ptRoom), (DWORD)(pppNear), (DWORD)(pdwNumNear))

#define DungeonRoomGetPlayerUnits(ptRoom) \
	D2CommonOrdinal10036((DWORD)(ptRoom))

#define DungeonActGetInitialLevelId(ptAct) \
	D2CommonOrdinal10037((DWORD)(ptAct))

#define DungeonNewAct(bAct, dwMapSeed, dwClient, dwGame, pPool, nInitLevel, pfnRoomBuilt, \
	pfnTownPlaced)                                                                                \
	D2CommonOrdinal10038((DWORD)(bAct), (DWORD)(dwMapSeed), (DWORD)(dwClient), (DWORD)(dwGame),   \
		(DWORD)(pPool), (DWORD)(nInitLevel), (DWORD)(pfnRoomBuilt), (DWORD)(pfnTownPlaced))

#define DungeonFreeAct(ptAct) \
	D2CommonOrdinal10039((DWORD)(ptAct))

#define DungeonRoomsOverlap(ptFirst, ptSecond) \
	D2CommonOrdinal10040((DWORD)(ptFirst), (DWORD)(ptSecond))

#define DungeonActFindRoomByPoint(hAct, nX, nY) \
	((void *)D2CommonOrdinal10041((DWORD)(hAct), (DWORD)(nX), (DWORD)(nY)))

#define D2CommonDungeonFindRoomGame(hRoomDest, nX, nY) \
	((void *)D2CommonOrdinal10042((DWORD)(hRoomDest), (DWORD)(nX), (DWORD)(nY)))

#define DungeonRoomTestPointInSecondRect(hRoom, nX, nY) \
	D2CommonOrdinal10043((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY))

#define DungeonRoomGetKindFlag(ptRoom) \
	D2CommonOrdinal10044((DWORD)(ptRoom))

#define DungeonGetActStartRoom(ptAct, nLevelId, dwArg, pnX, pnY, dwArg6)                   \
	((void *)D2CommonOrdinal10045((DWORD)(ptAct), (DWORD)(nLevelId), (DWORD)(dwArg), (DWORD)(pnX), \
		(DWORD)(pnY), (DWORD)(dwArg6)))

#define DungeonGetWarpRoom(ptAct, nLevelId, dwArg, pnX, pnY)                               \
	((void *)D2CommonOrdinal10046((DWORD)(ptAct), (DWORD)(nLevelId), (DWORD)(dwArg), (DWORD)(pnX), \
		(DWORD)(pnY)))

#define DungeonActGetDrawnLevel(ptAct) \
	((int)D2CommonOrdinal10047((DWORD)(ptAct)))

#define DungeonRoomGetSecondRectShape(pPrimary, dwUnused) \
	D2CommonOrdinal10048((DWORD)(pPrimary), (DWORD)(dwUnused))

#define DungeonRoomForEachNear(ptRoom, pfnRoomCallback, pContext) \
	D2CommonOrdinal10049((DWORD)(ptRoom), (DWORD)(pfnRoomCallback), (DWORD)(pContext))

#define DungeonRoomFindNearByPoint(ptRoom, nX, nY) \
	((void *)D2CommonOrdinal10050((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY)))

#define DungeonTestRoomGame(hRoom, nX, nY) \
	((void *)D2CommonOrdinal10051((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY)))

#define DungeonRoomGetScaledBounds(pRoom, prc) \
	D2CommonOrdinal10052((DWORD)(pRoom), (DWORD)(prc))

#define DungeonRoomGetRectLTRB(pRoom, prc) \
	D2CommonOrdinal10053((DWORD)(pRoom), (DWORD)(prc))

#define DungeonRoomGetLight(ptRoom, pbIntensity, pbRed, pbGreen, pbBlue)                  \
	D2CommonOrdinal10054((DWORD)(ptRoom), (DWORD)(pbIntensity), (DWORD)(pbRed), (DWORD)(pbGreen), \
		(DWORD)(pbBlue))

#define DungeonRoomGetPresetUnits(ptRoom) \
	D2CommonOrdinal10055((DWORD)(ptRoom))

#define DungeonActGetFirstRoom(ptAct) \
	((void *)D2CommonOrdinal10056((DWORD)(ptAct)))

#define D2CommonDungeonRoomGetLevelId(ptRoom) \
	D2CommonOrdinal10057((DWORD)(ptRoom))

#define DungeonRoomGetVisLevel(ptRoom, nIndex) \
	((int)D2CommonOrdinal10058((DWORD)(ptRoom), (DWORD)(nIndex)))

#define DungeonRoomGetLevelIdChecked(ptRoom) \
	D2CommonOrdinal10059((DWORD)(ptRoom))

#define DungeonRoomHasExitFlags(ptRoom) \
	((BOOL)D2CommonOrdinal10060((DWORD)(ptRoom)))

#define DungeonRoomGetFileName(ptRoom) \
	((const char *)D2CommonOrdinal10061((DWORD)(ptRoom)))

#define DungeonRoomSwitch(ptFrom, ptTo) \
	D2CommonOrdinal10062(0, 0, (DWORD)(ptFrom), (DWORD)(ptTo))

#define DungeonActFindRoomA(ptAct, dwLevelId, dwX, dwY, ptRoom) \
	D2CommonOrdinal10063((DWORD)(ptAct), (DWORD)(dwLevelId), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(ptRoom))

#define DungeonActFindRoomB(ptAct, dwLevelId, dwX, dwY, ptRoom) \
	D2CommonOrdinal10064((DWORD)(ptAct), (DWORD)(dwLevelId), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(ptRoom))

#define DungeonActGetLevelRoom(ptAct, dwX, dwY) \
	D2CommonOrdinal10065((DWORD)(ptAct), (DWORD)(dwX), (DWORD)(dwY))

#define DungeonRoomAddNode(ptRoom, dwType, dwUnitId) \
	D2CommonOrdinal10066((DWORD)(ptRoom), (DWORD)(dwType), (DWORD)(dwUnitId))

#define DungeonRoomFreeNodes(ptRoom) \
	D2CommonOrdinal10067((DWORD)(ptRoom))

#define DungeonRoomGetNodes(ptRoom) \
	D2CommonOrdinal10068((DWORD)(ptRoom))

#define DungeonActGetFirstActiveRoom(ptAct) \
	((void *)D2CommonOrdinal10069((DWORD)(ptAct)))

#define DungeonActGetNextActiveRoom(ptAct, ptRoom) \
	((void *)D2CommonOrdinal10070((DWORD)(ptAct), (DWORD)(ptRoom)))

#define DungeonRoomCanRelease(ptAct, ptRoom) \
	((BOOL)D2CommonOrdinal10071((DWORD)(ptAct), (DWORD)(ptRoom)))

#define DungeonRoomIsIdle(ptRoom) \
	((BOOL)D2CommonOrdinal10072((DWORD)(ptRoom)))

#define DungeonRoomNearAllFlagged(ptRoom) \
	((BOOL)D2CommonOrdinal10073((DWORD)(ptRoom)))

#define DungeonRoomTestPopulated(ptRoom) \
	D2CommonOrdinal10074((DWORD)(ptRoom))

#define DungeonRoomSetPopulated(ptRoom, fSet) \
	D2CommonOrdinal10075((DWORD)(ptRoom), (DWORD)(fSet))

#define DungeonActRemoveRoom(ptAct, ptRoom) \
	D2CommonOrdinal10076((DWORD)(ptAct), (DWORD)(ptRoom))

#define DungeonRoomChangeLevel(ptFrom, ptTo) \
	D2CommonOrdinal10077((DWORD)(ptFrom), (DWORD)(ptTo))

#define DungeonActFreeIdleLevels(ptAct) \
	D2CommonOrdinal10078((DWORD)(ptAct))

#define DungeonRoomAddClient(ptRoom, hClient) \
	D2CommonOrdinal10079((DWORD)(ptRoom), (DWORD)(hClient))

#define DungeonRoomRemoveClient(ptRoom, hClient) \
	D2CommonOrdinal10080((DWORD)(ptRoom), (DWORD)(hClient))

#define DungeonRoomTickEmptyCounter(ptRoom) \
	D2CommonOrdinal10081((DWORD)(ptRoom))

#define DungeonRoomIsTown(ptRoom) \
	((BOOL)D2CommonOrdinal10082((DWORD)(ptRoom)))

#define DungeonRoomIsNone(ptRoom) \
	((BOOL)D2CommonOrdinal10083((DWORD)(ptRoom)))

#define DungeonRoomTestSkipsChangedList(ptRoom) \
	D2CommonOrdinal10084((DWORD)(ptRoom))

#define DungeonActGetTownLevelId(bAct) \
	D2CommonOrdinal10085((DWORD)(bAct))

#define DungeonLevelIsTown(nLevelId) \
	((BOOL)D2CommonOrdinal10086((DWORD)(nLevelId)))

#define DungeonRoomGetOutdoorFlag(ptRoom) \
	D2CommonOrdinal10087((DWORD)(ptRoom))

#define DungeonActGetDrlgAct(ptAct) \
	D2CommonOrdinal10088((DWORD)(ptAct))

#define DungeonActGetMapSeed(ptAct) \
	D2CommonOrdinal10089((DWORD)(ptAct))

#define DungeonActCountLevelRooms(ptAct, nLevelId) \
	((int)D2CommonOrdinal10090((DWORD)(ptAct), (DWORD)(nLevelId)))

#define DungeonRoomShowWarpTiles(ptRoom, nExit) \
	D2CommonOrdinal10091((DWORD)(ptRoom), (DWORD)(nExit))

#define DungeonRoomHideWarpTiles(ptRoom, nExit) \
	D2CommonOrdinal10092((DWORD)(ptRoom), (DWORD)(nExit))

#define DungeonRoomUpdateDoors(ptRoom, nX, nY, fReopen) \
	D2CommonOrdinal10093((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(fReopen))

#define DungeonRoomGetPoints(ptRoom, pptPoints, pnCount) \
	D2CommonOrdinal10094((DWORD)(ptRoom), (DWORD)(pptPoints), (DWORD)(pnCount))

#define DungeonGetLogicValue(ptRoom, nX, nY) \
	((int)D2CommonOrdinal10095((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY)))

#define DungeonRoomGetLogicNode(ptRoom, nX, nY) \
	D2CommonOrdinal10096((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY))

#define DungeonRoomGetLogicList(ptRoom) \
	D2CommonOrdinal10097((DWORD)(ptRoom))

#define DungeonGetPortalLevels(pPool, dwMask, ppnLevels, pnCount) \
	D2CommonOrdinal10098((DWORD)(pPool), (DWORD)(dwMask), (DWORD)(ppnLevels), (DWORD)(pnCount))

#define DungeonGetPortalLevelBit(nLevelId) \
	D2CommonOrdinal10099((DWORD)(nLevelId))

#define DungeonRoomIncPlayerUnits(ptRoom) \
	D2CommonOrdinal10100((DWORD)(ptRoom))

#define DungeonRoomDecPlayerUnits(ptRoom) \
	D2CommonOrdinal10101((DWORD)(ptRoom))

#define DungeonRoomSetHold(ptRoom, fClear) \
	D2CommonOrdinal10102((DWORD)(ptRoom), (DWORD)(fClear))

#define DungeonActSetRoomMadeCallback(ptAct, dwValue) \
	D2CommonOrdinal10103((DWORD)(ptAct), (DWORD)(dwValue))

#define DungeonRoomAnimateNear(ptRoom) \
	D2CommonOrdinal10104((DWORD)(ptRoom))

#define DungeonActSyncAnimFrames(ptAct, ptFrom, ptTo) \
	D2CommonOrdinal10105((DWORD)(ptAct), (DWORD)(ptFrom), (DWORD)(ptTo))

#define DungeonRoomRingBufferPush(hRoom, dwValue) \
	D2CommonOrdinal10106((DWORD)(hRoom), (DWORD)(dwValue))

#define DungeonCalcScreenToTile(pnA, pnB) \
	D2CommonOrdinal10107((DWORD)(pnA), (DWORD)(pnB))

#define EnvScreenToTilePair(pnA, pnB) \
	D2CommonOrdinal10108((DWORD)(pnA), (DWORD)(pnB))

#define D2CommonEnvScreenToTilePairRaw(pnA, pnB) \
	D2CommonOrdinal10109((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcTileToScreen(pnA, pnB) \
	D2CommonOrdinal10110((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcSubtileToScreen(pnA, pnB) \
	D2CommonOrdinal10111((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcScaledSubtileToScreen(pnA, pnB) \
	D2CommonOrdinal10112((DWORD)(pnA), (DWORD)(pnB))

#define EnvTileToSubtile(pnA, pnB) \
	D2CommonOrdinal10113((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcScreenToTileFloor(nA, nB, pnOut1, pnOut2) \
	D2CommonOrdinal10114((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOut1), (DWORD)(pnOut2))

#define DungeonCalcTileToScreenOffset(nA, nB, pnOut1, pnOut2) \
	D2CommonOrdinal10115((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOut1), (DWORD)(pnOut2))

#define EnvComputeTileBoundsPair(nA, nB, pnOutC, pnOutD) \
	D2CommonOrdinal10116((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOutC), (DWORD)(pnOutD))

#define EnvComputeScreenOriginPair(nA, nB, pnOutC, pnOutD) \
	D2CommonOrdinal10117((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOutC), (DWORD)(pnOutD))

#define CollisnTestPoint(hRoom, nX, nY, dwPattern) \
	((WORD)D2CommonOrdinal10118((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern)))

#define CollisnTestSize(hRoom, nX, nY, nSize, dwPattern)                          \
	((WORD)D2CommonOrdinal10119((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nSize), \
		(DWORD)(dwPattern)))

#define CollisnTestArea(hRoom, nX, nY, nWidth, nHeight, dwPattern)                                   \
	((WORD)D2CommonOrdinal10120((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwPattern)))

#define CollisnTestPattern(hRoom, nX, nY, ePattern, dwPattern)                       \
	((WORD)D2CommonOrdinal10121((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), \
		(DWORD)(dwPattern)))

#define CollisnTestPatternAny(hRoom, nX, nY, ePattern, dwPattern)                    \
	((WORD)D2CommonOrdinal10122((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), \
		(DWORD)(dwPattern)))

#define CollisnClearPoint(hRoom, nX, nY, dwPattern) \
	D2CommonOrdinal10123((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern))

#define CollisnClearSize(hRoom, nX, nY, nSize, dwPattern) \
	D2CommonOrdinal10124((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nSize), (DWORD)(dwPattern))

#define CollisnClearArea(hRoom, nX, nY, nWidth, nHeight, dwPattern)                           \
	D2CommonOrdinal10125((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwPattern))

#define CollisnClearPattern(hRoom, nX, nY, ePattern, dwPattern) \
	D2CommonOrdinal10126((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), (DWORD)(dwPattern))

#define CollisnSetPoint(hRoom, nX, nY, dwPattern) \
	D2CommonOrdinal10127((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern))

#define CollisnSetSize(hRoom, nX, nY, nSize, dwPattern) \
	D2CommonOrdinal10128((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nSize), (DWORD)(dwPattern))

#define CollisnSetArea(hRoom, nX, nY, nWidth, nHeight, dwPattern)                             \
	D2CommonOrdinal10129((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwPattern))

#define CollisnSetPattern(hRoom, nX, nY, ePattern, dwPattern) \
	D2CommonOrdinal10130((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), (DWORD)(dwPattern))

#define CollisnMoveSize(hRoom, nX, nY, nNewX, nNewY, nSize, dwPattern, dwTestPattern)             \
	((WORD)D2CommonOrdinal10131((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nNewX), (DWORD)(nNewY), \
		(DWORD)(nSize), (DWORD)(dwPattern), (DWORD)(dwTestPattern)))

#define CollisnMovePattern(hRoom, nX, nY, nNewX, nNewY, ePattern, dwPattern, dwTestPattern)       \
	((WORD)D2CommonOrdinal10132((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nNewX), (DWORD)(nNewY), \
		(DWORD)(ePattern), (DWORD)(dwPattern), (DWORD)(dwTestPattern)))

#define CollisnDualUpdate(dwFromRoom, dwFromX, dwFromY, dwToRoom, dwToX, dwToY, dwCollisionPattern, \
	dwCollisionMask)                                                                                        \
	D2CommonOrdinal10133((DWORD)(dwFromRoom), (DWORD)(dwFromX), (DWORD)(dwFromY), (DWORD)(dwToRoom),        \
		(DWORD)(dwToX), (DWORD)(dwToY), (DWORD)(dwCollisionPattern), (DWORD)(dwCollisionMask))

#define CollisnFindSpawnPointNear(hRoom, ptSpawnPoint, nSize, dwPattern, fFallback)                  \
	((void *)D2CommonOrdinal10134((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(fFallback)))

#define CollisnFindSpawnPointRadius(hRoom, ptSpawnPoint, nSize, dwPattern, fFallback, nMaxRadius)    \
	((void *)D2CommonOrdinal10135((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(fFallback), (DWORD)(nMaxRadius)))

#define CollisnFindFreeArea(hRoom, ptCoord, nSize, dwPattern, pptRoom)                 \
	D2CommonOrdinal10136((DWORD)(hRoom), (DWORD)(ptCoord), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(pptRoom))

#define CollisnFindSpawnPointStep(hRoom, ptSpawnPoint, nSize, dwPattern, nStep)                      \
	((void *)D2CommonOrdinal10137((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(nStep)))

#define CollisnFindSpawnPointField(hRoom, ptSpawnPoint, ptField, nSize, dwPattern, dwFieldPattern, \
	fFallback)                                                                                             \
	((void *)D2CommonOrdinal10138((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(ptField), (DWORD)(nSize), \
		(DWORD)(dwPattern), (DWORD)(dwFieldPattern), (DWORD)(fFallback)))

#define D2CommonPathNothingThird() \
	D2CommonOrdinal10138Old106()

#define D2CommonPathNothingFourth() \
	D2CommonOrdinal10139Old106()

#define PathGetWaypointSquare(hUnit, pnX, pnY) \
	D2CommonOrdinal10141((DWORD)(hUnit), (DWORD)(pnX), (DWORD)(pnY))

#define PathCompute(ptPath, hUnit) \
	D2CommonOrdinal10142((DWORD)(ptPath), (DWORD)(hUnit), (DWORD)(0))

#define PathReplaceCollisionMask(hUnit, fForce) \
	D2CommonOrdinal10143((DWORD)(hUnit), (DWORD)(fForce))

#define PathSetCollisionTracking(ptPath, fSet) \
	D2CommonOrdinal10145((DWORD)(ptPath), (DWORD)(fSet))

#define PathSetVelocity(ptPath, dwValue) \
	D2CommonOrdinal10146((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetVelocity(ptPath) \
	D2CommonOrdinal10147((DWORD)(ptPath))

#define PathSetMaxVelocity(ptPath, dwValue) \
	D2CommonOrdinal10148((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetMaxVelocity(ptPath) \
	D2CommonOrdinal10149((DWORD)(ptPath))

#define PathSetAccel(ptPath, dwValue) \
	D2CommonOrdinal10150((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetAccel(ptPath) \
	D2CommonOrdinal10151((DWORD)(ptPath))

#define PathCreate(pPool, dwRoom, dwX, dwY, hUnit, fFlag)                                     \
	D2CommonOrdinal10152((DWORD)(pPool), (DWORD)(dwRoom), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(hUnit), \
		(DWORD)(fFlag))

#define PathClearSteps(ptPath) \
	D2CommonOrdinal10153((DWORD)(ptPath))

#define PathGetStepCount(ptPath) \
	D2CommonOrdinal10154((DWORD)(ptPath))

#define PathGetStepIndex(ptPath) \
	D2CommonOrdinal10155((DWORD)(ptPath))

#define PathFreePool(pPool, p) \
	D2CommonOrdinal10156((DWORD)(pPool), (DWORD)(p))

#define PathGetSteps(ptPath, ppSteps) \
	D2CommonOrdinal10157((DWORD)(ptPath), (DWORD)(ppSteps))

#define PathGetFacing(ptPath) \
	((BYTE)D2CommonOrdinal10158((DWORD)(ptPath)))

#define PathGetTargetFacing(ptPath) \
	((BYTE)D2CommonOrdinal10159((DWORD)(ptPath)))

#define PathSetFacingSmoothed(ptPath, bDir) \
	D2CommonOrdinal10160((DWORD)(ptPath), (DWORD)(bDir))

#define PathSetFacingImmediate(ptPath, bDir) \
	D2CommonOrdinal10161((DWORD)(ptPath), (DWORD)(bDir))

#define PathGetGameX(ptPath) \
	D2CommonOrdinal10162((DWORD)(ptPath))

#define PathGetGameY(ptPath) \
	D2CommonOrdinal10163((DWORD)(ptPath))

#define PathGetScreenX(ptPath) \
	D2CommonOrdinal10164((DWORD)(ptPath))

#define D2CommonPathGetScreenY(ptPath) \
	D2CommonOrdinal10163Old106((DWORD)(ptPath))

#define PathGetRoom(ptPath) \
	D2CommonOrdinal10166((DWORD)(ptPath))

#define PathSetRoom(ptPath, hRoom) \
	D2CommonOrdinal10167((DWORD)(ptPath), (DWORD)(hRoom))

#define PathGetPrevRoom(ptPath) \
	D2CommonOrdinal10168((DWORD)(ptPath))

#define PathClearPrevRoom(ptPath) \
	D2CommonOrdinal10169((DWORD)(ptPath))

#define PathSetTargetCoord(ptPath, wX, wY) \
	D2CommonOrdinal10170((DWORD)(ptPath), (DWORD)(wX), (DWORD)(wY))

#define PathGetTargetSnapshot(ptPath, pdwTargetType, pdwTargetId) \
	D2CommonOrdinal10171((DWORD)(ptPath), (DWORD)(pdwTargetType), (DWORD)(pdwTargetId))

#define PathTestLeftRoom(ptPath) \
	D2CommonOrdinal10172((DWORD)(ptPath))

#define PathSetLeftRoom(ptPath, fSet) \
	D2CommonOrdinal10173((DWORD)(ptPath), (DWORD)(fSet))

#define PathTestCollisionTracking(ptPath) \
	D2CommonOrdinal10174((DWORD)(ptPath))

#define PathGetTargetX(ptPath) \
	((WORD)D2CommonOrdinal10175((DWORD)(ptPath)))

#define PathGetTargetY(ptPath) \
	((WORD)D2CommonOrdinal10176((DWORD)(ptPath)))

#define PathGetStepX(ptPath) \
	((WORD)D2CommonOrdinal10177((DWORD)(ptPath)))

#define PathGetStepY(ptPath) \
	((WORD)D2CommonOrdinal10178((DWORD)(ptPath)))

#define PathSetTarget(ptPath, hTarget) \
	D2CommonOrdinal10179((DWORD)(ptPath), (DWORD)(hTarget))

#define PathGetTarget(ptPath) \
	D2CommonOrdinal10180((DWORD)(ptPath))

#define PathGetCollisionMask(ptPath) \
	D2CommonOrdinal10181((DWORD)(ptPath))

#define PathSetCollisionMask(ptPath, dwValue) \
	D2CommonOrdinal10182((DWORD)(ptPath), (DWORD)(dwValue))

#define PathSetCollisionTestMask(ptPath, dwValue) \
	D2CommonOrdinal10184((DWORD)(ptPath), (DWORD)(dwValue))

#define PathSetType(ptPath, eType) \
	D2CommonOrdinal10185((DWORD)(ptPath), (DWORD)(eType))

#define PathRestoreType(ptPath) \
	D2CommonOrdinal10186((DWORD)(ptPath))

#define PathGetType(ptPath) \
	D2CommonOrdinal10187((DWORD)(ptPath))

#define PathSetDistMax(ptPath, bDist) \
	D2CommonOrdinal10188((DWORD)(ptPath), (DWORD)(bDist))

#define PathGetDistMax(ptPath) \
	((BYTE)D2CommonOrdinal10189((DWORD)(ptPath)))

#define PathSetSquareCountdown(ptPath, bValue) \
	D2CommonOrdinal10190((DWORD)(ptPath), (DWORD)(bValue))

#define PathGetSquareCountdown(ptPath) \
	((BYTE)D2CommonOrdinal10191((DWORD)(ptPath)))

#define PathSetSearchReach(ptPath, bValue) \
	D2CommonOrdinal10192((DWORD)(ptPath), (DWORD)(bValue))

#define PathStepFacing(ptPath) \
	D2CommonOrdinal10193((DWORD)(ptPath))

#define D2CommonPathGetRawX(ptPath) \
	D2CommonOrdinal10191Old106((DWORD)(ptPath))

#define D2CommonPathGetRawY(ptPath) \
	D2CommonOrdinal10192Old106((DWORD)(ptPath))

#define PathSetRawX(ptPath, dwValue) \
	D2CommonOrdinal10196((DWORD)(ptPath), (DWORD)(dwValue))

#define PathSetRawY(ptPath, dwValue) \
	D2CommonOrdinal10197((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetSavedSteps(ptPath, ppSteps2) \
	D2CommonOrdinal10198((DWORD)(ptPath), (DWORD)(ppSteps2))

#define PathGetSavedStepX(ptPath) \
	((WORD)D2CommonOrdinal10199((DWORD)(ptPath)))

#define PathGetSavedStepY(ptPath) \
	((WORD)D2CommonOrdinal10200((DWORD)(ptPath)))

#define PathGetLineOfSight(ptPath) \
	((WORD)D2CommonOrdinal10201((DWORD)(ptPath)))

#define PathGetCachedCollision(ptPath) \
	((WORD)D2CommonOrdinal10202((DWORD)(ptPath)))

#define PathSetFacingFree(ptPath, fFree) \
	D2CommonOrdinal10203((DWORD)(ptPath), (DWORD)(fFree))

#define PathClearKeptTarget(ptPath) \
	D2CommonOrdinal10204((DWORD)(ptPath))

#define PathSetStopDistance(ptPath, bValue) \
	D2CommonOrdinal10205((DWORD)(ptPath), (DWORD)(bValue))

#define PathGetStopDistance(ptPath) \
	((BYTE)D2CommonOrdinal10206((DWORD)(ptPath)))

#define PathSetTargetOffset(ptPath, bValue67, bValue68) \
	D2CommonOrdinal10207((DWORD)(ptPath), (DWORD)(bValue67), (DWORD)(bValue68))

#define PathSetMoving(ptPath, fSet) \
	D2CommonOrdinal10208((DWORD)(ptPath), (DWORD)(fSet))

#define PathTestMoving(ptPath) \
	D2CommonOrdinal10209((DWORD)(ptPath))

#define PathGetCollisionPatternByUnit(hUnit) \
	D2CommonOrdinal10210((DWORD)(hUnit))

#define PathSetCollisionPatternByUnit(hUnit, dwValue) \
	D2CommonOrdinal10211((DWORD)(hUnit), (DWORD)(dwValue))

#define PathUnitSetPeriodicRecalc(hUnit, fSet) \
	D2CommonOrdinal10212((DWORD)(hUnit), (DWORD)(fSet))

#define PathUnitPeriodicRecalc(hUnit) \
	D2CommonOrdinal10213((DWORD)(hUnit))

#define PathResetCollisionPattern(hUnit) \
	D2CommonOrdinal10214((DWORD)(hUnit))

#define StepGetSquareDirection(nX1, nY1, nX2, nY2) \
	((int)D2CommonOrdinal10215((DWORD)(nX1), (DWORD)(nY1), (DWORD)(nX2), (DWORD)(nY2)))

#define PathTurnToSquare(ptPath, nX, nY, fImmediate) \
	D2CommonOrdinal10216((DWORD)(ptPath), (DWORD)(nX), (DWORD)(nY), (DWORD)(fImmediate))

#define PathSetRecalcBudget(ptPath, nDist) \
	D2CommonOrdinal10217((DWORD)(ptPath), (DWORD)(nDist))

#define PathGetRecalcBudget(ptPath) \
	((BYTE)D2CommonOrdinal10218((DWORD)(ptPath)))

#define PathAddRecalcBudget(ptPath, nDelta) \
	D2CommonOrdinal10219((DWORD)(ptPath), (DWORD)(nDelta))

#define PathDistanceSquared(nX1, nY1, nX2, nY2) \
	((int)D2CommonOrdinal10220((DWORD)(nX1), (DWORD)(nY1), (DWORD)(nX2), (DWORD)(nY2)))

#define PathFreeIfSet(hUnit) \
	D2CommonOrdinal10221((DWORD)(hUnit))

#define PathSetCollisionByType(hUnit) \
	D2CommonOrdinal10222((DWORD)(hUnit))

#define PathClearCollisionByType(hUnit, fFlag) \
	((BOOL)D2CommonOrdinal10223((DWORD)(hUnit), (DWORD)(fFlag)))

#define PathGetEndX(ptPath) \
	((WORD)D2CommonOrdinal10224((DWORD)(ptPath)))

#define PathGetEndY(ptPath) \
	((WORD)D2CommonOrdinal10225((DWORD)(ptPath)))

#define StepUnitWalk(hUnit, nSpeed) \
	((BOOL)D2CommonOrdinal10226((DWORD)(hUnit), (DWORD)(nSpeed)))

#define StepUnitTestAtTarget(ptUnit) \
	((BOOL)D2CommonOrdinal10227((DWORD)(ptUnit)))

#define PathClearIfExists(hUnit) \
	D2CommonOrdinal10228((DWORD)(hUnit))

#define StepTeleportUnit(ptPath, dwUnused, hRoomDest, nX, nY)                                \
	((BOOL)D2CommonOrdinal10229((DWORD)(ptPath), (DWORD)(dwUnused), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepTeleportUnitForceRecalc(ptPath, dwUnused, hRoomDest, nX, nY)                     \
	((BOOL)D2CommonOrdinal10230((DWORD)(ptPath), (DWORD)(dwUnused), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepPlaceUnit(ptPath, dwUnused, hRoomDest, nX, nY)                                   \
	((BOOL)D2CommonOrdinal10231((DWORD)(ptPath), (DWORD)(dwUnused), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepMoveUnit(ptPath, hUnit, hRoomDest, nX, nY)                                    \
	((BOOL)D2CommonOrdinal10232((DWORD)(ptPath), (DWORD)(hUnit), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepSnapToSquare(ptPath) \
	D2CommonOrdinal10233((DWORD)(ptPath))

#define StepTestSquareCrossed(ptPath) \
	D2CommonOrdinal10234((DWORD)(ptPath))

#define StepRideHorse(hRiderUnit, hHorseUnit) \
	((void(__stdcall *)(void *, void *))D2CommonOrdinal10235)((void *)(hRiderUnit), (void *)(hHorseUnit))

#define StepUnitRecalcPath(ptUnit, dwHasTarget) \
	D2CommonOrdinal10236((DWORD)(ptUnit), (DWORD)(dwHasTarget))

#define PathTestHasMoreSteps(hUnit) \
	((BOOL)D2CommonOrdinal10237((DWORD)(hUnit)))

#define D2CommonPathNothingFirst() \
	D2CommonOrdinal10235Old106()

#define PathNothingZero(dwUnused1, dwUnused2) \
	D2CommonOrdinal10239((DWORD)(dwUnused1), (DWORD)(dwUnused2))

#define INVENTORYCreate(pPool, dwUnitId, dwUnitType, dwClassId, dwSkipLocInfo)               \
	D2CommonOrdinal10240((DWORD)(pPool), (DWORD)(dwUnitId), (DWORD)(dwUnitType), (DWORD)(dwClassId), \
		(DWORD)(dwSkipLocInfo))

#define INVENTORYDestroy(ptInventory) \
	D2CommonOrdinal10241((DWORD)(ptInventory))

#define INVENTORYAddItem(ptInventory, hItem, dwCategory) \
	((BOOL)D2CommonOrdinal10242((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(dwCategory)))

#define INVENTORYRemoveItem(ptInventory, hItemKey) \
	D2CommonOrdinal10243((DWORD)(ptInventory), (DWORD)(hItemKey))

#define INVENTORYTestHasItem(ptInventory, hItemKey) \
	((BOOL)D2CommonOrdinal10244((DWORD)(ptInventory), (DWORD)(hItemKey)))

#define INVENTORYFindFreeSpace(ptInventory, hItem, nRecord, pnX, pnY, bPage)                  \
	((BOOL)D2CommonOrdinal10245((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nRecord), (DWORD)(pnX), \
		(DWORD)(pnY), (DWORD)(bPage)))

#define INVENTORYPlaceItem(ptInventory, hItem, nRecord, dwClient, bPage)                           \
	((BOOL)D2CommonOrdinal10246((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nRecord), (DWORD)(dwClient), \
		(DWORD)(bPage)))

#define INVENTORYTestPlaceAt(ptInventory, hItem, nX, nY, nRecord, phItemFound, pnCount, bPage) \
	((BOOL)D2CommonOrdinal10247((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nX), (DWORD)(nY),        \
		(DWORD)(nRecord), (DWORD)(phItemFound), (DWORD)(pnCount), (DWORD)(bPage)))

#define INVENTORYTestSwapAt(ptInventory, hItem, nX, nY, nRecord, phItemFound, bPage, fCheck) \
	((BOOL)D2CommonOrdinal10248((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nX), (DWORD)(nY), (DWORD)(nRecord), (DWORD)(phItemFound), (BYTE)(bPage), (DWORD)(fCheck)))

#define INVENTORYPlaceItemAt(ptInventory, hItem, nX, nY, nRecord, dwClient, bPage)      \
	((BOOL)D2CommonOrdinal10249((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nX), (DWORD)(nY), \
		(DWORD)(nRecord), (DWORD)(dwClient), (DWORD)(bPage)))

#define INVENTORYRemoveItemAt(ptInventory, nX, nY, nRecord, dwClient, bPage)       \
	D2CommonOrdinal10250((DWORD)(ptInventory), (DWORD)(nX), (DWORD)(nY), (DWORD)(nRecord), \
		(DWORD)(dwClient), (DWORD)(bPage))

#define INVENTORYClearGrid(ptInventory) \
	D2CommonOrdinal10251((DWORD)(ptInventory))

#define INVENTORYGetItemAt(ptInventory, nX, nY, pnItemX, pnItemY, nRecord, bPage)                    \
	D2CommonOrdinal10252((DWORD)(ptInventory), (DWORD)(nX), (DWORD)(nY), (DWORD)(pnItemX), (DWORD)(pnItemY), \
		(DWORD)(nRecord), (DWORD)(bPage))

#define INVENTORYSetLocSlot(ptInventory, hValue, nIndex) \
	((BOOL)D2CommonOrdinal10253((DWORD)(ptInventory), (DWORD)(hValue), (DWORD)(nIndex)))

#define INVENTORYClearLocSlot(ptInventory, nIndex) \
	D2CommonOrdinal10254((DWORD)(ptInventory), (DWORD)(nIndex))

#define INVENTORYGetEquipField(dwPlayer, ptInventory, pdwOut, dwSlotSel) \
	D2CommonOrdinal10255((DWORD)(dwPlayer), (DWORD)(ptInventory), (DWORD)(pdwOut), (DWORD)(dwSlotSel))

#define INVENTORYTestEquipCompat(hInventory, dwWeaponClass) \
	((BOOL)D2CommonOrdinal10256((DWORD)(hInventory), (DWORD)(dwWeaponClass)))

#define INVENTORYGetLocSlot(ptInventory, nIndex) \
	D2CommonOrdinal10257((DWORD)(ptInventory), (DWORD)(nIndex))

#define INVENTORYFindEquippedMatch(ptInventory) \
	D2CommonOrdinal10258((DWORD)(ptInventory))

#define INVENTORYGetBodyLocItem(ptInventory, nLoc) \
	D2CommonOrdinal10259((DWORD)(ptInventory), (DWORD)(nLoc))

#define INVENTORYFindSlotIndex(ptInventory, hItem) \
	((int)D2CommonOrdinal10260((DWORD)(ptInventory), (DWORD)(hItem)))

#define INVENTORYSetCursorItem(ptInventory, dwValue) \
	D2CommonOrdinal10261((DWORD)(ptInventory), (DWORD)(dwValue))

#define INVENTORYGetCursorItem(ptInventory) \
	D2CommonOrdinal10262((DWORD)(ptInventory))

#define INVENTORYFindGridStack(ptInventory, dwWantedKind, hExclude) \
	D2CommonOrdinal10263((DWORD)(ptInventory), (DWORD)(dwWantedKind), (DWORD)(hExclude))

#define INVENTORYFindEquippedStack(ptInventory, dwWantedKind, hExclude) \
	D2CommonOrdinal10264((DWORD)(ptInventory), (DWORD)(dwWantedKind), (DWORD)(hExclude))

#define INVENTORYFindGridBook(ptInventory, hItem2, hExclude) \
	D2CommonOrdinal10265((DWORD)(ptInventory), (DWORD)(hItem2), (DWORD)(hExclude))

#define INVENTORYPlaceBeltItem(ptInventory, hItem, nSlot) \
	((BOOL)D2CommonOrdinal10266((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nSlot)))

#define INVENTORYClearBeltSlot(ptInventory, nSlot) \
	D2CommonOrdinal10267((DWORD)(ptInventory), (DWORD)(nSlot))

#define D2CommonINVENTORYTestItemFits(ptInventory, hItem) \
	D2CommonOrdinal10268((DWORD)(ptInventory), (DWORD)(hItem))

#define INVENTORYFindBeltSlot(ptInventory, hItem, pnSlot) \
	((BOOL)D2CommonOrdinal10269((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(pnSlot)))

#define INVENTORYAddBeltItem(ptInventory, hItem) \
	((BOOL)D2CommonOrdinal10270((DWORD)(ptInventory), (DWORD)(hItem)))

#define INVENTORYGetBeltSlot(ptInventory, nSlot) \
	D2CommonOrdinal10271((DWORD)(ptInventory), (DWORD)(nSlot))

#define INVENTORYGetBeltSlotFor(ptInventory, hItem, nSlot, phItem) \
	((BOOL)D2CommonOrdinal10272((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nSlot), (DWORD)(phItem)))

#define INVENTORYFindShieldInHands(ptInventory, phItem) \
	((BOOL)D2CommonOrdinal10273((DWORD)(ptInventory), (DWORD)(phItem)))

#define INVENTORYGetWeapon(ptInventory, phItem, pnLoc, pfPrimaryWeapon)        \
	((BOOL)D2CommonOrdinal10274((DWORD)(ptInventory), (DWORD)(phItem), (DWORD)(pnLoc), \
		(DWORD)(pfPrimaryWeapon)))

#define INVENTORYTestTorsoArmorWorn(ptInventory) \
	((BOOL)D2CommonOrdinal10275((DWORD)(ptInventory)))

#define INVENTORYTestSlotFits(ptInventory, dwItem, nSlotIndex, dwRecord)            \
	((BOOL)D2CommonOrdinal10276((DWORD)(ptInventory), (DWORD)(dwItem), (DWORD)(nSlotIndex), \
		(DWORD)(dwRecord)))

#define INVENTORYGetCategoryListHead(ptInventory) \
	((void *)D2CommonOrdinal10277((DWORD)(ptInventory)))

#define INVENTORYGetCategoryListHeadAlt(ptInventory) \
	((void *)D2CommonOrdinal10278((DWORD)(ptInventory)))

#define INVENTORYClearCategoryList(ptInventory) \
	D2CommonOrdinal10279((DWORD)(ptInventory))

#define INVENTORYGetDeltaListHead(ptInventory) \
	((void *)D2CommonOrdinal10280((DWORD)(ptInventory)))

#define INVENTORYClearDeltaList(ptInventory) \
	D2CommonOrdinal10281((DWORD)(ptInventory))

#define INVENTORYAddDeltaNode(ptInventory, hItem) \
	D2CommonOrdinal10283((DWORD)(ptInventory), (DWORD)(hItem))

#define INVENTORYGetCategoryListCount(ptInventory) \
	D2CommonOrdinal10284((DWORD)(ptInventory))

#define INVENTORYFindGridItemByType(ptInventory, dwItemType, hExclude) \
	D2CommonOrdinal10285((DWORD)(ptInventory), (DWORD)(dwItemType), (DWORD)(hExclude))

#define INVENTORYFindEquippedByType(ptInventory, dwItemType, hExclude) \
	D2CommonOrdinal10286((DWORD)(ptInventory), (DWORD)(dwItemType), (DWORD)(hExclude))

#define INVENTORYFindEquippedByCode(ptInventory, dwCode, hExclude) \
	D2CommonOrdinal10287((DWORD)(ptInventory), (DWORD)(dwCode), (DWORD)(hExclude))

#define INVENTORYCountEquippedSetItems(ptInventory, dwSetRow) \
	D2CommonOrdinal10288((DWORD)(ptInventory), (DWORD)(dwSetRow))

#define INVENTORYOfferAddDelta(hInventory, hAddItem) \
	D2CommonOrdinal10289((DWORD)(hInventory), (DWORD)(hAddItem))

#define INVENTORYOfferRemoveDelta(hInventory, hRemoveItem) \
	D2CommonOrdinal10290((DWORD)(hInventory), (DWORD)(hRemoveItem))

#define INVENTORYTestCanEquipSlot(hPlayer, ptInventory) \
	((int)D2CommonOrdinal10291((DWORD)(hPlayer), (DWORD)(ptInventory)))

#define INVENTORYSetOwnerId(ptInventory, dwValue) \
	D2CommonOrdinal10292((DWORD)(ptInventory), (DWORD)(dwValue))

#define INVENTORYGetOwnerId(ptInventory) \
	D2CommonOrdinal10293((DWORD)(ptInventory))

#define INVENTORYAppendTrackedNode(ptInventory, dwKey, dwHire, dwKind) \
	D2CommonOrdinal10294((DWORD)(ptInventory), (DWORD)(dwKey), (DWORD)(dwHire), (DWORD)(dwKind))

#define INVENTORYRemoveTrackedNode(ptInventory, dwKey, dwKind) \
	((BOOL)D2CommonOrdinal10295((DWORD)(ptInventory), (DWORD)(dwKey), (DWORD)(dwKind)))

#define INVENTORYGetTrackedListHead(ptInventory) \
	((void *)D2CommonOrdinal10296((DWORD)(ptInventory)))

#define INVENTORYGetTrackedListCount(ptInventory) \
	D2CommonOrdinal10297((DWORD)(ptInventory))

#define INVENTORYWriteSaveHeaderItems(hUnit, ptSaveHeader) \
	D2CommonOrdinal10298((DWORD)(hUnit), (DWORD)(ptSaveHeader))

#define INVENTORYTestBodyLocPlace(hUnit, nLoc, hItem, fNoFitTest) \
	((int)D2CommonOrdinal10299((DWORD)(hUnit), (DWORD)(nLoc), (DWORD)(hItem), (DWORD)(fNoFitTest)))

#define INVENTORYCountFreeCells(hUnit) \
	((int)D2CommonOrdinal10301((DWORD)(hUnit)))

#define INVENTORYTestTradeSpace(pPool, hUnit1, hUnit2, pfFirstFits) \
	((BOOL)D2CommonOrdinal10302((DWORD)(pPool), (DWORD)(hUnit1), (DWORD)(hUnit2), (DWORD)(pfFirstFits)))

#define INVENTORYNothing(dwUnused1, dwUnused2) \
	D2CommonOrdinal10303((DWORD)(dwUnused1), (DWORD)(dwUnused2))

#define D2CommonINVENTORYNodeGetNext(ptNode) \
	D2CommonOrdinal10304((DWORD)(ptNode))

#define D2CommonINVENTORYNodeGetKeyA(ptNode) \
	D2CommonOrdinal10305((DWORD)(ptNode))

#define INVENTORYNodeGetItemId(ptNode) \
	D2CommonOrdinal10306((DWORD)(ptNode))

#define INVENTORYNodeGetCategory(ptNode) \
	D2CommonOrdinal10307((DWORD)(ptNode))

#define INVENTORYNodeSetAcceptedIfWeapon(ptNode, dwValue) \
	D2CommonOrdinal10308((DWORD)(ptNode), (DWORD)(dwValue))

#define INVENTORYNodeGetAccepted(ptNode) \
	D2CommonOrdinal10309((DWORD)(ptNode))

#define D2CommonINVENTORYListFindNode(ptContainer, hItem) \
	D2CommonOrdinal10310((DWORD)(ptContainer), (DWORD)(hItem))

#define INVENTORYNodeGetKeyB(ptNode) \
	D2CommonOrdinal10311((DWORD)(ptNode))

#define INVENTORYNodeGetDeltaItemId(ptNode) \
	D2CommonOrdinal10312((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedNext(ptNode) \
	D2CommonOrdinal10313((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedKey(ptNode) \
	D2CommonOrdinal10314((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedData(ptNode) \
	D2CommonOrdinal10315((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedFlag(ptNode) \
	D2CommonOrdinal10316((DWORD)(ptNode))

#define UnitTestMonsterCombinedFlag(hUnit) \
	D2CommonOrdinal10317((DWORD)(hUnit))

#define UnitTestModeGroup(hUnit) \
	((BOOL)D2CommonOrdinal10318((DWORD)(hUnit)))

#define UnitGetThreeIfInModeGroup(hUnit) \
	D2CommonOrdinal10319((DWORD)(hUnit))

#define UnitGetFirstSkill(hUnit) \
	D2CommonOrdinal10320((DWORD)(hUnit))

#define UnitGetLeftSkill(hUnit) \
	D2CommonOrdinal10321((DWORD)(hUnit))

#define UnitGetRightSkill(hUnit) \
	D2CommonOrdinal10322((DWORD)(hUnit))

#define UnitGetSkillThirdCached(hUnit) \
	D2CommonOrdinal10323((DWORD)(hUnit))

#define UnitSetSkillThirdCached(hUnit, ptSkill) \
	D2CommonOrdinal10324((DWORD)(hUnit), (DWORD)(ptSkill))

#define UnitSetAnimRecord(ptUnit, eType, nClass, nMode) \
	D2CommonOrdinal10325((DWORD)(ptUnit), (DWORD)(eType), (DWORD)(nClass), (DWORD)(nMode))

#define D2CommonUnitGetX(ptUnit) \
	D2CommonOrdinal10326((DWORD)(ptUnit))

#define UnitGetXFixed(ptUnit) \
	D2CommonOrdinal10327((DWORD)(ptUnit))

#define D2CommonUnitSetX(ptUnit, dwX) \
	D2CommonOrdinal10328((DWORD)(ptUnit), (DWORD)(dwX))

#define D2CommonUnitGetY(ptUnit) \
	D2CommonOrdinal10329((DWORD)(ptUnit))

#define UnitGetYFixed(ptUnit) \
	D2CommonOrdinal10330((DWORD)(ptUnit))

#define D2CommonUnitSetY(ptUnit, dwY) \
	D2CommonOrdinal10331((DWORD)(ptUnit), (DWORD)(dwY))

#define UnitGetPosition(ptUnit, ptOut) \
	D2CommonOrdinal10332((DWORD)(ptUnit), (DWORD)(ptOut))

#define UnitGetScreenX(ptUnit) \
	D2CommonOrdinal10333((DWORD)(ptUnit))

#define UnitGetScreenY(ptUnit) \
	D2CommonOrdinal10334((DWORD)(ptUnit))

#define UnitGetScreenPosition(ptUnit, ptOut) \
	D2CommonOrdinal10335((DWORD)(ptUnit), (DWORD)(ptOut))

#define UnitGetSizeX(ptUnit) \
	D2CommonOrdinal10336((DWORD)(ptUnit))

#define UnitGetSizeY(ptUnit) \
	D2CommonOrdinal10337((DWORD)(ptUnit))

#define UnitGetTypeFlags(ptUnit) \
	D2CommonOrdinal10338((DWORD)(ptUnit))

#define UnitCalcGoldBankLimit(dwArg) \
	D2CommonOrdinal10339((DWORD)(dwArg))

#define UnitSetScreenX(ptUnit, dwValue) \
	D2CommonOrdinal10340((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitSetScreenY(ptUnit, dwValue) \
	D2CommonOrdinal10341((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitGetPathRoom(ptUnit) \
	D2CommonOrdinal10342((DWORD)(ptUnit))

#define UnitClearPathRoom(hUnit) \
	D2CommonOrdinal10343((DWORD)(hUnit))

#define UnitSetTarget(ptUnit, hTarget) \
	D2CommonOrdinal10344((DWORD)(ptUnit), (DWORD)(hTarget))

#define UnitGetTargetType(dwUnused, ptUnit) \
	D2CommonOrdinal10345((DWORD)(dwUnused), 0, (DWORD)(ptUnit))

#define UnitGetTargetId(dwUnused, ptUnit) \
	D2CommonOrdinal10346((DWORD)(dwUnused), 0, (DWORD)(ptUnit))

#define UnitSetTargetStrict(ptUnit, hTarget) \
	D2CommonOrdinal10347((DWORD)(ptUnit), (DWORD)(hTarget))

#define UnitSetMode(ptUnit, dwNewMode) \
	((BOOL)D2CommonOrdinal10348((DWORD)(ptUnit), (DWORD)(dwNewMode)))

#define UnitInitModeAnim(ptUnit) \
	((BOOL)D2CommonOrdinal10349((DWORD)(ptUnit)))

#define UnitInitPosition(dwUnused, ptUnit, dwRoom, dwTileX, dwTileY) \
	D2CommonOrdinal10350((DWORD)(ptUnit), (DWORD)(dwRoom), (DWORD)(dwTileX), \
		(DWORD)(dwTileY))

#define UnitSetCollision(hUnit, hRoom, nX, nY) \
	D2CommonOrdinal10351((DWORD)(hUnit), (DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY))

#define UnitClearCollision(ptUnit) \
	D2CommonOrdinal10352((DWORD)(ptUnit))

#define UnitGetObjectNameOffset(ptUnit) \
	D2CommonOrdinal10353((DWORD)(ptUnit))

#define UnitGetLookupBytes(dwArg1Unused, dwIndex, pdwWalkVelocity, pdwRunVelocity)  \
	D2CommonOrdinal10354((DWORD)(dwArg1Unused), (DWORD)(dwIndex), (DWORD)(pdwWalkVelocity), \
		(DWORD)(pdwRunVelocity))

#define UnitGetRoomChanged(ptUnit) \
	D2CommonOrdinal10355((DWORD)(ptUnit))

#define UnitSetRoomChanged(ptUnit, dwValue) \
	D2CommonOrdinal10356((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitSetChanged(hUnit, fEnable) \
	D2CommonOrdinal10357((DWORD)(hUnit), (DWORD)(fEnable))

#define UnitFindSkillByType(hUnit, nSkillId) \
	D2CommonOrdinal10358((DWORD)(hUnit), (DWORD)(nSkillId))

#define UnitTestMonsterSoft(hUnit) \
	((BOOL)D2CommonOrdinal10359((DWORD)(hUnit)))

#define UnitGetWeaponNumber(hUnit) \
	D2CommonOrdinal10360((DWORD)(hUnit))

#define UnitTestPositionClear(hUnitA, hUnitB, dwDistanceAdjust) \
	((BOOL)D2CommonOrdinal10361((DWORD)(hUnitA), (DWORD)(hUnitB), (DWORD)(dwDistanceAdjust)))

#define UnitTestLineBlocked(hUnit1, hUnit2, dwMask) \
	((BOOL)D2CommonOrdinal10362((DWORD)(hUnit1), (DWORD)(hUnit2), (DWORD)(dwMask)))

#define UnitTestLineBlockedIgnoring(hUnit1, hUnit2, dwMask) \
	((BOOL)D2CommonOrdinal10363((DWORD)(hUnit1), (DWORD)(hUnit2), (DWORD)(dwMask)))

#define UnitTestLineBlockedToPoint(hUnit, dwX, dwY, dwMask) \
	((BOOL)D2CommonOrdinal10364((DWORD)(hUnit), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwMask)))

#define UnitGetStateByte(hUnit) \
	D2CommonOrdinal10365((DWORD)(hUnit))

#define UnitGetItemFlagsWord(hUnit) \
	D2CommonOrdinal10366((DWORD)(hUnit))

#define D2CommonUnitGetItemCodeValue(hItem) \
	D2CommonOrdinal10367((DWORD)(hItem))

#define UnitCalcLifePercent(hUnit) \
	((int)D2CommonOrdinal10368((DWORD)(hUnit)))

#define UnitGetAnimMode(ptUnit) \
	D2CommonOrdinal10369((DWORD)(ptUnit))

#define UnitSetAnimMode(ptUnit, dwValue) \
	D2CommonOrdinal10370((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitInitAnimState(ptUnit) \
	D2CommonOrdinal10371((DWORD)(ptUnit))

#define UnitSetAnimSequencePos(ptUnit, dwFrame) \
	D2CommonOrdinal10372((DWORD)(ptUnit), (DWORD)(dwFrame))

#define UnitStepAnimState(ptUnit) \
	D2CommonOrdinal10373((DWORD)(ptUnit))

#define UnitStepAnimPos(ptUnit) \
	D2CommonOrdinal10374((DWORD)(ptUnit))

#define UnitStepAnimPosTo(ptUnit, dwLoopFrame, dwFrameCount) \
	D2CommonOrdinal10375((DWORD)(ptUnit), (DWORD)(dwLoopFrame), (DWORD)(dwFrameCount))

#define UnitUpdateAnimRate(ptUnit) \
	D2CommonOrdinal10376((DWORD)(ptUnit))

#define UnitSetMissileAnimRate(hUnit, dwValue) \
	D2CommonOrdinal10377((DWORD)(hUnit), (DWORD)(dwValue))

#define UnitTestAnimComplete(ptUnit) \
	((BOOL)D2CommonOrdinal10378((DWORD)(ptUnit)))

#define UnitGetAnimFrameAndCount(ptUnit, pdwFrame, pdwCount) \
	D2CommonOrdinal10379((DWORD)(ptUnit), (DWORD)(pdwFrame), (DWORD)(pdwCount))

#define UnitGetAnimPosAndLength(hUnit, pdwPos, pdwLength) \
	D2CommonOrdinal10380((DWORD)(hUnit), (DWORD)(pdwPos), (DWORD)(pdwLength))

#define UnitSetAnimEventFlagByte(ptUnit, dwIndex) \
	D2CommonOrdinal10381((DWORD)(ptUnit), (DWORD)(dwIndex))

#define UnitGetAnimFrameByte(ptUnit, nFrame) \
	D2CommonOrdinal10382((DWORD)(ptUnit), (DWORD)(nFrame))

#define UnitTakeLight(ptUnit) \
	D2CommonOrdinal10383((DWORD)(ptUnit))

#define AddUnitToRoom(ptUnit, hRoom) \
	D2CommonOrdinal10384((DWORD)(ptUnit), (DWORD)(hRoom))

#define UnitRoomAddToChangedList(hUnit) \
	D2CommonOrdinal10385((DWORD)(hUnit))

#define UnitRoomRemoveUnit(hUnit) \
	D2CommonOrdinal10386((DWORD)(hUnit))

#define UnitRoomRemoveFromChangedList(hUnit) \
	D2CommonOrdinal10387((DWORD)(hUnit))

#define UnitRoomSortByTileY(ptRoom) \
	D2CommonOrdinal10388((DWORD)(ptRoom))

#define UnitRoomTestUnitInRoom(ptRoom, hUnit) \
	((BOOL)D2CommonOrdinal10389((DWORD)(ptRoom), (DWORD)(hUnit)))

#define UnitRoomLeave(ptUnit) \
	D2CommonOrdinal10390((DWORD)(ptUnit))

#define UnitRoomClearChangedList(ptRoom) \
	D2CommonOrdinal10391((DWORD)(ptRoom))

#define UnitIsDoor(ptUnit) \
	((BYTE)D2CommonOrdinal10392((DWORD)(ptUnit)))

#define UnitTestObjectSubclassBitZero(hUnit) \
	D2CommonOrdinal10393((DWORD)(hUnit))

#define UnitGetObjectClassInfoPtr(ptUnit) \
	D2CommonOrdinal10394((DWORD)(ptUnit))

#define UnitGetObjectShrine(ptUnit) \
	D2CommonOrdinal10395((DWORD)(ptUnit))

#define UnitSetObjectShrine(ptUnit, dwValue) \
	D2CommonOrdinal10396((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitGetProximityMetric(hUnitA, hUnitB) \
	D2CommonOrdinal10397((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitUtilGetDistance(hUnit, nX, nY) \
	((int)D2CommonOrdinal10398((DWORD)(hUnit), (DWORD)(nX), (DWORD)(nY)))

#define UnitCalcEdgeDistance(hUnitA, hUnitB) \
	D2CommonOrdinal10399((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitUtilIsWithinRange(hUnit, ptCoord, dwRange) \
	((BOOL)D2CommonOrdinal10400((DWORD)(hUnit), (DWORD)(ptCoord), (DWORD)(dwRange)))

#define UnitFindsInit(pPool, ufData, dwRoom, dwX, dwY, dwRadius, dwUnitTest, dwData)           \
	D2CommonOrdinal10401((DWORD)(pPool), (DWORD)(ufData), (DWORD)(dwRoom), (DWORD)(dwX), (DWORD)(dwY), \
		(DWORD)(dwRadius), (DWORD)(dwUnitTest), (DWORD)(dwData))

#define UnitFindsFreeArray(ptRec) \
	D2CommonOrdinal10402((DWORD)(ptRec))

#define UnitFindsFindUnits(ufData) \
	D2CommonOrdinal10403((DWORD)(ufData))

#define UnitFindsSearchRoom(hRoom, paUnits, pfnUnitTest, dwContext) \
	D2CommonOrdinal10405((DWORD)(hRoom), (DWORD)(paUnits), (DWORD)(pfnUnitTest), (DWORD)(dwContext))

#define UnitUtilFindOverlappingUnit(hUnit, pfnTest) \
	D2CommonOrdinal10406((DWORD)(hUnit), (DWORD)(pfnTest))

#define UnitUtilFindUnitAtPoint(hRoom, nX, nY, pfnTest, nSize) \
	D2CommonOrdinal10407((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(pfnTest), (DWORD)(nSize))

#define UnitFindsTestRoomsNear(hDestUnit, hSrcUnit) \
	((BOOL)D2CommonOrdinal10408((DWORD)(hDestUnit), (DWORD)(hSrcUnit)))

#define D2CommonUnitGetInvRecordIndex(hUnit, bPage) \
	((int)D2CommonOrdinal10409((DWORD)(hUnit), (BYTE)(bPage), (DWORD)(GameIsExpansion())))

#define UnitTestObjectHasCollision(hUnit) \
	D2CommonOrdinal10410((DWORD)(hUnit))

#define UnitGetDistanceX(hUnitA, hUnitB) \
	D2CommonOrdinal10411((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitGetDistanceY(hUnitA, hUnitB) \
	D2CommonOrdinal10412((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitPathSetExtra(hUnit, dwX, dwY) \
	D2CommonOrdinal10413((DWORD)(hUnit), (DWORD)(dwX), (DWORD)(dwY))

#define UnitSyncPosition(hUnit) \
	D2CommonOrdinal10414((DWORD)(hUnit))

#define UnitSetLinkedUnit(ptUnit, pdwPair) \
	D2CommonOrdinal10415((DWORD)(ptUnit), (DWORD)(pdwPair))

#define UnitSetLinkedUnitIds(ptUnit, dwB4, dwB8) \
	D2CommonOrdinal10416((DWORD)(ptUnit), (DWORD)(dwB4), (DWORD)(dwB8))

#define UnitSetSecondLinkedUnit(ptUnit, pdwPair) \
	D2CommonOrdinal10417((DWORD)(ptUnit), (DWORD)(pdwPair))

#define UnitSetPositionExtra(ptUnit, dwTargetX, dwTargetY) \
	D2CommonOrdinal10418((DWORD)(ptUnit), (DWORD)(dwTargetX), (DWORD)(dwTargetY))

#define UnitUtilSetTestCallback(ptUnit, pfnTest, dwKeptTargetType, dwKeptTargetId) \
	D2CommonOrdinal10419((DWORD)(ptUnit), (DWORD)(pfnTest), (DWORD)(dwKeptTargetType),     \
		(DWORD)(dwKeptTargetId))

#define UnitCreatePlrInfo(ptUnit) \
	D2CommonOrdinal10420((DWORD)(ptUnit))

#define UnitFreePlrInfo(dwPool, ptUnit) \
	D2CommonOrdinal10421((DWORD)(dwPool), (DWORD)(ptUnit))

#define UnitSetPlayerName(ptUnit, pszName) \
	D2CommonOrdinal10422((DWORD)(ptUnit), (DWORD)(pszName))

#define UnitGetPlayerName(ptUnit) \
	((char *)D2CommonOrdinal10423((DWORD)(ptUnit)))

#define UnitGetPlrInfo(ptUnit) \
	D2CommonOrdinal10424((DWORD)(ptUnit))

#define UnitSetPlayerLevelBits(ptUnit, dwValue) \
	D2CommonOrdinal10425((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitGetPlayerLevelBits(ptUnit) \
	D2CommonOrdinal10426((DWORD)(ptUnit))

#define UnitGetObjectFlags(ptUnit) \
	((BYTE)D2CommonOrdinal10427((DWORD)(ptUnit)))

#define UnitSetObjectFlags(ptUnit, bValue) \
	D2CommonOrdinal10428((DWORD)(ptUnit), (DWORD)(bValue))

#define UnitTestObjectFlags(ptUnit, bMask) \
	((BOOL)D2CommonOrdinal10429((DWORD)(ptUnit), (DWORD)(bMask)))

#define UnitGetOverlayHeightClass(hUnit) \
	D2CommonOrdinal10430((DWORD)(hUnit))

#define UnitCalcArmorClassWithBonus(hUnit) \
	((int)D2CommonOrdinal10431((DWORD)(hUnit)))

#define UnitGetAttackerIndexedValue(hAttacker) \
	D2CommonOrdinal10432((DWORD)(hAttacker))

#define UnitGetActiveWeapon(hUnit, fSecond) \
	D2CommonOrdinal10434((DWORD)(hUnit), (DWORD)(fSecond))

#define UnitGetWClassModeValue(ptUnit) \
	D2CommonOrdinal10436((DWORD)(ptUnit))

#define UnitAddAnimOverlay(ptUnit, eOverlay, nFrames) \
	D2CommonOrdinal10437((DWORD)(ptUnit), (DWORD)(eOverlay), (DWORD)(nFrames))

#define UnitGetCombinedStatDelta(dwArg) \
	D2CommonOrdinal10438((DWORD)(dwArg))

#define UnitCalcGoldLimit(dwArg) \
	D2CommonOrdinal10439((DWORD)(dwArg))

#define UnitApplyPrimaryWeaponSwap(a0, a1) \
	D2CommonOrdinal10440((DWORD)(a0), (DWORD)(a1))

#define UnitApplyEquipStatSwap(a0, a1) \
	D2CommonOrdinal10441((DWORD)(a0), (DWORD)(a1))

#define UnitTestEquipSlotConflict(hUnit, dwItemArg) \
	((BYTE)D2CommonOrdinal10442((DWORD)(hUnit), (DWORD)(dwItemArg)))

#define UnitSyncPlayerRightSkill(ptUnit) \
	D2CommonOrdinal10443((DWORD)(ptUnit))

#define UnitSyncPlayerLeftSkill(ptUnit) \
	D2CommonOrdinal10444((DWORD)(ptUnit))

#define UnitGetPlayerRightSkill(a0, a1, a2) \
	D2CommonOrdinal10447((DWORD)(a0), (DWORD)(a1), (DWORD)(a2))

#define UnitGetPlayerLeftSkill(a0, a1, a2) \
	D2CommonOrdinal10448((DWORD)(a0), (DWORD)(a1), (DWORD)(a2))

#define UnitSetPlayerWeaponId(ptUnit, hWeapon) \
	D2CommonOrdinal10455((DWORD)(ptUnit), (DWORD)(hWeapon))

#define UnitGetPlayerWeaponId(ptUnit) \
	D2CommonOrdinal10456((DWORD)(ptUnit))

#define UnitGetPathFlagByte(ptUnit) \
	D2CommonOrdinal10457((DWORD)(ptUnit))

#define UnitSetObjectLinks(hUnit, dwValue) \
	D2CommonOrdinal10458((DWORD)(hUnit), (DWORD)(dwValue))

#define UnitGetObjectLinks(hUnit) \
	D2CommonOrdinal10459((DWORD)(hUnit))

#define UnitAllocAuxBlock(hUnit) \
	D2CommonOrdinal10460((DWORD)(hUnit))

#define UnitFreeAuxBlock(hUnit) \
	D2CommonOrdinal10461((DWORD)(hUnit))

#define StatsListSetValueA(ptStatsList, eStat, nValue) \
	D2CommonOrdinal10463((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nValue))

#define StatsListAddValue(ptStatsList, eStat, nValue) \
	D2CommonOrdinal10464((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nValue))

#define StatsListSetValueB(ptStatsList, eStat, nValue) \
	D2CommonOrdinal10465((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nValue))

#define StatsListGetValueA(ptStatsList, nStat) \
	D2CommonOrdinal10466((DWORD)(ptStatsList), (DWORD)(nStat))

#define StatsContainerGetEntry(ptContainer, nIndex) \
	D2CommonOrdinal10467((DWORD)(ptContainer), (DWORD)(nIndex))

#define StatsListReset(ptList) \
	D2CommonOrdinal10468((DWORD)(ptList))

#define StatsUnitFreeLists(hUnit) \
	D2CommonOrdinal10469((DWORD)(hUnit))

#define StatsAllocList(dwPool, dwFlags, dwExpiry, dwSourceType, dwSourceId)                   \
	D2CommonOrdinal10470((DWORD)(dwPool), (DWORD)(dwFlags), (DWORD)(dwExpiry), (DWORD)(dwSourceType), \
		(DWORD)(dwSourceId))

#define StatsGetListSourceType(ptList) \
	D2CommonOrdinal10471((DWORD)(ptList))

#define StatsGetListSourceId(ptList) \
	D2CommonOrdinal10472((DWORD)(ptList))

#define StatsGetListEndFrame(ptList) \
	D2CommonOrdinal10473((DWORD)(ptList))

#define StatsUnitUnlinkList(hUnit, ptListVictim) \
	D2CommonOrdinal10474((DWORD)(hUnit), (DWORD)(ptListVictim))

#define StatsUnitLinkList(hUnit, ptList) \
	D2CommonOrdinal10475((DWORD)(hUnit), (DWORD)(ptList))

#define StatsSetListEndFrame(ptStatsList, dwValue) \
	D2CommonOrdinal10476((DWORD)(ptStatsList), (DWORD)(dwValue))

#define StatsSetListRemoveCallback(ptStatsList, dwValue) \
	D2CommonOrdinal10477((DWORD)(ptStatsList), (DWORD)(dwValue))

#define StatsSetListState(ptList, dwValue) \
	D2CommonOrdinal10478((DWORD)(ptList), (DWORD)(dwValue))

#define StatsGetListState(ptList) \
	D2CommonOrdinal10479((DWORD)(ptList))

#define StatsFindListByState(hUnit, dwKey) \
	D2CommonOrdinal10480((DWORD)(hUnit), (DWORD)(dwKey))

#define StatsFindListByMask(hUnit, dwMask) \
	D2CommonOrdinal10481((DWORD)(hUnit), (DWORD)(dwMask))

#define StatsListFree(ptList) \
	D2CommonOrdinal10485((DWORD)(ptList))

#define D2CommonStatsUnitSetActiveStateBit(hUnit, nShift, fSet) \
	D2CommonOrdinal10486((DWORD)(hUnit), (DWORD)(nShift), (DWORD)(fSet))

#define StatsGetState(hUnit, nShift) \
	D2CommonOrdinal10487((DWORD)(hUnit), (DWORD)(nShift))

#define StatsUnitSetActiveStateValue(hUnit, nShift, fSet) \
	D2CommonOrdinal10488((DWORD)(hUnit), (DWORD)(nShift), (DWORD)(fSet))

#define StatsUnitTestActiveStateBit(hUnit, nShift) \
	D2CommonOrdinal10489((DWORD)(hUnit), (DWORD)(nShift))

#define StatsUnitTestAnyActiveState(hUnit) \
	((BOOL)D2CommonOrdinal10490((DWORD)(hUnit)))

#define StatsUnitClearActiveStates(hUnit) \
	D2CommonOrdinal10491((DWORD)(hUnit))

#define StatsUnitCommitPendingFlags(hUnit, dwBoss) \
	D2CommonOrdinal10493((DWORD)(hUnit), (DWORD)(dwBoss))

#define StatsUnitGetPendingFlags(hUnit) \
	((DWORD *)D2CommonOrdinal10494((DWORD)(hUnit)))

#define StatsGetFive() \
	D2CommonOrdinal10495()

#define StatsTestStateInOverlayGroup(nShift) \
	((BOOL)D2CommonOrdinal10496((DWORD)(nShift)))

#define StatsTestStateSharedList(nShift) \
	((BOOL)D2CommonOrdinal10497((DWORD)(nShift)))

#define StatsTestStateSharedListBase(nShift) \
	((BOOL)D2CommonOrdinal10498((DWORD)(nShift)))

#define StatsTestStateStoresStat(nShift) \
	((BOOL)D2CommonOrdinal10499((DWORD)(nShift)))

#define StatsUnitTestHasAction(hUnit) \
	((BOOL)D2CommonOrdinal10502((DWORD)(hUnit)))

#define StatsUnitTestOverlayGroup(hUnit) \
	((BOOL)D2CommonOrdinal10503((DWORD)(hUnit)))

#define StatsTestStatePassesOn(nShift) \
	((BOOL)D2CommonOrdinal10504((DWORD)(nShift)))

#define StatsTestStateSendsValue(nShift) \
	((BOOL)D2CommonOrdinal10505((DWORD)(nShift)))

#define StatsTestStateSendsTwoValues(nShift) \
	((BOOL)D2CommonOrdinal10506((DWORD)(nShift)))

#define StatsTestStateSetAll(nShift) \
	((BOOL)D2CommonOrdinal10507((DWORD)(nShift)))

#define StatsTestStateSetNoneA(nShift) \
	((BOOL)D2CommonOrdinal10508((DWORD)(nShift)))

#define StatsTestStateSetNoneB(nShift) \
	((BOOL)D2CommonOrdinal10509((DWORD)(nShift)))

#define StatsUnitGetZero(hUnit) \
	D2CommonOrdinal10510((DWORD)(hUnit))

#define StatsUnitClearFieldEc(hUnit) \
	D2CommonOrdinal10511((DWORD)(hUnit))

#define StatsUnitCallChanged(hUnit, dwArg, eStat, pfnChangeFunction) \
	D2CommonOrdinal10512((DWORD)(hUnit), (DWORD)(dwArg), (DWORD)(eStat), (DWORD)(pfnChangeFunction))

#define StatsUnitCallChangedAll(hUnit, dwArg, pfnChangeFunction) \
	D2CommonOrdinal10513((DWORD)(hUnit), (DWORD)(dwArg), (DWORD)(pfnChangeFunction))

#define StatsUnitClampToMax(hUnit) \
	D2CommonOrdinal10514((DWORD)(hUnit))

#define StatsUnitFreeStateLists(hUnit) \
	D2CommonOrdinal10515((DWORD)(hUnit))

#define StatsUnitExpireLists(hUnit, nFrame) \
	D2CommonOrdinal10516((DWORD)(hUnit), (DWORD)(nFrame))

#define StatsUnitSetValue(hUnit, eStat, nValue) \
	D2CommonOrdinal10517((DWORD)(hUnit), (DWORD)(eStat), (DWORD)(nValue))

#define StatsUnitAddValue(hUnit, eStat, nValue) \
	D2CommonOrdinal10518((DWORD)(hUnit), (DWORD)(eStat), (DWORD)(nValue))

#define StatsUnitGetValue(hUnit, eStat) \
	((int)D2CommonOrdinal10519((DWORD)(hUnit), (DWORD)(eStat)))

#define StatsGetTotalValue(hUnit, nStat) \
	D2CommonOrdinal10520((DWORD)(hUnit), (DWORD)(nStat))

#define StatsUnitGetBaseValue(hUnit, eStat) \
	((int)D2CommonOrdinal10521((DWORD)(hUnit), (DWORD)(eStat)))

#define StatsUnitGetBonusValue(hUnit, eStat) \
	((int)D2CommonOrdinal10522((DWORD)(hUnit), (DWORD)(eStat)))

#define StatsUnitApplyDye(hCloth, hDye, nMode) \
	D2CommonOrdinal10523((DWORD)(hCloth), (DWORD)(hDye), (DWORD)(nMode))

#define StatsUnitRemoveDye(hCloth, hDye) \
	D2CommonOrdinal10524((DWORD)(hCloth), (DWORD)(hDye))

#define StatsUnitRebuildExport(hUnit, hItem) \
	D2CommonOrdinal10525((DWORD)(hUnit), (DWORD)(hItem))

#define StatsUnitAllocStats(hUnit, dwFlags) \
	D2CommonOrdinal10526((DWORD)(hUnit), (DWORD)(dwFlags))

#define StatsUnitFreeStats(hUnit) \
	D2CommonOrdinal10527((DWORD)(hUnit))

#define StatsSetListEndFrameSecond(ptStatsList, dwValue) \
	D2CommonOrdinal10528((DWORD)(ptStatsList), (DWORD)(dwValue))

#define StatsGetGlobalListEndFrame(ptStatsList) \
	D2CommonOrdinal10529((DWORD)(ptStatsList))

#define StatsTestHasOverlay(hUnit) \
	((BOOL)D2CommonOrdinal10530((DWORD)(hUnit)))

#define StatsListSetValuePacked(ptStatsList, eStat, nLow, nHigh) \
	D2CommonOrdinal10531((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nLow), (DWORD)(nHigh))

#define StatsListGetValueB(ptStatsList, nStat) \
	D2CommonOrdinal10532((DWORD)(ptStatsList), (DWORD)(nStat))

#define StatsUnitClearHasOverlay(hUnit) \
	D2CommonOrdinal10533((DWORD)(hUnit))

#define StatsUnitSetHasOverlay(hUnit) \
	D2CommonOrdinal10534((DWORD)(hUnit))

#define StatsTestModifying(hUnit) \
	((BOOL)D2CommonOrdinal10535((DWORD)(hUnit)))

#define StatsUnitTestLightColor(hUnit) \
	((BOOL)D2CommonOrdinal10536((DWORD)(hUnit)))

#define StatsUnitTestToHitRaised(hUnit) \
	((BOOL)D2CommonOrdinal10537((DWORD)(hUnit)))

#define StatsUnitTestDamageRaised(hUnit) \
	((BOOL)D2CommonOrdinal10538((DWORD)(hUnit)))

#define StatsUnitTestArmorClassRaised(hUnit) \
	((BOOL)D2CommonOrdinal10539((DWORD)(hUnit)))

#define StatsUnitTestFireResistRaised(hUnit) \
	((BOOL)D2CommonOrdinal10540((DWORD)(hUnit)))

#define StatsUnitTestColdResistRaised(hUnit) \
	((BOOL)D2CommonOrdinal10541((DWORD)(hUnit)))

#define StatsUnitTestLightResistRaised(hUnit) \
	((BOOL)D2CommonOrdinal10542((DWORD)(hUnit)))

#define StatsUnitTestPoisonResistRaised(hUnit) \
	((BOOL)D2CommonOrdinal10543((DWORD)(hUnit)))

#define StatsUnitTestToHitLowered(hUnit) \
	((BOOL)D2CommonOrdinal10544((DWORD)(hUnit)))

#define StatsUnitTestDamageLowered(hUnit) \
	((BOOL)D2CommonOrdinal10545((DWORD)(hUnit)))

#define StatsUnitTestArmorClassLowered(hUnit) \
	((BOOL)D2CommonOrdinal10546((DWORD)(hUnit)))

#define StatsUnitTestFireResistLowered(hUnit) \
	((BOOL)D2CommonOrdinal10547((DWORD)(hUnit)))

#define StatsUnitTestColdResistLowered(hUnit) \
	((BOOL)D2CommonOrdinal10548((DWORD)(hUnit)))

#define StatsUnitTestLightResistLowered(hUnit) \
	((BOOL)D2CommonOrdinal10549((DWORD)(hUnit)))

#define StatsUnitTestPoisonResistLowered(hUnit) \
	((BOOL)D2CommonOrdinal10550((DWORD)(hUnit)))

#define StatsUnitTestMatchState(hUnit) \
	((BOOL)D2CommonOrdinal10551((DWORD)(hUnit)))

#define StatsUnitTestOwnedState(hUnit) \
	((BOOL)D2CommonOrdinal10552((DWORD)(hUnit)))

#define StatsTestStateOwned(nShift) \
	((BOOL)D2CommonOrdinal10553((DWORD)(nShift)))

#define StatsUnitTestStateKept(hUnit, nShift) \
	((BOOL)D2CommonOrdinal10554((DWORD)(hUnit), (DWORD)(nShift)))

#define StatsUnitTestStateGroupA(hUnit) \
	((BOOL)D2CommonOrdinal10555((DWORD)(hUnit)))

#define StatsTestStateGroupA(nShift) \
	((BOOL)D2CommonOrdinal10556((DWORD)(nShift)))

#define StatsUnitTestStateGroupB(hUnit) \
	((BOOL)D2CommonOrdinal10557((DWORD)(hUnit)))

#define StatsTestStateGroupB(nShift) \
	((BOOL)D2CommonOrdinal10558((DWORD)(nShift)))

#define StatsUnitTestRegenBaseOnly(hUnit) \
	((BOOL)D2CommonOrdinal10559((DWORD)(hUnit)))

#define StatsUnitTestStateGroupC(hUnit) \
	((BOOL)D2CommonOrdinal10560((DWORD)(hUnit)))

#define StatsUnitTestNoColors(hUnit) \
	((BOOL)D2CommonOrdinal10561((DWORD)(hUnit)))

#define StatsUnitGetAlignment(hUnit) \
	D2CommonOrdinal10562((DWORD)(hUnit))

#define StatsUnitsTestSameAlignment(hUnitA, hUnitB) \
	((BOOL)D2CommonOrdinal10563((DWORD)(hUnitA), (DWORD)(hUnitB)))

#define StatsUnitCalcMaxHp(hUnit) \
	((int)D2CommonOrdinal10564((DWORD)(hUnit)))

#define StatsUnitCalcMaxMana(hUnit) \
	((int)D2CommonOrdinal10565((DWORD)(hUnit)))

#define StatsUnitCalcMaxStamina(hUnit) \
	((int)D2CommonOrdinal10566((DWORD)(hUnit)))

#define StatsUnitCalcMaxDurability(hUnit) \
	((int)D2CommonOrdinal10567((DWORD)(hUnit)))

#define StatsUnitCalcMaxDamage(hUnit, fSecond) \
	((int)D2CommonOrdinal10568((DWORD)(hUnit), (DWORD)(fSecond)))

#define StatsUnitCalcMinDamage(hUnit, fSecond) \
	((int)D2CommonOrdinal10569((DWORD)(hUnit), (DWORD)(fSecond)))

#define StatsUnitCalcArmorClass(hUnit) \
	((int)D2CommonOrdinal10572((DWORD)(hUnit)))

#define ExcelReadRecords(file, ptDataTable, pRecords, nMemHgt, nMemSpan)             \
	FogOrdinal10207((DWORD)(file), (DWORD)(ptDataTable), (DWORD)(pRecords), (DWORD)(nMemHgt), \
		(DWORD)(nMemSpan))

#define ExcelOpen(pBuffer, nSize) \
	FogOrdinal10208((DWORD)(pBuffer), (DWORD)(nSize))

#define ExcelClose(ptFile) \
	FogOrdinal10209((DWORD)(ptFile))

#define ExcelGetRowCount(ptFile) \
	FogOrdinal10210((DWORD)(ptFile))

#define DataTblsFreeAll() \
	D2CommonOrdinal10575()

#define DataTblsLoadAll(hArchive, dwLoadFiles, dwLoadSubFiles) \
	D2CommonOrdinal10576((DWORD)(hArchive), (DWORD)(dwLoadFiles), (DWORD)(dwLoadSubFiles))

#define DataTblsLoadExcelFile(a0, a1, a2, a3) \
	D2CommonOrdinal10577((DWORD)(a0), (DWORD)(a1), (DWORD)(a2), (DWORD)(a3))

#define D2CommonDataTblsAllocAndTokenize(pDescriptors, pBuffer, nSize, pnRows, nStride)                     \
	((void *)D2CommonOrdinal10578((DWORD)(pDescriptors), (DWORD)(pBuffer), (DWORD)(nSize), (DWORD)(pnRows), \
		(DWORD)(nStride)))

#define D2CommonDataTblsFreeBlock(p) \
	D2CommonOrdinal10579((DWORD)(p))

#define D2CommonDataTblsNothing(dwUnused1, dwUnused2, dwUnused3, dwUnused4) \
	D2CommonOrdinal10558Old106((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3), (DWORD)(dwUnused4))

#define DataTblsGetCharStats(nClass) \
	D2CommonOrdinal10581((DWORD)(nClass))

#define MonsterTblsGetStats(nClass) \
	D2CommonOrdinal10582((DWORD)(nClass))

#define MissileTblsGetMissile(eMissile) \
	D2CommonOrdinal10589((DWORD)(eMissile))

#define MissileTblsGetVel(eMissile) \
	((int)D2CommonOrdinal10590((DWORD)(eMissile)))

#define OverlayTblsGetOverlay(eOverlay) \
	D2CommonOrdinal10591((DWORD)(eOverlay))

#define MonsterTblsGetRun(nClass, pnRunCount, pnRunIndex) \
	((BOOL)D2CommonOrdinal10592((DWORD)(nClass), (DWORD)(pnRunCount), (DWORD)(pnRunIndex)))

#define DataTblsGetCharStatsTxt() \
	D2CommonOrdinal10593()

#define DataTblsGetSkill(nSkill) \
	D2CommonOrdinal10594((DWORD)(nSkill))

#define DataTblsGetSkillCount() \
	((int)D2CommonOrdinal10595())

#define D2CommonArenaGetZero() \
	D2CommonOrdinal10568Old106()

#define ItemTblsGetItemStatsDesc() \
	((void *)D2CommonOrdinal10599())

#define ItemTblsGetItemStats(nIndex) \
	D2CommonOrdinal10600((DWORD)(nIndex))

#define ItemTblsFindItemByCode(dwCode, pnIndex) \
	D2CommonOrdinal10601((DWORD)(dwCode), (DWORD)(pnIndex))

#define ItemTblsFindItemIndexByCode(dwCode) \
	((int)D2CommonOrdinal10602((DWORD)(dwCode)))

#define ItemTblsGetMagicAffixDesc() \
	((void *)D2CommonOrdinal10603())

#define ItemTblsGetMagicAffix(nIndex) \
	D2CommonOrdinal10604((DWORD)(nIndex))

#define ItemTblsGetRareAffixDesc() \
	((void *)D2CommonOrdinal10605())

#define ItemTblsGetRareAffix(nIndex) \
	D2CommonOrdinal10606((DWORD)(nIndex))

#define ItemTblsGetUniqueItemDesc() \
	((void *)D2CommonOrdinal10607())

#define ItemTblsGetUniqueItem(nIndex) \
	D2CommonOrdinal10608((DWORD)(nIndex))

#define ItemTblsGetSetItemDesc() \
	((void *)D2CommonOrdinal10609())

#define ItemTblsGetSetItem(nIndex) \
	D2CommonOrdinal10610((DWORD)(nIndex))

#define ItemTblsGetQualityItemDesc() \
	((void *)D2CommonOrdinal10611())

#define ItemTblsGetQualityItem(nIndex) \
	D2CommonOrdinal10612((DWORD)(nIndex))

#define ItemTblsGetLowQualityItemDesc() \
	((void *)D2CommonOrdinal10613())

#define ItemTblsGetLowQualityItem(nIndex) \
	D2CommonOrdinal10614((DWORD)(nIndex))

#define ItemTblsGetGemDesc() \
	((void *)D2CommonOrdinal10615())

#define ItemTblsGetGem(nIndex) \
	D2CommonOrdinal10616((DWORD)(nIndex))

#define ItemTblsGetBookDesc() \
	((void *)D2CommonOrdinal10617())

#define ItemTblsGetBook(nIndex) \
	D2CommonOrdinal10618((DWORD)(nIndex))

#define ItemTblsGetItemRatioDesc() \
	((void *)D2CommonOrdinal10622())

#define ItemTblsGetItemRatio(dwItemClassIndex, nDifficulty, wVersion) \
	D2CommonOrdinal10623((DWORD)(dwItemClassIndex), (BYTE)(nDifficulty), (WORD)(wVersion))

#define ObjTblsGetShrine(nIndex) \
	D2CommonOrdinal10624((DWORD)(nIndex))

#define ObjTblsGetShrineCount() \
	((int)D2CommonOrdinal10625())

#define ObjTblsGetObject(nIndex) \
	D2CommonOrdinal10626((DWORD)(nIndex))

#define ObjTblsGetObjGroup(nIndex) \
	D2CommonOrdinal10627((DWORD)(nIndex))

#define DataTblsGetExperience(nClass, nLevel) \
	D2CommonOrdinal10628((DWORD)(nClass), (DWORD)(nLevel))

#define DataTblsGetMaxLevel(nClass) \
	((int)D2CommonOrdinal10629((DWORD)(nClass)))

#define DataTblsGetLevelFromExperience(nClass, dwExperience) \
	((int)D2CommonOrdinal10630((DWORD)(nClass), (DWORD)(dwExperience)))

#define LvlTblsGetLevelData(eLevelID) \
	D2CommonOrdinal10631((DWORD)(eLevelID))

#define LvlTblsGetRain(eLevelID) \
	((BYTE)D2CommonOrdinal10632((DWORD)(eLevelID)))

#define LvlTblsGetMud(eLevelID) \
	((BYTE)D2CommonOrdinal10633((DWORD)(eLevelID)))

#define LvlTblsGetNoPer(eLevelID) \
	((BYTE)D2CommonOrdinal10634((DWORD)(eLevelID)))

#define InvTblsGetInvRect(nIndex, ptRect) \
	D2CommonOrdinal10635((DWORD)(nIndex), (DWORD)(gnResolution), (DWORD)(ptRect))

#define InvTblsGetGrid(nIndex, ptGrid) \
	D2CommonOrdinal10636((DWORD)(nIndex), (DWORD)(gnResolution), (DWORD)(ptGrid))

#define InvTblsGetBodyLoc(nIndex, ptBodyLoc, nLoc) \
	D2CommonOrdinal10637((DWORD)(nIndex), (DWORD)(gnResolution), (DWORD)(ptBodyLoc), (DWORD)(nLoc))

#define BeltTblsGetBelt(nIndex, ptBelt) \
	D2CommonOrdinal10638((DWORD)(nIndex), (DWORD)(gnResolution), (DWORD)(ptBelt))

#define BeltTblsGetBox(nIndex, ptBox, nBox) \
	D2CommonOrdinal10639((DWORD)(nIndex), (DWORD)(gnResolution), (DWORD)(ptBox), (DWORD)(nBox))

#define AnimTblsSetUnitAnimSpeed(hUnit, dwSpeed) \
	D2CommonOrdinal10640((DWORD)(hUnit), (DWORD)(dwSpeed))

#define AnimTblsGetAnimInfo(pszName, pdwFrames, pdwSpeed, pdwFirstFrame) \
	D2CommonOrdinal10641((DWORD)(pszName), (DWORD)(pdwFrames), (DWORD)(pdwSpeed), (DWORD)(pdwFirstFrame))

#define MonsterTblsSetVelocity(nClass, nVelocity) \
	D2CommonOrdinal10642((DWORD)(nClass), (DWORD)(nVelocity))

#define TokTblsGetPlayerDesc() \
	((void *)D2CommonOrdinal10643())

#define TokTblsGetMonsterDesc() \
	((void *)D2CommonOrdinal10644())

#define TokTblsGetObjectDesc() \
	((void *)D2CommonOrdinal10645())

#define TokTblsGetPlayerToken(nIndex, nType) \
	D2CommonOrdinal10646((DWORD)(nIndex), (DWORD)(nType))

#define TokTblsGetMonsterToken(nIndex, nType) \
	D2CommonOrdinal10647((DWORD)(nIndex), (DWORD)(nType))

#define TokTblsGetObjectToken(nIndex, nType) \
	D2CommonOrdinal10648((DWORD)(nIndex), (DWORD)(nType))

#define TokTblsGetComponent(eComponent) \
	D2CommonOrdinal10649((DWORD)(eComponent))

#define TokTblsGetArmor(nIndex) \
	D2CommonOrdinal10650((DWORD)(nIndex))

#define MonsterTblsGetRandomUniqueTitle(hUnit) \
	((WORD *)D2CommonOrdinal10651((DWORD)(hUnit)))

#define MonsterTblsGetRandomUniquePrefix(hUnit) \
	((WORD *)D2CommonOrdinal10652((DWORD)(hUnit)))

#define MonsterTblsRollUniqueSuffix(hUnit) \
	((WORD *)D2CommonOrdinal10653((DWORD)(hUnit)))

#define MonsterTblsRollUniqueAppellation(hUnit) \
	((WORD *)D2CommonOrdinal10654((DWORD)(hUnit)))

#define MonsterTblsGetTreasureClassDesc() \
	((void *)D2CommonOrdinal10656())

#define MonsterTblsGetTreasureClass(nIndex) \
	D2CommonOrdinal10657((DWORD)(nIndex))

#define MonsterTblsGetMonItemPercentDesc() \
	((void *)D2CommonOrdinal10662())

#define MonsterTblsGetMonItemPercent(nIndex) \
	D2CommonOrdinal10663((DWORD)(nIndex))

#define ArenaGetCharTemplateCount() \
	((int)D2CommonOrdinal10664())

#define ArenaGetCharTemplate(nTemplate, nLevel) \
	D2CommonOrdinal10665((DWORD)(nTemplate), (DWORD)(nLevel))

#define ArenaGetCharTemplateClass(nTemplate, nLevel) \
	((int)D2CommonOrdinal10666((DWORD)(nTemplate), (DWORD)(nLevel)))

#define TransformTblsWarnStub(dwUnused1, dwUnused2) \
	D2CommonOrdinal10667((DWORD)(dwUnused1), (DWORD)(dwUnused2))

#define MonsterTblsGetSuperUnique(nIndex) \
	D2CommonOrdinal10668((DWORD)(nIndex))

#define MonsterTblsTestSecondIsSel(hMonster) \
	((BOOL)D2CommonOrdinal10669((DWORD)(hMonster)))

#define MonsterTblsTestNeverSel(hMonster) \
	((BOOL)D2CommonOrdinal10670((DWORD)(hMonster)))

#define ItemTblsGetGambleItems() \
	((int *)D2CommonOrdinal10671())

#define OverlayTblsGetFrames(eOverlay) \
	((int)D2CommonOrdinal10674((DWORD)(eOverlay)))

#define OverlayTblsGetPreDraw(eOverlay) \
	((int)D2CommonOrdinal10675((DWORD)(eOverlay)))

#define OverlayTblsGetXoffset(eOverlay) \
	((int)D2CommonOrdinal10676((DWORD)(eOverlay)))

#define OverlayTblsGetYoffset(eOverlay) \
	((int)D2CommonOrdinal10677((DWORD)(eOverlay)))

#define OverlayTblsGetTrans(eOverlay) \
	((int)D2CommonOrdinal10678((DWORD)(eOverlay)))

#define OverlayTblsGetLight(eOverlay, pnInitRadius, pnRadius, pbRed, pbGreen, pbBlue)                \
	((BOOL)D2CommonOrdinal10679((DWORD)(eOverlay), (DWORD)(pnInitRadius), (DWORD)(pnRadius), (DWORD)(pbRed), \
		(DWORD)(pbGreen), (DWORD)(pbBlue)))

#define OverlayTblsGet1ofN(eOverlay) \
	((int)D2CommonOrdinal10680((DWORD)(eOverlay)))

#define OverlayTblsGetDir(eOverlay) \
	((int)D2CommonOrdinal10681((DWORD)(eOverlay)))

#define OverlayTblsGetAnimSequence(hUnit) \
	D2CommonOrdinal10682((DWORD)(hUnit))

#define SequenceGetLengthFixed(hUnit) \
	D2CommonOrdinal10683((DWORD)(hUnit))

#define SequenceGetFrameCount(hUnit) \
	D2CommonOrdinal10684((DWORD)(hUnit))

#define TokTblsGetFrameData(pBase, nFrame, nFrame2, ppDataPtr, pdwRate, pdwField08, pdwClass) \
	D2CommonOrdinal10685((DWORD)(pBase), (DWORD)(nFrame), (DWORD)(nFrame2), (DWORD)(ppDataPtr), (DWORD)(pdwRate), (DWORD)(pdwField08), (DWORD)(pdwClass))

#define TokTblsGetFrameClass(pBase, nFrame, pdwClass) \
	D2CommonOrdinal10686((DWORD)(pBase), (DWORD)(nFrame), (DWORD)(pdwClass))

#define ITEMSCreateItemData(dwPool, hItem) \
	D2CommonOrdinal10687((DWORD)(dwPool), (DWORD)(hItem))

#define ITEMSFreeItemData(dwPool, hItem) \
	D2CommonOrdinal10688((DWORD)(dwPool), (DWORD)(hItem))

#define D2CommonITEMSGetCategory(hItem) \
	((BYTE)D2CommonOrdinal10689((DWORD)(hItem)))

#define ITEMSSetCategory(hItem, bCategory) \
	D2CommonOrdinal10690((DWORD)(hItem), (BYTE)(bCategory))

#define ITEMSGetItemSeed(hItem) \
	((void *)D2CommonOrdinal10691((DWORD)(hItem)))

#define ITEMSAdvanceItemSeed(hItem) \
	D2CommonOrdinal10692((DWORD)(hItem))

#define ITEMSGetItemSeedValue(hItem) \
	D2CommonOrdinal10693((DWORD)(hItem))

#define ITEMSSetItemSeedValue(hItem, dwSeedValue) \
	D2CommonOrdinal10694((DWORD)(hItem), (DWORD)(dwSeedValue))

#define D2CommonITEMSDataGetModType(hItem) \
	D2CommonOrdinal10695((DWORD)(hItem))

#define ITEMSDataSetModType(hItem, dwValue) \
	D2CommonOrdinal10696((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetMagicPrefixAt(hItem, nIndex) \
	D2CommonOrdinal10699((DWORD)(hItem), (DWORD)(nIndex))

#define ITEMSDataSetMagicPrefixAt(hItem, dwValue, nIndex) \
	D2CommonOrdinal10700((DWORD)(hItem), (DWORD)(dwValue), (DWORD)(nIndex))

#define ITEMSDataGetMagicSuffixAt(hItem, nIndex) \
	D2CommonOrdinal10701((DWORD)(hItem), (DWORD)(nIndex))

#define ITEMSDataSetMagicSuffixAt(hItem, dwValue, nIndex) \
	D2CommonOrdinal10702((DWORD)(hItem), (DWORD)(dwValue), (DWORD)(nIndex))

#define ITEMSDataGetRarePrefix(hItem) \
	D2CommonOrdinal10703((DWORD)(hItem))

#define ITEMSDataSetRarePrefix(hItem, dwValue) \
	D2CommonOrdinal10704((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetRareSuffix(hItem) \
	D2CommonOrdinal10705((DWORD)(hItem))

#define ITEMSDataSetRareSuffix(hItem, dwValue) \
	D2CommonOrdinal10706((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataTestFlagsDebug(hItem, dwMask) \
	D2CommonOrdinal10707((DWORD)(hItem), (DWORD)(dwMask), (DWORD)__LINE__, (DWORD)D2_THIS_FILE)

#define ITEMSDataSetFlags(hItem, dwMask, fSet) \
	D2CommonOrdinal10708((DWORD)(hItem), (DWORD)(dwMask), (DWORD)(fSet))

#define ITEMSDataGetFlags(hItem) \
	D2CommonOrdinal10709((DWORD)(hItem))

#define ITEMSDataTestCmdFlags(hItem, dwMask) \
	D2CommonOrdinal10710((DWORD)(hItem), (DWORD)(dwMask))

#define ITEMSDataSetCmdFlags(hItem, dwMask, fSet) \
	D2CommonOrdinal10711((DWORD)(hItem), (DWORD)(dwMask), (DWORD)(fSet))

#define ITEMSDataGetCmdFlags(hItem) \
	D2CommonOrdinal10712((DWORD)(hItem))

#define ITEMSDataSetMagicPrefix(hItem, dwValue) \
	D2CommonOrdinal10713((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetMagicPrefix(hItem) \
	D2CommonOrdinal10714((DWORD)(hItem))

#define ITEMSDataSetMagicSuffix(hItem, dwValue) \
	D2CommonOrdinal10715((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetMagicSuffix(hItem) \
	D2CommonOrdinal10716((DWORD)(hItem))

#define ITEMSGetLevelId(hItem) \
	D2CommonOrdinal10717((DWORD)(hItem))

#define ITEMSSetLevelId(hItem, nLevelId) \
	D2CommonOrdinal10718((DWORD)(hItem), (DWORD)(nLevelId))

#define D2CommonITEMSDataGetPage(hItem) \
	((BYTE)D2CommonOrdinal10719((DWORD)(hItem)))

#define ITEMSDataSetPage(hItem, bValue) \
	D2CommonOrdinal10720((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSDataGetSwapPage(hItem) \
	((BYTE)D2CommonOrdinal10721((DWORD)(hItem)))

#define ITEMSDataSetSwapPage(hItem, bValue) \
	D2CommonOrdinal10722((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSGetNameBuffer(hItem) \
	((char *)D2CommonOrdinal10723((DWORD)(hItem)))

#define ITEMSSetNameBuffer(hItem, pszSrc) \
	D2CommonOrdinal10724((DWORD)(hItem), (DWORD)(pszSrc))

#define ITEMSDataGetEarLevel(hItem) \
	((BYTE)D2CommonOrdinal10725((DWORD)(hItem)))

#define ITEMSDataSetEarLevel(hItem, bValue) \
	D2CommonOrdinal10726((DWORD)(hItem), (BYTE)(bValue))

#define ITEMSDataGetGfxIndex(hItem) \
	((BYTE)D2CommonOrdinal10727((DWORD)(hItem)))

#define ITEMSDataSetGfxIndex(hItem, bValue) \
	D2CommonOrdinal10728((DWORD)(hItem), (DWORD)(bValue))

#define D2CommonITEMSIsWeapon(hItem) \
	D2CommonITEMSIsA((hItem), 45)

#define D2CommonITEMSIsWeaponNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10688Old106((DWORD)(dwItemClassIndex))

#define D2CommonITEMSDataGetUniqueOrSetRow(hItem) \
	D2CommonOrdinal10732((DWORD)(hItem))

#define ITEMSDataSetUniqueOrSetRow(hItem, dwValue) \
	D2CommonOrdinal10733((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataSetOwnerId(hItem, dwValue) \
	D2CommonOrdinal10734((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetOwnerId(hItem) \
	D2CommonOrdinal10735((DWORD)(hItem))

#define D2CommonITEMSIsArmor(hItem) \
	D2CommonITEMSIsA((hItem), 50)

#define D2CommonITEMSIsArmorNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10784((DWORD)(dwItemClassIndex))

#define ITEMSTestHasBodyLoc(hItem) \
	D2CommonOrdinal10736((DWORD)(hItem))

#define D2CommonITEMSIsMiscellaneousNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10872((DWORD)(dwItemClassIndex))

#define D2CommonITEMSIsMiscellaneous(hItem) \
	D2CommonOrdinal10816((DWORD)(hItem))

#define D2CommonITEMSGetZeroA(dwUnused1) \
	D2CommonOrdinal10820((DWORD)(dwUnused1))

#define D2CommonITEMSGetZeroB(dwUnused1) \
	D2CommonOrdinal10699Old106((DWORD)(dwUnused1))

#define D2CommonITEMSGetConstantFive(dwUnused1) \
	D2CommonOrdinal10700Old106((DWORD)(dwUnused1))

#define ITEMSTestSellable(hItem) \
	((BOOL)D2CommonOrdinal10740((DWORD)(hItem)))

#define ITEMSGetTypeWClass(hItem) \
	D2CommonOrdinal10744((DWORD)(hItem))

#define ITEMSGetTypeTwoHandedWClass(hItem) \
	D2CommonOrdinal10745((DWORD)(hItem))

#define ITEMSGetTypeCode(hItem) \
	D2CommonOrdinal10746((DWORD)(hItem))

#define ITEMSGetTypeAlternateGfxOrCode(hItem) \
	D2CommonOrdinal10747((DWORD)(hItem))

#define D2CommonITEMSGetTypeComponent(hItem) \
	((BYTE)D2CommonOrdinal10748((DWORD)(hItem)))

#define D2CommonITEMSGetTypeInvWidthHeight(hItem, pbInvWidth, pbInvHeight, pszFile, nLine) \
	D2CommonOrdinal10749((DWORD)(hItem), (DWORD)(pbInvWidth), (DWORD)(pbInvHeight), (DWORD)(pszFile), (DWORD)(nLine))

#define ITEMSGetTypeBodyLocs(hItem, pbBodyLoc1, pbBodyLoc2) \
	D2CommonOrdinal10750((DWORD)(hItem), (DWORD)(pbBodyLoc1), (DWORD)(pbBodyLoc2))

#define D2CommonITEMSGetType(hItem) \
	D2CommonOrdinal10751((DWORD)(hItem))

#define ITEMSGetTypeNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10752((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeLevel(hItem) \
	((BYTE)D2CommonOrdinal10753((DWORD)(hItem)))

#define ITEMSMaskFlags(dwFlagsA, dwFlagsB) \
	D2CommonOrdinal10754((DWORD)(dwFlagsA), (DWORD)(dwFlagsB))

#define ITEMSSetOrClearFlags(pdwFlags, dwMask, fSet) \
	D2CommonOrdinal10755((DWORD)(pdwFlags), (DWORD)(dwMask), (DWORD)(fSet))

#define D2CommonITEMSTestFitsInventorySpace(hItem, hOwner, pnFitsWidth, pnFitsHeight, pnFitsCount)        \
	D2CommonOrdinal10756((DWORD)(hItem), (DWORD)(hOwner), 0, (DWORD)(pnFitsWidth), (DWORD)(pnFitsHeight), \
		(DWORD)(pnFitsCount))
#define D2CommonITEMSTestFitsInventorySpace2(hItem, hOwner, dwArg, pnFitsWidth, pnFitsHeight, pnFitsCount) \
	D2CommonOrdinal10756((DWORD)(hItem), (DWORD)(hOwner), (DWORD)(dwArg), (DWORD)(pnFitsWidth),            \
		(DWORD)(pnFitsHeight), (DWORD)(pnFitsCount))

#define ITEMSGetRequiredLevel(hItem, hUnit) \
	((int)D2CommonOrdinal10757((DWORD)(hItem), (DWORD)(hUnit)))

#define D2CommonITEMSTestTypeBodyLocEqual(hItem, dwValue) \
	D2CommonOrdinal10758((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSGetTypeThrowable(hItem) \
	D2CommonOrdinal10759((DWORD)(hItem))

#define ITEMSGetTypeMissileType(hUnit) \
	D2CommonOrdinal10760((DWORD)(hUnit))

#define ITEMSGetTypeRangeAdder(hUnit) \
	((BYTE)D2CommonOrdinal10761((DWORD)(hUnit)))

#define ITEMSGetTypeThrowableNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10762((DWORD)(dwItemClassIndex))

#define ITEMSTestTypeWClassEqualNoCheck(dwItemClassIndex, dwValue) \
	D2CommonOrdinal10763((DWORD)(dwItemClassIndex), (DWORD)(dwValue))

#define ITEMSTestTypeWClassEqual(hItem, dwValue) \
	D2CommonOrdinal10764((DWORD)(hItem), (DWORD)(dwValue))

#define D2CommonITEMSGetTypeQuivered(hItem) \
	ITEMSGetQuiver(hItem)

#define D2CommonITEMSGetTypeQuiveredNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10837((DWORD)(dwItemClassIndex))

#define D2CommonITEMSGetTypeTwoHanded(hItem) \
	D2CommonOrdinal10765((DWORD)(hItem))

#define ITEMSGetTypeTwoHandedNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10766((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeStackable(hItem) \
	D2CommonOrdinal10767((DWORD)(hItem))

#define D2CommonITEMSGetTypeBelt(hItem) \
	D2CommonOrdinal10768((DWORD)(hItem))

#define D2CommonITEMSTestTypeGroupMatch(hItem1, hItem2) \
	D2CommonOrdinal10769((DWORD)(hItem1), (DWORD)(hItem2))

#define ITEMSTestAutobeltOrFits(ptInventory, hItem) \
	D2CommonOrdinal10770((DWORD)(ptInventory), (DWORD)(hItem))

#define ITEMSGetTypeUseable(hItem) \
	D2CommonOrdinal10771((DWORD)(hItem))

#define ITEMSGetTypeUnique(hItem) \
	D2CommonOrdinal10772((DWORD)(hItem))

#define ITEMSGetTypeQuest(hItem) \
	D2CommonOrdinal10773((DWORD)(hItem))

#define ITEMSTestTypeSellableNoCheck(dwItemClassIndex) \
	((BOOL)D2CommonOrdinal10774((DWORD)(dwItemClassIndex)))

#define ITEMSGetPrice(hItem, nDifficulty, dwQuestArg, nVendor, nMode, nPlayerLevel) \
	D2CommonOrdinal10775((DWORD)(hItem), (DWORD)(nDifficulty), (DWORD)(dwQuestArg), (DWORD)(nVendor), (DWORD)(nMode), (DWORD)(nPlayerLevel))

#define ITEMSCountUnidentified(hUnit) \
	D2CommonOrdinal10776((DWORD)(hUnit))

#define ITEMSTestRepairable(hItem) \
	D2CommonOrdinal10777((DWORD)(hItem))

#define ITEMSTestTypeIdentifiable(eType) \
	D2CommonOrdinal10778((DWORD)(eType))

#define ITEMSGetTranslateTblFirst(eType) \
	D2CommonOrdinal10779((DWORD)(eType))

#define ITEMSGetTypeMaxStackNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10794((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeMaxStack(hItem) \
	D2CommonOrdinal10795((DWORD)(hItem))

#define ITEMSGetTypeMinStackNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10796((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeMinStack(hItem) \
	D2CommonOrdinal10797((DWORD)(hItem))

#define ITEMSTestTypeBitfieldFourthBit(hItem) \
	D2CommonOrdinal10800((DWORD)(hItem))

#define ITEMSTestTypeBitfieldThirdBit(dwItemClassIndex) \
	D2CommonOrdinal10801((DWORD)(dwItemClassIndex))

#define ITEMSTestTypeBitfieldSecondBit(dwItemClassIndex) \
	D2CommonOrdinal10802((DWORD)(dwItemClassIndex))

#define ITEMSTestTypeBitfieldFirstBit(dwItemClassIndex) \
	D2CommonOrdinal10803((DWORD)(dwItemClassIndex))

#define ITEMSGetSpellIcon(hItem) \
	((BYTE)D2CommonOrdinal10804((DWORD)(hItem)))

#define ITEMSGetTypeDurWarning(hItem) \
	((BYTE)D2CommonOrdinal10805((DWORD)(hItem)))

#define ITEMSGetTypeQntWarning(hItem) \
	((BYTE)D2CommonOrdinal10806((DWORD)(hItem)))

#define ITEMSGetTypeStrBonus(hItem) \
	D2CommonOrdinal10807((DWORD)(hItem))

#define ITEMSGetTypeDexBonus(hItem) \
	D2CommonOrdinal10808((DWORD)(hItem))

#define ITEMSGetTypeHasInvNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10809((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeHasInv(hItem) \
	D2CommonOrdinal10810((DWORD)(hItem))

#define ITEMSTestTypeHasDurability(hItem) \
	((BOOL)D2CommonOrdinal10811((DWORD)(hItem)))

#define ITEMSTestKeepsRolledQuality(hItem) \
	D2CommonOrdinal10812((DWORD)(hItem))

#define ITEMSGetTypeGemSocketsNoCheck(dwItemClassIndex) \
	((BYTE)D2CommonOrdinal10814((DWORD)(dwItemClassIndex)))

#define ITEMSGetTypeGemSockets(hItem) \
	((BYTE)D2CommonOrdinal10815((DWORD)(hItem)))

#define ITEMSGetWClassIndex(hItem) \
	((WORD)D2CommonOrdinal10823((DWORD)(hItem)))

#define ITEMSTestTypeTransmogrifyNoCheck(dwItemClassIndex) \
	((BOOL)D2CommonOrdinal10824((DWORD)(dwItemClassIndex)))

#define ITEMSTestTypeTransmogrify(hItem) \
	((BOOL)D2CommonOrdinal10825((DWORD)(hItem)))

#define ITEMSTestModTypeMagicOrAbove(hItem) \
	((BOOL)D2CommonOrdinal10826((DWORD)(hItem)))

#define ITEMSGetTypeHitClass(hItem) \
	((BYTE)D2CommonOrdinal10827((DWORD)(hItem)))

#define D2CommonITEMSTestOneOrTwoHanded(hPlayer, hItem) \
	((BOOL)D2CommonOrdinal10828((DWORD)(hPlayer), (DWORD)(hItem)))

#define ITEMSGetColorTransform(hUnit, hItem, pbTransform, fInventory)           \
	((BYTE *)D2CommonOrdinal10829((DWORD)(hUnit), (DWORD)(hItem), (DWORD)(pbTransform), \
		(DWORD)(fInventory)))

#define ITEMSTestModifiable(hItem) \
	((BOOL)D2CommonOrdinal10830((DWORD)(hItem)))

#define D2CommonITEMSGetWeaponGroupEnum(hItem) \
	((BYTE)D2CommonOrdinal10767Old106((DWORD)(hItem)))

#define ITEMSTestCanStack(hItem1, hItem2) \
	((BOOL)D2CommonOrdinal10833((DWORD)(hItem1), (DWORD)(hItem2)))

#define ITEMSValidateQuantity(hUnit) \
	((BOOL)D2CommonOrdinal10834((DWORD)(hUnit)))

#define ITEMSTestSetComplete(hUnit, hItem) \
	((BOOL)D2CommonOrdinal10835((DWORD)(hUnit), (DWORD)(hItem)))

#define D2CommonITEMSTestEffectsActive(hItem) \
	((BOOL)D2CommonOrdinal10839((DWORD)(hItem)))

#define ITEMSScaleValueByPlayerClass(hUnit, dwValue) \
	D2CommonOrdinal10841((DWORD)(hUnit), (DWORD)(dwValue))

#define ITEMSScaleValueByPlayerClassAlt(hUnit, dwValue) \
	D2CommonOrdinal10842((DWORD)(hUnit), (DWORD)(dwValue))

#define LoggingUnpackDword(nPacked, pdwLow, pnHigh) \
	D2CommonOrdinal10844((DWORD)(nPacked), (DWORD)(pdwLow), (DWORD)(pnHigh))

#define ITEMSDataGetPreviousPage(hItem) \
	((BYTE)D2CommonOrdinal10853((DWORD)(hItem)))

#define ITEMSDataSetPreviousPage(hItem, bValue) \
	D2CommonOrdinal10854((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSModsApply(eMods, hUnit, hItem, pMods, nType, fRemove) \
	D2CommonOrdinal10855((DWORD)(eMods), (DWORD)(hUnit), (DWORD)(hItem), (DWORD)(pMods), (DWORD)(nType), (DWORD)(fRemove))

#define ITEMSModsApplySetProperties(hOwner, hItem, ptSetMods)                               \
	((void(__stdcall *)(DWORD, DWORD, DWORD))D2CommonOrdinal10856)((DWORD)(hOwner), (DWORD)(hItem), \
		(DWORD)(ptSetMods))

#define ITEMSModsGetStatId(nOffset) \
	((int)D2CommonOrdinal10858((DWORD)(nOffset)))

#define ITEMSModsTestMagicFits(dwItem, ptRec) \
	((BOOL)D2CommonOrdinal10859((DWORD)(dwItem), (DWORD)(ptRec)))

#define ITEMSModsTestRareFits(dwItem, ptRec) \
	((BOOL)D2CommonOrdinal10860((DWORD)(dwItem), (DWORD)(ptRec)))

#define ITEMSModsTestQualityFits(dwItem, ptRec) \
	((BOOL)D2CommonOrdinal10861((DWORD)(dwItem), (DWORD)(ptRec)))

#define ITEMSRollElixirKind(hItem) \
	D2CommonOrdinal10862((DWORD)(hItem))

#define ITEMSModsAddSkillStat(hOwner, hItem, a2, a3, nState, nFlag) \
	D2CommonOrdinal10863((DWORD)(hOwner), (DWORD)(hItem), (DWORD)(a2), (DWORD)(a3), (DWORD)(nState), (DWORD)(nFlag))

#define COMPOSITGetCofName(hUnit, nClass, nMode, eTOU, dwInventory, pszOut, pdwWeaponClass, fPath, \
	fResolve)                                                                                              \
	D2CommonOrdinal10884((DWORD)(hUnit), (DWORD)(nClass), (DWORD)(nMode), (DWORD)(eTOU),                   \
		(DWORD)(dwInventory), (DWORD)(pszOut), (DWORD)(pdwWeaponClass), (DWORD)(fPath), (DWORD)(fResolve))

#define COMPOSITGetCofNameForUnit(hUnit, dwCofNameOut, dwWeaponClassOut, dwFullPath, dwResolve, \
	dwInventory, dwMode)                                                                                \
	D2CommonOrdinal10885((DWORD)(hUnit), (DWORD)(dwCofNameOut), (DWORD)(dwWeaponClassOut),              \
		(DWORD)(dwFullPath), (DWORD)(dwResolve), (DWORD)(dwInventory), (DWORD)(dwMode))

#define COMPOSITGetWeaponClassIndex(dwCode) \
	D2CommonOrdinal10886((DWORD)(dwCode))

#define COMPOSITGetWeaponClass(hUnit, eTOU, nClass, nMode, dwInventory, pdwIndex) \
	D2CommonOrdinal10887((DWORD)(hUnit), (DWORD)(eTOU), (DWORD)(nClass), (DWORD)(nMode),  \
		(DWORD)(dwInventory), (DWORD)(pdwIndex))

#define D2CommonCOMPOSITGetUnitWeaponClass(hUnit, dwInventory, dwIndexOut, dwMode, dwTranslateMode) \
	((DWORD(__stdcall *)(void *, DWORD, DWORD, DWORD, DWORD))D2CommonOrdinal10888)((void *)(hUnit), \
		(DWORD)(dwInventory), (DWORD)(dwIndexOut), (DWORD)(dwMode), (DWORD)(dwTranslateMode))

#define D2CommonCOMPOSITTestSlotMember(nSlot) \
	((BOOL)D2CommonOrdinal10889((DWORD)(nSlot)))

#define COMPOSITIsRangedAttack(hUnit) \
	((BOOL)D2CommonOrdinal10890((DWORD)(hUnit)))

#define COMPOSITGetComponentByte(eComponent, pbRecord) \
	D2CommonOrdinal10891((DWORD)(eComponent), (DWORD)(pbRecord))

#define ChatNodeNew(pPool, pszInput, dwFrame) \
	D2CommonOrdinal10892((DWORD)(pPool), (DWORD)(pszInput), (DWORD)(dwFrame))

#define ChatNodeFree(pPool, hNode) \
	D2CommonOrdinal10893((DWORD)(pPool), (DWORD)(hNode))

#define ChatNodeGetDuration(hNode) \
	D2CommonOrdinal10194((DWORD)(hNode))

#define PathGetRawY(hNode) \
	D2CommonOrdinal10895((DWORD)(hNode))

#define ChatNodeCopyString(hNode, pszDst) \
	D2CommonOrdinal10896((DWORD)(hNode), (DWORD)(pszDst))

#define PathGetScreenY(hNode) \
	D2CommonOrdinal10897((DWORD)(hNode))

#define ChatNodeSetTextBox(hNode, dwValue) \
	D2CommonOrdinal10898((DWORD)(hNode), (DWORD)(dwValue))

#define ChatNodeGetMessageByte(hNode) \
	((BYTE)D2CommonOrdinal10899((DWORD)(hNode)))

#define WaypointSetChatNodeMessageByte(pRecord, bVal) \
	D2CommonOrdinal10900((DWORD)(pRecord), (DWORD)(bVal))

#define TextListNew(pPool) \
	D2CommonOrdinal10901((DWORD)(pPool))

#define TextListFree(ptList) \
	D2CommonOrdinal10902((DWORD)(ptList))

#define TextListInsert(ptList, wId, dwTag) \
	D2CommonOrdinal10903((DWORD)(ptList), (DWORD)(wId), (DWORD)(dwTag))

#define TextListRemoveById(ptList, wId) \
	D2CommonOrdinal10904((DWORD)(ptList), (DWORD)(wId))

#define TextListCountMenuLines(ptList) \
	D2CommonOrdinal10905((DWORD)(ptList))

#define TextListFindMenuLineId(ptList, nIndex) \
	((WORD)D2CommonOrdinal10906((DWORD)(ptList), (DWORD)(nIndex)))

#define TextListFindOpeningTextId(ptList, nIndex) \
	((WORD)D2CommonOrdinal10907((DWORD)(ptList), (DWORD)(nIndex)))

#define TextListFindFallbackTextId(ptList, nIndex) \
	((WORD)D2CommonOrdinal10908((DWORD)(ptList), (DWORD)(nIndex)))

#define TextListPack(pTextHead, pMsgList) \
	D2CommonOrdinal10909((DWORD)(pTextHead), (DWORD)(pMsgList))

#define TextListUnpack(pTextHead, pMsgList) \
	D2CommonOrdinal10910((DWORD)(pTextHead), (DWORD)(pMsgList))

#define TextListSort(pTextHead) \
	D2CommonOrdinal10911((DWORD)(pTextHead))

#define SeedInit(ptSeed) \
	D2CommonOrdinal10912((DWORD)(ptSeed))

#define SeedSet(ptSeed, dwSeed) \
	D2CommonOrdinal10913((DWORD)(ptSeed), (DWORD)(dwSeed))

#define SeedGetLow(ptSeed) \
	D2CommonOrdinal10914((DWORD)(ptSeed))

#define SeedGetHigh(ptSeed) \
	D2CommonOrdinal10915((DWORD)(ptSeed))

#define SeedNothing() \
	D2CommonOrdinal10139()

#define D2CommonSeedNext(ptSeed) \
	((D2THISCALL *)(ptSeed))->D2CommonOrdinal10917()

#define SeedRand(ptSeed, nMax) \
	D2CommonOrdinal10918((DWORD)(ptSeed), (DWORD)(nMax))

#define SeedBetween(ptSeed, nLowBound, nHighBound) \
	((int)D2CommonOrdinal10919((DWORD)(ptSeed), (DWORD)(nLowBound), (DWORD)(nHighBound)))

#define SeedInvent(nSalt) \
	D2CommonOrdinal10920((DWORD)(nSalt))

#define SeedSetState(ptSeed, dwLow, dwHigh) \
	D2CommonOrdinal10921((DWORD)(ptSeed), (DWORD)(dwLow), (DWORD)(dwHigh))

#define SeedGetState(ptSeed, pdwLow, pdwHigh) \
	D2CommonOrdinal10922((DWORD)(ptSeed), (DWORD)(pdwLow), (DWORD)(pdwHigh))

#define EnvTick(ptAct, ptRoom) \
	((BOOL)D2CommonOrdinal10923((DWORD)(ptAct), (DWORD)(ptRoom)))

#define EnvGetSun(ptAct, pfX, pfY, pfZ, pdwZero) \
	D2CommonOrdinal10925((DWORD)(ptAct), (DWORD)(pfX), (DWORD)(pfY), (DWORD)(pfZ), (DWORD)(pdwZero))

#define EnvGetIntensity(ptAct) \
	((int)D2CommonOrdinal10926((DWORD)(ptAct)))

#define EnvGetColor(ptAct, pbRed, pbGreen, pbBlue) \
	D2CommonOrdinal10927((DWORD)(ptAct), (DWORD)(pbRed), (DWORD)(pbGreen), (DWORD)(pbBlue))

#define EnvGetZeroField(ptAct) \
	D2CommonOrdinal10928((DWORD)(ptAct))

#define EnvNextCycle(ptAct, ptRoom) \
	D2CommonOrdinal10929((DWORD)(ptAct), (DWORD)(ptRoom))

#define EnvGetCycle(ptAct) \
	((int)D2CommonOrdinal10930((DWORD)(ptAct)))

#define EnvGetState(ptAct, pnCycle, pnAngle, pfAlt) \
	D2CommonOrdinal10931((DWORD)(ptAct), (DWORD)(pnCycle), (DWORD)(pnAngle), (DWORD)(pfAlt))

#define EnvSetCycle(ptAct, ptRoom, nIndex, nAngle, fAlt) \
	D2CommonOrdinal10932((DWORD)(ptAct), (DWORD)(ptRoom), (DWORD)(nIndex), (DWORD)(nAngle), (DWORD)(fAlt))

#define EnvGetCycleValue(ptAct) \
	((int)D2CommonOrdinal10933((DWORD)(ptAct)))

#define EnvGetCycleTime(ptAct) \
	((int)D2CommonOrdinal10934((DWORD)(ptAct)))

#define EnvNextCycleTime(ptAct, ptRoom) \
	D2CommonOrdinal10935((DWORD)(ptAct), (DWORD)(ptRoom))

#define EnvSetAltCycle(ptAct) \
	D2CommonOrdinal10936((DWORD)(ptAct))

#define EnvSetUsualCycle(ptAct) \
	D2CommonOrdinal10937((DWORD)(ptAct))

#define SkillsLookupKeyAFromKeyB(dwKeyB) \
	D2CommonOrdinal10938((DWORD)(dwKeyB))

#define SkillsLookupKeyBFromKeyA(dwKeyA) \
	D2CommonOrdinal10939((DWORD)(dwKeyA))

#define SkillsUpdatePassive(hUnit, nSkillId) \
	D2CommonOrdinal10940((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsRefreshPassives(hUnit) \
	D2CommonOrdinal10941((DWORD)(hUnit))

#define SkillsGetNodeModeIfAny(dwUnit, ptSkill) \
	D2CommonOrdinal10942((DWORD)(dwUnit), (DWORD)(ptSkill))

#define SkillsGetNodeShiver(hSkill) \
	((BYTE)D2CommonOrdinal10943((DWORD)(hSkill)))

#define SkillsGetNodeRange(hSkill) \
	D2CommonOrdinal10944((DWORD)(hSkill))

#define SkillsAllocNode(pPool) \
	D2CommonOrdinal10945((DWORD)(pPool))

#define SkillsRebuildCaches(hUnit) \
	D2CommonOrdinal10946((DWORD)(hUnit))

#define SkillsNodeGetNext(ptSkill) \
	D2CommonOrdinal10947((DWORD)(ptSkill))

#define SkillsHeadGetFirst(ptInfo) \
	D2CommonOrdinal10948((DWORD)(ptInfo))

#define SkillsFindByKey(hUnit, dwKey) \
	D2CommonOrdinal10949((DWORD)(hUnit), (DWORD)(dwKey), (DWORD)(-1))

#define SkillsDecrementSkill(hUnit, nSkillId) \
	D2CommonOrdinal10951((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsAddSkill(hUnit, nSkillId) \
	D2CommonOrdinal10952((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsSetSkillLevel(hUnit, nSkillId, nLevel, fRemove) \
	D2CommonOrdinal10953((DWORD)(hUnit), (DWORD)(nSkillId), (DWORD)(nLevel), (DWORD)(fRemove))

#define SkillsExchangeSelected(hUnit, ptNewSelected) \
	D2CommonOrdinal10958((DWORD)(hUnit), (DWORD)(ptNewSelected))

#define SkillsGetSelectedUnsafe(hUnit) \
	D2CommonOrdinal10959((DWORD)(hUnit))

#define SkillsFreeList(hUnit) \
	D2CommonOrdinal10960((DWORD)(hUnit))

#define SkillsCacheLeftSkill(dwUnused, hUnit, nSkillId)                                    \
	((DWORD(__fastcall *)(DWORD, DWORD, void *, DWORD))D2CommonOrdinal10961)((DWORD)(dwUnused), 0, \
		(void *)(hUnit), (DWORD)(nSkillId))

#define SkillsCacheRightSkill(dwUnused, hUnit, nSkillId)                                   \
	((DWORD(__fastcall *)(DWORD, DWORD, void *, DWORD))D2CommonOrdinal10962)((DWORD)(dwUnused), 0, \
		(void *)(hUnit), (DWORD)(nSkillId))

#define D2CommonSkillsGetNodeType(hSkill) \
	D2CommonOrdinal10963((DWORD)(hSkill))

#define SkillsTestUsable(hUnit, ptSkill) \
	((int)D2CommonOrdinal10964((DWORD)(hUnit), (DWORD)(ptSkill)))

#define SkillsGetNodeSlot(hUnit, ptSkill) \
	((BYTE)D2CommonOrdinal10965((DWORD)(hUnit), (DWORD)(ptSkill)))

#define SkillsGetNodeTypeRecord(ptSkill) \
	D2CommonOrdinal10966((DWORD)(ptSkill))

#define SkillsGetComboFlags(hUnit) \
	D2CommonOrdinal10967((DWORD)(hUnit))

#define SkillsCalcNodeLevel(hUnit, hSkill, fCombine) \
	D2CommonOrdinal10968((DWORD)(hUnit), (DWORD)(hSkill), (DWORD)(fCombine))

#define SkillsGetNodeScratchA(ptSkill) \
	D2CommonOrdinal10969((DWORD)(ptSkill))

#define SkillsSetNodeScratchA(ptSkill, dwValue) \
	D2CommonOrdinal10970((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsGetNodeScratchB(ptSkill) \
	D2CommonOrdinal10971((DWORD)(ptSkill))

#define SkillsSetNodeScratchB(ptSkill, dwValue) \
	D2CommonOrdinal10972((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsResetNode(ptSkill) \
	D2CommonOrdinal10973((DWORD)(ptSkill))

#define SkillsSetNodeMode(ptSkill, dwValue) \
	D2CommonOrdinal10974((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsGetNodeMode(ptSkill) \
	D2CommonOrdinal10975((DWORD)(ptSkill))

#define SkillsGetNodeScratchC(ptSkill) \
	D2CommonOrdinal10976((DWORD)(ptSkill))

#define SkillsGetNodeScratchD(ptSkill) \
	D2CommonOrdinal10977((DWORD)(ptSkill))

#define SkillsGetNodeScratchE(ptSkill) \
	D2CommonOrdinal10978((DWORD)(ptSkill))

#define SkillsGetNodeScratchF(ptSkill) \
	D2CommonOrdinal10979((DWORD)(ptSkill))

#define SkillsSetNodeScratchC(ptSkill, dwValue) \
	D2CommonOrdinal10980((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeScratchD(ptSkill, dwValue) \
	D2CommonOrdinal10981((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeScratchE(ptSkill, dwValue) \
	D2CommonOrdinal10982((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeScratchF(ptSkill, dwValue) \
	D2CommonOrdinal10983((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeFlags(ptSkill, dwValue) \
	D2CommonOrdinal10984((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsGetNodeFlags(hSkill) \
	D2CommonOrdinal10985((DWORD)(hSkill))

#define SkillsGetTypeReqLevel(nSkillId) \
	((BYTE)D2CommonOrdinal10986((DWORD)(nSkillId)))

#define SkillsCalcReqLevel(hUnit, nSkillId) \
	D2CommonOrdinal10987((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsTestPrerequisites(hUnit, ptType, nSkillId) \
	((BOOL)D2CommonOrdinal10988((DWORD)(hUnit), (DWORD)(ptType), (DWORD)(nSkillId)))

#define SkillsTestStatRequirements(hUnit, ptType, nSkillId) \
	((BOOL)D2CommonOrdinal10989((DWORD)(hUnit), (DWORD)(ptType), (DWORD)(nSkillId)))

#define SkillsGetTypeParamOne(nSkillId) \
	D2CommonOrdinal10990((DWORD)(nSkillId))

#define SkillsGetTypeParamTwo(nSkillId) \
	D2CommonOrdinal10991((DWORD)(nSkillId))

#define SkillsGetTypeParamThree(nSkillId) \
	D2CommonOrdinal10992((DWORD)(nSkillId))

#define SkillsGetTypeParamFour(nSkillId) \
	D2CommonOrdinal10993((DWORD)(nSkillId))

#define SkillsGetTypeParamFive(nSkillId) \
	D2CommonOrdinal10994((DWORD)(nSkillId))

#define SkillsGetTypeParamSix(nSkillId) \
	D2CommonOrdinal10995((DWORD)(nSkillId))

#define SkillsCalcParamOneByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10996((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcParamThreeByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10997((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcParamFiveByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10998((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcToHitByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10999((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsSumNodeBonus(hUnit, dwKey) \
	D2CommonOrdinal11000((DWORD)(hUnit), (DWORD)(dwKey))

#define SkillsCalcManaCost(nSkillId, nLevel) \
	((int)D2CommonOrdinal11001((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcValueA(nSkillId, hUnit, nLevel) \
	((int)D2CommonOrdinal11002((DWORD)(nSkillId), (DWORD)(hUnit), (DWORD)(nLevel)))

#define SkillsCalcValueB(nSkillId, hUnit, nLevel) \
	((int)D2CommonOrdinal11003((DWORD)(nSkillId), (DWORD)(hUnit), (DWORD)(nLevel)))

#define SkillsCalcEMinByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal11004((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcEMaxByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal11005((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcELenByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal11006((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsGetTypeHitShift(nSkillId) \
	((BYTE)D2CommonOrdinal11007((DWORD)(nSkillId)))

#define SkillsGetTypeCharClass(nSkillId) \
	((BYTE *)D2CommonOrdinal11008((DWORD)(nSkillId)))

#define SkillsGetNodeCount(ptSkill) \
	D2CommonOrdinal11011((DWORD)(ptSkill))

#define SkillsSetNodeCount(ptSkill, dwValue) \
	D2CommonOrdinal11012((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsClearFlagIfMatched(hUnit, pdwFlag, pdwOut, pdwIndex) \
	D2CommonOrdinal11013((DWORD)(hUnit), (DWORD)(pdwFlag), (DWORD)(pdwOut), (DWORD)(pdwIndex))

#define SkillsUpdateNodeSeed(hUnit, dwMode, dwKey) \
	D2CommonOrdinal11015((DWORD)(hUnit), (DWORD)(dwMode), (DWORD)(dwKey))

#define SkillsGetNodeRangeForUnit(dwUnit, hSkill) \
	D2CommonOrdinal11016((DWORD)(dwUnit), (DWORD)(hSkill))

#define SkillsUnitTestGuardF(hUnit, dwGate) \
	((BOOL)D2CommonOrdinal11017((DWORD)(hUnit), (DWORD)(dwGate)))

#define SkillsUnitTestGuardD(hUnit) \
	((BOOL)D2CommonOrdinal11018((DWORD)(hUnit)))

#define SkillsUnitTestGuardA(hUnit) \
	((BOOL)D2CommonOrdinal11019((DWORD)(hUnit)))

#define SkillsUnitTestGuardE(hUnit) \
	((BOOL)D2CommonOrdinal11020((DWORD)(hUnit)))

#define SkillsUnitTestGuardB(hUnit) \
	((BOOL)D2CommonOrdinal11021((DWORD)(hUnit)))

#define SkillsUnitTestGuardC(hUnit) \
	((BOOL)D2CommonOrdinal11022((DWORD)(hUnit)))

#define SkillsGetItemSkillValueAny(hUnit, nBonus, hItem, pnOut, hSkill, dwToHitColumn)  \
	((int)D2CommonOrdinal11023((DWORD)(hUnit), (DWORD)(nBonus), (DWORD)(hItem), (DWORD)(pnOut), \
		(DWORD)(hSkill), (DWORD)(dwToHitColumn)))

#define SkillsGetItemSkillValue(hUnit, nBonus, hItem, hSkill, dwToHitColumn)             \
	((int)D2CommonOrdinal11024((DWORD)(hUnit), (DWORD)(nBonus), (DWORD)(hItem), (DWORD)(hSkill), \
		(DWORD)(dwToHitColumn)))

#define SkillsAddFieldA(dwUnitX, dwUnitY, dwTargetX, dwTargetY, dwRoom, dwPattern)                  \
	((BOOL)D2CommonOrdinal11025((DWORD)(dwUnitX), (DWORD)(dwUnitY), (DWORD)(dwTargetX), (DWORD)(dwTargetY), \
		(DWORD)(dwRoom), (DWORD)(dwPattern)))

#define SkillsAddFieldB(dwUnitX, dwUnitY, dwTarget, dwPattern) \
	((BOOL)D2CommonOrdinal11026((DWORD)(dwUnitX), (DWORD)(dwUnitY), (DWORD)(dwTarget), (DWORD)(dwPattern)))

#define SkillsCalcManaPoints(nSkillId, nLevel) \
	((int)D2CommonOrdinal11027((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcCountPercent(nCount) \
	((int)D2CommonOrdinal11028((DWORD)(nCount)))

#define SkillsGetBonusByKey(hUnit, dwKey) \
	D2CommonOrdinal11029((DWORD)(hUnit), (DWORD)(dwKey))

#define SkillsSetSkillBonus(hUnit, nSkillId, nBonus) \
	D2CommonOrdinal11030((DWORD)(hUnit), (DWORD)(nSkillId), (DWORD)(nBonus))

#define SkillsAdjustBonusByKey(hUnit, dwKey, nDelta) \
	D2CommonOrdinal11031((DWORD)(hUnit), (DWORD)(dwKey), (DWORD)(nDelta))

#define SkillsGetDifficultyTableEntry(nLevel, dwKey, nToHitColumn) \
	((int)D2CommonOrdinal11032((DWORD)(nLevel), (DWORD)(dwKey), (DWORD)(nToHitColumn)))

#define SkillsCalcCurveValue(nLevel, nMin, nMax) \
	((int)D2CommonOrdinal11033((DWORD)(nLevel), (DWORD)(nMin), (DWORD)(nMax)))

#define SkillsCalcCurveParamOne(nLevel, nSkillId) \
	((int)D2CommonOrdinal11034((DWORD)(nLevel), (DWORD)(nSkillId)))

#define SkillsCalcCurveParamThree(nLevel, nSkillId) \
	((int)D2CommonOrdinal11035((DWORD)(nLevel), (DWORD)(nSkillId)))

#define SkillsCalcCurveParamFive(nLevel, nSkillId) \
	((int)D2CommonOrdinal11036((DWORD)(nLevel), (DWORD)(nSkillId)))

#define SkillsGetFieldPastTarget(hUnit, hTarget, pnX, pnY) \
	((BOOL)D2CommonOrdinal11037((DWORD)(hUnit), (DWORD)(hTarget), (DWORD)(pnX), (DWORD)(pnY)))

#define SkillsAddListRange(hUnit, pnMin, pnMax, fThird) \
	((BOOL)D2CommonOrdinal11038((DWORD)(hUnit), (DWORD)(pnMin), (DWORD)(pnMax), (DWORD)(fThird)))

#define SkillsGetRangedAttackCost(hUnit) \
	D2CommonOrdinal11039((DWORD)(hUnit))

#define SkillsTestIdFlag(nSkillId) \
	((BOOL)D2CommonOrdinal11040((DWORD)(nSkillId)))

#define MonsterRegionGetMissileField(ptUnit, dwPosition) \
	D2CommonOrdinal11050((DWORD)(ptUnit), (DWORD)(dwPosition))

#define MonsterUnitGetBestSlotRank(ptUnit) \
	((BYTE)D2CommonOrdinal11051((DWORD)(ptUnit)))

#define MonsterRegionLookupTableA(dwIndex) \
	((BYTE)D2CommonOrdinal11052((DWORD)(dwIndex)))

#define MonsterRegionLookupTableB(dwIndex) \
	((BYTE)D2CommonOrdinal11053((DWORD)(dwIndex)))

#define MonsterRegionLookupTableC(dwIndex) \
	((BYTE)D2CommonOrdinal11054((DWORD)(dwIndex)))

#define MonsterRegionGetOffsetPair(dwIndex, pnOffsetA, pnOffsetB) \
	D2CommonOrdinal11055((DWORD)(dwIndex), (DWORD)(pnOffsetA), (DWORD)(pnOffsetB))

#define MonsterUnitGetTypeLocalIndex(ptUnit) \
	D2CommonOrdinal11056((DWORD)(ptUnit))

#define MonsterUtilTestModeMove(dwParam0, dwParam1, dwParam2) \
	((BOOL)((D2THISCALL *)((DWORD)(dwParam0)))->D2CommonOrdinal11057((DWORD)(dwParam1), (DWORD)(dwParam2)))

#define MonsterRegionUnitIsDemon(ptUnit) \
	((BYTE)D2CommonOrdinal11058((DWORD)(ptUnit)))

#define MonsterRegionUnitIsUndead(ptUnit) \
	((BOOL)D2CommonOrdinal11059((DWORD)(ptUnit)))

#define MonsterRegionUnitIsBoss(dwOverride, ptUnit) \
	((BYTE)D2CommonOrdinal11060((DWORD)(dwOverride), (DWORD)(ptUnit)))

#define MonsterGetSpecialPosition(a0, a1, a2, a3, a4, a5, a6) \
	D2CommonOrdinal11061((DWORD)(a0), (DWORD)(a1), (DWORD)(a2), (DWORD)(a3), (DWORD)(a4), (DWORD)(a5), (DWORD)(a6))

#define MonsterUnitApplyChartEffects(ptUnit, nValue) \
	D2CommonOrdinal11062((DWORD)(ptUnit), (DWORD)(nValue))

#define MonsterResolvePopulationIndex(dwAreaRef, dwMonsterTypeId) \
	D2CommonOrdinal11063((DWORD)(dwAreaRef), (DWORD)(dwMonsterTypeId))

#define MonsterUnitTestFieldC(ptUnit) \
	((BOOL)D2CommonOrdinal11064((DWORD)(ptUnit)))

#define MonsterUnitTestBoss(ptUnit) \
	((BOOL)D2CommonOrdinal11065((DWORD)(ptUnit)))

#define MonsterRandGetComponentTableByte(ptUnit, nComponent) \
	((BYTE)D2CommonOrdinal11068((DWORD)(ptUnit), (DWORD)(nComponent)))

#define MonsterRandGetComponentCode(hUnit, nComponent, nVariation) \
	D2CommonOrdinal11069((DWORD)(hUnit), (DWORD)(nComponent), (DWORD)(nVariation))

#define MonsterRandGetClassComponentCode(nClass, nComponent, nVariation) \
	D2CommonOrdinal11070((DWORD)(nClass), (DWORD)(nComponent), (DWORD)(nVariation))

#define MonsterRandRollVariations(hRand, ptMonsterNode, nMax) \
	D2CommonOrdinal11071((DWORD)(hRand), (DWORD)(ptMonsterNode), (DWORD)(nMax))

#define MonsterRegionCreatePopulation(a0, a1, a2, a3, a4) \
	D2CommonOrdinal11072((DWORD)(a0), (DWORD)(a1), (DWORD)(a2), (DWORD)(a3), (DWORD)(a4))

#define MonsterRegionFreeLevelPopulation(pPool, ppArray) \
	D2CommonOrdinal11073((DWORD)(pPool), (DWORD)(ppArray))

#define MonsterRegionArrayGetDword(padwArray, dwIndex) \
	D2CommonOrdinal11074((DWORD)(padwArray), (DWORD)(dwIndex))

#define MonsterRegionFindOrAddSlot(ppArray, dwEdxParam, pRecord) \
	D2CommonOrdinal11075((DWORD)(ppArray), (DWORD)(dwEdxParam), (DWORD)(pRecord))

#define MonsterKillsLogSetFlags(dwPlayer, eType) \
	D2CommonOrdinal11076((DWORD)(dwPlayer), (DWORD)(eType))

#define MonsterKillsLogIncrement(dwPlayer, eType) \
	D2CommonOrdinal11077((DWORD)(dwPlayer), (DWORD)(eType))

#define MonsterKillsLogGetCount(dwPlayer, eType) \
	D2CommonOrdinal11078((DWORD)(dwPlayer), (DWORD)(eType))

#define MonsterKillsLogTestFlags(dwPlayer, eType) \
	((BOOL)D2CommonOrdinal11079((DWORD)(dwPlayer), (DWORD)(eType)))

#define MonsterKillsLogClearRecord(dwPlayer) \
	D2CommonOrdinal11080((DWORD)(dwPlayer))

#define MonsterKillsLogRollRecord(dwSeed, ptRecord, bDifficulty) \
	((BOOL)D2CommonOrdinal11081((DWORD)(dwSeed), (DWORD)(ptRecord), (BYTE)(bDifficulty)))

#define MonsterKillsLogGetString(nIndex) \
	((void *)D2CommonOrdinal11085((DWORD)(nIndex)))

#define MonsterKillsLogClassify(dwClassId, wNameString) \
	((int)D2CommonOrdinal11086((DWORD)(dwClassId), (WORD)(wNameString)))

#define UnitFindsTestUnitNearRoom(hRoom, dwUnitType, dwClassId) \
	D2CommonOrdinal11087((DWORD)(hRoom), (DWORD)(dwUnitType), (DWORD)(dwClassId))

#define UnitFindsFindNearestUnit(hUnit, nX, nY, nMaxDist, pfnUnitTest) \
	D2CommonOrdinal11088((DWORD)(hUnit), (DWORD)(nX), (DWORD)(nY), (DWORD)(nMaxDist), (DWORD)(pfnUnitTest))

#define D2CommonFieldTblsLoad(pBuffer, nBufferSize) \
	((BOOL)D2CommonOrdinal11089((DWORD)(pBuffer), (DWORD)(nBufferSize)))

#define D2CommonFieldTblsFree() \
	((BOOL)D2CommonOrdinal11090())

#define FieldTblsGetCenter(pnX, pnY) \
	D2CommonOrdinal11091((DWORD)(pnX), (DWORD)(pnY))

#define FieldTblsGetWidth() \
	((int)D2CommonOrdinal11092())

#define FieldTblsGetHeight() \
	((int)D2CommonOrdinal11093())

#define D2CommonFieldTblsAllocPair() \
	((DWORD *)D2CommonOrdinal11094())

#define D2CommonFieldTblsFreePair(tField) \
	D2CommonOrdinal11095((DWORD)(tField))

#define D2CommonFieldTblsSetPair(tField, dwA, dwB) \
	D2CommonOrdinal11096((DWORD)(tField), (DWORD)(dwA), (DWORD)(dwB))

#define FieldTblsGetAt(tField, nX, nY) \
	((int)D2CommonOrdinal11097((DWORD)(tField), (DWORD)(nX), (DWORD)(nY)))

#define FieldTblsStep(tField, pnX, pnY) \
	((BOOL)D2CommonOrdinal11098((DWORD)(tField), (DWORD)(pnX), (DWORD)(pnY)))

#define D2CommonFieldTblsFindCandidate(dwField, dwCount, dwA, dwB, dwPattern)                   \
	((BOOL)D2CommonOrdinal11099((DWORD)(dwField), (DWORD)(dwCount), (DWORD)(dwA), (DWORD)(dwB), \
		(DWORD)(dwPattern)))

#define D2CommonLoggingWrite \
	D2CommonOrdinal11100

#define LoggingWriteGameRecord \
	D2CommonOrdinal11101

#define LoggingToggle(fEnable) \
	D2CommonOrdinal11102((DWORD)(fEnable))

#define LoggingSetMode(dwMode) \
	D2CommonOrdinal11103((DWORD)(dwMode))

#define ProfDump() \
	D2CommonOrdinal11105()

#define ProfDumpAndReset() \
	D2CommonOrdinal11106()

#define StepTestGridBit(phGrid, nRow, nCol) \
	((BOOL)D2CommonOrdinal11107((DWORD)(phGrid), (DWORD)(nRow), (DWORD)(nCol)))

#define QuestRecordSetBit(ptArray, nWord, nBit) \
	D2CommonOrdinal11108((DWORD)(ptArray), (DWORD)(nWord), (DWORD)(nBit))

#define QuestRecordClearBit(ptArray, nWord, nBit) \
	D2CommonOrdinal11109((DWORD)(ptArray), (DWORD)(nWord), (DWORD)(nBit))

#define QuestRecordClearMidBits(ptArray, nWord) \
	D2CommonOrdinal11110((DWORD)(ptArray), (DWORD)(nWord))

#define QuestRecordNew(pPool) \
	D2CommonOrdinal11111((DWORD)(pPool))

#define QuestRecordFree(pPool, ptArray) \
	D2CommonOrdinal11112((DWORD)(pPool), (DWORD)(ptArray))

#define QuestRecordCopyAndSweep(ptArray, pSrc, wBufSize, fSweep) \
	D2CommonOrdinal11113((DWORD)(ptArray), (DWORD)(pSrc), (DWORD)(wBufSize), (DWORD)(fSweep))

#define QuestRecordCopyOut(ptArray, pDst, wBufSize, dwUnused) \
	D2CommonOrdinal11114((DWORD)(ptArray), (DWORD)(pDst), (DWORD)(wBufSize), (DWORD)(dwUnused))

#define MissileCreateMissileData(hMissile) \
	D2CommonOrdinal11115((DWORD)(hMissile))

#define MissileFreeMissileData(hMissile) \
	D2CommonOrdinal11116((DWORD)(hMissile))

#define MissileSetLevel(hMissile, dwValue) \
	D2CommonOrdinal11119((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetLevel(hMissile) \
	D2CommonOrdinal11120((DWORD)(hMissile))

#define MissileSetRange(hMissile, dwValue) \
	D2CommonOrdinal11121((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetRange(hMissile) \
	D2CommonOrdinal11122((DWORD)(hMissile))

#define MissileSetRangeLeft(hMissile, dwValue) \
	D2CommonOrdinal11123((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetRangeLeft(hMissile) \
	D2CommonOrdinal11124((DWORD)(hMissile))

#define MissileCalcRangeUsed(hMissile) \
	D2CommonOrdinal11125((DWORD)(hMissile))

#define MissileSetIndexedByte(hMissile, dwIndex, bValue) \
	D2CommonOrdinal11126((DWORD)(hMissile), (DWORD)(dwIndex), (DWORD)(bValue))

#define MissileGetIndexedByte(hMissile, dwIndex) \
	((BYTE)D2CommonOrdinal11127((DWORD)(hMissile), (DWORD)(dwIndex)))

#define MissileGetClassId(hMissile) \
	D2CommonOrdinal11128((DWORD)(hMissile))

#define MissileSetLastCollideUnit(hMissile, hUnit) \
	D2CommonOrdinal11129((DWORD)(hMissile), (DWORD)(hUnit))

#define MissileTestLastCollideUnit(hMissile, hUnit) \
	((BOOL)D2CommonOrdinal11130((DWORD)(hMissile), (DWORD)(hUnit)))

#define MissileSetSpawnClass(hMissile, dwValue) \
	D2CommonOrdinal11131((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetSpawnClass(hMissile) \
	D2CommonOrdinal11132((DWORD)(hMissile))

#define MissileSetSpawnRadius(hMissile, dwValue) \
	D2CommonOrdinal11133((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetSpawnRadius(hMissile) \
	D2CommonOrdinal11134((DWORD)(hMissile))

#define MissileGetHitClass(hMissile) \
	D2CommonOrdinal11135((DWORD)(hMissile))

#define MissileSetActivateAt(hMissile, dwValue) \
	D2CommonOrdinal11136((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetActivateAt(hMissile) \
	D2CommonOrdinal11137((DWORD)(hMissile))

#define MissileGetAnimRate(hMissile) \
	D2CommonOrdinal11138((DWORD)(hMissile))

#define MissileSetAnimRate(hMissile, dwValue) \
	D2CommonOrdinal11139((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileSetScratchFirst(hMissile, dwValue) \
	D2CommonOrdinal11140((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetScratchFirst(hMissile) \
	D2CommonOrdinal11141((DWORD)(hMissile))

#define MissileSetScratchSecond(hMissile, dwValue) \
	D2CommonOrdinal11142((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetScratchSecond(hMissile) \
	D2CommonOrdinal11143((DWORD)(hMissile))

#define MissileSetStoredUnit(hMissile, hUnit) \
	D2CommonOrdinal11144((DWORD)(hMissile), (DWORD)(hUnit))

#define MissileGetStoredUnit(hMissile, pdwField0C, pdwField10) \
	D2CommonOrdinal11145((DWORD)(hMissile), (DWORD)(pdwField0C), (DWORD)(pdwField10))

#define WaypointTestField(pHistory, wField) \
	D2CommonOrdinal11146((DWORD)(pHistory), (DWORD)(wField))

#define WaypointSetField(pHistory, wField) \
	D2CommonOrdinal11147((DWORD)(pHistory), (DWORD)(wField))

#define WaypointNewHistory(pPool) \
	((WORD *)D2CommonOrdinal11148((DWORD)(pPool)))

#define WaypointFreeHistory(pPool, pHistory) \
	D2CommonOrdinal11149((DWORD)(pPool), (DWORD)(pHistory))

#define WaypointCopyAndResetHistory(pHistory, pSrc) \
	((WORD *)D2CommonOrdinal11150((DWORD)(pHistory), (DWORD)(pSrc)))

#define WaypointExportHistory(pHistory, pOut) \
	D2CommonOrdinal11151((DWORD)(pHistory), (DWORD)(pOut))

#define WaypointGetLevelIndex(nLevelId, pwOut) \
	((BOOL)D2CommonOrdinal11152((DWORD)(nLevelId), (DWORD)(pwOut)))

#define WaypointFindLevelByIndex(dwIndex, pdwOutLevelId) \
	((BOOL)D2CommonOrdinal11153((DWORD)(dwIndex), (DWORD)(pdwOutLevelId)))

#define GuildNothing(dwUnused1) \
	D2CommonOrdinal10019((DWORD)(dwUnused1))

#define D2CommonGuildsDataNew(pPool) \
	D2CommonOrdinal11155((DWORD)(pPool))

#define D2CommonGuildsDataFree(pData) \
	D2CommonOrdinal11156((DWORD)(pData))

#define D2CommonGuildsReceiveSave(hGuildData, dwUnused, wChunk, wOffset, wTotal, pbChunk)                  \
	((BOOL)D2CommonOrdinal11157((DWORD)(hGuildData), (DWORD)(dwUnused), (DWORD)(wChunk), (DWORD)(wOffset), \
		(DWORD)(wTotal), (DWORD)(pbChunk)))

#define D2CommonGuildsReceiveRoster(hGuildData, dwUnused, wChunk, wOffset, wTotal, pbChunk)                \
	((BOOL)D2CommonOrdinal11158((DWORD)(hGuildData), (DWORD)(dwUnused), (DWORD)(wChunk), (DWORD)(wOffset), \
		(DWORD)(wTotal), (DWORD)(pbChunk)))

#define D2CommonGuildsWriteSave(hGuildData, pbBuffer, dwUnused, fItems) \
	((int)D2CommonOrdinal11159((DWORD)(hGuildData), (DWORD)(pbBuffer), (DWORD)(dwUnused), (DWORD)(fItems)))

#define D2CommonGuildsWriteRoster(hGuildData, pbBuffer, nSize) \
	((int)D2CommonOrdinal11160((DWORD)(hGuildData), (DWORD)(pbBuffer), (DWORD)(nSize)))

#define D2CommonGuildsGetActive(hGuildData) \
	D2CommonOrdinal11161((DWORD)(hGuildData))

#define D2CommonGuildGetTag(hGuildData) \
	((BYTE *)D2CommonOrdinal11162((DWORD)(hGuildData)))

#define D2CommonGuildGetName(hGuildData) \
	((BYTE *)D2CommonOrdinal11163((DWORD)(hGuildData)))

#define D2CommonGuildGetWebLink(hGuildData) \
	((BYTE *)D2CommonOrdinal11164((DWORD)(hGuildData)))

#define D2CommonGuildSetWebLink(hGuildData, pSrc) \
	D2CommonOrdinal11165((DWORD)(hGuildData), (DWORD)(pSrc))

#define D2CommonGuildGetCharter(hGuildData) \
	((BYTE *)D2CommonOrdinal11166((DWORD)(hGuildData)))

#define D2CommonGuildSetCharter(hGuildData, pSrc) \
	D2CommonOrdinal11167((DWORD)(hGuildData), (DWORD)(pSrc))

#define D2CommonGuildsGetMembers(hGuildData) \
	D2CommonOrdinal11168((DWORD)(hGuildData))

#define D2CommonGuildGetEmblem(hGuildData, pbOut1, pbOut2, pbOut3) \
	D2CommonOrdinal11169((DWORD)(hGuildData), (DWORD)(pbOut1), (DWORD)(pbOut2), (DWORD)(pbOut3))

#define D2CommonGuildSetEmblem(hGuildData, bVal1, bVal2, bVal3) \
	D2CommonOrdinal11170((DWORD)(hGuildData), (DWORD)(bVal1), (DWORD)(bVal2), (DWORD)(bVal3))

#define D2CommonGuildsGetByteAfterEmblem(hGuildData) \
	D2CommonOrdinal11171((DWORD)(hGuildData))

#define D2CommonGuildGetFlags(hGuildData) \
	D2CommonOrdinal11172((DWORD)(hGuildData))

#define D2CommonGuildsGetCounterB(hGuildData) \
	D2CommonOrdinal11173((DWORD)(hGuildData))

#define D2CommonGuildsDonateGold(hGuildData, pszName, dwAmount) \
	D2CommonOrdinal11175((DWORD)(hGuildData), (DWORD)(pszName), (DWORD)(dwAmount))

#define D2CommonGuildsGetNextRankThreshold(hGuildData) \
	D2CommonOrdinal11176((DWORD)(hGuildData))

#define D2CommonGuildsGetCounterA(hGuildData) \
	D2CommonOrdinal11177((DWORD)(hGuildData))

#define D2CommonGuildsAddCounterA(hGuildData, dwAmount) \
	D2CommonOrdinal11179((DWORD)(hGuildData), (DWORD)(dwAmount))

#define D2CommonGuildsSubtractCounterA(hGuildData, dwAmount) \
	D2CommonOrdinal11180((DWORD)(hGuildData), (DWORD)(dwAmount))

#define D2CommonGuildsGetVaultInventory(hGuildData) \
	D2CommonOrdinal11181((DWORD)(hGuildData))

#define D2CommonGuildsSetVaultUnitId(hGuildData, dwVal) \
	D2CommonOrdinal11182((DWORD)(hGuildData), (DWORD)(dwVal))

#define D2CommonGuildsGetVaultUnitId(hGuildData) \
	D2CommonOrdinal11183((DWORD)(hGuildData))

#define D2CommonGuildsGetVaultItemData(hGuildData, ppOut, pwOut) \
	D2CommonOrdinal11184((DWORD)(hGuildData), (DWORD)(ppOut), (DWORD)(pwOut))

#define D2CommonGuildsGetTrophyCaseInventory(hGuildData) \
	D2CommonOrdinal11185((DWORD)(hGuildData))

#define D2CommonGuildsSetTrophyCaseUnitId(hGuildData, dwVal) \
	D2CommonOrdinal11186((DWORD)(hGuildData), (DWORD)(dwVal))

#define D2CommonGuildsGetTrophyCaseUnitId(hGuildData) \
	D2CommonOrdinal11187((DWORD)(hGuildData))

#define D2CommonGuildsGetTrophyCaseItemData(hGuildData, ppOut, pwOut) \
	D2CommonOrdinal11188((DWORD)(hGuildData), (DWORD)(ppOut), (DWORD)(pwOut))

#define D2CommonGuildsSetMessageBoardUnitId(hGuildData, dwVal) \
	D2CommonOrdinal11189((DWORD)(hGuildData), (DWORD)(dwVal))

#define D2CommonGuildsGetMessageBoardUnitId(hGuildData) \
	D2CommonOrdinal11190((DWORD)(hGuildData))

#define D2CommonGuildsPostAppend(hGuildData, pszName, pszText) \
	((BOOL)D2CommonOrdinal11191((DWORD)(hGuildData), (DWORD)(pszName), (DWORD)(pszText)))

#define D2CommonGuildsPostRead(hGuildData, nPos, pszNameOut, pszTextOut) \
	D2CommonOrdinal11192((DWORD)(hGuildData), (DWORD)(nPos), (DWORD)(pszNameOut), (DWORD)(pszTextOut))

#define D2CommonGuildsCopyPostBuffer(hGuildData, pDst) \
	D2CommonOrdinal11193((DWORD)(hGuildData), (DWORD)(pDst))

#define D2CommonGuildsPostReceive(hGuildData, wSize, wOffset, wTotalSize, pData)                     \
	D2CommonOrdinal11194((DWORD)(hGuildData), (DWORD)(wSize), (DWORD)(wOffset), (DWORD)(wTotalSize), \
		(DWORD)(pData))

#define D2CommonGuildsListGetNext(hGuildData, ptCur) \
	D2CommonOrdinal11195((DWORD)(hGuildData), (DWORD)(ptCur))

#define D2CommonGuildsListFindByName(hGuildData, pszName) \
	D2CommonOrdinal11196((DWORD)(hGuildData), (DWORD)(pszName))

#define D2CommonGuildsMemberSnapshot(hMember, pDst) \
	D2CommonOrdinal11197((DWORD)(hMember), (DWORD)(pDst))

#define D2CommonGuildsListNodeSetFromRecord(hMember, pRecord) \
	D2CommonOrdinal11198((DWORD)(hMember), (DWORD)(pRecord))

#define D2CommonGuildsGetMemberClass(hMember) \
	D2CommonOrdinal11199((DWORD)(hMember))

#define D2CommonGuildsGetMemberRank(hMember) \
	D2CommonOrdinal11200((DWORD)(hMember))

#define D2CommonGuildsSetMemberRank(hMember, nRank) \
	D2CommonOrdinal11201((DWORD)(hMember), (DWORD)(nRank))

#define D2CommonGuildsListRemoveByName(hGuildData, pszName) \
	D2CommonOrdinal11202((DWORD)(hGuildData), (DWORD)(pszName))

#define D2CommonGuildsUnpackField(dwPacked) \
	D2CommonOrdinal11203((DWORD)(dwPacked))

#define D2CommonGuildsGetRank(hGuildData) \
	D2CommonOrdinal11204((DWORD)(hGuildData))

#define D2CommonGuildsGetRankLevelId(hGuildData) \
	D2CommonOrdinal11205((DWORD)(hGuildData))

#define D2CommonGuildSetChanged(hGuildData, fSet) \
	D2CommonOrdinal11206((DWORD)(hGuildData), (DWORD)(fSet))

#define D2CommonGuildGetChanged(hGuildData) \
	D2CommonOrdinal11207((DWORD)(hGuildData))

#define D2CommonGuildsSetAllChanged(hGuildData, fSet) \
	D2CommonOrdinal11208((DWORD)(hGuildData), (DWORD)(fSet))

#define D2CommonGuildsGetEmblemChanged(hGuildData) \
	D2CommonOrdinal11209((DWORD)(hGuildData))

#define D2CommonItemSavePackList(hInventory, pbBuffer, nSize, dwUnused) \
	((int)D2CommonOrdinal11210((DWORD)(hInventory), (DWORD)(pbBuffer), (DWORD)(nSize), (DWORD)(dwUnused)))

#define D2CommonItemSaveUnpack(ptItemSave, pbBuffer) \
	((BOOL)D2CommonOrdinal11211((DWORD)(ptItemSave), (DWORD)(pbBuffer)))

#define D2CommonMissileNothingFirst(dwUnused1) \
	D2CommonOrdinal11088Old106((DWORD)(dwUnused1))

#define D2CommonMissileNothingSecond(dwUnused1) \
	D2CommonOrdinal11089Old106((DWORD)(dwUnused1))

#define D2CommonUnitFindsNothingFirst(dwUnused1, dwUnused2, dwUnused3, dwUnused4) \
	D2CommonOrdinal11090Old106((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3), (DWORD)(dwUnused4))

#define D2CommonUnitFindsNothingSecond(dwUnused1, dwUnused2, dwUnused3, dwUnused4) \
	D2CommonOrdinal11091Old106((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3), (DWORD)(dwUnused4))

#define PresetTagTableCountRow(bRow) \
	((int)D2CommonOrdinal11222((DWORD)(bRow)))

#define PresetTagTableGetCell(bRow, nCol) \
	((int)D2CommonOrdinal11223((DWORD)(bRow), (DWORD)(nCol)))

#define PresetMonsterRemapCountRow(bRow) \
	((int)D2CommonOrdinal11224((DWORD)(bRow)))

#define PresetMonsterRemapGetCell(bRow, nCol) \
	((int)D2CommonOrdinal11225((DWORD)(bRow), (DWORD)(nCol)))

#define LvlTblsTestLevelTypeAct(nType, bAct) \
	((BOOL)D2CommonOrdinal11226((DWORD)(nType), (DWORD)(bAct)))

#define LvlTblsGetLevelTypeFile(nType, nFile, pszFile) \
	D2CommonOrdinal11227((DWORD)(nType), (DWORD)(nFile), (DWORD)(pszFile))

#define DataTblsGetDifficultyLevel(nDifficultyLevel) \
	D2CommonOrdinal10655((DWORD)(nDifficultyLevel))

#define PathGetCollisionTestMask(ptPath) \
	D2CommonOrdinal10183((DWORD)(ptPath))

#define ITEMSTestUbercodeUnsetNoCheck(dwItemClassIndex) \
	((BOOL)D2CommonOrdinal10741((DWORD)(dwItemClassIndex)))

#define ITEMSTestUbercodeUnset(hItem) \
	((BOOL)D2CommonOrdinal10742((DWORD)(hItem)))

#define INVENTORYTestHasDeltaKey(ptInventory, dwItemId) \
	((BOOL)D2CommonOrdinal10282((DWORD)(ptInventory), (DWORD)(dwItemId)))

#define PathRestoreCollisionMask(hUnit, fSkip) \
	D2CommonOrdinal10144((DWORD)(hUnit), (DWORD)(fSkip))

#define D2CommonItemSaveGet(ptItemSave, hItem) \
	D2CommonOrdinal11212((DWORD)(ptItemSave), (DWORD)(hItem))

#define INVENTORYSoftReset(ptInventory) \
	D2CommonOrdinal10300((DWORD)(ptInventory))

#define DrlgGetLevelTypeRaw D2CommonOrdinal10000
#define DrlgGetActNumRaw D2CommonOrdinal10001
#define DrlgGetLevelLOSDrawRaw D2CommonOrdinal10002
#define DrlgActUpdateRoomsRaw D2CommonOrdinal10003
#define DrlgGetLevelSaveMonstersRaw D2CommonOrdinal10004
#define DrlgGetLevelRaw D2CommonOrdinal10005
#define DrlgGenerateLevelRaw D2CommonOrdinal10006
#define DungeonRoomGetDrlgRoomRaw D2CommonOrdinal10007
#define PresetRoomGetInfoFirstDwordRaw D2CommonOrdinal10008
#define PresetRoomGetFileRaw D2CommonOrdinal10009
#define LvlTblsGetLevelDefRaw D2CommonOrdinal10010
#define LvlTblsGetAutomapCelRaw D2CommonOrdinal10011
#define DrlgFreeActRaw D2CommonOrdinal10012
#define DrlgNewLevelRaw D2CommonOrdinal10013
#define DrlgNewActRaw D2CommonOrdinal10014
#define DrlgGetBuiltCountsRaw D2CommonOrdinal10015
#define D2CommonCollisnGetZeroRaw D2CommonOrdinal10016Old106
#define RoomTileGetThirdArrayCountRaw D2CommonOrdinal10017
#define RandomNothingZeroRaw D2CommonOrdinal10016
#define D2CommonSkillsNothingRaw D2CommonOrdinal10019Old106
#define PresetFileListCloneRaw D2CommonOrdinal10020
#define PresetInfoDetachFirstDwordRaw D2CommonOrdinal10021
#define PresetFileListFreeRaw D2CommonOrdinal10022
#define LvlTblsGetLevelTypeDefRaw D2CommonOrdinal10023
#define LvlTblsGetPrestRaw D2CommonOrdinal10024
#define DungeonRoomGetLevelWarpXRaw D2CommonOrdinal10025
#define DungeonRoomSetWarpsDefAllowedRaw D2CommonOrdinal10026
#define DungeonRoomGetWarpUnitRaw D2CommonOrdinal10027
#define DungeonRoomGetUnitWarpDefRaw D2CommonOrdinal10028
#define DungeonRoomGetUnitListRaw D2CommonOrdinal10029
#define DungeonRoomGetSecondTileArrayRaw D2CommonOrdinal10030
#define DungeonRoomGetFirstTileArrayRaw D2CommonOrdinal10031
#define DungeonRoomGetThirdTileArrayRaw D2CommonOrdinal10032
#define DungeonRoomCopyRectsRaw D2CommonOrdinal10034
#define DungeonRoomGetNearRaw D2CommonOrdinal10035
#define DungeonRoomGetPlayerUnitsRaw D2CommonOrdinal10036
#define DungeonActGetInitialLevelIdRaw D2CommonOrdinal10037
#define DungeonNewActRaw D2CommonOrdinal10038
#define DungeonFreeActRaw D2CommonOrdinal10039
#define DungeonRoomsOverlapRaw D2CommonOrdinal10040
#define DungeonActFindRoomByPointRaw D2CommonOrdinal10041
#define DungeonFindRoomGameRaw D2CommonOrdinal10042
#define DungeonRoomTestPointInSecondRectRaw D2CommonOrdinal10043
#define DungeonRoomGetKindFlagRaw D2CommonOrdinal10044
#define DungeonGetActStartRoomRaw D2CommonOrdinal10045
#define DungeonGetWarpRoomRaw D2CommonOrdinal10046
#define DungeonActGetDrawnLevelRaw D2CommonOrdinal10047
#define DungeonRoomGetSecondRectShapeRaw D2CommonOrdinal10048
#define DungeonRoomForEachNearRaw D2CommonOrdinal10049
#define DungeonRoomFindNearByPointRaw D2CommonOrdinal10050
#define DungeonTestRoomGameRaw D2CommonOrdinal10051
#define DungeonRoomGetScaledBoundsRaw D2CommonOrdinal10052
#define DungeonRoomGetRectLTRBRaw D2CommonOrdinal10053
#define DungeonRoomGetLightRaw D2CommonOrdinal10054
#define DungeonRoomGetPresetUnitsRaw D2CommonOrdinal10055
#define DungeonActGetFirstRoomRaw D2CommonOrdinal10056
#define DungeonRoomGetLevelIdRaw D2CommonOrdinal10057
#define DungeonRoomGetVisLevelRaw D2CommonOrdinal10058
#define DungeonRoomGetLevelIdCheckedRaw D2CommonOrdinal10059
#define DungeonRoomHasExitFlagsRaw D2CommonOrdinal10060
#define DungeonRoomGetFileNameRaw D2CommonOrdinal10061
#define DungeonRoomSwitchRaw D2CommonOrdinal10062
#define DungeonActFindRoomARaw D2CommonOrdinal10063
#define DungeonActFindRoomBRaw D2CommonOrdinal10064
#define DungeonActGetLevelRoomRaw D2CommonOrdinal10065
#define DungeonRoomAddNodeRaw D2CommonOrdinal10066
#define DungeonRoomFreeNodesRaw D2CommonOrdinal10067
#define DungeonRoomGetNodesRaw D2CommonOrdinal10068
#define DungeonActGetFirstActiveRoomRaw D2CommonOrdinal10069
#define DungeonActGetNextActiveRoomRaw D2CommonOrdinal10070
#define DungeonRoomCanReleaseRaw D2CommonOrdinal10071
#define DungeonRoomIsIdleRaw D2CommonOrdinal10072
#define DungeonRoomNearAllFlaggedRaw D2CommonOrdinal10073
#define DungeonRoomTestPopulatedRaw D2CommonOrdinal10074
#define DungeonRoomSetPopulatedRaw D2CommonOrdinal10075
#define DungeonActRemoveRoomRaw D2CommonOrdinal10076
#define DungeonRoomChangeLevelRaw D2CommonOrdinal10077
#define DungeonActFreeIdleLevelsRaw D2CommonOrdinal10078
#define DungeonRoomAddClientRaw D2CommonOrdinal10079
#define DungeonRoomRemoveClientRaw D2CommonOrdinal10080
#define DungeonRoomTickEmptyCounterRaw D2CommonOrdinal10081
#define DungeonRoomIsTownRaw D2CommonOrdinal10082
#define DungeonRoomIsNoneRaw D2CommonOrdinal10083
#define DungeonRoomTestSkipsChangedListRaw D2CommonOrdinal10084
#define DungeonActGetTownLevelIdRaw D2CommonOrdinal10085
#define DungeonLevelIsTownRaw D2CommonOrdinal10086
#define DungeonRoomGetOutdoorFlagRaw D2CommonOrdinal10087
#define DungeonActGetDrlgActRaw D2CommonOrdinal10088
#define DungeonActGetMapSeedRaw D2CommonOrdinal10089
#define DungeonActCountLevelRoomsRaw D2CommonOrdinal10090
#define DungeonRoomShowWarpTilesRaw D2CommonOrdinal10091
#define DungeonRoomHideWarpTilesRaw D2CommonOrdinal10092
#define DungeonRoomUpdateDoorsRaw D2CommonOrdinal10093
#define DungeonRoomGetPointsRaw D2CommonOrdinal10094
#define DungeonGetLogicValueRaw D2CommonOrdinal10095
#define DungeonRoomGetLogicNodeRaw D2CommonOrdinal10096
#define DungeonRoomGetLogicListRaw D2CommonOrdinal10097
#define DungeonGetPortalLevelsRaw D2CommonOrdinal10098
#define DungeonGetPortalLevelBitRaw D2CommonOrdinal10099
#define DungeonRoomIncPlayerUnitsRaw D2CommonOrdinal10100
#define DungeonRoomDecPlayerUnitsRaw D2CommonOrdinal10101
#define DungeonRoomSetHoldRaw D2CommonOrdinal10102
#define DungeonActSetRoomMadeCallbackRaw D2CommonOrdinal10103
#define DungeonRoomAnimateNearRaw D2CommonOrdinal10104
#define DungeonActSyncAnimFramesRaw D2CommonOrdinal10105
#define DungeonRoomRingBufferPushRaw D2CommonOrdinal10106
#define DungeonCalcScreenToTileRaw D2CommonOrdinal10107
#define D2CommonEnvScreenToTilePairRawRaw D2CommonOrdinal10109
#define DungeonCalcTileToScreenRaw D2CommonOrdinal10110
#define DungeonCalcSubtileToScreenRaw D2CommonOrdinal10111
#define DungeonCalcScaledSubtileToScreenRaw D2CommonOrdinal10112
#define EnvTileToSubtileRaw D2CommonOrdinal10113
#define DungeonCalcScreenToTileFloorRaw D2CommonOrdinal10114
#define DungeonCalcTileToScreenOffsetRaw D2CommonOrdinal10115
#define EnvComputeTileBoundsPairRaw D2CommonOrdinal10116
#define EnvComputeScreenOriginPairRaw D2CommonOrdinal10117
#define CollisnTestPointRaw D2CommonOrdinal10118
#define CollisnTestSizeRaw D2CommonOrdinal10119
#define CollisnTestAreaRaw D2CommonOrdinal10120
#define CollisnTestPatternRaw D2CommonOrdinal10121
#define CollisnTestPatternAnyRaw D2CommonOrdinal10122
#define CollisnClearPointRaw D2CommonOrdinal10123
#define CollisnClearSizeRaw D2CommonOrdinal10124
#define CollisnClearAreaRaw D2CommonOrdinal10125
#define CollisnClearPatternRaw D2CommonOrdinal10126
#define CollisnSetPointRaw D2CommonOrdinal10127
#define CollisnSetSizeRaw D2CommonOrdinal10128
#define CollisnSetAreaRaw D2CommonOrdinal10129
#define CollisnSetPatternRaw D2CommonOrdinal10130
#define CollisnMoveSizeRaw D2CommonOrdinal10131
#define CollisnMovePatternRaw D2CommonOrdinal10132
#define CollisnDualUpdateRaw D2CommonOrdinal10133
#define CollisnFindSpawnPointNearRaw D2CommonOrdinal10134
#define CollisnFindSpawnPointRadiusRaw D2CommonOrdinal10135
#define CollisnFindFreeAreaRaw D2CommonOrdinal10136
#define CollisnFindSpawnPointStepRaw D2CommonOrdinal10137
#define CollisnFindSpawnPointFieldRaw D2CommonOrdinal10138
#define D2CommonPathNothingThirdRaw D2CommonOrdinal10138Old106
#define D2CommonPathNothingFourthRaw D2CommonOrdinal10139Old106
#define PathGetWaypointSquareRaw D2CommonOrdinal10141
#define PathComputeRaw D2CommonOrdinal10142
#define PathReplaceCollisionMaskRaw D2CommonOrdinal10143
#define PathSetCollisionTrackingRaw D2CommonOrdinal10145
#define PathSetVelocityRaw D2CommonOrdinal10146
#define PathGetVelocityRaw D2CommonOrdinal10147
#define PathSetMaxVelocityRaw D2CommonOrdinal10148
#define PathGetMaxVelocityRaw D2CommonOrdinal10149
#define PathSetAccelRaw D2CommonOrdinal10150
#define PathGetAccelRaw D2CommonOrdinal10151
#define PathCreateRaw D2CommonOrdinal10152
#define PathClearStepsRaw D2CommonOrdinal10153
#define PathGetStepCountRaw D2CommonOrdinal10154
#define PathGetStepIndexRaw D2CommonOrdinal10155
#define PathFreePoolRaw D2CommonOrdinal10156
#define PathGetStepsRaw D2CommonOrdinal10157
#define PathGetFacingRaw D2CommonOrdinal10158
#define PathGetTargetFacingRaw D2CommonOrdinal10159
#define PathSetFacingSmoothedRaw D2CommonOrdinal10160
#define PathSetFacingImmediateRaw D2CommonOrdinal10161
#define PathGetGameXRaw D2CommonOrdinal10162
#define PathGetGameYRaw D2CommonOrdinal10163
#define PathGetScreenXRaw D2CommonOrdinal10164
#define D2CommonPathGetScreenYRaw D2CommonOrdinal10163Old106
#define PathGetRoomRaw D2CommonOrdinal10166
#define PathSetRoomRaw D2CommonOrdinal10167
#define PathGetPrevRoomRaw D2CommonOrdinal10168
#define PathClearPrevRoomRaw D2CommonOrdinal10169
#define PathSetTargetCoordRaw D2CommonOrdinal10170
#define PathGetTargetSnapshotRaw D2CommonOrdinal10171
#define PathTestLeftRoomRaw D2CommonOrdinal10172
#define PathSetLeftRoomRaw D2CommonOrdinal10173
#define PathTestCollisionTrackingRaw D2CommonOrdinal10174
#define PathGetTargetXRaw D2CommonOrdinal10175
#define PathGetTargetYRaw D2CommonOrdinal10176
#define PathGetStepXRaw D2CommonOrdinal10177
#define PathGetStepYRaw D2CommonOrdinal10178
#define PathSetTargetRaw D2CommonOrdinal10179
#define PathGetTargetRaw D2CommonOrdinal10180
#define PathGetCollisionMaskRaw D2CommonOrdinal10181
#define PathSetCollisionMaskRaw D2CommonOrdinal10182
#define PathSetCollisionTestMaskRaw D2CommonOrdinal10184
#define PathSetTypeRaw D2CommonOrdinal10185
#define PathRestoreTypeRaw D2CommonOrdinal10186
#define PathGetTypeRaw D2CommonOrdinal10187
#define PathSetDistMaxRaw D2CommonOrdinal10188
#define PathGetDistMaxRaw D2CommonOrdinal10189
#define PathSetSquareCountdownRaw D2CommonOrdinal10190
#define PathGetSquareCountdownRaw D2CommonOrdinal10191
#define PathSetSearchReachRaw D2CommonOrdinal10192
#define PathStepFacingRaw D2CommonOrdinal10193
#define D2CommonPathGetRawXRaw D2CommonOrdinal10191Old106
#define D2CommonPathGetRawYRaw D2CommonOrdinal10192Old106
#define PathSetRawXRaw D2CommonOrdinal10196
#define PathSetRawYRaw D2CommonOrdinal10197
#define PathGetSavedStepsRaw D2CommonOrdinal10198
#define PathGetSavedStepXRaw D2CommonOrdinal10199
#define PathGetSavedStepYRaw D2CommonOrdinal10200
#define PathGetLineOfSightRaw D2CommonOrdinal10201
#define PathGetCachedCollisionRaw D2CommonOrdinal10202
#define PathSetFacingFreeRaw D2CommonOrdinal10203
#define PathClearKeptTargetRaw D2CommonOrdinal10204
#define PathSetStopDistanceRaw D2CommonOrdinal10205
#define PathGetStopDistanceRaw D2CommonOrdinal10206
#define PathSetTargetOffsetRaw D2CommonOrdinal10207
#define PathSetMovingRaw D2CommonOrdinal10208
#define PathTestMovingRaw D2CommonOrdinal10209
#define PathGetCollisionPatternByUnitRaw D2CommonOrdinal10210
#define PathSetCollisionPatternByUnitRaw D2CommonOrdinal10211
#define PathUnitSetPeriodicRecalcRaw D2CommonOrdinal10212
#define PathUnitPeriodicRecalcRaw D2CommonOrdinal10213
#define PathResetCollisionPatternRaw D2CommonOrdinal10214
#define StepGetSquareDirectionRaw D2CommonOrdinal10215
#define PathTurnToSquareRaw D2CommonOrdinal10216
#define PathSetRecalcBudgetRaw D2CommonOrdinal10217
#define PathGetRecalcBudgetRaw D2CommonOrdinal10218
#define PathAddRecalcBudgetRaw D2CommonOrdinal10219
#define PathDistanceSquaredRaw D2CommonOrdinal10220
#define PathFreeIfSetRaw D2CommonOrdinal10221
#define PathSetCollisionByTypeRaw D2CommonOrdinal10222
#define PathClearCollisionByTypeRaw D2CommonOrdinal10223
#define PathGetEndXRaw D2CommonOrdinal10224
#define PathGetEndYRaw D2CommonOrdinal10225
#define StepUnitWalkRaw D2CommonOrdinal10226
#define StepUnitTestAtTargetRaw D2CommonOrdinal10227
#define PathClearIfExistsRaw D2CommonOrdinal10228
#define StepTeleportUnitRaw D2CommonOrdinal10229
#define StepTeleportUnitForceRecalcRaw D2CommonOrdinal10230
#define StepPlaceUnitRaw D2CommonOrdinal10231
#define StepMoveUnitRaw D2CommonOrdinal10232
#define StepSnapToSquareRaw D2CommonOrdinal10233
#define StepTestSquareCrossedRaw D2CommonOrdinal10234
#define StepRideHorseRaw D2CommonOrdinal10235
#define StepUnitRecalcPathRaw D2CommonOrdinal10236
#define PathTestHasMoreStepsRaw D2CommonOrdinal10237
#define D2CommonPathNothingFirstRaw D2CommonOrdinal10235Old106
#define PathNothingZeroRaw D2CommonOrdinal10239
#define INVENTORYCreateRaw D2CommonOrdinal10240
#define INVENTORYDestroyRaw D2CommonOrdinal10241
#define INVENTORYAddItemRaw D2CommonOrdinal10242
#define INVENTORYRemoveItemRaw D2CommonOrdinal10243
#define INVENTORYTestHasItemRaw D2CommonOrdinal10244
#define INVENTORYFindFreeSpaceRaw D2CommonOrdinal10245
#define INVENTORYPlaceItemRaw D2CommonOrdinal10246
#define INVENTORYTestPlaceAtRaw D2CommonOrdinal10247
#define INVENTORYTestSwapAtRaw D2CommonOrdinal10248
#define INVENTORYPlaceItemAtRaw D2CommonOrdinal10249
#define INVENTORYRemoveItemAtRaw D2CommonOrdinal10250
#define INVENTORYClearGridRaw D2CommonOrdinal10251
#define INVENTORYGetItemAtRaw D2CommonOrdinal10252
#define INVENTORYSetLocSlotRaw D2CommonOrdinal10253
#define INVENTORYClearLocSlotRaw D2CommonOrdinal10254
#define INVENTORYGetEquipFieldRaw D2CommonOrdinal10255
#define INVENTORYTestEquipCompatRaw D2CommonOrdinal10256
#define INVENTORYGetLocSlotRaw D2CommonOrdinal10257
#define INVENTORYFindEquippedMatchRaw D2CommonOrdinal10258
#define INVENTORYGetBodyLocItemRaw D2CommonOrdinal10259
#define INVENTORYFindSlotIndexRaw D2CommonOrdinal10260
#define INVENTORYSetCursorItemRaw D2CommonOrdinal10261
#define INVENTORYGetCursorItemRaw D2CommonOrdinal10262
#define INVENTORYFindGridStackRaw D2CommonOrdinal10263
#define INVENTORYFindEquippedStackRaw D2CommonOrdinal10264
#define INVENTORYFindGridBookRaw D2CommonOrdinal10265
#define INVENTORYPlaceBeltItemRaw D2CommonOrdinal10266
#define INVENTORYClearBeltSlotRaw D2CommonOrdinal10267
#define INVENTORYTestItemFitsRaw D2CommonOrdinal10268
#define INVENTORYFindBeltSlotRaw D2CommonOrdinal10269
#define INVENTORYAddBeltItemRaw D2CommonOrdinal10270
#define INVENTORYGetBeltSlotRaw D2CommonOrdinal10271
#define INVENTORYGetBeltSlotForRaw D2CommonOrdinal10272
#define INVENTORYFindShieldInHandsRaw D2CommonOrdinal10273
#define INVENTORYGetWeaponRaw D2CommonOrdinal10274
#define INVENTORYTestTorsoArmorWornRaw D2CommonOrdinal10275
#define INVENTORYTestSlotFitsRaw D2CommonOrdinal10276
#define INVENTORYGetCategoryListHeadRaw D2CommonOrdinal10277
#define INVENTORYGetCategoryListHeadAltRaw D2CommonOrdinal10278
#define INVENTORYClearCategoryListRaw D2CommonOrdinal10279
#define INVENTORYGetDeltaListHeadRaw D2CommonOrdinal10280
#define INVENTORYClearDeltaListRaw D2CommonOrdinal10281
#define INVENTORYAddDeltaNodeRaw D2CommonOrdinal10283
#define INVENTORYGetCategoryListCountRaw D2CommonOrdinal10284
#define INVENTORYFindGridItemByTypeRaw D2CommonOrdinal10285
#define INVENTORYFindEquippedByTypeRaw D2CommonOrdinal10286
#define INVENTORYFindEquippedByCodeRaw D2CommonOrdinal10287
#define INVENTORYCountEquippedSetItemsRaw D2CommonOrdinal10288
#define INVENTORYOfferAddDeltaRaw D2CommonOrdinal10289
#define INVENTORYOfferRemoveDeltaRaw D2CommonOrdinal10290
#define INVENTORYTestCanEquipSlotRaw D2CommonOrdinal10291
#define INVENTORYSetOwnerIdRaw D2CommonOrdinal10292
#define INVENTORYGetOwnerIdRaw D2CommonOrdinal10293
#define INVENTORYAppendTrackedNodeRaw D2CommonOrdinal10294
#define INVENTORYRemoveTrackedNodeRaw D2CommonOrdinal10295
#define INVENTORYGetTrackedListHeadRaw D2CommonOrdinal10296
#define INVENTORYGetTrackedListCountRaw D2CommonOrdinal10297
#define INVENTORYWriteSaveHeaderItemsRaw D2CommonOrdinal10298
#define INVENTORYTestBodyLocPlaceRaw D2CommonOrdinal10299
#define INVENTORYCountFreeCellsRaw D2CommonOrdinal10301
#define INVENTORYTestTradeSpaceRaw D2CommonOrdinal10302
#define INVENTORYNothingRaw D2CommonOrdinal10303
#define INVENTORYNodeGetNextRaw D2CommonOrdinal10304
#define INVENTORYNodeGetKeyARaw D2CommonOrdinal10305
#define INVENTORYNodeGetItemIdRaw D2CommonOrdinal10306
#define INVENTORYNodeGetCategoryRaw D2CommonOrdinal10307
#define INVENTORYNodeSetAcceptedIfWeaponRaw D2CommonOrdinal10308
#define INVENTORYNodeGetAcceptedRaw D2CommonOrdinal10309
#define INVENTORYListFindNodeRaw D2CommonOrdinal10310
#define INVENTORYNodeGetKeyBRaw D2CommonOrdinal10311
#define INVENTORYNodeGetDeltaItemIdRaw D2CommonOrdinal10312
#define INVENTORYNodeGetTrackedNextRaw D2CommonOrdinal10313
#define INVENTORYNodeGetTrackedKeyRaw D2CommonOrdinal10314
#define INVENTORYNodeGetTrackedDataRaw D2CommonOrdinal10315
#define INVENTORYNodeGetTrackedFlagRaw D2CommonOrdinal10316
#define UnitTestMonsterCombinedFlagRaw D2CommonOrdinal10317
#define UnitTestModeGroupRaw D2CommonOrdinal10318
#define UnitGetThreeIfInModeGroupRaw D2CommonOrdinal10319
#define UnitGetFirstSkillRaw D2CommonOrdinal10320
#define UnitGetLeftSkillRaw D2CommonOrdinal10321
#define UnitGetRightSkillRaw D2CommonOrdinal10322
#define UnitGetSkillThirdCachedRaw D2CommonOrdinal10323
#define UnitSetSkillThirdCachedRaw D2CommonOrdinal10324
#define UnitSetAnimRecordRaw D2CommonOrdinal10325
#define UnitGetXRaw D2CommonOrdinal10326
#define UnitGetXFixedRaw D2CommonOrdinal10327
#define UnitSetXRaw D2CommonOrdinal10328
#define UnitGetYRaw D2CommonOrdinal10329
#define UnitGetYFixedRaw D2CommonOrdinal10330
#define UnitSetYRaw D2CommonOrdinal10331
#define UnitGetPositionRaw D2CommonOrdinal10332
#define UnitGetScreenXRaw D2CommonOrdinal10333
#define UnitGetScreenYRaw D2CommonOrdinal10334
#define UnitGetScreenPositionRaw D2CommonOrdinal10335
#define UnitGetSizeXRaw D2CommonOrdinal10336
#define UnitGetSizeYRaw D2CommonOrdinal10337
#define UnitGetTypeFlagsRaw D2CommonOrdinal10338
#define UnitCalcGoldBankLimitRaw D2CommonOrdinal10339
#define UnitSetScreenXRaw D2CommonOrdinal10340
#define UnitSetScreenYRaw D2CommonOrdinal10341
#define UnitGetPathRoomRaw D2CommonOrdinal10342
#define UnitClearPathRoomRaw D2CommonOrdinal10343
#define UnitSetTargetRaw D2CommonOrdinal10344
#define UnitGetTargetTypeRaw D2CommonOrdinal10345
#define UnitGetTargetIdRaw D2CommonOrdinal10346
#define UnitSetTargetStrictRaw D2CommonOrdinal10347
#define UnitSetModeRaw D2CommonOrdinal10348
#define UnitInitModeAnimRaw D2CommonOrdinal10349
#define UnitInitPositionRaw D2CommonOrdinal10350
#define UnitSetCollisionRaw D2CommonOrdinal10351
#define UnitClearCollisionRaw D2CommonOrdinal10352
#define UnitGetObjectNameOffsetRaw D2CommonOrdinal10353
#define UnitGetLookupBytesRaw D2CommonOrdinal10354
#define UnitGetRoomChangedRaw D2CommonOrdinal10355
#define UnitSetRoomChangedRaw D2CommonOrdinal10356
#define UnitSetChangedRaw D2CommonOrdinal10357
#define UnitFindSkillByTypeRaw D2CommonOrdinal10358
#define UnitTestMonsterSoftRaw D2CommonOrdinal10359
#define UnitGetWeaponNumberRaw D2CommonOrdinal10360
#define UnitTestPositionClearRaw D2CommonOrdinal10361
#define UnitTestLineBlockedRaw D2CommonOrdinal10362
#define UnitTestLineBlockedIgnoringRaw D2CommonOrdinal10363
#define UnitTestLineBlockedToPointRaw D2CommonOrdinal10364
#define UnitGetStateByteRaw D2CommonOrdinal10365
#define UnitGetItemFlagsWordRaw D2CommonOrdinal10366
#define UnitGetItemCodeValueRaw D2CommonOrdinal10367
#define UnitCalcLifePercentRaw D2CommonOrdinal10368
#define UnitGetAnimModeRaw D2CommonOrdinal10369
#define UnitSetAnimModeRaw D2CommonOrdinal10370
#define UnitInitAnimStateRaw D2CommonOrdinal10371
#define UnitSetAnimSequencePosRaw D2CommonOrdinal10372
#define UnitStepAnimStateRaw D2CommonOrdinal10373
#define UnitStepAnimPosRaw D2CommonOrdinal10374
#define UnitStepAnimPosToRaw D2CommonOrdinal10375
#define UnitUpdateAnimRateRaw D2CommonOrdinal10376
#define UnitSetMissileAnimRateRaw D2CommonOrdinal10377
#define UnitTestAnimCompleteRaw D2CommonOrdinal10378
#define UnitGetAnimFrameAndCountRaw D2CommonOrdinal10379
#define UnitGetAnimPosAndLengthRaw D2CommonOrdinal10380
#define UnitSetAnimEventFlagByteRaw D2CommonOrdinal10381
#define UnitGetAnimFrameByteRaw D2CommonOrdinal10382
#define UnitTakeLightRaw D2CommonOrdinal10383
#define AddUnitToRoomRaw D2CommonOrdinal10384
#define UnitRoomAddToChangedListRaw D2CommonOrdinal10385
#define UnitRoomRemoveUnitRaw D2CommonOrdinal10386
#define UnitRoomRemoveFromChangedListRaw D2CommonOrdinal10387
#define UnitRoomSortByTileYRaw D2CommonOrdinal10388
#define UnitRoomTestUnitInRoomRaw D2CommonOrdinal10389
#define UnitRoomLeaveRaw D2CommonOrdinal10390
#define UnitRoomClearChangedListRaw D2CommonOrdinal10391
#define UnitIsDoorRaw D2CommonOrdinal10392
#define UnitTestObjectSubclassBitZeroRaw D2CommonOrdinal10393
#define UnitGetObjectClassInfoPtrRaw D2CommonOrdinal10394
#define UnitGetObjectShrineRaw D2CommonOrdinal10395
#define UnitSetObjectShrineRaw D2CommonOrdinal10396
#define UnitGetProximityMetricRaw D2CommonOrdinal10397
#define UnitUtilGetDistanceRaw D2CommonOrdinal10398
#define UnitCalcEdgeDistanceRaw D2CommonOrdinal10399
#define UnitUtilIsWithinRangeRaw D2CommonOrdinal10400
#define UnitFindsInitRaw D2CommonOrdinal10401
#define UnitFindsFreeArrayRaw D2CommonOrdinal10402
#define UnitFindsFindUnitsRaw D2CommonOrdinal10403
#define UnitFindsTestUnitRaw D2CommonOrdinal10404
#define UnitFindsSearchRoomRaw D2CommonOrdinal10405
#define UnitUtilFindOverlappingUnitRaw D2CommonOrdinal10406
#define UnitUtilFindUnitAtPointRaw D2CommonOrdinal10407
#define UnitFindsTestRoomsNearRaw D2CommonOrdinal10408
#define UnitGetInvRecordIndexRaw D2CommonOrdinal10409
#define UnitTestObjectHasCollisionRaw D2CommonOrdinal10410
#define UnitGetDistanceXRaw D2CommonOrdinal10411
#define UnitGetDistanceYRaw D2CommonOrdinal10412
#define UnitPathSetExtraRaw D2CommonOrdinal10413
#define UnitSyncPositionRaw D2CommonOrdinal10414
#define UnitSetLinkedUnitRaw D2CommonOrdinal10415
#define UnitSetLinkedUnitIdsRaw D2CommonOrdinal10416
#define UnitSetSecondLinkedUnitRaw D2CommonOrdinal10417
#define UnitSetPositionExtraRaw D2CommonOrdinal10418
#define UnitUtilSetTestCallbackRaw D2CommonOrdinal10419
#define UnitCreatePlrInfoRaw D2CommonOrdinal10420
#define UnitFreePlrInfoRaw D2CommonOrdinal10421
#define UnitSetPlayerNameRaw D2CommonOrdinal10422
#define UnitGetPlayerNameRaw D2CommonOrdinal10423
#define UnitGetPlrInfoRaw D2CommonOrdinal10424
#define UnitSetPlayerLevelBitsRaw D2CommonOrdinal10425
#define UnitGetPlayerLevelBitsRaw D2CommonOrdinal10426
#define UnitGetObjectFlagsRaw D2CommonOrdinal10427
#define UnitSetObjectFlagsRaw D2CommonOrdinal10428
#define UnitTestObjectFlagsRaw D2CommonOrdinal10429
#define UnitGetOverlayHeightClassRaw D2CommonOrdinal10430
#define UnitCalcArmorClassWithBonusRaw D2CommonOrdinal10431
#define UnitGetAttackerIndexedValueRaw D2CommonOrdinal10432
#define UnitGetActiveWeaponRaw D2CommonOrdinal10434
#define UnitGetWClassModeValueRaw D2CommonOrdinal10436
#define UnitAddAnimOverlayRaw D2CommonOrdinal10437
#define UnitGetCombinedStatDeltaRaw D2CommonOrdinal10438
#define UnitCalcGoldLimitRaw D2CommonOrdinal10439
#define UnitApplyPrimaryWeaponSwapRaw D2CommonOrdinal10440
#define UnitApplyEquipStatSwapRaw D2CommonOrdinal10441
#define UnitTestEquipSlotConflictRaw D2CommonOrdinal10442
#define UnitSyncPlayerRightSkillRaw D2CommonOrdinal10443
#define UnitSyncPlayerLeftSkillRaw D2CommonOrdinal10444
#define UnitGetPlayerRightSkillRaw D2CommonOrdinal10447
#define UnitGetPlayerLeftSkillRaw D2CommonOrdinal10448
#define UnitSetPlayerWeaponIdRaw D2CommonOrdinal10455
#define UnitGetPlayerWeaponIdRaw D2CommonOrdinal10456
#define UnitGetPathFlagByteRaw D2CommonOrdinal10457
#define UnitSetObjectLinksRaw D2CommonOrdinal10458
#define UnitGetObjectLinksRaw D2CommonOrdinal10459
#define UnitAllocAuxBlockRaw D2CommonOrdinal10460
#define UnitFreeAuxBlockRaw D2CommonOrdinal10461
#define StatsListSetValueARaw D2CommonOrdinal10463
#define StatsListAddValueRaw D2CommonOrdinal10464
#define StatsListSetValueBRaw D2CommonOrdinal10465
#define StatsListGetValueARaw D2CommonOrdinal10466
#define StatsContainerGetEntryRaw D2CommonOrdinal10467
#define StatsListResetRaw D2CommonOrdinal10468
#define StatsUnitFreeListsRaw D2CommonOrdinal10469
#define StatsAllocListRaw D2CommonOrdinal10470
#define StatsGetListSourceTypeRaw D2CommonOrdinal10471
#define StatsGetListSourceIdRaw D2CommonOrdinal10472
#define StatsGetListEndFrameRaw D2CommonOrdinal10473
#define StatsUnitUnlinkListRaw D2CommonOrdinal10474
#define StatsUnitLinkListRaw D2CommonOrdinal10475
#define StatsSetListEndFrameRaw D2CommonOrdinal10476
#define StatsSetListRemoveCallbackRaw D2CommonOrdinal10477
#define StatsSetListStateRaw D2CommonOrdinal10478
#define StatsGetListStateRaw D2CommonOrdinal10479
#define StatsFindListByStateRaw D2CommonOrdinal10480
#define StatsFindListByMaskRaw D2CommonOrdinal10481
#define StatsListFreeRaw D2CommonOrdinal10485
#define StatsUnitSetActiveStateBitRaw D2CommonOrdinal10486
#define StatsGetStateRaw D2CommonOrdinal10487
#define StatsUnitSetActiveStateValueRaw D2CommonOrdinal10488
#define StatsUnitTestActiveStateBitRaw D2CommonOrdinal10489
#define StatsUnitTestAnyActiveStateRaw D2CommonOrdinal10490
#define StatsUnitClearActiveStatesRaw D2CommonOrdinal10491
#define StatsUnitCommitPendingFlagsRaw D2CommonOrdinal10493
#define StatsUnitGetPendingFlagsRaw D2CommonOrdinal10494
#define StatsGetFiveRaw D2CommonOrdinal10495
#define StatsTestStateInOverlayGroupRaw D2CommonOrdinal10496
#define StatsTestStateSharedListRaw D2CommonOrdinal10497
#define StatsTestStateSharedListBaseRaw D2CommonOrdinal10498
#define StatsTestStateStoresStatRaw D2CommonOrdinal10499
#define StatsUnitTestHasActionRaw D2CommonOrdinal10502
#define StatsUnitTestOverlayGroupRaw D2CommonOrdinal10503
#define StatsTestStatePassesOnRaw D2CommonOrdinal10504
#define StatsTestStateSendsValueRaw D2CommonOrdinal10505
#define StatsTestStateSendsTwoValuesRaw D2CommonOrdinal10506
#define StatsTestStateSetAllRaw D2CommonOrdinal10507
#define StatsTestStateSetNoneARaw D2CommonOrdinal10508
#define StatsTestStateSetNoneBRaw D2CommonOrdinal10509
#define StatsUnitGetZeroRaw D2CommonOrdinal10510
#define StatsUnitClearFieldEcRaw D2CommonOrdinal10511
#define StatsUnitCallChangedRaw D2CommonOrdinal10512
#define StatsUnitCallChangedAllRaw D2CommonOrdinal10513
#define StatsUnitClampToMaxRaw D2CommonOrdinal10514
#define StatsUnitFreeStateListsRaw D2CommonOrdinal10515
#define StatsUnitExpireListsRaw D2CommonOrdinal10516
#define StatsUnitSetValueRaw D2CommonOrdinal10517
#define StatsUnitAddValueRaw D2CommonOrdinal10518
#define StatsUnitGetValueRaw D2CommonOrdinal10519
#define StatsGetTotalValueRaw D2CommonOrdinal10520
#define StatsUnitGetBaseValueRaw D2CommonOrdinal10521
#define StatsUnitGetBonusValueRaw D2CommonOrdinal10522
#define StatsUnitApplyDyeRaw D2CommonOrdinal10523
#define StatsUnitRemoveDyeRaw D2CommonOrdinal10524
#define StatsUnitRebuildExportRaw D2CommonOrdinal10525
#define StatsUnitAllocStatsRaw D2CommonOrdinal10526
#define StatsUnitFreeStatsRaw D2CommonOrdinal10527
#define StatsSetListEndFrameSecondRaw D2CommonOrdinal10528
#define StatsGetGlobalListEndFrameRaw D2CommonOrdinal10529
#define StatsTestHasOverlayRaw D2CommonOrdinal10530
#define StatsListSetValuePackedRaw D2CommonOrdinal10531
#define StatsListGetValueBRaw D2CommonOrdinal10532
#define StatsUnitClearHasOverlayRaw D2CommonOrdinal10533
#define StatsUnitSetHasOverlayRaw D2CommonOrdinal10534
#define StatsTestModifyingRaw D2CommonOrdinal10535
#define StatsUnitTestLightColorRaw D2CommonOrdinal10536
#define StatsUnitTestToHitRaisedRaw D2CommonOrdinal10537
#define StatsUnitTestDamageRaisedRaw D2CommonOrdinal10538
#define StatsUnitTestArmorClassRaisedRaw D2CommonOrdinal10539
#define StatsUnitTestFireResistRaisedRaw D2CommonOrdinal10540
#define StatsUnitTestColdResistRaisedRaw D2CommonOrdinal10541
#define StatsUnitTestLightResistRaisedRaw D2CommonOrdinal10542
#define StatsUnitTestPoisonResistRaisedRaw D2CommonOrdinal10543
#define StatsUnitTestToHitLoweredRaw D2CommonOrdinal10544
#define StatsUnitTestDamageLoweredRaw D2CommonOrdinal10545
#define StatsUnitTestArmorClassLoweredRaw D2CommonOrdinal10546
#define StatsUnitTestFireResistLoweredRaw D2CommonOrdinal10547
#define StatsUnitTestColdResistLoweredRaw D2CommonOrdinal10548
#define StatsUnitTestLightResistLoweredRaw D2CommonOrdinal10549
#define StatsUnitTestPoisonResistLoweredRaw D2CommonOrdinal10550
#define StatsUnitTestMatchStateRaw D2CommonOrdinal10551
#define StatsUnitTestOwnedStateRaw D2CommonOrdinal10552
#define StatsTestStateOwnedRaw D2CommonOrdinal10553
#define StatsUnitTestStateKeptRaw D2CommonOrdinal10554
#define StatsUnitTestStateGroupARaw D2CommonOrdinal10555
#define StatsTestStateGroupARaw D2CommonOrdinal10556
#define StatsUnitTestStateGroupBRaw D2CommonOrdinal10557
#define StatsTestStateGroupBRaw D2CommonOrdinal10558
#define StatsUnitTestRegenBaseOnlyRaw D2CommonOrdinal10559
#define StatsUnitTestStateGroupCRaw D2CommonOrdinal10560
#define StatsUnitTestNoColorsRaw D2CommonOrdinal10561
#define StatsUnitGetAlignmentRaw D2CommonOrdinal10562
#define StatsUnitsTestSameAlignmentRaw D2CommonOrdinal10563
#define StatsUnitCalcMaxHpRaw D2CommonOrdinal10564
#define StatsUnitCalcMaxManaRaw D2CommonOrdinal10565
#define StatsUnitCalcMaxStaminaRaw D2CommonOrdinal10566
#define StatsUnitCalcMaxDurabilityRaw D2CommonOrdinal10567
#define StatsUnitCalcMaxDamageRaw D2CommonOrdinal10568
#define StatsUnitCalcMinDamageRaw D2CommonOrdinal10569
#define StatsUnitCalcArmorClassRaw D2CommonOrdinal10572
#define D2CommonExcelParseRecordsRaw D2CommonOrdinal10549Old106
#define D2CommonExcelOpenRaw D2CommonOrdinal10550Old106
#define D2CommonExcelFileFreeRaw D2CommonOrdinal10551Old106
#define D2CommonExcelFileGetRowCountRaw D2CommonOrdinal10552Old106
#define DataTblsFreeAllRaw D2CommonOrdinal10575
#define DataTblsLoadAllRaw D2CommonOrdinal10576
#define DataTblsLoadExcelFileRaw D2CommonOrdinal10577
#define DataTblsAllocAndTokenizeRaw D2CommonOrdinal10578
#define DataTblsFreeBlockRaw D2CommonOrdinal10579
#define D2CommonDataTblsNothingRaw D2CommonOrdinal10558Old106
#define DataTblsGetCharStatsRaw D2CommonOrdinal10581
#define MonsterTblsGetStatsRaw D2CommonOrdinal10582
#define MissileTblsGetMissileRaw D2CommonOrdinal10589
#define MissileTblsGetVelRaw D2CommonOrdinal10590
#define OverlayTblsGetOverlayRaw D2CommonOrdinal10591
#define MonsterTblsGetRunRaw D2CommonOrdinal10592
#define DataTblsGetCharStatsTxtRaw D2CommonOrdinal10593
#define DataTblsGetSkillRaw D2CommonOrdinal10594
#define DataTblsGetSkillCountRaw D2CommonOrdinal10595
#define D2CommonArenaGetZeroRaw D2CommonOrdinal10568Old106
#define ItemTblsGetItemStatsDescRaw D2CommonOrdinal10599
#define ItemTblsGetItemStatsRaw D2CommonOrdinal10600
#define ItemTblsFindItemByCodeRaw D2CommonOrdinal10601
#define ItemTblsFindItemIndexByCodeRaw D2CommonOrdinal10602
#define ItemTblsGetMagicAffixDescRaw D2CommonOrdinal10603
#define ItemTblsGetMagicAffixRaw D2CommonOrdinal10604
#define ItemTblsGetRareAffixDescRaw D2CommonOrdinal10605
#define ItemTblsGetRareAffixRaw D2CommonOrdinal10606
#define ItemTblsGetUniqueItemDescRaw D2CommonOrdinal10607
#define ItemTblsGetUniqueItemRaw D2CommonOrdinal10608
#define ItemTblsGetSetItemDescRaw D2CommonOrdinal10609
#define ItemTblsGetSetItemRaw D2CommonOrdinal10610
#define ItemTblsGetQualityItemDescRaw D2CommonOrdinal10611
#define ItemTblsGetQualityItemRaw D2CommonOrdinal10612
#define ItemTblsGetLowQualityItemDescRaw D2CommonOrdinal10613
#define ItemTblsGetLowQualityItemRaw D2CommonOrdinal10614
#define ItemTblsGetGemDescRaw D2CommonOrdinal10615
#define ItemTblsGetGemRaw D2CommonOrdinal10616
#define ItemTblsGetBookDescRaw D2CommonOrdinal10617
#define ItemTblsGetBookRaw D2CommonOrdinal10618
#define ItemTblsGetItemRatioDescRaw D2CommonOrdinal10622
#define ItemTblsGetItemRatioRaw D2CommonOrdinal10623
#define ObjTblsGetShrineRaw D2CommonOrdinal10624
#define ObjTblsGetShrineCountRaw D2CommonOrdinal10625
#define ObjTblsGetObjectRaw D2CommonOrdinal10626
#define ObjTblsGetObjGroupRaw D2CommonOrdinal10627
#define DataTblsGetExperienceRaw D2CommonOrdinal10628
#define DataTblsGetMaxLevelRaw D2CommonOrdinal10629
#define DataTblsGetLevelFromExperienceRaw D2CommonOrdinal10630
#define LvlTblsGetLevelDataRaw D2CommonOrdinal10631
#define LvlTblsGetRainRaw D2CommonOrdinal10632
#define LvlTblsGetMudRaw D2CommonOrdinal10633
#define LvlTblsGetNoPerRaw D2CommonOrdinal10634
#define InvTblsGetInvRectRaw D2CommonOrdinal10635
#define InvTblsGetGridRaw D2CommonOrdinal10636
#define InvTblsGetBodyLocRaw D2CommonOrdinal10637
#define BeltTblsGetBeltRaw D2CommonOrdinal10638
#define BeltTblsGetBoxRaw D2CommonOrdinal10639
#define AnimTblsSetUnitAnimSpeedRaw D2CommonOrdinal10640
#define AnimTblsGetAnimInfoRaw D2CommonOrdinal10641
#define MonsterTblsSetVelocityRaw D2CommonOrdinal10642
#define TokTblsGetPlayerDescRaw D2CommonOrdinal10643
#define TokTblsGetMonsterDescRaw D2CommonOrdinal10644
#define TokTblsGetObjectDescRaw D2CommonOrdinal10645
#define TokTblsGetPlayerTokenRaw D2CommonOrdinal10646
#define TokTblsGetMonsterTokenRaw D2CommonOrdinal10647
#define TokTblsGetObjectTokenRaw D2CommonOrdinal10648
#define TokTblsGetComponentRaw D2CommonOrdinal10649
#define TokTblsGetArmorRaw D2CommonOrdinal10650
#define MonsterTblsGetRandomUniqueTitleRaw D2CommonOrdinal10651
#define MonsterTblsGetRandomUniquePrefixRaw D2CommonOrdinal10652
#define MonsterTblsRollUniqueSuffixRaw D2CommonOrdinal10653
#define MonsterTblsRollUniqueAppellationRaw D2CommonOrdinal10654
#define MonsterTblsGetTreasureClassDescRaw D2CommonOrdinal10656
#define MonsterTblsGetTreasureClassRaw D2CommonOrdinal10657
#define MonsterTblsGetMonItemPercentDescRaw D2CommonOrdinal10662
#define MonsterTblsGetMonItemPercentRaw D2CommonOrdinal10663
#define ArenaGetCharTemplateCountRaw D2CommonOrdinal10664
#define ArenaGetCharTemplateRaw D2CommonOrdinal10665
#define ArenaGetCharTemplateClassRaw D2CommonOrdinal10666
#define TransformTblsWarnStubRaw D2CommonOrdinal10667
#define MonsterTblsGetSuperUniqueRaw D2CommonOrdinal10668
#define MonsterTblsTestSecondIsSelRaw D2CommonOrdinal10669
#define MonsterTblsTestNeverSelRaw D2CommonOrdinal10670
#define ItemTblsGetGambleItemsRaw D2CommonOrdinal10671
#define OverlayTblsGetFramesRaw D2CommonOrdinal10674
#define OverlayTblsGetPreDrawRaw D2CommonOrdinal10675
#define OverlayTblsGetXoffsetRaw D2CommonOrdinal10676
#define OverlayTblsGetYoffsetRaw D2CommonOrdinal10677
#define OverlayTblsGetTransRaw D2CommonOrdinal10678
#define OverlayTblsGetLightRaw D2CommonOrdinal10679
#define OverlayTblsGet1ofNRaw D2CommonOrdinal10680
#define OverlayTblsGetDirRaw D2CommonOrdinal10681
#define OverlayTblsGetAnimSequenceRaw D2CommonOrdinal10682
#define SequenceGetLengthFixedRaw D2CommonOrdinal10683
#define SequenceGetFrameCountRaw D2CommonOrdinal10684
#define TokTblsGetFrameDataRaw D2CommonOrdinal10685
#define TokTblsGetFrameClassRaw D2CommonOrdinal10686
#define ITEMSCreateItemDataRaw D2CommonOrdinal10687
#define ITEMSFreeItemDataRaw D2CommonOrdinal10688
#define ITEMSGetCategoryRaw D2CommonOrdinal10689
#define ITEMSSetCategoryRaw D2CommonOrdinal10690
#define ITEMSGetItemSeedRaw D2CommonOrdinal10691
#define ITEMSAdvanceItemSeedRaw D2CommonOrdinal10692
#define ITEMSGetItemSeedValueRaw D2CommonOrdinal10693
#define ITEMSSetItemSeedValueRaw D2CommonOrdinal10694
#define ITEMSDataGetModTypeRaw D2CommonOrdinal10695
#define ITEMSDataSetModTypeRaw D2CommonOrdinal10696
#define ITEMSDataGetMagicPrefixAtRaw D2CommonOrdinal10699
#define ITEMSDataSetMagicPrefixAtRaw D2CommonOrdinal10700
#define ITEMSDataGetMagicSuffixAtRaw D2CommonOrdinal10701
#define ITEMSDataSetMagicSuffixAtRaw D2CommonOrdinal10702
#define ITEMSDataGetRarePrefixRaw D2CommonOrdinal10703
#define ITEMSDataSetRarePrefixRaw D2CommonOrdinal10704
#define ITEMSDataGetRareSuffixRaw D2CommonOrdinal10705
#define ITEMSDataSetRareSuffixRaw D2CommonOrdinal10706
#define ITEMSDataTestFlagsDebugRaw D2CommonOrdinal10707
#define ITEMSDataSetFlagsRaw D2CommonOrdinal10708
#define ITEMSDataGetFlagsRaw D2CommonOrdinal10709
#define ITEMSDataTestCmdFlagsRaw D2CommonOrdinal10710
#define ITEMSDataSetCmdFlagsRaw D2CommonOrdinal10711
#define ITEMSDataGetCmdFlagsRaw D2CommonOrdinal10712
#define ITEMSDataSetMagicPrefixRaw D2CommonOrdinal10713
#define ITEMSDataGetMagicPrefixRaw D2CommonOrdinal10714
#define ITEMSDataSetMagicSuffixRaw D2CommonOrdinal10715
#define ITEMSDataGetMagicSuffixRaw D2CommonOrdinal10716
#define ITEMSGetLevelIdRaw D2CommonOrdinal10717
#define ITEMSSetLevelIdRaw D2CommonOrdinal10718
#define ITEMSDataGetPageRaw D2CommonOrdinal10719
#define ITEMSDataSetPageRaw D2CommonOrdinal10720
#define ITEMSDataGetSwapPageRaw D2CommonOrdinal10721
#define ITEMSDataSetSwapPageRaw D2CommonOrdinal10722
#define ITEMSGetNameBufferRaw D2CommonOrdinal10723
#define ITEMSSetNameBufferRaw D2CommonOrdinal10724
#define ITEMSDataGetEarLevelRaw D2CommonOrdinal10725
#define ITEMSDataSetEarLevelRaw D2CommonOrdinal10726
#define ITEMSDataGetGfxIndexRaw D2CommonOrdinal10727
#define ITEMSDataSetGfxIndexRaw D2CommonOrdinal10728
#define D2CommonITEMSIsWeaponRaw D2CommonOrdinal10687Old106
#define D2CommonITEMSIsWeaponNoCheckRaw D2CommonOrdinal10688Old106
#define ITEMSDataGetUniqueOrSetRowRaw D2CommonOrdinal10732
#define ITEMSDataSetUniqueOrSetRowRaw D2CommonOrdinal10733
#define ITEMSDataSetOwnerIdRaw D2CommonOrdinal10734
#define ITEMSDataGetOwnerIdRaw D2CommonOrdinal10735
#define ITEMSAutoStacksRaw D2CommonOrdinal10785
#define ITEMSAutoStacksByIndexRaw D2CommonOrdinal10784
#define ITEMSTestHasBodyLocRaw D2CommonOrdinal10736
#define D2CommonITEMSIsMiscellaneousNoCheckRaw D2CommonOrdinal10872
#define ITEMSCurGemSocketsRaw D2CommonOrdinal10816
#define ITEMSGemApplyTypeRaw D2CommonOrdinal10820
#define D2CommonITEMSGetZeroBRaw D2CommonOrdinal10699Old106
#define D2CommonITEMSGetConstantFiveRaw D2CommonOrdinal10700Old106
#define ITEMSTestSellableRaw D2CommonOrdinal10740
#define ITEMSGetTypeWClassRaw D2CommonOrdinal10744
#define ITEMSGetTypeTwoHandedWClassRaw D2CommonOrdinal10745
#define ITEMSGetTypeCodeRaw D2CommonOrdinal10746
#define ITEMSGetTypeAlternateGfxOrCodeRaw D2CommonOrdinal10747
#define ITEMSGetTypeComponentRaw D2CommonOrdinal10748
#define ITEMSGetTypeInvWidthHeightRaw D2CommonOrdinal10749
#define ITEMSGetTypeBodyLocsRaw D2CommonOrdinal10750
#define ITEMSGetTypeRaw D2CommonOrdinal10751
#define ITEMSGetTypeNoCheckRaw D2CommonOrdinal10752
#define ITEMSGetTypeLevelRaw D2CommonOrdinal10753
#define ITEMSMaskFlagsRaw D2CommonOrdinal10754
#define ITEMSSetOrClearFlagsRaw D2CommonOrdinal10755
#define ITEMSTestFitsInventorySpaceRaw D2CommonOrdinal10756
#define ITEMSGetRequiredLevelRaw D2CommonOrdinal10757
#define ITEMSTestTypeBodyLocEqualRaw D2CommonOrdinal10758
#define ITEMSGetTypeThrowableRaw D2CommonOrdinal10759
#define ITEMSGetTypeMissileTypeRaw D2CommonOrdinal10760
#define ITEMSGetTypeRangeAdderRaw D2CommonOrdinal10761
#define ITEMSGetTypeThrowableNoCheckRaw D2CommonOrdinal10762
#define ITEMSTestTypeWClassEqualNoCheckRaw D2CommonOrdinal10763
#define ITEMSTestTypeWClassEqualRaw D2CommonOrdinal10764
#define ITEMSGemApplyTypeByIndexRaw D2CommonOrdinal10819
#define ITEMSGetIndexInSetRaw D2CommonOrdinal10837
#define ITEMSGetTypeTwoHandedRaw D2CommonOrdinal10765
#define ITEMSGetTypeTwoHandedNoCheckRaw D2CommonOrdinal10766
#define ITEMSGetTypeStackableRaw D2CommonOrdinal10767
#define ITEMSGetTypeBeltRaw D2CommonOrdinal10768
#define ITEMSTestTypeGroupMatchRaw D2CommonOrdinal10769
#define ITEMSTestAutobeltOrFitsRaw D2CommonOrdinal10770
#define ITEMSGetTypeUseableRaw D2CommonOrdinal10771
#define ITEMSGetTypeUniqueRaw D2CommonOrdinal10772
#define ITEMSGetTypeQuestRaw D2CommonOrdinal10773
#define ITEMSTestTypeSellableNoCheckRaw D2CommonOrdinal10774
#define ITEMSGetPriceRaw D2CommonOrdinal10775
#define ITEMSCountUnidentifiedRaw D2CommonOrdinal10776
#define ITEMSTestRepairableRaw D2CommonOrdinal10777
#define ITEMSTestTypeIdentifiableRaw D2CommonOrdinal10778
#define ITEMSGetTranslateTblFirstRaw D2CommonOrdinal10779
#define ITEMSGetTypeMaxStackNoCheckRaw D2CommonOrdinal10794
#define ITEMSGetTypeMaxStackRaw D2CommonOrdinal10795
#define ITEMSGetTypeMinStackNoCheckRaw D2CommonOrdinal10796
#define ITEMSGetTypeMinStackRaw D2CommonOrdinal10797
#define ITEMSTestTypeBitfieldFourthBitRaw D2CommonOrdinal10800
#define ITEMSTestTypeBitfieldThirdBitRaw D2CommonOrdinal10801
#define ITEMSTestTypeBitfieldSecondBitRaw D2CommonOrdinal10802
#define ITEMSTestTypeBitfieldFirstBitRaw D2CommonOrdinal10803
#define ITEMSGetSpellIconRaw D2CommonOrdinal10804
#define ITEMSGetTypeDurWarningRaw D2CommonOrdinal10805
#define ITEMSGetTypeQntWarningRaw D2CommonOrdinal10806
#define ITEMSGetTypeStrBonusRaw D2CommonOrdinal10807
#define ITEMSGetTypeDexBonusRaw D2CommonOrdinal10808
#define ITEMSGetTypeHasInvNoCheckRaw D2CommonOrdinal10809
#define ITEMSGetTypeHasInvRaw D2CommonOrdinal10810
#define ITEMSTestTypeHasDurabilityRaw D2CommonOrdinal10811
#define ITEMSTestKeepsRolledQualityRaw D2CommonOrdinal10812
#define ITEMSGetTypeGemSocketsNoCheckRaw D2CommonOrdinal10814
#define ITEMSGetTypeGemSocketsRaw D2CommonOrdinal10815
#define ITEMSGetWClassIndexRaw D2CommonOrdinal10823
#define ITEMSTestTypeTransmogrifyNoCheckRaw D2CommonOrdinal10824
#define ITEMSTestTypeTransmogrifyRaw D2CommonOrdinal10825
#define ITEMSTestModTypeMagicOrAboveRaw D2CommonOrdinal10826
#define ITEMSGetTypeHitClassRaw D2CommonOrdinal10827
#define ITEMSTestOneOrTwoHandedRaw D2CommonOrdinal10828
#define ITEMSGetColorTransformRaw D2CommonOrdinal10829
#define ITEMSTestModifiableRaw D2CommonOrdinal10830
#define D2CommonITEMSGetWeaponGroupEnumRaw D2CommonOrdinal10767Old106
#define ITEMSTestCanStackRaw D2CommonOrdinal10833
#define ITEMSValidateQuantityRaw D2CommonOrdinal10834
#define ITEMSTestSetCompleteRaw D2CommonOrdinal10835
#define ITEMSTestEffectsActiveRaw D2CommonOrdinal10839
#define ITEMSScaleValueByPlayerClassRaw D2CommonOrdinal10841
#define ITEMSScaleValueByPlayerClassAltRaw D2CommonOrdinal10842
#define LoggingUnpackDwordRaw D2CommonOrdinal10844
#define ITEMSDataGetPreviousPageRaw D2CommonOrdinal10853
#define ITEMSDataSetPreviousPageRaw D2CommonOrdinal10854
#define ITEMSModsApplyRaw D2CommonOrdinal10855
#define ITEMSModsApplySetPropertiesRaw D2CommonOrdinal10856
#define ITEMSModsGetStatIdRaw D2CommonOrdinal10858
#define ITEMSModsTestMagicFitsRaw D2CommonOrdinal10859
#define ITEMSModsTestRareFitsRaw D2CommonOrdinal10860
#define ITEMSModsTestQualityFitsRaw D2CommonOrdinal10861
#define ITEMSRollElixirKindRaw D2CommonOrdinal10862
#define ITEMSModsAddSkillStatRaw D2CommonOrdinal10863
#define COMPOSITGetCofNameRaw D2CommonOrdinal10884
#define COMPOSITGetCofNameForUnitRaw D2CommonOrdinal10885
#define COMPOSITGetWeaponClassIndexRaw D2CommonOrdinal10886
#define COMPOSITGetWeaponClassRaw D2CommonOrdinal10887
#define COMPOSITGetUnitWeaponClassRaw D2CommonOrdinal10888
#define COMPOSITTestSlotMemberRaw D2CommonOrdinal10889
#define COMPOSITIsRangedAttackRaw D2CommonOrdinal10890
#define COMPOSITGetComponentByteRaw D2CommonOrdinal10891
#define ChatNodeNewRaw D2CommonOrdinal10892
#define ChatNodeFreeRaw D2CommonOrdinal10893
#define ChatNodeGetDurationRaw D2CommonOrdinal10194
#define PathGetRawYRaw D2CommonOrdinal10895
#define ChatNodeCopyStringRaw D2CommonOrdinal10896
#define PathGetScreenYRaw D2CommonOrdinal10897
#define ChatNodeSetTextBoxRaw D2CommonOrdinal10898
#define ChatNodeGetMessageByteRaw D2CommonOrdinal10899
#define WaypointSetChatNodeMessageByteRaw D2CommonOrdinal10900
#define TextListNewRaw D2CommonOrdinal10901
#define TextListFreeRaw D2CommonOrdinal10902
#define TextListInsertRaw D2CommonOrdinal10903
#define TextListRemoveByIdRaw D2CommonOrdinal10904
#define TextListCountMenuLinesRaw D2CommonOrdinal10905
#define TextListFindMenuLineIdRaw D2CommonOrdinal10906
#define TextListFindOpeningTextIdRaw D2CommonOrdinal10907
#define TextListFindFallbackTextIdRaw D2CommonOrdinal10908
#define TextListPackRaw D2CommonOrdinal10909
#define TextListUnpackRaw D2CommonOrdinal10910
#define TextListSortRaw D2CommonOrdinal10911
#define SeedInitRaw D2CommonOrdinal10912
#define SeedSetRaw D2CommonOrdinal10913
#define SeedGetLowRaw D2CommonOrdinal10914
#define SeedGetHighRaw D2CommonOrdinal10915
#define SeedNothingRaw D2CommonOrdinal10139
#define SeedRandRaw D2CommonOrdinal10918
#define SeedBetweenRaw D2CommonOrdinal10919
#define SeedInventRaw D2CommonOrdinal10920
#define SeedSetStateRaw D2CommonOrdinal10921
#define SeedGetStateRaw D2CommonOrdinal10922
#define EnvTickRaw D2CommonOrdinal10923
#define EnvGetSunRaw D2CommonOrdinal10925
#define EnvGetIntensityRaw D2CommonOrdinal10926
#define EnvGetColorRaw D2CommonOrdinal10927
#define EnvGetZeroFieldRaw D2CommonOrdinal10928
#define EnvNextCycleRaw D2CommonOrdinal10929
#define EnvGetCycleRaw D2CommonOrdinal10930
#define EnvGetStateRaw D2CommonOrdinal10931
#define EnvSetCycleRaw D2CommonOrdinal10932
#define EnvGetCycleValueRaw D2CommonOrdinal10933
#define EnvGetCycleTimeRaw D2CommonOrdinal10934
#define EnvNextCycleTimeRaw D2CommonOrdinal10935
#define EnvSetAltCycleRaw D2CommonOrdinal10936
#define EnvSetUsualCycleRaw D2CommonOrdinal10937
#define SkillsLookupKeyAFromKeyBRaw D2CommonOrdinal10938
#define SkillsLookupKeyBFromKeyARaw D2CommonOrdinal10939
#define SkillsUpdatePassiveRaw D2CommonOrdinal10940
#define SkillsRefreshPassivesRaw D2CommonOrdinal10941
#define SkillsGetNodeModeIfAnyRaw D2CommonOrdinal10942
#define SkillsGetNodeShiverRaw D2CommonOrdinal10943
#define SkillsGetNodeRangeRaw D2CommonOrdinal10944
#define SkillsAllocNodeRaw D2CommonOrdinal10945
#define SkillsRebuildCachesRaw D2CommonOrdinal10946
#define SkillsNodeGetNextRaw D2CommonOrdinal10947
#define SkillsHeadGetFirstRaw D2CommonOrdinal10948
#define SkillsFindByKeyRaw D2CommonOrdinal10949
#define SkillsDecrementSkillRaw D2CommonOrdinal10951
#define SkillsAddSkillRaw D2CommonOrdinal10952
#define SkillsSetSkillLevelRaw D2CommonOrdinal10953
#define SkillsExchangeSelectedRaw D2CommonOrdinal10958
#define SkillsGetSelectedUnsafeRaw D2CommonOrdinal10959
#define SkillsFreeListRaw D2CommonOrdinal10960
#define SkillsCacheLeftSkillRaw D2CommonOrdinal10961
#define SkillsCacheRightSkillRaw D2CommonOrdinal10962
#define SkillsGetNodeTypeRaw D2CommonOrdinal10963
#define SkillsTestUsableRaw D2CommonOrdinal10964
#define SkillsGetNodeSlotRaw D2CommonOrdinal10965
#define SkillsGetNodeTypeRecordRaw D2CommonOrdinal10966
#define SkillsGetComboFlagsRaw D2CommonOrdinal10967
#define SkillsCalcNodeLevelRaw D2CommonOrdinal10968
#define SkillsGetNodeScratchARaw D2CommonOrdinal10969
#define SkillsSetNodeScratchARaw D2CommonOrdinal10970
#define SkillsGetNodeScratchBRaw D2CommonOrdinal10971
#define SkillsSetNodeScratchBRaw D2CommonOrdinal10972
#define SkillsResetNodeRaw D2CommonOrdinal10973
#define SkillsSetNodeModeRaw D2CommonOrdinal10974
#define SkillsGetNodeModeRaw D2CommonOrdinal10975
#define SkillsGetNodeScratchCRaw D2CommonOrdinal10976
#define SkillsGetNodeScratchDRaw D2CommonOrdinal10977
#define SkillsGetNodeScratchERaw D2CommonOrdinal10978
#define SkillsGetNodeScratchFRaw D2CommonOrdinal10979
#define SkillsSetNodeScratchCRaw D2CommonOrdinal10980
#define SkillsSetNodeScratchDRaw D2CommonOrdinal10981
#define SkillsSetNodeScratchERaw D2CommonOrdinal10982
#define SkillsSetNodeScratchFRaw D2CommonOrdinal10983
#define SkillsSetNodeFlagsRaw D2CommonOrdinal10984
#define SkillsGetNodeFlagsRaw D2CommonOrdinal10985
#define SkillsGetTypeReqLevelRaw D2CommonOrdinal10986
#define SkillsCalcReqLevelRaw D2CommonOrdinal10987
#define SkillsTestPrerequisitesRaw D2CommonOrdinal10988
#define SkillsTestStatRequirementsRaw D2CommonOrdinal10989
#define SkillsGetTypeParamOneRaw D2CommonOrdinal10990
#define SkillsGetTypeParamTwoRaw D2CommonOrdinal10991
#define SkillsGetTypeParamThreeRaw D2CommonOrdinal10992
#define SkillsGetTypeParamFourRaw D2CommonOrdinal10993
#define SkillsGetTypeParamFiveRaw D2CommonOrdinal10994
#define SkillsGetTypeParamSixRaw D2CommonOrdinal10995
#define SkillsCalcParamOneByLevelRaw D2CommonOrdinal10996
#define SkillsCalcParamThreeByLevelRaw D2CommonOrdinal10997
#define SkillsCalcParamFiveByLevelRaw D2CommonOrdinal10998
#define SkillsCalcToHitByLevelRaw D2CommonOrdinal10999
#define SkillsSumNodeBonusRaw D2CommonOrdinal11000
#define SkillsCalcManaCostRaw D2CommonOrdinal11001
#define SkillsCalcValueARaw D2CommonOrdinal11002
#define SkillsCalcValueBRaw D2CommonOrdinal11003
#define SkillsCalcEMinByLevelRaw D2CommonOrdinal11004
#define SkillsCalcEMaxByLevelRaw D2CommonOrdinal11005
#define SkillsCalcELenByLevelRaw D2CommonOrdinal11006
#define SkillsGetTypeHitShiftRaw D2CommonOrdinal11007
#define SkillsGetTypeCharClassRaw D2CommonOrdinal11008
#define SkillsGetNodeCountRaw D2CommonOrdinal11011
#define SkillsSetNodeCountRaw D2CommonOrdinal11012
#define SkillsClearFlagIfMatchedRaw D2CommonOrdinal11013
#define SkillsUpdateNodeSeedRaw D2CommonOrdinal11015
#define SkillsGetNodeRangeForUnitRaw D2CommonOrdinal11016
#define SkillsUnitTestGuardFRaw D2CommonOrdinal11017
#define SkillsUnitTestGuardDRaw D2CommonOrdinal11018
#define SkillsUnitTestGuardARaw D2CommonOrdinal11019
#define SkillsUnitTestGuardERaw D2CommonOrdinal11020
#define SkillsUnitTestGuardBRaw D2CommonOrdinal11021
#define SkillsUnitTestGuardCRaw D2CommonOrdinal11022
#define SkillsGetItemSkillValueAnyRaw D2CommonOrdinal11023
#define SkillsGetItemSkillValueRaw D2CommonOrdinal11024
#define SkillsAddFieldARaw D2CommonOrdinal11025
#define SkillsAddFieldBRaw D2CommonOrdinal11026
#define SkillsCalcManaPointsRaw D2CommonOrdinal11027
#define SkillsCalcCountPercentRaw D2CommonOrdinal11028
#define SkillsGetBonusByKeyRaw D2CommonOrdinal11029
#define SkillsSetSkillBonusRaw D2CommonOrdinal11030
#define SkillsAdjustBonusByKeyRaw D2CommonOrdinal11031
#define SkillsGetDifficultyTableEntryRaw D2CommonOrdinal11032
#define SkillsCalcCurveValueRaw D2CommonOrdinal11033
#define SkillsCalcCurveParamOneRaw D2CommonOrdinal11034
#define SkillsCalcCurveParamThreeRaw D2CommonOrdinal11035
#define SkillsCalcCurveParamFiveRaw D2CommonOrdinal11036
#define SkillsGetFieldPastTargetRaw D2CommonOrdinal11037
#define SkillsAddListRangeRaw D2CommonOrdinal11038
#define SkillsGetRangedAttackCostRaw D2CommonOrdinal11039
#define SkillsTestIdFlagRaw D2CommonOrdinal11040
#define MonsterRegionGetMissileFieldRaw D2CommonOrdinal11050
#define MonsterRegionLookupTableARaw D2CommonOrdinal11052
#define MonsterRegionLookupTableBRaw D2CommonOrdinal11053
#define MonsterRegionLookupTableCRaw D2CommonOrdinal11054
#define MonsterRegionGetOffsetPairRaw D2CommonOrdinal11055
#define MonsterUnitGetTypeLocalIndexRaw D2CommonOrdinal11056
#define MonsterRegionUnitIsDemonRaw D2CommonOrdinal11058
#define MonsterRegionUnitIsUndeadRaw D2CommonOrdinal11059
#define MonsterRegionUnitIsBossRaw D2CommonOrdinal11060
#define MonsterGetSpecialPositionRaw D2CommonOrdinal11061
#define MonsterResolvePopulationIndexRaw D2CommonOrdinal11063
#define MonsterUnitTestFieldCRaw D2CommonOrdinal11064
#define MonsterUnitTestBossRaw D2CommonOrdinal11065
#define MonsterRandGetComponentTableByteRaw D2CommonOrdinal11068
#define MonsterRandGetComponentCodeRaw D2CommonOrdinal11069
#define MonsterRandGetClassComponentCodeRaw D2CommonOrdinal11070
#define MonsterRandRollVariationsRaw D2CommonOrdinal11071
#define MonsterRegionCreatePopulationRaw D2CommonOrdinal11072
#define MonsterRegionFreeLevelPopulationRaw D2CommonOrdinal11073
#define MonsterRegionArrayGetDwordRaw D2CommonOrdinal11074
#define MonsterRegionFindOrAddSlotRaw D2CommonOrdinal11075
#define MonsterKillsLogSetFlagsRaw D2CommonOrdinal11076
#define MonsterKillsLogIncrementRaw D2CommonOrdinal11077
#define MonsterKillsLogGetCountRaw D2CommonOrdinal11078
#define MonsterKillsLogTestFlagsRaw D2CommonOrdinal11079
#define MonsterKillsLogClearRecordRaw D2CommonOrdinal11080
#define MonsterKillsLogRollRecordRaw D2CommonOrdinal11081
#define MonsterKillsLogGetStringRaw D2CommonOrdinal11085
#define MonsterKillsLogClassifyRaw D2CommonOrdinal11086
#define UnitFindsTestUnitNearRoomRaw D2CommonOrdinal11087
#define UnitFindsFindNearestUnitRaw D2CommonOrdinal11088
#define FieldTblsLoadRaw D2CommonOrdinal11089
#define FieldTblsFreeRaw D2CommonOrdinal11090
#define FieldTblsGetCenterRaw D2CommonOrdinal11091
#define FieldTblsGetWidthRaw D2CommonOrdinal11092
#define FieldTblsGetHeightRaw D2CommonOrdinal11093
#define FieldTblsAllocPairRaw D2CommonOrdinal11094
#define FieldTblsFreePairRaw D2CommonOrdinal11095
#define FieldTblsSetPairRaw D2CommonOrdinal11096
#define FieldTblsGetAtRaw D2CommonOrdinal11097
#define FieldTblsStepRaw D2CommonOrdinal11098
#define FieldTblsFindCandidateRaw D2CommonOrdinal11099
#define LoggingWriteRaw D2CommonOrdinal11100
#define LoggingWriteGameRecordRaw D2CommonOrdinal11101
#define LoggingToggleRaw D2CommonOrdinal11102
#define LoggingSetModeRaw D2CommonOrdinal11103
#define ProfZoneAccumulateRaw D2CommonOrdinal11104
#define ProfDumpRaw D2CommonOrdinal11105
#define ProfDumpAndResetRaw D2CommonOrdinal11106
#define StepTestGridBitRaw D2CommonOrdinal11107
#define QuestRecordSetBitRaw D2CommonOrdinal11108
#define QuestRecordClearBitRaw D2CommonOrdinal11109
#define QuestRecordClearMidBitsRaw D2CommonOrdinal11110
#define QuestRecordNewRaw D2CommonOrdinal11111
#define QuestRecordFreeRaw D2CommonOrdinal11112
#define QuestRecordCopyAndSweepRaw D2CommonOrdinal11113
#define QuestRecordCopyOutRaw D2CommonOrdinal11114
#define MissileCreateMissileDataRaw D2CommonOrdinal11115
#define MissileFreeMissileDataRaw D2CommonOrdinal11116
#define MissileSetLevelRaw D2CommonOrdinal11119
#define MissileGetLevelRaw D2CommonOrdinal11120
#define MissileSetRangeRaw D2CommonOrdinal11121
#define MissileGetRangeRaw D2CommonOrdinal11122
#define MissileSetRangeLeftRaw D2CommonOrdinal11123
#define MissileGetRangeLeftRaw D2CommonOrdinal11124
#define MissileCalcRangeUsedRaw D2CommonOrdinal11125
#define MissileSetIndexedByteRaw D2CommonOrdinal11126
#define MissileGetIndexedByteRaw D2CommonOrdinal11127
#define MissileGetClassIdRaw D2CommonOrdinal11128
#define MissileSetLastCollideUnitRaw D2CommonOrdinal11129
#define MissileTestLastCollideUnitRaw D2CommonOrdinal11130
#define MissileSetSpawnClassRaw D2CommonOrdinal11131
#define MissileGetSpawnClassRaw D2CommonOrdinal11132
#define MissileSetSpawnRadiusRaw D2CommonOrdinal11133
#define MissileGetSpawnRadiusRaw D2CommonOrdinal11134
#define MissileGetHitClassRaw D2CommonOrdinal11135
#define MissileSetActivateAtRaw D2CommonOrdinal11136
#define MissileGetActivateAtRaw D2CommonOrdinal11137
#define MissileGetAnimRateRaw D2CommonOrdinal11138
#define MissileSetAnimRateRaw D2CommonOrdinal11139
#define MissileSetScratchFirstRaw D2CommonOrdinal11140
#define MissileGetScratchFirstRaw D2CommonOrdinal11141
#define MissileSetScratchSecondRaw D2CommonOrdinal11142
#define MissileGetScratchSecondRaw D2CommonOrdinal11143
#define MissileSetStoredUnitRaw D2CommonOrdinal11144
#define MissileGetStoredUnitRaw D2CommonOrdinal11145
#define WaypointTestFieldRaw D2CommonOrdinal11146
#define WaypointSetFieldRaw D2CommonOrdinal11147
#define WaypointNewHistoryRaw D2CommonOrdinal11148
#define WaypointFreeHistoryRaw D2CommonOrdinal11149
#define WaypointCopyAndResetHistoryRaw D2CommonOrdinal11150
#define WaypointExportHistoryRaw D2CommonOrdinal11151
#define WaypointGetLevelIndexRaw D2CommonOrdinal11152
#define WaypointFindLevelByIndexRaw D2CommonOrdinal11153
#define GuildNothingRaw D2CommonOrdinal10019
#define D2CommonGuildsDataNewRaw D2CommonOrdinal11155
#define D2CommonGuildsDataFreeRaw D2CommonOrdinal11156
#define D2CommonGuildsReceiveSaveRaw D2CommonOrdinal11157
#define D2CommonGuildsReceiveRosterRaw D2CommonOrdinal11158
#define D2CommonGuildsWriteSaveRaw D2CommonOrdinal11159
#define D2CommonGuildsWriteRosterRaw D2CommonOrdinal11160
#define D2CommonGuildsGetActiveRaw D2CommonOrdinal11161
#define D2CommonGuildGetTagRaw D2CommonOrdinal11162
#define D2CommonGuildGetNameRaw D2CommonOrdinal11163
#define D2CommonGuildGetWebLinkRaw D2CommonOrdinal11164
#define D2CommonGuildSetWebLinkRaw D2CommonOrdinal11165
#define D2CommonGuildGetCharterRaw D2CommonOrdinal11166
#define D2CommonGuildSetCharterRaw D2CommonOrdinal11167
#define D2CommonGuildsGetMembersRaw D2CommonOrdinal11168
#define D2CommonGuildGetEmblemRaw D2CommonOrdinal11169
#define D2CommonGuildSetEmblemRaw D2CommonOrdinal11170
#define D2CommonGuildsGetByteAfterEmblemRaw D2CommonOrdinal11171
#define D2CommonGuildGetFlagsRaw D2CommonOrdinal11172
#define D2CommonGuildsGetCounterBRaw D2CommonOrdinal11173
#define D2CommonGuildsSetCounterBRaw D2CommonOrdinal11174
#define D2CommonGuildsDonateGoldRaw D2CommonOrdinal11175
#define D2CommonGuildsGetNextRankThresholdRaw D2CommonOrdinal11176
#define D2CommonGuildsGetCounterARaw D2CommonOrdinal11177
#define D2CommonGuildsSetCounterARaw D2CommonOrdinal11178
#define D2CommonGuildsAddCounterARaw D2CommonOrdinal11179
#define D2CommonGuildsSubtractCounterARaw D2CommonOrdinal11180
#define D2CommonGuildsGetVaultInventoryRaw D2CommonOrdinal11181
#define D2CommonGuildsSetVaultUnitIdRaw D2CommonOrdinal11182
#define D2CommonGuildsGetVaultUnitIdRaw D2CommonOrdinal11183
#define D2CommonGuildsGetVaultItemDataRaw D2CommonOrdinal11184
#define D2CommonGuildsGetTrophyCaseInventoryRaw D2CommonOrdinal11185
#define D2CommonGuildsSetTrophyCaseUnitIdRaw D2CommonOrdinal11186
#define D2CommonGuildsGetTrophyCaseUnitIdRaw D2CommonOrdinal11187
#define D2CommonGuildsGetTrophyCaseItemDataRaw D2CommonOrdinal11188
#define D2CommonGuildsSetMessageBoardUnitIdRaw D2CommonOrdinal11189
#define D2CommonGuildsGetMessageBoardUnitIdRaw D2CommonOrdinal11190
#define D2CommonGuildsPostAppendRaw D2CommonOrdinal11191
#define D2CommonGuildsPostReadRaw D2CommonOrdinal11192
#define D2CommonGuildsCopyPostBufferRaw D2CommonOrdinal11193
#define D2CommonGuildsPostReceiveRaw D2CommonOrdinal11194
#define D2CommonGuildsListGetNextRaw D2CommonOrdinal11195
#define D2CommonGuildsListFindByNameRaw D2CommonOrdinal11196
#define D2CommonGuildsMemberSnapshotRaw D2CommonOrdinal11197
#define D2CommonGuildsListNodeSetFromRecordRaw D2CommonOrdinal11198
#define D2CommonGuildsGetMemberClassRaw D2CommonOrdinal11199
#define D2CommonGuildsGetMemberRankRaw D2CommonOrdinal11200
#define D2CommonGuildsSetMemberRankRaw D2CommonOrdinal11201
#define D2CommonGuildsListRemoveByNameRaw D2CommonOrdinal11202
#define D2CommonGuildsUnpackFieldRaw D2CommonOrdinal11203
#define D2CommonGuildsGetRankRaw D2CommonOrdinal11204
#define D2CommonGuildsGetRankLevelIdRaw D2CommonOrdinal11205
#define D2CommonGuildSetChangedRaw D2CommonOrdinal11206
#define D2CommonGuildGetChangedRaw D2CommonOrdinal11207
#define D2CommonGuildsSetAllChangedRaw D2CommonOrdinal11208
#define D2CommonGuildsGetEmblemChangedRaw D2CommonOrdinal11209
#define D2CommonItemSavePackListRaw D2CommonOrdinal11210
#define D2CommonItemSaveUnpackRaw D2CommonOrdinal11211
#define D2CommonMissileNothingFirstRaw D2CommonOrdinal11088Old106
#define D2CommonMissileNothingSecondRaw D2CommonOrdinal11089Old106
#define D2CommonUnitFindsNothingFirstRaw D2CommonOrdinal11090Old106
#define D2CommonUnitFindsNothingSecondRaw D2CommonOrdinal11091Old106
#define PresetTagTableCountRowRaw D2CommonOrdinal11222
#define PresetTagTableGetCellRaw D2CommonOrdinal11223
#define PresetMonsterRemapCountRowRaw D2CommonOrdinal11224
#define PresetMonsterRemapGetCellRaw D2CommonOrdinal11225
#define LvlTblsTestLevelTypeActRaw D2CommonOrdinal11226
#define LvlTblsGetLevelTypeFileRaw D2CommonOrdinal11227
#define DataTblsGetDifficultyLevelRaw D2CommonOrdinal10655
#define PathGetCollisionTestMaskRaw D2CommonOrdinal10183
#define ITEMSTestUbercodeUnsetNoCheckRaw D2CommonOrdinal10741
#define ITEMSTestUbercodeUnsetRaw D2CommonOrdinal10742
#define INVENTORYTestHasDeltaKeyRaw D2CommonOrdinal10282
#define PathRestoreCollisionMaskRaw D2CommonOrdinal10144
#define D2CommonItemSaveGetRaw D2CommonOrdinal11212
#define INVENTORYSoftResetRaw D2CommonOrdinal10300

#define UnitIsBarbarian(hUnit) \
	((BOOL)D2CommonOrdinal10462((DWORD)(hUnit)))
#define ITEMSDataGetVersion(hItem) \
	((WORD)D2CommonOrdinal10875((DWORD)(hItem)))
#define ITEMSDataSetVersion(hItem, wVersion) \
	D2CommonOrdinal10876((DWORD)(hItem), (WORD)(wVersion))
#define ITEMSGetAttackFrames(hUnit, hItem) \
	((int)D2CommonOrdinal10878((DWORD)(hUnit), (DWORD)(hItem)))
#define SkillsGetPlayerClass(nSkill, pnClass) \
	((BOOL)D2CommonOrdinal11010((DWORD)(nSkill), (DWORD)(pnClass)))
#define D2CommonITEMSIsA(hItem, nType) \
	((BOOL)D2CommonOrdinal10731((DWORD)(hItem), (DWORD)(nType)))
#define ITEMSGetShoots(hItem) \
	((int)D2CommonOrdinal10781((DWORD)(hItem)))
#define ITEMSGetQuiver(hItem) \
	((int)D2CommonOrdinal10783((DWORD)(hItem)))
#define D2CommonITEMSCurGemSockets(hItem) \
	(D2CommonOrdinal10816((DWORD)(hItem)))
#define D2CommonITEMSGemApplyType(hItem) \
	((int)D2CommonOrdinal10820((DWORD)(hItem)))
#define ITEMSIsGem(hItem) \
	((BOOL)D2CommonOrdinal10821((DWORD)(hItem)))
#define ITEMSGetVarInvGfx(hItem) \
	(D2CommonOrdinal10789((DWORD)(hItem)))
#define ITEMSGetVarInvGfxFile(hItem, nIndex) \
	((const char *)D2CommonOrdinal10790((DWORD)(hItem), (DWORD)(nIndex)))
#define StatsListAddToList(ptList, ptOther) \
	D2CommonOrdinal10573((DWORD)(ptList), (DWORD)(ptOther))
#define StatsGetListWithStateAndFlag(hUnit, nState, dwFlag) \
	D2CommonOrdinal10484((DWORD)(hUnit), (DWORD)(nState), (DWORD)(dwFlag))

#define DungeonActGetTile(ptAct) \
	D2CommonOrdinal10033((DWORD)(ptAct))

#define ChatNodeGetTextBox(a0) \
	D2CommonOrdinal10165((DWORD)(a0))

#define ChatNodeGetEndFrame(a0) \
	D2CommonOrdinal10195((DWORD)(a0))

#define UnitFindsTestUnit(a0, a1) \
	D2CommonOrdinal10404((DWORD)(a0), (DWORD)(a1))

#define UnitCalcBlockChance(hUnit) \
	D2CommonOrdinal10433((DWORD)(hUnit))

#define UnitSyncPlayerSwapRightSkill(ptUnit) \
	D2CommonOrdinal10445((DWORD)(ptUnit))

#define UnitSyncPlayerSwapLeftSkill(ptUnit) \
	D2CommonOrdinal10446((DWORD)(ptUnit))

#define UnitTakePlayerSwapRightSkill(ptUnit, pdwSkillId, pnItemId) \
	D2CommonOrdinal10449((DWORD)(ptUnit), (DWORD)(pdwSkillId), (DWORD)(pnItemId))

#define UnitTakePlayerSwapLeftSkill(ptUnit, pdwSkillId, pnItemId) \
	D2CommonOrdinal10450((DWORD)(ptUnit), (DWORD)(pdwSkillId), (DWORD)(pnItemId))

#define UnitGetPlayerSwapLeftSkill(ptUnit, pdwSkillId, pnItemId) \
	D2CommonOrdinal10451((DWORD)(ptUnit), (DWORD)(pdwSkillId), (DWORD)(pnItemId))

#define UnitGetPlayerSwapRightSkill(ptUnit, pdwSkillId, pnItemId) \
	D2CommonOrdinal10452((DWORD)(ptUnit), (DWORD)(pdwSkillId), (DWORD)(pnItemId))

#define UnitSetPlayerSwapLeftSkill(ptUnit, dwSkillId, nItemId) \
	D2CommonOrdinal10453((DWORD)(ptUnit), (DWORD)(dwSkillId), (DWORD)(nItemId))

#define UnitSetPlayerSwapRightSkill(ptUnit, dwSkillId, nItemId) \
	D2CommonOrdinal10454((DWORD)(ptUnit), (DWORD)(dwSkillId), (DWORD)(nItemId))

#define StatsUnitGetChangedFlags(a0) \
	D2CommonOrdinal10492((DWORD)(a0))

#define StatsTestStateLastSix(nShift) \
	D2CommonOrdinal10500((DWORD)(nShift))

#define StatsUnitClearLastSix(hUnit) \
	D2CommonOrdinal10501((DWORD)(hUnit))

#define StatsUnitCalcMaxThrowDamage(hUnit) \
	D2CommonOrdinal10570((DWORD)(hUnit))

#define StatsUnitCalcMinThrowDamage(hUnit) \
	D2CommonOrdinal10571((DWORD)(hUnit))

#define DataTblsWriteBinFile(pszName, pRecords, nSize, nRows) \
	D2CommonOrdinal10580((DWORD)(pszName), (DWORD)(pRecords), (DWORD)(nSize), (DWORD)(nRows))

#define MonsterTblsGetHireling(nId, nLevel) \
	D2CommonOrdinal10583((DWORD)(nId), (DWORD)(nLevel))

#define MonsterTblsFindNextHireling(nAct, nDifficulty, ptPrev) \
	D2CommonOrdinal10584((DWORD)(nAct), (DWORD)(nDifficulty), (DWORD)(ptPrev))

#define MonsterTblsFindHirelingByName(wName, ptPrev) \
	D2CommonOrdinal10585((DWORD)(wName), (DWORD)(ptPrev))

#define MonsterTblsFindHirelingByClass(nClass, ptPrev) \
	D2CommonOrdinal10586((DWORD)(nClass), (DWORD)(ptPrev))

#define MonsterTblsFindHirelingBySeller(nSeller, nDifficulty, ptPrev) \
	D2CommonOrdinal10587((DWORD)(nSeller), (DWORD)(nDifficulty), (DWORD)(ptPrev))

#define MonsterTblsGetNpc(nClass) \
	D2CommonOrdinal10588((DWORD)(nClass))

#define ArenaGetArena(nArenaType) \
	D2CommonOrdinal10596((DWORD)(nArenaType))

#define ItemTblsGetItemIndex(a0) \
	D2CommonOrdinal10597((DWORD)(a0))

#define ItemTblsGetItemStatCost(a0) \
	D2CommonOrdinal10598((DWORD)(a0))

#define ItemTblsGetRuneWordDesc() \
	D2CommonOrdinal10619()

#define ItemTblsGetRuneWord(nIndex) \
	D2CommonOrdinal10620((DWORD)(nIndex))

#define ItemTblsSetRuneWord(nIndex, ptRune) \
	D2CommonOrdinal10621((DWORD)(nIndex), (DWORD)(ptRune))

#define MonsterTblsFindTreasureClass(pszName) \
	D2CommonOrdinal10658((DWORD)(pszName))

#define MonsterTblsGetTreasureClassRec(nIndex) \
	D2CommonOrdinal10659((DWORD)(nIndex))

#define MonsterTblsGetChestTreasureClass(nDifficulty, nAct, nIndex) \
	D2CommonOrdinal10660((DWORD)(nDifficulty), (DWORD)(nAct), (DWORD)(nIndex))

#define MonsterTblsGetTreasureClassName(nIndex, pszName) \
	D2CommonOrdinal10661((DWORD)(nIndex), (DWORD)(pszName))

#define ItemTblsGetItemTypeDesc() \
	D2CommonOrdinal10672()

#define ItemTblsGetItemType(nIndex) \
	D2CommonOrdinal10673((DWORD)(nIndex))

#define ITEMSDataGetAutoAffix(hItem) \
	D2CommonOrdinal10697((DWORD)(hItem))

#define ITEMSDataSetAutoAffix(hItem, dwValue) \
	D2CommonOrdinal10698((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSTypeIsA(eType, nType) \
	D2CommonOrdinal10730((DWORD)(eType), (DWORD)(nType))

#define ITEMSIsClassSpecific(hItem) \
	D2CommonOrdinal10737((DWORD)(hItem))

#define ITEMSIsClassSpecificByIndex(dwItemClassIndex) \
	D2CommonOrdinal10738((DWORD)(dwItemClassIndex))

#define ITEMSGetClassSpecific(hItem) \
	D2CommonOrdinal10739((DWORD)(hItem))

#define ITEMSGetNormalCode(hItem) \
	D2CommonOrdinal10743((DWORD)(hItem))

#define ITEMSIsTypeNormal(hItem) \
	D2CommonOrdinal10793((DWORD)(hItem))

#define ITEMSGetTypeSpawnStackNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10798((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeSpawnStack(hItem) \
	D2CommonOrdinal10799((DWORD)(hItem))

#define ITEMSAddGemSockets(hItem, nSockets) \
	D2CommonOrdinal10817((DWORD)(hItem), (DWORD)(nSockets))

#define ITEMSTestSocketable(hItem) \
	D2CommonOrdinal10831((DWORD)(hItem))

#define ITEMSTestNameable(hItem) \
	D2CommonOrdinal10832((DWORD)(hItem))

#define ITEMSTestCharmActive(hItem, hUnit) \
	D2CommonOrdinal10840((DWORD)(hItem), (DWORD)(hUnit))

#define ITEMSUnpackByTime(nPacked, nPeriod, pnPeriod, pnMin, pnMax) \
	D2CommonOrdinal10843((DWORD)(nPacked), (DWORD)(nPeriod), (DWORD)(pnPeriod), (DWORD)(pnMin), (DWORD)(pnMax))

#define ITEMSUnpackCastSkill(nPacked, pnSkill, pnLevel, pnChance) \
	D2CommonOrdinal10845((DWORD)(nPacked), (DWORD)(pnSkill), (DWORD)(pnLevel), (DWORD)(pnChance))

#define ITEMSUnpackCharges(nPacked, pnSkill, pnLevel, pnCharges, pnMaxCharges) \
	D2CommonOrdinal10846((DWORD)(nPacked), (DWORD)(pnSkill), (DWORD)(pnLevel), (DWORD)(pnCharges), (DWORD)(pnMaxCharges))

#define ITEMSSetCharges(hItem, nStatId, nPacked, nCharges, dwState, dwFlags) \
	D2CommonOrdinal10847((DWORD)(hItem), (DWORD)(nStatId), (DWORD)(nPacked), (DWORD)(nCharges), (DWORD)(dwState), (DWORD)(dwFlags))

#define ITEMSDecodeSkillTab(nValue, pePlayer, pnTab, pnLevel) \
	D2CommonOrdinal10848((DWORD)(nValue), (DWORD)(pePlayer), (DWORD)(pnTab), (DWORD)(pnLevel))

#define ITEMSPackSkill(nSkill, nLevel) \
	D2CommonOrdinal10849((DWORD)(nSkill), (DWORD)(nLevel))

#define ITEMSPackCastSkill(nSkill, nLevel, nChance) \
	D2CommonOrdinal10850((DWORD)(nSkill), (DWORD)(nLevel), (DWORD)(nChance))

#define ITEMSEncodeSkillTab(ePlayer, nTab, nLevel) \
	D2CommonOrdinal10851((DWORD)(ePlayer), (DWORD)(nTab), (DWORD)(nLevel))

#define ITEMSDecodeBytePair(nValue, pnHigh, pnLow) \
	D2CommonOrdinal10852((DWORD)(nValue), (DWORD)(pnHigh), (DWORD)(pnLow))

#define ITEMSModsApplyAffixProperty(hItem, ptProperty, fExpansion) \
	D2CommonOrdinal10857((DWORD)(hItem), (DWORD)(ptProperty), (DWORD)(fExpansion))

#define ITEMSModsCalcEtherealMods(hItem) \
	D2CommonOrdinal10865((DWORD)(hItem))

#define ITEMSUpdateSet(hUnit, hItem, nMode) \
	D2CommonOrdinal10866((DWORD)(hUnit), (DWORD)(hItem), (DWORD)(nMode))

#define ITEMSGetAllRepairCosts(a0, a1, a2, a3, a4, a5) \
	D2CommonOrdinal10877((DWORD)(a0), (DWORD)(a1), (DWORD)(a2), (DWORD)(a3), (DWORD)(a4), (DWORD)(a5))

#define ITEMSTestHasCharges(hItem, pfFull) \
	D2CommonOrdinal10879((DWORD)(hItem), (DWORD)(pfFull))

#define ITEMSTestEthereal(hItem) \
	D2CommonOrdinal10880((DWORD)(hItem))

#define ITEMSPackItem(hItem, pbBuffer, nSize, fSave, fSocketed, fBrief) \
	D2CommonOrdinal10881((DWORD)(hItem), (DWORD)(pbBuffer), (DWORD)(nSize), (DWORD)(fSave), (DWORD)(fSocketed), (DWORD)(fBrief))

#define ITEMSUnpackItem(hItem, pbBuffer, nSize, fSave, pnSocketed, dwVersion) \
	D2CommonOrdinal10882((DWORD)(hItem), (DWORD)(pbBuffer), (DWORD)(nSize), (DWORD)(fSave), (DWORD)(pnSocketed), (DWORD)(dwVersion))

#define ITEMSUnpackBrief(pbBuffer, nSize, fSave, ptBrief) \
	D2CommonOrdinal10883((DWORD)(pbBuffer), (DWORD)(nSize), (DWORD)(fSave), (DWORD)(ptBrief))

#define D2CommonSeedNext107(a0) \
	D2CommonOrdinal10917((DWORD)(a0))

#define EnvTickCycle(ptAct, nAct) \
	D2CommonOrdinal10924((DWORD)(ptAct), (DWORD)(nAct))

#define SkillsFindByKeyAnyItem(hUnit, dwKey) \
	D2CommonOrdinal10950((DWORD)(hUnit), (DWORD)(dwKey))

#define SkillsUpdateItemSkills(hUnit, hItem, fRemove) \
	D2CommonOrdinal10954((DWORD)(hUnit), (DWORD)(hItem), (DWORD)(fRemove))

#define SkillsGetNodeItemData(hSkill, pnItemId, pnSkillId, pnLevel, pnCharges) \
	D2CommonOrdinal10955((DWORD)(hSkill), (DWORD)(pnItemId), (DWORD)(pnSkillId), (DWORD)(pnLevel), (DWORD)(pnCharges))

#define SkillsSetNodeCharges(hSkill, nCharges) \
	D2CommonOrdinal10956((DWORD)(hSkill), (DWORD)(nCharges))

#define SkillsGetNodeItemId(hSkill) \
	D2CommonOrdinal10957((DWORD)(hSkill))

#define SkillsGetModeOfPlayerMode(dwMode) \
	D2CommonOrdinal11014((DWORD)(dwMode))

#define SkillsCalcLevDamage(nSkillId, nLevel) \
	D2CommonOrdinal11044((DWORD)(nSkillId), (DWORD)(nLevel))

#define SkillsCalcELevDamage(nSkillId, nLevel) \
	D2CommonOrdinal11045((DWORD)(nSkillId), (DWORD)(nLevel))

#define SkillsGetELevLen(nSkillId, nLevel) \
	D2CommonOrdinal11046((DWORD)(nSkillId), (DWORD)(nLevel))

#define SkillsCalcStateDamage(hUnit) \
	D2CommonOrdinal11047((DWORD)(hUnit))

#define SkillsCalcMaulValue(nValue) \
	D2CommonOrdinal11048((DWORD)(nValue))

#define SkillsGetMaulBase(dwUnused) \
	D2CommonOrdinal11049((DWORD)(dwUnused))

#define MonsterGetTypeDirection(hMonster, pnX, pnY) \
	D2CommonOrdinal11066((DWORD)(hMonster), (DWORD)(pnX), (DWORD)(pnY))

#define MonsterGetDexDamageKind(hUnit) \
	D2CommonOrdinal11067((DWORD)(hUnit))

#define MonsterKillsLogRollHireling(dwSeed, nAct, nDifficulty, ptOffer) \
	D2CommonOrdinal11082((DWORD)(dwSeed), (DWORD)(nAct), (DWORD)(nDifficulty), (DWORD)(ptOffer))

#define MonsterKillsLogCalcReviveCost(hUnit) \
	D2CommonOrdinal11083((DWORD)(hUnit))

#define MonsterKillsLogCalcExperience(nLevel, nFactor) \
	D2CommonOrdinal11084((DWORD)(nLevel), (DWORD)(nFactor))

#define MissileGetFlags(hMissile) \
	D2CommonOrdinal11117((DWORD)(hMissile))

#define MissileSetFlags(hMissile, dwFlags) \
	D2CommonOrdinal11118((DWORD)(hMissile), (DWORD)(dwFlags))

#define MisStreamCreate(hMissile) \
	D2CommonOrdinal11213((DWORD)(hMissile))

#define MisStreamFree(hMissile) \
	D2CommonOrdinal11214((DWORD)(hMissile))

#define MisStreamHitUnits(hMissile, dwPattern, nSize, pfnHit) \
	D2CommonOrdinal11215((DWORD)(hMissile), (DWORD)(dwPattern), (DWORD)(nSize), (DWORD)(pfnHit))

#define MisStreamUpdate(pGame, hMissile, nRange, nStepRange, pfnCreate, pfnFree) \
	D2CommonOrdinal11216((DWORD)(pGame), (DWORD)(hMissile), (DWORD)(nRange), (DWORD)(nStepRange), (DWORD)(pfnCreate), (DWORD)(pfnFree))

#define MissileCalcDamage(ptDamage, hUnit, hItem, hBonus, nMissile, nLevel) \
	D2CommonOrdinal11217((DWORD)(ptDamage), (DWORD)(hUnit), (DWORD)(hItem), (DWORD)(hBonus), (DWORD)(nMissile), (DWORD)(nLevel))

#define MissileSetDamage(hMissile, ptDamage, nLevel) \
	D2CommonOrdinal11218((DWORD)(hMissile), (DWORD)(ptDamage), (DWORD)(nLevel))

#define MissileCalcLevDamage(nMissile, nLevel) \
	D2CommonOrdinal11219((DWORD)(nMissile), (DWORD)(nLevel))

#define MissileCalcELevDamage(nMissile, nLevel) \
	D2CommonOrdinal11220((DWORD)(nMissile), (DWORD)(nLevel))

#define MissileGetELevLen(nMissile, nLevel) \
	D2CommonOrdinal11221((DWORD)(nMissile), (DWORD)(nLevel))

#define SkillsGetClawMasteryValue(nLevel, fDamage) \
	D2CommonOrdinal11228((DWORD)(nLevel), (DWORD)(fDamage))

#define SkillsEndBearForm(hUnit) \
	D2CommonOrdinal11229((DWORD)(hUnit))

#define SkillsEndWolfForm(hUnit) \
	D2CommonOrdinal11230((DWORD)(hUnit))

#define D2CommonITEMSMakeCrafted(hItem, nLevel) \
	D2CommonOrdinal11231((DWORD)(hItem), (DWORD)(nLevel))

#define HoradricCubeGetRecipe(nIndex) \
	D2CommonOrdinal11232((DWORD)(nIndex))

#define HoradricCubeGetRecipeCount() \
	D2CommonOrdinal11233()

#define StatsUnitTestLastSix(hUnit) \
	D2CommonOrdinal11234((DWORD)(hUnit))

#define SkillsGetFormLength(hUnit) \
	D2CommonOrdinal11235((DWORD)(hUnit))

#define SkillsSetBearForm(hUnit, ptList, nLevel) \
	D2CommonOrdinal11236((DWORD)(hUnit), (DWORD)(ptList), (DWORD)(nLevel))

#define SkillsSetWolfForm(hUnit, ptList, nLevel) \
	D2CommonOrdinal11237((DWORD)(hUnit), (DWORD)(ptList), (DWORD)(nLevel))

#define UnitTestCorpseUsable(hUnit) \
	D2CommonOrdinal11238((DWORD)(hUnit))

#define SkillsGetFormLifePercent(hUnit) \
	D2CommonOrdinal11239((DWORD)(hUnit))

#define SkillsSetLifeState(hUnit, ptList, nPercent) \
	D2CommonOrdinal11240((DWORD)(hUnit), (DWORD)(ptList), (DWORD)(nPercent))

#define SkillsEndLifeState(hUnit) \
	D2CommonOrdinal11241((DWORD)(hUnit))

#define DataTblsSetReady(bReady) \
	D2CommonOrdinal11242((DWORD)(bReady))

#define StatsListGetEntries(ptList, pnStats, pnValues, nMax) \
	D2CommonOrdinal11243((DWORD)(ptList), (DWORD)(pnStats), (DWORD)(pnValues), (DWORD)(nMax))

#define ITEMSDataGetRealmData(hItem, pdwLow, pdwHigh) \
	D2CommonOrdinal11244((DWORD)(hItem), (DWORD)(pdwLow), (DWORD)(pdwHigh))

#define ITEMSDataSetRealmData(hItem, dwLow, dwHigh) \
	D2CommonOrdinal11245((DWORD)(hItem), (DWORD)(dwLow), (DWORD)(dwHigh))

#define ITEMSAutoStacks(a0) \
	D2CommonOrdinal10785((DWORD)(a0))

#define D2CommonITEMSAutoStacksByIndex(a0) \
	D2CommonOrdinal10784((DWORD)(a0))

#define ITEMSCalculateRuneItemMods(a0, a1, a2) \
	D2CommonOrdinal10867((DWORD)(a0), (DWORD)(a1), (DWORD)(a2))

#define ITEMSGemApplyTypeByIndex(a0) \
	D2CommonOrdinal10819((DWORD)(a0))

#define D2CommonITEMSGetIndexInSet(a0) \
	D2CommonOrdinal10837((DWORD)(a0))

#define ITEMSGetQuiverByIndex(a0) \
	D2CommonOrdinal10782((DWORD)(a0))

#define ITEMSGetRuneWord(a0) \
	D2CommonOrdinal10822((DWORD)(a0))

#define ITEMSGetSetCompletionRecord(a0, a1, a2) \
	D2CommonOrdinal10836((DWORD)(a0), (DWORD)(a1), (DWORD)(a2))

#define ITEMSGetSetItemInfo(a0) \
	D2CommonOrdinal10838((DWORD)(a0))

#define ITEMSGetShootsByIndex(a0) \
	D2CommonOrdinal10780((DWORD)(a0))

#define ITEMSGetStaffMods(a0) \
	D2CommonOrdinal10813((DWORD)(a0))

#define ITEMSGetStorePage(a0) \
	D2CommonOrdinal10788((DWORD)(a0))

#define ITEMSIsAByIndex(a0, a1) \
	D2CommonOrdinal10729((DWORD)(a0), (DWORD)(a1))

#define ITEMSIsMagicOnly(a0) \
	D2CommonOrdinal10792((DWORD)(a0))

#define ITEMSIsNormalOnly(a0) \
	D2CommonOrdinal10791((DWORD)(a0))

#define ITEMSIsReEquip(a0) \
	D2CommonOrdinal10787((DWORD)(a0))

#define ITEMSIsReload(a0) \
	D2CommonOrdinal10786((DWORD)(a0))

#define ITEMSSetGemSockets(a0, a1) \
	D2CommonOrdinal10818((DWORD)(a0), (DWORD)(a1))

#define SkillsAdjustAttackRateToForm(a0) \
	D2CommonOrdinal11043((DWORD)(a0))

#define SkillsGetCountByClass(a0) \
	D2CommonOrdinal11042((DWORD)(a0))

#define SkillsGetFirstByClass(a0) \
	D2CommonOrdinal11041((DWORD)(a0))

#define StatsChangeSetInactiveFlag(a0, a1, a2) \
	D2CommonOrdinal10574((DWORD)(a0), (DWORD)(a1), (DWORD)(a2))

#define StatsGetListWithStateOrFlag(a0, a1, a2) \
	D2CommonOrdinal10483((DWORD)(a0), (DWORD)(a1), (DWORD)(a2))

#define StatsGetNextListWithFlag(a0, a1) \
	D2CommonOrdinal10482((DWORD)(a0), (DWORD)(a1))

#define UnitGetMonsterAttackingWeapon(a0) \
	D2CommonOrdinal10435((DWORD)(a0))

#endif
