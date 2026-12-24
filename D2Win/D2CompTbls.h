#ifndef D2RE_D2WIN_D2COMPTBLS_H
#define D2RE_D2WIN_D2COMPTBLS_H

#include <stddef.h>

struct EXCELFIELD
{
	const char *pszName;
	int nType;
	int nLength;
	int nOffset;
	void *pIndex;
};

#define EXCEL_TYPE_END 0
#define EXCEL_TYPE_STRING 1
#define EXCEL_TYPE_DWORD 2
#define EXCEL_TYPE_WORD 3
#define EXCEL_TYPE_BYTE 4
#define EXCEL_TYPE_BYTE_OR 5
#define EXCEL_TYPE_OPTBYTE 6
#define EXCEL_TYPE_OPTSTRING 7
#define EXCEL_TYPE_INT 8
#define EXCEL_TYPE_CODE 9
#define EXCEL_TYPE_ADDCODE 10
#define EXCEL_TYPE_CODETODWORD 11
#define EXCEL_TYPE_CODETOBYTE 13

struct ITEMSTXT
{
	BYTE rarity;
	BYTE level;
	BYTE mindam;
	BYTE maxdam;
	BYTE minmisdam;
	BYTE maxmisdam;
	BYTE bTwoHandMinDam;
	BYTE bTwoHandMaxDam;
	BYTE rangeadder;
	BYTE strbonus;
	BYTE dexbonus;
	BYTE unobserved_b[1];
	int minac;
	int maxac;
	BYTE reqstr;
	BYTE reqdex;
	BYTE absorbs;
	BYTE invwidth;
	BYTE invheight;
	BYTE block;
	BYTE durability;
	BYTE nodurability;
	BYTE missile;
	BYTE component;
	BYTE rArm;
	BYTE lArm;
	BYTE torso;
	BYTE legs;
	BYTE rspad;
	BYTE lspad;
	BYTE bTwoHanded;
	BYTE useable;
	BYTE type;
	BYTE subtype;
	BYTE sound;
	BYTE unique;
	BYTE quest;
	BYTE transparent;
	BYTE transtbl;
	BYTE unobserved_2d[1];
	BYTE lightradius;
	BYTE belt;
	BYTE autobelt;
	BYTE stackable;
	BYTE spawnable;
	BYTE unobserved_33[1];
	WORD missiletype;
	BYTE spellicon;
	BYTE durwarning;
	BYTE qntwarning;
	BYTE hasinv;
	BYTE gemsockets;
	BYTE Transmogrify;
	BYTE TMogMin;
	BYTE TMogMax;
	BYTE bHitClass;
	BYTE bOneOrTwoHanded;
	BYTE gemapplytype;
	BYTE levelreq;
	BYTE unobserved_42[2];
	DWORD normcode;
	DWORD ultracode;
	BYTE magic_lvl;
	BYTE unobserved_4d[3];
	int auto_prefix;
	int gamble_cost;
	WORD version;
	BYTE Transform;
	BYTE InvTrans;
	BYTE compactsave;
	BYTE unobserved_5d[3];
	int speed;
	int bitfield1;
	int cost;
	int minstack;
	int maxstack;
	int spawnstack;
	int spelloffset;
	int gemoffset;
	DWORD code;
	DWORD alternategfx;
	DWORD ubercode;
	DWORD wclass;
	DWORD dwTwoHandedWClass;
	char group[16];
	DWORD TMogType;
	char name[64];
	Unicode wszName[64];
	char flippyfile[32];
	char invfile[32];
	char uniqueinvfile[32];
	char setinvfile[32];
	DWORD BetterGem;
	BYTE SkipName;
	BYTE Nameable;
	BYTE Min[17];
	BYTE Max[17];
	BYTE MagicMin[17];
	BYTE MagicMax[17];
	BYTE MagicLvl[17];
	BYTE unobserved_243[1];
	DWORD NightmareUpgrade;
	DWORD HellUpgrade;
	BYTE PermStoreItem;
	BYTE unobserved_24d[3];
};
typedef struct ITEMSTXT ITEMSTXT, *PTITEMSTXT;

struct ITEMTYPESTXT
{
	DWORD code;
	BYTE equiv1;
	BYTE equiv2;
	BYTE order;
	BYTE repair;
	BYTE identify;
	BYTE mods;
	BYTE body;
	BYTE bodyloc1;
	BYTE bodyloc2;
	BYTE unobserved_d[3];
	int shoots;
	int quiver;
	BYTE throwable;
	BYTE reload;
	BYTE reequip;
	BYTE autostack;
	BYTE magic;
	BYTE rare;
	BYTE normal;
	BYTE charm;
	BYTE gem;
	BYTE beltable;
	BYTE maxsock1;
	BYTE maxsock25;
	BYTE maxsock40;
	BYTE treasureclass;
	BYTE rarity;
	BYTE staffmods;
	BYTE costformula;
	BYTE Class;
	BYTE storepage;
	BYTE bVarInvGfx;
	char invgfx[6][32];
};
typedef struct ITEMTYPESTXT ITEMTYPESTXT, *PTITEMTYPESTXT;

struct HITCLASSTXT
{
	DWORD code;
};
typedef struct HITCLASSTXT HITCLASSTXT, *PTHITCLASSTXT;

struct ITEMSTATSDATATBLDESC
{
	int nSize;
	PTITEMSTXT ptItemStats;
	PTITEMSTXT ptWeaponsStart;
	int nWeapons;
	PTITEMSTXT ptArmorStart;
	int nArmor;
	PTITEMSTXT ptMiscStart;
	int nMisc;
	WORD *pwIndexOldToCurrent;
};

struct ITEMTYPESTATSTBLDESC
{
	int nSize;
	PTITEMTYPESTXT ptItemTypeStats;
};


#endif
