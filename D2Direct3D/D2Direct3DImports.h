#ifndef MATCH_D2DIRECT3D_IMPORTS_H
#define MATCH_D2DIRECT3D_IMPORTS_H

#include <windows.h>
#include "D2CMP.h"
#include "D2sound.h"
#include "Fog.h"
#include "Storm.h"

struct D2CELCONTEXT;
struct D2CEL;
struct D2CELSLOT;
struct D2TILE;

extern "C"
{
	__declspec(dllimport) DWORD __stdcall SmackClose(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackDoFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackNextFrame(DWORD);
	__declspec(dllimport) DWORD __stdcall SmackOpen(DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackToBuffer(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
	__declspec(dllimport) DWORD __stdcall SmackWait(DWORD);
}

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
