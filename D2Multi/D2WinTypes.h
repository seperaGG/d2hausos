#ifndef D2RE_D2WIN_TYPES_H
#define D2RE_D2WIN_TYPES_H

#include <windows.h>
#include "D2MultiImports.h"
#include "D2Lang.h"

typedef struct D2CELFILE *HCELFILE;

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

typedef struct D2WINCONTROL D2WINCONTROL;
typedef struct _PARAMS _PARAMS;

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

typedef BOOL (__stdcall *PFNWINMSG)(_PARAMS *ptMsg);
typedef BOOL (__fastcall *PFNWINCONTROL)(D2WINCONTROL *ptControl);

struct D2WINCONTROL
{
 	int			eType;
 	HCELFILE	hCelFile;
 	DWORD		dwFlags;
 	int			nX;
 	int			nY;
 	int			nWidth;
 	int			nHeight;
 	PFNWINCONTROL	pfnDraw;
 	PFNWINCONTROL	pfnUpdate;
 	PFNWINMSG	pfnMouseDown;
 	PFNWINMSG	pfnMouseUp;
 	PFNWINMSG	pfnChar;
 	PFNWINMSG	pfnKey;
 	PFNWINMSG	pfnCallback;
 	PFNWINCONTROL	pfnHitTest;
 	D2WINCONTROL	*ptNextChild;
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

enum
{
	D2WINMSG_MESSAGE,
	D2WINMSG_COMMAND,
	D2WINMSG_KEYUP,
	D2WINMSG_KEYDOWN
};

#define NUM_COMPONENTS			16



struct TGFXINFO;

struct D2COMPOSITEUNIT
{
 	DWORD		dwFlags;
 	BYTE		bDirection;
 	BYTE		bNumDirections;
 	BYTE		unobserved_06[2];
 	int			nAnimPos;
 	int			nFrames;
 	int			nAnimRate;
 	int			nX;
 	int			nY;
 	DWORD		dwClassId;
 	DWORD		dwMode;
 	DWORD		dwWeaponClass;
 	BYTE		abColors[NUM_COMPONENTS];
 	DWORD		adwGearTokens[NUM_COMPONENTS];
 	DWORD		field_78[NUM_COMPONENTS];
 	TGFXINFO	*ptGfxInfo;
 	HCELFILE	hEmblemCelFile;
 	BYTE		bEmblemColorA;
 	BYTE		bEmblemColorB;
 	BYTE		unobserved_c2[2];
 	D2COMPOSITEUNIT	*ptNext;
 	D2COMPOSITEUNIT	*ptPrev;
 	Unicode		wszAccountName[64];
 	Unicode		wszCharacterName[64];
 	Unicode		wszBracedText[16];
 	Unicode		wszRealmName[32];
 	int			nLevel;
 	DWORD		dwProduct;
};

enum
{
	EDITBOX_PASSWORD = 1,
	EDITBOX_KEEPFOCUS = 2,
	EDITBOX_TABFILTER = 4,
	EDITBOX_MULTILINE = 8,
	EDITBOX_CHAR0E = 16,
	EDITBOX_CHARFF = 32
};

#define MAX_LIST_STRCHARS		256

struct D2WINLISTENTRY
{
 	DWORD		dwStringId;
 	BYTE		bChar;
 	BYTE		unobserved_05[3];
 	DWORD		dwKey;
 	PFNWINMSG	pfnCallback;
};


#define NUM_POPUP_ENTRIES		8

#define MAX_TEXTBOX_COLUMNS		5

enum
{
	TEXTBOX_SELECT = 1,
	TEXTBOX_CENTER = 2,
	TEXTBOX_SCROLLBAR = 4,
	TEXTBOX_KEEPSELECTED = 8,
	TEXTBOX_RIGHT = 16,
	TEXTBOX_NOWRAP = 32,
	TEXTBOX_MARQUEE = 64,
	TEXTBOX_ROLL = 128
};

struct D2WINTEXTBOXBAR
{
 	int			nX;
 	int			nY;
 	int			nHeight;
};

#endif
