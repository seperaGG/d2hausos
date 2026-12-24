#ifndef MATCHC_D2CMP_IMPORTS_H
#define MATCHC_D2CMP_IMPORTS_H

#include <windows.h>

struct D2CELFILE;
struct D2CELFILE5;
struct D2CELSLOT;
struct D2TILELIST;
struct D2TILELISTTILE;
struct D2TILEPROJECT;
struct D2TILE;
struct D2FINDTILEKEY;

typedef void (__fastcall *PFNFREEHARDWARE)(D2CELSLOT *);

BYTE *WINAPI PaletteCreateTables(const BYTE *);
DWORD WINAPI PaletteCreateBlendTable(DWORD, DWORD *);
void WINAPI PaletteFreeTable(void *);
void WINAPI PaletteCreateAddTable(BYTE *, DWORD);
BYTE WINAPI PaletteFindNearest(const BYTE *, DWORD, int, int, int);
BYTE WINAPI PaletteFindFarthest(const BYTE *, DWORD, int, int, int);
BOOL WINAPI PaletteLoad(const char *, int, int);
BYTE WINAPI PaletteMatchColor(BYTE, BYTE, BYTE);
DWORD WINAPI PaletteQuantize(const BYTE *, BYTE *, DWORD, BYTE (WINAPI *pfnMatch)(BYTE bColor2, BYTE bColor1, BYTE bColor0));
void WINAPI PaletteSetKeyColor(DWORD);
void WINAPI PaletteSetMatchKeyColor(BOOL);
void WINAPI PaletteSetDarkToBlack(BOOL);
void WINAPI PaletteSetUsable(const BYTE *);
DWORD WINAPI CelListCreate(int, DWORD, const DWORD *, BOOL);
void WINAPI CelListFree(DWORD);
void WINAPI CelListAddImage(DWORD, const BYTE *, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
DWORD WINAPI CelListBuild(DWORD, D2CELFILE **);
DWORD WINAPI CelGetNormalDirection(DWORD, DWORD);
DWORD WINAPI CelGetGameDirection(DWORD, DWORD);
int WINAPI D2CMPCelConvertDirection(DWORD, DWORD, int, BOOL);
int WINAPI CelGetDirectionConversion(int, int);
DWORD WINAPI CelGetRoundedGameDirection(DWORD, DWORD);
DWORD WINAPI D2CMPCelGetDirectionIndex(DWORD, DWORD);
BOOL WINAPI CelFileSerialize(D2CELFILE *, D2CELFILE **, DWORD *);
BOOL WINAPI CelFileConvert24Bit(D2CELFILE *, D2CELFILE **, BYTE (WINAPI *pfnMatch)(BYTE, BYTE, BYTE), DWORD);
void WINAPI CelFileForEachPixel(D2CELFILE *, void (WINAPI *pfnPixel)(DWORD));
void WINAPI CelFileFree(D2CELFILE *);
void WINAPI CelFileFreeSerialized(void *);
void *WINAPI CelFileCheckHandle(void *, DWORD);
void WINAPI CelFileRemapColors(D2CELFILE *, const BYTE *);
void WINAPI CelContextDraw(D2CELCONTEXT *, int, int, int, int, BYTE *, int, DWORD, const BYTE *, const BYTE *, const BYTE *);
void WINAPI CelContextDrawRows(D2CELCONTEXT *, int, int, int, int, BYTE *, int, DWORD, const BYTE *, const BYTE *, int, int, const BYTE *);
void WINAPI CelContextDrawShadow(D2CELCONTEXT *, int, int, int, int, BYTE *, int, DWORD, const BYTE *, DWORD);
D2CEL *WINAPI D2CMPCelContextGetCel(D2CELCONTEXT *);
BYTE *WINAPI CelGetData(D2CEL *);
BOOL WINAPI CelFileCopy24Bit(D2CELFILE *, DWORD, DWORD, BYTE *);
D2CELSLOT *WINAPI CelGetSlot(D2CEL *);
void WINAPI CelSetHardwareFree(PFNFREEHARDWARE);
DWORD WINAPI CelFileGetNumDirections(D2CELFILE *);
void WINAPI FastCmpWarp(BYTE *, int);
void __fastcall FastCmpToggleDecode(void);
void WINAPI SpriteCacheMakeFileName(char *, BOOL, const char *, va_list);
void WINAPI D2CMPSpriteCacheShutdown(BOOL);
void WINAPI D2CMPSpriteCacheLoadSettings(BOOL);
BOOL WINAPI D2CMPSpriteCacheLoadContext(D2CELCONTEXT *);
int __fastcall D2CMPSpriteCacheCountLoading(void);
BOOL WINAPI D2CMPSpriteCacheIsLoading(DWORD, DWORD, DWORD);
DWORD __fastcall D2CMPSpriteCacheGetAllocated(void);
DWORD __fastcall D2CMPSpriteCacheGetMax(void);
DWORD __fastcall D2CMPSpriteCacheGetCelDataAllocated(void);
DWORD __fastcall D2CMPSpriteCacheGetCelDataMax(void);
D2TILELIST *WINAPI TileListCreate(DWORD, DWORD);
void WINAPI TileListFree(D2TILELIST *);
void WINAPI TileListTileAddBlock(D2TILELISTTILE *, const BYTE *, int, int, int);
void WINAPI TileListTileCut(D2TILELISTTILE *, const BYTE *);
void WINAPI TileProjectSerialize(D2TILEPROJECT *, BYTE **, DWORD *);
void WINAPI TileProjectForEachPixel(D2TILEPROJECT *, void (WINAPI *pfnPixel)(DWORD));
void WINAPI TileProjectConvert24Bit(D2TILEPROJECT *, D2TILEPROJECT **, BYTE (WINAPI *pfnQuantize)(BYTE, BYTE, BYTE));
void WINAPI TileLibrarySetHardwareFree(void(__fastcall *pfnFree)(D2TILE *ptTile));
DWORD WINAPI TileGetWidth(D2TILE *);
DWORD WINAPI TileGetRarity(D2TILE *);
DWORD WINAPI TileGetFirstDword(D2TILE *);
BYTE *WINAPI TileGetCollisionMask(D2TILE *);
DWORD WINAPI TileGetFifthDword(D2TILE *);
void WINAPI TileLibraryAddProject(D2FINDTILEKEY ***, const char *);
void WINAPI D2CMPTileCacheShutdown(BOOL);
BOOL WINAPI TileCacheLoadTile(D2TILE *, DWORD, DWORD);
void __fastcall D2CMPTileCacheResetStats(void);
void __fastcall D2CMPPalShiftLoad(void);
BYTE *WINAPI PalShiftGetTransform(int, int);
void __fastcall D2CMPSpriteCacheAbandonLoads(void);
void __fastcall D2CMPTileCacheFlush(void);

extern "C"
{
	void __stdcall D2CMPOrdinal10024(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2CMPOrdinal10032(DWORD);
	DWORD __stdcall D2CMPOrdinal10037(DWORD);
	DWORD __stdcall D2CMPOrdinal10038(DWORD);
	DWORD __stdcall D2CMPOrdinal10039(DWORD);
	DWORD __stdcall D2CMPOrdinal10040(DWORD);
	DWORD __fastcall D2CMPOrdinal10045(void);
	DWORD __stdcall D2CMPOrdinal10046(DWORD);
	DWORD __stdcall D2CMPOrdinal10051(DWORD);
	void __stdcall D2CMPOrdinal10052(DWORD, DWORD, DWORD, DWORD);
	DWORD __stdcall D2CMPOrdinal10055(DWORD, DWORD, DWORD);
	DWORD __fastcall D2CMPOrdinal10072_ThisCall(DWORD, DWORD, DWORD, DWORD, DWORD);
#define D2CMPOrdinal10072(p0, p1, p2, p3) D2CMPOrdinal10072_ThisCall(p0, 0, p1, p2, p3)
	DWORD __fastcall D2CMPOrdinal10073_ThisCall(DWORD, DWORD, DWORD, DWORD);
#define D2CMPOrdinal10073(p0, p1, p2) D2CMPOrdinal10073_ThisCall(p0, 0, p1, p2)
	DWORD __stdcall D2CMPOrdinal10077(DWORD);
	DWORD __stdcall D2CMPOrdinal10078(DWORD);
	DWORD __stdcall D2CMPOrdinal10079(DWORD);
	DWORD __stdcall D2CMPOrdinal10082(DWORD);
	DWORD __stdcall D2CMPOrdinal10084(DWORD);
	void __stdcall D2CMPOrdinal10089(DWORD, DWORD);
	void __stdcall D2CMPOrdinal10092(DWORD, DWORD, DWORD, DWORD);
	void __cdecl D2CMPOrdinal10094(...);
	void __stdcall D2CMPOrdinal10095(DWORD, DWORD);
	void __stdcall D2CMPOrdinal10097(DWORD);
}

#endif
