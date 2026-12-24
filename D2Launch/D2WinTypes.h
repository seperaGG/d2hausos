#ifndef D2RE_D2WIN_TYPES_H
#define D2RE_D2WIN_TYPES_H

/* What D2Launch uses of D2Win's structures (D2Win/D2WinTypes.h) */
#include <windows.h>
#include "D2LaunchImports.h"

/* Bnclient's gateway list; members at +8 / +0xc from their use. */
class BNGatewayAccess
{
public:
	DWORD unobserved_00[2];
	int nCount;
	int nCurrent;
	char * __stdcall Name(int nGateway);
	char * __stdcall Realm(int nGateway);
	void __stdcall SetCurGateway(int nGateway);
};

enum
{
	D2WIN_EDITBOX = 1,
	D2WIN_IMAGE = 2,
	D2WIN_ANIMIMAGE = 3,
	D2WIN_TEXTBOX = 4,
	D2WIN_SCROLLBAR = 5,
	D2WIN_BUTTON = 6,
	D2WIN_LIST = 7,
	D2WIN_TIMER = 8,
	D2WIN_SMACK = 9,
	D2WIN_PROGRESSBAR = 10,
	D2WIN_POPUP = 11,
	D2WIN_ACCOUNTLIST = 12
};

struct _PARAMS
{
 	D2WINCONTROL	*window;
 	DWORD		dwMessage;
 	DWORD		dwWParam;
 	DWORD		dwLParam;
 	DWORD		unobserved_10[2];
 	DWORD		dwHandled;
 	DWORD		dwResult;
};

struct D2WINANIMSTATE
{
 	HCELFILE	*phCelFile;
 	HCELFILE	*phCelFile2;
 	DWORD		dwDrawMode2;
 	int			nFrameDelay;
};

enum
{
	ANIMSTATE_IDLE,
	ANIMSTATE_OVER,
	ANIMSTATE_SELECTING,
	ANIMSTATE_SELECTED,
	ANIMSTATE_DESELECTING
};

struct D2WINFONTDESC
{
 	DWORD		dwFont;
 	DWORD		dwColor;
};

struct D2WIN_STRUCT
{
 	int			eType;
 	int			nX;
 	int			nY;
 	DWORD		dwWidth;
 	DWORD		dwHeight;
 	DWORD		field_14;
 	DWORD		field_18;
 	HCELFILE	*phCelFile;
 	PFNWINMSG	pfnCallback;
 	DWORD		field_24;
 	DWORD		field_28;
 	DWORD		dwFlags;
};

struct D2WINTEXTBOXBAR
{
 	int			nX;
 	int			nY;
 	int			nHeight;
};

#endif
