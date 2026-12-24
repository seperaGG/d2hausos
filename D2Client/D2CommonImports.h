#ifndef MATCH_D2COMMON_IMPORTS_WRAPPERS_H
#define MATCH_D2COMMON_IMPORTS_WRAPPERS_H

#include "D2Common.imports.h"

#define DrlgGetLevelType_o3(nLevelId) \
	D2CommonOrdinal10000((DWORD)(nLevelId))

#define DrlgGetActNum_8(dwUnused, nLevelId) \
	((BYTE)D2CommonOrdinal10001((DWORD)(nLevelId)))

#define DrlgGetLevelLOSDraw_je2u(nLevelId) \
	D2CommonOrdinal10002((DWORD)(nLevelId))

#define DrlgActUpdateRooms_rk(ptAct) \
	D2CommonOrdinal10003((DWORD)(ptAct))

#define DrlgGetLevelSaveMonsters_zjco(nLevelId) \
	D2CommonOrdinal10004((DWORD)(nLevelId))

#define DrlgGetLevel_2u3(pDrlgAct, nLevelId) \
	D2CommonOrdinal10005((DWORD)(pDrlgAct), (DWORD)(nLevelId))

#define DrlgGenerateLevel_ku(ptLevel) \
	D2CommonOrdinal10006((DWORD)(ptLevel))

#define DungeonRoomGetDrlgRoom_flz(ptRoom) \
	((void *)D2CommonOrdinal10007((DWORD)(ptRoom)))

#define PresetRoomGetInfoFirstDword_knl(pRoom) \
	D2CommonOrdinal10008((DWORD)(pRoom))

#define PresetRoomGetFile_xp(pRoom) \
	((BYTE *)D2CommonOrdinal10009((DWORD)(pRoom)))

#define LvlTblsGetLevelDef_qby(eLevelID) \
	D2CommonOrdinal10010((DWORD)(eLevelID))

#define LvlTblsGetAutomapCel_349(eLevelType, nTile, nStyle, nSequence) \
	((int)D2CommonOrdinal10011((DWORD)(eLevelType), (DWORD)(nTile), (DWORD)(nStyle), (DWORD)(nSequence)))

#define DrlgFreeAct_9mj(ptAct) \
	D2CommonOrdinal10012((DWORD)(ptAct))

#define DrlgNewLevel_en5(ptAct, nLevelId) \
	((void *)D2CommonOrdinal10013((DWORD)(ptAct), (DWORD)(nLevelId)))

#define DrlgNewAct_jf(ptOwner, bAct, hArchive, dwMapSeed, nInitLevel, dwFlags, dwGame, pfnRoomBuilt, \
	pfnTownPlaced)                                                                                        \
	((void *)D2CommonOrdinal10014((DWORD)(ptOwner), (DWORD)(bAct), (DWORD)(hArchive), (DWORD)(dwMapSeed), \
		(DWORD)(nInitLevel), (DWORD)(dwFlags), (DWORD)(dwGame), (DWORD)(pfnRoomBuilt),                    \
		(DWORD)(pfnTownPlaced)))

#define DrlgGetBuiltCounts_n47(pdwClientBuilt, pdwClientCount, pdwServerBuilt, pdwServerCount)  \
	D2CommonOrdinal10015((DWORD)(pdwClientBuilt), (DWORD)(pdwClientCount), (DWORD)(pdwServerBuilt), \
		(DWORD)(pdwServerCount))

#define CollisnGetZero_j656() \
	D2CommonOrdinal10016()

#define RoomTileGetThirdArrayCount_av(ptRoom) \
	D2CommonOrdinal10017((DWORD)(ptRoom))

#define RandomNothingZero_4934() \
	D2CommonOrdinal10018()

#define SkillsNothing_c9m(dwUnused1) \
	D2CommonOrdinal10019((DWORD)(dwUnused1))

#define PresetFileListClone_tn7(pPool, pSource) \
	D2CommonOrdinal10020((DWORD)(pPool), (DWORD)(pSource))

#define PresetInfoDetachFirstDword_hx5(pInfo, pdwOut) \
	D2CommonOrdinal10021((DWORD)(pInfo), (DWORD)(pdwOut))

#define PresetFileListFree_4g(pPool, pList) \
	D2CommonOrdinal10022((DWORD)(pPool), (DWORD)(pList))

#define LvlTblsGetLevelTypeDef_aam(nType) \
	D2CommonOrdinal10023((DWORD)(nType))

#define LvlTblsGetPrest_yh(nIndex) \
	D2CommonOrdinal10024((DWORD)(nIndex))

#define DungeonRoomGetLevelWarpX_btk(ptRoom) \
	((int *)D2CommonOrdinal10025((DWORD)(ptRoom)))

#define DungeonRoomSetWarpsDefAllowed_1(ptRoom, nValue) \
	D2CommonOrdinal10026((DWORD)(ptRoom), (DWORD)(nValue))

#define DungeonRoomGetWarpUnit_219(ptRoom, bExit, pptWarpDef) \
	((void *)D2CommonOrdinal10027((DWORD)(ptRoom), (DWORD)(bExit), (DWORD)(pptWarpDef)))

#define DungeonRoomGetUnitWarpDef_rgu(ptRoom, ptUnit) \
	D2CommonOrdinal10028((DWORD)(ptRoom), (DWORD)(ptUnit))

#define DungeonRoomGetUnitList_7aa(ptRoom) \
	D2CommonOrdinal10029((DWORD)(ptRoom))

#define DungeonRoomGetSecondTileArray_rnn(ptRoom, pdwOut) \
	D2CommonOrdinal10030((DWORD)(ptRoom), (DWORD)(pdwOut))

#define DungeonRoomGetFirstTileArray_kg(ptRoom, pdwOut) \
	D2CommonOrdinal10031((DWORD)(ptRoom), (DWORD)(pdwOut))

#define DungeonRoomGetThirdTileArray_d6(ptRoom, pdwOut) \
	D2CommonOrdinal10032((DWORD)(ptRoom), (DWORD)(pdwOut))

#define DungeonRoomCopyRects_d2(ptRoom, ptCoords) \
	D2CommonOrdinal10033((DWORD)(ptRoom), (DWORD)(ptCoords))

#define DungeonRoomGetNear_tm2(ptRoom, pppNear, pdwNumNear) \
	D2CommonOrdinal10034((DWORD)(ptRoom), (DWORD)(pppNear), (DWORD)(pdwNumNear))

#define DungeonRoomGetPlayerUnits_s0n(ptRoom) \
	D2CommonOrdinal10035((DWORD)(ptRoom))

#define DungeonActGetInitialLevelId_kn(ptAct) \
	D2CommonOrdinal10036((DWORD)(ptAct))

#define DungeonNewAct_gk9(bAct, dwMapSeed, dwClient, dwGame, pPool, nInitLevel, pfnRoomBuilt, \
	pfnTownPlaced)                                                                                \
	D2CommonOrdinal10037((DWORD)(bAct), (DWORD)(dwMapSeed), (DWORD)(dwClient), (DWORD)(dwGame),   \
		(DWORD)(pPool), (DWORD)(nInitLevel), (DWORD)(pfnRoomBuilt), (DWORD)(pfnTownPlaced))

#define DungeonFreeAct_urk(ptAct) \
	D2CommonOrdinal10038((DWORD)(ptAct))

#define DungeonRoomsOverlap_ykg(ptFirst, ptSecond) \
	D2CommonOrdinal10039((DWORD)(ptFirst), (DWORD)(ptSecond))

#define DungeonActFindRoomByPoint_1a(hAct, nX, nY) \
	((void *)D2CommonOrdinal10040((DWORD)(hAct), (DWORD)(nX), (DWORD)(nY)))

#define DungeonFindRoomGame_pr(hRoomDest, nX, nY) \
	((void *)D2CommonOrdinal10041((DWORD)(hRoomDest), (DWORD)(nX), (DWORD)(nY)))

#define DungeonRoomTestPointInSecondRect_bvz(hRoom, nX, nY) \
	D2CommonOrdinal10042((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY))

#define DungeonRoomGetKindFlag_nx(ptRoom) \
	D2CommonOrdinal10043((DWORD)(ptRoom))

#define DungeonGetActStartRoom_0r(ptAct, nLevelId, dwArg, pnX, pnY, dwArg6)                   \
	((void *)D2CommonOrdinal10044((DWORD)(ptAct), (DWORD)(nLevelId), (DWORD)(dwArg), (DWORD)(pnX), \
		(DWORD)(pnY), (DWORD)(dwArg6)))

#define DungeonGetWarpRoom_3zs(ptAct, nLevelId, dwArg, pnX, pnY)                               \
	((void *)D2CommonOrdinal10045((DWORD)(ptAct), (DWORD)(nLevelId), (DWORD)(dwArg), (DWORD)(pnX), \
		(DWORD)(pnY)))

#define DungeonActGetDrawnLevel_dn(ptAct) \
	((int)D2CommonOrdinal10046((DWORD)(ptAct)))

#define DungeonRoomGetSecondRectShape_dsa(pPrimary, dwUnused) \
	D2CommonOrdinal10047((DWORD)(pPrimary), (DWORD)(dwUnused))

#define DungeonRoomForEachNear_n5m(ptRoom, pfnRoomCallback, pContext) \
	D2CommonOrdinal10048((DWORD)(ptRoom), (DWORD)(pfnRoomCallback), (DWORD)(pContext))

#define DungeonRoomFindNearByPoint_ht(ptRoom, nX, nY) \
	((void *)D2CommonOrdinal10049((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY)))

#define DungeonTestRoomGame_dg3(hRoom, nX, nY) \
	((void *)D2CommonOrdinal10050((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY)))

#define DungeonRoomGetScaledBounds_t6(pRoom, prc) \
	D2CommonOrdinal10051((DWORD)(pRoom), (DWORD)(prc))

#define DungeonRoomGetRectLTRB_iys(pRoom, prc) \
	D2CommonOrdinal10052((DWORD)(pRoom), (DWORD)(prc))

#define DungeonRoomGetLight_gkn(ptRoom, pbIntensity, pbRed, pbGreen, pbBlue)                  \
	D2CommonOrdinal10053((DWORD)(ptRoom), (DWORD)(pbIntensity), (DWORD)(pbRed), (DWORD)(pbGreen), \
		(DWORD)(pbBlue))

#define DungeonRoomGetPresetUnits_1vk(ptRoom) \
	D2CommonOrdinal10054((DWORD)(ptRoom))

#define DungeonActGetFirstRoom_2a(ptAct) \
	((void *)D2CommonOrdinal10055((DWORD)(ptAct)))

#define DungeonRoomGetLevelId_r3(ptRoom) \
	D2CommonOrdinal10056((DWORD)(ptRoom))

#define DungeonRoomGetVisLevel_755(ptRoom, nIndex) \
	((int)D2CommonOrdinal10057((DWORD)(ptRoom), (DWORD)(nIndex)))

#define DungeonRoomGetLevelIdChecked_j3(ptRoom) \
	D2CommonOrdinal10058((DWORD)(ptRoom))

#define DungeonRoomHasExitFlags_ndl(ptRoom) \
	((BOOL)D2CommonOrdinal10059((DWORD)(ptRoom)))

#define DungeonRoomGetFileName_j9e(ptRoom) \
	((const char *)D2CommonOrdinal10060((DWORD)(ptRoom)))

#define DungeonRoomSwitch_4d(ptFrom, ptTo) \
	D2CommonOrdinal10061(0, 0, (DWORD)(ptFrom), (DWORD)(ptTo))

#define DungeonActFindRoomA_2te(ptAct, dwLevelId, dwX, dwY, ptRoom) \
	D2CommonOrdinal10062((DWORD)(ptAct), (DWORD)(dwLevelId), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(ptRoom))

#define DungeonActFindRoomB_c1e(ptAct, dwLevelId, dwX, dwY, ptRoom) \
	D2CommonOrdinal10063((DWORD)(ptAct), (DWORD)(dwLevelId), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(ptRoom))

#define DungeonActGetLevelRoom_ke(ptAct, dwX, dwY) \
	D2CommonOrdinal10064((DWORD)(ptAct), (DWORD)(dwX), (DWORD)(dwY))

#define DungeonRoomAddNode_yie(ptRoom, dwType, dwUnitId) \
	D2CommonOrdinal10065((DWORD)(ptRoom), (DWORD)(dwType), (DWORD)(dwUnitId))

#define DungeonRoomFreeNodes_l0r(ptRoom) \
	D2CommonOrdinal10066((DWORD)(ptRoom))

#define DungeonRoomGetNodes_8ij(ptRoom) \
	D2CommonOrdinal10067((DWORD)(ptRoom))

#define DungeonActGetFirstActiveRoom_mb8(ptAct) \
	((void *)D2CommonOrdinal10068((DWORD)(ptAct)))

#define DungeonActGetNextActiveRoom_8d7(ptAct, ptRoom) \
	((void *)D2CommonOrdinal10069((DWORD)(ptAct), (DWORD)(ptRoom)))

#define DungeonRoomCanRelease_b7(ptAct, ptRoom) \
	((BOOL)D2CommonOrdinal10070((DWORD)(ptAct), (DWORD)(ptRoom)))

#define DungeonRoomIsIdle_n(ptRoom) \
	((BOOL)D2CommonOrdinal10071((DWORD)(ptRoom)))

#define DungeonRoomNearAllFlagged_am(ptRoom) \
	((BOOL)D2CommonOrdinal10072((DWORD)(ptRoom)))

#define DungeonRoomTestPopulated_r5r(ptRoom) \
	D2CommonOrdinal10073((DWORD)(ptRoom))

#define DungeonRoomSetPopulated_79y(ptRoom, fSet) \
	D2CommonOrdinal10074((DWORD)(ptRoom), (DWORD)(fSet))

#define DungeonActRemoveRoom_cb1(ptAct, ptRoom) \
	D2CommonOrdinal10075((DWORD)(ptAct), (DWORD)(ptRoom))

#define DungeonRoomChangeLevel_yg(ptFrom, ptTo) \
	D2CommonOrdinal10076((DWORD)(ptFrom), (DWORD)(ptTo))

#define DungeonActFreeIdleLevels_y36(ptAct) \
	D2CommonOrdinal10077((DWORD)(ptAct))

#define DungeonRoomAddClient_lws(ptRoom, hClient) \
	D2CommonOrdinal10078((DWORD)(ptRoom), (DWORD)(hClient))

#define DungeonRoomRemoveClient_isf(ptRoom, hClient) \
	D2CommonOrdinal10079((DWORD)(ptRoom), (DWORD)(hClient))

#define DungeonRoomTickEmptyCounter_ed(ptRoom) \
	D2CommonOrdinal10080((DWORD)(ptRoom))

#define DungeonRoomIsTown_5b(ptRoom) \
	((BOOL)D2CommonOrdinal10081((DWORD)(ptRoom)))

#define DungeonRoomIsNone_11p(ptRoom) \
	((BOOL)D2CommonOrdinal10082((DWORD)(ptRoom)))

#define DungeonRoomTestSkipsChangedList_ww(ptRoom) \
	D2CommonOrdinal10083((DWORD)(ptRoom))

#define DungeonActGetTownLevelId_kn7c(bAct) \
	D2CommonOrdinal10084((DWORD)(bAct))

#define DungeonLevelIsTown_y3y7(nLevelId) \
	((BOOL)D2CommonOrdinal10085((DWORD)(nLevelId)))

#define DungeonRoomGetOutdoorFlag_71(ptRoom) \
	D2CommonOrdinal10086((DWORD)(ptRoom))

#define DungeonActGetDrlgAct_kw(ptAct) \
	D2CommonOrdinal10087((DWORD)(ptAct))

#define DungeonActGetMapSeed_qxu(ptAct) \
	D2CommonOrdinal10088((DWORD)(ptAct))

#define DungeonActCountLevelRooms_hp(ptAct, nLevelId) \
	((int)D2CommonOrdinal10089((DWORD)(ptAct), (DWORD)(nLevelId)))

#define DungeonRoomShowWarpTiles_u4y(ptRoom, nExit) \
	D2CommonOrdinal10090((DWORD)(ptRoom), (DWORD)(nExit))

#define DungeonRoomHideWarpTiles_x4(ptRoom, nExit) \
	D2CommonOrdinal10091((DWORD)(ptRoom), (DWORD)(nExit))

#define DungeonRoomUpdateDoors_ksg(ptRoom, nX, nY, fReopen) \
	D2CommonOrdinal10092((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(fReopen))

#define DungeonRoomGetPoints_jtk(ptRoom, pptPoints, pnCount) \
	D2CommonOrdinal10093((DWORD)(ptRoom), (DWORD)(pptPoints), (DWORD)(pnCount))

#define DungeonGetLogicValue_qd(ptRoom, nX, nY) \
	((int)D2CommonOrdinal10094((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY)))

#define DungeonRoomGetLogicNode_d1v(ptRoom, nX, nY) \
	D2CommonOrdinal10095((DWORD)(ptRoom), (DWORD)(nX), (DWORD)(nY))

#define DungeonRoomGetLogicList_smp(ptRoom) \
	D2CommonOrdinal10096((DWORD)(ptRoom))

#define DungeonGetPortalLevels_er(pPool, dwMask, ppnLevels, pnCount) \
	D2CommonOrdinal10097((DWORD)(pPool), (DWORD)(dwMask), (DWORD)(ppnLevels), (DWORD)(pnCount))

#define DungeonGetPortalLevelBit_vfgy(nLevelId) \
	D2CommonOrdinal10098((DWORD)(nLevelId))

#define DungeonRoomIncPlayerUnits_f7u(ptRoom) \
	D2CommonOrdinal10099((DWORD)(ptRoom))

#define DungeonRoomDecPlayerUnits_dod(ptRoom) \
	D2CommonOrdinal10100((DWORD)(ptRoom))

#define DungeonRoomSetHold_scz(ptRoom, fClear) \
	D2CommonOrdinal10101((DWORD)(ptRoom), (DWORD)(fClear))

#define DungeonActSetRoomMadeCallback_wt(ptAct, dwValue) \
	D2CommonOrdinal10102((DWORD)(ptAct), (DWORD)(dwValue))

#define DungeonRoomAnimateNear_cp(ptRoom) \
	D2CommonOrdinal10103((DWORD)(ptRoom))

#define DungeonActSyncAnimFrames_ogr(ptAct, ptFrom, ptTo) \
	D2CommonOrdinal10104((DWORD)(ptAct), (DWORD)(ptFrom), (DWORD)(ptTo))

#define DungeonRoomRingBufferPush_ide(hRoom, dwValue) \
	D2CommonOrdinal10105((DWORD)(hRoom), (DWORD)(dwValue))

#define DungeonCalcScreenToTile_qc(pnA, pnB) \
	D2CommonOrdinal10106((DWORD)(pnA), (DWORD)(pnB))

#define EnvScreenToTilePair_4dg(pnA, pnB) \
	D2CommonOrdinal10107((DWORD)(pnA), (DWORD)(pnB))

#define D2CommonEnvScreenToTilePairRaw(pnA, pnB) \
	D2CommonOrdinal10108((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcTileToScreen_e9f(pnA, pnB) \
	D2CommonOrdinal10109((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcSubtileToScreen_fs(pnA, pnB) \
	D2CommonOrdinal10110((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcScaledSubtileToScreen_py(pnA, pnB) \
	D2CommonOrdinal10111((DWORD)(pnA), (DWORD)(pnB))

#define EnvTileToSubtile_m7(pnA, pnB) \
	D2CommonOrdinal10112((DWORD)(pnA), (DWORD)(pnB))

#define DungeonCalcScreenToTileFloor_3e(nA, nB, pnOut1, pnOut2) \
	D2CommonOrdinal10113((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOut1), (DWORD)(pnOut2))

#define DungeonCalcTileToScreenOffset_jph(nA, nB, pnOut1, pnOut2) \
	D2CommonOrdinal10114((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOut1), (DWORD)(pnOut2))

#define EnvComputeTileBoundsPair_crr(nA, nB, pnOutC, pnOutD) \
	D2CommonOrdinal10115((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOutC), (DWORD)(pnOutD))

#define EnvComputeScreenOriginPair_9r3(nA, nB, pnOutC, pnOutD) \
	D2CommonOrdinal10116((DWORD)(nA), (DWORD)(nB), (DWORD)(pnOutC), (DWORD)(pnOutD))

#define CollisnTestPoint_gu6(hRoom, nX, nY, dwPattern) \
	((WORD)D2CommonOrdinal10117((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern)))

#define CollisnTestSize_n0h(hRoom, nX, nY, nSize, dwPattern)                          \
	((WORD)D2CommonOrdinal10118((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nSize), \
		(DWORD)(dwPattern)))

#define CollisnTestArea_ocv(hRoom, nX, nY, nWidth, nHeight, dwPattern)                                   \
	((WORD)D2CommonOrdinal10119((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwPattern)))

#define CollisnTestPattern_csy(hRoom, nX, nY, ePattern, dwPattern)                       \
	((WORD)D2CommonOrdinal10120((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), \
		(DWORD)(dwPattern)))

#define CollisnTestPatternAny_yx(hRoom, nX, nY, ePattern, dwPattern)                    \
	((WORD)D2CommonOrdinal10121((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), \
		(DWORD)(dwPattern)))

#define CollisnClearPoint_za(hRoom, nX, nY, dwPattern) \
	D2CommonOrdinal10122((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern))

#define CollisnClearSize_97c(hRoom, nX, nY, nSize, dwPattern) \
	D2CommonOrdinal10123((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nSize), (DWORD)(dwPattern))

#define CollisnClearArea_1k(hRoom, nX, nY, nWidth, nHeight, dwPattern)                           \
	D2CommonOrdinal10124((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwPattern))

#define CollisnClearPattern_8v1(hRoom, nX, nY, ePattern, dwPattern) \
	D2CommonOrdinal10125((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), (DWORD)(dwPattern))

#define CollisnSetPoint_yo(hRoom, nX, nY, dwPattern) \
	D2CommonOrdinal10126((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(dwPattern))

#define CollisnSetSize_o93(hRoom, nX, nY, nSize, dwPattern) \
	D2CommonOrdinal10127((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nSize), (DWORD)(dwPattern))

#define CollisnSetArea_mi(hRoom, nX, nY, nWidth, nHeight, dwPattern)                             \
	D2CommonOrdinal10128((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nWidth), (DWORD)(nHeight), \
		(DWORD)(dwPattern))

#define CollisnSetPattern_bff(hRoom, nX, nY, ePattern, dwPattern) \
	D2CommonOrdinal10129((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(ePattern), (DWORD)(dwPattern))

#define CollisnMoveSize_asb(hRoom, nX, nY, nNewX, nNewY, nSize, dwPattern, dwTestPattern)             \
	((WORD)D2CommonOrdinal10130((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nNewX), (DWORD)(nNewY), \
		(DWORD)(nSize), (DWORD)(dwPattern), (DWORD)(dwTestPattern)))

#define CollisnMovePattern_jdp(hRoom, nX, nY, nNewX, nNewY, ePattern, dwPattern, dwTestPattern)       \
	((WORD)D2CommonOrdinal10131((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(nNewX), (DWORD)(nNewY), \
		(DWORD)(ePattern), (DWORD)(dwPattern), (DWORD)(dwTestPattern)))

#define CollisnDualUpdate_fnh(dwFromRoom, dwFromX, dwFromY, dwToRoom, dwToX, dwToY, dwCollisionPattern, \
	dwCollisionMask)                                                                                        \
	D2CommonOrdinal10132((DWORD)(dwFromRoom), (DWORD)(dwFromX), (DWORD)(dwFromY), (DWORD)(dwToRoom),        \
		(DWORD)(dwToX), (DWORD)(dwToY), (DWORD)(dwCollisionPattern), (DWORD)(dwCollisionMask))

#define CollisnFindSpawnPointNear_l(hRoom, ptSpawnPoint, nSize, dwPattern, fFallback)                  \
	((void *)D2CommonOrdinal10133((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(fFallback)))

#define CollisnFindSpawnPointRadius_0o(hRoom, ptSpawnPoint, nSize, dwPattern, fFallback, nMaxRadius)    \
	((void *)D2CommonOrdinal10134((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(fFallback), (DWORD)(nMaxRadius)))

#define CollisnFindFreeArea_hh8(hRoom, ptCoord, nSize, dwPattern, pptRoom)                 \
	D2CommonOrdinal10135((DWORD)(hRoom), (DWORD)(ptCoord), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(pptRoom))

#define CollisnFindSpawnPointStep_3xz(hRoom, ptSpawnPoint, nSize, dwPattern, nStep)                      \
	((void *)D2CommonOrdinal10136((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(nSize), (DWORD)(dwPattern), \
		(DWORD)(nStep)))

#define CollisnFindSpawnPointField_mhs(hRoom, ptSpawnPoint, ptField, nSize, dwPattern, dwFieldPattern, \
	fFallback)                                                                                             \
	((void *)D2CommonOrdinal10137((DWORD)(hRoom), (DWORD)(ptSpawnPoint), (DWORD)(ptField), (DWORD)(nSize), \
		(DWORD)(dwPattern), (DWORD)(dwFieldPattern), (DWORD)(fFallback)))

#define PathNothingThird_1ppgi() \
	D2CommonOrdinal10138()

#define PathNothingFourth_5bquq() \
	D2CommonOrdinal10139()

#define PathGetWaypointSquare_pei(hUnit, pnX, pnY) \
	D2CommonOrdinal10140((DWORD)(hUnit), (DWORD)(pnX), (DWORD)(pnY))

#define PathCompute_34d(ptPath, hUnit) \
	D2CommonOrdinal10141((DWORD)(ptPath), (DWORD)(hUnit))

#define PathReplaceCollisionMask_om(hUnit, fForce) \
	D2CommonOrdinal10142((DWORD)(hUnit), (DWORD)(fForce))

#define PathSetCollisionTracking_je(ptPath, fSet) \
	D2CommonOrdinal10143((DWORD)(ptPath), (DWORD)(fSet))

#define PathSetVelocity_t8(ptPath, dwValue) \
	D2CommonOrdinal10144((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetVelocity_kho(ptPath) \
	D2CommonOrdinal10145((DWORD)(ptPath))

#define PathSetMaxVelocity_250(ptPath, dwValue) \
	D2CommonOrdinal10146((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetMaxVelocity_155(ptPath) \
	D2CommonOrdinal10147((DWORD)(ptPath))

#define PathSetAccel_h6(ptPath, dwValue) \
	D2CommonOrdinal10148((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetAccel_5pa(ptPath) \
	D2CommonOrdinal10149((DWORD)(ptPath))

#define PathCreate_2f(pPool, dwRoom, dwX, dwY, hUnit, fFlag)                                     \
	D2CommonOrdinal10150((DWORD)(pPool), (DWORD)(dwRoom), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(hUnit), \
		(DWORD)(fFlag))

#define PathClearSteps_cw9(ptPath) \
	D2CommonOrdinal10151((DWORD)(ptPath))

#define PathGetStepCount_4q(ptPath) \
	D2CommonOrdinal10152((DWORD)(ptPath))

#define PathGetStepIndex_uy(ptPath) \
	D2CommonOrdinal10153((DWORD)(ptPath))

#define PathFreePool_rg(pPool, p) \
	D2CommonOrdinal10154((DWORD)(pPool), (DWORD)(p))

#define PathGetSteps_gj(ptPath, ppSteps) \
	D2CommonOrdinal10155((DWORD)(ptPath), (DWORD)(ppSteps))

#define PathGetFacing_hcb(ptPath) \
	((BYTE)D2CommonOrdinal10156((DWORD)(ptPath)))

#define PathGetTargetFacing_di(ptPath) \
	((BYTE)D2CommonOrdinal10157((DWORD)(ptPath)))

#define PathSetFacingSmoothed_3d(ptPath, bDir) \
	D2CommonOrdinal10158((DWORD)(ptPath), (DWORD)(bDir))

#define PathSetFacingImmediate_xt(ptPath, bDir) \
	D2CommonOrdinal10159((DWORD)(ptPath), (DWORD)(bDir))

#define PathGetGameX_c0l(ptPath) \
	D2CommonOrdinal10160((DWORD)(ptPath))

#define PathGetGameY_ny7(ptPath) \
	D2CommonOrdinal10161((DWORD)(ptPath))

#define PathGetScreenX_j25(ptPath) \
	D2CommonOrdinal10162((DWORD)(ptPath))

#define PathGetScreenY_a3(ptPath) \
	D2CommonOrdinal10163((DWORD)(ptPath))

#define PathGetRoom_kq(ptPath) \
	D2CommonOrdinal10164((DWORD)(ptPath))

#define PathSetRoom_syk(ptPath, hRoom) \
	D2CommonOrdinal10165((DWORD)(ptPath), (DWORD)(hRoom))

#define PathGetPrevRoom_1j0(ptPath) \
	D2CommonOrdinal10166((DWORD)(ptPath))

#define PathClearPrevRoom_ajw(ptPath) \
	D2CommonOrdinal10167((DWORD)(ptPath))

#define PathSetTargetCoord_gx(ptPath, wX, wY) \
	D2CommonOrdinal10168((DWORD)(ptPath), (DWORD)(wX), (DWORD)(wY))

#define PathGetTargetSnapshot_87(ptPath, pdwTargetType, pdwTargetId) \
	D2CommonOrdinal10169((DWORD)(ptPath), (DWORD)(pdwTargetType), (DWORD)(pdwTargetId))

#define PathTestLeftRoom_g5q(ptPath) \
	D2CommonOrdinal10170((DWORD)(ptPath))

#define PathSetLeftRoom_tlf(ptPath, fSet) \
	D2CommonOrdinal10171((DWORD)(ptPath), (DWORD)(fSet))

#define PathTestCollisionTracking_cx(ptPath) \
	D2CommonOrdinal10172((DWORD)(ptPath))

#define PathGetTargetX_lc(ptPath) \
	((WORD)D2CommonOrdinal10173((DWORD)(ptPath)))

#define PathGetTargetY_oj(ptPath) \
	((WORD)D2CommonOrdinal10174((DWORD)(ptPath)))

#define PathGetStepX_x18(ptPath) \
	((WORD)D2CommonOrdinal10175((DWORD)(ptPath)))

#define PathGetStepY_std(ptPath) \
	((WORD)D2CommonOrdinal10176((DWORD)(ptPath)))

#define PathSetTarget_ec(ptPath, hTarget) \
	D2CommonOrdinal10177((DWORD)(ptPath), (DWORD)(hTarget))

#define PathGetTarget_kx6(ptPath) \
	D2CommonOrdinal10178((DWORD)(ptPath))

#define PathGetCollisionMask_pdq(ptPath) \
	D2CommonOrdinal10179((DWORD)(ptPath))

#define PathSetCollisionMask_pz(ptPath, dwValue) \
	D2CommonOrdinal10180((DWORD)(ptPath), (DWORD)(dwValue))

#define PathSetCollisionTestMask_4rx(ptPath, dwValue) \
	D2CommonOrdinal10181((DWORD)(ptPath), (DWORD)(dwValue))

#define PathSetType_cnt(ptPath, eType) \
	D2CommonOrdinal10182((DWORD)(ptPath), (DWORD)(eType))

#define PathRestoreType_0yu(ptPath) \
	D2CommonOrdinal10183((DWORD)(ptPath))

#define PathGetType_eqa(ptPath) \
	D2CommonOrdinal10184((DWORD)(ptPath))

#define PathSetDistMax_0q(ptPath, bDist) \
	D2CommonOrdinal10185((DWORD)(ptPath), (DWORD)(bDist))

#define PathGetDistMax_mc(ptPath) \
	((BYTE)D2CommonOrdinal10186((DWORD)(ptPath)))

#define PathSetSquareCountdown_wv9(ptPath, bValue) \
	D2CommonOrdinal10187((DWORD)(ptPath), (DWORD)(bValue))

#define PathGetSquareCountdown_vp0(ptPath) \
	((BYTE)D2CommonOrdinal10188((DWORD)(ptPath)))

#define PathSetSearchReach_ai(ptPath, bValue) \
	D2CommonOrdinal10189((DWORD)(ptPath), (DWORD)(bValue))

#define PathStepFacing_89(ptPath) \
	D2CommonOrdinal10190((DWORD)(ptPath))

#define PathGetRawX_sm6(ptPath) \
	D2CommonOrdinal10191((DWORD)(ptPath))

#define PathGetRawY_d5(ptPath) \
	D2CommonOrdinal10192((DWORD)(ptPath))

#define PathSetRawX_gv(ptPath, dwValue) \
	D2CommonOrdinal10193((DWORD)(ptPath), (DWORD)(dwValue))

#define PathSetRawY_ao(ptPath, dwValue) \
	D2CommonOrdinal10194((DWORD)(ptPath), (DWORD)(dwValue))

#define PathGetSavedSteps_09a(ptPath, ppSteps2) \
	D2CommonOrdinal10195((DWORD)(ptPath), (DWORD)(ppSteps2))

#define PathGetSavedStepX_f4(ptPath) \
	((WORD)D2CommonOrdinal10196((DWORD)(ptPath)))

#define PathGetSavedStepY_b(ptPath) \
	((WORD)D2CommonOrdinal10197((DWORD)(ptPath)))

#define PathGetLineOfSight_gse(ptPath) \
	((WORD)D2CommonOrdinal10198((DWORD)(ptPath)))

#define PathGetCachedCollision_j2v(ptPath) \
	((WORD)D2CommonOrdinal10199((DWORD)(ptPath)))

#define PathSetFacingFree_279(ptPath, fFree) \
	D2CommonOrdinal10200((DWORD)(ptPath), (DWORD)(fFree))

#define PathClearKeptTarget_iai(ptPath) \
	D2CommonOrdinal10201((DWORD)(ptPath))

#define PathSetStopDistance_z7(ptPath, bValue) \
	D2CommonOrdinal10202((DWORD)(ptPath), (DWORD)(bValue))

#define PathGetStopDistance_9yg(ptPath) \
	((BYTE)D2CommonOrdinal10203((DWORD)(ptPath)))

#define PathSetTargetOffset_1kn(ptPath, bValue67, bValue68) \
	D2CommonOrdinal10204((DWORD)(ptPath), (DWORD)(bValue67), (DWORD)(bValue68))

#define PathSetMoving_cdc(ptPath, fSet) \
	D2CommonOrdinal10205((DWORD)(ptPath), (DWORD)(fSet))

#define PathTestMoving_0fo(ptPath) \
	D2CommonOrdinal10206((DWORD)(ptPath))

#define PathGetCollisionPatternByUnit_ak(hUnit) \
	D2CommonOrdinal10207((DWORD)(hUnit))

#define PathSetCollisionPatternByUnit_aka(hUnit, dwValue) \
	D2CommonOrdinal10208((DWORD)(hUnit), (DWORD)(dwValue))

#define PathUnitSetPeriodicRecalc_l9c(hUnit, fSet) \
	D2CommonOrdinal10209((DWORD)(hUnit), (DWORD)(fSet))

#define PathUnitPeriodicRecalc_o9r(hUnit) \
	D2CommonOrdinal10210((DWORD)(hUnit))

#define PathResetCollisionPattern_c3(hUnit) \
	D2CommonOrdinal10211((DWORD)(hUnit))

#define StepGetSquareDirection_er(nX1, nY1, nX2, nY2) \
	((int)D2CommonOrdinal10212((DWORD)(nX1), (DWORD)(nY1), (DWORD)(nX2), (DWORD)(nY2)))

#define PathTurnToSquare_rsj(ptPath, nX, nY, fImmediate) \
	D2CommonOrdinal10213((DWORD)(ptPath), (DWORD)(nX), (DWORD)(nY), (DWORD)(fImmediate))

#define PathSetRecalcBudget_ip6(ptPath, nDist) \
	D2CommonOrdinal10214((DWORD)(ptPath), (DWORD)(nDist))

#define PathGetRecalcBudget_w(ptPath) \
	((BYTE)D2CommonOrdinal10215((DWORD)(ptPath)))

#define PathAddRecalcBudget_zx(ptPath, nDelta) \
	D2CommonOrdinal10216((DWORD)(ptPath), (DWORD)(nDelta))

#define PathDistanceSquared_bh7(nX1, nY1, nX2, nY2) \
	((int)D2CommonOrdinal10217((DWORD)(nX1), (DWORD)(nY1), (DWORD)(nX2), (DWORD)(nY2)))

#define PathFreeIfSet_ab(hUnit) \
	D2CommonOrdinal10218((DWORD)(hUnit))

#define PathSetCollisionByType_j3(hUnit) \
	D2CommonOrdinal10219((DWORD)(hUnit))

#define PathClearCollisionByType_nh(hUnit, fFlag) \
	((BOOL)D2CommonOrdinal10220((DWORD)(hUnit), (DWORD)(fFlag)))

#define PathGetEndX_rdb(ptPath) \
	((WORD)D2CommonOrdinal10221((DWORD)(ptPath)))

#define PathGetEndY_c5u(ptPath) \
	((WORD)D2CommonOrdinal10222((DWORD)(ptPath)))

#define StepUnitWalk_4qf(hUnit, nSpeed) \
	((BOOL)D2CommonOrdinal10223((DWORD)(hUnit), (DWORD)(nSpeed)))

#define StepUnitTestAtTarget_hp1(ptUnit) \
	((BOOL)D2CommonOrdinal10224((DWORD)(ptUnit)))

#define PathClearIfExists_8s6(hUnit) \
	D2CommonOrdinal10225((DWORD)(hUnit))

#define StepTeleportUnit_1sh(ptPath, dwUnused, hRoomDest, nX, nY)                                \
	((BOOL)D2CommonOrdinal10226((DWORD)(ptPath), (DWORD)(dwUnused), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepTeleportUnitForceRecalc_tw(ptPath, dwUnused, hRoomDest, nX, nY)                     \
	((BOOL)D2CommonOrdinal10227((DWORD)(ptPath), (DWORD)(dwUnused), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepPlaceUnit_g4h(ptPath, dwUnused, hRoomDest, nX, nY)                                   \
	((BOOL)D2CommonOrdinal10228((DWORD)(ptPath), (DWORD)(dwUnused), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepMoveUnit_6c(ptPath, hUnit, hRoomDest, nX, nY)                                    \
	((BOOL)D2CommonOrdinal10229((DWORD)(ptPath), (DWORD)(hUnit), (DWORD)(hRoomDest), (DWORD)(nX), \
		(DWORD)(nY)))

#define StepSnapToSquare_hkk(ptPath) \
	D2CommonOrdinal10230((DWORD)(ptPath))

#define StepTestSquareCrossed_wau(ptPath) \
	D2CommonOrdinal10231((DWORD)(ptPath))

#define StepRideHorse_d2k(hRiderUnit, hHorseUnit) \
	((void(__stdcall *)(void *, void *))D2CommonOrdinal10232)((void *)(hRiderUnit), (void *)(hHorseUnit))

#define StepUnitRecalcPath_3ab(ptUnit, dwHasTarget) \
	D2CommonOrdinal10233((DWORD)(ptUnit), (DWORD)(dwHasTarget))

#define PathTestHasMoreSteps_5sj(hUnit) \
	((BOOL)D2CommonOrdinal10234((DWORD)(hUnit)))

#define PathNothingFirst_d3x() \
	D2CommonOrdinal10235()

#define PathNothingZero_fpz(dwUnused1, dwUnused2) \
	D2CommonOrdinal10236((DWORD)(dwUnused1), (DWORD)(dwUnused2))

#define INVENTORYCreate_89c(pPool, dwUnitId, dwUnitType, dwClassId, dwSkipLocInfo)               \
	D2CommonOrdinal10237((DWORD)(pPool), (DWORD)(dwUnitId), (DWORD)(dwUnitType), (DWORD)(dwClassId), \
		(DWORD)(dwSkipLocInfo))

#define INVENTORYDestroy_25i(ptInventory) \
	D2CommonOrdinal10238((DWORD)(ptInventory))

#define INVENTORYAddItem_6wn(ptInventory, hItem, dwCategory) \
	((BOOL)D2CommonOrdinal10239((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(dwCategory)))

#define INVENTORYRemoveItem_vge(ptInventory, hItemKey) \
	D2CommonOrdinal10240((DWORD)(ptInventory), (DWORD)(hItemKey))

#define INVENTORYTestHasItem_y0(ptInventory, hItemKey) \
	((BOOL)D2CommonOrdinal10241((DWORD)(ptInventory), (DWORD)(hItemKey)))

#define INVENTORYFindFreeSpace_02k(ptInventory, hItem, nRecord, pnX, pnY, bPage)                  \
	((BOOL)D2CommonOrdinal10242((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nRecord), (DWORD)(pnX), \
		(DWORD)(pnY), (DWORD)(bPage)))

#define INVENTORYPlaceItem_5gh(ptInventory, hItem, nRecord, dwClient, bPage)                           \
	((BOOL)D2CommonOrdinal10243((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nRecord), (DWORD)(dwClient), \
		(DWORD)(bPage)))

#define INVENTORYTestPlaceAt_0s(ptInventory, hItem, nX, nY, nRecord, phItemFound, pnCount, bPage) \
	((BOOL)D2CommonOrdinal10244((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nX), (DWORD)(nY),        \
		(DWORD)(nRecord), (DWORD)(phItemFound), (DWORD)(pnCount), (DWORD)(bPage)))

#define INVENTORYTestSwapAt_osl(ptInventory, hItem, nX, nY, nRecord, phItemFound, bPage)    \
	((BOOL)D2CommonOrdinal10245((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nX), (DWORD)(nY), \
		(DWORD)(nRecord), (DWORD)(phItemFound), (DWORD)(bPage)))

#define INVENTORYPlaceItemAt_6j(ptInventory, hItem, nX, nY, nRecord, dwClient, bPage)      \
	((BOOL)D2CommonOrdinal10246((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nX), (DWORD)(nY), \
		(DWORD)(nRecord), (DWORD)(dwClient), (DWORD)(bPage)))

#define INVENTORYRemoveItemAt_2vn(ptInventory, nX, nY, nRecord, dwClient, bPage)       \
	D2CommonOrdinal10247((DWORD)(ptInventory), (DWORD)(nX), (DWORD)(nY), (DWORD)(nRecord), \
		(DWORD)(dwClient), (DWORD)(bPage))

#define INVENTORYClearGrid_o14(ptInventory) \
	D2CommonOrdinal10248((DWORD)(ptInventory))

#define INVENTORYGetItemAt_6k5(ptInventory, nX, nY, pnItemX, pnItemY, nRecord, bPage)                    \
	D2CommonOrdinal10249((DWORD)(ptInventory), (DWORD)(nX), (DWORD)(nY), (DWORD)(pnItemX), (DWORD)(pnItemY), \
		(DWORD)(nRecord), (DWORD)(bPage))

#define INVENTORYSetLocSlot_5k(ptInventory, hValue, nIndex) \
	((BOOL)D2CommonOrdinal10250((DWORD)(ptInventory), (DWORD)(hValue), (DWORD)(nIndex)))

#define INVENTORYClearLocSlot_ft(ptInventory, nIndex) \
	D2CommonOrdinal10251((DWORD)(ptInventory), (DWORD)(nIndex))

#define INVENTORYGetEquipField_y6y(dwPlayer, ptInventory, pdwOut, dwSlotSel) \
	D2CommonOrdinal10252((DWORD)(dwPlayer), (DWORD)(ptInventory), (DWORD)(pdwOut), (DWORD)(dwSlotSel))

#define INVENTORYTestEquipCompat_06k(hInventory, dwWeaponClass) \
	((BOOL)D2CommonOrdinal10253((DWORD)(hInventory), (DWORD)(dwWeaponClass)))

#define INVENTORYGetLocSlot_gb(ptInventory, nIndex) \
	D2CommonOrdinal10254((DWORD)(ptInventory), (DWORD)(nIndex))

#define INVENTORYFindEquippedMatch_6q(ptInventory) \
	D2CommonOrdinal10255((DWORD)(ptInventory))

#define INVENTORYGetBodyLocItem_4m4(ptInventory, nLoc) \
	D2CommonOrdinal10256((DWORD)(ptInventory), (DWORD)(nLoc))

#define INVENTORYFindSlotIndex_fe(ptInventory, hItem) \
	((int)D2CommonOrdinal10257((DWORD)(ptInventory), (DWORD)(hItem)))

#define INVENTORYSetCursorItem_jxd(ptInventory, dwValue) \
	D2CommonOrdinal10258((DWORD)(ptInventory), (DWORD)(dwValue))

#define INVENTORYGetCursorItem_nkc(ptInventory) \
	D2CommonOrdinal10259((DWORD)(ptInventory))

#define INVENTORYFindGridStack_hkq(ptInventory, dwWantedKind, hExclude) \
	D2CommonOrdinal10260((DWORD)(ptInventory), (DWORD)(dwWantedKind), (DWORD)(hExclude))

#define INVENTORYFindEquippedStack_1oa(ptInventory, dwWantedKind, hExclude) \
	D2CommonOrdinal10261((DWORD)(ptInventory), (DWORD)(dwWantedKind), (DWORD)(hExclude))

#define INVENTORYFindGridBook_a3q(ptInventory, hItem2, hExclude) \
	D2CommonOrdinal10262((DWORD)(ptInventory), (DWORD)(hItem2), (DWORD)(hExclude))

#define INVENTORYPlaceBeltItem_0wm(ptInventory, hItem, nSlot) \
	((BOOL)D2CommonOrdinal10263((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nSlot)))

#define INVENTORYClearBeltSlot_byh(ptInventory, nSlot) \
	D2CommonOrdinal10264((DWORD)(ptInventory), (DWORD)(nSlot))

#define INVENTORYTestItemFits_mk2(ptInventory, hItem) \
	D2CommonOrdinal10265((DWORD)(ptInventory), (DWORD)(hItem))

#define INVENTORYFindBeltSlot_15(ptInventory, hItem, pnSlot) \
	((BOOL)D2CommonOrdinal10266((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(pnSlot)))

#define INVENTORYAddBeltItem_ine(ptInventory, hItem) \
	((BOOL)D2CommonOrdinal10267((DWORD)(ptInventory), (DWORD)(hItem)))

#define INVENTORYGetBeltSlot_yq(ptInventory, nSlot) \
	D2CommonOrdinal10268((DWORD)(ptInventory), (DWORD)(nSlot))

#define INVENTORYGetBeltSlotFor_zlp(ptInventory, hItem, nSlot, phItem) \
	((BOOL)D2CommonOrdinal10269((DWORD)(ptInventory), (DWORD)(hItem), (DWORD)(nSlot), (DWORD)(phItem)))

#define INVENTORYFindShieldInHands_yk7(ptInventory, phItem) \
	((BOOL)D2CommonOrdinal10270((DWORD)(ptInventory), (DWORD)(phItem)))

#define INVENTORYGetWeapon_2e(ptInventory, phItem, pnLoc, pfPrimaryWeapon)        \
	((BOOL)D2CommonOrdinal10271((DWORD)(ptInventory), (DWORD)(phItem), (DWORD)(pnLoc), \
		(DWORD)(pfPrimaryWeapon)))

#define INVENTORYTestTorsoArmorWorn_8m0(ptInventory) \
	((BOOL)D2CommonOrdinal10272((DWORD)(ptInventory)))

#define INVENTORYTestSlotFits_vd2(ptInventory, dwItem, nSlotIndex, dwRecord)            \
	((BOOL)D2CommonOrdinal10273((DWORD)(ptInventory), (DWORD)(dwItem), (DWORD)(nSlotIndex), \
		(DWORD)(dwRecord)))

#define INVENTORYGetCategoryListHead_3rh(ptInventory) \
	((void *)D2CommonOrdinal10274((DWORD)(ptInventory)))

#define INVENTORYGetCategoryListHeadAlt_vk(ptInventory) \
	((void *)D2CommonOrdinal10275((DWORD)(ptInventory)))

#define INVENTORYClearCategoryList_lq(ptInventory) \
	D2CommonOrdinal10276((DWORD)(ptInventory))

#define INVENTORYGetDeltaListHead_bsx(ptInventory) \
	((void *)D2CommonOrdinal10277((DWORD)(ptInventory)))

#define INVENTORYClearDeltaList_04(ptInventory) \
	D2CommonOrdinal10278((DWORD)(ptInventory))

#define INVENTORYAddDeltaNode_kwa(ptInventory, hItem) \
	D2CommonOrdinal10279((DWORD)(ptInventory), (DWORD)(hItem))

#define INVENTORYGetCategoryListCount_oj(ptInventory) \
	D2CommonOrdinal10280((DWORD)(ptInventory))

#define INVENTORYFindGridItemByType_e2n(ptInventory, dwItemType, hExclude) \
	D2CommonOrdinal10281((DWORD)(ptInventory), (DWORD)(dwItemType), (DWORD)(hExclude))

#define INVENTORYFindEquippedByType_xe(ptInventory, dwItemType, hExclude) \
	D2CommonOrdinal10282((DWORD)(ptInventory), (DWORD)(dwItemType), (DWORD)(hExclude))

#define INVENTORYFindEquippedByCode_7p(ptInventory, dwCode, hExclude) \
	D2CommonOrdinal10283((DWORD)(ptInventory), (DWORD)(dwCode), (DWORD)(hExclude))

#define INVENTORYCountEquippedSetItems_7fm(ptInventory, dwSetRow) \
	D2CommonOrdinal10284((DWORD)(ptInventory), (DWORD)(dwSetRow))

#define INVENTORYOfferAddDelta_mbq(hInventory, hAddItem) \
	D2CommonOrdinal10285((DWORD)(hInventory), (DWORD)(hAddItem))

#define INVENTORYOfferRemoveDelta_nrf(hInventory, hRemoveItem) \
	D2CommonOrdinal10286((DWORD)(hInventory), (DWORD)(hRemoveItem))

#define INVENTORYTestCanEquipSlot_2p(hPlayer, ptInventory) \
	((int)D2CommonOrdinal10287((DWORD)(hPlayer), (DWORD)(ptInventory)))

#define INVENTORYSetOwnerId_sw(ptInventory, dwValue) \
	D2CommonOrdinal10288((DWORD)(ptInventory), (DWORD)(dwValue))

#define INVENTORYGetOwnerId_vx(ptInventory) \
	D2CommonOrdinal10289((DWORD)(ptInventory))

#define INVENTORYAppendTrackedNode_8d0(ptInventory, dwKey, dwHire, dwKind) \
	D2CommonOrdinal10290((DWORD)(ptInventory), (DWORD)(dwKey), (DWORD)(dwHire), (DWORD)(dwKind))

#define INVENTORYRemoveTrackedNode_07(ptInventory, dwKey, dwKind) \
	((BOOL)D2CommonOrdinal10291((DWORD)(ptInventory), (DWORD)(dwKey), (DWORD)(dwKind)))

#define INVENTORYGetTrackedListHead_aylq(ptInventory) \
	((void *)D2CommonOrdinal10292((DWORD)(ptInventory)))

#define INVENTORYGetTrackedListCount_m9(ptInventory) \
	D2CommonOrdinal10293((DWORD)(ptInventory))

#define INVENTORYWriteSaveHeaderItems_750(hUnit, ptSaveHeader) \
	D2CommonOrdinal10294((DWORD)(hUnit), (DWORD)(ptSaveHeader))

#define INVENTORYTestBodyLocPlace_ypu(hUnit, nLoc, hItem, fNoFitTest) \
	((int)D2CommonOrdinal10295((DWORD)(hUnit), (DWORD)(nLoc), (DWORD)(hItem), (DWORD)(fNoFitTest)))

#define INVENTORYCountFreeCells_v5i(hUnit) \
	((int)D2CommonOrdinal10296((DWORD)(hUnit)))

#define INVENTORYTestTradeSpace(pPool, hUnit1, hUnit2, pfFirstFits) \
	((BOOL)D2CommonOrdinal10297((DWORD)(pPool), (DWORD)(hUnit1), (DWORD)(hUnit2), (DWORD)(pfFirstFits)))

#define INVENTORYNothing_33m(dwUnused1, dwUnused2) \
	D2CommonOrdinal10298((DWORD)(dwUnused1), (DWORD)(dwUnused2))

#define INVENTORYNodeGetNext_0t(ptNode) \
	D2CommonOrdinal10299((DWORD)(ptNode))

#define INVENTORYNodeGetKeyA_omb(ptNode) \
	D2CommonOrdinal10300((DWORD)(ptNode))

#define INVENTORYNodeGetItemId_m7(ptNode) \
	D2CommonOrdinal10301((DWORD)(ptNode))

#define INVENTORYNodeGetCategory_tm1(ptNode) \
	D2CommonOrdinal10302((DWORD)(ptNode))

#define INVENTORYNodeSetAcceptedIfWeapon_2bf(ptNode, dwValue) \
	D2CommonOrdinal10303((DWORD)(ptNode), (DWORD)(dwValue))

#define INVENTORYNodeGetAccepted_fmk(ptNode) \
	D2CommonOrdinal10304((DWORD)(ptNode))

#define INVENTORYListFindNode_ni(ptContainer, hItem) \
	D2CommonOrdinal10305((DWORD)(ptContainer), (DWORD)(hItem))

#define INVENTORYNodeGetKeyB_wmp(ptNode) \
	D2CommonOrdinal10306((DWORD)(ptNode))

#define INVENTORYNodeGetDeltaItemId_etj(ptNode) \
	D2CommonOrdinal10307((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedNext_t3(ptNode) \
	D2CommonOrdinal10308((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedKey_dz(ptNode) \
	D2CommonOrdinal10309((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedData_q9(ptNode) \
	D2CommonOrdinal10310((DWORD)(ptNode))

#define INVENTORYNodeGetTrackedFlag_p4m(ptNode) \
	D2CommonOrdinal10311((DWORD)(ptNode))

#define UnitTestMonsterCombinedFlag_ti7(hUnit) \
	D2CommonOrdinal10312((DWORD)(hUnit))

#define UnitTestModeGroup_un(hUnit) \
	((BOOL)D2CommonOrdinal10313((DWORD)(hUnit)))

#define UnitGetThreeIfInModeGroup_h7(hUnit) \
	D2CommonOrdinal10314((DWORD)(hUnit))

#define UnitGetFirstSkill_5c(hUnit) \
	D2CommonOrdinal10315((DWORD)(hUnit))

#define UnitGetLeftSkill_y5(hUnit) \
	D2CommonOrdinal10316((DWORD)(hUnit))

#define UnitGetRightSkill_djr(hUnit) \
	D2CommonOrdinal10317((DWORD)(hUnit))

#define UnitGetSkillThirdCached_ej(hUnit) \
	D2CommonOrdinal10318((DWORD)(hUnit))

#define UnitSetSkillThirdCached_zz(hUnit, ptSkill) \
	D2CommonOrdinal10319((DWORD)(hUnit), (DWORD)(ptSkill))

#define UnitSetAnimRecord_2sz(ptUnit, eType, nClass, nMode) \
	D2CommonOrdinal10320((DWORD)(ptUnit), (DWORD)(eType), (DWORD)(nClass), (DWORD)(nMode))

#define UnitGetX_ypi(ptUnit) \
	D2CommonOrdinal10321((DWORD)(ptUnit))

#define UnitGetXFixed_71h(ptUnit) \
	D2CommonOrdinal10322((DWORD)(ptUnit))

#define UnitSetX_ar(ptUnit, dwX) \
	D2CommonOrdinal10323((DWORD)(ptUnit), (DWORD)(dwX))

#define UnitGetY_a1(ptUnit) \
	D2CommonOrdinal10324((DWORD)(ptUnit))

#define UnitGetYFixed_qdz(ptUnit) \
	D2CommonOrdinal10325((DWORD)(ptUnit))

#define UnitSetY_6n(ptUnit, dwY) \
	D2CommonOrdinal10326((DWORD)(ptUnit), (DWORD)(dwY))

#define UnitGetPosition_ut(ptUnit, ptOut) \
	D2CommonOrdinal10327((DWORD)(ptUnit), (DWORD)(ptOut))

#define UnitGetScreenX_yb5(ptUnit) \
	D2CommonOrdinal10328((DWORD)(ptUnit))

#define UnitGetScreenY_lew(ptUnit) \
	D2CommonOrdinal10329((DWORD)(ptUnit))

#define UnitGetScreenPosition_otz(ptUnit, ptOut) \
	D2CommonOrdinal10330((DWORD)(ptUnit), (DWORD)(ptOut))

#define UnitGetSizeX_eg7(ptUnit) \
	D2CommonOrdinal10331((DWORD)(ptUnit))

#define UnitGetSizeY_ho(ptUnit) \
	D2CommonOrdinal10332((DWORD)(ptUnit))

#define UnitGetTypeFlags_9f(ptUnit) \
	D2CommonOrdinal10333((DWORD)(ptUnit))

#define UnitCalcGoldBankLimit_wtw(dwArg) \
	D2CommonOrdinal10334((DWORD)(dwArg))

#define UnitSetScreenX_t8r(ptUnit, dwValue) \
	D2CommonOrdinal10335((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitSetScreenY_80g(ptUnit, dwValue) \
	D2CommonOrdinal10336((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitGetPathRoom_018(ptUnit) \
	D2CommonOrdinal10337((DWORD)(ptUnit))

#define UnitClearPathRoom_rv(hUnit) \
	D2CommonOrdinal10338((DWORD)(hUnit))

#define UnitSetTarget_xc(ptUnit, hTarget) \
	D2CommonOrdinal10339((DWORD)(ptUnit), (DWORD)(hTarget))

#define UnitGetTargetType_q6(dwUnused, ptUnit) \
	D2CommonOrdinal10340((DWORD)(dwUnused), 0, (DWORD)(ptUnit))

#define UnitGetTargetId_rgk(dwUnused, ptUnit) \
	D2CommonOrdinal10341((DWORD)(dwUnused), 0, (DWORD)(ptUnit))

#define UnitSetTargetStrict_yw(ptUnit, hTarget) \
	D2CommonOrdinal10342((DWORD)(ptUnit), (DWORD)(hTarget))

#define UnitSetMode_hny(ptUnit, dwNewMode) \
	((BOOL)D2CommonOrdinal10343((DWORD)(ptUnit), (DWORD)(dwNewMode)))

#define UnitInitModeAnim_lpr(ptUnit) \
	((BOOL)D2CommonOrdinal10344((DWORD)(ptUnit)))

#define UnitInitPosition_93(dwUnused, ptUnit, dwRoom, dwTileX, dwTileY) \
	D2CommonOrdinal10345((DWORD)(ptUnit), (DWORD)(dwRoom), (DWORD)(dwTileX), \
		(DWORD)(dwTileY))

#define UnitSetCollision_ax(hUnit, hRoom, nX, nY) \
	D2CommonOrdinal10346((DWORD)(hUnit), (DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY))

#define UnitClearCollision_p8v(ptUnit) \
	D2CommonOrdinal10347((DWORD)(ptUnit))

#define UnitGetObjectNameOffset_yy2(ptUnit) \
	D2CommonOrdinal10348((DWORD)(ptUnit))

#define UnitGetLookupBytes_gpe(dwArg1Unused, dwIndex, pdwWalkVelocity, pdwRunVelocity)  \
	D2CommonOrdinal10349((DWORD)(dwArg1Unused), (DWORD)(dwIndex), (DWORD)(pdwWalkVelocity), \
		(DWORD)(pdwRunVelocity))

#define UnitGetRoomChanged_kv3(ptUnit) \
	D2CommonOrdinal10350((DWORD)(ptUnit))

#define UnitSetRoomChanged_1w(ptUnit, dwValue) \
	D2CommonOrdinal10351((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitSetChanged_30x(hUnit, fEnable) \
	D2CommonOrdinal10352((DWORD)(hUnit), (DWORD)(fEnable))

#define UnitFindSkillByType_ig(hUnit, nSkillId) \
	D2CommonOrdinal10353((DWORD)(hUnit), (DWORD)(nSkillId))

#define UnitTestMonsterSoft_gh9(hUnit) \
	((BOOL)D2CommonOrdinal10354((DWORD)(hUnit)))

#define UnitGetWeaponNumber_ac(hUnit) \
	D2CommonOrdinal10355((DWORD)(hUnit))

#define UnitTestPositionClear_la(hUnitA, hUnitB, dwDistanceAdjust) \
	((BOOL)D2CommonOrdinal10356((DWORD)(hUnitA), (DWORD)(hUnitB), (DWORD)(dwDistanceAdjust)))

#define UnitTestLineBlocked_zu2(hUnit1, hUnit2, dwMask) \
	((BOOL)D2CommonOrdinal10357((DWORD)(hUnit1), (DWORD)(hUnit2), (DWORD)(dwMask)))

#define UnitTestLineBlockedIgnoring_evm(hUnit1, hUnit2, dwMask) \
	((BOOL)D2CommonOrdinal10358((DWORD)(hUnit1), (DWORD)(hUnit2), (DWORD)(dwMask)))

#define UnitTestLineBlockedToPoint_40(hUnit, dwX, dwY, dwMask) \
	((BOOL)D2CommonOrdinal10359((DWORD)(hUnit), (DWORD)(dwX), (DWORD)(dwY), (DWORD)(dwMask)))

#define UnitGetStateByte_m9(hUnit) \
	D2CommonOrdinal10360((DWORD)(hUnit))

#define UnitGetItemFlagsWord_9f(hUnit) \
	D2CommonOrdinal10361((DWORD)(hUnit))

#define UnitGetItemCodeValue_tc(hItem) \
	D2CommonOrdinal10362((DWORD)(hItem))

#define UnitCalcLifePercent_8e(hUnit) \
	((int)D2CommonOrdinal10363((DWORD)(hUnit)))

#define UnitGetAnimMode_ngb(ptUnit) \
	D2CommonOrdinal10364((DWORD)(ptUnit))

#define UnitSetAnimMode_v5(ptUnit, dwValue) \
	D2CommonOrdinal10365((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitInitAnimState_oro(ptUnit) \
	D2CommonOrdinal10366((DWORD)(ptUnit))

#define UnitSetAnimSequencePos_nkh(ptUnit, dwFrame) \
	D2CommonOrdinal10367((DWORD)(ptUnit), (DWORD)(dwFrame))

#define UnitStepAnimState_cki(ptUnit) \
	D2CommonOrdinal10368((DWORD)(ptUnit))

#define UnitStepAnimPos_382(ptUnit) \
	D2CommonOrdinal10369((DWORD)(ptUnit))

#define UnitStepAnimPosTo_a2e(ptUnit, dwLoopFrame, dwFrameCount) \
	D2CommonOrdinal10370((DWORD)(ptUnit), (DWORD)(dwLoopFrame), (DWORD)(dwFrameCount))

#define UnitUpdateAnimRate_jz(ptUnit) \
	D2CommonOrdinal10371((DWORD)(ptUnit))

#define UnitSetMissileAnimRate_6i(hUnit, dwValue) \
	D2CommonOrdinal10372((DWORD)(hUnit), (DWORD)(dwValue))

#define UnitTestAnimComplete_msu(ptUnit) \
	((BOOL)D2CommonOrdinal10373((DWORD)(ptUnit)))

#define UnitGetAnimFrameAndCount_34k(ptUnit, pdwFrame, pdwCount) \
	D2CommonOrdinal10374((DWORD)(ptUnit), (DWORD)(pdwFrame), (DWORD)(pdwCount))

#define UnitGetAnimPosAndLength_1b(hUnit, pdwPos, pdwLength) \
	D2CommonOrdinal10375((DWORD)(hUnit), (DWORD)(pdwPos), (DWORD)(pdwLength))

#define UnitSetAnimEventFlagByte_eij(ptUnit, dwIndex) \
	D2CommonOrdinal10376((DWORD)(ptUnit), (DWORD)(dwIndex))

#define UnitGetAnimFrameByte_6y(ptUnit, nFrame) \
	D2CommonOrdinal10377((DWORD)(ptUnit), (DWORD)(nFrame))

#define UnitTakeLight_1z(ptUnit) \
	D2CommonOrdinal10378((DWORD)(ptUnit))

#define AddUnitToRoom_wcm(ptUnit, hRoom) \
	D2CommonOrdinal10379((DWORD)(ptUnit), (DWORD)(hRoom))

#define UnitRoomAddToChangedList_zi(hUnit) \
	D2CommonOrdinal10380((DWORD)(hUnit))

#define UnitRoomRemoveUnit_8ei(hUnit) \
	D2CommonOrdinal10381((DWORD)(hUnit))

#define UnitRoomRemoveFromChangedList_r0(hUnit) \
	D2CommonOrdinal10382((DWORD)(hUnit))

#define UnitRoomSortByTileY_n8(ptRoom) \
	D2CommonOrdinal10383((DWORD)(ptRoom))

#define UnitRoomTestUnitInRoom_vro(ptRoom, hUnit) \
	((BOOL)D2CommonOrdinal10384((DWORD)(ptRoom), (DWORD)(hUnit)))

#define UnitRoomLeave_zn1(ptUnit) \
	D2CommonOrdinal10385((DWORD)(ptUnit))

#define UnitRoomClearChangedList_1ps(ptRoom) \
	D2CommonOrdinal10386((DWORD)(ptRoom))

#define UnitIsDoor_hiz(ptUnit) \
	((BYTE)D2CommonOrdinal10387((DWORD)(ptUnit)))

#define UnitTestObjectSubclassBitZero_8(hUnit) \
	D2CommonOrdinal10388((DWORD)(hUnit))

#define UnitGetObjectClassInfoPtr_gm(ptUnit) \
	D2CommonOrdinal10389((DWORD)(ptUnit))

#define UnitGetObjectShrine_60u(ptUnit) \
	D2CommonOrdinal10390((DWORD)(ptUnit))

#define UnitSetObjectShrine_0an(ptUnit, dwValue) \
	D2CommonOrdinal10391((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitGetProximityMetric_1g1(hUnitA, hUnitB) \
	D2CommonOrdinal10392((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitUtilGetDistance_73(hUnit, nX, nY) \
	((int)D2CommonOrdinal10393((DWORD)(hUnit), (DWORD)(nX), (DWORD)(nY)))

#define UnitCalcEdgeDistance_hwn(hUnitA, hUnitB) \
	D2CommonOrdinal10394((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitUtilIsWithinRange_b63(hUnit, ptCoord, dwRange) \
	((BOOL)D2CommonOrdinal10395((DWORD)(hUnit), (DWORD)(ptCoord), (DWORD)(dwRange)))

#define UnitFindsInit_vq0(pPool, ufData, dwRoom, dwX, dwY, dwRadius, dwUnitTest, dwData)           \
	D2CommonOrdinal10396((DWORD)(pPool), (DWORD)(ufData), (DWORD)(dwRoom), (DWORD)(dwX), (DWORD)(dwY), \
		(DWORD)(dwRadius), (DWORD)(dwUnitTest), (DWORD)(dwData))

#define UnitFindsFreeArray_88d(ptRec) \
	D2CommonOrdinal10397((DWORD)(ptRec))

#define UnitFindsFindUnits_wj(ufData) \
	D2CommonOrdinal10398((DWORD)(ufData))

#define UnitFindsSearchRoom_23m(hRoom, paUnits, pfnUnitTest, dwContext) \
	D2CommonOrdinal10400((DWORD)(hRoom), (DWORD)(paUnits), (DWORD)(pfnUnitTest), (DWORD)(dwContext))

#define UnitUtilFindOverlappingUnit_l9(hUnit, pfnTest) \
	D2CommonOrdinal10401((DWORD)(hUnit), (DWORD)(pfnTest))

#define UnitUtilFindUnitAtPoint_hw(hRoom, nX, nY, pfnTest, nSize) \
	D2CommonOrdinal10402((DWORD)(hRoom), (DWORD)(nX), (DWORD)(nY), (DWORD)(pfnTest), (DWORD)(nSize))

#define UnitFindsTestRoomsNear_x9(hDestUnit, hSrcUnit) \
	((BOOL)D2CommonOrdinal10403((DWORD)(hDestUnit), (DWORD)(hSrcUnit)))

#define UnitGetInvRecordIndex_ki(hUnit, bPage) \
	((int)D2CommonOrdinal10404((DWORD)(hUnit), (DWORD)(bPage)))

#define UnitTestObjectHasCollision_dj(hUnit) \
	D2CommonOrdinal10405((DWORD)(hUnit))

#define UnitGetDistanceX_e6l(hUnitA, hUnitB) \
	D2CommonOrdinal10406((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitGetDistanceY_f6(hUnitA, hUnitB) \
	D2CommonOrdinal10407((DWORD)(hUnitA), (DWORD)(hUnitB))

#define UnitPathSetExtra_0ak(hUnit, dwX, dwY) \
	D2CommonOrdinal10408((DWORD)(hUnit), (DWORD)(dwX), (DWORD)(dwY))

#define UnitSyncPosition_1xt(hUnit) \
	D2CommonOrdinal10409((DWORD)(hUnit))

#define UnitSetLinkedUnit_o(ptUnit, pdwPair) \
	D2CommonOrdinal10410((DWORD)(ptUnit), (DWORD)(pdwPair))

#define UnitSetLinkedUnitIds_qzy(ptUnit, dwB4, dwB8) \
	D2CommonOrdinal10411((DWORD)(ptUnit), (DWORD)(dwB4), (DWORD)(dwB8))

#define UnitSetSecondLinkedUnit_khx(ptUnit, pdwPair) \
	D2CommonOrdinal10412((DWORD)(ptUnit), (DWORD)(pdwPair))

#define UnitSetPositionExtra_02(ptUnit, dwTargetX, dwTargetY) \
	D2CommonOrdinal10413((DWORD)(ptUnit), (DWORD)(dwTargetX), (DWORD)(dwTargetY))

#define UnitUtilSetTestCallback_9u(ptUnit, pfnTest, dwKeptTargetType, dwKeptTargetId) \
	D2CommonOrdinal10414((DWORD)(ptUnit), (DWORD)(pfnTest), (DWORD)(dwKeptTargetType),     \
		(DWORD)(dwKeptTargetId))

#define UnitCreatePlrInfo_0l(ptUnit) \
	D2CommonOrdinal10415((DWORD)(ptUnit))

#define UnitFreePlrInfo_4r(dwPool, ptUnit) \
	D2CommonOrdinal10416((DWORD)(dwPool), (DWORD)(ptUnit))

#define UnitSetPlayerName_b4i(ptUnit, pszName) \
	D2CommonOrdinal10417((DWORD)(ptUnit), (DWORD)(pszName))

#define UnitGetPlayerName_y3y(ptUnit) \
	((char *)D2CommonOrdinal10418((DWORD)(ptUnit)))

#define UnitGetPlrInfo_n3(ptUnit) \
	D2CommonOrdinal10419((DWORD)(ptUnit))

#define UnitSetPlayerLevelBits_eb9(ptUnit, dwValue) \
	D2CommonOrdinal10420((DWORD)(ptUnit), (DWORD)(dwValue))

#define UnitGetPlayerLevelBits_1e3(ptUnit) \
	D2CommonOrdinal10421((DWORD)(ptUnit))

#define UnitGetObjectFlags_bjd(ptUnit) \
	((BYTE)D2CommonOrdinal10422((DWORD)(ptUnit)))

#define UnitSetObjectFlags_ov(ptUnit, bValue) \
	D2CommonOrdinal10423((DWORD)(ptUnit), (DWORD)(bValue))

#define UnitTestObjectFlags_19a(ptUnit, bMask) \
	((BOOL)D2CommonOrdinal10424((DWORD)(ptUnit), (DWORD)(bMask)))

#define UnitGetOverlayHeightClass_de(hUnit) \
	D2CommonOrdinal10425((DWORD)(hUnit))

#define UnitCalcArmorClassWithBonus_xxn(hUnit) \
	((int)D2CommonOrdinal10426((DWORD)(hUnit)))

#define UnitGetAttackerIndexedValue_hj(hAttacker) \
	D2CommonOrdinal10427((DWORD)(hAttacker))

#define UnitGetActiveWeapon_krv(hUnit) \
	D2CommonOrdinal10428((DWORD)(hUnit))

#define UnitGetWClassModeValue_25a(ptUnit) \
	D2CommonOrdinal10429((DWORD)(ptUnit))

#define UnitAddAnimOverlay_bs(ptUnit, eOverlay, nFrames) \
	D2CommonOrdinal10430((DWORD)(ptUnit), (DWORD)(eOverlay), (DWORD)(nFrames))

#define UnitGetCombinedStatDelta_2xy(dwArg) \
	D2CommonOrdinal10431((DWORD)(dwArg))

#define UnitCalcGoldLimit_otl(dwArg) \
	D2CommonOrdinal10432((DWORD)(dwArg))

#define UnitApplyPrimaryWeaponSwap_ql(hUnit) \
	D2CommonOrdinal10433((DWORD)(hUnit))

#define UnitApplyEquipStatSwap_94u(hUnit) \
	D2CommonOrdinal10434((DWORD)(hUnit))

#define UnitTestEquipSlotConflict_guw(hUnit, dwItemArg) \
	((BYTE)D2CommonOrdinal10435((DWORD)(hUnit), (DWORD)(dwItemArg)))

#define UnitSyncPlayerRightSkill_l5(ptUnit) \
	D2CommonOrdinal10436((DWORD)(ptUnit))

#define UnitSyncPlayerLeftSkill_9(ptUnit) \
	D2CommonOrdinal10437((DWORD)(ptUnit))

#define UnitGetPlayerRightSkill_qwf(ptUnit) \
	D2CommonOrdinal10438((DWORD)(ptUnit))

#define UnitGetPlayerLeftSkill_ppo(ptUnit) \
	D2CommonOrdinal10439((DWORD)(ptUnit))

#define UnitSetPlayerWeaponId_51(ptUnit, hWeapon) \
	D2CommonOrdinal10440((DWORD)(ptUnit), (DWORD)(hWeapon))

#define UnitGetPlayerWeaponId_k5(ptUnit) \
	D2CommonOrdinal10441((DWORD)(ptUnit))

#define UnitGetPathFlagByte_l1(ptUnit) \
	D2CommonOrdinal10442((DWORD)(ptUnit))

#define UnitSetObjectLinks_7g6(hUnit, dwValue) \
	D2CommonOrdinal10443((DWORD)(hUnit), (DWORD)(dwValue))

#define UnitGetObjectLinks_fe(hUnit) \
	D2CommonOrdinal10444((DWORD)(hUnit))

#define UnitAllocAuxBlock_n1x(hUnit) \
	D2CommonOrdinal10445((DWORD)(hUnit))

#define UnitFreeAuxBlock_gi7(hUnit) \
	D2CommonOrdinal10446((DWORD)(hUnit))

#define StatsListSetValueA_clo(ptStatsList, eStat, nValue) \
	D2CommonOrdinal10447((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nValue))

#define StatsListAddValue_0c3(ptStatsList, eStat, nValue) \
	D2CommonOrdinal10448((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nValue))

#define StatsListSetValueB_lxg(ptStatsList, eStat, nValue) \
	D2CommonOrdinal10449((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nValue))

#define StatsListGetValueA_ax(ptStatsList, nStat) \
	D2CommonOrdinal10450((DWORD)(ptStatsList), (DWORD)(nStat))

#define StatsContainerGetEntry_4ay(ptContainer, nIndex) \
	D2CommonOrdinal10451((DWORD)(ptContainer), (DWORD)(nIndex))

#define StatsListReset_lb0(ptList) \
	D2CommonOrdinal10452((DWORD)(ptList))

#define StatsUnitFreeLists_46o(hUnit) \
	D2CommonOrdinal10453((DWORD)(hUnit))

#define StatsAllocList_67n(dwPool, dwFlags, dwExpiry, dwSourceType, dwSourceId)                   \
	D2CommonOrdinal10454((DWORD)(dwPool), (DWORD)(dwFlags), (DWORD)(dwExpiry), (DWORD)(dwSourceType), \
		(DWORD)(dwSourceId))

#define StatsGetListSourceType_fy1(ptList) \
	D2CommonOrdinal10455((DWORD)(ptList))

#define StatsGetListSourceId_lzp(ptList) \
	D2CommonOrdinal10456((DWORD)(ptList))

#define StatsGetListEndFrame_yal(ptList) \
	D2CommonOrdinal10457((DWORD)(ptList))

#define StatsUnitUnlinkList_ybq(hUnit, ptListVictim) \
	D2CommonOrdinal10458((DWORD)(hUnit), (DWORD)(ptListVictim))

#define StatsUnitLinkList_bw(hUnit, ptList) \
	D2CommonOrdinal10459((DWORD)(hUnit), (DWORD)(ptList))

#define StatsSetListEndFrame_7r(ptStatsList, dwValue) \
	D2CommonOrdinal10460((DWORD)(ptStatsList), (DWORD)(dwValue))

#define StatsSetListRemoveCallback_9o7(ptStatsList, dwValue) \
	D2CommonOrdinal10461((DWORD)(ptStatsList), (DWORD)(dwValue))

#define StatsSetListState_lxp(ptList, dwValue) \
	D2CommonOrdinal10462((DWORD)(ptList), (DWORD)(dwValue))

#define StatsGetListState_rhv(ptList) \
	D2CommonOrdinal10463((DWORD)(ptList))

#define StatsFindListByState_0j(hUnit, dwKey) \
	D2CommonOrdinal10464((DWORD)(hUnit), (DWORD)(dwKey))

#define StatsFindListByMask_t0r(hUnit, dwMask) \
	D2CommonOrdinal10465((DWORD)(hUnit), (DWORD)(dwMask))

#define StatsListFree_1xn(ptList) \
	D2CommonOrdinal10466((DWORD)(ptList))

#define StatsUnitSetActiveStateBit_7p8(hUnit, nShift, fSet) \
	D2CommonOrdinal10467((DWORD)(hUnit), (DWORD)(nShift), (DWORD)(fSet))

#define StatsGetState_yq(hUnit, nShift) \
	D2CommonOrdinal10468((DWORD)(hUnit), (DWORD)(nShift))

#define StatsUnitSetActiveStateValue_r7(hUnit, nShift, fSet) \
	D2CommonOrdinal10469((DWORD)(hUnit), (DWORD)(nShift), (DWORD)(fSet))

#define StatsUnitTestActiveStateBit_3vv(hUnit, nShift) \
	D2CommonOrdinal10470((DWORD)(hUnit), (DWORD)(nShift))

#define StatsUnitTestAnyActiveState_9z(hUnit) \
	((BOOL)D2CommonOrdinal10471((DWORD)(hUnit)))

#define StatsUnitClearActiveStates_30d(hUnit) \
	D2CommonOrdinal10472((DWORD)(hUnit))

#define StatsUnitCommitPendingFlags_pi(hUnit, dwBoss) \
	D2CommonOrdinal10473((DWORD)(hUnit), (DWORD)(dwBoss))

#define StatsUnitGetPendingFlags_90(hUnit) \
	((DWORD *)D2CommonOrdinal10474((DWORD)(hUnit)))

#define StatsGetFive_fw4() \
	D2CommonOrdinal10475()

#define StatsTestStateInOverlayGroup_udw(nShift) \
	((BOOL)D2CommonOrdinal10476((DWORD)(nShift)))

#define StatsTestStateSharedList_li(nShift) \
	((BOOL)D2CommonOrdinal10477((DWORD)(nShift)))

#define StatsTestStateSharedListBase_u1vcj(nShift) \
	((BOOL)D2CommonOrdinal10478((DWORD)(nShift)))

#define StatsTestStateStoresStat_ky14(nShift) \
	((BOOL)D2CommonOrdinal10479((DWORD)(nShift)))

#define StatsUnitTestHasAction_x0(hUnit) \
	((BOOL)D2CommonOrdinal10480((DWORD)(hUnit)))

#define StatsUnitTestOverlayGroup_v79(hUnit) \
	((BOOL)D2CommonOrdinal10481((DWORD)(hUnit)))

#define StatsTestStatePassesOn_01a(nShift) \
	((BOOL)D2CommonOrdinal10482((DWORD)(nShift)))

#define StatsTestStateSendsValue_m08n(nShift) \
	((BOOL)D2CommonOrdinal10483((DWORD)(nShift)))

#define StatsTestStateSendsTwoValues_glubq(nShift) \
	((BOOL)D2CommonOrdinal10484((DWORD)(nShift)))

#define StatsTestStateSetAll_iz46(nShift) \
	((BOOL)D2CommonOrdinal10485((DWORD)(nShift)))

#define StatsTestStateSetNoneA_n5n9(nShift) \
	((BOOL)D2CommonOrdinal10486((DWORD)(nShift)))

#define StatsTestStateSetNoneB_4vo(nShift) \
	((BOOL)D2CommonOrdinal10487((DWORD)(nShift)))

#define StatsUnitGetZero_sd(hUnit) \
	D2CommonOrdinal10488((DWORD)(hUnit))

#define StatsUnitClearFieldEc_hb2(hUnit) \
	D2CommonOrdinal10489((DWORD)(hUnit))

#define StatsUnitCallChanged_6rc(hUnit, dwArg, eStat, pfnChangeFunction) \
	D2CommonOrdinal10490((DWORD)(hUnit), (DWORD)(dwArg), (DWORD)(eStat), (DWORD)(pfnChangeFunction))

#define StatsUnitCallChangedAll_dti(hUnit, dwArg, pfnChangeFunction) \
	D2CommonOrdinal10491((DWORD)(hUnit), (DWORD)(dwArg), (DWORD)(pfnChangeFunction))

#define StatsUnitClampToMax_l6(hUnit) \
	D2CommonOrdinal10492((DWORD)(hUnit))

#define StatsUnitFreeStateLists_m78(hUnit) \
	D2CommonOrdinal10493((DWORD)(hUnit))

#define StatsUnitExpireLists_47z(hUnit, nFrame) \
	D2CommonOrdinal10494((DWORD)(hUnit), (DWORD)(nFrame))

#define StatsUnitSetValue_wz(hUnit, eStat, nValue) \
	D2CommonOrdinal10495((DWORD)(hUnit), (DWORD)(eStat), (DWORD)(nValue))

#define StatsUnitAddValue_isb(hUnit, eStat, nValue) \
	D2CommonOrdinal10496((DWORD)(hUnit), (DWORD)(eStat), (DWORD)(nValue))

#define StatsUnitGetValue_8t(hUnit, eStat) \
	((int)D2CommonOrdinal10497((DWORD)(hUnit), (DWORD)(eStat)))

#define StatsGetTotalValue_xbn(hUnit, nStat) \
	D2CommonOrdinal10498((DWORD)(hUnit), (DWORD)(nStat))

#define StatsUnitGetBaseValue_ebl(hUnit, eStat) \
	((int)D2CommonOrdinal10499((DWORD)(hUnit), (DWORD)(eStat)))

#define StatsUnitGetBonusValue_mvw(hUnit, eStat) \
	((int)D2CommonOrdinal10500((DWORD)(hUnit), (DWORD)(eStat)))

#define StatsUnitApplyDye_t2(hCloth, hDye, nMode) \
	D2CommonOrdinal10501((DWORD)(hCloth), (DWORD)(hDye), (DWORD)(nMode))

#define StatsUnitRemoveDye_668(hCloth, hDye) \
	D2CommonOrdinal10502((DWORD)(hCloth), (DWORD)(hDye))

#define StatsUnitRebuildExport_4vl(hUnit) \
	D2CommonOrdinal10503((DWORD)(hUnit))

#define StatsUnitAllocStats_6bb(hUnit, dwFlags) \
	D2CommonOrdinal10504((DWORD)(hUnit), (DWORD)(dwFlags))

#define StatsUnitFreeStats_fyl(hUnit) \
	D2CommonOrdinal10505((DWORD)(hUnit))

#define StatsSetListEndFrameSecond_ls7(ptStatsList, dwValue) \
	D2CommonOrdinal10506((DWORD)(ptStatsList), (DWORD)(dwValue))

#define StatsGetGlobalListEndFrame_vrl(ptStatsList) \
	D2CommonOrdinal10507((DWORD)(ptStatsList))

#define StatsTestHasOverlay_5mo(hUnit) \
	((BOOL)D2CommonOrdinal10508((DWORD)(hUnit)))

#define StatsListSetValuePacked_ukl(ptStatsList, eStat, nLow, nHigh) \
	D2CommonOrdinal10509((DWORD)(ptStatsList), (DWORD)(eStat), (DWORD)(nLow), (DWORD)(nHigh))

#define StatsListGetValueB_kd(ptStatsList, nStat) \
	D2CommonOrdinal10510((DWORD)(ptStatsList), (DWORD)(nStat))

#define StatsUnitClearHasOverlay_vff(hUnit) \
	D2CommonOrdinal10511((DWORD)(hUnit))

#define StatsUnitSetHasOverlay_zs(hUnit) \
	D2CommonOrdinal10512((DWORD)(hUnit))

#define StatsTestModifying_2eq(hUnit) \
	((BOOL)D2CommonOrdinal10513((DWORD)(hUnit)))

#define StatsUnitTestLightColor_f9(hUnit) \
	((BOOL)D2CommonOrdinal10514((DWORD)(hUnit)))

#define StatsUnitTestToHitRaised_3r(hUnit) \
	((BOOL)D2CommonOrdinal10515((DWORD)(hUnit)))

#define StatsUnitTestDamageRaised_p6d(hUnit) \
	((BOOL)D2CommonOrdinal10516((DWORD)(hUnit)))

#define StatsUnitTestArmorClassRaised_q7o(hUnit) \
	((BOOL)D2CommonOrdinal10517((DWORD)(hUnit)))

#define StatsUnitTestFireResistRaised_eeb(hUnit) \
	((BOOL)D2CommonOrdinal10518((DWORD)(hUnit)))

#define StatsUnitTestColdResistRaised_3y3(hUnit) \
	((BOOL)D2CommonOrdinal10519((DWORD)(hUnit)))

#define StatsUnitTestLightResistRaised_y6(hUnit) \
	((BOOL)D2CommonOrdinal10520((DWORD)(hUnit)))

#define StatsUnitTestPoisonResistRaised_4h9(hUnit) \
	((BOOL)D2CommonOrdinal10521((DWORD)(hUnit)))

#define StatsUnitTestToHitLowered_vzk(hUnit) \
	((BOOL)D2CommonOrdinal10522((DWORD)(hUnit)))

#define StatsUnitTestDamageLowered_fg7(hUnit) \
	((BOOL)D2CommonOrdinal10523((DWORD)(hUnit)))

#define StatsUnitTestArmorClassLowered_6l(hUnit) \
	((BOOL)D2CommonOrdinal10524((DWORD)(hUnit)))

#define StatsUnitTestFireResistLowered_0os(hUnit) \
	((BOOL)D2CommonOrdinal10525((DWORD)(hUnit)))

#define StatsUnitTestColdResistLowered_md(hUnit) \
	((BOOL)D2CommonOrdinal10526((DWORD)(hUnit)))

#define StatsUnitTestLightResistLowered_bvb(hUnit) \
	((BOOL)D2CommonOrdinal10527((DWORD)(hUnit)))

#define StatsUnitTestPoisonResistLowered_ih(hUnit) \
	((BOOL)D2CommonOrdinal10528((DWORD)(hUnit)))

#define StatsUnitTestMatchState_2j(hUnit) \
	((BOOL)D2CommonOrdinal10529((DWORD)(hUnit)))

#define StatsUnitTestOwnedState_24(hUnit) \
	((BOOL)D2CommonOrdinal10530((DWORD)(hUnit)))

#define StatsTestStateOwned_8xv2(nShift) \
	((BOOL)D2CommonOrdinal10531((DWORD)(nShift)))

#define StatsUnitTestStateKept_1zi(hUnit, nShift) \
	((BOOL)D2CommonOrdinal10532((DWORD)(hUnit), (DWORD)(nShift)))

#define StatsUnitTestStateGroupA_sys(hUnit) \
	((BOOL)D2CommonOrdinal10533((DWORD)(hUnit)))

#define StatsTestStateGroupA_34(nShift) \
	((BOOL)D2CommonOrdinal10534((DWORD)(nShift)))

#define StatsUnitTestStateGroupB_y7p(hUnit) \
	((BOOL)D2CommonOrdinal10535((DWORD)(hUnit)))

#define StatsTestStateGroupB_9n(nShift) \
	((BOOL)D2CommonOrdinal10536((DWORD)(nShift)))

#define StatsUnitTestRegenBaseOnly_0s(hUnit) \
	((BOOL)D2CommonOrdinal10537((DWORD)(hUnit)))

#define StatsUnitTestStateGroupC_6i(hUnit) \
	((BOOL)D2CommonOrdinal10538((DWORD)(hUnit)))

#define StatsUnitTestNoColors_19(hUnit) \
	((BOOL)D2CommonOrdinal10539((DWORD)(hUnit)))

#define StatsUnitGetAlignment_qs4(hUnit) \
	D2CommonOrdinal10540((DWORD)(hUnit))

#define StatsUnitsTestSameAlignment_ed(hUnitA, hUnitB) \
	((BOOL)D2CommonOrdinal10541((DWORD)(hUnitA), (DWORD)(hUnitB)))

#define StatsUnitCalcMaxHp_kb(hUnit) \
	((int)D2CommonOrdinal10542((DWORD)(hUnit)))

#define StatsUnitCalcMaxMana_if8(hUnit) \
	((int)D2CommonOrdinal10543((DWORD)(hUnit)))

#define StatsUnitCalcMaxStamina_61y(hUnit) \
	((int)D2CommonOrdinal10544((DWORD)(hUnit)))

#define StatsUnitCalcMaxDurability_0a(hUnit) \
	((int)D2CommonOrdinal10545((DWORD)(hUnit)))

#define StatsUnitCalcMaxDamage_a6a(hUnit) \
	((int)D2CommonOrdinal10546((DWORD)(hUnit)))

#define StatsUnitCalcMinDamage_gg4(hUnit) \
	((int)D2CommonOrdinal10547((DWORD)(hUnit)))

#define StatsUnitCalcArmorClass_dxp(hUnit) \
	((int)D2CommonOrdinal10548((DWORD)(hUnit)))

#define ExcelParseRecords_lx8(file, ptDataTable, pRecords, nMemHgt, nMemSpan)                  \
	D2CommonOrdinal10549((DWORD)(file), (DWORD)(ptDataTable), (DWORD)(pRecords), (DWORD)(nMemHgt), \
		(DWORD)(nMemSpan))

#define ExcelOpen_aqf(pBuffer, nSize) \
	D2CommonOrdinal10550((DWORD)(pBuffer), (DWORD)(nSize))

#define ExcelFileFree_rwu(ptFile) \
	D2CommonOrdinal10551((DWORD)(ptFile))

#define ExcelFileGetRowCount_008(ptFile) \
	D2CommonOrdinal10552((DWORD)(ptFile))

#define DataTblsFreeAll_wq35() \
	D2CommonOrdinal10553()

#define DataTblsLoadAll_a27(hArchive, dwLoadFiles, dwLoadSubFiles) \
	D2CommonOrdinal10554((DWORD)(hArchive), (DWORD)(dwLoadFiles), (DWORD)(dwLoadSubFiles))

#define DataTblsLoadExcelFile_00u(hArchive, pszName, pnSize) \
	((void *)D2CommonOrdinal10555((DWORD)(hArchive), (DWORD)(pszName), (DWORD)(pnSize)))

#define DataTblsAllocAndTokenize_ryb(pDescriptors, pBuffer, nSize, pnRows, nStride)                     \
	((void *)D2CommonOrdinal10556((DWORD)(pDescriptors), (DWORD)(pBuffer), (DWORD)(nSize), (DWORD)(pnRows), \
		(DWORD)(nStride)))

#define DataTblsFreeBlock_3nfh(p) \
	D2CommonOrdinal10557((DWORD)(p))

#define DataTblsNothing_hnj(dwUnused1, dwUnused2, dwUnused3, dwUnused4) \
	D2CommonOrdinal10558((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3), (DWORD)(dwUnused4))

#define DataTblsGetCharStats_2e(nClass) \
	D2CommonOrdinal10559((DWORD)(nClass))

#define MonsterTblsGetStats_e3(nClass) \
	D2CommonOrdinal10560((DWORD)(nClass))

#define MissileTblsGetMissile_ga(eMissile) \
	D2CommonOrdinal10561((DWORD)(eMissile))

#define MissileTblsGetVel_fq(eMissile) \
	((int)D2CommonOrdinal10562((DWORD)(eMissile)))

#define OverlayTblsGetOverlay_vu(eOverlay) \
	D2CommonOrdinal10563((DWORD)(eOverlay))

#define MonsterTblsGetRun_iy(nClass, pnRunCount, pnRunIndex) \
	((BOOL)D2CommonOrdinal10564((DWORD)(nClass), (DWORD)(pnRunCount), (DWORD)(pnRunIndex)))

#define DataTblsGetCharStatsTxt_0ry() \
	D2CommonOrdinal10565()

#define DataTblsGetSkill_1br(nSkill) \
	D2CommonOrdinal10566((DWORD)(nSkill))

#define DataTblsGetSkillCount_08fc() \
	((int)D2CommonOrdinal10567())

#define ArenaGetZero_dgk() \
	D2CommonOrdinal10568()

#define ItemTblsGetItemStatsDesc_mm() \
	((void *)D2CommonOrdinal10569())

#define ItemTblsGetItemStats_wb2(nIndex) \
	D2CommonOrdinal10570((DWORD)(nIndex))

#define ItemTblsFindItemByCode_dct(dwCode, pnIndex) \
	D2CommonOrdinal10571((DWORD)(dwCode), (DWORD)(pnIndex))

#define ItemTblsFindItemIndexByCode_bqk8(dwCode) \
	((int)D2CommonOrdinal10572((DWORD)(dwCode)))

#define ItemTblsGetMagicAffixDesc_qt() \
	((void *)D2CommonOrdinal10573())

#define ItemTblsGetMagicAffix_y7f(nIndex) \
	D2CommonOrdinal10574((DWORD)(nIndex))

#define ItemTblsGetRareAffixDesc_9l() \
	((void *)D2CommonOrdinal10575())

#define ItemTblsGetRareAffix_iv(nIndex) \
	D2CommonOrdinal10576((DWORD)(nIndex))

#define ItemTblsGetUniqueItemDesc_nu() \
	((void *)D2CommonOrdinal10577())

#define ItemTblsGetUniqueItem_b8q(nIndex) \
	D2CommonOrdinal10578((DWORD)(nIndex))

#define ItemTblsGetSetItemDesc_pg() \
	((void *)D2CommonOrdinal10579())

#define ItemTblsGetSetItem_sat(nIndex) \
	D2CommonOrdinal10580((DWORD)(nIndex))

#define ItemTblsGetQualityItemDesc_wbg() \
	((void *)D2CommonOrdinal10581())

#define ItemTblsGetQualityItem_znw(nIndex) \
	D2CommonOrdinal10582((DWORD)(nIndex))

#define ItemTblsGetLowQualityItemDesc_vc9() \
	((void *)D2CommonOrdinal10583())

#define ItemTblsGetLowQualityItem_us7(nIndex) \
	D2CommonOrdinal10584((DWORD)(nIndex))

#define ItemTblsGetGemDesc_4yk() \
	((void *)D2CommonOrdinal10585())

#define ItemTblsGetGem_28(nIndex) \
	D2CommonOrdinal10586((DWORD)(nIndex))

#define ItemTblsGetBookDesc_5d() \
	((void *)D2CommonOrdinal10587())

#define ItemTblsGetBook_f7w(nIndex) \
	D2CommonOrdinal10588((DWORD)(nIndex))

#define ItemTblsGetItemRatioDesc_u7() \
	((void *)D2CommonOrdinal10589())

#define ItemTblsGetItemRatio_7z(dwItemClassIndex, bUnused) \
	D2CommonOrdinal10590((DWORD)(dwItemClassIndex), (BYTE)(bUnused))

#define ObjTblsGetShrine_6n0(nIndex) \
	D2CommonOrdinal10591((DWORD)(nIndex))

#define ObjTblsGetShrineCount_2waa() \
	((int)D2CommonOrdinal10592())

#define ObjTblsGetObject_stg(nIndex) \
	D2CommonOrdinal10593((DWORD)(nIndex))

#define ObjTblsGetObjGroup_fp(nIndex) \
	D2CommonOrdinal10594((DWORD)(nIndex))

#define DataTblsGetExperience_b8e(nClass, nLevel) \
	D2CommonOrdinal10595((DWORD)(nClass), (DWORD)(nLevel))

#define DataTblsGetMaxLevel_nxgd(nClass) \
	((int)D2CommonOrdinal10596((DWORD)(nClass)))

#define DataTblsGetLevelFromExperience_ao(nClass, dwExperience) \
	((int)D2CommonOrdinal10597((DWORD)(nClass), (DWORD)(dwExperience)))

#define LvlTblsGetLevelData_9zg(eLevelID) \
	D2CommonOrdinal10598((DWORD)(eLevelID))

#define LvlTblsGetRain_ng8(eLevelID) \
	((BYTE)D2CommonOrdinal10599((DWORD)(eLevelID)))

#define LvlTblsGetMud_5ay(eLevelID) \
	((BYTE)D2CommonOrdinal10600((DWORD)(eLevelID)))

#define LvlTblsGetNoPer_iohg(eLevelID) \
	((BYTE)D2CommonOrdinal10601((DWORD)(eLevelID)))

#define InvTblsGetInvRect_a4(nIndex, ptRect) \
	D2CommonOrdinal10602((DWORD)(nIndex), (DWORD)(ptRect))

#define InvTblsGetGrid_wc(nIndex, ptGrid) \
	D2CommonOrdinal10603((DWORD)(nIndex), (DWORD)(ptGrid))

#define InvTblsGetBodyLoc_jjc(nIndex, ptBodyLoc, nLoc) \
	D2CommonOrdinal10604((DWORD)(nIndex), (DWORD)(ptBodyLoc), (DWORD)(nLoc))

#define BeltTblsGetBelt_r85(nIndex, ptBelt) \
	D2CommonOrdinal10605((DWORD)(nIndex), (DWORD)(ptBelt))

#define BeltTblsGetBox_6t(nIndex, ptBox, nBox) \
	D2CommonOrdinal10606((DWORD)(nIndex), (DWORD)(ptBox), (DWORD)(nBox))

#define AnimTblsSetUnitAnimSpeed_l4(hUnit, dwSpeed) \
	D2CommonOrdinal10607((DWORD)(hUnit), (DWORD)(dwSpeed))

#define AnimTblsGetAnimInfo_3su(pszName, pdwFrames, pdwSpeed, pdwFirstFrame) \
	D2CommonOrdinal10608((DWORD)(pszName), (DWORD)(pdwFrames), (DWORD)(pdwSpeed), (DWORD)(pdwFirstFrame))

#define MonsterTblsSetVelocity_csno(nClass, nVelocity) \
	D2CommonOrdinal10609((DWORD)(nClass), (DWORD)(nVelocity))

#define TokTblsGetPlayerDesc_d35() \
	((void *)D2CommonOrdinal10610())

#define TokTblsGetMonsterDesc_kq() \
	((void *)D2CommonOrdinal10611())

#define TokTblsGetObjectDesc_f59() \
	((void *)D2CommonOrdinal10612())

#define TokTblsGetPlayerToken_lup(nIndex, nType) \
	D2CommonOrdinal10613((DWORD)(nIndex), (DWORD)(nType))

#define TokTblsGetMonsterToken_165(nIndex, nType) \
	D2CommonOrdinal10614((DWORD)(nIndex), (DWORD)(nType))

#define TokTblsGetObjectToken_4cb(nIndex, nType) \
	D2CommonOrdinal10615((DWORD)(nIndex), (DWORD)(nType))

#define TokTblsGetComponent_wz(eComponent) \
	D2CommonOrdinal10616((DWORD)(eComponent))

#define TokTblsGetArmor_v6m(nIndex) \
	D2CommonOrdinal10617((DWORD)(nIndex))

#define MonsterTblsGetRandomUniqueTitle_z4v(hUnit) \
	((WORD *)D2CommonOrdinal10618((DWORD)(hUnit)))

#define MonsterTblsGetRandomUniquePrefix_h1(hUnit) \
	((WORD *)D2CommonOrdinal10619((DWORD)(hUnit)))

#define MonsterTblsRollUniqueSuffix_e(hUnit) \
	((WORD *)D2CommonOrdinal10620((DWORD)(hUnit)))

#define MonsterTblsRollUniqueAppellation_e0(hUnit) \
	((WORD *)D2CommonOrdinal10621((DWORD)(hUnit)))

#define MonsterTblsGetTreasureClassDesc_mpg() \
	((void *)D2CommonOrdinal10622())

#define MonsterTblsGetTreasureClass_6f(nIndex) \
	D2CommonOrdinal10623((DWORD)(nIndex))

#define MonsterTblsGetMonItemPercentDesc_qp5() \
	((void *)D2CommonOrdinal10624())

#define MonsterTblsGetMonItemPercent_e7(nIndex) \
	D2CommonOrdinal10625((DWORD)(nIndex))

#define ArenaGetCharTemplateCount_cvki7() \
	((int)D2CommonOrdinal10626())

#define ArenaGetCharTemplate_5u(nTemplate, nLevel) \
	D2CommonOrdinal10627((DWORD)(nTemplate), (DWORD)(nLevel))

#define ArenaGetCharTemplateClass_23p(nTemplate, nLevel) \
	((int)D2CommonOrdinal10628((DWORD)(nTemplate), (DWORD)(nLevel)))

#define TransformTblsWarnStub_nth(dwUnused1, dwUnused2) \
	D2CommonOrdinal10629((DWORD)(dwUnused1), (DWORD)(dwUnused2))

#define MonsterTblsGetSuperUnique_l5c(nIndex) \
	D2CommonOrdinal10630((DWORD)(nIndex))

#define MonsterTblsTestSecondIsSel_hg(hMonster) \
	((BOOL)D2CommonOrdinal10631((DWORD)(hMonster)))

#define MonsterTblsTestNeverSel_nu(hMonster) \
	((BOOL)D2CommonOrdinal10632((DWORD)(hMonster)))

#define ItemTblsGetGambleItems_yc1() \
	((int *)D2CommonOrdinal10633())

#define OverlayTblsGetFrames_60b(eOverlay) \
	((int)D2CommonOrdinal10634((DWORD)(eOverlay)))

#define OverlayTblsGetPreDraw_rg1(eOverlay) \
	((int)D2CommonOrdinal10635((DWORD)(eOverlay)))

#define OverlayTblsGetXoffset_04c1(eOverlay) \
	((int)D2CommonOrdinal10636((DWORD)(eOverlay)))

#define OverlayTblsGetYoffset_om9(eOverlay) \
	((int)D2CommonOrdinal10637((DWORD)(eOverlay)))

#define OverlayTblsGetTrans_hesk(eOverlay) \
	((int)D2CommonOrdinal10638((DWORD)(eOverlay)))

#define OverlayTblsGetLight_t5(eOverlay, pnInitRadius, pnRadius, pbRed, pbGreen, pbBlue)                \
	((BOOL)D2CommonOrdinal10639((DWORD)(eOverlay), (DWORD)(pnInitRadius), (DWORD)(pnRadius), (DWORD)(pbRed), \
		(DWORD)(pbGreen), (DWORD)(pbBlue)))

#define OverlayTblsGet1ofN_n4e(eOverlay) \
	((int)D2CommonOrdinal10640((DWORD)(eOverlay)))

#define OverlayTblsGetDir_p0(eOverlay) \
	((int)D2CommonOrdinal10641((DWORD)(eOverlay)))

#define OverlayTblsGetAnimSequence_bt0(hUnit) \
	D2CommonOrdinal10642((DWORD)(hUnit))

#define SequenceGetLengthFixed_x7(hUnit) \
	D2CommonOrdinal10643((DWORD)(hUnit))

#define SequenceGetFrameCount_0sl(hUnit) \
	D2CommonOrdinal10644((DWORD)(hUnit))

#define TokTblsGetFrameData_eu(pBase, nFrame, ppDataPtr, pdwRate, pdwField08, pdwClass)    \
	D2CommonOrdinal10645((DWORD)(pBase), (DWORD)(nFrame), (DWORD)(ppDataPtr), (DWORD)(pdwRate), \
		(DWORD)(pdwField08), (DWORD)(pdwClass))

#define TokTblsGetFrameClass_vv(pBase, nFrame, pdwClass) \
	D2CommonOrdinal10646((DWORD)(pBase), (DWORD)(nFrame), (DWORD)(pdwClass))

#define ITEMSCreateItemData_eg(dwPool, hItem) \
	D2CommonOrdinal10647((DWORD)(dwPool), (DWORD)(hItem))

#define ITEMSFreeItemData_uc(dwPool, hItem) \
	D2CommonOrdinal10648((DWORD)(dwPool), (DWORD)(hItem))

#define ITEMSGetCategory_c9(hItem) \
	((BYTE)D2CommonOrdinal10649((DWORD)(hItem)))

#define ITEMSSetCategory_0yb(hItem, bCategory) \
	D2CommonOrdinal10650((DWORD)(hItem), (BYTE)(bCategory))

#define ITEMSGetItemSeed_bd3(hItem) \
	((void *)D2CommonOrdinal10651((DWORD)(hItem)))

#define ITEMSAdvanceItemSeed_dr(hItem) \
	D2CommonOrdinal10652((DWORD)(hItem))

#define ITEMSGetItemSeedValue_g0t(hItem) \
	D2CommonOrdinal10653((DWORD)(hItem))

#define ITEMSSetItemSeedValue_vsf(hItem, dwSeedValue) \
	D2CommonOrdinal10654((DWORD)(hItem), (DWORD)(dwSeedValue))

#define ITEMSDataGetModType_wcb(hItem) \
	D2CommonOrdinal10655((DWORD)(hItem))

#define ITEMSDataSetModType_du(hItem, dwValue) \
	D2CommonOrdinal10656((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetMagicPrefixAt_jz(hItem, nIndex) \
	D2CommonOrdinal10657((DWORD)(hItem), (DWORD)(nIndex))

#define ITEMSDataSetMagicPrefixAt_8wt(hItem, dwValue, nIndex) \
	D2CommonOrdinal10658((DWORD)(hItem), (DWORD)(dwValue), (DWORD)(nIndex))

#define ITEMSDataGetMagicSuffixAt_v0k(hItem, nIndex) \
	D2CommonOrdinal10659((DWORD)(hItem), (DWORD)(nIndex))

#define ITEMSDataSetMagicSuffixAt_oc(hItem, dwValue, nIndex) \
	D2CommonOrdinal10660((DWORD)(hItem), (DWORD)(dwValue), (DWORD)(nIndex))

#define ITEMSDataGetRarePrefix_tj(hItem) \
	D2CommonOrdinal10661((DWORD)(hItem))

#define ITEMSDataSetRarePrefix_sc(hItem, dwValue) \
	D2CommonOrdinal10662((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetRareSuffix_7d(hItem) \
	D2CommonOrdinal10663((DWORD)(hItem))

#define ITEMSDataSetRareSuffix_kid(hItem, dwValue) \
	D2CommonOrdinal10664((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataTestFlags_z4(hItem, dwMask) \
	D2CommonOrdinal10665((DWORD)(hItem), (DWORD)(dwMask))

#define ITEMSDataSetFlags_grk(hItem, dwMask, fSet) \
	D2CommonOrdinal10666((DWORD)(hItem), (DWORD)(dwMask), (DWORD)(fSet))

#define ITEMSDataGetFlags_py4(hItem) \
	D2CommonOrdinal10667((DWORD)(hItem))

#define ITEMSDataTestCmdFlags_r8(hItem, dwMask) \
	D2CommonOrdinal10668((DWORD)(hItem), (DWORD)(dwMask))

#define ITEMSDataSetCmdFlags_hxe(hItem, dwMask, fSet) \
	D2CommonOrdinal10669((DWORD)(hItem), (DWORD)(dwMask), (DWORD)(fSet))

#define ITEMSDataGetCmdFlags_f5(hItem) \
	D2CommonOrdinal10670((DWORD)(hItem))

#define ITEMSDataSetMagicPrefix_13z(hItem, dwValue) \
	D2CommonOrdinal10671((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetMagicPrefix_h43(hItem) \
	D2CommonOrdinal10672((DWORD)(hItem))

#define ITEMSDataSetMagicSuffix_hrp(hItem, dwValue) \
	D2CommonOrdinal10673((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetMagicSuffix_cu0(hItem) \
	D2CommonOrdinal10674((DWORD)(hItem))

#define ITEMSGetLevelId_dr(hItem) \
	D2CommonOrdinal10675((DWORD)(hItem))

#define ITEMSSetLevelId_nw(hItem, nLevelId) \
	D2CommonOrdinal10676((DWORD)(hItem), (DWORD)(nLevelId))

#define ITEMSDataGetPage_7vn(hItem) \
	((BYTE)D2CommonOrdinal10677((DWORD)(hItem)))

#define ITEMSDataSetPage_13b(hItem, bValue) \
	D2CommonOrdinal10678((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSDataGetSwapPage_bj(hItem) \
	((BYTE)D2CommonOrdinal10679((DWORD)(hItem)))

#define ITEMSDataSetSwapPage_9n(hItem, bValue) \
	D2CommonOrdinal10680((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSGetNameBuffer_66(hItem) \
	((char *)D2CommonOrdinal10681((DWORD)(hItem)))

#define ITEMSSetNameBuffer_2n0(hItem, pszSrc) \
	D2CommonOrdinal10682((DWORD)(hItem), (DWORD)(pszSrc))

#define ITEMSDataGetEarLevel_gx(hItem) \
	((BYTE)D2CommonOrdinal10683((DWORD)(hItem)))

#define ITEMSDataSetEarLevel_i(hItem, bValue) \
	D2CommonOrdinal10684((DWORD)(hItem), (BYTE)(bValue))

#define ITEMSDataGetGfxIndex_ug8(hItem) \
	((BYTE)D2CommonOrdinal10685((DWORD)(hItem)))

#define ITEMSDataSetGfxIndex_5s(hItem, bValue) \
	D2CommonOrdinal10686((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSIsWeapon_5(hItem) \
	D2CommonOrdinal10687((DWORD)(hItem))

#define ITEMSIsWeaponNoCheck_0054(dwItemClassIndex) \
	D2CommonOrdinal10688((DWORD)(dwItemClassIndex))

#define ITEMSDataGetUniqueOrSetRow_0xv(hItem) \
	D2CommonOrdinal10689((DWORD)(hItem))

#define ITEMSDataSetUniqueOrSetRow_9w0(hItem, dwValue) \
	D2CommonOrdinal10690((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataSetOwnerId_80(hItem, dwValue) \
	D2CommonOrdinal10691((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSDataGetOwnerId_0xb(hItem) \
	D2CommonOrdinal10692((DWORD)(hItem))

#define ITEMSIsArmor_y0n(hItem) \
	D2CommonOrdinal10693((DWORD)(hItem))

#define ITEMSIsArmorNoCheck_x5nq(dwItemClassIndex) \
	D2CommonOrdinal10694((DWORD)(dwItemClassIndex))

#define ITEMSTestHasBodyLoc_0e(hItem) \
	D2CommonOrdinal10695((DWORD)(hItem))

#define ITEMSIsMiscellaneousNoCheck_29y(dwItemClassIndex) \
	D2CommonOrdinal10696((DWORD)(dwItemClassIndex))

#define ITEMSIsMiscellaneous_716(hItem) \
	D2CommonOrdinal10697((DWORD)(hItem))

#define ITEMSGetZeroA_30bu(dwUnused1) \
	D2CommonOrdinal10698((DWORD)(dwUnused1))

#define ITEMSGetZeroB_0141h(dwUnused1) \
	D2CommonOrdinal10699((DWORD)(dwUnused1))

#define ITEMSGetConstantFive_6bt(dwUnused1) \
	D2CommonOrdinal10700((DWORD)(dwUnused1))

#define ITEMSTestSellable_i2w(hItem) \
	((BOOL)D2CommonOrdinal10701((DWORD)(hItem)))

#define ITEMSGetTypeWClass_6on(hItem) \
	D2CommonOrdinal10702((DWORD)(hItem))

#define ITEMSGetTypeTwoHandedWClass_4rh(hItem) \
	D2CommonOrdinal10703((DWORD)(hItem))

#define ITEMSGetTypeCode_w3(hItem) \
	D2CommonOrdinal10704((DWORD)(hItem))

#define ITEMSGetTypeAlternateGfxOrCode_4bp(hItem) \
	D2CommonOrdinal10705((DWORD)(hItem))

#define ITEMSGetTypeComponent_ts(hItem) \
	((BYTE)D2CommonOrdinal10706((DWORD)(hItem)))

#define ITEMSGetTypeInvWidthHeight_04(hItem, pbInvWidth, pbInvHeight, pszFile, nLine) \
	D2CommonOrdinal10707((DWORD)(hItem), (DWORD)(pbInvWidth), (DWORD)(pbInvHeight), (DWORD)(pszFile), (DWORD)(nLine))

#define ITEMSGetTypeBodyLocs_0ta(hItem, pbBodyLoc1, pbBodyLoc2) \
	D2CommonOrdinal10708((DWORD)(hItem), (DWORD)(pbBodyLoc1), (DWORD)(pbBodyLoc2))

#define ITEMSGetType_4qv(hItem) \
	D2CommonOrdinal10709((DWORD)(hItem))

#define ITEMSGetTypeNoCheck_c9l(dwItemClassIndex) \
	D2CommonOrdinal10710((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeLevel_7m(hItem) \
	((BYTE)D2CommonOrdinal10711((DWORD)(hItem)))

#define ITEMSMaskFlags_b7k7(dwFlagsA, dwFlagsB) \
	D2CommonOrdinal10712((DWORD)(dwFlagsA), (DWORD)(dwFlagsB))

#define ITEMSSetOrClearFlags_5rw(pdwFlags, dwMask, fSet) \
	D2CommonOrdinal10713((DWORD)(pdwFlags), (DWORD)(dwMask), (DWORD)(fSet))

#define ITEMSTestFitsInventorySpace_cor(hItem, hOwner, pnFitsWidth, pnFitsHeight, pnFitsCount)     \
	D2CommonOrdinal10714((DWORD)(hItem), (DWORD)(hOwner), (DWORD)(pnFitsWidth), (DWORD)(pnFitsHeight), \
		(DWORD)(pnFitsCount))

#define ITEMSGetRequiredLevel_hb(hItem) \
	((int)D2CommonOrdinal10715((DWORD)(hItem)))

#define ITEMSTestTypeBodyLocEqual_70(hItem, dwValue) \
	D2CommonOrdinal10716((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSGetTypeThrowable_q70(hItem) \
	D2CommonOrdinal10717((DWORD)(hItem))

#define ITEMSGetTypeMissileType_q9s(hUnit) \
	D2CommonOrdinal10718((DWORD)(hUnit))

#define ITEMSGetTypeRangeAdder_xi(hUnit) \
	((BYTE)D2CommonOrdinal10719((DWORD)(hUnit)))

#define ITEMSGetTypeThrowableNoCheck_52(dwItemClassIndex) \
	D2CommonOrdinal10720((DWORD)(dwItemClassIndex))

#define ITEMSTestTypeWClassEqualNoCheck_9wu(dwItemClassIndex, dwValue) \
	D2CommonOrdinal10721((DWORD)(dwItemClassIndex), (DWORD)(dwValue))

#define ITEMSTestTypeWClassEqual_x(hItem, dwValue) \
	D2CommonOrdinal10722((DWORD)(hItem), (DWORD)(dwValue))

#define ITEMSGetTypeQuivered_i4(hItem) \
	D2CommonOrdinal10723((DWORD)(hItem))

#define ITEMSGetTypeQuiveredNoCheck_f2nx(dwItemClassIndex) \
	D2CommonOrdinal10724((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeTwoHanded_vj(hItem) \
	D2CommonOrdinal10725((DWORD)(hItem))

#define ITEMSGetTypeTwoHandedNoCheck_z7fw0(dwItemClassIndex) \
	D2CommonOrdinal10726((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeStackable_e3m(hItem) \
	D2CommonOrdinal10727((DWORD)(hItem))

#define ITEMSGetTypeBelt_1r(hItem) \
	D2CommonOrdinal10728((DWORD)(hItem))

#define ITEMSTestTypeGroupMatch_rjk(hItem1, hItem2) \
	D2CommonOrdinal10729((DWORD)(hItem1), (DWORD)(hItem2))

#define ITEMSTestAutobeltOrFits_qoq4(ptInventory, hItem) \
	D2CommonOrdinal10730((DWORD)(ptInventory), (DWORD)(hItem))

#define ITEMSGetTypeUseable_cu(hItem) \
	D2CommonOrdinal10731((DWORD)(hItem))

#define ITEMSGetTypeUnique_rdh(hItem) \
	D2CommonOrdinal10732((DWORD)(hItem))

#define ITEMSGetTypeQuest_qd(hItem) \
	D2CommonOrdinal10733((DWORD)(hItem))

#define ITEMSTestTypeSellableNoCheck_c59(dwItemClassIndex) \
	((BOOL)D2CommonOrdinal10734((DWORD)(dwItemClassIndex)))

#define ITEMSGetPrice_dmz(hItem, dwCapFlag, dwQuestArg, nVendor, nMode)                         \
	D2CommonOrdinal10735((DWORD)(hItem), (DWORD)(dwCapFlag), (DWORD)(dwQuestArg), (DWORD)(nVendor), \
		(DWORD)(nMode))

#define ITEMSCountUnidentified_758(hUnit) \
	D2CommonOrdinal10736((DWORD)(hUnit))

#define ITEMSTestRepairable_nd0(hItem) \
	D2CommonOrdinal10737((DWORD)(hItem))

#define ITEMSTestTypeIdentifiable_qzy0(eType) \
	D2CommonOrdinal10738((DWORD)(eType))

#define ITEMSGetTranslateTblFirst_81(eType) \
	D2CommonOrdinal10739((DWORD)(eType))

#define ITEMSGetTypeMaxStackNoCheck_f2u8(dwItemClassIndex) \
	D2CommonOrdinal10740((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeMaxStack_g(hItem) \
	D2CommonOrdinal10741((DWORD)(hItem))

#define ITEMSGetTypeMinStackNoCheck_xmg(dwItemClassIndex) \
	D2CommonOrdinal10742((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeMinStack_3x(hItem) \
	D2CommonOrdinal10743((DWORD)(hItem))

#define ITEMSTestTypeBitfieldFourthBit_6lg(hItem) \
	D2CommonOrdinal10744((DWORD)(hItem))

#define ITEMSTestTypeBitfieldThirdBit_v9x(dwItemClassIndex) \
	D2CommonOrdinal10745((DWORD)(dwItemClassIndex))

#define ITEMSTestTypeBitfieldSecondBit_qff(dwItemClassIndex) \
	D2CommonOrdinal10746((DWORD)(dwItemClassIndex))

#define ITEMSTestTypeBitfieldFirstBit_mv91(dwItemClassIndex) \
	D2CommonOrdinal10747((DWORD)(dwItemClassIndex))

#define ITEMSGetSpellIcon_vcb(hItem) \
	((BYTE)D2CommonOrdinal10748((DWORD)(hItem)))

#define ITEMSGetTypeDurWarning_h6(hItem) \
	((BYTE)D2CommonOrdinal10749((DWORD)(hItem)))

#define ITEMSGetTypeQntWarning_yb(hItem) \
	((BYTE)D2CommonOrdinal10750((DWORD)(hItem)))

#define ITEMSGetTypeStrBonus_ust(hItem) \
	D2CommonOrdinal10751((DWORD)(hItem))

#define ITEMSGetTypeDexBonus_ap1(hItem) \
	D2CommonOrdinal10752((DWORD)(hItem))

#define ITEMSGetTypeHasInvNoCheck_61l(dwItemClassIndex) \
	D2CommonOrdinal10753((DWORD)(dwItemClassIndex))

#define ITEMSGetTypeHasInv_wu0(hItem) \
	D2CommonOrdinal10754((DWORD)(hItem))

#define ITEMSTestTypeHasDurability_m9(hItem) \
	((BOOL)D2CommonOrdinal10755((DWORD)(hItem)))

#define ITEMSTestKeepsRolledQuality_h(hItem) \
	D2CommonOrdinal10756((DWORD)(hItem))

#define ITEMSGetTypeGemSocketsNoCheck_o72(dwItemClassIndex) \
	((BYTE)D2CommonOrdinal10757((DWORD)(dwItemClassIndex)))

#define ITEMSGetTypeGemSockets_jab(hItem) \
	((BYTE)D2CommonOrdinal10758((DWORD)(hItem)))

#define ITEMSGetWClassIndex_6i9(hItem) \
	((WORD)D2CommonOrdinal10759((DWORD)(hItem)))

#define ITEMSTestTypeTransmogrifyNoCheck_uta0(dwItemClassIndex) \
	((BOOL)D2CommonOrdinal10760((DWORD)(dwItemClassIndex)))

#define ITEMSTestTypeTransmogrify_3m(hItem) \
	((BOOL)D2CommonOrdinal10761((DWORD)(hItem)))

#define ITEMSTestModTypeMagicOrAbove_ecl(hItem) \
	((BOOL)D2CommonOrdinal10762((DWORD)(hItem)))

#define ITEMSGetTypeHitClass_dx9(hItem) \
	((BYTE)D2CommonOrdinal10763((DWORD)(hItem)))

#define ITEMSTestOneOrTwoHanded_8n1(hPlayer, hItem) \
	((BOOL)D2CommonOrdinal10764((DWORD)(hPlayer), (DWORD)(hItem)))

#define ITEMSGetColorTransform_1en4(hUnit, hItem, pbTransform, fInventory)           \
	((BYTE *)D2CommonOrdinal10765((DWORD)(hUnit), (DWORD)(hItem), (DWORD)(pbTransform), \
		(DWORD)(fInventory)))

#define ITEMSTestModifiable_e(hItem) \
	((BOOL)D2CommonOrdinal10766((DWORD)(hItem)))

#define ITEMSGetWeaponGroupEnum_vb1(hItem) \
	((BYTE)D2CommonOrdinal10767((DWORD)(hItem)))

#define ITEMSTestCanStack_w4q(hItem1, hItem2) \
	((BOOL)D2CommonOrdinal10768((DWORD)(hItem1), (DWORD)(hItem2)))

#define ITEMSValidateQuantity_9(hUnit) \
	((BOOL)D2CommonOrdinal10769((DWORD)(hUnit)))

#define ITEMSTestSetComplete_f9(hUnit, hItem) \
	((BOOL)D2CommonOrdinal10770((DWORD)(hUnit), (DWORD)(hItem)))

#define ITEMSTestEffectsActive_00l(hItem) \
	((BOOL)D2CommonOrdinal10771((DWORD)(hItem)))

#define ITEMSScaleValueByPlayerClass_rye(hUnit, dwValue) \
	D2CommonOrdinal10772((DWORD)(hUnit), (DWORD)(dwValue))

#define ITEMSScaleValueByPlayerClassAlt_yl(hUnit, dwValue) \
	D2CommonOrdinal10773((DWORD)(hUnit), (DWORD)(dwValue))

#define LoggingUnpackDword_oe8(nPacked, pdwLow, pnHigh) \
	D2CommonOrdinal10774((DWORD)(nPacked), (DWORD)(pdwLow), (DWORD)(pnHigh))

#define ITEMSDataGetPreviousPage_1b3(hItem) \
	((BYTE)D2CommonOrdinal10775((DWORD)(hItem)))

#define ITEMSDataSetPreviousPage_tjq(hItem, bValue) \
	D2CommonOrdinal10776((DWORD)(hItem), (DWORD)(bValue))

#define ITEMSModsApply_e4z(eMods, hItem, pMods, nType, fRemove) \
	D2CommonOrdinal10777((DWORD)(eMods), (DWORD)(hItem), (DWORD)(pMods), (DWORD)(nType), (DWORD)(fRemove))

#define ITEMSModsApplySetProperties_0pu(hOwner, hItem, ptSetMods)                               \
	((void(__stdcall *)(DWORD, DWORD, DWORD))D2CommonOrdinal10778)((DWORD)(hOwner), (DWORD)(hItem), \
		(DWORD)(ptSetMods))

#define ITEMSModsGetStatId_k81(nOffset) \
	((int)D2CommonOrdinal10779((DWORD)(nOffset)))

#define ITEMSModsTestMagicFits_ug(dwItem, ptRec) \
	((BOOL)D2CommonOrdinal10780((DWORD)(dwItem), (DWORD)(ptRec)))

#define ITEMSModsTestRareFits_ain(dwItem, ptRec) \
	((BOOL)D2CommonOrdinal10781((DWORD)(dwItem), (DWORD)(ptRec)))

#define ITEMSModsTestQualityFits_jb(dwItem, ptRec) \
	((BOOL)D2CommonOrdinal10782((DWORD)(dwItem), (DWORD)(ptRec)))

#define ITEMSRollElixirKind_76w(hItem) \
	D2CommonOrdinal10783((DWORD)(hItem))

#define ITEMSAddRandomSkillStatsByType_3er(hItem, nLevel) \
	D2CommonOrdinal10784((DWORD)(hItem), (DWORD)(nLevel))

#define COMPOSITGetCofName_763(hUnit, nClass, nMode, eTOU, dwInventory, pszOut, pdwWeaponClass, fPath, \
	fResolve)                                                                                              \
	D2CommonOrdinal10785((DWORD)(hUnit), (DWORD)(nClass), (DWORD)(nMode), (DWORD)(eTOU),                   \
		(DWORD)(dwInventory), (DWORD)(pszOut), (DWORD)(pdwWeaponClass), (DWORD)(fPath), (DWORD)(fResolve))

#define COMPOSITGetCofNameForUnit_73h(hUnit, dwCofNameOut, dwWeaponClassOut, dwFullPath, dwResolve, \
	dwInventory, dwMode)                                                                                \
	D2CommonOrdinal10786((DWORD)(hUnit), (DWORD)(dwCofNameOut), (DWORD)(dwWeaponClassOut),              \
		(DWORD)(dwFullPath), (DWORD)(dwResolve), (DWORD)(dwInventory), (DWORD)(dwMode))

#define COMPOSITGetWeaponClassIndex_r6x(dwCode) \
	D2CommonOrdinal10787((DWORD)(dwCode))

#define COMPOSITGetWeaponClass_82j(hUnit, eTOU, nClass, nMode, dwInventory, pdwIndex) \
	D2CommonOrdinal10788((DWORD)(hUnit), (DWORD)(eTOU), (DWORD)(nClass), (DWORD)(nMode),  \
		(DWORD)(dwInventory), (DWORD)(pdwIndex))

#define COMPOSITGetUnitWeaponClass_yme(hUnit, dwInventory, dwIndexOut, dwMode, dwTranslateMode) \
	((DWORD(__stdcall *)(void *, DWORD, DWORD, DWORD, DWORD))D2CommonOrdinal10789)((void *)(hUnit), \
		(DWORD)(dwInventory), (DWORD)(dwIndexOut), (DWORD)(dwMode), (DWORD)(dwTranslateMode))

#define COMPOSITTestSlotMember_ntqlx(nSlot) \
	((BOOL)D2CommonOrdinal10790((DWORD)(nSlot)))

#define COMPOSITIsRangedAttack_n4(hUnit) \
	((BOOL)D2CommonOrdinal10791((DWORD)(hUnit)))

#define COMPOSITGetComponentByte_m3(eComponent, pbRecord) \
	D2CommonOrdinal10792((DWORD)(eComponent), (DWORD)(pbRecord))

#define ChatNodeNew_7dc(pPool, pszInput, dwFrame) \
	D2CommonOrdinal10793((DWORD)(pPool), (DWORD)(pszInput), (DWORD)(dwFrame))

#define ChatNodeFree_kwk(pPool, hNode) \
	D2CommonOrdinal10794((DWORD)(pPool), (DWORD)(hNode))

#define ChatNodeGetDuration_56(hNode) \
	D2CommonOrdinal10795((DWORD)(hNode))

#define ChatNodeGetEndFrame_10(hNode) \
	D2CommonOrdinal10796((DWORD)(hNode))

#define ChatNodeCopyString_xsj(hNode, pszDst) \
	D2CommonOrdinal10797((DWORD)(hNode), (DWORD)(pszDst))

#define ChatNodeGetTextBox_8zc(hNode) \
	D2CommonOrdinal10798((DWORD)(hNode))

#define ChatNodeSetTextBox_z00(hNode, dwValue) \
	D2CommonOrdinal10799((DWORD)(hNode), (DWORD)(dwValue))

#define ChatNodeGetMessageByte_9qw(hNode) \
	((BYTE)D2CommonOrdinal10800((DWORD)(hNode)))

#define WaypointSetChatNodeMessageByte_178(pRecord, bVal) \
	D2CommonOrdinal10801((DWORD)(pRecord), (DWORD)(bVal))

#define TextListNew_lj(pPool) \
	D2CommonOrdinal10802((DWORD)(pPool))

#define TextListFree_tex(ptList) \
	D2CommonOrdinal10803((DWORD)(ptList))

#define TextListInsert_em(ptList, wId, dwTag) \
	D2CommonOrdinal10804((DWORD)(ptList), (DWORD)(wId), (DWORD)(dwTag))

#define TextListRemoveById_am5(ptList, wId) \
	D2CommonOrdinal10805((DWORD)(ptList), (DWORD)(wId))

#define TextListCountMenuLines_83(ptList) \
	D2CommonOrdinal10806((DWORD)(ptList))

#define TextListFindMenuLineId_53j(ptList, nIndex) \
	((WORD)D2CommonOrdinal10807((DWORD)(ptList), (DWORD)(nIndex)))

#define TextListFindOpeningTextId_xs(ptList, nIndex) \
	((WORD)D2CommonOrdinal10808((DWORD)(ptList), (DWORD)(nIndex)))

#define TextListFindFallbackTextId_uyb(ptList, nIndex) \
	((WORD)D2CommonOrdinal10809((DWORD)(ptList), (DWORD)(nIndex)))

#define TextListPack_9y(pTextHead, pMsgList) \
	D2CommonOrdinal10810((DWORD)(pTextHead), (DWORD)(pMsgList))

#define TextListUnpack_q8c(pTextHead, pMsgList) \
	D2CommonOrdinal10811((DWORD)(pTextHead), (DWORD)(pMsgList))

#define TextListSort_iqj(pTextHead) \
	D2CommonOrdinal10812((DWORD)(pTextHead))

#define SeedInit_99f(ptSeed) \
	D2CommonOrdinal10813((DWORD)(ptSeed))

#define SeedSet_zey(ptSeed, dwSeed) \
	D2CommonOrdinal10814((DWORD)(ptSeed), (DWORD)(dwSeed))

#define SeedGetLow_tym(ptSeed) \
	D2CommonOrdinal10815((DWORD)(ptSeed))

#define SeedGetHigh_25(ptSeed) \
	D2CommonOrdinal10816((DWORD)(ptSeed))

#define SeedNothing_766k() \
	D2CommonOrdinal10817()

#define SeedNext_c45(ptSeed) \
	((D2THISCALL *)(ptSeed))->D2CommonOrdinal10818()

#define SeedRand_0fv(ptSeed, nMax) \
	D2CommonOrdinal10819((DWORD)(ptSeed), (DWORD)(nMax))

#define SeedBetween_fm(ptSeed, nLowBound, nHighBound) \
	((int)D2CommonOrdinal10820((DWORD)(ptSeed), (DWORD)(nLowBound), (DWORD)(nHighBound)))

#define SeedInvent_reufe(nSalt) \
	D2CommonOrdinal10821((DWORD)(nSalt))

#define SeedSetState_fy(ptSeed, dwLow, dwHigh) \
	D2CommonOrdinal10822((DWORD)(ptSeed), (DWORD)(dwLow), (DWORD)(dwHigh))

#define SeedGetState_eo(ptSeed, pdwLow, pdwHigh) \
	D2CommonOrdinal10823((DWORD)(ptSeed), (DWORD)(pdwLow), (DWORD)(pdwHigh))

#define EnvTick_m6(ptAct, ptRoom) \
	((BOOL)D2CommonOrdinal10824((DWORD)(ptAct), (DWORD)(ptRoom)))

#define EnvGetSun_19f(ptAct, pfX, pfY, pfZ, pdwZero) \
	D2CommonOrdinal10825((DWORD)(ptAct), (DWORD)(pfX), (DWORD)(pfY), (DWORD)(pfZ), (DWORD)(pdwZero))

#define EnvGetIntensity_sbc(ptAct) \
	((int)D2CommonOrdinal10826((DWORD)(ptAct)))

#define EnvGetColor_0v(ptAct, pbRed, pbGreen, pbBlue) \
	D2CommonOrdinal10827((DWORD)(ptAct), (DWORD)(pbRed), (DWORD)(pbGreen), (DWORD)(pbBlue))

#define EnvGetZeroField_5e(ptAct) \
	D2CommonOrdinal10828((DWORD)(ptAct))

#define EnvNextCycle_i9(ptAct, ptRoom) \
	D2CommonOrdinal10829((DWORD)(ptAct), (DWORD)(ptRoom))

#define EnvGetCycle_2(ptAct) \
	((int)D2CommonOrdinal10830((DWORD)(ptAct)))

#define EnvGetState_bcz(ptAct, pnCycle, pnAngle, pfAlt) \
	D2CommonOrdinal10831((DWORD)(ptAct), (DWORD)(pnCycle), (DWORD)(pnAngle), (DWORD)(pfAlt))

#define EnvSetCycle_5xg(ptAct, ptRoom, nIndex, nAngle, fAlt) \
	D2CommonOrdinal10832((DWORD)(ptAct), (DWORD)(ptRoom), (DWORD)(nIndex), (DWORD)(nAngle), (DWORD)(fAlt))

#define EnvGetCycleValue_k5m(ptAct) \
	((int)D2CommonOrdinal10833((DWORD)(ptAct)))

#define EnvGetCycleTime_ej2(ptAct) \
	((int)D2CommonOrdinal10834((DWORD)(ptAct)))

#define EnvNextCycleTime_xl9(ptAct, ptRoom) \
	D2CommonOrdinal10835((DWORD)(ptAct), (DWORD)(ptRoom))

#define EnvSetAltCycle_1x9(ptAct) \
	D2CommonOrdinal10836((DWORD)(ptAct))

#define EnvSetUsualCycle_ca1(ptAct) \
	D2CommonOrdinal10837((DWORD)(ptAct))

#define SkillsLookupKeyAFromKeyB_zk6y(dwKeyB) \
	D2CommonOrdinal10838((DWORD)(dwKeyB))

#define SkillsLookupKeyBFromKeyA_f6a6f(dwKeyA) \
	D2CommonOrdinal10839((DWORD)(dwKeyA))

#define SkillsUpdatePassive_jy(hUnit, nSkillId) \
	D2CommonOrdinal10840((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsRefreshPassives_aq(hUnit) \
	((int)D2CommonOrdinal10841((DWORD)(hUnit)))

#define SkillsGetNodeModeIfAny_gyl(dwUnit, ptSkill) \
	D2CommonOrdinal10842((DWORD)(dwUnit), (DWORD)(ptSkill))

#define SkillsGetNodeShiver_xo(hSkill) \
	((BYTE)D2CommonOrdinal10843((DWORD)(hSkill)))

#define SkillsGetNodeRange_m9f(hSkill) \
	D2CommonOrdinal10844((DWORD)(hSkill))

#define SkillsAllocNode_baz(pPool) \
	D2CommonOrdinal10845((DWORD)(pPool))

#define SkillsRebuildCaches_u6(hUnit) \
	D2CommonOrdinal10846((DWORD)(hUnit))

#define SkillsNodeGetNext_3gz(ptSkill) \
	D2CommonOrdinal10847((DWORD)(ptSkill))

#define SkillsHeadGetFirst_oqr(ptInfo) \
	D2CommonOrdinal10848((DWORD)(ptInfo))

#define SkillsFindByKey_ij(hUnit, dwKey) \
	D2CommonOrdinal10849((DWORD)(hUnit), (DWORD)(dwKey))

#define SkillsDecrementSkill_99f(hUnit, nSkillId) \
	D2CommonOrdinal10850((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsAddSkill_37y(hUnit, nSkillId) \
	D2CommonOrdinal10851((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsSetSkillLevel_4dz(hUnit, nSkillId, nLevel, fRemove) \
	D2CommonOrdinal10852((DWORD)(hUnit), (DWORD)(nSkillId), (DWORD)(nLevel), (DWORD)(fRemove))

#define SkillsExchangeSelected_tv(hUnit, ptNewSelected) \
	D2CommonOrdinal10853((DWORD)(hUnit), (DWORD)(ptNewSelected))

#define SkillsGetSelectedUnsafe_n(hUnit) \
	D2CommonOrdinal10854((DWORD)(hUnit))

#define SkillsFreeList_1le(hUnit) \
	D2CommonOrdinal10855((DWORD)(hUnit))

#define SkillsCacheLeftSkill_uf(dwUnused, hUnit, nSkillId)                                    \
	((DWORD(__fastcall *)(DWORD, DWORD, void *, DWORD))D2CommonOrdinal10856)((DWORD)(dwUnused), 0, \
		(void *)(hUnit), (DWORD)(nSkillId))

#define SkillsCacheRightSkill_yv(dwUnused, hUnit, nSkillId)                                   \
	((DWORD(__fastcall *)(DWORD, DWORD, void *, DWORD))D2CommonOrdinal10857)((DWORD)(dwUnused), 0, \
		(void *)(hUnit), (DWORD)(nSkillId))

#define SkillsGetNodeType_6k(hSkill) \
	D2CommonOrdinal10858((DWORD)(hSkill))

#define SkillsTestUsable_kc(hUnit, ptSkill) \
	((int)D2CommonOrdinal10859((DWORD)(hUnit), (DWORD)(ptSkill)))

#define SkillsGetNodeSlot_u0a(hUnit, ptSkill) \
	((BYTE)D2CommonOrdinal10860((DWORD)(hUnit), (DWORD)(ptSkill)))

#define SkillsGetNodeTypeRecord_xx3(ptSkill) \
	D2CommonOrdinal10861((DWORD)(ptSkill))

#define SkillsGetComboFlags_7bm(hUnit) \
	D2CommonOrdinal10862((DWORD)(hUnit))

#define SkillsCalcNodeLevel_yz8(hUnit, hSkill, fCombine) \
	D2CommonOrdinal10863((DWORD)(hUnit), (DWORD)(hSkill), (DWORD)(fCombine))

#define SkillsGetNodeScratchA_zaq(ptSkill) \
	D2CommonOrdinal10864((DWORD)(ptSkill))

#define SkillsSetNodeScratchA_tm3(ptSkill, dwValue) \
	D2CommonOrdinal10865((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsGetNodeScratchB_ln(ptSkill) \
	D2CommonOrdinal10866((DWORD)(ptSkill))

#define SkillsSetNodeScratchB_n8(ptSkill, dwValue) \
	D2CommonOrdinal10867((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsResetNode_d(ptSkill) \
	D2CommonOrdinal10868((DWORD)(ptSkill))

#define SkillsSetNodeMode_5i(ptSkill, dwValue) \
	D2CommonOrdinal10869((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsGetNodeMode_dla(ptSkill) \
	D2CommonOrdinal10870((DWORD)(ptSkill))

#define SkillsGetNodeScratchC_4(ptSkill) \
	D2CommonOrdinal10871((DWORD)(ptSkill))

#define SkillsGetNodeScratchD_rxu(ptSkill) \
	D2CommonOrdinal10872((DWORD)(ptSkill))

#define SkillsGetNodeScratchE_5iq(ptSkill) \
	D2CommonOrdinal10873((DWORD)(ptSkill))

#define SkillsGetNodeScratchF_sch(ptSkill) \
	D2CommonOrdinal10874((DWORD)(ptSkill))

#define SkillsSetNodeScratchC_feq(ptSkill, dwValue) \
	D2CommonOrdinal10875((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeScratchD_85(ptSkill, dwValue) \
	D2CommonOrdinal10876((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeScratchE_zgk(ptSkill, dwValue) \
	D2CommonOrdinal10877((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeScratchF_1c(ptSkill, dwValue) \
	D2CommonOrdinal10878((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsSetNodeFlags_w1(ptSkill, dwValue) \
	D2CommonOrdinal10879((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsGetNodeFlags_65h(hSkill) \
	D2CommonOrdinal10880((DWORD)(hSkill))

#define SkillsGetTypeReqLevel_rxrv(nSkillId) \
	((BYTE)D2CommonOrdinal10881((DWORD)(nSkillId)))

#define SkillsCalcReqLevel_f8(hUnit, nSkillId) \
	D2CommonOrdinal10882((DWORD)(hUnit), (DWORD)(nSkillId))

#define SkillsTestPrerequisites_do(hUnit, ptType, nSkillId) \
	((BOOL)D2CommonOrdinal10883((DWORD)(hUnit), (DWORD)(ptType), (DWORD)(nSkillId)))

#define SkillsTestStatRequirements_vrw(hUnit, ptType, nSkillId) \
	((BOOL)D2CommonOrdinal10884((DWORD)(hUnit), (DWORD)(ptType), (DWORD)(nSkillId)))

#define SkillsGetTypeParamOne_9t8(nSkillId) \
	D2CommonOrdinal10885((DWORD)(nSkillId))

#define SkillsGetTypeParamTwo_cmog(nSkillId) \
	D2CommonOrdinal10886((DWORD)(nSkillId))

#define SkillsGetTypeParamThree_vn9(nSkillId) \
	D2CommonOrdinal10887((DWORD)(nSkillId))

#define SkillsGetTypeParamFour_4u(nSkillId) \
	D2CommonOrdinal10888((DWORD)(nSkillId))

#define SkillsGetTypeParamFive_j47d(nSkillId) \
	D2CommonOrdinal10889((DWORD)(nSkillId))

#define SkillsGetTypeParamSix_skp3(nSkillId) \
	D2CommonOrdinal10890((DWORD)(nSkillId))

#define SkillsCalcParamOneByLevel_001(nSkillId, nLevel) \
	((int)D2CommonOrdinal10891((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcParamThreeByLevel_h80r(nSkillId, nLevel) \
	((int)D2CommonOrdinal10892((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcParamFiveByLevel_8xs2(nSkillId, nLevel) \
	((int)D2CommonOrdinal10893((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcToHitByLevel_99(nSkillId, nLevel) \
	((int)D2CommonOrdinal10894((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsSumNodeBonus_9pa(hUnit, dwKey) \
	D2CommonOrdinal10895((DWORD)(hUnit), (DWORD)(dwKey))

#define SkillsCalcManaCost_m0ta(nSkillId, nLevel) \
	((int)D2CommonOrdinal10896((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcValueA_018(nSkillId, hUnit, nLevel) \
	((int)D2CommonOrdinal10897((DWORD)(nSkillId), (DWORD)(hUnit), (DWORD)(nLevel)))

#define SkillsCalcValueB_1h(nSkillId, hUnit, nLevel) \
	((int)D2CommonOrdinal10898((DWORD)(nSkillId), (DWORD)(hUnit), (DWORD)(nLevel)))

#define SkillsCalcEMinByLevel_3y1(nSkillId, nLevel) \
	((int)D2CommonOrdinal10899((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcEMaxByLevel_04js(nSkillId, nLevel) \
	((int)D2CommonOrdinal10900((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcELenByLevel_bo(nSkillId, nLevel) \
	((int)D2CommonOrdinal10901((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsGetTypeHitShift_ra7t(nSkillId) \
	((BYTE)D2CommonOrdinal10902((DWORD)(nSkillId)))

#define SkillsGetTypeCharClass_7w6s(nSkillId) \
	((BYTE *)D2CommonOrdinal10903((DWORD)(nSkillId)))

#define SkillsGetNodeCount_6os(ptSkill) \
	D2CommonOrdinal10904((DWORD)(ptSkill))

#define SkillsSetNodeCount_jp(ptSkill, dwValue) \
	D2CommonOrdinal10905((DWORD)(ptSkill), (DWORD)(dwValue))

#define SkillsClearFlagIfMatched_ewe(hUnit, pdwFlag, pdwOut, pdwIndex) \
	D2CommonOrdinal10906((DWORD)(hUnit), (DWORD)(pdwFlag), (DWORD)(pdwOut), (DWORD)(pdwIndex))

#define SkillsUpdateNodeSeed_sh(hUnit, dwMode, dwKey) \
	D2CommonOrdinal10907((DWORD)(hUnit), (DWORD)(dwMode), (DWORD)(dwKey))

#define SkillsGetNodeRangeForUnit_d23(dwUnit, hSkill) \
	D2CommonOrdinal10908((DWORD)(dwUnit), (DWORD)(hSkill))

#define SkillsUnitTestGuardF_x9n(hUnit, dwGate) \
	((BOOL)D2CommonOrdinal10909((DWORD)(hUnit), (DWORD)(dwGate)))

#define SkillsUnitTestGuardD_y4(hUnit) \
	((BOOL)D2CommonOrdinal10910((DWORD)(hUnit)))

#define SkillsUnitTestGuardA_qhq(hUnit) \
	((BOOL)D2CommonOrdinal10911((DWORD)(hUnit)))

#define SkillsUnitTestGuardE_u3t(hUnit) \
	((BOOL)D2CommonOrdinal10912((DWORD)(hUnit)))

#define SkillsUnitTestGuardB_2y6(hUnit) \
	((BOOL)D2CommonOrdinal10913((DWORD)(hUnit)))

#define SkillsUnitTestGuardC_515(hUnit) \
	((BOOL)D2CommonOrdinal10914((DWORD)(hUnit)))

#define SkillsGetItemSkillValueAny_msi(hUnit, nBonus, hItem, pnOut, hSkill, dwToHitColumn)  \
	((int)D2CommonOrdinal10915((DWORD)(hUnit), (DWORD)(nBonus), (DWORD)(hItem), (DWORD)(pnOut), \
		(DWORD)(hSkill), (DWORD)(dwToHitColumn)))

#define SkillsGetItemSkillValue_0i(hUnit, nBonus, hItem, hSkill, dwToHitColumn)             \
	((int)D2CommonOrdinal10916((DWORD)(hUnit), (DWORD)(nBonus), (DWORD)(hItem), (DWORD)(hSkill), \
		(DWORD)(dwToHitColumn)))

#define SkillsAddFieldA_n5(dwUnitX, dwUnitY, dwTargetX, dwTargetY, dwRoom, dwPattern)                  \
	((BOOL)D2CommonOrdinal10917((DWORD)(dwUnitX), (DWORD)(dwUnitY), (DWORD)(dwTargetX), (DWORD)(dwTargetY), \
		(DWORD)(dwRoom), (DWORD)(dwPattern)))

#define SkillsAddFieldB_vrq(dwUnitX, dwUnitY, dwTarget, dwPattern) \
	((BOOL)D2CommonOrdinal10918((DWORD)(dwUnitX), (DWORD)(dwUnitY), (DWORD)(dwTarget), (DWORD)(dwPattern)))

#define SkillsCalcManaPoints_44yg(nSkillId, nLevel) \
	((int)D2CommonOrdinal10919((DWORD)(nSkillId), (DWORD)(nLevel)))

#define SkillsCalcCountPercent_olq7(nCount) \
	((int)D2CommonOrdinal10920((DWORD)(nCount)))

#define SkillsGetBonusByKey_y6q(hUnit, dwKey) \
	D2CommonOrdinal10921((DWORD)(hUnit), (DWORD)(dwKey))

#define SkillsSetSkillBonus_l7(hUnit, nSkillId, nBonus) \
	D2CommonOrdinal10922((DWORD)(hUnit), (DWORD)(nSkillId), (DWORD)(nBonus))

#define SkillsAdjustBonusByKey_oku(hUnit, dwKey, nDelta) \
	D2CommonOrdinal10923((DWORD)(hUnit), (DWORD)(dwKey), (DWORD)(nDelta))

#define SkillsGetDifficultyTableEntry_h1(nLevel, dwKey, nToHitColumn) \
	((int)D2CommonOrdinal10924((DWORD)(nLevel), (DWORD)(dwKey), (DWORD)(nToHitColumn)))

#define SkillsCalcCurveValue_j40(nLevel, nMin, nMax) \
	((int)D2CommonOrdinal10925((DWORD)(nLevel), (DWORD)(nMin), (DWORD)(nMax)))

#define SkillsCalcCurveParamOne_9vn(nLevel, nSkillId) \
	((int)D2CommonOrdinal10926((DWORD)(nLevel), (DWORD)(nSkillId)))

#define SkillsCalcCurveParamThree_uo0p(nLevel, nSkillId) \
	((int)D2CommonOrdinal10927((DWORD)(nLevel), (DWORD)(nSkillId)))

#define SkillsCalcCurveParamFive_4f(nLevel, nSkillId) \
	((int)D2CommonOrdinal10928((DWORD)(nLevel), (DWORD)(nSkillId)))

#define SkillsGetFieldPastTarget_pk(hUnit, hTarget, pnX, pnY) \
	((BOOL)D2CommonOrdinal10929((DWORD)(hUnit), (DWORD)(hTarget), (DWORD)(pnX), (DWORD)(pnY)))

#define SkillsAddListRange_6bs(hUnit, pnMin, pnMax, fThird) \
	((BOOL)D2CommonOrdinal10930((DWORD)(hUnit), (DWORD)(pnMin), (DWORD)(pnMax), (DWORD)(fThird)))

#define SkillsGetRangedAttackCost_4mm(hUnit) \
	D2CommonOrdinal10931((DWORD)(hUnit))

#define SkillsTestIdFlag_3xjv(nSkillId) \
	((BOOL)D2CommonOrdinal10932((DWORD)(nSkillId)))

#define MonsterRegionGetMissileField_do(ptUnit, dwPosition) \
	D2CommonOrdinal10933((DWORD)(ptUnit), (DWORD)(dwPosition))

#define MonsterUnitGetBestSlotRank_95y(ptUnit) \
	((BYTE)D2CommonOrdinal10934((DWORD)(ptUnit)))

#define MonsterRegionLookupTableA_ev82(dwIndex) \
	((BYTE)D2CommonOrdinal10935((DWORD)(dwIndex)))

#define MonsterRegionLookupTableB_fkx1(dwIndex) \
	((BYTE)D2CommonOrdinal10936((DWORD)(dwIndex)))

#define MonsterRegionLookupTableC_36p(dwIndex) \
	((BYTE)D2CommonOrdinal10937((DWORD)(dwIndex)))

#define MonsterRegionGetOffsetPair_76(dwIndex, pnOffsetA, pnOffsetB) \
	D2CommonOrdinal10938((DWORD)(dwIndex), (DWORD)(pnOffsetA), (DWORD)(pnOffsetB))

#define MonsterUnitGetTypeLocalIndex_82(ptUnit) \
	D2CommonOrdinal10939((DWORD)(ptUnit))

#define MonsterUtilTestModeMove_b2f(dwParam0, dwParam1, dwParam2) \
	((BOOL)((D2THISCALL *)((DWORD)(dwParam0)))->D2CommonOrdinal10940((DWORD)(dwParam1), (DWORD)(dwParam2)))

#define MonsterRegionUnitIsDemon_tgs(ptUnit) \
	((BYTE)D2CommonOrdinal10941((DWORD)(ptUnit)))

#define MonsterRegionUnitIsUndead_0d2(ptUnit) \
	((BOOL)D2CommonOrdinal10942((DWORD)(ptUnit)))

#define MonsterRegionUnitIsBoss_b1m(dwOverride, ptUnit) \
	((BYTE)D2CommonOrdinal10943((DWORD)(dwOverride), (DWORD)(ptUnit)))

#define MonsterGetSpecialPosition_66h(hUnit, pnClass, pnX, pnY, pnMode, dwUnused)                   \
	D2CommonOrdinal10944((DWORD)(hUnit), (DWORD)(pnClass), (DWORD)(pnX), (DWORD)(pnY), (DWORD)(pnMode), \
		(DWORD)(dwUnused))

#define MonsterUnitApplyChartEffects_ud(ptUnit) \
	D2CommonOrdinal10945((DWORD)(ptUnit))

#define MonsterResolvePopulationIndex_qpk(dwAreaRef, dwMonsterTypeId) \
	D2CommonOrdinal10946((DWORD)(dwAreaRef), (DWORD)(dwMonsterTypeId))

#define MonsterUnitTestFieldC_z(ptUnit) \
	((BOOL)D2CommonOrdinal10947((DWORD)(ptUnit)))

#define MonsterUnitTestBoss_s0(ptUnit) \
	((BOOL)D2CommonOrdinal10948((DWORD)(ptUnit)))

#define MonsterRandGetComponentTableByte_h4x(ptUnit, nComponent) \
	((BYTE)D2CommonOrdinal10949((DWORD)(ptUnit), (DWORD)(nComponent)))

#define MonsterRandGetComponentCode_n9(hUnit, nComponent, nVariation) \
	D2CommonOrdinal10950((DWORD)(hUnit), (DWORD)(nComponent), (DWORD)(nVariation))

#define MonsterRandGetClassComponentCode_69h(nClass, nComponent, nVariation) \
	D2CommonOrdinal10951((DWORD)(nClass), (DWORD)(nComponent), (DWORD)(nVariation))

#define MonsterRandRollVariations_xc(hRand, ptMonsterNode, nMax) \
	D2CommonOrdinal10952((DWORD)(hRand), (DWORD)(ptMonsterNode), (DWORD)(nMax))

#define MonsterRegionCreatePopulation_6r0(pPool, ppArray, pRandom, dwParam2) \
	D2CommonOrdinal10953((DWORD)(pPool), (DWORD)(ppArray), (DWORD)(pRandom), (DWORD)(dwParam2))

#define MonsterRegionFreeLevelPopulation_qhf(pPool, ppArray) \
	D2CommonOrdinal10954((DWORD)(pPool), (DWORD)(ppArray))

#define MonsterRegionArrayGetDword_0zh(padwArray, dwIndex) \
	D2CommonOrdinal10955((DWORD)(padwArray), (DWORD)(dwIndex))

#define MonsterRegionFindOrAddSlot_0gv(ppArray, dwEdxParam, pRecord) \
	D2CommonOrdinal10956((DWORD)(ppArray), (DWORD)(dwEdxParam), (DWORD)(pRecord))

#define MonsterKillsLogSetFlags_n8(dwPlayer, eType) \
	D2CommonOrdinal10957((DWORD)(dwPlayer), (DWORD)(eType))

#define MonsterKillsLogIncrement_b9(dwPlayer, eType) \
	D2CommonOrdinal10958((DWORD)(dwPlayer), (DWORD)(eType))

#define MonsterKillsLogGetCount_0m6(dwPlayer, eType) \
	D2CommonOrdinal10959((DWORD)(dwPlayer), (DWORD)(eType))

#define MonsterKillsLogTestFlags_413ud(dwPlayer, eType) \
	((BOOL)D2CommonOrdinal10960((DWORD)(dwPlayer), (DWORD)(eType)))

#define MonsterKillsLogClearRecord_kd9(dwPlayer) \
	D2CommonOrdinal10961((DWORD)(dwPlayer))

#define MonsterKillsLogRollRecord_xzd(dwSeed, ptRecord, bDifficulty) \
	((BOOL)D2CommonOrdinal10962((DWORD)(dwSeed), (DWORD)(ptRecord), (BYTE)(bDifficulty)))

#define MonsterKillsLogGetString_0p2(nIndex) \
	((void *)D2CommonOrdinal10963((DWORD)(nIndex)))

#define MonsterKillsLogClassify_zdh(dwClassId, wNameString) \
	((int)D2CommonOrdinal10964((DWORD)(dwClassId), (WORD)(wNameString)))

#define UnitFindsTestUnitNearRoom_1qo(hRoom, dwUnitType, dwClassId) \
	D2CommonOrdinal10965((DWORD)(hRoom), (DWORD)(dwUnitType), (DWORD)(dwClassId))

#define UnitFindsFindNearestUnit_m6n(hUnit, nX, nY, nMaxDist, pfnUnitTest) \
	D2CommonOrdinal10966((DWORD)(hUnit), (DWORD)(nX), (DWORD)(nY), (DWORD)(nMaxDist), (DWORD)(pfnUnitTest))

#define FieldTblsLoad_a8i(pBuffer, nBufferSize) \
	((BOOL)D2CommonOrdinal10967((DWORD)(pBuffer), (DWORD)(nBufferSize)))

#define FieldTblsFree_w6() \
	((BOOL)D2CommonOrdinal10968())

#define FieldTblsGetCenter_6e6(pnX, pnY) \
	D2CommonOrdinal10969((DWORD)(pnX), (DWORD)(pnY))

#define FieldTblsGetWidth_5e00j() \
	((int)D2CommonOrdinal10970())

#define FieldTblsGetHeight_a6vs1() \
	((int)D2CommonOrdinal10971())

#define FieldTblsAllocPair_q08i() \
	((DWORD *)D2CommonOrdinal10972())

#define FieldTblsFreePair_01v0(tField) \
	D2CommonOrdinal10973((DWORD)(tField))

#define FieldTblsSetPair_2oo6(tField, dwA, dwB) \
	D2CommonOrdinal10974((DWORD)(tField), (DWORD)(dwA), (DWORD)(dwB))

#define FieldTblsGetAt_u1(tField, nX, nY) \
	((int)D2CommonOrdinal10975((DWORD)(tField), (DWORD)(nX), (DWORD)(nY)))

#define FieldTblsStep_h(tField, pnX, pnY) \
	((BOOL)D2CommonOrdinal10976((DWORD)(tField), (DWORD)(pnX), (DWORD)(pnY)))

#define FieldTblsFindCandidate_kfw(dwField, dwCount, dwA, dwB, dwPattern)                   \
	((BOOL)D2CommonOrdinal10977((DWORD)(dwField), (DWORD)(dwCount), (DWORD)(dwA), (DWORD)(dwB), \
		(DWORD)(dwPattern)))

#define LoggingWrite_eeo \
	D2CommonOrdinal10978

#define LoggingWriteGameRecord_c \
	D2CommonOrdinal10979

#define LoggingToggle_cdp(fEnable) \
	D2CommonOrdinal10980((DWORD)(fEnable))

#define LoggingSetMode_6ld7(dwMode) \
	D2CommonOrdinal10981((DWORD)(dwMode))

#define ProfDump_czme() \
	D2CommonOrdinal10983()

#define ProfDumpAndReset_tzo() \
	D2CommonOrdinal10984()

#define StepTestGridBit_u70(phGrid, nRow, nCol) \
	((BOOL)D2CommonOrdinal10985((DWORD)(phGrid), (DWORD)(nRow), (DWORD)(nCol)))

#define QuestRecordSetBit_r4(ptArray, nWord, nBit) \
	D2CommonOrdinal10986((DWORD)(ptArray), (DWORD)(nWord), (DWORD)(nBit))

#define QuestRecordClearBit_dlg(ptArray, nWord, nBit) \
	D2CommonOrdinal10987((DWORD)(ptArray), (DWORD)(nWord), (DWORD)(nBit))

#define QuestRecordClearMidBits_t1p(ptArray, nWord) \
	D2CommonOrdinal10988((DWORD)(ptArray), (DWORD)(nWord))

#define QuestRecordNew_12(pPool) \
	D2CommonOrdinal10989((DWORD)(pPool))

#define QuestRecordFree_hwy(pPool, ptArray) \
	D2CommonOrdinal10990((DWORD)(pPool), (DWORD)(ptArray))

#define QuestRecordCopyAndSweep_g9(ptArray, pSrc, wBufSize, fSweep) \
	D2CommonOrdinal10991((DWORD)(ptArray), (DWORD)(pSrc), (DWORD)(wBufSize), (DWORD)(fSweep))

#define QuestRecordCopyOut_2a0(ptArray, pDst, wBufSize, dwUnused) \
	D2CommonOrdinal10992((DWORD)(ptArray), (DWORD)(pDst), (DWORD)(wBufSize), (DWORD)(dwUnused))

#define MissileCreateMissileData_bg0(hMissile) \
	D2CommonOrdinal10993((DWORD)(hMissile))

#define MissileFreeMissileData_bgk(hMissile) \
	D2CommonOrdinal10994((DWORD)(hMissile))

#define MissileSetLevel_0uw(hMissile, dwValue) \
	D2CommonOrdinal10995((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetLevel_a07(hMissile) \
	D2CommonOrdinal10996((DWORD)(hMissile))

#define MissileSetRange_5bx(hMissile, dwValue) \
	D2CommonOrdinal10997((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetRange_l40(hMissile) \
	D2CommonOrdinal10998((DWORD)(hMissile))

#define MissileSetRangeLeft_3i(hMissile, dwValue) \
	D2CommonOrdinal10999((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetRangeLeft_8k(hMissile) \
	D2CommonOrdinal11000((DWORD)(hMissile))

#define MissileCalcRangeUsed_qy7(hMissile) \
	D2CommonOrdinal11001((DWORD)(hMissile))

#define MissileSetIndexedByte_7q3(hMissile, dwIndex, bValue) \
	D2CommonOrdinal11002((DWORD)(hMissile), (DWORD)(dwIndex), (DWORD)(bValue))

#define MissileGetIndexedByte_gf1(hMissile, dwIndex) \
	((BYTE)D2CommonOrdinal11003((DWORD)(hMissile), (DWORD)(dwIndex)))

#define MissileGetClassId_1x7(hMissile) \
	D2CommonOrdinal11004((DWORD)(hMissile))

#define MissileSetLastCollideUnit_k9j(hMissile, hUnit) \
	D2CommonOrdinal11005((DWORD)(hMissile), (DWORD)(hUnit))

#define MissileTestLastCollideUnit_pe7(hMissile, hUnit) \
	((BOOL)D2CommonOrdinal11006((DWORD)(hMissile), (DWORD)(hUnit)))

#define MissileSetSpawnClass_svt(hMissile, dwValue) \
	D2CommonOrdinal11007((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetSpawnClass_3gd(hMissile) \
	D2CommonOrdinal11008((DWORD)(hMissile))

#define MissileSetSpawnRadius_6s(hMissile, dwValue) \
	D2CommonOrdinal11009((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetSpawnRadius_cvg(hMissile) \
	D2CommonOrdinal11010((DWORD)(hMissile))

#define MissileGetHitClass_k1(hMissile) \
	D2CommonOrdinal11011((DWORD)(hMissile))

#define MissileSetActivateAt_zw(hMissile, dwValue) \
	D2CommonOrdinal11012((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetActivateAt_xr(hMissile) \
	D2CommonOrdinal11013((DWORD)(hMissile))

#define MissileGetAnimRate_c5p(hMissile) \
	D2CommonOrdinal11014((DWORD)(hMissile))

#define MissileSetAnimRate_uh(hMissile, dwValue) \
	D2CommonOrdinal11015((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileSetScratchFirst_4s(hMissile, dwValue) \
	D2CommonOrdinal11016((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetScratchFirst_qyz(hMissile) \
	D2CommonOrdinal11017((DWORD)(hMissile))

#define MissileSetScratchSecond_hj5(hMissile, dwValue) \
	D2CommonOrdinal11018((DWORD)(hMissile), (DWORD)(dwValue))

#define MissileGetScratchSecond_qru(hMissile) \
	D2CommonOrdinal11019((DWORD)(hMissile))

#define MissileSetStoredUnit_nc1(hMissile, hUnit) \
	D2CommonOrdinal11020((DWORD)(hMissile), (DWORD)(hUnit))

#define MissileGetStoredUnit_42i(hMissile, pdwField0C, pdwField10) \
	D2CommonOrdinal11021((DWORD)(hMissile), (DWORD)(pdwField0C), (DWORD)(pdwField10))

#define WaypointTestField_a6h(pHistory, wField) \
	D2CommonOrdinal11022((DWORD)(pHistory), (DWORD)(wField))

#define WaypointSetField_hu(pHistory, wField) \
	D2CommonOrdinal11023((DWORD)(pHistory), (DWORD)(wField))

#define WaypointNewHistory_s4l(pPool) \
	((WORD *)D2CommonOrdinal11024((DWORD)(pPool)))

#define WaypointFreeHistory_qa9(pPool, pHistory) \
	D2CommonOrdinal11025((DWORD)(pPool), (DWORD)(pHistory))

#define WaypointCopyAndResetHistory_15(pHistory, pSrc) \
	((WORD *)D2CommonOrdinal11026((DWORD)(pHistory), (DWORD)(pSrc)))

#define WaypointExportHistory_6h7(pHistory, pOut) \
	D2CommonOrdinal11027((DWORD)(pHistory), (DWORD)(pOut))

#define WaypointGetLevelIndex_1z(nLevelId, pwOut) \
	((BOOL)D2CommonOrdinal11028((DWORD)(nLevelId), (DWORD)(pwOut)))

#define WaypointFindLevelByIndex_3(dwIndex, pdwOutLevelId) \
	((BOOL)D2CommonOrdinal11029((DWORD)(dwIndex), (DWORD)(pdwOutLevelId)))

#define GuildNothing_urw(dwUnused1) \
	D2CommonOrdinal11030((DWORD)(dwUnused1))

#define GuildsDataNew_7x(pPool) \
	D2CommonOrdinal11031((DWORD)(pPool))

#define GuildsDataFree_s(pData) \
	D2CommonOrdinal11032((DWORD)(pData))

#define GuildsReceiveSave_h8(hGuildData, dwUnused, wChunk, wOffset, wTotal, pbChunk)                  \
	((BOOL)D2CommonOrdinal11033((DWORD)(hGuildData), (DWORD)(dwUnused), (DWORD)(wChunk), (DWORD)(wOffset), \
		(DWORD)(wTotal), (DWORD)(pbChunk)))

#define GuildsReceiveRoster_clw(hGuildData, dwUnused, wChunk, wOffset, wTotal, pbChunk)                \
	((BOOL)D2CommonOrdinal11034((DWORD)(hGuildData), (DWORD)(dwUnused), (DWORD)(wChunk), (DWORD)(wOffset), \
		(DWORD)(wTotal), (DWORD)(pbChunk)))

#define GuildsWriteSave_n8o(hGuildData, pbBuffer, dwUnused, fItems) \
	((int)D2CommonOrdinal11035((DWORD)(hGuildData), (DWORD)(pbBuffer), (DWORD)(dwUnused), (DWORD)(fItems)))

#define GuildsWriteRoster_9q2(hGuildData, pbBuffer, nSize) \
	((int)D2CommonOrdinal11036((DWORD)(hGuildData), (DWORD)(pbBuffer), (DWORD)(nSize)))

#define GuildsGetActive_0(hGuildData) \
	D2CommonOrdinal11037((DWORD)(hGuildData))

#define GuildGetTag_0bh(hGuildData) \
	((BYTE *)D2CommonOrdinal11038((DWORD)(hGuildData)))

#define GuildGetName_0qt(hGuildData) \
	((BYTE *)D2CommonOrdinal11039((DWORD)(hGuildData)))

#define GuildGetWebLink_0j1(hGuildData) \
	((BYTE *)D2CommonOrdinal11040((DWORD)(hGuildData)))

#define GuildSetWebLink_198(hGuildData, pSrc) \
	D2CommonOrdinal11041((DWORD)(hGuildData), (DWORD)(pSrc))

#define GuildGetCharter_37z(hGuildData) \
	((BYTE *)D2CommonOrdinal11042((DWORD)(hGuildData)))

#define GuildSetCharter_15x(hGuildData, pSrc) \
	D2CommonOrdinal11043((DWORD)(hGuildData), (DWORD)(pSrc))

#define GuildsGetMembers_ne(hGuildData) \
	D2CommonOrdinal11044((DWORD)(hGuildData))

#define GuildGetEmblem_af(hGuildData, pbOut1, pbOut2, pbOut3) \
	D2CommonOrdinal11045((DWORD)(hGuildData), (DWORD)(pbOut1), (DWORD)(pbOut2), (DWORD)(pbOut3))

#define GuildSetEmblem_9h3(hGuildData, bVal1, bVal2, bVal3) \
	D2CommonOrdinal11046((DWORD)(hGuildData), (DWORD)(bVal1), (DWORD)(bVal2), (DWORD)(bVal3))

#define GuildsGetByteAfterEmblem_x9s(hGuildData) \
	D2CommonOrdinal11047((DWORD)(hGuildData))

#define GuildGetFlags_0fg(hGuildData) \
	D2CommonOrdinal11048((DWORD)(hGuildData))

#define GuildsGetCounterB_jxu(hGuildData) \
	D2CommonOrdinal11049((DWORD)(hGuildData))

#define GuildsDonateGold_11(hGuildData, pszName, dwAmount) \
	D2CommonOrdinal11051((DWORD)(hGuildData), (DWORD)(pszName), (DWORD)(dwAmount))

#define GuildsGetNextRankThreshold_hdh(hGuildData) \
	D2CommonOrdinal11052((DWORD)(hGuildData))

#define GuildsGetCounterA_uio(hGuildData) \
	D2CommonOrdinal11053((DWORD)(hGuildData))

#define GuildsAddCounterA_sw(hGuildData, dwAmount) \
	D2CommonOrdinal11055((DWORD)(hGuildData), (DWORD)(dwAmount))

#define GuildsSubtractCounterA_eup(hGuildData, dwAmount) \
	D2CommonOrdinal11056((DWORD)(hGuildData), (DWORD)(dwAmount))

#define GuildsGetVaultInventory_gwm(hGuildData) \
	D2CommonOrdinal11057((DWORD)(hGuildData))

#define GuildsSetVaultUnitId_w7j(hGuildData, dwVal) \
	D2CommonOrdinal11058((DWORD)(hGuildData), (DWORD)(dwVal))

#define GuildsGetVaultUnitId_79r(hGuildData) \
	D2CommonOrdinal11059((DWORD)(hGuildData))

#define GuildsGetVaultItemData_wk(hGuildData, ppOut, pwOut) \
	D2CommonOrdinal11060((DWORD)(hGuildData), (DWORD)(ppOut), (DWORD)(pwOut))

#define GuildsGetTrophyCaseInventory_2t(hGuildData) \
	D2CommonOrdinal11061((DWORD)(hGuildData))

#define GuildsSetTrophyCaseUnitId_uwk(hGuildData, dwVal) \
	D2CommonOrdinal11062((DWORD)(hGuildData), (DWORD)(dwVal))

#define GuildsGetTrophyCaseUnitId_g3e(hGuildData) \
	D2CommonOrdinal11063((DWORD)(hGuildData))

#define GuildsGetTrophyCaseItemData_r1x(hGuildData, ppOut, pwOut) \
	D2CommonOrdinal11064((DWORD)(hGuildData), (DWORD)(ppOut), (DWORD)(pwOut))

#define GuildsSetMessageBoardUnitId_ar(hGuildData, dwVal) \
	D2CommonOrdinal11065((DWORD)(hGuildData), (DWORD)(dwVal))

#define GuildsGetMessageBoardUnitId_m8(hGuildData) \
	D2CommonOrdinal11066((DWORD)(hGuildData))

#define GuildsPostAppend_r6h(hGuildData, pszName, pszText) \
	((BOOL)D2CommonOrdinal11067((DWORD)(hGuildData), (DWORD)(pszName), (DWORD)(pszText)))

#define GuildsPostRead_30(hGuildData, nPos, pszNameOut, pszTextOut) \
	D2CommonOrdinal11068((DWORD)(hGuildData), (DWORD)(nPos), (DWORD)(pszNameOut), (DWORD)(pszTextOut))

#define GuildsCopyPostBuffer_40(hGuildData, pDst) \
	D2CommonOrdinal11069((DWORD)(hGuildData), (DWORD)(pDst))

#define GuildsPostReceive_suf(hGuildData, wSize, wOffset, wTotalSize, pData)                     \
	D2CommonOrdinal11070((DWORD)(hGuildData), (DWORD)(wSize), (DWORD)(wOffset), (DWORD)(wTotalSize), \
		(DWORD)(pData))

#define GuildsListGetNext_jz(hGuildData, ptCur) \
	D2CommonOrdinal11071((DWORD)(hGuildData), (DWORD)(ptCur))

#define GuildsListFindByName_ba8(hGuildData, pszName) \
	D2CommonOrdinal11072((DWORD)(hGuildData), (DWORD)(pszName))

#define GuildsMemberSnapshot_c3w(hMember, pDst) \
	D2CommonOrdinal11073((DWORD)(hMember), (DWORD)(pDst))

#define GuildsListNodeSetFromRecord_zmn(hMember, pRecord) \
	D2CommonOrdinal11074((DWORD)(hMember), (DWORD)(pRecord))

#define GuildsGetMemberClass_2fn(hMember) \
	D2CommonOrdinal11075((DWORD)(hMember))

#define GuildsGetMemberRank_hu(hMember) \
	D2CommonOrdinal11076((DWORD)(hMember))

#define GuildsSetMemberRank_16(hMember, nRank) \
	D2CommonOrdinal11077((DWORD)(hMember), (DWORD)(nRank))

#define GuildsListRemoveByName_g11(hGuildData, pszName) \
	D2CommonOrdinal11078((DWORD)(hGuildData), (DWORD)(pszName))

#define GuildsUnpackField_75ed(dwPacked) \
	D2CommonOrdinal11079((DWORD)(dwPacked))

#define GuildsGetRank_0p(hGuildData) \
	D2CommonOrdinal11080((DWORD)(hGuildData))

#define GuildsGetRankLevelId_pl(hGuildData) \
	D2CommonOrdinal11081((DWORD)(hGuildData))

#define GuildSetChanged_1fo(hGuildData, fSet) \
	D2CommonOrdinal11082((DWORD)(hGuildData), (DWORD)(fSet))

#define GuildGetChanged_14f(hGuildData) \
	D2CommonOrdinal11083((DWORD)(hGuildData))

#define GuildsSetAllChanged_bi(hGuildData, fSet) \
	D2CommonOrdinal11084((DWORD)(hGuildData), (DWORD)(fSet))

#define GuildsGetEmblemChanged_3d(hGuildData) \
	D2CommonOrdinal11085((DWORD)(hGuildData))

#define ItemSavePackList_gy(hInventory, pbBuffer, nSize, dwUnused) \
	((int)D2CommonOrdinal11086((DWORD)(hInventory), (DWORD)(pbBuffer), (DWORD)(nSize), (DWORD)(dwUnused)))

#define ItemSaveUnpack_3vd(ptItemSave, pbBuffer) \
	((BOOL)D2CommonOrdinal11087((DWORD)(ptItemSave), (DWORD)(pbBuffer)))

#define MissileNothingFirst_bo(dwUnused1) \
	D2CommonOrdinal11088((DWORD)(dwUnused1))

#define MissileNothingSecond_clxg9(dwUnused1) \
	D2CommonOrdinal11089((DWORD)(dwUnused1))

#define UnitFindsNothingFirst_015(dwUnused1, dwUnused2, dwUnused3, dwUnused4) \
	D2CommonOrdinal11090((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3), (DWORD)(dwUnused4))

#define UnitFindsNothingSecond_b8c(dwUnused1, dwUnused2, dwUnused3, dwUnused4) \
	D2CommonOrdinal11091((DWORD)(dwUnused1), (DWORD)(dwUnused2), (DWORD)(dwUnused3), (DWORD)(dwUnused4))

#define PresetTagTableCountRow_ctl(bRow) \
	((int)D2CommonOrdinal11092((DWORD)(bRow)))

#define PresetTagTableGetCell_br2nc(bRow, nCol) \
	((int)D2CommonOrdinal11093((DWORD)(bRow), (DWORD)(nCol)))

#define PresetMonsterRemapCountRow_3lmx(bRow) \
	((int)D2CommonOrdinal11094((DWORD)(bRow)))

#define PresetMonsterRemapGetCell_yz2(bRow, nCol) \
	((int)D2CommonOrdinal11095((DWORD)(bRow), (DWORD)(nCol)))

#define LvlTblsTestLevelTypeAct_xph(nType, bAct) \
	((BOOL)D2CommonOrdinal11096((DWORD)(nType), (DWORD)(bAct)))

#define LvlTblsGetLevelTypeFile_039(nType, nFile, pszFile) \
	D2CommonOrdinal11097((DWORD)(nType), (DWORD)(nFile), (DWORD)(pszFile))

#define DataTblsGetDifficultyLevel_u0n(nDifficultyLevel) \
	D2CommonOrdinal11098((DWORD)(nDifficultyLevel))

#define PathGetCollisionTestMask_sg(ptPath) \
	D2CommonOrdinal11099((DWORD)(ptPath))

#define ITEMSTestUbercodeUnsetNoCheck_101du(dwItemClassIndex) \
	((BOOL)D2CommonOrdinal11100((DWORD)(dwItemClassIndex)))

#define ITEMSTestUbercodeUnset_wge(hItem) \
	((BOOL)D2CommonOrdinal11101((DWORD)(hItem)))

#define INVENTORYTestHasDeltaKey_77(ptInventory, dwItemId) \
	((BOOL)D2CommonOrdinal11102((DWORD)(ptInventory), (DWORD)(dwItemId)))

#define PathRestoreCollisionMask_gve(hUnit, fSkip) \
	D2CommonOrdinal11103((DWORD)(hUnit), (DWORD)(fSkip))

#define ItemSaveGet_cfy(ptItemSave, hItem) \
	D2CommonOrdinal11104((DWORD)(ptItemSave), (DWORD)(hItem))

#define INVENTORYSoftReset_zo(ptInventory) \
	D2CommonOrdinal11105((DWORD)(ptInventory))

#define DrlgGetLevelType_o3Raw D2CommonOrdinal10000
#define DrlgGetActNum_8Raw D2CommonOrdinal10001
#define DrlgGetLevelLOSDraw_je2uRaw D2CommonOrdinal10002
#define DrlgActUpdateRooms_rkRaw D2CommonOrdinal10003
#define DrlgGetLevelSaveMonsters_zjcoRaw D2CommonOrdinal10004
#define DrlgGetLevel_2u3Raw D2CommonOrdinal10005
#define DrlgGenerateLevel_kuRaw D2CommonOrdinal10006
#define DungeonRoomGetDrlgRoom_flzRaw D2CommonOrdinal10007
#define PresetRoomGetInfoFirstDword_knlRaw D2CommonOrdinal10008
#define PresetRoomGetFile_xpRaw D2CommonOrdinal10009
#define LvlTblsGetLevelDef_qbyRaw D2CommonOrdinal10010
#define LvlTblsGetAutomapCel_349Raw D2CommonOrdinal10011
#define DrlgFreeAct_9mjRaw D2CommonOrdinal10012
#define DrlgNewLevel_en5Raw D2CommonOrdinal10013
#define DrlgNewAct_jfRaw D2CommonOrdinal10014
#define DrlgGetBuiltCounts_n47Raw D2CommonOrdinal10015
#define CollisnGetZero_j656Raw D2CommonOrdinal10016
#define RoomTileGetThirdArrayCount_avRaw D2CommonOrdinal10017
#define RandomNothingZero_4934Raw D2CommonOrdinal10018
#define SkillsNothing_c9mRaw D2CommonOrdinal10019
#define PresetFileListClone_tn7Raw D2CommonOrdinal10020
#define PresetInfoDetachFirstDword_hx5Raw D2CommonOrdinal10021
#define PresetFileListFree_4gRaw D2CommonOrdinal10022
#define LvlTblsGetLevelTypeDef_aamRaw D2CommonOrdinal10023
#define LvlTblsGetPrest_yhRaw D2CommonOrdinal10024
#define DungeonRoomGetLevelWarpX_btkRaw D2CommonOrdinal10025
#define DungeonRoomSetWarpsDefAllowed_1Raw D2CommonOrdinal10026
#define DungeonRoomGetWarpUnit_219Raw D2CommonOrdinal10027
#define DungeonRoomGetUnitWarpDef_rguRaw D2CommonOrdinal10028
#define DungeonRoomGetUnitList_7aaRaw D2CommonOrdinal10029
#define DungeonRoomGetSecondTileArray_rnnRaw D2CommonOrdinal10030
#define DungeonRoomGetFirstTileArray_kgRaw D2CommonOrdinal10031
#define DungeonRoomGetThirdTileArray_d6Raw D2CommonOrdinal10032
#define DungeonRoomCopyRects_d2Raw D2CommonOrdinal10033
#define DungeonRoomGetNear_tm2Raw D2CommonOrdinal10034
#define DungeonRoomGetPlayerUnits_s0nRaw D2CommonOrdinal10035
#define DungeonActGetInitialLevelId_knRaw D2CommonOrdinal10036
#define DungeonNewAct_gk9Raw D2CommonOrdinal10037
#define DungeonFreeAct_urkRaw D2CommonOrdinal10038
#define DungeonRoomsOverlap_ykgRaw D2CommonOrdinal10039
#define DungeonActFindRoomByPoint_1aRaw D2CommonOrdinal10040
#define DungeonFindRoomGame_prRaw D2CommonOrdinal10041
#define DungeonRoomTestPointInSecondRect_bvzRaw D2CommonOrdinal10042
#define DungeonRoomGetKindFlag_nxRaw D2CommonOrdinal10043
#define DungeonGetActStartRoom_0rRaw D2CommonOrdinal10044
#define DungeonGetWarpRoom_3zsRaw D2CommonOrdinal10045
#define DungeonActGetDrawnLevel_dnRaw D2CommonOrdinal10046
#define DungeonRoomGetSecondRectShape_dsaRaw D2CommonOrdinal10047
#define DungeonRoomForEachNear_n5mRaw D2CommonOrdinal10048
#define DungeonRoomFindNearByPoint_htRaw D2CommonOrdinal10049
#define DungeonTestRoomGame_dg3Raw D2CommonOrdinal10050
#define DungeonRoomGetScaledBounds_t6Raw D2CommonOrdinal10051
#define DungeonRoomGetRectLTRB_iysRaw D2CommonOrdinal10052
#define DungeonRoomGetLight_gknRaw D2CommonOrdinal10053
#define DungeonRoomGetPresetUnits_1vkRaw D2CommonOrdinal10054
#define DungeonActGetFirstRoom_2aRaw D2CommonOrdinal10055
#define DungeonRoomGetLevelId_r3Raw D2CommonOrdinal10056
#define DungeonRoomGetVisLevel_755Raw D2CommonOrdinal10057
#define DungeonRoomGetLevelIdChecked_j3Raw D2CommonOrdinal10058
#define DungeonRoomHasExitFlags_ndlRaw D2CommonOrdinal10059
#define DungeonRoomGetFileName_j9eRaw D2CommonOrdinal10060
#define DungeonRoomSwitch_4dRaw D2CommonOrdinal10061
#define DungeonActFindRoomA_2teRaw D2CommonOrdinal10062
#define DungeonActFindRoomB_c1eRaw D2CommonOrdinal10063
#define DungeonActGetLevelRoom_keRaw D2CommonOrdinal10064
#define DungeonRoomAddNode_yieRaw D2CommonOrdinal10065
#define DungeonRoomFreeNodes_l0rRaw D2CommonOrdinal10066
#define DungeonRoomGetNodes_8ijRaw D2CommonOrdinal10067
#define DungeonActGetFirstActiveRoom_mb8Raw D2CommonOrdinal10068
#define DungeonActGetNextActiveRoom_8d7Raw D2CommonOrdinal10069
#define DungeonRoomCanRelease_b7Raw D2CommonOrdinal10070
#define DungeonRoomIsIdle_nRaw D2CommonOrdinal10071
#define DungeonRoomNearAllFlagged_amRaw D2CommonOrdinal10072
#define DungeonRoomTestPopulated_r5rRaw D2CommonOrdinal10073
#define DungeonRoomSetPopulated_79yRaw D2CommonOrdinal10074
#define DungeonActRemoveRoom_cb1Raw D2CommonOrdinal10075
#define DungeonRoomChangeLevel_ygRaw D2CommonOrdinal10076
#define DungeonActFreeIdleLevels_y36Raw D2CommonOrdinal10077
#define DungeonRoomAddClient_lwsRaw D2CommonOrdinal10078
#define DungeonRoomRemoveClient_isfRaw D2CommonOrdinal10079
#define DungeonRoomTickEmptyCounter_edRaw D2CommonOrdinal10080
#define DungeonRoomIsTown_5bRaw D2CommonOrdinal10081
#define DungeonRoomIsNone_11pRaw D2CommonOrdinal10082
#define DungeonRoomTestSkipsChangedList_wwRaw D2CommonOrdinal10083
#define DungeonActGetTownLevelId_kn7cRaw D2CommonOrdinal10084
#define DungeonLevelIsTown_y3y7Raw D2CommonOrdinal10085
#define DungeonRoomGetOutdoorFlag_71Raw D2CommonOrdinal10086
#define DungeonActGetDrlgAct_kwRaw D2CommonOrdinal10087
#define DungeonActGetMapSeed_qxuRaw D2CommonOrdinal10088
#define DungeonActCountLevelRooms_hpRaw D2CommonOrdinal10089
#define DungeonRoomShowWarpTiles_u4yRaw D2CommonOrdinal10090
#define DungeonRoomHideWarpTiles_x4Raw D2CommonOrdinal10091
#define DungeonRoomUpdateDoors_ksgRaw D2CommonOrdinal10092
#define DungeonRoomGetPoints_jtkRaw D2CommonOrdinal10093
#define DungeonGetLogicValue_qdRaw D2CommonOrdinal10094
#define DungeonRoomGetLogicNode_d1vRaw D2CommonOrdinal10095
#define DungeonRoomGetLogicList_smpRaw D2CommonOrdinal10096
#define DungeonGetPortalLevels_erRaw D2CommonOrdinal10097
#define DungeonGetPortalLevelBit_vfgyRaw D2CommonOrdinal10098
#define DungeonRoomIncPlayerUnits_f7uRaw D2CommonOrdinal10099
#define DungeonRoomDecPlayerUnits_dodRaw D2CommonOrdinal10100
#define DungeonRoomSetHold_sczRaw D2CommonOrdinal10101
#define DungeonActSetRoomMadeCallback_wtRaw D2CommonOrdinal10102
#define DungeonRoomAnimateNear_cpRaw D2CommonOrdinal10103
#define DungeonActSyncAnimFrames_ogrRaw D2CommonOrdinal10104
#define DungeonRoomRingBufferPush_ideRaw D2CommonOrdinal10105
#define DungeonCalcScreenToTile_qcRaw D2CommonOrdinal10106
#define D2CommonEnvScreenToTilePairRawRaw D2CommonOrdinal10108
#define DungeonCalcTileToScreen_e9fRaw D2CommonOrdinal10109
#define DungeonCalcSubtileToScreen_fsRaw D2CommonOrdinal10110
#define DungeonCalcScaledSubtileToScreen_pyRaw D2CommonOrdinal10111
#define EnvTileToSubtile_m7Raw D2CommonOrdinal10112
#define DungeonCalcScreenToTileFloor_3eRaw D2CommonOrdinal10113
#define DungeonCalcTileToScreenOffset_jphRaw D2CommonOrdinal10114
#define EnvComputeTileBoundsPair_crrRaw D2CommonOrdinal10115
#define EnvComputeScreenOriginPair_9r3Raw D2CommonOrdinal10116
#define CollisnTestPoint_gu6Raw D2CommonOrdinal10117
#define CollisnTestSize_n0hRaw D2CommonOrdinal10118
#define CollisnTestArea_ocvRaw D2CommonOrdinal10119
#define CollisnTestPattern_csyRaw D2CommonOrdinal10120
#define CollisnTestPatternAny_yxRaw D2CommonOrdinal10121
#define CollisnClearPoint_zaRaw D2CommonOrdinal10122
#define CollisnClearSize_97cRaw D2CommonOrdinal10123
#define CollisnClearArea_1kRaw D2CommonOrdinal10124
#define CollisnClearPattern_8v1Raw D2CommonOrdinal10125
#define CollisnSetPoint_yoRaw D2CommonOrdinal10126
#define CollisnSetSize_o93Raw D2CommonOrdinal10127
#define CollisnSetArea_miRaw D2CommonOrdinal10128
#define CollisnSetPattern_bffRaw D2CommonOrdinal10129
#define CollisnMoveSize_asbRaw D2CommonOrdinal10130
#define CollisnMovePattern_jdpRaw D2CommonOrdinal10131
#define CollisnDualUpdate_fnhRaw D2CommonOrdinal10132
#define CollisnFindSpawnPointNear_lRaw D2CommonOrdinal10133
#define CollisnFindSpawnPointRadius_0oRaw D2CommonOrdinal10134
#define CollisnFindFreeArea_hh8Raw D2CommonOrdinal10135
#define CollisnFindSpawnPointStep_3xzRaw D2CommonOrdinal10136
#define CollisnFindSpawnPointField_mhsRaw D2CommonOrdinal10137
#define PathNothingThird_1ppgiRaw D2CommonOrdinal10138
#define PathNothingFourth_5bquqRaw D2CommonOrdinal10139
#define PathGetWaypointSquare_peiRaw D2CommonOrdinal10140
#define PathCompute_34dRaw D2CommonOrdinal10141
#define PathReplaceCollisionMask_omRaw D2CommonOrdinal10142
#define PathSetCollisionTracking_jeRaw D2CommonOrdinal10143
#define PathSetVelocity_t8Raw D2CommonOrdinal10144
#define PathGetVelocity_khoRaw D2CommonOrdinal10145
#define PathSetMaxVelocity_250Raw D2CommonOrdinal10146
#define PathGetMaxVelocity_155Raw D2CommonOrdinal10147
#define PathSetAccel_h6Raw D2CommonOrdinal10148
#define PathGetAccel_5paRaw D2CommonOrdinal10149
#define PathCreate_2fRaw D2CommonOrdinal10150
#define PathClearSteps_cw9Raw D2CommonOrdinal10151
#define PathGetStepCount_4qRaw D2CommonOrdinal10152
#define PathGetStepIndex_uyRaw D2CommonOrdinal10153
#define PathFreePool_rgRaw D2CommonOrdinal10154
#define PathGetSteps_gjRaw D2CommonOrdinal10155
#define PathGetFacing_hcbRaw D2CommonOrdinal10156
#define PathGetTargetFacing_diRaw D2CommonOrdinal10157
#define PathSetFacingSmoothed_3dRaw D2CommonOrdinal10158
#define PathSetFacingImmediate_xtRaw D2CommonOrdinal10159
#define PathGetGameX_c0lRaw D2CommonOrdinal10160
#define PathGetGameY_ny7Raw D2CommonOrdinal10161
#define PathGetScreenX_j25Raw D2CommonOrdinal10162
#define PathGetScreenY_a3Raw D2CommonOrdinal10163
#define PathGetRoom_kqRaw D2CommonOrdinal10164
#define PathSetRoom_sykRaw D2CommonOrdinal10165
#define PathGetPrevRoom_1j0Raw D2CommonOrdinal10166
#define PathClearPrevRoom_ajwRaw D2CommonOrdinal10167
#define PathSetTargetCoord_gxRaw D2CommonOrdinal10168
#define PathGetTargetSnapshot_87Raw D2CommonOrdinal10169
#define PathTestLeftRoom_g5qRaw D2CommonOrdinal10170
#define PathSetLeftRoom_tlfRaw D2CommonOrdinal10171
#define PathTestCollisionTracking_cxRaw D2CommonOrdinal10172
#define PathGetTargetX_lcRaw D2CommonOrdinal10173
#define PathGetTargetY_ojRaw D2CommonOrdinal10174
#define PathGetStepX_x18Raw D2CommonOrdinal10175
#define PathGetStepY_stdRaw D2CommonOrdinal10176
#define PathSetTarget_ecRaw D2CommonOrdinal10177
#define PathGetTarget_kx6Raw D2CommonOrdinal10178
#define PathGetCollisionMask_pdqRaw D2CommonOrdinal10179
#define PathSetCollisionMask_pzRaw D2CommonOrdinal10180
#define PathSetCollisionTestMask_4rxRaw D2CommonOrdinal10181
#define PathSetType_cntRaw D2CommonOrdinal10182
#define PathRestoreType_0yuRaw D2CommonOrdinal10183
#define PathGetType_eqaRaw D2CommonOrdinal10184
#define PathSetDistMax_0qRaw D2CommonOrdinal10185
#define PathGetDistMax_mcRaw D2CommonOrdinal10186
#define PathSetSquareCountdown_wv9Raw D2CommonOrdinal10187
#define PathGetSquareCountdown_vp0Raw D2CommonOrdinal10188
#define PathSetSearchReach_aiRaw D2CommonOrdinal10189
#define PathStepFacing_89Raw D2CommonOrdinal10190
#define PathGetRawX_sm6Raw D2CommonOrdinal10191
#define PathGetRawY_d5Raw D2CommonOrdinal10192
#define PathSetRawX_gvRaw D2CommonOrdinal10193
#define PathSetRawY_aoRaw D2CommonOrdinal10194
#define PathGetSavedSteps_09aRaw D2CommonOrdinal10195
#define PathGetSavedStepX_f4Raw D2CommonOrdinal10196
#define PathGetSavedStepY_bRaw D2CommonOrdinal10197
#define PathGetLineOfSight_gseRaw D2CommonOrdinal10198
#define PathGetCachedCollision_j2vRaw D2CommonOrdinal10199
#define PathSetFacingFree_279Raw D2CommonOrdinal10200
#define PathClearKeptTarget_iaiRaw D2CommonOrdinal10201
#define PathSetStopDistance_z7Raw D2CommonOrdinal10202
#define PathGetStopDistance_9ygRaw D2CommonOrdinal10203
#define PathSetTargetOffset_1knRaw D2CommonOrdinal10204
#define PathSetMoving_cdcRaw D2CommonOrdinal10205
#define PathTestMoving_0foRaw D2CommonOrdinal10206
#define PathGetCollisionPatternByUnit_akRaw D2CommonOrdinal10207
#define PathSetCollisionPatternByUnit_akaRaw D2CommonOrdinal10208
#define PathUnitSetPeriodicRecalc_l9cRaw D2CommonOrdinal10209
#define PathUnitPeriodicRecalc_o9rRaw D2CommonOrdinal10210
#define PathResetCollisionPattern_c3Raw D2CommonOrdinal10211
#define StepGetSquareDirection_erRaw D2CommonOrdinal10212
#define PathTurnToSquare_rsjRaw D2CommonOrdinal10213
#define PathSetRecalcBudget_ip6Raw D2CommonOrdinal10214
#define PathGetRecalcBudget_wRaw D2CommonOrdinal10215
#define PathAddRecalcBudget_zxRaw D2CommonOrdinal10216
#define PathDistanceSquared_bh7Raw D2CommonOrdinal10217
#define PathFreeIfSet_abRaw D2CommonOrdinal10218
#define PathSetCollisionByType_j3Raw D2CommonOrdinal10219
#define PathClearCollisionByType_nhRaw D2CommonOrdinal10220
#define PathGetEndX_rdbRaw D2CommonOrdinal10221
#define PathGetEndY_c5uRaw D2CommonOrdinal10222
#define StepUnitWalk_4qfRaw D2CommonOrdinal10223
#define StepUnitTestAtTarget_hp1Raw D2CommonOrdinal10224
#define PathClearIfExists_8s6Raw D2CommonOrdinal10225
#define StepTeleportUnit_1shRaw D2CommonOrdinal10226
#define StepTeleportUnitForceRecalc_twRaw D2CommonOrdinal10227
#define StepPlaceUnit_g4hRaw D2CommonOrdinal10228
#define StepMoveUnit_6cRaw D2CommonOrdinal10229
#define StepSnapToSquare_hkkRaw D2CommonOrdinal10230
#define StepTestSquareCrossed_wauRaw D2CommonOrdinal10231
#define StepRideHorse_d2kRaw D2CommonOrdinal10232
#define StepUnitRecalcPath_3abRaw D2CommonOrdinal10233
#define PathTestHasMoreSteps_5sjRaw D2CommonOrdinal10234
#define PathNothingFirst_d3xRaw D2CommonOrdinal10235
#define PathNothingZero_fpzRaw D2CommonOrdinal10236
#define INVENTORYCreate_89cRaw D2CommonOrdinal10237
#define INVENTORYDestroy_25iRaw D2CommonOrdinal10238
#define INVENTORYAddItem_6wnRaw D2CommonOrdinal10239
#define INVENTORYRemoveItem_vgeRaw D2CommonOrdinal10240
#define INVENTORYTestHasItem_y0Raw D2CommonOrdinal10241
#define INVENTORYFindFreeSpace_02kRaw D2CommonOrdinal10242
#define INVENTORYPlaceItem_5ghRaw D2CommonOrdinal10243
#define INVENTORYTestPlaceAt_0sRaw D2CommonOrdinal10244
#define INVENTORYTestSwapAt_oslRaw D2CommonOrdinal10245
#define INVENTORYPlaceItemAt_6jRaw D2CommonOrdinal10246
#define INVENTORYRemoveItemAt_2vnRaw D2CommonOrdinal10247
#define INVENTORYClearGrid_o14Raw D2CommonOrdinal10248
#define INVENTORYGetItemAt_6k5Raw D2CommonOrdinal10249
#define INVENTORYSetLocSlot_5kRaw D2CommonOrdinal10250
#define INVENTORYClearLocSlot_ftRaw D2CommonOrdinal10251
#define INVENTORYGetEquipField_y6yRaw D2CommonOrdinal10252
#define INVENTORYTestEquipCompat_06kRaw D2CommonOrdinal10253
#define INVENTORYGetLocSlot_gbRaw D2CommonOrdinal10254
#define INVENTORYFindEquippedMatch_6qRaw D2CommonOrdinal10255
#define INVENTORYGetBodyLocItem_4m4Raw D2CommonOrdinal10256
#define INVENTORYFindSlotIndex_feRaw D2CommonOrdinal10257
#define INVENTORYSetCursorItem_jxdRaw D2CommonOrdinal10258
#define INVENTORYGetCursorItem_nkcRaw D2CommonOrdinal10259
#define INVENTORYFindGridStack_hkqRaw D2CommonOrdinal10260
#define INVENTORYFindEquippedStack_1oaRaw D2CommonOrdinal10261
#define INVENTORYFindGridBook_a3qRaw D2CommonOrdinal10262
#define INVENTORYPlaceBeltItem_0wmRaw D2CommonOrdinal10263
#define INVENTORYClearBeltSlot_byhRaw D2CommonOrdinal10264
#define INVENTORYTestItemFits_mk2Raw D2CommonOrdinal10265
#define INVENTORYFindBeltSlot_15Raw D2CommonOrdinal10266
#define INVENTORYAddBeltItem_ineRaw D2CommonOrdinal10267
#define INVENTORYGetBeltSlot_yqRaw D2CommonOrdinal10268
#define INVENTORYGetBeltSlotFor_zlpRaw D2CommonOrdinal10269
#define INVENTORYFindShieldInHands_yk7Raw D2CommonOrdinal10270
#define INVENTORYGetWeapon_2eRaw D2CommonOrdinal10271
#define INVENTORYTestTorsoArmorWorn_8m0Raw D2CommonOrdinal10272
#define INVENTORYTestSlotFits_vd2Raw D2CommonOrdinal10273
#define INVENTORYGetCategoryListHead_3rhRaw D2CommonOrdinal10274
#define INVENTORYGetCategoryListHeadAlt_vkRaw D2CommonOrdinal10275
#define INVENTORYClearCategoryList_lqRaw D2CommonOrdinal10276
#define INVENTORYGetDeltaListHead_bsxRaw D2CommonOrdinal10277
#define INVENTORYClearDeltaList_04Raw D2CommonOrdinal10278
#define INVENTORYAddDeltaNode_kwaRaw D2CommonOrdinal10279
#define INVENTORYGetCategoryListCount_ojRaw D2CommonOrdinal10280
#define INVENTORYFindGridItemByType_e2nRaw D2CommonOrdinal10281
#define INVENTORYFindEquippedByType_xeRaw D2CommonOrdinal10282
#define INVENTORYFindEquippedByCode_7pRaw D2CommonOrdinal10283
#define INVENTORYCountEquippedSetItems_7fmRaw D2CommonOrdinal10284
#define INVENTORYOfferAddDelta_mbqRaw D2CommonOrdinal10285
#define INVENTORYOfferRemoveDelta_nrfRaw D2CommonOrdinal10286
#define INVENTORYTestCanEquipSlot_2pRaw D2CommonOrdinal10287
#define INVENTORYSetOwnerId_swRaw D2CommonOrdinal10288
#define INVENTORYGetOwnerId_vxRaw D2CommonOrdinal10289
#define INVENTORYAppendTrackedNode_8d0Raw D2CommonOrdinal10290
#define INVENTORYRemoveTrackedNode_07Raw D2CommonOrdinal10291
#define INVENTORYGetTrackedListHead_aylqRaw D2CommonOrdinal10292
#define INVENTORYGetTrackedListCount_m9Raw D2CommonOrdinal10293
#define INVENTORYWriteSaveHeaderItems_750Raw D2CommonOrdinal10294
#define INVENTORYTestBodyLocPlace_ypuRaw D2CommonOrdinal10295
#define INVENTORYCountFreeCells_v5iRaw D2CommonOrdinal10296
#define INVENTORYTestTradeSpaceRaw D2CommonOrdinal10297
#define INVENTORYNothing_33mRaw D2CommonOrdinal10298
#define INVENTORYNodeGetNext_0tRaw D2CommonOrdinal10299
#define INVENTORYNodeGetKeyA_ombRaw D2CommonOrdinal10300
#define INVENTORYNodeGetItemId_m7Raw D2CommonOrdinal10301
#define INVENTORYNodeGetCategory_tm1Raw D2CommonOrdinal10302
#define INVENTORYNodeSetAcceptedIfWeapon_2bfRaw D2CommonOrdinal10303
#define INVENTORYNodeGetAccepted_fmkRaw D2CommonOrdinal10304
#define INVENTORYListFindNode_niRaw D2CommonOrdinal10305
#define INVENTORYNodeGetKeyB_wmpRaw D2CommonOrdinal10306
#define INVENTORYNodeGetDeltaItemId_etjRaw D2CommonOrdinal10307
#define INVENTORYNodeGetTrackedNext_t3Raw D2CommonOrdinal10308
#define INVENTORYNodeGetTrackedKey_dzRaw D2CommonOrdinal10309
#define INVENTORYNodeGetTrackedData_q9Raw D2CommonOrdinal10310
#define INVENTORYNodeGetTrackedFlag_p4mRaw D2CommonOrdinal10311
#define UnitTestMonsterCombinedFlag_ti7Raw D2CommonOrdinal10312
#define UnitTestModeGroup_unRaw D2CommonOrdinal10313
#define UnitGetThreeIfInModeGroup_h7Raw D2CommonOrdinal10314
#define UnitGetFirstSkill_5cRaw D2CommonOrdinal10315
#define UnitGetLeftSkill_y5Raw D2CommonOrdinal10316
#define UnitGetRightSkill_djrRaw D2CommonOrdinal10317
#define UnitGetSkillThirdCached_ejRaw D2CommonOrdinal10318
#define UnitSetSkillThirdCached_zzRaw D2CommonOrdinal10319
#define UnitSetAnimRecord_2szRaw D2CommonOrdinal10320
#define UnitGetX_ypiRaw D2CommonOrdinal10321
#define UnitGetXFixed_71hRaw D2CommonOrdinal10322
#define UnitSetX_arRaw D2CommonOrdinal10323
#define UnitGetY_a1Raw D2CommonOrdinal10324
#define UnitGetYFixed_qdzRaw D2CommonOrdinal10325
#define UnitSetY_6nRaw D2CommonOrdinal10326
#define UnitGetPosition_utRaw D2CommonOrdinal10327
#define UnitGetScreenX_yb5Raw D2CommonOrdinal10328
#define UnitGetScreenY_lewRaw D2CommonOrdinal10329
#define UnitGetScreenPosition_otzRaw D2CommonOrdinal10330
#define UnitGetSizeX_eg7Raw D2CommonOrdinal10331
#define UnitGetSizeY_hoRaw D2CommonOrdinal10332
#define UnitGetTypeFlags_9fRaw D2CommonOrdinal10333
#define UnitCalcGoldBankLimit_wtwRaw D2CommonOrdinal10334
#define UnitSetScreenX_t8rRaw D2CommonOrdinal10335
#define UnitSetScreenY_80gRaw D2CommonOrdinal10336
#define UnitGetPathRoom_018Raw D2CommonOrdinal10337
#define UnitClearPathRoom_rvRaw D2CommonOrdinal10338
#define UnitSetTarget_xcRaw D2CommonOrdinal10339
#define UnitGetTargetType_q6Raw D2CommonOrdinal10340
#define UnitGetTargetId_rgkRaw D2CommonOrdinal10341
#define UnitSetTargetStrict_ywRaw D2CommonOrdinal10342
#define UnitSetMode_hnyRaw D2CommonOrdinal10343
#define UnitInitModeAnim_lprRaw D2CommonOrdinal10344
#define UnitInitPosition_93Raw D2CommonOrdinal10345
#define UnitSetCollision_axRaw D2CommonOrdinal10346
#define UnitClearCollision_p8vRaw D2CommonOrdinal10347
#define UnitGetObjectNameOffset_yy2Raw D2CommonOrdinal10348
#define UnitGetLookupBytes_gpeRaw D2CommonOrdinal10349
#define UnitGetRoomChanged_kv3Raw D2CommonOrdinal10350
#define UnitSetRoomChanged_1wRaw D2CommonOrdinal10351
#define UnitSetChanged_30xRaw D2CommonOrdinal10352
#define UnitFindSkillByType_igRaw D2CommonOrdinal10353
#define UnitTestMonsterSoft_gh9Raw D2CommonOrdinal10354
#define UnitGetWeaponNumber_acRaw D2CommonOrdinal10355
#define UnitTestPositionClear_laRaw D2CommonOrdinal10356
#define UnitTestLineBlocked_zu2Raw D2CommonOrdinal10357
#define UnitTestLineBlockedIgnoring_evmRaw D2CommonOrdinal10358
#define UnitTestLineBlockedToPoint_40Raw D2CommonOrdinal10359
#define UnitGetStateByte_m9Raw D2CommonOrdinal10360
#define UnitGetItemFlagsWord_9fRaw D2CommonOrdinal10361
#define UnitGetItemCodeValue_tcRaw D2CommonOrdinal10362
#define UnitCalcLifePercent_8eRaw D2CommonOrdinal10363
#define UnitGetAnimMode_ngbRaw D2CommonOrdinal10364
#define UnitSetAnimMode_v5Raw D2CommonOrdinal10365
#define UnitInitAnimState_oroRaw D2CommonOrdinal10366
#define UnitSetAnimSequencePos_nkhRaw D2CommonOrdinal10367
#define UnitStepAnimState_ckiRaw D2CommonOrdinal10368
#define UnitStepAnimPos_382Raw D2CommonOrdinal10369
#define UnitStepAnimPosTo_a2eRaw D2CommonOrdinal10370
#define UnitUpdateAnimRate_jzRaw D2CommonOrdinal10371
#define UnitSetMissileAnimRate_6iRaw D2CommonOrdinal10372
#define UnitTestAnimComplete_msuRaw D2CommonOrdinal10373
#define UnitGetAnimFrameAndCount_34kRaw D2CommonOrdinal10374
#define UnitGetAnimPosAndLength_1bRaw D2CommonOrdinal10375
#define UnitSetAnimEventFlagByte_eijRaw D2CommonOrdinal10376
#define UnitGetAnimFrameByte_6yRaw D2CommonOrdinal10377
#define UnitTakeLight_1zRaw D2CommonOrdinal10378
#define AddUnitToRoom_wcmRaw D2CommonOrdinal10379
#define UnitRoomAddToChangedList_ziRaw D2CommonOrdinal10380
#define UnitRoomRemoveUnit_8eiRaw D2CommonOrdinal10381
#define UnitRoomRemoveFromChangedList_r0Raw D2CommonOrdinal10382
#define UnitRoomSortByTileY_n8Raw D2CommonOrdinal10383
#define UnitRoomTestUnitInRoom_vroRaw D2CommonOrdinal10384
#define UnitRoomLeave_zn1Raw D2CommonOrdinal10385
#define UnitRoomClearChangedList_1psRaw D2CommonOrdinal10386
#define UnitIsDoor_hizRaw D2CommonOrdinal10387
#define UnitTestObjectSubclassBitZero_8Raw D2CommonOrdinal10388
#define UnitGetObjectClassInfoPtr_gmRaw D2CommonOrdinal10389
#define UnitGetObjectShrine_60uRaw D2CommonOrdinal10390
#define UnitSetObjectShrine_0anRaw D2CommonOrdinal10391
#define UnitGetProximityMetric_1g1Raw D2CommonOrdinal10392
#define UnitUtilGetDistance_73Raw D2CommonOrdinal10393
#define UnitCalcEdgeDistance_hwnRaw D2CommonOrdinal10394
#define UnitUtilIsWithinRange_b63Raw D2CommonOrdinal10395
#define UnitFindsInit_vq0Raw D2CommonOrdinal10396
#define UnitFindsFreeArray_88dRaw D2CommonOrdinal10397
#define UnitFindsFindUnits_wjRaw D2CommonOrdinal10398
#define UnitFindsTestUnit_79Raw D2CommonOrdinal10399
#define UnitFindsSearchRoom_23mRaw D2CommonOrdinal10400
#define UnitUtilFindOverlappingUnit_l9Raw D2CommonOrdinal10401
#define UnitUtilFindUnitAtPoint_hwRaw D2CommonOrdinal10402
#define UnitFindsTestRoomsNear_x9Raw D2CommonOrdinal10403
#define UnitGetInvRecordIndex_kiRaw D2CommonOrdinal10404
#define UnitTestObjectHasCollision_djRaw D2CommonOrdinal10405
#define UnitGetDistanceX_e6lRaw D2CommonOrdinal10406
#define UnitGetDistanceY_f6Raw D2CommonOrdinal10407
#define UnitPathSetExtra_0akRaw D2CommonOrdinal10408
#define UnitSyncPosition_1xtRaw D2CommonOrdinal10409
#define UnitSetLinkedUnit_oRaw D2CommonOrdinal10410
#define UnitSetLinkedUnitIds_qzyRaw D2CommonOrdinal10411
#define UnitSetSecondLinkedUnit_khxRaw D2CommonOrdinal10412
#define UnitSetPositionExtra_02Raw D2CommonOrdinal10413
#define UnitUtilSetTestCallback_9uRaw D2CommonOrdinal10414
#define UnitCreatePlrInfo_0lRaw D2CommonOrdinal10415
#define UnitFreePlrInfo_4rRaw D2CommonOrdinal10416
#define UnitSetPlayerName_b4iRaw D2CommonOrdinal10417
#define UnitGetPlayerName_y3yRaw D2CommonOrdinal10418
#define UnitGetPlrInfo_n3Raw D2CommonOrdinal10419
#define UnitSetPlayerLevelBits_eb9Raw D2CommonOrdinal10420
#define UnitGetPlayerLevelBits_1e3Raw D2CommonOrdinal10421
#define UnitGetObjectFlags_bjdRaw D2CommonOrdinal10422
#define UnitSetObjectFlags_ovRaw D2CommonOrdinal10423
#define UnitTestObjectFlags_19aRaw D2CommonOrdinal10424
#define UnitGetOverlayHeightClass_deRaw D2CommonOrdinal10425
#define UnitCalcArmorClassWithBonus_xxnRaw D2CommonOrdinal10426
#define UnitGetAttackerIndexedValue_hjRaw D2CommonOrdinal10427
#define UnitGetActiveWeapon_krvRaw D2CommonOrdinal10428
#define UnitGetWClassModeValue_25aRaw D2CommonOrdinal10429
#define UnitAddAnimOverlay_bsRaw D2CommonOrdinal10430
#define UnitGetCombinedStatDelta_2xyRaw D2CommonOrdinal10431
#define UnitCalcGoldLimit_otlRaw D2CommonOrdinal10432
#define UnitApplyPrimaryWeaponSwap_qlRaw D2CommonOrdinal10433
#define UnitApplyEquipStatSwap_94uRaw D2CommonOrdinal10434
#define UnitTestEquipSlotConflict_guwRaw D2CommonOrdinal10435
#define UnitSyncPlayerRightSkill_l5Raw D2CommonOrdinal10436
#define UnitSyncPlayerLeftSkill_9Raw D2CommonOrdinal10437
#define UnitGetPlayerRightSkill_qwfRaw D2CommonOrdinal10438
#define UnitGetPlayerLeftSkill_ppoRaw D2CommonOrdinal10439
#define UnitSetPlayerWeaponId_51Raw D2CommonOrdinal10440
#define UnitGetPlayerWeaponId_k5Raw D2CommonOrdinal10441
#define UnitGetPathFlagByte_l1Raw D2CommonOrdinal10442
#define UnitSetObjectLinks_7g6Raw D2CommonOrdinal10443
#define UnitGetObjectLinks_feRaw D2CommonOrdinal10444
#define UnitAllocAuxBlock_n1xRaw D2CommonOrdinal10445
#define UnitFreeAuxBlock_gi7Raw D2CommonOrdinal10446
#define StatsListSetValueA_cloRaw D2CommonOrdinal10447
#define StatsListAddValue_0c3Raw D2CommonOrdinal10448
#define StatsListSetValueB_lxgRaw D2CommonOrdinal10449
#define StatsListGetValueA_axRaw D2CommonOrdinal10450
#define StatsContainerGetEntry_4ayRaw D2CommonOrdinal10451
#define StatsListReset_lb0Raw D2CommonOrdinal10452
#define StatsUnitFreeLists_46oRaw D2CommonOrdinal10453
#define StatsAllocList_67nRaw D2CommonOrdinal10454
#define StatsGetListSourceType_fy1Raw D2CommonOrdinal10455
#define StatsGetListSourceId_lzpRaw D2CommonOrdinal10456
#define StatsGetListEndFrame_yalRaw D2CommonOrdinal10457
#define StatsUnitUnlinkList_ybqRaw D2CommonOrdinal10458
#define StatsUnitLinkList_bwRaw D2CommonOrdinal10459
#define StatsSetListEndFrame_7rRaw D2CommonOrdinal10460
#define StatsSetListRemoveCallback_9o7Raw D2CommonOrdinal10461
#define StatsSetListState_lxpRaw D2CommonOrdinal10462
#define StatsGetListState_rhvRaw D2CommonOrdinal10463
#define StatsFindListByState_0jRaw D2CommonOrdinal10464
#define StatsFindListByMask_t0rRaw D2CommonOrdinal10465
#define StatsListFree_1xnRaw D2CommonOrdinal10466
#define StatsUnitSetActiveStateBit_7p8Raw D2CommonOrdinal10467
#define StatsGetState_yqRaw D2CommonOrdinal10468
#define StatsUnitSetActiveStateValue_r7Raw D2CommonOrdinal10469
#define StatsUnitTestActiveStateBit_3vvRaw D2CommonOrdinal10470
#define StatsUnitTestAnyActiveState_9zRaw D2CommonOrdinal10471
#define StatsUnitClearActiveStates_30dRaw D2CommonOrdinal10472
#define StatsUnitCommitPendingFlags_piRaw D2CommonOrdinal10473
#define StatsUnitGetPendingFlags_90Raw D2CommonOrdinal10474
#define StatsGetFive_fw4Raw D2CommonOrdinal10475
#define StatsTestStateInOverlayGroup_udwRaw D2CommonOrdinal10476
#define StatsTestStateSharedList_liRaw D2CommonOrdinal10477
#define StatsTestStateSharedListBase_u1vcjRaw D2CommonOrdinal10478
#define StatsTestStateStoresStat_ky14Raw D2CommonOrdinal10479
#define StatsUnitTestHasAction_x0Raw D2CommonOrdinal10480
#define StatsUnitTestOverlayGroup_v79Raw D2CommonOrdinal10481
#define StatsTestStatePassesOn_01aRaw D2CommonOrdinal10482
#define StatsTestStateSendsValue_m08nRaw D2CommonOrdinal10483
#define StatsTestStateSendsTwoValues_glubqRaw D2CommonOrdinal10484
#define StatsTestStateSetAll_iz46Raw D2CommonOrdinal10485
#define StatsTestStateSetNoneA_n5n9Raw D2CommonOrdinal10486
#define StatsTestStateSetNoneB_4voRaw D2CommonOrdinal10487
#define StatsUnitGetZero_sdRaw D2CommonOrdinal10488
#define StatsUnitClearFieldEc_hb2Raw D2CommonOrdinal10489
#define StatsUnitCallChanged_6rcRaw D2CommonOrdinal10490
#define StatsUnitCallChangedAll_dtiRaw D2CommonOrdinal10491
#define StatsUnitClampToMax_l6Raw D2CommonOrdinal10492
#define StatsUnitFreeStateLists_m78Raw D2CommonOrdinal10493
#define StatsUnitExpireLists_47zRaw D2CommonOrdinal10494
#define StatsUnitSetValue_wzRaw D2CommonOrdinal10495
#define StatsUnitAddValue_isbRaw D2CommonOrdinal10496
#define StatsUnitGetValue_8tRaw D2CommonOrdinal10497
#define StatsGetTotalValue_xbnRaw D2CommonOrdinal10498
#define StatsUnitGetBaseValue_eblRaw D2CommonOrdinal10499
#define StatsUnitGetBonusValue_mvwRaw D2CommonOrdinal10500
#define StatsUnitApplyDye_t2Raw D2CommonOrdinal10501
#define StatsUnitRemoveDye_668Raw D2CommonOrdinal10502
#define StatsUnitRebuildExport_4vlRaw D2CommonOrdinal10503
#define StatsUnitAllocStats_6bbRaw D2CommonOrdinal10504
#define StatsUnitFreeStats_fylRaw D2CommonOrdinal10505
#define StatsSetListEndFrameSecond_ls7Raw D2CommonOrdinal10506
#define StatsGetGlobalListEndFrame_vrlRaw D2CommonOrdinal10507
#define StatsTestHasOverlay_5moRaw D2CommonOrdinal10508
#define StatsListSetValuePacked_uklRaw D2CommonOrdinal10509
#define StatsListGetValueB_kdRaw D2CommonOrdinal10510
#define StatsUnitClearHasOverlay_vffRaw D2CommonOrdinal10511
#define StatsUnitSetHasOverlay_zsRaw D2CommonOrdinal10512
#define StatsTestModifying_2eqRaw D2CommonOrdinal10513
#define StatsUnitTestLightColor_f9Raw D2CommonOrdinal10514
#define StatsUnitTestToHitRaised_3rRaw D2CommonOrdinal10515
#define StatsUnitTestDamageRaised_p6dRaw D2CommonOrdinal10516
#define StatsUnitTestArmorClassRaised_q7oRaw D2CommonOrdinal10517
#define StatsUnitTestFireResistRaised_eebRaw D2CommonOrdinal10518
#define StatsUnitTestColdResistRaised_3y3Raw D2CommonOrdinal10519
#define StatsUnitTestLightResistRaised_y6Raw D2CommonOrdinal10520
#define StatsUnitTestPoisonResistRaised_4h9Raw D2CommonOrdinal10521
#define StatsUnitTestToHitLowered_vzkRaw D2CommonOrdinal10522
#define StatsUnitTestDamageLowered_fg7Raw D2CommonOrdinal10523
#define StatsUnitTestArmorClassLowered_6lRaw D2CommonOrdinal10524
#define StatsUnitTestFireResistLowered_0osRaw D2CommonOrdinal10525
#define StatsUnitTestColdResistLowered_mdRaw D2CommonOrdinal10526
#define StatsUnitTestLightResistLowered_bvbRaw D2CommonOrdinal10527
#define StatsUnitTestPoisonResistLowered_ihRaw D2CommonOrdinal10528
#define StatsUnitTestMatchState_2jRaw D2CommonOrdinal10529
#define StatsUnitTestOwnedState_24Raw D2CommonOrdinal10530
#define StatsTestStateOwned_8xv2Raw D2CommonOrdinal10531
#define StatsUnitTestStateKept_1ziRaw D2CommonOrdinal10532
#define StatsUnitTestStateGroupA_sysRaw D2CommonOrdinal10533
#define StatsTestStateGroupA_34Raw D2CommonOrdinal10534
#define StatsUnitTestStateGroupB_y7pRaw D2CommonOrdinal10535
#define StatsTestStateGroupB_9nRaw D2CommonOrdinal10536
#define StatsUnitTestRegenBaseOnly_0sRaw D2CommonOrdinal10537
#define StatsUnitTestStateGroupC_6iRaw D2CommonOrdinal10538
#define StatsUnitTestNoColors_19Raw D2CommonOrdinal10539
#define StatsUnitGetAlignment_qs4Raw D2CommonOrdinal10540
#define StatsUnitsTestSameAlignment_edRaw D2CommonOrdinal10541
#define StatsUnitCalcMaxHp_kbRaw D2CommonOrdinal10542
#define StatsUnitCalcMaxMana_if8Raw D2CommonOrdinal10543
#define StatsUnitCalcMaxStamina_61yRaw D2CommonOrdinal10544
#define StatsUnitCalcMaxDurability_0aRaw D2CommonOrdinal10545
#define StatsUnitCalcMaxDamage_a6aRaw D2CommonOrdinal10546
#define StatsUnitCalcMinDamage_gg4Raw D2CommonOrdinal10547
#define StatsUnitCalcArmorClass_dxpRaw D2CommonOrdinal10548
#define ExcelParseRecords_lx8Raw D2CommonOrdinal10549
#define ExcelOpen_aqfRaw D2CommonOrdinal10550
#define ExcelFileFree_rwuRaw D2CommonOrdinal10551
#define ExcelFileGetRowCount_008Raw D2CommonOrdinal10552
#define DataTblsFreeAll_wq35Raw D2CommonOrdinal10553
#define DataTblsLoadAll_a27Raw D2CommonOrdinal10554
#define DataTblsLoadExcelFile_00uRaw D2CommonOrdinal10555
#define DataTblsAllocAndTokenize_rybRaw D2CommonOrdinal10556
#define DataTblsFreeBlock_3nfhRaw D2CommonOrdinal10557
#define DataTblsNothing_hnjRaw D2CommonOrdinal10558
#define DataTblsGetCharStats_2eRaw D2CommonOrdinal10559
#define MonsterTblsGetStats_e3Raw D2CommonOrdinal10560
#define MissileTblsGetMissile_gaRaw D2CommonOrdinal10561
#define MissileTblsGetVel_fqRaw D2CommonOrdinal10562
#define OverlayTblsGetOverlay_vuRaw D2CommonOrdinal10563
#define MonsterTblsGetRun_iyRaw D2CommonOrdinal10564
#define DataTblsGetCharStatsTxt_0ryRaw D2CommonOrdinal10565
#define DataTblsGetSkill_1brRaw D2CommonOrdinal10566
#define DataTblsGetSkillCount_08fcRaw D2CommonOrdinal10567
#define ArenaGetZero_dgkRaw D2CommonOrdinal10568
#define ItemTblsGetItemStatsDesc_mmRaw D2CommonOrdinal10569
#define ItemTblsGetItemStats_wb2Raw D2CommonOrdinal10570
#define ItemTblsFindItemByCode_dctRaw D2CommonOrdinal10571
#define ItemTblsFindItemIndexByCode_bqk8Raw D2CommonOrdinal10572
#define ItemTblsGetMagicAffixDesc_qtRaw D2CommonOrdinal10573
#define ItemTblsGetMagicAffix_y7fRaw D2CommonOrdinal10574
#define ItemTblsGetRareAffixDesc_9lRaw D2CommonOrdinal10575
#define ItemTblsGetRareAffix_ivRaw D2CommonOrdinal10576
#define ItemTblsGetUniqueItemDesc_nuRaw D2CommonOrdinal10577
#define ItemTblsGetUniqueItem_b8qRaw D2CommonOrdinal10578
#define ItemTblsGetSetItemDesc_pgRaw D2CommonOrdinal10579
#define ItemTblsGetSetItem_satRaw D2CommonOrdinal10580
#define ItemTblsGetQualityItemDesc_wbgRaw D2CommonOrdinal10581
#define ItemTblsGetQualityItem_znwRaw D2CommonOrdinal10582
#define ItemTblsGetLowQualityItemDesc_vc9Raw D2CommonOrdinal10583
#define ItemTblsGetLowQualityItem_us7Raw D2CommonOrdinal10584
#define ItemTblsGetGemDesc_4ykRaw D2CommonOrdinal10585
#define ItemTblsGetGem_28Raw D2CommonOrdinal10586
#define ItemTblsGetBookDesc_5dRaw D2CommonOrdinal10587
#define ItemTblsGetBook_f7wRaw D2CommonOrdinal10588
#define ItemTblsGetItemRatioDesc_u7Raw D2CommonOrdinal10589
#define ItemTblsGetItemRatio_7zRaw D2CommonOrdinal10590
#define ObjTblsGetShrine_6n0Raw D2CommonOrdinal10591
#define ObjTblsGetShrineCount_2waaRaw D2CommonOrdinal10592
#define ObjTblsGetObject_stgRaw D2CommonOrdinal10593
#define ObjTblsGetObjGroup_fpRaw D2CommonOrdinal10594
#define DataTblsGetExperience_b8eRaw D2CommonOrdinal10595
#define DataTblsGetMaxLevel_nxgdRaw D2CommonOrdinal10596
#define DataTblsGetLevelFromExperience_aoRaw D2CommonOrdinal10597
#define LvlTblsGetLevelData_9zgRaw D2CommonOrdinal10598
#define LvlTblsGetRain_ng8Raw D2CommonOrdinal10599
#define LvlTblsGetMud_5ayRaw D2CommonOrdinal10600
#define LvlTblsGetNoPer_iohgRaw D2CommonOrdinal10601
#define InvTblsGetInvRect_a4Raw D2CommonOrdinal10602
#define InvTblsGetGrid_wcRaw D2CommonOrdinal10603
#define InvTblsGetBodyLoc_jjcRaw D2CommonOrdinal10604
#define BeltTblsGetBelt_r85Raw D2CommonOrdinal10605
#define BeltTblsGetBox_6tRaw D2CommonOrdinal10606
#define AnimTblsSetUnitAnimSpeed_l4Raw D2CommonOrdinal10607
#define AnimTblsGetAnimInfo_3suRaw D2CommonOrdinal10608
#define MonsterTblsSetVelocity_csnoRaw D2CommonOrdinal10609
#define TokTblsGetPlayerDesc_d35Raw D2CommonOrdinal10610
#define TokTblsGetMonsterDesc_kqRaw D2CommonOrdinal10611
#define TokTblsGetObjectDesc_f59Raw D2CommonOrdinal10612
#define TokTblsGetPlayerToken_lupRaw D2CommonOrdinal10613
#define TokTblsGetMonsterToken_165Raw D2CommonOrdinal10614
#define TokTblsGetObjectToken_4cbRaw D2CommonOrdinal10615
#define TokTblsGetComponent_wzRaw D2CommonOrdinal10616
#define TokTblsGetArmor_v6mRaw D2CommonOrdinal10617
#define MonsterTblsGetRandomUniqueTitle_z4vRaw D2CommonOrdinal10618
#define MonsterTblsGetRandomUniquePrefix_h1Raw D2CommonOrdinal10619
#define MonsterTblsRollUniqueSuffix_eRaw D2CommonOrdinal10620
#define MonsterTblsRollUniqueAppellation_e0Raw D2CommonOrdinal10621
#define MonsterTblsGetTreasureClassDesc_mpgRaw D2CommonOrdinal10622
#define MonsterTblsGetTreasureClass_6fRaw D2CommonOrdinal10623
#define MonsterTblsGetMonItemPercentDesc_qp5Raw D2CommonOrdinal10624
#define MonsterTblsGetMonItemPercent_e7Raw D2CommonOrdinal10625
#define ArenaGetCharTemplateCount_cvki7Raw D2CommonOrdinal10626
#define ArenaGetCharTemplate_5uRaw D2CommonOrdinal10627
#define ArenaGetCharTemplateClass_23pRaw D2CommonOrdinal10628
#define TransformTblsWarnStub_nthRaw D2CommonOrdinal10629
#define MonsterTblsGetSuperUnique_l5cRaw D2CommonOrdinal10630
#define MonsterTblsTestSecondIsSel_hgRaw D2CommonOrdinal10631
#define MonsterTblsTestNeverSel_nuRaw D2CommonOrdinal10632
#define ItemTblsGetGambleItems_yc1Raw D2CommonOrdinal10633
#define OverlayTblsGetFrames_60bRaw D2CommonOrdinal10634
#define OverlayTblsGetPreDraw_rg1Raw D2CommonOrdinal10635
#define OverlayTblsGetXoffset_04c1Raw D2CommonOrdinal10636
#define OverlayTblsGetYoffset_om9Raw D2CommonOrdinal10637
#define OverlayTblsGetTrans_heskRaw D2CommonOrdinal10638
#define OverlayTblsGetLight_t5Raw D2CommonOrdinal10639
#define OverlayTblsGet1ofN_n4eRaw D2CommonOrdinal10640
#define OverlayTblsGetDir_p0Raw D2CommonOrdinal10641
#define OverlayTblsGetAnimSequence_bt0Raw D2CommonOrdinal10642
#define SequenceGetLengthFixed_x7Raw D2CommonOrdinal10643
#define SequenceGetFrameCount_0slRaw D2CommonOrdinal10644
#define TokTblsGetFrameData_euRaw D2CommonOrdinal10645
#define TokTblsGetFrameClass_vvRaw D2CommonOrdinal10646
#define ITEMSCreateItemData_egRaw D2CommonOrdinal10647
#define ITEMSFreeItemData_ucRaw D2CommonOrdinal10648
#define ITEMSGetCategory_c9Raw D2CommonOrdinal10649
#define ITEMSSetCategory_0ybRaw D2CommonOrdinal10650
#define ITEMSGetItemSeed_bd3Raw D2CommonOrdinal10651
#define ITEMSAdvanceItemSeed_drRaw D2CommonOrdinal10652
#define ITEMSGetItemSeedValue_g0tRaw D2CommonOrdinal10653
#define ITEMSSetItemSeedValue_vsfRaw D2CommonOrdinal10654
#define ITEMSDataGetModType_wcbRaw D2CommonOrdinal10655
#define ITEMSDataSetModType_duRaw D2CommonOrdinal10656
#define ITEMSDataGetMagicPrefixAt_jzRaw D2CommonOrdinal10657
#define ITEMSDataSetMagicPrefixAt_8wtRaw D2CommonOrdinal10658
#define ITEMSDataGetMagicSuffixAt_v0kRaw D2CommonOrdinal10659
#define ITEMSDataSetMagicSuffixAt_ocRaw D2CommonOrdinal10660
#define ITEMSDataGetRarePrefix_tjRaw D2CommonOrdinal10661
#define ITEMSDataSetRarePrefix_scRaw D2CommonOrdinal10662
#define ITEMSDataGetRareSuffix_7dRaw D2CommonOrdinal10663
#define ITEMSDataSetRareSuffix_kidRaw D2CommonOrdinal10664
#define ITEMSDataTestFlags_z4Raw D2CommonOrdinal10665
#define ITEMSDataSetFlags_grkRaw D2CommonOrdinal10666
#define ITEMSDataGetFlags_py4Raw D2CommonOrdinal10667
#define ITEMSDataTestCmdFlags_r8Raw D2CommonOrdinal10668
#define ITEMSDataSetCmdFlags_hxeRaw D2CommonOrdinal10669
#define ITEMSDataGetCmdFlags_f5Raw D2CommonOrdinal10670
#define ITEMSDataSetMagicPrefix_13zRaw D2CommonOrdinal10671
#define ITEMSDataGetMagicPrefix_h43Raw D2CommonOrdinal10672
#define ITEMSDataSetMagicSuffix_hrpRaw D2CommonOrdinal10673
#define ITEMSDataGetMagicSuffix_cu0Raw D2CommonOrdinal10674
#define ITEMSGetLevelId_drRaw D2CommonOrdinal10675
#define ITEMSSetLevelId_nwRaw D2CommonOrdinal10676
#define ITEMSDataGetPage_7vnRaw D2CommonOrdinal10677
#define ITEMSDataSetPage_13bRaw D2CommonOrdinal10678
#define ITEMSDataGetSwapPage_bjRaw D2CommonOrdinal10679
#define ITEMSDataSetSwapPage_9nRaw D2CommonOrdinal10680
#define ITEMSGetNameBuffer_66Raw D2CommonOrdinal10681
#define ITEMSSetNameBuffer_2n0Raw D2CommonOrdinal10682
#define ITEMSDataGetEarLevel_gxRaw D2CommonOrdinal10683
#define ITEMSDataSetEarLevel_iRaw D2CommonOrdinal10684
#define ITEMSDataGetGfxIndex_ug8Raw D2CommonOrdinal10685
#define ITEMSDataSetGfxIndex_5sRaw D2CommonOrdinal10686
#define ITEMSIsWeapon_5Raw D2CommonOrdinal10687
#define ITEMSIsWeaponNoCheck_0054Raw D2CommonOrdinal10688
#define ITEMSDataGetUniqueOrSetRow_0xvRaw D2CommonOrdinal10689
#define ITEMSDataSetUniqueOrSetRow_9w0Raw D2CommonOrdinal10690
#define ITEMSDataSetOwnerId_80Raw D2CommonOrdinal10691
#define ITEMSDataGetOwnerId_0xbRaw D2CommonOrdinal10692
#define ITEMSIsArmor_y0nRaw D2CommonOrdinal10693
#define ITEMSIsArmorNoCheck_x5nqRaw D2CommonOrdinal10694
#define ITEMSTestHasBodyLoc_0eRaw D2CommonOrdinal10695
#define ITEMSIsMiscellaneousNoCheck_29yRaw D2CommonOrdinal10696
#define ITEMSIsMiscellaneous_716Raw D2CommonOrdinal10697
#define ITEMSGetZeroA_30buRaw D2CommonOrdinal10698
#define ITEMSGetZeroB_0141hRaw D2CommonOrdinal10699
#define ITEMSGetConstantFive_6btRaw D2CommonOrdinal10700
#define ITEMSTestSellable_i2wRaw D2CommonOrdinal10701
#define ITEMSGetTypeWClass_6onRaw D2CommonOrdinal10702
#define ITEMSGetTypeTwoHandedWClass_4rhRaw D2CommonOrdinal10703
#define ITEMSGetTypeCode_w3Raw D2CommonOrdinal10704
#define ITEMSGetTypeAlternateGfxOrCode_4bpRaw D2CommonOrdinal10705
#define ITEMSGetTypeComponent_tsRaw D2CommonOrdinal10706
#define ITEMSGetTypeInvWidthHeight_04Raw D2CommonOrdinal10707
#define ITEMSGetTypeBodyLocs_0taRaw D2CommonOrdinal10708
#define ITEMSGetType_4qvRaw D2CommonOrdinal10709
#define ITEMSGetTypeNoCheck_c9lRaw D2CommonOrdinal10710
#define ITEMSGetTypeLevel_7mRaw D2CommonOrdinal10711
#define ITEMSMaskFlags_b7k7Raw D2CommonOrdinal10712
#define ITEMSSetOrClearFlags_5rwRaw D2CommonOrdinal10713
#define ITEMSTestFitsInventorySpace_corRaw D2CommonOrdinal10714
#define ITEMSGetRequiredLevel_hbRaw D2CommonOrdinal10715
#define ITEMSTestTypeBodyLocEqual_70Raw D2CommonOrdinal10716
#define ITEMSGetTypeThrowable_q70Raw D2CommonOrdinal10717
#define ITEMSGetTypeMissileType_q9sRaw D2CommonOrdinal10718
#define ITEMSGetTypeRangeAdder_xiRaw D2CommonOrdinal10719
#define ITEMSGetTypeThrowableNoCheck_52Raw D2CommonOrdinal10720
#define ITEMSTestTypeWClassEqualNoCheck_9wuRaw D2CommonOrdinal10721
#define ITEMSTestTypeWClassEqual_xRaw D2CommonOrdinal10722
#define ITEMSGetTypeQuivered_i4Raw D2CommonOrdinal10723
#define ITEMSGetTypeQuiveredNoCheck_f2nxRaw D2CommonOrdinal10724
#define ITEMSGetTypeTwoHanded_vjRaw D2CommonOrdinal10725
#define ITEMSGetTypeTwoHandedNoCheck_z7fw0Raw D2CommonOrdinal10726
#define ITEMSGetTypeStackable_e3mRaw D2CommonOrdinal10727
#define ITEMSGetTypeBelt_1rRaw D2CommonOrdinal10728
#define ITEMSTestTypeGroupMatch_rjkRaw D2CommonOrdinal10729
#define ITEMSTestAutobeltOrFits_qoq4Raw D2CommonOrdinal10730
#define ITEMSGetTypeUseable_cuRaw D2CommonOrdinal10731
#define ITEMSGetTypeUnique_rdhRaw D2CommonOrdinal10732
#define ITEMSGetTypeQuest_qdRaw D2CommonOrdinal10733
#define ITEMSTestTypeSellableNoCheck_c59Raw D2CommonOrdinal10734
#define ITEMSGetPrice_dmzRaw D2CommonOrdinal10735
#define ITEMSCountUnidentified_758Raw D2CommonOrdinal10736
#define ITEMSTestRepairable_nd0Raw D2CommonOrdinal10737
#define ITEMSTestTypeIdentifiable_qzy0Raw D2CommonOrdinal10738
#define ITEMSGetTranslateTblFirst_81Raw D2CommonOrdinal10739
#define ITEMSGetTypeMaxStackNoCheck_f2u8Raw D2CommonOrdinal10740
#define ITEMSGetTypeMaxStack_gRaw D2CommonOrdinal10741
#define ITEMSGetTypeMinStackNoCheck_xmgRaw D2CommonOrdinal10742
#define ITEMSGetTypeMinStack_3xRaw D2CommonOrdinal10743
#define ITEMSTestTypeBitfieldFourthBit_6lgRaw D2CommonOrdinal10744
#define ITEMSTestTypeBitfieldThirdBit_v9xRaw D2CommonOrdinal10745
#define ITEMSTestTypeBitfieldSecondBit_qffRaw D2CommonOrdinal10746
#define ITEMSTestTypeBitfieldFirstBit_mv91Raw D2CommonOrdinal10747
#define ITEMSGetSpellIcon_vcbRaw D2CommonOrdinal10748
#define ITEMSGetTypeDurWarning_h6Raw D2CommonOrdinal10749
#define ITEMSGetTypeQntWarning_ybRaw D2CommonOrdinal10750
#define ITEMSGetTypeStrBonus_ustRaw D2CommonOrdinal10751
#define ITEMSGetTypeDexBonus_ap1Raw D2CommonOrdinal10752
#define ITEMSGetTypeHasInvNoCheck_61lRaw D2CommonOrdinal10753
#define ITEMSGetTypeHasInv_wu0Raw D2CommonOrdinal10754
#define ITEMSTestTypeHasDurability_m9Raw D2CommonOrdinal10755
#define ITEMSTestKeepsRolledQuality_hRaw D2CommonOrdinal10756
#define ITEMSGetTypeGemSocketsNoCheck_o72Raw D2CommonOrdinal10757
#define ITEMSGetTypeGemSockets_jabRaw D2CommonOrdinal10758
#define ITEMSGetWClassIndex_6i9Raw D2CommonOrdinal10759
#define ITEMSTestTypeTransmogrifyNoCheck_uta0Raw D2CommonOrdinal10760
#define ITEMSTestTypeTransmogrify_3mRaw D2CommonOrdinal10761
#define ITEMSTestModTypeMagicOrAbove_eclRaw D2CommonOrdinal10762
#define ITEMSGetTypeHitClass_dx9Raw D2CommonOrdinal10763
#define ITEMSTestOneOrTwoHanded_8n1Raw D2CommonOrdinal10764
#define ITEMSGetColorTransform_1en4Raw D2CommonOrdinal10765
#define ITEMSTestModifiable_eRaw D2CommonOrdinal10766
#define ITEMSGetWeaponGroupEnum_vb1Raw D2CommonOrdinal10767
#define ITEMSTestCanStack_w4qRaw D2CommonOrdinal10768
#define ITEMSValidateQuantity_9Raw D2CommonOrdinal10769
#define ITEMSTestSetComplete_f9Raw D2CommonOrdinal10770
#define ITEMSTestEffectsActive_00lRaw D2CommonOrdinal10771
#define ITEMSScaleValueByPlayerClass_ryeRaw D2CommonOrdinal10772
#define ITEMSScaleValueByPlayerClassAlt_ylRaw D2CommonOrdinal10773
#define LoggingUnpackDword_oe8Raw D2CommonOrdinal10774
#define ITEMSDataGetPreviousPage_1b3Raw D2CommonOrdinal10775
#define ITEMSDataSetPreviousPage_tjqRaw D2CommonOrdinal10776
#define ITEMSModsApply_e4zRaw D2CommonOrdinal10777
#define ITEMSModsApplySetProperties_0puRaw D2CommonOrdinal10778
#define ITEMSModsGetStatId_k81Raw D2CommonOrdinal10779
#define ITEMSModsTestMagicFits_ugRaw D2CommonOrdinal10780
#define ITEMSModsTestRareFits_ainRaw D2CommonOrdinal10781
#define ITEMSModsTestQualityFits_jbRaw D2CommonOrdinal10782
#define ITEMSRollElixirKind_76wRaw D2CommonOrdinal10783
#define ITEMSAddRandomSkillStatsByType_3erRaw D2CommonOrdinal10784
#define COMPOSITGetCofName_763Raw D2CommonOrdinal10785
#define COMPOSITGetCofNameForUnit_73hRaw D2CommonOrdinal10786
#define COMPOSITGetWeaponClassIndex_r6xRaw D2CommonOrdinal10787
#define COMPOSITGetWeaponClass_82jRaw D2CommonOrdinal10788
#define COMPOSITGetUnitWeaponClass_ymeRaw D2CommonOrdinal10789
#define COMPOSITTestSlotMember_ntqlxRaw D2CommonOrdinal10790
#define COMPOSITIsRangedAttack_n4Raw D2CommonOrdinal10791
#define COMPOSITGetComponentByte_m3Raw D2CommonOrdinal10792
#define ChatNodeNew_7dcRaw D2CommonOrdinal10793
#define ChatNodeFree_kwkRaw D2CommonOrdinal10794
#define ChatNodeGetDuration_56Raw D2CommonOrdinal10795
#define ChatNodeGetEndFrame_10Raw D2CommonOrdinal10796
#define ChatNodeCopyString_xsjRaw D2CommonOrdinal10797
#define ChatNodeGetTextBox_8zcRaw D2CommonOrdinal10798
#define ChatNodeSetTextBox_z00Raw D2CommonOrdinal10799
#define ChatNodeGetMessageByte_9qwRaw D2CommonOrdinal10800
#define WaypointSetChatNodeMessageByte_178Raw D2CommonOrdinal10801
#define TextListNew_ljRaw D2CommonOrdinal10802
#define TextListFree_texRaw D2CommonOrdinal10803
#define TextListInsert_emRaw D2CommonOrdinal10804
#define TextListRemoveById_am5Raw D2CommonOrdinal10805
#define TextListCountMenuLines_83Raw D2CommonOrdinal10806
#define TextListFindMenuLineId_53jRaw D2CommonOrdinal10807
#define TextListFindOpeningTextId_xsRaw D2CommonOrdinal10808
#define TextListFindFallbackTextId_uybRaw D2CommonOrdinal10809
#define TextListPack_9yRaw D2CommonOrdinal10810
#define TextListUnpack_q8cRaw D2CommonOrdinal10811
#define TextListSort_iqjRaw D2CommonOrdinal10812
#define SeedInit_99fRaw D2CommonOrdinal10813
#define SeedSet_zeyRaw D2CommonOrdinal10814
#define SeedGetLow_tymRaw D2CommonOrdinal10815
#define SeedGetHigh_25Raw D2CommonOrdinal10816
#define SeedNothing_766kRaw D2CommonOrdinal10817
#define SeedRand_0fvRaw D2CommonOrdinal10819
#define SeedBetween_fmRaw D2CommonOrdinal10820
#define SeedInvent_reufeRaw D2CommonOrdinal10821
#define SeedSetState_fyRaw D2CommonOrdinal10822
#define SeedGetState_eoRaw D2CommonOrdinal10823
#define EnvTick_m6Raw D2CommonOrdinal10824
#define EnvGetSun_19fRaw D2CommonOrdinal10825
#define EnvGetIntensity_sbcRaw D2CommonOrdinal10826
#define EnvGetColor_0vRaw D2CommonOrdinal10827
#define EnvGetZeroField_5eRaw D2CommonOrdinal10828
#define EnvNextCycle_i9Raw D2CommonOrdinal10829
#define EnvGetCycle_2Raw D2CommonOrdinal10830
#define EnvGetState_bczRaw D2CommonOrdinal10831
#define EnvSetCycle_5xgRaw D2CommonOrdinal10832
#define EnvGetCycleValue_k5mRaw D2CommonOrdinal10833
#define EnvGetCycleTime_ej2Raw D2CommonOrdinal10834
#define EnvNextCycleTime_xl9Raw D2CommonOrdinal10835
#define EnvSetAltCycle_1x9Raw D2CommonOrdinal10836
#define EnvSetUsualCycle_ca1Raw D2CommonOrdinal10837
#define SkillsLookupKeyAFromKeyB_zk6yRaw D2CommonOrdinal10838
#define SkillsLookupKeyBFromKeyA_f6a6fRaw D2CommonOrdinal10839
#define SkillsUpdatePassive_jyRaw D2CommonOrdinal10840
#define SkillsRefreshPassives_aqRaw D2CommonOrdinal10841
#define SkillsGetNodeModeIfAny_gylRaw D2CommonOrdinal10842
#define SkillsGetNodeShiver_xoRaw D2CommonOrdinal10843
#define SkillsGetNodeRange_m9fRaw D2CommonOrdinal10844
#define SkillsAllocNode_bazRaw D2CommonOrdinal10845
#define SkillsRebuildCaches_u6Raw D2CommonOrdinal10846
#define SkillsNodeGetNext_3gzRaw D2CommonOrdinal10847
#define SkillsHeadGetFirst_oqrRaw D2CommonOrdinal10848
#define SkillsFindByKey_ijRaw D2CommonOrdinal10849
#define SkillsDecrementSkill_99fRaw D2CommonOrdinal10850
#define SkillsAddSkill_37yRaw D2CommonOrdinal10851
#define SkillsSetSkillLevel_4dzRaw D2CommonOrdinal10852
#define SkillsExchangeSelected_tvRaw D2CommonOrdinal10853
#define SkillsGetSelectedUnsafe_nRaw D2CommonOrdinal10854
#define SkillsFreeList_1leRaw D2CommonOrdinal10855
#define SkillsCacheLeftSkill_ufRaw D2CommonOrdinal10856
#define SkillsCacheRightSkill_yvRaw D2CommonOrdinal10857
#define SkillsGetNodeType_6kRaw D2CommonOrdinal10858
#define SkillsTestUsable_kcRaw D2CommonOrdinal10859
#define SkillsGetNodeSlot_u0aRaw D2CommonOrdinal10860
#define SkillsGetNodeTypeRecord_xx3Raw D2CommonOrdinal10861
#define SkillsGetComboFlags_7bmRaw D2CommonOrdinal10862
#define SkillsCalcNodeLevel_yz8Raw D2CommonOrdinal10863
#define SkillsGetNodeScratchA_zaqRaw D2CommonOrdinal10864
#define SkillsSetNodeScratchA_tm3Raw D2CommonOrdinal10865
#define SkillsGetNodeScratchB_lnRaw D2CommonOrdinal10866
#define SkillsSetNodeScratchB_n8Raw D2CommonOrdinal10867
#define SkillsResetNode_dRaw D2CommonOrdinal10868
#define SkillsSetNodeMode_5iRaw D2CommonOrdinal10869
#define SkillsGetNodeMode_dlaRaw D2CommonOrdinal10870
#define SkillsGetNodeScratchC_4Raw D2CommonOrdinal10871
#define SkillsGetNodeScratchD_rxuRaw D2CommonOrdinal10872
#define SkillsGetNodeScratchE_5iqRaw D2CommonOrdinal10873
#define SkillsGetNodeScratchF_schRaw D2CommonOrdinal10874
#define SkillsSetNodeScratchC_feqRaw D2CommonOrdinal10875
#define SkillsSetNodeScratchD_85Raw D2CommonOrdinal10876
#define SkillsSetNodeScratchE_zgkRaw D2CommonOrdinal10877
#define SkillsSetNodeScratchF_1cRaw D2CommonOrdinal10878
#define SkillsSetNodeFlags_w1Raw D2CommonOrdinal10879
#define SkillsGetNodeFlags_65hRaw D2CommonOrdinal10880
#define SkillsGetTypeReqLevel_rxrvRaw D2CommonOrdinal10881
#define SkillsCalcReqLevel_f8Raw D2CommonOrdinal10882
#define SkillsTestPrerequisites_doRaw D2CommonOrdinal10883
#define SkillsTestStatRequirements_vrwRaw D2CommonOrdinal10884
#define SkillsGetTypeParamOne_9t8Raw D2CommonOrdinal10885
#define SkillsGetTypeParamTwo_cmogRaw D2CommonOrdinal10886
#define SkillsGetTypeParamThree_vn9Raw D2CommonOrdinal10887
#define SkillsGetTypeParamFour_4uRaw D2CommonOrdinal10888
#define SkillsGetTypeParamFive_j47dRaw D2CommonOrdinal10889
#define SkillsGetTypeParamSix_skp3Raw D2CommonOrdinal10890
#define SkillsCalcParamOneByLevel_001Raw D2CommonOrdinal10891
#define SkillsCalcParamThreeByLevel_h80rRaw D2CommonOrdinal10892
#define SkillsCalcParamFiveByLevel_8xs2Raw D2CommonOrdinal10893
#define SkillsCalcToHitByLevel_99Raw D2CommonOrdinal10894
#define SkillsSumNodeBonus_9paRaw D2CommonOrdinal10895
#define SkillsCalcManaCost_m0taRaw D2CommonOrdinal10896
#define SkillsCalcValueA_018Raw D2CommonOrdinal10897
#define SkillsCalcValueB_1hRaw D2CommonOrdinal10898
#define SkillsCalcEMinByLevel_3y1Raw D2CommonOrdinal10899
#define SkillsCalcEMaxByLevel_04jsRaw D2CommonOrdinal10900
#define SkillsCalcELenByLevel_boRaw D2CommonOrdinal10901
#define SkillsGetTypeHitShift_ra7tRaw D2CommonOrdinal10902
#define SkillsGetTypeCharClass_7w6sRaw D2CommonOrdinal10903
#define SkillsGetNodeCount_6osRaw D2CommonOrdinal10904
#define SkillsSetNodeCount_jpRaw D2CommonOrdinal10905
#define SkillsClearFlagIfMatched_eweRaw D2CommonOrdinal10906
#define SkillsUpdateNodeSeed_shRaw D2CommonOrdinal10907
#define SkillsGetNodeRangeForUnit_d23Raw D2CommonOrdinal10908
#define SkillsUnitTestGuardF_x9nRaw D2CommonOrdinal10909
#define SkillsUnitTestGuardD_y4Raw D2CommonOrdinal10910
#define SkillsUnitTestGuardA_qhqRaw D2CommonOrdinal10911
#define SkillsUnitTestGuardE_u3tRaw D2CommonOrdinal10912
#define SkillsUnitTestGuardB_2y6Raw D2CommonOrdinal10913
#define SkillsUnitTestGuardC_515Raw D2CommonOrdinal10914
#define SkillsGetItemSkillValueAny_msiRaw D2CommonOrdinal10915
#define SkillsGetItemSkillValue_0iRaw D2CommonOrdinal10916
#define SkillsAddFieldA_n5Raw D2CommonOrdinal10917
#define SkillsAddFieldB_vrqRaw D2CommonOrdinal10918
#define SkillsCalcManaPoints_44ygRaw D2CommonOrdinal10919
#define SkillsCalcCountPercent_olq7Raw D2CommonOrdinal10920
#define SkillsGetBonusByKey_y6qRaw D2CommonOrdinal10921
#define SkillsSetSkillBonus_l7Raw D2CommonOrdinal10922
#define SkillsAdjustBonusByKey_okuRaw D2CommonOrdinal10923
#define SkillsGetDifficultyTableEntry_h1Raw D2CommonOrdinal10924
#define SkillsCalcCurveValue_j40Raw D2CommonOrdinal10925
#define SkillsCalcCurveParamOne_9vnRaw D2CommonOrdinal10926
#define SkillsCalcCurveParamThree_uo0pRaw D2CommonOrdinal10927
#define SkillsCalcCurveParamFive_4fRaw D2CommonOrdinal10928
#define SkillsGetFieldPastTarget_pkRaw D2CommonOrdinal10929
#define SkillsAddListRange_6bsRaw D2CommonOrdinal10930
#define SkillsGetRangedAttackCost_4mmRaw D2CommonOrdinal10931
#define SkillsTestIdFlag_3xjvRaw D2CommonOrdinal10932
#define MonsterRegionGetMissileField_doRaw D2CommonOrdinal10933
#define MonsterRegionLookupTableA_ev82Raw D2CommonOrdinal10935
#define MonsterRegionLookupTableB_fkx1Raw D2CommonOrdinal10936
#define MonsterRegionLookupTableC_36pRaw D2CommonOrdinal10937
#define MonsterRegionGetOffsetPair_76Raw D2CommonOrdinal10938
#define MonsterUnitGetTypeLocalIndex_82Raw D2CommonOrdinal10939
#define MonsterRegionUnitIsDemon_tgsRaw D2CommonOrdinal10941
#define MonsterRegionUnitIsUndead_0d2Raw D2CommonOrdinal10942
#define MonsterRegionUnitIsBoss_b1mRaw D2CommonOrdinal10943
#define MonsterGetSpecialPosition_66hRaw D2CommonOrdinal10944
#define MonsterResolvePopulationIndex_qpkRaw D2CommonOrdinal10946
#define MonsterUnitTestFieldC_zRaw D2CommonOrdinal10947
#define MonsterUnitTestBoss_s0Raw D2CommonOrdinal10948
#define MonsterRandGetComponentTableByte_h4xRaw D2CommonOrdinal10949
#define MonsterRandGetComponentCode_n9Raw D2CommonOrdinal10950
#define MonsterRandGetClassComponentCode_69hRaw D2CommonOrdinal10951
#define MonsterRandRollVariations_xcRaw D2CommonOrdinal10952
#define MonsterRegionCreatePopulation_6r0Raw D2CommonOrdinal10953
#define MonsterRegionFreeLevelPopulation_qhfRaw D2CommonOrdinal10954
#define MonsterRegionArrayGetDword_0zhRaw D2CommonOrdinal10955
#define MonsterRegionFindOrAddSlot_0gvRaw D2CommonOrdinal10956
#define MonsterKillsLogSetFlags_n8Raw D2CommonOrdinal10957
#define MonsterKillsLogIncrement_b9Raw D2CommonOrdinal10958
#define MonsterKillsLogGetCount_0m6Raw D2CommonOrdinal10959
#define MonsterKillsLogTestFlags_413udRaw D2CommonOrdinal10960
#define MonsterKillsLogClearRecord_kd9Raw D2CommonOrdinal10961
#define MonsterKillsLogRollRecord_xzdRaw D2CommonOrdinal10962
#define MonsterKillsLogGetString_0p2Raw D2CommonOrdinal10963
#define MonsterKillsLogClassify_zdhRaw D2CommonOrdinal10964
#define UnitFindsTestUnitNearRoom_1qoRaw D2CommonOrdinal10965
#define UnitFindsFindNearestUnit_m6nRaw D2CommonOrdinal10966
#define FieldTblsLoad_a8iRaw D2CommonOrdinal10967
#define FieldTblsFree_w6Raw D2CommonOrdinal10968
#define FieldTblsGetCenter_6e6Raw D2CommonOrdinal10969
#define FieldTblsGetWidth_5e00jRaw D2CommonOrdinal10970
#define FieldTblsGetHeight_a6vs1Raw D2CommonOrdinal10971
#define FieldTblsAllocPair_q08iRaw D2CommonOrdinal10972
#define FieldTblsFreePair_01v0Raw D2CommonOrdinal10973
#define FieldTblsSetPair_2oo6Raw D2CommonOrdinal10974
#define FieldTblsGetAt_u1Raw D2CommonOrdinal10975
#define FieldTblsStep_hRaw D2CommonOrdinal10976
#define FieldTblsFindCandidate_kfwRaw D2CommonOrdinal10977
#define LoggingWrite_eeoRaw D2CommonOrdinal10978
#define LoggingWriteGameRecord_cRaw D2CommonOrdinal10979
#define LoggingToggle_cdpRaw D2CommonOrdinal10980
#define LoggingSetMode_6ld7Raw D2CommonOrdinal10981
#define ProfZoneAccumulate_nlhRaw D2CommonOrdinal10982
#define ProfDump_czmeRaw D2CommonOrdinal10983
#define ProfDumpAndReset_tzoRaw D2CommonOrdinal10984
#define StepTestGridBit_u70Raw D2CommonOrdinal10985
#define QuestRecordSetBit_r4Raw D2CommonOrdinal10986
#define QuestRecordClearBit_dlgRaw D2CommonOrdinal10987
#define QuestRecordClearMidBits_t1pRaw D2CommonOrdinal10988
#define QuestRecordNew_12Raw D2CommonOrdinal10989
#define QuestRecordFree_hwyRaw D2CommonOrdinal10990
#define QuestRecordCopyAndSweep_g9Raw D2CommonOrdinal10991
#define QuestRecordCopyOut_2a0Raw D2CommonOrdinal10992
#define MissileCreateMissileData_bg0Raw D2CommonOrdinal10993
#define MissileFreeMissileData_bgkRaw D2CommonOrdinal10994
#define MissileSetLevel_0uwRaw D2CommonOrdinal10995
#define MissileGetLevel_a07Raw D2CommonOrdinal10996
#define MissileSetRange_5bxRaw D2CommonOrdinal10997
#define MissileGetRange_l40Raw D2CommonOrdinal10998
#define MissileSetRangeLeft_3iRaw D2CommonOrdinal10999
#define MissileGetRangeLeft_8kRaw D2CommonOrdinal11000
#define MissileCalcRangeUsed_qy7Raw D2CommonOrdinal11001
#define MissileSetIndexedByte_7q3Raw D2CommonOrdinal11002
#define MissileGetIndexedByte_gf1Raw D2CommonOrdinal11003
#define MissileGetClassId_1x7Raw D2CommonOrdinal11004
#define MissileSetLastCollideUnit_k9jRaw D2CommonOrdinal11005
#define MissileTestLastCollideUnit_pe7Raw D2CommonOrdinal11006
#define MissileSetSpawnClass_svtRaw D2CommonOrdinal11007
#define MissileGetSpawnClass_3gdRaw D2CommonOrdinal11008
#define MissileSetSpawnRadius_6sRaw D2CommonOrdinal11009
#define MissileGetSpawnRadius_cvgRaw D2CommonOrdinal11010
#define MissileGetHitClass_k1Raw D2CommonOrdinal11011
#define MissileSetActivateAt_zwRaw D2CommonOrdinal11012
#define MissileGetActivateAt_xrRaw D2CommonOrdinal11013
#define MissileGetAnimRate_c5pRaw D2CommonOrdinal11014
#define MissileSetAnimRate_uhRaw D2CommonOrdinal11015
#define MissileSetScratchFirst_4sRaw D2CommonOrdinal11016
#define MissileGetScratchFirst_qyzRaw D2CommonOrdinal11017
#define MissileSetScratchSecond_hj5Raw D2CommonOrdinal11018
#define MissileGetScratchSecond_qruRaw D2CommonOrdinal11019
#define MissileSetStoredUnit_nc1Raw D2CommonOrdinal11020
#define MissileGetStoredUnit_42iRaw D2CommonOrdinal11021
#define WaypointTestField_a6hRaw D2CommonOrdinal11022
#define WaypointSetField_huRaw D2CommonOrdinal11023
#define WaypointNewHistory_s4lRaw D2CommonOrdinal11024
#define WaypointFreeHistory_qa9Raw D2CommonOrdinal11025
#define WaypointCopyAndResetHistory_15Raw D2CommonOrdinal11026
#define WaypointExportHistory_6h7Raw D2CommonOrdinal11027
#define WaypointGetLevelIndex_1zRaw D2CommonOrdinal11028
#define WaypointFindLevelByIndex_3Raw D2CommonOrdinal11029
#define GuildNothing_urwRaw D2CommonOrdinal11030
#define GuildsDataNew_7xRaw D2CommonOrdinal11031
#define GuildsDataFree_sRaw D2CommonOrdinal11032
#define GuildsReceiveSave_h8Raw D2CommonOrdinal11033
#define GuildsReceiveRoster_clwRaw D2CommonOrdinal11034
#define GuildsWriteSave_n8oRaw D2CommonOrdinal11035
#define GuildsWriteRoster_9q2Raw D2CommonOrdinal11036
#define GuildsGetActive_0Raw D2CommonOrdinal11037
#define GuildGetTag_0bhRaw D2CommonOrdinal11038
#define GuildGetName_0qtRaw D2CommonOrdinal11039
#define GuildGetWebLink_0j1Raw D2CommonOrdinal11040
#define GuildSetWebLink_198Raw D2CommonOrdinal11041
#define GuildGetCharter_37zRaw D2CommonOrdinal11042
#define GuildSetCharter_15xRaw D2CommonOrdinal11043
#define GuildsGetMembers_neRaw D2CommonOrdinal11044
#define GuildGetEmblem_afRaw D2CommonOrdinal11045
#define GuildSetEmblem_9h3Raw D2CommonOrdinal11046
#define GuildsGetByteAfterEmblem_x9sRaw D2CommonOrdinal11047
#define GuildGetFlags_0fgRaw D2CommonOrdinal11048
#define GuildsGetCounterB_jxuRaw D2CommonOrdinal11049
#define GuildsSetCounterB_kzRaw D2CommonOrdinal11050
#define GuildsDonateGold_11Raw D2CommonOrdinal11051
#define GuildsGetNextRankThreshold_hdhRaw D2CommonOrdinal11052
#define GuildsGetCounterA_uioRaw D2CommonOrdinal11053
#define GuildsSetCounterA_l1Raw D2CommonOrdinal11054
#define GuildsAddCounterA_swRaw D2CommonOrdinal11055
#define GuildsSubtractCounterA_eupRaw D2CommonOrdinal11056
#define GuildsGetVaultInventory_gwmRaw D2CommonOrdinal11057
#define GuildsSetVaultUnitId_w7jRaw D2CommonOrdinal11058
#define GuildsGetVaultUnitId_79rRaw D2CommonOrdinal11059
#define GuildsGetVaultItemData_wkRaw D2CommonOrdinal11060
#define GuildsGetTrophyCaseInventory_2tRaw D2CommonOrdinal11061
#define GuildsSetTrophyCaseUnitId_uwkRaw D2CommonOrdinal11062
#define GuildsGetTrophyCaseUnitId_g3eRaw D2CommonOrdinal11063
#define GuildsGetTrophyCaseItemData_r1xRaw D2CommonOrdinal11064
#define GuildsSetMessageBoardUnitId_arRaw D2CommonOrdinal11065
#define GuildsGetMessageBoardUnitId_m8Raw D2CommonOrdinal11066
#define GuildsPostAppend_r6hRaw D2CommonOrdinal11067
#define GuildsPostRead_30Raw D2CommonOrdinal11068
#define GuildsCopyPostBuffer_40Raw D2CommonOrdinal11069
#define GuildsPostReceive_sufRaw D2CommonOrdinal11070
#define GuildsListGetNext_jzRaw D2CommonOrdinal11071
#define GuildsListFindByName_ba8Raw D2CommonOrdinal11072
#define GuildsMemberSnapshot_c3wRaw D2CommonOrdinal11073
#define GuildsListNodeSetFromRecord_zmnRaw D2CommonOrdinal11074
#define GuildsGetMemberClass_2fnRaw D2CommonOrdinal11075
#define GuildsGetMemberRank_huRaw D2CommonOrdinal11076
#define GuildsSetMemberRank_16Raw D2CommonOrdinal11077
#define GuildsListRemoveByName_g11Raw D2CommonOrdinal11078
#define GuildsUnpackField_75edRaw D2CommonOrdinal11079
#define GuildsGetRank_0pRaw D2CommonOrdinal11080
#define GuildsGetRankLevelId_plRaw D2CommonOrdinal11081
#define GuildSetChanged_1foRaw D2CommonOrdinal11082
#define GuildGetChanged_14fRaw D2CommonOrdinal11083
#define GuildsSetAllChanged_biRaw D2CommonOrdinal11084
#define GuildsGetEmblemChanged_3dRaw D2CommonOrdinal11085
#define ItemSavePackList_gyRaw D2CommonOrdinal11086
#define ItemSaveUnpack_3vdRaw D2CommonOrdinal11087
#define MissileNothingFirst_boRaw D2CommonOrdinal11088
#define MissileNothingSecond_clxg9Raw D2CommonOrdinal11089
#define UnitFindsNothingFirst_015Raw D2CommonOrdinal11090
#define UnitFindsNothingSecond_b8cRaw D2CommonOrdinal11091
#define PresetTagTableCountRow_ctlRaw D2CommonOrdinal11092
#define PresetTagTableGetCell_br2ncRaw D2CommonOrdinal11093
#define PresetMonsterRemapCountRow_3lmxRaw D2CommonOrdinal11094
#define PresetMonsterRemapGetCell_yz2Raw D2CommonOrdinal11095
#define LvlTblsTestLevelTypeAct_xphRaw D2CommonOrdinal11096
#define LvlTblsGetLevelTypeFile_039Raw D2CommonOrdinal11097
#define DataTblsGetDifficultyLevel_u0nRaw D2CommonOrdinal11098
#define PathGetCollisionTestMask_sgRaw D2CommonOrdinal11099
#define ITEMSTestUbercodeUnsetNoCheck_101duRaw D2CommonOrdinal11100
#define ITEMSTestUbercodeUnset_wgeRaw D2CommonOrdinal11101
#define INVENTORYTestHasDeltaKey_77Raw D2CommonOrdinal11102
#define PathRestoreCollisionMask_gveRaw D2CommonOrdinal11103
#define ItemSaveGet_cfyRaw D2CommonOrdinal11104
#define INVENTORYSoftReset_zoRaw D2CommonOrdinal11105

#endif
