#ifndef D2RE_D2WIN_TYPES_H
#define D2RE_D2WIN_TYPES_H

#include <windows.h>
#include "D2WinImports.h"
#include "D2Lang.h"

typedef struct D2CELFILE *HCELFILE;
typedef struct D2CEL D2CEL;

struct D2UNITINFO
{
 	DWORD		dwUnitToken;
 	DWORD		dwComponentToken;
 	DWORD		dwVariantToken;
 	DWORD		dwModeToken;
 	DWORD		dwWClassToken;
 	const char	*pszFileName;
};

struct D2CELCONTEXT
{
 	D2CEL		*hCel;
 	HCELFILE	hCelFile;
 	DWORD		dwFrame;
 	DWORD		dwDirection;
 	DWORD		field_10;
 	DWORD		dwCelsPerDirection;
 	DWORD		dwFlags;
 	BYTE		bUnitFlags;
 	BYTE		bComponent;
 	BYTE		unobserved_1e[2];
 	DWORD		dwUnitType;
 	DWORD		dwClassId;
 	DWORD		dwMode;
 	DWORD		dwOverlayClass;
 	D2UNITINFO	tUnitInfo;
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

struct D2WINANIMIMAGE : D2WINCONTROL
{
 	D2WINANIMSTATE	*ptStates;
 	int			nFrameDelay;
 	DWORD		dwStartTick;
 	int			nFrame;
 	int			eState;
 	DWORD		dwDrawMode;
 	PFNWINMSG	pfnHover;
 	BOOL		fAnimate;
};

struct D2WINBUTTON : D2WINCONTROL
{
 	DWORD		dwButtonFlags;
 	BOOL		fPressed;
 	BOOL		fMouseInside;
 	int			nClickFrames;
 	DWORD		dwKey;
 	int			nCelsPerState;
 	int			nDisabledCel;
 	int			nFirstCel;
 	DWORD		dwFont;
 	Unicode		wszText[256];
 	DWORD		dwColor;
 	PFNWINMSG	pfnHover;
 	BOOL		fLastHover;
 	DWORD		dwSecondStringId;
};

struct D2WINFONTDESC
{
 	DWORD		dwFont;
 	DWORD		dwColor;
};

struct D2WINACCOUNT
{
 	char		szName[50];
 	D2WINACCOUNT	*ptNext;
};

struct D2WINACCOUNTLIST : D2WINCONTROL
{
 	D2WINACCOUNT	*ptFirst;
 	D2WINACCOUNT	*ptSelected;
 	int			nTopIndex;
 	DWORD		field_4c;
 	D2WINFONTDESC	tFont;
};

typedef LRESULT (__stdcall *PFNWINDOWPROC)(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
typedef void (__cdecl *PFNWINQUIT)(void);

struct D2WINDOWDATA
{
 	POINT		tMouse;
 	HWND		field_08;
 	HCELFILE	field_0c;
 	DWORD		field_10;
 	int			field_14;
 	D2WINCONTROL	*field_18;
 	D2WINCONTROL	*field_1c;
 	int			deadChildrenLocked;
 	D2WINCONTROL	*field_24;
 	D2WINCONTROL	*field_28;
 	D2WINCONTROL	*field_2c;
 	D2WINCONTROL	*field_30;
 	PFNWINDOWPROC	field_34;
 	BOOL		field_38;
 	BOOL		field_3c;
 	BOOL		field_40;
 	BOOL		fDarken;
 	DWORD		unobserved_48;
 	PFNWINQUIT	field_4c;
};

extern D2WINDOWDATA sgtWindowData;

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
 	DWORD		dwCallback;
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

struct D2WINMSGENTRY
{
 	DWORD		eType;
 	DWORD		id;
 	PFNMSGHANDLER	pfnCallback;
};

#define NUM_COMPONENTS			16
#define COF_VERSION				20
#define CELFILE_NUMGAMEDIRECTIONS	64
#define MAXIMUM_NUMBER_OF_EXTRA_DATA_STRINGS	7

struct TCOFHEADER
{
 	BYTE		bNumLayers;
 	BYTE		bNumFrames;
 	BYTE		bNumDirections;
 	BYTE		bVersion;
 	DWORD		unobserved_04[5];
 	DWORD		dwAnimRate;
};
typedef TCOFHEADER *PTCOFHEADER;

struct TCOFLAYER
{
 	BYTE		bComponent;
 	BYTE		unobserved_01[4];
 	char		szWClass[4];
};

struct TCOFNODE
{
 	int			nRefCount;
 	DWORD		dwMode;
 	DWORD		dwClassId;
 	DWORD		dwWClassToken;
 	DWORD		dwFileSize;
 	BYTE		*lpbCofFile;
 	TCOFNODE	*ptNext;
 	TCOFNODE	*ptPrev;
};

struct TUNITCOFNODE
{
 	TCOFNODE	*ptCofNode;
 	TUNITCOFNODE	*ptNext;
};

struct TGFXINFO
{
 	TUNITCOFNODE	*ptCofNode;
};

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

struct D2COMPPALETTE
{
 	BYTE		aabShifts[21][256];
 	BYTE		unobserved_1500[84][256];
};

typedef struct D2WINEDITBOX D2WINEDITBOX;
typedef BOOL (__stdcall *PFNEDITKEY)(void *hChild, int nPos, char *pchKey);
typedef void (__stdcall *PFNEDITRETURN)(const Unicode *pwszText);
typedef BOOL (__stdcall *PFNEDITPOST)(_PARAMS *ptMsg);

enum
{
	EDITBOX_PASSWORD = 1,
	EDITBOX_KEEPFOCUS = 2,
	EDITBOX_TABFILTER = 4,
	EDITBOX_MULTILINE = 8,
	EDITBOX_CHAR0E = 16,
	EDITBOX_CHARFF = 32
};

struct D2WINEDITBOX : D2WINCONTROL
{
 	int			nTextMarginX;
 	int			nTextMarginY;
 	int			nMaxTextLength;
 	int			nFirstShown;
 	int			nLastShown;
 	int			nSelectionStart;
 	int			nSelectionEnd;
 	Unicode		wszText[256];
 	int			nCaretPos;
 	DWORD		dwEditBoxFlags;
 	PFNEDITRETURN	pfnEditReturn;
 	PFNEDITKEY	pfnEditKey;
 	PFNEDITPOST	pfnEditPost;
 	D2WINFONTDESC	tFont;
 	D2WINEDITBOX	*ptNextBox;
 	D2WINEDITBOX	*ptPrevBox;
 	BOOL		fMouseDown;
};

struct D2FONTGLYPH
{
 	WORD		wChar;
 	BYTE		unobserved_02;
 	BYTE		bWidth;
 	BYTE		unobserved_04[4];
 	WORD		wFrame;
 	BYTE		unobserved_0a[4];
};

struct D2FONTTABLE
{
 	BYTE		unobserved_00[8];
 	WORD		wNumGlyphs;
 	BYTE		bHeight;
 	BYTE		unobserved_0b;
};

struct D2FONT
{
 	HCELFILE	hCelFile;
 	void		*pTableFile;
 	D2FONTTABLE	*ptTable;
 	D2FONTGLYPH	*ptGlyphs;
 	DWORD		dwLastSelectTime;
};

struct D2WINFONTLINE
{
 	Unicode		*pwszText;
 	D2WINFONTLINE	*ptNext;
};

#define FONT_DWORDS_MAX			8
#define NUM_FONTS				14

struct D2WINHOTSPOT
{
 	int			nX;
 	int			nY;
 	int			nWidth;
 	int			nHeight;
 	PFNWINMSG	pfnCallback;
};

struct D2WINIMAGE : D2WINCONTROL
{
 	int			nCel;
 	DWORD		dwDrawMode;
 	D2WINHOTSPOT	*ptHotSpots;
};

struct D2CLIPRECT
{
 	int			nX1;
 	int			nX2;
 	int			nY1;
 	int			nY2;
};

struct D2WINFRAMEIMAGE : D2WINIMAGE
{
 	int			nEdgeX;
 	int			nEdgeY;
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

struct D2WINLISTITEM
{
 	Unicode		wszText[MAX_LIST_STRCHARS];
 	int			nTextWidth;
 	PFNWINMSG	pfnCallback;
 	int			nLeft;
 	int			nRight;
 	int			nTop;
 	int			nBottom;
 	BYTE		bChar;
 	BYTE		unobserved_219[3];
 	DWORD		dwKey;
 	D2WINLISTITEM	*ptNext;
};

struct D2WINLIST : D2WINCONTROL
{
 	DWORD		dwFont;
 	int			nLineHeight;
 	int			nLinePadding;
 	int			nTopIndex;
 	int			nNumItems;
 	int			nSelectedIndex;
 	int			nMaxLineOffset;
 	int			nPentagramFrame;
 	int			nMaxTextWidth;
 	D2WINLISTITEM	*ptFirst;
 	D2WINLISTITEM	*ptSelected;
};

typedef void (__cdecl *PFNPOPUPCHOICE)(void);

struct D2WINPOPUPENTRY
{
 	Unicode		wszText[64];
 	PFNPOPUPCHOICE	pfnCallback;
};

#define NUM_POPUP_ENTRIES		8

struct D2WINPOPUP : D2WINCONTROL
{
 	int			nNumEntries;
 	D2WINPOPUPENTRY	atEntries[NUM_POPUP_ENTRIES];
 	int			nHoverIndex;
};

struct D2WINPROGRESSBAR : D2WINCONTROL
{
 	float		flFilledPart;
};

struct D2WINSCROLLBAR : D2WINCONTROL
{
 	BOOL		fUpHeld;
 	BOOL		fDownHeld;
 	int			nMaxValue;
 	int			nValue;
 	int			nPageStep;
 	D2WINCONTROL	*ptTextBox;
 	BOOL		fDragging;
 	PFNWINMSG	pfnScroll;
};

struct D2WINSMACKFILE
{
 	BYTE		unobserved_00[884];
 	DWORD		dwFrameNum;
};

struct D2SMACKVIDEO
{
 	D2WINSMACKFILE	*ptSmack;
 	void		*pData;
 	int			nX;
 	int			nY;
};

struct D2WINSMACK : D2WINCONTROL
{
 	char		szFile[256];
 	D2SMACKVIDEO	tView;
};

#define MAX_TEXTBOX_COLUMNS		5

struct D2WINTEXTLINE
{
 	Unicode		*szText[MAX_TEXTBOX_COLUMNS];
 	DWORD		dwColor;
 	BYTE		bBroken;
 	BYTE		unobserved_19[3];
 	D2WINTEXTLINE	*ptNext;
};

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

struct D2WINTEXTBOX : D2WINCONTROL
{
 	int			nTextMarginX;
 	int			nTextMarginY;
 	D2WINTEXTLINE	*ptFirstLine;
 	D2WINTEXTLINE	*ptLastLine;
 	D2WINTEXTLINE	*ptTopLine;
 	int			nNumLines;
 	int			nTopLine;
 	DWORD		dwTextBoxFlags;
 	int			nSelectedNum;
 	int			nNumColumns;
 	int			anColumnX[MAX_TEXTBOX_COLUMNS];
 	DWORD		adwColumnAlign[MAX_TEXTBOX_COLUMNS];
 	D2WINSCROLLBAR	*ptScrollbar;
 	D2WINFONTDESC	tFont;
 	int			nScrollOffset;
 	int			nBrokenLineSpacing;
 	int			nLineSpacing;
};

struct D2WINTEXTBOXBAR
{
 	int			nX;
 	int			nY;
 	int			nHeight;
};

struct D2WINTIMER : D2WINCONTROL
{
 	int			nInterval;
 	DWORD		dwStartTick;
};

#endif
