#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Win\\Src\\D2WinTimer.cpp"
#include "D2Win.h"
#include "Macros.h"

static DWORD sgdwNextTick;

BOOL __fastcall TimerUpdate(D2WINTIMER *ptTimerData);
BOOL __fastcall TimerUpdatePeriodic(D2WINTIMER *ptTimerData);
static BOOL __stdcall TimerOnKey(_PARAMS *ptMsg);

D2WINTIMER *__fastcall TimerCreate(int nDelay, PFNWINMSG pfnCallback)
{
	D2WINTIMER *ptTimerData;

#line 28
	ptTimerData = (D2WINTIMER *)D2ALLOC2(sizeof(D2WINTIMER));
	memset(ptTimerData, 0, sizeof(D2WINTIMER));
	ptTimerData->eType = D2WIN_TIMER;
	ptTimerData->dwFlags |= gdwBitMasks[0];
	ptTimerData->dwFlags |= gdwBitMasks[2];
	ptTimerData->nInterval = nDelay;
	ptTimerData->dwStartTick = GetTickCount();
	ptTimerData->pfnUpdate = (PFNWINCONTROL)TimerUpdate;
	ptTimerData->ptNextChild = NULL;
	ptTimerData->pfnCallback = pfnCallback;
	ptTimerData->pfnKey = TimerOnKey;
	D2WinMainAddChild(ptTimerData);
	return ptTimerData;
}

DWORD __fastcall D2WinTimerDestroy(void *hChild)
{
	D2WINTIMER *ptTimerData;

	ptTimerData = (D2WINTIMER *)hChild;
	return D2WinMainFreeChild(ptTimerData);
}

void __fastcall D2WinTimerDisableKey(void *hChild)
{
	D2WINTIMER *ptTimerData;

	ptTimerData = (D2WINTIMER *)hChild;
#line 59
	D2ASSERT(ptTimerData->eType == D2WIN_TIMER);
	ptTimerData->pfnKey = NULL;
}

void __fastcall D2WinTimerSetPeriodic(void *hChild)
{
	D2WINTIMER *ptTimerData;

	ptTimerData = (D2WINTIMER *)hChild;
#line 69
	D2ASSERT(ptTimerData->eType == D2WIN_TIMER);
	ptTimerData->pfnUpdate = (PFNWINCONTROL)TimerUpdatePeriodic;
}

BOOL __fastcall TimerUpdate(D2WINTIMER *ptTimerData)
{
	_PARAMS tMsg;
	DWORD dwStart;
	DWORD dwTick;

#line 82
	D2ASSERT(ptTimerData->eType == D2WIN_TIMER);
	if (!(gdwBitMasks[2] & ptTimerData->dwFlags) || !(gdwBitMasks[0] & ptTimerData->dwFlags))
		return FALSE;
	dwTick = GetTickCount();
	dwStart = ptTimerData->dwStartTick / 1000;
	if (dwTick / 1000 - dwStart > (DWORD)ptTimerData->nInterval)
	{
		tMsg.window = ptTimerData;
		if (ptTimerData->pfnCallback)
			ptTimerData->pfnCallback(&tMsg);
	}
	return TRUE;
}

BOOL __fastcall TimerUpdatePeriodic(D2WINTIMER *ptTimerData)
{
	_PARAMS tMsg;
	DWORD dwTick;

#line 106
	D2ASSERT(ptTimerData->eType == D2WIN_TIMER);
	if (!(gdwBitMasks[2] & ptTimerData->dwFlags) || !(gdwBitMasks[0] & ptTimerData->dwFlags))
		return FALSE;
	dwTick = GetTickCount();
	if (dwTick >= sgdwNextTick)
	{
		tMsg.window = ptTimerData;
		if (ptTimerData->pfnCallback)
			ptTimerData->pfnCallback(&tMsg);
		sgdwNextTick = ptTimerData->nInterval + dwTick;
	}
	return TRUE;
}

static BOOL __stdcall TimerOnKey(_PARAMS *ptMsg)
{
	D2WINTIMER *ptTimerData;

	ptTimerData = (D2WINTIMER *)ptMsg->window;
#line 130
	D2ASSERT(ptTimerData->eType == D2WIN_TIMER);
	if (ptMsg->dwMessage == WM_CHAR || ptMsg->dwWParam != VK_SPACE)
		return FALSE;
	if (ptTimerData->pfnCallback)
		ptTimerData->pfnCallback(ptMsg);
	return TRUE;
}
