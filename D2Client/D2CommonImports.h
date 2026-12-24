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

#define CollisnGetZero() \
	D2CommonOrdinal10016()

#define RoomTileGetThirdArrayCount(ptRoom) \
	D2CommonOrdinal10017((DWORD)(ptRoom))

#define RandomNothingZero() \
	D2CommonOrdinal10018()

#define SkillsNothing(dwUnused1) \
	D2CommonOrdinal10019((DWORD)(dwUnused1))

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
	D2CommonOrdinal10033((DWORD)(ptRoom), (DWORD)(ptCoords))

#define D2CommonDungeonRoomGetNear(ptRoom, pppNear, pdwNumNear) \
	D2CommonOrdinal10034((DWORD)(ptRoom), (DWORD)(pppNear), (DWORD)(pdwNumNear))

#define DungeonRoomGetPlayerUnits(ptRoom) \
	D2CommonOrdinal10035((DWORD)(ptRoom))

#define DungeonActGetInitialLevelId(ptAct) \
	D2CommonOrdinal10036((DWORD)(ptAct))

#define DungeonNewAct(bAct, dwMapSeed, dwClient, dwGame, pPool, nInitLevel, pfnRoomBuilt, \
	pfnTownPlaced)                                                                                \
	D2CommonOrdinal10037((DWORD)(bAct), (DWORD)(dwMapSeed), (DWORD)(dwClient), (DWORD)(dwGame),   \
		(DWORD)(pPool), (DWORD)(nInitLevel), (DWORD)(pfnRoomBuilt), (DWORD)(pfnTownPlaced))

#define DungeonFreeAct(ptAct) \
	D2CommonOrdinal10038((DWORD)(ptAct))

#define DungeonRoomsOverlap(ptFirst, ptSecond) \
	D2CommonOrdinal10039((DWORD)(ptFirst), (DWORD)(ptSecond))

#define DungeonActFindRoomByPoint(hAct, nX, nY) \
	((void *)D2CommonOrdinal10040((DWORD)(hAct), (DWORD)(nX), (DWORD)(nY)))

#define D2CommonDungeonFindRoomGame(hRoomDest, nX, nY) \
	((void *)D2CommonOrdinal10041((DWORD)(hRoomDest), (DWORD)(nX), (DWORD)(nY)))

#define DungeonRoomTestPointInSecondRect(hRoom, nX, nY) \
	D2CommonOrdinal10042((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY))

#define DungeonRoomGetKindFlag(ptRoom) \
	D2CommonOrdinal10043((DWORD)(ptRoom))

#define DungeonGetActStartRoom(ptAct, nLevelId, dwArg, pnX, pnY, dwArg6)                   \
	((void *)D2CommonOrdinal10044((DWORD)(ptAct), (DWORD)(nLevelId), (DWORD)(dwArg), (DWORD)(pnX), \
		(DWORD)(pnY), (DWORD)(dwArg6)))

#define DungeonGetWarpRoom(ptAct, nLevelId, dwArg, pnX, pnY)                               \
	((void *)D2CommonOrdinal10045((DWORD)(ptAct), (DWORD)(nLevelId), (DWORD)(dwArg), (DWORD)(pnX), \
		(DWORD)(pnY)))

#define DungeonActGetDrawnLevel(ptAct) \
	((int)D2CommonOrdinal10046((DWORD)(ptAct)))

#define DungeonRoomGetSecondRectShape(pPrimary, dwUnused) \
	D2CommonOrdinal10047((DWORD)(pPrimary), (DWORD)(dwUnused))

#define DungeonRoomForEachNear(ptRoom, pfnRoomCallback, pContext) \
	D2CommonOrdinal10048((DWORD)(ptRoom), (DWORD)(pfnRoomCallback), (DWORD)(pContext))

#define DungeonRoomFindNearByPoint(ptRoom, nX, nY) \
	((void *)D2CommonOrdinal10049((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY)))

#define DungeonTestRoomGame(hRoom, nX, nY) \
	((void *)D2CommonOrdinal10050((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY)))

#define DungeonRoomGetScaledBounds(pRoom, prc) \
	D2CommonOrdinal10051((DWORD)(pRoom), (DWORD)(prc))

#define DungeonRoomGetRectLTRB(pRoom, prc) \
	D2CommonOrdinal10052((DWORD)(pRoom), (DWORD)(prc))

#define DungeonRoomGetLight(ptRoom, pbIntensity, pbRed, pbGreen, pbBlue)                  \
	D2CommonOrdinal10053((DWORD)(ptRoom), (DWORD)(pbIntensity), (DWORD)(pbRed), (DWORD)(pbGreen), \
		(DWORD)(pbBlue))

#define DungeonRoomGetPresetUnits(ptRoom) \
	D2CommonOrdinal10054((DWORD)(ptRoom))

#define DungeonActGetFirstRoom(ptAct) \
	((void *)D2CommonOrdinal10055((DWORD)(ptAct)))

#define D2CommonDungeonRoomGetLevelId(ptRoom) \
	D2CommonOrdinal10056((DWORD)(ptRoom))

#define DungeonRoomGetVisLevel(ptRoom, nIndex) \
	((int)D2CommonOrdinal10057((DWORD)(ptRoom), (DWORD)(nIndex)))

#define DungeonRoomGetLevelIdChecked(ptRoom) \
	D2CommonOrdinal10058((DWORD)(ptRoom))

#define DungeonRoomHasExitFlags(ptRoom) \
	((BOOL)D2CommonOrdinal10059((DWORD)(ptRoom)))

#define DungeonRoomGetFileName(ptRoom) \
	((const char *)D2CommonOrdinal10060((DWORD)(ptRoom)))

#define DungeonRoomSwitch(ptFrom, ptTo) \
	D2CommonOrdinal10061(0, 0, (DWORD)(ptFrom), (DWORD)(ptTo))

#define DungeonActFindRoomA(ptAct, dwLevelId, dwX, dwY, ptRoom) \
	D2CommonOrdinal10062((DWORD)(ptAct), (DWORD)(dwLevelId), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(ptRoom))

#define DungeonActFindRoomB(ptAct, dwLevelId, dwX, dwY, ptRoom) \
	D2CommonOrdinal10063((DWORD)(ptAct), (DWORD)(dwLevelId), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(ptRoom))

#define DungeonActGetLevelRoom(ptAct, dwX, dwY) \
	D2CommonOrdinal10064((DWORD)(ptAct), (DWORD)(dwX), (DWORD)(dwY))

#define DungeonRoomAddNode(ptRoom, dwType, dwUnitId) \
	D2CommonOrdinal10065((DWORD)(ptRoom), (DWORD)(dwType), (DWORD)(dwUnitId))

#define DungeonRoomFreeNodes(ptRoom) \
	D2CommonOrdinal10066((DWORD)(ptRoom))

#define DungeonRoomGetNodes(ptRoom) \
	D2CommonOrdinal10067((DWORD)(ptRoom))

#define DungeonActGetFirstActiveRoom(ptAct) \
	((void *)D2CommonOrdinal10068((DWORD)(ptAct)))

#define DungeonActGetNextActiveRoom(ptAct, ptRoom) \
	((void *)D2CommonOrdinal10069((DWORD)(ptAct), (DWORD)(ptRoom)))

#define DungeonRoomCanRelease(ptAct, ptRoom) \
	((BOOL)D2CommonOrdinal10070((DWORD)(ptAct), (DWORD)(ptRoom)))

#define DungeonRoomIsIdle(ptRoom) \
	((BOOL)D2CommonOrdinal10071((DWORD)(ptRoom)))

#define DungeonRoomNearAllFlagged(ptRoom) \
	((BOOL)D2CommonOrdinal10072((DWORD)(ptRoom)))

#define DungeonRoomTestPopulated(ptRoom) \
	D2CommonOrdinal10073((DWORD)(ptRoom))

#define DungeonRoomSetPopulated(ptRoom, fSet) \
	D2CommonOrdinal10074((DWORD)(ptRoom), (DWORD)(fSet))

#define DungeonActRemoveRoom(ptAct, ptRoom) \
	D2CommonOrdinal10075((DWORD)(ptAct), (DWORD)(ptRoom))

#define DungeonRoomChangeLevel(ptFrom, ptTo) \
	D2CommonOrdinal10076((DWORD)(ptFrom), (DWORD)(ptTo))

#define DungeonActFreeIdleLevels(ptAct) \
	D2CommonOrdinal10077((DWORD)(ptAct))

#define DungeonRoomAddClient(ptRoom, hClient) \
	D2CommonOrdinal10078((DWORD)(ptRoom), (DWORD)(hClient))

#define DungeonRoomRemoveClient(ptRoom, hClient) \
	D2CommonOrdinal10079((DWORD)(ptRoom), (DWORD)(hClient))

#define DungeonRoomTickEmptyCounter(ptRoom) \
	D2CommonOrdinal10080((DWORD)(ptRoom))

#define DungeonRoomIsTown(ptRoom) \
	((BOOL)D2CommonOrdinal10081((DWORD)(ptRoom)))

#define DungeonRoomIsNone(ptRoom) \
	((BOOL)D2CommonOrdinal10082((DWORD)(ptRoom)))

#define DungeonRoomTestSkipsChangedList(ptRoom) \
	D2CommonOrdinal10083((DWORD)(ptRoom))

#define DungeonActGetTownLevelId(bAct) \
	D2CommonOrdinal10084((DWORD)(bAct))

#define DungeonLevelIsTown(nLevelId) \
	((BOOL)D2CommonOrdinal10085((DWORD)(nLevelId)))

#define DungeonRoomGetOutdoorFlag(ptRoom) \
	D2CommonOrdinal10086((DWORD)(ptRoom))

#define DungeonActGetDrlgAct(ptAct) \
	D2CommonOrdinal10087((DWORD)(ptAct))

#define DungeonActGetMapSeed(ptAct) \
	D2CommonOrdinal10088((DWORD)(ptAct))

#define DungeonActCountLevelRooms(ptAct, nLevelId) \
	((int)D2CommonOrdinal10089((DWORD)(ptAct), (DWORD)(nLevelId)))

#define DungeonRoomShowWarpTiles(ptRoom, nExit) \
	D2CommonOrdinal10090((DWORD)(ptRoom), (DWORD)(nExit))

#define DungeonRoomHideWarpTiles(ptRoom, nExit) \
	D2CommonOrdinal10091((DWORD)(ptRoom), (DWORD)(nExit))

#define DungeonRoomUpdateDoors(ptRoom, nX, nY, fReopen) \
	D2CommonOrdinal10092((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(fReopen))

#define DungeonRoomGetPoints(ptRoom, pptPoints, pnCount) \
	D2CommonOrdinal10093((DWORD)(ptRoom), (DWORD)(pptPoints), (DWORD)(pnCount))

#define DungeonGetLogicValue(ptRoom, nX, nY) \
	((int)D2CommonOrdinal10094((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY)))

#define DungeonRoomGetLogicNode(ptRoom, nX, nY) \
	D2CommonOrdinal10095((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY))

#define DungeonRoomGetLogicList(ptRoom) \
	D2CommonOrdinal10096((DWORD)(ptRoom))

#define DungeonGetPortalLevels(pPool, dwMask, ppnLevels, pnCount) \
	D2CommonOrdinal10097((DWORD)(pPool), (DWORD)(dwMask), (DWORD)(ppnLevels), (DWORD)(pnCount))

#define DungeonGetPortalLevelBit(nLevelId) \
	D2CommonOrdinal10098((DWORD)(nLevelId))

#define DungeonRoomIncPlayerUnits(ptRoom) \
	D2CommonOrdinal10099((DWORD)(ptRoom))

#define DungeonRoomDecPlayerUnits(ptRoom) \
	D2CommonOrdinal10100((DWORD)(ptRoom))

#define DungeonRoomSetHold(ptRoom, fClear) \
	D2CommonOrdinal10101((DWORD)(ptRoom), (DWORD)(fClear))

#define DungeonActSetRoomMadeCallback(ptAct, dwValue) \
	D2CommonOrdinal10102((DWORD)(ptAct), (DWORD)(dwValue))

#define DungeonRoomAnimateNear(ptRoom) \
	D2CommonOrdinal10103((DWORD)(ptRoom))

#define DungeonActSyncAnimFrames(ptAct, ptFrom, ptTo) \
	D2CommonOrdinal10104((DWORD)(ptAct), (DWORD)(ptFrom), (DWORD)(ptTo))

#define DungeonRoomRingBufferPush(hRoom, dwValue) \
	D2CommonOrdinal10105((DWORD)(hRoom), (DWORD)(dwValue))

#define DungeonCalcScreenToTile(pnA, pnB) \
	D2CommonOrdinal10106((DWORD)(pnA), (DWORD)(pnB))

#define EnvScreenToTilePair(pnA, pnB) \
	D2CommonOrdinal10107((DWORD)(pnA), (DWORD)(pnB))

#define D2CommonEnvScreenToTilePairRaw(pnA, pnB) \
	D2CommonOrdinal10108((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcTileToScreen(pnA, pnB) \
	D2CommonOrdinal10109((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcSubtileToScreen(pnA, pnB) \
	D2CommonOrdinal10110((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcScaledSubtileToScreen(pnA, pnB) \
	D2CommonOrdinal10111((DWORD)(pnA), (DWORD)(pnB))

#define EnvTileToSubtile(pnA, pnB) \
	D2CommonOrdinal10112((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcScreenToTileFloor(nA, nB, pnOut1, pnOut2) \
	D2CommonOrdinal10113((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOut1), (DWORD)(pnOut2))

#define DungeonCalcTileToScreenOffset(nA, nB, pnOut1, pnOut2) \
	D2CommonOrdinal10114((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOut1), (DWORD)(pnOut2))

#define EnvComputeTileBoundsPair(nA, nB, pnOutC, pnOutD) \
	D2CommonOrdinal10115((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOutC), (DWORD)(pnOutD))

#define EnvComputeScreenOriginPair(nA, nB, pnOutC, pnOutD) \
	D2CommonOrdinal10116((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOutC), (DWORD)(pnOutD))

#define CollisnTestPoint(hRoom, nX, nY, dwPattern) \
	((WORD)D2CommonOrdinal10117((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern)))

#define CollisnTestSize(hRoom, nX, nY, nSize, dwPattern)                          \
	((WORD)D2CommonOrdinal10118((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nSize), \
		(DWORD)(dwPattern)))

#define CollisnTestArea(hRoom, nX, nY, nWidth, nHeight, dwPattern)                                   \
	((WORD)D2CommonOrdinal10119((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwPattern)))

#define CollisnTestPattern(hRoom, nX, nY, ePattern, dwPattern)                       \
	((WORD)D2CommonOrdinal10120((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), \
		(DWORD)(dwPattern)))

#define CollisnTestPatternAny(hRoom, nX, nY, ePattern, dwPattern)                    \
	((WORD)D2CommonOrdinal10121((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), \
		(DWORD)(dwPattern)))

#define CollisnClearPoint(hRoom, nX, nY, dwPattern) \
	D2CommonOrdinal10122((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern))

#define CollisnClearSize(hRoom, nX, nY, nSize, dwPattern) \
	D2CommonOrdinal10123((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nSize), (DWORD)(dwPattern))

#define CollisnClearArea(hRoom, nX, nY, nWidth, nHeight, dwPattern)                           \
	D2CommonOrdinal10124((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwPattern))

#define CollisnClearPattern(hRoom, nX, nY, ePattern, dwPattern) \
	D2CommonOrdinal10125((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), (DWORD)(dwPattern))

#define CollisnSetPoint(hRoom, nX, nY, dwPattern) \
	D2CommonOrdinal10126((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern))

#define CollisnSetSize(hRoom, nX, nY, nSize, dwPattern) \
	D2CommonOrdinal10127((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nSize), (DWORD)(dwPattern))

#define CollisnSetArea(hRoom, nX, nY, nWidth, nHeight, dwPattern)                             \
	D2CommonOrdinal10128((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwPattern))

#define CollisnSetPattern(hRoom, nX, nY, ePattern, dwPattern) \
	D2CommonOrdinal10129((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), (DWORD)(dwPattern))

#define CollisnMoveSize(hRoom, nX, nY, nNewX, nNewY, nSize, dwPattern, dwTestPattern)             \
	((WORD)D2CommonOrdinal10130((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nNewX), (DWORD)(nNewY), \
		(DWORD)(nSize), (DWORD)(dwPattern), (DWORD)(dwTestPattern)))

#define CollisnMovePattern(hRoom, nX, nY, nNewX, nNewY, ePattern, dwPattern, dwTestPattern)       \
	((WORD)D2CommonOrdinal10131((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nNewX), (DWORD)(nNewY), \
		(DWORD)(ePattern), (DWORD)(dwPattern), (DWORD)(dwTestPattern)))

#define CollisnDualUpdate(dwFromRoom, dwFromX, dwFromY, dwToRoom, dwToX, dwToY, dwCollisionPattern, \
	dwCollisionMask)                                                                                        \
	D2CommonOrdinal10132((DWORD)(dwFromRoom), (DWORD)(dwFromX), (DWORD)(dwFromY), (DWORD)(dwToRoom),        \
		(DWORD)(dwToX), (DWORD)(dwToY), (DWORD)(dwCollisionPattern), (DWORD)(dwCollisionMask))

#define CollisnFindSpawnPointNear(hRoom, ptSpawnPoint, nSize, dwPattern, fFallback)                  \
	((void *)D2CommonOrdinal10133((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(fFallback)))

#define CollisnFindSpawnPointRadius(hRoom, ptSpawnPoint, nSize, dwPattern, fFallback, nMaxRadius)    \
	((void *)D2CommonOrdinal10134((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(fFallback), (DWORD)(nMaxRadius)))

#define CollisnFindFreeArea(hRoom, ptCoord, nSize, dwPattern, pptRoom)                 \
	D2CommonOrdinal10135((DWORD)(hRoom), (DWORD)(ptCoord), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(pptRoom))

#define CollisnFindSpawnPointStep(hRoom, ptSpawnPoint, nSize, dwPattern, nStep)                      \
	((void *)D2CommonOrdinal10136((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(nStep)))

#define CollisnFindSpawnPointField(hRoom, ptSpawnPoint, ptField, nSize, dwPattern, dwFieldPattern, \
	fFallback)                                                                                             \
	((void *)D2CommonOrdinal10137((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(ptField), (DWORD)(nSize), \
		(DWORD)(dwPattern), (DWORD)(dwFieldPattern), (DWORD)(fFallback)))

#define PathNothingThird() \
	D2CommonOrdinal10138()

#define PathNothingFourth() \
	D2CommonOrdinal10139()

#define PathGetWaypointSquare(hUnit, pnX, pnY) \
	D2CommonOrdinal10140((DWORD)(hUnit), (DWORD)(pnX), (DWORD)(pnY))

#define PathCompute(ptPath, hUnit) \
	D2CommonOrdinal10141((DWORD)(ptPath), (DWORD)(hUnit))

#define PathReplaceCollisionMask(hUnit, fForce) \
	D2CommonOrdinal10142((DWORD)(hUnit), (DWORD)(fForce))

#define PathSetCollisionTracking(ptPath, fSet) \
	D2CommonOrdinal10143((DWORD)(ptPath), (DWORD)(fSet))

#define PathSetVelocity(ptPath, dwValue) \
	D2CommonOrdinal10144((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetVelocity(ptPath) \
	D2CommonOrdinal10145((DWORD)(ptPath))

#define PathSetMaxVelocity(ptPath, dwValue) \
	D2CommonOrdinal10146((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetMaxVelocity(ptPath) \
	D2CommonOrdinal10147((DWORD)(ptPath))

#define PathSetAccel(ptPath, dwValue) \
	D2CommonOrdinal10148((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetAccel(ptPath) \
	D2CommonOrdinal10149((DWORD)(ptPath))

#define PathCreate(pPool, dwRoom, dwX, dwY, hUnit, fFlag)                                     \
	D2CommonOrdinal10150((DWORD)(pPool), (DWORD)(dwRoom), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(hUnit), \
		(DWORD)(fFlag))

#define PathClearSteps(ptPath) \
	D2CommonOrdinal10151((DWORD)(ptPath))

#define PathGetStepCount(ptPath) \
	D2CommonOrdinal10152((DWORD)(ptPath))

#define PathGetStepIndex(ptPath) \
	D2CommonOrdinal10153((DWORD)(ptPath))

#define PathFreePool(pPool, p) \
	D2CommonOrdinal10154((DWORD)(pPool), (DWORD)(p))

#define PathGetSteps(ptPath, ppSteps) \
	D2CommonOrdinal10155((DWORD)(ptPath), (DWORD)(ppSteps))

#define PathGetFacing(ptPath) \
	((BYTE)D2CommonOrdinal10156((DWORD)(ptPath)))

#define PathGetTargetFacing(ptPath) \
	((BYTE)D2CommonOrdinal10157((DWORD)(ptPath)))

#define PathSetFacingSmoothed(ptPath, bDir) \
	D2CommonOrdinal10158((DWORD)(ptPath), (DWORD)(bDir))

#define PathSetFacingImmediate(ptPath, bDir) \
	D2CommonOrdinal10159((DWORD)(ptPath), (DWORD)(bDir))

#define PathGetGameX(ptPath) \
	D2CommonOrdinal10160((DWORD)(ptPath))

#define PathGetGameY(ptPath) \
	D2CommonOrdinal10161((DWORD)(ptPath))

#define PathGetScreenX(ptPath) \
	D2CommonOrdinal10162((DWORD)(ptPath))

#define PathGetScreenY(ptPath) \
	D2CommonOrdinal10163((DWORD)(ptPath))

#define PathGetRoom(ptPath) \
	D2CommonOrdinal10164((DWORD)(ptPath))

#define PathSetRoom(ptPath, hRoom) \
	D2CommonOrdinal10165((DWORD)(ptPath), (DWORD)(hRoom))

#define PathGetPrevRoom(ptPath) \
	D2CommonOrdinal10166((DWORD)(ptPath))

#define PathClearPrevRoom(ptPath) \
	D2CommonOrdinal10167((DWORD)(ptPath))

#define PathSetTargetCoord(ptPath, wX, wY) \
	D2CommonOrdinal10168((DWORD)(ptPath), (DWORD)(wX), (DWORD)(wY))

#define PathGetTargetSnapshot(ptPath, pdwTargetType, pdwTargetId) \
	D2CommonOrdinal10169((DWORD)(ptPath), (DWORD)(pdwTargetType), (DWORD)(pdwTargetId))

#define PathTestLeftRoom(ptPath) \
	D2CommonOrdinal10170((DWORD)(ptPath))

#define PathSetLeftRoom(ptPath, fSet) \
	D2CommonOrdinal10171((DWORD)(ptPath), (DWORD)(fSet))

#define PathTestCollisionTracking(ptPath) \
	D2CommonOrdinal10172((DWORD)(ptPath))

#define PathGetTargetX(ptPath) \
	((WORD)D2CommonOrdinal10173((DWORD)(ptPath)))

#define PathGetTargetY(ptPath) \
	((WORD)D2CommonOrdinal10174((DWORD)(ptPath)))

#define PathGetStepX(ptPath) \
	((WORD)D2CommonOrdinal10175((DWORD)(ptPath)))

#define PathGetStepY(ptPath) \
	((WORD)D2CommonOrdinal10176((DWORD)(ptPath)))

#define PathSetTarget(ptPath, hTarget) \
	D2CommonOrdinal10177((DWORD)(ptPath), (DWORD)(hTarget))

#define PathGetTarget(ptPath) \
	D2CommonOrdinal10178((DWORD)(ptPath))

#define PathGetCollisionMask(ptPath) \
	D2CommonOrdinal10179((DWORD)(ptPath))

#define PathSetCollisionMask(ptPath, dwValue) \
	D2CommonOrdinal10180((DWORD)(ptPath), (DWORD)(dwValue))

#define PathSetCollisionTestMask(ptPath, dwValue) \
	D2CommonOrdinal10181((DWORD)(ptPath), (DWORD)(dwValue))

#define PathSetType(ptPath, eType) \
	D2CommonOrdinal10182((DWORD)(ptPath), (DWORD)(eType))

#define PathRestoreType(ptPath) \
	D2CommonOrdinal10183((DWORD)(ptPath))

#define PathGetType(ptPath) \
	D2CommonOrdinal10184((DWORD)(ptPath))

#define PathSetDistMax(ptPath, bDist) \
	D2CommonOrdinal10185((DWORD)(ptPath), (DWORD)(bDist))

#define PathGetDistMax(ptPath) \
	((BYTE)D2CommonOrdinal10186((DWORD)(ptPath)))

#define PathSetSquareCountdown(ptPath, bValue) \
	D2CommonOrdinal10187((DWORD)(ptPath), (DWORD)(bValue))

#define PathGetSquareCountdown(ptPath) \
	((BYTE)D2CommonOrdinal10188((DWORD)(ptPath)))

#define PathSetSearchReach(ptPath, bValue) \
	D2CommonOrdinal10189((DWORD)(ptPath), (DWORD)(bValue))

#define PathStepFacing(ptPath) \
	D2CommonOrdinal10190((DWORD)(ptPath))

#define PathGetRawX(ptPath) \
	D2CommonOrdinal10191((DWORD)(ptPath))

#define PathGetRawY(ptPath) \
	D2CommonOrdinal10192((DWORD)(ptPath))

#define PathSetRawX(ptPath, dwValue) \
	D2CommonOrdinal10193((DWORD)(ptPath), (DWORD)(dwValue))

#define PathSetRawY(ptPath, dwValue) \
	D2CommonOrdinal10194((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetSavedSteps(ptPath, ppSteps2) \
	D2CommonOrdinal10195((DWORD)(ptPath), (DWORD)(ppSteps2))

#define PathGetSavedStepX(ptPath) \
	((WORD)D2CommonOrdinal10196((DWORD)(ptPath)))

#define PathGetSavedStepY(ptPath) \
	((WORD)D2CommonOrdinal10197((DWORD)(ptPath)))

#define PathGetLineOfSight(ptPath) \
	((WORD)D2CommonOrdinal10198((DWORD)(ptPath)))

#define PathGetCachedCollision(ptPath) \
	((WORD)D2CommonOrdinal10199((DWORD)(ptPath)))

#define PathSetFacingFree(ptPath, fFree) \
	D2CommonOrdinal10200((DWORD)(ptPath), (DWORD)(fFree))

#define PathClearKeptTarget(ptPath) \
	D2CommonOrdinal10201((DWORD)(ptPath))

#define PathSetStopDistance(ptPath, bValue) \
	D2CommonOrdinal10202((DWORD)(ptPath), (DWORD)(bValue))

#define PathGetStopDistance(ptPath) \
	((BYTE)D2CommonOrdinal10203((DWORD)(ptPath)))

#define PathSetTargetOffset(ptPath, bValue67, bValue68) \
	D2CommonOrdinal10204((DWORD)(ptPath), (DWORD)(bValue67), (DWORD)(bValue68))

#define PathSetMoving(ptPath, fSet) \
	D2CommonOrdinal10205((DWORD)(ptPath), (DWORD)(fSet))

#define PathTestMoving(ptPath) \
	D2CommonOrdinal10206((DWORD)(ptPath))

#define PathGetCollisionPatternByUnit(hUnit) \
	D2CommonOrdinal10207((DWORD)(hUnit))

#define PathSetCollisionPatternByUnit(hUnit, dwValue) \
	D2CommonOrdinal10208((DWORD)(hUnit), (DWORD)(dwValue))

#define PathUnitSetPeriodicRecalc(hUnit, fSet) \
	D2CommonOrdinal10209((DWORD)(hUnit), (DWORD)(fSet))

#define PathUnitPeriodicRecalc(hUnit) \
	D2CommonOrdinal10210((DWORD)(hUnit))

#define PathResetCollisionPattern(hUnit) \
	D2CommonOrdinal10211((DWORD)(hUnit))

#define StepGetSquareDirection(nX1, nY1, nX2, nY2) \
	((int)D2CommonOrdinal10212((DWORD)(nX1), (DWORD)(nY1), (DWORD)(nX2), (DWORD)(nY2)))

#define PathTurnToSquare(ptPath, nX, nY, fImmediate) \
	D2CommonOrdinal10213((DWORD)(ptPath), (DWORD)(nX), (DWORD)(nY), (DWORD)(fImmediate))

#define PathSetRecalcBudget(ptPath, nDist) \
	D2CommonOrdinal10214((DWORD)(ptPath), (DWORD)(nDist))

#define PathGetRecalcBudget(ptPath) \
	((BYTE)D2CommonOrdinal10215((DWORD)(ptPath)))

#define PathAddRecalcBudget(ptPath, nDelta) \
	D2CommonOrdinal10216((DWORD)(ptPath), (DWORD)(nDelta))

#define PathDistanceSquared(nX1, nY1, nX2, nY2) \
	((int)D2CommonOrdinal10217((DWORD)(nX1), (DWORD)(nY1), (DWORD)(nX2), (DWORD)(nY2)))

#define PathFreeIfSet(hUnit) \
	D2CommonOrdinal10218((DWORD)(hUnit))

#define PathSetCollisionByType(hUnit) \
	D2CommonOrdinal10219((DWORD)(hUnit))

#define PathClearCollisionByType(hUnit, fFlag) \
	((BOOL)D2CommonOrdinal10220((DWORD)(hUnit), (DWORD)(fFlag)))

#define PathGetEndX(ptPath) \
	((WORD)D2CommonOrdinal10221((DWORD)(ptPath)))

#define PathGetEndY(ptPath) \
	((WORD)D2CommonOrdinal10222((DWORD)(ptPath)))

#define StepUnitWalk(hUnit, nSpeed) \
	((BOOL)D2CommonOrdinal10223((DWORD)(hUnit), (DWORD)(nSpeed)))

#define StepUnitTestAtTarget(ptUnit) \
	((BOOL)D2CommonOrdinal10224((DWORD)(ptUnit)))

#define PathClearIfExists(hUnit) \
	D2CommonOrdinal10225((DWORD)(hUnit))

#define StepTeleportUnit(ptPath, dwUnused, hRoomDest, nX, nY)                                \
	((BOOL)D2CommonOrdinal10226((DWORD)(ptPath), (DWORD)(dwUnused), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepTeleportUnitForceRecalc(ptPath, dwUnused, hRoomDest, nX, nY)                     \
	((BOOL)D2CommonOrdinal10227((DWORD)(ptPath), (DWORD)(dwUnused), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepPlaceUnit(ptPath, dwUnused, hRoomDest, nX, nY)                                   \
	((BOOL)D2CommonOrdinal10228((DWORD)(ptPath), (DWORD)(dwUnused), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepMoveUnit(ptPath, hUnit, hRoomDest, nX, nY)                                    \
	((BOOL)D2CommonOrdinal10229((DWORD)(ptPath), (DWORD)(hUnit), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepSnapToSquare(ptPath) \
	D2CommonOrdinal10230((DWORD)(ptPath))

#define StepTestSquareCrossed(ptPath) \
	D2CommonOrdinal10231((DWORD)(ptPath))

#define StepRideHorse(hRiderUnit, hHorseUnit) \
	((void(__stdcall *)(void *, void *))D2CommonOrdinal10232)((void *)(hRiderUnit), (void *)(hHorseUnit))

#define StepUnitRecalcPath(ptUnit, dwHasTarget) \
	D2CommonOrdinal10233((DWORD)(ptUnit), (DWORD)(dwHasTarget))

#define PathTestHasMoreSteps(hUnit) \
	((BOOL)D2CommonOrdinal10234((DWORD)(hUnit)))

#define PathNothingFirst() \
	D2CommonOrdinal10235()

#define PathNothingZero(dwUnused1, dwUnused2) \
	D2CommonOrdinal10236((DWORD)(dwUnused1), (DWORD)(dwUnused2))

#define INVENTORYCreate(pPool, dwUnitId, dwUnitType, dwClassId, dwSkipLocInfo)               \
	D2CommonOrdinal10237((DWORD)(pPool), (DWORD)(dwUnitId), (DWORD)(dwUnitType), (DWORD)(dwClassId), \
		(DWORD)(dwSkipLocInfo))

#define INVENTORYDestroy(ptInventory) \
	D2CommonOrdinal10238((DWORD)(ptInventory))

#define INVENTORYAddItem(ptInventory, hItem, dwCategory) \
	((BOOL)D2CommonOrdinal10239((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(dwCategory)))

#define INVENTORYRemoveItem(ptInventory, hItemKey) \
	D2CommonOrdinal10240((DWORD)(ptInventory), (DWORD)(hItemKey))

#define INVENTORYTestHasItem(ptInventory, hItemKey) \
	((BOOL)D2CommonOrdinal10241((DWORD)(ptInventory), (DWORD)(hItemKey)))

#define INVENTORYFindFreeSpace(ptInventory, hItem, nRecord, pnX, pnY, bPage)                  \
	((BOOL)D2CommonOrdinal10242((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nRecord), (DWORD)(pnX), \
		(DWORD)(pnY), (DWORD)(bPage)))

#define INVENTORYPlaceItem(ptInventory, hItem, nRecord, dwClient, bPage)                           \
	((BOOL)D2CommonOrdinal10243((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nRecord), (DWORD)(dwClient), \
		(DWORD)(bPage)))

#define INVENTORYTestPlaceAt(ptInventory, hItem, nX, nY, nRecord, phItemFound, pnCount, bPage) \
	((BOOL)D2CommonOrdinal10244((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nX), (DWORD)(nY),        \
		(DWORD)(nRecord), (DWORD)(phItemFound), (DWORD)(pnCount), (DWORD)(bPage)))

#define INVENTORYTestSwapAt(ptInventory, hItem, nX, nY, nRecord, phItemFound, bPage)    \
	((BOOL)D2CommonOrdinal10245((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nX), (DWORD)(nY), \
		(DWORD)(nRecord), (DWORD)(phItemFound), (DWORD)(bPage)))

#define INVENTORYPlaceItemAt(ptInventory, hItem, nX, nY, nRecord, dwClient, bPage)      \
	((BOOL)D2CommonOrdinal10246((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nX), (DWORD)(nY), \
		(DWORD)(nRecord), (DWORD)(dwClient), (DWORD)(bPage)))

#define INVENTORYRemoveItemAt(ptInventory, nX, nY, nRecord, dwClient, bPage)       \
	D2CommonOrdinal10247((DWORD)(ptInventory), (DWORD)(nX), (DWORD)(nY), (DWORD)(nRecord), \
		(DWORD)(dwClient), (DWORD)(bPage))

#define INVENTORYClearGrid(ptInventory) \
	D2CommonOrdinal10248((DWORD)(ptInventory))

#define INVENTORYGetItemAt(ptInventory, nX, nY, pnItemX, pnItemY, nRecord, bPage)                    \
	D2CommonOrdinal10249((DWORD)(ptInventory), (DWORD)(nX), (DWORD)(nY), (DWORD)(pnItemX), (DWORD)(pnItemY), \
		(DWORD)(nRecord), (DWORD)(bPage))

#define INVENTORYSetLocSlot(ptInventory, hValue, nIndex) \
	((BOOL)D2CommonOrdinal10250((DWORD)(ptInventory), (DWORD)(hValue), (DWORD)(nIndex)))

#define INVENTORYClearLocSlot(ptInventory, nIndex) \
	D2CommonOrdinal10251((DWORD)(ptInventory), (DWORD)(nIndex))

#define INVENTORYGetEquipField(dwPlayer, ptInventory, pdwOut, dwSlotSel) \
	D2CommonOrdinal10252((DWORD)(dwPlayer), (DWORD)(ptInventory), (DWORD)(pdwOut), (DWORD)(dwSlotSel))

#define INVENTORYTestEquipCompat(hInventory, dwWeaponClass) \
	((BOOL)D2CommonOrdinal10253((DWORD)(hInventory), (DWORD)(dwWeaponClass)))

#define INVENTORYGetLocSlot(ptInventory, nIndex) \
	D2CommonOrdinal10254((DWORD)(ptInventory), (DWORD)(nIndex))

#define INVENTORYFindEquippedMatch(ptInventory) \
	D2CommonOrdinal10255((DWORD)(ptInventory))

#define INVENTORYGetBodyLocItem(ptInventory, nLoc) \
	D2CommonOrdinal10256((DWORD)(ptInventory), (DWORD)(nLoc))

#define INVENTORYFindSlotIndex(ptInventory, hItem) \
	((int)D2CommonOrdinal10257((DWORD)(ptInventory), (DWORD)(hItem)))

#define INVENTORYSetCursorItem(ptInventory, dwValue) \
	D2CommonOrdinal10258((DWORD)(ptInventory), (DWORD)(dwValue))

#define INVENTORYGetCursorItem(ptInventory) \
	D2CommonOrdinal10259((DWORD)(ptInventory))

#define INVENTORYFindGridStack(ptInventory, dwWantedKind, hExclude) \
	D2CommonOrdinal10260((DWORD)(ptInventory), (DWORD)(dwWantedKind), (DWORD)(hExclude))

#define INVENTORYFindEquippedStack(ptInventory, dwWantedKind, hExclude) \
	D2CommonOrdinal10261((DWORD)(ptInventory), (DWORD)(dwWantedKind), (DWORD)(hExclude))

#define INVENTORYFindGridBook(ptInventory, hItem2, hExclude) \
	D2CommonOrdinal10262((DWORD)(ptInventory), (DWORD)(hItem2), (DWORD)(hExclude))

#define INVENTORYPlaceBeltItem(ptInventory, hItem, nSlot) \
	((BOOL)D2CommonOrdinal10263((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nSlot)))

#define INVENTORYClearBeltSlot(ptInventory, nSlot) \
	D2CommonOrdinal10264((DWORD)(ptInventory), (DWORD)(nSlot))

#define D2CommonINVENTORYTestItemFits(ptInventory, hItem) \
	D2CommonOrdinal10265((DWORD)(ptInventory), (DWORD)(hItem))

#define INVENTORYFindBeltSlot(ptInventory, hItem, pnSlot) \
	((BOOL)D2CommonOrdinal10266((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(pnSlot)))

#define INVENTORYAddBeltItem(ptInventory, hItem) \
	((BOOL)D2CommonOrdinal10267((DWORD)(ptInventory), (DWORD)(hItem)))

#define INVENTORYGetBeltSlot(ptInventory, nSlot) \
	D2CommonOrdinal10268((DWORD)(ptInventory), (DWORD)(nSlot))

#define INVENTORYGetBeltSlotFor(ptInventory, hItem, nSlot, phItem) \
	((BOOL)D2CommonOrdinal10269((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nSlot), (DWORD)(phItem)))

#define INVENTORYFindShieldInHands(ptInventory, phItem) \
	((BOOL)D2CommonOrdinal10270((DWORD)(ptInventory), (DWORD)(phItem)))

#define INVENTORYGetWeapon(ptInventory, phItem, pnLoc, pfPrimaryWeapon)        \
	((BOOL)D2CommonOrdinal10271((DWORD)(ptInventory), (DWORD)(phItem), (DWORD)(pnLoc), \
		(DWORD)(pfPrimaryWeapon)))

#define INVENTORYTestTorsoArmorWorn(ptInventory) \
	((BOOL)D2CommonOrdinal10272((DWORD)(ptInventory)))

#define INVENTORYTestSlotFits(ptInventory, dwItem, nSlotIndex, dwRecord)            \
	((BOOL)D2CommonOrdinal10273((DWORD)(ptInventory), (DWORD)(dwItem), (DWORD)(nSlotIndex), \
		(DWORD)(dwRecord)))

#define INVENTORYGetCategoryListHead(ptInventory) \
	((void *)D2CommonOrdinal10274((DWORD)(ptInventory)))

#define INVENTORYGetCategoryListHeadAlt(ptInventory) \
	((void *)D2CommonOrdinal10275((DWORD)(ptInventory)))

#define INVENTORYClearCategoryList(ptInventory) \
	D2CommonOrdinal10276((DWORD)(ptInventory))

#define INVENTORYGetDeltaListHead(ptInventory) \
	((void *)D2CommonOrdinal10277((DWORD)(ptInventory)))

#define INVENTORYClearDeltaList(ptInventory) \
	D2CommonOrdinal10278((DWORD)(ptInventory))

#define INVENTORYAddDeltaNode(ptInventory, hItem) \
	D2CommonOrdinal10279((DWORD)(ptInventory), (DWORD)(hItem))

#define INVENTORYGetCategoryListCount(ptInventory) \
	D2CommonOrdinal10280((DWORD)(ptInventory))

#define INVENTORYFindGridItemByType(ptInventory, dwItemType, hExclude) \
	D2CommonOrdinal10281((DWORD)(ptInventory), (DWORD)(dwItemType), (DWORD)(hExclude))

#define INVENTORYFindEquippedByType(ptInventory, dwItemType, hExclude) \
	D2CommonOrdinal10282((DWORD)(ptInventory), (DWORD)(dwItemType), (DWORD)(hExclude))

#define INVENTORYFindEquippedByCode(ptInventory, dwCode, hExclude) \
	D2CommonOrdinal10283((DWORD)(ptInventory), (DWORD)(dwCode), (DWORD)(hExclude))

#define INVENTORYCountEquippedSetItems(ptInventory, dwSetRow) \
	D2CommonOrdinal10284((DWORD)(ptInventory), (DWORD)(dwSetRow))

#define INVENTORYOfferAddDelta(hInventory, hAddItem) \
	D2CommonOrdinal10285((DWORD)(hInventory), (DWORD)(hAddItem))

#define INVENTORYOfferRemoveDelta(hInventory, hRemoveItem) \
	D2CommonOrdinal10286((DWORD)(hInventory), (DWORD)(hRemoveItem))

#define INVENTORYTestCanEquipSlot(hPlayer, ptInventory) \
	((int)D2CommonOrdinal10287((DWORD)(hPlayer), (DWORD)(ptInventory)))

#define INVENTORYSetOwnerId(ptInventory, dwValue) \
	D2CommonOrdinal10288((DWORD)(ptInventory), (DWORD)(dwValue))

#define INVENTORYGetOwnerId(ptInventory) \
	D2CommonOrdinal10289((DWORD)(ptInventory))

#define INVENTORYAppendTrackedNode(ptInventory, dwKey, dwHire, dwKind) \
	D2CommonOrdinal10290((DWORD)(ptInventory), (DWORD)(dwKey), (DWORD)(dwHire), (DWORD)(dwKind))

#define INVENTORYRemoveTrackedNode(ptInventory, dwKey, dwKind) \
	((BOOL)D2CommonOrdinal10291((DWORD)(ptInventory), (DWORD)(dwKey), (DWORD)(dwKind)))

#define INVENTORYGetTrackedListHead(ptInventory) \
	((void *)D2CommonOrdinal10292((DWORD)(ptInventory)))

#define INVENTORYGetTrackedListCount(ptInventory) \
	D2CommonOrdinal10293((DWORD)(ptInventory))

#define INVENTORYWriteSaveHeaderItems(hUnit, ptSaveHeader) \
	D2CommonOrdinal10294((DWORD)(hUnit), (DWORD)(ptSaveHeader))

#define INVENTORYTestBodyLocPlace(hUnit, nLoc, hItem, fNoFitTest) \
	((int)D2CommonOrdinal10295((DWORD)(hUnit), (DWORD)(nLoc), (DWORD)(hItem), (DWORD)(fNoFitTest)))

#define INVENTORYCountFreeCells(hUnit) \
	((int)D2CommonOrdinal10296((DWORD)(hUnit)))

#define INVENTORYTestTradeSpace(pPool, hUnit1, hUnit2, pfFirstFits) \
	((BOOL)D2CommonOrdinal10297((DWORD)(pPool), (DWORD)(hUnit1), (DWORD)(hUnit2), (DWORD)(pfFirstFits)))

#define INVENTORYNothing(dwUnused1, dwUnused2) \
	D2CommonOrdinal10298((DWORD)(dwUnused1), (DWORD)(dwUnused2))

#define D2CommonINVENTORYNodeGetNext(ptNode) \
	D2CommonOrdinal10299((DWORD)(ptNode))

#define D2CommonINVENTORYNodeGetKeyA(ptNode) \
	D2CommonOrdinal10300((DWORD)(ptNode))

#define INVENTORYNodeGetItemId(ptNode) \
	D2CommonOrdinal10301((DWORD)(ptNode))

#define INVENTORYNodeGetCategory(ptNode) \
	D2CommonOrdinal10302((DWORD)(ptNode))

#define INVENTORYNodeSetAcceptedIfWeapon(ptNode, dwValue) \
	D2CommonOrdinal10303((DWORD)(ptNode), (DWORD)(dwValue))

#define INVENTORYNodeGetAccepted(ptNode) \
	D2CommonOrdinal10304((DWORD)(ptNode))

#define D2CommonINVENTORYListFindNode(ptContainer, hItem) \
	D2CommonOrdinal10305((DWORD)(ptContainer), (DWORD)(hItem))

#define INVENTORYNodeGetKeyB(ptNode) \
	D2CommonOrdinal10306((DWORD)(ptNode))

#define INVENTORYNodeGetDeltaItemId(ptNode) \
	D2CommonOrdinal10307((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedNext(ptNode) \
	D2CommonOrdinal10308((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedKey(ptNode) \
	D2CommonOrdinal10309((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedData(ptNode) \
	D2CommonOrdinal10310((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedFlag(ptNode) \
	D2CommonOrdinal10311((DWORD)(ptNode))

#define UnitTestMonsterCombinedFlag(hUnit) \
	D2CommonOrdinal10312((DWORD)(hUnit))

#define UnitTestModeGroup(hUnit) \
	((BOOL)D2CommonOrdinal10313((DWORD)(hUnit)))

#define UnitGetThreeIfInModeGroup(hUnit) \
	D2CommonOrdinal10314((DWORD)(hUnit))

#define UnitGetFirstSkill(hUnit) \
	D2CommonOrdinal10315((DWORD)(hUnit))

#define UnitGetLeftSkill(hUnit) \
	D2CommonOrdinal10316((DWORD)(hUnit))

#define UnitGetRightSkill(hUnit) \
	D2CommonOrdinal10317((DWORD)(hUnit))

#define UnitGetSkillThirdCached(hUnit) \
	D2CommonOrdinal10318((DWORD)(hUnit))

#define UnitSetSkillThirdCached(hUnit, ptSkill) \
	D2CommonOrdinal10319((DWORD)(hUnit), (DWORD)(ptSkill))

#define UnitSetAnimRecord(ptUnit, eType, nClass, nMode) \
	D2CommonOrdinal10320((DWORD)(ptUnit), (DWORD)(eType), (DWORD)(nClass), (DWORD)(nMode))

#define D2CommonUnitGetX(ptUnit) \
	D2CommonOrdinal10321((DWORD)(ptUnit))

#define UnitGetXFixed(ptUnit) \
	D2CommonOrdinal10322((DWORD)(ptUnit))

#define D2CommonUnitSetX(ptUnit, dwX) \
	D2CommonOrdinal10323((DWORD)(ptUnit), (DWORD)(dwX))

#define D2CommonUnitGetY(ptUnit) \
	D2CommonOrdinal10324((DWORD)(ptUnit))

#define UnitGetYFixed(ptUnit) \
	D2CommonOrdinal10325((DWORD)(ptUnit))

#define D2CommonUnitSetY(ptUnit, dwY) \
	D2CommonOrdinal10326((DWORD)(ptUnit), (DWORD)(dwY))

#define UnitGetPosition(ptUnit, ptOut) \
	D2CommonOrdinal10327((DWORD)(ptUnit), (DWORD)(ptOut))

#define UnitGetScreenX(ptUnit) \
	D2CommonOrdinal10328((DWORD)(ptUnit))

#define UnitGetScreenY(ptUnit) \
	D2CommonOrdinal10329((DWORD)(ptUnit))

#define UnitGetScreenPosition(ptUnit, ptOut) \
	D2CommonOrdinal10330((DWORD)(ptUnit), (DWORD)(ptOut))

#define UnitGetSizeX(ptUnit) \
	D2CommonOrdinal10331((DWORD)(ptUnit))

#define UnitGetSizeY(ptUnit) \
	D2CommonOrdinal10332((DWORD)(ptUnit))

#define UnitGetTypeFlags(ptUnit) \
	D2CommonOrdinal10333((DWORD)(ptUnit))

#define UnitCalcGoldBankLimit(dwArg) \
	D2CommonOrdinal10334((DWORD)(dwArg))

#define UnitSetScreenX(ptUnit, dwValue) \
	D2CommonOrdinal10335((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitSetScreenY(ptUnit, dwValue) \
	D2CommonOrdinal10336((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitGetPathRoom(ptUnit) \
	D2CommonOrdinal10337((DWORD)(ptUnit))

#define UnitClearPathRoom(hUnit) \
	D2CommonOrdinal10338((DWORD)(hUnit))

#define UnitSetTarget(ptUnit, hTarget) \
	D2CommonOrdinal10339((DWORD)(ptUnit), (DWORD)(hTarget))

#define UnitGetTargetType(dwUnused, ptUnit) \
	D2CommonOrdinal10340((DWORD)(dwUnused), 0, (DWORD)(ptUnit))

#define UnitGetTargetId(dwUnused, ptUnit) \
	D2CommonOrdinal10341((DWORD)(dwUnused), 0, (DWORD)(ptUnit))

#define UnitSetTargetStrict(ptUnit, hTarget) \
	D2CommonOrdinal10342((DWORD)(ptUnit), (DWORD)(hTarget))

#define UnitSetMode(ptUnit, dwNewMode) \
	((BOOL)D2CommonOrdinal10343((DWORD)(ptUnit), (DWORD)(dwNewMode)))

#define UnitInitModeAnim(ptUnit) \
	((BOOL)D2CommonOrdinal10344((DWORD)(ptUnit)))

#define UnitInitPosition(dwUnused, ptUnit, dwRoom, dwTileX, dwTileY) \
	D2CommonOrdinal10345((DWORD)(ptUnit), (DWORD)(dwRoom), (DWORD)(dwTileX), \
		(DWORD)(dwTileY))

#define UnitSetCollision(hUnit, hRoom, nX, nY) \
	D2CommonOrdinal10346((DWORD)(hUnit), (DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY))

#define UnitClearCollision(ptUnit) \
	D2CommonOrdinal10347((DWORD)(ptUnit))

#define UnitGetObjectNameOffset(ptUnit) \
	D2CommonOrdinal10348((DWORD)(ptUnit))

#define UnitGetLookupBytes(dwArg1Unused, dwIndex, pdwWalkVelocity, pdwRunVelocity)  \
	D2CommonOrdinal10349((DWORD)(dwArg1Unused), (DWORD)(dwIndex), (DWORD)(pdwWalkVelocity), \
		(DWORD)(pdwRunVelocity))

#define UnitGetRoomChanged(ptUnit) \
	D2CommonOrdinal10350((DWORD)(ptUnit))

#define UnitSetRoomChanged(ptUnit, dwValue) \
	D2CommonOrdinal10351((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitSetChanged(hUnit, fEnable) \
	D2CommonOrdinal10352((DWORD)(hUnit), (DWORD)(fEnable))

#define UnitFindSkillByType(hUnit, nSkillId) \
	D2CommonOrdinal10353((DWORD)(hUnit), (DWORD)(nSkillId))

#define UnitTestMonsterSoft(hUnit) \
	((BOOL)D2CommonOrdinal10354((DWORD)(hUnit)))

#define UnitGetWeaponNumber(hUnit) \
	D2CommonOrdinal10355((DWORD)(hUnit))

#define UnitTestPositionClear(hUnitA, hUnitB, dwDistanceAdjust) \
	((BOOL)D2CommonOrdinal10356((DWORD)(hUnitA), (DWORD)(hUnitB), (DWORD)(dwDistanceAdjust)))

#define UnitTestLineBlocked(hUnit1, hUnit2, dwMask) \
	((BOOL)D2CommonOrdinal10357((DWORD)(hUnit1), (DWORD)(hUnit2), (DWORD)(dwMask)))

#define UnitTestLineBlockedIgnoring(hUnit1, hUnit2, dwMask) \
	((BOOL)D2CommonOrdinal10358((DWORD)(hUnit1), (DWORD)(hUnit2), (DWORD)(dwMask)))

#define UnitTestLineBlockedToPoint(hUnit, dwX, dwY, dwMask) \
	((BOOL)D2CommonOrdinal10359((DWORD)(hUnit), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwMask)))

#define UnitGetStateByte(hUnit) \
	D2CommonOrdinal10360((DWORD)(hUnit))

#define UnitGetItemFlagsWord(hUnit) \
	D2CommonOrdinal10361((DWORD)(hUnit))

#define D2CommonUnitGetItemCodeValue(hItem) \
	D2CommonOrdinal10362((DWORD)(hItem))

#define UnitCalcLifePercent(hUnit) \
	((int)D2CommonOrdinal10363((DWORD)(hUnit)))

#define UnitGetAnimMode(ptUnit) \
	D2CommonOrdinal10364((DWORD)(ptUnit))

#define UnitSetAnimMode(ptUnit, dwValue) \
	D2CommonOrdinal10365((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitInitAnimState(ptUnit) \
	D2CommonOrdinal10366((DWORD)(ptUnit))

#define UnitSetAnimSequencePos(ptUnit, dwFrame) \
	D2CommonOrdinal10367((DWORD)(ptUnit), (DWORD)(dwFrame))

#define UnitStepAnimState(ptUnit) \
	D2CommonOrdinal10368((DWORD)(ptUnit))

#define UnitStepAnimPos(ptUnit) \
	D2CommonOrdinal10369((DWORD)(ptUnit))

#define UnitStepAnimPosTo(ptUnit, dwLoopFrame, dwFrameCount) \
	D2CommonOrdinal10370((DWORD)(ptUnit), (DWORD)(dwLoopFrame), (DWORD)(dwFrameCount))

#define UnitUpdateAnimRate(ptUnit) \
	D2CommonOrdinal10371((DWORD)(ptUnit))

#define UnitSetMissileAnimRate(hUnit, dwValue) \
	D2CommonOrdinal10372((DWORD)(hUnit), (DWORD)(dwValue))

#define UnitTestAnimComplete(ptUnit) \
	((BOOL)D2CommonOrdinal10373((DWORD)(ptUnit)))

#define UnitGetAnimFrameAndCount(ptUnit, pdwFrame, pdwCount) \
	D2CommonOrdinal10374((DWORD)(ptUnit), (DWORD)(pdwFrame), (DWORD)(pdwCount))

#define UnitGetAnimPosAndLength(hUnit, pdwPos, pdwLength) \
	D2CommonOrdinal10375((DWORD)(hUnit), (DWORD)(pdwPos), (DWORD)(pdwLength))

#define UnitSetAnimEventFlagByte(ptUnit, dwIndex) \
	D2CommonOrdinal10376((DWORD)(ptUnit), (DWORD)(dwIndex))

#define UnitGetAnimFrameByte(ptUnit, nFrame) \
	D2CommonOrdinal10377((DWORD)(ptUnit), (DWORD)(nFrame))

#define UnitTakeLight(ptUnit) \
	D2CommonOrdinal10378((DWORD)(ptUnit))

#define AddUnitToRoom(ptUnit, hRoom) \
	D2CommonOrdinal10379((DWORD)(ptUnit), (DWORD)(hRoom))

#define UnitRoomAddToChangedList(hUnit) \
	D2CommonOrdinal10380((DWORD)(hUnit))

#define UnitRoomRemoveUnit(hUnit) \
	D2CommonOrdinal10381((DWORD)(hUnit))

#define UnitRoomRemoveFromChangedList(hUnit) \
	D2CommonOrdinal10382((DWORD)(hUnit))

#define UnitRoomSortByTileY(ptRoom) \
	D2CommonOrdinal10383((DWORD)(ptRoom))

#define UnitRoomTestUnitInRoom(ptRoom, hUnit) \
	((BOOL)D2CommonOrdinal10384((DWORD)(ptRoom), (DWORD)(hUnit)))

#define UnitRoomLeave(ptUnit) \
	D2CommonOrdinal10385((DWORD)(ptUnit))

#define UnitRoomClearChangedList(ptRoom) \
	D2CommonOrdinal10386((DWORD)(ptRoom))

#define UnitIsDoor(ptUnit) \
	((BYTE)D2CommonOrdinal10387((DWORD)(ptUnit)))

#define UnitTestObjectSubclassBitZero(hUnit) \
	D2CommonOrdinal10388((DWORD)(hUnit))

#define UnitGetObjectClassInfoPtr(ptUnit) \
	D2CommonOrdinal10389((DWORD)(ptUnit))

#define UnitGetObjectShrine(ptUnit) \
	D2CommonOrdinal10390((DWORD)(ptUnit))

#define UnitSetObjectShrine(ptUnit, dwValue) \
	D2CommonOrdinal10391((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitGetProximityMetric(hUnitA, hUnitB) \
	D2CommonOrdinal10392((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitUtilGetDistance(hUnit, nX, nY) \
	((int)D2CommonOrdinal10393((DWORD)(hUnit), (DWORD)(nX), (DWORD)(nY)))

#define UnitCalcEdgeDistance(hUnitA, hUnitB) \
	D2CommonOrdinal10394((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitUtilIsWithinRange(hUnit, ptCoord, dwRange) \
	((BOOL)D2CommonOrdinal10395((DWORD)(hUnit), (DWORD)(ptCoord), (DWORD)(dwRange)))

#define UnitFindsInit(pPool, ufData, dwRoom, dwX, dwY, dwRadius, dwUnitTest, dwData)           \
	D2CommonOrdinal10396((DWORD)(pPool), (DWORD)(ufData), (DWORD)(dwRoom), (DWORD)(dwX), (DWORD)(dwY), \
		(DWORD)(dwRadius), (DWORD)(dwUnitTest), (DWORD)(dwData))

#define UnitFindsFreeArray(ptRec) \
	D2CommonOrdinal10397((DWORD)(ptRec))

#define UnitFindsFindUnits(ufData) \
	D2CommonOrdinal10398((DWORD)(ufData))

#define UnitFindsSearchRoom(hRoom, paUnits, pfnUnitTest, dwContext) \
	D2CommonOrdinal10400((DWORD)(hRoom), (DWORD)(paUnits), (DWORD)(pfnUnitTest), (DWORD)(dwContext))

#define UnitUtilFindOverlappingUnit(hUnit, pfnTest) \
	D2CommonOrdinal10401((DWORD)(hUnit), (DWORD)(pfnTest))

#define UnitUtilFindUnitAtPoint(hRoom, nX, nY, pfnTest, nSize) \
	D2CommonOrdinal10402((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(pfnTest), (DWORD)(nSize))

#define UnitFindsTestRoomsNear(hDestUnit, hSrcUnit) \
	((BOOL)D2CommonOrdinal10403((DWORD)(hDestUnit), (DWORD)(hSrcUnit)))

#define D2CommonUnitGetInvRecordIndex(hUnit, bPage) \
	((int)D2CommonOrdinal10404((DWORD)(hUnit), (DWORD)(bPage)))

#define UnitTestObjectHasCollision(hUnit) \
	D2CommonOrdinal10405((DWORD)(hUnit))

#define UnitGetDistanceX(hUnitA, hUnitB) \
	D2CommonOrdinal10406((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitGetDistanceY(hUnitA, hUnitB) \
	D2CommonOrdinal10407((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitPathSetExtra(hUnit, dwX, dwY) \
	D2CommonOrdinal10408((DWORD)(hUnit), (DWORD)(dwX), (DWORD)(dwY))

#define UnitSyncPosition(hUnit) \
	D2CommonOrdinal10409((DWORD)(hUnit))

#define UnitSetLinkedUnit(ptUnit, pdwPair) \
	D2CommonOrdinal10410((DWORD)(ptUnit), (DWORD)(pdwPair))

#define UnitSetLinkedUnitIds(ptUnit, dwB4, dwB8) \
	D2CommonOrdinal10411((DWORD)(ptUnit), (DWORD)(dwB4), (DWORD)(dwB8))

#define UnitSetSecondLinkedUnit(ptUnit, pdwPair) \
	D2CommonOrdinal10412((DWORD)(ptUnit), (DWORD)(pdwPair))

#define UnitSetPositionExtra(ptUnit, dwTargetX, dwTargetY) \
	D2CommonOrdinal10413((DWORD)(ptUnit), (DWORD)(dwTargetX), (DWORD)(dwTargetY))

#define UnitUtilSetTestCallback(ptUnit, pfnTest, dwKeptTargetType, dwKeptTargetId) \
	D2CommonOrdinal10414((DWORD)(ptUnit), (DWORD)(pfnTest), (DWORD)(dwKeptTargetType),     \
		(DWORD)(dwKeptTargetId))

#define UnitCreatePlrInfo(ptUnit) \
	D2CommonOrdinal10415((DWORD)(ptUnit))

#define UnitFreePlrInfo(dwPool, ptUnit) \
	D2CommonOrdinal10416((DWORD)(dwPool), (DWORD)(ptUnit))

#define UnitSetPlayerName(ptUnit, pszName) \
	D2CommonOrdinal10417((DWORD)(ptUnit), (DWORD)(pszName))

#define UnitGetPlayerName(ptUnit) \
	((char *)D2CommonOrdinal10418((DWORD)(ptUnit)))

#define UnitGetPlrInfo(ptUnit) \
	D2CommonOrdinal10419((DWORD)(ptUnit))

#define UnitSetPlayerLevelBits(ptUnit, dwValue) \
	D2CommonOrdinal10420((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitGetPlayerLevelBits(ptUnit) \
	D2CommonOrdinal10421((DWORD)(ptUnit))

#define UnitGetObjectFlags(ptUnit) \
	((BYTE)D2CommonOrdinal10422((DWORD)(ptUnit)))

#define UnitSetObjectFlags(ptUnit, bValue) \
	D2CommonOrdinal10423((DWORD)(ptUnit), (DWORD)(bValue))

#define UnitTestObjectFlags(ptUnit, bMask) \
	((BOOL)D2CommonOrdinal10424((DWORD)(ptUnit), (DWORD)(bMask)))

#define UnitGetOverlayHeightClass(hUnit) \
	D2CommonOrdinal10425((DWORD)(hUnit))

#define UnitCalcArmorClassWithBonus(hUnit) \
	((int)D2CommonOrdinal10426((DWORD)(hUnit)))

#define UnitGetAttackerIndexedValue(hAttacker) \
	D2CommonOrdinal10427((DWORD)(hAttacker))

#define UnitGetActiveWeapon(hUnit) \
	D2CommonOrdinal10428((DWORD)(hUnit))

#define UnitGetWClassModeValue(ptUnit) \
	D2CommonOrdinal10429((DWORD)(ptUnit))

#define UnitAddAnimOverlay(ptUnit, eOverlay, nFrames) \
	D2CommonOrdinal10430((DWORD)(ptUnit), (DWORD)(eOverlay), (DWORD)(nFrames))

#define UnitGetCombinedStatDelta(dwArg) \
	D2CommonOrdinal10431((DWORD)(dwArg))

#define UnitCalcGoldLimit(dwArg) \
	D2CommonOrdinal10432((DWORD)(dwArg))

#define UnitApplyPrimaryWeaponSwap(hUnit) \
	D2CommonOrdinal10433((DWORD)(hUnit))

#define UnitApplyEquipStatSwap(hUnit) \
	D2CommonOrdinal10434((DWORD)(hUnit))

#define UnitTestEquipSlotConflict(hUnit, dwItemArg) \
	((BYTE)D2CommonOrdinal10435((DWORD)(hUnit), (DWORD)(dwItemArg)))

#define UnitSyncPlayerRightSkill(ptUnit) \
	D2CommonOrdinal10436((DWORD)(ptUnit))

#define UnitSyncPlayerLeftSkill(ptUnit) \
	D2CommonOrdinal10437((DWORD)(ptUnit))

#define UnitGetPlayerRightSkill(ptUnit) \
	D2CommonOrdinal10438((DWORD)(ptUnit))

#define UnitGetPlayerLeftSkill(ptUnit) \
	D2CommonOrdinal10439((DWORD)(ptUnit))

#define UnitSetPlayerWeaponId(ptUnit, hWeapon) \
	D2CommonOrdinal10440((DWORD)(ptUnit), (DWORD)(hWeapon))

#define UnitGetPlayerWeaponId(ptUnit) \
	D2CommonOrdinal10441((DWORD)(ptUnit))

#define UnitGetPathFlagByte(ptUnit) \
	D2CommonOrdinal10442((DWORD)(ptUnit))

#define UnitSetObjectLinks(hUnit, dwValue) \
	D2CommonOrdinal10443((DWORD)(hUnit), (DWORD)(dwValue))

#define UnitGetObjectLinks(hUnit) \
	D2CommonOrdinal10444((DWORD)(hUnit))

#define UnitAllocAuxBlock(hUnit) \
	D2CommonOrdinal10445((DWORD)(hUnit))

#define UnitFreeAuxBlock(hUnit) \
	D2CommonOrdinal10446((DWORD)(hUnit))

#define StatsListSetValueA(ptStatsList, eStat, nValue) \
	D2CommonOrdinal10447((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nValue))

#define StatsListAddValue(ptStatsList, eStat, nValue) \
	D2CommonOrdinal10448((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nValue))

#define StatsListSetValueB(ptStatsList, eStat, nValue) \
	D2CommonOrdinal10449((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nValue))

#define StatsListGetValueA(ptStatsList, nStat) \
	D2CommonOrdinal10450((DWORD)(ptStatsList), (DWORD)(nStat))

#define StatsContainerGetEntry(ptContainer, nIndex) \
	D2CommonOrdinal10451((DWORD)(ptContainer), (DWORD)(nIndex))

#define StatsListReset(ptList) \
	D2CommonOrdinal10452((DWORD)(ptList))

#define StatsUnitFreeLists(hUnit) \
	D2CommonOrdinal10453((DWORD)(hUnit))

#define StatsAllocList(dwPool, dwFlags, dwExpiry, dwSourceType, dwSourceId)                   \
	D2CommonOrdinal10454((DWORD)(dwPool), (DWORD)(dwFlags), (DWORD)(dwExpiry), (DWORD)(dwSourceType), \
		(DWORD)(dwSourceId))

#define StatsGetListSourceType(ptList) \
	D2CommonOrdinal10455((DWORD)(ptList))

#define StatsGetListSourceId(ptList) \
	D2CommonOrdinal10456((DWORD)(ptList))

#define StatsGetListEndFrame(ptList) \
	D2CommonOrdinal10457((DWORD)(ptList))

#define StatsUnitUnlinkList(hUnit, ptListVictim) \
	D2CommonOrdinal10458((DWORD)(hUnit), (DWORD)(ptListVictim))

#define StatsUnitLinkList(hUnit, ptList) \
	D2CommonOrdinal10459((DWORD)(hUnit), (DWORD)(ptList))

#define StatsSetListEndFrame(ptStatsList, dwValue) \
	D2CommonOrdinal10460((DWORD)(ptStatsList), (DWORD)(dwValue))

#define StatsSetListRemoveCallback(ptStatsList, dwValue) \
	D2CommonOrdinal10461((DWORD)(ptStatsList), (DWORD)(dwValue))

#define StatsSetListState(ptList, dwValue) \
	D2CommonOrdinal10462((DWORD)(ptList), (DWORD)(dwValue))

#define StatsGetListState(ptList) \
	D2CommonOrdinal10463((DWORD)(ptList))

#define StatsFindListByState(hUnit, dwKey) \
	D2CommonOrdinal10464((DWORD)(hUnit), (DWORD)(dwKey))

#define StatsFindListByMask(hUnit, dwMask) \
	D2CommonOrdinal10465((DWORD)(hUnit), (DWORD)(dwMask))

#define StatsListFree(ptList) \
	D2CommonOrdinal10466((DWORD)(ptList))

#define D2CommonStatsUnitSetActiveStateBit(hUnit, nShift, fSet) \
	D2CommonOrdinal10467((DWORD)(hUnit), (DWORD)(nShift), (DWORD)(fSet))

#define StatsGetState(hUnit, nShift) \
	D2CommonOrdinal10468((DWORD)(hUnit), (DWORD)(nShift))

#define StatsUnitSetActiveStateValue(hUnit, nShift, fSet) \
	D2CommonOrdinal10469((DWORD)(hUnit), (DWORD)(nShift), (DWORD)(fSet))

#define StatsUnitTestActiveStateBit(hUnit, nShift) \
	D2CommonOrdinal10470((DWORD)(hUnit), (DWORD)(nShift))

#define StatsUnitTestAnyActiveState(hUnit) \
	((BOOL)D2CommonOrdinal10471((DWORD)(hUnit)))

#define StatsUnitClearActiveStates(hUnit) \
	D2CommonOrdinal10472((DWORD)(hUnit))

#define StatsUnitCommitPendingFlags(hUnit, dwBoss) \
	D2CommonOrdinal10473((DWORD)(hUnit), (DWORD)(dwBoss))

#define StatsUnitGetPendingFlags(hUnit) \
	((DWORD *)D2CommonOrdinal10474((DWORD)(hUnit)))

#define StatsGetFive() \
	D2CommonOrdinal10475()

#define StatsTestStateInOverlayGroup(nShift) \
	((BOOL)D2CommonOrdinal10476((DWORD)(nShift)))

#define StatsTestStateSharedList(nShift) \
	((BOOL)D2CommonOrdinal10477((DWORD)(nShift)))

#define StatsTestStateSharedListBase(nShift) \
	((BOOL)D2CommonOrdinal10478((DWORD)(nShift)))

#define StatsTestStateStoresStat(nShift) \
	((BOOL)D2CommonOrdinal10479((DWORD)(nShift)))

#define StatsUnitTestHasAction(hUnit) \
	((BOOL)D2CommonOrdinal10480((DWORD)(hUnit)))

#define StatsUnitTestOverlayGroup(hUnit) \
	((BOOL)D2CommonOrdinal10481((DWORD)(hUnit)))

#define StatsTestStatePassesOn(nShift) \
	((BOOL)D2CommonOrdinal10482((DWORD)(nShift)))

#define StatsTestStateSendsValue(nShift) \
	((BOOL)D2CommonOrdinal10483((DWORD)(nShift)))

#define StatsTestStateSendsTwoValues(nShift) \
	((BOOL)D2CommonOrdinal10484((DWORD)(nShift)))

#define StatsTestStateSetAll(nShift) \
	((BOOL)D2CommonOrdinal10485((DWORD)(nShift)))

#define StatsTestStateSetNoneA(nShift) \
	((BOOL)D2CommonOrdinal10486((DWORD)(nShift)))

#define StatsTestStateSetNoneB(nShift) \
	((BOOL)D2CommonOrdinal10487((DWORD)(nShift)))

#define StatsUnitGetZero(hUnit) \
	D2CommonOrdinal10488((DWORD)(hUnit))

#define StatsUnitClearFieldEc(hUnit) \
	D2CommonOrdinal10489((DWORD)(hUnit))

#define StatsUnitCallChanged(hUnit, dwArg, eStat, pfnChangeFunction) \
	D2CommonOrdinal10490((DWORD)(hUnit), (DWORD)(dwArg), (DWORD)(eStat), (DWORD)(pfnChangeFunction))

#define StatsUnitCallChangedAll(hUnit, dwArg, pfnChangeFunction) \
	D2CommonOrdinal10491((DWORD)(hUnit), (DWORD)(dwArg), (DWORD)(pfnChangeFunction))

#define StatsUnitClampToMax(hUnit) \
	D2CommonOrdinal10492((DWORD)(hUnit))

#define StatsUnitFreeStateLists(hUnit) \
	D2CommonOrdinal10493((DWORD)(hUnit))

#define StatsUnitExpireLists(hUnit, nFrame) \
	D2CommonOrdinal10494((DWORD)(hUnit), (DWORD)(nFrame))

#define StatsUnitSetValue(hUnit, eStat, nValue) \
	D2CommonOrdinal10495((DWORD)(hUnit), (DWORD)(eStat), (DWORD)(nValue))

#define StatsUnitAddValue(hUnit, eStat, nValue) \
	D2CommonOrdinal10496((DWORD)(hUnit), (DWORD)(eStat), (DWORD)(nValue))

#define StatsUnitGetValue(hUnit, eStat) \
	((int)D2CommonOrdinal10497((DWORD)(hUnit), (DWORD)(eStat)))

#define StatsGetTotalValue(hUnit, nStat) \
	D2CommonOrdinal10498((DWORD)(hUnit), (DWORD)(nStat))

#define StatsUnitGetBaseValue(hUnit, eStat) \
	((int)D2CommonOrdinal10499((DWORD)(hUnit), (DWORD)(eStat)))

#define StatsUnitGetBonusValue(hUnit, eStat) \
	((int)D2CommonOrdinal10500((DWORD)(hUnit), (DWORD)(eStat)))

#define StatsUnitApplyDye(hCloth, hDye, nMode) \
	D2CommonOrdinal10501((DWORD)(hCloth), (DWORD)(hDye), (DWORD)(nMode))

#define StatsUnitRemoveDye(hCloth, hDye) \
	D2CommonOrdinal10502((DWORD)(hCloth), (DWORD)(hDye))

#define StatsUnitRebuildExport(hUnit) \
	D2CommonOrdinal10503((DWORD)(hUnit))

#define StatsUnitAllocStats(hUnit, dwFlags) \
	D2CommonOrdinal10504((DWORD)(hUnit), (DWORD)(dwFlags))

#define StatsUnitFreeStats(hUnit) \
	D2CommonOrdinal10505((DWORD)(hUnit))

#define StatsSetListEndFrameSecond(ptStatsList, dwValue) \
	D2CommonOrdinal10506((DWORD)(ptStatsList), (DWORD)(dwValue))

#define StatsGetGlobalListEndFrame(ptStatsList) \
	D2CommonOrdinal10507((DWORD)(ptStatsList))

#define StatsTestHasOverlay(hUnit) \
	((BOOL)D2CommonOrdinal10508((DWORD)(hUnit)))

#define StatsListSetValuePacked(ptStatsList, eStat, nLow, nHigh) \
	D2CommonOrdinal10509((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nLow), (DWORD)(nHigh))

#define StatsListGetValueB(ptStatsList, nStat) \
	D2CommonOrdinal10510((DWORD)(ptStatsList), (DWORD)(nStat))

#define StatsUnitClearHasOverlay(hUnit) \
	D2CommonOrdinal10511((DWORD)(hUnit))

#define StatsUnitSetHasOverlay(hUnit) \
	D2CommonOrdinal10512((DWORD)(hUnit))

#define StatsTestModifying(hUnit) \
	((BOOL)D2CommonOrdinal10513((DWORD)(hUnit)))

#define StatsUnitTestLightColor(hUnit) \
	((BOOL)D2CommonOrdinal10514((DWORD)(hUnit)))

#define StatsUnitTestToHitRaised(hUnit) \
	((BOOL)D2CommonOrdinal10515((DWORD)(hUnit)))

#define StatsUnitTestDamageRaised(hUnit) \
	((BOOL)D2CommonOrdinal10516((DWORD)(hUnit)))

#define StatsUnitTestArmorClassRaised(hUnit) \
	((BOOL)D2CommonOrdinal10517((DWORD)(hUnit)))

#define StatsUnitTestFireResistRaised(hUnit) \
	((BOOL)D2CommonOrdinal10518((DWORD)(hUnit)))

#define StatsUnitTestColdResistRaised(hUnit) \
	((BOOL)D2CommonOrdinal10519((DWORD)(hUnit)))

#define StatsUnitTestLightResistRaised(hUnit) \
	((BOOL)D2CommonOrdinal10520((DWORD)(hUnit)))

#define StatsUnitTestPoisonResistRaised(hUnit) \
	((BOOL)D2CommonOrdinal10521((DWORD)(hUnit)))

#define StatsUnitTestToHitLowered(hUnit) \
	((BOOL)D2CommonOrdinal10522((DWORD)(hUnit)))

#define StatsUnitTestDamageLowered(hUnit) \
	((BOOL)D2CommonOrdinal10523((DWORD)(hUnit)))

#define StatsUnitTestArmorClassLowered(hUnit) \
	((BOOL)D2CommonOrdinal10524((DWORD)(hUnit)))

#define StatsUnitTestFireResistLowered(hUnit) \
	((BOOL)D2CommonOrdinal10525((DWORD)(hUnit)))

#define StatsUnitTestColdResistLowered(hUnit) \
	((BOOL)D2CommonOrdinal10526((DWORD)(hUnit)))

#define StatsUnitTestLightResistLowered(hUnit) \
	((BOOL)D2CommonOrdinal10527((DWORD)(hUnit)))

#define StatsUnitTestPoisonResistLowered(hUnit) \
	((BOOL)D2CommonOrdinal10528((DWORD)(hUnit)))

#define StatsUnitTestMatchState(hUnit) \
	((BOOL)D2CommonOrdinal10529((DWORD)(hUnit)))

#define StatsUnitTestOwnedState(hUnit) \
	((BOOL)D2CommonOrdinal10530((DWORD)(hUnit)))

#define StatsTestStateOwned(nShift) \
	((BOOL)D2CommonOrdinal10531((DWORD)(nShift)))

#define StatsUnitTestStateKept(hUnit, nShift) \
	((BOOL)D2CommonOrdinal10532((DWORD)(hUnit), (DWORD)(nShift)))

#define StatsUnitTestStateGroupA(hUnit) \
	((BOOL)D2CommonOrdinal10533((DWORD)(hUnit)))

#define StatsTestStateGroupA(nShift) \
	((BOOL)D2CommonOrdinal10534((DWORD)(nShift)))

#define StatsUnitTestStateGroupB(hUnit) \
	((BOOL)D2CommonOrdinal10535((DWORD)(hUnit)))

#define StatsTestStateGroupB(nShift) \
	((BOOL)D2CommonOrdinal10536((DWORD)(nShift)))

#define StatsUnitTestRegenBaseOnly(hUnit) \
	((BOOL)D2CommonOrdinal10537((DWORD)(hUnit)))

#define StatsUnitTestStateGroupC(hUnit) \
	((BOOL)D2CommonOrdinal10538((DWORD)(hUnit)))

#define StatsUnitTestNoColors(hUnit) \
	((BOOL)D2CommonOrdinal10539((DWORD)(hUnit)))

#define StatsUnitGetAlignment(hUnit) \
	D2CommonOrdinal10540((DWORD)(hUnit))

#define StatsUnitsTestSameAlignment(hUnitA, hUnitB) \
	((BOOL)D2CommonOrdinal10541((DWORD)(hUnitA), (DWORD)(hUnitB)))

#define StatsUnitCalcMaxHp(hUnit) \
	((int)D2CommonOrdinal10542((DWORD)(hUnit)))

#define StatsUnitCalcMaxMana(hUnit) \
	((int)D2CommonOrdinal10543((DWORD)(hUnit)))

#define StatsUnitCalcMaxStamina(hUnit) \
	((int)D2CommonOrdinal10544((DWORD)(hUnit)))

#define StatsUnitCalcMaxDurability(hUnit) \
	((int)D2CommonOrdinal10545((DWORD)(hUnit)))

#define StatsUnitCalcMaxDamage(hUnit) \
	((int)D2CommonOrdinal10546((DWORD)(hUnit)))

#define StatsUnitCalcMinDamage(hUnit) \
	((int)D2CommonOrdinal10547((DWORD)(hUnit)))

#define StatsUnitCalcArmorClass(hUnit) \
	((int)D2CommonOrdinal10548((DWORD)(hUnit)))

#define ExcelReadRecords(file, ptDataTable, pRecords, nMemHgt, nMemSpan)             \
	FogOrdinal10200((DWORD)(file), (DWORD)(ptDataTable), (DWORD)(pRecords), (DWORD)(nMemHgt), \
		(DWORD)(nMemSpan))

#define ExcelOpen(pBuffer, nSize) \
	FogOrdinal10201((DWORD)(pBuffer), (DWORD)(nSize))

#define ExcelClose(ptFile) \
	FogOrdinal10202((DWORD)(ptFile))

#define ExcelGetRowCount(ptFile) \
	FogOrdinal10203((DWORD)(ptFile))

#define DataTblsFreeAll() \
	D2CommonOrdinal10553()

#define DataTblsLoadAll(hArchive, dwLoadFiles, dwLoadSubFiles) \
	D2CommonOrdinal10554((DWORD)(hArchive), (DWORD)(dwLoadFiles), (DWORD)(dwLoadSubFiles))

#define DataTblsLoadExcelFile(hArchive, pszName, pnSize) \
	((void *)D2CommonOrdinal10555((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(pnSize)))

#define D2CommonDataTblsAllocAndTokenize(pDescriptors, pBuffer, nSize, pnRows, nStride)                     \
	((void *)D2CommonOrdinal10556((DWORD)(pDescriptors), (DWORD)(pBuffer), (DWORD)(nSize), (DWORD)(pnRows), \
		(DWORD)(nStride)))

#define D2CommonDataTblsFreeBlock(p) \
	D2CommonOrdinal10557((DWORD)(p))

#define DataTblsNothing(dwUnused1, dwUnused2, dwUnused3, dwUnused4) \
	D2CommonOrdinal10558((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3), (DWORD)(dwUnused4))

#define DataTblsGetCharStats(nClass) \
	D2CommonOrdinal10559((DWORD)(nClass))

#define MonsterTblsGetStats(nClass) \
	D2CommonOrdinal10560((DWORD)(nClass))

#define MissileTblsGetMissile(eMissile) \
	D2CommonOrdinal10561((DWORD)(eMissile))

#define MissileTblsGetVel(eMissile) \
	((int)D2CommonOrdinal10562((DWORD)(eMissile)))

#define OverlayTblsGetOverlay(eOverlay) \
	D2CommonOrdinal10563((DWORD)(eOverlay))

#define MonsterTblsGetRun(nClass, pnRunCount, pnRunIndex) \
	((BOOL)D2CommonOrdinal10564((DWORD)(nClass), (DWORD)(pnRunCount), (DWORD)(pnRunIndex)))

#define DataTblsGetCharStatsTxt() \
	D2CommonOrdinal10565()

#define DataTblsGetSkill(nSkill) \
	D2CommonOrdinal10566((DWORD)(nSkill))

#define DataTblsGetSkillCount() \
	((int)D2CommonOrdinal10567())

#define ArenaGetZero() \
	D2CommonOrdinal10568()

#define ItemTblsGetItemStatsDesc() \
	((void *)D2CommonOrdinal10569())

#define ItemTblsGetItemStats(nIndex) \
	D2CommonOrdinal10570((DWORD)(nIndex))

#define ItemTblsFindItemByCode(dwCode, pnIndex) \
	D2CommonOrdinal10571((DWORD)(dwCode), (DWORD)(pnIndex))

#define ItemTblsFindItemIndexByCode(dwCode) \
	((int)D2CommonOrdinal10572((DWORD)(dwCode)))

#define ItemTblsGetMagicAffixDesc() \
	((void *)D2CommonOrdinal10573())

#define ItemTblsGetMagicAffix(nIndex) \
	D2CommonOrdinal10574((DWORD)(nIndex))

#define ItemTblsGetRareAffixDesc() \
	((void *)D2CommonOrdinal10575())

#define ItemTblsGetRareAffix(nIndex) \
	D2CommonOrdinal10576((DWORD)(nIndex))

#define ItemTblsGetUniqueItemDesc() \
	((void *)D2CommonOrdinal10577())

#define ItemTblsGetUniqueItem(nIndex) \
	D2CommonOrdinal10578((DWORD)(nIndex))

#define ItemTblsGetSetItemDesc() \
	((void *)D2CommonOrdinal10579())

#define ItemTblsGetSetItem(nIndex) \
	D2CommonOrdinal10580((DWORD)(nIndex))

#define ItemTblsGetQualityItemDesc() \
	((void *)D2CommonOrdinal10581())

#define ItemTblsGetQualityItem(nIndex) \
	D2CommonOrdinal10582((DWORD)(nIndex))

#define ItemTblsGetLowQualityItemDesc() \
	((void *)D2CommonOrdinal10583())

#define ItemTblsGetLowQualityItem(nIndex) \
	D2CommonOrdinal10584((DWORD)(nIndex))

#define ItemTblsGetGemDesc() \
	((void *)D2CommonOrdinal10585())

#define ItemTblsGetGem(nIndex) \
	D2CommonOrdinal10586((DWORD)(nIndex))

#define ItemTblsGetBookDesc() \
	((void *)D2CommonOrdinal10587())

#define ItemTblsGetBook(nIndex) \
	D2CommonOrdinal10588((DWORD)(nIndex))

#define ItemTblsGetItemRatioDesc() \
	((void *)D2CommonOrdinal10589())

#define ItemTblsGetItemRatio(dwItemClassIndex, bUnused) \
	D2CommonOrdinal10590((DWORD)(dwItemClassIndex), (BYTE)(bUnused))

#define ObjTblsGetShrine(nIndex) \
	D2CommonOrdinal10591((DWORD)(nIndex))

#define ObjTblsGetShrineCount() \
	((int)D2CommonOrdinal10592())

#define ObjTblsGetObject(nIndex) \
	D2CommonOrdinal10593((DWORD)(nIndex))

#define ObjTblsGetObjGroup(nIndex) \
	D2CommonOrdinal10594((DWORD)(nIndex))

#define DataTblsGetExperience(nClass, nLevel) \
	D2CommonOrdinal10595((DWORD)(nClass), (DWORD)(nLevel))

#define DataTblsGetMaxLevel(nClass) \
	((int)D2CommonOrdinal10596((DWORD)(nClass)))

#define DataTblsGetLevelFromExperience(nClass, dwExperience) \
	((int)D2CommonOrdinal10597((DWORD)(nClass), (DWORD)(dwExperience)))

#define LvlTblsGetLevelData(eLevelID) \
	D2CommonOrdinal10598((DWORD)(eLevelID))

#define LvlTblsGetRain(eLevelID) \
	((BYTE)D2CommonOrdinal10599((DWORD)(eLevelID)))

#define LvlTblsGetMud(eLevelID) \
	((BYTE)D2CommonOrdinal10600((DWORD)(eLevelID)))

#define LvlTblsGetNoPer(eLevelID) \
	((BYTE)D2CommonOrdinal10601((DWORD)(eLevelID)))

#define InvTblsGetInvRect(nIndex, ptRect) \
	D2CommonOrdinal10602((DWORD)(nIndex), (DWORD)(ptRect))

#define InvTblsGetGrid(nIndex, ptGrid) \
	D2CommonOrdinal10603((DWORD)(nIndex), (DWORD)(ptGrid))

#define InvTblsGetBodyLoc(nIndex, ptBodyLoc, nLoc) \
	D2CommonOrdinal10604((DWORD)(nIndex), (DWORD)(ptBodyLoc), (DWORD)(nLoc))

#define BeltTblsGetBelt(nIndex, ptBelt) \
	D2CommonOrdinal10605((DWORD)(nIndex), (DWORD)(ptBelt))

#define BeltTblsGetBox(nIndex, ptBox, nBox) \
	D2CommonOrdinal10606((DWORD)(nIndex), (DWORD)(ptBox), (DWORD)(nBox))

#define AnimTblsSetUnitAnimSpeed(hUnit, dwSpeed) \
	D2CommonOrdinal10607((DWORD)(hUnit), (DWORD)(dwSpeed))

#define AnimTblsGetAnimInfo(pszName, pdwFrames, pdwSpeed, pdwFirstFrame) \
	D2CommonOrdinal10608((DWORD)(pszName), (DWORD)(pdwFrames), (DWORD)(pdwSpeed), (DWORD)(pdwFirstFrame))

#define MonsterTblsSetVelocity(nClass, nVelocity) \
	D2CommonOrdinal10609((DWORD)(nClass), (DWORD)(nVelocity))

#define TokTblsGetPlayerDesc() \
	((void *)D2CommonOrdinal10610())

#define TokTblsGetMonsterDesc() \
	((void *)D2CommonOrdinal10611())

#define TokTblsGetObjectDesc() \
	((void *)D2CommonOrdinal10612())

#define TokTblsGetPlayerToken(nIndex, nType) \
	D2CommonOrdinal10613((DWORD)(nIndex), (DWORD)(nType))

#define TokTblsGetMonsterToken(nIndex, nType) \
	D2CommonOrdinal10614((DWORD)(nIndex), (DWORD)(nType))

#define TokTblsGetObjectToken(nIndex, nType) \
	D2CommonOrdinal10615((DWORD)(nIndex), (DWORD)(nType))

#define TokTblsGetComponent(eComponent) \
	D2CommonOrdinal10616((DWORD)(eComponent))

#define TokTblsGetArmor(nIndex) \
	D2CommonOrdinal10617((DWORD)(nIndex))

#define MonsterTblsGetRandomUniqueTitle(hUnit) \
	((WORD *)D2CommonOrdinal10618((DWORD)(hUnit)))

#define MonsterTblsGetRandomUniquePrefix(hUnit) \
	((WORD *)D2CommonOrdinal10619((DWORD)(hUnit)))

#define MonsterTblsRollUniqueSuffix(hUnit) \
	((WORD *)D2CommonOrdinal10620((DWORD)(hUnit)))

#define MonsterTblsRollUniqueAppellation(hUnit) \
	((WORD *)D2CommonOrdinal10621((DWORD)(hUnit)))

#define MonsterTblsGetTreasureClassDesc() \
	((void *)D2CommonOrdinal10622())

#define MonsterTblsGetTreasureClass(nIndex) \
	D2CommonOrdinal10623((DWORD)(nIndex))

#define MonsterTblsGetMonItemPercentDesc() \
	((void *)D2CommonOrdinal10624())

#define MonsterTblsGetMonItemPercent(nIndex) \
	D2CommonOrdinal10625((DWORD)(nIndex))

#define ArenaGetCharTemplateCount() \
	((int)D2CommonOrdinal10626())

#define ArenaGetCharTemplate(nTemplate, nLevel) \
	D2CommonOrdinal10627((DWORD)(nTemplate), (DWORD)(nLevel))

#define ArenaGetCharTemplateClass(nTemplate, nLevel) \
	((int)D2CommonOrdinal10628((DWORD)(nTemplate), (DWORD)(nLevel)))

#define TransformTblsWarnStub(dwUnused1, dwUnused2) \
	D2CommonOrdinal10629((DWORD)(dwUnused1), (DWORD)(dwUnused2))

#define MonsterTblsGetSuperUnique(nIndex) \
	D2CommonOrdinal10630((DWORD)(nIndex))

#define MonsterTblsTestSecondIsSel(hMonster) \
	((BOOL)D2CommonOrdinal10631((DWORD)(hMonster)))

#define MonsterTblsTestNeverSel(hMonster) \
	((BOOL)D2CommonOrdinal10632((DWORD)(hMonster)))

#define ItemTblsGetGambleItems() \
	((int *)D2CommonOrdinal10633())

#define OverlayTblsGetFrames(eOverlay) \
	((int)D2CommonOrdinal10634((DWORD)(eOverlay)))

#define OverlayTblsGetPreDraw(eOverlay) \
	((int)D2CommonOrdinal10635((DWORD)(eOverlay)))

#define OverlayTblsGetXoffset(eOverlay) \
	((int)D2CommonOrdinal10636((DWORD)(eOverlay)))

#define OverlayTblsGetYoffset(eOverlay) \
	((int)D2CommonOrdinal10637((DWORD)(eOverlay)))

#define OverlayTblsGetTrans(eOverlay) \
	((int)D2CommonOrdinal10638((DWORD)(eOverlay)))

#define OverlayTblsGetLight(eOverlay, pnInitRadius, pnRadius, pbRed, pbGreen, pbBlue)                \
	((BOOL)D2CommonOrdinal10639((DWORD)(eOverlay), (DWORD)(pnInitRadius), (DWORD)(pnRadius), (DWORD)(pbRed), \
		(DWORD)(pbGreen), (DWORD)(pbBlue)))

#define OverlayTblsGet1ofN(eOverlay) \
	((int)D2CommonOrdinal10640((DWORD)(eOverlay)))

#define OverlayTblsGetDir(eOverlay) \
	((int)D2CommonOrdinal10641((DWORD)(eOverlay)))

#define OverlayTblsGetAnimSequence(hUnit) \
	D2CommonOrdinal10642((DWORD)(hUnit))

#define SequenceGetLengthFixed(hUnit) \
	D2CommonOrdinal10643((DWORD)(hUnit))

#define SequenceGetFrameCount(hUnit) \
	D2CommonOrdinal10644((DWORD)(hUnit))

#define TokTblsGetFrameData(pBase, nFrame, ppDataPtr, pdwRate, pdwField08, pdwClass)    \
	D2CommonOrdinal10645((DWORD)(pBase), (DWORD)(nFrame), (DWORD)(ppDataPtr), (DWORD)(pdwRate), \
		(DWORD)(pdwField08), (DWORD)(pdwClass))

#define TokTblsGetFrameClass(pBase, nFrame, pdwClass) \
	D2CommonOrdinal10646((DWORD)(pBase), (DWORD)(nFrame), (DWORD)(pdwClass))

#define ITEMSCreateItemData(dwPool, hItem) \
	D2CommonOrdinal10647((DWORD)(dwPool), (DWORD)(hItem))

#define ITEMSFreeItemData(dwPool, hItem) \
	D2CommonOrdinal10648((DWORD)(dwPool), (DWORD)(hItem))

#define D2CommonITEMSGetCategory(hItem) \
	((BYTE)D2CommonOrdinal10649((DWORD)(hItem)))

#define ITEMSSetCategory(hItem, bCategory) \
	D2CommonOrdinal10650((DWORD)(hItem), (BYTE)(bCategory))

#define ITEMSGetItemSeed(hItem) \
	((void *)D2CommonOrdinal10651((DWORD)(hItem)))

#define ITEMSAdvanceItemSeed(hItem) \
	D2CommonOrdinal10652((DWORD)(hItem))

#define ITEMSGetItemSeedValue(hItem) \
	D2CommonOrdinal10653((DWORD)(hItem))

#define ITEMSSetItemSeedValue(hItem, dwSeedValue) \
	D2CommonOrdinal10654((DWORD)(hItem), (DWORD)(dwSeedValue))

#define D2CommonITEMSDataGetModType(hItem) \
	D2CommonOrdinal10655((DWORD)(hItem))

#define ITEMSDataSetModType(hItem, dwValue) \
	D2CommonOrdinal10656((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetMagicPrefixAt(hItem, nIndex) \
	D2CommonOrdinal10657((DWORD)(hItem), (DWORD)(nIndex))

#define ITEMSDataSetMagicPrefixAt(hItem, dwValue, nIndex) \
	D2CommonOrdinal10658((DWORD)(hItem), (DWORD)(dwValue), (DWORD)(nIndex))

#define ITEMSDataGetMagicSuffixAt(hItem, nIndex) \
	D2CommonOrdinal10659((DWORD)(hItem), (DWORD)(nIndex))

#define ITEMSDataSetMagicSuffixAt(hItem, dwValue, nIndex) \
	D2CommonOrdinal10660((DWORD)(hItem), (DWORD)(dwValue), (DWORD)(nIndex))

#define ITEMSDataGetRarePrefix(hItem) \
	D2CommonOrdinal10661((DWORD)(hItem))

#define ITEMSDataSetRarePrefix(hItem, dwValue) \
	D2CommonOrdinal10662((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetRareSuffix(hItem) \
	D2CommonOrdinal10663((DWORD)(hItem))

#define ITEMSDataSetRareSuffix(hItem, dwValue) \
	D2CommonOrdinal10664((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataTestFlagsDebug(hItem, dwMask) \
	D2CommonOrdinal10665((DWORD)(hItem), (DWORD)(dwMask), (DWORD)__LINE__, (DWORD)D2_THIS_FILE)

#define ITEMSDataSetFlags(hItem, dwMask, fSet) \
	D2CommonOrdinal10666((DWORD)(hItem), (DWORD)(dwMask), (DWORD)(fSet))

#define ITEMSDataGetFlags(hItem) \
	D2CommonOrdinal10667((DWORD)(hItem))

#define ITEMSDataTestCmdFlags(hItem, dwMask) \
	D2CommonOrdinal10668((DWORD)(hItem), (DWORD)(dwMask))

#define ITEMSDataSetCmdFlags(hItem, dwMask, fSet) \
	D2CommonOrdinal10669((DWORD)(hItem), (DWORD)(dwMask), (DWORD)(fSet))

#define ITEMSDataGetCmdFlags(hItem) \
	D2CommonOrdinal10670((DWORD)(hItem))

#define ITEMSDataSetMagicPrefix(hItem, dwValue) \
	D2CommonOrdinal10671((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetMagicPrefix(hItem) \
	D2CommonOrdinal10672((DWORD)(hItem))

#define ITEMSDataSetMagicSuffix(hItem, dwValue) \
	D2CommonOrdinal10673((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetMagicSuffix(hItem) \
	D2CommonOrdinal10674((DWORD)(hItem))

#define ITEMSGetLevelId(hItem) \
	D2CommonOrdinal10675((DWORD)(hItem))

#define ITEMSSetLevelId(hItem, nLevelId) \
	D2CommonOrdinal10676((DWORD)(hItem), (DWORD)(nLevelId))

#define D2CommonITEMSDataGetPage(hItem) \
	((BYTE)D2CommonOrdinal10677((DWORD)(hItem)))

#define ITEMSDataSetPage(hItem, bValue) \
	D2CommonOrdinal10678((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSDataGetSwapPage(hItem) \
	((BYTE)D2CommonOrdinal10679((DWORD)(hItem)))

#define ITEMSDataSetSwapPage(hItem, bValue) \
	D2CommonOrdinal10680((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSGetNameBuffer(hItem) \
	((char *)D2CommonOrdinal10681((DWORD)(hItem)))

#define ITEMSSetNameBuffer(hItem, pszSrc) \
	D2CommonOrdinal10682((DWORD)(hItem), (DWORD)(pszSrc))

#define ITEMSDataGetEarLevel(hItem) \
	((BYTE)D2CommonOrdinal10683((DWORD)(hItem)))

#define ITEMSDataSetEarLevel(hItem, bValue) \
	D2CommonOrdinal10684((DWORD)(hItem), (BYTE)(bValue))

#define ITEMSDataGetGfxIndex(hItem) \
	((BYTE)D2CommonOrdinal10685((DWORD)(hItem)))

#define ITEMSDataSetGfxIndex(hItem, bValue) \
	D2CommonOrdinal10686((DWORD)(hItem), (DWORD)(bValue))

#define D2CommonITEMSIsWeapon(hItem) \
	D2CommonITEMSIsA((hItem), 45)

#define ITEMMODSCalcEtherealMods(dwItemClassIndex) \
	D2CommonOrdinal10688((DWORD)(dwItemClassIndex))

#define D2CommonITEMSDataGetUniqueOrSetRow(hItem) \
	D2CommonOrdinal10689((DWORD)(hItem))

#define ITEMSDataSetUniqueOrSetRow(hItem, dwValue) \
	D2CommonOrdinal10690((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataSetOwnerId(hItem, dwValue) \
	D2CommonOrdinal10691((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetOwnerId(hItem) \
	D2CommonOrdinal10692((DWORD)(hItem))

#define D2CommonITEMSIsArmor(hItem) \
	D2CommonITEMSIsA((hItem), 50)

#define ITEMSAutoStacksByIndex(dwItemClassIndex) \
	D2CommonOrdinal10694((DWORD)(dwItemClassIndex))

#define ITEMSTestHasBodyLoc(hItem) \
	D2CommonOrdinal10695((DWORD)(hItem))

#define ITEMSCalculateRuneItemMods(dwItemClassIndex) \
	D2CommonOrdinal10696((DWORD)(dwItemClassIndex))

#define D2CommonITEMSIsMiscellaneous(hItem) \
	D2CommonOrdinal10697((DWORD)(hItem))

#define D2CommonITEMSGetZeroA(dwUnused1) \
	D2CommonOrdinal10698((DWORD)(dwUnused1))

#define ITEMSGetZeroB(dwUnused1) \
	D2CommonOrdinal10699((DWORD)(dwUnused1))

#define ITEMSGetConstantFive(dwUnused1) \
	D2CommonOrdinal10700((DWORD)(dwUnused1))

#define ITEMSTestSellable(hItem) \
	((BOOL)D2CommonOrdinal10701((DWORD)(hItem)))

#define ITEMSGetTypeWClass(hItem) \
	D2CommonOrdinal10702((DWORD)(hItem))

#define ITEMSGetTypeTwoHandedWClass(hItem) \
	D2CommonOrdinal10703((DWORD)(hItem))

#define ITEMSGetTypeCode(hItem) \
	D2CommonOrdinal10704((DWORD)(hItem))

#define ITEMSGetTypeAlternateGfxOrCode(hItem) \
	D2CommonOrdinal10705((DWORD)(hItem))

#define D2CommonITEMSGetTypeComponent(hItem) \
	((BYTE)D2CommonOrdinal10706((DWORD)(hItem)))

#define D2CommonITEMSGetTypeInvWidthHeight(hItem, pbInvWidth, pbInvHeight, pszFile, nLine) \
	D2CommonOrdinal10707((DWORD)(hItem), (DWORD)(pbInvWidth), (DWORD)(pbInvHeight), (DWORD)(pszFile), (DWORD)(nLine))

#define ITEMSGetTypeBodyLocs(hItem, pbBodyLoc1, pbBodyLoc2) \
	D2CommonOrdinal10708((DWORD)(hItem), (DWORD)(pbBodyLoc1), (DWORD)(pbBodyLoc2))

#define ITEMSGetTypeDebug(hItem) \
	D2CommonOrdinal10709((DWORD)(hItem), (DWORD)D2_THIS_FILE, (DWORD)__LINE__)

#define ITEMSGetTypeNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10710((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeLevel(hItem) \
	((BYTE)D2CommonOrdinal10711((DWORD)(hItem)))

#define ITEMSMaskFlags(dwFlagsA, dwFlagsB) \
	D2CommonOrdinal10712((DWORD)(dwFlagsA), (DWORD)(dwFlagsB))

#define ITEMSSetOrClearFlags(pdwFlags, dwMask, fSet) \
	D2CommonOrdinal10713((DWORD)(pdwFlags), (DWORD)(dwMask), (DWORD)(fSet))

#define D2CommonITEMSTestFitsInventorySpace(hItem, hOwner, pnFitsWidth, pnFitsHeight, pnFitsCount)        \
	D2CommonOrdinal10714((DWORD)(hItem), (DWORD)(hOwner), 0, (DWORD)(pnFitsWidth), (DWORD)(pnFitsHeight), \
		(DWORD)(pnFitsCount))
#define D2CommonITEMSTestFitsInventorySpace2(hItem, hOwner, dwArg, pnFitsWidth, pnFitsHeight, pnFitsCount) \
	D2CommonOrdinal10714((DWORD)(hItem), (DWORD)(hOwner), (DWORD)(dwArg), (DWORD)(pnFitsWidth),            \
		(DWORD)(pnFitsHeight), (DWORD)(pnFitsCount))

#define ITEMSGetRequiredLevel(hItem) \
	((int)D2CommonOrdinal10715((DWORD)(hItem)))

#define D2CommonITEMSTestTypeBodyLocEqual(hItem, dwValue) \
	D2CommonOrdinal10716((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSGetTypeThrowable(hItem) \
	D2CommonOrdinal10717((DWORD)(hItem))

#define ITEMSGetTypeMissileType(hUnit) \
	D2CommonOrdinal10718((DWORD)(hUnit))

#define ITEMSGetTypeRangeAdder(hUnit) \
	((BYTE)D2CommonOrdinal10719((DWORD)(hUnit)))

#define ITEMSGetTypeThrowableNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10720((DWORD)(dwItemClassIndex))

#define ITEMSTestTypeWClassEqualNoCheck(dwItemClassIndex, dwValue) \
	D2CommonOrdinal10721((DWORD)(dwItemClassIndex), (DWORD)(dwValue))

#define ITEMSTestTypeWClassEqual(hItem, dwValue) \
	D2CommonOrdinal10722((DWORD)(hItem), (DWORD)(dwValue))

#define D2CommonITEMSGetTypeQuivered(hItem) \
	D2CommonITEMSGetQuiver(hItem)

#define ITEMSGetIndexInSet(dwItemClassIndex) \
	D2CommonOrdinal10724((DWORD)(dwItemClassIndex))

#define D2CommonITEMSGetTypeTwoHanded(hItem) \
	D2CommonOrdinal10725((DWORD)(hItem))

#define ITEMSGetTypeTwoHandedNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10726((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeStackable(hItem) \
	D2CommonOrdinal10727((DWORD)(hItem))

#define D2CommonITEMSGetTypeBelt(hItem) \
	D2CommonOrdinal10728((DWORD)(hItem))

#define D2CommonITEMSTestTypeGroupMatch(hItem1, hItem2) \
	D2CommonOrdinal10729((DWORD)(hItem1), (DWORD)(hItem2))

#define ITEMSTestAutobeltOrFits(ptInventory, hItem) \
	D2CommonOrdinal10730((DWORD)(ptInventory), (DWORD)(hItem))

#define ITEMSGetTypeUseable(hItem) \
	D2CommonOrdinal10731((DWORD)(hItem))

#define ITEMSGetTypeUnique(hItem) \
	D2CommonOrdinal10732((DWORD)(hItem))

#define ITEMSGetTypeQuest(hItem) \
	D2CommonOrdinal10733((DWORD)(hItem))

#define ITEMSTestTypeSellableNoCheck(dwItemClassIndex) \
	((BOOL)D2CommonOrdinal10734((DWORD)(dwItemClassIndex)))

#define ITEMSGetPrice(hItem, dwCapFlag, dwQuestArg, nVendor, nMode)                         \
	D2CommonOrdinal10735((DWORD)(hItem), (DWORD)(dwCapFlag), (DWORD)(dwQuestArg), (DWORD)(nVendor), \
		(DWORD)(nMode))

#define ITEMSCountUnidentified(hUnit) \
	D2CommonOrdinal10736((DWORD)(hUnit))

#define ITEMSTestRepairable(hItem) \
	D2CommonOrdinal10737((DWORD)(hItem))

#define ITEMSTestTypeIdentifiable(eType) \
	D2CommonOrdinal10738((DWORD)(eType))

#define ITEMSGetTranslateTblFirst(eType) \
	D2CommonOrdinal10739((DWORD)(eType))

#define ITEMSGetTypeMaxStackNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10740((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeMaxStack(hItem) \
	D2CommonOrdinal10741((DWORD)(hItem))

#define ITEMSGetTypeMinStackNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10742((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeMinStack(hItem) \
	D2CommonOrdinal10743((DWORD)(hItem))

#define ITEMSTestTypeBitfieldFourthBit(hItem) \
	D2CommonOrdinal10744((DWORD)(hItem))

#define ITEMSTestTypeBitfieldThirdBit(dwItemClassIndex) \
	D2CommonOrdinal10745((DWORD)(dwItemClassIndex))

#define ITEMSTestTypeBitfieldSecondBit(dwItemClassIndex) \
	D2CommonOrdinal10746((DWORD)(dwItemClassIndex))

#define ITEMSTestTypeBitfieldFirstBit(dwItemClassIndex) \
	D2CommonOrdinal10747((DWORD)(dwItemClassIndex))

#define ITEMSGetSpellIcon(hItem) \
	((BYTE)D2CommonOrdinal10748((DWORD)(hItem)))

#define ITEMSGetTypeDurWarning(hItem) \
	((BYTE)D2CommonOrdinal10749((DWORD)(hItem)))

#define ITEMSGetTypeQntWarning(hItem) \
	((BYTE)D2CommonOrdinal10750((DWORD)(hItem)))

#define ITEMSGetTypeStrBonus(hItem) \
	D2CommonOrdinal10751((DWORD)(hItem))

#define ITEMSGetTypeDexBonus(hItem) \
	D2CommonOrdinal10752((DWORD)(hItem))

#define ITEMSGetTypeHasInvNoCheck(dwItemClassIndex) \
	D2CommonOrdinal10753((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeHasInv(hItem) \
	D2CommonOrdinal10754((DWORD)(hItem))

#define ITEMSTestTypeHasDurability(hItem) \
	((BOOL)D2CommonOrdinal10755((DWORD)(hItem)))

#define ITEMSTestKeepsRolledQuality(hItem) \
	D2CommonOrdinal10756((DWORD)(hItem))

#define ITEMSGetTypeGemSocketsNoCheck(dwItemClassIndex) \
	((BYTE)D2CommonOrdinal10757((DWORD)(dwItemClassIndex)))

#define ITEMSGetTypeGemSockets(hItem) \
	((BYTE)D2CommonOrdinal10758((DWORD)(hItem)))

#define ITEMSGetWClassIndex(hItem) \
	((WORD)D2CommonOrdinal10759((DWORD)(hItem)))

#define ITEMSTestTypeTransmogrifyNoCheck(dwItemClassIndex) \
	((BOOL)D2CommonOrdinal10760((DWORD)(dwItemClassIndex)))

#define ITEMSTestTypeTransmogrify(hItem) \
	((BOOL)D2CommonOrdinal10761((DWORD)(hItem)))

#define ITEMSTestModTypeMagicOrAbove(hItem) \
	((BOOL)D2CommonOrdinal10762((DWORD)(hItem)))

#define ITEMSGetTypeHitClass(hItem) \
	((BYTE)D2CommonOrdinal10763((DWORD)(hItem)))

#define D2CommonITEMSTestOneOrTwoHanded(hPlayer, hItem) \
	((BOOL)D2CommonOrdinal10764((DWORD)(hPlayer), (DWORD)(hItem)))

#define ITEMSGetColorTransform(hUnit, hItem, pbTransform, fInventory)           \
	((BYTE *)D2CommonOrdinal10765((DWORD)(hUnit), (DWORD)(hItem), (DWORD)(pbTransform), \
		(DWORD)(fInventory)))

#define ITEMSTestModifiable(hItem) \
	((BOOL)D2CommonOrdinal10766((DWORD)(hItem)))

#define ITEMSGetItemSkillAndLevelAndChance(hItem) \
	((BYTE)D2CommonOrdinal10767((DWORD)(hItem)))

#define ITEMSTestCanStack(hItem1, hItem2) \
	((BOOL)D2CommonOrdinal10768((DWORD)(hItem1), (DWORD)(hItem2)))

#define ITEMSValidateQuantity(hUnit) \
	((BOOL)D2CommonOrdinal10769((DWORD)(hUnit)))

#define ITEMSTestSetComplete(hUnit, hItem) \
	((BOOL)D2CommonOrdinal10770((DWORD)(hUnit), (DWORD)(hItem)))

#define D2CommonITEMSTestEffectsActive(hItem) \
	((BOOL)D2CommonOrdinal10771((DWORD)(hItem)))

#define ITEMSScaleValueByPlayerClass(hUnit, dwValue) \
	D2CommonOrdinal10772((DWORD)(hUnit), (DWORD)(dwValue))

#define ITEMSScaleValueByPlayerClassAlt(hUnit, dwValue) \
	D2CommonOrdinal10773((DWORD)(hUnit), (DWORD)(dwValue))

#define LoggingUnpackDword(nPacked, pdwLow, pnHigh) \
	D2CommonOrdinal10774((DWORD)(nPacked), (DWORD)(pdwLow), (DWORD)(pnHigh))

#define ITEMSDataGetPreviousPage(hItem) \
	((BYTE)D2CommonOrdinal10775((DWORD)(hItem)))

#define ITEMSDataSetPreviousPage(hItem, bValue) \
	D2CommonOrdinal10776((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSModsApply(eMods, hItem, pMods, nType, fRemove) \
	D2CommonOrdinal10777((DWORD)(eMods), (DWORD)(hItem), (DWORD)(pMods), (DWORD)(nType), (DWORD)(fRemove))

#define ITEMSModsApplySetProperties(hOwner, hItem, ptSetMods)                               \
	((void(__stdcall *)(DWORD, DWORD, DWORD))D2CommonOrdinal10778)((DWORD)(hOwner), (DWORD)(hItem), \
		(DWORD)(ptSetMods))

#define ITEMSModsGetStatId(nOffset) \
	((int)D2CommonOrdinal10779((DWORD)(nOffset)))

#define ITEMSModsTestMagicFits(dwItem, ptRec) \
	((BOOL)D2CommonOrdinal10780((DWORD)(dwItem), (DWORD)(ptRec)))

#define ITEMSModsTestRareFits(dwItem, ptRec) \
	((BOOL)D2CommonOrdinal10781((DWORD)(dwItem), (DWORD)(ptRec)))

#define ITEMSModsTestQualityFits(dwItem, ptRec) \
	((BOOL)D2CommonOrdinal10782((DWORD)(dwItem), (DWORD)(ptRec)))

#define ITEMSRollElixirKind(hItem) \
	D2CommonOrdinal10783((DWORD)(hItem))

#define ITEMSAddRandomSkillStatsByType(hItem, nLevel) \
	D2CommonOrdinal10784((DWORD)(hItem), (DWORD)(nLevel))

#define COMPOSITGetCofName(hUnit, nClass, nMode, eTOU, dwInventory, pszOut, pdwWeaponClass, fPath, \
	fResolve)                                                                                              \
	D2CommonOrdinal10785((DWORD)(hUnit), (DWORD)(nClass), (DWORD)(nMode), (DWORD)(eTOU),                   \
		(DWORD)(dwInventory), (DWORD)(pszOut), (DWORD)(pdwWeaponClass), (DWORD)(fPath), (DWORD)(fResolve))

#define COMPOSITGetCofNameForUnit(hUnit, dwCofNameOut, dwWeaponClassOut, dwFullPath, dwResolve, \
	dwInventory, dwMode)                                                                                \
	D2CommonOrdinal10786((DWORD)(hUnit), (DWORD)(dwCofNameOut), (DWORD)(dwWeaponClassOut),              \
		(DWORD)(dwFullPath), (DWORD)(dwResolve), (DWORD)(dwInventory), (DWORD)(dwMode))

#define COMPOSITGetWeaponClassIndex(dwCode) \
	D2CommonOrdinal10787((DWORD)(dwCode))

#define COMPOSITGetWeaponClass(hUnit, eTOU, nClass, nMode, dwInventory, pdwIndex) \
	D2CommonOrdinal10788((DWORD)(hUnit), (DWORD)(eTOU), (DWORD)(nClass), (DWORD)(nMode),  \
		(DWORD)(dwInventory), (DWORD)(pdwIndex))

#define D2CommonCOMPOSITGetUnitWeaponClass(hUnit, dwInventory, dwIndexOut, dwMode, dwTranslateMode) \
	((DWORD(__stdcall *)(void *, DWORD, DWORD, DWORD, DWORD))D2CommonOrdinal10789)((void *)(hUnit), \
		(DWORD)(dwInventory), (DWORD)(dwIndexOut), (DWORD)(dwMode), (DWORD)(dwTranslateMode))

#define D2CommonCOMPOSITTestSlotMember(nSlot) \
	((BOOL)D2CommonOrdinal10790((DWORD)(nSlot)))

#define COMPOSITIsRangedAttack(hUnit) \
	((BOOL)D2CommonOrdinal10791((DWORD)(hUnit)))

#define COMPOSITGetComponentByte(eComponent, pbRecord) \
	D2CommonOrdinal10792((DWORD)(eComponent), (DWORD)(pbRecord))

#define ChatNodeNew(pPool, pszInput, dwFrame) \
	D2CommonOrdinal10793((DWORD)(pPool), (DWORD)(pszInput), (DWORD)(dwFrame))

#define ChatNodeFree(pPool, hNode) \
	D2CommonOrdinal10794((DWORD)(pPool), (DWORD)(hNode))

#define ChatNodeGetDuration(hNode) \
	D2CommonOrdinal10795((DWORD)(hNode))

#define ChatNodeGetEndFrame(hNode) \
	D2CommonOrdinal10796((DWORD)(hNode))

#define ChatNodeCopyString(hNode, pszDst) \
	D2CommonOrdinal10797((DWORD)(hNode), (DWORD)(pszDst))

#define ChatNodeGetTextBox(hNode) \
	D2CommonOrdinal10798((DWORD)(hNode))

#define ChatNodeSetTextBox(hNode, dwValue) \
	D2CommonOrdinal10799((DWORD)(hNode), (DWORD)(dwValue))

#define ChatNodeGetMessageByte(hNode) \
	((BYTE)D2CommonOrdinal10800((DWORD)(hNode)))

#define WaypointSetChatNodeMessageByte(pRecord, bVal) \
	D2CommonOrdinal10801((DWORD)(pRecord), (DWORD)(bVal))

#define TextListNew(pPool) \
	D2CommonOrdinal10802((DWORD)(pPool))

#define TextListFree(ptList) \
	D2CommonOrdinal10803((DWORD)(ptList))

#define TextListInsert(ptList, wId, dwTag) \
	D2CommonOrdinal10804((DWORD)(ptList), (DWORD)(wId), (DWORD)(dwTag))

#define TextListRemoveById(ptList, wId) \
	D2CommonOrdinal10805((DWORD)(ptList), (DWORD)(wId))

#define TextListCountMenuLines(ptList) \
	D2CommonOrdinal10806((DWORD)(ptList))

#define TextListFindMenuLineId(ptList, nIndex) \
	((WORD)D2CommonOrdinal10807((DWORD)(ptList), (DWORD)(nIndex)))

#define TextListFindOpeningTextId(ptList, nIndex) \
	((WORD)D2CommonOrdinal10808((DWORD)(ptList), (DWORD)(nIndex)))

#define TextListFindFallbackTextId(ptList, nIndex) \
	((WORD)D2CommonOrdinal10809((DWORD)(ptList), (DWORD)(nIndex)))

#define TextListPack(pTextHead, pMsgList) \
	D2CommonOrdinal10810((DWORD)(pTextHead), (DWORD)(pMsgList))

#define TextListUnpack(pTextHead, pMsgList) \
	D2CommonOrdinal10811((DWORD)(pTextHead), (DWORD)(pMsgList))

#define TextListSort(pTextHead) \
	D2CommonOrdinal10812((DWORD)(pTextHead))

#define SeedInit(ptSeed) \
	D2CommonOrdinal10813((DWORD)(ptSeed))

#define SeedSet(ptSeed, dwSeed) \
	D2CommonOrdinal10814((DWORD)(ptSeed), (DWORD)(dwSeed))

#define SeedGetLow(ptSeed) \
	D2CommonOrdinal10815((DWORD)(ptSeed))

#define SeedGetHigh(ptSeed) \
	D2CommonOrdinal10816((DWORD)(ptSeed))

#define SeedNothing() \
	D2CommonOrdinal10817()

#define SeedNext(ptSeed) \
	((D2THISCALL *)(ptSeed))->D2CommonOrdinal10818()

#define SeedRand(ptSeed, nMax) \
	D2CommonOrdinal10819((DWORD)(ptSeed), (DWORD)(nMax))

#define SeedBetween(ptSeed, nLowBound, nHighBound) \
	((int)D2CommonOrdinal10820((DWORD)(ptSeed), (DWORD)(nLowBound), (DWORD)(nHighBound)))

#define SeedInvent(nSalt) \
	D2CommonOrdinal10821((DWORD)(nSalt))

#define SeedSetState(ptSeed, dwLow, dwHigh) \
	D2CommonOrdinal10822((DWORD)(ptSeed), (DWORD)(dwLow), (DWORD)(dwHigh))

#define SeedGetState(ptSeed, pdwLow, pdwHigh) \
	D2CommonOrdinal10823((DWORD)(ptSeed), (DWORD)(pdwLow), (DWORD)(pdwHigh))

#define EnvTick(ptAct, ptRoom) \
	((BOOL)D2CommonOrdinal10824((DWORD)(ptAct), (DWORD)(ptRoom)))

#define EnvGetSun(ptAct, pfX, pfY, pfZ, pdwZero) \
	D2CommonOrdinal10825((DWORD)(ptAct), (DWORD)(pfX), (DWORD)(pfY), (DWORD)(pfZ), (DWORD)(pdwZero))

#define EnvGetIntensity(ptAct) \
	((int)D2CommonOrdinal10826((DWORD)(ptAct)))

#define EnvGetColor(ptAct, pbRed, pbGreen, pbBlue) \
	D2CommonOrdinal10827((DWORD)(ptAct), (DWORD)(pbRed), (DWORD)(pbGreen), (DWORD)(pbBlue))

#define EnvGetZeroField(ptAct) \
	D2CommonOrdinal10828((DWORD)(ptAct))

#define EnvNextCycle(ptAct, ptRoom) \
	D2CommonOrdinal10829((DWORD)(ptAct), (DWORD)(ptRoom))

#define EnvGetCycle(ptAct) \
	((int)D2CommonOrdinal10830((DWORD)(ptAct)))

#define EnvGetState(ptAct, pnCycle, pnAngle, pfAlt) \
	D2CommonOrdinal10831((DWORD)(ptAct), (DWORD)(pnCycle), (DWORD)(pnAngle), (DWORD)(pfAlt))

#define EnvSetCycle(ptAct, ptRoom, nIndex, nAngle, fAlt) \
	D2CommonOrdinal10832((DWORD)(ptAct), (DWORD)(ptRoom), (DWORD)(nIndex), (DWORD)(nAngle), (DWORD)(fAlt))

#define EnvGetCycleValue(ptAct) \
	((int)D2CommonOrdinal10833((DWORD)(ptAct)))

#define EnvGetCycleTime(ptAct) \
	((int)D2CommonOrdinal10834((DWORD)(ptAct)))

#define EnvNextCycleTime(ptAct, ptRoom) \
	D2CommonOrdinal10835((DWORD)(ptAct), (DWORD)(ptRoom))

#define EnvSetAltCycle(ptAct) \
	D2CommonOrdinal10836((DWORD)(ptAct))

#define EnvSetUsualCycle(ptAct) \
	D2CommonOrdinal10837((DWORD)(ptAct))

#define SkillsLookupKeyAFromKeyB(dwKeyB) \
	D2CommonOrdinal10838((DWORD)(dwKeyB))

#define SkillsLookupKeyBFromKeyA(dwKeyA) \
	D2CommonOrdinal10839((DWORD)(dwKeyA))

#define SkillsUpdatePassive(hUnit, nSkillId) \
	D2CommonOrdinal10840((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsRefreshPassives(hUnit) \
	D2CommonOrdinal10841((DWORD)(hUnit))

#define SkillsGetNodeModeIfAny(dwUnit, ptSkill) \
	D2CommonOrdinal10842((DWORD)(dwUnit), (DWORD)(ptSkill))

#define SkillsGetNodeShiver(hSkill) \
	((BYTE)D2CommonOrdinal10843((DWORD)(hSkill)))

#define SkillsGetNodeRange(hSkill) \
	D2CommonOrdinal10844((DWORD)(hSkill))

#define SkillsAllocNode(pPool) \
	D2CommonOrdinal10845((DWORD)(pPool))

#define SkillsRebuildCaches(hUnit) \
	D2CommonOrdinal10846((DWORD)(hUnit))

#define SkillsNodeGetNext(ptSkill) \
	D2CommonOrdinal10847((DWORD)(ptSkill))

#define SkillsHeadGetFirst(ptInfo) \
	D2CommonOrdinal10848((DWORD)(ptInfo))

#define SkillsFindByKey(hUnit, dwKey) \
	D2CommonOrdinal10849((DWORD)(hUnit), (DWORD)(dwKey))

#define SkillsDecrementSkill(hUnit, nSkillId) \
	D2CommonOrdinal10850((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsAddSkill(hUnit, nSkillId) \
	D2CommonOrdinal10851((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsSetSkillLevel(hUnit, nSkillId, nLevel, fRemove) \
	D2CommonOrdinal10852((DWORD)(hUnit), (DWORD)(nSkillId), (DWORD)(nLevel), (DWORD)(fRemove))

#define SkillsExchangeSelected(hUnit, ptNewSelected) \
	D2CommonOrdinal10853((DWORD)(hUnit), (DWORD)(ptNewSelected))

#define SkillsGetSelectedUnsafe(hUnit) \
	D2CommonOrdinal10854((DWORD)(hUnit))

#define SkillsFreeList(hUnit) \
	D2CommonOrdinal10855((DWORD)(hUnit))

#define SkillsCacheLeftSkill(dwUnused, hUnit, nSkillId)                                    \
	((DWORD(__fastcall *)(DWORD, DWORD, void *, DWORD))D2CommonOrdinal10856)((DWORD)(dwUnused), 0, \
		(void *)(hUnit), (DWORD)(nSkillId))

#define SkillsCacheRightSkill(dwUnused, hUnit, nSkillId)                                   \
	((DWORD(__fastcall *)(DWORD, DWORD, void *, DWORD))D2CommonOrdinal10857)((DWORD)(dwUnused), 0, \
		(void *)(hUnit), (DWORD)(nSkillId))

#define D2CommonSkillsGetNodeType(hSkill) \
	D2CommonOrdinal10858((DWORD)(hSkill), (DWORD)D2_THIS_FILE, (DWORD)__LINE__)

#define SkillsTestUsable(hUnit, ptSkill) \
	((int)D2CommonOrdinal10859((DWORD)(hUnit), (DWORD)(ptSkill)))

#define SkillsGetNodeSlot(hUnit, ptSkill) \
	((BYTE)D2CommonOrdinal10860((DWORD)(hUnit), (DWORD)(ptSkill)))

#define SkillsGetNodeTypeRecord(ptSkill) \
	D2CommonOrdinal10861((DWORD)(ptSkill))

#define SkillsGetComboFlags(hUnit) \
	D2CommonOrdinal10862((DWORD)(hUnit))

#define SkillsCalcNodeLevel(hUnit, hSkill, fCombine) \
	D2CommonOrdinal10863((DWORD)(hUnit), (DWORD)(hSkill), (DWORD)(fCombine))

#define SkillsGetNodeScratchA(ptSkill) \
	D2CommonOrdinal10864((DWORD)(ptSkill))

#define SkillsSetNodeScratchA(ptSkill, dwValue) \
	D2CommonOrdinal10865((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsGetNodeScratchB(ptSkill) \
	D2CommonOrdinal10866((DWORD)(ptSkill))

#define SkillsSetNodeScratchB(ptSkill, dwValue) \
	D2CommonOrdinal10867((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsResetNode(ptSkill) \
	D2CommonOrdinal10868((DWORD)(ptSkill))

#define SkillsSetNodeMode(ptSkill, dwValue) \
	D2CommonOrdinal10869((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsGetNodeMode(ptSkill) \
	D2CommonOrdinal10870((DWORD)(ptSkill))

#define SkillsGetNodeScratchC(ptSkill) \
	D2CommonOrdinal10871((DWORD)(ptSkill))

#define SkillsGetNodeScratchD(ptSkill) \
	D2CommonOrdinal10872((DWORD)(ptSkill))

#define SkillsGetNodeScratchE(ptSkill) \
	D2CommonOrdinal10873((DWORD)(ptSkill))

#define SkillsGetNodeScratchF(ptSkill) \
	D2CommonOrdinal10874((DWORD)(ptSkill))

#define SkillsSetNodeScratchC(ptSkill, dwValue) \
	D2CommonOrdinal10875((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeScratchD(ptSkill, dwValue) \
	D2CommonOrdinal10876((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeScratchE(ptSkill, dwValue) \
	D2CommonOrdinal10877((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeScratchF(ptSkill, dwValue) \
	D2CommonOrdinal10878((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeFlags(ptSkill, dwValue) \
	D2CommonOrdinal10879((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsGetNodeFlags(hSkill) \
	D2CommonOrdinal10880((DWORD)(hSkill))

#define SkillsGetTypeReqLevel(nSkillId) \
	((BYTE)D2CommonOrdinal10881((DWORD)(nSkillId)))

#define SkillsCalcReqLevel(hUnit, nSkillId) \
	D2CommonOrdinal10882((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsTestPrerequisites(hUnit, ptType, nSkillId) \
	((BOOL)D2CommonOrdinal10883((DWORD)(hUnit), (DWORD)(ptType), (DWORD)(nSkillId)))

#define SkillsTestStatRequirements(hUnit, ptType, nSkillId) \
	((BOOL)D2CommonOrdinal10884((DWORD)(hUnit), (DWORD)(ptType), (DWORD)(nSkillId)))

#define SkillsGetTypeParamOne(nSkillId) \
	D2CommonOrdinal10885((DWORD)(nSkillId))

#define SkillsGetTypeParamTwo(nSkillId) \
	D2CommonOrdinal10886((DWORD)(nSkillId))

#define SkillsGetTypeParamThree(nSkillId) \
	D2CommonOrdinal10887((DWORD)(nSkillId))

#define SkillsGetTypeParamFour(nSkillId) \
	D2CommonOrdinal10888((DWORD)(nSkillId))

#define SkillsGetTypeParamFive(nSkillId) \
	D2CommonOrdinal10889((DWORD)(nSkillId))

#define SkillsGetTypeParamSix(nSkillId) \
	D2CommonOrdinal10890((DWORD)(nSkillId))

#define SkillsCalcParamOneByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10891((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcParamThreeByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10892((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcParamFiveByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10893((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcToHitByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10894((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsSumNodeBonus(hUnit, dwKey) \
	D2CommonOrdinal10895((DWORD)(hUnit), (DWORD)(dwKey))

#define SkillsCalcManaCost(nSkillId, nLevel) \
	((int)D2CommonOrdinal10896((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcValueA(nSkillId, hUnit, nLevel) \
	((int)D2CommonOrdinal10897((DWORD)(nSkillId), (DWORD)(hUnit), (DWORD)(nLevel)))

#define SkillsCalcValueB(nSkillId, hUnit, nLevel) \
	((int)D2CommonOrdinal10898((DWORD)(nSkillId), (DWORD)(hUnit), (DWORD)(nLevel)))

#define SkillsCalcEMinByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10899((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcEMaxByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10900((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcELenByLevel(nSkillId, nLevel) \
	((int)D2CommonOrdinal10901((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsGetTypeHitShift(nSkillId) \
	((BYTE)D2CommonOrdinal10902((DWORD)(nSkillId)))

#define SkillsGetTypeCharClass(nSkillId) \
	((BYTE *)D2CommonOrdinal10903((DWORD)(nSkillId)))

#define SkillsGetNodeCount(ptSkill) \
	D2CommonOrdinal10904((DWORD)(ptSkill))

#define SkillsSetNodeCount(ptSkill, dwValue) \
	D2CommonOrdinal10905((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsClearFlagIfMatched(hUnit, pdwFlag, pdwOut, pdwIndex) \
	D2CommonOrdinal10906((DWORD)(hUnit), (DWORD)(pdwFlag), (DWORD)(pdwOut), (DWORD)(pdwIndex))

#define SkillsUpdateNodeSeed(hUnit, dwMode, dwKey) \
	D2CommonOrdinal10907((DWORD)(hUnit), (DWORD)(dwMode), (DWORD)(dwKey))

#define SkillsGetNodeRangeForUnit(dwUnit, hSkill) \
	D2CommonOrdinal10908((DWORD)(dwUnit), (DWORD)(hSkill))

#define SkillsUnitTestGuardF(hUnit, dwGate) \
	((BOOL)D2CommonOrdinal10909((DWORD)(hUnit), (DWORD)(dwGate)))

#define SkillsUnitTestGuardD(hUnit) \
	((BOOL)D2CommonOrdinal10910((DWORD)(hUnit)))

#define SkillsUnitTestGuardA(hUnit) \
	((BOOL)D2CommonOrdinal10911((DWORD)(hUnit)))

#define SkillsUnitTestGuardE(hUnit) \
	((BOOL)D2CommonOrdinal10912((DWORD)(hUnit)))

#define SkillsUnitTestGuardB(hUnit) \
	((BOOL)D2CommonOrdinal10913((DWORD)(hUnit)))

#define SkillsUnitTestGuardC(hUnit) \
	((BOOL)D2CommonOrdinal10914((DWORD)(hUnit)))

#define SkillsGetItemSkillValueAny(hUnit, nBonus, hItem, pnOut, hSkill, dwToHitColumn)  \
	((int)D2CommonOrdinal10915((DWORD)(hUnit), (DWORD)(nBonus), (DWORD)(hItem), (DWORD)(pnOut), \
		(DWORD)(hSkill), (DWORD)(dwToHitColumn)))

#define SkillsGetItemSkillValue(hUnit, nBonus, hItem, hSkill, dwToHitColumn)             \
	((int)D2CommonOrdinal10916((DWORD)(hUnit), (DWORD)(nBonus), (DWORD)(hItem), (DWORD)(hSkill), \
		(DWORD)(dwToHitColumn)))

#define SkillsAddFieldA(dwUnitX, dwUnitY, dwTargetX, dwTargetY, dwRoom, dwPattern)                  \
	((BOOL)D2CommonOrdinal10917((DWORD)(dwUnitX), (DWORD)(dwUnitY), (DWORD)(dwTargetX), (DWORD)(dwTargetY), \
		(DWORD)(dwRoom), (DWORD)(dwPattern)))

#define SkillsAddFieldB(dwUnitX, dwUnitY, dwTarget, dwPattern) \
	((BOOL)D2CommonOrdinal10918((DWORD)(dwUnitX), (DWORD)(dwUnitY), (DWORD)(dwTarget), (DWORD)(dwPattern)))

#define SkillsCalcManaPoints(nSkillId, nLevel) \
	((int)D2CommonOrdinal10919((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcCountPercent(nCount) \
	((int)D2CommonOrdinal10920((DWORD)(nCount)))

#define SkillsGetBonusByKey(hUnit, dwKey) \
	D2CommonOrdinal10921((DWORD)(hUnit), (DWORD)(dwKey))

#define SkillsSetSkillBonus(hUnit, nSkillId, nBonus) \
	D2CommonOrdinal10922((DWORD)(hUnit), (DWORD)(nSkillId), (DWORD)(nBonus))

#define SkillsAdjustBonusByKey(hUnit, dwKey, nDelta) \
	D2CommonOrdinal10923((DWORD)(hUnit), (DWORD)(dwKey), (DWORD)(nDelta))

#define SkillsGetDifficultyTableEntry(nLevel, dwKey, nToHitColumn) \
	((int)D2CommonOrdinal10924((DWORD)(nLevel), (DWORD)(dwKey), (DWORD)(nToHitColumn)))

#define SkillsCalcCurveValue(nLevel, nMin, nMax) \
	((int)D2CommonOrdinal10925((DWORD)(nLevel), (DWORD)(nMin), (DWORD)(nMax)))

#define SkillsCalcCurveParamOne(nLevel, nSkillId) \
	((int)D2CommonOrdinal10926((DWORD)(nLevel), (DWORD)(nSkillId)))

#define SkillsCalcCurveParamThree(nLevel, nSkillId) \
	((int)D2CommonOrdinal10927((DWORD)(nLevel), (DWORD)(nSkillId)))

#define SkillsCalcCurveParamFive(nLevel, nSkillId) \
	((int)D2CommonOrdinal10928((DWORD)(nLevel), (DWORD)(nSkillId)))

#define SkillsGetFieldPastTarget(hUnit, hTarget, pnX, pnY) \
	((BOOL)D2CommonOrdinal10929((DWORD)(hUnit), (DWORD)(hTarget), (DWORD)(pnX), (DWORD)(pnY)))

#define SkillsAddListRange(hUnit, pnMin, pnMax, fThird) \
	((BOOL)D2CommonOrdinal10930((DWORD)(hUnit), (DWORD)(pnMin), (DWORD)(pnMax), (DWORD)(fThird)))

#define SkillsGetRangedAttackCost(hUnit) \
	D2CommonOrdinal10931((DWORD)(hUnit))

#define SkillsTestIdFlag(nSkillId) \
	((BOOL)D2CommonOrdinal10932((DWORD)(nSkillId)))

#define MonsterRegionGetMissileField(ptUnit, dwPosition) \
	D2CommonOrdinal10933((DWORD)(ptUnit), (DWORD)(dwPosition))

#define MonsterUnitGetBestSlotRank(ptUnit) \
	((BYTE)D2CommonOrdinal10934((DWORD)(ptUnit)))

#define MonsterRegionLookupTableA(dwIndex) \
	((BYTE)D2CommonOrdinal10935((DWORD)(dwIndex)))

#define MonsterRegionLookupTableB(dwIndex) \
	((BYTE)D2CommonOrdinal10936((DWORD)(dwIndex)))

#define MonsterRegionLookupTableC(dwIndex) \
	((BYTE)D2CommonOrdinal10937((DWORD)(dwIndex)))

#define MonsterRegionGetOffsetPair(dwIndex, pnOffsetA, pnOffsetB) \
	D2CommonOrdinal10938((DWORD)(dwIndex), (DWORD)(pnOffsetA), (DWORD)(pnOffsetB))

#define MonsterUnitGetTypeLocalIndex(ptUnit) \
	D2CommonOrdinal10939((DWORD)(ptUnit))

#define MonsterUtilTestModeMove(dwParam0, dwParam1, dwParam2) \
	((BOOL)((D2THISCALL *)((DWORD)(dwParam0)))->D2CommonOrdinal10940((DWORD)(dwParam1), (DWORD)(dwParam2)))

#define MonsterRegionUnitIsDemon(ptUnit) \
	((BYTE)D2CommonOrdinal10941((DWORD)(ptUnit)))

#define MonsterRegionUnitIsUndead(ptUnit) \
	((BOOL)D2CommonOrdinal10942((DWORD)(ptUnit)))

#define MonsterRegionUnitIsBoss(dwOverride, ptUnit) \
	((BYTE)D2CommonOrdinal10943((DWORD)(dwOverride), (DWORD)(ptUnit)))

#define MonsterGetSpecialPosition(hUnit, pnClass, pnX, pnY, pnMode, dwUnused)                   \
	D2CommonOrdinal10944((DWORD)(hUnit), (DWORD)(pnClass), (DWORD)(pnX), (DWORD)(pnY), (DWORD)(pnMode), \
		(DWORD)(dwUnused))

#define MonsterUnitApplyChartEffects(ptUnit) \
	D2CommonOrdinal10945((DWORD)(ptUnit))

#define MonsterResolvePopulationIndex(dwAreaRef, dwMonsterTypeId) \
	D2CommonOrdinal10946((DWORD)(dwAreaRef), (DWORD)(dwMonsterTypeId))

#define MonsterUnitTestFieldC(ptUnit) \
	((BOOL)D2CommonOrdinal10947((DWORD)(ptUnit)))

#define MonsterUnitTestBoss(ptUnit) \
	((BOOL)D2CommonOrdinal10948((DWORD)(ptUnit)))

#define MonsterRandGetComponentTableByte(ptUnit, nComponent) \
	((BYTE)D2CommonOrdinal10949((DWORD)(ptUnit), (DWORD)(nComponent)))

#define MonsterRandGetComponentCode(hUnit, nComponent, nVariation) \
	D2CommonOrdinal10950((DWORD)(hUnit), (DWORD)(nComponent), (DWORD)(nVariation))

#define MonsterRandGetClassComponentCode(nClass, nComponent, nVariation) \
	D2CommonOrdinal10951((DWORD)(nClass), (DWORD)(nComponent), (DWORD)(nVariation))

#define MonsterRandRollVariations(hRand, ptMonsterNode, nMax) \
	D2CommonOrdinal10952((DWORD)(hRand), (DWORD)(ptMonsterNode), (DWORD)(nMax))

#define MonsterRegionCreatePopulation(pPool, ppArray, pRandom, dwParam2) \
	D2CommonOrdinal10953((DWORD)(pPool), (DWORD)(ppArray), (DWORD)(pRandom), (DWORD)(dwParam2))

#define MonsterRegionFreeLevelPopulation(pPool, ppArray) \
	D2CommonOrdinal10954((DWORD)(pPool), (DWORD)(ppArray))

#define MonsterRegionArrayGetDword(padwArray, dwIndex) \
	D2CommonOrdinal10955((DWORD)(padwArray), (DWORD)(dwIndex))

#define MonsterRegionFindOrAddSlot(ppArray, dwEdxParam, pRecord) \
	D2CommonOrdinal10956((DWORD)(ppArray), (DWORD)(dwEdxParam), (DWORD)(pRecord))

#define MonsterKillsLogSetFlags(dwPlayer, eType) \
	D2CommonOrdinal10957((DWORD)(dwPlayer), (DWORD)(eType))

#define MonsterKillsLogIncrement(dwPlayer, eType) \
	D2CommonOrdinal10958((DWORD)(dwPlayer), (DWORD)(eType))

#define MonsterKillsLogGetCount(dwPlayer, eType) \
	D2CommonOrdinal10959((DWORD)(dwPlayer), (DWORD)(eType))

#define MonsterKillsLogTestFlags(dwPlayer, eType) \
	((BOOL)D2CommonOrdinal10960((DWORD)(dwPlayer), (DWORD)(eType)))

#define MonsterKillsLogClearRecord(dwPlayer) \
	D2CommonOrdinal10961((DWORD)(dwPlayer))

#define MonsterKillsLogRollRecord(dwSeed, ptRecord, bDifficulty) \
	((BOOL)D2CommonOrdinal10962((DWORD)(dwSeed), (DWORD)(ptRecord), (BYTE)(bDifficulty)))

#define MonsterKillsLogGetString(nIndex) \
	((void *)D2CommonOrdinal10963((DWORD)(nIndex)))

#define MonsterKillsLogClassify(dwClassId, wNameString) \
	((int)D2CommonOrdinal10964((DWORD)(dwClassId), (WORD)(wNameString)))

#define UnitFindsTestUnitNearRoom(hRoom, dwUnitType, dwClassId) \
	D2CommonOrdinal10965((DWORD)(hRoom), (DWORD)(dwUnitType), (DWORD)(dwClassId))

#define UnitFindsFindNearestUnit(hUnit, nX, nY, nMaxDist, pfnUnitTest) \
	D2CommonOrdinal10966((DWORD)(hUnit), (DWORD)(nX), (DWORD)(nY), (DWORD)(nMaxDist), (DWORD)(pfnUnitTest))

#define D2CommonFieldTblsLoad(pBuffer, nBufferSize) \
	((BOOL)D2CommonOrdinal10967((DWORD)(pBuffer), (DWORD)(nBufferSize)))

#define D2CommonFieldTblsFree() \
	((BOOL)D2CommonOrdinal10968())

#define FieldTblsGetCenter(pnX, pnY) \
	D2CommonOrdinal10969((DWORD)(pnX), (DWORD)(pnY))

#define FieldTblsGetWidth() \
	((int)D2CommonOrdinal10970())

#define FieldTblsGetHeight() \
	((int)D2CommonOrdinal10971())

#define D2CommonFieldTblsAllocPair() \
	((DWORD *)D2CommonOrdinal10972())

#define D2CommonFieldTblsFreePair(tField) \
	D2CommonOrdinal10973((DWORD)(tField))

#define D2CommonFieldTblsSetPair(tField, dwA, dwB) \
	D2CommonOrdinal10974((DWORD)(tField), (DWORD)(dwA), (DWORD)(dwB))

#define FieldTblsGetAt(tField, nX, nY) \
	((int)D2CommonOrdinal10975((DWORD)(tField), (DWORD)(nX), (DWORD)(nY)))

#define FieldTblsStep(tField, pnX, pnY) \
	((BOOL)D2CommonOrdinal10976((DWORD)(tField), (DWORD)(pnX), (DWORD)(pnY)))

#define D2CommonFieldTblsFindCandidate(dwField, dwCount, dwA, dwB, dwPattern)                   \
	((BOOL)D2CommonOrdinal10977((DWORD)(dwField), (DWORD)(dwCount), (DWORD)(dwA), (DWORD)(dwB), \
		(DWORD)(dwPattern)))

#define D2CommonLoggingWrite \
	D2CommonOrdinal10978

#define LoggingWriteGameRecord \
	D2CommonOrdinal10979

#define LoggingToggle(fEnable) \
	D2CommonOrdinal10980((DWORD)(fEnable))

#define LoggingSetMode(dwMode) \
	D2CommonOrdinal10981((DWORD)(dwMode))

#define ProfDump() \
	D2CommonOrdinal10983()

#define ProfDumpAndReset() \
	D2CommonOrdinal10984()

#define StepTestGridBit(phGrid, nRow, nCol) \
	((BOOL)D2CommonOrdinal10985((DWORD)(phGrid), (DWORD)(nRow), (DWORD)(nCol)))

#define QuestRecordSetBit(ptArray, nWord, nBit) \
	D2CommonOrdinal10986((DWORD)(ptArray), (DWORD)(nWord), (DWORD)(nBit))

#define QuestRecordClearBit(ptArray, nWord, nBit) \
	D2CommonOrdinal10987((DWORD)(ptArray), (DWORD)(nWord), (DWORD)(nBit))

#define QuestRecordClearMidBits(ptArray, nWord) \
	D2CommonOrdinal10988((DWORD)(ptArray), (DWORD)(nWord))

#define QuestRecordNew(pPool) \
	D2CommonOrdinal10989((DWORD)(pPool))

#define QuestRecordFree(pPool, ptArray) \
	D2CommonOrdinal10990((DWORD)(pPool), (DWORD)(ptArray))

#define QuestRecordCopyAndSweep(ptArray, pSrc, wBufSize, fSweep) \
	D2CommonOrdinal10991((DWORD)(ptArray), (DWORD)(pSrc), (DWORD)(wBufSize), (DWORD)(fSweep))

#define QuestRecordCopyOut(ptArray, pDst, wBufSize, dwUnused) \
	D2CommonOrdinal10992((DWORD)(ptArray), (DWORD)(pDst), (DWORD)(wBufSize), (DWORD)(dwUnused))

#define MissileCreateMissileData(hMissile) \
	D2CommonOrdinal10993((DWORD)(hMissile))

#define MissileFreeMissileData(hMissile) \
	D2CommonOrdinal10994((DWORD)(hMissile))

#define MissileSetLevel(hMissile, dwValue) \
	D2CommonOrdinal10995((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetLevel(hMissile) \
	D2CommonOrdinal10996((DWORD)(hMissile))

#define MissileSetRange(hMissile, dwValue) \
	D2CommonOrdinal10997((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetRange(hMissile) \
	D2CommonOrdinal10998((DWORD)(hMissile))

#define MissileSetRangeLeft(hMissile, dwValue) \
	D2CommonOrdinal10999((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetRangeLeft(hMissile) \
	D2CommonOrdinal11000((DWORD)(hMissile))

#define MissileCalcRangeUsed(hMissile) \
	D2CommonOrdinal11001((DWORD)(hMissile))

#define MissileSetIndexedByte(hMissile, dwIndex, bValue) \
	D2CommonOrdinal11002((DWORD)(hMissile), (DWORD)(dwIndex), (DWORD)(bValue))

#define MissileGetIndexedByte(hMissile, dwIndex) \
	((BYTE)D2CommonOrdinal11003((DWORD)(hMissile), (DWORD)(dwIndex)))

#define MissileGetClassId(hMissile) \
	D2CommonOrdinal11004((DWORD)(hMissile))

#define MissileSetLastCollideUnit(hMissile, hUnit) \
	D2CommonOrdinal11005((DWORD)(hMissile), (DWORD)(hUnit))

#define MissileTestLastCollideUnit(hMissile, hUnit) \
	((BOOL)D2CommonOrdinal11006((DWORD)(hMissile), (DWORD)(hUnit)))

#define MissileSetSpawnClass(hMissile, dwValue) \
	D2CommonOrdinal11007((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetSpawnClass(hMissile) \
	D2CommonOrdinal11008((DWORD)(hMissile))

#define MissileSetSpawnRadius(hMissile, dwValue) \
	D2CommonOrdinal11009((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetSpawnRadius(hMissile) \
	D2CommonOrdinal11010((DWORD)(hMissile))

#define MissileGetHitClass(hMissile) \
	D2CommonOrdinal11011((DWORD)(hMissile))

#define MissileSetActivateAt(hMissile, dwValue) \
	D2CommonOrdinal11012((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetActivateAt(hMissile) \
	D2CommonOrdinal11013((DWORD)(hMissile))

#define MissileGetAnimRate(hMissile) \
	D2CommonOrdinal11014((DWORD)(hMissile))

#define MissileSetAnimRate(hMissile, dwValue) \
	D2CommonOrdinal11015((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileSetScratchFirst(hMissile, dwValue) \
	D2CommonOrdinal11016((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetScratchFirst(hMissile) \
	D2CommonOrdinal11017((DWORD)(hMissile))

#define MissileSetScratchSecond(hMissile, dwValue) \
	D2CommonOrdinal11018((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetScratchSecond(hMissile) \
	D2CommonOrdinal11019((DWORD)(hMissile))

#define MissileSetStoredUnit(hMissile, hUnit) \
	D2CommonOrdinal11020((DWORD)(hMissile), (DWORD)(hUnit))

#define MissileGetStoredUnit(hMissile, pdwField0C, pdwField10) \
	D2CommonOrdinal11021((DWORD)(hMissile), (DWORD)(pdwField0C), (DWORD)(pdwField10))

#define WaypointTestField(pHistory, wField) \
	D2CommonOrdinal11022((DWORD)(pHistory), (DWORD)(wField))

#define WaypointSetField(pHistory, wField) \
	D2CommonOrdinal11023((DWORD)(pHistory), (DWORD)(wField))

#define WaypointNewHistory(pPool) \
	((WORD *)D2CommonOrdinal11024((DWORD)(pPool)))

#define WaypointFreeHistory(pPool, pHistory) \
	D2CommonOrdinal11025((DWORD)(pPool), (DWORD)(pHistory))

#define WaypointCopyAndResetHistory(pHistory, pSrc) \
	((WORD *)D2CommonOrdinal11026((DWORD)(pHistory), (DWORD)(pSrc)))

#define WaypointExportHistory(pHistory, pOut) \
	D2CommonOrdinal11027((DWORD)(pHistory), (DWORD)(pOut))

#define WaypointGetLevelIndex(nLevelId, pwOut) \
	((BOOL)D2CommonOrdinal11028((DWORD)(nLevelId), (DWORD)(pwOut)))

#define WaypointFindLevelByIndex(dwIndex, pdwOutLevelId) \
	((BOOL)D2CommonOrdinal11029((DWORD)(dwIndex), (DWORD)(pdwOutLevelId)))

#define GuildNothing(dwUnused1) \
	D2CommonOrdinal11030((DWORD)(dwUnused1))

#define GuildsDataNew(pPool) \
	D2CommonOrdinal11031((DWORD)(pPool))

#define GuildsDataFree(pData) \
	D2CommonOrdinal11032((DWORD)(pData))

#define D2CommonGuildsReceiveSave(hGuildData, dwUnused, wChunk, wOffset, wTotal, pbChunk)                  \
	((BOOL)D2CommonOrdinal11033((DWORD)(hGuildData), (DWORD)(dwUnused), (DWORD)(wChunk), (DWORD)(wOffset), \
		(DWORD)(wTotal), (DWORD)(pbChunk)))

#define D2CommonGuildsReceiveRoster(hGuildData, dwUnused, wChunk, wOffset, wTotal, pbChunk)                \
	((BOOL)D2CommonOrdinal11034((DWORD)(hGuildData), (DWORD)(dwUnused), (DWORD)(wChunk), (DWORD)(wOffset), \
		(DWORD)(wTotal), (DWORD)(pbChunk)))

#define GuildsWriteSave(hGuildData, pbBuffer, dwUnused, fItems) \
	((int)D2CommonOrdinal11035((DWORD)(hGuildData), (DWORD)(pbBuffer), (DWORD)(dwUnused), (DWORD)(fItems)))

#define GuildsWriteRoster(hGuildData, pbBuffer, nSize) \
	((int)D2CommonOrdinal11036((DWORD)(hGuildData), (DWORD)(pbBuffer), (DWORD)(nSize)))

#define GuildsGetActive(hGuildData) \
	D2CommonOrdinal11037((DWORD)(hGuildData))

#define GuildGetTag(hGuildData) \
	((BYTE *)D2CommonOrdinal11038((DWORD)(hGuildData)))

#define GuildGetName(hGuildData) \
	((BYTE *)D2CommonOrdinal11039((DWORD)(hGuildData)))

#define GuildGetWebLink(hGuildData) \
	((BYTE *)D2CommonOrdinal11040((DWORD)(hGuildData)))

#define GuildSetWebLink(hGuildData, pSrc) \
	D2CommonOrdinal11041((DWORD)(hGuildData), (DWORD)(pSrc))

#define GuildGetCharter(hGuildData) \
	((BYTE *)D2CommonOrdinal11042((DWORD)(hGuildData)))

#define GuildSetCharter(hGuildData, pSrc) \
	D2CommonOrdinal11043((DWORD)(hGuildData), (DWORD)(pSrc))

#define GuildsGetMembers(hGuildData) \
	D2CommonOrdinal11044((DWORD)(hGuildData))

#define GuildGetEmblem(hGuildData, pbOut1, pbOut2, pbOut3) \
	D2CommonOrdinal11045((DWORD)(hGuildData), (DWORD)(pbOut1), (DWORD)(pbOut2), (DWORD)(pbOut3))

#define GuildSetEmblem(hGuildData, bVal1, bVal2, bVal3) \
	D2CommonOrdinal11046((DWORD)(hGuildData), (DWORD)(bVal1), (DWORD)(bVal2), (DWORD)(bVal3))

#define GuildsGetByteAfterEmblem(hGuildData) \
	D2CommonOrdinal11047((DWORD)(hGuildData))

#define GuildGetFlags(hGuildData) \
	D2CommonOrdinal11048((DWORD)(hGuildData))

#define GuildsGetCounterB(hGuildData) \
	D2CommonOrdinal11049((DWORD)(hGuildData))

#define GuildsDonateGold(hGuildData, pszName, dwAmount) \
	D2CommonOrdinal11051((DWORD)(hGuildData), (DWORD)(pszName), (DWORD)(dwAmount))

#define GuildsGetNextRankThreshold(hGuildData) \
	D2CommonOrdinal11052((DWORD)(hGuildData))

#define GuildsGetCounterA(hGuildData) \
	D2CommonOrdinal11053((DWORD)(hGuildData))

#define GuildsAddCounterA(hGuildData, dwAmount) \
	D2CommonOrdinal11055((DWORD)(hGuildData), (DWORD)(dwAmount))

#define GuildsSubtractCounterA(hGuildData, dwAmount) \
	D2CommonOrdinal11056((DWORD)(hGuildData), (DWORD)(dwAmount))

#define GuildsGetVaultInventory(hGuildData) \
	D2CommonOrdinal11057((DWORD)(hGuildData))

#define GuildsSetVaultUnitId(hGuildData, dwVal) \
	D2CommonOrdinal11058((DWORD)(hGuildData), (DWORD)(dwVal))

#define GuildsGetVaultUnitId(hGuildData) \
	D2CommonOrdinal11059((DWORD)(hGuildData))

#define GuildsGetVaultItemData(hGuildData, ppOut, pwOut) \
	D2CommonOrdinal11060((DWORD)(hGuildData), (DWORD)(ppOut), (DWORD)(pwOut))

#define GuildsGetTrophyCaseInventory(hGuildData) \
	D2CommonOrdinal11061((DWORD)(hGuildData))

#define GuildsSetTrophyCaseUnitId(hGuildData, dwVal) \
	D2CommonOrdinal11062((DWORD)(hGuildData), (DWORD)(dwVal))

#define GuildsGetTrophyCaseUnitId(hGuildData) \
	D2CommonOrdinal11063((DWORD)(hGuildData))

#define GuildsGetTrophyCaseItemData(hGuildData, ppOut, pwOut) \
	D2CommonOrdinal11064((DWORD)(hGuildData), (DWORD)(ppOut), (DWORD)(pwOut))

#define GuildsSetMessageBoardUnitId(hGuildData, dwVal) \
	D2CommonOrdinal11065((DWORD)(hGuildData), (DWORD)(dwVal))

#define GuildsGetMessageBoardUnitId(hGuildData) \
	D2CommonOrdinal11066((DWORD)(hGuildData))

#define GuildsPostAppend(hGuildData, pszName, pszText) \
	((BOOL)D2CommonOrdinal11067((DWORD)(hGuildData), (DWORD)(pszName), (DWORD)(pszText)))

#define GuildsPostRead(hGuildData, nPos, pszNameOut, pszTextOut) \
	D2CommonOrdinal11068((DWORD)(hGuildData), (DWORD)(nPos), (DWORD)(pszNameOut), (DWORD)(pszTextOut))

#define GuildsCopyPostBuffer(hGuildData, pDst) \
	D2CommonOrdinal11069((DWORD)(hGuildData), (DWORD)(pDst))

#define GuildsPostReceive(hGuildData, wSize, wOffset, wTotalSize, pData)                     \
	D2CommonOrdinal11070((DWORD)(hGuildData), (DWORD)(wSize), (DWORD)(wOffset), (DWORD)(wTotalSize), \
		(DWORD)(pData))

#define GuildsListGetNext(hGuildData, ptCur) \
	D2CommonOrdinal11071((DWORD)(hGuildData), (DWORD)(ptCur))

#define GuildsListFindByName(hGuildData, pszName) \
	D2CommonOrdinal11072((DWORD)(hGuildData), (DWORD)(pszName))

#define GuildsMemberSnapshot(hMember, pDst) \
	D2CommonOrdinal11073((DWORD)(hMember), (DWORD)(pDst))

#define GuildsListNodeSetFromRecord(hMember, pRecord) \
	D2CommonOrdinal11074((DWORD)(hMember), (DWORD)(pRecord))

#define GuildsGetMemberClass(hMember) \
	D2CommonOrdinal11075((DWORD)(hMember))

#define GuildsGetMemberRank(hMember) \
	D2CommonOrdinal11076((DWORD)(hMember))

#define GuildsSetMemberRank(hMember, nRank) \
	D2CommonOrdinal11077((DWORD)(hMember), (DWORD)(nRank))

#define GuildsListRemoveByName(hGuildData, pszName) \
	D2CommonOrdinal11078((DWORD)(hGuildData), (DWORD)(pszName))

#define GuildsUnpackField(dwPacked) \
	D2CommonOrdinal11079((DWORD)(dwPacked))

#define GuildsGetRank(hGuildData) \
	D2CommonOrdinal11080((DWORD)(hGuildData))

#define GuildsGetRankLevelId(hGuildData) \
	D2CommonOrdinal11081((DWORD)(hGuildData))

#define GuildSetChanged(hGuildData, fSet) \
	D2CommonOrdinal11082((DWORD)(hGuildData), (DWORD)(fSet))

#define GuildGetChanged(hGuildData) \
	D2CommonOrdinal11083((DWORD)(hGuildData))

#define GuildsSetAllChanged(hGuildData, fSet) \
	D2CommonOrdinal11084((DWORD)(hGuildData), (DWORD)(fSet))

#define GuildsGetEmblemChanged(hGuildData) \
	D2CommonOrdinal11085((DWORD)(hGuildData))

#define ItemSavePackList(hInventory, pbBuffer, nSize, dwUnused) \
	((int)D2CommonOrdinal11086((DWORD)(hInventory), (DWORD)(pbBuffer), (DWORD)(nSize), (DWORD)(dwUnused)))

#define ItemSaveUnpack(ptItemSave, pbBuffer) \
	((BOOL)D2CommonOrdinal11087((DWORD)(ptItemSave), (DWORD)(pbBuffer)))

#define MissileNothingFirst(dwUnused1) \
	D2CommonOrdinal11088((DWORD)(dwUnused1))

#define MissileNothingSecond(dwUnused1) \
	D2CommonOrdinal11089((DWORD)(dwUnused1))

#define UnitFindsNothingFirst(dwUnused1, dwUnused2, dwUnused3, dwUnused4) \
	D2CommonOrdinal11090((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3), (DWORD)(dwUnused4))

#define UnitFindsNothingSecond(dwUnused1, dwUnused2, dwUnused3, dwUnused4) \
	D2CommonOrdinal11091((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3), (DWORD)(dwUnused4))

#define PresetTagTableCountRow(bRow) \
	((int)D2CommonOrdinal11092((DWORD)(bRow)))

#define PresetTagTableGetCell(bRow, nCol) \
	((int)D2CommonOrdinal11093((DWORD)(bRow), (DWORD)(nCol)))

#define PresetMonsterRemapCountRow(bRow) \
	((int)D2CommonOrdinal11094((DWORD)(bRow)))

#define PresetMonsterRemapGetCell(bRow, nCol) \
	((int)D2CommonOrdinal11095((DWORD)(bRow), (DWORD)(nCol)))

#define LvlTblsTestLevelTypeAct(nType, bAct) \
	((BOOL)D2CommonOrdinal11096((DWORD)(nType), (DWORD)(bAct)))

#define LvlTblsGetLevelTypeFile(nType, nFile, pszFile) \
	D2CommonOrdinal11097((DWORD)(nType), (DWORD)(nFile), (DWORD)(pszFile))

#define DataTblsGetDifficultyLevel(nDifficultyLevel) \
	D2CommonOrdinal11098((DWORD)(nDifficultyLevel))

#define PathGetCollisionTestMask(ptPath) \
	D2CommonOrdinal11099((DWORD)(ptPath))

#define ITEMSTestUbercodeUnsetNoCheck(dwItemClassIndex) \
	((BOOL)D2CommonOrdinal11100((DWORD)(dwItemClassIndex)))

#define ITEMSTestUbercodeUnset(hItem) \
	((BOOL)D2CommonOrdinal11101((DWORD)(hItem)))

#define INVENTORYTestHasDeltaKey(ptInventory, dwItemId) \
	((BOOL)D2CommonOrdinal11102((DWORD)(ptInventory), (DWORD)(dwItemId)))

#define PathRestoreCollisionMask(hUnit, fSkip) \
	D2CommonOrdinal11103((DWORD)(hUnit), (DWORD)(fSkip))

#define ItemSaveGet(ptItemSave, hItem) \
	D2CommonOrdinal11104((DWORD)(ptItemSave), (DWORD)(hItem))

#define INVENTORYSoftReset(ptInventory) \
	D2CommonOrdinal11105((DWORD)(ptInventory))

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
#define CollisnGetZeroRaw D2CommonOrdinal10016
#define RoomTileGetThirdArrayCountRaw D2CommonOrdinal10017
#define RandomNothingZeroRaw D2CommonOrdinal10018
#define SkillsNothingRaw D2CommonOrdinal10019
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
#define DungeonRoomCopyRectsRaw D2CommonOrdinal10033
#define DungeonRoomGetNearRaw D2CommonOrdinal10034
#define DungeonRoomGetPlayerUnitsRaw D2CommonOrdinal10035
#define DungeonActGetInitialLevelIdRaw D2CommonOrdinal10036
#define DungeonNewActRaw D2CommonOrdinal10037
#define DungeonFreeActRaw D2CommonOrdinal10038
#define DungeonRoomsOverlapRaw D2CommonOrdinal10039
#define DungeonActFindRoomByPointRaw D2CommonOrdinal10040
#define DungeonFindRoomGameRaw D2CommonOrdinal10041
#define DungeonRoomTestPointInSecondRectRaw D2CommonOrdinal10042
#define DungeonRoomGetKindFlagRaw D2CommonOrdinal10043
#define DungeonGetActStartRoomRaw D2CommonOrdinal10044
#define DungeonGetWarpRoomRaw D2CommonOrdinal10045
#define DungeonActGetDrawnLevelRaw D2CommonOrdinal10046
#define DungeonRoomGetSecondRectShapeRaw D2CommonOrdinal10047
#define DungeonRoomForEachNearRaw D2CommonOrdinal10048
#define DungeonRoomFindNearByPointRaw D2CommonOrdinal10049
#define DungeonTestRoomGameRaw D2CommonOrdinal10050
#define DungeonRoomGetScaledBoundsRaw D2CommonOrdinal10051
#define DungeonRoomGetRectLTRBRaw D2CommonOrdinal10052
#define DungeonRoomGetLightRaw D2CommonOrdinal10053
#define DungeonRoomGetPresetUnitsRaw D2CommonOrdinal10054
#define DungeonActGetFirstRoomRaw D2CommonOrdinal10055
#define DungeonRoomGetLevelIdRaw D2CommonOrdinal10056
#define DungeonRoomGetVisLevelRaw D2CommonOrdinal10057
#define DungeonRoomGetLevelIdCheckedRaw D2CommonOrdinal10058
#define DungeonRoomHasExitFlagsRaw D2CommonOrdinal10059
#define DungeonRoomGetFileNameRaw D2CommonOrdinal10060
#define DungeonRoomSwitchRaw D2CommonOrdinal10061
#define DungeonActFindRoomARaw D2CommonOrdinal10062
#define DungeonActFindRoomBRaw D2CommonOrdinal10063
#define DungeonActGetLevelRoomRaw D2CommonOrdinal10064
#define DungeonRoomAddNodeRaw D2CommonOrdinal10065
#define DungeonRoomFreeNodesRaw D2CommonOrdinal10066
#define DungeonRoomGetNodesRaw D2CommonOrdinal10067
#define DungeonActGetFirstActiveRoomRaw D2CommonOrdinal10068
#define DungeonActGetNextActiveRoomRaw D2CommonOrdinal10069
#define DungeonRoomCanReleaseRaw D2CommonOrdinal10070
#define DungeonRoomIsIdleRaw D2CommonOrdinal10071
#define DungeonRoomNearAllFlaggedRaw D2CommonOrdinal10072
#define DungeonRoomTestPopulatedRaw D2CommonOrdinal10073
#define DungeonRoomSetPopulatedRaw D2CommonOrdinal10074
#define DungeonActRemoveRoomRaw D2CommonOrdinal10075
#define DungeonRoomChangeLevelRaw D2CommonOrdinal10076
#define DungeonActFreeIdleLevelsRaw D2CommonOrdinal10077
#define DungeonRoomAddClientRaw D2CommonOrdinal10078
#define DungeonRoomRemoveClientRaw D2CommonOrdinal10079
#define DungeonRoomTickEmptyCounterRaw D2CommonOrdinal10080
#define DungeonRoomIsTownRaw D2CommonOrdinal10081
#define DungeonRoomIsNoneRaw D2CommonOrdinal10082
#define DungeonRoomTestSkipsChangedListRaw D2CommonOrdinal10083
#define DungeonActGetTownLevelIdRaw D2CommonOrdinal10084
#define DungeonLevelIsTownRaw D2CommonOrdinal10085
#define DungeonRoomGetOutdoorFlagRaw D2CommonOrdinal10086
#define DungeonActGetDrlgActRaw D2CommonOrdinal10087
#define DungeonActGetMapSeedRaw D2CommonOrdinal10088
#define DungeonActCountLevelRoomsRaw D2CommonOrdinal10089
#define DungeonRoomShowWarpTilesRaw D2CommonOrdinal10090
#define DungeonRoomHideWarpTilesRaw D2CommonOrdinal10091
#define DungeonRoomUpdateDoorsRaw D2CommonOrdinal10092
#define DungeonRoomGetPointsRaw D2CommonOrdinal10093
#define DungeonGetLogicValueRaw D2CommonOrdinal10094
#define DungeonRoomGetLogicNodeRaw D2CommonOrdinal10095
#define DungeonRoomGetLogicListRaw D2CommonOrdinal10096
#define DungeonGetPortalLevelsRaw D2CommonOrdinal10097
#define DungeonGetPortalLevelBitRaw D2CommonOrdinal10098
#define DungeonRoomIncPlayerUnitsRaw D2CommonOrdinal10099
#define DungeonRoomDecPlayerUnitsRaw D2CommonOrdinal10100
#define DungeonRoomSetHoldRaw D2CommonOrdinal10101
#define DungeonActSetRoomMadeCallbackRaw D2CommonOrdinal10102
#define DungeonRoomAnimateNearRaw D2CommonOrdinal10103
#define DungeonActSyncAnimFramesRaw D2CommonOrdinal10104
#define DungeonRoomRingBufferPushRaw D2CommonOrdinal10105
#define DungeonCalcScreenToTileRaw D2CommonOrdinal10106
#define D2CommonEnvScreenToTilePairRawRaw D2CommonOrdinal10108
#define DungeonCalcTileToScreenRaw D2CommonOrdinal10109
#define DungeonCalcSubtileToScreenRaw D2CommonOrdinal10110
#define DungeonCalcScaledSubtileToScreenRaw D2CommonOrdinal10111
#define EnvTileToSubtileRaw D2CommonOrdinal10112
#define DungeonCalcScreenToTileFloorRaw D2CommonOrdinal10113
#define DungeonCalcTileToScreenOffsetRaw D2CommonOrdinal10114
#define EnvComputeTileBoundsPairRaw D2CommonOrdinal10115
#define EnvComputeScreenOriginPairRaw D2CommonOrdinal10116
#define CollisnTestPointRaw D2CommonOrdinal10117
#define CollisnTestSizeRaw D2CommonOrdinal10118
#define CollisnTestAreaRaw D2CommonOrdinal10119
#define CollisnTestPatternRaw D2CommonOrdinal10120
#define CollisnTestPatternAnyRaw D2CommonOrdinal10121
#define CollisnClearPointRaw D2CommonOrdinal10122
#define CollisnClearSizeRaw D2CommonOrdinal10123
#define CollisnClearAreaRaw D2CommonOrdinal10124
#define CollisnClearPatternRaw D2CommonOrdinal10125
#define CollisnSetPointRaw D2CommonOrdinal10126
#define CollisnSetSizeRaw D2CommonOrdinal10127
#define CollisnSetAreaRaw D2CommonOrdinal10128
#define CollisnSetPatternRaw D2CommonOrdinal10129
#define CollisnMoveSizeRaw D2CommonOrdinal10130
#define CollisnMovePatternRaw D2CommonOrdinal10131
#define CollisnDualUpdateRaw D2CommonOrdinal10132
#define CollisnFindSpawnPointNearRaw D2CommonOrdinal10133
#define CollisnFindSpawnPointRadiusRaw D2CommonOrdinal10134
#define CollisnFindFreeAreaRaw D2CommonOrdinal10135
#define CollisnFindSpawnPointStepRaw D2CommonOrdinal10136
#define CollisnFindSpawnPointFieldRaw D2CommonOrdinal10137
#define PathNothingThirdRaw D2CommonOrdinal10138
#define PathNothingFourthRaw D2CommonOrdinal10139
#define PathGetWaypointSquareRaw D2CommonOrdinal10140
#define PathComputeRaw D2CommonOrdinal10141
#define PathReplaceCollisionMaskRaw D2CommonOrdinal10142
#define PathSetCollisionTrackingRaw D2CommonOrdinal10143
#define PathSetVelocityRaw D2CommonOrdinal10144
#define PathGetVelocityRaw D2CommonOrdinal10145
#define PathSetMaxVelocityRaw D2CommonOrdinal10146
#define PathGetMaxVelocityRaw D2CommonOrdinal10147
#define PathSetAccelRaw D2CommonOrdinal10148
#define PathGetAccelRaw D2CommonOrdinal10149
#define PathCreateRaw D2CommonOrdinal10150
#define PathClearStepsRaw D2CommonOrdinal10151
#define PathGetStepCountRaw D2CommonOrdinal10152
#define PathGetStepIndexRaw D2CommonOrdinal10153
#define PathFreePoolRaw D2CommonOrdinal10154
#define PathGetStepsRaw D2CommonOrdinal10155
#define PathGetFacingRaw D2CommonOrdinal10156
#define PathGetTargetFacingRaw D2CommonOrdinal10157
#define PathSetFacingSmoothedRaw D2CommonOrdinal10158
#define PathSetFacingImmediateRaw D2CommonOrdinal10159
#define PathGetGameXRaw D2CommonOrdinal10160
#define PathGetGameYRaw D2CommonOrdinal10161
#define PathGetScreenXRaw D2CommonOrdinal10162
#define PathGetScreenYRaw D2CommonOrdinal10163
#define PathGetRoomRaw D2CommonOrdinal10164
#define PathSetRoomRaw D2CommonOrdinal10165
#define PathGetPrevRoomRaw D2CommonOrdinal10166
#define PathClearPrevRoomRaw D2CommonOrdinal10167
#define PathSetTargetCoordRaw D2CommonOrdinal10168
#define PathGetTargetSnapshotRaw D2CommonOrdinal10169
#define PathTestLeftRoomRaw D2CommonOrdinal10170
#define PathSetLeftRoomRaw D2CommonOrdinal10171
#define PathTestCollisionTrackingRaw D2CommonOrdinal10172
#define PathGetTargetXRaw D2CommonOrdinal10173
#define PathGetTargetYRaw D2CommonOrdinal10174
#define PathGetStepXRaw D2CommonOrdinal10175
#define PathGetStepYRaw D2CommonOrdinal10176
#define PathSetTargetRaw D2CommonOrdinal10177
#define PathGetTargetRaw D2CommonOrdinal10178
#define PathGetCollisionMaskRaw D2CommonOrdinal10179
#define PathSetCollisionMaskRaw D2CommonOrdinal10180
#define PathSetCollisionTestMaskRaw D2CommonOrdinal10181
#define PathSetTypeRaw D2CommonOrdinal10182
#define PathRestoreTypeRaw D2CommonOrdinal10183
#define PathGetTypeRaw D2CommonOrdinal10184
#define PathSetDistMaxRaw D2CommonOrdinal10185
#define PathGetDistMaxRaw D2CommonOrdinal10186
#define PathSetSquareCountdownRaw D2CommonOrdinal10187
#define PathGetSquareCountdownRaw D2CommonOrdinal10188
#define PathSetSearchReachRaw D2CommonOrdinal10189
#define PathStepFacingRaw D2CommonOrdinal10190
#define PathGetRawXRaw D2CommonOrdinal10191
#define PathGetRawYRaw D2CommonOrdinal10192
#define PathSetRawXRaw D2CommonOrdinal10193
#define PathSetRawYRaw D2CommonOrdinal10194
#define PathGetSavedStepsRaw D2CommonOrdinal10195
#define PathGetSavedStepXRaw D2CommonOrdinal10196
#define PathGetSavedStepYRaw D2CommonOrdinal10197
#define PathGetLineOfSightRaw D2CommonOrdinal10198
#define PathGetCachedCollisionRaw D2CommonOrdinal10199
#define PathSetFacingFreeRaw D2CommonOrdinal10200
#define PathClearKeptTargetRaw D2CommonOrdinal10201
#define PathSetStopDistanceRaw D2CommonOrdinal10202
#define PathGetStopDistanceRaw D2CommonOrdinal10203
#define PathSetTargetOffsetRaw D2CommonOrdinal10204
#define PathSetMovingRaw D2CommonOrdinal10205
#define PathTestMovingRaw D2CommonOrdinal10206
#define PathGetCollisionPatternByUnitRaw D2CommonOrdinal10207
#define PathSetCollisionPatternByUnitRaw D2CommonOrdinal10208
#define PathUnitSetPeriodicRecalcRaw D2CommonOrdinal10209
#define PathUnitPeriodicRecalcRaw D2CommonOrdinal10210
#define PathResetCollisionPatternRaw D2CommonOrdinal10211
#define StepGetSquareDirectionRaw D2CommonOrdinal10212
#define PathTurnToSquareRaw D2CommonOrdinal10213
#define PathSetRecalcBudgetRaw D2CommonOrdinal10214
#define PathGetRecalcBudgetRaw D2CommonOrdinal10215
#define PathAddRecalcBudgetRaw D2CommonOrdinal10216
#define PathDistanceSquaredRaw D2CommonOrdinal10217
#define PathFreeIfSetRaw D2CommonOrdinal10218
#define PathSetCollisionByTypeRaw D2CommonOrdinal10219
#define PathClearCollisionByTypeRaw D2CommonOrdinal10220
#define PathGetEndXRaw D2CommonOrdinal10221
#define PathGetEndYRaw D2CommonOrdinal10222
#define StepUnitWalkRaw D2CommonOrdinal10223
#define StepUnitTestAtTargetRaw D2CommonOrdinal10224
#define PathClearIfExistsRaw D2CommonOrdinal10225
#define StepTeleportUnitRaw D2CommonOrdinal10226
#define StepTeleportUnitForceRecalcRaw D2CommonOrdinal10227
#define StepPlaceUnitRaw D2CommonOrdinal10228
#define StepMoveUnitRaw D2CommonOrdinal10229
#define StepSnapToSquareRaw D2CommonOrdinal10230
#define StepTestSquareCrossedRaw D2CommonOrdinal10231
#define StepRideHorseRaw D2CommonOrdinal10232
#define StepUnitRecalcPathRaw D2CommonOrdinal10233
#define PathTestHasMoreStepsRaw D2CommonOrdinal10234
#define PathNothingFirstRaw D2CommonOrdinal10235
#define PathNothingZeroRaw D2CommonOrdinal10236
#define INVENTORYCreateRaw D2CommonOrdinal10237
#define INVENTORYDestroyRaw D2CommonOrdinal10238
#define INVENTORYAddItemRaw D2CommonOrdinal10239
#define INVENTORYRemoveItemRaw D2CommonOrdinal10240
#define INVENTORYTestHasItemRaw D2CommonOrdinal10241
#define INVENTORYFindFreeSpaceRaw D2CommonOrdinal10242
#define INVENTORYPlaceItemRaw D2CommonOrdinal10243
#define INVENTORYTestPlaceAtRaw D2CommonOrdinal10244
#define INVENTORYTestSwapAtRaw D2CommonOrdinal10245
#define INVENTORYPlaceItemAtRaw D2CommonOrdinal10246
#define INVENTORYRemoveItemAtRaw D2CommonOrdinal10247
#define INVENTORYClearGridRaw D2CommonOrdinal10248
#define INVENTORYGetItemAtRaw D2CommonOrdinal10249
#define INVENTORYSetLocSlotRaw D2CommonOrdinal10250
#define INVENTORYClearLocSlotRaw D2CommonOrdinal10251
#define INVENTORYGetEquipFieldRaw D2CommonOrdinal10252
#define INVENTORYTestEquipCompatRaw D2CommonOrdinal10253
#define INVENTORYGetLocSlotRaw D2CommonOrdinal10254
#define INVENTORYFindEquippedMatchRaw D2CommonOrdinal10255
#define INVENTORYGetBodyLocItemRaw D2CommonOrdinal10256
#define INVENTORYFindSlotIndexRaw D2CommonOrdinal10257
#define INVENTORYSetCursorItemRaw D2CommonOrdinal10258
#define INVENTORYGetCursorItemRaw D2CommonOrdinal10259
#define INVENTORYFindGridStackRaw D2CommonOrdinal10260
#define INVENTORYFindEquippedStackRaw D2CommonOrdinal10261
#define INVENTORYFindGridBookRaw D2CommonOrdinal10262
#define INVENTORYPlaceBeltItemRaw D2CommonOrdinal10263
#define INVENTORYClearBeltSlotRaw D2CommonOrdinal10264
#define INVENTORYTestItemFitsRaw D2CommonOrdinal10265
#define INVENTORYFindBeltSlotRaw D2CommonOrdinal10266
#define INVENTORYAddBeltItemRaw D2CommonOrdinal10267
#define INVENTORYGetBeltSlotRaw D2CommonOrdinal10268
#define INVENTORYGetBeltSlotForRaw D2CommonOrdinal10269
#define INVENTORYFindShieldInHandsRaw D2CommonOrdinal10270
#define INVENTORYGetWeaponRaw D2CommonOrdinal10271
#define INVENTORYTestTorsoArmorWornRaw D2CommonOrdinal10272
#define INVENTORYTestSlotFitsRaw D2CommonOrdinal10273
#define INVENTORYGetCategoryListHeadRaw D2CommonOrdinal10274
#define INVENTORYGetCategoryListHeadAltRaw D2CommonOrdinal10275
#define INVENTORYClearCategoryListRaw D2CommonOrdinal10276
#define INVENTORYGetDeltaListHeadRaw D2CommonOrdinal10277
#define INVENTORYClearDeltaListRaw D2CommonOrdinal10278
#define INVENTORYAddDeltaNodeRaw D2CommonOrdinal10279
#define INVENTORYGetCategoryListCountRaw D2CommonOrdinal10280
#define INVENTORYFindGridItemByTypeRaw D2CommonOrdinal10281
#define INVENTORYFindEquippedByTypeRaw D2CommonOrdinal10282
#define INVENTORYFindEquippedByCodeRaw D2CommonOrdinal10283
#define INVENTORYCountEquippedSetItemsRaw D2CommonOrdinal10284
#define INVENTORYOfferAddDeltaRaw D2CommonOrdinal10285
#define INVENTORYOfferRemoveDeltaRaw D2CommonOrdinal10286
#define INVENTORYTestCanEquipSlotRaw D2CommonOrdinal10287
#define INVENTORYSetOwnerIdRaw D2CommonOrdinal10288
#define INVENTORYGetOwnerIdRaw D2CommonOrdinal10289
#define INVENTORYAppendTrackedNodeRaw D2CommonOrdinal10290
#define INVENTORYRemoveTrackedNodeRaw D2CommonOrdinal10291
#define INVENTORYGetTrackedListHeadRaw D2CommonOrdinal10292
#define INVENTORYGetTrackedListCountRaw D2CommonOrdinal10293
#define INVENTORYWriteSaveHeaderItemsRaw D2CommonOrdinal10294
#define INVENTORYTestBodyLocPlaceRaw D2CommonOrdinal10295
#define INVENTORYCountFreeCellsRaw D2CommonOrdinal10296
#define INVENTORYTestTradeSpaceRaw D2CommonOrdinal10297
#define INVENTORYNothingRaw D2CommonOrdinal10298
#define INVENTORYNodeGetNextRaw D2CommonOrdinal10299
#define INVENTORYNodeGetKeyARaw D2CommonOrdinal10300
#define INVENTORYNodeGetItemIdRaw D2CommonOrdinal10301
#define INVENTORYNodeGetCategoryRaw D2CommonOrdinal10302
#define INVENTORYNodeSetAcceptedIfWeaponRaw D2CommonOrdinal10303
#define INVENTORYNodeGetAcceptedRaw D2CommonOrdinal10304
#define INVENTORYListFindNodeRaw D2CommonOrdinal10305
#define INVENTORYNodeGetKeyBRaw D2CommonOrdinal10306
#define INVENTORYNodeGetDeltaItemIdRaw D2CommonOrdinal10307
#define INVENTORYNodeGetTrackedNextRaw D2CommonOrdinal10308
#define INVENTORYNodeGetTrackedKeyRaw D2CommonOrdinal10309
#define INVENTORYNodeGetTrackedDataRaw D2CommonOrdinal10310
#define INVENTORYNodeGetTrackedFlagRaw D2CommonOrdinal10311
#define UnitTestMonsterCombinedFlagRaw D2CommonOrdinal10312
#define UnitTestModeGroupRaw D2CommonOrdinal10313
#define UnitGetThreeIfInModeGroupRaw D2CommonOrdinal10314
#define UnitGetFirstSkillRaw D2CommonOrdinal10315
#define UnitGetLeftSkillRaw D2CommonOrdinal10316
#define UnitGetRightSkillRaw D2CommonOrdinal10317
#define UnitGetSkillThirdCachedRaw D2CommonOrdinal10318
#define UnitSetSkillThirdCachedRaw D2CommonOrdinal10319
#define UnitSetAnimRecordRaw D2CommonOrdinal10320
#define UnitGetXRaw D2CommonOrdinal10321
#define UnitGetXFixedRaw D2CommonOrdinal10322
#define UnitSetXRaw D2CommonOrdinal10323
#define UnitGetYRaw D2CommonOrdinal10324
#define UnitGetYFixedRaw D2CommonOrdinal10325
#define UnitSetYRaw D2CommonOrdinal10326
#define UnitGetPositionRaw D2CommonOrdinal10327
#define UnitGetScreenXRaw D2CommonOrdinal10328
#define UnitGetScreenYRaw D2CommonOrdinal10329
#define UnitGetScreenPositionRaw D2CommonOrdinal10330
#define UnitGetSizeXRaw D2CommonOrdinal10331
#define UnitGetSizeYRaw D2CommonOrdinal10332
#define UnitGetTypeFlagsRaw D2CommonOrdinal10333
#define UnitCalcGoldBankLimitRaw D2CommonOrdinal10334
#define UnitSetScreenXRaw D2CommonOrdinal10335
#define UnitSetScreenYRaw D2CommonOrdinal10336
#define UnitGetPathRoomRaw D2CommonOrdinal10337
#define UnitClearPathRoomRaw D2CommonOrdinal10338
#define UnitSetTargetRaw D2CommonOrdinal10339
#define UnitGetTargetTypeRaw D2CommonOrdinal10340
#define UnitGetTargetIdRaw D2CommonOrdinal10341
#define UnitSetTargetStrictRaw D2CommonOrdinal10342
#define UnitSetModeRaw D2CommonOrdinal10343
#define UnitInitModeAnimRaw D2CommonOrdinal10344
#define UnitInitPositionRaw D2CommonOrdinal10345
#define UnitSetCollisionRaw D2CommonOrdinal10346
#define UnitClearCollisionRaw D2CommonOrdinal10347
#define UnitGetObjectNameOffsetRaw D2CommonOrdinal10348
#define UnitGetLookupBytesRaw D2CommonOrdinal10349
#define UnitGetRoomChangedRaw D2CommonOrdinal10350
#define UnitSetRoomChangedRaw D2CommonOrdinal10351
#define UnitSetChangedRaw D2CommonOrdinal10352
#define UnitFindSkillByTypeRaw D2CommonOrdinal10353
#define UnitTestMonsterSoftRaw D2CommonOrdinal10354
#define UnitGetWeaponNumberRaw D2CommonOrdinal10355
#define UnitTestPositionClearRaw D2CommonOrdinal10356
#define UnitTestLineBlockedRaw D2CommonOrdinal10357
#define UnitTestLineBlockedIgnoringRaw D2CommonOrdinal10358
#define UnitTestLineBlockedToPointRaw D2CommonOrdinal10359
#define UnitGetStateByteRaw D2CommonOrdinal10360
#define UnitGetItemFlagsWordRaw D2CommonOrdinal10361
#define UnitGetItemCodeValueRaw D2CommonOrdinal10362
#define UnitCalcLifePercentRaw D2CommonOrdinal10363
#define UnitGetAnimModeRaw D2CommonOrdinal10364
#define UnitSetAnimModeRaw D2CommonOrdinal10365
#define UnitInitAnimStateRaw D2CommonOrdinal10366
#define UnitSetAnimSequencePosRaw D2CommonOrdinal10367
#define UnitStepAnimStateRaw D2CommonOrdinal10368
#define UnitStepAnimPosRaw D2CommonOrdinal10369
#define UnitStepAnimPosToRaw D2CommonOrdinal10370
#define UnitUpdateAnimRateRaw D2CommonOrdinal10371
#define UnitSetMissileAnimRateRaw D2CommonOrdinal10372
#define UnitTestAnimCompleteRaw D2CommonOrdinal10373
#define UnitGetAnimFrameAndCountRaw D2CommonOrdinal10374
#define UnitGetAnimPosAndLengthRaw D2CommonOrdinal10375
#define UnitSetAnimEventFlagByteRaw D2CommonOrdinal10376
#define UnitGetAnimFrameByteRaw D2CommonOrdinal10377
#define UnitTakeLightRaw D2CommonOrdinal10378
#define AddUnitToRoomRaw D2CommonOrdinal10379
#define UnitRoomAddToChangedListRaw D2CommonOrdinal10380
#define UnitRoomRemoveUnitRaw D2CommonOrdinal10381
#define UnitRoomRemoveFromChangedListRaw D2CommonOrdinal10382
#define UnitRoomSortByTileYRaw D2CommonOrdinal10383
#define UnitRoomTestUnitInRoomRaw D2CommonOrdinal10384
#define UnitRoomLeaveRaw D2CommonOrdinal10385
#define UnitRoomClearChangedListRaw D2CommonOrdinal10386
#define UnitIsDoorRaw D2CommonOrdinal10387
#define UnitTestObjectSubclassBitZeroRaw D2CommonOrdinal10388
#define UnitGetObjectClassInfoPtrRaw D2CommonOrdinal10389
#define UnitGetObjectShrineRaw D2CommonOrdinal10390
#define UnitSetObjectShrineRaw D2CommonOrdinal10391
#define UnitGetProximityMetricRaw D2CommonOrdinal10392
#define UnitUtilGetDistanceRaw D2CommonOrdinal10393
#define UnitCalcEdgeDistanceRaw D2CommonOrdinal10394
#define UnitUtilIsWithinRangeRaw D2CommonOrdinal10395
#define UnitFindsInitRaw D2CommonOrdinal10396
#define UnitFindsFreeArrayRaw D2CommonOrdinal10397
#define UnitFindsFindUnitsRaw D2CommonOrdinal10398
#define UnitFindsTestUnitRaw D2CommonOrdinal10399
#define UnitFindsSearchRoomRaw D2CommonOrdinal10400
#define UnitUtilFindOverlappingUnitRaw D2CommonOrdinal10401
#define UnitUtilFindUnitAtPointRaw D2CommonOrdinal10402
#define UnitFindsTestRoomsNearRaw D2CommonOrdinal10403
#define UnitGetInvRecordIndexRaw D2CommonOrdinal10404
#define UnitTestObjectHasCollisionRaw D2CommonOrdinal10405
#define UnitGetDistanceXRaw D2CommonOrdinal10406
#define UnitGetDistanceYRaw D2CommonOrdinal10407
#define UnitPathSetExtraRaw D2CommonOrdinal10408
#define UnitSyncPositionRaw D2CommonOrdinal10409
#define UnitSetLinkedUnitRaw D2CommonOrdinal10410
#define UnitSetLinkedUnitIdsRaw D2CommonOrdinal10411
#define UnitSetSecondLinkedUnitRaw D2CommonOrdinal10412
#define UnitSetPositionExtraRaw D2CommonOrdinal10413
#define UnitUtilSetTestCallbackRaw D2CommonOrdinal10414
#define UnitCreatePlrInfoRaw D2CommonOrdinal10415
#define UnitFreePlrInfoRaw D2CommonOrdinal10416
#define UnitSetPlayerNameRaw D2CommonOrdinal10417
#define UnitGetPlayerNameRaw D2CommonOrdinal10418
#define UnitGetPlrInfoRaw D2CommonOrdinal10419
#define UnitSetPlayerLevelBitsRaw D2CommonOrdinal10420
#define UnitGetPlayerLevelBitsRaw D2CommonOrdinal10421
#define UnitGetObjectFlagsRaw D2CommonOrdinal10422
#define UnitSetObjectFlagsRaw D2CommonOrdinal10423
#define UnitTestObjectFlagsRaw D2CommonOrdinal10424
#define UnitGetOverlayHeightClassRaw D2CommonOrdinal10425
#define UnitCalcArmorClassWithBonusRaw D2CommonOrdinal10426
#define UnitGetAttackerIndexedValueRaw D2CommonOrdinal10427
#define UnitGetActiveWeaponRaw D2CommonOrdinal10428
#define UnitGetWClassModeValueRaw D2CommonOrdinal10429
#define UnitAddAnimOverlayRaw D2CommonOrdinal10430
#define UnitGetCombinedStatDeltaRaw D2CommonOrdinal10431
#define UnitCalcGoldLimitRaw D2CommonOrdinal10432
#define UnitApplyPrimaryWeaponSwapRaw D2CommonOrdinal10433
#define UnitApplyEquipStatSwapRaw D2CommonOrdinal10434
#define UnitTestEquipSlotConflictRaw D2CommonOrdinal10435
#define UnitSyncPlayerRightSkillRaw D2CommonOrdinal10436
#define UnitSyncPlayerLeftSkillRaw D2CommonOrdinal10437
#define UnitGetPlayerRightSkillRaw D2CommonOrdinal10438
#define UnitGetPlayerLeftSkillRaw D2CommonOrdinal10439
#define UnitSetPlayerWeaponIdRaw D2CommonOrdinal10440
#define UnitGetPlayerWeaponIdRaw D2CommonOrdinal10441
#define UnitGetPathFlagByteRaw D2CommonOrdinal10442
#define UnitSetObjectLinksRaw D2CommonOrdinal10443
#define UnitGetObjectLinksRaw D2CommonOrdinal10444
#define UnitAllocAuxBlockRaw D2CommonOrdinal10445
#define UnitFreeAuxBlockRaw D2CommonOrdinal10446
#define StatsListSetValueARaw D2CommonOrdinal10447
#define StatsListAddValueRaw D2CommonOrdinal10448
#define StatsListSetValueBRaw D2CommonOrdinal10449
#define StatsListGetValueARaw D2CommonOrdinal10450
#define StatsContainerGetEntryRaw D2CommonOrdinal10451
#define StatsListResetRaw D2CommonOrdinal10452
#define StatsUnitFreeListsRaw D2CommonOrdinal10453
#define StatsAllocListRaw D2CommonOrdinal10454
#define StatsGetListSourceTypeRaw D2CommonOrdinal10455
#define StatsGetListSourceIdRaw D2CommonOrdinal10456
#define StatsGetListEndFrameRaw D2CommonOrdinal10457
#define StatsUnitUnlinkListRaw D2CommonOrdinal10458
#define StatsUnitLinkListRaw D2CommonOrdinal10459
#define StatsSetListEndFrameRaw D2CommonOrdinal10460
#define StatsSetListRemoveCallbackRaw D2CommonOrdinal10461
#define StatsSetListStateRaw D2CommonOrdinal10462
#define StatsGetListStateRaw D2CommonOrdinal10463
#define StatsFindListByStateRaw D2CommonOrdinal10464
#define StatsFindListByMaskRaw D2CommonOrdinal10465
#define StatsListFreeRaw D2CommonOrdinal10466
#define StatsUnitSetActiveStateBitRaw D2CommonOrdinal10467
#define StatsGetStateRaw D2CommonOrdinal10468
#define StatsUnitSetActiveStateValueRaw D2CommonOrdinal10469
#define StatsUnitTestActiveStateBitRaw D2CommonOrdinal10470
#define StatsUnitTestAnyActiveStateRaw D2CommonOrdinal10471
#define StatsUnitClearActiveStatesRaw D2CommonOrdinal10472
#define StatsUnitCommitPendingFlagsRaw D2CommonOrdinal10473
#define StatsUnitGetPendingFlagsRaw D2CommonOrdinal10474
#define StatsGetFiveRaw D2CommonOrdinal10475
#define StatsTestStateInOverlayGroupRaw D2CommonOrdinal10476
#define StatsTestStateSharedListRaw D2CommonOrdinal10477
#define StatsTestStateSharedListBaseRaw D2CommonOrdinal10478
#define StatsTestStateStoresStatRaw D2CommonOrdinal10479
#define StatsUnitTestHasActionRaw D2CommonOrdinal10480
#define StatsUnitTestOverlayGroupRaw D2CommonOrdinal10481
#define StatsTestStatePassesOnRaw D2CommonOrdinal10482
#define StatsTestStateSendsValueRaw D2CommonOrdinal10483
#define StatsTestStateSendsTwoValuesRaw D2CommonOrdinal10484
#define StatsTestStateSetAllRaw D2CommonOrdinal10485
#define StatsTestStateSetNoneARaw D2CommonOrdinal10486
#define StatsTestStateSetNoneBRaw D2CommonOrdinal10487
#define StatsUnitGetZeroRaw D2CommonOrdinal10488
#define StatsUnitClearFieldEcRaw D2CommonOrdinal10489
#define StatsUnitCallChangedRaw D2CommonOrdinal10490
#define StatsUnitCallChangedAllRaw D2CommonOrdinal10491
#define StatsUnitClampToMaxRaw D2CommonOrdinal10492
#define StatsUnitFreeStateListsRaw D2CommonOrdinal10493
#define StatsUnitExpireListsRaw D2CommonOrdinal10494
#define StatsUnitSetValueRaw D2CommonOrdinal10495
#define StatsUnitAddValueRaw D2CommonOrdinal10496
#define StatsUnitGetValueRaw D2CommonOrdinal10497
#define StatsGetTotalValueRaw D2CommonOrdinal10498
#define StatsUnitGetBaseValueRaw D2CommonOrdinal10499
#define StatsUnitGetBonusValueRaw D2CommonOrdinal10500
#define StatsUnitApplyDyeRaw D2CommonOrdinal10501
#define StatsUnitRemoveDyeRaw D2CommonOrdinal10502
#define StatsUnitRebuildExportRaw D2CommonOrdinal10503
#define StatsUnitAllocStatsRaw D2CommonOrdinal10504
#define StatsUnitFreeStatsRaw D2CommonOrdinal10505
#define StatsSetListEndFrameSecondRaw D2CommonOrdinal10506
#define StatsGetGlobalListEndFrameRaw D2CommonOrdinal10507
#define StatsTestHasOverlayRaw D2CommonOrdinal10508
#define StatsListSetValuePackedRaw D2CommonOrdinal10509
#define StatsListGetValueBRaw D2CommonOrdinal10510
#define StatsUnitClearHasOverlayRaw D2CommonOrdinal10511
#define StatsUnitSetHasOverlayRaw D2CommonOrdinal10512
#define StatsTestModifyingRaw D2CommonOrdinal10513
#define StatsUnitTestLightColorRaw D2CommonOrdinal10514
#define StatsUnitTestToHitRaisedRaw D2CommonOrdinal10515
#define StatsUnitTestDamageRaisedRaw D2CommonOrdinal10516
#define StatsUnitTestArmorClassRaisedRaw D2CommonOrdinal10517
#define StatsUnitTestFireResistRaisedRaw D2CommonOrdinal10518
#define StatsUnitTestColdResistRaisedRaw D2CommonOrdinal10519
#define StatsUnitTestLightResistRaisedRaw D2CommonOrdinal10520
#define StatsUnitTestPoisonResistRaisedRaw D2CommonOrdinal10521
#define StatsUnitTestToHitLoweredRaw D2CommonOrdinal10522
#define StatsUnitTestDamageLoweredRaw D2CommonOrdinal10523
#define StatsUnitTestArmorClassLoweredRaw D2CommonOrdinal10524
#define StatsUnitTestFireResistLoweredRaw D2CommonOrdinal10525
#define StatsUnitTestColdResistLoweredRaw D2CommonOrdinal10526
#define StatsUnitTestLightResistLoweredRaw D2CommonOrdinal10527
#define StatsUnitTestPoisonResistLoweredRaw D2CommonOrdinal10528
#define StatsUnitTestMatchStateRaw D2CommonOrdinal10529
#define StatsUnitTestOwnedStateRaw D2CommonOrdinal10530
#define StatsTestStateOwnedRaw D2CommonOrdinal10531
#define StatsUnitTestStateKeptRaw D2CommonOrdinal10532
#define StatsUnitTestStateGroupARaw D2CommonOrdinal10533
#define StatsTestStateGroupARaw D2CommonOrdinal10534
#define StatsUnitTestStateGroupBRaw D2CommonOrdinal10535
#define StatsTestStateGroupBRaw D2CommonOrdinal10536
#define StatsUnitTestRegenBaseOnlyRaw D2CommonOrdinal10537
#define StatsUnitTestStateGroupCRaw D2CommonOrdinal10538
#define StatsUnitTestNoColorsRaw D2CommonOrdinal10539
#define StatsUnitGetAlignmentRaw D2CommonOrdinal10540
#define StatsUnitsTestSameAlignmentRaw D2CommonOrdinal10541
#define StatsUnitCalcMaxHpRaw D2CommonOrdinal10542
#define StatsUnitCalcMaxManaRaw D2CommonOrdinal10543
#define StatsUnitCalcMaxStaminaRaw D2CommonOrdinal10544
#define StatsUnitCalcMaxDurabilityRaw D2CommonOrdinal10545
#define StatsUnitCalcMaxDamageRaw D2CommonOrdinal10546
#define StatsUnitCalcMinDamageRaw D2CommonOrdinal10547
#define StatsUnitCalcArmorClassRaw D2CommonOrdinal10548
#define SkillGetClassRaw D2CommonOrdinal10549
#define DataTablesGetItemTypeStatsByIndexRaw D2CommonOrdinal10550
#define DataTablesGetItemTypeStatsTblDescRaw D2CommonOrdinal10551
#define INVENTORYCheckDebugRaw D2CommonOrdinal10552
#define DataTblsFreeAllRaw D2CommonOrdinal10553
#define DataTblsLoadAllRaw D2CommonOrdinal10554
#define DataTblsLoadExcelFileRaw D2CommonOrdinal10555
#define DataTblsAllocAndTokenizeRaw D2CommonOrdinal10556
#define DataTblsFreeBlockRaw D2CommonOrdinal10557
#define DataTblsNothingRaw D2CommonOrdinal10558
#define DataTblsGetCharStatsRaw D2CommonOrdinal10559
#define MonsterTblsGetStatsRaw D2CommonOrdinal10560
#define MissileTblsGetMissileRaw D2CommonOrdinal10561
#define MissileTblsGetVelRaw D2CommonOrdinal10562
#define OverlayTblsGetOverlayRaw D2CommonOrdinal10563
#define MonsterTblsGetRunRaw D2CommonOrdinal10564
#define DataTblsGetCharStatsTxtRaw D2CommonOrdinal10565
#define DataTblsGetSkillRaw D2CommonOrdinal10566
#define DataTblsGetSkillCountRaw D2CommonOrdinal10567
#define ArenaGetZeroRaw D2CommonOrdinal10568
#define ItemTblsGetItemStatsDescRaw D2CommonOrdinal10569
#define ItemTblsGetItemStatsRaw D2CommonOrdinal10570
#define ItemTblsFindItemByCodeRaw D2CommonOrdinal10571
#define ItemTblsFindItemIndexByCodeRaw D2CommonOrdinal10572
#define ItemTblsGetMagicAffixDescRaw D2CommonOrdinal10573
#define ItemTblsGetMagicAffixRaw D2CommonOrdinal10574
#define ItemTblsGetRareAffixDescRaw D2CommonOrdinal10575
#define ItemTblsGetRareAffixRaw D2CommonOrdinal10576
#define ItemTblsGetUniqueItemDescRaw D2CommonOrdinal10577
#define ItemTblsGetUniqueItemRaw D2CommonOrdinal10578
#define ItemTblsGetSetItemDescRaw D2CommonOrdinal10579
#define ItemTblsGetSetItemRaw D2CommonOrdinal10580
#define ItemTblsGetQualityItemDescRaw D2CommonOrdinal10581
#define ItemTblsGetQualityItemRaw D2CommonOrdinal10582
#define ItemTblsGetLowQualityItemDescRaw D2CommonOrdinal10583
#define ItemTblsGetLowQualityItemRaw D2CommonOrdinal10584
#define ItemTblsGetGemDescRaw D2CommonOrdinal10585
#define ItemTblsGetGemRaw D2CommonOrdinal10586
#define ItemTblsGetBookDescRaw D2CommonOrdinal10587
#define ItemTblsGetBookRaw D2CommonOrdinal10588
#define ItemTblsGetItemRatioDescRaw D2CommonOrdinal10589
#define ItemTblsGetItemRatioRaw D2CommonOrdinal10590
#define ObjTblsGetShrineRaw D2CommonOrdinal10591
#define ObjTblsGetShrineCountRaw D2CommonOrdinal10592
#define ObjTblsGetObjectRaw D2CommonOrdinal10593
#define ObjTblsGetObjGroupRaw D2CommonOrdinal10594
#define DataTblsGetExperienceRaw D2CommonOrdinal10595
#define DataTblsGetMaxLevelRaw D2CommonOrdinal10596
#define DataTblsGetLevelFromExperienceRaw D2CommonOrdinal10597
#define LvlTblsGetLevelDataRaw D2CommonOrdinal10598
#define LvlTblsGetRainRaw D2CommonOrdinal10599
#define LvlTblsGetMudRaw D2CommonOrdinal10600
#define LvlTblsGetNoPerRaw D2CommonOrdinal10601
#define InvTblsGetInvRectRaw D2CommonOrdinal10602
#define InvTblsGetGridRaw D2CommonOrdinal10603
#define InvTblsGetBodyLocRaw D2CommonOrdinal10604
#define BeltTblsGetBeltRaw D2CommonOrdinal10605
#define BeltTblsGetBoxRaw D2CommonOrdinal10606
#define AnimTblsSetUnitAnimSpeedRaw D2CommonOrdinal10607
#define AnimTblsGetAnimInfoRaw D2CommonOrdinal10608
#define MonsterTblsSetVelocityRaw D2CommonOrdinal10609
#define TokTblsGetPlayerDescRaw D2CommonOrdinal10610
#define TokTblsGetMonsterDescRaw D2CommonOrdinal10611
#define TokTblsGetObjectDescRaw D2CommonOrdinal10612
#define TokTblsGetPlayerTokenRaw D2CommonOrdinal10613
#define TokTblsGetMonsterTokenRaw D2CommonOrdinal10614
#define TokTblsGetObjectTokenRaw D2CommonOrdinal10615
#define TokTblsGetComponentRaw D2CommonOrdinal10616
#define TokTblsGetArmorRaw D2CommonOrdinal10617
#define MonsterTblsGetRandomUniqueTitleRaw D2CommonOrdinal10618
#define MonsterTblsGetRandomUniquePrefixRaw D2CommonOrdinal10619
#define MonsterTblsRollUniqueSuffixRaw D2CommonOrdinal10620
#define MonsterTblsRollUniqueAppellationRaw D2CommonOrdinal10621
#define MonsterTblsGetTreasureClassDescRaw D2CommonOrdinal10622
#define MonsterTblsGetTreasureClassRaw D2CommonOrdinal10623
#define MonsterTblsGetMonItemPercentDescRaw D2CommonOrdinal10624
#define MonsterTblsGetMonItemPercentRaw D2CommonOrdinal10625
#define ArenaGetCharTemplateCountRaw D2CommonOrdinal10626
#define ArenaGetCharTemplateRaw D2CommonOrdinal10627
#define ArenaGetCharTemplateClassRaw D2CommonOrdinal10628
#define TransformTblsWarnStubRaw D2CommonOrdinal10629
#define MonsterTblsGetSuperUniqueRaw D2CommonOrdinal10630
#define MonsterTblsTestSecondIsSelRaw D2CommonOrdinal10631
#define MonsterTblsTestNeverSelRaw D2CommonOrdinal10632
#define ItemTblsGetGambleItemsRaw D2CommonOrdinal10633
#define OverlayTblsGetFramesRaw D2CommonOrdinal10634
#define OverlayTblsGetPreDrawRaw D2CommonOrdinal10635
#define OverlayTblsGetXoffsetRaw D2CommonOrdinal10636
#define OverlayTblsGetYoffsetRaw D2CommonOrdinal10637
#define OverlayTblsGetTransRaw D2CommonOrdinal10638
#define OverlayTblsGetLightRaw D2CommonOrdinal10639
#define OverlayTblsGet1ofNRaw D2CommonOrdinal10640
#define OverlayTblsGetDirRaw D2CommonOrdinal10641
#define OverlayTblsGetAnimSequenceRaw D2CommonOrdinal10642
#define SequenceGetLengthFixedRaw D2CommonOrdinal10643
#define SequenceGetFrameCountRaw D2CommonOrdinal10644
#define TokTblsGetFrameDataRaw D2CommonOrdinal10645
#define TokTblsGetFrameClassRaw D2CommonOrdinal10646
#define ITEMSCreateItemDataRaw D2CommonOrdinal10647
#define ITEMSFreeItemDataRaw D2CommonOrdinal10648
#define ITEMSGetCategoryRaw D2CommonOrdinal10649
#define ITEMSSetCategoryRaw D2CommonOrdinal10650
#define ITEMSGetItemSeedRaw D2CommonOrdinal10651
#define ITEMSAdvanceItemSeedRaw D2CommonOrdinal10652
#define ITEMSGetItemSeedValueRaw D2CommonOrdinal10653
#define ITEMSSetItemSeedValueRaw D2CommonOrdinal10654
#define ITEMSDataGetModTypeRaw D2CommonOrdinal10655
#define ITEMSDataSetModTypeRaw D2CommonOrdinal10656
#define ITEMSDataGetMagicPrefixAtRaw D2CommonOrdinal10657
#define ITEMSDataSetMagicPrefixAtRaw D2CommonOrdinal10658
#define ITEMSDataGetMagicSuffixAtRaw D2CommonOrdinal10659
#define ITEMSDataSetMagicSuffixAtRaw D2CommonOrdinal10660
#define ITEMSDataGetRarePrefixRaw D2CommonOrdinal10661
#define ITEMSDataSetRarePrefixRaw D2CommonOrdinal10662
#define ITEMSDataGetRareSuffixRaw D2CommonOrdinal10663
#define ITEMSDataSetRareSuffixRaw D2CommonOrdinal10664
#define ITEMSDataTestFlagsDebugRaw D2CommonOrdinal10665
#define ITEMSDataSetFlagsRaw D2CommonOrdinal10666
#define ITEMSDataGetFlagsRaw D2CommonOrdinal10667
#define ITEMSDataTestCmdFlagsRaw D2CommonOrdinal10668
#define ITEMSDataSetCmdFlagsRaw D2CommonOrdinal10669
#define ITEMSDataGetCmdFlagsRaw D2CommonOrdinal10670
#define ITEMSDataSetMagicPrefixRaw D2CommonOrdinal10671
#define ITEMSDataGetMagicPrefixRaw D2CommonOrdinal10672
#define ITEMSDataSetMagicSuffixRaw D2CommonOrdinal10673
#define ITEMSDataGetMagicSuffixRaw D2CommonOrdinal10674
#define ITEMSGetLevelIdRaw D2CommonOrdinal10675
#define ITEMSSetLevelIdRaw D2CommonOrdinal10676
#define ITEMSDataGetPageRaw D2CommonOrdinal10677
#define ITEMSDataSetPageRaw D2CommonOrdinal10678
#define ITEMSDataGetSwapPageRaw D2CommonOrdinal10679
#define ITEMSDataSetSwapPageRaw D2CommonOrdinal10680
#define ITEMSGetNameBufferRaw D2CommonOrdinal10681
#define ITEMSSetNameBufferRaw D2CommonOrdinal10682
#define ITEMSDataGetEarLevelRaw D2CommonOrdinal10683
#define ITEMSDataSetEarLevelRaw D2CommonOrdinal10684
#define ITEMSDataGetGfxIndexRaw D2CommonOrdinal10685
#define ITEMSDataSetGfxIndexRaw D2CommonOrdinal10686
#define INVENTORYClearGridLocationSafeRaw D2CommonOrdinal10687
#define ITEMMODSCalcEtherealModsRaw D2CommonOrdinal10688
#define ITEMSDataGetUniqueOrSetRowRaw D2CommonOrdinal10689
#define ITEMSDataSetUniqueOrSetRowRaw D2CommonOrdinal10690
#define ITEMSDataSetOwnerIdRaw D2CommonOrdinal10691
#define ITEMSDataGetOwnerIdRaw D2CommonOrdinal10692
#define ITEMSAutoStacksRaw D2CommonOrdinal10693
#define ITEMSAutoStacksByIndexRaw D2CommonOrdinal10694
#define ITEMSTestHasBodyLocRaw D2CommonOrdinal10695
#define ITEMSCalculateRuneItemModsRaw D2CommonOrdinal10696
#define ITEMSCurGemSocketsRaw D2CommonOrdinal10697
#define ITEMSGemApplyTypeRaw D2CommonOrdinal10698
#define ITEMSGetZeroBRaw D2CommonOrdinal10699
#define ITEMSGetConstantFiveRaw D2CommonOrdinal10700
#define ITEMSTestSellableRaw D2CommonOrdinal10701
#define ITEMSGetTypeWClassRaw D2CommonOrdinal10702
#define ITEMSGetTypeTwoHandedWClassRaw D2CommonOrdinal10703
#define ITEMSGetTypeCodeRaw D2CommonOrdinal10704
#define ITEMSGetTypeAlternateGfxOrCodeRaw D2CommonOrdinal10705
#define ITEMSGetTypeComponentRaw D2CommonOrdinal10706
#define ITEMSGetTypeInvWidthHeightRaw D2CommonOrdinal10707
#define ITEMSGetTypeBodyLocsRaw D2CommonOrdinal10708
#define ITEMSGetTypeDebugRaw D2CommonOrdinal10709
#define ITEMSGetTypeNoCheckRaw D2CommonOrdinal10710
#define ITEMSGetTypeLevelRaw D2CommonOrdinal10711
#define ITEMSMaskFlagsRaw D2CommonOrdinal10712
#define ITEMSSetOrClearFlagsRaw D2CommonOrdinal10713
#define ITEMSTestFitsInventorySpaceRaw D2CommonOrdinal10714
#define ITEMSGetRequiredLevelRaw D2CommonOrdinal10715
#define ITEMSTestTypeBodyLocEqualRaw D2CommonOrdinal10716
#define ITEMSGetTypeThrowableRaw D2CommonOrdinal10717
#define ITEMSGetTypeMissileTypeRaw D2CommonOrdinal10718
#define ITEMSGetTypeRangeAdderRaw D2CommonOrdinal10719
#define ITEMSGetTypeThrowableNoCheckRaw D2CommonOrdinal10720
#define ITEMSTestTypeWClassEqualNoCheckRaw D2CommonOrdinal10721
#define ITEMSTestTypeWClassEqualRaw D2CommonOrdinal10722
#define ITEMSGemApplyTypeByIndexRaw D2CommonOrdinal10723
#define ITEMSGetIndexInSetRaw D2CommonOrdinal10724
#define ITEMSGetTypeTwoHandedRaw D2CommonOrdinal10725
#define ITEMSGetTypeTwoHandedNoCheckRaw D2CommonOrdinal10726
#define ITEMSGetTypeStackableRaw D2CommonOrdinal10727
#define ITEMSGetTypeBeltRaw D2CommonOrdinal10728
#define ITEMSTestTypeGroupMatchRaw D2CommonOrdinal10729
#define ITEMSTestAutobeltOrFitsRaw D2CommonOrdinal10730
#define ITEMSGetTypeUseableRaw D2CommonOrdinal10731
#define ITEMSGetTypeUniqueRaw D2CommonOrdinal10732
#define ITEMSGetTypeQuestRaw D2CommonOrdinal10733
#define ITEMSTestTypeSellableNoCheckRaw D2CommonOrdinal10734
#define ITEMSGetPriceRaw D2CommonOrdinal10735
#define ITEMSCountUnidentifiedRaw D2CommonOrdinal10736
#define ITEMSTestRepairableRaw D2CommonOrdinal10737
#define ITEMSTestTypeIdentifiableRaw D2CommonOrdinal10738
#define ITEMSGetTranslateTblFirstRaw D2CommonOrdinal10739
#define ITEMSGetTypeMaxStackNoCheckRaw D2CommonOrdinal10740
#define ITEMSGetTypeMaxStackRaw D2CommonOrdinal10741
#define ITEMSGetTypeMinStackNoCheckRaw D2CommonOrdinal10742
#define ITEMSGetTypeMinStackRaw D2CommonOrdinal10743
#define ITEMSTestTypeBitfieldFourthBitRaw D2CommonOrdinal10744
#define ITEMSTestTypeBitfieldThirdBitRaw D2CommonOrdinal10745
#define ITEMSTestTypeBitfieldSecondBitRaw D2CommonOrdinal10746
#define ITEMSTestTypeBitfieldFirstBitRaw D2CommonOrdinal10747
#define ITEMSGetSpellIconRaw D2CommonOrdinal10748
#define ITEMSGetTypeDurWarningRaw D2CommonOrdinal10749
#define ITEMSGetTypeQntWarningRaw D2CommonOrdinal10750
#define ITEMSGetTypeStrBonusRaw D2CommonOrdinal10751
#define ITEMSGetTypeDexBonusRaw D2CommonOrdinal10752
#define ITEMSGetTypeHasInvNoCheckRaw D2CommonOrdinal10753
#define ITEMSGetTypeHasInvRaw D2CommonOrdinal10754
#define ITEMSTestTypeHasDurabilityRaw D2CommonOrdinal10755
#define ITEMSTestKeepsRolledQualityRaw D2CommonOrdinal10756
#define ITEMSGetTypeGemSocketsNoCheckRaw D2CommonOrdinal10757
#define ITEMSGetTypeGemSocketsRaw D2CommonOrdinal10758
#define ITEMSGetWClassIndexRaw D2CommonOrdinal10759
#define ITEMSTestTypeTransmogrifyNoCheckRaw D2CommonOrdinal10760
#define ITEMSTestTypeTransmogrifyRaw D2CommonOrdinal10761
#define ITEMSTestModTypeMagicOrAboveRaw D2CommonOrdinal10762
#define ITEMSGetTypeHitClassRaw D2CommonOrdinal10763
#define ITEMSTestOneOrTwoHandedRaw D2CommonOrdinal10764
#define ITEMSGetColorTransformRaw D2CommonOrdinal10765
#define ITEMSTestModifiableRaw D2CommonOrdinal10766
#define ITEMSGetItemSkillAndLevelAndChanceRaw D2CommonOrdinal10767
#define ITEMSTestCanStackRaw D2CommonOrdinal10768
#define ITEMSValidateQuantityRaw D2CommonOrdinal10769
#define ITEMSTestSetCompleteRaw D2CommonOrdinal10770
#define ITEMSTestEffectsActiveRaw D2CommonOrdinal10771
#define ITEMSScaleValueByPlayerClassRaw D2CommonOrdinal10772
#define ITEMSScaleValueByPlayerClassAltRaw D2CommonOrdinal10773
#define LoggingUnpackDwordRaw D2CommonOrdinal10774
#define ITEMSDataGetPreviousPageRaw D2CommonOrdinal10775
#define ITEMSDataSetPreviousPageRaw D2CommonOrdinal10776
#define ITEMSModsApplyRaw D2CommonOrdinal10777
#define ITEMSModsApplySetPropertiesRaw D2CommonOrdinal10778
#define ITEMSModsGetStatIdRaw D2CommonOrdinal10779
#define ITEMSModsTestMagicFitsRaw D2CommonOrdinal10780
#define ITEMSModsTestRareFitsRaw D2CommonOrdinal10781
#define ITEMSModsTestQualityFitsRaw D2CommonOrdinal10782
#define ITEMSRollElixirKindRaw D2CommonOrdinal10783
#define ITEMSAddRandomSkillStatsByTypeRaw D2CommonOrdinal10784
#define COMPOSITGetCofNameRaw D2CommonOrdinal10785
#define COMPOSITGetCofNameForUnitRaw D2CommonOrdinal10786
#define COMPOSITGetWeaponClassIndexRaw D2CommonOrdinal10787
#define COMPOSITGetWeaponClassRaw D2CommonOrdinal10788
#define COMPOSITGetUnitWeaponClassRaw D2CommonOrdinal10789
#define COMPOSITTestSlotMemberRaw D2CommonOrdinal10790
#define COMPOSITIsRangedAttackRaw D2CommonOrdinal10791
#define COMPOSITGetComponentByteRaw D2CommonOrdinal10792
#define ChatNodeNewRaw D2CommonOrdinal10793
#define ChatNodeFreeRaw D2CommonOrdinal10794
#define ChatNodeGetDurationRaw D2CommonOrdinal10795
#define ChatNodeGetEndFrameRaw D2CommonOrdinal10796
#define ChatNodeCopyStringRaw D2CommonOrdinal10797
#define ChatNodeGetTextBoxRaw D2CommonOrdinal10798
#define ChatNodeSetTextBoxRaw D2CommonOrdinal10799
#define ChatNodeGetMessageByteRaw D2CommonOrdinal10800
#define WaypointSetChatNodeMessageByteRaw D2CommonOrdinal10801
#define TextListNewRaw D2CommonOrdinal10802
#define TextListFreeRaw D2CommonOrdinal10803
#define TextListInsertRaw D2CommonOrdinal10804
#define TextListRemoveByIdRaw D2CommonOrdinal10805
#define TextListCountMenuLinesRaw D2CommonOrdinal10806
#define TextListFindMenuLineIdRaw D2CommonOrdinal10807
#define TextListFindOpeningTextIdRaw D2CommonOrdinal10808
#define TextListFindFallbackTextIdRaw D2CommonOrdinal10809
#define TextListPackRaw D2CommonOrdinal10810
#define TextListUnpackRaw D2CommonOrdinal10811
#define TextListSortRaw D2CommonOrdinal10812
#define SeedInitRaw D2CommonOrdinal10813
#define SeedSetRaw D2CommonOrdinal10814
#define SeedGetLowRaw D2CommonOrdinal10815
#define SeedGetHighRaw D2CommonOrdinal10816
#define SeedNothingRaw D2CommonOrdinal10817
#define SeedRandRaw D2CommonOrdinal10819
#define SeedBetweenRaw D2CommonOrdinal10820
#define SeedInventRaw D2CommonOrdinal10821
#define SeedSetStateRaw D2CommonOrdinal10822
#define SeedGetStateRaw D2CommonOrdinal10823
#define EnvTickRaw D2CommonOrdinal10824
#define EnvGetSunRaw D2CommonOrdinal10825
#define EnvGetIntensityRaw D2CommonOrdinal10826
#define EnvGetColorRaw D2CommonOrdinal10827
#define EnvGetZeroFieldRaw D2CommonOrdinal10828
#define EnvNextCycleRaw D2CommonOrdinal10829
#define EnvGetCycleRaw D2CommonOrdinal10830
#define EnvGetStateRaw D2CommonOrdinal10831
#define EnvSetCycleRaw D2CommonOrdinal10832
#define EnvGetCycleValueRaw D2CommonOrdinal10833
#define EnvGetCycleTimeRaw D2CommonOrdinal10834
#define EnvNextCycleTimeRaw D2CommonOrdinal10835
#define EnvSetAltCycleRaw D2CommonOrdinal10836
#define EnvSetUsualCycleRaw D2CommonOrdinal10837
#define SkillsLookupKeyAFromKeyBRaw D2CommonOrdinal10838
#define SkillsLookupKeyBFromKeyARaw D2CommonOrdinal10839
#define SkillsUpdatePassiveRaw D2CommonOrdinal10840
#define SkillsRefreshPassivesRaw D2CommonOrdinal10841
#define SkillsGetNodeModeIfAnyRaw D2CommonOrdinal10842
#define SkillsGetNodeShiverRaw D2CommonOrdinal10843
#define SkillsGetNodeRangeRaw D2CommonOrdinal10844
#define SkillsAllocNodeRaw D2CommonOrdinal10845
#define SkillsRebuildCachesRaw D2CommonOrdinal10846
#define SkillsNodeGetNextRaw D2CommonOrdinal10847
#define SkillsHeadGetFirstRaw D2CommonOrdinal10848
#define SkillsFindByKeyRaw D2CommonOrdinal10849
#define SkillsDecrementSkillRaw D2CommonOrdinal10850
#define SkillsAddSkillRaw D2CommonOrdinal10851
#define SkillsSetSkillLevelRaw D2CommonOrdinal10852
#define SkillsExchangeSelectedRaw D2CommonOrdinal10853
#define SkillsGetSelectedUnsafeRaw D2CommonOrdinal10854
#define SkillsFreeListRaw D2CommonOrdinal10855
#define SkillsCacheLeftSkillRaw D2CommonOrdinal10856
#define SkillsCacheRightSkillRaw D2CommonOrdinal10857
#define SkillsGetNodeTypeRaw D2CommonOrdinal10858
#define SkillsTestUsableRaw D2CommonOrdinal10859
#define SkillsGetNodeSlotRaw D2CommonOrdinal10860
#define SkillsGetNodeTypeRecordRaw D2CommonOrdinal10861
#define SkillsGetComboFlagsRaw D2CommonOrdinal10862
#define SkillsCalcNodeLevelRaw D2CommonOrdinal10863
#define SkillsGetNodeScratchARaw D2CommonOrdinal10864
#define SkillsSetNodeScratchARaw D2CommonOrdinal10865
#define SkillsGetNodeScratchBRaw D2CommonOrdinal10866
#define SkillsSetNodeScratchBRaw D2CommonOrdinal10867
#define SkillsResetNodeRaw D2CommonOrdinal10868
#define SkillsSetNodeModeRaw D2CommonOrdinal10869
#define SkillsGetNodeModeRaw D2CommonOrdinal10870
#define SkillsGetNodeScratchCRaw D2CommonOrdinal10871
#define SkillsGetNodeScratchDRaw D2CommonOrdinal10872
#define SkillsGetNodeScratchERaw D2CommonOrdinal10873
#define SkillsGetNodeScratchFRaw D2CommonOrdinal10874
#define SkillsSetNodeScratchCRaw D2CommonOrdinal10875
#define SkillsSetNodeScratchDRaw D2CommonOrdinal10876
#define SkillsSetNodeScratchERaw D2CommonOrdinal10877
#define SkillsSetNodeScratchFRaw D2CommonOrdinal10878
#define SkillsSetNodeFlagsRaw D2CommonOrdinal10879
#define SkillsGetNodeFlagsRaw D2CommonOrdinal10880
#define SkillsGetTypeReqLevelRaw D2CommonOrdinal10881
#define SkillsCalcReqLevelRaw D2CommonOrdinal10882
#define SkillsTestPrerequisitesRaw D2CommonOrdinal10883
#define SkillsTestStatRequirementsRaw D2CommonOrdinal10884
#define SkillsGetTypeParamOneRaw D2CommonOrdinal10885
#define SkillsGetTypeParamTwoRaw D2CommonOrdinal10886
#define SkillsGetTypeParamThreeRaw D2CommonOrdinal10887
#define SkillsGetTypeParamFourRaw D2CommonOrdinal10888
#define SkillsGetTypeParamFiveRaw D2CommonOrdinal10889
#define SkillsGetTypeParamSixRaw D2CommonOrdinal10890
#define SkillsCalcParamOneByLevelRaw D2CommonOrdinal10891
#define SkillsCalcParamThreeByLevelRaw D2CommonOrdinal10892
#define SkillsCalcParamFiveByLevelRaw D2CommonOrdinal10893
#define SkillsCalcToHitByLevelRaw D2CommonOrdinal10894
#define SkillsSumNodeBonusRaw D2CommonOrdinal10895
#define SkillsCalcManaCostRaw D2CommonOrdinal10896
#define SkillsCalcValueARaw D2CommonOrdinal10897
#define SkillsCalcValueBRaw D2CommonOrdinal10898
#define SkillsCalcEMinByLevelRaw D2CommonOrdinal10899
#define SkillsCalcEMaxByLevelRaw D2CommonOrdinal10900
#define SkillsCalcELenByLevelRaw D2CommonOrdinal10901
#define SkillsGetTypeHitShiftRaw D2CommonOrdinal10902
#define SkillsGetTypeCharClassRaw D2CommonOrdinal10903
#define SkillsGetNodeCountRaw D2CommonOrdinal10904
#define SkillsSetNodeCountRaw D2CommonOrdinal10905
#define SkillsClearFlagIfMatchedRaw D2CommonOrdinal10906
#define SkillsUpdateNodeSeedRaw D2CommonOrdinal10907
#define SkillsGetNodeRangeForUnitRaw D2CommonOrdinal10908
#define SkillsUnitTestGuardFRaw D2CommonOrdinal10909
#define SkillsUnitTestGuardDRaw D2CommonOrdinal10910
#define SkillsUnitTestGuardARaw D2CommonOrdinal10911
#define SkillsUnitTestGuardERaw D2CommonOrdinal10912
#define SkillsUnitTestGuardBRaw D2CommonOrdinal10913
#define SkillsUnitTestGuardCRaw D2CommonOrdinal10914
#define SkillsGetItemSkillValueAnyRaw D2CommonOrdinal10915
#define SkillsGetItemSkillValueRaw D2CommonOrdinal10916
#define SkillsAddFieldARaw D2CommonOrdinal10917
#define SkillsAddFieldBRaw D2CommonOrdinal10918
#define SkillsCalcManaPointsRaw D2CommonOrdinal10919
#define SkillsCalcCountPercentRaw D2CommonOrdinal10920
#define SkillsGetBonusByKeyRaw D2CommonOrdinal10921
#define SkillsSetSkillBonusRaw D2CommonOrdinal10922
#define SkillsAdjustBonusByKeyRaw D2CommonOrdinal10923
#define SkillsGetDifficultyTableEntryRaw D2CommonOrdinal10924
#define SkillsCalcCurveValueRaw D2CommonOrdinal10925
#define SkillsCalcCurveParamOneRaw D2CommonOrdinal10926
#define SkillsCalcCurveParamThreeRaw D2CommonOrdinal10927
#define SkillsCalcCurveParamFiveRaw D2CommonOrdinal10928
#define SkillsGetFieldPastTargetRaw D2CommonOrdinal10929
#define SkillsAddListRangeRaw D2CommonOrdinal10930
#define SkillsGetRangedAttackCostRaw D2CommonOrdinal10931
#define SkillsTestIdFlagRaw D2CommonOrdinal10932
#define MonsterRegionGetMissileFieldRaw D2CommonOrdinal10933
#define MonsterRegionLookupTableARaw D2CommonOrdinal10935
#define MonsterRegionLookupTableBRaw D2CommonOrdinal10936
#define MonsterRegionLookupTableCRaw D2CommonOrdinal10937
#define MonsterRegionGetOffsetPairRaw D2CommonOrdinal10938
#define MonsterUnitGetTypeLocalIndexRaw D2CommonOrdinal10939
#define MonsterRegionUnitIsDemonRaw D2CommonOrdinal10941
#define MonsterRegionUnitIsUndeadRaw D2CommonOrdinal10942
#define MonsterRegionUnitIsBossRaw D2CommonOrdinal10943
#define MonsterGetSpecialPositionRaw D2CommonOrdinal10944
#define MonsterResolvePopulationIndexRaw D2CommonOrdinal10946
#define MonsterUnitTestFieldCRaw D2CommonOrdinal10947
#define MonsterUnitTestBossRaw D2CommonOrdinal10948
#define MonsterRandGetComponentTableByteRaw D2CommonOrdinal10949
#define MonsterRandGetComponentCodeRaw D2CommonOrdinal10950
#define MonsterRandGetClassComponentCodeRaw D2CommonOrdinal10951
#define MonsterRandRollVariationsRaw D2CommonOrdinal10952
#define MonsterRegionCreatePopulationRaw D2CommonOrdinal10953
#define MonsterRegionFreeLevelPopulationRaw D2CommonOrdinal10954
#define MonsterRegionArrayGetDwordRaw D2CommonOrdinal10955
#define MonsterRegionFindOrAddSlotRaw D2CommonOrdinal10956
#define MonsterKillsLogSetFlagsRaw D2CommonOrdinal10957
#define MonsterKillsLogIncrementRaw D2CommonOrdinal10958
#define MonsterKillsLogGetCountRaw D2CommonOrdinal10959
#define MonsterKillsLogTestFlagsRaw D2CommonOrdinal10960
#define MonsterKillsLogClearRecordRaw D2CommonOrdinal10961
#define MonsterKillsLogRollRecordRaw D2CommonOrdinal10962
#define MonsterKillsLogGetStringRaw D2CommonOrdinal10963
#define MonsterKillsLogClassifyRaw D2CommonOrdinal10964
#define UnitFindsTestUnitNearRoomRaw D2CommonOrdinal10965
#define UnitFindsFindNearestUnitRaw D2CommonOrdinal10966
#define FieldTblsLoadRaw D2CommonOrdinal10967
#define FieldTblsFreeRaw D2CommonOrdinal10968
#define FieldTblsGetCenterRaw D2CommonOrdinal10969
#define FieldTblsGetWidthRaw D2CommonOrdinal10970
#define FieldTblsGetHeightRaw D2CommonOrdinal10971
#define FieldTblsAllocPairRaw D2CommonOrdinal10972
#define FieldTblsFreePairRaw D2CommonOrdinal10973
#define FieldTblsSetPairRaw D2CommonOrdinal10974
#define FieldTblsGetAtRaw D2CommonOrdinal10975
#define FieldTblsStepRaw D2CommonOrdinal10976
#define FieldTblsFindCandidateRaw D2CommonOrdinal10977
#define LoggingWriteRaw D2CommonOrdinal10978
#define LoggingWriteGameRecordRaw D2CommonOrdinal10979
#define LoggingToggleRaw D2CommonOrdinal10980
#define LoggingSetModeRaw D2CommonOrdinal10981
#define ProfZoneAccumulateRaw D2CommonOrdinal10982
#define ProfDumpRaw D2CommonOrdinal10983
#define ProfDumpAndResetRaw D2CommonOrdinal10984
#define StepTestGridBitRaw D2CommonOrdinal10985
#define QuestRecordSetBitRaw D2CommonOrdinal10986
#define QuestRecordClearBitRaw D2CommonOrdinal10987
#define QuestRecordClearMidBitsRaw D2CommonOrdinal10988
#define QuestRecordNewRaw D2CommonOrdinal10989
#define QuestRecordFreeRaw D2CommonOrdinal10990
#define QuestRecordCopyAndSweepRaw D2CommonOrdinal10991
#define QuestRecordCopyOutRaw D2CommonOrdinal10992
#define MissileCreateMissileDataRaw D2CommonOrdinal10993
#define MissileFreeMissileDataRaw D2CommonOrdinal10994
#define MissileSetLevelRaw D2CommonOrdinal10995
#define MissileGetLevelRaw D2CommonOrdinal10996
#define MissileSetRangeRaw D2CommonOrdinal10997
#define MissileGetRangeRaw D2CommonOrdinal10998
#define MissileSetRangeLeftRaw D2CommonOrdinal10999
#define MissileGetRangeLeftRaw D2CommonOrdinal11000
#define MissileCalcRangeUsedRaw D2CommonOrdinal11001
#define MissileSetIndexedByteRaw D2CommonOrdinal11002
#define MissileGetIndexedByteRaw D2CommonOrdinal11003
#define MissileGetClassIdRaw D2CommonOrdinal11004
#define MissileSetLastCollideUnitRaw D2CommonOrdinal11005
#define MissileTestLastCollideUnitRaw D2CommonOrdinal11006
#define MissileSetSpawnClassRaw D2CommonOrdinal11007
#define MissileGetSpawnClassRaw D2CommonOrdinal11008
#define MissileSetSpawnRadiusRaw D2CommonOrdinal11009
#define MissileGetSpawnRadiusRaw D2CommonOrdinal11010
#define MissileGetHitClassRaw D2CommonOrdinal11011
#define MissileSetActivateAtRaw D2CommonOrdinal11012
#define MissileGetActivateAtRaw D2CommonOrdinal11013
#define MissileGetAnimRateRaw D2CommonOrdinal11014
#define MissileSetAnimRateRaw D2CommonOrdinal11015
#define MissileSetScratchFirstRaw D2CommonOrdinal11016
#define MissileGetScratchFirstRaw D2CommonOrdinal11017
#define MissileSetScratchSecondRaw D2CommonOrdinal11018
#define MissileGetScratchSecondRaw D2CommonOrdinal11019
#define MissileSetStoredUnitRaw D2CommonOrdinal11020
#define MissileGetStoredUnitRaw D2CommonOrdinal11021
#define WaypointTestFieldRaw D2CommonOrdinal11022
#define WaypointSetFieldRaw D2CommonOrdinal11023
#define WaypointNewHistoryRaw D2CommonOrdinal11024
#define WaypointFreeHistoryRaw D2CommonOrdinal11025
#define WaypointCopyAndResetHistoryRaw D2CommonOrdinal11026
#define WaypointExportHistoryRaw D2CommonOrdinal11027
#define WaypointGetLevelIndexRaw D2CommonOrdinal11028
#define WaypointFindLevelByIndexRaw D2CommonOrdinal11029
#define GuildNothingRaw D2CommonOrdinal11030
#define GuildsDataNewRaw D2CommonOrdinal11031
#define GuildsDataFreeRaw D2CommonOrdinal11032
#define GuildsReceiveSaveRaw D2CommonOrdinal11033
#define GuildsReceiveRosterRaw D2CommonOrdinal11034
#define GuildsWriteSaveRaw D2CommonOrdinal11035
#define GuildsWriteRosterRaw D2CommonOrdinal11036
#define GuildsGetActiveRaw D2CommonOrdinal11037
#define GuildGetTagRaw D2CommonOrdinal11038
#define GuildGetNameRaw D2CommonOrdinal11039
#define GuildGetWebLinkRaw D2CommonOrdinal11040
#define GuildSetWebLinkRaw D2CommonOrdinal11041
#define GuildGetCharterRaw D2CommonOrdinal11042
#define GuildSetCharterRaw D2CommonOrdinal11043
#define GuildsGetMembersRaw D2CommonOrdinal11044
#define GuildGetEmblemRaw D2CommonOrdinal11045
#define GuildSetEmblemRaw D2CommonOrdinal11046
#define GuildsGetByteAfterEmblemRaw D2CommonOrdinal11047
#define GuildGetFlagsRaw D2CommonOrdinal11048
#define GuildsGetCounterBRaw D2CommonOrdinal11049
#define GuildsSetCounterBRaw D2CommonOrdinal11050
#define GuildsDonateGoldRaw D2CommonOrdinal11051
#define GuildsGetNextRankThresholdRaw D2CommonOrdinal11052
#define GuildsGetCounterARaw D2CommonOrdinal11053
#define GuildsSetCounterARaw D2CommonOrdinal11054
#define GuildsAddCounterARaw D2CommonOrdinal11055
#define GuildsSubtractCounterARaw D2CommonOrdinal11056
#define GuildsGetVaultInventoryRaw D2CommonOrdinal11057
#define GuildsSetVaultUnitIdRaw D2CommonOrdinal11058
#define GuildsGetVaultUnitIdRaw D2CommonOrdinal11059
#define GuildsGetVaultItemDataRaw D2CommonOrdinal11060
#define GuildsGetTrophyCaseInventoryRaw D2CommonOrdinal11061
#define GuildsSetTrophyCaseUnitIdRaw D2CommonOrdinal11062
#define GuildsGetTrophyCaseUnitIdRaw D2CommonOrdinal11063
#define GuildsGetTrophyCaseItemDataRaw D2CommonOrdinal11064
#define GuildsSetMessageBoardUnitIdRaw D2CommonOrdinal11065
#define GuildsGetMessageBoardUnitIdRaw D2CommonOrdinal11066
#define GuildsPostAppendRaw D2CommonOrdinal11067
#define GuildsPostReadRaw D2CommonOrdinal11068
#define GuildsCopyPostBufferRaw D2CommonOrdinal11069
#define GuildsPostReceiveRaw D2CommonOrdinal11070
#define GuildsListGetNextRaw D2CommonOrdinal11071
#define GuildsListFindByNameRaw D2CommonOrdinal11072
#define GuildsMemberSnapshotRaw D2CommonOrdinal11073
#define GuildsListNodeSetFromRecordRaw D2CommonOrdinal11074
#define GuildsGetMemberClassRaw D2CommonOrdinal11075
#define GuildsGetMemberRankRaw D2CommonOrdinal11076
#define GuildsSetMemberRankRaw D2CommonOrdinal11077
#define GuildsListRemoveByNameRaw D2CommonOrdinal11078
#define GuildsUnpackFieldRaw D2CommonOrdinal11079
#define GuildsGetRankRaw D2CommonOrdinal11080
#define GuildsGetRankLevelIdRaw D2CommonOrdinal11081
#define GuildSetChangedRaw D2CommonOrdinal11082
#define GuildGetChangedRaw D2CommonOrdinal11083
#define GuildsSetAllChangedRaw D2CommonOrdinal11084
#define GuildsGetEmblemChangedRaw D2CommonOrdinal11085
#define ItemSavePackListRaw D2CommonOrdinal11086
#define ItemSaveUnpackRaw D2CommonOrdinal11087
#define MissileNothingFirstRaw D2CommonOrdinal11088
#define MissileNothingSecondRaw D2CommonOrdinal11089
#define UnitFindsNothingFirstRaw D2CommonOrdinal11090
#define UnitFindsNothingSecondRaw D2CommonOrdinal11091
#define PresetTagTableCountRowRaw D2CommonOrdinal11092
#define PresetTagTableGetCellRaw D2CommonOrdinal11093
#define PresetMonsterRemapCountRowRaw D2CommonOrdinal11094
#define PresetMonsterRemapGetCellRaw D2CommonOrdinal11095
#define LvlTblsTestLevelTypeActRaw D2CommonOrdinal11096
#define LvlTblsGetLevelTypeFileRaw D2CommonOrdinal11097
#define DataTblsGetDifficultyLevelRaw D2CommonOrdinal11098
#define PathGetCollisionTestMaskRaw D2CommonOrdinal11099
#define ITEMSTestUbercodeUnsetNoCheckRaw D2CommonOrdinal11100
#define ITEMSTestUbercodeUnsetRaw D2CommonOrdinal11101
#define INVENTORYTestHasDeltaKeyRaw D2CommonOrdinal11102
#define PathRestoreCollisionMaskRaw D2CommonOrdinal11103
#define ItemSaveGetRaw D2CommonOrdinal11104
#define INVENTORYSoftResetRaw D2CommonOrdinal11105

#define UnitIsBarbarian(hUnit) \
	((BOOL)D2CommonOrdinal11109((DWORD)(hUnit)))
#define ITEMSChooseMagicAffix(hItem, fForce, fApply, fPrefix) \
	((int)D2CommonOrdinal11110((DWORD)(hItem), (DWORD)(fForce), (DWORD)(fApply), (DWORD)(fPrefix)))
#define ITEMSMakeRare(hItem, nLevel) \
	((BOOL)D2CommonOrdinal11112((DWORD)(hItem), (DWORD)(nLevel)))
#define ITEMSFindBook(hItem, fScroll) \
	((int)D2CommonOrdinal11113((DWORD)(hItem), (DWORD)(fScroll)))
#define ITEMSMakeSet(hItem) \
	((BOOL)D2CommonOrdinal11114((DWORD)(hItem)))
#define ITEMSMakeHiQuality(hItem, nLevel) \
	((BOOL)D2CommonOrdinal11115((DWORD)(hItem), (DWORD)(nLevel)))
#define ITEMSMakeLowQuality(hItem) \
	((BOOL)D2CommonOrdinal11116((DWORD)(hItem)))
#define ITEMSDataGetVersion(hItem) \
	((WORD)D2CommonOrdinal11117((DWORD)(hItem)))
#define ITEMSDataSetVersion(hItem, wVersion) \
	D2CommonOrdinal11118((DWORD)(hItem), (WORD)(wVersion))
#define ITEMSGetAttackFrames(hUnit, hItem) \
	((int)D2CommonOrdinal11122((DWORD)(hUnit), (DWORD)(hItem)))
#define SkillsGetPlayerClass(nSkill, pnClass) \
	((BOOL)D2CommonOrdinal11120((DWORD)(nSkill), (DWORD)(pnClass)))
#define D2CommonITEMSIsA(hItem, nType) \
	((BOOL)((DWORD(__stdcall *)(DWORD, DWORD))ITEMSIsA)((DWORD)(hItem), (DWORD)(nType)))
#define D2CommonITEMSGetShoots(hItem) \
	((int)((DWORD(__stdcall *)(DWORD))ITEMSGetShoots)((DWORD)(hItem)))
#define D2CommonITEMSGetQuiver(hItem) \
	((int)((DWORD(__stdcall *)(DWORD))ITEMSGetQuiver)((DWORD)(hItem)))
#define D2CommonITEMSCurGemSockets(hItem) \
	(((BYTE(__stdcall *)(DWORD))ITEMSCurGemSockets)((DWORD)(hItem)))
#define D2CommonITEMSGemApplyType(hItem) \
	((int)((DWORD(__stdcall *)(DWORD))ITEMSGemApplyType)((DWORD)(hItem)))
#define D2CommonITEMSIsGem(hItem) \
	((BOOL)((DWORD(__stdcall *)(DWORD))ITEMSIsGem)((DWORD)(hItem)))
#define D2CommonITEMSGetVarInvGfx(hItem) \
	(((BYTE(__stdcall *)(DWORD))ITEMSGetVarInvGfx)((DWORD)(hItem)))
#define D2CommonITEMSGetVarInvGfxFile(hItem, nIndex) \
	((const char *)((DWORD(__stdcall *)(DWORD, DWORD))ITEMSGetVarInvGfxFile)((DWORD)(hItem), (DWORD)(nIndex)))
#define D2CommonStatsListAddToList(ptList, ptOther) \
	((DWORD(__stdcall *)(DWORD, DWORD))StatsListAddToList)((DWORD)(ptList), (DWORD)(ptOther))
#define D2CommonStatsGetListWithStateAndFlag(hUnit, nState, dwFlag) \
	((DWORD(__stdcall *)(DWORD, DWORD, DWORD))StatsGetListWithStateAndFlag)((DWORD)(hUnit), (DWORD)(nState), (DWORD)(dwFlag))

#endif
