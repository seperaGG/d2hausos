#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\text.cpp"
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
 	DWORD		dwObjectId;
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
DWORD sgadwTextUnused[4];
static RECT sgatTextRects[16];
static TEXTBOX *sgpTextNodeScrolling;
typedef TEXTSTATE T_sgTextState;
static TEXTSTATE sgtTextStateBlock;
#define sgTextState (*(T_sgTextState *)((BYTE *)&sgtTextStateBlock + 0))
static TEXTPOPUP sgPopup;
static DWORD sgdwHintList;
static WORD sgawRunes[6];
static DWORD sgdwTextBox10143350;
static DWORD sgdwTextUnused10143354[1] = { 0 };
static PFNTEXTDONE sgpfnTextDone = NULL;
static DWORD sgdwTextDoneContext = 0;
static DWORD sgdwTextSound = 0;
static BOOL sgfText10143364 = 0;
static BOOL sgfTextRegistered = 0;
static DWORD sgadwTextUnused1014336c[1] = { 0 };
static HCELFILE sghTextCel10143374 = NULL;
static HCELFILE sghTextCel10143378 = NULL;
static HCELFILE sghTextCel1014337c = NULL;
extern int gnUiPanelX;
extern int gnUiPanelY;
static int sgnTextBoxY = 12;
static int sgnTextStart = (gnScreenWidth - 325) / 2;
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
static TEXTKEY sgatTextKeys[527] =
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
	{ 20000, 938 },
	{ 20001, 938 },
	{ 20077, 22618 },
	{ 20078, 22618 },
	{ 20079, 22618 },
	{ 20080, 22618 },
	{ 20081, 22618 },
	{ 20082, 22618 },
	{ 20083, 22618 },
	{ 20084, 22618 },
	{ 20085, 22618 },
	{ 20086, 22618 },
	{ 20087, 22618 },
	{ 20088, 22618 },
	{ 20089, 22618 },
	{ 20090, 22618 },
	{ 20091, 22618 },
	{ 20092, 22618 },
	{ 20093, 22618 },
	{ 20094, 22618 },
	{ 20095, 22618 },
	{ 20096, 22622 },
	{ 20097, 22622 },
	{ 20098, 22622 },
	{ 20099, 22622 },
	{ 20100, 22622 },
	{ 20101, 22622 },
	{ 20102, 22622 },
	{ 20103, 22622 },
	{ 20104, 22622 },
	{ 20105, 22622 },
	{ 20106, 22622 },
	{ 20107, 22622 },
	{ 20108, 22622 },
	{ 20109, 22622 },
	{ 20110, 22622 },
	{ 20111, 22622 },
	{ 20112, 22622 },
	{ 20113, 22622 },
	{ 20114, 22622 },
	{ 20115, 22622 },
	{ 20116, 22627 },
	{ 20117, 22627 },
	{ 20118, 22627 },
	{ 20119, 22627 },
	{ 20120, 22627 },
	{ 20121, 22627 },
	{ 20122, 22627 },
	{ 20123, 22627 },
	{ 20124, 22627 },
	{ 20125, 22627 },
	{ 20126, 22627 },
	{ 20127, 22627 },
	{ 20128, 22627 },
	{ 20129, 22627 },
	{ 20130, 22627 },
	{ 20131, 22627 },
	{ 20136, 22627 },
	{ 20132, 22627 },
	{ 20133, 22627 },
	{ 20134, 22627 },
	{ 20135, 22627 },
	{ 20137, 22633 },
	{ 20140, 22633 },
	{ 20139, 22633 },
	{ 20141, 22633 },
	{ 20142, 22633 },
	{ 20143, 22633 },
	{ 20144, 22633 },
	{ 20145, 22633 },
	{ 20146, 22633 },
	{ 20147, 22633 },
	{ 20148, 22633 },
	{ 20149, 22633 },
	{ 20150, 22633 },
	{ 20151, 22633 },
	{ 20152, 22633 },
	{ 20153, 22637 },
	{ 20154, 22637 },
	{ 20155, 22637 },
	{ 20156, 22637 },
	{ 20157, 22637 },
	{ 20158, 22637 },
	{ 20159, 22637 },
	{ 20160, 22637 },
	{ 20161, 22637 },
	{ 20162, 22637 },
	{ 20163, 22637 },
	{ 20002, 22641 },
	{ 20166, 22637 },
	{ 20165, 22637 },
	{ 20167, 22637 },
	{ 20168, 22637 },
	{ 20164, 22637 },
	{ 20169, 22641 },
	{ 20170, 22641 },
	{ 20171, 22641 },
	{ 20172, 22641 },
	{ 20173, 22641 },
	{ 20174, 22641 },
	{ 20175, 22641 },
	{ 20176, 22641 },
	{ 20177, 22641 },
	{ 20178, 22641 },
	{ 20179, 22641 },
	{ 20180, 22641 },
};
static int sgnTextKeys = 527;
static POINT sgRunePos[5] = { { 242, 104 }, { 255, 222 }, { 148, 310 }, { 47, 222 }, { 75, 104 } };
static POINT sgatTextRuneGlow[5] = { { 303, 161 }, { 322, 242 }, { 254, 290 }, { 190, 238 }, { 211, 162 } };
static DWORD sgadwTextRuneStart[5] = { 0, 12, 24, 36, 48 };
static TEXTSPEECH sgaatTextSpeech[7][74] =
{
	{
		{ 2953, 1069 }, { 2954, 1070 }, { 2937, 1072 }, { 2938, 1071 }, { 2939, 1073 }, { 2940, 1074 }, { 2941, 1075 }, { 2942, 1076 },
		{ 2943, 1078 }, { 2944, 1077 }, { 2945, 1080 }, { 2946, 1079 }, { 2947, 1082 }, { 2948, 1081 }, { 2949, 1083 }, { 2950, 1084 },
		{ 2957, 1085 }, { 2958, 1086 }, { 2936, 1087 }, { 2934, 1089 }, { 2935, 1088 }, { 2959, 1091 }, { 2960, 1090 }, { 2955, 1094 },
		{ 2956, 1093 }, { 2975, 1095 }, { 2969, 1100 }, { 2966, 1105 }, { 2971, 1110 }, { 2972, 1115 }, { 2970, 1120 }, { 2968, 1130 },
		{ 2963, 1135 }, { 2962, 1140 }, { 2973, 1145 }, { 2967, 1150 }, { 2974, 1155 }, { 2976, 1160 }, { 2964, 1165 }, { 2965, 1170 },
		{ 2961, 1175 }, { 2985, 1180 }, { 2978, 1185 }, { 2977, 1190 }, { 2984, 1195 }, { 2980, 1200 }, { 2983, 1205 }, { 2986, 1210 },
		{ 2979, 1215 }, { 2987, 1220 }, { 2988, 1225 }, { 2982, 1230 }, { 3001, 1236 }, { 2995, 1241 }, { 2996, 1246 }, { 2998, 1251 },
		{ 2991, 1256 }, { 2993, 1261 }, { 3000, 1266 }, { 2997, 1271 }, { 2992, 1276 }, { 2999, 1281 }, { 2994, 1286 }, { 3002, 1291 },
		{ 2951, 21893 }, { 2952, 21894 }, { 3004, 21986 }, { 3005, 22007 }, { 3006, 22021 }, { 3007, 22028 }, { 3008, 21993 }, { 3009, 22000 },
		{ 3010, 22014 }, { 3011, 22035 },
	},
	{
		{ 3265, 1069 }, { 3266, 1070 }, { 3249, 1072 }, { 3250, 1071 }, { 3251, 1073 }, { 3252, 1074 }, { 3253, 1075 }, { 3254, 1076 },
		{ 3255, 1078 }, { 3256, 1077 }, { 3257, 1080 }, { 3258, 1079 }, { 3259, 1082 }, { 3260, 1081 }, { 3261, 1083 }, { 3262, 1084 },
		{ 3269, 1085 }, { 3270, 1086 }, { 3248, 1087 }, { 3246, 1089 }, { 3247, 1088 }, { 3271, 1091 }, { 3272, 1090 }, { 3267, 1094 },
		{ 3268, 1093 }, { 3287, 1098 }, { 3281, 1103 }, { 3278, 1108 }, { 3283, 1113 }, { 3284, 1118 }, { 3282, 1123 }, { 3280, 1133 },
		{ 3275, 1138 }, { 3274, 1143 }, { 3285, 1148 }, { 3279, 1153 }, { 3286, 1158 }, { 3288, 1163 }, { 3276, 1168 }, { 3277, 1173 },
		{ 3273, 1178 }, { 3297, 1183 }, { 3290, 1188 }, { 3289, 1193 }, { 3296, 1198 }, { 3292, 1203 }, { 3295, 1208 }, { 3298, 1213 },
		{ 3291, 1218 }, { 3299, 1223 }, { 3300, 1228 }, { 3294, 1233 }, { 3313, 1239 }, { 3307, 1244 }, { 3308, 1249 }, { 3310, 1254 },
		{ 3303, 1259 }, { 3305, 1264 }, { 3312, 1269 }, { 3309, 1274 }, { 3304, 1279 }, { 3311, 1284 }, { 3306, 1289 }, { 3314, 1294 },
		{ 3263, 21893 }, { 3264, 21894 }, { 3316, 21982 }, { 3317, 22003 }, { 3318, 22017 }, { 3319, 22024 }, { 3320, 21989 }, { 3321, 21996 },
		{ 3322, 22010 }, { 3323, 22031 },
	},
	{
		{ 3109, 1069 }, { 3110, 1070 }, { 3093, 1072 }, { 3094, 1071 }, { 3095, 1073 }, { 3096, 1074 }, { 3097, 1075 }, { 3098, 1076 },
		{ 3099, 1078 }, { 3100, 1077 }, { 3101, 1080 }, { 3102, 1079 }, { 3103, 1082 }, { 3104, 1081 }, { 3105, 1083 }, { 3106, 1084 },
		{ 3113, 1085 }, { 3114, 1086 }, { 3092, 1087 }, { 3090, 1089 }, { 3091, 1088 }, { 3115, 1091 }, { 3116, 1090 }, { 3111, 1094 },
		{ 3112, 1093 }, { 3131, 1099 }, { 3125, 1104 }, { 3122, 1109 }, { 3127, 1114 }, { 3128, 1119 }, { 3126, 1124 }, { 3124, 1134 },
		{ 3119, 1139 }, { 3118, 1144 }, { 3129, 1149 }, { 3123, 1154 }, { 3130, 1159 }, { 3132, 1164 }, { 3120, 1169 }, { 3121, 1174 },
		{ 3117, 1179 }, { 3141, 1184 }, { 3134, 1189 }, { 3133, 1194 }, { 3140, 1199 }, { 3136, 1204 }, { 3139, 1209 }, { 3142, 1214 },
		{ 3135, 1219 }, { 3143, 1224 }, { 3144, 1229 }, { 3138, 1234 }, { 3157, 1240 }, { 3151, 1245 }, { 3152, 1250 }, { 3154, 1255 },
		{ 3147, 1260 }, { 3149, 1265 }, { 3156, 1270 }, { 3153, 1275 }, { 3148, 1280 }, { 3155, 1285 }, { 3150, 1290 }, { 3158, 1295 },
		{ 3107, 21893 }, { 3108, 21894 }, { 3160, 21984 }, { 3161, 22005 }, { 3162, 22019 }, { 3163, 22026 }, { 3164, 21991 }, { 3165, 21998 },
		{ 3166, 22012 }, { 3167, 22033 },
	},
	{
		{ 3187, 1069 }, { 3188, 1070 }, { 3171, 1072 }, { 3172, 1071 }, { 3173, 1073 }, { 3174, 1074 }, { 3175, 1075 }, { 3176, 1076 },
		{ 3177, 1078 }, { 3178, 1077 }, { 3179, 1080 }, { 3180, 1079 }, { 3181, 1082 }, { 3182, 1081 }, { 3183, 1083 }, { 3184, 1084 },
		{ 3191, 1085 }, { 3192, 1086 }, { 3170, 1087 }, { 3168, 1089 }, { 3169, 1088 }, { 3193, 1091 }, { 3194, 1090 }, { 3189, 1094 },
		{ 3190, 1093 }, { 3209, 1097 }, { 3203, 1102 }, { 3200, 1107 }, { 3205, 1112 }, { 3206, 1117 }, { 3204, 1122 }, { 3202, 1132 },
		{ 3197, 1137 }, { 3196, 1142 }, { 3207, 1147 }, { 3201, 1152 }, { 3208, 1157 }, { 3210, 1162 }, { 3198, 1167 }, { 3199, 1172 },
		{ 3195, 1177 }, { 3219, 1182 }, { 3212, 1187 }, { 3211, 1192 }, { 3218, 1197 }, { 3214, 1202 }, { 3217, 1207 }, { 3220, 1212 },
		{ 3213, 1217 }, { 3221, 1222 }, { 3222, 1227 }, { 3216, 1232 }, { 3235, 1238 }, { 3229, 1243 }, { 3230, 1248 }, { 3232, 1253 },
		{ 3225, 1258 }, { 3227, 1263 }, { 3234, 1268 }, { 3231, 1273 }, { 3226, 1278 }, { 3233, 1283 }, { 3228, 1288 }, { 3236, 1293 },
		{ 3185, 21893 }, { 3186, 21894 }, { 3238, 21985 }, { 3239, 22006 }, { 3240, 22020 }, { 3241, 22027 }, { 3242, 21992 }, { 3243, 21999 },
		{ 3244, 22013 }, { 3245, 22034 },
	},
	{
		{ 3031, 1069 }, { 3032, 1070 }, { 3015, 1072 }, { 3016, 1071 }, { 3017, 1073 }, { 3018, 1074 }, { 3019, 1075 }, { 3020, 1076 },
		{ 3021, 1078 }, { 3022, 1077 }, { 3023, 1080 }, { 3024, 1079 }, { 3025, 1082 }, { 3026, 1081 }, { 3027, 1083 }, { 3028, 1084 },
		{ 3035, 1085 }, { 3036, 1086 }, { 3014, 1087 }, { 3012, 1089 }, { 3013, 1088 }, { 3037, 1091 }, { 3038, 1090 }, { 3033, 1094 },
		{ 3034, 1093 }, { 3053, 1096 }, { 3047, 1101 }, { 3044, 1106 }, { 3049, 1111 }, { 3050, 1116 }, { 3048, 1121 }, { 3046, 1131 },
		{ 3041, 1136 }, { 3040, 1141 }, { 3051, 1146 }, { 3045, 1151 }, { 3052, 1156 }, { 3054, 1161 }, { 3042, 1166 }, { 3043, 1171 },
		{ 3039, 1176 }, { 3063, 1181 }, { 3056, 1186 }, { 3055, 1191 }, { 3062, 1196 }, { 3058, 1201 }, { 3061, 1206 }, { 3064, 1211 },
		{ 3057, 1216 }, { 3065, 1221 }, { 3066, 1226 }, { 3060, 1231 }, { 3079, 1237 }, { 3073, 1242 }, { 3074, 1247 }, { 3076, 1252 },
		{ 3069, 1257 }, { 3071, 1262 }, { 3078, 1267 }, { 3075, 1272 }, { 3070, 1277 }, { 3077, 1282 }, { 3072, 1287 }, { 3080, 1292 },
		{ 3029, 21893 }, { 3030, 21894 }, { 3082, 21983 }, { 3083, 22004 }, { 3084, 22018 }, { 3085, 22025 }, { 3086, 21990 }, { 3087, 21997 },
		{ 3088, 22011 }, { 3089, 22032 },
	},
	{
		{ 3421, 1069 }, { 3422, 1070 }, { 3405, 1072 }, { 3406, 1071 }, { 3407, 1073 }, { 3408, 1074 }, { 3409, 1075 }, { 3410, 1076 },
		{ 3411, 1078 }, { 3412, 1077 }, { 3413, 1080 }, { 3414, 1079 }, { 3415, 1082 }, { 3416, 1081 }, { 3417, 1083 }, { 3418, 1084 },
		{ 3425, 1085 }, { 3426, 1086 }, { 3404, 1087 }, { 3402, 1089 }, { 3403, 1088 }, { 3427, 1091 }, { 3428, 1090 }, { 3423, 1094 },
		{ 3424, 1093 }, { 3443, 21895 }, { 3437, 21898 }, { 3434, 21900 }, { 3439, 21902 }, { 3440, 21904 }, { 3438, 21906 }, { 3436, 21908 },
		{ 3431, 21910 }, { 3430, 21912 }, { 3441, 21914 }, { 3435, 21916 }, { 3442, 21918 }, { 3444, 21920 }, { 3432, 21922 }, { 3433, 21924 },
		{ 3429, 21926 }, { 3453, 21928 }, { 3446, 21930 }, { 3445, 21932 }, { 3452, 21934 }, { 3448, 21936 }, { 3451, 21938 }, { 3454, 21940 },
		{ 3447, 21942 }, { 3455, 21944 }, { 3456, 21946 }, { 3450, 21948 }, { 3469, 21950 }, { 3463, 21953 }, { 3464, 21955 }, { 3466, 21957 },
		{ 3459, 21959 }, { 3461, 21961 }, { 3468, 21963 }, { 3465, 21965 }, { 3460, 21967 }, { 3467, 21969 }, { 3462, 21971 }, { 3470, 21974 },
		{ 3419, 21893 }, { 3420, 21894 }, { 3472, 21988 }, { 3473, 22009 }, { 3474, 22023 }, { 3475, 22030 }, { 3476, 21995 }, { 3477, 22002 },
		{ 3478, 22016 }, { 3479, 22037 },
	},
	{
		{ 3343, 1069 }, { 3344, 1070 }, { 3327, 1072 }, { 3328, 1071 }, { 3329, 1073 }, { 3330, 1074 }, { 3331, 1075 }, { 3332, 1076 },
		{ 3333, 1078 }, { 3334, 1077 }, { 3335, 1080 }, { 3336, 1079 }, { 3337, 1082 }, { 3338, 1081 }, { 3339, 1083 }, { 3340, 1084 },
		{ 3347, 1085 }, { 3348, 1086 }, { 3326, 1087 }, { 3324, 1089 }, { 3325, 1088 }, { 3349, 1091 }, { 3350, 1090 }, { 3345, 1094 },
		{ 3346, 1093 }, { 3365, 21896 }, { 3359, 21897 }, { 3356, 21899 }, { 3361, 21901 }, { 3362, 21903 }, { 3360, 21905 }, { 3358, 21907 },
		{ 3353, 21909 }, { 3352, 21911 }, { 3363, 21913 }, { 3357, 21915 }, { 3364, 21917 }, { 3366, 21919 }, { 3354, 21921 }, { 3355, 21923 },
		{ 3351, 21925 }, { 3375, 21927 }, { 3368, 21929 }, { 3367, 21931 }, { 3374, 21933 }, { 3370, 21935 }, { 3373, 21937 }, { 3376, 21939 },
		{ 3369, 21941 }, { 3377, 21943 }, { 3378, 21945 }, { 3372, 21947 }, { 3391, 21949 }, { 3385, 21951 }, { 3386, 21954 }, { 3388, 21956 },
		{ 3381, 21958 }, { 3383, 21960 }, { 3390, 21962 }, { 3387, 21964 }, { 3382, 21966 }, { 3389, 21968 }, { 3384, 21970 }, { 3392, 21972 },
		{ 3341, 21893 }, { 3342, 21894 }, { 3394, 21987 }, { 3395, 22008 }, { 3396, 22022 }, { 3397, 22029 }, { 3398, 21994 }, { 3399, 22001 },
		{ 3400, 22015 }, { 3401, 22036 },
	},
};
static TEXTSPEECH *sgapTextSpeech[7] =
{
	sgaatTextSpeech[0],
	sgaatTextSpeech[1],
	sgaatTextSpeech[2],
	sgaatTextSpeech[3],
	sgaatTextSpeech[4],
	sgaatTextSpeech[5],
	sgaatTextSpeech[6],
};
static TEXTSPEECH sgatTextSpeechMonster[6] =
{
	{ 4615, 22697 }, { 4625, 22698 }, { 4612, 1069 }, { 4616, 1069 }, { 4613, 1087 }, { 4619, 1087 },
};
typedef TEXTKEY T_sgatTextKeys[527];
typedef int T_sgnTextKeys;
typedef POINT T_sgRunePos[5];
typedef POINT T_sgatTextRuneGlow[5];
typedef DWORD T_sgadwTextRuneStart[5];
typedef TEXTSPEECH *T_sgapTextSpeech[7];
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

static TEXTLINE * __fastcall UITextCreateLines(const WCHAR *pwszText, DWORD *pdwLines, int nWidth)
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
			continue;
		}
		if (nLineWidth > nWidth)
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
			continue;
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
}

static TEXTLINE * __fastcall UITextCreateLine(const WCHAR *pwszText, int Len, BOOL fUnused3)
{
	TEXTLINE *ptLine;
	const WORD *pwszFrom;
	int nCount;

#line 1501
	ptLine = (TEXTLINE *)D2ALLOC2(sizeof(TEXTLINE));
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

#line 1623
	ptNode = (TEXTBOX *)D2ALLOC2(sizeof(TEXTBOX));
	if (eKind == 3)
	{
		ptNode->ptLines = (TEXTLINE *)D2WinFontBreakText((const WCHAR *)pwszText, &ptNode->dwLines, 180);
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
#line 1672
	D2FREE2(ptNode);
}

static inline void UITextMsgFree(TEXTMSG *ptMsg)
{
	int i;

	for (i = 0; i < 6; i++)
	{
		if (ptMsg->apwszTexts[i] != NULL)
		{
#line 1709
			D2FREE2(ptMsg->apwszTexts[i]);
		}
	}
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

void __fastcall UITextShutdown(void)
{
	if (sgdwHintList)
	{
		TextListFree(sgdwHintList);
		sgdwHintList = 0;
	}
	if (sgpTextNodeScrolling)
	{
		UITextFreeNode(sgpTextNodeScrolling);
		sgpTextNodeScrolling = NULL;
	}
	if (sgPopup.pParsedText)
	{
		UITextFreeNode(sgPopup.pParsedText);
#line 1758
		D2FREE2(sgPopup.pParsedText);
		sgPopup.pParsedText = NULL;
	}
	UITextDestroyMessageLog();
	UITextFreeScrollCels();
	SelectSetNoSelectRect(NULL);
	UITextFreeMessageList(&sgTextState.GlobalMessageDisplayList);
	UITextFreeMessageList(&sgTextState.QuickMessageDisplayList);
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
#line 1735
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
	if (dwShown > 10)
		dwShown = 10;
	ptLine = ptNode->ptLines;
	if (!dwShown || !ptLine || nY < 0)
		return;
	if ((int)ptNode->wHeight + nY >= gnScreenHeight)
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
#line 2369
			D2ASSERT(sgPopup.pParsedText != NULL);
			UITextFreeNode(sgPopup.pParsedText);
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
#line 1545
		D2FREE2(ptLines->pwszText);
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

#line 2506
	ptMsg = (TEXTMSG *)D2ALLOC2(sizeof(TEXTMSG));
	memset(ptMsg, 0, sizeof(TEXTMSG));
	for (n = 0; n < (int)ptFrom->wTexts; n++)
	{
		ptMsg->apwszTexts[n] = (WORD *)D2ALLOC2(D2LangUnicodestrlen(ptFrom->apwszTexts[n]) * 2 + 2);
		D2LangUnicodestrcpy(ptMsg->apwszTexts[n], ptFrom->apwszTexts[n]);
	}
	ptMsg->wTexts = ptFrom->wTexts;
	ptMsg->dwColor = ptFrom->dwColor;
	return ptMsg;
}

static BOOL __fastcall UITextWin2Unicode(Unicode *pwszDest, const char *pszSrc, int nLanguage)
{
	Unicode *pwsz;

	pwsz = pwszDest;
	if (nLanguage == 7 || nLanguage == 12 || nLanguage == 6 || nLanguage == 9)
	{
		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, pszSrc, 256, (WCHAR *)pwszDest, 256);
		if (nLanguage != StrGetUseLanguage())
		{
			for (; pwsz->wChar; pwsz++)
			{
				if (pwsz->wChar >= 128)
					return FALSE;
			}
		}
	}
	else
		Unicode::win2Unicode(pwszDest, pszSrc, 256);
	return TRUE;
}

void __fastcall UITextDrawUnitText(UNIT *ptUnit)
{
	POINT tPos;
	DWORD hNode;
	char szText[260];

	const WORD *pwszString;
	int nString;
	int nLength;
	int i;

	hNode = ptUnit->ptChatNode;
	if (!hNode)
		return;
	UnitGetScreenPosition(ptUnit, &tPos);
	tPos.y += -30 - sgTextState.rcView.top;
	tPos.x -= sgTextState.rcView.left;
	switch (ScrollGetSplit())
	{
	case 1:
		tPos.x += -(gnScreenWidth / 4);
		break;
	case 2:
		tPos.x += gnScreenWidth / 4;
		break;
	case 3:
		return;
	}
	if (tPos.y <= 0 || tPos.y >= gnScreenHeight || tPos.x <= -100 || tPos.x >= gnScreenWidth + 100)
		return;
	ChatNodeCopyString(hNode, szText);
	if (szText[0] == -1 && szText[1] == -1)
	{
		nString = atoi(&szText[2]);
		if ((nString >= 1069 && nString <= 1295) || (nString >= 21895 && nString <= 22037) || (nString >= 21893 && nString <= 21894))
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
	if (!UITextWin2Unicode(wszText, szText, nLanguage))
		return;
	wszText[255].wChar = 0;
	UITextDrawUnitNode(ptUnit, hNode, (const WORD *)wszText, &tPos);
}

static __inline BOOL UITextPlaceBox(int nKept, RECT *ptBox)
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
				if (tPlace.right > gnScreenWidth)
					continue;
				if (tPlace.top < 0)
					continue;
				if (tPlace.bottom > gnScreenHeight)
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

	if (sgTextState.dwFrame > PathGetRawY(hNode))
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
	if (ptNode->dwState == 0)
		ptNode->dwState = 1;
	else if (ptNode->dwState == 3)
		return TRUE;
	switch (ScrollGetSplit())
	{
	case 1:
		if (ptPos->x > gnScreenWidth / 2 - 10)
			return TRUE;
		break;
	case 3:
		return TRUE;
	case 2:
		if (ptPos->x < gnScreenWidth / 2 + 10)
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
	int nLength;
	int i;

	hNode = ptUnit->ptChatNode;
	if (!hNode)
		return;
	UnitGetScreenPosition(ptUnit, &tPos);
	tPos.y += -10 - sgTextState.rcView.top;
	tPos.x -= sgTextState.rcView.left;
	switch (ScrollGetSplit())
	{
	case 1:
		tPos.x += -(gnScreenWidth / 4);
		break;
	case 2:
		tPos.x += gnScreenWidth / 4;
		break;
	case 3:
		return;
	}
	if (tPos.y <= 0 || tPos.y >= gnScreenHeight || tPos.x <= -100 || tPos.x >= gnScreenWidth + 100)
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

#line 1799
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
		GfxDrawRect(sgnTextStart, sgnTextBoxY - 5, 325, 122, 0, 1);
		tBox.left = sgnTextStart - 1;
		tBox.top = sgnTextBoxY - 6;
		tBox.right = sgnTextStart + 326;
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
					D2WinFontDrawText(ptLine->pwszText, sgnTextStart + 16, sgnTextBoxY + nRow, 0, 0);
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
						D2WinFontDrawTextRows(ptLine->pwszText, sgnTextStart + 16, sgnTextBoxY + nRow, 3, 0, nRows);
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
					D2WinFontDrawTextRows(ptNext->pwszText, sgnTextStart + 16, sgnTextBoxY + nRow + 19, 0, nFirst, nSkip);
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
				D2WinFontDrawTextRows(ptLine->pwszText, sgnTextStart + 16, sgnTextBoxY + nRow, 3, 0, nRows);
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
	nRows = 0;
	fHalved = FALSE;
	switch (ScrollGetSplit())
	{
	case 1:
		fHalved = TRUE;
		break;
	case 2:
		fHalved = TRUE;
		tAt.nX = gnScreenWidth / 2 + 15;
		break;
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
					GfxDrawRect(nX - 5, gnScreenHeight - 129 - 25 * nBoxRank - i * 25 / 2, D2WinFontGetTextWidthNoCodes(ptMsg->apwszTexts[i], (DWORD)Unicode::strlen(ptMsg->apwszTexts[i])) + 10, 16, 0, 1);
					D2WinFontDrawText(ptMsg->apwszTexts[i], nX, 25 * nTextRank - i * 25 / 2 + gnScreenHeight - 115, ptMsg->dwColor, 0);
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
		sgatTextRects[0].left = sgnTextStart;
		sgatTextRects[0].right = sgnTextStart + 325;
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
#line 3257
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

#line 3325
	ptMsg = (TEXTMSG *)D2ALLOC2(sizeof(TEXTMSG));
	for (i = 0; i < sizeof(TEXTMSG); i++)
		((BYTE *)ptMsg)[i] = 0;
	n = 0;
	ptMsg->ptNext = NULL;
	ptMsg->dwEndTick = GetTickCount() + 10000;
	dwFont = D2WinFontSet(13);
	ptLine = (TEXTLINE *)D2WinFontBreakText(pwszText, &dwLines, gnScreenWidth - 70);
	ptMsg->wTexts = (WORD)(dwLines > 6 ? 6 : dwLines);
	{
		for (; n < (int)dwLines; n++)
		{
			if (n < (int)ptMsg->wTexts)
				ptMsg->apwszTexts[n] = (WORD *)ptLine->pwszText;
			else
			{
#line 3345
				D2FREE2(ptLine->pwszText);
			}
			ptNext = ptLine->ptNext;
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
#line 3363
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
#line 3414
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
			if (D2WinFontGetTextWidthNoCodes(&pwszText[nStart], nPart) <= gnScreenWidth - 70)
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
#line 3456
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
#line 3482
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
	sgnTextStart = (gnScreenWidth - 325) / 2;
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
	tBox.bottom = sgnTextBoxY + 182 < gnScreenHeight - 53 ? sgnTextBoxY + 182 : gnScreenHeight - 53;
	tBox.left = sgnTextStart - 10;
	tBox.right = sgnTextStart + 335;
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
#line 4045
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
#line 1458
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
#line 1509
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
		sgnTextStart = (gnScreenWidth - 325) / 2;
	}
	else
	{
		sgTextState.dwAtBottom = 1;
		sgnTextBoxY = 261 - gnUiPanelY;
		sgnTextStart = gnUiPanelX;
	}
	GameButtonsRelease();
	UITextStopSound();
	sgTextState.fHasUnit = 0;
	tBox.top = sgnTextBoxY;
	tBox.bottom = tBox.top + 182 < gnScreenHeight - 53 ? tBox.top + 182 : gnScreenHeight - 53;
	tBox.left = sgnTextStart - 10;
	tBox.right = sgnTextStart + 335;
	SelectSetNoSelectRect(&tBox);
	SelectClear();
	sgTextState.wString = wString;
	if (sgpTextNodeScrolling)
		return;
	sgTextState.fScrollEnded = 0;
	dwFont = D2WinFontSet(8);
	sgpTextNodeScrolling = UITextCreateNode((const WORD *)D2LangStrGetStringByIndex(wString), 0);
#line 4108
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
	if ((wString == 127 || wString == 20002 || wString == 20169 || wString == 20131 || wString == 396) && fQuestEvent)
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
	if (sgTextState.fScrolling)
		return UnitGetFromId(sgTextState.dwObjectId, 2);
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
		case 16:
			D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(10808));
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
#line 4341
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerDropped1) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3639));
			break;
		case 1:
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerDropped2) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3640));
			break;
		case 2:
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
#line 4367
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
#line 4381
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerNotInGame) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3645));
			break;
		case 13:
			D2ASSERT(Unicode::strlen( StrGetStringByIndex(strPlayerNotListening) ) < MAX_GLOBAL_MESSAGE_LEN-MAX_PLR_NAME_LEN-30);
			Unicode::win2Unicode(wszName, ptCmd->szName, 16);
			D2LangUnicodestrcpy(wszText, wszName);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3652));
			break;
		case 5:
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
						DWORD ptStats;

						dwString = 3648;
						ptStats = MonsterTblsGetSuperUnique((DWORD)wClass - 65469);
#line 4438
						D2ASSERT(ptStats);
						pwszWhat = (const Unicode *)(ptStats + 60);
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
			UNIT *ptPlayer;

			ptRoster = RosterFindEntry(ptCmd->dwArg);
			Unicode wszOther[MAX_PLR_NAME_LEN];

			ptPlayer = UnitGetPlayer();
			if (ptRoster)
			{ pszName = RosterGetName(ptRoster); strcpy(szName, pszName); }
			else
			{ pszName = ""; strcpy(szName, pszName); }

			Unicode::win2Unicode(wszOther, szName, 16);
			switch (ptCmd->bWhat)
			{
				case 1:
					D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(10106), wszOther);
					break;
				case 2:
					D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(10107), wszOther);
					break;
				case 3:
					D2LangUnicodestrcpy(wszText, wszOther);
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4026));
					SoundInstCreateOrReuse(16, NULL, 0, 0, 0);
					UITextAddQuickMessage((const WORD *)wszText, ptCmd->bColor);
					return;
				case 4:
					D2LangUnicodestrcpy(wszText, wszOther);
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4027));
					UITextAddQuickMessage((const WORD *)wszText, ptCmd->bColor);
					return;
				case 5:
					D2LangUnicodestrcpy(wszText, wszOther);
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4028));
					break;
				case 6:
					D2LangUnicodestrcpy(wszText, wszOther);
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4029));
					break;
				case 7:
					D2LangUnicodestrcpy(wszText, wszOther);
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4030));
					break;
				case 8:
					D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4031));
					D2LangUnicodestrcat(wszText, wszOther);
					break;
				case 9:
					D2LangUnicodestrcpy(wszText, wszOther);
					D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4032));
					break;
				case 10:
					D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(10108), wszOther);
					break;
				case 11:
					D2LangUnicodesprintf(306, wszText, (DWORD)D2LangStrGetStringByIndex(10109), wszOther);
					break;
			}
			if (!ptPlayer || !PlayerListGetFlagsMasked(ptPlayer->dwId, RosterGetUnitId(ptRoster), 4))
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

DWORD UITextGetUnitClass(UNIT *ptUnit)
{
	return ptUnit->dwClassId;
}

static void UITextSetTextList(BYTE *pbData)
{
	if (sgdwHintList)
		TextListFree(sgdwHintList);
	sgdwHintList = TextListNew(0);
	TextListUnpack(sgdwHintList, pbData);
	TextListSort(sgdwHintList);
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
		sgTextState.dwObjectId = ptCmd->dwId;
		if (ptUnit)
			sgTextState.wObjectClassId = (WORD)UITextGetUnitClass(ptUnit);
		UITextBeginScroll(ptCmd->wString, 0, 1);
		return;
	}
	TextListFree(sgdwHintList);
	sgdwHintList = 0;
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

	ptNode = (TEXTBOX *)PathGetScreenY(hNode);
	if (ptNode)
	{
		UITextFreeNode(ptNode);
		ChatNodeSetTextBox(hNode, 0);
	}
	ChatNodeFree(0, hNode);
}

void __fastcall UIInvOpenRecipeScroll(const Unicode *pwszText, int nLanguage, DWORD dwColor);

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

	if (!UITextWin2Unicode(wszText, ptCmd->szText, ptCmd->unobserved_02))
		return;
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
#line 4683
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
		}
		else
		{
			if (nText > 305)
			{
#line 4728
				ErrorManagerLog("invalid msg len at %d of %s\n", __LINE__, D2_THIS_FILE);
				return;
			}
			D2LangUnicodestrcpy(wszMsg, wszText);
		}
		UITextAddGlobalMessage((const WCHAR *)wszMsg, ptCmd->bColor);
		return;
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
	else if (ptCmd->bKind == 7)
	{
		Unicode wszScroll[256];
		Unicode *pwsz;
		int nLanguage;
		BOOL fAnsi;

		MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, ptCmd->szText, 256, (WCHAR *)wszScroll, 256);
		nLanguage = ptCmd->unobserved_02;
		fAnsi = TRUE;
		if (nLanguage != StrGetUseLanguage())
		{
			for (pwsz = wszScroll; pwsz->wChar; pwsz++)
			{
				if (pwsz->wChar >= 128)
					fAnsi = FALSE;
			}
		}
		UIInvOpenRecipeScroll(wszScroll, nLanguage, ptCmd->bColor);
		return;
	}
	else
	{
#line 4769
		ErrorManagerLog("invalid msg param at %d of %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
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
	return sgdwHintList;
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
	if (sgdwHintList)
	{
		TextListFree(sgdwHintList);
		sgdwHintList = 0;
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
	if ((WORD)(ptMsg->dwLParam >> 16) >= gnScreenHeight - 48 || (WORD)ptMsg->dwLParam >= gnScreenWidth / 2)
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
		if (!sgdwTextBox10143350)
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

	D2GfxScaleFillSpan(gnUiPanelX, gnUiPanelY + gnScreenHeight - 224, gnScreenWidth / 2, gnScreenHeight - 48, 0, 5);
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
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, gnUiPanelY + gnScreenHeight - 109, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 256, gnUiPanelY + gnScreenHeight - 109, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX, gnUiPanelY + gnScreenHeight - 49, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 256, gnUiPanelY + gnScreenHeight - 49, -1, 5, 0);
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = 10;
	D2GfxScaleDrawCel(&tCelContext, gnUiPanelX + 277, gnUiPanelY + gnScreenHeight - 61, -1, 5, 0);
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
	for (k = 0; k < 18; k++)
		((DWORD *)&tCelRune)[k] = 0;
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
			SoundInstCreateOrReuse(2671, NULL, 0, 0, 0);
			nMode = 0;
		}
		else if (nStep < 5)
			nMode = 0;
		else if (nStep < 10)
			nMode = 1;
		else if (nStep < 15)
			nMode = 2;
		w = sgawRunes[i];
		if (w >= 6)
			continue;
#line 5600
		D2ASSERT(w < arrsize(sgRunePos));
		D2GfxScaleDrawCel(&tCelRune, sgRunePos[w].x + gnUiPanelX, sgRunePos[w].y - gnUiPanelY, -1, nMode, 0);
		for (k = 0; k < 18; k++)
			((DWORD *)&tCelGlow)[k] = 0;
		tCelGlow.hCelFile = sghTextCel10143374;
		tCelGlow.dwFrame = nStep >= 21 ? 0 : nStep;
		D2GfxScaleDrawCel(&tCelGlow, sgatTextRuneGlow[w].x + gnUiPanelX, sgatTextRuneGlow[w].y - gnUiPanelY, -1, 3, 0);
	}
	D2WinFontSet(dwFont);
}

void __fastcall UITextSetScrollRunes(SCMD_49 *ptCmd)
{
	if (ptCmd->wKind != 4)
		return;
	memcpy(sgawRunes, ptCmd->awArg, sizeof sgawRunes);
	sgdwTextBox10143350 = 0;
}

void __fastcall UITextOpenScroll(UNIT *ptItem, ITEMSTXT *ptItemStats)
{
	sgTextState.ptScrollItem = ptItemStats;
	UIChangeState(16, 2, 0);
	GameButtonsRelease();
	if (sgTextState.ptScrollItem->code == 543452002)
	{
		sgdwTextBox10143350 = 1;
		MsgSendCommandDword(62, ptItem->dwId);
		sgTextState.field_30 = 0;
		return;
	}
	sgdwTextBox10143350 = 0;
	sgTextState.field_30 = 1;
}

BOOL __fastcall UITextIsScrollUp(void)
{
	return sgpTextNodeScrolling != NULL;
}

void __fastcall UITextFreeMessages(void)
{
	UITextFreeMessageList(&sgTextState.GlobalMessageDisplayList);
	UITextFreeMessageList(&sgTextState.tList3);
}

void __fastcall UITextCreateMessageLog(void)
{
	TEXTMSG *ptMsg;

	if (sgTextState.pDialog)
		return;
	sgTextState.pDialog = UIDialogCreateWithFrame(5, 30, UITextCloseMessageLog, 0, 0, 0, 0, gnScreenWidth - 20, gnScreenHeight - 130, 0, 0);
	UIDialogSetHighlightMode(sgTextState.pDialog, 1);
	UIDialogAddLine(sgTextState.pDialog, (const WCHAR *)D2LangStrGetStringByIndex(4035), 21, 0, 4, 1, NULL, FALSE);
	UIDialogAddLine(sgTextState.pDialog, (const WCHAR *)D2LangStrGetStringByIndex(4144), gnScreenHeight - 165, 0, 0, 1, UITextCloseMessageLog, TRUE);
	sgTextState.ptWidget = new ListBoxWrapper(5, 65, gnScreenWidth - 20, gnScreenHeight - 200, 2, 0, 1, NULL, TRUE);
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
		D2FREE2(ptLines->pwszText);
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
	DWORD i;

	if (!ptUnit)
		return;
	nLanguage = StrGetUseLanguage();
	if (nLanguage < 6 || (nLanguage > 7 && nLanguage != 9))
		return;
	if (nSound < 2934 || nSound > 4655)
		return;
	if (ptUnit->eType == UNIT_PLAYER)
	{
		ptSpeech = sgapTextSpeech[ptUnit->dwClassId];
		for (i = 0; i < 74; i++)
		{
			if ((int)ptSpeech[i].wSound != nSound)
				continue;
			sprintf(szText, "%c%c%d", -1, -1, ptSpeech[i].wNumber);
			nLanguage = StrGetUseLanguage();
			if (!strlen(szText))
			{
				if (ptUnit->ptChatNode)
					ChatNodeFree(0, ptUnit->ptChatNode);
				ptUnit->ptChatNode = 0;
				return;
			}
			hNode = ChatNodeNew(0, szText, sgTextState.dwFrame);
			WaypointSetChatNodeMessageByte(hNode, nLanguage);
			if (ptUnit->ptChatNode)
				ChatNodeFree(0, ptUnit->ptChatNode);
			ptUnit->ptChatNode = hNode;
			return;
		}
	}
	else if (ptUnit->eType == UNIT_MONSTER)
	{
		for (i = 0; i < 6; i++)
		{
			if ((int)sgatTextSpeechMonster[i].wSound != nSound)
				continue;
			sprintf(szText, "%d", sgatTextSpeechMonster[i].wNumber);
			nLanguage = StrGetUseLanguage();
			if (!strlen(szText))
			{
				if (ptUnit->ptChatNode)
					ChatNodeFree(0, ptUnit->ptChatNode);
				ptUnit->ptChatNode = 0;
				return;
			}
			hNode = ChatNodeNew(0, szText, sgTextState.dwFrame);
			WaypointSetChatNodeMessageByte(hNode, nLanguage);
			if (ptUnit->ptChatNode)
				ChatNodeFree(0, ptUnit->ptChatNode);
			ptUnit->ptChatNode = hNode;
			return;
		}
	}
	else
		return;
}

void __fastcall UITextEndInputFromPanel(void)
{
	UITextEndInput();
}

void __fastcall UITextReopenMessageLog(void)
{
	if (sgTextState.pDialog)
	{
		UIChangeState(24, 1, 0);
		UIChangeState(24, 0, 0);
	}
}
