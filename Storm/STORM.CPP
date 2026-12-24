#include "Storm.h"

DWORD sgdwStormMemoryLeaks;
DWORD sgdwStormOption1;
DWORD sgdwStormOption2;
DWORD sgdwStormOption4;
DWORD sgdwStormOptionSpare;
DWORD sgdwStormOptionLog;

static HINSTANCE sghStormInstance = NULL;

static LPTOP_LEVEL_EXCEPTION_FILTER sgpfnStormPrevFilter = NULL;

static LONG __stdcall StormExceptionFilter(EXCEPTION_POINTERS *ptException);
static void __fastcall StormInitModules(void);

BOOL __stdcall StormDllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	if (dwReason == DLL_PROCESS_ATTACH)
	{
		sghStormInstance = hInstance;
		sgpfnStormPrevFilter = SetUnhandledExceptionFilter(StormExceptionFilter);
		StormInitModules();
		if (!lpReserved)
			SFileInitCryptTable();
		return TRUE;
	}
	if (dwReason == DLL_PROCESS_DETACH)
	{
		SetUnhandledExceptionFilter(sgpfnStormPrevFilter);
		StormDestroy();
	}
	return TRUE;
}

static LONG __stdcall StormExceptionFilter(EXCEPTION_POINTERS *ptException)
{
	SErrSetFatalGuard(TRUE);
	SLogFlushAll();
	if (sgpfnStormPrevFilter)
		sgpfnStormPrevFilter(ptException);
	return EXCEPTION_CONTINUE_SEARCH;
}

static void __fastcall StormInitModules(void)
{
	SBltInit();
	SStrInit();
}

BOOL __cdecl StormDestroy(void)
{
	SDlgDestroy();
	SGdiDestroy();
	SVidDestroy();
	SDrawDestroy();
	SRgnTableDestroy();
	SMsgDestroyWindows();
	SNetDestroy();
	SEvtDestroy();
	SBltDestroy();
	SCodeDestroy();
	SCmdDestroy();
	SFileDestroy();
	SStrDestroy();
	STransDestroy();
	return TRUE;
}

HINSTANCE __fastcall StormGetInstance(void)
{
	return sghStormInstance;
}

BOOL __stdcall StormGetOption(DWORD dwOption, void *pValue, DWORD *pdwSize)
{
	VALIDATEBEGIN;
	VALIDATE(pValue != NULL);
	VALIDATE(pdwSize != NULL);
	VALIDATEEND;
	SErrSetLastError(ERROR_INVALID_PARAMETER);
	switch (dwOption)
	{
	case 1:
		if (*pdwSize < 4)
			return FALSE;
		*(DWORD *)pValue = sgdwStormOption1;
		break;
	case 2:
		if (*pdwSize < 4)
			return FALSE;
		*(DWORD *)pValue = sgdwStormOption2;
		break;
	case 3:
		if (*pdwSize < 4)
			return FALSE;
		*(DWORD *)pValue = sgdwStormMemoryLeaks;
		break;
	case 4:
		if (*pdwSize < 4)
			return FALSE;
		*(DWORD *)pValue = sgdwStormOption4;
		break;
	case 5:
		if (*pdwSize < 4)
			return FALSE;
		*(DWORD *)pValue = sgdwStormOptionLog;
		break;
	default:
		SErrSetLastError(0);
		return TRUE;
	}
	*pdwSize = 4;
	SErrSetLastError(0);
	return TRUE;
}

BOOL __stdcall StormSetOption(DWORD dwOption, const void *pValue, DWORD dwSize)
{
	DWORD dwValue;

	VALIDATEBEGIN;
	VALIDATE(pValue != NULL);
	VALIDATEEND;
	SErrSetLastError(ERROR_INVALID_PARAMETER);
	switch (dwOption)
	{
	case 1:
		if (dwSize != 4)
			return FALSE;
		sgdwStormOption1 = *(const DWORD *)pValue;
		break;
	case 2:
		if (dwSize != 4)
			return FALSE;
		dwValue = *(const DWORD *)pValue;
		if (!dwValue || ((dwValue - 1) ^ dwValue) != dwValue + dwValue - 1)
			return FALSE;
		sgdwStormOption2 = dwValue;
		break;
	case 3:
		if (dwSize != 4)
			return FALSE;
		sgdwStormMemoryLeaks = *(const DWORD *)pValue;
		break;
	case 4:
		if (dwSize != 4)
			return FALSE;
		sgdwStormOption4 = *(const DWORD *)pValue;
		break;
	case 5:
		if (dwSize != 4)
			return FALSE;
		sgdwStormOptionLog = *(const DWORD *)pValue;
		break;
	}
	SErrSetLastError(0);
	return TRUE;
}
