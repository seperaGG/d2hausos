#ifndef MATCH_D2DIRECT3D_IMPORTS_H
#define MATCH_D2DIRECT3D_IMPORTS_H

#include <windows.h>

struct D2CELCONTEXT;
struct D2CEL;
struct D2CELSLOT;
struct D2TILE;

typedef void (__fastcall *PFNFREEHARDWARE)(D2CELSLOT *ptSlot);

BOOL __stdcall SFileOpenFileEx(HANDLE hArchive, const char *pszName, DWORD dwFlags, HANDLE *phFile);
BOOL __stdcall SRegLoadData(const char *pszKey, const char *pszValue, DWORD dwFlags, void *pData, DWORD dwBufferSize, DWORD *pdwDataSize);
BOOL __stdcall SRegLoadString(const char *pszKey, const char *pszValue, DWORD dwFlags, char *pszBuffer, DWORD dwBufferChars);
DWORD __fastcall SafesockGetFileOption(void);
void __fastcall D2SoundSmpSetMasterVolume(int nVolume);
BYTE WINAPI PaletteFindNearest(const BYTE *pbPalette, DWORD dwEntries, int nColor0, int nColor1, int nColor2);
void WINAPI CelContextDrawRows(D2CELCONTEXT *pCelContext, int nX, int nY, int nClipLeft, int nClipRight, BYTE *pDestSurface, int nSurfaceHeight, DWORD dwStride, const BYTE *pbColorMap, const BYTE *pbBlend, int nFromBottom, int nRows, const BYTE *pbPreMap);
void WINAPI CelContextDrawShadow(D2CELCONTEXT *pCelContext, int nX, int nY, int nClipLeft, int nClipRight, BYTE *pDestSurface, int nSurfaceHeight, DWORD dwStride, const BYTE *pbTable, DWORD dwColor);
DWORD WINAPI D2CMPCelGetWidth(D2CEL *pCel);
DWORD WINAPI D2CMPCelGetHeight(D2CEL *pCel);
int WINAPI D2CMPCelGetOffsetX(D2CEL *pCel);
int WINAPI D2CMPCelGetOffsetY(D2CEL *pCel);
D2CELSLOT *WINAPI D2CMPCelGetSlot(D2CEL *ptCel);
void WINAPI D2CMPCelSetHardwareFree(PFNFREEHARDWARE pfnFree);
void WINAPI FastCmpWarp(BYTE *pbSurface, int nPitch);
void WINAPI D2CMPTileLibrarySetHardwareFree(void(__fastcall *pfnFree)(D2TILE *ptTile));
BOOL WINAPI D2CMPSpriteCacheGetContextCel(D2CELCONTEXT *ptCelContext, BOOL fPoll, BOOL fAsyncAhead);
BOOL WINAPI D2CMPTileCacheLoadTile(D2TILE *ptTile, DWORD dwUnused);

extern "C"
{
	DWORD __stdcall D2CMPOrdinal10033(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackClose(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackDoFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackNextFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackOpen(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackToBuffer(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackWait(DWORD);
}

#define D2CMPCelContextDraw(pCelContext, nX, nY, nClipLeft, nClipRight, pDestSurface, nSurfaceHeight, \
	dwStride, pbColorMap, pbBlend, pbPreMap)                                                          \
	D2CMPOrdinal10033((DWORD)(pCelContext), (DWORD)(nX), (DWORD)(nY), (DWORD)(nClipLeft),             \
		(DWORD)(nClipRight), (DWORD)(pDestSurface), (DWORD)(nSurfaceHeight), (DWORD)(dwStride),       \
		(DWORD)(pbColorMap), (DWORD)(pbBlend), (DWORD)(pbPreMap))

extern "C"
{
	__declspec(dllimport) DWORD __stdcall BinkClose(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkCopyToBuffer(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall BinkDDSurfaceType(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkDoFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkNextFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkOpen(DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall BinkOpenDirectSound(DWORD);
	__declspec(dllimport) DWORD __stdcall BinkSetSoundSystem(DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall BinkWait(DWORD);
}

struct ERRORMANAGERSYSINFO
{
	BOOL fValid;
	DWORD dwOsType;
	float flVersion;
	DWORD dwTotalPhysMemory;
	DWORD unobserved_10;
	SYSTEM_INFO tSystemInfo;
};

#endif
