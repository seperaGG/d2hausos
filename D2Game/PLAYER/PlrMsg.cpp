#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\PLAYER\\PlrMsg.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/ObjMode.h"
#include "PartyScreen.h"
#include "Player.h"
#include "PlayerPets.h"
#include "PlrModes.h"
#include "PlrMsg.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/SUNITNPC.h"
#include "../AI/AiGeneral.h"
#include "../GUILDS/Guilds.h"
#include "../SKILLS/Skills.h"
#include "Fog.imports.h"
#include "../AI/AiTatics.h"

#define UNIT_MONSTER			1
#define UNIT_OBJECT				2
#define UNIT_MISSILE			3
#define UNIT_ITEM				4
#define UNIT_ROOMTILE			5
#define NUM_UNIT_TYPES			6

#define PMODE_DEATH				0
#define PMODE_DEAD				17
#define IMODE_ONGROUND			3
#define IMODE_STORED			0
#define IMODE_INBELT			2
#define IMODE_ONCURSOR			4
#define IMODE_EQUIP				1
#define IMODE_SOCKETED			6
#define NUM_BODYLOCS			11
#define BODYLOC_RARM			4
#define BODYLOC_LARM			5
#define PLRMSG_ITEMRANGE		10
#define PLAYER_SORCERESS		1
#define PLAYER_BARBARIAN		4

#define STATS_HITPOINTS			6
#define STATS_MANA				8
#define STATS_STAMINA			10
#define STATS_LEVEL				12
#define STATS_MANARECOVERYBONUS	26
#define STATS_MANARECOVERY		27
#define STATS_VELOCITYPERCENT	67
#define STATS_ATTACKRATE		68
#define STATS_4A				74
#define STATS_AF				175

#define STATE_6A				106
#define STATE_64				100
#define STATE_46				70

#define PLRMSG_RANGE			50

static inline int PlrMsgAbs(int nValue)
{
	if (nValue < 0)
		return -nValue;
	else
		return nValue;
}
#define ABS(nValue)			PlrMsgAbs(nValue)

#pragma pack(push, 1)
struct PLRMSGXY
{
 	BYTE		bCmd;
 	WORD		wX;
 	WORD		wY;
};
typedef struct PLRMSGXY PLRMSGXY;

struct PLRMSGUNIT
{
 	BYTE		bCmd;
 	DWORD		dwUnitType;
 	DWORD		dwUnitId;
};
typedef struct PLRMSGUNIT PLRMSGUNIT;

struct PLRMSGINTERACT
{
 	BYTE		bCmd;
 	DWORD		dwUnitType;
 	DWORD		dwUnitId;
 	DWORD		dwFlag;
};
typedef struct PLRMSGINTERACT PLRMSGINTERACT;

void __fastcall PlrModeLogHack(const char *pszDesc, const char *pszFile, int nLine)
{
	if (ptEventCallbackTable && ptEventCallbackTable->fpServerLogMessage)
		ptEventCallbackTable->fpServerLogMessage(1, "Client hack detected-  desc:%s  file:%s  line:%d\n", pszDesc, pszFile, nLine);
}

#define PLRMSG_HACK(pszDesc, nLine) \
	if (ptEventCallbackTable && ptEventCallbackTable->fpServerLogMessage) \
		ptEventCallbackTable->fpServerLogMessage(1, "Client hack detected-  desc:%s  file:%s  line:%d\n", \
			(pszDesc), D2_THIS_FILE, (nLine))

struct PLRMSGITEM
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
};
typedef struct PLRMSGITEM PLRMSGITEM;

struct PLRMSGCHAT
{
 	BYTE		bCmd;
 	BYTE		bKind;
 	BYTE		field_02;
 	char		szText[256];
 	char		szName[16];
};
typedef struct PLRMSGCHAT PLRMSGCHAT;

struct PLRMSGITEMGRID
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	DWORD		dwX;
 	DWORD		dwY;
 	DWORD		dwPage;
};
typedef struct PLRMSGITEMGRID PLRMSGITEMGRID;

struct PLRMSGITEMBODY
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	BYTE		bBodyLoc;
 	BYTE		unobserved_06[3];
};
typedef struct PLRMSGITEMBODY PLRMSGITEMBODY;

struct PLRMSGBODYLOC
{
 	BYTE		bCmd;
 	WORD		wBodyLoc;
};
typedef struct PLRMSGBODYLOC PLRMSGBODYLOC;

struct PLRMSGSWAPGRID
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	DWORD		dwGridItemId;
 	DWORD		dwX;
 	DWORD		dwY;
};
typedef struct PLRMSGSWAPGRID PLRMSGSWAPGRID;

struct PLRMSGITEMXY
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	DWORD		dwX;
 	DWORD		dwY;
};
typedef struct PLRMSGITEMXY PLRMSGITEMXY;

struct PLRMSGTWOIDS
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	DWORD		dwOtherId;
};
typedef struct PLRMSGTWOIDS PLRMSGTWOIDS;

struct PLRMSGIDCODE
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	WORD		wCode;
 	BYTE		unobserved_07[2];
};
typedef struct PLRMSGIDCODE PLRMSGIDCODE;

struct PLRMSGNPC
{
 	BYTE		bCmd;
 	DWORD		dwNpcId;
 	DWORD		dwItemId;
 	DWORD		dwField09;
 	DWORD		dwField0d;
};
typedef struct PLRMSGNPC PLRMSGNPC;

struct PLRMSGID
{
 	BYTE		bCmd;
 	DWORD		dwId;
};
typedef struct PLRMSGID PLRMSGID;

struct PLRMSGNPC38
{
 	BYTE		bCmd;
 	DWORD		dwAction;
 	DWORD		dwNpcId;
 	DWORD		dwField09;
};
typedef struct PLRMSGNPC38 PLRMSGNPC38;
#pragma pack(pop)

typedef void (__fastcall *PFNCLIENTCALLBACK)(CLIENT *ptClient, void *pArg);

struct PLRMSGWHISPER
{
 	SCMDCHATDATA	*pChatData;
 	PLRMSGCHAT	*ptMsg;
 	DWORD		dwSpeakerId;
};
typedef struct PLRMSGWHISPER PLRMSGWHISPER;

static BOOL sgbWhisperSent = 0;
static BOOL sgbWhisperRefused = 0;

#define NUM_PLAYER_STATS		16
#define NUM_SKILLS				319
#define PLRMSG_MAXSKILLLEVEL	20
#define PLRMSG_OPERATERANGE		10
#define PLRMSG_FIRSTSOUND		24
#define PLRMSG_LASTSOUND		31
#define PLRMSG_NUMLEVELS		133
#define PLRMSG_NUMMONSTERS		575
#define PLRMSG_NUMHOTKEYS		16
#define PLRMSG_NUMQUESTFLAGS	41
#define PLRMSG_NUMVAULTCMDS		4
#define PLRMSG_NUMPARTYCMDS		10
#define PLRMSG_NUMCOMMANDS		100
#define PLRMSG_RUNRANGE			15
#define PLRMSG_MAXRANGE			45
#define PLRMSG_MINRANGE			5
#define PET_HIRELING			7
#define PMODE_NEUTRAL			1
#define PMODE_WALK				2
#define PMODE_RUN				3
#define STATE_6C				108
#define STATE_36				54
#define STATS_QUANTITY			70
#define OBJECT_TOWNPORTAL		59
#define ITEMCODE_EAR			544366949
#define GUILDRANK_LEADER		2

#pragma pack(push, 1)
struct PLRMSGWORD
{
 	BYTE		bCmd;
 	WORD		wValue;
};
typedef struct PLRMSGWORD PLRMSGWORD;

struct PLRMSGSELECTSKILL
{
 	BYTE		bCmd;
 	DWORD		dwSkill;
 	DWORD		dwItemId;
};
typedef struct PLRMSGSELECTSKILL PLRMSGSELECTSKILL;

struct PLRMSGOBJECTITEM
{
 	BYTE		bCmd;
 	BYTE		unobserved_01[4];
 	DWORD		dwObjectId;
 	DWORD		dwItemId;
 	WORD		wCall;
 	BYTE		unobserved_0f[2];
};
typedef struct PLRMSGOBJECTITEM PLRMSGOBJECTITEM;

struct PLRMSGWARP
{
 	BYTE		bCmd;
 	DWORD		dwObjectId;
 	WORD		wLevelId;
 	BYTE		unobserved_07[2];
};
typedef struct PLRMSGWARP PLRMSGWARP;

struct PLRMSGPETTARGET
{
 	BYTE		bCmd;
 	DWORD		dwPetId;
 	DWORD		dwUnitId;
 	DWORD		dwUnitType;
};
typedef struct PLRMSGPETTARGET PLRMSGPETTARGET;

struct PLRMSGPETMOVE
{
 	BYTE		bCmd;
 	DWORD		dwPetId;
 	WORD		wX;
 	BYTE		unobserved_07[2];
 	WORD		wY;
 	BYTE		unobserved_0b[2];
};
typedef struct PLRMSGPETMOVE PLRMSGPETMOVE;

struct PLRMSGTRADE
{
 	BYTE		bCmd;
 	WORD		wCmd;
 	WORD		wArgHigh;
 	WORD		wArgLow;
};
typedef struct PLRMSGTRADE PLRMSGTRADE;

struct PLRMSGGOLD
{
 	BYTE		bCmd;
 	DWORD		dwUnitId;
 	DWORD		dwAmount;
};
typedef struct PLRMSGGOLD PLRMSGGOLD;

struct PLRMSGHOTKEY
{
 	BYTE		bCmd;
 	DWORD		dwKey;
 	DWORD		dwItemId;
};
typedef struct PLRMSGHOTKEY PLRMSGHOTKEY;

struct PLRMSGPARTY
{
 	BYTE		bCmd;
 	BYTE		bCommand;
 	BYTE		bArg;
 	DWORD		dwUnitId;
};
typedef struct PLRMSGPARTY PLRMSGPARTY;

struct PLRMSGPARTYID
{
 	BYTE		bCmd;
 	BYTE		bCommand;
 	DWORD		dwUnitId;
};
typedef struct PLRMSGPARTYID PLRMSGPARTYID;

struct PLRMSGVAULT
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	DWORD		dwItemId;
 	BYTE		bY;
 	BYTE		bX;
};
typedef struct PLRMSGVAULT PLRMSGVAULT;

struct PLRMSGVAULTSWAP
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	DWORD		dwCursorId;
 	DWORD		dwItemId;
 	BYTE		bX;
 	BYTE		bY;
};
typedef struct PLRMSGVAULTSWAP PLRMSGVAULTSWAP;

struct PLRMSGGUILDTEXT
{
 	BYTE		bCmd;
 	BYTE		unobserved_01;
 	char		szText[256];
};
typedef struct PLRMSGGUILDTEXT PLRMSGGUILDTEXT;

struct PLRMSGGUILDSET
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	char		szText[258];
};
typedef struct PLRMSGGUILDSET PLRMSGGUILDSET;

struct PLRMSGGUILDSETTING
{
 	BYTE		bCmd;
 	BYTE		bIcon;
 	BYTE		bColor1;
 	BYTE		bColor2;
};
typedef struct PLRMSGGUILDSETTING PLRMSGGUILDSETTING;

struct PLRMSGGUILDMEMBER
{
 	BYTE		bCmd;
 	BYTE		bSubCmd;
 	int			nRank;
 	char		szName[16];
};
typedef struct PLRMSGGUILDMEMBER PLRMSGGUILDMEMBER;

struct PLRMSGNPCINTERACT
{
 	BYTE		bCmd;
 	DWORD		dwUnitType;
 	DWORD		dwUnitId;
 	DWORD		dwUnitX;
 	DWORD		dwUnitY;
};
typedef struct PLRMSGNPCINTERACT PLRMSGNPCINTERACT;
#pragma pack(pop)

typedef int (__fastcall *PFNPLRMSGPROCESS)(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
struct PLRMSGCHART
{
 	PFNPLRMSGPROCESS	pfnProcess;
};
typedef struct PLRMSGCHART PLRMSGCHART;

typedef void (__fastcall *PFNGUILDEVENT)(BYTE *pbTag, BYTE bEvent, const char *pszName, DWORD dwValue);

BOOL __fastcall ArenaUnitAlwaysFalse(GAME *ptGame, UNIT *hUnit);
CLIENT * __fastcall ClientGetNext(CLIENT *ptClient);
void __fastcall GameLeaveClient(CLIENT *ptClient, DWORD bReason);
void __fastcall SCmdSendSkill(UNIT *hUnit, WORD wSkill, BYTE bSkillLevel, BYTE bRemove);
int __fastcall SCmdSendText(CLIENT *ptClient, const char *pszText);
void __fastcall ObjectModeObeliskUse(GAME *ptGame, DWORD dwPlayerId, DWORD dwObjectId, DWORD dwItemId, WORD wCall);
void __fastcall ObjectModeTownPortalLink(GAME *ptGame, UNIT *hPlayer, DWORD dwPortalId, DWORD dwParam2);
BOOL __fastcall PlrEvalAddStatPoint(UNIT *hPlayer, int nStat);
void __fastcall PlrIntroClearIntroduced(GAME *ptGame, UNIT *hUnit, int nClass);
BOOL __fastcall PlrCanBeInterrupted(UNIT *hUnit, BOOL bCheckSkill, BOOL bCheckChance);
void __fastcall ClientMarkLongMove(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall ClientLongMovesFull(GAME *ptGame, UNIT *hUnit);

typedef void (__fastcall *PFNSENDMODE)(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
struct PLRMSGSENDMODE
{
 	PFNSENDMODE	pfnSendMode;
 	int			nClientMode;
 	int			nClientTargetMode;
};
typedef struct PLRMSGSENDMODE PLRMSGSENDMODE;

void __fastcall PlrModeSendSkill(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModeTarget(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModePath(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModeLife(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModeDeath(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
void __fastcall PlrMsgSendModeOther(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode);
static PLRMSGSENDMODE sgatSendModes[] =
{
	{ PlrMsgSendModeDeath, 8, 8 },
	{ PlrMsgSendModeOther, 7, 7 },
	{ PlrMsgSendModeTarget, 1, 0 },
	{ PlrMsgSendModeTarget, 23, 24 },
	{ PlrMsgSendModeLife, 6, 6 },
	{ PlrMsgSendModeOther, 7, 7 },
	{ PlrMsgSendModeTarget, 1, 0 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrMsgSendModeLife, 18, 18 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrMsgSendModeLife, 9, 9 },
	{ PlrModeSendSkill, 21, 22 },
	{ PlrMsgSendModePath, 20, 20 },
};

static int sganSentStats[] = { STATS_VELOCITYPERCENT, STATS_ATTACKRATE, STATS_LEVEL, -1 };

int __fastcall PlrMsgSkillAtXY(GAME *ptGame, UNIT *hPlayer, SKILL *ptSkill, int nX, int nY);
void * __fastcall PlrMsgSwapSkill(UNIT *hUnit, SKILL *ptSkill);
int __fastcall PlrMsgSkillAtUnit(GAME *ptGame, UNIT *hPlayer, SKILL *ptSkill, DWORD dwUnitType, DWORD dwUnitId, BOOL bFlag);
BOOL __fastcall PlrMsgOutOfRange(UNIT *hUnit, WORD wX, WORD wY, int nRange);
int __fastcall PlrMsgCheckAct(UNIT *hUnit, UNIT *hOther);
int __fastcall PlrMsgCheckUnit(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitType, DWORD dwUnitId, int nRange);
void __fastcall SUnitNpcReviveHireling(GAME *ptGame, UNIT *hPlayer, DWORD dwNpcId);
BOOL __fastcall ITEMSModeSwitchWeapons(GAME *ptGame, UNIT *hUnit, int *pnResult);
BOOL __fastcall SkillsItemUseSpell(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hTarget, DWORD dwX, DWORD dwY);
int __fastcall PlrMsgOnLeftSkillAtXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnLeftSkillAtUnitGo(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnLeftSkillAtUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnRightSkillAtXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnRightSkillAtUnitGo(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
int __fastcall PlrMsgOnRightSkillAtUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize);
static int __fastcall PlrMsgVaultStack(GAME *ptGame, UNIT *hPlayer, UNIT *hVault, UNIT *hCursor, UNIT *hItem, int nQuantity);
void __fastcall PlrMsgGuildTextEach(CLIENT *ptClient, void *pArg);

static inline BOOL PlrMsgCheckSize(int nSize, int nExpected)
{
	if (nSize != nExpected)
	{
#line 782
		PLRMSG_HACK("sent an invalid sized message", __LINE__);
		return FALSE;
	}
	return TRUE;
}

static inline BOOL PlrMsgHasLeftSkill(UNIT *hPlayer)
{
	if (!UnitGetLeftSkill(hPlayer))
	{
#line 921
		PLRMSG_HACK("tried to use invalid skill", __LINE__);
		return FALSE;
	}
	return TRUE;
}

static inline BOOL PlrMsgHasRightSkill(UNIT *hPlayer)
{
	if (!UnitGetRightSkill(hPlayer))
	{
#line 938
		PLRMSG_HACK("tried to use invalid skill", __LINE__);
		return FALSE;
	}
	return TRUE;
}

static inline int PlrMsgCheckUnitMsg(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize, DWORD *pdwUnitType, DWORD *pdwUnitId)
{
	PLRMSGUNIT *ptMsg;
	DWORD dwUnitType, dwUnitId;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGUNIT)))
		return 3;
	ptMsg = (PLRMSGUNIT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	nResult = PlrMsgCheckUnit(ptGame, hPlayer, dwUnitType, dwUnitId, PLRMSG_RANGE);
	if (nResult)
		return nResult;
	*pdwUnitType = dwUnitType;
	*pdwUnitId = dwUnitId;
	return 0;
}

void __fastcall PlrModeSendLife(UNIT *hUnit, CLIENT *ptClient)
{
	BYTE bLife;
	BYTE bField;
	WORD wY;

	bField = (BYTE)hUnit->dwHitClass;
	bLife = (BYTE)UnitCalcLifePercent(hUnit);

	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, 0, hUnit->dwId, 19, (WORD)UnitGetX(hUnit), ((WORD)UnitGetY(hUnit)), bField, bLife);
}

void __fastcall PlrModeSendPosition(UNIT *hUnit, CLIENT *ptClient, BOOL fArg)
{
	SCmdSendUnit(ptClient, S2C_UNIT_WARP, (BYTE)hUnit->eType, hUnit->dwId, (WORD)UnitGetX(hUnit), (WORD)UnitGetY(hUnit), (BYTE)fArg);
}

void __fastcall PlrModeSendSkill(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	SKILL *ptSkill;
	DWORD dwFlags;
	DWORD dwUnitId;
	UNIT *hTarget;
	DWORD dwSkillId;
	BYTE bLevel;
	WORD wY;

	ptSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	if (!ptSkill)
		return;
	dwFlags = SkillsGetNodeFlags(ptSkill);
	if (!(dwFlags & 4) && hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		return;
	dwUnitId = hUnit->dwId;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	dwSkillId = SkillsGetNodeType(ptSkill);
	bLevel = (BYTE)SkillsCalcNodeLevel(hUnit, ptSkill, 1);
	if (hTarget && ClientSeesUnit(hTarget, ptClient))
	{
		SCmdSendUnitAt(ptClient, 0, dwUnitId, (BYTE)hTarget->eType, hTarget->dwId, (WORD)dwSkillId, 0, bLevel, 0);
		return;
	}

	SCmdSendTargetPoint(ptClient, 0, dwUnitId, (WORD)PathGetTargetX(hUnit->ptPath), (WORD)PathGetTargetY(hUnit->ptPath), (WORD)dwSkillId, 0, bLevel, 0);
}

void __fastcall PlrMsgSendModeTarget(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	UNIT *hTarget;
	PATH *ptPath;

	if (hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		return;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && ClientSeesUnit(hTarget, ptClient))
	{
		SCmdSendUnitModeToUnit(ptClient, S2C_UNIT_MODE_POS3, UNIT_PLAYER, hUnit->dwId, (BYTE)sgatSendModes[nMode].nClientTargetMode, (BYTE)hTarget->eType, hTarget->dwId, (WORD)UnitGetX(hUnit), (WORD)UnitGetY(hUnit));
		return;
	}
	ptPath = hUnit->ptPath;
	SCmdSendUnitModeToPoint(ptClient, S2C_UNIT_MODE_POS2, UNIT_PLAYER, hUnit->dwId, (BYTE)sgatSendModes[nMode].nClientMode, (WORD)PathGetTargetX(ptPath), (WORD)PathGetTargetY(ptPath), 0, (WORD)UnitGetX(hUnit), (WORD)UnitGetY(hUnit));
}

void __fastcall PlrMsgSendModePath(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	BYTE bHitClass;
	PATH *ptPath;

	bHitClass = (BYTE)hUnit->dwHitClass;
	ptPath = hUnit->ptPath;
	SCmdSendUnitModeToPoint(ptClient, S2C_UNIT_MODE_POS2, UNIT_PLAYER, hUnit->dwId, (BYTE)sgatSendModes[nMode].nClientMode, (WORD)PathGetTargetX(ptPath), (WORD)PathGetTargetY(ptPath), bHitClass, (WORD)UnitGetX(hUnit), (WORD)UnitGetY(hUnit));
}

void __fastcall PlrMsgSendModeLife(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	BYTE bHitClass;
	BYTE bLife;
	int nSentMode;
	int nMaxLife;

	nSentMode = sgatSendModes[nMode].nClientMode;
	bHitClass = (BYTE)hUnit->dwHitClass;
	bLife = (BYTE)UnitCalcLifePercent(hUnit);
	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, UNIT_PLAYER, hUnit->dwId, (BYTE)nSentMode, (WORD)UnitGetX(hUnit), (WORD)UnitGetY(hUnit), bHitClass, bLife);
}

void __fastcall PlrMsgSendModeDeath(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	BYTE bHitClass;
	BYTE bLife;
	int nSentMode;
	int nMaxLife;

	nSentMode = sgatSendModes[nMode].nClientMode;
	bHitClass = (BYTE)hUnit->dwHitClass;
	bLife = (BYTE)UnitCalcLifePercent(hUnit);
	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, UNIT_PLAYER, hUnit->dwId, (BYTE)nSentMode, (WORD)UnitGetX(hUnit), (WORD)UnitGetY(hUnit), bHitClass, bLife);
	if (hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		PlrMsgStatChanged(hUnit, STATS_AF, StatsUnitGetValue(hUnit, STATS_AF), hUnit);
}

void __fastcall PlrMsgSendModeOther(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient, int nMode)
{
	BYTE bLife;
	int nClientMode;
	int nMaxLife;

	if (hUnit == ClientGetPlayerUnit(ptClient, FALSE))
		return;
	bLife = (BYTE)UnitCalcLifePercent(hUnit);
	nClientMode = sgatSendModes[nMode].nClientMode;
	SCmdSendUnitModeAt(ptClient, S2C_UNIT_MODE_POS, UNIT_PLAYER, hUnit->dwId, nClientMode, (WORD)UnitGetX(hUnit), (WORD)UnitGetY(hUnit), 0, bLife);
}

void __fastcall PlrMsgSendMode(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	int nMode;
	PFNSENDMODE pfnSendMode;

	nMode = (int)hUnit->dwMode;
	pfnSendMode = sgatSendModes[nMode].pfnSendMode;
	if (pfnSendMode)
	{
#line 296
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnSendMode), "pfnSendMode");
		pfnSendMode(ptGame, hUnit, ptClient, nMode);
	}
}

void __fastcall PlrMsgStatChanged(UNIT *hUnit, int nStat, int nValue, UNIT *hPlayer)
{
	CLIENT *hClient;

	hClient = SUnitGetClient(hPlayer);
#line 308
	D2ASSERT(hClient);
	if (hUnit == hPlayer)
		SCmdSendOwnStat(hClient, (WORD)nStat, (DWORD)nValue);
	else
		SCmdSendStat(hClient, 32, hUnit->dwId, (WORD)nStat, (DWORD)nValue);
}

extern BYTE PlrMsgManaPercent(UNIT *hUnit); __inline BYTE PlrMsgManaPercent(UNIT *hUnit)
{
	CHARSTATSTXT *ptPlayerInitStats;
	void *ptStatList;
	GAME *ptGame;
	int nMana, nMaxMana;
	int nFrames, nRegen, nRecovery;
	BYTE bMana;

	nMana = StatsUnitGetValue(hUnit, STATS_MANA);
	nMaxMana = StatsUnitCalcMaxMana(hUnit);
	ptStatList = (void *)StatsFindListByState(hUnit, STATE_6A);
	if (!ptStatList || !nMaxMana)
		return 0;
	ptPlayerInitStats = (CHARSTATSTXT *)DataTblsGetCharStats(hUnit->dwClassId);
#line 353
	D2ASSERT(ptPlayerInitStats);
	nFrames = ptPlayerInitStats->ManaRegen * 25;
	if (!nFrames)
		nFrames = 7500;
	if (nMaxMana / nFrames < 1)
		nRegen = 1;
	else
		nRegen = nMaxMana / nFrames;
	nRecovery = StatsUnitGetValue(hUnit, STATS_MANARECOVERY);
	if (hUnit->dwClassId == PLAYER_SORCERESS && StatsGetState(hUnit, STATE_46))
		nRecovery += SkillsCalcParamOneByLevel(SKILL_WARMTH, SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, 37, -1), 1));
	nRecovery = (nRecovery + 100) * nRegen / 100 + StatsUnitGetValue(hUnit, STATS_MANARECOVERYBONUS);
	ptGame = SUnitGetGame(hUnit);
	bMana = (BYTE)((((int)StatsGetListEndFrame(ptStatList) - ptGame->nFrame) * nRecovery + nMana) * 100 / nMaxMana);
	if (bMana > 100)
		return 100;
	return bMana;
}

static inline BYTE PlrMsgLifePercent(UNIT *hUnit)
{
	STATLIST *ptStatList;
	GAME *ptGame;
	int nLife, nMaxLife;
	int nFrames;
	BYTE bLife;

	nLife = StatsUnitGetValue(hUnit, STATS_HITPOINTS);
	nMaxLife = StatsUnitCalcMaxHp(hUnit) >> 8;
	ptStatList = (STATLIST *)StatsFindListByState(hUnit, STATE_64);
	if (!ptStatList || !nMaxLife)
		return 0;
	ptGame = SUnitGetGame(hUnit);
	nFrames = (int)StatsGetListEndFrame(ptStatList) - ptGame->nFrame;
	bLife = (BYTE)((((int)StatsListGetValueA(ptStatList, STATS_4A) * nFrames + nLife) >> 8) * 100 / nMaxLife);
	if (bLife > 100)
		return 100;
	return bLife;
}

BOOL __fastcall PlrMsgSendLifeMana(UNIT *hPlayer, UNIT *hClientUnit, BOOL fForce)
{
	CLIENT *hClient;
	PATH *ptPath;
	int nX, nY;
	BYTE bDeltaX, bDeltaY;
	int nLife, nMana, nStamina;
	DWORD dwGold, dwExperience;
	BYTE bMana, bLife;
	CLIENTSENTSTATS *ptSent;
	BOOL fSent;
	int nMaxLife, nDiff;

#line 394
	D2ASSERT(hClientUnit);
#line 395
	D2ASSERT(hPlayer);
	hClient = SUnitGetClient(hClientUnit);
#line 398
	D2ASSERT(hClient);
	ptSent = ClientGetSentStats(hClient);
	nLife = StatsUnitGetValue(hPlayer, STATS_HITPOINTS) >> 8;
	nMaxLife = StatsUnitCalcMaxHp(hPlayer) >> 8;
	nDiff = PlrMsgAbs(ptSent->wLife - (WORD)nLife);
	if (!fForce && (nDiff * 100 / (WORD)nMaxLife < 10 || (!(WORD)nLife && ptSent->wLife)))
		return FALSE;
	nX = UnitGetX(hPlayer);
	nY = UnitGetY(hPlayer);
	ptPath = hPlayer->ptPath;
	bDeltaX = 0;
	bDeltaY = 0;
	if (ptPath)
	{
		bDeltaX = (BYTE)nX - (BYTE)PathGetTargetX(ptPath);
		bDeltaY = (BYTE)nY - (BYTE)PathGetTargetY(ptPath);
	}
	nMana = StatsUnitGetValue(hPlayer, STATS_MANA) >> 8;
	nStamina = StatsUnitGetValue(hPlayer, STATS_STAMINA) >> 8;
	dwGold = StatsUnitGetValue(hPlayer, 14);
	dwExperience = StatsUnitGetValue(hPlayer, 13);
	bLife = PlrMsgLifePercent(hPlayer);
	bMana = PlrMsgManaPercent(hPlayer);
	fSent = FALSE;
	if (ptSent->bLifeRegen != bLife || ptSent->bManaRegen != bMana)
	{
		SCmdSendPlayerStatsPacked(hClient, (WORD)nLife, (WORD)nMana, (WORD)nStamina, bLife, bMana, (WORD)nX, (WORD)nY, bDeltaX, bDeltaY);
		fSent = TRUE;
	}
	else if (ptSent->wLife != (WORD)nLife || ptSent->wMana != (WORD)nMana)
	{
		SCmdSendLifeManaStamina(hClient, (WORD)nLife, (WORD)nMana, (WORD)nStamina, (WORD)nX, (WORD)nY, bDeltaX, bDeltaY);
		fSent = TRUE;
	}
	else if (ptSent->wStamina != (WORD)nStamina || (ptSent->nCount > 3 && (PlrMsgAbs(ptSent->wX - (WORD)nX) >= 2 || PlrMsgAbs(ptSent->wY - (WORD)nY) >= 2)))
	{
		SCmdSendStamina(hClient, (WORD)nStamina, (WORD)nX, (WORD)nY, bDeltaX, bDeltaY);
		fSent = TRUE;
	}
	if (fSent)
	{
		ptSent->wX = (WORD)nX;
		ptSent->wY = (WORD)nY;
		ptSent->wDeltaX = bDeltaX;
		ptSent->wDeltaY = bDeltaY;
		ptSent->nCount = 0;
	}
	else
		ptSent->nCount++;
	if (dwGold != ptSent->dwGold)
	{
		SCmdSendGold(hClient, dwGold, ptSent->dwGold);
		ptSent->dwGold = dwGold;
	}
	if (dwExperience != ptSent->dwExperience)
	{
		SCmdSendExperience(hClient, dwExperience, ptSent->dwExperience);
		ptSent->dwExperience = dwExperience;
	}
	ptSent->wLife = (WORD)nLife;
	ptSent->wMana = (WORD)nMana;
	ptSent->wStamina = (WORD)nStamina;
	ptSent->bLifeRegen = bLife;
	ptSent->bManaRegen = bMana;
	return TRUE;
}

void __fastcall PlrMsgSendStats(UNIT *hUnit, CLIENT *ptClient)
{
	UNIT *hPlayer;
	int i, nStat;

	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if (hPlayer == hUnit)
		return;
	for (i = 0; sganSentStats[i] != -1; i++)
	{
		nStat = sganSentStats[i];
		PlrMsgStatChanged(hUnit, nStat, StatsUnitGetBaseValue(hUnit, nStat), hPlayer);
	}
}

int __fastcall PlrMsgInteract(UNIT *hPlayer, DWORD dwUnitType, DWORD dwUnitId, BOOL bFlag, GAME *ptGame)
{
	UNIT *hUnit;
	MISSOBJECTSTXT *ptObjectData;
	MONSTATSTXT *ptMonStats;
	int nDistance;
	int nMode;
	DUNGEONROOM *hRoom;

	switch (dwUnitType)
	{
	case UNIT_OBJECT:
		hUnit = SUnitFind(ptGame, UNIT_OBJECT, dwUnitId);
		if (!hUnit)
			return 1;
		ptObjectData = (MISSOBJECTSTXT *)ObjTblsGetObject(hUnit->dwClassId);
#line 591
		D2ASSERT(ptObjectData);
		nDistance = (int)UnitCalcEdgeDistance(hPlayer, hUnit);
		if (nDistance > 50)
			return 1;
		if (nDistance <= ptObjectData->OperateRange && !UnitTestLineBlockedIgnoring(hPlayer, hUnit, 2052))
		{
			PathClearSteps(hPlayer->ptPath);
			ObjectModeOperateInRange(ptGame, hPlayer, UNIT_OBJECT, dwUnitId);
			return 0;
		}
		nMode = 3;
		hRoom = (DUNGEONROOM *)UnitGetPathRoom(hPlayer);
		if (hRoom && DungeonRoomIsTown(hRoom))
			nMode = 6;
		PlrModeStartID(ptGame, hPlayer, NULL, nMode, UNIT_OBJECT, dwUnitId, FALSE);
		UnitUtilSetTestCallback(hPlayer, (void *)(bFlag ? -2 : -1), UNIT_OBJECT, dwUnitId);
		return 0;
	case UNIT_ROOMTILE:
		hUnit = SUnitFind(ptGame, UNIT_ROOMTILE, dwUnitId);
		if (!hUnit)
		{
#line 618
			PLRMSG_HACK("operated an invalid warp", __LINE__);
			return 1;
		}
		nDistance = (int)UnitCalcEdgeDistance(hPlayer, hUnit);
		if (nDistance > 50)
			return 1;
		if (nDistance > 4)
		{
			nMode = 3;
			hRoom = (DUNGEONROOM *)UnitGetPathRoom(hPlayer);
			if (hRoom && DungeonRoomIsTown(hRoom))
				nMode = 6;
			PlrModeStartID(ptGame, hPlayer, NULL, nMode, UNIT_ROOMTILE, dwUnitId, FALSE);
			UnitUtilSetTestCallback(hPlayer, (void *)(bFlag ? -2 : -1), UNIT_ROOMTILE, dwUnitId);
			return 0;
		}
		SUnitWarp(ptGame, hPlayer, hUnit);
		return 0;
	case UNIT_ITEM:
		hUnit = SUnitFind(ptGame, UNIT_ITEM, dwUnitId);
		if (!hUnit)
			return 1;
		if (hUnit->dwMode != IMODE_ONGROUND)
			return 1;
		nDistance = (int)UnitCalcEdgeDistance(hPlayer, hUnit);
		if (nDistance > 50)
			return 1;
		if (nDistance <= 4 && !UnitTestLineBlockedIgnoring(hPlayer, hUnit, 2052))
		{ int nResult;
			if (bFlag)
			{
				ITEMSModePickupToCursor(ptGame, hPlayer, dwUnitId, &nResult);
				if (nResult)
#line 669
					PLRMSG_HACK("itemspickupground", __LINE__);
			}
			else
			{
				ITEMSModePickupToInventory(ptGame, hPlayer, dwUnitId, &nResult);
				if (nResult)
#line 675
					PLRMSG_HACK("itemsautopickupground", __LINE__);
			}
			if (nResult)
				return 3;
		}
		else
		{
			nMode = 3;
			hRoom = (DUNGEONROOM *)UnitGetPathRoom(hPlayer);
			if (hRoom && DungeonRoomIsTown(hRoom))
				nMode = 6;
			PlrModeStartID(ptGame, hPlayer, NULL, nMode, UNIT_ITEM, dwUnitId, FALSE);
			UnitUtilSetTestCallback(hPlayer, (void *)(bFlag ? -2 : -1), UNIT_ITEM, dwUnitId);
		}
		return 0;
	case UNIT_MONSTER:
		hUnit = SUnitFind(ptGame, UNIT_MONSTER, dwUnitId);
		if (!hUnit)
			return 1;
		nDistance = (int)UnitCalcEdgeDistance(hPlayer, hUnit);
		if (nDistance > 50)
			return 1;
		ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
		if (ptMonStats && ptMonStats->bInteract && ptMonStats->bIsNPC)
		{
			PathClearSteps(hUnit->ptPath);
			AiSetParam(hUnit, 1, 40);
			EventAdd(ptGame, hUnit, 2, ptGame->nFrame + 1);
		}
		if (nDistance > 6)
		{
			if (nDistance >= 9)
				break;
			nMode = 3;
			hRoom = (DUNGEONROOM *)UnitGetPathRoom(hPlayer);
			if (hRoom && DungeonRoomIsTown(hRoom))
				nMode = 6;
			PlrModeStartID(ptGame, hPlayer, NULL, nMode, UNIT_MONSTER, dwUnitId, FALSE);
			UnitUtilSetTestCallback(hPlayer, (void *)(bFlag ? -2 : -1), UNIT_MONSTER, dwUnitId);
		}
		else if (!PlayerIsBusy(hPlayer))
		{
			PathClearSteps(hPlayer->ptPath);
			MonsterAIAddThreat(ptGame, hPlayer, hUnit, ((MONSTERDATA *)hUnit->uTypeData)->pptThreats, 0);
		}
		return 0;
	case UNIT_PLAYER:
		hUnit = SUnitFind(ptGame, UNIT_PLAYER, dwUnitId);
		if (!hUnit)
			return 1;
		nDistance = (int)UnitCalcEdgeDistance(hPlayer, hUnit);
		if ((DWORD)nDistance > 50)
			return 1;
		if ((DWORD)nDistance > 8)
		{
			nMode = 3;
			hRoom = (DUNGEONROOM *)UnitGetPathRoom(hPlayer);
			if (hRoom && DungeonRoomIsTown(hRoom))
				nMode = 6;
			PlrModeStartID(ptGame, hPlayer, NULL, nMode, UNIT_PLAYER, dwUnitId, FALSE);
			UnitUtilSetTestCallback(hPlayer, (void *)(bFlag ? -2 : -1), UNIT_PLAYER, dwUnitId);
			return 0;
		}
		if (hUnit->dwMode == PMODE_DEAD && !PlrTradeIsTrading(ptGame, hPlayer) && !PlrTradeIsTrading(ptGame, hUnit))
		{
			PlrModePickupCorpse(ptGame, hPlayer, hUnit);
			return 0;
		}
		PlrSaveRequestTrade(ptGame, hPlayer, hUnit);
		break;
	default:
		return 1;
	}
	return 0;
}

int __fastcall PlrMsgOnWalkToXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGXY *ptMsg;
	WORD wX, wY;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGXY)))
		return 3;
	ptMsg = (PLRMSGXY *)pMsg;
	wX = ptMsg->wX;
	wY = ptMsg->wY;
	if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_RANGE))
		return 1;
	PlrModeStartXY(ptGame, hPlayer, NULL, 2, wX, wY, FALSE);
	return 0;
}

int __fastcall PlrMsgOnWalkToUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	PlrModeStartID(ptGame, hPlayer, NULL, 2, dwUnitType, dwUnitId, FALSE);
	return 0;
}

int __fastcall PlrMsgOnRunToXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGXY *ptMsg;
	WORD wX, wY;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGXY)))
		return 3;
	ptMsg = (PLRMSGXY *)pMsg;
	wX = ptMsg->wX;
	wY = ptMsg->wY;
	if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_RANGE))
		return 1;
	PlrModeStartXY(ptGame, hPlayer, NULL, 3, wX, wY, FALSE);
	return 0;
}

int __fastcall PlrMsgOnRunToUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	PlrModeStartID(ptGame, hPlayer, NULL, 3, dwUnitType, dwUnitId, FALSE);
	return 0;
}

int __fastcall PlrMsgOnLeftSkillAtXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGXY *ptMsg;
	WORD wX, wY;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGXY)))
		return 3;
	ptMsg = (PLRMSGXY *)pMsg;
	wX = ptMsg->wX;
	wY = ptMsg->wY;
	if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_RANGE))
		return 1;
	if (PlrMsgHasLeftSkill(hPlayer))
	{
		PlrMsgSkillAtXY(ptGame, hPlayer, (SKILL *)UnitGetLeftSkill(hPlayer), wX, wY);
		return 0;
	}
	return 3;
}

int __fastcall PlrMsgSkillAtXY(GAME *ptGame, UNIT *hPlayer, SKILL *ptSkill, int nX, int nY)
{
	GAMEPLAYERMSG tMsg;
	SKILLSTXT *ptSkillsTxt;
	int nCost;
	int nMode;
	int i;

	if (hPlayer->dwMode == PMODE_DEATH || hPlayer->dwMode == PMODE_DEAD)
		return 2;
	if (UnitIsBarbarian(hPlayer))
		ptSkill = (SKILL *)PlrMsgSwapSkill(hPlayer, ptSkill);
	nCost = SkillsTestUsable(hPlayer, ptSkill);
	ptSkillsTxt = (SKILLSTXT *)SkillsGetNodeTypeRecord((SKILL *)ptSkill);
	if (nCost > 0 && (nCost <= 2 || nCost == 4) && ptSkillsTxt->AttackNoMana)
	{
		ptSkill = (SKILL *)SkillsFindByKey(hPlayer, 0, -1);
		nCost = SkillsTestUsable(hPlayer, (SKILL *)ptSkill);
	}
	nMode = (int)SkillsGetNodeModeIfAny(hPlayer, ptSkill);
	if (!nMode)
		return 2;
	if (nCost)
	{
		if (nCost == 1)
		{
			memset(&tMsg, 0, sizeof(tMsg));
			tMsg.bCmd = S2C_ROSTER_EVENT;
			tMsg.bColor = (BYTE)nCost;
			tMsg.dwArg = 0;
			tMsg.bEvent = 14;
			SCmdSendSystemMsg(SUnitGetClient(hPlayer), (SCMDSYSTEMMSG *)&tMsg);
		}
		return 2;
	}
	PlrModeStartXY(ptGame, hPlayer, ptSkill, nMode, nX, nY, FALSE);
	return 0;
}

void * __fastcall PlrMsgSwapSkill(UNIT *hUnit, SKILL *ptSkill)
{
	void *hSwapSkill;
	INVENTORY *ptInventory;
	UNIT *hRight, *hLeft;

	hSwapSkill = ptSkill;
	if (!SkillsGetNodeType(ptSkill))
	{
		ptInventory = hUnit->ptInventory;
		hRight = (UNIT *)INVENTORYGetLocSlot(ptInventory, 4);
		if (hRight && (!ITEMSTestEffectsActive(hRight) || ITEMSGetType(hRight) == 38))
			hRight = NULL;
		hLeft = (UNIT *)INVENTORYGetLocSlot(ptInventory, 5);
		if (hLeft && (!ITEMSTestEffectsActive(hLeft) || ITEMSGetType(hLeft) == 38))
			hLeft = NULL;
		if (hRight && hLeft && ITEMSIsA(hRight, 45) && ITEMSIsA(hLeft, 45))
		{
			if (!SkillsGetNodeScratchF((SKILL *)ptSkill))
			{
				hSwapSkill = (void *)SkillsFindByKey(hUnit, 5, -1);
#line 1541
				D2ASSERT(hSwapSkill);
				SkillsSetNodeScratchF((SKILL *)ptSkill, 5);
			}
			else
				SkillsSetNodeScratchF((SKILL *)ptSkill, 0);
		}
	}
	return hSwapSkill;
}

int __fastcall PlrMsgOnLeftSkillAtUnitGo(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	if (!PlrMsgHasLeftSkill(hPlayer))
		return 3;
	PlrMsgSkillAtUnit(ptGame, hPlayer, (SKILL *)UnitGetLeftSkill(hPlayer), dwUnitType, dwUnitId, TRUE);
	return 0;
}

int __fastcall PlrMsgSkillAtUnit(GAME *ptGame, UNIT *hPlayer, SKILL *ptSkill, DWORD dwUnitType, DWORD dwUnitId, BOOL bFlag)
{
	SKILLSTXT *ptSkillsTxt;
	UNIT *hUnit;
	int nCost;
	int nMode;
	int nSkillId;
	DUNGEONROOM *hRoom;
	BOOL bStarted;

	if (UnitIsBarbarian(hPlayer))
		ptSkill = (SKILL *)PlrMsgSwapSkill(hPlayer, ptSkill);
	nCost = SkillsTestUsable(hPlayer, ptSkill);
	ptSkillsTxt = (SKILLSTXT *)SkillsGetNodeTypeRecord((SKILL *)ptSkill);
	if (nCost > 0 && (nCost <= 2 || nCost == 4) && ptSkillsTxt->AttackNoMana)
	{
		ptSkill = (SKILL *)SkillsFindByKey(hPlayer, 0, -1);
		nCost = SkillsTestUsable(hPlayer, (SKILL *)ptSkill);
	}
	if (nCost)
		return 2;
	nMode = (int)SkillsGetNodeModeIfAny(hPlayer, ptSkill);
	if (!nMode)
		return 2;
	if (SkillsGetNodeType((SKILL *)ptSkill) != 43)
		if (SkillsGetNodeType((SKILL *)ptSkill) != 90 && ((int)dwUnitType < UNIT_PLAYER || ((int)dwUnitType > UNIT_MONSTER && dwUnitType != UNIT_MISSILE)))
			return 2;
	bStarted = FALSE;
	if (bFlag)
	{
		hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
		if (hUnit)
		{
			switch (SkillsGetNodeRangeForUnit(hPlayer, (SKILL *)ptSkill))
			{
			case 1:
				if (UnitTestPositionClear(hPlayer, hUnit, UnitGetThreeIfInModeGroup(hUnit)))
					break;
			case 4:
				nSkillId = (int)SkillsGetNodeType((SKILL *)ptSkill);
				nMode = 3;
				hRoom = (DUNGEONROOM *)UnitGetPathRoom(hPlayer);
				if (hRoom && DungeonRoomIsTown(hRoom))
					nMode = 6;
				PlrModeStartID(ptGame, hPlayer, NULL, nMode, dwUnitType, dwUnitId, FALSE);
				UnitUtilSetTestCallback(hPlayer, (void *)nSkillId, dwUnitType, dwUnitId);
				bStarted = TRUE;
			}
		}
	}
	if (!bStarted)
		PlrModeStartID(ptGame, hPlayer, ptSkill, nMode, dwUnitType, dwUnitId, FALSE);
	return 0;
}

int __fastcall PlrMsgOnLeftSkillAtUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	if (!PlrMsgHasLeftSkill(hPlayer))
		return 3;
	PlrMsgSkillAtUnit(ptGame, hPlayer, (SKILL *)UnitGetLeftSkill(hPlayer), dwUnitType, dwUnitId, FALSE);
	return 0;
}

int __fastcall PlrMsgOnLeftSkillAtXYAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGXY *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGXY)))
		return 3;
	ptMsg = (PLRMSGXY *)pMsg;
	if (PlrMsgOutOfRange(hPlayer, ptMsg->wX, ptMsg->wY, PLRMSG_RANGE))
		return 1;
	if (PlrMsgHasLeftSkill(hPlayer))
	{
		PlrMsgOnLeftSkillAtXY(ptGame, hPlayer, pMsg, nSize);
		return 0;
	}
	return 3;
}

int __fastcall PlrMsgOnLeftSkillAtUnitGoAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	if (!PlrMsgHasLeftSkill(hPlayer))
		return 3;
	else
	{
		PlrMsgOnLeftSkillAtUnitGo(ptGame, hPlayer, pMsg, nSize);
		return 0;
	}
}

BOOL __fastcall PlrMsgOutOfRange(UNIT *hUnit, WORD wX, WORD wY, int nRange)
{
	int nX, nY;

	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	if (ABS(nX - wX) > nRange || ABS(nY - wY) > nRange)
		return TRUE;
	return FALSE;
}

int __fastcall PlrMsgCheckAct(UNIT *hUnit, UNIT *hOther)
{
	GAMEROOM *hRoom;
	int nLevelId;
	BYTE bAct;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	bAct = DrlgGetActNum(nLevelId);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hOther);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	if (bAct != DrlgGetActNum(nLevelId))
		return 2;
	return 0;
}

int __fastcall PlrMsgCheckUnit(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitType, DWORD dwUnitId, int nRange)
{
	UNIT *hUnit;
	int nX, nY;
	int nResult;

	hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
	if (!hUnit)
		nResult = 1;
	else if (dwUnitType == UNIT_ITEM ? ITEMSIsInInventory(hPlayer, hUnit, NULL) : FALSE)
		return 0;
	else
	{
		nResult = PlrMsgCheckAct(hPlayer, hUnit);
		if (nResult)
			return nResult;
		nX = UnitGetX(hUnit);
		nY = UnitGetY(hUnit);
		nResult = PlrMsgOutOfRange(hPlayer, (WORD)nX, (WORD)nY, nRange);
		return nResult;
	}
	return nResult;
}

int __fastcall PlrMsgOnLeftSkillAtUnitAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	if (!PlrMsgHasLeftSkill(hPlayer))
		return 3;
	else
	{
		PlrMsgOnLeftSkillAtUnit(ptGame, hPlayer, pMsg, nSize);
		return 0;
	}
}

int __fastcall PlrMsgOnEmpty(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	return 0;
}

int __fastcall PlrMsgOnRightSkillAtXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGXY *ptMsg;
	WORD wX, wY;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGXY)))
		return 3;
	ptMsg = (PLRMSGXY *)pMsg;
	wX = ptMsg->wX;
	wY = ptMsg->wY;
	if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_RANGE))
		return 1;
	if (PlrMsgHasRightSkill(hPlayer))
	{
		PlrMsgSkillAtXY(ptGame, hPlayer, (SKILL *)UnitGetRightSkill(hPlayer), wX, wY);
		return 0;
	}
	return 3;
}

int __fastcall PlrMsgOnRightSkillAtUnitGo(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	if (!PlrMsgHasRightSkill(hPlayer))
		return 3;
	PlrMsgSkillAtUnit(ptGame, hPlayer, (SKILL *)UnitGetRightSkill(hPlayer), dwUnitType, dwUnitId, TRUE);
	return 0;
}

int __fastcall PlrMsgOnRightSkillAtUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	if (!PlrMsgHasRightSkill(hPlayer))
		return 3;
	PlrMsgSkillAtUnit(ptGame, hPlayer, (SKILL *)UnitGetRightSkill(hPlayer), dwUnitType, dwUnitId, FALSE);
	return 0;
}

int __fastcall PlrMsgOnRightSkillAtXYAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGXY *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGXY)))
		return 3;
	ptMsg = (PLRMSGXY *)pMsg;
	if (PlrMsgOutOfRange(hPlayer, ptMsg->wX, ptMsg->wY, PLRMSG_RANGE))
		return 1;
	if (PlrMsgHasRightSkill(hPlayer))
	{
		PlrMsgOnRightSkillAtXY(ptGame, hPlayer, pMsg, nSize);
		return 0;
	}
	return 3;
}

int __fastcall PlrMsgOnRightSkillAtUnitGoAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	if (!PlrMsgHasRightSkill(hPlayer))
		return 3;
	else
	{
		PlrMsgOnRightSkillAtUnitGo(ptGame, hPlayer, pMsg, nSize);
		return 0;
	}
}

int __fastcall PlrMsgOnRightSkillAtUnitAgain(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwUnitType = 0, dwUnitId = 0;
	int nResult;

	nResult = PlrMsgCheckUnitMsg(ptGame, hPlayer, pMsg, nSize, &dwUnitType, &dwUnitId);
	if (nResult)
		return nResult;
	if (!PlrMsgHasRightSkill(hPlayer))
		return 3;
	else
	{
		PlrMsgOnRightSkillAtUnit(ptGame, hPlayer, pMsg, nSize);
		return 0;
	}
}

int __fastcall PlrMsgOnClearStateBit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	StatsUnitSetActiveStateBit(hPlayer, 12, 0);
	return 0;
}

int __fastcall PlrMsgOnUnitText(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGCHAT *ptMsg;
	BYTE *ptNode;
	int nFrame;
	int nLength;
	char szText[256];
	char szName[16];

	if ((DWORD)nSize < 4 || nSize > sizeof(PLRMSGCHAT))
		return 3;
	ptMsg = (PLRMSGCHAT *)pMsg;
	SStrCopy(szText, (char *)pMsg + 3, sizeof(szText));
	nLength = (int)SStrLen((char *)pMsg + 3);
	if (nLength >= 256)
	{
#line 2004
		PLRMSG_HACK("tried to send invalid chat message", __LINE__);
		return 2;
	}
	SStrCopy(szName, (char *)pMsg + nLength + 4, sizeof(szName));
	if (hPlayer->ptChatNode)
		ChatNodeFree(ptGame->pMemPool, hPlayer->ptChatNode);
	ptNode = (BYTE *)ChatNodeNew(ptGame->pMemPool, szText, ptGame->nFrame);
	if (ptNode)
	{
		WaypointSetChatNodeMessageByte(ptNode, ptMsg->field_02);
		hPlayer->ptChatNode = (CHATNODE *)ptNode;
		UnitRoomAddToChangedList(hPlayer);
		hPlayer->dwFlags0 |= 256;
		nFrame = (int)PathGetRawY((CHATNODE *)ptNode);
		if (ptGame->nFrame + 1 > nFrame)
			nFrame = ptGame->nFrame + 1;
		EventAdd(ptGame, hPlayer, 6, nFrame);
	}
	return 0;
}

static BOOL PlrMsgInteractsWithOther(GAME *ptGame, UNIT *hUnit, UNIT *hListener)
{
	DWORD dwType, dwUnitId;
	UNIT *hOther;

	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId) && dwType == UNIT_PLAYER)
	{
		hOther = SUnitFind(ptGame, UNIT_PLAYER, dwUnitId);
		if (hOther && hOther != hListener)
			return TRUE;
	}
	return FALSE;
}

void __fastcall PlrMsgChatEach(CLIENT *ptClient, void *pArg)
{
	PLRMSGWHISPER *ptWhisper;
	SCMDCHATDATA *pChatData;
	GAME *ptGame;
	UNIT *hSpeaker, *hPlayer;

	ptWhisper = (PLRMSGWHISPER *)pArg;
	ptGame = ClientGetGame(ptClient);
	pChatData = ptWhisper->pChatData;
	if (ptWhisper->dwSpeakerId != (DWORD)-1)
	{
		hSpeaker = SUnitFind(ptGame, UNIT_PLAYER, ptWhisper->dwSpeakerId);
		hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		if (hSpeaker && hPlayer && hSpeaker != hPlayer)
		{
			if (PlayerListTestFlag(hPlayer, hSpeaker, 4) || PlayerListTestFlag(hSpeaker, hPlayer, 2))
				return;
			if (PlrMsgInteractsWithOther(ptGame, hSpeaker, hPlayer) || PlrMsgInteractsWithOther(ptGame, hPlayer, hSpeaker))
				return;
		}
	}
	SCmdSendChat(ptClient, pChatData);
}

void __fastcall PlrMsgWhisperEach(CLIENT *ptClient, void *pArg)
{
	PLRMSGWHISPER *ptWhisper;
	SCMDCHATDATA *pChatData;
	GAME *ptGame;
	UNIT *hSpeaker, *hPlayer;
	char *pszName;

	ptWhisper = (PLRMSGWHISPER *)pArg;
	ptGame = ClientGetGame(ptClient);
	pChatData = ptWhisper->pChatData;
	pszName = ClientGetName(ptClient);
	if (SStrCmpI(pszName, ptWhisper->ptMsg->szName, 2147483647))
		return;
	if (ptWhisper->dwSpeakerId != (DWORD)-1)
	{
		hSpeaker = SUnitFind(ptGame, UNIT_PLAYER, ptWhisper->dwSpeakerId);
		hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
		if (hSpeaker && hPlayer)
		{
			if (PlayerListTestFlag(hPlayer, hSpeaker, 4))
			{
				sgbWhisperRefused = TRUE;
				return;
			}
			if (PlayerListTestFlag(hSpeaker, hPlayer, 2))
			{
				sgbWhisperRefused = TRUE;
				return;
			}
		}
	}
	sgbWhisperSent = TRUE;
	SCmdSendChat(ptClient, pChatData);
}

void __fastcall PlrMsgSendChatEach(CLIENT *ptClient, void *pArg)
{
	SCmdSendChat(ptClient, (SCMDCHATDATA *)pArg);
}

static void PlrMsgWhisperNotice(UNIT *hPlayer, char *szName, BYTE bEvent)
{
	GAMEPLAYERMSG tSystemMsg;

	tSystemMsg.bCmd = S2C_ROSTER_EVENT;
	tSystemMsg.bColor = 0;
	tSystemMsg.dwArg = 0;
	SStrCopy(tSystemMsg.szName, szName, 2147483647);
	tSystemMsg.szName[15] = 0;
	tSystemMsg.bEvent = bEvent;
	SCmdSendSystemMsg(SUnitGetClient(hPlayer), (SCMDSYSTEMMSG *)&tSystemMsg);
}

int __fastcall PlrMsgOnChat(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGCHAT tMsg;
	SCMDCHATDATA tChatData;
	SCMDCHATDATA tEcho;
	PLRMSGWHISPER tWhisper;
	char *pszName;
	char *pszText;
	int nLength;
	BOOL bWhisper;
	PFNCLIENTCALLBACK pfnEach;

	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.bCmd = ((PLRMSGCHAT *)pMsg)->bCmd;
	tMsg.bKind = ((PLRMSGCHAT *)pMsg)->bKind;
	tMsg.field_02 = ((PLRMSGCHAT *)pMsg)->field_02;
	pszText = (char *)pMsg + 3;
	SStrCopy(tMsg.szText, pszText, sizeof(tMsg.szText));
	nLength = (int)SStrLen(pszText);
	if (nLength >= 256 || nLength + 4 >= nSize)
	{
#line 2167
		PLRMSG_HACK("tried to send invalid chat message", __LINE__);
		return 2;
	}
	pszText += nLength + 1;
	SStrCopy(tMsg.szName, pszText, sizeof(tMsg.szName));
	SStrLen(pszText);
	pszName = ClientGetName(SUnitGetClient(hPlayer));
	if (SStrLen(pszName) > 0)
		SStrCopy(tChatData.szName, pszName, 2147483647);
	else
		tChatData.szName[0] = 0;
	nLength = (int)SStrLen(tMsg.szName);
	if (nLength > 0 && nLength < 16)
		bWhisper = TRUE;
	else
		bWhisper = FALSE;
	tChatData.bLevel = (BYTE)StatsUnitGetValue(hPlayer, STATS_LEVEL);
	tMsg.szName[15] = 0;
	if (tMsg.szText[255])
	{
#line 2224
		PLRMSG_HACK("tried to send an invalid chat message", __LINE__);
		return 2;
	}
	memcpy(tChatData.bCustomText, tMsg.szText, sizeof(tChatData.bCustomText));
	tChatData.field_02 = tMsg.field_02;
	tChatData.bColor = 0;
	tChatData.bCmd = S2C_CHAT_MESSAGE;
	tChatData.dwId = 0;
	tChatData.bType = 2;
	if (bWhisper)
	{
		tChatData.bKind = 2;
		pfnEach = PlrMsgWhisperEach;
	}
	else
	{
		tChatData.bKind = 1;
		pfnEach = PlrMsgChatEach;
	}
	sgbWhisperSent = FALSE;
	sgbWhisperRefused = FALSE;
	tWhisper.pChatData = &tChatData;
	tWhisper.ptMsg = &tMsg;
	if (hPlayer && hPlayer->eType == UNIT_PLAYER)
		tWhisper.dwSpeakerId = hPlayer->dwId;
	else
		tWhisper.dwSpeakerId = (DWORD)-1;
	GameForEachClient(ptGame, pfnEach, &tWhisper);
	if (tChatData.bKind == 2)
	{
		if (sgbWhisperRefused)
			PlrMsgWhisperNotice(hPlayer, tMsg.szName, 13);
		else if (!sgbWhisperSent)
			PlrMsgWhisperNotice(hPlayer, tMsg.szName, 4);
		else
		{
			tEcho.bCmd = S2C_CHAT_MESSAGE;
			tEcho.bKind = 6;
			tEcho.dwId = 0;
			tEcho.bType = 2;
			tEcho.bColor = 0;
			SStrCopy(tEcho.szName, tMsg.szName, 2147483647);
			tEcho.szName[15] = 0;
			tEcho.field_02 = 0;
			memcpy(tEcho.bCustomText, tMsg.szText, sizeof(tEcho.bCustomText));
			SCmdSendChat(SUnitGetClient(hPlayer), &tEcho);
		}
	}
	return 0;
}

void __fastcall PlrMsgSendChatAll(GAME *ptGame, const char *szText, BYTE bColor)
{
	SCMDCHATDATA tChatData;

	tChatData.dwId = 0;
	tChatData.szName[0] = 0;
	tChatData.bCmd = S2C_CHAT_MESSAGE;
	tChatData.bKind = 1;
	tChatData.bType = 2;
	tChatData.bColor = bColor;
	tChatData.field_02 = 0;
	memcpy(tChatData.bCustomText, szText, sizeof(tChatData.bCustomText));
	GameForEachClient(ptGame, PlrMsgSendChatEach, &tChatData);
}

void __fastcall PlrMsgSendTextAll(GAME *ptGame, char *szText, BYTE bColor)
{
	SCMDCHATDATA tChatData;

	tChatData.bColor = bColor;
	tChatData.bCmd = S2C_CHAT_MESSAGE;
	tChatData.bKind = 4;
	tChatData.dwId = 0;
	tChatData.bType = 0;
	memcpy(tChatData.bCustomText, szText, sizeof(tChatData.bCustomText));
	tChatData.field_02 = 0;
	GameForEachClient(ptGame, PlrMsgSendChatEach, &tChatData);
}

void __fastcall PlrMsgSendSystemMsgEach(CLIENT *ptClient, void *pArg)
{
	SCmdSendSystemMsg(ptClient, (SCMDSYSTEMMSG *)pArg);
}

void __fastcall PlrMsgSendSystemMsgAll(GAME *ptGame, GAMEPLAYERMSG *ptMsg)
{
	int i;
	char *pszName;

	pszName = ptMsg->szName;
	for (i = 0; i < 16; i++)
	{
		if (!pszName[i])
			break;
	}
	if (i < 16)
		GameForEachClient(ptGame, PlrMsgSendSystemMsgEach, ptMsg);
}

int __fastcall PlrMsgOnInteract(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGUNIT *ptMsg;
	DWORD dwUnitType = 0, dwUnitId = 0;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGUNIT)))
		return 3;
	ptMsg = (PLRMSGUNIT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	return PlrMsgInteract(hPlayer, dwUnitType, dwUnitId, FALSE, ptGame);
}

int __fastcall PlrMsgOnInteractWithFlag(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGINTERACT *ptMsg;
	DWORD dwUnitType, dwUnitId, dwFlag;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGINTERACT)))
		return 3;
	ptMsg = (PLRMSGINTERACT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	dwFlag = ptMsg->dwFlag;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	if (hPlayer->dwId == dwUnitId && dwUnitType == UNIT_PLAYER)
	{
#line 2408
		PLRMSG_HACK("operate on self", __LINE__);
		return 3;
	}
	return PlrMsgInteract(hPlayer, dwUnitType, dwUnitId, dwFlag, ptGame);
}

extern BOOL PlrMsgIsCursorItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId); __inline BOOL PlrMsgIsCursorItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

#line 965
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->dwMode != IMODE_ONCURSOR || (UNIT *)INVENTORYGetCursorItem(hPlayer->ptInventory) != hItem)
		return FALSE;
	return TRUE;
}

int __fastcall PlrMsgOnDropCursorItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
		return 3;
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (PlayerIsBusy(hPlayer) && PlrTradeIsTrading(ptGame, hPlayer))
	{
		ErrorManagerLog("Player %s should be banned\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	ITEMSModeDropCursorItem(ptGame, hPlayer, dwItemId);
	return 0;
}

int __fastcall sInsertItemGrid(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMGRID *ptMsg;
	DWORD dwItemId, dwPage;
	int nX, nY;
	DUNGEONROOM *hRoom;
	UNIT *hItem;
	char *pszItemName;
	PLRINFO *ptInfo;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMGRID)))
	{
		ErrorManagerLog("svalidatemessage failed for sInsertItemGrid()\n");
		return 3;
	}
	ptMsg = (PLRMSGITEMGRID *)pMsg;
	nX = (int)ptMsg->dwX;
	nY = (int)ptMsg->dwY;
	dwItemId = ptMsg->dwItemId;
	dwPage = ptMsg->dwPage;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (hPlayer->eType == UNIT_PLAYER)
	{
		if (!PlayerIsBusy(hPlayer) && dwPage)
		{
#line 2469
			ErrorManagerLog(" tell jon and steve about error at line %d of file %s\n", __LINE__, D2_THIS_FILE);
			return 2;
		}
		if (dwPage == 4)
		{
			hRoom = (DUNGEONROOM *)UnitGetPathRoom(hPlayer);
			if (!hRoom || !DungeonRoomIsTown(hRoom))
			{

				ErrorManagerLog(" Player %s insert itemgrid error #1\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 2478
				PLRMSG_HACK("insert item in bank from outside town", __LINE__);
				return 3;
			}
		}
		else if (dwPage != 3 && dwPage != 2 && dwPage != 0)
			return 2;
	}
	else if (dwPage >= 5)
		return 2;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (hItem) {
		ITEMSDataSetPage(hItem, dwPage);
		if (!ITEMSModePlaceCursorItem(ptGame, hPlayer, dwItemId, nX, nY, FALSE, TRUE, NULL))
		{
			pszItemName = ((GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->szName;

			ErrorManagerLog("Player insert itemgrid error #2 for player %s and item %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName, pszItemName);
#line 2511
			PLRMSG_HACK("itemsinsertinventorygrid", __LINE__);
			return 3;
		}
		return 0;

	}
	return 2;
}

static inline BOOL PlrMsgIsStoredItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

#line 988
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->dwMode != IMODE_STORED || !INVENTORYTestHasItem(hPlayer->ptInventory, hItem))
		return FALSE;
	return TRUE;
}

int __fastcall sRemoveItemGrid(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	GAMEPLAYERMSG tMsg;
	int i;
	int nResult;
	UNIT *hItem;
	PLRINFO *ptInfo;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
	{
		ErrorManagerLog("svalidatemessage failed for sRemoveItemGrid()\n");
		return 3;
	}
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (INVENTORYGetCursorItem(hPlayer->ptInventory))
	{
		memset(&tMsg, 0, sizeof(tMsg));
		tMsg.bCmd = S2C_ROSTER_EVENT;
		tMsg.bColor = 1;
		tMsg.dwArg = 0;
		tMsg.bEvent = 14;
		SCmdSendSystemMsg(SUnitGetClient(hPlayer), (SCMDSYSTEMMSG *)&tMsg);
		return 2;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
		return 2;
	if (ITEMSDataGetPage(hItem) == 1)
	{
		ErrorManagerLog("Tried to remove item from page 1\n");
		return 3;
	}
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)hItem))
		return 0;
	nResult = 0;
	if (!ITEMSModeTakeToCursor(ptGame, hPlayer, dwItemId, &nResult, 1, FALSE, NULL, FALSE) && nResult)
	{
		ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
		ErrorManagerLog(" Player sremoveitemgrid error #2\n of item %s from player %s", ((GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->szName, ptInfo->szName);
#line 2583
		PLRMSG_HACK("itemsremoveinventorygrid", __LINE__);
		return 3;
	}
	return 0;
}

static inline BOOL PlrMsgIsBodyLoc(int nBodyLoc)
{
	if (nBodyLoc <= 0 || nBodyLoc >= NUM_BODYLOCS)
	{
#line 1056
		PLRMSG_HACK("tried to do something with an invalid body location", __LINE__);
		return FALSE;
	}
	return TRUE;
}

int __fastcall sinsertitembody(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMBODY *ptMsg;
	DWORD dwItemId;
	BYTE bBodyLoc;
	int nResult;
	UNIT *hItem;
	PLRINFO *ptInfo;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMBODY)))
		return 3;
	ptMsg = (PLRMSGITEMBODY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	bBodyLoc = ptMsg->bBodyLoc;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsBodyLoc(bBodyLoc))
		return 2;
	nResult = 0;
	if (!ITEMSModeEquipCursorItem(ptGame, hPlayer, dwItemId, bBodyLoc, FALSE, &nResult) && nResult)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		if (hItem)
		{
			ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
			ErrorManagerLog("sinsertitembody cheat detected for item %s player %s\n", ((GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->szName, ptInfo->szName);
		}
		else
			ErrorManagerLog("sinsertitembody cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 2625
		PLRMSG_HACK("itemsinsertbody", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall sInsertItemBodyRmvOpp(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMBODY *ptMsg;
	DWORD dwItemId;
	BYTE bBodyLoc;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMBODY)))
		return 3;
	ptMsg = (PLRMSGITEMBODY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	bBodyLoc = ptMsg->bBodyLoc;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsBodyLoc(bBodyLoc))
		return 2;
	nResult = 0;
	if (!ITEMSModeSwapHands(ptGame, hPlayer, dwItemId, bBodyLoc, FALSE, &nResult) && nResult)
	{
		ErrorManagerLog("Player sInsertItemBodyRmvOpp error #1 for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 2658
		PLRMSG_HACK("itemsinsertbodyrmvopp", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnRemoveItemBodyLoc(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nBodyLoc;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGBODYLOC)))
		return 3;
	nBodyLoc = ((PLRMSGBODYLOC *)pMsg)->wBodyLoc;
	if (!PlrMsgIsBodyLoc(nBodyLoc))
		return 2;
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)(UNIT *)INVENTORYGetLocSlot(hPlayer->ptInventory, nBodyLoc)))
		return 0;
	if (nBodyLoc == 8 && !PlrTradeIsFree(ptGame, hPlayer))
		return 0;
	nResult = 0;
	if (!ITEMSModeUnequipToCursor(ptGame, hPlayer, nBodyLoc, FALSE, &nResult) && nResult)
	{
#line 2733
		PLRMSG_HACK("removeitemsbody", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall sSwapItemBody(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMBODY *ptMsg;
	DWORD dwItemId;
	BYTE bBodyLoc;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMBODY)))
		return 3;
	ptMsg = (PLRMSGITEMBODY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	bBodyLoc = ptMsg->bBodyLoc;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsBodyLoc(bBodyLoc))
		return 2;
	if (!INVENTORYGetLocSlot(hPlayer->ptInventory, bBodyLoc))
		return 1;
	if (bBodyLoc == 8 && !PlrTradeIsFree(ptGame, hPlayer))
		return 0;
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)(UNIT *)INVENTORYGetLocSlot(hPlayer->ptInventory, bBodyLoc)))
		return 0;
	nResult = 0;
	if (!ITEMSModeSwapBodyItem(ptGame, hPlayer, dwItemId, bBodyLoc, FALSE, &nResult) && nResult)
	{
		ErrorManagerLog("sSwapItemBody Cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 2780
		PLRMSG_HACK("itemsswapbody", __LINE__);
		return 3;
	}
	return 0;
}

static inline BOOL PlrMsgIsArm(int nBodyLoc)
{
	if (nBodyLoc != BODYLOC_RARM && nBodyLoc != BODYLOC_LARM)
	{
#line 1085
		PLRMSG_HACK("tried to do a double manipulation on a part that wasn't an arm", __LINE__);
		return FALSE;
	}
	return TRUE;
}

int __fastcall sDoubleSwapItemBody(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMBODY *ptMsg;
	DWORD dwItemId;
	BYTE bBodyLoc;
	int nResult;
	int nStatus;
	DWORD dwSlot;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMBODY)))
		return 3;
	ptMsg = (PLRMSGITEMBODY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	bBodyLoc = ptMsg->bBodyLoc;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (PlrMsgIsBodyLoc(bBodyLoc))
	{
		if (!PlrMsgIsArm(bBodyLoc))
			nStatus = 3;
		else
			nStatus = !(UNIT *)INVENTORYGetLocSlot(hPlayer->ptInventory, bBodyLoc);
	}
	else
		nStatus = 2;
	if (nStatus)
		return nStatus;
	dwSlot = (DWORD)(UNIT *)INVENTORYGetLocSlot(hPlayer->ptInventory, bBodyLoc);
	if (!PlayerInteract(ptGame, hPlayer, dwSlot))
		return 0;
	if (!ITEMSModeEquipTwoHands(ptGame, hPlayer, dwItemId, bBodyLoc, &nResult) && nResult)
	{
		ErrorManagerLog("sDoubleSwapItemBody Cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 2819
		PLRMSG_HACK("itemsdoubleswapbody", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall sSwapItemGrid(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGSWAPGRID *ptMsg;
	DWORD dwItemId, dwGridItemId;
	int nX, nY;
	int nResult;
	UNIT *hItem, *hGridItem;
	PLRINFO *ptInfo;
	char *pszGridName;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGSWAPGRID)))
		return 3;
	ptMsg = (PLRMSGSWAPGRID *)pMsg;
	nX = (int)ptMsg->dwX;
	nY = (int)ptMsg->dwY;
	dwItemId = ptMsg->dwItemId;
	dwGridItemId = ptMsg->dwGridItemId;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwGridItemId))
		return 1;
	hGridItem = SUnitFind(ptGame, UNIT_ITEM, dwGridItemId);
	if (!hGridItem)
		return 2;
	if (ITEMSDataGetPage(hGridItem) == 1)
	{
		ErrorManagerLog("Tried to swap item from page 1\n");
		return 3;
	}
	if (ITEMSDataGetPage(hGridItem) == 2)
	{
		ErrorManagerLog("Tried to swap item from page 2\n");
		return 3;
	}
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)hGridItem))
		return 0;
	if (!ITEMSModeSwapGridItem(ptGame, hPlayer, dwItemId, dwGridItemId, nX, nY, &nResult) && nResult)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
		ErrorManagerLog("sSwapItemGrid Cheat detected of item in hand of %s and item inv %s for player %s\n", ((GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->szName, ((GAMEITEMSTXT *)ItemTblsGetItemStats(hGridItem->dwClassId))->szName, ptInfo->szName);
#line 2881
		PLRMSG_HACK("swapitemgrid", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall sUseItemGridXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMXY *ptMsg;
	DWORD dwItemId, dwX, dwY;
	int nResult;
	UNIT *hItem;
	PLRINFO *ptInfo;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMXY)))
		return 3;
	ptMsg = (PLRMSGITEMXY *)pMsg;
	dwX = ptMsg->dwX;
	dwY = ptMsg->dwY;
	dwItemId = ptMsg->dwItemId;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (PlrMsgOutOfRange(hPlayer, (WORD)dwX, (WORD)dwY, PLRMSG_RANGE))
		return 1;
	nResult = 0;
	if (!ITEMSModeUseItem(ptGame, hPlayer, dwItemId, dwX, dwY, &nResult) && nResult)
	{
		hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
		if (hItem)
		{
			ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
			ErrorManagerLog("sUseItemGridXY Cheat detected for item %s player %s\n", ((GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->szName, ptInfo->szName);
		}
		else
			ErrorManagerLog("sUseItemGridXY Cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 2925
		PLRMSG_HACK("itemsinventorygriduse", __LINE__);
		return 3;
	}
	return 0;
}

extern BOOL PlrMsgIsOwnItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId);
__inline BOOL PlrMsgIsOwnItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

#line 1034
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
		return FALSE;
	if (!INVENTORYTestHasItem(hPlayer->ptInventory, hItem) && (UNIT *)INVENTORYGetCursorItem(hPlayer->ptInventory) != hItem)
		return FALSE;
	return TRUE;
}

int __fastcall sUseItemAction(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwTargetId;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwTargetId = ptMsg->dwOtherId;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwTargetId))
		return 1;
	nResult = 0;
	if (!ITEMSModeUseItemOnItem(ptGame, hPlayer, dwItemId, dwTargetId, &nResult) && nResult)
	{
		ErrorManagerLog("sUseItemAction Cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 2957
		PLRMSG_HACK("itemsinventoryuseaction", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnItemStack(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwTargetId;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwTargetId = ptMsg->dwOtherId;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwTargetId))
		return 1;
	if (dwItemId == dwTargetId)
	{
#line 2984
		PLRMSG_HACK("tried to stack an item on itself", __LINE__);
		return 3;
	}
	if (!ITEMSModeStackCursorItem(ptGame, hPlayer, dwItemId, dwTargetId, &nResult) && nResult)
	{
#line 2992
		PLRMSG_HACK("itemstack", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall sRemoveStackItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
		return 3;
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!ITEMSModeNone(ptGame, hPlayer, dwItemId, (DWORD)&nSize) && nSize)
	{
		ErrorManagerLog("sRemoveStackItem Cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 3022
		PLRMSG_HACK("itemsremovestackitem", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall sInsertItemBelt(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwSlot;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwSlot = ptMsg->dwOtherId;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	nResult = 0;
	if (!ITEMSModePutInBelt(ptGame, hPlayer, dwItemId, dwSlot, FALSE, &nResult) && nResult)
	{
		ErrorManagerLog("sInsertItemBelt cheat detected %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 3053
		PLRMSG_HACK("itemsinsertinventorybelt", __LINE__);
		return 3;
	}
	return 0;
}

extern BOOL PlrMsgIsBeltItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId);
__inline BOOL PlrMsgIsBeltItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

#line 1098
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->dwMode != IMODE_INBELT || !INVENTORYTestHasItem(hPlayer->ptInventory, hItem))
		return FALSE;
	return TRUE;
}

int __fastcall sRemoveItemBelt(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
		return 3;
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsBeltItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlayerInteract(ptGame, hPlayer, 0))
		return 0;
	if (INVENTORYGetCursorItem(hPlayer->ptInventory))
		return 2;
	nResult = 0;
	if (!ITEMSModeTakeFromBelt(ptGame, hPlayer, dwItemId, &nResult) && nResult)
	{
		ErrorManagerLog("sRemoveItemBelt cheat detected%s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 3098
		PLRMSG_HACK("removeinventorybelt", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall sSwapItemBelt(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwBeltItemId;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwBeltItemId = ptMsg->dwOtherId;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsBeltItem(ptGame, hPlayer, dwBeltItemId))
		return 1;
	nResult = 0;
	if (!ITEMSModeSwapBeltItem(ptGame, hPlayer, dwItemId, dwBeltItemId, &nResult) && nResult)
	{
		ErrorManagerLog("sSwapItemBelt cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 3131
		PLRMSG_HACK("swapinventorybelt", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall sUseItemBeltXY(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGITEMXY *ptMsg;
	DWORD dwItemId, dwX, dwY;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEMXY)))
		return 3;
	ptMsg = (PLRMSGITEMXY *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwX = ptMsg->dwX;
	dwY = ptMsg->dwY;
	if (!PlrMsgIsBeltItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (PlrMsgOutOfRange(hPlayer, (WORD)dwX, (WORD)dwY, PLRMSG_RANGE))
		return 1;
	nResult = 0;
	if (!ITEMSModeUseBeltItem(ptGame, hPlayer, dwItemId, dwX, dwY, &nResult) && nResult)
	{
		ErrorManagerLog("sUseItemBeltXY cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 3163
		PLRMSG_HACK("inventorybeltuse", __LINE__);
		return 3;
	}
	return 0;
}

static inline BOOL PlrMsgIsInventoryItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;

	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem || hItem->dwMode != IMODE_STORED && hItem->dwMode != 1 || !INVENTORYTestHasItem(hPlayer->ptInventory, hItem))
		return FALSE;
	return TRUE;
}

int __fastcall PlrMsgOnInsertItemItemInventory(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwTargetId;
	DWORD dwType, dwUnitId;
	UNIT *hUnit;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwTargetId = ptMsg->dwOtherId;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (!PlrMsgIsInventoryItem(ptGame, hPlayer, dwTargetId))
		return 1;
	if (SUnitGetInteract(hPlayer, &dwType, &dwUnitId))
	{
		hUnit = SUnitFind(ptGame, dwType, dwUnitId);
		if (hUnit && hUnit->eType == UNIT_PLAYER)
			return 0;
	}
	nResult = 0;
	if (!ITEMSModeSocketGem(ptGame, hPlayer, dwItemId, dwTargetId, &nResult, TRUE, TRUE, TRUE) && nResult)
	{
#line 3204
		PLRMSG_HACK("insertitemiteminventory", __LINE__);
		return 3;
	}
	return 0;
}

static inline int PlrMsgCheckActLevels(UNIT *hUnit, UNIT *hOther)
{
	GAMEROOM *hRoom;
	int nLevelId;
	BYTE bAct;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	bAct = DrlgGetActNum(nLevelId);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hOther);
	nLevelId = DungeonRoomGetLevelId(hRoom);
	if (bAct != DrlgGetActNum(nLevelId))
		return 2;
	else
		return 0;
}

static int __fastcall PlrMsgCheckItem(GAME *ptGame, UNIT *hPlayer, DWORD dwItemId)
{
	UNIT *hItem;
	WORD wX, wY;

#line 1125
	D2ASSERT(ptGame);
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
		return 1;
	switch (hItem->dwMode)
	{
	case IMODE_ONGROUND:
		if (PlrMsgCheckActLevels(hPlayer, hItem))
			return 2;
		wX = (WORD)UnitGetX(hItem);
		wY = (WORD)UnitGetY(hItem);
		if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_ITEMRANGE))
			return 1;
		break;
	case IMODE_STORED:
	case 1:
	case IMODE_INBELT:
	case IMODE_ONCURSOR:
		if (!PlrMsgIsOwnItem(ptGame, hPlayer, dwItemId))
			return 1;
		break;
	default:
		return 1;
	}
	return 0;
}

int __fastcall PlrMsgOnAddScrollToBook(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwBookId;
	int nRet;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwBookId = ptMsg->dwOtherId;
	nRet = PlrMsgCheckItem(ptGame, hPlayer, dwItemId);
	if (nRet)
		return nRet;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwBookId))
		return 1;
	nResult = 0;
	if (!ITEMSModeScrollToTome(ptGame, hPlayer, dwItemId, dwBookId, &nResult) && nResult)
	{
#line 3234
		PLRMSG_HACK("addscrolltobook", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnAddTransmogrifyBox(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTWOIDS *ptMsg;
	DWORD dwItemId, dwCubeId;
	int nRet;
	int nResult;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	ptMsg = (PLRMSGTWOIDS *)pMsg;
	dwItemId = ptMsg->dwItemId;
	dwCubeId = ptMsg->dwOtherId;
	nRet = PlrMsgCheckItem(ptGame, hPlayer, dwItemId);
	if (nRet)
		return nRet;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwCubeId))
		return 1;
	nResult = 0;
	if (!ITEMSModePutInCube(ptGame, hPlayer, dwItemId, dwCubeId, &nResult) && nResult)
	{
#line 3263
		PLRMSG_HACK("addtransmogrifybox", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnIgnored(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
		return 3;
	return 0;
}

int __fastcall PlrMsgOnInvalid(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
#line 3301
	PLRMSG_HACK("invalid message", __LINE__);
	return 3;
}

int __fastcall PlrMsgOnInvalidUnselectUnit(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
#line 3335
	PLRMSG_HACK("invalid unselectunit", __LINE__);
	return 3;
}

void __fastcall PlrMsgWarpToLevel(GAME *ptGame, UNIT *hUnit, DWORD dwLevelId, DWORD dwArg)
{
	BYTE bAct, bUnitAct;
	GAMEROOM *hRoom;
	int nX, nY;
	DWORD dwTown;

	bAct = DrlgGetActNum(dwLevelId);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	bUnitAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	if (dwLevelId == LEVEL_ID_NONE)
	{
		dwTown = DungeonActGetTownLevelId(bUnitAct);
		LevelWarpUnit(ptGame, hUnit, dwTown, dwArg);
		return;
	}
	if (bAct == bUnitAct)
	{
		nX = (int)UnitGetX(hUnit) - 5;
		nY = (int)UnitGetY(hUnit);
		SkillsOpenPortal(ptGame, hUnit, hRoom, nX, nY, dwLevelId, 0, 59, 0);
		return;
	}
	LevelWarpUnit(ptGame, hUnit, dwLevelId, dwArg);
}

static int __fastcall PlrMsgCheckMonster(GAME *ptGame, UNIT *hPlayer, DWORD dwMonsterId, UNIT **phMonster, BOOL bInRange)
{
	UNIT *hMonster;
	WORD wX, wY;

	hMonster = SUnitFind(ptGame, UNIT_MONSTER, dwMonsterId);
	*phMonster = hMonster;
	if (!hMonster)
		return 1;
	if (!((MONSTERDATA *)hMonster->uTypeData)->pptThreats)
	{
#line 1175
		PLRMSG_HACK("tried to interact with monster that doesn't interact", __LINE__);
		return 3;
	}
	if (PlrMsgCheckAct(hPlayer, hMonster))
		return 2;
	if (bInRange)
	{
		wX = (WORD)UnitGetX(*phMonster);
		wY = (WORD)UnitGetY(*phMonster);
		if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_ITEMRANGE))
			return 1;
	}
	return 0;
}

int __fastcall PlrMsgOnThreatTell(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	UNIT *hMonster;
	int nRet;
	DWORD dwOther;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	dwOther = ((PLRMSGTWOIDS *)pMsg)->dwOtherId;
	nRet = PlrMsgCheckMonster(ptGame, hPlayer, dwOther, &hMonster, TRUE);
	if (nRet)
		return nRet;
	MonsterAITellThreat(ptGame, hPlayer, hMonster, ((MONSTERDATA *)hMonster->uTypeData)->pptThreats);
	return 0;
}

int __fastcall PlrMsgOnThreatDrop(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	UNIT *hMonster;
	int nRet;
	DWORD dwOther;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTWOIDS)))
		return 3;
	dwOther = ((PLRMSGTWOIDS *)pMsg)->dwOtherId;
	nRet = PlrMsgCheckMonster(ptGame, hPlayer, dwOther, &hMonster, FALSE);
	if (nRet)
		return nRet;
	MonsterAIDropThreat(ptGame, hPlayer, hMonster, ((MONSTERDATA *)hMonster->uTypeData)->pptThreats);
	return 0;
}

int __fastcall PlrMsgOnQuestMonsterMessage(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGIDCODE *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGIDCODE)))
		return 3;
	ptMsg = (PLRMSGIDCODE *)pMsg;
	QuestsMonsterMessage(ptGame, hPlayer, ptMsg->dwId, ptMsg->wCode);
	return 0;
}

int __fastcall PlrMsgOnNpcBuy(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPC *ptMsg;
	DWORD dwField;
	DWORD fFill;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGNPC)))
		return 3;
	ptMsg = (PLRMSGNPC *)pMsg;
	dwField = ptMsg->dwField09;
	fFill = dwField & 0x80000000;
	dwField &= 2147483647;
	SUnitNpcBuy(ptGame, hPlayer, ptMsg->dwNpcId, ptMsg->dwItemId, dwField >> 16, dwField, ptMsg->dwField0d, fFill);
	return 0;
}

int __fastcall PlrMsgOnNpcSell(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPC *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGNPC)))
		return 3;
	ptMsg = (PLRMSGNPC *)pMsg;
	SUnitNpcSell(ptGame, hPlayer, ptMsg->dwNpcId, ptMsg->dwItemId, (WORD)ptMsg->dwField09, ptMsg->dwField0d);
	return 0;
}

int __fastcall PlrMsgOnNpcRepairItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPC *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGNPC)))
		return 3;
	ptMsg = (PLRMSGNPC *)pMsg;
	SUnitNpcRepairItem(ptGame, hPlayer, ptMsg->dwNpcId, ptMsg->dwItemId, (WORD)ptMsg->dwField09, ptMsg->dwField0d);
	return 0;
}

int __fastcall PlrMsgOnNpcRepairAll(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	SUnitNpcRepairAll(ptGame, hPlayer, ((PLRMSGID *)pMsg)->dwId);
	return 0;
}

int __fastcall PlrMsgOnNpcHire(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGIDCODE *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGIDCODE)))
		return 3;
	ptMsg = (PLRMSGIDCODE *)pMsg;
	SUnitNpcHire(ptGame, hPlayer, ptMsg->dwId, ptMsg->wCode);
	return 0;
}

int __fastcall PlrMsgOnReviveHireling(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!ptGame->fExpansion)
		return 3;
	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	SUnitNpcReviveHireling(ptGame, hPlayer, ((PLRMSGID *)pMsg)->dwId);
	return 0;
}

int __fastcall PlrMsgOnIdentify(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
		return 3;
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!SUnitFind(ptGame, UNIT_ITEM, dwItemId))
		return 2;
	if (((PLRINFO *)UnitGetPlrInfo(hPlayer))->dwBoughtItemId != dwItemId)
	{
#line 3637
		PLRMSG_HACK("tried to get free identify", __LINE__);
		ErrorManagerLog("identify cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	SUnitNpcMarkBought(ptGame, hPlayer, dwItemId);
	return 0;
}

static inline int PlrMsgCheckUnitNear(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitType, DWORD dwUnitId, int nRange)
{
	UNIT *hUnit;
	WORD wX, wY;

	hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
	if (!hUnit)
		return 1;
	if (dwUnitType == UNIT_ITEM && ITEMSIsInInventory(hPlayer, hUnit, NULL))
		return 0;
	if (PlrMsgCheckAct(hPlayer, hUnit))
		return 2;
	wX = (WORD)UnitGetX(hUnit);
	wY = (WORD)UnitGetY(hUnit);
	return PlrMsgOutOfRange(hPlayer, wX, wY, nRange);
}

int __fastcall PlrMsgOnNpcInteract(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPC38 *ptMsg;
	DWORD dwAction, dwNpcId, dwItemId;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGNPC38)))
		return 3;
	ptMsg = (PLRMSGNPC38 *)pMsg;
	dwAction = ptMsg->dwAction;
	dwNpcId = ptMsg->dwNpcId;
	dwItemId = ptMsg->dwField09;
	nRet = PlrMsgCheckUnitNear(ptGame, hPlayer, UNIT_MONSTER, dwNpcId, PLRMSG_RANGE);
	if (nRet)
		return nRet;
	SUnitNpcInteract(ptGame, hPlayer, dwAction, dwNpcId, dwItemId);
	return 0;
}

int __fastcall PlrMsgOnNpcBuyHeal(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	SUnitNpcBuyHeal(ptGame, hPlayer, ((PLRMSGID *)pMsg)->dwId);
	return 0;
}

int __fastcall PlrMsgOnAddStatPoint(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nStat;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWORD)))
		return 3;
	nStat = ((PLRMSGWORD *)pMsg)->wValue;
	if (nStat > -1 && nStat < NUM_PLAYER_STATS)
	{
		if (PlrEvalAddStatPoint(hPlayer, nStat))
			return 0;
		else
			return 2;
	}
#line 3702
	PLRMSG_HACK("tried to set an invalid stat", __LINE__);
	return 3;
}

extern int PlrMsgCheckSkillPoint(UNIT *hPlayer, int nSkill);
__inline int PlrMsgCheckSkillPoint(UNIT *hPlayer, int nSkill)
{
	SKILLTYPEINFO *ptSkillsTxt;

	if (nSkill < 0 || nSkill >= NUM_SKILLS)
	{
#line 1201
		PLRMSG_HACK("client tried to set an invalid skill", __LINE__);
		return 2;
	}
	if (!SkillsIsClassSkill(hPlayer, nSkill))
	{
#line 1206
		PLRMSG_HACK("client tried to set an invalid skill", __LINE__);
		return 3;
	}
	ptSkillsTxt = (SKILLTYPEINFO *)DataTblsGetSkill(nSkill);
	if (!SkillsTestPrerequisites(hPlayer, ptSkillsTxt, nSkill))
	{
#line 1214
		PLRMSG_HACK("client tried to set an invalid skill", __LINE__);
		return 3;
	}
	if (!SkillsTestStatRequirements(hPlayer, ptSkillsTxt, nSkill))
	{
#line 1219
		PLRMSG_HACK("client tried to set an invalid skill", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnAddSkillPoint(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nSkill, nRet;
	SKILL *ptSkill;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWORD)))
		return 3;
	nSkill = ((PLRMSGWORD *)pMsg)->wValue;
	nRet = PlrMsgCheckSkillPoint(hPlayer, nSkill);
	if (nRet)
	{
		if (nRet == 2)
			SCmdSendSkill(hPlayer, SKILL_ATTACK, 1, 0);
		return nRet;
	}
	ptSkill = (SKILL *)SkillsFindByKey(hPlayer, nSkill, -1);
	if (ptSkill && (int)SkillsCalcNodeLevel(hPlayer, ptSkill, 0) >= PLRMSG_MAXSKILLLEVEL)
	{
		SCmdSendSkill(hPlayer, SKILL_ATTACK, 1, 0);
		return 2;
	}
	SkillsAdd(hPlayer, nSkill);
	ITEMSModeRefreshItems(ptGame, hPlayer, TRUE);
	SkillsRefreshUnit(hPlayer);
	return 0;
}

extern int PlrMsgCheckSelectSkill(UNIT *hPlayer, int nSkill, DWORD dwItemId);
__inline int PlrMsgCheckSelectSkill(UNIT *hPlayer, int nSkill, DWORD dwItemId)
{
	SKILL *ptSkill;

	if (nSkill < 0 || nSkill >= NUM_SKILLS)
	{
#line 1232
		PLRMSG_HACK("client tried to set an invalid skill", __LINE__);
		return 3;
	}
	ptSkill = (SKILL *)SkillsFindByKey(hPlayer, nSkill, dwItemId);
	if (!ptSkill)
	{
		PLRMSG_HACK("client tried to set an invalid skill", __LINE__);
		return 3;
	}
	if (!SkillsCalcNodeLevel(hPlayer, ptSkill, 1))
	{
		PLRMSG_HACK("client tried to set an invalid skill", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnSelectSkill(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGSELECTSKILL *ptMsg;
	int nSkill;
	BOOL bLeft;
	int nResult;
	DWORD dwSkill;
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGSELECTSKILL)))
		return 3;
	ptMsg = (PLRMSGSELECTSKILL *)pMsg;
	dwSkill = ptMsg->dwSkill;
	dwItemId = ptMsg->dwItemId;
	bLeft = dwSkill >> 31;
	nSkill = dwSkill & 2147483647;
	nResult = PlrMsgCheckSelectSkill(hPlayer, nSkill, dwItemId);
	if (nResult)
		return nResult;
	SkillsSetCurrent(hPlayer, bLeft, nSkill, dwItemId);
	if (bLeft)
		UnitSyncPlayerLeftSkill(hPlayer);
	else
		UnitSyncPlayerRightSkill(hPlayer);
	return 0;
}

static inline int PlrMsgCheckUnitNearAct(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitType, DWORD dwUnitId, int nRange)
{
	UNIT *hUnit;
	WORD wX, wY;

	hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
	if (!hUnit)
		return 1;
	if (dwUnitType == UNIT_ITEM && ITEMSIsInInventory(hPlayer, hUnit, NULL))
		return 0;
	if (PlrMsgCheckActLevels(hPlayer, hUnit))
		return 2;
	wX = (WORD)UnitGetX(hUnit);
	wY = (WORD)UnitGetY(hUnit);
	return PlrMsgOutOfRange(hPlayer, wX, wY, nRange);
}

int __fastcall PlrMsgOnCloseDoor(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwObjectId;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	dwObjectId = ((PLRMSGID *)pMsg)->dwId;
	nRet = PlrMsgCheckUnitNearAct(ptGame, hPlayer, UNIT_OBJECT, dwObjectId, PLRMSG_OPERATERANGE);
	if (nRet)
		return nRet;
	ObjectModeDoorUpdate(ptGame, hPlayer, dwObjectId);
	return 0;
}

int __fastcall PlrMsgOnQuestUseItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	dwItemId = ((PLRMSGID *)pMsg)->dwId;
	nRet = PlrMsgCheckUnitNearAct(ptGame, hPlayer, UNIT_ITEM, dwItemId, PLRMSG_OPERATERANGE);
	if (nRet)
		return nRet;
	QuestsUseItem(ptGame, hPlayer, dwItemId);
	return 0;
}

int __fastcall PlrMsgOnChatSound(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nSound;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWORD)))
		return 3;
	nSound = ((PLRMSGWORD *)pMsg)->wValue;
	if (nSound < PLRMSG_FIRSTSOUND || nSound > PLRMSG_LASTSOUND)
	{
#line 3834
		PLRMSG_HACK("tried to play a non-player chat sound", __LINE__);
		return 0;
	}
	if (!(hPlayer->dwFlags0 & 1024))
	{
		SUnitSetEvent(hPlayer, nSound, NULL);
		return 0;
	}
	return 1;
}

int __fastcall PlrMsgOnQuestsRequest(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	QuestsSendAllStatus(ptGame, hPlayer);
	return 0;
}

int __fastcall PlrMsgOnRestartInTown(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	CLIENT *hClient;
	DWORD dwArg;
	int nLife, nMana, nStamina;

	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	if (hPlayer->dwMode != PMODE_DEAD)
		return 0;
	hClient = SUnitGetClient(hPlayer);
	if (ClientTestFlags(hClient, 4))
	{
		GameLeaveClient(hClient, 3);
		return 0;
	}
	dwArg = ArenaUnitAlwaysFalse(ptGame, hPlayer);
	SkillsRestorePassives(hPlayer);
	nLife = StatsUnitCalcMaxHp(hPlayer);
	nMana = StatsUnitCalcMaxMana(hPlayer);
	nStamina = StatsUnitCalcMaxStamina(hPlayer);
	StatsUnitSetValue(hPlayer, STATS_HITPOINTS, nLife);
	StatsUnitSetValue(hPlayer, STATS_MANA, nMana);
	StatsUnitSetValue(hPlayer, STATS_STAMINA, nStamina);
	PlrMsgStatChanged(hPlayer, STATS_HITPOINTS, nLife, hPlayer);
	PlrMsgStatChanged(hPlayer, STATS_MANA, nMana, hPlayer);
	PlrMsgStatChanged(hPlayer, STATS_STAMINA, nStamina, hPlayer);
	hPlayer->dwFlags0 |= 2;
	PlrMsgWarpToLevel(ptGame, hPlayer, LEVEL_ID_NONE, dwArg);
	PlrModeStartXY(ptGame, hPlayer, NULL, PMODE_NEUTRAL, 0, 0, TRUE);
	SkillsEventPeriodic(ptGame, hPlayer);
	return 0;
}

int __fastcall PlrMsgOnPartyCmdWithByte(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGPARTY *ptMsg;
	DWORD dwUnitId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGPARTY)))
		return 3;
	if (ArenaHasGuild(ptGame))
	{
#line 3926
		PLRMSG_HACK("weird party message", __LINE__);
		return 3;
	}
	ptMsg = (PLRMSGPARTY *)pMsg;
	dwUnitId = ptMsg->dwUnitId;
	if (ptMsg->bCommand > PLRMSG_NUMPARTYCMDS)
		return 2;
	return PartyScreenCommand(ptGame, hPlayer, ptMsg->bCommand, dwUnitId, ptMsg->bArg);
}

int __fastcall PlrMsgOnPartyCmd(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGPARTYID *ptMsg;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGPARTYID)))
		return 3;
	if (ArenaHasGuild(ptGame))
	{
#line 3957
		PLRMSG_HACK("weird party message", __LINE__);
		return 3;
	}
	ptMsg = (PLRMSGPARTYID *)pMsg;
	if (ptMsg->bCommand > PLRMSG_NUMPARTYCMDS)
		return 2;
	PartyScreenCommand(ptGame, hPlayer, ptMsg->bCommand, ptMsg->dwUnitId, 0);
	return 0;
}

int __fastcall PlrMsgCmdNone(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	return 0;
}

extern int PlrMsgCheckObeliskUse(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, DWORD dwItemId, WORD wCall);
__inline int PlrMsgCheckObeliskUse(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, DWORD dwItemId, WORD wCall)
{
	int nRet;

	nRet = PlrMsgCheckUnitNear(ptGame, hPlayer, UNIT_OBJECT, dwObjectId, PLRMSG_OPERATERANGE);
	if (nRet)
		return nRet;
	switch (wCall)
	{
	case 2:
		return 0;
	case 3:
		if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
			return 1;
		return 0;
	default:
		return 2;
	}
}

int __fastcall PlrMsgOnUseObject(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGOBJECTITEM *ptMsg;
	DWORD dwObjectId, dwItemId;
	WORD wCall;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGOBJECTITEM)))
		return 3;
	ptMsg = (PLRMSGOBJECTITEM *)pMsg;
	dwObjectId = ptMsg->dwObjectId;
	dwItemId = ptMsg->dwItemId;
	wCall = ptMsg->wCall;
	nRet = PlrMsgCheckObeliskUse(ptGame, hPlayer, dwObjectId, dwItemId, wCall);
	if (nRet)
		return nRet;
	ObjectModeObeliskUse(ptGame, hPlayer->dwId, dwObjectId, dwItemId, wCall);
	return 0;
}

extern int PlrMsgCheckPortal(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, WORD wLevelId);
__inline int PlrMsgCheckPortal(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, WORD wLevelId)
{
	UNIT *hObject;
	DWORD dwLevelBit;
	WORD wX, wY;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
	if (!hObject)
		return 1;
	if (hObject->dwClassId != OBJECT_TOWNPORTAL)
	{
#line 1286
		PLRMSG_HACK("tried to set warp on a non-portal", __LINE__);
		return 3;
	}
	if (wLevelId >= PLRMSG_NUMLEVELS || wLevelId <= 0)
	{
#line 1292
		PLRMSG_HACK("tried to set warp with an invalid level id", __LINE__);
		return 3;
	}
	dwLevelBit = DungeonGetPortalLevelBit(wLevelId);
	if (!(dwLevelBit & UnitGetPlayerLevelBits(hPlayer)))
		return 2;
	if (PlrMsgCheckActLevels(hPlayer, hObject))
	{
#line 1305
		PLRMSG_HACK("tried to operate warp gate from different act", __LINE__);
		return 2;
	}
	wX = (WORD)UnitGetX(hObject);
	wY = (WORD)UnitGetY(hObject);
	if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_OPERATERANGE))
	{
#line 1313
		PLRMSG_HACK("tried to operate warp gate from far away", __LINE__);
		return 1;
	}
	return 0;
}

int __fastcall PlrMsgOnSetWarp(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGWARP *ptMsg;
	DWORD dwObjectId;
	WORD wLevelId;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWARP)))
		return 3;
	ptMsg = (PLRMSGWARP *)pMsg;
	dwObjectId = ptMsg->dwObjectId;
	wLevelId = ptMsg->wLevelId;
	nRet = PlrMsgCheckPortal(ptGame, hPlayer, dwObjectId, wLevelId);
	if (nRet)
		return nRet;
	ObjectModeTownPortalLink(ptGame, hPlayer, dwObjectId, wLevelId);
	return 0;
}

static inline BOOL PlrMsgCommandHireling(GAME *ptGame, UNIT *hPlayer, DWORD dwPetId, int nCommand, DWORD dwArg1, DWORD dwArg2)
{
	UNIT *hPet;
	AICOMMAND tCommand;

	hPet = SUnitFind(ptGame, UNIT_MONSTER, dwPetId);
	if (!hPet || PlayerPetsFind(ptGame, hPlayer, PET_HIRELING, 0) != hPet)
		return FALSE;
	AiClearCommands(ptGame, hPet);
	tCommand.nCommand = nCommand;
	tCommand.dwArg1 = dwArg1;
	tCommand.dwArg2 = dwArg2;
	AiPushCommand(ptGame, hPet, &tCommand);
	SUnitSetEvent(hPet, 14, hPlayer);
	return TRUE;
}

int __fastcall PlrMsgOnHirelingAttack(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGPETTARGET *ptMsg;
	DWORD dwPetId, dwUnitId, dwUnitType;
	int nRet;

	nRet = PlrMsgCheckSize(nSize, sizeof(PLRMSGPETTARGET));
	if (!nRet)
		return 3;
	ptMsg = (PLRMSGPETTARGET *)pMsg;
	dwPetId = ptMsg->dwPetId;
	dwUnitId = ptMsg->dwUnitId;
	dwUnitType = ptMsg->dwUnitType;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	nRet = PlrMsgCheckUnitNearAct(ptGame, hPlayer, dwUnitType, dwUnitId, PLRMSG_RANGE);
	if (nRet)
		return nRet;
	if (!PlrMsgCommandHireling(ptGame, hPlayer, dwPetId, 12, dwUnitId, dwUnitType))
		return 1;
	return 0;
}

int __fastcall PlrMsgOnHirelingMove(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGPETMOVE *ptMsg;
	DWORD dwPetId;
	WORD wX, wY;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGPETMOVE)))
		return 3;
	ptMsg = (PLRMSGPETMOVE *)pMsg;
	dwPetId = ptMsg->dwPetId;
	wX = ptMsg->wX;
	wY = ptMsg->wY;
	if (PlrMsgOutOfRange(hPlayer, wX, wY, PLRMSG_RANGE))
		return 1;
	PlrMsgCommandHireling(ptGame, hPlayer, dwPetId, 13, wX, wY);
	return 0;
}

int __fastcall PlrMsgOnClearBusy(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	if (!((PLRINFO *)UnitGetPlrInfo(hPlayer))->bBusy)
		return 2;
	PlayerClearBusy(hPlayer);
	return 0;
}

extern int PlrMsgCheckWaypoint(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, WORD wLevelId);
__inline int PlrMsgCheckWaypoint(GAME *ptGame, UNIT *hPlayer, DWORD dwObjectId, WORD wLevelId)
{
	UNIT *hObject;
	PLRINFO *ptPlayerInfo;
	WORD wX, wY;
	DWORD dwWaypoint;
	WORD *pwWaypoints;
	int nRange;

	hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
	if (!hObject)
		return 1;
	if (PlrMsgCheckAct(hPlayer, hObject))
	{
#line 1337
		PLRMSG_HACK("tried to operate waypoint from different act", __LINE__);
		return 2;
	}
	wX = (WORD)UnitGetX(hObject);
	wY = (WORD)UnitGetY(hObject);
	nRange = PLRMSG_OPERATERANGE;
	if (hPlayer->dwClassId == PLAYER_SORCERESS)
		nRange = 22;
	if (PlrMsgOutOfRange(hPlayer, wX, wY, nRange))
	{
#line 1351
		PLRMSG_HACK("tried to operate waypoint from far away", __LINE__);
		return 1;
	}
	if (!wLevelId)
		return 0;
	if (wLevelId < PLRMSG_NUMLEVELS)
	{
		ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 1369
		D2ASSERT(ptPlayerInfo);
		if (!WaypointGetLevelIndex(wLevelId, (WORD *)&dwWaypoint))
		{
#line 1375
			PLRMSG_HACK("tried to set waypoint to invalid level", __LINE__);
			return 3;
		}
		pwWaypoints = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apwWaypoints[ptGame->bDifficultyLevel];
		if (!WaypointTestField(pwWaypoints, dwWaypoint))
			return 2;
		return 0;
	}
#line 1361
	PLRMSG_HACK("tried to set waypoint with an invalid level id", __LINE__);
	return 3;
}

int __fastcall PlrMsgOnWaypointTravel(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGWARP *ptMsg;
	UNIT *hInteract, *hObject;
	DWORD dwObjectId;
	WORD wLevelId;
	int nRet;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWARP)))
		return 3;
	ptMsg = (PLRMSGWARP *)pMsg;
	dwObjectId = ptMsg->dwObjectId;
	wLevelId = ptMsg->wLevelId;
	nRet = PlrMsgCheckWaypoint(ptGame, hPlayer, dwObjectId, wLevelId);
	if (nRet)
	{
		hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
		hObject = SUnitFind(ptGame, UNIT_OBJECT, dwObjectId);
		if (hObject && hObject == hInteract)
			SUnitResetInteract(hPlayer);
		return nRet;
	}
	ObjectModeWaypointTravel(ptGame, hPlayer, dwObjectId, wLevelId);
	return 0;
}

int __fastcall PlrMsgOnClearIntroduced(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nClass;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWORD)))
		return 3;
	nClass = ((PLRMSGWORD *)pMsg)->wValue;
	if (nClass >= PLRMSG_NUMMONSTERS)
		return 2;
	PlrIntroClearIntroduced(ptGame, hPlayer, nClass);
	return 0;
}

int __fastcall PlrMsgOnMarkUnitChanged(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGUNIT *ptMsg;
	DWORD dwUnitType = 0, dwUnitId = 0;
	UNIT *hUnit;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGUNIT)))
		return 3;
	ptMsg = (PLRMSGUNIT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
	if (!hUnit)
		return 1;
	if (!UnitFindsTestRoomsNear(hPlayer, hUnit))
		return 1;
	UnitRoomAddToChangedList(hUnit);
	hUnit->dwFlags |= 65536;
	return 0;
}

int __fastcall PlrMsgOnTransmogrify(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	UNIT *hItem;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
	dwItemId = ((PLRMSGID *)pMsg)->dwId;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem && dwItemId != (DWORD)-1)
		return 1;
	SkillsTransmogrify(ptGame, hPlayer, hItem);
	return 0;
}

int __fastcall PlrMsgOnTradeCommand(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGTRADE *ptMsg;
	WORD wHigh, wCmd, wLow;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGTRADE)))
		return 3;
	ptMsg = (PLRMSGTRADE *)pMsg;
	wHigh = ptMsg->wArgHigh;
	wCmd = ptMsg->wCmd;
	wLow = ptMsg->wArgLow;
	return PlrTradeCommand(ptGame, hPlayer, wCmd, (wHigh << 16) | wLow);
}

int __fastcall PlrMsgOnDropGold(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGGOLD *ptMsg;
	DWORD dwId, dwAmount;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGGOLD)))
		return 3;
	ptMsg = (PLRMSGGOLD *)pMsg;
	dwId = ptMsg->dwUnitId;
	dwAmount = ptMsg->dwAmount;
	if (PlayerIsBusy(hPlayer) && PlrTradeIsTrading(ptGame, hPlayer))
	{
		ErrorManagerLog("Player %s should be banned for attempting to drop gold\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	if (!PlayerDropGold(ptGame, hPlayer, dwId, dwAmount))
	{
#line 4339
		PLRMSG_HACK("invalid gold drop", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnSetHotkey(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGHOTKEY *ptMsg;
	int nHotKey, nSkill, nLeft;
	DWORD dwKey;
	DWORD dwItemId;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGHOTKEY)))
		return 3;
	ptMsg = (PLRMSGHOTKEY *)pMsg;
	dwKey = ptMsg->dwKey;
	dwItemId = ptMsg->dwItemId;
	nHotKey = dwKey >> 16;
	if (nHotKey < 0 || nHotKey >= PLRMSG_NUMHOTKEYS)
	{
#line 4362
		PLRMSG_HACK("bad hotkey set", __LINE__);
		return 3;
	}
	nSkill = dwKey & 32767;
	if (nSkill > NUM_SKILLS)
		nSkill = -1;
	if (nSkill != -1)
	{
		if (nSkill < 0 || nSkill >= NUM_SKILLS)
		{
#line 4373
			PLRMSG_HACK("bad hotkey set", __LINE__);
			return 3;
		}
		if (!SkillsFindByKey(hPlayer, nSkill, dwItemId))
		{
#line 4379
			PLRMSG_HACK("bad hotkey set", __LINE__);
			return 3;
		}
	}
	nLeft = (dwKey >> 15) & 1;
	if (!PlayerSetClientPair(ptGame, hPlayer, nHotKey, (DWORD)nSkill, (DWORD)nLeft, dwItemId))
	{
#line 4388
		PLRMSG_HACK("bad hotkey set", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgOnConvert(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGID)))
		return 3;
#line 4406
	PLRMSG_HACK("someone tried to convert?  inconceivable", __LINE__);
	return 3;
}

int __fastcall PlrMsgOnStartRunning(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	if (hPlayer->eType == UNIT_PLAYER && hPlayer->dwMode == PMODE_WALK && StatsUnitGetValue(hPlayer, STATS_STAMINA))
		UnitSetMode(hPlayer, PMODE_RUN);
	return 0;
}

int __fastcall PlrMsgOnStopRunning(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	if (hPlayer->eType == UNIT_PLAYER && hPlayer->dwMode == PMODE_RUN)
		UnitSetMode(hPlayer, PMODE_WALK);
	return 0;
}

int __fastcall PlrMsgOnSetQuestFlag(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nQuest;
	QUESTBITARRAY *ptRecord;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGWORD)))
		return 3;
	nQuest = ((PLRMSGWORD *)pMsg)->wValue;
	if (nQuest < PLRMSG_NUMQUESTFLAGS)
	{
		ptRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		QuestRecordSetBit(ptRecord, nQuest, 12);
		return 0;
	}
#line 4525
	PLRMSG_HACK("bad quest message", __LINE__);
	return 2;
}

int __fastcall PlrMsgOnGuildVaultItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGVAULT *ptMsg;
	DWORD dwItemId;
	void *hGuild;
	UNIT *hItem, *hVault, *hTrophy, *hFromVault, *hFromTrophy, *hNewItem;
	DWORD dwVaultId, dwTrophyId;
	GAMEITEMSTXT *ptItemStats;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGVAULT)))
		return 3;
	ptMsg = (PLRMSGVAULT *)pMsg;
	dwItemId = ptMsg->dwItemId;
	if (ptMsg->bSubCmd >= PLRMSG_NUMVAULTCMDS)
	{
#line 4544
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	if (hPlayer->eType != UNIT_PLAYER)
	{
#line 4550
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	hGuild = GuildsGetData(ptGame);
	if (!hGuild)
	{
#line 4557
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
		return 2;
	switch (ptMsg->bSubCmd)
	{
	case 0:
		dwVaultId = GuildsGetVaultUnitId(hGuild);
		hVault = SUnitFind(ptGame, UNIT_OBJECT, dwVaultId);
		if (!hVault)
		{
#line 4572
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
			return 1;
		hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, TRUE);
		ITEMSDataSetPage(hNewItem, 0);
		if (!ITEMSModePlaceCursorItem(ptGame, hVault, hNewItem->dwId, ptMsg->bX, ptMsg->bY, FALSE, TRUE, NULL))
			return 2;
		hNewItem->dwFlags |= 4;
		UnitSetChanged(hVault, 1);
		INVENTORYAddDeltaNode(hVault->ptInventory, hNewItem);
		ITEMSDataSetCmdFlags(hItem, 1, 1);
		INVENTORYSetCursorItem(hPlayer->ptInventory, 0);
		SCmdSendCursorCleared(SUnitGetClient(hPlayer), hPlayer);
		break;
	case 1:
		dwVaultId = GuildsGetVaultUnitId(hGuild);
		hFromVault = SUnitFind(ptGame, UNIT_OBJECT, dwVaultId);
		if (!hFromVault)
		{
#line 4605
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		if (!PlrMsgIsStoredItem(ptGame, hFromVault, hItem->dwId))
			return 1;
		if (INVENTORYGetCursorItem(hPlayer->ptInventory))
		{
#line 4615
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		if (!PlayerInteract(ptGame, hPlayer, (DWORD)INVENTORYGetCursorItem(hPlayer->ptInventory)))
			return 0;
		hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, TRUE);
		{
			DWORD dwFlags;
			CLIENT *hClient;

			hClient = SUnitGetClient(hPlayer);
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
			SCmdSendItemFromGrid(hClient, hFromVault, hItem, dwFlags);
		}
		ITEMSModeRemoveGridItem(ptGame, hFromVault, hItem, FALSE);
		ITEMSDataSetPage(hNewItem, 255);
		INVENTORYSetCursorItem(hPlayer->ptInventory, hNewItem);
		if (!ITEMSModeSetHandItem(ptGame, hPlayer, hNewItem))
		{
#line 4637
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		return 0;
	case 2:
		dwTrophyId = GuildsGetTrophyCaseUnitId(hGuild);
		hTrophy = SUnitFind(ptGame, UNIT_OBJECT, dwTrophyId);
		if (!hTrophy)
		{
#line 4650
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats->code != ITEMCODE_EAR)
			return 2;
		if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwItemId))
			return 1;
		hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, TRUE);
		ITEMSDataSetPage(hNewItem, 0);
		if (!ITEMSModePlaceCursorItem(ptGame, hTrophy, hNewItem->dwId, ptMsg->bX, ptMsg->bY, FALSE, TRUE, NULL))
			return 2;
		hNewItem->dwFlags |= 4;
		UnitSetChanged(hTrophy, 1);
		INVENTORYAddDeltaNode(hTrophy->ptInventory, hNewItem);
		ITEMSDataSetCmdFlags(hItem, 1, 1);
		INVENTORYSetCursorItem(hPlayer->ptInventory, 0);
		SCmdSendCursorCleared(SUnitGetClient(hPlayer), hPlayer);
		break;
	case 3:
		dwTrophyId = GuildsGetTrophyCaseUnitId(hGuild);
		hFromTrophy = SUnitFind(ptGame, UNIT_OBJECT, dwTrophyId);
		if (!hFromTrophy)
		{
#line 4687
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		ptItemStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats->code != ITEMCODE_EAR)
			return 2;
		if (!PlrMsgIsStoredItem(ptGame, hFromTrophy, hItem->dwId))
			return 1;
		if (INVENTORYGetCursorItem(hPlayer->ptInventory))
		{
#line 4701
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		if (!PlayerInteract(ptGame, hPlayer, (DWORD)INVENTORYGetCursorItem(hPlayer->ptInventory)))
			return 0;
		hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, TRUE);
		{
			DWORD dwFlags;
			CLIENT *hClient;

			hClient = SUnitGetClient(hPlayer);
			dwFlags = 0;
			ITEMSSetOrClearFlags(&dwFlags, 32, 1);
			ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
			SCmdSendItemFromGrid(hClient, hFromTrophy, hItem, dwFlags);
		}
		ITEMSModeRemoveGridItem(ptGame, hFromTrophy, hItem, FALSE);
		ITEMSDataSetPage(hNewItem, 255);
		INVENTORYSetCursorItem(hPlayer->ptInventory, hNewItem);
		if (!ITEMSModeSetHandItem(ptGame, hPlayer, hNewItem))
		{
#line 4723
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		return 0;
	}
	GuildSetChanged(hGuild, 1);
	return 0;
}

static int __fastcall PlrMsgVaultStack(GAME *ptGame, UNIT *hPlayer, UNIT *hVault, UNIT *hCursor, UNIT *hItem, int nQuantity)
{
	UNIT *hNewItem;
	CLIENT *hClient;
	int nX, nY;
	DWORD dwFlags;

	hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, TRUE);
	nX = (int)UnitGetX(hItem);
	nY = (int)UnitGetY(hItem);
	StatsUnitAddValue(hNewItem, STATS_QUANTITY, nQuantity);
	if (!ITEMSModeFreeCursorItem(ptGame, hPlayer, hCursor))
		return 2;
	hClient = SUnitGetClient(hPlayer);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
	SCmdSendItemFromGrid(hClient, hVault, hItem, dwFlags);
	ITEMSModeRemoveGridItem(ptGame, hVault, hItem, FALSE);
	ITEMSDataSetPage(hNewItem, 255);
	if (!ITEMSModeSetHandItem(ptGame, hPlayer, hNewItem))
	{
#line 4774
		PLRMSG_HACK("bad stack message", __LINE__);
		return 3;
	}
	ITEMSDataSetPage(hNewItem, 0);
	if (!ITEMSModePlaceCursorItem(ptGame, hVault, hNewItem->dwId, nX, nY, FALSE, FALSE, NULL))
		return 2;
	hNewItem->dwFlags |= 4;
	UnitSetChanged(hVault, 1);
	INVENTORYAddDeltaNode(hVault->ptInventory, hNewItem);
	return 0;
}

int __fastcall PlrMsgOnGuildVaultSwap(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGVAULTSWAP *ptMsg;
	DWORD dwCursorId, dwItemId;
	void *hGuild;
	UNIT *hCursor, *hItem;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGVAULTSWAP)))
		return 3;
	ptMsg = (PLRMSGVAULTSWAP *)pMsg;
	dwCursorId = ptMsg->dwCursorId;
	dwItemId = ptMsg->dwItemId;
	if (ptMsg->bSubCmd >= PLRMSG_NUMVAULTCMDS)
	{
#line 4810
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	if (hPlayer->eType != UNIT_PLAYER)
	{
#line 4815
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	hGuild = GuildsGetData(ptGame);
	if (!hGuild)
	{
#line 4822
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	hCursor = SUnitFind(ptGame, UNIT_ITEM, dwCursorId);
	if (!hCursor)
		return 2;
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
		return 2;
	if (!PlrMsgIsCursorItem(ptGame, hPlayer, dwCursorId))
		return 1;
	switch (ptMsg->bSubCmd)
	{
	case 0:
	{
		UNIT *hVault, *hNewItem;
		CLIENT *hClient;
		DWORD dwFlags;

		hVault = SUnitFind(ptGame, UNIT_OBJECT, GuildsGetVaultUnitId(hGuild));
		if (!hVault)
		{
#line 4845
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, TRUE);
		hClient = SUnitGetClient(hPlayer);
		dwFlags = 0;
		ITEMSSetOrClearFlags(&dwFlags, 32, 1);
		ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
		SCmdSendItemFromGrid(hClient, hVault, hItem, dwFlags);
		ITEMSModeRemoveGridItem(ptGame, hVault, hItem, FALSE);
		ITEMSDataSetPage(hCursor, 0);
		if (!ITEMSModePlaceCursorItem(ptGame, hVault, hCursor->dwId, ptMsg->bX, ptMsg->bY, FALSE, FALSE, NULL))
			return 2;
		hCursor->dwFlags |= 4;
		UnitSetChanged(hVault, 1);
		INVENTORYAddDeltaNode(hVault->ptInventory, hCursor);
		ITEMSDataSetPage(hNewItem, 255);
		INVENTORYSetCursorItem(hPlayer->ptInventory, hNewItem);
		if (!ITEMSModeSetHandItem(ptGame, hPlayer, hNewItem))
		{
#line 4878
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		break;
	}
	case 1:
	{
		UNIT *hVault;
		int nItemQuantity;

		hVault = SUnitFind(ptGame, UNIT_OBJECT, GuildsGetVaultUnitId(hGuild));
		if (!hVault)
		{
#line 4889
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		nItemQuantity = StatsUnitGetValue(hItem, STATS_QUANTITY);
		if (nItemQuantity < (int)ITEMSGetTypeMaxStack(hItem))
			PlrMsgVaultStack(ptGame, hPlayer, hVault, hCursor, hItem, 1);
		break;
	}
	case 2:
	{
		UNIT *hVault, *hNewItem, *hNewCursor;
		CLIENT *hClient;
		DWORD dwFlags;
		int nCursorQuantity, nItemQuantity, nMax, nMove, nX, nY;

		hVault = SUnitFind(ptGame, UNIT_OBJECT, GuildsGetVaultUnitId(hGuild));
		if (!hVault)
		{
#line 4908
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, TRUE);
		ITEMSDataSetPage(hNewItem, 0);
		nCursorQuantity = StatsUnitGetValue(hCursor, STATS_QUANTITY);
		nItemQuantity = StatsUnitGetValue(hItem, STATS_QUANTITY);
		nMax = (int)ITEMSGetTypeMaxStack(hItem);
		if (nItemQuantity + nCursorQuantity <= nMax)
		{
			PlrMsgVaultStack(ptGame, hPlayer, hVault, hCursor, hItem, nCursorQuantity);
			break;
		}
		nX = (int)UnitGetX(hItem);
		nY = (int)UnitGetY(hItem);
		hNewCursor = ITEMSDuplicate(ptGame, hCursor, NULL, TRUE);
		nMove = nMax - nItemQuantity;
		StatsUnitAddValue(hNewItem, STATS_QUANTITY, nMove);
		StatsUnitAddValue(hNewCursor, STATS_QUANTITY, -nMove);
		if (!ITEMSModeFreeCursorItem(ptGame, hPlayer, hCursor))
			return 2;
		hClient = SUnitGetClient(hPlayer);
		dwFlags = 0;
		ITEMSSetOrClearFlags(&dwFlags, 32, 1);
		ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
		SCmdSendItemFromGrid(hClient, hVault, hItem, dwFlags);
		ITEMSModeRemoveGridItem(ptGame, hVault, hItem, FALSE);
		ITEMSDataSetPage(hNewItem, 255);
		if (!ITEMSModeSetHandItem(ptGame, hPlayer, hNewItem))
		{
#line 4955
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		ITEMSDataSetPage(hNewItem, 0);
		if (!ITEMSModePlaceCursorItem(ptGame, hVault, hNewItem->dwId, nX, nY, FALSE, FALSE, NULL))
			return 2;
		hNewItem->dwFlags |= 4;
		UnitSetChanged(hVault, 1);
		INVENTORYAddDeltaNode(hVault->ptInventory, hNewItem);
		INVENTORYSetCursorItem(hPlayer->ptInventory, hNewCursor);
		ITEMSDataSetPage(hNewCursor, 255);
		if (!ITEMSModeSetHandItem(ptGame, hPlayer, hNewCursor))
		{
#line 4977
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		break;
	}
	case 3:
	{
		UNIT *hVault, *hNewItem;
		CLIENT *hClient;
		DWORD dwFlags;
		int nX, nY;

		hVault = SUnitFind(ptGame, UNIT_OBJECT, GuildsGetTrophyCaseUnitId(hGuild));
		if (!hVault)
		{
#line 4989
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		if (((GAMEITEMSTXT *)ItemTblsGetItemStats(hCursor->dwClassId))->code != ITEMCODE_EAR)
			return 2;
		if (((GAMEITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->code != ITEMCODE_EAR)
			return 2;
		hNewItem = ITEMSDuplicate(ptGame, hItem, NULL, TRUE);
		nX = (int)UnitGetX(hItem);
		nY = (int)UnitGetY(hItem);
		hClient = SUnitGetClient(hPlayer);
		dwFlags = 0;
		ITEMSSetOrClearFlags(&dwFlags, 32, 1);
		ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
		SCmdSendItemFromGrid(hClient, hVault, hItem, dwFlags);
		ITEMSModeRemoveGridItem(ptGame, hVault, hItem, FALSE);
		ITEMSDataSetPage(hCursor, 0);
		if (!ITEMSModePlaceCursorItem(ptGame, hVault, hCursor->dwId, nX, nY, FALSE, FALSE, NULL))
			return 2;
		hCursor->dwFlags |= 4;
		UnitSetChanged(hVault, 1);
		INVENTORYAddDeltaNode(hVault->ptInventory, hCursor);
		ITEMSDataSetPage(hNewItem, 255);
		INVENTORYSetCursorItem(hPlayer->ptInventory, hNewItem);
		if (!ITEMSModeSetHandItem(ptGame, hPlayer, hNewItem))
		{
#line 5031
			PLRMSG_HACK("bad guild message", __LINE__);
			return 3;
		}
		break;
	}
	}
	GuildSetChanged(hGuild, 1);
	return 0;
}

int __fastcall PlrMsgOnGuildHallText(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	char *szText;

	if ((DWORD)nSize < 2 || (DWORD)nSize > sizeof(PLRMSGGUILDTEXT) || pMsg[0] != 87 || pMsg[nSize - 1])
		return 2;
	szText = ((PLRMSGGUILDTEXT *)pMsg)->szText;
	GuildsPost(ptGame, SUnitGetClient(hPlayer), szText);
	if (!GuildsGetHall(ptGame))
	{
#line 5085
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	GameForEachClient(ptGame, PlrMsgGuildTextEach, szText);
	return 0;
}

void __fastcall PlrMsgGuildTextEach(CLIENT *ptClient, void *pArg)
{
	UNIT *hPlayer, *hInteract;
	GAME *ptGame;

	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	ptGame = ClientGetGame(ptClient);
	if (!hPlayer)
		return;
	hInteract = SUnitGetInteractUnit(ptGame, hPlayer);
	if (hInteract == GuildsGetHall(ptGame))
		SCmdSendText(ptClient, (const char *)pArg);
}

int __fastcall PlrMsgOnStopNpc(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGNPCINTERACT *ptMsg;
	DWORD dwUnitType, dwUnitId, dwUnitX, dwUnitY;
	UNIT *hUnit;
	MONSTATSTXT *ptMonStats;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGNPCINTERACT)))
		return 3;
	ptMsg = (PLRMSGNPCINTERACT *)pMsg;
	dwUnitType = ptMsg->dwUnitType;
	dwUnitId = ptMsg->dwUnitId;
	dwUnitX = ptMsg->dwUnitX;
	dwUnitY = ptMsg->dwUnitY;
	if (dwUnitType >= NUM_UNIT_TYPES)
		return 2;
	hUnit = SUnitFind(ptGame, dwUnitType, dwUnitId);
	if (!hUnit)
		return 1;
	ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	if (ptMonStats && ptMonStats->bInteract && ptMonStats->bIsNPC)
	{
		if (hUnit->ptPath)
			PathClearSteps(hUnit->ptPath);
		EventAdd(ptGame, hUnit, 2, ptGame->nFrame + 1);
		EventAdd(ptGame, hUnit, 2, ptGame->nFrame + 8);
		AiSetParam(hUnit, 1, 40);
		AiSetParam(hUnit, 2, dwUnitX);
		AiSetParam(hUnit, 3, dwUnitY);
	}
	return 0;
}

int __fastcall PlrMsgOnGuildSetText(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGGUILDSET *ptMsg;
	void *hGuild;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGGUILDSET)))
		return 3;
	hGuild = GuildsGetData(ptGame);
	if (GuildsUnpackField(ClientGetGuildField(SUnitGetClient(hPlayer))) != GUILDRANK_LEADER)
	{
#line 5158
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	ptMsg = (PLRMSGGUILDSET *)pMsg;
	switch (ptMsg->bSubCmd)
	{
	case 0:
		ptMsg->szText[218] = 0;
		GuildSetWebLink(hGuild, ptMsg->szText);
		return 0;
	case 1:
		ptMsg->szText[256] = 0;
		GuildSetCharter(hGuild, ptMsg->szText);
		return 0;
	}
	return 2;
}

int __fastcall PlrMsgOnGuildSettings(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGGUILDSETTING *ptMsg;

	if (nSize != sizeof(PLRMSGGUILDSETTING))
		return 2;
	ptMsg = (PLRMSGGUILDSETTING *)pMsg;
	if (ptMsg->bCmd != 91)
		return 2;
	if (!GuildsGetData(ptGame))
		return 2;
	if (GuildsUnpackField(ClientGetGuildField(SUnitGetClient(hPlayer))) != GUILDRANK_LEADER)
	{
#line 5203
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	GuildSetEmblem(GuildsGetData(ptGame), ptMsg->bIcon, ptMsg->bColor1, ptMsg->bColor2);
	return 0;
}

int __fastcall PlrMsgOnGuildMember(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGGUILDMEMBER *ptMsg;
	void *hGuild, *hMember;
	int nRank;
	char *szName;
	PFNGUILDEVENT pfnGuildEvent;
	CLIENT *ptClient, *ptNext;
	GAMEPLAYERMSG tMsg;
	WORD wGuildField;

	if ((DWORD)nSize <= 6 || (DWORD)nSize > sizeof(PLRMSGGUILDMEMBER) || pMsg[0] != 92 || pMsg[nSize - 1])
		return 2;
	hGuild = GuildsGetData(ptGame);
	if (!hGuild)
		return 2;
	ptMsg = (PLRMSGGUILDMEMBER *)pMsg;
	nRank = ptMsg->nRank;
	wGuildField = ClientGetGuildField(SUnitGetClient(hPlayer));
	if (GuildsUnpackField(wGuildField) != GUILDRANK_LEADER)
	{
#line 5279
		PLRMSG_HACK("bad guild message", __LINE__);
		return 3;
	}
	szName = ptMsg->szName;
	hMember = (void *)GuildsListFindByName(hGuild, szName);
	if (!hMember)
		return 2;
	switch (ptMsg->bSubCmd)
	{
	case 0:
		if (nRank < 0 || nRank >= GUILDRANK_LEADER)
			return 2;
		GuildsSetMemberRank(hMember, nRank);
		if (ptEventCallbackTable->pfnGuildEvent)
			((PFNGUILDEVENT)ptEventCallbackTable->pfnGuildEvent)(GuildGetTag(hGuild), 0, szName, nRank);
lZero:
		return 0;
	case 1:
		if ((int)GuildsGetMemberRank(hMember) >= GUILDRANK_LEADER)
			return 2;
		GuildsListRemoveByName(hGuild, szName);
		if (ptEventCallbackTable->pfnGuildEvent)
			((PFNGUILDEVENT)ptEventCallbackTable->pfnGuildEvent)(GuildGetTag(hGuild), 1, szName, 0);
		ptClient = ClientsGetFirst(ptGame);
		if (!ptClient)
			goto lZero;
		for (; ptClient; ptClient = ptNext)
		{
			ptNext = ClientGetNext(ptClient);
			if (_stricmp(ClientGetName(ptClient), szName))
				continue;
			tMsg.bCmd = S2C_ROSTER_EVENT;
			tMsg.bEvent = 11;
			tMsg.bColor = 4;
			tMsg.dwArg = 0;
			tMsg.szAccount[0] = 0;
			SStrCopy(tMsg.szName, szName, sizeof(tMsg.szName));
			PlrMsgSendSystemMsgAll(ptGame, &tMsg);
			GameLeaveClient(ptClient, 11);
		}
		return 0;
	}
	return 2;
}

static const struct { int nChance; int nDelay; } sgatLongMoveDelays[3] = { { 50, 1500 }, { 25, 3000 }, { 25, 4500 } }; extern const int PLACEHOLDER_UnreferencedData_6fd596c8 = 3;

int __fastcall PlrMsgOnLongMove(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	PLRMSGXY *ptMsg;
	int nX, nY, nDistance;
	CLIENT *hClient;
	PATH *ptPath;
	DWORD dwCollisionMask, dwType, dwTargetX, dwTargetY;
	BYTE bDistMax;
	UNIT *hTarget;
	BOOL bReached;
	int nFrame;
	STATLIST *hStatList;
	GAMEROOM *dwRoom;
	int nDelay, nRoll, i;
	int nOldX, nOldY;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGXY)))
		return 3;
	ptMsg = (PLRMSGXY *)pMsg;
	nX = ptMsg->wX;
	nY = ptMsg->wY;
	hClient = SUnitGetClient(hPlayer);
#line 5461
	D2ASSERT(hClient);
	if ((SKILL *)UnitGetSkillThirdCached(hPlayer) || SUnitIsDead(hPlayer))
		return 0;
	nDistance = UnitUtilGetDistance(hPlayer, nX, nY);
	if (nDistance < PLRMSG_MINRANGE)
		return 0;
	if (StatsGetState(hPlayer, STATE_6C) || nDistance < PLRMSG_RUNRANGE || nDistance > PLRMSG_MAXRANGE)
	{
		if (SUnitGetTarget(ptGame, hPlayer))
			return 0;
		PlrModeStartXY(ptGame, hPlayer, NULL, hPlayer->dwMode == PMODE_RUN ? PMODE_RUN : PMODE_WALK, nX, nY, FALSE);
		return 0;
	}
	dwRoom = (GAMEROOM *)UnitGetPathRoom(hPlayer);
	if ((GAMEROOM *)DungeonFindRoomGame(dwRoom, nX, nY) && !StatsGetState(hPlayer, STATE_36) && !StatsGetState(hPlayer, STATE_6C))
	{
		ptPath = hPlayer->ptPath;
		dwCollisionMask = PathGetCollisionTestMask(ptPath);
		dwType = PathGetType(ptPath);
		bDistMax = PathGetDistMax(ptPath);
		hTarget = SUnitGetTarget(ptGame, hPlayer);
		dwTargetX = PathGetTargetX(ptPath);
		dwTargetY = PathGetTargetY(ptPath);
		PathSetCollisionTestMask(ptPath, 1033);
		PathSetType(ptPath, 15);
		PathSetDistMax(ptPath, 77);
		PathSetTargetCoord(ptPath, nX, nY);
		bReached = PathCompute(ptPath, hPlayer, 0);
		if (bReached)
			bReached = (DWORD)nX == PathGetStepX(ptPath)
				&& (DWORD)nY == PathGetStepY(ptPath);
		PathSetCollisionTestMask(ptPath, dwCollisionMask);
		PathSetType(ptPath, dwType);
		PathSetDistMax(ptPath, bDistMax);
		if (hTarget)
			PathSetTarget(ptPath, hTarget);
		else
			PathSetTargetCoord(ptPath, dwTargetX, dwTargetY);
		if (bReached)
		{
			nOldX = UnitGetX(hPlayer);
			nOldY = UnitGetY(hPlayer);
			if (SUnitMoveToRoom(ptGame, hPlayer, NULL, nX, nY, 0, 1))
			{
				ErrorManagerLogTo("SYNC", "[sSyncWarp] Player %s warped self from %d,%d to %d,%d", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName, nOldX, nOldY, nX, nY);
				ClientMarkLongMove(ptGame, hPlayer);
				nDelay = 125;
				if (ClientLongMovesFull(ptGame, hPlayer) && !ptGame->bGameType)
				{
					nRoll = SeedRand(&hPlayer->tSeed, 100);
					for (i = 0; i < 3; i++)
					{
						if (nRoll < sgatLongMoveDelays[i].nChance)
						{
							nDelay = sgatLongMoveDelays[i].nDelay;
							break;
						}
						nRoll -= sgatLongMoveDelays[i].nChance;
					}
					ErrorManagerLogTo("SYNC", "[sSyncWarp] Player %s has excess sync-warps - delay %d ticks", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName, nDelay);
				}
				nFrame = ptGame->nFrame + nDelay;
				StatsUnitSetActiveStateBit(hPlayer, STATE_6C, TRUE);
				hStatList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nFrame, hPlayer->eType, hPlayer->dwId);
				StatsSetListState(hStatList, STATE_6C);
				StatsSetListRemoveCallback(hStatList, PlrMsgStateEnd);
				StatsUnitLinkList(hPlayer, hStatList);
				EventAdd(ptGame, hPlayer, 12, nFrame);
				return 0;
			}
		}
	}
	SCmdSendUnit(hClient, S2C_UNIT_WARP, (BYTE)hPlayer->eType, hPlayer->dwId, (WORD)UnitGetX(hPlayer), (WORD)UnitGetY(hPlayer), 0);
	return 0;
}

int __fastcall PlrMsgOnSwitchWeapons(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	int nResult;

	if (!PlrMsgCheckSize(nSize, 1))
		return 3;
	if (!ptGame->fExpansion)
		return 3;
	if ((SKILL *)UnitGetSkillThirdCached(hPlayer) || SUnitIsDead(hPlayer))
		return 0;
	nResult = 0;
	if (!ITEMSModeSwitchWeapons(ptGame, hPlayer, &nResult) && nResult)
	{
		ErrorManagerLog("sWeaponSwap Cheat detected for player %s\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
#line 5528
		PLRMSG_HACK("itemsweaponswap", __LINE__);
		return 3;
	}
	return 0;
}

int __fastcall PlrMsgHirelingEquip(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, UNIT *hItem);

static inline int PlrMsgHirelingUnequip(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLoc)
{
	INVENTORY *pInventory;
	UNIT *hItem;
	UNIT *hCopy;

	pInventory = hPlayer->ptInventory;
	if (!ptGame->fExpansion || !hHireling->ptInventory || nLoc <= 0 || nLoc >= 11)
		return 3;
	hItem = (UNIT *)INVENTORYGetLocSlot(hHireling->ptInventory, nLoc);
	if (!hItem)
		return 2;
	if (hItem != (UNIT *)INVENTORYRemoveItem(hHireling->ptInventory, hItem))
		return 2;
	INVENTORYClearLocSlot(hHireling->ptInventory, nLoc);
	ITEMSModeRemoveEffects(ptGame, hItem, hHireling, FALSE, FALSE);
	ITEMSDataSetCmdFlags(hItem, 16, 1);
	INVENTORYAddDeltaNode(hHireling->ptInventory, hItem);
	UnitSetChanged(hHireling, 1);
	hCopy = ITEMSDuplicate(ptGame, hItem, hPlayer, TRUE);
	INVENTORYSetCursorItem(pInventory, hCopy);
	ITEMSModeSetHandItem(ptGame, hPlayer, hCopy);
	ITEMSDataSetFlags(hItem, 32, 1);
	ITEMSModeCheckEquipment(ptGame, hHireling, FALSE, FALSE);
	ITEMSModeRefreshItems(ptGame, hHireling, FALSE);
	return 0;
}

int __fastcall PlrMsgOnHirelingItem(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	WORD wLoc;
	UNIT *hHireling;
	UNIT *hItem;
	void *pInventory;
	BOOL fUsable;
	void *ptNode;
	int nFrame;

	if (!PlrMsgCheckSize(nSize, 3))
		return 3;
	if (!ptGame->fExpansion)
		return 3;
	wLoc = ((PLRMSGWORD *)pMsg)->wValue;
	if (PlayerIsBusy(hPlayer) && PlrTradeIsTrading(ptGame, hPlayer))
	{
		ErrorManagerLog("Player %s should be banned\n", ((PLRINFO *)UnitGetPlrInfo(hPlayer))->szName);
		return 3;
	}
	if ((SKILL *)UnitGetSkillThirdCached(hPlayer) || SUnitIsDead(hPlayer))
		return 0;
	hHireling = PlayerPetsFind(ptGame, hPlayer, 7, FALSE);
	if (!hHireling)
		return 0;
	if (!hPlayer->ptInventory)
		return 3;
	hItem = (UNIT *)INVENTORYGetCursorItem(hPlayer->ptInventory);
	if (!hItem)
	{
		if (wLoc <= 0)
			return 0;
		return PlrMsgHirelingUnequip(ptGame, hPlayer, hHireling, wLoc);
	}
	if (ITEMSGetTypeQuest(hItem))
		return 0;
	pInventory = hPlayer->ptInventory;
	if (ptGame->fExpansion)
	{
#line 5677
		if (!ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE))
			return 0;
#line 5680
		if (ITEMSDataTestFlagsDebug(hItem, 256, __LINE__, D2_THIS_FILE))
			return 0;
		if (ITEMSIsA(hItem, 76) || ITEMSIsA(hItem, 81) || ITEMSIsA(hItem, 80))
		{
			SkillsItemUseSpell(ptGame, hHireling, hItem, hItem, 0, 0);
			ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem);
			INVENTORYSetCursorItem(pInventory, 0);
		}
		else
		{
			fUsable = FALSE;
			if (ITEMSIsA(hItem, 3) || ITEMSIsA(hItem, 37))
				fUsable = TRUE;
			switch (hHireling->dwClassId)
			{
			case 271:
				if (ITEMSIsA(hItem, 27))
					fUsable = TRUE;
				break;
			case 338:
				if (ITEMSIsA(hItem, 33) || ITEMSIsA(hItem, 34))
					fUsable = TRUE;
				break;
			case 359:
				if (ITEMSIsA(hItem, 2))
					fUsable = TRUE;
				else if (ITEMSIsA(hItem, 30) && !ITEMSGetTypeTwoHanded(hItem))
					fUsable = TRUE;
				break;
			case 560:
				if (ITEMSIsA(hItem, 28) && !ITEMSGetTypeTwoHanded(hItem))
					fUsable = TRUE;
				if (ITEMSIsA(hItem, 71))
					fUsable = TRUE;
				break;
			case 561:
				if (ITEMSIsA(hItem, 30))
					fUsable = TRUE;
				if (ITEMSIsA(hItem, 71))
					fUsable = TRUE;
				break;
			}
			if (!fUsable || !ITEMSTestFitsInventorySpace(hItem, hHireling, 0, 0, 0, 0))
			{
				SUnitSetEvent(hHireling, 84, hPlayer);
				return 0;
			}
			if (PlrMsgHirelingEquip(ptGame, hPlayer, hHireling, hItem))
				SUnitSetEvent(hHireling, 86, hPlayer);
			else
			{
				SUnitSetEvent(hHireling, 85, hPlayer);
				return 0;
			}
		}
	}
	if (hHireling->ptChatNode)
		ChatNodeFree(ptGame->pMemPool, hHireling->ptChatNode);
	ptNode = (void *)ChatNodeNew(ptGame->pMemPool, "I can use that!", ptGame->nFrame);
	if (ptNode)
	{
		hHireling->ptChatNode = (CHATNODE *)ptNode;
		UnitRoomAddToChangedList(hHireling);
		hHireling->dwFlags0 |= 256;
		nFrame = (int)PathGetRawY(ptNode);
		if (ptGame->nFrame + 1 > nFrame)
			nFrame = ptGame->nFrame + 1;
		EventAdd(ptGame, hHireling, 6, nFrame);
	}
	return 0;
}

int __fastcall PlrMsgHirelingEquip(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, UNIT *hItem)
{
	INVENTORY *pInventory;
	BYTE bLoc1;
	BYTE bLoc2;
	UNIT *hOld;
	UNIT *hOther;
	int nLoc;
	UNIT *hCopy;
	int nResult;

	if (!ptGame->fExpansion)
		return 3;
	pInventory = hPlayer->ptInventory;
	if (!hHireling->ptInventory)
		hHireling->ptInventory = (INVENTORY *)INVENTORYCreate(hHireling->pMemPool, hHireling->dwId, 1, hHireling->dwClassId, 0);
	ITEMSGetTypeBodyLocs(hItem, &bLoc1, &bLoc2);
	hOld = (UNIT *)INVENTORYGetLocSlot(hHireling->ptInventory, bLoc1);
	hOther = (UNIT *)INVENTORYGetLocSlot(hHireling->ptInventory, bLoc2);
	if (hHireling->dwClassId == 359 && ITEMSIsA(hItem, 2))
	{
		hOld = hOther;
		nLoc = bLoc2;
	}
	else
		nLoc = bLoc1;
	if (hOld)
	{
		if (hOld != (UNIT *)INVENTORYRemoveItem(hHireling->ptInventory, hOld))
			return FALSE;
		INVENTORYClearLocSlot(hHireling->ptInventory, nLoc);
		ITEMSModeRemoveEffects(ptGame, hOld, hHireling, FALSE, FALSE);
		ITEMSDataSetCmdFlags(hOld, 16, 1);
		INVENTORYAddDeltaNode(hHireling->ptInventory, hOld);
		ITEMSDataSetFlags(hOld, 32, 1);
		UnitSetChanged(hHireling, 1);
	}
	hCopy = ITEMSDuplicate(ptGame, hItem, hHireling, TRUE);
	UnitSetMode(hCopy, 4);
	ITEMSModeEquipCursorItem(ptGame, hHireling, hCopy->dwId, (BYTE)nLoc, TRUE, &nResult);
	ITEMSModeFreeCursorItem(ptGame, hPlayer, hItem);
	INVENTORYSetCursorItem(pInventory, 0);
	if (hOld)
	{
		hOld = ITEMSDuplicate(ptGame, hOld, hPlayer, TRUE);
		INVENTORYSetCursorItem(pInventory, hOld);
		ITEMSModeSetHandItem(ptGame, hPlayer, hOld);
	}
	ITEMSModeCheckEquipment(ptGame, hHireling, FALSE, FALSE);
	ITEMSModeRefreshItems(ptGame, hHireling, FALSE);
	EventRemoveByType(ptGame, hHireling, 3);
	EventAdd(ptGame, hHireling, 3, ptGame->nFrame + 1);
	return TRUE;
}

int __fastcall sGridToBelt(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	DWORD dwItemId;
	GAMEPLAYERMSG tMsg;
	int i;
	UNIT *hItem;
	int nSlot;
	INVENTORY *hInventory;
	UNIT *hRemove;
	BYTE bPage;
	int nRecord;
	BYTE bWidth;
	BYTE bHeight;

	if (!PlrMsgCheckSize(nSize, sizeof(PLRMSGITEM)))
	{
		ErrorManagerLog("svalidatemessage failed for sGridToBelt()\n");
		return 3;
	}
	dwItemId = ((PLRMSGITEM *)pMsg)->dwItemId;
	if (!PlrMsgIsStoredItem(ptGame, hPlayer, dwItemId))
		return 1;
	if (INVENTORYGetCursorItem(hPlayer->ptInventory))
	{
		memset(&tMsg, 0, sizeof(tMsg));
		tMsg.bCmd = S2C_ROSTER_EVENT;
		tMsg.bColor = 1;
		tMsg.dwArg = 0;
		tMsg.bEvent = 14;
		SCmdSendSystemMsg(SUnitGetClient(hPlayer), (SCMDSYSTEMMSG *)&tMsg);
		return 2;
	}
	hItem = SUnitFind(ptGame, UNIT_ITEM, dwItemId);
	if (!hItem)
		return 2;
	if (!ITEMSGetTypeBelt(hItem))
		return 2;
	if (ITEMSDataGetPage(hItem))
	{
		ErrorManagerLog("Tried to remove item from non-main page\n");
		return 3;
	}
	nSlot = 0;
	if (!INVENTORYFindBeltSlot(hPlayer->ptInventory, hItem, &nSlot) || nSlot < 0)
		return 0;
	if (!PlayerInteract(ptGame, hPlayer, (DWORD)hItem))
		return 0;
	hInventory = hPlayer->ptInventory;
#line 5907
	D2ASSERT(hInventory);
	if (ITEMSDataGetPage(hItem))
		return 2;
	if (hItem->dwMode)
		return 2;
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 5916
	D2ASSERT(hRemove);
	D2ASSERT(hItem == hRemove);
	bPage = ITEMSDataGetPage(hItem);
	nRecord = UnitGetInvRecordIndex(hPlayer, bPage, ptGame->fExpansion);
	INVENTORYRemoveItemAt(hInventory, UnitGetX(hItem), UnitGetY(hItem), nRecord, 0, bPage);
	ITEMSDataSetPreviousPage(hItem, bPage);
	ITEMSDataSetPage(hItem, 255);
	SCmdSendItemFromGrid(SUnitGetClient(hPlayer), hPlayer, hItem, 0);
	UnitSetMode(hItem, 4);
	hItem->dwFlags0 &= ~2;
#line 5933
	ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
	if (INVENTORYPlaceBeltItem(hInventory, hItem, nSlot))
	{
		ITEMSDataSetPage(hItem, 255);
		if (INVENTORYAddItem(hInventory, hItem, 2))
		{
			UnitSetMode(hItem, 2);
			SCmdSendItemToBelt(SUnitGetClient(hPlayer), hPlayer, hItem, 0);
		}
	}
	UnitSetChanged(hPlayer, 1);
	return 0;
}

static const PLRMSGCHART sgcptIncomingMessageChart[PLRMSG_NUMCOMMANDS] =
{
	{ NULL },
	{ PlrMsgOnWalkToXY },
	{ PlrMsgOnWalkToUnit },
	{ PlrMsgOnRunToXY },
	{ PlrMsgOnRunToUnit },
	{ PlrMsgOnLeftSkillAtXY },
	{ PlrMsgOnLeftSkillAtUnitGo },
	{ PlrMsgOnLeftSkillAtUnit },
	{ PlrMsgOnLeftSkillAtXYAgain },
	{ PlrMsgOnLeftSkillAtUnitGoAgain },
	{ PlrMsgOnLeftSkillAtUnitAgain },
	{ PlrMsgOnEmpty },
	{ PlrMsgOnRightSkillAtXY },
	{ PlrMsgOnRightSkillAtUnitGo },
	{ PlrMsgOnRightSkillAtUnit },
	{ PlrMsgOnRightSkillAtXYAgain },
	{ PlrMsgOnRightSkillAtUnitGoAgain },
	{ PlrMsgOnRightSkillAtUnitAgain },
	{ PlrMsgOnClearStateBit },
	{ PlrMsgOnInteract },
	{ PlrMsgOnUnitText },
	{ PlrMsgOnChat },
	{ PlrMsgOnInteractWithFlag },
	{ PlrMsgOnDropCursorItem },
	{ sInsertItemGrid },
	{ sRemoveItemGrid },
	{ sinsertitembody },
	{ sInsertItemBodyRmvOpp },
	{ PlrMsgOnRemoveItemBodyLoc },
	{ sSwapItemBody },
	{ sDoubleSwapItemBody },
	{ sSwapItemGrid },
	{ sUseItemGridXY },
	{ PlrMsgOnItemStack },
	{ sRemoveStackItem },
	{ sInsertItemBelt },
	{ sRemoveItemBelt },
	{ sSwapItemBelt },
	{ sUseItemBeltXY },
	{ sUseItemAction },
	{ PlrMsgOnInsertItemItemInventory },
	{ PlrMsgOnAddScrollToBook },
	{ PlrMsgOnAddTransmogrifyBox },
	{ PlrMsgOnIgnored },
	{ PlrMsgOnInvalid },
	{ PlrMsgOnInvalidUnselectUnit },
	{ PlrMsgCmdNone },
	{ PlrMsgOnThreatTell },
	{ PlrMsgOnThreatDrop },
	{ PlrMsgOnQuestMonsterMessage },
	{ PlrMsgOnNpcBuy },
	{ PlrMsgOnNpcSell },
	{ PlrMsgOnNpcRepairAll },
	{ PlrMsgOnNpcRepairItem },
	{ PlrMsgOnNpcHire },
	{ PlrMsgOnIdentify },
	{ PlrMsgOnNpcInteract },
	{ PlrMsgOnNpcBuyHeal },
	{ PlrMsgOnAddStatPoint },
	{ PlrMsgOnAddSkillPoint },
	{ PlrMsgOnSelectSkill },
	{ PlrMsgOnCloseDoor },
	{ PlrMsgOnQuestUseItem },
	{ PlrMsgOnChatSound },
	{ PlrMsgOnQuestsRequest },
	{ PlrMsgOnRestartInTown },
	{ PlrMsgCmdNone },
	{ PlrMsgCmdNone },
	{ PlrMsgOnUseObject },
	{ PlrMsgOnSetWarp },
	{ PlrMsgOnHirelingAttack },
	{ PlrMsgOnHirelingMove },
	{ PlrMsgOnClearBusy },
	{ PlrMsgOnWaypointTravel },
	{ NULL },
	{ PlrMsgOnMarkUnitChanged },
	{ PlrMsgOnTransmogrify },
	{ PlrMsgOnClearIntroduced },
	{ NULL },
	{ PlrMsgOnTradeCommand },
	{ PlrMsgOnDropGold },
	{ PlrMsgOnSetHotkey },
	{ PlrMsgOnConvert },
	{ PlrMsgOnStartRunning },
	{ PlrMsgOnStopRunning },
	{ PlrMsgOnGuildVaultItem },
	{ PlrMsgOnGuildVaultSwap },
	{ PlrMsgOnGuildHallText },
	{ PlrMsgOnSetQuestFlag },
	{ PlrMsgOnStopNpc },
	{ PlrMsgOnGuildSetText },
	{ PlrMsgOnGuildSettings },
	{ PlrMsgOnGuildMember },
	{ PlrMsgOnPartyCmdWithByte },
	{ PlrMsgOnPartyCmd },
	{ PlrMsgOnLongMove },
	{ PlrMsgOnSwitchWeapons },
	{ PlrMsgOnHirelingItem },
	{ PlrMsgOnReviveHireling },
	{ sGridToBelt },
};

int __fastcall PlrMsgHandleCommand(GAME *ptGame, UNIT *hPlayer, BYTE *pMsg, int nSize)
{
	BYTE bCmd;
	BOOL bRefused;

	bRefused = TRUE;
	bCmd = pMsg[0];
	if (!bCmd || bCmd >= PLRMSG_NUMCOMMANDS)
	{
#line 6114
		PLRMSG_HACK("client sent an invalid client command", __LINE__);
		return 3;
	}
	if (!sgcptIncomingMessageChart[bCmd].pfnProcess)
	{
#line 6119
		PLRMSG_HACK("client sent an invalid client command", __LINE__);
		return 3;
	}
	switch (bCmd)
	{
	case 20:
	case 21:
	case 60:
	case 67:
		bRefused = FALSE;
		break;
	case 65:
		if (hPlayer->dwMode == PMODE_DEAD)
			bRefused = FALSE;
		break;
	case 32:
	case 38:
		bRefused = !PlrCanBeInterrupted(hPlayer, TRUE, FALSE);
		break;
	default:
		bRefused = !PlrCanBeInterrupted(hPlayer, TRUE, TRUE);
		break;
	}
	hPlayer->dwKeptCmdPending = 0;
	if (!(bRefused)) {
		ptGame->dwMessageTick = AsyncDataGetTime();
#line 6190
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgcptIncomingMessageChart[bCmd].pfnProcess), "sgcptIncomingMessageChart[bCmd].pfnProcess");
		return sgcptIncomingMessageChart[bCmd].pfnProcess(ptGame, hPlayer, pMsg, nSize); }
	return 0;
}

void __fastcall PlrMsgSendKilled(GAME *ptGame, UNIT *hKiller, UNIT *hDead)
{
	GAMEPLAYERMSG tMsg;
	char szKiller[16];
	UNIT *hOwner;
	char *szName;
	WORD wUniqueId;

#line 6207
	D2ASSERT(UnitGetType (hDead) == UNIT_PLAYER);
	if (hKiller && hKiller->eType == UNIT_MONSTER)
	{
		hOwner = AiGetOwner(hKiller);
		if (hOwner && hOwner->eType == UNIT_PLAYER)
			hKiller = hOwner;
	}
	tMsg.bCmd = S2C_ROSTER_EVENT;
	tMsg.bEvent = 6;
	tMsg.bColor = 4;
	tMsg.dwArg = hKiller->dwClassId;
	tMsg.bSubKind = (BYTE)hKiller->eType;
	tMsg.szAccount[0] = 0;
	szName = ClientGetName(SUnitGetClient(hDead));
	if (SStrLen(szName))
		SStrCopy(tMsg.szName, szName, sizeof(tMsg.szName));
	else
		tMsg.szName[0] = 0;
	switch (hKiller->eType)
	{
	case UNIT_PLAYER:
		SStrCopy(szKiller, ClientGetName(SUnitGetClient(hKiller)), sizeof(szKiller));
		if (SStrLen(szKiller))
			SStrCopy(tMsg.szAccount, szKiller, sizeof(tMsg.szAccount));
		break;
	case UNIT_MONSTER:
		wUniqueId = MonsterUniqueGetId(((MONSTERDATA *)hKiller->uTypeData)->ptUnique);
		if (wUniqueId >= 65469)
			*(WORD *)tMsg.szAccount = wUniqueId;
		break;
	}
	PlrMsgSendSystemMsgAll(ptGame, &tMsg);
}

void __fastcall PlrMsgSetSaveEnabled(DWORD dwEnabled)
{
	gdwPlrSaveEnabled = dwEnabled;
}
