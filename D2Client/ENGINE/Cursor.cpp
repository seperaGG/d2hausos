#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\ENGINE\\Cursor.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

static int sgnCursorX = 320;
static int sgnCursorY = 240;
UNIT *sgptCursorItem;
static DWORD sgtCursorBlock[15];
typedef HCELFILE T_sgahCursorCel[NUM_CURSORS];
#define sgahCursorCel (*(T_sgahCursorCel *)((BYTE *)&sgtCursorBlock + 0))
typedef int T_sgnCursorType;
#define sgnCursorType (*(T_sgnCursorType *)((BYTE *)&sgtCursorBlock + 28))
typedef int T_sgnCursorFrame;
#define sgnCursorFrame (*(T_sgnCursorFrame *)((BYTE *)&sgtCursorBlock + 32))
typedef WORD T_sgw10168198;
#define sgw10168198 (*(T_sgw10168198 *)((BYTE *)&sgtCursorBlock + 36))
typedef DWORD T_sgdwCursorTick;
#define sgdwCursorTick (*(T_sgdwCursorTick *)((BYTE *)&sgtCursorBlock + 40))
typedef DWORD T_sgdwCursorState;
#define sgdwCursorState (*(T_sgdwCursorState *)((BYTE *)&sgtCursorBlock + 44))
typedef int T_sgnCursorHeight;
#define sgnCursorHeight (*(T_sgnCursorHeight *)((BYTE *)&sgtCursorBlock + 48))
typedef int T_sgnCursorWidth;
#define sgnCursorWidth (*(T_sgnCursorWidth *)((BYTE *)&sgtCursorBlock + 52))
typedef int T_sgnCursorLeft;
#define sgnCursorLeft (*(T_sgnCursorLeft *)((BYTE *)&sgtCursorBlock + 56))
DWORD sgdwBytesReceived = 0;
DWORD sgdwMsgBytes = 0;
DWORD sgdwBuffersReceived = 0;
DWORD sgdwMsgCount = 0;
DWORD sgdwBigBuffers = 0;
BOOL sgfCursorShown = 0;

static void __stdcall CursorOnMouseMove(_PARAMS *ptMsg);
static void __stdcall CursorOnNcMouseMove(_PARAMS *ptMsg);
void __stdcall CursorOnButtonUp(_PARAMS *ptMsg);
static __inline void __cdecl CursorUpdateDrawPicture(void);
static void __cdecl CursorDrawBuySell(void);
static int __fastcall CursorGetAnimLength(int Type);
static void __fastcall CursorAdvancePicture(void);
void __fastcall CursorSetPos(int nX, int nY);

CLIENTMSGHANDLER sgatCursorHandlers[3] =
{
	{ 0, WM_MOUSEMOVE, CursorOnMouseMove },
	{ 0, 160, CursorOnNcMouseMove },
	{ 0, WM_LBUTTONUP, CursorOnButtonUp },
};

CURSORDATA sgatCursors[NUM_CURSORS] =
{
	{ 0, 0, 1, 0, 1, CursorUpdateDrawPicture, "Gaunt" },
	{ 1, 0, 8, 0, 1, CursorUpdateDrawPicture, "grasp" },
	{ 1, 0, 8, 64, 1, CursorUpdateDrawPicture, "ohand" },
	{ 1, 1, 8, 32, 1, CursorUpdateDrawPicture, "orotate" },
	{ 1, 1, 8, 64, 1, CursorUpdateDrawPicture, "ppress" },
	{ 1, 1, 8, 64, 1, CursorUpdateDrawPicture, "protate" },
	{ 0, 0, 1, 0, 0, CursorDrawBuySell, "buysell" },
};
int nCursorTableSize = 7;
int sgan1011b0f0[32][2] =
{
	{ 0, 0 }, { -1, 0 }, { -1, -1 }, { -2, -1 },
	{ -2, -2 }, { -2, -1 }, { -3, -1 }, { -4, -1 },
	{ -4, 0 }, { -3, 0 }, { -3, 1 }, { -3, 2 },
	{ -2, 2 }, { -1, 2 }, { -1, 1 }, { -1, 0 },
	{ 0, 0 }, { 1, 0 }, { 1, -1 }, { 1, -2 },
	{ 2, -2 }, { 3, -2 }, { 3, -1 }, { 3, 0 },
	{ 4, 0 }, { 3, 0 }, { 3, 1 }, { 2, 1 },
	{ 2, 2 }, { 1, 2 }, { 1, 1 }, { 0, 1 },
};
int sgn1011b1f0 = 32;
int sgn1011b1f4 = 1;

void __fastcall CursorNoOpFirst(void)
{
}

void __fastcall CursorNoOpSecond(void)
{
}

static void __stdcall CursorOnMouseMove(_PARAMS *ptMsg)
{
	int nWidth;
	int nHeight;
	BOOL fMove;

	sgnCursorX = LOWORD(ptMsg->dwLParam);
	sgnCursorY = ptMsg->dwLParam >> 16;
	D2GfxWindowGetScreenSize(&nWidth, &nHeight);
	nWidth--;
	nHeight--;
	if (D2GfxTestDisplayTypeGlideOrUp() && !ErrorManagerIsInError())
	{
		fMove = FALSE;
		if (sgnCursorX > nWidth)
		{
			sgnCursorX = nWidth;
			fMove = TRUE;
		}
		if (sgnCursorY > nHeight)
		{
			sgnCursorY = nHeight;
			fMove = TRUE;
		}
		if (fMove)
		{
			CursorSetPos(sgnCursorX, sgnCursorY);
			return;
		}
	}
	D2GfxWindowHideCursor(1);
	sgdwCursorTick = GetTickCount();
	if (sgdwCursorState == 4 || sgdwCursorState == 2)
	{
		sgdwCursorState = 3;
		sgnCursorType = 2;
		sgnCursorFrame = 0;
		sgnCursorFrame = CursorGetAnimLength(sgnCursorType) - 256;
	}
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}

static void __stdcall CursorOnNcMouseMove(_PARAMS *ptMsg)
{
	if (ptMsg->dwWParam == HTCAPTION)
		D2GfxWindowHideCursor(0);
	ptMsg->dwHandled = 0;
	ptMsg->dwResult = 0;
}

void __stdcall CursorOnButtonDown(_PARAMS *ptMsg)
{
	sgnCursorX = LOWORD(ptMsg->dwLParam);
	sgnCursorY = ptMsg->dwLParam >> 16;
	sgdwCursorTick = GetTickCount();
	if (sgdwCursorState != 5 && sgatCursors[sgnCursorType].fPressAnim)
	{
		sgdwCursorState = 5;
		sgnCursorType = 4;
		sgnCursorFrame = 0;
	}
	ptMsg->dwHandled = 0;
}

void __stdcall CursorOnButtonUp(_PARAMS *ptMsg)
{
	sgnCursorX = LOWORD(ptMsg->dwLParam);
	sgnCursorY = ptMsg->dwLParam >> 16;
	sgdwCursorTick = GetTickCount();
	if (sgdwCursorState == 5)
	{
		sgnCursorType = 5;
		sgdwCursorState = 1;
		sgnCursorFrame = 0;
	}
	ptMsg->dwHandled = 0;
}

void __fastcall CursorSetShown(BOOL fShown)
{
	sgfCursorShown = fShown;
}

void __fastcall CursorSetBuySellItem(UNIT *hItem, DWORD dwCursorFrame)
{
	sgptCursorItem = hItem;
	sgnCursorType = 6;
	sgnCursorFrame = (int)dwCursorFrame;
	sgdwCursorState = 6;
}

int __fastcall CursorGetFrame(void)
{
	return sgnCursorFrame;
}

void __fastcall CursorSetBuySell(DWORD dwCursorFrame, BOOL fArg2)
{
	sgptCursorItem = NULL;
	sgnCursorType = 6;
	sgnCursorFrame = (int)dwCursorFrame;
	sgdwCursorState = (fArg2 != 0) + 7;
}

void __fastcall CursorSetHeldItem(UNIT *hItem)
{
	sgptCursorItem = hItem;
	if (!hItem)
	{
		sgdwCursorState = 1;
		sgnCursorType = 5;
		sgnCursorFrame = 0;
		return;
	}
	sgnCursorType = 5;
	sgnCursorFrame = 0;
	sgdwCursorState = 4;
	return;
}

UNIT * __fastcall CursorGetHeldItem(void)
{
	return sgptCursorItem;
}

BOOL __fastcall CursorInit(int nWidth, int nHeight, int nLeft)
{
	char szPath[80];
	int i;

	sgnCursorWidth = nWidth;
	sgnCursorHeight = nHeight;
	sgnCursorLeft = nLeft;
	WndProcRegister(D2GfxWindowGetHandle(), sgatCursorHandlers, 3);
	for (i = 0; i < NUM_CURSORS; i++)
	{
		wsprintfA(szPath, "%s\\UI\\CURSOR\\%s", "DATA\\GLOBAL", sgatCursors[i].pszName);
		sgahCursorCel[i] = ArchiveLoadCel(szPath, 0);
	}
	sgfCursorShown = TRUE;
	sgdwCursorState = 1;
	sgnCursorType = 5;
	sgnCursorFrame = 0;
	sgw10168198 = 0;
	sgdwCursorTick = GetTickCount();
	return TRUE;
}

void __fastcall CursorShutdown(void)
{
	int i;

	WndProcUnregister(D2GfxWindowGetHandle(), sgatCursorHandlers, 3);
	sgfCursorShown = FALSE;
	for (i = 0; i < NUM_CURSORS; i++)
	{
		if (sgahCursorCel[i])
		{
			ArchiveFreeCel(sgahCursorCel[i]);
			sgahCursorCel[i] = NULL;
		}
	}
}

static BOOL __fastcall CursorTestAnimated(int Type)
{
#line 133
	D2ASSERT(NUM_CURSORS == nCursorTableSize);
#line 134
	D2ASSERT(Type < NUM_CURSORS);
	return sgatCursors[Type].fAnimated;
}

static void __fastcall CursorDrawPicture(void)
{
	D2CELCONTEXT tCelContext;
	int nX = sgnCursorX + sgnCursorLeft;
	int nY = sgnCursorY;
	int i;

	if (nY < 0)
		nY = 0;
	else if (nY > sgnCursorHeight - 1)
		nY = sgnCursorHeight - 1;
	if (nX < sgnCursorLeft)
		nX = sgnCursorLeft;
	else if (nX > sgnCursorWidth - sgnCursorLeft - 1)
		nX = sgnCursorWidth - sgnCursorLeft - 1;
	for (i = 0; i < (int)(sizeof tCelContext / sizeof(DWORD)); i++)
		((DWORD *)&tCelContext)[i] = 0;
	tCelContext.hCelFile = (HCELFILE)sgahCursorCel[sgnCursorType];
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = sgnCursorFrame >> 8;
	D2GfxScaleDrawCel(&tCelContext, nX, nY, -1, 5, 0);
}

static __inline void __cdecl CursorUpdateDrawPicture(void)
{
	CursorDrawPicture();
	CursorAdvancePicture();
}

static int __fastcall CursorGetAnimLength(int Type)
{
#line 155
	D2ASSERT(NUM_CURSORS == nCursorTableSize);
#line 156
	D2ASSERT(Type < NUM_CURSORS);
	return sgatCursors[Type].nFrames << 8;
}

static void __fastcall CursorStepForward(void)
{
	UNIT *hPlayer = UnitGetPlayer();

	if (!hPlayer)
		return;
	if (sgdwCursorState == 1)
	{
		if ((int)SeedRand(&hPlayer->tSeed, 64) < 16)
			sgnCursorFrame += 32;
	}
	else
		sgnCursorFrame += sgatCursors[sgnCursorType].nFrameStep;
	if (sgnCursorFrame < CursorGetAnimLength(sgnCursorType))
		return;
	if (sgatCursors[sgnCursorType].fLoop)
	{
		sgnCursorFrame -= CursorGetAnimLength(sgnCursorType);
		return;
	}
	if (sgdwCursorState == 2)
	{
		sgnCursorType = 3;
		sgnCursorFrame = 0;
		sgdwCursorState = 4;
		return;
	}
	if (sgdwCursorState == 5)
	{
		sgdwCursorState = 1;
		sgnCursorType = 5;
		sgnCursorFrame = 0;
		return;
	}
#line 492
	D2ASSERT(0);
}

static void __fastcall CursorStepBackward(void)
{
	int nLength;

	sgnCursorFrame -= 64;
	if (sgnCursorFrame >= 0)
		return;
	if (sgatCursors[sgnCursorType].fLoop)
	{
		nLength = CursorGetAnimLength(sgnCursorType);
		sgnCursorFrame -= nLength;
		return;
	}
	sgdwCursorState = 1;
	sgnCursorType = 5;
	sgnCursorFrame = 0;
}

static void __fastcall CursorCheckIdle(void)
{
	if (sgdwCursorState == 1 && sgdwCursorTick + 5000 < GetTickCount())
	{
		sgnCursorFrame = 0;
		sgdwCursorState = 2;
		sgnCursorType = 2;
	}
}

static void __fastcall CursorAdvancePicture(void)
{
	if (CursorTestAnimated(sgnCursorType))
	{
		if (sgdwCursorState != 3)
			CursorStepForward();
		else
			CursorStepBackward();
	}
	CursorCheckIdle();
}

static void __cdecl CursorDrawBuySell(void)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof tCelContext);
	tCelContext.hCelFile = (HCELFILE)sgahCursorCel[6];
	tCelContext.dwFrame = sgnCursorFrame;
	tCelContext.dwDirection = 0;
	int nX = sgnCursorX + sgnCursorLeft;
	int nY = sgnCursorY + 33;
	D2GfxScaleDrawCel(&tCelContext, nX, nY, -1, 5, 0);
}

void __fastcall CursorDraw(void)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	DWORD dwHeight;

	if (!sgfCursorShown)
		return;
	if (sgptCursorItem && sgptCursorItem->eType == UNIT_ITEM && (int)sgdwCursorState < 6 && (int)sgdwCursorState < 8)
	{
		memset(&tCelContext, 0, sizeof(tCelContext));
		if (!GFXUTILUnitGetCelContext(&tCelContext, sgptCursorItem, 0, 0, 0, &dwOut, 1, (DWORD)-1))
			return;
		if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
			return;
#line 634
		D2ASSERT(tCelContext.hCel);
		dwHeight = D2CMPCelGetHeight(tCelContext.hCel);
		GfxItemDrawInPanel(sgptCursorItem, sgnCursorX - (int)(D2CMPCelGetWidth(tCelContext.hCel) >> 1) + sgnCursorLeft, sgnCursorY - (int)(dwHeight >> 1));
		return;
	}
	sgatCursors[sgnCursorType].pfnDraw();
}

void __fastcall CursorDrawAllPictures(void)
{

	DWORD dwOut;
	DWORD dwHeight;

	if (!sgfCursorShown)
		return;
	if (sgptCursorItem && sgptCursorItem->eType == UNIT_ITEM)
	{ D2CELCONTEXT tCelContext;
		memset(&tCelContext, 0, sizeof(tCelContext));
		if (!GFXUTILUnitGetCelContext(&tCelContext, sgptCursorItem, 0, 0, 0, &dwOut, 1, (DWORD)-1))
			return;
		if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
			return;
#line 696
		D2ASSERT(tCelContext.hCel);
		dwHeight = D2CMPCelGetHeight(tCelContext.hCel);
		GfxItemDrawInPanel(sgptCursorItem, sgnCursorX - (int)(D2CMPCelGetWidth(tCelContext.hCel) >> 1) + sgnCursorLeft, sgnCursorY - (int)(dwHeight >> 1));
		return;
	}
	if (sgnCursorType < NUM_CURSORS)
		CursorUpdateDrawPicture();
}

DWORD __fastcall CursorGetX(void)
{
	return (DWORD)sgnCursorX;
}

DWORD __fastcall CursorGetY(void)
{
	return (DWORD)sgnCursorY;
}

void __fastcall CursorSetPos(int nX, int nY)
{
	SetCursorPos(nX, nY);
	sgnCursorX = nX;
	sgnCursorY = nY;
}

void __fastcall CursorSetGameAreaPos(int nX, int nY)
{
	RECT tRect;

#line 780
	D2ASSERT(nX >= 0);
#line 781
	D2ASSERT(nY >= 0);
	if (!D2GfxWindowTestFullScreen())
	{
		GetWindowRect(D2GfxWindowGetHandle(), &tRect);
		int nScreenY = GetSystemMetrics(SM_CYCAPTION) + tRect.top + nY;
		int nScreenX = GetSystemMetrics(SM_CXDLGFRAME) + tRect.left + nX;
		SetCursorPos(nScreenX, nScreenY);
		sgnCursorY = nY;
		sgnCursorX = nX;
		return;
	}
	SetCursorPos(nX, nY);
	sgnCursorY = nY;
	sgnCursorX = nX;
}

int sgnCursorFrameMs = 1000 / sgn1011b1f4;

void __fastcall GfxDrawFrameNoOp(int nUnused1, int nUnused2)
{
	(void)nUnused1;
	(void)nUnused2;
}

DWORD __fastcall CursorGetState(void)
{
	return sgdwCursorState;
}
