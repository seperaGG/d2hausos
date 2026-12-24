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
 	BYTE		bAct;
 	BYTE		unobserved_15[3];
 	struct ACT	*ptAct;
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
 	int			nAnimLength;
 	DWORD		nAnimRate;
 	BYTE		bAnimEvent;
 	BYTE		unobserved_5d[3];
 	BYTE		*ptAnimRecord;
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
 	DWORD		field_8c;
 	BYTE		field_90;
 	BYTE		unobserved_91[3];
 	DWORD		field_94;
 	DWORD		field_98;
 	DWORD		field_9c;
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
 	DWORD		field_110;
 	DWORD		field_114;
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
 	DWORD		field_00;
 	DWORD		dwIdentifiable;
 	DWORD		dwRepairable;
 	DWORD		dwWeapon;
 	DWORD		dwArmor;
 	DWORD		dwKeepsRolledQuality;
 	DWORD		dwHasBodyLoc;
 	DWORD		dwMiscellaneous;
 	PFNITEMCOSTCALC	pfnCostCalc;
 	DWORD		dwRowId;
};
typedef struct ITEMTRANSLATEREC ITEMTRANSLATEREC;
#define NUM_ITEM_TRANSLATE_ENTRIES	44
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
#define MAXPATHLEN	100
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
 	struct TARGETCOORD	tKeptTarget;
 	struct TARGETCOORD	tEndCoord;
 	DWORD		dwRoom;
 	DWORD		field_20;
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
#define UNIT_STATE_NUM_STATES	138
#define UNIT_STATE_BLOCKS	5
#define UNIT_STATE_UNINTERRUPTABLE	54
#define STATS_EXPORT_MASK	1
#define STATS_MODIFYING_MASK	64
#define STATS_NONE		(-1)
#define STATS_MAXHP		7
#define STATS_MAXMANA		9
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
 	struct DRLGLEVEL	*ptLevel;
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
DWORD __stdcall DungeonRoomGetLevelId(struct DUNGEONROOM *ptRoom);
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
void __fastcall PathUtilGetDirections(struct TARGETCOORD tFrom, struct TARGETCOORD tTo, int *pnOut);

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
PTUNIT * __fastcall DungeonRoomGetUnitListHead(PTDUNGEONROOM ptRoom);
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
 	char		DamageResist[3];
 	char		MagicResist[3];
 	char		FireResist[3];
 	char		LightResist[3];
 	char		ColdResist[3];
 	char		PoisonResist[3];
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
 	struct DRLGLEVEL	*ptLevel;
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
typedef int (__fastcall *PFNTILESUBDEF)(int nGroup, int nSub);
typedef void (__fastcall *PFNTILESUBCELL)(struct DRLGLEVEL *ptLevel, int nX, int nY);
typedef void (__fastcall *PFNTILESUBSTAMP)(struct DRLGLEVEL *ptLevel, int nX, int nY, int nDef, int nFile, BOOL fBorder);
struct TILESUBCTX
{
 	struct DRLGLEVEL	*ptLevel;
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
 	struct DRLGACTCTX	*ptAct;
 	DWORD		nLevelId;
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
void __stdcall INVENTORYCheckDebug(PTINVENTORY ptInventory, const char *pszFile, int nLine);
void __stdcall INVENTORYClearGridLocationSafe(PTINVENTORY ptInventory, HUNIT hUnit, HUNIT hItem, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage, const char *pszFile, int nLine);
DWORD __stdcall ITEMSTestTypeGroupMatch(HUNIT hItem1, HUNIT hItem2);

DWORD __stdcall ITEMSDataGetModType(HUNIT hItem);
DWORD __stdcall ITEMSDataGetUniqueOrSetRow(HUNIT hItem);
DWORD __stdcall ITEMSGetType(HUNIT hItem);
BYTE __stdcall ITEMSDataGetPage(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeTwoHanded(HUNIT hItem);
BOOL __stdcall ITEMSTestOneOrTwoHanded(HUNIT hPlayer, HUNIT hItem);
DWORD __stdcall ITEMSIsWeapon(HUNIT hItem);
BYTE __stdcall ITEMSGetCategory(HUNIT hItem);
PTINVLISTNODE __stdcall INVENTORYListFindNode(void *ptContainer, HUNIT hItem);

void __stdcall ITEMSGetTypeInvWidthHeight(HUNIT hItem, BYTE *pbInvWidth, BYTE *pbInvHeight);
BYTE __stdcall ITEMSGetTypeComponent(HUNIT hItem);
DWORD __stdcall ITEMSTestTypeBodyLocEqual(HUNIT hItem, DWORD dwValue);
DWORD __stdcall ITEMSTestFitsInventorySpace(HUNIT hItem, HUNIT hOwner, int *pnFitsWidth, int *pnFitsHeight, int *pnFitsCount);
DWORD __stdcall ITEMSIsArmor(HUNIT hItem);
BOOL __stdcall ITEMSTestEffectsActive(HUNIT hItem);
DWORD __stdcall ITEMSGetTypeBelt(HUNIT hItem);
DWORD __stdcall UnitGetX(PTUNIT ptUnit);
void __stdcall UnitSetX(PTUNIT ptUnit, DWORD dwX);
DWORD __stdcall UnitGetY(PTUNIT ptUnit);
void __stdcall UnitSetY(PTUNIT ptUnit, DWORD dwY);
int __stdcall UnitGetInvRecordIndex(HUNIT hUnit, BYTE bPage);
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
DWORD __stdcall SkillsGetNodeType(HSKILL hSkill, const char *pszFile, int nLine);

BOOL __fastcall StatsUnitTestFalse(HUNIT hUnit);

BOOL __fastcall StatsTestStateInSet(int nShift, DWORD dwFlagBlock0, DWORD dwFlagBlock1, DWORD dwFlagBlock2, DWORD dwFlagBlock3, DWORD dwFlagBlock4);

void __stdcall StatsUnitSetActiveStateBit(HUNIT hUnit, int nShift, BOOL fSet);
void __stdcall StepLeaveRoom(PTPATH ptPath);

#endif
