#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\text.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
#include "D2Common.imports.h"
#include "D2gfx.imports.h"
#include "D2sound.imports.h"
#include "StormAll.imports.h"
#pragma pack(push, 1)

struct TEXTBOX
{
 	TEXTLINE	*ptLines;
 	DWORD		dwLines;
 	DWORD		dwScroll;
 	DWORD		dwRate;
 	WORD		wWidth;
 	WORD		wHeight;
 	WORD		wRate;
 	DWORD		dwState;
 	DWORD		dwLastTime;
 	DWORD		dwStartTime;
 	DWORD		dwFrameTime;
 	DWORD		dwFrameSum;
 	WORD		wFrames;
};

struct TEXTMSG
{
 	WORD		*apwszTexts[6];
 	WORD		wTexts;
 	DWORD		dwColor;
 	DWORD		dwEndTick;
 	TEXTMSG		*ptNext;
};

struct GLOBALMESSAGELIST
{
 	TEXTMSG		*ptHead;
 	WORD		wCount;
};

struct TEXTSTATE
{
 	DIALOG		*pDialog;
 	ListBoxWrapper	*ptWidget;
 	BYTE		unobserved_08[4];
 	BOOL		fScrollEnded;
 	BOOL		fScrolling;
 	BOOL		fPopup;
 	BOOL		bDisplayingStaticInfo;
 	BYTE		unobserved_1c[4];
 	int			nPopupX;
 	int			nPopupY;
 	BYTE		unobserved_28[8];
 	DWORD		field_30;
 	GLOBALMESSAGELIST	GlobalMessageDisplayList;
 	GLOBALMESSAGELIST	QuickMessageDisplayList;
 	GLOBALMESSAGELIST	tList3;
 	DWORD		dwDisplayBeta;
 	DWORD		dwScrollShown;
 	BYTE		unobserved_4e[4];
 	DWORD		dwUnitId;
 	BOOL		fHasUnit;
 	DWORD		dwFrame;
 	WORD		wString;
 	RECT		rcView;
 	int			nRects;
 	ITEMSTXT	*ptScrollItem;
 	DWORD		dwTick;
 	DWORD		dwSendQuestEvent;
 	WORD		wObjectClassId;
 	DWORD		dwAtBottom;
 	BYTE		bHasKeptUnit;
 	DWORD		dwKeptUnitId;
 	DWORD		dwButtonDown;
 	DWORD		dwRuneTick;
 	DWORD		dwRuneStep;
 	DWORD		dwSoundInst;
};

#pragma pack(pop)

struct TEXTPOPUP
{
 	TEXTBOX	*pParsedText;
 	DWORD		dwEndTick;
};

struct TEXTKEY
{
 	WORD		wKey;
 	WORD		wString;
};

struct TEXTSPEECH
{
 	WORD		wSound;
 	WORD		wNumber;
};

static RECT sgatTextRects[16] = { 0 };
static TEXTBOX *sgpTextNodeScrolling = NULL;
typedef TEXTSTATE T_sgTextState;
static TEXTSTATE sgtTextStateBlock = { 0 };
#define sgTextState (*(T_sgTextState *)((BYTE *)&sgtTextStateBlock + 0))
static TEXTPOPUP sgPopup = { 0 };
static DWORD sgdwText10143340 = 0;
static WORD sgawTextRunes[6] = { 0 };
static DWORD sgdwText10143350 = 0;
static DWORD sgdwTextUnused10143354 = 0;
static PFNTEXTDONE sgpfnTextDone = NULL;
static DWORD sgdwTextDoneContext = 0;
static DWORD sgdwTextSound = 0;
static BOOL sgfText10143364 = 0;
static BOOL sgfTextRegistered = 0;
static DWORD sgadwTextUnused1014336c[1] = { 0 };
static HCELFILE sghTextCel10143374 = NULL;
static HCELFILE sghTextCel10143378 = NULL;
static HCELFILE sghTextCel1014337c = NULL;
static HCELFILE sghTextCel10143380 = NULL;
static int sgnTextBoxY = 12;
static int sgnTextBoxX = 155;
void __stdcall UITextOnRButtonUp(_PARAMS *ptMsg);
void __stdcall UITextOnButtonDown(_PARAMS *ptMsg);
void __stdcall UITextEndOnInput(_PARAMS *ptMsg);
void __stdcall UITextOnChar(_PARAMS *ptMsg);
void __stdcall UITextOnSysKeyDown(_PARAMS *ptMsg);

static CLIENTMSGHANDLER sgatTextHandlers[7] =
{
	{ 0, WM_RBUTTONUP, UITextOnRButtonUp },
	{ 0, WM_RBUTTONDOWN, UITextOnButtonDown },
	{ 0, WM_LBUTTONDOWN, UITextOnButtonDown },
	{ 3, VK_ESCAPE, UITextEndOnInput },
	{ 3, VK_SPACE, UITextEndOnInput },
	{ 0, WM_CHAR, UITextOnChar },
	{ 0, WM_SYSKEYDOWN, UITextOnSysKeyDown },
};

static int sgtTextSignBlock[9] = { 1, 1, -1, 1, 1, -1, -1, -1, 8 };
typedef int T_sganTextSigns[8];
#define sganTextSigns (*(T_sganTextSigns *)((BYTE *)&sgtTextSignBlock + 0))
typedef int T_sgnTextSigns;
#define sgnTextSigns (*(T_sgnTextSigns *)((BYTE *)&sgtTextSignBlock + 32))
static struct
{
	TEXTKEY atTextKeys[421];
	int nTextKeys;
	POINT RunePos[5];
	POINT atTextRuneGlow[5];
	DWORD adwTextRuneStart[5];
	BYTE field_724[1280];
	TEXTSPEECH *apTextSpeech[5];
} sgtTextDataBlock =
{
	{
		{ 64, 3714 },
		{ 'A', 3714 },
		{ 'B', 3714 },
		{ 'C', 3714 },
		{ 'D', 3714 },
		{ 'E', 3714 },
		{ 'F', 3714 },
		{ 'G', 3714 },
		{ 'H', 3714 },
		{ 'I', 3714 },
		{ 'J', 3714 },
		{ 'K', 3714 },
		{ 'L', 3714 },
		{ 'M', 3714 },
		{ 'N', 3714 },
		{ 'O', 3714 },
		{ 'P', 3714 },
		{ 'Q', 3715 },
		{ 'R', 3715 },
		{ 'S', 3715 },
		{ 'T', 3715 },
		{ 'U', 3715 },
		{ 'V', 3715 },
		{ 'W', 3715 },
		{ 'X', 3715 },
		{ 'Y', 3715 },
		{ 'Z', 3715 },
		{ VK_LWIN, 3715 },
		{ VK_RWIN, 3715 },
		{ VK_APPS, 3715 },
		{ 94, 3715 },
		{ 95, 3715 },
		{ VK_NUMPAD0, 3715 },
		{ VK_NUMPAD1, 3717 },
		{ VK_NUMPAD2, 3717 },
		{ VK_NUMPAD3, 3717 },
		{ VK_NUMPAD4, 3717 },
		{ VK_NUMPAD5, 3717 },
		{ VK_NUMPAD6, 3717 },
		{ VK_NUMPAD7, 3717 },
		{ VK_NUMPAD8, 3717 },
		{ VK_NUMPAD9, 3717 },
		{ VK_MULTIPLY, 3717 },
		{ VK_ADD, 3717 },
		{ VK_SEPARATOR, 3717 },
		{ VK_SUBTRACT, 3717 },
		{ VK_DECIMAL, 3717 },
		{ VK_DIVIDE, 3717 },
		{ VK_F1, 3717 },
		{ VK_F2, 3717 },
		{ VK_F3, 3717 },
		{ VK_F4, 3717 },
		{ VK_F5, 3717 },
		{ VK_F6, 3717 },
		{ VK_F7, 3717 },
		{ VK_F8, 3717 },
		{ VK_F9, 3717 },
		{ VK_F10, 3717 },
		{ VK_F11, 3717 },
		{ VK_F12, 3717 },
		{ VK_F15, 3717 },
		{ VK_F13, 3717 },
		{ VK_F14, 3717 },
		{ VK_F16, 3718 },
		{ VK_F17, 3718 },
		{ VK_F18, 3718 },
		{ VK_F19, 3718 },
		{ VK_F20, 3718 },
		{ VK_F21, 3718 },
		{ VK_F22, 3718 },
		{ VK_F23, 3718 },
		{ VK_F24, 3718 },
		{ 136, 3718 },
		{ 137, 3718 },
		{ 138, 3718 },
		{ 139, 3718 },
		{ 140, 3718 },
		{ 141, 3718 },
		{ 142, 3718 },
		{ 143, 3718 },
		{ VK_NUMLOCK, 3718 },
		{ VK_SCROLL, 3718 },
		{ 146, 3716 },
		{ 147, 3716 },
		{ 148, 3716 },
		{ 149, 3716 },
		{ 150, 3716 },
		{ 151, 3716 },
		{ 152, 3716 },
		{ 153, 3716 },
		{ 154, 3716 },
		{ 155, 3716 },
		{ 156, 3716 },
		{ 157, 3716 },
		{ 158, 3716 },
		{ 159, 3716 },
		{ 160, 3716 },
		{ 161, 3716 },
		{ 162, 3716 },
		{ 163, 3716 },
		{ 164, 3716 },
		{ 165, 3716 },
		{ 166, 3719 },
		{ 167, 3719 },
		{ 168, 3719 },
		{ 169, 3719 },
		{ 170, 3719 },
		{ 171, 3719 },
		{ 172, 3719 },
		{ 173, 3719 },
		{ 174, 3719 },
		{ 175, 3719 },
		{ 176, 3719 },
		{ 177, 3719 },
		{ 178, 3719 },
		{ 179, 3719 },
		{ 180, 3719 },
		{ 181, 3719 },
		{ 182, 3719 },
		{ 183, 3719 },
		{ 184, 3719 },
		{ 304, 923 },
		{ 305, 923 },
		{ 306, 923 },
		{ 307, 923 },
		{ 308, 923 },
		{ 309, 923 },
		{ 310, 923 },
		{ 311, 923 },
		{ 312, 923 },
		{ 313, 923 },
		{ 314, 923 },
		{ 315, 923 },
		{ 316, 923 },
		{ 317, 923 },
		{ 318, 923 },
		{ 319, 923 },
		{ 320, 923 },
		{ 321, 923 },
		{ 322, 923 },
		{ 323, 923 },
		{ 324, 923 },
		{ 325, 923 },
		{ 326, 923 },
		{ 327, 923 },
		{ 328, 923 },
		{ 329, 923 },
		{ 330, 923 },
		{ 331, 923 },
		{ 332, 923 },
		{ 333, 923 },
		{ 334, 923 },
		{ 335, 924 },
		{ 336, 924 },
		{ 337, 924 },
		{ 338, 924 },
		{ 339, 924 },
		{ 340, 925 },
		{ 341, 925 },
		{ 342, 925 },
		{ 343, 925 },
		{ 344, 925 },
		{ 345, 925 },
		{ 346, 925 },
		{ 347, 925 },
		{ 348, 925 },
		{ 349, 925 },
		{ 350, 925 },
		{ 351, 925 },
		{ 352, 925 },
		{ 353, 925 },
		{ 354, 925 },
		{ 355, 925 },
		{ 356, 925 },
		{ 357, 925 },
		{ 358, 925 },
		{ 359, 925 },
		{ 360, 925 },
		{ 361, 925 },
		{ 362, 925 },
		{ 363, 925 },
		{ 364, 925 },
		{ 365, 925 },
		{ 366, 925 },
		{ 367, 925 },
		{ 368, 925 },
		{ 369, 925 },
		{ 370, 925 },
		{ 371, 925 },
		{ 372, 925 },
		{ 373, 926 },
		{ 374, 926 },
		{ 375, 926 },
		{ 376, 926 },
		{ 377, 926 },
		{ 378, 926 },
		{ 379, 926 },
		{ 380, 926 },
		{ 381, 926 },
		{ 382, 926 },
		{ 383, 926 },
		{ 384, 926 },
		{ 385, 926 },
		{ 386, 926 },
		{ 387, 926 },
		{ 388, 926 },
		{ 389, 926 },
		{ 390, 926 },
		{ 391, 926 },
		{ 392, 926 },
		{ 393, 926 },
		{ 394, 926 },
		{ 395, 926 },
		{ 397, 926 },
		{ 398, 926 },
		{ 399, 926 },
		{ 400, 926 },
		{ 401, 926 },
		{ 402, 926 },
		{ 403, 926 },
		{ 404, 926 },
		{ 405, 926 },
		{ 406, 926 },
		{ 407, 926 },
		{ 408, 927 },
		{ 409, 927 },
		{ 410, 927 },
		{ 411, 927 },
		{ 412, 927 },
		{ 413, 927 },
		{ 414, 927 },
		{ 415, 927 },
		{ 416, 927 },
		{ 417, 927 },
		{ 418, 927 },
		{ 419, 927 },
		{ 420, 927 },
		{ 421, 927 },
		{ 422, 927 },
		{ 423, 927 },
		{ 424, 927 },
		{ 425, 927 },
		{ 426, 927 },
		{ 427, 927 },
		{ 428, 927 },
		{ 429, 927 },
		{ 430, 928 },
		{ 432, 928 },
		{ 433, 928 },
		{ 434, 928 },
		{ 435, 928 },
		{ 431, 928 },
		{ 436, 928 },
		{ 437, 928 },
		{ 438, 928 },
		{ 439, 928 },
		{ 440, 928 },
		{ 441, 928 },
		{ 442, 928 },
		{ 443, 928 },
		{ 444, 928 },
		{ 445, 928 },
		{ 446, 928 },
		{ 447, 928 },
		{ 448, 928 },
		{ 449, 928 },
		{ 450, 928 },
		{ 451, 928 },
		{ 452, 928 },
		{ 549, 930 },
		{ 550, 930 },
		{ 551, 930 },
		{ 552, 930 },
		{ 553, 930 },
		{ 554, 930 },
		{ 555, 930 },
		{ 556, 930 },
		{ 557, 930 },
		{ 558, 930 },
		{ 559, 930 },
		{ 560, 930 },
		{ 561, 930 },
		{ 562, 930 },
		{ 563, 930 },
		{ 564, 930 },
		{ 565, 930 },
		{ 566, 930 },
		{ 567, 930 },
		{ 568, 930 },
		{ 569, 930 },
		{ 570, 930 },
		{ 543, 931 },
		{ 545, 931 },
		{ 544, 931 },
		{ 546, 931 },
		{ 547, 931 },
		{ 548, 931 },
		{ 571, 932 },
		{ 572, 932 },
		{ 573, 932 },
		{ 574, 932 },
		{ 575, 932 },
		{ 576, 932 },
		{ 577, 932 },
		{ 578, 932 },
		{ 579, 932 },
		{ 580, 932 },
		{ 581, 932 },
		{ 582, 932 },
		{ 583, 932 },
		{ 584, 932 },
		{ 585, 932 },
		{ 586, 932 },
		{ 587, 932 },
		{ 593, 932 },
		{ 588, 932 },
		{ 589, 932 },
		{ 590, 932 },
		{ 591, 932 },
		{ 592, 932 },
		{ 527, 933 },
		{ 528, 933 },
		{ 529, 933 },
		{ 530, 933 },
		{ 531, 933 },
		{ 532, 933 },
		{ 533, 933 },
		{ 534, 933 },
		{ 535, 933 },
		{ 536, 933 },
		{ 537, 933 },
		{ 538, 933 },
		{ 539, 933 },
		{ 540, 933 },
		{ 541, 933 },
		{ 542, 933 },
		{ 594, 934 },
		{ 595, 934 },
		{ 596, 934 },
		{ 597, 934 },
		{ 598, 934 },
		{ 599, 934 },
		{ 600, 934 },
		{ 601, 934 },
		{ 602, 934 },
		{ 603, 934 },
		{ 604, 934 },
		{ 605, 934 },
		{ 606, 934 },
		{ 607, 934 },
		{ 608, 934 },
		{ 609, 934 },
		{ 610, 934 },
		{ 611, 934 },
		{ 612, 934 },
		{ 613, 934 },
		{ 614, 934 },
		{ 615, 934 },
		{ 616, 934 },
		{ 617, 934 },
		{ 618, 934 },
		{ 619, 934 },
		{ 620, 934 },
		{ 621, 934 },
		{ 622, 934 },
		{ 623, 934 },
		{ 624, 934 },
		{ 625, 934 },
		{ 626, 934 },
		{ 627, 934 },
		{ 628, 935 },
		{ 629, 935 },
		{ 630, 935 },
		{ 631, 935 },
		{ 632, 935 },
		{ 633, 935 },
		{ 634, 935 },
		{ 635, 935 },
		{ 637, 935 },
		{ 638, 935 },
		{ 639, 935 },
		{ 640, 935 },
		{ 641, 935 },
		{ 642, 935 },
		{ 643, 935 },
		{ 644, 935 },
		{ 645, 935 },
		{ 646, 935 },
		{ 647, 935 },
		{ 648, 935 },
		{ 649, 935 },
		{ 650, 935 },
		{ 651, 935 },
		{ 652, 935 },
		{ 653, 935 },
		{ 654, 935 },
		{ 655, 935 },
		{ 656, 935 },
		{ 657, 935 },
		{ 658, 935 },
		{ 659, 935 },
		{ 660, 935 },
		{ 661, 935 },
		{ 662, 935 },
		{ 663, 935 },
		{ 670, 937 },
		{ 671, 937 },
		{ 672, 937 },
		{ 673, 937 },
		{ 674, 937 },
		{ 675, 937 },
		{ 676, 937 },
		{ 677, 937 },
		{ 681, 938 },
		{ 682, 938 },
		{ 683, 938 },
		{ 684, 938 },
		{ 685, 938 },
		{ 678, 939 },
		{ 679, 939 },
		{ 680, 939 },
	},
	421,
	{ { 242, 104 }, { 255, 222 }, { 148, 310 }, { 47, 222 }, { 75, 104 } },
	{ { 303, 161 }, { 322, 242 }, { 254, 290 }, { 190, 238 }, { 211, 162 } },
	{ 0, 12, 24, 36, 48 },
	{
		16, 9, 45, 4, 17, 9, 46, 4, 2, 9, 48, 4, 3,
		9, 47, 4, 4, 9, 49, 4, 5, 9, 50, 4, 6, 9,
		51, 4, 7, 9, 52, 4, 8, 9, 54, 4, 9, 9, 53,
		4, 10, 9, 56, 4, 11, 9, 55, 4, 12, 9, 58, 4,
		13, 9, 57, 4, 14, 9, 59, 4, 15, 9, 60, 4, 20,
		9, 61, 4, 21, 9, 62, 4, 1, 9, 63, 4, 255, 8,
		65, 4, 0, 9, 64, 4, 22, 9, 67, 4, 23, 9, 66,
		4, 18, 9, 70, 4, 19, 9, 69, 4, 38, 9, 71, 4,
		32, 9, 76, 4, 29, 9, 81, 4, 34, 9, 86, 4, 35,
		9, 91, 4, 33, 9, 96, 4, 31, 9, 106, 4, 26, 9,
		111, 4, 25, 9, 116, 4, 36, 9, 121, 4, 30, 9, 126,
		4, 37, 9, 131, 4, 39, 9, 136, 4, 27, 9, 141, 4,
		28, 9, 146, 4, 24, 9, 151, 4, 48, 9, 156, 4, 41,
		9, 161, 4, 40, 9, 166, 4, 47, 9, 171, 4, 43, 9,
		176, 4, 46, 9, 181, 4, 49, 9, 186, 4, 42, 9, 191,
		4, 50, 9, 196, 4, 51, 9, 201, 4, 45, 9, 206, 4,
		64, 9, 212, 4, 58, 9, 217, 4, 59, 9, 222, 4, 61,
		9, 227, 4, 54, 9, 232, 4, 56, 9, 237, 4, 63, 9,
		242, 4, 60, 9, 247, 4, 55, 9, 252, 4, 62, 9, 1,
		5, 57, 9, 6, 5, 65, 9, 11, 5, 28, 10, 45, 4,
		29, 10, 46, 4, 14, 10, 48, 4, 15, 10, 47, 4, 16,
		10, 49, 4, 17, 10, 50, 4, 18, 10, 51, 4, 19, 10,
		52, 4, 20, 10, 54, 4, 21, 10, 53, 4, 22, 10, 56,
		4, 23, 10, 55, 4, 24, 10, 58, 4, 25, 10, 57, 4,
		26, 10, 59, 4, 27, 10, 60, 4, 32, 10, 61, 4, 33,
		10, 62, 4, 13, 10, 63, 4, 11, 10, 65, 4, 12, 10,
		64, 4, 34, 10, 67, 4, 35, 10, 66, 4, 30, 10, 70,
		4, 31, 10, 69, 4, 50, 10, 74, 4, 44, 10, 79, 4,
		41, 10, 84, 4, 46, 10, 89, 4, 47, 10, 94, 4, 45,
		10, 99, 4, 43, 10, 109, 4, 38, 10, 114, 4, 37, 10,
		119, 4, 48, 10, 124, 4, 42, 10, 129, 4, 49, 10, 134,
		4, 51, 10, 139, 4, 39, 10, 144, 4, 40, 10, 149, 4,
		36, 10, 154, 4, 60, 10, 159, 4, 53, 10, 164, 4, 52,
		10, 169, 4, 59, 10, 174, 4, 55, 10, 179, 4, 58, 10,
		184, 4, 61, 10, 189, 4, 54, 10, 194, 4, 62, 10, 199,
		4, 63, 10, 204, 4, 57, 10, 209, 4, 76, 10, 215, 4,
		70, 10, 220, 4, 71, 10, 225, 4, 73, 10, 230, 4, 66,
		10, 235, 4, 68, 10, 240, 4, 75, 10, 245, 4, 72, 10,
		250, 4, 67, 10, 255, 4, 74, 10, 4, 5, 69, 10, 9,
		5, 77, 10, 14, 5, 150, 9, 45, 4, 151, 9, 46, 4,
		136, 9, 48, 4, 137, 9, 47, 4, 138, 9, 49, 4, 139,
		9, 50, 4, 140, 9, 51, 4, 141, 9, 52, 4, 142, 9,
		54, 4, 143, 9, 53, 4, 144, 9, 56, 4, 145, 9, 55,
		4, 146, 9, 58, 4, 147, 9, 57, 4, 148, 9, 59, 4,
		149, 9, 60, 4, 154, 9, 61, 4, 155, 9, 62, 4, 135,
		9, 63, 4, 133, 9, 65, 4, 134, 9, 64, 4, 156, 9,
		67, 4, 157, 9, 66, 4, 152, 9, 70, 4, 153, 9, 69,
		4, 172, 9, 75, 4, 166, 9, 80, 4, 163, 9, 85, 4,
		168, 9, 90, 4, 169, 9, 95, 4, 167, 9, 100, 4, 165,
		9, 110, 4, 160, 9, 115, 4, 159, 9, 120, 4, 170, 9,
		125, 4, 164, 9, 130, 4, 171, 9, 135, 4, 173, 9, 140,
		4, 161, 9, 145, 4, 162, 9, 150, 4, 158, 9, 155, 4,
		182, 9, 160, 4, 175, 9, 165, 4, 174, 9, 170, 4, 181,
		9, 175, 4, 177, 9, 180, 4, 180, 9, 185, 4, 183, 9,
		190, 4, 176, 9, 195, 4, 184, 9, 200, 4, 185, 9, 205,
		4, 179, 9, 210, 4, 198, 9, 216, 4, 192, 9, 221, 4,
		193, 9, 226, 4, 195, 9, 231, 4, 188, 9, 236, 4, 190,
		9, 241, 4, 197, 9, 246, 4, 194, 9, 251, 4, 189, 9,
		0, 5, 196, 9, 5, 5, 191, 9, 10, 5, 199, 9, 15,
		5, 217, 9, 45, 4, 218, 9, 46, 4, 203, 9, 48, 4,
		204, 9, 47, 4, 205, 9, 49, 4, 206, 9, 50, 4, 207,
		9, 51, 4, 208, 9, 52, 4, 209, 9, 54, 4, 210, 9,
		53, 4, 211, 9, 56, 4, 212, 9, 55, 4, 213, 9, 58,
		4, 214, 9, 57, 4, 215, 9, 59, 4, 216, 9, 60, 4,
		221, 9, 61, 4, 222, 9, 62, 4, 202, 9, 63, 4, 200,
		9, 65, 4, 201, 9, 64, 4, 223, 9, 67, 4, 224, 9,
		66, 4, 219, 9, 70, 4, 220, 9, 69, 4, 239, 9, 73,
		4, 233, 9, 78, 4, 230, 9, 83, 4, 235, 9, 88, 4,
		236, 9, 93, 4, 234, 9, 98, 4, 232, 9, 108, 4, 227,
		9, 113, 4, 226, 9, 118, 4, 237, 9, 123, 4, 231, 9,
		128, 4, 238, 9, 133, 4, 240, 9, 138, 4, 228, 9, 143,
		4, 229, 9, 148, 4, 225, 9, 153, 4, 249, 9, 158, 4,
		242, 9, 163, 4, 241, 9, 168, 4, 248, 9, 173, 4, 244,
		9, 178, 4, 247, 9, 183, 4, 250, 9, 188, 4, 243, 9,
		193, 4, 251, 9, 198, 4, 252, 9, 203, 4, 246, 9, 208,
		4, 9, 10, 214, 4, 3, 10, 219, 4, 4, 10, 224, 4,
		6, 10, 229, 4, 255, 9, 234, 4, 1, 10, 239, 4, 8,
		10, 244, 4, 5, 10, 249, 4, 0, 10, 254, 4, 7, 10,
		3, 5, 2, 10, 8, 5, 10, 10, 13, 5, 83, 9, 45,
		4, 84, 9, 46, 4, 69, 9, 48, 4, 70, 9, 47, 4,
		71, 9, 49, 4, 72, 9, 50, 4, 73, 9, 51, 4, 74,
		9, 52, 4, 75, 9, 54, 4, 76, 9, 53, 4, 77, 9,
		56, 4, 78, 9, 55, 4, 79, 9, 58, 4, 80, 9, 57,
		4, 81, 9, 59, 4, 82, 9, 60, 4, 87, 9, 61, 4,
		88, 9, 62, 4, 68, 9, 63, 4, 66, 9, 65, 4, 67,
		9, 64, 4, 89, 9, 67, 4, 90, 9, 66, 4, 85, 9,
		70, 4, 86, 9, 69, 4, 105, 9, 72, 4, 99, 9, 77,
		4, 96, 9, 82, 4, 101, 9, 87, 4, 102, 9, 92, 4,
		100, 9, 97, 4, 98, 9, 107, 4, 93, 9, 112, 4, 92,
		9, 117, 4, 103, 9, 122, 4, 97, 9, 127, 4, 104, 9,
		132, 4, 106, 9, 137, 4, 94, 9, 142, 4, 95, 9, 147,
		4, 91, 9, 152, 4, 115, 9, 157, 4, 108, 9, 162, 4,
		107, 9, 167, 4, 114, 9, 172, 4, 110, 9, 177, 4, 113,
		9, 182, 4, 116, 9, 187, 4, 109, 9, 192, 4, 117, 9,
		197, 4, 118, 9, 202, 4, 112, 9, 207, 4, 131, 9, 213,
		4, 125, 9, 218, 4, 126, 9, 223, 4, 128, 9, 228, 4,
		121, 9, 233, 4, 123, 9, 238, 4, 130, 9, 243, 4, 127,
		9, 248, 4, 122, 9, 253, 4, 129, 9, 2, 5, 124, 9,
		7, 5, 132, 9, 12, 5,
	},
	{
		(TEXTSPEECH *)((BYTE *)&sgtTextDataBlock + 1788),
		(TEXTSPEECH *)((BYTE *)&sgtTextDataBlock + 2044),
		(TEXTSPEECH *)((BYTE *)&sgtTextDataBlock + 2300),
		(TEXTSPEECH *)((BYTE *)&sgtTextDataBlock + 2556),
		(TEXTSPEECH *)((BYTE *)&sgtTextDataBlock + 2812),
	},
};
typedef TEXTKEY T_sgatTextKeys[421];
#define sgatTextKeys (*(T_sgatTextKeys *)((BYTE *)&sgtTextDataBlock + 0))
typedef int T_sgnTextKeys;
#define sgnTextKeys (*(T_sgnTextKeys *)((BYTE *)&sgtTextDataBlock + 1684))
typedef POINT T_sgRunePos[5];
#define sgRunePos (*(T_sgRunePos *)((BYTE *)&sgtTextDataBlock + 1688))
typedef POINT T_sgatTextRuneGlow[5];
#define sgatTextRuneGlow (*(T_sgatTextRuneGlow *)((BYTE *)&sgtTextDataBlock + 1728))
typedef DWORD T_sgadwTextRuneStart[5];
#define sgadwTextRuneStart (*(T_sgadwTextRuneStart *)((BYTE *)&sgtTextDataBlock + 1768))
typedef TEXTSPEECH *T_sgapTextSpeech[5];
#define sgapTextSpeech (*(T_sgapTextSpeech *)((BYTE *)&sgtTextDataBlock + 3068))

static TEXTLINE *__fastcall UITextCreateLine(const WCHAR *pwszText, int Len, BOOL fUnused3);

TEXTBOX * __fastcall UITextCreateNode(const WORD *pwszText, int eKind);
void __stdcall UITextFreeNode(TEXTBOX *ptNode);
static void __fastcall UITextFreeMessageList(GLOBALMESSAGELIST *pGlobalMessageList);
void __fastcall UITextDrawNodeBox(TEXTBOX *ptNode, int nX, int nY);
void __stdcall UITextEndOnInput(_PARAMS *ptMsg);
BOOL __fastcall UITextEndInput(void);
static void __fastcall UITextFreeNodeLines(TEXTLINE *ptLines);
void __fastcall UITextRegisterHandlers(BOOL fRegister);
static void __fastcall UITextDrawUnitNode(UNIT *ptUnit, DWORD hNode, const WORD *pwszText, POINT *ptPos);
static BOOL __fastcall UITextDrawNodeAt(TEXTBOX *ptNode, POINT *ptPos);
static BOOL __fastcall UITextDrawScrollNode(TEXTBOX *pTextNode);
static void __fastcall UITextDrawGlobalMessages(void);
static void __fastcall UITextDrawQuickMessages(void);
static void __fastcall UITextAddLogMessage(TEXTMSG *ptFrom);
static void __fastcall UITextStopSound(void);
static __inline TEXTLINE * __fastcall UITextCreateScrollLines(const WORD *pwszText, DWORD *pdwLines, WORD *pwRate);
static void __fastcall UITextEndScroll(void);
static void __fastcall UITextSetNodeSizes(TEXTBOX *ptNode);
static void __fastcall UITextDrawScrollOpen(void);
static void __fastcall UITextDrawScrollRunes(BOOL fDraw);
static BOOL __fastcall UITextCloseMessageLog(void);

TEXTLINE * __fastcall UITextCreateLines(const WCHAR *pwszText, DWORD *pdwLines, int nWidth)
{
	TEXTLINE *ptFirst;
	TEXTLINE *ptLast;
	TEXTLINE *ptLine;
	const WCHAR *pwszStart;
	int nLength;
	int nStart;
	int nEnd;
	int nLineWidth;

	nLength = D2LangUnicodestrlen((const WORD *)pwszText);
	ptLast = NULL;
	ptFirst = NULL;
	*pdwLines = 0;
	if (D2WinFontGetTextWidthNoCodes(pwszText, nLength) <= nWidth)
	{
		*pdwLines = 1;
		return UITextCreateLine(pwszText, nLength + 1, 0);
	}
	nStart = 0;
	nEnd = nLength;
	for (;;)
	{
		nLineWidth = 0;
		if (nLength > nStart)
		{
			pwszStart = &pwszText[nStart];
			while (nEnd > nStart)
			{
				nLineWidth = D2WinFontGetTextWidthNoCodes(pwszStart, nEnd - nStart + 1);
				if (nLineWidth <= nWidth)
				{
					while (nEnd > nStart && nEnd != nLength)
					{
						if (D2LangUnicodeisLineBreak(pwszStart, nEnd - nStart + 1))
							break;
						nEnd--;
					}
					break;
				}
				nEnd--;
			}
		}
		if (nEnd == nStart)
		{
			nEnd = nLength;
			if (nLength > nStart)
			{
				pwszStart = &pwszText[nStart];
				while (nEnd > nStart)
				{
					if (D2WinFontGetTextWidthNoCodes(pwszStart, nEnd - nStart + 1) <= nWidth)
						break;
					nEnd--;
				}
			}
			ptLine = UITextCreateLine(&pwszText[nStart], nEnd - nStart + 1, 1);
			(*pdwLines)++;
			if (ptLast)
				ptLast->ptNext = ptLine;
			ptLast = ptLine;
			if (!ptFirst)
				ptFirst = ptLine;
			nStart = nEnd + 1;
			nEnd = nLength;
			if (nStart > nLength)
				return ptFirst;
		}
		else if (nLineWidth > nWidth)
		{
			nEnd = nLength;
			if (nLength > nStart)
			{
				pwszStart = &pwszText[nStart];
				while (nEnd > nStart)
				{
					if (D2WinFontGetTextWidthNoCodes(pwszStart, nEnd - nStart + 1) <= nWidth)
					{
						while (nEnd > nStart && nEnd != nLength)
						{
							if (D2LangUnicodeisLineBreak(pwszStart, nEnd - nStart + 1))
								break;
							nEnd--;
						}
						break;
					}
					nEnd--;
				}
			}
			if (nEnd == nStart)
			{
				nEnd = nLength;
				if (nLength > nStart)
				{
					pwszStart = &pwszText[nStart];
					while (nEnd > nStart)
					{
						if (D2WinFontGetTextWidthNoCodes(pwszStart, nEnd - nStart + 1) <= nWidth)
							break;
						nEnd--;
					}
				}
			}
			ptLine = UITextCreateLine(&pwszText[nStart], nEnd - nStart + 1, 1);
			(*pdwLines)++;
			if (ptLast)
				ptLast->ptNext = ptLine;
			ptLast = ptLine;
			if (!ptFirst)
				ptFirst = ptLine;
			nStart = nEnd + 1;
			nEnd = nLength;
			if (nStart > nLength)
				return ptFirst;
		}
		else
		{
			ptLine = UITextCreateLine(&pwszText[nStart], nEnd - nStart + 1, 1);
			(*pdwLines)++;
			if (ptLast)
				ptLast->ptNext = ptLine;
			ptLast = ptLine;
			if (!ptFirst)
				ptFirst = ptLine;
			nStart = nEnd + 1;
			nEnd = nLength;
			if (nStart > nLength)
				return ptFirst;
		}
	}
}

static TEXTLINE * __fastcall UITextCreateLine(const WCHAR *pwszText, int Len, BOOL fUnused3)
{
	TEXTLINE *ptLine;
	const WORD *pwszFrom;
	int nCount;

#line 1499
	D2ASSERT(Len < 200);
#line 1501
	ptLine = (TEXTLINE *)D2ALLOC2(sizeof(TEXTLINE));
#line 1502
	ptLine->pwszText = (const WCHAR *)D2ALLOC2(Len + Len + 2);
	ptLine->ptNext = NULL;
	pwszFrom = (const WORD *)pwszText;
	nCount = Len;
	if (pwszFrom[0] < 256 && isspace(pwszFrom[0]))
	{
		nCount--;
		pwszFrom++;
	}
	D2LangUnicodestrncpy((WORD *)ptLine->pwszText, pwszFrom, nCount);
	((WORD *)ptLine->pwszText)[nCount] = 0;
	return ptLine;
}

TEXTBOX * __fastcall UITextCreateNode(const WORD *pwszText, int eKind)
{
	TEXTBOX *ptNode;
	DWORD dwFont;

#line 1757
	ptNode = (TEXTBOX *)D2ALLOC2(sizeof(TEXTBOX));
	if (eKind == 3)
	{
		ptNode->ptLines = UITextCreateLines((const WCHAR *)pwszText, &ptNode->dwLines, 180);
	}
	else
	{
		dwFont = D2WinFontSet(8);
		ptNode->ptLines = UITextCreateScrollLines(pwszText, &ptNode->dwLines, &ptNode->wRate);
		ptNode->wWidth = 325;
		ptNode->wHeight = 112;
		ptNode->dwLastTime = 0;
		ptNode->dwStartTime = 0;
		ptNode->dwFrameTime = 0;
		ptNode->dwFrameSum = 0;
		ptNode->wFrames = 0;
		D2WinFontSet(dwFont);
	}
	UITextSetNodeSizes(ptNode);
	return ptNode;
}

void __stdcall UITextFreeNode(TEXTBOX *ptNode)
{
	if (!ptNode)
		return;
	UITextFreeNodeLines(ptNode->ptLines);
#line 1806
	D2FREE2(ptNode);
}

static inline void UITextMsgFree(TEXTMSG *ptMsg)
{
	int i;

	for (i = 0; i < 6; i++)
	{
		if (ptMsg->apwszTexts[i])
		{
#line 1843
			D2FREE2(ptMsg->apwszTexts[i]);
		}
	}
#line 1846
	D2FREE2(ptMsg);
}

static void UITextFreeScrollCels(void)
{
	if (sghTextCel10143378 != NULL)
	{
		ArchiveFreeCel(sghTextCel10143378);
		sghTextCel10143378 = NULL;
	}
	if (sghTextCel10143374 != NULL)
	{
		ArchiveFreeCel(sghTextCel10143374);
		sghTextCel10143374 = NULL;
	}
	if (sghTextCel1014337c != NULL)
	{
		ArchiveFreeCel(sghTextCel1014337c);
		sghTextCel1014337c = NULL;
	}
	if (sghTextCel10143380 != NULL)
	{
		ArchiveFreeCel(sghTextCel10143380);
		sghTextCel10143380 = NULL;
	}
}

void __fastcall UITextInit(void)
{
	DWORD dwValue;
	unsigned int i;

	for (i = 0; i < sizeof(TEXTSTATE); i++)
		((BYTE *)&sgTextState)[i] = 0;
	if (!SRegLoadValue("Diablo II", "Text Display Beta", 0, &dwValue))
	{
		sgTextState.dwDisplayBeta = 1;
		return;
	}
	sgTextState.dwDisplayBeta = dwValue;
}

static void __fastcall UITextFreeMessageListI(GLOBALMESSAGELIST *pGlobalMessageList)
{
	TEXTMSG *ptMsg;
	TEXTMSG *ptNext;
	WORD wCountDeleted;

	wCountDeleted = 0;
	if (pGlobalMessageList->ptHead)
	{
		ptMsg = pGlobalMessageList->ptHead;
		do
		{
			ptNext = ptMsg;
			ptMsg = ptMsg->ptNext;
			UITextMsgFree(ptNext);
			wCountDeleted++;
		}
		while (ptMsg);
		pGlobalMessageList->ptHead = ptMsg;
	}
#line 1869
	D2ASSERT(wCountDeleted == pGlobalMessageList->wCount);
	pGlobalMessageList->wCount = 0;
}

void __fastcall UITextShutdown(void)
{
	if (sgdwText10143340)
	{
		TextListFree(sgdwText10143340);
		sgdwText10143340 = 0;
	}
	if (sgpTextNodeScrolling)
	{
		UITextFreeNode(sgpTextNodeScrolling);
		sgpTextNodeScrolling = NULL;
	}
	if (sgPopup.pParsedText)
	{
		UITextFreeNode(sgPopup.pParsedText);
#line 1892
		D2FREE2(sgPopup.pParsedText);
		sgPopup.pParsedText = NULL;
	}
	UITextDestroyMessageLog();
	UITextFreeScrollCels();
	SelectSetNoSelectRect(NULL);
	UITextFreeMessageListI(&sgTextState.GlobalMessageDisplayList);
	UITextFreeMessageListI(&sgTextState.QuickMessageDisplayList);
	UITextFreeMessageList(&sgTextState.tList3);
	sgTextState.dwSoundInst = 0;
}

static void __fastcall UITextFreeMessageList(GLOBALMESSAGELIST *pGlobalMessageList)
{
	TEXTMSG *ptMsg;
	TEXTMSG *ptNext;
	WORD wCountDeleted;

	wCountDeleted = 0;
	if (pGlobalMessageList->ptHead != NULL)
	{
		ptMsg = pGlobalMessageList->ptHead;
		while (ptMsg != NULL)
		{
			ptNext = ptMsg;
			ptMsg = ptMsg->ptNext;
			UITextMsgFree(ptNext);
			wCountDeleted++;
		}
		pGlobalMessageList->ptHead = NULL;
	}
#line 1869
	D2ASSERT(wCountDeleted == pGlobalMessageList->wCount);
	pGlobalMessageList->wCount = 0;
}

void __fastcall UITextSetDisplayBeta(DWORD dwValue)
{
	sgTextState.dwDisplayBeta = dwValue;
	SRegSaveValue("Diablo II", "Text Display Beta", 0, dwValue);
}

void __fastcall UITextDrawNodeBox(TEXTBOX *ptNode, int nX, int nY)
{
	TEXTLINE *ptLine;
	DWORD dwShown;
	DWORD dwFont;
	int i;

	dwShown = ptNode->dwLines;
	if (dwShown > 6)
		dwShown = 6;
	ptLine = ptNode->ptLines;
	if (!dwShown || !ptLine || nY < 0)
		return;
	if ((int)ptNode->wHeight + nY >= 480)
		return;
	GfxDrawRect(nX, nY + 4, ptNode->wWidth, ptNode->wHeight - 5, 0, 1);
	i = 0;
	dwFont = D2WinFontSet(13);
	while (i < (int)dwShown && ptLine)
	{
		D2WinFontDrawText(ptLine->pwszText, nX + 10, nY + 18 + ((i - (int)dwShown) + (int)ptNode->dwLines) * 15, 0, 0);
		ptLine = ptLine->ptNext;
		i++;
	}
	D2WinFontSet(dwFont);
}

void __stdcall UITextOnRButtonUp(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UITextOnSysKeyDown(_PARAMS *ptMsg)
{
	WORD wKey;

	if (ptMsg->dwWParam == VK_F4)
		return;
	if (UICmdTblHasKey(7, 1))
	{
		wKey = UICmdTblFindKey(7, 1);
		if (wKey != 65535 && wKey <= 223 && ptMsg->dwWParam == wKey)
			return;
	}
	UITextEndOnInput(ptMsg);
}

void __stdcall UITextOnChar(_PARAMS *ptMsg)
{
	WORD wKey;

	if (UICmdTblHasKey(7, 1))
	{
		wKey = UICmdTblFindKey(7, 1);
		if (wKey != 65535 && wKey <= 223 && ptMsg->dwWParam == wKey)
			return;
	}
	UITextEndOnInput(ptMsg);
}

static void UITextEndScrolling(void)
{
	if (sgpfnTextDone)
	{
		UITextEndScroll();
		UISetOpenDelay();
		if (sgpfnTextDone(sgdwTextDoneContext, TRUE, sgTextState.dwButtonDown))
			return;
		if (sgTextState.fHasUnit)
			UINPCMenuOnScrollTextEnd(sgTextState.dwUnitId);
	}
	else if (sgTextState.fHasUnit)
	{
		UINPCMenuOnScrollTextEnd(sgTextState.dwUnitId);
		UISetOpenDelay();
	}
	else
	{
		UITextEndScroll();
		UISetOpenDelay();
	}
	sgTextState.fHasUnit = 0;
	UITextRegisterHandlers(FALSE);
}

void __stdcall UITextEndOnInput(_PARAMS *ptMsg)
{
	sgTextState.dwScrollShown = 0;
	if (GetTickCount() - sgTextState.dwTick < 100)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		sgTextState.dwButtonDown = 0;
		return;
	}
	if (UITextEndInput())
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
}

BOOL __fastcall UITextEndInput(void)
{
	BOOL fResult;

	fResult = FALSE;
	sgTextState.fScrollEnded = 1;
	if (!sgTextState.fHasUnit && sgTextState.fScrolling != 1)
	{
		if (sgTextState.fPopup == 1)
		{
			if (sgTextState.bDisplayingStaticInfo == 1)
			{
				sgTextState.dwButtonDown = 0;
				return FALSE;
			}
#line 2504
			D2ASSERT(sgPopup.pParsedText != NULL);
			UITextFreeNode(sgPopup.pParsedText);
#line 2506
			D2FREE2(sgPopup.pParsedText);
			sgPopup.pParsedText = NULL;
			sgTextState.fPopup = 0;
			sgTextState.bDisplayingStaticInfo = 0;
			fResult = TRUE;
		}
	}
	else
	{
		UITextEndScrolling();
		sgTextState.dwButtonDown = 0;
		return TRUE;
	}
	sgTextState.dwButtonDown = 0;
	return fResult;
}

static void __fastcall UITextFreeNodeLines(TEXTLINE *ptLines)
{
	TEXTLINE *ptNext;

	while (ptLines)
	{
		ptNext = ptLines->ptNext;
#line 1679
		D2FREE2(ptLines->pwszText);
#line 1680
		D2FREE2(ptLines);
		ptLines = ptNext;
	}
}

void __stdcall UITextOnButtonDown(_PARAMS *ptMsg)
{
	UNIT *ptUnit;

	sgTextState.dwButtonDown = 1;
	if (SelectFindSelectedUnit())
	{
		if (sgTextState.fHasUnit)
		{
			ptUnit = UnitGetFromId(sgTextState.dwUnitId, 1);
			if (ptUnit == SelectFindSelectedUnit())
				return;
		}
		UITextEndOnInput(ptMsg);
		return;
	}
	if (SelectFindSelectedUnit() || !sgTextState.bHasKeptUnit)
	{
		UITextEndOnInput(ptMsg);
		return;
	}
	ptUnit = UnitGetFromId(sgTextState.dwKeptUnitId, 1);
	if (!ptUnit)
		return;
	if (ptUnit != UnitGetFromId(sgTextState.dwUnitId, 1))
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __fastcall UITextSetKeptUnit(UNIT *ptUnit)
{
	if (ptUnit)
	{
		sgTextState.dwKeptUnitId = ptUnit->dwId;
		sgTextState.bHasKeptUnit = 1;
		return;
	}
	sgTextState.bHasKeptUnit = 0;
}

void __fastcall UITextClearKeptUnit(void)
{
	sgTextState.bHasKeptUnit = 0;
}

void __fastcall UITextRegisterHandlers(BOOL fRegister)
{
	if (fRegister == FALSE)
	{
		if (sgfTextRegistered != 1)
			return;
		sgfTextRegistered = 0;
		WndProcUnregister(D2GfxWindowGetHandle(), sgatTextHandlers, 7);
		return;
	}
	if (fRegister != TRUE || sgfTextRegistered)
		return;
	sgfTextRegistered = TRUE;
	sgTextState.dwTick = GetTickCount();
	WndProcRegister(D2GfxWindowGetHandle(), sgatTextHandlers, 7);
}

BOOL __fastcall UITextTestNodeNewOrShown(TEXTBOX *ptNode)
{
	if (!ptNode)
		return FALSE;
	if (ptNode->dwState == 1 || ptNode->dwState == 0)
		return TRUE;
	return FALSE;
}

void __fastcall UITextCalcNodePos(TEXTBOX *ptNode, POINT *ptPos)
{
	ptPos->x -= (DWORD)ptNode->wWidth >> 1;
	ptPos->y += -50;
	ptPos->y = ptPos->y - (int)ptNode->dwLines * 15 - 3;
}

TEXTMSG * __fastcall UITextCreateMessageCopy(TEXTMSG *ptFrom)
{
	TEXTMSG *ptMsg;
	int n;

#line 2641
	ptMsg = (TEXTMSG *)D2ALLOC2(sizeof(TEXTMSG));
	memset(ptMsg, 0, sizeof(TEXTMSG));
	for (n = 0; n < (int)ptFrom->wTexts; n++)
	{
#line 2645
		ptMsg->apwszTexts[n] = (WORD *)D2ALLOC2(D2LangUnicodestrlen(ptFrom->apwszTexts[n]) * 2 + 2);
		D2LangUnicodestrcpy(ptMsg->apwszTexts[n], ptFrom->apwszTexts[n]);
	}
	ptMsg->wTexts = ptFrom->wTexts;
	ptMsg->dwColor = ptFrom->dwColor;
	return ptMsg;
}

void __fastcall UITextDrawUnitText(UNIT *ptUnit)
{
	POINT tPos;
	DWORD hNode;
	char szText[260];

	const WORD *pwszString;
	int nString;
	int nScroll;
	int nLength;
	int i;

	hNode = ptUnit->ptChatNode;
	if (!hNode)
		return;
	UnitGetScreenPosition(ptUnit, &tPos);
	tPos.y += -30 - sgTextState.rcView.top;
	tPos.x -= sgTextState.rcView.left;
	nScroll = ScrollGetSplit();
	if (nScroll == 1)
		return;
	tPos.x += nScroll;
	if (tPos.y <= 0 || tPos.y >= 480 || tPos.x <= -100 || tPos.x >= 740)
		return;
	ChatNodeCopyString(hNode, szText);
	if (szText[0] == '*')
	{
		nString = atoi(&szText[1]);
		if (nString >= 1069 && nString <= 1295)
		{
			pwszString = (const WORD *)D2LangStrGetStringByIndex(nString);
			if (pwszString)
			{
				Unicode wszString[200];

				memset(wszString, 0, sizeof(wszString));

				nLength = D2LangUnicodestrlen(pwszString);
				if (nLength >= 200)
					nLength = 199;
				D2LangUnicodestrncpy(wszString, pwszString, nLength);
				UITextDrawUnitNode(ptUnit, hNode, (const WORD *)wszString, &tPos);
				return;
			}
		}
	}
	Unicode wszText[256];
	int nLanguage;

	nLanguage = ChatNodeGetMessageByte(hNode);
	if (nLanguage == 7 || nLanguage == 12 || nLanguage == 6 || nLanguage == 9)
		ChatWin2Unicode(wszText, szText, nLanguage);
	else
		D2LangUnicodewin2Unicode(wszText, szText, 256);
	wszText[255].wChar = 0;
	UITextDrawUnitNode(ptUnit, hNode, (const WORD *)wszText, &tPos);
}

static BOOL UITextPlaceBox(int nKept, RECT *ptBox)
{
	RECT tPlace;
	RECT tMet;
	RECT tMet2;
	int nStepX;
	int nStepY;
	BYTE fMet;
	int i;
	int j;

	if (sgTextState.nRects >= 16)
		return FALSE;
	if (!sgTextState.nRects)
	{
		sgatTextRects[0].left = ptBox->left;
		sgatTextRects[0].top = ptBox->top;
		sgatTextRects[0].right = ptBox->right;
		sgatTextRects[0].bottom = ptBox->bottom;
		return TRUE;
	}
	for (i = 0; i < nKept; i++)
	{
		if (IntersectRect(&tMet, &sgatTextRects[i], ptBox))
			goto moved;
	}
	sgatTextRects[nKept] = *ptBox;
	return TRUE;

moved:
	for (nStepX = 50; nStepX < 400; nStepX += 50)
	{
		for (nStepY = 35; nStepY < 280; nStepY += 35)
		{
			for (i = 0; i < sgnTextSigns; i++)
			{
				tPlace = *ptBox;
				tPlace.left = tPlace.left + sganTextSigns[i] * nStepX;
				tPlace.right = tPlace.left + 400;
				tPlace.top = tPlace.top + sganTextSigns[i] * nStepY;
				tPlace.bottom = tPlace.top + 280;
				if (tPlace.left < 0)
					continue;
				if (tPlace.right > 640)
					continue;
				if (tPlace.top < 0)
					continue;
				if (tPlace.bottom > 480)
					continue;
				fMet = FALSE;
				for (j = 0; j < nKept; j++)
				{
					if (IntersectRect(&tMet2, &sgatTextRects[j], &tPlace))
						fMet = TRUE;
				}
				if (!fMet)
				{
					sgatTextRects[nKept] = tPlace;
					ptBox->left = tPlace.left;
					ptBox->top = tPlace.top;
					ptBox->right = tPlace.right;
					ptBox->bottom = tPlace.bottom;
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

static void __fastcall UITextDrawUnitNode(UNIT *ptUnit, DWORD hNode, const WORD *pwszText, POINT *ptPos)
{
	TEXTBOX *ptNode;
	DWORD dwFont;
	RECT tBox;

	if (sgTextState.dwFrame > ChatNodeGetEndFrame(hNode))
	{
		ChatNodeFree(0, hNode);
		ptUnit->ptChatNode = 0;
	}
	dwFont = D2WinFontSet(13);
	ptNode = UITextCreateNode(pwszText, 3);
	UITextCalcNodePos(ptNode, ptPos);
	tBox.top = ptPos->y;
	tBox.left = ptPos->x;
	tBox.bottom = ptNode->wHeight + ptPos->y;
	tBox.right = ptNode->wWidth + ptPos->x;
	if (sgTextState.nRects < 16 && !UITextPlaceBox(sgTextState.nRects, &tBox))
	{
		UITextFreeNode(ptNode);
		return;
	}
	sgTextState.nRects++;
	UITextDrawNodeAt(ptNode, (POINT *)&tBox);
	UITextFreeNode(ptNode);
	D2WinFontSet(dwFont);
}

static BOOL __fastcall UITextDrawNodeAt(TEXTBOX *ptNode, POINT *ptPos)
{
	int nScroll;

	if (ptNode->dwState == 0)
		ptNode->dwState = 1;
	else if (ptNode->dwState == 3)
		return TRUE;
	nScroll = ScrollGetSplit();
	switch (nScroll)
	{
	case -160:
		if (ptPos->x > 310)
			return TRUE;
		break;
	case 1:
		return TRUE;
	case 160:
		if (ptPos->x < 330)
			return TRUE;
		break;
	}
	UITextDrawNodeBox(ptNode, ptPos->x, ptPos->y);
	return TRUE;
}

void __fastcall UITextDrawObjectText(UNIT *ptUnit)
{
	POINT tPos;
	DWORD hNode;

	char szText[256];
	const WORD *pwszString;

	int nString;
	int nScroll;
	int nLength;
	int i;

	hNode = ptUnit->ptChatNode;
	if (!hNode)
		return;
	UnitGetScreenPosition(ptUnit, &tPos);
	tPos.y += -10 - sgTextState.rcView.top;
	tPos.x -= sgTextState.rcView.left;
	nScroll = ScrollGetSplit();
	if (nScroll == 1)
		return;
	tPos.x += nScroll;
	if (tPos.y <= 0 || tPos.y >= 480 || tPos.x <= -100 || tPos.x >= 740)
		return;
	ChatNodeCopyString(hNode, szText);
	nString = atoi(szText);
	if (nString <= 0 || nString >= 65535)
		return;
	pwszString = (const WORD *)D2LangStrGetStringByIndex(nString);
	if (!pwszString)
		return;
	Unicode wszString[200];

	memset(wszString, 0, sizeof(wszString));

	nLength = D2LangUnicodestrlen(pwszString);
	if (nLength >= 200)
		nLength = 199;
	D2LangUnicodestrncpy(wszString, pwszString, nLength);
	UITextDrawUnitNode(ptUnit, hNode, (const WORD *)wszString, &tPos);
}

static int UITextUpdateScroll(TEXTBOX *ptNode)
{
	int nPlaying;

	nPlaying = (int)D2SoundGetMasterVolume();
	if (!sgTextState.dwSoundInst || SoundInstTestChannelPlaying(sgTextState.dwSoundInst) || !nPlaying)
	{
		sgTextState.dwSoundInst = 0;
		if (UITextDrawScrollNode(ptNode))
		{
			sgTextState.fScrollEnded = 1;
			if (!sgTextState.fHasUnit && sgpTextNodeScrolling)
			{
				UITextFreeNode(sgpTextNodeScrolling);
				sgpTextNodeScrolling = NULL;
				SelectSetNoSelectRect(NULL);
			}
			UITextEndScroll();
			if (sgpfnTextDone)
				return sgpfnTextDone(sgdwTextDoneContext, FALSE, 0);
			if (sgTextState.fPopup == 1)
				sgTextState.fPopup = 0;
			else if (sgTextState.fHasUnit)
				UINPCMenuOnScrollTextEnd(sgTextState.dwUnitId);
			UISetOpenDelay();
			sgTextState.fHasUnit = 0;
			SelectSetNoSelectRect(NULL);
			UITextRegisterHandlers(FALSE);
			return 0;
		}
	}
	return 1;
}

static void UITextEndTalk(void)
{
	if (sgTextState.fHasUnit)
		UINPCMenuOnScrollTextEnd(sgTextState.dwUnitId);
	else
		UITextEndScroll();
	UISetOpenDelay();
	sgTextState.fHasUnit = 0;
}

static void UITextFreePopup(void)
{
	if (sgPopup.pParsedText)
	{
		UITextFreeNode(sgPopup.pParsedText);
		sgPopup.pParsedText = NULL;
	}
}

static BOOL __fastcall UITextDrawScrollNode(TEXTBOX *pTextNode)
{
	RECT tBox;
	TEXTLINE *ptLine;
	TEXTLINE *ptFirst;
	TEXTLINE *ptLast;
	TEXTLINE *ptPrev;
	TEXTLINE *ptNext;
	DWORD dwFont;
	DWORD dwTime;
	DWORD dwElapsed;
	DWORD dwSum;
	DWORD dwScroll;
	DWORD dwFirst;
	DWORD dwLast;
	int nRow;
	int nRows;
	int nSkip;
	int nFirst;
	int nLines;

#line 1933
	D2ASSERT(pTextNode != NULL);
	dwFont = D2WinFontSet(8);
	dwTime = timeGetTime();
	if (!pTextNode->dwStartTime)
	{
		pTextNode->dwLastTime = dwTime;
		pTextNode->dwStartTime = dwTime;
	}
	else
	{
		dwElapsed = (dwTime - pTextNode->dwStartTime) >> 2;
		dwSum = 0;
		if (pTextNode->dwLastTime == dwTime)
		{
			if (!pTextNode->dwFrameTime)
				pTextNode->wFrames++;
			else
			{
				pTextNode->dwFrameSum += pTextNode->dwFrameTime;
				dwSum = pTextNode->dwFrameSum;
			}
		}
		else
		{
			pTextNode->dwFrameSum = 0;
			if (!pTextNode->dwFrameTime && pTextNode->wFrames)
				pTextNode->dwFrameTime = (dwTime - pTextNode->dwLastTime) / pTextNode->wFrames;
			pTextNode->dwLastTime = dwTime;
		}
		pTextNode->dwScroll = (dwSum + dwElapsed) * pTextNode->dwRate;
	}
	if (!sgTextState.dwAtBottom && (sgTextState.dwDisplayBeta || sgTextState.dwScrollShown))
	{
		GfxDrawRect(sgnTextBoxX, sgnTextBoxY - 5, 325, 122, 0, 1);
		tBox.left = sgnTextBoxX - 1;
		tBox.top = sgnTextBoxY - 6;
		tBox.right = sgnTextBoxX + 326;
		tBox.bottom = sgnTextBoxY + 117;
		UIDrawBoxFrame(&tBox);
	}
	ptLine = pTextNode->ptLines;
	ptLast = NULL;
	dwLast = 0;
	dwScroll = pTextNode->dwScroll;
	ptFirst = NULL;
	dwFirst = 0;
	if (dwScroll && ptLine)
	{
		do
		{
			if (dwScroll < 96256)
			{
				nRow = 112 - (int)(dwScroll >> 10);
				if (sgTextState.dwDisplayBeta || sgTextState.dwScrollShown)
					D2WinFontDrawText(ptLine->pwszText, sgnTextBoxX + 16, sgnTextBoxY + nRow, 0, 0);
				if (!ptFirst)
				{
					ptFirst = ptLine;
					dwFirst = dwScroll;
				}
				dwLast = dwScroll;
				ptLast = ptLine;
			}
			if (dwScroll < 18432)
				break;
			ptLine = ptLine->ptNext;
			dwScroll -= 18432;
		}
		while (ptLine);
		if (ptFirst)
		{
			ptPrev = pTextNode->ptLines;
			if (ptPrev != ptFirst)
			{
				do
				{
					ptLine = ptPrev;
					ptPrev = ptPrev->ptNext;
				}
				while (ptPrev != ptFirst);
				if (ptLine)
				{
					nRow = 94 - (int)(dwFirst >> 10);
					nRows = nRow < 18 ? nRow : 18;
					if (sgTextState.dwDisplayBeta || sgTextState.dwScrollShown)
						D2WinFontDrawTextRows(ptLine->pwszText, sgnTextBoxX + 16, sgnTextBoxY + nRow, 3, 0, nRows);
				}
			}
		}
		if (ptLast && (ptNext = ptLast->ptNext) != NULL)
		{
			nRow = 112 - (int)((dwLast + 1024) >> 10);
			nSkip = nRow - 94;
			nRows = (int)D2WinFontGetHeight();
			if (nSkip < nRows)
			{
				nFirst = nSkip;
				nSkip = nRows - nSkip;
				if (sgTextState.dwDisplayBeta || sgTextState.dwScrollShown)
					D2WinFontDrawTextRows(ptNext->pwszText, sgnTextBoxX + 16, sgnTextBoxY + nRow + 19, 0, nFirst, nSkip);
			}
		}
	}
	if (!ptFirst && !ptLast)
	{
		ptLine = pTextNode->ptLines;
		dwScroll = pTextNode->dwScroll;
		while (ptLine->ptNext)
		{
			ptLine = ptLine->ptNext;
			dwScroll -= 18432;
		}
		if (dwScroll < 114688)
		{
			nRow = 112 - (int)((dwScroll + 1024) >> 10);
			nRows = nRow < 18 ? nRow : 18;
			if (nRows && (sgTextState.dwDisplayBeta || sgTextState.dwScrollShown))
				D2WinFontDrawTextRows(ptLine->pwszText, sgnTextBoxX + 16, sgnTextBoxY + nRow, 3, 0, nRows);
		}
	}
	D2WinFontSet(dwFont);
	nLines = (int)pTextNode->dwLines - 1;
	if (nLines <= 0)
		nLines = 1;
	if ((pTextNode->dwScroll >> 10) > (DWORD)(nLines * 18 + 112))
	{
		if (sgfText10143364 == 1)
			sgfText10143364 = 0;
		return TRUE;
	}
	return FALSE;
}

static void __fastcall UITextDrawGlobalMessages(void)
{

	TEXTMSG *ptMsg;
	TEXTMSG *ptPrev;
	TEXTMSG *ptNext;
	WORD **ppwszText;
	DWORD dwFont;
	DWORD dwNow;
	BOOL fHalved;
	int nTop;
	struct { int nX; int nY; } tAt;
	int nRows;
	int nScroll;
	int nLength;
	int nCut;
	int i;

	if (!sgTextState.GlobalMessageDisplayList.wCount)
		return;
	dwFont = D2WinFontSet(13);
	ptMsg = sgTextState.GlobalMessageDisplayList.ptHead;
	nTop = 20;
	if (UIGetState(19))
		nTop = 95;
	tAt.nX = 15;
	nScroll = ScrollGetSplit();
	nRows = 0;
	fHalved = FALSE;
	if (nScroll == -160)
		fHalved = TRUE;
	else if (nScroll == 160)
	{
		fHalved = TRUE;
		tAt.nX = 335;
	}
	for (; ptMsg; ptMsg = ptMsg->ptNext)
	{
		tAt.nY = nTop + nRows * 15;
		ppwszText = ptMsg->apwszTexts;
		for (i = 6; i; i--, ppwszText++)
		{
			if (*ppwszText)
			{
				if (fHalved)
				{
					if ((int)ptMsg->wTexts + nRows <= 18)
					{
						Unicode wszText[400];

						D2LangUnicodestrcpy(wszText, *ppwszText);
						nLength = D2LangUnicodestrlen(wszText);
						for (nCut = nLength; nCut > 0; nCut--)
						{
							if (D2WinFontGetTextWidth(wszText) <= 310)
								break;
							((WORD *)wszText)[nCut] = 0;
						}
						GfxDrawRect(tAt.nX - 5, tAt.nY - 14, D2WinFontGetTextWidthNoCodes(wszText, (DWORD)D2LangUnicodestrlen(wszText)) + 10, 16, 0, 1);
						D2WinFontDrawText(wszText, tAt.nX, tAt.nY, ptMsg->dwColor, 0);
						nRows++;
						tAt.nY += 15;
						if (nCut + 1 < nLength)
						{
							D2LangUnicodestrcpy(wszText, *ppwszText + nCut + 1);
							GfxDrawRect(tAt.nX - 5, tAt.nY - 14, D2WinFontGetTextWidthNoCodes(wszText, (DWORD)D2LangUnicodestrlen(wszText)) + 10, 16, 0, 1);
							D2WinFontDrawText(wszText, tAt.nX, tAt.nY, ptMsg->dwColor, 0);
							nRows++;
							tAt.nY += 15;
						}
					}
				}
				else
				{
					GfxDrawRect(tAt.nX - 4, tAt.nY - 14, D2WinFontGetTextWidthNoCodes(*ppwszText, (DWORD)D2LangUnicodestrlen(*ppwszText)) + 8, 16, 0, 1);
					D2WinFontDrawText(*ppwszText, tAt.nX, tAt.nY, ptMsg->dwColor, 0);
					nRows++;
					tAt.nY += 15;
				}
			}
		}
	}
	ptMsg = sgTextState.GlobalMessageDisplayList.ptHead;
	ptPrev = NULL;
	dwNow = GetTickCount();
	while (ptMsg)
	{
		if (ptMsg->dwEndTick < dwNow)
		{
			sgTextState.GlobalMessageDisplayList.wCount--;
			ptNext = ptMsg->ptNext;
			if (sgTextState.GlobalMessageDisplayList.ptHead == ptMsg)
				sgTextState.GlobalMessageDisplayList.ptHead = ptNext;
			UITextMsgFree(ptMsg);
			if (ptPrev)
				ptPrev->ptNext = ptNext;
			ptMsg = ptNext;
		}
		else
		{
			ptPrev = ptMsg;
			ptMsg = ptMsg->ptNext;
		}
	}
	D2WinFontSet(dwFont);
}

static void __fastcall UITextDrawQuickMessages(void)
{
	TEXTMSG *ptMsg;
	TEXTMSG *ptPrev;
	TEXTMSG *ptNext;
	DWORD dwFont;
	DWORD dwNow;
	int nX;
	int nBoxRank;
	int nTextRank;
	int i;

	if (!sgTextState.QuickMessageDisplayList.wCount)
		return;
	dwFont = D2WinFontSet(13);
	ptMsg = sgTextState.QuickMessageDisplayList.ptHead;
	nX = 15;
	if (UIGetState(6) || UIGetState(17))
		nX = 100;
	if (ptMsg)
	{
		nBoxRank = 0;
		nTextRank = 0;
		do
		{
			for (i = 0; i < 6; i++)
			{
				if (ptMsg->apwszTexts[i])
				{
					GfxDrawRect(nX - 5, 351 - 25 * nBoxRank - i * 25 / 2, D2WinFontGetTextWidthNoCodes(ptMsg->apwszTexts[i], (DWORD)Unicode::strlen(ptMsg->apwszTexts[i])) + 10, 16, 0, 1);
					D2WinFontDrawText(ptMsg->apwszTexts[i], nX, 25 * nTextRank - i * 25 / 2 + 365, ptMsg->dwColor, 0);
				}
			}
			ptMsg = ptMsg->ptNext;
			nBoxRank++;
			nTextRank--;
		}
		while (ptMsg);
	}
	ptMsg = sgTextState.QuickMessageDisplayList.ptHead;
	ptPrev = NULL;
	dwNow = GetTickCount();
	while (ptMsg)
	{
		if (ptMsg->dwEndTick < dwNow)
		{
			sgTextState.QuickMessageDisplayList.wCount--;
			ptNext = ptMsg->ptNext;
			if (sgTextState.QuickMessageDisplayList.ptHead == ptMsg)
				sgTextState.QuickMessageDisplayList.ptHead = ptNext;
			UITextMsgFree(ptMsg);
			if (ptPrev)
				ptPrev->ptNext = ptNext;
			ptMsg = ptNext;
		}
		else
		{
			ptPrev = ptMsg;
			ptMsg = ptMsg->ptNext;
		}
	}
	D2WinFontSet(dwFont);
}

static void UITextSetViewRect(DWORD hView)
{
	GAMERECTLTRB tRect;
	int nX;
	int nY;

	ViewGetRect(hView, &tRect.left, &tRect.top, &tRect.right, &tRect.bottom);
	ViewGetPosition(hView, &nX, &nY);
	SetRect(&sgTextState.rcView, nX, nY, tRect.right - tRect.left + nX, nY - tRect.top + tRect.bottom);
}

void __fastcall UITextDraw(DWORD hView)
{
	TEXTBOX *ptNode;
	UNIT *ptUnit;
	int nDrawn;
	int nPopup;

	sgTextState.dwFrame++;
	nDrawn = 0;
	UITextSetViewRect(hView);
	if (sgTextState.fScrolling == 1)
	{
		sgTextState.nRects = 1;
		sgatTextRects[0].left = sgnTextBoxX;
		sgatTextRects[0].right = sgnTextBoxX + 325;
		sgatTextRects[0].top = sgnTextBoxY;
		sgatTextRects[0].bottom = sgnTextBoxY + 112;
	}
	else
		sgTextState.nRects = 0;
	UnitWalkPlayers(UITextDrawUnitText);
	UnitWalkMonsters(UITextDrawObjectText);
	UnitWalkObjects(UITextDrawObjectText);
	if (sgTextState.fScrolling == 1 && sgpTextNodeScrolling && (sgpTextNodeScrolling->dwState == 1 || sgpTextNodeScrolling->dwState == 0))
	{
		ptNode = sgpTextNodeScrolling;
		nDrawn = sgTextState.fScrollEnded ? (ptNode->dwState = 2, 0) : UITextUpdateScroll(ptNode);
		ptUnit = NULL;
		if (sgTextState.fHasUnit)
			ptUnit = UnitGetFromId(sgTextState.dwUnitId, 1);
		if (UnitTestNoControlUnitOrDead() || (sgTextState.fHasUnit && ptUnit && ptUnit->dwMode == 12))
		{
			if (sgTextState.fHasUnit)
			{
				MsgSendCommandTwoDwords(48, 1, sgTextState.dwUnitId);
				UINPCMenuDropItemsStopSpeech(sgTextState.dwUnitId);
			}
			UITextEndTalk();
			UITextRegisterHandlers(FALSE);
		}
	}
	if (!sgTextState.fPopup)
		goto popup_done;
#line 3396
	sgTextState.bDisplayingStaticInfo ? (void)0 : (FogAssert("sgTextState.bDisplayingStaticInfo", D2_THIS_FILE, __LINE__), exit(-1));
	if (sgPopup.dwEndTick < GetTickCount())
		nPopup = 0;
	else
	{
		nPopup = 1;
		UITextDrawNodeAt(sgPopup.pParsedText, (POINT *)&sgTextState.nPopupX);
	}
	if (!nPopup)
	{
		UITextFreePopup();
		sgTextState.fPopup = 0;
		sgTextState.fHasUnit = 0;
	}
	nDrawn += nPopup;
popup_done:
	if (!nDrawn && sgTextState.fScrolling == 1)
	{
		sgTextState.dwScrollShown = 0;
		sgTextState.fHasUnit = 0;
		sgTextState.fScrollEnded = 1;
		sgTextState.fScrolling = 0;
		UITextRegisterHandlers(FALSE);
	}
	sgTextState.fScrollEnded = 0;
	if (!UIGetState(24))
	{
		UITextDrawGlobalMessages();
		UITextDrawQuickMessages();
	}
	if (sgTextState.pDialog)
		UIDialogDraw(sgTextState.pDialog);
}

DWORD __fastcall UITextGetMessageEndTick(void)
{
	return GetTickCount() + 10000;
}

void __fastcall UITextAddGlobalMessage(const WCHAR *pwszText, BYTE bColor)
{
	TEXTMSG *ptMsg;
	TEXTMSG *ptLast;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	DWORD dwLines;
	DWORD dwFont;
	WORD wCount;
	int nTexts;
	unsigned int i;
	int n;

#line 3464
	ptMsg = (TEXTMSG *)D2ALLOC2(sizeof(TEXTMSG));
	for (i = 0; i < sizeof(TEXTMSG); i++)
		((BYTE *)ptMsg)[i] = 0;
	n = 0;
	ptMsg->ptNext = NULL;
	ptMsg->dwEndTick = GetTickCount() + 10000;
	dwFont = D2WinFontSet(13);
	ptLine = UITextCreateLines(pwszText, &dwLines, 570);
	ptMsg->wTexts = (WORD)(dwLines > 6 ? 6 : dwLines);
	{
		for (; n < (int)dwLines; n++)
		{
			if (n < (int)ptMsg->wTexts)
				ptMsg->apwszTexts[n] = (WORD *)ptLine->pwszText;
			else
			{
#line 3484
				D2FREE2(ptLine->pwszText);
			}
			ptNext = ptLine->ptNext;
#line 3487
			D2FREE2(ptLine);
			ptLine = ptNext;
		}
	}
	ptMsg->dwColor = bColor;
	ptLast = sgTextState.GlobalMessageDisplayList.ptHead;
	if (ptLast)
	{
		wCount = 0;
		while (ptLast->ptNext)
		{
			ptLast = ptLast->ptNext;
			wCount++;
		}
#line 3502
		D2ASSERT(wCount == sgTextState.GlobalMessageDisplayList.wCount - 1);
		ptLast->ptNext = ptMsg;
	}
	else
		sgTextState.GlobalMessageDisplayList.ptHead = ptMsg;
	UITextAddLogMessage(ptMsg);
	sgTextState.GlobalMessageDisplayList.wCount++;
	nTexts = 0;
	ptLast = sgTextState.GlobalMessageDisplayList.ptHead;
	if (sgTextState.GlobalMessageDisplayList.ptHead)
	{
		do
		{
			nTexts += ptLast->wTexts;
			ptLast = ptLast->ptNext;
		} while (ptLast);
	}
	if (nTexts > 18)
	{
		ptMsg = sgTextState.GlobalMessageDisplayList.ptHead;
		sgTextState.GlobalMessageDisplayList.ptHead = sgTextState.GlobalMessageDisplayList.ptHead->ptNext;
		sgTextState.GlobalMessageDisplayList.wCount--;
		UITextMsgFree(ptMsg);
	}
	SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
	if (UIGetState(24) && sgTextState.ptWidget)
	{
		sgTextState.ptWidget->RemoveAllEntries();
		for (ptLast = sgTextState.tList3.ptHead; ptLast; ptLast = ptLast->ptNext)
			sgTextState.ptWidget->AddEntry(ptLast->apwszTexts[0], ptLast->apwszTexts[1], ptLast->apwszTexts[2], ptLast->apwszTexts[3], ptLast->apwszTexts[4], ptLast->apwszTexts[5], 0, ptLast->dwColor, 0, 13);
	}
	D2WinFontSet(dwFont);
}

static void __fastcall UITextAddLogMessage(TEXTMSG *ptFrom)
{
	TEXTMSG *ptMsg;
	TEXTMSG *ptLast;
	TEXTMSG *ptPrev;

	ptMsg = UITextCreateMessageCopy(ptFrom);
	if (sgTextState.tList3.wCount >= 32 && sgTextState.tList3.ptHead)
	{
		ptLast = sgTextState.tList3.ptHead;
		ptPrev = NULL;
		while (ptLast->ptNext)
		{
			ptPrev = ptLast;
			ptLast = ptLast->ptNext;
		}
		if (ptLast)
			UITextMsgFree(ptLast);
		if (ptPrev)
			ptPrev->ptNext = NULL;
		if (sgTextState.tList3.wCount >= 1)
			sgTextState.tList3.wCount--;
	}
	ptMsg->ptNext = sgTextState.tList3.ptHead;
	sgTextState.tList3.wCount++;
	sgTextState.tList3.ptHead = ptMsg;
}

void __fastcall UITextAddQuickMessage(const WORD *pwszText, BYTE bColor)
{
	char szUtf[1024];
	TEXTMSG *ptMsg;
	TEXTMSG *ptLast;
	TEXTMSG *ptHead;
	DWORD dwFont;
	WORD wCount;
	int nLength;
	int nStart;
	int nPart;
	int nSize;
	unsigned int i;

	dwFont = D2WinFontSet(13);
#line 3553
	ptMsg = (TEXTMSG *)D2ALLOC2(sizeof(TEXTMSG));
	for (i = 0; i < sizeof(TEXTMSG); i++)
		((BYTE *)ptMsg)[i] = 0;
	ptMsg->ptNext = NULL;
	ptMsg->dwEndTick = GetTickCount() + 10000;
	nPart = D2LangUnicodestrlen(pwszText);
	nLength = nPart;
	nStart = 0;
	ptMsg->wTexts = 0;
	for (;;)
	{
		while (nPart > 0)
		{
			if (D2WinFontGetTextWidthNoCodes(&pwszText[nStart], nPart) <= 570)
				break;
			nPart--;
		}
		if (nStart + nPart != nLength)
		{
			while (nPart > 0)
			{
				if (D2LangUnicodeisLineBreak(&pwszText[nStart], nPart + 1))
					break;
				nPart--;
			}
		}
		if (!nPart)
			break;
		D2LangUnicodetoUtf(szUtf, &pwszText[nStart], nPart);
		if (ptMsg->wTexts >= 6)
			break;
		nSize = nPart + nPart + 2;
#line 3595
		ptMsg->apwszTexts[ptMsg->wTexts] = (WORD *)D2ALLOC2(nSize);
		memset(ptMsg->apwszTexts[ptMsg->wTexts], 0, nSize);
		D2LangUnicodestrncpy(ptMsg->apwszTexts[ptMsg->wTexts], &pwszText[nStart], nPart);
		ptMsg->wTexts++;
		nStart = nPart;
		nPart = nLength - nPart;
	}
	ptMsg->dwColor = bColor;
	ptLast = sgTextState.QuickMessageDisplayList.ptHead;
	if (ptLast)
	{
		wCount = 0;
		while (ptLast->ptNext)
		{
			ptLast = ptLast->ptNext;
			wCount++;
		}
#line 3621
		D2ASSERT(wCount == sgTextState.QuickMessageDisplayList.wCount - 1);
		ptLast->ptNext = ptMsg;
	}
	else
		sgTextState.QuickMessageDisplayList.ptHead = ptMsg;
	sgTextState.QuickMessageDisplayList.wCount++;
	UITextAddLogMessage(ptMsg);
	if (sgTextState.QuickMessageDisplayList.wCount > 2)
	{
		ptHead = sgTextState.QuickMessageDisplayList.ptHead;
		sgTextState.QuickMessageDisplayList.ptHead = sgTextState.QuickMessageDisplayList.ptHead->ptNext;
		UITextMsgFree(ptHead);
		sgTextState.QuickMessageDisplayList.wCount--;
	}
	if (UIGetState(24) && sgTextState.ptWidget)
	{
		sgTextState.ptWidget->RemoveAllEntries();
		for (ptLast = sgTextState.tList3.ptHead; ptLast; ptLast = ptLast->ptNext)
			sgTextState.ptWidget->AddEntry(ptLast->apwszTexts[0], ptLast->apwszTexts[1], ptLast->apwszTexts[2], ptLast->apwszTexts[3], ptLast->apwszTexts[4], ptLast->apwszTexts[5], 0, ptLast->dwColor, 0, 13);
	}
	D2WinFontSet(dwFont);
	SoundInstCreateOrReuse(6, NULL, 0, 0, 0);
}

void __fastcall UITextSetDoneCallback(PFNTEXTDONE pfnDone, DWORD dwContext)
{
	sgpfnTextDone = pfnDone;
	sgdwTextDoneContext = dwContext;
}

void __fastcall UITextNothing(void)
{
}

void __fastcall UITextNothingSecond(void)
{
}

static void __fastcall UITextStopSound(void)
{
	DWORD hSound;

	if (sgdwTextSound)
	{
		hSound = SoundInstFindHandleBySound(sgdwTextSound);
		if (hSound)
			SoundInstFadeToVolume(hSound, 0, 0, 4);
		sgdwTextSound = 0;
	}
	sgTextState.dwSoundInst = 0;
}

void __fastcall UITextBeginNpcScroll(UNIT *ptUnit, WORD wString, DWORD dwUnused3)
{
	RECT tBox;
	UNIT *ptOther;
	DWORD dwFont;
	DWORD dwSound;

	sgTextState.dwAtBottom = 0;
	sgnTextBoxY = 12;
	sgnTextBoxX = 155;
	sgTextState.dwSendQuestEvent = 0;
	GameButtonsRelease();
	UITextStopSound();
	if (!ptUnit)
	{
		if (sgTextState.fPopup)
		{
			if (sgPopup.pParsedText)
			{
				UITextFreeNode(sgPopup.pParsedText);
				sgPopup.pParsedText = NULL;
			}
			sgTextState.fPopup = 0;
		}
		sgTextState.fHasUnit = 0;
		sgTextState.dwUnitId = 0;
	}
	else
	{
		if (sgTextState.fHasUnit)
		{
			ptOther = UnitGetFromId(sgTextState.dwUnitId, 1);
			if (ptOther && ptOther != ptUnit)
			{
				MsgSendCommandTwoDwords(48, 1, sgTextState.dwUnitId);
				UINPCMenuDropItemsStopSpeech(sgTextState.dwUnitId);
			}
		}
		sgTextState.fHasUnit = 1;
		sgTextState.dwUnitId = ptUnit->dwId;
	}
	tBox.top = sgnTextBoxY;
	tBox.bottom = sgnTextBoxY + 182;
	if (tBox.bottom >= 427)
		tBox.bottom = 427;
	tBox.left = sgnTextBoxX - 10;
	tBox.right = sgnTextBoxX + 335;
	SelectSetNoSelectRect(&tBox);
	if ((WORD)(DWORD)ptUnit == wString)
		SelectClear();
	else
		SelectClear();
	sgTextState.wString = wString;
	if (sgpTextNodeScrolling)
		return;
	sgTextState.fScrollEnded = 0;
	dwFont = D2WinFontSet(8);
	sgpTextNodeScrolling = UITextCreateNode((const WORD *)D2LangStrGetStringByIndex(wString), 0);
#line 4180
	D2ASSERT(sgpTextNodeScrolling != NULL);
	D2WinFontSet(dwFont);
	SoundInstStopSpeech();
	sgTextState.dwSoundInst = 0;
	dwSound = NpcFindSpeechSound(wString);
	if (dwSound)
	{
		UnitSndRemoveSkillSounds(ptUnit);
		sgTextState.dwSoundInst = SoundInstCreateOrReuse(dwSound, UnitGetPlayer(), 5, 0, 0);
		sgdwTextSound = dwSound;
	}
	sgpTextNodeScrolling->dwState = 0;
	sgTextState.fScrolling = 1;
	UITextRegisterHandlers(TRUE);
}

static __inline void UITextReadScrollLine(const WORD **ppwszText, WORD *pwszLine)
{
	int n;
	int i;

	n = 0;
	for (i = 0; i < 100; i++)
		pwszLine[i] = 0;
	for (; n < 100 && **ppwszText != '\n'; n++, (*ppwszText)++)
		pwszLine[n] = **ppwszText;
	if (n < 100 && **ppwszText == '\n')
		(*ppwszText)++;
}

static __inline TEXTLINE * __fastcall UITextCreateScrollLines(const WORD *pwszText, DWORD *pdwLines, WORD *pwRate)
{
	char szRate[100];
	char szNoRate[80];
	char szTooLong[80];
	TEXTLINE *ptFirst;
	TEXTLINE *ptLast;
	TEXTLINE *ptLine;
	const WORD *pwsz;
	BOOL fFirst;
	BOOL fAscii;
	int nLength;
	int i;

	*pdwLines = 0;
	ptLast = NULL;
	ptFirst = NULL;
	fFirst = TRUE;
	while (*pwszText)
	{
		pwsz = pwszText;
		Unicode wszLine[100] = { 0 };
		UITextReadScrollLine(&pwsz, (WORD *)wszLine);
#line 1420
		ptLine = (TEXTLINE *)D2ALLOC2(sizeof(TEXTLINE));
		if (fFirst == TRUE)
		{
			nLength = D2LangUnicodestrlen(wszLine);
			fAscii = TRUE;
			for (i = 0; i < nLength; i++)
			{
				if (wszLine[i].wChar >= 128)
					fAscii = FALSE;
			}
			if (fAscii)
			{
				D2LangUnicodetoUtf(szRate, wszLine, 100);
				*pwRate = (WORD)atoi(szRate);
			}
			else
			{
				wsprintfA(szNoRate, "line 0 of string does not contain scroll rate");
				*pwRate = 8;
			}
			fFirst = FALSE;
			UITextReadScrollLine(&pwsz, (WORD *)wszLine);
		}
		nLength = D2LangUnicodestrlen(wszLine);
		if (D2WinFontGetTextWidth(wszLine) >= 308)
			wsprintfA(szTooLong, "line %d of string is too long", *pdwLines);
#line 1471
		ptLine->pwszText = (const WCHAR *)D2ALLOC2(nLength + nLength + 2);
		D2LangUnicodestrcpy((WORD *)ptLine->pwszText, wszLine);
		ptLine->ptNext = NULL;
		if (ptLast)
			ptLast->ptNext = ptLine;
		else
			ptFirst = ptLine;
		(*pdwLines)++;
		ptLast = ptLine;
		pwszText = pwsz;
	}
	return ptFirst;
}

void __fastcall UITextBeginScroll(WORD wString, BOOL fBottom, BOOL fQuestEvent)
{
	RECT tBox;
	DWORD dwFont;
	DWORD dwSound;

	if (!fBottom)
	{
		sgTextState.dwAtBottom = 0;
		sgnTextBoxY = 12;
		sgnTextBoxX = 155;
	}
	else
	{
		sgTextState.dwAtBottom = 1;
		sgnTextBoxY = 261;
		sgnTextBoxX = 0;
	}
	GameButtonsRelease();
	UITextStopSound();
	sgTextState.fHasUnit = 0;
	tBox.top = sgnTextBoxY;
	tBox.bottom = sgnTextBoxY + 182;
	if (tBox.bottom >= 427)
		tBox.bottom = 427;
	tBox.left = sgnTextBoxX - 10;
	tBox.right = sgnTextBoxX + 335;
	SelectSetNoSelectRect(&tBox);
	SelectClear();
	sgTextState.wString = wString;
	if (sgpTextNodeScrolling)
		return;
	sgTextState.fScrollEnded = 0;
	dwFont = D2WinFontSet(8);
	sgpTextNodeScrolling = UITextCreateNode((const WORD *)D2LangStrGetStringByIndex(wString), 0);
#line 4243
	D2ASSERT(sgpTextNodeScrolling != NULL);
	D2WinFontSet(dwFont);
	sgpTextNodeScrolling->dwState = 0;
	sgTextState.fScrolling = 1;
	sgTextState.dwScrollShown = 1;
	UITextRegisterHandlers(TRUE);
	dwSound = NpcFindSpeechSound(wString);
	if (dwSound)
	{
		sgTextState.dwSoundInst = SoundInstCreateOrReuse(dwSound, UnitGetPlayer(), 5, 0, 0);
		sgdwTextSound = dwSound;
	}
	if ((wString == 127 || wString == 396) && fQuestEvent)
		sgTextState.dwSendQuestEvent = 1;
}

static void UITextFreePopupNode(void)
{
	if (sgPopup.pParsedText)
	{
		UITextFreeNode(sgPopup.pParsedText);
		sgPopup.pParsedText = NULL;
	}
}

void __fastcall UITextCreatePopup(WORD wString)
{
	TEXTBOX *ptNode;
	const WORD *pwszText;
	DWORD dwFont;

	UITextFreePopupNode();
	pwszText = (const WORD *)D2LangStrGetStringByIndex(wString);
	dwFont = D2WinFontSet(13);
	sgPopup.pParsedText = UITextCreateNode(pwszText, 3);
	D2WinFontSet(dwFont);
	if (!sgPopup.pParsedText)
		return;
	sgPopup.pParsedText->dwState = 1;
	sgPopup.dwEndTick = (D2LangUnicodestrlen(pwszText) + 25) * 200 + GetTickCount();
	sgTextState.bDisplayingStaticInfo = 1;
	sgTextState.fPopup = 1;
	sgTextState.nPopupY = 100 - ((DWORD)sgPopup.pParsedText->wHeight >> 2);
	sgTextState.nPopupX = 320 - ((DWORD)sgPopup.pParsedText->wWidth >> 1);
}

DWORD __fastcall UITextGetDisplayBeta(void)
{
	return sgTextState.dwDisplayBeta;
}

UNIT * __fastcall UITextGetScrollUnit(void)
{
	if (sgTextState.fHasUnit)
		return UnitGetFromId(sgTextState.dwUnitId, 1);
	return NULL;
}

#define StrGetStringByIndex(nString)	((const WORD *)D2LangStrGetStringByIndex(nString))
#define MAX_GLOBAL_MESSAGE_LEN	306
#define MAX_PLR_NAME_LEN		16
enum
{
	strPlayerDropped1 = 3639,
	strPlayerDropped2 = 3640,
	strPlayerJoined = 3641,
	strPlayerQuit = 3642,
	strPlayerNotInGame = 3645,
	strPlayerNotInBattlenet = 3646,
	strPlayerNotListening = 3652,
};

void __fastcall UITextShowEventMessage(SCMD_53 *ptCmd)
{
	Unicode wszText[MAX_GLOBAL_MESSAGE_LEN];
	Unicode wszName[MAX_PLR_NAME_LEN];
	Unicode wszName2[MAX_PLR_NAME_LEN];
	const Unicode *pwszWhat;
	const char *pszName;
	DWORD dwRecord;
	ROSTERINFO *ptRoster;
	DWORD dwString;
	BOOL fKnown;

	if (strlen(ptCmd->szName) >= 15)
		ptCmd->szName[15] = 0;
	switch (ptCmd->bKind)
	{
		case 10:
			if (ptCmd->szName[0])
			{
				Unicode::win2Unicode(wszName, ptCmd->szName, 16);
				D2LangUnicodestrcpy(wszText, wszName);
				D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4134));
			}
			else
				D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4135));
			break;
		case 9:
			D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4047));
			break;
		case 8:
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4044));
			break;
		case 0:
#line 4430
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerDropped1) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3639));
			break;
		case 1:
#line 4436
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerDropped2) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3640));
			break;
		case 2:
#line 4442
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerJoined) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			if (strlen(ptCmd->u18.szName2))
			{
				Unicode wszOther[MAX_PLR_NAME_LEN];

				Unicode::win2Unicode(wszOther, ptCmd->u18.szName2, 16);
				D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(3643), wszName, wszOther);
			}
			else
				D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(3641), wszName);
			break;
		case 3:
#line 4456
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerQuit) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			if (strlen(ptCmd->u18.szName2))
			{
				Unicode wszOther[MAX_PLR_NAME_LEN];

				Unicode::win2Unicode(wszOther, ptCmd->u18.szName2, 16);
				D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(3644), wszName, wszOther);
			}
			else
				D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(3642), wszName);
			break;
		case 4:
#line 4470
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerNotInGame) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3645));
			break;
		case 13:
#line 4476
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerNotListening) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3652));
			break;
		case 5:
#line 4482
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerNotInBattlenet) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3646));
			break;
		case 6:
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			fKnown = TRUE;
			switch (ptCmd->bWhat)
			{
				case 0:
					if (!strlen(ptCmd->u18.szName2))
					{
						fKnown = FALSE;
						break;
					}
					Unicode::win2Unicode(wszName2, ptCmd->u18.szName2, 16);
					dwString = 3648;
					pwszWhat = wszName2;
					break;
				case 1:
					if (!ptCmd->u18.szName2[0])
					{
						dwRecord = MonsterTblsGetStats(ptCmd->dwArg);
						if (!dwRecord)
						{
							fKnown = FALSE;
							break;
						}
						dwString = 3647;
						pwszWhat = (const Unicode *)(dwRecord + 60);
					}
					else
					{
						WORD wClass = ptCmd->u18.wClass;

						dwString = 3648;
						pwszWhat = (const Unicode *)(MonsterTblsGetSuperUnique((DWORD)wClass - 65493) + 60);
					}
					break;
				case 2:
					dwRecord = ObjTblsGetObject(ptCmd->dwArg);
					if (!dwRecord)
					{
						fKnown = FALSE;
						break;
					}
					dwString = 3647;
					if (ptCmd->dwArg == 11)
						pwszWhat = (const Unicode *)D2LangStrGetStringByIndex(3224);
					else
						pwszWhat = (const Unicode *)(dwRecord + 64);
					break;
				default:
					fKnown = FALSE;
					break;
			}
			if (!fKnown)
			{
				D2LangUnicodestrcpy(wszText, wszName);
				D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3649));
				break;
			}
			if (Unicode::strlen((const WORD *)D2LangStrGetStringByIndex(dwString)) + Unicode::strlen(pwszWhat) + 16 >= 306)
			{
				ErrorManagerLog("text.cpp %d %d %d %d\n", dwString & 65535, Unicode::strlen(wszName), Unicode::strlen((const Unicode *)D2LangStrGetStringByIndex(dwString)), Unicode::strlen(pwszWhat));
				return;
			}
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
			D2LangUnicodestrcat(wszText, pwszWhat);
			break;
		case 7:
		{
			char szName[16];

			ptRoster = RosterFindEntry(ptCmd->dwArg);
			Unicode wszOther[MAX_PLR_NAME_LEN];

			if (ptRoster)
			{ pszName = RosterGetName(ptRoster); strcpy(szName, pszName); }
			else
			{ pszName = ""; strcpy(szName, pszName); }

			Unicode::win2Unicode(wszOther, szName, 16);
			D2LangUnicodestrcpy(wszText, wszOther);
			switch (ptCmd->bWhat)
			{
				case 1:
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4024));
					break;
				case 2:
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4025));
					break;
				case 3:
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4026));
					SoundInstCreateOrReuse(14, NULL, 0, 0, 0);
					UITextAddQuickMessage((const WORD *)wszText, ptCmd->bColor);
					return;
				case 4:
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4027));
					break;
				case 5:
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4028));
					break;
				case 6:
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4029));
					break;
				case 7:
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4030));
					break;
				case 8:
					D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4031));
					D2LangUnicodestrcat(wszText, wszOther);
					break;
				case 9:
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4032));
					break;
			}
			UITextAddQuickMessage((const WORD *)wszText, ptCmd->bColor);
			return;
		}
		case 11:
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(1691), wszName);
			break;
		case 15:
			D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(3651), ptCmd->dwArg);
			break;
		default:
			return;
	}
	UITextAddGlobalMessage((const WCHAR *)wszText, ptCmd->bColor);
}

static void UITextSetTextList(BYTE *pbData)
{
	if (sgdwText10143340)
		TextListFree(sgdwText10143340);
	sgdwText10143340 = TextListNew(0);
	TextListUnpack(sgdwText10143340, pbData);
	TextListSort(sgdwText10143340);
}

DWORD UITextGetUnitClass(UNIT *ptUnit)
{
	return ptUnit->dwClassId;
}

void __fastcall UITextShowOverheadMessage(SCMD_20 *ptCmd)
{
	char szText[20];
	UNIT *ptUnit;

	if (ptCmd->bKind == 1)
	{
		ptUnit = UnitGetFromId(ptCmd->dwId, 1);
		if (ptUnit && ptCmd->field_06 == 1 && ptCmd->field_08 == 3)
		{
			if (ptUnit->ptChatNode)
				ChatNodeFree(0, ptUnit->ptChatNode);
			sprintf(szText, "%d", ptCmd->wString);
			ptUnit->ptChatNode = ChatNodeNew(0, szText, sgTextState.dwFrame);
			return;
		}
		UITextSetTextList(&ptCmd->field_06);
		return;
	}
	if (ptCmd->bKind == 2)
	{
		ptUnit = UnitGetFromId(ptCmd->dwId, 2);
		if (ptCmd->field_08 == 3)
		{
			UITextCreatePopup(ptCmd->wString);
			return;
		}
		sgTextState.wObjectClassId = 0;
		if (ptUnit)
			sgTextState.wObjectClassId = (WORD)UITextGetUnitClass(ptUnit);
		UITextBeginScroll(ptCmd->wString, 0, 1);
		return;
	}
	TextListFree(sgdwText10143340);
	sgdwText10143340 = 0;
}

static void __fastcall UITextSetNodeSizes(TEXTBOX *ptNode)
{
	TEXTLINE *ptLine;
	int nWidest;
	int nWidth;

	ptNode->dwScroll = 0;
	nWidest = 0;
	ptNode->dwRate = ptNode->wRate;
	for (ptLine = ptNode->ptLines; ptLine; ptLine = ptLine->ptNext)
	{
		nWidth = D2WinFontGetTextWidth(ptLine->pwszText);
		if (nWidest <= nWidth)
			nWidest = nWidth;
	}
	ptNode->wWidth = (WORD)(nWidest + 20);
	ptNode->wHeight = (WORD)((WORD)ptNode->dwLines * 15 + 6);
}

void __fastcall UITextFreeChatNode(DWORD hNode)
{
	TEXTBOX *ptNode;

	ptNode = (TEXTBOX *)ChatNodeGetTextBox(hNode);
	if (ptNode)
	{
		UITextFreeNode(ptNode);
		ChatNodeSetTextBox(hNode, 0);
	}
	ChatNodeFree(0, hNode);
}

void __fastcall UITextShowPlayerChat(SCMD_1F *ptCmd)
{

	UNIT *ptUnit;
	DWORD hNode;
	int nName;
	int nText;
	int i;

	if (ptCmd->bType == 0 && !RosterTestNotSquelched(ptCmd->dwId))
		return;
	Unicode wszText[256];

	if (ptCmd->unobserved_02 == 7 || ptCmd->unobserved_02 == 12 || ptCmd->unobserved_02 == 9 || ptCmd->unobserved_02 == 6)
		ChatWin2Unicode(wszText, ptCmd->szText, ptCmd->unobserved_02);
	else
		D2LangUnicodewin2Unicode(wszText, ptCmd->szText, 256);
	wszText[255].wChar = 0;
	if (ptCmd->bKind == 4)
	{
		UITextAddGlobalMessage((const WCHAR *)wszText, ptCmd->bColor);
		return;
	}
	ptUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	Unicode wszMsg[612];

	Unicode wszMsg2[612];

	Unicode wszName[16];

	if (ptCmd->bKind == 6)
	{
		D2LangUnicodewin2Unicode(wszMsg2, ptCmd->szText, 256);
		D2LangUnicodewin2Unicode(wszName, ptCmd->szName, 16);
		D2LangUnicodesprintf(612, wszMsg, (DWORD)D2LangStrGetStringByIndex(3658), wszName, wszMsg2);
		UIStripColorCodes(wszMsg);
		UITextAddGlobalMessage((const WCHAR *)wszMsg, 2);
		return;
	}
	if (ptCmd->bKind == 2)
	{
		nName = strlen(ptCmd->szName);
		nText = strlen(ptCmd->szText);
		if (nName > 0 && nName < 16)
		{
			D2LangUnicodewin2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszMsg, wszName);
			D2LangUnicodestrcat(wszMsg, (const WORD *)D2LangStrGetStringByIndex(3654));
			D2LangUnicodestrcpy(wszMsg2, wszText);
			D2LangUnicodestrcat(wszMsg, wszMsg2);
			UITextAddGlobalMessage((const WCHAR *)wszMsg, 2);
			return;
		}
		if (nText > 305)
		{
#line 4766
			ErrorManagerLog("invalid msg len at %d of %s\n", __LINE__, D2_THIS_FILE);
			return;
		}
		D2LangUnicodestrcpy(wszMsg, wszText);
		UITextAddGlobalMessage((const WCHAR *)wszMsg, 2);
		return;
	}
	else if (ptCmd->bKind == 1)
	{
		if (ptCmd->bType == 0 || ptCmd->bType == 1)
		{
			UITextAddGlobalMessage((const WCHAR *)wszText, ptCmd->bColor);
			return;
		}
		nName = strlen(ptCmd->szName);
		nText = strlen(ptCmd->szText);
		if (nName > 0 && nName < 16)
		{
			Unicode wszName2[16];

			D2LangUnicodewin2Unicode(wszName2, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszMsg, wszName2);
			UIPrependColorCode((WORD *)wszMsg, 4);
			D2LangUnicodestrcpy(wszMsg2, (const WORD *)D2LangStrGetStringByIndex(4048));
			D2LangUnicodestrcat(wszMsg2, wszText);
			UIPrependColorCode((WORD *)wszMsg2, 0);
			D2LangUnicodestrcat(wszMsg, wszMsg2);
			UITextAddGlobalMessage((const WCHAR *)wszMsg, ptCmd->bColor);
			return;
		}
		if (nText > 305)
		{
#line 4811
			ErrorManagerLog("invalid msg len at %d of %s\n", __LINE__, D2_THIS_FILE);
			return;
		}
	}
	else if (ptCmd->bKind == 5)
	{
		int nLanguage = ptCmd->unobserved_02;

		if (!ptUnit)
			return;
		if (!strlen(ptCmd->szText))
		{
			if (ptUnit->ptChatNode)
				ChatNodeFree(0, ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
			return;
		}
		hNode = ChatNodeNew(0, ptCmd->szText, sgTextState.dwFrame);
		WaypointSetChatNodeMessageByte(hNode, nLanguage);
		if (ptUnit->ptChatNode)
			ChatNodeFree(0, ptUnit->ptChatNode);
		ptUnit->ptChatNode = hNode;
		return;
	}
	else
	{
#line 4826
		ErrorManagerLog("invalid msg param at %d of %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	D2LangUnicodestrcpy(wszMsg, wszText);
	UITextAddGlobalMessage((const WCHAR *)wszMsg, ptCmd->bColor);
}

void __fastcall UITextClearUnitChat(SCMD_69 *ptCmd)
{
	UNIT *ptUnit;

	ptUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (ptUnit->ptChatNode)
		ChatNodeFree(0, ptUnit->ptChatNode);
	ptUnit->ptChatNode = 0;
}

DWORD __fastcall UITextGetTextList(void)
{
	return sgdwText10143340;
}

const WORD * __fastcall UITextGetKeyString(WORD wKey)
{
	int nStart;
	int nEnd;
	int i;

	if (sgatTextKeys[100].wKey > wKey)
	{
		nStart = 0;
		nEnd = 100;
	}
	else
	{
		nEnd = sgnTextKeys;
		nStart = 100;
	}
	for (i = nStart; i < nEnd; i++)
	{
		if (sgatTextKeys[i].wKey == wKey)
			return (const WORD *)D2LangStrGetStringByIndex(sgatTextKeys[i].wString);
	}
	return (const WORD *)D2LangStrGetStringByIndex(3724);
}

void __fastcall UITextEndScrollFreeList(void)
{
	UITextEndScroll();
	sgTextState.dwScrollShown = 0;
	if (sgdwText10143340)
	{
		TextListFree(sgdwText10143340);
		sgdwText10143340 = 0;
	}
}

static void __fastcall UITextEndScroll(void)
{
	SelectSetNoSelectRect(NULL);
	if (sgpTextNodeScrolling)
	{
		UITextFreeNode(sgpTextNodeScrolling);
		sgpTextNodeScrolling = NULL;
	}
	UITextStopSound();
	UITextRegisterHandlers(FALSE);
	if (sgTextState.dwSendQuestEvent)
	{
		MsgSendCommandTwoDwords(49, (DWORD)-1, sgTextState.wString);
		sgTextState.dwSendQuestEvent = 0;
	}
}

void __stdcall UITextAnswerCloseScroll(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	UIChangeState(16, 2, 0);
	UITextFreeScrollCels();
}

void __stdcall UITextOnScrollButtonDown(_PARAMS *ptMsg)
{
	if ((WORD)(ptMsg->dwLParam >> 16) >= 432 || (WORD)ptMsg->dwLParam >= 320)
		return;
	UIChangeState(16, 2, 0);
	UITextFreeScrollCels();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	GameButtonsRelease();
}

void __fastcall UITextOnScrollPanelClosed(void)
{
}

void __fastcall UITextDrawScroll(void)
{
	DWORD dwCode;

	if (!sgTextState.ptScrollItem)
		return;
	dwCode = sgTextState.ptScrollItem->code;
	if (dwCode == 544435042)
	{
		UITextDrawScrollRunes(0);
		return;
	}
	if (dwCode == 543452002)
	{
		if (!sgdwText10143350)
		{
			UITextDrawScrollRunes(1);
			return;
		}
		UITextDrawScrollOpen();
		return;
	}
	if (dwCode == 540111476)
		UITextDrawScrollOpen();
}

static void __fastcall UITextDrawScrollOpen(void)
{
	D2CELCONTEXT tCelContext;
	char szPath[260];
	HCELFILE hCelFile;

	D2GfxScaleFillSpan(0, 0, 320, 432, 0, 5);
	hCelFile = sghTextCel1014337c;
	if (!hCelFile)
	{
		wsprintfA(szPath, "%s\\UI\\MENU\\scroin", "DATA\\GLOBAL");
		hCelFile = ArchiveLoadCel(szPath, 0);
		sghTextCel1014337c = hCelFile;
	}
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = hCelFile;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 0, 371, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 256, 371, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 0, 432, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 256, 432, -1, 5, 0);
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = 10;
	D2GfxScaleDrawCel(&tCelContext, 277, 419, -1, 5, 0);
}

static void __fastcall UITextDrawScrollRunes(BOOL fDraw)
{
	D2CELCONTEXT tCelRune;
	D2CELCONTEXT tCelGlow;
	DWORD dwFont;
	int nStep;
	int nMode;
	WORD w;
	int i, k;

	if (!UnitGetPlayer())
		return;
	memset(&tCelRune, 0, sizeof(tCelRune));
	UITextDrawScrollOpen();
	if (!sghTextCel10143378)
	{
		char szPath[260] = "";

		sprintf(szPath, "%s\\%s", "DATA\\GLOBAL", "UI\\menu\\scroin2");
		sghTextCel10143378 = ArchiveLoadCel(szPath, 0);
	}
	if (!sghTextCel10143374)
	{
		char szPath[260] = "";

		sprintf(szPath, "%s\\%s", "DATA\\GLOBAL", "UI\\menu\\scroin3");
		sghTextCel10143374 = ArchiveLoadCel(szPath, 0);
	}
	if (!fDraw)
		return;
	dwFont = D2WinFontSet(5);
	tCelRune.hCelFile = sghTextCel10143378;
	if (!sgTextState.dwRuneTick)
	{
		sgTextState.dwRuneTick = GetTickCount();
		sgTextState.dwRuneStep = 0;
	}
	else if (sgTextState.dwRuneTick + 50 < GetTickCount())
	{
		sgTextState.dwRuneTick = GetTickCount();
		sgTextState.dwRuneStep++;
	}
	for (i = 0; i < 5; i++)
	{
		if (sgTextState.dwRuneStep <= sgadwTextRuneStart[i])
			continue;
		nStep = (int)(sgTextState.dwRuneStep - sgadwTextRuneStart[i]);
		tCelRune.dwFrame = i;
		nMode = 5;
		if (nStep == 1)
		{
			SoundInstCreateOrReuse(2080, NULL, 0, 0, 0);
			nMode = 0;
		}
		else if (nStep < 5)
			nMode = 0;
		else if (nStep < 10)
			nMode = 1;
		else if (nStep < 15)
			nMode = 2;
		w = sgawTextRunes[i];
		if (w >= 6)
			continue;
#line 5642
		D2ASSERT(w < arrsize(sgRunePos));
		D2GfxScaleDrawCel(&tCelRune, sgRunePos[w].x, sgRunePos[w].y, -1, nMode, 0);
		memset(&tCelGlow, 0, sizeof(tCelGlow));
		tCelGlow.hCelFile = sghTextCel10143374;
		tCelGlow.dwFrame = nStep >= 21 ? 0 : nStep;
		D2GfxScaleDrawCel(&tCelGlow, sgatTextRuneGlow[w].x, sgatTextRuneGlow[w].y, -1, 3, 0);
	}
	D2WinFontSet(dwFont);
}

void __fastcall UITextSetScrollRunes(SCMD_49 *ptCmd)
{
	if (ptCmd->wKind != 4)
		return;
	memcpy(sgawTextRunes, ptCmd->awArg, sizeof sgawTextRunes);
	sgdwText10143350 = 0;
}

void __fastcall UITextOpenScroll(UNIT *ptItem, ITEMSTXT *ptItemStats)
{
	sgTextState.ptScrollItem = ptItemStats;
	UIChangeState(16, 2, 0);
	GameButtonsRelease();
	if (sgTextState.ptScrollItem->code == 543452002)
	{
		sgdwText10143350 = 1;
		MsgSendCommandDword(62, ptItem->dwId);
		sgTextState.field_30 = 0;
		return;
	}
	sgdwText10143350 = 0;
	sgTextState.field_30 = 1;
}

BOOL __fastcall UITextIsScrollUp(void)
{
	return sgpTextNodeScrolling != NULL;
}

void __fastcall UITextFreeMessages(void)
{
	UITextFreeMessageListI(&sgTextState.GlobalMessageDisplayList);
	UITextFreeMessageListI(&sgTextState.tList3);
}

void __fastcall UITextCreateMessageLog(void)
{
	TEXTMSG *ptMsg;

	if (sgTextState.pDialog)
		return;
	sgTextState.pDialog = UIDialogCreateWithFrame(5, 30, UITextCloseMessageLog, 0, 0, 0, 0, 620, 350, 0, 0);
	UIDialogSetHighlightMode(sgTextState.pDialog, 1);
	UIDialogAddLine(sgTextState.pDialog, (const WCHAR *)D2LangStrGetStringByIndex(4035), 21, 0, 4, 1, NULL, FALSE);
	UIDialogAddLine(sgTextState.pDialog, (const WCHAR *)D2LangStrGetStringByIndex(4144), 315, 0, 0, 1, UITextCloseMessageLog, TRUE);
	sgTextState.ptWidget = new ListBoxWrapper(5, 65, 620, 280, 2, 0, 1, NULL);
	if (!sgTextState.ptWidget)
		return;
	UIDialogAddWidget(sgTextState.pDialog, sgTextState.ptWidget, 25, 30);
	for (ptMsg = sgTextState.tList3.ptHead; ptMsg; ptMsg = ptMsg->ptNext)
		sgTextState.ptWidget->AddEntry(ptMsg->apwszTexts[0], ptMsg->apwszTexts[1], ptMsg->apwszTexts[2], ptMsg->apwszTexts[3], ptMsg->apwszTexts[4], ptMsg->apwszTexts[5], 0, ptMsg->dwColor, 0, 13);
	UIDialogSetHighlightLine(sgTextState.pDialog, -1);
}

static BOOL __fastcall UITextCloseMessageLog(void)
{
	UIChangeState(24, 1, 0);
	return TRUE;
}

void __fastcall UITextDestroyMessageLog(void)
{
	if (sgTextState.pDialog != NULL)
	{
		UIDialogDestroy(sgTextState.pDialog);
		sgTextState.pDialog = NULL;
	}
	if (sgTextState.ptWidget != NULL)
	{
		delete sgTextState.ptWidget;
		sgTextState.ptWidget = NULL;
	}
}

void __cdecl UITextExpireGlobalMessages(void)
{
	TEXTMSG *ptMsg;

	for (ptMsg = sgTextState.GlobalMessageDisplayList.ptHead; ptMsg; ptMsg = ptMsg->ptNext)
		ptMsg->dwEndTick = 0;
}

void __fastcall UITextFreeLines(TEXTLINE *ptLines)
{
	TEXTLINE *ptNext;

	while (ptLines)
	{
		ptNext = ptLines->ptNext;
#line 5936
		D2FREE2(ptLines->pwszText);
#line 5937
		D2FREE2(ptLines);
		ptLines = ptNext;
	}
}

void __fastcall UITextShowSpeechForSound(UNIT *ptUnit, int nSound)
{
	char szText[12];
	TEXTSPEECH *ptSpeech;
	DWORD hNode;
	int nLanguage;
	int i;

	if (!ptUnit)
		return;
	nLanguage = StrGetUseLanguage();
	if (nLanguage < 6 || (nLanguage > 7 && nLanguage != 9))
		return;
	if (nSound < 2303 || nSound > 3553)
		return;
	ptSpeech = sgapTextSpeech[ptUnit->dwClassId];
	for (i = 0; i < 64; i++, ptSpeech++)
	{
		if ((int)ptSpeech->wSound != nSound)
			continue;
		sprintf(szText, "*%d", ptSpeech->wNumber);
		nLanguage = StrGetUseLanguage();
		if (!strlen(szText))
		{
			if (ptUnit->ptChatNode)
				ChatNodeFree(0, ptUnit->ptChatNode);
			ptUnit->ptChatNode = 0;
			continue;
		}
		hNode = ChatNodeNew(0, szText, sgTextState.dwFrame);
		WaypointSetChatNodeMessageByte(hNode, nLanguage);
		if (ptUnit->ptChatNode)
			ChatNodeFree(0, ptUnit->ptChatNode);
		ptUnit->ptChatNode = hNode;
	}
}

