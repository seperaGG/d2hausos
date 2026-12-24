#ifndef D2RE_D2CLIENT_H
#define D2RE_D2CLIENT_H

#include <windows.h>
#ifndef WM_MOUSEWHEEL
#define WM_MOUSEWHEEL	522
#endif
#ifndef WM_XBUTTONDOWN
#define WM_XBUTTONDOWN	523
#endif
#include "D2ThisCall.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "FogImports.h"
#include "D2CommonFog.h"
extern "C" DWORD __fastcall FogOrdinal10227(void);
#define FogIsExpansion() \
	((BOOL)FogOrdinal10227())
#include "StormAllImports.h"
#include "D2Common.h"
#include "D2WinTypes.h"
#include "Game.h"
#include "Archive.h"
#include "D2WinImports.h"
#include "D2gfxImports.h"
#include "D2soundImports.h"
#include "D2LangImports.h"
#include "D2MCPClientImports.h"
#include "D2NetImports.h"
#include "D2CMPImports.h"
#include "D2CommonImports.h"
#include "D2gameImports.h"

#define GFXUTILDoesUnitUseComponent GfxUtil100d2e70_ex
#define GFXUTILGetOverlayAnimLength GfxUtil100d5060_9rm

#define APPMODE_CONTINUE	0
#define APPMODE_LAST		12
#define APPMODE_STACK_SIZE	5
enum
{
	APPMODE_EXIT = 1,
	APPMODE_GAME = 2,
	APPMODE_START = 3,
	APPMODE_CLOSE = 4,
	APPMODE_JOIN = 5,
	APPMODE_LEAVE = 6
};

typedef int (__fastcall *PFNAPPMODE)(void);
typedef BOOL (__fastcall *PFNCLIENTSTART)(void);
typedef int (__fastcall *PFNCLIENTRUN)(INIT_PARAMS *ptParams);

struct _CLIENTINT
{
 	PFNCLIENTRUN	pfnRun;
};

struct CLIENTCMDARG
{
 	DWORD		unobserved_00[6];
 	const char	*pszValue;
};

typedef BOOL (__stdcall *PFNCLIENTCMDOPTION)(CLIENTCMDARG *ptArg, DWORD dwArg);

struct CLIENTCMDOPTION
{
 	DWORD		dwFlags;
 	int			nId;
 	const char	*pszName;
 	PFNCLIENTCMDOPTION	pfnCallback;
};

typedef BOOL (__stdcall *PFNLNGLOAD)(DWORD dwId, char *pszBuffer, int nSize);

typedef void (__stdcall *PFNCLIENTMSG)(_PARAMS *ptMsg);

enum
{
	CLIENTMSG_MESSAGE = 0,
	CLIENTMSG_COMMAND = 1,
	CLIENTMSG_KEYUP = 2,
	CLIENTMSG_KEYDOWN = 3
};

struct CLIENTMSGHANDLER
{
 	DWORD		dwType;
 	DWORD		dwId;
 	PFNCLIENTMSG	pfnHandler;
};

typedef BOOL (__stdcall *PFNCLIENTIDLE)(DWORD dwCount);

struct VIDEOENTRY
{
 	int			nId;
 	const char	*pszFile;
 	BYTE		fLocal;
 	BYTE		bSizedName;
 	BYTE		unobserved_0a[2];
};

typedef void (__fastcall *PFNGAMEDRAW)(DWORD dwArg);
typedef void (__fastcall *PFNGAMEOPTION)(INIT_PARAMS *ptParams);

struct CLIENTGAMEDATA
{
 	int			nDrawMode;
 	PFNGAMEDRAW	pfnDraw;
 	DWORD		dwMemPool;
 	DWORD		dwTickNow;
 	DWORD		dwTickFrame;
 	DWORD		dwDrawCount;
 	DWORD		dwFrame;
 	DWORD		dwTickPing;
 	DWORD		dwTickPingSent;
 	DWORD		dwPing;
 	int			nFps;
 	int			nDrawn;
 	int			nSkippedFps;
 	int			nSkipped;
 	DWORD		dwTickFps;
 	DWORD		dwTickLatenessGrace;
 	DWORD		unobserved_40;
 	DWORD		field_44;
 	DWORD		dwTickTileClickWait;
 	DWORD		dwPingCount;
 	DWORD		dwPingMean;
 	DWORD		adwPingReply[8];
 	DWORD		dwGuildData;
 	BOOL		fExpansion;
};

struct GAME1012EE00
{
 	DWORD		dwSeed;
 	DWORD		dwObjectSeed;
};
typedef void (__stdcall *PFNHELLFATAL)(DWORD dwFile, DWORD dwLine, DWORD dwExpression);
struct TEXTLINE
{
 	const WCHAR	*pwszText;
 	TEXTLINE	*ptNext;
};

#pragma pack(push, 1)
struct CHATCOMMAND
{
 	const char	*pszName;
 	WORD		wKind;
 	DWORD		dwNameFollows;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct GUILDEMBLEMICON
{
 	int			nX;
 	int			nY;
 	BYTE		bColor1;
 	BYTE		bColor2;
 	DWORD		dwIcon;
 	DWORD		dwChosen;
 	DWORD		field_12;
 	HCELFILE	hCelFile;
};

struct GUILDEMBLEMSWATCH
{
 	int			nX;
 	int			nY;
 	BYTE		bColor;
 	DWORD		dwChosenColor1;
 	DWORD		dwChosenColor2;
 	DWORD		dwIndex;
};
#pragma pack(pop)

#define NUM_CMDS			57
#define NUM_CMD_MAPPINGS	114
#define CMD_KEY_NONE		65535

#pragma pack(push, 1)
struct CMDMAPPING
{
 	int			eCmd;
 	WORD		wKey;
 	DWORD		dwBinding;
};
#pragma pack(pop)

typedef void (__cdecl *PFNCMDKEY)(void);

struct CLIENTGAMEDATATBL
{
	CLIENTGAMEDATATBL();
	~CLIENTGAMEDATATBL();
 	BYTE		unobserved_00[104];
};
struct GAMESLIDE
{
 	DWORD		dwTick;
 	HCELFILE	hCelFile;
 	BYTE		bAct;
 	BYTE		unobserved_09[3];
 	const char	*pszFile;
};

struct BNCHATEVENT
{
 	int			nKind;
 	DWORD		unobserved_04[5];
 	char		szName[464];
};

struct CLIENTCOMINT
{
 	void		(__fastcall *pfnSetParams)(void *pParams);
 	DWORD		unobserved_00[4];
 	BOOL		(__fastcall *field_10)(const char *pszText);
 	DWORD		unobserved_14[3];
 	DWORD		(__fastcall *field_20)(DWORD *pdwFlag, BNCHATEVENT *ptEvent);
 	DWORD		unobserved_24[29];
 	DWORD		(__cdecl *field_98)(void);
};

struct GAMEINT1012EDC4
{
 	void		(__fastcall *pfnSetParams)(void *pParams);
 	DWORD		unobserved_00[12];
 	void		(__fastcall *field_30)(const char *pszGameName, BYTE *pbArg1, BYTE *pbArg2);
 	DWORD		unobserved_34[9];
 	DWORD		(__cdecl *field_58)(void);
};

#define SPOTTIMING_MAX		22500
struct SPOTTIMING
{
 	int			anTime[9];
};

#define RECORDS_PER_HOLDER	500
struct RECORD
{
 	int			nFrame;
 	DWORD		dwMsg;
 	DWORD		dwWParam;
 	DWORD		dwLParam;
};
struct RECORDHOLDER
{
 	RECORD		atRecords[RECORDS_PER_HOLDER];
 	int			nRecords;
 	int			nRecordReadCurr;
 	RECORDHOLDER	*ptNext;
};
struct RECORDFILEHEADER
{
 	DWORD		dwVersion;
 	int			nHolders;
 	int			nRecords;
 	int			nFrames;
 	DWORD		dwSeed;
};
#define NUM_SCMDS		167

typedef void (__fastcall *PFNSCMD)(BYTE *pbCmd);
typedef void (__fastcall *PFNSCMDUNIT)(UNIT *ptUnit, BYTE *pbCmd);
struct SCMDSTRUCT
{
 	PFNSCMD		pfProcess;
 	int			nCmdSize;
 	PFNSCMDUNIT	pfProcessUnit;
};

#pragma pack(push, 1)
struct SPktHdr
{
 	WORD		wSize;
};
#pragma pack(pop)

struct UNITPACKETS
{
 	int			nTotal;
 	int			nUsed;
 	DWORD		field_08;
 	BYTE		*pbData;
};

#define NUM_OVERLAY_CLASSES	293

struct UNITMODEARGS
{
 	DWORD		field_00;
 	DWORD		field_04;
 	DWORD		field_08;
 	DWORD		field_0c;
 	int			field_10;
 	DWORD		field_14;
 	DWORD		dwHitClass;
};

struct PLAYERMOUSE
{
 	DWORD		dwFlags;
 	UNIT		*hUnit;
 	UNIT		*hSelected;
 	DWORD		dwX;
 	DWORD		dwY;
 	DWORD		dwMoveCmd;
 	DWORD		dwUnitCmd;
 	DWORD		dwSkill;
};

struct PLAYERHEADER
{
 	BYTE		unobserved_00[38];
 	BYTE		abComponentGfx[16];
 	BYTE		abComponentColors[16];
 	BYTE		unobserved_46[66];
};

struct CUNITNEWARGS
{
 	DWORD		dwId;
 	DWORD		dwClassId;
 	DWORD		dwX;
 	DWORD		dwY;
 	DWORD		dwFlags;
 	DWORD		dwPlayerId;
 	DWORD		dwMode;
};

struct CMISSILEARGS;
typedef void (__fastcall *PFNMISSILEMADE)(UNIT *ptMissile, DWORD dwModifyArg);
struct CMISSILEARGS
{
 	DWORD		dwFlags;
 	UNIT		*hSource;
 	UNIT		*hSpawnLocation;
 	UNIT		*hTarget;
 	DWORD		dwMissile;
 	int			nX;
 	int			nY;
 	int			nDX;
 	int			nDY;
 	DWORD		dwFallHeight;
 	int			nVelocity;
 	int			nLevel;
 	int			nSubLoops;
 	DWORD		field_34;
 	DWORD		field_38;
 	int			nStartFrame;
 	int			nActivate;
 	DWORD		field_44;
 	int			nRange;
 	DWORD		dwField4cNew;
 	PFNMISSILEMADE	pfnModify;
 	DWORD		dwModifyArg;
};

struct SKILLFINDTARGET
{
 	DWORD		dwFlags;
 	UNIT		*hUnit;
 	DWORD		dwUnitId;
 	DWORD		field_0c;
 	DWORD		dwCollisionMask;
 	int			nRange;
 	int			nX;
 	int			nY;
};

struct UNITFINDARGS
{
 	DWORD		dwFlags;
 	DWORD		field_04;
 	UNIT		*hExcluded;
 	int			nX;
 	int			nY;
 	int			nDistance;
 	int			nMaxMatches;
 	int			nMatches;
 	void		*pFieldPair;
 	void		*pfnFind;
 	BYTE		unobserved_28[56 - 40];
};
struct UNITFINDDATA
{
 	void		*pPool;
 	UNIT		**phUnitsArray;
 	void		*hRoom;
 	void		*pfnUnitTest;
 	DWORD		dwData;
 	DWORD		dwFlags;
 	int			nNumUnits;
 	DWORD		nMaxUnits;
 	int			nX;
 	int			nY;
 	int			nRadius;
};

struct ROSTERPETARGS
{
 	DWORD		field_00;
 	DWORD		field_04;
 	DWORD		field_08;
};

struct ROSTERPET
{
 	int			nClassId;
 	int			nKind;
 	DWORD		dwUnitId;
 	DWORD		dwOwnerId;
 	DWORD		dwLevelId;
 	DWORD		field_14;
 	DWORD		field_18;
 	DWORD		dwLifePercent;
 	DWORD		fGone;
 	ROSTERPETARGS	tInfo;
 	struct ROSTERPET	*ptNext;
};

struct AUTOMAPCELL
{
 	DWORD		dwFromFile;
 	short		sCelNum;
 	short		sPixelX;
 	short		sPixelY;
 	short		sBalence;
 	struct AUTOMAPCELL	*ptLess;
 	struct AUTOMAPCELL	*ptMore;
};

struct AUTOMAPBLOCK
{
 	AUTOMAPCELL	atCell[512];
 	struct AUTOMAPBLOCK	*ptNext;
};
struct AUTOMAPLEVEL
{
 	DWORD		dwLayer;
 	DWORD		dwMapStyle;
 	AUTOMAPCELL	*ptFloorCells;
 	AUTOMAPCELL	*ptWallCells;
 	AUTOMAPCELL	*ptUnitCells;
 	AUTOMAPCELL	*ptExtraCells;
 	struct AUTOMAPLEVEL	*ptNext;
};

struct AUTOMAPSAVE
{
 	DWORD		dwLayer;
 	DWORD		dwMapStyle;
 	DWORD		dwObjectSeed;
 	DWORD		dwFloorSize;
 	DWORD		dwWallsSize;
 	DWORD		dwUnitsSize;
 	DWORD		dwExtraSize;
 	WORD		*apwCells[4];
};

struct AUTOMAPHEAD
{
 	DWORD		dwVersion;
 	int			nNextSlot;
 	DWORD		adwSlotSeeds[4];
};

struct AUTOMAPPAIR
{
 	int			nCelNum;
 	int			nGroup;
};

struct AUTOMAPDRAW
{
 	HCELFILE	hCelFile;
 	int			nLeft;
 	int			nRight;
 	int			nTop;
 	int			nBottom;
 	int			nFadeOffsetX;
 	int			nFadeOffsetY;
};

typedef BOOL (__fastcall *PFNSKILLSTART)(UNIT *ptUnit, int nLevel);
typedef void (__fastcall *PFNSKILLDO)(UNIT *ptUnit, int nLevel);
typedef void (__fastcall *PFNSKILLPASSON)(UNIT *ptUnit, int nSkillId, int nLevel);
typedef void (__fastcall *PFNSKILLSTATE)(UNIT *ptUnit);

struct SKILLCHART
{
 	PFNSKILLSTART	pfnStart;
 	PFNSKILLDO	pfnDo;
};

struct SKILLRANGE
{
 	int			nFirst;
 	int			nCount;
};

struct SKILLCLASS
{
 	DWORD		dwStartSound;
 	int			nOverlay;
 	PFNSKILLSTART	pfnStart;
 	DWORD		dwMissile;
 	PFNSKILLDO	pfnDo;
};

struct SKILLLEAPSTEP
{
 	int			nLimit;
 	int			nSlope;
 	int			nBase;
};

struct PATHPOINT
{
 	WORD		wX;
 	WORD		wY;
};

struct SKILLSTATEDO
{
 	int			nState;
 	PFNSKILLSTATE	pfnDo;
};

struct BITBUFFER
{
 	BYTE		unobserved_00[16];
};

#pragma pack(push, 1)
struct SCMD_01
{
 	BYTE		bCmd;
 	BYTE		bDifficulty;
 	DWORD		dwArenaFlags;
};

struct SCMD_03
{
 	BYTE		bCmd;
 	BYTE		bAct;
 	DWORD		dwSeed;
 	WORD		wLevelId;
 	DWORD		dwObjectSeed;
};

struct SCMD_07
{
 	BYTE		bCmd;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bLevelId;
};

struct SCMD_09
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		bClassId;
 	WORD		wX;
 	WORD		wY;
};

struct SCMD_0A
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
};

struct SCMD_0C
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		bMode;
 	BYTE		field_07;
 	BYTE		field_08;
};

struct SCMD_0D
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		bMode;
 	WORD		field_07;
 	WORD		field_09;
 	BYTE		field_0b;
 	BYTE		bLife;
};

struct SCMD_0E
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		bMode;
 	BYTE		field_07;
 	DWORD		field_08;
};

struct SCMD_0F
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		bMode;
 	WORD		field_07;
 	WORD		field_09;
 	BYTE		field_0b;
 	WORD		wX;
 	WORD		wY;
};

struct SCMD_10
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		bMode;
 	BYTE		field_07;
 	DWORD		field_08;
 	WORD		wX;
 	WORD		wY;
};

struct SCMD_11
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		bOverlay;
 	BYTE		bFrames;
};

struct SCMD_12
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		abStates[20];
};

struct SCMD_13
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	DWORD		dwState;
 	DWORD		field_0a;
};

struct SCMD_14
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	DWORD		dwState;
 	DWORD		field_0a;
 	DWORD		field_0e;
};

struct SCMD_15
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		field_0a;
};

struct SCMD_16ENTRY
{
 	BYTE		bType;
 	DWORD		dwId;
 	WORD		wX;
 	WORD		wY;
};

struct SCMD_16
{
 	BYTE		abHeader[3];
 	BYTE		bNumUpdates;
 	SCMD_16ENTRY		atUpdates[1];
};

struct SCMD_17
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		field_06;
 	BYTE		bMode;
 	WORD		wX;
 	WORD		wY;
};

struct SCMD_18DATA
{
 	BYTE		bCmd;
 	WORD		wHitpoints;
 	WORD		wMana;
 	WORD		wStamina;
 	BYTE		bHpRegen;
 	BYTE		bManaRecovery;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bDeltaX;
 	BYTE		bDeltaY;
};

struct SCMD_95DATA
{
 	BYTE		bCmd;
 	WORD		wHitpoints;
 	WORD		wMana;
 	WORD		wStamina;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bDeltaX;
 	BYTE		bDeltaY;
};

struct SCMD_96DATA
{
 	BYTE		bCmd;
 	WORD		wStamina;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bDeltaX;
 	BYTE		bDeltaY;
};

struct SCMD_19
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bStat;
 	DWORD		dwValue;
};

struct SCMD_1A
{
 	BYTE		bCmd;
 	BYTE		bType;
 	BYTE		bRemove;
 	DWORD		dwId;
 	WORD		wSkillId;
 	BYTE		field_09;
 	BYTE		bBonus;
 	BYTE		field_0b;
};

struct SCMD_1C
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		bLeft;
 	WORD		wSkillId;
 	DWORD		dwItemId;
};

struct SCMD_1F
{
 	BYTE		bCmd;
 	BYTE		bKind;
 	BYTE		unobserved_02;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		bColor;
 	BYTE		unobserved_09;
 	char		szName[16];
 	char		szText[256];
};

struct SCMD_20
{
 	BYTE		bCmd;
 	BYTE		bKind;
 	DWORD		dwId;
 	BYTE		field_06;
 	BYTE		unobserved_07;
 	BYTE		field_08;
 	BYTE		unobserved_09;
 	WORD		wString;
 	BYTE		unobserved_0c[28];
};

struct SCMD_53
{
 	BYTE		bCmd;
 	BYTE		bKind;
 	BYTE		bColor;
 	DWORD		dwArg;
 	BYTE		bWhat;
 	char		szName[16];
 	union
	{
		char		szName2[16];
		WORD		wClass;
	} u18;
};

struct SCMD_21
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		field_06;
 	BYTE		abQuests[96];
};

struct SCMD_22
{
 	BYTE		bCmd;
 	BYTE		abQuestRecord[96];
};

struct SCMD_23
{
 	BYTE		bCmd;
 	BYTE		unobserved_01;
 	BYTE		bResult;
 	BYTE		unobserved_03[4];
 	DWORD		dwItemId;
 	BYTE		unobserved_0b[4];
};

struct SCMD_25
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	WORD		wEvent;
};

struct SCMD_ITEM
{
 	BYTE		bCmd;
 	BYTE		field_01;
 	BYTE		bBodyLoc;
 	BYTE		bPage;
 	BYTE		bModType;
 	WORD		wVersion;
 	WORD		wDurability;
 	WORD		wMaxDurability;
 	DWORD		dwItemId;
 	WORD		wClass;
 	WORD		wX;
 	WORD		wY;
 	DWORD		dwQuantity;
 	WORD		wUniqueOrSetRow;
 	WORD		wLevelId;
 	WORD		wMagicSuffix;
 	WORD		wMagicPrefix;
 	DWORD		dwFlags;
 	DWORD		dwInitSeed;
 	DWORD		dwSeedValue;
 	BYTE		bOwnerType;
 	BYTE		bMode;
 	DWORD		dwOwnerId;
 	BYTE		field_07;
 	char		field_32[16];
};

struct SCMD_TRADEITEM
{
 	BYTE		bCmd;
 	BYTE		field_01;
 	BYTE		bBodyLoc;
 	BYTE		bPage;
 	BYTE		bModType;
 	WORD		wField05New;
 	WORD		wDurability;
 	WORD		wMaxDurability;
 	DWORD		dwItemId;
 	WORD		wClass;
 	WORD		wX;
 	WORD		wY;
 	DWORD		dwQuantity;
 	WORD		wUniqueOrSetRow;
 	WORD		wLevelId;
 	WORD		wMagicSuffix;
 	WORD		wMagicPrefix;
 	DWORD		dwFlags;
 	DWORD		dwInitSeed;
 	DWORD		dwSeedValue;
};

struct SCMD_37
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	BYTE		bGate;
 	BYTE		bStat;
 	DWORD		dwValue;
};

struct SCMD_38
{
 	BYTE		bCmd;
 	BYTE		bSpellIcon;
 	DWORD		dwItemId;
 	WORD		wSkillId;
};

struct SCMD_39
{
 	BYTE		bCmd;
 	DWORD		dwItemId;
 	DWORD		dwMask;
 	DWORD		dwSet;
};

struct SCMD_3B
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
};

struct SCMD_40
{
 	BYTE		bCmd;
 	BYTE		bType;
 	BYTE		bField02New;
 	DWORD		dwId;
 	BYTE		field_06[4];
};

struct SCMD_45
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	WORD		wSkillId;
 	BYTE		bSkillLevel;
 	BYTE		bTargetType;
 	DWORD		dwTargetId;
 	WORD		field_0e;
};

struct SCMD_46
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	WORD		field_06;
 	BYTE		field_08;
 	WORD		field_09;
 	WORD		field_0b;
 	WORD		field_0d;
};

struct SCMD_47
{
 	BYTE		bCmd;
 	WORD		wNameString;
 	DWORD		dwSeed;
};

struct SCMD_49
{
 	BYTE		bCmd;
 	WORD		wKind;
 	WORD		awArg[6];
};

struct SCMD_4A
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	WORD		wClassId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bMode;
 	BYTE		field_0d;
};

struct SCMD_4C
{
 	BYTE		bCmd;
 	DWORD		dwCycle;
 	DWORD		dwAngle;
 	BYTE		bAlt;
};

struct SCMD_4E
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	WORD		wClassId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bLife;
 	BYTE		bMode;
};

struct SCMD_4F
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	WORD		wClassId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bLife;
 	BYTE		bMode;
 	WORD		wFlags;
 	DWORD		dwPlayerId;
 	WORD		wNameNumber;
 	BYTE		abComponentVariations[16];
 	BYTE		abUniqueMods[9];
};

struct SCMD_50
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bType;
 	WORD		wNameNumber;
 	WORD		wUniqueMods01;
 	WORD		wUniqueMod2;
 	WORD		wChampion;
};

struct SCMD_51
{
 	BYTE		bCmd;
 	DWORD		dwObjectId;
 	BYTE		bKind;
 	BYTE		bResult;
};

struct SCMD_52
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bClassId;
 	BYTE		abName[16];
 	WORD		wX;
 	WORD		wY;
};

struct SCMD_54
{
 	BYTE		abHeader[3];
 	DWORD		dwUnitId;
 	BYTE		bClassId;
 	BYTE		abName[16];
 	WORD		wLevel;
 	WORD		wParty;
 	WORD		field_1a;
 	WORD		wButton;
 	WORD		field_1e;
 	char		szText[1];
};

struct SCMD_55
{
 	BYTE		bCmd;
 	DWORD		field_01;
};

struct SCMD_56
{
 	BYTE		bCmd;
 	BYTE		field_01[4];
};

struct SCMD_59
{
 	BYTE		bCmd;
 	BYTE		bFlags;
 	BYTE		bLevelId;
 	DWORD		dwPortalId;
};

struct CMSG_NAMED
{
 	BYTE		bCmd;
 	BYTE		bKind;
 	BYTE		field_02;
 	BYTE		abText[256];
 	char		szName[16];
};

struct SCMD_5B
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
 	BYTE		field_06;
};

struct SCMD_5C
{
 	BYTE		bCmd;
 	DWORD		dwObjectId;
 	BYTE		abWaypointHistory[16];
};

struct SCMD_5E
{
 	BYTE		bCmd;
 	DWORD		dwUnitId;
 	WORD		field_05;
};

struct SCMD_60
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bMode;
 	WORD		wX;
 	WORD		wY;
 	BYTE		field_0a;
 	BYTE		bHitClass;
 	BYTE		field_0c;
 	char		field_0d;
 	BYTE		field_0e;
};

struct SCMD_61
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bMode;
 	WORD		wX;
 	WORD		wY;
 	BYTE		field_0a;
 	DWORD		field_0b;
 	BYTE		field_0f;
 	BYTE		bHitClass;
 	BYTE		field_11;
 	char		field_12;
 	BYTE		field_13;
};

struct SCMD_62
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bMode;
 	WORD		field_06;
 	WORD		field_08;
 	BYTE		field_0a;
 	BYTE		field_0b;
};

struct SCMD_63
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bMode;
 	BYTE		field_06;
 	DWORD		field_07;
 	BYTE		field_0b;
};

struct SCMD_64
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bMode;
 	WORD		field_06;
 	WORD		field_08;
 	BYTE		field_0a;
 	BYTE		field_0b;
 	WORD		wX;
 	WORD		wY;
};

struct SCMD_MONMODE7
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		field_09;
};

struct SCMD_65
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bMode;
 	BYTE		field_06;
 	DWORD		field_07;
 	BYTE		field_0b;
 	WORD		wX;
 	WORD		wY;
};

struct SCMD_66
{
 	BYTE		bCmd;
 	DWORD		field_01;
 	WORD		wMissile;
 	DWORD		dwX;
 	DWORD		dwY;
 	DWORD		dwTargetX;
 	DWORD		dwTargetY;
 	WORD		wRangeLeft;
 	BYTE		bLinkedUnitType;
 	DWORD		dwLinkedUnitId;
 	BYTE		bLevel;
 	BYTE		field_1f[2];
};

struct SCMD_67
{
 	BYTE		bCmd;
 	BYTE		bGate;
 	DWORD		dwId;
 	DWORD		dwDeadBodyId;
};

struct SCMD_68
{
 	BYTE		bCmd;
 	DWORD		dwUnitId;
 	WORD		wParty;
 	WORD		wLevel;
 	WORD		field_09;
 	WORD		wButton;
};

struct SCMD_69
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
};

struct SCMD_6C
{
 	BYTE		bCmd;
 	BYTE		bOwnOffer;
 	DWORD		dwGold;
};

struct SCMD_6D
{
 	BYTE		bCmd;
 	BYTE		bAdd;
 	BYTE		bPetType;
 	WORD		wClassId;
 	DWORD		dwOwnerId;
 	DWORD		dwId;
};

struct SCMD_6E
{
 	BYTE		bCmd;
 	BYTE		bKey;
 	BYTE		bSkillId;
 	BYTE		bHand;
 	DWORD		dwOwner;
};

struct SCMD_6F
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
};

struct SCMD_70
{
 	BYTE		bCmd;
 	BYTE		bOwnerType;
 	DWORD		dwOwnerId;
 	DWORD		dwItemId;
 	DWORD		dwAction;
 	DWORD		dwFlagValue;
};

struct SCMD_72
{
 	BYTE		bCmd;
 	BYTE		bIsPlayer;
 	BYTE		bLife;
 	DWORD		dwId;
 	WORD		wLevelId;
};

struct SCMD_74
{
 	BYTE		bCmd;
 	BYTE		bPetType;
 	WORD		wClassId;
 	DWORD		dwOwnerId;
 	DWORD		dwId;
 	DWORD		field_0c;
 	DWORD		field_10;
};

struct SCMD_75
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	char		szName[16];
 	DWORD		dwObjectIdA;
 	DWORD		dwObjectIdB;
};

struct SCMD_76
{
 	BYTE		bCmd;
 	BYTE		field_01[4];
 	WORD		wOffset;
 	WORD		wChunkSize;
 	WORD		wTotalSize;
 	BYTE		abChunk[1];
};

struct SCMD_77
{
 	BYTE		bCmd;
 	BYTE		bCounter;
 	BYTE		abData[1];
};

struct SCMD_79
{
 	BYTE		bCmd;
 	WORD		wOffset;
 	WORD		wLength;
 	WORD		wTotal;
 	BYTE		abData[1];
};

struct SCMD_7A
{
 	BYTE		bCmd;
 	BYTE		abText[1];
};

struct SCMD_7D
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwId;
};

struct SCMD_7E
{
 	BYTE		bCmd;
 	DWORD		dwUnitId;
 	BYTE		bButton;
};

struct SCMD_7F
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	DWORD		dwOtherId;
 	WORD		wFlags;
};

struct SCMD_81
{
 	BYTE		bCmd;
 	BYTE		bAdd;
 	DWORD		dwId;
 	DWORD		dwBodyId;
};

struct SCMD_83
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	DWORD		dwX;
 	DWORD		dwY;
};

struct SCMD_84
{
 	BYTE		bCmd;
 	BYTE		unobserved_01;
 	WORD		awClass[12];
};

struct SCMD_86
{
 	BYTE		bCmd;
 	DWORD		dwId;
 	BYTE		bDelta;
 	BYTE		bElemType;
 	BYTE		bSkillPage;
};

struct SCMD_87ENTRY
{
 	WORD		wSkillId;
 	BYTE		bLevel;
};

struct SCMD_87
{
 	BYTE		bCmd;
 	BYTE		bNumSkills;
 	DWORD		dwId;
 	SCMD_87ENTRY		atSkills[1];
};
struct INVWEAPONCLASS
{
 	int			nType;
 	WORD		wString;
};

#pragma pack(pop)

#define GT_SINGLE_PLAYER	0
#define CUNIT_TYPES			6
#define CUNIT_LISTS			128

#define CUnitRow(aptTable, eTOU)	(&(aptTable)[(eTOU) << 7])
#define CUnitNext(ptUnit)	((UNIT *)(ptUnit)->ptListNext)

enum
{
	CUNITFLAG_02 = 2,
	CUNITFLAG_04 = 4,
	CUNITFLAG_20 = 32,
	CUNITFLAG_DEAD = 65536,
	CUNITFLAG_CLIENTID = 2097152,
	CUNITFLAG_400000 = 4194304
};

typedef void (__fastcall *PFNCUNIT)(UNIT *ptUnit);
typedef BOOL (__fastcall *PFNCUNITSELECT)(UNIT *hControlUnit, UNIT *ptUnit);

struct CUNITSELECT
{
 	DWORD		dwClass;
 	DWORD		dwSkill;
 	PFNCUNITSELECT	pfnTest;
};

struct CUNITBOX
{
 	int			nLeft;
 	int			nBottom;
 	int			nRight;
 	int			nTop;
};

struct CMONUNIQUE
{
 	int			nCrittersAsked;
 	WORD		wUniqueId;
 	WORD		wFlags;
 	DWORD		adwMods[9];
};

struct CMONUNIQUEROLL
{
 	int			nKind;
 	DWORD		unobserved_04[5];
 	int			nLife;
 	int			nDefense;
 	int			nLevel;
 	int			nDamageMin;
 	int			nDamageMax;
 	int			nHireSpecial;
 	int			nSkillLevel;
 	int			nCost;
 	DWORD		unobserved_38;
};

struct CMONAI
{
 	int			nWaitCounter;
 	DWORD		field_04;
 	DWORD		field_08;
 	DWORD		dwPlayerId;
 	DWORD		field_10;
};

struct CMONSTERDATA
{
 	WORD		wFlags;
 	WORD		wszName[100];
 	WORD		unobserved_ca;
 	CMONUNIQUE	*ptUnique;
 	CMONAI		*ptAi;
};
#define CMonsterData(ptUnit)	((CMONSTERDATA *)(ptUnit)->uTypeData)

struct MONMODEINFO
{
 	DWORD		dwMoveType;
 	DWORD		dwAnimType;
 	DWORD		dwEndType;
};
struct PLRMODEINFO
{
 	DWORD		dwMoveType;
 	DWORD		dwAnimType;
 	int			nEndType;
};
struct MONMODECMD
{
 	DWORD		dwMode;
 	DWORD		dwMoveOffset;
};
typedef void (__fastcall *PFNUNIQUEMOD)(UNIT *ptUnit, DWORD eMod, BOOL fUnique);
#define NUM_UNIQUEMODS		43
#define MODE_MISSILEFIRE	4
struct MONVOICE
{
 	DWORD		dwSound;
 	DWORD		field_04;
 	DWORD		dwCycleBaseSound;
 	DWORD		field_0c;
 	DWORD		dwLastSound;
 	DWORD		dwLastSoundFrame;
};
typedef DWORD (__fastcall *PFNMISSILEFIND)(UNIT *ptUnit, UNIT *ptOther, DWORD dwContext1, DWORD dwContext2);

struct MONUNIQUE100B4080
{
 	WORD		wNameString;
 	WORD		unobserved_02;
 	DWORD		dwSeed;
 	DWORD		unobserved_08[2];
};

#define NUM_PETICONS		16

typedef struct INVNAMEDVALUE INVNAMEDVALUE;
struct INVNAMEDVALUE
{
 	WORD		wString;
 	WORD		field_02;
 	WORD		field_04;
};

typedef struct INVSPELLROW INVSPELLROW;
struct INVSPELLROW
{
 	DWORD		dwSpellOffset;
 	DWORD		dwPoints;
 	BOOL		field_08;
};

#pragma pack(push, 1)
typedef struct INVTAB INVTAB;
struct INVTAB
{
 	int			nX;
 	int			nY;
 	WORD		wString;
 	DWORD		dwSelected;
 	DWORD		dwEnabled;
};

typedef struct INVPAGETAB INVPAGETAB;
struct INVPAGETAB
{
 	DWORD		dwEnabled;
 	DWORD		dwPressed;
 	WORD		wString;
 	DWORD		dwInventoryMode;
 	WORD		wFrame;
 	DWORD		dwCursorFrame;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct WPTAB
{
 	BYTE		fInit;
 	int			nFirst;
 	int			nLast;
        BYTE            bMin;
 	BYTE		bMax;
};

struct WPENTRY
{
 	DWORD		dwLevel;
 	BYTE		fActive;
};
#pragma pack(pop)

struct WPSLOT
{
 	int			nIconX;
 	int			nIconY;
 	int			nTextX;
 	int			nTextY;
 	int			nX;
 	int			nY;
};

#pragma pack(push, 1)
struct CMDROW
{
 	DWORD		dwCommand;
 	WORD		wString;
 	DWORD		dwReserved;
};

struct CMDBUTTON
{
 	WORD		wString;
 	void (__fastcall *pfnPressed)(void);
 	DWORD		dwColour;
 	int			nLeft;
 	int			nRight;
 	int			nTop;
 	int			nBottom;
};
#pragma pack(pop)

struct PLAYERLISTNODE
{
 	DWORD		dwId;
 	DWORD		dwFlags;
 	struct PLAYERLISTNODE	*ptNext;
};

struct PLAYERLISTINFO
{
 	PLAYERLISTNODE	*ptFirst;
};

#define INVALID_PLAYER_ID	0xFFFFFFFFu
#define PARTYBUTTON_NONE	1

struct ROSTERBODY
{
 	DWORD		dwUnitId;
 	struct ROSTERBODY	*ptNext;
};

struct ROSTERINFO
{
 	char		szName[16];
 	DWORD		dwUnitId;
 	DWORD		dwLifePercent;
 	int			nSortKey;
 	int			nClassId;
 	WORD		wLevel;
 	WORD		wParty;
 	DWORD		dwLevelId;
 	DWORD		dwX;
 	DWORD		dwY;
 	DWORD		eButton;
 	PLAYERLISTINFO	*ptPlayerList;
 	ROSTERBODY	*ptBodyList;
 	DWORD		dwObjectIdA;
 	DWORD		dwObjectIdB;
 	WORD		field_44;
 	char		szBracedText[4];
 	char		field_4a[28];
 	char		szDisplayName[26];
 	struct ROSTERINFO	*ptNext;
};

struct ROSTERGROUP
{
 	WORD		wParty;
 	WORD		field_02;
 	ROSTERINFO	*ptRosterList;
 	struct ROSTERGROUP	*ptNext;
};

typedef void (__fastcall *PFNPLRSTATESET)(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
typedef void (__fastcall *PFNPLRSTATEEND)(UNIT *ptUnit, DWORD nState);

struct PLRSTATE
{
 	int			nOverlay1;
 	int			nOverlay2;
 	int			nStartOverlay;
 	int			nStat;
 	PFNPLRSTATESET	pfnSet;
 	PFNPLRSTATEEND	pfnEnd;
 	DWORD		field_18;
 	DWORD		dwSound;
};
#define NUM_PLRSTATES		160
#define UNIT_STATE_BLOCKS	5

#define QUEST_NUMCLASS		37
#define NUM_UI				38

#define D2_BREAKPOINT()		__asm int 3

#define D2GameCountPlayers(wGameId) \
	(((int (__stdcall *)(WORD))GameCountPlayers)((WORD)(wGameId)))
#define D2LangStrNewTableArchive(hArchive, pszLanguage) \
	(((DWORD (__fastcall *)(DWORD, const char *))StrNewTableRaw)((DWORD)(hArchive), (pszLanguage)))
struct OBJECTSTXT;
struct SHRINESTXT;

#define UnitGetClass(hUnit)	((hUnit)->dwClassId)
#define NUM_OBJECTMODES		8
#define OBJECTCLASS_TOWNPORTAL			59
#define OBJECTCLASS_PORTALPERMANENT		60

struct COBJECTDATA
{
 	OBJECTSTXT	*ptObjectTxt;
 	BYTE		field_04;
 	BYTE		bFlags;
 	BYTE		unobserved_06[2];
 	SHRINESTXT	*ptShrineData;
 	DWORD		unobserved_0c;
 	DWORD		field_10;
 	DWORD		field_14;
 	DWORD		unobserved_18[4];
 	char		szName[16];
};

typedef BYTE (__fastcall *ptClientObjectProcess)(UNIT *ptUnit);
typedef void (__fastcall *PFNSHRINEINIT)(UNIT *ptUnit, SHRINESTXT *ptShrineData);
typedef void (__fastcall *PFNSHRINEUSE)(UNIT *ptUnit, UNIT *ptPlayer, SHRINESTXT *ptShrineData);

struct SHRINECHART
{
 	PFNSHRINEINIT	pfnInit;
 	PFNSHRINEUSE	pfnUse;
 	DWORD		dwOverlay;
 	DWORD		dwOverlay2;
 	DWORD		dwSound;
};

struct MONKEYVALUE
{
 	DWORD		dwValue;
 	WORD		wKey;
 	WORD		unobserved_06;
};

typedef void (__fastcall *PFNITEMSTAT)(UNIT *ptUnit);
struct ITEMSTATFN
{
 	int			nStat;
 	PFNITEMSTAT	pfn04;
 	PFNITEMSTAT	pfn08;
};

struct ITEMSOUND
{
 	DWORD		dwSound;
 	DWORD		dwDelay;
};

struct VIEWNODE
{
 	DWORD		dwFlags;
 	int			nX;
 	int			nY;
 	void		*pTileOrUnit;
 	struct VIEWNODE	*ptNext;
};

struct VIEWFRAME
{
 	DWORD		dwFlags;
 	struct VIEWNODE	atNodes[3000];
 	DWORD		dwNumNodes;
 	int			nFirstTileX;
 	int			nFirstTileY;
 	struct VIEWCELL	*pSquares;
 	DWORD		dwNumSquares;
 	DWORD		dwSquareSide;
};

void __stdcall ParticleCreateOnUnit(UNIT *ptUnit);
void __stdcall ParticleDestroyOnUnit(UNIT *ptUnit);
int __stdcall ParticleGetScreenX(UNIT *ptUnit);
int __stdcall ParticleGetScreenY(UNIT *ptUnit);
int __stdcall ParticleGetScreenHeight(UNIT *ptUnit);
int __stdcall ParticleGetAcrossWhole(UNIT *ptUnit);
int __stdcall ParticleGetDownWhole(UNIT *ptUnit);
int __stdcall ParticleGetBounces(UNIT *ptUnit);
void __stdcall ParticleSetBounce(UNIT *ptUnit, int nBounces, int nKeeps);
int __stdcall ParticleGetUpWhole(UNIT *ptUnit);
int __stdcall ParticleGetUp(UNIT *ptUnit);
void __stdcall ParticleSetPlace(UNIT *ptUnit, int nX, int nY, int nZ);
void __stdcall ParticleSetSpeed(UNIT *ptUnit, DWORD dwSpeedX, DWORD dwSpeedY, DWORD dwSpeedZ, DWORD dwWhole);
void __stdcall ParticleSetAcceleration(UNIT *ptUnit, DWORD dwAccelX, DWORD dwAccelY, DWORD dwAccelZ, DWORD dwWhole);
void __stdcall ParticleSetEnd(UNIT *ptUnit, DWORD dwEndX, DWORD dwEndY, DWORD dwEndZ, DWORD dwWhole);
DWORD __fastcall ParticleSetNoStepLimit(UNIT *ptUnit);
void __stdcall ParticleUpdate(UNIT *ptUnit);
void __fastcall ParticleSetFall(UNIT *ptUnit, DWORD dwHeight, DWORD dwSteps);
DWORD __stdcall ParticleSetEnded(UNIT *ptUnit);
void __stdcall ParticleSetResumed(UNIT *ptUnit);
BOOL __stdcall ParticleTestActive(UNIT *ptUnit);
void __fastcall ParticleSetEndFromBelow(UNIT *ptUnit, DWORD dwFromBelow);

struct CLIENTVIEW
{
 	DWORD		dwFlags;
 	RECT		tRect;
 	RECT		tRect2New;
 	int			nX;
 	int			nY;
 	BYTE		**pGouraudTblX;
 	BYTE		*pGouraudTblY;
 	BYTE		*pGouraudTblXVal;
 	struct VIEWFRAME	tFrame;
 	int			nViewTilesAcross;
 	int			nViewTilesDown;
};

struct VIEWCELL
{
 	DWORD		field_00;
 	BYTE		unobserved_04[4];
 	int			nTileX;
 	int			nTileY;
 	struct VIEWNODE	*field_10;
 	struct VIEWNODE	*ptWallNodes;
 	struct VIEWNODE	*ptUnitNodes;
 	struct VIEWNODE	*ptAboveFloorNodes;
 	struct VIEWNODE	*ptBeforeFloorNodes;
};

struct PALSHIFT
{
 	int			nCode;
 	BYTE		aabShift[8][256];
 	BYTE		aabShiftAlt[8][256];
 	struct PALSHIFT	*ptNext;
};

struct PALSHIFTCLASS
{
 	int			nCode;
 	struct PALSHIFT	*ptShift;
};

struct LIGHT
{
 	DWORD		eUnitType;
 	DWORD		dwUnitId;
 	BYTE		fClientId;
 	BYTE		unobserved_09[3];
 	int			nType;
 	int			nX;
 	int			nY;
 	int			nRadius;
 	int			nTargetRadius;
 	DWORD		dwEnded;
 	BYTE		bIntensity;
 	BYTE		bRed;
 	BYTE		bGreen;
 	BYTE		bBlue;
 	LIGHT		*ptNext;
 	BOOL		fStaticValid;
 	int			*pnStaticMap;
};

struct LIGHTCELL
{
 	DWORD		dwBlocked;
 	BYTE		bLight;
 	BYTE		bRed;
 	BYTE		bGreen;
 	BYTE		bBlue;
};

struct WALLPLACE
{
 	int			nX;
 	int			nY;
};

struct TILEVERTEX
{
 	int			nLight;
 	BYTE		bRed;
 	BYTE		bGreen;
 	BYTE		bBlue;
 	BYTE		unobserved_07;
 	int			nScreenX;
 	int			nScreenY;
};

struct GFXCOUNTERS
{
 	DWORD		dwFloorBytes;
 	DWORD		field_04;
 	DWORD		dwFloorMisses;
 	DWORD		dwSubtileBytes;
 	DWORD		field_10;
 	DWORD		dwSubtileMisses;
 	DWORD		adwSpriteBytes[3];
 	DWORD		field_24[3];
 	DWORD		adwSpriteMisses[3];
 	DWORD		unobserved_3c[3];
 	DWORD		adwSpriteAccesses[3];
 	DWORD		unobserved_54[3];
 	DWORD		field_60[3];
};

struct GFXOVERLAY;
struct GFXCOFDATA;
struct PARTICLE;

#define NUM_COMPONENTS		16
#define OVERLAY_TIMED		1

struct GFXCOFNODE
{
 	DWORD		dwMode;
 	DWORD		dwWClassToken;
 	GFXCOFDATA	*ptCofData;
 	DWORD		unobserved_0c;
 	GFXCOFNODE	*ptNext;
};

struct GFXCOFDATA
{
 	GFXCOFDATA	*ptNext;
 	DWORD		dwFlags;
 	DWORD		dwSize;
 	char		szFileName[8];
 	BYTE		*lpbData;
};

struct GFXCOFLAYER
{
 	BYTE		bComponent;
 	BYTE		bShadow;
 	BYTE		bSelectable;
 	BYTE		bHasDrawMode;
 	BYTE		bDrawMode;
 	char		szWClass[4];
};

struct GFXCOFHEADER
{
 	BYTE		bNumLayers;
 	BYTE		bNumFrames;
 	BYTE		bNumDirections;
 	BYTE		unobserved_03[5];
 	int			nLeft;
 	int			nRight;
 	int			nTop;
 	int			nBottom;
 	BYTE		unobserved_18[4];
 	GFXCOFLAYER	atLayers[1];
};

struct GFXCLASSSETS
{
 	DWORD		adwLoaded[20];
 	DWORD		adwRequested[20];
};

struct GFXCOFHASH
{
 	BOOL		fLoaded;
 	BYTE		*lpbFileData;
 	DWORD		dwFileSize;
 	GFXCOFDATA	*aptCofData[512];
};
struct GFXOVERLAY
{
 	DWORD		eType;
 	int			eClass;
 	int			field_08;
 	int			nSecondClass;
 	int			nNextState;
 	int			nAnimRate;
 	int			nAnimPos;
 	int			nAnimLength;
 	DWORD		dwXoffset;
 	DWORD		dwYoffset;
 	DWORD		dwLoopWaitTime;
 	DWORD		dwUpdateTick;
 	DWORD		dwLoopEndTick;
 	DWORD		dwPreDraw;
 	int			nState;
 	DWORD		dwShown;
 	LIGHT		*ptLight;
 	BYTE		unobserved_44[96];
 	GFXOVERLAY	*ptNext;
};

struct PARTICLE
{
 	DWORD		dwFlags;
 	int			nX;
 	int			nY;
 	int			nZ;
 	int			nSpeedX;
 	int			nSpeedY;
 	int			nSpeedZ;
 	int			nAccelX;
 	int			nAccelY;
 	int			nAccelZ;
 	int			nEndX;
 	int			nEndY;
 	int			nEndZ;
 	int			nScreenX;
 	int			nScreenY;
 	int			nScreenHeight;
 	int			nBounces;
 	int			nBounceKeepPercent;
 	int			nSteps;
};

struct GFXCOMPONENT
{
 	BYTE		bLoaded;
 	BYTE		unobserved_01;
};
struct GFXINFO
{
 	GFXCOMPONENT	atComponent[20];
 	GFXCOFNODE	*ptCofNode;
 	GFXOVERLAY	*ptOverlay;
 	PARTICLE	*ptParticle;
 	DWORD		dwFirstShift;
 	DWORD		dwShift;
};

#define NUM_CURSORS			7
typedef void (__cdecl *PFNCURSORDRAW)(void);
struct CURSORDATA
{
 	BOOL		fAnimated;
 	BOOL		fLoop;
 	int			nFrames;
 	int			nFrameStep;
 	BOOL		fPressAnim;
 	PFNCURSORDRAW	pfnDraw;
 	const char	*pszName;
};

#define gdwBitMasks			FoggdwBitMasks

#define UiWidgetAlloc(nSize) \
	(SMemAlloc(nSize, "new", -1, 0))
#define UiWidgetFree(pMemory) \
	{ if (pMemory) SMemFree(pMemory, "delete", -1, 0); }
#ifndef D2RE_PLACEMENT_NEW
#define D2RE_PLACEMENT_NEW
inline void * __cdecl operator new(unsigned int nSize, void *pMemory) { return pMemory; }
inline void __cdecl operator delete(void *, void *) { }
#endif
#ifndef D2RE_NO_PROGRAM_NEW
inline void __cdecl operator delete(void *pMemory) { if (pMemory) SMemFree(pMemory, "delete", -1, 0); }
inline void * __cdecl operator new(unsigned int nSize) { return SMemAlloc(nSize, "new", -1, 0); }
#endif
typedef BOOL (__fastcall *PFNUIWIDGET)(void);

extern "C" int __cdecl _purecall(void);
typedef int (__cdecl *PFNPURECALL)(void);
struct UIWIDGET
{
	virtual ~UIWIDGET() = 0;
	virtual void Draw(void) = 0;
	virtual DWORD OnMouseWheel(_PARAMS *ptMsg) = 0;
	virtual int OnMouseDown(_PARAMS *ptMsg) = 0;
	virtual int OnMouseUp(_PARAMS *ptMsg) = 0;
	virtual DWORD OnMouseMove(_PARAMS *ptMsg) = 0;
	virtual DWORD OnChar(_PARAMS *ptMsg) = 0;
	virtual int OnArrowUp(_PARAMS *ptMsg) = 0;
	virtual int OnArrowDown(_PARAMS *ptMsg) = 0;
	virtual int OnArrowRight(_PARAMS *ptMsg) = 0;
	virtual int OnArrowLeft(_PARAMS *ptMsg) = 0;
	virtual int GetSelection(void) = 0;
};

struct SpinnerImplementation;

struct SpinnerWrapper : UIWIDGET
{
	SpinnerWrapper(int nX, int nY, DWORD dwSideBySide, PFNUIWIDGET pfnAnswer);
	virtual ~SpinnerWrapper();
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
	virtual DWORD GetStep(DWORD dwArg);
 	DWORD		field_04;
 	SpinnerImplementation	*ptInner;
};

struct EditBoxImplementation;

typedef BOOL (__fastcall *PFNEDITBOXKEY)(EditBoxImplementation *ptBox, _PARAMS *ptMsg);

struct EditBoxWrapper : UIWIDGET
{
	EditBoxWrapper(int nX, int nY, int nWidth, int nLines, DWORD dwMax, DWORD dwMaxLength, PFNUIWIDGET pfnAnswer, DWORD dwFont);
	void SetKeyFilter(PFNEDITBOXKEY pfnFilter);
	virtual ~EditBoxWrapper();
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
	virtual DWORD Nothing(DWORD dwArg);
	virtual DWORD SetText(DWORD dwArg);
	virtual DWORD SetValue(DWORD dwArg);
	virtual DWORD GetText(DWORD dwArg);
	virtual DWORD SetWidth(DWORD dwArg);
	virtual DWORD SetKeyRepeat(DWORD dwArg);
	virtual DWORD SetDigitsOnly(DWORD dwArg);
 	DWORD		field_04;
 	EditBoxImplementation	*ptInner;
};

struct ButtonImplementation;

struct ButtonWrapper : UIWIDGET
{
	ButtonWrapper(int nX, int nY, DWORD dwKind, PFNUIWIDGET pfnAnswer);
	virtual ~ButtonWrapper();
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
 	DWORD		field_04;
 	ButtonImplementation	*ptInner;
};

struct ListBoxImplementation;

struct ListBoxWrapper : UIWIDGET
{
	ListBoxWrapper(int nX, int nY, int nWidth, int nHeight, int nGap, DWORD dwColour, DWORD dwFont, PFNUIWIDGET pfnAnswer, BYTE bScaled = FALSE);
	virtual ~ListBoxWrapper();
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
	virtual void AddEntry(const WORD *pwszText1, const WORD *pwszText2, const WORD *pwszText3, const WORD *pwszText4, const WORD *pwszText5, const WORD *pwszText6, DWORD dwValue, DWORD dwColour, BOOL fListColour, DWORD dwFont);
	virtual DWORD GetEntryValue(DWORD dwLine);
	virtual DWORD GetNumEntries(void);
	virtual void RemoveAllEntries(void);
 	DWORD		field_04;
 	ListBoxImplementation	*ptInner;
};

#define MAX_DIALOG_LINES		10
#define DIALOG_MAX_WIDTH		(gnScreenWidth - 80)
#define DIALOG_MAX_HEIGHT		(gnScreenHeight - 98)
#define FONTCOLOR_BLUE			3
#define DIALOG_HIGHLIGHT_COLOR	1

struct DIALOGLINE
{
 	WCHAR		wszText[120];
 	int			nHeight;
 	int			nX;
 	int			nWidth;
 	DWORD		field_fc;
 	DWORD		dwFont;
 	DWORD		dwColor;
 	PFNUIWIDGET	pfnAnswer;
 	BOOL		bSelectable;
};

struct DIALOGWIDGET
{
 	UIWIDGET	*ptWidget;
 	DIALOGWIDGET	*pNext;
};

struct DIALOG
{
 	DWORD		dwTick;
 	DWORD		unobserved_04;
 	HCELFILE	hBackground;
 	BOOL		fHasBackground;
 	DWORD		dwButtonDown;
 	DWORD		dwTopByUnselectable;
 	DWORD		dwTakeChars;
 	DWORD		dwNoCancelKey;
 	DWORD		dwTakeGameKeys;
 	int			nAnchorX;
 	int			nAnchorY;
 	int			nLeft;
 	int			nTop;
 	int			nWidth;
 	int			nHeight;
 	DWORD		unobserved_3c[2];
 	int			nHighlightLine;
 	int			nPointerLine;
 	int			nSelectableLines;
 	int			NumLines;
 	DWORD		dwDrawCount;
 	BOOL		bAutoSize;
 	DWORD		eHighlight;
 	PFNUIWIDGET	pfnCancel;
 	PFNUIWIDGET	pfnOutside;
 	DIALOGLINE	Line[MAX_DIALOG_LINES];
 	DIALOGWIDGET	*ptWidgets;
 	DIALOG		*ptNext;
};

struct UNITSTATEOVERLAY
{
 	DWORD		dwState;
 	int			nOverlay;
};
#define NUM_UNITSTATEOVERLAYS	7

struct UNITSNDHITCLASS
{
 	DWORD		dwSound;
 	int			nFrames;
};
#define NUM_EHITCLASSES			14
#define EHITCLASS_NONE			0

struct UNITSNDNODE
{
 	DWORD		hInst;
 	struct UNITSNDNODE	*ptNext;
};

#define NUM_PLAYERCLASS			7
struct UNITSNDPLAYER
{
 	DWORD		dwGetHitSound;
 	DWORD		dwDeathSound;
 	DWORD		field_08;
 	DWORD		field_0c;
 	DWORD		field_10;
 	DWORD		dwTradeSound;
 	DWORD		field_18;
 	DWORD		dwTownSkillSound;
 	DWORD		field_20;
 	DWORD		field_24;
 	DWORD		dwFootstepSound;
};

struct UNITSNDMONSTER
{
 	DWORD		dwAttack1Sound;
 	DWORD		dwAttack1Sound2;
 	DWORD		dwAttack1Delay;
 	DWORD		dwAttack1Delay2;
 	DWORD		dwAttack1Chance;
 	DWORD		dwAttack1Volume2;
 	DWORD		dwAttack2Sound;
 	DWORD		dwAttack2Sound2;
 	DWORD		dwAttack2Delay;
 	DWORD		dwAttack2Delay2;
 	DWORD		dwAttack2Chance;
 	DWORD		dwAttack2Volume2;
 	DWORD		dwGetHitSound;
 	DWORD		dwDeathSound;
 	DWORD		dwGetHitDelay;
 	DWORD		dwDeathDelay;
 	DWORD		dwSkill1Sound;
 	DWORD		dwSkill2Sound;
 	DWORD		dwSkill3Sound;
 	DWORD		dwSkill4Sound;
 	DWORD		dwFootstepSound;
 	DWORD		dwFootstepSound2;
 	DWORD		dwNumSteps;
 	DWORD		dwFirstStepFrame;
 	DWORD		dwFootstep2Chance;
 	DWORD		dwAmbientSound;
 	DWORD		dwAmbientDelay;
 	DWORD		dwCreateSound;
 	DWORD		field_70;
 	DWORD		field_74;
};

#define NUM_OBJECTS				573
struct UNITSNDOBJECT
{
 	DWORD		adwSound[NUM_OBJECTMODES];
 	DWORD		dwSound1;
 	int			nSound1Mode;
 	DWORD		dwSound2;
 	int			nSound2Mode;
};

#define NUM_UNITSNDLEVELSONGS	20
#define NUM_UNITSNDSONGLEVELS	10
struct UNITSNDLEVELSONG
{
 	int			anLevel[NUM_UNITSNDSONGLEVELS];
 	DWORD		dwQuestId;
 	WORD		wEvent;
 	BYTE		unobserved_2e[2];
};

struct SOUNDENVIRON
{
 	int			nSong;
 	DWORD		dwDayAmbience;
 	DWORD		dwNightAmbience;
 	DWORD		dwDayEvent;
 	DWORD		dwNightEvent;
 	DWORD		dwEventDelay;
 	BYTE		bIndoors;
 	BYTE		unobserved_19[3];
 	int			nMaterial1;
 	int			nMaterial2;
 	DWORD		dwEAXEnviron;
 	int			nEAXEnvSize;
 	int			nEAXEnvDiff;
 	DWORD		dwEAXRoomVol;
 	DWORD		dwEAXRoomHF;
 	int			nEAXDecayTime;
 	int			nEAXDecayHF;
 	DWORD		dwEAXReflect;
 	int			nEAXReflectDelay;
 	DWORD		dwEAXReverb;
 	int			nEAXRevDelay;
 	int			nEAXRoomRoll;
 	int			nEAXAirAbsorb;
};

struct SOUNDENVIRONBLOCK
{
 	DWORD		dwEnviron;
 	float		flEnvSize;
 	float		flEnvDiff;
 	DWORD		dwRoomVol;
 	DWORD		dwRoomHF;
 	float		flDecayTime;
 	float		flDecayHF;
 	DWORD		dwReflect;
 	float		flReflectDelay;
 	DWORD		dwReverb;
 	float		flRevDelay;
 	float		flRoomRoll;
 	float		flAirAbsorb;
};

#define NUM_SOUNDS				4698
#define ESOUND_NONE				0
#define ESOUND_FIRST_SONG_SOUND	4656
#define ESOUND_LAST_SONG_SOUND	4683
#define ESOUNDDATASTATE_LOADED	2
#define MAX_SOUND_PATH			80
#define ESOUNDDATASTATE_ASYNCLOADING	1
#pragma pack(push, 1)
struct SOUNDHEADER
{
 	char		szFilename[60];
 	BYTE		Volume;
 	BYTE		GroupSize;
 	BYTE		Loop;
 	BYTE		FadeIn;
 	BYTE		FadeOut;
 	BYTE		DeferInst;
 	BYTE		StopInst;
 	WORD		Duration;
 	short		Compound;
 	int			Falloff;
 	BYTE		Reverb;
 	BYTE		Cache;
 	BYTE		AsyncOnly;
 	BYTE		Priority;
 	BYTE		Stream;
 	BYTE		Stereo;
 	BYTE		Tracking;
 	BYTE		Solo;
 	BYTE		MusicVol;
 	DWORD		adwBlocks[3];
 	int			nGroupFirst;
 	int			nLastPlayed;
 	int			nPrevPlayed;
 	void		*pbWaveData;
 	DWORD		dwWaveSize;
 	void		*pSamples;
 	DWORD		dwSamplesSize;
 	DWORD		dwLastUseTick;
 	BYTE		bNumBlocks;
 	BYTE		bUnplayable;
 	DWORD		dwAsyncHandle;
 	int			eDataState;
 	DWORD		dwRefCount;
};
#pragma pack(pop)

struct SOUNDHDRNODE
{
 	int			eSound;
 	struct SOUNDHDRNODE	*ptNext;
};
#pragma pack(push, 1)

struct SOUNDCHANNEL;
struct SOUNDUNITNODE;
struct SOUNDINST
{
 	DWORD		dwInUse;
 	int			nSound;
 	DWORD		hInst;
 	float		afPos[3];
 	float		flLengthSquared;
 	int			nVolume;
 	float		flReverbMix;
 	DWORD		dwStreamStart;
 	struct SOUNDUNITNODE	*ptUnitList;
 	struct SOUNDCHANNEL	*hChannel;
 	DWORD		dwPlayState;
 	DWORD		dwStartTick;
 	DWORD		dwFlags;
 	BYTE		bPriority;
 	DWORD		dwStopped;
 	DWORD		dwStreamPosition;
 	DWORD		dwFading;
 	int			nFadeStartVolume;
 	int			nFadeEndVolume;
 	DWORD		dwFadeStartTick;
 	DWORD		dwFadeEndTick;
};
#pragma pack(pop)

struct SOUNDINSTNODE
{
 	SOUNDINST	*ptInst;
 	struct SOUNDINSTNODE	*ptNext;
};

struct SOUNDUNITNODE
{
 	UNIT		*ptUnit;
 	struct SOUNDUNITNODE	*ptNext;
};

#define NUM_SOUNDCHANNELS		16
#define NUM_SOUNDCHANNELS_STEREO	4
struct D2SAMPLE;
struct SOUNDCHANNEL
{
 	struct D2SAMPLE	*ptSample;
 	DWORD		dwFlags;
 	SOUNDINST	*ptInst;
 	float		afPos[3];
 	int			nVolume;
 	float		flReverbMix;
};

#define D2SoundSmpSetPosition(ptSample, fX, fY, fZ) \
	((void)((D2THISCALL *)(ptSample))->D2soundOrdinal10017((fX), (fY), (fZ)))
#define D2SoundSmpSetReverbMix(ptSample, fMix) \
	((void)((D2THISCALL *)(ptSample))->D2soundOrdinal10021(fMix))
#define D2SoundSmpSetReverbLevel(ptSample, fLevel) \
	((void)((D2THISCALL *)(ptSample))->D2soundOrdinal10022(fLevel))
#define D2SoundUtilCalcVolumePan(fX, fY, fZ, pnVolume, pnPan) \
	(((void (__fastcall *)(float, float, float, int *, int *))D2SoundUtilCalcVolumePan)((fX), (fY), (fZ), \
	(pnVolume), (pnPan)))

struct SKILLSTXT;
typedef BOOL (__fastcall *PFNTEXTDONE)(DWORD dwContext, BOOL fByInput, DWORD dwButtonDown);

BOOL __fastcall ArchiveOpenFile(HD2ARCHIVE hArchive, const char *pszFileName, HANDLE *phFile, BOOL fAllowMissing);
DWORD __fastcall ArchiveCloseFile(HD2ARCHIVE hArchive, HANDLE hFile);
void __fastcall ArchiveReadFile(HD2ARCHIVE hArchive, HANDLE hFile, void *pBuffer, DWORD dwBytesToRead);
void *__fastcall ArchiveAllocBufferAndRead(HD2ARCHIVE hArchive, const char *pszFileName, DWORD *pdwSize, const char *pszFile, int nLine);

HCELFILE __fastcall ArchiveLoadCel(const char *pszName, DWORD eType);
HCELFILE __fastcall ArchiveLoadCelWithSize(const char *pszName, DWORD *pdwSize, DWORD eType);
void __fastcall ArchiveFreeCel(HCELFILE hCelFile);

extern HACCEL sghLngAccel;
BOOL __fastcall LngCmdLine(void);
BOOL __fastcall LngInit(void);
void __fastcall LngFree(void);

void __fastcall MemInitCaches(DWORD dwArg, BOOL fArg);
DWORD __fastcall MemShutdownCaches(DWORD dwArg);

extern BYTE sgbLeaveAfterVideo;
extern BYTE sgbFastCpu;
void __fastcall VideoPlay(int VideoId);

extern char sgszEmpty[4];
extern INIT_PARAMS *sgptInitParams;
extern HINSTANCE sghDllInst;
extern HACCEL sghAccelTable;
void __fastcall ClientSetLeaveAfterVideo(void);
void __fastcall ClientResetVideoState(void);
void __fastcall ClientAppModePush(int nMode);
int __fastcall ClientAppModePop(void);
INIT_PARAMS *__fastcall ClientGetParams(void);
DWORD __fastcall ClientGetComInt(void);
const char *__fastcall ClientGetGameName(void);
const char *__fastcall ClientGetGamePassword(void);
const char *__fastcall ClientGetServerIp(void);
int __fastcall ClientTestHardcore(void);
void __fastcall ClientSetCharacterDied(void);
void __fastcall ClientSetExitOnReturn(BOOL fValue);
BOOL __fastcall ClientGetExitOnReturn(void);
int __stdcall ClientMain(HINSTANCE hInstance, INIT_PARAMS *ptParams);
void __stdcall ClientOnQuit(_PARAMS *ptMsg);

extern BOOL sgfNoSleep;
LRESULT __stdcall ClientWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int __fastcall ClientPump(PFNCLIENTIDLE pfnIdle);
void __fastcall WndProcRegisterOne(HWND hWnd, DWORD dwType, DWORD id, PFNCLIENTMSG pfnHandler);
void __fastcall WndProcUnregisterOne(HWND hWnd, DWORD dwType, DWORD id, PFNCLIENTMSG pfnHandler);
void __fastcall WndProcRegister(HWND hWnd, CLIENTMSGHANDLER *ptTable, DWORD dwCount);
void __fastcall WndProcUnregister(HWND hWnd, CLIENTMSGHANDLER *ptTable, DWORD dwCount);

DWORD __fastcall CreateInit(void);
DWORD __fastcall CreateFree(void);

extern double sgdSpotFreq;
extern SPOTTIMING *sgptSpot;
extern DWORD sgdwSpot;
extern DWORD sgdwFramesPerSecond;
void __fastcall ClientDisplaySetGamma(DWORD dwGamma);
DWORD __fastcall ClientDisplaySetGdi(void);
void __fastcall ClientDisplaySetGlide(void);
void __fastcall ClientDisplaySetOpenGL(void);
void __fastcall ClientDisplaySetDirect3D(void);
void __fastcall ClientDisplaySetRave(void);
int __fastcall ClientDisplayGetType(void);
BOOL __fastcall ClientDisplayIs3D(void);
void __fastcall ClientStatsUpdateAndDraw(void);
void __fastcall ClientLagDebugToggle(void);
void __fastcall ClientStatsToggleBrief(void);

void __fastcall DFloorResetEnvFrames(void);
void __fastcall DFloorDrawRooms(DWORD dwView);
void __fastcall DFloorDrawTilesAbove(DWORD dwView);

LIGHT *__fastcall DLightMapCreateLight(UNIT *ptUnit, int nType, int nRadius, BYTE bIntensity, BYTE bRed, BYTE bGreen, BYTE bBlue);
void __fastcall DLightMapSetRadius(LIGHT *ptLight, int nRadius);
void __fastcall DLightMapSetRadiusNow(LIGHT *ptLight, int nRadius);
int __fastcall DLightMapGetRadius(LIGHT *ptLight);
void __fastcall DLightMapSetColor(LIGHT *ptLight, BYTE bRed, BYTE bGreen, BYTE bBlue);
void __fastcall DLightMapDestroyLight(LIGHT *ptLight);
void __fastcall DLightMapEndLight(LIGHT *ptLight);
void __fastcall DLightMapClear(void);
void __fastcall DLightMapInit(void);
void __fastcall DLightMapUpdate(void);
void __fastcall DLightMapFreeLights(void);
void __fastcall DLightMapGetLightAt(int nX, int nY, BYTE *pbLight, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue);
void __fastcall DLightMapHandToRenderer(void);
int __fastcall DLightMapCalcLength(int nX, int nY);

void __fastcall DWallStartCover(void);
void __fastcall DWallDrawCover(void);
void __fastcall DWallStopCover(void);
void __fastcall DWallUpdateFrameLight(void);
void __fastcall DWallDrawWallsAndUnits(DWORD dwView);
void __fastcall DWallDrawBeforeFloor(DWORD dwView);
void __fastcall DWallDrawUnitsAndShadows(DWORD dwView);

DWORD __fastcall EnvTestFlagsSecondBit(void);
DWORD __fastcall EnvGetFlags(void);
void __fastcall EnvSetFlags(DWORD dwValue);
void __fastcall EnvSetFlagsFirstBitInverted(DWORD dwArg);
void __fastcall EnvSetClass(DWORD dwArg);
DWORD __fastcall EnvGetClass(void);
BOOL __fastcall EnvTestFlagsNinthBit(void);
void __fastcall EnvInit(void);
void __fastcall EnvShutdown(void);
void __fastcall EnvLoadLevel(DWORD dwLevel);
void __fastcall EnvUnload(void);
void __fastcall EnvResetSplashesAndBubbles(BOOL fWeather);
void __fastcall EnvStartLightning(BOOL fThunder);
void __fastcall EnvAddSplash(int nX, int nY, int nGameX, int nGameY);
void __fastcall EnvAddBubble(int nX, int nY, int nGameX, int nGameY);
BOOL __fastcall EnvTestLevelHasBubbles(void);
void __fastcall EnvUpdateWeather(void);
void __fastcall EnvDrawWeather(void);
void __fastcall EnvDrawSplashesAndBubbles(void);
float __fastcall EnvGetRainStrength(void);
void __fastcall EnvSetUnreadValue(DWORD dwValue);
void __fastcall EnvOnCommandIgnored(BYTE *pbCmd);
void __fastcall EnvInitStub(void);
void __fastcall EnvShutdownStub(void);

extern CLIENTGAMEDATA sgtGame;
extern DWORD sgdwActLeaveTick;
extern char gszRealm[32];
extern char gszPlrName[16];
extern CLIENTGAMEDATATBL sgtDatTbl;
extern BYTE gbPlayerType;
extern int gnGameType;
extern int gnScreenWidth;
extern int gnScreenHeight;
extern int gnWindowWidth;
extern int gnViewWidth;
extern int gnVisibleHeight;
extern int gnResolution;
extern BOOL sgfServerSessionOpen;
extern BOOL sgfInGame;
extern BOOL sgfLeave;
extern BOOL sgfActLeft;
extern DWORD ghAct;
extern GAME1012EE00 *sgptGameSeeds;
extern DWORD sgdwInitLevel;
extern DWORD sgdwView;
extern int sgnViewDX;
extern int sgnViewDY;

extern struct GAMESERVERBLOCK sgtGameServerBlock;
void __fastcall GameSetRunKeyHeld(BOOL fValue);
void __fastcall GameSetAlwaysRun(BOOL fValue);
BOOL __fastcall GameGetAlwaysRun(void);
void __fastcall GameSetStandStillKeyHeld(BOOL fValue);
DWORD __fastcall GameClickFlags(void);
void __fastcall GameSetClickUsed(void);
DWORD __fastcall GameGetLeftButtonState(void);
DWORD __fastcall GameGetRightButtonState(void);
BOOL __fastcall GameGetLeftButtonDown(void);
BOOL __fastcall GameTestLeftButtonRepeat(void);
void __cdecl GameCloseAutomapOrPanels(void);
void __fastcall GameSetActEnvCycle(void);
void __fastcall GameCreateAct(BYTE bAct, DWORD dwSeed, DWORD dwObjectSeed, DWORD dwInitLevel);
void __fastcall GameSetLeaveSent(BOOL fValue);
BOOL __fastcall GameGetLeaveSent(void);
void __fastcall GameFreeAct(void);
void __fastcall GameSetDrawMode(int nMode);
void __fastcall GameLeaveWithReason(int nReason);
void __fastcall GameUpdatePing(void);
void __fastcall GameOnPingReply(BYTE *pbCmd);
DWORD __fastcall GameGetPing(void);
DWORD __fastcall GameGetPingMean(void);
int __fastcall ClientStartMode(void);
void __fastcall GameLeaveNotifyServer(void);
void __fastcall GameQueueEndGame(void);
void __fastcall GameSetLeave(void);
BOOL __fastcall GameHasMsWheel(void);
BOOL __fastcall GameHasWheel(void);
BOOL __fastcall GameHasMButton(void);
BOOL __fastcall GameHasXButton(void);
int __cdecl ClientGameMode(void);
int __fastcall ClientCloseMode(void);
GAMEINT1012EDC4 *__fastcall GameGetComInt(void);
BOOL __fastcall GameOptionsCopy(INIT_PARAMS *ptParams);
BOOL __fastcall GameGetLeave(void);
void __fastcall GameButtonsRelease(void);
void __fastcall GameButtonsClear(void);
DWORD __fastcall GameGetFrame(void);
DWORD __fastcall GameGetTickNow(void);
DWORD __fastcall GameGetTileClickWaitTick(void);
void __fastcall GameSetTileClickWaitTick(DWORD dwValue);
int __fastcall GameGetSkippedFps(void);
DWORD __fastcall GameGetFrameNumber(void);
DWORD __fastcall GameGetWalkStepArg(void);
DWORD __fastcall GameGetGameType(void);
void __fastcall GameExtendLatenessGrace(DWORD dwMs);
BOOL __fastcall GameGetColor(void);
void __fastcall GameSetDifficulty(BYTE bValue);
void __fastcall GameSetExpansion(BYTE bValue);
BOOL __fastcall GameIsExpansion(void);
BYTE __fastcall GameGetDifficulty(void);
void __fastcall GameInputUnregister(void);
void __fastcall GameInputRegister(void);

void __fastcall MsgSendCreateGame(const char *pszGameName, DWORD dwArg);
void __fastcall MsgSendJoinAct(BYTE *pbCmd);
void __fastcall MsgSendPing(void);
DWORD __fastcall MsgSendEndGameAndLeave(void);
void __fastcall MsgSendJoinGame(WORD wGameId, DWORD dwToken);
int __fastcall MsgSetProgress(int nPart, int nWhole);
int __fastcall MsgGetProgress(void);
void __fastcall MsgSendSavedCharacter(BOOL fShow);
void __fastcall MsgSendCommand(BYTE bCmd);
void __fastcall MsgSendCommandWord(BYTE bCmd, WORD wArg1);
void __fastcall MsgSendCommandTwoWords(BYTE bCmd, WORD wArg1, WORD wArg2);
void __fastcall MsgSendCommandThreeWords(BYTE bCmd, WORD wArg1, WORD wArg2, WORD wArg3);
void __fastcall MsgSendCommandDword(BYTE bCmd, DWORD dwArg1);
void __fastcall MsgSendCommandTwoDwords(BYTE bCmd, DWORD dwArg1, DWORD dwArg2);
void __fastcall MsgSendCommandThreeDwords(BYTE bCmd, DWORD dwArg1, DWORD dwArg2, DWORD dwArg3);
void __fastcall MsgSendCommandFourDwords(BYTE bCmd, DWORD dwArg1, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);
void __fastcall MsgSendPartyCommandFlag(DWORD dwCommand, DWORD dwUnitId, BOOL fFlagState);
void __fastcall MsgSendPartyCommand(DWORD dwCommand, DWORD dwUnitId);
void __fastcall MsgSendGuildItemMove(BYTE bSubCmd, DWORD dwItemId, BYTE bX, BYTE bY);
void __fastcall MsgSendGuildItemPair(BYTE bSubCmd, DWORD dwCursorId, DWORD dwItemId, BYTE bX, BYTE bY);
void __fastcall MsgSendGuildText(const char *pszText);
void __fastcall MsgSendGuildSetText(BYTE bSubCmd, const char *pszText);
void __fastcall MsgSendGuildEmblem(BYTE bIcon, BYTE bColor1, BYTE bColor2);
void __fastcall MsgSendGuildMember(BYTE bSubCmd, const char *pszName, DWORD dwRank);
void __fastcall MsgSendChat(const CMSG_NAMED *ptRecord);
DWORD __fastcall MsgShutdownLocalServer(void);
DWORD __fastcall MsgTestConnectFailed(void);
int __fastcall ClientJoinMode(void);
int __fastcall ClientLeaveMode(void);

void __fastcall PalShiftInit(void);
void __fastcall PalShiftShutdown(void);
void __fastcall PalShiftLoadClass(int nClass);
void __fastcall PalShiftReload(void);
BYTE *__fastcall PalShiftFindTable(UNIT *ptUnit);
DWORD __fastcall PalShiftRollUnique(UNIT *ptUnit, WORD wNameNumber);
DWORD __fastcall PalShiftGetGreenBlood(void);

void __fastcall RecordOnWindowMessage(DWORD dwMsg, DWORD dwWParam, DWORD dwLParam);
void __fastcall RecordWriteFile(void);
void __fastcall RecordFreeHolders(void);
void __fastcall RecordReadFileForReplay(void);
BOOL __fastcall RecordTestRecordOption(void);
void __fastcall RecordStartRecording(void);
void __fastcall RecordStartReplay(void);
BOOL __fastcall RecordTestFileRead(void);
BOOL __fastcall RecordTestReplay(void);
void __fastcall RecordSetRecordOption(void);
void __fastcall RecordUpdateReplay(void);

void __fastcall RosterAddPlayer(DWORD dwUnitId, DWORD dwClassId, char *pszName, WORD wLevel, WORD wParty, WORD wUnused6, DWORD dwButton, WORD wArg8, char *pszText, char *pszText2);
void __fastcall RosterSetLevelPartyButton(DWORD dwId, WORD wParty, WORD wLevel, WORD wUnused4, DWORD dwButton);
void __fastcall RosterRemovePlayer(DWORD dwUnitId);
void __fastcall RosterFreeEntries(void);
ROSTERINFO *__fastcall RosterGetNext(ROSTERINFO *ptRoster);
const char *__fastcall RosterGetName(ROSTERINFO *ptRoster);
void __fastcall RosterSetSortKey(DWORD dwId, WORD wSortKey);
int __fastcall RosterGetSortKey(ROSTERINFO *ptRoster);
DWORD __fastcall RosterGetLevel(ROSTERINFO *ptRoster);
DWORD __fastcall RosterGetClass(ROSTERINFO *ptRoster);
ROSTERINFO *__fastcall RosterFindEntry(DWORD dwId);
WORD __fastcall RosterGetSharedParty(ROSTERINFO *ptRoster);
WORD __fastcall RosterGetUnitParty(UNIT *ptUnit);
DWORD __fastcall RosterTestLootAllowed(ROSTERINFO *ptRoster);
DWORD __fastcall RosterTestHearOff(ROSTERINFO *ptRoster);
DWORD __fastcall RosterTestSquelched(ROSTERINFO *ptRoster);
DWORD __fastcall RosterTestHostileToEntry(ROSTERINFO *ptRoster);
DWORD __fastcall RosterGetButton(ROSTERINFO *ptRoster);
void __fastcall RosterToggleLootAllowed(ROSTERINFO *ptRoster);
void __fastcall RosterToggleHearOff(ROSTERINFO *ptRoster);
void __fastcall RosterToggleSquelched(ROSTERINFO *ptRoster);
void __fastcall RosterOnButtonPressed(ROSTERINFO *ptRoster);
void __fastcall RosterLeaveParty(void);
void __fastcall RosterToggleHostile(ROSTERINFO *ptRoster);
BOOL __fastcall RosterTestHostileBetween(DWORD dwId, DWORD dwId2);
DWORD __fastcall RosterGetUnitId(ROSTERINFO *ptRoster);
void __fastcall RosterSetLifeAndLevelId(DWORD dwId, DWORD dwLifePercent, WORD wLevelId);
void __fastcall RosterSetPosition(DWORD dwId, DWORD dwX, DWORD dwY);
DWORD __fastcall RosterGetLife(DWORD dwId);
BOOL __fastcall RosterTestNotSquelched(DWORD dwId);
void __fastcall RosterGetPosition(ROSTERINFO *ptRoster, DWORD *pdwArg2, DWORD *pdwArg3);
DWORD __fastcall RosterGetLevelId(ROSTERINFO *ptRoster);
const char *__fastcall RosterGetNameById(DWORD dwId);
const char *__fastcall RosterGetPlayerName(UNIT *hPlayer);
void __fastcall RosterSetBoundIds(DWORD dwId, DWORD dwObjectIdA, DWORD dwObjectIdB);
const char *__fastcall RosterFindNameByBoundId(DWORD dwId);
BOOL __fastcall RosterTestPartyMate(UNIT *ptUnit);
PLAYERLISTINFO *__fastcall RosterGetPlayerList(DWORD dwId);
void __fastcall RosterSetParty(DWORD dwId, WORD wParty);
void __fastcall RosterSetButton(DWORD dwId, BYTE bButton);
void __fastcall RosterAddPlayerListEntry(DWORD dwId, DWORD dwId2, WORD wValue);
void __fastcall RosterAddOtherUnit(DWORD dwId, DWORD dwId2);
void __fastcall RosterRemoveOtherUnit(DWORD dwId, DWORD dwId2);
BOOL __fastcall RosterTestSelfOrLootAllowed(DWORD dwId, DWORD dwId2);
BOOL __fastcall RosterTestSameParty(DWORD dwId, DWORD dwId2);
BOOL __fastcall RosterTestAnyHostileToOwn(void);
BOOL __fastcall RosterTestEntryHostileToOwn(ROSTERINFO *ptRoster);
void __fastcall RosterSetLife(DWORD dwId, BYTE bLife);
int __fastcall RosterGetLifeNotOwn(DWORD dwId);

void __fastcall RosterPetsFreeAll(void);
void __fastcall RosterPetsAddOrUpdate(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass);
void __fastcall RosterPetsAddOrUpdateInfo(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass, ROSTERPETARGS *ptArgs);
void __fastcall RosterPetsRemove(DWORD dwId);
int __fastcall RosterPetsGetOwnerRelation(DWORD dwId);
ROSTERPETARGS *__fastcall RosterPetsFindInfo(DWORD dwId);
DWORD __fastcall RosterPetsCalcKindCount(UNIT *ptUnit, DWORD dwKind);
DWORD __fastcall RosterPetsFindFirstOfKind(UNIT *ptUnit, DWORD dwKind, BOOL fAny);
BOOL __fastcall RosterPetsTestHasPet(UNIT *ptUnit);
void __fastcall RosterPetsUpdateAllFlags(void);
void __fastcall RosterPetsSetLifeAndWord(DWORD dwId, DWORD dwLife, WORD wLevelId);
DWORD __fastcall RosterPetsGetLife(DWORD dwId);
DWORD __fastcall RosterPetsGetClass(DWORD dwId);
DWORD __fastcall RosterPetsGetOwnerId(DWORD dwId);
DWORD __fastcall RosterPetsGetKind(DWORD dwId);
DWORD __fastcall RosterPetsTestHostileToPlayer(UNIT *ptUnit);
void __fastcall RosterPetsUpdateFlagsOfLeaver(DWORD dwId);

void __fastcall SCmdDispatchSysMsg(BYTE *pbBuffer, int nSize);
void __fastcall SCmdDispatch(BYTE *pbBuffer, int nSize);
void __fastcall SCmdFreeUnitPackets(UNIT *ptUnit);
void __fastcall SCmdProcessUnitPackets(UNIT *ptUnit);

int __fastcall ScrollGetSplit(void);
void __fastcall ScrollSetSplit(int nSplit);
int __fastcall ScrollGetX(void);
int __fastcall ScrollGetY(void);
int __fastcall ScrollGetOffsetX(void);
int __fastcall ScrollGetOffsetY(void);
void __fastcall ScrollCalcGamePosition(int *pnX, int *pnY);
void __fastcall ScrollUpdatePosition(void);

UNIT *__fastcall SelectFindSelectedUnit(void);
void __fastcall SelectSetUnitHeld(UNIT *hUnit);
void __fastcall SelectClear(void);
void __fastcall SelectReleaseHold(void);
void __fastcall SelectUpdateUnderCursor(void);
void __fastcall SelectSetPetInfoValue(UNIT *ptUnit, UNIT *ptOther, DWORD dwValue);
void __fastcall SelectSetNoSelectRect(RECT *ptRect);
UNIT *__fastcall SelectFindSkillTarget(DWORD hSkill, UNIT *ptSelected, DWORD *pdwX, DWORD *pdwY, BOOL fAtPosition);

void __fastcall ViewInitGouraudTables(void);
void __fastcall ViewFreeGouraudTables(void);
DWORD __fastcall ViewCreate(void);
void __fastcall ViewDestroy(DWORD hView);
void __fastcall ViewSetChanged(DWORD hView);
void __fastcall ViewSetRect(DWORD hView, int nLeft, int nTop, int nRight, int nBottom);
void __fastcall ViewGetRect(DWORD hView, int *pnLeft, int *pnTop, int *pnRight, int *pnBottom);
void __fastcall ViewSetPosition(DWORD hView, int nX, int nY);
void __fastcall ViewGetPosition(DWORD hView, int *pnX, int *pnY);
void __fastcall ViewUpdate(DWORD hView, DWORD dwArg);
void __fastcall ViewDrawWorld(DWORD dwView);
void __fastcall ViewApplyShake(int *pnX, int *pnY);
void __fastcall ViewStartShake(int nShake, DWORD dwRise, DWORD dwLast, DWORD dwEnd);
void __fastcall ViewEndShake(void);
BOOL __fastcall ViewGetShake(int *pnX, int *pnY);

void __fastcall Wall2InitCells(CLIENTVIEW *hView);
void __fastcall Wall2FreeCells(CLIENTVIEW *hView);
DWORD __fastcall Wall2BuildCells(CLIENTVIEW *pWall, DWORD dwArg);

extern void (__cdecl *gapfnClientInit[18])(void);
extern HCELFILE sghLevelButton;
extern HCELFILE sghLevelSocket;
extern BOOL sgfBreakpointRaised;
void __fastcall ChatDrawLine(void);
DWORD __fastcall ChatInit(void);
void __fastcall ChatClearLine(void);
void __fastcall ChatOnOpen(void);
void __fastcall ChatOnClose(void);
BOOL __fastcall ChatReceiveBattleNetEvent(void);
HCELFILE __fastcall GuildEmblemGetPicture(BYTE nIcon);
void __fastcall GuildEmblemDrawChosen(void);
BOOL __fastcall GuildEmblemIsChosen(void);
void __fastcall HelpLoadPictures(void);
void __fastcall HelpDrawBackground(void);
void __fastcall HelpDrawScreen(void);
void __fastcall HelpFreePictures(void);
void __fastcall HelpCloseMenu(void);
void __fastcall HelpDrawHint(void);
void __fastcall PartyLoadIcons(void);
void __fastcall PartyFreeIcons(void);
void __fastcall PartyDrawIcons(void);
void __fastcall PartyUpdatePanel(void);
void __cdecl PartyToggleIcons(void);
void __fastcall PartySetIconsShown(void);
void __fastcall DiscPlayDraw(DWORD dwArg);
BOOL __fastcall DiscAskPlay(void);
void __fastcall DiscCinematicsDraw(DWORD dwArg);
BOOL __fastcall DiscAskCinematics(void);
void __fastcall LevelUpLoadPictures(void);
void __fastcall LevelUpFreePictures(void);
void __fastcall LevelUpUpdateButtons(void);
BOOL __fastcall LevelUpTestStatsButton(int nScroll, int nX, int nY);
BOOL __fastcall LevelUpTestSkillsButton(int nScroll, int nX, int nY);
void __fastcall LevelUpDrawStatsButton(void);
void __fastcall LevelUpDrawSkillsButton(void);
DWORD __fastcall CmdInit(void);
void __fastcall CmdShutdown(void);
void __fastcall CmdOnPanelOpenClose(DWORD dwOpening);
void __fastcall CmdDrawScreen(void);
void __fastcall WpInit(void);
void __fastcall WpShutdown(void);
void __fastcall WpDraw(void);
void __fastcall WpSendClose(void);
void __fastcall WpOpenPanel(SCMD_5C *ptCmd);
void __fastcall CritterSpawnNear(UNIT *ptUnit, DWORD dwMissile, int nCount);
void __fastcall CritterSpawnRoom(GAMEROOM *ptRoom);
DWORD __fastcall CritterFindInNearRooms(UNIT *ptUnit, DWORD dwContext1, DWORD dwContext2, PFNMISSILEFIND pfnFind);
void __fastcall CritterAddPlayer(UNIT *ptUnit);
void __fastcall CritterRemovePlayer(UNIT *ptUnit);
DWORD __fastcall CritterClearPlayers(void);
void __fastcall CritterUpdate(UNIT *ptUnit);
DWORD __fastcall NpcChooseSound(UNIT *ptUnit, DWORD dwKind);
DWORD __fastcall NpcFindSpeechSound(WORD wKey);
void __fastcall NpcSetSpeechAudio(DWORD dwValue);
float __stdcall ClientCalcLengthSquared(float fX, float fY);
int __fastcall ClientCalcCircularDistance(int nA, int nB, int nCount);
BOOL __fastcall GuildReceiveSavePiece(BYTE *pbArg1, WORD wChunkSize, WORD wOffset, WORD wTotalSize, BYTE *pbArg5);
BOOL __fastcall GuildReceiveRosterPiece(BYTE *pbArg1, WORD wChunkSize, WORD wOffset, WORD wTotalSize, BYTE *pbArg5);
DWORD __fastcall GuildGetData(void);
BOOL __fastcall GuildReceiveCounter(BYTE bCounter, BYTE *pbArg2);
BOOL __fastcall GuildReceivePostPiece(WORD wSize, WORD wOffset, WORD wTotalSize, BYTE *pbArg4);
BOOL __fastcall GuildReceivePost(BYTE *pbArg1);
PFNHELLFATAL __fastcall FaultSetAssertHook(PFNHELLFATAL pfnHook);
void __fastcall FaultAddMessageSource(PFNLNGLOAD pfnLoad);
BOOL __fastcall FaultOkCancelBox(const char *pszMessage);
void *__fastcall MemAllocPages(DWORD dwSize);
BOOL __fastcall MemFreePages(void *pMemory);

void __fastcall QuestsClearInit(void);
void __fastcall QuestsOnMessageByKind(SCMD_49 *ptCmd);
void __fastcall QuestsOnStateBytes(BYTE *pbCmd);
DWORD __stdcall QuestsGetState(DWORD dwArg, int idx);
void __fastcall QuestsOnVideo(BYTE *pbCmd);
void __fastcall QuestsOnEffect(BYTE *pbCmd);

void __fastcall QuestsFX10022e20(int eTrigger);
void __fastcall QuestsFXOnBloodravenDeath(UNIT *ptUnit);
void __fastcall QuestsFXOnCountessDeath(UNIT *ptUnit);
void __fastcall QuestsFXOnCompellingOrbDeath(UNIT *ptUnit);
void __fastcall QuestsFXOnMephistoDeath(UNIT *ptUnit);
void __fastcall QuestsFXOnAndarielDeath(UNIT *ptUnit);
void __fastcall QuestsFXOnRadamentDeath(UNIT *ptUnit);
void __fastcall QuestsFXOnMaggotQueenSequence(UNIT *ptUnit);
void __fastcall QuestsFXOnDurielDeath(UNIT *ptUnit);
void __fastcall QuestsFXOnIzualDeath(UNIT *ptUnit);
void __fastcall QuestsFXOnMonster479Death(UNIT *ptUnit);
void __fastcall QuestsFXOnMonster540To542Death(UNIT *ptUnit);
void __fastcall QuestsFXOnMonster544Death(void);
void __fastcall MonUniqueSpawnTeleportFx(UNIT *ptUnit);
void __fastcall QuestsFXOnDiabloDeath(UNIT *ptUnit);
int __fastcall QuestsFXGetRoomLight(DWORD hRoom, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue);
void __fastcall QuestsFXUpdateNewRoom(GAMEROOM *hRoom);
void __fastcall QuestsFXUpdate(void);
void __fastcall QuestsFXDrawGameEndsText(void);
void __fastcall QuestsFXInit(void);

void __fastcall SkillsItemOnStart(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsItemOnUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsItemOnActiveState(UNIT *ptUnit);
DWORD __fastcall SkillsCalcAheadPosition(UNIT *ptUnit, int *pnX, int *pnY);
BOOL __fastcall SkillsGetAimPosition(UNIT *ptUnit, DWORD *pdwArg2, DWORD *pdwArg3);

void __fastcall SkillsCalcStepLonger(int *pnX, int *pnY);
void __fastcall SkillsCalcStepTurnShort(int *pnX, int *pnY);
UNIT *__fastcall SkillsSpawnMissileTowardAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel);
UNIT *__fastcall SkillsSpawnMissileAtAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel);
BOOL __fastcall SkillsTestWeaponUsable(UNIT *ptUnit);
void __fastcall SkillsSetUnitMissileLight(UNIT *ptUnit, DWORD dwMissile);
void __fastcall SkillsOnSelectedSkillUse(UNIT *ptUnit);
void __fastcall SkillsOnModeStartAtUnit(UNIT *ptUnit, UNITMODEARGS *ptArgs);
void __fastcall SkillsOnModeStartAtPlace(UNIT *ptUnit, UNITMODEARGS *ptArgs);
void __fastcall SkillsSpawnMissileCircleAtUnit(UNIT *ptUnit, UNIT *ptCenter, DWORD dwMissile, DWORD dwMissile2, DWORD dwLevel, DWORD dwVelocity);
void __fastcall SkillsUpdateActiveStates(UNIT *ptUnit);
void __fastcall SkillsSpawnMissileSpread(UNIT *ptUnit, CMISSILEARGS *ptCreate, int nSpread, int nCount);
UNIT *__fastcall SkillsFindNextTarget(SKILLFINDTARGET *ptTarget);
BOOL __fastcall SkillsSetModeAtTarget(UNIT *ptUnit, UNIT *ptTarget);
UNIT *__fastcall SkillsFindNextUnitInRange(UNIT *ptUnit, DWORD dwUnitId, int nRange, DWORD dwFlags);
int __fastcall SkillsCountUnitsInRange(UNIT *ptUnit, int nRange);
void __fastcall SkillsSetMissileSlowerByPercent(UNIT *ptMissile, int nPercent);
void __fastcall SkillsSpawnMissilesAroundAim(UNIT *ptUnit, DWORD dwMissile, DWORD dwCount, DWORD dwSpread, DWORD dwLevel);
void __fastcall SkillsCreateDelayEvent(UNIT *ptUnit);
void __fastcall SkillsAdjustBonusByPage(UNIT *hUnit, int nDelta, DWORD dwElemType, BYTE bSkillPage);

void __fastcall SkillsAmaOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsAmaOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

void __fastcall SkillsBarOnLeapEnd(UNIT *ptUnit);
void __fastcall SkillsBarDrawWhirlingUnit(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw);
void __fastcall SkillsBarOnWhirlwindEnd(UNIT *ptUnit);
void __fastcall SkillsBarOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsBarOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

UNIT *__fastcall SkillsMonUpdateSpiderLay(UNIT *ptUnit);
void __fastcall SkillsMonOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsMonOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

void __fastcall SkillsNecOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsNecOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

void __fastcall SkillsPalDrawChargeTrail(UNIT *ptUnit, DWORD dwLight, DWORD dwPreDraw);
void __fastcall SkillsPalOnChargeEnd(UNIT *ptUnit);
void __fastcall SkillsPalUpdateSanctuary(UNIT *ptUnit);
void __fastcall SkillsPalOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsPalOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);

void __fastcall SkillsSorOnMissileMadeSetPath(UNIT *ptMissile, DWORD dwMissileIndex);
void __fastcall SkillsSpawnMissileRings(int nMissiles, CMISSILEARGS *ptCreate);
void __fastcall SkillsSorUpdateShiverArmor(UNIT *ptUnit);
void __fastcall SkillsSorUpdateBlaze(UNIT *ptUnit);
void __fastcall SkillsSorOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsSorOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsAssOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsAssOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsDruidOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsDruidOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsEMonOnSkillUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsEMonOnSkillStart(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsSorSpawnReturnFire(UNIT *ptMissile, UNIT *ptTarget);

void __fastcall UIAutomapResetOffset(DWORD dwArg);
void __fastcall ClientSetResolution(DWORD dwMode);
BOOL __fastcall UIInvTestNotTradeScreen(void);
int __fastcall UIAutomapGetMode(void);
void __fastcall UIAutomapSetMode(int nMode);
BOOL __fastcall UIAutomapGetLeft(void);
BOOL __fastcall UIAutomapSetLeft(BOOL fValue);
int __fastcall UIAutomapGetFades(void);
int __fastcall UIAutomapSetFades(int nValue);
BOOL __fastcall UIAutomapGetCenters(void);
BOOL __fastcall UIAutomapSetCenters(BOOL fValue);
BOOL __fastcall UIAutomapGetParty(void);
BOOL __fastcall UIAutomapSetParty(BOOL fValue);
BOOL __fastcall UIAutomapGetPartyNames(void);
BOOL __fastcall UIAutomapSetPartyNames(BOOL fValue);
void __fastcall UIAutomapUpdate(void);
void __fastcall UIAutomapSetSkipFrames(void);
void __stdcall UIAutomapOnRoomBuilt(GAMEROOM *hRoom);
void __stdcall AutoMapAddTown(int nLevel, int nFile, int nX, int nY);
void __fastcall UIAutomapDraw(void);
void __fastcall UIAutomapInit(void);
void __fastcall UIAutomapShutdown(void);
void __fastcall UIAutomapSetColors(void);

void __fastcall UICharDrawTextCentered(int nLeft, int nY, int nRight, const WORD *pwszText, DWORD dwColor);
BOOL __fastcall UICharSplitText(WORD *pwszText, WORD **ppwszSecond);
void __fastcall UICharDraw(void);
void __fastcall UICharClearNumberBoxUp(void);
void __fastcall UICharSetNumberBoxUp(void);
void __fastcall UICharInit(void);
void __fastcall UICharShutdown(void);

void __cdecl UICmdTblOnBeltShow(void);
void __fastcall UICmdTblOnMouseThirdDown(void);
void __fastcall UICmdTblOnMouseThirdLift(void);
void __fastcall UICmdTblOnMouseFourthDown(void);
void __fastcall UICmdTblOnMouseFourthLift(void);
void __fastcall UICmdTblOnMouseFifthDown(void);
void __fastcall UICmdTblOnMouseFifthLift(void);
void __fastcall UICmdTblOnMouseWheel(int nNotches);
void __fastcall UICmdTblInit(void);
void __fastcall UICmdTblShutdown(void);
void __fastcall UICmdTblOnDefaultButton(void);
WORD __fastcall UICmdTblFindKey(DWORD dwCommand, DWORD dwBinding);
BOOL __fastcall UICmdTblSetKey(DWORD dwCommand, DWORD dwBinding, WORD wKey, WORD *pwMessage);
void __fastcall UICmdTblSetKeptKeys(void);
void __fastcall UICmdTblWriteKeyFileAndMouse(void);
void __fastcall UICmdTblSetKeysFromKept(void);
void __fastcall UICmdTblRemoveKey(DWORD dwCommand, DWORD dwBinding);
BOOL __fastcall UICmdTblHasKey(DWORD dwCommand, DWORD dwBinding);
const WORD *__fastcall UICmdTblFormatKeyName(DWORD dwCommand, DWORD dwBinding);
const WORD *__fastcall UICmdTblFormatKeyShortName(DWORD dwCommand, DWORD dwBinding);
void __fastcall UICmdTblRegisterKeyHandlers(DWORD dwRegister, DWORD dwLift);

void __fastcall UIDialogInit(void);
void __fastcall UIDialogShutdown(void);
void __fastcall UIDialogAddWidget(DIALOG *pDialog, UIWIDGET *ptWidget, DWORD dwUnused3, DWORD dwUnused4);
DIALOG *__fastcall UIDialogCreateWithBackground(int nX, int nY, PFNUIWIDGET pfnAnswer, DWORD dwOutside, int nMenu, DWORD dwTakeChars);
DIALOG *__fastcall UIDialogCreateWithFrame(int nX, int nY, PFNUIWIDGET pfnAnswer, PFNUIWIDGET pfnOutside, DWORD dwTakeChars, DWORD dwTopByUnselectable, BOOL bAutoSize, int nWidth, int nHeight, DWORD dwNoCancelKey, DWORD dwTakeGameKeys);
void __fastcall UIDialogDestroy(DIALOG *hDialog);
DWORD __fastcall UIDialogDraw(DIALOG *pDialog);
void __fastcall UIDialogSetHighlightLine(DIALOG *pDialog, int index);
void __fastcall UIDialogSetHighlightMode(DIALOG *pDialog, DWORD dwHighlight);
void __fastcall UIDialogAddLine(DIALOG *pDialog, const WCHAR *pwszText, int nHeight, DWORD dwArg4, DWORD BaseColor, DWORD dwFont, PFNUIWIDGET pfnAnswer, BOOL bSelectable);
int __fastcall UIDialogGetHighlightLine(DIALOG *pDialog);
BOOL __fastcall UIDialogGetCount(void);

extern DWORD sgdwGuildStone1013d870;
void __fastcall UIGuildStoneDrawPanel(void);
void __fastcall UIGuildStoneOnOpenRequest(void);
void __fastcall UIGuildStoneInitPanel(void);
void __fastcall UIGuildStoneShutdownPanel(void);
DWORD __fastcall UIGuildStoneDrawEmblem(BYTE nIcon, BYTE bColor1, BYTE bColor2);
void __fastcall UIGuildStoneOnGoldBoxEnd(void);

void __cdecl UIInvFormatText(WORD *pwszDest, const WORD *pwszFormat, ...);
void __fastcall UIInvInitColors(void);
void __fastcall UIInvWriteItemName(UNIT *ptItem, WORD *pwszName, int MaxLen);
void __fastcall UIInvLoadPictures(void);
void __fastcall UIInvUnloadPictures(void);
void __fastcall UIInvDrawPanel(void);
void __fastcall UIInvClearDescAndSelection(void);
void __fastcall UIInvCloseNPCTrade(void);
void __fastcall UIInvOpenNPCTrade(void);
void __fastcall UIInvSetNPCPageRefresh(UNIT *hUnit);
void __fastcall UIInvSetUseItemMode(void);
void __fastcall UIInvEndBuySellVerify(void);
void __fastcall UIInvSetBuySellWaitingChecked(void);
void __fastcall UIInvSetBuySellWaiting(void);
void __fastcall UIInvEndBuySellWaiting(void);
void __fastcall UIInvSetBuySellDisplaying(void);
void __fastcall UIInvEndBuySellDisplaying(void);
DWORD __fastcall UIInvDrawGoldButton(int nKind);
void __fastcall UIInvLeaveNPCPages(void);
BOOL __stdcall UIInvPassMouseMove(_PARAMS *ptMsg);
BOOL __stdcall UIInvPassLButtonDown(_PARAMS *ptMsg);
BOOL __stdcall UIInvPassLButtonUp(_PARAMS *ptMsg);
BOOL __fastcall UIInvPressCloseButton(_PARAMS *ptMsg);
void __fastcall UIInvLoadNPCTradePictures(void);
void __fastcall UIInvUnloadTradePictures(void);
void __fastcall UIInvOpenTrade(BOOL fTrade);
void __fastcall UIInvSetTradeStates(DWORD dwMine, DWORD dwTheirs);
BOOL __fastcall UIInvTestNPCTradeMode(void);
BOOL __fastcall UIInvTestRepairMode(void);
void __fastcall UIInvCloseGoldPrompt(void);
DWORD __fastcall UIInvOpenGoldPrompt(int nKind);
void __fastcall UIInvSetMouseMoveActive(DWORD dwValue);
void __fastcall UIInvOpenBank(void);
void __fastcall UIInvLoadBankPicture(void);
void __fastcall UIInvCloseBank(void);
void __fastcall UIInvCloseBankQuiet(void);
void __fastcall UIInvOpenCube(void);
void __fastcall UIInvLoadCubePicture(void);
void __fastcall UIInvCloseCube(void);
void __fastcall UIInvDrawDialog(void);
void __fastcall UIInvOpenGuildVault(void);
void __fastcall UIInvLoadGuildVaultPicture(void);
void __fastcall UIInvCloseGuildVault(void);
void __fastcall UIInvOpenTrophyCase(void);
void __fastcall UIInvLoadTrophyCasePicture(void);
void __fastcall UIInvCloseTrophyCase(void);
void __fastcall UIInvOpenGuildPosts(void);
void __fastcall UIInvCreateGuildPostsDialog(void);
void __fastcall UIInvCloseGuildPosts(void);
void __fastcall UIInvStartCubeAnimation(DWORD dwCode);
void __fastcall UIInvStopCubeAnimation(void);
void __fastcall UIInvRestoreNPCModeNotify(void);
void __fastcall UIInvClearOpeningFlag(void);
void __fastcall UIInvClearModeAndPoint(void);

void __fastcall UILISTBOXLoadSlider(void);
void __fastcall UILISTBOXUnloadSlider(void);
void __fastcall UILISTBOXSetWidgetBaseVtable(UIWIDGET *ptThis);

void __fastcall UIModsWriteSkillLines(UNIT *ptItem, WORD *pwszText, int nMax);
WORD *__fastcall UIModsWriteUndeadDamageLine(UNIT *ptItem, WORD *pwszText, int nMax);
void __fastcall UIModsWriteGemEffectText(UNIT *hItem, WORD *pwszText, int nMax);
void __fastcall UIModsWriteItemStatLines(UNIT *ptItem, WORD *pwszOut, DWORD dwMax);
void __fastcall UIModsWriteSetBonusLines(UNIT *ptPlayer, UNIT *ptItem, WORD *pwszText, int nMax);

extern HCELFILE sghNpcMenu1013dfcc;
DWORD __fastcall UINPCMenuEndInteraction(void);
DWORD __fastcall UINPCMenuEndInteractionCopy(void);
void __fastcall UINPCMenuOnTransactionResult(SCMD_23 *ptCmd);
void __fastcall UINPCMenuUpdate(void);
void __fastcall UINPCMenuSendImbueItem(DWORD dwItem);
void __fastcall UINPCMenuDropItemsStopSpeech(DWORD dwUnitId);
void __fastcall UINPCMenuInit(void);
void __fastcall UINPCMenuShutdown(void);
void __fastcall UINPCMenuOnLeaveTown(UNIT *ptUnit);
void __fastcall UINPCMenuOnQuestMessage(SCMD_49 *ptCmd);
void __fastcall UINPCMenuCopyQuestRecord(BYTE *pbData);
void __fastcall UINPCMenuOnInteractionStop(BYTE bUnitType, DWORD dwUnitId);
void __fastcall UINPCMenuOnInteractionStart(BYTE bUnitType, DWORD dwUnitId, BYTE *pbArg3, BYTE bArg4);
void __fastcall UINPCMenuSetTradePageRefresh(UNIT *hUnit);
void __fastcall UINPCMenuClosePanelAndEnd(void);
void __fastcall UINPCMenuStopInteraction(void);
void __fastcall UINPCMenuOnCursorItemFreed(DWORD dwItemId);
void __fastcall UINPCMenuOnGridItemLeft(DWORD dwItemId);
void __fastcall UINPCMenuOnBodyItemLeft(DWORD dwItemId);
void __fastcall UINPCMenuOnBodyItemPut(DWORD dwItemId);
void __fastcall UINPCMenuOnGridItemPut(DWORD dwItemId);
void __fastcall UINPCMenuOnBeltItemPut(DWORD dwItemId);
void __fastcall UINPCMenuOnNpcItemRemoved(DWORD dwItemId);
BOOL __fastcall UINPCMenuFormatItemPrice(UNIT *ptItem, DWORD dwOwn, DWORD *pdwValue, WORD *pwszOut, int nMax);
BOOL __fastcall UINPCMenuTestStateSet(void);
DWORD __fastcall UINPCMenuGetActiveId(DWORD *pdwId);
void __fastcall UINPCMenuEndInteractionForId(DWORD dwId);
void __fastcall UINPCMenuAddHireListRow(SCMD_47 *ptCmd);
void __fastcall UINPCMenuClearHireListRows(void);
DWORD __fastcall UINPCMenuGetFirstQuestRecord(void);
DWORD __fastcall UINPCMenuGetSecondQuestRecord(void);
void __fastcall UINPCMenuResetState(void);
void __fastcall UINPCMenuNothing(void);
void __fastcall UINPCMenuOnQuestRowShowParty(WORD wRow);
void __fastcall UINPCMenuOnNpcHail(SCMD_7D *ptCmd);
void __fastcall UINPCMenuOnScrollTextEnd(DWORD dwUnitId);
BOOL __fastcall UINPCMenuTestMainMenuUp(void);
BOOL __fastcall UINPCMenuTestDialogUp(void);
DWORD __fastcall UINPCMenuIsGamble(void);
void __fastcall UINPCMenuOnNpcGreeting(SCMD_84 *ptCmd);

extern HCELFILE sghPanelInvChar;
extern HCELFILE sghPanelGemSocket;
extern HCELFILE sghPanelSkillPoints;
void __fastcall UIPanelInit(void);
void __fastcall UIPanelShutdown(void);
void __fastcall UIPanelDrawHostilePic(void);
void __fastcall UIPanelInitColorRed(void);
void __fastcall UIPanelInitColorGold(void);
void __fastcall UIPanelInitColorBlue(void);
void __fastcall UIPanelInitBeltBoxColors(void);
BOOL __fastcall UIPanelTestBeltHasUpperRows(void);
int __fastcall UIPanelGetBeltRowCount(void);
void __fastcall UIPanelDrawHandWarnings(void);
void __fastcall UIPanelDrawDurability(void);
void __fastcall UIPanelDrawGlobeText(void);
void __fastcall UIPanelDraw(void);
void __cdecl UIPanelOnUseBeltBoxOne(void);
void __cdecl UIPanelOnUseBeltBoxTwo(void);
void __cdecl UIPanelOnUseBeltBoxThree(void);
void __cdecl UIPanelOnUseBeltBoxFour(void);
void __fastcall UIPanelSetBeltBoxHasItem(DWORD dwColumn, DWORD bValue);
void __fastcall UIPanelResetBeltHover(void);
BOOL __fastcall UIPanelTestPointOnBelt(_PARAMS *ptMsg);
void __fastcall UIPanelClearBeltItem(void);
void __fastcall UIPanelSetBeltRowsOpen(void);

void __fastcall UIPartySetHintFrameColorRed(void);
DWORD __fastcall UIPartySetHintFrameColorBlack(void);
void __fastcall UIPartyFreeRows(void);
void __fastcall UIPartyRebuildRows(void);
void __fastcall UIPartyDraw(void);
void __fastcall UIPartyLoadCels(void);
void __fastcall UIPartyUnloadCels(void);
HCELFILE __fastcall UIPartyGetGoldButtonCel(void);

void __fastcall UIQuestLogInit(void);
void __fastcall UIQuestLogShutdown(void);
void __fastcall UIQuestLogUnloadCels(void);
void __fastcall UIQuestLogDraw(void);
void __fastcall UIQuestLogTogglePanel(BOOL fMoveCursor);
void __fastcall UIQuestLogOnStates(BYTE *pbCmd);
void __fastcall UIQuestLogOnQuestCommandCounts(SCMD_49 *ptCmd);
void __fastcall UIQuestLogOnPanelClosed(void);
void __fastcall UIQuestLogDrawOpenButton(void);
void __fastcall UIQuestLogOnUpdate(DWORD dwUnused1, BYTE *pbCmd);
void __fastcall UIQuestLogOnButtonPanelClosed(void);
void __fastcall UIQuestLogClearStateRows(void);
void __fastcall UIQuestLogClearActSelections(void);
BOOL __fastcall UIQuestLogTestQuestFlagsClear(DWORD dwQuest);

void __fastcall UIRestartInitMenus(void);
void __fastcall UIRestartShutdownMenus(void);
void __fastcall UIRestartOpenMenu(BOOL fClose, DWORD dwMenu);
void __fastcall UIRestartCloseMenu(BOOL fRestore);
void __fastcall UIRestartDrawMenu(void);
void __fastcall UIRestartLoadAlwaysRun(void);
void __fastcall UIRestartSaveAlwaysRun(void);
void __fastcall UIRestartDrawMiniPanel(void);
void __fastcall UIRestartInitMiniPanel(void);
void __fastcall UIRestartShutdownMiniPanel(void);
BOOL __fastcall UIRestartTestPointOnMiniPanel(int nX, int nY);

void __fastcall UIShowItemsDraw(void);

WORD __fastcall UISkillDescGetNameStringIndex(int nSkill, int nKind);
void __fastcall UISkillDescDrawTreeHint(int nSkill, int nLevel, int nCharges, int nX, int nY);
void __fastcall UISkillDescDrawButtonHint(int nSkill, DWORD dwColor, int nLevel, int nCharges, int nX, int nY);
void __fastcall UISkillDescDrawRequiredHint(int nSkill, int nLevel, int nCharges, int nX, int nY);
void __fastcall UISkillDescDrawSheetSkills(void);
int __fastcall UISkillDescCalcSheetRating(BOOL fLeft);

extern struct SKILLTREECHARTBLOCK sgtSkillTreeChartBlock;
void __fastcall UISkillstreeSetRequestAnswered(void);
void __fastcall UISkillstreeLoadChart(void);
void __fastcall UISkillstreeUnloadChart(void);
void __fastcall UISkillstreeSetTabColor(void);
void __fastcall UISkillstreeDrawPanel(void);

extern struct SPELLSELBLOCK sgtSpellSelBlock;
extern struct SPELLSELSCROLLBLOCK sgtSpellSelScrollBlock;
void __fastcall UISpellselInit(void);
void __fastcall UISpellselShutdown(void);
HCELFILE __fastcall UISpellselGetClassIconCel(const SKILLSTXT *ptSkillTxt);
void __fastcall UISpellselSetLeftShown(DWORD dwValue);
DWORD __fastcall UISpellselCalcIconMode(UNIT *ptUnit, DWORD dwSkill);
void __fastcall UISpellselDrawSkillHint(SKILLSTXT *ptSkill, DWORD dwIconMode, DWORD dwLevel, int nCharges, int nX, int nY);
void __fastcall UISpellselDrawSkillIcon(HCELFILE hCelFile, SKILLSTXT *ptSkill, int nOwner, int nCharges, DWORD dwIconMode, int nX, int nY, DWORD dwLeftSkill);
void __fastcall UISpellselDraw(void);
DWORD __fastcall UISpellselGetNumScrollIdentify(void);
DWORD __fastcall UISpellselGetNumScrollTownportal(void);
DWORD __fastcall UISpellselGetNumBookIdentify(void);
DWORD __fastcall UISpellselGetNumBookTownportal(void);
void __fastcall UISpellselCycleKey(int nStep);
void __fastcall UISpellselUnbindEmptyScrollKeys(void);
void __fastcall UISpellselBindKeyAtPointer(int nKey);
void __fastcall UISpellselUseKey(int nKey);
void __fastcall UISpellselSetKeyBinding(DWORD dwKey, int nSkill, DWORD dwHand, int nOwner);

TEXTLINE *__fastcall UITextCreateLines(const WCHAR *pwszText, DWORD *pdwLines, int nWidth);
void __fastcall UITextInit(void);
void __fastcall UITextShutdown(void);
void __fastcall UITextSetDisplayBeta(DWORD dwValue);
void __fastcall UITextSetKeptUnit(UNIT *ptUnit);
void __fastcall UITextClearKeptUnit(void);
void __fastcall UITextDraw(DWORD hView);
void __fastcall UITextAddGlobalMessage(const WCHAR *pwszText, BYTE bColor);
void __fastcall UITextSetDoneCallback(PFNTEXTDONE pfnDone, DWORD dwContext);
void __fastcall UITextBeginNpcScroll(UNIT *ptUnit, WORD wString, DWORD dwUnused3);
void __fastcall UITextBeginScroll(WORD wString, BOOL fBottom, BOOL fQuestEvent);
UNIT *__fastcall UITextGetScrollUnit(void);
void __fastcall UITextShowEventMessage(SCMD_53 *ptCmd);
void __fastcall UITextShowOverheadMessage(SCMD_20 *ptCmd);
void __fastcall UITextFreeChatNode(DWORD hNode);
void __fastcall UITextShowPlayerChat(SCMD_1F *ptCmd);
void __fastcall ChatWin2Unicode(Unicode *pwszDest, const char *pszSrc, int nLanguage);
void __fastcall UITextClearUnitChat(SCMD_69 *ptCmd);
DWORD __fastcall UITextGetTextList(void);
const WORD *__fastcall UITextGetKeyString(WORD wKey);
void __fastcall UITextEndScrollFreeList(void);
BOOL __fastcall UITextEndInput(void);
void __fastcall UITextOnScrollPanelClosed(void);
void __fastcall UITextDrawScroll(void);
void __fastcall UITextSetScrollRunes(SCMD_49 *ptCmd);
void __fastcall UITextOpenScroll(UNIT *ptItem, ITEMSTXT *ptItemStats);
BOOL __fastcall UITextIsScrollUp(void);
void __fastcall UITextFreeMessages(void);
void __fastcall UITextCreateMessageLog(void);
void __fastcall UITextDestroyMessageLog(void);
void __cdecl UITextExpireGlobalMessages(void);
void __fastcall UITextShowSpeechForSound(UNIT *ptUnit, int nSound);

void __fastcall UITradeSetStateNone(void);
void __fastcall UITradeCancel(void);
void __fastcall UITradeUpdateFrame(void);
void __fastcall UITradeSetPanelOpened(void);
void __fastcall UITradeCancelPanelClosed(DWORD dwArg1);
void __fastcall UITradeGiveUp(void);
void __fastcall UITradeOnServerEvent(BYTE *pbCmd);
void __fastcall UITradeOnPartnerName(BYTE *pbCmd);
const WORD *__fastcall UITradeGetPartnerName(void);
void __fastcall UITradeAccept(DWORD dwArg);
void __fastcall UITradeWithdrawAccept(void);
void __fastcall UITradeSetGoldOffered(DWORD dwValue, BYTE bWhich);
int __fastcall UITradeGetPartnerGold(void);
int __fastcall UITradeGetOwnGold(void);
void __fastcall UITradeChangeGoldOffer(DWORD dwOffer);
BOOL __fastcall UITradeUpdateGiveUpTimeout(void);

extern BOOL sgfUi101436d0;
extern BOOL sgfUi101436d4;
extern BOOL sgfUi101436d8;
HCELFILE __fastcall UILoadCel(const char *pszName);
void __fastcall UIInit(void);
void __fastcall UIShutdown(void);
void __fastcall UIResetActPanels(void);
DWORD __fastcall UIIdentity(DWORD dwValue);
void __fastcall UIUpperCaseText(WORD *pwszText);
WORD *__fastcall UIPrependColorCode(WORD *pszSrc, int nValue);
Unicode *__fastcall UIStripColorCodes(Unicode *pszSrc);
void __fastcall UIDrawOrFormatItemName(UNIT *ptItem, WORD *pwszOut, int nSize);
void __fastcall UIDrawBoxFrame(RECT *ptRect);
void __fastcall UIDraw(DWORD dwView);
void __fastcall UIInitPanel(DWORD nUIId);
void __fastcall UIShutdownPanel(DWORD nUIId);
DWORD __fastcall UIGetState(DWORD nUIId);
DWORD __fastcall UIChangeState(DWORD nUIId, DWORD nUIState, BOOL fMoveCursor);
BOOL __fastcall UICloseOpenPanels(DWORD dwArg, BOOL fMoveCursor);
BOOL __fastcall UIGetStateUnchecked(DWORD dwUi);
HCELFILE __fastcall UIGetPentagramFile(void);
HCELFILE __fastcall UIGetFocusFile(void);
void __fastcall UIClearOpenDelay(void);
void __fastcall UIEnableOpenDelay(void);
void __fastcall UISetOpenDelay(void);
DWORD __fastcall UISendMouseMove(void);
void __fastcall UIInitPanelFiles(void);
void __fastcall UIShutdownPanelFiles(void);
const WORD *__fastcall UIGetLevelName(DWORD dwLevel);
void __fastcall UISendCursorItemBack(void);
void __fastcall UICreateNumberBox(int nKind);
void __fastcall UIRegisterAutoMapHandlers(BOOL fRegister);
HCELFILE __fastcall UILoadBuySellFile(void);
void __fastcall UISetLoadingPalette(void);
void __fastcall UIBeginLoadingScreen(void);
void __fastcall UIDrawLoadingScreen(DWORD dwStep);
void __fastcall UISetLoadingAct(DWORD dwAct);
void __fastcall UIEndLoadingScreen(void);
DWORD __fastcall UIIsLoading(void);
BOOL __fastcall UITestAnimTickDue(void);

void __fastcall UIUseItemInit(void);
void __fastcall UIUseItemShutdown(void);
void __fastcall UIUseItemCancel(void);
void __fastcall UIUseItemDrawPanel(void);
void __fastcall UIUseItemOnServerState(SCMD_51 *ptCmd);
void __fastcall UIUseItemOpenFromNpcMenu(DWORD dwArg);

UNIT *__fastcall UnitGetFromId(DWORD dwId, DWORD eTOU);
UNIT *__fastcall UnitGetFromClientId(DWORD dwId, DWORD eTOU);
UNIT *__fastcall UnitFindReferenced(UNIT *ptUnit);
void __fastcall UnitDestroyById(DWORD dwId, DWORD eType);
void __fastcall UnitDestroyClientById(DWORD dwId, DWORD eTOU);
DWORD __fastcall UnitFindRoom(int nX, int nY);
void __fastcall UnitWarpToPoint(UNIT *hUnit, int nX, int nY, DWORD dwArg4);
UNIT *__fastcall UnitCreateById(DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode);
UNIT *__fastcall UnitCreatePlayer(DWORD dwId, DWORD dwClass, int nX, int nY, BYTE *pbArg5);
UNIT *__fastcall UnitCreateObject(DWORD dwId, DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode, BYTE bMode, BYTE bArg8);
UNIT *__fastcall UnitCreateMonster(CUNITNEWARGS *ptArgs, BYTE *pbArg2, BYTE *pbArg3, WORD wNameNumber, DWORD dwClientMade);
UNIT *__fastcall UnitCreateWithClientId(DWORD dwClass, int nX, int nY, DWORD eTOU, DWORD dwItemMode);
void __fastcall UnitAdjustRoomPlayerUnits(UNIT *ptUnit, BYTE bOld, BYTE bNew);
void __fastcall UnitCreateRoomPresets(GAMEROOM *ptRoom);
DWORD __fastcall UnitInitTables(void);
void __fastcall UnitFreeAll(void);
void __fastcall UnitUpdateAll(void);
void __fastcall UnitChangeControlUnit(UNIT *ptUnit);
UNIT *__fastcall UnitGetPlayer(void);
UNIT *__fastcall UnitGetControlUnit(void);
BOOL __fastcall UnitTestNoControlUnitOrDead(void);
DWORD __fastcall UnitGetGfx(UNIT *ptUnit);
void __fastcall UnitSetFirstShift(UNIT *ptUnit, DWORD dwFirstShift);
DWORD __fastcall UnitGetFirstShift(UNIT *ptUnit);
void __fastcall UnitSetShift(UNIT *ptUnit, DWORD dwShift);
DWORD __fastcall UnitGetShift(UNIT *ptUnit);
BOOL __fastcall UnitTestPointOnWarpTile(UNIT *ptUnit, int nX, int nY);
BOOL __fastcall UnitTestSelectedUnit(UNIT *ptUnit);
BOOL __fastcall UnitTestSelect(UNIT *ptUnit, int nX, int nY, BOOL fExact);
void __fastcall UnitSetTargetFromId(UNIT *ptUnit, DWORD eTOU, DWORD dwId);
void __fastcall UnitTurnToFollowed(UNIT *ptUnit, DWORD dwImmediate);
void __fastcall UnitSetModeFacingControlUnit(UNIT *ptUnit);
void __fastcall UnitTurnControlUnitToUnit(UNIT *ptUnit);
BOOL __fastcall UnitTestPlayerModeForClick(UNIT *ptUnit, DWORD hSkill);
DWORD __fastcall UnitGetControlRoom(void);
void __fastcall UnitUpdateObjects(void);
UNITPACKETS *__fastcall UnitGetPackets(UNIT *ptUnit);
void __fastcall UnitSetPackets(UNIT *ptUnit, UNITPACKETS *ptPacket);
void __fastcall UnitSetAlive(UNIT *ptUnit);
void __fastcall UnitSetDead(UNIT *ptUnit);
BOOL __fastcall UnitIsDead(UNIT *ptUnit);
BOOL __fastcall UnitTestDrawnUnder(UNIT *ptUnit);
UNIT *__fastcall UnitFindPathTarget(UNIT *ptUnit);
void __fastcall UnitDestroyLight(UNIT *ptUnit);
void __fastcall UnitWalkPlayers(PFNCUNIT pfnUnitFunction);
void __fastcall UnitWalkMonsters(PFNCUNIT pfnUnitFunction);
void __fastcall UnitWalkObjects(PFNCUNIT pfnUnitFunction);
const WORD *__fastcall UnitGetName(UNIT *ptUnit);
BOOL __fastcall UnitUpdateDrawColorCount(UNIT *ptUnit);
void __fastcall UnitSetDrawColorCount(UNIT *ptUnit);
void __fastcall UnitSetLightRadius(UNIT *ptUnit, DWORD dwValue);
void __fastcall UnitDestroyInventoryItems(UNIT *hUnit, BOOL fKeepHeld);
void __fastcall UnitAddOverlay(UNIT *ptUnit, DWORD dwOverlay, DWORD dwFrames);
BOOL __fastcall UnitTestSelectEnemy(UNIT *hControlUnit, UNIT *ptUnit);
BOOL __fastcall UnitTestSelectPet(UNIT *hControlUnit, UNIT *ptUnit);
BOOL __fastcall UnitTestSelectAlly(UNIT *hControlUnit, UNIT *ptUnit);

WORD __fastcall FriendlyGetUnitParty(UNIT *ptUnit);
void __fastcall FriendlyNothing(void);
void __fastcall FriendlyNothingFourth(DWORD dwUnit, DWORD dwTarget);

DWORD __fastcall ItemSetStatLights(UNIT *ptUnit, DWORD dwItem);
void __fastcall ItemSetListStatLights(UNIT *ptUnit, DWORD dwItem, DWORD dwClearList);
void __fastcall ItemRemoveStatsFromUnit(UNIT *hItem, UNIT *hUnit, DWORD dwArg3, DWORD dwClampToMax);
void __fastcall ItemChangeMode(UNIT *ptUnit, DWORD hRoom, int nX, int nY, int nMode, BOOL fNewItem);
void __fastcall ItemDestroy(UNIT *ptUnit);
void __fastcall ItemUpdate(UNIT *ptUnit);
void __fastcall ItemOnMode(DWORD dwMode, UNIT *ptUnit, DWORD dwArg3, DWORD dwNewMode);
void __fastcall ItemOnSpawn(SCMD_ITEM *ptCmd);
void __fastcall ItemOnSpawnOnCursor(SCMD_ITEM *ptCmd);
void __fastcall ItemOnDrop(SCMD_ITEM *ptCmd);
void __fastcall ItemOnGround(SCMD_ITEM *ptCmd);
void __fastcall ItemOnToGrid(SCMD_ITEM *ptCmd);
void __fastcall ItemOnGridToCursor(SCMD_ITEM *ptCmd);
void __fastcall ItemOnWornItemsRecount(SCMD_40 *ptCmd, BOOL fClampToMax);
void __fastcall ItemOnWornItemsRetest(SCMD_40 *ptCmd);
void __fastcall ItemOnToBodyLoc(SCMD_ITEM *ptCmd);
void __fastcall ItemOnSwapHands(SCMD_ITEM *ptCmd);
void __fastcall ItemOnBodyLocToCursor(SCMD_ITEM *ptCmd);
void __fastcall ItemOnBodyLocCursor(SCMD_ITEM *ptCmd);
void __fastcall ItemOnStatEmptyCursor(SCMD_ITEM *ptCmd);
void __fastcall ItemOnTradeUnitItem(SCMD_TRADEITEM *ptCmd);
void __fastcall ItemOnGridCursor(SCMD_ITEM *ptCmd);
void __fastcall ItemOnToBelt(SCMD_ITEM *ptCmd);
void __fastcall ItemOnBeltToCursor(SCMD_ITEM *ptCmd);
void __fastcall ItemOnBeltCursor(SCMD_ITEM *ptCmd);
DWORD __fastcall ItemGetSound(UNIT *hItem);
DWORD __fastcall ItemGetSoundRemapped(UNIT *hItem);
DWORD __fastcall ItemSetWeaponClassesNone(void);
void __fastcall ItemOnStat(SCMD_37 *ptCmd);
void __fastcall ItemOnCursorFlag(SCMD_38 *ptCmd);
void __fastcall ItemOnFlag(SCMD_39 *ptCmd);
void __fastcall ItemOnBodyLocToGrid(SCMD_ITEM *ptCmd);
void __fastcall ItemOnCursorItemFree(SCMD_3B *ptCmd);
void __fastcall ItemOnToCursor(SCMD_ITEM *ptCmd);
void __fastcall ItemOnToSocket(SCMD_ITEM *ptCmd);
void __fastcall ItemOnGridToBodyLoc(SCMD_ITEM *ptCmd);
UNIT *__fastcall ItemOnRemake(SCMD_ITEM *ptCmd);
void __fastcall ItemOnStatListFree(SCMD_6F *ptCmd);
void __fastcall ItemCreateStatList(UNIT *hItem);
BOOL __fastcall ItemTestStatListOrPlayerState(UNIT *hUnit);
void __fastcall ItemOnUsable(SCMD_70 *ptCmd);
void __fastcall ItemOnRemakeOnCursor(SCMD_ITEM *ptCmd);
int __fastcall ItemCalcWeaponAttackRate(UNIT *hItem);
void __fastcall ItemRemoveWornItems(UNIT *ptUnit);

void __fastcall MissileSetLightSwitch(DWORD dwValue);
void __fastcall MissileCreateUnitData(UNIT *ptUnit, DWORD hRoom, int nX, int nY, DWORD dwClass);
void __fastcall MissileDestroyUnit(UNIT *ptUnit);
void __fastcall MissileSpawnOnDisc(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwMissile, DWORD dwOneIn);
void __fastcall MissileSpawnRing(UNIT *ptUnit, DWORD dwMissile, int nKind);
void __fastcall MissileUpdate(UNIT *ptUnit);
UNIT *__fastcall MissileSpawnFromArgs(CMISSILEARGS *ptCreate);
UNIT *__fastcall MissileSpawnAtPosition(UNIT *ptUnit, DWORD dwMissile, int nX, int nY, DWORD dwLevel);
UNIT *__fastcall MissileSpawnTowardsPosition(UNIT *ptUnit, DWORD dwMissile, int nX, int nY, DWORD dwLevel);
UNIT *__fastcall MissileSpawnWithParticles(UNIT *ptUnit, DWORD dwMissile, DWORD dwX, DWORD dwY, DWORD dwLevel, DWORD dwFallHeight);

extern struct MONREGIONBLOCK sgtMonRegionBlock;
void __fastcall MonRegionInit(void);
void __fastcall MonRegionRegenerate(DWORD dwSeed);
DWORD *__fastcall MonRegionGet(BOOL *pfMade);

DWORD __fastcall MonsterGetSkillStartSound(UNIT *ptUnit, DWORD dwClass, DWORD dwDefault, DWORD dwLevel);
DWORD __fastcall MonsterSelectSkillOverlay(UNIT *ptUnit, DWORD dwClass, DWORD dwDefault, DWORD dwLevel);
CMONSTERDATA *__fastcall MonsterCreateData(WORD wFlags);
const WORD *__fastcall MonsterGetName(CMONSTERDATA *ptMonData);
void __fastcall MonsterSetName(CMONSTERDATA *ptMonData, const WORD *pwszName);
CMONUNIQUE *__fastcall MonsterGetUnique(CMONSTERDATA *ptMonData);
CMONAI *__fastcall MonsterGetAi(CMONSTERDATA *ptMonData);
BOOL __fastcall MonsterTestDataFlag(CMONSTERDATA *ptMonData, WORD wMask);
void __fastcall MonsterSetDataFlag(CMONSTERDATA *ptMonData, DWORD dwMask, BOOL fSet);
int *__fastcall MonsterGetAiWaitCounter(CMONAI *ptAi);
DWORD *__fastcall MonsterGetAiIdSlot(CMONAI *ptAi);
DWORD __fastcall MonsterAiGetField10(CMONAI *ptAi);
DWORD *__fastcall MonsterGetAiDoneFlag(CMONAI *ptAi);
void __fastcall MonsterCreateLight(UNIT *ptUnit);
BOOL __fastcall MonsterIsChampion(UNIT *ptUnit);
BOOL __fastcall MonsterIsUnique(UNIT *ptUnit);
BOOL __fastcall MonsterIsMinion(UNIT *ptUnit);
BOOL __fastcall MonsterIsSuperUnique(UNIT *ptUnit);
void __fastcall MonsterCreate(UNIT *ptUnit, DWORD hRoom, int nX, int nY, DWORD dwClass, DWORD dwMode);
void __fastcall MonsterDestroy(UNIT *ptUnit);
void __fastcall MonsterUpdate(UNIT *ptUnit);
void __fastcall MonsterSpawnBleedMissiles(UNIT *ptUnit, BOOL fChance);
void __fastcall MonsterOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptParams);
void __fastcall MonsterApplyPetRecord(UNIT *ptUnit, MONUNIQUE100B4080 *ptArg);
BOOL __fastcall MonsterTestNotUniqueNorSuper(UNIT *ptUnit);

CMONUNIQUE *__fastcall MonUniqueCreateRecord(void);
void __fastcall MonUniqueDestroyRecord(CMONUNIQUE *ptUnique);
DWORD *__fastcall MonUniqueGetMods(CMONUNIQUE *ptUnique);
WORD *__fastcall MonUniqueGetNameNumber(CMONUNIQUE *ptUnique);
void __fastcall MonUniqueSetHitFlag(CMONUNIQUE *ptUnique, BOOL fSet);
void __fastcall MonUniqueApplyMods(UNIT *ptUnit);
void __fastcall MonUniqueRunModsAtModeStart(UNIT *ptUnit);
void __fastcall MonUniqueRunModsAtModeEnd(UNIT *ptUnit);
void __fastcall MonUniqueRunModsAtFrame(UNIT *ptUnit);
void __fastcall MonUniqueRunModsAtHit(UNIT *ptUnit);
void __fastcall MonUniqueRunModsAtMissile(UNIT *ptUnit, UNIT *ptMissile);
void __fastcall MonUniqueWriteModsText(UNIT *ptUnit, WORD *pwszText, int nMax);

BOOL __fastcall ObjectUpdateEnvEffect(UNIT *ptUnit, BOOL fNoGfx);
void __fastcall ObjectCreate(UNIT *ptUnit, DWORD hRoom, int nX, int nY, DWORD dwClass, BYTE bMode);
void __fastcall ObjectAddClassOverlay(UNIT *ptUnit);
void __fastcall ObjectDestroy(UNIT *ptUnit);
void __fastcall ObjectUpdate(UNIT *ptUnit);
void __fastcall ObjectCreateShrine(UNIT *ptUnit);
void __fastcall ObjectOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs);
BYTE __fastcall ObjectUpdateByClientFn(UNIT *ptUnit);
void __fastcall ObjectSetPortalInfo(SCMD_59 *ptCmd);
char *__fastcall ObjectGetOwnerName(UNIT *ptUnit);
DWORD __fastcall ObjectSetOwnerName(UNIT *ptUnit, const char *pszName);

void __fastcall PlayerCreate(UNIT *ptUnit, DWORD hRoom, int nX, int nY);
void __fastcall PlayerDestroy(UNIT *ptUnit);
void __fastcall PlayerUpdate(UNIT *ptUnit);
DWORD __fastcall PlayerOnMode(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs, DWORD dwForce);
BOOL __fastcall PlayerTestSkillInReach(DWORD hSkill, UNIT *hTarget, DWORD *pdwArg3, DWORD *pdwArg4);
void __fastcall PlayerSetButtonUp(void);
BOOL __fastcall PlayerOnMouseButton(DWORD dwButton, DWORD dwX, DWORD dwY, WORD wFlags);
void __fastcall PlayerRemoveBodyItems(SCMD_67 *ptCmd);
DWORD __fastcall PlayerTeleportToPoint(UNIT *ptUnit, DWORD hRoom, int nX, int nY);

PLAYERLISTINFO *__fastcall PlayerListCreate(void);
void __fastcall PlayerListDestroy(PLAYERLISTINFO *ptInfo);
void __fastcall PlayerListAddPlayer(DWORD dwId, DWORD dwId2);
void __fastcall PlayerListSetFlags(DWORD dwId, DWORD dwId2, DWORD dwMask, DWORD dwSet);
DWORD __fastcall PlayerListGetFlagsMasked(DWORD dwId, DWORD dwId2, DWORD dwMask);
void __fastcall PlayerListSetFlagsWord(DWORD dwId, DWORD dwId2, DWORD dwValue);

void __fastcall PlrSkillsOnDrawBeforePlayer(UNIT *ptUnit, DWORD dwLight);
void __fastcall PlrSkillsOnDrawBeforeMonster(UNIT *ptUnit, DWORD dwLight);
void __fastcall PlrSkillsOnDrawAfterPlayer(UNIT *ptUnit, DWORD dwLight);
void __fastcall PlrSkillsUpdateStatesFromServer(UNIT *ptUnit, BYTE *pbData);
void __fastcall PlrSkillsAddState(UNIT *ptUnit, DWORD dwState, DWORD dwValue);
void __fastcall PlrSkillsAddStateTwoValues(UNIT *ptUnit, DWORD dwState, DWORD dwValue, DWORD dwValue2);

void __fastcall UnitInitGFX(UNIT *ptUnit);
void __fastcall UnitGfxDraw(UNIT *ptUnit, DWORD dwLight, DWORD fForce);

void __fastcall UnitModeRemoveStaleTarget(UNIT *hUnit);
void __fastcall UnitModeSnapToSquare(UNIT *ptUnit);
DWORD __fastcall UnitModeFindPathToPoint(UNIT *ptUnit, DWORD dwX, DWORD dwY);
void __fastcall UnitModeApplyServerPosition(UNIT *ptUnit, DWORD dwServerX, DWORD dwServerY, DWORD dwToleranceKind, DWORD dwTargetX, DWORD dwTargetY);
void __fastcall UnitModeWalkToPoint(UNIT *hUnit, int nX, int nY, BOOL fServer);
DWORD __fastcall UnitModeFindPathToUnit(UNIT *ptUnit, DWORD eTOU, DWORD dwId);
BOOL __fastcall UnitModeUpdateWalkStep(UNIT *hUnit);
void __fastcall UnitModeUpdate(UNIT *ptUnit);
void __fastcall UnitModeSendActionOnUnit(WORD wTOU, DWORD dwId);
void __fastcall UnitModeApplyCommand(DWORD dwCmd, UNIT *ptUnit, DWORD dwArg3, DWORD dwArg4, DWORD dwUnused5);
BOOL __fastcall UnitModeDispatchByType(DWORD dwMode, UNIT *ptUnit, UNITMODEARGS *ptArgs, DWORD dwForce);
void __fastcall UnitModeRunKeptCommand(UNIT *ptUnit);

void __fastcall UnitSndSetKeptCommand(DWORD dwCmd, UNIT *ptUnit, DWORD eTOU, DWORD dwId);
DWORD __fastcall UnitSndGetKeptCommand(UNIT *ptUnit);
void __fastcall UnitSndClearKeptCommand(UNIT *ptUnit);
void __fastcall UnitSndAddHitOverlay(UNIT *ptUnit, DWORD dwMode);
void __fastcall UnitSndChangeMode(UNIT *ptUnit, DWORD dwMode);
void __fastcall UnitSndChangeModeQuiet(UNIT *ptUnit, DWORD dwMode);
void __fastcall UnitSndInit(void);
DWORD __fastcall UnitSndGetHitClassSound(UNIT *ptUnit, DWORD dwHitClass);
DWORD __fastcall UnitSndCalcHitClassLength(UNIT *ptUnit, DWORD dwHitClass);
static __inline DWORD UnitSndGetHitDelay(UNIT *ptUnit, int nLess)
{
	int nDelay;

	nDelay = (int)UnitSndCalcHitClassLength(ptUnit, UnitGetStateByte(ptUnit)) - nLess;
	if (nDelay < 0)
		return 0;
	return nDelay;
}
void __fastcall UnitSndAddInstance(UNIT *ptUnit, DWORD hInst);
void __fastcall UnitSndRemoveInstance(UNIT *ptUnit, DWORD hInst);
DWORD __fastcall UnitSndFindInstanceInGroup(UNIT *ptUnit, DWORD dwSound);
DWORD __fastcall UnitSndGetFirstInstance(UNIT *ptUnit);
void __fastcall UnitSndRemoveInstances(UNIT *ptUnit, DWORD dwForce);
DWORD __fastcall UnitSndGetFootstepSound(UNIT *ptUnit, BOOL fRun);
void __fastcall UnitSndUpdateFootsteps(UNIT *ptUnit);
void __fastcall UnitSndRemoveSkillSounds(UNIT *ptUnit);
void __fastcall UnitSndUpdateModeSounds(UNIT *ptUnit);
void __fastcall UnitSndPlayHitSounds(UNIT *ptUnit, DWORD dwMode, BOOL fDelay);
void __fastcall UnitSndPlayModeSounds(UNIT *ptUnit, DWORD dwMode, BOOL fMode);
void __fastcall UnitSndPlayPlayerEvent(UNIT *ptUnit, WORD wEvent);
void __fastcall UnitSndPlayEventById(DWORD dwId, BYTE bType, WORD wEvent);
void __fastcall UnitSndPause(UNIT *ptUnit, int nCount);
void __fastcall UnitSndPlayLevelSong(void);
void __fastcall UnitSndPlayCreateSound(UNIT *ptUnit);

BOOL __fastcall SoundChanReadHeaderWave(SOUNDHEADER *ptHeader);
void __fastcall SoundChanSetEnviron(int eSoundEnviron);
SOUNDCHANNEL *__fastcall SoundChanPlayInst(SOUNDINST *ptInst);
void __fastcall SoundChanStop(SOUNDCHANNEL *ptChannel);
void __fastcall SoundChanStopAll(void);
void __fastcall SoundChanUpdateSample(SOUNDCHANNEL *ptChannel);
BOOL __fastcall SoundChanGetActive(void);
BOOL __cdecl SoundChanIsActive(void);
void __fastcall SoundChanReleaseFinished(void);
DWORD __fastcall SoundChanGetStreamPosition(SOUNDCHANNEL *ptChannel);
void __fastcall SoundChanInit(void);
void __fastcall SoundChanShutdownForHdr(void);
BOOL __cdecl SoundChanTestMixer3D(void);
BOOL __fastcall SoundChanTestMixerEax(void);
SOUNDCHANNEL *__fastcall SoundChannelFind(int eSound);
BOOL __fastcall SoundChanIsBufferPlaying(SOUNDCHANNEL *ptChannel);

void __fastcall SoundEnvReset(void);
void __fastcall SoundEnvUpdate(DWORD dwTick);

SOUNDHEADER *__fastcall SoundHdrGet(int eSound);
int __fastcall SoundHdrGetGroupFirst(int eSound);
BYTE __fastcall SoundHdrGetGroupSize(int eSound);
DWORD __fastcall SoundHdrGetLoop(int eSound);
DWORD __fastcall SoundHdrGetPlayerLevelId(void);
DWORD __fastcall SoundHdrGetPlayerSoundEnv(void);
SOUNDENVIRON *__fastcall SoundHdrGetEnviron(int eSoundEnviron);
void __fastcall SoundHdrInit(void);
void __fastcall SoundHdrShutdown(void);
void __fastcall SoundHdrChangeRefCount(int eSound, int nDelta);
void __fastcall SoundHdrClearRefCount(int eSound);
DWORD __fastcall SoundHdrGetTick(void);
void __fastcall SoundHdrUpdateFrame(void);
void __fastcall SoundHdrStopAll(void);
void __fastcall SoundHdrLoadWave(int eSound, BOOL fWait, BOOL fRecent);
float __fastcall SoundHdrGetFalloffNear(int eSound);
float __fastcall SoundHdrGetFalloffFar(int eSound);
int __fastcall SoundHdrRollGroupSound(int eSound);
void __fastcall SoundHdrSetWaveBudget(DWORD dwBytes);
void __fastcall SoundHdrWriteFilename(int eSound, char *szFilename);
void __fastcall SoundHdrMarkWaveUsed(int eSound);
void __fastcall SoundHdrNothing(void);

extern int sgnSoundInst1011ae60;
extern int sgnSoundInst1011ae64;
BOOL __fastcall SoundInstTestOnChannel(DWORD hInst);
BOOL __fastcall SoundInstTestChannelPlaying(DWORD hInst);
void __fastcall SoundInstRemoveUnitMaybeStop(DWORD hInst, UNIT *hUnit, BOOL fForce);
void __fastcall SoundInstStopByHandle(DWORD hInst);
DWORD __fastcall SoundInstFindHandleBySound(int eSound);
void __fastcall SoundInstSetHandlePlace(DWORD hInst, int nX, int nY, int nZ);
DWORD __fastcall SoundInstCreateOrReuse(int eSound, UNIT *hUnit, DWORD dwDelay, DWORD dwFlags, DWORD dwStream);
int __fastcall SoundInstGetVolume(DWORD hInst);
void __fastcall SoundInstSetVolume(DWORD hInst, int nVolume);
void __fastcall SoundInstFadeToVolume(DWORD hInst, int nVolume, DWORD dwFadeBeginDelay, DWORD dwFadeTicks);
BOOL __fastcall SoundInstHasMultipleUnits(DWORD hInst);
void __fastcall SoundInstStopSound(int eSound);
void __fastcall SoundInstStopSongs(void);
void __fastcall SoundInstStopAmbienceExcept(int nKeep1, int nKeep2);
void __fastcall SoundInstStopEventExcept(int nKeep1, int nKeep2);
void __fastcall SoundInstStopSpeech(void);
void __fastcall SoundInstStopAll(void);
BOOL __fastcall SoundInstTestSpeechNotReleased(void);
BOOL __fastcall SoundInstTestMusicNotReleased(void);
int __fastcall SoundInstGetSound(DWORD hInst);
void __fastcall SoundInstUpdate(DWORD dwTick);
void __fastcall SoundInstInit(void);
void __fastcall SoundInstShutdown(void);
DWORD __fastcall SoundInstGetStreamPosition(DWORD hInst);
BOOL __fastcall SoundInstTestOrderedBefore(SOUNDINST *ptInst, SOUNDINST *ptOther, BOOL fDistance, BOOL fAge);
BOOL __fastcall SoundInstTestUnitHeard(UNIT *ptUnit);
BOOL __fastcall SoundInstTestUnitSpeechPlaying(UNIT *ptUnit);
void __fastcall SoundInstToggleSpeech(void);

void __fastcall SoundSongInit(void);
void __fastcall SoundSongUpdate(DWORD dwTick);
DWORD __fastcall SoundSongScheduleQuest(int eSound, DWORD dwDelay, DWORD dwLength, DWORD nBlock, int eVoice, DWORD dwVoiceDelay, BOOL fVoice);
void __fastcall SoundSongDelayQuestUnitSound(DWORD dwDelay, BOOL fVoice);
DWORD __fastcall SoundSongRollBelow(DWORD nRange);
DWORD __fastcall SoundSongRollBetween(DWORD dwFrom, DWORD dwTo);
int __fastcall SoundSongRollSigned(int nRange);
long double __stdcall SoundSongCalcDistance(float flX, float flY);

void __stdcall CursorOnButtonDown(_PARAMS *ptMsg);
void __stdcall CursorOnButtonUp(_PARAMS *ptMsg);
void __fastcall CursorSetBuySellItem(UNIT *hItem, DWORD dwCursorFrame);
void __fastcall CursorSetBuySell(DWORD dwCursorFrame, BOOL fArg2);
void __fastcall CursorSetHeldItem(UNIT *hItem);
UNIT *__fastcall CursorGetHeldItem(void);
BOOL __fastcall CursorInit(int nLeft);
void __fastcall CursorShutdown(void);
void __fastcall CursorDraw(void);
DWORD __fastcall CursorGetX(void);
DWORD __fastcall CursorGetY(void);
int __fastcall UIGetWorldClickLimitY(void);
void __fastcall CursorSetGameAreaPos(int nX, int nY);
DWORD __fastcall CursorGetState(void);

extern DWORD sgdwNeedPlayDisc;
void __fastcall GfxDrawFrameNoOp(int nUnused1, int nUnused2);
BOOL __fastcall GfxUnitHasOverlay(UNIT *ptUnit, DWORD dwOverlay);
void __fastcall GfxUnitUpdateOverlays(UNIT *ptUnit);
BYTE *__fastcall GfxUnitFindCofData(UNIT *ptUnit, DWORD dwMode);
GFXCOFNODE *__fastcall GfxUnitFindCofNode(UNIT *ptUnit, DWORD dwWClassToken, DWORD dwMode);
GFXCOFNODE *__fastcall GfxUnitLoadCofNode(UNIT *ptUnit, DWORD dwWClassToken, DWORD dwMode);
void __fastcall GfxInit(DWORD dwBytes);
DWORD __fastcall GfxShutdown(void);
DWORD __fastcall GfxCreateUnitInfo(void);
void __fastcall GfxDestroyUnitInfo(UNIT *ptUnit);
void __fastcall GfxUnitFreeCofNodesKeepDeath(UNIT *ptUnit);
BOOL __fastcall GfxUnitDrawShadow(UNIT *ptUnit);
BOOL __fastcall GfxItemDrawInPanel(UNIT *hItem, int nX, int nY);
BOOL __fastcall GfxUnitDraw(UNIT *ptUnit, DWORD dwLight, int nX, int nY, DWORD dwArg5, DWORD dwWithOverlays);
void __fastcall GfxDrawRect(int nX, int nY, int nWidth, int nHeight, BYTE bColor, DWORD dwEnvIndex);
void __fastcall GfxUnitFreeSetsAndFlags(UNIT *ptUnit);
void __fastcall GfxUnitSetAllModesLoaded(UNIT *ptUnit, BYTE bLoaded);
void __fastcall GfxUpdateNearSets(DWORD dwArg);
PARTICLE *__fastcall GfxUnitGetParticle(UNIT *ptUnit);
void __fastcall GfxUnitSetParticle(UNIT *ptUnit, PARTICLE *ptParticle);
void __fastcall GfxUnitAddOverlay(UNIT *ptUnit, DWORD dwOverlay, DWORD dwType, DWORD dwFrameRange, DWORD dwArg5, DWORD dwArg6, DWORD dwArg7, DWORD dwRateRange);
void __fastcall GfxUnitRemoveOverlayClass(UNIT *ptUnit, DWORD dwUnused2, DWORD dwOverlay);
void __fastcall GfxUnitRemoveAllOverlays(UNIT *ptUnit);
void __fastcall GfxInfoSetFirstShift(DWORD dwGfx, DWORD dwFirstShift);
DWORD __fastcall GfxInfoGetFirstShift(DWORD dwGfx);
void __fastcall GfxInfoSetShift(DWORD dwGfx, DWORD dwShift);
DWORD __fastcall GfxInfoGetShift(DWORD dwGfx);
void __fastcall GfxUnitLoadSet(UNIT *ptUnit, DWORD dwArg2);
void __fastcall GfxUnitSetTypeModesNotLoaded(UNIT *ptUnit, int nArg2);
void __fastcall GfxUnitLoadCelOffsets(UNIT *ptUnit, DWORD dwComponent, int *pnX, int *pnY);
BOOL __fastcall GfxUnitTestPointOnPicture(UNIT *ptUnit, int nUnitX, int nUnitY, int nX, int nY);
BOOL __fastcall GfxUnitTestOnScreen(UNIT *ptUnit, int nX, int nY, DWORD dwUnused4, BOOL fShadow);
void __fastcall GfxLoadActCofTable(BYTE bAct);
void __fastcall GfxLoadPlayerCofTable(void);
DWORD __fastcall GfxFreeActCofTable(void);
void __fastcall GfxLoadMonsterClassSets(int eClass, DWORD dwLoadCels);
void __fastcall GfxLoadLevelSets(BYTE bAct);
void __fastcall GfxPlayerRevive(UNIT *ptUnit);
DWORD __fastcall GfxGetMemory(void);
DWORD __fastcall GfxGetCofMemory(void);
DWORD __fastcall GfxGetCofMemoryMax(void);
void __fastcall GfxLoadActPaletteShifts(BYTE bAct);
GFXCLASSSETS *__fastcall GfxGetMonsterClassSets(DWORD dwClass);
void __fastcall GfxUnitLoadAllMonsterSets(UNIT *ptUnit);

void __fastcall GFXUTILInitTokenCodes(void);
DWORD __fastcall GfxUtil100d25b0(UNIT *ptUnit);
DWORD __fastcall GFXUTILUnitGetMode(UNIT *ptUnit);
DWORD __fastcall GFXUTILUnitGetClass(UNIT *ptUnit);
DWORD __fastcall GFXUTILUnitGetDrawInventory(UNIT *ptUnit);
void __fastcall GFXUTILUnitGetCelSize(UNIT *ptUnit, DWORD dwDirection, DWORD dwFrame, DWORD *pdwWidth, DWORD *pdwHeight);
BOOL __fastcall GFXUTILUnitTestCelOnScreen(UNIT *ptUnit, int nX, int nY);
BOOL __fastcall GFXUTILCelTestOnScreen(D2CEL *hCel, int nX, int nY, BOOL fWiden);
BOOL __fastcall GFXUTILDoesUnitUseComponent(UNIT *ptUnit, int eComponent);
DWORD __fastcall GFXUTILUnitGetCelContext(D2CELCONTEXT *ptCelContext, UNIT *ptUnit, DWORD dwCelFile, DWORD dwDirection, DWORD dwFrame, DWORD *pdwArg6, BYTE bComponent, DWORD dwMode);
DWORD __fastcall GFXUTILPopSlotGetCelContext(D2CELCONTEXT *ptCelContext, DWORD dwDirection, DWORD dwFrame, int eComponent, DWORD dwMode, DWORD dwWClass, GFXCOFDATA *ptCofData, MONPOPSLOT *ptSlot, MONSTATS *ptUnused9, DWORD dwVariation);
GFXCOFHEADER *__fastcall GFXUTILCofGetHeader(BYTE *lpbCofData);
DWORD __fastcall GFXUTILCofHasLayerDrawMode(BYTE *lpbCofData, int eComponent);
DWORD __fastcall GFXUTILCofTestLayerShadow(BYTE *lpbCofData, int eComponent);
BYTE *__fastcall GFXUTILCofGetFrameComponents(BYTE *lpbCofData, DWORD dwDirection, DWORD dwFrame);
DWORD __fastcall GFXUTILCofGetLayerDrawMode(BYTE *lpbCofData, int eComponent);
BOOL __fastcall GFXUTILUnitHasSets(UNIT *ptUnit);
BYTE __fastcall GFXUTILUnitGetModeLoaded(UNIT *ptUnit, int eComponent);
void __fastcall GFXUTILUnitSetModeLoaded(UNIT *ptUnit, int eComponent, BYTE bValue);
void __fastcall GFXUTILUnitUpdateDirection(UNIT *ptUnit, DWORD dwMode, DWORD *pnDirection, DWORD *pdwArg4, DWORD *pdwArg5, DWORD dwDirections, BOOL fConvertDirection);
int __fastcall GFXUTILUnitCountComponentCels(UNIT *ptUnit, GFXCOFHEADER *ptCofHeader, BYTE *lpbCompByte, int *pnMax, DWORD dwDirection, DWORD dwFrame);
BOOL __fastcall GFXUTILUnitGetOwnDrawMode(UNIT *ptUnit, int eComponent, int *pnDrawMode, DWORD dwIndex);
BYTE *__fastcall GFXUTILUnitGetComponentColors(UNIT *ptUnit, int eComponent, BYTE *pbShift);
DWORD __fastcall GFXUTILUnitTestComponentSelect(UNIT *ptUnit, int eComponent);
DWORD __fastcall GFXUTILGetOverlayAnimLength(UNIT *ptUnit, GFXOVERLAY *ptOverlay);

#endif
