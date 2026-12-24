#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\charbutton.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
#include "UI/char.h"

#pragma pack(push, 1)

struct ButtonImplementation : UIWIDGET
{
	ButtonImplementation(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer);
	BOOL IsOver(_PARAMS *ptMsg);
	virtual ~ButtonImplementation();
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
	virtual DWORD SetEnterKey(DWORD dwArg);
 	DWORD		unobserved_04;
 	int			nButtonX;
 	int			nButtonY;
 	DWORD		unobserved_10[2];
 	int			nCelHeight;
 	int			nCelWidth;
 	DWORD		dwPressed;
 	DWORD		dwEnterKey;
 	PFNUIWIDGET	pfnCallback;
 	DWORD		field_2c;
 	WORD		wFrame;
 	DWORD		dwButtonKind;
};

#pragma pack(pop)

static CHARBUTTONKIND sgatCharButtonKinds[2] = { { 16, 3401 }, { 10, 4142 } };

int ButtonWrapper::OnMouseDown(_PARAMS *ptMsg)
{
	return ptInner->OnMouseDown(ptMsg);
}

int ButtonWrapper::OnArrowDown(_PARAMS *ptMsg)
{
	return ptInner->OnArrowDown(ptMsg);
}

ButtonImplementation::ButtonImplementation(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer)
{
	D2CELCONTEXT tCelContext;
	D2CEL *hCel;

	wFrame = sgatCharButtonKinds[dwKind].wFrame;
	dwButtonKind = dwKind;
	memset(&tCelContext, 0, sizeof(tCelContext));
	pfnCallback = pfnAnswer;
	dwPressed = 0;
	field_2c = 0;
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = wFrame;
	hCel = D2CMPCelContextGetCel(&tCelContext);
	nButtonX = nX;
	nButtonY = nY;
	dwEnterKey = 0;
	nCelHeight = (int)D2CMPCelGetHeight(hCel);
	nCelWidth = (int)D2CMPCelGetWidth(hCel);
}

int ButtonWrapper::OnMouseUp(_PARAMS *ptMsg)
{
	return ptInner->OnMouseUp(ptMsg);
}

ButtonImplementation::~ButtonImplementation()
{
}

DWORD ButtonWrapper::OnChar(_PARAMS *ptMsg)
{
	return ptInner->OnChar(ptMsg);
}

DWORD ButtonImplementation::OnMouseWheel(_PARAMS *ptMsg)
{
	return 0;
}

int ButtonImplementation::OnArrowRight(_PARAMS *ptMsg)
{
	return 0;
}

void ButtonImplementation::Draw(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwX;
	DWORD dwPos;
	int nCursorX;
	int nCursorY;
	DWORD dwFont;
	const WORD *pwszText;
	int nWidth;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = (DWORD)wFrame + dwPressed;
	tCelContext.dwDirection = 0;
	D2GfxScaleDrawCel(&tCelContext, nButtonX, nButtonY, -1, 5, 0);
	dwX = CursorGetX();
	dwPos = ((DWORD)(WORD)CursorGetY() << 16) | (dwX & 65535);
	nCursorX = (int)(dwPos & 65535);
	nCursorY = (int)(dwPos >> 16);
	if (nCursorX >= nButtonX && nCursorX <= nCelWidth + nButtonX && nCursorY >= nButtonY - nCelHeight && nCursorY <= nButtonY)
	{
		dwFont = D2WinFontSet(1);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(sgatCharButtonKinds[dwButtonKind].wString);
		nWidth = D2WinFontGetTextWidth(pwszText);
		D2WinFontDrawText(pwszText, (nCelWidth - nWidth) / 2 + nButtonX, nButtonY - nCelHeight - 5, 0, 0);
		D2WinFontSet(dwFont);
	}
}

BOOL ButtonImplementation::IsOver(_PARAMS *ptMsg)
{
	int nX;
	int nY;

	nX = (int)(WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (nX >= nButtonX && nX <= nCelWidth + nButtonX && nY >= nButtonY - nCelHeight && nY <= nButtonY)
		return TRUE;
	return FALSE;
}

int ButtonWrapper::OnArrowLeft(_PARAMS *ptMsg)
{
	return ptInner->OnArrowLeft(ptMsg);
}

int ButtonWrapper::OnArrowUp(_PARAMS *ptMsg)
{
	return ptInner->OnArrowUp(ptMsg);
}

int ButtonImplementation::GetSelection(void)
{
	return 0;
}

DWORD ButtonImplementation::SetEnterKey(DWORD dwArg)
{
	dwEnterKey = dwArg;
	return dwArg;
}

int ButtonImplementation::OnMouseDown(_PARAMS *ptMsg)
{
	if (IsOver(ptMsg))
	{
		dwPressed = 1;
		SoundInstCreateOrReuse(4, NULL, 0, 0, 0);
		return 1;
	}
	return 0;
}

int ButtonImplementation::OnMouseUp(_PARAMS *ptMsg)
{
	if (dwPressed)
	{
		if (IsOver(ptMsg))
		{
			dwPressed = 0;
			return (DWORD)pfnCallback();
		}
		field_2c = 0;
		dwPressed = 0;
	}
	return 0;
}

DWORD ButtonImplementation::OnChar(_PARAMS *ptMsg)
{
	if (dwEnterKey && !(ptMsg->dwLParam & 1073741824) && ptMsg->dwWParam == VK_RETURN)
		return (DWORD)pfnCallback();
	return 0;
}

DWORD ButtonImplementation::OnMouseMove(_PARAMS *ptMsg)
{
	return 0;
}

int ButtonImplementation::OnArrowDown(_PARAMS *ptMsg)
{
	return 0;
}

ButtonWrapper::~ButtonWrapper()
{
	if (ptInner)
		delete ptInner;
}

ButtonWrapper::ButtonWrapper(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer)
{
	ptInner = new ButtonImplementation(nX, nY, dwKind, pfnAnswer);
}


DWORD ButtonWrapper::OnMouseWheel(_PARAMS *ptMsg)
{
	return ptInner->OnMouseWheel(ptMsg);
}

DWORD ButtonWrapper::OnMouseMove(_PARAMS *ptMsg)
{
	return ptInner->OnMouseMove(ptMsg);
}

void ButtonWrapper::Draw(void)
{
	ptInner->Draw();
}

int ButtonWrapper::OnArrowRight(_PARAMS *ptMsg)
{
	return ptInner->OnArrowRight(ptMsg);
}

int ButtonWrapper::GetSelection(void)
{
	return ptInner->GetSelection();
}

int ButtonImplementation::OnArrowLeft(_PARAMS *ptMsg)
{
	return 0;
}

int ButtonImplementation::OnArrowUp(_PARAMS *ptMsg)
{
	return 0;
}

DWORD ButtonWrapper::SetEnterKey(DWORD dwArg)
{
	return ptInner->SetEnterKey(dwArg);
}
