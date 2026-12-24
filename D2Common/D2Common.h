#ifndef D2RE_D2COMMON_H
#define D2RE_D2COMMON_H

#include <windows.h>


struct D2SEED
{
 	DWORD		dwLow;
 	DWORD		dwHigh;
};

struct SKILL;
struct SKILLHEAD;
struct SKILLTYPEINFO;
struct D2POOLSYSTEM;
struct INVENTORY;
typedef struct INVENTORY *PTINVENTORY;
struct INVLISTNODE;

typedef struct INVLISTNODE *PTINVLISTNODE;
#define UNIT_PLAYER	0
#define UNIT_MONSTER	1
#define UNIT_OBJECT	2
#define UNIT_MISSILE	3
#define UNIT_ITEM	4
#define UNIT_ROOMTILE	5

struct OBJECTCLASSINFO;
struct OBJECTUNITDATA
{
 	struct OBJECTCLASSINFO	*ptClassInfo;
 	BYTE		field_04;
 	BYTE		bFlags;
 	BYTE		unobserved_6[2];
 	DWORD		dwShrineData;
};
typedef struct OBJECTUNITDATA OBJECTUNITDATA, *PTOBJECTUNITDATA;
struct OBJECTCLASSINFO
{
 	BYTE		unobserved_0[208];
 	DWORD		SizeX;
 	DWORD		SizeY;
 	DWORD		FrameCnt0;
 	BYTE		unobserved_dc[248 - 220];
 	DWORD		FrameDelta[8];
 	BYTE		unobserved_118[304 - 280];
 	BYTE		HasCollision0;
 	BYTE		unobserved_131[313 - 305];
 	BYTE		Start[8];
 	BYTE		unobserved_141[330 - 321];
 	BYTE		IsDoor;
 	BYTE		BlocksVis;
 	BYTE		Orientation;
 	BYTE		unobserved_14d[375 - 333];
 	BYTE		SubClass;
 	DWORD		NameOffset;
 	BYTE		unobserved_17c[389 - 380];
 	BYTE		Sync;
 	BYTE		unobserved_186[454 - 390];
 	BYTE		BlockMissile;
};
typedef struct OBJECTCLASSINFO OBJECTCLASSINFO, *PTOBJECTCLASSINFO;
struct UNITAUXBLOCK
{
 	BYTE		unobserved_0[36];
};
typedef struct UNITAUXBLOCK UNITAUXBLOCK, *PTUNITAUXBLOCK;

struct UNITLOOKUPREC
{
 	BYTE		unobserved_0[64];
 	BYTE		WalkVelocity;
 	BYTE		RunVelocity;
 	BYTE		unobserved_42[164 - 66];
};
typedef struct UNITLOOKUPREC UNITLOOKUPREC, *PTUNITLOOKUPREC;

struct MONSTERTBLREC
{
 	BYTE		unobserved_0[410];
 	BYTE		OverlayHeight;
 	BYTE		unobserved_19b[80];
 	BYTE		bModeW;
 	BYTE		unobserved_1ec[268];
 	BYTE		eBoss;
 	BYTE		unobserved_2f9[4];
 	BYTE		bSoft;
 	BYTE		unobserved_2fe[60];
 	BYTE		bSwitch;
 	BYTE		unobserved_33b[2];
 	BYTE		HitClass;
};
typedef struct MONSTERTBLREC MONSTERTBLREC, *PTMONSTERTBLREC;
struct PLRINFO
{
 	char		szName[16];
 	DWORD		apQuestRecords[3];
 	DWORD		apwWaypoints[3];
	BYTE unobserved_28[2340 - 40];
 	DWORD		dwPortalLevelBits;
	BYTE unobserved_928[2372 - 2344];
 	DWORD		bBusy;
	BYTE unobserved_948[2408 - 2376];
 	DWORD		dwRightSkillId;
 	DWORD		dwLeftSkillId;
	int nRightSkillItem;
	int nLeftSkillItem;
	DWORD dwSwapRightSkillId;
	DWORD dwSwapLeftSkillId;
	int nSwapRightSkillItem;
	int nSwapLeftSkillItem;
 	DWORD		dwWeaponId;
	DWORD field_98c;
	BYTE unobserved_990[2632 - 2448];
};
typedef struct PLRINFO PLRINFO, *PTPLRINFO;
#define MAX_FRAMES	144
#define NUM_OBJECTMODES	8
struct UNITSEQREC
{
 	BYTE		unobserved_0[8];
 	DWORD		dwFrames;
};
typedef struct UNITSEQREC UNITSEQREC, *PTUNITSEQREC;
#define MAX_WAYPOINT_FIELDS	112
#define NUM_MONSTERCLASS	575
struct UNIT
{
 	DWORD		eType;
 	DWORD		dwClassId;
 	DWORD		dwId;
 	DWORD		dwMode;
 	DWORD		dwMemPool;
	BYTE bAct;
	BYTE unobserved_15[3];
	DWORD hAct;
 	DWORD		dwKeptCmdPending;
 	DWORD		nKeptCmd;
 	DWORD		dwKeptTargetType;
 	DWORD		dwKeptTargetId;
 	DWORD		tSeed;
 	BYTE		unobserved_2[4];
 	DWORD		dwInitSeed;
 	struct PATH	*ptPath;
 	void		*hAnimSequence;
 	DWORD		nSeqLength;
 	DWORD		nSeqPos;
 	DWORD		nSeqRate;
 	DWORD		dwSeqMode;
 	int		nAnimPos;
 	int		nAnimLength;
 	DWORD		nAnimRate;
 	BYTE		bAnimEvent;
	BYTE unobserved_3[3];
	BYTE *ptAnimRecord;
 	union
	{
		DWORD	hGFX;
	}			uGfx;
 	DWORD		dwDrawColorCount;
 	struct STATS_STRUCT	*ptStats;
 	DWORD		uTypeData;
 	BYTE		abComponentVariations[16];
 	DWORD		ptInventory;
 	DWORD		field_84;
 	DWORD		field_88;
 	WORD		field_8e;
 	BYTE		field_8c;
 	BYTE		field_98;
 	DWORD		field_90;
 	DWORD		field_94;
	BYTE unobserved_9c[4];
	DWORD field_9c;
 	DWORD		field_a0;
 	DWORD		dwLastStepTick;
 	DWORD		dwSoundsPaused;
 	DWORD		dwServerX;
 	DWORD		dwServerY;
 	DWORD		dwLinkedUnitType;
 	DWORD		dwLinkedUnitId;
 	DWORD		dwLastAttackerType;
 	DWORD		dwLastAttackerId;
 	DWORD		ptChatNode;
 	struct SKILLHEAD	*field_c8;
 	BYTE		unobserved_5[4];
 	DWORD		dwHitClass;
 	BYTE		unobserved_6[4];
 	DWORD		dwDropItemCode;
 	BYTE		unobserved_7[8];
 	DWORD		dwFlags0;
 	DWORD		dwFlags;
 	BYTE		unobserved_8[4];
 	DWORD		nTargetListNo;
 	DWORD		field_f4;
 	DWORD		dwUnitPackets;
 	DWORD		hUnitEvents;
 	struct UNIT	*ptChangedNext;
 	DWORD		ptListNext;
 	struct UNIT	*ptRoomNext;
};
typedef struct UNIT UNIT, *PTUNIT;
typedef UNIT *HUNIT;
#define UnitGetType(hUnit)	((hUnit)->eType)

#define UnitGetStats(hUnit)	((hUnit)->ptStats)

struct ITEMDATA
{
 	DWORD		dwModType;
 	BYTE		bCategory;
 	BYTE		bPage;
 	BYTE		bSwapPage;
 	BYTE		bPreviousPage;
 	BYTE		bEarLevel;
 	BYTE		bGfxIndex;
 	char		achBuf[28 - 10];
 	DWORD		dwMagicSuffix;
 	DWORD		dwMagicPrefix;
 	DWORD		dwUniqueOrSetRow;
 	DWORD		dwRarePrefix;
	DWORD dwRareSuffix;
	DWORD dwAutoAffix;
 	DWORD		adwMagicPrefixes[3];
 	DWORD		adwMagicSuffixes[3];
 	DWORD		nLevelId;
 	DWORD		dwOwnerId;
 	struct D2SEED	tSeed;
 	DWORD		dwSeedValue;
 	DWORD		dwCmdFlags;
 	DWORD		dwFlags;
 	WORD		wVersion;
	DWORD adwRealmData[2];
};
typedef struct ITEMDATA ITEMDATA, *PTITEMDATA;
struct ITEMTYPEDATA
{
 	BYTE		unobserved_0[1];
 	BYTE		level;
 	BYTE		unobserved_2[6];
 	BYTE		rangeadder;
 	BYTE		strbonus;
 	BYTE		dexbonus;
 	BYTE		unobserved_b[9];
 	BYTE		reqstr;
 	BYTE		reqdex;
 	BYTE		unobserved_16[1];
 	BYTE		invwidth;
 	BYTE		invheight;
 	BYTE		unobserved_19[1];
 	BYTE		durability;
 	BYTE		nodurability;
 	BYTE		unobserved_1c[1];
 	BYTE		component;
 	BYTE		unobserved_1e[6];
 	BYTE		bTwoHanded;
 	BYTE		useable;
 	BYTE		type;
 	BYTE		unobserved_27[2];
 	BYTE		unique;
 	BYTE		quest;
 	BYTE		unobserved_2b[4];
 	BYTE		belt;
 	BYTE		autobelt;
 	BYTE		stackable;
 	BYTE		unobserved_32[2];
 	WORD		missiletype;
 	BYTE		unobserved_36[1];
 	BYTE		durwarning;
 	BYTE		qntwarning;
 	BYTE		hasinv;
 	BYTE		gemsockets;
 	BYTE		Transmogrify;
 	BYTE		unobserved_3c[2];
 	BYTE		bHitClass;
 	BYTE		bOneOrTwoHanded;
 	BYTE		gemapplytype;
 	BYTE		levelreq;
 	BYTE		unobserved_42[34];
 	DWORD		bitfield1;
 	BYTE		unobserved_68[4];
 	DWORD		minstack;
 	DWORD		maxstack;
 	DWORD		spawnstack;
 	BYTE		unobserved_78[8];
 	DWORD		code;
 	DWORD		alternategfx;
 	BYTE		unobserved_88[4];
 	DWORD		wclass;
 	DWORD		dwTwoHandedWClass;
};
typedef struct ITEMTYPEDATA ITEMTYPEDATA, *PTITEMTYPEDATA;
struct ITEMSTXT;
typedef DWORD (__fastcall *PFNITEMCOSTCALC)(struct UNIT *hItem, struct ITEMSTXT *ptItemStats, DWORD dwCost, DWORD dwModType);
struct ITEMTRANSLATEREC
{
 	DWORD		dwRowId;
 	DWORD		nEquiv1;
 	DWORD		nEquiv2;
 	DWORD		field_00;
 	DWORD		dwIdentifiable;
 	DWORD		dwRepairable;
 	DWORD		dwWeapon;
 	DWORD		dwArmor;
 	DWORD		dwKeepsRolledQuality;
 	DWORD		dwHasBodyLoc;
 	DWORD		dwMiscellaneous;
 	DWORD		dwAutoStacks;
 	BYTE		bStorePage;
 	PFNITEMCOSTCALC	pfnCostCalc;
};
typedef struct ITEMTRANSLATEREC ITEMTRANSLATEREC;
#define NUM_ITEM_TRANSLATE_ENTRIES	57
struct SKILL
{
 	struct SKILLTYPEINFO	*ptType;

 	struct SKILL	*ptNext;
 	DWORD		dwAnimMode;
 	DWORD		dwFlags;
 	DWORD		dwScratchA;
 	DWORD		dwScratchB;
 	DWORD		dwScratchC;
 	DWORD		dwScratchD;
 	DWORD		dwScratchE;
 	DWORD		dwScratchF;
 	DWORD		dwSkillLevel;
 	DWORD		dwSkillBonus;
 	DWORD		dwCount;
	int nItemId;
	int nCharges;
};
typedef struct SKILL SKILL, *PTSKILL;
typedef SKILL *HSKILL;
struct SKILLHEAD
{
 	struct D2POOLSYSTEM	*pPool;
 	struct SKILL	*ptFirst;
 	struct SKILL	*ptLeftSkill;
 	struct SKILL	*ptRightSkill;
 	struct SKILL	*ptUsedSkill;
 	struct SKILL	*ptSelected;
};
typedef struct SKILLHEAD SKILLHEAD, *PTSKILLHEAD;
struct SKILLTYPEINFO
{
 	DWORD		id;
 	BYTE		unobserved_4[16];
 	BYTE		charclass;
 	BYTE		unobserved_15[7];
	DWORD enhanceable;
	BYTE unobserved_20[16];
 	DWORD		itemclass[6];
 	BYTE		unobserved_48[16];
 	DWORD		dwAnimMode;
 	DWORD		dwMonAnimMode;
 	BYTE		seqnum;
 	BYTE		unobserved_61[1];
 	BYTE		Shiver;
 	BYTE		unobserved_63[25];
 	DWORD		SelectDead;
 	BYTE		unobserved_80[16];
 	DWORD		dwRangeType;
 	BYTE		unobserved_94[4];
 	BYTE		reqlevel;
 	BYTE		reqstr;
 	BYTE		reqdex;
 	BYTE		reqint;
 	BYTE		reqvit;
 	BYTE		unobserved_9d[27];
 	struct SKILLTYPEINFO		*ptReqSkill1;
 	struct SKILLTYPEINFO		*ptReqSkill2;
 	struct SKILLTYPEINFO		*ptReqSkill3;
 	DWORD		state[3];
	DWORD Delay;
	BYTE unobserved_d4[8];
 	DWORD		manashift;
 	DWORD		mana;
 	DWORD		lvlmana;
 	BYTE		unobserved_e8[2];
 	BYTE		Periodic;
 	BYTE		unobserved_eb[1];
 	BYTE		Passive;
 	BYTE		unobserved_ed[3];
 	DWORD		Param1;
 	DWORD		Param2;
 	DWORD		Param3;
 	DWORD		Param4;
 	DWORD		Param5;
 	DWORD		Param6;
 	DWORD		InGame;
 	BYTE		unobserved_10c[8];
 	DWORD		dwNeedsShield;
 	DWORD		dwNotBow;
 	BYTE		unobserved_11c[4];
 	DWORD		ToHit;
 	DWORD		LevToHit;
 	BYTE		HitShift;
 	BYTE		SrcDam;
 	BYTE		unobserved_12a[2];
 	DWORD		MinDam;
 	DWORD		MaxDam;
 	DWORD		LevDam[3];
 	BYTE		unobserved_140[4];
 	DWORD		EMin;
 	DWORD		EMax;
 	DWORD		ELev[3];
 	DWORD		ELen;
 	DWORD		ELevLen[3];
};
typedef struct SKILLTYPEINFO SKILLTYPEINFO, *PTSKILLTYPEINFO;
struct GAMECOORD
{
 	DWORD		dwX;
 	DWORD		dwY;
};
struct TARGETCOORD
{
 	WORD		wX;
 	WORD		wY;
};
#define PATH_TYPE_MISSILE	4
#define PATH_TYPE_TOWARD	2
#define PATH_TYPE_IDASTAR	0
#define PATH_TYPE_KNOCKBACK_SERVER	8
#define PATH_TYPE_KNOCKBACK_CLIENT	11
#define MAXPATHLEN	78
#define MAX_STEP_LEN	10
#define PATH_TEST_FLAG(ptPath, mask)	((ptPath)->dwFlags & (mask))
#define PATH_SAVE_STEPS_MASK	131072
#define UNIT_MONSTER	1
#pragma pack(push, 1)
struct PATH
{
 	struct GAMECOORD	tGameCoord;
 	struct GAMECOORD	tRoomTileCoord;
 	struct TARGETCOORD	tTargetCoord;
 	WORD		wKeptTargetX;
 	WORD		wKeptTargetY;
 	struct TARGETCOORD	tEndCoord;
 	DWORD		hRoom;
 	DWORD		hPrevRoom;
 	int			dwStepIndex;
 	int			dwNumSteps;
 	BYTE		unobserved_2c[4];
 	HUNIT		hUnit;
 	DWORD		dwFlags;
 	DWORD		dwRecalcCounter;
 	int			eType;
 	DWORD		ePrevType;
 	DWORD		dwUnitSize;
 	DWORD		dwCollisionPattern;
 	DWORD		dwCollisionMask;
 	DWORD		dwCollisionTestMask;
 	WORD		wLastCollision;
 	BYTE		unobserved_56[2];
 	HUNIT		hTarget;
 	DWORD		dwTargetType;
 	DWORD		dwTargetId;
 	BYTE		bFacing;
 	BYTE		bTargetFacing;
 	BYTE		bTurnRate;
 	BYTE		field_67;
 	BYTE		bTargetOffset;
 	BYTE		unobserved_69;
 	int			nStepVectorX;
 	int			nStepVectorY;
 	int			dwVelocityX;
 	int			dwVelocityY;
 	BYTE		unobserved_7a[2];
 	int			dwVelocity;
 	DWORD		dwSavedVelocity;
 	int			dwMaxVelocity;
 	int			dwAccel;
 	int			nAccelCounter;
 	BYTE		bDistLeft;
 	BYTE		bDistMax;
 	BYTE		bSearchReach;
 	BYTE		bStopDist;
 	BYTE		bRecalcDist;
 	BYTE		unobserved_95[3];
 	DWORD		adwSteps[79];
 	int			nSteps;
 	struct TARGETCOORD atSavedSteps[MAX_STEP_LEN];
};
#pragma pack(pop)
typedef struct PATH PATH, *PTPATH;
struct PATHINFO
{
 	struct TARGETCOORD	tStartCoord;
 	struct TARGETCOORD	tTargetCoord;
 	struct GAMEROOM	*hRoomStart;
 	struct GAMEROOM	*hRoomTarget;
 	DWORD		field_10;
 	BYTE		bTargetRange;
 	BYTE		unobserved_15[3];
 	DWORD		dwDistMax;
 	BYTE		bSearchReach;
 	BYTE		unobserved_1d[3];
 	DWORD		ePathType;
 	DWORD		dwUnitSize;
 	DWORD		dwCollisionPattern;
 	DWORD		dwCollisionTestMask;
 	PTPATH		ptPath;
};
typedef struct PATHINFO PATHINFO, *PTPATHINFO;
struct STATENTRY
{
 	DWORD		dwStatId;
 	DWORD		dwValue;
};
struct STATBLOCK
{
 	int			nNum;
 	struct STATENTRY	atEntries[15];
 	struct STATBLOCK	*ptNext;
};
struct STATS_STRUCT;

typedef void (__fastcall *PFNSTATLISTREMOVED)(HUNIT hUnit, DWORD dwState);

struct STATLIST
{
 	DWORD			dwMemPool;
 	DWORD			dwFlags;
 	DWORD			dwState;
 	DWORD			dwPresenceBits[11];
 	DWORD			dwSourceType;
 	DWORD			dwSourceId;
 	DWORD			dwExpiry;
 	struct STATS_STRUCT	*ptStats;
 	PFNSTATLISTREMOVED	pfnRemoveCallback;
 	struct STATBLOCK	tBlock0;
 	struct STATLIST		*ptNext;
};
typedef struct STATLIST STATLIST, *PTSTATLIST;
struct STATS_STRUCT
{
 	DWORD			dwFlags;
 	struct STATLIST		*ptList;
 	struct STATLIST		tGlobalList;
 	DWORD			dwChangedStates0;
 	DWORD			dwChangedStates1;
 	DWORD			dwChangedStates2;
 	DWORD			dwChangedStates3;
 	DWORD			dwChangedStates4;
 	DWORD			dwStates0;
 	DWORD			dwStates1;
 	DWORD			dwStates2;
 	DWORD			dwStates3;
 	DWORD			dwStates4;
 	DWORD			adwChangedStats[11];
 	struct STATLIST		*ptExportList;
 	struct STATLIST		*ptListsEx;
 	struct UNIT		*hCloth;
 	DWORD			dwChangedStatsFlag;
};
typedef struct STATS_STRUCT STATS_STRUCT, *PTSTATS;
#define UNIT_STATE_NUM_STATES	160
#define UNIT_STATE_BLOCKS	5
#define UNIT_STATE_UNINTERRUPTABLE	54
#define STATS_EXPORT_MASK	1
#define STATS_MODIFYING_MASK	64
#define STATS_NONE		(-1)
#define STATS_MAXHP		7
#define STATS_MAXMANA		9
#define STATS_STAMINA		10
#define STATS_MAXSTAMINA	11
#define STATS_MAXDURABILITY	73
struct DRLGTILEBLOCK;
struct DRLGLOGICINFO;
struct DRLGLEVEL;
struct DRLGROOMLINK;
struct DRLGROOMWARP;
struct PRESETINFO;
struct DUNGEONROOM;
struct DRLGCOORDS
{
 	int			nTileX;
 	int			nTileY;
 	int			nSizeTileX;
 	int			nSizeTileY;
};
typedef struct DRLGCOORDS DRLGCOORDS, *PTDRLGCOORDS;
struct DRLGGRID
{
 	int			*pnCells;
 	int			*pnRowStarts;
 	int			nWidth;
 	int			nHeight;
 	DWORD		dwIsView;
};
typedef struct DRLGGRID DRLGGRID, *PTDRLGGRID;

struct OUTROOMINFO
{
 	DRLGGRID	tOrientations;
 	DRLGGRID	tWalls;
 	DRLGGRID	tFloors;
 	DRLGGRID	tPaths;
 	struct DRLGVERTEX	*field_50;
 	int			nCellFlags;
 	int			field_58;
 	BYTE		unobserved_5c[100 - 92];
 	int			nSubType;
 	int			nSubTheme;
 	DWORD		dwSubPicks;
};
typedef struct OUTROOMINFO OUTROOMINFO, *PTOUTROOMINFO;

struct ROOM
{
 	struct DRLGLEVEL	*ptDrlgLevel;
 	DRLGCOORDS	tCoords;
 	DWORD		dwFlags;
 	DWORD		dwGameRoomFlags;
 	DWORD		dwKind;
 	union
	{
		struct PRESETINFO	*ptPreset;
		struct OUTROOMINFO	*ptOutdoor;
	}				field_20;
 	DWORD		dwDt1Mask;
 	void		*apTileProjects[32];
 	struct DRLGTILEBLOCK	*ptDrlgTiles;
 	BYTE		bRing;
 	BYTE		unobserved_ad[1];
 	WORD		awHoldCounts[5];
 	struct ROOM	*ptRingNext;
 	struct ROOM	*ptRingPrev;
 	struct ROOM	**pptVisibleRooms;
 	int			nNumNear;
 	struct DRLGROOMWARP	*ptWarps;
 	struct PRESETUNIT	*ptPresetUnits;
 	struct DRLGROOMLINK	*ptLinks;
 	D2SEED		tSeed;
 	DWORD		dwInitSeed;
 	struct DRLGLOGICINFO	*ptLogic;
 	struct DUNGEONROOM	*ptGameRoom;
 	struct ROOM	*ptLevelNext;
};

struct DRLGTILE;
struct DRLGTILEGROUP;
struct DRLGTILEANIM;

struct DRLGTILEARRAYS
{
 	struct DRLGTILE	*ptWalls;
 	int			nNumWalls;
 	struct DRLGTILE	*ptFloors;
 	int			nNumFloors;
 	struct DRLGTILE	*ptShadows;
 	int			nNumShadows;
};
typedef struct DRLGTILEARRAYS DRLGTILEARRAYS, *PTDRLGTILEARRAYS;

struct DRLGTILEBLOCK
{
 	struct DRLGTILEGROUP	*ptFirstGroup;
 	struct DRLGTILEANIM	*ptFirstAnim;
 	int			nWallCount;
 	int			nFloorCount;
 	DWORD		dwShadowCount;
 	DRLGTILEARRAYS	tTileArrays;
};
typedef struct DRLGTILEBLOCK DRLGTILEBLOCK, *PTDRLGTILEBLOCK;

struct DRLGTILE
{
 	int			nScreenX;
 	int			nScreenY;
 	int			nX;
 	int			nY;
 	struct DRLGLOGICNODE	*ptLogicNode;
 	DWORD		dwFlags;
 	void		*pTile;
 	int			nOrientation;
 	struct DRLGTILE	*ptNext;
 	DWORD		dwFadeFlags;
 	BYTE		bAlpha;
 	BYTE		bFadeFromAlpha;
 	BYTE		bFadeToAlpha;
 	BYTE		unobserved_2b[1];
 	DWORD		dwFadeEndTick;
};
typedef struct DRLGTILE DRLGTILE, *PTDRLGTILE;
struct DRLGTILEGROUP
{
 	int			nFloorGroup;
 	struct DRLGTILE	*ptTiles;
 	struct DRLGTILEGROUP	*ptNext;
};
typedef struct DRLGTILEGROUP DRLGTILEGROUP, *PTDRLGTILEGROUP;
struct DRLGTILEANIM
{
 	struct DRLGTILE	**pptFrames;
 	int			nNumFrames;
 	int			nAnimPos;
 	int			nAnimRate;
 	struct DRLGTILEANIM	*ptNext;
};
typedef struct DRLGTILEANIM DRLGTILEANIM, *PTDRLGTILEANIM;

struct DRLGLOGICNODE;
struct DRLGLOGICINFO
{
 	DWORD		dwFlags;
 	int			nNumNodes;
 	DRLGGRID	tLogicGrid;
 	DRLGGRID	tNodeGrid;
 	struct DRLGLOGICNODE	*ptNodes;
};
typedef struct DRLGLOGICINFO DRLGLOGICINFO, *PTDRLGLOGICINFO;

struct DRLGLOGICNODE
{
 	int			nLeft;
 	int			nTop;
 	int			nRight;
 	int			nBottom;
 	int			tRect;
 	int			nRectTop;
 	int			nRectRight;
 	int			nRectBottom;
 	BOOL		field_20;
 	BYTE		unobserved_24[4];
 	int			nLogic;
 	struct DRLGLOGICNODE	*ptNext;
};
typedef struct DRLGLOGICNODE DRLGLOGICNODE, *PTDRLGLOGICNODE;

#define NUM_ACTS	5

#define NUM_CYCLES	6

struct ENV
{
 	int			nCycleIndex;
 	int			nCycleValue;
 	int			nAngle;
 	int			nIntensity;
 	DWORD		dwCreateTick;
 	DWORD		field_14;
 	BYTE		bRed;
 	BYTE		bGreen;
 	BYTE		bBlue;
 	BYTE		unobserved_1b[1];
 	float		flSunX;
 	float		flSunY;
 	float		flSunZ;
 	int			nCycleTime;
 	int			nCycleTimeIndex;
 	BOOL		fAltCycle;
};
typedef struct ENV ENV, *PTENV;

struct GAMEROOM;

struct ACT
{
 	BYTE		bActIndex;
 	BYTE		unobserved_1[3];
 	struct GAMEROOM	*ptFirstRoom;
 	struct DRLGACTCTX	*ptDrlgAct;
 	DWORD		dwMapSeed;
 	DWORD		dwInitLevelId;
 	struct ENV	*ptEnv;
 	DWORD		dwRoomMadeCallback;
 	DWORD		dwIsClientAct;
 	DWORD		dwRoomsAdded;
 	DWORD		dwRoomNodesAdded;
	BYTE unobserved_28[4];
	struct DRLGTILE tTile;
 	void		*pMemPool;
};
typedef struct ACT ACT, *PTACT;

struct GAMERECT
{
 	int		nX;
 	int		nY;
 	int		nWidth;
 	int		nHeight;
};

struct GAMERECTLTRB
{
 	int		left;
 	int		top;
 	int		right;
 	int		bottom;
};
typedef struct GAMERECTLTRB GAMERECTLTRB, *PTGAMERECTLTRB;
struct DUNGEONTILEINFO
{
 	DWORD		dwWalls;
 	DWORD		dwNumWalls;
 	DWORD		dwFloors;
 	DWORD		dwNumFloors;
 	DWORD		dwShadows;
 	DWORD		dwNumShadows;
};
typedef struct DUNGEONTILEINFO DUNGEONTILEINFO, *PTDUNGEONTILEINFO;
struct DUNGEONROOMNODE
{
 	DWORD		dwType;
 	DWORD		dwUnitId;
 	struct DUNGEONROOMNODE	*pNext;
};
typedef struct DUNGEONROOMNODE DUNGEONROOMNODE, *PTDUNGEONROOMNODE;

struct COLCOORDS
{
 	int		nMinX;
 	int		nMinY;
 	int		nSizeGameX;
 	int		nSizeGameY;
};
typedef struct COLCOORDS COLCOORDS, *PTCOLCOORDS;
struct COL
{
 	WORD		*pwGrid;
 	DWORD		*pdwRowOffset;
 	struct COLCOORDS	tCoords;
 	struct COLCOORDS	tTileCoords;
};
typedef struct COL COL, *PTCOL;
struct GAMEROOM
{
 	struct GAMERECT	tRect;
 	struct GAMERECT	tRect2;
 	struct DUNGEONTILEINFO	*ptTiles;
 	struct GAMEROOM	**pptVisibleRooms;
 	DWORD		dwNumNear;
 	struct UNIT	*ptUnitFirst;
 	BYTE		unobserved_30[4];

 	struct COL	*ptCol;
 	struct ROOM	*ptDrlgRoom;
 	D2SEED		tSeed;
 	PTDUNGEONROOMNODE	ptUnitNodes;
 	DWORD		dwFlags;
 	struct GAMEROOM	**phClients;
 	DWORD		nNumClients;
 	DWORD		nMaxClients;
 	DWORD		dwEmptyCount;
 	BYTE		unobserved_5c[100 - 92];
 	BYTE		bRingIndex;
 	BYTE		unobserved_65[104 - 101];
 	DWORD		adwRing[4];
 	PTACT		ptAct;
 	struct GAMEROOM	*ptActNext;
};
typedef struct GAMEROOM GAMEROOM, *PTGAMEROOM;
GAMEROOM * __stdcall DungeonFindRoomGame(GAMEROOM *hRoomDest, int nX, int nY);
struct COL * __fastcall DungeonRoomGetCollision(GAMEROOM *ptRoom);
void __stdcall DungeonRoomGetNear(GAMEROOM *ptRoom, GAMEROOM ***pppNear, DWORD *pdwNumNear);
void __fastcall DungeonRoomSetCollision(GAMEROOM *ptRoom, struct COL *ptCol);
PTENV __fastcall EnvNew(void *pPool);
DWORD __fastcall EnvFree(void *pPool, PTENV ptEnv);
PTENV __fastcall DungeonActGetEnv(PTACT ptAct);
DWORD __stdcall DungeonRoomGetLevelId(PTGAMEROOM ptRoom);
void __fastcall CollisnFree(void *pPool, GAMEROOM *ptRoom);
void __fastcall CollisnNew(void *pPool, GAMEROOM *ptRoom);
void __fastcall CollisnReplaceTile(struct DUNGEONROOM *ptRoom, struct DRLGTILE *ptTile, void *hNewTile);
BOOL __fastcall DungeonCoordsContain(PTCOLCOORDS ptCoords, int nX, int nY);
DWORD __stdcall DungeonRoomGetFirstTileArray(GAMEROOM *ptRoom, DWORD *pdwOut);
DWORD __stdcall DungeonRoomGetSecondTileArray(GAMEROOM *ptRoom, DWORD *pdwOut);
DWORD __stdcall DungeonRoomGetThirdTileArray(GAMEROOM *ptRoom, DWORD *pdwOut);
WORD __fastcall CollisnMoveSizeRooms(GAMEROOM *hRoom, int nX, int nY, GAMEROOM *hRoomNew, int nNewX, int nNewY, int nSize, DWORD dwPattern, DWORD dwTestPattern);
WORD __fastcall CollisnPlaceSizeRooms(GAMEROOM *hRoom, int nX, int nY, GAMEROOM *hRoomNew, int nNewX, int nNewY, int nSize, DWORD dwPattern);
DWORD __fastcall CollisnMovePatternRooms(GAMEROOM *hRoom, int nX, int nY, GAMEROOM *hRoomNew, int nNewX, int nNewY, int ePattern, DWORD dwPattern, DWORD dwTestPattern);
void __fastcall PathUtilClampStep(int *pnX, int *pnY);
struct PATHTHIS
{
	void PathUtilGetDirections(struct TARGETCOORD tFrom, struct TARGETCOORD tTo);
};

void __fastcall PathUtilOffsetTarget(PTPATH ptPath);
void __fastcall PathUtilGetTargetCoord(struct TARGETCOORD *ptCoord, PTPATH ptPath);
BOOL __fastcall UnitDoorOpensAlongY(HUNIT hUnit);
BOOL __fastcall MonsterRegionMayEnterTown(HUNIT hUnit);
int __stdcall StepGetDirection(struct GAMECOORD tFrom, struct GAMECOORD tTo);
BOOL __fastcall StepAimAtStep(PTPATH ptPath, BOOL fFaceOnArrive, BOOL fFace);
void __fastcall PathSetFacing(PTPATH ptPath, BYTE bDir);
void __stdcall DungeonRoomCopyRects(GAMEROOM *ptRoom, void *ptCoords);
DWORD * __fastcall FieldTblsAllocPair(void);
void __stdcall FieldTblsFreePair(DWORD *tField);
void __stdcall FieldTblsSetPair(DWORD *tField, DWORD dwA, DWORD dwB);
BOOL __stdcall FieldTblsFindCandidate(DWORD dwField, DWORD dwCount, DWORD dwA, DWORD dwB, DWORD dwPattern);

struct DUNGEONROOM
{
 	struct GAMERECT	tRect;
 	BYTE		unobserved_10[36 - 16];
 	struct DUNGEONROOM	**pptVisibleRooms;
 	DWORD		dwNumNear;
 	struct UNIT	*ptUnitFirst;
 	struct UNIT	*ptUnitChanged;
 	BYTE		unobserved_34[4];
 	struct ROOM	*ptDrlgRoom;

 	BYTE		unobserved_3c[12];
 	DWORD		dwFlags;
 	BYTE		unobserved_4c[16];
 	int		nPlayerUnits;
 	BYTE		unobserved_60[120 - 96];
 	void		*pAct;

 	BYTE		unobserved_7c[128 - 124];
};
typedef struct DUNGEONROOM DUNGEONROOM, *PTDUNGEONROOM;
PTUNIT  *__fastcall DungeonRoomGetUnitListHead(PTGAMEROOM ptRoom);
PTUNIT * __fastcall DungeonRoomGetChangedListHead(PTDUNGEONROOM ptRoom, DWORD fMarkDirty);

struct MONSTATS
{
 	char		Class[60];
 	WORD		awName[60];
 	char		Descriptor[60];
 	WORD		awDescriptor[60];
 	int			nBaseId;
 	BYTE		Spawned;
 	char		Code[5];
 	BYTE		unobserved_172[2];
 	int			anMinHP[3];
 	int			MaxHP[3];
 	BYTE		NoMap;
 	BYTE		unobserved_18d[3];
 	DWORD		dwSizeX;
 	DWORD		SizeY;
 	BYTE		Height;
	BYTE NoOverlays;
	BYTE OverlayHeight;
	BYTE unobserved_19b[1];
 	int			nVelocity;
 	int			Run;
	int nWalkAnimRate;
	int nRunAnimRate;
 	int			AC[3];
 	int			Exp[3];
 	BYTE		Level[3];
	BYTE CanStealFrom;
	BYTE ColdEffect;
	BYTE bMeleeRng;
 	BYTE		Rarity;
 	BYTE		bMinGrp;
 	BYTE		bMaxGrp;
 	BYTE		HD;
 	BYTE		TR;
 	BYTE		LG;
 	BYTE		RA;
 	BYTE		LA;
 	BYTE		RH;
 	BYTE		LH;
 	BYTE		SH;
 	BYTE		S[8];
 	BYTE		TotalPieces;
 	DWORD		BaseW;
 	BYTE		AIParam[5];
 	BYTE		ModeDH;
 	BYTE		ModeN;
 	BYTE		bModeW;
 	BYTE		bModeGH;
 	BYTE		bModeA1;
 	BYTE		ModeA2;
 	BYTE		ModeB;
 	BYTE		ModeC;
 	BYTE		bModeS1;
 	BYTE		bModeS2;
 	BYTE		ModeS3;
 	BYTE		ModeS4;
 	BYTE		ModeDD;
 	BYTE		bModeKB;
 	BYTE		ModeSQ;
 	BYTE		bModeRN;
 	BYTE		ElMode;
 	BYTE		ElType;
 	BYTE		ElPct;
	int ElMinD;
	int ElMaxD;
	int ElDur;
 	DWORD		MissA1;
 	DWORD		MissA2;
 	DWORD		dwMissS1;
 	DWORD		MissS2;
 	DWORD		MissS3;
 	DWORD		MissS4;
 	DWORD		MissC;
 	DWORD		MissSQ;
 	BYTE		A1Move;
 	BYTE		unobserved_219[3];
 	int			pnAttack1MinDamage[3];
 	int			pnAttack1MaxDamage[3];
 	int			A1ToHit[3];
 	BYTE		A2Move;
 	BYTE		unobserved_241[3];
 	int			A2MinD[3];
 	int			A2MaxD[3];
 	int			A2ToHit[3];
 	BYTE		S1Move;
 	BYTE		unobserved_269[3];
 	int			S1MinD[3];
 	int			S1MaxD[3];
 	int			S1ToHit[3];
 	BYTE		S2Move;
 	BYTE		S3Move;
 	BYTE		S4Move;
 	BYTE		bToBlock;
 	BYTE		bCMove;
 	BYTE		bAlign;
 	BYTE		bIsMelee;
 	BYTE		IsSel;
 	BYTE		IsSel2;
 	BYTE		NeverSel;
 	BYTE		CorpseSel;
 	BYTE		bIsAtt;
 	BYTE		bPetIgnore;
 	BYTE		bIsNPC;
 	BYTE		bIsCritter;
 	BYTE		bInTown;
 	BYTE		Bleed;
 	BYTE		Shadow;
 	BYTE		Light;
 	BYTE		NoUniqueShift;
 	BYTE		CompositeDeath;
 	BYTE		unobserved_2a5[3];
 	DWORD		Skill1;
 	DWORD		Skill2;
 	DWORD		Skill3;
 	DWORD		Skill4;
 	DWORD		Skill5;
 	BYTE		Skill1Seq;
 	BYTE		Skill2Seq;
 	BYTE		Skill3Seq;
 	BYTE		Skill4Seq;
 	BYTE		Skill5Seq;
 	BYTE		Skill1Lvl;
 	BYTE		Skill2Lvl;
 	BYTE		Skill3Lvl;
 	BYTE		Skill4Lvl;
 	BYTE		Skill5Lvl;
 	BYTE		LightR;
 	BYTE		LightG;
 	BYTE		LightB;
 	BYTE		DamageResist[3];
 	BYTE		MagicResist[3];
 	BYTE		FireResist[3];
 	BYTE		LightResist[3];
 	BYTE		ColdResist[3];
 	BYTE		PoisonResist[3];
 	BYTE		unobserved_2db[1];
 	int			nDamageRegen;
 	BYTE		bLUndead;
 	BYTE		bHUndead;
 	BYTE		eDemon;
 	BYTE		eMagicUsing;
 	BYTE		eLarge;
 	BYTE		eSmall;
 	BYTE		bFlying;
 	BYTE		bOpenDoors;
 	BYTE		eBoss;
 	BYTE		bSpawnCol;
 	BYTE		PixHeight;
 	BYTE		bInteract;
 	BYTE		bSpawnComponents;
 	BYTE		bSoft;
 	BYTE		unobserved_2ee[2];
 	DWORD		Heart;
 	DWORD		BodyPart;
	int TreasureClass[3][4];
 	BYTE		bSpawnPctBonus;
 	BYTE		bKillable;
 	BYTE		bSwitch;
 	BYTE		bRestore;
 	BYTE		bNeverCount;
 	BYTE		HitClass;
 	BYTE		SplEndDeath;
 	BYTE		SplGetModeChart;
 	BYTE		SplEndGeneric;
 	BYTE		SplClientEnd;
 	BYTE		bDeadCollision;
 	BYTE		UnflatDead;
 	BYTE		BloodLocal;
 	BYTE		bDeathDamage;
 	BYTE		NoGfxHitTest;
 	BYTE		unobserved_313[1];
 	int			HitTestTop;
 	int			HitTestLeft;
 	BYTE		HitTestWidth;
 	BYTE		HitTestHeight;
	BYTE unobserved_352[2];
	int AutomapCel;
	BYTE GenericSpawn;
	BYTE SparsePopulate;
	BYTE Zoo;
	BYTE ObjectCollision;
	BYTE Inert;
	BYTE unobserved_35d[3];
};
typedef struct MONSTATS MONSTATS, *PTMONSTATS;
struct MONPOPSLOT
{
 	int		nClass;
 	BYTE		bRarity;
 	BYTE		unobserved_5[3];
 	DWORD		dwWeight;
 	BYTE		bTotalVariations;

 	BYTE		abVariations[6];
 	BYTE		unobserved_13;
};
typedef struct MONPOPSLOT MONPOPSLOT, *PTMONPOPSLOT;

#define MONSTERS_MAX_COMPOSITE	3

struct MONPOPRECORD
{
 	BYTE		bAct;
 	BYTE		unobserved_1[12 - 1];
 	DWORD		dwRooms;
 	BYTE		bNumLevelSlots;
 	BYTE		bRarity;
 	BYTE		bNumSlots;
 	BYTE		unobserved_13;
 	struct MONPOPSLOT	tSlots[13];
 	DWORD		dwMonDen;
 	BYTE		bMonUMin;
 	BYTE		bMonUMax;
 	BYTE		bMonWndr;
 	BYTE		unobserved_11f;
 	DWORD		dwLevelSlot;
 	BYTE		unobserved_124[308 - 292];
 	DWORD		field_134;
 	BYTE		bQuest;
 	BYTE		unobserved_139[316 - 313];
};
typedef struct MONPOPRECORD MONPOPRECORD, *PTMONPOPRECORD;

struct QUESTBITARRAY
{
 	BYTE		*pBits;
 	DWORD		dwBitCount;
 	DWORD		dwCurByte;
 	DWORD		dwCurBit;
};
typedef struct QUESTBITARRAY QUESTBITARRAY, *PTQUESTBITARRAY;
#define NUM_QUEST_WORDS	48

struct TEXTNODE

{
 	union
	{
		void	*pPool;
		WORD	wId;
	} uHead;
 	union
	{
		WORD	wCount;
		DWORD	dwTag;
	} uCount;
 	struct TEXTNODE	*pNext;
};
typedef struct TEXTNODE TEXTNODE, *PTTEXTNODE;
#define MAX_TEXT_LIST_NODES	8
struct TEXTLISTMSG
{
 	BYTE	bCount;
 	BYTE	unobserved_1;
 	struct
	{
 	BYTE	bTag;
 	BYTE	unobserved_1;
 	WORD	wId;
	} aEntry[MAX_TEXT_LIST_NODES];
};
typedef struct TEXTLISTMSG TEXTLISTMSG, *PTTEXTLISTMSG;
struct PROFZONE
{
 	char	szName[104];
 	__int64	qwTime;
 	int	nCount;
 	BYTE	unobserved_1[4];
};
typedef struct PROFZONE PROFZONE, *PTPROFZONE;
#define NUM_PROF_ZONES	23
struct CHATNODE
{
 	DWORD		dwDuration;
 	DWORD		dwEndFrame;
 	BYTE		field_08;
 	BYTE		unobserved_9[3];
 	DWORD		dwTextBox;
 	char		szBuf[256];
};
typedef struct CHATNODE CHATNODE, *PTCHATNODE;
struct ANIMFRAMEREC
{
 	void		*pDataPtr;
 	DWORD		dwRate;
 	DWORD		field_08;
 	DWORD		dwClass;
};
typedef struct ANIMFRAMEREC ANIMFRAMEREC, *PTANIMFRAMEREC;
struct EXCELFILE
{
 	char		*pHeaderCells;
 	char		*pszFirstRow;
 	DWORD		dwRowCount;
 	DWORD		nCellCount;
};
typedef struct EXCELFILE EXCELFILE, *PTEXCELFILE;
struct ITEMMODSENTRY
{
 	BYTE		bFlag;
 	DWORD		dwId;
};
struct DRLGACTCTX;
struct DRLGLEVEL;
struct LVLMAZETXT;
struct PRESETLEVEL;
struct PRESETSUBINFO;
struct VISINFO
{
 	int			eLevelId;
 	int			anVis[8];
 	int			anWarp[8];
 	struct VISINFO	*ptNext;
};
typedef struct VISINFO VISINFO, *PTVISINFO;
#define LEVEL_ID_NONE		0
#define LEVEL_VIS_MAX		8

typedef void (__stdcall *PFNDRLGROOMBUILT)(struct DUNGEONROOM *ptRoom);
typedef void (__stdcall *PFNDRLGTOWNPLACED)(int nLevelId, int nFile, int nX, int nY);

struct DRLGROOMWARP
{
 	struct ROOM	*ptDestRoom;
	struct LVLWARPTXT	*ptDef;
 	int			nDefAllowed;
 	struct DRLGTILE	*ptLitTiles;
 	struct DRLGTILE	*ptRoomTiles;
 	struct DRLGROOMWARP	*ptNext;
};
typedef struct DRLGROOMWARP DRLGROOMWARP, *PTDRLGROOMWARP;

struct DRLGROOMLINK
{
 	struct ROOM	*ptOtherRoom;
 	int			nDirection;
 	BYTE		unobserved_8[4];
 	int			nKind;
 	DRLGCOORDS	*ptCoords;
 	struct DRLGROOMLINK	*ptNext;
};
typedef struct DRLGROOMLINK DRLGROOMLINK, *PTDRLGROOMLINK;

struct DRLGFILECYCLE
{
 	int			nDef;
 	int			nFiles;
 	int			nLastFile;
 	struct DRLGFILECYCLE	*ptNext;
};
typedef struct DRLGFILECYCLE DRLGFILECYCLE, *PTDRLGFILECYCLE;

struct DRLGPRESETMARK
{
 	int			nX;
 	int			nY;
 	int			nKind;
};
typedef struct DRLGPRESETMARK DRLGPRESETMARK, *PTDRLGPRESETMARK;

struct DRLGLEVELLINK
{
 	struct DRLGLEVEL	*ptDrlgLevel;
 	int			nDirection;
 	int			nPresetNeighbour;
 	int			field_0c;
 	DRLGCOORDS	*ptCoords;
 	struct DRLGLEVELLINK	*ptNext;
};
typedef struct DRLGLEVELLINK DRLGLEVELLINK, *PTDRLGLEVELLINK;

struct DRLGVERTEX
{
 	int			nX;
 	int			nY;
 	BYTE		bConcaveRun;
 	BYTE		unobserved_9[3];
 	DWORD		dwFlags;
 	struct DRLGVERTEX	*ptNext;
};
typedef struct DRLGVERTEX DRLGVERTEX, *PTDRLGVERTEX;

typedef BOOL (__fastcall *PFNTILESUBTEST)(struct DRLGLEVEL *ptLevel, int nX, int nY);
typedef BOOL (__fastcall *PFNTILESUBFIT)(struct DRLGLEVEL *ptLevel, int nX, int nY, int nDef, int nGrow, int bSides);
typedef BOOL (__fastcall *PFNTILESUBCHECK)(struct DRLGLEVEL *ptLevel, int nX, int nY, int nDest, int nMask, int nCell);
typedef int (__fastcall *PFNTILESUBDEF)(struct DRLGLEVEL *ptLevel, int nStyle, int nSequence);
typedef void (__fastcall *PFNTILESUBCELL)(struct DRLGLEVEL *ptLevel, int nX, int nY);
typedef void (__fastcall *PFNTILESUBSTAMP)(struct DRLGLEVEL *ptLevel, int nX, int nY, int nDef, int nFile, BOOL fBorder);
struct TILESUBCTX
{
 	struct DRLGLEVEL	*ptDrlgLevel;
 	DRLGCOORDS	*ptCellRect;
 	DRLGGRID	*ptDefGrid;
 	DRLGGRID	*ptCellFlagGrid;
 	int			nDefBase;
 	int			nWildcardIndex;
 	int			nType;
 	PFNTILESUBTEST	pfnCellTestOpen;
 	PFNTILESUBFIT	pfnTryPlacePreset;
 	PFNTILESUBCHECK	pfnCheckCell;
 	PFNTILESUBDEF	pfnGetDef;
 	PFNTILESUBCELL	pfnCellClear;
 	PFNTILESUBCELL	pfnCellBlock;
 	PFNTILESUBSTAMP	pfnStampPreset;
};
typedef struct TILESUBCTX TILESUBCTX, *PTTILESUBCTX;

struct OUTDOORENTRY
{
 	int			nX;
 	int			nY;
 	BYTE		bDirection;
 	BYTE		unobserved_9[20 - 9];
};
typedef struct OUTDOORENTRY OUTDOORENTRY, *PTOUTDOORENTRY;

struct OUTDOORINFO
{
 	DWORD		dwFlags;
 	DRLGGRID	tDefGrid;
 	DRLGGRID	tExitGrid;
 	DRLGGRID	tCellFlagGrid;
 	DRLGGRID	field_40;
 	DRLGCOORDS	tCellRect;
 	struct DRLGVERTEX	*ptOutline;
 	struct DRLGVERTEX	*aptEntryPaths[6];
 	OUTDOORENTRY	atEntries[6];
 	OUTDOORENTRY	atEntryEdges[6];
 	OUTDOORENTRY	atMeetingEdges[6];
 	OUTDOORENTRY	atMeetingPoints[6];
 	int			nEntries;
 	struct DRLGLEVELLINK	*ptLevelLinks;
};
typedef struct OUTDOORINFO OUTDOORINFO, *PTOUTDOORINFO;
struct DRLGACTCTX
{
 	struct DRLGLEVEL	*ptFirstLevel;
 	void		*pMemPool;
 	struct HD2ARCHIVE__	*hArchive;
 	struct ACT	*ptOwnerAct;
 	BYTE		bAct;
 	BYTE		unobserved_11[3];
 	D2SEED		tSeed;
 	DWORD		dwDungeonSeed;
 	DWORD		dwMapSeed;
 	DWORD		dwFlags;
 	struct ROOM	atRings[4];
 	struct ROOM	*ptRingCursor;
 	BYTE		bNumTickBuilds;
 	BYTE		bTicksToUpdate;
 	BYTE		unobserved_3de[2];
 	DWORD		dwNumRoomsBuilt;
 	DWORD		dwNumRoomsUnloaded;
 	DWORD		field_3e8;
 	PFNDRLGROOMBUILT	pfnRoomBuilt;
 	PFNDRLGTOWNPLACED	pfnTownPlaced;
 	int			nTombLevelIdA;
	int nTombLevelIdB;
	DWORD adwTileHash[32];
 	DWORD		dwKurastBorderSide;
 	PTVISINFO	ptVisInfo;
};

struct DRLGLEVEL
{
 	struct DRLGACTCTX	*ptDrlg;
 	DWORD		eLevelId;
 	DWORD		dwLevelType;
 	DWORD		dwDrlgType;
 	DWORD		dwFlags;
 	D2SEED		tSeed;
 	BYTE		unobserved_1c[4];
 	DRLGCOORDS	tCoords;
 	struct ROOM	*ptRoomFirst;
 	int			nNumRooms;
 	union
	{
		struct LVLMAZETXT	*ptMazeDef;
		struct PRESETLEVEL	*ptPreset;
		struct OUTDOORINFO	*pOutdoor;
	}				field_38;
 	struct PRESETSUBINFO	*ptRegionFirst;
 	int			nNextLogic;
 	DRLGPRESETMARK	atPresetMarks[32];
 	int			nNumPresetMarks;
 	int			anWarpRoomX[9];
 	int			anWarpRoomY[9];
 	int			nNumWarpRooms;
 	int			*pnJungleDefs;
 	int			nNumClearings;
 	struct DRLGFILECYCLE	*ptFileCycleFirst;
 	int			nNumClients;
 	int			nFreeCountdown;
 	DWORD		*pdwSavedRoomFlags;
 	struct DRLGLEVEL	*ptNext;
};
typedef struct DRLGLEVEL DRLGLEVEL, *PTDRLGLEVEL;
typedef struct DRLGACTCTX DRLGACTCTX, *PTDRLGACTCTX;
typedef struct ROOM ROOM, *PTROOM;
struct LEVELSREC
{
 	int			Layer;
 	int			SizeX;
 	int			SizeY;
 	int			OffsetX;
 	int			OffsetY;
 	int			Depend;
 	int			DrlgType;
 	DWORD		LevelType;
 	int			SubType;
 	int			SubTheme;
 	int			SubWaypoint;
 	int			SubShrine;
 	int			Vis[8];
 	int			Warp[8];
 	BYTE		Intensity;
 	BYTE		Red;
 	BYTE		Green;
 	BYTE		Blue;
 	int			Portal;
 	int			Position;
 	DWORD		SaveMonsters;
 	DWORD		LOSDraw;
};
typedef struct LEVELSREC LEVELSREC, *PTLEVELSREC;
struct LEVELDATAREC
{
 	BYTE		Id;
 	BYTE		Pal;
 	BYTE		Act;
 	BYTE		Rain;
 	BYTE		Mud;
 	BYTE		NoPer;
 	BYTE		IsInside;
	BYTE DrawEdges;
 	int			WarpDist;
 	BYTE		MonLvl1;
 	BYTE		MonLvl2;
 	BYTE		MonLvl3;
 	BYTE		unobserved_f[1];
 	int			MonDen;
 	BYTE		MonUMin;
 	BYTE		MonUMax;
 	BYTE		MonWndr;
 	BYTE		MonSpcWalk;
 	BYTE		Quest;
 	BYTE		Mtot;
 	BYTE		unobserved_1a[28 - 26];
 	DWORD		M[25];
 	int			S[25];
 	BYTE		Utot;
 	BYTE		unobserved_e5[3];
 	int			U[25];
 	int			C[5];
 	int			CA[5];
 	int			CD[5];
 	BYTE		Waypoint;
 	BYTE		ObjGrp[8];
 	BYTE		ObjPrb[8];
 	char		LevelName[40];
 	char		LevelWarp[40];
 	char		EntryFile[40];
 	BYTE		unobserved_211[1];
 	WORD		wszLevelName[40];
 	WORD		wszLevelWarp[40];
 	BYTE		unobserved_2b2[2];
	int Themes;
	int FloorFilter;
	int BlankScreen;
 	BYTE		SoundEnv;
 	BYTE		unobserved_2b9[3];
};
typedef struct LEVELDATAREC LEVELDATAREC, *PTLEVELDATAREC;
struct PRESETDS1;
struct PRESETUNIT;
struct LVLPRESTTXT;
struct PRESETSUBINFO
{
 	int			nDef;
 	DWORD		nIndex;
 	struct LVLPRESTTXT	*pRecord;
 	struct PRESETDS1	*ptFile;
 	DRLGCOORDS	tCoords;
 	struct DRLGVERTEX	*field_20;
 	struct DRLGGRID	tLinks;
 	struct PRESETUNIT	*ptUnits;
 	DWORD		dwDefUnitsPending;
 	int			nNumPops;
 	int			*pnPopIds;
 	int			*pnPopSubs;
 	int			*pnPopTicks;
 	DRLGCOORDS	*ptPopCoords;
 	struct PRESETSUBINFO	*ptNext;
};
typedef struct PRESETSUBINFO PRESETSUBINFO, *PTPRESETSUBINFO;
struct PRESETLINK
{
 	BYTE		unobserved_0[12];
 	DWORD		dwFlags;
};
typedef struct PRESETLINK PRESETLINK, *PTPRESETLINK;
struct PRESETINFO
{
 	DWORD		dwDef;
 	int			nIndex;
 	PTPRESETSUBINFO	pSubInfo;
 	DWORD		dwFlags;
 	DRLGGRID	atWalls[4];
 	DRLGGRID	atOrientations[4];
 	DRLGGRID	atFloors[2];
 	DRLGGRID	tShadows;
 	PTPRESETLINK	ptLink;
 	struct GAMECOORD	*ptPoints;
 	int			nPoints;
};
typedef struct PRESETINFO PRESETINFO, *PTPRESETINFO;
struct PRESETLEVEL
{
 	PTPRESETSUBINFO	ptRegion;
 	int			nFile;
};
typedef struct PRESETLEVEL PRESETLEVEL, *PTPRESETLEVEL;
struct PRESETROOM
{
 	BYTE		unobserved_0[32];
 	PTPRESETINFO	pInfo;
};
typedef struct PRESETROOM PRESETROOM, *PTPRESETROOM;
struct PRESETFILELIST
{
 	DWORD		nNodes;
 	BYTE		*pArray;
};
typedef struct PRESETFILELIST PRESETFILELIST, *PTPRESETFILELIST;

struct PRESETPATHNODE
{
 	int			nAction;
 	int			nX;
 	int			nY;
};
typedef struct PRESETPATHNODE PRESETPATHNODE, *PTPRESETPATHNODE;

struct PRESETUNIT
{
 	int			nUnitType;
 	int			nClassId;
 	int			nMode;
 	int			nX;
 	int			nY;
 	DWORD		dwFlags;
 	PTPRESETFILELIST	ptPath;
 	struct PRESETUNIT	*ptNext;
};
typedef struct PRESETUNIT PRESETUNIT, *PTPRESETUNIT;

PTPRESETUNIT __fastcall DrlgRoomNewPresetUnit(ROOM *ptRoom, void *pPool, int nType, int nId, int nMode, int nX, int nY);

struct PRESETCLUSTER
{
 	int			nX;
 	int			nY;
 	int			nWidth;
 	int			nHeight;
 	BYTE		unobserved_10[4];
 	int			nAlternates;
};
typedef struct PRESETCLUSTER PRESETCLUSTER, *PTPRESETCLUSTER;

struct PRESETDS1
{
 	int			field_00;
 	int			*pnBuffer;
 	BYTE		unobserved_8[4];
 	int			nSizeX;
 	int			nSizeY;
 	int			nWallLayers;
 	int			nFloorLayers;
 	int			*apnOrientations[4];
 	int			*apnWalls[4];
 	int			*apnFloors[2];
 	int			*pnShadows;
 	int			*field_48;
 	int			nClusters;
 	PTPRESETCLUSTER	ptClusters;
 	PTPRESETUNIT	ptUnits;
 	BYTE		unobserved_58[4];
};
typedef struct PRESETDS1 PRESETDS1, *PTPRESETDS1;

void __fastcall PresetLoadFile(PTPRESETDS1 *pptFile, struct HD2ARCHIVE__ *hArchive, const char *pszFileName);
void __fastcall PresetFreeFile(PTPRESETDS1 *pptFile);

#define GUILD_POST_BUFFER_SIZE	1024
struct GUILDDATA
{
 	void		*pPool;
 	BYTE		*pbSaveData;
 	WORD		wSaveDataReceived;
 	WORD		wSaveDataTotalSize;
 	BYTE		*pbRosterData;
 	WORD		wRosterDataReceived;
 	WORD		wRosterDataTotalSize;
 	void		*pVaultItemData;
 	WORD		wVaultItemDataSize;
 	BYTE		unobserved_1a[28 - 26];
 	void		*pTrophyCaseItemData;
 	WORD		wTrophyCaseItemDataSize;
 	BYTE		unobserved_22[36 - 34];
 	DWORD		dwActive;
 	BYTE		szTag[44 - 40];
 	BYTE		szName[72 - 44];
 	BYTE		szWebLink[291 - 72];
 	BYTE		szCharter[548 - 291];
 	BYTE		bMembers;
 	BYTE		bEmblemIcon;
 	BYTE		bEmblemColor1;
 	BYTE		bEmblemColor2;
 	BYTE		field_228;
 	BYTE		unobserved_229[1];
 	WORD		wRank;
 	DWORD		dwFlags;
 	unsigned __int64  qwCounterA;
 	unsigned __int64  qwCounterB;
 	DWORD		dwVaultInventory;
 	DWORD		dwVaultUnitId;
 	DWORD		dwTrophyCaseInventory;
 	DWORD		dwTrophyCaseUnitId;
 	DWORD		dwMessageBoardUnitId;
 	BYTE		abGuildPostBuffer[GUILD_POST_BUFFER_SIZE];
 	int		nGuildPostCursor;
 	WORD		wGuildPostTotalSize;
 	WORD		wGuildPostReceived;
 	struct GUILDLISTNODE	*ptMemberList;
};
typedef struct GUILDDATA GUILDDATA, *PTGUILDDATA;
struct GUILDLISTNODE
{
 	char		szName[16];
 	BYTE		bMemberId;
 	BYTE		field_11;
 	WORD		field_12;
 	WORD		wFlags;
 	DWORD		dwDonated;
 	struct GUILDLISTNODE	*ptNext;
};
typedef struct GUILDLISTNODE GUILDLISTNODE, *PTGUILDLISTNODE;
struct MISSILEDATA
{
 	BYTE		unobserved_0[4];
	DWORD dwFlags;
	DWORD dwLastCollideType;
 	DWORD		dwLastCollideId;
 	DWORD		field_0c;
 	DWORD		field_10;
 	DWORD		dwSpawnClass;
 	DWORD		dwSpawnRadius;
 	DWORD		field_1c;
 	DWORD		field_20;
 	DWORD		dwRange;
 	DWORD		dwRangeLeft;
 	DWORD		dwLevel;
 	BYTE		field_30[4];
 	DWORD		dwActivateAt;
	void *ptStream;
};
typedef struct MISSILEDATA MISSILEDATA, *PTMISSILEDATA;

struct MISSILETBLREC
{
 	BYTE		unobserved_0[88];
 	BYTE		AnimLen;
 	BYTE		unobserved_59[15];
 	BYTE		LastCollide;
 	BYTE		unobserved_69[4];
 	BYTE		Size;
 	BYTE		unobserved_6e[2];
 	BYTE		Explosion;
 	BYTE		unobserved_71[99];
 	DWORD		HitClass;
};
typedef struct MISSILETBLREC MISSILETBLREC, *PTMISSILETBLREC;

DWORD __stdcall INVENTORYTestItemFits(PTINVENTORY ptInventory, HUNIT hItem);
void __stdcall INVENTORYClearGridLocationSafe(PTINVENTORY ptInventory, HUNIT hUnit, HUNIT hItem, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage, const char *pszFile, int nLine);
DWORD __stdcall ITEMSTestTypeGroupMatch(HUNIT hItem1, HUNIT hItem2);

DWORD __stdcall ITEMSDataGetModType(HUNIT hItem);
DWORD __stdcall ITEMSDataGetUniqueOrSetRow(HUNIT hItem);
DWORD __stdcall ITEMSGetType(HUNIT hItem);
BYTE __stdcall ITEMSDataGetPage(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeTwoHanded(HUNIT hItem);
BOOL __stdcall ITEMSTestOneOrTwoHanded(HUNIT hPlayer, HUNIT hItem);
DWORD __stdcall ITEMSIsWeapon(HUNIT hItem);
WORD __stdcall ITEMSDataGetVersion(HUNIT hItem);
void __stdcall ITEMSDataSetVersion(HUNIT hItem, WORD wVersion);
BOOL __stdcall ITEMSIsA(HUNIT hItem, int nType);
BOOL __stdcall ITEMSIsAByIndex(DWORD dwItemClassIndex, int nType);
#define ITEMTYPE_WEAPON_TYPE 45
BYTE __stdcall ITEMSGetCategory(HUNIT hItem);
PTINVLISTNODE __stdcall INVENTORYListFindNode(void *ptContainer, HUNIT hItem);

void __stdcall ITEMSGetTypeInvWidthHeight(HUNIT hItem, BYTE *pbInvWidth, BYTE *pbInvHeight, const char *pszFile, int nLine);
BYTE __stdcall ITEMSGetTypeComponent(HUNIT hItem);
DWORD __stdcall ITEMSTestTypeBodyLocEqual(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSTestFitsInventorySpace(HUNIT hItem, HUNIT hOwner, BOOL fSockets, int *pnFitsWidth, int *pnFitsHeight, int *pnFitsCount);
BOOL __stdcall ITEMSTestEffectsActive(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeBelt(HUNIT hItem);
DWORD __stdcall UnitGetX(PTUNIT ptUnit);
void __stdcall UnitSetX(PTUNIT ptUnit, DWORD dwX);
DWORD __stdcall UnitGetY(PTUNIT ptUnit);
void __stdcall UnitSetY(PTUNIT ptUnit, DWORD dwY);
int __stdcall UnitGetInvRecordIndex(HUNIT hUnit, BYTE bPage, BOOL fBigCube);
DWORD __stdcall UnitGetItemCodeValue(HUNIT hItem);
BOOL __stdcall COMPOSITTestSlotMember(int nSlot);
DWORD __stdcall COMPOSITGetUnitWeaponClass(PTUNIT hUnit, DWORD dwInventory, DWORD dwIndexOut, DWORD dwMode, DWORD dwTranslateMode);
PTINVLISTNODE __stdcall INVENTORYNodeGetNext(PTINVLISTNODE ptNode);
HUNIT __stdcall INVENTORYNodeGetKeyA(PTINVLISTNODE ptNode);

void __cdecl LoggingWrite(int nArg1, int nArg2, int nArg3, DWORD dwFlags, const char *pszFile, int nLine, const char *pszFormat, ...);

PTSKILL __fastcall SkillsHeadGetLeftSkill(PTSKILLHEAD ptInfo);
PTSKILL __fastcall SkillsHeadGetRightSkill(PTSKILLHEAD ptInfo);
PTSKILL __fastcall SkillsHeadGetThirdCached(PTSKILLHEAD ptInfo);
void __fastcall SkillsHeadSetThirdCached(PTSKILLHEAD ptInfo, PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeType(HSKILL hSkill);

BOOL __fastcall StatsUnitTestFormState(HUNIT hUnit);

BOOL __fastcall StatsTestStateInSet(int nShift, DWORD dwFlagBlock0, DWORD dwFlagBlock1, DWORD dwFlagBlock2, DWORD dwFlagBlock3, DWORD dwFlagBlock4);

void __stdcall StatsUnitSetActiveStateBit(HUNIT hUnit, int nShift, BOOL fSet);
void __stdcall StepLeaveRoom(PTPATH ptPath);


typedef DWORD (__stdcall *PFNROOMCALLBACK)(GAMEROOM *ptNear, void *pContext);
typedef BOOL(__fastcall *PFNUNITTEST)(PTUNIT, DWORD);
typedef BOOL (__fastcall *PFNUNITUTILTEST)(PTUNIT);
typedef void (__fastcall *PFNSTATCHANGE)(HUNIT hUnit, int eStat, int nValue, DWORD dwArg);
typedef int(__fastcall *PFNSPAWNCLASS)(HUNIT);
typedef void(__fastcall *PFNMISSTREAMHIT)(HUNIT hMissile, HUNIT hUnit);
typedef HUNIT(__fastcall *PFNMISSTREAMCREATE)(void *pGame, HUNIT hUnit, int nX, int nY, int nRange, int nKind, BYTE bDirection);
typedef void(__fastcall *PFNMISSTREAMFREE)(HUNIT hUnit);

DWORD __stdcall ChatNodeGetTextBox(PTCHATNODE hNode);
PTCHATNODE __stdcall ChatNodeNew(void *pPool, const char *pszInput, DWORD dwFrame);
void __stdcall ChatNodeFree(void *pPool, PTCHATNODE hNode);
DWORD __stdcall ChatNodeGetDuration(PTCHATNODE hNode);
DWORD __stdcall ChatNodeGetEndFrame(PTCHATNODE hNode);
void __stdcall ChatNodeCopyString(PTCHATNODE hNode, char *pszDst);
void __stdcall ChatNodeSetTextBox(PTCHATNODE hNode, DWORD dwValue);
BYTE __stdcall ChatNodeGetMessageByte(PTCHATNODE hNode);

DWORD __fastcall CollisnGetZero(void);
WORD __stdcall CollisnTestPoint(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern);
WORD __stdcall CollisnTestSize(GAMEROOM *hRoom, int nX, int nY, int nSize, DWORD dwPattern);
WORD __stdcall CollisnTestArea(GAMEROOM *hRoom, int nX, int nY, int nWidth, int nHeight, DWORD dwPattern);
WORD __stdcall CollisnTestPattern(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern);
BOOL __stdcall CollisnTestPatternAny(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern);
void __stdcall CollisnClearPoint(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern);
void __stdcall CollisnClearSize(GAMEROOM *hRoom, int nX, int nY, int nSize, DWORD dwPattern);
void __stdcall CollisnClearArea(GAMEROOM *hRoom, int nX, int nY, int nWidth, int nHeight, DWORD dwPattern);
void __stdcall CollisnClearPattern(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern);
void __stdcall CollisnSetPoint(GAMEROOM *hRoom, int nX, int nY, DWORD dwPattern);
void __stdcall CollisnSetSize(GAMEROOM *hRoom, int nX, int nY, int nSize, DWORD dwPattern);
void __stdcall CollisnSetArea(GAMEROOM *hRoom, int nX, int nY, int nWidth, int nHeight, DWORD dwPattern);
void __stdcall CollisnSetPattern(GAMEROOM *hRoom, int nX, int nY, int ePattern, DWORD dwPattern);
WORD __fastcall CollisnMoveSize(GAMEROOM *hRoom, int nX, int nY, int nNewX, int nNewY, int nSize, DWORD dwPattern, DWORD dwTestPattern);
WORD __fastcall CollisnMovePattern(GAMEROOM *hRoom, int nX, int nY, int nNewX, int nNewY, int ePattern, DWORD dwPattern, DWORD dwTestPattern);
void __fastcall CollisnDualUpdate(PTGAMEROOM hFromRoom, DWORD dwFromX, DWORD dwFromY, PTGAMEROOM hToRoom, DWORD dwToX, DWORD dwToY, DWORD dwCollisionPattern, DWORD dwCollisionMask);
GAMEROOM * __stdcall CollisnFindSpawnPointNear(GAMEROOM *hRoom, struct COLPOINT *ptSpawnPoint, int nSize, DWORD dwPattern, BOOL fFallback);
GAMEROOM * __stdcall CollisnFindSpawnPointRadius(GAMEROOM *hRoom, struct COLPOINT *ptSpawnPoint, int nSize, DWORD dwPattern, BOOL fFallback, int nMaxRadius);
void __fastcall CollisnFindFreeArea(GAMEROOM *hRoom, struct COLPOINT *ptCoord, int nSize, DWORD dwPattern, GAMEROOM **pptRoom);
GAMEROOM * __stdcall CollisnFindSpawnPointStep(GAMEROOM *hRoom, struct COLPOINT *ptSpawnPoint, int nSize, DWORD dwPattern, int nStep);
GAMEROOM * __stdcall CollisnFindSpawnPointField(GAMEROOM *hRoom, struct COLPOINT *ptSpawnPoint, struct COLPOINT *ptField, int nSize, DWORD dwPattern, DWORD dwFieldPattern, BOOL fFallback);

void __stdcall COMPOSITGetCofName(HUNIT hUnit, DWORD nClass, DWORD nMode, DWORD eTOU, DWORD dwInventory, char *pszOut, DWORD *pdwWeaponClass, BOOL fPath, BOOL fResolve);
void __stdcall COMPOSITGetCofNameForUnit(PTUNIT hUnit, DWORD dwCofNameOut, DWORD dwWeaponClassOut, DWORD dwFullPath, DWORD dwResolve, DWORD dwInventory, DWORD dwMode);
DWORD __stdcall COMPOSITGetWeaponClassIndex(DWORD dwCode);
DWORD __stdcall COMPOSITGetWeaponClass(HUNIT hUnit, DWORD eTOU, DWORD nClass, DWORD nMode, DWORD dwInventory, DWORD *pdwIndex);
BOOL __stdcall COMPOSITIsRangedAttack(PTUNIT hUnit);
DWORD __stdcall COMPOSITGetComponentByte(int eComponent, BYTE *pbRecord);

void __stdcall AnimTblsSetUnitAnimSpeed(PTUNIT hUnit, DWORD dwSpeed);
BOOL __stdcall AnimTblsGetAnimInfo(char *pszName, int *pnFrames, int *pnSpeed, int *pnFirstFrame);

int __fastcall ArenaGetCharTemplateCount(void);
int __fastcall ArenaGetCharTemplateClass(int nTemplate, int nLevel);

void __stdcall DataTblsFreeAll(void);
void * __stdcall DataTblsLoadExcelFile(struct HD2ARCHIVE__ *hArchive, const char *pszName, const char *pszExt, int *pnSize);
void __stdcall DataTblsWriteBinFile(const char *pszName, void *pRecords, int nSize, int nRows);
struct SKILLSTXT * __stdcall DataTblsGetSkill(int nSkill);
int __fastcall DataTblsGetSkillCount(void);
DWORD __stdcall DataTblsGetExperience(int nClass, int nLevel);
int __stdcall DataTblsGetMaxLevel(int nClass);
int __stdcall DataTblsGetLevelFromExperience(int nClass, DWORD dwExperience);
void __stdcall DataTblsSetReady(BOOL bReady);

void __stdcall FieldTblsGetCenter(int *pnX, int *pnY);
int __fastcall FieldTblsGetWidth(void);
int __fastcall FieldTblsGetHeight(void);
int __stdcall FieldTblsGetAt(DWORD *tField, int nX, int nY);
BOOL __stdcall FieldTblsStep(DWORD *tField, int *pnX, int *pnY);

int __fastcall HoradricCubeGetRecipeCount(void);

DWORD __stdcall ItemTblsGetItemIndex(int nIndex);
int __stdcall ItemTblsFindItemIndexByCode(DWORD dwCode);
int * __fastcall ItemTblsGetGambleItems(void);

PTLEVELSREC __fastcall LvlTblsGetLevelDef(int eLevelID);
int __fastcall LvlTblsGetAutomapCel(int eLevelType, int nTile, int nStyle, int nSequence);
struct LVLTYPESTXT * __stdcall LvlTblsGetLevelTypeDef(int nType);
struct LVLPRESTTXT * __stdcall LvlTblsGetPrest(int nIndex);
PTLEVELDATAREC __stdcall LvlTblsGetLevelData(int eLevelID);
BYTE __stdcall LvlTblsGetRain(int eLevelID);
BYTE __stdcall LvlTblsGetMud(int eLevelID);
BYTE __stdcall LvlTblsGetNoPer(int eLevelID);
BOOL __stdcall LvlTblsTestLevelTypeAct(int nType, BYTE bAct);
void __stdcall LvlTblsGetLevelTypeFile(int nType, int nFile, char *pszFile);
DWORD __stdcall LvlTblsGetMonLvl(int eLevelID, BYTE bDifficultyLevel, BOOL fExpansion);
int  *__fastcall LvlTblsGetPortalLevels(int *pnCount);

struct MISSILESTXT * __stdcall MissileTblsGetMissile(int eMissile);
int __stdcall MissileTblsGetVel(int eMissile);

PTMONSTATS __stdcall MonsterTblsGetStats(int nClass);
BOOL __stdcall MonsterTblsGetRun(int nClass, int *pnRunCount, int *pnRunIndex);
void __stdcall MonsterTblsSetVelocity(int nClass, int nVelocity);
WORD * __fastcall MonsterTblsGetRandomUniqueTitle(PTUNIT hUnit);
WORD * __fastcall MonsterTblsGetRandomUniquePrefix(PTUNIT hUnit);
WORD * __fastcall MonsterTblsRollUniqueSuffix(PTUNIT hUnit);
WORD * __fastcall MonsterTblsRollUniqueAppellation(PTUNIT hUnit);
void * __fastcall MonsterTblsGetTreasureClassDesc(void);
void * __stdcall MonsterTblsGetTreasureClass(int nIndex);
int __stdcall MonsterTblsGetTreasureClassName(int nIndex, char *pszName);
BOOL __stdcall MonsterTblsTestSecondIsSel(PTUNIT hMonster);
BOOL __stdcall MonsterTblsTestNeverSel(PTUNIT hMonster);

int __fastcall ObjTblsGetShrineCount(void);
struct OBJECTSTXT * __stdcall ObjTblsGetObject(DWORD nIndex);

int __stdcall OverlayTblsGetFrames(int eOverlay);
int __stdcall OverlayTblsGetPreDraw(int eOverlay);
int __stdcall OverlayTblsGetXoffset(int eOverlay);
int __stdcall OverlayTblsGetYoffset(int eOverlay);
int __stdcall OverlayTblsGetTrans(int eOverlay);
BOOL __stdcall OverlayTblsGetLight(int eOverlay, int *pnInitRadius, int *pnRadius, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue);
int __stdcall OverlayTblsGet1ofN(int eOverlay);
int __stdcall OverlayTblsGetDir(int eOverlay);

DWORD __stdcall OverlayTblsGetAnimSequence(PTUNIT hUnit);
DWORD __stdcall SequenceGetLengthFixed(PTUNIT hUnit);
DWORD __stdcall SequenceGetFrameCount(PTUNIT hUnit);

DWORD __stdcall TransformTblsWarnStub(DWORD dwUnused1, DWORD dwUnused2);

void __stdcall DrlgActUpdateRooms(DRLGACTCTX *ptAct);
void __fastcall DrlgGetBuiltCounts(DWORD *pdwClientBuilt, DWORD *pdwClientCount, DWORD *pdwServerBuilt, DWORD *pdwServerCount);

DWORD __stdcall DrlgGetLevelType(DWORD nLevelId);
BYTE __stdcall DrlgGetActNum(int nLevelId);
DWORD __stdcall DrlgGetLevelLOSDraw(DWORD nLevelId);
DWORD __stdcall DrlgGetLevelSaveMonsters(DWORD nLevelId);
PTDRLGLEVEL __stdcall DrlgGetLevel(struct DRLGACTCTX *pDrlgAct, DWORD nLevelId);
void __stdcall DrlgGenerateLevel(DRLGLEVEL *ptLevel);
void __fastcall DrlgFreeAct(DRLGACTCTX *ptAct);
DRLGLEVEL * __fastcall DrlgNewLevel(DRLGACTCTX *ptAct, int nLevelId);
DRLGACTCTX * __fastcall DrlgNewAct(ACT *ptOwner, BYTE bAct, struct HD2ARCHIVE__ *hArchive, DWORD dwMapSeed, int nInitLevel, DWORD dwFlags, DWORD dwGame, PFNDRLGROOMBUILT pfnRoomBuilt, PFNDRLGTOWNPLACED pfnTownPlaced);

DWORD __fastcall PresetRoomGetInfoFirstDword(PTPRESETROOM pRoom);
BYTE * __fastcall PresetRoomGetFile(PTPRESETROOM pRoom);
PTPRESETFILELIST __fastcall PresetFileListClone(void *pPool, PTPRESETFILELIST pSource);
DWORD __fastcall PresetInfoDetachFirstDword(PTPRESETINFO pInfo, DWORD *pdwOut);
void __fastcall PresetFileListFree(void *pPool, PTPRESETFILELIST pList);
int __stdcall PresetTagTableCountRow(BYTE bRow);
int __stdcall PresetTagTableGetCell(BYTE bRow, int nCol);
int __stdcall PresetMonsterRemapCountRow(BYTE bRow);
int __stdcall PresetMonsterRemapGetCell(BYTE bRow, int nCol);

DWORD __fastcall RoomTileGetThirdArrayCount(PTDUNGEONROOM ptRoom);

struct ROOM  *__fastcall DungeonRoomGetDrlgRoom(PTGAMEROOM ptRoom);
int * __stdcall DungeonRoomGetLevelWarpX(PTDUNGEONROOM ptRoom);
void __stdcall DungeonRoomSetWarpsDefAllowed(PTDUNGEONROOM ptRoom, int nValue);
UNIT * __stdcall DungeonRoomGetWarpUnit(PTDUNGEONROOM ptRoom, int bExit, struct LVLWARPTXT **pptWarpDef);
struct LVLWARPTXT * __stdcall DungeonRoomGetUnitWarpDef(PTDUNGEONROOM ptRoom, UNIT *ptUnit);
DWORD __stdcall DungeonRoomGetUnitList(PTDUNGEONROOM ptRoom);
struct DRLGTILE * __stdcall DungeonActGetTile(PTACT ptAct);
DWORD __stdcall DungeonRoomGetPlayerUnits(PTDUNGEONROOM ptRoom);
DWORD __stdcall DungeonActGetInitialLevelId(PTACT ptAct);
PTACT __stdcall DungeonNewAct(BYTE bAct, DWORD dwMapSeed, DWORD dwClient, DWORD dwGame, void *pPool, int nInitLevel, PFNDRLGROOMBUILT pfnRoomBuilt, PFNDRLGTOWNPLACED pfnTownPlaced);
DWORD __stdcall DungeonFreeAct(PTACT ptAct);
DWORD __stdcall DungeonRoomsOverlap(GAMEROOM *ptFirst, GAMEROOM *ptSecond);
GAMEROOM * __stdcall DungeonActFindRoomByPoint(PTACT hAct, int nX, int nY);
DWORD __stdcall DungeonRoomTestPointInSecondRect(GAMEROOM *hRoom, int nX, int nY);
DWORD __stdcall DungeonRoomGetKindFlag(PTDUNGEONROOM ptRoom);
GAMEROOM * __stdcall DungeonGetActStartRoom(PTACT ptAct, int nLevelId, DWORD dwArg, int *pnX, int *pnY, DWORD dwArg6);
GAMEROOM * __stdcall DungeonGetWarpRoom(PTACT ptAct, int nLevelId, DWORD dwArg, int *pnX, int *pnY);
int __stdcall DungeonActGetDrawnLevel(PTACT ptAct);
DWORD __stdcall DungeonRoomGetSecondRectShape(GAMEROOM *pPrimary, DWORD dwUnused);
void __stdcall DungeonRoomForEachNear(GAMEROOM *ptRoom, PFNROOMCALLBACK pfnRoomCallback, void *pContext);
GAMEROOM * __stdcall DungeonRoomFindNearByPoint(GAMEROOM *ptRoom, int nX, int nY);
GAMEROOM * __stdcall DungeonTestRoomGame(ACT *hRoom, int nX, int nY);
void __stdcall DungeonRoomGetScaledBounds(GAMEROOM *hRoom, GAMERECTLTRB *prc);
void __stdcall DungeonRoomGetRectLTRB(GAMEROOM *pRoom, GAMERECTLTRB *prc);
void __stdcall DungeonRoomGetLight(PTDUNGEONROOM ptRoom, BYTE *pbIntensity, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue);
PTPRESETUNIT __stdcall DungeonRoomGetPresetUnits(PTDUNGEONROOM ptRoom);
GAMEROOM * __stdcall DungeonActGetFirstRoom(PTACT ptAct);
int __stdcall DungeonRoomGetVisLevel(PTDUNGEONROOM ptRoom, int nIndex);
DWORD __stdcall DungeonRoomGetLevelIdChecked(PTDUNGEONROOM ptRoom);
BOOL __stdcall DungeonRoomHasExitFlags(PTDUNGEONROOM ptRoom);
const char * __stdcall DungeonRoomGetFileName(PTDUNGEONROOM ptRoom);
void __stdcall DungeonRoomSwitch(PTDUNGEONROOM ptFrom, PTDUNGEONROOM ptTo);
void __stdcall DungeonActFindRoomA(PTACT ptAct, DWORD dwLevelId, DWORD dwX, DWORD dwY, PTDUNGEONROOM ptRoom);
void __stdcall DungeonActFindRoomB(PTACT ptAct, DWORD dwLevelId, DWORD dwX, DWORD dwY, PTDUNGEONROOM ptRoom);
PTDUNGEONROOM __stdcall DungeonActGetLevelRoom(PTACT ptAct, DWORD dwX, DWORD dwY);
void __stdcall DungeonRoomAddNode(PTGAMEROOM ptRoom, DWORD dwType, DWORD dwUnitId);
void __stdcall DungeonRoomFreeNodes(PTGAMEROOM ptRoom);
PTDUNGEONROOMNODE __stdcall DungeonRoomGetNodes(PTGAMEROOM ptRoom);
DUNGEONROOM * __stdcall DungeonActGetFirstActiveRoom(PTACT ptAct);
DUNGEONROOM * __stdcall DungeonActGetNextActiveRoom(PTACT ptAct, PTDUNGEONROOM ptRoom);
BOOL __stdcall DungeonRoomCanRelease(PTACT ptAct, PTDUNGEONROOM ptRoom);
BOOL __stdcall DungeonRoomIsIdle(PTDUNGEONROOM ptRoom);
BOOL __stdcall DungeonRoomNearAllFlagged(PTGAMEROOM ptRoom);
DWORD __stdcall DungeonRoomTestPopulated(PTGAMEROOM ptRoom);
void __stdcall DungeonRoomSetPopulated(PTGAMEROOM ptRoom, BOOL fSet);
void __stdcall DungeonActRemoveRoom(PTACT ptAct, PTGAMEROOM ptRoom);
void __stdcall DungeonRoomChangeLevel(PTDUNGEONROOM ptFrom, PTDUNGEONROOM ptTo);
void __stdcall DungeonActFreeIdleLevels(PTACT ptAct);
void __stdcall DungeonRoomAddClient(PTGAMEROOM ptRoom, GAMEROOM *hClient);
void __stdcall DungeonRoomRemoveClient(PTGAMEROOM ptRoom, GAMEROOM *hClient);
DWORD __stdcall DungeonRoomTickEmptyCounter(PTGAMEROOM ptRoom);
BOOL __stdcall DungeonRoomIsTown(PTDUNGEONROOM ptRoom);
BOOL __stdcall DungeonRoomIsNone(PTDUNGEONROOM ptRoom);
DWORD __stdcall DungeonRoomTestSkipsChangedList(PTGAMEROOM ptRoom);
DWORD __stdcall DungeonActGetTownLevelId(BYTE bAct);
BOOL __stdcall DungeonLevelIsTown(int nLevelId);
DWORD __stdcall DungeonRoomGetOutdoorFlag(PTDUNGEONROOM ptRoom);
DWORD __stdcall DungeonActGetDrlgAct(PTACT ptAct);
DWORD __stdcall DungeonActGetMapSeed(PTACT ptAct);
int __stdcall DungeonActCountLevelRooms(PTACT ptAct, int nLevelId);
void __stdcall DungeonRoomShowWarpTiles(PTDUNGEONROOM ptRoom, int nExit);
void __stdcall DungeonRoomHideWarpTiles(PTDUNGEONROOM ptRoom, int nExit);
void __stdcall DungeonRoomUpdateDoors(PTDUNGEONROOM ptRoom, int nX, int nY, BOOL fReopen);
void __stdcall DungeonRoomGetPoints(PTDUNGEONROOM ptRoom, struct GAMECOORD **pptPoints, int *pnCount);
int __stdcall DungeonGetLogicValue(PTGAMEROOM ptRoom, int nX, int nY);
PTDRLGLOGICNODE __stdcall DungeonRoomGetLogicNode(PTDUNGEONROOM ptRoom, int nX, int nY);
PTDRLGLOGICNODE __stdcall DungeonRoomGetLogicList(PTDUNGEONROOM ptRoom);
void __stdcall DungeonGetPortalLevels(void *pPool, DWORD dwMask, int **ppnLevels, int *pnCount);
DWORD __stdcall DungeonGetPortalLevelBit(int nLevelId);
void __stdcall DungeonRoomIncPlayerUnits(PTDUNGEONROOM ptRoom);
void __stdcall DungeonRoomDecPlayerUnits(PTDUNGEONROOM ptRoom);
void __stdcall DungeonRoomSetHold(PTDUNGEONROOM ptRoom, BOOL fClear);
void __stdcall DungeonActSetRoomMadeCallback(PTACT ptAct, DWORD dwValue);
void __stdcall DungeonRoomAnimateNear(PTDUNGEONROOM ptRoom);
void __stdcall DungeonActSyncAnimFrames(PTACT ptAct, PTGAMEROOM ptFrom, PTGAMEROOM ptTo);
void __stdcall DungeonRoomRingBufferPush(PTGAMEROOM hRoom, DWORD dwValue);
void __stdcall DungeonCalcScreenToTile(int *pnA, int *pnB);
void __stdcall DungeonCalcTileToScreen(int *pnA, int *pnB);
void __stdcall DungeonCalcSubtileToScreen(int *pnA, int *pnB);
void __stdcall DungeonCalcScaledSubtileToScreen(int *pnA, int *pnB);
void __stdcall DungeonCalcScreenToTileFloor(int nA, int nB, int *pnOut1, int *pnOut2);
void __stdcall DungeonCalcTileToScreenOffset(int nA, int nB, int *pnOut1, int *pnOut2);

void __stdcall EnvScreenToTilePair(int *pnA, int *pnB);
void __stdcall EnvScreenToTilePairRaw(int *pnA, int *pnB);
void __stdcall EnvTileToSubtile(int *pnA, int *pnB);
void __stdcall EnvComputeTileBoundsPair(int nA, int nB, int *pnOutC, int *pnOutD);
void __stdcall EnvComputeScreenOriginPair(int nA, int nB, int *pnOutC, int *pnOutD);
BOOL __stdcall EnvTick(PTACT ptAct, struct DUNGEONROOM *ptRoom);
BOOL __stdcall EnvTickCycle(PTACT ptAct, int nAct);
void __stdcall EnvGetSun(PTACT ptAct, float *pfX, float *pfY, float *pfZ, DWORD *pdwZero);
int __stdcall EnvGetIntensity(PTACT ptAct);
void __stdcall EnvGetColor(PTACT ptAct, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue);
DWORD __stdcall EnvGetZeroField(PTACT ptAct);
void __stdcall EnvNextCycle(PTACT ptAct, struct DUNGEONROOM *ptRoom);
int __stdcall EnvGetCycle(PTACT ptAct);
void __stdcall EnvGetState(PTACT ptAct, int *pnCycle, int *pnAngle, BOOL *pfAlt);
void __stdcall EnvSetCycle(PTACT ptAct, struct DUNGEONROOM *ptRoom, int nIndex, int nAngle, BOOL fAlt);
int __stdcall EnvGetCycleValue(PTACT ptAct);
int __stdcall EnvGetCycleTime(PTACT ptAct);
void __stdcall EnvNextCycleTime(PTACT ptAct, struct DUNGEONROOM *ptRoom);
void __stdcall EnvSetAltCycle(PTACT ptAct);
void __stdcall EnvSetUsualCycle(PTACT ptAct);

DWORD __stdcall INVENTORYNodeGetItemId(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeGetCategory(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeSetAcceptedIfWeapon(PTINVLISTNODE ptNode, DWORD dwValue);
DWORD __stdcall INVENTORYNodeGetAccepted(PTINVLISTNODE ptNode);
HUNIT __stdcall INVENTORYNodeGetKeyB(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeGetDeltaItemId(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeGetTrackedNext(PTINVLISTNODE ptNode);
HUNIT __stdcall INVENTORYNodeGetTrackedKey(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeGetTrackedData(PTINVLISTNODE ptNode);
DWORD __stdcall INVENTORYNodeGetTrackedFlag(PTINVLISTNODE ptNode);
int __stdcall ITEMSUnpackByTime(int nPacked, int nPeriod, int *pnPeriod, int *pnMin, int *pnMax);
void __stdcall LoggingUnpackDword(int nPacked, DWORD *pdwLow, int *pnHigh);
void __stdcall ITEMSUnpackCastSkill(int nPacked, int *pnSkill, int *pnLevel, int *pnChance);
void __stdcall ITEMSUnpackCharges(int nPacked, int *pnSkill, int *pnLevel, int *pnCharges, int *pnMaxCharges);
BOOL __stdcall ITEMSSetCharges(HUNIT hItem, int nStatId, int nPacked, int nCharges, DWORD dwState, DWORD dwFlags);
int __stdcall ITEMSPackSkill(int nSkill, int nLevel);
int __stdcall ITEMSPackCastSkill(int nSkill, int nLevel, int nChance);

PTINVENTORY __stdcall INVENTORYCreate(void *pPool, DWORD dwUnitId, DWORD dwUnitType, DWORD dwClassId, DWORD dwSkipLocInfo);
void __stdcall INVENTORYDestroy(PTINVENTORY ptInventory);
BOOL __stdcall INVENTORYAddItem(PTINVENTORY ptInventory, HUNIT hItem, DWORD dwCategory);
HUNIT __stdcall INVENTORYRemoveItem(PTINVENTORY ptInventory, HUNIT hItemKey);
BOOL __stdcall INVENTORYTestHasItem(PTINVENTORY ptInventory, HUNIT hItemKey);
BOOL __stdcall INVENTORYFindFreeSpace(PTINVENTORY ptInventory, HUNIT hItem, int nRecord, int *pnX, int *pnY, BYTE bPage);
BOOL __stdcall INVENTORYPlaceItem(PTINVENTORY ptInventory, HUNIT hItem, int nRecord, DWORD dwClient, BYTE bPage, const char *szFile, int nLine);
BOOL __stdcall INVENTORYTestPlaceAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, HUNIT *phItemFound, int *pnCount, BYTE bPage);
BOOL __stdcall INVENTORYTestSwapAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, HUNIT *phItemFound, BYTE bPage, BOOL fNoCube);
BOOL __stdcall INVENTORYPlaceItemAt(PTINVENTORY ptInventory, HUNIT hItem, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage);
void __stdcall INVENTORYRemoveItemAt(DWORD dwUnused1, DWORD dwUnused2, PTINVENTORY ptInventory, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage);
void __stdcall INVENTORYClearGrid(PTINVENTORY ptInventory);
HUNIT __stdcall INVENTORYGetItemAt(PTINVENTORY ptInventory, int nCurrRow, int nCurrCol, int *pnItemX, int *pnItemY, int nRecord, BYTE bPage);
BOOL __stdcall INVENTORYSetLocSlot(PTINVENTORY ptInventory, HUNIT hValue, int nIndex);
void __stdcall INVENTORYClearLocSlot(PTINVENTORY ptInventory, int nIndex);
DWORD __stdcall INVENTORYGetEquipField(DWORD dwPlayer, PTINVENTORY ptInventory, DWORD *pdwOut, DWORD dwSlotSel);
BOOL __stdcall INVENTORYTestEquipCompat(PTINVENTORY hInventory, DWORD dwWeaponClass);
HUNIT __stdcall INVENTORYGetLocSlot(PTINVENTORY ptInventory, int nIndex);
HUNIT __stdcall INVENTORYFindEquippedMatch(PTINVENTORY ptInventory);
HUNIT __stdcall INVENTORYGetBodyLocItem(PTINVENTORY ptInventory, int nLoc);
int __stdcall INVENTORYFindSlotIndex(PTINVENTORY ptInventory, HUNIT hItem);
void __stdcall INVENTORYSetCursorItem(PTINVENTORY ptInventory, DWORD dwValue);
DWORD __stdcall INVENTORYGetCursorItem(PTINVENTORY ptInventory);
HUNIT __stdcall INVENTORYFindGridStack(PTINVENTORY ptInventory, HUNIT hItem, HUNIT hExclude);
HUNIT __stdcall INVENTORYFindEquippedStack(PTINVENTORY ptInventory, HUNIT hItem, HUNIT hExclude);
HUNIT __stdcall INVENTORYFindGridBook(PTINVENTORY ptInventory, HUNIT hItem2, HUNIT hExclude);
BOOL __stdcall INVENTORYPlaceBeltItem(PTINVENTORY ptInventory, HUNIT hItem, int nSlot);
void __stdcall INVENTORYClearBeltSlot(PTINVENTORY ptInventory, int nSlot);
BOOL __stdcall INVENTORYFindBeltSlot(PTINVENTORY ptInventory, HUNIT hItem, int *pnSlot);
BOOL __stdcall INVENTORYAddBeltItem(PTINVENTORY ptInventory, HUNIT hItem);
HUNIT __stdcall INVENTORYGetBeltSlot(PTINVENTORY ptInventory, int nSlot);
BOOL __stdcall INVENTORYGetBeltSlotFor(PTINVENTORY ptInventory, HUNIT hItem, int nSlot, HUNIT *phItem);
BOOL __stdcall INVENTORYFindShieldInHands(PTINVENTORY ptInventory, HUNIT *phItem);
BOOL __stdcall INVENTORYGetWeapon(PTINVENTORY ptInventory, HUNIT *phItem, int *pnLoc, BOOL *pfPrimaryWeapon);
BOOL __stdcall INVENTORYTestTorsoArmorWorn(PTINVENTORY ptInventory);
BOOL __stdcall INVENTORYTestSlotFits(PTINVENTORY ptInventory, DWORD dwItem, int nSlotIndex, DWORD dwRecord);
void * __stdcall INVENTORYGetCategoryListHead(PTINVENTORY ptInventory);
void * __stdcall INVENTORYGetCategoryListHeadAlt(PTINVENTORY ptInventory);
void __stdcall INVENTORYClearCategoryList(PTINVENTORY ptInventory);
void * __stdcall INVENTORYGetDeltaListHead(PTINVENTORY ptInventory);
void __stdcall INVENTORYClearDeltaList(PTINVENTORY ptInventory);
BOOL __stdcall INVENTORYTestHasDeltaKey(PTINVENTORY ptInventory, DWORD dwItemId);
void __stdcall INVENTORYAddDeltaNode(PTINVENTORY ptInventory, HUNIT hItem);
DWORD __stdcall INVENTORYGetCategoryListCount(PTINVENTORY ptInventory);
HUNIT __stdcall INVENTORYFindGridItemByType(PTINVENTORY ptInventory, DWORD dwItemType, HUNIT hExclude);
HUNIT __stdcall INVENTORYFindEquippedByType(PTINVENTORY ptInventory, DWORD dwItemType, HUNIT hExclude);
HUNIT __stdcall INVENTORYFindEquippedByCode(PTINVENTORY ptInventory, DWORD dwCode, HUNIT hExclude);
DWORD __stdcall INVENTORYCountEquippedSetItems(PTINVENTORY ptInventory, DWORD dwSetRow);
void __stdcall INVENTORYOfferAddDelta(PTINVENTORY hInventory, HUNIT hAddItem);
void __stdcall INVENTORYOfferRemoveDelta(PTINVENTORY hInventory, HUNIT hRemoveItem);
int __stdcall INVENTORYTestCanEquipSlot(HUNIT hPlayer, PTINVENTORY ptInventory);
void __stdcall INVENTORYSetOwnerId(PTINVENTORY ptInventory, DWORD dwValue);
DWORD __stdcall INVENTORYGetOwnerId(PTINVENTORY ptInventory);
void __stdcall INVENTORYAppendTrackedNode(PTINVENTORY ptInventory, DWORD dwKey, DWORD dwHire, DWORD dwKind);
BOOL __stdcall INVENTORYRemoveTrackedNode(PTINVENTORY ptInventory, DWORD dwKey, DWORD dwKind);
void * __stdcall INVENTORYGetTrackedListHead(PTINVENTORY ptInventory);
DWORD __stdcall INVENTORYGetTrackedListCount(PTINVENTORY ptInventory);
void __stdcall INVENTORYWriteSaveHeaderItems(HUNIT hUnit, BYTE *pbGfx, BYTE *pbColors);
int __stdcall INVENTORYTestBodyLocPlace(HUNIT hUnit, int nLoc, HUNIT hItem, BOOL fNoFitTest);
void __stdcall INVENTORYSoftReset(PTINVENTORY ptInventory);
int __stdcall INVENTORYCountFreeCells(HUNIT hUnit);
BOOL __stdcall INVENTORYTestTradeSpace(void *pPool, HUNIT hUnit1, HUNIT hUnit2, BOOL *pfFirstFits);
void __stdcall INVENTORYNothing(DWORD dwUnused1, DWORD dwUnused2);

void __stdcall ITEMSDecodeSkillTab(int nValue, int *pePlayer, int *pnTab, int *pnLevel);
int __stdcall ITEMSEncodeSkillTab(int ePlayer, int nTab, int nLevel);
void __stdcall ITEMSModsApply(int eMods, HUNIT hParent, HUNIT hItem, void *pMods, DWORD nType, BOOL fRemove);
int __stdcall ITEMSModsGetStatId(int nOffset);
BOOL __stdcall ITEMSModsTestQualityFits(DWORD dwItem, struct ITEMMODSREC3 *ptRec);
void __stdcall ITEMSRollElixirKind(HUNIT hItem);
void __stdcall ITEMSModsCalcEtherealMods(HUNIT hItem);
BOOL __stdcall ITEMSCalculateRuneItemMods(HUNIT hOwner, HUNIT hItem, DWORD dwArg3);
void __fastcall ITEMSModsApplySetBonuses(HUNIT hOwner, HUNIT hItem, DWORD nUnitState);
void __stdcall ITEMSDecodeBytePair(int nValue, int *pnHigh, int *pnLow);

void __stdcall ITEMSCreateItemData(DWORD dwPool, HUNIT hItem);
void __stdcall ITEMSFreeItemData(DWORD dwPool, HUNIT hItem);
void __stdcall ITEMSSetCategory(HUNIT hItem, BYTE bCategory);
struct D2SEED * __stdcall ITEMSGetItemSeed(HUNIT hItem);
void __stdcall ITEMSAdvanceItemSeed(HUNIT hItem);
DWORD __stdcall ITEMSGetItemSeedValue(HUNIT hItem);
void __stdcall ITEMSSetItemSeedValue(HUNIT hItem, DWORD dwSeedValue);
void __stdcall ITEMSDataSetModType(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSDataGetAutoAffix(HUNIT hItem);
void __stdcall ITEMSDataSetAutoAffix(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSDataGetMagicPrefixAt(HUNIT hItem, int nIndex);
void __stdcall ITEMSDataSetMagicPrefixAt(HUNIT hItem, DWORD dwValue, int nIndex);
DWORD __stdcall ITEMSDataGetMagicSuffixAt(HUNIT hItem, int nIndex);
void __stdcall ITEMSDataSetMagicSuffixAt(HUNIT hItem, DWORD dwValue, int nIndex);
DWORD __stdcall ITEMSDataGetRarePrefix(HUNIT hItem);
void __stdcall ITEMSDataSetRarePrefix(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSDataGetRareSuffix(HUNIT hItem);
void __stdcall ITEMSDataSetRareSuffix(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSDataTestFlagsDebug(HUNIT hItem, DWORD dwMask, int nLine, const char *pszFile);
void __stdcall ITEMSDataSetFlags(HUNIT hItem, DWORD dwMask, DWORD fSet);
DWORD __stdcall ITEMSDataGetFlags(HUNIT hItem);
DWORD __stdcall ITEMSDataTestCmdFlags(HUNIT hItem, DWORD dwMask);
void __stdcall ITEMSDataSetCmdFlags(HUNIT hItem, DWORD dwMask, DWORD fSet);
DWORD __stdcall ITEMSDataGetCmdFlags(HUNIT hItem);
DWORD __stdcall ITEMSGetLevelId(HUNIT hItem);
void __stdcall ITEMSSetLevelId(HUNIT hItem, DWORD nLevelId);
void __stdcall ITEMSDataSetPage(HUNIT hItem, BYTE bValue);
BYTE __stdcall ITEMSDataGetSwapPage(HUNIT hItem);
void __stdcall ITEMSDataSetSwapPage(HUNIT hItem, BYTE bValue);
char * __stdcall ITEMSGetNameBuffer(HUNIT hItem);
void __stdcall ITEMSSetNameBuffer(HUNIT hItem, const char *pszSrc);
BYTE __stdcall ITEMSDataGetEarLevel(HUNIT hItem);
void __stdcall ITEMSDataSetEarLevel(HUNIT hItem, BYTE bValue);
BYTE __stdcall ITEMSDataGetGfxIndex(HUNIT hItem);
void __stdcall ITEMSDataSetGfxIndex(HUNIT hItem, BYTE bValue);
BOOL __stdcall ITEMSTypeIsA(int eType, int nType);
void __stdcall ITEMSDataSetUniqueOrSetRow(HUNIT hItem, DWORD dwValue);
void __stdcall ITEMSDataSetOwnerId(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSDataGetOwnerId(HUNIT hItem);
DWORD __stdcall ITEMSTestHasBodyLoc(HUNIT hItem);
BOOL __stdcall ITEMSIsClassSpecific(HUNIT hItem);
int __stdcall ITEMSGetClassSpecific(HUNIT hItem);
BOOL __stdcall ITEMSTestSellable(HUNIT hItem);
BOOL __stdcall ITEMSTestUbercodeUnset(HUNIT hItem);
DWORD __stdcall ITEMSGetNormalCode(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeWClass(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeTwoHandedWClass(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeCode(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeAlternateGfxOrCode(HUNIT hItem);
void __stdcall ITEMSGetTypeBodyLocs(HUNIT hItem, BYTE *pbBodyLoc1, BYTE *pbBodyLoc2);
DWORD __stdcall ITEMSGetTypeNoCheck(DWORD dwItemClassIndex);
BYTE __stdcall ITEMSGetTypeLevel(HUNIT hItem);
DWORD __stdcall ITEMSMaskFlags(DWORD dwFlagsA, DWORD dwFlagsB);
void __stdcall ITEMSSetOrClearFlags(DWORD *pdwFlags, DWORD dwMask, DWORD fSet);
int __stdcall ITEMSGetRequiredLevel(HUNIT hItem, HUNIT hUnit);
DWORD __stdcall ITEMSGetTypeThrowable(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeMissileType(HUNIT hUnit);
BYTE __stdcall ITEMSGetTypeRangeAdder(HUNIT hUnit);
DWORD __stdcall ITEMSGetTypeThrowableNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSTestTypeWClassEqualNoCheck(DWORD dwItemClassIndex, DWORD dwValue);
DWORD __stdcall ITEMSTestTypeWClassEqual(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSGetTypeTwoHandedNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeStackable(HUNIT hItem);
DWORD __stdcall ITEMSTestAutobeltOrFits(PTINVENTORY ptInventory, HUNIT hItem);
DWORD __stdcall ITEMSGetTypeUseable(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeUnique(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeQuest(HUNIT hItem);
BOOL __stdcall ITEMSTestTypeSellableNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetPrice(HUNIT hItem, int nDifficulty, DWORD dwQuestArg, int nVendor, int nMode, int nPlayerLevel);
DWORD __stdcall ITEMSCountUnidentified(HUNIT hUnit);
DWORD __stdcall ITEMSTestRepairable(HUNIT hItem);
int __stdcall ITEMSGetShootsByIndex(int eType);
int __stdcall ITEMSGetShoots(HUNIT hItem);
int __stdcall ITEMSGetQuiverByIndex(int eType);
int __stdcall ITEMSGetQuiver(HUNIT hItem);
BOOL __stdcall ITEMSAutoStacksByIndex(int eType);
BOOL __stdcall ITEMSAutoStacks(HUNIT hItem);
BOOL __stdcall ITEMSIsReload(HUNIT hItem);
BOOL __stdcall ITEMSIsReEquip(HUNIT hItem);
BYTE __stdcall ITEMSGetStorePage(HUNIT hItem);
BYTE __stdcall ITEMSGetVarInvGfx(HUNIT hItem);
const char * __stdcall ITEMSGetVarInvGfxFile(HUNIT hItem, int nVariant);
BOOL __stdcall ITEMSIsNormalOnly(HUNIT hItem);
BOOL __stdcall ITEMSIsMagicOnly(HUNIT hItem);
BOOL __stdcall ITEMSIsTypeNormal(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeMaxStackNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeMaxStack(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeMinStackNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeMinStack(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeSpawnStackNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeSpawnStack(HUNIT hItem);
DWORD __stdcall ITEMSTestTypeBitfieldFourthBit(HUNIT hItem);
DWORD __stdcall ITEMSTestTypeBitfieldThirdBit(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSTestTypeBitfieldSecondBit(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSTestTypeBitfieldFirstBit(DWORD dwItemClassIndex);
int __stdcall ITEMSGetSpellIcon(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeDurWarning(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeQntWarning(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeStrBonus(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeDexBonus(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeHasInvNoCheck(DWORD dwItemClassIndex);
DWORD __stdcall ITEMSGetTypeHasInv(HUNIT hItem);
BOOL __stdcall ITEMSTestTypeHasDurability(HUNIT hItem);
int __stdcall ITEMSGetStaffMods(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeGemSocketsNoCheck(DWORD dwItemClassIndex);
BYTE __stdcall ITEMSGetTypeGemSockets(HUNIT hItem);
BYTE __stdcall ITEMSCurGemSockets(HUNIT hItem);
void __stdcall ITEMSAddGemSockets(HUNIT hItem, int nSockets);
void __stdcall ITEMSSetGemSockets(HUNIT hItem, int nSockets);
int __stdcall ITEMSGemApplyTypeByIndex(DWORD nIndex);
int __stdcall ITEMSGemApplyType(HUNIT hItem);
BOOL __stdcall ITEMSIsGem(HUNIT hItem);
DWORD __stdcall ITEMSGetRuneWord(HUNIT hItem);
WORD __stdcall ITEMSGetWClassIndex(HUNIT hItem);
BOOL __stdcall ITEMSTestTypeTransmogrifyNoCheck(DWORD dwItemClassIndex);
BOOL __stdcall ITEMSTestTypeTransmogrify(HUNIT hItem);
BOOL __stdcall ITEMSTestModTypeMagicOrAbove(HUNIT hItem);
BYTE __stdcall ITEMSGetTypeHitClass(HUNIT hItem);
BYTE * __stdcall ITEMSGetColorTransform(HUNIT hUnit, HUNIT hItem, BYTE *pbTransform, BOOL fInventory);
BOOL __stdcall ITEMSTestModifiable(HUNIT hItem);
BOOL __stdcall ITEMSTestSocketable(HUNIT hItem);
BOOL __stdcall ITEMSTestNameable(HUNIT hItem);
BOOL __stdcall ITEMSTestCanStack(HUNIT hItem1, HUNIT hItem2);
BOOL __stdcall ITEMSValidateQuantity(HUNIT hUnit);
BOOL __stdcall ITEMSTestSetComplete(HUNIT hUnit, HUNIT hItem);
DWORD __stdcall ITEMSGetSetCompletionRecord(HUNIT hOwner, HUNIT hItem, DWORD fWithItem);
int __stdcall ITEMSGetIndexInSet(HUNIT hItem);
BOOL __stdcall ITEMSTestCharmActive(HUNIT hItem, HUNIT hUnit);
DWORD __stdcall ITEMSScaleValueByPlayerClass(HUNIT hUnit, DWORD dwValue);
DWORD __stdcall ITEMSScaleValueByPlayerClassAlt(HUNIT hUnit, DWORD dwValue);
BYTE __stdcall ITEMSDataGetPreviousPage(HUNIT hItem);
void __stdcall ITEMSDataSetPreviousPage(HUNIT hItem, BYTE bValue);
DWORD __stdcall ITEMSGetAllRepairCosts(void *pGame, HUNIT hUnit, int nVendor, int nDifficulty, DWORD dwQuestArg, void (__fastcall *pfnRepair)(void *pGame, HUNIT hItem, HUNIT hUnit));
int __stdcall ITEMSGetAttackFrames(HUNIT hControlUnit, HUNIT hItem);
BOOL __stdcall ITEMSTestHasCharges(HUNIT hItem, BOOL *pfFull);
DWORD __stdcall ITEMSTestEthereal(HUNIT hItem);
int __stdcall ITEMSPackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, BOOL fSocketed, BOOL fBrief);
int __stdcall ITEMSUnpackItem(HUNIT hItem, BYTE *pbBuffer, int nSize, BOOL fSave, int *pnSocketed, DWORD dwVersion);
BOOL __stdcall ITEMSUnpackBrief(BYTE *pbBuffer, int nSize, BOOL fSave, struct ITEMBRIEF *ptBrief);
void __stdcall ITEMSDataGetRealmData(HUNIT hItem, DWORD *pdwLow, DWORD *pdwHigh);
void __stdcall ITEMSDataSetRealmData(HUNIT hItem, DWORD dwLow, DWORD dwHigh);
int __fastcall ITEMSGetLastSkillStat(HUNIT hItem, int *pnFreeStat);
int __fastcall ITEMSFindSkillStat(HUNIT hItem, int nSkill);
int __fastcall ITEMSGetLastSkillTabStat(HUNIT hItem, int *pnFreeStat);
int __fastcall ITEMSGetLastAttackSkillStat(HUNIT hItem, int *pnFreeStat);
int __fastcall ITEMSGetLastHitSkillStat(HUNIT hItem, int *pnFreeStat);
int __fastcall ITEMSGetLastGetHitSkillStat(HUNIT hItem, int *pnFreeStat);
int __fastcall ITEMSGetLastChargedSkillStat(HUNIT hItem, int *pnFreeStat);

BOOL __stdcall ITEMSUpdateSet(HUNIT hUnit, HUNIT hItem, int nMode, BOOL fForceLists);

void __cdecl LoggingWriteGameRecord(int nGame, int nFrame, int nClient, int nType, int nSize, const char *pszFormat, ...);
void __fastcall LoggingToggle(DWORD fEnable);
void __fastcall LoggingSetMode(DWORD dwMode);
DWORD __fastcall LoggingCloseNamed(void);

void __fastcall ProfZoneAccumulate(int nZoneIndex, unsigned __int64 qwStart);
void __fastcall ProfDump(void);
void __fastcall ProfDumpAndReset(void);

DWORD __stdcall MonsterRegionGetMissileField(HUNIT ptUnit, int nPosition);
BYTE __stdcall MonsterUnitGetBestSlotRank(HUNIT ptUnit);
BYTE __stdcall MonsterRegionLookupTableA(BYTE bIndex);
BYTE __stdcall MonsterRegionLookupTableB(BYTE bIndex);
BYTE __stdcall MonsterRegionLookupTableC(BYTE bIndex);
void __stdcall MonsterRegionGetOffsetPair(BYTE bIndex, int *pnOffsetA, int *pnOffsetB);
DWORD __stdcall MonsterUnitGetTypeLocalIndex(HUNIT ptUnit);
BOOL __stdcall MonsterRegionUnitIsUndead(HUNIT ptUnit);
DWORD __stdcall MonsterRegionUnitIsBoss(DWORD dwOverride, HUNIT ptUnit);
void __stdcall MonsterGetSpecialPosition(HUNIT hUnit, int *pnClass, int *pnX, int *pnY, int *pnMode, int nClassOffset, PFNSPAWNCLASS pfnSpawnClass);
void __stdcall MonsterUnitApplyChartEffects(HUNIT ptUnit, int nLevel);
int __stdcall MonsterResolvePopulationIndex(DWORD dwAreaRef, int nClass);
BOOL __stdcall MonsterUnitTestFieldC(HUNIT ptUnit);
BOOL __stdcall MonsterUnitTestBoss(HUNIT ptUnit);
void __stdcall MonsterGetTypeDirection(HUNIT hMonster, int *pnX, int *pnY);
int __stdcall MonsterGetHirelingKind(HUNIT hUnit);
void __stdcall MonsterApplyDifficulty(HUNIT hMonster, BOOL fExpansion, BYTE bDifficulty);

void __stdcall MonsterKillsLogSetFlags(DWORD dwPlayer, int eType);
void __stdcall MonsterKillsLogIncrement(DWORD dwPlayer, int eType);
DWORD __stdcall MonsterKillsLogGetCount(DWORD dwPlayer, int eType);
BOOL __stdcall MonsterKillsLogTestFlags(DWORD dwPlayer, int eType);
void __stdcall MonsterKillsLogClearRecord(DWORD dwPlayer);
BOOL __fastcall MonsterKillsLogRollRecord(DWORD dwSeed, struct MONKILLSRECORD *ptRecord, BYTE bDifficulty);
BOOL __fastcall MonsterKillsLogRollHireling(HUNIT hPlayer, DWORD dwSeed, int nAct, int nDifficulty, struct HIREOFFER *ptOffer);
DWORD __stdcall MonsterKillsLogCalcReviveCost(HUNIT hUnit);
int __stdcall MonsterKillsLogCalcExperience(int nLevel, int nFactor);
WCHAR * __fastcall MonsterKillsLogGetString(int nIndex);
int __fastcall MonsterKillsLogClassify(DWORD dwClassId, WORD wNameString);

DWORD __stdcall MonsterRandGetComponentTableByte(PTUNIT ptUnit, DWORD nComponent);
DWORD __stdcall MonsterRandGetComponentCode(PTUNIT hUnit, DWORD nComponent, DWORD nVariation);
DWORD __stdcall MonsterRandGetClassComponentCode(DWORD nClass, DWORD nComponent, DWORD nVariation);
void __stdcall MonsterRandRollVariations(struct D2SEED *hRand, PTMONPOPSLOT ptMonsterNode, DWORD nMax);

void __fastcall MonsterRegionCreatePopulation(void *pPool, PTMONPOPRECORD *ppArray, void *pRandom, DWORD dwParam2, BYTE bDifficulty);
void __fastcall MonsterRegionFreeLevelPopulation(void *pPool, PTMONPOPRECORD *ppArray);
DWORD __fastcall MonsterRegionArrayGetDword(DWORD *padwArray, DWORD dwIndex);
PTMONPOPSLOT __fastcall MonsterRegionFindOrAddSlot(PTMONPOPRECORD *ppArray, DWORD dwEdxParam, BYTE *pRecord);

void __fastcall PathNothingFourth(void);
void __stdcall PathGetWaypointSquare(HUNIT hUnit, int *pnX, int *pnY);
DWORD __stdcall PathCompute(PTPATH ptPath, HUNIT hUnit, BOOL fMayEnterTown);
void __stdcall PathReplaceCollisionMask(HUNIT hUnit, BOOL fForce);
void __stdcall PathRestoreCollisionMask(HUNIT hUnit, BOOL fSkip);
void __stdcall PathSetCollisionTracking(PTPATH ptPath, BOOL fSet);
void __stdcall PathSetVelocity(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetVelocity(PTPATH ptPath);
void __stdcall PathSetMaxVelocity(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetMaxVelocity(PTPATH ptPath);
void __stdcall PathSetAccel(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetAccel(PTPATH ptPath);
void __stdcall PathCreate(void *pPool, DWORD dwRoom, DWORD dwX, DWORD dwY, HUNIT hUnit, BOOL fFlag);
void __stdcall PathClearSteps(PTPATH ptPath);
DWORD __stdcall PathGetStepCount(PTPATH ptPath);
DWORD __stdcall PathGetStepIndex(PTPATH ptPath);
void __stdcall PathFreePool(void *pPool, void *p);
DWORD __stdcall PathGetSteps(PTPATH ptPath, DWORD **ppSteps);
BYTE __stdcall PathGetFacing(PTPATH ptPath);
BYTE __stdcall PathGetTargetFacing(PTPATH ptPath);
void __stdcall PathSetFacingSmoothed(PTPATH ptPath, BYTE bDir);
void __stdcall PathSetFacingImmediate(PTPATH ptPath, BYTE bDir);
DWORD __stdcall PathGetGameX(PTPATH hPath);
DWORD __stdcall PathGetGameY(PTPATH hPath);
DWORD __stdcall PathGetScreenX(PTPATH ptPath);
DWORD __stdcall PathGetRoom(PTPATH ptPath);
void __stdcall PathSetRoom(PTPATH ptPath, DWORD hRoom);
DWORD __stdcall PathGetPrevRoom(PTPATH ptPath);
void __stdcall PathClearPrevRoom(PTPATH ptPath);
void __stdcall PathSetTargetCoord(PTPATH ptPath, int nX, int nY);
void __stdcall PathGetTargetSnapshot(PTPATH ptPath, DWORD *pdwTargetType, DWORD *pdwTargetId);
DWORD __stdcall PathTestLeftRoom(PTPATH ptPath);
void __stdcall PathSetLeftRoom(PTPATH ptPath, BOOL fSet);
DWORD __stdcall PathTestCollisionTracking(PTPATH ptPath);
DWORD __stdcall PathGetTargetX(PTPATH ptPath);
DWORD __stdcall PathGetTargetY(PTPATH ptPath);
DWORD __stdcall PathGetStepX(PTPATH ptPath);
DWORD __stdcall PathGetStepY(PTPATH ptPath);
void __stdcall PathSetTarget(PTPATH ptPath, HUNIT hTarget);
DWORD __stdcall PathGetTarget(PTPATH ptPath);
DWORD __stdcall PathGetCollisionMask(PTPATH ptPath);
void __stdcall PathSetCollisionMask(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetCollisionTestMask(PTPATH ptPath);
void __stdcall PathSetCollisionTestMask(PTPATH ptPath, DWORD dwValue);
void __stdcall PathSetType(PTPATH ptPath, DWORD eType);
void __stdcall PathRestoreType(PTPATH ptPath);
DWORD __stdcall PathGetType(PTPATH ptPath);
void __stdcall PathSetDistMax(PTPATH ptPath, BYTE bDist);
BYTE __stdcall PathGetDistMax(PTPATH ptPath);
void __stdcall PathSetSquareCountdown(PTPATH ptPath, BYTE bValue);
BYTE __stdcall PathGetSquareCountdown(PTPATH ptPath);
void __stdcall PathSetSearchReach(PTPATH ptPath, BYTE bValue);
void __stdcall PathStepFacing(PTPATH ptPath);
DWORD __stdcall PathGetRawX(PTPATH hPath);
DWORD __stdcall PathGetRawY(PTPATH hPath);
void __stdcall PathSetRawX(PTPATH ptPath, DWORD dwValue);
void __stdcall PathSetRawY(PTPATH ptPath, DWORD dwValue);
DWORD __stdcall PathGetSavedSteps(PTPATH ptPath, struct TARGETCOORD **ppSteps2);
DWORD __stdcall PathGetSavedStepX(PTPATH ptPath);
DWORD __stdcall PathGetSavedStepY(PTPATH ptPath);
WORD __stdcall PathGetLineOfSight(PTPATH ptPath);
WORD __stdcall PathGetCachedCollision(PTPATH ptPath);
void __stdcall PathSetFacingFree(PTPATH ptPath, BOOL fFree);
void __stdcall PathClearKeptTarget(PTPATH ptPath);
void __stdcall PathSetStopDistance(PTPATH ptPath, BYTE bValue);
BYTE __stdcall PathGetStopDistance(PTPATH ptPath);
void __stdcall PathSetTargetOffset(PTPATH ptPath, BYTE bValue67, BYTE bValue68);
void __stdcall PathSetMoving(PTPATH ptPath, BOOL fSet);
DWORD __stdcall PathTestMoving(PTPATH ptPath);
DWORD __stdcall PathGetCollisionPatternByUnit(HUNIT hUnit);
void __stdcall PathSetCollisionPatternByUnit(HUNIT hUnit, DWORD dwValue);
void __stdcall PathUnitSetPeriodicRecalc(HUNIT hUnit, BOOL fSet);
void __stdcall PathUnitPeriodicRecalc(HUNIT hUnit);
void __stdcall PathResetCollisionPattern(HUNIT hUnit);
void __stdcall PathTurnToSquare(PTPATH ptPath, DWORD nX, DWORD nY, BOOL fImmediate);
void __stdcall PathSetRecalcBudget(PTPATH ptPath, int nDist);
DWORD __stdcall PathGetRecalcBudget(PTPATH ptPath);
void __stdcall PathAddRecalcBudget(PTPATH ptPath, int nDelta);
int __stdcall PathDistanceSquared(int nX1, int nY1, int nX2, int nY2);
void __stdcall PathFreeIfSet(HUNIT hUnit);
void __stdcall PathSetCollisionByType(HUNIT hUnit);
BOOL __stdcall PathClearCollisionByType(HUNIT hUnit, BOOL fFlag);
DWORD __stdcall PathGetEndX(PTPATH ptPath);
DWORD __stdcall PathGetEndY(PTPATH ptPath);
void __stdcall PathClearIfExists(HUNIT hUnit);
BOOL __stdcall PathTestHasMoreSteps(HUNIT hUnit);
void __fastcall PathNothingFirst(void);
DWORD __stdcall PathNothingZero(DWORD dwUnused1, DWORD dwUnused2);
DWORD __stdcall PathGetScreenY(PTPATH ptPath);
void __fastcall PathNothingThird(void);
void __fastcall PathSetScreenX(PTPATH ptPath, DWORD dwValue);
void __fastcall PathSetScreenY(PTPATH ptPath, DWORD dwValue);

int __stdcall StepGetSquareDirection(DWORD nX1, DWORD nY1, DWORD nX2, DWORD nY2);
BOOL __stdcall StepUnitWalk(HUNIT hUnit, int nSpeed);
BOOL __stdcall StepUnitTestAtTarget(HUNIT ptUnit);
BOOL __stdcall StepTeleportUnit(PTPATH ptPath, DWORD dwUnused, GAMEROOM *hRoomDest, DWORD nX, DWORD nY);
BOOL __stdcall StepTeleportUnitForceRecalc(PTPATH ptPath, DWORD dwUnused, GAMEROOM *hRoomDest, DWORD nX, DWORD nY);
BOOL __stdcall StepPlaceUnit(PTPATH ptPath, DWORD dwUnused, GAMEROOM *hRoomDest, DWORD nX, DWORD nY);
BOOL __stdcall StepMoveUnit(PTPATH ptPath, HUNIT hUnit, GAMEROOM *hRoomDest, DWORD nX, DWORD nY);
void __stdcall StepSnapToSquare(PTPATH ptPath);
DWORD __stdcall StepTestSquareCrossed(PTPATH ptPath);
void __stdcall StepRideHorse(HUNIT hRiderUnit, HUNIT hHorseUnit);
DWORD __stdcall StepUnitRecalcPath(HUNIT ptUnit, DWORD dwHasTarget);
BOOL __stdcall StepTestGridBit(void **phGrid, DWORD nRow, DWORD nCol);
void __fastcall StepCalcSquareVector(struct TARGETCOORD tFrom, struct TARGETCOORD tTo, int *pnVector, int *pnDir);

void __stdcall QuestRecordSetBit(PTQUESTBITARRAY ptArray, DWORD nWord, DWORD nBit);
void __stdcall QuestRecordClearBit(PTQUESTBITARRAY ptArray, DWORD nWord, DWORD nBit);
void __stdcall QuestRecordClearMidBits(PTQUESTBITARRAY ptArray, DWORD nWord);
PTQUESTBITARRAY __stdcall QuestRecordNew(void *pPool);
void __stdcall QuestRecordFree(void *pPool, PTQUESTBITARRAY ptArray);
void __stdcall QuestRecordCopyAndSweep(PTQUESTBITARRAY ptArray, void *pSrc, WORD wBufSize, DWORD fSweep);
void __stdcall QuestRecordCopyOut(PTQUESTBITARRAY ptArray, void *pDst, WORD wBufSize, DWORD dwUnused);

DWORD __fastcall RandomNothingZero(void);
void __stdcall GuildNothing(DWORD dwUnused1);
void __fastcall SeedNothing(void);
void __fastcall SeedInit(D2SEED *ptSeed);
void __fastcall SeedSet(D2SEED *ptSeed, DWORD dwSeed);
DWORD __fastcall SeedGetLow(D2SEED *ptSeed);
DWORD __fastcall SeedGetHigh(D2SEED *ptSeed);
DWORD __fastcall SeedNext(D2SEED *ptSeed);
DWORD __fastcall SeedRand(D2SEED *ptSeed, DWORD nMax);
int __fastcall SeedBetween(D2SEED *ptSeed, int nLowBound, int nHighBound);
DWORD __fastcall SeedInvent(DWORD nSalt);
void __fastcall SeedSetState(D2SEED *ptSeed, DWORD dwLow, DWORD dwHigh);
void __fastcall SeedGetState(D2SEED *ptSeed, DWORD *pdwLow, DWORD *pdwHigh);

DWORD __stdcall SkillsLookupKeyAFromKeyB(DWORD dwKeyB);
DWORD __stdcall SkillsLookupKeyBFromKeyA(DWORD dwKeyA);
void __stdcall SkillsUpdatePassive(HUNIT hUnit, DWORD nSkillId);
void __stdcall SkillsRefreshPassives(HUNIT hUnit);
DWORD __stdcall SkillsGetNodeModeIfAny(DWORD dwUnit, PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeShiver(HSKILL hSkill);
DWORD __stdcall SkillsGetNodeRange(HSKILL hSkill);
PTSKILLHEAD __stdcall SkillsAllocNode(void *pPool);
void __stdcall SkillsRebuildCaches(HUNIT hUnit);
PTSKILL __stdcall SkillsNodeGetNext(PTSKILL ptSkill);
PTSKILL __stdcall SkillsHeadGetFirst(PTSKILLHEAD ptInfo);
PTSKILL __fastcall SkillsFindByKey(HUNIT hUnit, DWORD dwKey, int nItemId);
PTSKILL __fastcall SkillsFindByKeyAnyItem(HUNIT hUnit, DWORD dwKey);
void __stdcall SkillsDecrementSkill(HUNIT hUnit, DWORD nSkillId);
PTSKILL __stdcall SkillsAddSkill(HUNIT hUnit, DWORD nSkillId);
void __stdcall SkillsSetSkillLevel(HUNIT hUnit, DWORD nSkillId, int nLevel, BOOL fRemove);
void __stdcall SkillsUpdateItemSkills(HUNIT hUnit, HUNIT hItem, BOOL fRemove);
BOOL __stdcall SkillsGetNodeItemData(HSKILL hSkill, int *pnItemId, DWORD *pnSkillId, DWORD *pnLevel, int *pnCharges);
BOOL __stdcall SkillsSetNodeCharges(HSKILL hSkill, int nCharges);
int __stdcall SkillsGetNodeItemId(HSKILL hSkill);
PTSKILL __stdcall SkillsExchangeSelected(HUNIT hUnit, PTSKILL ptNewSelected);
PTSKILL __stdcall SkillsGetSelectedUnsafe(HUNIT hUnit);
void __stdcall SkillsFreeList(HUNIT hUnit);
void __stdcall SkillsCacheLeftSkill(HUNIT hUnit, DWORD nSkillId, int nItemId);
void __stdcall SkillsCacheRightSkill(HUNIT hUnit, DWORD nSkillId, int nItemId);
int __stdcall SkillsTestUsable(HUNIT hUnit, PTSKILL ptSkill);
DWORD __fastcall SkillsGetNodeSlot(HUNIT hUnit, PTSKILL ptSkill);
DWORD __fastcall SkillsGetNodeTypeRecord(PTSKILL ptSkill);
DWORD __stdcall SkillsGetComboFlags(HUNIT hUnit);
DWORD __stdcall SkillsCalcNodeLevel(HUNIT hUnit, HSKILL hSkill, DWORD fCombine);
DWORD __stdcall SkillsGetNodeScratchA(PTSKILL ptSkill);
void __stdcall SkillsSetNodeScratchA(PTSKILL ptSkill, DWORD dwValue);
DWORD __stdcall SkillsGetNodeScratchB(PTSKILL ptSkill);
void __stdcall SkillsSetNodeScratchB(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsSetNodeMode(PTSKILL ptSkill, DWORD dwValue);
DWORD __stdcall SkillsGetNodeMode(PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeScratchC(PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeScratchD(PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeScratchE(PTSKILL ptSkill);
DWORD __stdcall SkillsGetNodeScratchF(PTSKILL ptSkill);
void __stdcall SkillsSetNodeScratchC(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsSetNodeScratchD(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsSetNodeScratchE(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsSetNodeScratchF(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsSetNodeFlags(PTSKILL ptSkill, DWORD dwValue);
DWORD __stdcall SkillsGetNodeFlags(HSKILL hSkill);
DWORD __stdcall SkillsGetTypeReqLevel(DWORD nSkillId);
DWORD __stdcall SkillsCalcReqLevel(HUNIT hUnit, DWORD nSkillId);
BOOL __stdcall SkillsTestPrerequisites(HUNIT hUnit, PTSKILLTYPEINFO ptType, DWORD nSkillId);
BOOL __stdcall SkillsTestStatRequirements(HUNIT hUnit, PTSKILLTYPEINFO ptType, DWORD nSkillId);
DWORD __stdcall SkillsGetTypeParamOne(DWORD nSkillId);
DWORD __stdcall SkillsGetTypeParamTwo(DWORD nSkillId);
DWORD __stdcall SkillsGetTypeParamThree(DWORD nSkillId);
DWORD __stdcall SkillsGetTypeParamFour(DWORD nSkillId);
DWORD __stdcall SkillsGetTypeParamFive(DWORD nSkillId);
DWORD __stdcall SkillsGetTypeParamSix(DWORD nSkillId);
int __stdcall SkillsCalcParamOneByLevel(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcParamThreeByLevel(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcParamFiveByLevel(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcToHitByLevel(DWORD nSkillId, int nLevel);
DWORD __stdcall SkillsSumNodeBonus(HUNIT hUnit, DWORD dwKey);
int __stdcall SkillsCalcManaCost(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcValueA(DWORD nSkillId, HUNIT hUnit, int nLevel);
int __stdcall SkillsCalcValueB(DWORD nSkillId, HUNIT hUnit, int nLevel);
int __stdcall SkillsCalcEMinByLevel(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcEMaxByLevel(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcELenByLevel(DWORD nSkillId, int nLevel);
DWORD __stdcall SkillsGetTypeHitShift(DWORD nSkillId);
int __stdcall SkillsGetTypeCharClass(DWORD nSkillId);
DWORD __stdcall SkillsNothingZero(DWORD dwUnused);
BOOL __stdcall SkillsGetPlayerClass(DWORD nSkillId, int *pnPlayerClass);
DWORD __stdcall SkillsGetNodeCount(PTSKILL ptSkill);
void __stdcall SkillsSetNodeCount(PTSKILL ptSkill, DWORD dwValue);
void __stdcall SkillsClearFlagIfMatched(HUNIT hUnit, DWORD *pdwFlag, DWORD *pdwOut, DWORD *pdwIndex);
DWORD __stdcall SkillsGetModeOfPlayerMode(DWORD dwMode);
void __stdcall SkillsUpdateNodeSeed(HUNIT hUnit, DWORD dwMode, DWORD dwKey);
DWORD __stdcall SkillsGetNodeRangeForUnit(HUNIT hUnit, HSKILL hSkill);
BOOL __stdcall SkillsUnitTestGuardF(HUNIT hUnit, DWORD dwGate);
BOOL __stdcall SkillsUnitTestGuardD(HUNIT hUnit);
BOOL __stdcall SkillsUnitTestGuardA(HUNIT hUnit);
BOOL __stdcall SkillsUnitTestGuardE(HUNIT hUnit);
BOOL __stdcall SkillsUnitTestGuardB(HUNIT hUnit);
BOOL __stdcall SkillsUnitTestGuardC(HUNIT hUnit);
int __stdcall SkillsGetItemSkillValueAny(HUNIT hUnit, int nBonus, HUNIT hItem, int *pnOut, HSKILL hSkill, DWORD dwToHitColumn);
int __stdcall SkillsGetItemSkillValue(HUNIT hUnit, int nBonus, HUNIT hItem, int *pnLevel, HSKILL hSkill, DWORD dwToHitColumn);
BOOL __stdcall SkillsAddFieldA(DWORD dwUnitX, DWORD dwUnitY, DWORD dwTargetX, DWORD dwTargetY, DWORD dwRoom, DWORD dwPattern);
BOOL __stdcall SkillsAddFieldB(DWORD dwUnitX, DWORD dwUnitY, DWORD dwTarget, DWORD dwPattern);
int __stdcall SkillsCalcManaPoints(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcCountPercent(int nCount);
DWORD __stdcall SkillsGetBonusByKey(HUNIT hUnit, DWORD dwKey);
void __stdcall SkillsSetSkillBonus(HUNIT hUnit, DWORD nSkillId, int nBonus);
void __stdcall SkillsAdjustBonusByKey(HUNIT hUnit, DWORD dwKey, int nDelta);
int __stdcall SkillsGetDifficultyTableEntry(int nLevel, DWORD dwKey, int nToHitColumn);
int __stdcall SkillsCalcCurveValue(int nLevel, int nMin, int nMax);
int __stdcall SkillsCalcCurveParamOne(int nLevel, DWORD nSkillId);
int __stdcall SkillsCalcCurveParamThree(int nLevel, DWORD nSkillId);
int __stdcall SkillsCalcCurveParamFive(int nLevel, DWORD nSkillId);
BOOL __stdcall SkillsGetFieldPastTarget(HUNIT hUnit, HUNIT hTarget, int *pnX, int *pnY);
BOOL __stdcall SkillsAddListRange(HUNIT hUnit, int *pnMin, int *pnMax, BOOL fThird);
DWORD __stdcall SkillsGetRangedAttackCost(HUNIT hUnit);
BOOL __stdcall SkillsTestIdFlag(DWORD nSkillId);
int __stdcall SkillsGetFirstByClass(int eClass);
int __stdcall SkillsGetCountByClass(int eClass);
int __stdcall SkillsAdjustAttackRateToForm(HUNIT hPlayer);
int __stdcall SkillsCalcLevDamage(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcELevDamage(DWORD nSkillId, int nLevel);
int __stdcall SkillsGetELevLen(DWORD nSkillId, int nLevel);
int __stdcall SkillsCalcStateDamage(HUNIT hUnit);
int __stdcall SkillsCalcMaulValue(int nValue);
int __stdcall SkillsGetMaulBase(DWORD dwUnused);
int __stdcall SkillsGetClawMasteryValue(int nLevel, BOOL fDamage);
void __stdcall SkillsEndBearForm(HUNIT hUnit);
void __stdcall SkillsEndWolfForm(HUNIT hUnit);
int __stdcall SkillsGetFormLength(HUNIT hUnit);
void __stdcall SkillsSetBearForm(HUNIT hUnit, PTSTATLIST ptList, int nLevel);
void __stdcall SkillsSetWolfForm(HUNIT hUnit, PTSTATLIST ptList, int nLevel);
int __stdcall SkillsGetFormLifePercent(HUNIT hUnit);
void __stdcall SkillsSetLifeState(HUNIT hUnit, PTSTATLIST ptList, int nPercent);
void __stdcall SkillsEndLifeState(HUNIT hUnit);
int __fastcall SkillsCalcLevelBonus(int nLevel, int nLev1, int nLev2, int nLev3);

DWORD __stdcall StatsGetState(HUNIT hUnit, DWORD dwShift);
void __stdcall StatsUnitSetActiveStateValue(HUNIT hUnit, int nShift, BOOL fSet);
DWORD __stdcall StatsUnitTestActiveStateBit(HUNIT hUnit, int nShift);
BOOL __stdcall StatsUnitTestAnyActiveState(HUNIT hUnit);
void __stdcall StatsUnitClearActiveStates(HUNIT hUnit);
DWORD * __stdcall StatsUnitGetChangedFlags(HUNIT hUnit);
void __stdcall StatsUnitCommitPendingFlags(HUNIT hUnit, DWORD dwBoss);
DWORD * __stdcall StatsUnitGetPendingFlags(HUNIT hUnit);
DWORD __fastcall StatsGetFive(void);
BOOL __stdcall StatsTestStateInOverlayGroup(int nShift);
BOOL __stdcall StatsTestStateSharedList(int nShift);
BOOL __stdcall StatsTestStateSharedListBase(int nShift);
BOOL __stdcall StatsTestStateStoresStat(int nShift);
BOOL __stdcall StatsTestStateLastSix(int nShift);
void __stdcall StatsUnitClearLastSix(HUNIT hUnit);
BOOL __stdcall StatsUnitTestHasAction(HUNIT hUnit);
BOOL __stdcall StatsUnitTestOverlayGroup(HUNIT hUnit);
BOOL __stdcall StatsTestStatePassesOn(int nShift);
BOOL __stdcall StatsTestStateSendsValue(int nShift);
BOOL __stdcall StatsTestStateSendsTwoValues(int nShift);
BOOL __stdcall StatsTestStateSetAll(int nShift);
BOOL __stdcall StatsTestStateSetNoneA(int nShift);
BOOL __stdcall StatsTestStateSetNoneB(int nShift);
DWORD __stdcall StatsUnitGetZero(HUNIT hUnit);
BOOL __stdcall StatsUnitTestLightColor(HUNIT hUnit);
BOOL __stdcall StatsUnitTestToHitRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestDamageRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestArmorClassRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestFireResistRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestColdResistRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestLightResistRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestPoisonResistRaised(HUNIT hUnit);
BOOL __stdcall StatsUnitTestToHitLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestDamageLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestArmorClassLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestFireResistLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestColdResistLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestLightResistLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestPoisonResistLowered(HUNIT hUnit);
BOOL __stdcall StatsUnitTestMatchState(HUNIT hUnit);
BOOL __stdcall StatsUnitTestOwnedState(HUNIT hUnit);
BOOL __stdcall StatsTestStateOwned(int nShift);
BOOL __stdcall StatsUnitTestStateKept(HUNIT hUnit, int nShift);
BOOL __stdcall StatsUnitTestStateGroupA(HUNIT hUnit);
BOOL __stdcall StatsTestStateGroupA(int nShift);
BOOL __stdcall StatsUnitTestStateGroupB(HUNIT hUnit);
BOOL __stdcall StatsTestStateGroupB(int nShift);
BOOL __stdcall StatsUnitTestRegenBaseOnly(HUNIT hUnit);
BOOL __stdcall StatsUnitTestStateGroupC(HUNIT hUnit);
BOOL __stdcall StatsUnitTestNoColors(HUNIT hUnit);
BOOL __stdcall StatsUnitTestLastSix(HUNIT hUnit);

void __stdcall StatsListSetValueA(PTSTATLIST ptStatsList, int eStat, int nValue);
void __stdcall StatsListAddValue(PTSTATLIST ptStatsList, int eStat, int nValue);
void __stdcall StatsListSetValueB(PTSTATLIST ptStatsList, int eStat, int nValue);
DWORD __stdcall StatsListGetValueA(PTSTATLIST ptStatsList, int nStat);
DWORD __stdcall StatsContainerGetEntry(struct STATCONTAINER *ptContainer, int nIndex);
void __stdcall StatsListReset(PTSTATLIST ptList);
void __stdcall StatsUnitFreeLists(HUNIT hUnit);
PTSTATLIST __stdcall StatsAllocList(DWORD dwPool, DWORD dwFlags, DWORD dwExpiry, DWORD dwSourceType, DWORD dwSourceId);
DWORD __stdcall StatsGetListSourceType(PTSTATLIST ptList);
DWORD __stdcall StatsGetListSourceId(PTSTATLIST ptList);
DWORD __stdcall StatsGetListEndFrame(PTSTATLIST ptList);
void __stdcall StatsUnitUnlinkList(HUNIT hUnit, PTSTATLIST ptListVictim);
void __stdcall StatsUnitLinkList(HUNIT hUnit, PTSTATLIST ptList);
void __stdcall StatsSetListEndFrame(PTSTATLIST ptStatsList, DWORD dwValue);
void __stdcall StatsSetListRemoveCallback(PTSTATLIST ptStatsList, PFNSTATLISTREMOVED pfnRemove);
void __stdcall StatsSetListState(PTSTATLIST ptList, DWORD dwValue);
DWORD __stdcall StatsGetListState(PTSTATLIST ptList);
PTSTATLIST __stdcall StatsFindListByState(HUNIT hUnit, DWORD dwKey);
PTSTATLIST __stdcall StatsFindListByMask(HUNIT hUnit, DWORD dwMask);
PTSTATLIST __stdcall StatsGetNextListWithFlag(PTSTATLIST ptList, DWORD dwFlag);
PTSTATLIST __stdcall StatsGetListWithStateOrFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag);
PTSTATLIST __stdcall StatsGetListWithStateAndFlag(HUNIT hUnit, DWORD dwState, DWORD dwFlag);
void __stdcall StatsListFree(PTSTATLIST ptList);
void __stdcall StatsUnitClearFieldEc(HUNIT hUnit);
void __stdcall StatsUnitCallChanged(HUNIT hUnit, DWORD dwArg, int eStat, PFNSTATCHANGE pfnChangeFunction);
void __stdcall StatsUnitCallChangedAll(HUNIT hUnit, DWORD dwArg, PFNSTATCHANGE pfnChangeFunction);
void __stdcall StatsUnitClampToMax(HUNIT hUnit);
void __stdcall StatsUnitFreeStateLists(HUNIT hUnit);
void __stdcall StatsUnitExpireLists(HUNIT hUnit, int nFrame);
void __stdcall StatsUnitSetValue(HUNIT hUnit, int eStat, int nValue);
void __stdcall StatsUnitAddValue(HUNIT hUnit, int eStat, int nValue);
int __stdcall StatsUnitGetValue(HUNIT hUnit, int eStat);
int __stdcall StatsGetTotalValue(HUNIT hUnit, int nStat);
int __stdcall StatsUnitGetBaseValue(HUNIT hUnit, int eStat);
int __stdcall StatsUnitGetBonusValue(HUNIT hUnit, int eStat);
void __stdcall StatsUnitApplyDye(HUNIT hCloth, HUNIT hDye, int nMode);
void __stdcall StatsUnitRemoveDye(HUNIT hCloth, HUNIT hDye);
void __stdcall StatsUnitRebuildExport(HUNIT hUnit, HUNIT hItem);
void __stdcall StatsUnitAllocStats(HUNIT hUnit, DWORD dwFlags);
void __stdcall StatsUnitFreeStats(HUNIT hUnit);
void __stdcall StatsSetListEndFrameSecond(PTSTATLIST ptStatsList, DWORD dwValue);
DWORD __stdcall StatsGetGlobalListEndFrame(PTSTATS ptStatsList);
BOOL __stdcall StatsTestHasOverlay(HUNIT hUnit);
void __stdcall StatsListSetValuePacked(PTSTATLIST ptStatsList, int eStat, int nVal1, int nVal2);
DWORD __stdcall StatsListGetValueB(PTSTATLIST ptStatsList, int nStat);
void __stdcall StatsUnitClearHasOverlay(HUNIT hUnit);
void __stdcall StatsUnitSetHasOverlay(HUNIT hUnit);
BOOL __stdcall StatsTestModifying(HUNIT hUnit);
DWORD __stdcall StatsUnitGetAlignment(HUNIT hUnit);
BOOL __stdcall StatsUnitsTestSameAlignment(HUNIT hUnitA, HUNIT hUnitB);
int __stdcall StatsUnitCalcMaxHp(HUNIT hUnit);
int __stdcall StatsUnitCalcMaxMana(HUNIT hUnit);
int __stdcall StatsUnitCalcMaxStamina(HUNIT hUnit);
int __stdcall StatsUnitCalcMaxDurability(HUNIT hUnit);
int __stdcall StatsUnitCalcMaxDamage(HUNIT hUnit, BOOL fTwoHand);
int __stdcall StatsUnitCalcMinDamage(HUNIT hUnit, BOOL fTwoHand);
int __stdcall StatsUnitCalcMaxThrowDamage(HUNIT hUnit);
int __stdcall StatsUnitCalcMinThrowDamage(HUNIT hUnit);
int __stdcall StatsUnitCalcArmorClass(HUNIT hUnit);
void __stdcall StatsListAddToList(PTSTATLIST ptList, PTSTATLIST ptAddList);
BOOL __stdcall StatsChangeSetInactiveFlag(HUNIT hUnit, DWORD dwState, BOOL fSet);
int __stdcall StatsListGetEntries(PTSTATLIST ptList, int *pnStats, int *pnValues, int nMax);
int __stdcall StatsUnitGetExportValue(HUNIT hOwner, HUNIT hUnit, int nStat);

PTTEXTNODE __stdcall TextListNew(void *pPool);
void __stdcall TextListFree(PTTEXTNODE ptList);
PTTEXTNODE __stdcall TextListInsert(PTTEXTNODE ptList, WORD wId, DWORD dwTag);
void __stdcall TextListRemoveById(PTTEXTNODE ptList, WORD wId);
DWORD __stdcall TextListCountMenuLines(PTTEXTNODE ptList);
WORD __stdcall TextListFindMenuLineId(PTTEXTNODE ptList, DWORD nIndex);
WORD __stdcall TextListFindOpeningTextId(PTTEXTNODE ptList, DWORD nIndex);
WORD __stdcall TextListFindFallbackTextId(PTTEXTNODE ptList, DWORD nIndex);
void __stdcall TextListPack(PTTEXTNODE pTextHead, PTTEXTLISTMSG pMsgList);
void __stdcall TextListUnpack(PTTEXTNODE pTextHead, PTTEXTLISTMSG pMsgList);
void __stdcall TextListSort(PTTEXTNODE pTextHead);

void __stdcall MisStreamCreate(HUNIT hMissile);
void __stdcall MisStreamFree(HUNIT hMissile);
void __stdcall MisStreamHitUnits(HUNIT hMissile, DWORD dwPattern, int nSize, PFNMISSTREAMHIT pfnHit);
void __stdcall MisStreamUpdate(void *pGame, HUNIT hMissile, int nRange, int nStepRange, PFNMISSTREAMCREATE pfnCreate, PFNMISSTREAMFREE pfnFree);

void __stdcall MissileCreateMissileData(HUNIT hMissile);
void __stdcall MissileFreeMissileData(HUNIT hMissile);
DWORD __stdcall MissileGetFlags(HUNIT hMissile);
void __stdcall MissileSetFlags(HUNIT hMissile, DWORD dwFlags);
void __stdcall MissileSetLevel(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetLevel(HUNIT hMissile);
void __stdcall MissileSetRange(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetRange(HUNIT hMissile);
void __stdcall MissileSetRangeLeft(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetRangeLeft(HUNIT hMissile);
DWORD __stdcall MissileCalcRangeUsed(HUNIT hMissile);
void __stdcall MissileSetIndexedByte(HUNIT hMissile, DWORD dwIndex, BYTE bValue);
DWORD __stdcall MissileGetIndexedByte(HUNIT hMissile, DWORD dwIndex);
DWORD __stdcall MissileGetClassId(HUNIT hMissile);
void __stdcall MissileSetLastCollideUnit(HUNIT hMissile, HUNIT hUnit);
BOOL __stdcall MissileTestLastCollideUnit(HUNIT hMissile, HUNIT hUnit);
void __stdcall MissileSetSpawnClass(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetSpawnClass(HUNIT hMissile);
void __stdcall MissileSetSpawnRadius(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetSpawnRadius(HUNIT hMissile);
DWORD __stdcall MissileGetHitClass(HUNIT hMissile);
void __stdcall MissileSetActivateAt(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetActivateAt(HUNIT hMissile);
DWORD __stdcall MissileGetAnimRate(HUNIT hMissile);
void __stdcall MissileSetAnimRate(HUNIT hMissile, DWORD dwValue);
void __stdcall MissileSetScratchFirst(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetScratchFirst(HUNIT hMissile);
void __stdcall MissileSetScratchSecond(HUNIT hMissile, DWORD dwValue);
DWORD __stdcall MissileGetScratchSecond(HUNIT hMissile);
void __stdcall MissileSetStoredUnit(HUNIT hMissile, HUNIT hUnit);
void __stdcall MissileGetStoredUnit(HUNIT hMissile, DWORD *pdwField0C, DWORD *pdwField10);
void __stdcall MissileCalcDamage(struct MISSILEDAMAGE *ptDamage, HUNIT hUnit, HUNIT hItem, HUNIT hBonus, DWORD nMissile, int nLevel);
void __stdcall MissileSetDamage(HUNIT hMissile, struct MISSILEDAMAGE *ptDamage, int nLevel);
int __stdcall MissileCalcLevDamage(DWORD nMissile, int nLevel);
int __stdcall MissileCalcELevDamage(DWORD nMissile, int nLevel);
int __stdcall MissileGetELevLen(DWORD nMissile, int nLevel);
void __fastcall MissileSetStream(HUNIT hMissile, struct MISSTREAM *ptStream);
struct MISSTREAM  *__fastcall MissileGetStream(HUNIT hMissile);

void __stdcall UnitFindsInit(void *pPool, struct UNITFINDDATA *ufData, DWORD dwRoom, DWORD dwX, DWORD dwY, DWORD dwRadius, DWORD dwUnitTest, DWORD dwData);
void __stdcall UnitFindsFreeArray(struct UNITFINDSRECORD *ptRec);
DWORD __stdcall UnitFindsFindUnits(struct UNITFINDDATA *ufData);
BOOL __stdcall UnitFindsTestUnit(PTUNIT hUnit, struct UNITFINDARGS *ptData);
DWORD __stdcall UnitFindsSearchRoom(PTDUNGEONROOM hRoom, PTUNIT *paUnits, PFNUNITTEST pfnUnitTest, DWORD dwContext);
BOOL __stdcall UnitFindsTestRoomsNear(PTUNIT hDestUnit, PTUNIT hSrcUnit);
PTUNIT __stdcall UnitFindsTestUnitNearRoom(PTDUNGEONROOM hRoom, DWORD dwUnitType, DWORD dwClassId);
PTUNIT __stdcall UnitFindsFindNearestUnit(PTUNIT hUnit, int nX, int nY, int nMaxDist, PFNUNITTEST pfnUnitTest);

void __stdcall AddUnitToRoom(PTUNIT ptUnit, PTDUNGEONROOM hRoom);
void __stdcall UnitRoomAddToChangedList(PTUNIT hUnit);
void __stdcall UnitRoomRemoveUnit(PTUNIT hUnit);
void __stdcall UnitRoomRemoveFromChangedList(PTUNIT hUnit);
void __stdcall UnitRoomSortByTileY(PTDUNGEONROOM ptRoom);
BOOL __stdcall UnitRoomTestUnitInRoom(PTDUNGEONROOM ptRoom, PTUNIT hUnit);
void __stdcall UnitRoomLeave(PTUNIT ptUnit);
void __stdcall UnitRoomClearChangedList(PTDUNGEONROOM ptRoom);

DWORD __stdcall UnitGetProximityMetric(HUNIT hUnitA, HUNIT hUnitB);
int __stdcall UnitUtilGetDistance(void *hUnit, int nX, int nY);
DWORD __stdcall UnitCalcEdgeDistance(HUNIT hUnitA, HUNIT hUnitB);
BOOL __stdcall UnitUtilIsWithinRange(void *hUnit, GAMECOORD *ptCoord, DWORD dwRange);
PTUNIT __stdcall UnitUtilFindOverlappingUnit(PTUNIT hUnit, PFNUNITUTILTEST pfnTest);
PTUNIT __stdcall UnitUtilFindUnitAtPoint(PTDUNGEONROOM hRoom, int nX, int nY, PFNUNITUTILTEST pfnTest, int nSize);
void __fastcall UnitUtilSetTestCallback(UNIT *ptUnit, void *pfnTest, DWORD dwKeptTargetType, DWORD dwKeptTargetId);

DWORD __fastcall UnitTestMonsterCombinedFlag(HUNIT hUnit);
BOOL __stdcall UnitTestModeGroup(HUNIT hUnit);
DWORD __stdcall UnitGetThreeIfInModeGroup(HUNIT hUnit);
PTSKILL __stdcall UnitGetFirstSkill(HUNIT hUnit);
PTSKILL __stdcall UnitGetLeftSkill(HUNIT hUnit);
PTSKILL __stdcall UnitGetRightSkill(HUNIT hUnit);
PTSKILL __stdcall UnitGetSkillThirdCached(HUNIT hUnit);
void __stdcall UnitSetSkillThirdCached(HUNIT hUnit, PTSKILL ptSkill);
DWORD __stdcall UnitGetXFixed(PTUNIT ptUnit);
DWORD __stdcall UnitGetYFixed(PTUNIT ptUnit);
void __stdcall UnitGetPosition(PTUNIT ptUnit, GAMECOORD *ptOut);
DWORD __stdcall UnitGetScreenX(PTUNIT ptUnit);
DWORD __stdcall UnitGetScreenY(PTUNIT ptUnit);
void __stdcall UnitGetScreenPosition(PTUNIT ptUnit, GAMECOORD *ptOut);
DWORD __stdcall UnitGetSizeX(PTUNIT ptUnit);
DWORD __stdcall UnitGetSizeY(PTUNIT ptUnit);
DWORD __fastcall UnitGetTypeFlags(PTUNIT ptUnit);
DWORD __stdcall UnitCalcGoldBankLimit(DWORD dwArg);
void __stdcall UnitSetScreenX(PTUNIT ptUnit, DWORD dwValue);
void __stdcall UnitSetScreenY(PTUNIT ptUnit, DWORD dwValue);
DWORD __stdcall UnitGetPathRoom(PTUNIT ptUnit);
void __stdcall UnitClearPathRoom(HUNIT hUnit);
void __stdcall UnitSetTarget(PTUNIT ptUnit, HUNIT hTarget);
void __stdcall UnitSetTargetStrict(PTUNIT ptUnit, HUNIT hTarget);
BOOL __stdcall UnitSetMode(PTUNIT ptUnit, DWORD dwNewMode);
BOOL __stdcall UnitInitModeAnim(PTUNIT ptUnit);
void __stdcall UnitSetCollision(HUNIT hUnit, GAMEROOM *hRoom, int nX, int nY);
void __stdcall UnitClearCollision(PTUNIT ptUnit);
DWORD __stdcall UnitGetObjectNameOffset(PTUNIT ptUnit);
PTUNITLOOKUPREC __stdcall UnitGetLookupBytes(DWORD dwArg1Unused, DWORD dwIndex, DWORD *pdwWalkVelocity, DWORD *pdwRunVelocity);
DWORD __stdcall UnitGetRoomChanged(PTUNIT ptUnit);
void __stdcall UnitSetRoomChanged(PTUNIT ptUnit, DWORD dwValue);
void __stdcall UnitSetChanged(HUNIT hUnit, DWORD fEnable);
PTSKILL __stdcall UnitFindSkillByType(HUNIT hUnit, DWORD nSkillId);
BOOL __stdcall UnitTestMonsterSoft(HUNIT hUnit);
DWORD __stdcall UnitGetWeaponNumber(HUNIT hUnit);
BOOL __stdcall UnitTestPositionClear(HUNIT hUnitA, HUNIT hUnitB, DWORD dwDistanceAdjust);
BOOL __stdcall UnitTestLineBlocked(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask);
BOOL __stdcall UnitTestLineBlockedIgnoring(HUNIT hUnit1, HUNIT hUnit2, DWORD dwMask);
BOOL __stdcall UnitTestLineBlockedToPoint(HUNIT hUnit, DWORD dwX, DWORD dwY, DWORD dwMask);
DWORD __fastcall UnitGetStateByte(HUNIT hUnit);
DWORD __fastcall UnitGetItemFlagsWord(HUNIT hUnit);
int __stdcall UnitCalcLifePercent(HUNIT hUnit);
DWORD __stdcall UnitGetAnimMode(PTUNIT ptUnit);
void __stdcall UnitSetAnimMode(PTUNIT ptUnit, DWORD dwValue);
void __stdcall UnitInitAnimState(PTUNIT ptUnit);
void __stdcall UnitSetAnimSequencePos(PTUNIT ptUnit, DWORD dwFrame);
void __stdcall UnitStepAnimState(PTUNIT ptUnit);
void __stdcall UnitStepAnimPos(PTUNIT ptUnit);
void __stdcall UnitStepAnimPosTo(PTUNIT ptUnit, DWORD dwLoopFrame, DWORD dwFrameCount);
void __stdcall UnitUpdateAnimRate(PTUNIT ptUnit);
void __stdcall UnitSetMissileAnimRate(HUNIT hUnit, DWORD dwValue);
BOOL __stdcall UnitTestAnimComplete(PTUNIT ptUnit);
void __stdcall UnitGetAnimFrameAndCount(PTUNIT ptUnit, DWORD *pdwFrame, DWORD *pdwCount);
void __stdcall UnitGetAnimPosAndLength(HUNIT hUnit, DWORD *pdwPos, DWORD *pdwLength);
void __stdcall UnitSetAnimEventFlagByte(PTUNIT ptUnit, int nIndex);
DWORD __stdcall UnitGetAnimFrameByte(PTUNIT ptUnit, int nFrame);
DWORD __stdcall UnitTakeLight(PTUNIT ptUnit);
int __stdcall UnitIsDoor(PTUNIT ptUnit);
DWORD __stdcall UnitTestObjectSubclassBitZero(HUNIT hUnit);
DWORD __stdcall UnitGetObjectClassInfoPtr(PTUNIT ptUnit);
DWORD __stdcall UnitGetObjectShrine(PTUNIT ptUnit);
void __stdcall UnitSetObjectShrine(PTUNIT ptUnit, DWORD dwValue);
DWORD __stdcall UnitTestObjectHasCollision(HUNIT hUnit);
DWORD __stdcall UnitGetDistanceX(HUNIT hUnitA, HUNIT hUnitB);
DWORD __stdcall UnitGetDistanceY(HUNIT hUnitA, HUNIT hUnitB);
void __stdcall UnitPathSetExtra(HUNIT hUnit, DWORD dwX, DWORD dwY);
BYTE __stdcall UnitSyncPosition(HUNIT hUnit);
void __stdcall UnitSetLinkedUnit(PTUNIT ptUnit, DWORD *pdwPair);
void __stdcall UnitSetLinkedUnitIds(PTUNIT ptUnit, DWORD dwB4, DWORD dwB8);
void __stdcall UnitSetSecondLinkedUnit(PTUNIT ptUnit, DWORD *pdwPair);
DWORD __stdcall UnitSetPositionExtra(PTUNIT ptUnit, DWORD dwTargetX, DWORD dwTargetY);
void __stdcall UnitCreatePlrInfo(PTUNIT ptUnit);
void __stdcall UnitFreePlrInfo(DWORD dwPool, PTUNIT ptUnit);
void __stdcall UnitSetPlayerName(PTUNIT ptUnit, const char *pszName);
char * __stdcall UnitGetPlayerName(PTUNIT ptUnit);
PTPLRINFO __stdcall UnitGetPlrInfo(PTUNIT ptUnit);
void __stdcall UnitSetPlayerLevelBits(PTUNIT ptUnit, DWORD dwValue);
DWORD __stdcall UnitGetPlayerLevelBits(PTUNIT ptUnit);
BYTE __stdcall UnitGetObjectFlags(PTUNIT ptUnit);
void __stdcall UnitSetObjectFlags(PTUNIT ptUnit, BYTE bValue);
BOOL __stdcall UnitTestObjectFlags(PTUNIT ptUnit, BYTE bMask);
DWORD __stdcall UnitGetOverlayHeightClass(HUNIT hUnit);
int __stdcall UnitCalcArmorClassWithBonus(HUNIT hUnit);
int __stdcall UnitGetAttackerIndexedValue(HUNIT hAttacker);
int __stdcall UnitCalcBlockChance(HUNIT hUnit, BOOL fDexterity);
HUNIT __stdcall UnitGetActiveWeapon(HUNIT hUnit, BOOL fSequence);
HUNIT __stdcall UnitGetMonsterAttackingWeapon(HUNIT hUnit);
DWORD __stdcall UnitGetWClassModeValue(PTUNIT ptUnit);
void __stdcall UnitAddAnimOverlay(PTUNIT ptUnit, DWORD eOverlay, int nFrames);
DWORD __stdcall UnitGetCombinedStatDelta(DWORD dwArg);
DWORD __stdcall UnitCalcGoldLimit(DWORD dwArg);
void __stdcall UnitApplyPrimaryWeaponSwap(HUNIT hUnit, BOOL fSequence);
void __stdcall UnitApplyEquipStatSwap(HUNIT hUnit, BOOL fSequence);
BYTE __stdcall UnitTestEquipSlotConflict(HUNIT hUnit, DWORD dwItemArg);
void __stdcall UnitSyncPlayerRightSkill(PTUNIT ptUnit);
void __stdcall UnitSyncPlayerLeftSkill(PTUNIT ptUnit);
void __stdcall UnitSyncPlayerSwapRightSkill(PTUNIT ptUnit);
void __stdcall UnitSyncPlayerSwapLeftSkill(PTUNIT ptUnit);
void __stdcall UnitGetPlayerRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitGetPlayerLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitTakePlayerSwapRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitTakePlayerSwapLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitGetPlayerSwapLeftSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitGetPlayerSwapRightSkill(PTUNIT ptUnit, DWORD *pdwSkillId, int *pnItemId);
void __stdcall UnitSetPlayerSwapLeftSkill(PTUNIT ptUnit, DWORD dwSkillId, int nItemId);
void __stdcall UnitSetPlayerSwapRightSkill(PTUNIT ptUnit, DWORD dwSkillId, int nItemId);
DWORD __stdcall UnitSetPlayerWeaponId(PTUNIT ptUnit, PTUNIT hWeapon);
DWORD __stdcall UnitGetPlayerWeaponId(PTUNIT ptUnit);
BYTE __stdcall UnitGetPathFlagByte(PTUNIT ptUnit);
void __fastcall UnitSetObjectLinks(HUNIT hUnit, DWORD dwValue);
DWORD __fastcall UnitGetObjectLinks(HUNIT hUnit);
void __stdcall UnitAllocAuxBlock(HUNIT hUnit);
void __stdcall UnitFreeAuxBlock(HUNIT hUnit);
BOOL __stdcall UnitIsBarbarian(HUNIT hUnit);
BOOL __stdcall UnitTestCorpseUsable(HUNIT hUnit);

void __stdcall WaypointSetChatNodeMessageByte(BYTE *pRecord, BYTE bVal);
DWORD __stdcall WaypointTestField(WORD *pHistory, WORD wField);
void __stdcall WaypointSetField(WORD *pHistory, WORD wField);
WORD * __stdcall WaypointNewHistory(void *pPool);
void __stdcall WaypointFreeHistory(void *pPool, WORD *pHistory);
WORD * __stdcall WaypointCopyAndResetHistory(WORD *pHistory, WORD *pSrc);
void __stdcall WaypointExportHistory(WORD *pHistory, void *pOut);
BOOL __stdcall WaypointGetLevelIndex(int nLevelId, WORD *pwOut);
BOOL __stdcall WaypointFindLevelByIndex(WORD wIndex, DWORD *pdwOutLevelId);

int __fastcall PathFindAStar(PTPATHINFO ptPathInfo);

int __fastcall IDAstarFindPath(PTPATHINFO ptPathInfo);

int __stdcall PathUtilGetSquareDirection(struct TARGETCOORD tFrom, struct TARGETCOORD tTo);

int __fastcall PathWFFindLineDetour(PTPATHINFO ptPathInfo);

void __stdcall ITEMSDataSetMagicPrefix(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSDataGetMagicPrefix(HUNIT hItem);
void __stdcall ITEMSDataSetMagicSuffix(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSDataGetMagicSuffix(HUNIT hItem);
DWORD __stdcall ITEMSTestTypeIdentifiable(int eType);
DWORD __stdcall ITEMSGetTranslateTblFirst(int eType);
DWORD __stdcall ITEMSTestKeepsRolledQuality(HUNIT hItem);

int __stdcall MonsterGetDexDamageKind(HUNIT hUnit);

PTGUILDDATA __stdcall GuildsDataNew(void *pPool);
void __stdcall GuildsDataFree(PTGUILDDATA pData);
BOOL __stdcall GuildsReceiveSave(PTGUILDDATA hGuildData, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk);
BOOL __stdcall GuildsReceiveRoster(PTGUILDDATA hGuildData, DWORD dwUnused, WORD wChunk, WORD wOffset, WORD wTotal, const BYTE *pbChunk);
int __stdcall GuildsWriteSave(PTGUILDDATA hGuildData, BYTE *pbBuffer, DWORD dwUnused, BOOL fItems);
int __stdcall GuildsWriteRoster(PTGUILDDATA hGuildData, BYTE *pbBuffer, int nSize);
DWORD __stdcall GuildsGetActive(PTGUILDDATA hGuildData);
BYTE * __stdcall GuildGetTag(PTGUILDDATA hGuildData);
BYTE * __stdcall GuildGetName(PTGUILDDATA hGuildData);
BYTE * __stdcall GuildGetWebLink(PTGUILDDATA hGuildData);
void __stdcall GuildSetWebLink(PTGUILDDATA hGuildData, const void *pSrc);
BYTE * __stdcall GuildGetCharter(PTGUILDDATA hGuildData);
void __stdcall GuildSetCharter(PTGUILDDATA hGuildData, const void *pSrc);
DWORD __stdcall GuildsGetMembers(PTGUILDDATA hGuildData);
void __stdcall GuildGetEmblem(PTGUILDDATA hGuildData, BYTE *pbOut1, BYTE *pbOut2, BYTE *pbOut3);
void __stdcall GuildSetEmblem(PTGUILDDATA hGuildData, BYTE bVal1, BYTE bVal2, BYTE bVal3);
DWORD __stdcall GuildsGetByteAfterEmblem(PTGUILDDATA hGuildData);
DWORD __stdcall GuildGetFlags(PTGUILDDATA hGuildData);
unsigned __int64 __stdcall GuildsGetCounterB(PTGUILDDATA hGuildData);
void __stdcall GuildsSetCounterB(PTGUILDDATA hGuildData, unsigned __int64 qwVal);
DWORD __stdcall GuildsDonateGold(PTGUILDDATA hGuildData, const char *pszName, DWORD dwAmount);
unsigned __int64 __stdcall GuildsGetNextRankThreshold(PTGUILDDATA hGuildData);
unsigned __int64 __stdcall GuildsGetCounterA(PTGUILDDATA hGuildData);
void __stdcall GuildsSetCounterA(PTGUILDDATA hGuildData, unsigned __int64 qwVal);
void __stdcall GuildsAddCounterA(PTGUILDDATA hGuildData, DWORD dwAmount);
DWORD __stdcall GuildsSubtractCounterA(PTGUILDDATA hGuildData, DWORD dwAmount);
DWORD __stdcall GuildsGetVaultInventory(PTGUILDDATA hGuildData);
void __stdcall GuildsSetVaultUnitId(PTGUILDDATA hGuildData, DWORD dwVal);
DWORD __stdcall GuildsGetVaultUnitId(PTGUILDDATA hGuildData);
void __stdcall GuildsGetVaultItemData(PTGUILDDATA hGuildData, void **ppOut, WORD *pwOut);
DWORD __stdcall GuildsGetTrophyCaseInventory(PTGUILDDATA hGuildData);
void __stdcall GuildsSetTrophyCaseUnitId(PTGUILDDATA hGuildData, DWORD dwVal);
DWORD __stdcall GuildsGetTrophyCaseUnitId(PTGUILDDATA hGuildData);
void __stdcall GuildsGetTrophyCaseItemData(PTGUILDDATA hGuildData, void **ppOut, WORD *pwOut);
void __stdcall GuildsSetMessageBoardUnitId(PTGUILDDATA hGuildData, DWORD dwVal);
DWORD __stdcall GuildsGetMessageBoardUnitId(PTGUILDDATA hGuildData);
BOOL __stdcall GuildsPostAppend(PTGUILDDATA hGuildData, const char *pszName, char *pszText);
DWORD __stdcall GuildsPostRead(PTGUILDDATA hGuildData, int nPos, char *pszNameOut, char *pszTextOut);
DWORD __stdcall GuildsCopyPostBuffer(PTGUILDDATA hGuildData, void *pDst);
void __stdcall GuildsPostReceive(PTGUILDDATA hGuildData, WORD wSize, WORD wOffset, WORD wTotalSize, const void *pData);
PTGUILDLISTNODE __stdcall GuildsListGetNext(PTGUILDDATA hGuildData, PTGUILDLISTNODE ptCur);
PTGUILDLISTNODE __stdcall GuildsListFindByName(PTGUILDDATA hGuildData, const char *pszName);
void __stdcall GuildsMemberSnapshot(PTGUILDLISTNODE hMember, void *pDst);
void __stdcall GuildsListNodeSetFromRecord(PTGUILDLISTNODE hMember, const void *pRecord);
DWORD __stdcall GuildsGetMemberClass(PTGUILDLISTNODE hMember);
DWORD __stdcall GuildsGetMemberRank(PTGUILDLISTNODE hMember);
void __stdcall GuildsSetMemberRank(PTGUILDLISTNODE hMember, int nRank);
void __stdcall GuildsListRemoveByName(PTGUILDDATA hGuildData, const char *pszName);
DWORD __stdcall GuildsUnpackField(DWORD dwPacked);
DWORD __stdcall GuildsGetRank(PTGUILDDATA hGuildData);
DWORD __stdcall GuildsGetRankLevelId(PTGUILDDATA hGuildData);
void __stdcall GuildSetChanged(PTGUILDDATA hGuildData, BOOL fSet);
DWORD __stdcall GuildGetChanged(PTGUILDDATA hGuildData);
void __stdcall GuildsSetAllChanged(PTGUILDDATA hGuildData, BOOL fSet);
DWORD __stdcall GuildsGetEmblemChanged(PTGUILDDATA hGuildData);

void __stdcall ITEMSAddRandomSkillStatsByType(HUNIT hItem, int nLevel);

int __stdcall ITEMSChooseNormalMagicAffix(HUNIT hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix);

int __stdcall ITEMSChooseMagicAffix(HUNIT hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nAutoGroup);
int __stdcall ITEMSChooseRareAffix(HUNIT hItem, BOOL fPrefix);
BOOL __stdcall ITEMSMakeRare(HUNIT hItem, int nLevel);
int __stdcall ITEMSFindBook(HUNIT hItem, BOOL fScroll);
BOOL __stdcall ITEMSMakeSet(HUNIT hItem, DWORD dwFlags);
BOOL __stdcall ITEMSMakeHiQuality(HUNIT hItem, int nLevel);
BOOL __stdcall ITEMSMakeLowQuality(HUNIT hItem);
BOOL __stdcall ITEMSMakeCrafted(HUNIT hItem, int nLevel);

int __stdcall ItemSavePackList(PTINVENTORY hInventory, BYTE *pbBuffer, int nSize, DWORD dwUnused);
int __stdcall ItemSaveUnpack(struct ITEMSAVE *ptItemSave, BYTE *pbBuffer);
struct ITEMSAVE * __stdcall ItemSaveGet(struct ITEMSAVE *ptItemSave, HUNIT hItem);

void __stdcall SkillsNothing(DWORD dwUnused1);

void __fastcall PathUtilGetTryDirectionsXY(int nX1, int nY1, int nX2, int nY2, int *pnOut);

#endif
