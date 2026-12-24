#ifndef MATCHC_D2CMP_IMPORTS_WRAPPERS_H
#define MATCHC_D2CMP_IMPORTS_WRAPPERS_H

#include "D2CMP.imports.h"

#ifndef D2CMPCelFileLoadSerialized
#define D2CMPCelFileLoadSerialized(pFile, ppFile, dwUnused3, dwUnused4, nSpecVersion, dwUnused6) \
	D2CMPOrdinal10024((DWORD)(pFile), (DWORD)(ppFile), (DWORD)(dwUnused3), (DWORD)(dwUnused4),   \
		(DWORD)(nSpecVersion), (DWORD)(dwUnused6))
#endif

#ifndef D2CMPCelFileFreeHardware
#define D2CMPCelFileFreeHardware(ptFile) \
	((BOOL)D2CMPOrdinal10032((DWORD)(ptFile)))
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

#ifndef D2CMPCelGetHardwareFree
#define D2CMPCelGetHardwareFree() \
	D2CMPOrdinal10045()
#endif

#ifndef D2CMPCelFileGetNumFrames
#define D2CMPCelFileGetNumFrames(pFile) \
	D2CMPOrdinal10046((DWORD)(pFile))
#endif

#ifndef D2CMPSpriteCacheGetExtension
#define D2CMPSpriteCacheGetExtension(fDcc) \
	((const char *)D2CMPOrdinal10051((DWORD)(fDcc)))
#endif

#ifndef D2CMPSpriteCacheInit
#define D2CMPSpriteCacheInit(pPool, dwGfxMax, dwCelDataMax, dwMemory) \
	D2CMPOrdinal10052((DWORD)(pPool), (DWORD)(dwGfxMax), (DWORD)(dwCelDataMax), (DWORD)(dwMemory))
#endif

#ifndef D2CMPSpriteCacheGetContextCel
#define D2CMPSpriteCacheGetContextCel(ptCelContext, fPoll, fAsyncAhead) \
	((BOOL)D2CMPOrdinal10055((DWORD)(ptCelContext), (DWORD)(fPoll), (DWORD)(fAsyncAhead)))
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

#ifndef D2CMPTileGetSequence
#define D2CMPTileGetSequence(hTile) \
	D2CMPOrdinal10082((DWORD)(hTile))
#endif

#ifndef D2CMPTileGetHeight
#define D2CMPTileGetHeight(hTile) \
	D2CMPOrdinal10084((DWORD)(hTile))
#endif

#ifndef D2CMPTileCacheInit
#define D2CMPTileCacheInit(pPool, dwSize) \
	D2CMPOrdinal10089((DWORD)(pPool), (DWORD)(dwSize))
#endif

#ifndef D2CMPTileCacheLoadTile
#define D2CMPTileCacheLoadTile(ptTile, dwUnused) \
	(TileCacheLoadTile((ptTile), (DWORD)(dwUnused)))
#endif

#ifndef D2CMPTileCacheGetStats
#define D2CMPTileCacheGetStats(pdwSize, pdwAllocs, pdwUses, pdwPercent) \
	D2CMPOrdinal10092((DWORD)(pdwSize), (DWORD)(pdwAllocs), (DWORD)(pdwUses), (DWORD)(pdwPercent))
#endif

#ifndef D2CMPTileProjectsFreeAll
#define D2CMPTileProjectsFreeAll() \
	D2CMPOrdinal10094()
#endif

#ifndef D2CMPTileProjectsGet
#define D2CMPTileProjectsGet(pptHash, szName) \
	D2CMPOrdinal10095((DWORD)(pptHash), (DWORD)(szName))
#endif

#ifndef D2CMPPalShiftSetLevel
#define D2CMPPalShiftSetLevel(nLevel) \
	D2CMPOrdinal10097((DWORD)(nLevel))
#endif

#ifndef D2CMPCelFileLoadSerializedRaw
#define D2CMPCelFileLoadSerializedRaw D2CMPOrdinal10024
#endif
#ifndef D2CMPCelFileFreeHardwareRaw
#define D2CMPCelFileFreeHardwareRaw D2CMPOrdinal10032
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
#ifndef D2CMPCelGetHardwareFreeRaw
#define D2CMPCelGetHardwareFreeRaw D2CMPOrdinal10045
#endif
#ifndef D2CMPCelFileGetNumFramesRaw
#define D2CMPCelFileGetNumFramesRaw D2CMPOrdinal10046
#endif
#ifndef D2CMPSpriteCacheGetExtensionRaw
#define D2CMPSpriteCacheGetExtensionRaw D2CMPOrdinal10051
#endif
#ifndef D2CMPSpriteCacheInitRaw
#define D2CMPSpriteCacheInitRaw D2CMPOrdinal10052
#endif
#ifndef D2CMPSpriteCacheGetContextCelRaw
#define D2CMPSpriteCacheGetContextCelRaw D2CMPOrdinal10055
#endif
#ifndef D2CMPSpriteCacheNothingRaw
#define D2CMPSpriteCacheNothingRaw D2CMPOrdinal10059
#endif
#ifndef D2CMPSpriteCacheCelDataNothingRaw
#define D2CMPSpriteCacheCelDataNothingRaw D2CMPOrdinal10062
#endif
#ifndef D2CMPTileProjectLoadRaw
#define D2CMPTileProjectLoadRaw D2CMPOrdinal10072_ThisCall
#endif
#ifndef D2CMPTileProjectFreeRaw
#define D2CMPTileProjectFreeRaw D2CMPOrdinal10073_ThisCall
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
#ifndef D2CMPTileGetSequenceRaw
#define D2CMPTileGetSequenceRaw D2CMPOrdinal10082
#endif
#ifndef D2CMPTileGetHeightRaw
#define D2CMPTileGetHeightRaw D2CMPOrdinal10084
#endif
#ifndef D2CMPTileCacheInitRaw
#define D2CMPTileCacheInitRaw D2CMPOrdinal10089
#endif
#ifndef D2CMPTileCacheGetStatsRaw
#define D2CMPTileCacheGetStatsRaw D2CMPOrdinal10092
#endif
#ifndef D2CMPTileProjectsFreeAllRaw
#define D2CMPTileProjectsFreeAllRaw D2CMPOrdinal10094
#endif
#ifndef D2CMPTileProjectsGetRaw
#define D2CMPTileProjectsGetRaw D2CMPOrdinal10095
#endif
#ifndef D2CMPPalShiftSetLevelRaw
#define D2CMPPalShiftSetLevelRaw D2CMPOrdinal10097
#endif
#endif
