#ifndef D2RE_D2WIN_H
#define D2RE_D2WIN_H

#include "D2WinTypes.h"

HD2ARCHIVE __fastcall D2WinArchiveGetArchive(void);
DWORD __fastcall D2WinFontSet(DWORD eFont);
int __fastcall D2WinFontGetTextWidthN(const Unicode *pwszText, int nCount);
int __fastcall D2WinFontGetTextWidth(const Unicode *pwszText);
DWORD __fastcall D2WinFontGetHeight(void);
void __fastcall D2WinFontDrawText(const Unicode *pwszText, int nX, int nY, DWORD dwColor, BOOL fCenter);
void __fastcall D2WinFontDrawTextWithMode(const Unicode *pwszText, int nX, int nY, DWORD dwColor, BOOL fCenter, DWORD dwDrawMode);
void __fastcall D2WinFontGetTextSize(const Unicode *pwszText, int *pnWidth, int *pnHeight);
void __fastcall D2WinFontDrawFramedText(const Unicode *pwszText, int nX, int nY, DWORD dwRectColor, DWORD dwRectMode, DWORD dwColor);
BOOL __fastcall D2WinFontIsValidChar(char chChar);

BOOL __stdcall D2WinMainAddChild(D2WINCONTROL *ptControl);
DWORD __stdcall D2WinMainFreeChild(D2WINCONTROL *ptControl);
BOOL __stdcall D2WinSetKeyFocus(void *ptControl);
D2WINCONTROL *__fastcall D2WinGetKeyFocus(void);
BOOL __stdcall D2WinMouseInRect(const RECT *ptRect);
BOOL __fastcall D2WinIsMouseDown(void);
D2WINCONTROL *__fastcall D2WinMainGetInputChild(void);

BOOL __fastcall D2WinPaletteSetAct(BYTE bAct);
DWORD __fastcall D2WinPaletteRefresh(BOOL fTimed);
BYTE __stdcall D2WinPaletteGetColor(BYTE dwRed, BYTE dwGreen, BYTE dwBlue);

BOOL __fastcall PopupIsOpen(void);
BOOL __stdcall PopupOnClick(_PARAMS *ptMsg);
DWORD __fastcall D2WinPopupDestroy(void);

D2WINPROGRESSBAR *__fastcall D2WinProgressBarCreate(int nX, int nY, int nWidth, int nHeight);
DWORD __fastcall D2WinProgressBarDestroy(void *hChild);
D2WINSCROLLBAR *__fastcall D2WinScrollbarCreate(int nX, int nY, int nWidth, int nHeight, HCELFILE hCelFile, PFNWINMSG pfnCallback);
DWORD __fastcall D2WinScrollbarDestroy(void *hChild);

extern "C" int __fastcall D2WinScrollbarGetMaxValue(void *hChild);
BOOL __fastcall D2WinScrollbarOnWheel(_PARAMS *ptMsg, D2WINSCROLLBAR *ptScrollbarData, int nDelta);
BOOL __fastcall D2WinButtonOnWheel(D2WINBUTTON *ptBtnData, int nDelta);
BOOL __fastcall D2WinScrollbarSetMaxValue(void *hChild, int nMaxValue);
BOOL __fastcall D2WinScrollbarSetValue(void *hChild, int nValue);
int __fastcall D2WinScrollbarGetValue(void *hChild);
BOOL __fastcall D2WinScrollbarSetTextBox(void *hChild, void *ptTextBox);
BOOL __fastcall D2WinScrollbarSetScrollProc(D2WINSCROLLBAR *ptScrollbarData, PFNWINMSG pfnScroll);
void __fastcall D2WinScrollbarSetPageStep(void *hChild, int nPageStep);
int __fastcall D2WinScrollbarGetPageStep(void *hChild);

D2WINSMACK *__fastcall D2WinSmackCreate(int nX, int nY, int nWidth, int nHeight, PFNWINMSG pfnCallback);
DWORD __fastcall D2WinSmackDestroy(void *hChild);
D2WINTEXTBOX *__fastcall D2WinTextBoxCreate(int nX, int nY, int nWidth, int nHeight, int nMarginX, int nMarginY, HCELFILE hCelFile, PFNWINMSG pfnCallback, DWORD dwTextFlags, D2WINFONTDESC *ptFont, D2WINTEXTBOXBAR *ptBar);
DWORD __fastcall D2WinTextBoxDestroy(void *hChild);
BOOL __fastcall D2WinTextBoxSetTop(void *hChild, int nLine);
D2WINTIMER *__fastcall TimerCreate(int nDelay, PFNWINMSG pfnCallback);
DWORD __fastcall D2WinTimerDestroy(void *hChild);

HCELFILE __fastcall D2WinArchiveLoadCel(const char *pszName, DWORD eType);
void __fastcall D2WinArchiveFreeCel(HCELFILE hCelFile);

void __fastcall D2WinRegisterMessage(HWND hWnd, DWORD eType, DWORD id, PFNMSGHANDLER pfnCallback);
void __fastcall D2WinUnregisterMessage(HWND hWnd, DWORD eType, DWORD id, PFNMSGHANDLER pfnCallback);

#endif
