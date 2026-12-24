#ifndef MATCH_BNCLIENT_IMPORTS_H
#define MATCH_BNCLIENT_IMPORTS_H
#include <windows.h>
#include "Fog.h"
#include "Storm.h"

void __stdcall StrGetLanguageName(char *pszDst, int eField);

/* FIT by form: these five of Fog stay in this version's own form, by ordinal and with DWORD parameters. Called by name
   they change the order of three reloads in sFastestConnect. */
extern "C" DWORD __fastcall FogOrdinal10003(DWORD, DWORD, DWORD, DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10004(DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10006(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10011(DWORD, DWORD, DWORD);
extern "C" DWORD __fastcall FogOrdinal10146(DWORD, DWORD);

#define SafesockClose(ptSock) \
	((DWORD(__fastcall *)(DWORD))FogOrdinal10004)((DWORD)(ptSock))

#define SafesockConnectWithFlags(pszHost, nPort, pfnThread, pThreadArg, pszName, dwFlags)            \
	((SAFESOCK *)FogOrdinal10003((DWORD)(pszHost), (DWORD)(nPort), (DWORD)(pfnThread), (DWORD)(pThreadArg), \
		(DWORD)(pszName), (DWORD)(dwFlags)))

#define SafesockGetPeerName(ptSock, ptAddress, pnLength) \
	((BOOL)FogOrdinal10011((DWORD)(ptSock), (DWORD)(ptAddress), (DWORD)(pnLength)))

#define SafesockSend(ptSock, pBuffer, nLength) \
	((int)FogOrdinal10006((DWORD)(ptSock), (DWORD)(pBuffer), (DWORD)(nLength)))

#define SafesockSetNonBlocking(ptSock, dwNonBlocking) \
	((BOOL)FogOrdinal10146((DWORD)(ptSock), (DWORD)(dwNonBlocking)))

#endif
