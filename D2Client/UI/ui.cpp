#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\ui.cpp"
#include "D2Client.h"
#define VK_OEM_3 192
#define WM_MOUSEWHEEL 522
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
#include "D2CMP.imports.h"
#include "D2Common.imports.h"

#define UI_TOGGLE		2
#define UI_STATE_SHARE	0

struct UIKEYREC
{
 	int			anIndex[6];
 	CLIENTMSGHANDLER	*ptTable;
 	DWORD		field_1c;
};

#pragma pack(push, 1)
struct UIQUESTPIC
{
 	int			nLevel;
 	int			nQuest;
 	char		szName[5];
};
#pragma pack(pop)

static int sgnUiTextX = -1;
static int sgnUiTextY = -1;
#define sgpUi10143440 sgpUi10143440_pyx
#define sgpUi10143444 sgpUi10143444_mzr
#define sgpUi10143448 sgpUi10143448_had
#define sgpUi1014344c sgpUi1014344c_se4z
#define sgpUi10143450 sgpUi10143450_ll2
#define sgfUi10143454 sgfUi10143454_tcp
#define sgtUiTitleBlock sgtUiTitleBlock_py57
static BOOL sgfUi10143438;
static DWORD sgdwUiUnused1014343c_b5;
static DIALOG *sgpUi10143440;
static SpinnerWrapper *sgpUi10143444;
static EditBoxWrapper *sgpUi10143448;
static ButtonWrapper *sgpUi1014344c;
static ButtonWrapper *sgpUi10143450;
static BOOL sgfUi10143454;
static struct UIHOVERBLOCK
{
	Unicode awszUiHover[80];
	int nUiHoverX;
	int nUiHoverY;
} sgtUiHoverBlock;
static struct UITITLEBLOCK
{
	Unicode awszUiTitle[60];
	DWORD dwUiTitleColor;
	BYTE field_7c[4];
	DIALOG *pUi101434d8;
	EditBoxWrapper *pUi101434dc;
	ButtonWrapper *pUi101434e0;
	ButtonWrapper *pUi101434e4;
	HCELFILE hUiBoxPieces;
	HCELFILE hUiActPic;
} sgtUiTitleBlock;
static struct UIMONNAMEBLOCK
{
	DWORD dwUiHoverColor;
	Unicode awszUiMonName[256];
	int anUiState[NUM_UI];
	DWORD dwUiTick;
	int nUi101436cc;
} sgtUiMonNameBlock;
typedef WORD T_sgawszUiTitle[60];
#define sgawszUiTitle (*(T_sgawszUiTitle *)((BYTE *)&sgtUiTitleBlock + 0))
typedef DWORD T_sgdwUiTitleColor;
#define sgdwUiTitleColor (*(T_sgdwUiTitleColor *)((BYTE *)&sgtUiTitleBlock + 120))
typedef DIALOG *T_sgpUi101434d8;
#define sgpUi101434d8 (*(T_sgpUi101434d8 *)((BYTE *)&sgtUiTitleBlock + 128))
typedef EditBoxWrapper *T_sgpUi101434dc;
#define sgpUi101434dc (*(T_sgpUi101434dc *)((BYTE *)&sgtUiTitleBlock + 132))
typedef ButtonWrapper *T_sgpUi101434e0;
#define sgpUi101434e0 (*(T_sgpUi101434e0 *)((BYTE *)&sgtUiTitleBlock + 136))
typedef ButtonWrapper *T_sgpUi101434e4;
#define sgpUi101434e4 (*(T_sgpUi101434e4 *)((BYTE *)&sgtUiTitleBlock + 140))
typedef HCELFILE T_sghUiBoxPieces;
#define sghUiBoxPieces (*(T_sghUiBoxPieces *)((BYTE *)&sgtUiTitleBlock + 144))
typedef HCELFILE T_sghUiActPic;
#define sghUiActPic (*(T_sghUiActPic *)((BYTE *)&sgtUiTitleBlock + 148))
typedef WORD T_sgawszUiHover[80];
#define sgawszUiHover (*(T_sgawszUiHover *)((BYTE *)&sgtUiHoverBlock + 0))
typedef int T_sgnUiHoverX;
#define sgnUiHoverX (*(T_sgnUiHoverX *)((BYTE *)&sgtUiHoverBlock + 160))
typedef int T_sgnUiHoverY;
#define sgnUiHoverY (*(T_sgnUiHoverY *)((BYTE *)&sgtUiHoverBlock + 164))
typedef DWORD T_sgdwUiHoverColor;
#define sgdwUiHoverColor (*(T_sgdwUiHoverColor *)((BYTE *)&sgtUiMonNameBlock + 0))
typedef WORD T_sgawszUiMonName[256];
#define sgawszUiMonName (*(T_sgawszUiMonName *)((BYTE *)&sgtUiMonNameBlock + 4))
typedef int T_sganUiState[NUM_UI];
#define sganUiState (sgtUiMonNameBlock.anUiState)
typedef DWORD T_sgdwUiTick;
#define sgdwUiTick (*(T_sgdwUiTick *)((BYTE *)&sgtUiMonNameBlock + 656))
typedef int T_sgnUi101436cc;
#define sgnUi101436cc (*(T_sgnUi101436cc *)((BYTE *)&sgtUiMonNameBlock + 660))
BOOL sgfUi101436d0 = 0;
BOOL sgfUi101436d4 = 0;
BOOL sgfUi101436d8 = 0;
static DWORD sgdwUiUnused101436dc = 0;
static BOOL sgfUi101436e0 = 0;
static BOOL sgfUiLoading = 0;
static DWORD sgadwUiUnused101436e8[5] = { 0 };
static HCELFILE sghUiPentspin = { 0 };
static HCELFILE sghUiBuySell = { 0 };
static HCELFILE sghUiFocus16 = { 0 };
static DWORD sgdwUi10143708 = 0;
static HCELFILE sghLoadScreenProgress = { 0 };
static DWORD sgdwUi10143710 = 0;
static BOOL sgfUi10143714 = 0;
static DWORD sgdwUiActLevel = 0;
static int sgnUiActPicTime = 0;
static struct
{
	BYTE field_0[280];
} sgtUiStatePool = { 0 };
static DWORD sgdwUi10143838 = 0;
static int sgnUi1014383c = 0;
static BYTE sgabUiLoadColor[2] = { 0 };
static DWORD sgdwUi10143844 = 0;
typedef UIQUESTPIC T_sgatUiQuestPics[2];
#define sgatUiQuestPics (*(T_sgatUiQuestPics *)((BYTE *)&sgtUiDataBlock + 0))
typedef int T_sgnUiQuestPics;
#define sgnUiQuestPics (*(T_sgnUiQuestPics *)((BYTE *)&sgtUiDataBlock + 28))
typedef int *T_sgapnStateTbl[NUM_UI];
#define sgapnStateTbl (*(T_sgapnStateTbl *)((BYTE *)&sgtUiDataBlock + 5072))
typedef int T_sgNumStateTbl;
#define sgNumStateTbl (*(T_sgNumStateTbl *)((BYTE *)&sgtUiDataBlock + 5212))
typedef int T_sgnUi1010d758;
#define sgnUi1010d758 (*(T_sgnUi1010d758 *)((BYTE *)&sgtUiDataBlock + 5216))

void __stdcall UIPanelOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIPanelOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIPanelOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIPanelOnRButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvOnRButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnRButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvNPCTradeOnBeltKey(_PARAMS *ptMsg);
void __stdcall UIInvOnEnterKey(_PARAMS *ptMsg);
void __stdcall UIOnExpireMessagesKey(_PARAMS *ptMsg);
void __stdcall UISkillstreeOnMouseDown(_PARAMS *ptMsg);
void __stdcall UISkillstreeOnMouseUp(_PARAMS *ptMsg);
void __stdcall UISpellselOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UICharOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UICharOnLButtonUp(_PARAMS *ptMsg);
void __stdcall ChatOnChar(_PARAMS *ptMsg);
void __stdcall ChatOnHistoryKey(_PARAMS *ptMsg);
void __stdcall ChatOnLButtonDown(_PARAMS *ptMsg);
void __stdcall LevelUpOnStatsLButtonDown(_PARAMS *ptMsg);
void __stdcall LevelUpOnStatsLButtonUp(_PARAMS *ptMsg);
void __stdcall PartyOnKeySelectUnit(_PARAMS *ptMsg);
void __stdcall LevelUpOnSkillsLButtonDown(_PARAMS *ptMsg);
void __stdcall LevelUpOnSkillsLButtonUp(_PARAMS *ptMsg);
void __stdcall UIRestartMenuOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIRestartMenuOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIRestartMenuOnDownKey(_PARAMS *ptMsg);
void __stdcall UIRestartMenuOnUpKey(_PARAMS *ptMsg);
void __stdcall UIRestartMenuOnLeftKey(_PARAMS *ptMsg);
void __stdcall UIRestartMenuOnRightKey(_PARAMS *ptMsg);
void __stdcall UIRestartMenuOnEnterKey(_PARAMS *ptMsg);
void __stdcall CmdOnMouseDown(_PARAMS *ptMsg);
void __stdcall CmdOnMouseUp(_PARAMS *ptMsg);
void __stdcall CmdOnArrowDown(_PARAMS *ptMsg);
void __stdcall CmdOnArrowUp(_PARAMS *ptMsg);
void __stdcall CmdOnArrowLeft(_PARAMS *ptMsg);
void __stdcall CmdOnArrowRight(_PARAMS *ptMsg);
void __stdcall CmdOnPageUp(_PARAMS *ptMsg);
void __stdcall CmdOnPageDown(_PARAMS *ptMsg);
void __stdcall CmdOnEnter(_PARAMS *ptMsg);
void __stdcall CmdOnClearBinding(_PARAMS *ptMsg);
void __stdcall CmdOnCancelKey(_PARAMS *ptMsg);
void __stdcall CmdOnWheel(_PARAMS *ptMsg);
void __stdcall UIAutomapOnUpKey(_PARAMS *ptMsg);
void __stdcall UIAutomapOnDownKey(_PARAMS *ptMsg);
void __stdcall UIAutomapOnRightKey(_PARAMS *ptMsg);
void __stdcall UIAutomapOnLeftKey(_PARAMS *ptMsg);
void __stdcall UIAutomapOnEndKey(_PARAMS *ptMsg);
void __stdcall UIQuestLogOnOpenButtonDown(_PARAMS *ptMsg);
void __stdcall UIQuestLogOnOpenButtonUp(_PARAMS *ptMsg);
void __stdcall UIQuestLogOnPanelButtonDown(_PARAMS *ptMsg);
void __stdcall UIQuestLogOnPanelButtonUp(_PARAMS *ptMsg);
void __stdcall UIQuestLogOnCloseKey(_PARAMS *ptMsg);
void __stdcall UITextOnScrollButtonDown(_PARAMS *ptMsg);
void __stdcall WpMouseDown(_PARAMS *ptMsg);
void __stdcall WpMouseUp(_PARAMS *ptMsg);
void __stdcall WpCancel(_PARAMS *ptMsg);
void __stdcall UIRestartMiniOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIRestartMiniOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIPartyOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIPartyOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnRButton(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvTradeOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvOnBeltKey(_PARAMS *ptMsg);
void __stdcall UIInvBankOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvBankOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvBankOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvBankOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvCubeOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvCubeOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvCubeOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvCubeOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIGuildStoneOnMouseDown(_PARAMS *ptMsg);
void __stdcall UIGuildStoneOnMouseUp(_PARAMS *ptMsg);
void __stdcall UIGuildStoneOnKeyClose(_PARAMS *ptMsg);
void __stdcall UIGuildStoneOnChar(_PARAMS *ptMsg);
void __stdcall UIGuildStoneOnLeftKey(_PARAMS *ptMsg);
void __stdcall UIGuildStoneOnRightKey(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnChar(_PARAMS *ptMsg);
void __stdcall UIInvGuildVaultOnBeltKey(_PARAMS *ptMsg);
void __stdcall UIInvTrophyCaseOnLButtonDown(_PARAMS *ptMsg);
void __stdcall UIInvTrophyCaseOnLButtonUp(_PARAMS *ptMsg);
void __stdcall UIInvTrophyCaseOnMouseMove(_PARAMS *ptMsg);
void __stdcall UIInvTrophyCaseOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIInvTrophyCaseOnChar(_PARAMS *ptMsg);
void __stdcall UIInvTrophyCaseOnBeltKey(_PARAMS *ptMsg);
void __stdcall GuildEmblemOnLButtonDown(_PARAMS *ptMsg);
void __stdcall GuildEmblemOnLButtonUp(_PARAMS *ptMsg);
void __stdcall GuildEmblemOnMouseMove(_PARAMS *ptMsg);
void __stdcall GuildEmblemOnKeyClose(_PARAMS *ptMsg);
void __stdcall GuildEmblemOnChar(_PARAMS *ptMsg);
void __stdcall UIInvGuildPostsOnCloseKey(_PARAMS *ptMsg);
void __stdcall UIPanelOnKeyClose(_PARAMS *ptMsg);
void __stdcall HelpOnLButtonDown(_PARAMS *ptMsg);
void __stdcall HelpOnLButtonUp(_PARAMS *ptMsg);
void __stdcall HelpOnKeyClose(_PARAMS *ptMsg);
void __stdcall HelpOnChar(_PARAMS *ptMsg);
void __stdcall HelpHintOnLButtonDown(_PARAMS *ptMsg);
void __stdcall HelpHintOnLButtonUp(_PARAMS *ptMsg);

static CLIENTMSGHANDLER sgatUiHandlers1010b9f8[4] =
{
	{ 0, WM_LBUTTONDOWN, UIPanelOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIPanelOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIPanelOnMouseMove },
	{ 0, WM_RBUTTONDOWN, UIPanelOnRButtonDown },
};

static CLIENTMSGHANDLER sgatUiHandlers1010ba28[4] =
{
	{ 0, WM_LBUTTONDOWN, UIInvOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvOnLButtonUp },
	{ 0, WM_RBUTTONDOWN, UIInvOnRButtonDown },
	{ 0, WM_MOUSEMOVE, UIInvOnMouseMove },
};

static CLIENTMSGHANDLER sgatUiHandlers1010ba58[11] =
{
	{ 0, WM_RBUTTONDOWN, UIInvNPCTradeOnRButtonDown },
	{ 0, WM_LBUTTONDOWN, UIInvNPCTradeOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvNPCTradeOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvNPCTradeOnMouseMove },
	{ 3, VK_ESCAPE, UIInvNPCTradeOnCloseKey },
	{ 3, VK_SPACE, UIInvNPCTradeOnCloseKey },
	{ 3, VK_OEM_3, UIInvNPCTradeOnBeltKey },
	{ 3, VK_RETURN, UIInvOnEnterKey },
	{ 3, VK_OEM_3, UIInvNPCTradeOnBeltKey },
	{ 3, VK_SPACE, UIInvNPCTradeOnCloseKey },
	{ 3, 'N', UIOnExpireMessagesKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bae0[2] =
{
	{ 0, WM_LBUTTONDOWN, UISkillstreeOnMouseDown },
	{ 0, WM_LBUTTONUP, UISkillstreeOnMouseUp },
};

static CLIENTMSGHANDLER sgatUiHandlers1010baf8[1] =
{
	{ 0, WM_LBUTTONDOWN, UISpellselOnLButtonDown },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bb08[2] =
{
	{ 0, WM_LBUTTONDOWN, UICharOnLButtonDown },
	{ 0, WM_LBUTTONUP, UICharOnLButtonUp },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bb20[4] =
{
	{ 0, WM_CHAR, ChatOnChar },
	{ 3, VK_UP, ChatOnHistoryKey },
	{ 3, VK_DOWN, ChatOnHistoryKey },
	{ 0, WM_LBUTTONDOWN, ChatOnLButtonDown },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bb50[2] =
{
	{ 0, WM_LBUTTONDOWN, LevelUpOnStatsLButtonDown },
	{ 0, WM_LBUTTONUP, LevelUpOnStatsLButtonUp },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bb68[1] =
{
	{ 3, VK_F11, PartyOnKeySelectUnit },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bb78[2] =
{
	{ 0, WM_LBUTTONDOWN, LevelUpOnSkillsLButtonDown },
	{ 0, WM_LBUTTONUP, LevelUpOnSkillsLButtonUp },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bb90[7] =
{
	{ 0, WM_LBUTTONDOWN, UIRestartMenuOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIRestartMenuOnLButtonUp },
	{ 3, VK_DOWN, UIRestartMenuOnDownKey },
	{ 3, VK_UP, UIRestartMenuOnUpKey },
	{ 3, VK_LEFT, UIRestartMenuOnLeftKey },
	{ 3, VK_RIGHT, UIRestartMenuOnRightKey },
	{ 3, VK_RETURN, UIRestartMenuOnEnterKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bbe8[15] =
{
	{ 0, WM_LBUTTONDOWN, CmdOnMouseDown },
	{ 0, WM_LBUTTONUP, CmdOnMouseUp },
	{ 0, WM_RBUTTONDOWN, CmdOnMouseDown },
	{ 0, WM_RBUTTONUP, CmdOnMouseUp },
	{ 3, VK_DOWN, CmdOnArrowDown },
	{ 3, VK_UP, CmdOnArrowUp },
	{ 3, VK_LEFT, CmdOnArrowLeft },
	{ 3, VK_RIGHT, CmdOnArrowRight },
	{ 3, VK_PRIOR, CmdOnPageUp },
	{ 3, VK_NEXT, CmdOnPageDown },
	{ 3, VK_RETURN, CmdOnEnter },
	{ 3, VK_DELETE, CmdOnClearBinding },
	{ 3, 8, CmdOnClearBinding },
	{ 3, VK_ESCAPE, CmdOnCancelKey },
	{ 3, VK_SPACE, CmdOnCancelKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bca0[1] =
{
	{ 0, WM_MOUSEWHEEL, CmdOnWheel },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bcb0[5] =
{
	{ 3, VK_UP, UIAutomapOnUpKey },
	{ 3, VK_DOWN, UIAutomapOnDownKey },
	{ 3, VK_RIGHT, UIAutomapOnRightKey },
	{ 3, VK_LEFT, UIAutomapOnLeftKey },
	{ 3, VK_END, UIAutomapOnEndKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bcf0[4] =
{
	{ 0, WM_RBUTTONDOWN, UIQuestLogOnOpenButtonDown },
	{ 0, WM_RBUTTONUP, UIQuestLogOnOpenButtonUp },
	{ 0, WM_LBUTTONDOWN, UIQuestLogOnOpenButtonDown },
	{ 0, WM_LBUTTONUP, UIQuestLogOnOpenButtonUp },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bd20[7] =
{
	{ 0, WM_RBUTTONDOWN, UIQuestLogOnPanelButtonDown },
	{ 0, WM_RBUTTONUP, UIQuestLogOnPanelButtonUp },
	{ 0, WM_LBUTTONDOWN, UIQuestLogOnPanelButtonDown },
	{ 0, WM_LBUTTONUP, UIQuestLogOnPanelButtonUp },
	{ 3, VK_ESCAPE, UIQuestLogOnCloseKey },
	{ 3, VK_ESCAPE, UIQuestLogOnCloseKey },
	{ 3, VK_ESCAPE, UIQuestLogOnCloseKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bd78[2] =
{
	{ 0, WM_LBUTTONDOWN, UITextOnScrollButtonDown },
	{ 0, WM_RBUTTONDOWN, UITextOnScrollButtonDown },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bd90[9] =
{
	{ 0, WM_LBUTTONDOWN, WpMouseDown },
	{ 0, WM_LBUTTONUP, WpMouseUp },
	{ 0, WM_RBUTTONDOWN, WpMouseDown },
	{ 0, WM_RBUTTONUP, WpMouseUp },
	{ 0, WM_CHAR, WpCancel },
	{ 0, WM_SYSKEYDOWN, WpCancel },
	{ 0, WM_SYSKEYUP, WpCancel },
	{ 3, VK_ESCAPE, WpCancel },
	{ 3, VK_ESCAPE, WpCancel },
};

static CLIENTMSGHANDLER sgatUiHandlers1010be00[2] =
{
	{ 0, WM_LBUTTONDOWN, UIRestartMiniOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIRestartMiniOnLButtonUp },
};

static CLIENTMSGHANDLER sgatUiHandlers1010be18[2] =
{
	{ 0, WM_LBUTTONDOWN, UIPartyOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIPartyOnLButtonUp },
};

static CLIENTMSGHANDLER sgatUiHandlers1010be30[12] =
{
	{ 0, WM_RBUTTONDOWN, UIInvTradeOnRButton },
	{ 0, WM_RBUTTONUP, UIInvTradeOnRButton },
	{ 0, WM_LBUTTONDOWN, UIInvTradeOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvTradeOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvTradeOnMouseMove },
	{ 3, VK_ESCAPE, UIInvTradeOnCloseKey },
	{ 3, VK_SPACE, UIInvTradeOnCloseKey },
	{ 3, VK_OEM_3, UIInvOnBeltKey },
	{ 3, VK_RETURN, UIInvOnEnterKey },
	{ 3, VK_SPACE, UIInvTradeOnCloseKey },
	{ 3, VK_OEM_3, UIInvOnBeltKey },
	{ 3, 'N', UIOnExpireMessagesKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bec0[11] =
{
	{ 0, WM_RBUTTONDOWN, UIInvNPCTradeOnRButtonDown },
	{ 0, WM_LBUTTONDOWN, UIInvBankOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvBankOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvBankOnMouseMove },
	{ 3, VK_ESCAPE, UIInvBankOnCloseKey },
	{ 3, VK_SPACE, UIInvBankOnCloseKey },
	{ 3, VK_OEM_3, UIInvOnBeltKey },
	{ 3, VK_SPACE, UIInvBankOnCloseKey },
	{ 3, VK_OEM_3, UIInvOnBeltKey },
	{ 3, 'N', UIOnExpireMessagesKey },
	{ 3, VK_RETURN, UIInvOnEnterKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bf48[11] =
{
	{ 0, WM_RBUTTONDOWN, UIInvNPCTradeOnRButtonDown },
	{ 0, WM_LBUTTONDOWN, UIInvCubeOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvCubeOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvCubeOnMouseMove },
	{ 3, VK_ESCAPE, UIInvCubeOnCloseKey },
	{ 3, VK_SPACE, UIInvCubeOnCloseKey },
	{ 3, VK_OEM_3, UIInvOnBeltKey },
	{ 3, VK_SPACE, UIInvCubeOnCloseKey },
	{ 3, VK_OEM_3, UIInvOnBeltKey },
	{ 3, 'N', UIOnExpireMessagesKey },
	{ 3, VK_RETURN, UIInvOnEnterKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010bfd0[9] =
{
	{ 0, WM_LBUTTONDOWN, UIGuildStoneOnMouseDown },
	{ 0, WM_RBUTTONDOWN, UIGuildStoneOnMouseDown },
	{ 0, WM_LBUTTONUP, UIGuildStoneOnMouseUp },
	{ 0, WM_RBUTTONUP, UIGuildStoneOnMouseUp },
	{ 3, VK_ESCAPE, UIGuildStoneOnKeyClose },
	{ 3, VK_SPACE, UIGuildStoneOnKeyClose },
	{ 0, WM_CHAR, UIGuildStoneOnChar },
	{ 3, VK_LEFT, UIGuildStoneOnLeftKey },
	{ 3, VK_RIGHT, UIGuildStoneOnRightKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010c040[10] =
{
	{ 0, WM_LBUTTONDOWN, UIInvGuildVaultOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvGuildVaultOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvGuildVaultOnMouseMove },
	{ 3, VK_ESCAPE, UIInvGuildVaultOnCloseKey },
	{ 3, VK_SPACE, UIInvGuildVaultOnCloseKey },
	{ 0, WM_CHAR, UIInvGuildVaultOnChar },
	{ 3, VK_OEM_3, UIInvGuildVaultOnBeltKey },
	{ 3, VK_SPACE, UIInvGuildVaultOnCloseKey },
	{ 3, VK_OEM_3, UIInvGuildVaultOnBeltKey },
	{ 3, 'N', UIOnExpireMessagesKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010c0b8[10] =
{
	{ 0, WM_LBUTTONDOWN, UIInvTrophyCaseOnLButtonDown },
	{ 0, WM_LBUTTONUP, UIInvTrophyCaseOnLButtonUp },
	{ 0, WM_MOUSEMOVE, UIInvTrophyCaseOnMouseMove },
	{ 3, VK_ESCAPE, UIInvTrophyCaseOnCloseKey },
	{ 3, VK_SPACE, UIInvTrophyCaseOnCloseKey },
	{ 0, WM_CHAR, UIInvTrophyCaseOnChar },
	{ 3, VK_OEM_3, UIInvTrophyCaseOnBeltKey },
	{ 3, VK_SPACE, UIInvTrophyCaseOnCloseKey },
	{ 3, VK_OEM_3, UIInvTrophyCaseOnBeltKey },
	{ 3, 'N', UIOnExpireMessagesKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010c130[6] =
{
	{ 0, WM_LBUTTONDOWN, GuildEmblemOnLButtonDown },
	{ 0, WM_LBUTTONUP, GuildEmblemOnLButtonUp },
	{ 0, WM_MOUSEMOVE, GuildEmblemOnMouseMove },
	{ 3, VK_ESCAPE, GuildEmblemOnKeyClose },
	{ 3, VK_SPACE, GuildEmblemOnKeyClose },
	{ 0, WM_CHAR, GuildEmblemOnChar },
};

static CLIENTMSGHANDLER sgatUiHandlers1010c178[1] =
{
	{ 3, VK_ESCAPE, UIInvGuildPostsOnCloseKey },
};

static CLIENTMSGHANDLER sgatUiHandlers1010c188[2] =
{
	{ 3, VK_SPACE, UIPanelOnKeyClose },
	{ 3, VK_SPACE, UIPanelOnKeyClose },
};

static CLIENTMSGHANDLER sgatUiHandlers1010c1a0[5] =
{
	{ 0, WM_LBUTTONDOWN, HelpOnLButtonDown },
	{ 0, WM_LBUTTONUP, HelpOnLButtonUp },
	{ 3, VK_SPACE, HelpOnKeyClose },
	{ 3, VK_ESCAPE, HelpOnKeyClose },
	{ 0, WM_CHAR, HelpOnChar },
};

static CLIENTMSGHANDLER sgatUiHandlers1010c1e0[2] =
{
	{ 0, WM_LBUTTONDOWN, HelpHintOnLButtonDown },
	{ 0, WM_LBUTTONUP, HelpHintOnLButtonUp },
};

static UIKEYREC sgatUiKeys[8] =
{
	{ { 5, 6, 9, 8, 10, -1 }, sgatUiHandlers1010ba58, 0 },
	{ { 4, 6, 7, 8, 9, -1 }, sgatUiHandlers1010c0b8, 0 },
	{ { 5, 6, 7, 8, 9, -1 }, sgatUiHandlers1010bec0, 0 },
	{ { 4, 6, 7, 8, 9, -1 }, sgatUiHandlers1010c040, 0 },
	{ { 6, 7, 9, 10, 11, -1 }, sgatUiHandlers1010be30, 0 },
	{ { 5, 6, 7, 8, 9, -1 }, sgatUiHandlers1010bf48, 0 },
	{ { 5, -1, 6, -1, -1, -1 }, sgatUiHandlers1010bd20, 0 },
	{ { 0, -1, 1, -1, -1, -1 }, sgatUiHandlers1010c188, 0 },
};

static struct
{
	UIQUESTPIC atUiQuestPics[2];
	BYTE field_1a[2];
	int nUiQuestPics;
	BYTE field_20[5040];
	int *apnStateTbl[NUM_UI];
	int NumStateTbl;
	int nUi1010d758;
} sgtUiDataBlock =
{
	{ { 8, 1, "A1Q1" }, { 20, 5, "A1Q5" } },
	{ 0 },
	2,
	{
		0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 0, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
		0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 0, 0,
		0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0,
		0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0,
		0, 0, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 3,
		0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 3, 0,
		0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0,
		0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
		3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 0,
		0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 3, 0, 0, 0, 1, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 2,
		0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
		0, 2, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
		1, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 2, 0,
		0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0,
		0, 2, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
		3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3,
		0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0,
		0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0,
		2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0, 0, 3,
		0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0,
		0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 1, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 3, 0, 0, 0, 1,
		0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 3, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 3,
		0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0,
		0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
		3, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0,
		0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 3, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 3, 0, 0,
		0, 0, 0, 0, 0, 3, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 3, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 2,
		0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
		2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 3,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0,
		0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0,
		2, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3,
		0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 2,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 3, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 3, 0,
		0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 2,
		0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0,
		3, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2,
		0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0,
		0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
		2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0,
		0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 2, 0,
		0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0,
		0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
		0, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0, 0, 2,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2,
		0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0,
		0, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0,
		0, 3, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0,
		3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3,
		0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 3, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 3, 0, 0, 0, 1, 0, 0, 0, 2, 0,
		0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0,
		0, 3, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0,
		0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 2,
		0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 3, 0,
		0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0,
		0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
		3, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 2,
		0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 2, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		3, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 2,
		0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 3, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0,
		0, 1, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0,
		0, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 2,
		0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0,
		0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2,
		0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0,
		0, 1, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
		3, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 2,
		0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1, 0,
		0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0,
		0, 2, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0, 0,
		3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3,
		0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 0, 0,
		0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 1, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0,
		0, 0, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 2, 0,
		0, 0, 3, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0,
		0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
		3, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 3, 0, 0, 0, 1, 0, 0, 0, 2,
		0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 0, 0,
		0, 0, 3, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
		2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 3,
		0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 3, 0,
		0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0,
		0, 3, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
		2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0,
		0, 0, 3, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0,
		0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 3, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1,
		0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 2, 0, 0,
		0, 3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0,
		3, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 2,
		0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 1, 0,
		0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0,
		0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0,
		2, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 2,
		0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0,
		0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
		1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0,
		0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1,
		0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0,
		0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0,
		0, 1,
	},
	{
		(int *)&sgtUiStatePool, (int *)((BYTE *)&sgtUiDataBlock + 32),
		(int *)((BYTE *)&sgtUiDataBlock + 172), (int *)((BYTE *)&sgtUiDataBlock + 312),
		(int *)((BYTE *)&sgtUiDataBlock + 452), (int *)((BYTE *)&sgtUiDataBlock + 592),
		(int *)((BYTE *)&sgtUiDataBlock + 732), (int *)((BYTE *)&sgtUiDataBlock + 872),
		(int *)((BYTE *)&sgtUiDataBlock + 1012), (int *)((BYTE *)&sgtUiDataBlock + 2552),
		(int *)((BYTE *)&sgtUiDataBlock + 1152), (int *)((BYTE *)&sgtUiDataBlock + 1292),
		(int *)((BYTE *)&sgtUiDataBlock + 1432), (int *)((BYTE *)&sgtUiDataBlock + 1572),
		(int *)((BYTE *)&sgtUiDataBlock + 1712), (int *)((BYTE *)&sgtUiDataBlock + 1852),
		(int *)((BYTE *)&sgtUiDataBlock + 1992), (int *)((BYTE *)&sgtUiDataBlock + 2132),
		(int *)((BYTE *)&sgtUiDataBlock + 2272), (int *)((BYTE *)&sgtUiStatePool + 140),
		(int *)((BYTE *)&sgtUiDataBlock + 2412), (int *)((BYTE *)&sgtUiDataBlock + 3112),
		(int *)((BYTE *)&sgtUiDataBlock + 3252), (int *)((BYTE *)&sgtUiDataBlock + 3392),
		(int *)((BYTE *)&sgtUiDataBlock + 3532), (int *)((BYTE *)&sgtUiDataBlock + 3672),
		(int *)((BYTE *)&sgtUiDataBlock + 3812), (int *)((BYTE *)&sgtUiDataBlock + 3952),
		(int *)((BYTE *)&sgtUiDataBlock + 4092), (int *)((BYTE *)&sgtUiDataBlock + 4232),
		(int *)((BYTE *)&sgtUiDataBlock + 4372), (int *)((BYTE *)&sgtUiDataBlock + 4512),
		(int *)((BYTE *)&sgtUiDataBlock + 4652), (int *)((BYTE *)&sgtUiDataBlock + 4792),
		(int *)((BYTE *)&sgtUiDataBlock + 4932),
	},
	35,
	19,
};

DWORD __fastcall UIChangeState(DWORD nUIId, DWORD nUIState);
static void __fastcall UISetPanelKeys(UIKEYREC *ptKeys);
BOOL __fastcall UIGetFreeScreenRect(RECT *ptRect);
void __fastcall UIEndLoadingScreen(void);
static WORD * __fastcall UIGetPlayerHoverName(UNIT *ptUnit, DWORD *pnPercent, DWORD *pdwColor, WORD *pwszText);
static void __fastcall UIDrawCenteredText(const WORD *pwszText, DWORD dwFont, int nY, DWORD dwColor);
static void __fastcall UIDrawDeathScreens(void);
static void UIDrawPanels(void);
static void __fastcall UIDestroyNumberBox(void);
static void __fastcall UIDestroyGuildBox(void);
static void __fastcall UIOnUnitHoverName(UNIT *ptUnit);
static BOOL __fastcall UINumberBoxOnDialog(void);
static BOOL __fastcall UINumberBoxOnEdit(void);
static BOOL __fastcall UINumberBoxOnSpin(void);
static BOOL __fastcall UINumberBoxOnAccept(void);
static BOOL __fastcall UINumberBoxOnCancel(void);
static BOOL __fastcall UIGuildBoxOnDialog(void);
static BOOL __fastcall UIGuildBoxOnEdit(void);
static BOOL __fastcall UIGuildBoxOnButtonFirst(void);
static BOOL __fastcall UIGuildBoxOnButtonSecond(void);

void __stdcall UIOnExpireMessagesKey(_PARAMS *ptMsg)
{
	UITextExpireGlobalMessages();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

HCELFILE __fastcall UILoadCel(const char *pszName)
{
	char szPath[MAX_PATH];
	char *pszEnd;
	int i;

	wsprintfA(szPath, "%s\\UI\\", "DATA\\GLOBAL");
	pszEnd = &szPath[SStrLen(szPath)];
	for (i = 0; pszName[i]; i++)
		*pszEnd++ = pszName[i];
	*pszEnd = 0;
	return ArchiveLoadCel(szPath, 0);
}

void __fastcall UIInit(void)
{
	char szPath[MAX_PATH];
	DWORD dwMiniPanel;
	int i;

	UIPanelInit();
	UIRestartInitMiniPanel();
	UITextInit();
	HelpLoadPictures();
	LevelUpLoadPictures();
	PartyLoadIcons();
	UINPCMenuInit();
	UIAutomapInit();
	WpInit();
	UITradeSetStateNone();
	sgpUi10143440 = NULL;
	sgpUi10143444 = NULL;
	sgpUi10143448 = NULL;
	sgpUi10143450 = NULL;
	sgpUi1014344c = NULL;
	sgfUi10143454 = FALSE;
	sgpUi101434d8 = NULL;
	sgpUi101434dc = NULL;
	sgpUi101434e0 = NULL;
	sgpUi101434e4 = NULL;
	UIInvLoadPictures();
	for (i = 0; i < NUM_UI; i++)
		sganUiState[i] = 0;
	UIChangeState(0, 0);
	if (!SRegLoadValue("Diablo II", "Mini Panel", 1, &dwMiniPanel) || !dwMiniPanel)
		UIChangeState(21, UI_TOGGLE);
	UIChangeState(34, 0);
	wsprintfA(szPath, "%s\\UI\\CURSOR\\Pentspin", "DATA\\GLOBAL");
	sghUiPentspin = ArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\CURSOR\\focus16", "DATA\\GLOBAL");
	sghUiFocus16 = ArchiveLoadCel(szPath, 0);
	wsprintfA(szPath, "%s\\UI\\menu\\boxpieces", "DATA\\GLOBAL");
	sghUiBoxPieces = ArchiveLoadCel(szPath, 0);
	UIUseItemInit();
	UIDialogInit();
	UIInvLoadNPCTradePictures();
	UILISTBOXLoadSlider();
	UIQuestLogInit();
	UICmdTblInit();
	UIRestartInitMenus();
	CmdInit();
}

void __fastcall UIShutdown(void)
{
	UIChangeState(0, 1);
	UIPanelShutdown();
	if (UnitGetPlayer())
	{
		UISpellselShutdown();
		UISkillstreeUnloadChart();
	}
	D2WinFontDestroy();
	UITextShutdown();
	UIRestartShutdownMiniPanel();
	HelpFreePictures();
	LevelUpFreePictures();
	PartyFreeIcons();
	UINPCMenuShutdown();
	UIAutomapShutdown();
	WpShutdown();
	UITradeCancel();
	UIDestroyNumberBox();
	UIDestroyGuildBox();
	UIInvUnloadPictures();
	UIUseItemShutdown();
	UIQuestLogShutdown();
	UIInvUnloadTradePictures();
	UIDialogShutdown();
	UILISTBOXUnloadSlider();
	ArchiveFreeCel(sghUiPentspin);
	sghUiPentspin = NULL;
	ArchiveFreeCel(sghUiFocus16);
	sghUiFocus16 = NULL;
	ArchiveFreeCel(sghUiBoxPieces);
	sghUiBoxPieces = NULL;
	if (sghUiBuySell)
	{
		ArchiveFreeCel(sghUiBuySell);
		sghUiBuySell = NULL;
	}
	if (sghUiActPic)
	{
		ArchiveFreeCel(sghUiActPic);
		sghUiActPic = NULL;
	}
	UICmdTblShutdown();
	UIRestartShutdownMenus();
	CmdShutdown();
}

void __fastcall UIResetActPanels(void)
{
	UIInvInitColors();
	UIPartySetHintFrameColorRed();
	UIPartySetHintFrameColorBlack();
	UISkillstreeSetTabColor();
	UIPanelInitColorRed();
	UIPanelInitColorGold();
	UIPanelInitBeltBoxColors();
	UIPanelInitColorBlue();
}

void __fastcall UINothing(void)
{
}

DWORD __fastcall UIIdentity(DWORD dwValue)
{
	return dwValue;
}

void __fastcall UIUpperCaseText(WORD *pwszText)
{
	int nLength;
	WORD wChar;
	WORD *pwszCur;
	int nCount;

	if (!pwszText)
		return;
	nLength = D2LangUnicodestrlen(pwszText);
	if (nLength <= 0)
		return;
	pwszCur = pwszText;
	nCount = nLength;
	do
	{
		wChar = *pwszCur;
		if (wChar < 256)
			wChar = ((WORD *)D2LangUnicode_toUpperTable)[wChar];
		*pwszCur++ = wChar;
	} while (--nCount);
}

WORD * __fastcall UIPrependColorCode(WORD *pszSrc, int nValue)
{
	char szNumber[3];

	if (!*pszSrc)
		return pszSrc;
#line 784
	D2ASSERT(Unicode::strlen(pszSrc) < 500);
	Unicode wszText[512] = {0};
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(3994));
	Unicode wszNumber[3];
	wsprintfA(szNumber, "%d", nValue);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 2);
	D2LangUnicodestrcat(wszText, wszNumber);
	D2LangUnicodestrcat(wszText, pszSrc);
	D2LangUnicodestrcpy(pszSrc, wszText);
	return pszSrc;
}

WORD * __fastcall UIWrapTextColorCodes(WORD *pszSrc, int nValue, int nValue2)
{
	char szNumber[4];

	if (!*pszSrc)
		return pszSrc;
#line 812
	D2ASSERT(Unicode::strlen(pszSrc) < 500);
	Unicode wszText[512] = {0};
	Unicode wszNumber[3];

	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(3994));
	wsprintfA(szNumber, "%d", nValue);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 2);
	D2LangUnicodestrcat(wszText, wszNumber);
	D2LangUnicodestrcat(wszText, pszSrc);
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3994));
	wsprintfA(szNumber, "%d", nValue2);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 2);
	D2LangUnicodestrcat(wszText, wszNumber);
	D2LangUnicodestrcpy(pszSrc, wszText);
	return pszSrc;
}

static __inline BOOL UITestNpcMenuOpen(void)
{
	DWORD dwNpcId;

	return UINPCMenuGetActiveId(&dwNpcId);
}

#pragma auto_inline(off)

void __fastcall UISetHoverText(const WORD *pwszText, int nX, int nY, DWORD dwColor)
{
	sgawszUiHover[0] = 0;
	if (!pwszText)
		return;
	D2LangUnicodestrcpy(sgawszUiHover, pwszText);
	sgnUiHoverX = nX;
	sgnUiHoverY = nY;
	sgdwUiHoverColor = dwColor;
}

void __fastcall UISetHoverTextBar(DWORD dwText, DWORD dwX, DWORD dwY, DWORD dwColor, DWORD dwAlign, DWORD dwPercent)
{
	D2WinFontSetHoverTextBar(dwText, dwX, dwY, dwColor, dwAlign, dwPercent);
}

void __fastcall UISetTitleText(const WORD *pwszText, DWORD dwColor)
{
	int i;

	if (!pwszText)
	{
		for (i = 0; i < 30; i++)
			((DWORD *)sgawszUiTitle)[i] = 0;
		return;
	}
	D2LangUnicodestrcpy(sgawszUiTitle, pwszText);
	sgdwUiTitleColor = dwColor;
}

void __fastcall UIDrawTitleText(void)
{
	RECT tFree;

	UNIT *ptUnit;
	int nY;
	DWORD dwColor;
	DWORD dwFont;
	int nWidth;
	int i;

	ptUnit = SelectFindSelectedUnit();
	if (!ptUnit || ptUnit->eType != UNIT_MONSTER)
		return;
	nY = (int)D2WinFontGetHeight() + 39;
	dwColor = sgdwUiTitleColor;
	Unicode wszText[128];

	if (!UIGetFreeScreenRect(&tFree) || !sgawszUiTitle)
		return;
	dwFont = D2WinFontSet(6);
	D2LangUnicodestrcpy(wszText, sgawszUiTitle);
	nWidth = D2WinFontGetTextWidth(wszText);
	D2WinFontDrawText(wszText, ((tFree.left + tFree.right) >> 1) - (nWidth >> 1), nY, dwColor, 1);
	D2WinFontSet(dwFont);
}

BOOL __fastcall UISetMonsterModsText(UNIT *ptUnit)
{
	DWORD dwNpc;
	int i;

	if (ScrollGetSplit() == 1)
		return FALSE;
	if (UINPCMenuGetActiveId(&dwNpc))
		return FALSE;
	sgawszUiMonName[0] = 0;
	if (!MonsterIsUnique(ptUnit) && !MonsterIsMinion(ptUnit))
		return FALSE;
	MonUniqueWriteModsText(ptUnit, sgawszUiMonName, 256);
	return TRUE;
}

int __fastcall UICalcLifeBar(UNIT *ptUnit)
{
	int nPercent;
	int nMax;
	int nLife;

	nPercent = (int)RosterPetsGetLife(ptUnit->dwId);
	if (nPercent)
		return (nPercent << 7) / 100;
	nMax = StatsUnitCalcMaxHp_kb(ptUnit);
	if (!nMax)
		return 128;
	nLife = (int)((DWORD)StatsUnitGetValue_8t(ptUnit, 6) << 7) / nMax;
	if (nLife < 0)
		return 0;
	if (nLife > 128)
		return 128;
	return nLife;
}

void __fastcall UIDrawOrFormatItemName(UNIT *ptItem, WORD *pwszOut, int nSize)
{
	char szNumber[12];

	const WORD *pwszName;
	DWORD dwColor;
	ITEMSTXT *ptItemStats;
	int nAmount;

	sgnUiTextY -= 16;
	if (!ptItem)
		return;
	pwszName = UnitGetName(ptItem);
	dwColor = 0;
	switch (ITEMSDataGetModType_wcb(ptItem))
	{
	case 6:
		dwColor = 9;
		break;
	case 4:
		dwColor = 3;
		break;
	case 5:
		dwColor = 2;
		break;
	case 7:
		dwColor = 4;
		break;
	default:
		if (ITEMSDataTestFlags_z4(ptItem, 2048))
			dwColor = 5;
		break;
	}
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(ptItem->dwClassId);
	if (ptItemStats->quest && ptItemStats->code != 543647084)
		dwColor = 4;
	Unicode szString[128] = {0};
	if (ITEMSGetType_4qv(ptItem) == 4)
	{
		nAmount = StatsUnitGetValue_8t(ptItem, 14);
		Unicode wszNumber[10];

		wsprintfA(szNumber, "%i", nAmount);
		D2LangUnicodewin2Unicode(wszNumber, szNumber, 9);
		D2LangUnicodestrcpy(szString, wszNumber);
		D2LangUnicodestrcat(szString, (const WORD *)D2LangStrGetStringByIndex(3995));
		D2LangUnicodestrcat(szString, pwszName);
		if (!pwszOut)
		{
			D2WinFontSetHoverText(szString, sgnUiTextX, sgnUiTextY, dwColor, 1);
			return;
		}
		UIPrependColorCode((WORD *)szString, dwColor);
#line 1206
		D2ASSERT(Unicode::strlen(szString) < nSize);
		D2LangUnicodestrcpy(pwszOut, szString);
		return;
	}
	Unicode szItemName[128] = {0};
	UIInvWriteItemName(ptItem, (WORD *)szItemName, 256);
	if (!pwszOut)
	{
		D2WinFontSetHoverText(szItemName, sgnUiTextX, sgnUiTextY, dwColor, 1);
		return;
	}
	UIPrependColorCode((WORD *)szItemName, dwColor);
#line 1217
	D2ASSERT(Unicode::strlen(szItemName) < nSize);
	D2LangUnicodestrcpy(pwszOut, szItemName);
}

void __fastcall UIUpdateUnitHoverText(UNIT *ptUnit)
{

	int nSplit;
	DWORD dwColor;
	DWORD dwOwner;
	DWORD dwClass;
	const char *pszOwner;
	MONSTATS *ptMonStats;
	int nPercent;
	int nMaxLife;
	BOOL fDead;
	RECT tFree;
	int nWidth;
	int nX;
	int nY;

	const WORD *pwszName;
	const WORD *pwszLevel;
	BYTE bFlags;
	WORD wClass;
	DWORD dwLevel;
	LEVELDATAREC *ptLevel;
	DWORD hRoom;
	LVLWARPTXT *ptWarp;
	OBJECTSTXT *ptObject;
	char szOwner[128];
	int i;
	DWORD eFont;

	if (ScrollGetSplit() == 1)
		return;
	if (!ptUnit)
		return;
	if (ptUnit->eType == UNIT_ROOMTILE && UnitGetProximityMetric_1g1(ptUnit, UnitGetPlayer()) > 100)
		return;
	if (D2GfxGetPerspective())
	{ int nScreenX;                         int nScreenY;
		nX = (int)UnitGetXFixed_71h(ptUnit);
		nY = (int)UnitGetYFixed_qdz(ptUnit);
		if (!D2GfxScaleTestPerspectiveRange(nX, nY))
			return;
		D2GfxScaleProjectPoint(nX, nY, 0, &nScreenX, &nScreenY);
		nSplit = ScrollGetSplit();
		if (nSplit == -160)
			nScreenX = nScreenX - 160;
		else if (nSplit == 160)
			nScreenX = nScreenX + 160;
		sgnUiTextX = nScreenX;
		sgnUiTextY = nScreenY + 16;
	}
	else
	{
		nX = (int)UnitGetScreenX_yb5(ptUnit);
		sgnUiTextX = nX - ScrollGetOffsetX();
		nY = (int)UnitGetScreenY_lew(ptUnit);
		sgnUiTextY = nY - ScrollGetOffsetY();
	}
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		{
			Unicode wszName[128];
			DWORD dwPercent;
			DWORD dwNameColor;

			UIGetPlayerHoverName(ptUnit, &dwPercent, &dwNameColor, (WORD *)wszName);
			D2WinFontSetHoverTextBar(wszName, sgnUiTextX, sgnUiTextY - 72, dwNameColor, 1, dwPercent);
		}
		return;

	case UNIT_ITEM:
		if (sganUiState[13])
			return;
		UIDrawOrFormatItemName(ptUnit, NULL, 0);
		return;

	case UNIT_MONSTER:
		if (ptUnit->dwFlags0 & 512)
		{
			if (UITestNpcMenuOpen())
				return;
			nPercent = (int)RosterPetsGetLife(ptUnit->dwId);
			if (nPercent)
				nPercent = (nPercent << 7) / 100;
			else
			{
				nMaxLife = StatsUnitCalcMaxHp_kb(ptUnit);
				if (nMaxLife)
				{
					int nLife;

					nLife = (StatsUnitGetValue_8t(ptUnit, 6) << 7) / nMaxLife;
					if (nLife < 0)
						nLife = 0;
					else if (nLife > 128)
						nLife = 128;
					nPercent = nLife;
				}
				else
					nPercent = 128;
			}
			nY = sgnUiTextY - 72;
			nX = sgnUiTextX;
			pwszName = UnitGetName(ptUnit);
			D2WinFontSetHoverTextBar(pwszName, nX, nY, 0, 1, nPercent);
			return;
		}
		if (ptUnit->dwClassId == 356)
		{
			Unicode wszName[128];

			dwOwner = RosterPetsGetOwnerId(ptUnit->dwId);
			if (dwOwner != 0xFFFFFFFF)
			{
				if (!ptUnit->dwMode || ptUnit->dwMode == 12)
					return;
				pszOwner = RosterGetNameById(dwOwner);
				if (pszOwner)
				{
					Unicode::toUnicode(wszName, pszOwner, 128);
					nPercent = (RosterGetLifeNotOwn(dwOwner) << 7) / 100;
					dwColor = 0;
					if (RosterTestHostileBetween(UnitGetPlayer()->dwId, dwOwner))
						dwColor = 1;
					D2WinFontSetHoverTextBar(wszName, sgnUiTextX, sgnUiTextY - 72, dwColor, 1, nPercent);
					return;
				}
			}
		}
		{
			eFont = D2WinFontSet(1);
			dwClass = ptUnit->dwClassId;
			ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(dwClass);
			fDead = FALSE;
			Unicode wszText[256];
			if (!ptMonStats->bInteract && ptMonStats->bKillable && ptMonStats->Class[0])
			{
				sgnUiTextY = sgnUiTextY - ptMonStats->PixHeight;
				Unicode::strcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(3995));
				Unicode::strcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3995));
				Unicode::strcat(wszText, UnitGetName(ptUnit));
				Unicode::strcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3995));
				if (ptUnit->dwMode == 12)
				{
					fDead = TRUE;
					if (!StrGetUseLanguage())
					{
						Unicode::strcat(wszText, (const WORD *)D2LangStrGetStringByIndex(2315));
						Unicode::strcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3995));
					}
					else
					{ char szParen[2];
						Unicode wszParen[2];
						strcpy(szParen, "(");
						Unicode::win2Unicode(wszParen, szParen, 2);
						Unicode::strcat(wszText, wszParen);
						Unicode::strcat(wszText, (const WORD *)D2LangStrGetStringByIndex(2315));
						strcpy(szParen, ")");
						Unicode::win2Unicode(wszParen, szParen, 2);
						Unicode::strcat(wszText, wszParen);
						Unicode::strcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3995));
					}
				}
				Unicode::strcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3995));
				nPercent = UICalcLifeBar(ptUnit);
				dwColor = 0;
				if (MonsterIsUnique(ptUnit))
					dwColor = 4;
				if (MonsterIsChampion(ptUnit))
					dwColor = 3;
				if (fDead)
					dwColor = 1;
				if (dwClass == 243 || dwClass == 242 || dwClass == 211 || dwClass == 229)
					dwColor = 4;
				if (!UIGetFreeScreenRect(&tFree))
				{
					D2WinFontSet(eFont);
					return;
				}

				nWidth = D2WinFontGetTextWidth(wszText);
				D2WinFontSetHoverTextBar(wszText, ((tFree.left + tFree.right) >> 1) - (nWidth >> 1), 32, dwColor, 0, nPercent);
				if (!fDead)
				{
					if (!UISetMonsterModsText(ptUnit))
						UISetTitleText(ptMonStats->awDescriptor, dwColor);
				}
				else
					sgawszUiMonName[0] = 0;
			}
			else
			{
				sgawszUiMonName[0] = 0;
				if (UITestNpcMenuOpen() || UITextIsScrollUp())
				{
					D2WinFontSet(eFont);
					return;
				}
				sgnUiTextY = sgnUiTextY - ptMonStats->PixHeight;
				nY = sgnUiTextY;
				nX = sgnUiTextX;
				D2WinFontSetHoverText(UnitGetName(ptUnit), nX, nY, 0, 1);
			}
			D2WinFontSet(eFont);
		}
		break;

	case UNIT_OBJECT:
		{
			Unicode wszUnused[128];
			Unicode wszName[256];
			Unicode wszLevel[128] = { 0 };

			if (UITestNpcMenuOpen())
				return;
			if (UITextIsScrollUp() == 1)
				return;
			pwszName = UnitGetName(ptUnit);
			wClass = (WORD)ptUnit->dwClassId;
			nY = (int)UnitGetObjectNameOffset_yy2(ptUnit);
			ptObject = (OBJECTSTXT *)ObjTblsGetObject_stg(wClass);
			bFlags = ptObject->SubClass;
			if (bFlags & 4)
			{
				Unicode wszOwner[128];

				dwLevel = ((COBJECTDATA *)ptUnit->uTypeData)->field_04;
				ptLevel = (LEVELDATAREC *)LvlTblsGetLevelData_9zg(dwLevel);
				if (ptLevel)
				{
					if (dwLevel == 8)
					{
						if (QuestsGetState(0, 1))
							pwszLevel = (const WORD *)D2LangStrGetStringByIndex(5048);
						else
							pwszLevel = (const WORD *)D2LangStrGetStringByIndex(5047);
					}
					else
						pwszLevel = ptLevel->wszLevelName;
				}
				else
					pwszLevel = (const WORD *)D2LangStrGetStringByIndex(5389);
				Unicode::strcpy(wszLevel, pwszLevel);
				if (gnGameType != 0 && gnGameType != 1)
				{
					pszOwner = RosterFindNameByBoundId(ptUnit->dwId);
					if (pszOwner)
					{
						sprintf(szOwner, " (%s) ", pszOwner);
						Unicode::win2Unicode(wszOwner, szOwner, 128);
						Unicode::strcat(wszLevel, wszOwner);
					}
					else if (strlen(ObjectGetOwnerName(ptUnit)))
					{
						sprintf(szOwner, " (%s) ", ObjectGetOwnerName(ptUnit));
						Unicode::win2Unicode(wszOwner, szOwner, 128);
						Unicode::strcat(wszLevel, wszOwner);
					}
				}
				D2WinFontSetHoverText(wszLevel, sgnUiTextX, sgnUiTextY + nY, 0, 1);
				return;
			}
			if (bFlags & 128)
				return;
			if (bFlags & 64)
			{
				pwszName = UnitGetName(ptUnit);
				hRoom = UnitGetControlRoom();
				if (!hRoom)
					return;
				ptLevel = (LEVELDATAREC *)LvlTblsGetLevelData_9zg(DungeonRoomGetLevelId_r3(hRoom));
				Unicode::strcpy(wszName, pwszName);
				Unicode::strcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3995));
				Unicode::strcat(wszName, (const WORD *)D2LangStrGetStringByIndex(3998));
				Unicode::strcat(wszName, (const WORD *)StrGetStringByKey(ptLevel->LevelName));
				D2WinFontSetHoverText(wszName, sgnUiTextX, sgnUiTextY + nY, 0, 1);
				return;
			}
			D2WinFontSetHoverText(pwszName, sgnUiTextX, sgnUiTextY + nY, 0, 1);
		}
		return;

	case UNIT_MISSILE:
		return;

	case UNIT_ROOMTILE:
		{
			hRoom = UnitGetPathRoom_018(ptUnit);
			dwClass = ptUnit->dwClassId;
			dwLevel = DungeonRoomGetVisLevel_755(hRoom, dwClass);
			ptLevel = (LEVELDATAREC *)LvlTblsGetLevelData_9zg(dwLevel);
			if (!ptLevel)
				return;
			ptWarp = (LVLWARPTXT *)DungeonRoomGetUnitWarpDef_rgu(hRoom, ptUnit);
			if (!ptWarp)
				return;
			nX = (int)((DWORD)ptWarp->SelectDX >> 1) + ptWarp->SelectX + sgnUiTextX;
			nY = (int)((DWORD)ptWarp->SelectDY >> 1) + ptWarp->SelectY + sgnUiTextY;
			Unicode wszWarp[200] = { 0 };
			pwszLevel = ptLevel->wszLevelWarp;
			if (dwLevel == 8)
			{
				if (QuestsGetState(0, 1))
					pwszLevel = (const WORD *)D2LangStrGetStringByIndex(5086);
				else
					pwszLevel = (const WORD *)D2LangStrGetStringByIndex(5085);
			}
			Unicode::strncpy(wszWarp, pwszLevel, 199);
			D2WinFontSetHoverText(wszWarp, nX, nY, 0, 1);
		}
		return;
	}
}

static WORD * __fastcall UIGetPlayerHoverName(UNIT *ptUnit, DWORD *pnPercent, DWORD *pdwColor, WORD *pwszText)
{
	char szName[128];
	char szParen[2];

	const char *pszName;
	DWORD dwId;
	WORD *pwszResult;

	pszName = RosterGetPlayerName(ptUnit);
	if (ptUnit->dwMode == 17)
	{
		*pnPercent = 0;
		strcpy(szName, pszName);
		if (!StrGetUseLanguage())
		{
			if (szName[(int)strlen(szName) - 1] == 's')
				strcat(szName, "'");
			else
				strcat(szName, "'s");
		}
		D2LangUnicodewin2Unicode(pwszText, szName, 128);
		if (!StrGetUseLanguage())
		{
			D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3995));
			pwszResult = (WORD *)D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(2315));
			*pdwColor = 1;
			return pwszResult;
		}
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3995));
		Unicode wszParen[2];
		strcpy(szParen, "(");
		D2LangUnicodewin2Unicode(wszParen, szParen, 2);
		D2LangUnicodestrcat(pwszText, wszParen);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(2315));
		strcpy(szParen, ")");
		D2LangUnicodewin2Unicode(wszParen, szParen, 2);
		pwszResult = (WORD *)D2LangUnicodestrcat(pwszText, wszParen);
		*pdwColor = 1;
		return pwszResult;
	}
	*pnPercent = (DWORD)((RosterGetLifeNotOwn(ptUnit->dwId) << 7) / 100);
	*pdwColor = 0;
	dwId = ptUnit->dwId;
	if (RosterTestHostileBetween(UnitGetPlayer()->dwId, dwId))
		*pdwColor = 1;
	return (WORD *)D2LangUnicodewin2Unicode(pwszText, pszName, 128);
}

static __inline int UIDrawBoxSide(D2CELCONTEXT *ptCelContext, int nPiece, int nFirstFrame, int nX, int nY, int nEnd)
{
	for (; nY < nEnd; nY += 12)
	{
		nPiece++;
		ptCelContext->dwFrame = nPiece % 3 + nFirstFrame;
		D2GfxScaleDrawCel(ptCelContext, nX, nY, -1, 5, 0);
	}
	return nPiece;
}

void __fastcall UIDrawBoxFrame(RECT *ptRect)
{
	D2CELCONTEXT tCelContext;
	int nLeft;
	int nTop;
	int nCornerY;
	int nRight;
	int nBottom;
	int nCornerX;
	int nPiece;
	int nX;
	int nWidth;
	int nHeight;

	nHeight = ptRect->bottom - ptRect->top;
	nWidth = ptRect->right - ptRect->left;
	nTop = ptRect->top;
	nLeft = ptRect->left;
	nRight = nLeft + nWidth + 1;
	nBottom = nTop + nHeight + 1;
	nPiece = 0;
	memset(&tCelContext, 0, sizeof(tCelContext));
	nCornerX = nRight - 12;
	tCelContext.hCelFile = sghUiBoxPieces;
	tCelContext.dwDirection = 0;
	for (nX = nLeft + 12; nX < nCornerX - 1; nX += 12)
	{
		nPiece++;
		tCelContext.dwFrame = nPiece % 6 + 2;
		D2GfxScaleDrawCel(&tCelContext, nX, nTop + 12, -1, 5, 0);
	}
	for (nX = nLeft + 13; nX < nCornerX - 1; nX += 12)
	{
		nPiece++;
		tCelContext.dwFrame = nPiece % 6 + 16;
		D2GfxScaleDrawCel(&tCelContext, nX, nBottom + 10, -1, 5, 0);
	}
	nCornerY = nTop + 12;
	nPiece = UIDrawBoxSide(&tCelContext, nPiece, 10, nLeft - 4, nCornerY + 10, nBottom - 1);
	nPiece = UIDrawBoxSide(&tCelContext, nPiece, 13, nRight - 7, nCornerY + 12, nBottom - 1);
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, nLeft, nCornerY, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, nCornerX, nCornerY, -1, 5, 0);
	tCelContext.dwFrame = 8;
	D2GfxScaleDrawCel(&tCelContext, nLeft, nBottom + 1, -1, 5, 0);
	tCelContext.dwFrame = 9;
	D2GfxScaleDrawCel(&tCelContext, nCornerX, nBottom + 1, -1, 5, 0);
}

void __fastcall UIDrawHoverText(void)
{
	int nWidth;
	int nHeight;
	int nX;
	int nY;
	int i;

	if (!D2LangUnicodestrlen(sgawszUiHover))
		return;
	nWidth = D2WinFontGetTextWidth(sgawszUiHover) + 8;
	nHeight = (int)D2WinFontGetHeight() + 7;
	nX = sgnUiHoverX - (nWidth >> 1);
	nY = sgnUiHoverY + 2;
	if (nX < 0)
		nX = 0;
	if (nX + nWidth > 640)
		nX = 640 - nWidth;
	if (nY - nHeight < 0)
		nY = nHeight;
	if (nY > 449)
		nY = 449;
	D2WinFontDrawText(sgawszUiHover, nX, nY - 2, 0, 1);
	for (i = 0; i < 40; i++)
		((DWORD *)sgawszUiHover)[i] = 0;
}

void __fastcall UIDrawMonsterModsText(void)
{
	RECT tFree;

	UNIT *ptUnit;
	DWORD dwColor;
	int nY;
	DWORD dwFont;
	int nWidth;
	int i;

	if (!D2LangUnicodestrlen(sgawszUiMonName))
		return;
	ptUnit = SelectFindSelectedUnit();
	if (!ptUnit || ptUnit->eType != UNIT_MONSTER)
		return;
	dwColor = 0;
	if (MonsterIsUnique(ptUnit))
		dwColor = 4;
	if (MonsterIsChampion(ptUnit))
		dwColor = 3;
	nY = (int)D2WinFontGetHeight() + 39;
	Unicode wszText[128];

	if (!UIGetFreeScreenRect(&tFree))
		return;
	if (!sgawszUiMonName)
		return;
	dwFont = D2WinFontSet(6);
	D2LangUnicodestrcpy(wszText, sgawszUiMonName);
	nWidth = D2WinFontGetTextWidth(wszText);
	D2WinFontDrawText(wszText, ((tFree.left + tFree.right) >> 1) - (nWidth >> 1), nY, dwColor, 1);
	D2WinFontSet(dwFont);
}

static __inline BOOL UISetHoverTextPos(UNIT *ptUnit)
{
	int nScreenX;
	int nScreenY;
	int nSplit;
	int nX;
	int nY;

	if (D2GfxGetPerspective())
	{
		nX = (int)UnitGetXFixed_71h(ptUnit);
		nY = (int)UnitGetYFixed_qdz(ptUnit);
		if (!D2GfxScaleTestPerspectiveRange(nX, nY))
			return FALSE;
		D2GfxScaleProjectPoint(nX, nY, 0, &nScreenX, &nScreenY);
		nSplit = ScrollGetSplit();
		if (nSplit == -160)
			nScreenX = nScreenX - 160;
		else if (nSplit == 160)
			nScreenX = nScreenX + 160;
		sgnUiTextX = nScreenX;
		sgnUiTextY = nScreenY + 16;
	}
	else
	{
		sgnUiTextX = (int)UnitGetScreenX_yb5(ptUnit) - ScrollGetOffsetX();
		sgnUiTextY = (int)UnitGetScreenY_lew(ptUnit) - ScrollGetOffsetY();
	}
	return TRUE;
}

static __inline void __fastcall UIDrawLevelPicture(void)
{
	char szPath[MAX_PATH];
	DWORD hRoom;
	DWORD dwLevel;
	DWORD dwOldLevel;
	LEVELDATAREC *ptLevel;
	int i;

	hRoom = UnitGetControlRoom();
	if (!hRoom)
	{
		if (sghUiActPic)
		{
			ArchiveFreeCel(sghUiActPic);
			sghUiActPic = NULL;
			return;
		}
	}
	else
	{
		dwLevel = DungeonRoomGetLevelId_r3(hRoom);
		if (dwLevel != sgdwUiActLevel)
		{
			if (sghUiActPic)
			{
				ArchiveFreeCel(sghUiActPic);
				sghUiActPic = NULL;
			}
			dwOldLevel = sgdwUiActLevel;
			sgnUiActPicTime = dwOldLevel ? 0 : 120;
			sgdwUiActLevel = dwLevel;
		}
		if (sgnUiActPicTime >= 120)
		{
			if (sghUiActPic)
			{
				ArchiveFreeCel(sghUiActPic);
				sghUiActPic = NULL;
				return;
			}
		}
		else
		{ char szAct[32];
			char szLanguage[4];
			sgnUiActPicTime++;
			ptLevel = (LEVELDATAREC *)LvlTblsGetLevelData_9zg(dwLevel);
			sprintf(szAct, "ACT%d", (int)DrlgGetActNum_8(0, dwLevel) + 1);
			StrGetLanguageName(szLanguage, 0);
			sprintf(szPath, "%s\\UI\\%s\\%s\\%s", "DATA\\LOCAL", szLanguage, szAct, ptLevel->EntryFile);
			for (i = 0; i < sgnUiQuestPics; i++)
			{
				if (dwLevel == (DWORD)sgatUiQuestPics[i].nLevel && QuestsGetState(0, sgatUiQuestPics[i].nQuest))
				{
					sprintf(szPath, "%s\\UI\\%s\\ACT1\\%s", "DATA\\LOCAL", szLanguage, sgatUiQuestPics[i].szName);
					break;
				}
			}
			if (!sghUiActPic)
				sghUiActPic = ArchiveLoadCel(szPath, 0);
			D2WinFontDrawCelFile(sghUiActPic, 320, 100, 1, 5, 1);
		}
	}
}

void __fastcall UIDraw(DWORD dwView)
{
	char szNumber[12];

	int nSplit;
	DWORD dwId;
	UNIT *ptUnit;
	int nPercent;
	int nX;
	int nY;
	const WORD *pwszName;
	DWORD dwColor;
	ROSTERINFO *ptRoster;
	int nNumber;
	int i;

	if (sganUiState[18])
		return;
	D2WinFontSetHoverText(0, 0, 0, 0, 0);
	for (i = 0; i < 30; i++)
		((DWORD *)sgawszUiTitle)[i] = 0;
	if (sganUiState[9])
		UIRestartDrawMenu();
	if (sganUiState[11])
		CmdDrawScreen();
	UIUpdateUnitHoverText(SelectFindSelectedUnit());
	if (ScrollGetSplit() != 1)
	{
		dwId = RosterPetsFindFirstOfKind(UnitGetPlayer(), 7);
		if (dwId != 0xFFFFFFFF && RosterPetsFindInfo(dwId)->field_08 == 1)
		{
			ptUnit = UnitGetFromId(dwId, 1);
			if (ptUnit)
			{
				if (UISetHoverTextPos(ptUnit))
				{
					DWORD dwNpcId;

					if (!UINPCMenuGetActiveId(&dwNpcId))
						UISetHoverText(UnitGetName(ptUnit), sgnUiTextX, sgnUiTextY - 72, (DWORD)UICalcLifeBar(ptUnit));
				}
			}
		}
	}
	if (!sganUiState[1] && !sganUiState[12] && !sganUiState[14])
	{
		UIPanelDrawDurability();
		UIPanelDrawHandWarnings();
	}
	if (sganUiState[10] && ScrollGetSplit() != 1)
		UIAutomapDraw();
	UIDrawLevelPicture();
	UIDrawPanels();
	UITextDraw(dwView);
	D2WinFontDrawHoverText();
	ptUnit = SelectFindSelectedUnit();
	if (ptUnit && ptUnit->eType == UNIT_MONSTER)
	{
		nY = (int)D2WinFontGetHeight() + 39;
		UIDrawCenteredText(sgawszUiTitle, 6, nY, sgdwUiTitleColor);
	}
	UIDrawHoverText();
	if (D2LangUnicodestrlen(sgawszUiMonName))
	{
		ptUnit = SelectFindSelectedUnit();
		if (ptUnit && ptUnit->eType == UNIT_MONSTER)
		{
			dwColor = 0;
			if (MonsterIsUnique(ptUnit))
				dwColor = 4;
			if (MonsterIsChampion(ptUnit))
				dwColor = 3;
			nY = (int)D2WinFontGetHeight() + 39;
			UIDrawCenteredText(sgawszUiMonName, 6, nY, dwColor);
		}
	}
	if (EnvTestFlagsSecondBit())
	{
		ptUnit = UnitGetControlUnit();
		if (ptUnit)
		{
			ptRoster = RosterFindEntry(ptUnit->dwId);
			if (ptRoster)
			{
				nNumber = (int)RosterGetSortKey(ptRoster);
				Unicode wszNumber[12];

				wsprintfA(szNumber, "%d", nNumber);
				D2LangUnicodewin2Unicode(wszNumber, szNumber, 12);
				D2WinFontDrawText(wszNumber, 600, 25, 4, 0);
			}
		}
	}
	UIDrawDeathScreens();
	QuestsFXDrawGameEndsText();
}

static void __fastcall UIDrawCenteredText(const WORD *pwszText, DWORD dwFont, int nY, DWORD dwColor)
{
	RECT tFree;

	DWORD dwOldFont;
	int nWidth;
	int i;

	Unicode wszText[128];

	if (!UIGetFreeScreenRect(&tFree))
		return;
	if (!pwszText)
		return;
	dwOldFont = D2WinFontSet(dwFont);
	D2LangUnicodestrcpy(wszText, pwszText);
	nWidth = D2WinFontGetTextWidth(wszText);
	D2WinFontDrawText(wszText, ((tFree.left + tFree.right) >> 1) - (nWidth >> 1), nY, dwColor, 1);
	D2WinFontSet(dwOldFont);
}
#pragma auto_inline(on)

static void UIDrawPanels(void)
{
	int i;

	if (sganUiState[2])
		UICharDraw();
	if (sganUiState[15])
		UIQuestLogDraw();
	if (sganUiState[1] || sganUiState[12] || sganUiState[14] || sganUiState[25] || sganUiState[26] || sganUiState[28] || sganUiState[29])
		UIInvDrawPanel();
	if (sganUiState[23])
	{
		UITradeUpdateFrame();
		UIInvDrawPanel();
	}
	if (sganUiState[27])
		UIGuildStoneDrawPanel();
	if (sganUiState[30])
		UIInvDrawDialog();
	if (sganUiState[4])
		UISkillstreeDrawPanel();
	if (sganUiState[22])
		UIPartyDraw();
	UIPanelDrawHostilePic();
	if (sgpUi10143440)
		UIDialogDraw(sgpUi10143440);
	if (sganUiState[16])
		UITextDrawScroll();
	if (sganUiState[20])
		WpDraw();
	if (sganUiState[33])
		HelpDrawBackground();
	UIPanelDraw();
	if (sganUiState[3])
		UISpellselDraw();
	if (sganUiState[31])
		UIPanelSetBeltRowsOpen();
	LevelUpUpdateButtons();
	if (sganUiState[34])
		HelpDrawHint();
	if (sganUiState[6])
		LevelUpDrawStatsButton();
	if (sganUiState[7])
		LevelUpDrawSkillsButton();
	if (sganUiState[17])
		UIQuestLogDrawOpenButton();
	UIPanelDrawGlobeText();
	if (sganUiState[21])
		UIRestartDrawMiniPanel();
	if (sganUiState[5])
		ChatDrawLine();
	if (sganUiState[33])
	{
		for (i = 0; i < NUM_UI; i++)
		{
			if (sganUiState[i] == 1 && i != 0 && i != 17 && i != 6 && i != 34 && i != 7 && i != 8 && i != 14 && i != 12 && i != 21)
				UIChangeState(i, 1);
		}
		UIChangeState(33, UI_TOGGLE);
		HelpDrawScreen();
	}
	if (sganUiState[13] && ScrollGetSplit() != 1)
	{
		UIShowItemsDraw();
		if (GameGetGameType())
			UnitWalkPlayers(UIOnUnitHoverName);
	}
	if (sganUiState[8])
		UINPCMenuUpdate();
	if (sganUiState[14])
		UIUseItemDrawPanel();
	PartyUpdatePanel();
	if (sganUiState[19])
		PartyDrawIcons();
}

static void __fastcall UIDrawDeathScreens(void)
{
	char szLanguage[4];
	char szPath[MAX_PATH];

	UNIT *ptPlayer;
	HCELFILE hCelFile;
	DWORD dwLost;
	const WORD *pwszFormat;
	const WORD *pwszLeft;
	int nY;
	int nWidth;
	int nX;
	BOOL fText;
	int i;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	if (UnitIsDead(ptPlayer))
	{
		StrGetLanguageName(szLanguage, 0);
		sprintf(szPath, "%s\\UI\\%s\\youdiedhardcore", "DATA\\LOCAL", szLanguage);
		hCelFile = ArchiveLoadCel(szPath, 0);
		D2WinFontDrawCelFile(hCelFile, 320, 146, 1, 5, 1);
		sgfUi10143714 = TRUE;
		ArchiveFreeCel(hCelFile);
		nY = 194;
		sprintf(szPath, "%s\\UI\\%s\\youdiedinst", "DATA\\LOCAL", szLanguage);
		hCelFile = ArchiveLoadCel(szPath, 0);
		D2WinFontDrawCelFile(hCelFile, 320, nY, 1, 5, 1);
		ArchiveFreeCel(hCelFile);
		Unicode wszText[256];

		fText = TRUE;
		if (ClientTestHardcore())
			D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(5096));
		else if (!StatsUnitGetValue_8t(ptPlayer, 175))
			fText = FALSE;
		else
		{
			dwLost = StatsUnitGetValue_8t(ptPlayer, 175);
			D2LangUnicodesprintf(256, wszText, (const WORD *)D2LangStrGetStringByIndex(5094), dwLost);
		}
		if (fText)
		{
			nY = 242;
			D2WinFontSet(2);
			nWidth = D2WinFontGetTextWidth(wszText);
			nX = 320 - nWidth / 2;
			D2WinFontDrawText(wszText, nX, nY, 1, 1);
		}
		if (GameGetDifficulty() <= 0)
			return;
		if (ClientTestHardcore())
			return;
		D2WinFontSet(2);
		nWidth = D2WinFontGetTextWidth(D2LangStrGetStringByIndex(5095));
		nX = 320 - nWidth / 2;
		D2WinFontDrawText((const WORD *)D2LangStrGetStringByIndex(5095), nX, nY + 48, 1, 1);
	}
	else
		sgfUi10143714 = FALSE;
}

static void __fastcall UIOnUnitHoverName(UNIT *ptUnit)
{
	POINT tSquare;
	int nViewX;
	int nViewY;
	GAMERECTLTRB tRect;

	DWORD dwOut1;
	DWORD dwOut2;
	RECT tView;

	int nSplit;
	int i;

	nSplit = ScrollGetSplit();
	if (nSplit == 1)
		return;
	if (ptUnit == UnitGetPlayer())
		return;
	ViewGetRect(sgdwView, &tRect.left, &tRect.top, &tRect.right, &tRect.bottom);
	ViewGetPosition(sgdwView, &nViewX, &nViewY);
	SetRect(&tView, nViewX, nViewY, nViewX + tRect.right - tRect.left, nViewY + tRect.bottom - tRect.top);
	UnitGetScreenPosition_otz(ptUnit, &tSquare);
	tSquare.y = tSquare.y + (-70 - tView.top);
	tSquare.x = tSquare.x + (nSplit - tView.left);
	if (tSquare.x < 320 && nSplit == 160)
		return;
	if (tSquare.x > 320 && nSplit == -160)
		return;
	if (tSquare.y <= 0 || tSquare.y >= 480 || tSquare.x <= -50 || tSquare.x >= 690)
		return;
	Unicode wszText[128];

	UIGetPlayerHoverName(ptUnit, &dwOut1, &dwOut2, (WORD *)wszText);
}

void __fastcall UIInitPanel(DWORD nUIId)
{
	switch (nUIId)
	{
	case 10:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bcb0, 5);
		sgfUi101436e0 = TRUE;
		break;
	case 0:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010b9f8, 4);
		break;
	case 3:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010baf8, 1);
		break;
	case 4:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bae0, 2);
		break;
	case 2:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb08, 2);
		break;
	case 1:
		UIInvCloseNPCTrade();
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010ba28, 4);
		break;
	case 5:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb20, 4);
		UICmdTblRegisterKeyHandlers(0, 1);
		if (sganUiState[10])
			WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bcb0, 5);
		ChatOnOpen();
		break;
	case 6:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb50, 2);
		break;
	case 19:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb68, 1);
		break;
	case 7:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb78, 2);
		break;
	case 9:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb90, 7);
		SelectSetUnitHeld(NULL);
		break;
	case 11:
		CmdOnPanelOpenClose(1);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bbe8, 15);
		if (GameHasWheel() || GameHasMsWheel())
			WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bca0, 1);
		break;
	case 12:
		UICmdTblRegisterKeyHandlers(0, 1);
		UIInvOpenNPCTrade();
		UISetPanelKeys(&sgatUiKeys[0]);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010ba58, 11);
		break;
	case 15:
		UISetPanelKeys(&sgatUiKeys[6]);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bd20, 7);
		break;
	case 17:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bcf0, 4);
		break;
	case 16:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bd78, 2);
		break;
	case 20:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bd90, 9);
		break;
	case 21:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010be00, 2);
		break;
	case 22:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010be18, 2);
		UIPartyRebuildRows();
		break;
	case 23:
		UICmdTblRegisterKeyHandlers(0, 1);
		UITradeSetPanelOpened();
		UIInvClearOpeningFlag();
		UISetPanelKeys(&sgatUiKeys[4]);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010be30, 12);
		break;
	case 25:
		UICmdTblRegisterKeyHandlers(0, 1);
		UIInvLoadBankPicture();
		UISetPanelKeys(&sgatUiKeys[2]);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bec0, 11);
		break;
	case 26:
		UICmdTblRegisterKeyHandlers(0, 1);
		UIInvLoadCubePicture();
		UISetPanelKeys(&sgatUiKeys[5]);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bf48, 11);
		break;
	case 27:
		UICmdTblRegisterKeyHandlers(0, 1);
		UIGuildStoneInitPanel();
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bfd0, 9);
		break;
	case 28:
		UICmdTblRegisterKeyHandlers(0, 1);
		UIInvLoadGuildVaultPicture();
		UISetPanelKeys(&sgatUiKeys[3]);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010c040, 10);
		break;
	case 29:
		UICmdTblRegisterKeyHandlers(0, 1);
		UIInvLoadTrophyCasePicture();
		UISetPanelKeys(&sgatUiKeys[1]);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010c0b8, 10);
		break;
	case 30:
		UICmdTblRegisterKeyHandlers(0, 1);
		UIInvCreateGuildPostsDialog();
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010c178, 1);
		break;
	case 24:
		UITextCreateMessageLog();
		break;
	case 31:
		UISetPanelKeys(&sgatUiKeys[7]);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010c188, 2);
		break;
	case 32:
		UICmdTblRegisterKeyHandlers(0, 1);
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010c130, 6);
		break;
	case 33:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010c1a0, 5);
		break;
	case 34:
		WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010c1e0, 2);
		break;
	}
}

static void __fastcall UISetPanelKeys(UIKEYREC *ptKeys)
{
	int nIndex;
	WORD wKey;

	nIndex = ptKeys->anIndex[1];
	if (nIndex != -1)
	{
		if (UICmdTblHasKey(22, 1) && (wKey = UICmdTblFindKey(22, 1)) != 65535 && wKey <= 223)
			ptKeys->ptTable[nIndex].dwId = wKey;
		else
			ptKeys->ptTable[nIndex].dwId = 192;
	}
	nIndex = ptKeys->anIndex[0];
	if (nIndex != -1)
	{
		if (UICmdTblHasKey(38, 1) && (wKey = UICmdTblFindKey(38, 1)) != 65535 && wKey <= 223)
			ptKeys->ptTable[nIndex].dwId = wKey;
		else
			ptKeys->ptTable[nIndex].dwId = VK_ESCAPE;
	}
	nIndex = ptKeys->anIndex[4];
	if (nIndex != -1)
	{
		if (UICmdTblHasKey(41, 1) && (wKey = UICmdTblFindKey(41, 1)) != 65535 && wKey <= 223)
			ptKeys->ptTable[nIndex].dwId = wKey;
		else
			ptKeys->ptTable[nIndex].dwId = 78;
	}
	nIndex = ptKeys->anIndex[3];
	if (nIndex != -1)
	{
		if (UICmdTblHasKey(22, 0) && (wKey = UICmdTblFindKey(22, 0)) != 65535 && wKey <= 223)
			ptKeys->ptTable[nIndex].dwId = wKey;
		else
			ptKeys->ptTable[nIndex].dwId = 192;
	}
	nIndex = ptKeys->anIndex[2];
	if (nIndex != -1)
	{
		if (UICmdTblHasKey(38, 0) && (wKey = UICmdTblFindKey(38, 0)) != 65535 && wKey <= 223)
			ptKeys->ptTable[nIndex].dwId = wKey;
		else
			ptKeys->ptTable[nIndex].dwId = VK_ESCAPE;
	}
	nIndex = ptKeys->anIndex[5];
	if (nIndex != -1)
	{
		if (UICmdTblHasKey(41, 0) && (wKey = UICmdTblFindKey(41, 0)) != 65535 && wKey <= 223)
			ptKeys->ptTable[nIndex].dwId = wKey;
		else
			ptKeys->ptTable[nIndex].dwId = 78;
	}
}

void __fastcall UIShutdownPanel(DWORD nUIId)
{
	switch (nUIId)
	{
	case 10:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bcb0, 5);
		sgfUi101436e0 = FALSE;
		break;
	case 0:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010b9f8, 4);
		break;
	case 3:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010baf8, 1);
		break;
	case 4:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bae0, 2);
		sgdwUiTick = GetTickCount() + 100;
		break;
	case 2:
		UIDestroyNumberBox();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb08, 2);
		sgdwUiTick = GetTickCount() + 100;
		break;
	case 1:
		UIDestroyNumberBox();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010ba28, 4);
		sgdwUiTick = GetTickCount() + 100;
		break;
	case 5:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb20, 4);
		ChatOnClose();
		if (!sganUiState[12] && !sganUiState[23] && !sganUiState[25] && !sganUiState[26] && !sganUiState[27] && !sganUiState[28] && !sganUiState[29] && !sganUiState[30] && !sganUiState[32])
			UICmdTblRegisterKeyHandlers(1, 1);
		if (sganUiState[10])
			WndProcRegister(D2GfxWindowGetHandle(), sgatUiHandlers1010bcb0, 5);
		break;
	case 6:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb50, 2);
		break;
	case 19:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb68, 1);
		break;
	case 7:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb78, 2);
		break;
	case 8:
	case 14:
		sgdwUiTick = GetTickCount() + 100;
		UINPCMenuNothing();
		break;
	case 9:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bb90, 7);
		SelectClear();
		break;
	case 11:
		if (GameHasWheel() || GameHasMsWheel())
			WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bca0, 1);
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bbe8, 15);
		CmdOnPanelOpenClose(0);
		break;
	case 12:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010ba58, 11);
		UINPCMenuNothing();
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 15:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bd20, 7);
		UIQuestLogOnPanelClosed();
		sgdwUiTick = GetTickCount() + 100;
		break;
	case 17:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bcf0, 4);
		UIQuestLogOnButtonPanelClosed();
		break;
	case 16:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bd78, 2);
		UITextOnScrollPanelClosed();
		sgdwUiTick = GetTickCount() + 100;
		break;
	case 18:
		sgdwUiTick = GetTickCount() + 100;
		break;
	case 20:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bd90, 9);
		WpSendClose();
		sgdwUiTick = GetTickCount() + 100;
		break;
	case 21:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010be00, 2);
		break;
	case 22:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010be18, 2);
		UIPartyFreeRows();
		sgdwUiTick = GetTickCount() + 100;
		break;
	case 23:
		if (UITradeUpdateGiveUpTimeout())
			break;
		ScrollSetSplit(0);
		UIDestroyNumberBox();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010be30, 12);
		sgdwUiTick = GetTickCount() + 100;
		UITradeCancelPanelClosed(0);
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 25:
		UIDestroyNumberBox();
		ScrollSetSplit(0);
		UIInvCloseBank();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bec0, 11);
		sgdwUiTick = GetTickCount() + 100;
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 26:
		ScrollSetSplit(0);
		UIInvCloseCube();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bf48, 11);
		sgdwUiTick = GetTickCount() + 100;
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 27:
		ScrollSetSplit(0);
		UIDestroyGuildBox();
		UIDestroyNumberBox();
		UIGuildStoneShutdownPanel();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010bfd0, 9);
		sgdwUiTick = GetTickCount() + 100;
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 28:
		ScrollSetSplit(0);
		UIInvCloseGuildVault();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010c040, 10);
		sgdwUiTick = GetTickCount() + 100;
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 29:
		ScrollSetSplit(0);
		UIInvCloseTrophyCase();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010c0b8, 10);
		sgdwUiTick = GetTickCount() + 100;
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 30:
		ScrollSetSplit(0);
		UIInvCloseGuildPosts();
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010c178, 1);
		sgdwUiTick = GetTickCount() + 100;
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 24:
		UITextDestroyMessageLog();
		break;
	case 31:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010c188, 2);
		break;
	case 32:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010c130, 6);
		UICmdTblRegisterKeyHandlers(1, 1);
		break;
	case 33:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010c1a0, 5);
		break;
	case 34:
		WndProcUnregister(D2GfxWindowGetHandle(), sgatUiHandlers1010c1e0, 2);
		break;
	}
}

DWORD __fastcall UIGetState(DWORD nUIId)
{
#line 2612
	D2ASSERT(nUIId < NUM_UI);
	return sganUiState[nUIId];
}

static inline BOOL UIStateAllowed(DWORD nUIId, DWORD nUIState)
{
	UNIT *ptPlayer;
	DWORD dwNpc;
	int i;

#line 4173
	D2ASSERT(sgNumStateTbl == NUM_UI);
	if (nUIState != 0 && (nUIState != UI_TOGGLE || sganUiState[nUIId]))
		return TRUE;
	if (nUIId == 5 || nUIId == 9)
	{
		if (UIDialogGetCount() && nUIId == 5 && !sganUiState[24])
			return FALSE;
		if (sgdwUiTick > GetTickCount())
			return FALSE;
		if (nUIId == 9)
		{
			ptPlayer = UnitGetPlayer();
			if (!ptPlayer)
				return FALSE;
			if (ptPlayer->eType == UNIT_PLAYER && ptPlayer->dwMode == 17)
			{
				UnitSetAlive(ptPlayer);
				MsgSendCommand(65);
				if (!ClientTestHardcore())
					return FALSE;
				MsgSendEndGameAndLeave();
				sgfInGame = FALSE;
				sgfServerSessionOpen = FALSE;
				ClientSetCharacterDied();
				ClientSetExitOnReturn(FALSE);
				GameSetLeave();
				return FALSE;
			}
		}
	}
	if (UITextIsScrollUp() && nUIId != 10 && nUIId != 19 && nUIId != 17 && nUIId != 6 && nUIId != 7)
		return FALSE;
	for (i = 0; i < sgNumStateTbl; i++)
	{
		if (sganUiState[i] != 1)
			continue;
		switch (sgapnStateTbl[i][nUIId])
		{
		case 0:
			break;
		case 4:
			if (UINPCMenuGetActiveId(&dwNpc))
				UINPCMenuEndInteractionForId(dwNpc);
			break;
		case 1:
			UIChangeState(i, 1);
			break;
		case 2:
			return FALSE;
		default:
#line 4252
			D2ASSERT(nUIId != UI_STATE_SHARE);
			ErrorManagerLog(" requested %d but %d says it's an error in ui.cpp\n", nUIId, i);
			return FALSE;
		}
	}
	return TRUE;
}

DWORD __fastcall UIChangeState(DWORD nUIId, DWORD nUIState)
{
	DWORD dwOld;
	DWORD dwNew;
	UNIT *ptPlayer;
	int nX;
	int nY;

#line 4269
	D2ASSERT(nUIId < NUM_UI);
#line 4270
	D2ASSERT(nUIState <= UI_TOGGLE);
	dwOld = sganUiState[nUIId];
	if (!UIStateAllowed(nUIId, nUIState))
		return 0;
	ptPlayer = UnitGetPlayer();
	switch (nUIState)
	{
	case UI_TOGGLE:
		if (ptPlayer)
		{
			if (ptPlayer->eType == UNIT_PLAYER && !UnitIsDead(ptPlayer))
				sganUiState[nUIId] = !sganUiState[nUIId];
		}
		else
			sganUiState[nUIId] = !sganUiState[nUIId];
		break;
	case 1:
		sganUiState[nUIId] = 0;
		break;
	case 0:
		if (ptPlayer)
		{
			if (ptPlayer->eType == UNIT_PLAYER && !UnitIsDead(ptPlayer))
				sganUiState[nUIId] = 1;
		}
		else
			sganUiState[nUIId] = 1;
		break;
	}
	dwNew = sganUiState[nUIId];
	if (!dwOld)
	{
		if (dwNew)
		{
			UIInitPanel(nUIId);
			if (nUIId == 5)
				ChatClearLine();
		}
	}
	else if (!dwNew)
		UIShutdownPanel(nUIId);
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	switch (nUIId)
	{
	case 14:
		if (dwNew)
			ScrollSetSplit(-160);
		else
			ScrollSetSplit(0);
		break;
	case 12:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
	case 32:
		if (dwNew)
			ScrollSetSplit(1);
		else
			ScrollSetSplit(0);
		break;
	case 1:
		UIInvClearDescAndSelection();
	case 4:
		if (!sganUiState[2] && !sganUiState[20] && !sganUiState[15] && !sganUiState[16] && !sganUiState[22])
		{
			if (dwNew)
			{
				ScrollSetSplit(-160);
				if (sgfUi101436d0 || sgfUi101436d8)
				{
					if (nX > 160)
						CursorSetGameAreaPos(nX - 160, nY);
					sgfUi101436d0 = FALSE;
					sgfUi101436d8 = FALSE;
				}
			}
			else
			{
				ScrollSetSplit(0);
				if (sgfUi101436d0 || sgfUi101436d8)
				{
					if (nX < 320)
						CursorSetGameAreaPos(nX + 160, nY);
					sgfUi101436d0 = FALSE;
					sgfUi101436d8 = FALSE;
				}
			}
		}
		else if (dwNew)
			ScrollSetSplit(1);
		else
			ScrollSetSplit(160);
		break;
	case 2:
	case 15:
	case 16:
	case 20:
	case 22:
		if (!sganUiState[1] && !sganUiState[4])
		{
			if (dwNew)
			{
				ScrollSetSplit(160);
				if (sgfUi101436d4)
				{
					if (nX < 480)
						CursorSetGameAreaPos(nX + 160, nY);
					sgfUi101436d4 = FALSE;
				}
			}
			else
			{
				ScrollSetSplit(0);
				if (sgfUi101436d4)
				{
					if (nX > 320)
						CursorSetGameAreaPos(nX - 160, nY);
					sgfUi101436d4 = FALSE;
				}
			}
		}
		else if (dwNew)
			ScrollSetSplit(1);
		else
			ScrollSetSplit(-160);
		break;
	}
	return 1;
}

void __fastcall UICloseOpenPanels(DWORD dwArg)
{
	int i;

	for (i = 0; i < NUM_UI; i++)
	{
		if (sganUiState[i] != 1 || i == 0 || i == 17 || i == 6 || i == 34 || i == 7 || i == 8 || i == 14 || i == 12 || i == 21)
			continue;
		if (i == 10 && !dwArg)
			continue;
		UIChangeState(i, 1);
	}
}

BOOL __fastcall UIGetStateUnchecked(DWORD dwUi)
{
	return sganUiState[dwUi];
}

HCELFILE __fastcall UIGetPentagramFile(void)
{
	return sghUiPentspin;
}

HCELFILE __fastcall UIGetFocusFile(void)
{
	return sghUiFocus16;
}

void __fastcall UIClearOpenDelay(void)
{
	sgdwUiTick = 0;
}

void __fastcall UISetOpenDelay(void)
{
	sgdwUiTick = GetTickCount() + 100;
}

DWORD __fastcall UISendMouseMove(void)
{
	DWORD dwPlace;
	WORD wY;

	wY = (WORD)CursorGetY();
	dwPlace = (DWORD)wY << 16;
	dwPlace |= CursorGetX() & 65535;
	return (DWORD)SendMessageA(D2GfxWindowGetHandle(), WM_MOUSEMOVE, 0, dwPlace);
}

void __fastcall UIDrawRosterSortKey(void)
{
	char szNumber[12];

	UNIT *ptUnit;
	ROSTERINFO *ptRoster;
	int nNumber;
	int i;

	if (!EnvTestFlagsSecondBit())
		return;
	ptUnit = UnitGetControlUnit();
	if (!ptUnit)
		return;
	ptRoster = RosterFindEntry(ptUnit->dwId);
	if (!ptRoster)
		return;
	nNumber = (int)RosterGetSortKey(ptRoster);
	Unicode wszNumber[12];

	wsprintfA(szNumber, "%d", nNumber);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 12);
	D2WinFontDrawText(wszNumber, 600, 25, 4, 0);
}

void __fastcall UIDrawRosterList(void)
{
	char szNumber[12];
	char szLevel[20];
	ROSTERINFO *ptRoster;
	const char *pszName;
	const WORD *pwszLevel;
	int nLine;
	int nY;

	GfxDrawRect(120, 30, 400, 350, 0, 0);
	ptRoster = RosterGetNext(NULL);
	D2WinFontDrawText(D2LangStrGetStringByIndex(4004), 150, 55, 4, 0);
	nY = sgnUi1010d758 + sgnUi1010d758 + 30;
	if (!ptRoster)
		return;
	do
	{
		pszName = RosterGetName(ptRoster);
		Unicode wszName[16];

		D2LangUnicodewin2Unicode((WORD *)wszName, pszName, 16);
		wszName[15].wChar = 0;
		nLine = nY + 25;
		D2WinFontDrawText((WORD *)wszName, 150, nLine, 0, 0);
		Unicode wszText[20];
		if (RosterGetSharedParty(ptRoster) == 65535)
			pwszLevel = (const WORD *)D2LangStrGetStringByIndex(4015);
		else
		{
			Unicode wszLevel[3];

			wsprintfA(szLevel, "%d", RosterGetSharedParty(ptRoster));
			D2LangUnicodewin2Unicode((WORD *)wszLevel, szLevel, 2);
			D2LangUnicodestrcpy((WORD *)wszText, (const WORD *)D2LangStrGetStringByIndex(4016));
			D2LangUnicodestrcat((WORD *)wszText, (WORD *)wszLevel);
			wszText[19].wChar = 0;
			pwszLevel = (WORD *)wszText;
		}
		D2WinFontDrawText(pwszLevel, 320, nLine, 0, 0);
		if (EnvTestFlagsSecondBit())
		{
			Unicode wszNumber[12];

			wsprintfA(szNumber, "%d", RosterGetSortKey(ptRoster));
			D2LangUnicodewin2Unicode((WORD *)wszNumber, szNumber, 12);
			D2WinFontDrawText((WORD *)wszNumber, 130, nLine, 4, 0);
		}
		ptRoster = RosterGetNext(ptRoster);
		nY = nY + sgnUi1010d758;
		if (nY > 325 - sgnUi1010d758)
			return;
	} while (ptRoster);
}

void __fastcall UIInitPanelFiles(void)
{
	UIPartyLoadCels();
	UICharInit();
	UISkillstreeLoadChart();
	UISpellselInit();
	UITradeSetStateNone();
	UIInvClearDescAndSelection();
	UIPanelClearBeltItem();
	UIInvStopCubeAnimation();
	UIQuestLogClearActSelections();
	PartySetIconsShown();
	UIAutomapResetOffset(1);
	UIRestartLoadAlwaysRun();
}

void __fastcall UIShutdownPanelFiles(void)
{
	UIPartyUnloadCels();
	UICharShutdown();
	UISkillstreeUnloadChart();
	UISpellselShutdown();
	UIQuestLogClearStateRows();
	UINPCMenuResetState();
	UITradeCancel();
	UITextFreeMessages();
	if (sghUiActPic)
	{
		ArchiveFreeCel(sghUiActPic);
		sghUiActPic = NULL;
	}
	UIRestartSaveAlwaysRun();
	CursorSetHeldItem(NULL);
}

const WORD * __fastcall UIGetLevelName(DWORD dwLevel)
{
	LEVELDATAREC *ptLevel;

	ptLevel = (LEVELDATAREC *)LvlTblsGetLevelData_9zg(dwLevel);
	if (ptLevel)
	{
		if (dwLevel == 8)
		{
			if (QuestsGetState(0, 1))
				return (const WORD *)D2LangStrGetStringByIndex(5048);
			return (const WORD *)D2LangStrGetStringByIndex(5047);
		}
		return ptLevel->wszLevelName;
	}
	return (const WORD *)D2LangStrGetStringByIndex(5389);
}

void __fastcall UISendCursorItemBack(void)
{
	UNIT *ptItem;

	ptItem = CursorGetHeldItem();
	if (ptItem)
		MsgSendCommandTwoDwords(39, ptItem->dwId, ptItem->dwId);
}

static void __fastcall UIDestroyNumberBox(void)
{
	if (sgfUi10143454)
	{
		UICmdTblRegisterKeyHandlers(1, 1);
		sgfUi10143454 = FALSE;
	}
	if (sgpUi10143448)
		sgdwUi10143838 = sgpUi10143448->GetSelection();
	if (sgpUi10143440)
	{
		UIDialogDestroy(sgpUi10143440);
		sgpUi10143440 = NULL;
	}
	if (sgpUi10143444)
	{
		delete sgpUi10143444;
		sgpUi10143444 = NULL;
	}
	if (sgpUi10143448)
	{
		delete sgpUi10143448;
		sgpUi10143448 = NULL;
	}
	if (sgpUi1014344c)
	{
		delete sgpUi1014344c;
		sgpUi1014344c = NULL;
	}
	if (sgpUi10143450)
	{
		delete sgpUi10143450;
		sgpUi10143450 = NULL;
	}
	switch ((DWORD)sgnUi101436cc)
	{
	case 0:
		UICharClearNumberBoxUp();
		return;
	case 5:
		UIGuildStoneOnGoldBoxEnd();
		UIInvCloseGoldPrompt();
		return;
	case 1:
	case 2:
	case 3:
	case 4:
	case 6:
	case 7:
		UIInvCloseGoldPrompt();
		return;
	}
#line 4870
	ErrorManagerLog("not implemented dummy %s %d ", D2_THIS_FILE, __LINE__);
}

void __fastcall UICreateNumberBox(int nKind)
{

	DWORD dwLines;
	DWORD dwString;
	DWORD dwMax;
	DWORD hCursorItem;
	DWORD dwValue;
	DWORD dwLimit;
	DWORD dwRecord;
	unsigned __int64 qwCounter;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	int i;

	if (!UnitGetPlayer())
	{
		UIDestroyNumberBox();
		return;
	}
	hCursorItem = INVENTORYGetCursorItem_nkc(UnitGetPlayer()->ptInventory);
	dwMax = 0;
	if (hCursorItem)
	{
		UIDestroyNumberBox();
		return;
	}
	if (sgpUi10143440)
		return;
	if (!sgfUi10143454)
	{
		UICmdTblRegisterKeyHandlers(0, 1);
		sgfUi10143454 = TRUE;
	}
	sgdwUi10143838 = 0;
	switch ((DWORD)nKind)
	{
	case 0:
		UICharSetNumberBoxUp();
		dwString = 4033;
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 14);
		break;
	case 1:
		dwString = 4033;
		UIInvOpenGoldPrompt(1);
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 14);
		break;
	case 2:
		dwString = 4046;
		UIInvOpenGoldPrompt(2);
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 14);
		break;
	case 3:
		dwString = 4049;
		UIInvOpenGoldPrompt(3);
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 14);
		break;
	case 4:
		dwString = 4050;
		UIInvOpenGoldPrompt(4);
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 15);
		break;
	case 5:
		dwString = 1699;
		UIInvOpenGoldPrompt(5);
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 15);
		dwMax += (DWORD)StatsUnitGetValue_8t(UnitGetPlayer(), 14);
		break;
	case 6:
		dwString = 4049;
		UIInvOpenGoldPrompt(6);
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 14);
		break;
	case 7:
		dwString = 4050;
		UIInvOpenGoldPrompt(7);
		dwRecord = GuildGetData();
		if (dwRecord)
		{
			qwCounter = GuildsGetCounterA_uio(dwRecord);
			if (qwCounter > 0)
			{
				dwLimit = UnitCalcGoldLimit_otl(UnitGetPlayer());
				dwMax = qwCounter > dwLimit ? dwLimit : (DWORD)qwCounter;
			}
			else
				dwMax = 0;
		}
		break;
	default:
		UIDestroyNumberBox();
		return;
	}
	sgnUi101436cc = nKind;
	sgpUi10143440 = UIDialogCreateWithBackground(215, 140, UINumberBoxOnDialog, 0, 0, 1);
	UIDialogSetHighlightMode(sgpUi10143440, 1);
	D2WinFontSet(1);
	Unicode wszText[256];

	for (i = 0; i < 256; i++)
		wszText[i] = 0;
	if (nKind == 5)
	{
		dwValue = StatsUnitGetValue_8t(UnitGetPlayer(), 15);
		dwValue += (DWORD)StatsUnitGetValue_8t(UnitGetPlayer(), 14);
		D2LangUnicodesprintf(256, wszText, (const WORD *)D2LangStrGetStringByIndex(dwString), dwValue);
	}
	else
		D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	ptLine = UITextCreateLines((const WCHAR *)wszText, &dwLines, 200);
	while (ptLine)
	{
		UIDialogAddLine(sgpUi10143440, ptLine->pwszText, 24, 0, 4, 1, 0, 0);
		ptNext = ptLine->ptNext;
#line 5181
		D2FREE2(ptLine->pwszText);
#line 5182
		D2FREE2(ptLine);
		ptLine = ptNext;
	}
	sgpUi10143444 = new SpinnerWrapper(223, 219, 0, UINumberBoxOnSpin);
	UIDialogAddWidget(sgpUi10143440, sgpUi10143444, 0, 0);
	sgpUi10143448 = new EditBoxWrapper(258, 228, 100, 1, dwMax, 10, UINumberBoxOnEdit, 1);
	UIDialogAddWidget(sgpUi10143440, sgpUi10143448, 0, 0);
	if (sgpUi10143448)
		sgpUi10143448->SetKeyRepeat(1);
	sgpUi1014344c = new ButtonWrapper(250, 287, 0, UINumberBoxOnAccept);
	UIDialogAddWidget(sgpUi10143440, sgpUi1014344c, 0, 0);
	sgpUi1014344c->SetEnterKey(1);
	sgpUi10143450 = new ButtonWrapper(355, 287, 1, UINumberBoxOnCancel);
	UIDialogAddWidget(sgpUi10143440, sgpUi10143450, 0, 0);
	if (nKind == 2)
		UITradeWithdrawAccept();
	else if (nKind == 3 || nKind == 7 || nKind == 6)
	{
		if (sgpUi10143448)
			sgpUi10143448->SetValue(dwMax);
	}
}

static BOOL __fastcall UINumberBoxOnDialog(void)
{
	UIDestroyNumberBox();
	return FALSE;
}

static BOOL __fastcall UINumberBoxOnEdit(void)
{
	return FALSE;
}

static __inline DWORD UINumberBoxGuildMax(void)
{
	DWORD dwRecord;
	unsigned __int64 qwCounter;
	DWORD dwLimit;

	dwRecord = GuildGetData();
	if (dwRecord)
	{
		qwCounter = GuildsGetCounterA_uio(dwRecord);
		if ((DWORD)(qwCounter >> 32) > 0)
			dwLimit = UnitCalcGoldLimit_otl(UnitGetPlayer());
		else if ((DWORD)qwCounter > 0)
			dwLimit = UnitCalcGoldLimit_otl(UnitGetPlayer());
		else
			return 0;
		return qwCounter > dwLimit ? dwLimit : (DWORD)qwCounter;
	}
	return 0;
}

static BOOL __fastcall UINumberBoxOnSpin(void)
{
	DWORD dwAnswer;
	DWORD dwStep;
	DWORD dwValue;
	DWORD dwMax;

	dwAnswer = sgpUi10143444->GetSelection();
	dwStep = sgpUi10143444->GetStep(0);
	if (sgpUi10143448)
		sgdwUi10143838 = sgpUi10143448->GetSelection();
	dwValue = sgdwUi10143838;
	if (sgnUi101436cc == 4)
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 15);
	else if (sgnUi101436cc == 5)
	{
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 15);
		dwMax += (DWORD)StatsUnitGetValue_8t(UnitGetPlayer(), 14);
	}
	else if (sgnUi101436cc == 7)
		dwMax = UINumberBoxGuildMax();
	else
		dwMax = StatsUnitGetValue_8t(UnitGetPlayer(), 14);
	if (dwAnswer == 1)
	{
		dwValue += dwStep;
		if (dwValue > dwMax)
			dwValue = 0;
	}
	else if (dwAnswer == 2)
	{
		if (dwStep > dwValue)
			dwValue = dwMax;
		else if (dwValue)
			dwValue -= dwStep;
	}
	sgdwUi10143838 = dwValue;
	if (sgpUi10143448)
		sgpUi10143448->SetValue(dwValue);
	return FALSE;
}

static BOOL __fastcall UINumberBoxOnAccept(void)
{
	DWORD dwValue;
	DWORD dwKind;

	UIDestroyNumberBox();
	dwValue = sgdwUi10143838;
	dwKind = (DWORD)sgnUi101436cc;
	if (!dwValue)
	{
		if (dwKind == 2)
			UITradeChangeGoldOffer(0);
		return TRUE;
	}
	switch (dwKind)
	{
	case 0:
	case 1:
		MsgSendCommandTwoDwords(80, UnitGetPlayer()->dwId, dwValue);
		return TRUE;
	case 2:
		UITradeChangeGoldOffer(dwValue);
		break;
	case 4:
		MsgSendCommandThreeWords(79, 17, (WORD)(dwValue >> 16), (WORD)dwValue);
		break;
	case 3:
		MsgSendCommandThreeWords(79, 18, (WORD)(dwValue >> 16), (WORD)dwValue);
		break;
	case 5:
		MsgSendCommandThreeWords(79, 26, (WORD)(dwValue >> 16), (WORD)dwValue);
		break;
	case 7:
		MsgSendCommandThreeWords(79, 30, (WORD)(dwValue >> 16), (WORD)dwValue);
		break;
	case 6:
		MsgSendCommandThreeWords(79, 31, (WORD)(dwValue >> 16), (WORD)dwValue);
		break;
	default:
		return TRUE;
	}
	SoundInstCreateOrReuse(213, NULL, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall UINumberBoxOnCancel(void)
{
	UIDestroyNumberBox();
	return TRUE;
}

void __fastcall UIClearNumberBoxSlots(void)
{
	sgpUi10143440 = NULL;
	sgpUi10143444 = NULL;
	sgpUi10143448 = NULL;
	sgpUi10143450 = NULL;
	sgpUi1014344c = NULL;
	sgfUi10143454 = FALSE;
}

void __fastcall UICloseNumberBox(void)
{
	UIDestroyNumberBox();
}

void __fastcall UIDrawNumberBox(void)
{
	if (sgpUi10143440)
		UIDialogDraw(sgpUi10143440);
}

void __fastcall UIRegisterAutoMapHandlers(BOOL fRegister)
{
	if (fRegister)
	{
		if (sganUiState[10])
			WndProcRegister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcb0, 5);
		return;
	}
	if (sganUiState[10])
		WndProcUnregister(D2GfxWindowGetHandle(), (CLIENTMSGHANDLER *)sgatUiHandlers1010bcb0, 5);
}

HCELFILE __fastcall UILoadBuySellFile(void)
{
	char szPath[MAX_PATH];

	if (!sghUiBuySell)
	{
		wsprintfA(szPath, "%s\\ui\\panel\\buysellbtn", "DATA\\GLOBAL");
		sghUiBuySell = ArchiveLoadCel(szPath, 0);
	}
	return sghUiBuySell;
}

void * __fastcall UIReadFileWhole(const char *pszName, DWORD *pdwSize)
{
	char szPath[260];
	HANDLE hFile;
	BYTE *pbData;
	DWORD dwRead;

	strcpy(szPath, pszName);
	strcat(szPath, D2CMPSpriteCacheGetExtension(0));
	hFile = CreateFileA(pszName, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return NULL;
	*pdwSize = GetFileSize(hFile, NULL);
#line 5315
	pbData = (BYTE *)D2ALLOC2(*pdwSize);
	memset(pbData, 0, *pdwSize);
	ReadFile(hFile, pbData, *pdwSize, &dwRead, NULL);
	CloseHandle(hFile);
	return pbData;
}

void __fastcall UIClearGuildBoxSlots(void)
{
	sgpUi101434d8 = NULL;
	sgpUi101434dc = NULL;
	sgpUi101434e0 = NULL;
	sgpUi101434e4 = NULL;
}

static void __fastcall UIDestroyGuildBox(void)
{
	if (sgpUi101434d8)
	{
		UIDialogDestroy(sgpUi101434d8);
		sgpUi101434d8 = NULL;
	}
	if (sgpUi101434dc)
	{
		delete sgpUi101434dc;
		sgpUi101434dc = NULL;
	}
	if (sgpUi101434e0)
	{
		delete sgpUi101434e0;
		sgpUi101434e0 = NULL;
	}
	if (sgpUi101434e4)
	{
		delete sgpUi101434e4;
		sgpUi101434e4 = NULL;
	}
}

void __fastcall UICloseGuildBox(void)
{
	UIDestroyGuildBox();
}

void __stdcall UIAnswerDestroyGuildBox(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	UIDestroyGuildBox();
}

void __stdcall UIDestroyGuildBoxAnswer(_PARAMS *ptMsg)
{
	UIDestroyGuildBox();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIAnswerMessage(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

BOOL __fastcall UIGuildBoxOnFilter(void)
{
	return TRUE;
}

void __fastcall UICreateGuildBox(DWORD dwText, DWORD dwMaxLength)
{

	int i;

	Unicode wszText[256];

	if (sgpUi101434d8)
		return;
	sgpUi101434d8 = UIDialogCreateWithBackground(220, 150, UIGuildBoxOnDialog, 0, 0, 1);
	UIDialogSetHighlightMode(sgpUi101434d8, 1);
	UIDialogAddLine(sgpUi101434d8, (const WCHAR *)D2LangStrGetStringByIndex(1708), 30, 0, 4, 1, 0, 0);
	sgpUi101434dc = new EditBoxWrapper(288, 238, -1, -1, 99999, dwMaxLength, UIGuildBoxOnEdit, 1);
	UIDialogAddWidget(sgpUi101434d8, sgpUi101434dc, 0, 0);
	sgpUi101434dc->SetText(dwText);
	sgpUi101434dc->SetKeyFilter((PFNEDITBOXKEY)UIGuildBoxOnFilter);
	sgpUi101434e0 = new ButtonWrapper(225, 292, 0, UIGuildBoxOnButtonFirst);
	UIDialogAddWidget(sgpUi101434d8, sgpUi101434e0, 0, 0);
	sgpUi101434e0->SetEnterKey(1);
	sgpUi101434e4 = new ButtonWrapper(330, 292, 1, UIGuildBoxOnButtonSecond);
	UIDialogAddWidget(sgpUi101434d8, sgpUi101434e4, 0, 0);
}

static BOOL __fastcall UIGuildBoxOnDialog(void)
{
	UIDestroyGuildBox();
	return FALSE;
}

static BOOL __fastcall UIGuildBoxOnEdit(void)
{
	return FALSE;
}

static BOOL __fastcall UIGuildBoxOnButtonFirst(void)
{
	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
	UIDestroyGuildBox();
	return TRUE;
}

static BOOL __fastcall UIGuildBoxOnButtonSecond(void)
{
	SoundInstCreateOrReuse(2, NULL, 0, 0, 0);
	UIDestroyGuildBox();
	return TRUE;
}

void __fastcall UIDrawGuildBox(void)
{
	if (sgpUi101434d8)
		UIDialogDraw(sgpUi101434d8);
}

void __fastcall UISetLoadingPalette(void)
{
	char szPl2[MAX_PATH];
	char szDat[MAX_PATH];

	sprintf(szDat, "%s\\Palette\\Loading\\pal.dat", "DATA\\GLOBAL");
	sprintf(szPl2, "%s\\Palette\\Loading\\pal.pl2", "DATA\\GLOBAL");
	D2WinPaletteLoad(szDat, szPl2);
}

void __fastcall UIBeginLoadingScreen(void)
{
	char szName[MAX_PATH];

	UIEndLoadingScreen();
	UISetLoadingPalette();
	if (StrGetUseLanguage())
		sprintf(szName, "%s\\UI\\LoadingScreen", "DATA\\LOCAL");
	else
		sprintf(szName, "%s\\UI\\Loading\\Loadingscreen", "DATA\\GLOBAL");
	sghLoadScreenProgress = ArchiveLoadCel(szName, 0);
	sgnUi1014383c = 0;
	sgfUiLoading = TRUE;
	MsgSetProgress(0, 0);
	sgfUi10143438 = sgfActLeft;
}

void __fastcall UIDrawLoadingScreen(DWORD dwStep)
{
	D2CELCONTEXT tCelContext;
	DWORD dwType;
	int nFrames;
	int nWidth;

	dwType = GameGetGameType();
	GameUpdatePing();
	if (!D2GfxWindowUpdateMinimized())
	{
		D2WinPaletteUpdate();
		if (!D2GfxBeginFrame())
		{
			if (dwStep)
				sgnUi1014383c++;
			return;
		}
		{
			if (!sghLoadScreenProgress)
				UIBeginLoadingScreen();
#line 5623
			D2ASSERT(sghLoadScreenProgress);
			if (dwType == 6 || dwType == 8 || dwType == 7 || dwType == 9)
			{
				if (!sgabUiLoadColor[0])
				{
					sgabUiLoadColor[0] = (BYTE)D2WinPaletteGetColor(96, 0, 0);
					sgabUiLoadColor[1] = (BYTE)D2WinPaletteGetColor(255, 255, 0);
				}
				if (!sgfUi10143438)
				{
					D2GfxScaleFillSpan(190, 398, 450, 418, sgabUiLoadColor[1], 1);
					D2GfxScaleFillSpan(192, 400, 448, 416, 0, 5);
					nWidth = MsgGetProgress();
					if (nWidth)
						GfxDrawRect(192, 400, nWidth, 16, sgabUiLoadColor[0], 5);
				}
			}
			nFrames = (int)D2CMPCelFileGetNumFrames(sghLoadScreenProgress);
			if (sgnUi1014383c >= nFrames)
				sgnUi1014383c = nFrames - 1;
			tCelContext.hCelFile = sghLoadScreenProgress;
			tCelContext.dwDirection = 0;
			tCelContext.dwFrame = sgnUi1014383c;
			D2GfxScaleDrawCel(&tCelContext, 192, 368, -1, 5, 0);
			D2GfxEndFrameAndPresent();
			GameButtonsRelease();
			GameButtonsClear();
		}
	}
	if (dwStep)
		sgnUi1014383c++;
}

void __fastcall UISetLoadingAct(DWORD dwAct)
{
	sgdwUi10143710 = dwAct;
}

DWORD __fastcall UIGetLoadingAct(void)
{
	return sgdwUi10143710;
}

void __fastcall UIEndLoadingScreen(void)
{
	if (sghLoadScreenProgress)
	{
		ArchiveFreeCel(sghLoadScreenProgress);
		D2WinPaletteSetAct(sgdwUi10143710);
		D2CMPPalShiftSetLevel(sgdwUi10143710);
		UIAutomapSetColors();
		UIInvInitColors();
		UIPartySetHintFrameColorRed();
		UIPartySetHintFrameColorBlack();
		UISkillstreeSetTabColor();
		UIPanelInitColorRed();
		UIPanelInitColorGold();
		UIPanelInitBeltBoxColors();
		UIPanelInitColorBlue();
		EnvLoadLevel(sgdwInitLevel);
		GameExtendLatenessGrace(2000);
	}
	sgdwUi10143708 = 0;
	sghLoadScreenProgress = NULL;
	sgfUiLoading = FALSE;
}

DWORD __fastcall UIIsLoading(void)
{
	return sgfUiLoading;
}

BOOL __fastcall UITestAnimTickDue(void)
{
	DWORD dwTick;

	dwTick = GetTickCount();
	if (dwTick - sgdwUi10143844 > 50)
	{
		sgdwUi10143844 = dwTick;
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall UIGetFreeScreenRect(RECT *ptRect)
{
	ptRect->left = 0;
	ptRect->right = 640;
	ptRect->top = 0;
	ptRect->bottom = 480;
	if (sganUiState[23] || sganUiState[25] || sganUiState[26] || sganUiState[12] || sganUiState[28] || sganUiState[27])
		return FALSE;
	if (sganUiState[29] || sganUiState[22] || sganUiState[2] || sganUiState[15] || sganUiState[20])
		ptRect->left = 320;
	if (sganUiState[1] || sganUiState[4])
		ptRect->right = 320;
	return ptRect->left != ptRect->right;
}

int __fastcall UIGetWorldClickLimitY(void)
{
	return 431;
}
