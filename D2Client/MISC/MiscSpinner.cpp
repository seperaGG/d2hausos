#include "D2Client.h"

struct SpinnerImplementation : UIWIDGET
{
	SpinnerImplementation(int nX, int nY, DWORD dwLayout, PFNUIWIDGET pfnAnswer);
	BOOL IsOnUp(_PARAMS *ptMsg);
	BOOL IsOnDown(_PARAMS *ptMsg);
	virtual ~SpinnerImplementation();
	virtual void Draw(void);
	virtual DWORD OnMouseWheel(_PARAMS *ptMsg);
	virtual int OnMouseDown(_PARAMS *ptMsg);
	virtual int OnMouseUp(_PARAMS *ptMsg);
	virtual DWORD OnMouseMove(_PARAMS *ptMsg);
	virtual DWORD OnChar(_PARAMS *ptMsg);
	virtual int OnArrowUp(_PARAMS *ptMsg);
	virtual int OnArrowDown(_PARAMS *ptMsg);
	virtual int OnArrowRight(_PARAMS *ptMsg);
	virtual int OnArrowLeft(_PARAMS *ptMsg);
	virtual int GetSelection(void);
	virtual DWORD GetStep(void);
	DWORD unobserved_04;
	int field_08;
	int field_0c;
	int nUpX;
	int nUpY;
	int nDownX;
	int nDownY;
	DWORD dwWheelStep;
	int nArrowHeight;
	int nArrowWidth;
	DWORD dwSideBySide;
	DWORD dwButtonDown;
	DWORD dwUpHeld;
	DWORD dwDownHeld;
	PFNUIWIDGET pfnCallback;
	DWORD dwHeldFrames;
	DWORD dwPressTick;
	DWORD dwLastStepTick;
	DWORD dwInPress;
	HCELFILE hSpinner;
};

SpinnerImplementation::SpinnerImplementation(int nX, int nY, DWORD dwLayout, PFNUIWIDGET pfnAnswer)
{
	D2CELCONTEXT tCelContext;
	char szPath[260];
	HCELFILE hCelFile;
	D2CEL *hCel;
	int i;

	sprintf(szPath, "%s\\ui\\menu\\spinner", "DATA\\GLOBAL");
	hCelFile = ArchiveLoadCel(szPath, 0);
	field_08 = nX;
	field_0c = nY;
	pfnCallback = pfnAnswer;
	dwSideBySide = dwLayout;
	hSpinner = hCelFile;
	for (i = 0; i < 18; i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = hCelFile;
	dwUpHeld = 0;
	dwDownHeld = 0;
	dwButtonDown = 0;
	dwInPress = 0;
	dwHeldFrames = 0;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	hCel = (D2CEL *)D2CMPCelContextGetCel(&tCelContext);
	nArrowHeight = (int)D2CMPCelGetHeight(hCel);
	nArrowWidth = (int)D2CMPCelGetWidth(hCel);
	if (dwSideBySide)
	{
		nUpX = nX + 1;
		nUpY = nY;
		nDownY = nY;
		nDownX = nArrowWidth + nX;
	}
	else
	{
		nUpY = nY;
		nUpX = nX + 1;
		nDownX = nX + 1;
		nDownY = nArrowHeight + nY + 1;
	}
}

SpinnerImplementation::~SpinnerImplementation()
{
	ArchiveFreeCel(hSpinner);
}

void SpinnerImplementation::Draw(void)
{
	D2CELCONTEXT tCelContext;

	if (dwDownHeld || dwUpHeld)
	{
		dwHeldFrames++;
		pfnCallback();
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = hSpinner;
	tCelContext.dwFrame = dwUpHeld * 2;
	tCelContext.dwDirection = 0;
	D2GfxScaleDrawCel(&tCelContext, nUpX, nUpY, -1, 5, 0);
	tCelContext.dwFrame = dwDownHeld * 2 + 1;
	D2GfxScaleDrawCel(&tCelContext, nDownX, nDownY, -1, 5, 0);
}

BOOL SpinnerImplementation::IsOnUp(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	nX = (WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX > nUpX && nX < nArrowWidth + nUpX && nY > nUpY - nArrowHeight && nY <= nUpY)
		return TRUE;
	return FALSE;
}

BOOL SpinnerImplementation::IsOnDown(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	nX = (WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX > nDownX && nX < nArrowWidth + nDownX && nY > nDownY - nArrowHeight && nY < nDownY)
		return TRUE;
	return FALSE;
}

int SpinnerImplementation::GetSelection(void)
{
	if (dwUpHeld)
		return 1;
	return dwDownHeld ? 2 : 0;
}

DWORD SpinnerImplementation::GetStep(void)
{
	DWORD dwTick;
	DWORD dwHeld;

	if (!dwUpHeld && !dwDownHeld)
		return 0;
	if (dwWheelStep)
	{
		dwUpHeld = 0;
		dwDownHeld = 0;
		dwWheelStep = 0;
		return 1;
	}
	dwTick = GetTickCount();
	if (dwInPress)
	{
		dwLastStepTick = dwTick;
		return 1;
	}
	dwHeld = dwTick - dwPressTick;
	if (dwTick - dwLastStepTick < 70)
		return 0;
	dwLastStepTick = dwTick;
	if (dwHeld > 4096)
		return dwHeldFrames * (dwHeld >> 11);
	if (dwHeld > 3000)
		return dwHeldFrames >> 2;
	if (dwHeld > 2000)
		return dwHeldFrames >> 4;
	if (dwHeld > 1000)
		return dwHeldFrames >> 5;
	return 1;
}

DWORD SpinnerImplementation::OnMouseWheel(_PARAMS *ptMsg)
{
	short sDelta;

	sDelta = (short)(ptMsg->dwWParam >> 16);
	if (sDelta > 0)
	{
		dwUpHeld = 1;
		dwDownHeld = 0;
		dwWheelStep = 1;
	}
	else if (sDelta < 0)
	{
		dwUpHeld = 0;
		dwDownHeld = 1;
		dwWheelStep = 1;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	return 1;
}

int SpinnerImplementation::OnMouseDown(_PARAMS *ptMsg)
{
	dwButtonDown = 1;
	if (IsOnUp(ptMsg))
	{
		dwPressTick = GetTickCount();
		dwUpHeld = 1;
		dwInPress = 1;
		pfnCallback();
		dwInPress = 0;
		return 1;
	}
	if (IsOnDown(ptMsg))
	{
		dwPressTick = GetTickCount();
		dwDownHeld = 1;
		dwInPress = 1;
		pfnCallback();
		dwInPress = 0;
		return 1;
	}
	return 0;
}

int SpinnerImplementation::OnMouseUp(_PARAMS *ptMsg)
{
	if (dwButtonDown)
	{
		dwHeldFrames = 0;
		dwButtonDown = 0;
		if (dwUpHeld == 1)
		{
			dwUpHeld = 0;
			return 1;
		}
		if (dwDownHeld == 1)
		{
			dwDownHeld = 0;
			return 1;
		}
	}
	return 0;
}

DWORD SpinnerImplementation::OnChar(_PARAMS *ptMsg)
{
	return 0;
}

DWORD SpinnerImplementation::OnMouseMove(_PARAMS *ptMsg)
{
	return 0;
}

int SpinnerImplementation::OnArrowUp(_PARAMS *ptMsg)
{
	return 0;
}

int SpinnerImplementation::OnArrowDown(_PARAMS *ptMsg)
{
	return 0;
}

int SpinnerImplementation::OnArrowRight(_PARAMS *ptMsg)
{
	return 0;
}

int SpinnerImplementation::OnArrowLeft(_PARAMS *ptMsg)
{
	return 0;
}

SpinnerWrapper::~SpinnerWrapper()
{
	if (ptInner)
		delete ptInner;
}

SpinnerWrapper::SpinnerWrapper(int nX, int nY, DWORD dwSideBySide, PFNUIWIDGET pfnAnswer)
{
	ptInner = new SpinnerImplementation(nX, nY, dwSideBySide, pfnAnswer);
}

DWORD SpinnerWrapper::OnMouseWheel(_PARAMS *ptMsg)
{
	return ptInner->OnMouseWheel(ptMsg);
}

int SpinnerWrapper::OnMouseDown(_PARAMS *ptMsg)
{
	return ptInner->OnMouseDown(ptMsg);
}

int SpinnerWrapper::OnMouseUp(_PARAMS *ptMsg)
{
	return ptInner->OnMouseUp(ptMsg);
}

DWORD SpinnerWrapper::OnMouseMove(_PARAMS *ptMsg)
{
	return ptInner->OnMouseMove(ptMsg);
}

void SpinnerWrapper::Draw(void)
{
	ptInner->Draw();
}

DWORD SpinnerWrapper::OnChar(_PARAMS *ptMsg)
{
	return ptInner->OnChar(ptMsg);
}

int SpinnerWrapper::OnArrowDown(_PARAMS *ptMsg)
{
	return ptInner->OnArrowDown(ptMsg);
}

int SpinnerWrapper::OnArrowUp(_PARAMS *ptMsg)
{
	return ptInner->OnArrowUp(ptMsg);
}

int SpinnerWrapper::OnArrowRight(_PARAMS *ptMsg)
{
	return ptInner->OnArrowRight(ptMsg);
}

int SpinnerWrapper::OnArrowLeft(_PARAMS *ptMsg)
{
	return ptInner->OnArrowLeft(ptMsg);
}

int SpinnerWrapper::GetSelection(void)
{
	return ptInner->GetSelection();
}

DWORD SpinnerWrapper::GetStep(DWORD dwArg)
{
	return ptInner->GetStep();
}
