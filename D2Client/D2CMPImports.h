#ifndef MATCHC_D2CMP_IMPORTS_WRAPPERS_H
#define MATCHC_D2CMP_IMPORTS_WRAPPERS_H

#include "D2CMP.imports.h"

#ifndef D2CMPPaletteCreateTables
#define D2CMPPaletteCreateTables(pPal) \
	((BYTE *)D2CMPOrdinal10000((DWORD)(pPal)))
#endif

#ifndef D2CMPPaletteCreateBlendTable
#define D2CMPPaletteCreateBlendTable(dwPalette, pdwSize) \
	D2CMPOrdinal10001((DWORD)(dwPalette), (DWORD)(pdwSize))
#endif

#ifndef D2CMPPaletteFreeTable
#define D2CMPPaletteFreeTable(pTable) \
	D2CMPOrdinal10002((DWORD)(pTable))
#endif

#ifndef D2CMPPaletteCreateAddTable
#define D2CMPPaletteCreateAddTable(pbPalette, dwUnused) \
	D2CMPOrdinal10003((DWORD)(pbPalette), (DWORD)(dwUnused))
#endif

#ifndef D2CMPPaletteFindNearest
#define D2CMPPaletteFindNearest(pbPalette, dwEntries, nColor0, nColor1, nColor2)                  \
	D2CMPOrdinal10004((DWORD)(pbPalette), (DWORD)(dwEntries), (DWORD)(nColor0), (DWORD)(nColor1), \
		(DWORD)(nColor2))
#endif

#ifndef D2CMPPaletteFindFarthest
#define D2CMPPaletteFindFarthest(pbPalette, dwEntries, nColor0, nColor1, nColor2)                 \
	D2CMPOrdinal10005((DWORD)(pbPalette), (DWORD)(dwEntries), (DWORD)(nColor0), (DWORD)(nColor1), \
		(DWORD)(nColor2))
#endif

#ifndef D2CMPPaletteLoad
#define D2CMPPaletteLoad(pszPalette, PaletteStartEntry, PaletteEndEntry) \
	((BOOL)D2CMPOrdinal10006((DWORD)(pszPalette), (DWORD)(PaletteStartEntry), (DWORD)(PaletteEndEntry)))
#endif

#ifndef D2CMPPaletteMatchColor
#define D2CMPPaletteMatchColor(bColor2, bColor1, bColor0) \
	D2CMPOrdinal10007((DWORD)(bColor2), (DWORD)(bColor1), (DWORD)(bColor0))
#endif

#ifndef D2CMPPaletteQuantize
#define D2CMPPaletteQuantize(pbRgb, pbOut, dwCount, a4) \
	D2CMPOrdinal10008((DWORD)(pbRgb), (DWORD)(pbOut), (DWORD)(dwCount), (DWORD)(a4))
#endif

#ifndef D2CMPPaletteSetKeyColor
#define D2CMPPaletteSetKeyColor(dwColor) \
	D2CMPOrdinal10009((DWORD)(dwColor))
#endif

#ifndef D2CMPPaletteSetMatchKeyColor
#define D2CMPPaletteSetMatchKeyColor(fMatch) \
	D2CMPOrdinal10010((DWORD)(fMatch))
#endif

#ifndef D2CMPPaletteSetDarkToBlack
#define D2CMPPaletteSetDarkToBlack(fDark) \
	D2CMPOrdinal10011((DWORD)(fDark))
#endif

#ifndef D2CMPPaletteSetUsable
#define D2CMPPaletteSetUsable(pbUsable) \
	D2CMPOrdinal10012((DWORD)(pbUsable))
#endif

#ifndef D2CMPCelListCreate
#define D2CMPCelListCreate(format, dwNumDirections, pdwKeyColor, f24Bit) \
	D2CMPOrdinal10013((DWORD)(format), (DWORD)(dwNumDirections), (DWORD)(pdwKeyColor), (DWORD)(f24Bit))
#endif

#ifndef D2CMPCelListFree
#define D2CMPCelListFree(dwHandle) \
	D2CMPOrdinal10014((DWORD)(dwHandle))
#endif

#ifndef D2CMPCelListAddImage
#define D2CMPCelListAddImage(dwHandle, pbImage, dwImageByteStride, dwPixelHeight, dwPixelWidth, dwOffsetX, \
	dwOffsetY, dwValue)                                                                                    \
	D2CMPOrdinal10015((DWORD)(dwHandle), (DWORD)(pbImage), (DWORD)(dwImageByteStride),                     \
		(DWORD)(dwPixelHeight), (DWORD)(dwPixelWidth), (DWORD)(dwOffsetX), (DWORD)(dwOffsetY),             \
		(DWORD)(dwValue))
#endif

#ifndef D2CMPCelListBuild
#define D2CMPCelListBuild(dwHandle, ppFile) \
	D2CMPOrdinal10016((DWORD)(dwHandle), (DWORD)(ppFile))
#endif

#ifndef D2CMPCelGetNormalDirection
#define D2CMPCelGetNormalDirection(nNormalDirection, nNumberOfDirections) \
	D2CMPOrdinal10017((DWORD)(nNormalDirection), (DWORD)(nNumberOfDirections))
#endif

#ifndef D2CMPCelGetGameDirection
#define D2CMPCelGetGameDirection(nGameDirection, nLevelOfRotation) \
	D2CMPOrdinal10018((DWORD)(nGameDirection), (DWORD)(nLevelOfRotation))
#endif

#ifndef D2CMPCelConvertDirection
#define D2CMPCelConvertDirection(nDirection, nStartDirs, nEndDirs, fAlternate)           \
	((int)D2CMPOrdinal10019((DWORD)(nDirection), (DWORD)(nStartDirs), (DWORD)(nEndDirs), \
		(DWORD)(fAlternate)))
#endif

#ifndef D2CMPCelGetDirectionConversion
#define D2CMPCelGetDirectionConversion(nFrom, nTo) \
	((int)D2CMPOrdinal10020((DWORD)(nFrom), (DWORD)(nTo)))
#endif

#ifndef D2CMPCelGetRoundedGameDirection
#define D2CMPCelGetRoundedGameDirection(nGameDirection, nLevelOfRotation) \
	D2CMPOrdinal10021((DWORD)(nGameDirection), (DWORD)(nLevelOfRotation))
#endif

#ifndef D2CMPCelGetDirectionIndex
#define D2CMPCelGetDirectionIndex(nGameDirection, nLevelOfRotation) \
	D2CMPOrdinal10022((DWORD)(nGameDirection), (DWORD)(nLevelOfRotation))
#endif

#ifndef D2CMPCelFileSerialize
#define D2CMPCelFileSerialize(pFile, ppSerializedFile, pdwSize) \
	((BOOL)D2CMPOrdinal10023((DWORD)(pFile), (DWORD)(ppSerializedFile), (DWORD)(pdwSize)))
#endif

#ifndef D2CMPCelFileLoadSerialized
#define D2CMPCelFileLoadSerialized(pFile, ppFile, dwUnused3, dwUnused4, nSpecVersion, dwUnused6) \
	D2CMPOrdinal10024((DWORD)(pFile), (DWORD)(ppFile), (DWORD)(dwUnused3), (DWORD)(dwUnused4),   \
		(DWORD)(nSpecVersion), (DWORD)(dwUnused6))
#endif

#ifndef D2CMPCelFileConvert24Bit
#define D2CMPCelFileConvert24Bit(pFile, ppFile, a3, dwKeyColor) \
	((BOOL)D2CMPOrdinal10025((DWORD)(pFile), (DWORD)(ppFile), (DWORD)(a3), (DWORD)(dwKeyColor)))
#endif

#ifndef D2CMPCelFileForEachPixel
#define D2CMPCelFileForEachPixel(pFile, a2) \
	D2CMPOrdinal10026((DWORD)(pFile), (DWORD)(a2))
#endif

#ifndef D2CMPCelFileFree
#define D2CMPCelFileFree(pCelFile) \
	D2CMPOrdinal10027((DWORD)(pCelFile))
#endif

#ifndef D2CMPCelFileFreeSerialized
#define D2CMPCelFileFreeSerialized(pSerializedFile) \
	D2CMPOrdinal10028((DWORD)(pSerializedFile))
#endif

#ifndef D2CMPCelFileCheckHandle
#define D2CMPCelFileCheckHandle(hFile, dwUnused) \
	((void *)D2CMPOrdinal10029((DWORD)(hFile), (DWORD)(dwUnused)))
#endif

#ifndef D2CMPCelFileConvertVersion
#define D2CMPCelFileConvertVersion(pOldFile, ppFile, pdwSize) \
	D2CMPOrdinal10030((DWORD)(pOldFile), (DWORD)(ppFile), (DWORD)(pdwSize))
#endif

#ifndef D2CMPCelFileRemapColors
#define D2CMPCelFileRemapColors(pCelFile, pbMap) \
	D2CMPOrdinal10031((DWORD)(pCelFile), (DWORD)(pbMap))
#endif

#ifndef D2CMPCelFileFreeHardware
#define D2CMPCelFileFreeHardware(ptFile) \
	((BOOL)D2CMPOrdinal10032((DWORD)(ptFile)))
#endif

#ifndef D2CMPCelContextDraw
#define D2CMPCelContextDraw(pCelContext, nX, nY, nClipLeft, nClipRight, pDestSurface, nSurfaceHeight, \
	dwStride, pbColorMap, pbBlend, pbPreMap)                                                          \
	D2CMPOrdinal10033((DWORD)(pCelContext), (DWORD)(nX), (DWORD)(nY), (DWORD)(nClipLeft),             \
		(DWORD)(nClipRight), (DWORD)(pDestSurface), (DWORD)(nSurfaceHeight), (DWORD)(dwStride),       \
		(DWORD)(pbColorMap), (DWORD)(pbBlend), (DWORD)(pbPreMap))
#endif

#ifndef D2CMPCelContextDrawRows
#define D2CMPCelContextDrawRows(pCelContext, nX, nY, nClipLeft, nClipRight, pDestSurface, nSurfaceHeight, \
	dwStride, pbColorMap, pbBlend, nFromBottom, nRows, pbPreMap)                                          \
	D2CMPOrdinal10034((DWORD)(pCelContext), (DWORD)(nX), (DWORD)(nY), (DWORD)(nClipLeft),                 \
		(DWORD)(nClipRight), (DWORD)(pDestSurface), (DWORD)(nSurfaceHeight), (DWORD)(dwStride),           \
		(DWORD)(pbColorMap), (DWORD)(pbBlend), (DWORD)(nFromBottom), (DWORD)(nRows), (DWORD)(pbPreMap))
#endif

#ifndef D2CMPCelContextDrawShadow
#define D2CMPCelContextDrawShadow(pCelContext, nX, nY, nClipLeft, nClipRight, pDestSurface, nSurfaceHeight, \
	dwStride, pbTable, dwColor)                                                                             \
	D2CMPOrdinal10035((DWORD)(pCelContext), (DWORD)(nX), (DWORD)(nY), (DWORD)(nClipLeft),                   \
		(DWORD)(nClipRight), (DWORD)(pDestSurface), (DWORD)(nSurfaceHeight), (DWORD)(dwStride),             \
		(DWORD)(pbTable), (DWORD)(dwColor))
#endif

#ifndef D2CMPCelContextGetCel
#define D2CMPCelContextGetCel(pCelContext) \
	((void *)D2CMPOrdinal10036((DWORD)(pCelContext)))
#endif

#ifndef D2CMPCelGetWidth
#define D2CMPCelGetWidth(pCel) \
	D2CMPOrdinal10037((DWORD)(pCel))
#endif

#ifndef D2CMPCelGetHeight
#define D2CMPCelGetHeight(pCel) \
	D2CMPOrdinal10038((DWORD)(pCel))
#endif

#ifndef D2CMPCelGetOffsetX
#define D2CMPCelGetOffsetX(pCel) \
	((int)D2CMPOrdinal10039((DWORD)(pCel)))
#endif

#ifndef D2CMPCelGetOffsetY
#define D2CMPCelGetOffsetY(pCel) \
	((int)D2CMPOrdinal10040((DWORD)(pCel)))
#endif

#ifndef D2CMPCelGetData
#define D2CMPCelGetData(ptCel) \
	((BYTE *)D2CMPOrdinal10041((DWORD)(ptCel)))
#endif

#ifndef D2CMPCelFileCopy24Bit
#define D2CMPCelFileCopy24Bit(pCelFile, nDirection, nFrame, pbDest) \
	((BOOL)D2CMPOrdinal10042((DWORD)(pCelFile), (DWORD)(nDirection), (DWORD)(nFrame), (DWORD)(pbDest)))
#endif

#ifndef D2CMPCelGetSlot
#define D2CMPCelGetSlot(ptCel) \
	((void *)D2CMPOrdinal10043((DWORD)(ptCel)))
#endif

#ifndef D2CMPCelSetHardwareFree
#define D2CMPCelSetHardwareFree(pfnFree) \
	D2CMPOrdinal10044((DWORD)(pfnFree))
#endif

#ifndef D2CMPCelGetHardwareFree
#define D2CMPCelGetHardwareFree() \
	D2CMPOrdinal10045()
#endif

#ifndef D2CMPCelFileGetNumFrames
#define D2CMPCelFileGetNumFrames(pFile) \
	D2CMPOrdinal10046((DWORD)(pFile))
#endif

#ifndef D2CMPCelFileGetNumDirections
#define D2CMPCelFileGetNumDirections(pFile) \
	D2CMPOrdinal10047((DWORD)(pFile))
#endif

#ifndef D2CMPFastCmpWarp
#define D2CMPFastCmpWarp(pbSurface, nPitch) \
	D2CMPOrdinal10048((DWORD)(pbSurface), (DWORD)(nPitch))
#endif

#ifndef D2CMPFastCmpToggleDecode
#define D2CMPFastCmpToggleDecode() \
	D2CMPOrdinal10049()
#endif

#ifndef D2CMPSpriteCacheMakeFileName
#define D2CMPSpriteCacheMakeFileName(pszFileName, fDcc, pszFormat, pArgs) \
	D2CMPOrdinal10050((DWORD)(pszFileName), (DWORD)(fDcc), (DWORD)(pszFormat), (DWORD)(pArgs))
#endif

#ifndef D2CMPSpriteCacheGetExtension
#define D2CMPSpriteCacheGetExtension(fDcc) \
	((const char *)D2CMPOrdinal10051((DWORD)(fDcc)))
#endif

#ifndef D2CMPSpriteCacheInit
#define D2CMPSpriteCacheInit(pPool, dwGfxMax, dwCelDataMax, dwMemory) \
	D2CMPOrdinal10052((DWORD)(pPool), (DWORD)(dwGfxMax), (DWORD)(dwCelDataMax), (DWORD)(dwMemory))
#endif

#ifndef D2CMPSpriteCacheShutdown
#define D2CMPSpriteCacheShutdown(fFree) \
	D2CMPOrdinal10053((DWORD)(fFree))
#endif

#ifndef D2CMPSpriteCacheLoadSettings
#define D2CMPSpriteCacheLoadSettings(fAllow) \
	D2CMPOrdinal10054((DWORD)(fAllow))
#endif

#ifndef D2CMPSpriteCacheGetContextCel
#define D2CMPSpriteCacheGetContextCel(ptCelContext, fPoll, fAsyncAhead) \
	((BOOL)D2CMPOrdinal10055((DWORD)(ptCelContext), (DWORD)(fPoll), (DWORD)(fAsyncAhead)))
#endif

#ifndef D2CMPSpriteCacheLoadContext
#define D2CMPSpriteCacheLoadContext(ptCelContext) \
	((BOOL)D2CMPOrdinal10056((DWORD)(ptCelContext)))
#endif

#ifndef D2CMPSpriteCacheCountLoading
#define D2CMPSpriteCacheCountLoading() \
	((int)D2CMPOrdinal10057())
#endif

#ifndef D2CMPSpriteCacheIsLoading
#define D2CMPSpriteCacheIsLoading(dwValue0, dwMode, dwClass) \
	((BOOL)D2CMPOrdinal10058((DWORD)(dwValue0), (DWORD)(dwMode), (DWORD)(dwClass)))
#endif

#ifndef D2CMPSpriteCacheGetAllocated
#define D2CMPSpriteCacheGetAllocated() \
	D2CMPOrdinal10060()
#endif

#ifndef D2CMPSpriteCacheGetMax
#define D2CMPSpriteCacheGetMax() \
	D2CMPOrdinal10061()
#endif

#ifndef D2CMPSpriteCacheGetCelDataAllocated
#define D2CMPSpriteCacheGetCelDataAllocated() \
	D2CMPOrdinal10063()
#endif

#ifndef D2CMPSpriteCacheGetCelDataMax
#define D2CMPSpriteCacheGetCelDataMax() \
	D2CMPOrdinal10064()
#endif

#ifndef D2CMPTileListCreate
#define D2CMPTileListCreate(dwFirst, dwSecond) \
	((void *)D2CMPOrdinal10065((DWORD)(dwFirst), (DWORD)(dwSecond)))
#endif

#ifndef D2CMPTileListFree
#define D2CMPTileListFree(ptList) \
	D2CMPOrdinal10066((DWORD)(ptList))
#endif

#ifndef D2CMPTileListAddTile
#define D2CMPTileListAddTile(ptList, wValue16, wValue14, dwValue24, dwValue28, dwValue2C, dwValue30,      \
	dwValue10, pbValue38)                                                                                 \
	((void *)D2CMPOrdinal10067((DWORD)(ptList), (DWORD)(wValue16), (DWORD)(wValue14), (DWORD)(dwValue24), \
		(DWORD)(dwValue28), (DWORD)(dwValue2C), (DWORD)(dwValue30), (DWORD)(dwValue10), (DWORD)(pbValue38)))
#endif

#ifndef D2CMPTileListTileAddBlock
#define D2CMPTileListTileAddBlock(hTileAdd, ptImage, nPitch, nOffsetX, nOffsetY)               \
	D2CMPOrdinal10068((DWORD)(hTileAdd), (DWORD)(ptImage), (DWORD)(nPitch), (DWORD)(nOffsetX), \
		(DWORD)(nOffsetY))
#endif

#ifndef D2CMPTileListTileCut
#define D2CMPTileListTileCut(ptTileAdd, ptImage) \
	D2CMPOrdinal10069((DWORD)(ptTileAdd), (DWORD)(ptImage))
#endif

#ifndef D2CMPTileListCreateProject
#define D2CMPTileListCreateProject(ptTileList, pptProject) \
	D2CMPOrdinal10070((DWORD)(ptTileList), (DWORD)(pptProject))
#endif

#ifndef D2CMPTileProjectSerialize
#define D2CMPTileProjectSerialize(ptProject, ptptData, ptnSize) \
	D2CMPOrdinal10071((DWORD)(ptProject), (DWORD)(ptptData), (DWORD)(ptnSize))
#endif

#ifndef D2CMPTileProjectLoad
#define D2CMPTileProjectLoad(ptProject, pptProject, pszName)                            \
	((void(__stdcall *)(void *, void *, void *))D2CMPOrdinal10072)((void *)(ptProject), \
		(void *)(pptProject), (void *)(pszName))
#endif

#ifndef D2CMPTileProjectFree
#define D2CMPTileProjectFree(ptProject, bKeep) \
	((void(__stdcall *)(void *, DWORD))D2CMPOrdinal10073)((void *)(ptProject), (DWORD)(bKeep))
#endif

#ifndef D2CMPTileProjectForEachPixel
#define D2CMPTileProjectForEachPixel(ptProject, a2) \
	D2CMPOrdinal10074((DWORD)(ptProject), (DWORD)(a2))
#endif

#ifndef D2CMPTileProjectConvert24Bit
#define D2CMPTileProjectConvert24Bit(ptProject24, pptProject8, a3) \
	D2CMPOrdinal10075((DWORD)(ptProject24), (DWORD)(pptProject8), (DWORD)(a3))
#endif

#ifndef D2CMPTileLibrarySetHardwareFree
#define D2CMPTileLibrarySetHardwareFree(pfnFree) \
	D2CMPOrdinal10076((DWORD)(pfnFree))
#endif

#ifndef D2CMPTileGetBaseTile
#define D2CMPTileGetBaseTile(hTile) \
	D2CMPOrdinal10077((DWORD)(hTile))
#endif

#ifndef D2CMPTileGetStyle
#define D2CMPTileGetStyle(hTile) \
	D2CMPOrdinal10078((DWORD)(hTile))
#endif

#ifndef D2CMPTileGetFlags
#define D2CMPTileGetFlags(hTile) \
	D2CMPOrdinal10079((DWORD)(hTile))
#endif

#ifndef D2CMPTileGetWidth
#define D2CMPTileGetWidth(hTile) \
	D2CMPOrdinal10080((DWORD)(hTile))
#endif

#ifndef D2CMPTileGetRarity
#define D2CMPTileGetRarity(hTile) \
	D2CMPOrdinal10081((DWORD)(hTile))
#endif

#ifndef D2CMPTileGetSequence
#define D2CMPTileGetSequence(hTile) \
	D2CMPOrdinal10082((DWORD)(hTile))
#endif

#ifndef D2CMPTileGetFirstDword
#define D2CMPTileGetFirstDword(hTile) \
	D2CMPOrdinal10083((DWORD)(hTile))
#endif

#ifndef D2CMPTileGetHeight
#define D2CMPTileGetHeight(hTile) \
	D2CMPOrdinal10084((DWORD)(hTile))
#endif

#ifndef D2CMPTileGetCollisionMask
#define D2CMPTileGetCollisionMask(hTile) \
	((BYTE *)D2CMPOrdinal10085((DWORD)(hTile)))
#endif

#ifndef D2CMPTileGetFifthDword
#define D2CMPTileGetFifthDword(hTile) \
	D2CMPOrdinal10086((DWORD)(hTile))
#endif

#ifndef D2CMPTileLibraryAddProject
#define D2CMPTileLibraryAddProject(ptTileLibrary, szName) \
	D2CMPOrdinal10087((DWORD)(ptTileLibrary), (DWORD)(szName))
#endif

#ifndef D2CMPTileLibraryFindTiles
#define D2CMPTileLibraryFindTiles(ptTileLibrary, dwValue1, dwValue2, dwValue3, pptTiles, nMax)   \
	((int)((DWORD(__stdcall *)(void *, DWORD, DWORD, DWORD, void *,                              \
		DWORD))D2CMPOrdinal10088)((void *)(ptTileLibrary), (DWORD)(dwValue1), (DWORD)(dwValue2), \
		(DWORD)(dwValue3), (void *)(pptTiles), (DWORD)(nMax)))
#endif

#ifndef D2CMPTileCacheInit
#define D2CMPTileCacheInit(pPool, dwSize) \
	D2CMPOrdinal10089((DWORD)(pPool), (DWORD)(dwSize))
#endif

#ifndef D2CMPTileCacheShutdown
#define D2CMPTileCacheShutdown(bFree) \
	D2CMPOrdinal10090((DWORD)(bFree))
#endif

#ifndef D2CMPTileCacheLoadTile
#define D2CMPTileCacheLoadTile(ptTile, dwUnused) \
	((BOOL)D2CMPOrdinal10091((DWORD)(ptTile), (DWORD)(dwUnused)))
#endif

#ifndef D2CMPTileCacheGetStats
#define D2CMPTileCacheGetStats(pdwSize, pdwAllocs, pdwUses, pdwPercent) \
	D2CMPOrdinal10092((DWORD)(pdwSize), (DWORD)(pdwAllocs), (DWORD)(pdwUses), (DWORD)(pdwPercent))
#endif

#ifndef D2CMPTileCacheResetStats
#define D2CMPTileCacheResetStats() \
	D2CMPOrdinal10093()
#endif

#ifndef D2CMPTileProjectsFreeAll
#define D2CMPTileProjectsFreeAll() \
	D2CMPOrdinal10094()
#endif

#ifndef D2CMPTileProjectsGet
#define D2CMPTileProjectsGet(pptHash, szName) \
	D2CMPOrdinal10095((DWORD)(pptHash), (DWORD)(szName))
#endif

#ifndef D2CMPPalShiftLoad
#define D2CMPPalShiftLoad() \
	D2CMPOrdinal10096()
#endif

#ifndef D2CMPPalShiftSetLevel
#define D2CMPPalShiftSetLevel(nLevel) \
	D2CMPOrdinal10097((DWORD)(nLevel))
#endif

#ifndef D2CMPPalShiftGetTransform
#define D2CMPPalShiftGetTransform(eClass, eTransform) \
	((BYTE *)D2CMPOrdinal10098((DWORD)(eClass), (DWORD)(eTransform)))
#endif

#ifndef D2CMPSpriteCacheAbandonLoads
#define D2CMPSpriteCacheAbandonLoads() \
	D2CMPOrdinal10099()
#endif

#ifndef D2CMPPaletteCreateTablesRaw
#define D2CMPPaletteCreateTablesRaw D2CMPOrdinal10000
#endif
#ifndef D2CMPPaletteCreateBlendTableRaw
#define D2CMPPaletteCreateBlendTableRaw D2CMPOrdinal10001
#endif
#ifndef D2CMPPaletteFreeTableRaw
#define D2CMPPaletteFreeTableRaw D2CMPOrdinal10002
#endif
#ifndef D2CMPPaletteCreateAddTableRaw
#define D2CMPPaletteCreateAddTableRaw D2CMPOrdinal10003
#endif
#ifndef D2CMPPaletteFindNearestRaw
#define D2CMPPaletteFindNearestRaw D2CMPOrdinal10004
#endif
#ifndef D2CMPPaletteFindFarthestRaw
#define D2CMPPaletteFindFarthestRaw D2CMPOrdinal10005
#endif
#ifndef D2CMPPaletteLoadRaw
#define D2CMPPaletteLoadRaw D2CMPOrdinal10006
#endif
#ifndef D2CMPPaletteMatchColorRaw
#define D2CMPPaletteMatchColorRaw D2CMPOrdinal10007
#endif
#ifndef D2CMPPaletteQuantizeRaw
#define D2CMPPaletteQuantizeRaw D2CMPOrdinal10008
#endif
#ifndef D2CMPPaletteSetKeyColorRaw
#define D2CMPPaletteSetKeyColorRaw D2CMPOrdinal10009
#endif
#ifndef D2CMPPaletteSetMatchKeyColorRaw
#define D2CMPPaletteSetMatchKeyColorRaw D2CMPOrdinal10010
#endif
#ifndef D2CMPPaletteSetDarkToBlackRaw
#define D2CMPPaletteSetDarkToBlackRaw D2CMPOrdinal10011
#endif
#ifndef D2CMPPaletteSetUsableRaw
#define D2CMPPaletteSetUsableRaw D2CMPOrdinal10012
#endif
#ifndef D2CMPCelListCreateRaw
#define D2CMPCelListCreateRaw D2CMPOrdinal10013
#endif
#ifndef D2CMPCelListFreeRaw
#define D2CMPCelListFreeRaw D2CMPOrdinal10014
#endif
#ifndef D2CMPCelListAddImageRaw
#define D2CMPCelListAddImageRaw D2CMPOrdinal10015
#endif
#ifndef D2CMPCelListBuildRaw
#define D2CMPCelListBuildRaw D2CMPOrdinal10016
#endif
#ifndef D2CMPCelGetNormalDirectionRaw
#define D2CMPCelGetNormalDirectionRaw D2CMPOrdinal10017
#endif
#ifndef D2CMPCelGetGameDirectionRaw
#define D2CMPCelGetGameDirectionRaw D2CMPOrdinal10018
#endif
#ifndef D2CMPCelConvertDirectionRaw
#define D2CMPCelConvertDirectionRaw D2CMPOrdinal10019
#endif
#ifndef D2CMPCelGetDirectionConversionRaw
#define D2CMPCelGetDirectionConversionRaw D2CMPOrdinal10020
#endif
#ifndef D2CMPCelGetRoundedGameDirectionRaw
#define D2CMPCelGetRoundedGameDirectionRaw D2CMPOrdinal10021
#endif
#ifndef D2CMPCelGetDirectionIndexRaw
#define D2CMPCelGetDirectionIndexRaw D2CMPOrdinal10022
#endif
#ifndef D2CMPCelFileSerializeRaw
#define D2CMPCelFileSerializeRaw D2CMPOrdinal10023
#endif
#ifndef D2CMPCelFileLoadSerializedRaw
#define D2CMPCelFileLoadSerializedRaw D2CMPOrdinal10024
#endif
#ifndef D2CMPCelFileConvert24BitRaw
#define D2CMPCelFileConvert24BitRaw D2CMPOrdinal10025
#endif
#ifndef D2CMPCelFileForEachPixelRaw
#define D2CMPCelFileForEachPixelRaw D2CMPOrdinal10026
#endif
#ifndef D2CMPCelFileFreeRaw
#define D2CMPCelFileFreeRaw D2CMPOrdinal10027
#endif
#ifndef D2CMPCelFileFreeSerializedRaw
#define D2CMPCelFileFreeSerializedRaw D2CMPOrdinal10028
#endif
#ifndef D2CMPCelFileCheckHandleRaw
#define D2CMPCelFileCheckHandleRaw D2CMPOrdinal10029
#endif
#ifndef D2CMPCelFileConvertVersionRaw
#define D2CMPCelFileConvertVersionRaw D2CMPOrdinal10030
#endif
#ifndef D2CMPCelFileRemapColorsRaw
#define D2CMPCelFileRemapColorsRaw D2CMPOrdinal10031
#endif
#ifndef D2CMPCelFileFreeHardwareRaw
#define D2CMPCelFileFreeHardwareRaw D2CMPOrdinal10032
#endif
#ifndef D2CMPCelContextDrawRaw
#define D2CMPCelContextDrawRaw D2CMPOrdinal10033
#endif
#ifndef D2CMPCelContextDrawRowsRaw
#define D2CMPCelContextDrawRowsRaw D2CMPOrdinal10034
#endif
#ifndef D2CMPCelContextDrawShadowRaw
#define D2CMPCelContextDrawShadowRaw D2CMPOrdinal10035
#endif
#ifndef D2CMPCelContextGetCelRaw
#define D2CMPCelContextGetCelRaw D2CMPOrdinal10036
#endif
#ifndef D2CMPCelGetWidthRaw
#define D2CMPCelGetWidthRaw D2CMPOrdinal10037
#endif
#ifndef D2CMPCelGetHeightRaw
#define D2CMPCelGetHeightRaw D2CMPOrdinal10038
#endif
#ifndef D2CMPCelGetOffsetXRaw
#define D2CMPCelGetOffsetXRaw D2CMPOrdinal10039
#endif
#ifndef D2CMPCelGetOffsetYRaw
#define D2CMPCelGetOffsetYRaw D2CMPOrdinal10040
#endif
#ifndef D2CMPCelGetDataRaw
#define D2CMPCelGetDataRaw D2CMPOrdinal10041
#endif
#ifndef D2CMPCelFileCopy24BitRaw
#define D2CMPCelFileCopy24BitRaw D2CMPOrdinal10042
#endif
#ifndef D2CMPCelGetSlotRaw
#define D2CMPCelGetSlotRaw D2CMPOrdinal10043
#endif
#ifndef D2CMPCelSetHardwareFreeRaw
#define D2CMPCelSetHardwareFreeRaw D2CMPOrdinal10044
#endif
#ifndef D2CMPCelGetHardwareFreeRaw
#define D2CMPCelGetHardwareFreeRaw D2CMPOrdinal10045
#endif
#ifndef D2CMPCelFileGetNumFramesRaw
#define D2CMPCelFileGetNumFramesRaw D2CMPOrdinal10046
#endif
#ifndef D2CMPCelFileGetNumDirectionsRaw
#define D2CMPCelFileGetNumDirectionsRaw D2CMPOrdinal10047
#endif
#ifndef D2CMPFastCmpWarpRaw
#define D2CMPFastCmpWarpRaw D2CMPOrdinal10048
#endif
#ifndef D2CMPFastCmpToggleDecodeRaw
#define D2CMPFastCmpToggleDecodeRaw D2CMPOrdinal10049
#endif
#ifndef D2CMPSpriteCacheMakeFileNameRaw
#define D2CMPSpriteCacheMakeFileNameRaw D2CMPOrdinal10050
#endif
#ifndef D2CMPSpriteCacheGetExtensionRaw
#define D2CMPSpriteCacheGetExtensionRaw D2CMPOrdinal10051
#endif
#ifndef D2CMPSpriteCacheInitRaw
#define D2CMPSpriteCacheInitRaw D2CMPOrdinal10052
#endif
#ifndef D2CMPSpriteCacheShutdownRaw
#define D2CMPSpriteCacheShutdownRaw D2CMPOrdinal10053
#endif
#ifndef D2CMPSpriteCacheLoadSettingsRaw
#define D2CMPSpriteCacheLoadSettingsRaw D2CMPOrdinal10054
#endif
#ifndef D2CMPSpriteCacheGetContextCelRaw
#define D2CMPSpriteCacheGetContextCelRaw D2CMPOrdinal10055
#endif
#ifndef D2CMPSpriteCacheLoadContextRaw
#define D2CMPSpriteCacheLoadContextRaw D2CMPOrdinal10056
#endif
#ifndef D2CMPSpriteCacheCountLoadingRaw
#define D2CMPSpriteCacheCountLoadingRaw D2CMPOrdinal10057
#endif
#ifndef D2CMPSpriteCacheIsLoadingRaw
#define D2CMPSpriteCacheIsLoadingRaw D2CMPOrdinal10058
#endif
#ifndef D2CMPSpriteCacheNothingRaw
#define D2CMPSpriteCacheNothingRaw D2CMPOrdinal10059
#endif
#ifndef D2CMPSpriteCacheGetAllocatedRaw
#define D2CMPSpriteCacheGetAllocatedRaw D2CMPOrdinal10060
#endif
#ifndef D2CMPSpriteCacheGetMaxRaw
#define D2CMPSpriteCacheGetMaxRaw D2CMPOrdinal10061
#endif
#ifndef D2CMPSpriteCacheCelDataNothingRaw
#define D2CMPSpriteCacheCelDataNothingRaw D2CMPOrdinal10062
#endif
#ifndef D2CMPSpriteCacheGetCelDataAllocatedRaw
#define D2CMPSpriteCacheGetCelDataAllocatedRaw D2CMPOrdinal10063
#endif
#ifndef D2CMPSpriteCacheGetCelDataMaxRaw
#define D2CMPSpriteCacheGetCelDataMaxRaw D2CMPOrdinal10064
#endif
#ifndef D2CMPTileListCreateRaw
#define D2CMPTileListCreateRaw D2CMPOrdinal10065
#endif
#ifndef D2CMPTileListFreeRaw
#define D2CMPTileListFreeRaw D2CMPOrdinal10066
#endif
#ifndef D2CMPTileListAddTileRaw
#define D2CMPTileListAddTileRaw D2CMPOrdinal10067
#endif
#ifndef D2CMPTileListTileAddBlockRaw
#define D2CMPTileListTileAddBlockRaw D2CMPOrdinal10068
#endif
#ifndef D2CMPTileListTileCutRaw
#define D2CMPTileListTileCutRaw D2CMPOrdinal10069
#endif
#ifndef D2CMPTileListCreateProjectRaw
#define D2CMPTileListCreateProjectRaw D2CMPOrdinal10070
#endif
#ifndef D2CMPTileProjectSerializeRaw
#define D2CMPTileProjectSerializeRaw D2CMPOrdinal10071
#endif
#ifndef D2CMPTileProjectLoadRaw
#define D2CMPTileProjectLoadRaw D2CMPOrdinal10072_ThisCall
#endif
#ifndef D2CMPTileProjectFreeRaw
#define D2CMPTileProjectFreeRaw D2CMPOrdinal10073_ThisCall
#endif
#ifndef D2CMPTileProjectForEachPixelRaw
#define D2CMPTileProjectForEachPixelRaw D2CMPOrdinal10074
#endif
#ifndef D2CMPTileProjectConvert24BitRaw
#define D2CMPTileProjectConvert24BitRaw D2CMPOrdinal10075
#endif
#ifndef D2CMPTileLibrarySetHardwareFreeRaw
#define D2CMPTileLibrarySetHardwareFreeRaw D2CMPOrdinal10076
#endif
#ifndef D2CMPTileGetBaseTileRaw
#define D2CMPTileGetBaseTileRaw D2CMPOrdinal10077
#endif
#ifndef D2CMPTileGetStyleRaw
#define D2CMPTileGetStyleRaw D2CMPOrdinal10078
#endif
#ifndef D2CMPTileGetFlagsRaw
#define D2CMPTileGetFlagsRaw D2CMPOrdinal10079
#endif
#ifndef D2CMPTileGetWidthRaw
#define D2CMPTileGetWidthRaw D2CMPOrdinal10080
#endif
#ifndef D2CMPTileGetRarityRaw
#define D2CMPTileGetRarityRaw D2CMPOrdinal10081
#endif
#ifndef D2CMPTileGetSequenceRaw
#define D2CMPTileGetSequenceRaw D2CMPOrdinal10082
#endif
#ifndef D2CMPTileGetFirstDwordRaw
#define D2CMPTileGetFirstDwordRaw D2CMPOrdinal10083
#endif
#ifndef D2CMPTileGetHeightRaw
#define D2CMPTileGetHeightRaw D2CMPOrdinal10084
#endif
#ifndef D2CMPTileGetCollisionMaskRaw
#define D2CMPTileGetCollisionMaskRaw D2CMPOrdinal10085
#endif
#ifndef D2CMPTileGetFifthDwordRaw
#define D2CMPTileGetFifthDwordRaw D2CMPOrdinal10086
#endif
#ifndef D2CMPTileLibraryAddProjectRaw
#define D2CMPTileLibraryAddProjectRaw D2CMPOrdinal10087
#endif
#ifndef D2CMPTileLibraryFindTilesRaw
#define D2CMPTileLibraryFindTilesRaw D2CMPOrdinal10088
#endif
#ifndef D2CMPTileCacheInitRaw
#define D2CMPTileCacheInitRaw D2CMPOrdinal10089
#endif
#ifndef D2CMPTileCacheShutdownRaw
#define D2CMPTileCacheShutdownRaw D2CMPOrdinal10090
#endif
#ifndef D2CMPTileCacheLoadTileRaw
#define D2CMPTileCacheLoadTileRaw D2CMPOrdinal10091
#endif
#ifndef D2CMPTileCacheGetStatsRaw
#define D2CMPTileCacheGetStatsRaw D2CMPOrdinal10092
#endif
#ifndef D2CMPTileCacheResetStatsRaw
#define D2CMPTileCacheResetStatsRaw D2CMPOrdinal10093
#endif
#ifndef D2CMPTileProjectsFreeAllRaw
#define D2CMPTileProjectsFreeAllRaw D2CMPOrdinal10094
#endif
#ifndef D2CMPTileProjectsGetRaw
#define D2CMPTileProjectsGetRaw D2CMPOrdinal10095
#endif
#ifndef D2CMPPalShiftLoadRaw
#define D2CMPPalShiftLoadRaw D2CMPOrdinal10096
#endif
#ifndef D2CMPPalShiftSetLevelRaw
#define D2CMPPalShiftSetLevelRaw D2CMPOrdinal10097
#endif
#ifndef D2CMPPalShiftGetTransformRaw
#define D2CMPPalShiftGetTransformRaw D2CMPOrdinal10098
#endif
#ifndef D2CMPSpriteCacheAbandonLoadsRaw
#define D2CMPSpriteCacheAbandonLoadsRaw D2CMPOrdinal10099
#endif

#endif
